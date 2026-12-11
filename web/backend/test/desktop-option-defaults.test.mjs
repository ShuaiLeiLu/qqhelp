import assert from 'node:assert/strict';
import { mkdtempSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { test } from 'node:test';
import { FARM_DEFAULTS, RANCH_DEFAULTS, RANCH_FEED_COINS_THEN_COUPONS, nativeOptionRangeError } from '../src/config.ts';
import { getAccount, loadAllOptions, openDb, saveOptions, saveWindowCloseOptions, upsertAccount } from '../src/db.ts';
import { restoreDesktopFarmOptions, restoreDesktopRanchOptions } from '../src/desktopOptionDefaults.ts';
import { runEnabledNativeSubsystems } from '../src/workers/nativeSubsystems.ts';

test('关闭时最小化兼容旧账号的两份设置，显式关闭同步两页，失败回滚', t => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-window-options-')));
  t.after(() => db.close());
  const { id } = upsertAccount('910099');
  saveOptions(id, 'ranch', { closeIsMin: true, helpScanMinutes: 42 });
  const previous = loadAllOptions(id);
  assert.equal(previous.farm.closeIsMin, true);
  assert.equal(previous.ranch.closeIsMin, true);
  saveWindowCloseOptions(id, previous.farm, previous.ranch, false);
  const saved = loadAllOptions(id);
  assert.equal(saved.farm.closeIsMin, false);
  assert.equal(saved.ranch.closeIsMin, false);
  assert.equal(saved.ranch.helpScanMinutes, 42);
  db.exec("CREATE TRIGGER reject_window_save BEFORE UPDATE ON settings WHEN OLD.section = 'ranch' BEGIN SELECT RAISE(ABORT, 'test rollback'); END");
  assert.throws(() => saveWindowCloseOptions(id, saved.farm, saved.ranch, true), /test rollback/);
  assert.deepEqual(loadAllOptions(id), saved);
});

test('首次入库保存原版初始化，旧账号读回、重新授权和其他账号各自隔离', async (t) => {
  const dir = mkdtempSync(join(tmpdir(), 'qqhelper-desktop-initial-options-'));
  let db = openDb(dir);
  t.after(() => db.close());
  const legacy = db.prepare('INSERT INTO accounts(qq) VALUES (?)').run('910002').lastInsertRowid;
  const legacyDefaults = loadAllOptions(Number(legacy)).farm;
  assert.equal(legacyDefaults.helpScanMinutes, 15);
  assert.equal(Object.keys(legacyDefaults.timeLandRules).length, 29);
  assert.equal(legacyDefaults.timeLandRules[19].primary, '节气种子');
  assert.equal(legacyDefaults.timeLandRules[20].primary, '订单缺少果实种子');
  assert.equal(legacyDefaults.timeLandRules[30], undefined);
  assert.equal(db.prepare("SELECT count(*) AS count FROM settings WHERE account_id = ?").get(legacy).count, 0);
  assert.equal(loadAllOptions(Number(legacy)).ranch.autoBuyFoodLow, 100);
  const legacyFarm = { helpScanMinutes: 42, qtAuto: false, mineAutoEnable: false, nativeAutoMigratedV2: false };
  const legacyRanch = { autoBuyFoodLow: 72, dreamlandEnable: false, autoBuyToyJb: true };
  saveOptions(Number(legacy), 'farm', legacyFarm);
  saveOptions(Number(legacy), 'ranch', legacyRanch);

  const fresh = upsertAccount('910001', '新账号', 1, '', '80000001');
  const { farm, ranch } = loadAllOptions(fresh.id);
  assert.deepEqual(legacyDefaults, farm);
  assert.deepEqual([farm.helpScanMinutes, farm.autoBad, farm.autoHiveUpgradeLevel, farm.qtAutoOrderLow], [15, false, 25, 4]);
  assert.deepEqual([farm.restDelay, farm.checkServerTime, farm.ncWhiteNoHelp, farm.workUntil], [true, true, true, false]);
  assert.deepEqual([farm.farmPlotRules[14].primary, farm.farmPlotRules[15].primary], ['节气种子', '订单缺少果实种子']);
  assert.deepEqual([farm.timeLandRules[19].primary, farm.timeLandRules[20].primary], ['节气种子', '订单缺少果实种子']);
  assert.deepEqual([ranch.helpScanMinutes, ranch.autoBuyFoodLow, ranch.autoBuy, ranch.restDelay], [15, 500, true, true]);
  assert.deepEqual([ranch.woSelect, ranch.peSelect, ranch.autoBuyToyJb, ranch.autoBuyToyJz, ranch.workUntil, ranch.onlyOneTime],
    ['bagFirst', 'bagFirst', false, false, false, true]);
  assert.deepEqual([ranch.mcStealHelpProduce, ranch.mcAutoLuckyBag, ranch.mcFamilyEnable, ranch.dreamlandEnable,
    ranch.spriteGoldTree, ranch.spriteLordDailyGift], Array(6).fill(false));
  const moduleLogs = [];
  assert.equal(await runEnabledNativeSubsystems({ ranch, farm, log: (...entry) => moduleLogs.push(entry) },
    domain => domain === 'ranch'), true);
  assert.deepEqual(moduleLogs, []);

  saveOptions(fresh.id, 'farm', { ...farm, qtAuto: false, helpScanMinutes: 37 });
  db.close();
  db = openDb(dir);
  assert.equal(upsertAccount('910001', '重新授权', 1, '', '80000001').id, fresh.id);
  const reloaded = loadAllOptions(fresh.id);
  assert.equal(reloaded.farm.qtAuto, false);
  assert.equal(reloaded.farm.helpScanMinutes, 37);
  assert.deepEqual(reloaded.ranch, ranch);

  assert.equal(upsertAccount('910002', '旧账号', 1, '', '80000002').id, Number(legacy));
  const old = loadAllOptions(Number(legacy));
  assert.deepEqual([old.farm.helpScanMinutes, old.farm.qtAuto, old.farm.mineAutoEnable, old.ranch.autoBuyFoodLow, old.ranch.dreamlandEnable],
    [42, false, false, 72, false]);
  assert.deepEqual(old.farm.timeLandRules, {});
  const saved = (section) => JSON.parse(db.prepare('SELECT value FROM settings WHERE account_id = ? AND section = ?').get(legacy, section).value);
  assert.deepEqual(saved('farm'), legacyFarm);
  assert.deepEqual(saved('ranch'), legacyRanch);
});

