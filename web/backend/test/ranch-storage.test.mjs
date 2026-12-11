import assert from 'node:assert/strict';
import nativeSaleReceipts from './support/ranch-sale-receipts.json' with { type: 'json' };
import { mkdtempSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { deflateSync } from 'node:zlib';
import test from 'node:test';
import { decodeDesktopPlantingSettings, importDesktopPlantingSettings } from '../src/desktopPlantingImport.ts';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS, nativeOptionRangeError } from '../src/config.ts';
import { loadOptions, openDb, saveOptions, upsertAccount } from '../src/db.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { RanchEngine } from '../src/workers/ranchEngine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const product = (cId, amount, options = {}) => ({ type: 2, cId, amount, price: 9, lv: 4, ...options });
const catalog = {
  animal(id) {
    if (id === 6) return { name: '鸵鸟', productName: '鸵鸟蛋', level: 2, produceMoney: 99 };
    if (id > 0 && id < 20_000) return { name: `动物#${id}`, productName: `副产品#${id}` };
    return undefined;
  },
};

function fixture(rows, transact = (form) => ({ money: form.has('saleAll') ? 124 : 18 }), accountId = 1, lockReply = { code: 1 }, events) {
  const calls = [];
  const session = {
    now: () => 1_800_000_000_000, gtk: () => 0, authMode: () => 'oauth',
    authExpired: false, loggedIn: true, qq: '900001', nickname: '隔离账号', uId: '900001',
    async fetch(url, init) {
      const uri = new URL(url);
      const action = uri.pathname.split('/').at(-1);
      const form = new URLSearchParams(init.body);
      if (action === 'cgi_get_repertory' && uri.searchParams.get('target') === 'animal') {
        calls.push(['read']);
        return rows instanceof Response ? rows.clone() : Response.json(rows);
      }
      if (action === 'cgi_get_repertory') {
        calls.push(['lock', form.get('cId'), form.get('target'), form.get('locktype')]);
        const result = typeof lockReply === 'function' ? await lockReply(form) : lockReply;
        return result instanceof Response ? result : Response.json(result);
      }
      if (action === 'cgi_sale_product') {
        calls.push(['sell', form.get('cId'), form.get('num'), form.get('saleAll')]);
        const result = await transact(form);
        return result instanceof Response ? result : Response.json(result);
      }
      assert.fail(action);
    },
  };
  const cgi = new CgiClient(session, '', events);
  const worker = new AccountWorker(accountId, session, cgi, catalog, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  return { calls, cgi, worker };
}

test('牧场仓库读取原版 2、3、8 类，按回包售价，批量锁及幼崽出售锁使用各自表单', async () => {
  const { worker, cgi, calls } = fixture([
    product(10006, 12, { type: 3, price: 31, lock: true }), product(6, 7, { price: 0 }),
    product(1506, 3, { type: 8, lv: 9, cName: '便便' }), product(50, 4, { type: 1, cName: '幼崽' }),
    product(1507, 0, { type: 8, cName: '空库存' }),
    product(1508, 5, { type: null }), product(1509, 6, { type: undefined }),
  ]);
  const stock = await worker.storageData('product');
  assert.deepEqual(stock.items.map(({ id, name, price, state, level }) => [id, name, price, state, level]), [
    [1506, '便便', 9, '可出售', 9], [6, '鸵鸟蛋', 0, '可出售', 4], [10006, '鸵鸟', 31, '已锁定', 4],
    [1507, '空库存', 9, '可出售', 4],
  ]);
  assert.equal(stock.items.at(-1).num, 0);
  assert.match(await worker.toggleStorageSelection('product', [{ id: 10006 }, { id: 6 }, { id: 6 }]), /锁定 1 项，解锁 1 项/);
  assert.equal((await cgi.setRanchInventoryLock(6, false, true)).data.code, 1);
  assert.deepEqual(calls, [['read'], ['read'], ['lock', '10006', 'unlock', null], ['lock', '6', 'lock', null], ['lock', '6', 'unlock', '1']]);
});

test('设置中的出售名单分别沿用仓库行序和物种目录行序，开窗不重读仓库', async () => {
  const { worker, calls } = fixture([
    product(6, 3, { lv: 2 }), product(1506, 1, { type: 8, lv: 6, cName: '便便' }),
    product(6, 12, { lv: 7 }), product(10006, 8, { type: 3, lv: 3 }),
  ]);
  const animals = [{ id: 6, ...catalog.animal(6) }, { id: 7, name: '羊', productName: '羊毛', level: 8 }];
  worker.gamedata = { animals, animal: id => animals.find(row => row.id === id) };
  await worker.storageData('product');
  await worker.observeRanchNativeReply('MCGetBag', { ok: true, data: [{ type: 9, tId: 6, amount: 1, lv: 10 }] });
  const select = async (owned) => (await worker.ranchProductSaleSnapshot(owned)).rows;
  const visible = rows => rows.map(({ id, name, level, extra }) => [id, name, level, extra]);
  const stock = await select(true);
  assert.deepEqual(visible(stock), [
    [6, '鸵鸟蛋', 7, '库存 12'], [1506, '便便', 6, '库存 1'], [10006, '鸵鸟', 3, '库存 8'], [6, '鸵鸟蛋', 2, '库存 3'],
  ]);
  assert.equal(new Set(stock.map(row => row.rowKey)).size, 4);
  assert.deepEqual(visible(await select(false)), [
    [10007, '羊', 8, '库存 0'], [7, '羊毛', 8, '库存 0'], [10006, '鸵鸟', 10, '库存 8'], [6, '鸵鸟蛋', 10, '库存 12'],
  ]);
  assert.deepEqual(calls, [['read']]);
});

test('成品以 cId 减 10000 查目录，冷启动目录缺项时显示空槽', async () => {
  const { worker } = fixture([product(6, 1, { type: 3, cName: '回包成品名' })]);
  const { items } = await worker.storageData('product');
  assert.deepEqual(items.map(({ id, name, num, level, price }) => [id, name, num, level, price]), [[0, '', 0, 0, 0]]);
});

test('仓库目录缺项后保留未覆盖的旧槽，扩容补零、缩容后以现存首行自动出售', async () => {
  const source = [product(6, 7, { lv: 9 }), product(7, 11, { lv: 5, lock: true })];
  const { worker, calls } = fixture(source, undefined, 1, undefined, {
    onRanchNativeReply: (action, reply) => worker.observeRanchNativeReply(action, reply),
  });
  await worker.storageData('product');
  const unknown = product(99001, 90, { cName: '未登记副产品' });
  source.splice(0, 2, unknown, product(8, 13, { lv: 4 }), product(99999, 42, { type: 3 }));
  const grown = await worker.storageData('product');
  assert.deepEqual(grown.items.map(({ id, name, num, state }) => [id, name, num, state]), [
    [7, '副产品#7', 11, '已锁定'], [8, '副产品#8', 13, '可出售'], [0, '', 0, '可出售'],
  ]);
  source.splice(0, 3, unknown);
  const shrunk = await worker.storageData('product');
  assert.deepEqual(shrunk.items.map(({ id, num }) => [id, num]), [[7, 11]]);

  calls.length = 0;
  worker.ranch = { ...RANCH_DEFAULTS, mcAutoSale: true, mcSaleProductIds: '7/99001', mcAutoSaleKeep: 2 };
  await worker.runDesktopRanchAutoSale();
  assert.deepEqual(calls, [['sell', '7', '9', null], ['read']]);

  source.length = 0;
  assert.deepEqual((await worker.storageData('product')).items, []);
  source.push(unknown);
  assert.deepEqual((await worker.storageData('product')).items.map(({ id, num }) => [id, num]), [[0, 0]]);
});

test('仓库窗口选择冷启动的空槽时提交单项零编号，多个空槽的行标识独立', async () => {
  const { worker, calls } = fixture([product(99001, 15), product(99002, 20)],
    () => ({ money: 0, errorContent: '库存为空' }));
  const { items } = await worker.storageData('product');
  assert.deepEqual(items.map(({ id, num }) => [id, num]), [[0, 0], [0, 0]]);
  assert.notEqual(items[0].ranchRow, items[1].ranchRow);
  calls.length = 0;
  const row = items[1];
  const sold = await worker.sellWarehouseStorage('product', [{ id: row.id, num: row.num, ranchRow: row.ranchRow }], false, true);
  assert.match(sold.message, /库存为空/);
  assert.deepEqual(calls, [['sell', '0', '0', null], ['read']]);
  const locked = await worker.toggleStorageSelectionChanges('product', [{ id: row.id, ranchRow: row.ranchRow, displayLocked: false }]);
  assert.deepEqual(locked.changes.map(({ id, ranchRow, locked }) => [id, ranchRow, locked]), [[0, row.ranchRow, true]]);
  assert.deepEqual(calls.at(-1), ['lock', '0', 'lock', null]);
});

test('牧场背包和仓库的非数组回包保留有效库存，随后空数组清空两份快照', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const traces = [];
  const bag = [Response.json([{ type: 9, tId: 6, amount: 8, lv: 5 }]), new Response('cb(null)'), Response.json([])];
  const storage = [
    Response.json([product(6, 7, { price: 37 })]),
    new Response('{"ecode":-10004}', { status: 206 }), new Response('false'),
    Response.json([]),
  ];
  const session = {
    now: () => 1_800_000_000_000, gtk: () => 0, authMode: () => 'oauth',
    loggedIn: true, qq: '900001', uId: '900001', authExpired: false,
    async fetch(url) {
      const path = new URL(url).pathname.split('/').at(-1);
      traces.push(path);
      if (path === 'cgi_get_package') return bag.shift();
      if (path === 'cgi_get_repertory') return storage.shift();
      assert.fail(path);
    },
  };
  const cgi = new CgiClient(session, '', { onRanchNativeReply: (action, reply) => worker.observeRanchNativeReply(action, reply) });
  const worker = new AccountWorker(1, session, cgi, catalog, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  await cgi.getPasturePackage();
  const first = await worker.storageData('product');
  assert.deepEqual(first.items.map(row => row.num), [7]);
  const invalidBag = await cgi.getPasturePackage();
  const invalidStorage = await worker.storageData('product');
  assert.equal(invalidBag.attempts, 1);
  assert.equal(invalidBag.data, null);
  assert.ok(invalidStorage.error);
  assert.deepEqual(invalidStorage.items.map(row => row.num), [7]);
  assert.deepEqual(worker.ranchCanClock.latestBag.rows.map(row => row.amount), [8]);
  assert.equal(session.loggedIn, true);

  await cgi.getPasturePackage();
  assert.deepEqual((await worker.storageData('product')).items, []);
  assert.deepEqual(worker.ranchCanClock.latestBag.rows, []);
  assert.equal(worker.ranchAtlas.salePrices.product.get(6), 37);
  assert.deepEqual(traces, [
    'cgi_get_package', 'cgi_get_repertory', 'cgi_get_package', 'cgi_get_repertory',
    'cgi_get_repertory', 'cgi_get_package', 'cgi_get_repertory',
  ]);
});

test('副产品仓库从原始 JSON 保留商品编号、数量、等级和价格的低位', async () => {
  const { worker } = fixture(new Response('[{"type":2,"cId":9007199254740998,"amount":9007199254740997,"lv":9007199254740993,"price":9223372036854775807}]'));
  const { items } = await worker.storageData('product');
  assert.deepEqual(items.map(row => [row.id, row.num, row.level, row.price]), [[6, 5, 1, -1]]);
});

test('仓库缺少整数或显式 null 时读零，等级按低 32 位排序', async () => {
  const { worker } = fixture([
    { type: 2, cId: 6, num: 12, level: 10 },
    { type: 3, cId: 10006, price: null, lv: null, amount: null },
    product(1506, 4294967298, { type: 8, lv: 4294967297, price: 4294967295 }),
  ]);
  const { items } = await worker.storageData('product');
  assert.deepEqual(items.map(row => [row.id, row.level, row.price, row.num]), [
    [1506, 1, -1, 2], [10006, 0, 0, 0], [6, 0, 0, 0],
  ]);
});

test('类型 8 的仓库名称只取 cName，空名、数字及复合值遵循原版文本读取', async () => {
  const { worker } = fixture([{}, { name: '其他字段' }, { cName: null }, { cName: false },
    { cName: 1.5 }, { cName: { x: 1 } }, { cName: ['egg'] }, { cName: '便便' }]
    .map((fields, i) => product(1506 + i, 1, { type: 8, ...fields })));
  const { items } = await worker.storageData('product');
  assert.deepEqual(items.map(row => row.name), ['', '', '', 'false', '1', '{"x":1}', '["egg"]', '便便']);
});

test('类型 8 的仓库数字名称保留完整整数及原版科学计数文本', async () => {
  const { worker } = fixture(new Response(`[
    {"type":8,"cId":1507,"lv":3,"cName":9007199254740993},
    {"type":8,"cId":1508,"lv":2,"cName":0.000001},
    {"type":8,"cId":1509,"lv":1,"cName":-0.5}
  ]`));
  const { items } = await worker.storageData('product');
  assert.deepEqual(items.map(row => row.name), ['9007199254740993', '1E-6', '-0']);
});

test('仓库与物种售价按完整类型、cId 低位和同一整数访问器读取', async () => {
  const { worker, calls } = fixture([
    product('4294967302', 3.5, { type: '$2', lv: 2.5, price: '+$19' }),
    product('4294977302', '4294967295', { type: 3, price: 1.5 }),
    { type: 8, id: 6, amount: 40 },
    product(6, 90, { type: '4294967298', price: 99 }),
  ], undefined, 1, undefined, {
    onRanchNativeReply: (action, reply) => worker.observeRanchNativeReply(action, reply),
  });
  const { items } = await worker.storageData('product');
  assert.deepEqual(items.map(({ id, level, num, price }) => [id, level, num, price]), [
    [10006, 4, -1, 2], [6, 2, 4, 25], [0, 0, 40, 0],
  ]);
  assert.equal(worker.ranchAtlas.salePrices.product.get(6), 25);
  assert.equal(worker.ranchAtlas.salePrices.animal.get(6), 2);
  worker.ranch = { ...RANCH_DEFAULTS, mcAutoSale: true, mcSaleProductIds: '6/10006', mcAutoSaleKeep: 1 };
  await worker.runDesktopRanchAutoSale();
  assert.deepEqual(calls, [['read'], ['sell', '6', '3', null], ['read']]);
});

test('牧场锁方向取自窗口记号，业务拒绝后仅窗口反转，确认数及库存缓存保持服务端结果', async () => {
  const { worker, calls } = fixture([product(6, 7)], undefined, 1, { code: 0 });
  await worker.storageData('product');
  for (const displayLocked of [false, true]) {
    const reply = await worker.toggleStorageSelectionChanges('product', [{ id: 6, displayLocked }]);
    assert.equal(reply.changes[0].locked, !displayLocked);
    assert.match(reply.message, /确认 0\/1 项/);
    assert.equal((await worker.storageSnapshot('product')).items[0].state, '可出售');
  }
  assert.deepEqual(calls.filter(([op]) => op === 'lock'), [['lock', '6', 'lock', null], ['lock', '6', 'unlock', null]]);
});

test('牧场三类库存均按 JSON 布尔访问器读取 lock，非空字符串反转为解锁请求', async () => {
  const samples = [
    [{ isLock: true }, false], [{ lock: null, isLock: true }, false], [{ lock: '' }, false],
    [{ lock: false }, false], [{ lock: 0 }, false], [{ lock: true }, true],
    [{ lock: -1 }, true], [{ lock: 0.5 }, true], [{ lock: '0' }, true],
    [{ lock: 'false' }, true], [{ lock: [] }, true], [{ lock: {} }, true],
  ];
  for (const type of [2, 3, 8]) {
    const source = samples.map(([fields], index) => product(10001 + index, 3, { type, ...fields }));
    const { worker, calls } = fixture(source);
    const { items } = await worker.storageData('product');
    assert.deepEqual(items.map(row => row.state), samples.map(([, locked]) => locked ? '已锁定' : '可出售'));
    await worker.toggleStorageSelectionChanges('product', items.map(row => ({ id: row.id, displayLocked: row.state === '已锁定' })));
    assert.deepEqual(calls.slice(1), samples.map(([, locked], index) => ['lock', String(10001 + index), locked ? 'unlock' : 'lock', null]));
  }
});

test('牧场同号库存按勾选行锁定、出售及判定全选，回读换序保留原行', async () => {
  const source = [product(6, 7), product(6, 12, { type: 8, cName: '同号库存' })];
  const { worker, calls, cgi } = fixture(source);
  const { items } = await worker.storageData('product');
  assert.notEqual(items[0].ranchRow, items[1].ranchRow);
  source.reverse();
  calls.length = 0;
  const { changes } = await worker.toggleStorageSelectionChanges('product', [items[1]]);
  assert.deepEqual(changes.map(row => [row.ranchRow, row.locked]), [[items[1].ranchRow, true]]);
  const cache = (await worker.storageSnapshot('product')).items;
  assert.deepEqual(cache.map(row => [row.num, row.state]), [[12, '已锁定'], [7, '可出售']]);
  await worker.sellStorageCategory('product', [items[0]], true);
  await worker.sellStorageCategory('product', items, true);
  assert.deepEqual(calls.filter(([kind]) => kind !== 'read'), [
    ['lock', '6', 'lock', null], ['sell', '6', '7', null], ['sell', null, null, '1'],
  ]);
  calls.length = 0;
  await new RanchEngine().runAutoSale({ cgi, uId: '900001', gamedata: catalog, log() {}, onAuthExpired: assert.fail,
    ranch: { ...RANCH_DEFAULTS, mcAutoSale: true, mcAutoSaleKeep: 2, mcSaleProductIds: '6' } });
  assert.deepEqual(calls.filter(([kind]) => kind === 'sell'), [['sell', '6', '10', null], ['sell', '6', '5', null]]);
  calls.length = 0;
  source.pop();
  await worker.sellStorageCategory('product', [items[0]], true);
  assert.deepEqual(calls.filter(([kind]) => kind === 'sell'), []);
});

test('牧场锁定返回已解析但缺 code 的对象，逐行更新窗口记号且继续下一行', async () => {
  const { worker, calls } = fixture([product(6, 7), product(7, 8)], undefined, 1, {});
  const reply = await worker.toggleStorageSelectionChanges('product', [{ id: 6 }, { id: 7 }]);
  assert.deepEqual(reply.changes.map(row => [row.id, row.locked]), [[6, true], [7, true]]);
  assert.match(reply.message, /确认 0\/2 项/);
  assert.deepEqual(calls.filter(([op]) => op === 'lock'), [['lock', '6', 'lock', null], ['lock', '7', 'lock', null]]);
});

test('牧场仓库锁定按第四次回包确认并在不可读回包后继续更新窗口行', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const replies = [new Response('{"code":1}', { status: 206 }), { errorType: 'timeOut', code: 1 },
    { ecode: -10000, code: 1 }, { errorType: 'timeOut', code: 1 }];
  const { worker, calls } = fixture([product(6, 7), product(7, 8), product(8, 2)], undefined, 1, form => {
    const id = form.get('cId');
    if (id === '6') return new Response('{');
    return id === '7' ? replies.shift() : { code: 4294967297 };
  });
  await worker.storageData('product');
  calls.length = 0;
  const reply = await worker.toggleStorageSelectionChanges('product', [6, 7, 8].map(id => ({ id, displayLocked: false })));
  assert.deepEqual(calls, [...Array(4).fill(['lock', '6', 'lock', null]), ...Array(4).fill(['lock', '7', 'lock', null]),
    ['lock', '8', 'lock', null]]);
  assert.deepEqual(reply.changes.map(row => [row.id, row.locked]), [[6, true], [7, true], [8, true]]);
  assert.match(reply.message, /确认 1\/3 项/);
  assert.deepEqual((await worker.storageSnapshot('product')).items.map(row => [row.id, row.state]),
    [[6, '可出售'], [7, '已锁定'], [8, '可出售']]);
});

