import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { test } from 'node:test';
import { parseCrops, parseOtherXml } from '../src/qq/gamedata.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { buyFarmShopDecor, buyFarmShopStock, desktopCoinFishId, farmShopDecorRows, farmShopFishRows, farmShopPoolLevel, farmShopPrivileges, farmShopSeedRows } from '../src/workers/modules/farmShop.ts';

import { desktopFishStockChoices } from '../src/workers/modules/fishStock.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const xml = (filename) => readFileSync(new URL(`../../../xml/${filename}`, import.meta.url), 'utf8');
const crops = parseCrops(xml('crop.xml'), xml('NCdata_zh_CN.xml'));
const other = parseOtherXml(xml('other.xml'));
const metadata = {
  cropSeriesName: () => undefined,
  cropShopTags: (id) => ({ order: other.cropOrderIds.has(id), work: other.cropWorkIds.has(id) }),
};
const fullPrivileges = { yellow: true, vipLevel: 9 };
const fishes = Array.from(other.fishes.values());

test('鱼种目录先按有符号 32 位算毛利和净利，再折算每小时收益', () => {
  const fish_info = [
    { id: 1, output: 65536, sale: 65536, price: 5, cycle: '1,2,7200' },
    { id: 2, output: 65536, sale: 32768, price: 5, coupon_price: 2, cycle: '1,2,3600' },
  ];
  const { fishes } = parseOtherXml('<waterPool><![CDATA[' + JSON.stringify({ fish_info }) + ']]></waterPool>');
  assert.deepEqual([fishes.get(1).grossPerHour, fishes.get(1).moneyPerHour], [0, -2.5]);
  assert.deepEqual([fishes.get(2).grossPerHour, fishes.get(2).moneyPerHour], [-2147483648, 2147483646]);
});

test('鱼苗商店和放养列表独立检查农场等级、鱼池等级及各自的可见标志', () => {
  const base = { pool_lv: 12, price: 50, coupon_price: -1 };
  const fish_info = [1, 2, 0].map((show, index) => ({ ...base, id: index + 1, show }));
  fish_info.push({ ...base, id: 4, show: 1, lock_level: 3 });
  const catalog = parseOtherXml('<waterPool><![CDATA[' + JSON.stringify({ fish_info }) + ']]></waterPool>').fishes;
  const game = { fishes: () => [...catalog.values()], fish: (id) => catalog.get(id) };
  const shop = (pool) => farmShopFishRows(game.fishes(), 1, pool, 0);
  const choices = (pool) => desktopFishStockChoices(game, [], { user: { level: 1 } }, pool, 0);
  assert.deepEqual(shop(11), []);
  assert.deepEqual(choices(11), []);
  assert.deepEqual(shop(12).map(({ id, level, price, currency }) => [id, level, price, currency]), [[1, 0, 50, 'coins']]);
  assert.deepEqual(choices(12).map(({ id, price, currency }) => [id, price, currency]).sort((a, b) => a[0] - b[0]),
    [[1, 50, 'coins'], [2, 50, 'coins']]);
});

test('首次读取鱼种目录时，有解锁报价的小丑鱼仍出现在商店和指定放养候选', () => {
  const game = { fishes: () => fishes, fish: id => other.fishes.get(id) };
  const shop = farmShopFishRows(fishes, 0, 1, 0).find(row => row.id === 2);
  assert.equal(shop.name, '小丑鱼');
  assert.equal(shop.unlock.coins, 10000);
  const choices = desktopFishStockChoices(game, [], { user: { level: 0 } }, 1, 0);
  assert.ok(choices.some(row => row.id === shop.id && row.source === 'shop'));
});