test('一侧首次设置写入失败时回滚账号和另一侧设置，重试后完整入库', (t) => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-desktop-initial-rollback-')));
  t.after(() => db.close());
  db.exec(`CREATE TRIGGER reject_ranch_options BEFORE INSERT ON settings
    WHEN NEW.section = 'ranch' BEGIN SELECT RAISE(ABORT, '测试写入失败'); END`);
  assert.throws(() => upsertAccount('910003'), /测试写入失败/);
  assert.equal(getAccount('910003'), undefined);
  assert.equal(db.prepare('SELECT count(*) AS total FROM settings').get().total, 0);
  db.exec('DROP TRIGGER reject_ranch_options');
  const account = upsertAccount('910003');
  assert.equal(loadAllOptions(account.id).ranch.helpScanMinutes, 15);
  assert.equal(loadAllOptions(account.id).farm.helpScanMinutes, 15);
});

test('农场还原更新原版写入的设置和两组逐地规则，保留原表未写入的字段', () => {
  const oldPlot = { enabled: false, primary: '列表打钩种子', primarySeedId: 3 };
  const previous = {
    ...FARM_DEFAULTS, noHarvest: true, noHarvestMinutes: 78, oneKeyPreset: '安全',
    closeLoginSign: true, autoBad: true, fuseMode: '只用已3星种子', fertilizeRule: 'speed', firstToolPriority: '2',
    restDelay: false, fishStockMode: '只下面打钩的鱼苗', fishStockId: 101, workStockTarget: 7, autoDown5Floor: 9,
    qtAutoOrder: false, qtAutoOrderLow: 2, qtExchangeItems: ['蓝晶石', '高级零件'],
    qtExtensionAuto: true, qtShipIds: '3,7', autoSaleFruitIds: '1002',
    timeLandRules: { 1: oldPlot, 30: oldPlot, 31: oldPlot }, farmPlotRules: { 2: oldPlot, V1: oldPlot },
  };
  const restored = restoreDesktopFarmOptions(previous);
  assert.equal(restored.noHarvest, true);
  assert.equal(restored.noHarvestMinutes, 30);
  assert.equal(restored.oneKeyPreset, '安全');
  assert.equal(restored.closeLoginSign, true);
  assert.equal(restored.autoBad, false);
  assert.deepEqual([restored.restDelay, restored.fishStockMode, restored.fishStockId, restored.workStockTarget, restored.autoDown5Floor],
    [true, '只下面打钩的鱼苗', 102, 1, 999]);
  assert.equal(restored.firstToolPriority, '1');
  assert.equal(restored.fertilizeRule, 'everyStage');
  assert.equal(restoreDesktopFarmOptions({ ...previous, fertilizeRule: 'beforeHarvest' }).fertilizeRule, 'beforeHarvest');
  assert.equal(restored.fuseMode, '数量最多种子');
  assert.equal(restoreDesktopFarmOptions({ ...previous, fuseMode: '只下面打钩的种子' }).fuseMode, '只下面打钩的种子');
  assert.equal(restored.qtAutoOrder, true);
  assert.equal(restored.qtAutoOrderLow, 4);
  assert.deepEqual(restored.qtExchangeItems, ['蓝晶石', '高级零件', '初级零件', '中级零件', '超级零件']);
  assert.equal(restored.qtExtensionAuto, true);
  assert.equal(restored.qtShipIds, '3,7');
  assert.equal(restored.autoSaleFruitIds, '1002');
  assert.equal(Object.keys(restored.timeLandRules).length, 31);
  const season = { enabled: true, inheritPrevious: false, primary: '节气种子', primarySeedId: 0, fallback: '订单缺少果实种子', fallbackSeedId: 0 };
  assert.deepEqual(restored.timeLandRules[1], season);
  assert.deepEqual(restored.timeLandRules[19], season);
  assert.deepEqual(restored.timeLandRules[20], { ...season, primary: '订单缺少果实种子' });
  assert.deepEqual(restored.timeLandRules[30], oldPlot);
  assert.deepEqual(restored.timeLandRules[31], oldPlot);
  assert.deepEqual(restored.farmPlotRules[2], { ...oldPlot, enabled: true, primary: '节气种子' });
  assert.deepEqual(restored.farmPlotRules[14], { enabled: true, primary: '节气种子' });
  assert.deepEqual(restored.farmPlotRules[15], { enabled: true, primary: '订单缺少果实种子' });
  assert.deepEqual(restored.farmPlotRules.V1, oldPlot);
  assert.deepEqual(previous.timeLandRules[1], oldPlot);
  assert.deepEqual(restoreDesktopFarmOptions(restored), restored);
});

