import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { test } from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { parseAnimals } from '../src/qq/gamedata.ts';
import { RanchCanClock } from '../src/workers/modules/ranchCanClock.ts';
import { RanchAtlas } from '../src/workers/modules/ranchAtlas.ts';
import { ranchHourlyRates } from '../src/workers/modules/ranchHourlyRates.ts';
import { buyRanchShopAnimal, buyRanchShopDecor, parseRanchShopPurchase, ranchShopAccount, ranchShopAnimalRows, ranchShopDecorRows } from '../src/workers/modules/ranchShop.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const allAnimals = parseAnimals(readFileSync(new URL('../../../xml/animal.xml', import.meta.url), 'utf8'));
const now = 1_800_000_000;

test('普通动物的小时收益先以 32 位整数计算，金钻物种跳过计算', () => {
  const animal = { nextTimes: [0, 0, 1, 1, 0, 3600] };
  const quote = { price: 300, productprice: 300, byproductprice: 2 ** 30, output: 2, harvestpExp: 0, harvestbExp: 2 ** 31 - 5 };
  assert.deepEqual(ranchHourlyRates(animal, quote), { moneyPerHour: -(2 ** 31), expPerHour: -(2 ** 31) });
  assert.deepEqual(ranchHourlyRates({ ...animal, goldDiamond: true }, quote), { moneyPerHour: 0, expPerHour: 0 });
  assert.deepEqual(ranchHourlyRates({ nextTimes: [0, 0, 0, 1, 0, 4465783] }, { ...quote,
    price: 0, productprice: 101757798, harvestpExp: 101757798 }), { moneyPerHour: 82029.97610945269, expPerHour: 82029.97610945269 });
});

test('原目录四种金钻动物登记带前缀的名称，均不进入智能罐头候选', () => {
  const gold = allAnimals.filter(row => row.goldDiamond);
  assert.deepEqual(gold.map(row => row.name).sort(), ['(金钻)金钱龟', '(金钻)金钻貔貅', '(金钻)树蛙', '(金钻)蜂猴'].sort());
  const data = { animal: id => allAnimals.find(row => row.id === id) };
  const due = id => new RanchCanClock().due({ serverTime: { time: now }, animal: [
    { cId: id, buyTime: now - 60, status: 2, statusNext: 3, growTimeNext: 3 },
  ] }, now, data);
  assert.deepEqual(gold.map(row => due(row.id)), [false, false, false, false]);
  assert.equal(due(-1), false);
  assert.equal(due(allAnimals.find(row => !row.goldDiamond && !row.name.includes('金钻')).id), true);
});
const pastureShops = { animals: allAnimals, animalSeriesName: (id) => id === 15 ? '测试图鉴' : undefined };

test('罐头巡检遇到目录缺项时结束本轮扫栏', async () => {
  const known = allAnimals.find(row => !row.goldDiamond && !row.name.includes('金钻'));
  const data = { animal: id => id === known.id ? known : undefined };
  const ok = data => ({ ok: true, data });
  const bag = ok([{ type: 7, tId: 1, amount: 3 }]);
  for (const [ids, expected] of [[[known.id, -1, known.id], [1]], [[-1, known.id], []]]) {
    const clock = new RanchCanClock();
    clock.observe('MCTool', ok([{ type: 7, id: 1, effect: 10 }]));
    clock.observe('MCGetBag', bag);
    const home = { serverTime: { time: now }, animal: ids.map((cId, index) => ({
      cId, serial: index + 1, buyTime: now - 30, status: 2, statusNext: 3, growTimeNext: 5,
    })) };
    const sent = [];
    const cgi = { callMC: async (_, form) => { sent.push(form.serial); return ok({ ecode: 0 }); },
      getPasturePackage: async () => { sent.push('bag'); return bag; } };
    assert.equal(clock.due(home, now, data), expected.length > 0);
    const inspect = () => clock.inspect(home, data, cgi, '123', () => now, () => true, () => true, () => {});
    assert.equal(await inspect(), 'idle');
    assert.equal(await inspect(), 'idle');
    assert.deepEqual(sent, expected);
  }
});
const offer = (cId, fields = {}) => ({ cId, price: 200, goldprice: 10, productprice: 400, byproductprice: 25, harvestpExp: 20, harvestbExp: 4, output: 3, ...fields });

