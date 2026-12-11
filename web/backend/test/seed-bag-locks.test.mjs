import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';
import { deflateSync } from 'node:zlib';
import { mkdtempSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { loadOptions, openDb, upsertAccount } from '../src/db.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { EMPTY_SEED_LOCKS } from '../src/workers/modules/seedBagLocks.ts';

const seed = (cId, amount, isLock = 0) => ({ type: 1, cId, amount, isLock });

test('逐种切换锁，种植锁无写请求，卖出锁用原版单项方向；账号重建后仍能读到本机名单', async () => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-seed-bag-'));
  const db = openDb(directory);
  const calls = [];
  let afterSeedSale;
  const inventory = [seed(6, 12), seed(8, 7), seed(9, 2, 1), seed(10, 4), seed(11, 6)];
  const session = {
    now: () => 1_800_000_000_000, gtk: () => 0, authMode: () => 'oauth',
    authExpired: false, loggedIn: true, qq: '900001', nickname: '隔离账号', uId: '900001',
    async fetch(url, init) {
      const path = new URL(url).pathname.split('/').at(-1);
      const form = new URLSearchParams(init.body);
      if (path === 'cgi_farm_getuserseed') return Response.json(inventory);
      if (path === 'cgi_farm_seed_list') return Response.json([]);
      if (path === 'cgi_farm_getallinfo') return Response.json({ repertory: [] });
      if (path === 'cgi_farm_set_lock') {
        calls.push([path, form.get('crop'), form.get('locktype'), form.has('place')]);
        return Response.json({ code: form.get('crop') === '9:1' ? -1 : 1 });
      }
      if (path === 'cgi_farm_seed_sell') {
        calls.push([path, form.get('cId'), form.get('number'), form.get('onlineTime'), form.has('cIds'), form.has('place')]);
        afterSeedSale?.();
        return form.get('cId') === '10' ? Response.json({ ecode: -10000 }) : Response.json({ code: 1 });
      }
      assert.fail(path);
    },
  };
  const gamedata = { crop: (id) => id === 6 ? { name: '茄子' } : undefined, cropShopTags: () => ({ order: false, work: false }) };
  const makeWorker = (account) => new AccountWorker(account.id, session, new CgiClient(session), gamedata, { push() {} },
    FARM_DEFAULTS, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false });
  try {
    const account = upsertAccount('900001', '隔离账号', 0, '', session.uId);
    const other = upsertAccount('900002', '另一账号', 0, '', '900002');
    const worker = makeWorker(account);
    assert.match(await worker.lockSeeds('plant', [6, 6, 8, -1]), /锁定 2 种，解锁 0 种/);
    assert.match(await worker.lockSeeds('plant', [6, 9]), /锁定 1 种，解锁 1 种/);
    assert.deepEqual(calls, []);
    assert.deepEqual(loadOptions(account.id, 'seedBagLocks', EMPTY_SEED_LOCKS),
      { SeedsLock: [{ cId: 8 }, { cId: 9 }], SeedsSaleLock: [] });

    assert.match(await worker.lockSeeds('sell', [6, 9]), /服务器已确认 1\/2 种/);
    const restarted = makeWorker(account);
    const bag = await restarted.bagData();
    assert.deepEqual(bag.seeds.slice(0, 2).map(({ name }) => name), ['茄子', '种子#8']);
    assert.deepEqual(bag.seeds.filter(({ lockSell, lockPlant }) => lockSell || lockPlant)
      .map(({ id, lockPlant, lockSell }) => [id, lockPlant, lockSell]), [[6, false, true], [8, true, false], [9, true, true]]);
    assert.ok((await makeWorker(other).bagData()).seeds.every(({ lockPlant, lockSell }) => !lockPlant && !lockSell));
    assert.match(await restarted.lockSeeds('sell', [6]), /解锁 1 种，服务器已确认 1\/1 种/);
    assert.deepEqual(calls, [
      ['cgi_farm_set_lock', '6:1', '1', false],
      ['cgi_farm_set_lock', '9:1', '1', false],
      ['cgi_farm_set_lock', '6:2', '1', false],
    ]);

    assert.match(await restarted.sellSeeds([{ id: 9, num: 2 }, { id: 6, num: 12 }, { id: 10, num: 4 }, { id: 11, num: 6 }]),
      /已确认卖出 1 种种子，跳过 1 种/);
    assert.deepEqual(calls.slice(3), [
      ['cgi_farm_seed_sell', '6', '12', '0', false, false],
      ['cgi_farm_seed_sell', '10', '4', '0', false, false],
    ]);

    const settings = join(directory, 'setting.dat');
    writeFileSync(settings, deflateSync(JSON.stringify({
      SeedsLock: [{ cId: '$6' }, { cId: 4294967304 }], SeedsSaleLock: [{ cId: '011' }],
    })));
    const importSettings = () => execFileSync(process.execPath, ['--import', 'tsx', fileURLToPath(new URL('../src/importDesktopCache.ts', import.meta.url)),
      '--account', account.qq, '--settings', settings, '--data-dir', directory],
    { cwd: fileURLToPath(new URL('../', import.meta.url)) });
    importSettings();
    const imported = await worker.bagData();
    assert.deepEqual(imported.seeds.filter(row => row.lockPlant).map(row => row.id), [6]);
    assert.deepEqual(imported.seeds.filter(row => row.lockSell).map(row => row.id), [11]);
    const before = calls.length;
    assert.match(await restarted.sellSeeds([{ id: 11, num: 1 }]), /已锁定出售/);
    await restarted.lockSeeds('plant', [8]);
    assert.equal(calls.length, before);
    assert.deepEqual(loadOptions(account.id, 'seedBagLocks', EMPTY_SEED_LOCKS),
      { SeedsLock: [{ cId: 6 }, { cId: 8 }], SeedsSaleLock: [{ cId: 11 }] });
    writeFileSync(settings, deflateSync(JSON.stringify({ SeedsSaleLock: [{ cId: 8 }] })));
    afterSeedSale = importSettings;
    assert.match(await worker.sellSeeds([{ id: 6, num: 1 }, { id: 8, num: 1 }]), /已确认卖出 1 种种子，跳过 1 种/);
    assert.deepEqual(calls.slice(before), [['cgi_farm_seed_sell', '6', '1', '0', false, false]]);
  } finally {
    db.close();
  }
});