test('鱼种 show 的完整位值和低 32 位分别控制自动选苗、商店与指定候选', () => {
  const base = { pool_lv: 1, price: 50, g_opt: '4294967297', pool_size: '4294967299' };
  const fish_info = [
    { ...base, id: 1, show: 1 },
    { ...base, id: 2, show: 2 },
    { ...base, id: 3, show: '4294967296', lock_money: '4294977296' },
    { ...base, id: 4, show: '-4294967295' },
    { ...base, id: 5, show: '-4294967295', coupon_price: '4294967298' },
    { ...base, id: 6, show: '4294967297' },
  ];
  const catalog = parseOtherXml('<waterPool><![CDATA[' + JSON.stringify({ fish_info }) + ']]></waterPool>').fishes;
  const game = { fishes: () => [...catalog.values()], fish: (id) => catalog.get(id) };
  assert.deepEqual(game.fishes().filter(({ stockVisible }) => stockVisible).map(({ id }) => id), [1, 2, 3, 5, 6]);
  assert.deepEqual(farmShopFishRows(game.fishes(), 1, 1, 0).map(({ id }) => id), [1, 5, 6]);
  assert.deepEqual(desktopFishStockChoices(game, [], { user: { level: 1 } }, 1, 0).map(({ id }) => id), [1, 2, 5, 6]);
  assert.equal(catalog.get(3).unlockCoins, 10000);
  assert.equal(catalog.get(5).couponPrice, 2);
  assert.equal(catalog.get(5).capacity, 3);
});

function mockCgi(replyFor) {
  const calls = [];
  return {
    calls,
    callNCOnce: async (action, params) => {
      calls.push([action, params]);
      const data = replyFor(action, params, calls.length);
      return { ok: true, message: 'ok', raw: JSON.stringify(data) ?? '', data };
    },
  };
}

test('七类种子恰好来自两份 XML 中 show=1 的 254 项，并保留晶土等级门槛', () => {
  const all = farmShopSeedRows(crops, 999, fullPrivileges, metadata);
  assert.deepEqual(Array.from({ length: 7 }, (_, land) => all.filter((crop) => crop.land === land).length), [194, 27, 10, 11, 4, 4, 4]);
  assert.equal(farmShopSeedRows(crops, 79, fullPrivileges, metadata).some(({ id }) => id === 5991), false);
  const purple = farmShopSeedRows(crops, 80, fullPrivileges, metadata).find(({ id }) => id === 5991);
  assert.equal(purple.price, 10500);
  assert.equal(purple.land, 4);
  assert.equal(purple.score, 90);
  assert.equal(all.find((row) => row.id === 5995).land, 5);
  assert.equal(all.find((row) => row.id === 5999).land, 6);
  assert.ok(all.some((row) => row.order));
  assert.ok(all.some((row) => row.work));
});

test('种子商店各土地从 1 编号，资格和币种标记按原版顺序显示', () => {
  const seed = { ...crops[0], name: '春花', shopVisible: true, seedLand: 0, level: 1, seedPrice: 99,
    seedCouponPrice: 8, yellowVipSeed: false, organicSeed: false, farmVipSeed: false };
  const rows = farmShopSeedRows([
    { ...seed, id: 73, yellowVipSeed: true, organicSeed: true, farmVipSeed: true },
    { ...seed, id: 16, level: 99 },
    { ...seed, id: 80, seedLand: 1, organicSeed: true, farmVipSeed: true },
    { ...seed, id: 12, farmVipSeed: true, seedCouponPrice: -1 },
  ], 5, fullPrivileges, metadata);
  assert.deepEqual(rows.map(({ id, ordinal, name, price }) => [id, ordinal, name, price]), [
    [73, 1, '[黄钻](点券)春花', 8], [80, 1, '[有机](点券)春花', 8], [12, 2, '[VIP]春花', 99],
  ]);
});

test('种子商店图鉴列区分未点亮、空心星和缺失历史', () => {
  const seed = { ...crops[0], id: 8, shopVisible: true, seedLand: 0, level: 1, seriesId: 0, harvestNum: 1, output: 2 };
  const label = (count) => farmShopSeedRows([seed], 1, fullPrivileges, metadata, new Map([[8, count]]))[0].bookLabel;
  assert.deepEqual([0, 1, 6, 14, 22, null].map(label),
    ['其他(未点亮)', '其他(☆☆☆)', '其他(★☆☆)', '其他(★★☆)', '其他(★★★)', '其他(未同步)']);
  const [named] = farmShopSeedRows([{ ...seed, seriesId: 7 }], 1, fullPrivileges,
    { ...metadata, cropSeriesName: () => '春花' }, new Map());
  assert.equal(named.bookLabel, '春花(未点亮)');
});

