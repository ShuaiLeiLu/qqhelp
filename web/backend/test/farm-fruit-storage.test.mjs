import assert from 'node:assert/strict';
import { mkdtempSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { loadOptions, openDb, saveOptions, upsertAccount } from '../src/db.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';

const fruit = (cId, amount, isLock = 0) => ({ type: 1, cId, amount, isLock });
const orchard = new Map([
  [6, { name: '茄子', sellPrice: 40, level: 5 }],
  [8, { name: '豌豆', sellPrice: 60, level: 7, pastureFood: true }],
  [9, { name: '锁定的果实', seedLocked: true }],
  [10, { name: '点券果实', seedCouponPrice: 5 }],
  [11, { name: '时光果实', organicSeed: true, level: 0, totalGrowSeconds: 28_799 }],
  [12, { name: '边界果实', organicSeed: true, level: 0, totalGrowSeconds: 28_800 }],
  [13, { name: '当期节气', seedCouponPrice: 4 }],
]);

function setup(regular, purchased, respond = () => undefined, accountId = 1) {
  const reads = [];
  const writes = [];
  const session = {
    now: () => 1_800_000_000_000, gtk: () => 0, authMode: () => 'oauth',
    authExpired: false, loggedIn: true, qq: '900001', nickname: '隔离账号', uId: '900001',
    async fetch(url, init) {
      const parsed = new URL(url);
      const name = parsed.pathname.split('/').at(-1);
      const form = new URLSearchParams(init.body);
      if (name === 'cgi_farm_getusercrop') {
        const partition = form.get('buyway');
        reads.push(partition);
        return Response.json({ crop: partition === '1' ? purchased : regular });
      }
      if (name === 'cgi_farm_seedhb') {
        reads.push('season');
        return Response.json({ ecode: 0, seedList: [{ id: 13 }] });
      }
      if (name === 'cgi_farm_set_lock') {
        writes.push(['lock', form.get('crop'), form.has('locktype'), form.has('place')]);
      } else if (name === 'cgi_farm_saleall') {
        writes.push(['bulk', form.get('cIds'), form.get('onelineTime'), form.has('place')]);
      } else if (name === 'cgi_farm_sale') {
        writes.push(['single', form.get('cId'), form.get('number'), form.get('onlineTime'), form.get('buyway')]);
      } else if (name === 'cgi_farm_time_space' && parsed.searchParams.get('act') === 'sell') {
        writes.push(['time', form.get('cropid'), form.get('num'), form.get('type')]);
      } else assert.fail(parsed.pathname);
      return Response.json(respond(name, form) ?? (name === 'cgi_farm_time_space' ? { ecode: 0 } : { code: 1 }));
    },
  };
  const cgi = new CgiClient(session);
  const gamedata = {
    crop: (id) => orchard.get(id),
    cropShopTags: (id) => ({ order: id === 8, work: id === 6 }),
  };
  const worker = new AccountWorker(accountId, session, cgi, gamedata, { push() {} },
    FARM_DEFAULTS, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false });
  return { worker, cgi, reads, writes };
}

test('果实仓库合并两区后按目录等级排列，按原版三种锁值反转选中行', async () => {
  const { worker, cgi, reads, writes } = setup([
    { cId: 8, amount: 15, isLock: 1, price: 99, cName: '回包别名' }, fruit(6, 4, 2), fruit(9, 9, 2),
  ], [fruit(8, 0, 0), fruit(9, 5, 0)]);
  const data = await worker.storageData('crop');
  assert.deepEqual(data.items.map((row) => [row.id, row.buyway, row.name, row.state]), [
    [8, undefined, '豌豆', '已锁定'], [8, 1, '豌豆', '可出售'], [6, undefined, '茄子', '可出售'],
    [9, undefined, '锁定的果实', '可出售'], [9, 1, '锁定的果实', '已锁定'],
  ]);
  assert.deepEqual(data.items.map(({ order, work, pasture }) => [order, work, pasture]), [
    [true, false, true], [true, false, true], [false, true, false], [false, false, false], [false, false, false],
  ]);
  assert.equal(data.items[0].price, 60);
  assert.equal(data.items[1].num, 0);
  assert.ok(cgi.cachedCropWarehouse());
  assert.match(await worker.toggleStorageSelection('crop', [{ id: 8 }, { id: 6 }, { id: 6 }, { id: 8, buyway: 1 }]),
    /锁定 2 项，解锁 1 项（确认 3\/3 项）/);
  assert.deepEqual(reads, [null, '1', null, '1']);
  assert.deepEqual(writes, [['lock', '8:2', false, false], ['lock', '6:1', false, false], ['lock', '8:1', false, false]]);
  assert.equal(cgi.cachedCropWarehouse(), undefined);
});

