import assert from 'node:assert/strict';
import nativeSaleReceipts from './support/ranch-sale-receipts.json' with { type: 'json' };
import { execFileSync } from 'node:child_process';
import { deflateSync } from 'node:zlib';
import { fileURLToPath } from 'node:url';
import { mkdtempSync, readFileSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test, { after } from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS, nativeOptionRangeError } from '../src/config.ts';
import { loadOptions, openDb, upsertAccount } from '../src/db.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { parseAnimals } from '../src/qq/gamedata.ts';
import { RanchEngine } from '../src/workers/ranchEngine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { EMPTY_CUB_LOCKS, ranchTrainingCans, readRanchCubs } from '../src/workers/modules/ranchCubBag.ts';

const cub = (tId, amount, extra = {}) => ({ type: 9, tId, amount, price: 25, lv: 5, ...extra });

test('金钻幼崽背包保留目录的窝棚文字', () => {
  const species = parseAnimals(readFileSync(new URL('../../../xml/animal.xml', import.meta.url), 'utf8'));
  const rows = readRanchCubs([2001, 2002, 5031, 5032].map(id => cub(id, 1)), id => species.find(row => row.id === id));
  assert.deepEqual(rows.map(row => [row.house, row.houseLabel]), [
    ['pe', '金钻棚'], ['wo', '金钻窝'], ['wo', '金钻窝'], ['pe', '金钻棚'],
  ]);
});
const directory = mkdtempSync(join(tmpdir(), 'qqhelper-cub-bag-'));
const db = openDb(directory);
after(() => db.close());
const catalog = {
  animals: [31, 32, 33, 34].map((id) => ({ id, name: `测试幼崽 ${id}`, house: id === 32 ? 'pe' : 'wo', buyPrice: 250, level: 1 })),
  animal(id) { return this.animals.find((animal) => animal.id === id); },
};

function fixture(inventory, sale = (fields) => fields.type === '0' ? { money: 40 } : { ecode: 0, money: 18 }, config = {}) {
  const calls = [];
  const session = {
    now: () => 1_800_000_000_000, gtk: () => 0, authMode: () => 'oauth',
    authExpired: false, loggedIn: true, qq: '900001', nickname: '隔离账号', uId: '900001',
    async fetch(url, init) {
      const path = new URL(url).pathname.split('/').at(-1);
      const form = Object.fromEntries(new URLSearchParams(init.body));
      if (path === 'cgi_get_package') {
        calls.push(['bag']);
        return inventory instanceof Response ? inventory.clone() : Response.json(inventory);
      }
      if (path === 'cgi_get_animals') return Response.json([{ cId: 31 }, { cId: 32 }]);
      if (path === 'cgi_get_rep_history') {
        if (config.trackReads) calls.push(['history', form.uIdx]);
        return Response.json(config.history ?? [{ cId: 10031, harvest: 20 }, { cId: 10032, harvest: 19 }, { cId: 10033, harvest: 10 }]);
      }
      if (path === 'cgi_get_toollist') {
        if (config.trackReads) calls.push(['tools', form.uIdx, form.appid]);
        return config.tools instanceof Response ? config.tools.clone() : Response.json(config.tools ?? []);
      }
      if (path === 'cgi_get_repertory') {
        calls.push(['lock', form.cId, form.target, form.locktype]);
        if (config.lockReply) return config.lockReply(form);
        return Response.json(form.cId === '34' ? { code: -1 } : { code: 1 });
      }
      if (path === 'cgi_sale_cub') {
        calls.push(['sell', form.id, form.num, form.type]);
        const result = await sale(form);
        return result instanceof Response ? result : Response.json(result);
      }
      assert.fail(path);
    },
  };
  const cgi = new CgiClient(session, '', config.events);
  const worker = (id) => new AccountWorker(id, session, cgi, catalog, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  return { calls, cgi, worker, engine: new RanchEngine() };
}

test('幼崽放养锁与出售锁按账号保存，出售锁才同步服务器，手动放养挡住本机锁', async () => {
    const { worker, calls } = fixture([cub(31, 8), cub(32, 1, { lock: true }), cub(34, 2)]);
    const first = upsertAccount('900001', '账号一', 0, '', '900001');
    const second = upsertAccount('900002', '账号二', 0, '', '900002');
    const current = worker(first.id);
    assert.match(await current.lockMcCubs('raise', [31, 31, 32]), /锁定 2 项，解锁 0 项/);
    assert.equal(await current.raiseMcCub(31), '幼崽已锁定放养');
    assert.deepEqual(calls, []);
    assert.match(await current.lockMcCubs('sell', [31, 34]), /服务器确认 1\/2 项/);
    assert.match(await current.lockMcCubs('raise', [32, 34]), /锁定 1 项，解锁 1 项/);
    assert.deepEqual(loadOptions(first.id, 'cubBagLocks', EMPTY_CUB_LOCKS), {
      AnimalsLock: [{ aId: 31 }, { aId: 34 }], AnimalsSaleLock: [{ aId: 31 }, { aId: 34 }],
    });
    const reloaded = worker(first.id);
    assert.deepEqual((await reloaded.mcBagData()).cubs.map(({ id, raiseLocked, saleLocked }) => [id, raiseLocked, saleLocked]), [
      [31, true, true], [32, false, true], [34, true, true],
    ]);
    assert.deepEqual((await worker(second.id).mcBagData()).cubs.map(({ id, raiseLocked, saleLocked }) => [id, raiseLocked, saleLocked]), [
      [31, false, false], [32, false, true], [34, false, false],
    ]);
    assert.match(await reloaded.lockMcCubs('sell', [31]), /锁定 0 项，解锁 1 项/);
    assert.match(await reloaded.lockMcCubs('sell', [32]), /锁定 0 项，解锁 1 项/);
    assert.deepEqual(calls.filter(([kind]) => kind !== 'bag'), [
      ['lock', '31', 'lock', '1'], ['lock', '34', 'lock', '1'], ['lock', '31', 'unlock', '1'], ['lock', '32', 'unlock', '1'],
    ]);
});

test('出售解锁被拒后按本机目标更新行，重新读取库存时恢复服务器锁', async () => {
  const { worker, calls } = fixture([cub(34, 2, { lock: true }), cub(31, 3)]);
  const account = upsertAccount('910034', '锁定回包测试', 0, '', '910034');
  const current = worker(account.id);
  const result = await current.updateCubLocks('sell', [34, 31], undefined, new Set([34]));
  assert.deepEqual(result.changes, [{ id: 34, locked: false }, { id: 31, locked: true }]);
  assert.match(result.message, /服务器确认 1\/2 项/);
  assert.deepEqual(calls, [['lock', '34', 'unlock', '1'], ['lock', '31', 'lock', '1']]);
  assert.deepEqual(loadOptions(account.id, 'cubBagLocks', EMPTY_CUB_LOCKS).AnimalsSaleLock, [{ aId: 31 }]);
  const { cubs } = await worker(account.id).mcBagData();
  assert.deepEqual(cubs.map(row => [row.id, row.saleLocked]), [[34, true], [31, true]]);
});

test('幼崽出售锁在同步各行前保存，重试耗尽后继续保存下一行', async () => {
  const { worker, cgi } = fixture([cub(31, 1), cub(32, 1), cub(33, 1)]);
  const account = upsertAccount('910035', '锁定顺序测试', 0, '', '910035');
  const saved = () => loadOptions(account.id, 'cubBagLocks', EMPTY_CUB_LOCKS).AnimalsSaleLock.map(row => row.aId);
  const writes = [];
  cgi.setRanchInventoryLock = async id => {
    writes.push([id, saved()]);
    if (id === 32) return { ok: false, data: null, message: '牧场锁定回包无法读取', ranchWriteReturned: false, attempts: 4 };
    return { ok: true, data: { code: 1 }, message: 'ok', ranchWriteReturned: true };
  };
  const result = await worker(account.id).updateCubLocks('sell', [31, 32, 33], undefined, new Set());
  assert.deepEqual(writes, [[31, [31]], [32, [31, 32]], [33, [31, 32, 33]]]);
  assert.deepEqual(saved(), [31, 32, 33]);
  assert.deepEqual(result.changes, [31, 32, 33].map(id => ({ id, locked: true })));
  assert.match(result.message, /服务器确认 2\/3 项/);
});

test('同编号幼崽按各行文字反转，两种锁分别保存最后一次处理的目标', async () => {
  const { worker, calls } = fixture([cub(31, 2), cub(31, 5, { lock: true })]);
  const account = upsertAccount('910061', '同号行锁', 0, '', '900001');
  const current = worker(account.id);
  const raise = await current.updateCubLocks('raise', [31, 31], undefined, [true, false]);
  assert.deepEqual(raise.changes, [{ id: 31, locked: false }, { id: 31, locked: true }]);
  assert.deepEqual(calls, []);
  const sale = await current.updateCubLocks('sell', [31, 31], undefined, [false, true]);
  assert.deepEqual(sale.changes, [{ id: 31, locked: true }, { id: 31, locked: false }]);
  assert.deepEqual(calls, [['lock', '31', 'lock', '1'], ['lock', '31', 'unlock', '1']]);
  assert.deepEqual(loadOptions(account.id, 'cubBagLocks', EMPTY_CUB_LOCKS), { AnimalsLock: [{ aId: 31 }], AnimalsSaleLock: [] });
});

test('出售锁对缺码对象和截断的 JSON 分别发送一次和四次，然后继续下一行', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  for (const [qq, raw, expectedIds] of [
    ['910036', '{}', [31, 32, 33]],
    ['910037', '{', [31, 32, 32, 32, 32, 33]],
  ]) {
    const { calls, worker } = fixture([], undefined, {
      lockReply: form => form.cId === '32' ? new Response(raw) : Response.json({ code: 1 }),
    });
    const account = upsertAccount(qq, '幼崽锁回包', 0, '', qq);
    const result = await worker(account.id).updateCubLocks('sell', [31, 32, 33], undefined, new Set());
    assert.deepEqual(calls, expectedIds.map(id => ['lock', String(id), 'lock', '1']));
    assert.deepEqual(result.changes.map(change => change.id), [...new Set(expectedIds)]);
    assert.ok(result.message.endsWith('服务器确认 2/3 项'), result.message);
  }
});