test('种子专享资格使用原版 farm index 字段，鱼池读取原版开通与等级字段', () => {
  const now = 1_800_000_000;
  assert.deepEqual(farmShopPrivileges({ user: { yellowstatus: 2, vip: 4, last_t: now + 1 } }, now), { yellow: true, vipLevel: 4 });
  assert.deepEqual(farmShopPrivileges({ user: { yellowstatus: 0, vip: 4, last_t: now } }, now), { yellow: false, vipLevel: 0 });
  const testCrops = [{ ...crops[0], shopVisible: true, seedLand: 1, level: 1, yellowVipSeed: true }, { ...crops[1], shopVisible: true, seedLand: 1, level: 1, farmVipSeed: true }];
  assert.equal(farmShopSeedRows(testCrops, 10, { yellow: false, vipLevel: 0 }, metadata).length, 0);
  assert.equal(farmShopSeedRows(testCrops, 10, fullPrivileges, metadata).length, 2);
  assert.equal(farmShopPoolLevel({ open: 1, reg: 1, lv: '0' }), 0);
  assert.equal(farmShopPoolLevel({ open: 0, reg: 1, lv: '8' }), undefined);
  assert.equal(farmShopPoolLevel({ open: 1, reg: 0, lv: '8' }), undefined);
});

test('鱼苗由可见性、农场和鱼池等级及农场 VIP 共同过滤，显示原版每小时指标', () => {
  const all = farmShopFishRows(fishes, 999, 999, 9);
  assert.equal(all.length, 29);
  const clownfish = all.find(({ id }) => id === 2);
  assert.equal(clownfish.price, 650);
  assert.equal(clownfish.moneyPerHour, (15 * 90 - 650) / 23);
  assert.equal(clownfish.expPerHour, 42 / 23);
  assert.deepEqual(clownfish.unlock, { coins: 10_000, crystals: '1,10|2,20|3,30' });
  assert.equal(all.some(({ id }) => id === 1), false);
  assert.equal(farmShopFishRows(fishes, 999, 0, 9).some(({ id }) => id === 102), false);
  assert.equal(farmShopFishRows(fishes, 999, 12, 9).find(({ id }) => id === 102).currency, 'coupons');
  const requiresVip = { ...fishes.find(({ id }) => id === 2), farmVip: true };
  assert.equal(farmShopFishRows([requiresVip], 999, 999, 1).length, 0);
  assert.equal(farmShopFishRows([requiresVip], 999, 999, 2).length, 1);
});

test('鱼苗商店先对完整目录做原版交换排序，隐藏高等级品种仍可影响同级顺序', () => {
  const base = fishes.find(({ id }) => id === 2);
  const table = [
    { ...base, id: 21, level: 3 }, { ...base, id: 22, level: 3 },
    { ...base, id: 23, level: 10, shopVisible: false }, { ...base, id: 24, level: 2 },
  ];
  assert.deepEqual(farmShopFishRows(table, 30, 30, 9).map(({ id, ordinal }) => [id, ordinal]), [[22, 1], [21, 2], [24, 3]]);
});

test('金币鱼苗遇明确锁定后先报价，确认一致才解锁并再次购买', async () => {
  const clownfish = farmShopFishRows(fishes, 100, 100, 9).find(({ id }) => id === 2);
  const locked = { code: -1, direction: '鱼苗还处于锁定状态' };
  const first = mockCgi(() => locked);
  const quote = await buyFarmShopStock(first, clownfish, 2);
  assert.equal(quote.purchased, 0);
  assert.deepEqual(quote.fishUnlock, clownfish.unlock);
  assert.deepEqual(first.calls, [['BuyFish', { fid: 2, num: 2 }]]);

  const current = mockCgi((action, _params, index) => action === 'Unlock' ? { code: 1, money: '-030', direction: '无法解锁' } :
    index === 1 ? locked : { code: 1, num: '02', name: '回包鱼', money: -120 });
  const logs = [];
  const result = await buyFarmShopStock(current, clownfish, 2, quote.fishUnlock, {
    onPurchaseBlocked: reason => logs.push(reason), onReceipt: message => logs.push(message),
  });
  assert.deepEqual(logs, ['鱼苗解锁失败', `解锁鱼苗 [${clownfish.name}] 成功  金币-030`, '购买鱼苗 [回包鱼]×02  金币-120']);
  assert.equal(result.ok, true);
  assert.equal(result.purchased, 2);
  assert.deepEqual(current.calls, [['BuyFish', { fid: 2, num: 2 }], ['Unlock', { fid: 2 }], ['BuyFish', { fid: 2, num: 2 }]]);

  const changed = mockCgi(() => locked);
  assert.deepEqual((await buyFarmShopStock(changed, clownfish, 2, { ...quote.fishUnlock, coins: 0 })).fishUnlock, quote.fishUnlock);
  assert.equal(changed.calls.length, 1);

  const rawOnly = {
    async callNCOnce() { return { ok: false, message: '购买失败', raw: '{"code":0,"info":"锁定"}', data: { code: 0 } }; },
  };
  assert.deepEqual((await buyFarmShopStock(rawOnly, clownfish, 2)).fishUnlock, quote.fishUnlock);
});