test('牧场还原重置补草、科研、飞鸟及检查间隔，保留原表之外的开关和名单', () => {
  const previous = {
    ...RANCH_DEFAULTS, autoBuy: false, autoBuyFoodLow: 85, autoSaleHigh: true, autoHighTool: true,
    autoCallFlyHelp: true, jzBuyTools: true, highFeedBuyMode: '点券购买饲料', woResearch: true, woResearchTarget: '1605',
    peResearch: true, peResearchTarget: '1100', woSelect: 'bag', woAnimalId: 111,
    peSelect: 'topExp', peAnimalId: 222, helpScanMinutes: 98, scanFriendDelayLow: 750,
    birdLevelUpRewards: ['金币'], mcCubSaleIds: '172', workUntilMinutes: 90,
  };
  const restored = restoreDesktopRanchOptions(previous);
  assert.equal(restored.autoBuy, true);
  assert.equal(restored.autoBuyFoodLow, 500);
  assert.equal(restored.woResearch, false);
  assert.equal(restored.woResearchTarget, '1100');
  assert.equal(restored.peResearch, false);
  assert.equal(restored.peResearchTarget, '1605');
  assert.equal(restored.woSelect, 'bag');
  assert.equal(restored.woAnimalId, 0);
  assert.equal(restored.peSelect, 'bagFirstTopExp');
  assert.equal(restored.peAnimalId, 0);
  assert.equal(restored.helpScanMinutes, 15);
  assert.equal(restored.scanFriendDelayLow, 750);
  assert.deepEqual(restored.birdLevelUpRewards, ['金钻', '金币', '经验', '精力', '点券', '奇遇币']);
  assert.equal(restored.mcCubSaleIds, '172');
  assert.equal(restored.workUntilMinutes, 90);
  assert.equal(restored.highFeedBuyMode, RANCH_FEED_COINS_THEN_COUPONS);
  assert.equal(restoreDesktopRanchOptions({ ...previous, highFeedBuyMode: '不购买' }).highFeedBuyMode, '金币购买饲料');
  for (const key of ['autoSaleHigh', 'autoHighTool', 'autoCallFlyHelp', 'jzBuyTools']) assert.equal(restored[key], true);
  assert.deepEqual(previous.birdLevelUpRewards, ['金币']);
  assert.deepEqual(restoreDesktopRanchOptions(restored), restored);
});

test('出售保留量的五位文本通过设置校验并在 SQLite 重开后原样返回', t => {
  const dir = mkdtempSync(join(tmpdir(), 'qqhelper-sale-reserve-'));
  let db = openDb(dir);
  t.after(() => db.close());
  const { id } = upsertAccount('910098');
  const before = loadAllOptions(id).farm;
  const patch = { autoSaleCropsKeep: '00012', autoSaleSeedsKeep: '00000' };
  assert.equal(nativeOptionRangeError('farm', patch, before), undefined);
  assert.ok(nativeOptionRangeError('farm', { autoSaleSeedsKeep: '000012' }, before));
  saveOptions(id, 'farm', { ...before, ...patch });
  db.close();
  db = openDb(dir);
  const restored = loadAllOptions(id).farm;
  assert.equal(restored.autoSaleCropsKeep, '00012');
  assert.equal(restored.autoSaleSeedsKeep, '00000');
});