test('仓库浏览复用确认库存，显式刷新及已有读取分别补入各分区，退出后清空', async () => {
  const { worker, reads } = setup([fruit(6, 4)], [fruit(8, 0)]);
  assert.deepEqual((await worker.storageSnapshot('crop')).items, []);
  assert.deepEqual(reads, []);
  const refresh = await worker.refreshStorage('crop');
  assert.deepEqual(refresh.items.map(({ id, num }) => [id, num]), [[8, 0], [6, 4]]);
  assert.deepEqual((await worker.storageSnapshot('crop')).items, refresh.items);
  worker.observeFarmNativeReply('GetStorage', { ok: true, data: { crop: [fruit(8, 19)] } }, { buyway: 1 });
  assert.deepEqual((await worker.storageSnapshot('crop')).items.map(({ id, num }) => [id, num]), [[8, 19], [6, 4]]);
  assert.deepEqual(reads, [null, '1']);
  worker.clearRanchSession();
  assert.deepEqual((await worker.storageSnapshot('crop')).items, []);
});

test('批量锁仅返回并保存已确认的分区行，拒绝保留原记号，未知回包终止剩余写入', async () => {
  let lockCount = 0;
  const { worker, reads, writes } = setup([fruit(6, 4), fruit(8, 5)], [fruit(6, 7), fruit(9, 10, 2)], (name) => {
    if (name !== 'cgi_farm_set_lock') return;
    return [{ code: 1 }, { code: -1 }, { ecode: -10000 }][lockCount++];
  });
  const result = await worker.toggleStorageSelectionChanges('crop', [
    { id: 6, buyway: 1 }, { id: 8 }, { id: 9, buyway: 1 }, { id: 6 },
  ]);
  assert.deepEqual(result.changes, [{ id: 6, buyway: 1, locked: true }]);
  assert.match(result.message, /确认 1\/4 项.*同步中止/);
  assert.deepEqual(reads, [null, '1']);
  assert.equal(writes.length, 3);
  assert.deepEqual((await worker.storageSnapshot('crop')).items.filter(({ state }) => state === '已锁定')
    .map(({ id, buyway }) => [id, buyway]), [[6, 1]]);
});

test('自动售果使用指定名单和两区原表单，跳过牧草、时光、节气及锁定果实', async () => {
  const { cgi, worker, reads, writes } = setup([
    fruit(6, 25), fruit(8, 50), fruit(9, 50, 0), fruit(11, 51), fruit(13, 100), fruit(40, 500),
  ], [fruit(10, 30)]);
  let completed = 0;
  const ctx = { cgi, gamedata: worker.gamedata, log() {}, onAuthExpired: assert.fail, onAutoSaleCompleted() { completed++; } };
  const farm = { ...FARM_DEFAULTS, autoSaleCrops: true, autoSaleCropsKeep: 0, saleExceptShop: false };
  await new FarmEngine().runAutoSale({ ...ctx, farm });
  assert.deepEqual(writes, []);
  assert.equal(completed, 1);
  await new FarmEngine().runAutoSale({ ...ctx, farm: { ...farm, autoSaleFruitIds: '006/+6/6.0/0xA/1e1' } });
  assert.deepEqual(reads, []);
  assert.deepEqual(writes, []);
  await new FarmEngine().runAutoSale({ ...ctx, farm: { ...farm, autoSaleFruitIds: '6/9/10/11/13/40' } });
  assert.deepEqual(reads, [null, '1', 'season', null, '1']);
  assert.deepEqual(writes, [['single', '10', '30', '0', '1'], ['bulk', '6', '0', false]]);
  assert.equal(completed, 3);
});