test('购苗回包省略 code 时，明确的鱼苗锁定提示仍可按已确认报价解锁', async () => {
  const fish = farmShopFishRows(fishes, 100, 100, 9).find(({ id }) => id === 2);
  const locked = { direction: '鱼苗已锁定，请先解锁' };
  const cgi = mockCgi((action, _params, index) => action === 'Unlock' ? { code: 1 } : index === 1 ? locked : { code: 1, num: 3 });
  assert.equal((await buyFarmShopStock(cgi, fish, 3, fish.unlock)).purchased, 3);
  assert.deepEqual(cgi.calls, [ ['BuyFish', { fid: 2, num: 3 }], ['Unlock', { fid: 2 }], ['BuyFish', { fid: 2, num: 3 }] ]);

  for (const first of [{ direction: '锁定' }, { direction: '鱼苗锁定已解除' },
    { direction: '鱼苗已锁定', code: 1, num: 3 }]) {
    const literal = mockCgi((action, _params, index) => action === 'Unlock' ? { code: 1 }
      : index === 1 ? first : { code: 1, num: 3 });
    await buyFarmShopStock(literal, fish, 3, fish.unlock);
    assert.deepEqual(literal.calls.map(([action]) => action), ['BuyFish', 'Unlock', 'BuyFish']);
  }
  const timeout = mockCgi(() => ({ direction: '鱼苗已锁定', ecode: -10000 }));
  await buyFarmShopStock(timeout, fish, 3, fish.unlock);
  assert.deepEqual(timeout.calls, [['BuyFish', { fid: 2, num: 3 }]]);
});

test('金币购苗经 CGI 读取长金额与原有数量文本', async () => {
  const fish = farmShopFishRows(fishes, 100, 100, 9).find(({ id }) => id === 2);
  const receipts = [];
  const cgi = new CgiClient({ now: () => 100_000, gtk: () => '', async fetch() {
    return new Response('{"code":1,"name":"小丑鱼","num":"02","money":9007199254740993}');
  } });
  assert.equal((await buyFarmShopStock(cgi, fish, 2, undefined, { onReceipt: label => receipts.push(label) })).purchased, 2);
  assert.deepEqual(receipts, ['购买鱼苗 [小丑鱼]×02  金币9007199254740993']);
});

test('金币解锁明确拒绝后再试一笔原购买，点券和未确认解锁各走独立路径', async () => {
  const catalog = farmShopFishRows(fishes, 100, 100, 9);
  const normal = catalog.find(({ id }) => id === 2);
  const paid = catalog.find(({ id }) => id === 102);
  const locked = { code: -1, direction: '鱼苗锁定' };
  const rejected = mockCgi((action) => action === 'Unlock' ? { code: 0, direction: '无法解锁' } : locked);
  const pause = [];
  assert.equal((await buyFarmShopStock(rejected, normal, 1, normal.unlock, { onPurchaseBlocked: (reason) => pause.push(reason) })).purchased, 0);
  assert.deepEqual(pause, ['鱼苗解锁失败']);
  assert.deepEqual(rejected.calls.map(([action]) => action), ['BuyFish', 'Unlock', 'BuyFish']);
  const escapedCalls = [];
  const escaped = { async callNCOnce(action) {
    escapedCalls.push(action);
    return { ok: false, raw: '{"direction":"\\u9501\\u5b9a"}', data: { direction: '锁定' }, message: '锁定' };
  } };
  assert.equal((await buyFarmShopStock(escaped, normal, 1, normal.unlock)).fishUnlock, undefined);
  assert.deepEqual(escapedCalls, ['BuyFish']);
  const timeout = mockCgi((action) => action === 'Unlock' ? { code: 1, ecode: -10000, msg: '解锁超时' } : locked);
  assert.equal((await buyFarmShopStock(timeout, normal, 1, normal.unlock)).purchased, 0);
  assert.deepEqual(timeout.calls.map(([action]) => action), ['BuyFish', 'Unlock']);
  const coupon = mockCgi(() => locked);
  assert.equal((await buyFarmShopStock(coupon, paid, 1, paid.unlock)).fishUnlock, undefined);
  assert.deepEqual(coupon.calls.map(([action]) => action), ['NCBuyDQ']);
});

