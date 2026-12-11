import assert from 'node:assert/strict';
import { test } from 'node:test';
import { readFileSync } from 'node:fs';
import { parseOtherXml } from '../src/qq/gamedata.ts';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS } from '../src/config.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { workshopCouponBalance, workshopRecipeRows } from '../src/workers/modules/workshop.ts';

const unavailable = { ok: false, data: null, raw: '', message: '' };
const success = { ok: true, data: { ecode: 0 }, raw: '', message: 'ok' };
const recipe = { id: 9, name: '测试秘方', level: 2, buyCoupon: 126, sellPrice: 105, workSeconds: 15100, materials: [{ id: 61, count: 75 }] };

async function runWithWorkHome(home, claimReply = success, options = {}) {
  const calls = [];
  const log = [];
  const authErrors = [];
  let homeReads = 0;
  const cgi = new Proxy({
    getWorkIndex: async () => {
      calls.push({ action: 'NCWorkHome' });
      return homeReads++ > 0 ? options.afterHarvest ?? home : home;
    },
    workHarvest: async () => { calls.push({ action: 'NCWorkHarvest' }); return options.harvest ?? success; },
    getOrderIndex: async () => {
      calls.push({ action: 'NCOrderHome' });
      return { ...success, data: { ecode: 0, info: options.orders ?? [] } };
    },
    getUserCrop: async (_, buyway) => {
      calls.push({ action: 'GetStorage', buyway });
      return { ...success, data: { crop: buyway ? options.purchased ?? [] : options.crops ?? [{ cId: 61, amount: 150, type: 1 }] } };
    },
    getWorkProductList: async () => {
      calls.push({ action: 'NCMyWorkList' });
      return { ...success, data: { ecode: 0, product: options.products ?? [] } };
    },
    callNCOnce: async (action, params) => {
      calls.push({ action, params });
      if (action === 'NCWorkGetTimes') return claimReply;
      if (action === 'NCOrderCommit') return success;
      return unavailable;
    },
    callNC: async (action, params) => {
      calls.push({ action, params });
      if (action === 'NCWorkBuy') return options.purchase ?? success;
      if (action === 'NCWorkUpgrade') return options.upgrade ?? success;
      if (action === 'NCWorkPlant') return options.production ?? unavailable;
      if (action === 'NCWorkFreeCD') return options.cooldown ?? success;
      if (action === 'NCWorkSale') return { ...success, data: { code: 1, num: params.num } };
      return unavailable;
    },
  }, { get: (target, name) => target[name] ?? (async () => unavailable) });
  const engine = options.engine ?? new FarmEngine();
  if (options.loadedOrders) await engine.orderDemand.read(cgi);
  const ran = await engine.runCycle({
    uId: '800001', qq: '900001', cgi, gamedata: { crop: () => undefined, workRecipes: () => options.recipes ?? [recipe],
      recipe: (id) => (options.recipes ?? [recipe]).find((row) => row.id === id), workshopUpgradeCosts: options.costs },
    farm: { ...FARM_DEFAULTS, closeLoginSign: true, ...options.farm },
    global: { ...GLOBAL_DEFAULTS, safeMode: true },
    whiteList: new Set(), rawFarmIndex: options.farmIndex ?? (options.coupon === undefined ? null : { user: { coupon: options.coupon } }), rawTimeLands: [], rawFishList: [],
    rawMussel: null, rawHive: null, rawEssence: null,
    friends: [{ qq: 800002, uid: 1, nick: '好友', farmLevel: 1 }],
    nowSec: () => 1_700_000_000,
    farmNowSec: options.farmNowSec,
    workshopAccess: options.workshopAccess,
    log: (_channel, text) => log.push(text), noteAction: () => {},
    onAuthExpired: (message) => authErrors.push(message), onStrike: () => {},
  });
  return { ran, calls, log, authErrors };
}

