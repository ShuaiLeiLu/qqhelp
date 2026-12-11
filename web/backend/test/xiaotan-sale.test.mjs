import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS } from '../src/config.ts';
import { CgiClient, STALL_CROP_WAREHOUSE } from '../src/qq/cgi.ts';
import { GameData } from '../src/qq/gamedata.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { FarmDailyLedger } from '../src/workers/modules/farmDaily.ts';
import { StallSales, stallUnitPrice } from '../src/workers/modules/xiaotanSales.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const ok = (data = {}) => ({ ok: true, raw: '', message: 'ok', data: { ecode: 0, ...data } });
const fruit = (cId, amount, isLock = 0) => ({ cId, amount, isLock });
const empty = (level = 1, showTime = 0) => ({ status: 0, level, showTime, idx: 91 });

function fixture(input = {}) {
  const sales = new StallSales();
  let now = 100_000;
  const calls = [];
  const ctx = {
    options: { ...FARM_DEFAULTS, xtSaleMoney: true, ...input.options },
    home: { shelf: [empty()], ...input.home },
    now: () => now, check: (reply) => !reply.authExpired, log() {},
    refreshHome: input.refreshHome && (async () => { calls.push(['home']); return input.refreshHome(); }),
    gamedata: {
      crop: (id) => ({ id, name: `果实 ${id}`, sellPrice: 21 }),
      cropShopTags: (id) => ({ order: id !== 99, work: false }),
      stallExperienceTarget: (level) => level <= 10 ? 1100 : undefined,
    },
    cgi: {
      async getUserCrop(...args) {
        calls.push(['stock', ...args]);
        return args[1] ? input.extra ?? ok({ crop: [] }) : input.stock ?? ok({ crop: [fruit(3, 100)] });
      },
      async callNCOnce(name, params) {
        calls.push([name, params]);
        return typeof input.write === 'function' ? input.write(name, params) : input.write ?? ok();
      },
    },
  };
  return { run: () => sales.run(ctx), due: () => sales.due(ctx), ctx, calls,
    advance: (seconds) => { now += seconds; }, writes: () => calls.filter(([name]) => name !== 'stock') };
}

test('实物配置 sale 换算获知点券和金币的最高及最低单价', async () => {
  const gamedata = new GameData();
  await gamedata.refresh();
  const sale = gamedata.crop(3).sellPrice;
  assert.equal(sale, 21);
  assert.deepEqual([stallUnitPrice(sale, 1, '最大'), stallUnitPrice(sale, 1, '最小'),
    stallUnitPrice(sale, 0, '最大'), stallUnitPrice(sale, 0, '最小')], [0.5, 0.3, 105, 63]);
  assert.equal(stallUnitPrice(20, 1, '最小'), 0.3);
  assert.equal(stallUnitPrice(0, 0, '最大'), 0);
});

test('按货架选择优先及最大库存备选，带果实编号、全量和实际单价', async () => {
  const run = fixture({
    home: { shelf: [empty(1), empty(4), empty(1)] },
    stock: ok({ crop: [fruit(3, 42), fruit(18, 48), fruit(25, 58), fruit(99, 80)] }),
    options: { xtShelfSales: {
      1: { cropId: 3, fallbackCrops: '25/18', currency: '点券', priceMode: '最小' },
      2: { cropId: 3, fallbackCrops: '99/18/25', currency: '金币', priceMode: '最大' },
      3: { enabled: false, cropId: 18 },
    } },
  });
  assert.equal(await run.run(), true);
  assert.deepEqual(run.calls, [
    ['stock'], ['stock', false, 1],
    ['NCXTShowGoods', { shelf: 0, itemid: 3, num: 42, type: 1, price: 0.3 }],
    ['NCXTShowGoods', { shelf: 1, itemid: 25, num: 44, type: 0, price: 105 }],
  ]);
});

test('上架按旧仓库次序使用果实，已锁数量参与选果并继续避开 NPC 果实', async () => {
  const run = fixture({
    home: { shelf: [empty(), empty()], npc: [{ id: 12 }, { id: 25 }] },
    stock: ok({ crop: [fruit(3, 65, '1'), fruit(12, 90), fruit(25, 90)] }),
    extra: ok({ crop: [fruit(28, 42)] }),
    options: { xtShelfSales: { 1: { cropId: 12, fallbackCrops: '3/25/28' }, 2: { cropId: 28, fallbackCrops: '3/25' } } },
  });
  await run.run();
  assert.deepEqual(run.writes(), [['NCXTShowGoods', { shelf: 0, itemid: 3, num: 42, type: 1, price: 0.5 }],
    ['NCXTShowGoods', { shelf: 1, itemid: 28, num: 42, type: 1, price: 0.5 }]]);
});

test('小摊复用两份已读仓库，上架确认后只扣第一条有效果实记录', async () => {
  const calls = [];
  const client = new CgiClient({ now: () => 100_000_000, gtk: () => '', async fetch(url, init) {
    const route = new URL(url).pathname.split('/').at(-1);
    const params = new URLSearchParams(init.body);
    const bought = params.get('buyway');
    calls.push([route, bought]);
    const data = route === 'cgi_farm_getusercrop' ? { ecode: 0, crop: [fruit(3, bought ? 500 : 60, 1)] } : { ecode: 0 };
    return new Response(JSON.stringify(data));
  } });
  await client.getUserCrop();
  await client.callNC('GetStorage', { buyway: 1 });
  const run = fixture({ options: { xtShelfSales: { 1: { cropId: 3 } } } });
  run.ctx.cgi = client;
  await run.run();
  assert.deepEqual(calls, [['cgi_farm_getusercrop', null], ['cgi_farm_getusercrop', '1'], ['cgi_farm_xiaotan_showgoods', null]]);
  assert.deepEqual(client.cachedCropWarehouse(), [[fruit(3, 18, 1)], [fruit(3, 500, 1)]]);
  await client.callNCOnce('NCXTOffGoods', { shelf: 0 });
  assert.equal(client.cachedCropWarehouse(), undefined);
});

