import assert from 'node:assert/strict';
import test from 'node:test';
import { deflateSync } from 'node:zlib';
import { decodeDesktopPlantingSettings } from '../src/desktopPlantingImport.ts';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS, mergeOptions, nativeOptionRangeError } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { resolveFarmPlantingPlots, saveFarmPlotInheritance } from '../src/workers/modules/desktopFarmPlanting.ts';

const now = 1_930_000_000;
const ownerId = '80000000000000001';
const qq = '910011';
const empty = { a: 0, b: 0, bitmap2: 0 };
const vipEmpty = { cropId: 0, cropStatus: 0, bitmap: 0 };
const picked = '列表打钩种子';
const crop = (id, overrides = {}) => ({ id, name: `种子${id}`, totalGrowSeconds: 3600, output: 10, sellPrice: 20,
  seedLand: 0, seedPrice: 5, level: 1, shopVisible: true, ...overrides });

async function run({ farmland = [], newland = [], timeLands = [], rules, inventory, crops, options = {}, responses = {},
  busySlots = [], clockOnly = false, checkClock, user = {}, catalogOptions, onSeedShortage, onTrainingPlotReady, waitingForSeason, reuseEngine, actor = ownerId }) {
  const requests = [];
  const expires = [];
  const wakes = [];
  const plantingStops = [];
  let clock = now;
  const home = { user: { uId: actor, last_t: now + 500, vip: 3, level: 25, ...user }, farmlandStatus: farmland, newland };
  const session = {
    qq, uId: actor, loggedIn: true, now: () => clock * 1000, farmNow: () => clock * 1000,
    authMode: () => 'oauth', gtk: () => '1234', hasCredentials: () => true,
    async fetch(address, init) {
      const url = new URL(address);
      const act = url.searchParams.get('act');
      const body = Object.fromEntries(new URLSearchParams(init.body));
      requests.push({ act, body, path: url.pathname });
      const scripted = responses[act ?? url.pathname.split('/').at(-1)];
      if (scripted?.length) {
        const reply = scripted.shift();
        return Response.json(typeof reply === 'function' ? await reply() : reply);
      }
      if (act === 'run') return Response.json(home);
      if (act === 'getUserSeed') return Response.json(inventory);
      if (act === '2280001') return Response.json({ ecode: 0, shop: [] });
      if (act === 'plant' && url.pathname.endsWith('/cgi_farm_time_space')) return Response.json({ ecode: 0 });
      if (act === 'scarify' || act === '2033005') return Response.json({ ecode: 0 });
      if (act === '2033002' || act === 'buySeed' || act === 'planting') return Response.json({ ecode: 0 });
      return Response.json({ ecode: -5 });
    },
  };
  const cgi = new CgiClient(session, '');
  const gamedata = { crop: (id) => crops.find((entry) => entry.id === id), crops, ...catalogOptions };
  const farm = { ...FARM_DEFAULTS, myHelp: false, closeLoginSign: true, ...options, farmPlotRules: rules };
  const global = { ...GLOBAL_DEFAULTS, safeMode: true, enablePacing: false };
  if (clockOnly) {
    const worker = new AccountWorker(1, session, cgi, gamedata, { push() {} }, farm, RANCH_DEFAULTS, global);
    worker.scheduleLoops = () => {};
    worker.smallLoop = async (domains) => { wakes.push(domains); };
    worker.isDesktopSeedLocked = () => false;
    worker.handleAuthExpired = (reason) => { expires.push(reason); session.loggedIn = false; };
    worker.rememberOwnFarmHome(home);
    worker.lastRawTimeLands = timeLands;
    for (const slot of busySlots) worker.farmEngine.busyVipSlots.add(slot);
    worker.start('farm');
    if (checkClock) await checkClock(worker, { home, requests, wakes, advance: (seconds) => { clock += seconds; } });
    else await worker.checkDesktopFarmLandClock();
    return { requests, expires, wakes, result: session.loggedIn, refreshes: requests.filter(({ act }) => act === 'run').length };
  }
  const engine = reuseEngine ?? new FarmEngine();
  if (waitingForSeason !== undefined) engine.waitingForPlantingSeason = waitingForSeason;
  for (const slot of busySlots) engine.busyVipSlots.add(slot);
  const result = await engine.runCycle({ uId: actor, qq, cgi,
    gamedata, farm, global, whiteList: new Set(), rawFarmIndex: home,
    rawTimeLands: timeLands, rawFishList: [], rawMussel: null, rawHive: null, rawWish: null, rawEssence: null,
    friends: [], nowSec: () => now, log() {}, noteAction() {}, onStrike() {}, onAuthExpired: (reason) => expires.push(reason),
    onTrainingPlotReady,
    onPlantingStop: (reason) => { plantingStops.push(reason); return onSeedShortage?.(reason); },
  });
  return { requests, expires, plantingStops, result, waitingForSeason: engine.waitingForPlantingSeason };
}

test('时光地无编号记录时，作业使用旧档无编号的首选或备选种子', async () => {
  for (const [primary, expected] of [['14', '14'], ['0', '8'], ['"$e"', '14']]) {
    // Keep the original numeric token intact until the compressed file is imported.
    const imported = decodeDesktopPlantingSettings(deflateSync(
      '{"TimeAutoPlant":"0","TimeSameToPre":0,"TimeLandSetCmb":9007199254740993,'
      + '"TimeSeedID":' + primary + ',"TimeLandSetCmbTwo":"05","TimeSeedIDTwo":"$8"}'
    ));
    assert.equal(imported.farmOptions.timeLandSameToPre, false);
    const options = mergeOptions(FARM_DEFAULTS, { ...imported.farmOptions, timeLandRules: imported.timeLandRules });
    const { requests } = await run({ timeLands: [{ landid: 32, bitmap: 0, a: 0, b: 0 }], options, rules: {},
      inventory: [8, 14].map(cId => ({ type: 1, cId, amount: 1 })), crops: [crop(8), crop(14)] });
    assert.deepEqual(requests.filter(r => r.act === 'plant').map(r => r.body.cropid), [expected]);
  }
});

