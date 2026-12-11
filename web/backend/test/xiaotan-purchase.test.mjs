import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { FARM_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { GameData, parseOtherXml } from '../src/qq/gamedata.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { StallPurchases, stallPurchaseFruitRows } from '../src/workers/modules/xiaotan.ts';
import { transportFruitInventory } from '../src/workers/modules/transportOrders.ts';

const success = (data = {}) => ({ ok: true, raw: '', message: 'ok', data: { ecode: 0, ...data } });
const refused = (data = {}) => ({ ok: false, raw: '', message: '失败', data: { ecode: -1, ...data } });
const crop = (cId, amount) => ({ cId, amount });
const offer = (id, { count = 42, level = 1, currency = 1, status = 1, index = 88 } = {}) => ({
  status, level, shelf: index, saleInfo: { saleItemid: id, saleItemNum: count, saleMoneyType: currency, salePerPrice: 3 },
});
const a = '88200000000000001';
const b = '88200000000000002';
const c = '88200000000000003';
const friend = { uin: '1000123', uId: '90000000000000004' };
const friendB = { uin: '1000124', uId: '90000000000000005' };
const friendC = { uin: '1000125', uId: '90000000000000006' };
const recipe = { id: 89, name: '测试配方', level: 1, materials: [{ id: 32, count: 25 }], buyCoupon: 50, sellPrice: 4, workSeconds: 120 };
const order = (itemid, num, type = 5) => ({ itemid, num, type });

function fixture(overrides = {}) {
  let now = 100_000;
  let purchases = 0;
  let friendReads = 0;
  const calls = [];
  const ownUpdates = [];
  const worker = new StallPurchases();
  const options = { ...FARM_DEFAULTS, buyFromAd: true, ...overrides.options };
  const ownStall = { level: 1, buyFriendTimes: 0, buyStrangerTimes: 0, ...overrides.ownStall };
  const roster = overrides.roster ?? [friend];
  let workshopAccess = overrides.workshopAccess ?? { level: 1, locked: false };
  const ordinary = () => purchases ? overrides.fruitsAfterBuy ?? overrides.fruits ?? [] : overrides.fruits ?? [];
  const purchased = overrides.purchased ?? success({ crop: [] });
  const gamedata = {
    stallPurchaseLimits: (level) => level === 1 ? { stranger: 6, friend: 1 } : undefined,
    stallExperienceTarget: (level) => level > 0 && level <= 10 ? 1100 : undefined,
    crop: (id) => ({ id, level: 1, name: `果实-${id}` }),
    crops: [{ id: 31 }, { id: 32 }], cropShopTags: () => ({ order: true, work: true }),
    orderFruits: (level) => level === 1 ? [31, 32] : [],
    recipe: (id) => id === 89 ? recipe : undefined, workRecipes: () => [recipe],
    ...overrides.gamedata,
  };
  const ctx = {
    options, gamedata, selfUid: '90000000007', selfQq: '900000001', ownStall,
    currentOwnStall: () => ownStall,
    currentFriends: () => {
      friendReads++;
      return roster.map(({ uin, uId }) => ({ qq: uin, uid: uId }));
    },
    currentDemand: () => ({
      orderRows: overrides.orders, products: new Map((overrides.products ?? []).map(({ id, num }) => [id, num])),
      workshopAccess, owned: new Set([89]), farmLevel: overrides.farmLevel ?? 10, coupons: overrides.coupons ?? 90,
    }),
    now: () => now, check: (reply) => !reply.authExpired,
    wait: async (milliseconds) => { calls.push(['wait', milliseconds]); },
    onOwnStall: (value) => { ownUpdates.push(value); Object.assign(ownStall, value); },
    onPurchase: (party) => {
      purchases++;
      const field = party === 'friend' ? 'buyFriendTimes' : 'buyStrangerTimes';
      ownStall[field] = Number(ownStall[field]) + 1;
    },
    log() {},
    cgi: {
      async getFarmFriendList() { return { ok: true, data: roster }; },
      async farmStatusFilter() { return success({ status: {} }); },
      async getXiaotanIndex(qq) { calls.push(['own stall', qq]); return overrides.ownRefresh ?? success(ownStall); },
      async callNC(name, params) {
        calls.push([name, params]);
        if (name === 'NCXTGetADs') return overrides.adReply?.(now) ?? success({ advstimestamp: now, advslist: overrides.ads ?? [{ uin: a }] });
        if (name === 'GetHelp') return overrides.friendStatus ?? success({ xiaotanList: {} });
        const seller = overrides.sellers?.[params.uin];
        return (typeof seller === 'function' ? seller() : seller) ?? success({ shelf: [] });
      },
      async callNCOnce(name, params) {
        calls.push([name, params]);
        return typeof overrides.write === 'function' ? overrides.write(params) : overrides.write ?? success();
      },
      async getUserCrop(_, buyway) {
        calls.push(['fruit stock', buyway]);
        return buyway === 1 ? purchased : success({ crop: ordinary() });
      },
      cachedCropWarehouse() { return purchased.ok ? [ordinary(), purchased.data.crop] : undefined; },
    },
  };
  return { ctx, calls, ownUpdates, friendReads: () => friendReads,
    setWorkshopAccess: (access) => { workshopAccess = access; },
    run: (source = options.buyFromAd ? 'ads' : 'friends') => worker.run(ctx, source),
    advance: (seconds) => { now += seconds; }, writes: () => calls.filter(([name]) => name === 'NCXTBuyGoods').map(([, params]) => params) };
}

test('本地原版 XML 提供分层的果实和两类购买次数', async () => {
  const xml = readFileSync(new URL('../../../xml/other.xml', import.meta.url), 'utf8');
  const data = parseOtherXml(xml);
  assert.deepEqual(data.stallLimits.get(1), { friend: 1, stranger: 6 });
  assert.deepEqual(data.stallLimits.get(10), { friend: 5, stranger: 15 });
  assert.equal(data.stallOrderFruits.size, 8);
  assert.equal(data.stallOrderFruits.get(1)[0], 3);
  const game = new GameData();
  await game.refresh();
  assert.deepEqual(game.stallPurchaseLimits(1), data.stallLimits.get(1));
  assert.deepEqual(game.orderFruits(1), data.stallOrderFruits.get(1));
  const crops = readFileSync(new URL('../../../xml/crop.xml', import.meta.url), 'utf8');
  const start = crops.indexOf('{"crops":');
  const native = JSON.parse(crops.slice(start, crops.indexOf(']]>', start))).crops;
  assert.equal(game.crop(Number(native[0].id)).nativeCatalogIndex, 0);
  assert.equal(game.crop(Number(native[1].id)).nativeCatalogIndex, 1);
});

test('小摊两个选果列表只读订单或加工候选，库存使用仓库中首条有效数量', () => {
  const gamedata = {
    crops: [
      { id: 12, name: '无用途果实', nativeCatalogIndex: 2, level: 20 },
      { id: 33, name: '加工果实', nativeCatalogIndex: 3, level: 2 },
      { id: 31, name: '订单果实', nativeCatalogIndex: 0, level: 20 },
      { id: 32, name: '通用果实', nativeCatalogIndex: 1, level: 99 },
      { id: 34, name: '空库存', nativeCatalogIndex: 4, level: 3 },
    ],
    cropShopTags: (id) => ({ order: [31, 32].includes(id), work: [32, 33, 34].includes(id) }),
  };
  const stock = transportFruitInventory([crop(31, 0), crop(31, '3')], [crop(31, 999), crop(33, '25')]);
  assert.deepEqual(stallPurchaseFruitRows(gamedata, stock).map(({ id, order, work, quantity }) => [id, order, work, quantity]), [
    [31, true, false, 3], [32, true, true, 0], [33, false, true, 25], [34, false, true, 0],
  ]);
  assert.deepEqual(stallPurchaseFruitRows(gamedata).map(({ quantity }) => quantity), [null, null, null, null]);
});

test('广告以卖家货架为准，只购买符合币种和货架等级数量的指定果实', async () => {
  const run = fixture({
    options: { xtAdCrops: '31', buyAdMoneyType: '点券' },
    ads: [{ uin: a, shelf: 30, saleItemid: 99, saleMoneyType: 0 }],
    sellers: { [a]: success({ shelf: [offer(31, { count: 44, level: 4 }), offer(31, { count: 43, level: 4 }), offer(31, { currency: 0 }), offer(31, { status: 2 }), offer(53)] }) },
  });
  assert.equal(await run.run(), true);
  assert.deepEqual(run.calls.slice(0, 2), [['NCXTGetADs', {}], ['NCXTHome', { uin: a, from: 1 }]]);
  assert.deepEqual(run.writes(), [{ shelf: 0, uin: a }]);
});

test('同一卖家在广告出现两次时分别读货架，无成交等三秒后继续', async () => {
  const pages = [success({ shelf: [offer(32)] }), success({ shelf: [offer(31)] })];
  const run = fixture({ options: { xtAdCrops: '31' }, ads: [{ uin: a }, { uin: a }], sellers: { [a]: () => pages.shift() } });
  assert.equal(await run.run(), true);
  assert.deepEqual(run.calls.slice(1), [['NCXTHome', { uin: a, from: 1 }], ['wait', 3000], ['NCXTHome', { uin: a, from: 1 }],
    ['NCXTBuyGoods', { shelf: 0, uin: a }], ['wait', 500], ['fruit stock', undefined], ['fruit stock', 1]]);
});

test('同时投递好友扫描时，后一个任务重新核对已用额度', async () => {
  const { promise: started, resolve: begin } = Promise.withResolvers();
  const { promise: confirmed, resolve: finish } = Promise.withResolvers();
  const run = fixture({
    options: { buyFromFri: true, xtFriendType: '指定好友', xtQqNum: friend.uin },
    sellers: { [friend.uin]: success({ shelf: [offer(31)] }) },
    async write() { begin(); await confirmed; return success(); },
  });
  const jobs = Promise.all([run.run('friends'), run.run('friends')]);
  try {
    const observed = await Promise.race([started.then(() => 'started'), jobs.then(() => 'finished')]);
    assert.equal(observed, 'started');
    assert.deepEqual(run.writes(), [{ shelf: 0, uin: friend.uin }]);
  } finally {
    begin();
    finish();
    await jobs;
  }
  assert.deepEqual(await jobs, [true, true]);
  assert.equal(run.friendReads(), 1);
  assert.deepEqual(run.calls, [['NCXTHome', { uin: friend.uin, from: 0 }],
    ['NCXTBuyGoods', { shelf: 0, uin: friend.uin }], ['wait', 500], ['fruit stock', undefined], ['fruit stock', 1]]);
});

test('好友和陌生人分别按自己的额度、币种和指定果实付款', async () => {
  const run = fixture({
    options: { xtAdCrops: '31', buyFromFri: true, buyFriCropType: '指定', friCrops: '92', buyFriMoneyType: '金币' },
    ownStall: { buyFriendTimes: '0', buyStrangerTimes: 5 },
    ads: [{ uin: friend.uId }, { uin: a }, { uin: b }],
    sellers: {
      [friend.uId]: success({ shelf: [offer(92, { currency: 1 }), offer(92, { currency: 0 }), offer(43, { currency: 0 })] }),
      [a]: success({ shelf: [offer(31), offer(31)] }),
      [b]: success({ shelf: [offer(31)] }),
    },
  });
  assert.equal(await run.run(), true);
  assert.ok(run.calls.some(([name, params]) => name === 'NCXTHome' && params.uin === friend.uId && params.from === 0));
  assert.deepEqual(run.writes(), [{ shelf: 1, uin: friend.uId }, { shelf: 0, uin: a }]);
  assert.ok(!run.calls.some(([name, params]) => name === 'NCXTHome' && params.uin === b));

  const disabled = fixture({ options: { xtAdCrops: '92' }, ads: [{ uin: friend.uId }] });
  await disabled.run();
  assert.ok(!disabled.calls.some(([name]) => name === 'NCXTHome'));

  const direct = fixture({ options: { buyFromAd: false, buyFromFri: true, xtFriendType: '指定好友', xtQqNum: friend.uin },
    sellers: { [friend.uin]: success({ shelf: [offer(13, { count: 2 })] }) } });
  await direct.run();
  assert.deepEqual(direct.writes(), [{ shelf: 0, uin: friend.uin }]);
});

test('任意好友先请求小摊状态，按原版货架等级交换排序并过滤无货、数量不足的货架', async () => {
  const run = fixture({
    options: { buyFromAd: false, buyFromFri: true }, roster: [friend, friendB, friendC],
    friendStatus: success({ xiaotanList: {
      [friend.uin]: { level: 2, flag: 1 }, [friendB.uin]: { level: '2', flag: '1' }, [friendC.uin]: { level: 5, flag: 0 },
    } }),
    sellers: {
      [friend.uin]: success({ shelf: [offer(31)] }), [friendB.uin]: success({ shelf: [offer(88, { level: 4, count: 43 })] }),
      [friendC.uin]: success({ shelf: [offer(29)] }),
    },
  });
  await run.run();
  assert.deepEqual(run.calls, [
    ['GetHelp', { cmd: 1, op: 4, friend_uids: [friend.uId, friendB.uId, friendC.uId].join(','), friend_uins: [friend.uin, friendB.uin, friendC.uin].join(',') }],
    ['NCXTHome', { uin: friendB.uin, from: 0 }], ['wait', 3000], ['NCXTHome', { uin: friend.uin, from: 0 }],
    ['NCXTBuyGoods', { shelf: 0, uin: friend.uin }], ['wait', 500], ['fruit stock', undefined], ['fruit stock', 1],
  ]);

  for (const friendStatus of [refused(), success({ xiaotanList: ['invalid'] })]) {
    const blocked = fixture({ options: { buyFromAd: false, buyFromFri: true }, friendStatus });
    await blocked.run();
    assert.deepEqual(blocked.calls.map(([action]) => action), ['GetHelp']);
  }
});

test('指定好友按填写顺序并允许少量商品，服务端返回生意太火爆了后跳过该好友', async () => {
  const run = fixture({
    options: { buyFromAd: false, buyFromFri: true, xtFriendType: '指定好友', xtQqNum: `${friendB.uin}/${friend.uin}/98765` },
    roster: [friend, friendB],
    sellers: { [friend.uin]: success({ shelf: [offer(31, { count: 5 })] }), [friendB.uin]: success({ shelf: [offer(32, { count: 4 })] }) },
    write: ({ uin }) => uin === friendB.uin ? refused({ direction: '生意太火爆了，请稍后再买' }) : success(),
  });
  await run.run();
  assert.deepEqual(run.writes(), [{ shelf: 0, uin: friendB.uin }]);
  run.advance(599);
  await run.run();
  assert.equal(run.friendReads(), 1);
  run.advance(1);
  await run.run();
  assert.deepEqual(run.calls.filter(([action]) => action === 'NCXTHome'), [
    ['NCXTHome', { uin: friendB.uin, from: 0 }], ['NCXTHome', { uin: friend.uin, from: 0 }],
  ]);
  assert.ok(!run.calls.some(([action]) => action === 'GetHelp'));
  assert.deepEqual(run.writes(), [{ shelf: 0, uin: friendB.uin }, { shelf: 0, uin: friend.uin }]);
});

test('小摊状态请求在实际 CGI 表单中保留原版 op 和两套好友标识', async () => {
  const run = fixture({ options: { buyFromAd: false, buyFromFri: true }, roster: [friend, friendB] });
  const forms = [];
  const cgi = new CgiClient({
    now: () => 100_000_000, gtk: () => '',
    async fetch(url, init) {
      forms.push([new URL(url).pathname, new URLSearchParams(init.body)]);
      return { ok: true, status: 200, text: async () => '{"ecode":0,"xiaotanList":{}}' };
    },
  });
  run.ctx.cgi.callNC = cgi.callNC.bind(cgi);
  await run.run();
  assert.equal(forms.length, 1);
  const [[path, params]] = forms;
  assert.equal(path, '/cgi-bin/cgi_farm_getstatus_filter');
  assert.equal(params.get('cmd'), '1');
  assert.equal(params.get('op'), '4');
  assert.equal(params.get('friend_uids'), `${friend.uId},${friendB.uId}`);
  assert.equal(params.get('friend_uins'), `${friend.uin},${friendB.uin}`);
  assert.equal(params.has('uIdx'), false);
});

test('订单缺料使用有效运输订单，确定购买后重读两组果实库存', async () => {
  const run = fixture({
    options: { xtBuyOrder: true, autoCommit1: true, autoCommitFlyId: '点券订单' },
    ads: [{ uin: a }, { uin: b }, { uin: c }],
    orders: [{ level: 1, status: 0, condition: [order(31, 3), order(31, 5), order(62, 6), order(89, 2, 81)], reward: [{ type: 39 }] },
      { level: 1, status: 1, condition: [order(41, 2)], reward: [{ type: 6 }] },
      { level: 3, status: 0, condition: [order(51, 3)], reward: [{ type: 39 }] }],
    fruits: [crop(31, 5)], purchased: success({ crop: [crop(62, 8)] }), fruitsAfterBuy: [crop(31, 100)],
    sellers: { [a]: success({ shelf: [offer(41), offer(62), offer(31), offer(51)] }), [b]: success({ shelf: [offer(31)] }), [c]: success({ shelf: [offer(32)] }) },
  });
  await run.run();
  assert.deepEqual(run.writes(), [{ shelf: 2, uin: a }, { shelf: 0, uin: c }]);
  assert.deepEqual(run.calls.filter(([name]) => name === 'fruit stock'),
    [['fruit stock', undefined], ['fruit stock', 1], ['fruit stock', undefined], ['fruit stock', 1]]);
});

test('加工缺料和最低库存各自选果，常规读取失败仍可购买明确指定的果实', async () => {
  const offers = { [a]: success({ shelf: [offer(31), offer(32), offer(44)] }) };
  const work = fixture({ options: { xtBuyWork: true, workStrategy: '加工下面打钩的', workSelectedRecipeId: 89 }, sellers: offers });
  await work.run();
  assert.deepEqual(work.writes(), [{ shelf: 1, uin: a }]);
  const least = fixture({ options: { xtBuyLeast: true, autoCommit1: true }, fruits: [crop(31, 1), crop(32, 2)],
    orders: [{ level: 1, condition: [], reward: [{ type: 39 }] }], sellers: offers });
  await least.run();
  assert.deepEqual(least.writes(), [{ shelf: 0, uin: a }]);
  const incomplete = fixture({ options: { xtBuyLeast: true, xtAdCrops: '44' }, purchased: refused(), sellers: offers });
  await incomplete.run();
  assert.deepEqual(incomplete.writes(), [{ shelf: 2, uin: a }]);
});

test('小摊为缺档订单备加工原料时服从洲际开关，未开放加工坊时仍保留指定购买', async () => {
  const input = {
    sellers: { [a]: success({ shelf: [offer(31), offer(32), offer(44)] }) },
    orders: [{ level: 8, condition: [order(89, 5, 81), order(31, 2)], reward: [{ type: 39 }] }],
    products: [{ id: 89, num: 3 }],
  };
  const options = { xtBuyOrder: true, autoCommit8: true, xtBuyWork: true, workStockTarget: 3, xtAdCrops: '44' };
  for (const forZjOrder of [false, true]) {
    const run = fixture({ ...input, options: { ...options, forZjOrder } });
    await run.run();
    assert.deepEqual(run.writes().map(item => item.shelf), forZjOrder ? [1, 2] : [2]);
  }
  const locked = fixture({ ...input, options: { ...options, workStrategy: '加工下面打钩的', workSelectedRecipeId: 89 },
    workshopAccess: { locked: true } });
  await locked.run();
  assert.deepEqual(locked.writes(), [{ shelf: 2, uin: a }]);
});

test('指定秘方采购使用账号最近一次确认的加工坊解锁状态，下一轮读取最新状态', async () => {
  for (const [previouslyLocked, shelves] of [[true, [1]], [false, [0, 1]]]) {
    const run = fixture({ options: { xtBuyWork: true, workStrategy: '加工下面打钩的', workSelectedRecipeId: 89, xtAdCrops: '44' },
      workshopAccess: { level: 1, locked: previouslyLocked }, sellers: { [a]: success({ shelf: [offer(32), offer(44)] }) } });
    await run.run();
    assert.deepEqual(run.writes().map(item => item.shelf), shelves);
    run.setWorkshopAccess({ level: 1, locked: !previouslyLocked });
    run.advance(3601);
    await run.run();
    assert.deepEqual(run.writes().slice(shelves.length).map(item => item.shelf), previouslyLocked ? [0, 1] : [1]);
  }
});

test('最低库存候选按订单逆序保留并列项，缺货候选可被更晚的有效库存替换', async () => {
  const run = fixture({
    options: { xtBuyLeast: true, autoCommit1: true, autoCommit3: true },
    orders: [1, 2, 3].map((level) => ({ level, condition: [], reward: [{ type: 39 }] })),
    gamedata: { orderFruits: (level) => level === 1 ? [31, 32] : [33, 34] },
    fruits: [crop(34, 4), crop(31, 4)],
    sellers: { [a]: success({ shelf: [offer(31), offer(32), offer(33), offer(34)] }) },
  });
  await run.run();
  assert.deepEqual(run.writes(), [{ shelf: 3, uin: a }]);

  const globalFallback = fixture({ options: { xtBuyLeast: true },
    gamedata: { crops: [{ id: 32, nativeCatalogIndex: 2 }, { id: 33, nativeCatalogIndex: 1 }, { id: 31, nativeCatalogIndex: 0 }] },
    fruits: [crop(31, 1)], sellers: { [a]: success({ shelf: [offer(31), offer(32), offer(33)] }) },
  });
  await globalFallback.run();
  assert.deepEqual(globalFallback.writes(), [{ shelf: 1, uin: a }]);
});

test('余额不足 1000 点券时，订单和加工的自动缺料候选排除点券种子果实', async () => {
  const couponRecipe = { ...recipe, materials: [...recipe.materials, { id: 31, count: 10 }] };
  const input = {
    options: { xtBuyOrder: true, xtBuyWork: true, autoCommit1: true, workStrategy: '加工下面打钩的', workSelectedRecipeId: 89 },
    orders: [{ level: 1, status: 0, condition: [order(31, 10), order(32, 10)], reward: [{ type: 39 }] }],
    gamedata: { crop: (id) => ({ id, level: 1, seedCouponPrice: id === 31 ? 10 : undefined }), recipe: () => couponRecipe },
    sellers: { [a]: success({ shelf: [offer(31), offer(32)] }) },
  };
  const low = fixture({ ...input, coupons: 999 });
  await low.run();
  assert.deepEqual(low.writes(), [{ shelf: 1, uin: a }]);
  const sufficient = fixture({ ...input, coupons: 1000 });
  await sufficient.run();
  assert.deepEqual(sufficient.writes(), [{ shelf: 0, uin: a }, { shelf: 1, uin: a }]);
  const explicit = fixture({ ...input, options: { ...input.options, xtAdCrops: '31' }, coupons: 999 });
  await explicit.run();
  assert.deepEqual(explicit.writes(), sufficient.writes());
});

test('未知额度、服务器暂停、明确拒绝、未确认写入和授权过期各走对应分支', async () => {
  const opts = { xtAdCrops: '31' };
  const skipped = fixture({ options: opts, ownStall: { buyStrangerTimes: undefined } });
  await skipped.run();
  assert.deepEqual(skipped.calls, []);
  const pause = fixture({ options: opts, adReply: () => refused({ ret: '-12' }) });
  await pause.run();
  const before = pause.calls.length;
  pause.advance(3599);
  await pause.run();
  assert.equal(pause.calls.length, before);

  const offers = { [a]: success({ shelf: [offer(31), offer(31)] }), [b]: success({ shelf: [offer(31)] }) };
  const timeout = fixture({ options: opts, ads: [{ uin: a }, { uin: b }], sellers: offers, write: { ok: false, data: null, message: '超时' } });
  await timeout.run();
  const attempted = [{ shelf: 0, uin: a }, { shelf: 1, uin: a }, { shelf: 0, uin: b }];
  assert.deepEqual(timeout.writes(), attempted);
  assert.deepEqual(timeout.ownUpdates, []);
  assert.equal(timeout.ctx.ownStall.buyStrangerTimes, 0);
  assert.ok(!timeout.calls.some(([name]) => name === 'own stall' || name === 'fruit stock'));
  timeout.advance(599);
  await timeout.run();
  assert.deepEqual(timeout.writes(), attempted);

  const ownRefresh = success({ level: 1, buyFriendTimes: 1, buyStrangerTimes: 3 });
  const rejected = fixture({ options: opts, sellers: offers, write: refused(), ownRefresh });
  await rejected.run();
  assert.deepEqual(rejected.calls.slice(-2), [['NCXTBuyGoods', { shelf: 0, uin: a }], ['own stall', rejected.ctx.selfQq]]);
  assert.deepEqual(rejected.ownUpdates, [ownRefresh.data]);
  rejected.advance(599);
  await rejected.run();
  assert.deepEqual(rejected.writes(), [{ shelf: 0, uin: a }]);

  const expiredOnRefresh = fixture({ options: opts, sellers: offers, write: refused(), ownRefresh: { ok: false, authExpired: true } });
  assert.equal(await expiredOnRefresh.run(), false);
  assert.equal(expiredOnRefresh.writes().length, 1);
  assert.deepEqual(expiredOnRefresh.ownUpdates, []);

  const expired = fixture({ options: opts, sellers: { [a]: { ok: false, authExpired: true } } });
  assert.equal(await expired.run(), false);
  assert.deepEqual(expired.writes(), []);
});

test('广告严格超过服务器时间戳一小时才重读，过期重复列表不会购买', async () => {
  const run = fixture({ options: { xtAdCrops: '31' }, adReply: () => success({ advstimestamp: 100_000, advslist: [{ uin: a }] }),
    sellers: { [a]: success({ shelf: [offer(31)] }) } });
  await run.run();
  run.advance(3599);
  await run.run();
  assert.equal(run.calls.filter(([name]) => name === 'NCXTGetADs').length, 1);
  run.advance(1);
  await run.run();
  assert.equal(run.calls.filter(([name]) => name === 'NCXTGetADs').length, 1);
  run.advance(1);
  await run.run();
  assert.equal(run.calls.filter(([name]) => name === 'NCXTGetADs').length, 2);
  assert.deepEqual(run.writes(), [{ shelf: 0, uin: a }]);
});

test('农场小摊首页触发好友扫描，广告计时独立检查额度和下次读取时间', async () => {
  const run = fixture({ options: { buyFromFri: true, xtFriendType: '指定好友', xtQqNum: friend.uin, xtAdCrops: '31' },
    sellers: { [a]: success({ shelf: [offer(31)] }) } });
  const { cgi, gamedata, ownStall, options, now } = run.ctx;
  const { promise: friendVisited, resolve } = Promise.withResolvers();
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    log() {}, session: { loggedIn: true, uId: run.ctx.selfUid, qq: run.ctx.selfQq, now: () => now() * 1000 },
    gamedata, ranchAuthRevision: 1, farmEngine: new FarmEngine(),
    farm: options, manualWork: { farm: true }, workPhase: { farm: { state: 'working', revision: 1 } },
    status: { state: 'working', farm: {} },
    cgi: { ...cgi,
      async getXiaotanIndex() { run.calls.push(['home']); return success({ ...ownStall, exp: 1, shelf: [] }); },
      async callNC(name, params) {
        const response = await cgi.callNC(name, params);
        if (name === 'NCXTHome' && params.uin === friend.uin) resolve();
        return response;
      },
    },
  });
  try {
    await worker.farmEngine.initializeFriendRoster(worker.session.uId, worker.session.qq, worker.cgi, () => true);
    assert.ok(await worker.refreshStallHome(1));
    await friendVisited;
    assert.equal(run.calls.filter(([name]) => name === 'NCXTGetADs').length, 0);
    await worker.checkFarmStallAds();
    assert.equal(run.calls.filter(([name, params]) => name === 'NCXTHome' && params.uin === friend.uin).length, 1);
    assert.deepEqual(run.writes(), [{ shelf: 0, uin: a }]);
    assert.equal(worker.lastRawStall.buyStrangerTimes, 1);
    await worker.checkFarmStallAds();
    assert.equal(run.calls.filter(([name]) => name === 'NCXTGetADs').length, 1);
  } finally {
    resolve();
  }
});

test('实际 CGI 包装保留零基货架和长卖家编号，每个货架超时后不重发', async () => {
  const requests = [];
  const client = new CgiClient({
    now: () => 100_000_000,
    gtk: () => '',
    async fetch(url, init) {
      requests.push([new URL(url).pathname, new URLSearchParams(init.body)]);
      throw new Error('fixture timeout');
    },
  });
  const run = fixture({ options: { xtAdCrops: '31' }, sellers: { [a]: success({ shelf: [offer(31), offer(31)] }) } });
  run.ctx.cgi.callNCOnce = client.callNCOnce.bind(client);
  await run.run();
  assert.deepEqual(requests.map(([path, params]) => [path, params.get('shelf'), params.get('uin'), params.has('uinX')]), [
    ['/cgi-bin/cgi_farm_xiaotan_buygoods', '0', a, false],
    ['/cgi-bin/cgi_farm_xiaotan_buygoods', '1', a, false],
  ]);
});