test('小摊收购、上架和换货复用超过一分钟的果实记录并持续扣减', async (t) => {
  let monotonic = 1000;
  t.mock.method(performance, 'now', () => monotonic);
  const calls = [];
  const client = new CgiClient({ now: () => 100_000_000, gtk: () => '', async fetch(url, init) {
    const route = new URL(url).pathname.split('/').at(-1);
    const fields = new URLSearchParams(init.body);
    calls.push([route, fields.get('shelf'), fields.get('itemid'), fields.get('num')]);
    if (route === 'cgi_farm_getusercrop') {
      assert.equal(monotonic, 1000, '货架上架或换货时不重新请求仓库');
      return Response.json({ ecode: 0, crop: fields.has('buyway') ? [fruit(3, 500)]
        : [fruit(3, 60), fruit(8, 10), fruit(9, 100), fruit(14, 8)] });
    }
    return Response.json({ ecode: 0 });
  } });
  await client.getUserCrop();
  await client.getUserCrop(false, 1);
  monotonic += 8 * 3600_000;
  assert.equal(client.cachedCropWarehouse(), undefined);
  calls.length = 0;
  const run = fixture({
    home: { level: 1, npc: [{ id: 14, max: 4, num: 0 }],
      shelf: [empty(), { status: 1, level: 1, showTime: 70_000, advsTime: 80_000, saleInfo: { saleItemid: 8 } }] },
    options: { autoSaleNpc: true, xtShelfSales: { 1: { cropId: 3 }, 2: { cropId: 8, fallbackCrops: '3/9' } } },
  });
  run.ctx.cgi = client;
  assert.equal(await run.run(), true);
  assert.deepEqual(calls, [
    ['cgi_farm_xiaotan_salenpc', null, '14', '4'],
    ['cgi_farm_xiaotan_showgoods', '0', '3', '42'],
    ['cgi_farm_xiaotan_offgoods', '1', null, null],
    ['cgi_farm_xiaotan_showgoods', '1', '9', '42'],
  ]);
  assert.deepEqual(client.cachedCropWarehouse(STALL_CROP_WAREHOUSE),
    [[fruit(3, 18), fruit(8, 10), fruit(9, 58), fruit(14, 4)], [fruit(3, 500)]]);
  await client.callNCOnce('NCXTBuyGoods', { shelf: 0, uin: '999999' });
  assert.equal(client.cachedCropWarehouse(STALL_CROP_WAREHOUSE), undefined);
});

test('交易前发出的仓库请求迟到时无法覆盖新仓库', async () => {
  const { promise: reading, resolve: started } = Promise.withResolvers();
  const { promise: waitForWrite, resolve: release } = Promise.withResolvers();
  let ordinaryReads = 0;
  const client = new CgiClient({ now: () => 100_000_000, gtk: () => '', async fetch(url, init) {
    if (!new URL(url).pathname.endsWith('/cgi_farm_getusercrop')) return new Response('{"ecode":0}');
    if (new URLSearchParams(init.body).has('buyway')) return new Response('{"ecode":0,"crop":[]}');
    if (++ordinaryReads === 1) {
      started();
      await waitForWrite;
      return new Response(JSON.stringify({ ecode: 0, crop: [fruit(3, 60)] }));
    }
    return new Response(JSON.stringify({ ecode: 0, crop: [fruit(3, 18)] }));
  } });
  const outdated = client.getUserCrop();
  try {
    assert.equal(await Promise.race([reading.then(() => 'started'), outdated.then(() => 'finished')]), 'started');
    await client.callNCOnce('NCXTBuyGoods', { shelf: 0, uin: '999999' });
    await client.getUserCrop(false, 1);
  } finally {
    started();
    release();
    await outdated;
  }
  assert.equal(client.cachedCropWarehouse(), undefined);
  await client.getUserCrop();
  assert.deepEqual(client.cachedCropWarehouse(), [[fruit(3, 18)], []]);
});

test('上架等待货架冷却且完整取到库存，旧设置没有选定果实时不会卖出', async () => {
  const recent = fixture({ home: { shelf: [empty(1, 71_200)] }, options: { xtShelfSales: { 1: { cropId: 3 } } } });
  await recent.run();
  assert.deepEqual(recent.calls, []);
  recent.advance(1);
  await recent.run();
  assert.equal(recent.writes().length, 1);

  const incomplete = fixture({ extra: { ok: false, message: '读取购入果实失败' }, options: { xtShelfSales: { 1: { cropId: 3 } } } });
  await incomplete.run();
  assert.deepEqual(incomplete.writes(), []);
  const old = fixture();
  await old.run();
  assert.deepEqual(old.calls, []);
});

test('状态、广告等待及已生效广告限制小摊收款与打广告', async () => {
  const run = fixture({
    home: { shelf: [{ status: 2 }, { status: 1, level: 3, advsTime: 71_489 }, { status: 1, level: 3, advsTime: 0 }, { status: 1, level: 4, advsTime: 0 }] },
    options: { xtAutoAd: true },
  });
  const requests = [];
  run.ctx.cgi = new CgiClient({
    now: () => 100_000_000, gtk: () => '',
    async fetch(url, init) {
      requests.push([new URL(url).pathname, new URLSearchParams(init.body).getAll('shelf')]);
      return Response.json({ ecode: 0 });
    },
  });
  await run.run();
  assert.deepEqual(requests, [
    ['/cgi-bin/cgi_farm_xiaotan_harvest', ['0']],
    ['/cgi-bin/cgi_farm_xiaotan_onadvs', ['2']],
  ]);

  const stillActive = fixture({ home: { shelf: [{ status: 1, level: 15, advsTime: 98_000 }, { status: 1, level: 1, advsTime: 0 }] }, options: { xtAutoAd: true } });
  await stillActive.run();
  assert.deepEqual(stillActive.calls, []);
});

