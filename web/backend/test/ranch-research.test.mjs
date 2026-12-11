import assert from 'node:assert/strict';
import test from 'node:test';
import { deflateSync } from 'node:zlib';
import { decodeDesktopPlantingSettings } from '../src/desktopPlantingImport.ts';
import { GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { MC_ACTIONS } from '../src/qq/actionRegistry.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { parseAnimals } from '../src/qq/gamedata.ts';
import { ranchShopAccount } from '../src/workers/modules/ranchShop.ts';
import { pickRanchResearchAnimal, ranchResearchCandidates, ranchResearchHouses, ranchResearchSlots } from '../src/workers/modules/ranchResearch.ts';
import { RanchEngine } from '../src/workers/ranchEngine.ts';

const actor = '80000000000000001';
const now = 1_800_000_000;
const path = (action) => new URL(MC_ACTIONS[action].url).pathname;
const slot = (index, animalid, endtime = now - 1) => ({ index, animalid, endtime });
const animals = parseAnimals(`<animals>
  <animal id="1100" name="雪怪" house="窝" houseLv="9" researchable="1" />
  <animal id="1101" name="三星彩狐" house="窝" houseLv="10" researchable="1" />
  <animal id="1102" name="经验动物" house="窝" houseLv="9" researchable="1" iscoinexp="1" />
  <animal id="1103" name="普通窝动物" house="窝" researchable="0" />
  <animal id="1605" name="食草龙" house="棚" houseLv="9" researchable="1" />
  <animal id="1606" name="三星棚动物" house="棚" houseLv="9" researchable="1" />
  <animal id="1607" name="高阶棚动物" house="棚" houseLv="11" researchable="1" />
</animals>`);
const animal = (id) => animals.find((entry) => entry.id === id);
const pasture = (den, shed, denLevel = 10, shedLevel = 9) => ({
  animal: [], items: { 2: { lv: denLevel }, 3: { lv: shedLevel } },
  user: { exp: 100 * 40 * 41, money: 50000 }, researchext: { den, shed },
});

function fixture(options = {}) {
  const requests = [];
  const actions = [];
  const log = [];
  const state = { after: [], research: [], quotes: [], upgrades: [] };
  const cgi = new CgiClient({
    uId: actor, now: () => now * 1000, ranchNow: () => now * 1000, gtk: () => '', syncServerUnixSec() {},
    async fetch(url, init) {
      const endpoint = new URL(url).pathname;
      const fields = Object.fromEntries(new URLSearchParams(init.body));
      requests.push([endpoint, fields]);
      let data;
      if (endpoint === path('GetMyPasture')) data = state.after.shift();
      if (endpoint === path('MCReSearch')) data = state.research.shift() ?? { ecode: 0 };
      if (endpoint === path('CheckWoPe')) data = fields.act ? state.quotes.shift() : state.upgrades.shift();
      if (data instanceof Response) return data;
      return new Response(JSON.stringify(data ?? {}));
    },
  });
  cgi.setPacing(false);
  const engine = new RanchEngine();
  const ctx = {
    cgi, uId: actor, qq: '970006', nowSec: () => now, whiteList: new Set(), friends: [],
    rawHighAnimals: null, rawBirds: [], gamedata: { animals, animal },
    global: { ...GLOBAL_DEFAULTS, safeMode: true },
    ranch: { ...RANCH_DEFAULTS, closeLoginSign: true, noMcFullBag: true, autoXunBao: false, autoBuyFood: false,
      myHelp: false, myPost: false, woAutoStock: false, peAutoStock: false, helpScan: false, ...options },
    log: (_, message) => log.push(message), noteAction: (message) => actions.push(message), onAuthExpired() {}, onStrike() {},
    refreshOwnPastureAfterHarvest: async () => {
      const reply = await cgi.getPastureEnter();
      return reply.ok && Array.isArray(reply.data?.animal) ? reply.data : null;
    },
  };
  return {
    engine, requests, log, actions, state, ctx, tick: (rawEnter) => engine.runCycle({ ...ctx, rawEnter }),
    upgrade: (snapshot) => engine.runHouseUpgrades({ ...ctx, currentAccount: () => ({
      level: ranchShopAccount(snapshot).level, money: snapshot.user.money,
    }) }, snapshot, (reply) => !reply.authExpired && !reply.freqCooldownUntil),
  };
}

test('科研在结束秒内跨过保存的日期时收取，整秒时钟保持原值', async () => {
  const { ctx, tick, state, requests } = fixture({ woResearch: false, peResearch: false });
  const occupied = pasture([slot(0, 1100, now)], []);
  let precise = now;
  ctx.friendClockSeconds = () => precise;
  await tick(occupied);
  assert.equal(requests.filter(([endpoint]) => endpoint === path('MCReSearch')).length, 0);
  precise += 0.25;
  state.after.push(pasture([], []));
  await tick(occupied);
  assert.deepEqual(requests.filter(([endpoint]) => endpoint === path('MCReSearch')).map(([, fields]) => fields.action), ['1']);
});

test('窝棚按数组顺序发送数字指令，首个到期位收取后按新 Enter 继续', async () => {
  const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({ WoResearch: '0', PeResearch: 0, WoResearchID: '01100' })));
  const { requests, actions, log, state, tick } = fixture({ woResearch: false, peResearch: true, woResearchTarget: '1101', ...ranchOptions });
  const denEmpty = slot(7, 0);
  const denExpired = slot(18, 1100);
  const denLocked = slot(4, 1101);
  const shedExpired = slot(6, 1605);
  const denRunning = slot(18, 1101, now + 5);
  state.after.push(
    pasture([denEmpty, denRunning, denLocked], [shedExpired]),
    pasture([denEmpty, denRunning, denLocked], [slot(6, 0)]),
  );
  assert.equal(await tick(pasture([denEmpty, denExpired, denLocked], [shedExpired])), true);
  const common = { farmTime: String(now), appid: '358', uIdx: actor };
  assert.deepEqual(requests, [
    [path('MCReSearch'), { ...common, aid: '1100', target: '0', action: '0', index: '0' }],
    [path('MCReSearch'), { ...common, aid: '0', target: '0', action: '1', index: '1' }],
    [path('GetMyPasture'), { ...common, flag: '1', newitem: '2' }],
    [path('MCReSearch'), { ...common, aid: '0', target: '1', action: '1', index: '0' }],
    [path('GetMyPasture'), { ...common, flag: '1', newitem: '2' }],
  ]);
  assert.deepEqual(actions, ['开始窝科研', '收获窝科研', '收获棚科研']);
  assert.deepEqual(log, ['开始科研 [雪怪]', '收获所有窝内科研动物', '收获所有棚内科研动物']);
});

