import assert from 'node:assert/strict';
import { spawnSync } from 'node:child_process';
import { mkdirSync, mkdtempSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { fileURLToPath } from 'node:url';
import { deflateSync } from 'node:zlib';
import { loadOptions, openDb, saveOptions, upsertAccount } from '../src/db.ts';
import { decodeDesktopDaily, importDesktopDaily } from '../src/desktopDailyImport.ts';
import { DailyExperienceLimits, EMPTY_EXPERIENCE_LIMITS, experienceDay } from '../src/workers/experience.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { FARM_DAILY_TOTALS, FarmDailyLedger } from '../src/workers/modules/farmDaily.ts';
import { EMPTY_FRIEND_TRIBUTE_COUNT } from '../src/workers/modules/friendCrops.ts';
import { RANCH_DAILY_TOTALS } from '../src/workers/modules/ranchDaily.ts';
import { withTransportCommitReward } from '../src/workers/modules/transportOrders.ts';

const now = Math.floor(Date.parse('2027-01-31T15:55:00Z') / 1000);
const reply = (data, ok = true) => ({ ok, raw: JSON.stringify(data), data, message: '' });
const catalog = {
  crop: (id) => ({ sellPrice: id === 40 ? 5 : 11, seedCouponPrice: id === 41 ? 2 : 0 }),
  fish: (id) => ({ sellPrice: id === 2 ? 7 : 6, couponPrice: id === 2 ? 1 : 0 }),
  recipe: (id) => id === 12 ? { sellPrice: 9 } : undefined,
};

const recordedDay = experienceDay(now);
const nativeDay = (date) => (Date.parse(`${date}T23:59:00Z`) - Date.UTC(1899, 11, 30)) / 86_400_000;
const packed = (document) => deflateSync(Buffer.from(JSON.stringify(document)));
const sourceFarm = { HExp: 7, Exp: 9, HMoney: 11, Money: 13, HDQ: 17, DQ: 19 };
const expectedFarm = { harvestExp: 7, helpExp: 9, harvestMoney: 11, otherMoney: 13, harvestCoupon: 17, otherCoupon: 19 };
const emptyFarmState = { ...FARM_DAILY_TOTALS, day: '', uid: '' };
const emptyRanchState = { ...RANCH_DAILY_TOTALS, day: '', uid: '' };

test('原版农牧统计以各自日标记读取，农场保留点券与金币的两组累计值', () => {
  const day = nativeDay(recordedDay);
  const desktopFile = { NCToday: { Time: day, ...sourceFarm }, MCToday: { Time: day - 1, HExp: 500, HDQ: 101 } };
  assert.deepEqual(decodeDesktopDaily(packed(desktopFile), 'farm'),
    { domain: 'farm', day: recordedDay, totals: expectedFarm });
  assert.deepEqual(decodeDesktopDaily(packed(desktopFile), 'ranch'),
    { domain: 'ranch', day: '2027-01-30', totals: { harvestExp: 500, helpExp: 0, harvestMoney: 0, otherMoney: 0 } });
  const flat = { 'NCToday.Time': day, 'NCToday.HExp': 8_000_000_001, 'NCToday.DQ': 3, 'MCToday.Time': 'invalid' };
  assert.deepEqual(decodeDesktopDaily(packed(flat), 'farm'),
    { domain: 'farm', day: recordedDay, totals: { ...FARM_DAILY_TOTALS, harvestExp: 8_000_000_001, otherCoupon: 3 } });
  assert.throws(() => decodeDesktopDaily(packed(flat), 'ranch'), /牧场统计的游戏日期无效/);
  const mixed = { ...flat, 'NCToday.Time': day - 1, 'NCToday.HMoney': 700,
    NCToday: { Time: day, HExp: 7, HMoney: null, Money: 21 } };
  assert.deepEqual(decodeDesktopDaily(packed(mixed), 'farm'),
    { domain: 'farm', day: recordedDay, totals: { ...FARM_DAILY_TOTALS, harvestExp: 7, otherMoney: 21, otherCoupon: 3 } });
});

test('农场六项日收益按原版整数转换，大额金币重载后继续精确累计', () => {
  const read = fields => decodeDesktopDaily(packed({ NCToday: { Time: nativeDay(recordedDay), ...fields } }), 'farm');
  assert.deepEqual(read({ HExp: '$10', Exp: 2.5, HMoney: true, Money: '-$a', HDQ: 'bad', DQ: '007' }).totals,
    { harvestExp: 16, helpExp: 2, harvestMoney: 1, otherMoney: -10, harvestCoupon: 0, otherCoupon: 7 });
  const farm = read({ Money: JSON.rawJSON('9007199254740993') });
  const db = openDb(mkdtempSync(join(tmpdir(), 'farm-exact-daily-')));
  try {
    const account = upsertAccount('920141', '农场累计', 0, '', '301234', '', undefined, [farm]);
    const context = { identity: () => ({ uid: account.uid, now }), catalog,
      load: () => loadOptions(account.id, 'farmDaily', { ...emptyFarmState, exact: {} }),
      save: state => saveOptions(account.id, 'farmDaily', state) };
    const ledger = new FarmDailyLedger(context);
    assert.equal(ledger.snapshot().exact.otherMoney, '9007199254740993');
    ledger.observe('ClearWeed', reply({ code: 1, money: 1 }), {});
    assert.equal(new FarmDailyLedger(context).snapshot().exact.otherMoney, '9007199254740994');
  } finally { db.close(); }
});

test('同账号农场快照可继续按回包累计，重复导入及换日按各自记录处理', () => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-farm-daily-import-'));
  const database = openDb(directory);
  try {
    const farm = { domain: 'farm', day: recordedDay, totals: expectedFarm };
    const ranch = { domain: 'ranch', day: recordedDay, totals: { harvestExp: 25, helpExp: 1, harvestMoney: 2, otherMoney: 3 } };
    const newAccount = upsertAccount('920114', '双域统计', 0, '', '300001', '', undefined, [ranch, farm]);
    assert.deepEqual(loadOptions(newAccount.id, 'ranchDaily', emptyRanchState), { ...ranch.totals, day: recordedDay, uid: newAccount.uid });
    assert.deepEqual(loadOptions(newAccount.id, 'farmDaily', emptyFarmState), { ...expectedFarm, day: recordedDay, uid: newAccount.uid });
    const existing = upsertAccount('920115', '手动农场统计', 0, '', '300002', '', undefined, [ranch]);
    assert.deepEqual(importDesktopDaily(existing.id, farm, now), { statsImported: true, limitsImported: false, helpLimitsImported: false, tributeCountImported: false });
    let seconds = now;
    const ledger = new FarmDailyLedger({
      identity: () => ({ uid: existing.uid, now: seconds }), catalog,
      load: () => loadOptions(existing.id, 'farmDaily', emptyFarmState),
      save: (state) => saveOptions(existing.id, 'farmDaily', state),
    });
    ledger.observe('HarvestVIP', reply({ ecode: 0, harvest: [{ exp: 8, status: { cropId: 41, output: 2 } }] }), {});
    assert.deepEqual(importDesktopDaily(existing.id, farm, now), { statsImported: false, limitsImported: false, helpLimitsImported: false, tributeCountImported: false });
    assert.deepEqual(ledger.snapshot(), { ...expectedFarm, harvestExp: 15, harvestCoupon: 39 });
    assert.deepEqual(loadOptions(existing.id, 'ranchDaily', emptyRanchState), { ...ranch.totals, day: recordedDay, uid: existing.uid });
    seconds += 6 * 60;
    assert.deepEqual(ledger.snapshot(), FARM_DAILY_TOTALS);
  } finally {
    database.close();
  }
});