test('小摊收款比较文本零，按货架币种累计完整金额并记录卖出果实', async () => {
  const run = fixture();
  const logs = [];
  const unavailable = [];
  const calls = [];
  const receipts = [
    ['{"ecode":"00","add":999}', 200],
    ['{"ecode":0,"add":999}', 201],
    ['{"ecode":0,"add":999,"errorType":"timeOut"}', 200],
    ['{"ecode":"0","add":9007199254740993}', 200],
    ['{"ecode":0,"add":"$a"}', 200],
  ];
  const rawHome = '{"ecode":"0","shelf":[{"status":2,"saleInfo":{"saleItemid":3,"saleItemNum":42,"saleMoneyType":9007199254740993}},{"status":2,"saleInfo.saleItemid":8,"saleInfo.saleItemNum":7,"saleInfo.saleMoneyType":4294967296}]}';
  const ledger = new FarmDailyLedger({ identity: () => ({ uid: '100011', qq: '100012', now: run.ctx.now() }), catalog: run.ctx.gamedata });
  const cgi = new CgiClient({ now: () => run.ctx.now() * 1000, gtk: () => '', async fetch(url, init) {
    const action = new URL(url).pathname.split('/').at(-1);
    if (action === 'cgi_farm_xiaotan_index') return new Response(rawHome);
    assert.equal(action, 'cgi_farm_xiaotan_harvest');
    calls.push(new URLSearchParams(init.body).get('shelf'));
    const [body, status] = receipts.shift();
    return new Response(body, { status });
  } }, '', { onFarmNativeReply: (action, reply, params) => ledger.observe(action, reply, params) });
  cgi.setPacing(false);
  run.ctx.cgi = cgi;
  run.ctx.home = (await cgi.getXiaotanIndex('100012')).data;
  const [couponShelf, coinShelf] = run.ctx.home.shelf;
  run.ctx.home = { shelf: [couponShelf] };
  run.ctx.log = (message) => logs.push(message);
  run.ctx.onShelfUnavailable = (index) => unavailable.push(index);
  for (let i = 0; i < 3; i++) {
    await run.run();
    run.advance(5);
  }
  assert.deepEqual(logs, []);
  assert.deepEqual(unavailable, []);
  assert.equal(ledger.snapshot().harvestCoupon, 0);
  run.ctx.home.shelf.push(coinShelf);
  await run.run();
  assert.deepEqual(calls, ['0', '0', '0', '0', '1']);
  assert.deepEqual(unavailable, [0, 1]);
  assert.equal(ledger.snapshot().exact.harvestCoupon, '9007199254740993');
  assert.equal(ledger.snapshot().harvestMoney, 10);
  assert.deepEqual(logs, ['在小摊1号货架出售[果实 3]×42 点券+9007199254740993', '在小摊2号货架出售[果实 8]×7 金币+10']);
});

test('上架拒绝刷新库存，超时锁定同款，繁忙则按原版暂停本轮销售', async () => {
  const opts = { xtShelfSales: { 1: { cropId: 3 }, 2: { cropId: 3 } } };
  const unknown = fixture({ home: { shelf: [empty(), empty()] }, options: opts, write: { ok: false, data: null, message: 'timeout' } });
  await unknown.run();
  assert.deepEqual(unknown.writes().map(([, params]) => params.shelf), [0]);
  assert.equal(unknown.calls.filter(([name]) => name === 'stock').length, 4);
  const busy = fixture({ home: { shelf: [empty(), empty()] }, options: opts,
    write: { ok: false, data: { ecode: -103 }, message: 'busy' } });
  await busy.run();
  busy.advance(599);
  await busy.run();
  assert.equal(busy.writes().length, 1);
  busy.advance(1);
  await busy.run();
  assert.equal(busy.writes().length, 2);
});

test('上架明确拒绝后立即重读两组库存，末货架也执行且下一货架复用结果', async () => {
  const rejection = { ok: false, data: { ecode: -4, direction: '商品不可上架' } };
  const run = fixture({ options: { xtShelfSales: { 1: { cropId: 3 } } }, write: rejection });
  await run.run();
  assert.deepEqual(run.calls, [
    ['stock'], ['stock', false, 1], ['NCXTShowGoods', { shelf: 0, itemid: 3, num: 42, type: 1, price: 0.5 }],
    ['stock'], ['stock', false, 1],
  ]);

  const input = {
    home: { shelf: [empty(), empty()] }, options: { xtShelfSales: { 1: { cropId: 3 }, 2: { cropId: 3, fallbackCrops: '18' } } },
    write(_action, { shelf }) {
      if (shelf !== 0) return ok();
      input.stock = ok({ crop: [fruit(18, 42)] });
      return rejection;
    },
  };
  const next = fixture(input);
  await next.run();
  assert.deepEqual(next.calls, [...run.calls, ['NCXTShowGoods', { shelf: 1, itemid: 18, num: 42, type: 1, price: 0.5 }]]);
});

test('小摊明确拒绝后按下一次巡检重试，未确认的相同货架等到去重间隔结束', async () => {
  const rejection = { ok: false, data: { ecode: '-4' } };
  const timeout = { ok: false, data: { ecode: -10000 } };
  const inputs = [
    [empty(), { xtShelfSales: { 1: { cropId: 3 } } }, 'NCXTShowGoods'],
    [{ status: 2, level: 1 }, {}, 'NCXTHarvest'],
    [{ status: 1, level: 1, showTime: 100_000, advsTime: 0 }, { xtAutoAd: true }, 'NCXTADGoods'],
    [{ status: 1, level: 1, showTime: 70_000, advsTime: 90_000, saleInfo: { saleItemid: 8 } },
      { xtShelfSales: { 1: { cropId: 8 } } }, 'NCXTOffGoods'],
  ];
  for (const [shelf, options, action] of inputs) {
    for (const result of [rejection, timeout]) {
      const home = { level: 1, shelf: [shelf] };
      const run = fixture({ home, options, write: result, refreshHome: () => structuredClone(home) });
      run.ctx.cgi.cachedCropWarehouse = () => [[fruit(3, 80)], []];
      assert.equal(await run.run(), true);
      run.ctx.home = structuredClone(home);
      run.advance(1);
      assert.equal(run.due(), result === rejection, action);
      if (result === timeout) run.advance(4);
      assert.equal(run.due(), true, action);
      assert.equal(await run.run(), true);
      assert.deepEqual(run.writes().filter(([name]) => name !== 'home').map(([name]) => name), [action, action]);
    }
  }
});

test('已确认广告以回读后的广告时间占位，未确认广告仍暂停发布其他广告', async () => {
  const old = { status: 1, level: 1, showTime: 100_000, advsTime: 0 };
  for (const [reply, activeAd, allowed] of [
    [ok(), true, false],
    [ok(), false, true],
    [{ ok: false, data: null }, false, false],
  ]) {
    const run = fixture({ home: { shelf: [old, old] }, options: { xtAutoAd: true }, write: reply });
    await run.run();
    assert.deepEqual(run.writes(), [['NCXTADGoods', { shelf: 0 }]]);
    run.advance(1);
    run.ctx.home = { shelf: [{ ...old, advsTime: activeAd ? 100_000 : 0 }, old] };
    assert.equal(run.due(), allowed);
  }
});

test('NPC 收购只补 max 减 num 的差额，收满且当天未领时领取礼物', async () => {
  const input = { home: { npc: [{ id: 3, max: 50, num: 42 }, { id: 18, max: 60, num: 55 }], gifttime: 0 },
    stock: ok({ crop: [fruit(3, 80, 1), fruit(18, 80)] }), options: { autoSaleNpc: true, autoSaleNpcCurrency: '金币' } };
  const run = fixture(input);
  await run.run();
  const expected = [['NCXTSaleNPC', { itemid: 3, num: 8, index: 0, type: 0 }], ['NCXTSaleNPC', { itemid: 18, num: 5, index: 1, type: 0 }]];
  assert.deepEqual(run.writes(), [...expected, ['NCXTNPCGift', {}]]);
  const sameDay = fixture({ ...input, home: { ...input.home, gifttime: 100_000 } });
  await sameDay.run();
  assert.deepEqual(sameDay.writes(), expected);
});