test('普通、VIP 和时光地从旧档精确读取编号键的长整数', async () => {
  const imported = decodeDesktopPlantingSettings(deflateSync(
    '{"1.AutoPlant":true,"1.LandSetCmb":9007199254740993,"1.SeedID":9007199254741001,'
    + '"31.AutoPlant":true,"31.LandSetCmb":1,"31.SeedID":9007199254741003,'
    + '"32.TimeAutoPlant":true,"32.TimeLandSetCmb":1,"32.TimeSeedID":9007199254741005}'
  ));
  const { requests } = await run({ farmland: [empty, empty], newland: [vipEmpty, vipEmpty],
    timeLands: [{ landid: 32, bitmap: 0, a: 0, b: 0 }],
    rules: imported.farmPlotRules, options: { ...imported.farmOptions, timeLandRules: imported.timeLandRules },
    inventory: [9, 11, 13].map(cId => ({ type: 1, cId, amount: 2 })), crops: [crop(9), crop(11), crop(13)] });
  for (const [action, field, expected] of [['planting', 'cId', '9'], ['2033002', 'crop_id', '11'], ['plant', 'cropid', '13']]) {
    assert.deepEqual(requests.filter(r => r.act === action).map(r => r.body[field]), [expected], action);
  }
});

test('播种工作只向空地提交，已有作物且首页阶段为负值时保留作物', async () => {
  const settings = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({
    '0.AutoPlant': true, '0.LandSetCmb': 1, '0.SeedID': 8,
    '1.AutoPlant': true, '1.LandSetCmb': 1, '1.SeedID': 8,
  })));
  const { requests } = await run({ farmland: [{ a: 40, b: -1 }, empty],
    rules: settings.farmPlotRules, options: settings.farmOptions, inventory: [{ type: 1, cId: 8, amount: 2 }],
    crops: [crop(8), crop(40)] });
  assert.deepEqual(requests.filter(r => r.act === 'planting').map(r => r.body.place), ['1']);
});

test('普通与 VIP 地只用正式编号键开播，忽略无编号及缓存中的开关和种子', async () => {
  const imported = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({
    AutoPlant: true, LandSetCmb: 1, SeedID: 77,
    '0.LandSetCmb': 1, '0.SeedID': 77, '0.cache.AutoPlant': true,
    '1.AutoPlant': '0', '1.LandSetCmb': '4294967297', '1.SeedID': '$8',
    '30.LandSetCmb': 1, '30.cache.AutoPlant': true, '30.SeedID': 77,
    '31.AutoPlant': 2, '31.LandSetCmb': '01', '31.SeedID': '014', '31.cache.SeedID': 77,
  })));
  const { requests } = await run({ farmland: [empty, empty], newland: [vipEmpty, vipEmpty],
    options: imported.farmOptions, rules: imported.farmPlotRules,
    inventory: [8, 14, 77].map(cId => ({ type: 1, cId, amount: 4 })), crops: [crop(8), crop(14), crop(77)] });
  assert.deepEqual(requests.filter(r => ['planting', '2033002'].includes(r.act))
    .map(({ act, body }) => [act, body.place ?? body.landid, body.cId ?? body.crop_id]),
  [['planting', '1', '8'], ['2033002', '2', '14']]);
});

test('逐块配置接受普通和 VIP 编号，继承完整规则并在两组首块分别起算', () => {
  const rules = {
    1: { enabled: true, primary: picked, primarySeedId: 40, fallback: '最高经验' },
    2: { inheritPrevious: true, enabled: false, fallback: '最赚金币' },
    V1: { inheritPrevious: true, primary: '最赚金币' },
    V3: { inheritPrevious: true, enabled: true, primarySeedId: 99 },
  };
  const options = { ...FARM_DEFAULTS, autoPlantSeed: true, farmPlotRules: rules };
  const resolved = resolveFarmPlantingPlots([[1, false], [2, false], [1, true], [3, true]].map(([slot, vip]) => ({ slot, vip })), options);
  assert.deepEqual(resolved.map(({ plan }) => [plan.enabled, plan.primary, plan.primarySeedId, plan.fallback]), [
    [true, picked, 40, '最高经验'], [true, picked, 40, '最高经验'],
    [false, '最赚金币', undefined, '订单缺少果实种子'], [false, '最赚金币', undefined, '订单缺少果实种子'],
  ]);
  assert.equal(nativeOptionRangeError('farm', { farmPlotRules: rules }, FARM_DEFAULTS), undefined);
  assert.equal(mergeOptions(FARM_DEFAULTS, { farmPlotRules: rules }).farmPlotRules, rules);
  for (const invalid of [[], { v1: {} }, { V9: {} }, { '01': {} }, { 1: { primarySeedId: '40' } }, { 2: { inheritanceSaved: false } }]) {
    assert.match(nativeOptionRangeError('farm', { farmPlotRules: invalid }, FARM_DEFAULTS), /菜地/);
    assert.deepEqual(mergeOptions(FARM_DEFAULTS, { farmPlotRules: invalid }).farmPlotRules, {});
  }
});

test('普通和 VIP 地的继承策略按地块保存，首页缺上一块时仍能用保存的主备种子', async () => {
  const options = { ...FARM_DEFAULTS, autoBuySeeds: false, landSameToPre: true, farmPlotRules: {
    1: { enabled: true, primary: picked, primarySeedId: 8, fallback: '最高经验', fallbackSeedId: 10 },
    2: { enabled: false, primary: picked, primarySeedId: 6 },
    V1: { inheritPrevious: true, enabled: true, primary: picked, primarySeedId: 6, fallback: '最赚金币', fallbackSeedId: 12 },
    V3: { inheritPrevious: true, enabled: false, primary: picked, primarySeedId: 8 },
  } };
  const plots = [{slot: 1, vip: false}, {slot: 2, vip: false}, {slot: 1, vip: true}, {slot: 3, vip: true}];
  const saved = saveFarmPlotInheritance(plots, options);
  const { inheritPrevious: _, ...vipPlan } = options.farmPlotRules.V1;
  assert.deepEqual(saved, {
    1: options.farmPlotRules[1],
    2: { ...options.farmPlotRules[1], inheritPrevious: undefined, inheritanceSaved: true },
    V1: { ...vipPlan, inheritPrevious: false },
    V3: { ...vipPlan, inheritPrevious: true, inheritanceSaved: true },
  });
  assert.deepEqual(mergeOptions(FARM_DEFAULTS, { farmPlotRules: saved }).farmPlotRules, saved);
  assert.deepEqual(saveFarmPlotInheritance(plots, { ...options, farmPlotRules: saved }), saved);
  assert.equal(saveFarmPlotInheritance([], { ...options, farmPlotRules: saved }), saved);

  const partialHome = [plots[1], plots[3]];
  assert.deepEqual(resolveFarmPlantingPlots(partialHome, { ...options, farmPlotRules: saved }).map(({ plan }) => plan), [
    options.farmPlotRules[1], vipPlan,
  ]);

  const { requests } = await run({
    farmland: [null, empty], newland: [null, null, vipEmpty],
    timeLands: [null, { landid: 32, bitmap: 0, a: 0, b: 0 }],
    options: { ...options, timeLandRules: { 32: { enabled: true, primary: picked, primarySeedId: 14,
      inheritPrevious: true, inheritanceSaved: true } } },
    rules: saved,
    inventory: [{ type: 1, cId: 8, amount: 1 }, { type: 1, cId: 6, amount: 1 }, { type: 1, cId: 14, amount: 1 }],
    crops: [crop(8), crop(6), crop(14)],
  });
  assert.deepEqual(requests.filter(({ act }) => act === 'planting' || act === '2033002' || act === 'plant')
    .map(({ act, body }) => [act, body.place ?? body.landid, body.cId ?? body.crop_id ?? body.cropid]),
  [['planting', '1', '8'], ['2033002', '3', '6'], ['plant', '32', '14']]);

  const edited = { ...options, farmPlotRules: { ...saved, 2: { ...saved[2], inheritPrevious: false } } };
  const unlinked = saveFarmPlotInheritance(plots, edited);
  assert.deepEqual(unlinked[2], { ...options.farmPlotRules[1], inheritPrevious: false });
});