test('原版上贡次数按农场游戏日恢复，保留网页已记录的同日次数', () => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-tribute-import-'));
  const database = openDb(directory);
  try {
    const time = nativeDay(recordedDay);
    const decode = (fields) => decodeDesktopDaily(packed({ NCToday: { Time: time }, ...fields }), 'farm');
    const farm = decode({ NC: { ShangGongCnt: 50 } });
    assert.equal(farm.tributeCount, 50);
    assert.equal(decode({ 'NC.ShangGongCnt': 0 }).tributeCount, 0);
    for (const [raw, count] of [[-1, -1], [1.5, 2], ['50', 50], ['$31', 49], [null, 0],
      [JSON.rawJSON('9007199254740993'), '9007199254740993']]) {
      assert.equal(decode({ NC: { ShangGongCnt: raw }, 'NC.ShangGongCnt': 7 }).tributeCount, count);
    }
    assert.equal(decode({}).tributeCount, undefined);
    const first = upsertAccount('920120', '原版上贡', 0, '', '300009', '', undefined, [farm]);
    const other = upsertAccount('920121', '独立上贡', 0, '', '300010');
    const load = (id) => loadOptions(id, 'friendTribute', EMPTY_FRIEND_TRIBUTE_COUNT);
    assert.deepEqual(load(first.id), { uid: first.uid, day: recordedDay, count: 50 });
    assert.deepEqual(load(other.id), EMPTY_FRIEND_TRIBUTE_COUNT);
    assert.throws(() => importDesktopDaily(other.id, farm, now + 600), /当天的快照/);
    saveOptions(other.id, 'farmDaily', { ...expectedFarm, uid: other.uid, day: recordedDay });
    const zero = decode({ 'NC.ShangGongCnt': 0 });
    assert.deepEqual(importDesktopDaily(other.id, zero, now), { statsImported: false, limitsImported: false,
      helpLimitsImported: false, tributeCountImported: true });
    assert.equal(importDesktopDaily(other.id, farm, now).tributeCountImported, false);
    assert.deepEqual(load(other.id), { uid: other.uid, day: recordedDay, count: 0 });
  } finally {
    database.close();
  }
});