test('NPC 足量开关可阻止整轮出售，允许部分时不提前领取礼物', async () => {
  const input = { home: { npc: [{ id: 3, max: 40, num: 38 }, { id: 18, max: 40, num: 20 }], gifttime: 0 },
    stock: ok({ crop: [fruit(3, 18), fruit(18, 7)] }) };
  const full = fixture({ ...input, options: { autoSaleNpc: true, xtNoFull: true } });
  await full.run();
  assert.deepEqual(full.writes(), []);
  const partial = fixture({ ...input, options: { autoSaleNpc: true } });
  await partial.run();
  assert.deepEqual(partial.writes(), [['NCXTSaleNPC', { itemid: 3, num: 2, index: 0, type: 1 }], ['NCXTSaleNPC', { itemid: 18, num: 7, index: 1, type: 1 }]]);
  const unconfirmed = fixture({ ...input, stock: ok({ crop: [fruit(3, 80), fruit(18, 80)] }),
    options: { autoSaleNpc: true }, write: { ok: false, data: null, message: 'timeout' } });
  await unconfirmed.run();
  assert.equal(unconfirmed.writes().length, 2);
  assert.ok(unconfirmed.writes().every(([action]) => action === 'NCXTSaleNPC'));
});

test('仅设置单个货架时，农场工作计时到期后上架并回读', async () => {
  const run = fixture({ options: { xtSaleMoney: false, xtShelfSales: { 1: { enabled: true, cropId: 3 } } } });
  const { cgi, now, options, gamedata } = run.ctx;
  const home = { level: 1, exp: 500, shelf: [empty(1, 71_200)] };
  const listing = { ...empty(1, 100_001), status: 1, advsTime: 0, saleInfo: { saleItemid: 3 } };
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    log() {}, session: { loggedIn: true, uId: '100011', qq: '100012', now: () => now() * 1000 },
    ranchAuthRevision: 1, farmEngine: new FarmEngine(), lastRawStall: home,
    farm: options, gamedata, manualWork: { farm: true }, workPhase: { farm: { state: 'working', revision: 1 } },
    status: { state: 'working', farm: {} },
    cgi: { ...cgi, async getXiaotanIndex() { run.calls.push(['home']); return ok({ ...home, shelf: [listing] }); } },
  });
  await worker.checkFarmStalls();
  assert.deepEqual(run.calls, []);
  run.advance(1);
  await worker.checkFarmStalls();
  await worker.checkFarmStalls();
  assert.deepEqual(run.calls, [['stock'], ['stock', false, 1], ['NCXTShowGoods', { shelf: 0, itemid: 3, num: 42, type: 1, price: 0.5 }], ['home']]);
  assert.equal(worker.status.farm.xiaotan.shelves[0].status, '在售');
});

test('库存等待不会拦住收款，买入暂停只影响上架和买入', async () => {
  const run = fixture({ options: { xtShelfSales: { 1: { cropId: 3 } } }, stock: ok({ crop: [] }) });
  const engine = new FarmEngine();
  const { stallSales, stallPurchases } = engine;
  const { ctx, calls } = run;
  ctx.cgi.cachedCropWarehouse = () => undefined;
  await stallSales.run(ctx);
  await stallSales.run(ctx);
  assert.deepEqual(calls, [['stock'], ['stock', false, 1]]);
  const ownStall = { level: 1, buyStrangerTimes: 0 };
  const buy = {
    ...ctx, options: { ...ctx.options, buyFromAd: true }, ownStall, currentOwnStall: () => ownStall,
    currentFriends: () => [], selfQq: '100012', selfUid: '100011',
    gamedata: { ...ctx.gamedata, stallPurchaseLimits: () => ({ stranger: 6, friend: 1 }) },
    cgi: { ...ctx.cgi, async callNC(name) { calls.push([name]); return { ok: false, data: { ret: -12 } }; } },
  };
  assert.equal(await stallPurchases.run(buy, 'ads'), true);
  assert.equal(stallPurchases.due(buy, 'ads'), false);
  assert.deepEqual(calls.at(-1), ['NCXTGetADs']);
  stallSales.wakeStock();
  ctx.home.shelf = [empty(), { status: 2 }, { status: 1, level: 1, advsTime: 0 }];
  ctx.options.xtAutoAd = true;
  await stallSales.run(ctx);
  assert.deepEqual(calls.slice(3), [['NCXTHarvest', { shelf: 1 }], ['NCXTADGoods', { shelf: 2 }]]);
});

test('活动广告在结束时间等号仍阻止其他货架打广告', async () => {
  const oldAd = { status: 1, level: 1, advsTime: 92_800 };
  const run = fixture({ home: { shelf: [oldAd, { ...oldAd, advsTime: 0 }] }, options: { xtAutoAd: true } });
  await run.run();
  assert.deepEqual(run.calls, []);
  run.advance(1);
  await run.run();
  assert.deepEqual(run.calls, [['NCXTADGoods', { shelf: 1 }]]);
});

test('打广告失败先标记货架并回读，再用更新后的待收款状态继续', async () => {
  const listed = { status: 1, level: 1, advsTime: 0 };
  const run = fixture({ home: { shelf: [listed, listed, listed] }, options: { xtAutoAd: true },
    write: (name) => name === 'NCXTADGoods' ? { ok: false, data: { ecode: -99 } } : ok(),
    refreshHome: () => ({ shelf: [listed, { status: 2 }, listed] }),
  });
  run.ctx.onShelfUnavailable = (shelf) => run.calls.push(['unavailable', shelf]);
  assert.equal(await run.run(), true);
  assert.deepEqual(run.calls, [['NCXTADGoods', { shelf: 0 }], ['unavailable', 0], ['home'], ['NCXTHarvest', { shelf: 1 }], ['unavailable', 1]]);
});

