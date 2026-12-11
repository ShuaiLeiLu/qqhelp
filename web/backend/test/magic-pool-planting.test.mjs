import assert from 'node:assert/strict';
import test from 'node:test';
import { GameData } from '../src/qq/gamedata.ts';
import { plantDesktopMagicPool } from '../src/workers/modules/magicPoolPlanting.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const catalog = new GameData();
await catalog.refresh();
const lands = (...ids) => ids.map((landid) => ({ landid, level: 1, crop_id: 0 }));
const stocked = (...entries) => entries.map(([crop_id, seed_num]) => ({ crop_id, seed_num }));
const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data } });
const options = { autoMagicPool: true, mpAutoPlant: true, mpOnlyBag: false, mpDestinyFirst: false, mpSpeedFirst: false, mpLowHpLands: 0, mpLowXlLands: 0 };
const plant = (landid, crop_id) => ['NCMPPlant', { landid, crop_id, type: landid > 18 ? 2 : 1 }];
const buy = (id) => ['NCMPBuySeed', { id, num: 1 }];

function fixture(home, bag, settings = {}, coupon, writes = []) {
  const calls = [];
  const purchases = [];
  const input = {
    home, coupon: () => coupon === undefined ? undefined : BigInt(coupon), catalog,
    options: { ...options, ...settings }, active: () => true,
    pendingLands: new Set(), pendingPurchases: new Set(), onPlant() {},
    onPurchase: (crop, price) => purchases.push([crop, price]),
    cgi: {
      async getMagicCrops() { calls.push(['NCMPCrop']); return ok({ crop: bag }); },
      async callNCOnce(action, fields) { calls.push([action, fields]); return writes.shift() ?? ok(); },
    },
  };
  return { input, calls, purchases };
}

test('普通配额先扣已种体力地，再依库存种体力、洗练和经验，按原版编号补购', async () => {
  const home = { land: [{ landid: 1, level: 1, crop_id: 4 }, ...lands(7, 19, 20, 21, 22, 23)] };
  const state = fixture(home, stocked([4, 10], [7, 1], [8, 1], [11, 1], [14, 10]), { mpLowHpLands: 2, mpLowXlLands: 2 }, 1300);
  assert.deepEqual(await plantDesktopMagicPool(state.input), { needsHome: true });
  assert.deepEqual(state.calls, [
    ['NCMPCrop'], plant(7, 8), plant(19, 11), buy(9), plant(20, 9), plant(21, 7), buy(1), plant(22, 1), buy(1), plant(23, 1),
  ]);
  assert.deepEqual(state.purchases, [[9, 800], [1, 500], [1, 500]]);
});

test('优先天命再种速度，仅背包模式对每个余量充足的原版记录种一块', async () => {
  const state = fixture({ land: lands(3, 2, 1, 12, 11, 9) }, stocked([4, 3], [12, 1], [14, 2], [3, 2]),
    { mpDestinyFirst: true, mpSpeedFirst: true, mpOnlyBag: true, mpAutoPlant: false });
  assert.equal((await plantDesktopMagicPool(state.input)).needsHome, true);
  assert.deepEqual(state.calls, [['NCMPCrop'], plant(3, 14), plant(2, 14), plant(1, 12), plant(12, 4), plant(11, 12), plant(9, 14)]);
});

test('玄元配额扣当天已收和在种，只在当前最高等级空地先种 15 再种 16', async () => {
  const home = { land: [
    { landid: 1, level: 4, crop_id: 16 }, { landid: 3, level: 4, crop_id: 0 },
    { landid: 19, level: 5, crop_id: 0 }, { landid: 7, level: 5, crop_id: 0 }, { landid: 10, level: 5, crop_id: 0 },
  ] };
  const state = fixture(home, stocked([16, 4], [15, 1]), { mpAutoPlant: false, mpXuanYuanFirstCount: 9 });
  state.input.xuanyuanDaycount = 6;
  await plantDesktopMagicPool(state.input);
  assert.deepEqual(state.calls, [['NCMPCrop'], plant(19, 15), plant(7, 16)]);
});

test('首次没有玄元进度时用初值零，玄元优先于天命', async () => {
  const state = fixture({ land: lands(12, 19) }, stocked([15, 2], [14, 1]), {
    mpAutoPlant: false, mpXuanYuanFirstCount: 1, mpDestinyFirst: true,
  });
  await plantDesktopMagicPool(state.input);
  assert.deepEqual(state.calls, [['NCMPCrop'], plant(12, 15), plant(19, 14)]);
});