test('金币超出原版鱼号范围时按 2 号目录报价并使用 2 号的解锁表单', async () => {
  const clownfish = fishes.find(({ id }) => id === 2);
  const stock = { ...clownfish, id: 138, level: 9, buyPrice: 5100, name: '原版替购条件鱼苗', unlockCoins: 30 };
  const rows = farmShopFishRows([clownfish, stock], 9, 0, 1);
  const row = rows.find(({ id }) => id === 138);
  assert.deepEqual(row.replacement, { id: 2, name: '小丑鱼', price: 650, unlock: rows.find(({ id }) => id === 2).unlock });
  assert.equal(desktopCoinFishId({ id: 4, level: 2 }, 1), 2);
  assert.equal(desktopCoinFishId({ id: 99, level: 5 }, 5), 99);
  const cgi = mockCgi((action, _params, index) => action === 'Unlock' ? { code: 1 }
    : index === 1 ? { code: 0, direction: '鱼苗锁定' } : { code: 1, num: 2 });
  assert.equal((await buyFarmShopStock(cgi, row, 2, row.replacement.unlock)).message, '已购买 小丑鱼 × 2');
  assert.deepEqual(cgi.calls, [['BuyFish', { fid: 2, num: 2 }], ['Unlock', { fid: 2 }], ['BuyFish', { fid: 2, num: 2 }]]);
});

test('授权切换禁止旧报价触发解锁，购苗暂停禁止发起新解锁', async () => {
  const row = farmShopFishRows(fishes, 9, 0, 1).find(({ id }) => id === 2);
  for (const changed of [false, true]) {
    let active = true;
    const cgi = mockCgi(() => {
      if (changed) active = false;
      return { code: 0, direction: '鱼苗锁定' };
    });
    const result = await buyFarmShopStock(cgi, row, 2, row.unlock, { active: () => active, fundsPaused: () => true });
    assert.match(result.message, changed ? /会话已变化/ : /农场已暂停/);
    assert.deepEqual(cgi.calls, [['BuyFish', { fid: 2, num: 2 }]]);
  }
});

test('种子和鱼苗购买沿各自的金币和点券动作，部分购买不发后续批次', async () => {
  const seed = farmShopSeedRows(crops, 999, fullPrivileges, metadata);
  const fish = farmShopFishRows(fishes, 999, 999, 9);
  const cgi = mockCgi((action, params) => ({ code: 1, num: params.num ?? params.number }));
  assert.equal((await buyFarmShopStock(cgi, seed.find(({ id }) => id === 5991), 2)).purchased, 2);
  assert.equal((await buyFarmShopStock(cgi, seed.find(({ id }) => id === 1302), 1001)).purchased, 1001);
  assert.equal((await buyFarmShopStock(cgi, fish.find(({ id }) => id === 2), 3)).purchased, 3);
  const paidFish = fish.find(({ id }) => id === 102);
  const logs = [];
  assert.equal((await buyFarmShopStock(cgi, paidFish, 4, undefined, { onReceipt: message => logs.push(message) })).purchased, 4);
  assert.deepEqual(logs, [`在【点券商店】购买鱼苗 [${paidFish.name}]×4 点券`]);
  assert.deepEqual(cgi.calls, [
    ['BuySeed', { cId: 5991, number: 2 }],
    ['NCBuyDQ', { tId: 1302, number: 1000, type: 1 }],
    ['NCBuyDQ', { tId: 1302, number: 1, type: 1 }],
    ['BuyFish', { fid: 2, num: 3 }],
    ['NCBuyDQ', { tId: 102, number: 4, type: 23 }],
  ]);
  const partial = mockCgi(() => ({ code: 1, num: 1 }));
  assert.equal((await buyFarmShopStock(partial, fish.find(({ id }) => id === 2), 2)).ok, false);
  assert.equal(partial.calls.length, 1);

  const couponSeed = seed.find(({ id }) => id === 1302);
  for (const [direction, reason] of [['没有足够的点券', '购买种子点券不足'], ['VIP用户才能购买', '购买种子需要农场 VIP'], ['当前繁忙', undefined]]) {
    const denied = mockCgi(() => ({ code: 0, direction }));
    const blocks = [];
    const result = await buyFarmShopStock(denied, couponSeed, 1001, undefined, { onPurchaseBlocked: (block) => blocks.push(block) });
    assert.equal(result.purchased, 0);
    assert.equal(denied.calls.length, 1);
    assert.deepEqual(blocks, reason ? [reason] : []);
  }
});