test('小摊单货架库存或首页读取失败仍检查随后的待收款货架', async () => {
  const listed = { status: 1, level: 1, showTime: 70_000, advsTime: 90_000, saleInfo: { saleItemid: 8 } };
  const rejected = { ok: false, data: { ecode: -4 } };
  const unreadable = { ok: false, data: null };
  const collectNext = ['NCXTHarvest', { shelf: 1 }];
  const options = { xtAutoAd: true, xtShelfSales: { 1: { cropId: 3 }, 3: { cropId: 3 } } };
  const inputs = [
    [empty(), null, [['stock'], ['stock', false, 1], collectNext]],
    [{ ...listed, showTime: 100_000, advsTime: 0 }, 'NCXTADGoods', [['NCXTADGoods', { shelf: 0 }], ['home'], collectNext]],
    [{ status: 2 }, 'NCXTHarvest', [['NCXTHarvest', { shelf: 0 }], ['home'], collectNext]],
    [listed, 'NCXTOffGoods', [['NCXTOffGoods', { shelf: 0 }], ['home'], collectNext]],
  ];
  for (const [first, refusal, expected] of inputs) {
    const run = fixture({ home: { level: 1, shelf: [first, { status: 2 }, refusal === null ? empty() : null] },
      options, extra: unreadable, refreshHome: () => undefined,
      write: (action, { shelf }) => shelf === 0 && action === refusal ? rejected : ok(),
    });
    assert.equal(await run.run(), true);
    assert.deepEqual(run.calls, expected);
  }
  const stopped = fixture({ home: { shelf: [{ status: 2 }, { status: 2 }] },
    refreshHome: () => false, write: () => rejected });
  assert.equal(await stopped.run(), false);
  assert.deepEqual(stopped.calls, [['NCXTHarvest', { shelf: 0 }], ['home']]);
});

test('后台收款在回读返回前标记货架暂不可用，首页回读失败时保留同轮后续收款', async () => {
  const sold = { status: 2, level: 1, showTime: 15_000, saleInfo: { saleItemid: 3 } };
  const listed = { status: 1, level: 1, advsTime: 0, saleInfo: { saleItemid: 8 } };
  const home = { level: 1, exp: 0, shelf: [listed, sold] };
  const { promise: readingAgain, resolve: onReadAgain } = Promise.withResolvers();
  const { promise: refreshed, resolve: finishRefresh } = Promise.withResolvers();
  const run = fixture({ options: { xtAutoAd: true },
    write: (action) => action === 'NCXTADGoods' ? { ok: false, data: { ecode: -4 } } : ok({ add: 18 }) });
  let reads = 0;
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    log() {}, session: { loggedIn: true, uId: '100011', qq: '100012', now: () => run.ctx.now() * 1000 },
    ranchAuthRevision: 1, farmEngine: new FarmEngine(), lastRawStall: home,
    farm: run.ctx.options, gamedata: run.ctx.gamedata, manualWork: { farm: true }, workPhase: { farm: { state: 'working', revision: 1 } },
    status: { state: 'working', farm: {} },
    cgi: { ...run.ctx.cgi, async getXiaotanIndex() {
      run.calls.push(['home']);
      if (++reads === 1) return { ok: false, data: null };
      onReadAgain();
      return refreshed;
    } },
  });
  const action = worker.checkFarmStalls();
  try {
    assert.equal(await Promise.race([readingAgain.then(() => 'started'), action.then(() => 'finished')]), 'started');
    assert.deepEqual(worker.status.farm.xiaotan.shelves.map(({ status }) => status), ['暂不可用', '暂不可用']);
    await worker.checkFarmStalls();
  } finally {
    onReadAgain();
    finishRefresh(ok({ ...home, shelf: [empty(), empty()] }));
    await action;
  }
  assert.deepEqual(run.calls, [['NCXTADGoods', { shelf: 0 }], ['home'], ['NCXTHarvest', { shelf: 1 }], ['home']]);
  assert.deepEqual(worker.status.farm.xiaotan.shelves.map(({ status }) => status), ['空闲', '空闲']);
});

test('到期且广告已结束后撤货，确认下架并重新读取库存后才在同一货架上架', async () => {
  const row = { status: 1, level: 1, showTime: 70000, advsTime: 90000, saleInfo: { saleItemid: 8 } };
  const input = {
    home: { level: 1, shelf: [row] }, options: { xtShelfSales: { 1: { cropId: 3 } } }, stock: ok({ crop: [] }),
    write(name) {
      if (name === 'NCXTOffGoods') input.stock = ok({ crop: [fruit(3, 42)] });
      return ok();
    },
  };
  const run = fixture(input);
  await run.run();
  assert.deepEqual(run.calls, [['NCXTOffGoods', { shelf: 0 }], ['stock'], ['stock', false, 1],
    ['NCXTShowGoods', { shelf: 0, itemid: 3, num: 42, type: 1, price: 0.5 }]]);

  for (const input of [
    { home: { level: 1, shelf: [{ ...row, advsTime: 92800 }] } },
    { home: { level: 1, shelf: [{ ...row, showTime: 71200 }] } },
    { home: { level: 1, shelf: [row], npc: [{ id: 8 }] } },
    { home: { level: 10, shelf: [{ ...row, saleInfo: { saleItemid: 3 } }] } },
  ]) {
    const unchanged = fixture({ ...input, options: { xtShelfSales: { 1: { cropId: 3 } } } });
    await unchanged.run();
    assert.deepEqual(unchanged.writes(), []);
  }

  const emptyStock = fixture({ home: input.home, options: input.options, stock: ok({ crop: [] }) });
  await emptyStock.run();
  assert.deepEqual(emptyStock.calls, [['NCXTOffGoods', { shelf: 0 }], ['stock'], ['stock', false, 1]]);

  const stopped = fixture({ home: { level: 10, shelf: [row] }, options: { xtShelfSales: { 1: { cropId: 3 } } },
    write: { ok: false, data: null, message: 'timeout' } });
  await stopped.run();
  assert.deepEqual(stopped.calls, [['NCXTOffGoods', { shelf: 0 }]]);
});