test('农场背包按原版类型拆分，种子与鱼苗按等级交换排序，售价取第二次读取', async () => {
  const calls = [];
  const uid = '80000000000000009', qq = '900009';
  let prices = [{ type: 1, cId: 6, price: '233', isLock: 1 }];
  let stock = [
    { type: 23, fId: 102, amount: '12' },
    { type: 1, cId: 6, amount: 4, isLock: 2, cName: '回包给出的别名' },
    { type: 1, cId: 8, amount: 0 },
    { type: 24, fId: 302, amount: 3, tName: '背包名称' },
    { type: 3, tId: 302, amount: 9 },
    { type: '23', fId: '2', amount: 0 },
    { type: 3, tId: 123, amount: 17 },
    { type: 25, fId: 40, amount: 3 },
  ];
  const session = {
    now: () => 1_800_000_000_000, gtk: () => 0, loggedIn: true, qq, uId: uid,
    async fetch(url, init) {
      const path = new URL(url).pathname.split('/').at(-1);
      const form = new URLSearchParams(init.body);
      calls.push([path, form.get('uIdx'), form.get('uinY')]);
      if (path === 'cgi_farm_getuserseed') return Response.json(stock);
      if (path === 'cgi_farm_seed_list') return Response.json(prices);
      if (path === 'cgi_farm_getallinfo') {
        assert.equal(form.get('ownerId'), uid);
        assert.equal(form.get('uinX'), qq);
        assert.equal(form.get('uId'), uid);
        assert.equal(form.get('flag'), '8');
        return Response.json({ repertory: [{ cId: 6, harvestNumber: 1 }, { cId: 8, harvestNumber: 0 }] });
      }
      if (path === 'cgi_farm_gettools') return Response.json([
        { type: 3, tId: 302, tName: '化肥甲', depict: '化肥说明' },
        { type: 24, tId: 302, tName: '鱼食甲', depict: '鱼食说明' },
      ]);
      assert.fail(path);
    },
  };
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    cgi: new CgiClient(session), session, ranchAuthRevision: 1, isDesktopSeedLocked: () => false,
    farmFrequency: { observe() {} }, farmDaily: { observe() {} },
    gamedata: {
      crop: (id) => id === 6 ? { name: '茄子', level: 8, harvestNum: 3, output: 15, assessmentScore: 61, pastureFood: true }
        : { name: '豌豆', level: 9, assessmentScore: 30 },
      cropShopTags: (id) => ({ order: id === 6, work: id === 8 }),
      fish: (id) => id === 102 ? { name: '甲鱼苗', level: 28, poolLevel: 5, score: 9 } : undefined,
    },
  });
  const bag = await worker.bagData();
  assert.deepEqual(calls, [
    ['cgi_farm_getuserseed', uid, qq], ['cgi_farm_seed_list', uid, qq], ['cgi_farm_gettools', uid, qq], ['cgi_farm_getallinfo', uid, qq],
  ]);
  assert.deepEqual(bag.seeds, [{ id: 8, name: '豌豆', num: 0, level: 9, price: null, serverSaleLocked: false,
    serverPlantLocked: false, lockPlant: false, lockSell: false, bookLit: false, score: 30, order: false, work: true, pasture: false },
  { id: 6, name: '茄子', num: 4, level: 8, price: 233, serverSaleLocked: true,
    serverPlantLocked: true, lockPlant: false, lockSell: false, bookLit: true, score: 61, order: true, work: false, pasture: true }]);
  assert.deepEqual(bag.fry, [
    { id: 102, name: '甲鱼苗', level: 28, score: 9, num: 12 },
    { id: 2, name: '鱼苗#2', level: null, score: null, num: 0 },
  ]);
  assert.deepEqual(bag.tools, [
    { id: 302, name: '化肥甲', num: 9, desc: '化肥说明' }, { id: 123, name: '化肥#123', num: 17, desc: '' },
  ]);
  assert.deepEqual(bag.fishtools, [{ id: 302, name: '鱼食甲', num: 3, desc: '鱼食说明' }]);
  worker.observeFarmNativeReply('NCMyHistory', { ok: true, data: { repertory: [{ cId: 8, harvestNumber: 4 }] } }, { uId: '80000000000000008' });
  assert.equal((await worker.bagData()).seeds[0].bookLit, false);
  worker.observeFarmNativeReply('NCMyHistory', { ok: true, data: { repertory: [
    { cId: 6, harvestNumber: 0 }, { cId: 8, harvestNumber: 1 },
  ] } }, { uId: uid });
  assert.deepEqual((await worker.bagData()).seeds.map(({ bookLit }) => bookLit), [true, true]);
  stock = [{ type: 23, fId: 102, amount: 1 }];
  assert.equal((await worker.bagData()).fry[0].num, 1);
  assert.deepEqual(calls.slice(4).map(([path]) => path), Array.from({ length: 3 }, () => ['cgi_farm_getuserseed', 'cgi_farm_seed_list']).flat());
  stock = [seed(6, 4), seed(8, 1)];
  prices = [{ type: 1, cId: 8, price: 0 }];
  assert.deepEqual((await worker.bagData()).seeds.map(row => row.price), [0, 233]);
  prices = { ecode: -1 };
  assert.deepEqual((await worker.bagData()).seeds.map(row => row.price), [null, null]);
  prices = [];
  assert.deepEqual((await worker.bagData()).seeds.map(row => row.price), [0, 233]);
  stock = [seed(6, 2), seed(6, 3), seed(8, 0),
    ...[2, 3, 102].map(fId => ({ type: 23, fId, amount: 1 }))];
  const refreshed = await worker.bagData();
  assert.deepEqual(refreshed.seeds.map(row => row.num), [0, 3, 2]);
  assert.deepEqual(refreshed.fry.map(row => row.id), [102, 3, 2]);
  stock = { ecode: 0 };
  assert.equal((await worker.bagData()).error, '农场背包未读取成功');
  assert.equal(calls.at(-1)[0], 'cgi_farm_getuserseed');
});