test('幼崽出售锁按第四次可解析回包的 code 确认并继续下一行', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const replies = ['{', '{"errorType":"timeOut"}', '{"ecode":-10000}', '{"errorType":"timeOut","code":1}'];
  const { calls, worker } = fixture([], undefined, {
    lockReply: form => form.cId === '31' ? new Response(replies.shift()) : Response.json({ code: 1 }),
  });
  const account = upsertAccount('910038', '幼崽锁重试', 0, '', '910038');
  const result = await worker(account.id).updateCubLocks('sell', [31, 32], undefined, new Set());
  assert.deepEqual(calls.map(call => call[1]), ['31', '31', '31', '31', '32']);
  assert.ok(result.message.endsWith('服务器确认 2/2 项'), result.message);
});

test('锁定重试期间更换授权时，旧批次及等待队列的旧请求均停止', async () => {
  const retryStarted = Promise.withResolvers();
  const release = Promise.withResolvers();
  let attempts = 0;
  const { worker, calls } = fixture([], undefined, {
    lockReply: async () => {
      if (++attempts === 1) return new Response('{');
      retryStarted.resolve();
      await release.promise;
      return Response.json({ code: 1 });
    },
  });
  const account = upsertAccount('910039', '锁定授权切换', 0, '', '910039');
  const current = worker(account.id);
  const first = current.updateCubLocks('sell', [31, 32], undefined, new Set());
  await retryStarted.promise;
  const queued = current.updateCubLocks('sell', [33], undefined, new Set());
  current.ranchAuthRevision++;
  release.resolve();
  for (const result of await Promise.all([first, queued])) {
    assert.match(result.message, /账号会话已变化/);
    assert.deepEqual(result.changes, []);
  }
  assert.deepEqual(calls.map(call => call[1]), ['31', '31']);
  assert.deepEqual(loadOptions(account.id, 'cubBagLocks', EMPTY_CUB_LOCKS).AnimalsSaleLock, [{ aId: 31 }]);
});

test('幼崽名单设置只显示已确认三星，背包罐头与幼崽各按原版类型读取', async () => {
    const { worker } = fixture([
      cub(31, 5, { tDesc: '测试备注' }), cub(32, 2), { type: 7, tId: 555, amount: 2, tName: '普通罐头' },
      { type: 7, tId: 556, amount: 4, tDesc: '仅能用于活动' }, { type: 1, tId: 31, amount: 3 },
    ]);
    const current = worker(upsertAccount('900003', '隔离账号', 0, '', '900003').id);
    assert.deepEqual((await current.cubSaleOptions(true)).rows.map(({ id }) => id), [31]);
    assert.deepEqual((await current.cubSaleOptions(false)).rows.map(({ id }) => id), [31, 33]);
    const { cubs, tools } = await current.mcBagData();
    assert.deepEqual(cubs.map(({ id, level, num, price, stars, desc }) => [id, level, num, price, stars, desc]), [
      [31, 5, 5, 12, 3, '测试备注'], [32, 5, 2, 12, 2, ''],
    ]);
    assert.deepEqual(tools, [{ id: 555, num: 2, name: '', desc: '' }]);
    assert.match(nativeOptionRangeError('ranch', { mcAutoCubSaleKeep: 100000 }, RANCH_DEFAULTS), /99999/);
});