test('已占科研槽缺少结束时间或明确为零时都按到期处理，按数组序号收取', async () => {
  for (const endtime of [undefined, 0]) {
    const { requests, tick, state } = fixture();
    state.after.push(pasture([], []));
    await tick(pasture([{ index: 8, animalid: '+$10000044c', endtime }], []));
    assert.deepEqual(requests.map(([endpoint]) => endpoint), [path('MCReSearch'), path('GetMyPasture')]);
    assert.equal(requests[0][1].action, '1');
    assert.equal(requests[0][1].index, '0');
  }
});

test('首页科研记录取编号低位、完整结束时间，棚内操作序号从零开始', async () => {
  const { state, ctx } = fixture();
  state.after.push(new Response('{"animal":[],"researchext":{"den":[{}],"shed":[{"index":9007199254740993,"animalid":"+$10000044c","endtime":4294967297}]}}'));
  const home = await ctx.refreshOwnPastureAfterHarvest();
  const [wo, pe] = ranchResearchHouses;
  assert.deepEqual(ranchResearchSlots(home, wo), [{ ordinal: 0, displayIndex: 0, animalId: 0, endTime: 0 }]);
  assert.deepEqual(ranchResearchSlots(home, pe), [{ ordinal: 0, displayIndex: 2, animalId: 1100, endTime: 4294967297 }]);
});