test('自动售果逐区留存，按点券标记填写 buyway，零留存批量保留同号行', async () => {
  for (const keep of [0, 5]) {
    const { worker, cgi, writes } = setup([fruit(6, 8), fruit(6, 7), fruit(10, 5)], [fruit(6, 12)]);
    worker.gamedata.timeCropIds = [6];
    await new FarmEngine().runAutoSale({
      cgi, gamedata: worker.gamedata, log() {}, onAuthExpired: assert.fail,
      farm: { ...FARM_DEFAULTS, autoSaleCrops: true, autoSaleCropsKeep: keep,
        autoSaleFruitIds: '6/10', saleExceptShop: false },
    });
    assert.deepEqual(writes, keep === 0
      ? [['single', '10', '5', '0', '1'], ['bulk', '6,6,6', '0', false]]
      : [['single', '6', '3', '0', null], ['single', '6', '2', '0', null], ['single', '6', '7', '0', null]]);
  }
});

test('只有点券果实时，零保留跳过末尾回读，正保留在恢复后依次回读两个分区', async () => {
  for (const keep of [0, 5]) {
    const { worker, cgi, reads, writes } = setup([], [fruit(10, 12)]);
    await new FarmEngine().runAutoSale({
      cgi, gamedata: worker.gamedata, log() {}, onAuthExpired: assert.fail,
      onAutoSaleCompleted: () => reads.push('恢复'),
      farm: { ...FARM_DEFAULTS, autoSaleCrops: true, autoSaleCropsKeep: keep, autoSaleFruitIds: '10' },
    });
    assert.deepEqual(writes, [['single', '10', String(12 - keep), '0', '1']]);
    assert.deepEqual(reads, keep === 0 ? [null, '1', 'season', '恢复'] : [null, '1', 'season', '恢复', null, '1']);
  }
});

test('自动售果结果未明时继续其他编号，跳过同号库存并重读两区', async () => {
  for (const keep of [0, 5]) {
    const timedOut = keep ? '8' : '10';
    const { worker, cgi, reads, writes } = setup([fruit(8, 12), fruit(6, 17), fruit(10, 8)], [fruit(8, 10), fruit(10, 12)],
      (action, form) => action === 'cgi_farm_sale' && form.get('cId') === timedOut ? { ecode: -10000, code: 1 } : undefined);
    const logs = [];
    await new FarmEngine().runAutoSale({
      cgi, gamedata: worker.gamedata, log: (_, message) => logs.push(message), onAuthExpired: assert.fail,
      onAutoSaleCompleted: assert.fail,
      farm: { ...FARM_DEFAULTS, autoSaleCrops: true, autoSaleCropsKeep: keep, autoSaleFruitIds: '6/8/10',
        saleExceptMill: false, saleExceptShop: false },
    });
    assert.deepEqual(writes, keep === 0
      ? [['single', '10', '8', '0', '1'], ['bulk', '8,8,6', '0', false]]
      : [['single', '8', '7', '0', null], ['single', '6', '12', '0', null],
        ['single', '10', '3', '0', '1'], ['single', '10', '7', '0', '1']]);
    assert.deepEqual(reads, [null, '1', 'season', null, '1']);
    assert.deepEqual(logs, [`自动出售果实：已确认 3 项，保留 ${keep}`]);
  }
});

test('三类自动出售各自投递，果实仓库未返回时种子和成鱼仍可完成', { timeout: 5000 }, async () => {
  const fruitRead = Promise.withResolvers();
  const otherJobsDone = Promise.withResolvers();
  const calls = [];
  let completed = 0;
  const cgi = {
    async getUserCrop(_, partition) {
      calls.push(['果实', partition]);
      return partition === 1 ? { ok: true, data: { crop: [] } } : fruitRead.promise;
    },
    async getUserSeed() { calls.push('种子'); return { ok: true, data: [fruit(6, 12)] }; },
    async sellFarmSeedIds(ids) { calls.push(['出售种子', ids]); return { ok: true, data: { code: 1 } }; },
    async getBagSeedPrices() { calls.push('种子售价'); return { ok: true, data: [] }; },
    async fishUserRep(_, partition) { calls.push(['成鱼', partition]); return { ok: true, data: partition ? [] : [{ fid: 3, num: 5 }] }; },
    async sellFarmFishIds(ids) { calls.push(['出售成鱼', ids]); return { ok: true, data: { code: 1 } }; },
  };
  const round = new FarmEngine().runAutoSale({
    cgi, gamedata: { crop: () => undefined, fish: () => undefined }, log() {}, onAuthExpired: assert.fail,
    onAutoSaleCompleted: () => { if (++completed === 2) otherJobsDone.resolve(); },
    farm: { ...FARM_DEFAULTS, autoSaleCrops: true, autoSaleSeeds: true, autoSaleFishes: true, autoSaleFruitIds: '6',
      autoSaleSeedIds: '6', autoSaleSeedsKeep: 0, saleExceptMillSeeds: false },
  });
  try {
    await otherJobsDone.promise;
    assert.deepEqual(calls.filter(entry => Array.isArray(entry) && entry[0] === '果实'), [['果实', undefined]]);
    assert.ok(calls.some(entry => entry[0] === '出售种子'));
    assert.ok(calls.some(entry => entry[0] === '出售成鱼'));
  } finally {
    fruitRead.resolve({ ok: true, data: { crop: [] } });
    assert.equal(await round, true);
  }
  assert.equal(completed, 3);
});

