import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, mergeOptions, nativeOptionRangeError } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { GameData } from '../src/qq/gamedata.ts';
import { DailyExperienceLimits, experienceDay } from '../src/workers/experience.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { FarmOperationFrequency } from '../src/workers/modules/farmOperationFrequency.ts';
import { runDesktopTimeFarmTasks } from '../src/workers/modules/desktopTimeFarmTasks.ts';
import { runDesktopTimeTraining } from '../src/workers/modules/timeFarmTraining.ts';
import { runDesktopTimeFertilizer, runDesktopTimePlanting, saveTimeLandInheritance } from '../src/workers/modules/timePlanting.ts';
import { runTransportOrders, TransportOrderDemandCache } from '../src/workers/modules/transportOrders.ts';
import { WorkshopStockReader } from '../src/workers/modules/workshop.ts';

const now = 1_800_000_000;
const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data }, raw: '', message: 'ok' });
const array = (data) => ({ ...ok(), data });
const timeOut = { ok: false, data: null, raw: '', message: '超时' };
const catalog = { crop: (id) => ({ id, name: `种子${id}`, nativeCatalogIndex: id,
  harvestNum: 1, output: id === 6 ? 20 : 10, sellPrice: 20, harvestExp: id === 6 ? 20 : 200,
  seedPrice: id === 6115 || id === 6118 ? 100 : undefined,
  matureSeconds: 24000, lastGrowthStage: 5 }) };
const empty = (id, bitmap = 0) => ({ id, bitmap, cropId: 0, stage: 0 });
const seed = (id, amount, isLock = 0) => ({ cId: id, amount, type: 1, isLock });
const shop = (id, itemid, limitmax, curnum, costnum, itemtype = 1) => ({ id, itemid, limitmax, curnum, costnum, itemtype });

test('真实 CGI 串行按商店编号买限购种子，再按背包作物编号播种', async () => {
  const calls = [];
  const cgi = new CgiClient({ now: () => now * 1000, gtk: () => 0, uId: '900001', async fetch(url, init) {
    const u = new URL(url);
    const act = u.searchParams.get('act');
    const params = new URLSearchParams(init.body);
    if (act === '2280001') return Response.json({ ecode: 0, shop: [shop(19, 6118, 6, 2, 10), shop(8, 6085, 100, 0, 20)] });
    if (act === '2280002') {
      calls.push(['buy', params.get('shopid'), params.get('buyid'), params.get('buycount')]);
      return Response.json({ ecode: 0, pkg: [{ id: 6118, num: 1 }], timemoney: 140 });
    }
    if (u.pathname.endsWith('cgi_farm_getuserseed') && act === 'getUserSeed') {
      calls.push(['bag']);
      return Response.json([seed(6118, 1), seed(6085, 1)]);
    }
    if (act === 'plant') {
      calls.push(['plant', params.get('landid'), params.get('cropid'), params.has('uIdx')]);
      return Response.json({ ecode: 0 });
    }
    assert.fail(u.pathname);
  } });
  const actions = [];
  const lands = [empty(3), empty(11), empty(19)];
  await runDesktopTimePlanting({
    cgi, catalog, now, silver: 240, lands, empty: lands, options: { ...FARM_DEFAULTS, autoTimeLimitedSeed: true },
    readSeasonHome: assert.fail, onAction: (message) => actions.push(message),
  });
  assert.deepEqual(calls, [['buy', '1', '19', '2'], ['bag'], ['plant', '3', '6118', false], ['plant', '11', '6085', false]]);
  assert.equal(actions.length, 3);
  assert.equal(actions[0], '在时光农场【商店】购买种子 [种子6118]×1 银子-100 今日上限：3/6');
});

test('只种最高级地只限制时光珍品种子，低阶空地仍优先补稻，耗尽后用真实背包', async () => {
  const calls = [];
  const lands = [empty(4, 1), empty(5, 8), empty(6, 0)];
  const cgi = {
    async callNC() { return ok({ shop: [shop(3, 6118, 2, 2, 100)] }); },
    async getUserSeed() { return array([seed(6118, 1), seed(6085, 1), seed(6, 1), seed(8, 99, 2)]); },
    async timePlant(...args) { calls.push(args); return ok(); }, callNCOnce: assert.fail,
  };
  await runDesktopTimePlanting({
    cgi, catalog, now, silver: 1000, lands, empty: lands,
    options: { ...FARM_DEFAULTS, autoTimeLimitedSeed: true, timeOnlyTopLand: true, timeAutoBuySeed: false, autoPlantTimeSeed: true },
    onAction() {}, readSeasonHome: assert.fail,
  });
  assert.deepEqual(calls, [[4, 6085], [5, 6118], [6, 6]]);
});

test('珍品播种按目录合并旧商店标记、现售和短周期有机种，耗尽后补稻', async () => {
  const lands = [1, 2, 3, 4, 5].map(id => empty(id, 8));
  const calls = [];
  const cgi = {
    async callNC() { return ok({ shop: [shop(3, 6118, 2, 2, 100)] }); },
    async getUserSeed() { return array([6118, 6085, 10, 13, 12].map(id => seed(id, 1))); },
    async timePlant(place, id) { calls.push([place, id]); return ok(); },
  };
  await runDesktopTimePlanting({ cgi, now, lands, empty: lands,
    catalog: { crop: id => ({ ...catalog.crop(id), organicSeed: id === 12, level: 0,
      nativeCatalogIndex: id === 13 ? 1 : id }) },
    hasLimitedTimeCrop: id => id === 13,
    options: { ...FARM_DEFAULTS, autoTimeLimitedSeed: true, autoPlantTimeSeed: false },
    readSeasonHome: assert.fail, onAction() {},
  });
  assert.deepEqual(calls, [[1, 13], [2, 12], [3, 6118], [4, 6085]]);
});

test('珍品播种明确被拒后保留同编号余量，后续地块用完两行库存', async () => {
  const lands = [1, 2, 3, 4].map(id => empty(id, 8));
  const calls = [];
  const cgi = {
    async callNC() { return ok({ shop: [shop(1, 11, 1, 1, 1)] }); },
    async getUserSeed() {
      calls.push('bag');
      return array([seed(11, 0), seed(11, 1), { ...seed(11, 30), type: 3 }, seed(11, 1), seed(6085, 1)]);
    },
    async timePlant(place, id) {
      calls.push([place, id]);
      return place === 1 && id === 11 ? ok({ ecode: -1, direction: '当前地块不可播种' }) : ok();
    },
  };
  await runDesktopTimePlanting({ cgi, catalog, now, lands, empty: lands,
    options: { ...FARM_DEFAULTS, autoTimeLimitedSeed: true, autoPlantTimeSeed: false },
    readSeasonHome: assert.fail, onAction() {},
  });
  assert.deepEqual(calls, ['bag', [1, 11], [1, 6085], [2, 11], [3, 11]]);
});

test('珍品播种遇种子不够时刷新背包，继续本地块并沿用新库存', async () => {
  const lands = [1, 2, 3].map(id => empty(id, 8));
  const calls = [];
  const bags = [[seed(11, 3), seed(6085, 3)], [seed(12, 1), seed(6085, 1)]];
  const cgi = {
    async callNC() { return ok({ shop: [shop(1, 11, 1, 1, 1), shop(2, 12, 1, 1, 1)] }); },
    async getUserSeed() { calls.push('bag'); return array(bags.shift()); },
    async timePlant(place, id) {
      calls.push([place, id]);
      return id === 11 ? ok({ ecode: -1, direction: '种子不够' }) : ok();
    },
  };
  await runDesktopTimePlanting({ cgi, catalog, now, lands, empty: lands,
    options: { ...FARM_DEFAULTS, autoTimeLimitedSeed: true, autoPlantTimeSeed: false },
    readSeasonHome: assert.fail, onAction() {},
  });
  assert.deepEqual(calls, ['bag', [1, 11], 'bag', [1, 12], [2, 6085]]);
});

test('没有空地也按目录顺序和同一首页余额补购，确认购入后回读背包', async () => {
  const calls = [];
  const cgi = {
    async callNC() { return ok({ shop: [shop(96, 6118, 8, 2, 100), shop(31, 6115, 3, 1, 100),
      shop(60, 6101, 31, 0, 20), shop(44, 6060, 2, 0, 10, 3), shop(80, 6090, 0, 0, 2)] }); },
    async callNCOnce(action, params) { calls.push([action, params.buyid, params.buycount]); return ok({ timemoney: 0 }); },
    async getUserSeed() { calls.push(['NCBag']); return array([]); },
  };
  await runDesktopTimePlanting({ cgi, catalog, now, silver: 350, lands: [], empty: [],
    options: { ...FARM_DEFAULTS, autoTimeLimitedSeed: true }, onAction() {}, readSeasonHome: assert.fail });
  assert.deepEqual(calls, [['NCTimeBuySeed', 31, 2], ['NCTimeBuySeed', 96, 3], ['NCBag']]);
});

test('限购可买量按完整银子除以目录价后读取有符号低位', async () => {
  for (const [silver, expected] of [[4294967297n, [1]], [2147483648n, []]]) {
    const purchases = [];
    const localCatalog = { crop: (id) => ({ ...catalog.crop(id), seedPrice: 1 }) };
    await runDesktopTimePlanting({
      cgi: {
        async callNC() { return ok({ shop: [shop(31, 6118, 3, 0, 7)] }); },
        async callNCOnce(action, params) { assert.equal(action, 'NCTimeBuySeed'); purchases.push(params.buycount); return ok(); },
        async getUserSeed() { return array([]); },
      },
      catalog: localCatalog, now, silver, lands: [], empty: [],
      options: { ...FARM_DEFAULTS, autoTimeLimitedSeed: true }, onAction: assert.fail, readSeasonHome: assert.fail,
    });
    assert.deepEqual(purchases, expected);
  }
});

test('购种或播种未确认时不继续同一批次', async () => {
  const lands = [empty(1), empty(5)];
  const cgi = {
    async callNC() { return ok({ shop: [shop(4, 6118, 2, 0, 10)] }); },
    async callNCOnce() { return timeOut; },
    getUserSeed: assert.fail, timePlant: assert.fail,
  };
  const context = { cgi, catalog, now, silver: 100, lands, empty: lands,
    options: { ...FARM_DEFAULTS, autoTimeLimitedSeed: true }, onAction: assert.fail, readSeasonHome: assert.fail };
  assert.equal(await runDesktopTimePlanting(context), timeOut);
  const writes = [];
  cgi.getUserSeed = async () => array([seed(6118, 2), seed(6085, 2)]);
  cgi.timePlant = async (...args) => { writes.push(args); return timeOut; };
  context.options.timeAutoBuySeed = false;
  assert.equal(await runDesktopTimePlanting(context), timeOut);
  assert.deepEqual(writes, [[1, 6118]]);
});