test('两边关闭自动科研仍收取，回读槽位未变时不重复写入或越过该槽', async () => {
  const { requests, actions, state, tick } = fixture();
  const same = pasture([slot(4, 1100, now - 1)], [slot(7, 1605)]);
  state.after.push(same);
  state.research.push({});
  assert.equal(await tick(same), true);
  assert.deepEqual(requests.map(([endpoint]) => endpoint), [path('MCReSearch'), path('GetMyPasture')]);
  assert.deepEqual(actions, ['收获窝科研']);
});

test('候选按 XML 的窝棚、建筑等级与科研资格筛选，随机遵从两套图鉴规则', (t) => {
  const [wo, pe] = ranchResearchHouses;
  const duplicate = [{ ...animals[0], researchable: false }, animals[0]];
  const firstById = id => duplicate.find(row => row.id === id);
  assert.deepEqual(ranchResearchCandidates(duplicate, wo, 9), [duplicate[1]]);
  assert.equal(pickRanchResearchAnimal('随机', wo, 9, duplicate, firstById), undefined);
  duplicate[0] = { ...animals[0], researchHouseLevel: 10 };
  assert.equal(pickRanchResearchAnimal('随机', wo, 9, duplicate, firstById), undefined);
  assert.equal(pickRanchResearchAnimal('随机', wo, 10, duplicate, firstById), duplicate[0]);
  assert.deepEqual(ranchResearchCandidates(animals, wo, 9).map(({ id }) => id), [1100]);
  assert.deepEqual(ranchResearchCandidates(animals, pe, 9).map(({ id }) => id), [1605, 1606]);
  const star = ({ id }) => id === 1101 || id === 1606;
  const random = t.mock.method(Math, 'random', () => 0.60);
  assert.equal(pickRanchResearchAnimal('自动选择', wo, 10, animals, animal, star)?.id, 1100);
  assert.equal(pickRanchResearchAnimal('0', pe, 9, animals, animal, star)?.id, 1605);
  random.mock.mockImplementation(() => 0.90);
  assert.equal(pickRanchResearchAnimal('随机', pe, 9, animals, animal, star)?.id, 1606);
  assert.equal(pickRanchResearchAnimal('1101', wo, 10, animals, animal, star)?.id, 1101);
  assert.equal(pickRanchResearchAnimal('1101', wo, 9, animals, animal, star), undefined);
  assert.equal(pickRanchResearchAnimal('1103', wo, 9, animals, animal, star), undefined);
  assert.equal(pickRanchResearchAnimal('不科研', wo, 10, animals, animal, star), undefined);
  assert.equal(RANCH_DEFAULTS.woResearchTarget, '1100');
  assert.equal(RANCH_DEFAULTS.peResearchTarget, '1605');
  assert.deepEqual(
    ranchResearchSlots(pasture([slot(40, 0), slot(20, 0)], [slot(7, 1605, now + 2)]), pe),
    [{ ordinal: 0, displayIndex: 9, animalId: 1605, endTime: now + 2 }],
  );
});

test('科研列表先交换整个目录再筛选，同级候选受其他窝棚的高等级记录影响', t => {
  const [wo] = ranchResearchHouses;
  const entries = [animals[0], animals[1], animals[4]].map((row, index) => ({ ...row, level: [1, 1, 9][index] }));
  const eligible = ranchResearchCandidates(entries, wo, 10);
  assert.deepEqual(eligible.map(row => row.id), [1101, 1100]);
  t.mock.method(Math, 'random', () => 0);
  assert.equal(pickRanchResearchAnimal('随机', wo, 10, entries, id => entries.find(row => row.id === id)), entries[1]);
});