test('到期换货有库存快照时直接按旧库存选果，只在必要时重查两区', async () => {
  const row = { status: 1, level: 1, showTime: 70_000, advsTime: 80_000, saleInfo: { saleItemid: 8 } };
  const home = { level: 1, shelf: [row] };
  const routes = { storage: 'cgi_farm_getusercrop', delist: 'cgi_farm_xiaotan_offgoods', list: 'cgi_farm_xiaotan_showgoods' };
  for (const error of [0, -4, '-4', -10000]) {
    const calls = [];
    let delisted = false;
    let remaining = 60;
    const client = new CgiClient({ now: () => 100_000_000, gtk: () => '', async fetch(url, init) {
      const route = new URL(url).pathname.split('/').at(-1);
      const form = new URLSearchParams(init.body);
      if (route === routes.storage) {
        const bought = form.get('buyway');
        calls.push([route, bought]);
        return Response.json({ ecode: 0, crop: bought ? [] : [fruit(3, remaining), fruit(8, delisted ? 100 : 10)] });
      }
      if (route === routes.delist) {
        calls.push([route, form.get('shelf')]);
        if (error === 0) delisted = true;
        return Response.json({ ecode: error });
      }
      assert.equal(route, routes.list);
      calls.push([route, form.get('shelf'), form.get('itemid'), form.get('num'), form.get('price'), form.get('type')]);
      remaining -= Number(form.get('num'));
      return Response.json({ ecode: 0 });
    } });
    await client.getUserCrop();
    await client.getUserCrop(false, 1);
    calls.length = 0;
    const run = fixture({ home, options: { xtShelfSales: { 1: { cropId: 8, fallbackCrops: '3' } } },
      refreshHome: () => { calls.push(['home']); return home; } });
    run.ctx.cgi = client;
    assert.equal(await run.run(), true);
    assert.deepEqual(calls, [
      [routes.delist, '0'],
      ...(error ? [['home']] : []),
      ...(error === -10000 ? [[routes.storage, null], [routes.storage, '1']] : []),
      [routes.list, '0', '3', '42', '0.5', '1'],
    ]);
    assert.deepEqual(client.cachedCropWarehouse({ allowPendingReturns: true }), [[fruit(3, 18), fruit(8, 10)], []]);
    if (error === 0) {
      assert.equal(client.cachedCropWarehouse(), undefined);
      await client.getUserCrop();
      assert.equal(client.cachedCropWarehouse(), undefined);
      await client.getUserCrop(false, 1);
      assert.deepEqual(client.cachedCropWarehouse(), [[fruit(3, 18), fruit(8, 100)], []]);
    } else {
      assert.deepEqual(client.cachedCropWarehouse(), [[fruit(3, 18), fruit(8, 10)], []]);
    }
  }
});

test('下架期间有其他仓库写入时不能恢复下架前的库存快照', async () => {
  const { promise: delisting, resolve: noteDelisting } = Promise.withResolvers();
  const { promise: offGoodsReply, resolve: confirmOffGoods } = Promise.withResolvers();
  const client = new CgiClient({ now: () => 100_000_000, gtk: () => '', async fetch(url) {
    const route = new URL(url).pathname.split('/').at(-1);
    if (route === 'cgi_farm_xiaotan_offgoods') {
      noteDelisting();
      return offGoodsReply;
    }
    if (route === 'cgi_farm_getusercrop') return Response.json({ ecode: 0, crop: [fruit(3, 60)] });
    assert.equal(route, 'cgi_farm_xiaotan_buygoods');
    return Response.json({ ecode: 0 });
  } });
  const allowPendingReturns = { allowPendingReturns: true };
  await client.getUserCrop();
  await client.getUserCrop(false, 1);
  assert.ok(client.cachedCropWarehouse(allowPendingReturns));
  const removal = client.callNCOnce('NCXTOffGoods', { shelf: 0 });
  try {
    assert.equal(await Promise.race([delisting.then(() => 'started'), removal.then(() => 'finished')]), 'started');
    assert.equal(client.cachedCropWarehouse(allowPendingReturns), undefined);
    await client.callNCOnce('NCXTBuyGoods', { shelf: 0, uin: '999999' });
  } finally {
    noteDelisting();
    confirmOffGoods(Response.json({ ecode: 0 }));
    await removal;
  }
  assert.ok((await removal).ok);
  assert.equal(client.cachedCropWarehouse(allowPendingReturns), undefined);
});

test('下架被拒后回读首页，用看见的货架时间及等级决定是否继续原版选果', async () => {
  const row = { status: 1, level: 1, showTime: 70000, advsTime: 90000, saleInfo: { saleItemid: 8 } };
  const options = { xtShelfSales: { 1: { cropId: 3 } } };
  const write = (action) => action === 'NCXTOffGoods' ? { ok: false, data: { ecode: -4 } } : ok();
  const failing = { home: { level: 1, shelf: [row] }, options, write };
  const open = fixture({ ...failing, refreshHome: () => ({ level: 1, shelf: [{ ...row, level: 4 }] }) });
  await open.run();
  assert.deepEqual(open.calls, [['NCXTOffGoods', { shelf: 0 }], ['home'], ['stock'], ['stock', false, 1],
    ['NCXTShowGoods', { shelf: 0, itemid: 3, num: 44, type: 1, price: 0.5 }]]);

  for (const home of [{ level: 1, shelf: [{ ...row, showTime: 71_200 }] }, undefined, false]) {
    const stopped = fixture({ ...failing, refreshHome: () => home });
    assert.equal(await stopped.run(), home !== false);
    assert.deepEqual(stopped.calls, [['NCXTOffGoods', { shelf: 0 }], ['home']]);
  }
});

test('手动菜单把界面的货架一号映射为请求零号，结果不明的写操作只发一次', async () => {
  const requests = [];
  const client = new CgiClient({ now: () => 100_000_000, gtk: () => '', async fetch(url, init) {
    requests.push([new URL(url).pathname, Object.fromEntries(new URLSearchParams(init.body))]);
    return { ok: true, text: async () => '{"message":"unconfirmed"}' };
  } });
  client.getXiaotanIndex = async () => ok({ level: 3, exp: 151, shelf: [empty()] });
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    userAction() {}, log() {}, session: { loggedIn: true, qq: '100012', uId: '100011', now: () => 100_000_000 },
    farmEngine: new FarmEngine(),
    gamedata: { stallExperienceTarget: () => 2900 },
    status: { farm: { xiaotan: { shelves: [{ idx: 1, status: '在售' }, { idx: 2, status: '在售' }] } } }, cgi: client,
  });
  assert.equal((await worker.executePopupAction('下架', 'farm', { targetId: 1 })).ok, false);
  assert.equal((await worker.executePopupAction('打广告', 'farm', { targetId: 3 })).ok, false);
  assert.equal(requests.length, 1);
  assert.equal(requests[0][0], '/cgi-bin/cgi_farm_xiaotan_offgoods');
  assert.equal(requests[0][1].shelf, '0');
  assert.equal(requests[0][1].uId, undefined);
  assert.equal(worker.status.farm.xiaotan.shelves[0].status, '空闲');
});