test('时光图鉴避开有效 VIP 地上的在种作物，最后一季成熟或会员到期后解除占用', async () => {
  for (const [stage, harvested, expires, expected] of [
    [3, 1, now + 1, 9], [6, 0, now + 1, 9], [6, 1, now + 1, 8], [3, 0, now, 8],
  ]) {
    const { requests } = await run({
      rules: {}, newland: [{ cropId: 8, cropStatus: stage, harvestTimes: harvested }], user: { last_t: expires },
      timeLands: [{ landid: 1, bitmap: 0, a: 0, b: 0 }],
      options: { noHarvest: true, timeLandRules: { 1: { enabled: true, primary: '点亮图鉴' } } },
      inventory: [8, 9].map(cId => ({ type: 1, cId, amount: 1 })), crops: [crop(8, { harvestNum: 2 }), crop(9)],
      responses: { getAllInfo: [{ code: 1, repertory: [] }] },
    });
    assert.deepEqual(requests.filter(({ act }) => act === 'plant').map(({ body }) => body.cropid), [String(expected)]);
  }
});

test('时光订单合计两块 VIP 地的预计产量再取整，缺一个果实也要补种', async () => {
  for (const [wanted, expected] of [[8, 9], [9, 8]]) {
    const { requests } = await run({
      rules: {}, newland: [0, 1].map(harvestTimes => ({ cropId: 8, cropStatus: 3, harvestTimes })),
      timeLands: [{ landid: 1, bitmap: 0, a: 0, b: 0 }],
      options: { autoCommit1: true, timeLandRules: { 1: { enabled: true, primary: '订单缺少果实种子' } } },
      inventory: [8, 9].map(cId => ({ type: 1, cId, amount: 1 })),
      crops: [crop(8, { output: 3, harvestNum: 2 }), crop(9)],
      catalogOptions: { orderFruits: () => [8, 9], cropShopTags: () => ({ order: false, work: false }) },
      responses: {
        cgi_farm_order_index: [{ ecode: 0, info: [{ level: 1, reward: [{ type: 39, num: 2400 }],
          condition: [{ type: 5, itemid: 8, num: wanted }] }] }],
        cgi_farm_getusercrop: [{ ecode: 0, crop: [] }, { ecode: 0, crop: [{ cId: 8, amount: 1 }] }],
      },
    });
    assert.deepEqual(requests.filter(({ act }) => act === 'plant').map(({ body }) => body.cropid), [String(expected)]);
  }
});

test('翻地后刷经验可以派发全部关闭自动播种的普通地或 VIP 地', async () => {
  for (const vip of [false, true]) {
    const training = [];
    const { requests } = await run({
      farmland: vip ? [] : [empty],
      newland: vip ? [vipEmpty] : [],
      options: { autoFreshExpOnly: true, autoPlantSeed: false, autoFreshExp: false },
      rules: { [vip ? 'V1' : '1']: { enabled: false } },
      inventory: [],
      crops: [],
      onTrainingPlotReady: (plot) => { training.push([plot.vip, plot.slot]); return true; },
    });
    assert.deepEqual(training, [[vip, 1]]);
    assert.equal(requests.some(({ act }) => act === 'planting' || act === '2033002'), false);
  }
});

test('普通和 VIP 地共用预选，跨空槽继承，种子耗尽后下一轮才能改用备选', async () => {
  const scenario = {
    farmland: [empty, empty], newland: [vipEmpty, null, vipEmpty, vipEmpty],
    options: { autoBuySeeds: false },
    rules: {
      1: { enabled: true, primary: picked, primarySeedId: 92 },
      V1: { enabled: true, primary: picked, primarySeedId: 40, fallback: '最赚金币' },
      V3: { inheritPrevious: true },
    },
    inventory: [{ type: 1, cId: 92, amount: 1 }, { type: 1, cId: 40, amount: 1 }, { type: 1, cId: 8, amount: 1 }],
    crops: [crop(8), crop(40, { seedLocked: true }), crop(92)],
  };
  const plantWrites = (requests) => requests.filter(({ act }) => act === 'planting' || act === '2033002');
  const first = await run(scenario);
  assert.equal(first.result, false);
  assert.equal(first.plantingStops.length, 1);
  assert.match(first.plantingStops[0], /V3.*种子40.*无法购买/);
  const next = await run({ ...scenario, farmland: [{ a: 92, b: 1 }, empty],
    newland: [{ cropId: 40, cropStatus: 1 }, null, vipEmpty, vipEmpty], inventory: [{ type: 1, cId: 8, amount: 1 }],
  });
  assert.equal(next.result, true);
  const writes = [...plantWrites(first.requests), ...plantWrites(next.requests)];
  assert.deepEqual(writes.map(({ act, body }) => [act, body.place ?? body.landid, body.cId ?? body.crop_id]),
    [['planting', '0', '92'], ['2033002', '1', '40'], ['2033002', '3', '8']]);
  assert.ok(writes.slice(1).every(({ body }) => body.uIdx === '0' && body.uinY === qq && !('place' in body)));
});

test('逐块购种一次一粒，VIP 播种授权失效时不向后续地块发包', async () => {
  const { requests, expires, result } = await run({ newland: [vipEmpty, vipEmpty],
    rules: { V1: { enabled: true, primary: picked, primarySeedId: 40 }, V2: { inheritPrevious: true } },
    inventory: [], crops: [crop(40)], responses: { '2033002': [{ ecode: -10004 }] },
  });
  assert.equal(result, false);
  assert.equal(expires.length, 1);
  assert.deepEqual(requests.filter(({ act }) => ['buySeed', '2033002'].includes(act)).map(({ act, body }) => [act, body.landid, body.number]),
    [['buySeed', undefined, '1'], ['2033002', '1', undefined]]);
});