function mockCgi(replyFor) {
  const calls = [];
  const callMCOnce = async (action, data) => {
    calls.push([action, data]);
    return { ok: true, message: 'ok', raw: '', data: replyFor(action, data, calls.length) };
  };
  return {
    calls,
    callMCOnce,
    buyAnimal: async (cId, number, cType, beforeAmendedReceipt) => {
      const reply = await callMCOnce('BuyAnimal', { cId, number, cType });
      beforeAmendedReceipt?.(reply);
      return reply;
    },
  };
}

test('同编号的高等级记录排到首位后只取得历史，商店只显示有报价的原始行', () => {
  const low = { ...allAnimals.find(row => row.id === 6010), level: 1, name: '报价行' };
  const high = { ...low, level: 12, name: '历史行' };
  const result = ranchShopAnimalRows({ ...pastureShops, animals: [low, high] }, [offer(low.id)], 20, true, now,
    [{ cId: 10000 + low.id, harvest: 20 }]);
  assert.deepEqual(result.map(({ name, bookStars }) => [name, bookStars]), [['报价行', 0]]);
});

test('报价编号取低位，同号后续行更新价格且保留已登记的黄钻条件', () => {
  const catalog = [offer('4294973306', { isvip: '+$1' }), offer(6010, { price: 215 })];
  const atlas = new RanchAtlas();
  atlas.rememberCatalog(catalog, allAnimals, now);
  for (const source of [now, atlas.catalogRates]) {
    assert.deepEqual(ranchShopAnimalRows(pastureShops, catalog, 10, false, source), []);
    const [row] = ranchShopAnimalRows(pastureShops, catalog, 10, true, source);
    assert.deepEqual([row.id, row.yellow, row.price], [6010, true, 215]);
  }
  assert.deepEqual(ranchShopAnimalRows(pastureShops, [offer(6010)], 10, false, atlas.catalogRates), []);
  const [ordinary] = ranchShopAnimalRows(pastureShops, [offer('4294973306', { isvip: '4294967297' })], 10, false, now);
  assert.deepEqual([ordinary.id, ordinary.yellow], [6010, false]);
});

test('原版窝棚使用精确 XML 名称，按可买商品、有效期、等级及黄钻资格过滤', () => {
  assert.equal(allAnimals.filter((row) => row.shopHouse === 'wo').length, 918);
  assert.equal(allAnimals.filter((row) => row.shopHouse === 'pe').length, 666);
  const variants = allAnimals.map((row) => {
    if (row.id === 6005) return { ...row, purchaseDeadline: now - 1 };
    if (row.id === 6007) return { ...row, purchaseDeadline: now };
    return row;
  });
  const specialHouse = allAnimals.find((row) => !row.shopHouse);
  const catalog = [offer(6010), offer(6009, { isvip: '1' }), offer(6007), offer(6005), offer(specialHouse.id), offer(999_999)];
  assert.deepEqual(ranchShopAnimalRows({ ...pastureShops, animals: variants }, catalog, 1, true, now).map((row) => row.id), [6010]);
  assert.deepEqual(ranchShopAnimalRows({ ...pastureShops, animals: variants }, catalog, 10, false, now).map((row) => row.id), [6007, 6010]);
  const offers = ranchShopAnimalRows({ ...pastureShops, animals: variants }, catalog, 10, true, now);
  assert.deepEqual(offers.map(({ id, house, purchaseType, yellow, price }) => ({ id, house, purchaseType, yellow, price })), [
    { id: 6007, house: 'wo', purchaseType: 2, yellow: false, price: 200 },
    { id: 6009, house: 'pe', purchaseType: 2, yellow: true, price: 200 },
    { id: 6010, house: 'pe', purchaseType: 2, yellow: false, price: 200 },
  ]);
  assert.equal(ranchShopAnimalRows(pastureShops, { animals: catalog }, 100, true, now), undefined);
});

