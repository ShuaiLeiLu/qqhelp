import assert from 'node:assert/strict';
import { test } from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { farmHelperExpPlot, runFarmHelperExperience } from '../src/workers/modules/farmHelperExperience.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const beforeMidnight = Date.parse('2026-12-06T23:59:59+08:00') / 1000;
const success = { ok: true, data: { ecode: 0 }, raw: '', message: 'ok' };
const unknown = { ok: false, data: null, raw: '', message: '无明确回包' };
const ncBag = [{ cId: 40, type: 1, amount: 8 }, { cId: 101, type: 1, amount: 8 }];
const farmland = (a, b, extras = {}) => ({ a, b, ...extras });
const data = (fields) => ({ ...success, data: { ...success.data, ...fields } });
const logged = () => {};

async function farmCycle(engine, lands, scenario = {}) {
  const calls = [];
  let bagReads = 0;
  const cgi = new Proxy({
    getUserSeed: async () => {
      const bag = scenario.bagSequence?.[bagReads++] ?? scenario.bag ?? ncBag;
      return dataArray(bag);
    },
    callNCOnce: async (name, payload) => {
      calls.push({ name, payload });
      if (name === 'Planting' && payload.cId === 40) return scenario.plantReply ?? data({ code: 1, exp: 3 });
      if (name === 'Scarify') return scenario.scarifyReply ?? success;
      if (name === 'BuySeed') return scenario.buyReply ?? success;
      return success;
    },
    farmScarify: async (place) => {
      calls.push({ name: '普通翻地', payload: { place } });
      return success;
    },
    farmPlanting: async (place, cId) => {
      calls.push({ name: '普通播种', payload: { place, cId } });
      return success;
    },
  }, { get: (target, name) => target[name] ?? (async () => unknown) });
  assert.equal(await engine.runCycle({
    uId: '1001', qq: '1002', cgi,
    gamedata: { crop: (id) => ({ id, sellPrice: id === 101 ? 80 : 6, totalGrowSeconds: 3600, output: 1 }) },
    farm: { ...FARM_DEFAULTS, autoPlantSeed: true, myHelp: false, closeLoginSign: true, ...scenario.options },
    global: { ...GLOBAL_DEFAULTS, safeMode: true }, whiteList: new Set(),
    rawFarmIndex: { farmlandStatus: lands }, rawTimeLands: [], rawFishList: [],
    rawMussel: null, rawHive: null, rawWish: null, rawEssence: null, friends: [],
    nowSec: () => scenario.now ?? beforeMidnight,
    onTrainingPlotReady: scenario.onTrainingPlotReady,
    farmHelperExperience: scenario.farmHelperExperience,
    log: logged, noteAction: logged, onAuthExpired: logged, onStrike: logged,
  }), true);
  return calls;
}

function dataArray(rows) {
  return { ...success, data: structuredClone(rows) };
}

function farmWrites(calls) {
  return calls.map(({ name, payload }) => [name, payload.place, payload.cId, payload.cropStatus]);
}

test('农场助手末地用原版表单种铲，缺种购 99 粒，零经验记上限后收尾', async () => {
  const home = { user: { money: 10000 }, farmlandStatus: [farmland(101, 6), farmland(200, 1), farmland(100, 7, { isVip: 1 })] };
  const owner = '80000000000000101';
  const plot = farmHelperExpPlot(home, 'last_land');
  assert.deepEqual(plot, { place: 1, crop: 200, stage: 1 });
  assert.equal(farmHelperExpPlot(home, 'last_land', 0), undefined);
  const calls = [];
  let cap = 0;
  let scarify = 0;
  let stock = [];
  const result = await runFarmHelperExperience({
    owner, plot, home, seedPrice: 10, seedLocked: () => false, active: () => true, check: () => true,
    onCap: () => { cap++; }, wait: () => assert.fail('零经验后的清理无需延迟'),
    cgi: {
      getUserSeed: async () => { calls.push('背包'); return dataArray(stock); },
      async callShark(realm, endpoint, form) {
        calls.push([realm, endpoint, form]);
        if (form.act === 'buySeed') { stock = [{ ...ncBag[0], amount: 99 }]; return data({ total: -990 }); }
        if (form.act === 'planting') return data({ planttime: 200, exp: 0 });
        if (++scarify === 2) return data({ code: 0 });
        return data({ term24SkillData: {} });
      },
    },
  });
  const land = { mod: 'farmlandstatus', place: 1, ownerId: owner, v_client: 1 };
  const clear = ['nc', 'cgi_farm_plant', { ...land, act: 'scarify' }];
  assert.deepEqual(calls, [clear, '背包', ['ncf', 'cgi_farm_buyseed', { mod: 'repertory', act: 'buySeed', cId: 40, number: 99 }],
    '背包', ['nc', 'cgi_farm_plant', { ...land, act: 'planting', cId: 40 }], clear, clear]);
  assert.equal(cap, 1);
  assert.equal(result.ok, true);
  assert.equal(result.actions, 4);
});