test('背包策略按每小时收益选种，锁定种子和超过土地等级的种子排除', async () => {
  const { requests } = await run({ farmland: [empty], rules: { 1: { enabled: true } },
    inventory: [8, 9, 40, 92].map((cId) => ({ cId, type: 1, amount: 2, isLock: cId === 92 ? 2 : 0 })),
    crops: [crop(8, { sellPrice: 70, totalGrowSeconds: 30_000 }), crop(9, { seedLand: 1, sellPrice: 500 }),
      crop(40, { sellPrice: 10, totalGrowSeconds: 600 }), crop(92, { sellPrice: 1000 })],
  });
  assert.equal(requests.find(({ act }) => act === 'planting').body.cId, '40');
});

test('背包高售价种子缺生长时长时，普通地和 VIP 地均选有小时收益的种子', async () => {
  const { requests } = await run({ farmland: [empty], newland: [vipEmpty],
    rules: { 1: { enabled: true, primary: '背包内最赚钱种子' }, V1: { enabled: true, primary: '背包内最赚钱种子' } },
    inventory: [8, 9, 40].map(cId => ({ cId, type: 1, amount: 2 })),
    crops: [crop(8, { sellPrice: 10000, totalGrowSeconds: undefined }), crop(9, { sellPrice: 9999, totalGrowSeconds: 0 }), crop(40)],
  });
  const planted = requests.filter(({ act }) => act === 'planting' || act === '2033002');
  assert.deepEqual(planted.map(({ act, body }) => [act, body.cId ?? body.crop_id]), [['planting', '40'], ['2033002', '40']]);
});

test('普通地和 VIP 地的背包策略在收益相同时均保留先出现的种子', async () => {
  for (const ids of [[92, 40], [40, 92]]) {
    const { requests } = await run({ farmland: [empty], newland: [vipEmpty],
      rules: { 1: { enabled: true, primary: '背包内最赚钱种子' }, V1: { enabled: true, primary: '背包内最赚钱种子' } },
      inventory: ids.map((cId) => ({ cId, type: 1, amount: 2 })),
      crops: [crop(40), crop(92)],
    });
    const planted = requests.filter(({ act }) => act === 'planting' || act === '2033002');
    assert.deepEqual(planted.map(({ act, body }) => [act, body.cId ?? body.crop_id]),
      [['planting', String(ids[0])], ['2033002', String(ids[0])]]);
  }
});

test('收益和经验策略检查已持有种子的会员资格，背包策略沿用自己的筛选', async () => {
  for (const [strategy, yellow, expires, expected] of [
    ['最赚金币', 0, now, '40'], ['最赚金币', 1, now, '8'], ['最赚金币', 0, now + 1, '9'],
    ['最赚点券', 0, now, '40'], ['最高经验', 0, now, '40'], ['背包内最赚钱种子', 0, now, '9'],
  ]) {
    const restricted = strategy === '最赚点券' ? { seedCouponPrice: 1 } : {};
    const { requests } = await run({ farmland: [empty], user: { yellowstatus: yellow, last_t: expires },
      rules: { 1: { enabled: true, primary: strategy } }, options: { autoBuySeeds: false },
      inventory: [8, 9, 40].map(cId => ({ cId, type: 1, amount: 1 })),
      crops: [crop(8, { ...restricted, yellowVipSeed: true, sellPrice: 200, harvestExp: 20 }),
        crop(9, { ...restricted, farmVipSeed: true, sellPrice: 300, harvestExp: 30 }),
        crop(40, { ...restricted, harvestExp: 1 })],
    });
    assert.equal(requests.find(({ act }) => act === 'planting')?.body.cId, expected, strategy);
  }
});

test('普通和 VIP 空地在有效期内按地块买会员种子，等级为零也可购种', async () => {
  for (const strategy of ['最赚金币', '最赚点券', '最高经验']) {
    const coupon = strategy === '最赚点券';
    const currency = coupon ? { seedCouponPrice: 1 } : {};
    const rule = { enabled: true, primary: strategy };
    const { requests } = await run({ farmland: [empty], newland: [vipEmpty], user: { vip: 0, last_t: now + 1 },
      options: { autoBuySeeds: true }, rules: { 1: rule, V1: rule }, inventory: [{ type: 1, cId: 40, amount: 2 }],
      crops: [crop(40, { ...currency, harvestExp: 5 }), crop(9, { ...currency, sellPrice: 100, harvestExp: 100, farmVipSeed: true })],
      responses: { cgi_farm_buy_tools: [{ code: 1 }, { code: 1 }] },
    });
    const writes = requests.filter(({ act, path }) => ['buySeed', 'planting', '2033002'].includes(act) || path.endsWith('/cgi_farm_buy_tools'));
    const purchase = [coupon ? '点券' : 'buySeed', '9', '1'];
    assert.deepEqual(writes.map(({ act, body }) => [act ?? '点券', body.tId ?? body.cId ?? body.crop_id, body.number]),
      [purchase, ['planting', '9', undefined], purchase, ['2033002', '9', undefined]], strategy);
  }
});

test('最高经验同分时按目录顺序替换，购种等级门槛只约束未持有种子', async () => {
  for (const [shopLast, shopLevel, expected] of [[true, 25, 8], [false, 25, 40], [true, 26, 40]]) {
    const { requests } = await run({ farmland: [empty], rules: { 1: { enabled: true, primary: '最高经验' } },
      options: { autoBuySeeds: true }, inventory: [{ cId: 40, type: 1, amount: 1 }],
      crops: [crop(40, { harvestExp: 15, level: 26, shopVisible: false, nativeCatalogIndex: shopLast ? 0 : 1 }),
        crop(8, { harvestExp: 35, totalGrowSeconds: 7200, level: shopLevel, nativeCatalogIndex: shopLast ? 1 : 0 })],
    });
    // Both candidates yield 20 experience/hour after the desktop +5 planting award.
    const writes = requests.filter(({ act }) => act === 'buySeed' || act === 'planting');
    assert.deepEqual(writes.map(({ act, body }) => [act, body.cId]), expected === 8
      ? [['buySeed', '8'], ['planting', '8']] : [['planting', '40']]);
  }
});