test('原版同日经验上限恢复到训练入口，网页的同日回包和复位优先', () => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-experience-import-'));
  const database = openDb(directory);
  try {
    const time = nativeDay(recordedDay);
    const raw = packed({
      'NCToday.FreshExp': false,
      NCToday: { Time: time, ...sourceFarm, FreshExp: 'false', FreshTimeExp: 1 },
      MCToday: { Time: time - 1, FreshExp: true },
    });
    const farm = decodeDesktopDaily(raw, 'farm');
    const previousRanch = decodeDesktopDaily(raw, 'ranch');
    assert.deepEqual(farm.limits, { ordinaryFarm: true, timeFarm: true });
    assert.deepEqual(decodeDesktopDaily(packed({ NCToday: { Time: time, FreshTimeExp: null },
      'NCToday.FreshTimeExp': true }), 'farm').limits, { timeFarm: false });
    assert.deepEqual(decodeDesktopDaily(packed({ NCToday: { Time: time, FreshExp: 0 },
      'NCToday.FreshTimeExp': '0' }), 'farm').limits, { ordinaryFarm: false, timeFarm: true });
    assert.deepEqual(previousRanch.limits, { ranch: true });
    const account = upsertAccount('920117', '上限迁移', 0, '', '300007', '', undefined, [farm]);
    const stored = () => loadOptions(account.id, 'nativeExperienceLimits', EMPTY_EXPERIENCE_LIMITS);
    const storage = { owner: () => account.uid, load: stored, save: (state) => saveOptions(account.id, 'nativeExperienceLimits', state) };
    const limits = new DailyExperienceLimits(storage);
    assert.equal(new FarmEngine(limits).plantingExperienceFull(recordedDay), true);
    assert.equal(limits.isFull('timeFarm', recordedDay), true);
    assert.equal(limits.isFull('ranch', recordedDay), false);
    assert.throws(() => importDesktopDaily(account.id, previousRanch, now), /当天的快照/);

    const ranch = { ...previousRanch, day: recordedDay };
    assert.deepEqual(importDesktopDaily(account.id, ranch, now), { statsImported: true, limitsImported: true, helpLimitsImported: false, tributeCountImported: false });
    limits.reload();
    assert.equal(limits.isFull('ranch', recordedDay), true);
    limits.clear(recordedDay, 'ordinaryFarm');
    limits.set('timeFarm', recordedDay, false);
    assert.deepEqual(importDesktopDaily(account.id, farm, now), { statsImported: false, limitsImported: false, helpLimitsImported: false, tributeCountImported: false });
    assert.equal(new DailyExperienceLimits(storage).isFull('ordinaryFarm', recordedDay), false);
    assert.equal(new DailyExperienceLimits(storage).isFull('timeFarm', recordedDay), false);
    assert.equal(new DailyExperienceLimits(storage).isFull('ranch', experienceDay(now + 600)), false);

    const legacy = upsertAccount('920118', '旧上限记录', 0, '', '300008', '', undefined, [farm]);
    saveOptions(legacy.id, 'nativeExperienceLimits', { uid: legacy.uid, ordinaryFarm: recordedDay, timeFarm: '', ranch: '' });
    const savedFalse = { ...farm, limits: { ordinaryFarm: false, timeFarm: false } };
    assert.deepEqual(importDesktopDaily(legacy.id, savedFalse, now), { statsImported: false, limitsImported: true, helpLimitsImported: false, tributeCountImported: false });
    assert.deepEqual(loadOptions(legacy.id, 'nativeExperienceLimits', EMPTY_EXPERIENCE_LIMITS), {
      uid: legacy.uid, ordinaryFarm: recordedDay, timeFarm: '', ranch: '', farmHelper: '', observedDays: { timeFarm: recordedDay },
    });
  } finally {
    database.close();
  }
});