test('农场助手每次最多 75 次，有明确翻地拒绝才按原间隔重试', async () => {
  let planted = 0;
  let clears = 0;
  const waits = [];
  const cgi = {
    getUserSeed: async () => dataArray([{ ...ncBag[0], amount: 100 }]),
    async callShark(_realm, _endpoint, form) {
      if (form.act === 'planting') { planted++; return data({ code: 1, exp: 1 }); }
      clears++;
      return data({ code: clears < 3 ? 0 : 1 });
    },
  };
  const ctx = {
    cgi, owner: '80000000000000101', plot: { place: 0, crop: 0, stage: 0 }, home: {},
    seedLocked: () => false, active: () => true, check: () => true,
    onCap: () => assert.fail('每轮均获经验'), wait: async (ms) => { waits.push(ms); },
  };
  const result = await runFarmHelperExperience(ctx);
  assert.equal(result.actions, 150);
  assert.equal(planted, 75);
  assert.equal(clears, 77);
  assert.deepEqual(waits, [1000, 2000]);
  const unknownActions = [];
  const failed = await runFarmHelperExperience({ ...ctx, cgi: { ...cgi,
    async callShark(_realm, _endpoint, form) {
      unknownActions.push(form.act);
      return form.act === 'planting' ? data({ code: 1, exp: 3 }) : unknown;
    },
  } });
  assert.equal(failed.ok, false);
  assert.deepEqual(unknownActions, ['planting', 'scarify']);
});

test('农场助手翻地模式只接手确认清理的普通地，末地模式在普通收获前保留末地', async () => {
  const selected = [];
  const queue = (place) => { selected.push(place); return true; };
  const after = { mode: 'after_scarify', queue };
  const first = await farmCycle(new FarmEngine(), [farmland(0, 0), farmland(201, 7)], {
    farmHelperExperience: after, scarifyReply: data({ code: 1, farmlandIndex: 1 }),
  });
  assert.deepEqual(selected, [1]);
  assert.deepEqual(farmWrites(first), [['Scarify', 1, undefined, 7], ['普通播种', 0, 101, undefined]]);
  await farmCycle(new FarmEngine(), [farmland(101, 7)], { farmHelperExperience: after, scarifyReply: unknown });
  assert.deepEqual(selected, [1]);
  const last = await farmCycle(new FarmEngine(), [farmland(0, 0), farmland(201, 6)], {
    farmHelperExperience: { mode: 'last_land', queue },
  });
  assert.deepEqual(selected, [1, 1]);
  assert.deepEqual(farmWrites(last), [['普通播种', 0, 101, undefined]]);
});

test('农场播种流程在确认翻地后交给训练，空地未获确认时不派发', async () => {
  const selected = [];
  const onTrainingPlotReady = (plot) => { selected.push(plot.slot); return true; };
  const options = { autoFreshExpOnly: true };
  const first = await farmCycle(new FarmEngine(), [farmland(200, 1), farmland(201, 7), farmland(0, 0)], {
    options, onTrainingPlotReady, scarifyReply: data({ code: 1, farmlandIndex: 1 }),
  });
  assert.deepEqual(selected, [2]);
  assert.deepEqual(farmWrites(first), [
    ['Scarify', 1, undefined, 7],
    ['普通播种', 2, 101, undefined],
  ]);

  const failed = await farmCycle(new FarmEngine(), [farmland(101, 7)], { options, onTrainingPlotReady, scarifyReply: unknown });
  assert.deepEqual(farmWrites(failed), [['Scarify', 0, undefined, 7]]);
  assert.deepEqual(selected, [2]);

  await farmCycle(new FarmEngine(), [farmland(0, 0), farmland(0, 0)], {
    options: { ...options, farmPlotRules: { 1: { enabled: false } } }, onTrainingPlotReady,
  });
  assert.deepEqual(selected, [2, 1]);
});