test('最赚金币将库存毛收益与购种净收益相比，同分取原版目录靠后的候选', async () => {
  for (const purchasedLast of [false, true]) {
    const { requests } = await run({ farmland: [empty],
      rules: { 1: { enabled: true, primary: '最赚金币' } }, options: { autoBuySeeds: true },
      inventory: [{ cId: 40, type: 1, amount: 1 }],
      crops: [crop(40, { sellPrice: 20, nativeCatalogIndex: purchasedLast ? 0 : 1 }),
        crop(8, { sellPrice: 21, seedPrice: 10, nativeCatalogIndex: purchasedLast ? 1 : 0 })],
    });
    assert.equal(requests.find(({ act }) => act === 'planting')?.body.cId, purchasedLast ? '8' : '40');
    assert.equal(requests.filter(({ act }) => act === 'buySeed').length, purchasedLast ? 1 : 0);
  }
});

test('图鉴选种先选已持有的未点亮作物，同轮其他地块优先使用不同作物', async () => {
  const { requests } = await run({ farmland: [empty, empty, { a: 7, b: 2 }],
    rules: { 1: { enabled: true, primary: '点亮图鉴' }, 2: { inheritPrevious: true } },
    inventory: [7, 8, 9].map((cId) => ({ cId, type: 1, amount: 3 })),
    crops: [crop(6), crop(7), crop(8), crop(9)],
    responses: { getAllInfo: [{ code: 1, repertory: [{ cId: 6, harvestNumber: 0 }] }] },
  });
  assert.deepEqual(requests.filter(({ act }) => act === 'planting').map(({ body }) => body.cId), ['8', '9']);
  assert.equal(requests.filter(({ act }) => act === 'getAllInfo').length, 1);
});

test('节气首选耗尽保留同轮空地，下轮用本周种子', async () => {
  const scenario = { newland: [vipEmpty, vipEmpty],
    rules: { V1: { enabled: true, primary: '节气种子' }, V2: { inheritPrevious: true } },
    options: { hbFirstSeed: true, hbFirstSeedIdx: 2 },
    inventory: [201, 203].map((cId) => ({ cId, type: 1, amount: 1 })),
    crops: [201, 202, 203].map((id) => crop(id, { shopVisible: false })),
  };
  const replies = () => ({ 9: [{ ecode: 0, seedList: [{ id: 201, count: 10 }, { id: 203, count: 3 }, { id: 202, count: 1 }] }] });
  const first = await run({ ...scenario, responses: replies() });
  const next = await run({ ...scenario, newland: [{ cropId: 203, cropStatus: 1 }, vipEmpty],
    inventory: [{ type: 1, cId: 201, amount: 1 }], responses: replies(),
  });
  assert.equal(first.requests.filter(({ act }) => act === '2033002').length, 1);
  assert.equal(first.result, true);
  const requests = [...first.requests, ...next.requests];
  assert.deepEqual(requests.filter(({ act }) => act === '2033002').map(({ body }) => body.crop_id), ['203', '201']);
  assert.equal(requests.some(({ act }) => act === 'buySeed'), false);
});

test('首页无本周品种时普通和 VIP 地按背包顺序挑选节气种子', async () => {
  const result = await run({
    farmland: [empty], newland: [vipEmpty],
    options: { hbFirstSeed: false },
    inventory: [203, 201].map((cId) => ({ type: 1, cId, amount: 2 })),
    crops: [201, 203].map((id) => crop(id, { shopVisible: false })),
    rules: { 1: { enabled: true, primary: '节气种子' }, V1: { enabled: true, primary: '节气种子' } },
    responses: { 9: [{ ecode: 0, seedList: [{ id: 201, count: 0 }, { id: 203, count: 0 }] }] },
  });
  assert.deepEqual(result.requests.filter(({ act }) => act === 'planting' || act === '2033002')
    .map(({ body }) => body.cId ?? body.crop_id), ['203', '203']);
});

test('节气首页失败后普通和 VIP 地保留名单，清除周品种并按背包选种', async () => {
  const reuseEngine = new FarmEngine();
  const config = { reuseEngine, farmland: [empty], newland: [vipEmpty],
    options: { hbFirstSeed: false },
    inventory: [203, 201].map((cId) => ({ type: 1, cId, amount: 2 })),
    crops: [201, 203].map((id) => crop(id, { shopVisible: false })),
    rules: { 1: { enabled: true, primary: '节气种子' }, V1: { enabled: true, primary: '节气种子' } },
  };
  const runWith = (reply, settings = {}) => run({ ...config, ...settings, responses: { 9: [reply] } });
  const writes = (result) => result.requests.filter(({ act }) => act === 'planting' || act === '2033002')
    .map(({ body }) => body.cId ?? body.crop_id);
  const initial = await runWith({ ecode: 0, seedList: [{ id: 201, count: 5 }, { id: 203, count: 1 }] });
  assert.deepEqual(writes(initial), ['201', '201']);
  const failed = await runWith({ ecode: -7 });
  assert.deepEqual(writes(failed), ['203', '203']);
  assert.equal(failed.requests.filter(({ act }) => act === '9').length, 1);

  const anotherActor = await runWith({ ecode: -7 }, { actor: '80000000000000009' });
  assert.deepEqual(writes(anotherActor), []);
  const replaced = await runWith({ ecode: 0, seedList: [{ id: 201, count: 0 }] });
  assert.deepEqual(writes(replaced), ['201', '201']);
  const updatedFallback = await runWith({ ecode: -7 });
  assert.deepEqual(writes(updatedFallback), ['201', '201']);

  await runWith({ ecode: 0, seedList: [] });
  assert.deepEqual(writes(await runWith({ ecode: -7 })), []);
  await runWith({ ecode: 0, seedList: [{ id: 201, count: 1 }] });
  reuseEngine.resetPlantingWork();
  assert.deepEqual(writes(await runWith({ ecode: -7 })), []);
});

test('收益和经验排行排除本账号节气名单，节气策略仍可播同一品种', async () => {
  const reuseEngine = new FarmEngine();
  for (const strategy of ['背包内最赚钱种子', '最赚金币', '最高经验', '最赚点券']) {
    const premium = strategy === '最赚点券' ? { seedCouponPrice: 1 } : {};
    const config = { reuseEngine, farmland: [empty], newland: [vipEmpty],
      inventory: [201, 40].map(cId => ({ cId, type: 1, amount: 2 })),
      crops: [crop(201, { ...premium, sellPrice: 999, harvestExp: 999 }), crop(40, { ...premium, harvestExp: 1 })] };
    const rule = { enabled: true, primary: strategy };
    const mixed = await run({ ...config, rules: { 1: rule, V1: { enabled: true, primary: '节气种子' } },
      responses: { 9: [{ ecode: 0, seedList: [{ id: 201, count: 1 }] }] } });
    const ids = result => result.requests.filter(({ act }) => act === 'planting' || act === '2033002')
      .map(({ body }) => body.cId ?? body.crop_id);
    assert.deepEqual(ids(mixed), ['40', '201'], strategy);
    const cached = await run({ ...config, rules: { 1: rule, V1: rule } });
    assert.deepEqual(ids(cached), ['40', '40'], strategy);
    assert.equal(cached.requests.some(({ act }) => act === '9'), false);
  }
});