test('体力缺种按 4 号购买，未确认购买后以背包确认再种，未确认播种保留原地', async () => {
  const uncertain = { ok: false, data: null };
  const state = fixture({ land: lands(19) }, [], { mpLowHpLands: 1 }, 900, [uncertain]);
  assert.equal((await plantDesktopMagicPool(state.input)).stopped, uncertain);
  await plantDesktopMagicPool(state.input);
  assert.deepEqual(state.calls, [['NCMPCrop'], buy(4), ['NCMPCrop']]);
  state.input.cgi.getMagicCrops = async () => ok({ crop: stocked([4, 1]) });
  state.input.cgi.callNCOnce = async (action, fields) => { state.calls.push([action, fields]); return uncertain; };
  assert.equal((await plantDesktopMagicPool(state.input)).stopped, uncertain);
  await plantDesktopMagicPool(state.input);
  assert.deepEqual(state.calls.slice(3), [plant(19, 4)]);
});

test('魔法池余额未知时等待钱包，购种回包明确不足时返回农场暂停原因', async () => {
  const state = fixture({ land: lands(19) }, [], { mpLowHpLands: 1 });
  assert.deepEqual(await plantDesktopMagicPool(state.input), { needsHome: false, requiredCoupon: 500 });
  assert.deepEqual(state.calls, [['NCMPCrop']]);
  const rejected = { ok: false, data: { ecode: -1 }, raw: '点券不足', message: '农场发包错误' };
  state.input.coupon = () => 500n;
  state.input.cgi.callNCOnce = async (action, fields) => { state.calls.push([action, fields]); return rejected; };
  assert.deepEqual(await plantDesktopMagicPool(state.input), {
    needsHome: false, stopped: rejected, stockBlockReason: '魔法池购买种子失败（点券不足）',
  });
  assert.deepEqual(state.calls.slice(1), [['NCMPCrop'], buy(4)]);
});

test('优先库存按原版文本键保存长数量，播种和库存的数值文本零可确认', async () => {
  const state = fixture({ land: lands(1, 2) }, stocked([14, '9007199254740993'], ['014', 0]),
    { mpDestinyFirst: true, mpAutoPlant: false }, undefined, [ok({ ecode: 0.5 }), ok()]);
  state.input.bagReply = ok({ ecode: 0.5, crop: stocked([14, '9007199254740993'], ['014', 0]) });
  assert.deepEqual(await plantDesktopMagicPool(state.input), { needsHome: true });
  assert.deepEqual(state.calls, [plant(1, 14), plant(2, 14)]);
});

test('空地计时只为允许自动购买的设置唤醒，普通同步仍可处理仅背包', async () => {
  const calls = [];
  const logs = [];
  const state = { work: false, now: 10_000, land: lands(8) };
  const home = () => ({ ecode: 0, land: state.land });
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...options, mpLowHpLands: 1 }, gamedata: catalog, ranchAuthRevision: 1,
    session: { loggedIn: true, now: () => state.now * 1000 }, lastRawFarm: { user: { coupon: 500 } },
    status: { farm: { magicPool: {} } }, magicPoolFields: [], magicPoolHomeReadId: 1, magicPoolHomeAppliedId: 0,
    magicPoolHarvestAttempts: new Map(), magicPoolPendingPlants: new Set(), magicPoolPendingPurchases: new Set(),
    noteAction() {}, log(channel, text) { logs.push([channel, text]); }, workGate: () => (domain) => domain === 'farm' && state.work,
    cgi: {
      async callNC(name) { calls.push([name]); return ok({ rankaward: 1, daycount: 0, dayGiftStamp: state.now }); },
      async getMagicLand() { calls.push(['NCMPHome']); return ok(home()); },
      async getMagicCrops() { calls.push(['NCMPCrop']); return ok({ crop: worker.farm.mpOnlyBag ? stocked([4, 2]) : [] }); },
      async callNCOnce(name, fields) {
        calls.push([name, fields]);
        if (name === 'NCMPBuySeed') return ok({ coupon: 9999, name: '回包名称' });
        state.land = [{ ...state.land[0], crop_id: fields.crop_id, plantTime: state.now }];
        return ok();
      },
    },
  });
  worker.hydrateMagicPoolHome(home(), 1);
  await worker.checkMagicPoolPlantClock();
  assert.deepEqual(calls, []);
  state.work = true;
  worker.farm.mpOnlyBag = true;
  await worker.checkMagicPoolPlantClock();
  assert.deepEqual(calls, []);
  await worker.checkMagicPoolPlantClock(true);
  const readHome = [['NCMPXYHome'], ['NCMPHome'], ['NCMPMissionHome'], ['NCMPHero'], ['NCMPCrop'], ['NCMPPKHome'], ['NCMPHistory']];
  assert.deepEqual(calls, [['NCMPCrop'], plant(8, 4), ...readHome]);
  state.land = lands(9);
  state.now += 5;
  worker.hydrateMagicPoolHome(home(), ++worker.magicPoolHomeReadId);
  worker.farm.mpOnlyBag = false;
  await worker.checkMagicPoolPlantClock();
  assert.deepEqual(calls.slice(2 + readHome.length), [...readHome, buy(4), plant(9, 4), ...readHome]);
  const cropName = catalog.magicCrop(4).name;
  assert.deepEqual(logs.filter(([, text]) => text.includes('播种') || text.includes('魔法池购买')), [
    ['farm', `在魔法池[8]号地播种${cropName}`],
    ['farm', `魔法池购买${cropName}×1 点券-500`],
    ['farm', `在魔法池[9]号地播种${cropName}`],
  ]);
});