test('开启每日经验后正常播种流程给物理末地留牧草，只补买一粒', async () => {
  const engine = new FarmEngine();
  const options = { autoFreshExp: true, farmPlotRules: { 2: { enabled: false } } };
  const writes = await farmCycle(engine, [farmland(210, 1), farmland(0, 0)], {
    options, bag: [ncBag[1]], plantReply: data({ code: 1, exp: 0 }),
  });
  assert.deepEqual(farmWrites(writes), [['BuySeed', undefined, 40, undefined], ['Planting', 1, 40, undefined]]);
  assert.equal(writes[0].payload.number, 1);
  assert.equal(engine.plantingExperienceFull('2026-12-06'), true);
  const stable = await farmCycle(engine, [farmland(210, 1), farmland(40, 1)], { options });
  assert.deepEqual(stable, []);
  const locked = await farmCycle(new FarmEngine(), [farmland(210, 1), farmland(0, 0)], {
    options, bag: [{ ...ncBag[0], isLock: 2 }, ncBag[1]],
  });
  assert.deepEqual(locked, []);
});

function ordinaryMenu(plots, options = {}) {
  const qq = '910030';
  const uid = '80000000000000101';
  let now = beforeMidnight;
  const home = { user: { uId: uid, level: 25 }, farmlandStatus: plots };
  const calls = [];
  const responses = new Map();
  const session = {
    qq, uId: uid, loggedIn: true, now: () => now * 1000, farmNow: () => now * 1000, syncServerUnixSec() {},
    authMode: () => 'oauth', gtk: () => '1234',
    markExpired() { this.loggedIn = false; this.authExpired = true; },
    async fetch(address, init) {
      const url = new URL(address);
      const form = Object.fromEntries(new URLSearchParams(init.body));
      const act = url.searchParams.get('act') ?? form.act;
      calls.push({ act, form, path: url.pathname });
      const result = responses.get(act)?.shift() ?? (act === 'run' ? home : { ecode: -5 });
      return Response.json(typeof result === 'function' ? await result() : result);
    },
  };
  const cgi = new CgiClient(session, '');
  const catalog = { crop: (id) => ({ name: id === 40 ? '牧草' : '作物', matureSeconds: 3600 }) };
  const worker = new AccountWorker(1, session, cgi, catalog, { push() {} }, { ...FARM_DEFAULTS, ...options }, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  const start = () => {
    worker.status.state = 'working';
    worker.manualWork = { farm: true, ranch: true };
    worker.workPhase = { farm: { state: 'working', revision: 1 }, ranch: { state: 'working', revision: 1 } };
    worker.isDesktopSeedLocked = () => false;
    worker.configuredFarmHelperVipRule = () => undefined;
    worker.rememberOwnFarmHome(home);
    worker.smallLoop = async () => {};
  };
  const run = (targetId, label = '翻地刷经验') => worker.executePopupAction(label, 'farm', { targetId, menu: 'FarmMenu' });
  return { uid, home, calls, responses, worker, run, start, advance: (seconds) => { now += seconds; } };
}

test('农场每日自动模式按逐块开关和继承倒查，从当前作物阶段开始连续刷两轮', async () => {
  const { uid, calls, responses, worker, start, advance } = ordinaryMenu([farmland(100, 2), farmland(101, 4), farmland(102, 3)], {
    autoFreshExp: true, autoBuySeeds: false, autoPlantSeed: false,
    farmPlotRules: { 1: { enabled: true }, 2: { inheritPrevious: true }, 3: { enabled: false } },
  });
  start();
  let release;
  let entered;
  const flipStarted = new Promise(resolve => { entered = resolve; });
  const flipReply = new Promise(resolve => { release = resolve; });
  responses.set('scarify', [() => { entered(); return flipReply; }, { code: 1, farmlandIndex: 1 }]);
  responses.set('getUserSeed', [[], ncBag]);
  responses.set('buySeed', [{ code: 1 }]);
  responses.set('planting', [{ code: 1, farmlandIndex: 1, exp: 3 }, { code: 1, farmlandIndex: 1, exp: 0 }]);
  assert.equal(worker.queueFarmTraining(), true);
  const pending = worker.farmTrainingRequest;
  await flipStarted;
  assert.equal(worker.queueFarmTraining(), false);
  let ranchRan = false;
  worker.runCurrentRanchBirdTree = async () => true;
  worker.checkRanchGoldBook = async () => true;
  worker.ranchEngine.runCycle = async () => { ranchRan = true; return true; };
  await worker.runDomainCycle('ranch');
  assert.equal(ranchRan, true);
  release([{ code: 1, farmlandIndex: 1 }]);
  await pending;
  assert.deepEqual(calls.map(({ act }) => act), ['run', 'scarify', 'getUserSeed', 'buySeed', 'getUserSeed', 'planting', 'scarify', 'planting', 'run']);
  assert.equal(calls[3].form.number, '75');
  assert.deepEqual(calls.filter(({ act }) => act === 'scarify').map(({ form }) => [form.place, form.cropStatus, form.ownerId]),
    [['1', '4', uid], ['1', '1', uid]]);
  assert.equal(worker.queueFarmTraining(), false);
  advance(1);
  assert.equal(worker.queueFarmTraining(), true);
  await worker.farmTrainingRequest;
  assert.equal(calls[9].act, 'run');
});

test('原版普通地训练期间仍给其他地块施肥，训练收尾等待已提交的施肥回读', { timeout: 5000 }, async () => {
  for (const manual of [false, true]) {
    const { calls, responses, worker, run, start } = ordinaryMenu([
      farmland(100, 1, { q: beforeMidnight - 40 }), farmland(101, 1, { q: beforeMidnight - 50 }),
    ], { autoFreshExp: true, autoPlantSeed: false, fertilizeRule: 'everyStage', firstToolPriority: '1',
      farmPlotRules: { 1: { enabled: true }, 2: { enabled: false } } });
    worker.cgi.setPacing(false);
    worker.gamedata.crop = (id) => ({ id, name: '作物', seedLand: 0, matureSeconds: 3600,
      growthStageSeconds: [300, 600, 900, 1800, 3600, 3600], lastGrowthStage: 5 });
    const flip = Promise.withResolvers();
    const flipStarted = Promise.withResolvers();
    const planted = Promise.withResolvers();
    const fertilizer = Promise.withResolvers();
    const fertilizerStarted = Promise.withResolvers();
    const bag = [...ncBag, { type: 3, tId: 1, amount: 5 }];
    responses.set('getTools', [[{ type: 3, tId: 1, tName: '普通化肥', effect: 600 }]]);
    responses.set('getUserSeed', [bag, bag, bag]);
    responses.set('scarify', [() => { flipStarted.resolve(); return flip.promise; }]);
    responses.set('planting', [() => { planted.resolve(); return { code: 1, farmlandIndex: 0, exp: 0 }; }]);
    responses.set('fertilize', [() => { fertilizerStarted.resolve(); return fertilizer.promise; }]);
    start();
    if (!manual) assert.equal(worker.queueFarmTraining(), true);
    const training = manual ? run(0) : worker.farmTrainingRequest;
    let scan;
    try {
      await flipStarted.promise;
      scan = worker.checkDesktopFarmLandClock();
      await Promise.race([fertilizerStarted.promise, scan.then(() => { throw new Error('训练期间未巡检施肥'); })]);
      assert.deepEqual(calls.filter(({ act }) => act === 'fertilize').map(({ form }) => form.place), ['1']);
      flip.resolve({ code: 1, farmlandIndex: 0 });
      await planted.promise;
      await new Promise(resolve => setImmediate(resolve));
      assert.equal(calls.filter(({ act }) => act === 'run').length, 1);
    } finally {
      flip.resolve({ code: 1, farmlandIndex: 0 });
      fertilizer.resolve({ code: 1 });
      await Promise.all([scan, training]);
    }
    assert.equal(worker.farmTrainingLand, undefined);
    assert.deepEqual(calls.slice(-3).map(({ act }) => act), ['run', 'getUserSeed', 'run']);
  }
});

test('农场每日自动模式没有启用的普通地时按原版取末行 VIP 地', async () => {
  const { home, calls, responses, worker, start } = ordinaryMenu([farmland(101, 4)], { autoFreshExp: true, autoPlantSeed: false });
  home.user.last_t = beforeMidnight + 600;
  home.newland = [{ cropId: 103, cropStatus: 5 }, { cropId: 104, cropStatus: 2 }];
  responses.set('2033005', [{ ecode: 0 }]);
  responses.set('2033002', [{ ecode: 0, exp: 0 }]);
  responses.set('getUserSeed', [ncBag]);
  start();
  assert.equal(worker.queueFarmTraining(), true);
  await worker.farmTrainingRequest;
  assert.deepEqual(calls.map(({ act }) => act), ['run', '2033005', 'getUserSeed', '2033002', 'run']);
  assert.equal(calls[1].form.id, '2');
  assert.equal(calls[3].form.landid, '2');
  assert.equal(calls[3].form.crop_id, '40');
});

test('农场仅翻地刷经验从常规轮次取确认空地，清理牧草后恢复同一地的播种', async () => {
  const { calls, responses, home, worker, start } = ordinaryMenu([farmland(101, 7), farmland(120, 2)], {
    autoFreshExpOnly: true, autoPlantSeed: true, myHelp: false,
  });
  const flip = () => { home.farmlandStatus[0] = farmland(0, 0); return { code: 1, farmlandIndex: 0 }; };
  responses.set('scarify', [flip, { code: 0, direction: '已是空地' }, flip]);
  responses.set('getUserSeed', [ncBag, ncBag]);
  responses.set('planting', [() => { home.farmlandStatus[0] = farmland(40, 1); return { code: 1, farmlandIndex: 0, exp: 0 }; },
    { code: 1, farmlandIndex: 0, exp: 2 }]);
  start();
  await worker.runDomainCycle('farm');
  await worker.farmTrainingRequest;
  await worker.runDomainCycle('farm');
  const writes = calls.filter(({ act }) => act === 'scarify' || act === 'planting');
  assert.deepEqual(writes.map(({ act, form }) => [act, form.place, form.cropStatus ?? form.cId]), [
    ['scarify', '0', '7'], ['scarify', '0', '0'], ['planting', '0', '40'], ['scarify', '0', '1'], ['planting', '0', '101'],
  ]);
});

test('农场助手从账号工作轮接手确认翻地，回读恢复原播种，同日不再训练', async () => {
  const { uid, calls, responses, home, worker, start } = ordinaryMenu([farmland(101, 7), farmland(120, 2)], {
    farmExpMode: 'after_scarify', autoPlantSeed: true, myHelp: false,
  });
  const flip = () => { home.farmlandStatus[0] = farmland(0, 0); return { code: 1, farmlandIndex: 0 }; };
  responses.set('scarify', [flip, flip]);
  responses.set('getUserSeed', [ncBag, ncBag]);
  responses.set('planting', [() => { home.farmlandStatus[0] = farmland(40, 1); return { code: 1, exp: 0 }; },
    { code: 1, farmlandIndex: 0, exp: 2 }]);
  start();
  await worker.runDomainCycle('farm');
  await worker.farmTrainingRequest;
  await worker.runDomainCycle('farm');
  const writes = calls.filter(({ act }) => act === 'scarify' || act === 'planting');
  assert.deepEqual(writes.map(({ act, form }) => [act, form.place, form.cropStatus ?? form.cId]), [
    ['scarify', '0', '7'], ['planting', '0', '40'], ['scarify', '0', undefined], ['planting', '0', '101'],
  ]);
  for (const { form } of writes.slice(1, 3)) {
    assert.equal(form.mod, 'farmlandstatus');
    assert.equal(form.ownerId, uid);
    assert.equal(form.v_client, '1');
  }
  assert.equal(worker.experienceLimits.isFull('farmHelper', '2026-12-06'), true);
  assert.equal(worker.farmEngine.plantingExperienceFull('2026-12-06'), false);
});

test('两块枯地逐块完成种铲和原选种，上一块等待回包时不翻下一块', async () => {
  const { calls, responses, home, worker, start } = ordinaryMenu([farmland(101, 7), farmland(120, 7)], {
    farmExpMode: 'after_scarify', autoPlantSeed: true, myHelp: false,
  });
  const matureGrass = (place, exp) => {
    home.farmlandStatus[place] = farmland(40, 1);
    return { code: 1, exp };
  };
  const clear = (place) => () => {
    home.farmlandStatus[place] = farmland(0, 0);
    return { code: 1, farmlandIndex: place };
  };
  const restore = (place) => () => {
    home.farmlandStatus[place] = farmland(101, 1);
    return { code: 1, farmlandIndex: place, exp: 1 };
  };
  let entered;
  let release;
  const firstPlanting = new Promise(resolve => { entered = resolve; });
  const hold = new Promise(resolve => { release = resolve; });
  responses.set('scarify', [clear(0), ...Array.from({ length: 75 }, () => clear(0)), clear(1), clear(1)]);
  responses.set('getUserSeed', Array.from({ length: 4 }, () => [{ ...ncBag[0], amount: 99 }, ncBag[1]]));
  responses.set('planting', [async () => { entered(); await hold; return matureGrass(0, 1); },
    ...Array.from({ length: 74 }, () => () => matureGrass(0, 1)), restore(0), () => matureGrass(1, 0), restore(1)]);
  start();
  const wakes = [];
  worker.smallLoop = async (domains) => { wakes.push(domains); };
  const landWrites = () => calls.filter(({ act }) => ['scarify', 'planting'].includes(act))
    .map(({ act, form }) => [act, form.place, form.cId]);
  await worker.runDomainCycle('farm');
  await firstPlanting;
  const pending = worker.farmTrainingRequest;
  try {
    assert.deepEqual(landWrites(), [['scarify', '0', undefined], ['planting', '0', '40']]);
  } finally { release(); }
  await pending;
  assert.deepEqual(landWrites().slice(-2), [['scarify', '0', undefined], ['planting', '0', '101']]);
  assert.equal(landWrites().length, 152);
  assert.deepEqual(wakes, [['farm']]);
  await worker.readOwnFarmHome(() => true);
  await worker.runDomainCycle('farm');
  await worker.farmTrainingRequest;
  assert.deepEqual(landWrites().slice(152), [
    ['scarify', '1', undefined], ['planting', '1', '40'], ['scarify', '1', undefined], ['planting', '1', '101'],
  ]);
  assert.deepEqual(wakes, [['farm'], ['farm']]);
  assert.equal(worker.experienceLimits.isFull('farmHelper', '2026-12-06'), true);
});

test('农场助手同轮接手已确认最后一季的普通地，保留未收完的多季作物', async () => {
  const { calls, responses, home, worker, start } = ordinaryMenu([farmland(101, 6), farmland(120, 6)], {
    farmExpMode: 'after_scarify', autoPlantSeed: false, myHelp: false,
  });
  const crop = worker.gamedata.crop;
  worker.gamedata.crop = id => ({ ...crop(id), harvestNum: id === 120 ? 2 : 1 });
  responses.set('harvest', [() => {
    home.farmlandStatus[0] = farmland(101, 6, { j: 1 });
    home.farmlandStatus[1] = farmland(120, 3, { j: 1 });
    return [
      { code: 1, farmlandIndex: 0, status: { cropStatus: 6, harvestTimes: 1 } },
      { code: 1, farmlandIndex: 1, status: { cropStatus: 3, harvestTimes: 1 } },
    ];
  }]);
  const clear = () => { home.farmlandStatus[0] = farmland(0, 0); return { code: 1, farmlandIndex: 0 }; };
  responses.set('scarify', [clear, clear]);
  responses.set('getUserSeed', [ncBag]);
  responses.set('planting', [{ code: 1, exp: 0 }]);
  start();
  await worker.runDomainCycle('farm');
  await worker.farmTrainingRequest;
  const writes = calls.filter(({ act }) => ['harvest', 'scarify', 'planting'].includes(act));
  assert.deepEqual(writes.map(({ act, form }) => [act, form.place, form.cropStatus ?? form.cId]), [
    ['harvest', '0,1', undefined], ['scarify', '0', '6'], ['planting', '0', '40'], ['scarify', '0', undefined],
  ]);
  assert.deepEqual(home.farmlandStatus[1], farmland(120, 3, { j: 1 }));
});

test('农场自动刷经验遇到未知播种回包时同日不重复提交', async () => {
  const { calls, responses, worker, start } = ordinaryMenu([farmland(101, 3)], { autoFreshExp: true, autoPlantSeed: true });
  responses.set('scarify', [{ code: 1, farmlandIndex: 0 }]);
  responses.set('planting', [{ code: 1, farmlandIndex: 0 }]);
  responses.set('getUserSeed', [ncBag]);
  start();
  assert.equal(worker.queueFarmTraining(), true);
  await worker.farmTrainingRequest;
  assert.deepEqual(calls.map(({ act }) => act), ['run', 'scarify', 'getUserSeed', 'planting', 'run']);
  assert.equal(worker.queueFarmTraining(), false);
});

test('普通菜地手动训练用零基地块、当前阶段和 75 粒补货，刷满后清地并共享当日上限', async () => {
  const { uid, home, calls, responses, worker, run } = ordinaryMenu([farmland(101, 3), farmland(210, 6)], {
    autoFreshExpOnly: true, autoBuySeeds: false,
  });
  responses.set('scarify', [{ code: 1, farmlandIndex: 1 }, [{ code: 1, farmlandIndex: 1 }], { code: 1, farmlandIndex: 1 }]);
  responses.set('getUserSeed', [[{ type: 2, cId: 40, amount: 300 }], [{ type: 1, cId: 40, amount: 75 }]]);
  responses.set('buySeed', [{ code: 1 }]);
  responses.set('planting', [{ code: 1, farmlandIndex: 1, exp: 2 }, [{ code: '1', farmlandIndex: '1', exp: '0' }]]);
  responses.set('run', [home, { ...home, farmlandStatus: [farmland(101, 3), farmland(0, 0)] }]);
  assert.equal(worker.canWork('farm'), false);
  assert.deepEqual(await run(1), { ok: true, message: '2号地 今日种植经验已刷满' });
  assert.deepEqual(calls.map(({ act }) => act), ['run', 'scarify', 'getUserSeed', 'buySeed', 'getUserSeed', 'planting',
    'scarify', 'planting', 'scarify', 'run']);
  const writes = calls.filter(({ act }) => act === 'scarify' || act === 'planting');
  assert.ok(writes.every(({ form, path }) => form.place === '1' && form.ownerId === uid && form.uIdx === uid
    && !('landid' in form) && path === '/cgi-bin/cgi_farm_plant'));
  assert.deepEqual(writes.filter(({ act }) => act === 'scarify').map(({ form }) => form.cropStatus), ['6', '1', '1']);
  assert.deepEqual(writes.filter(({ act }) => act === 'planting').map(({ form }) => [form.cId, form.__gact]), [['40', '1007002'], ['40', '1007002']]);
  assert.equal(calls[3].form.number, '75');
  assert.equal(calls[3].form.cId, '40');
  assert.equal(worker.snapshot().farm.lands[1].state, '空地');
  assert.equal(worker.farmEngine.plantingExperienceFull('2026-12-06'), true);
});

test('普通菜地空地允许已空回包，达到上限时按设置保留牧草', async () => {
  const { home, calls, responses, worker, run } = ordinaryMenu([farmland(0, 0)]);
  responses.set('scarify', [{ code: 0, direction: '已是空地' }]);
  responses.set('getUserSeed', [[{ type: 1, cId: 40, amount: 1 }]]);
  responses.set('planting', [{ code: 1, farmlandIndex: 0, exp: 0 }]);
  responses.set('run', [home, { ...home, farmlandStatus: [farmland(40, 1)] }]);
  assert.deepEqual(await run('0'), { ok: true, message: '1号地 今日种植经验已刷满' });
  assert.equal(calls[1].form.cropStatus, '0');
  assert.deepEqual(calls.map(({ act }) => act), ['run', 'scarify', 'getUserSeed', 'planting', 'run']);
  assert.equal(worker.snapshot().farm.lands[0].seedName, '牧草');
});

test('普通菜地训练按最后成功行判上限，目标地成功行用于确认本次播种', async () => {
  const { worker, calls, responses, run } = ordinaryMenu([farmland(101, 3), farmland(210, 6)]);
  responses.set('scarify', [{ code: 1, farmlandIndex: 0 }, { code: 1, farmlandIndex: 0 }]);
  responses.set('getUserSeed', [ncBag]);
  responses.set('planting', [
    [{ code: 1, farmlandIndex: 0, exp: 0 }, { code: 1, farmlandIndex: 1, exp: 2 }],
    { '0.code': 1, '0.farmlandIndex': 0, '0.exp': '9007199254740993', '2.code': 1, '2.farmlandIndex': 1, '2.exp': 0 },
  ]);
  assert.deepEqual(await run(0), { ok: true, message: '1号地 今日种植经验已刷满' });
  assert.deepEqual(calls.filter(({ act }) => act === 'planting').map(({ form }) => form.place), ['0', '0']);
  assert.equal(worker.farmEngine.plantingExperienceFull('2026-12-06'), true);
});

test('普通训练大批购牧草明确失败后买一粒，重读首条牧草记录再续轮', async () => {
  const { calls, responses, run } = ordinaryMenu([farmland(101, 3)]);
  responses.set('scarify', [{ code: 1, farmlandIndex: 0 }, { code: 1, farmlandIndex: 0 }]);
  responses.set('getUserSeed', [[], [{ cId: 40, type: 1, amount: '4294967297' }]]);
  responses.set('buySeed', [{ ecode: '-7' }, { code: 1 }]);
  responses.set('planting', [{ code: 1, farmlandIndex: 0, exp: 2 }, { code: 1, farmlandIndex: 0, exp: 0 }]);
  assert.deepEqual(await run(0), { ok: true, message: '1号地 今日种植经验已刷满' });
  assert.deepEqual(calls.map(({ act }) => act), ['run', 'scarify', 'getUserSeed', 'buySeed', 'buySeed', 'getUserSeed',
    'planting', 'scarify', 'planting', 'run']);
  assert.deepEqual(calls.filter(({ act }) => act === 'buySeed').map(({ form }) => form.number), ['75', '1']);
});

test('普通菜地未知写入、错误回包地块和未确认补货均停止训练并回读', async () => {
  for (const scenario of [
    { act: 'scarify', responses: [{ ecode: -10000 }], sequence: ['run', 'scarify', 'run'] },
    { act: 'scarify', responses: [{ code: 1, farmlandIndex: 1 }], sequence: ['run', 'scarify', 'run'] },
    { act: 'planting', responses: [{ code: 1, farmlandIndex: 0 }], sequence: ['run', 'scarify', 'getUserSeed', 'planting', 'run'] },
    { act: 'getUserSeed', responses: [[{ type: 1, cId: 40 }], []], sequence: ['run', 'scarify', 'getUserSeed', 'buySeed', 'getUserSeed', 'run'] },
    { act: 'getUserSeed', responses: [[], []], sequence: ['run', 'scarify', 'getUserSeed', 'buySeed', 'getUserSeed', 'run'] },
  ]) {
    const { calls, responses, run } = ordinaryMenu([farmland(101, 4)]);
    responses.set('scarify', [{ code: 1 }]);
    responses.set('getUserSeed', [[{ type: 1, cId: 40, amount: 1 }]]);
    responses.set('buySeed', [{ code: 1 }]);
    responses.set(scenario.act, scenario.responses);
    assert.equal((await run(0)).ok, false);
    assert.deepEqual(calls.map(({ act }) => act), scenario.sequence);
  }
});

test('普通菜地手动操作等待后台写入，拒绝第二个菜单操作或无效选择', async () => {
  const { calls, responses, worker, run } = ordinaryMenu([farmland(101, 5), null, farmland(40, 1, { isVip: true })]);
  assert.equal((await run(undefined)).ok, false);
  assert.equal((await run(-1)).ok, false);
  assert.deepEqual(calls, []);
  assert.equal((await run(1)).ok, false);
  assert.equal((await run(2)).ok, false);
  assert.deepEqual(calls.splice(0).map(({ act }) => act), ['run', 'run']);

  let release;
  const background = worker.farmEngine.withOrdinaryLands(() => new Promise(resolve => { release = resolve; }));
  responses.set('scarify', [{ code: 1, farmlandIndex: 0 }]);
  const first = run(0, '翻地');
  assert.equal((await run(0)).ok, false);
  assert.deepEqual(calls, []);
  release();
  await background;
  assert.deepEqual(await first, { ok: true, message: '1号地 翻地成功' });
  assert.deepEqual(calls.map(({ act }) => act), ['run', 'scarify', 'run']);
  assert.equal(calls[1].form.cropStatus, '5');
});

test('普通菜地刷经验跨服务器日界线停止继续翻地', async () => {
  const { calls, responses, run, advance } = ordinaryMenu([farmland(101, 3)], { autoFreshExpOnly: true });
  responses.set('scarify', [{ code: 1 }]);
  responses.set('getUserSeed', [[{ type: 1, cId: 40, amount: 2 }]]);
  responses.set('planting', [() => { advance(1); return { code: 1, farmlandIndex: 0, exp: 1 }; }]);
  assert.deepEqual(await run(0), { ok: false, message: '1号地 翻地操作已停止' });
  assert.deepEqual(calls.map(({ act }) => act), ['run', 'scarify', 'getUserSeed', 'planting', 'run']);
});

test('牧场非幂等写调用不会自动重放超时应答', async () => {
  let requests = 0;
  const cgi = new CgiClient({
    now: () => beforeMidnight * 1000,
    fetch: async () => {
      requests++;
      return new Response('{"ecode":-10000}');
    },
  });
  const reply = await cgi.callMCOnce('RaiseCub', { type: 1040, number: 1, uIdx: '1001' });
  assert.equal(reply.attempts, 1);
  assert.equal(requests, 1);
});