test('牧场窗口按显示行操作，锁定不读仓库，逐项出售及二次确认的全部出售仅在写后回读', async () => {
  const source = [product(6, 7), product(6, 0, { type: 8, cName: '零库存' })];
  const { worker, calls } = fixture(source);
  const { items } = await worker.storageData('product');
  source.splice(0, 2, product(6, 3), product(7, 11));
  calls.length = 0;
  await worker.toggleStorageSelectionChanges('product', [{ ...items[0], displayLocked: false }]);
  assert.deepEqual(calls.splice(0), [['lock', '6', 'lock', null]]);
  const reply = await worker.sellWarehouseStorage('product', [items[0]], false, true);
  assert.deepEqual(calls.splice(0), [['sell', '6', '7', null], ['read']]);
  assert.deepEqual(reply.items.map(row => row.num), [3, 11]);
  await worker.sellWarehouseStorage('product', [items[1]], false, true);
  assert.deepEqual(calls.splice(0), [['sell', '6', '0', null], ['read']]);
  await worker.sellWarehouseStorage('product', items, true, true);
  assert.deepEqual(calls, [['sell', null, null, '1'], ['read']]);
});

test('牧场按选中库存出售，二次确认后的全选和直接全部出售都只提交 saleAll', async () => {
  const { worker, calls } = fixture([
    product(6, 7), product(10006, 12, { type: 3, lock: true }), product(1506, 3, { type: 8, cName: '便便' }),
  ], (form) => {
    if (form.has('saleAll')) return { money: 124 };
    return form.get('cId') === '10006' ? { errorContent: '该商品被锁定' } : { money: 63, goldDiamond: 3 };
  });
  const selected = [{ id: 6, num: 70 }, { id: 10006, num: 12 }];
  assert.match(await worker.sellStorageCategory('product', selected), /已确认卖出 1 项副产品.*跳过 1 项.*金币 \+63.*金钻 \+3/);
  assert.match(await worker.sellStorageCategory('product', [...selected, { id: 1506, num: 3 }], true), /已确认全部卖出副产品，金币 \+124/);
  assert.match(await worker.sellStorageCategory('product'), /已确认全部卖出副产品/);
  assert.deepEqual(calls, [
    ['read'], ['sell', '6', '7', null], ['sell', '10006', '12', null], ['read'],
    ['read'], ['sell', null, null, '1'], ['read'],
    ['sell', null, null, '1'], ['read'],
  ]);
});