test('农场统计命令按 QQ 只导入农场当天数据', () => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-farm-daily-cli-'));
  const database = openDb(directory);
  try {
    const root = join(directory, 'desktop');
    const account = upsertAccount('920116', '命令农场统计', 0, '', '300003');
    const day = experienceDay(Date.now() / 1000);
    const dir = join(root, account.qq);
    mkdirSync(dir, { recursive: true });
    writeFileSync(join(dir, 'temp.dat'), packed({
      NCToday: { Time: nativeDay(day), ...sourceFarm, FreshExp: true, FreshTimeExp: false },
      MCToday: { Time: nativeDay(day), HExp: 95, FreshExp: true },
      NC: { ShangGongCnt: 49 },
    }));
    const result = spawnSync(process.execPath, ['--import', 'tsx', 'src/importDesktopCache.ts', '--farm-today',
      '--account', account.qq, '--desktop-root', root, '--data-dir', directory],
    { cwd: fileURLToPath(new URL('../', import.meta.url)), encoding: 'utf8' });
    assert.equal(result.status, 0, result.stderr);
    assert.match(result.stdout, /导入 .*的六项农场统计/);
    assert.match(result.stdout, /已恢复农场的当日经验上限检测状态/);
    assert.match(result.stdout, /已恢复农场当日的上贡次数/);
    assert.deepEqual(loadOptions(account.id, 'friendTribute', EMPTY_FRIEND_TRIBUTE_COUNT), { uid: account.uid, day, count: 49 });
    assert.deepEqual(loadOptions(account.id, 'farmDaily', emptyFarmState), { ...expectedFarm, uid: account.uid, day });
    assert.deepEqual(loadOptions(account.id, 'ranchDaily', emptyRanchState), emptyRanchState);
    assert.deepEqual(loadOptions(account.id, 'nativeExperienceLimits', EMPTY_EXPERIENCE_LIMITS), {
      uid: account.uid, ordinaryFarm: day, timeFarm: '', ranch: '', farmHelper: '', observedDays: { ordinaryFarm: day, timeFarm: day },
    });
  } finally {
    database.close();
  }
});