test('金币种子负码只补购一次单粒，以最终回包计数后结束订单', async () => {
  const seed = farmShopSeedRows(crops, 999, fullPrivileges, metadata).find(row => row.id === 5991);
  for (const [receipt, purchased] of [[{ code: 1, num: 1 }, 1], [{ code: 0, ecode: -2 }, 0], [{ code: 1, num: 2 }, 0]]) {
    const blocks = [];
    const cgi = mockCgi((_action, _form, index) => index === 1 ? { code: 0, ecode: '-2' } : receipt);
    const result = await buyFarmShopStock(cgi, seed, 3, undefined, { onPurchaseBlocked: reason => blocks.push(reason) });
    assert.deepEqual(cgi.calls, [['BuySeed', { cId: 5991, number: 3 }], ['BuySeed', { cId: 5991, number: 1 }]]);
    assert.deepEqual(blocks, [`购买种子【${seed.name}】失败`]);
    assert.equal(result.ok, false);
    assert.equal(result.purchased, purchased);
  }
  const timeout = mockCgi(() => ({ ecode: -10000 }));
  await buyFarmShopStock(timeout, seed, 3);
  assert.equal(timeout.calls.length, 1);
  const paused = mockCgi(() => ({ code: 1, num: 3 }));
  const stopped = await buyFarmShopStock(paused, seed, 3, undefined, { fundsPaused: () => true });
  assert.equal(stopped.purchased, 0);
  assert.deepEqual(paused.calls, []);
});

test('手动购种按单粒补购最终回包和各点券批次分别记录明细', async () => {
  const seed = { ...crops[0], name: '春花', seedLand: 0, level: 1, shopVisible: true, farmVipSeed: true,
    seedPrice: 20, seedCouponPrice: 0 };
  const [gold, paid] = farmShopSeedRows([seed, { ...seed, id: 1302, seedCouponPrice: 10 }], 5, fullPrivileges, metadata);
  const logs = [];
  const options = { onReceipt: message => logs.push(message) };
  const retry = mockCgi((_action, _form, index) => index === 1 ? { ecode: -1 } : {
    code: 1, num: '01', total: -20, seeds: [{ cName: '第一项' }, { cName: '第二项' }],
  });
  assert.equal((await buyFarmShopStock(retry, gold, 3, undefined, options)).purchased, 1);
  const batches = mockCgi((_action, _form, index) => index === 3 ? { code: 1, errorType: 'timeOut' } :
    { code: 1, coupon: index === 1 ? '-010000' : -10000, num: 9 });
  const result = await buyFarmShopStock(batches, paid, 2001, undefined, options);
  assert.equal(result.purchased, 2000);
  assert.equal(result.ok, false);
  assert.deepEqual(logs, ['在【商店】购买种子 [第一项]×1 金币-20',
    '在【点券商店】购买种子 [(点券)春花]×1000 点券-010000', '在【点券商店】购买种子 [(点券)春花]×1000 点券-10000']);
});

test('点券种子分批期间暂停时保留已购数量，恢复前不提交余量', async () => {
  const seed = farmShopSeedRows(crops, 999, fullPrivileges, metadata).find(row => row.id === 1302);
  let paused = false;
  const cgi = mockCgi(() => { paused = true; return { code: 1 }; });
  const result = await buyFarmShopStock(cgi, seed, 2001, undefined, { fundsPaused: () => paused });
  assert.equal(result.ok, false);
  assert.equal(result.purchased, 1000);
  assert.match(result.message, /1000\/2001/);
  assert.deepEqual(cgi.calls, [['NCBuyDQ', { type: 1, tId: 1302, number: 1000 }]]);
});