test('科研余额错误进入共用恢复，首次排出售，随后暂停开新槽并保留同轮到期收取', async () => {
  const { requests, actions, log, state, tick, ctx } = fixture({ woResearch: true, peResearch: true });
  let shortages = 0;
  let paused = false;
  ctx.withResearchWork = run => run(() => { if (++shortages > 1) paused = true; });
  ctx.researchPaused = () => paused;
  const mixed = pasture([slot(0, 0), slot(1, 0)], [slot(0, 1605)]);
  state.research.push({ ecode: -11007 }, { ecode: '-$2aff' });
  state.after.push(pasture([slot(0, 0), slot(1, 0)], [slot(0, 0)]));
  await tick(mixed);
  assert.deepEqual(requests.map(([, fields]) => fields.action ?? 'enter'), ['0', '0', '1', 'enter']);
  assert.equal(shortages, 2);
  assert.deepEqual(actions, ['收获棚科研']);
  assert.deepEqual(log.filter(line => line.includes('金币不够')), Array(2).fill('科研 [雪怪] 失败：金币不够'));
  requests.length = 0;
  await tick(pasture([slot(0, 0)], [slot(0, 0)]));
  assert.deepEqual(requests, []);
  paused = false;
  await tick(pasture([slot(0, 0)], [slot(0, 0)]));
  assert.deepEqual(requests.map(([, { aid }]) => aid), ['1100', '1605']);
});

test('HTTP 失败夹带科研余额码时不会派发资金恢复', async () => {
  const { ctx, state, tick } = fixture({ woResearch: true });
  ctx.onStrike = assert.fail;
  state.research.push(new Response(JSON.stringify({ ecode: -11007, direction: '金币不足' }), { status: 503 }));
  await tick(pasture([slot(0, 0)], []));
});

test('科研扩槽通过建筑报价及升级，普通升级在 8 级停，报价门槛逐项验证', async () => {
  const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({ UpWoKY: '', UpPeKY: 'false' })));
  const { requests, actions, state, tick, upgrade } = fixture({ upWo: true, upPe: true, upWoKy: true, upPeKy: false, ...ranchOptions });
  const snapshot = pasture([], [], 8, 9);
  await tick(snapshot);
  assert.deepEqual(requests, []);
  for (const quote of [
    { level: 41, money: 50000, iscdtime: false },
    { level: 40, money: 50001, iscdtime: false },
    { level: 40, money: 50000, iscdtime: true },
    { level: 40, money: 50000, iscdtime: '0' },
    { level: 40, money: 50000, iscdtime: 'false' },
    { level: 40, money: 0, iscdtime: false },
  ]) {
    state.quotes.push(quote);
    await upgrade(snapshot);
  }
  const common = { farmTime: String(now), appid: '358', uIdx: actor };
  const query = [path('CheckWoPe'), { ...common, type: '2', act: 'query', level: '9' }];
  assert.deepEqual(requests, Array(6).fill(query));
  assert.deepEqual(actions, []);
  requests.length = 0;
  state.quotes.push({ level: '40', money: '50000', iscdtime: '' });
  state.upgrades.push({ code: 1, 2: { lv: 10 }, 3: { lv: 8 } });
  state.after.push(pasture([], [], 8, 10));
  await upgrade(snapshot);
  assert.deepEqual(requests, [query,
    [path('OpenWoPe'), { ...common, type: '2' }],
    [path('GetMyPasture'), { ...common, flag: '1', newitem: '2' }],
  ]);
  assert.deepEqual(actions, ['升级棚']);
  requests.length = 0;
  await upgrade(pasture([], [], 13, 13));
  assert.deepEqual(requests, []);
});

test('窝棚均按已解码报价决定升级，部分 HTTP 响应和过期授权不采用报价', async () => {
  for (const type of ['1', '2']) {
    for (const [status, extra, submits] of [[200, { ecode: -7 }, true], [206, { ecode: -7 }, false],
      [503, {}, false], [200, { ecode: -7, iscdtime: '0' }, false],
      [200, { errorContent: '请重新登录', ecode: -7 }, false]]) {
      const { requests, state, upgrade } = fixture({ upWo: type === '1', upPe: type === '2', upPeKy: false, upWoKy: false });
      state.quotes.push(new Response(JSON.stringify({ level: 40, money: 50000, ...extra }), { status }));
      const home = pasture([], [], 3, 6);
      state.after.push(home);
      await upgrade(home);
      assert.deepEqual(requests.filter(([url, form]) => url === path('OpenWoPe') && !form.act).map(([, form]) => form.type),
        submits ? [type] : [], JSON.stringify([type, status, extra]));
    }
  }
});