test('三星幼崽名单取排序后首条同号库存，等级取最后装入目录的值', async () => {
  const { worker, cgi } = fixture([cub(31, 5, { lv: 2 }), cub(31, 7, { lv: 9 }), cub(31, 3, { lv: 4 }),
    { type: 7, tId: 31, amount: 20 }]);
  const current = worker(upsertAccount('910164', '三星名单库存', 0, '', '900001').id);
  const labels = async owned => (await current.cubSaleOptions(owned)).rows.map(({ id, extra }) => [id, extra]);
  assert.deepEqual(await labels(true), [[31, '三星 · 库存 7']]);
  assert.equal((await current.cubSaleOptions(true)).rows[0].level, 4);
  assert.deepEqual(await labels(false), [[31, '三星 · 库存 7'], [33, '三星 · 库存 0']]);
  cgi.getPasturePackage = async () => ({ ok: false, data: null, message: '未取得牧场背包' });
  assert.deepEqual(await labels(false), [[31, '三星 · 库存未知'], [33, '三星 · 库存未知']]);
  assert.equal((await current.cubSaleOptions(true)).error, '未取得牧场背包');
});

test('设置中的三星名单只读取当前图鉴与背包，切换筛选时不发游戏请求', async () => {
  const { worker, calls } = fixture([], undefined, { trackReads: true });
  const current = worker(upsertAccount('910216', '三星名单开窗', 0, '', '900001').id);
  const choose = async (owned) => (await current.cubSaleOptions(owned, true)).rows.map(({ id, level, extra }) => [id, level, extra]);
  assert.deepEqual(await choose(true), []);
  await current.observeRanchNativeReply('GetAnimals', { ok: true, data: [{ cId: 31 }] });
  await current.observeRanchNativeReply('MCMyHistory', { ok: true, data: [{ cId: 10031, harvest: 20 }, { cId: 10033, harvest: 10 }] });
  await current.observeRanchNativeReply('MCGetBag', { ok: true, data: [cub(31, 5, { lv: 8 }), cub(31, 4, { lv: 6 })] });
  assert.deepEqual(await choose(true), [[31, 6, '三星 · 库存 5']]);
  assert.deepEqual(await choose(false), [[31, 6, '三星 · 库存 5'], [33, 1, '三星 · 库存 0']]);
  assert.deepEqual(calls, []);
});

test('幼崽背包按原版交换排序，收获一次即点亮，罐头名称和备注来自目录', async () => {
  const { worker, calls } = fixture([
    cub(31, 4, { lv: 5 }), cub(32, 3, { lv: 5 }), cub(33, 7, { lv: 9 }), cub(34, 0),
    { type: 7, tId: 555, amount: 2, tName: '库存别名', tDesc: '库存备注' },
    { type: 7, tId: 556, amount: 4, tDesc: '该道具仅能用于活动' },
  ], undefined, {
    trackReads: true,
    history: [{ cId: 10031, harvest: 1 }, { cId: 10032, harvest: 0 }, { cId: 10033, harvest: 5 }],
    tools: [
      { type: 7, id: 555, name: '目录罐头', description: '目录备注' },
      { type: 7, id: 556, name: '过滤的道具', description: '普通目录描述' },
    ],
  });
  const current = worker(upsertAccount('900005', '背包目录隔离', 0, '', '900001').id);
  const first = await current.mcBagData();
  assert.deepEqual(first.cubs.map(({ id, bookLit, stars }) => [id, bookLit, stars]), [
    [33, true, undefined], [32, false, undefined], [31, true, undefined],
  ]);
  assert.deepEqual(first.tools, [{ id: 555, num: 2, name: '目录罐头', desc: '目录备注' }]);
  assert.deepEqual(calls, [['bag'], ['history', '900001'], ['tools', '900001', '358']]);
  assert.deepEqual(await current.mcBagData(), first);
  assert.equal(calls.at(-1)[0], 'bag');
  assert.equal(calls.length, 4);
});

test('牧场背包的两个刷新按钮只读取库存，再填当前表的缓存资料', async () => {
  const source = [cub(31, 4), { type: 7, tId: 555, amount: 2 }];
  const { worker, calls } = fixture(source, undefined, { trackReads: true, tools: [{ type: 7, id: 555, name: '普通罐头' }] });
  const current = worker(upsertAccount('910054', '分类刷新', 0, '', '900001').id);
  const cans = await current.mcBagData('mctools');
  assert.deepEqual(cans.tools.map(row => row.num), [2]);
  assert.deepEqual(cans.cubs, []);
  assert.deepEqual(calls.splice(0), [['bag']]);
  const animals = await current.mcBagData('cubs');
  assert.deepEqual(animals.cubs.map(row => row.num), [4]);
  assert.deepEqual(animals.tools, []);
  assert.equal(animals.cubs[0].bookLit, false);
  assert.deepEqual(calls.splice(0), [['bag']]);
  await current.observeRanchNativeReply('MCMyHistory', { ok: true, data: [{ cId: 10031, harvest: 2 }] });
  await current.observeRanchNativeReply('MCTool', { ok: true, data: [{ type: 7, id: 555, name: '普通罐头' }] });
  assert.equal((await current.mcBagData('cubs')).cubs[0].bookLit, true);
  assert.equal((await current.mcBagData('mctools')).tools[0].name, '普通罐头');
  assert.deepEqual(calls, [['bag'], ['bag']]);
});

test('打开牧场背包按授权复用最近的成功回包，显式刷新覆盖缓存，空库存也能复用', async () => {
  const source = [cub(31, 3)];
  const { worker, calls } = fixture(source);
  const current = worker(upsertAccount('910055', '背包开窗缓存', 0, '', '900001').id);
  const counts = async (opening) => (await current.mcBagData('cubs', opening)).cubs.map(row => row.num);
  assert.deepEqual(await counts(true), []);
  assert.deepEqual(calls, []);
  await current.observeRanchNativeReply('MCGetBag', { ok: true, data: [cub(31, 3)] });
  assert.deepEqual(await counts(true), [3]);
  source[0].amount = 6;
  assert.deepEqual(await counts(true), [3]);
  assert.deepEqual(await counts(false), [6]);
  await current.observeRanchNativeReply('MCGetBag', { ok: true, data: [] });
  await current.observeRanchNativeReply('MCGetBag', { ok: false, data: [cub(31, 900)] });
  assert.deepEqual(await counts(true), []);
  assert.deepEqual(calls, [['bag']]);
  current.clearRanchSession();
  assert.deepEqual(await counts(true), []);
  assert.deepEqual(calls, [['bag']]);
});

test('打开背包只读已有图鉴和工具目录，缺资料也不触发补查', async () => {
  const { worker, calls } = fixture([], undefined, { trackReads: true });
  const current = worker(upsertAccount('910057', '开窗资料', 0, '', '900001').id);
  await current.observeRanchNativeReply('MCGetBag', { ok: true, data: [cub(31, 3), { type: 7, tId: 555, amount: 4 }] });
  const open = () => current.mcBagData('both', true);
  const before = await open();
  assert.equal(before.cubs[0].bookLit, false);
  assert.equal(before.tools[0].num, 4);
  await current.observeRanchNativeReply('MCMyHistory', { ok: true, data: [{ cId: 10031, harvest: 2 }] });
  await current.observeRanchNativeReply('MCTool', { ok: true, data: [{ type: 7, id: 555, name: '普通罐头' }] });
  const after = await open();
  assert.equal(after.cubs[0].bookLit, true);
  assert.equal(after.tools[0].name, '');
  await current.observeRanchNativeReply('MCGetBag', { ok: true, data: [{ type: 7, tId: 555, amount: 4 }] });
  assert.equal((await open()).tools[0].name, '普通罐头');
  assert.deepEqual(calls, []);
});