test('牧场仓库窗口区分不可解析的末次回包与全售带金额的末次回包', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  let allAttempts = 0;
  const { worker, calls } = fixture([product(6, 5), product(7, 4)], (form) => {
    if (form.has('saleAll')) return { errorType: 'timeOut', money: ++allAttempts === 4 ? 28 : 99 };
    return form.get('cId') === '6' ? new Response('{"money":99') : { money: 18 };
  });
  const partial = await worker.sellWarehouseStorage('product', [{ id: 6, num: 5 }, { id: 7, num: 4 }], false, true);
  assert.match(partial.message, /已确认卖出 1 项副产品.*1 项出售结果未确认.*金币 \+18/);
  assert.deepEqual(calls.splice(0), [...Array(4).fill(['sell', '6', '5', null]), ['sell', '7', '4', null], ['read']]);
  const all = await worker.sellWarehouseStorage('product', undefined, false, true);
  assert.equal(all.message, '已确认全部卖出副产品，金币 +28');
  assert.deepEqual(calls, [...Array(4).fill(['sell', null, null, '1']), ['read']]);
});

test('仓库窗口从显示行提交有符号数量，业务拒绝后回读库存', async () => {
  const { worker, calls } = fixture([product(6, 4294967295)], () => ({ ecode: -8, errorContent: '数量无效' }));
  const { items } = await worker.storageData('product');
  assert.equal(items[0].num, -1);
  calls.length = 0;
  const result = await worker.sellWarehouseStorage('product', items, false, true);
  assert.match(result.message, /已确认卖出 0 项副产品.*数量无效/);
  assert.deepEqual(calls, [['sell', '6', '-1', null], ['read']]);
});

