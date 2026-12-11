import assert from 'node:assert/strict';
import { test } from 'node:test';
import { CgiClient } from '../src/qq/cgi.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const unavailable = { ok: false, message: 'fixture skipped' };
const storedFruits = { ok: true, data: { crop: [{ cId: 40, amount: '3', type: 1 }] } };
const purchasedFruits = { ok: true, data: { crop: [{ cId: 40, amount: '2' }] } };
const storedProducts = { ok: true, data: { ecode: 0, product: [{ id: 55, num: '6' }] } };
const orders = {
  ok: true,
  data: { ecode: 0, info: [{ level: 8, status: 0, timestamp: 2, condition: [{ type: 5, itemid: 40, num: 2 }], reward: [{ type: 39, num: 23 }] }] },
};
const preflight = { ok: true, data: { ecode: 0, info: [null, { level: 6, timestamp: 1, condition: [], reward: [{ type: 39, num: 9 }] }] } };
const submitCall = ['NCOrderCommit', { level: 2 }];
const sequence = [['NCOrderHome'], submitCall, ['GetStorage', false], ['GetStorage', false, 1], ['NCMyWorkList', false], ['NCOrderHome']];

function fixture(options = {}) {
  const calls = [];
  let readSelection = false;
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    userAction() {},
    noteAction() {},
    log() {},
    handleAuthExpired() { this.status.authExpired = true; },
    session: { loggedIn: true, qq: '987650001', uId: '79901', now: () => 1000 },
    status: { authExpired: false, farm: { orders: [], deepSea: { orders: [] } } },
    gamedata: {
      crop: () => ({ name: '样本果实', sellPrice: 1, level: 1 }),
      cropShopTags: () => ({ order: false, work: false }),
      recipe: () => ({ name: '样本成品', sellPrice: 2, level: 1 }),
    },
    cachedStorage: new Map(),
    wishQueue: Promise.resolve(),
    farmEngine: new FarmEngine(),
    farm: { autoSaleRecipe: options.autoSaleRecipe ?? false, workStockTarget: 3 },
    workGate: () => (domain) => domain === 'farm' && Boolean(options.farmWorking),
    cgi: new Proxy({
      async callNCOnce(...args) {
        calls.push(args);
        return options.commit ?? { ok: true, message: 'ok', data: { ecode: 0 } };
      },
      async getUserCrop(bypass, buyway) {
        calls.push(['GetStorage', bypass, ...(buyway ? [buyway] : [])]);
        if (buyway) return options.purchased ? options.purchased() : purchasedFruits;
        return options.fruits ? options.fruits() : storedFruits;
      },
      async getWorkProductList(bypass) {
        calls.push(['NCMyWorkList', bypass]);
        return typeof options.products === 'function' ? options.products() : options.products ?? storedProducts;
      },
      async getOrderIndex() {
        calls.push(['NCOrderHome']);
        if (readSelection) { readSelection = false; return options.preflight ?? preflight; }
        return options.readOrders ? options.readOrders() : orders;
      },
      async callNC(name, params) {
        if (name === 'NCWorkSale') {
          calls.push([name, params]);
          return options.sale ? options.sale(params) : { ok: true, data: { code: 1, num: params.num } };
        }
        if (name === 'NCOrderCancel') calls.push([name, params]);
        return unavailable;
      },
    }, { get: (target, key) => target[key] ?? (async () => unavailable) }),
  });
  return {
    worker, calls,
    submit: () => {
      readSelection = true;
      return worker.executePopupAction('提交订单', 'farm', { targetId: 2, menu: 'OrderMenu' });
    },
  };
}