test('手动小摊菜单先回读等级，再按农场工作状态处理 NPC 收购和空货架升级', async () => {
  const listing = { ...empty(1), status: 1, advsTime: 0, saleInfo: { saleItemid: 8 } };
  for (const [label, active, action] of [['下架', true, 'NCXTOffGoods'], ['打广告', false, 'NCXTADGoods']]) {
    const calls = [];
    const npc = [{ id: 3, max: 2, num: 0 }, { id: 7, max: 1, num: 0 }];
    const firstShelf = active ? empty() : listing;
    const pages = [ok({ level: 1, exp: 1100, shelf: [firstShelf, empty()] }),
      ok({ level: 2, exp: 1100, shelf: [firstShelf, empty()], npc, gifttime: 0 }),
      ok({ level: 2, exp: 1100, shelf: [firstShelf, empty()] }),
      ok({ level: 2, exp: 1100, shelf: [firstShelf, empty(2)] })];
    const worker = Object.assign(Object.create(AccountWorker.prototype), {
      userAction() {}, log() {}, session: { loggedIn: true, qq: '100012', uId: '100011', now: () => 100_000_000 },
      farmEngine: new FarmEngine(),
      farm: { ...FARM_DEFAULTS, autoSaleNpc: true, xtLevelUpShelf: true, xtSaleMoney: true,
        xtShelfSales: { 1: { upgrade: false }, 2: { cropId: 3 } } },
      gamedata: { stallExperienceTarget: (level) => ({ 1: 1100, 2: 2100 })[level], crop: () => ({ name: '测试商品' }) },
      status: { state: active ? 'working' : 'idle', farm: {
        wallet: { couponExact: '300' }, xiaotan: { shelves: [{ idx: 1, status: '在售', itemId: 8 }] },
      } },
      manualWork: { farm: active }, workPhase: { farm: { state: 'working' } },
      cgi: {
        async getXiaotanIndex() { calls.push('home'); return pages.shift(); },
        async getUserCrop(...args) { calls.push('stock'); return ok({ crop: args[1] ? [] : [fruit(3, 2), fruit(7, 1)] }); },
        async getFarmIndex() { calls.push('farm'); return ok({ user: { coupon: 300 } }); },
        async callNCOnce(name) { calls.push(name); return ok(); },
      },
    });
    assert.equal((await worker.executePopupAction(label, 'farm', { targetId: 1, itemId: 8 })).ok, true);
    const prefix = [action, 'home', 'NCXTLevelUp', 'home'];
    assert.deepEqual(calls, active ? [...prefix, 'stock', 'stock', 'NCXTSaleNPC', 'NCXTSaleNPC', 'NCXTNPCGift', 'home', 'NCXTLevelUpShelf', 'home'] : prefix);
    assert.equal(worker.status.farm.xiaotan.shelves[1].level, active ? 2 : 1);
  }
});

test('手动广告和下架拒绝后各做两次首页维护，第一份首页无法读取仍进入菜单回读', async () => {
  const shelf = { ...empty(), status: 1, advsTime: 0, saleInfo: { saleItemid: 8 } };
  for (const [label, action] of [['打广告', 'NCXTADGoods'], ['下架', 'NCXTOffGoods']]) {
    const requests = [];
    const worker = Object.assign(Object.create(AccountWorker.prototype), {
      userAction() {}, log() {}, session: { loggedIn: true, qq: '100012', uId: '100011', now: () => 100_000_000 },
      farmEngine: new FarmEngine(), farm: FARM_DEFAULTS,
      lastRawStall: { level: 1, exp: 500, shelf: [shelf] },
      status: { state: 'idle', farm: { xiaotan: { shelves: [{ idx: 1, status: '在售', itemId: 8 }] } } },
      gamedata: { stallExperienceTarget: () => 1100, crop: () => ({ name: '测试商品' }) },
      cgi: {
        async callNCOnce(name, fields) {
          requests.push([name, fields]);
          return { ok: false, message: '明确拒绝', data: { ecode: -4 } };
        },
        async getXiaotanIndex(qq) {
          requests.push(['home', qq]);
          if (requests.length === 2) {
            assert.equal(worker.status.farm.xiaotan.shelves[0].status, label === '打广告' ? '暂不可用' : '在售');
            return { ok: false, data: null };
          }
          return ok({ level: 1, exp: 500, shelf: [empty()] });
        },
      },
    });
    assert.equal((await worker.executePopupAction(label, 'farm', { targetId: 1, itemId: 8 })).ok, false);
    assert.deepEqual(requests, [[action, { shelf: 0 }], ['home', '100012'], ['home', '100012']]);
    assert.equal(worker.status.farm.xiaotan.shelves[0].status, '空闲');
  }
});

test('工作时手动下架按新首页的好友额度投递一次好友扫描', async (t) => {
  const calls = [];
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    userAction() {}, log() {}, session: { loggedIn: true, qq: '100012', uId: '100011', now: () => 100_000_000 },
    farmEngine: new FarmEngine(), farm: { ...FARM_DEFAULTS, buyFromFri: true, buyFromAd: true, xtFriendType: '指定好友', xtQqNum: '100013' },
    gamedata: { stallExperienceTarget: () => 1100, stallPurchaseLimits: () => ({ friend: 1, stranger: 6 }) },
    status: { state: 'working', farm: { xiaotan: { shelves: [{ idx: 1, status: '在售', itemId: 8 }] } } },
    manualWork: { farm: true }, workPhase: { farm: { state: 'working' } },
    cgi: {
      async getXiaotanIndex() { calls.push('home'); return ok({ level: 1, exp: 500, shelf: [empty()], buyFriendTimes: 0, buyStrangerTimes: 0 }); },
      async getFarmFriendList() { calls.push('friends'); return { ok: true, data: [{ uin: '100013', uId: '100014' }] }; },
      async farmStatusFilter() { calls.push('small hand'); return ok({ status: {} }); },
      async callNC(name, params) { calls.push([name, params]); return ok({ shelf: [] }); },
      async callNCOnce(name) { calls.push(name); return ok(); },
    },
  });
  await worker.farmEngine.initializeFriendRoster(worker.session.uId, worker.session.qq, worker.cgi, () => true);
  assert.deepEqual(calls.splice(0), ['friends', 'small hand']);
  const scans = t.mock.method(worker, 'queueStallScan');
  assert.equal((await worker.executePopupAction('下架', 'farm', { targetId: 1, itemId: 8 })).ok, true);
  assert.equal(scans.mock.callCount(), 1);
  assert.equal(scans.mock.calls[0].arguments[0], 'friends');
  await scans.mock.calls[0].result;
  assert.deepEqual(calls, ['NCXTOffGoods', 'home', ['NCXTHome', { uin: '100013', from: 0 }]]);
});