test('并发自动出售看到授权失效后，已在途的其他库存回包不引发写入', async () => {
  const seedRead = Promise.withResolvers();
  const fishRead = Promise.withResolvers();
  const invalid = Promise.withResolvers();
  const calls = [];
  const cgi = {
    async getUserCrop() { calls.push('果实'); return { ok: false, authExpired: true, message: '授权失效' }; },
    async getUserSeed() { calls.push('种子'); return seedRead.promise; },
    async fishUserRep(_, partition) { calls.push(['成鱼', partition]); return fishRead.promise; },
    async sellFarmSeedIds() { assert.fail('授权失效后提交了售种'); },
    async sellFarmFishIds() { assert.fail('授权失效后提交了售鱼'); },
  };
  const round = new FarmEngine().runAutoSale({
    cgi, gamedata: { crop: () => undefined, fish: () => undefined }, log() {},
    onAuthExpired: message => { calls.push(message); invalid.resolve(); }, onAutoSaleCompleted: assert.fail,
    farm: { ...FARM_DEFAULTS, autoSaleCrops: true, autoSaleSeeds: true, autoSaleFishes: true, autoSaleFruitIds: '6',
      autoSaleSeedIds: '6', autoSaleSeedsKeep: 0, saleExceptMillSeeds: false },
  });
  await invalid.promise;
  seedRead.resolve({ ok: true, data: [fruit(6, 12)] });
  fishRead.resolve({ ok: true, data: [{ fid: 3, num: 5 }] });
  assert.equal(await round, false);
  assert.deepEqual(calls, ['果实', '种子', ['成鱼', undefined], '授权失效']);
});

test('选中果实按原版三条路径出售，保留同编号的两个分区并跳过当前节气和锁定条目', async () => {
  const { worker, cgi, reads, writes } = setup([
    fruit(6, 4), fruit(8, 8, 1), fruit(11, 1_004), fruit(12, 33), fruit(13, 4),
  ], [fruit(10, 7), fruit(6, 9)]);
  const result = await worker.sellWarehouseStorage('crop', [
    { id: 6, num: 4 }, { id: 8, num: 8 }, { id: 10, num: 9, buyway: 1 }, { id: 11, num: 1_004 },
    { id: 12, num: 33 }, { id: 13, num: 4 }, { id: 6, num: 9, buyway: 1 },
  ]);
  assert.match(result.message, /已确认卖出 5 项果实，跳过 1 项已锁定.*跳过 1 项当期节气/);
  assert.deepEqual(reads, [null, '1', 'season', null, '1']);
  assert.deepEqual(writes, [
    ['single', '10', '7', '0', '1'], ['time', '11', '999', '1'], ['time', '11', '5', '1'],
    ['single', '6', '9', '0', '1'], ['bulk', '6,12', '0', false],
  ]);
  assert.ok(cgi.cachedCropWarehouse());
  assert.deepEqual(result.items, (await worker.storageSnapshot('crop')).items);
});

test('果实空选确认只回读两区，未知出售结果不重放也不提交后续普通果实', async () => {
  const { worker, reads, writes } = setup([fruit(6, 4), fruit(8, 9)], [fruit(10, 7)], (action) =>
    action === 'cgi_farm_sale' ? { ecode: -10000 } : undefined);
  const refreshed = await worker.sellWarehouseStorage('crop', []);
  assert.deepEqual(refreshed.items.map(({ id, num }) => [id, num]), [[8, 9], [6, 4], [10, 7]]);
  assert.deepEqual(reads, [null, '1']);
  assert.deepEqual(writes, []);
  reads.length = 0;
  assert.match(await worker.sellStorageCategory('crop', [{ id: 6, num: 4 }, { id: 10, num: 7, buyway: 1 }]), /出售中止/);
  assert.deepEqual(writes, [['single', '10', '7', '0', '1']]);
  assert.deepEqual(reads, [null, '1', 'season', null, '1']);
});

