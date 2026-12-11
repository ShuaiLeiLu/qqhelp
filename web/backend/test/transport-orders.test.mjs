import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { test } from 'node:test';
import { FARM_DEFAULTS } from '../src/config.ts';
import { parseOtherXml } from '../src/qq/gamedata.ts';
import { parseTransportOrders, runTransportOrders, selectedTransportOrderLevels, transportOrderAllowed, transportWriteResult, TransportOrderDemandCache } from '../src/workers/modules/transportOrders.ts';
import { workshopOrderRequirements, workshopRecipeOrderLevelAllowed } from '../src/workers/modules/workshop.ts';

const now = 1_700_000_000;
test('七个订单开关分别选中对应档位，固定订单共用二档和四档', () => {
  const levels = { autoCommit1: [1], autoCommit24: [2, 4], autoCommit3: [3], autoCommit5: [5],
    autoCommit6: [6], autoCommit7: [7], autoCommit8: [8] };
  const disabled = Object.fromEntries(Object.keys(levels).map(key => [key, false]));
  for (const [key, expected] of Object.entries(levels)) {
    assert.deepEqual([...selectedTransportOrderLevels({ ...FARM_DEFAULTS, ...disabled, [key]: true })], expected);
  }
});
const reply = (data = {}) => ({ ok: true, data: { ecode: 0, ...data } });
const failure = { ok: false, data: null, message: '无响应' };
const rejected = { ok: false, data: { ecode: -3 }, message: '明确拒绝' };
const fruit = (id, num) => ({ type: 5, itemid: id, num });
const product = (id, num) => ({ type: 81, itemid: id, num });
const row = (level, type = 39, fields = {}) => ({
  level, timestamp: now - 10, canRefreshTime: now - 5, reward: [{ type, num: 2400 }],
  condition: [fruit(level, 1)], ...fields,
});
const account = {
  farmLevel: 20,
  workshopLevel: 2,
  gamedata: {
    crop: (id) => ({ level: id === 42 ? 21 : 5, sellPrice: id === 1 ? 401 : 80 }),
    recipe: (id) => ({ level: id === 8 ? 3 : 2, sellPrice: 100, materials: [{ id: id === 9 ? 42 : 1, count: 2 }] }),
  },
};

test('运输订单齐备标志随有效首页重建，拒绝旧回包和授权重置前的回包', async () => {
  const cached = new TransportOrderDemandCache();
  const before = reply({ info: [row(1)] });
  const first = await cached.read({ getOrderIndex: async () => before });
  cached.recordReadiness(first, 1, true);
  await cached.read({ getOrderIndex: async () => failure });
  assert.deepEqual(cached.readyLevels(before), new Set([1]));

  let resolveLate;
  const late = cached.read({ getOrderIndex: () => new Promise(resolve => { resolveLate = resolve; }) });
  const current = await cached.read({ getOrderIndex: async () => reply({ info: [] }) });
  resolveLate(before);
  await late;
  cached.recordReadiness(before, 1, true);
  assert.equal(cached.home, current);
  assert.deepEqual(cached.readyLevels(current), new Set());

  const oldAuth = cached.read({ getOrderIndex: () => new Promise(resolve => { resolveLate = resolve; }) });
  cached.reset();
  resolveLate(before);
  await oldAuth;
  assert.equal(cached.home, undefined);
});

function fixture({ orders = [], options, fruits = [{ cId: 2, amount: 4 }, { cId: 4, amount: 3 }], purchased = [],
  products, freeCDTimes = 0, CDTool = 0, handleWrite, refreshEventActive, refreshProducts } = {}) {
  const writes = [];
  const actions = [];
  const requests = [];
  let homeReads = 0;
  return {
    writes, actions, requests,
    get homeReads() { return homeReads; },
    run: () => runTransportOrders({
      cgi: {
        getOrderIndex: async () => { homeReads++; requests.push('home'); return reply({ info: orders, freeCDTimes, CDTool }); },
        getUserCrop: async (_, buyway) => { requests.push(buyway ? 'purchased' : 'fruits'); return reply({ crop: buyway ? purchased : fruits }); },
        callNCOnce: async (name, params) => {
          requests.push(name);
          writes.push([name, params]);
          return handleWrite ? handleWrite(name, params) : reply();
        },
      },
      account, options: { ...FARM_DEFAULTS, ...options }, now: () => now, products, refreshEventActive, refreshProducts,
      onAction: (...args) => actions.push(args),
    }),
  };
}