test('运输机提交后顺序更新果实、成品与订单，查询沿用冷却', async () => {
  const { worker, calls, submit } = fixture();
  assert.deepEqual(await submit(), { ok: true, message: '运输机订单已提交' });
  assert.deepEqual(calls, sequence);
  assert.equal(worker.cachedStorage.get('crop')[0].num, 3);
  assert.equal(worker.cachedStorage.get('crop')[1].num, 2);
  assert.equal(worker.cachedStorage.get('crop')[1].buyway, 1);
  assert.equal(worker.cachedStorage.get('made')[0].num, 6);
  assert.deepEqual(worker.status.farm.orders.map(({ idx, level, status, needs, reward }) => ({ idx, level, status, needs, reward })), [
    { idx: 1, level: 8, status: '冷却中', needs: '样本果实×2', reward: '点券+23(+0)' },
  ]);
});

test('手动提交前合计重复果实需求，两分区同种果实取首条正库存', async () => {
  const row = { ...preflight.data.info[1], condition: [{ type: 5, itemid: 40, num: 2 }, { type: 5, itemid: 40, num: 2 }] };
  const order = { ok: true, data: { ...preflight.data, info: [null, row] } };
  const short = fixture({ preflight: order });
  assert.match((await short.submit()).message, /货物不足/);
  assert.deepEqual(short.calls.map(([action]) => action), ['NCOrderHome', 'GetStorage', 'GetStorage']);
  assert.equal(short.worker.status.farm.orders[0].goodsReady, false);

  const purchasedOnly = fixture({
    preflight: order,
    fruits: () => ({ ok: true, data: { crop: [{ cId: 40, amount: '0' }] } }),
    purchased: () => ({ ok: true, data: { crop: [{ cId: 40, amount: '4' }] } }),
  });
  assert.equal((await purchasedOnly.submit()).ok, true);
  assert.deepEqual(purchasedOnly.calls.map(([action]) => action).slice(0, 4), ['NCOrderHome', 'GetStorage', 'GetStorage', 'NCOrderCommit']);
});

test('仓库失联时提示库存未确认，成品同编号按原版逐条比较', async () => {
  const row = { ...preflight.data.info[1], condition: [{ type: 81, itemid: 55, num: 5 }, { type: 81, itemid: 55, num: 6 }] };
  const pre = { ok: true, data: { ...preflight.data, info: [null, row] } };
  const unknown = fixture({ preflight: pre, products: { ok: false, message: '成品仓库暂不可用' } });
  assert.match((await unknown.submit()).message, /库存未确认/);
  assert.deepEqual(unknown.calls, [['NCOrderHome'], ['NCMyWorkList', false]]);
  assert.equal(unknown.worker.status.farm.orders[0].goodsReady, undefined);

  const enough = fixture({ preflight: pre });
  assert.equal((await enough.submit()).ok, true);
  assert.deepEqual(enough.calls.slice(0, 3), [['NCOrderHome'], ['NCMyWorkList', false], submitCall]);
});

test('加工成品首行数量为原版未找到标记时，仓库保留原值，运输订单按零判断', async () => {
  const row = { ...preflight.data.info[1], condition: [{ type: 81, itemid: 55, num: 1 }] };
  for (const [quantity, ready] of [[2147483647, false], [2147483646, true]]) {
    const run = fixture({
      preflight: { ok: true, data: { ecode: 0, info: [null, row] } },
      products: { ok: true, data: { ecode: 0, product: [{ id: 55, num: quantity }, { id: 55, num: 9 }] } },
    });
    await run.submit();
    assert.equal(run.calls.some(([action]) => action === 'NCOrderCommit'), ready);
    const view = await run.worker.storageData('made', false);
    assert.deepEqual(view.items.map(item => item.num), [quantity, 9]);
  }
});