test('牧场经验边界和牧场自己的黄钻状态与原版相同', () => {
  assert.deepEqual(ranchShopAccount({ user: { exp: 0, yellowstatus: 0 } }), { level: 0, yellow: false });
  assert.deepEqual(ranchShopAccount({ user: { exp: '10999', yellowstatus: '2' } }), { level: 9, yellow: true });
  assert.deepEqual(ranchShopAccount({ user: { exp: 11000, level: 8, yellowstatus: 0 } }), { level: 10, yellow: false });
  assert.deepEqual(ranchShopAccount({ user: { level: 6 } }), { level: 0, yellow: undefined });
  assert.equal(ranchShopAccount({ user: { yellowstatus: '$100000000' } }).yellow, true);
  assert.equal(ranchShopAccount({ user: { yellowstatus: false }, 'user.yellowstatus': 2 }).yellow, false);
});

test('幼崽小时收益、售价、图鉴星级取原版公式及历史记录', () => {
  const animals = pastureShops.animals.map((row) => row.id === 6010 ? { ...row, seriesId: 15 } : row);
  for (const [harvest, expected] of [[0, 0], [7, 0], [8, 1], [11, 1], [12, 2], [19, 2], [20, 3]]) {
    const [row] = ranchShopAnimalRows({ ...pastureShops, animals }, [offer(6010)], 1, true, now, [{ cId: 6010, harvest, scrounge: 1000 }]);
    assert.equal(row.bookStars, expected);
    assert.equal(row.bookLabel, '测试图鉴(' + (harvest ? ['☆☆☆', '★☆☆', '★★☆', '★★★'][expected] : '未点亮') + ')');
    assert.equal(row.series, '测试图鉴');
    assert.equal(row.sellPrice, 400);
    assert.equal(row.moneyPerHour, (2 * 25 * 3 + 400 - 200) / 8);
    assert.equal(row.expPerHour, (2 * (4 + 5) + 20) / 8);
  }
  const [incomplete] = ranchShopAnimalRows(pastureShops, [{ cId: 6010, price: 200 }], 1, true, now, [{ cId: 6010 }]);
  assert.equal(incomplete.bookStars, null);
  assert.equal(incomplete.sellPrice, 0);
  assert.equal(incomplete.moneyPerHour, -200 / 8);
  assert.equal(incomplete.expPerHour, 2 * 5 / 8);
  const [converted] = ranchShopAnimalRows(pastureShops, [offer(6010, {
    price: '9007199254741192', goldprice: '+$10000000a', productprice: '+$190', byproductprice: 24.5, output: '4294967299', harvestpExp: 'bad', harvestbExp: true,
  })], 1, true, now);
  assert.equal(converted.sellPrice, 400);
  assert.deepEqual([converted.price, converted.goldPrice], [200, 10]);
  for (const price of [null, 'bad', 4294967295]) {
    assert.deepEqual(ranchShopAnimalRows(pastureShops, [offer(6010, { price })], 1, true, now), []);
  }
  assert.equal(converted.moneyPerHour, (2 * 24 * 3 + 400 - 200) / 8);
  assert.equal(converted.expPerHour, 2 * (1 + 5) / 8);
});

test('购崽失败后只在改购一只的分支比较单价，并独立检查最后回包的原文', async () => {
  const denied = { errorCode: -2, direction: '请求被拒' };
  const level = { errorCode: -7, direction: '等级不符' };
  const accepted = { errorCode: 0, num: 1 };
  for (const [type, count, funds, receipts, hits] of [
    [1, 2, { coins: 199 }, [denied, accepted], ['金币']],
    [1, 2, { coins: 200 }, [denied, denied], []],
    [2, 2, { coins: 0, gold: 9 }, [denied, level], ['金钻', '回包']],
    [2, 2, { coins: 0, gold: 10 }, [level, denied], []],
    [1, 1, { coins: 0 }, [denied], []],
    [1, 1, { coins: 0 }, [level], ['回包']],
    [1, 2, {}, [denied, denied], []],
    [2, 2, { gold: 0 }, [denied, { errorCode: -11015, direction: '不足' }], []],
  ]) {
    const messages = [];
    const numbers = [];
    const cgi = { buyAnimal: async (_id, number, _type, beforeAmendedReceipt) => {
      numbers.push(number);
      const data = receipts[numbers.length - 1];
      const reply = { ok: data.errorCode >= 0, data, raw: JSON.stringify(data), message: data.direction ?? 'ok' };
      beforeAmendedReceipt?.(reply);
      return reply;
    } };
    await buyRanchShopAnimal(cgi, { id: 31, name: '肉鸡', purchaseType: type, price: 200, goldPrice: 10 },
      count, 200, () => true, { balance: () => funds, recover: message => messages.push(message) });
    assert.deepEqual(numbers, count === 1 ? [1] : [2, 1]);
    assert.equal(messages.length, hits.length);
    hits.forEach((hit, index) => assert.ok(messages[index].includes(hit)));
  }
});