test('旧节气首页跨授权返回时不能填充已清空的名单', async () => {
  const reuseEngine = new FarmEngine();
  let finish;
  const pending = reuseEngine.readDesktopSeasonHome({ callNC: () => new Promise((resolve) => { finish = resolve; }) }, ownerId, () => true);
  reuseEngine.resetPlantingWork();
  finish({ ok: true, data: { ecode: 0, seedList: [{ id: 203, count: 9 }] } });
  await pending;
  const result = await run({
    reuseEngine, farmland: [empty], rules: { 1: { enabled: true, primary: '节气种子' } },
    inventory: [{ type: 1, cId: 203, amount: 1 }], crops: [crop(203, { shopVisible: false })],
    responses: { 9: [{ ecode: -7 }] },
  });
  assert.equal(result.requests.some(({ act }) => act === 'planting'), false);
});

test('普通地切换订单备选后继续原游标，VIP 地使用重新计入的缺口', async () => {
  const { requests, result } = await run({
    farmland: [empty, empty], newland: [null, vipEmpty],
    options: { autoCommit1: true },
    rules: {
      1: { enabled: true, primary: '订单缺少果实种子' },
      2: { enabled: true, primary: picked, primarySeedId: 999, fallback: '订单缺少果实种子' },
      V2: { enabled: true, primary: '订单缺少果实种子' },
    },
    inventory: [8, 9].map((cId) => ({ type: 1, cId, amount: 2 })), crops: [crop(8), crop(9)],
    catalogOptions: { orderFruits: () => [8, 9], cropShopTags: () => ({ order: true, work: false }) },
    responses: {
      cgi_farm_order_index: [{ ecode: 0, info: [{ level: 1, reward: [{ type: 39 }],
        condition: [8, 9].map((itemid) => ({ type: 5, itemid, num: 5 })) }] }],
      cgi_farm_getusercrop: [{ ecode: 0, crop: [] }, { ecode: 0, crop: [] }],
    },
  });
  assert.equal(result, true);
  const [first, second, vip] = requests.filter(({ act }) => ['planting', '2033002'].includes(act));
  assert.deepEqual([first.body.place, second.body.place, vip.body.landid], ['0', '1', '2']);
  assert.deepEqual([first.body.cId, second.body.cId].sort(), ['8', '9']);
  assert.equal(vip.body.crop_id, first.body.cId);
  const beforeWrites = requests.slice(0, requests.indexOf(first));
  assert.equal(beforeWrites.filter(({ path }) => path.endsWith('/cgi_farm_order_index')).length, 1);
  assert.equal(beforeWrites.filter(({ path }) => path.endsWith('/cgi_farm_getusercrop')).length, 2);
});

test('普通地首次缺种派发恢复后继续 VIP 的预选，下一次缺种终止同轮', async () => {
  const { requests, result, plantingStops } = await run({
    farmland: [empty], newland: [vipEmpty, vipEmpty, vipEmpty],
    options: { autoBuySeeds: false },
    rules: {
      1: { enabled: true, primary: '最赚金币' },
      V1: { enabled: true, primary: picked, primarySeedId: 8 },
      V2: { inheritPrevious: true },
      V3: { enabled: true, primary: picked, primarySeedId: 9 },
    },
    inventory: [8, 9].map((cId) => ({ type: 1, cId, amount: 1 })),
    crops: [crop(8, { seedCouponPrice: 1 }), crop(9, { seedCouponPrice: 1 })],
    onSeedShortage: (reason) => reason.startsWith('1 号地'),
  });
  assert.equal(result, false);
  assert.deepEqual(plantingStops, ['1 号地播种失败，种子信息无效', 'V2 号地播种失败，种子【种子8】无法购买']);
  assert.deepEqual(requests.filter(({ act }) => ['planting', '2033002'].includes(act)).map(({ body }) => body.landid), ['1']);
});

test('普通地点名备选只在没有主种子时读取第二个指定编号', async () => {
  const scenarios = [{ primarySeedId: 6, planted: [] }, { primarySeedId: 999, planted: ['8'] }];
  for (const { primarySeedId, planted } of scenarios) {
    const result = await run({
      farmland: [empty], options: { autoBuySeeds: false },
      crops: [crop(6, { shopVisible: false }), crop(8)],
      inventory: [{ type: 1, cId: 8, amount: 1 }],
      rules: { 1: { enabled: true, primary: picked, primarySeedId, fallback: picked, fallbackSeedId: 8 } },
      responses: { 9: [{ ecode: 0, seedList: [] }] },
    });
    assert.deepEqual(result.requests.filter(({ act }) => act === 'planting').map(({ body }) => body.cId), planted);
    if (primarySeedId === 6) assert.match(result.plantingStops[0], /种子【种子6】无法购买/);
  }
});

const quick = '急速点亮(收获一季挖掉)';
const quickWrite = (requests) => requests.filter(({ act }) => ['scarify', '2033005'].includes(act));

test('急速翻地以商店资格判断缺种时的替代作物，关闭自动购种仍只提交翻地', async () => {
  for (const [level, expectedWrites] of [[25, 1], [26, 0]]) {
    const result = await run({
      clockOnly: true, farmland: [{ a: 40, b: 3, j: 1, bitmap2: 0 }], rules: { 1: { primary: quick } },
      inventory: [], crops: [crop(8, { level }), crop(40)], options: { autoBuySeeds: false },
      responses: { getAllInfo: [{ code: 1, repertory: [{ cId: 40, harvestNumber: 1 }] }] },
    });
    assert.equal(quickWrite(result.requests).length, expectedWrites);
    assert.equal(result.requests.some(({ act }) => act === 'buySeed'), false);
  }
});

