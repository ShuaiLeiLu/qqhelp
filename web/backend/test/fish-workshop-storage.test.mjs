import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { workshopQuantities, WorkshopStockReader } from '../src/workers/modules/workshop.ts';

const fish = (fid, num, lock = false) => ({ fid, num, lock });
const keepThree = { requestTarget: () => 3, stockTarget: () => 3 };
const game = {
  fish: (id) => ({ couponPrice: id >= 50 ? 200 : 0, name: `成鱼 ${id}`, sellPrice: id + 12, level: id }),
};

function fishFixture({ ordinary, purchased, sellReply = () => ({ code: 1 }), buywayReply } = {}) {
  const calls = [];
  const session = {
    now: () => 1_800_000_000_000, gtk: () => 0, authMode: () => 'oauth',
    authExpired: false, loggedIn: true, qq: '900001', nickname: '隔离账号', uId: '900001',
    async fetch(url, init) {
      const path = new URL(url).pathname.split('/').at(-1);
      const form = new URLSearchParams(init.body);
      if (path === 'cgi_fish_user_rep') {
        const buy = form.get('buyway');
        calls.push(['read', buy]);
        return Response.json(buy === '1' ? (buywayReply ?? purchased) : ordinary);
      }
      if (path === 'cgi_fish_rep_lock') {
        calls.push(['lock', form.get('fId'), form.get('flag'), form.has('place')]);
        return Response.json({ code: 1 });
      }
      if (path === 'cgi_fish_sale') {
        calls.push(['sale', form.get('fIds'), form.get('num'), form.get('flag'), form.get('buyway'), form.has('single'), form.has('place')]);
        return Response.json(sellReply(form));
      }
      assert.fail(path);
    },
  };
  const cgi = new CgiClient(session);
  const worker = new AccountWorker(1, session, cgi, game, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  return { calls, cgi, worker };
}

test('成鱼两区回读，按各选中行的布尔锁位反转，点券鱼先余数后整批、金币鱼按选中编号合并', async () => {
  const { worker, calls } = fishFixture({
    ordinary: [fish(4, 90, true), { ...fish(3, 22), price: 999 }, fish(2, 6, 'true'), fish(5, 45)],
    purchased: [fish(50, 40_001), fish(51, 17)],
  });
  const stock = await worker.storageData('fish');
  assert.deepEqual(stock.items.map(({ id, state, buyway }) => [id, state, buyway]), [
    [51, '可出售', 1], [50, '可出售', 1], [5, '可出售', undefined], [4, '已锁定', undefined],
    [3, '可出售', undefined], [2, '已锁定', undefined],
  ]);
  assert.equal(stock.items[4].price, 15);
  assert.match(await worker.toggleStorageSelection('fish', [{ id: 3 }, { id: 4 }, { id: 3 }]), /锁定 1 项，解锁 1 项/);
  assert.match(await worker.sellStorageCategory('fish', [
    { id: 5, num: 45 }, { id: 50, num: 50_000, buyway: 1 }, { id: 2, num: 6 }, { id: 3, num: 22 },
  ]), /已确认卖出 3 项成鱼，跳过 1 项/);
  assert.deepEqual(calls, [
    ['read', null], ['read', '1'], ['read', null], ['read', '1'],
    ['lock', '3', 'lock', false], ['lock', '4', 'unlock', false], ['read', null], ['read', '1'],
    ['sale', '50', '1', 'single', '1', false, false],
    ['sale', '50', '20000', 'single', '1', false, false],
    ['sale', '50', '20000', 'single', '1', false, false],
    ['sale', '5,3', null, null, null, false, false],
    ['read', null], ['read', '1'],
  ]);
});

test('自动售鱼使用同一两区流程，遇未确认点券出售或无法读取购入区时不批量卖金币鱼', async () => {
  for (const readFails of [false, true]) {
    const fixture = fishFixture({ ordinary: [fish(3, 22)], purchased: [fish(50, 20_001)],
      sellReply: () => ({ ecode: -10000 }), ...(readFails ? { buywayReply: { ecode: -2 } } : {}) });
    const result = await new FarmEngine().runAutoSale({ cgi: fixture.cgi, gamedata: game, log() {},
      farm: { ...FARM_DEFAULTS, autoSaleFishes: true }, onAuthExpired: assert.fail });
    assert.equal(result, true);
    assert.deepEqual(fixture.calls, [
      ['read', null], ['read', '1'], ...(readFails ? [] : [['sale', '50', '1', 'single', '1', false, false]]),
    ]);
  }
});

test('自动售鱼按锁位分派零库存记录，普通鱼保留同号，恢复工作后结束', async () => {
  const fixture = fishFixture({ ordinary: [fish(3, 0), fish(4, 0, true), fish(51, 0, true)],
    purchased: [fish(3, 2), fish(50, 0)], sellReply: form => ({ code: form.get('num') === '0' ? -1 : 1 }) });
  const logs = [];
  await new FarmEngine().runAutoSale({ cgi: fixture.cgi, gamedata: game, log: (_, message) => logs.push(message),
    farm: { ...FARM_DEFAULTS, autoSaleFishes: true }, onAuthExpired: assert.fail,
    onAutoSaleCompleted: () => fixture.calls.push(['恢复']) });
  assert.deepEqual(fixture.calls, [
    ['read', null], ['read', '1'], ['sale', '50', '0', 'single', '1', false, false],
    ['sale', '3,3', null, null, null, false, false], ['恢复'],
  ]);
  assert.deepEqual(logs, ['自动出售成鱼：已确认 2 项']);
});

test('成鱼合并两区按等级交换排序，选中零库存普通鱼也按表序加入批量编号', async () => {
  const { worker, calls } = fishFixture({
    ordinary: [{ ...fish(3, 7), name: '回包别名' }, fish(4, 0)], purchased: [fish(3, 8), fish(5, 2)],
  });
  const stock = await worker.storageData('fish');
  assert.deepEqual(stock.items.map(({ name, num }) => [name, num]), [['成鱼 5', 2], ['成鱼 4', 0], ['成鱼 3', 8], ['成鱼 3', 7]]);
  const sold = await worker.sellStorageCategory('fish', [
    { id: 3, num: 8, buyway: 1 }, { id: 5, num: 2, buyway: 1 }, { id: 4, num: 0 }, { id: 3, num: 7 },
  ]);
  assert.match(sold, /已确认卖出 4 项成鱼/);
  assert.deepEqual(calls.slice(-3), [['sale', '3,5,4,3', null, null, null, false, false], ['read', null], ['read', '1']]);
});

test('成鱼空选确认只回读两区，选中空点券行提交零，正库存请求零数量跳过', async () => {
  const { worker, calls } = fishFixture({ ordinary: [fish(4, 8)], purchased: [fish(50, 0)] });
  const empty = await worker.sellWarehouseStorage('fish', []);
  assert.equal(empty.items.length, 2);
  assert.deepEqual(calls, [['read', null], ['read', '1']]);
  calls.length = 0;
  await worker.sellWarehouseStorage('fish', [{ id: 4, num: 0 }, { id: 50, buyway: 1, num: 0 }]);
  assert.deepEqual(calls, [
    ['read', null], ['read', '1'], ['sale', '50', '0', 'single', '1', false, false], ['read', null], ['read', '1'],
  ]);
});

test('未确认的成品列表不能覆盖缓存或触发出售，下一次成功回读使用实际库存', async () => {
  const reader = new WorkshopStockReader();
  const writes = [];
  let data = { ecode: 0, product: [{ id: 1, num: 2 }] };
  const cgi = {
    getWorkProductList: async () => ({ ok: true, data }),
    callNC: async (_action, fields) => {
      writes.push(fields);
      return { ok: true, data: { code: 1, num: fields.num } };
    },
  };
  await reader.read(cgi, false, keepThree);
  for (const fields of [{}, { ecode: '00' }, { ecode: '-0' }, { ecode: 0, errorType: 'timeOut' }]) {
    data = { ...fields, product: [{ id: 1, num: 80 }] };
    const result = await reader.read(cgi, true, keepThree);
    assert.equal(result.rows, undefined);
    assert.ok(result.errors.length);
    assert.equal(reader.cachedRows[0].quantity, 2);
    assert.deepEqual(writes, []);
  }
  data = { ecode: '0', product: [{ id: 1, num: 5 }] };
  assert.deepEqual((await reader.read(cgi, true, keepThree)).sold, [{ id: 1, quantity: 2 }]);
  assert.deepEqual(writes, [{ id: 1, num: 2 }]);
});

test('手动出售成品使用最新数量，按选择顺序提交，由服务端拒绝保护项且仅扣确认数量', async () => {
  const calls = [];
  const cgi = {
    async getWorkProductList() {
      return { ok: true, data: { ecode: 0, product: [{ id: 1, num: 8 }, { id: 2, num: 4, lock: true }, { id: 3, num: 9 }] } };
    },
    async callNC(action, fields) {
      calls.push([action, fields]);
      if (fields.id === 2) return { ok: true, data: { code: -1 }, message: '库存已锁定' };
      return { ok: true, data: fields.id === 1 ? { code: 1, name: '果酱', num: '06', sale: '0012' }
        : { code: 1, name: '糖果', num: fields.num, sale: 18 } };
    },
  };
  const result = await new WorkshopStockReader().sellSelected(cgi, [{ id: 3, num: 9 }, { id: 2, num: 4 }, { id: 1, num: 12 }]);
  assert.deepEqual(calls, [['NCWorkSale', { id: 3, num: 9 }], ['NCWorkSale', { id: 2, num: 4 }], ['NCWorkSale', { id: 1, num: 8 }]]);
  assert.deepEqual(result.sold, [{ id: 3, quantity: 9 }, { id: 1, quantity: 6 }]);
  assert.deepEqual(result.receipts, ['卖出仓库中的加工坊成品 [糖果]×9 点券+18', '卖出仓库中的加工坊成品 [果酱]×06 点券+0012']);
  assert.deepEqual(result.rows.map(({ quantity }) => quantity), [2, 4, 0]);
  assert.equal(result.skipped, undefined);
  assert.match(result.errors.join('，'), /成品 #2 出售被拒绝：库存已锁定/);
});

test('手动售出成品遇未知回包会暂停，随后排队的自动出售等库存变化再处理同一成品', async () => {
  const calls = [];
  let quantity = 8;
  const cgi = {
    async getWorkProductList() {
      calls.push('read');
      return { ok: true, data: { ecode: 0, product: [{ id: 1, num: quantity }, { id: 2, num: 2 }] } };
    },
    async callNC(action, fields) {
      calls.push([action, fields]);
      return fields.num === 8 ? { ok: false, data: null } : { ok: true, data: { code: 1, num: fields.num } };
    },
  };
  const stock = new WorkshopStockReader();
  const manual = stock.sellSelected(cgi, [{ id: 1, num: 8 }, { id: 2, num: 2 }]);
  const automatic = stock.read(cgi, false, keepThree);
  const sale = await manual;
  assert.equal(sale.uncertain, true);
  assert.equal(sale.refresh.uncertain, true);
  assert.equal((await automatic).uncertain, true);
  assert.deepEqual(calls, ['read', ['NCWorkSale', { id: 1, num: 8 }], 'read', 'read']);
  quantity = 5;
  assert.deepEqual((await stock.read(cgi, false, keepThree)).sold, [{ id: 1, quantity: 2 }]);
  assert.deepEqual(calls.slice(4), ['read', ['NCWorkSale', { id: 1, num: 2 }]]);
});

test('成品仓库逐行显示同号库存，按勾选顺序出售，秘方和运输查询取首行', async () => {
  const reader = new WorkshopStockReader();
  const writes = [];
  const cgi = {
    getWorkProductList: async () => ({ ok: true, data: { ecode: 0, product: [{ id: 4, num: 3 }, { id: 4, num: 11 }] } }),
    callNC: async (_action, fields) => {
      writes.push(fields);
      return { ok: true, data: { code: 1, num: fields.num } };
    },
  };
  const stock = await reader.read(cgi, false);
  assert.deepEqual(stock.rows.map(row => [row.quantity, row.occurrence ?? 0]), [[3, 0], [11, 1]]);
  assert.equal(workshopQuantities(stock.rows).get(4), 3);
  const second = { id: 4, occurrence: 1, num: 12 };
  await reader.sellSelected(cgi, [second, second, { id: 4, num: 3 }]);
  assert.deepEqual(writes, [{ id: 4, num: 11 }, { id: 4, num: 3 }]);
});

test('成品自动出售按回包行序逐行保留，重复编号第二行未确认时等待该行变化', async () => {
  const reader = new WorkshopStockReader();
  let product = [{ id: 1, num: 6 }, { id: 2, num: 8 }, { id: 1, num: 11 }];
  const writes = [];
  const cgi = {
    getWorkProductList: async () => ({ ok: true, data: { ecode: 0, product } }),
    callNC: async (_action, { id, num }) => {
      writes.push([id, num]);
      return num === 8 ? { ok: false, data: null } : { ok: true, data: { code: 1, num } };
    },
  };
  assert.equal((await reader.read(cgi, false, keepThree)).uncertain, true);
  assert.deepEqual(writes, [[1, 3], [2, 5], [1, 8]]);
  product = [{ id: 1, num: 3 }, { id: 2, num: 3 }, { id: 1, num: 11 }];
  assert.equal((await reader.read(cgi, true, keepThree)).uncertain, true);
  assert.equal(writes.length, 3);
  product[2].num = 5;
  assert.deepEqual((await reader.read(cgi, true, keepThree)).sold, [{ id: 1, quantity: 2 }]);
});

test('超时不预扣库存，授权切换清掉旧库存和未决出售', async () => {
  const reader = new WorkshopStockReader();
  const received = Promise.withResolvers();
  const waiting = Promise.withResolvers();
  const writes = [];
  const stock = { ok: true, data: { ecode: 0, product: [{ id: 1, num: 6 }] } };
  const cgi = {
    getWorkProductList: async () => stock,
    async callNC(_action, { id, num }) {
      writes.push([id, num]);
      return writes.length === 1 ? { ok: false, data: { code: -1, ecode: -10000 } } : { ok: true, data: { code: 1, num } };
    },
  };
  const timeout = await reader.read(cgi, false, keepThree);
  assert.equal(timeout.uncertain, true);
  assert.equal(reader.cachedRows[0].quantity, 6);
  cgi.getWorkProductList = async () => { received.resolve(); return waiting.promise; };
  const oldRead = reader.read(cgi, false, keepThree);
  await received.promise;
  reader.reset();
  assert.equal(reader.cachedRows, undefined);
  waiting.resolve(stock);
  assert.equal((await oldRead).rows, undefined);
  assert.equal(reader.cachedRows, undefined);

  cgi.getWorkProductList = async () => stock;
  assert.deepEqual((await reader.read(cgi, false, keepThree)).sold, [{ id: 1, quantity: 3 }]);
  assert.deepEqual(writes, [[1, 3], [1, 3]]);
  assert.equal(reader.cachedRows[0].quantity, 3);
});

test('手动出售、同批回读和超额出售整体先于排队的普通仓库读取', async () => {
  const calls = [];
  const counts = new Map([[1, 4], [2, 7]]);
  const started = Promise.withResolvers();
  const acknowledged = Promise.withResolvers();
  const cgi = {
    async getWorkProductList(bypass) {
      calls.push(['read', bypass]);
      return { ok: true, data: { ecode: 0, product: [...counts].map(([id, num]) => ({ id, num })) } };
    },
    async callNC(_action, { id, num }) {
      calls.push(['sell', id, num]);
      if (id === 1) {
        started.resolve();
        await acknowledged.promise;
      }
      counts.set(id, counts.get(id) - num);
      return { ok: true, data: { code: 1, num } };
    },
  };
  const reader = new WorkshopStockReader();
  const sale = reader.sellSelected(cgi, [{ id: 1, num: 4 }], { autoSale: keepThree });
  await started.promise;
  const concurrentRead = reader.read(cgi, false);
  acknowledged.resolve();
  assert.deepEqual((await sale).refresh.sold, [{ id: 2, quantity: 4 }]);
  assert.deepEqual((await concurrentRead).rows.map(({ quantity }) => quantity), [0, 3]);
  assert.deepEqual(calls, [['read', false], ['sell', 1, 4], ['read', true], ['sell', 2, 4], ['read', false]]);
});

test('成品空选确认只读一次，按设置处理回读中的超额库存', async () => {
  for (const autoSale of [undefined, keepThree]) {
    const calls = [];
    const cgi = {
      async getWorkProductList(bypass) {
        calls.push(['read', bypass]);
        return { ok: true, data: { ecode: 0, product: [{ id: 2, num: 7 }] } };
      },
      async callNC(action, fields) {
        calls.push([action, fields]);
        return { ok: true, data: { code: 1, num: fields.num } };
      },
    };
    const result = await new WorkshopStockReader().sellSelected(cgi, [], { autoSale });
    assert.deepEqual(result.sold, []);
    assert.equal(result.refresh.rows[0].quantity, autoSale ? 3 : 7);
    assert.deepEqual(calls, autoSale ? [['read', true], ['NCWorkSale', { id: 2, num: 4 }]] : [['read', true]]);
  }
});

test('成品手动出售授权变更后没有回读或剩余销售', async () => {
  for (const expired of [false, true]) {
    const calls = [];
    let active = true;
    const cgi = {
      async getWorkProductList() {
        calls.push('read');
        return { ok: true, data: { ecode: 0, product: [{ id: 1, num: 2 }, { id: 2, num: 4 }] } };
      },
      async callNC(_action, { id, num }) {
        calls.push(['sell', id]);
        if (expired) return { ok: false, data: null, authExpired: true, message: '授权已过期' };
        active = false;
        return { ok: true, data: { code: 1, num } };
      },
    };
    const result = await new WorkshopStockReader().sellSelected(cgi, [{ id: 1, num: 2 }, { id: 2, num: 4 }], {
      active: () => active, autoSale: { requestTarget: () => 1, stockTarget: () => 1 },
    });
    assert.equal(result.refresh, undefined);
    assert.deepEqual(calls, ['read', ['sell', 1]]);
  }
});