test('新购买单需要明确报价，兼容旧客户端的幼崽和装饰购买单', () => {
  assert.deepEqual(parseRanchShopPurchase({ cId: '6007', num: '2', cType: 1 }), { kind: 'animal', id: 6007, count: 2 });
  assert.deepEqual(parseRanchShopPurchase({ cId: 6007 }), { kind: 'animal', id: 6007, count: 1 });
  assert.deepEqual(parseRanchShopPurchase({ itemId: '13' }), { kind: 'decor', ids: [13] });
  assert.deepEqual(parseRanchShopPurchase({ kind: 'animal', id: 6007, count: 99, maxUnitPrice: 10 }), { kind: 'animal', id: 6007, count: 99, maxUnitPrice: 10 });
  assert.deepEqual(parseRanchShopPurchase({ kind: 'decor', ids: [12], maxPrice: 200 }), { kind: 'decor', ids: [12], maxPrice: 200 });
  assert.equal(parseRanchShopPurchase({ kind: 'animal', id: 6007, count: 1 }), undefined);
  assert.equal(parseRanchShopPurchase({ cId: 6007, num: 100 }), undefined);
  assert.equal(parseRanchShopPurchase({ cId: 6007, num: 1, itemId: 13 }), undefined);
});

test('手动批量购崽明确拒绝后仅补发一只，并按原始订单报告实得数量', async () => {
  const [row] = ranchShopAnimalRows(pastureShops, [offer(6007)], 10, false, now);
  const cgi = mockCgi((_action, _args, attempt) => attempt === 1 ? { errorCode: -2 } : { errorCode: 0, num: 1 });
  const result = await buyRanchShopAnimal(cgi, row, 3);
  assert.deepEqual(cgi.calls.map(([, params]) => params.number), [3, 1]);
  assert.equal(result.purchased, 1);
  assert.equal(result.ok, false);
  assert.match(result.message, /1\/3/);
  for (const receipt of [{ errorCode: -2 }, { errorCode: -11015 }, { errorCode: -10000 }, { errorCode: -2, errorType: 'timeout' }]) {
    const rejected = mockCgi(() => receipt);
    assert.equal((await buyRanchShopAnimal(rejected, row, 3)).purchased, 0);
    assert.equal(rejected.calls.length, receipt.errorCode === -11015 ? 1 : 2);
  }
  const changed = mockCgi(() => ({ errorCode: -2 }));
  await buyRanchShopAnimal(changed, row, 3, row.price, () => !changed.calls.length);
  assert.equal(changed.calls.length, 1);
});

test('购崽回执读取 num 的有符号低 32 位，改单按最后一笔数量确认', async () => {
  const [row] = ranchShopAnimalRows(pastureShops, [offer(6007)], 10, false, now);
  for (const [num, expected] of [['+$100000002', 2], [2.5, 2], ['9007199254740993', 1],
    [4294967295, undefined], [undefined, undefined], ['bad', undefined], ['+$100000003', undefined]]) {
    const cgi = mockCgi(() => ({ errorCode: 0, num }));
    const result = await buyRanchShopAnimal(cgi, row, 2);
    assert.equal(result.purchased, expected ?? 0);
    assert.equal(result.ok, expected === 2);
    assert.equal(cgi.calls.length, 1);
  }
  const retry = mockCgi((_action, _args, attempt) => attempt === 1 ? { errorCode: -2 } : { errorCode: 0, num: '+$100000002' });
  assert.equal((await buyRanchShopAnimal(retry, row, 3)).purchased, 0);
  assert.deepEqual(retry.calls.map(([, params]) => params.number), [3, 1]);
});