test('背包回执先更新工作器后才返回窗口，旧窗口请求不覆盖后到的库存和目录', async () => {
  const { worker, cgi } = fixture([]);
  const current = worker(upsertAccount('910085', '背包回执次序', 0, '', '900001').id);
  const first = { ok: true, data: [{ type: 7, tId: 555, amount: 4 }] };
  const observed = Promise.withResolvers();
  const release = Promise.withResolvers();
  cgi.getPasturePackage = async () => {
    await current.observeRanchNativeReply('MCGetBag', first);
    observed.resolve();
    await release.promise;
    return first;
  };
  const firstWindow = current.mcBagData('mctools');
  await observed.promise;
  await current.observeRanchNativeReply('MCTool', { ok: true, data: [{ type: 7, id: 555, name: '新目录' }] });
  await current.observeRanchNativeReply('MCGetBag', { ok: true, data: [{ type: 7, tId: 555, amount: 2 }] });
  release.resolve();
  const old = (await firstWindow).tools[0];
  const latest = (await current.mcBagData('mctools', true)).tools[0];
  assert.deepEqual([old.num, old.name, latest.num, latest.name], [4, '', 2, '新目录']);
});

test('背包合并读取按自己的补查回执显示目录，新库存绑定后到的目录', async () => {
  const bag = [1, 2].map(tId => ({ type: 7, tId, amount: 3 }));
  const { worker, cgi } = fixture(bag);
  const current = worker(upsertAccount('910214', '目录回执顺序', 0, '', '900001').id);
  const first = { ok: true, data: [{ type: 7, id: 1, name: '一号' }] };
  cgi.callMC = async (action) => {
    assert.equal(action, 'MCTool');
    await current.observeRanchNativeReply('MCTool', first);
    await current.observeRanchNativeReply('MCTool', { ok: true, data: [{ type: 7, id: 2, name: '二号' }] });
    return first;
  };
  cgi.getPasturePackage = async () => ({ ok: true, data: bag });
  assert.deepEqual((await current.mcBagData()).tools.map(tool => tool.name), ['一号', '']);
  assert.deepEqual((await current.mcBagData('mctools')).tools.map(tool => tool.name), ['一号', '二号']);
});

test('合并读取等待幼崽历史时到达工具目录，沿用该目录显示罐头', async () => {
  const { worker, cgi } = fixture([]);
  const current = worker(upsertAccount('910215', '背包补查目录', 0, '', '900001').id);
  cgi.getPasturePackage = async () => ({ ok: true, data: [cub(31, 1), { type: 7, tId: 1, amount: 3 }] });
  cgi.callMC = async (action) => {
    assert.equal(action, 'MCMyHistory');
    await current.observeRanchNativeReply('MCTool', { ok: true, data: [{ type: 7, id: 1, name: '一号' }] });
    return { ok: true, data: [] };
  };
  assert.deepEqual((await current.mcBagData()).tools.map(tool => tool.name), ['一号']);
  assert.deepEqual((await current.mcBagData('mctools', true)).tools.map(tool => tool.name), ['']);
});

test('同一授权的罐头目录保留最早登记的名称与说明，新增编号单独补入', async () => {
  const { worker } = fixture([]);
  const current = worker(upsertAccount('910058', '罐头目录续读', 0, '', '900001').id);
  const observe = (action, data) => current.observeRanchNativeReply(action, { ok: true, data });
  const first = { type: 7, id: 1, name: '普通罐头', description: '五秒', effect: 5 };
  const changed = { ...first, name: '后续名称', description: '九十秒', effect: 90 };
  const added = { ...first, id: 2, name: '第二种', description: '十秒', effect: 10 };
  const bag = [1, 2].map(tId => ({ type: 7, tId, amount: 2 }));
  const labels = async () => (await current.mcBagData('mctools', true)).tools.map(row => [row.name, row.desc]);
  await observe('MCTool', [first]);
  await observe('MCGetBag', bag);
  assert.deepEqual(await labels(), [['普通罐头', '五秒'], ['', '']]);
  await observe('MCTool', [changed, added]);
  assert.deepEqual(await labels(), [['普通罐头', '五秒'], ['', '']]);
  await observe('MCTool', []);
  await observe('MCGetBag', bag);
  assert.deepEqual(await labels(), [['普通罐头', '五秒'], ['第二种', '十秒']]);
  current.clearRanchSession();
  await observe('MCTool', [changed]);
  await observe('MCGetBag', bag.slice(0, 1));
  assert.deepEqual(await labels(), [['后续名称', '九十秒']]);
});

test('喂罐成功后回读背包之前开窗，显示本次选中库存行的剩余数', async () => {
  const { worker, cgi } = fixture([]);
  const current = worker(upsertAccount('910163', '喂罐后开窗', 0, '', '900001').id);
  const now = 1800000000;
  const home = { serverTime: { time: now }, animal: [{ serial: 1, cId: 31, buyTime: 1, status: 2, statusNext: 3, growTimeNext: 2 }] };
  await current.observeRanchNativeReply('MCTool', { ok: true, data: [{ type: 7, id: 8, effect: 5 }] });
  const rows = [1, 4].map(amount => ({ type: 7, tId: 8, amount }));
  await current.observeRanchNativeReply('MCGetBag', { ok: true, data: rows });
  cgi.callMC = async action => { assert.equal(action, 'MCUseTool'); return { ok: true, data: { ecode: 0 } }; };
  cgi.getPasturePackage = async () => {
    const bag = await current.mcBagData('mctools', true);
    assert.deepEqual(bag.tools.map(row => row.num), [0, 4]);
    return { ok: true, data: [rows[1]] };
  };
  const result = await current.ranchCanClock.inspect(home, catalog, cgi, '900001', () => now, () => true, () => true, () => {});
  assert.equal(result, 'refresh');
  assert.deepEqual((await current.mcBagData('mctools', true)).tools.map(row => row.num), [4]);
  assert.deepEqual(rows.map(row => row.amount), [1, 4]);
});