test('加工坊按 presentList 顺序领取并回赠，跳过无效和重复的条目', async () => {
  const { ran, calls, log } = await runWithWorkHome({
    ...success,
    data: { ecode: 0, presentList: [
      { index: 0, uin: 800002 }, { index: '0', uin: '800002' },
      { index: '7', uin: '800003' }, { index: 8 }, { uin: 800004 }, null,
    ] },
  });
  assert.equal(ran, true);
  assert.deepEqual(calls.filter(({ action }) => action === 'NCWorkGetTimes'), [
    { action: 'NCWorkGetTimes', params: { index: '0', cmd: 1, uin: '800002' } },
    { action: 'NCWorkGetTimes', params: { index: '0', cmd: 1, uin: '800002' } },
    { action: 'NCWorkGetTimes', params: { index: '7', cmd: 1, uin: '800003' } },
    { action: 'NCWorkGetTimes', params: { index: '8', cmd: 1, uin: '0' } },
    { action: 'NCWorkGetTimes', params: { index: '0', cmd: 1, uin: '800004' } },
  ]);
  assert.ok(calls.findIndex(({ action }) => action === 'NCWorkGetTimes') < calls.findIndex(({ action }) => action === 'NCMyWorkList'));
  assert.ok(log.some((line) => line.includes('[好友]')));
});

test('加工坊首页失败时不领取，领取期间授权失效时停止本轮', async () => {
  const list = [{ index: 1, uin: '800002' }, { index: 2, uin: '800003' }];
  const failure = await runWithWorkHome({ ...unavailable, data: { presentList: list } });
  assert.ok(failure.calls.every(({ action }) => action !== 'NCWorkGetTimes'));
  const expired = await runWithWorkHome({ ...success, data: { ecode: 0, presentList: list } }, {
    ...unavailable, authExpired: true, message: '授权失效',
  });
  assert.equal(expired.ran, false);
  assert.deepEqual(expired.authErrors, ['授权失效']);
  assert.equal(expired.calls.filter(({ action }) => action === 'NCWorkGetTimes').length, 1);
  assert.ok(expired.calls.every(({ action }) => action !== 'NCMyWorkList'));
});

test('自动加工根据首页剩余次数与已成功领取次数限制生产数量', async () => {
  const home = {
    ...success,
    data: { ecode: 0, level: 2, free_work: 0, work: 0, recipeList: [9], workdata: { workRecipe: 0 } },
  };
  const empty = await runWithWorkHome(home);
  assert.ok(empty.calls.every(({ action }) => action !== 'NCWorkPlant'));
  const withGift = await runWithWorkHome({ ...home, data: { ...home.data, presentList: [{ index: 1, uin: '800002' }] } });
  assert.deepEqual(withGift.calls.find(({ action }) => action === 'NCWorkPlant')?.params, { recipe: 9, num: 1 });
  for (const reply of [{ ...success, data: { code: 1 } }, { ...success, data: { ecode: 1 } }, unavailable]) {
    const unconfirmed = await runWithWorkHome({ ...home, data: {
      ...home.data, presentList: [{ index: 1, uin: '800002' }, { index: 2, uin: '800003' }],
    } }, reply);
    assert.equal(unconfirmed.calls.filter(({ action }) => action === 'NCWorkGetTimes').length, 2);
    assert.ok(unconfirmed.calls.every(({ action }) => action !== 'NCWorkPlant'));
    assert.ok(unconfirmed.log.every(line => !line.includes('加工次数')));
  }
});