test('幼崽购买使用原版商品 cType 和 1–99 限制，报价上涨及未知回执均停止', async () => {
  const [row] = ranchShopAnimalRows(pastureShops, [offer(6007)], 10, false, now);
  const cgi = mockCgi((_action, args) => ({ errorCode: 0, num: args.number }));
  for (const [count, price] of [[0, 200], [100, 200], [2, 199]]) assert.equal((await buyRanchShopAnimal(cgi, row, count, price)).ok, false);
  assert.equal(cgi.calls.length, 0);
  assert.equal((await buyRanchShopAnimal(cgi, row, 99, 200)).purchased, 99);
  assert.equal((await buyRanchShopAnimal(cgi, row, 2)).purchased, 2);
  assert.deepEqual(cgi.calls, [
    ['BuyAnimal', { cId: 6007, number: 99, cType: 2 }], ['BuyAnimal', { cId: 6007, number: 2, cType: 2 }],
  ]);
  for (const receipt of [{ num: 2 }, { errorCode: -11015, num: 2 }, { errorCode: 0, num: 5 }, { errorCode: 0, num: 1 }]) {
    const oneCall = mockCgi(() => receipt);
    const result = await buyRanchShopAnimal(oneCall, row, 2, 200);
    assert.equal(result.ok, false);
    assert.equal(result.purchased, receipt.num === 1 ? 1 : 0);
    assert.equal(oneCall.calls.length, 1);
  }
});

test('装饰有效期用 itemValidTime，商城过滤零价，选购总价及已生效状态变化时暂停', async () => {
  const catalog = [
    { itemId: 11, price: '120', exp: '20', itemName: '生效装饰' }, { itemId: 12, price: 200, exp: 20, itemName: '过期装饰' },
    { itemId: 13, price: 300, exp: 0, itemName: '未购装饰' }, { itemId: 14, price: 0, exp: 15, itemName: '隐藏装饰' },
    { itemId: 15, price: 400, exp: 40, itemName: '有效期未同步' },
  ];
  const owned = [{ itemId: 11, itemValidTime: now + 1 }, { itemId: 12, itemValidTime: now }, { itemId: 15, validTime: now + 1 }];
  const rows = ranchShopDecorRows(catalog, owned, now);
  assert.deepEqual(rows.map(({ id, active, validTime, pricePerExperience }) => [id, active, validTime, pricePerExperience]), [
    [11, true, now + 1, 6], [12, false, now, 10], [13, false, 0, null], [15, null, 0, 10],
  ]);
  assert.equal(ranchShopDecorRows(catalog, undefined, now).every(({ active }) => active === null), true);
  const cgi = mockCgi(() => ({ ecode: '0', code: 1 }));
  for (const [ids, price] of [[[11], 500], [[12, 13], 499], [[15], 500]]) {
    assert.equal((await buyRanchShopDecor(cgi, rows, ids, price)).ok, false);
  }
  assert.equal(cgi.calls.length, 0);
  assert.equal((await buyRanchShopDecor(cgi, rows, [11, 12, 13, 13], 500)).purchased, 2);
  assert.deepEqual(cgi.calls, [
    ['MCBuyItem', { yellow: 0, skinBool: 0, itemId: 12, msgBool: 0 }], ['MCBuyItem', { yellow: 0, skinBool: 0, itemId: 13, msgBool: 0 }],
  ]);
  assert.equal((await buyRanchShopDecor(cgi, rows, [13])).purchased, 1);
  const partial = mockCgi((_action, _args, index) => index === 1 ? { ecode: 0 } : { ecode: 0, code: 2 });
  assert.equal((await buyRanchShopDecor(partial, rows, [12, 13], 500)).purchased, 2);
  assert.equal(partial.calls.length, 2);
});