test('最高等级地当天不能收获时改用当天可腾出的加成地', async () => {
  const late = Date.parse('2026-12-07T23:50:00+08:00') / 1000;
  const open = [empty(2, 2), empty(3, 0)];
  const lands = [{ id: 1, bitmap: 8, cropId: 9, stage: 8, season: 0, plantedAt: late - 1200 }, ...open];
  const calls = [];
  const cgi = {
    async callNC() { return ok({ shop: [shop(4, 6118, 2, 2, 100)] }); },
    async getUserSeed() { return array([seed(6118, 2), seed(6085, 1)]); },
    async timePlant(...args) { calls.push(args); return ok(); },
  };
  await runDesktopTimePlanting({ cgi, catalog, now: late, lands, empty: open,
    options: { ...FARM_DEFAULTS, autoTimeLimitedSeed: true, timeOnlyTopLand: true },
    onAction() {}, readSeasonHome: assert.fail,
  });
  assert.deepEqual(calls, [[2, 6118], [3, 6085]]);
});

test('最高级地跨午夜成熟时沿用账号已识别的时光种子标记', async () => {
  const late = Date.parse('2026-12-07T23:50:00+08:00') / 1000;
  const open = [empty(2, 2)];
  const lands = [{ id: 1, bitmap: 8, cropId: 9, stage: 3, season: 0, plantedAt: late - 17500 }, ...open];
  for (const marked of [false, true]) {
    const calls = [];
    await runDesktopTimePlanting({ lands, empty: open, now: late, catalog,
      options: { ...FARM_DEFAULTS, autoTimeLimitedSeed: true, timeOnlyTopLand: true },
      hasLimitedTimeCrop: id => marked && id === 9,
      cgi: {
        async callNC() { return ok({ shop: [shop(4, 6118, 2, 2, 100)] }); },
        async getUserSeed() { return array([seed(6118, 1), seed(6085, 1)]); },
        async timePlant(...args) { calls.push(args); return ok(); },
      }, onAction() {}, readSeasonHome: assert.fail,
    });
    assert.deepEqual(calls, [[2, marked ? 6118 : 6085]]);
  }
});

test('本期节气策略先用同一轮首选种子，下一轮才从本周种子接续', async () => {
  const calls = [];
  const waitingChanges = [];
  const lands = [empty(1), empty(2), empty(3)];
  const quantities = new Map([[11, 1], [12, 1], [13, 1]]);
  let waitingForSeason = false;
  const cgi = {
    async callNC() { return ok({ shop: [] }); },
    async getUserSeed() { return array([...quantities].map(([id, quantity]) => seed(id, quantity))); },
    async timePlant(land, id) {
      calls.push([land, id]);
      quantities.set(id, quantities.get(id) - 1);
      return ok();
    },
  };
  for (let index = 0; index < lands.length; index++) {
    await runDesktopTimePlanting({ cgi, catalog, now, lands, empty: lands.slice(index), waitingForSeason,
      options: { ...FARM_DEFAULTS, autoPlantTimeSeed: true, timeLandPlantStrategy: '节气种子', hbFirstSeedIdx: '2' },
      readSeasonHome: async () => ok({ seedList: [{ id: 11, count: 2 }, { id: 12, count: 4 }, { id: 13, count: 8 }] }),
      onAction() {}, onSeedShortage: assert.fail,
      onSeasonWaiting: (value) => { waitingForSeason = value; waitingChanges.push(value); },
    });
    assert.equal(calls.length, index + 1);
  }
  assert.deepEqual(calls, [[1, 12], [2, 13], [3, 11]]);
  assert.deepEqual(waitingChanges, [true, false, true, false]);
});

test('时光节气首选编号按原始首页槽位取值，首页全零时按背包顺序找种子', async () => {
  const cases = [
    { preferred: true, season: [{ id: 11, count: 0 }, { id: 11, count: 0 }, { id: 12, count: 8 }, { id: 13, count: 2 }], want: 12 },
    { preferred: false, season: [{ id: 11, count: 0 }, { id: 12, count: 0 }, { id: 13, count: 0 }], want: 13 },
    { preferred: false, season: [{ id: 11, count: 1 }, { id: 12, count: 8 }, { id: 13, count: 8 }], want: 12 },
  ];
  const lands = [empty(1)];
  for (const { preferred, season, want } of cases) {
    const calls = [];
    const cgi = {
      async callNC() { return ok({ shop: [] }); },
      async getUserSeed() { return array([seed(13, 1), seed(11, 1), seed(12, 1)]); },
      async timePlant(land, id) { calls.push([land, id]); return ok(); },
    };
    await runDesktopTimePlanting({ cgi, catalog, now, lands, empty: lands,
      options: { ...FARM_DEFAULTS, autoPlantTimeSeed: true, timeLandPlantStrategy: '节气种子',
        hbFirstSeed: preferred, hbFirstSeedIdx: '3' },
      readSeasonHome: async () => ok({ seedList: season }),
      onAction() {}, onSeedShortage: assert.fail,
    });
    assert.deepEqual(calls, [[1, want]]);
  }
});

test('时光农地可使用本次授权的缓存节气名单，授权失效时停止而非回退', async () => {
  const lands = [empty(1)];
  const plants = [];
  const cgi = {
    async callNC() { return ok({ shop: [] }); },
    async getUserSeed() { return array([seed(13, 1), seed(12, 1)]); },
    async timePlant(...args) { plants.push(args); return ok(); },
  };
  const run = (reply) => runDesktopTimePlanting({ cgi, catalog, now, lands, empty: lands,
    options: { ...FARM_DEFAULTS, autoPlantTimeSeed: true, timeLandPlantStrategy: '节气种子', hbFirstSeed: false },
    cachedSeason: { ids: new Set([12, 13]), orderedIds: [12, 13] },
    readSeasonHome: async () => reply, onAction() {}, onSeedShortage: assert.fail,
  });
  await run(ok({ ecode: -7 }));
  assert.deepEqual(plants, [[1, 13]]);
  const expired = { ...ok({ ecode: -7 }), authExpired: true };
  assert.equal(await run(expired), expired);
  const paced = { ...ok({ ecode: -7 }), freqCooldownUntil: now + 120 };
  assert.equal(await run(paced), paced);
  assert.deepEqual(plants, [[1, 13]]);
});

test('同一工作轮按实际地块顺序继承，跨组首地使用自己的主备策略', async () => {
  const calls = [];
  const first = { ...empty(1), cropId: 9, stage: 2 };
  const open = [empty(7), empty(9), empty(31), empty(35)];
  const cgi = {
    async callNC() { return ok({ shop: [] }); },
    async getUserSeed() { return array([seed(6, 1), seed(8, 2), seed(10, 3)]); },
    async timePlant(...args) { calls.push(args); return ok(); },
  };
  await runDesktopTimePlanting({
    cgi, catalog, now, lands: [first, ...open], empty: open,
    options: { ...FARM_DEFAULTS, autoPlantTimeSeed: false, timeLandRules: {
      1: { enabled: true, primary: '列表打钩种子', primarySeedId: 6, fallback: '最赚金币' },
      7: { inheritPrevious: true },
      9: { inheritPrevious: true },
      31: { inheritPrevious: true, enabled: true, primary: '点亮图鉴', fallback: '列表打钩种子', fallbackSeedId: 8 },
      35: { enabled: false },
    } },
    onAction() {}, readSeasonHome: assert.fail,
  });
  assert.deepEqual(calls, [[7, 6], [31, 8]]);
});

test('时光空地按种子候选和节气等待分支报告缺种，暂停后停止同批剩余播种', async () => {
  const lands = [empty(1), empty(2), empty(3), empty(4), empty(5)];
  const setup = async (seasonReply, bagReply = array([seed(6, 1), seed(8, 2)])) => {
    const plants = [];
    const blocks = [];
    const waiting = [];
    const configured = { ...FARM_DEFAULTS, autoPlantTimeSeed: true, timeLandRules: {
      1: { primary: '列表打钩种子', primarySeedId: 6 },
      2: { inheritPrevious: true },
      3: { primary: '节气种子' },
      4: { primary: '列表打钩种子', primarySeedId: 999, fallback: '最赚金币' },
      5: { primary: '列表打钩种子', primarySeedId: 8 },
    } };
    const lookup = { crop: (id) => id === 999 ? undefined : { ...catalog.crop(id), shopVisible: false } };
    const game = { ...lookup, crops: [] };
    const cgi = {
      async callNC() { return ok({ shop: [] }); },
      async getUserSeed() { return bagReply; },
      async timePlant(...args) { plants.push(args); return ok(); },
    };
    await runDesktopTimePlanting({ cgi, catalog: lookup, now, lands, empty: lands, options: configured,
      demandAccount: { catalog: game, options: configured, farm: { user: { level: 50 } }, ownerId: '900001' },
      active: () => blocks.length < 2, readSeasonHome: async () => seasonReply, onAction() {},
      onSeasonWaiting: (next) => waiting.push(next), onSeedShortage: (reason) => blocks.push(reason),
    });
    return { plants, blocks, waiting };
  };
  const absent = await setup(ok({ seedList: [{ id: 12, count: 1 }] }));
  assert.deepEqual(absent.plants, [[1, 6]]);
  assert.match(absent.blocks[0], /第 2 号地.*种子6.*无法购买/);
  assert.match(absent.blocks[1], /第 4 号地.*种子信息无效/);
  assert.deepEqual(absent.waiting, [true]);

  const seasonal = await setup(ok({ seedList: [{ id: 6, count: 1 }] }));
  assert.deepEqual(seasonal.plants, [[1, 6], [5, 8]]);
  assert.deepEqual(seasonal.waiting, [true]);
  assert.equal(seasonal.blocks.length, 1);
  assert.match(seasonal.blocks[0], /第 4 号地.*种子信息无效/);

  const unknownSeason = await setup(timeOut);
  assert.deepEqual(unknownSeason.plants, [[1, 6], [5, 8]]);
  assert.deepEqual(unknownSeason.waiting, []);
  assert.deepEqual(unknownSeason.blocks, [seasonal.blocks[0]]);
  assert.deepEqual(await setup(ok({ seedList: [] }), timeOut), { plants: [], blocks: [], waiting: [] });
});