test('加工坊显示自家首页的剩余次数，领取和生产的确认回包更新次数', () => {
  const work = { level: 1, cdTool: 0, freeCd: 0, recipeCount: 0 };
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { uId: '800001', now: () => 1_700_000_000_000 },
    gamedata: { recipe: () => undefined, workshopUpgradeCosts: new Map() },
    status: { farm: { work } }, farmFrequency: { observe() {} }, farmDaily: { observe() {} },
  });
  const observe = (action, data, params = {}) => worker.observeFarmNativeReply(action, { ...success, data }, params);
  observe('NCWorkHome', { ecode: 0, level: 2, cdtool: 4, freeCDTimes: 3, recipeList: [9, 10], free_work: 2, work: '3' }, { ownerId: '800001' });
  observe('NCWorkHome', { ecode: 0, free_work: 77 }, { ownerId: '800002' });
  observe('NCWorkSendTimes', { ecode: 0 });
  observe('NCWorkGetTimes', { code: 1 });
  assert.deepEqual(work, { level: 2, cdTool: 4, freeCd: 3, recipeCount: 2, remainingTimes: 5 });
  observe('NCWorkBuy', { ecode: -1 });
  observe('NCWorkUpgrade', {});
  observe('NCWorkFreeCD', { ecode: null }, { num: 5 });
  assert.deepEqual(work, { level: 2, cdTool: 4, freeCd: 3, recipeCount: 2, remainingTimes: 5 });
  observe('NCWorkBuy', { ecode: '0' }, { recipeid: 11 });
  observe('NCWorkUpgrade', { ecode: 0 });
  observe('NCWorkFreeCD', { ecode: 0 }, { num: 2 });
  assert.deepEqual(work, { level: 3, cdTool: 4, freeCd: 1, recipeCount: 3, remainingTimes: 5 });
  observe('NCWorkFreeCD', { ecode: '0' }, { num: 3 });
  assert.deepEqual(work, { level: 3, cdTool: 2, freeCd: 0, recipeCount: 3, remainingTimes: 5 });
  observe('NCWorkGetTimes', { ecode: '0' });
  assert.equal(work.remainingTimes, 6);
  observe('NCWorkPlant', { ecode: 0 }, { recipe: 9, num: 2 });
  assert.equal(work.remainingTimes, 4);
  const locked = { ...success, ok: false, data: { ecode: '-109' } };
  worker.observeFarmNativeReply('NCWorkHome', locked, { ownerId: '800002' });
  assert.equal(work.locked, undefined);
  worker.observeFarmNativeReply('NCWorkHome', locked, { ownerId: '800001' });
  assert.equal(work.locked, true);
  assert.equal(work.remainingTimes, 4);
  observe('NCWorkHome', { ecode: -1 }, { ownerId: '800001' });
  assert.equal(work.locked, true);
  observe('NCWorkHome', { ecode: 0, free_work: 0, work: 0 }, { ownerId: '800001' });
  assert.equal(work.locked, undefined);
  assert.equal(work.remainingTimes, 0);
});

const readyHome = { ...success, data: { ecode: 0, level: 2, free_work: 2, recipeList: [], workdata: { workRecipe: 0 } } };

test('同收益先选靠后的可用秘方，购入果实和重复材料按原版逐行核对', async () => {
  const other = { ...recipe, id: 10, materials: [{ id: 87, count: 60 }, { id: 87, count: 50 }] };
  const home = { ...readyHome, data: { ...readyHome.data, recipeList: [9] } };
  const options = { recipes: [recipe, other], purchased: [{ cId: 87, amount: 120 }],
    farm: { workStrategy: '加工够材料中最赚点券的' } };
  for (const [coupon, ordinary, expected] of [[126, 0, 10], [125, 0, 9], [126, 59, 9]]) {
    const { calls } = await runWithWorkHome(home, success, { ...options, coupon,
      crops: [{ cId: 61, amount: 150 }, { cId: 87, amount: ordinary }] });
    assert.deepEqual(calls.filter(c => c.action === 'NCWorkPlant').map(c => c.params), [{ recipe: expected, num: 2 }]);
    assert.equal(calls.some(c => c.action === 'NCWorkBuy'), expected === 10);
  }
});

test('所有订单模式跳过加工坊门槛，未解锁时只有库存足额才提交', async () => {
  const locked = { ...unavailable, data: { ecode: -109 } };
  for (const count of [1, 2]) {
    const { calls } = await runWithWorkHome(locked, success, {
      products: [{ id: 9, num: count }], farm: { autoCommit1: true, autoCommitFlyId: '所有订单(不换单)' },
      orders: [{ level: 1, timestamp: 1_699_999_990, canRefreshTime: 1_699_999_990,
        reward: [{ type: 6, num: 1 }], condition: [{ type: 81, itemid: 9, num: 2 }] }],
    });
    assert.equal(calls.some(({ action }) => action === 'NCOrderCommit'), count === 2);
    assert.ok(calls.every(({ action }) => action !== 'NCOrderCancel'));
  }
});

