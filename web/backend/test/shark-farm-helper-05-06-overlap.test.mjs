import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { mkdtempSync, readFileSync, unlinkSync, rmdirSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { runInNewContext } from 'node:vm';

import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS } from '../src/config.ts';
import { openDb } from '../src/db.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const names = { '05': '农场助手[毛巴马]@0.7.5', '06': '农场土地种植[戒]@1.6.3' };
const plugins = Object.fromEntries(Object.entries(names).map(([key, name]) => [key, sharkPluginById(name)]));
const qq = '101',
  uid = '777',
  now = 1796817600;
const crop = {
  id: 8,
  name: '豌豆',
  harvestNum: 1,
  seedLand: 0,
  growthStageSeconds: [600, 1800, 3600, 7200, 14400],
  stageTexts: ['甲', '乙', '丙', '丁', '成熟'],
};
const cropData = {
  name: crop.name,
  harvestNum: 1,
  isRed: 0,
  cropGrow: crop.growthStageSeconds.join(','),
  nextText: crop.stageTexts.join(','),
};
function source(key, file, digest, accept = () => true) {
  const bytes = readFileSync(new URL('../../../_shark/' + names[key] + '/src/' + file + '.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), digest);
  return readFunctions(bytes)
    .rows.filter((r) => /^(async )?function [\w$]+\(/.test(r.source) && accept(r.name))
    .map((r) => r.source)
    .join('\n');
}
const five = [
  source('05', 'logic', '7299f7cc034167724b23232b16c4175873964c7824a32c53443c632f7cd1b066'),
  source('05', 'slim-state', '7299ab98a4f47ecbda11b5c2c50d528ab538e30ba3f6cd7ac71018522e6d293d'),
  source('05', 'utils', 'daa63fe6a4076f5685c03bef029e327b584eb9368dd1e12e216d2bb2187b9997'),
  source('05', 'request', 'c6bed47ce230346cecabaa34b02aa250a25b88b0ed0d52a6e2b1554e1da1b177'),
].join('\n');
const sixLogic = source('06', 'logic', '0ea46f232255392e91cb1490364beebc7580eb16369c1b16ff54049cedd4a040');
const oneCycle = sixLogic.replace(/(async function main\(\)\s*\{\s*)while \(1 === 1\)/, '$1if (true)');
assert.notEqual(oneCycle, sixLogic);
const six =
  oneCycle +
  '\n' +
  source('06', 'utils', '72294c2c180b6f7efe994ca61ccf37cb177fecd15077058d34093272dc44658f', (name) =>
    ['actpost', 'actpostByOne'].includes(name),
  );

function rules(same) {
  return {
    '05': { ...plugins['05'].defaultRule, garden_enable: false, farm_buy_seed: false, farm_plant: ['1=8'] },
    '06': {
      ...plugins['06'].defaultRule,
      planting: true,
      autoBuySeeds: false,
      priorityPlanting: '',
      planting_rules: (same ? 1 : 2) + '=8',
    },
  };
}

// Only a successful plant mutates the authoritative account. Stale replies are independent,
// read-only copies of the pre-first-round state. Callers cannot mutate the account by alias.
function account(initialStock, initialLands) {
  const initial = { lands: initialLands, stock: initialStock };
  const live = structuredClone(initial);

  function round(key, stale = {}) {
    const reads = [],
      writes = [],
      unexpected = [];
    function call(channel, path, data) {
      if (path === 'cgi_farm_index') {
        const lands = [...(stale.home ? initial : live).lands];
        reads.push({ kind: 'home', lands });
        return {
          user: { uinLogin: qq, uId: uid, money: 0, coupon: 0, exp: 0 },
          farmlandStatus: lands.map((id) => ({
            a: id,
            b: id ? 1 : 0,
            j: 0,
            q: id ? now : 0,
            h: 1,
            g: 0,
            f: 0,
            s: 0,
            bitmap2: 0,
          })),
        };
      }
      if (path === 'cgi_farm_getuserseed') {
        const { stock } = stale.bag ? initial : live;
        reads.push({ kind: 'bag', stock });
        return [{ type: 1, cId: 8, cName: crop.name, lifecycle: 1, amount: stock }];
      }
      if (path === 'cgi_farm_plant' && data.act === 'planting') {
        const place = Number(data.place),
          seed = Number(data.cId);
        assert.equal(channel, 'nc');
        assert.equal(seed, 8);
        assert.ok(place === 0 || place === 1);
        if (key === '05') assert.equal(String(data.ownerId), uid);
        else {
          assert.equal(String(data.uin), qq);
          assert.equal(String(data.uid), uid);
        }
        const outcome = live.lands[place] ? 'occupied' : live.stock === 0 ? 'emptyBag' : 'planted';
        const before = live.stock;
        if (outcome === 'planted') {
          live.lands[place] = seed;
          live.stock--;
        }
        writes.push({
          key,
          place,
          seed,
          form: Object.fromEntries(Object.entries(data).map(([k, v]) => [k, String(v)])),
          seedType: typeof data.cId,
          outcome,
          before,
          after: live.stock,
        });
        return outcome === 'planted'
          ? { code: 1, planttime: now, exp: 1 }
          : { code: 0, direction: outcome === 'occupied' ? '地块已有作物' : '种子不足' };
      }
      if (path === 'cgi_farm_qzuan_query') return { ecode: 0 };
      if (path === 'cgi_farm_seedhb' && Number(data.act) === 9)
        return { ecode: 0, l_seed_ex: 1, seedList: [{ id: 99, count: 1 }] };
      if (path === 'cgi_farm_seedhb' && Number(data.act) === 17) return { ecode: 0, advanceSeedList: [] };
      if (path === 'cgi_farm_get_virtualtools') return { ecode: 0, virtualtool: [] };
      if (path === 'cgi_farm_getusercrop') return { crop: [] };
      if (path === 'query' && String(data.act) === '2033006') return { ecode: 0, newland: [] };
      unexpected.push({ channel, path, data });
      throw Error('未声明的请求 ' + path);
    }
    return { key, reads, writes, unexpected, call };
  }
  return { live, round };
}

async function original(key, rule, round) {
  const errors = [];
  const logger = { log() {}, warn() {}, error: (s) => errors.push(String(s)) };
  const host = {
    player: { uid, uin: qq, rule, version: 'test' },
    logger,
    delay: async () => {},
    timestamp: () => now,
    cache: new Map(),
    time: {
      getTime: () => now,
      getDayOfWeek: () => 3,
      getMinutes: () => 0,
      getSeconds: () => 0,
      getDateString: () => '2026-12-09',
      getTimeString: () => '20:00:00',
    },
    request: async ({ url, data }) => {
      const [, channel, path] = /^\{!(nc|ncf)\}(.+)$/.exec(url);
      return round.call(channel, path, data);
    },
  };
  if (key === '05') {
    await runInNewContext(five + '\nrunMainLoopOnce()', {
      ...host,
      state: {},
      mainLoopRunOnce: false,
      ensureCropData() {},
      cropData: { 8: cropData },
      cropsParames: {},
      shiguang_seed_id: [],
      seed_flag: {},
      VIP_API: { QUERY: '{!nc}query' },
    });
  } else {
    await runInNewContext(six + '\nmain()', {
      ...host,
      seedList: [],
      planting: {},
      backpackFruit: null,
      xiaowuInfo: null,
      props: null,
      sleep: [],
      ids: {},
      reduceTime: { 0: { name: '普通土地', time: 1 } },
      fertilizerTools: [],
      utils: { getCropConfigs: () => [cropData], convertPkgToStr: () => '' },
    });
  }
  assert.deepEqual(
    errors.filter((s) => !s.includes('地块已有作物') && !s.includes('种子不足')),
    [],
  );
}

function localWorker(id, options) {
  const session = {
    qq,
    uId: uid,
    loggedIn: true,
    now: () => now * 1000,
    gtk: () => '',
    hasCredentials: () => true,
    authMode: () => 'oauth',
  };
  const cgi = new CgiClient(session);
  cgi.request = async () => assert.fail('回放禁止访问游戏网络');
  const saved = Object.fromEntries(
    Object.keys(names).map((key) => [plugins[key].id, { enabled: true, rule: options[key] }]),
  );
  const worker = new AccountWorker(
    id,
    session,
    cgi,
    { crops: [crop], crop: (n) => (n === 8 ? crop : undefined), gardenTools: [] },
    { push() {} },
    FARM_DEFAULTS,
    RANCH_DEFAULTS,
    GLOBAL_DEFAULTS,
    undefined,
    undefined,
    () => saved,
  );
  return async (key, round) => {
    cgi.callShark = async (channel, path, data) => ({
      ok: true,
      data: round.call(channel, path, data),
      message: '模拟响应',
    });
    const result = await worker.runSharkPluginNow(plugins[key].id);
    assert.equal(result.ok, !round.writes.some((w) => w.outcome !== 'planted'), result.summary);
  };
}

// Each row specifies the second write outcome and, optionally, a preoccupied first plot.
const scenarios = [
  ['同地，两包启动前已有作物', true, 2, {}, null, true],
  ['同地，地和包均已更新', true, 2, {}, null],
  ['同地，仅背包旧读', true, 2, { bag: true }, null],
  ['同地，仅地块旧读，库存还有一粒', true, 2, { home: true }, 'occupied'],
  ['同地，仅地块旧读，库存已空', true, 1, { home: true }, null],
  ['同地，两者旧读，最后一粒已用', true, 1, { home: true, bag: true }, 'occupied'],
  ['异地，库存足两粒', false, 2, {}, 'planted'],
  ['异地，地块旧读但目标仍空', false, 2, { home: true }, 'planted'],
  ['异地，库存已空', false, 1, {}, null],
  ['异地，背包旧读多出一粒', false, 1, { bag: true }, 'emptyBag'],
  ['异地，两者旧读但实存足够', false, 2, { home: true, bag: true }, 'planted'],
];

test('05/06 共用账号普通地：原包工作轮与本地插件入口顺序回放', async (t) => {
  const dir = mkdtempSync(join(tmpdir(), 'qqhelper-05-06-'));
  const db = openDb(dir);
  t.after(() => {
    db.close();
    unlinkSync(join(dir, 'qqhelper.db'));
    rmdirSync(dir);
  });
  t.mock.method(globalThis, 'setTimeout', (fn) => queueMicrotask(fn));
  t.mock.method(Date, 'now', () => now * 1000);
  let id = 500;
  for (const order of [
    ['05', '06'],
    ['06', '05'],
  ]) {
    for (const [label, same, stock, stale, outcome, preoccupied = false] of scenarios) {
      await t.test(order.join('→') + ' ' + label, async () => {
        const options = rules(same);
        const worker = localWorker(++id, options);
        const initialLands = [preoccupied ? 8 : 0, 0];
        const traces = [];
        for (const impl of ['original', 'local']) {
          const sim = account(stock, initialLands),
            steps = [];
          for (const [i, key] of order.entries()) {
            const place = key === '05' || same ? 0 : 1;
            const round = sim.round(key, i === 1 ? stale : {});
            const prior = structuredClone(sim.live);
            if (impl === 'local') await worker(key, round);
            else await original(key, options[key], round);
            assert.deepEqual(round.unexpected, []);
            const home = round.reads.find((r) => r.kind === 'home');
            const bag = round.reads.find((r) => r.kind === 'bag');
            assert.deepEqual(home.lands, i && stale.home ? initialLands : prior.lands);
            assert.equal(bag.stock, i && stale.bag ? stock : prior.stock);
            const expected = i === 0 && !preoccupied ? 'planted' : outcome;
            assert.deepEqual(
              round.writes.map((w) => [w.place, w.outcome]),
              expected ? [[place, expected]] : [],
            );
            assert.equal(sim.live.stock, prior.stock - (expected === 'planted' ? 1 : 0));
            const lands = [...prior.lands];
            if (expected === 'planted') lands[place] = 8;
            assert.deepEqual(sim.live.lands, lands);
            const writes = round.writes.map(({ seedType, ...write }) => {
              // The original 06 rule yields text; CgiClient serializes scalar form values with String.
              assert.equal(seedType, impl === 'original' && key === '06' ? 'string' : 'number');
              return write;
            });
            steps.push({ home, bag, writes, state: structuredClone(sim.live) });
          }
          traces.push(steps);
        }
        assert.deepEqual(traces[1], traces[0]);
      });
    }
  }
});