test('全部选中确认后新增的库存仍按已选逐项出售，未知回包阻断其余副产品', async () => {
  const { worker, calls } = fixture([product(6, 7), product(10006, 12, { type: 3 }), product(1506, 3, { type: 8 })],
    () => ({ ecode: -10000 }));
  assert.match(await worker.sellStorageCategory('product', [{ id: 6, num: 7 }, { id: 10006, num: 12 }], true), /确认卖出 0 项副产品/);
  assert.deepEqual(calls, [['read'], ['sell', '6', '7', null], ['read']]);
  assert.match(await worker.sellStorageCategory('product', []), /请先选中/);
  assert.equal(calls.length, 3);
});

test('全部卖出只认正数金币，逐项出售接受金钻成交', async () => {
  const replies = [{ code: 1 }, { money: 0, goldDiamond: 7, errorContent: '没有可出售项' },
    { money: '20', goldDiamond: 8 }, { money: 0, goldDiamond: 7 }];
  const { worker } = fixture([product(6, 7)], () => replies.shift());
  const logs = [];
  worker.log = (channel, message) => { if (channel === 'ranch') logs.push(message); };
  assert.match(await worker.sellStorageCategory('product'), /未确认全部卖出副产品/);
  assert.match(await worker.sellStorageCategory('product'), /未确认全部卖出副产品.*没有可出售项/);
  assert.equal(await worker.sellStorageCategory('product'), '已确认全部卖出副产品，金币 +20');
  assert.deepEqual(logs.slice(-2), ['没有可出售项', '一键卖出成功 金币+20']);
  assert.equal(await worker.sellStorageCategory('product', [{ id: 6, num: 7 }]), '已确认卖出 1 项副产品，金钻 +7');
  assert.ok(logs.includes('卖出 [鸵鸟蛋] ×7 金币+7 金钻+7'));
});