test('时光工作轮沿用保存的继承策略，设置取消继承后才使用本地设置及备选库存', async () => {
  const calls = [];
  const tieredCatalog = { crop: (id) => ({ ...catalog.crop(id), organicSeed: id === 6, level: 0, seedLand: id === 6 ? 4 : 0 }) };
  const lands = [empty(1, 8), empty(2, 4), empty(3), empty(4)];
  const cgi = {
    async callNC() { return ok({ shop: [] }); },
    async getUserSeed() { return array([seed(6, 4), seed(8, 1), seed(10, 3)]); },
    async timePlant(...args) { calls.push(args); return ok(); },
  };
  const options = { ...FARM_DEFAULTS, autoPlantTimeSeed: true, timeLandRules: {
    1: { primary: '列表打钩种子', primarySeedId: 6 },
    2: { inheritPrevious: true, primary: '点亮图鉴', fallback: '列表打钩种子', fallbackSeedId: 8 },
    3: { inheritPrevious: true },
    4: { inheritPrevious: false, enabled: false },
  } };
  const run = (timeLandRules) => runDesktopTimePlanting({
    cgi, catalog: tieredCatalog, now, lands, empty: lands, options: { ...options, timeLandRules },
    onAction() {}, readSeasonHome: assert.fail,
  });
  await run(saveTimeLandInheritance(lands, options));
  assert.deepEqual(calls, [[1, 6]]);
  calls.length = 0;
  const edited = { ...options, timeLandRules: { ...options.timeLandRules, 2: { ...options.timeLandRules[2], inheritPrevious: false } } };
  await run(saveTimeLandInheritance(lands, edited));
  assert.deepEqual(calls, [[1, 6], [2, 8]]);
});

test('时光逐地保存写入继承后的主备策略，后续首页缺上一块时仍读保存结果', async () => {
  const lands = [empty(1), empty(2), empty(3), empty(31)];
  const timeLandRules = {
    1: { enabled: true, primary: '列表打钩种子', primarySeedId: 6, fallback: '最赚金币', fallbackSeedId: 10 },
    2: { inheritPrevious: true, enabled: false, primary: '最高经验', primarySeedId: 8 },
    3: { inheritPrevious: true },
    31: { inheritPrevious: true, enabled: false },
  };
  const saved = saveTimeLandInheritance(lands, { ...FARM_DEFAULTS, timeLandRules });
  const inherited = { ...timeLandRules[1], inheritPrevious: true, inheritanceSaved: true };
  assert.deepEqual(saved, { ...timeLandRules, 2: inherited, 3: inherited, 31: { ...timeLandRules[31], inheritPrevious: false } });
  assert.deepEqual(saveTimeLandInheritance(lands, { ...FARM_DEFAULTS, timeLandRules: saved }), saved);
  assert.deepEqual(mergeOptions(FARM_DEFAULTS, { timeLandRules: saved }).timeLandRules, saved);

  const calls = [];
  const open = lands.slice(1);
  await runDesktopTimePlanting({
    cgi: {
      async callNC() { return ok({ shop: [] }); },
      async getUserSeed() { return array([seed(6, 2)]); },
      async timePlant(...args) { calls.push(args); return ok(); },
    },
    catalog, now, lands: open, empty: open, options: { ...FARM_DEFAULTS, timeLandRules: saved },
    onAction() {}, readSeasonHome: assert.fail,
  });
  assert.deepEqual(calls, [[2, 6], [3, 6]]);
});

test('时光点名备选保留已解析的主种子，主种子不存在时才读备选编号', async () => {
  const lands = [empty(1), empty(2)];
  const plants = [];
  const stops = [];
  const lookUp = { crop: (id) => id === 999 ? undefined : { ...catalog.crop(id), shopVisible: false } };
  const cgi = {
    async callNC() { return ok({ shop: [] }); },
    async getUserSeed() { return array([seed(8, 2)]); },
    async timePlant(...args) { plants.push(args); return ok(); },
  };
  await runDesktopTimePlanting({ cgi, catalog: lookUp, now, lands, empty: lands,
    options: { ...FARM_DEFAULTS, autoPlantTimeSeed: true, timeLandRules: {
      1: { primary: '列表打钩种子', primarySeedId: 6, fallback: '列表打钩种子', fallbackSeedId: 8 },
      2: { primary: '列表打钩种子', primarySeedId: 999, fallback: '列表打钩种子', fallbackSeedId: 8 },
    } },
    readSeasonHome: async () => ok({ seedList: [] }), onAction() {}, onSeedShortage: (reason) => stops.push(reason),
  });
  assert.deepEqual(plants, [[2, 8]]);
  assert.match(stops[0], /第 1 号地.*种子6.*无法购买/);
});

test('点券、金币、背包选种分开计分，最高经验只对符合原版条件的有机种使用土地加成', async () => {
  const common = { matureSeconds: 3600, harvestNum: 1, output: 10, harvestExp: 25, sellPrice: 10, level: 0, seedLand: 0 };
  const crops = [
    { id: 100, sellPrice: 30, harvestExp: 42 },
    { id: 101, seedCouponPrice: 60, sellPrice: 35 },
    { id: 102, seedCouponPrice: 40, sellPrice: 35 },
    { id: 103, organicSeed: true, seedLand: 3, sellPrice: 18, harvestExp: 30 },
  ];
  const cropsById = new Map(crops.map((crop, nativeCatalogIndex) => [crop.id, { ...common, ...crop, nativeCatalogIndex }]));
  const calls = [];
  const lands = [empty(1, 8), empty(2, 8), empty(3, 8), empty(4, 8), empty(5, 4), empty(6, 8)];
  const cgi = {
    async callNC() { return ok({ shop: [] }); },
    async getUserSeed() { return array([seed(102, 4), seed(101, 4), seed(100, 4), seed(103, 4)]); },
    async timePlant(...args) { calls.push(args); return ok(); },
  };
  await runDesktopTimePlanting({
    cgi, catalog: { crop: (id) => cropsById.get(id) }, now, lands, empty: lands,
    options: { ...FARM_DEFAULTS, autoPlantTimeSeed: true, timeLandRules: {
      1: { primary: '最赚点券' },
      2: { primary: '最赚金币' },
      3: { primary: '背包内最赚钱种子' },
      4: { primary: '最高经验' },
      5: { primary: '最高经验' },
      6: { primary: '节气种子', fallback: '列表打钩种子', fallbackSeedId: 100 },
    } },
    onAction() {}, readSeasonHome: async () => ok({ seedList: [{ id: 12, count: 1 }] }),
  });
  assert.deepEqual(calls, [[1, 102], [2, 103], [3, 102], [4, 103], [5, 100]]);
});

test('时光逐地设置按原始编号校验并兼容没有地块记录的旧账户', () => {
  const timeLandRules = { 31: { primary: '列表打钩种子', primarySeedId: 1555, enabled: false } };
  assert.equal(nativeOptionRangeError('farm', { timeLandRules }, FARM_DEFAULTS), undefined);
  assert.deepEqual(mergeOptions(FARM_DEFAULTS, { timeLandRules }).timeLandRules, timeLandRules);
  assert.deepEqual(mergeOptions(FARM_DEFAULTS, { autoPlantTimeSeed: true }).timeLandRules, {});
  for (const invalid of [[], { '01': {} }, { 1: { primary: '不存在的策略' } },
    { 1: { primarySeedId: '1555' } }, { 1: { fallbackSeedId: -1 } }, { 1: { enabled: 1 } }]) {
    assert.match(nativeOptionRangeError('farm', { timeLandRules: invalid }, FARM_DEFAULTS), /时光土地/);
    assert.deepEqual(mergeOptions(FARM_DEFAULTS, { timeLandRules: invalid }).timeLandRules, {});
  }
});

const orderFruit = (itemid, num) => ({ type: 5, itemid, num });
const orderProduct = (itemid, num) => ({ type: 81, itemid, num });
const order = (level, condition, reward = 39) => ({ level, reward: [{ type: reward, num: 2400 }], condition });

function demandFixture({ orders, seeds = [], fruits = [], boughtFruits = [], lands, ordinaryPlantings,
  recipes = [], products = [], farm, options, orderDemand, onBuy = () => ok({ code: 1, num: 1 }), qualifiers = {}, catalogIds = [],
  orderFruits = (level) => orders.find((row) => row.level === level)?.condition.filter(({ type }) => type === 5).map(({ itemid }) => itemid) ?? [],
  cropShopTags = () => ({ order: false, work: false }),
  random = () => 0, history, onDig = () => ok(), onHome, timeHome = { res: { farmlandstatus: [] } }, seedLocked, onSeedShortage, active }) {
  const catalog = {
    crop: (id) => ({ id, name: `种子${id}`, nativeCatalogIndex: id, shopVisible: true, level: 1,
      harvestNum: 1, output: 10, sellPrice: 20, seedPrice: 15, ...qualifiers[id] }),
    recipe: (id) => recipes.find((value) => value.id === id),
    workRecipes: () => recipes,
    crops: [],
    cropShopTags,
    orderFruits,
  };
  catalog.crops = catalogIds.map(catalog.crop);
  const calls = [];
  const cgi = {
    async callNC() { return ok({ shop: [] }); },
    async getUserSeed() { return array(seeds); },
    async getOrderIndex() { calls.push(['orders']); return ok({ info: orders }); },
    async getUserCrop(bypass, buyway) { calls.push(['fruits', buyway]); return ok({ crop: buyway ? boughtFruits : fruits }); },
    async getWorkIndex(ownerId) { calls.push(['work', ownerId]); return ok({ level: 3, recipeList: recipes.map(({ id }) => id) }); },
    async getWorkProductList() { calls.push(['products']); return ok({ product: products }); },
    async getAllInfo() { calls.push(['history']); return ok({ repertory: history }); },
    async getTimeSpace() { calls.push(['time-home']); return ok(timeHome); },
    async callNCOnce(name, params) {
      calls.push([name, params]);
      return name === 'NCTimeDig' ? onDig(params) : onBuy(name, params);
    },
    async timePlant(...args) { calls.push(['plant', ...args]); return ok(); },
  };
  const config = { ...FARM_DEFAULTS, autoPlantTimeSeed: true, timeLandPlantStrategy: '订单缺少果实种子', autoCommit24: true, ...options };
  const demandAccount = { catalog, options: config, farm: farm ?? { user: { level: 20, coupon: 2000 } },
    ownerId: '900001', workshopStock: new WorkshopStockReader(), orderDemand };
  return {
    calls, cgi, config, catalog,
    run: () => runDesktopTimePlanting({ cgi, catalog, now, lands, empty: lands.filter(({ cropId }) => cropId === 0),
      options: config, demandAccount, ordinaryPlantings, random, readSeasonHome: assert.fail, onAction() {}, onHome, seedLocked, onSeedShortage, active }),
  };
}