test('运输机成品订单保留加工坊上次确认的门槛，自家首页成功时解除旧门槛', async () => {
  const options = { products: [{ id: 9, num: 2 }], farm: { autoCommit1: true },
    orders: [{ level: 1, timestamp: 1_699_999_990, reward: [{ type: 39, num: 500 }],
      condition: [{ type: 81, itemid: 9, num: 2 }] }] };
  for (const [home, workshopAccess, commit] of [
    [unavailable, { level: 2, locked: true }, false], [unavailable, { level: 1 }, false],
    [unavailable, { level: 2 }, true], [readyHome, { level: 1, locked: true }, true],
    [{ ...unavailable, data: { ecode: -109 } }, { level: 2 }, false],
  ]) {
    const { calls } = await runWithWorkHome(home, success, { ...options, workshopAccess });
    assert.equal(calls.some(({ action }) => action === 'NCOrderCommit'), commit);
  }
});

test('开工成功显示整分钟，指定错误回读果实或加工坊且不重复开工', async () => {
  const home = { ...success, data: { ...readyHome.data, recipeList: [9] } };
  const refreshed = { ...success, data: { ...home.data, presentList: [{ index: 4, uin: 800002 }] } };
  for (const code of ['0', -102, '-103', -104, -1, undefined]) {
    const { calls, log } = await runWithWorkHome(home, success, { production: {
      ...success, ok: code === '0' || code === undefined, data: { ecode: code },
    }, afterHarvest: refreshed });
    const writes = calls.filter(call => call.action === 'NCWorkPlant');
    assert.deepEqual(writes, [{ action: 'NCWorkPlant', params: { recipe: 9, num: 2 } }]);
    assert.equal(log.includes('在加工坊加工 [测试秘方]×2 冷却时间：503 分钟'), code === '0');
    const after = calls.slice(calls.indexOf(writes[0]) + 1);
    const recovery = after.filter(call => ['GetStorage', 'NCWorkHome', 'NCWorkGetTimes'].includes(call.action));
    if (code === -102) assert.deepEqual(recovery, [{ action: 'GetStorage', buyway: undefined }, { action: 'GetStorage', buyway: 1 }]);
    else if (code === '-103' || code === -104) assert.deepEqual(recovery, [
      { action: 'NCWorkHome' }, { action: 'NCWorkGetTimes', params: { index: '4', cmd: 1, uin: '800002' } },
    ]);
    else assert.deepEqual(recovery, []);
  }
});

test('加工坊先领取首页赠送次数再升级和收获，-103 重读后以新首页次数为准', async () => {
  const home = { ...success, data: { ...readyHome.data, free_work: 2, presentList: [{ index: 3, uin: 800002 }],
    workdata: { workRecipe: 9, worktime: 1_700_000_000, num: 1 } } };
  const refreshed = { ...success, data: { ...readyHome.data, level: 3, recipeList: [9], free_work: 0,
    presentList: [{ index: 7, uin: 800003 }] } };
  const { calls } = await runWithWorkHome(home, success, { coupon: 1300, costs: new Map([[2, 1300]]),
    harvest: { ...success, ok: false, data: { ecode: -103 } }, afterHarvest: refreshed,
    farm: { autoWorkUpgrade: true, autoWorkUpgradeLevel: 3, workStrategy: '加工够材料中最赚点券的' } });
  assert.deepEqual(calls.filter(c => /^NCWork(Home|GetTimes|Upgrade|Harvest|Plant)$/.test(c.action)), [
    { action: 'NCWorkHome' }, { action: 'NCWorkGetTimes', params: { index: '3', uin: '800002', cmd: 1 } },
    { action: 'NCWorkUpgrade', params: {} }, { action: 'NCWorkHarvest' }, { action: 'NCWorkHome' },
    { action: 'NCWorkGetTimes', params: { index: '7', uin: '800003', cmd: 1 } },
    { action: 'NCWorkPlant', params: { recipe: 9, num: 1 } },
  ]);
});