test('全部出售按原版文本读取数值拒绝原因，窗口与日志使用相同数字', async () => {
  const replies = ['9007199254740993', '-0.5'];
  const { worker } = fixture([product(6, 2)], () => new Response(`{"money":0,"errorContent":${replies.shift()}}`));
  const logs = [];
  worker.log = (_, message) => logs.push(message);
  for (const reason of ['9007199254740993', '-0']) {
    assert.equal(await worker.sellStorageCategory('product'), `未确认全部卖出副产品，${reason}`);
    assert.equal(logs.at(-1), reason);
  }
});

test('两种仓库出售入口逐份对照原版回执矩阵', async () => {
  let body;
  const {worker} = fixture([product(6, 2)], () => new Response(body));
  for (const sample of nativeSaleReceipts) {
    body = sample.body;
    assert.equal((await worker.sellStorageCategory('product', [{id:6,num:1}])).includes('已确认卖出 1 项'), sample.product, body);
    assert.equal((await worker.sellStorageCategory('product')).startsWith('已确认全部卖出'), sample.allProducts, body);
  }
});

test('1506 号逐项出售使用原版专名和本次提交数量', async () => {
  const { worker } = fixture([product(1506, 12, { type:8, cName:'仓库别名' })], () => ({money:27}));
  const logs = [];
  worker.log = (_, text) => logs.push(text);
  await worker.sellStorageCategory('product', [{id:1506,num:3}]);
  assert.ok(logs.includes('卖出 [便便] ×3 金币+27'));
});

test('逐项出售按行记录拒绝原因，锁定行也留下原版失败日志', async () => {
  const replies = [new Response('{"money":0,"errorContent":9007199254740993}'), { errorContent:'已被锁定' }, {money:8}];
  const { worker } = fixture([product(6, 2), product(7, 3), product(1506, 1)], () => replies.shift());
  const logs = [];
  worker.log = (_, text) => logs.push(text);
  await worker.sellStorageCategory('product', [{id:6,num:1},{id:7,num:1},{id:1506,num:1}]);
  assert.deepEqual(logs.filter(text => text.startsWith('卖出')), [
    '卖出动物失败：9007199254740993', '卖出动物失败：已被锁定', '卖出 [便便] ×1 金币+8',
  ]);
});

test('逐项出售分开处理名单锁定和回执金额，零金额继续下一行', async () => {
  const replies = [{}, { direction: '副产品被锁定', money: 12, goldDiamond: 3 }, { money: 0, goldDiamond: 4 }];
  const { worker, calls } = fixture([product(6, 4), product(7, 5), product(1506, 6)], () => replies.shift());
  const removed = [], logs = [];
  worker.removeLockedRanchProductFromSale = id => removed.push(id);
  worker.log = (_, text) => logs.push(text);
  const message = await worker.sellStorageCategory('product', [6, 7, 1506].map(id => ({ id, num: 1 })));
  assert.deepEqual(calls.filter(([kind]) => kind === 'sell').map(([, id]) => id), ['6', '7', '1506']);
  assert.deepEqual(removed, [7]);
  assert.match(message, /已确认卖出 2 项副产品，金币 \+12，金钻 \+7/);
  assert.ok(logs.includes('卖出动物失败：'));
  assert.ok(logs.includes('卖出 [便便] ×1 金币+4 金钻+4'));
});

test('仓库出售按回执金额的有符号低位确认，长整数仍取原始低位', async () => {
  const replies = [
    '{"money":9007199254740993}', '{"money":4294967296,"goldDiamond":5}',
    '{"money":4294967296,"goldDiamond":9007199254740999}', '{"money":4294967295,"goldDiamond":9}',
  ];
  const { worker } = fixture([product(6, 7)], () => new Response(replies.shift()));
  assert.equal(await worker.sellStorageCategory('product'), '已确认全部卖出副产品，金币 +1');
  assert.match(await worker.sellStorageCategory('product'), /未确认全部卖出/);
  const row = [{ id: 6, num: 7 }];
  assert.equal(await worker.sellStorageCategory('product', row), '已确认卖出 1 项副产品，金钻 +7');
  assert.doesNotMatch(await worker.sellStorageCategory('product', row), /已确认卖出 1 项/);
});

test('仓库按到账字段确认一般业务负码回执，超时或失效回包仍然停止', async () => {
  const replies = [{ecode:-7, money:18}, {code:0, errorCode:-9, goldDiamond:3},
    {ecode:-10000, money:18}, {errorType:'timeOut', money:18}, {errorContent:'请重新登录', money:18}];
  const { worker } = fixture([product(6, 7)], () => replies.shift());
  assert.equal(await worker.sellStorageCategory('product'), '已确认全部卖出副产品，金币 +18');
  const selected = [{id:6, num:7}];
  assert.equal(await worker.sellStorageCategory('product', selected), '已确认卖出 1 项副产品，金钻 +3');
  for (let i = 0; i < 3; i++) assert.doesNotMatch(await worker.sellStorageCategory('product', selected), /已确认卖出 1 项/);
  assert.equal(replies.length, 0);
});