test('急速图鉴在首季收获后只清第一块合格地，普通地表单带实际生长阶段', async () => {
  const scenario = {
    clockOnly: true,
    farmland: [{ a: 40, b: 3, j: 1, bitmap2: 0 }, { a: 41, b: 3, j: 0, bitmap2: 0 }],
    newland: [{ cropId: 42, cropStatus: 2, harvestTimes: 1, bitmap: 0 }],
    rules: { 1: { primary: quick }, 2: { primary: quick }, V1: { primary: quick } },
    inventory: [{ type: 1, cId: 8, amount: 1 }], crops: [crop(8), crop(40), crop(41), crop(42)],
    options: { autoBuySeeds: false },
  };
  const withHistory = () => ({ getAllInfo: [{ code: 1, repertory: [{ cId: 40, harvestNumber: 20 }] }] });
  const { requests, refreshes } = await run({ ...scenario, responses: withHistory() });
  const [write] = quickWrite(requests);
  assert.equal(quickWrite(requests).length, 1);
  assert.equal(write.act, 'scarify');
  assert.equal(write.body.place, '0');
  assert.equal(write.body.cropStatus, '3');
  assert.equal(refreshes, 1);
  assert.equal(requests.some(({ act }) => act === 'planting' || act === '2033002'), false);

  const vip = await run({ ...scenario, farmland: [], responses: withHistory() });
  assert.deepEqual(quickWrite(vip.requests).map(({ act, body }) => [act, body.id, body.uIdx, body.uinY, body.place]),
    [['2033005', '1', '0', qq, undefined]]);
  assert.equal(vip.refreshes, 1);
});

test('急速图鉴等常规播种，跳过忙地、未收首季和已在时光农地生长的替代种子', async () => {
  const growing = { cropId: 40, cropStatus: 3, harvestTimes: 1, bitmap: 0 };
  const scenario = { clockOnly: true, newland: [growing], rules: { V1: { enabled: true, primary: quick } },
    crops: [crop(8, { shopVisible: false }), crop(40)], inventory: [{ type: 1, cId: 8, amount: 1 }],
    options: { autoBuySeeds: false },
  };
  const withHistory = () => ({ getAllInfo: [{ code: 1, repertory: [{ cId: 40, harvestNumber: 15 }] }] });
  for (const state of [
    { newland: [{ ...growing, harvestTimes: 0 }] },
    { busySlots: [1] },
    { timeLands: [{ a: 8, b: 3, j: 0 }] },
    { timeLands: [{ a: 8, b: -1, j: 0 }] },
    { farmland: [{ a: 8, b: 8, j: 0 }] },
    { farmland: [empty], options: { ...scenario.options, autoPlantSeed: true } },
    { responses: { getAllInfo: [{ code: 1, repertory: [] }] } },
    { responses: { getAllInfo: [{ code: 1, repertory: [{ cId: 99, harvestNumber: 15 }] }] } },
  ]) {
    const result = await run({ ...scenario, responses: withHistory(), ...state });
    assert.equal(quickWrite(result.requests).length, 0);
    assert.equal(result.refreshes, 0);
  }
});

test('急速图鉴翻地回包未知时仍回读一块，授权过期立即停本轮', async () => {
  const scenario = { clockOnly: true, newland: [{ cropId: 40, cropStatus: 3, harvestTimes: 1 }, { cropId: 40, cropStatus: 3, harvestTimes: 1 }],
    rules: { V1: { primary: quick }, V2: { primary: quick } }, inventory: [{ type: 1, cId: 8, amount: 2 }],
    crops: [crop(8), crop(40)],
  };
  const withReply = (reply) => ({ getAllInfo: [{ code: 1, repertory: [{ cId: 40, harvestNumber: 10 }] }], '2033005': [reply] });
  const unknown = await run({ ...scenario, responses: withReply({ ecode: -10000 }) });
  assert.equal(quickWrite(unknown.requests).length, 1);
  assert.equal(unknown.refreshes, 1);
  const expired = await run({ ...scenario, responses: withReply({ ecode: -10004 }) });
  assert.equal(quickWrite(expired.requests).length, 1);
  assert.equal(expired.result, false);
  assert.equal(expired.expires.length, 1);
  assert.equal(expired.refreshes, 0);
});

test('农场时钟优先在成熟秒唤醒常规农活，尚无成熟任务时不重复读取背包', async () => {
  for (const stage of [5, 8, -1]) {
    await run({
      clockOnly: true, farmland: [{ a: 40, b: stage, q: now - 60 }], rules: {}, inventory: [],
      crops: [crop(40, { matureSeconds: 70 })],
      async checkClock(worker, { requests, wakes, advance }) {
        await worker.checkDesktopFarmLandClock();
        advance(9);
        await worker.checkDesktopFarmLandClock();
        assert.deepEqual(wakes, []);
        advance(1);
        await worker.checkDesktopFarmLandClock();
        await worker.checkDesktopFarmLandClock();
        assert.deepEqual(wakes, [['farm']]);
        assert.deepEqual(requests, []);
      },
    });
  }
});

test('农场首页超过十个整分钟后唤醒刷新，即使暂无地块需要处理', async () => {
  await run({
    clockOnly: true, farmland: [], inventory: [], crops: [],
    async checkClock(worker, { requests, wakes, advance }) {
      await worker.checkDesktopFarmLandClock();
      advance(659);
      await worker.checkDesktopFarmLandClock();
      assert.deepEqual(wakes, []);
      advance(1);
      await worker.checkDesktopFarmLandClock();
      assert.deepEqual(wakes, [['farm']]);
      assert.deepEqual(requests, []);
    },
  });
});

test('急速图鉴独立于常规主页读取，并在新快照出现时撤回尚未提交的翻地', async () => {
  let releaseHistory;
  let historyStarted;
  const waiting = new Promise(resolve => { historyStarted = resolve; });
  const held = new Promise(resolve => { releaseHistory = resolve; });
  const { requests } = await run({
    clockOnly: true, farmland: [{ a: 40, b: 3, j: 1 }], rules: { 1: { primary: quick } },
    inventory: [{ type: 1, cId: 8, amount: 1 }], crops: [crop(8), crop(40)],
    responses: { getAllInfo: [async () => {
      historyStarted();
      await held;
      return { code: 1, repertory: [{ cId: 40, harvestNumber: 20 }] };
    }] },
    async checkClock(worker, { home, wakes }) {
      worker.farmLoopActive = true;
      const pending = worker.checkDesktopFarmLandClock();
      await waiting;
      worker.rememberOwnFarmHome({ ...home, farmlandStatus: [{ a: 40, b: 6, j: 1 }] });
      releaseHistory();
      await pending;
      assert.deepEqual(wakes, []);
    },
  });
  assert.deepEqual(requests.map(({ act }) => act), ['getUserSeed', 'getAllInfo']);
});