test('同编号装饰逐行计价，有效期只写首行，隐藏行仍占同号序号', async () => {
  const catalog = [[7, 0], [7, 12], [7, 20], [8, 30], [8, 40], [9, -5]].map(([itemId, price]) =>
    ({ itemId, price, itemName: String(price), exp: 1 }));
  const owned = [7, 8].map(itemId => ({ itemId, itemValidTime: now + 60 }));
  const rows = ranchShopDecorRows(catalog, owned, now);
  assert.deepEqual(rows.map(row => [row.id, row.occurrence, row.price, row.active]), [
    [7, 1, 12, false], [7, 2, 20, false], [8, 0, 30, true], [8, 1, 40, false], [9, 0, -5, false],
  ]);
  const cgi = mockCgi(() => ({ ecode: 0, code: 1 }));
  const buy = (ids, occurrences, price) => buyRanchShopDecor(cgi, rows, ids, price, {}, occurrences);
  for (const [ids, occurrences, price] of [[[7], undefined, 20], [[7], [0], 20], [[7, 7], [1, 1], 24],
    [[7, 7], [2, 1], 31], [[9], [0], 1]]) {
    assert.equal((await buy(ids, occurrences, price)).ok, false);
  }
  assert.deepEqual(cgi.calls, []);
  const order = { kind: 'decor', ids: [7, 8, 8, 7], occurrences: [2, 0, 1, 1], maxPrice: 72 };
  assert.deepEqual(parseRanchShopPurchase(order), order);
  assert.equal(parseRanchShopPurchase({ ...order, occurrences: [2] }), undefined);
  assert.equal((await buy(order.ids, order.occurrences, order.maxPrice)).purchased, 3);
  assert.deepEqual(cgi.calls.map(([, form]) => form.itemId), [7, 8, 7]);
});

test('装饰名称按文本读取，空名称首行保留有效期和同号回执名称', async () => {
  const raw = '[{"itemId":7,"price":1},{"itemId":7,"price":10,"itemName":"  次行  "},' +
    '{"itemId":8,"price":1,"itemName":1e-6},{"itemId":9,"price":1,"itemName":9007199254740993}]';
  const cgi = new CgiClient({ now: () => now * 1000, gtk: () => '', fetch: async () => new Response(raw) });
  const catalog = await cgi.callMC('MCItems', {});
  const rows = ranchShopDecorRows(catalog.data, [{ itemId: 7, itemValidTime: now + 60 }], now);
  assert.deepEqual(rows.map(r => [r.name, r.active]), [['', true], ['  次行  ', false], ['1E-6', false], ['9007199254740993', false]]);
  const messages = [];
  const result = await buyRanchShopDecor(mockCgi(() => ({ ecode: 0, code: 1 })), rows, [7], 10,
    { onReceipt: msg => messages.push(msg) }, [1]);
  assert.equal(result.purchased, 1);
  assert.deepEqual(messages, ['购买装饰 [] 经验+0 金币0']);
});

test('装饰逐笔成交按 ecode 文本精确等于零，传输失败或超时结束批次', async () => {
  const rows = ranchShopDecorRows([1, 2].map(itemId => ({ itemId, price: 5, itemName: String(itemId) })), [], now);
  for (const [body, status, purchased, rejected, count] of [
    ['{"ecode":0.5}', 200, 2, 0, 2], ['{"ecode":"0"}', 200, 2, 0, 2],
    ['{"ecode":"00"}', 200, 0, 2, 2], ['{"ecode":-0.5}', 200, 0, 2, 2],
    ['{"ecode":1e-6}', 200, 0, 2, 2], ['{"ecode":0.5,"errorType":"timeout"}', 200, 0, 0, 1],
    ['{"ecode":-7}', 503, 0, 0, 1], ['{}', 200, 0, 0, 1],
  ]) {
    let requests = 0;
    const cgi = new CgiClient({ now: () => now * 1000, gtk: () => '', fetch: async () => {
      requests++;
      return new Response(body, { status });
    } });
    cgi.setPacing(false);
    let failures = 0;
    const result = await buyRanchShopDecor(cgi, rows, [1, 2], 10, { onRejected: async n => { failures = n; } });
    assert.deepEqual([result.purchased, failures, requests], [purchased, rejected, count], body);
  }
});

test('装饰逐笔日志取目录首个同编号名称，成交数量独立按 ecode 确认', async () => {
  const rows = ranchShopDecorRows(['首行', '次行'].map((itemName, i) => ({ itemId: 7, itemName, price: i * 10, exp: 1 })), [], now);
  const messages = [];
  const buy = reply => buyRanchShopDecor(mockCgi(() => reply), rows, [7], 10, { onReceipt: msg => messages.push(msg) }, [1]);
  assert.equal((await buy({ code: '+$1', ecode: -7, addExp: '9007199254740995', money: 4294967295, Name: '回包名称' })).purchased, 0);
  assert.equal((await buy({ code: 4294967297, ecode: 0 })).purchased, 1);
  assert.deepEqual(messages, ['购买装饰 [首行] 经验+3 金币-1']);
});