test('自动出售跳过本机和背包卖出锁，逐种出售超过设定保留量的库存', async () => {
  const calls = [];
  const cgi = {
    async getUserSeed() { calls.push('库存'); return { ok: true, data: [
      seed(6, 12), seed(8, 13, 1), seed(9, 31), seed(10, 23), seed(11, 20), seed(9, 12),
    ] }; },
    async getBagSeedPrices() { calls.push('价格和锁'); return { ok: true, data: [] }; },
    async sellFarmSeed(...fields) { calls.push(fields); return { ok: true, data: { code: 1 } }; },
  };
  await new FarmEngine().runAutoSale({
    cgi, gamedata: { crop: id => id === 11 ? { level: 0, organicSeed: true, totalGrowSeconds: 28799 } : { level: id } },
    farm: { ...FARM_DEFAULTS, autoSaleSeeds: true, autoSaleSeedIds: '6/8/9/10/11', autoSaleSeedsKeep: 10,
      saleOnlyIHaveSeeds: false, saleExceptMillSeeds: false },
    seedLocked: (kind, id) => kind === 'sell' && id === 6,
    log() {}, onAuthExpired: assert.fail,
  });
  assert.deepEqual(calls, ['库存', [10, 13], [9, 21], [9, 2], '库存', '价格和锁']);
});