test('节气种子等待保留到下一轮，已有库存后恢复时钟唤醒', async () => {
  const inventory = [];
  const seasonal = { ecode: 0, seedList: [{ id: 5023, count: 9 }] };
  await run({
    clockOnly: true, farmland: [empty], rules: { 1: { enabled: true, primary: '节气种子' } },
    inventory, crops: [crop(5023, { shopVisible: false })], responses: { 9: [seasonal, seasonal] },
    async checkClock(worker, { requests, wakes }) {
      await worker.runDomainCycle('farm');
      assert.equal(worker.farmEngine.waitingForPlantingSeason, true);
      await worker.checkDesktopFarmLandClock();
      assert.deepEqual(wakes, []);
      assert.equal(requests.some(({ act }) => act === 'planting'), false);
      inventory.push({ cId: 5023, amount: 1, type: 1 });
      await worker.runDomainCycle('farm');
      assert.equal(worker.farmEngine.waitingForPlantingSeason, false);
      assert.deepEqual(requests.filter(({ act }) => act === 'planting').map(({ body }) => body.cId), ['5023']);
      await worker.checkDesktopFarmLandClock();
      assert.deepEqual(wakes, [['farm']]);
    },
  });
});

test('指定种子的普通或 VIP 地读到节气库存即可解除原有等待', async () => {
  const scenarios = [
    { farmland: [empty], rules: { 1: { enabled: true, primary: picked, primarySeedId: 5023 } }, act: 'planting' },
    { newland: [vipEmpty], rules: { V1: { enabled: true, primary: picked, primarySeedId: 5023 } }, act: '2033002' },
  ];
  for (const { act, ...scenario } of scenarios) {
    const result = await run({
      ...scenario, waitingForSeason: true, inventory: [{ type: 1, cId: 5023, amount: 1 }],
      crops: [crop(5023, { shopVisible: false })],
      responses: { 9: [{ ecode: 0, seedList: [{ id: 5023, count: 7 }] }] },
    });
    assert.deepEqual(result.requests.filter((request) => request.act === '9' || request.act === act)
      .map((request) => request.act), ['9', act]);
    assert.equal(result.waitingForSeason, false);
    assert.deepEqual(result.plantingStops, []);
  }
});

test('普通地确认缺种且无法采购时停止本轮，不处理之后的 VIP 地', async () => {
  const result = await run({ farmland: [empty], newland: [vipEmpty], options: { autoBuySeeds: false },
    inventory: [{ cId: 8, amount: 2, type: 1 }], crops: [crop(8), crop(40)],
    rules: {
      1: { enabled: true, primary: picked, primarySeedId: 40, fallback: '最赚点券' },
      V1: { enabled: true, primary: picked, primarySeedId: 8 },
    },
  });
  assert.equal(result.result, false);
  assert.match(result.plantingStops[0], /^1 号地.*种子【种子40】无法购买/);
  assert.equal(result.requests.some(({ act }) => ['buySeed', 'planting', '2033002'].includes(act)), false);
});

test('普通地点名种子需要更高等级和 VIP 无有效候选分别报告所选地块', async () => {
  const ordinary = await run({ farmland: [empty], inventory: [{ type: 1, cId: 9, amount: 2 }],
    options: { autoBuySeeds: false }, crops: [crop(9, { seedLand: 1 })],
    rules: { 1: { enabled: true, primary: picked, primarySeedId: 9, fallback: '最高经验' } },
  });
  assert.equal(ordinary.result, false);
  assert.match(ordinary.plantingStops[0], /^1 号地.*无法播种在这块颜色土地上/);

  const vip = await run({ newland: [null, vipEmpty], inventory: [], crops: [crop(8)], options: { autoBuySeeds: false },
    rules: { V2: { enabled: true, primary: picked, primarySeedId: 777, fallback: '最高经验' } },
  });
  assert.equal(vip.result, false);
  assert.match(vip.plantingStops[0], /^V2 号地.*种子信息无效/);
});

test('缺少节气种子保留农场工作，并继续有种子的地块', async () => {
  const scenario = { newland: [vipEmpty, vipEmpty, vipEmpty],
    options: { autoBuySeeds: false }, inventory: [{ cId: 8, amount: 1, type: 1 }],
    crops: [crop(8), crop(40), crop(5023, { shopVisible: false })],
    rules: {
      V1: { enabled: true, primary: '节气种子' },
      V2: { enabled: true, primary: picked, primarySeedId: 40, fallback: '最赚点券' },
      V3: { enabled: true, primary: picked, primarySeedId: 8 },
    },
  };
  for (const first of [scenario.rules.V1, { enabled: true, primary: picked, primarySeedId: 5023, fallback: '最赚点券' }]) {
    const result = await run({ ...scenario, rules: { ...scenario.rules, V1: first },
      responses: { 9: [{ ecode: 0, seedList: [{ id: 5023, count: 9 }] }] } });
    assert.equal(result.result, true);
    assert.deepEqual(result.plantingStops, []);
    assert.deepEqual(result.requests.filter(({ act }) => act === '2033002').map(({ body }) => [body.landid, body.crop_id]), [['3', '8']]);
  }
});

test('订单候选与库存资料不完整时保留工作，不报告缺种停工', async () => {
  const scenario = { farmland: [empty], options: { autoBuySeeds: false }, crops: [crop(40)], inventory: [] };
  const demand = await run({ ...scenario, rules: { 1: { enabled: true, primary: '订单缺少果实种子' } } });
  const stock = await run({ ...scenario, inventory: [{ type: 1, cId: 40 }], rules: { 1: { enabled: true, primary: '最高经验' } } });
  assert.equal(demand.result, true);
  assert.equal(stock.result, true);
  assert.deepEqual([...demand.plantingStops, ...stock.plantingStops], []);
});

test('购种明确拒绝时报告农场停工，超时和繁忙回包保留工作且不复投', async () => {
  const scenario = { newland: [vipEmpty, vipEmpty], inventory: [], crops: [crop(8)],
    rules: { V1: { enabled: true, primary: picked, primarySeedId: 8 }, V2: { inheritPrevious: true } },
  };
  const refusal = await run({ ...scenario, responses: { buySeed: [{ ecode: -45, direction: '金币不足' }] } });
  assert.equal(refusal.result, false);
  assert.match(refusal.plantingStops[0], /^V1 号地.*购买种子【种子8】失败/);
  for (const reply of [{ ecode: -10000 }, { ecode: 2, direction: '系统繁忙，请稍候重试' }]) {
    const transient = await run({ ...scenario, responses: { buySeed: [reply] } });
    assert.equal(transient.result, true);
    assert.deepEqual(transient.plantingStops, []);
    assert.equal(transient.requests.filter(({ act }) => act === 'buySeed').length, 1);
    assert.equal(transient.requests.some(({ act }) => act === '2033002'), false);
  }
});
