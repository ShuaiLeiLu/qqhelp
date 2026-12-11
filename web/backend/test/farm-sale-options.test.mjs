import assert from 'node:assert/strict';
import test from 'node:test';
import { AccountWorker } from '../src/workers/scheduler.ts';

const crops = [1, 2, 3, 4, 5, 6].map(id => ({ id, name: String(id), harvestNum: 1, output: 10 }));

test('果实名单只对首条正库存应用节气、时光、牧场和加工订单筛选', async () => {
  const catalog = [1, 2, 3, 4, 5, 6, 7, 8, 9, 40].map(id => ({
    id, level: 0, organicSeed: [6, 7, 8].includes(id), totalGrowSeconds: id === 8 ? 28800 : 28799,
  }));
  const items = [
    { id: 1, num: 0 }, { id: 1, num: 3, state: '已锁定' }, { id: 1, num: 8, buyway: 1 },
    { id: 2, num: 2, pasture: true }, { id: 3, num: 1, order: true }, { id: 4, num: 1, work: true },
    { id: 5, num: 1 }, { id: 6, num: 1 }, { id: 8, num: 2 }, { id: 40, num: 4 },
  ];
  const worker = {
    session: { loggedIn: true }, gamedata: { crops: catalog }, farm: { saleExceptMill: true, saleExceptShop: true },
    cgi: { callNC: async () => ({ ok: true, data: { seedList: [{ id: 5 }, { id: 9 }] } }) },
    storageData: async () => ({ items }),
  };
  async function rows(onlyOwned) {
    const result = await AccountWorker.prototype.farmSaleOptions.call(worker, 'fruit', onlyOwned);
    return result.rows.map(({ id, extra }) => [id, extra]);
  }
  assert.deepEqual(await rows(false), [[1, '库存 3'], [7, '库存 0'], [8, '库存 2'], [9, '库存 0'], [40, '库存 4']]);
  assert.deepEqual(await rows(true), [[1, '库存 3'], [8, '库存 2'], [40, '库存 4']]);
  const fruitRows = (await AccountWorker.prototype.farmSaleOptions.call(worker, 'fruit', false)).rows;
  assert.deepEqual(fruitRows.filter(row => !row.bulkSaleBlocked).map(row => row.id), [8]);
  worker.farm.saleExceptMill = false;
  assert.deepEqual((await rows(true)).map(([id]) => id), [1, 2, 8, 40]);
  worker.farm.saleExceptShop = false;
  assert.deepEqual((await rows(true)).map(([id]) => id), [1, 2, 3, 4, 8, 40]);
});
for (const [exclude, onlyOwned, expected] of [
  [false, false, [1, 2, 3, 4, 5, 6]],
  [false, true, [1, 2, 3, 4]],
  [true, false, [1, 5]],
  [true, true, [1]],
]) {
  test(`出售种子名单 排除加工订单=${exclude} 仅背包=${onlyOwned}`, async () => {
    const worker = {
      session: { loggedIn: true, uId: '1' },
      rememberSeedSalePrices: AccountWorker.prototype.rememberSeedSalePrices,
      farm: { saleExceptMillSeeds: exclude },
      gamedata: { crops, cropShopTags: id => ({ order: [2, 4].includes(id), work: [3, 4, 6].includes(id) }) },
      cgi: {
        callNC: async () => ({ ok: true, data: { repertory: crops.map(({ id }) => ({ cId: id, harvestNumber: 160 })) } }),
        getBagSeedPrices: async () => ({ ok: true, data: [{type:1, cId:1, isLock:1}] }),
        getUserSeed: async () => ({ ok: true, data: crops.slice(0, 4).map(({ id }) => ({ cId: id, amount: 2, type: 1 })) }),
      },
    };
    const { rows } = await AccountWorker.prototype.farmSaleOptions.call(worker, 'seed', onlyOwned);
    assert.deepEqual(rows.map(row => row.id), expected);
  });
}

test('候选列按正库存区分编号 40，列出锁定种子，只显示三星图鉴', async () => {
  const stock = [{ type: 1, cId: 1, amount: 7, isLock: 1 }, { type: 1, cId: 40, amount: 0 }];
  const worker = {
    session: { loggedIn: true, uId: '1' },
    rememberSeedSalePrices: AccountWorker.prototype.rememberSeedSalePrices,
    farm: { saleExceptMillSeeds: false },
    gamedata: { crops: [1, 2, 40].map(id => ({ id, harvestNum: 1, output: 10 })) },
    cgi: {
      callNC: async () => ({ ok: true, data: { repertory: [
        { cId: 1, harvestNumber: 110 }, { cId: 2, harvestNumber: 109 }, { cId: 40, harvestNumber: 110 },
      ] } }),
      getBagSeedPrices: async () => ({ ok: true, data: [{type:1, cId:1, isLock:1}] }),
        getUserSeed: async () => ({ ok: true, data: stock }),
    },
    isDesktopSeedLocked: () => true,
  };
  async function options(onlyOwned) {
    const { rows } = await AccountWorker.prototype.farmSaleOptions.call(worker, 'seed', onlyOwned);
    return rows.map(({ id, extra }) => [id, extra]);
  }
  assert.deepEqual(await options(false), [[1, '库存 7'], [40, '库存 0']]);
  assert.deepEqual(await options(true), [[1, '库存 7']]);
  const seedRows = (await AccountWorker.prototype.farmSaleOptions.call(worker, 'seed', false)).rows;
  assert.deepEqual(seedRows.map(row => row.bulkSaleBlocked), [true, true]);
  stock.push({ type: 1, cId: 40, amount: 5 });
  assert.deepEqual(await options(false), [[1, '库存 7']]);
  assert.deepEqual(await options(true), [[1, '库存 7']]);
  worker.cgi.getBagSeedPrices = async () => ({ ok: false });
  const unsynced = await AccountWorker.prototype.farmSaleOptions.call(worker, 'seed', false);
  assert.match(unsynced.error, /种子出售锁未同步/);
  assert.deepEqual(unsynced.rows.map(row => [row.id, row.bulkSaleBlocked]), [[1, true]]);
  worker.cgi.getUserSeed = async () => ({ ok: false });
  const failed = await AccountWorker.prototype.farmSaleOptions.call(worker, 'seed', false);
  assert.deepEqual(failed, { rows: [], error: '种子图鉴或背包未同步' });
});