test('时光金币购种明确拒绝后再购同一粒，先请求资金恢复再播种', async () => {
  const calls = [];
  const crop = (id) => ({ id, name: '种子', shopVisible: true, level: 1 });
  const options = { ...FARM_DEFAULTS, autoTimeLimitedSeed: false, autoPlantTimeSeed: true,
    timeLandRules: { 1: { primary: '列表打钩种子', primarySeedId: 8 } } };
  let purchases = 0;
  const cgi = new CgiClient({ now: () => now * 1000, gtk: () => 0, uId: '900001', async fetch(url, init) {
    const dest = new URL(url);
    const action = dest.searchParams.get('act');
    const form = new URLSearchParams(init.body);
    if (action === '2280001') return Response.json({ ecode: 0, shop: [] });
    if (action === 'getUserSeed') return Response.json([]);
    if (dest.pathname.endsWith('cgi_farm_buyseed')) {
      calls.push(['buy', form.get('cId'), form.get('number')]);
      return Response.json(++purchases === 1 ? { ecode: -2, direction: '金币不足' } : { ecode: 0, num: 1 });
    }
    if (action === 'plant') {
      calls.push(['plant', form.get('landid'), form.get('cropid')]);
      return Response.json({ ecode: 0 });
    }
    assert.fail(dest.href);
  } });
  const lands = [empty(1)];
  const demandAccount = { catalog: { crop }, options, farm: { user: { level: 20 } } };
  await runDesktopTimePlanting({ cgi, catalog: { crop }, now, lands, empty: lands, options, demandAccount,
    readSeasonHome: assert.fail, onAction() {}, onSeedShortage: (reason) => calls.push(['recovery', reason]),
  });
  assert.deepEqual(calls, [
    ['buy', '8', '1'], ['buy', '8', '1'], ['recovery', '时光农地第 1 号地播种失败，购买种子【种子】失败'],
    ['plant', '1', '8'],
  ]);
});

test('时光金币补购只有一次，未知购种结果和授权或限频拦截均停止后续写入', async () => {
  const refused = { ...ok({ ecode: -2 }), ok: false };
  const retryable = { ...ok({ ecode: -10000 }), ok: false };
  const busy = { ...ok({ ecode: -2, direction: '系统繁忙' }), ok: false };
  const expired = { ...refused, authExpired: true };
  const throttled = { ...refused, freqCooldownUntil: now + 100 };
  const buy = ['BuySeed', { cId: 8, number: 1 }];
  const recover = ['recovery'];
  for (const [replies, stopped, expected, pauseAtRecovery] of [
    [[refused, refused], undefined, [buy, buy, recover, ['plant', 1, 8]]],
    [[refused, ok({ num: 1 })], undefined, [buy, buy, recover], true],
    [[refused, timeOut], timeOut, [buy, buy, recover]],
    [[refused, expired], expired, [buy, buy]],
    [[refused, throttled], throttled, [buy, buy]],
    [[timeOut], timeOut, [buy]],
    [[retryable], retryable, [buy]],
    [[busy], busy, [buy]],
  ]) {
    let index = 0;
    let active = true;
    const fixture = demandFixture({
      orders: [], lands: [empty(1)],
      options: { timeLandRules: { 1: { primary: '列表打钩种子', primarySeedId: 8 } } },
      onBuy: () => { assert.ok(index < replies.length); return replies[index++]; },
      active: () => active,
      onSeedShortage: () => {
        fixture.calls.push(recover);
        if (pauseAtRecovery) active = false;
      },
    });
    assert.equal(await fixture.run(), stopped);
    assert.deepEqual(fixture.calls, expected);
  }
});

test('运输缺果逆序读已启用订单，扣除两仓库存和在种产量后逐地轮转并确认单粒购种', async () => {
  const lands = [empty(1), empty(2), empty(3), empty(4), { ...empty(12), stage: 2, cropId: 8 }];
  const fixture = demandFixture({
    orders: [order(1, [orderFruit(14, 100)], 6), order(2, [orderFruit(8, 18), orderFruit(6, 12), orderFruit(9, 7)])],
    seeds: [seed(8, 1), seed(9, 9), seed(14, 99)],
    fruits: [{ cId: 8, amount: 2 }], boughtFruits: [{ cId: 9, amount: 7 }],
    lands, ordinaryPlantings: [6],
  });
  assert.equal(await fixture.run(), undefined);
  assert.deepEqual(fixture.calls, [
    ['orders'], ['fruits', undefined], ['fruits', 1], ['plant', 1, 8],
    ['BuySeed', { cId: 6, number: 1 }], ['plant', 2, 6],
    ['BuySeed', { cId: 8, number: 1 }], ['plant', 3, 8],
    ['plant', 4, 9],
  ]);
});

test('时光指定种子耗尽背包内所有同编号库存后才补购', async () => {
  const fixture = demandFixture({
    orders: [], lands: [empty(1), empty(2), empty(3), empty(4)],
    seeds: [seed(8, 2), seed(8, 0), { ...seed(8, 50), type: 3 }, seed(8, 1)],
    options: { timeLandRules: Object.fromEntries([1, 2, 3, 4].map(id => [id, { primary: '列表打钩种子', primarySeedId: 8 }])) },
  });
  await fixture.run();
  assert.deepEqual(fixture.calls, [
    ['plant', 1, 8], ['plant', 2, 8], ['plant', 3, 8], ['BuySeed', { cId: 8, number: 1 }], ['plant', 4, 8],
  ]);
});

test('时光指定会员种子在到期前补购，到期当秒缺种才切换背包备选', async () => {
  for (const [expires, held, expected] of [
    [now + 1, false, [['BuySeed', { cId: 8, number: 1 }], ['plant', 1, 8]]],
    [now, false, [['plant', 1, 9]]],
    [now, true, [['plant', 1, 8]]],
  ]) {
    const fixture = demandFixture({
      orders: [], lands: [empty(1)], seeds: held ? [seed(9, 1), seed(8, 1)] : [seed(9, 1)],
      qualifiers: { 8: { farmVipSeed: true }, 9: { totalGrowSeconds: 3600 } },
      farm: { user: { level: 20, vip: 0, last_t: expires } },
      options: { timeLandRules: { 1: { primary: '列表打钩种子', primarySeedId: 8, fallback: '背包内最赚钱种子' } } },
    });
    await fixture.run();
    assert.deepEqual(fixture.calls, expected);
  }
});

test('时光订单缺种按会员到期秒判断补购，已有种子仍可填订单', async () => {
  for (const [expires, held, expected] of [
    [now + 1, false, [['BuySeed', { cId: 8, number: 1 }], ['plant', 1, 8]]],
    [now, false, [['plant', 1, 9]]],
    [now, true, [['plant', 1, 8]]],
  ]) {
    const fixture = demandFixture({
      orders: [order(1, [orderFruit(8, 10)])], orderFruits: () => [9], lands: [empty(1)],
      seeds: held ? [seed(8, 1), seed(9, 1)] : [seed(9, 1)], qualifiers: { 8: { farmVipSeed: true } },
      options: { autoCommit1: true }, farm: { user: { level: 20, vip: 0, last_t: expires } },
    });
    await fixture.run();
    assert.deepEqual(fixture.calls.slice(3), expected);
  }
});

test('订单游标可从清单中的随机位置开始，再回到首项', async () => {
  const fixture = demandFixture({
    orders: [order(1, [orderFruit(6, 24), orderFruit(8, 24)])], seeds: [seed(6, 1), seed(8, 1)],
    options: { autoCommit1: true }, lands: [empty(1), empty(2)], random: () => 0.999,
  });
  await fixture.run();
  assert.deepEqual(fixture.calls.slice(-2), [['plant', 1, 8], ['plant', 2, 6]]);
});

test('时光选种沿用运输巡检的齐备标志，换单或重算后重新检查果实缺口', async () => {
  const orderDemand = new TransportOrderDemandCache();
  const fruits = [{ cId: 6, amount: 30 }];
  const fixture = demandFixture({
    orders: [{ ...order(1, [orderFruit(6, 24)]), timestamp: now + 3600 }],
    orderFruits: () => [8], fruits, orderDemand, seeds: [seed(6, 1), seed(8, 1)],
    options: { autoCommit1: true, autoUseFlyTool: false }, lands: [empty(1)],
  });
  const { cgi, config, catalog, calls } = fixture;
  const patrol = () => runTransportOrders({ cgi, orderDemand, home: orderDemand.home, options: config, account: { gamedata: catalog },
    now: () => now, onAction: assert.fail });

  await patrol();
  fruits.length = 0;
  calls.length = 0;
  await fixture.run();
  assert.deepEqual(calls, [['fruits', undefined], ['fruits', 1], ['plant', 1, 8]]);

  await patrol();
  calls.length = 0;
  await fixture.run();
  assert.deepEqual(calls, [['fruits', undefined], ['fruits', 1], ['plant', 1, 6]]);

  fruits.push({ cId: 6, amount: 30 });
  await patrol();
  fruits.length = 0;
  await orderDemand.read(cgi);
  calls.length = 0;
  await fixture.run();
  assert.deepEqual(calls, [['fruits', undefined], ['fruits', 1], ['plant', 1, 6]]);
});

test('订单游标在排除无库存且不可购的种子之后初始化', async () => {
  const fixture = demandFixture({
    orders: [order(1, [orderFruit(999, 24), orderFruit(6, 24), orderFruit(8, 24)])],
    qualifiers: { 999: { shopVisible: false } },
    seeds: [seed(6, 1), seed(8, 1)], options: { autoCommit1: true },
    lands: [empty(1), empty(2)], random: () => 0.5,
  });
  await fixture.run();
  assert.deepEqual(fixture.calls.slice(-2), [['plant', 1, 8], ['plant', 2, 6]]);
});

test('订单匹配未上架种子时仍扣预计产量，本地块走低库存并从下条缺口继续轮转', async () => {
  const fixture = demandFixture({
    orders: [order(1, [orderFruit(8, 5), orderFruit(6, 20)])],
    orderFruits: () => [14],
    qualifiers: { 8: { shopVisible: false } },
    seeds: [seed(8, 1), seed(6, 2), seed(14, 1)], options: { autoCommit1: true },
    lands: [empty(1), empty(2), empty(3)],
  });
  await fixture.run();
  assert.deepEqual(fixture.calls.slice(-3), [['plant', 1, 14], ['plant', 2, 6], ['plant', 3, 6]]);
});

test('订单果实缺口累计前面同编号的成品行，成品自身库存逐行比较', async () => {
  const fixture = demandFixture({
    orders: [order(1, [orderProduct(6, 4), orderFruit(6, 5)])],
    products: [{ id: 6, num: 4 }], fruits: [{ cId: 6, amount: 7 }],
    orderFruits: () => [8], seeds: [seed(6, 1), seed(8, 1)],
    options: { autoCommit1: true }, lands: [empty(1)],
  });
  await fixture.run();
  assert.deepEqual(fixture.calls.at(-1), ['plant', 1, 6]);
});

test('地块备选用原有仓库和在种产量重建缺口，保留本轮订单游标', async () => {
  let randomCalls = 0;
  const fixture = demandFixture({
    orders: [order(1, [orderFruit(6, 5), orderFruit(8, 5), orderFruit(10, 5)])],
    seeds: [seed(6, 2), seed(8, 2), seed(10, 2)], ordinaryPlantings: [6],
    lands: [empty(1), empty(2), empty(3)], random: () => { randomCalls++; return 0; },
    qualifiers: { 999: { shopVisible: false } },
    options: { autoCommit1: true, timeLandRules: {
      2: { primary: '列表打钩种子', primarySeedId: 999, fallback: '订单缺少果实种子' },
    } },
  });
  await fixture.run();
  assert.equal(randomCalls, 1);
  assert.deepEqual(fixture.calls, [
    ['orders'], ['fruits', undefined], ['fruits', 1],
    ['plant', 1, 8], ['plant', 2, 10], ['plant', 3, 8],
  ]);
});

