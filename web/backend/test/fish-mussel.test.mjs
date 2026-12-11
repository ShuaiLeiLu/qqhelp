import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { test } from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { parseOtherXml } from '../src/qq/gamedata.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { confirmedFishHarvest, desktopFishHarvestSlots } from '../src/workers/modules/fishHarvest.ts';
import { runDesktopFishPair } from '../src/workers/modules/fishPair.ts';
import { DesktopFishExtras } from '../src/workers/modules/fishPieces.ts';
import { runDesktopMussel } from '../src/workers/modules/mussel.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const now = 1_700_000_000;
const uid = '1234567890123';
const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data }, raw: '', message: 'ok' });
const unknown = { ok: false, data: null, raw: '', message: 'no reply' };
const tool = (id, num = 1) => ({ type: 37, id, num });
const xml = parseOtherXml(readFileSync(new URL('../../../xml/other.xml', import.meta.url), 'utf8'));
const game = { fish: (id) => xml.fishes.get(id), fishes: () => [...xml.fishes.values()], fishPoolLevels: () => xml.fishPools };

function desktop(responses) {
  const calls = [];
  const actions = [];
  const cgi = {
    async callNCOnce(name, params) {
      calls.push([name, params]);
      return responses[name]?.(params) ?? ok();
    },
  };
  const setup = { cgi, uid, now: () => now, onAction: (label) => actions.push(label) };
  return { calls, actions, setup, run: (coupon = 300) => runDesktopMussel({ ...setup, farmIndex: { user: { coupon } } }) };
}

test('桌面点券门槛和严格到期时间，无论生产标志如何先收已有珍珠', async () => {
  const run = desktop({ NCMussleHome: () => ok({ pearl: 2, isSick: false, productEndTime: now, canProduct: 1 }) });
  await run.run(299);
  assert.deepEqual(run.calls, []);
  await run.run('300');
  assert.deepEqual(run.calls, [['NCMussleHome', { ownerId: uid }], ['NCMussleHarvest', {}]]);
  assert.deepEqual(run.actions, ['在 珍珠蚌 收获珍珠+0']);
});

test('桌面先收珍珠再按背包顺序治病，健康过期才喂食', async () => {
  const sick = desktop({
    NCMussleHome: () => ok({ pearl: '4', isSick: 2, productEndTime: now - 1 }),
    NCMussleTool: () => ok({ virtualtool: [tool(291, 0), tool(289, 2), tool(290)] }),
  });
  await sick.run();
  assert.deepEqual(sick.calls.slice(1), [['NCMussleHarvest', {}], ['NCMussleTool', {}], ['NCMussleSick', { id: 289 }]]);

  const hungry = desktop({
    NCMussleHome: () => ok({ pearl: 0, isSick: '0', productEndTime: now - 1 }),
    NCMussleTool: () => ok({ virtualtool: [tool(287, 0), tool(285), tool(288)] }),
  });
  await hungry.run();
  assert.deepEqual(hungry.calls.at(-1), ['NCMussleFeed', { id: 285 }]);
});

test('桌面空库存买一份普通蚌食，购买未确认时不连带喂食', async () => {
  const run = desktop({
    NCMussleHome: () => ok({ pearl: 0, isSick: 0, productEndTime: now - 1 }),
    NCMussleTool: () => ok({ virtualtool: [tool(285, 0)] }),
    NCMussleBuy: () => unknown,
  });
  assert.equal(await run.run(), unknown);
  assert.deepEqual(run.calls.slice(1), [['NCMussleTool', {}], ['NCMussleBuy', { id: 285, num: 1 }]]);
  assert.deepEqual(run.actions, []);
});

test('桌面营养液按货架编号与实时珍珠余额兑换，刷新使用独立动作', async () => {
  const row = (id, index, ex, exnum = 0) => ({ id, index, ex, exnum, type: 37 });
  let scans = 0;
  const run = desktop({
    MyFish: () => ok({ pearl: 100, lv: 11 }),
    NCFishHistory: () => ok({ list: [], flag: {} }),
    NCFishPiece: () => ++scans === 1
      ? ok({ list: [row(276, 2, 60), row(275, 3, 50), row(275, 4, 40, 1)], n: 0, free_times: 5 })
      : ok({ list: [row(275, 7, 40)], n: 1, free_times: 5 }),
    NCMussleGift: ({ id }) => ok({ pearl: id === 2 ? 40 : 0 }),
  });
  await new DesktopFishExtras().runShop({ ...run.setup, game, exchange: '白色&黄色营养液' });
  assert.deepEqual(run.calls, [['MyFish', { ownerId: uid }], ['NCFishPiece', {}],
    ['NCMussleGift', { id: 2 }], ['NCMussleRef', {}], ['NCFishPiece', {}], ['NCMussleGift', { id: 7 }]]);
});