test('加工坊按原版当前等级点券价格连续升级，库存策略先检查下一级秘方与已启用订单', async () => {
  const costs = parseOtherXml(readFileSync(new URL('../../../xml/other.xml', import.meta.url), 'utf8')).workshopUpgradeCosts;
  assert.equal(costs.get(2), 1300);
  assert.equal(costs.get(3), 2400);
  const farm = { autoWorkUpgrade: true, autoWorkUpgradeLevel: 4, autoCommit1: true };
  const options = { costs, recipes: [{ ...recipe, level: 3, orderLevel: 1 }], farm, orders: [{}], loadedOrders: true };
  for (const [extra, requests, confirmed] of [
    [{ coupon: 3700 }, 2, 2], [{ coupon: 3699 }, 1, 1], [{ coupon: 1299 }, 0, 0],
    [{ coupon: 3700, loadedOrders: false }, 0, 0],
    [{ coupon: 3700, farm: { ...farm, autoCommit1: false, forZjOrder: true } }, 0, 0],
    [{ coupon: 3700, upgrade: { ...success, data: {} } }, 1, 0],
  ]) {
    const { calls, log } = await runWithWorkHome(readyHome, success, { ...options, ...extra });
    assert.deepEqual(calls.filter(c => c.action === 'NCWorkUpgrade').map(c => c.params), Array.from({ length: requests }, () => ({})));
    assert.equal(log.filter(line => line.includes('加工坊升至')).length, confirmed);
  }
});

test('加工坊用完整点券余额连续升级并购买秘方', async () => {
  const coupon = '9007199254740993';
  const home = { ...readyHome, data: { ...readyHome.data, recipeList: [] } };
  const { calls } = await runWithWorkHome(home, success, {
    coupon, costs: new Map([[2, 1300], [3, 2400]]),
    farm: { autoWorkUpgrade: true, autoWorkUpgradeLevel: 4, autoWorkRecipe: true, workStrategy: '加工够材料中最赚点券的' },
  });
  assert.deepEqual(calls.filter(({ action }) => /^NCWork(Upgrade|Buy|Plant)$/.test(action)), [
    { action: 'NCWorkUpgrade', params: {} }, { action: 'NCWorkUpgrade', params: {} },
    { action: 'NCWorkBuy', params: { recipeid: 9 } }, { action: 'NCWorkPlant', params: { recipe: 9, num: 2 } },
  ]);
  assert.equal(workshopCouponBalance({ user: { coupon } }), 9007199254740993n);
});

test('加工坊额度拒绝跨轮保留，首次派发恢复任务后由出售完成解除', async () => {
  const engine = new FarmEngine();
  const options = { engine, coupon: 1300, costs: new Map([[2, 1300]]), farm: {
    autoWorkUpgrade: true, autoWorkUpgradeLevel: 3, workStrategy: '加工够材料中最赚点券的',
  } };
  const rejected = await runWithWorkHome(readyHome, success, { ...options,
    upgrade: { ok: false, data: { ecode: -1 }, raw: '{"direction":"没有足够的点券"}', message: '业务拒绝' } });
  assert.ok(rejected.log.some(line => line.includes('请卖出仓库作物后再刷新')));
  let recoveryQueued = true;
  const worker = Object.assign(Object.create(AccountWorker.prototype), { farmEngine: engine,
    queueFarmRecoverySales: () => recoveryQueued });
  worker.resumeFarmResource();
  engine.resetCooldowns();
  const waiting = await runWithWorkHome(readyHome, success, options);
  assert.ok(waiting.calls.every(call => call.action !== 'NCWorkUpgrade'));
  recoveryQueued = false;
  worker.resumeFarmResource();
  engine.resetCooldowns();
  const resumed = await runWithWorkHome(readyHome, success, options);
  assert.equal(resumed.calls.filter(call => call.action === 'NCWorkUpgrade').length, 1);
});

test('收获返回 -103 时重读加工坊首页，缺少成功码时不记收获', async () => {
  const finished = { ...success, data: { ecode: 0, workdata: { workRecipe: 9, worktime: 1_700_000_000 } } };
  const idle = { ...readyHome, data: { ...readyHome.data, recipeList: [9] } };
  for (const [harvest, reload, credited] of [
    [{ ...success, data: { ecode: '0' } }, false, true],
    [{ ...success, ok: false, data: { ecode: '-103' } }, true, false],
    [{ ...success, ok: false, data: { ecode: -1 } }, false, false],
    [{ ...success, data: {} }, false, false],
  ]) {
    const { calls, log } = await runWithWorkHome(finished, success, { harvest, afterHarvest: idle });
    assert.equal(calls.filter(({ action }) => action === 'NCWorkHome').length, reload ? 2 : 1);
    assert.equal(calls.filter(({ action }) => action === 'NCWorkHarvest').length, 1);
    assert.equal(calls.some(({ action }) => action === 'NCWorkPlant'), reload);
    assert.equal(log.some((line) => line.includes('加工坊收获')), credited);
  }
});