test('主策略加工无缺料时借订单缺口，备选加工无缺料时走低库存目录', async () => {
  const fixture = demandFixture({
    orders: [order(1, [orderFruit(6, 5)])], orderFruits: () => [8],
    seeds: [seed(6, 2), seed(8, 2)], lands: [empty(1), empty(2)],
    qualifiers: { 999: { shopVisible: false } },
    options: { autoCommit1: true, timeLandPlantStrategy: '加工坊秘方果实', timeLandRules: {
      2: { primary: '列表打钩种子', primarySeedId: 999, fallback: '加工坊秘方果实' },
    } },
  });
  await fixture.run();
  assert.deepEqual(fixture.calls, [
    ['orders'], ['fruits', undefined], ['fruits', 1], ['work', '900001'], ['products'],
    ['plant', 1, 6], ['plant', 2, 8],
  ]);
});

test('订单缺口耗尽后按原版等级目录找未在种且符合土地等级的低库存果实', async () => {
  const fixture = demandFixture({
    orders: [order(1, [orderFruit(6, 1)])], fruits: [{ cId: 6, amount: 3 }],
    orderFruits: () => [6, 17, 15, 16], options: { autoCommit1: true },
    lands: [empty(1), empty(2)], seeds: [seed(15, 2), seed(16, 2), seed(17, 2)],
    qualifiers: { 17: { seedLand: 3 } },
  });
  await fixture.run();
  assert.deepEqual(fixture.calls.slice(-2), [['plant', 1, 15], ['plant', 2, 16]]);
});

test('低库存回退逆序走订单槽位，零库存结束当前目录并保留已比较的最小量', async () => {
  const fixture = demandFixture({
    orders: [order(1, []), order(2, []), order(3, [])],
    orderFruits: (level) => ({ 1: [14], 2: [11, 12], 3: [6, 8] })[level],
    fruits: [{ cId: 6, amount: 1 }, { cId: 8, amount: 1 }, { cId: 11, amount: 0 }, { cId: 14, amount: 2 }],
    options: { autoCommit1: true, autoCommit3: true }, lands: [empty(1, 4), empty(2)],
    seeds: [6, 8, 11, 12, 14].map((id) => seed(id, 2)),
    qualifiers: { 12: { seedLand: 3 } },
  });
  await fixture.run();
  assert.deepEqual(fixture.calls.slice(-2), [['plant', 1, 11], ['plant', 2, 6]]);

  const tied = demandFixture({
    orders: [order(3, []), order(2, []), order(1, [])],
    orderFruits: (level) => ({ 1: [14], 2: [11], 3: [6] })[level],
    fruits: [6, 11, 14].map((id) => ({ cId: id, amount: 1 })),
    options: { autoCommit1: true, autoCommit3: true }, lands: [empty(1)],
    seeds: [6, 11, 14].map((id) => seed(id, 2)),
  });
  await tied.run();
  assert.deepEqual(tied.calls.at(-1), ['plant', 1, 14]);
});

test('低库存选种用仓库等级交换后的首个正库存，目录回退可沿用在种作物', async () => {
  const warehouse = demandFixture({
    orders: [order(1, [])], orderFruits: () => [6, 8], options: { autoCommit1: true },
    fruits: [{ cId: 6, amount: 9 }, { cId: 8, amount: 2 }],
    boughtFruits: [{ cId: 6, amount: 1 }, { cId: 9, amount: 15 }], qualifiers: { 9: { level: 50 } },
    lands: [empty(1)], seeds: [seed(6, 1), seed(8, 1)],
  });
  await warehouse.run();
  assert.deepEqual(warehouse.calls.at(-1), ['plant', 1, 6]);

  const tagged = demandFixture({
    orders: [order(1, [])], orderFruits: () => [40], options: { autoCommit1: true },
    fruits: [{ cId: 10, amount: 5 }, { cId: 6, amount: 1 }],
    lands: [empty(1), empty(2)], ordinaryPlantings: [40, 8],
    seeds: [40, 10, 8, 6].map((id) => seed(id, 2)), catalogIds: [6, 8, 10],
    cropShopTags: (id) => ({ order: id === 6, work: id === 8 || id === 10 }),
    qualifiers: { 10: { nativeCatalogIndex: 0 }, 8: { nativeCatalogIndex: 1 }, 6: { nativeCatalogIndex: 2 } },
  });
  await tagged.run();
  assert.deepEqual(tagged.calls.slice(-2), [['plant', 1, 8], ['plant', 2, 8]]);
});

test('加工策略用实际成品库存分辨缺单与常备，独立轮转加工材料和直购果', async () => {
  const lands = [empty(1), empty(2), empty(3), empty(4), empty(5)];
  const recipes = [
    { id: 101, level: 2, sellPrice: 50, workSeconds: 600, materials: [{ id: 8, count: 7 }] },
    { id: 102, level: 2, sellPrice: 30, workSeconds: 200, orderLevel: 3, materials: [{ id: 10, count: 7 }] },
    { id: 103, level: 3, sellPrice: 100, workSeconds: 300, materials: [{ id: 11, count: 7 }] },
  ];
  const fixture = demandFixture({
    orders: [order(1, [orderFruit(20, 25)]), order(2, [orderProduct(101, 3), orderFruit(7, 7)])],
    products: [{ id: 101, num: 2 }, { id: 103, num: 3 }],
    seeds: [seed(7, 1), seed(8, 3), seed(10, 2), seed(11, 2)], recipes, lands,
    options: { timeLandPlantStrategy: '加工坊秘方果实', workStockTarget: 2, timeLandRules: {
      2: { primary: '订单缺少果实种子' },
      4: { primary: '订单缺少果实种子' },
    } },
  });
  await fixture.run();
  assert.deepEqual(fixture.calls, [
    ['orders'], ['fruits', undefined], ['fruits', 1], ['work', '900001'], ['products'],
    ['plant', 1, 8], ['plant', 2, 8], ['plant', 3, 8], ['plant', 4, 7],
  ]);
});

test('最后一个合格常备配方的材料在加工缺口表末尾再加入一次', async () => {
  const fixture = demandFixture({
    orders: [], seeds: [seed(8, 1), seed(10, 2)], lands: [empty(1), empty(2), empty(3)],
    recipes: [
      { id: 101, level: 2, sellPrice: 50, workSeconds: 200, materials: [{ id: 8, count: 6 }] },
      { id: 102, level: 2, sellPrice: 30, workSeconds: 600, materials: [{ id: 10, count: 6 }] },
    ],
    options: { timeLandPlantStrategy: '加工坊秘方果实', workStockTarget: 2 },
  });
  await fixture.run();
  assert.deepEqual(fixture.calls.slice(-3), [['plant', 1, 8], ['plant', 2, 10], ['plant', 3, 10]]);
});

test('加工主策略的配方没有可用种子时借用订单缺口', async () => {
  const fixture = demandFixture({
    orders: [order(1, [orderFruit(6, 5)])], orderFruits: () => [8],
    seeds: [seed(6, 1), seed(8, 1)], lands: [empty(1)],
    recipes: [{ id: 101, level: 2, sellPrice: 50, workSeconds: 200, materials: [{ id: 999, count: 6 }] }],
    qualifiers: { 999: { shopVisible: false } },
    options: { autoCommit1: true, timeLandPlantStrategy: '加工坊秘方果实' },
  });
  await fixture.run();
  assert.deepEqual(fixture.calls.at(-1), ['plant', 1, 6]);
});

test('加工勾选模式使用指定配方，点券购种未确认时停止后续播种', async () => {
  const options = { timeLandPlantStrategy: '加工坊秘方果实', workStrategy: '加工下面打钩的', workSelectedRecipeId: 102 };
  const fixtures = {
    orders: [], seeds: [seed(8, 5)], lands: [empty(1), empty(2)],
    recipes: [
      { id: 101, level: 1, sellPrice: 100, workSeconds: 360, materials: [{ id: 8, count: 50 }] },
      { id: 102, level: 1, sellPrice: 10, workSeconds: 360, materials: [{ id: 10, count: 18 }] },
    ],
    options, qualifiers: { 10: { seedCouponPrice: 50 } },
  };
  const stopped = demandFixture({ ...fixtures, onBuy: () => timeOut });
  assert.equal(await stopped.run(), timeOut);
  assert.deepEqual(stopped.calls.slice(5), [['NCBuyDQ', { type: 1, tId: 10, number: 1 }]]);
  const success = demandFixture(fixtures);
  await success.run();
  assert.deepEqual(success.calls.slice(5), [
    ['NCBuyDQ', { type: 1, tId: 10, number: 1 }], ['plant', 1, 10],
    ['NCBuyDQ', { type: 1, tId: 10, number: 1 }], ['plant', 2, 10],
  ]);
  const reasons = [];
  const rejected = demandFixture({ ...fixtures, onBuy: () => ok({ code: 0, direction: 'VIP用户才能购买' }),
    onSeedShortage: (reason) => reasons.push(reason) });
  await rejected.run();
  assert.deepEqual(rejected.calls.slice(5), [['NCBuyDQ', { type: 1, tId: 10, number: 1 }]]);
  assert.deepEqual(reasons, ['时光农地第 1 号地播种失败，购买种子需要农场 VIP']);

  const fallback = demandFixture({ orders: [], lands: [empty(1)], qualifiers: { 10: { seedCouponPrice: 50, farmVipSeed: true } },
    options: { timeLandPlantStrategy: '背包内最赚钱种子', timeLandRules: { 1: { fallback: '列表打钩种子', fallbackSeedId: 10 } } },
    onBuy: () => ok({ code: 0, direction: 'VIP用户才能购买' }), onSeedShortage: (reason) => reasons.push(reason) });
  await fallback.run();
  assert.deepEqual(fallback.calls, [['NCBuyDQ', { type: 1, tId: 10, number: 1 }]]);
  assert.equal(reasons.length, 2);
});

test('时光地背包、收益和经验选种均可选中同轮节气名单内的种子', async () => {
  for (const strategy of ['背包内最赚钱种子', '最赚金币', '最赚点券', '最高经验']) {
    const lands = [empty(1), empty(2)];
    const qualifiers = strategy === '最赚点券' ? { seedCouponPrice: 1 } : {};
    const fixture = demandFixture({ orders: [], lands, seeds: [seed(8, 2), seed(9, 2)], catalogIds: [8, 9],
      qualifiers: {
        8: { ...qualifiers, harvestExp: 5, sellPrice: 10, matureSeconds: 3600 },
        9: { ...qualifiers, harvestExp: 50, sellPrice: 100, matureSeconds: 3600 },
      },
      options: { timeLandPlantStrategy: strategy, timeLandRules: { 2: { primary: '节气种子' } } },
    });
    let reads = 0;
    await runDesktopTimePlanting({ cgi: fixture.cgi, catalog: fixture.catalog, options: fixture.config, now, lands, empty: lands,
      demandAccount: { catalog: fixture.catalog, options: fixture.config, farm: { user: { level: 20 } } },
      readSeasonHome: async () => { reads++; return ok({ seedList: [{ id: 9, count: 1 }] }); },
      onAction() {}, onSeedShortage: assert.fail });
    assert.equal(reads, 1);
    assert.deepEqual(fixture.calls, [['plant', 1, 9], ['plant', 2, 9]], strategy);
  }
});