test('桌面图鉴用收获数量计算星级，从系列标志选择奖励档位', async () => {
  const counts = [[1, 4, 1, 0, 0], [5, 9, 10, 0, 0], [10, 11], [9, 10], [10]];
  const fishes = counts.flatMap((group, series) => group.map((count, index) => ({ id: (series + 1) * 10 + index, bookSeries: series + 1, count })));
  const run = desktop({
    MyFish: () => ok({ lv: 11 }),
    NCFishHistory: () => ok({ list: fishes.map((fish) => ({ fid: fish.id, num: fish.count })), flag: { 1: 0, 2: 2, 3: 6, 4: 6, 5: 7, 6: 0 } }),
  });
  const extras = new DesktopFishExtras();
  const input = { ...run.setup, game: { ...game, fishes: () => fishes } };
  await extras.runBook(input);
  await extras.runBook(input);
  assert.equal(run.calls.filter(([name]) => name === 'NCFishHistory').length, 1);
  assert.deepEqual(run.calls.filter(([name]) => name === 'NCFishGetBookGift'), [
    ['NCFishGetBookGift', { act: 'series', id: 3, type: 3 }],
    ['NCFishGetBookGift', { act: 'series', id: 2, type: 2 }], ['NCFishGetBookGift', { act: 'series', id: 1, type: 1 }],
  ]);
  extras.resetBook();
  await extras.runBook(input);
  assert.equal(run.calls.filter(([name]) => name === 'NCFishHistory').length, 2);
});

test('桌面免费抽奖严格晚于服务器时间戳且每日最多五次，合成每种每轮一次', async () => {
  for (const [free, stamp, expected] of [[4, now - 1, true], [4, now, false], [5, now - 1, false], [undefined, now - 1, false]]) {
    const pool = { lv: 11, piece: [{ fid: 108, num: 11 }, { fid: 109, num: 4 }, { fid: 1, num: 500 }] };
    const run = desktop({
      MyFish: () => ok(pool),
      NCFishHistory: () => ok({ list: [], flag: {} }),
      NCFishPiece: () => ok({ free_times: free, free_stamp: stamp }),
    });
    const extras = new DesktopFishExtras();
    await extras.runCompose({ ...run.setup, game, pool });
    await extras.runShop({ ...run.setup, game, pool });
    assert.deepEqual(run.calls.filter(([name]) => name === 'NCFishMaker'), [['NCFishMaker', { id: 108 }]]);
    assert.deepEqual(run.calls.filter(([name]) => name === 'NCFishUsePearl'), expected ? [['NCFishUsePearl', { free: 1 }]] : []);
  }
});

test('桌面抽奖定时器按到期等值发包，使用抽奖回包续约并停止于当天第五次', async () => {
  let seconds = now;
  let used = 3;
  const run = desktop({
    MyFish: () => ok({ lv: 11 }),
    NCFishHistory: () => ok({ list: [], flag: {} }),
    NCFishPiece: () => ok({ free_times: used, free_stamp: now + 1 }),
    NCFishUsePearl: () => ok({ free_times: ++used, free_stamp: seconds + 10 }),
  });
  const extras = new DesktopFishExtras();
  const setup = { ...run.setup, game, now: () => seconds };
  const writes = () => run.calls.filter(([name]) => name === 'NCFishUsePearl');
  await extras.runShop(setup);
  await extras.runDueDraw(setup);
  assert.deepEqual(writes(), []);
  seconds++;
  await Promise.all([extras.runDueDraw(setup), extras.runDueDraw(setup)]);
  assert.deepEqual(writes(), [['NCFishUsePearl', { free: 1 }]]);
  assert.equal(extras.freeDrawDue(seconds + 9), false);
  seconds += 10;
  await extras.runDueDraw(setup);
  assert.deepEqual(run.calls.slice(-2), [['NCFishUsePearl', { free: 1 }], ['NCFishUsePearl', { free: 1 }]]);
  assert.equal(extras.freeDrawDue(seconds + 100), false);
});