test('库存说明先转换为原版文本再过滤，目录文本同时用于罐头窗口', async () => {
  const { worker } = fixture([]);
  const current = worker(upsertAccount('910063', '道具目录文本', 0, '', '910063').id);
  const bag = { ok: true, data: [
    { type: 7, tId: 1, amount: 3, tDesc: { 用途: '仅能用于活动' } },
    { type: 7, tId: 2, amount: 4, tDesc: '库存备注' },
    { type: 7, tId: 3, amount: 5, tName: '库存别名', tDesc: '库存备注' },
    cub(31, 1, { desc: '额外字段' }), cub(32, 1, { tDesc: ['样本'] }),
  ] };
  const catalog = { ok: true, data: [
    { type: 7, id: 1, effect: 1 }, { type: 7, id: 2, name: 1.5, description: { note: 'sample' }, effect: 10 },
  ] };
  await current.observeRanchNativeReply('MCTool', catalog);
  await current.observeRanchNativeReply('MCGetBag', bag);
  const result = await current.mcBagData('both', true);
  assert.deepEqual(result.tools, [
    { id: 2, num: 4, name: '1', desc: '{"note":"sample"}' },
    { id: 3, num: 5, name: '', desc: '' },
  ]);
  assert.deepEqual(result.cubs.map(row => row.desc), ['', '["样本"]']);
  assert.deepEqual(ranchTrainingCans(bag, catalog).selected, { id: 2, num: 4, effect: 10 });
});

test('牧场首页先预读背包再读仓库，开窗等待预读且不重复取库存', async () => {
  const { worker, cgi, calls } = fixture([cub(31, 4)]);
  const current = worker(upsertAccount('910056', '首页背包', 0, '', '900001').id);
  const started = Promise.withResolvers();
  const release = Promise.withResolvers();
  const getBag = cgi.getPasturePackage.bind(cgi);
  cgi.getPasturePackage = async () => { started.resolve(); await release.promise; return getBag(); };
  cgi.getPastureRepertory = async () => { calls.push(['warehouse']); return { ok: true, data: [] }; };
  current.enableWarehouseStartup();
  current.rememberOwnPasture({ user: { uId: '900001', exp: 100 }, serverTime: { time: 1800000000 }, animal: [] });
  await started.promise;
  const opened = current.mcBagData('cubs', true);
  release.resolve();
  assert.deepEqual((await opened).cubs.map(row => row.num), [4]);
  assert.deepEqual(calls, [['bag'], ['warehouse']]);
});

test('幼崽等级只取 lv 的低 32 位，按转换后的值排序', () => {
  const cases = [[undefined, 0], [null, 0], [true, 1], [false, 0], [4294967295, -1], [4294967297, 1],
    [1.5, 2], [2.5, 2], [-1.9, -2], [' 12', 12], ['12 ', 0], ['+$10', 16], ['0xFFFFFFFFFFFFFFFF', -1],
    ['9223372036854775809', 0], ['3.5', 0]];
  const rows = cases.map(([lv], index) => cub(31 + index, 1, { lv, level: 77 }));
  const sorted = readRanchCubs(rows, () => ({ level: 99 }));
  assert.deepEqual(sorted.map(row => row.level), cases.map(([, n]) => n).sort((a, b) => b - a));
  for (const row of sorted) assert.equal(row.level, cases[row.id - 31][1]);
});

test('背包按原字段和 64 位门槛识别幼崽，自动出售只处理可用库存', async () => {
  const source = [
    { cId: 31, num: 3 }, { tId: 31, amount: 3 }, { type: 9, id: 31, amount: 3 },
    { type: 9, cId: 31, amount: 3 }, { type: 9, tId: 31, count: 3 }, { type: 9, tId: 31, num: 3 },
    cub(31, -1), cub(31, 3, { type: '4294967305' }), cub('4294967328', '4294967299'),
    cub(33, '4294967296'), cub(34, '4294967295'),
  ];
  const { worker, cgi, calls, engine } = fixture(source);
  const account = upsertAccount('910049', '幼崽库存字段', 0, '', '910049');
  const { cubs } = await worker(account.id).mcBagData();
  assert.deepEqual(cubs.map(row => [row.id, row.num]), [[32, 3], [33, 0], [34, -1]]);
  calls.length = 0;
  await engine.runAutoSale({ cgi, uId: '900001', gamedata: catalog, log() {}, onAuthExpired: assert.fail,
    ranch: { ...RANCH_DEFAULTS, mcAutoCubSale: true, mcCubSaleIds: '31/32/33/34', mcAutoCubSaleKeep: 1 } });
  assert.deepEqual(calls, [['bag'], ['sell', '32', '2', '1'], ['bag']]);
});

test('幼崽卖价先按有符号 64 位除二，再取低 32 位', () => {
  for (const [price, expected] of [[0, 0], [24, 12], [25, 12], [-25, -12],
    ['4294967296', -2147483648], ['9223372036854775807', -1]]) {
    const [row] = readRanchCubs([cub(31, 3, { price })], catalog.animal.bind(catalog));
    assert.equal(row.price, expected);
  }
});

test('游戏原始背包与工具目录保留未加引号的整数，再按各字段宽度解码', async () => {
  const bag = new Response('callback([' +
    '{"type":9,"tId":9007199254741023,"amount":9007199254740999,"lv":9007199254740995,"price":9007199254740999},' +
    '{"type":9,"tId":32,"amount":9223372036854775808},' +
    '{"type":9,"tId":33,"amount":18446744073709551615},' +
    '{"type":7,"tId":9007199254740993,"amount":9007199254740995},' +
    '{"type":7,"tId":0,"amount":2},{"type":7,"tId":-1,"amount":1}]);');
  const tools = new Response('[{"type":9007199254740999,"id":9007199254740993,"effect":9007199254740997,"name":"普通罐头"},' +
    '{"type":7,"id":4294967296,"effect":4,"name":"零号"},{"type":7,"id":4294967295,"effect":3,"name":"负一号"}]');
  const { worker, cgi } = fixture(bag, undefined, { tools });
  const current = worker(upsertAccount('910064', '原始整数库存', 0, '', '910064').id);
  const result = await current.mcBagData();
  assert.deepEqual(result.cubs.map(row => [row.id, row.num, row.level, row.price]), [[31, 7, 3, 3], [33, -1717986919, 0, 0]]);
  assert.deepEqual(result.tools, [{ id: 1, num: 3, name: '普通罐头', desc: '' },
    { id: 0, num: 2, name: '零号', desc: '' }, { id: -1, num: 1, name: '负一号', desc: '' }]);
  assert.deepEqual(ranchTrainingCans(await cgi.getPasturePackage(), await cgi.callMC('MCTool', {})).selected,
    { id: -1, num: 1, effect: 3 });
});

test('手动幼崽出售跳过本机和服务器出售锁，提交实际数量及原版全部卖出表单', async () => {
    const { worker, calls } = fixture([cub(31, 8), cub(32, 10, { lock: true }), cub(33, 3)]);
    const current = worker(upsertAccount('900004', '隔离账号', 0, '', '900004').id);
    await current.lockMcCubs('sell', [31]);
    assert.match(await current.sellMcCubs([{ id: 31, num: 8 }, { id: 32, num: 10 }, { id: 33, num: 30 }]),
      /已确认卖出 1 项幼崽，金币 \+18，跳过 2 项/);
    assert.match(await current.sellMcCubs([], true), /已确认全部卖出幼崽，金币 \+40/);
    assert.deepEqual(calls, [['bag'], ['lock', '31', 'lock', '1'], ['bag'], ['sell', '33', '3', '1'], ['sell', undefined, undefined, '0']]);
});