test('牧场装饰按有符号低位读取编号、价格和经验，并用已购回包匹配商品', async () => {
  const raw = [
    '[{"itemId":9007199254740993,"price":9007199254741093,"exp":"+$100000002","itemName":"第一件"},' +
    '{"itemId":2.5,"price":"+$100000007","exp":4294967295,"itemName":"第二件"},' +
    '{"itemId":3,"price":4294967296,"exp":1,"itemName":"零价"}]',
    `[{"itemId":9007199254740993,"itemValidTime":${now + 1}}]`,
  ];
  const cgi = new CgiClient({ now: () => now * 1000, gtk: () => '', fetch: async () => new Response(raw.shift()) });
  cgi.setPacing(false);
  const catalog = await cgi.callMC('MCItems', {});
  const owned = await cgi.callMC('MyMCItems', {});
  const rows = ranchShopDecorRows(catalog.data, owned.data, now);
  assert.deepEqual(rows.map(r => [r.id, r.price, r.experience, r.pricePerExperience, r.active]), [
    [1, 101, 2, 50.5, true], [2, 7, -1, -7, false],
  ]);
  const purchase = mockCgi(() => ({ ecode: 0, code: 1 }));
  assert.equal((await buyRanchShopDecor(purchase, rows, [1, 2], 7)).purchased, 1);
  assert.deepEqual(purchase.calls.map(([, form]) => form.itemId), [2]);
});

test('牧场装饰按到期秒的有符号低位判断生效，等号、越界和不可读分开处理', async () => {
  const times = [String((1n << 53n) + BigInt(now) + 1n), String(now), '2147483647', '2147483648', '"bad"'];
  const catalog = times.map((_, i) => ({ itemId: i + 1, itemName: String(i), price: 1, exp: 1 }));
  const raw = '[' + times.map((time, i) => `{"itemId":${i + 1},"itemValidTime":${time}}`).join(',') + ']';
  const cgi = new CgiClient({ now: () => now * 1000, gtk: () => '', fetch: async () => new Response(raw) });
  const owned = await cgi.callMC('MyMCItems', {});
  assert.deepEqual(ranchShopDecorRows(catalog, owned.data, now).map(row => [row.validTime, row.active]), [
    [now + 1, true], [now, false], [2147483647, true], [0, false], [0, null],
  ]);
});