test('农场确认回包按原版动作分组，以目录售价计入金币或点券', () => {
  const ledger = new FarmDailyLedger({ identity: () => ({ uid: '300001', now }), catalog });
  const read = (action, data, params = {}) => ledger.observe(action, reply(data), params);
  read('GetMyFarm', { ecode: 0, user: { exp: 8000, money: 500, coupon: 300 } });
  read('ClearWeed', [{ code: 1, exp: 2, money: 6 }, { code: 0, exp: 200, money: 600 }]);
  read('Planting', { '0.code': 1, '0.exp': 3, '1.code': 0, '1.exp': 30 });
  read('Harvest', [{ code: 1, exp: 7, harvest: 3, status: { cId: 40 } }]);
  read('HarvestVIP', { ecode: 0, harvest: [{ exp: 8, status: { cropId: 41, output: 2 } }] });
  read('NCTimeHarvest', { ecode: 0, res: { tmpexp: 5, farmlandstatus: [{ a: 40, k: 2 }] } });
  read('Scrounge', [
    { code: 1, status: { cId: 40 }, harvest: 2 },
    { code: 1, status: { cId: 41 }, isTerm24Seed: 1, harvest: 9 },
    { code: 1, status: { cId: 40 }, poptype: 3, harvest: 4 },
  ]);
  read('FishHarvest', [{ code: 1, exp: 5, fid: 1, o: 2 }], { flag: 2, place: '' });
  read('FishHarvest', { code: 1, exp: 4, fid: 1, o: 20 }, { place: 1, flag: 0 });
  read('FishSteal', { code: 1, 'status.fid': 2, harvest: 3 });
  ledger.observe('Harvest', reply({ code: 1, exp: 5000 }, false), {});
  assert.deepEqual(ledger.snapshot(), {
    harvestExp: 32, helpExp: 2, harvestMoney: 37, otherMoney: 16, harvestCoupon: 22, otherCoupon: 21,
  });
});

test('农场日收益从本账号本地记录恢复，跨服务器午夜清零，产品按确认的生产回包入账', () => {
  let seconds = now;
  let uid = '300001';
  let stored;
  const context = {
    identity: () => ({ uid, now: seconds }), catalog,
    load: () => stored ?? { ...FARM_DAILY_TOTALS, uid: '', day: '' },
    save: (state) => { stored = { ...state }; },
  };
  const initial = new FarmDailyLedger(context);
  initial.observe('NCHiveHome', reply({ ecode: 0, level: 2 }), {});
  initial.observe('NCHiveHarvest', reply({ ecode: 0, add: 10 }), {});
  initial.observe('NCWorkHome', reply({ ecode: 0, workdata: { workRecipe: 12, num: 2 } }), { ownerId: uid });
  initial.observe('NCWorkHome', reply({ ecode: 0, workdata: { workRecipe: 12, num: 8 } }), { ownerId: '300002' });
  initial.observe('NCWorkHarvest', reply({ ecode: 0, add: 1 }), {});
  initial.observe('NCHelpWish', reply({ ecode: 0, gift: { type: 6, num: 4 } }), {});
  initial.observe('NCWorkPlant', reply({ ecode: 0 }), { recipe: 12, num: 2 });
  initial.observe('NCWorkHome', reply({ ecode: -109 }, false), { ownerId: uid });
  initial.observe('NCXTSaleNPC', reply({ ecode: 0, money: 13 }), { type: 1 });
  initial.observe('NCWorkHarvest', reply({ ecode: 0, add: 1 }), {});
  const restarted = new FarmDailyLedger(context);
  assert.deepEqual(restarted.snapshot(), {
    ...FARM_DAILY_TOTALS, harvestCoupon: 120, harvestMoney: 4,
  });
  uid = '300002';
  assert.deepEqual(restarted.snapshot(), FARM_DAILY_TOTALS);
  uid = '300001';
  seconds += 6 * 60;
  assert.deepEqual(restarted.snapshot(), FARM_DAILY_TOTALS);
  restarted.observe('PlantingVIP', reply({ ecode: 0, exp: 1 }), {});
  assert.equal(stored.day, '2027-02-01');
  assert.deepEqual(restarted.snapshot(), { ...FARM_DAILY_TOTALS, harvestExp: 1 });
});