test('时光收益与经验策略对已有会员种子按截止秒判定，即使会员等级为零', async () => {
  for (const strategy of ['最赚金币', '最赚点券', '最高经验']) {
    for (const [expires, tier, expected] of [[now + 1, 0, 9], [now, 4, 8], [now - 1, 4, 8]]) {
      const currency = strategy === '最赚点券' ? { seedCouponPrice: 1 } : {};
      const fixture = demandFixture({ orders: [], lands: [empty(1)], seeds: [seed(8, 1), seed(9, 1)], catalogIds: [8, 9],
        options: { timeLandPlantStrategy: strategy }, farm: { user: { level: 20, vip: tier, last_t: expires } },
        qualifiers: { 8: { ...currency, sellPrice: 10, harvestExp: 1, matureSeconds: 3600 },
          9: { ...currency, farmVipSeed: true, sellPrice: 100, harvestExp: 100, matureSeconds: 3600 } },
      });
      await fixture.run();
      assert.deepEqual(fixture.calls, [['plant', 1, expected]], strategy);
    }
  }
});

test('时光收益策略在会员到期前可买缺少的会员种子，到期当秒改播库存', async () => {
  for (const strategy of ['最赚金币', '最赚点券', '最高经验']) {
    const coupon = strategy === '最赚点券';
    const currency = coupon ? { seedCouponPrice: 1 } : {};
    for (const expires of [now + 1, now]) {
      const fixture = demandFixture({ orders: [], lands: [empty(1)], seeds: [seed(8, 1)], catalogIds: [8, 9],
        options: { timeLandPlantStrategy: strategy }, farm: { user: { level: 20, vip: 0, last_t: expires } },
        qualifiers: { 8: { ...currency, sellPrice: 10, harvestExp: 1, matureSeconds: 3600 },
          9: { ...currency, farmVipSeed: true, sellPrice: 100, harvestExp: 100, matureSeconds: 3600 } },
      });
      await fixture.run();
      const purchase = coupon ? ['NCBuyDQ', { type: 1, tId: 9, number: 1 }] : ['BuySeed', { cId: 9, number: 1 }];
      assert.deepEqual(fixture.calls, expires > now ? [purchase, ['plant', 1, 9]] : [['plant', 1, 8]], strategy);
    }
  }
});

test('商店候选按净收益和实际会员状态参与时光选种', async () => {
  const fixture = demandFixture({
    orders: [], seeds: [seed(6, 1), seed(12, 1)], lands: [empty(1), empty(2), empty(3)],
    farm: { user: { level: 20, coupon: 2000, yellowstatus: 2, vip: 4, last_t: now } },
    catalogIds: [6, 7, 8, 9, 10, 11, 12, 13],
    qualifiers: {
      6: { harvestExp: 3, matureSeconds: 3600 },
      7: { harvestExp: 1, sellPrice: 35, seedPrice: 200, matureSeconds: 3600 },
      8: { harvestExp: 2, sellPrice: 30, seedPrice: 25, matureSeconds: 3600 },
      9: { harvestExp: 1, sellPrice: 15, seedCouponPrice: 80, matureSeconds: 3600 },
      10: { harvestExp: 1, sellPrice: 16, seedCouponPrice: 90, matureSeconds: 3600 },
      11: { harvestExp: 20, sellPrice: 1, matureSeconds: 3600 },
      12: { harvestExp: 900, organicSeed: true, sellPrice: 200, matureSeconds: 3600 },
      13: { harvestExp: 400, farmVipSeed: true, sellPrice: 300, matureSeconds: 3600 },
    },
    options: { timeLandPlantStrategy: '最赚金币', timeLandRules: {
      2: { primary: '最赚点券' }, 3: { primary: '最高经验' },
    } },
    onBuy: () => ok({ num: 1 }),
  });
  // The ordinary shop's ecode accepts the purchase, while NCBuyDQ requires code=1.
  const result = await fixture.run();
  assert.equal(result.data.ecode, 0);
  assert.deepEqual(fixture.calls, [
    ['BuySeed', { cId: 8, number: 1 }], ['plant', 1, 8],
    ['NCBuyDQ', { type: 1, tId: 10, number: 1 }],
  ]);
  const confirmed = demandFixture({
    orders: [], lands: [empty(1)], farm: { user: { level: 20, yellowstatus: 2, vip: 4, last_t: now } },
    catalogIds: [11, 12, 13], options: { timeLandPlantStrategy: '最高经验' },
    qualifiers: {
      11: { harvestExp: 20, matureSeconds: 3600 },
      12: { harvestExp: 900, organicSeed: true, matureSeconds: 3600 },
      13: { harvestExp: 400, farmVipSeed: true, matureSeconds: 3600 },
    },
  });
  assert.equal(await confirmed.run(), undefined);
  assert.deepEqual(confirmed.calls, [['BuySeed', { cId: 11, number: 1 }], ['plant', 1, 11]]);
});

test('时光图鉴缺种时按会员到期秒判断购买资格，已有未点亮种子优先使用', async () => {
  for (const [expires, seeds, expected] of [
    [now + 1, [], [['history'], ['BuySeed', { cId: 8, number: 1 }], ['plant', 1, 8]]],
    [now, [], [['history'], ['BuySeed', { cId: 9, number: 1 }], ['plant', 1, 9]]],
    [now, [seed(8, 1)], [['history'], ['plant', 1, 8]]],
  ]) {
    const fixture = demandFixture({ orders: [], lands: [empty(1)], seeds, catalogIds: [8, 9],
      history: [{ cId: 12, harvestNumber: 1 }], farm: { user: { level: 20, vip: 0, last_t: expires } },
      qualifiers: { 8: { farmVipSeed: true } }, options: { timeLandPlantStrategy: '点亮图鉴' } });
    await fixture.run();
    assert.deepEqual(fixture.calls, expected);
  }
});

test('时光图鉴按目录先用背包未点亮种子，三星模式再购未点亮种子及续种不足三星作物', async () => {
  const fixture = demandFixture({
    orders: [], lands: [empty(1), empty(2), empty(3), empty(4)],
    seeds: [seed(10, 1), seed(9, 1), seed(6, 1), seed(11, 1), seed(12, 1, 2)],
    catalogIds: [12, 9, 11, 8, 10, 6],
    ordinaryPlantings: [11],
    history: [{ cId: 9, harvestNumber: 1 }, { cId: 10, harvestNumber: 110 }, { cId: 12, harvestNumber: 0 }],
    options: { timeLandPlantStrategy: '点亮图鉴', timeLandRules: {
      2: { primary: '点亮3星图鉴' }, 3: { primary: '点亮3星图鉴' },
      4: { fallback: '列表打钩种子', fallbackSeedId: 10 },
    } },
    onBuy: () => ok({ num: 1 }),
  });
  assert.equal(await fixture.run(), undefined);
  assert.deepEqual(fixture.calls, [
    ['history'], ['plant', 1, 6], ['BuySeed', { cId: 8, number: 1 }], ['plant', 2, 8],
    ['plant', 3, 9], ['plant', 4, 10],
  ]);
});

test('急速点亮只在首季已收并有适配替换种子时单块翻地，确认后回读土地', async () => {
  const config = {
    orders: [],
    lands: [
      { ...empty(1, 8), cropId: 6, stage: 3, season: 0 },
      { ...empty(2, 2), cropId: 7, stage: 2, season: 1 },
      { ...empty(3, 4), cropId: 8, stage: 2, season: 1 },
      { ...empty(4, 4), cropId: 9, stage: 2, season: 1 },
    ],
    seeds: [seed(10, 2)], catalogIds: [8, 10],
    history: [{ cId: 8, harvestNumber: 12 }],
    options: { timeLandPlantStrategy: '急速点亮(收获一季挖掉)' },
    qualifiers: { 10: { seedLand: 3 } },
  };
  const home = { res: { farmlandstatus: [{ landid: 3, a: 0, b: 0 }] } };
  const homes = [];
  const confirmed = demandFixture({ ...config, timeHome: home, onHome: (fresh) => homes.push(fresh) });
  assert.equal(await confirmed.run(), undefined);
  assert.deepEqual(confirmed.calls, [['history'], ['NCTimeDig', { landid: 3 }], ['time-home']]);
  assert.deepEqual(homes, [{ ecode: 0, ...home }]);
  for (const stage of [8, -1]) {
    const lands = config.lands.map(land => ({ ...land, stage }));
    const growing = demandFixture({ ...config, lands, timeHome: home });
    await growing.run();
    assert.deepEqual(growing.calls, confirmed.calls);
    const occupied = demandFixture({ ...config, lands: [...lands, { ...empty(5), cropId: 10, stage, season: 0 }] });
    await occupied.run();
    assert.deepEqual(occupied.calls, [['history']]);
  }
  const uncertain = demandFixture({ ...config, onDig: () => timeOut, onHome: assert.fail });
  assert.equal(await uncertain.run(), timeOut);
  assert.deepEqual(uncertain.calls, [['history'], ['NCTimeDig', { landid: 3 }]]);
  const lit = demandFixture({ ...config, history: [{ cId: 10, harvestNumber: 1 }] });
  await lit.run();
  assert.deepEqual(lit.calls, [['history']]);
  const unknownCrop = demandFixture({ ...config, history: [{ cId: 99, harvestNumber: 12 }] });
  await unknownCrop.run();
  assert.deepEqual(unknownCrop.calls, [['history']]);
});

test('桌面种植锁同时排除时光图鉴的背包种子和普通商店候选', async () => {
  const fixture = demandFixture({
    orders: [], lands: [empty(1)], seeds: [seed(6, 10), seed(10, 2)], catalogIds: [6, 8, 10], history: [],
    seedLocked: (kind, id) => kind === 'plant' && (id === 6 || id === 8),
    options: { timeLandPlantStrategy: '点亮图鉴' },
  });
  await fixture.run();
  assert.deepEqual(fixture.calls, [['history'], ['plant', 1, 10]]);
});

