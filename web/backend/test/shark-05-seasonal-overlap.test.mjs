import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { FarmHelperWork } from '../src/shark/farmHelper/host.ts';
import { SharkJieqiStealRunner, EMPTY_JIEQI_STEAL_STATE } from '../src/shark/jieqiSteal.ts';
import { LandPlantSession } from '../src/shark/landPlant.ts';

const plugins = { '02': '农•时光[番茄]@0.0.1', '05': '农场助手[毛巴马]@0.7.5', '06': '农场土地种植[戒]@1.6.3' };
const qq = '101',
  uid = '777',
  friend = { uin: '102', uId: '778', nickname: '乙' };
const stamp = Date.parse('2030-01-07T13:00:00+08:00') / 1000;
const seed = 6101;
const crop = {
  id: seed,
  name: '甲',
  harvestNum: 1,
  seedLand: 0,
  growthStageSeconds: [600, 1800, 3600, 7200, 14400],
  stageTexts: ['甲', '乙', '丙', '丁', '成熟'],
};
const day = '2030-01-07';
const seedList = [seed, 6102, 6103, 6104].map((id, i) => ({ id, count: i ? 1 : 5 }));
const stock = (id, amount) => ({ type: 1, cId: id, cName: '种' + id, lifecycle: 1, amount });