test('装饰有效期按服务器时间核对，购买仅提交已确认的未生效物品和最高金额', async () => {
  const now = 1_800_000_000;
  const catalog = [1, 2, 3, 4, 5].map((id) => ({ itemId: id, itemName: `装饰${id}`, price: 100, exp: id === 5 ? 0 : 20, score_rate: '5' }));
  const owned = { code: '1', items: [{ itemId: 1, validTime: now + 1 }, { itemId: 2, validTime: now }, { itemId: 4 }] };
  const rows = farmShopDecorRows(catalog, owned, now);
  assert.deepEqual(rows.map((row) => row.active), [true, false, false, null]);
  assert.equal(rows[0].pricePerExperience, 5);
  assert.equal(rows[0].score, 5);
  assert.ok(farmShopDecorRows(catalog, { error: '忙' }, now).every((row) => row.active === null));
  const cgi = mockCgi((action, params, index) => ({ ecode: index === 1 ? '0' : '1' }));
  assert.equal((await buyFarmShopDecor(cgi, rows, [1, 2, 3, 4], 199)).ok, false);
  assert.equal(cgi.calls.length, 0);
  const result = await buyFarmShopDecor(cgi, rows, [1, 2, 3, 4], 200);
  assert.equal(result.ok, false);
  assert.equal(result.purchased, 1);
  assert.deepEqual(cgi.calls, [['NCBuyItem', { itemId: 2 }], ['NCBuyItem', { itemId: 3 }]]);
});

test('装饰刷新只读持有状态，购前核价和切号重新取目录，丢弃旧会话迟到的回包', async () => {
  const calls = [];
  let price = 20;
  let expiry = 100;
  let intercept;
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { loggedIn: true }, ranchAuthRevision: 1, farmNowSec: () => 100,
    cgi: { async callNC(action) {
      calls.push(action);
      if (intercept) return intercept(action);
      const data = action === 'NCItems' ? [{ itemId: 7, itemName: '花盆', price, exp: 1 }]
        : { code: 1, items: [{ itemId: 7, validTime: expiry }] };
      return { ok: true, data };
    } },
  });
  assert.equal((await worker.shopFarmDecor()).rows[0].active, false);
  price = 30;
  expiry = 200;
  const refreshed = (await worker.shopFarmDecor()).rows[0];
  assert.deepEqual([refreshed.active, refreshed.price], [true, 20]);
  assert.equal((await worker.shopFarmDecor(true)).rows[0].price, 30);
  assert.deepEqual(calls, ['NCItems', 'MyItems', 'MyItems', 'NCItems', 'MyItems']);

  for (const delayed of ['MyItems', 'NCItems']) {
    let finish;
    intercept = action => {
      assert.equal(action, delayed);
      return new Promise(resolve => { finish = resolve; });
    };
    const pending = worker.shopFarmDecor(delayed === 'NCItems');
    worker.ranchAuthRevision++;
    intercept = undefined;
    price++;
    assert.equal((await worker.shopFarmDecor()).rows[0].price, price);
    finish({ ok: false, authExpired: true, message: '旧授权' });
    assert.deepEqual((await pending).rows, []);
    assert.equal((await worker.shopFarmDecor()).rows[0].price, price);
  }
});

test('同会话装饰库存缺行沿用有效期，明确到期、目录移除和切号分别清除旧结果', async () => {
  const pot = { itemId: 7, itemName: '花盆', price: 20, exp: 1 };
  let catalog = [pot];
  let owned = [{ itemId: 7, validTime: 200 }];
  let now = 100;
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { loggedIn: true }, ranchAuthRevision: 1, farmNowSec: () => now,
    cgi: { async callNC(action) {
      return action === 'NCItems' ? { ok: true, data: catalog }
        : { ok: owned !== null, data: { code: 1, items: owned } };
    } },
  });
  const active = async fresh => (await worker.shopFarmDecor(fresh)).rows[0]?.active;
  assert.equal(await active(), true);
  owned = null;
  assert.equal(await active(), null);
  owned = [];
  assert.equal(await active(true), true);
  now = 200;
  assert.equal(await active(), false);
  owned = [{ itemId: 7, validTime: 500 }];
  assert.equal(await active(), true);
  owned = [{ itemId: 7, validTime: 0 }];
  assert.equal(await active(), false);
  owned = [{ itemId: 7, validTime: 500 }];
  assert.equal(await active(), true);
  catalog = [];
  owned = [];
  assert.equal(await active(true), undefined);
  catalog = [pot];
  assert.equal(await active(), false);
  owned = [{ itemId: 7, validTime: 500 }];
  assert.equal(await active(), true);
  worker.ranchAuthRevision++;
  owned = [];
  assert.equal(await active(), false);
});