test('手动出售在同一仓库队列内完成回读，后排刷新不能抢先读取', async () => {
  const stock = [fruit(6, 4)];
  const { worker, cgi, reads, writes } = setup(stock, []);
  const getStock = cgi.getUserCrop.bind(cgi);
  const started = Promise.withResolvers();
  const released = Promise.withResolvers();
  const bypass = [];
  cgi.getUserCrop = async (allowCooldownBypass, buyway) => {
    bypass.push(allowCooldownBypass);
    if (bypass.length === 3) {
      started.resolve();
      await released.promise;
    }
    return getStock(allowCooldownBypass, buyway);
  };
  const sale = worker.sellWarehouseStorage('crop', [{ id: 6, num: 4 }]);
  await started.promise;
  const refresh = worker.refreshStorage('crop');
  await Promise.resolve();
  assert.deepEqual(reads, [null, '1']);
  assert.deepEqual(writes, [['bulk', '6', '0', false]]);
  stock[0].amount = 1;
  released.resolve();
  const sold = await sale;
  assert.equal(sold.items[0].num, 1);
  assert.equal((await refresh).items[0].num, 1);
  assert.deepEqual(reads, [null, '1', null, '1', null, '1']);
  assert.deepEqual(bypass, [true, true, false, false, true, true]);
});

test('单种自动或手动出售收到被锁定时仅持久化移除该果实，批量回包不改名单', async () => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-fruit-sale-lock-')));
  try {
    const account = upsertAccount('900001', '隔离售果');
    const other = upsertAccount('900002', '另一账号');
    const farm = {
      ...FARM_DEFAULTS, autoSaleCrops: true, autoSaleCropsKeep: 5, saleExceptShop: false,
      autoSaleFruitIds: '6/10/12', autoSaleSeedIds: '27',
    };
    saveOptions(account.id, 'farm', farm);
    saveOptions(other.id, 'farm', farm);
    let locked = '6';
    const respond = (action, form) => {
      if ((action === 'cgi_farm_sale' && form.get('cId') === locked) || action === 'cgi_farm_saleall') {
        return { direction: '该果实被锁定' };
      }
    };
    const profile = setup([fruit(6, 25), fruit(12, 14)], [fruit(10, 30)], respond, account.id);
    profile.worker.farm = loadOptions(account.id, 'farm', FARM_DEFAULTS);
    await profile.worker.runDesktopFarmAutoSale();
    assert.equal(profile.worker.farm.autoSaleFruitIds, '10/12');
    assert.deepEqual(profile.writes.map((entry) => entry[1]), ['6', '12', '10']);
    const persisted = loadOptions(account.id, 'farm', FARM_DEFAULTS);
    assert.equal(persisted.autoSaleFruitIds, '10/12');
    assert.equal(persisted.autoSaleSeedIds, '27');
    assert.equal(loadOptions(other.id, 'farm', FARM_DEFAULTS).autoSaleFruitIds, '6/10/12');

    const reopened = setup([fruit(6, 25), fruit(12, 14)], [fruit(10, 30)], respond, account.id);
    reopened.worker.farm = persisted;
    await reopened.worker.runDesktopFarmAutoSale();
    assert.deepEqual(reopened.writes.map((entry) => entry[1]), ['12', '10']);
    locked = '10';
    assert.match(await reopened.worker.sellStorageCategory('crop', [{ id: 10, buyway: 1, num: 30 }]), /跳过 1 项已锁定/);
    assert.equal(loadOptions(account.id, 'farm', FARM_DEFAULTS).autoSaleFruitIds, '12');

    assert.match(await reopened.worker.sellStorageCategory('crop', [{ id: 12, num: 14 }]), /出售中止/);
    assert.equal(loadOptions(account.id, 'farm', FARM_DEFAULTS).autoSaleFruitIds, '12');
  } finally {
    db.close();
  }
});