test('逐项售崽按原版文本零确认，回执金币取有符号低位', async () => {
  const replies = ['{"ecode":"00","name":"未确认","money":40}', '{"ecode":0.5,"name":"绵羊","num":"002","money":9007199254740999}'];
  const { worker } = fixture([cub(31, 8), cub(32, 8)], () => new Response(replies.shift()));
  const current = worker(upsertAccount('910071', '售崽回执', 0, '', '910071').id);
  const logs = [];
  current.log = (_, message) => logs.push(message);
  const message = await current.sellMcCubs([{id:31,num:1},{id:32,num:1}]);
  assert.match(message, /已确认卖出 1 项幼崽，金币 \+7/);
  assert.deepEqual(logs.filter(line => line.startsWith('回收幼崽 ')), ['回收幼崽 绵羊×002 金币+7']);
  assert.equal(replies.length, 0);
});

test('单项幼崽回执缺少文本零时继续下一行，要求重新登录时中止本批', async () => {
  const items = [31, 32].map(id => ({ id, num: 1 }));
  for (const [first, shouldContinue] of [[{ money: 80 }, true], [{ ecode: '未知' }, true],
    [{ ecode: 0, errorContent: '请重新登录', money: 80 }, false]]) {
    const replies = [first, { ecode: '0', money: 7 }];
    const { worker, calls } = fixture([cub(31, 2), cub(32, 2)], () => replies.shift());
    const current = worker(upsertAccount('910096', '逐行售崽回执', 0, '', '900001').id);
    const result = await current.sellMcCubs(items);
    assert.deepEqual(calls.filter(([action]) => action === 'sell').map(([, id]) => id), shouldContinue ? ['31', '32'] : ['31']);
    assert.ok(result.includes(shouldContinue ? '已确认卖出 1 项幼崽，金币 +7' : '已确认卖出 0 项幼崽'));
  }
});

test('半价全部回收只以正数金币为成功，保留拒绝的服务器说明', async () => {
  const replies = [{ code: 1 }, { money: 0, goldDiamond: 50, errorContent: '没有可回收的幼崽' }, { money: '80' },
    new Response('{"money":9007199254740999}'), {money:4294967295,errorContent:'回收未确认'}, {money:'+$100000000'}];
  const { worker, calls } = fixture([], () => replies.shift());
  const current = worker(upsertAccount('900006', '全部回收隔离', 0, '', '900001').id);
  const logs = [];
  current.log = (channel, text) => { if (channel === 'ranch') logs.push(text); };
  assert.equal(await current.sellMcCubs([], true), '未确认全部卖出幼崽');
  assert.equal(await current.sellMcCubs([], true), '没有可回收的幼崽');
  assert.equal(await current.sellMcCubs([], true), '已确认全部卖出幼崽，金币 +80');
  assert.equal(await current.sellMcCubs([], true), '已确认全部卖出幼崽，金币 +7');
  assert.equal(await current.sellMcCubs([], true), '回收未确认');
  assert.equal(await current.sellMcCubs([], true), '未确认全部卖出幼崽');
  assert.deepEqual(calls, Array.from({ length: 6 }, () => ['sell', undefined, undefined, '0']));
  assert.deepEqual(logs, ['没有可回收的幼崽', '一键回收幼崽成功 金币+80', '一键回收幼崽成功 金币+7', '回收未确认']);
});

test('两种售崽入口逐份对照原版回执矩阵', async () => {
  let body;
  const {worker} = fixture([cub(31, 2)], () => new Response(body));
  const current = worker(upsertAccount('910073', '售崽回执对照', 0, '', '910073').id);
  for (const sample of nativeSaleReceipts) {
    body = sample.body;
    assert.equal((await current.sellMcCubs([{id:31,num:1}])).includes('已确认卖出 1 项'), sample.cub, body);
    assert.equal((await current.sellMcCubs([], true)).startsWith('已确认全部卖出'), sample.allCubs, body);
  }
});

test('半价回收区分附金额的一般负码、超时、重新登录和部分回包', async () => {
  const replies = [{ecode:-7, money:12}, new Response('{"ecode":-9007199254740993,"money":13}'),
    {ecode:-10000, money:12}, {errorType:'timeOut', money:12},
    {errorContent:'请重新登录', money:12}, new Response('{"money":12}', {status:206})];
  const { worker, calls } = fixture([], () => replies.shift());
  const current = worker(upsertAccount('910072', '半价回收回执', 0, '', '910072').id);
  assert.equal(await current.sellMcCubs([], true), '已确认全部卖出幼崽，金币 +12');
  assert.equal(await current.sellMcCubs([], true), '已确认全部卖出幼崽，金币 +13');
  for (let i = 0; i < 4; i++) assert.doesNotMatch(await current.sellMcCubs([], true), /已确认全部卖出幼崽/);
  assert.deepEqual(calls, Array.from({length:6}, () => ['sell', undefined, undefined, '0']));
});

test('背包出售按窗口顺序及显示数量提交同号行，全部或空选确认均只回读一次', async () => {
  const source = [cub(31, 2), cub(32, 9)];
  const { worker, calls } = fixture(source);
  const current = worker(upsertAccount('910059', '窗口出售回读', 0, '', '900001').id);
  await current.lockMcCubs('sell', [32]);
  calls.length = 0;
  const reply = await current.sellCubBagSelection([{ id: 31, num: 7 }, { id: 32, num: 9 }, { id: 31, num: 3 }], false, true);
  assert.deepEqual(calls.splice(0), [['sell', '31', '7', '1'], ['sell', '31', '3', '1'], ['bag']]);
  assert.match(reply.message, /确认卖出 2 项幼崽.*跳过 1 项/);
  assert.deepEqual(reply.cubs.map(row => row.num), [2, 9]);
  await current.sellCubBagSelection([], false, true);
  assert.deepEqual(calls.splice(0), [['bag']]);
  await current.sellCubBagSelection([], true, true);
  assert.deepEqual(calls, [['sell', undefined, undefined, '0'], ['bag']]);
});