test('单项副产品被锁定时持久移出本账号名单，其他条目、设置与账号保留', async () => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-ranch-product-lock-')));
  try {
    const account = upsertAccount('900001', '牧场出售隔离');
    const other = upsertAccount('900002', '另一账号');
    const ranch = { ...RANCH_DEFAULTS, mcAutoSale: true, mcAutoSaleKeep: 2, mcSaleProductIds: '6/7/8', mcCubSaleIds: '31' };
    saveOptions(account.id, 'ranch', ranch);
    saveOptions(other.id, 'ranch', ranch);
    let transportStatus = 503;
    let escaped = false;
    const respond = (form) => transportStatus !== 200 ? new Response('{"errorContent":"副产品被锁定"}', { status: transportStatus })
      : escaped ? new Response(String.raw`{"errorContent":"\u88ab\u9501\u5b9a"}`)
      : form.get('cId') === '7' ? { direction: '副产品被锁定' } : form.has('saleAll') ? { errorContent: '副产品被锁定' } : { money: 35 };
    const { worker, cgi, calls } = fixture([product(6, 7), product(7, 8), product(8, 9)], respond, account.id);
    worker.ranch = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
    for (const status of [503, 206]) {
      transportStatus = status;
      calls.length = 0;
      await worker.sellStorageCategory('product', [{ id: 7, num: 8 }, { id: 8, num: 9 }]);
      assert.deepEqual(calls.filter(([kind]) => kind === 'sell'), [['sell', '7', '8', null]]);
      assert.equal(loadOptions(account.id, 'ranch', RANCH_DEFAULTS).mcSaleProductIds, '6/7/8');
    }
    transportStatus = 200;
    escaped = true;
    assert.match(await worker.sellStorageCategory('product', [{ id: 7, num: 8 }]), /被锁定/);
    assert.equal(loadOptions(account.id, 'ranch', RANCH_DEFAULTS).mcSaleProductIds, '6/7/8');
    escaped = false;
    assert.equal(await worker.sellStorageCategory('product', [{ id: 7, num: 8 }, { id: 8, num: 9 }]),
      '已确认卖出 1 项副产品，跳过 1 项已锁定或库存不可用的副产品，金币 +35');
    assert.match(await worker.sellStorageCategory('product'), /副产品被锁定/);
    const saved = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
    assert.equal(saved.mcSaleProductIds, '6/8');
    assert.equal(saved.mcCubSaleIds, '31');
    assert.equal(loadOptions(other.id, 'ranch', RANCH_DEFAULTS).mcSaleProductIds, '6/7/8');
    calls.length = 0;
    const engine = new RanchEngine();
    await engine.runAutoSale({ cgi, ranch: saved, uId: '900001', gamedata: catalog, log() {}, onAuthExpired: assert.fail });
    assert.deepEqual(calls, [['read'], ['sell', '6', '5', null], ['sell', '8', '7', null], ['read']]);
  } finally {
    db.close();
  }
});

test('锁定回包晚于设置保存时，只从最新副产品名单移除该编号', async t => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-ranch-lock-late-')));
  t.after(() => db.close());
  const account = upsertAccount('990079');
  const before = { ...RANCH_DEFAULTS, mcSaleProductIds: '6/7/8', mcAutoSaleKeep: 10 };
  saveOptions(account.id, 'ranch', before);
  const sent = Promise.withResolvers();
  const reply = Promise.withResolvers();
  const { worker, calls } = fixture([product(7, 8)], () => { sent.resolve(); return reply.promise; }, account.id);
  worker.ranch = before;
  const sale = worker.sellStorageCategory('product', [{id:7,num:8}]);
  await sent.promise;
  const edited = { ...before, mcSaleProductIds: '9/7/6', mcAutoSaleKeep: 30, mcCubSaleIds:'72' };
  saveOptions(account.id, 'ranch', edited);
  worker.ranch = edited;
  reply.resolve({errorContent:'副产品被锁定'});
  await sale;
  assert.deepEqual(calls.filter(([kind]) => kind === 'sell'), [['sell','7','8',null]]);
  const saved = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
  assert.equal(saved.mcSaleProductIds, '9/6');
  assert.equal(worker.ranch.mcSaleProductIds, '9/6');
  assert.equal(saved.mcAutoSaleKeep, 30);
  assert.equal(saved.mcCubSaleIds, '72');
});

test('切换牧场授权期间旧的逐项出售不会继续发送', async () => {
  const started = Promise.withResolvers();
  const released = Promise.withResolvers();
  const { worker, calls } = fixture([product(6, 7), product(7, 8)], () => {
    started.resolve();
    return released.promise;
  });
  const sale = worker.sellStorageCategory('product', [{ id: 6, num: 7 }, { id: 7, num: 8 }]);
  await started.promise;
  worker.ranchAuthRevision++;
  released.resolve({ money: 20 });
  assert.match(await sale, /账号会话已变化/);
  assert.deepEqual(calls, [['read'], ['sell', '6', '7', null]]);
});

test('牧场自动出售处理名单中超过保留数的条目，按服务器确认锁定，空名单无请求', async () => {
  const allowedIds = Array.from({ length: 17 }, (_, i) => i + 50);
  const rows = allowedIds.map((id) => product(id, 15, { lock: id === 53 }));
  rows.push(product(80, 40), product(81, 10));
  const { cgi, calls } = fixture(rows, (form) => form.get('cId') === '53' ? { errorContent: '该副产品被锁定' } : { money: 18 });
  const locked = [];
  const context = { cgi, uId: '900001', gamedata: catalog, log() {}, onAuthExpired: assert.fail,
    onProductSaleLocked: (id) => locked.push(id) };
  const engine = new RanchEngine();
  assert.equal(await engine.runAutoSale({ ...context, ranch: { ...RANCH_DEFAULTS, mcAutoSale: true } }), true);
  assert.deepEqual(calls, []);
  assert.equal(await engine.runAutoSale({ ...context, ranch: { ...RANCH_DEFAULTS, mcAutoSale: true, mcAutoSaleKeep: 10,
    mcSaleProductIds: [...allowedIds, 81].join('/') } }), true);
  assert.deepEqual(calls, [['read'], ...allowedIds.map((id) => ['sell', String(id), '5', null]), ['read']]);
  assert.deepEqual(locked, [53]);
  assert.equal(nativeOptionRangeError('ranch', { mcSaleProductIds: '6/10006/1506', mcAutoSaleKeep: 99999 }, RANCH_DEFAULTS), undefined);
  assert.match(nativeOptionRangeError('ranch', { mcSaleProductIds: 'not-a-product' }, RANCH_DEFAULTS), /无效编号/);
  assert.match(nativeOptionRangeError('ranch', { mcAutoSaleKeep: 100000 }, RANCH_DEFAULTS), /99999/);
});