test('原版零保留种子使用批量表单，空名单和未指定种子保持库存', async () => {
  const calls = [];
  const session = {
    now: () => 1_800_000_000_000, gtk: () => 0, authMode: () => 'oauth', loggedIn: true,
    async fetch(url, init) {
      const path = new URL(url).pathname;
      if (path.endsWith('cgi_farm_getuserseed')) return Response.json([seed(6, 12), seed(8, 13, 1), seed(9, 31), seed(40, 23), seed(9, 5)]);
      if (path.endsWith('cgi_farm_seed_list')) return Response.json([]);
      const fields = new URLSearchParams(init.body);
      calls.push([path, fields.get('place'), fields.get('cIds'), fields.has('number')]);
      return Response.json({ code: 1 });
    },
  };
  const cgi = new CgiClient(session);
  const ctx = { cgi, gamedata: { crop: () => ({ level: 1 }) }, log() {}, onAuthExpired: assert.fail };
  const farm = { ...FARM_DEFAULTS, autoSaleSeeds: true, autoSaleSeedsKeep: 0, saleExceptMillSeeds: false };
  await new FarmEngine().runAutoSale({ ...ctx, farm });
  assert.deepEqual(calls, []);
  await new FarmEngine().runAutoSale({ ...ctx, farm: { ...farm, autoSaleSeedIds: '8/009/+9/9e0/40' } });
  assert.deepEqual(calls, []);
  await new FarmEngine().runAutoSale({ ...ctx, farm: { ...farm, autoSaleSeedIds: '8/9/40' } });
  assert.deepEqual(calls, [['/cgi-bin/cgi_farm_seed_sell', '', '9,9', false]]);
});

test('自动售种未确认时继续不同编号，仍按库存、售价与锁收尾', async () => {
  for (const authorizationLost of [false, true]) {
    const calls = [];
    const logs = [];
    const stock = [seed(10, 20), seed(10, 30), seed(9, 25), seed(6, 21)];
    const cgi = {
      async getUserSeed() { calls.push('库存'); return { ok: true, data: stock }; },
      async getBagSeedPrices() { calls.push('价格和锁'); return { ok: true, data: [] }; },
      async sellFarmSeed(...fields) {
        calls.push(fields);
        if (fields[0] === 10) return { ok: true, data: { ecode: -10000, code: 1 } };
        if (fields[0] === 9 && authorizationLost) return { ok: false, authExpired: true, message: '授权失效' };
        return { ok: true, data: { code: 1 } };
      },
    };
    const keepWorking = await new FarmEngine().runAutoSale({
      cgi, gamedata: { crop: id => ({ level: id }) },
      farm: { ...FARM_DEFAULTS, autoSaleSeeds: true, autoSaleSeedIds: '6/9/10', autoSaleSeedsKeep: 10, saleExceptMillSeeds: false },
      log: (_, message) => logs.push(message), onAuthExpired: message => calls.push(message), onAutoSaleCompleted: assert.fail,
    });
    assert.equal(keepWorking, !authorizationLost);
    assert.deepEqual(calls, authorizationLost ? ['库存', [10, 10], [9, 15], '授权失效']
      : ['库存', [10, 10], [9, 15], [6, 11], '库存', '价格和锁']);
    assert.deepEqual(logs, authorizationLost ? [] : ['自动出售种子：已确认 2 项，保留 10']);
  }
});