test('同日及跨日玄元读取失败仍复用已确认进度，新回包覆盖旧进度', async () => {
  const writes = [];
  const failed = { ok: false, data: { ecode: -1 } };
  let now = Date.parse('2026-12-07T12:00:00+08:00') / 1000;
  let dailyReply = ok({ rankaward: 1, daycount: 5, dayaward: 1 });
  let plots = { land: [{ landid: 1, level: 1, crop_id: 16 }, ...lands(19, 20, 21)] };
  let poolAvailable = false;
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...options, mpAutoPlant: false, mpXuanYuanFirstCount: 7 }, gamedata: catalog, ranchAuthRevision: 1,
    session: { loggedIn: true, farmNow: () => now * 1000 }, status: { farm: { magicPool: {} } },
    magicPoolHomeReadId: 0, magicPoolHomeAppliedId: 0, magicPoolPlantRetryAt: 0,
    magicPoolHarvestAttempts: new Map(), magicPoolPendingPlants: new Set(), magicPoolPendingPurchases: new Set(),
    noteAction() {}, log() {}, workGate: () => () => true,
    cgi: {
      async callNC(action) { return action === 'NCMPXYHome' ? dailyReply : ok({ dayGiftStamp: now }); },
      async getMagicLand() { return poolAvailable ? ok(plots) : failed; },
      async getMagicCrops() { return ok({ crop: stocked([15, 8]) }); },
      async callNCOnce(name, fields) {
        writes.push([name, fields]);
        plots = { land: plots.land.map(plot => plot.landid === fields.landid
          ? { ...plot, crop_id: fields.crop_id, plantTime: now } : plot) };
        return ok();
      },
    },
  });
  const sync = async (active) => {
    const read = await worker.readMagicPoolHome(() => active);
    if (read.reply.ok) worker.hydrateMagicPoolHome(read.reply.data, read.readId);
  };
  await sync(true);
  assert.equal(worker.magicPoolHome, undefined);
  poolAvailable = true;
  dailyReply = failed;
  await sync(false);
  await sync(true);
  await worker.checkMagicPoolPlantClock(true);
  assert.deepEqual(writes, [plant(19, 15)]);

  now += 86400;
  plots = { land: lands(20, 21, 22) };
  await sync(true);
  await worker.checkMagicPoolPlantClock(true);
  assert.deepEqual(writes, [plant(19, 15), plant(20, 15), plant(21, 15)]);

  now += 5;
  dailyReply = ok({ rankaward: 1 });
  await sync(true);
  await worker.checkMagicPoolPlantClock(true);
  assert.deepEqual(writes, [plant(19, 15), plant(20, 15), plant(21, 15), plant(22, 15)]);
  assert.equal(worker.magicPoolXuanyuanDaycount, 0);
});

test('异常成功码的库存、购种或播种回包不能确认扣款和落种', async () => {
  for (const code of ['00', '-0']) {
    const failure = ok({ ecode: code, crop: stocked([4, 2]) });
    for (const stage of ['inventory', 'purchase', 'plant']) {
      const state = fixture({ land: lands(1, 2) }, stage === 'plant' ? stocked([4, 2]) : [], { mpLowHpLands: 2 }, 900, [failure]);
      if (stage === 'inventory') state.input.cgi.getMagicCrops = async () => { state.calls.push(['NCMPCrop']); return failure; };
      const planted = [];
      state.input.onPlant = (...args) => planted.push(args);
      assert.equal((await plantDesktopMagicPool(state.input)).stopped, failure);
      assert.deepEqual(state.calls, [['NCMPCrop'], ...(stage === 'inventory' ? [] : [stage === 'purchase' ? buy(4) : plant(1, 4)])]);
      assert.deepEqual(state.purchases, []);
      assert.deepEqual(planted, []);
    }
  }
});

test('仅背包按原始重复行种植，优先种按最后一行库存判断', async () => {
  const state = fixture({ land: lands(1, 2, 3, 4) }, stocked([14, 2], [4, 1], [4, 3], [14, 0]),
    { mpOnlyBag: true, mpDestinyFirst: true });
  await plantDesktopMagicPool(state.input);
  assert.deepEqual(state.calls, [['NCMPCrop'], plant(1, 14), plant(2, 4), plant(3, 4)]);
});

test('同效果经验种子按原版库存键次序选取，耗尽后改种另一编号', async () => {
  assert.equal(catalog.magicCrop(1).gain, catalog.magicCrop(13).gain);
  for (const ids of [[1, 13], [13, 1]]) {
    const state = fixture({ land: lands(1, 2) }, stocked(...ids.map(id => [id, 1])));
    await plantDesktopMagicPool(state.input);
    assert.deepEqual(state.calls, [['NCMPCrop'], plant(1, 13), plant(2, 1)]);
  }
});