test('只在材料、等级和点券满足时购买未习得的秘方，成功后加工', async () => {
  const fast = { ...recipe, id: 10, workSeconds: 4000 };
  const result = await runWithWorkHome(readyHome, success, { coupon: 126, recipes: [recipe, fast], crops: [{ cId: 61, amount: 80, type: 1 }] });
  assert.deepEqual(result.calls.filter(({ action }) => action === 'NCWorkBuy' || action === 'NCWorkPlant'), [
    { action: 'NCWorkBuy', params: { recipeid: 10 } },
    { action: 'NCWorkPlant', params: { recipe: 10, num: 1 } },
  ]);
  for (const options of [{ coupon: 125 }, { coupon: 126, crops: [] }, { coupon: 126, recipes: [{ ...recipe, level: 3 }] }, {}]) {
    const blocked = await runWithWorkHome(readyHome, success, options);
    assert.ok(blocked.calls.every(({ action }) => action !== 'NCWorkBuy' && action !== 'NCWorkPlant'));
  }
  const failed = await runWithWorkHome(readyHome, success, { coupon: 126, purchase: unavailable });
  assert.equal(failed.calls.filter(({ action }) => action === 'NCWorkBuy').length, 1);
  assert.ok(failed.calls.every(({ action }) => action !== 'NCWorkPlant'));
});

test('点券收益、指定秘方、成品库存与出售保留数分别控制加工', async () => {
  const fast = { ...recipe, id: 10, workSeconds: 4000, sellPrice: 12 };
  const home = { ...readyHome, data: { ...readyHome.data, recipeList: [9, 10] } };
  const profitable = await runWithWorkHome(home, success, { recipes: [recipe, fast], farm: { workStrategy: '加工够材料中最赚点券的' } });
  assert.equal(profitable.calls.find(({ action }) => action === 'NCWorkPlant')?.params.recipe, 9);
  const selected = await runWithWorkHome(home, success, { recipes: [recipe, fast], farm: { workStrategy: '加工下面打钩的', workSelectedRecipeId: 10 } });
  assert.equal(selected.calls.find(({ action }) => action === 'NCWorkPlant')?.params.recipe, 10);
  const stocks = await runWithWorkHome(home, success, {
    recipes: [recipe, fast], products: [{ id: 10, num: 8 }, { id: 9, num: 2 }], farm: { autoSaleRecipe: true },
  });
  assert.deepEqual(stocks.calls.filter(({ action }) => action === 'NCWorkSale' || action === 'NCWorkPlant'), [
    { action: 'NCWorkSale', params: { id: 10, num: 5 } },
    { action: 'NCWorkPlant', params: { recipe: 9, num: 1 } },
  ]);
});

test('加工坊只收获已到期成品，冷却剂按剩余时间与付费开关选择', async () => {
  const now = 1_700_000_000;
  const finished = { ...readyHome, data: { ...readyHome.data, recipeList: [9], freeCDTimes: 2,
    workdata: { workRecipe: 9, worktime: now, num: 2 } } };
  const before = await runWithWorkHome(finished, success, { farmNowSec: () => now - 1 });
  assert.ok(before.calls.every(({ action }) => action !== 'NCWorkHarvest'));
  const afterHarvest = { ...readyHome, data: { ...readyHome.data, recipeList: [9], freeCDTimes: 1, workdata: { workRecipe: 0, canNextWorkTime: now + 1700 } } };
  for (const [vip, expiration, coolant] of [[4, now + 1, 2], [5, now, 2], [5, now + 1, 1]]) {
    const result = await runWithWorkHome(finished, success, { recipes: [{ ...recipe, workSeconds: 2600 }],
      farmIndex: { user: { vip, last_t: expiration } }, farm: { workUseCdTool: true } });
    assert.deepEqual(result.calls.filter(({ action }) => /^NC(Work(Home|Harvest|FreeCD|Plant)|MyWorkList)$/.test(action)), [
      { action: 'NCWorkHome' }, { action: 'NCWorkHarvest' }, { action: 'NCMyWorkList' },
      { action: 'NCWorkFreeCD', params: { num: coolant } }, { action: 'NCWorkPlant', params: { recipe: 9, num: 2 } },
    ]);
  }
  const paid = { ...afterHarvest, data: { ...afterHarvest.data, freeCDTimes: 0, cdtool: 1 } };
  const tooEarly = await runWithWorkHome(paid, success, { farm: { workUseCdTool: true, noPayWorkTool: true } });
  assert.ok(tooEarly.calls.every(({ action }) => action !== 'NCWorkFreeCD' && action !== 'NCWorkPlant'));
  const noMaterials = await runWithWorkHome(afterHarvest, success, { farm: { workUseCdTool: true }, crops: [] });
  assert.ok(noMaterials.calls.every(({ action }) => action !== 'NCWorkFreeCD'));
});