test('自动出售副产品在写后回读损坏时保留仓库显示，再次运行只读取库存', async () => {
  const { worker, calls } = fixture({ invalid: true }, undefined, 1, undefined, {
    onRanchNativeReply: (action, reply) => worker.observeRanchNativeReply(action, reply),
  });
  worker.ranch = { ...RANCH_DEFAULTS, mcAutoSale: true, mcSaleProductIds: '6', mcAutoSaleKeep: 2 };
  await worker.runDesktopRanchAutoSale();
  assert.deepEqual(calls, []);
  await worker.observeRanchNativeReply('MCGetStorage', { ok: true, data: [product(6, 7)] });
  await worker.runDesktopRanchAutoSale();
  assert.deepEqual(calls.splice(0), [['sell', '6', '5', null], ['read']]);
  assert.equal((await worker.storageSnapshot('product')).items[0].num, 7);
  await worker.runDesktopRanchAutoSale();
  assert.deepEqual(calls, [['read']]);
});

test('自动出售按末次可解析回包的金额确认副产品并继续遍历库存', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const unreadable = [new Response('{"money":99}', { status: 206 }), new Response('invalid'),
    { errorType: 'timeOut', money: 99 }, { ecode: -10000, money: 99 }];
  const { cgi, calls } = fixture([product(6, 8), product(7, 9), product(1506, 7, { type: 8 })], (form) => {
    if (form.get('cId') === '6') return unreadable.shift();
    return form.get('cId') === '7' ? new Response('null') : { money: 18 };
  });
  const logs = [];
  const ranch = { ...RANCH_DEFAULTS, mcAutoSale: true, mcAutoSaleKeep: 5, mcSaleProductIds: '6/7/1506' };
  assert.equal(await new RanchEngine().runAutoSale({ cgi, ranch, uId: '900001', gamedata: catalog,
    log: (_, message) => logs.push(message), onAuthExpired: assert.fail }), true);
  assert.deepEqual(calls, [['read'], ...Array(4).fill(['sell', '6', '3', null]), ['sell', '7', '4', null], ['sell', '1506', '2', null], ['read']]);
  assert.deepEqual(logs, ['卖出 [鸵鸟蛋] ×3 金币+99', '卖出 [便便] ×2 金币+18', '自动出售副产品：已确认 2 项，保留 5 个']);
});

test('自动出售进入重试前切换授权，旧批次停止提交并跳过回读', async () => {
  const started = Promise.withResolvers();
  const failure = Promise.withResolvers();
  const { worker, calls } = fixture([], () => { started.resolve(); return failure.promise; });
  worker.ranch = { ...RANCH_DEFAULTS, mcAutoSale: true, mcAutoSaleKeep: 5, mcSaleProductIds: '6/7' };
  await worker.observeRanchNativeReply('MCGetStorage', { ok: true, data: [product(6, 8), product(7, 7)] });
  const sale = worker.runDesktopRanchAutoSale();
  await started.promise;
  worker.ranchAuthRevision++;
  failure.resolve({ errorType: 'timeOut' });
  assert.equal(await sale, false);
  assert.deepEqual(calls, [['sell', '6', '3', null]]);
});

test('自动出售遇到重新登录的回执时结束两类任务', async () => {
  const writes = [];
  const cgi = {
    async mcSaleProduct(id, num) {
      writes.push([id, num]);
      return { ok: false, raw: '{"errorContent":"请重新登录"}', data: { errorContent: '请重新登录' }, message: '请重新登录' };
    },
    getPastureRepertory: assert.fail,
    getPasturePackage: assert.fail,
  };
  const ranch = { ...RANCH_DEFAULTS, mcAutoSale: true, mcAutoSaleKeep: 5, mcSaleProductIds: '6/7',
    mcAutoCubSale: true, mcAutoCubSaleKeep: 5, mcCubSaleIds: '6' };
  assert.equal(await new RanchEngine().runAutoSale({ cgi, ranch, uId: '900001', gamedata: catalog,
    productSnapshot: () => [{ id: 6, num: 8 }, { id: 7, num: 8 }], log: assert.fail, onAuthExpired: assert.fail }), false);
  assert.deepEqual(writes, [[6, 3]]);
});

test('仓库刷新返回自己的回执，之后开窗仍显示最新库存', async () => {
  const { worker, cgi } = fixture([]);
  cgi.getPastureRepertory = async () => {
    const first = { ok: true, data: [product(6, 17)] };
    await worker.observeRanchNativeReply('MCGetStorage', first);
    await worker.observeRanchNativeReply('MCGetStorage', { ok: true, data: [product(6, 9)] });
    return first;
  };
  assert.equal((await worker.storageData('product')).items[0].num, 17);
  assert.equal((await worker.storageSnapshot('product')).items[0].num, 9);
});