test('化肥只用于本期节气的一季末段，按原版减时、库存和土地位值选择有机肥', async () => {
  const land = (id, overrides = {}) => ({ id, bitmap: 0, cropId: 11, stage: 5, season: 0, plantedAt: now - 16000, ...overrides });
  const lands = [land(1), land(2, { season: 1 }), land(3, { stage: 4 }), land(4, { bitmap: 4 }), land(5, { cropId: 12 }), land(6, { bitmap: 2 })];
  const calls = [];
  const cgi = {
    async getUserSeed() { return array([{ type: 3, tId: 24, amount: 10 }, { type: 3, tId: 25, amount: 3 }]); },
    async callNC(name) {
      assert.equal(name, 'NCTool');
      return array([{ tId: 24, tName: '高速化肥', effect: 9000 }, { tId: 25, tName: '有机化肥', effect: 9000 }]);
    },
    async timeFertilize(...args) { calls.push(args); return ok(); },
    async getTimeSpace() { calls.push(['home']); return ok({ res: { farmlandstatus: [] } }); },
  };
  await runDesktopTimeFertilizer({ cgi, catalog, lands, now,
    readSeedShop: async () => ok({ shop: [] }),
    readSeasonHome: async () => ok({ seedList: [{ id: 11, count: 10 }] }), onAction() {},
    onHome: (data) => { assert.ok(data.res); },
  });
  assert.deepEqual(calls, [[1, 25], [1, 25], [6, 25], ['home']]);
});

test('位值 2 的时光地按作物类别算成熟秒，特殊作物只在剩余 9000 秒以内施肥', async () => {
  const lands = [11, 12, 13, 12, 13].map((cropId, i) => ({ id: i + 1, bitmap: 2, cropId, stage: 5, season: 0,
    plantedAt: now - (i < 3 ? 14999 : 15000) }));
  const calls = [];
  const cgi = {
    async getUserSeed() { return array([{ type: 3, tId: 25, amount: 5 }]); },
    async callNC() { return array([{ tId: 25, tName: '有机化肥', effect: 9000 }]); },
    async timeFertilize(id) { calls.push(id); return ok(); },
    async getTimeSpace() { return ok(); },
  };
  const cycle = { cgi, lands, now, onAction() {},
    catalog: { crop: id => ({ ...catalog.crop(id), level: 0, organicSeed: id === 12 }) },
    readSeasonHome: async () => ok({ seedList: [11, 12, 13].map(id => ({ id, count: 1 })) }),
    readSeedShop: async () => ok({ shop: [shop(1, 13, 1, 0, 10)] }) };
  await runDesktopTimeFertilizer(cycle);
  assert.deepEqual(calls, [1, 4, 5]);
  calls.length = 0;
  await runDesktopTimeFertilizer({ ...cycle, readSeedShop: async () => ok({ shop: [] }), hasLimitedTimeCrop: id => id === 13 });
  assert.deepEqual(calls, [1, 4, 5]);
});

test('时光节气施肥从目录时刻推算末段，核对分界秒与首页成熟标志', async () => {
  const lands = [[16200, 5], [16201, 8], [21600, -1], [21601, 5], [17000, 6]].map(([elapsed, stage], i) =>
    ({ id: i + 1, bitmap: 2, cropId: 11, stage, season: 0, plantedAt: now - elapsed }));
  const calls = [];
  const cgi = {
    async getUserSeed() { return array([{ type: 3, tId: 25, amount: 5 }]); },
    async callNC() { return array([{ tId: 25, tName: '有机化肥', effect: 9000 }]); },
    async timeFertilize(id) { calls.push(id); return ok(); },
    async getTimeSpace() { return ok(); },
  };
  await runDesktopTimeFertilizer({ cgi, lands, now, onAction() {},
    catalog: { crop: id => ({ ...catalog.crop(id), growthStageSeconds: [200, 2000, 8000, 18059, 24000] }) },
    readSeasonHome: async () => ok({ seedList: [{ id: 11, count: 1 }] }), readSeedShop: async () => ok({ shop: [] }) });
  assert.deepEqual(calls, [2, 3]);
});

test('时光施肥按本地目录区分白萝卜的第四阶段与玉米的第五阶段', async () => {
  const game = new GameData();
  await game.refresh();
  const lands = [[2, 25200], [2, 25201], [4, 36000], [4, 36001]].map(([cropId, elapsed], i) =>
    ({ id: i + 1, bitmap: 0, cropId, stage: 3, season: 0, plantedAt: now - elapsed }));
  const calls = [];
  const cgi = {
    async getUserSeed() { return array([{ type: 3, tId: 27, amount: 4 }]); },
    async callNC() { return array([{ tId: 27, tName: '有机化肥', effect: 19800 }]); },
    async timeFertilize(id) { calls.push(id); return ok(); },
    async getTimeSpace() { return ok(); },
  };
  await runDesktopTimeFertilizer({ cgi, catalog: game, lands, now, onAction() {},
    readSeasonHome: async () => ok({ seedList: [{ id: 2, count: 1 }, { id: 4, count: 1 }] }), readSeedShop: assert.fail });
  assert.deepEqual(calls, [2, 4]);
});

test('时光节气肥按整组派发并扣首条同编号库存，只有成功回包记施肥', async () => {
  const lands = [1, 2].map(id => ({ id, bitmap: 0, cropId: 11, stage: 5, season: 0, plantedAt: now - 16000 }));
  for (const [amounts, reply, expected] of [
    [[2], ok({ ecode: -5 }), [1, 1, 'home']],
    [[1, 2], ok({ ecode: -5 }), [1, 1, 2, 2, 'home']],
    [[2], timeOut, [1]],
  ]) {
    const calls = [];
    const cgi = {
      async getUserSeed() { return array(amounts.map(amount => ({ type: 3, tId: 25, amount }))); },
      async callNC() { return array([{ tId: 25, tName: '有机化肥', effect: 9000 }]); },
      async timeFertilize(id) { calls.push(id); return reply; },
      async getTimeSpace() { calls.push('home'); return ok(); },
    };
    await runDesktopTimeFertilizer({ cgi, catalog, lands, now, onAction: assert.fail,
      readSeasonHome: async () => ok({ seedList: [{ id: 11, count: 10 }] }) });
    assert.deepEqual(calls, expected);
  }
});

test('目录读取原版最后生长阶段，普通农场工作轮使用无目标字段的批量翻地并读库存', async () => {
  const game = new GameData();
  await game.refresh();
  assert.equal(game.crop(6085).lastGrowthStage, 5);
  const calls = [];
  const cgi = new Proxy({
    // 0x6d3239 clears only land IDs acknowledged in res.farmlandstatus.
    async timeBatchDig(...args) { calls.push(['dig', ...args]); return ok({ res: { farmlandstatus: [{ landid: 30 }] } }); },
    async callNC(name) {
      // 0x7465ac marks silver-coin shop crops at +0x25 so 0x74bbc0 skips crop 13 in both passes.
      if (name === 'NCCheckTimeSeed') return ok({ shop: [shop(1, 13, 1, 0, 10)] });
      return timeOut;
    },
    async getUserSeed() { calls.push(['bag']); return array([seed(6, 1)]); },
    async timePlant(...args) { calls.push(['plant', ...args]); return ok(); },
  }, { get: (target, key) => target[key] ?? (async () => timeOut) });
  const ctx = {
    uId: '900001', qq: '900001', cgi, gamedata: { ...catalog, timeGarden: {} },
    farm: { ...FARM_DEFAULTS, autoAcceptFriends: false, closeLoginSign: true, autoPlantTimeSeed: false,
      timeLandRules: { 30: { enabled: true, primary: '列表打钩种子', primarySeedId: 6 } } },
    global: { ...GLOBAL_DEFAULTS, safeMode: true }, whiteList: new Set(),
    rawFarmIndex: null, rawTimeLands: [{ landid: 30, a: 11, b: 7, bitmap: 0 }], rawFishList: [],
    rawWish: null, rawHive: null, rawEssence: null, nowSec: () => now,
    log() {}, noteAction() {}, onAuthExpired: assert.fail, onStrike: assert.fail,
  };
  assert.equal(await new FarmEngine().runCycle(ctx), true);
  assert.deepEqual(calls, [['dig'], ['bag'], ['plant', 30, 6]]);
});

test('时光任务按首页顺序领奖和施肥，任务 7 先普通肥后有机肥并早于收获', async () => {
  const calls = [];
  const uId = '80000000000000001';
  const cgi = new CgiClient({ now: () => now * 1000, gtk: () => 0, uId, async fetch(url, init) {
    const action = new URL(url).searchParams.get('act');
    const fields = new URLSearchParams(init.body);
    if (action === '2280001') return Response.json({ ecode: 0, shop: [shop(8, 16, 100, 0, 20)] });
    if (action === '9') return Response.json({ ecode: 0, seedList: [{ id: 11, count: 1 }] });
    if (action === 'getUserSeed') return Response.json([18, 4, 12, 2].map(tId => ({ tId, type: 3, amount: 1 })));
    if (action === 'getTools') {
      // 0x7018e8 loads fertilizer definitions with type === 3 and skips non-type-3 entries.
      return Response.json([
        { tId: 2, type: 3, tName: '普通化肥' }, { tId: 4, type: 3, tName: '有机化肥' },
        { tId: 12, type: 3, tName: '高速化肥' }, { tId: 18, type: 3, tName: '点券有机肥' },
        { tId: 99, type: 24, tName: '普通鱼食' },
      ]);
    }
    if (action === 'gettaskaward') calls.push(['reward', fields.get('appid'), fields.get('taskid')]);
    if (action === 'fertilize') {
      calls.push(['fertilize', fields.get('appid'), fields.get('landid'), fields.get('toolid')]);
      if (fields.get('toolid') === '12') return Response.json({ ecode: -7 });
    }
    if (action === 'batchharvest') calls.push(['harvest']);
    return Response.json({ ecode: 0 });
  } });
  cgi.setPacing(false);
  const crops = new Map([
    [11, {}], [12, { organicSeed: true, level: 0, totalGrowSeconds: 28800 }], [13, {}],
    [14, { seedCouponPrice: 1 }], [15, { organicSeed: true, level: 0, totalGrowSeconds: 28799 }],
    [16, {}], [17, {}],
  ]);
  const home = { farmlandstatus: [14, 15, 16, 11, 12, 13, 17].map((id, index) => ({
    landid: 30 + index, a: id, b: id === 17 ? 6 : 3, bitmap: 0,
  })), userinfo: { level: 1, timemoney: 0, timeenergy: 0 },
  tasks: [{ id: 81, status: '2' }, { id: 7, status: 1, count: 0 }, { id: 82, status: 2 }, { id: 8, status: 1, count: 1 }] };
  const farm = { ...FARM_DEFAULTS, autoAcceptFriends: false, autoTimeLimitedSeed: false, autoPlantTimeSeed: false,
    timeAutoSellRice: false, timeAutoAnswerNpc: false, timeAutoTool: false };
  const ctx = {
    uId, qq: '900001', cgi, gamedata: { crop: id => crops.has(id) ? { id, ...crops.get(id) } : undefined, timeGarden: {} },
    farm, global: { ...GLOBAL_DEFAULTS, safeMode: true }, whiteList: new Set(),
    rawFarmIndex: null, rawTimeLands: home.farmlandstatus, rawTimeHome: { ecode: 0, res: home }, rawFishList: [],
    rawWish: null, rawHive: null, rawEssence: null, nowSec: () => now,
    log() {}, noteAction() {}, onAuthExpired: assert.fail, onStrike: assert.fail,
  };
  const engine = new FarmEngine();
  assert.equal(await engine.runCycle(ctx), true);
  assert.deepEqual(calls, [
    ['reward', '353', '81'], ['fertilize', '353', '35', '12'], ['fertilize', '353', '33', '4'],
    ['fertilize', '353', '34', '4'], ['reward', '353', '82'], ['harvest'],
  ]);
  calls.length = 0;
  assert.equal(await engine.runCycle(ctx), true);
  assert.deepEqual(calls, [['harvest']]);
});