test('有效首页缺建筑子键时按零级报价，显式 null 按窝二棚三级报价', async () => {
  for (const [items, expected] of [[{}, ['0', '0']], [{ 2: { lv: 4 } }, ['4', '0']],
    [null, ['2', '3']], [[null, null, { lv: 7 }], ['2', '3']], [false, ['2', '3']], ['8', ['2', '3']]]) {
    const { requests, upgrade } = fixture({ upWo: true, upPe: true, upWoKy: false, upPeKy: false });
    await upgrade({ ...pasture([], []), items, serverTime: { time: now } });
    assert.deepEqual(requests.map(([, form]) => [form.act, form.type, form.level]),
      expected.map((level, i) => ['query', String(i + 1), level]));
  }
});

test('导入普通窝棚升级开关后只对启用的建筑报价和升级', async () => {
  for (const [wo, pe, types] of [[0, 'false', ['2']], ['0', '', ['1']], [null, 0, []]]) {
    const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({ UpWo: wo, UpPe: pe })));
    const { requests, state, upgrade } = fixture({ upWo: !types.includes('1'), upPe: !types.includes('2'), ...ranchOptions });
    const home = pasture([], [], 3, 6);
    state.quotes.push({ level: 40, money: 50000, iscdtime: false });
    state.upgrades.push({ code: 1 });
    state.after.push(home);
    await upgrade(home);
    assert.deepEqual(requests.filter(([, form]) => form.act === 'query').map(([, form]) => form.type), types);
    assert.deepEqual(requests.filter(([, form]) => form.type && !form.act).map(([, form]) => form.type), types);
    assert.equal(requests.filter(([endpoint]) => endpoint === path('GetMyPasture')).length, types.length);
  }
});

test('窝升级成功回执的 2.lv 决定本批棚报价，八级跳过普通升级，科研升级仍查询新等级', async () => {
  for (const [research, code, expected] of [[false, 1, []], [true, 1, ['8']], [false, 0, ['6']]]) {
    const { requests, state, upgrade } = fixture({ upWo: true, upPe: true, upPeKy: research });
    state.quotes.push({ level: 40, money: 50000, iscdtime: false });
    state.upgrades.push({ code, 2: { lv: '+$100000008' }, 3: { lv: 4 }, '2.lv': 9 });
    state.after.push(pasture([], [], 4, 8));
    await upgrade(pasture([], [], 3, 6));
    assert.deepEqual(requests.filter(([, form]) => form.type === '2' && form.act === 'query').map(([, form]) => form.level), expected);
    assert.equal(requests.at(-1)[0], path('GetMyPasture'));
  }
});

test('窝棚升级仅按成功回执的 money 记录金币，首笔回执金额不扣减棚的报价余额', async () => {
  const { requests, actions, log, state, upgrade } = fixture({ upWo: true, upPe: true });
  const quote = { level: 40, money: 50000, iscdtime: false };
  const home = pasture([], [], 3, 6);
  state.quotes.push(quote, quote);
  state.upgrades.push(new Response('{"code":1,"ecode":-7,"money":9007203549708286,"2.lv":6}'), { code: 1, money: 0 });
  state.after.push(home);
  await upgrade(home);
  assert.deepEqual(log, ['升级窝等级成功 金币-2', '升级棚等级成功 金币0']);
  assert.equal(requests.find(([, form]) => form.type === '2' && form.act === 'query')[1].level, '0');
  assert.deepEqual(actions, ['升级窝', '升级棚']);
  assert.deepEqual(requests.map(([, form]) => form.act ?? (form.type ? 'upgrade' : 'enter')),
    ['query', 'upgrade', 'query', 'upgrade', 'enter']);

  log.length = 0;
  state.quotes.push(quote, quote);
  state.upgrades.push({ code: 0, money: 99 }, { code: 1 });
  state.after.push(home);
  await upgrade(home);
  assert.deepEqual(log, ['升级棚等级成功 金币0']);
});