test('固定提交处理等级 2 和 4，按 39 点券、30 经验、6 金币识别换单', async () => {
  const orders = [row(1), row(2, 39), row(3), row(4, 30)];
  const run = fixture({ orders, options: { autoCommit24: true, noWorkOrder: true } });
  await run.run();
  assert.deepEqual(run.writes, [['NCOrderCancel', { level: 4 }]]);
  assert.equal(run.homeReads, 2);
  orders[3] = row(4, 6, { timestamp: now + 7200 });
  await run.run();
  assert.deepEqual(run.writes, [['NCOrderCancel', { level: 4 }], ['NCOrderCommit', { level: 2 }]]);
  assert.equal(run.homeReads, 4);
  const none = fixture({ orders });
  await none.run();
  assert.deepEqual(none.writes, []);
  orders[3] = row(4, 30);
  const all = fixture({ orders, options: { autoCommit24: true, autoCommitFlyId: '所有订单(不换单)' } });
  await all.run();
  assert.deepEqual(all.writes, [['NCOrderCommit', { level: 4 }]]);
});

test('省级以上使用原始奖励、作物售价和成品点券售价判定品质', () => {
  const picked = (level, type, num, condition, options = {}) => {
    const [order] = parseTransportOrders([row(level, type, { reward: [{ type, num }], condition })]);
    return transportOrderAllowed(order, { ...FARM_DEFAULTS, noWorkOrder: true, ...options }, account);
  };
  assert.equal(picked(6, 39, 2105, [fruit(1, 15)]), true);
  assert.equal(picked(6, 39, 2104, [fruit(1, 15)]), false);
  assert.equal(picked(6, 39, 1503, [fruit(1, 10)]), true);
  assert.equal(picked(6, 39, 1502, [fruit(1, 10)]), false);
  assert.equal(picked(8, 39, 4300, [product(7, 30)]), true);
  assert.equal(picked(8, 39, 4199, [product(7, 30)]), false);
  assert.equal(picked(7, 6, 1, [product(7, 30)], { autoCommitFlyId: '金币订单' }), true);
  assert.equal(picked(7, 30, 10000, [product(7, 29)], { autoCommitFlyId: '经验订单' }), false);
  assert.equal(picked(5, 39, 1, [fruit(1, 100)]), true);
});

test('加工坊备货共用奖励、品质、农场等级及未开放加工坊判断', () => {
  const orders = [row(1, 39, { condition: [product(7, 3)] }), row(2, 39, { condition: [product(8, 4)] }),
    row(3, 39, { condition: [product(9, 2)] }), row(4, 6, { condition: [product(6, 2)] })];
  assert.deepEqual([...workshopOrderRequirements(orders, FARM_DEFAULTS, account)], [[7, 3]]);
  assert.deepEqual([...workshopOrderRequirements(orders, FARM_DEFAULTS, { ...account, workshopLocked: true })], []);
  const all = workshopOrderRequirements(orders, { ...FARM_DEFAULTS, autoCommitFlyId: '所有订单(不换单)' }, account);
  assert.deepEqual([...all.keys()], [6, 9, 8, 7]);
});

test('农场和加工坊仅用正等级限制订单，未开放标志可独立拒绝成品', () => {
  const [order] = parseTransportOrders([row(1, 39, { condition: [fruit(42, 1), product(8, 2)] })]);
  for (const level of [undefined, 0, -1]) {
    const unknown = { ...account, farmLevel: level, workshopLevel: level };
    assert.equal(transportOrderAllowed(order, FARM_DEFAULTS, unknown), true);
    assert.equal(transportOrderAllowed(order, FARM_DEFAULTS, { ...unknown, workshopLocked: true }), false);
  }
  assert.equal(transportOrderAllowed(order, FARM_DEFAULTS, { ...account, farmLevel: 21, workshopLevel: 2 }), false);
  assert.equal(transportOrderAllowed(order, FARM_DEFAULTS, { ...account, farmLevel: 20, workshopLevel: 3 }), false);
});

test('加工库存候选按原版 orderCfg 识别洲际配方并使用为洲际订单备货开关', () => {
  const xml = readFileSync(new URL('../../../xml/other.xml', import.meta.url), 'utf8');
  const recipe = parseOtherXml(xml).recipes.get(53);
  assert.equal(recipe?.orderLevel, 8);
  assert.equal(workshopRecipeOrderLevelAllowed(recipe, 7, false), false);
  assert.equal(workshopRecipeOrderLevelAllowed(recipe, 7, true), true);
  assert.equal(workshopRecipeOrderLevelAllowed(recipe, 8, false), true);
});

test('提交前核对两组果实剩余量及重复需求，为已启用的高级订单保留原料', async () => {
  const orders = [row(1), row(2, 39, { condition: [fruit(7, 2), fruit(7, 2)] }),
    row(3), row(4, 39, { timestamp: now + 7200, condition: [fruit(7, 2)] })];
  const reserved = fixture({ orders, options: { autoCommit24: true }, purchased: [{ cId: 7, amount: 5 }] });
  await reserved.run();
  assert.deepEqual(reserved.writes, []);
  const enough = fixture({ orders, options: { autoCommit24: true }, purchased: [{ cId: 7, amount: 6 }] });
  await enough.run();
  assert.deepEqual(enough.writes, [['NCOrderCommit', { level: 2 }]]);
});