test('手动菜单等待本账号后台改完货架，旧商品的菜单请求不会操作新商品', async () => {
  const farmEngine = new FarmEngine();
  const requested = [];
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    userAction() {}, log() {}, session: { loggedIn: true, qq: '100012', uId: '100011', now: () => 100_000_000 },
    farmEngine,
    status: { farm: { xiaotan: { shelves: [{ idx: 1, status: '在售', itemId: 15 }] } } },
    cgi: { async callNCOnce(...args) { requested.push(args); return ok(); } },
  });
  const { promise: update, resolve } = Promise.withResolvers();
  const seller = farmEngine.withStall(async () => {
    await update;
    worker.status.farm.xiaotan.shelves[0].itemId = 16;
  });
  const action = worker.executePopupAction('下架', 'farm', { targetId: 1, itemId: 15 });
  try {
    assert.deepEqual(requested, []);
  } finally {
    resolve();
    await seller;
    assert.equal((await action).ok, false);
    assert.deepEqual(requested, []);
  }
});

test('空货架等到第三十秒才重读缺失库存，期间补齐的两区快照立即可用', async () => {
  for (const obtainedSnapshot of [false, true]) {
    const run = fixture({ options: { xtShelfSales: { 1: { cropId: 3 } } } });
    let snapshot;
    run.ctx.cgi.cachedCropWarehouse = () => snapshot;
    await run.run();
    assert.deepEqual(run.calls, [['stock'], ['stock', false, 1]]);
    run.advance(29);
    assert.equal(run.due(), false);
    await run.run();
    assert.equal(run.calls.length, 2);
    if (obtainedSnapshot) {
      snapshot = [[fruit(3, 42)], []];
      assert.equal(run.due(), true);
      await run.run();
      assert.deepEqual(run.calls.slice(2).map(([name]) => name), ['NCXTShowGoods']);
    } else {
      run.advance(1);
      assert.equal(run.due(), true);
      await run.run();
      assert.deepEqual(run.calls.slice(2), [['stock'], ['stock', false, 1]]);
    }
  }
});

test('两区库存读取相隔一分钟时，空货架在同轮使用已确认库存', async (t) => {
  let clock = 1000;
  t.mock.method(performance, 'now', () => clock);
  const routes = [];
  const client = new CgiClient({ now: () => 100_000_000, gtk: () => '', async fetch(url, init) {
    const route = new URL(url).pathname.split('/').at(-1);
    routes.push(route);
    if (route === 'cgi_farm_getusercrop') {
      const purchased = new URLSearchParams(init.body).has('buyway');
      if (purchased) clock += 60_000;
      return Response.json({ ecode: 0, crop: purchased ? [] : [fruit(3, 50)] });
    }
    return Response.json({ ecode: 0 });
  } });
  const run = fixture({ options: { xtShelfSales: { 1: { cropId: 3 } } } });
  run.ctx.cgi = client;
  await run.run();
  assert.deepEqual(routes, ['cgi_farm_getusercrop', 'cgi_farm_getusercrop', 'cgi_farm_xiaotan_showgoods']);
  assert.deepEqual(client.cachedCropWarehouse(STALL_CROP_WAREHOUSE), [[fruit(3, 8)], []]);
});

test('货架全量按等级分组，恰够才上架并按商品单价取整', async () => {
  for (const [level, count] of [[0, 40], [1, 42], [3, 42], [4, 44], [27, 58], [28, 60], [30, 60]]) {
    for (const amount of [count - 1, count]) {
      const run = fixture({ home: { shelf: [empty(level)] }, stock: ok({ crop: [fruit(3, amount)] }),
        options: { xtShelfSales: { 1: { cropId: 3, currency: '点券', priceMode: '最小' } } } });
      await run.run();
      assert.deepEqual(run.writes(), amount === count
        ? [['NCXTShowGoods', { shelf: 0, itemid: 3, num: count, type: 1, price: 0.3 }]] : [], 'level=' + level);
    }
  }
});

test('备选同量时按配置顺序，分区同号只取首条正库存', async () => {
  for (const [first, order, expected] of [[41, '3/8', 8], [0, '3/8', 3], [50, '8/3', 8], [50, '3/8', 3]]) {
    const run = fixture({ stock: ok({ crop: [fruit(3, first), fruit(8, 50)] }),
      extra: ok({ crop: [fruit(3, 100)] }),
      options: { xtShelfSales: { 1: { cropId: 25, fallbackCrops: order } } } });
    await run.run();
    assert.deepEqual(run.writes(), [['NCXTShowGoods', { shelf: 0, itemid: expected, num: 42, type: 1, price: 0.5 }]]);
  }
});

test('允许部分收购时超额行阻止领奖，后续正常行仍按原序号出售', async () => {
  const run = fixture({ home: { npc: [{ id: 3, max: 40, num: 41 }, { id: 18, max: 10, num: 8 }], gifttime: 0 },
    stock: ok({ crop: [fruit(3, 42), fruit(18, 42)] }), options: { autoSaleNpc: true } });
  await run.run();
  assert.deepEqual(run.writes(), [['NCXTSaleNPC', { itemid: 18, num: 2, index: 1, type: 1 }]]);
});

test('足量模式分别预检两项同号需求，第二笔按第一笔后的余量出售', async () => {
  const input = { home: { npc: [{ id: 3, max: 8, num: 0 }, { id: 3, max: 7, num: 1 }], gifttime: 0 },
    stock: ok({ crop: [fruit(3, 10)] }), options: { autoSaleNpc: true, xtNoFull: true } };
  const run = fixture(input);
  await run.run();
  assert.deepEqual(run.writes(), [
    ['NCXTSaleNPC', { itemid: 3, num: 8, index: 0, type: 1 }],
    ['NCXTSaleNPC', { itemid: 3, num: 2, index: 1, type: 1 }], ['NCXTNPCGift', {}],
  ]);
  const missing = fixture({ ...input, stock: ok({ crop: [] }) });
  await missing.run();
  assert.deepEqual(missing.writes(), []);
  const unknown = fixture({ ...input, write: { ok: false, data: null } });
  await unknown.run();
  assert.equal(unknown.writes().length, 1);
});

test('货架保留前两个 NPC 的果实位置，同号也占两位，第三项不影响选果', async () => {
  for (const [ids, expected] of [[[3, 3], 8], [[3], 3], [[12, 25, 3], 3], [[12, 25, 8], 8]]) {
    const run = fixture({ home: { npc: ids.map(id => ({ id })) }, stock: ok({ crop: [fruit(3, 50), fruit(8, 50)] }),
      options: { xtShelfSales: { 1: { cropId: ids[2] === 8 ? 12 : 3, fallbackCrops: '8' } } } });
    await run.run();
    assert.deepEqual(run.writes(), [['NCXTShowGoods', { shelf: 0, itemid: expected, num: 42, type: 1, price: 0.5 }]]);
  }
});