test('桌面定时抽奖未确认时不重发同一窗口，商店回读新窗口后恢复', async () => {
  let seconds = now;
  let next = now + 1;
  let writes = 0;
  const run = desktop({
    MyFish: () => ok({ lv: 11 }),
    NCFishHistory: () => ok({ list: [], flag: {} }),
    NCFishPiece: () => ok({ free_times: 2, free_stamp: next }),
    NCFishUsePearl: () => { writes++; return unknown; },
  });
  const extras = new DesktopFishExtras();
  const setup = { ...run.setup, game, now: () => seconds };
  await extras.runShop(setup);
  seconds += 2;
  assert.equal(await extras.runDueDraw(setup), unknown);
  await extras.runDueDraw(setup);
  await extras.runShop(setup);
  assert.equal(writes, 1);
  next = seconds + 1;
  await extras.runShop(setup);
  assert.equal(extras.freeDrawDue(next), true);
  extras.resetBook();
  assert.equal(extras.freeDrawDue(next), false);
});

test('账号鱼塘时钟使用农场时间，休息不发包，抽奖到点而养蚌只在过期且点券够时执行', async () => {
  let seconds = now;
  const run = desktop({
    MyFish: () => ok({ lv: 11 }),
    NCFishHistory: () => ok({ list: [], flag: {} }),
    NCFishPiece: () => ok({ free_times: 4, free_stamp: now + 1 }),
    NCFishUsePearl: () => ok({ free_times: 5, free_stamp: now + 50 }),
    NCMussleHome: () => ok({ isSick: 0, level: 3, pearl: 1, productEndTime: now + 1 }),
    NCMussleTool: () => ok({ virtualtool: [tool(285)] }),
    NCMussleFeed: () => ok({ productEndTime: seconds + 3600 }),
  });
  const cgi = { ...run.setup.cgi, setPacing() {} };
  const session = { uId: uid, qq: '90101', loggedIn: true, authMode: () => 'oauth', now: () => 1, farmNow: () => seconds * 1000 };
  const worker = new AccountWorker(1, session, cgi, game, { push() {} }, { ...FARM_DEFAULTS, autoMussels: true }, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
  worker.hydrateFishPoolData({ open: 1, reg: 1, lv: 11 });
  worker.hydrateMusselData({ isSick: 0, level: 3, pearl: 1, productEndTime: now + 1 });
  worker.lastRawFarm = { user: { coupon: 299 } };
  await worker.farmEngine.fishExtras.runShop({ ...run.setup, cgi, game, now: () => seconds });
  run.calls.length = 0;
  seconds++;
  await worker.checkFarmFishClock();
  assert.deepEqual(run.calls, []);
  worker.status.state = 'working';
  worker.manualWork.farm = true;
  worker.workPhase.farm = { state: 'working', revision: 1 };
  await worker.checkFarmFishClock();
  assert.deepEqual(run.calls, [['NCFishUsePearl', { free: 1 }]]);
  seconds++;
  await worker.checkFarmFishClock();
  assert.equal(run.calls.length, 1);
  worker.lastRawFarm.user.coupon = 300;
  await Promise.all([worker.checkFarmFishClock(), worker.checkFarmFishClock()]);
  assert.deepEqual(run.calls.slice(1), [['NCMussleHome', { ownerId: uid }], ['NCMussleHarvest', {}],
    ['NCMussleTool', {}], ['NCMussleFeed', { id: 285 }]]);
  assert.equal(worker.snapshot().farm.fish.musselState, '产珠中 · 剩60分');
  await worker.checkFarmFishClock();
  assert.equal(run.calls.length, 5);
});

test('买普通蚌食失败后读自家余额，定时养护在主页确认 300 点券时按原到期时间恢复', async () => {
  let farmHome = ok({ user: { uId: uid, coupon: '299' } });
  let foodAvailable = false;
  const run = desktop({
    NCMussleHome: () => ok({ isSick: 0, pearl: 0, productEndTime: now - 1 }),
    NCMussleTool: () => ok({ virtualtool: foodAvailable ? [tool(285)] : [] }),
    NCMussleBuy: () => ({ ...unknown, data: { ecode: 5 } }),
    NCMussleFeed: () => ok({ productEndTime: now + 3600 }),
  });
  const cgi = {
    ...run.setup.cgi, setPacing() {},
    async getFarmIndex() { run.calls.push(['farm home']); return farmHome; },
  };
  const session = { uId: uid, qq: '90101', loggedIn: true, authMode: () => 'oauth', now: () => 1, farmNow: () => now * 1000 };
  const worker = new AccountWorker(1, session, cgi, game, { push() {} }, { ...FARM_DEFAULTS, autoMussels: true }, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
  worker.hydrateFishPoolData({ open: 1, reg: 1, lv: 11 });
  worker.hydrateMusselData({ isSick: 0, pearl: 0, productEndTime: now - 1 });
  worker.rememberOwnFarmHome({ user: { uId: uid, coupon: 400 } });
  worker.status.state = 'working';
  worker.manualWork.farm = true;
  worker.workPhase.farm = { state: 'working', revision: 1 };

  await worker.checkFarmFishClock();
  assert.deepEqual(run.calls, [['NCMussleHome', { ownerId: uid }], ['NCMussleTool', {}],
    ['NCMussleBuy', { id: 285, num: 1 }], ['farm home']]);
  assert.equal(worker.musselFeedingPaused, true);
  assert.equal(worker.musselDeadline, now - 1);

  run.calls.length = 0;
  farmHome = ok({ user: { uId: '90102', coupon: 500 } });
  await worker.readOwnFarmHome(() => true);
  farmHome = ok({ user: { uId: uid, coupon: '299' } });
  await worker.readOwnFarmHome(() => true);
  await worker.checkFarmFishClock();
  assert.deepEqual(run.calls, [['farm home'], ['farm home']]);
  assert.equal(worker.musselFeedingPaused, true);

  farmHome = ok({ user: { uId: uid, coupon: '300' } });
  await worker.readOwnFarmHome(() => true);
  foodAvailable = true;
  await worker.checkFarmFishClock();
  assert.deepEqual(run.calls.slice(2), [['farm home'], ['NCMussleHome', { ownerId: uid }],
    ['NCMussleTool', {}], ['NCMussleFeed', { id: 285 }]]);
  assert.equal(worker.musselFeedingPaused, false);
  assert.equal(worker.musselDeadline, now + 3600);
});

test('常规养蚌购买失败会回读余额，频控后交还外层处理', async () => {
  const failure = { ...unknown, freqCooldownUntil: now + 90 };
  for (const [rejected, expectedReads] of [[unknown, 1], [failure, 0]]) {
    const run = desktop({
      NCMussleHome: () => ok({ isSick: 0, productEndTime: now - 1 }),
      NCMussleTool: () => ok({ virtualtool: [] }),
      NCMussleBuy: () => rejected,
    });
    let balanceReads = 0;
    const cgi = new Proxy(run.setup.cgi, { get: (target, key) => target[key] ?? (async () => unknown) });
    await new FarmEngine().runCycle({
      cgi, uId: uid, qq: '90101', gamedata: game,
      farm: { ...FARM_DEFAULTS, closeLoginSign: true, myHelp: false, autoMussels: true, autoExchangeMussel: false, autoBuyFish: false },
      global: { ...GLOBAL_DEFAULTS, safeMode: true }, whiteList: new Set(),
      rawFarmIndex: { user: { coupon: 300 } }, rawTimeLands: [], rawFishList: [], fishPoolLevel: 11,
      rawHive: null, rawWish: null, rawEssence: null, friends: [], nowSec: () => now,
      async onMusselFoodPurchaseFailed() { balanceReads++; },
      log() {}, noteAction() {}, onAuthExpired() {}, onStrike() {},
    });
    assert.equal(balanceReads, expectedReads);
    assert.deepEqual(run.calls.filter(([name]) => name.startsWith('NCMussle')), [
      ['NCMussleHome', { ownerId: uid }], ['NCMussleTool', {}], ['NCMussleBuy', { id: 285, num: 1 }],
    ]);
  }
});

test('桌面升级所需碎片使用原版鱼池等级表及背包鱼苗，不使用成鱼库存', async () => {
  assert.deepEqual(xml.fishPools[0], { level: 11, capacity: 6, requiredFry: [{ id: 108, quantity: 1 }] });
  assert.equal(xml.fishPools.at(-1).level, 63);
  const stock = { ok: true, data: [{ type: 23, fId: 108, amount: 2 }, { type: 25, fId: 109, amount: 99 }], raw: '', message: 'ok' };
  const run = desktop({
    MyFish: () => ok({ lv: 11, pearl: 100 }),
    NCFishHistory: () => ok({ list: [], flag: {} }), NCBag: () => stock,
    NCFishPiece: () => ok({ list: [{ id: 108, index: 3, ex: 2, exnum: 0, type: 89 },
      { id: 109, index: 4, ex: 2, exnum: 0, type: 89 }, { id: 192, index: 5, ex: 2, exnum: 0, type: 89 }], n: 1 }),
    NCMussleGift: () => ok({ pearl: 98 }),
  });
  await new DesktopFishExtras().runShop({ ...run.setup, game, exchange: '升级所需稀有鱼碎片' });
  assert.deepEqual(run.calls.filter(([name]) => name === 'NCMussleGift'), [['NCMussleGift', { id: 4 }]]);
  assert.ok(run.calls.some(([name]) => name === 'NCBag'));

  stock.data[0].amount = 1;
  run.calls.length = 0;
  await new DesktopFishExtras().runShop({ ...run.setup, game, exchange: '升级所需稀有鱼碎片' });
  assert.deepEqual(run.calls.filter(([name]) => name === 'NCMussleGift'), [['NCMussleGift', { id: 3 }], ['NCMussleGift', { id: 4 }]]);
});

test('桌面未三星碎片按图鉴收获次数筛选，写入未确认时立即收住', async () => {
  const run = desktop({
    MyFish: () => ok({ lv: 11, pearl: 100 }),
    NCFishHistory: () => ok({ list: [{ fid: 108, num: 10 }, { fid: 109, num: 9 }], flag: {} }),
    NCFishPiece: () => ok({ list: [9000, 108, 109, 110].map((id, index) => ({ id, index, exnum: 0, ex: 25, type: 89 })), n: 0, free_times: 5 }),
    NCMussleGift: () => unknown,
  });
  const extras = new DesktopFishExtras();
  await extras.runBook({ ...run.setup, game });
  assert.equal(await extras.runShop({ ...run.setup, game, exchange: '未三星鱼碎片' }), unknown);
  assert.deepEqual(run.calls.slice(-1), [['NCMussleGift', { id: 2 }]]);
  assert.deepEqual(run.actions, []);
});

test('桌面升级鱼塘要求当前档所需鱼苗在背包，并在成功后回读真实等级', async () => {
  for (const [level, amount, expected] of [[12, 0, false], [12, 1, true], [63, 1, false]]) {
    let currentLevel = level;
    const run = desktop({
      MyFish: () => ok({ lv: currentLevel }),
      NCBag: () => ({ ...ok(), data: [{ type: 23, fId: 109, amount }] }),
      NCFishHistory: () => ok({ list: [], flag: {} }),
      NCLevelUpPool: () => { currentLevel = 13; return ok(); },
    });
    const upgraded = await new DesktopFishExtras().runUpgrade({ ...run.setup, game, upgrade: true }, currentLevel);
    assert.equal(run.calls.some(([name]) => name === 'NCLevelUpPool'), expected);
    assert.equal(upgraded.level, expected ? 13 : level);
    assert.equal(run.calls.some(([name]) => name === 'NCBag'), level !== 63);
  }
});

test('桌面鱼图鉴和珍珠抽奖发送原版 action 及字段，不把系列编号当作奖励档位', async () => {
  const requested = [];
  const cgi = new CgiClient({
    now: () => now * 1000, gtk: () => '',
    async fetch(url, init) {
      const target = new URL(url);
      const params = new URLSearchParams(init.body);
      const endpoint = target.pathname.split('/').at(-1);
      requested.push([endpoint, params.get('act'), params.get('type'), params.get('id'), params.get('free'), target.searchParams.get('type')]);
      const reply = {
        cgi_fish_index: { lv: 11 },
        cgi_fish_history_list: { ecode: 0, list: [{ fid: 108, num: 10 }, { fid: 109, num: 10 }], flag: { 1: 6 } },
        cgi_fish_piece: { ecode: 0, list: [], free_times: 4, free_stamp: now - 1 },
      }[endpoint] ?? { ecode: 0 };
      return { ok: true, status: 200, text: async () => JSON.stringify(reply) };
    },
  });
  const extras = new DesktopFishExtras();
  await extras.runBook({ cgi, game, onAction() {} });
  await extras.runShop({ cgi, game, uid, now: () => now, onAction() {} });
  assert.deepEqual(requested, [
    ['cgi_fish_history_list', null, null, null, null, '2'],
    ['cgi_fish_piece', 'series', '3', '1', null, null],
    ['cgi_fish_index', null, null, null, null, null],
    ['cgi_fish_piece', null, null, null, null, null],
    ['cgi_fish_pearl_gift', null, null, null, '1', '1'],
  ]);
});

test('农场正常工作入口对空鱼塘执行免费抽奖，养蚌开关独立', async () => {
  const actions = [];
  const requests = [];
  const cgi = new Proxy({
    async callNCOnce(name, params) {
      requests.push([name, params]);
      return {
        MyFish: ok({ lv: 11, pearl: 0, piece: [] }),
        NCFishHistory: ok({ list: [], flag: {} }),
        NCFishPiece: ok({ free_times: 2, free_stamp: now - 1 }),
        NCFishUsePearl: ok(),
      }[name] ?? unknown;
    },
  }, { get: (target, key) => target[key] ?? (async () => unknown) });
  assert.equal(await new FarmEngine().runCycle({
    cgi, uId: uid, qq: '1002', gamedata: game,
    farm: { ...FARM_DEFAULTS, closeLoginSign: true, myHelp: false, autoMussels: false, autoExchangeMussel: false },
    global: { ...GLOBAL_DEFAULTS, safeMode: true }, whiteList: new Set(),
    rawFarmIndex: null, rawTimeLands: [], rawFishList: [], fishPoolLevel: 11, rawHive: null, rawWish: null,
    rawEssence: null, friends: [], nowSec: () => now, log() {}, noteAction: (action) => actions.push(action), onAuthExpired() {}, onStrike() {},
  }), true);
  assert.ok(actions.includes('鱼塘免费抽奖成功'));
  assert.deepEqual(requests.filter(([name]) => /^NC(?:Mussle|FishUsePearl)/.test(name)), [['NCFishUsePearl', { free: 1 }]]);
});

test('桌面收鱼从原始可收数量选槽位，保留稀有鱼并逐槽确认批量回包', () => {
  assert.equal(xml.fishes.get(108).rare, true);
  const fish = [{ i: 0, fid: 1, o: '7' }, { i: 1, fid: 108, o: 2 }, { i: 5, fid: 1, o: 0 }, { fid: 1, o: 1 }];
  const rare = (id) => xml.fishes.get(id)?.rare;
  assert.deepEqual(desktopFishHarvestSlots(fish, true, rare), [0]);
  assert.deepEqual(desktopFishHarvestSlots(fish, false, rare), [0, 1]);
  const reply = { ...ok(), data: [{ index: 0, code: 1 }, { index: 1, code: -1 }, { index: 5, code: 1 }, { index: 0, code: 1 }] };
  assert.deepEqual(confirmedFishHarvest(reply, [0, 1]), [0]);
});

test('桌面配对优先用稀有鱼，公鱼随机取候选，母鱼领取和入槽按回包槽位', async () => {
  const run = desktop({ NCFishPDHome: () => ok({
    male_stamp: now, list: [], pair_list: [{ id: 17 }, { id: 29 }],
    fmale_stamp: now, fmale_stamp2: now, fmale_stamp3: now + 1,
    fish_pair: [{ id: 0, stamp: 0 }, { id: 34, stamp: 0 }, { id: 35, stamp: 0 }],
  }) });
  const result = await runDesktopFishPair({
    ...run.setup, random: () => 0.75,
    fish: [{ i: 0, fid: 1, sex: 1 }, { i: 1, fid: 108, sex: 1 }, { i: 2, fid: 1, sex: 2 }],
    rare: (id) => xml.fishes.get(id)?.rare,
  });
  assert.deepEqual([...result.moved], [1, 2]);
  assert.deepEqual(run.calls, [['NCFishPDHome', {}], ['NCFishPutIn', { type: 1, index: 1 }], ['NCFishGet', { id: 29 }],
    ['NCFishPutIn', { type: 2, index: 2, box: 1 }], ['NCFishGet', { type: 2, box: 2 }]]);

  const noChoices = desktop({ NCFishPDHome: () => ok({ list: [{ fid: 108 }], pair_list: [], fish_pair: [] }) });
  await runDesktopFishPair({ ...noChoices.setup, random: () => 0.75, fish: [], rare: () => false });
  assert.deepEqual(noChoices.calls, [['NCFishPDHome', {}]]);
});