test('自动刷新卡确认后先用本地缩短的交单时间，再按原版顺序回读', async () => {
  const orders = [row(1, 39, { timestamp: now + 7000, condition: [product(7, 2)] })];
  const run = fixture({ orders, options: { autoCommit1: true, autoUseFlyTool: true }, products: new Map([[7, 2]]),
    freeCDTimes: 2, handleWrite(name) {
      if (name === 'NCOrderFreeCD') orders[0] = { ...orders[0], timestamp: now - 10 };
      return reply();
    } });
  await run.run();
  assert.deepEqual(run.writes, [['NCOrderFreeCD', { level: 1, num: 2 }], ['NCOrderCommit', { level: 1 }]]);
  assert.deepEqual(run.requests, ['home', 'NCOrderFreeCD', 'NCOrderCommit', 'fruits', 'purchased', 'home']);
  const unknown = fixture({ orders, options: { autoCommit1: true }, products: new Map([[7, 2]]), handleWrite: () => failure });
  assert.equal(await unknown.run(), failure);
  assert.deepEqual(unknown.writes, [['NCOrderCommit', { level: 1 }]]);
  assert.deepEqual(unknown.requests, ['home', 'NCOrderCommit', 'fruits', 'purchased', 'home']);
});

test('交单和换单的明确拒绝各自回读后结束本轮，拒绝不计成功', async () => {
  const orders = [row(1), row(2), row(3), row(4)];
  const options = { autoCommit24: true, autoCommitFlyId: '所有订单(不换单)' };
  for (const result of [reply(), rejected]) {
    const commit = fixture({ orders, options, handleWrite: () => result,
      refreshProducts: async () => { commit.requests.push('products'); return { rows: [] }; } });
    await commit.run();
    assert.deepEqual(commit.writes, [['NCOrderCommit', { level: 4 }]]);
    assert.deepEqual(commit.requests.slice(3), ['NCOrderCommit', 'fruits', 'purchased', 'products', 'home']);
    assert.deepEqual(commit.actions, result.ok ? [['commit', 4]] : []);
  }

  const cancel = fixture({ orders: [row(1), row(2), row(3), row(4, 30)], options: { autoCommit24: true },
    handleWrite: () => rejected });
  await cancel.run();
  assert.deepEqual(cancel.writes, [['NCOrderCancel', { level: 4 }]]);
  assert.deepEqual(cancel.requests.slice(3), ['NCOrderCancel', 'home']);
  assert.deepEqual(cancel.actions, []);
});

test('刷新卡被明确拒绝会先回读再检查下一笔，未知结果会结束本轮', async () => {
  const orders = [row(1), row(2), row(3), row(4, 39, { timestamp: now + 7000 })];
  const options = { autoCommit24: true, autoUseFlyTool: true };
  const run = fixture({ orders, options, freeCDTimes: 2, handleWrite: name => name === 'NCOrderFreeCD' ? rejected : reply() });
  await run.run();
  assert.deepEqual(run.writes, [['NCOrderFreeCD', { level: 4, num: 2 }], ['NCOrderCommit', { level: 2 }]]);
  assert.deepEqual(run.requests.slice(3), ['NCOrderFreeCD', 'home', 'NCOrderCommit', 'fruits', 'purchased', 'home']);
  const unknown = fixture({ orders, options, freeCDTimes: 2, handleWrite: () => failure });
  assert.equal(await unknown.run(), failure);
  assert.deepEqual(unknown.requests.slice(3), ['NCOrderFreeCD', 'home']);
});

test('自动交单未确认后只读回仓库和新首页，首页失败时不复用旧齐备记录', async () => {
  const initial = reply({ info: [row(1, 39, { condition: [product(7, 1)] })] });
  const orderDemand = new TransportOrderDemandCache();
  const requests = [];
  const result = await runTransportOrders({
    cgi: {
      async getOrderIndex() { requests.push('home'); return requests.length === 1 ? initial : failure; },
      async getUserCrop(_, buyway) { requests.push(buyway ? 'purchased' : 'fruits'); return reply({ crop: [] }); },
      async callNCOnce(action) { requests.push(action); return failure; },
    },
    options: { ...FARM_DEFAULTS, autoCommit1: true }, account, orderDemand, now: () => now,
    products: new Map([[7, 1]]),
    refreshProducts: async sellExcess => { requests.push(['products', sellExcess]); return { rows: [] }; },
    onAction: () => assert.fail('结果未确认时不记录交单成功'),
  });
  assert.equal(result, failure);
  assert.deepEqual(requests, ['home', 'NCOrderCommit', 'fruits', 'purchased', ['products', false], 'home']);
  assert.equal(orderDemand.home, undefined);
  assert.equal(orderDemand.readySlots(initial), undefined);
});