test('装饰目录及有效期回包只用于发起购买的授权，旧回包不能解锁新订单', async () => {
  const session = { qq: '910001', uId: '80000000000000001', loggedIn: true, now: () => now * 1000, authMode: () => 'oauth' };
  const cgi = new CgiClient(session);
  const worker = new AccountWorker(1, session, cgi, {}, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
  const catalog = { ok: true, data: [{ itemId: 1, itemName: '装饰', price: 20, exp: 1 }] };
  const order = () => worker.buyRanchShop({ kind: 'decor', ids: [1], maxPrice: 20 });
  worker.handleAuthExpired = assert.fail;
  for (const action of ['MCItems', 'MyMCItems']) {
    const old = Promise.withResolvers(), pending = Promise.withResolvers(), entered = Promise.withResolvers();
    const calls = [];
    cgi.callMC = async name => {
      calls.push(name);
      if (name !== action) return catalog;
      entered.resolve();
      return old.promise;
    };
    const first = order();
    await entered.promise;
    worker.clearRanchSession();
    cgi.callMC = async name => { calls.push(name); return name === 'MCItems' ? pending.promise : { ok: true, data: [] }; };
    cgi.callMCOnce = async name => { calls.push(name); return { ok: true, data: { ecode: 0, code: 1 } }; };
    const second = order();
    old.resolve({ ok: true, authExpired: true, data: catalog.data, message: '旧授权' });
    assert.match((await first).message, /会话已变化/);
    assert.match((await order()).message, /正在处理/);
    pending.resolve(catalog);
    assert.equal((await second).purchased, 1);
    assert.deepEqual(calls, [...(action === 'MCItems' ? ['MCItems'] : ['MCItems', 'MyMCItems']),
      'MCItems', 'MyMCItems', 'MCBuyItem']);
  }
});

test('牧场装饰按牧场校时认定过期，第三笔明确拒绝后执行配置的出售并继续本批', async (t) => {
  const calls = [];
  const catalog = [1, 2, 3, 4, 5, 6].map(itemId => ({ itemId, itemName: `装饰${itemId}`, price: 20, exp: 10 }));
  const uid = '80000000000000001';
  let purchaseAllowed = true;
  const session = {
    uId: uid, qq: '910001', loggedIn: true, now: () => (now - 180) * 1000, ranchNow: () => now * 1000,
    authMode: () => 'oauth', gtk: () => '1234',
    async fetch(address, init) {
      const path = new URL(address).pathname.split('/').at(-1);
      const form = Object.fromEntries(new URLSearchParams(init.body));
      calls.push({ path, form });
      if (path === 'cgi_get_items') return Response.json(catalog);
      if (path === 'cgi_get_useritem') return Response.json([{ itemId: 2, itemValidTime: now }, { itemId: 5, itemValidTime: now + 1 }]);
      if (path === 'cgi_get_repertory') return Response.json([{ cId: 1501, amount: 8, type: 2 }]);
      if (path === 'cgi_sale_product') return Response.json({ code: 1, money: 100 });
      if (path === 'cgi_buy_item') return Response.json(purchaseAllowed && form.itemId === '2' ? { ecode: '0', code: 2 } : { ecode: -1, direction: '金币不足' });
      throw new Error(`Unexpected request ${path}`);
    },
  };
  const cgi = new CgiClient(session, '');
  const worker = new AccountWorker(1, session, cgi, { animal: id => allAnimals.find(animal => animal.id === id) }, { push() {} },
    { ...FARM_DEFAULTS, autoSaleCrops: false, autoSaleSeeds: false, autoSaleFishes: false },
    { ...RANCH_DEFAULTS, mcAutoSale: true, mcSaleProductIds: '1501', mcAutoSaleKeep: 5, mcAutoCubSale: false },
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  t.after(() => worker.clearRanchSession());
  await worker.storageData('product');
  calls.length = 0;
  const result = await worker.buyRanchShop({ kind: 'decor', ids: [5, 4, 3, 1, 2], maxPrice: 100 });
  assert.equal(result.ok, false);
  assert.equal(result.purchased, 1);
  assert.match(result.message, /装饰4.*装饰3.*装饰1/);
  assert.deepEqual(calls.map(({ path }) => path), ['cgi_get_items', 'cgi_get_useritem', 'cgi_buy_item', 'cgi_buy_item', 'cgi_buy_item',
    'cgi_sale_product', 'cgi_get_repertory', 'cgi_buy_item']);
  assert.deepEqual(calls.filter(({ path }) => path === 'cgi_buy_item').map(({ form }) => form.itemId), ['4', '3', '1', '2']);
  assert.deepEqual(calls.at(-1).form, { farmTime: String(now), appid: '358', uIdx: uid, yellow: '0', skinBool: '0', msgBool: '0', itemId: '2' });
  assert.deepEqual(calls[5].form, { farmTime: String(now), appid: '358', uIdx: uid, cId: '1501', num: '3' });

  calls.length = 0;
  purchaseAllowed = false;
  const blocked = await worker.buyRanchShop({ kind: 'decor', ids: [4, 3, 1, 2, 6], maxPrice: 100 });
  assert.equal(blocked.purchased, 0);
  assert.match(blocked.message, /当前无法继续购买/);
  assert.deepEqual(calls.filter(({ path }) => path === 'cgi_buy_item').map(({ form }) => form.itemId), ['4', '3', '1']);
  assert.equal(calls.filter(({ path }) => path === 'cgi_sale_product').length, 0);

  session.now = () => Date.parse('2026-12-07T18:15:00Z');
  worker.lastRawEnter = {};
  worker.ranchEngine.resetHelpDetection = () => {};
  await worker.checkRanchEarlyReset(1);
  calls.length = 0;
  await worker.buyRanchShop({ kind: 'decor', ids: [4, 3, 1, 2, 6], maxPrice: 100 });
  assert.deepEqual(calls.filter(({ path }) => path === 'cgi_buy_item').map(({ form }) => form.itemId), ['4', '3', '1', '2']);
  assert.equal(calls.filter(({ path }) => path === 'cgi_sale_product').length, 1);
});