function records(key, file, hash) {
  const bytes = readFileSync(
    new URL('../../../_shark/' + plugins[key] + '/src/' + file + '.jsc', import.meta.url),
  );
  assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
  return readFunctions(bytes)
    .rows.map((r) => r.source)
    .filter(Boolean);
}
const named = (rows) => rows.filter((s) => /^(async )?function \w+\(/.test(s)).join('\n');
const ordinary = named(records('05', 'logic', '7299f7cc034167724b23232b16c4175873964c7824a32c53443c632f7cd1b066'));
const slim = named(
  records('05', 'slim-state', '7299ab98a4f47ecbda11b5c2c50d528ab538e30ba3f6cd7ac71018522e6d293d'),
);
const utils = named(records('05', 'utils', 'daa63fe6a4076f5685c03bef029e327b584eb9368dd1e12e216d2bb2187b9997'));
const request = named(
  records('05', 'request', 'c6bed47ce230346cecabaa34b02aa250a25b88b0ed0d52a6e2b1554e1da1b177'),
);
const seasonal = named(
  records('05', 'jieqi/logic', 'ce09b1a3ab0aca2d17dc26aab04bf044010b0c7485f75c8278b4081f7813e21f'),
);
const scanner = named(
  records('05', 'friend-farm/scanner', 'eaa87dbbe6c560e67b4596970a6796f09a321b1e488f162867ea07a85b31256a'),
);
const six = named(records('06', 'logic', '0ea46f232255392e91cb1490364beebc7580eb16369c1b16ff54049cedd4a040'));
const sixOnce = six.replace(/(async function main\(\)\s*\{\s*)while \(1 === 1\)/, '$1if (true)');
assert.notEqual(sixOnce, six);
const sixTransport = named(
  records('06', 'utils', '72294c2c180b6f7efe994ca61ccf37cb177fecd15077058d34093272dc44658f').filter((s) =>
    s.startsWith('async function actpost'),
  ),
);
const twoNames = new Set(
  'refreshPlan weekIdxOf parseStealPlan defaultQuota scanFriends otherHourNum stealAvailTime doSteal delFarm purgeSeed markFinish stealDue stealCycle aborted'.split(
    ' ',
  ),
);
const two = named(
  records('02', 'stealSeeds', '40093fbc9b53345f43f409f9e4adbb62cfb555753a002c96ccb5dbde13ecfabc').filter((s) =>
    twoNames.has(s.match(/function (\w+)\(/)?.[1]),
  ),
);
const api = records('02', 'ncApi', 'fa079a4ff80aac00d59fe363838683f5574f8fc74627a9d044d31275cfdebb21');
const methods = api.filter((s) => /^async (seedhb|friendList|friendFarm|stealCrop)\(/.test(s));
assert.equal(methods.length, 4);
const transport = records('02', 'utils', '33ccc307f2c295e1a6490616aca93570f94c001d7b1912a45895d5053ef54f4c').find(
  (s) => s.startsWith('async actpost('),
);

function ruleFor(key, mode, quota) {
  const base = sharkPluginById(plugins[key]).defaultRule;
  if (key === '06')
    return {
      ...base,
      planting: true,
      priorityPlanting: 'jieqi',
      getJieQiSeed: true,
      purchaseJieQi: false,
      autoBuySeeds: false,
    };
  if (key === '02')
    return {
      ...base,
      enable_time: true,
      jq_steal_enable: true,
      jq_steal_other_hour: 0,
      jq_steal_plans: ['1-7=' + quota + ',0,0,0'],
    };
  return {
    ...base,
    garden_enable: false,
    farm_judge_score: mode === 'claim',
    seed_daily: mode === 'seasonal',
    score_reward: mode === 'seasonal',
    jieqi_enable: true,
    steal_seed: true,
    weekset: {
      ...base.weekset,
      week1: { ...base.weekset.week1, steal_way: 4, steal_list: { seed1: quota, seed2: 0, seed3: 0, seed4: 0 } },
    },
  };
}

// The ledger belongs to the account. The two plugins have separate caches and limits.
function account(priorPicks = 0) {
  let nextStart = stamp;
  const state = { stock: 0, picked: [], claimed: false, planted: 0, rated: 0, scoreRewards: 0 };
  const events = [];
  function round(key, mode, { stale = false, stop } = {}) {
    let reads = 0,
      halted = false;
    const calls = [],
      violations = [];
    function dispatch(path, p) {
      const [endpoint, query] = path.split('?');
      const fields = { ...Object.fromEntries(new URLSearchParams(query)), ...p };
      const act = fields.act;
      calls.push([endpoint, act]);
      assert.ok(!halted, 'request after host stop');
      if (fields.uid !== undefined) assert.equal(String(fields.uid), uid);
      if (fields.uin !== undefined) assert.equal(String(fields.uin), qq);
      if (fields.uIdx !== undefined) assert.equal(String(fields.uIdx), uid);
      if (fields.uinY !== undefined) assert.equal(String(fields.uinY), qq);
      if (endpoint === 'cgi_farm_seedhb' && Number(act) === 9) {
        const already = state.claimed && !(stale && reads === 0);
        reads++;
        return {
          ecode: 0,
          l_seed_ex: Number(already),
          score: 200,
          score_gift_ex: 0,
          seedList: structuredClone(seedList),
          beginTime: stamp - 86400,
          endTime: stamp + 86400,
        };
      }
      if (endpoint === 'cgi_farm_seedhb' && mode === 'seasonal') {
        if (Number(act) === 1) return { ecode: 0, tasks: [] };
        if (Number(act) === 4) return { ecode: 0, itemList: [], sun: 0 };
        if (Number(act) === 6) return { ecode: 0, skillList: [] };
        if (Number(act) === 18) {
          assert.equal(Number(p.id), 1);
          assert.equal(state.scoreRewards++, 0);
          log('score', 'accepted');
          return { ecode: 0, pkg: [] };
        }
      }
      if (endpoint === 'cgi_farm_seedhb' && Number(act) === 17) return { ecode: 0, advanceSeedList: [] };
      if (endpoint === 'cgi_farm_qzuan_query') return { ecode: 0 };
      if (endpoint === 'cgi_farm_get_virtualtools') return { ecode: 0, virtualtool: [] };
      if (endpoint === 'cgi_farm_getusercrop') return { crop: [] };
      if (endpoint === 'cgi_farm_getuserseed') return [stock(8, 1), stock(seed, state.stock)];
      if (endpoint === 'query' && String(act) === '2033006') return { ecode: 0, newland: [] };
      if (endpoint === 'cgi_farm_getFriendList') return [{ ...friend }];
      if (endpoint === 'cgi_farm_getstatus_filter') return { status: { [friend.uin]: {} } };
      if (endpoint === 'cgi_farm_index' && mode === 'pick') {
        assert.equal(String(fields.ownerId), friend.uId);
        return {
          user: { uId: friend.uId },
          farmlandStatus: [0, 1, 2].map(() => ({ a: seed, b: 6, s: 3, q: stamp - 90000 })),
        };
      }
      if (endpoint === 'cgi_farm_index')
        return {
          user: { uinLogin: qq, uId: uid, money: 0, coupon: 0, exp: 0 },
          farmlandStatus: [
            { a: state.planted, b: state.planted ? 1 : 0, q: stamp, s: 0, h: 1, g: 0, f: 0, j: 0, bitmap2: 0 },
          ],
        };
      if (endpoint === 'cgi_farm_plant' && act === 'getOutput') return { status: {} };
      const target = Number(fields.place);
      function log(action, outcome, place = null) {
        events.push({ key, action, place, outcome, stock: state.stock });
      }
      if ((endpoint === 'cgi_farm_seedhb' && Number(act) === 10) || endpoint === 'cgi_farm_steal_v2') {
        const collect = endpoint === 'cgi_farm_steal_v2';
        if (collect) {
          assert.equal(act, 'scrounge');
          assert.equal(String(fields.ownerId), friend.uId);
          assert.ok([0, 1, 2].includes(target));
          assert.equal(fields.mod, 'farmlandstatus');
        }
        const action = collect ? 'pick' : 'claim',
          place = collect ? target : null;
        if (stop) {
          halted = true;
          log(action, stop, place);
          return null;
        }
        if (collect ? state.picked.includes(target) : state.claimed) {
          log(action, 'duplicate', place);
          return { ecode: -100, direction: collect ? '这块地已经采过了' : '每日种子今天已经领取' };
        }
        if (collect && priorPicks + state.picked.length >= 10) {
          log(action, 'limit', place);
          return { ecode: -1, direction: '已达每日采集上限' };
        }
        state.stock++;
        if (collect) state.picked.push(target);
        else state.claimed = true;
        log(action, 'accepted', place);
        return collect
          ? [{ farmlandIndex: target, harvest: 1, isTerm24Seed: 1, seedId: seed }]
          : { ecode: 0, pkg: [{ id: seed, num: 1 }] };
      }
      if (endpoint === 'cgi_farm_judge_score_index') return { ecode: 0, draw: 0 };
      if (endpoint === 'cgi_farm_judge_score_draw') {
        assert.equal(state.rated++, 0);
        log('rating', 'accepted');
        return { ecode: 0 };
      }
      if (endpoint === 'cgi_farm_plant' && act === 'planting') {
        assert.equal(Number(fields.cId), seed);
        assert.equal(target, 0);
        assert.equal(state.planted, 0);
        assert.equal(state.stock, 1);
        state.stock--;
        state.planted = seed;
        log('plant', 'accepted', target);
        return { code: 1, ecode: 0, planttime: stamp };
      }
      assert.fail('unexpected ' + path + ' ' + JSON.stringify(p));
    }
    function checked(path, p) {
      try {
        return dispatch(path, p);
      } catch (error) {
        violations.push(error.message);
        throw error;
      }
    }
    return {
      calls,
      violations,
      start: nextStart,
      advance(seconds) {
        nextStart += seconds;
      },
      dispatch: checked,
      cgi: {
        async callShark(channel, path, p) {
          assert.ok(['nc', 'ncf'].includes(channel));
          const data = checked(path, p);
          if (halted)
            return {
              ok: false,
              data: null,
              message: stop,
              ...(stop === 'auth' ? { authExpired: true } : { freqCooldownUntil: stamp + 180 }),
            };
          return { ok: data?.ecode !== -100, data, message: data.direction ?? 'ok' };
        },
      },
    };
  }
  return { state, events, round };
}

async function drive(implementation, key, mode, round, quota) {
  try {
    return await execute(implementation, key, mode, round, quota);
  } finally {
    assert.deepEqual(round.violations, []);
  }
}

async function execute(implementation, key, mode, round, quota) {
  const rule = ruleFor(key, mode, quota);
  let clock = round.start;
  const now = () => clock,
    delay = async (s) => {
      clock += s;
      round.advance(s);
      assert.ok(clock < round.start + 3600, 'virtual clock exceeded one round');
    };
  const cache = new Map();
  const logs = [];
  if (implementation === 'original') {
    const env = {
      player: { uin: qq, uid, version: 'test', platform: 14, rule },
      cache,
      timestamp: now,
      delay,
      logger: { log: (m) => logs.push(m), warn: (m) => logs.push(m), error: (m) => logs.push(m) },
      ensureCropData() {},
      cropData: { [seed]: { name: '甲' } },
      time: {
        getTime: now,
        getDateString: () => day,
        getTimeString: () => '13:00:00',
        getDayOfWeek: () => 1,
        getHours: () => 13,
        getMinutes: () => 0,
        getSeconds: () => 0,
      },
      request: ({ url, data }) => round.dispatch(url.replace(/^\{!ncf?\}/, ''), data),
    };
    if (key === '02') {
      const rt = { stolen: 0, dayKey: day };
      const bindings =
        api.find((s) => s.startsWith('function authParams')) +
        '\nconst bizUtils={' +
        transport +
        '}; const ncApi={' +
        methods.join(',') +
        '};';
      await runInNewContext(bindings + '\n' + two + '\nstealCycle(false)', {
        ...env,
        rt,
        dayKey: () => day,
        STEAL_GROW_SECONDS: 68400,
        CYCLE_SECONDS: 900,
        WATCH_INTERVAL: 2,
        CN_DAY: '一二三四五六日',
        Date: class extends Date {
          constructor() {
            super(clock * 1000);
          }
        },
        syncStatus() {},
        addLog: (m) => logs.push(m),
      });
      return { confirmed: rt.stolen };
    }
    if (key === '06') {
      await runInNewContext(sixOnce + '\n' + sixTransport + '\nmain()', {
        ...env,
        ids: {},
        planting: {},
        props: null,
        seedList: [],
        backpackFruit: null,
        xiaowuInfo: null,
        sleep: [],
        reduceTime: { 0: { name: '普通土地', time: 1 } },
        fertilizerTools: [],
        utils: {
          getCropConfigs: () => [{ name: '甲', harvestNum: 1, cropGrow: '600,1800', nextText: '甲,乙' }],
          convertPkgToStr: () => '',
        },
      });
      return {};
    }
    if (mode === 'seasonal') {
      const endRound = new Error('scheduled next round');
      await assert.rejects(
        runInNewContext([utils, seasonal, request, 'jieqiMainLoop()'].join('\n'), {
          ...env,
          jieqiModel: {},
          sun_score: [200, 600, 1000, 1500, 2500, 5000, 8000],
          delay: async (seconds) => {
            if (seconds === 1800) throw endRound;
            await delay(seconds);
          },
        }),
        (e) => e === endRound,
      );
      return {};
    }
    const source =
      mode === 'pick'
        ? [ordinary, utils, scanner, seasonal, request, 'runJieqiStealRound()']
        : [ordinary, slim, utils, request, 'runMainLoopOnce()'];
    await runInNewContext(source.join('\n'), {
      ...env,
      state: {},
      mainLoopRunOnce: false,
      mainCropsName: ['甲', '乙', '丙', '丁'],
      cropsParames: {},
      seed_flag: {},
      shiguang_seed_id: [],
      VIP_API: { QUERY: '{!nc}query' },
      FRIEND_SCAN_MODE_PRIORITY: 'priority',
      FRIEND_SCAN_MODE_OPERABLE: 'operable',
      FRIEND_SCAN_MODE_ALL: 'all',
    });
    return { confirmed: JSON.parse(cache.get('jieqi_cache') ?? '{}').steal?.total ?? 0 };
  }
  if (key === '02') {
    let saved = structuredClone(EMPTY_JIEQI_STEAL_STATE);
    const runner = new SharkJieqiStealRunner({
      cgi: round.cgi,
      owner: () => ({ qq, uid }),
      now,
      delay: (ms) => delay(ms / 1000),
      readState: () => saved,
      saveState: (v) => {
        saved = v;
      },
      onAction() {},
    });
    const result = await runner.start(rule, () => true, false, 'plugin');
    return {
      confirmed: runner.snapshot('plugin').confirmed,
      reserved: saved.used[seed] ?? 0,
      limited: saved.limited,
      stopped: result.stopped,
    };
  }
  if (key === '06')
    return new LandPlantSession().run(
      { qq, uid, cgi: round.cgi, now, wait: delay, log() {}, crop: () => crop, readPlayerVersion: () => 'test' },
      rule,
    );
  let saved = {};
  const result = await new FarmHelperWork().step(
    mode === 'pick' ? 'steal' : mode === 'seasonal' ? 'seasonal' : 'ordinary',
    rule,
    {
      qq,
      uid,
      now,
      delay,
      active: () => true,
      vipLevel: () => 0,
      vipUntil: () => 0,
      crops: [crop],
      readCache: () => saved,
      saveCache: (v) => {
        saved = v;
      },
      cgi: round.cgi,
      nutrients: assert.fail,
      train: async () => undefined,
      log: (m) => logs.push(m),
    },
    true,
  );
  return {
    ...result,
    dailyMark: saved.dailySeed?.value,
    confirmed: JSON.parse(saved.jieqi_cache?.value ?? '{}').steal?.total ?? 0,
  };
}

for (const order of [
  ['02', '05'],
  ['05', '02'],
]) {
  test(order.join('→') + ' 同一好友三块同作物，逐地拒绝、余额与下一块', async () => {
    for (const impl of ['original', 'local']) {
      const sim = account(),
        counts = [];
      for (const [i, key] of order.entries()) {
        const r = await drive(impl, key, 'pick', sim.round(key, 'pick'), i === 0 ? 1 : 2);
        counts.push(r.confirmed);
        if (impl === 'local' && key === '02') {
          assert.equal(r.reserved, i === 0 ? 1 : 2);
          assert.equal(r.stopped, undefined);
        }
      }
      const expected = [
        [order[0], 0, 'accepted', 1],
        [order[1], 0, 'duplicate', 1],
        [order[1], 1, 'accepted', 2],
        [order[1], 2, 'accepted', 3],
      ];
      assert.deepEqual(
        sim.events.map((e) => [e.key, e.place, e.outcome, e.stock]),
        expected,
      );
      assert.deepEqual(
        counts,
        [1, 2],
      );
      assert.deepEqual(sim.state.picked, [0, 1, 2]);
      assert.equal(sim.state.stock, sim.state.picked.length);
    }
  });
}
for (const order of [
  ['05', '06'],
  ['06', '05'],
]) {
  for (const mode of ['claim', 'seasonal'])
    for (const stale of [false, true])
      test(
        order.join('→') + ' ' + mode + ' 当日节气种子 ' + (stale ? '旧标志返回已领' : '标志及时更新'),
        async () => {
          const traces = [];
          for (const impl of ['original', 'local']) {
            const sim = account();
            for (const [i, key] of order.entries()) {
              const r = await drive(impl, key, mode, sim.round(key, mode, { stale: i === 1 && stale }), 1);
              if (impl === 'local') {
                assert.equal(r.ok, !(i === 1 && stale), r.summary);
                if (key === '05') assert.equal(r.dailyMark, i === 0 ? day : undefined);
              }
            }
            const independent = (key) => (key === '06' ? 'plant' : mode === 'seasonal' ? 'score' : 'rating');
            const expected = [
              [order[0], 'claim', 'accepted'],
              [order[0], independent(order[0]), 'accepted'],
            ];
            if (stale) expected.push([order[1], 'claim', 'duplicate']);
            expected.push([order[1], independent(order[1]), 'accepted']);
            assert.deepEqual(
              sim.events.map((e) => [e.key, e.action, e.outcome]),
              expected,
            );
            assert.deepEqual(sim.state, {
              stock: 0,
              picked: [],
              claimed: true,
              planted: seed,
              rated: Number(mode === 'claim'),
              scoreRewards: Number(mode === 'seasonal'),
            });
            traces.push(sim.events);
          }
          assert.deepEqual(traces[0], traces[1]);
        },
      );
}

// Inject a host stop instead of a normal business refusal on the second plugin's first write.
for (const stop of ['auth', 'frequency']) {
  for (const [mode, first, second] of [
    ['pick', '05', '02'],
    ['pick', '02', '05'],
    ['claim', '05', '06'],
    ['claim', '06', '05'],
    ['seasonal', '06', '05'],
  ]) {
    test(first + '→' + second + ' ' + mode + ' ' + stop + ' 中止后续请求', async () => {
      const sim = account();
      await drive('local', first, mode, sim.round(first, mode), 1);
      const prior = structuredClone(sim.state),
        offset = sim.events.length;
      const round = sim.round(second, mode, { stale: true, stop });
      const result = await drive('local', second, mode, round, 2);
      assert.deepEqual(sim.state, prior);
      assert.deepEqual(
        sim.events.slice(offset).map((e) => [e.action, e.outcome]),
        [[mode === 'pick' ? 'pick' : 'claim', stop]],
      );
      assert.equal(result.stopped?.message ?? result.summary, stop);
      assert.equal(Boolean(result.stopped?.authExpired ?? result.authExpired), stop === 'auth');
      assert.equal(round.calls.at(-1)[0], mode === 'pick' ? 'cgi_farm_steal_v2' : 'cgi_farm_seedhb');
    });
  }
}

for (const order of [
  ['02', '05'],
  ['05', '02'],
]) {
  test(order.join('→') + ' 账号已有九次记录，服务端总上限阻止第三块', async () => {
    for (const impl of ['original', 'local']) {
      const sim = account(9);
      for (const [i, key] of order.entries()) {
        await drive(impl, key, 'pick', sim.round(key, 'pick'), i === 0 ? 1 : 2);
      }
      assert.deepEqual(
        sim.events.map((e) => [e.key, e.place, e.outcome, e.stock]),
        [
          [order[0], 0, 'accepted', 1],
          [order[1], 0, 'duplicate', 1],
          [order[1], 1, 'limit', 1],
        ],
      );
      assert.deepEqual(sim.state.picked, [0]);
    }
  });
}