test('后台等待果实库存时若订单首页被替换，不提交旧订单', async () => {
  const first = reply({ info: [row(1)] });
  const replacement = reply({ info: [row(1, 39, { condition: [fruit(2, 1)] })] });
  const orderDemand = new TransportOrderDemandCache();
  const started = Promise.withResolvers();
  const fruitPage = Promise.withResolvers();
  const run = runTransportOrders({
    cgi: {
      async getOrderIndex() { return first; },
      async getUserCrop(_, buyway) {
        if (buyway) return reply({ crop: [] });
        started.resolve();
        return fruitPage.promise;
      },
      async callNCOnce() { assert.fail('旧订单已失效'); },
    },
    orderDemand, options: { ...FARM_DEFAULTS, autoCommit1: true }, account, now: () => now, onAction() {},
  });
  await started.promise;
  await orderDemand.read({ getOrderIndex: async () => replacement });
  fruitPage.resolve(reply({ crop: [{ cId: 1, amount: 99 }] }));
  await run;
  assert.equal(orderDemand.home, replacement);
});

test('非正常回包不确认刷新，长整数拒绝仍按明确回包处理', async () => {
  for (const result of [
    { ...reply(), httpStatus: 201 }, reply({ errorType: 'timeOut' }), reply({ ecode: '-$2710' }),
  ]) {
    assert.equal(transportWriteResult(result), undefined);
    const stale = fixture({ orders: [row(1, 30)], options: { autoCommit1: true }, handleWrite: () => result });
    assert.equal(await stale.run(), result);
    assert.deepEqual(stale.requests, ['home', 'NCOrderCancel', 'home']);
    assert.deepEqual(stale.actions, []);
  }
  assert.equal(transportWriteResult({ ok: false, data: { ecode: '-9007199254740993' } }), 'rejected');
});

test('运输机活动读取 happyweekendAct 的第 4 项，活动期换单可使用付费卡', async () => {
  const xml = '<happyweekendAct type="json"><![CDATA[{"happyweekendAct":[{"id":4,"start":"2023-11-15 01:00:00","end":"2023-11-15 11:00:00"}]}]]></happyweekendAct>';
  const event = parseOtherXml(xml).transportRefreshEvent;
  assert.ok(event.startSec < now && now < event.endSec);
  const eventOption = {
    orders: [row(1, 30, { canRefreshTime: now + 7200 })], freeCDTimes: 1, CDTool: 2,
    options: { autoCommit1: true, autoFreshFlyEdt: '用免费刷新卡加速' },
  };
  const normal = fixture(eventOption);
  await normal.run();
  assert.deepEqual(normal.writes, [['NCOrderFreeCD', { level: 1, num: 1 }]]);
  const active = fixture({ ...eventOption, refreshEventActive: (ts) => ts > event.startSec && ts < event.endSec });
  await active.run();
  assert.deepEqual(active.writes, [['NCOrderFreeCD', { level: 1, num: 2 }]]);
});
test('加工坊保留原版订单倒序，已满足的产物不会占用同配方后续缺口的优先级', () => {
  const order = (level, id, num) => ({ level, reward: [{ type: 39, num: 400 }], condition: [{ type: 81, itemid: id, num }] });
  const orders = [order(1, 7, 3), order(2, 8, 2), order(3, 7, 1)];
  const options = { ...FARM_DEFAULTS, autoCommitFlyId: '所有订单(不换单)' };
  const fixtures = { ...account, gamedata: { ...account.gamedata, recipe: () => ({ level: 1 }) } };
  assert.deepEqual([...workshopOrderRequirements(orders, options, fixtures, new Map([[7, 1]]))], [[8, 2], [7, 3]]);
});

test('备货时同一成品按各单库存缺口判断，跨出已加载档数的订单受洲际备货开关控制', () => {
  const orders = [row(1, 39, { condition: [product(7, 2)] }), row(8, 39, { condition: [product(8, 4), product(7, 5)] })];
  const stock = new Map([[7, 2]]);
  const options = { ...FARM_DEFAULTS, autoCommitFlyId: '所有订单(不换单)' };
  assert.deepEqual([...workshopOrderRequirements(orders, { ...options, forZjOrder: false }, account, stock)], []);
  assert.deepEqual([...workshopOrderRequirements(orders, { ...options, forZjOrder: true }, account, stock)], [[8, 4], [7, 5]]);
});