test('装饰有效期同号库存按回包后行覆盖，比较有符号的低 32 位', () => {
  const catalog = [1, 2, 3, 4].map(itemId => ({ itemId, itemName: '装饰', price: 50, exp: 10 }));
  const owned = { code: 1, items: [
    { itemId: 1, validTime: 200 }, { itemId: 1, validTime: 100 },
    { itemId: 2, validTime: '2147483647' }, { itemId: 3, validTime: '2147483648' },
    { itemId: 4, validTime: 4294967397 },
  ] };
  const rows = farmShopDecorRows(catalog, owned, 100);
  assert.deepEqual(rows.map(({ validTime, active }) => [validTime, active]),
    [[100, false], [2147483647, true], [-2147483648, false], [101, true]]);
});

test('装饰目录同号行分别报价，有效期仅属于首条目录记录', async () => {
  const catalog = [20, 50].map(price => ({ itemId: 7, itemName: '装饰', price, exp: 1 }));
  const list = items => farmShopDecorRows(catalog, { code: 1, items }, 100);
  const owned = [{ itemId: 7, validTime: 200 }];
  assert.deepEqual(list(owned).map(row => [row.occurrence, row.price, row.active]), [[0, 20, true], [1, 50, false]]);
  assert.equal(farmShopDecorRows([{ ...catalog[0], exp: 0 }, catalog[1]], { code: 1, items: owned }, 100)[0].active, false);
  const cgi = mockCgi(() => ({ ecode: 0 }));
  const order = (rows, ids, cap, occurrences) => buyFarmShopDecor(cgi, rows, ids, cap, {}, occurrences);
  assert.equal((await order(list(owned), [7], 20, [1])).ok, false);
  assert.equal((await order(list([]), [7, 7], 40, [0, 0])).ok, false);
  assert.deepEqual(cgi.calls, []);
  assert.equal((await order(list([]), [7, 7], 70, [1, 0])).purchased, 2);
  assert.deepEqual(cgi.calls, [['NCBuyItem', { itemId: 7 }], ['NCBuyItem', { itemId: 7 }]]);
});

test('装饰按 ecode 统计成交，逐笔日志按 code 读取回包名称、经验及金币', async () => {
  const rows = [1, 2, 3, 4, 5].map(id => ({ id, name: '目录名', price: 20, active: false }));
  const receipts = [
    { ecode: '0', code: 1, itemName: '花园', exp: 3, money: -20 },
    { ecode: '00', code: 1, itemName: '喷泉', exp: '7', money: '-30' },
    { ecode: 0, code: 0 },
    { ecode: 0, code: 1, errorType: 'timeOut' },
  ];
  const logs = [];
  const cgi = mockCgi((_action, _params, index) => receipts[index - 1]);
  const result = await buyFarmShopDecor(cgi, rows, [1, 2, 3, 4, 5], 100, { onReceipt: message => logs.push(message) });
  assert.deepEqual(logs, ['在【商店】购买装饰 [花园] 经验+3 金币-20', '在【商店】购买装饰 [喷泉] 经验+7 金币-30']);
  assert.deepEqual(cgi.calls.map(([, form]) => form.itemId), [1, 2, 3, 4]);
  assert.equal(result.purchased, 2);
  assert.equal(result.ok, false);
});

test('农场装饰按用户确认顺序提交，继续处理明确拒绝后的选中行，遇到超时停止', async () => {
  const now = 1_800_000_000;
  const catalog = [1, 2, 3, 4, 5].map(itemId => ({ itemId, itemName: `装饰${itemId}`, price: 50, exp: 10 }));
  const rows = farmShopDecorRows(catalog, { code: 1, items: [{ itemId: 2, validTime: now }] }, now);
  const cgi = mockCgi((_action, { itemId }) => itemId === 4 ? { ecode: -1, msg: '金币不足' }
    : itemId === 3 ? { ecode: -10000 } : { ecode: 0 });
  const result = await buyFarmShopDecor(cgi, rows, [4, 2, 4, 3, 5, 1], 250);
  assert.equal(result.ok, false);
  assert.equal(result.purchased, 1);
  assert.match(result.message, /装饰3.*购买结果未确认/);
  assert.deepEqual(cgi.calls.map(([, form]) => form.itemId), [4, 2, 3]);
});