test('加工坊按农场时钟判断冷却，收到明确成功码后才提前开工', async () => {
  const now = 1_700_000_000;
  const home = { ...readyHome, data: { ...readyHome.data, recipeList: [9], freeCDTimes: 1,
    workdata: { workRecipe: 0, canNextWorkTime: now } } };
  for (const [data, planted] of [[{}, false], [{ ecode: null }, false], [{ ecode: -1 }, false], [{ ecode: '0' }, true]]) {
    const result = await runWithWorkHome(home, success, { farmNowSec: () => now - 1,
      farm: { workUseCdTool: true }, cooldown: { ...success, data } });
    assert.deepEqual(result.calls.filter(({ action }) => action === 'NCWorkFreeCD').map(({ params }) => params), [{ num: 1 }]);
    assert.equal(result.calls.some(({ action }) => action === 'NCWorkPlant'), planted);
  }
  const due = await runWithWorkHome(home, success, { farmNowSec: () => now, farm: { workUseCdTool: true } });
  assert.ok(due.calls.every(({ action }) => action !== 'NCWorkFreeCD'));
  assert.ok(due.calls.some(({ action }) => action === 'NCWorkPlant'));
});

test('收获后即使会员减免使冷却恰好到期，同轮仍经冷却状态处理', async () => {
  const now = 1_700_000_000;
  const finished = { ...readyHome, data: { ...readyHome.data, recipeList: [9], freeCDTimes: 1, cdtool: 1,
    workdata: { workRecipe: 9, worktime: now, num: 1 } } };
  const options = { recipes: [{ ...recipe, workSeconds: 3600 }], farmIndex: { user: { vip: 5, last_t: now + 1 } } };
  for (const [workUseCdTool, freeCDTimes, usesCoolant] of [[false, 1, false], [true, 0, false], [true, 1, true]]) {
    const home = { ...finished, data: { ...finished.data, freeCDTimes } };
    const { calls } = await runWithWorkHome(home, success, { ...options, farm: { workUseCdTool, noPayWorkTool: true } });
    assert.deepEqual(calls.filter(({ action }) => /^NCWork(Harvest|FreeCD|Plant)$/.test(action)), [
      { action: 'NCWorkHarvest' },
      ...(usesCoolant ? [{ action: 'NCWorkFreeCD', params: { num: 1 } }, { action: 'NCWorkPlant', params: { recipe: 9, num: 2 } }] : []),
    ]);
  }
});

test('订单所缺成品先于普通库存策略，配方缺材料时保留其余原料', async () => {
  const orderRecipe = { ...recipe, id: 10, workSeconds: 16000, materials: [...recipe.materials, { id: 87, count: 1 }] };
  const recipes = [recipe, orderRecipe];
  const home = { ...readyHome, data: { ...readyHome.data, recipeList: [9, 10] } };
  const orders = [{ status: 1, level: 8, reward: [{ type: 39 }], condition: [{ type: 81, itemid: 10, num: 4 }] }];
  const farm = { forZjOrder: true };
  const ready = await runWithWorkHome(home, success, { recipes, orders, farm, crops: [{ cId: 61, amount: 150, type: 1 }, { cId: 87, amount: 2, type: 1 }] });
  assert.deepEqual(ready.calls.find(({ action }) => action === 'NCWorkPlant')?.params, { recipe: 10, num: 2 });
  assert.equal(ready.calls.filter(({ action }) => action === 'NCOrderHome').length, 1);
  const missing = await runWithWorkHome(home, success, { recipes, orders, farm });
  assert.ok(missing.calls.every(({ action }) => action !== 'NCWorkPlant'));
});