test('背包窗口逐项及全部回收分别读取第四次回包的业务码和金额', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  let selectedAttempts = 0, allAttempts = 0;
  const { worker, calls } = fixture([cub(31, 2)], ({ type }) => {
    if (type === '0') {
      if (++allAttempts === 1) return new Response('{"money":99}', { status: 206 });
      return { ecode: -10000, money: allAttempts === 4 ? 27 : 99 };
    }
    if (++selectedAttempts === 1) return new Response('{');
    return { errorType: 'timeOut', ecode: '0', name: '羊', num: 2, money: selectedAttempts === 4 ? 10 : 99 };
  });
  const current = worker(upsertAccount('910217', '背包窗口出售重试', 0, '', '900001').id);
  const partial = await current.sellCubBagSelection([{ id: 31, num: 2 }], false, true);
  assert.equal(partial.message, '已确认卖出 1 项幼崽，金币 +10');
  assert.deepEqual(calls.splice(0), [...Array(4).fill(['sell', '31', '2', '1']), ['bag']]);
  const all = await current.sellCubBagSelection([], true, true);
  assert.equal(all.message, '已确认全部卖出幼崽，金币 +27');
  assert.deepEqual(calls, [...Array(4).fill(['sell', undefined, undefined, '0']), ['bag']]);
});

test('逐项出售途中授权切换时，旧批次结束且不再提交其他幼崽', async () => {
  const started = Promise.withResolvers();
  const released = Promise.withResolvers();
  const { worker, calls } = fixture([cub(31, 5), cub(32, 7)], async () => {
    started.resolve();
    return released.promise;
  });
  const current = worker(upsertAccount('900007', '授权切换隔离', 0, '', '900001').id);
  const sale = current.sellMcCubs([{ id: 31, num: 5 }, { id: 32, num: 7 }]);
  await started.promise;
  current.ranchAuthRevision++;
  released.resolve({ ecode: 0, money: 125 });
  assert.equal(await sale, '账号会话已变化，请刷新背包确认');
  assert.deepEqual(calls, [['bag'], ['sell', '31', '5', '1']]);
});

test('窗口出售途中更换授权，不用新授权回读或继续下一行', async () => {
  const started = Promise.withResolvers();
  const released = Promise.withResolvers();
  const { worker, calls } = fixture([], () => { started.resolve(); return released.promise; });
  const current = worker(upsertAccount('910060', '窗口出售切换授权', 0, '', '900001').id);
  const sale = current.sellCubBagSelection([{ id: 31, num: 5 }, { id: 31, num: 3 }], false, true);
  await started.promise;
  current.ranchAuthRevision++;
  released.resolve({ errorType: 'timeOut' });
  const result = await sale;
  assert.match(result.message, /账号会话已变化/);
  assert.equal(result.cubs, undefined);
  assert.deepEqual(calls, [['sell', '31', '5', '1']]);
});

test('全部回收已确认但最后一次背包回读跨授权，界面不接收旧成交提示或库存', async () => {
  for (const fromWindow of [true, false]) {
    const started = Promise.withResolvers(), release = Promise.withResolvers();
    const { worker, calls, cgi } = fixture([]);
    const current = worker(upsertAccount('910098', '回收后回读切号', 0, '', '900001').id);
    if (!fromWindow) current.ranchResourceBlock = { reason: '等待出售', round: {}, pausedRevision: 1 };
    cgi.getPasturePackage = async () => { started.resolve(); return release.promise; };
    const sale = current.sellCubBagSelection([], true, fromWindow);
    await started.promise;
    current.clearRanchSession();
    release.resolve({ ok: true, data: [cub(31, 4)] });
    assert.deepEqual(await sale, { message: '账号会话已变化，请刷新背包确认' });
    assert.deepEqual(calls, [['sell', undefined, undefined, '0']]);
    assert.deepEqual((await current.mcBagData('cubs', true)).cubs, []);
  }
});

test('在途放养和排队的副产品锁定属于原授权，旧回执不注销新会话', async () => {
  const { worker, cgi } = fixture([]);
  const current = worker(upsertAccount('910099', '仓库队列授权', 0, '', '900001').id);
  const started = Promise.withResolvers(), release = Promise.withResolvers();
  const writes = [];
  current.isCubLocked = () => false;
  current.handleAuthExpired = assert.fail;
  cgi.mcRaiseCub = async (id, num, owner) => {
    writes.push([id, num, owner]);
    started.resolve();
    return release.promise;
  };
  cgi.setRanchInventoryLock = assert.fail;
  const raising = current.raiseMcCub(31, 2);
  await started.promise;
  const locking = current.toggleStorageLock('product', 6, true);
  current.clearRanchSession();
  release.resolve({ ok: false, authExpired: true, message: '旧授权过期' });
  assert.deepEqual(await Promise.all([raising, locking]), ['账号会话已变化，请刷新背包确认', '账号会话已变化，请刷新仓库确认']);
  assert.deepEqual(writes, [[31, 2, '900001']]);
});

test('自动售崽空名单无请求，首行重试耗尽后继续处理后续名单库存', async () => {
  const timeoutCodes = [-10000, -9999.5, -10000.5, '-$2710'];
  const { cgi, calls, engine } = fixture([cub(31, 8), cub(32, 9, { lock: true }), cub(33, 7), cub(34, 23)],
    ({ id }) => id === '31' ? { ecode: timeoutCodes.shift(), money: 99 }
      : id === '32' ? { ecode: -1, errorContent: '幼崽已锁定' } : { ecode: 0, num: 2, name: '羊', money: 18 });
  const logs = [];
  const base = { cgi, uId: '900001', gamedata: catalog, log: (_, message) => logs.push(message), onAuthExpired: assert.fail };
  assert.equal(await engine.runAutoSale({ ...base, ranch: { ...RANCH_DEFAULTS, mcAutoCubSale: true } }), true);
  assert.deepEqual(calls, []);
  assert.equal(await engine.runAutoSale({ ...base, ranch: { ...RANCH_DEFAULTS, mcAutoCubSale: true, mcAutoCubSaleKeep: 5, mcCubSaleIds: '31/32/33' } }), true);
  assert.deepEqual(calls, [['bag'], ...Array(4).fill(['sell', '31', '3', '1']), ['sell', '32', '4', '1'], ['sell', '33', '2', '1'], ['bag']]);
  assert.deepEqual(logs, ['回收幼崽 羊×2 金币+18', '自动出售幼崽：已确认 1 项，保留 5 只']);
});

test('工作器自动售崽从当前授权背包取数，回读失败后先确认库存', async () => {
  let current;
  const events = {
    ranchSessionRevision: () => current.ranchAuthRevision,
    onRanchNativeReply: (action, reply) => current.observeRanchNativeReply(action, reply),
  };
  const { worker, calls } = fixture({ invalid: true }, undefined, { events });
  current = worker(upsertAccount('910062', '自动售崽背包缓存', 0, '', '910062').id);
  current.ranch = { ...RANCH_DEFAULTS, mcAutoCubSale: true, mcCubSaleIds: '31', mcAutoCubSaleKeep: 5 };
  await current.runDesktopRanchAutoSale();
  assert.deepEqual(calls, []);
  await current.observeRanchNativeReply('MCGetBag', { ok: true, data: [cub(31, 12)] });
  await current.runDesktopRanchAutoSale();
  assert.deepEqual(calls.splice(0), [['sell', '31', '7', '1'], ['bag']]);
  await current.runDesktopRanchAutoSale();
  assert.deepEqual(calls.splice(0), [['bag']]);
  await current.observeRanchNativeReply('MCGetBag', { ok: true, data: [cub(31, 5)] });
  await current.runDesktopRanchAutoSale();
  assert.deepEqual(calls, []);
  await current.observeRanchNativeReply('MCGetBag', { ok: true, data: [cub(31, 10)] });
  current.clearRanchSession();
  await current.runDesktopRanchAutoSale();
  assert.deepEqual(calls, []);
});