test('运输机、仓库和秘方共用原版自动出售后的缓存，拒绝回包保留业务提示', async () => {
  const products = { ok: true, data: { ecode: 0, product: [{ id: 55, num: 6 }, { id: 56, num: 12, isLock: '1' }, { id: 57, num: 3 }] } };
  const nextOrder = { ...orders.data.info[0], condition: [{ type: 81, itemid: 56, num: 4 }] };
  const running = fixture({ autoSaleRecipe: true, farmWorking: true, products,
    readOrders: () => ({ ok: true, data: { ecode: 0, info: [nextOrder] } }),
    sale: ({ id, num }) => id === 56 ? { ok: true, data: { code: -1 }, message: '库存已锁定' } : { ok: true, data: { code: 1, num } } });
  await running.worker.storageData('made');
  assert.deepEqual(running.calls.splice(0), [['NCMyWorkList', true]]);
  assert.match((await running.submit()).message, /运输机订单已提交.*成品 #56 出售被拒绝/);
  assert.deepEqual(running.calls, [...sequence.slice(0, 5), ['NCWorkSale', { id: 55, num: 3 }], ['NCWorkSale', { id: 56, num: 9 }], sequence[5]]);
  assert.equal(running.worker.status.farm.orders[0].goodsReady, false);
  running.calls.length = 0;
  const warehouse = await running.worker.storageData('made');
  assert.deepEqual(warehouse.items.map(({ id, num }) => [id, num]), [[55, 3], [56, 3], [57, 3]]);
  assert.deepEqual(running.calls, []);

  running.worker.cgi.getWorkIndex = async () => ({ ok: true, data: { ecode: 0, level: 2, recipeList: [56] } });
  running.worker.cgi.getFarmIndex = async () => ({ ok: true, data: { code: 1, user: { coupon: 20 } } });
  running.worker.gamedata.workRecipes = () => [{ id: 56, level: 1, name: '样本成品', sellPrice: 2, workSeconds: 60 }];
  const recipes = await running.worker.workshopRecipes();
  assert.equal(recipes.rows[0].stock, 3);
  assert.deepEqual(running.calls, [['GetStorage', undefined], ['GetStorage', false, 1]]);
  running.calls.length = 0;
  const refreshedRecipes = await running.worker.workshopRecipes(true);
  assert.equal(refreshedRecipes.rows[0].stock, 12);
  assert.deepEqual(running.calls, [['GetStorage', undefined], ['GetStorage', false, 1], ['NCMyWorkList', false]]);

  for (const options of [{ autoSaleRecipe: true, farmWorking: false }, { autoSaleRecipe: false, farmWorking: true }]) {
    const disabled = fixture({ ...options, products });
    await disabled.submit();
    assert.deepEqual(disabled.calls, sequence);
  }
});

test('加工成品仓库明确刷新只在工作中且配置自动售出时处理超额库存', async () => {
  const products = { ok: true, data: { ecode: 0, product: [{ id: 55, num: 6, name: '回包别名' }, { id: 56, num: 0 }] } };
  for (const [autoSaleRecipe, farmWorking] of [[true, true], [true, false], [false, true]]) {
    const { worker, calls } = fixture({ products, autoSaleRecipe, farmWorking });
    const read = await worker.storageData('made');
    assert.deepEqual(read.items.map(({ name, num }) => [name, num]), [['样本成品', 6], ['样本成品', 0]]);
    assert.deepEqual(calls.splice(0), [['NCMyWorkList', true]]);
    const refresh = await worker.refreshWorkshopStorage();
    const sells = autoSaleRecipe && farmWorking;
    assert.deepEqual(calls, [['NCMyWorkList', true], ...(sells ? [['NCWorkSale', { id: 55, num: 3 }]] : [])]);
    assert.deepEqual(refresh.items.map(({ num }) => num), [sells ? 3 : 6, 0]);
  }
});

test('自动出售的部分成交按请求量更新缓存，未决结果等库存变化后再卖', async () => {
  let productCount = 6;
  let writes = 0;
  const { worker, calls, submit } = fixture({
    autoSaleRecipe: true, farmWorking: true,
    products: () => ({ ok: true, data: { ecode: 0, product: [{ id: 55, num: productCount }] } }),
    sale: () => ++writes === 2 ? { ok: false, data: null, message: '超时' } : { ok: true, data: { code: 1, num: 1 } },
  });
  assert.match((await submit()).message, /已提交.*已确认出售 1\/3/);
  assert.equal(worker.cachedStorage.get('made')[0].num, 3);
  productCount = 5;
  assert.match((await submit()).message, /已提交.*出售结果未确认/);
  assert.equal(worker.cachedStorage.get('made')[0].num, 5);
  assert.match((await submit()).message, /上一笔出售仍待库存确认/);
  assert.equal(writes, 2);
  productCount = 4;
  assert.equal((await submit()).ok, true);
  assert.equal(writes, 3);
  assert.equal(calls.at(-1)[0], 'NCOrderHome');
});

test('售出回包后重读库存目标，剩余成品使用更新后的自动出售设置', async () => {
  const scenarios = [
    { target: 4, enabled: true, stock: [4, 4], next: [{ id: 56, num: 2 }] },
    { target: 1, enabled: false, stock: [1, 6], next: [] },
    { target: 9, enabled: true, stock: [6, 6], next: [] },
  ];
  for (const { target, enabled, stock, next } of scenarios) {
    const sent = Promise.withResolvers();
    const response = Promise.withResolvers();
    const { worker, calls, submit } = fixture({
      autoSaleRecipe: true, farmWorking: true,
      products: { ok: true, data: { ecode: 0, product: [{ id: 55, num: 6 }, { id: 56, num: 6 }] } },
      sale({ id, num }) {
        if (id !== 55) return { ok: true, data: { code: 1, num } };
        sent.resolve();
        return response.promise;
      },
    });
    const result = submit();
    await sent.promise;
    assert.deepEqual(calls.at(-1), ['NCWorkSale', { id: 55, num: 3 }]);
    worker.farm = { ...worker.farm, workStockTarget: target, autoSaleRecipe: enabled };
    response.resolve({ ok: true, data: { code: 1, num: 1 } });
    assert.match((await result).message, /已确认出售 1\/3/);
    assert.deepEqual(calls.filter(([name]) => name === 'NCWorkSale').map(([, params]) => params), [{ id: 55, num: 3 }, ...next]);
    assert.deepEqual(worker.cachedStorage.get('made').map(({ num }) => num), stock);
  }
});

test('自动出售遇到有效对象缺结果码时更新库存并继续，成交仍只计入有数量的确认回包', async () => {
  const { worker, calls } = fixture({
    autoSaleRecipe: true, farmWorking: true,
    products: { ok: true, data: { ecode: 0, product: [{ id: 55, num: 6 }, { id: 56, num: 6 }, { id: 57, num: 6 }] } },
    sale({ id }) {
      if (id === 55) return { ok: true, data: { ecode: 0 } };
      if (id === 56) return { ok: true, data: { code: 1 } };
      return { ok: true, data: { code: 1, num: 3 } };
    },
  });
  const stock = await worker.farmEngine.workshopStock.read(worker.cgi, false, worker.workshopAutoSale());
  assert.equal(stock.uncertain, false);
  assert.deepEqual(stock.rows.map(({ id, quantity }) => [id, quantity]), [[55, 3], [56, 3], [57, 3]]);
  assert.deepEqual(stock.sold, [{ id: 57, quantity: 3 }]);
  assert.deepEqual(stock.errors, ['成品 #55 的回包未确认成交数量', '成品 #56 的回包未确认成交数量']);
  assert.deepEqual(calls.slice(1), [55, 56, 57].map(id => ['NCWorkSale', { id, num: 3 }]));
});

test('后台加工与运输回读串行读取库存，旧库存不会引发第二笔出售', async () => {
  const { promise: selling, resolve: started } = Promise.withResolvers();
  const { promise: blocked, resolve: resume } = Promise.withResolvers();
  let stock = 6;
  const { worker, calls, submit } = fixture({
    autoSaleRecipe: true, farmWorking: true,
    products: () => ({ ok: true, data: { ecode: 0, product: [{ id: 55, num: stock }] } }),
    sale: async ({ num }) => { started(); await blocked; stock -= num; return { ok: true, data: { code: 1, num } }; },
  });
  const schedulerRead = worker.farmEngine.workshopStock.read(worker.cgi, false, { requestTarget: () => 3, stockTarget: () => 3 });
  await selling;
  const menu = submit();
  await Promise.resolve();
  assert.equal(calls.filter(([action]) => action === 'NCMyWorkList').length, 1);
  resume();
  await Promise.all([schedulerRead, menu]);
  assert.equal(calls.filter(([action]) => action === 'NCMyWorkList').length, 2);
  assert.equal(calls.filter(([action]) => action === 'NCWorkSale').length, 1);
  assert.equal(worker.cachedStorage.get('made')[0].num, 3);
});

test('等待请求节拍期间停工或修改库存目标会取消旧的出售请求', async () => {
  for (const newTarget of [undefined, 4]) {
    const { promise: paced, resolve: started } = Promise.withResolvers();
    const { promise: releasePace, resolve: resume } = Promise.withResolvers();
    let target = 3;
    const requests = [];
    const cgi = new CgiClient({
      now: () => 1000,
      gtk: () => '',
      async fetch(url) {
        requests.push(url);
        throw new Error('出售不应发出');
      },
    });
    cgi.getWorkProductList = async () => storedProducts;
    cgi.setPacing(true);
    cgi.takeDesktopWire = async () => {
      started();
      await releasePace;
      return () => {};
    };
    const result = new FarmEngine().workshopStock.read(cgi, false, { requestTarget: () => target, stockTarget: () => target ?? 3 });
    await paced;
    target = newTarget;
    resume();
    const snapshot = await result;
    assert.equal(requests.length, 0);
    assert.deepEqual(snapshot.sold, []);
    assert.equal(snapshot.rows[0].quantity, 6);
  }
});

test('提交或回读失败各自保留结果，缺少有效选中订单时不刷新', async () => {
  const rejected = fixture({ commit: { ok: false, message: '条件不足' } });
  assert.deepEqual(await rejected.submit(), { ok: false, message: '条件不足' });
  assert.deepEqual(rejected.calls, sequence);

  const partial = fixture({
    fruits: async () => { throw new Error('timeout'); },
    products: { ok: false, message: '成品读取超时' },
    readOrders: async () => ({ ok: true, data: { ecode: 0 } }),
  });
  const result = await partial.submit();
  assert.equal(result.ok, true);
  assert.match(result.message, /已提交.*未取得响应.*成品读取超时.*响应缺少订单列表/);
  assert.deepEqual(partial.calls, [...sequence.slice(0, 3), ...sequence.slice(4)]);
  assert.deepEqual(partial.worker.status.farm.orders.map(({ idx }) => idx), [2]);
  partial.calls.length = 0;
  await partial.worker.executePopupAction('刷新订单', 'farm', { targetId: 4, menu: 'OrderMenu' });
  assert.deepEqual(partial.calls, [['NCOrderHome']]);
});

test('提交阶段或读取阶段的授权失效会停止后续回读', async () => {
  const expiredReply = { ok: false, authExpired: true, message: '授权失效' };
  const expiredSubmit = fixture({ commit: expiredReply });
  assert.equal((await expiredSubmit.submit()).ok, false);
  assert.deepEqual(expiredSubmit.calls, sequence.slice(0, 2));
  assert.equal(expiredSubmit.worker.status.authExpired, true);
  const expiredRead = fixture({ fruits: async () => expiredReply });
  const result = await expiredRead.submit();
  assert.equal(result.ok, true);
  assert.match(result.message, /已提交.*授权失效/);
  assert.deepEqual(expiredRead.calls, sequence.slice(0, 3));
  assert.equal(expiredRead.worker.status.authExpired, true);

  const expiredPurchased = fixture({ purchased: async () => expiredReply });
  const resultWithBase = await expiredPurchased.submit();
  assert.equal(resultWithBase.ok, true);
  assert.match(resultWithBase.message, /读取购入果实失败.*授权失效/);
  assert.deepEqual(expiredPurchased.calls, sequence.slice(0, 4));
  assert.equal(expiredPurchased.worker.cachedStorage.get('crop')[0].num, 3);
  assert.equal(expiredPurchased.worker.status.authExpired, true);
});

test('购入果实分区暂时失败时保留最近一次确认的数量，并继续回读订单', async () => {
  let read = 0;
  const { worker, calls, submit } = fixture({
    purchased: async () => read++ === 0 ? purchasedFruits : { ok: false, message: '分区暂不可用' },
  });
  await submit();
  const result = await submit();
  assert.equal(result.ok, true);
  assert.match(result.message, /读取购入果实失败.*分区暂不可用/);
  assert.deepEqual(calls, [...sequence, ...sequence]);
  assert.equal(worker.cachedStorage.get('crop').find(({ buyway }) => buyway === 1).num, 2);
});

test('真实仓库 CGI 查询参数只在购买分区加入 buyway=1', async () => {
  const requests = [];
  const client = new CgiClient({
    now: () => 1000,
    gtk: () => '',
    async fetch(url, init) {
      requests.push([new URL(url), new URLSearchParams(init.body)]);
      return { ok: true, status: 200, text: async () => '{"ecode":0,"crop":[]}' };
    },
  });
  await client.getUserCrop(false);
  await client.getUserCrop(false, 1);
  assert.deepEqual(requests.map(([url, form]) => [url.pathname, url.searchParams.get('f'), form.get('buyway')]), [
    ['/cgi-bin/cgi_farm_getusercrop', '1', null],
    ['/cgi-bin/cgi_farm_getusercrop', '1', '1'],
  ]);
});

test('后台同步先发出的旧订单响应不会覆盖手动提交后的新状态', async () => {
  const { promise: backgroundReached, resolve: reached } = Promise.withResolvers();
  const { promise: backgroundResponse, resolve: release } = Promise.withResolvers();
  let count = 0;
  const { worker, submit } = fixture({
    readOrders: async () => {
      if (++count === 1) {
        reached();
        return backgroundResponse;
      }
      return orders;
    },
  });
  worker.status.farm.magicPool = { heroes: [] };
  Object.assign(worker, {
    ranchAuthRevision: 1, farmHomeRequestId: 0, farmHomeAppliedId: 0,
    farmNowSec: () => 1,
    refreshTimeLandHome: async () => {},
    refreshWishHome: async () => null,
    refreshStallHome: async () => null,
    readMagicPoolHome: async () => undefined,
    readMagicTowerHome: async () => undefined,
    withDeepSea: async (fn) => fn(),
    refreshDeepSeaHome: async () => {},
    hydrateHiveData() {},
    hydrateEssenceData() {},
    rememberEssenceHistory() {},
    isDesktopSeedLocked: () => false,
    hiveCouponWallet: () => undefined,
    refreshHiveWallet: async () => undefined,
  });
  const background = worker.refreshFarmData();
  await backgroundReached;
  assert.equal((await submit()).ok, true);
  release({ ok: true, data: { ecode: 0, info: [{ level: 1, status: 0 }] } });
  assert.equal(await background, true);
  assert.equal(worker.status.farm.orders[0].level, 8);
});

test('运输机提交没有取得应答时不会发第二次写请求', async () => {
  const { worker, submit } = fixture();
  const attempts = [];
  const client = new CgiClient({
    now: () => 1000,
    gtk: () => '',
    async fetch(url, init) {
      attempts.push({ url, body: new URLSearchParams(init.body) });
      throw new Error('timeout');
    },
  });
  worker.cgi.callNCOnce = client.callNCOnce.bind(client);
  const result = await submit();
  assert.equal(result.ok, false);
  assert.equal(attempts.length, 1);
  assert.equal(attempts[0].body.get('level'), '2');
  assert.equal(attempts[0].body.has('uIdx'), false);
  assert.equal(worker.status.farm.orders.length, 1);
});