test('秘方表只显示已解锁等级，库存、点券门槛和已学秘方分别取各自回包', () => {
  const recipes = [recipe, { ...recipe, id: 10, materialText: '试验果实 ×75' }, { ...recipe, id: 11, level: 3 }];
  const stock = new Map([[9, 4]]);
  const fruit = new Map([[61, 75]]);
  const owned = new Set([9]);
  const rows = workshopRecipeRows(recipes, 2, owned, fruit, stock, 125n);
  assert.deepEqual(rows.map(({ id, stock, ready, learned }) => [id, stock, ready, learned]), [[9, 4, true, true], [10, 0, false, false]]);
  assert.equal(rows[0].minutes, 251);
  assert.equal(rows[0].couponPerMinute, 105 * 60 / 15100);
  assert.equal(rows[1].materials, '试验果实 ×75');
  assert.equal(workshopRecipeRows(recipes, 2, owned, fruit, stock, 126n)[1].ready, true);
  assert.equal(workshopRecipeRows(recipes, 2, owned, fruit, stock, 9007199254740993n)[1].ready, true);
  assert.equal(workshopRecipeRows(recipes, 2, owned, fruit, stock, undefined)[1].ready, null);
  assert.equal(workshopRecipeRows(recipes, 2, owned, new Map(), undefined, 126n)[0].ready, false);
  assert.equal(workshopRecipeRows(recipes, 2, owned, undefined, undefined, 126n)[0].stock, null);
});

test('库存策略保留原版工时交换造成的并列次序', async () => {
  const recipes = [recipe, { ...recipe, id: 10 }, { ...recipe, id: 11, workSeconds: 4000 }];
  const home = { ...readyHome, data: { ...readyHome.data, recipeList: [9, 10, 11] } };
  const result = await runWithWorkHome(home, success, { recipes, products: [{ id: 11, num: 3 }] });
  assert.deepEqual(result.calls.find(({ action }) => action === 'NCWorkPlant')?.params, { recipe: 10, num: 2 });
});

test('为订单选择秘方后仍按成品库存目标限制本次产量', async () => {
  const home = { ...readyHome, data: { ...readyHome.data, recipeList: [9] } };
  const orders = [{ level: 1, reward: [{ type: 39 }], condition: [{ type: 81, itemid: 9, num: 1 }] }];
  const result = await runWithWorkHome(home, success, { orders, farm: { workStockTarget: 3 } });
  assert.deepEqual(result.calls.find(({ action }) => action === 'NCWorkPlant')?.params, { recipe: 9, num: 2 });
  const filled = await runWithWorkHome(home, success, {
    orders: [{ ...orders[0], condition: [{ type: 81, itemid: 9, num: 5 }] }],
    products: [{ id: 9, num: 3 }], farm: { workStockTarget: 3 },
  });
  assert.ok(filled.calls.every(({ action }) => action !== 'NCWorkPlant'));
});

test('农场后台开启换劣质订单时仍会提交已启用且可交付的运输订单', async () => {
  const { calls } = await runWithWorkHome(readyHome, success, {
    farm: { autoCommit1: true, noWorkOrder: true },
    orders: [{ level: 1, timestamp: 1_699_999_990, reward: [{ type: 39, num: 500 }],
      condition: [{ type: 5, itemid: 61, num: 100 }] }],
  });
  assert.deepEqual(calls.filter(({ action }) => action === 'NCOrderCommit'), [{ action: 'NCOrderCommit', params: { level: 1 } }]);
  const committedAt = calls.findIndex(({ action }) => action === 'NCOrderCommit');
  assert.deepEqual(calls.slice(committedAt + 1, committedAt + 5), [
    { action: 'GetStorage', buyway: undefined }, { action: 'GetStorage', buyway: 1 },
    { action: 'NCMyWorkList' }, { action: 'NCOrderHome' },
  ]);
});