test('节气、运输机和小摊收款根据各自原版奖励字段归入收获组', () => {
  let activity = false;
  const ledger = new FarmDailyLedger({
    identity: () => ({ uid: '300001', qq: '100001', now }), catalog,
    transportEventActive: () => activity,
  });
  const read = (action, data, params = {}) => ledger.observe(action, reply(data), params);
  const reward = (level, type, num) => ({ level, condition: [], reward: [{ type, num }] });
  read('NCOrderHome', { ecode: 0, level: 4, info: [reward(1, 6, 101), null, reward(3, 30, 37),
    null, null, null, null, reward(8, 39, 53)] });
  read('NCOrderCommit', { ecode: -1, times: 5 }, { level: 1 });
  read('NCOrderCommit', { ecode: 0, times: 5 }, { level: 1 });
  read('NCOrderCommit', { ecode: 0, times: 5 }, { level: 1 });
  activity = true;
  read('NCOrderCommit', { ecode: 0, times: 3 }, { level: 3 });
  read('NCOrderCommit', { ecode: 0, times: 2 }, { level: 8 });
  const task = { rewards: [{ type: 6, num: 21 }, { type: 39, num: 9 }, { type: 30, num: 100 }] };
  read('NCHBOrderHome', { ecode: 0, tasks: [null, task] });
  read('NCHBOrderRefresh', { ecode: 0, tasks: [task, null] }, { task: 2 });
  read('NCHBOrderCommit', { ecode: 0, tasks: [], rewards: [{ type: 6, num: 999 }] }, { task: 1 });
  read('NCHBOrderCommit', { ecode: 0 }, { task: 1 });

  const stall = (a, b) => ({ ecode: 0, shelf: [{ saleInfo: { saleMoneyType: a } }, { 'saleInfo.saleMoneyType': b }] });
  read('NCXTHome', stall(0, 1), { uin: '100001', from: 0 });
  read('NCXTHome', stall(1, 0), { uin: '100002', from: 0 });
  read('NCXTHarvest', { ecode: -3, add: 18 }, { shelf: 0 });
  read('NCXTHarvest', { ecode: 0, add: 18 }, { shelf: 0 });
  read('NCXTHarvest', { ecode: 0, add: 12 }, { shelf: 1 });
  assert.deepEqual(ledger.snapshot(), { ...FARM_DAILY_TOTALS, harvestExp: 122, harvestMoney: 170, harvestCoupon: 142 });
});

test('在途交单按提交时槽位记活动奖励，新首页的同号槽位保留给下一单', async () => {
  const ledger = new FarmDailyLedger({ identity: () => ({ uid: '300001', now }), catalog, transportEventActive: () => true });
  const oldHome = { ecode: 0, level: 4, info: [null, { level: 3, reward: [{ type: 39, num: 37 }] }] };
  const newHome = { ecode: 0, level: 2, info: [null, { level: 3, reward: [{ type: 6, num: 50 }] }] };
  const sent = Promise.withResolvers();
  const receipt = Promise.withResolvers();
  const observe = (data) => ledger.observe('NCOrderCommit', reply(data), { level: 2 });
  ledger.observe('NCOrderHome', reply(oldHome), {});
  const pending = withTransportCommitReward(oldHome, 2, async () => {
    sent.resolve();
    observe(await receipt.promise);
  });
  await sent.promise;
  ledger.observe('NCOrderHome', reply(newHome), {});
  receipt.resolve({ ecode: 0, times: '9007199254740993' });
  await pending;
  const expectedCoupon = (37n * 9007199254740993n + 11n).toString();
  assert.equal(ledger.snapshot().exact.harvestCoupon, expectedCoupon);
  assert.equal(ledger.snapshot().harvestMoney, 0);

  await withTransportCommitReward({ ...oldHome, info: [null, null] }, 2, async () => {
    observe({ ecode: 0, times: 7 });
  });
  assert.equal(ledger.snapshot().harvestMoney, 0);
  await withTransportCommitReward(newHome, 2, async () => {
    observe({ ecode: 0, errorType: 'timeOut', times: 7 });
    ledger.observe('NCOrderCommit', { ...reply({ ecode: 0, times: 7 }), httpStatus: 201 }, { level: 2 });
  });
  assert.equal(ledger.snapshot().harvestMoney, 0);
  observe({ ecode: 0, times: 2 });
  assert.equal(ledger.snapshot().harvestMoney, 105);
});