test('幼崽背包显示服务端锁，自动售崽由本机锁控制派发并处理服务端拒绝', async () => {
  const { worker, cgi, calls, engine } = fixture([
    cub(31, 8, { lock: 'false' }), cub(32, 9, { lock: '0' }),
    cub(33, 7, { lock: 0 }), cub(34, 6, { isLock: true }),
  ], ({ id }) => id === '31' ? { ecode: -1, errorContent: '幼崽已锁定' } : { ecode: 0, money: 18 });
  const account = upsertAccount('910048', '幼崽锁字段', 0, '', '910048');
  const bag = await worker(account.id).mcBagData();
  assert.deepEqual(bag.cubs.map(row => [row.id, row.saleLocked]), [[31, true], [32, true], [33, false], [34, false]]);
  calls.length = 0;
  const logs = [];
  await engine.runAutoSale({ cgi, uId: '900001', gamedata: catalog, log: (_, message) => logs.push(message), onAuthExpired: assert.fail,
    cubLocked: (_, id) => id === 32,
    ranch: { ...RANCH_DEFAULTS, mcAutoCubSale: true, mcCubSaleIds: '31/32/33/34', mcAutoCubSaleKeep: 5 } });
  assert.deepEqual(calls, [['bag'], ['sell', '31', '3', '1'], ['sell', '33', '2', '1'], ['sell', '34', '1', '1'], ['bag']]);
  assert.match(logs.join(' '), /已确认 2 项/);
});

test('自动售崽按背包表序分别扣保留量，同号行、同号零余额和本机锁都独立判断', async () => {
  const { engine, cgi, calls } = fixture([
    cub(31, 12, { lv: 1 }), cub(32, 11, { lv: 7 }), cub(31, 8, { lv: 9 }), cub(31, 5, { lv: 0 }),
  ]);
  const context = { cgi, uId: '900001', gamedata: catalog, log() {}, onAuthExpired: assert.fail,
    ranch: { ...RANCH_DEFAULTS, mcAutoCubSale: true, mcCubSaleIds: '31/32', mcAutoCubSaleKeep: 5 } };
  await engine.runAutoSale({ ...context, cubLocked: (_, id) => id === 32 });
  assert.deepEqual(calls.splice(0), [['bag'], ['sell', '31', '3', '1'], ['sell', '31', '7', '1'], ['bag']]);
  await engine.runAutoSale({ ...context, cubLocked: () => true });
  assert.deepEqual(calls, [['bag'], ['bag']]);
});

test('命令行导入后，正在运行的牧场工作器读取新名单并保留其他幼崽的锁', async () => {
  const { worker, calls } = fixture([cub(31, 2), cub(32, 3)]);
  const account = upsertAccount('910041', '命令行导入', 0, '', '910041');
  const current = worker(account.id);
  assert.equal((await current.mcBagData()).cubs[0].raiseLocked, false);
  const settings = join(directory, 'setting.dat');
  writeFileSync(settings, deflateSync(JSON.stringify({ AnimalsLock: [{ aId: 31 }], AnimalsSaleLock: [{ aId: 32 }] })));
  const cli = fileURLToPath(new URL('../src/importDesktopCache.ts', import.meta.url));
  const output = execFileSync(process.execPath, ['--import', 'tsx', cli, '--account', account.qq,
    '--settings', settings, '--data-dir', directory], { cwd: fileURLToPath(new URL('../', import.meta.url)), encoding: 'utf8' });
  assert.match(output, /2 份幼崽锁名单/);
  assert.deepEqual((await current.mcBagData()).cubs.map(c => [c.id, c.raiseLocked, c.saleLocked]),
    [[31, true, false], [32, false, true]]);
  assert.equal(await current.raiseMcCub(31), '幼崽已锁定放养');
  await current.updateCubLocks('raise', [32], true);
  assert.deepEqual(loadOptions(account.id, 'cubBagLocks', EMPTY_CUB_LOCKS), {
    AnimalsLock: [{ aId: 31 }, { aId: 32 }], AnimalsSaleLock: [{ aId: 32 }],
  });
  assert.deepEqual(calls, [['bag'], ['bag']]);
});

test('自动喂罐头取库存中最小正减时，同减时保留背包顺序', () => {
  const catalog = { ok: true, data: [0, 10, 10, 30, 2].map((effect, id) => ({ type: 7, id: id + 1, name: String(id), effect })) };
  const bag = { ok: true, data: [5, 1, 4, 3, 2].map(tId => ({ type: 7, tId, amount: tId === 5 ? 0 : 2 })) };
  assert.deepEqual(ranchTrainingCans(bag, catalog).selected, { id: 3, num: 2, effect: 10 });
  assert.equal(ranchTrainingCans({ ...bag, ok: false }, catalog).selected, undefined);
  const fields = { ok: true, data: [
    { type: 7, id: 5, amount: 2 },
    { type: 7, tId: 5, num: 2 },
    { type: 7, tId: 5, count: 2 },
    { type: 7, tId: 5, amount: 2, tDesc: '仅能用于活动' },
    { type: 7, tId: 3, amount: 2, desc: '仅能用于活动' },
  ] };
  assert.deepEqual(ranchTrainingCans(fields, catalog).stock, [{ id: 3, num: 2, effect: 10 }]);
  const wideAmounts = [-1, 0, '4294967295', '4294967296', '4294967298'];
  const inventory = { ok: true, data: wideAmounts.map(amount => ({ type: 7, tId: 3, amount })) };
  assert.deepEqual(ranchTrainingCans(inventory, catalog).stock.map(can => can.num), [-1, 0, 2]);
  const unnamedFirst = { ok: true, data: [
    { type: 7, id: 3, effect: 5 }, { type: 7, id: 3, name: '同编号', effect: 30 },
    { type: 7, id: 4, name: '普通罐头', effect: 10 },
  ] };
  assert.deepEqual(ranchTrainingCans(bag, unnamedFirst).selected, { id: 3, num: 2, effect: 5 });
  for (const [raw, expected] of [[4294967301, 5], [4294967295, -1], [2.5, 2], ['x10', 16], [null, 0]]) {
    const catalog = { ok: true, data: [{ type: 7, id: 3, effect: raw }, { type: 7, id: 4, effect: 20 }] };
    const cans = ranchTrainingCans(bag, catalog);
    assert.equal(cans.stock.find(can => can.id === 3).effect, expected);
    assert.equal(cans.selected.id, expected > 0 ? 3 : 4);
  }
});