test('自动出售补读途中替换库存，副产品和幼崽均按当前余量决定出售数量', async () => {
  for (const kind of ['product', 'cub']) {
    for (const latest of [12, 9, undefined]) {
      const { worker, cgi } = fixture([]);
      const isProduct = kind === 'product';
      const readAction = isProduct ? 'MCGetStorage' : 'MCGetBag';
      const writeAction = isProduct ? 'SaleAnimal' : 'SaleCub';
      const receipt = amount => ({ ok: true, data: [isProduct ? product(6, amount) : { type: 9, tId: 6, amount }] });
      const writes = [];
      let reads = 0;
      worker.isCubLocked = () => false;
      worker.ranch = { ...RANCH_DEFAULTS, mcAutoSale: isProduct, mcSaleProductIds: '6', mcAutoSaleKeep: 10,
        mcAutoCubSale: !isProduct, mcCubSaleIds: '6', mcAutoCubSaleKeep: 10 };
      const markChanged = () => worker.observeRanchNativeReply(writeAction, { ok: true, data: { ecode: 0 } });
      await markChanged();
      cgi[isProduct ? 'getPastureRepertory' : 'getPasturePackage'] = async () => {
        reads++;
        const first = receipt(reads === 1 ? 17 : 10);
        await worker.observeRanchNativeReply(readAction, first);
        if (reads === 1) {
          if (latest === undefined) await markChanged();
          else await worker.observeRanchNativeReply(readAction, receipt(latest));
        }
        return first;
      };
      cgi.mcSaleProduct = async (id, count) => { writes.push([id, count]); return { ok: true, data: { money: 18 } }; };
      cgi.callMC = async (action, fields) => {
        assert.equal(action, 'SaleCub');
        writes.push([fields.id, fields.num]);
        return { ok: true, data: { ecode: 0, money: 18 } };
      };
      assert.equal(await worker.runDesktopRanchAutoSale(), true);
      assert.deepEqual(writes, latest === 12 ? [[6, 2]] : []);
      assert.equal(reads, latest === 12 ? 2 : 1);
    }
  }
});

test('原版出售设置重开后按副产品名单与保留量提交，清空该名单后停止出售', async t => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-product-sale-import-'));
  let db = openDb(directory);
  t.after(() => db.close());
  const account = upsertAccount('990078');
  const importFields = fields => importDesktopPlantingSettings(account.id,
    decodeDesktopPlantingSettings(deflateSync(JSON.stringify(fields))));
  importFields({ 'MC.Sale': '31=留存,?,31=1,"32=1",205=1,7=1\0,1605=1', MCAutoSale: 'false', MCKeepLow: '+$A',
    'MC.CubSale': '32=1,1605=1,83=1' });
  db.close();
  db = openDb(directory);
  const { worker, calls } = fixture([product(31, 80), product(32, 17), product(205, 10),
    product(7, 9), product(1605, 20)], undefined, account.id);
  worker.ranch = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
  await worker.storageData('product');
  calls.length = 0;
  assert.equal(await worker.runDesktopRanchAutoSale(), true);
  assert.deepEqual(calls, [['sell','32','7',null], ['read']]);
  importFields({ MCKeepLow: '-$1' });
  worker.ranch = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
  calls.length = 0;
  await worker.runDesktopRanchAutoSale();
  assert.deepEqual(calls, [['sell','32','18',null], ['sell','205','11',null], ['sell','7','10',null], ['read']]);
  importFields({ MCKeepLow: -2147483648 });
  worker.ranch = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
  calls.length = 0;
  await worker.runDesktopRanchAutoSale();
  assert.deepEqual(calls, [['sell','32','-2147483631',null], ['sell','205','-2147483638',null],
    ['sell','7','-2147483639',null], ['read']]);
  importFields({ MCKeepLow: '9007199254740993' });
  db.close();
  db = openDb(directory);
  worker.ranch = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
  assert.equal(worker.ranch.mcAutoSaleKeep, '9007199254740993');
  calls.length = 0;
  await worker.runDesktopRanchAutoSale();
  assert.deepEqual(calls, []);
  importFields({ MCAutoSale: 0 });
  worker.ranch = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
  assert.equal(worker.ranch.mcAutoSale, false);
  assert.equal(worker.ranch.mcSaleProductIds, '32,205,7');
  assert.equal(worker.ranch.mcAutoSaleKeep, '9007199254740993');
  calls.length = 0;
  await worker.runDesktopRanchAutoSale();
  assert.deepEqual(calls, []);
  importFields({ 'MC.Sale': '32=1,205=1,7=1', MCAutoSale: true, MCKeepLow: 10 });
  importFields({ 'MC.Sale': '' });
  worker.ranch = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
  assert.equal(worker.ranch.mcCubSaleIds, '32,1605,83');
  calls.length = 0;
  assert.equal(await worker.runDesktopRanchAutoSale(), true);
  assert.deepEqual(calls, []);
});

test('原版幼崽售出名单入库后按超量提交，更换配置后旧批次不继续', async t => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-ranch-sale-import-')));
  t.after(() => db.close());
  const account = upsertAccount('990077');
  importDesktopPlantingSettings(account.id, decodeDesktopPlantingSettings(deflateSync(JSON.stringify({
    'MC.CubSale': '31=1,32=1,33=0', MCCubAutoSale: 1, MCCubKeepLow: 2.5,
  }))));
  const ranch = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
  const rows = [31, 32, 33].map((id, i) => ({ type: 9, tId: id, amount: 5, lv: 10-i }));
  const calls = [];
  let active = true;
  const cgi = {
    async getPasturePackage() { calls.push('bag'); return { ok: true, data: rows }; },
    async callMC(action, fields) { calls.push([action, fields]); active = false; return { ok: true, data: { ecode: 0 } }; },
  };
  const kept = await new RanchEngine().runAutoSale({ cgi, ranch, uId: '990077', active: () => active,
    gamedata: catalog, log: assert.fail, onAuthExpired: assert.fail });
  assert.equal(kept, false);
  assert.deepEqual(calls, ['bag', ['SaleCub', { id: 31, num: 3, type: 1 }]]);
  for (const [value, expected] of [[100002, ['bag', ['SaleCub', { id: 31, num: 3, type: 1 }]]],
    [-2147483648, ['bag', ['SaleCub', { id: 31, num: -2147383643, type: 1 }]]],
    ['-9223372036854775808', ['bag', ['SaleCub', { id: 31, num: 100005, type: 1 }]]],
    ['9007199254740993', ['bag']]]) {
    importDesktopPlantingSettings(account.id, decodeDesktopPlantingSettings(deflateSync(JSON.stringify({ MCCubKeepLow: value }))));
    const updated = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
    assert.equal(updated.mcAutoCubSaleKeep, value);
    rows[0].amount = 100005;
    active = true;
    calls.length = 0;
    await new RanchEngine().runAutoSale({ cgi, ranch: updated, uId: '990077', active: () => active,
      gamedata: catalog, log: assert.fail, onAuthExpired: assert.fail });
    assert.deepEqual(calls, expected);
  }
});