test('缺普通肥时任务仍计入普通候选，开启领奖时不重跑同一首页的施肥', async () => {
  const calls = [];
  const cgi = new Proxy({
    async callNC(name) {
      // 0x7465ac marks silver-coin shop crops at +0x25 so 0x74bbc0 skips crop 13 in both passes.
      if (name === 'NCCheckTimeSeed') return ok({ shop: [shop(1, 13, 1, 0, 10)] });
      if (name === 'NCHBHome') return ok({ seedList: [{ id: 11 }] });
      // 0x7018e8 filters fertilizer tools by type === 3.
      if (name === 'NCTool') return array([{ tId: 4, type: 3, tName: '有机肥' }, { tId: 2, type: 24, tName: '鱼食' }]);
      return ok();
    },
    async getUserSeed() { return array([{ type: 3, tId: 4, amount: 1 }]); },
    async timeFertilize(id, toolId) { calls.push([id, toolId]); return ok(); },
    async callNCOnce(name, params) {
      if (name === 'NCTimeGetTaskGift') calls.push(['reward', params.taskid]);
      return ok();
    },
  }, { get: (target, key) => target[key] ?? (async () => ok()) });
  const home = { farmlandstatus: [{ landid: 3, a: 13, b: 1 }, { landid: 4, a: 11, b: 1 }, { landid: 2, a: 12, b: 1 }],
    userinfo: { level: 1, timeenergy: 0, timemoney: 0 },
    tasks: [{ id: 7, status: 1, count: 1 }, { id: 83, status: 2 }] };
  const ctx = {
    uId: '80000000000000001', qq: '900001', cgi, gamedata: { ...catalog, timeGarden: {} },
    farm: { ...FARM_DEFAULTS, autoAcceptFriends: false, autoTimeLimitedSeed: false, autoPlantTimeSeed: false,
      timeAutoAnswerNpc: false, timeAutoClaimTask: false, timeAutoTool: false },
    global: { ...GLOBAL_DEFAULTS, safeMode: true }, whiteList: new Set(),
    rawFarmIndex: null, rawTimeHome: { ecode: 0, res: home }, rawTimeLands: home.farmlandstatus, rawFishList: [],
    hasLimitedTimeCrop: id => id === 13,
    rawWish: null, rawHive: null, rawEssence: null, nowSec: () => now,
    log() {}, noteAction() {}, onAuthExpired: assert.fail, onStrike: assert.fail,
  };
  const engine = new FarmEngine();
  assert.equal(await engine.runCycle(ctx), true);
  assert.deepEqual(calls, [[4, 4]]);
  ctx.farm = { ...ctx.farm, timeAutoClaimTask: true };
  assert.equal(await engine.runCycle(ctx), true);
  assert.deepEqual(calls, [[4, 4], ['reward', 83]]);

  // Direct check that hasLimitedTimeCrop excludes crop 13 even when NCCheckTimeSeed returns empty shop.
  const directCalls = [];
  await runDesktopTimeFarmTasks({
    cgi: {
      ...cgi,
      async callNC(name) {
        if (name === 'NCCheckTimeSeed') return ok({ shop: [] });
        return cgi.callNC(name);
      },
      async timeFertilize(id, toolId) { directCalls.push([id, toolId]); return ok(); },
    },
    catalog,
    lands: [{ id: 3, cropId: 13, stage: 1, bitmap: 0 }, { id: 4, cropId: 11, stage: 1, bitmap: 0 }, { id: 2, cropId: 12, stage: 1, bitmap: 0 }],
    tasks: [{ id: 7, status: 1, count: 1 }],
    fertilize: true,
    claimRewards: false,
    readSeasonHome: async () => ok({ seedList: [{ id: 11 }] }),
    hasLimitedTimeCrop: id => id === 13,
    canWrite: () => true,
    onAction() {},
  });
  assert.deepEqual(directCalls, [[4, 4]]);
});

test('时光工作轮优先播限购种，选第一个启用的剩余空地连续训练，刷满回读后按设置补种', async () => {
  const calls = [];
  const actor = '900001';
  const limits = new DailyExperienceLimits();
  const engine = new FarmEngine(limits);
  const frequency = new FarmOperationFrequency(limits);
  let landRows = [
    { landid: 100, a: 32, b: 1, bitmap: 0 }, { landid: 105, a: 0, b: 0, bitmap: 0 },
    { landid: 110, a: 0, b: 0, bitmap: 0 }, { landid: 117, a: 0, b: 0, bitmap: 0 },
  ];
  let limited = 1;
  let grass = 0;
  let ordinary = 1;
  let gained = 2;
  const home = () => ({ farmlandstatus: landRows, userinfo: { level: 1, timeenergy: 0, timemoney: 0 } });
  const cgi = new CgiClient({ now: () => now * 1000, gtk: () => 0, uId: actor, async fetch(url, init) {
    const dest = new URL(url);
    const name = dest.pathname.split('/').at(-1);
    const act = dest.searchParams.get('act');
    const fields = new URLSearchParams(init.body);
    if (act === '2280001') return Response.json({ ecode: 0, shop: [shop(19, 6118, 6, 2, 100)] });
    if (name === 'cgi_farm_getuserseed') {
      calls.push(['bag']);
      return Response.json([seed(6118, limited), seed(40, grass), seed(6, ordinary)]);
    }
    if (act === 'dig') {
      const id = Number(fields.get('landid'));
      calls.push(['dig', id]);
      landRows = landRows.map((land) => land.landid === id ? { ...land, a: 0, b: 0 } : land);
      return Response.json({ ecode: 0 });
    }
    if (name === 'cgi_farm_buyseed') {
      calls.push(['buy', fields.get('cId'), fields.get('number')]);
      grass = 75;
      return Response.json({ code: 1, num: 75 });
    }
    if (act === 'plant') {
      const id = Number(fields.get('landid'));
      const crop = Number(fields.get('cropid'));
      calls.push(['plant', id, crop]);
      landRows = landRows.map((land) => land.landid === id ? { ...land, a: crop, b: 1 } : land);
      if (crop === 6118) limited--;
      if (crop === 6) ordinary--;
      const tmpexp = gained > 0 ? 1 : 0;
      if (crop === 40) {
        grass--;
        gained--;
      }
      return Response.json({ ecode: 0, res: { tmpexp } });
    }
    if (name === 'cgi_farm_time_space' && act === 'index') {
      calls.push(['home']);
      return Response.json({ ecode: 0, res: home() });
    }
    return Response.json({ ecode: 0 });
  } }, '', { onFarmNativeReply: (action, reply, params) => frequency.observe(action, reply, params, now, () => true) });
  cgi.setPacing(false);
  let cached = home();
  const ctx = {
    uId: actor, qq: actor, cgi, gamedata: { ...catalog, timeGarden: {} },
    farm: { ...FARM_DEFAULTS, autoAcceptFriends: false, closeLoginSign: true,
      autoPlantTimeSeed: false, autoTimeLimitedSeed: true, autoFreshTimeExpOnly: true,
      timeLandRules: { 110: { enabled: true, primary: '列表打钩种子', primarySeedId: 6 } } },
    global: { ...GLOBAL_DEFAULTS, safeMode: true }, whiteList: new Set(),
    rawFarmIndex: null, rawTimeLands: cached.farmlandstatus, rawTimeHome: { ecode: 0, res: cached },
    rawFishList: [], rawWish: null, rawHive: null, rawEssence: null, nowSec: () => now,
    log() {}, noteAction() {}, onAuthExpired: assert.fail, onStrike: assert.fail,
    onTimeFarmHome: (data) => { cached = data.res; },
  };
  await engine.runCycle(ctx);
  await engine.timeTraining;
  assert.deepEqual(calls, [
    ['bag'], ['plant', 105, 6118], ['dig', 110], ['bag'], ['buy', '40', '75'], ['bag'],
    ['plant', 110, 40], ['dig', 110], ['plant', 110, 40], ['dig', 110], ['plant', 110, 40], ['dig', 110], ['home'],
  ]);
  assert.equal(limits.isFull('timeFarm', experienceDay(now)), true);
  await engine.runCycle({ ...ctx, rawTimeHome: { ecode: 0, res: cached }, rawTimeLands: cached.farmlandstatus });
  assert.deepEqual(calls.slice(-2), [['bag'], ['plant', 110, 6]]);
});

test('时光训练写入超时后只回读，种子不足回读库存，换日时不再清理同一块地', async () => {
  const calls = [];
  let active = true;
  let phase = 'timeout';
  let paid = false;
  const cgi = {
    callNCOnce: async (action, params) => {
      calls.push([action, params]);
      if (action === 'BuySeed') { paid = true; return ok(); }
      return ok();
    },
    getUserSeed: async () => { calls.push(['bag']); return array(paid || phase !== 'stock' ? [seed(40, 1)] : []); },
    getTimeSpace: async () => { calls.push(['home']); return ok({ res: { farmlandstatus: [{ landid: 77, a: 0, b: 0 }] } }); },
    timePlant: async () => {
      calls.push(['plant']);
      if (phase === 'timeout') return timeOut;
      if (phase === 'shortfall') { phase = 'stock'; return { ...ok(), ok: false, data: { ecode: -1, direction: '种子不够' } }; }
      active = false;
      return ok({ res: { tmpexp: 0 } });
    },
  };
  const ctx = { cgi, landId: 77, active: () => active, clearAfterTraining: () => true, seedLocked: () => false,
    onFull: assert.fail, onAction() {} };
  await runDesktopTimeTraining(ctx);
  assert.deepEqual(calls, [['NCTimeDig', { landid: 77 }], ['bag'], ['plant'], ['home']]);
  calls.length = 0;
  phase = 'shortfall';
  await runDesktopTimeTraining(ctx);
  assert.deepEqual(calls, [['NCTimeDig', { landid: 77 }], ['bag'], ['plant'],
    ['bag'], ['NCTimeDig', { landid: 77 }], ['BuySeed', { cId: 40, number: 75 }], ['bag'], ['plant']]);
});
