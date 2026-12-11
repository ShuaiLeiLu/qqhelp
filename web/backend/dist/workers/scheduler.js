import { createPasture } from '../shark/pasture/runtime.js';
/**
 * 单账号隔离工作器（参考鲨鱼 Next AccountActor 隔离语义）：
 *   - 状态机：空闲 / 工作中 / 休息中 / 监控中 / 罢工
 *   - 单账号定时循环完全独立，支持热更新授权凭据（applyAuth），不影响其余账号
 *   - 任一 CGI 检测到 authExpired 时，仅停本账号并触发 onAuthExpired 回调推送 SSE 事件
 */
import { AsyncLocalStorage } from 'node:async_hooks';
import { AutomaticWorkSuspended, extractServerTimeSec, isRetryableError, withAutomaticWork, withIndependentAutomaticWork } from '../qq/cgi.js';
import { RanchFamilySchedule } from '../shark/ranchFamily/host.js';
import { desktopDescendingLevels } from '../qq/gamedata.js';
import { ranchSpeciesCatalog } from '../qq/ranchSpeciesCatalog.js';
import { CROP_NAMES } from '../cropNames.js';
import { FARM_DEFAULTS, RANCH_DEFAULTS } from '../config.js';
import { friendInWhiteList } from '../friendLists.js';
import { claimRanchFarmWake, consumeRanchFriendObservation, getAccountById, getDb, loadOptions, loadRanchFriendObservations, ranchAnimalImportRevision, removeRanchFriendObservation, saveOptions, saveRanchFriendObservation, } from '../db.js';
import { FarmEngine, hasFarmLandDevelopment } from './farmEngine.js';
import { RanchEngine } from './ranchEngine.js';
import { RanchCanClock } from './modules/ranchCanClock.js';
import { DesktopSeedBagLocks, EMPTY_SEED_LOCKS } from './modules/seedBagLocks.js';
import { readFarmFruitRows, sellFarmFruitSelection } from './modules/farmFruitStorage.js';
import { desktopFarmSaleIds } from './modules/farmAutoSale.js';
import { EMPTY_FRIEND_TRIBUTE_COUNT, readFriendSeasonSeeds } from './modules/friendCrops.js';
import { readFishStorage, readFishStorageRows, sellFishStorage, withFishStorage } from './modules/fishStorage.js';
import { selectStorageRows, storageWriteStatus } from './modules/storageSelection.js';
import { ranchProductSaleIds, ranchStorageKey, readRanchStorage, ranchSaleCanContinue, ranchSaleError, ranchSaleStatus, sellRanchStorage, withRanchStorage } from './modules/ranchStorage.js';
import { RANCH_TRAINING_CUB, ranchAutomaticTrainingSerial, ranchTrainingHouse, readRanchDonation, runRanchTraining } from './modules/ranchTraining.js';
import { ranchStockCheckDue, ranchVipProfile } from './modules/ranchStock.js';
import { EMPTY_CUB_LOCKS, cubLockIds, ranchBagRows, ranchCubStock, readRanchCubs, sellRanchCubs, } from './modules/ranchCubBag.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchNonnegativeInt32, ranchOptionalInt32, ranchOptionalInt64, ranchRosterName, ranchTextIsZero } from './modules/ranchInventoryFields.js';
import { readMagicGuardSnapshots, washGuard } from './modules/guardWash.js';
import { HelperImmortals } from '../shark/farmHelperImmortals.js';
import { FarmHelperPanel } from '../shark/farmHelper/panel.js';
import { FarmHelperWork, EMPTY_HELPER_CACHE } from '../shark/farmHelper/host.js';
import { HelperGarden } from '../shark/farmHelperGarden.js';
import { runHelperFriends } from '../shark/farmHelperFriends.js';
import { farmHelperExpMode, farmHelperExpPlot, runFarmHelperExperience } from './modules/farmHelperExperience.js';
import { feedDesktopMagicGuards } from './modules/guardFeeding.js';
import { magicPoolPlantings } from './modules/magicPoolHarvest.js';
import { magicPoolEmptyLands, plantDesktopMagicPool } from './modules/magicPoolPlanting.js';
import { applyDesktopMagicGreen, magicPoolGreenTargets } from './modules/magicPoolGreen.js';
import { claimDesktopXuanyuan } from './modules/magicPoolXuanyuan.js';
import { runDesktopMagicArena } from './modules/magicPoolArena.js';
import { claimDesktopMagicHistory, claimDesktopMagicMissions, claimDesktopMagicVip } from './modules/magicPoolDaily.js';
import { runMagicPoolTreasureRound } from './modules/magicPoolL.js';
import { runMagicGoldActivity } from './modules/magicPoolGold.js';
import { EMPTY_GEM_VAULT_JOURNAL, runMagicGemVault, withMagicEquipment } from './modules/magicPoolGemVault.js';
import { sharkHostRestartAt } from '../shark/hostRestart.js';
import { runSharkStorageLock, storageLockPluginId } from '../shark/storageLock.js';
import { GUARD_PLUGIN_ID, reloadGuardWhenIdle, resetGuardSnapshot } from './modules/guardEquip.js';
import { gemPanelSnapshot, gemPanelTypes, nextGemRoundAt, setGemEmbedConfig, resetSharkGemSession, runGemSynthRound } from './modules/gemSynth.js';
import { getFamilyTechShowData, resetFamilyTechSession, resetFamilyTechStartupRetry, runFamilyTechPlugin } from './modules/familyTech.js';
import { EMPTY_ZXZ_EQUIPMENT } from './modules/magicPoolZxzEquipment.js';
import { EMPTY_ZXZ_STATE, runMagicZxz } from './modules/magicPoolZxz.js';
import { EMPTY_ZXZ_OUTFIT } from './modules/magicPoolZxzOutfits.js';
import { readZxzPanel, readZxzTeamConfig } from './modules/magicPoolZxzPanel.js';
import { EMPTY_FARM_BOARD_JOURNAL, runMagicFarmBoard } from './modules/magicPoolFarmBoard.js';
import { EMPTY_XINGJU_JOURNAL, runMagicXingju } from './modules/magicPoolXingju.js';
import { EMPTY_DRAGON_GATE_STATE, readDragonGateHelp, runMagicDragonGate } from './modules/magicPoolDragonGate.js';
import { openDesktopMagicLands, upgradeDesktopMagicLands } from './modules/magicPoolLandDevelopment.js';
import { isGrowing, ordinaryCropMaturesAt, readFarmWithOutput, vipMaturesAt } from './modules/farmOutput.js';
import { DesktopFarmFertilizer } from './modules/desktopFarmFertilizer.js';
import { farmTimeYardTreasures, farmTimeYardVisitors, nextTimeYardFavor, parseTimeYard, parseTimeYardStalls, parseTimeYardTasks, parseTimeYardTreasureInventory, pluginYardLists, pluginYardMetrics, pluginYardVisitorsSnapshot, readYardTreasure, sharkTimeYardTreasures, sharkTimeYardVisitors, timeYardBlocked, timeYardReply, timeYardWriteUnknown } from './modules/timeYard.js';
import { FarmFriendChat } from './modules/farmFriendChat.js';
import { farmFriendId, farmSmallHandStatus, nativeSmallHandFriends, parseFarmFriendRoster } from './modules/farmFriends.js';
import { parseRanchFriends, ranchFriendEnterLevel, ranchRosterId, ranchSmallHandPostAt, readRanchFriendHome, readRanchSmallHand } from './modules/ranchFriends.js';
import { EMPTY_RANCH_HELP_LIMITS, readRanchBadInfo } from './modules/ranchHelp.js';
import { RANCH_DAILY_TOTALS, ranchRevenue } from './modules/ranchDaily.js';
import { FARM_DAILY_TOTALS, farmDailySum, FarmDailyLedger } from './modules/farmDaily.js';
import { desktopFarmFamilyEnabled, desktopFarmFamilyPhase, runDesktopFarmFamily } from './modules/desktopFarmFamily.js';
import { buyDesktopFarmToolPacks, claimDesktopFarmTributeCoins, claimFarmBookSeriesRewards, farmFertilizerPrivilege, fillFarmMemberFertilizer, runFarmDailyForge, runFarmOverflowRewards } from './modules/desktopFarmDailyRewards.js';
import { FarmOperationFrequency } from './modules/farmOperationFrequency.js';
import { getsTimeLandBonus, timeMaturityDuration } from './modules/timePlanting.js';
import { RanchOperationFrequency } from './modules/ranchOperationFrequency.js';
import { RanchAtlas, ranchBookShareConfirmed, ranchHarvestBookShare } from './modules/ranchAtlas.js';
import { RanchTreasure } from './modules/ranchTreasure.js';
import { RanchTasks } from './modules/ranchTasks.js';
import { FarmTasks } from './modules/farmTasks.js';
import { isLegacyVipLand, runFarmVipDaily, workingVipLands } from './modules/farmVip.js';
import { runFarmLandMenu, scarifyMessages } from './modules/farmLandMenu.js';
import { runFarmWeeklyGift } from './modules/farmWeeklyGift.js';
import { runRanchGoldBook } from './modules/ranchGoldBook.js';
import { desktopRanchDay, ranchAnimalHungry, ranchAnimalListFields, ranchAnimalSerial, ranchHunterName, ranchOwnAnimals, ranchOwnAnimalStageDue, ranchPastureReadAt, ranchProductRecoveryMessage, ranchServerTimestampDay, rememberRanchStageReadTimes } from './modules/ranchProducts.js';
import { buyRanchGoldCans, ranchHighConfirmed, ranchHighManaged, ranchHighNeedsRefresh, ranchHighSlots, rememberRanchHighManagement } from './modules/ranchHighHall.js';
import { birdReplyOk, birdTreeNeedsRefresh, birdUpgradeQuote, readRanchBirdTree, runRanchBirdTree, upgradeRanchBird, } from './modules/ranchBirdTree.js';
import { ranchResearchCandidates, ranchResearchHouses, ranchResearchLevel, ranchResearchSlots, ranchUpgradedHouseLevels } from './modules/ranchResearch.js';
import { buyRanchSpriteToys, claimFreeRanchSprite } from './modules/ranchSpriteDaily.js';
import { ranchSpriteLeagueGiftIds, ranchSpritePotionTier, ranchSpriteSuccess, readRanchSpriteInventory } from './modules/ranchSpriteGarden.js';
import { workshopQuantities, workshopCouponBalance, workshopHomeData, workshopHomeLocked, workshopOwned, workshopRecipeRows, workshopRemainingTimes, workshopStockTarget } from './modules/workshop.js';
import { confirmedEssenceReply, essenceBlocked, essenceHasDueSlot, essencePickerRows, parseEssencePrices, parseEssenceSlots, runEssenceMenuAction, runNativeSeedEssence, } from './modules/seedEssence.js';
import { desktopHiveDue, desktopHiveTiming, hiveBoxes, hiveQuantity, hiveRecord, refreshDesktopHive, runDesktopHive } from './modules/hive.js';
import { confirmedStallWrite, stallAdvertisingWait, stallListingWait, stallWriteData } from './modules/xiaotanSales.js';
import { prepareStall } from './modules/xiaotanUpgrades.js';
import { stallPurchaseFruitRows } from './modules/xiaotan.js';
import { readTransportFruits, sortedTransportFruitInventory, transportCardCount, transportFruitInventory, transportHomeData, transportHomeReward, transportMenuOrder, transportOrderGoodsReady, transportWriteResult, transportReadStopped, transportRefreshCards, } from './modules/transportOrders.js';
import { confirmedExperienceWrite, DailyExperienceLimits, desktopEcode, experienceDay, experienceInteger, experienceReply, expToLevel, farmHomeLevel, ranchExperienceLevel } from './experience.js';
import { desktopFarmLandWork, farmDailyTrainingPlot, farmPlantingPlots, runDesktopFarmQuickAtlas } from './modules/desktopFarmPlanting.js';
import { NutrientTasks } from './modules/nutrientTasks.js';
import { claimFarmReturnGift, runMonthlySignin, runRanchSignin } from './modules/desktopSignin.js';
import { openDesktopLuckyBags } from './modules/desktopLuckyBags.js';
import { claimFarmAtlasActivityPack, FARM_ATLAS_ACTIVITY_PACKS, runFarmAssessment, runFarmMobileRewards, runRanchMobileRewards } from './modules/desktopLoginRewards.js';
import { desktopWishClockDue, runDesktopWishClock, runDesktopWishTree, wishBlessingGrowth, wishHomeData, wishHomeRejected } from './modules/wishTree.js';
import { desktopFishRows } from './modules/fishHarvest.js';
import { harvestDesktopFishSlot, openDesktopFishPool } from './modules/fishPool.js';
import { DesktopFishFeeding } from './modules/fishFood.js';
import { desktopFishStockChoices, readFishBag } from './modules/fishStock.js';
import { canMaintainMussel, desktopMusselReply, musselCouponBalance, musselFeedingDeadline, runDesktopMussel } from './modules/mussel.js';
import { canCoverDeepSeaOrder, deepSeaExperienceTarget, deepSeaFleetSnapshot, deepSeaReplyData, dispatchDesktopDeepSea, exchangeDesktopDeepSeaShop, nextDeepSeaDeparture, planDeepSeaOrders, planDeepSeaUpgrade, readDeepSeaOrders, syncDesktopDeepSea, timedDeepSeaArrivals, unlockDesktopDeepSea, upgradeDesktopDeepSea } from './modules/deepSea.js';
import { executeSeedMixPlan, parseSeedMixStock, planSeedMix, seedMixBookStars, seedMixCatalogRows, seedMixHistory } from './modules/seedMix.js';
import { buyFarmShopDecor, buyFarmShopStock, farmShopDecorRows, farmShopFishRows, farmShopPoolLevel, farmShopPrivileges, farmShopSeedRows, } from './modules/farmShop.js';
import { buyRanchShopAnimal, buyRanchShopDecor, ranchCubBalances, ranchShopAccount, ranchShopAnimalRows, ranchShopDecorRows } from './modules/ranchShop.js';
import { executeNativeModuleAction, fetchNativeModuleSnapshot, getAccountActivitiesSnapshot, runAccountActivities, runEnabledNativeSubsystems, } from './nativeSubsystems.js';
import { resolveSharkConfig, resolveStoredSharkRule, runSharkPlugin, } from '../shark/engine.js';
import { sharkPluginById } from '../shark/catalog.js';
import { SharkActivitySchedule } from '../shark/activitySchedule.js';
import { cachedTomatoConverterNames } from '../shark/activityHost.js';
import { flushActivityCache } from '../shark/activityCache.js';
import { organizeSharkLingbao, readSharkLingbaoPanel, runSharkLingbao } from './modules/lingbao.js';
import { isSharkSubmarineEnabled, resetSubmarineSession, runSharkSubmarine } from './modules/submarineAuto.js';
import { runSharkActivity } from './modules/activitiesSuite.js';
import { DreamArenaPlugin } from '../shark/dreamArena.js';
import { arenaAuthorized } from '../shark/dreamArenaPackage.js';
import { SharkTransportRunner } from '../shark/transport.js';
import { SharkSeedEssenceRunner } from '../shark/seedEssence.js';
import { SharkHiveRunner } from '../shark/hive.js';
import { createFarmPlugin, farmPluginGateEnabled } from '../shark/farmPlugin/runtime.js';
import { SharkFishRunner } from '../shark/fish.js';
import { emptyLandPlantCache, LandAuthorizationExpired, LandPlantSession } from '../shark/landPlant.js';
import { EMPTY_SHARK_TIME_FARM_STATE, SHARK_TIME_FARM_TICK_MS, SharkTimeFarmRunner } from '../shark/timeFarm.js';
import { SharkJieqiSkillRunner } from '../shark/jieqiSkills.js';
import { EMPTY_JIEQI_STEAL_STATE, SharkJieqiStealRunner } from '../shark/jieqiSteal.js';
import { EMPTY_FARM_HELPER_VIP_STATE, farmHelperVipRule, legacyFarmHelperVipRule, runFarmHelperVipRound, } from './modules/farmHelperVipLand.js';
const guardPlugin = sharkPluginById(GUARD_PLUGIN_ID);
const gemPlugin = sharkPluginById('宝石合成[佚名]@1.1.0');
const sharkFamilyTech = sharkPluginById('家族科技升级');
const landPlantPlugin = sharkPluginById('农场土地种植[戒]@1.6.3');
const submarinePlugin = sharkPluginById('潜艇自动化[柠檬]@1.0.8');
const familyMissionPlugin = sharkPluginById('牧场家族任务与商店[朝暮夕阳]@6.5');
const pasturePlugin = sharkPluginById('牧•功能[番茄]@0.0.1');
const sharkTimeFarmPlugin = sharkPluginById('农•时光[番茄]@0.0.1');
const sharkLingbaoPlugin = sharkPluginById('灵宝自动处理[王叔]@1.6.1');
const sharkFarmHelperPlugin = sharkPluginById('农场助手[毛巴马]@0.7.5');
const farmFunctionsPlugin = sharkPluginById('农•功能[番茄]@0.0.1');
const sharkActivityPlugins = ['农•活动[番茄]@0.0.1', '活动[戒]@2.7.1'].map(id => sharkPluginById(id));
const sharkArenaPlugin = sharkPluginById('梦幻竞技场[戒]@1.3.2');
function arenaInstance(plugin = new DreamArenaPlugin()) {
    return { plugin, restartAt: 0, pending: 0, retiring: false };
}
/** 解析普通农地（bitmap / bitmap2 / vip）与时光农地（bitmap 2^n 位掩码）土地颜色与等级 */
function resolveFarmLandMeta(l, isTimeLand = false, separateVipSlots = false) {
    const n = (v) => { const x = Number(v); return Number.isFinite(x) ? x : 0; };
    const bitmap = n(l.bitmap);
    const bitmap2 = n(l.bitmap2);
    if (isTimeLand) {
        // 现网实测：时光农场 bitmap 为 2^n 位掩码（0=普通, 1=1级, 2=2级, 4=3级, 8=4级）
        const bm = bitmap;
        if ((bm & 8) !== 0)
            return { bitmap, bitmap2, landTier: 4, landLabel: '4级时光地', landColor: 'gold' };
        if ((bm & 4) !== 0)
            return { bitmap, bitmap2, landTier: 3, landLabel: '3级时光地', landColor: 'purple' };
        if ((bm & 2) !== 0)
            return { bitmap, bitmap2, landTier: 2, landLabel: '2级时光地', landColor: 'blue' };
        if ((bm & 1) !== 0)
            return { bitmap, bitmap2, landTier: 1, landLabel: '1级时光地', landColor: 'red' };
        return { bitmap, bitmap2, landTier: 0, landLabel: '普通时光地', landColor: 'yellow' };
    }
    // 现网实测：普通农地 bitmap/bitmap2 为 2^n 位掩码（0黄/1红/2黑/4金/8紫晶/16蓝晶/32黑晶）
    if (isLegacyVipLand(l, separateVipSlots))
        return { bitmap, bitmap2, landTier: 7, landLabel: 'VIP土地', landColor: 'vip' };
    const bm = bitmap2;
    if ((bm & 32) !== 0)
        return { bitmap, bitmap2, landTier: 6, landLabel: '黑晶土地', landColor: 'blackgold' };
    if ((bm & 16) !== 0)
        return { bitmap, bitmap2, landTier: 5, landLabel: '蓝晶土地', landColor: 'blue' };
    if ((bm & 8) !== 0)
        return { bitmap, bitmap2, landTier: 4, landLabel: '紫晶土地', landColor: 'purple' };
    if ((bm & 4) !== 0)
        return { bitmap, bitmap2, landTier: 3, landLabel: '金土地', landColor: 'gold' };
    if ((bm & 2) !== 0)
        return { bitmap, bitmap2, landTier: 2, landLabel: '黑土地', landColor: 'black' };
    if ((bm & 1) !== 0)
        return { bitmap, bitmap2, landTier: 1, landLabel: '红土地', landColor: 'red' };
    return { bitmap, bitmap2, landTier: 0, landLabel: '普通黄土', landColor: 'yellow' };
}
const WORK_DOMAINS = ['farm', 'ranch'];
function readSmallHandFields(raw, ranch) {
    const readInteger = (value) => {
        const parsed = typeof value === 'string' && /^-?\d+$/.test(value) ? Number(value) : value;
        return typeof parsed === 'number' && Number.isSafeInteger(parsed) ? parsed : undefined;
    };
    // 0x6fe978 将土地/鱼塘时间与缓存的 UpdateTime 比较，并检查除草除虫和祝福标志。
    // 0x6a40e0 使用牧场 b/p/t 的时间戳比较缓存，并按服务器时间检查 g（赶产）。
    const times = ranch
        ? [['b', '便便状态时间'], ['p', '蚊子状态时间'], ['t', '产物状态时间']]
        : [['1', '土地更新时间'], ['6', '鱼塘更新时间'], ['7', '上供状态时间'], ['last', '最后状态时间']];
    const fields = [];
    for (const [key, label] of times) {
        const value = ranch ? Number(ranchInventoryInt64(raw[key])) : readInteger(raw[key]);
        if (value !== undefined && value > 0 && value <= 8.64e12) {
            fields.push({ label, kind: 'time', value });
        }
    }
    if (ranch) {
        const postAt = ranchSmallHandPostAt(raw.g);
        if (postAt !== undefined)
            fields.push({ label: '赶产倒计时', kind: 'countdown', value: postAt });
    }
    else {
        const helpFlag2 = readInteger(raw['2']);
        const helpFlag3 = readInteger(raw['3']);
        const needsHelp = helpFlag2 === 1 || helpFlag3 === 1;
        if (needsHelp || (helpFlag2 !== undefined && helpFlag3 !== undefined)) {
            fields.push({ label: '除草除虫', kind: 'flag', value: needsHelp });
        }
        const wish = readInteger(raw['12']);
        if (wish !== undefined)
            fields.push({ label: '祝福', kind: 'flag', value: wish === 1 });
    }
    return fields;
}
const STATE_TEXT = {
    idle: '空闲中',
    working: '工作中……',
    resting: '休息中……',
    monitoring: '监控中……',
    striking: '罢工(可能金币或点券不足)',
};
const BIRD_COINS_STOP = '派遣飞鸟失败(金币不足)';
const HIGH_FEED_STOP = '购买饲养大厅饲料失败';
export class AccountWorker {
    accountId;
    session;
    cgi;
    gamedata;
    logs;
    farm;
    ranch;
    global;
    ranchDaily;
    readFarmWeeklyGiftKey;
    onRanchExperience;
    experienceLimits;
    friendChat = new FarmFriendChat(() => this.session.loggedIn ? {
        qq: this.session.qq,
        nick: this.session.nickname || this.status.farm.userName || this.status.ranch.userName || this.session.qq,
        farmLevel: this.status.farm.level,
        ranchLevel: this.status.ranch.level,
        money: experienceInteger(this.lastRawFarm?.user?.money ?? this.lastRawFarm?.money)
            || this.status.ranch.money,
    } : undefined, () => this.farm.autoAcceptFriends);
    farmShopPurchaseBusy = false;
    farmDecorCatalog;
    ranchShopPurchaseRevision;
    status;
    timers = [];
    opCount = 0;
    lastAction = '';
    freqWindow = [];
    _freqWarns = 0;
    loopBusy = false;
    bigLoopBusy = false;
    pendingDomains = new Set();
    farmResourceBlock;
    farmRecoverySaleQueued = false;
    farmRecoverySaleRequest;
    farmFishRetry = new AsyncLocalStorage();
    ranchResourceBlock;
    ranchRecoverySaleQueued = false;
    ranchRecoverySaleRequest;
    ranchAutoSaleRequest;
    farmAutoSaleRequest;
    warehouseAutoSaleAt = 0;
    manualWork = {};
    phaseRevision = 0;
    restSmallHandRevision = 0;
    workPhase = {};
    manualRestEndsAt = null;
    suspendedAt = null;
    scheduledExit;
    deferredExitDomain;
    farmEngine;
    ranchEngine = new RanchEngine();
    farmFrequency;
    ranchFrequency;
    farmDaily;
    lastEarlyRanchReset = -Infinity;
    ranchRewardProfile;
    ranchLoginRewardUid = '';
    ranchLoginRequest;
    ranchFriendRosterReady = false;
    ranchHouseLevels;
    ranchSigninRewards = new Map();
    ranchHouseUpgradeWork = Promise.resolve(true);
    ranchAnimalWork = Promise.resolve();
    ranchMenuRevisions = {};
    get ranchAnimalMenuRevision() {
        const revision = this.ranchAuthRevision;
        return this.ranchMenuRevisions.train === revision || this.ranchMenuRevisions.donate === revision ? revision : undefined;
    }
    ranchTrainingProgress;
    ranchTrainingRunning;
    ranchEnterRequestId = 0;
    ranchEnterAppliedId = 0;
    ranchOwnTimerRequest;
    ranchCanClock = new RanchCanClock();
    queueTrainingCanTick;
    lastRanchServerTime;
    ranchHighTimerRequest;
    lastRanchHighTimerPoll = -Infinity;
    ranchBirdTimerRequest;
    lastRanchBirdTimerPoll = -Infinity;
    ranchBirdClockBlocked = false;
    ranchResourceRound = new AsyncLocalStorage();
    ranchBirdWork = Promise.resolve();
    ranchBirdRefresh;
    ranchAuthRevision = 0;
    ranchAtlas = new RanchAtlas();
    ranchCubStockNeedsRead = false;
    ranchProductStockNeedsRead = false;
    ranchStorageReceipts = new WeakMap();
    ranchTrainingPrices = new Map();
    ranchAtlasWork = Promise.resolve(true);
    ranchGoldBookWork;
    ranchGoldBookSnapshot;
    ranchLiveExp;
    ranchExperienceHomeRevision = 0;
    ranchCoins = 0n;
    ranchPurchaseCoinBalance;
    ranchYellowDiamond;
    ranchPurchaseFarmHome = null;
    ranchVitalsVersion = 0;
    ranchSpriteWork = Promise.resolve(true);
    ranchDailyClock;
    ranchTreasureClock;
    ranchTreasure = new RanchTreasure();
    ranchTasks = new RanchTasks();
    farmTasks = new FarmTasks();
    ranchDailyDay = '';
    ranchToyDueAt;
    pastureRunner;
    pastureRevision = 0;
    sharkTransport;
    sharkSeedEssence;
    sharkHive;
    farmPlugin;
    farmPluginRestartAt;
    farmPluginCalls = 0;
    farmPluginRevision = 0;
    sharkFish;
    sharkTimeFarm;
    lastRawFarm = null;
    farmCouponExchangeHome;
    transportOrderHome;
    transportOrderStock = {};
    learnedWorkshopRecipes;
    lastOwnFarmHomeAt = 0;
    farmHomeRequestId = 0;
    farmHomeAppliedId = 0;
    farmLoopActive = false;
    farmCycleActive = false;
    farmLandClockRequest;
    farmFertilizer = new DesktopFarmFertilizer();
    farmTrainingRequest;
    farmTrainingStoppedDay = '';
    farmExperienceResetRevision = 0;
    farmLandClockScan;
    farmLandClockWakeAt = 0;
    farmAtlasLastWrite;
    lastRawTimeLands = [];
    lastRawTimeTasks;
    lastRawTimeMoney;
    lastRawTimeHome;
    timeLandMenuRequest;
    timeLandMenuVersion = 0;
    timeFarmAvailable = false;
    timeLandNeedsRefresh = false;
    lastRawFish = [];
    lastFishHome;
    lastMusselHome;
    musselDeadline;
    musselFeedingPaused = false;
    fishTimerRequest;
    fishFeeding = new DesktopFishFeeding();
    lastRawHive = null;
    hiveTimerRequest;
    hiveClockDay = '';
    lastRawWish = null;
    wishQueue = Promise.resolve();
    wishClock = {};
    wishTimerRequest;
    lastRawStall = null;
    lastStallNpcPending = new Set();
    stallSaleRequest;
    stallAdRequest;
    lastDeepSeaHome;
    lastDeepSeaOreStock;
    lastDeepSeaOrders;
    deepSeaQueue = Promise.resolve();
    deepSeaArrivalRequest;
    deepSeaOrderRequest;
    deepSeaOrderRetryAt = 0;
    deepSeaUpgradeRetryAt = 0;
    deepSeaAttempts = new Map();
    deepSeaPaidRequested = false;
    deepSeaFuelTotal;
    lastRawEssence = null;
    essenceHistory;
    essenceHistoryReadAt = -Infinity;
    farmEssenceTimerRequest;
    lastFarmEssencePoll = -Infinity;
    lastRawEnter = null;
    lastRawHighAnimals = null;
    ranchHighReadConfirmed = false;
    ranchHighReadSequence = 0;
    lastRanchBirdTree;
    lastRawSpriteGarden = null;
    lastRawSpriteStock;
    ranchSpriteRefresh;
    ranchSpritePotionWork = Promise.resolve();
    guardOperation;
    magicPoolHomeQueue;
    magicPoolHomeReadId = 0;
    magicPoolHomeAppliedId = 0;
    magicCropNames;
    magicPoolHomeRetry;
    magicPoolRefineFruitSubmitted = false;
    magicPoolXuanyuanDaycount = 0;
    magicPoolFields = [];
    magicPoolHarvestAttempts = new Map();
    magicPoolHarvestRequest;
    magicPoolHarvestRetryAt = 0;
    magicPoolHome;
    magicPoolDeferredLandHomes;
    magicPoolPlantRequest;
    magicPoolPlantRetryAt = 0;
    magicPoolPlantBalance;
    magicPoolOpeningLands;
    magicPoolPlantRequiredCoupon;
    magicPoolPendingPlants = new Set();
    magicPoolPendingPurchases = new Set();
    magicPoolGreenAttempts = new Map();
    magicTowerHomeReadId = 0;
    magicTowerHomeAppliedId = 0;
    magicTowerRequest;
    magicTowerRoundRunning = false;
    magicTowerReturnTimer;
    magicTreasureSchedule = '';
    magicTreasureNextAt = 0;
    magicTreasurePending;
    magicTreasureRequest;
    timedMagicActivities = new Map();
    vipLandMenuRevision;
    ordinaryLandMenuRevision;
    helperImmortals = new HelperImmortals();
    helperGardenQueued = false;
    helperGardenTimer;
    helperPanel = new FarmHelperPanel();
    helperRule;
    helperRestartAt = 0;
    helperWork = new FarmHelperWork();
    helperQueued = new Set();
    helperGarden = new HelperGarden();
    farmHelperFriendWake = 0;
    farmHelperFriendBusy = false;
    farmHelperVipRevision = 0;
    farmHelperVipWriteRevision = 0;
    farmHelperVipWake = 0;
    farmHelperVipRunning = false;
    cachedFriends = [];
    cachedStorage = new Map();
    warehouseStartup = new Map();
    warehouseStartupEnabled = false;
    onAuthExpiredCb;
    friendListsProvider;
    sharkConfigProvider;
    onSharkRunResult;
    sharkTimeFarmRevision = 0;
    sharkTimeFarmWork = 0;
    landPlant;
    landPlantBusy = false;
    landPlantCallbackRunning = false;
    landPlantCallbacks = new Set();
    landPlantRevision = 0;
    landPlantDue = 0;
    landPlantRule;
    ranchFamilySchedule = new RanchFamilySchedule();
    ranchFamilyHost;
    ranchFamilyRevision = 0;
    submarineBusy = false;
    submarineRevision = 0;
    storageLockEpoch = 0;
    familyTechEpoch = 0;
    gemRoundBusy = false;
    gemRuleRevision = 0;
    guardEnabled;
    sharkRestartAt = new Map();
    lingbaoInFlight = 0;
    lingbaoRoundBusy = false;
    lingbaoHost;
    lingbaoPanelLocked = false;
    lingbaoRevision = Date.now();
    lingbaoReadRevision;
    lingbaoRuleEpoch = 0;
    activitySchedules = new Map();
    dreamArena = arenaInstance();
    arenaConfig;
    sharkJieqiSkills;
    sharkJieqiSteal;
    desktopJieqiHome;
    desktopJieqiRefresh;
    desktopFarmFamilyRefresh;
    farmBookSeriesRequest;
    farmTributePayoutRequest;
    desktopFarmFamilyRetries = { count: 0 };
    desktopFarmFamilyPhase;
    desktopFarmFamilyOptions;
    desktopFarmCalendar;
    desktopFarmDay = '';
    desktopNutrientRetry;
    desktopThursdayRefresh;
    nutrientTasks = new NutrientTasks();
    desktopNutrientsInitialized = false;
    desktopFarmEarlyResetTick;
    desktopJieqiWorkInitialized = false;
    desktopFarmDailyRequest;
    desktopOverflowRequest;
    desktopFarmLoginDaily;
    desktopFarmLoginFollowup;
    desktopFarmLoginQuiz;
    desktopLuckyBagRequests = new Map();
    seedBagWork = Promise.resolve();
    farmBagTools;
    farmSeedSalePrices;
    farmBagLitSeeds;
    fruitStorageWork = Promise.resolve();
    seedBagLocks;
    constructor(accountId, session, cgi, gamedata, logs, farm, ranch, global, onAuthExpired, friendListsProvider, sharkConfigProvider, onSharkRunResult, ranchDaily, readFarmWeeklyGiftKey, onRanchExperience, experienceLimits = new DailyExperienceLimits(), farmDaily, farmFriendObservations) {
        this.accountId = accountId;
        this.session = session;
        this.cgi = cgi;
        this.gamedata = gamedata;
        this.logs = logs;
        this.farm = farm;
        this.ranch = ranch;
        this.global = global;
        this.ranchDaily = ranchDaily;
        this.readFarmWeeklyGiftKey = readFarmWeeklyGiftKey;
        this.onRanchExperience = onRanchExperience;
        this.experienceLimits = experienceLimits;
        this.farmEngine = new FarmEngine(experienceLimits, farmFriendObservations);
        this.farmFrequency = new FarmOperationFrequency(experienceLimits);
        this.ranchFrequency = new RanchOperationFrequency(experienceLimits);
        this.farmDaily = farmDaily ?? new FarmDailyLedger({
            identity: () => ({ uid: this.session.uId || this.session.qq, qq: this.session.qq, now: this.farmNowSec() }),
            catalog: gamedata,
            transportEventActive: (now) => gamedata.transportRefreshEventActive(now),
        });
        this.onAuthExpiredCb = onAuthExpired;
        this.friendListsProvider = friendListsProvider;
        this.sharkConfigProvider = sharkConfigProvider;
        this.onSharkRunResult = onSharkRunResult;
        this.sharkTransport = new SharkTransportRunner({
            cgi, now: () => Math.floor(this.session.now() / 1000),
            log: (message) => this.log('farm', `[农·功能] ${message}`),
            noteAction: (label) => this.noteAction(label),
            loadCount: () => loadOptions(accountId, 'sharkTransport', { day: '', count: 0 }),
            saveCount: (value) => saveOptions(accountId, 'sharkTransport', value),
        });
        this.sharkSeedEssence = new SharkSeedEssenceRunner({
            cgi, now: () => Math.floor(this.session.now() / 1000),
            owner: () => ({ uid: this.session.uId || this.session.qq, qq: this.session.qq }),
            crops: () => this.gamedata.crops,
            log: (message) => this.log('farm', `[农·功能] ${message}`),
            noteAction: (label) => this.noteAction(label),
        });
        this.sharkHive = new SharkHiveRunner({
            cgi, gamedata, owner: () => this.session.uId || this.session.qq,
            now: () => Math.floor(this.session.now() / 1000),
            log: (message) => this.log('farm', `[农·功能] ${message}`),
            noteAction: (label) => this.noteAction(label),
        });
        this.sharkFish = new SharkFishRunner({
            cgi: this.cgi,
            gamedata: this.gamedata,
            owner: () => this.session.uId || this.session.qq,
            now: () => Math.floor(this.session.now() / 1000),
            log: (message) => this.log('farm', message),
            noteAction: (label) => this.noteAction(label),
        });
        this.sharkTimeFarm = new SharkTimeFarmRunner({
            cgi, now: () => this.farmNowSec(), owner: () => ({ qq: this.session.qq, uid: this.session.uId || this.session.qq }),
            isFarmVip: () => farmShopPrivileges(this.lastRawFarm, this.farmNowSec()).vipLevel > 0,
            cropGrowth: (id) => this.gamedata.crop(id)?.growthStageSeconds,
            readState: () => loadOptions(accountId, 'sharkTimeFarm', EMPTY_SHARK_TIME_FARM_STATE),
            saveState: (state) => saveOptions(accountId, 'sharkTimeFarm', state),
            onHome: (data) => this.hydrateTimeFarmHome(data, this.farmNowSec()),
            onHomeInvalidated: () => { this.timeLandNeedsRefresh = true; },
            onAction: (label) => { this.noteAction(label); this.log('farm', `[农·时光] ${label}`); },
            runYard: (rule, manual) => this.runYardMaintenance(sharkTimeYardTreasures(rule), sharkTimeYardVisitors(rule, this.farm), manual, false),
        });
        this.sharkJieqiSkills = new SharkJieqiSkillRunner({
            cgi, now: () => this.farmNowSec(), owner: () => ({ qq: this.session.qq, uid: this.session.uId || this.session.qq }),
            onAction: (label) => { this.noteAction(label); this.log('farm', `[农·时光] ${label}`); },
        });
        this.sharkJieqiSteal = new SharkJieqiStealRunner({
            cgi, now: () => this.farmNowSec(), owner: () => ({ qq: this.session.qq, uid: this.session.uId || this.session.qq }),
            readState: () => loadOptions(accountId, 'sharkJieqiSteal', EMPTY_JIEQI_STEAL_STATE),
            saveState: (state) => saveOptions(accountId, 'sharkJieqiSteal', state),
            onAction: (label) => { this.noteAction(label); this.log('farm', `[农·时光] ${label}`); },
        });
        this.cgi.setPacing(Boolean(global.enablePacing));
        this.status = {
            accountId, qq: session.qq, nickname: session.nickname,
            state: 'idle', stateText: STATE_TEXT.idle,
            loggedIn: session.loggedIn,
            authExpired: session.authExpired,
            authMode: session.authMode(),
            serverTime: session.now(),
            lastAction: '', opCount: 0, onlineSince: null, shutdownIn: null,
            workDomains: { farm: { state: 'idle', nextChangeAt: null }, ranch: { state: 'idle', nextChangeAt: null } },
            farm: {
                lands: [],
                timeLands: [],
                operationCount: 0,
                fish: { level: 0, pearl: 0, musselLevel: 0, musselState: '—', list: [] },
                hive: { level: 0, honey: 0, fwj: 0, freeCD: 0, payCD: 0, status: '—', bees: [] },
                wish: { level: 0, grow: 0, costStar: 0 },
                work: { level: 0, cdTool: 0, freeCd: 0, recipeCount: 0 },
                orders: [],
                essence: { num: 0, boxes: [], compose: [] },
                xiaotan: { level: 0, npcLevel: 0, shelves: [] },
                magicPool: { altarLevel: 0, towerLayer: 0, maxTowerLayer: 0, lands: [], heroes: [] },
                deepSea: { level: 0, coin: 0, oil: 0, submarines: [], orders: [] },
                todayExp: 0, todayMoney: 0, todayCoupon: 0, today: { ...FARM_DAILY_TOTALS },
                level: 0, userName: '', dogFood: 0, dog: '',
            },
            ranch: { animals: [], research: [], highAnimals: [], birds: [], sprites: [], friends: [], grass: 0, money: 0, serverTime: session.ranchNow?.() ?? session.now(),
                today: { ...RANCH_DAILY_TOTALS }, operationCount: 0, level: 0, userName: '', wage: 0, hunter: '', progress: '' },
        };
    }
    log(channel, text) {
        this.logs.push(this.accountId, channel, text);
    }
    /** 热更新本账号授权（参考鲨鱼 Next：正在运行直接应用新授权数据，不影响其他账号） */
    applyAuth(auth, meta) {
        this.session.applyAuth(auth, meta);
        this.clearRanchSession();
        this.status.qq = this.session.qq;
        this.status.nickname = this.session.nickname;
        this.status.loggedIn = true;
        this.status.authExpired = false;
        this.status.authMode = this.session.authMode();
        if (this.status.state === 'working') {
            this.log('system', `账号 ${this.session.qq} 正在运行，已直接应用新授权数据`);
        }
        else {
            this.log('system', `账号 ${this.session.qq} 授权数据已更新`);
        }
    }
    /** 单账号授权过期隔离处理：仅停本账号，广播 auth_expires 事件 */
    handleAuthExpired(reason = '账号授权已过期，请重新扫码授权') {
        const alreadyExpired = this.session.authExpired && !this.session.loggedIn;
        if (alreadyExpired && this.status.authExpired && !this.status.loggedIn)
            return;
        this.session.markExpired();
        this.clearRanchSession();
        this.endScheduledWork();
        this.status.state = 'idle';
        this.status.stateText = '授权已过期';
        this.status.loggedIn = false;
        this.status.authExpired = true;
        this.status.onlineSince = null;
        if (!alreadyExpired) {
            this.log('system', reason);
            try {
                this.onAuthExpiredCb?.(this.accountId, this.session.qq, reason);
            }
            catch { /* ignore */ }
        }
    }
    clearRanchSession() {
        delete this.status.restSmallHands;
        if (this.desktopFarmCalendar)
            clearInterval(this.desktopFarmCalendar);
        if (this.desktopNutrientRetry)
            clearTimeout(this.desktopNutrientRetry);
        if (this.desktopThursdayRefresh)
            clearTimeout(this.desktopThursdayRefresh);
        this.desktopFarmCalendar = undefined;
        this.desktopFarmDay = '';
        this.desktopNutrientsInitialized = false;
        this.desktopFarmEarlyResetTick = undefined;
        this.desktopJieqiHome = undefined;
        this.desktopJieqiRefresh = undefined;
        this.desktopFarmFamilyRefresh = undefined;
        this.farmBookSeriesRequest = undefined;
        this.farmTributePayoutRequest = undefined;
        this.desktopFarmFamilyRetries = { count: 0 };
        this.desktopFarmFamilyPhase = undefined;
        this.desktopFarmFamilyOptions = undefined;
        this.desktopJieqiWorkInitialized = false;
        this.desktopFarmDailyRequest = undefined;
        this.desktopOverflowRequest = undefined;
        this.desktopFarmLoginDaily = undefined;
        this.desktopFarmLoginFollowup = undefined;
        this.desktopFarmLoginQuiz = undefined;
        this.lastRawFarm = null;
        this.status.farm.lands = [];
        this.farmBagTools = undefined;
        this.farmSeedSalePrices = undefined;
        this.farmBagLitSeeds = undefined;
        this.status.farm.work = { level: 0, cdTool: 0, freeCd: 0, recipeCount: 0 };
        this.status.farm.orders = [];
        this.status.farm.transportCards = undefined;
        this.transportOrderHome = undefined;
        this.transportOrderStock = {};
        this.learnedWorkshopRecipes = undefined;
        this.farmEngine.orderDemand.reset();
        this.farmEngine.workshopStock.reset();
        this.cachedStorage.clear();
        this.warehouseStartup.clear();
        this.warehouseStartupEnabled = false;
        this.farmCouponExchangeHome = undefined;
        this.magicPoolFields = [];
        this.magicPoolHarvestAttempts.clear();
        this.magicPoolHarvestRequest = undefined;
        this.magicPoolHarvestRetryAt = 0;
        this.magicPoolHome = undefined;
        this.magicPoolDeferredLandHomes = undefined;
        this.magicPoolHomeQueue = undefined;
        this.cancelMagicPoolHomeRetry();
        this.magicPoolRefineFruitSubmitted = false;
        this.magicPoolXuanyuanDaycount = 0;
        delete this.status.farm.magicPool.arena;
        this.magicPoolPlantRequest = undefined;
        this.magicPoolPlantRetryAt = 0;
        this.magicPoolPlantBalance = undefined;
        this.magicPoolOpeningLands = undefined;
        this.magicPoolPlantRequiredCoupon = undefined;
        this.magicPoolPendingPlants = new Set();
        this.magicPoolPendingPurchases = new Set();
        this.magicPoolGreenAttempts = new Map();
        this.magicTowerRequest = undefined;
        this.magicTowerRoundRunning = false;
        if (this.magicTowerReturnTimer)
            clearTimeout(this.magicTowerReturnTimer);
        this.magicTowerReturnTimer = undefined;
        this.magicTreasureSchedule = '';
        this.magicTreasureNextAt = 0;
        this.magicTreasurePending = undefined;
        this.magicTreasureRequest = undefined;
        this.timedMagicActivities.clear();
        this.farmResourceBlock = undefined;
        this.farmRecoverySaleQueued = false;
        this.farmRecoverySaleRequest = undefined;
        this.ranchResourceBlock = undefined;
        this.ranchRecoverySaleQueued = false;
        this.ranchRecoverySaleRequest = undefined;
        this.ranchAutoSaleRequest = undefined;
        this.farmAutoSaleRequest = undefined;
        this.warehouseAutoSaleAt = 0;
        this.lastOwnFarmHomeAt = 0;
        this.farmLandClockScan = undefined;
        this.farmLandClockWakeAt = 0;
        this.farmAtlasLastWrite = undefined;
        this.farmFertilizer = new DesktopFarmFertilizer();
        delete this.status.farm.plantingStopReason;
        this.status.farm.lands = this.status.farm.lands.filter((land) => land.vipSlot === undefined);
        this.farmEngine.busyVipSlots.clear();
        this.farmEngine.resetPlantingWork();
        this.farmTrainingStoppedDay = '';
        this.farmEngine.waitingForPlantingSeason = false;
        this.desktopLuckyBagRequests.clear();
        this.farmEngine.jieqiOrders.invalidate();
        this.friendChat.reset();
        this.farmEngine.fishExtras.resetBook();
        this.farmEngine.resetStallSession();
        this.farmEngine.resetFriendSession();
        this.farmEngine.musselInventory = {};
        this.farmEngine.timeYard.reset();
        this.farmEngine.timeQuiz.reset();
        resetGuardSnapshot(this.cgi);
        resetSharkGemSession(this.cgi);
        this.sharkTimeFarm.reset();
        this.sharkJieqiSkills.resetClock();
        this.sharkJieqiSteal.invalidateScan();
        this.timeFarmAvailable = false;
        this.timeLandNeedsRefresh = false;
        this.timePanelYard = undefined;
        this.lastRawTimeLands = [];
        this.status.farm.timeLands = [];
        this.lastRawTimeTasks = undefined;
        this.lastRawTimeMoney = undefined;
        this.lastRawTimeHome = undefined;
        this.timeLandMenuRequest = undefined;
        this.timeLandMenuVersion++;
        this.cgi.resetCropWarehouse();
        this.farmEngine.hiveClock = {};
        this.lastRawHive = null;
        this.lastRawStall = null;
        this.lastStallNpcPending = new Set();
        this.stallSaleRequest = undefined;
        this.stallAdRequest = undefined;
        this.lastDeepSeaHome = undefined;
        this.lastDeepSeaOreStock = undefined;
        this.deepSeaArrivalRequest = undefined;
        this.lastDeepSeaOrders = undefined;
        this.deepSeaOrderRequest = undefined;
        this.deepSeaOrderRetryAt = 0;
        this.deepSeaUpgradeRetryAt = 0;
        this.status.farm.deepSea.orders = [];
        this.deepSeaAttempts.clear();
        this.deepSeaPaidRequested = false;
        this.status.farm.xiaotan = { level: 0, npcLevel: 0, shelves: [] };
        this.hiveTimerRequest = undefined;
        this.hiveClockDay = '';
        this.lastRawWish = null;
        this.wishTimerRequest = undefined;
        this.wishClock = {};
        this.status.farm.hive = { level: 0, honey: 0, fwj: 0, freeCD: 0, payCD: 0, status: '—', bees: [] };
        this.lastMusselHome = undefined;
        this.musselDeadline = undefined;
        this.musselFeedingPaused = false;
        this.fishTimerRequest = undefined;
        this.fishFeeding = new DesktopFishFeeding();
        this.lastRawFish = [];
        this.lastFishHome = undefined;
        this.lastRawEssence = null;
        this.essenceHistory = undefined;
        this.essenceHistoryReadAt = -Infinity;
        this.farmEssenceTimerRequest = undefined;
        this.lastFarmEssencePoll = -Infinity;
        this.farmHelperFriendWake = 0;
        this.helperGarden = new HelperGarden();
        this.helperImmortals = new HelperImmortals();
        this.helperWork = new FarmHelperWork();
        this.helperRule = undefined;
        this.helperRestartAt = 0;
        this.helperPanel = new FarmHelperPanel();
        this.farmHelperVipWake = 0;
        this.status.farm.essence = { num: 0, boxes: [], compose: [] };
        clearInterval(this.ranchDailyClock);
        this.ranchDailyClock = undefined;
        clearInterval(this.ranchTreasureClock);
        this.ranchTreasureClock = undefined;
        this.ranchTreasure = new RanchTreasure();
        this.ranchTasks = new RanchTasks();
        this.farmTasks = new FarmTasks();
        this.ranchDailyDay = '';
        this.ranchToyDueAt = undefined;
        this.lastEarlyRanchReset = -Infinity;
        this.ranchRewardProfile = undefined;
        this.lastRawHighAnimals = null;
        this.ranchHighReadConfirmed = false;
        this.status.ranch.highAnimals = [];
        this.ranchOwnTimerRequest = undefined;
        this.lastRanchServerTime = undefined;
        this.ranchHighTimerRequest = undefined;
        this.lastRanchHighTimerPoll = -Infinity;
        this.lastRanchBirdTree = undefined;
        this.status.ranch.birds = [];
        this.status.ranch.birdTree = undefined;
        this.status.ranch.goldDiamond = undefined;
        this.status.ranch.goldDiamondExact = undefined;
        this.status.ranch.wage = 0;
        this.status.ranch.hunter = '';
        this.ranchBirdTimerRequest = undefined;
        this.lastRanchBirdTimerPoll = -Infinity;
        this.ranchBirdClockBlocked = false;
        this.ranchBirdWork = Promise.resolve();
        this.ranchBirdRefresh = undefined;
        this.ranchLoginRewardUid = '';
        this.ranchLoginRequest = undefined;
        this.ranchFriendRosterReady = false;
        this.ranchSigninRewards.clear();
        this.ranchHouseUpgradeWork = Promise.resolve(true);
        this.ranchAuthRevision++;
        this.magicCropNames = undefined;
        this.pastureRunner = undefined;
        this.pastureRevision++;
        this.landPlantRule = undefined;
        this.landPlant = undefined;
        this.invalidateLandPlantCallbacks();
        this.ranchFamilyRevision++;
        this.ranchFamilyHost = undefined;
        this.guardEnabled = undefined;
        this.sharkRestartAt.clear();
        this.farmPluginRetryAt = 0;
        this.farmPluginRestartAt = undefined;
        this.farmPlugin = undefined;
        this.farmPluginRevision++;
        this.submarineRevision++;
        resetSubmarineSession(this.cgi);
        resetFamilyTechSession(this.cgi);
        this.resetLingbaoHost();
        this.activitySchedules.clear();
        this.dreamArena = arenaInstance();
        this.arenaConfig = undefined;
        this.farmEngine.smallHandJobs.reset();
        this.ranchEngine.smallHandJobs.reset();
        this.experienceLimits.reload();
        this.farmDaily.resetInputs();
        this.farmEngine.jieqiOrders.setSunBalance(undefined);
        this.farmEngine.jieqiClaims.resetClaims();
        this.status.farm.wallet = undefined;
        this.farmFrequency.reset();
        this.farmFrequency.clearTimeCropCatalog();
        this.ranchFrequency.reset();
        this.ranchTrainingProgress = undefined;
        this.ranchTrainingRunning = undefined;
        this.queueTrainingCanTick = undefined;
        this.lastRawEnter = null;
        this.ranchHouseLevels = undefined;
        this.status.ranch.userName = '';
        this.status.ranch.level = 0;
        this.status.ranch.grass = 0;
        this.status.ranch.progress = '';
        this.status.ranch.animals = [];
        this.status.ranch.animalRosterRevision = (this.status.ranch.animalRosterRevision ?? 0) + 1;
        this.status.ranch.research = [];
        this.status.ranch.researchRevision = (this.status.ranch.researchRevision ?? 0) + 1;
        this.cachedFriends = [];
        this.status.ranch.friends = [];
        this.status.ranch.friendRosterRevision = (this.status.ranch.friendRosterRevision ?? 0) + 1;
        this.ranchAtlas = new RanchAtlas();
        this.ranchCubStockNeedsRead = false;
        this.ranchProductStockNeedsRead = false;
        this.ranchStorageReceipts = new WeakMap();
        this.ranchTrainingPrices.clear();
        this.ranchGoldBookWork = undefined;
        this.ranchGoldBookSnapshot = undefined;
        this.ranchLiveExp = undefined;
        this.setRanchCoins(0n);
        this.ranchPurchaseCoinBalance = undefined;
        this.ranchYellowDiamond = undefined;
        this.ranchPurchaseFarmHome = null;
        this.status.ranch.experience = undefined;
        this.lastRawSpriteGarden = null;
        this.lastRawSpriteStock = undefined;
        this.status.ranch.spritePotions = undefined;
        this.status.ranch.sprites = [];
        this.ranchSpriteRefresh = undefined;
        this.ranchSpritePotionWork = Promise.resolve();
        this.ranchEngine.resetPastureSession();
        this.ranchCanClock = new RanchCanClock();
    }
    userAction(label, channel = 'farm') {
        this.noteAction(label);
        this.log(channel, label);
    }
    /** 执行已接入的 TMain 菜单动作 */
    async executePopupAction(label, channel = 'farm', payload = {}) {
        if (label === '领取免费礼物')
            return { ok: false, message: '当前版本的好友礼物领取入口已停用' };
        if (channel === 'ranch' && label.startsWith('收获'))
            return { ok: false, message: '牧场收获由牧场工作流程批量处理' };
        if (channel === 'ranch' && (label === '捐赠刷经验' || label === '捐赠')) {
            const serial = experienceInteger(payload.targetId ?? payload.index ?? payload.id);
            const cId = experienceInteger(payload.cId);
            const rawTime = payload.buyTime;
            const buyTime = Number.isSafeInteger(rawTime) || (typeof rawTime === 'string' && /^-?\d+$/.test(rawTime))
                ? ranchInventoryInt64(rawTime) : undefined;
            if (serial === undefined || serial < 0 || (payload.menu !== undefined && payload.menu !== 'PastureMenu')
                || (payload.cId !== undefined && (!cId || cId < 0)) || (rawTime !== undefined && !buyTime)) {
                return { ok: false, message: '请选择有效的牧场动物' };
            }
            return this.executeRanchAnimalMenu(serial, label === '捐赠刷经验', cId, buyTime);
        }
        if (channel === 'farm' && label === '重置经验上限检测开关') {
            if (!this.session.loggedIn || !this.lastRawFarm)
                return { ok: false, message: '请先登录农场' };
            this.experienceLimits.clear(experienceDay(this.farmNowSec()), 'ordinaryFarm', 'timeFarm');
            this.farmEngine.resetLimitDetection();
            this.farmTrainingStoppedDay = '';
            this.farmExperienceResetRevision++;
            return { ok: true, message: '已重置经验上限检测开关' };
        }
        if (channel === 'ranch' && label === '重置经验上限检测开关') {
            const uid = this.session.uId;
            if (!this.session.loggedIn || !uid)
                return { ok: false, message: '请先登录牧场' };
            this.ranchEngine.resetHelpDetection(this.ranchHelpContext(uid));
            this.ranchTrainingProgress = undefined;
            this.experienceLimits.clear(experienceDay(this.ranchNowSec()), 'ranch');
            return { ok: true, message: '已重置经验上限检测开关' };
        }
        const scene = channel === 'farm' ? '农场' : '牧场';
        if (channel !== 'system' && label === `处理${scene}频率警告`) {
            const frequency = channel === 'farm' ? this.farmFrequency : this.ranchFrequency;
            const warning = frequency.warning;
            if (!warning || payload.warningId !== warning.id || typeof payload.confirmed !== 'boolean') {
                return { ok: false, message: `${scene}频率警告已结束` };
            }
            if (payload.confirmed) {
                this.stop(channel);
                frequency.reset();
                return { ok: true, message: `已停止${scene}工作` };
            }
            frequency.dismissWarning();
            return { ok: true, message: `继续${scene}工作` };
        }
        if (label === '刷新合成列表' && payload.confirmed !== true) {
            return { ok: false, message: '刷新列表将消耗 200点券！' };
        }
        if (label === '赠送加工次数') {
            if (channel !== 'farm' || (payload.menu !== undefined && payload.menu !== 'WhiteMenu')) {
                return { ok: false, message: '请选择农场好友' };
            }
            const targets = Array.isArray(payload.targetIds) ? payload.targetIds : [payload.targetId ?? payload.index ?? payload.id];
            return this.giftWorkshopTimes(targets);
        }
        if (label === '给好友加满牧草') {
            if (channel !== 'ranch')
                return { ok: false, message: '请在牧场为好友加草' };
            const selected = (Array.isArray(payload.targetIds) ? payload.targetIds : [payload.targetId]).map(farmFriendId);
            if (!selected.length || selected.some((uid) => uid === undefined))
                return { ok: false, message: '缺少有效的好友 UID' };
            const targets = [...new Set(selected)];
            if (targets.length === 1)
                return this.fillFriendPasture(targets[0]);
            const revision = this.ranchAuthRevision;
            const actor = this.session.uId;
            let confirmed = 0;
            let failure = '';
            for (const uid of targets) {
                const result = await this.fillFriendPasture(uid);
                if (result.ok)
                    confirmed++;
                else
                    failure = result.message;
                if (!this.session.loggedIn || revision !== this.ranchAuthRevision || this.session.uId !== actor) {
                    failure = '账号授权已变更';
                    break;
                }
            }
            const outcome = `好友补草确认 ${confirmed}/${targets.length}`;
            return { ok: confirmed === targets.length, message: failure ? `${outcome} · ${failure}` : outcome };
        }
        this.userAction(label, channel);
        if (label === '检查小手列表' && (channel === 'farm' || channel === 'ranch')) {
            return this.checkSmallHandList(channel);
        }
        if (label === '刷新数据') {
            if (channel === 'ranch')
                this.resumeRanchResource();
            if (channel === 'ranch' && this.canWork('ranch'))
                await this.smallLoop(['ranch'], true);
            else if (channel === 'ranch')
                await this.refreshRanchData();
            else {
                const revision = this.ranchAuthRevision;
                const block = this.farmResourceBlock;
                const recovery = this.queueFarmRecoverySales();
                this.farmEngine.waitingForPlantingSeason = false;
                this.resumeHiveFeeding();
                const familyRequestId = this.farmHomeRequestId + 1;
                this.desktopFarmFamilyRetries.count = 0;
                const refreshed = await this.refreshFarmData(true);
                if (refreshed && !recovery && revision === this.ranchAuthRevision)
                    this.farmEngine.workshopUpgradeFundsBlocked = false;
                const resumed = !recovery && block && revision === this.ranchAuthRevision
                    && this.farmResourceBlock === block && this.resumeFarmResource();
                if (refreshed) {
                    await this.refreshDesktopJieqi(this.canWork('farm'));
                    await this.runDesktopFarmTributePayout((domain) => domain === 'farm'
                        && revision === this.ranchAuthRevision && this.session.loggedIn);
                    if (revision === this.ranchAuthRevision && this.familyRefreshHomeReady(familyRequestId)) {
                        await this.refreshDesktopFarmFamily('manual');
                    }
                    await this.runDesktopNutrientsWhileWorking();
                }
                if (resumed && revision === this.ranchAuthRevision && this.canWork('farm'))
                    void this.smallLoop(['farm'], true);
            }
            return { ok: true, message: `${label}完成` };
        }
        if (channel === 'farm' && (label === '开启鱼塘' || label.startsWith('捞取'))) {
            if (!this.session.loggedIn)
                return { ok: false, message: '账号未登录，请先扫码授权' };
            const uid = this.session.uId || String(this.lastRawFarm?.user?.uId ?? '');
            if (!uid)
                return { ok: false, message: '尚未同步自家鱼塘 UID' };
            const input = { cgi: this.cgi, uid, onHome: (pool) => this.hydrateFishPoolData(pool) };
            const result = label === '开启鱼塘' ? await openDesktopFishPool(input) : await harvestDesktopFishSlot(input, experienceInteger(payload.targetId) ?? -1, experienceInteger(payload.expectedFid));
            if (result.stopped?.authExpired)
                this.handleAuthExpired(result.stopped.message);
            this.log(channel, `${label} → ${result.message}`);
            return { ok: result.ok, message: result.message };
        }
        if (channel === 'farm' && (label === '洗练到任意一项为0' || label === '把所有项都洗到0')) {
            if (!this.session.loggedIn)
                return { ok: false, message: '账号未登录，请先扫码授权' };
            if (this.magicPoolHarvestRequest)
                return { ok: false, message: '本账号正在收获魔法地块' };
            if (this.magicPoolPlantRequest)
                return { ok: false, message: '本账号正在播种魔法地块' };
            if (this.magicTowerRoundRunning)
                return { ok: false, message: '本账号正在处理通天塔守卫' };
            if (this.guardOperation)
                return { ok: false, message: ({
                        feeding: '本账号正在喂养守卫', washing: '本账号正在洗练守卫', arena: '本账号正在处理魔法竞技场',
                    })[this.guardOperation] };
            this.guardOperation = 'washing';
            try {
                const index = Number(payload.targetId ?? payload.index ?? payload.id ?? 0);
                const heroId = payload.heroId === undefined ? undefined : Number(payload.heroId);
                const heroRow = payload.heroRow === undefined ? undefined : Number(payload.heroRow);
                const mode = label === '把所有项都洗到0' ? 'all' : 'any';
                const options = this.farm;
                const allowed = this.workGate();
                const revision = this.ranchAuthRevision;
                const active = () => revision === this.ranchAuthRevision && this.session.loggedIn;
                const result = await washGuard({
                    cgi: this.cgi,
                    active,
                    heroName: id => this.gamedata.magicHeroName?.(id) ?? '',
                    cropType: (id) => this.gamedata.magicCrop(id)?.type,
                    cachedShow: () => this.magicPoolHome?.show,
                    readHome: async () => {
                        if (!active())
                            return;
                        const read = await this.readMagicPoolHome(() => allowed('farm') && this.farm === options && options.autoMagicPool);
                        if (!read || !active())
                            return;
                        const home = experienceReply(read.reply);
                        if (home)
                            this.hydrateMagicPoolHome(home, read.readId, undefined, true);
                        return read.reply;
                    },
                    updateHeroes: (heroes) => { this.status.farm.magicPool.heroes = heroes; },
                    onAuthExpired: (reason) => this.handleAuthExpired(reason),
                    log: (message) => this.log('farm', message),
                }, index, heroId, mode, heroRow);
                this.log('farm', `${label} → ${result.message}`);
                return result;
            }
            finally {
                this.guardOperation = undefined;
            }
        }
        if (label.startsWith('使用精灵药水')) {
            if (channel !== 'ranch')
                return { ok: false, message: '请在牧场精灵花园选择要使用药水的精灵' };
            const size = experienceInteger(label.match(/^使用精灵药水×(10|100|200|500)$/)?.[1]);
            if (!size)
                return { ok: false, message: '请选择有效的精灵药水用量' };
            return this.useRanchSpritePotion(experienceInteger(payload.targetId), size === 100 ? 200 : size);
        }
        if (label === '合成' || label === '刷新合成列表') {
            if (channel !== 'farm' || !this.session.loggedIn)
                return { ok: false, message: '请登录农场后操作种子精华' };
            const cid = experienceInteger(payload.targetId ?? payload.index ?? payload.id);
            const expectedPrice = experienceInteger(payload.expectedPrice);
            if (label === '合成' && (!cid || cid < 0 || (payload.expectedPrice !== undefined && expectedPrice === undefined))) {
                return { ok: false, message: '请选择合成列表中的种子' };
            }
            const revision = this.ranchAuthRevision;
            const active = () => this.session.loggedIn && revision === this.ranchAuthRevision;
            const result = await runEssenceMenuAction({
                active, cropName: id => this.gamedata.crop(id)?.name ?? CROP_NAMES[String(id)],
                cgi: this.cgi,
                onHome: (data) => this.hydrateEssenceData(data),
                couponBalance: async () => {
                    if (!this.session.loggedIn)
                        return;
                    if (this.status.farm.essence.couponBalance !== undefined)
                        return this.status.farm.essence.couponBalance;
                    const reply = await this.cgi.getFarmIndex();
                    if (!active())
                        return;
                    if (reply.authExpired)
                        this.handleAuthExpired(reply.message);
                    if (reply.ok && !essenceBlocked(reply))
                        this.hydrateFarmData(reply.data);
                    return this.status.farm.essence.couponBalance;
                },
            }, label === '合成' && cid ? { kind: 'exchange', cid, expectedPrice } : { kind: 'refresh' });
            if (!active())
                return { ok: false, message: '农场授权已变更，请重新打开种子精华菜单' };
            if (result.stopped?.authExpired)
                this.handleAuthExpired(result.stopped.message);
            this.log('farm', result.message);
            return { ok: result.ok, message: result.message };
        }
        if (label === '刷新订单' && channel === 'farm' && payload.menu === 'QTOrderMenu') {
            return this.refreshDeepSeaOrder(experienceInteger(payload.targetId ?? payload.index ?? payload.id) ?? 0);
        }
        if (label === '提交订单' || label === '刷新订单' || label === '使用刷新卡') {
            const index = experienceInteger(payload.targetId ?? payload.index ?? payload.id ?? payload.place);
            if (channel !== 'farm' || (payload.menu !== undefined && payload.menu !== 'OrderMenu') || index === undefined || index < 1
                || (payload.expectedOrder !== undefined && typeof payload.expectedOrder !== 'string')) {
                return { ok: false, message: '请选择运输机订单' };
            }
            return this.executeTransportOrderMenu(label, index, payload.expectedOrder);
        }
        if (channel === 'farm' && payload.timeLand === true) {
            const landId = experienceInteger(payload.targetId);
            if (payload.menu !== 'FarmMenu' || label !== '翻地' || landId === undefined || landId <= 0 || payload.vipSlot !== undefined) {
                return { ok: false, message: '请选择有效的时光地块翻地操作' };
            }
            return this.executeTimeLandMenu(landId);
        }
        if (channel === 'farm' && payload.menu === 'FarmMenu' && payload.vipSlot !== undefined) {
            const slot = experienceInteger(payload.vipSlot);
            if ((label !== '翻地' && label !== '翻地刷经验') || !slot || slot < 1 || experienceInteger(payload.targetId) !== slot) {
                return { ok: false, message: '请选择有效的 VIP 地块操作' };
            }
            return this.executeFarmLandMenu(slot, label === '翻地刷经验', true);
        }
        if (channel === 'farm' && (label === '翻地' || label === '翻地刷经验')) {
            const place = experienceInteger(payload.targetId ?? payload.index ?? payload.id ?? payload.place);
            if (place === undefined || place < 0 || (payload.menu !== undefined && payload.menu !== 'FarmMenu')) {
                return { ok: false, message: '请选择有效的普通菜地' };
            }
            return this.executeFarmLandMenu(place, label === '翻地刷经验', false);
        }
        if (!this.session.loggedIn) {
            return { ok: true, message: `已记录动作：${label}（未登录）` };
        }
        const uId = this.session.uId || this.session.qq;
        const targetId = Number(payload.targetId ?? payload.index ?? payload.id ?? payload.place ?? 0);
        let r = null;
        if (label.startsWith('翻地')) {
            r = await this.cgi.farmScarify(targetId, uId, 7);
        }
        else if (label.startsWith('收获')) {
            if (channel === 'farm' && payload.menu === 'FarmMenu') {
                const revision = this.ranchAuthRevision;
                if (this.ordinaryLandMenuRevision === revision)
                    return { ok: false, message: '本账号正在操作普通菜地' };
                r = await this.farmEngine.withOrdinaryLands(() => revision === this.ranchAuthRevision && this.session.loggedIn
                    && this.ordinaryLandMenuRevision !== revision ? this.cgi.farmHarvest(targetId, uId) : Promise.resolve(null));
                if (!r)
                    return { ok: false, message: '菜地操作状态已变化' };
            }
            else
                r = await this.cgi.farmHarvest(targetId, uId);
        }
        else if (label === '打广告' || label === '下架') {
            const revision = this.ranchAuthRevision;
            return this.farmEngine.withStall(async () => {
                const sameSession = () => this.session.loggedIn && this.ranchAuthRevision === revision;
                if (!sameSession())
                    return { ok: false, message: '账号会话已变化，请刷新小摊' };
                const stall = this.status.farm.xiaotan;
                const shelf = stall.shelves.find(({ idx }) => idx === targetId && Number.isSafeInteger(idx) && idx > 0);
                const expectedItem = experienceInteger(payload.itemId);
                if (!shelf || shelf.status !== '在售' || (expectedItem !== undefined && expectedItem !== shelf.itemId)) {
                    return { ok: false, message: '请刷新小摊并选择当前在售商品' };
                }
                const now = this.farmNowSec();
                if (label === '打广告' && ((shelf.adReadyAt !== undefined && now <= shelf.adReadyAt) || stall.shelves.some((entry) => entry.status === '在售' && entry.adUntil !== undefined && entry.adUntil >= now))) {
                    return { ok: false, message: '小摊还有广告生效，或该货架的广告冷却尚未结束' };
                }
                const reply = await this.cgi.callNCOnce(label === '打广告' ? 'NCXTADGoods' : 'NCXTOffGoods', { shelf: targetId - 1 });
                if (!sameSession())
                    return { ok: false, message: '账号会话已变化，请刷新小摊' };
                if (!this.checkStallReply(reply, revision))
                    return { ok: false, message: reply.message };
                const ok = confirmedStallWrite(reply);
                if (!ok && label === '打广告')
                    this.markStallShelfUnavailable(targetId - 1);
                const npcPending = new Set();
                const refresh = () => this.maintainStallHome(revision, () => this.canWork('farm'), npcPending).catch(() => undefined);
                // 0x71ca95 and 0x71d07e refresh on rejection, before the menu refreshes again.
                const failureHome = !ok && stallWriteData(reply) ? await refresh() : undefined;
                const data = failureHome !== false && sameSession() ? await refresh() : failureHome;
                if (!sameSession())
                    return { ok: false, message: '账号会话已变化，请刷新小摊' };
                if (!data)
                    this.lastRawStall = null;
                if (!data)
                    this.log('farm', '小摊操作后未完成首页同步');
                const message = reply.ok ? (ok ? `${label}成功` : '小摊操作结果未确认') : reply.message;
                this.log(channel, `${label} → ${message}`);
                return { ok, message: ok && !data ? `${message}，小摊状态未同步` : message };
            });
        }
        else if (label === '升级飞鸟') {
            const slot = experienceInteger(payload.birdSlot);
            if (payload.birdSlot !== undefined && (slot === undefined || slot < 1)) {
                return { ok: false, message: '请刷新大树后选择飞鸟栏位' };
            }
            return this.upgradeSelectedRanchBird(targetId, slot);
        }
        else if (label === '年费黄钻|VIP领满化肥') {
            return this.runDesktopFarmMemberFertilizer(true);
        }
        else if (label === '召回潜艇') {
            r = await this.cgi.callNC('NCQTCallBack', { index: targetId });
        }
        else if (label === '刷新燃油') {
            r = await this.cgi.callNC('NCQTOilRef', {});
        }
        else if (label === '升级大树') {
            return this.upgradeSelectedRanchTree();
        }
        else if (label === '加好友') {
            return this.inviteFarmFriend(payload.targetId ?? payload.index ?? payload.id ?? payload.place);
        }
        else if (label === '删好友') {
            const friendQq = farmFriendId(payload.targetId ?? payload.index ?? payload.id ?? payload.place);
            if (!friendQq)
                return { ok: false, message: '缺少有效的好友 QQ 号' };
            r = await this.cgi.callNC('NCDelFri', { fuin: friendQq });
        }
        if (r) {
            if (r.authExpired) {
                this.handleAuthExpired(r.message);
                return { ok: false, message: r.message };
            }
            this.log(channel, `${label} → ${r.message}`);
            return { ok: r.ok, message: r.message };
        }
        return { ok: true, message: `${label}已执行` };
    }
    async giftWorkshopTimes(values) {
        const { uId, qq } = this.session;
        const revision = this.ranchAuthRevision;
        const active = () => this.session.loggedIn && this.session.uId === uId && revision === this.ranchAuthRevision;
        if (!active() || !uId)
            return { ok: false, message: '请先登录农场' };
        const selected = [...new Set(values.map(farmFriendId))];
        if (!selected.length || selected.some((target) => !target || target === qq)) {
            return { ok: false, message: '请选择其他农场好友' };
        }
        let roster = this.farmEngine.currentFarmFriends(uId);
        if (selected.some((target) => !roster.some((friend) => friend.qq === target))) {
            const reply = await this.cgi.getFarmFriendList();
            if (!active())
                return { ok: false, message: '账号授权已变更' };
            if (reply.authExpired)
                this.handleAuthExpired(reply.message);
            if (!reply.ok || reply.authExpired || reply.banUntil || reply.freqCooldownUntil || !Array.isArray(reply.data)) {
                return { ok: false, message: reply.message || '农场好友名单未能读取' };
            }
            roster = parseFarmFriendRoster(reply.data, uId, qq);
        }
        const byQq = new Map(roster.map((friend) => [friend.qq, friend]));
        const targets = selected.map((target) => target && byQq.get(target));
        if (targets.some((friend) => !friend))
            return { ok: false, message: '选中的 QQ 号不在农场好友名单中' };
        let confirmed = 0;
        let failure = '';
        // WhiteMenu N32 (0x76d1cb) calls 0xeb separately for every selected row.
        for (const friend of targets) {
            if (!friend || !active())
                break;
            const reply = await this.cgi.callNCOnce('NCWorkSendTimes', { uins: friend.qq });
            if (!active())
                break;
            if (reply.authExpired)
                this.handleAuthExpired(reply.message);
            if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil) {
                failure = reply.message;
                break;
            }
            if (reply.ok && ranchTextIsZero(reply.data?.ecode)) {
                confirmed++;
                this.log('farm', `赠送 [${friend.nick}] 加工次数成功`);
            }
            else {
                failure = reply.ok ? '服务端未确认赠送成功' : reply.message;
            }
        }
        const outcome = `确认赠送加工次数 ${confirmed}/${targets.length}`;
        if (!active() && !failure)
            failure = '账号授权已变更';
        return { ok: confirmed === targets.length, message: failure ? `${outcome} · ${failure}` : outcome };
    }
    async inviteFarmFriend(value) {
        const target = farmFriendId(value);
        if (!target || target === this.session.qq)
            return { ok: false, message: '请选择其他农场好友' };
        const revision = this.ranchAuthRevision;
        if (!this.session.loggedIn)
            return { ok: false, message: '账号授权已变更' };
        const roster = this.farmEngine.currentFarmFriends(this.session.uId);
        if (roster.length >= 1500) {
            const message = '好友达到腾讯规定最大数量1500个，无法再添加好友';
            this.log('farm', message);
            return { ok: false, message };
        }
        const reply = await this.cgi.callNCOnce('NCAddFri', { fuin: target });
        if (revision !== this.ranchAuthRevision)
            return { ok: false, message: '账号授权已变更' };
        if (reply.authExpired)
            this.handleAuthExpired(reply.message);
        const code = reply.data?.ecode;
        if (!reply.ok || reply.authExpired || reply.banUntil || reply.freqCooldownUntil || (code !== 0 && code !== '0')) {
            return { ok: false, message: reply.message && reply.message !== 'ok' ? reply.message : '服务端未确认好友邀请' };
        }
        const message = `发送添加好友请求：QQ:${target}`;
        this.log('farm', message);
        return { ok: true, message };
    }
    async checkSmallHandList(channel, active = () => true, mode = 'manual') {
        if (!this.session.loggedIn)
            return { ok: false, message: '账号未登录，请先扫码授权' };
        const jobs = channel === 'farm' ? this.farmEngine.smallHandJobs : this.ranchEngine.smallHandJobs;
        const finish = jobs.begin(mode);
        if (!finish)
            return { ok: false, message: '小手检查已在排队或执行' };
        let visits;
        try {
            return await this.readSmallHandList(channel, active, (task) => { visits = task; });
        }
        finally {
            if (visits)
                void visits.then(finish, finish);
            else
                finish();
        }
    }
    async readSmallHandList(channel, active, trackVisits) {
        const ranch = channel === 'ranch';
        const revision = this.ranchAuthRevision;
        const { uId, qq } = this.session;
        const options = ranch ? this.ranch : this.farm;
        const workAllowed = this.workGate();
        const current = () => revision === this.ranchAuthRevision && this.session.loggedIn && this.session.uId === uId && active();
        const canVisit = () => current() && workAllowed(channel) && !this.global.safeMode && options === (ranch ? this.ranch : this.farm);
        const interrupted = { ok: false, message: '账号授权或工作状态已变更' };
        const name = ranch ? '牧场' : '农场';
        const finish = (ok, message, smallHandRows) => {
            this.log(channel, message);
            return { ok, message, ...(smallHandRows ? { smallHandRows } : {}) };
        };
        // The desktop request serializers read the ready roster in memory.
        let farmFriends = this.farmEngine.currentFarmFriends(uId);
        let ranchFriends = this.cachedFriends;
        if (ranch ? !this.ranchFriendRosterReady : !this.farmEngine.friendRosterReady(uId)) {
            const list = ranch ? await this.cgi.getPastureFriendList() : await this.cgi.getFarmFriendList();
            if (!current())
                return interrupted;
            if (list.authExpired)
                this.handleAuthExpired(list.message);
            if (!list.ok || list.authExpired || list.banUntil || list.freqCooldownUntil || !Array.isArray(list.data)) {
                return finish(false, `读取${name}好友名单失败：${list.ok && !Array.isArray(list.data) ? '响应缺少好友列表' : list.message}`);
            }
            if (ranch)
                ranchFriends = this.applyRanchFriendRoster(list.data, current);
            else
                farmFriends = parseFarmFriendRoster(list.data, uId, qq);
        }
        const friends = ranch
            ? ranchFriends.map(({ uid, qq, exactQq, nick }) => ({ uid, qq: exactQq ?? (qq > 0 ? String(qq) : ''), nick }))
            : farmFriends.map(({ uid, qq, nick }) => ({ uid, qq, nick }));
        const uids = friends.map(({ uid }) => uid).join(',');
        const response = ranch
            ? await this.cgi.callMC('GetMCHelp', { ...(uids ? { uidlist: uids } : {}), optflag: 1, expflag: 0 })
            : await this.cgi.farmStatusFilter(uId || qq, uids, friends.map((friend) => friend.qq).join(','));
        if (!current())
            return interrupted;
        if (response.authExpired)
            this.handleAuthExpired(response.message);
        if (!response.ok)
            return finish(false, `${name}小手检查失败：${response.message}`);
        const result = ranch ? readRanchSmallHand(response) : farmSmallHandStatus(response);
        if (!result) {
            return finish(false, `${name}小手检查失败：响应缺少好友状态。`);
        }
        const smallHandRows = [];
        for (const friend of nativeSmallHandFriends(friends, result)) {
            const status = result[friend.uid];
            if (!status || typeof status !== 'object' || Array.isArray(status))
                continue;
            smallHandRows.push({ ...friend, fields: readSmallHandFields(status, ranch) });
        }
        if (canVisit() && smallHandRows.length) {
            // The desktop check dispatches from the response already in hand.
            trackVisits(withAutomaticWork((domain) => channel === domain && canVisit(), () => ranch
                ? this.ranchEngine.visitCheckedSmallHand({ ...this.ranchFriendWorkContext(uId, canVisit), friends: ranchFriends }, result)
                : this.farmEngine.visitCheckedSmallHand({ ...this.farmFriendContext(current), canWorkFriends: canVisit }, farmFriends, response))
                .catch((error) => {
                if (canVisit() && !(error instanceof AutomaticWorkSuspended))
                    this.log(channel, `小手好友访问失败：${error}`);
            }));
        }
        return finish(true, `${name}小手检查完成，${friends.length} 位好友中收到 ${smallHandRows.length} 位的状态。`, smallHandRows);
    }
    async refreshSmallHandsAfterRest(domain) {
        const workAllowed = this.workGate();
        const auth = this.ranchAuthRevision;
        const active = () => auth === this.ranchAuthRevision && workAllowed(domain) && !this.global.safeMode;
        if (!active())
            return;
        const revision = ++this.restSmallHandRevision;
        try {
            const result = await withAutomaticWork((requestDomain) => requestDomain === domain && active(), () => this.checkSmallHandList(domain, active, 'automatic'));
            if (active() && result.ok) {
                this.status.restSmallHands ??= {};
                this.status.restSmallHands[domain] = { revision, message: result.message, rows: result.smallHandRows ?? [] };
            }
        }
        catch (error) {
            if (active() && !(error instanceof AutomaticWorkSuspended))
                this.log(domain, `小手检查失败：${error}`);
        }
    }
    getFamilyTechShowData() { return getFamilyTechShowData(this.cgi); }
    /** 手动立即运行单个鲨鱼插件 */
    timePanelYard;
    updateTimePanelYard(home, direction = '庭院信息获取失败') {
        const previous = this.timePanelYard;
        const lists = home ? home.lists : previous?.lists;
        const metrics = home?.metrics ? { ...home.metrics,
            prosperityMax: home.metrics.prosperityMax ?? previous?.metrics?.prosperityMax ?? 0,
            compasses: home.metrics.compasses ?? previous?.metrics?.compasses ?? 0, draws: home.metrics.draws ?? previous?.metrics?.draws ?? 0,
        } : previous?.metrics;
        this.timePanelYard = { ...(metrics && { metrics }), ...(lists && { lists }), visitors: home ? home.visitors : previous?.visitors, revision: (previous?.revision ?? 0) + 1, syncAt: this.farmNowSec(), ok: !!home,
            direction: home ? '' : direction, level: home?.level ?? previous?.level ?? 0, silver: home?.silver ?? previous?.silver ?? 0 };
    }
    getTimePluginState() {
        return { ...this.sharkTimeFarm.snapshot(), panelBusy: this.timePanelBusy, now: this.farmNowSec(), lands: this.status.farm.timeLands,
            yard: this.timePanelYard, steal: this.sharkJieqiSteal.panelSnapshot('plugin') };
    }
    timePanelActions;
    get timePanelBusy() { return !!this.timePanelActions?.size; }
    async runTimePanelAction(action, landid, acknowledgeStart = false) {
        const idle = (summary) => ({ ok: false, actions: 0, summary });
        if (!this.session.loggedIn)
            return idle('账号未登录，请先授权');
        const plugin = sharkTimeFarmPlugin;
        const saved = plugin && this.sharkConfigProvider?.()[plugin.id];
        if (!plugin || !saved?.enabled)
            return idle('请先启用农•时光插件');
        if (landid !== undefined && (!Number.isSafeInteger(landid) || landid < 1))
            return idle('无效地块编号');
        const rule = resolveStoredSharkRule(plugin, saved);
        const auth = this.ranchAuthRevision;
        const config = this.sharkTimeFarmRevision;
        const active = () => this.session.loggedIn && auth === this.ranchAuthRevision && config === this.sharkTimeFarmRevision;
        if (action === 'steal') {
            const started = this.sharkJieqiSteal.start(rule, active, true, 'plugin');
            if (!started)
                return idle('今日偷取已完成或正在执行中');
            void started.then(result => this.reportJieqiSteal(result, active)).catch(error => {
                if (!(error instanceof AutomaticWorkSuspended))
                    this.log('farm', `[节气偷种] 巡检失败：${error}`);
            });
            return { ok: true, actions: 0, summary: '偷取周期已开始，稍后自动刷新' };
        }
        if (action !== 'yard' && action !== 'harvest' && action !== 'dig' && action !== 'ripen' && action !== 'score' && action !== 'refresh' && action !== 'sync')
            return idle('未知时光面板动作');
        const key = action === 'score' ? action : [action === 'sync' ? 'refresh' : action, landid ?? 'all'].join(':');
        const startReply = { ok: true, actions: 0, summary: action === 'score' ? '节气控分已开始执行，稍后自动刷新' : '时光面板动作已启动' };
        const pending = this.timePanelActions ??= new Set();
        if (pending.has(key)) {
            // The score handler acknowledges invocation even when its running business loop returns early.
            if (action === 'score' && acknowledgeStart)
                return startReply;
            return idle('时光面板动作正在执行');
        }
        pending.add(key);
        const run = async () => {
            try {
                if (action === 'yard') {
                    const yard = await withAutomaticWork(domain => domain === 'farm' && active(), () => this.getTimeYardData(true));
                    if (!active())
                        return idle('授权或配置已变更');
                    if (!yard.ok) {
                        const direction = ('message' in yard && yard.message) || '庭院信息获取失败';
                        this.updateTimePanelYard(undefined, direction);
                        return idle(direction);
                    }
                    this.updateTimePanelYard(yard);
                    return { ok: true, actions: 0, summary: '已刷新庭院' };
                }
                const result = await this.farmEngine.withTimeLands(() => withAutomaticWork(domain => domain === 'farm' && active(), () => this.sharkTimeFarm.panel(action, rule, landid)));
                if (result.authExpired && active())
                    this.handleAuthExpired(result.summary);
                return result;
            }
            catch (error) {
                if (error instanceof AutomaticWorkSuspended)
                    return idle('授权或配置已变更');
                if (action === 'yard' && active()) {
                    const reason = error instanceof Error && error.message ? error.message : '执行异常';
                    this.updateTimePanelYard(undefined, reason);
                    return idle(reason);
                }
                throw error;
            }
            finally {
                pending.delete(key);
            }
        };
        const completion = run();
        if (!acknowledgeStart)
            return completion;
        void completion.then(result => {
            if (!result.ok && active())
                this.log('farm', `[时光面板] ${result.summary}`);
        }).catch(error => { if (active())
            this.log('farm', `[时光面板] ${error}`); });
        return startReply;
    }
    getTomatoActivityPanel() {
        const schedule = this.activitySchedules.get(sharkPluginById('农•活动[番茄]@0.0.1').id);
        const rows = this.gamedata.magicPoolRewards.activityData;
        return schedule?.tomatoPanel(activeActivityModules(makeActivityRows(rows?.farm ?? [], rows?.ranch ?? []), this.farmNowSec()));
    }
    getCachedTomatoConverterNames() {
        return cachedTomatoConverterNames(this.cgi, this.session.qq, this.session.uId || this.session.qq, this.farmNowSec());
    }
    getRingActivityPanel() {
        return this.activitySchedules.get(sharkPluginById('活动[戒]@2.7.1').id)?.getShowData() ?? null;
    }
    async runSharkPluginNow(pluginId, ruleOverride) {
        if (!this.session.loggedIn) {
            return { ok: false, pluginId, pluginName: pluginId, actions: 0, summary: '账号未登录，请先扫码授权' };
        }
        const cfg = resolveSharkConfig(this.sharkConfigProvider?.());
        if (sharkPluginById(pluginId)?.dir.startsWith('农•活动') && !cfg[pluginId]?.enabled) {
            return { ok: false, pluginId, pluginName: '农•活动', actions: 0, summary: '请先启用番茄活动插件' };
        }
        if (pluginId === pasturePlugin.id && !cfg[pluginId]?.enabled) {
            return { ok: false, pluginId, pluginName: pasturePlugin.plugin, actions: 0, summary: '请先启用牧场插件' };
        }
        const rule = { ...(cfg[pluginId]?.rule ?? {}), ...(ruleOverride ?? {}) };
        if (pluginId === sharkFamilyTech?.id) {
            for (const key of ['techName', 'reservePoint']) {
                if (ruleOverride?.[key] === null)
                    rule[key] = cfg[pluginId]?.rule[key];
            }
        }
        if (pluginId === GUARD_PLUGIN_ID)
            this.checkGuardRestart(true, false);
        const result = await this.runShark(pluginId, rule, true, ruleOverride);
        this.onSharkRunResult?.(result.pluginId, result);
        return result;
    }
    async lingbaoPanel(since, checkOnly = false) {
        const ctx = this.nativeCtx(true);
        if (!this.session.loggedIn)
            throw new Error('账号未登录');
        const revision = this.lingbaoRevision;
        const generation = this.lingbaoRuleEpoch;
        if (checkOnly)
            return { revision, generation, pending: revision !== this.lingbaoReadRevision };
        if (since === revision)
            return { revision, generation };
        this.lingbaoReadRevision = revision;
        const counts = await withAutomaticWork(() => ctx.magicRewardsActive() && generation === this.lingbaoRuleEpoch, () => readSharkLingbaoPanel(ctx));
        if (generation !== this.lingbaoRuleEpoch)
            return { revision: this.lingbaoRevision, generation: this.lingbaoRuleEpoch };
        return { revision, generation, counts };
    }
    async organizeLingbao() {
        if (this.session.loggedIn && this.lingbaoPanelLocked)
            return { ok: false, actions: 0, summary: '已有任务正在执行' };
        const rule = this.lingbaoHost?.rule ?? this.sharkConfigProvider?.()?.[sharkLingbaoPlugin.id]?.rule ?? {};
        return this.withLingbao(true, () => organizeSharkLingbao(this.lingbaoContext(true), rule));
    }
    lingbaoContext(manual) {
        const epoch = this.lingbaoRuleEpoch;
        return { ...this.nativeCtx(manual), markPanelChanged: () => {
                if (epoch === this.lingbaoRuleEpoch)
                    this.lingbaoRevision++;
            }, setPanelLock: (locked) => {
                if (epoch === this.lingbaoRuleEpoch)
                    this.lingbaoPanelLocked = locked;
            } };
    }
    async withLingbao(manual, run) {
        if (!this.session.loggedIn)
            return { ok: false, actions: 0, summary: '账号未登录' };
        this.lingbaoInFlight++;
        const epoch = this.lingbaoRuleEpoch;
        try {
            const ctx = this.nativeCtx(manual);
            return await withAutomaticWork(domain => domain === 'farm' && ctx.magicRewardsActive() && epoch === this.lingbaoRuleEpoch, run);
        }
        finally {
            this.lingbaoInFlight--;
        }
    }
    onSharkConfigChanged(pluginId, pluginToggled = false) {
        this.activitySchedules.get(pluginId)?.invalidateRules();
        if (pluginToggled && pluginId === storageLockPluginId)
            this.storageLockEpoch++;
        if (pluginToggled && pluginId === sharkFamilyTech?.id) {
            this.familyTechEpoch++;
            resetFamilyTechStartupRetry(this.cgi);
        }
        if (pluginId === pasturePlugin.id) {
            this.pastureRevision++;
            if (pluginToggled)
                this.pastureRunner = undefined;
        }
        if (pluginId === sharkArenaPlugin.id) {
            this.dreamArena = arenaInstance();
            this.arenaConfig = undefined;
        }
        if (pluginToggled && pluginId === sharkLingbaoPlugin.id)
            this.resetLingbaoHost();
        if (pluginToggled && pluginId === GUARD_PLUGIN_ID) {
            this.guardEnabled = undefined;
            resetGuardSnapshot(this.cgi);
        }
        if (pluginToggled && pluginId === gemPlugin.id) {
            this.gemRuleRevision++;
            resetSharkGemSession(this.cgi);
        }
        else if (pluginId === gemPlugin.id) {
            setGemEmbedConfig(this.cgi, this.sharkConfigProvider?.()?.[pluginId]?.rule ?? {});
        }
        if (pluginId === submarinePlugin.id) {
            this.submarineRevision++;
            this.sharkRestartAt.delete(pluginId);
            resetSubmarineSession(this.cgi);
        }
        if (pluginId === landPlantPlugin?.id) {
            this.landPlantRule = undefined;
            this.invalidateLandPlantCallbacks();
            if (pluginToggled)
                this.landPlant = undefined;
        }
        if (sharkPluginById(pluginId)?.plugin === '牧场家族任务与商店') {
            this.ranchFamilyRevision++;
            if (pluginToggled)
                this.ranchFamilyHost = undefined;
            this.sharkRestartAt.delete(pluginId);
        }
        if (sharkPluginById(pluginId)?.dir.startsWith('农•功能')) {
            this.farmPluginRevision++;
            if (pluginToggled) {
                this.farmPlugin = undefined;
                this.farmPluginRestartAt = undefined;
                this.farmPluginRetryAt = 0;
            }
            else if (this.configuredSharkFarmRule()?.pkg_auto_open !== true)
                this.farmPlugin?.resetPackageClock();
        }
        if (pluginToggled)
            this.sharkRestartAt.delete(pluginId);
        if (pluginToggled)
            this.activitySchedules.delete(pluginId);
        if (pluginId === sharkFarmHelperPlugin?.id) {
            this.farmHelperVipRevision++;
            this.farmHelperFriendWake = 0;
            this.helperGarden = new HelperGarden();
            this.helperImmortals = new HelperImmortals();
            this.helperWork = new FarmHelperWork();
            this.helperRule = undefined;
            this.helperRestartAt = 0;
            this.helperPanel = new FarmHelperPanel();
            this.farmHelperVipWake = 0;
            this.farmLandClockScan = undefined;
        }
        if (pluginId !== sharkTimeFarmPlugin?.id)
            return;
        this.sharkTimeFarmRevision++;
        this.sharkTimeFarm.reset();
        this.sharkJieqiSteal.rulesChanged(pluginToggled);
        if (pluginToggled)
            this.sharkJieqiSkills.resetClock();
    }
    invalidateLandPlantCallbacks() {
        this.landPlant?.resetPendingRead();
        this.landPlantRevision++;
        this.landPlantDue = 0;
        for (const timer of this.landPlantCallbacks)
            clearTimeout(timer);
        this.landPlantCallbacks.clear();
    }
    loadLandPlantSession(owner) {
        const cache = loadOptions(this.accountId, 'sharkLandPlantCache', emptyLandPlantCache);
        return new LandPlantSession(cache.owner === owner ? cache : undefined);
    }
    async runLandPlant(rule, manual, command) {
        const gate = this.workGate();
        if (!this.session.loggedIn || this.landPlantBusy || (!manual && !gate('farm'))) {
            return { ok: false, actions: 0, wake: 1, summary: '账号未就绪或已有土地操作' };
        }
        const enabled = this.enabledLandPlantRule();
        const now = Date.now();
        if (enabled && !this.checkLandPlantHost(enabled, now)) {
            return { ok: false, actions: 0, wake: 1, summary: '延迟收获结算中，稍后重载' };
        }
        if (!manual && !command && enabled?.planting && now < this.landPlantDue) {
            return { ok: true, actions: 0, wake: Math.ceil((this.landPlantDue - now) / 1000), summary: '等待土地种植唤醒' };
        }
        const revision = this.landPlantRevision;
        const active = () => this.session.loggedIn && revision === this.landPlantRevision && (manual || gate('farm'));
        const owner = this.session.qq + '/' + this.session.uId;
        const session = this.landPlant ??= this.loadLandPlantSession(owner);
        let before = JSON.stringify(session.snapshot(owner));
        const persist = () => {
            const cache = session.snapshot(owner);
            const encoded = JSON.stringify(cache);
            if (encoded !== before) {
                saveOptions(this.accountId, 'sharkLandPlantCache', cache);
                before = encoded;
            }
        };
        this.landPlantBusy = true;
        const work = () => withAutomaticWork(domain => domain === 'farm' && active(), () => session.run({
            cgi: this.cgi, qq: this.session.qq, uid: this.session.uId || this.session.qq,
            now: () => this.farmNowSec(), crop: id => this.gamedata.crop(id),
            readPlayerVersion: () => this.session.farmClientVersion,
            defer: (seconds, callback) => {
                // Persist the host's TTL marker, never a replayable write.
                if (!active())
                    throw new AutomaticWorkSuspended();
                persist();
                const timer = setTimeout(() => {
                    this.landPlantCallbacks.delete(timer);
                    void this.farmEngine.withOrdinaryLands(async () => {
                        if (!active())
                            return;
                        const deadline = landPlantPlugin && this.sharkRestartAt.get(landPlantPlugin.id);
                        if (deadline !== undefined && Date.now() >= deadline)
                            return;
                        this.landPlantCallbackRunning = true;
                        try {
                            await withAutomaticWork(domain => domain === 'farm' && active(), callback);
                        }
                        finally {
                            this.landPlantCallbackRunning = false;
                            if (active())
                                persist();
                        }
                    }).catch(error => {
                        if (error instanceof LandAuthorizationExpired && active())
                            this.handleAuthExpired(error.message);
                        else if (!(error instanceof AutomaticWorkSuspended))
                            this.log('farm', '延迟收获失败：' + String(error));
                    });
                }, seconds * 1000);
                this.landPlantCallbacks.add(timer);
                timer.unref();
            },
            wait: seconds => new Promise(resolve => setTimeout(resolve, seconds * 1000)),
            log: message => this.log('farm', message),
        }, rule, command));
        try {
            const r = await (command?.time ? this.farmEngine.withTimeLands(work) : this.farmEngine.withOrdinaryLands(work));
            if (!command && active()) {
                this.landPlantDue = Date.now() + r.wake * 1000;
                persist();
            }
            if (command && r.authExpired)
                this.handleAuthExpired(r.summary);
            return r;
        }
        finally {
            if (revision !== this.landPlantRevision)
                session.resetPendingRead();
            this.landPlantBusy = false;
        }
    }
    runShark(pluginId, rule, manual = false, ruleOverride) {
        const uId = this.session.uId || this.session.qq;
        const revision = this.ranchAuthRevision;
        const allowed = this.workGate();
        const submarineRevision = this.submarineRevision;
        const gemRevision = this.gemRuleRevision;
        const familyTechEpoch = this.familyTechEpoch;
        const storageLockEpoch = this.storageLockEpoch;
        const storageLockAllowed = () => revision === this.ranchAuthRevision && this.session.loggedIn
            && (manual || (storageLockEpoch === this.storageLockEpoch && allowed('farm')));
        const run = () => runSharkPlugin(pluginId, rule, {
            runLandPlant: options => this.runLandPlant(options, manual),
            uId,
            qq: this.session.qq,
            cgi: this.cgi,
            runRanchFamily: async (rule) => {
                const epoch = this.ranchFamilyRevision;
                const now = Date.now();
                if (!manual && !this.ranchFamilySchedule.running && (!this.ranchFamilyHost || now >= this.ranchFamilyHost.restartAt)) {
                    this.ranchFamilySchedule = new RanchFamilySchedule();
                    this.ranchFamilyHost = {
                        restartAt: sharkHostRestartAt(this.session.qq || uId, familyMissionPlugin.dir, 'newday', now),
                        data: this.ranchFamilyData(),
                    };
                }
                const result = await withAutomaticWork(domain => this.session.loggedIn && revision === this.ranchAuthRevision
                    && epoch === this.ranchFamilyRevision && (manual || allowed(domain)), () => this.ranchFamilySchedule.run(rule, {
                    cgi: this.cgi, qq: this.session.qq, now: () => this.ranchNowSec() * 1000,
                    delay: seconds => new Promise(resolve => setTimeout(resolve, seconds * 1000)),
                    log: text => this.log('ranch', '[牧场家族] ' + text),
                    loadCache: () => loadOptions(this.accountId, 'sharkRanchFamilyDaily', { day: '', values: {} }),
                    saveCache: (day, values) => saveOptions(this.accountId, 'sharkRanchFamilyDaily', { day, values }),
                    ...(this.ranchFamilyHost?.data ?? this.ranchFamilyData()),
                }));
                if (epoch === this.ranchFamilyRevision && result.nextWakeAt)
                    this.sharkRestartAt.set(pluginId, result.nextWakeAt);
                return result;
            },
            runFarmPluginExtras: options => {
                const { runtime, active } = this.farmPluginContext(manual);
                return runtime.run(options, active, manual);
            },
            runTransport: (options) => this.farmPluginContext(manual).observe('transport', first => this.farmEngine.withTransportOrders(() => withAutomaticWork(domain => domain === 'farm' && revision === this.ranchAuthRevision && this.session.loggedIn, () => this.sharkTransport.run(options, manual || first)))),
            runSeedEssence: (options) => this.farmPluginContext(manual).observe('sfm', first => this.sharkSeedEssence.run(options, manual || first, 'shark01')),
            runDreamArena: options => this.withDreamArena(manual, (plugin, host) => plugin.run(options, host)),
            runHive: (options) => this.farmPluginContext(manual).observe('bee', first => this.sharkHive.run(options, manual || first)),
            runFish: (options) => this.farmPluginContext(manual).observe('fish', first => this.sharkFish.run(options, manual || first)),
            runPasture: options => this.runPasture(options, manual),
            runSubmarine: options => this.withDeepSea(() => withAutomaticWork(domain => submarineRevision === this.submarineRevision && revision === this.ranchAuthRevision && this.session.loggedIn && (manual || allowed(domain)), () => runSharkSubmarine({ ...this.nativeCtx(manual), submarineOilCache: {
                    load: () => loadOptions(this.accountId, 'sharkSubmarineOil', { startIndex: 0, cacheUntil: 0 }),
                    save: (startIndex, cacheUntil) => saveOptions(this.accountId, 'sharkSubmarineOil', { startIndex, cacheUntil }),
                } }, options))),
            runLingbao: options => this.withLingbao(manual, async () => {
                if (this.lingbaoRoundBusy)
                    return { ok: false, actions: 0, summary: '已有任务正在执行' };
                this.lingbaoRoundBusy = true;
                try {
                    const ctx = this.lingbaoContext(manual);
                    const result = await runSharkLingbao(ctx, options, ctx.markPanelChanged);
                    if (!result.authExpired && !result.retryAfterMinutes)
                        ctx.markPanelChanged();
                    return result;
                }
                finally {
                    this.lingbaoRoundBusy = false;
                }
            }),
            runActivities: options => {
                let schedule = this.activitySchedules.get(pluginId);
                if (!schedule) {
                    const edition = sharkPluginById(pluginId)?.dir.startsWith('农•活动') ? 'tomato' : 'ring';
                    schedule = new SharkActivitySchedule(edition, this.session.qq || uId);
                    this.activitySchedules.set(pluginId, schedule);
                }
                const ctx = this.nativeCtx(manual);
                const currentRules = schedule.currentRules();
                return withAutomaticWork(domain => currentRules() && revision === this.ranchAuthRevision && this.session.loggedIn
                    && this.activitySchedules.get(pluginId) === schedule && (manual || allowed(domain)), () => schedule.run(options, () => this.farmNowSec(), id => id === 'Farm30ZhouKouLing'
                    ? schedule.weeklyCommand.run(ctx, sharkPluginById(pluginId).dir) : runSharkActivity(ctx, id, options, pluginId), detail => this.log('farm', String(detail))));
            },
            runFamilyTech: async (rule) => {
                const manualReserve = ruleOverride?.reservePoint;
                const current = () => revision === this.ranchAuthRevision && this.session.loggedIn
                    && (manual || familyTechEpoch === this.familyTechEpoch);
                const result = await withAutomaticWork(domain => domain === 'farm' && current() && (manual || allowed('farm')), () => runFamilyTechPlugin({ ...this.nativeCtx(manual), readPlayerVersion: () => this.session.farmClientVersion }, {
                    techNameOverride: String(rule.techName ?? ''), reserveOverride: Number.parseInt(String(rule.reservePoint), 10),
                    manualReserve: manualReserve == null || typeof manualReserve === 'string' ? manualReserve ?? undefined : Number(manualReserve),
                    manualName: ruleOverride?.techName == null ? undefined : String(ruleOverride.techName),
                }, manual));
                if (!manual && current() && result.nextWakeAt)
                    this.sharkRestartAt.set(pluginId, result.nextWakeAt);
                return result;
            },
            runGemSynth: rule => withMagicEquipment(this.cgi, () => withAutomaticWork(domain => domain === 'farm' && gemRevision === this.gemRuleRevision && revision === this.ranchAuthRevision && this.session.loggedIn && (manual || allowed('farm')), () => {
                if (gemRevision !== this.gemRuleRevision || revision !== this.ranchAuthRevision || !this.session.loggedIn)
                    throw new AutomaticWorkSuspended();
                const ctx = this.nativeCtx(manual);
                return runGemSynthRound({ ...ctx, farm: {
                        ...ctx.farm, mpGemTypes: Array.isArray(rule.gemTypes) ? rule.gemTypes.map(String) : [],
                        mpGemTargetLevel: Number.parseInt(String(rule.gemTargetLv), 10), mpGemRoundGap: Number(rule.roundGap),
                        mpGemUngemThreshold: Number(rule.ungemThreshold), mpGemEmbedOn: rule.embedOn !== false, mpGemEmbedLv: Number(rule.embedLv),
                        mpGemFallbackLowLv: rule.fallbackToLowLv === true, mpGemIgnoreEquipNames: String(rule.ignoreNames ?? ''),
                        mpGemPriorityHeroes: String(rule.priorityHeroes ?? ''),
                    } }, manual, 'shark');
            })),
            runStorageLock: (rule) => this.withFruitStorageWork(() => withFishStorage(this.cgi, () => withAutomaticWork(domain => domain === 'farm' && storageLockAllowed(), async () => {
                if (!storageLockAllowed())
                    throw new AutomaticWorkSuspended();
                if (!manual) {
                    // The package starts fruitLock once per load, independently of its completion.
                    this.sharkRestartAt.set(pluginId, sharkHostRestartAt(this.session.qq || uId, '农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0', 'random&newday', Date.now()));
                }
                return runSharkStorageLock(this.nativeCtx(manual), () => {
                    if (!storageLockAllowed())
                        throw new AutomaticWorkSuspended();
                    const saved = this.sharkConfigProvider?.()[storageLockPluginId];
                    return saved ? { ...saved.rule, ...ruleOverride } : rule;
                });
            }))),
            runTimeFarm: async (options) => {
                this.sharkTimeFarmWork++;
                try {
                    return await this.farmEngine.withTimeLands(() => withAutomaticWork(domain => domain === 'farm' && revision === this.ranchAuthRevision && this.session.loggedIn, () => this.sharkTimeFarm.run(options, manual, manual ? 'onChange' : 'heartbeat')));
                }
                finally {
                    this.sharkTimeFarmWork--;
                }
            },
            runFarmHelperImmortals: options => this.runHelperImmortals(options, manual),
            runFarmHelperWork: (lane, options) => this.runHelperLane(lane, options, manual),
            runFarmHelperGarden: options => this.runHelperGarden(options, manual),
            runFarmHelperFriends: options => this.runHelperFriendRound(options, manual),
            runFarmHelperVip: (options) => this.runFarmHelperVip(manual, options),
            log: (ch, txt) => this.log(ch, txt),
            noteAction: (lbl) => this.noteAction(lbl),
            onAuthExpired: (reason) => this.handleAuthExpired(reason),
        });
        if (pluginId !== farmFunctionsPlugin.id && pluginId !== farmFunctionsPlugin.dir)
            return run();
        this.prepareFarmPluginHost();
        return this.withFarmPluginCall(run);
    }
    nativeCtx(manual = false) {
        const revision = this.ranchAuthRevision;
        const canWork = this.workGate();
        return {
            uId: this.session.uId || this.session.qq,
            qq: this.session.qq,
            cgi: this.cgi,
            checkGuardHost: () => this.checkGuardRestart(true),
            readGuardRule: () => this.sharkConfigProvider?.()?.[GUARD_PLUGIN_ID]?.rule,
            readGuardPlayerVersion: () => this.session.farmClientVersion,
            readActivityPlayerClient: () => this.session.activityPlayerClient,
            withDeepSea: (run) => this.withDeepSea(() => withAutomaticWork(domain => domain === 'farm' && this.session.loggedIn && revision === this.ranchAuthRevision && (manual || canWork(domain)), run)),
            dreamArenaAuthorized: () => arenaAuthorized(this.sharkConfigProvider?.()[sharkArenaPlugin.id]?.rule.encrypted, this.session.qq, this.farmNowSec()),
            dreamArenaScheduled: () => Boolean(this.sharkConfigProvider?.()[sharkArenaPlugin.id]?.enabled),
            runLegacyLandPlant: (options) => {
                const saved = landPlantPlugin && this.sharkConfigProvider?.()[landPlantPlugin.id];
                if (saved?.enabled && saved.rule?.planting && !manual)
                    return Promise.resolve({ ok: true, actions: 0, wake: 1, summary: '由土地种植插件调度' });
                return this.runLandPlant(saved?.enabled && saved.rule?.planting ? saved.rule : options, manual);
            },
            magicPoolRewards: this.gamedata.magicPoolRewards,
            fruitWarehouseCatalog: this.gamedata,
            timeFarmActive: () => revision === this.ranchAuthRevision && this.session.loggedIn && (manual || canWork('farm')),
            ranchActivityVip: () => this.ranchRewardProfile?.uid === this.session.uId ? this.ranchRewardProfile : undefined,
            farmVipExpiresAt: () => Number(this.lastRawFarm?.user?.last_t) || 0,
            farmLevel: () => this.status.farm.level,
            farmVipLevel: () => farmShopPrivileges(this.lastRawFarm, this.farmNowSec()).vipLevel,
            farmNowSeconds: () => this.farmNowSec(),
            magicRewardsActive: () => revision === this.ranchAuthRevision && this.session.loggedIn && (manual || canWork('farm')),
            runMagicTreasure: async () => manual ? this.runMagicTreasureClock(true) : undefined,
            runMagicGold: async () => manual ? this.runTimedMagicActivity('gold', true) : undefined,
            runMagicGemVault: async () => manual ? this.runTimedMagicActivity('gemVault', true) : undefined,
            runMagicFarmBoard: async () => manual ? this.runTimedMagicActivity('farmBoard', true) : undefined,
            runMagicXingju: async () => manual ? this.runTimedMagicActivity('xingju', true) : undefined,
            runMagicDragonGate: async () => manual ? this.runTimedMagicActivity('dragonGate', true) : undefined,
            magicDragonCropName: (id) => this.gamedata.magicCrop(id)?.name,
            magicDragonGateStore: {
                load: () => loadOptions(this.accountId, 'magicDragonGateState', EMPTY_DRAGON_GATE_STATE),
                save: (state) => saveOptions(this.accountId, 'magicDragonGateState', state),
            },
            magicGemVaultJournal: {
                load: () => loadOptions(this.accountId, 'magicGemVaultJournal', EMPTY_GEM_VAULT_JOURNAL),
                save: (state) => saveOptions(this.accountId, 'magicGemVaultJournal', state),
            },
            magicZxzEquipment: {
                load: () => loadOptions(this.accountId, 'magicZxzEquipment', EMPTY_ZXZ_EQUIPMENT),
                save: (state) => saveOptions(this.accountId, 'magicZxzEquipment', state),
            },
            magicZxzState: {
                load: () => loadOptions(this.accountId, 'magicZxzSeason', EMPTY_ZXZ_STATE),
                save: (state) => saveOptions(this.accountId, 'magicZxzSeason', state),
            },
            magicZxzOutfit: {
                load: () => loadOptions(this.accountId, 'magicZxzOutfit', EMPTY_ZXZ_OUTFIT),
                save: (state) => saveOptions(this.accountId, 'magicZxzOutfit', state),
            },
            runMagicZxz: async () => manual ? this.runTimedMagicActivity('zxz', true) : undefined,
            magicFarmBoardJournal: {
                load: () => loadOptions(this.accountId, 'magicFarmBoardJournal', EMPTY_FARM_BOARD_JOURNAL),
                save: (state) => saveOptions(this.accountId, 'magicFarmBoardJournal', state),
            },
            magicXingjuJournal: {
                load: () => loadOptions(this.accountId, 'magicXingjuJournal', EMPTY_XINGJU_JOURNAL),
                save: (state) => saveOptions(this.accountId, 'magicXingjuJournal', state),
            },
            magicGoldVip: (now) => farmShopPrivileges(this.lastRawFarm, now).vipLevel > 0,
            magicSealShopActive: () => this.farm.mpAutoDailyModules && this.farm.mpDailySealShop,
            magicSaleOfferActive: () => this.farm.mpAutoDailyModules && this.farm.mpDailySaleOffer,
            farm: this.farm,
            runFarmHelperImmortals: () => {
                const saved = sharkFarmHelperPlugin && this.sharkConfigProvider?.()?.[sharkFarmHelperPlugin.id];
                const ids = (list) => list.map(v => Number(v) || ['小仙女', '土地公', '财神爷', '仙皇'].indexOf(v) + 1);
                const rule = saved?.enabled ? resolveStoredSharkRule(sharkFarmHelperPlugin, saved) : {
                    xiaoxian_enable: this.farm.xiaoxianEnable, xiaoxian_modules: [2, 1],
                    xiaoxian_dedicate: ids(this.farm.xiaoxianTargets), xiaoxian_add_friends: ids(this.farm.xiaoxianAddFriends),
                    xiaoxian_delete_friend: this.farm.xiaoxianDeleteFriend,
                };
                return this.runHelperImmortals(rule, manual);
            },
            runHelperDailyRules: () => {
                const saved = this.configuredHelperRule();
                if (saved?.farm_enable && !manual)
                    return Promise.resolve({ ok: true, actions: 0, summary: '插件工作轮已接管日常', authExpired: false });
                return this.runHelperLane('ordinary', {
                    ...sharkFarmHelperPlugin.defaultRule, harvest_refuse: true, scarify_refuse: true, farm_exp_mode: 'off',
                    farm_judge_score: this.farm.farmJudgeScore, money_coupon_change: this.farm.moneyCouponChange,
                    vip_buy_fertilizer: this.farm.vipBuyFertilizer, coupon_buy_fertilizer: this.farm.couponBuyFertilizerMin,
                    reclaim_upgrade_land: this.farm.farmUpgradeLands.map(Number),
                }, manual, true);
            },
            runNativeHelperFriends: () => {
                const rule = this.configuredHelperRule();
                return this.runHelperFriendRound(rule?.friend_farm_enable ? rule : {
                    friend_farm_enable: this.farm.friendFarmScanEnable, friend_farm_scan_modes: this.farm.friendFarmScanModes,
                    friend_farm_friends: this.farm.friendFarmPriorityUins, friend_farm_interval: 1800,
                }, manual);
            },
            runFarmHelperGarden: () => {
                const saved = sharkFarmHelperPlugin && this.sharkConfigProvider?.()?.[sharkFarmHelperPlugin.id];
                const rule = saved?.enabled ? resolveStoredSharkRule(sharkFarmHelperPlugin, saved) : {
                    ...sharkFarmHelperPlugin?.defaultRule, garden_enable: this.farm.vipGardenEnable,
                    garden_auto_calculate: this.farm.vipGardenSmartMode, garden_auto_upgrade: this.farm.vipGardenAutoUpgrade,
                    garden_auto_show: this.farm.vipGardenAutoShow,
                    garden_upgrade_level_max: this.farm.vipGardenMaxLevel, garden_save_vcoin_amount: this.farm.vipGardenSaveVcoin,
                    garden_sale_max_ml: this.farm.vipGardenSaleMaxMl, garden_save_amount: this.farm.vipGardenSaveAmount,
                    garden_leaf_tool_id: this.farm.vipGardenLeafToolId, garden_max_count: this.farm.vipGardenMaxToolCount,
                };
                return this.runHelperGarden(rule, manual, saved?.enabled ? true : this.farm.vipGardenAutoSale !== false);
            },
            runFarmHelperVip: () => this.runFarmHelperVip(manual),
            runFarmHelperExperience: async () => {
                const mode = this.configuredFarmHelperExpMode();
                if (manual && mode)
                    return this.queueFarmHelperExperience(mode, true);
            },
            runTransport: (options) => {
                const selected = options.enable_transport ? this.configuredSharkFarmRule() : undefined;
                return this.farmEngine.withTransportOrders(() => withAutomaticWork(domain => domain === 'farm' && revision === this.ranchAuthRevision && this.session.loggedIn, () => this.sharkTransport.run(selected?.enable_transport ? selected : options, manual)));
            },
            runSeedEssence: (options) => {
                const selected = options.enable_sfm ? this.configuredSharkFarmRule() : undefined;
                return this.sharkSeedEssence.run(selected?.enable_sfm ? selected : options, manual);
            },
            runHive: (options) => {
                const selected = options.enable_bee ? this.configuredSharkFarmRule() : undefined;
                return this.sharkHive.run(selected?.enable_bee ? selected : options, manual);
            },
            runFish: (options) => {
                const selected = options.enable_fish ? this.configuredSharkFarmRule() : undefined;
                return this.sharkFish.run(selected?.enable_fish ? selected : options, manual);
            },
            runTimeYard: async () => {
                const rule = this.configuredSharkTimeRule();
                const treasures = rule ? sharkTimeYardTreasures(rule) : farmTimeYardTreasures(this.farm);
                const visitors = rule ? sharkTimeYardVisitors(rule, this.farm) : farmTimeYardVisitors(this.farm);
                return this.runYardMaintenance(treasures, visitors, manual, true);
            },
            runTimeLandGrowth: () => {
                const farm = this.farm;
                return this.farmEngine.withTimeLands(() => this.farmEngine.timeLandGrowth.run({
                    cgi: this.cgi, options: farm,
                    canWrite: () => revision === this.ranchAuthRevision && this.session.loggedIn && this.farm === farm && (manual || canWork('farm')),
                    onHome: (data) => {
                        if (revision === this.ranchAuthRevision)
                            this.hydrateTimeFarmHome(data, this.farmNowSec());
                    },
                    onAction: (label) => { this.noteAction(label); this.log('farm', label); },
                }));
            },
            runJieqiClaims: async (seed, rewards, maintenance) => {
                const actor = this.session.uId || this.session.qq;
                const current = () => revision === this.ranchAuthRevision && this.session.loggedIn;
                const result = await this.farmEngine.jieqiClaims.run({
                    cgi: this.cgi, now: () => this.farmNowSec(), onlyWednesday: this.farm.hbOnlyWedGift, seed, rewards,
                    readHome: () => this.farmEngine.readDesktopSeasonHome(this.cgi, actor, current),
                    maintenance: maintenance ? { farm: this.farm, allowWrites: maintenance === 'run' } : undefined,
                    active: () => current() && (manual || canWork('farm')),
                    onAction: (label) => { this.noteAction(label); this.log('farm', label); },
                });
                if (result.home && revision === this.ranchAuthRevision && this.session.loggedIn)
                    this.desktopJieqiHome = result.home;
                return result;
            },
            runJieqiUpgrades: (mode) => this.farmEngine.jieqiClaims.runUpgrades({
                cgi: this.cgi, farm: this.farm,
                active: () => revision === this.ranchAuthRevision && this.session.loggedIn && (manual || canWork('farm')),
                onAction: (label) => { this.noteAction(label); this.log('farm', label); },
            }, mode),
            runNutrientTasks: () => this.nutrientTasks.run({
                cgi: this.cgi, tasks: this.farm.yingyangyeTask, free: this.farm.yingyangyeFreeBuy, now: () => this.farmNowSec(),
                active: () => revision === this.ranchAuthRevision && this.session.loggedIn && (manual || canWork('farm')),
                onAction: (label) => { this.noteAction(label); this.log('farm', label); },
            }),
            runJieqiOrders: (force = manual, snapshot, allowWrites = true) => this.farmEngine.jieqiOrders.run({
                cropName: id => this.gamedata.crop(id)?.name,
                cgi: this.cgi, farm: this.farm, now: () => this.farmNowSec(), force,
                allowWrites,
                vip: farmShopPrivileges(this.lastRawFarm, this.farmNowSec()).vipLevel > 0,
                home: async () => {
                    if (snapshot)
                        return snapshot;
                    const reply = await this.cgi.callNC('NCHBHome', {});
                    if (reply.authExpired)
                        this.handleAuthExpired(reply.message);
                    const data = timeYardReply(reply);
                    if (data && revision === this.ranchAuthRevision && this.session.loggedIn)
                        this.desktopJieqiHome = data;
                    return data;
                },
                active: () => revision === this.ranchAuthRevision && this.session.loggedIn && (manual || canWork('farm')),
                onAction: (label) => { this.noteAction(label); this.log('farm', label); },
            }),
            ranch: this.ranch,
            log: (ch, txt) => this.log(ch, txt),
            noteAction: (lbl) => this.noteAction(lbl),
            onAuthExpired: (reason) => this.handleAuthExpired(reason),
        };
    }
    async initializeDesktopFarmLogin(home, autoWork = this.global.autoWorkAfterLogin) {
        if (!this.global.loginFarm || !this.session.loggedIn)
            return;
        const revision = this.ranchAuthRevision;
        if (home && typeof home === 'object' && !Array.isArray(home))
            this.rememberOwnFarmHome(home);
        this.startDesktopFarmCalendar();
        if (!await this.runDesktopFarmLoginQuiz(revision))
            return;
        if (!await this.runFarmTasks(home, revision))
            return;
        if (!await this.initializeFarmFriendStartup(revision))
            return;
        await this.refreshDesktopJieqi(autoWork || this.canWork('farm'));
        if (revision !== this.ranchAuthRevision || !await this.runDesktopFarmLoginDaily(true))
            return;
        const user = home?.user;
        if (revision === this.ranchAuthRevision && ranchInventoryInt64(user?.exp) !== 0n) {
            await this.refreshDesktopFarmFamily('login');
        }
    }
    /** 0x76672b calls the quiz during farm initialization, before automatic work starts. */
    runDesktopFarmLoginQuiz(revision) {
        const uid = this.session.uId;
        const current = () => revision === this.ranchAuthRevision && this.session.loggedIn && this.session.uId === uid;
        const active = () => current() && this.global.loginFarm && this.farm.timeAutoAnswerNpc;
        if (!uid || !active())
            return Promise.resolve(current());
        if (this.desktopFarmLoginQuiz)
            return this.desktopFarmLoginQuiz;
        const context = this.desktopDailyContext('farm', domain => domain === 'farm' && current());
        const pending = withAutomaticWork(domain => domain === 'farm' && active(), async () => {
            const reply = await this.farmEngine.timeQuiz.run({
                cgi: this.cgi, now: this.farmNowSec(), active,
                onAction: (label) => { this.noteAction('时光 NPC 问答'); this.log('farm', label); },
            });
            return current() && (!reply || context.check(reply));
        }).catch(error => {
            if (current() && !(error instanceof AutomaticWorkSuspended))
                this.log('farm', `登录时检查时光 NPC 问答失败：${error}`);
            return current();
        }).then(ok => {
            if (!ok && this.desktopFarmLoginQuiz === pending)
                this.desktopFarmLoginQuiz = undefined;
            return ok;
        });
        return this.desktopFarmLoginQuiz = pending;
    }
    /** The roster is loaded at 0x7667fe; the small hand and visits follow the login awards. */
    async initializeFarmFriendStartup(revision, phase = 'roster') {
        const actor = this.session.uId;
        const active = () => revision === this.ranchAuthRevision && this.session.loggedIn && this.session.uId === actor;
        if (!active())
            return false;
        if (!this.lastRawFarm)
            return true;
        try {
            return await withAutomaticWork(domain => domain === 'farm' && active(), async () => {
                const reply = phase === 'roster'
                    ? await this.farmEngine.loadStartupFriendRoster(actor, this.session.qq, this.cgi, active)
                    : await this.farmEngine.initializeFriendRoster(actor, this.session.qq, this.cgi, active);
                if (!active())
                    return false;
                if (reply?.authExpired) {
                    this.handleAuthExpired(reply.message);
                    return false;
                }
                if (reply?.banUntil || reply?.freqCooldownUntil)
                    return false;
                if (phase === 'roster')
                    return true;
                const friends = this.farmFriendContext(active);
                return this.farmEngine.completeFarmFriendStartup({
                    ...friends,
                    canCleanFriends: () => active() && !this.global.safeMode && this.farm.autoDelFriendsActive === friends.farm.autoDelFriendsActive,
                    canAcceptFriends: () => active() && this.farm.autoAcceptFriends,
                });
            });
        }
        catch (error) {
            if (error instanceof AutomaticWorkSuspended || !active())
                return false;
            this.log('farm', `${phase === 'roster' ? '初始化农场好友名单' : '登录时翻阅农场好友'}失败：${error}`);
        }
        return true;
    }
    async runFarmTasks(home, revision) {
        const uid = this.session.uId;
        const allowed = (domain) => domain === 'farm' && this.session.loggedIn
            && this.session.uId === uid && this.ranchAuthRevision === revision;
        if (!allowed('farm'))
            return false;
        try {
            const done = await withAutomaticWork(allowed, () => this.farmTasks.run(home, this.desktopDailyContext('farm', allowed)));
            return done && allowed('farm');
        }
        catch (error) {
            if (error instanceof AutomaticWorkSuspended)
                return false;
            this.log('farm', `农场新手任务处理失败：${error}`);
            return allowed('farm');
        }
    }
    runDesktopFarmLoginDaily(waitForVisits = false) {
        const revision = this.ranchAuthRevision;
        const allowed = (domain) => domain === 'farm' && revision === this.ranchAuthRevision
            && this.session.loggedIn && (this.global.loginFarm || this.workEnabled('farm'));
        const daily = this.desktopFarmLoginDaily ??= (async () => {
            if (!allowed('farm') || !await this.initializeFarmFriendStartup(revision) || !await this.runDesktopFarmDaily()
                || !await this.runDesktopFarmLandDevelopment('basic', allowed) || !await this.runDesktopWishList(revision))
                return false;
            this.queueFarmTraining(undefined, allowed);
            return allowed('farm');
        })();
        return daily.then((ok) => {
            if (!ok || !allowed('farm'))
                return false;
            if (!this.desktopFarmLoginFollowup) {
                const pending = withIndependentAutomaticWork(allowed, async () => {
                    if (!await this.initializeFarmFriendStartup(revision, 'visits'))
                        return false;
                    return this.runDesktopFarmLandDevelopment('advanced', allowed);
                }).catch((error) => {
                    if (!(error instanceof AutomaticWorkSuspended) && allowed('farm'))
                        this.log('farm', `农场登录收尾失败：${error}`);
                    return false;
                }).then((keep) => {
                    const followup = this.desktopFarmLoginFollowup;
                    if (followup?.pending !== pending)
                        return keep;
                    if (keep) {
                        followup.done = true;
                        if (allowed('farm') && this.canWork('farm'))
                            void this.smallLoop(['farm'], true);
                    }
                    else
                        this.desktopFarmLoginFollowup = undefined;
                    return keep;
                });
                this.desktopFarmLoginFollowup = { pending, done: false };
            }
            return waitForVisits ? this.desktopFarmLoginFollowup.pending : true;
        });
    }
    runDesktopFarmLandDevelopment(scope, allowed) {
        const options = this.farm;
        const revision = this.ranchAuthRevision;
        const active = () => allowed('farm') && revision === this.ranchAuthRevision && this.session.loggedIn && this.farm === options;
        const pluginOwnsLands = () => Boolean(this.configuredLandPlantRule() || this.configuredHelperRule()?.farm_enable);
        if (!active() || !hasFarmLandDevelopment(options, scope) || pluginOwnsLands())
            return Promise.resolve(active());
        return this.farmEngine.withOrdinaryLands(async () => {
            if (!active())
                return false;
            if (this.ordinaryLandMenuRevision === revision || pluginOwnsLands())
                return true;
            return withAutomaticWork(active, async () => {
                const { cgi, check } = this.desktopDailyContext('farm', active);
                let home = this.lastRawFarm ?? undefined;
                if (!Array.isArray(home?.farmlandStatus))
                    home = await this.readOwnFarmHome(check);
                if (!home || !Array.isArray(home.farmlandStatus))
                    return active();
                const current = () => active() && this.lastRawFarm === home && this.ordinaryLandMenuRevision !== revision;
                const result = await this.farmEngine.runLandDevelopment({
                    cgi, gamedata: this.gamedata, farm: options, rawFarmIndex: home,
                    nowSec: () => this.farmNowSec(), noteAction: label => this.noteAction(label), log: (channel, message) => this.log(channel, message),
                    canManageOwnLands: current, pluginOwnsOrdinaryLands: pluginOwnsLands,
                    refreshFarmAfterLandChange: async (check) => {
                        if (!current())
                            return;
                        const refreshed = await this.readOwnFarmHome(reply => current() && check(reply)
                            && Array.isArray(experienceReply(reply)?.farmlandStatus));
                        if (refreshed)
                            home = refreshed;
                        return refreshed;
                    },
                }, check, scope);
                return result !== false && active();
            });
        }).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended) && active())
                this.log('farm', `检查农地扩建失败：${error}`);
            return false;
        });
    }
    refreshFarmBookSeries(allowed, afterHarvest = false) {
        if (this.farmBookSeriesRequest) {
            if (!afterHarvest)
                return this.farmBookSeriesRequest;
            return this.farmBookSeriesRequest.then(keep => keep && allowed('farm') && this.refreshFarmBookSeries(allowed, true));
        }
        const series = this.gamedata.cropBookSeries?.();
        if (!afterHarvest && (!series?.size || !this.gamedata.crops.length))
            return Promise.resolve(true);
        const context = this.desktopDailyContext('farm', allowed);
        const form = { uIdx: this.session.uId, uinY: this.session.qq };
        const pending = (async () => {
            if (afterHarvest) {
                if (!context.check(await this.cgi.getUserCrop()))
                    return false;
                if (!context.check(await this.cgi.getUserCrop(false, 1)))
                    return false;
            }
            if (!series?.size || !this.gamedata.crops.length)
                return true;
            return claimFarmBookSeriesRewards({
                ...context, form, crops: this.gamedata.crops, series,
                onCoins: (coins) => {
                    const wallet = this.status.farm.wallet;
                    if (wallet?.money !== undefined)
                        this.setFarmWalletCoins(wallet, BigInt(wallet.moneyExact ?? wallet.money) + coins);
                },
            });
        })().finally(() => {
            if (this.farmBookSeriesRequest === pending)
                this.farmBookSeriesRequest = undefined;
        });
        this.farmBookSeriesRequest = pending;
        return pending;
    }
    runDesktopFarmMemberFertilizer(manual = false) {
        const revision = this.ranchAuthRevision;
        const active = () => revision === this.ranchAuthRevision && this.session.loggedIn && (manual || this.farm.autoYearTool);
        const allowed = (domain) => domain === 'farm' && active();
        return this.withSeedBagWork(() => withAutomaticWork(allowed, async () => {
            if (!active())
                return { ok: false, message: '账号未登录或普通肥自动补领已关闭' };
            const context = this.desktopDailyContext('farm', allowed);
            const home = this.lastRawFarm ?? (manual ? await this.readOwnFarmHome(context.check) : undefined);
            const buyType = farmFertilizerPrivilege(home, this.farmNowSec());
            if (buyType === undefined)
                return { ok: false, message: '自家农场未确认有效的年费黄钻或农场 VIP' };
            return fillFarmMemberFertilizer({ ...context, buyType, active });
        }).catch((error) => {
            if (error instanceof AutomaticWorkSuspended)
                return { ok: false, message: '账号授权或工作状态已变更' };
            throw error;
        }));
    }
    runDesktopFarmTributePayout(allowed) {
        if (this.farmTributePayoutRequest)
            return this.farmTributePayoutRequest;
        if (!allowed('farm'))
            return Promise.resolve(false);
        const pending = claimDesktopFarmTributeCoins({
            ...this.desktopDailyContext('farm', allowed), home: this.lastRawFarm,
        }).finally(() => {
            if (this.farmTributePayoutRequest === pending)
                this.farmTributePayoutRequest = undefined;
        });
        this.farmTributePayoutRequest = pending;
        return pending;
    }
    /** 0x70b704 runs after login and from the QQ-specific daily dispatch at 0x73274e. */
    async runDesktopFarmCouponExchange(allowed) {
        const options = this.farm;
        const threshold = experienceInteger(options.autoExchangeDqLow);
        if (!options.autoExchangeDq || threshold === undefined || threshold < 0 || threshold > 999)
            return true;
        const stored = options.autoExchangeDqTarget;
        const target = stored === '点券' || stored === '金币转点券' ? '1' : stored;
        const tier = this.gamedata.farmCouponExchangeTiers().find(({ id }) => String(id) === target);
        if (!tier)
            return true;
        const context = this.desktopDailyContext('farm', allowed);
        let proceed = true;
        const refreshHome = () => this.readOwnFarmHome((reply) => (proceed = context.check(reply)));
        const cached = this.lastRawFarm;
        const home = !cached || cached === this.farmCouponExchangeHome ? await refreshHome() : cached;
        if (!proceed || !allowed('farm'))
            return false;
        if (!home || home !== this.lastRawFarm || this.farm !== options)
            return true;
        const wallet = this.status.farm.wallet;
        if (wallet?.coupon === undefined)
            return true;
        const coupon = BigInt(wallet.couponExact ?? wallet.coupon);
        if (coupon >= BigInt(threshold) * 10000000n)
            return true;
        const reply = await withAutomaticWork(domain => allowed(domain) && this.farm === options && this.lastRawFarm === home, () => this.cgi.moneyCouponChange(tier.id)).catch((error) => {
            if (error instanceof AutomaticWorkSuspended)
                return undefined;
            throw error;
        });
        if (!reply)
            return allowed('farm');
        if (!context.check(reply))
            return false;
        this.farmCouponExchangeHome = home;
        const data = reply.data;
        if (!reply.ok || ranchInventoryInt64(data?.code) !== 1n)
            return true;
        context.note(`点券低于 ${threshold}千万 自动兑换  点券+${ranchRosterName(data?.add_coupon)}  金币-${ranchRosterName(data?.cost_money)}`);
        await refreshHome();
        return proceed && allowed('farm');
    }
    checkDesktopFarmOverflow() {
        if (!this.session.loggedIn || !this.session.uId)
            return Promise.resolve(false);
        if (this.desktopOverflowRequest)
            return this.desktopOverflowRequest;
        const revision = this.ranchAuthRevision;
        const allowed = (domain) => domain === 'farm' && this.session.loggedIn && this.ranchAuthRevision === revision;
        const pending = withAutomaticWork(allowed, () => runFarmOverflowRewards({
            ...this.desktopDailyContext('farm', allowed),
            form: { uIdx: this.session.uId, uinY: this.session.qq },
            exchangeEnabled: () => this.farm.beikeExchangeYouji,
        })).catch((error) => {
            if (allowed('farm') && !(error instanceof AutomaticWorkSuspended))
                this.log('farm', `检查体力溢出奖励失败：${error}`);
            return false;
        }).finally(() => {
            if (this.desktopOverflowRequest === pending)
                this.desktopOverflowRequest = undefined;
        });
        this.desktopOverflowRequest = pending;
        return pending;
    }
    runDesktopFarmDaily(sellWarehouse = true) {
        if (!this.session.loggedIn || !this.session.uId)
            return Promise.resolve(true);
        if (this.desktopFarmDailyRequest)
            return this.desktopFarmDailyRequest;
        const revision = this.ranchAuthRevision;
        const allowed = (domain) => domain === 'farm' && revision === this.ranchAuthRevision
            && this.session.loggedIn;
        const pending = withAutomaticWork(allowed, async () => {
            const context = this.desktopDailyContext('farm', allowed);
            const form = { uIdx: this.session.uId, uinY: this.session.qq };
            if (!await this.runDesktopFarmCouponExchange(allowed))
                return false;
            if (!await this.refreshFarmBookSeries(allowed))
                return false;
            if (this.readFarmWeeklyGiftKey && !await runFarmWeeklyGift({
                ...context, qq: this.session.qq, active: () => allowed('farm'), readKey: this.readFarmWeeklyGiftKey,
            }))
                return false;
            if (!await runFarmVipDaily({
                ...context, home: this.lastRawFarm, now: this.farmNowSec(), qq: this.session.qq,
                upgradeEnabled: () => this.farm.openViPLand,
            }))
                return false;
            if (!await this.checkDesktopFarmOverflow())
                return false;
            const magicVip = await claimDesktopMagicVip({
                cgi: this.cgi, active: () => allowed('farm'),
                onReward: (label, message) => this.logDesktopMagicReward(label, message),
            });
            if (!allowed('farm'))
                return false;
            if (magicVip.stopped?.authExpired)
                this.handleAuthExpired(magicVip.stopped.message);
            if (magicVip.stopped?.authExpired || magicVip.stopped?.banUntil || magicVip.stopped?.freqCooldownUntil)
                return false;
            if (!await runFarmDailyForge({ ...context, form, autoForge: () => !this.farm.noZhuZao }))
                return false;
            const rewards = {
                ...context, qq: this.session.qq,
                itemName: (id) => this.gamedata.crop?.(id)?.name,
                fishName: (id) => this.gamedata.fish?.(id)?.name,
            };
            const signinAllowed = (domain) => allowed(domain) && !this.farm.closeLoginSign;
            const signin = async (run) => {
                if (this.farm.closeLoginSign)
                    return true;
                try {
                    return await withAutomaticWork(signinAllowed, run);
                }
                catch (error) {
                    if (error instanceof AutomaticWorkSuspended && this.farm.closeLoginSign)
                        return allowed('farm');
                    throw error;
                }
            };
            if (!await runFarmMobileRewards(rewards) || !await signin(() => claimFarmReturnGift(context)))
                return false;
            // 0x766938 / 0x7327bf enqueue the bag job before the caller claims the atlas packs.
            this.queueDesktopLuckyBags('farm', allowed);
            for (const packid of FARM_ATLAS_ACTIVITY_PACKS) {
                const wallet = this.status.farm.wallet;
                const purchaseFarmHome = this.lastRawFarm;
                const purchaseRanchHome = this.lastRawEnter;
                const reward = await claimFarmAtlasActivityPack(context, packid);
                if (reward === false)
                    return false;
                if (reward?.field === 'money' && revision === this.ranchAuthRevision
                    && purchaseFarmHome === this.lastRawFarm && purchaseRanchHome === this.lastRawEnter) {
                    const coins = this.currentRanchPurchaseCoins();
                    if (coins !== undefined) {
                        this.ranchPurchaseCoinBalance = BigInt.asIntN(64, coins + BigInt(reward.amount));
                    }
                }
                // A newer farm home may already contain this award.
                if (!reward || !wallet || wallet !== this.status.farm.wallet)
                    continue;
                const balance = wallet[reward.field];
                if (balance === undefined)
                    continue;
                if (reward.field === 'money')
                    this.setFarmWalletCoins(wallet, BigInt(wallet.moneyExact ?? balance) + BigInt(reward.amount));
                else
                    wallet[reward.field] = balance + reward.amount;
                if (reward.field === 'exp')
                    this.status.farm.level = expToLevel(balance + reward.amount);
            }
            if (!await runFarmAssessment(rewards))
                return false;
            if (!await signin(() => runMonthlySignin(context, 'farm')))
                return false;
            if (!await this.runDesktopFarmTributePayout(allowed))
                return false;
            if (!await this.runDesktopFarmToolPacks(allowed))
                return false;
            // 0x7669d1 and 0x732835 post sales before continuing the caller's daily work.
            if (sellWarehouse && allowed('farm'))
                void this.runDesktopFarmAutoSale();
            if (this.farm.autoYearTool && farmFertilizerPrivilege(this.lastRawFarm, this.farmNowSec()) !== undefined) {
                await this.runDesktopFarmMemberFertilizer();
                if (!allowed('farm'))
                    return false;
            }
            return allowed('farm');
        }).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `农场登录日常失败：${error}`);
            return allowed('farm');
        }).finally(() => {
            if (this.desktopFarmDailyRequest === pending)
                this.desktopFarmDailyRequest = undefined;
        });
        this.desktopFarmDailyRequest = pending;
        return pending;
    }
    runDesktopFarmToolPacks(allowed) {
        if (!this.farm.autoBuy25Tool && !this.farm.autoBuy25FishTool)
            return Promise.resolve(allowed('farm'));
        return this.withSeedBagWork(async () => {
            if (!allowed('farm') || !this.session.uId)
                return false;
            return withAutomaticWork(allowed, () => buyDesktopFarmToolPacks({
                ...this.desktopDailyContext('farm', allowed), form: { uIdx: this.session.uId, uinY: this.session.qq },
                options: () => this.farm, onInsufficient: (name) => this.log('farm', `购买${name}失败（点券不足）`),
            }));
        });
    }
    queueDesktopLuckyBags(domain, allowed) {
        const active = () => allowed(domain) && !(domain === 'farm' ? this.farm.noFullBag : this.ranch.noMcFullBag);
        if (!active() || this.desktopLuckyBagRequests.has(domain))
            return;
        const pending = withAutomaticWork(allowed, () => openDesktopLuckyBags(domain, {
            ...this.desktopDailyContext(domain, allowed), active,
            fishName: (id) => this.gamedata.fish?.(id)?.name,
            animalName: (id) => this.gamedata.animal?.(id)?.name,
        })).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended) && allowed(domain)) {
                this.log(domain, `${domain === 'farm' ? '农场' : '牧场'}福袋失败：${error}`);
            }
            return false;
        }).finally(() => {
            if (this.desktopLuckyBagRequests.get(domain) === pending)
                this.desktopLuckyBagRequests.delete(domain);
        });
        this.desktopLuckyBagRequests.set(domain, pending);
    }
    desktopDailyContext(domain, allowed) {
        return {
            cgi: this.cgi,
            check: (reply) => {
                if (!allowed(domain))
                    return false;
                if (reply.authExpired)
                    this.handleAuthExpired(reply.message);
                return !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil;
            },
            note: (action, detail, message) => {
                this.noteAction(action);
                this.log(domain, message ?? (detail ? `${action} · ${detail}` : action));
            },
        };
    }
    refreshDesktopJieqi(working) {
        if (this.desktopJieqiRefresh)
            return this.desktopJieqiRefresh;
        if (!this.session.loggedIn)
            return Promise.resolve();
        this.desktopJieqiWorkInitialized ||= working;
        const allowed = this.workGate();
        const guarded = allowed('farm');
        const revision = this.ranchAuthRevision;
        const ctx = this.nativeCtx(!guarded);
        const refresh = async () => {
            const claims = await ctx.runJieqiClaims(true, working && this.farm.jieqiScoreReward, working ? 'run' : 'read');
            if (claims.stopped?.authExpired) {
                this.handleAuthExpired(claims.stopped.message);
                return;
            }
            if (!claims.home || claims.stopped)
                return;
            const orders = await ctx.runJieqiOrders(true, claims.home, working);
            if (orders.stopped?.authExpired)
                this.handleAuthExpired(orders.stopped.message);
        };
        const gate = guarded ? allowed : (domain) => domain === 'farm'
            && revision === this.ranchAuthRevision && this.session.loggedIn;
        const pending = withAutomaticWork(gate, refresh).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `刷新节气系统失败：${error}`);
        }).finally(() => {
            if (this.desktopJieqiRefresh === pending)
                this.desktopJieqiRefresh = undefined;
        });
        this.desktopJieqiRefresh = pending;
        return pending;
    }
    startDesktopFarmCalendar() {
        if (this.desktopFarmCalendar)
            return;
        this.desktopFarmDay = experienceDay(this.farmNowSec());
        this.warehouseAutoSaleAt = Date.now() + 7_200_000;
        let overflowDueAt = Date.now() + 7_200_000;
        this.desktopFarmCalendar = setInterval(() => {
            if (!this.session.loggedIn)
                return;
            try {
                this.farmPlugin?.tickCache();
            }
            catch (err) {
                this.log('farm', '保存农·功能缓存失败：' + String(err));
            }
            try {
                flushActivityCache(this.cgi, this.farmNowSec());
            }
            catch (err) {
                this.log('farm', '保存活动插件缓存失败：' + String(err));
            }
            this.checkDesktopWarehouseAutoSaleClock();
            if (Date.now() >= overflowDueAt) {
                overflowDueAt = Date.now() + 7_200_000;
                if (this.global.loginFarm || this.canWork('farm') || this.farmResourceBlock)
                    void this.checkDesktopFarmOverflow();
            }
            if (!this.global.loginFarm && !this.canWork('farm') && !this.farmResourceBlock)
                return;
            const now = this.farmNowSec();
            const day = experienceDay(now);
            if (day !== this.desktopFarmDay) {
                this.desktopFarmDay = day;
                this.runDesktopFarmRollover(day);
            }
            this.checkDesktopFarmEarlyReset(now, day);
        }, 1000);
        this.desktopFarmCalendar.unref();
    }
    checkDesktopFarmEarlyReset(now, day = experienceDay(now)) {
        if (!/^\d+$/.test(this.session.qq))
            return;
        const hour = new Date((now + 8 * 3600) * 1000).getUTCHours();
        const tick = performance.now();
        if (hour !== Number(this.session.qq.at(-1)) % 5 + 1
            || (this.desktopFarmEarlyResetTick !== undefined && tick - this.desktopFarmEarlyResetTick <= 3_600_000))
            return;
        this.desktopFarmEarlyResetTick = tick;
        // 0x7326a6 clears the dispatch flag. The early routine also posts the three farm sale tasks.
        this.farmRecoverySaleQueued = false;
        this.farmEngine.resetDailyFriendLimits(day);
        const revision = this.ranchAuthRevision;
        const allowed = (domain) => domain === 'farm' && revision === this.ranchAuthRevision && this.session.loggedIn;
        void this.refreshDesktopJieqi(this.canWork('farm')).then(async () => {
            if (!allowed('farm') || !await this.runDesktopFarmDaily() || !await this.runDesktopFarmLandDevelopment('basic', allowed))
                return;
            this.queueFarmTraining(undefined, allowed);
            await this.runDesktopFarmLandDevelopment('advanced', allowed);
        });
    }
    familyRefreshHomeReady(requestId) {
        const user = this.lastRawFarm?.user;
        return this.farmHomeAppliedId === requestId && ranchInventoryInt64(user?.exp) !== 0n;
    }
    refreshDesktopFarmFamily(trigger = 'cycle') {
        if (this.desktopFarmFamilyRefresh)
            return this.desktopFarmFamilyRefresh;
        const farm = this.farm;
        if (!this.session.loggedIn || (trigger === 'cycle' && !desktopFarmFamilyEnabled(farm)))
            return Promise.resolve();
        const phase = desktopFarmFamilyPhase(this.farmNowSec());
        if (trigger === 'cycle' && this.desktopFarmFamilyPhase === phase && this.desktopFarmFamilyOptions === farm)
            return Promise.resolve();
        const revision = this.ranchAuthRevision;
        const allowed = this.workGate();
        const active = () => this.session.loggedIn && revision === this.ranchAuthRevision && this.farm === farm
            && (trigger === 'manual' || trigger === 'login' || allowed('farm'));
        const pending = withAutomaticWork((domain) => domain === 'farm' && active(), async () => {
            const result = await runDesktopFarmFamily({
                cgi: this.cgi, options: farm, qq: this.session.qq, now: () => this.farmNowSec(), active,
                retryState: this.desktopFarmFamilyRetries,
                canExchangeContribution: () => allowed('farm'),
                onNotice: (message) => this.log('farm', message),
                onAction: (label) => { this.noteAction(label); this.log('farm', label); },
            });
            if (result?.authExpired && revision === this.ranchAuthRevision)
                this.handleAuthExpired(result.message);
            if (active()) {
                this.desktopFarmFamilyPhase = phase;
                this.desktopFarmFamilyOptions = farm;
            }
        }).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `刷新家族系统失败：${error}`);
        }).finally(() => {
            if (this.desktopFarmFamilyRefresh === pending)
                this.desktopFarmFamilyRefresh = undefined;
        });
        this.desktopFarmFamilyRefresh = pending;
        return pending;
    }
    /** TimerCheckUpdateTimer posts both domains' warehouse sale routines every two hours. */
    checkDesktopWarehouseAutoSaleClock(now = Date.now()) {
        if (this.warehouseAutoSaleAt === 0 || now < this.warehouseAutoSaleAt)
            return;
        this.warehouseAutoSaleAt = now + 7_200_000;
        if (this.global.loginFarm || this.workEnabled('farm') || this.farmResourceBlock)
            void this.runDesktopFarmAutoSale();
        if (this.global.loginRanch || this.workEnabled('ranch') || this.ranchResourceBlock)
            void this.runDesktopRanchAutoSale();
    }
    runDesktopFarmAutoSale(includeFish = true) {
        const farm = this.farm;
        const revision = this.ranchAuthRevision;
        const active = () => revision === this.ranchAuthRevision && this.session.loggedIn && this.farm === farm;
        const includesFish = includeFish && farm.autoSaleFishes;
        if (!active() || (!farm.autoSaleCrops && !farm.autoSaleSeeds && !includesFish))
            return Promise.resolve(true);
        if (this.farmAutoSaleRequest) {
            const request = this.farmAutoSaleRequest;
            if (request.farm === farm && (request.includesFish || !includesFish))
                return request.pending;
            return request.pending.then(() => active() ? this.runDesktopFarmAutoSale(includeFish) : true);
        }
        const block = this.farmResourceBlock;
        let resumed = false;
        const pending = withIndependentAutomaticWork((domain) => domain === 'farm' && active(), () => this.farmEngine.runAutoSale({
            cgi: this.cgi, gamedata: this.gamedata, farm: includeFish ? farm : { ...farm, autoSaleFishes: false }, seedLocked: this.isDesktopSeedLocked,
            log: (channel, message) => this.log(channel, message),
            onAuthExpired: (reason) => { if (active())
                this.handleAuthExpired(reason); },
            onAutoSaleCompleted: () => {
                if (!active())
                    return;
                if (farm.autoSaleCrops || farm.autoSaleSeeds)
                    this.resumeHiveFeeding();
                if (this.farmResourceBlock === block && this.resumeFarmResource())
                    resumed = true;
            },
            onFruitSaleLocked: (id) => this.removeLockedFruitFromSale(id, revision),
            onSeedPricesRead: (reply) => { if (active())
                this.rememberSeedSalePrices(reply); },
            withFruitStorage: (run) => this.withFruitStorageWork(run),
            withSeedBag: (run) => this.withSeedBagWork(run),
        })).then((keep) => {
            if (keep && resumed && active() && this.canWork('farm'))
                void this.smallLoop(['farm'], true);
            return keep;
        }).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `自动出售失败：${error}`);
            return this.session.loggedIn;
        }).finally(() => {
            if (this.farmAutoSaleRequest?.pending === pending)
                this.farmAutoSaleRequest = undefined;
        });
        this.farmAutoSaleRequest = { farm, includesFish, pending };
        return pending;
    }
    queueFarmRecoverySales() {
        if (!this.session.loggedIn || this.farmRecoverySaleQueued)
            return;
        // 0x72bc60 posts farm fruit, seeds and fish before the two pasture tasks.
        this.farmRecoverySaleQueued = true;
        if (this.farmRecoverySaleRequest)
            return this.farmRecoverySaleRequest;
        const revision = this.ranchAuthRevision;
        const active = () => revision === this.ranchAuthRevision && this.session.loggedIn;
        const pending = Promise.resolve().then(async () => {
            if (!active())
                return;
            await this.runDesktopFarmAutoSale();
            if (active() && this.global.loginRanch)
                await this.runDesktopRanchAutoSale();
        }).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended) && active())
                this.log('farm', `余额恢复出售失败：${error}`);
        }).finally(() => {
            if (this.farmRecoverySaleRequest === pending)
                this.farmRecoverySaleRequest = undefined;
        });
        this.farmRecoverySaleRequest = pending;
        return pending;
    }
    runDesktopRanchAutoSale() {
        const ranch = this.ranch;
        const revision = this.ranchAuthRevision;
        const active = () => revision === this.ranchAuthRevision && this.session.loggedIn && this.ranch === ranch;
        if (!active() || (!ranch.mcAutoSale && !ranch.mcAutoCubSale))
            return Promise.resolve(true);
        if (this.ranchAutoSaleRequest) {
            const { ranch: queuedOptions, pending } = this.ranchAutoSaleRequest;
            return queuedOptions === ranch ? pending : pending.then(() => active() ? this.runDesktopRanchAutoSale() : false);
        }
        const pending = withIndependentAutomaticWork((domain) => domain === 'ranch' && active(), () => this.ranchEngine.runAutoSale({
            ...this.domainCycleContext(), ranch, cubLocked: this.isCubLocked, active,
            cubBagSnapshot: () => this.ranchCubStockNeedsRead ? undefined : this.ranchCanClock.latestBag?.rows ?? [],
            productSnapshot: () => this.ranchProductStockNeedsRead ? undefined : this.cachedStorage.get('product') ?? [],
            onProductSaleLocked: (id) => this.removeLockedRanchProductFromSale(id, revision),
        })).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended) && active())
                this.log('ranch', `自动出售失败：${error}`);
            return false;
        }).finally(() => {
            if (this.ranchAutoSaleRequest?.pending === pending)
                this.ranchAutoSaleRequest = undefined;
        });
        this.ranchAutoSaleRequest = { ranch, pending };
        return pending;
    }
    queueRanchRecoverySales() {
        if (!this.session.loggedIn || this.ranchRecoverySaleQueued)
            return;
        // 0x6b7c94 marks the first dispatch before posting the two pasture and three farm tasks.
        this.ranchRecoverySaleQueued = true;
        if (this.ranchRecoverySaleRequest)
            return this.ranchRecoverySaleRequest;
        const revision = this.ranchAuthRevision;
        const active = () => revision === this.ranchAuthRevision && this.session.loggedIn;
        const pending = Promise.resolve().then(() => withIndependentAutomaticWork((domain) => active() && (domain === 'ranch' || this.global.loginFarm), async () => {
            if (!active())
                return;
            await this.runDesktopRanchAutoSale();
            if (active() && this.global.loginFarm)
                await this.runDesktopFarmAutoSale();
        })).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended) && active())
                this.log('ranch', `余额恢复出售失败：${error}`);
        }).finally(() => {
            if (this.ranchRecoverySaleRequest === pending)
                this.ranchRecoverySaleRequest = undefined;
        });
        this.ranchRecoverySaleRequest = pending;
        return pending;
    }
    removeLockedFruitFromSale(id, revision) {
        if (revision !== this.ranchAuthRevision || !this.session.loggedIn || !getAccountById(this.accountId))
            return;
        const saved = loadOptions(this.accountId, 'farm', FARM_DEFAULTS);
        const ids = desktopFarmSaleIds(saved.autoSaleFruitIds);
        if (!ids.delete(id))
            return;
        const autoSaleFruitIds = [...ids].join('/');
        saveOptions(this.accountId, 'farm', { ...saved, autoSaleFruitIds });
        this.farm.autoSaleFruitIds = autoSaleFruitIds;
        this.log('farm', `${this.gamedata.crop(id)?.name ?? `果实 #${id}`} 被锁定，已移入保留规则`);
    }
    removeLockedRanchProductFromSale(id, revision) {
        if (revision !== this.ranchAuthRevision || !this.session.loggedIn ||
            !ranchProductSaleIds(this.ranch.mcSaleProductIds).has(id) || !getAccountById(this.accountId))
            return;
        const saved = loadOptions(this.accountId, 'ranch', RANCH_DEFAULTS);
        const ids = ranchProductSaleIds(saved.mcSaleProductIds);
        if (!ids.delete(id))
            return;
        const mcSaleProductIds = [...ids].join('/');
        saveOptions(this.accountId, 'ranch', { ...saved, mcSaleProductIds });
        this.ranch.mcSaleProductIds = mcSaleProductIds;
        this.log('ranch', `副产品 #${id} 被锁定，已移出自动出售名单`);
    }
    runDesktopFarmRollover(day) {
        void this.runDesktopNutrientsWhileWorking();
        if (this.desktopNutrientRetry)
            clearTimeout(this.desktopNutrientRetry);
        const revision = this.ranchAuthRevision;
        this.desktopNutrientRetry = setTimeout(() => {
            void this.runDelayedFarmRollover(day, revision);
        }, Math.floor(Math.random() * 60) * 1000);
        this.desktopNutrientRetry.unref();
        if (this.desktopThursdayRefresh)
            clearTimeout(this.desktopThursdayRefresh);
        if (this.farm.hbOnlyWeekSeed && new Date(`${day}T00:00:00Z`).getUTCDay() === 4) {
            this.desktopThursdayRefresh = setTimeout(() => { void this.refreshDesktopJieqi(this.canWork('farm')); }, 5000);
            this.desktopThursdayRefresh.unref();
        }
    }
    async runDelayedFarmRollover(day, revision) {
        const active = () => this.session.loggedIn && revision === this.ranchAuthRevision && day === experienceDay(this.farmNowSec());
        if (!active())
            return;
        try {
            const stopped = await withAutomaticWork(domain => domain === 'farm' && active(), () => runDesktopFarmFamily({
                cgi: this.cgi, options: this.farm, qq: this.session.qq, now: () => this.farmNowSec(), active,
                onAction: label => { this.noteAction(label); this.log('farm', label); },
            }, 'tasks'));
            if (!active())
                return;
            if (stopped?.authExpired)
                this.handleAuthExpired(stopped.message);
            if (stopped)
                return;
            await this.runDesktopNutrientsWhileWorking();
            if (!active())
                return;
            void this.runDesktopWorkshopGifts(day, revision);
            await this.runDesktopWishList(revision);
        }
        catch (error) {
            if (active() && !(error instanceof AutomaticWorkSuspended))
                this.log('farm', `跨日农场任务失败：${error}`);
        }
    }
    /** 0x73702e queues 0x740f90 before checking NOWish. */
    async runDesktopWorkshopGifts(day, revision) {
        const uId = this.session.uId;
        const active = () => this.session.loggedIn && !!uId && this.session.uId === uId
            && revision === this.ranchAuthRevision && day === experienceDay(this.farmNowSec()) && !this.global.safeMode;
        if (!active())
            return;
        const recipients = this.farmEngine.currentFarmFriends(uId);
        try {
            await withAutomaticWork((domain) => domain === 'farm' && active(), async () => {
                for (let offset = 0; offset < recipients.length && active(); offset += 10) {
                    const uins = recipients.slice(offset, offset + 10).map((friend) => friend.qq).join(',');
                    const reply = await this.cgi.callNCOnce('NCWorkSendTimes', { uins });
                    if (!active())
                        break;
                    if (reply.authExpired)
                        this.handleAuthExpired(reply.message);
                    if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil)
                        break;
                }
            });
        }
        catch (error) {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `跨日赠送加工次数失败：${error}`);
        }
    }
    async runDesktopNutrientsWhileWorking() {
        const allowed = this.workGate();
        if (!allowed('farm'))
            return;
        this.desktopNutrientsInitialized = true;
        try {
            const result = await withAutomaticWork(allowed, () => this.nativeCtx().runNutrientTasks());
            if (result.stopped?.authExpired)
                this.handleAuthExpired(result.stopped.message);
        }
        catch (error) {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `营养液任务巡检失败：${error}`);
        }
    }
    async runYardMaintenance(treasureOptions, visitorOptions, force, desktop) {
        if (!force && !this.timeFarmAvailable)
            return { ok: true, actions: 0, summary: '等待时光农场状态' };
        const notes = [];
        const auth = this.ranchAuthRevision;
        const config = this.sharkTimeFarmRevision;
        const stopped = await this.farmEngine.timeYard.run({
            cgi: this.cgi, catalog: this.gamedata.timeGarden, now: this.farmNowSec(), timeFarmSnapshot: this.lastRawTimeLands,
            force, desktop, treasureOptions, visitorOptions, giftOptions: this.farm, autoClaimBadge: this.farm.yardAutoClaimBadge,
            onInfo: (label) => this.log('farm', label),
            onPluginHome: home => {
                if (this.session.loggedIn && auth === this.ranchAuthRevision && config === this.sharkTimeFarmRevision)
                    this.updateTimePanelYard(home);
            },
            onAction: (label) => { notes.push(label); this.noteAction(label); this.log('farm', label); },
        });
        return {
            ok: stopped === undefined, authExpired: stopped?.authExpired, actions: notes.length,
            summary: stopped?.message ?? (notes.length ? notes.join(' · ') : '无新增确认动作'),
        };
    }
    loadedSharkTimeRule() {
        const plugin = sharkTimeFarmPlugin;
        const saved = plugin ? this.sharkConfigProvider?.()[plugin.id] : undefined;
        if (!plugin || !saved?.enabled)
            return;
        return resolveStoredSharkRule(plugin, saved);
    }
    configuredSharkTimeRule() {
        const rule = this.loadedSharkTimeRule();
        return rule?.enable_time === false ? undefined : rule;
    }
    legacyJieqiStealRule() {
        return {
            jq_steal_enable: this.farm.jqStealEnable,
            jq_steal_plans: sharkTimeFarmPlugin?.defaultRule.jq_steal_plans,
            jq_steal_friends: String(this.farm.jqStealFriends || '').replace(/[;；/|]+/g, ','),
            jq_steal_other_hour: this.farm.jqStealOtherHour,
        };
    }
    timeYardUsesPluginVisitorRules() {
        return this.farm?.yardUsePluginVisitorRules === true || this.configuredSharkTimeRule() !== undefined;
    }
    async withFarmPluginCall(run) {
        this.farmPluginCalls++;
        try {
            return await run();
        }
        finally {
            this.farmPluginCalls--;
        }
    }
    prepareFarmPluginHost() {
        const now = Date.now();
        const reloaded = this.farmPluginRestartAt !== undefined;
        if (this.farmPluginRestartAt !== undefined && now < this.farmPluginRestartAt)
            return true;
        if (reloaded && (this.farmPluginCalls || this.farmPlugin?.shopSyncing()))
            return false;
        this.farmPlugin = this.loadFarmPlugin(reloaded);
        this.farmPluginRestartAt = sharkHostRestartAt(this.session.qq || this.session.uId, farmFunctionsPlugin.dir, 'newday', now);
        this.farmPluginRetryAt = 0;
        return true;
    }
    loadFarmPlugin(reloaded = false) {
        return createFarmPlugin({
            cgi: this.cgi, now: () => this.farmNowSec(),
            identity: () => ({ uid: this.session.uId || this.session.qq, qq: this.session.qq,
                vipLevel: farmShopPrivileges(this.lastRawFarm, this.farmNowSec()).vipLevel }),
            log: text => this.log('farm', text),
            expired: reason => this.handleAuthExpired(reason),
            readCache: () => loadOptions(this.accountId, 'farmPlugin01', { data: {} }).data,
            saveCache: data => saveOptions(this.accountId, 'farmPlugin01', { data }),
            crops: () => this.gamedata.crops,
            otherConfig: key => this.gamedata.farmPluginConfig(key),
            itemName: (type, id) => type === 37 ? this.gamedata.familyToolNames[id]
                : type === 25 ? this.gamedata.fish(id)?.name : [1, 5].includes(type) ? this.gamedata.crop(id)?.name : undefined,
            lock: (key, run) => key === 'qt' ? this.withDeepSea(run) : key === 'wish' ? this.withWishTree(run) : key === 'xiaotan' ? this.farmEngine.withStall(run) : run(),
        }, reloaded);
    }
    farmPluginContext(manual) {
        const runtime = this.farmPlugin ??= this.loadFarmPlugin();
        const revision = this.farmPluginRevision, allowed = this.workGate();
        const active = () => this.session.loggedIn && revision === this.farmPluginRevision
            && this.farmPlugin === runtime && (manual || allowed('farm'));
        return { runtime, active, observe: (key, work) => runtime.observe(key, active, work) };
    }
    async farmPluginAction(action, key) {
        if (!this.session.loggedIn)
            throw Error('账号未登录');
        const p = farmFunctionsPlugin;
        const saved = this.sharkConfigProvider?.()[p.id];
        if (!saved?.enabled && !['status', 'history', 'crops', 'formulas'].includes(action))
            throw Error('请先启用插件');
        if (saved?.enabled)
            this.prepareFarmPluginHost();
        const rule = resolveStoredSharkRule(p, saved);
        const { runtime, active } = this.farmPluginContext(true);
        if (action === 'start') {
            if (!key || !runtime.resetManualClock(key))
                return { ok: false, msg: '未知模块' };
            void this.farmPluginAction('run', key).catch(error => this.log('farm', `农•功能[${key}]手动执行异常[${error}]`));
            return { ok: true, started: true };
        }
        if (action === 'run') {
            if (key === 'transport' || key === 'sfm' || key === 'bee' || key === 'fish') {
                const switchKey = { transport: 'enable_transport', sfm: 'enable_sfm', bee: 'enable_bee', fish: 'enable_fish' }[key];
                const isolated = { ...rule };
                for (const name of Object.keys(isolated))
                    if (name.startsWith('enable_') || name === 'pkg_auto_open')
                        isolated[name] = false;
                isolated[switchKey] = rule[switchKey];
                return this.runShark(p.id, isolated, true);
            }
            if (!key)
                throw Error('请选择模块');
            return this.withFarmPluginCall(() => runtime.run(rule, active, true, key));
        }
        return this.withFarmPluginCall(() => runtime.panel(rule, active, action, key));
    }
    configuredSharkFarmRule() {
        const saved = this.sharkConfigProvider?.()[farmFunctionsPlugin.id];
        if (saved?.enabled)
            return resolveStoredSharkRule(farmFunctionsPlugin, saved);
    }
    async farmHelperPanelAction(view, input) {
        const panel = this.helperPanel, auth = this.ranchAuthRevision, now = () => this.farmNowSec();
        const active = () => panel === this.helperPanel && auth === this.ranchAuthRevision && this.session.loggedIn;
        if (!active())
            return { ok: false, blocked: true, summary: '请先授权登录' };
        return withAutomaticWork(domain => domain === 'farm' && active(), () => panel.run(view, input, {
            call: async (path, data) => {
                const reply = await this.cgi.callShark('nc', path, data);
                if (reply.authExpired && active())
                    this.handleAuthExpired(reply.message);
                return reply;
            }, now, qq: this.session.qq,
            farm: this.helperWork.farmPanel ?? null, seasonal: this.helperWork.seasonalPanel, crops: this.gamedata.crops, tools: this.gamedata.gardenTools,
            gardenSnapshot: () => this.configuredHelperRule()?.garden_enable ? this.helperGarden.panelSnapshot : undefined,
            rule: this.configuredHelperRule() ?? sharkFarmHelperPlugin.defaultRule, cache: { get: k => {
                    const item = loadOptions(this.accountId, 'farmHelperCache.' + (this.session.uId || this.session.qq), EMPTY_HELPER_CACHE)[k];
                    return item && now() < item.until ? item.value : undefined;
                } },
        }));
    }
    checkGuardRestart(manual = false, report = true) {
        if (this.guardEnabled === false || !this.session.loggedIn
            || Date.now() < (this.sharkRestartAt.get(GUARD_PLUGIN_ID) ?? 0)
            || (!manual && !this.workGate()('farm')))
            return;
        this.guardEnabled ??= Boolean(this.sharkConfigProvider?.()?.[GUARD_PLUGIN_ID]?.enabled);
        if (!this.guardEnabled)
            return;
        reloadGuardWhenIdle(this.cgi, () => {
            const next = sharkHostRestartAt(this.session.qq || this.session.uId, guardPlugin.dir, 'random', Date.now());
            this.sharkRestartAt.set(GUARD_PLUGIN_ID, next);
            if (report) {
                const rule = this.sharkConfigProvider?.()?.[GUARD_PLUGIN_ID]?.rule ?? {};
                void this.runShark(GUARD_PLUGIN_ID, rule, true).then(result => this.onSharkRunResult?.(GUARD_PLUGIN_ID, result))
                    .catch(error => this.log('farm', '守卫装备启动失败：' + String(error)));
            }
        });
    }
    checkHelperRestart() {
        const plugin = sharkFarmHelperPlugin;
        if (!plugin || !this.configuredHelperRule() || !this.workGate()('farm'))
            return;
        const now = Date.now();
        if (this.helperRestartAt && now < this.helperRestartAt)
            return;
        if (this.helperRestartAt) {
            if (this.helperQueued.size || this.helperGardenQueued || this.farmHelperFriendBusy ||
                this.farmHelperVipRunning || this.helperImmortals.running)
                return;
            this.onSharkConfigChanged(plugin.id);
        }
        this.helperRestartAt = sharkHostRestartAt(this.session.qq || this.session.uId, plugin.dir, 'random', now);
    }
    configuredHelperRule() {
        if (this.helperRule === undefined) {
            const plugin = sharkFarmHelperPlugin, saved = plugin && this.sharkConfigProvider?.()?.[plugin.id];
            this.helperRule = plugin && saved?.enabled ? resolveStoredSharkRule(plugin, saved) : null;
        }
        return this.helperRule ?? undefined;
    }
    async runHelperLane(lane, rule, manual, dailyOnly = false) {
        const idle = { ok: true, actions: 0, summary: '', authExpired: false };
        if (this.helperQueued.has(lane) || (!manual && !this.helperWork.due(lane, this.farmNowSec())))
            return idle;
        this.helperQueued.add(lane);
        const runner = this.helperWork, auth = this.ranchAuthRevision, allowed = this.workGate();
        const active = () => runner === this.helperWork && auth === this.ranchAuthRevision && this.session.loggedIn && (manual || allowed('farm'));
        const now = () => this.farmNowSec(), day = experienceDay(now());
        const run = () => withAutomaticWork(domain => domain === 'farm' && active(), () => runner.step(lane, rule, {
            cgi: this.cgi, qq: this.session.qq, uid: this.session.uId || this.session.qq, now, active,
            vipLevel: () => farmShopPrivileges(this.lastRawFarm, now()).vipLevel,
            vipUntil: () => Number(this.lastRawFarm?.user?.last_t) || 0,
            dailyOnly, crops: this.gamedata.crops, timeCropIds: this.gamedata.timeCropIds,
            readCache: () => loadOptions(this.accountId, 'farmHelperCache.' + (this.session.uId || this.session.qq), EMPTY_HELPER_CACHE),
            saveCache: state => { if (active())
                saveOptions(this.accountId, 'farmHelperCache.' + (this.session.uId || this.session.qq), state); },
            nutrients: () => this.nutrientTasks.run({ cgi: this.cgi, source: 'shark', tasks: !!rule.farm_yingyangye_task,
                free: !!rule.farm_yingyangye_freebuy, active, now, onAction: s => this.noteAction(s) }),
            train: async (land, home) => {
                const seedLocked = () => this.isDesktopSeedLocked('plant', 40);
                if (seedLocked() || this.experienceLimits.isFull('farmHelper', day) || this.ordinaryLandMenuRevision === auth)
                    return;
                return runFarmHelperExperience({ cgi: this.cgi, owner: this.session.uId || this.session.qq, home,
                    plot: { place: Number(land.landid), crop: Number(land.a), stage: Number(land.b) },
                    active: () => active() && experienceDay(now()) === day, seedLocked, seedPrice: this.gamedata.crop(40)?.seedPrice,
                    check: r => active() && !r.authExpired && !r.banUntil && !r.freqCooldownUntil,
                    onCap: () => { if (active())
                        this.experienceLimits.set('farmHelper', day, true); } });
            },
            log: s => this.log('farm', s),
        }, manual));
        try {
            return lane === 'ordinary' ? await this.withFruitStorageWork(() => this.farmEngine.withOrdinaryLands(run)) : await run();
        }
        finally {
            this.helperQueued.delete(lane);
        }
    }
    async checkHelperLane(lane) {
        if (this.helperQueued.has(lane) || !this.helperWork.due(lane, this.farmNowSec()) || !this.workGate()('farm'))
            return;
        const rule = this.configuredHelperRule();
        if (!rule || !(lane === 'ordinary' ? rule.farm_enable : rule.jieqi_enable && (lane !== 'steal' || rule.steal_seed)))
            return;
        try {
            const round = await this.runHelperLane(lane, rule, false);
            if (round.authExpired)
                this.handleAuthExpired(round.summary);
            else if (!round.ok)
                this.log('farm', round.summary);
        }
        catch (error) {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `农场助手运行失败：${error}`);
        }
    }
    runHelperImmortals(rule, manual) {
        const runner = this.helperImmortals, auth = this.ranchAuthRevision, allowed = this.workGate();
        const active = () => this.session.loggedIn && runner === this.helperImmortals &&
            auth === this.ranchAuthRevision && (manual || allowed('farm'));
        return withAutomaticWork(domain => domain === 'farm' && active(), () => runner.run(rule, this.cgi, () => this.farmNowSec(), manual, undefined, message => {
            if (active())
                this.log('farm', message);
        }));
    }
    async checkHelperImmortals() {
        const rule = this.configuredHelperRule();
        if (!rule?.xiaoxian_enable || !this.helperImmortals.due(this.farmNowSec()) || !this.workGate()('farm'))
            return;
        try {
            const round = await this.runHelperImmortals(rule, false);
            if (round.authExpired)
                this.handleAuthExpired(round.summary);
            else if (!round.ok && round.summary)
                this.log('farm', round.summary);
        }
        catch (error) {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `小仙巡检失败：${error}`);
        }
    }
    async runHelperGarden(rule, manual, allowWarehouseSale = true) {
        if (this.helperGardenQueued)
            return { ok: true, actions: 0, summary: '', authExpired: false };
        this.helperGardenQueued = true;
        const garden = this.helperGarden, version = this.farmHelperVipRevision, auth = this.ranchAuthRevision;
        const allowed = this.workGate();
        const active = () => this.session.loggedIn && version === this.farmHelperVipRevision &&
            garden === this.helperGarden && auth === this.ranchAuthRevision && (manual || allowed('farm'));
        try {
            return await this.farmEngine.withVipLands(() => withAutomaticWork(domain => domain === 'farm' && active(), () => garden.step(rule, {
                active, allowWarehouseSale,
                call: (path, data) => this.cgi.callShark('nc', path, data), now: () => this.helperGardenNowMs() / 1000,
                vipUntil: () => Number(this.lastRawFarm?.user?.last_t) || 0,
                tools: this.gamedata.gardenTools, log: msg => this.log('farm', msg),
            }, manual)));
        }
        finally {
            this.helperGardenQueued = false;
        }
    }
    helperGardenNowMs() { return this.session.farmNow?.() ?? this.session.now(); }
    async checkHelperGarden() {
        const allowed = this.workGate();
        const garden = this.helperGarden;
        if (this.helperGardenTimer || this.helperGardenQueued || !allowed('farm') || !garden.due(this.helperGardenNowMs() / 1000))
            return;
        const rule = this.configuredHelperRule();
        if (!rule?.garden_enable)
            return;
        try {
            const result = await this.runHelperGarden(rule, false);
            if (result.ok && result.actions && garden === this.helperGarden && allowed('farm')) {
                const delayMs = Math.max(0, Math.round(garden.nextWakeSeconds * 1000) - this.helperGardenNowMs());
                this.helperGardenTimer = setTimeout(() => {
                    this.helperGardenTimer = undefined;
                    if (garden === this.helperGarden && allowed('farm'))
                        void this.checkHelperGarden();
                }, delayMs);
            }
            if (result.authExpired)
                this.handleAuthExpired(result.summary);
            else if (result.actions || !result.ok)
                this.log('farm', result.summary);
        }
        catch (error) {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `VIP 花园巡检失败：${error}`);
        }
    }
    async runHelperFriendRound(rule, manual) {
        const idle = { ok: true, actions: 0, summary: '好友农场等待下轮' };
        if (this.farmHelperFriendBusy || (!manual && Date.now() < this.farmHelperFriendWake))
            return idle;
        const version = this.farmHelperVipRevision, auth = this.ranchAuthRevision;
        const allowed = this.workGate();
        const current = () => version === this.farmHelperVipRevision && auth === this.ranchAuthRevision && this.session.loggedIn;
        const interval = Number(rule.friend_farm_interval) || 1800;
        this.farmHelperFriendBusy = true;
        let backoff = 0;
        try {
            return await withAutomaticWork(domain => current() && domain === 'farm' && (manual || allowed('farm')), () => runHelperFriends(this.cgi, this.session.qq, rule));
        }
        catch (error) {
            if (!(error instanceof AutomaticWorkSuspended))
                backoff = 900;
            throw error;
        }
        finally {
            this.farmHelperFriendBusy = false;
            if (current())
                this.farmHelperFriendWake = Date.now() + (Math.max(1, interval) + backoff) * 1000;
        }
    }
    async checkHelperFriendRound() {
        if (this.farmHelperFriendBusy || Date.now() < this.farmHelperFriendWake || !this.workGate()('farm'))
            return;
        const rule = this.configuredHelperRule();
        if (!rule?.friend_farm_enable)
            return;
        try {
            const result = await this.runHelperFriendRound(rule, false);
            if (result.authExpired)
                this.handleAuthExpired(result.summary);
            else
                this.log('farm', result.summary);
        }
        catch (error) {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `好友农场执行失败：${error}`);
        }
    }
    configuredFarmHelperVipRule() {
        const plugin = sharkFarmHelperPlugin;
        const saved = plugin ? this.sharkConfigProvider?.()[plugin.id] : undefined;
        return (plugin && saved?.enabled ? farmHelperVipRule(resolveStoredSharkRule(plugin, saved)) : undefined)
            ?? legacyFarmHelperVipRule(this.farm);
    }
    configuredFarmHelperExpMode() {
        const plugin = sharkFarmHelperPlugin;
        const saved = plugin ? this.sharkConfigProvider?.()[plugin.id] : undefined;
        if (!plugin || !saved?.enabled)
            return farmHelperExpMode(this.farm.farmExpMode);
        const rule = resolveStoredSharkRule(plugin, saved);
        const mode = farmHelperExpMode(rule.farm_exp_mode);
        if (rule.farm_enable !== false && !(mode === 'after_scarify' && rule.scarify_refuse === true))
            return mode;
    }
    async runFarmHelperVip(manual, options) {
        const idle = { ok: true, actions: 0, summary: 'VIP土地暂无待执行动作' };
        const now = () => this.farmNowSec();
        if (!manual && (this.farmHelperVipRunning || this.farmHelperVipWake > now()))
            return idle;
        const rule = options ? farmHelperVipRule(options) : this.configuredFarmHelperVipRule();
        if (!rule)
            return idle;
        const auth = this.ranchAuthRevision;
        const config = this.farmHelperVipRevision;
        const workAllowed = this.workGate();
        const active = () => this.session.loggedIn && this.ranchAuthRevision === auth && this.farmHelperVipRevision === config
            && (manual || workAllowed('farm'));
        if (!active())
            return idle;
        if (!manual)
            this.farmHelperVipRunning = true;
        try {
            return await this.farmEngine.withVipLands(async () => {
                if (!active() || (!manual && this.farmHelperVipWake > now()))
                    return idle;
                const round = await runFarmHelperVipRound(rule, {
                    uid: this.session.uId || this.session.qq,
                    call: (realm, endpoint, fields) => this.cgi.callShark(realm, endpoint, fields),
                    now, active,
                    cropGrowth: (crop) => this.gamedata.crop(crop)?.growthStageSeconds,
                    timeCropIds: this.gamedata.timeCropIds,
                    load: () => loadOptions(this.accountId, 'farmHelperVip', EMPTY_FARM_HELPER_VIP_STATE),
                    save: (state) => { if (active() && getAccountById(this.accountId))
                        saveOptions(this.accountId, 'farmHelperVip', state); },
                    onAction: (label) => {
                        this.farmHelperVipWriteRevision++;
                        this.noteAction(label);
                        this.log('farm', `[农场助手] ${label}`);
                    },
                });
                if (round.actions && round.ok && active()) {
                    await this.readOwnFarmHome(reply => {
                        if (reply.authExpired && active())
                            this.handleAuthExpired(reply.message);
                        return active() && !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil;
                    });
                }
                if (active())
                    this.farmHelperVipWake = round.nextWake ?? now() + 900;
                return round;
            });
        }
        finally {
            if (!manual)
                this.farmHelperVipRunning = false;
        }
    }
    async checkFarmHelperVip() {
        const allowed = this.workGate();
        if (!allowed('farm'))
            return;
        try {
            const result = await withAutomaticWork(allowed, () => this.runFarmHelperVip(false));
            if (result.authExpired)
                this.handleAuthExpired(result.summary);
            else if (!result.ok)
                this.log('farm', `[农场助手] ${result.summary}`);
        }
        catch (error) {
            if (!(error instanceof AutomaticWorkSuspended)) {
                this.farmHelperVipWake = this.farmNowSec() + 900;
                this.log('farm', `VIP土地巡检失败：${error}`);
            }
        }
    }
    farmPluginPending = new Set();
    farmPluginRetryAt = 0;
    farmPluginTick() {
        void this.scanSharkFarmFunctions().catch(error => {
            this.farmPluginRetryAt = this.farmNowSec() + 600;
            this.log('farm', '农·功能主循环异常，600秒后重试 ' + error);
        });
    }
    async scanSharkFarmFunctions() {
        const rule = this.configuredSharkFarmRule();
        if (!rule || !this.workGate()('farm') || !this.session.loggedIn)
            return;
        if (!this.prepareFarmPluginHost() || this.farmNowSec() < this.farmPluginRetryAt)
            return;
        const plugin = farmFunctionsPlugin;
        const gates = ['pkg_auto_open', 'enable_stat', 'enable_transport', 'enable_sfm', 'enable_bee', 'enable_xiaotan', 'enable_sm', 'enable_wish',
            'enable_xiaowu', 'enable_exchange', 'enable_fish', 'enable_xiaoxian', 'enable_qt'];
        if (rule.pkg_auto_open !== true)
            this.farmPlugin?.resetPackageClock();
        const started = [];
        for (const gate of gates) {
            if (!farmPluginGateEnabled(rule, gate) || this.farmPluginPending.has(gate))
                continue;
            const selected = { ...rule };
            for (const other of gates)
                selected[other] = gate === other;
            this.farmPluginPending.add(gate);
            const { active } = this.farmPluginContext(false);
            const task = withAutomaticWork(domain => active() && this.workGate()(domain), () => this.runShark(plugin.id, selected))
                .catch(error => {
                if (active() && !(error instanceof AutomaticWorkSuspended)) {
                    this.log('farm', '农·功能调度异常 ' + gate + ' ' + error);
                }
            }).finally(() => this.farmPluginPending.delete(gate));
            started.push(task);
        }
        await Promise.all(started);
    }
    /** 读取原生融合板块（矿山 / 魔法池扩展 / 灵宝 / 家族 / 活动 / 牧场家族 / 老农梦境 / 精灵扩展）实时数据 */
    getGemPanel() { return gemPanelSnapshot(this.cgi); }
    getGemPanelTypes() { return gemPanelTypes(this.cgi); }
    async getNativeModule(module) {
        if (!this.session.loggedIn) {
            return {
                ok: false,
                module,
                updatedAt: Date.now(),
                message: '账号未登录，请先扫码授权',
                metrics: [],
                rows: [],
                columns: ['项目', '数据', '详情', '状态'],
            };
        }
        const snapshot = await fetchNativeModuleSnapshot(module, this.nativeCtx());
        if (module === 'jieqi') {
            const rule = this.configuredSharkTimeRule() ?? this.legacyJieqiStealRule();
            const item = snapshot.rows.find(({ id }) => id === 'jq-steal');
            if (item) {
                const steal = this.sharkJieqiSteal.snapshot('desktop');
                item.col1 = `今日已确认 ${steal.confirmed} 颗`;
                item.col2 = `已扫描 ${steal.scanned} 位 · 监视 ${steal.watching} 块`
                    + (steal.remaining.length ? ` · 剩余额度 ${steal.remaining.join('/')}` : '');
                item.status = steal.complete ? '今日完成' : steal.running ? '正在巡检' : rule.jq_steal_enable ? '待自动巡检' : '待手动启动';
            }
        }
        return snapshot;
    }
    async getZxzPanel(view) {
        const result = await readZxzPanel(this.nativeCtx(true), view);
        if (result.authExpired)
            this.handleAuthExpired('诛仙阵登录态失效');
        return result;
    }
    async getZxzTeamConfig(team, outfit, onlyEquip) {
        const result = await readZxzTeamConfig(this.nativeCtx(true), team, outfit, onlyEquip);
        if (result.authExpired)
            this.handleAuthExpired('诛仙阵登录态失效');
        return result;
    }
    getDragonGateHelp() {
        return readDragonGateHelp(this.nativeCtx(true));
    }
    /** 执行原生融合板块单项或批量动作 */
    async runNativeModuleAction(module, action, payload = {}) {
        if (!this.session.loggedIn) {
            return {
                ok: false,
                module,
                action,
                actions: 0,
                message: '账号未登录，请先扫码授权',
            };
        }
        if (module === 'jieqi' && action === 'steal') {
            const started = this.startManualJieqiSteal(true);
            return { module, action, ok: started, actions: 0, message: started ? '节气偷种巡检已启动' : '今日已完成或正在巡检' };
        }
        const revision = this.ranchAuthRevision;
        const perform = () => executeNativeModuleAction(module, action, this.nativeCtx(true), payload);
        const result = module === 'mp_gem_yanling' && action.startsWith('gem_')
            ? await withAutomaticWork(() => this.session.loggedIn && revision === this.ranchAuthRevision, perform)
            : await perform();
        if (result.ok && ((module === 'jieqi' && action === 'run')
            || (module === 'farm_ext' && (action === 'run' || action === 'jieqi'))) && this.startManualJieqiSteal(false)) {
            result.message += ' · 节气偷种巡检已启动';
        }
        return result;
    }
    startManualJieqiSteal(force) {
        const rule = this.configuredSharkTimeRule() ?? this.legacyJieqiStealRule();
        const revision = this.sharkTimeFarmRevision;
        const active = () => this.session.loggedIn && revision === this.sharkTimeFarmRevision;
        const task = this.sharkJieqiSteal.start(rule, active, force);
        if (!task)
            return false;
        void task.then((result) => this.reportJieqiSteal(result, active)).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `[节气偷种] 手动巡检失败：${error}`);
        });
        return true;
    }
    /** 读取「互动活动」112 项农牧活动实时快照 */
    getActivitiesSnapshot() {
        return getAccountActivitiesSnapshot(this.nativeCtx());
    }
    /** 执行农场活动 / 牧场活动 / 全部活动或单项活动 */
    async runActivities(domain = 'all', activityId) {
        if (!this.session.loggedIn) {
            return { actions: 0, summary: '账号未登录，请先扫码授权', claimedNames: [], authExpired: false };
        }
        const res = await runAccountActivities(this.nativeCtx(true), domain, activityId);
        if (res.authExpired)
            this.handleAuthExpired(res.summary);
        return res;
    }
    clearYesterdayStats() {
        this.opCount = 0;
        this.status.opCount = 0;
        this.log('system', '清空昨日统计数据');
    }
    restNow(seconds = 300) {
        if (this.status.onlineSince === null || !this.session.loggedIn)
            return;
        this.log('system', `休息 ${seconds} 秒（休息完毕，开启工作）`);
        this.rest(seconds);
    }
    monitor(on) {
        if (on) {
            this.status.state = 'monitoring';
            this.status.stateText = STATE_TEXT.monitoring;
            this.log('system', '监控中……');
            this.advanceWorkSchedule();
        }
        else if (this.status.state === 'monitoring') {
            if (!this.session.hasCredentials())
                this.needLogin();
            else if (this.status.onlineSince !== null) {
                this.status.state = 'working';
                this.status.stateText = STATE_TEXT.working;
                this.log('system', '开始工作');
                this.advanceWorkSchedule();
                void this.smallLoop(WORK_DOMAINS, true);
            }
            else {
                this.status.state = 'idle';
                this.start();
            }
        }
    }
    needLogin() {
        this.handleAuthExpired('登录超时，请重新扫码授权');
    }
    noteAction(what) {
        this.opCount++;
        this.lastAction = what;
        this.status.opCount = this.opCount;
        this.status.lastAction = what;
        const now = Date.now();
        this.freqWindow.push(now);
        this.freqWindow = this.freqWindow.filter(t => now - t < 60_000);
        if (this.global.antiFreqGuard && this.freqWindow.length > 40) {
            this.log('system', '警告：操作频率过快，可以关闭不必要的扫描');
            this.freqWindow = this.freqWindow.slice(-10);
            this._freqWarns++;
            if (this._freqWarns >= 2) {
                this.log('system', '防降级自动退出农场');
                this._freqWarns = 0;
                this.stop();
            }
        }
        else if (this.freqWindow.length < 20) {
            this._freqWarns = 0;
        }
    }
    start(domain) {
        if (!this.session.loggedIn || !this.session.hasCredentials()) {
            this.log('system', '账号授权已失效，请先重新扫码授权');
            return;
        }
        // The login calendar stays active after an explicit work stop. Register outside work callbacks.
        this.startDesktopFarmCalendar();
        if (this.status.state !== 'idle' && this.status.state !== 'striking') {
            if (!domain || this.workEnabled(domain))
                return;
            this.manualWork[domain] = true;
            if (domain === 'farm') {
                delete this.status.farm.plantingStopReason;
                this.resumeHiveFeeding();
            }
            const now = Date.now();
            this.armExitOnStart(domain, now);
            this.advanceWorkSchedule(now);
            this.log(domain, '开始工作');
            void this.smallLoop([domain], true);
            return;
        }
        this.endScheduledWork({ keepJieqiSteal: this.status.state === 'idle' });
        if (domain)
            this.manualWork = { farm: domain === 'farm', ranch: domain === 'ranch' };
        if (domain !== 'ranch') {
            delete this.status.farm.plantingStopReason;
            this.resumeHiveFeeding();
        }
        this.status.state = 'working';
        this.status.stateText = STATE_TEXT.working;
        const now = Date.now();
        this.status.onlineSince = now;
        // QQHelper 两个启动回调都给同一个 ExitApp 计时器赋值，后启动的一侧覆盖先启动的一侧。
        for (const current of WORK_DOMAINS)
            if (this.workEnabled(current))
                this.armExitOnStart(current, now);
        if (this.deferredExitDomain) {
            this.armScheduledExit(this.deferredExitDomain, now);
            this.deferredExitDomain = undefined;
        }
        this.advanceWorkSchedule(now);
        this.log(domain ?? 'system', '开始工作');
        this.scheduleLoops();
    }
    stop(domain) {
        if (domain !== 'ranch') {
            clearTimeout(this.helperGardenTimer);
            this.helperGardenTimer = undefined;
        }
        if (domain !== 'ranch')
            this.invalidateLandPlantCallbacks();
        if (domain !== 'ranch')
            this.farmFrequency.dismissWarning();
        if (domain !== 'farm')
            this.ranchFrequency.dismissWarning();
        if (domain === 'farm')
            this.farmResourceBlock = undefined;
        if (domain === 'ranch')
            this.ranchResourceBlock = undefined;
        if (domain && !this.workPhase[domain]) {
            if (domain === 'farm')
                this.sharkJieqiSteal.invalidateScan();
            return;
        }
        if (domain && WORK_DOMAINS.some((other) => other !== domain && this.workPhase[other])) {
            if (domain === 'farm') {
                this.sharkTimeFarm.invalidateWake();
                this.sharkJieqiSkills.resetClock();
                this.sharkJieqiSteal.invalidateScan();
            }
            this.manualWork[domain] = false;
            this.pendingDomains.delete(domain);
            this.advanceWorkSchedule();
            this.log(domain, '已停止工作');
            return;
        }
        this.endScheduledWork();
        this.deferredExitDomain = undefined;
        this.status.state = 'idle';
        this.status.stateText = STATE_TEXT.idle;
        this.status.onlineSince = null;
        this.status.shutdownIn = null;
        this.log(domain ?? 'system', '是否退出 → 已停止工作');
    }
    rest(seconds) {
        if (this.status.onlineSince === null || !Number.isFinite(seconds) || seconds <= 0)
            return;
        const now = Date.now();
        this.manualRestEndsAt = now + seconds * 1000;
        this.advanceWorkSchedule(now);
    }
    strike(reason) {
        this.status.state = 'striking';
        this.status.stateText = reason;
        this.log('system', reason);
        this.advanceWorkSchedule();
    }
    pauseFarmResource(reason) {
        if (!this.session.loggedIn || this.farmResourceBlock)
            return;
        this.farmResourceBlock = { reason };
        const phase = this.workPhase.farm;
        if (phase)
            phase.revision = ++this.phaseRevision;
        this.pendingDomains.delete('farm');
        this.advanceWorkSchedule();
        this.log('farm', `${reason}，农场已暂停。刷新数据或出售农场库存后继续。`);
    }
    handleFarmFundsShortage(reason) {
        if (this.queueFarmRecoverySales()) {
            this.log('farm', `${reason}，已检查自动出售设置。`);
            return;
        }
        this.pauseFarmResource(reason);
    }
    resumeFarmResource() {
        if (this.queueFarmRecoverySales())
            return false;
        this.farmEngine.workshopUpgradeFundsBlocked = false;
        if (!this.farmResourceBlock)
            return false;
        this.farmResourceBlock = undefined;
        delete this.status.farm.plantingStopReason;
        this.advanceWorkSchedule();
        return true;
    }
    canFinishPausedFarmFish(workRevision) {
        const retry = this.farmFishRetry.getStore();
        const phase = this.workPhase.farm;
        return !!retry?.running && retry.block === this.farmResourceBlock && retry.options === this.farm
            && retry.authRevision === this.ranchAuthRevision && retry.workRevision === workRevision
            && phase?.state === 'working' && phase.revision === retry.pausedRevision
            && this.session.loggedIn && this.manualRestEndsAt === null && this.workEnabled('farm')
            && (this.status.state === 'working' || this.status.state === 'resting');
    }
    async retryPausedFarmFish(authRevision, workRevision, retry) {
        const block = this.farmResourceBlock;
        const pausedRevision = this.workPhase.farm?.revision;
        if (!block || pausedRevision === undefined)
            return;
        const purchase = { block, authRevision, workRevision, pausedRevision, options: this.farm, running: true };
        try {
            return await this.farmFishRetry.run(purchase, () => withAutomaticWork((domain, action) => domain === 'farm' && action === 'BuyFish' && this.canFinishPausedFarmFish(workRevision), retry));
        }
        finally {
            purchase.running = false;
        }
    }
    pauseRanchResource(reason) {
        const phase = this.workPhase.ranch;
        const round = this.ranchResourceRound.getStore();
        if (!phase || !round || !this.canWork('ranch'))
            return;
        if (this.queueRanchRecoverySales())
            return;
        phase.revision = ++this.phaseRevision;
        this.ranchResourceBlock = { reason, round, pausedRevision: phase.revision };
        this.pendingDomains.delete('ranch');
        this.advanceWorkSchedule();
        this.log('ranch', `${reason}，牧场已暂停。刷新牧场或出售牧场库存后继续。`);
    }
    handleRanchFundsShortage(reason) {
        const revision = this.ranchAuthRevision;
        const active = () => revision === this.ranchAuthRevision && this.canWork('ranch');
        if (active()) {
            void this.withRanchResourceRound(revision, active, async () => {
                this.pauseRanchResource(reason);
                return false;
            });
        }
        else {
            void this.queueRanchRecoverySales();
        }
    }
    resumeRanchResource() {
        if (this.queueRanchRecoverySales())
            return false;
        if (!this.ranchResourceBlock)
            return false;
        this.ranchResourceBlock = undefined;
        this.advanceWorkSchedule();
        return true;
    }
    runRanchWindowSale(active, sell) {
        return withAutomaticWork(domain => domain === 'ranch' && active(), sell).catch(error => {
            if (error instanceof AutomaticWorkSuspended)
                return undefined;
            throw error;
        });
    }
    async withRanchCubSale(sell, fromWindow) {
        const revision = this.ranchAuthRevision;
        const result = await withRanchStorage(this.cgi, async () => {
            const block = this.ranchResourceBlock;
            let refreshed = false;
            let interrupted = false;
            try {
                const { message, stopped } = await sell();
                interrupted = stopped !== undefined && !ranchSaleCanContinue(stopped);
                if (!fromWindow || interrupted || !this.session.loggedIn || revision !== this.ranchAuthRevision)
                    return { message };
                const bag = await this.mcBagData('cubs').catch(() => ({ error: '未取得牧场背包' }));
                if ('error' in bag)
                    return { message: [message, bag.error].filter(Boolean).join('。') };
                refreshed = true;
                return { message, cubs: bag.cubs };
            }
            finally {
                if (!interrupted && revision === this.ranchAuthRevision && this.session.loggedIn) {
                    if (block && this.ranchResourceBlock === block && (!fromWindow || refreshed)) {
                        if (!fromWindow) {
                            const reply = await this.cgi.getPasturePackage().catch(() => undefined);
                            if (revision === this.ranchAuthRevision && reply?.authExpired)
                                this.handleAuthExpired(reply.message);
                        }
                        if (this.ranchResourceBlock === block && revision === this.ranchAuthRevision && this.resumeRanchResource()
                            && this.canWork('ranch'))
                            void this.smallLoop(['ranch'], true);
                    }
                    else if (!block) {
                        void this.queueRanchRecoverySales();
                    }
                }
            }
        });
        // The final inventory read for the window or resource recovery can outlive its authorization.
        return revision === this.ranchAuthRevision && this.session.loggedIn
            ? result : { message: '账号会话已变化，请刷新背包确认' };
    }
    endScheduledWork({ keepJieqiSteal = false } = {}) {
        this.sharkTimeFarm.invalidateWake();
        this.sharkJieqiSkills.resetClock();
        if (!keepJieqiSteal)
            this.sharkJieqiSteal.invalidateScan();
        for (const timer of this.timers)
            clearInterval(timer);
        this.timers = [];
        this.pendingDomains.clear();
        this.farmResourceBlock = undefined;
        this.ranchResourceBlock = undefined;
        this.manualWork = {};
        this.workPhase = {};
        this.manualRestEndsAt = null;
        this.suspendedAt = null;
        this.scheduledExit = undefined;
        this.status.shutdownIn = null;
        this.status.workDomains = { farm: { state: 'idle', nextChangeAt: null }, ranch: { state: 'idle', nextChangeAt: null } };
    }
    workEnabled(domain) {
        return this.manualWork[domain] ?? (domain === 'farm' ? this.global.loginFarm : this.global.loginRanch);
    }
    canWork(domain) {
        return this.session.loggedIn && this.status.state === 'working' && this.workEnabled(domain)
            && this.workPhase[domain]?.state === 'working' && !(domain === 'farm' ? this.farmResourceBlock : this.ranchResourceBlock);
    }
    canFinishPausedRanchRound(workRevision) {
        const round = this.ranchResourceRound.getStore();
        const block = this.ranchResourceBlock;
        const phase = this.workPhase.ranch;
        // The batch that caused the pause can complete with its previous work permission.
        return !!round?.running && block?.round === round && workRevision === round.workRevision
            && round.authRevision === this.ranchAuthRevision && phase?.state === 'working' && phase.revision === block.pausedRevision
            && this.session.loggedIn && this.status.state === 'working' && this.workEnabled('ranch');
    }
    workGate() {
        const farm = this.farmResourceBlock ? undefined : this.workPhase.farm?.revision;
        const ranch = this.ranchResourceBlock ? undefined : this.workPhase.ranch?.revision;
        return (domain) => (this.canWork(domain) && this.workPhase[domain]?.revision === (domain === 'farm' ? farm : ranch))
            || (domain === 'ranch' && this.canFinishPausedRanchRound(ranch));
    }
    workshopAutoSale(fromMenu = false) {
        const canWork = this.workGate();
        const revision = this.ranchAuthRevision;
        const phase = this.workPhase?.farm;
        // The manual 0x714080 read checks start and login, not the automatic rest or resource flags.
        const maySellFromMenu = () => fromMenu && phase !== undefined && this.workPhase.farm === phase
            && this.session.loggedIn && this.manualRestEndsAt === null && this.workEnabled('farm')
            && (this.status.state === 'working' || this.status.state === 'resting');
        const stockTarget = () => workshopStockTarget(this.farm.workStockTarget);
        return {
            requestTarget: (retrying) => revision === this.ranchAuthRevision && (retrying || this.farm.autoSaleRecipe) && (canWork('farm') || maySellFromMenu())
                ? stockTarget() : undefined,
            stockTarget,
        };
    }
    armScheduledExit(domain, now) {
        const { workUntil, workUntilMinutes, workUntilAction } = this[domain];
        if (workUntil && Number.isFinite(workUntilMinutes) && workUntilMinutes > 0) {
            this.scheduledExit = { domain, at: now + workUntilMinutes * 60_000, action: workUntilAction };
        }
        else {
            this.scheduledExit = undefined;
        }
    }
    armExitOnStart(domain, now) {
        if (!this[domain].onlyOneTime && this[domain].workUntil)
            this.armScheduledExit(domain, now);
    }
    advanceWorkSchedule(now = Date.now()) {
        const exit = this.scheduledExit;
        if (exit && now >= exit.at) {
            this.log(exit.domain, `定时动作「${exit.action}」到期，停止账号工作`);
            this.stop();
            return;
        }
        if (this.status.onlineSince === null)
            return;
        if (this.farmFrequency.showWarning(now))
            this.log('farm', '警告：农场操作频率过快，请检查设置');
        if (this.ranchFrequency.showWarning(now))
            this.log('ranch', '警告：牧场操作频率过快，可以关闭不必要的扫描');
        const monitoring = this.status.state === 'monitoring';
        const striking = this.status.state === 'striking';
        const manualRestCompleted = this.manualRestEndsAt !== null && now >= this.manualRestEndsAt;
        if (manualRestCompleted)
            this.manualRestEndsAt = null;
        const suspended = monitoring || striking || this.manualRestEndsAt !== null;
        if (suspended && this.suspendedAt === null) {
            this.suspendedAt = now;
            for (const domain of WORK_DOMAINS) {
                const phase = this.workPhase[domain];
                if (phase)
                    phase.revision = ++this.phaseRevision;
            }
        }
        else if (!suspended && this.suspendedAt !== null) {
            const duration = now - this.suspendedAt;
            for (const domain of WORK_DOMAINS) {
                const phase = this.workPhase[domain];
                if (phase)
                    phase.since += duration;
            }
            this.suspendedAt = null;
        }
        const resumed = [];
        const rested = [];
        for (const domain of WORK_DOMAINS) {
            if (!this.workEnabled(domain)) {
                delete this.workPhase[domain];
                this.status.workDomains[domain] = { state: 'idle', nextChangeAt: null };
                continue;
            }
            let phase = this.workPhase[domain];
            if (!phase) {
                phase = { state: 'working', since: this.suspendedAt ?? now, revision: ++this.phaseRevision };
                this.workPhase[domain] = phase;
            }
            if (suspended) {
                this.status.workDomains[domain] = {
                    state: monitoring ? 'monitoring' : striking ? 'striking' : 'resting',
                    nextChangeAt: monitoring || striking ? null : this.manualRestEndsAt,
                };
                continue;
            }
            const block = domain === 'farm' ? this.farmResourceBlock : this.ranchResourceBlock;
            if (block) {
                this.status.workDomains[domain] = { state: 'striking', nextChangeAt: null, reason: block.reason };
                continue;
            }
            const opts = this[domain];
            const duration = (state) => {
                const minutes = state === 'working' ? opts.workMinutes : opts.restDelayMinutes;
                return (domain === 'ranch' ? ranchInventoryInt32(minutes) : minutes) * 60_000;
            };
            let next = opts.restDelay && duration(phase.state) > 0 ? phase.since + duration(phase.state) : null;
            if ((phase.state === 'working' && next !== null && now >= next) || (phase.state === 'resting' && (next === null || now >= next))) {
                const restElapsed = phase.state === 'resting' && next !== null;
                phase.state = phase.state === 'working' ? 'resting' : 'working';
                phase.since = now;
                phase.revision = ++this.phaseRevision;
                next = opts.restDelay && duration(phase.state) > 0 ? now + duration(phase.state) : null;
                this.log(domain, phase.state === 'resting' ? '自动休息' : '休息完毕，开启工作');
                if (phase.state === 'working') {
                    resumed.push(domain);
                    if (restElapsed)
                        rested.push(domain);
                }
            }
            else if (manualRestCompleted && phase.state === 'working')
                resumed.push(domain);
            this.status.workDomains[domain] = { state: phase.state, nextChangeAt: next };
        }
        if (!monitoring && !striking) {
            const states = Object.values(this.status.workDomains).map(({ state }) => state);
            this.status.state = states.includes('working') || !states.includes('resting') ? 'working' : 'resting';
            this.status.stateText = STATE_TEXT[this.status.state];
        }
        // 0x761b2c / 0x761d54 enqueue the corresponding small-hand query when automatic rest ends.
        for (const domain of rested)
            void this.refreshSmallHandsAfterRest(domain);
        if (resumed.length > 0)
            void this.smallLoop(resumed, true);
    }
    scheduleLoops() {
        // 0x76f987 registers the separate 100 ms work queue, including 0x768ef5.
        this.timers.push(setInterval(() => {
            void this.checkDesktopFarmLandClock();
            void this.checkFarmFriendClock();
            void this.checkFarmHiveClock();
            void this.checkFarmFishClock();
            void this.checkDeepSeaClock();
            void this.checkFarmStalls();
            void this.checkRanchOwnClock();
            void this.runMagicTreasureClock();
            void this.runTimedMagicActivity('gold');
            void this.runTimedMagicActivity('gemVault');
            void this.runTimedMagicActivity('farmBoard');
            void this.runTimedMagicActivity('xingju');
            void this.runTimedMagicActivity('dragonGate');
            void this.runTimedMagicActivity('zxz');
        }, 100));
        this.timers.push(setInterval(() => {
            this.advanceWorkSchedule();
            void this.checkFarmEssenceClock();
            this.queueFarmTraining();
            void this.checkMagicPoolLandClock();
            void this.checkMagicPoolPlantClock();
            void this.checkFarmWishClock();
            void this.checkFarmHelperVip();
            this.checkHelperRestart();
            this.checkGuardRestart();
            void this.checkHelperFriendRound();
            void this.checkHelperLane('ordinary');
            void this.checkHelperLane('seasonal');
            void this.checkHelperLane('steal');
            void this.checkHelperGarden();
            void this.checkHelperImmortals();
            void this.checkDesktopJieqiOrders();
            void this.checkRanchHighClock();
            void this.checkRanchBirdClock();
            void this.checkRanchTrainingClock();
            this.checkFarmRanchFriendTiming();
            void this.checkRanchFriendClock();
        }, 1000));
        this.timers.push(setInterval(() => {
            void this.smallLoop();
        }, 60_000));
        this.farmPluginTick();
        this.timers.push(setInterval(() => this.farmPluginTick(), 20_000));
        this.timers.push(setTimeout(() => { void this.bigLoop(); }, 15_000));
        this.timers.push(setInterval(() => { void this.bigLoop(); }, 600_000));
        this.timers.push(setInterval(() => { void this.checkLandPlant(); }, 1000));
        this.timers.push(setInterval(() => { void this.checkSharkTimeFarm(); }, SHARK_TIME_FARM_TICK_MS));
        void this.checkRanchFamily();
        this.timers.push(setInterval(() => { void this.checkRanchFamily(); }, 1000));
        void this.checkPasture();
        this.timers.push(setInterval(() => { void this.checkPasture(); }, 20_000));
        this.timers.push(setInterval(() => { void this.checkSharkActivities(); }, 20_000));
        this.timers.push(setInterval(() => { void this.checkDreamArena(); }, 1000));
        this.timers.push(setInterval(() => { void this.checkSharkGems(); }, 1000));
        this.timers.push(setInterval(() => { void this.checkSharkSubmarine(); }, 1000));
        this.timers.push(setInterval(() => { void this.checkSharkLingbao(); }, 5_000));
        if (this.farm.refreshMyFarm) {
            const minutes = Math.max(1, this.farm.refreshMyFarmMinutes);
            this.timers.push(setInterval(() => { void this.refreshFarm(minutes); }, minutes * 60_000));
        }
        if (this.ranch.refreshMyPasture) {
            const minutes = Math.max(1, this.ranch.refreshMyPastureMinutes);
            this.timers.push(setInterval(() => { void this.refreshRanch(minutes); }, minutes * 60_000));
        }
        // The desktop CheckTime timer is initialized to two hours at 0x75dce0.
        // The optional web clock sample reads a timestamp from an active game's home reply.
        let pendingRanchRosterRevision;
        this.timers.push(setInterval(() => {
            const allowed = this.workGate();
            let farmRoster;
            if (allowed('farm')) {
                const actor = this.session.uId;
                const revision = this.ranchAuthRevision;
                const active = () => revision === this.ranchAuthRevision && this.session.loggedIn && actor === this.session.uId
                    && allowed('farm');
                farmRoster = withAutomaticWork(domain => domain === 'farm' && active(), () => this.farmEngine.runFarmFriendInvites({
                    ...this.farmFriendContext(active), canAcceptFriends: () => this.farm.autoAcceptFriends,
                })).catch(error => {
                    if (active() && !(error instanceof AutomaticWorkSuspended))
                        this.log('farm', `定时刷新农场好友名册失败：${error}`);
                    return false;
                });
            }
            const revision = this.ranchAuthRevision;
            if (allowed('ranch') && pendingRanchRosterRevision !== revision) {
                const session = this.ranchSessionGate(this.session.uId);
                const active = (domain) => session(domain) && allowed(domain);
                pendingRanchRosterRevision = revision;
                void Promise.resolve(farmRoster).then(async (completed) => {
                    // 0x740f18 checks the ranch object after the farm roster call returns.
                    if (completed === false || !active('ranch') || !this.lastRawEnter)
                        return;
                    await withAutomaticWork(active, () => this.refreshRanchFriendRoster(active));
                }).catch(error => {
                    if (active('ranch') && !(error instanceof AutomaticWorkSuspended))
                        this.log('ranch', `定时刷新牧场好友名册失败：${error}`);
                }).finally(() => {
                    if (pendingRanchRosterRevision === revision)
                        pendingRanchRosterRevision = undefined;
                });
            }
            if (!this.global.serverTimeSync)
                return;
            if (!allowed('farm') && !allowed('ranch'))
                return;
            const clockDomain = allowed('farm') ? 'farm' : 'ranch';
            const sampleAllowed = clockDomain === 'ranch'
                ? (domain) => domain === 'ranch' && revision === this.ranchAuthRevision && this.session.loggedIn
                    && allowed('ranch') && this.global.serverTimeSync
                : allowed;
            void withAutomaticWork(sampleAllowed, () => clockDomain === 'farm' ? this.cgi.getFarmIndex() : this.cgi.getPastureEnter()).then((reply) => {
                if (clockDomain === 'ranch' && !sampleAllowed('ranch'))
                    return;
                if (!reply.ok || extractServerTimeSec(reply.data, clockDomain) === null)
                    return;
                this.status.serverTime = this.session.now();
                this.log('system', '定时校对服务器时间完成（间隔 120 分钟）');
            }).catch(() => { });
        }, 7_200_000));
        const autoShutdown = this.global.autoShutdownSeconds ?? 0;
        if (autoShutdown > 0) {
            this.status.shutdownIn = autoShutdown;
            const shutdownTimer = setInterval(() => {
                if ((this.global.autoShutdownSeconds ?? 0) <= 0) {
                    clearInterval(shutdownTimer);
                    this.status.shutdownIn = null;
                    return;
                }
                this.status.shutdownIn = (this.status.shutdownIn ?? autoShutdown) - 1;
                if (this.status.shutdownIn <= 0) {
                    clearInterval(shutdownTimer);
                    this.status.shutdownIn = null;
                    this.log('system', '距离自动关机还剩 0 秒 → 自动停止工作');
                    this.stop();
                }
            }, 1000);
            this.timers.push(shutdownTimer);
        }
        void this.smallLoop();
        void this.checkSharkTimeFarm();
    }
    /** 用户保存配置后立即生效：清空子系统冷却并立刻触发执行 */
    onOptionsChanged(domainLabel = '配置', exitChanges = [], jieqiStealChanged = false, desktopJieqiChanged = false, nutrientOptionsChanged = false) {
        const farmSettings = domainLabel.includes('农场设置');
        const updateSteal = jieqiStealChanged && !this.configuredSharkTimeRule();
        if (updateSteal)
            this.sharkJieqiSteal.invalidateScan();
        if (desktopJieqiChanged)
            this.desktopJieqiWorkInitialized = false;
        if (nutrientOptionsChanged)
            this.desktopNutrientsInitialized = false;
        if (farmSettings) {
            this.farmHelperVipRevision++;
            this.farmHelperFriendWake = 0;
            this.helperGarden = new HelperGarden();
            this.helperImmortals = new HelperImmortals();
            this.helperWork = new FarmHelperWork();
            this.helperRule = undefined;
            this.helperRestartAt = 0;
            this.helperPanel = new FarmHelperPanel();
            this.farmHelperVipWake = 0;
            this.farmLandClockWakeAt = 0;
            this.farmEngine.waitingForPlantingSeason = false;
            this.resumeHiveFeeding();
            this.resumeFarmResource();
        }
        this.farmEngine.resetCooldowns({ friendScan: false });
        this.ranchEngine.resetCooldowns({ friendScan: false });
        this.log('system', `${domainLabel}已保存，正在立即应用新策略…`);
        const now = Date.now();
        for (const domain of exitChanges) {
            if (this.status.onlineSince !== null)
                this.armScheduledExit(domain, now);
            else if (this[domain].workUntil)
                this.deferredExitDomain = domain;
            else
                this.deferredExitDomain = undefined;
        }
        this.advanceWorkSchedule(now);
        if (farmSettings) {
            const revision = this.ranchAuthRevision;
            const options = this.farm;
            const allowed = (domain) => domain === 'farm' && revision === this.ranchAuthRevision
                && this.session.loggedIn && this.farm === options;
            // 0x6796c0 posts fruit sale, seed sale and tool packs. Fish sale is part of the recovery pass only.
            void this.runDesktopFarmAutoSale(false);
            void this.runDesktopFarmToolPacks(allowed).catch((error) => {
                if (!(error instanceof AutomaticWorkSuspended) && allowed('farm'))
                    this.log('farm', `检查点券礼包失败：${error}`);
            });
            void this.runDesktopFarmLandDevelopment('all', allowed);
        }
        void this.smallLoop(WORK_DOMAINS, true);
        if (this.status.state === 'working') {
            if (updateSteal)
                void this.checkSharkTimeFarm();
            setTimeout(() => { void this.bigLoop(); }, 1500);
        }
    }
    async smallLoop(domains = WORK_DOMAINS, queueIfBusy = false) {
        if (this.status.state !== 'working')
            return;
        if (!this.session.loggedIn) {
            if (this.session.hasCredentials() && !this.session.authExpired)
                this.session.loggedIn = true;
            else {
                this.needLogin();
                return;
            }
        }
        if (this.loopBusy) {
            if (queueIfBusy) {
                for (const domain of domains)
                    if (this.canWork(domain))
                        this.pendingDomains.add(domain);
            }
            return;
        }
        this.loopBusy = true;
        this.status.serverTime = this.session.now();
        const allowed = this.workGate();
        try {
            for (const domain of domains) {
                if (!allowed(domain))
                    continue;
                if (domain === 'farm' && this.desktopFarmLoginFollowup && !this.desktopFarmLoginFollowup.done)
                    continue;
                const farmWorkRevision = this.workPhase.farm?.revision;
                if (domain === 'farm')
                    this.farmLoopActive = true;
                try {
                    await withAutomaticWork((requestDomain, action) => (allowed(domain) && allowed(requestDomain))
                        || (domain === 'farm' && requestDomain === 'farm' && action === 'BuyFish' && this.canFinishPausedFarmFish(farmWorkRevision)), async () => {
                        if (domain === 'farm') {
                            await this.farmEssenceTimerRequest;
                        }
                        else {
                            await this.ranchLoginRequest;
                            await this.ranchOwnTimerRequest;
                            await this.ranchHighTimerRequest;
                            await this.ranchBirdTimerRequest;
                        }
                        if (!allowed(domain))
                            return;
                        const familyRequestId = this.farmHomeRequestId + 1;
                        const refreshed = domain === 'farm' ? await this.refreshFarmData() : await this.refreshRanchData();
                        if (!refreshed || !allowed(domain))
                            return;
                        if (domain === 'farm') {
                            if (!await this.runDesktopFarmLoginQuiz(this.ranchAuthRevision))
                                return;
                            await this.desktopJieqiRefresh;
                            if (allowed(domain) && !this.desktopJieqiWorkInitialized)
                                await this.refreshDesktopJieqi(true);
                            if (allowed(domain) && !await this.runDesktopFarmLoginDaily())
                                return;
                            if (this.desktopFarmLoginFollowup && !this.desktopFarmLoginFollowup.done)
                                return;
                            if (allowed(domain) && !this.desktopNutrientsInitialized)
                                await this.runDesktopNutrientsWhileWorking();
                            if (allowed(domain) && this.familyRefreshHomeReady(familyRequestId))
                                await this.refreshDesktopFarmFamily();
                        }
                        if (domain === 'ranch' && (!await this.runRanchLoginRewards() || !await this.initializeRanchFriendStartup(allowed)))
                            return;
                        if (domain === 'farm' && allowed(domain)) {
                            this.farmCycleActive = true;
                            await this.farmLandClockRequest;
                        }
                        if (allowed(domain))
                            await this.runDomainCycle(domain);
                    });
                }
                catch (error) {
                    if (!(error instanceof AutomaticWorkSuspended))
                        this.log(domain, `${domain === 'farm' ? '农场' : '牧场'}发包错误: ${error}`);
                }
                finally {
                    if (domain === 'farm') {
                        this.farmCycleActive = false;
                        this.farmLoopActive = false;
                    }
                }
            }
        }
        finally {
            this.loopBusy = false;
            if (this.pendingDomains.size > 0) {
                const pending = [...this.pendingDomains];
                this.pendingDomains.clear();
                const gate = this.workGate();
                setTimeout(() => {
                    const ready = pending.filter(gate);
                    if (ready.length > 0)
                        void this.smallLoop(ready, true);
                }, 500);
            }
        }
    }
    ranchNowSec() {
        return Math.floor(this.ranchNowMs() / 1000);
    }
    ranchNowMs() {
        return this.session.ranchNow?.() ?? this.session.now();
    }
    farmNowSec() {
        return Math.floor((this.session.farmNow?.() ?? this.session.now()) / 1000);
    }
    ranchHelpContext(uid) {
        return {
            uId: uid,
            saveFriendFeedDisabled: () => this.disableFriendFeed(),
            nowSec: () => this.ranchNowSec(),
            friendClockSeconds: () => this.ranchNowMs() / 1000,
            loadHelpLimits: () => loadOptions(this.accountId, 'ranchHelpLimits', EMPTY_RANCH_HELP_LIMITS),
            saveHelpLimits: (state) => {
                if (getAccountById(this.accountId))
                    saveOptions(this.accountId, 'ranchHelpLimits', state);
            },
        };
    }
    disableFriendFeed() {
        if (!this.ranch.autoFeed)
            return;
        if (getAccountById(this.accountId)) {
            const saved = loadOptions(this.accountId, 'ranch', this.ranch);
            saveOptions(this.accountId, 'ranch', { ...saved, autoFeed: false });
        }
        this.ranch.autoFeed = false;
    }
    ranchFriendCache(uid) {
        return {
            importRevision: () => ranchAnimalImportRevision(this.accountId, uid),
            load: () => loadRanchFriendObservations(this.accountId, uid),
            save: (observation) => saveRanchFriendObservation(this.accountId, uid, observation),
            consume: (observation, consumeRevisit) => consumeRanchFriendObservation(this.accountId, uid, observation, consumeRevisit),
            claimFarmWake: (friend, observation, now) => claimRanchFarmWake(this.accountId, uid, friend, observation, now),
            remove: (friend) => removeRanchFriendObservation(this.accountId, uid, friend),
        };
    }
    ranchFriendWorkContext(uid, active) {
        return {
            ...this.ranchHelpContext(uid), cgi: this.cgi, gamedata: this.gamedata, ranch: this.ranch, global: this.global,
            friends: this.cachedFriends, active, rawEnter: this.lastRawEnter, friendCache: this.ranchFriendCache(uid),
            farmRosterReady: this.farmEngine.friendRosterReady(uid),
            whiteList: new Set(this.friendListsProvider?.()?.white ?? []),
            log: (domain, message) => this.log(domain, message), noteAction: (action) => this.noteAction(action),
            onAuthExpired: (message) => this.handleAuthExpired(message), onStrike: (reason) => this.strike(reason),
        };
    }
    get ranchSessionRevision() {
        return this.ranchAuthRevision;
    }
    /** 0x69e650 calculates experience within the current level, with 200 × (level + 1) to advance. */
    setRanchExperience(total) {
        if (this.ranchLiveExp === total)
            return;
        const low = Number(BigInt.asIntN(32, total));
        const level = ranchExperienceLevel(low);
        this.ranchLiveExp = total;
        this.status.ranch.level = level;
        const progress = { current: low - 100 * level * (level + 1), target: 200 * (level + 1), revision: ++this.ranchVitalsVersion };
        this.status.ranch.experience = progress;
        this.onRanchExperience?.(level, progress);
    }
    addRanchExperience(exp) {
        if (!Number.isSafeInteger(exp) || exp === 0 || this.ranchLiveExp === undefined)
            return;
        this.setRanchExperience(BigInt.asIntN(64, this.ranchLiveExp + BigInt(exp)));
    }
    currentRanchLevel(home) {
        return this.ranchLiveExp === undefined ? ranchShopAccount(home).level : this.status.ranch.level;
    }
    setRanchCoins(coins) {
        this.ranchCoins = BigInt.asIntN(64, coins);
        this.status.ranch.money = Number(this.ranchCoins);
        this.status.ranch.moneyExact = Number.isSafeInteger(this.status.ranch.money) ? undefined : this.ranchCoins.toString();
    }
    rememberRanchAnimalList(data) {
        if (!Array.isArray(data.animal))
            return;
        const readAt = ranchPastureReadAt(data) ?? this.ranchNowSec();
        this.status.ranch.animalRosterRevision = (this.status.ranch.animalRosterRevision ?? 0) + 1;
        this.status.ranch.animals = ranchOwnAnimals(data).map(row => {
            const cId = ranchInventoryInt32(row.cId);
            const meta = this.gamedata.animal(cId);
            const boughtAt = ranchInventoryInt64(row.buyTime);
            const stage = ranchInventoryInt32(row.status);
            const remaining = Number(ranchInventoryInt64(row.growTimeNext));
            const state = [meta?.stageTexts?.[stage - 1] ?? (stage > 0 ? `阶段${stage}` : '正常')];
            if (ranchAnimalHungry(row))
                state.push('饥饿');
            if (remaining > 0)
                state.push(`约${Math.max(1, Math.round(remaining / 60))}分`);
            return {
                sId: ranchAnimalSerial(row), cId: cId || undefined,
                ...(cId > 0 && !meta ? { missingSpecies: true } : {}),
                buyTime: Number.isSafeInteger(Number(boughtAt)) ? Number(boughtAt) : boughtAt.toString(),
                name: meta?.name || String(row.name ?? row.animalName ?? `动物#${cId}`),
                house: meta?.house ?? String(row.house ?? 'wo'), goldDiamond: meta?.goldDiamond || undefined,
                level: this.ranchAtlas.bagLevel(cId) ?? meta?.level ?? -1,
                produceCount: ranchInventoryInt32(row.totalCome), state: state.join(' · '),
                ...(meta && cId > 0 ? ranchAnimalListFields(row, meta, readAt) : {}),
            };
        });
    }
    /** 0x6a5224–0x6a52ac only updates the account's VIP data after a valid self Enter. */
    rememberOwnPasture(data, vitalsVersion = this.ranchVitalsVersion) {
        if ((experienceInteger(data.errorCode) ?? 0) < 0 || (experienceInteger(data.ecode) ?? 0) < 0)
            return;
        const user = data.user;
        if (user?.uId && String(user.uId) !== this.session.uId)
            return;
        this.lastRawEnter = data;
        const readAt = ranchPastureReadAt(data);
        if (readAt !== undefined) {
            const wo = ranchResearchLevel(data, ranchResearchHouses[0]);
            const pe = ranchResearchLevel(data, ranchResearchHouses[1]);
            if (wo !== undefined && pe !== undefined)
                this.ranchHouseLevels = { wo, pe };
            else if (!Object.hasOwn(data, 'items') && this.ranchHouseLevels) {
                const levels = this.ranchHouseLevels;
                data.items = { 2: { lv: levels.wo }, 3: { lv: levels.pe } };
            }
        }
        if (readAt !== undefined)
            rememberRanchStageReadTimes(data, this.ranchNowMs() / 1000);
        this.rememberRanchAnimalList(data);
        const { coins } = ranchCubBalances(data);
        if (vitalsVersion === this.ranchVitalsVersion) {
            if (coins !== undefined)
                this.setRanchCoins(coins);
            if (user && typeof user === 'object' && !Array.isArray(user)) {
                this.ranchExperienceHomeRevision++;
                this.setRanchExperience(ranchInventoryInt64(user.exp));
            }
        }
        if (readAt === undefined)
            return;
        if (Object.hasOwn(data, 'guard'))
            this.status.ranch.hunter = ranchHunterName(data);
        this.ranchYellowDiamond = ranchInventoryInt64(user?.yellowstatus) !== 0n;
        if (coins !== undefined) {
            this.ranchPurchaseCoinBalance = coins;
            this.ranchPurchaseFarmHome = this.lastRawFarm;
        }
        this.initializeWarehouse('ranch');
        const researchClock = this.ranchNowMs() / 1000;
        const now = Math.floor(researchClock);
        this.ranchEngine.rememberOwnHome(data, now);
        this.status.ranch.researchRevision = (this.status.ranch.researchRevision ?? 0) + 1;
        this.status.ranch.research = ranchResearchHouses.flatMap((house) => ranchResearchSlots(data, house).map(({ displayIndex, animalId, endTime }) => {
            const meta = animalId ? this.gamedata.animal(animalId) : undefined;
            const remaining = endTime - now;
            const readyDay = ranchServerTimestampDay(endTime);
            const state = animalId === 0 ? '未科研'
                : readyDay <= desktopRanchDay(researchClock) ? '可收获' : remaining < 60 ? `剩 ${remaining} 秒` : `剩 ${Math.ceil(remaining / 60)} 分`;
            return {
                slot: `#${displayIndex}`, house: house.key, animalName: animalId ? meta?.name || `动物#${animalId}` : '空闲',
                level: meta ? this.ranchAtlas.bagLevel(animalId) ?? meta.level ?? null : null,
                state, readyAt: animalId ? endTime * 1000 : undefined, readyDay: animalId ? readyDay : undefined,
            };
        }));
        const gold = ranchInventoryInt64(data.goldDiamond);
        this.status.ranch.goldDiamond = Number(gold);
        this.status.ranch.wage = this.status.ranch.goldDiamond;
        this.status.ranch.goldDiamondExact = Number.isSafeInteger(Number(gold)) ? undefined : gold.toString();
        this.ranchRewardProfile = {
            uid: this.session.uId,
            ...ranchVipProfile(data),
        };
        if (!this.ranchDailyClock && this.session.loggedIn && this.session.uId) {
            this.ranchDailyDay = experienceDay(now);
            this.ranchDailyClock = setInterval(() => {
                void this.checkRanchDailyClock().catch((error) => {
                    if (!(error instanceof AutomaticWorkSuspended))
                        this.log('ranch', `牧场计时日常失败：${error}`);
                });
            }, 1000).unref();
        }
        // 0x76f988 queues the ranch maintenance callback every 100 ms.
        if (!this.ranchTreasureClock && this.session.loggedIn && this.session.uId) {
            this.ranchTreasureClock = setInterval(() => {
                void this.checkRanchTreasure().catch((error) => {
                    if (!(error instanceof AutomaticWorkSuspended))
                        this.log('ranch', `牧场寻宝巡检失败：${error}`);
                });
            }, 100).unref();
        }
    }
    async runRanchLoginRewards() {
        const profile = this.ranchRewardProfile;
        if (!profile?.uid || profile.uid !== this.session.uId || this.ranchLoginRewardUid === profile.uid)
            return true;
        this.ranchLoginRewardUid = profile.uid;
        const revision = this.ranchAuthRevision;
        const allowed = this.ranchSessionGate(profile.uid);
        try {
            if (!this.checkRanchSpriteReply(revision, await this.refreshRanchHighHall()))
                return false;
            if (!this.checkRanchSpriteReply(revision, (await this.refreshRanchBirdTree()).reply))
                return false;
            if (!this.checkRanchSpriteReply(revision, await this.refreshRanchSpriteGarden()))
                return false;
            if (!await this.checkRanchAtlas(true))
                return false;
            if (!await this.checkRanchGoldBook())
                return false;
            if (!this.ranchTreasure.hasMap && !await this.refreshRanchTreasure())
                return false;
            if (!await this.claimRanchDailyRewards(profile.uid, allowed))
                return false;
            if (!await withAutomaticWork(allowed, () => this.runRanchLoginSignin(allowed)))
                return false;
            if (!await this.runRanchSpriteDaily(true))
                return false;
            return await this.runRanchDailyFinish(allowed);
        }
        finally {
            if (revision === this.ranchAuthRevision && this.session.loggedIn) {
                // The login dispatch (0x767563) and the recovery entry (0x68ba45) share the sale tasks.
                if (!this.queueRanchRecoverySales())
                    void this.runDesktopRanchAutoSale();
            }
        }
    }
    async runRanchLoginSignin(allowed) {
        const context = this.desktopDailyContext('ranch', allowed);
        return await runRanchMobileRewards({ ...context, itemName: (id) => this.gamedata.animal?.(id)?.name })
            && await runRanchSignin(context, () => this.ranch.closeLoginSign, this.ranchSigninRewards);
    }
    async runRanchDailyFinish(allowed) {
        if (!allowed('ranch'))
            return false;
        // 0x767483 / 0x6b9db0 post the bag job before toys and upgrades run on the caller.
        this.queueDesktopLuckyBags('ranch', allowed);
        return await this.runRanchSpriteDaily() && allowed('ranch') && await this.runRanchHouseUpgrades();
    }
    /** Original pasture login dispatches rewards before looking at the automatic work switch. */
    async initializeRanchLogin() {
        const uid = this.session.uId;
        if (!this.global.loginRanch || !uid || !this.session.loggedIn
            || (this.ranchLoginRewardUid === uid && this.ranchEngine.friendStartupReady(uid)))
            return;
        if (this.ranchLoginRequest)
            return this.ranchLoginRequest;
        const allowed = this.ranchSessionGate(uid);
        const request = withAutomaticWork(allowed, async () => {
            if (this.ranchLoginRewardUid !== uid) {
                const revision = this.ranchAuthRevision;
                const catalog = await this.cgi.callMC('MCTool', {});
                if (!allowed('ranch') || !this.checkRanchSpriteReply(revision, catalog))
                    return;
                const vitalsVersion = this.ranchVitalsVersion;
                const enter = await this.cgi.getPastureEnter();
                if (!allowed('ranch'))
                    return;
                if (enter.authExpired)
                    this.handleAuthExpired(enter.message);
                if (!enter.ok || !enter.data || typeof enter.data !== 'object' || Array.isArray(enter.data))
                    return;
                if (!await this.applyOwnPasture(enter.data, allowed, vitalsVersion))
                    return;
                if (this.ranch.useTool && this.ranchRewardProfile?.uid === uid) {
                    await this.warehouseStartup.get('ranch');
                    if (!allowed('ranch'))
                        return;
                }
                if (this.ranch.useTool && !this.ranchCanClock.latestBag && this.ranchRewardProfile?.uid === uid) {
                    const bag = await this.cgi.getPasturePackage();
                    if (!allowed('ranch') || !this.checkRanchSpriteReply(revision, bag))
                        return;
                }
                this.startDesktopFarmCalendar();
                await this.runRanchLoginRewards();
            }
            if (!allowed('ranch') || this.ranchRewardProfile?.uid !== uid)
                return;
            if (!this.ranchFriendRosterReady)
                await this.refreshRanchFriendRoster(allowed);
            await this.initializeRanchFriendStartup(allowed);
        }).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('ranch', `牧场登录初始化失败：${error}`);
        });
        this.ranchLoginRequest = request;
        try {
            await request;
        }
        finally {
            if (this.ranchLoginRequest === request)
                this.ranchLoginRequest = undefined;
        }
    }
    async initializeRanchFriendStartup(allowed) {
        if (!allowed('ranch'))
            return false;
        if (!this.ranchFriendRosterReady)
            return true;
        const reply = await this.ranchEngine.initializeFriendSmallHand({
            uId: this.session.uId, cgi: this.cgi, friends: this.cachedFriends, active: () => allowed('ranch'),
        });
        if (!allowed('ranch'))
            return false;
        if (reply?.authExpired)
            this.handleAuthExpired(reply.message);
        return !reply?.authExpired && !reply?.banUntil && !reply?.freqCooldownUntil;
    }
    /** 0x6b9c6c and 0x767208 dispatch Yellow Diamond and VIP rewards independently. */
    async claimRanchDailyRewards(uIdx, allowed) {
        if (!allowed('ranch'))
            return false;
        if (this.ranchYellowDiamond) {
            const yellow = await this.cgi.callMCOnce('MCVIP', { uIdx });
            if (!allowed('ranch') || !this.recordRanchReward(yellow, '领取牧场黄钻每日奖励'))
                return false;
        }
        const now = this.ranchNowSec();
        const profile = this.ranchRewardProfile;
        if (profile?.uid !== uIdx || profile.vip <= 0 || profile.expiresAt <= now)
            return true;
        const params = { pays: 3, uIdx };
        const privileges = await this.cgi.mc('cgi_pasture_vip?act=get', params);
        if (!allowed('ranch') || !this.recordRanchReward(privileges, '领取牧场VIP每日特权奖励'))
            return false;
        const dayGift = await this.cgi.callMCOnce('MCVIPGift', params);
        return allowed('ranch') && this.recordRanchReward(dayGift, '领取牧场VIP每日礼包');
    }
    recordRanchReward(reply, label) {
        if (reply.authExpired)
            this.handleAuthExpired(reply.message);
        if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil)
            return false;
        const code = reply.data?.ecode;
        if (reply.ok && ranchTextIsZero(code)) {
            this.noteAction(label);
            this.log('ranch', label);
        }
        return true;
    }
    ranchSessionGate(uid = this.ranchRewardProfile?.uid) {
        const revision = this.ranchAuthRevision;
        return (domain) => domain === 'ranch' && Boolean(uid) && this.session.loggedIn
            && this.session.uId === uid && this.ranchAuthRevision === revision;
    }
    async applyOwnPasture(data, allowed, vitalsVersion) {
        if (!allowed('ranch'))
            return false;
        this.rememberOwnPasture(data, vitalsVersion);
        if (this.lastRawEnter !== data)
            return false;
        const done = await withAutomaticWork(allowed, () => this.ranchTasks.run(data, this.desktopDailyContext('ranch', allowed)));
        return done && allowed('ranch');
    }
    ranchTreasureContext(allowed) {
        return {
            ...this.desktopDailyContext('ranch', allowed),
            active: () => allowed('ranch'),
            now: () => (this.session.ranchNow?.() ?? this.session.now()) / 1000,
        };
    }
    refreshRanchTreasure() {
        const allowed = this.ranchSessionGate();
        if (!allowed('ranch'))
            return Promise.resolve(true);
        return withAutomaticWork(allowed, () => this.ranchTreasure.refresh(this.ranchTreasureContext(allowed)));
    }
    async checkRanchTreasure() {
        const working = this.workGate();
        const allowed = (domain) => domain === 'ranch' && this.ranch.autoXunBao && working('ranch');
        if (allowed('ranch'))
            await withAutomaticWork(allowed, () => this.ranchTreasure.tick(this.ranchTreasureContext(allowed)));
    }
    ranchHighVipLimits() {
        const profile = this.ranchRewardProfile;
        if (profile && profile.vip > 0 && profile.expiresAt > this.ranchNowSec())
            return this.gamedata.ranchVipHallLimits?.(profile.vip) ?? { helps: 0, speedups: 0 };
    }
    ranchBirdVip() {
        const profile = this.ranchRewardProfile;
        if (profile && profile.vip > 0 && profile.expiresAt > this.ranchNowSec())
            return this.gamedata.birdTreeVip?.(profile.vip) ?? { level: profile.vip, helpers: 1, idleReduction: 0 };
    }
    ranchBirdContext(revision, active) {
        const check = (reply) => this.checkRanchSpriteReply(revision, reply) && (active?.() ?? true);
        const currentVip = () => this.ranchBirdVip();
        return {
            cgi: this.cgi, now: () => this.ranchNowMs() / 1000, friends: this.cachedFriends,
            get vip() { return currentVip(); },
            species: (id) => this.gamedata.bird?.(id), treeLevel: (level) => this.gamedata.birdTreeLevel?.(level),
            gold: () => this.status.ranch.goldDiamond,
            check, blockClock: () => { if (revision === this.ranchAuthRevision)
                this.ranchBirdClockBlocked = true; },
            stopForCoins: () => { if (active?.())
                this.pauseRanchResource(BIRD_COINS_STOP); },
            note: (action, message) => { this.noteAction(action); this.log('ranch', message); },
            publish: (home) => {
                if (revision === this.ranchAuthRevision && home === this.lastRanchBirdTree)
                    this.publishRanchBirdTree(home);
            },
            refresh: async () => {
                const { reply, home } = await this.refreshRanchBirdTree();
                return check(reply) ? home : undefined;
            },
        };
    }
    queueRanchBirdWork(work) {
        const revision = this.ranchAuthRevision;
        const request = this.ranchBirdWork.catch(() => undefined).then(() => work(revision));
        this.ranchBirdWork = request;
        return request;
    }
    runCurrentRanchBirdTree() {
        return this.queueRanchBirdWork(async (revision) => {
            if (revision !== this.ranchAuthRevision || !this.session.loggedIn)
                return false;
            if (!this.lastRanchBirdTree)
                return true;
            return this.runRanchBirdRound(revision, this.lastRanchBirdTree);
        });
    }
    async runRanchBirdRound(revision, home) {
        const allowed = this.workGate();
        const active = () => revision === this.ranchAuthRevision && allowed('ranch');
        return this.withRanchResourceRound(revision, active, () => runRanchBirdTree(this.ranchBirdContext(revision, active), home, this.ranch));
    }
    async withRanchResourceRound(revision, active, work) {
        const workRevision = this.workPhase.ranch?.revision;
        if (workRevision === undefined || !active())
            return false;
        const round = { authRevision: revision, workRevision, running: true };
        try {
            return await this.ranchResourceRound.run(round, () => withAutomaticWork((domain) => domain === 'ranch' && active(), work));
        }
        finally {
            round.running = false;
        }
    }
    withHighHallWork(revision, active, run) {
        return this.withRanchResourceRound(revision, active, () => run(() => {
            if (active())
                this.pauseRanchResource(HIGH_FEED_STOP);
        }));
    }
    checkFarmRanchFriendTiming() {
        const uid = this.session.uId;
        const active = () => this.session.uId === uid && this.canWork('farm') && !this.global.safeMode;
        if (!uid || !this.cachedFriends.length || !active())
            return;
        this.ranchEngine.applyFarmFriendTiming(this.ranchFriendWorkContext(uid, active), pastureUids => this.farmEngine.ranchFriendTiming(uid, this.farmNowSec(), pastureUids, this.farm, this.gamedata));
    }
    async checkFarmFriendClock() {
        const uId = this.session.uId;
        const farm = this.farm;
        if (!this.session.loggedIn || !uId || !this.workEnabled('farm'))
            return;
        const revision = this.ranchAuthRevision;
        const allowed = this.workGate();
        const active = () => revision === this.ranchAuthRevision && this.session.uId === uId && allowed('farm')
            && this.farm === farm && !this.global.safeMode;
        try {
            await withAutomaticWork(domain => domain === 'farm' && active(), () => {
                const context = this.farmFriendContext(active);
                return Promise.all([
                    this.farmEngine.runDueFarmFriends(context),
                    this.farmEngine.runPeriodicFriendSmallHand(context),
                ]);
            });
        }
        catch (error) {
            if (active() && !(error instanceof AutomaticWorkSuspended))
                this.log('farm', `好友农场到期回访失败：${error}`);
        }
    }
    async checkRanchFriendClock() {
        if (this.ranchLoginRequest)
            return;
        const allowed = this.workGate();
        const revision = this.ranchAuthRevision;
        const ranch = this.ranch;
        const friends = this.cachedFriends;
        const currentFriends = () => this.cachedFriends;
        const active = () => revision === this.ranchAuthRevision && allowed('ranch') && this.ranch === ranch
            && !this.global.safeMode;
        const uId = this.session.uId;
        if (!this.session.loggedIn || !uId || friends.length === 0)
            return;
        try {
            await withAutomaticWork(domain => domain === 'ranch' && active(), () => {
                const context = this.ranchFriendWorkContext(uId, active);
                return Promise.all([
                    this.ranchEngine.runDueFriendPastures({ ...context, active: () => active() && currentFriends() === friends }),
                    this.ranchEngine.runPeriodicFriendSmallHand({ ...context, get friends() { return currentFriends(); } }),
                ]);
            });
        }
        catch (error) {
            if (active() && !(error instanceof AutomaticWorkSuspended))
                this.log('ranch', `好友牧场到期回访失败：${error}`);
        }
    }
    /** 0x769f53 calls 0x6abaa8 before requesting the self pasture in the maintenance timer. */
    ranchOwnClockDue() {
        const pasture = this.lastRawEnter;
        const observedAt = pasture && ranchPastureReadAt(pasture);
        if (!pasture || !observedAt)
            return false;
        const now = this.ranchNowMs() / 1000;
        const lastServerDay = ranchServerTimestampDay(this.lastRanchServerTime ?? observedAt);
        const nowDay = desktopRanchDay(now);
        if (Math.trunc(Math.abs(nowDay - lastServerDay) * 1440) > 10)
            return true;
        if (this.ranchEngine.ownGrassBlocked(pasture))
            return false;
        const animals = ranchOwnAnimals(pasture);
        if (ranchOwnAnimalStageDue(animals, observedAt, now, this.ranch.myPost))
            return true;
        // 0x6abc9e scans the stored research array. The collection path checks building capacity after Enter.
        if (ranchResearchHouses.some(house => ranchResearchSlots(pasture, house).some(({ animalId, endTime }) => animalId > 0 && nowDay >= ranchServerTimestampDay(endTime))))
            return true;
        if (!Array.isArray(pasture.animal) || (!this.ranch.woAutoStock && !this.ranch.peAutoStock))
            return false;
        return ranchStockCheckDue(this.ranch, pasture, animals, (id) => this.gamedata.animal(id));
    }
    async checkRanchOwnClock() {
        if (this.queueTrainingCanTick) {
            if (this.ranch.useTool && this.canWork('ranch'))
                this.queueTrainingCanTick();
            return;
        }
        if ((this.loopBusy && !this.farmLoopActive) || this.ranchOwnTimerRequest || this.ranchHighTimerRequest || this.ranchBirdTimerRequest || this.ranchLoginRequest
            || this.ranchTrainingRunning || this.ranchAnimalMenuRevision === this.ranchAuthRevision)
            return;
        const allowed = this.workGate();
        if (!allowed('ranch'))
            return;
        const cansDue = this.ranch.useTool && this.ranchCanClock.due(this.lastRawEnter, this.ranchNowMs() / 1000, this.gamedata);
        if (!cansDue && (this.loopBusy || !this.ranchOwnClockDue()))
            return;
        const task = withAutomaticWork((domain) => domain === 'ranch' && allowed('ranch'), () => this.runDomainCycle('ranch', true))
            .catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('ranch', `自家牧场到期查询失败：${error}`);
        });
        this.ranchOwnTimerRequest = task;
        try {
            await task;
        }
        finally {
            if (this.ranchOwnTimerRequest === task)
                this.ranchOwnTimerRequest = undefined;
        }
    }
    async checkRanchBirdClock(monotonic = performance.now()) {
        const home = this.lastRanchBirdTree;
        if (!home || this.ranchBirdClockBlocked || this.loopBusy || this.ranchOwnTimerRequest || this.ranchHighTimerRequest || this.ranchBirdTimerRequest || this.ranchLoginRequest
            || monotonic - this.lastRanchBirdTimerPoll < 5000)
            return;
        const allowed = this.workGate();
        const capacity = home.level === undefined ? undefined : this.gamedata.birdTreeLevel?.(home.level)?.slots;
        if (!allowed('ranch') || !birdTreeNeedsRefresh(home, this.ranchNowMs() / 1000, this.ranch, capacity, this.ranchBirdVip()))
            return;
        this.lastRanchBirdTimerPoll = monotonic;
        const task = withAutomaticWork((domain) => domain === 'ranch' && allowed('ranch'), () => this.queueRanchBirdWork(async (revision) => {
            if (!allowed('ranch') || revision !== this.ranchAuthRevision || this.ranchBirdClockBlocked)
                return;
            const context = this.ranchBirdContext(revision);
            const fresh = await context.refresh();
            if (fresh && allowed('ranch'))
                await this.runRanchBirdRound(revision, fresh);
        })).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('ranch', `栖息大树到期查询失败：${error}`);
        });
        this.ranchBirdTimerRequest = task;
        try {
            await task;
        }
        finally {
            if (this.ranchBirdTimerRequest === task)
                this.ranchBirdTimerRequest = undefined;
        }
    }
    upgradeSelectedRanchBird(id, slot) {
        return this.queueRanchBirdWork(async (revision) => {
            if (revision !== this.ranchAuthRevision || !this.session.loggedIn)
                return { ok: false, message: '请登录后升级飞鸟' };
            const allowed = this.workGate();
            const wasWorking = allowed('ranch');
            const workRevision = this.workPhase.ranch?.revision;
            const context = this.ranchBirdContext(revision);
            // N34Click reads the selected row and the current materials before its first request.
            const home = this.lastRanchBirdTree;
            const matches = home?.birds.filter(row => row.id === id && (slot === undefined || row.slot === slot));
            if (!home?.registered || matches?.length !== 1)
                return { ok: false, message: '请刷新大树后选择自己的飞鸟' };
            const bird = matches[0];
            if (bird.status === 3)
                return { ok: false, message: '无法升级好友协助的飞鸟' };
            const result = await upgradeRanchBird(context, home, bird, true);
            if (result === 'ineligible')
                return { ok: false, message: '该飞鸟没有可用的升级或材料不足' };
            if (result === 'success') {
                context.publish(home);
                // N34Click at 0x76df15 reenters the full tree handler after the confirmed upgrade.
                const active = () => revision === this.ranchAuthRevision && this.session.loggedIn
                    && (wasWorking ? allowed('ranch') : this.workPhase.ranch?.revision === workRevision);
                const finish = async () => {
                    const followUp = this.ranchBirdContext(revision, active);
                    const fresh = await followUp.refresh();
                    return fresh ? runRanchBirdTree(followUp, fresh, this.ranch) : false;
                };
                try {
                    if (wasWorking)
                        await this.withRanchResourceRound(revision, active, finish);
                    else if (active())
                        await withAutomaticWork((domain) => domain === 'ranch' && active(), finish);
                }
                catch (error) {
                    if (!(error instanceof AutomaticWorkSuspended))
                        throw error;
                }
            }
            return result === 'success' ? { ok: true, message: `升级 [${bird.name}] 成功` }
                : { ok: false, message: '飞鸟升级未确认' };
        });
    }
    upgradeSelectedRanchTree() {
        return this.queueRanchBirdWork(async (revision) => {
            if (revision !== this.ranchAuthRevision || !this.session.loggedIn)
                return { ok: false, message: '请登录后升级栖息大树' };
            const context = this.ranchBirdContext(revision);
            const home = await context.refresh();
            const cost = home?.level === undefined ? undefined : context.treeLevel(home.level)?.upgradePower;
            if (!home?.registered || home.managed || cost === undefined || (home.power ?? 0) < cost) {
                return { ok: false, message: '当前栖息大树未达到升级条件' };
            }
            const reply = await this.cgi.callMCOnce('TreeLevelUp', {});
            if (!context.check(reply))
                return { ok: false, message: reply.message };
            await context.refresh();
            return birdReplyOk(reply) ? { ok: true, message: '升级栖息大树成功' } : { ok: false, message: '大树升级未确认' };
        });
    }
    async checkRanchHighClock(monotonic = performance.now()) {
        const home = this.lastRawHighAnimals;
        if (!home || this.loopBusy || this.ranchOwnTimerRequest || this.ranchBirdTimerRequest || this.ranchHighTimerRequest || this.ranchLoginRequest
            || monotonic - this.lastRanchHighTimerPoll < 5000)
            return;
        const allowed = this.workGate();
        if (!allowed('ranch'))
            return;
        const vipLimits = this.ranchHighVipLimits();
        const options = this.ranch;
        if (!ranchHighNeedsRefresh(home, this.ranchNowMs() / 1000, options, (aid) => this.gamedata.highAnimal?.(aid), vipLimits))
            return;
        this.lastRanchHighTimerPoll = monotonic;
        const revision = this.ranchAuthRevision;
        const active = () => allowed('ranch') && revision === this.ranchAuthRevision && this.ranch === options;
        const check = (reply) => active() && this.checkRanchSpriteReply(revision, reply);
        const task = withAutomaticWork((domain) => domain === 'ranch' && active(), async () => {
            const fresh = await this.refreshRanchHighHall();
            if (!check(fresh) || !this.ranchHighReadConfirmed || fresh.data !== this.lastRawHighAnimals)
                return;
            const lists = this.friendListsProvider?.();
            await this.ranchEngine.runHighHall({
                cgi: this.cgi, gamedata: this.gamedata, ranch: options, nowSec: () => this.ranchNowMs() / 1000,
                log: (channel, message) => this.log(channel, message), noteAction: (action) => this.noteAction(action),
                rawHighAnimals: this.lastRawHighAnimals, refreshOwnRanchHigh: () => this.refreshRanchHighHall(),
                currentOwnRanchHigh: () => active() ? this.lastRawHighAnimals : null,
                withHighHallWork: (run) => this.withHighHallWork(revision, active, run),
                ranchHighVipLimits: vipLimits, friends: this.cachedFriends,
                whiteList: new Set(Array.isArray(lists?.white) ? lists.white : []),
            }, check);
        }).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('ranch', `大厅到期查询失败：${error}`);
        });
        this.ranchHighTimerRequest = task;
        try {
            await task;
        }
        finally {
            if (this.ranchHighTimerRequest === task)
                this.ranchHighTimerRequest = undefined;
        }
    }
    async runRanchGoldCans() {
        if (!this.ranch.jzBuyTools || (this.lastRawHighAnimals && ranchHighManaged(this.lastRawHighAnimals, this.ranchNowSec())))
            return true;
        const allowed = this.ranchSessionGate();
        if (!allowed('ranch'))
            return false;
        return withAutomaticWork(allowed, async () => {
            const reply = await buyRanchGoldCans(this.cgi);
            if (reply.authExpired && allowed('ranch'))
                this.handleAuthExpired(reply.message);
            if (!allowed('ranch') || reply.banUntil || reply.freqCooldownUntil)
                return false;
            if (!ranchHighConfirmed(reply))
                return true;
            this.noteAction('金钻购买罐头');
            this.log('ranch', '购买[普通罐头]×5  金钻-400');
            const bag = await this.cgi.getPasturePackage();
            if (bag.authExpired && allowed('ranch'))
                this.handleAuthExpired(bag.message);
            return allowed('ranch') && !bag.banUntil && !bag.freqCooldownUntil;
        });
    }
    runRanchSpriteDaily(rewardsOnly = false) {
        const allowed = this.ranchSessionGate();
        const revision = this.ranchAuthRevision;
        const options = { autoBuyToyJb: this.ranch.autoBuyToyJb, autoBuyToyJz: this.ranch.autoBuyToyJz };
        const run = this.ranchSpriteWork.catch(() => false).then(() => {
            if (!allowed('ranch'))
                return false;
            return withAutomaticWork(allowed, async () => {
                const context = {
                    cgi: this.cgi,
                    refreshStock: () => this.loadRanchSpriteStock(revision),
                    check: (reply) => {
                        if (reply.authExpired && allowed('ranch'))
                            this.handleAuthExpired(reply.message);
                        return allowed('ranch') && !reply.banUntil && !reply.freqCooldownUntil;
                    },
                    record: (action, message) => {
                        this.noteAction(action);
                        this.log('ranch', message);
                    },
                };
                if (rewardsOnly)
                    return await claimFreeRanchSprite(context) && await this.runRanchGoldCans();
                return buyRanchSpriteToys(context, options);
            });
        });
        this.ranchSpriteWork = run;
        return run;
    }
    runRanchHouseUpgrades() {
        const allowed = this.ranchSessionGate();
        const run = this.ranchHouseUpgradeWork.catch(() => false).then(() => {
            if (!allowed('ranch'))
                return false;
            const pasture = this.lastRawEnter;
            if (!pasture)
                return true;
            return withAutomaticWork(allowed, () => this.ranchEngine.runHouseUpgrades({
                cgi: this.cgi, uId: this.session.uId, ranch: this.ranch,
                currentAccount: () => ({ level: this.status.ranch.level, money: this.ranchCoins }),
                noteAction: (label) => this.noteAction(label), log: (channel, text) => this.log(channel, text),
                refreshOwnPastureAfterHarvest: async () => await this.refreshRanchData(true) ? this.lastRawEnter : null,
            }, pasture, (reply) => {
                if (reply.authExpired && allowed('ranch'))
                    this.handleAuthExpired(reply.message);
                return allowed('ranch') && !reply.banUntil && !reply.freqCooldownUntil;
            }));
        });
        this.ranchHouseUpgradeWork = run;
        return run;
    }
    /** The settings form's OK handler at 0x69228a queues the upgrade before toy purchases. */
    async confirmRanchOptions() {
        try {
            await this.ranchLoginRequest;
            void this.runDesktopRanchAutoSale();
            if (await this.runRanchHouseUpgrades())
                await this.runRanchSpriteDaily();
        }
        catch (error) {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('ranch', `应用牧场设置失败：${error}`);
        }
    }
    /** 0x75b4ec arms a toy refresh 600,000 ms after the game day changes. */
    async checkRanchDailyClock(monotonic = performance.now()) {
        if (!this.ranchSessionGate()('ranch') || this.ranchLoginRequest)
            return;
        const day = experienceDay(this.ranchNowSec());
        if (day !== this.ranchDailyDay) {
            this.ranchDailyDay = day;
            this.log('ranch', '清空昨日统计数据');
            this.ranchToyDueAt = monotonic + 600_000;
        }
        if (this.ranchToyDueAt !== undefined && monotonic >= this.ranchToyDueAt) {
            this.ranchToyDueAt = undefined;
            await this.runRanchSpriteDaily();
        }
        await this.checkRanchEarlyReset(monotonic);
    }
    /** 0x758748 chooses the QQ-specific hour. 0x6b9d07 runs the Yellow Diamond reward branch. */
    async checkRanchEarlyReset(monotonic = performance.now()) {
        if (!this.session.loggedIn || !this.session.uId || !this.lastRawEnter || !/^\d+$/.test(this.session.qq))
            return;
        const farmTime = this.session.farmNow?.() ?? this.session.now();
        const hour = new Date(farmTime + 8 * 3600_000).getUTCHours();
        if (hour !== Number(this.session.qq.at(-1)) % 5 + 1 || monotonic - this.lastEarlyRanchReset <= 3600_000)
            return;
        this.lastEarlyRanchReset = monotonic;
        this.ranchRecoverySaleQueued = false;
        this.ranchEngine.resetHelpDetection(this.ranchHelpContext(this.session.uId), true);
        this.ranchTrainingProgress = undefined;
        this.experienceLimits.clear(experienceDay(this.ranchNowSec()), 'ranch');
        const profile = this.ranchRewardProfile;
        const allowed = this.ranchSessionGate();
        if (profile?.uid === this.session.uId && allowed('ranch')) {
            await withAutomaticWork(allowed, async () => {
                if (await this.checkRanchAtlas(false) && await this.claimRanchDailyRewards(profile.uid, allowed)
                    && await this.runRanchLoginSignin(allowed)
                    && await this.runRanchSpriteDaily(true))
                    await this.runRanchDailyFinish(allowed);
            });
            if (allowed('ranch'))
                void this.runDesktopRanchAutoSale();
        }
    }
    checkRanchAtlas(refreshHistory) {
        const series = this.gamedata.animalBookSeries?.();
        if (!this.gamedata.animals?.length || (!series?.size && !(refreshHistory && this.ranch.mchBookAnimal)))
            return Promise.resolve(true);
        const atlas = this.ranchAtlas;
        const revision = this.ranchAuthRevision;
        const uid = this.session.uId;
        const sameSession = () => this.session.loggedIn && this.session.uId === uid && this.ranchAuthRevision === revision;
        const check = this.ranchAtlasWork.catch(() => false).then(() => {
            if (!sameSession())
                return false;
            return atlas.checkSeries({
                cgi: this.cgi, animals: this.gamedata.animals, series: series ?? new Map(),
                now: () => this.ranchNowSec(),
                check: (reply) => {
                    if (reply.authExpired && sameSession())
                        this.handleAuthExpired(reply.message);
                    return sameSession() && !reply.banUntil && !reply.freqCooldownUntil;
                },
                reward: (name, coins, display) => {
                    this.setRanchCoins(this.ranchCoins + coins);
                    this.ranchVitalsVersion++;
                    this.noteAction('领取牧场图鉴奖励');
                    this.log('ranch', `领取牧场图鉴系列「${name}」奖励 ${display} 金币`);
                },
            }, refreshHistory);
        });
        this.ranchAtlasWork = check;
        return check;
    }
    /** 0x6a56f2 runs the Gold Diamond book from the full own-pasture activity pass. */
    checkRanchGoldBook() {
        const pasture = this.lastRawEnter;
        const chapters = this.gamedata.ranchGoldBookChapters?.();
        if (!this.ranch.mchBookAnimal || !pasture || !Array.isArray(pasture.animal) || !chapters?.length)
            return Promise.resolve(true);
        const allowed = this.ranchSessionGate();
        if (!allowed('ranch'))
            return Promise.resolve(true);
        if (this.ranchGoldBookWork)
            return this.ranchGoldBookWork;
        if (this.ranchGoldBookSnapshot === pasture)
            return Promise.resolve(true);
        this.ranchGoldBookSnapshot = pasture;
        const atlas = this.ranchAtlas;
        const check = (reply) => {
            if (reply.authExpired && allowed('ranch'))
                this.handleAuthExpired(reply.message);
            return allowed('ranch') && !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil;
        };
        const activeAnimals = new Set(ranchOwnAnimals(pasture).map((row) => ranchInventoryInt32(row.cId)));
        const task = withRanchStorage(this.cgi, async () => allowed('ranch') && runRanchGoldBook({
            cgi: this.cgi, qq: this.session.qq, chapters, activeAnimals, check,
            progress: (id) => {
                const animal = this.gamedata.animal(id);
                return animal && atlas.goldBookProgress(id);
            },
            record: (action, message) => {
                this.noteAction(action);
                this.log('ranch', message);
            },
        })).finally(() => {
            if (this.ranchGoldBookWork === task)
                this.ranchGoldBookWork = undefined;
        });
        this.ranchGoldBookWork = task;
        return task;
    }
    async shareRanchHarvestBook(reply) {
        const share = ranchHarvestBookShare(reply);
        if (!share)
            return;
        const revision = this.ranchAuthRevision;
        if (share.act === 2 && !await this.checkRanchAtlas(false))
            return;
        if (!this.session.loggedIn || this.ranchAuthRevision !== revision)
            return;
        const shared = await this.cgi.callMCOnce('MCBooksShare', { ...share });
        if (this.ranchAuthRevision !== revision)
            return;
        if (shared.authExpired)
            this.handleAuthExpired(shared.message);
        if (!ranchBookShareConfirmed(shared))
            return;
        if (share.act === 2) {
            this.log('ranch', '领取图鉴系列点亮奖励 金币+1000');
        }
        else {
            this.addRanchExperience(20);
            this.log('ranch', share.act === 1 ? '领取动物点亮奖励 经验+20' : '领取动物(★★★)奖励 经验+20');
        }
    }
    observeFarmNativeReply(action, reply, params) {
        if (action === 'NCBag')
            this.fishFeeding.observeBag(reply);
        if (action === 'NCTool')
            this.fishFeeding.observeCatalog(reply);
        if (action === 'NCBuyDQ' || action === 'NCFishUsePearl') {
            const data = experienceReply(reply);
            if (data && (action === 'NCBuyDQ' ? ranchInventoryInt64(params.type) === 24n && ranchInventoryInt64(data.code) === 1n
                : ranchTextIsZero(data.ecode)))
                this.fishFeeding.invalidateStock();
        }
        if (action === 'Scarify' || action === 'ScarifyVIP') {
            for (const message of scarifyMessages(reply, id => this.gamedata.crop(id)?.name, action === 'ScarifyVIP'))
                this.log('farm', message);
        }
        if (action === 'NCHBShopHome' || action === 'NCHBShopBuy') {
            const shop = timeYardReply(reply);
            if (shop)
                this.farmEngine.jieqiOrders.setSunBalance(shop.sun);
        }
        this.farmFrequency.observe(action, reply, params, this.farmNowSec(), (id) => this.gamedata.crop(id) !== undefined);
        if (action === 'NCGetWish' && experienceInteger(params.reg) !== 1 && wishHomeRejected(reply))
            this.invalidateWishStatus();
        if (action === 'NCHelpWish') {
            const growth = wishBlessingGrowth(reply);
            if (growth) {
                this.status.farm.wish.level = growth.lv;
                this.status.farm.wish.grow = Number(growth.grow);
                if (this.lastRawWish)
                    this.lastRawWish = { ...this.lastRawWish, ...growth };
            }
            else if (ranchInventoryInt64(reply.data?.ecode) === -400n) {
                this.farmEngine.observeFriendWishCount(this.session.uId, 12, this.farmNowSec());
            }
        }
        if (action === 'GetStorage' || action === 'FishStore') {
            const buyway = experienceInteger(params.buyway) === 1 ? 1 : undefined;
            if (action === 'GetStorage') {
                const data = !reply.banUntil && !reply.freqCooldownUntil && experienceReply(reply);
                const rows = data && readFarmFruitRows(data, this.gamedata, buyway);
                if (rows)
                    this.rememberStoragePartition('crop', rows, buyway);
            }
            else {
                const rows = readFishStorageRows(reply, this.gamedata, buyway);
                if (rows)
                    this.rememberStoragePartition('fish', rows, buyway);
            }
        }
        if (action === 'NCMyHistory' && String(params.uId ?? params.ownerId) === this.session.uId) {
            this.rememberFarmBagBook(reply);
        }
        if (action === 'NCWorkHome' || action === 'NCWorkGetTimes' || action === 'NCWorkPlant' ||
            action === 'NCWorkBuy' || action === 'NCWorkFreeCD' || action === 'NCWorkUpgrade') {
            const ownWorkHome = action === 'NCWorkHome' && String(params.ownerId ?? params.uid) === this.session.uId;
            const data = ownWorkHome ? workshopHomeData(reply) : experienceReply(reply);
            if (ownWorkHome && workshopHomeLocked(reply))
                this.status.farm.work.locked = true;
            if (data && (ownWorkHome || ranchTextIsZero(data.ecode))) {
                const work = this.status.farm.work;
                if (ownWorkHome) {
                    delete work.locked;
                    work.level = ranchInventoryInt32(data.level);
                    work.cdTool = ranchInventoryInt32(data.cdtool);
                    work.freeCd = ranchInventoryInt32(data.freeCDTimes);
                    work.recipeCount = Array.isArray(data.recipeList) ? data.recipeList.length : 0;
                    work.remainingTimes = workshopRemainingTimes(data);
                    const owned = workshopOwned(data);
                    if (owned)
                        this.learnedWorkshopRecipes = owned;
                }
                else if (action === 'NCWorkBuy' || action === 'NCWorkUpgrade') {
                    const cost = action === 'NCWorkBuy'
                        ? this.gamedata.recipe(ranchInventoryInt32(params.recipeid))?.buyCoupon
                        : this.gamedata.workshopUpgradeCosts.get(work.level);
                    const wallet = this.status.farm.wallet;
                    if (cost !== undefined && wallet?.coupon !== undefined) {
                        this.setFarmWalletCoupons(wallet, BigInt(wallet.couponExact ?? Math.trunc(wallet.coupon)) - BigInt(cost));
                    }
                    if (action === 'NCWorkBuy') {
                        work.recipeCount++;
                        const id = ranchInventoryInt32(params.recipeid);
                        if (id > 0)
                            (this.learnedWorkshopRecipes ??= new Set()).add(id);
                    }
                    else
                        work.level++;
                }
                else if (action === 'NCWorkFreeCD') {
                    const count = experienceInteger(params.num);
                    if (count !== undefined && count > 0) {
                        const freeUsed = Math.min(work.freeCd, count);
                        work.freeCd -= freeUsed;
                        work.cdTool = Math.max(0, work.cdTool - (count - freeUsed));
                    }
                }
                else if (work.remainingTimes !== undefined && action === 'NCWorkGetTimes') {
                    work.remainingTimes = (work.remainingTimes + 1) | 0;
                }
                else if (work.remainingTimes !== undefined && action === 'NCWorkPlant') {
                    const count = experienceInteger(params.num);
                    if (count !== undefined && count > 0)
                        work.remainingTimes = Math.max(0, work.remainingTimes - count);
                }
            }
        }
        if (action === 'NCWorkHarvest' || action === 'NCOrderCommit')
            this.farmEngine.workshopStock.invalidateStock();
        if (this.transportOrderHome) {
            const { fruits, products } = this.transportOrderStock;
            const changedFruits = action === 'Harvest' || action === 'HarvestVIP' || action === 'Scrounge'
                || action === 'SaleCrop' || action === 'SaleAll' || action === 'NCWorkPlant' || action === 'NCOrderCommit';
            const changedProducts = action === 'NCWorkHarvest' || action === 'NCWorkSale' || action === 'NCOrderCommit';
            if ((changedFruits && fruits) || (changedProducts && products)) {
                this.hydrateTransportOrders(this.transportOrderHome, {
                    fruits: changedFruits ? undefined : fruits,
                    products: changedProducts ? undefined : products,
                });
            }
        }
        try {
            this.farmDaily.observe(action, reply, params);
        }
        catch {
            this.log('farm', '保存农场今日统计失败');
        }
    }
    async observeRanchNativeReply(action, reply) {
        const levels = action === 'OpenWoPe' ? ranchUpgradedHouseLevels(reply) : undefined;
        if (levels) {
            this.ranchHouseLevels = levels;
            if (this.lastRawEnter) {
                const items = this.lastRawEnter.items;
                this.lastRawEnter.items = { ...items, 2: { ...items?.[2], lv: levels.wo }, 3: { ...items?.[3], lv: levels.pe } };
            }
        }
        if (action === 'MCTool')
            this.ranchCanClock.observe(action, reply);
        if (action === 'MCGetBag') {
            this.ranchAtlas.rememberBagLevels(reply, id => this.gamedata.animal(id));
            const bag = this.ranchCanClock.observe('MCGetBag', reply)?.rows;
            if (bag) {
                this.ranchEngine.rememberBagGrass(reply, bag);
                this.ranchCubStockNeedsRead = false;
            }
        }
        if (action === 'SaleCub' || action === 'SaleAllCub' || action === 'RaiseCub' || action === 'BuyAnimal') {
            this.ranchCubStockNeedsRead = true;
        }
        if (action === 'SaleAnimal' || action === 'SaleAllAnimal') {
            this.ranchProductStockNeedsRead = true;
        }
        const revision = this.ranchAuthRevision;
        const serverTime = ranchPastureReadAt(reply.data);
        if (serverTime)
            this.lastRanchServerTime = serverTime;
        this.ranchFrequency.observe(action, reply, this.ranchNowSec());
        if (action === 'MCGetStorage') {
            this.ranchAtlas.rememberStoragePrices(reply, id => this.gamedata.animal(id));
            this.rememberRanchStorage(reply);
        }
        if (reply.ok && action === 'GetAnimals' && Array.isArray(reply.data)) {
            this.ranchAtlas.rememberCatalog(reply.data, this.gamedata.animals ?? [], this.ranchNowSec());
            this.ranchTrainingPrices.clear();
            for (const row of reply.data) {
                const id = ranchInventoryInt32(row?.cId);
                const price = ranchNonnegativeInt32(row?.price);
                if ((id === RANCH_TRAINING_CUB.wo.id || id === RANCH_TRAINING_CUB.pe.id) && price !== undefined
                    && this.ranchAtlas.quoteMatchesCurrentAnimal(id)) {
                    this.ranchTrainingPrices.set(id, price);
                }
            }
        }
        if (action === 'MCMyHistory' && ranchBagRows(reply))
            this.ranchAtlas.rememberHistory(reply);
        const revenue = ranchRevenue(action, reply, this.lastRawEnter?.animal, id => this.gamedata.animal(id));
        if (action === 'MCAnimalDonate' && revenue?.money) {
            const species = ranchInventoryInt32(reply.data.cId);
            const name = this.gamedata.animal(species)?.name;
            if (name)
                this.log('ranch', `捐赠 [${name}] 金币+${revenue.money}`);
        }
        const harvestExp = (action === 'HarvestA' || action === 'HarvestP') && this.ranchDaily
            && this.ranchLiveExp !== undefined ? revenue?.exp ?? 0 : 0;
        const experienceHome = this.ranchExperienceHomeRevision;
        // An older pending Enter must not replace this receipt's base while prices are being read.
        if (harvestExp)
            this.ranchVitalsVersion++;
        else if (revenue)
            this.addRanchExperience(revenue.exp);
        if (action === 'HarvestA') {
            try {
                await this.shareRanchHarvestBook(reply);
            }
            catch (error) {
                if (!(error instanceof AutomaticWorkSuspended))
                    this.log('ranch', `牧场图鉴分享失败：${error}`);
            }
        }
        if (!this.ranchDaily || revision !== this.ranchAuthRevision)
            return;
        try {
            await this.ranchDaily.recordRevenue(revenue, this.ranchAtlas, id => this.gamedata.animal(id), (source) => source === 'catalog' ? this.cgi.getAnimals() : this.cgi.getPastureRepertory(), () => revision === this.ranchAuthRevision, (action === 'HarvestA' || action === 'HarvestP') && Array.isArray(reply.data) && Array.isArray(reply.data[action === 'HarvestA' ? 1 : 2])
                ? message => this.log('ranch', message) : undefined, action === 'Steal' ? (reply.ranchStealAmounts = []) : undefined, harvestExp ? () => {
                if (experienceHome === this.ranchExperienceHomeRevision && revision === this.ranchAuthRevision)
                    this.addRanchExperience(harvestExp);
            } : undefined);
        }
        catch {
            this.log('ranch', '保存牧场今日统计失败');
        }
    }
    /** 0x7260c0 runs the Xuanyuan homepage and its claims before the desktop magic homepage. */
    readMagicPoolHome(active) {
        const readId = ++this.magicPoolHomeReadId;
        const revision = this.ranchAuthRevision;
        const sameSession = () => revision === this.ranchAuthRevision;
        const canClaim = () => sameSession() && this.session.loggedIn && active();
        const canWorkPool = () => canClaim() && Boolean(this.farm?.autoMagicPool);
        const previous = this.magicPoolHomeQueue ?? Promise.resolve();
        const pending = previous.then(async () => {
            if (!sameSession())
                return;
            if (canWorkPool() && this.magicPoolHomeRetry) {
                if (Date.now() < this.magicPoolHomeRetry.at)
                    return;
                this.cancelMagicPoolHomeRetry();
            }
            for (const tryRefineFruit of [true, false]) {
                const response = await this.fetchMagicPoolHome(canClaim, sameSession);
                if (!response || !sameSession())
                    return;
                const reply = response.ok && desktopEcode(response) !== '0' ? { ...response, ok: false } : response;
                if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil)
                    return { readId, reply };
                const pool = experienceReply(reply);
                if (pool && Array.isArray(pool.land))
                    this.cancelMagicPoolHomeRetry();
                if (!canWorkPool())
                    return { readId, reply };
                if (experienceInteger(reply.data?.ecode) === -1) {
                    this.deferMagicPoolHome();
                    return { readId, reply };
                }
                if (!pool)
                    return { readId, reply };
                if (this.magicPoolHomeOffersRefineFruit(pool)) {
                    if (!tryRefineFruit || this.magicPoolRefineFruitSubmitted)
                        return { readId, reply };
                    const gift = await withAutomaticWork((domain) => domain === 'farm' && canWorkPool(), () => this.cgi.claimMagicPoolRefineFruit()).catch((error) => {
                        if (error instanceof AutomaticWorkSuspended)
                            return undefined;
                        throw error;
                    });
                    if (!sameSession())
                        return;
                    if (!gift)
                        return { readId, reply };
                    if (gift.authExpired || gift.banUntil || gift.freqCooldownUntil)
                        return { readId, reply: gift };
                    const code = desktopEcode(gift);
                    if (code === '0' || code === undefined || isRetryableError(gift.data))
                        this.magicPoolRefineFruitSubmitted = true;
                    const result = experienceReply(gift);
                    if (code === '0' && result && canWorkPool() && !isRetryableError(gift.data)) {
                        const count = typeof result.add === 'string' || typeof result.add === 'number' ? result.add : '';
                        this.noteAction('领取高级洗练果实');
                        this.log('farm', `领取高级洗练果实+${count}`);
                    }
                    // 0x726257 restarts the magic homepage, including its Xuanyuan check.
                    if (canWorkPool())
                        continue;
                    return { readId, reply };
                }
                if (experienceInteger(pool.ecode) === 0 && pool.newData !== undefined
                    && (experienceInteger(pool.newData) ?? 0) > 0)
                    this.magicPoolRefineFruitSubmitted = false;
                if (!Array.isArray(pool.land) && experienceInteger(pool.level) !== 0)
                    return { readId, reply };
                try {
                    const working = await withAutomaticWork((domain) => domain === 'farm' && canWorkPool(), () => this.runMagicPoolWorkingHome(reply, canWorkPool));
                    if (sameSession())
                        return { readId, reply: working };
                }
                catch (error) {
                    if (!(error instanceof AutomaticWorkSuspended) && sameSession())
                        this.log('farm', `魔法池首页任务失败：${error}`);
                }
                if (sameSession())
                    return { readId, reply };
            }
        });
        this.magicPoolHomeQueue = pending.then(() => { }, () => { });
        return pending;
    }
    async fetchMagicPoolHome(active, sameSession) {
        if (active()) {
            const outcome = await withAutomaticWork((domain) => domain === 'farm' && active(), () => claimDesktopXuanyuan({
                cgi: this.cgi, active,
                onClaim: (label, id, gifts) => {
                    this.noteAction(label);
                    this.log('farm', `${label}${id ? ` #${id}` : ''}${gifts ? `：${gifts}` : ''}`);
                },
            })).catch((error) => {
                if (error instanceof AutomaticWorkSuspended)
                    return undefined;
                throw error;
            });
            if (!sameSession())
                return;
            // 0x755771 updates the quota independently of the subsequent magic land read.
            if (this.session.loggedIn && outcome?.daycount !== undefined)
                this.magicPoolXuanyuanDaycount = outcome.daycount;
            const stopped = outcome?.stopped;
            if (stopped?.authExpired || stopped?.banUntil || stopped?.freqCooldownUntil)
                return stopped;
        }
        if (sameSession())
            return this.cgi.getMagicLand();
    }
    magicPoolHomeOffersRefineFruit(home) {
        return experienceInteger(home.ecode) === 0 && (home.newData === 0 || home.newData === '0');
    }
    canProcessMagicPoolLandHome(home) {
        return !this.magicPoolHomeOffersRefineFruit(home) && !this.magicPoolDeferredLandHomes?.has(home);
    }
    cancelMagicPoolHomeRetry() {
        if (this.magicPoolHomeRetry)
            clearTimeout(this.magicPoolHomeRetry.timer);
        this.magicPoolHomeRetry = undefined;
    }
    /** 0x726738 clears the land cache and 0x726758 schedules the same home in one minute. */
    deferMagicPoolHome() {
        this.magicPoolHome = undefined;
        this.magicPoolFields = [];
        this.status.farm.magicPool.lands = [];
        if (this.magicPoolHomeRetry)
            return;
        const revision = this.ranchAuthRevision;
        const at = Date.now() + 60_000;
        const active = () => revision === this.ranchAuthRevision && this.farm?.autoMagicPool && this.canWork('farm');
        const timer = setTimeout(() => {
            if (this.magicPoolHomeRetry?.timer !== timer)
                return;
            this.magicPoolHomeRetry = undefined;
            if (!active())
                return;
            void this.refreshWorkingMagicPool(active, true).catch((error) => {
                if (active())
                    this.log('farm', `魔法池首页重试失败 ${error}`);
            });
        }, 60_000);
        timer.unref();
        this.magicPoolHomeRetry = { at, timer };
    }
    async runMagicPoolWorkingHome(first, active) {
        const options = this.farm;
        const context = {
            cgi: this.cgi, active,
            onAction: (label, message) => {
                this.noteAction(label);
                this.log('farm', message);
            },
        };
        let current = options.mpUpgradeLand ? await upgradeDesktopMagicLands(context, first) : first;
        if (active() && desktopEcode(current) === '0' && experienceInteger(experienceReply(current)?.level) === 0) {
            // 0x726568 sends action 112 again with its first integer argument set to 1.
            current = await this.cgi.callNCOnce('NCMPHome', { id: 1 });
            if (current.ok && desktopEcode(current) !== '0')
                return { ...current, ok: false };
        }
        const pool = experienceReply(current);
        if (!active() || !pool || this.magicPoolHomeOffersRefineFruit(pool) || !Array.isArray(pool.land))
            return current;
        const stopped = await this.runMagicPoolHomeRewards(pool, active);
        if (stopped?.authExpired || stopped?.banUntil || stopped?.freqCooldownUntil)
            return stopped;
        if (!active() || !options.mpOpenLand || this.magicPoolPlantRequest || this.magicPoolOpeningLands
            || !this.canProcessMagicPoolLandHome(pool))
            return current;
        const farmHome = this.lastRawFarm;
        const opening = openDesktopMagicLands({
            ...context, active: () => active() && this.lastRawFarm === farmHome,
            catalog: this.gamedata, coupon: this.magicPoolCoupon(farmHome),
            onBalance: (coupon) => {
                if (active() && this.lastRawFarm === farmHome)
                    this.magicPoolPlantBalance = { farmHome, coupon };
            },
        }, current);
        this.magicPoolOpeningLands = opening;
        try {
            return await opening;
        }
        finally {
            if (this.magicPoolOpeningLands === opening)
                this.magicPoolOpeningLands = undefined;
        }
    }
    magicPoolCoupon(farmHome) {
        if (this.magicPoolPlantBalance && this.magicPoolPlantBalance.farmHome === farmHome)
            return this.magicPoolPlantBalance.coupon;
        return experienceInteger(farmHome?.user?.coupon ?? farmHome?.coupon);
    }
    logDesktopMagicReward(label, message) {
        this.noteAction(label);
        this.log('farm', message);
    }
    logMagicPoolReward(label, detail) {
        this.noteAction(label);
        this.log('farm', detail ? `${label} ${detail}` : label);
    }
    async runMagicPoolHomeRewards(pool, active) {
        const onReward = (label, detail) => this.logMagicPoolReward(label, detail);
        const context = { cgi: this.cgi, active, onReward: (label, message) => this.logDesktopMagicReward(label, message) };
        const stopped = (reply) => reply?.authExpired || reply?.banUntil || reply?.freqCooldownUntil;
        const missions = await claimDesktopMagicMissions(context);
        if (stopped(missions.stopped) || !active())
            return missions.stopped;
        if (!this.guardOperation && !this.magicTowerRoundRunning) {
            this.guardOperation = 'arena';
            try {
                const arena = await runDesktopMagicArena({
                    cgi: this.cgi, pool, active, now: () => this.farmNowSec(), autoMatch: this.farm.mpAutoPk,
                    exchangeItems: this.farm.mpExchangeItems,
                    heroName: id => this.gamedata.magicHeroName(id),
                    onStatus: (data) => { if (active())
                        this.status.farm.magicPool.arena = data; },
                    onAction: onReward,
                    onLog: (message) => this.log('farm', message),
                });
                if (stopped(arena) || !active())
                    return arena;
            }
            finally {
                this.guardOperation = undefined;
            }
        }
        const history = await claimDesktopMagicHistory(context, () => this.farmNowSec());
        if (active() && (history.claimed || history.unresolved)) {
            (this.magicPoolDeferredLandHomes ??= new WeakSet()).add(pool);
        }
        return history.stopped;
    }
    hydrateMagicPoolHome(home, readId, cropNames, wakeTower = false) {
        if (readId < this.magicPoolHomeAppliedId || !Array.isArray(home.land))
            return false;
        const lands = home.land.filter((row) => Boolean(row && typeof row === 'object' && !Array.isArray(row)));
        this.magicPoolHomeAppliedId = readId;
        this.magicPoolHome = home;
        for (const land of lands) {
            const id = experienceInteger(land.landid);
            if (id !== undefined && (experienceInteger(land.crop_id) ?? 0) > 0)
                this.magicPoolPendingPlants.delete(id);
        }
        this.magicPoolFields = magicPoolPlantings(lands, this.gamedata);
        const now = this.farmNowSec();
        const matureByLand = new Map(this.magicPoolFields.map((field) => [field.landId, field.matureAt]));
        this.status.farm.magicPool.altarLevel = experienceInteger(home.altarLevel ?? home.level) ?? 0;
        this.status.farm.magicPool.lands = lands.map((land, index) => {
            const landId = experienceInteger(land.landid) ?? index + 1;
            const cropId = experienceInteger(land.crop_id) ?? 0;
            const plantTime = experienceInteger(land.plantTime) ?? 0;
            const matureAt = matureByLand.get(landId);
            const growing = plantTime > 0 ? `已种 ${Math.max(0, Math.round((now - plantTime) / 60))} 分钟` : '生长中';
            return {
                landId, level: experienceInteger(land.level) ?? 0,
                cropName: cropId > 0 ? ((cropNames ?? this.magicCropNames?.names)?.get(cropId) || this.gamedata.magicCrop(cropId)?.name || `魔法种子#${cropId}`) : '空地',
                state: cropId <= 0 ? '空地' : matureAt !== undefined && now > matureAt ? '可收获' : growing,
            };
        });
        if (wakeTower && !this.magicPoolHomeOffersRefineFruit(home))
            this.queueMagicTowerRound();
        return true;
    }
    dueMagicPoolFields() {
        const now = this.farmNowSec();
        return this.magicPoolFields.filter((field) => {
            const attempt = this.magicPoolHarvestAttempts.get(field.landId);
            return now > field.matureAt && (attempt?.cropId !== field.cropId || attempt.plantTime !== field.plantTime);
        });
    }
    magicTreasureScheduleKey() {
        if (!this.farm.mpAutoDailyModules || !this.farm.mpXbgEnable)
            return '';
        const treasure = this.gamedata.magicPoolRewards.treasure;
        return [this.farm.mpXbgDraws, this.farm.mpXbgResets, this.farm.mpXbgMinutes, treasure?.start, treasure?.end].join('/');
    }
    timedMagicKey(activity) {
        const farm = this.farm;
        if (activity === 'zxz') {
            if (!farm.mpZxzEnable)
                return '';
            return JSON.stringify([farm.mpZxzAutoReward, farm.mpZxzTeamMode, farm.mpZxzTeam1, farm.mpZxzTeam2, farm.mpZxzTeam3,
                farm.mpZxzSeconds, farm.mpZxzAutoAttack, farm.mpZxzHealMode, farm.mpZxzMinLife, farm.mpZxzWaitEnabled,
                farm.mpZxzWaitHour, farm.mpZxzDefaultOrder, farm.mpZxzAttackRules, farm.mpZxzNoAttackTeam1,
                farm.mpZxzOutfitEnable, farm.mpZxzOnlyEquip, farm.mpZxzUndressForHeal, farm.mpZxzOutfit1, farm.mpZxzOutfit2, farm.mpZxzOutfit3]);
        }
        if (!farm.mpAutoDailyModules)
            return '';
        const catalog = this.gamedata.magicPoolRewards;
        if (activity === 'gold') {
            if (!farm.mpGoldEnable)
                return '';
            return JSON.stringify([farm.mpGoldDailyGift, farm.mpGoldAuraItems, farm.mpGoldBullionItems,
                farm.mpGoldMinutes, catalog?.gold?.start, catalog?.gold?.end]);
        }
        if (activity === 'gemVault') {
            if (!farm.mpGemVaultEnable)
                return '';
            return JSON.stringify([farm.mpGemVaultInlay, farm.mpGemVaultCompose, farm.mpGemVaultIdle, farm.mpGemVaultBuy,
                farm.mpGemVaultPoints, farm.mpGemVaultBuyType, farm.mpGemVaultProtected, farm.mpGemVaultMinutes,
                catalog?.gemVault?.start, catalog?.gemVault?.end]);
        }
        if (activity === 'farmBoard') {
            if (!farm.mpFarmBoardEnable)
                return '';
            return JSON.stringify([farm.mpFarmBoardSingle, farm.mpFarmBoardFive, farm.mpFarmBoardAuraBuy, farm.mpFarmBoardCrystalBuy,
                farm.mpFarmBoardReward, farm.mpFarmBoardMinutes, catalog?.farmBoard?.start, catalog?.farmBoard?.end]);
        }
        if (activity === 'xingju') {
            if (!farm.mpXingjuEnable)
                return '';
            return JSON.stringify([farm.mpXingjuDraw, farm.mpXingjuCumulative, farm.mpXingjuFree, farm.mpXingjuAuraBuy,
                farm.mpXingjuExchange, farm.mpXingjuItems, farm.mpXingjuMinutes, catalog?.xingju?.start, catalog?.xingju?.end]);
        }
        if (!farm.mpDragonEnable)
            return '';
        return JSON.stringify([farm.mpDragonHour, farm.mpDragonHeight, farm.mpDragonMinutes, farm.mpDragonJump, farm.mpDragonInvite,
            farm.mpDragonQqList, farm.mpDragonHeightGift, farm.mpDragonRankGift, farm.mpDragonFruit, farm.mpDragonStall,
            farm.mpDragonFertilize, farm.mpDragonLand, farm.mpDragonTool, catalog?.dragonGate?.start, catalog?.dragonGate?.end]);
    }
    runTimedMagicActivity(activity, manual = false) {
        const key = this.timedMagicKey(activity);
        let clock = this.timedMagicActivities.get(activity);
        if (!clock) {
            if (!key)
                return;
            clock = { key, nextAt: 0 };
            this.timedMagicActivities.set(activity, clock);
        }
        if (clock.key !== key) {
            clock.key = key;
            clock.nextAt = 0;
        }
        if (!key || !this.session.loggedIn || (!manual && !this.canWork('farm')))
            return;
        if (clock.work)
            return manual ? clock.work : undefined;
        if (!manual && this.farmNowSec() < clock.nextAt)
            return;
        const label = { gold: '精金活动', gemVault: '仙府密藏', farmBoard: '农场大富翁', xingju: '汴梁星聚', dragonGate: '鱼跃龙门', zxz: '诛仙阵' }[activity];
        const revision = this.ranchAuthRevision;
        const allowed = this.workGate();
        const sameSession = () => revision === this.ranchAuthRevision && this.session.loggedIn;
        const active = () => sameSession() && key === this.timedMagicKey(activity) && (manual || allowed('farm'));
        const context = { ...this.nativeCtx(manual), magicRewardsActive: active };
        const run = () => {
            if (activity === 'gold')
                return runMagicGoldActivity(context);
            if (activity === 'farmBoard')
                return runMagicFarmBoard(context);
            if (activity === 'xingju')
                return runMagicXingju(context);
            if (activity === 'dragonGate')
                return runMagicDragonGate(context);
            if (activity === 'zxz')
                return runMagicZxz(context, manual);
            return withMagicEquipment(this.cgi, async () => active() ? runMagicGemVault(context) : undefined);
        };
        const task = (manual ? run() : withAutomaticWork(domain => domain === 'farm' && active(), run)).then(outcome => {
            if (!outcome || !sameSession())
                return outcome;
            if (key === this.timedMagicKey(activity))
                clock.nextAt = outcome.nextAt;
            if (outcome.authExpired)
                this.handleAuthExpired(`${label}登录态失效`);
            else if (!manual && outcome.actions && active())
                this.noteAction(label);
            return outcome;
        }).catch(error => {
            if (!(error instanceof AutomaticWorkSuspended) && active()) {
                clock.nextAt = this.farmNowSec() + 60;
                this.log('farm', `${label}巡检失败：${error}`);
            }
            return undefined;
        }).finally(() => {
            if (clock.work === task)
                clock.work = undefined;
        });
        clock.work = task;
        return task;
    }
    runMagicTreasureClock(manual = false) {
        const key = this.magicTreasureScheduleKey();
        if (this.magicTreasureSchedule !== key) {
            this.magicTreasureSchedule = key;
            this.magicTreasureNextAt = 0;
        }
        if (!key || !this.session.loggedIn || (!manual && !this.canWork('farm')))
            return;
        if (this.magicTreasureRequest)
            return manual ? this.magicTreasureRequest : undefined;
        if (!manual && this.farmNowSec() < this.magicTreasureNextAt)
            return;
        const revision = this.ranchAuthRevision;
        const allowed = this.workGate();
        const sameSession = () => revision === this.ranchAuthRevision && this.session.loggedIn;
        const active = () => sameSession() && this.magicTreasureScheduleKey() === key && (manual || allowed('farm'));
        const ctx = { ...this.nativeCtx(manual), magicRewardsActive: active };
        const round = () => runMagicPoolTreasureRound(ctx, this.magicTreasurePending);
        const task = (manual ? round() : withAutomaticWork(domain => domain === 'farm' && active(), round)).then((outcome) => {
            if (sameSession()) {
                this.magicTreasurePending = outcome.pending;
                if (this.magicTreasureScheduleKey() === key)
                    this.magicTreasureNextAt = outcome.nextAt;
                if (outcome.authExpired)
                    this.handleAuthExpired('寻宝阁登录态失效');
                else if (!manual && outcome.actions)
                    this.noteAction('寻宝阁');
            }
            return outcome;
        }).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended) && active()) {
                this.magicTreasureNextAt = this.farmNowSec() + 60;
                this.log('farm', `寻宝阁巡检失败：${error}`);
            }
            return undefined;
        }).finally(() => {
            if (this.magicTreasureRequest === task)
                this.magicTreasureRequest = undefined;
        });
        this.magicTreasureRequest = task;
        return task;
    }
    /** 0x72b286 wakes the magic homepage only once the cached planting time has passed. */
    async checkMagicPoolLandClock(freshHome) {
        if (this.magicPoolHarvestRequest)
            return true;
        const options = this.farm;
        if (!options.autoMagicPool || this.guardOperation || this.magicPoolPlantRequest || !this.magicPoolFields.length)
            return false;
        const currentHome = freshHome ?? this.magicPoolHome;
        if (currentHome && this.magicPoolHomeOffersRefineFruit(currentHome))
            return false;
        const revision = this.ranchAuthRevision;
        const allowed = this.workGate();
        const sameSession = () => revision === this.ranchAuthRevision && this.session.loggedIn;
        const active = () => sameSession() && this.farm === options && allowed('farm');
        if (!active() || this.farmNowSec() < this.magicPoolHarvestRetryAt || !this.dueMagicPoolFields().length)
            return false;
        const readHome = async () => {
            const read = await this.readMagicPoolHome(active);
            if (!read || !sameSession())
                return;
            const { readId, reply } = read;
            if (reply.authExpired)
                this.handleAuthExpired(reply.message);
            if (!sameSession())
                return;
            const home = experienceReply(reply);
            if (home && this.hydrateMagicPoolHome(home, readId, undefined, true))
                return home;
            this.magicPoolHarvestRetryAt = this.farmNowSec() + 5;
            return undefined;
        };
        const task = withAutomaticWork((domain) => domain === 'farm' && active(), async () => {
            const home = freshHome ?? await readHome();
            if (!home || !active() || !this.canProcessMagicPoolLandHome(home))
                return;
            const ready = this.dueMagicPoolFields();
            if (!ready.length)
                return home;
            const reply = await this.cgi.callNCOnce('NCMPHarvest', {});
            if (!sameSession())
                return;
            if (reply.authExpired) {
                this.handleAuthExpired(reply.message);
                return;
            }
            if (reply.banUntil || reply.freqCooldownUntil)
                return;
            const code = desktopEcode(reply);
            if (code === undefined || code === '0' || isRetryableError(reply.data)) {
                // A write with an unconfirmed outcome waits for the planting to change before re-dispatching.
                for (const field of ready)
                    this.magicPoolHarvestAttempts.set(field.landId, field);
            }
            else {
                this.magicPoolHarvestRetryAt = this.farmNowSec() + 5;
            }
            const result = experienceReply(reply);
            if (result && code === '0' && !isRetryableError(reply.data)) {
                const harvest = Array.isArray(result.harvest) ? result.harvest.map((row) => {
                    const id = experienceInteger(row?.crop_id);
                    const name = id !== undefined && String(id) === String(row?.crop_id) ? this.gamedata.magicCrop(id)?.name ?? '' : '';
                    return `${name.replaceAll('种子', '果实')}×${experienceInteger(row?.add) ?? 0} `;
                }) : [];
                this.noteAction('魔法池收获');
                this.log('farm', `魔法池收获 ${harvest.join('')}`);
            }
            if (active())
                return readHome();
        }).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended) && sameSession()) {
                this.magicPoolHarvestRetryAt = this.farmNowSec() + 5;
                this.log('farm', `魔法池到期收获失败：${error}`);
            }
            return undefined;
        });
        this.magicPoolHarvestRequest = task;
        let home;
        try {
            home = await task;
        }
        finally {
            if (this.magicPoolHarvestRequest === task)
                this.magicPoolHarvestRequest = undefined;
        }
        if (home && active() && this.canProcessMagicPoolLandHome(home) && (options.mpAddFood || options.mpUseTool)) {
            const stopped = await withAutomaticWork((domain) => domain === 'farm' && active(), () => this.feedMagicGuardsFromHome(home, active)).catch((error) => {
                if (!(error instanceof AutomaticWorkSuspended) && sameSession())
                    this.log('farm', `魔法池收获后喂养失败：${error}`);
            });
            if (stopped?.authExpired && sameSession())
                this.handleAuthExpired(stopped.message);
        }
        if (home && active())
            await this.checkMagicPoolPlantClock(true);
        return true;
    }
    /** 0x72b29d wakes an empty magic plot when ordinary purchasing is enabled and the farm can work. */
    async checkMagicPoolPlantClock(fromHome = false) {
        const options = this.farm;
        const home = this.magicPoolHome;
        if (!home || !options.autoMagicPool || this.magicPoolHarvestRequest || this.magicPoolPlantRequest
            || this.magicPoolOpeningLands || this.guardOperation)
            return;
        if (this.magicPoolHomeOffersRefineFruit(home) || (fromHome && !this.canProcessMagicPoolLandHome(home)))
            return;
        if (!fromHome && (!options.mpAutoPlant || options.mpOnlyBag))
            return;
        const wantsSeeds = options.mpAutoPlant || options.mpOnlyBag || options.mpDestinyFirst || options.mpSpeedFirst || options.mpXuanYuanFirstCount > 0;
        const canSow = (data) => wantsSeeds && magicPoolEmptyLands(data).some((id) => !this.magicPoolPendingPlants.has(id));
        const greenTargets = (data) => {
            if ((experienceInteger(data.vt2537) ?? 0) <= 0)
                return [];
            return magicPoolGreenTargets(this.magicPoolFields, options, this.farmNowSec()).filter((field) => {
                const last = this.magicPoolGreenAttempts.get(field.landId);
                return last?.cropId !== field.cropId || last.plantTime !== field.plantTime;
            });
        };
        if ((!canSow(home) && (!fromHome || !greenTargets(home).length)) || this.dueMagicPoolFields().length)
            return;
        const revision = this.ranchAuthRevision;
        const allowed = this.workGate();
        const sameSession = () => revision === this.ranchAuthRevision && this.session.loggedIn;
        const active = () => sameSession() && allowed('farm') && this.farm === options;
        if (!active() || this.farmNowSec() < this.magicPoolPlantRetryAt)
            return;
        const farmHome = this.lastRawFarm;
        const coupon = this.magicPoolCoupon(farmHome);
        if (!fromHome && this.magicPoolPlantRequiredCoupon !== undefined && (coupon ?? -1) < this.magicPoolPlantRequiredCoupon)
            return;
        const readHome = async () => {
            const read = await this.readMagicPoolHome(active);
            if (!read || !sameSession())
                return;
            const { readId, reply } = read;
            if (reply.authExpired) {
                this.handleAuthExpired(reply.message);
                return;
            }
            const data = experienceReply(reply);
            if (data && this.hydrateMagicPoolHome(data, readId, undefined, true))
                return data;
        };
        const task = withAutomaticWork((domain) => domain === 'farm' && active(), async () => {
            let current = fromHome ? home : await readHome();
            if (!current || !active() || !this.canProcessMagicPoolLandHome(current) || this.dueMagicPoolFields().length)
                return;
            if (canSow(current)) {
                const outcome = await plantDesktopMagicPool({
                    cgi: this.cgi, catalog: this.gamedata, home: current, options, coupon, active,
                    xuanyuanDaycount: this.magicPoolXuanyuanDaycount,
                    pendingLands: this.magicPoolPendingPlants, pendingPurchases: this.magicPoolPendingPurchases,
                    onPurchase: (crop, price, balance) => {
                        if (!sameSession())
                            return;
                        this.magicPoolPlantBalance = { farmHome, coupon: balance };
                        this.log('farm', `魔法池购买${this.gamedata.magicCrop(crop)?.name ?? ''}×1 点券-${price}`);
                    },
                    onPlant: (id, crop) => {
                        if (!sameSession())
                            return;
                        this.noteAction('魔法池播种');
                        this.log('farm', `在魔法池[${id}]号地播种${this.gamedata.magicCrop(crop)?.name ?? ''}`);
                    },
                });
                if (!sameSession())
                    return;
                if (outcome.stopped?.authExpired) {
                    this.handleAuthExpired(outcome.stopped.message);
                    return;
                }
                this.magicPoolPlantRequiredCoupon = outcome.requiredCoupon;
                if (outcome.stockBlockReason && active()) {
                    this.handleFarmFundsShortage(outcome.stockBlockReason);
                    return;
                }
                if (outcome.needsHome && active())
                    current = await readHome();
                if (!current || outcome.stopped || outcome.requiredCoupon !== undefined || !active()
                    || !this.canProcessMagicPoolLandHome(current) || this.dueMagicPoolFields().length)
                    return;
            }
            const targets = greenTargets(current);
            if (!targets.length)
                return;
            const result = await applyDesktopMagicGreen({
                cgi: this.cgi, targets, stock: experienceInteger(current.vt2537) ?? 0,
                active, attempts: this.magicPoolGreenAttempts,
                onUse: (_field, _remaining, message) => {
                    if (!sameSession())
                        return;
                    this.noteAction('魔法池使用神奇绿液');
                    this.log('farm', message);
                },
            });
            if (!sameSession())
                return;
            if (result.stopped?.authExpired) {
                this.handleAuthExpired(result.stopped.message);
                return;
            }
            if (result.needsHome && active())
                await readHome();
        }).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended) && sameSession())
                this.log('farm', `魔法池播种失败：${error}`);
        });
        this.magicPoolPlantRequest = task;
        try {
            await task;
        }
        finally {
            if (this.magicPoolPlantRequest === task) {
                this.magicPoolPlantRequest = undefined;
                this.magicPoolPlantRetryAt = this.farmNowSec() + 5;
            }
        }
    }
    /** 0x72670e and 0x72679c process the guard roster again after a confirmed pool update. */
    async feedMagicGuardsFromHome(home, active, tower = false) {
        if (this.guardOperation || !active()
            || (!tower && (this.magicTowerRoundRunning || this.magicPoolHarvestRequest || this.magicPoolPlantRequest)))
            return;
        this.guardOperation = 'feeding';
        const { mpAddFood, mpUseTool, mpToolTarget } = this.farm;
        const options = { mpAddFood: tower || mpAddFood, mpUseTool: !tower && mpUseTool, mpToolTarget };
        const catalog = this.gamedata.magicGuardFruitCatalog();
        const seen = tower ? undefined : new Set();
        const onRead = (heroes) => {
            if (!tower)
                this.status.farm.magicPool.heroes = heroes;
        };
        try {
            while (active()) {
                let fed = false;
                const stopped = await feedDesktopMagicGuards({
                    cgi: this.cgi, home, catalog, options, active, seen, onRead, heroName: id => this.gamedata.magicHeroName?.(id) ?? '',
                    onHeroes: (heroes) => { fed = true; onRead(heroes); },
                    log: (message) => this.log('farm', message),
                });
                if (stopped || tower || !fed || !active())
                    return stopped;
                const read = await this.readMagicPoolHome(active);
                if (!read || !active())
                    return;
                const data = experienceReply(read.reply);
                if (!data)
                    return read.reply;
                if (!this.hydrateMagicPoolHome(data, read.readId, undefined, true))
                    return;
                if (!this.canProcessMagicPoolLandHome(data))
                    return;
                home = data;
            }
        }
        finally {
            this.guardOperation = undefined;
        }
    }
    /** 0x7266cf queues the tower after a working magic-pool homepage has been applied. */
    queueMagicTowerRound() {
        const options = this.farm;
        if (!options?.autoMagicPool || !options.autoMpTower || this.magicTowerRequest)
            return;
        const revision = this.ranchAuthRevision;
        const allowed = this.workGate();
        const active = () => revision === this.ranchAuthRevision && allowed('farm') && this.farm === options && options.autoMagicPool;
        if (!active())
            return;
        if (this.magicTowerReturnTimer)
            clearTimeout(this.magicTowerReturnTimer);
        this.magicTowerReturnTimer = undefined;
        const check = (reply) => {
            if (reply.authExpired && revision === this.ranchAuthRevision)
                this.handleAuthExpired(reply.message);
            return !reply.authExpired;
        };
        let returnToPool;
        const task = new Promise((resolve) => setImmediate(resolve)).then(async () => {
            // An in-flight wash or normal feeding can finish before ownership of the roster changes.
            while (this.guardOperation && active())
                await new Promise((resolve) => setTimeout(resolve, 50));
            if (!active() || !options.autoMpTower)
                return;
            this.magicTowerRoundRunning = true;
            await withAutomaticWork((domain) => domain === 'farm' && active(), () => this.farmEngine.runMagicTower({
                cgi: this.cgi,
                farm: options,
                magicPoolHome: this.magicPoolHome,
                canRunMagicTower: active,
                readMagicTowerHome: () => this.readMagicTowerHome(),
                onMagicTowerOptions: (patch) => {
                    if (!active() || !getAccountById(this.accountId))
                        return;
                    const saved = loadOptions(this.accountId, 'farm', FARM_DEFAULTS);
                    saveOptions(this.accountId, 'farm', { ...saved, ...patch });
                    Object.assign(options, patch);
                },
                feedMagicTowerGuards: (home) => this.feedMagicGuardsFromHome(home, active, true),
                onReturnToMagicPool: (progressed) => { returnToPool = progressed; },
                nowSec: () => this.farmNowSec(),
                log: (channel, message) => this.log(channel, message),
                noteAction: (label) => this.noteAction(label),
            }, check));
        }).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended) && active())
                this.log('farm', `通天塔独立轮次失败：${error}`);
        }).finally(() => {
            if (this.magicTowerRequest !== task)
                return;
            this.magicTowerRequest = undefined;
            this.magicTowerRoundRunning = false;
            if (returnToPool !== undefined && active()) {
                const wakeTower = returnToPool;
                this.magicTowerReturnTimer = setTimeout(() => {
                    this.magicTowerReturnTimer = undefined;
                    if (!active() || this.magicTowerRequest)
                        return;
                    void this.refreshWorkingMagicPool(active, wakeTower).catch((error) => {
                        if (!(error instanceof AutomaticWorkSuspended) && active())
                            this.log('farm', `通天塔结束后读取魔法池失败：${error}`);
                    });
                }, 1000).unref();
            }
        });
        this.magicTowerRequest = task;
    }
    async refreshWorkingMagicPool(active, wakeTower) {
        const read = await this.readMagicPoolHome(active);
        if (!read || !active())
            return;
        if (read.reply.authExpired) {
            this.handleAuthExpired(read.reply.message);
            return;
        }
        const home = experienceReply(read.reply);
        if (home && this.hydrateMagicPoolHome(home, read.readId)) {
            const keep = await this.runMagicPoolHomeWork(home, this.farm, active);
            if (keep && wakeTower && active() && !this.magicPoolHomeOffersRefineFruit(home))
                this.queueMagicTowerRound();
        }
    }
    async runMagicPoolHomeWork(home, options, active) {
        if (!active() || !this.canProcessMagicPoolLandHome(home) || await this.checkMagicPoolLandClock(home))
            return true;
        if (options.mpAddFood || options.mpUseTool) {
            const stopped = await withAutomaticWork((domain) => domain === 'farm' && active(), () => this.feedMagicGuardsFromHome(home, active));
            if (stopped?.authExpired && active()) {
                this.handleAuthExpired(stopped.message);
                return false;
            }
        }
        if (active())
            await this.checkMagicPoolPlantClock(true);
        return true;
    }
    domainCycleContext() {
        const readLists = () => this.friendListsProvider?.();
        return {
            uId: this.session.uId || String(this.lastRawFarm?.user?.uId ?? ''),
            qq: this.session.qq,
            cgi: this.cgi,
            gamedata: this.gamedata,
            global: this.global,
            get whiteList() {
                const white = readLists()?.white;
                return new Set(Array.isArray(white) ? white : []);
            },
            nowSec: () => Math.floor(this.session.now() / 1000),
            log: (channel, message) => this.log(channel, message),
            noteAction: (label) => this.noteAction(label),
            onAuthExpired: (reason) => this.handleAuthExpired(reason),
            onStrike: (reason) => this.strike(reason),
        };
    }
    farmFriendContext(isCurrentFarmSession) {
        return Object.assign(this.domainCycleContext(), {
            farm: this.farm, isCurrentFarmSession, farmNowSec: () => this.farmNowSec(),
            loadTributeCount: () => {
                const saved = loadOptions(this.accountId, 'friendTribute', EMPTY_FRIEND_TRIBUTE_COUNT);
                if (!saved.uid || saved.count !== 0)
                    return saved;
                // loadOptions matches the stored field type against its default.
                const exact = loadOptions(this.accountId, 'friendTribute', { count: '' }).count;
                return exact ? { ...saved, count: exact } : saved;
            },
            saveTributeCount: (state) => {
                if (getAccountById(this.accountId))
                    saveOptions(this.accountId, 'friendTribute', state);
            },
        });
    }
    async runDomainCycle(domain, ranchOwnClock = false) {
        if (domain === 'farm') {
            const revision = this.ranchAuthRevision;
            const workAllowed = this.workGate();
            const cleanupSetting = this.farm.autoDelFriendsActive;
            const timeYardRule = this.configuredSharkTimeRule();
            const rawFarmIndex = this.lastRawFarm;
            const timeLandMenuVersion = this.timeLandMenuVersion;
            const vipWriteRevision = this.farmHelperVipWriteRevision;
            const farmOptions = this.farm;
            const experienceResetRevision = this.farmExperienceResetRevision;
            const helperExpMode = this.configuredFarmHelperExpMode();
            const canReadLandSnapshot = () => revision === this.ranchAuthRevision && workAllowed('farm')
                && !this.farmTrainingRequest && this.ordinaryLandMenuRevision !== revision && this.lastRawFarm === rawFarmIndex;
            const canGrowTimeLands = () => revision === this.ranchAuthRevision && this.farm === farmOptions && workAllowed('farm')
                && !this.timeLandMenuRequest && timeLandMenuVersion === this.timeLandMenuVersion;
            const keep = await this.farmEngine.runCycle({
                ...this.farmFriendContext(() => revision === this.ranchAuthRevision && this.session.loggedIn),
                farm: farmOptions, rawFarmIndex, rawTimeLands: this.lastRawTimeLands,
                hasLimitedTimeCrop: id => this.farmFrequency.hasLimitedTimeCrop(id),
                canWorkFriends: () => this.farm === farmOptions && workAllowed('farm') && !this.global.safeMode,
                seedLocked: this.isDesktopSeedLocked,
                farmLevel: this.status.farm.level,
                pluginOwnsOrdinaryLands: () => Boolean(this.configuredLandPlantRule() || this.configuredHelperRule()?.farm_enable),
                canManageOwnLands: () => this.farm === farmOptions && canReadLandSnapshot(),
                refreshWorkshopWallet: check => this.readOwnFarmHome(check),
                canManageVipLands: () => revision === this.ranchAuthRevision && workAllowed('farm')
                    && this.vipLandMenuRevision !== revision && this.lastRawFarm === rawFarmIndex
                    && this.farmHelperVipWriteRevision === vipWriteRevision && !this.configuredFarmHelperVipRule(),
                onTrainingPlotReady: (plot) => revision === this.ranchAuthRevision && workAllowed('farm') && this.queueFarmTraining(plot),
                farmHelperExperience: helperExpMode ? {
                    mode: helperExpMode,
                    queue: (place, restore) => revision === this.ranchAuthRevision && workAllowed('farm')
                        && Boolean(this.queueFarmHelperExperience(helperExpMode, false, place, restore && (async (home) => this.farm === farmOptions && restore(home)))),
                } : undefined,
                onFarmAtlasReady: () => this.refreshFarmBookSeries((domain) => revision === this.ranchAuthRevision && workAllowed(domain), true),
                onPlantingStop: (reason, home = rawFarmIndex) => {
                    if (revision !== this.ranchAuthRevision || !workAllowed('farm') || this.farm !== farmOptions || this.lastRawFarm !== home)
                        return false;
                    this.handleFarmFundsShortage(reason);
                    if (this.farmResourceBlock)
                        this.status.farm.plantingStopReason = reason;
                    return workAllowed('farm');
                },
                timeFarmAvailable: this.timeFarmAvailable, rawTimeTasks: this.lastRawTimeTasks, rawTimeMoney: this.lastRawTimeMoney,
                timeYardVisitors: timeYardRule ? sharkTimeYardVisitors(timeYardRule, this.farm) : undefined,
                rawTimeHome: this.lastRawTimeHome,
                readTimeLandState: async () => {
                    if (this.timeLandNeedsRefresh)
                        await this.refreshTimeLandHome(revision);
                    const ready = revision === this.ranchAuthRevision && !this.timeLandNeedsRefresh;
                    return {
                        timeFarmAvailable: ready && this.timeFarmAvailable,
                        rawTimeLands: ready ? this.lastRawTimeLands : [], rawTimeHome: ready ? this.lastRawTimeHome : undefined,
                        rawTimeMoney: ready ? this.lastRawTimeMoney : undefined, rawTimeTasks: ready ? this.lastRawTimeTasks : undefined,
                    };
                },
                canGrowTimeLands,
                canRunTimeQuiz: () => revision === this.ranchAuthRevision && workAllowed('farm') && this.farm.timeAutoAnswerNpc,
                onTimePlantingShortage: (reason) => {
                    if (!canGrowTimeLands())
                        return;
                    this.handleFarmFundsShortage(reason);
                    if (this.farmResourceBlock)
                        this.status.farm.plantingStopReason = reason;
                },
                canTrainTimeLand: () => experienceResetRevision === this.farmExperienceResetRevision,
                onTimeFarmHome: (data) => {
                    if (revision === this.ranchAuthRevision)
                        this.hydrateTimeFarmHome(data, this.farmNowSec());
                },
                canCleanFriends: () => revision === this.ranchAuthRevision && workAllowed('farm') && !this.global.safeMode
                    && this.farm.autoDelFriendsActive === cleanupSetting,
                canAcceptFriends: () => revision === this.ranchAuthRevision && workAllowed('farm') && this.farm.autoAcceptFriends,
                friends: this.cachedFriends,
                rawFishList: this.lastRawFish, fishPoolLevel: this.status.farm.fish.level,
                currentFishHome: () => revision === this.ranchAuthRevision ? this.lastFishHome : undefined,
                currentFishBag: () => revision === this.ranchAuthRevision ? this.fishFeeding.currentBag : undefined,
                fishPoolNeedsOpen: this.status.farm.fish.opened === false || this.status.farm.fish.registered === false,
                onFishHome: (data) => this.hydrateFishPoolData(data),
                onFishStockBlocked: (reason, retry) => {
                    if (revision !== this.ranchAuthRevision || !workAllowed('farm') || this.farm !== farmOptions)
                        return;
                    const workRevision = this.workPhase.farm?.revision;
                    this.handleFarmFundsShortage(reason);
                    if (!retry)
                        return;
                    if (workAllowed('farm'))
                        return retry();
                    if (workRevision !== undefined)
                        return this.retryPausedFarmFish(revision, workRevision, retry);
                },
                onMusselHome: (data) => { if (revision === this.ranchAuthRevision)
                    this.hydrateMusselData(data); },
                fishFoodName: (id) => this.fishFeeding.foodName(id),
                onFishLevel: (level) => {
                    if (revision !== this.ranchAuthRevision)
                        return;
                    this.status.farm.fish.level = level;
                    if (this.lastFishHome)
                        this.lastFishHome = { ...this.lastFishHome, lv: level };
                },
                onFishPearl: (balance) => {
                    if (revision === this.ranchAuthRevision && this.lastFishHome) {
                        this.lastFishHome = { ...this.lastFishHome, pearl: balance };
                    }
                },
                onMusselFoodPurchaseFailed: () => this.refreshMusselBalanceAfterPurchaseFailure(revision, () => workAllowed('farm')),
                rawEssence: this.lastRawEssence,
                workshopAutoSale: this.workshopAutoSale(),
                workshopAccess: this.status.farm.work,
                onTransportOrders: (data, stock) => {
                    if (revision === this.ranchAuthRevision)
                        this.hydrateTransportOrders(data, { ...this.transportOrderStock, ...stock });
                },
                onEssenceHome: (data) => this.hydrateEssenceData(data),
                onEssenceHistory: (history) => this.rememberEssenceHistory(history),
            }, { includeFriendScan: false });
            if (keep && this.canWork(domain))
                this.log(domain, `小循环完成（菜地 ${this.status.farm.lands.length} 块 · 时光 ${this.status.farm.timeLands.length} 块）`);
        }
        else {
            const context = this.domainCycleContext();
            const ranchAuthRevision = this.ranchAuthRevision;
            const ranchAllowed = this.workGate();
            const ranchOptions = this.ranch;
            const ranchFriends = this.cachedFriends;
            const trainingState = () => ranchAuthRevision === this.ranchAuthRevision && ranchAllowed('ranch') ? this.trainingStockState() : undefined;
            const active = () => ranchAuthRevision === this.ranchAuthRevision && ranchAllowed('ranch') && this.ranch === ranchOptions
                && this.cachedFriends === ranchFriends;
            if (!ranchOwnClock && !await this.runCurrentRanchBirdTree())
                return;
            if (this.ranchAnimalMenuRevision === ranchAuthRevision || this.ranchTrainingRunning)
                return;
            const keep = await this.withRanchAnimals(async () => {
                if (ranchAuthRevision !== this.ranchAuthRevision || this.ranchAnimalMenuRevision === ranchAuthRevision || this.ranchTrainingRunning) {
                    return false;
                }
                if (ranchOwnClock) {
                    if (!active())
                        return false;
                    const home = this.lastRawEnter;
                    const canResult = home && ranchOptions.useTool ? await this.ranchCanClock.inspect(home, this.gamedata, this.cgi, context.uId, () => this.ranchNowMs() / 1000, () => active() && this.lastRawEnter === home && this.ranch.useTool, reply => this.checkRanchSpriteReply(ranchAuthRevision, reply), message => this.log('ranch', message)) : 'idle';
                    if (!active() || canResult === 'stop' || (canResult !== 'refresh' && !this.ranchOwnClockDue()))
                        return false;
                    if (!await this.refreshRanchData(true) || !active())
                        return false;
                }
                return this.ranchEngine.runCycle({
                    ...context, ...this.ranchHelpContext(context.uId), friends: ranchFriends, ranch: ranchOptions, rawEnter: this.lastRawEnter,
                    purchaseCoins: () => this.currentRanchPurchaseCoins(),
                    purchaseYellow: () => this.ranchYellowDiamond,
                    currentLevel: () => this.currentRanchLevel(this.lastRawEnter),
                    animalsOnSale: () => this.ranchAtlas.catalogRates,
                    active,
                    onStrike: (reason) => {
                        if (ranchAuthRevision === this.ranchAuthRevision && ranchAllowed('ranch'))
                            this.handleRanchFundsShortage(reason);
                    },
                    friendCache: this.ranchFriendCache(context.uId),
                    rawHighAnimals: this.ranchHighReadConfirmed ? this.lastRawHighAnimals : null, rawSpriteGarden: this.lastRawSpriteGarden,
                    ranchHighVipLimits: this.ranchHighVipLimits(),
                    refreshOwnRanchHigh: () => this.refreshRanchHighHall(),
                    currentOwnRanchHigh: () => active() ? this.lastRawHighAnimals : null,
                    withHighHallWork: (run) => this.withHighHallWork(ranchAuthRevision, () => ranchAllowed('ranch') && ranchAuthRevision === this.ranchAuthRevision && this.ranch === ranchOptions, run),
                    rawSpriteStock: this.lastRawSpriteStock,
                    refreshRanchAtlas: () => this.checkRanchAtlas(true),
                    ranchResearchHasThreeStars: (animal) => this.ranchAtlas.hasThreeStars(animal),
                    researchPaused: () => Boolean(this.ranchResourceBlock),
                    withResearchWork: run => this.withRanchResourceRound(ranchAuthRevision, active, () => run(() => {
                        if (active())
                            this.pauseRanchResource('科研金币不足');
                    })),
                    ranchAtlasProgress: (animal) => this.ranchAtlas.bookProgress(animal),
                    ranchAtlasSeriesDeficit: (id) => this.ranchAtlas.seriesDeficit(id),
                    cubLocked: this.isCubLocked,
                    onProductSaleLocked: (id) => this.removeLockedRanchProductFromSale(id, ranchAuthRevision),
                    onOwnGrassTotal: (pasture, total) => {
                        if (active() && pasture === this.lastRawEnter)
                            this.status.ranch.grass = total;
                    },
                    trainingStockState: trainingState,
                    onTrainingStockReady: (prepared) => {
                        if (trainingState() === 'available')
                            this.armRanchTrainingStock(prepared);
                    },
                    refreshSpriteGarden: () => this.refreshRanchSpriteGarden(true),
                    refreshOwnPastureAfterHarvest: async () => {
                        await new Promise((resolve) => setTimeout(resolve, 1000));
                        if (!active())
                            return null;
                        return await this.refreshRanchData(true) && active() ? this.lastRawEnter : null;
                    },
                }, { ownOnly: ranchOwnClock, includeFriendScan: false });
            });
            if (!ranchOwnClock && keep && this.canWork(domain) && await this.checkRanchGoldBook() && this.canWork(domain)) {
                this.log(domain, `小循环完成（动物 ${this.status.ranch.animals.length} 只 · 好友 ${this.status.ranch.friends.length} 人）`);
            }
        }
    }
    reportJieqiSteal(result, active) {
        if (result.stopped?.authExpired)
            this.handleAuthExpired(result.stopped.message);
        else if (active())
            this.log('farm', `[节气偷种] ${result.summary}`);
    }
    async checkDesktopJieqiOrders() {
        const allowed = this.workGate();
        const home = this.desktopJieqiHome;
        if (!home || this.desktopJieqiRefresh || !allowed('farm') || !this.farmEngine.jieqiOrders.due(this.farmNowSec()))
            return;
        try {
            const result = await withAutomaticWork(allowed, () => this.nativeCtx().runJieqiOrders(false, home));
            if (result.stopped?.authExpired)
                this.handleAuthExpired(result.stopped.message);
        }
        catch (error) {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `节气订单到期检查失败：${error}`);
        }
    }
    async checkSharkGems() {
        if (this.gemRoundBusy || !this.canWork('farm') || Date.now() < nextGemRoundAt(this.cgi))
            return;
        const saved = this.sharkConfigProvider?.()?.[gemPlugin.id];
        if (!saved?.enabled)
            return;
        const revision = this.gemRuleRevision;
        const accountRevision = this.ranchAuthRevision;
        this.gemRoundBusy = true;
        try {
            const result = await this.runShark(gemPlugin.id, saved.rule);
            if (revision === this.gemRuleRevision && accountRevision === this.ranchAuthRevision)
                this.onSharkRunResult?.(gemPlugin.id, result);
        }
        catch (error) {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', '宝石轮询失败：' + String(error));
        }
        finally {
            this.gemRoundBusy = false;
        }
    }
    async checkSharkSubmarine() {
        const pid = submarinePlugin.id;
        if (this.submarineBusy || !this.canWork('farm') || Date.now() < (this.sharkRestartAt.get(pid) ?? 0))
            return;
        const saved = this.sharkConfigProvider?.()?.[pid];
        if (!saved?.enabled || !isSharkSubmarineEnabled(saved.rule?.mainSwitch)) {
            this.sharkRestartAt.set(pid, Infinity); // Saving the plugin settings clears this deadline.
            return;
        }
        this.submarineBusy = true;
        const revision = this.submarineRevision;
        try {
            const result = await this.runShark(pid, saved.rule);
            if (revision !== this.submarineRevision)
                return;
            if (result.nextWakeAt)
                this.sharkRestartAt.set(pid, result.nextWakeAt);
            this.onSharkRunResult?.(pid, result);
        }
        catch (error) {
            if (error instanceof AutomaticWorkSuspended || revision !== this.submarineRevision)
                return;
            this.sharkRestartAt.set(pid, Date.now() + 30000);
            this.log('farm', `潜艇插件异常，30 秒后重试：${error}`);
        }
        finally {
            this.submarineBusy = false;
        }
    }
    resetLingbaoHost() {
        this.lingbaoHost = undefined;
        this.lingbaoRuleEpoch++;
        this.lingbaoPanelLocked = false;
        this.lingbaoRevision++;
        this.lingbaoReadRevision = undefined;
        this.sharkRestartAt.delete(sharkLingbaoPlugin.id);
    }
    async checkSharkLingbao() {
        const pid = sharkLingbaoPlugin.id;
        if (this.lingbaoRoundBusy || !this.canWork('farm'))
            return;
        const now = Date.now();
        const load = !this.lingbaoHost || now >= this.lingbaoHost.restartAt;
        if (load && this.lingbaoInFlight > 0)
            return;
        if (!load && now < (this.sharkRestartAt.get(pid) ?? 0))
            return;
        const saved = this.sharkConfigProvider?.()?.[pid];
        if (!saved?.enabled)
            return;
        if (load) {
            this.resetLingbaoHost();
            // plugin.jsc initializes panelNeedRefresh to false before the first round.
            this.lingbaoReadRevision = this.lingbaoRevision;
            this.lingbaoHost = {
                restartAt: sharkHostRestartAt(this.session.qq || this.session.uId, sharkLingbaoPlugin.dir, 'random', now),
                rule: structuredClone(saved.rule),
            };
        }
        const epoch = this.lingbaoRuleEpoch;
        try {
            const result = await this.runShark(pid, this.lingbaoHost.rule);
            if (epoch !== this.lingbaoRuleEpoch)
                return;
            if (result.nextWakeAt)
                this.sharkRestartAt.set(pid, result.nextWakeAt);
            this.onSharkRunResult?.(pid, result);
        }
        catch (error) {
            if (error instanceof AutomaticWorkSuspended || epoch !== this.lingbaoRuleEpoch)
                return;
            this.sharkRestartAt.set(pid, Date.now() + 15 * 60_000);
            this.log('farm', `灵宝插件异常，15 分钟后重试：${error}`);
        }
    }
    async withDreamArena(manual, run) {
        const instance = this.dreamArena;
        if (instance.retiring)
            throw Error('竞技场宿主正在重载');
        instance.pending++;
        try {
            return await run(instance.plugin, {
                qq: this.session.qq, uid: this.session.uId || this.session.qq, now: () => this.farmNowSec(),
                active: () => this.dreamArena === instance && this.session.loggedIn && (manual || this.canWork('farm')),
                acceptingRequests: () => !instance.retiring,
                request: (path, params) => this.cgi.callShark('nc', path, params),
                expired: reason => this.handleAuthExpired(reason), log: s => this.log('farm', '[梦幻竞技场] ' + s),
            });
        }
        finally {
            instance.pending--;
        }
    }
    async dreamArenaPanel(action, input) {
        if (!this.session.loggedIn)
            throw Error('账号未登录');
        const saved = this.sharkConfigProvider?.()[sharkArenaPlugin.id];
        return this.withDreamArena(true, (plugin, host) => plugin.panel(host, resolveStoredSharkRule(sharkArenaPlugin, saved), action, input));
    }
    async checkDreamArena() {
        if (!this.canWork('farm'))
            return;
        try {
            const now = Date.now();
            const instance = this.dreamArena;
            const reload = instance.retiring || (instance.restartAt !== 0 && now >= instance.restartAt);
            if (reload || this.arenaConfig === undefined) {
                this.arenaConfig = this.sharkConfigProvider?.()[sharkArenaPlugin.id] ?? null;
            }
            if (reload || (!instance.restartAt && this.arenaConfig?.enabled)) {
                instance.retiring = true;
                if (instance.pending)
                    return;
                const plugin = instance.plugin.reloaded(this.farmNowSec(), this.arenaConfig?.rule ?? {});
                this.dreamArena = arenaInstance(plugin);
                if (this.arenaConfig?.enabled) {
                    this.dreamArena.restartAt = sharkHostRestartAt(this.session.qq || this.session.uId, sharkArenaPlugin.dir, 'newday', now);
                }
            }
            if (!this.arenaConfig?.enabled)
                return;
            const current = this.dreamArena;
            const res = await this.runShark(sharkArenaPlugin.id, this.arenaConfig.rule);
            if (this.dreamArena === current && res.ran)
                this.onSharkRunResult?.(res.pluginId, res);
        }
        catch (err) {
            if (!(err instanceof AutomaticWorkSuspended))
                this.log('farm', String(err));
        }
    }
    getPastureRunner() {
        const cacheKey = 'sharkPastureCache:' + (this.session.uId || this.session.qq);
        return this.pastureRunner ??= createPasture({
            readCache: () => loadOptions(this.accountId, cacheKey, { entries: [] }).entries,
            writeCache: (entries) => saveOptions(this.accountId, cacheKey, { entries }),
            uid: this.session.uId || this.session.qq, uin: this.session.qq, timestamp: () => this.ranchNowSec(),
            readPlayerVersion: () => this.session.farmClientVersion,
            log: (text) => this.log('ranch', text),
            call: (channel, path, params) => this.cgi.callShark(channel, path, params),
        });
    }
    async runPasture(rule, manual, action = '', payload = {}) {
        const revision = this.pastureRevision;
        const allowed = this.workGate();
        const active = () => this.session.loggedIn && this.pastureRevision === revision && (manual || allowed('ranch'));
        const result = await withAutomaticWork(domain => active() && (manual || allowed(domain)), () => this.getPastureRunner()(rule, active, action, payload, manual, (reason) => this.handleAuthExpired(reason)));
        if (action !== 'runPastureModule' && result.authExpired && revision === this.pastureRevision)
            this.handleAuthExpired(result.summary);
        return result;
    }
    async pasturePanel(action, payload) {
        const state = this.sharkConfigProvider?.()?.[pasturePlugin.id];
        if (!this.session.loggedIn || !state?.enabled)
            return { ok: false, summary: '请登录并启用牧场插件' };
        return this.runPasture(resolveStoredSharkRule(pasturePlugin, state), true, action, payload);
    }
    ranchFamilyData() {
        return structuredClone({
            tools: this.gamedata.familyToolNames,
            animals: Object.fromEntries(this.gamedata.animals.map(a => [a.id, a.name])),
            activities: this.gamedata.familyActivities ?? null,
            ...this.gamedata.familyWindows,
        });
    }
    async checkRanchFamily() {
        const id = familyMissionPlugin.id;
        if (!this.canWork('ranch') || this.ranchFamilySchedule.running)
            return;
        const now = Date.now();
        if (this.ranchFamilyHost && now < this.ranchFamilyHost.restartAt && now < (this.sharkRestartAt.get(id) ?? 0))
            return;
        const saved = this.sharkConfigProvider?.()?.[id];
        if (!saved?.enabled)
            return;
        const epoch = this.ranchFamilyRevision;
        try {
            const result = await this.runShark(id, resolveStoredSharkRule(familyMissionPlugin, saved));
            if (epoch === this.ranchFamilyRevision && result.ran !== false)
                this.onSharkRunResult?.(id, result);
        }
        catch (error) {
            if (epoch === this.ranchFamilyRevision)
                this.sharkRestartAt.set(id, Date.now() + 600_000);
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('ranch', String(error));
        }
    }
    async checkPasture() {
        if (!this.canWork('ranch'))
            return;
        try {
            if (Date.now() < (this.sharkRestartAt.get(pasturePlugin.id) ?? 0)) {
                this.pastureRunner?.prepare();
                return;
            }
            const state = this.sharkConfigProvider?.()?.[pasturePlugin.id];
            if (!state?.enabled)
                return;
            if (!this.getPastureRunner().prepare())
                return;
            const result = await this.runShark(pasturePlugin.id, resolveStoredSharkRule(pasturePlugin, state));
            if (result.ran)
                this.onSharkRunResult?.(pasturePlugin.id, result);
        }
        catch (error) {
            if (!(error instanceof AutomaticWorkSuspended)) {
                this.sharkRestartAt.set(pasturePlugin.id, Date.now() + 600_000);
                this.log('ranch', '牧场插件调度异常，600 秒后重试：' + String(error));
            }
        }
    }
    async checkSharkActivities() {
        if (!this.canWork('farm'))
            return;
        const stored = this.sharkConfigProvider?.();
        for (const plugin of sharkActivityPlugins) {
            const saved = stored?.[plugin.id];
            if (!saved?.enabled)
                continue;
            const wallMs = Date.now();
            if (plugin.dir.startsWith('农•活动')) {
                const current = this.activitySchedules.get(plugin.id);
                const schedule = (current ?? new SharkActivitySchedule('tomato', this.session.qq || this.session.uId))
                    .forAutomaticTomatoTick(wallMs);
                if (schedule !== current) {
                    this.activitySchedules.set(plugin.id, schedule);
                    if (current)
                        this.sharkRestartAt.delete(plugin.id);
                }
            }
            if (wallMs < (this.sharkRestartAt.get(plugin.id) ?? 0))
                continue;
            try {
                const result = await this.runShark(plugin.id, resolveStoredSharkRule(plugin, saved));
                if (result.ran)
                    this.onSharkRunResult?.(plugin.id, result);
                if (result.authExpired)
                    return;
            }
            catch (err) {
                if (!(err instanceof AutomaticWorkSuspended)) {
                    if (plugin.dir.startsWith('农•活动'))
                        this.sharkRestartAt.set(plugin.id, Date.now() + 600_000);
                    this.log('farm', `活动插件调度失败：${err}`);
                }
            }
        }
    }
    enabledLandPlantRule() {
        if (this.landPlantRule === undefined) {
            const saved = landPlantPlugin && this.sharkConfigProvider?.()?.[landPlantPlugin.id];
            this.landPlantRule = saved?.enabled ? { ...landPlantPlugin.defaultRule, ...saved.rule } : null;
        }
        return this.landPlantRule;
    }
    configuredLandPlantRule() {
        const rule = this.enabledLandPlantRule();
        return rule?.planting ? rule : null;
    }
    checkLandPlantHost(rule, now) {
        if (!landPlantPlugin)
            return true;
        const deadline = this.sharkRestartAt.get(landPlantPlugin.id);
        if (deadline !== undefined && now < deadline)
            return true;
        if (deadline !== undefined) {
            if (this.landPlantCallbackRunning)
                return false;
            this.invalidateLandPlantCallbacks();
            this.landPlant = this.loadLandPlantSession(this.session.qq + '/' + this.session.uId);
        }
        this.sharkRestartAt.set(landPlantPlugin.id, sharkHostRestartAt(this.session.qq || this.session.uId, landPlantPlugin.dir, 'newday', now));
        // main.jsc waits one second before entering logic.main when planting is enabled.
        if (rule.planting)
            this.landPlantDue = Math.max(this.landPlantDue, now + 1000);
        return true;
    }
    async checkLandPlant() {
        if (!landPlantPlugin || this.landPlantBusy || !this.canWork('farm'))
            return;
        const rule = this.enabledLandPlantRule();
        if (!rule)
            return;
        const now = Date.now();
        try {
            if (!this.checkLandPlantHost(rule, now) || !rule.planting || now < this.landPlantDue)
                return;
            const result = await this.runShark(landPlantPlugin.id, rule);
            this.onSharkRunResult?.(landPlantPlugin.id, result);
        }
        catch (error) {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', '土地种植调度失败：' + String(error));
        }
    }
    async checkSharkTimeFarm() {
        const allowed = this.workGate();
        const plugin = sharkTimeFarmPlugin;
        if (!allowed('farm'))
            return;
        const loaded = this.loadedSharkTimeRule();
        if (plugin && loaded) {
            const now = Date.now();
            const deadline = this.sharkRestartAt.get(plugin.id);
            if (deadline === undefined || now >= deadline) {
                if (deadline !== undefined) {
                    // Let admitted work reconcile writes before discarding its transient caches.
                    if (this.sharkTimeFarmWork || this.timePanelBusy || this.sharkJieqiSkills.busy || this.sharkJieqiSteal.busy)
                        return;
                    this.sharkTimeFarmRevision++;
                    this.sharkTimeFarm.reset();
                    this.sharkJieqiSkills.resetClock();
                    this.sharkJieqiSteal.resetHost();
                    this.farmEngine.timeYard.resetPluginBadge();
                    this.timePanelYard = undefined;
                }
                this.sharkRestartAt.set(plugin.id, sharkHostRestartAt(this.session.qq || this.session.uId, plugin.dir, 'newday', now));
            }
        }
        const rule = loaded?.enable_time === false ? undefined : loaded;
        const stealRule = rule ?? this.legacyJieqiStealRule();
        if (!rule && !stealRule.jq_steal_enable)
            return;
        const revision = this.sharkTimeFarmRevision;
        const active = () => allowed('farm') && revision === this.sharkTimeFarmRevision;
        const gate = (domain) => active() && allowed(domain);
        const farmRound = rule && plugin && !this.sharkTimeFarmWork && this.sharkTimeFarm.due ? withAutomaticWork(gate, async () => {
            const result = await this.runShark(plugin.id, rule);
            if (active() || result.authExpired)
                this.onSharkRunResult?.(result.pluginId, result);
        }) : undefined;
        const skills = rule ? withAutomaticWork(gate, async () => {
            const result = await this.sharkJieqiSkills.check(rule);
            if (result?.stopped?.authExpired)
                this.handleAuthExpired(result.stopped.message);
            else if (result && active())
                this.log('farm', `[农·时光] ${result.summary}`);
        }) : undefined;
        const steal = withAutomaticWork(gate, async () => {
            const result = await this.sharkJieqiSteal.start(stealRule, active, false, rule ? 'plugin' : 'desktop');
            if (result)
                this.reportJieqiSteal(result, active);
        });
        const labels = ['农地', '节气技能', '节气偷种'];
        const outcomes = await Promise.allSettled([farmRound, skills, steal]);
        for (const [index, outcome] of outcomes.entries()) {
            if (outcome.status === 'rejected' && !(outcome.reason instanceof AutomaticWorkSuspended)) {
                this.log('farm', `[农·时光] ${labels[index]}执行失败：${outcome.reason}`);
            }
        }
    }
    async bigLoop() {
        if (this.status.state !== 'working' || this.bigLoopBusy)
            return;
        this.bigLoopBusy = true;
        const allowed = this.workGate();
        try {
            if (allowed('farm')) {
                try {
                    const pkg = await withAutomaticWork(allowed, () => this.cgi.getPackage());
                    if (pkg.authExpired) {
                        this.handleAuthExpired(pkg.message);
                        return;
                    }
                    if (allowed('farm')) {
                        this.noteAction('大循环：背包/统计');
                        this.log('farm', `大循环完成：${pkg.message}`);
                    }
                }
                catch (error) {
                    if (!(error instanceof AutomaticWorkSuspended))
                        this.log('farm', `农场发包错误: ${error}`);
                }
            }
            // 执行原生配置中启用的融合子系统（矿山/宝石/守卫装备/言灵/梦幻竞技场/牧野争霸/灵宝/家族科技与神兽/活动/牧场家族/老农梦境/精灵扩展）
            if (allowed('farm') || allowed('ranch')) {
                const ctx = this.nativeCtx();
                const stored = this.sharkConfigProvider?.();
                if (stored?.[GUARD_PLUGIN_ID]?.enabled)
                    ctx.farm = { ...ctx.farm, mpAutoGuardEquip: false };
                if (stored?.[gemPlugin.id]?.enabled)
                    ctx.farm = { ...ctx.farm, mpAutoGemSynth: false };
                if (sharkFamilyTech && stored?.[sharkFamilyTech.id]?.enabled)
                    ctx.farm = { ...ctx.farm, familyTechAutoUpgrade: false };
                if (stored?.[familyMissionPlugin.id]?.enabled)
                    ctx.ranch = { ...ctx.ranch, mcFamilyEnable: false };
                const keep = await runEnabledNativeSubsystems({ ...ctx,
                    storageLockPluginEnabled: Boolean(stored?.[storageLockPluginId]?.enabled),
                    pasturePluginEnabled: Boolean(stored?.[pasturePlugin.id]?.enabled),
                }, allowed);
                if (!keep)
                    return;
            }
            // 执行已启用的鲨鱼助手插件
            if (this.sharkConfigProvider && (allowed('farm') || allowed('ranch'))) {
                const cfg = resolveSharkConfig(this.sharkConfigProvider());
                const enabledIds = Object.entries(cfg).filter(([, s]) => s.enabled).map(([id]) => id);
                for (const pid of enabledIds) {
                    if (pid === GUARD_PLUGIN_ID || pid === familyMissionPlugin.id)
                        continue;
                    if (pid === sharkArenaPlugin.id)
                        continue;
                    const plugin = sharkPluginById(pid);
                    if (pid === sharkLingbaoPlugin.id || pid === submarinePlugin.id)
                        continue;
                    if (!plugin || plugin.dir.startsWith('农•功能') || plugin.id === gemPlugin.id || plugin.id === landPlantPlugin?.id || plugin.id === sharkTimeFarmPlugin?.id || plugin.id === pasturePlugin.id || sharkActivityPlugins.includes(plugin) || !allowed(plugin.domain))
                        continue;
                    if (Date.now() < (this.sharkRestartAt.get(pid) ?? 0))
                        continue;
                    try {
                        const res = await withAutomaticWork((requestDomain) => allowed(plugin.domain) && allowed(requestDomain), () => this.runShark(pid, cfg[pid].rule));
                        if ((plugin.plugin === '灵宝自动处理' || plugin.plugin === '潜艇自动化') && res.nextWakeAt)
                            this.sharkRestartAt.set(pid, res.nextWakeAt);
                        this.onSharkRunResult?.(res.pluginId, res);
                        if (res.authExpired)
                            break;
                    }
                    catch (error) {
                        if (!(error instanceof AutomaticWorkSuspended))
                            this.log(plugin.domain, `插件执行失败: ${error}`);
                    }
                }
            }
        }
        catch (e) {
            if (!(e instanceof AutomaticWorkSuspended))
                this.log('system', `后台任务失败: ${e}`);
        }
        finally {
            this.bigLoopBusy = false;
        }
    }
    async refreshFarm(intervalMinutes = this.farm.refreshMyFarmMinutes) {
        if (!this.session.loggedIn || !this.workEnabled('farm'))
            return;
        if (!this.canWork('farm') && !this.farmResourceBlock)
            return;
        const resumed = this.resumeFarmResource();
        this.farmEngine.waitingForPlantingSeason = false;
        this.resumeHiveFeeding();
        const allowed = this.workGate();
        if (!allowed('farm')) {
            if (this.farmResourceBlock)
                await this.refreshFarmData();
            return;
        }
        const revision = this.ranchAuthRevision;
        this.noteAction('刷新我的农场（防掉线）');
        this.log('farm', `每${intervalMinutes}分钟刷新我的农场（防掉线）`);
        const familyRequestId = this.farmHomeRequestId + 1;
        this.desktopFarmFamilyRetries.count = 0;
        const refreshed = await withAutomaticWork(allowed, () => this.refreshFarmData());
        if (refreshed && revision === this.ranchAuthRevision && allowed('farm') && this.familyRefreshHomeReady(familyRequestId)) {
            await this.refreshDesktopFarmFamily('timer');
        }
        if (revision !== this.ranchAuthRevision || !allowed('farm'))
            return;
        if (resumed)
            void this.smallLoop(['farm'], true);
        if (!this.lastRawFarm)
            return;
        const activeFriends = this.farmEngine.activeFriendCount(this.session.uId, this.farmNowSec(), this.farm, this.gamedata);
        this.farmFrequency.timedRefresh(this.farm.refreshMyFarmMinutes, activeFriends, Date.now());
    }
    async refreshRanch(intervalMinutes = this.ranch.refreshMyPastureMinutes) {
        const resumed = this.session.loggedIn && this.workEnabled('ranch') && this.resumeRanchResource();
        const allowed = this.workGate();
        if (!allowed('ranch')) {
            // The timed refresh still reads its own home when the first recovery call only queues sales.
            if (this.session.loggedIn && this.workEnabled('ranch') && this.ranchResourceBlock)
                await this.refreshRanchData();
            return;
        }
        const revision = this.ranchAuthRevision;
        this.noteAction('刷新我的牧场（防掉线）');
        this.log('ranch', `每${intervalMinutes}分钟刷新我的牧场（防掉线）`);
        if (resumed)
            await this.smallLoop(['ranch'], true);
        else
            await withAutomaticWork(allowed, () => this.refreshRanchData());
        if (revision !== this.ranchAuthRevision || !allowed('ranch') || !this.lastRawEnter)
            return;
        const activeFriends = this.ranchEngine.activeFriendCount(this.ranchFriendWorkContext(this.session.uId, () => allowed('ranch')));
        this.ranchFrequency.timedRefresh(this.ranch.refreshMyPastureMinutes, activeFriends, Date.now());
    }
    /** 1:1 还原原版 GetMyFarm：解析 cgi_farm_index 返回的 user / farmlandStatus / dog */
    async readOwnFarmHome(check) {
        const requestId = ++this.farmHomeRequestId;
        const reply = await this.cgi.getFarmIndex();
        if (!check(reply) || !reply.ok || !reply.data || typeof reply.data !== 'object' || Array.isArray(reply.data))
            return;
        const home = reply.data;
        const owner = home.user?.uId;
        if (owner && this.session.uId && String(owner) !== this.session.uId)
            return;
        if (!this.rememberOwnFarmHome(home, requestId))
            return;
        return home;
    }
    rememberOwnFarmHome(home, requestId = ++this.farmHomeRequestId) {
        if (requestId < this.farmHomeAppliedId)
            return false;
        this.farmHomeAppliedId = requestId;
        this.lastRawFarm = home;
        this.lastOwnFarmHomeAt = this.farmNowSec();
        if (canMaintainMussel(home))
            this.musselFeedingPaused = false;
        this.hydrateFarmData(home);
        const user = home.user;
        // The native farm and ranch home readers write the same ranch shopping flag.
        if ((!user?.uId || String(user.uId) === this.session.uId) && ranchInventoryInt64(user?.exp) !== 0n
            && (experienceInteger(home.ecode) ?? 0) >= 0 && (experienceInteger(home.errorCode) ?? 0) >= 0) {
            this.ranchYellowDiamond = ranchInventoryInt64(user?.yellowstatus) !== 0n;
        }
        this.farmEngine.observeOwnWeedAllowance(this.session.uId, user?.canbad);
        if ((!user?.uId || String(user.uId) === this.session.uId) && ranchInventoryInt64(user?.exp) > 0n) {
            this.initializeFarmFishBook();
            this.initializeWarehouse('farm');
        }
        return true;
    }
    initializeFarmFishBook() {
        const revision = this.ranchAuthRevision;
        const active = () => revision === this.ranchAuthRevision && this.session.loggedIn && this.global.loginFarm;
        if (!active() || this.gamedata.fishes().length === 0)
            return;
        void withIndependentAutomaticWork(domain => domain === 'farm' && active(), () => this.farmEngine.fishExtras.runBook({
            cgi: this.cgi, game: this.gamedata,
            onAction: (label) => { if (active())
                this.userAction(label, 'farm'); },
        })).then(reply => {
            if (active() && reply?.authExpired)
                this.handleAuthExpired(reply.message);
        }).catch(error => {
            if (active() && !(error instanceof AutomaticWorkSuspended))
                this.log('farm', `读取鱼塘图鉴失败：${error}`);
        });
    }
    queueFarmHelperExperience(mode, manual, place, restore) {
        const revision = this.ranchAuthRevision;
        const resetRevision = this.farmExperienceResetRevision;
        const ruleRevision = this.farmHelperVipRevision;
        const uid = this.session.uId || this.session.qq;
        const now = () => this.farmNowSec();
        const day = experienceDay(now());
        const allowed = this.workGate();
        const sameAccount = () => revision === this.ranchAuthRevision && uid === (this.session.uId || this.session.qq);
        const active = () => sameAccount() && this.session.loggedIn && experienceDay(now()) === day
            && resetRevision === this.farmExperienceResetRevision && ruleRevision === this.farmHelperVipRevision
            && (manual || (allowed('farm') && mode === this.configuredFarmHelperExpMode()));
        const seedLocked = () => this.isDesktopSeedLocked('plant', 40);
        if (!active() || !uid || this.farmTrainingRequest || this.ordinaryLandMenuRevision === revision || seedLocked()
            || this.experienceLimits.isFull('farmHelper', day))
            return;
        const check = (reply) => {
            if (sameAccount() && reply.authExpired)
                this.handleAuthExpired(reply.message);
            return active() && !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil;
        };
        const idle = (summary) => ({ ok: true, actions: 0, summary });
        let wake = false;
        const run = this.farmEngine.withOrdinaryLands(() => withAutomaticWork(active, async () => {
            if (!active() || seedLocked() || this.experienceLimits.isFull('farmHelper', day))
                return idle('农场助手暂无可训练地块');
            const home = await this.readOwnFarmHome(check);
            if (!home || !active())
                return { ok: false, actions: 0, summary: '农场助手未能读回普通菜地' };
            const plot = farmHelperExpPlot(home, mode, place);
            if (!plot)
                return idle('农场助手暂无符合条件的地块');
            const result = await runFarmHelperExperience({
                cgi: this.cgi, home, plot, owner: uid, seedPrice: this.gamedata.crop(40)?.seedPrice, seedLocked, active, check,
                onCap: () => { if (active())
                    this.experienceLimits.set('farmHelper', day, true); },
            });
            this.log('farm', `[农场助手] ${result.summary}`);
            const refreshed = active() && await this.readOwnFarmHome(check);
            if (refreshed && result.ok && active()) {
                wake = restore ? await restore(refreshed) : result.capped === true || mode === 'after_scarify';
            }
            return result;
        })).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended) && sameAccount())
                this.log('farm', `农场助手刷经验失败：${error}`);
            return { ok: false, actions: 0, summary: '农场助手刷经验已停止' };
        }).finally(() => {
            this.farmTrainingRequest = undefined;
            this.farmLandClockScan = undefined;
            if (wake && this.canWork('farm'))
                void this.smallLoop(['farm'], true);
        });
        this.farmTrainingRequest = run.then(() => { });
        return run;
    }
    /** 0x7074e4 submits a target to 0x764570 from daily startup or the planting sweep. */
    queueFarmTraining(plot, allowed = this.workGate()) {
        const revision = this.ranchAuthRevision;
        const uid = this.session.uId || this.session.qq;
        const day = experienceDay(this.farmNowSec());
        const resetRevision = this.farmExperienceResetRevision;
        const enabled = () => plot ? this.farm.autoFreshExpOnly : this.farm.autoFreshExp;
        const seedLocked = () => this.isDesktopSeedLocked('plant', 40);
        if (!allowed('farm') || !enabled() || !this.lastRawFarm || this.farmTrainingRequest
            || this.ordinaryLandMenuRevision === revision || this.farmTrainingStoppedDay === day
            || this.farmEngine.plantingExperienceFull(day) || seedLocked())
            return false;
        const sameAccount = () => revision === this.ranchAuthRevision && (this.session.uId || this.session.qq) === uid;
        const active = () => sameAccount() && allowed('farm') && enabled() && experienceDay(this.farmNowSec()) === day
            && resetRevision === this.farmExperienceResetRevision;
        const check = (reply) => {
            if (sameAccount() && reply.authExpired)
                this.handleAuthExpired(reply.message);
            return !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil;
        };
        let wake = false;
        const pending = this.farmEngine.withOrdinaryLands(() => withAutomaticWork(active, async () => {
            if (!active() || this.farmEngine.plantingExperienceFull(day) || seedLocked())
                return;
            const home = await this.readOwnFarmHome(check);
            if (!active() || !Array.isArray(home?.farmlandStatus))
                return;
            const separateVipSlots = Array.isArray(home.newland);
            const ordinary = home.farmlandStatus
                .map(land => isLegacyVipLand(land, separateVipSlots) ? undefined : land);
            const vipLands = workingVipLands(home, this.farmNowSec());
            const selection = plot ?? farmDailyTrainingPlot(farmPlantingPlots(ordinary, vipLands ?? [], this.farm));
            if (!selection)
                return;
            const { vip, slot } = selection;
            const land = (vip ? vipLands : ordinary)?.[slot - 1];
            const cropId = experienceInteger(land?.[vip ? 'cropId' : 'a']);
            const stage = experienceInteger(land?.[vip ? 'cropStatus' : 'b']);
            if (cropId === undefined || cropId < 0 || stage === undefined || stage < 0 || (plot && cropId > 0 && stage > 0))
                return;
            const canTrain = () => active() && (!vip || (this.vipLandMenuRevision !== revision && !this.configuredFarmHelperVipRule()
                && !this.farmEngine.busyVipSlots.has(slot) && !!workingVipLands(home, this.farmNowSec())?.[slot - 1]));
            const run = async () => {
                if (!canTrain() || seedLocked() || this.farmEngine.plantingExperienceFull(day))
                    return;
                // A failed response can leave the selected plot empty or planted. Do not replay a write from that snapshot.
                this.farmTrainingStoppedDay = day;
                const result = await withAutomaticWork(canTrain, () => runFarmLandMenu({
                    cgi: this.cgi, ownerId: uid, target: vip ? slot : slot - 1, vip, cropId, stage, train: true, seedLocked,
                    check, active: canTrain, clearAfterTraining: () => this.farm.autoFreshExpOnly,
                    onExperienceFull: () => { if (sameAccount())
                        this.farmEngine.markPlantingExperienceFull(day); },
                    onVipBusy: () => { if (sameAccount())
                        this.farmEngine.busyVipSlots.add(slot); },
                }));
                this.log('farm', result.message);
                wake = active() && !!await this.readOwnFarmHome(check);
            };
            await (vip ? this.farmEngine.withVipLands(run) : run());
        })).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended) && sameAccount())
                this.log('farm', `自动种植刷经验失败：${error}`);
        }).finally(() => {
            this.farmTrainingRequest = undefined;
            this.farmLandClockScan = undefined;
            if (wake && this.canWork('farm'))
                void this.smallLoop(['farm'], true);
        });
        this.farmTrainingRequest = pending;
        return true;
    }
    async checkDesktopFarmLandClock() {
        if (this.farmLandClockRequest || this.farmTrainingRequest || this.farmCycleActive || !this.canWork('farm')
            || this.ordinaryLandMenuRevision === this.ranchAuthRevision)
            return;
        const home = this.lastRawFarm;
        if (!home || !Array.isArray(home.farmlandStatus))
            return;
        const options = this.farm;
        const timeLands = this.lastRawTimeLands;
        const auth = this.ranchAuthRevision;
        const allowed = this.workGate();
        if (!this.configuredLandPlantRule() && !this.configuredHelperRule()?.farm_enable && this.queueDesktopFarmFertilizer(home, options, auth, allowed)) {
            await this.farmLandClockRequest;
            return;
        }
        const ownsVip = () => this.vipLandMenuRevision !== auth && !this.configuredFarmHelperVipRule();
        const mayUseVip = (slot) => ownsVip() && !this.farmEngine.busyVipSlots.has(slot);
        const now = this.farmNowSec();
        const waitingForSeason = this.farmEngine.waitingForPlantingSeason;
        const previous = this.farmLandClockScan;
        if (previous?.home === home && previous.options === options && previous.timeLands === timeLands
            && previous.waitingForSeason === waitingForSeason && now < previous.next)
            return;
        const inspect = () => desktopFarmLandWork(home, options, this.farmNowSec(), (crop) => this.gamedata.crop(crop), mayUseVip, this.farmEngine.waitingForPlantingSeason, !(this.configuredLandPlantRule() || this.configuredHelperRule()?.farm_enable));
        const plan = inspect();
        // 0x707725 compares the elapsed whole minutes since the previous home refresh with 10.
        const refreshAt = this.lastOwnFarmHomeAt + 11 * 60;
        const scan = { home, options, timeLands, waitingForSeason, next: Math.min(plan.deadline, refreshAt) };
        this.farmLandClockScan = scan;
        if (plan.normal || now >= refreshAt) {
            if (!this.farmLoopActive && now >= this.farmLandClockWakeAt) {
                this.farmLandClockWakeAt = now + 5;
                void this.smallLoop(['farm'], true);
            }
            scan.next = now + 1;
            return;
        }
        const identity = (plot) => {
            const rows = plot.vip ? workingVipLands(home, now) : home.farmlandStatus;
            const land = rows?.[plot.slot - 1];
            return `${plot.cropId}/${plot.stage}/${plot.season}/${land?.[plot.vip ? 'plantTime' : 'q'] ?? ''}`;
        };
        const last = this.farmAtlasLastWrite;
        const available = (plot) => !(last?.slot === plot.slot && last.vip === plot.vip && last.identity === identity(plot)
            && (this.farmHomeAppliedId <= last.homeAtWrite || this.farmNowSec() < last.retryAt));
        const ready = plan.ready.filter(available);
        if (last && now < last.retryAt)
            scan.next = Math.min(scan.next, last.retryAt);
        if (!ready.length)
            return;
        const active = () => allowed('farm') && this.ranchAuthRevision === auth && this.farm === options
            && this.ordinaryLandMenuRevision !== auth;
        const current = () => active() && this.lastRawFarm === home && this.lastRawTimeLands === timeLands;
        const proceed = (reply) => {
            if (reply.authExpired && auth === this.ranchAuthRevision)
                this.handleAuthExpired(reply.message);
            return active() && !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil;
        };
        let selected;
        const pending = withAutomaticWork(active, async () => {
            const bag = await this.cgi.getUserSeed();
            if (!proceed(bag) || !current() || !bag.ok || !Array.isArray(bag.data))
                return;
            const uId = this.session.uId || this.session.qq;
            const reply = await runDesktopFarmQuickAtlas({
                cgi: this.cgi, now, bag: bag.data.filter(row => row && typeof row === 'object'),
                plots: plan.plots, ready, farmLevel: this.status.farm.level, seedLocked: this.isDesktopSeedLocked,
                timeCrops: timeLands.flatMap((row) => row && typeof row === 'object' ? [{
                        cropId: experienceInteger(row.a) ?? 0, stage: experienceInteger(row.b) ?? 0, season: experienceInteger(row.j) ?? 0,
                    }] : []),
                demand: { catalog: this.gamedata, options, farm: home, ownerId: uId,
                    workshopStock: this.farmEngine.workshopStock, workshopAccess: this.status.farm.work, orderDemand: this.farmEngine.orderDemand },
                scarify: (plot, replacement) => {
                    const write = async () => {
                        const canWrite = () => {
                            if (!current() || this.farmNowSec() >= refreshAt || !available(plot)
                                || this.isDesktopSeedLocked('plant', replacement.id))
                                return false;
                            const plan = inspect();
                            return !plan.normal && plan.ready.some(item => item.slot === plot.slot && item.vip === plot.vip);
                        };
                        if (!canWrite())
                            return;
                        selected = plot;
                        const homeAtWrite = this.farmHomeRequestId;
                        const reply = await withAutomaticWork(canWrite, () => plot.vip ? this.cgi.farmScarifyVipLand(plot.slot)
                            : this.cgi.callNCOnce('Scarify', { place: plot.slot - 1, ownerId: uId, uIdx: uId, cropStatus: plot.stage }));
                        if (active()) {
                            const retryAt = this.farmNowSec() + 60;
                            this.farmAtlasLastWrite = { slot: plot.slot, vip: plot.vip, identity: identity(plot), homeAtWrite, retryAt };
                            scan.next = Math.min(scan.next, retryAt);
                        }
                        return reply;
                    };
                    return plot.vip ? this.farmEngine.withVipLands(write) : this.farmEngine.withOrdinaryLands(write);
                },
            });
            if (!reply || !proceed(reply) || !selected)
                return;
            const plot = selected;
            const label = `${plot.vip ? 'V' : ''}${plot.slot}号地急速图鉴翻地`;
            if (confirmedExperienceWrite(reply))
                this.noteAction(label);
            this.log('farm', `${label}：${reply.message}`);
            const refreshed = await this.readOwnFarmHome(proceed);
            if (!refreshed || !active())
                return;
            const rows = plot.vip ? workingVipLands(refreshed, this.farmNowSec()) : refreshed.farmlandStatus;
            const land = Array.isArray(rows) ? rows[plot.slot - 1] : undefined;
            if (experienceInteger(plot.vip ? land?.cropId : land?.a) === 0 || experienceInteger(plot.vip ? land?.cropStatus : land?.b) === 0) {
                if (!this.farmLoopActive)
                    void this.smallLoop(['farm'], true);
            }
        }).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `急速图鉴巡检失败：${error}`);
        });
        this.farmLandClockRequest = pending;
        try {
            await pending;
        }
        finally {
            if (this.farmLandClockRequest === pending)
                this.farmLandClockRequest = undefined;
        }
    }
    /** The original 0x7683c0 monitor runs independently of the regular home refresh. */
    queueDesktopFarmFertilizer(home, options, revision, allowed) {
        if (options.fertilizeRule === 'none' || !this.session.uId)
            return false;
        const engine = this.farmFertilizer;
        const seasonRows = this.desktopJieqiHome?.seedList;
        const context = {
            home, options, now: () => this.farmNowSec(), crop: (id) => this.gamedata.crop(id),
            seasonal: (id) => Array.isArray(seasonRows) && seasonRows.some(seed => experienceInteger(seed?.id) === id),
        };
        if (!engine.due(context))
            return false;
        const active = () => allowed('farm') && this.ranchAuthRevision === revision && this.farm === options
            && this.ordinaryLandMenuRevision !== revision && !this.farmTrainingRequest;
        const daily = this.desktopDailyContext('farm', active);
        const pending = this.farmEngine.withOrdinaryLands(() => withAutomaticWork(active, () => engine.run({
            ...context, ...daily, ownerId: this.session.uId, qq: this.session.qq,
            current: (snapshot) => active() && this.lastRawFarm === snapshot,
            refreshHome: () => this.readOwnFarmHome(daily.check),
            onAction: daily.note,
        }))).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `菜地施肥巡检失败：${error}`);
        }).finally(() => {
            if (this.farmLandClockRequest === pending)
                this.farmLandClockRequest = undefined;
        });
        this.farmLandClockRequest = pending;
        return true;
    }
    async farmFertilizerChoices() {
        if (!this.session.loggedIn)
            return { rows: [], error: '请先登录农场' };
        const revision = this.ranchAuthRevision;
        return this.farmFertilizer.choices(this.cgi, this.desktopDailyContext('farm', () => revision === this.ranchAuthRevision && this.session.loggedIn).check);
    }
    /** TMain.N6Click uses the selected FarmTimeList entry's raw landid, then rereads that farm. */
    executeTimeLandMenu(landId) {
        const fail = (message) => ({ ok: false, message });
        if (!this.session.loggedIn || !this.session.uId)
            return Promise.resolve(fail('请先登录农场'));
        if (this.timeLandMenuRequest)
            return Promise.resolve(fail('本账号正在操作时光农地'));
        if (this.farmEngine.trainingTimeLands)
            return Promise.resolve(fail('本账号正在时光农地刷经验'));
        const revision = this.ranchAuthRevision;
        const uid = this.session.uId;
        const active = () => revision === this.ranchAuthRevision && this.session.loggedIn && this.session.uId === uid;
        const check = (reply) => {
            if (active() && reply.authExpired)
                this.handleAuthExpired(reply.message);
            return active() && !timeYardBlocked(reply);
        };
        const readHome = async () => {
            const reply = await this.cgi.getTimeSpace();
            const proceed = check(reply);
            const home = proceed && timeYardReply(reply);
            const data = home ? home.res ?? home : undefined;
            const lands = data && typeof data === 'object' && 'farmlandstatus' in data ? data.farmlandstatus : undefined;
            if (home && Array.isArray(lands)) {
                this.hydrateTimeFarmHome(home, this.farmNowSec());
                return { reply, proceed, lands };
            }
            return { reply, proceed };
        };
        const plot = `时光农场第 ${landId} 号地`;
        const run = () => withAutomaticWork(domain => domain === 'farm' && active(), async () => {
            if (!active())
                return fail('账号会话已变化');
            if (this.farmEngine.trainingTimeLands)
                return fail('本账号正在时光农地刷经验');
            const before = await readHome();
            if (!before.proceed)
                return fail(before.reply.message !== 'ok' ? before.reply.message : '账号会话已变化');
            if (!before.lands)
                return fail('时光农地状态未同步，请刷新后重试');
            if (!before.lands.some(row => row && typeof row === 'object' && experienceInteger(row.landid) === landId)) {
                return fail(`未找到${plot}`);
            }
            const reply = await this.cgi.callNCOnce('NCTimeDig', { landid: landId });
            if (!check(reply))
                return fail(reply.message !== 'ok' ? reply.message : '账号会话已变化');
            const confirmed = Boolean(timeYardReply(reply));
            const after = await readHome();
            if (!active())
                return fail(after.reply.message !== 'ok' ? after.reply.message : '账号会话已变化');
            const direction = reply.data?.direction;
            const outcome = confirmed ? '翻地成功' : timeYardWriteUnknown(reply) ? '翻地结果未确认'
                : typeof direction === 'string' && direction ? direction : '翻地失败';
            const message = `${plot} ${outcome}${after.lands ? '' : '，土地状态未同步'}`;
            if (confirmed)
                this.noteAction(message);
            this.log('farm', message);
            return { ok: confirmed, message };
        });
        this.timeLandMenuVersion++;
        const pending = this.farmEngine.withTimeLands(run).catch((error) => {
            if (error instanceof AutomaticWorkSuspended)
                return fail('时光翻地操作已停止');
            throw error;
        }).finally(() => {
            if (this.timeLandMenuRequest !== pending)
                return;
            this.timeLandMenuRequest = undefined;
            this.timeLandMenuVersion++;
        });
        this.timeLandMenuRequest = pending;
        return pending;
    }
    async executeFarmLandMenu(target, train, vip) {
        if (!this.session.loggedIn)
            return { ok: false, message: '请先登录农场' };
        const revision = this.ranchAuthRevision;
        const resetRevision = this.farmExperienceResetRevision;
        if (this.vipLandMenuRevision === revision)
            return { ok: false, message: '本账号正在操作 VIP 土地' };
        if (this.ordinaryLandMenuRevision === revision)
            return { ok: false, message: '本账号正在操作普通菜地' };
        if (vip)
            this.vipLandMenuRevision = revision;
        else
            this.ordinaryLandMenuRevision = revision;
        const plot = vip ? `V${target}` : `${target + 1}号地`;
        const active = () => revision === this.ranchAuthRevision && this.session.loggedIn;
        const check = (reply) => {
            if (revision !== this.ranchAuthRevision)
                return false;
            if (reply.authExpired)
                this.handleAuthExpired(reply.message);
            return active() && !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil;
        };
        let wake = false;
        const run = () => withAutomaticWork(active, async () => {
            const home = await this.readOwnFarmHome(check);
            const rows = vip && home ? workingVipLands(home, this.farmNowSec()) : home?.farmlandStatus;
            const land = (Array.isArray(rows) ? rows[vip ? target - 1 : target] : undefined);
            const cropId = experienceInteger(land?.[vip ? 'cropId' : 'a']);
            const stage = experienceInteger(land?.[vip ? 'cropStatus' : 'b']);
            const legacyVip = !vip && isLegacyVipLand(land, Array.isArray(home?.newland));
            if (cropId === undefined || stage === undefined || cropId < 0 || stage < 0 || legacyVip) {
                return { ok: false, message: `未找到当前账号的${vip ? ' VIP 地 ' : '普通菜地 '}${plot}` };
            }
            if (vip && train && this.farmEngine.busyVipSlots.has(target)) {
                return { ok: false, message: `${plot} 播种牧草失败，系统繁忙` };
            }
            const day = experienceDay(this.farmNowSec());
            const canTrain = () => active() && (!train || (experienceDay(this.farmNowSec()) === day && resetRevision === this.farmExperienceResetRevision))
                && (!vip || !!(home && workingVipLands(home, this.farmNowSec())?.[target - 1]));
            const result = await withAutomaticWork(canTrain, () => runFarmLandMenu({
                cgi: this.cgi, ownerId: this.session.uId || this.session.qq, target, vip, train, check, active: canTrain, cropId, stage,
                clearAfterTraining: () => this.farm.autoFreshExpOnly,
                onExperienceFull: () => { if (canTrain())
                    this.farmEngine.markPlantingExperienceFull(day); },
                onVipBusy: () => { this.farmEngine.busyVipSlots.add(target); },
            })).catch((error) => {
                if (error instanceof AutomaticWorkSuspended)
                    return { ok: false, message: `${plot} 翻地操作已停止` };
                throw error;
            });
            const refreshed = active() && await this.readOwnFarmHome(check);
            if (revision !== this.ranchAuthRevision)
                return { ok: false, message: '账号会话已变化' };
            wake = !vip && train && result.ok && !!refreshed;
            const message = result.ok && !refreshed ? `${result.message}，菜地状态未同步` : result.message;
            this.log('farm', message);
            return { ok: result.ok, message };
        });
        try {
            return await (vip ? this.farmEngine.withVipLands(run) : this.farmEngine.withOrdinaryLands(run));
        }
        catch (error) {
            if (error instanceof AutomaticWorkSuspended)
                return { ok: false, message: `${plot} 翻地操作已停止` };
            throw error;
        }
        finally {
            if (vip && this.vipLandMenuRevision === revision)
                this.vipLandMenuRevision = undefined;
            if (!vip && this.ordinaryLandMenuRevision === revision)
                this.ordinaryLandMenuRevision = undefined;
            this.farmLandClockScan = undefined;
            if (wake && this.canWork('farm'))
                void this.smallLoop(['farm'], true);
        }
    }
    withRanchAnimals(action) {
        const pending = this.ranchAnimalWork.then(action);
        this.ranchAnimalWork = pending.then(() => { }, () => { });
        return pending;
    }
    trainingProgress(day = experienceDay(this.ranchNowSec())) {
        if (this.ranchTrainingProgress?.day !== day)
            this.ranchTrainingProgress = { day, revision: this.ranchAuthRevision };
        return this.ranchTrainingProgress;
    }
    trainingStockState() {
        if (!this.canWork('ranch') || !this.ranch.autoFreshExpOnly || this.ranchTrainingRunning
            || this.ranchAnimalMenuRevision === this.ranchAuthRevision || this.isCubLocked('raise', RANCH_TRAINING_CUB.wo.id))
            return;
        const progress = this.trainingProgress();
        if (progress.stoppedForDay || this.experienceLimits.isFull('ranch', progress.day))
            return;
        if (progress.wait?.mode === 'stock')
            return 'reserved';
        if (!progress.wait)
            return 'available';
    }
    /** 0x6aaab7 marks automatic training busy before waiting for vacancies. PastureMenu reads the same flag. */
    ranchAutoTrainingBusy() {
        if (this.ranchTrainingRunning?.revision === this.ranchAuthRevision)
            return true;
        const progress = this.ranchTrainingProgress;
        if (!progress?.wait || progress.revision !== this.ranchAuthRevision || progress.stoppedForDay || !this.canWork('ranch'))
            return false;
        const enabled = progress.wait.mode === 'daily' ? this.ranch.autoFreshExp : this.ranch.autoFreshExpOnly;
        return enabled && progress.day === experienceDay(this.ranchNowSec()) && !this.experienceLimits.isFull('ranch', progress.day)
            && !this.isCubLocked('raise', RANCH_TRAINING_CUB.wo.id);
    }
    armRanchTrainingStock(prepared, monotonic = performance.now()) {
        if (this.trainingStockState() !== 'available')
            return;
        const progress = this.trainingProgress();
        if (prepared)
            progress.wait = { mode: 'stock', since: monotonic, nextCheck: monotonic + 1000 };
        else
            progress.stoppedForDay = true;
    }
    /** 0x6aaa14 waits a second between checks and releases the two ordinary stock gates after 60 seconds. */
    async checkRanchTrainingClock(monotonic = performance.now()) {
        const allowed = this.workGate();
        const revision = this.ranchAuthRevision;
        const uid = this.session.uId;
        const home = this.lastRawEnter;
        if (!allowed('ranch') || !uid || this.ranchLoginRequest || this.ranchTrainingRunning
            || this.ranchAnimalMenuRevision === revision || !Array.isArray(home?.animal) || (this.currentRanchLevel(home) ?? 0) < 3)
            return;
        const progress = this.trainingProgress();
        const enabled = (mode) => mode === 'daily' ? this.ranch.autoFreshExp : this.ranch.autoFreshExpOnly;
        if (progress.wait && !enabled(progress.wait.mode))
            progress.wait = undefined;
        if (progress.stoppedForDay || (!progress.wait && !this.ranch.autoFreshExp))
            return;
        const full = () => this.experienceLimits.isFull('ranch', progress.day);
        if (full())
            return;
        if (!progress.wait && this.ranch.autoFreshExp) {
            progress.wait = { mode: 'daily', since: monotonic, nextCheck: monotonic + 1000 };
        }
        const wait = progress.wait;
        const cub = RANCH_TRAINING_CUB.wo;
        if (!wait || monotonic < wait.nextCheck || this.isCubLocked('raise', cub.id))
            return;
        const metadata = (id) => this.gamedata.animal(id);
        const stillStocking = (pasture, animals) => {
            if (monotonic - wait.since > 60_000)
                return false;
            return ranchStockCheckDue(this.ranch, pasture, animals, metadata);
        };
        wait.nextCheck = monotonic + 1000;
        if (stillStocking(home, ranchOwnAnimals(home)))
            return;
        const sameAccount = () => revision === this.ranchAuthRevision && uid === this.session.uId;
        const active = () => sameAccount() && allowed('ranch') && enabled(wait.mode) && experienceDay(this.ranchNowSec()) === progress.day;
        const check = (reply) => {
            if (sameAccount() && reply.authExpired)
                this.handleAuthExpired(reply.message);
            return !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil;
        };
        this.ranchTrainingRunning = progress;
        let wake = false;
        try {
            await this.withRanchAnimals(() => withRanchStorage(this.cgi, () => withAutomaticWork(active, async () => {
                if (!active() || full() || this.isCubLocked('raise', cub.id))
                    return;
                if (!await this.refreshRanchData(true, true) || !active() || full())
                    return;
                const fresh = this.lastRawEnter;
                if (!fresh || (this.currentRanchLevel(fresh) ?? 0) < 3)
                    return;
                const animals = ranchOwnAnimals(fresh);
                if (stillStocking(fresh, animals))
                    return;
                // A stopped or ambiguous mutation can leave a different animal in the selected slot.
                progress.stoppedForDay = true;
                const now = this.ranchNowSec();
                const target = ranchAutomaticTrainingSerial(animals, id => ranchTrainingHouse(metadata(id)), ranchPastureReadAt(fresh) ?? now, now);
                const result = await this.trainWithCanClock({
                    cgi: this.cgi, uid, house: 'wo', target,
                    cubLocked: this.isCubLocked, active, check,
                    isFull: full,
                    level: () => this.currentRanchLevel(this.lastRawEnter) ?? 0,
                    purchasePrice: () => this.ranchTrainingPrices.get(cub.id), recovery: this.ranchCubRecovery(),
                    leaveTrainingAnimal: () => !this.ranch.autoFreshExpOnly || (this.ranch.woSelect === 'bag' && this.ranch.woAnimalId === cub.id),
                    note: (label) => { this.noteAction(label); this.log('ranch', label); },
                    onFull: () => {
                        this.experienceLimits.set('ranch', progress.day, true);
                        this.trainingProgress(progress.day).stoppedForDay = true;
                    },
                });
                if (!sameAccount())
                    return;
                this.log('ranch', result.message);
                wake = active() && await this.refreshRanchData(true, true);
            })));
        }
        catch (error) {
            if (!(error instanceof AutomaticWorkSuspended) && sameAccount())
                this.log('ranch', `自动捐赠刷经验失败：${error}`);
        }
        finally {
            if (this.ranchTrainingRunning === progress)
                this.ranchTrainingRunning = undefined;
            if (wake && sameAccount() && this.canWork('ranch'))
                void this.smallLoop(['ranch'], true);
        }
    }
    async trainWithCanClock(ctx) {
        let pending;
        const enqueue = () => { pending = this.workGate(); };
        this.queueTrainingCanTick = enqueue;
        const donatedSlots = new Set();
        let roundHome = this.lastRawEnter;
        const bagSnapshot = () => this.ranchCubStockNeedsRead ? undefined : this.ranchCanClock.latestBag?.rows;
        try {
            return await runRanchTraining({ ...ctx, bagSnapshot, betweenRounds: async (previous, next) => {
                    // A previous occupant may still be present in the last Enter reply after donation.
                    const home = this.lastRawEnter;
                    if (roundHome !== home)
                        donatedSlots.clear();
                    else if (previous > 0)
                        donatedSlots.add(previous);
                    roundHome = home;
                    const allowed = pending;
                    pending = undefined;
                    if (!allowed)
                        return ctx.active();
                    const active = () => ctx.active() && allowed('ranch') && this.ranch.useTool && this.lastRawEnter === home;
                    if (!home || !active())
                        return ctx.active();
                    const protectTrainingSlot = !this.experienceLimits.isFull('ranch', experienceDay(this.ranchNowSec()));
                    const skip = (animal) => {
                        const serial = ranchAnimalSerial(animal);
                        return donatedSlots.has(serial) || (protectTrainingSlot && serial === next);
                    };
                    const result = await withAutomaticWork(active, () => this.ranchCanClock.inspect(home, this.gamedata, this.cgi, ctx.uid, () => this.ranchNowMs() / 1000, active, ctx.check, message => this.log('ranch', message), skip)).catch(error => {
                        if (error instanceof AutomaticWorkSuspended)
                            return 'idle';
                        throw error;
                    });
                    if (result === 'refresh' && active()) {
                        await this.refreshRanchData(true, true);
                        if (this.lastRawEnter !== home)
                            donatedSlots.clear();
                        roundHome = this.lastRawEnter;
                    }
                    return ctx.active() && (result !== 'stop' || !active());
                } });
        }
        finally {
            if (this.queueTrainingCanTick === enqueue)
                this.queueTrainingCanTick = undefined;
        }
    }
    async executeRanchAnimalMenu(serial, train, cId, buyTime) {
        const uid = this.session.uId;
        const revision = this.ranchAuthRevision;
        const allowed = this.ranchSessionGate(uid);
        const active = () => allowed('ranch');
        const label = train ? '捐赠刷经验' : '捐赠';
        if (!active())
            return { ok: false, message: '请先登录牧场' };
        const kind = train ? 'train' : 'donate';
        const manualTraining = this.ranchMenuRevisions.train === revision;
        if (this.ranchMenuRevisions.donate === revision || (manualTraining && (train || !cId || !buyTime))) {
            return { ok: false, message: '本账号正在操作牧场动物' };
        }
        if (train && this.ranchAutoTrainingBusy())
            return { ok: false, message: '本账号正在自动捐赠刷经验' };
        if (!train && this.ranchTrainingRunning?.revision === revision && (!cId || !buyTime)) {
            return { ok: false, message: '正在训练，请从当前牧场列表选择要捐赠的动物' };
        }
        this.ranchMenuRevisions[kind] = revision;
        const check = (reply) => {
            if (active() && reply.authExpired)
                this.handleAuthExpired(reply.message);
            return active() && !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil;
        };
        let wake = false;
        try {
            return await this.withRanchAnimals(() => withAutomaticWork(allowed, async () => {
                if (!active())
                    return { ok: false, message: '账号会话已变化' };
                if (!await this.refreshRanchData(true, true) || !this.lastRawEnter)
                    return { ok: false, message: '读取当前牧场动物失败' };
                const home = this.lastRawEnter;
                const matches = ranchOwnAnimals(home).filter(row => ranchAnimalSerial(row) === serial);
                const animal = matches.length === 1 ? matches[0] : undefined;
                const animalId = ranchInventoryInt32(animal?.cId);
                if (!animalId || (cId !== undefined && animalId !== cId) || (buyTime !== undefined && ranchInventoryInt64(animal?.buyTime) !== buyTime)) {
                    return { ok: false, message: '所选牧场动物已变化，请刷新后再操作' };
                }
                const meta = this.gamedata.animal(animalId);
                const house = ranchTrainingHouse(meta);
                if (train && (this.currentRanchLevel(home) ?? 0) < 3)
                    return { ok: false, message: '牧场达到 3 级才能捐赠刷经验' };
                if (train && !house)
                    return { ok: false, message: '无法确认所选动物属于窝或棚' };
                const day = experienceDay(this.ranchNowSec());
                const canTrain = () => active() && experienceDay(this.ranchNowSec()) === day;
                let result;
                if (train && (house === 'wo' || house === 'pe')) {
                    const trainingCub = RANCH_TRAINING_CUB[house];
                    if (this.isCubLocked('raise', trainingCub.id))
                        return { ok: false, message: `${trainingCub.name}已锁定放养` };
                    result = await withRanchStorage(this.cgi, () => withAutomaticWork(canTrain, () => this.trainWithCanClock({
                        cgi: this.cgi, uid, target: serial, house, cubLocked: this.isCubLocked, active: canTrain, check,
                        isFull: () => this.experienceLimits.isFull('ranch', day),
                        level: () => this.currentRanchLevel(this.lastRawEnter) ?? 0,
                        purchasePrice: () => this.ranchTrainingPrices.get(trainingCub.id), recovery: this.ranchCubRecovery(),
                        leaveTrainingAnimal: () => !this.ranch.autoFreshExpOnly
                            || (this.ranch.woSelect === 'bag' && this.ranch.woAnimalId === 1040),
                        note: (action) => { this.noteAction(action); this.log('ranch', action); },
                        onFull: () => {
                            this.experienceLimits.set('ranch', day, true);
                            this.trainingProgress(day).stoppedForDay = true;
                        },
                    }))).catch((error) => {
                        if (error instanceof AutomaticWorkSuspended)
                            return { ok: false, message: '捐赠刷经验已停止' };
                        throw error;
                    });
                }
                else {
                    const reply = await this.cgi.callMCOnce('MCAnimalDonate', { serial, uIdx: uid });
                    const confirmed = check(reply) && readRanchDonation(reply);
                    if (confirmed) {
                        this.noteAction('捐赠牧场动物');
                    }
                    result = { ok: confirmed, message: confirmed ? `已捐赠${meta?.name || `动物#${serial}`}` : reply.message || '捐赠结果未确认' };
                }
                if (!active())
                    return { ok: false, message: '账号会话已变化' };
                const refreshed = await this.refreshRanchData(true, true);
                if (!active())
                    return { ok: false, message: '账号会话已变化' };
                const message = result.ok && !refreshed ? `${result.message}，牧场状态未同步` : result.message;
                wake = train && result.ok && refreshed;
                this.log('ranch', message);
                return { ok: result.ok, message };
            }));
        }
        catch (error) {
            if (error instanceof AutomaticWorkSuspended)
                return { ok: false, message: `${label}已停止` };
            throw error;
        }
        finally {
            if (this.ranchMenuRevisions[kind] === revision)
                delete this.ranchMenuRevisions[kind];
            if (wake && active() && this.canWork('ranch'))
                void this.smallLoop(['ranch'], true);
        }
    }
    setFarmWalletCoins(wallet, amount) {
        const coins = BigInt.asIntN(64, amount);
        wallet.money = Number(coins);
        if (Number.isSafeInteger(wallet.money))
            delete wallet.moneyExact;
        else
            wallet.moneyExact = coins.toString();
    }
    setFarmWalletCoupons(wallet, amount) {
        const coupons = BigInt.asIntN(64, amount);
        wallet.coupon = Number(coupons);
        if (Number.isSafeInteger(wallet.coupon))
            delete wallet.couponExact;
        else
            wallet.couponExact = coupons.toString();
        this.status.farm.essence.couponBalance = wallet.coupon;
    }
    hydrateFarmData(d) {
        if (!d || typeof d !== 'object')
            return;
        const rec = d;
        const num = (v) => {
            const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
            return Number.isFinite(n) ? n : 0;
        };
        const user = (rec.user && typeof rec.user === 'object' ? rec.user : rec);
        const exp = experienceInteger(user.exp ?? rec.exp);
        const wallet = { ...this.status.farm.wallet };
        if (exp !== undefined && exp >= 0)
            wallet.exp = exp;
        const homeUser = rec.user;
        if (ranchInventoryInt64(homeUser?.exp) !== 0n) {
            this.setFarmWalletCoins(wallet, ranchInventoryInt64(homeUser?.money));
            this.setFarmWalletCoupons(wallet, ranchInventoryInt64(homeUser?.coupon));
        }
        this.status.farm.wallet = wallet;
        const lv = farmHomeLevel(rec);
        if (lv !== undefined && lv >= 0)
            this.status.farm.level = lv;
        const un = user.userName || user.nick || rec.nick;
        if (typeof un === 'string' && un.trim()) {
            this.status.farm.userName = un.trim();
            if (!this.status.nickname || this.status.nickname === this.status.qq) {
                this.status.nickname = un.trim();
            }
        }
        const dogRaw = rec.dog;
        if (dogRaw && typeof dogRaw === 'object') {
            const dogObj = dogRaw;
            const dogId = num(dogObj.dogId);
            const isHungry = num(dogObj.isHungry) === 1;
            const validTime = num(dogObj.validTime);
            this.status.farm.dogFood = num(rec.dogFood ?? dogObj.food ?? (validTime > 0 ? Math.max(0, Math.round((validTime - Math.floor(this.session.now() / 1000)) / 3600)) : 0));
            this.status.farm.dog = dogId > 0 ? (isHungry ? '饥饿' : '看门中') : '无';
        }
        else if (typeof dogRaw === 'string') {
            this.status.farm.dog = dogRaw;
        }
        const clock = rec.serverTime && typeof rec.serverTime === 'object'
            ? rec.serverTime.time : rec.serverTime;
        const serverTimeSec = num(clock) || this.farmNowSec();
        const fl = rec.farmlandStatus;
        if (Array.isArray(fl)) {
            const separateVipSlots = Array.isArray(rec.newland);
            const lands = fl.flatMap((item, i) => {
                if (!item || typeof item !== 'object' || Array.isArray(item))
                    return [];
                const l = item;
                if (isLegacyVipLand(l, separateVipSlots))
                    return [];
                const landMeta = resolveFarmLandMeta(l, false, separateVipSlots);
                const cropId = num(l.a);
                const stage = num(l.b);
                if (cropId <= 0 || stage === 0) {
                    return [{
                            landId: i + 1,
                            seedName: '空地',
                            state: '空地',
                            ripeIn: null,
                            level: 0,
                            season: '空地',
                            ...landMeta,
                        }];
                }
                const crop = this.gamedata.crop(cropId);
                const seedName = crop?.name || CROP_NAMES[String(cropId)] || `作物#${cropId}`;
                const stageText = stage === 6
                    ? '已成熟'
                    : stage === 7
                        ? '已枯萎'
                        : (crop?.stageTexts?.[stage - 1] ?? `阶段${stage}`);
                const debuffs = [];
                if (num(l.f) > 0)
                    debuffs.push('草');
                if (num(l.g) > 0)
                    debuffs.push('虫');
                if (num(l.h) === 0)
                    debuffs.push('旱');
                const seasonNo = num(l.j) + 1;
                const totalSeason = crop?.harvestNum ?? 0;
                const seasonLabel = totalSeason > 1 ? `第${seasonNo}/${totalSeason}季` : (seasonNo > 1 ? `第${seasonNo}季` : '单季');
                const stateText = debuffs.length ? `${stageText}(${debuffs.join('/')})` : stageText;
                const legacyGrowMinutes = crop?.growMinutes ?? 0;
                const plantedAt = num(l.q);
                const matureAt = ordinaryCropMaturesAt(l, crop)
                    ?? (plantedAt > 0 && legacyGrowMinutes > 0 ? plantedAt + legacyGrowMinutes * 60 : undefined);
                let ripeIn = null;
                if (stage === 6)
                    ripeIn = 0;
                else if (isGrowing(stage) && matureAt !== undefined) {
                    ripeIn = Math.max(0, matureAt - serverTimeSec);
                }
                return [{
                        landId: i + 1,
                        seedName,
                        state: stateText,
                        ripeIn,
                        level: crop?.level ?? 0,
                        season: `${seasonLabel} · ${stateText}`,
                        ...landMeta,
                    }];
            });
            this.status.farm.lands = lands;
        }
        if (Array.isArray(fl) || 'newland' in rec || 'last_t' in user) {
            const vip = workingVipLands(rec, serverTimeSec);
            const lands = this.status.farm.lands.filter((land) => land.vipSlot === undefined);
            this.status.farm.lands = lands.concat(vip?.flatMap((land, index) => {
                if (!land)
                    return [];
                const vipSlot = index + 1;
                const meta = { landId: 30 + vipSlot, vipSlot,
                    bitmap: land.bitmap === undefined ? undefined : num(land.bitmap),
                    landTier: 7, landLabel: 'VIP 土地', landColor: 'vip' };
                const cropId = num(land.cropId);
                const stage = num(land.cropStatus);
                if (cropId <= 0 || stage === 0)
                    return [{ ...meta, seedName: '空地', state: '空地', ripeIn: null }];
                const crop = this.gamedata.crop(cropId);
                const state = stage === 6 ? '已成熟' : stage === 7 ? '已枯萎' : (crop?.stageTexts?.[stage - 1] ?? `阶段${stage}`);
                const seasonNo = num(land.harvestTimes) + 1;
                const totalSeason = crop?.harvestNum ?? 0;
                const season = totalSeason > 1 ? `第${seasonNo}/${totalSeason}季` : (seasonNo > 1 ? `第${seasonNo}季` : '单季');
                const due = vipMaturesAt(land, crop);
                const ripeIn = stage === 6 ? 0 : isGrowing(stage) && due !== undefined ? Math.max(0, due - serverTimeSec) : null;
                return [{ ...meta, seedName: crop?.name || CROP_NAMES[String(cropId)] || `作物#${cropId}`, state, ripeIn,
                        level: crop?.level ?? 0, season: `${season} · ${state}` }];
            }) ?? []);
        }
    }
    parseFarmlandArray(fl, serverTimeSec, isTimeLand = true) {
        const num = (v) => {
            const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
            return Number.isFinite(n) ? n : 0;
        };
        return fl.map((item, i) => {
            const l = (item && typeof item === 'object' ? item : {});
            const landMeta = resolveFarmLandMeta(l, isTimeLand);
            const landId = num(l.landid) || i + 1;
            const cropId = num(l.a);
            const stage = num(l.b);
            const timeStage = isTimeLand ? stage : undefined;
            const crop = cropId > 0 ? this.gamedata.crop(cropId) : undefined;
            // buildTimeRow checks the raw stage strictly when crop configuration is absent.
            const panelFields = isTimeLand ? { timePanelCrop: crop ? crop.name ?? '' : l.b === 7 ? '枯萎作物' : '空地' } : {};
            const plantedAt = num(l.q);
            if (isTimeLand && stage === 7 && cropId <= 0) {
                return { landId, timeStage, ...panelFields, seedName: '枯萎作物', state: '已枯萎', ripeIn: null,
                    stageTime: plantedAt > 0 ? { at: plantedAt, elapsed: true } : undefined, ...landMeta };
            }
            if (cropId <= 0 || stage === 0) {
                return { landId, timeStage, ...panelFields, seedName: '空地', state: '空地', ripeIn: null, level: 0, season: '空地', ...landMeta };
            }
            const seedName = crop?.name || CROP_NAMES[String(cropId)] || `作物#${cropId}`;
            const stageText = stage === 6
                ? '已成熟'
                : stage === 7
                    ? '已枯萎'
                    : (crop?.stageTexts?.[stage - 1] ?? `阶段${stage}`);
            const debuffs = [];
            if (num(l.f) > 0)
                debuffs.push('草');
            if (num(l.g) > 0)
                debuffs.push('虫');
            if (num(l.h) === 0)
                debuffs.push('旱');
            const seasonNo = num(l.j) + 1;
            const totalSeason = crop?.harvestNum ?? 0;
            const seasonLabel = totalSeason > 1 ? `第${seasonNo}/${totalSeason}季` : (seasonNo > 1 ? `第${seasonNo}季` : '单季');
            const stateText = debuffs.length ? `${stageText}(${debuffs.join('/')})` : stageText;
            const plantTime = plantedAt;
            const tier = num(l.s);
            const factor = tier === 2 ? 0.9 : tier === 4 || tier === 8 ? 0.8 : 1;
            const boundary = isTimeLand && plantTime > 0 && stage < 6
                ? crop?.growthStageSeconds?.find(seconds => seconds * factor > serverTimeSec - plantTime) : undefined;
            const stageTime = isTimeLand && plantTime > 0 && (stage === 6 || stage === 7)
                ? { at: plantTime, elapsed: true } : boundary !== undefined ? { at: plantTime + Math.round(boundary * factor), elapsed: false } : undefined;
            const matureSec = crop?.matureSeconds ?? ((crop?.growMinutes ?? 0) * 60);
            let ripeIn = null;
            if (stage === 6)
                ripeIn = 0;
            else if (isGrowing(stage) && plantTime > 0 && matureSec > 0) {
                const duration = isTimeLand
                    ? timeMaturityDuration(matureSec, landMeta.bitmap, cropId === 6085 || !!crop && getsTimeLandBonus(crop)
                        || this.farmFrequency.hasLimitedTimeCrop(cropId))
                    : matureSec;
                ripeIn = Math.max(0, plantTime + duration - serverTimeSec);
            }
            return {
                landId, timeStage, stageTime, ...panelFields,
                seedName,
                state: stateText,
                ripeIn,
                level: crop?.level ?? 0,
                season: `${seasonLabel} · ${stateText}`,
                ...landMeta,
            };
        });
    }
    hydrateHiveData(data) {
        const hive = hiveRecord(data);
        const level = hiveQuantity(hive?.level);
        if (!hive || !level)
            return;
        this.lastRawHive = hive;
        const seconds = this.farmNowSec();
        const clock = this.farmEngine.hiveClock;
        const timing = desktopHiveTiming(hive, this.gamedata.hiveLevel(level), seconds, this.farmShopPrivileges().vipLevel, clock);
        const labels = { work: '采蜜中', harvest: '可收蜜', rest: '休息中', dispatch: '可派蜂', unknown: '状态待确认' };
        this.status.farm.hive = {
            level, honey: hiveQuantity(hive.honey), fwj: hiveQuantity(hive.fwj),
            freeCD: hiveQuantity(hive.freeCD), payCD: hiveQuantity(hive.payCD), status: labels[timing.phase],
            feedPaused: clock.feedPaused || undefined,
            bees: hiveBoxes(hive).map(({ id, level, evolution }) => ({ id, lv: level, evolution })),
        };
    }
    resumeHiveFeeding() {
        this.farmEngine.hiveClock.feedPaused = false;
        this.status.farm.hive.feedPaused = undefined;
    }
    hydrateEssenceData(data) {
        if (!data || typeof data !== 'object')
            return;
        const ed = data;
        const slots = parseEssenceSlots(ed.list);
        if (!slots)
            return;
        this.lastRawEssence = ed;
        const serverTime = this.session.farmNow?.() ?? this.session.now();
        const nowSec = Math.floor(serverTime / 1000);
        const boxes = slots.map(({ box, cid, finishAt }) => {
            const name = cid ? this.gamedata.crop(cid)?.name ?? CROP_NAMES[String(cid)] ?? '空闲' : '空闲';
            const state = !finishAt ? '空闲' : finishAt >= nowSec ? `提取中 · 剩${Math.ceil((finishAt - nowSec) / 60)}分` : '可收获';
            return { box, cid, name, state, readyAt: finishAt > 0 ? finishAt * 1000 : undefined };
        });
        const compose = (parseEssencePrices(ed.crop_list) ?? []).map(({ cid, price }) => {
            const name = this.gamedata.crop(cid)?.name ?? CROP_NAMES[String(cid)];
            return { cid, price, name: name ?? `未知作物 #${cid}`, unknownCrop: name === undefined,
                ...this.essenceBookStatus(cid) };
        });
        this.status.farm.essence = { ...this.status.farm.essence, serverTime, num: ranchInventoryInt32(ed.num), boxes, compose };
    }
    essenceBookStatus(cid) {
        const crop = this.gamedata.crop(cid);
        if (!crop)
            return {};
        const series = crop.seriesId && crop.seriesId > 0 ? this.gamedata.cropSeriesName?.(crop.seriesId) : undefined;
        const category = series ?? '其他';
        if (!this.essenceHistory)
            return { bookLabel: category };
        const harvests = this.essenceHistory.has(cid) ? this.essenceHistory.get(cid) ?? null : 0;
        const bookStars = seedMixBookStars(crop, harvests);
        const bookLit = harvests === null ? undefined : harvests > 0;
        const progress = bookLit === false ? '(未点亮)' : bookStars == null ? ''
            : `(${'★'.repeat(bookStars)}${'☆'.repeat(3 - bookStars)})`;
        return { bookLabel: category + progress, bookStars, bookLit };
    }
    rememberEssenceHistory(history) {
        this.essenceHistory = history;
        this.essenceHistoryReadAt = performance.now();
        for (const row of this.status.farm.essence.compose)
            Object.assign(row, this.essenceBookStatus(row.cid));
    }
    async refreshEssenceHistory() {
        if (!this.status.farm.essence.compose.length || performance.now() - this.essenceHistoryReadAt < 120_000)
            return;
        this.essenceHistoryReadAt = performance.now();
        const revision = this.ranchAuthRevision;
        const reply = await this.cgi.getAllInfo();
        if (revision !== this.ranchAuthRevision)
            return;
        if (reply.authExpired) {
            this.handleAuthExpired(reply.message);
            return;
        }
        const history = reply.ok && !essenceBlocked(reply) ? seedMixHistory(reply.data) : undefined;
        if (history)
            this.rememberEssenceHistory(history);
    }
    async seedEssenceInventory() {
        if (!this.session.loggedIn)
            return { rows: [], error: '登录农场后可查看种子背包' };
        const revision = this.ranchAuthRevision;
        const requests = [
            () => this.cgi.seedList(), () => this.cgi.callNC('NCHBHome', {}), () => this.cgi.getAllInfo(),
        ];
        const results = [];
        for (const request of requests) {
            const reply = await request();
            if (revision !== this.ranchAuthRevision)
                return { rows: [], error: '账号会话已变化' };
            if (reply.authExpired)
                this.handleAuthExpired(reply.message);
            if (!reply.ok || essenceBlocked(reply))
                return { rows: [], error: reply.message || '读取种子列表失败' };
            results.push(reply.data);
        }
        const [bag, season, book] = results;
        const history = seedMixHistory(book);
        if (history)
            this.rememberEssenceHistory(history);
        const rows = essencePickerRows(this.gamedata, bag, season, book, this.isDesktopSeedLocked);
        return rows ? { rows } : { rows: [], error: '种子库存、图鉴或节气商店状态未同步' };
    }
    async workshopRecipes(refresh = false) {
        const uid = this.session.uId;
        if (!this.session.loggedIn || !uid)
            return { rows: [], error: '登录农场后可查看加工坊秘方' };
        const revision = this.ranchAuthRevision;
        const guard = (reply) => {
            if (revision !== this.ranchAuthRevision)
                return '账号会话已变化';
            if (reply?.authExpired)
                this.handleAuthExpired(reply.message);
            if (reply?.authExpired || reply?.banUntil || reply?.freqCooldownUntil)
                return reply.message || '读取加工坊已暂停';
        };
        const home = await this.cgi.getWorkIndex(uid);
        const homeError = guard(home);
        if (homeError)
            return { rows: [], error: homeError };
        const data = workshopHomeData(home);
        const level = ranchInventoryInt32(data?.level);
        if (!data || level === undefined || level <= 0)
            return { rows: [], error: '尚未同步已开放的加工坊' };
        const owned = workshopOwned(data);
        const { stock: materials, stopped } = await readTransportFruits(this.cgi, this.gamedata);
        const cropError = guard(stopped);
        if (cropError)
            return { rows: [], error: cropError };
        // 0x679284 reads current stock. The web refresh button explicitly reloads it without selling.
        const reader = this.farmEngine.workshopStock;
        const stock = refresh || !reader.cachedRows ? await reader.read(this.cgi, false) : undefined;
        const stockError = guard(stock?.stopped);
        if (stockError)
            return { rows: [], error: stockError };
        const goods = stock ? stock.rows : reader.cachedRows;
        const products = goods && workshopQuantities(goods);
        const wallet = await this.cgi.getFarmIndex();
        const walletError = guard(wallet);
        if (walletError)
            return { rows: [], error: walletError };
        const coupon = workshopCouponBalance(experienceReply(wallet));
        const rows = workshopRecipeRows(this.gamedata.workRecipes(), level, owned, materials, products, coupon);
        return { rows, ...(!owned || !materials || !products || coupon === undefined ? { error: '秘方、库存或点券有未同步的项目' } : {}) };
    }
    async stallPurchaseFruits() {
        const unavailable = (error) => ({ rows: stallPurchaseFruitRows(this.gamedata), error });
        if (!this.session.loggedIn)
            return unavailable('登录农场后可读取果实库存');
        const revision = this.ranchAuthRevision;
        const groups = [];
        for (const buyway of [undefined, 1]) {
            const reply = await this.cgi.getUserCrop(false, buyway);
            if (revision !== this.ranchAuthRevision)
                return unavailable('账号会话已变化');
            if (reply.authExpired)
                this.handleAuthExpired(reply.message);
            const crops = experienceReply(reply)?.crop;
            if (reply.banUntil || reply.freqCooldownUntil || !Array.isArray(crops)) {
                return unavailable(reply.ok && !reply.banUntil && !reply.freqCooldownUntil ? '果实库存未同步' : reply.message || '读取果实库存失败');
            }
            groups.push(crops);
        }
        return { rows: stallPurchaseFruitRows(this.gamedata, sortedTransportFruitInventory(this.gamedata, ...groups)) };
    }
    /** 0x768831 checks expired extraction slots separately from the AutoFuse option. */
    async checkFarmEssenceClock(monotonic = performance.now()) {
        if (this.loopBusy || this.hiveTimerRequest || this.fishTimerRequest || this.farmEssenceTimerRequest || monotonic - this.lastFarmEssencePoll < 5000)
            return;
        const now = () => this.farmNowSec();
        const allowed = this.workGate();
        if (!allowed('farm') || !essenceHasDueSlot(this.lastRawEssence, now()))
            return;
        this.lastFarmEssencePoll = monotonic;
        const revision = this.ranchAuthRevision;
        const task = withAutomaticWork((domain) => domain === 'farm' && allowed('farm'), async () => {
            const stopped = await runNativeSeedEssence({
                cgi: this.cgi, gamedata: this.gamedata, options: this.farm, snapshot: this.lastRawEssence, now, timerOnly: true,
                active: () => this.session.loggedIn && revision === this.ranchAuthRevision,
                seedLocked: this.isDesktopSeedLocked,
                onHome: (data) => { if (revision === this.ranchAuthRevision)
                    this.hydrateEssenceData(data); },
                onHistory: (data) => { if (revision === this.ranchAuthRevision)
                    this.rememberEssenceHistory(data); },
                onAction: (label) => { this.noteAction(label); this.log('farm', label); },
            });
            if (stopped?.authExpired && revision === this.ranchAuthRevision)
                this.handleAuthExpired(stopped.message);
        }).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `种子精华到期收取失败：${error}`);
        });
        this.farmEssenceTimerRequest = task;
        try {
            await task;
        }
        finally {
            if (this.farmEssenceTimerRequest === task)
                this.farmEssenceTimerRequest = undefined;
        }
    }
    /** 0x722ca2–0x722cbd rereads the farm after a failed food purchase before pausing the clock. */
    async refreshMusselBalanceAfterPurchaseFailure(revision, allowed) {
        const active = () => revision === this.ranchAuthRevision && allowed();
        if (!active())
            return;
        const home = await this.readOwnFarmHome((reply) => {
            if (revision === this.ranchAuthRevision && reply.authExpired)
                this.handleAuthExpired(reply.message);
            return active() && !reply.banUntil && !reply.freqCooldownUntil && !!experienceReply(reply);
        });
        if (!home || home !== this.lastRawFarm || !active())
            return;
        const coupon = musselCouponBalance(home);
        if (coupon >= 300)
            return;
        this.musselFeedingPaused = true;
        this.log('farm', '买珍珠蚌普通食物失败（可能点券不足）');
    }
    /** 0x7683c0 processes the draw, mussel and fish feeding timers independently of regular farm work. */
    async checkFarmFishClock() {
        if (this.fishTimerRequest)
            return;
        const allowed = this.workGate();
        if (!allowed('farm'))
            return;
        const fish = this.status.farm.fish;
        if (fish.level <= 0 || fish.opened === false || fish.registered === false)
            return;
        const now = () => this.farmNowSec();
        const extras = this.farmEngine.fishExtras;
        const feeding = this.fishFeeding;
        const dueMussel = () => this.farm.autoMussels && !this.musselFeedingPaused
            && this.musselDeadline !== undefined && now() > this.musselDeadline
            && canMaintainMussel(this.lastRawFarm);
        const revision = this.ranchAuthRevision;
        const uid = this.session.uId;
        const active = () => revision === this.ranchAuthRevision && allowed('farm') && this.session.uId === uid;
        const onAction = (label) => { if (revision === this.ranchAuthRevision)
            this.userAction(label, 'farm'); };
        const feedInput = () => {
            const { fishFoodRule, useDqFish } = this.farm;
            return {
                cgi: this.cgi, game: this.gamedata, uid, qq: this.session.qq, options: { fishFoodRule, useDqFish }, fish: this.lastRawFish, now,
                currentFish: () => this.lastRawFish,
                active: () => active() && this.farm.fishFoodRule === fishFoodRule && this.farm.useDqFish === useDqFish,
                onHome: (data) => { if (active())
                    this.hydrateFishPoolData(data, now()); },
                onAction,
            };
        };
        if (!uid || (!extras.freeDrawDue(now()) && !dueMussel() && !feeding.due(feedInput())))
            return;
        const task = withAutomaticWork((domain) => domain === 'farm' && allowed('farm'), async () => {
            const draw = await extras.runDueDraw({ cgi: this.cgi, game: this.gamedata, foodName: id => feeding.foodName(id), now, onAction });
            if (revision !== this.ranchAuthRevision)
                return;
            if (draw?.authExpired) {
                this.handleAuthExpired(draw.message);
                return;
            }
            if (draw?.banUntil || draw?.freqCooldownUntil || !active())
                return;
            if (dueMussel()) {
                const deadline = this.musselDeadline;
                try {
                    const stopped = await runDesktopMussel({
                        cgi: this.cgi, uid, farmIndex: this.lastRawFarm, now, onAction, inventory: this.farmEngine.musselInventory,
                        onHome: (data) => { if (revision === this.ranchAuthRevision)
                            this.hydrateMusselData(data); },
                        onFoodPurchaseFailed: () => this.refreshMusselBalanceAfterPurchaseFailure(revision, () => allowed('farm')),
                    });
                    if (revision !== this.ranchAuthRevision)
                        return;
                    if (stopped?.authExpired) {
                        this.handleAuthExpired(stopped.message);
                        return;
                    }
                    if (stopped?.banUntil || stopped?.freqCooldownUntil)
                        return;
                }
                finally {
                    // Keep a paused deadline so a confirmed balance recovery can wake it.
                    if (revision === this.ranchAuthRevision && this.musselDeadline === deadline && !this.musselFeedingPaused) {
                        this.musselDeadline = undefined;
                    }
                }
            }
            if (!active())
                return;
            const fed = await feeding.run(feedInput());
            if (fed?.authExpired && revision === this.ranchAuthRevision)
                this.handleAuthExpired(fed.message);
        }).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `鱼塘定时任务失败：${error}`);
        });
        this.fishTimerRequest = task;
        try {
            await task;
        }
        finally {
            if (this.fishTimerRequest === task)
                this.fishTimerRequest = undefined;
        }
    }
    /** The 100 ms desktop farm worker checks the cached hive at 0x7686b2. */
    async checkFarmHiveClock() {
        if (this.hiveTimerRequest)
            return;
        const allowed = this.workGate();
        if (!allowed('farm') || !this.lastRawHive)
            return;
        const day = experienceDay(this.farmNowSec());
        if (day !== this.hiveClockDay) {
            if (this.hiveClockDay)
                this.resumeHiveFeeding();
            this.hiveClockDay = day;
        }
        const revision = this.ranchAuthRevision;
        const active = () => revision === this.ranchAuthRevision && this.session.loggedIn;
        const options = this.farm;
        const input = {
            cgi: this.cgi, gamedata: this.gamedata, options, farmIndex: this.lastRawFarm, snapshot: this.lastRawHive,
            currentSnapshot: () => active() ? this.lastRawHive : null,
            now: () => this.farmNowSec(), clock: this.farmEngine.hiveClock, active, canWrite: () => this.farm === options && allowed('farm'),
            onHome: (data) => this.hydrateHiveData(data),
            refreshFarmWallet: () => this.refreshHiveWallet(active),
            onAction: (label) => this.userAction(label, 'farm'),
        };
        if (!desktopHiveDue(input))
            return;
        const task = withAutomaticWork((domain) => domain === 'farm' && active() && allowed('farm'), async () => {
            const reply = await runDesktopHive(input);
            if (!active())
                return;
            if (reply?.authExpired)
                this.handleAuthExpired(reply.message);
            else
                this.status.farm.hive.feedPaused = input.clock.feedPaused || undefined;
        }).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `蜂巢定时任务失败：${error}`);
        });
        this.hiveTimerRequest = task;
        try {
            await task;
        }
        finally {
            if (this.hiveTimerRequest === task)
                this.hiveTimerRequest = undefined;
        }
    }
    /** At 0x70d90a, the insufficient-coupon branch calls GetMyFarm without its full refresh flag. */
    async refreshHiveWallet(active) {
        if (!active())
            return;
        await this.readOwnFarmHome((reply) => {
            if (!active())
                return false;
            if (reply.authExpired)
                this.handleAuthExpired(reply.message);
            return !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil;
        });
    }
    withWishTree(action) {
        const task = this.wishQueue.then(action);
        this.wishQueue = task.then(() => { }, () => { });
        return task;
    }
    async runDesktopWishList(revision) {
        const uId = this.session.uId;
        const active = () => revision === this.ranchAuthRevision && this.session.loggedIn && this.session.uId === uId
            && !this.farm.noWish && !this.global.safeMode;
        const list = this.friendListsProvider?.()?.bless;
        if (!uId || !Array.isArray(list) || !list.length || !active())
            return true;
        const check = (domain) => domain === 'farm' && active();
        try {
            return await withAutomaticWork(check, () => this.withWishTree(() => this.farmEngine.blessDesktopWishList({
                uId, qq: this.session.qq, cgi: this.cgi, nowSec: () => this.farmNowSec(),
                log: (channel, message) => this.log(channel, message),
                noteAction: (label) => this.noteAction(label),
                onAuthExpired: (message) => { if (active())
                    this.handleAuthExpired(message); },
            }, list, active)));
        }
        catch (error) {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `许愿树祝福名单执行失败：${error}`);
            return revision === this.ranchAuthRevision && this.session.loggedIn;
        }
    }
    /** The native farm timer checks star and self-blessing deadlines independently of the wish round. */
    async checkFarmWishClock() {
        const allowed = this.workGate();
        const revision = this.ranchAuthRevision;
        const active = () => this.session.loggedIn && revision === this.ranchAuthRevision && allowed('farm');
        if (!active() || !this.session.uId || !this.lastRawWish || this.wishTimerRequest)
            return;
        const input = () => ({
            cgi: this.cgi, uId: this.session.uId, qq: this.session.qq, options: this.farm,
            snapshot: this.lastRawWish, clock: this.wishClock, farmUser: this.lastRawFarm?.user,
            now: () => this.farmNowSec(), eventActive: (now) => this.gamedata.wishStarEventActive(now),
            check: (reply) => {
                if (!active())
                    return false;
                if (reply.authExpired)
                    this.handleAuthExpired(reply.message);
                return !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil;
            },
            onHome: (data) => { if (active())
                this.hydrateWishHome(data); },
            noteAction: (label) => { if (active())
                this.noteAction(label); },
            log: (message) => this.log('farm', message),
        });
        if (!desktopWishClockDue(input()))
            return;
        const task = withAutomaticWork((domain) => domain === 'farm' && active(), () => this.withWishTree(async () => {
            if (active())
                await runDesktopWishClock(input());
        })).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `许愿树定时任务失败：${error}`);
        });
        this.wishTimerRequest = task;
        try {
            await task;
        }
        finally {
            if (this.wishTimerRequest === task)
                this.wishTimerRequest = undefined;
        }
    }
    hydrateStallData(data, npcPending = this.lastStallNpcPending) {
        this.lastRawStall = data;
        this.lastStallNpcPending = npcPending;
        const level = experienceInteger(data.level) ?? 0;
        const shelves = data.shelf.flatMap((row, i) => {
            if (!row || typeof row !== 'object')
                return [];
            const info = row.saleInfo;
            const state = experienceInteger(row.status);
            const item = (state === 1 || state === 2 || state === 3) ? experienceInteger(info?.saleItemid) : 0;
            const price = Number(info?.salePerPrice ?? 0);
            const shelfLevel = experienceInteger(row.level);
            const showTime = experienceInteger(row.showTime);
            const adTime = experienceInteger(row.advsTime);
            const showReadyAt = shelfLevel !== undefined && showTime !== undefined && showTime > 0 ? showTime + stallListingWait(shelfLevel) : undefined;
            const adReadyAt = shelfLevel !== undefined && adTime !== undefined && adTime > 0 ? adTime + stallAdvertisingWait(shelfLevel) : undefined;
            return [{
                    idx: i + 1, itemId: item || undefined, level: shelfLevel, quality: experienceInteger(row.quality),
                    showReadyAt, adReadyAt, adUntil: adTime !== undefined && adTime > 0 ? adTime + 7200 : undefined,
                    name: item ? this.gamedata.crop(item)?.name || CROP_NAMES[String(item)] || `物品#${item}` : '空货架',
                    num: item ? experienceInteger(info?.saleItemNum) ?? 0 : 0,
                    price: item && Number.isFinite(price) ? price : 0,
                    status: state === 0 ? '空闲' : state === 1 ? '在售' : state === 2 ? '待收款' : '暂不可用',
                }];
        });
        this.status.farm.xiaotan = {
            level, npcLevel: experienceInteger(data.npclevel) ?? 0, exp: experienceInteger(data.exp),
            expTarget: this.gamedata.stallExperienceTarget(level), shelves,
        };
    }
    checkStallReply(reply, revision) {
        if (!this.session.loggedIn || revision !== this.ranchAuthRevision)
            return false;
        if (reply.authExpired)
            this.handleAuthExpired(reply.message);
        return !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil;
    }
    markStallShelfUnavailable(shelf) {
        const home = this.lastRawStall;
        if (!home || !Array.isArray(home.shelf))
            return;
        const row = home.shelf[shelf];
        if (!row || typeof row !== 'object')
            return;
        const shelves = [...home.shelf];
        shelves[shelf] = { ...row, status: 3 };
        this.hydrateStallData({ ...home, shelf: shelves });
    }
    async maintainStallHome(revision, mayMaintain, npcPending = new Set()) {
        if (!this.session.loggedIn || revision !== this.ranchAuthRevision)
            return false;
        const options = this.farm;
        const home = await prepareStall({
            cgi: this.cgi, gamedata: this.gamedata, options, qq: this.session.qq,
            farmCoupon: () => {
                const wallet = this.status.farm.wallet;
                return ranchOptionalInt64(wallet?.couponExact ?? wallet?.coupon);
            },
            now: () => this.farmNowSec(), mayMaintain: () => this.farm === options && mayMaintain(), npcPending,
            check: (reply) => this.checkStallReply(reply, revision),
            log: (message) => this.log('farm', message),
            onHome: (data) => this.hydrateStallData(data, npcPending),
        });
        if (home)
            void this.queueStallScan('friends', home, revision);
        return home;
    }
    refreshStallHome(revision) {
        const allowed = this.workGate();
        return this.farmEngine.withStall(() => this.maintainStallHome(revision, () => allowed('farm')));
    }
    queueStallScan(source, home, revision) {
        const { qq, uId } = this.session;
        const option = source === 'friends' ? 'buyFromFri' : 'buyFromAd';
        if (!uId || !this.farm?.[option] || !this.canWork('farm'))
            return;
        const allowed = this.workGate();
        const options = this.farm;
        const mayScan = () => this.ranchAuthRevision === revision && allowed('farm') && this.farm === options && options[option];
        const input = {
            cgi: this.cgi, gamedata: this.gamedata, options, selfUid: uId, selfQq: qq,
            ownStall: home, now: () => this.farmNowSec(),
            currentOwnStall: () => mayScan() ? this.lastRawStall : null,
            currentFriends: () => this.farmEngine.currentFarmFriends(uId),
            currentDemand: () => {
                const home = this.farmEngine.orderDemand.home;
                const rows = (home ? transportHomeData(home) : this.transportOrderHome)?.info;
                const products = this.farmEngine.workshopStock.cachedRows;
                return {
                    orderRows: Array.isArray(rows) ? rows : undefined,
                    products: products ? workshopQuantities(products) : this.transportOrderStock.products,
                    workshopAccess: this.status.farm.work,
                    owned: this.learnedWorkshopRecipes,
                    farmLevel: this.status.farm.level,
                    coupons: this.status.farm.wallet?.coupon,
                };
            },
            check: (reply) => {
                if (this.ranchAuthRevision !== revision)
                    return false;
                if (reply.authExpired)
                    this.handleAuthExpired(reply.message);
                return mayScan() && !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil;
            },
            log: (message) => this.log('farm', message),
            onOwnStall: (latest) => { if (Array.isArray(latest.shelf))
                this.hydrateStallData(latest); },
            onPurchase: (party) => {
                if (!this.lastRawStall || this.ranchAuthRevision !== revision)
                    return;
                this.farmEngine.stallSales.wakeStock();
                const field = party === 'friend' ? 'buyFriendTimes' : 'buyStrangerTimes';
                const used = experienceInteger(this.lastRawStall[field]);
                if (used !== undefined && used >= 0)
                    this.lastRawStall = { ...this.lastRawStall, [field]: used + 1 };
            },
            refreshHome: () => this.refreshStallHome(revision),
        };
        if (!mayScan() || !this.farmEngine.stallPurchases.due(input, source))
            return;
        return withAutomaticWork((domain) => domain === 'farm' && mayScan(), async () => {
            await this.farmEngine.stallPurchases.run(input, source);
        }).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `${source === 'friends' ? '好友' : '广告'}小摊扫描失败：${error}`);
        });
    }
    /** 0x768906 checks the cached shelves before 0x768923 enqueues the advertising scan. */
    async checkFarmStalls() {
        if (this.stallSaleRequest)
            return;
        await this.checkFarmStallSales();
        await this.checkFarmStallAds();
    }
    async checkFarmStallSales() {
        const allowed = this.workGate();
        const revision = this.ranchAuthRevision;
        const maySell = () => revision === this.ranchAuthRevision && allowed('farm');
        if (!maySell() || !this.lastRawStall)
            return;
        const input = {
            cgi: this.cgi, gamedata: this.gamedata, options: this.farm, now: () => this.farmNowSec(),
            check: (reply) => this.checkStallReply(reply, revision) && maySell(),
            log: (message) => this.log('farm', message),
        };
        const sales = this.farmEngine.stallSales;
        if (!sales.due({ ...input, home: this.lastRawStall }))
            return;
        const task = withAutomaticWork((domain) => domain === 'farm' && maySell(), () => this.farmEngine.withStall(async () => {
            const home = this.lastRawStall;
            if (!maySell() || !home)
                return;
            const preparedNpc = new Set(this.lastStallNpcPending);
            let needsHome = false;
            let missingHome = false;
            const refreshHome = async () => {
                const latest = await this.maintainStallHome(revision, maySell, preparedNpc);
                missingHome = !latest;
                needsHome = false;
                return latest;
            };
            try {
                const keep = await sales.run({ ...input, options: this.farm, home, preparedNpc, refreshHome,
                    noteWrite: () => { needsHome = true; }, onShelfUnavailable: (shelf) => this.markStallShelfUnavailable(shelf) });
                if (keep && needsHome && maySell())
                    await refreshHome();
            }
            finally {
                if ((needsHome || missingHome) && revision === this.ranchAuthRevision)
                    this.lastRawStall = null;
            }
        })).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `小摊出售检查失败：${error}`);
        });
        this.stallSaleRequest = task;
        try {
            await task;
        }
        finally {
            if (this.stallSaleRequest === task)
                this.stallSaleRequest = undefined;
        }
    }
    async checkFarmStallAds() {
        if (this.stallAdRequest || !this.lastRawStall)
            return;
        const task = this.queueStallScan('ads', this.lastRawStall, this.ranchAuthRevision);
        if (!task)
            return;
        this.stallAdRequest = task;
        try {
            await task;
        }
        finally {
            if (this.stallAdRequest === task)
                this.stallAdRequest = undefined;
        }
    }
    withDeepSea(action) {
        const task = this.deepSeaQueue.then(action);
        this.deepSeaQueue = task.then(() => { }, () => { });
        return task;
    }
    publishDeepSeaFleet(home) {
        const view = this.status.farm.deepSea;
        view.oil = experienceInteger(home.oil) ?? 0;
        view.submarines = deepSeaFleetSnapshot(home);
    }
    async refreshDeepSeaHome(revision, allowWork, readOrders = false) {
        const sameSession = () => this.session.loggedIn && this.ranchAuthRevision === revision;
        const active = () => this.farm.qtAuto && sameSession() && allowWork();
        const check = (reply) => {
            if (!sameSession())
                return false;
            if (reply.authExpired)
                this.handleAuthExpired(reply.message);
            return !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil;
        };
        if (!sameSession())
            return;
        const loadHome = () => syncDesktopDeepSea({
            cgi: this.cgi, qq: this.session.qq, vip: farmShopPrivileges(this.lastRawFarm, this.farmNowSec()).vipLevel,
            allowDraw: active,
            paidRequested: () => this.deepSeaPaidRequested && this.farm.qtAutoGo && this.farm.qtAutoOil && sameSession(),
            clearPaidRequest: () => { if (sameSession())
                this.deepSeaPaidRequested = false; },
            recordFuel: (amount) => {
                // 0x758a25 clears the account's collected fuel when the farm day changes.
                const day = experienceDay(this.farmNowSec());
                const prior = this.deepSeaFuelTotal;
                const total = (prior?.day === day ? prior.amount : 0) + amount;
                this.deepSeaFuelTotal = { day, amount: total };
                return total;
            },
            check,
            log: (message) => this.log('farm', message),
            onHome: (home) => {
                if (!sameSession())
                    return;
                this.lastDeepSeaHome = home;
                this.lastDeepSeaOreStock = home;
                if (this.lastDeepSeaOrders)
                    this.syncDeepSeaOreStock(home);
                const view = this.status.farm.deepSea;
                view.viewRevision = (view.viewRevision ?? 0) + 1;
                view.level = experienceInteger(home.level) ?? 0;
                view.exp = experienceInteger(home.exp) ?? 0;
                view.expTarget = deepSeaExperienceTarget(view.level);
                view.coin = experienceInteger(home.coin) ?? 0;
                view.unlockArea = Math.max(1, experienceInteger(home.unlockArea) ?? 0);
                this.publishDeepSeaFleet(home);
            },
        });
        const home = await unlockDesktopDeepSea({
            cgi: this.cgi, loadHome, check,
            options: () => active() ? this.farm : undefined,
            orderSlots: () => this.lastDeepSeaOrders?.slots,
            log: (message) => this.log('farm', message),
        }, await loadHome());
        if (readOrders || (home && active() && this.farm.qtAutoOrder))
            await this.readDeepSeaOrderHome(revision);
        if (!home || !active())
            return home;
        await exchangeDesktopDeepSeaShop({
            cgi: this.cgi, balance: experienceInteger(home.coin) ?? 0, check,
            options: () => active() ? (this.farm.qtExchangeItems ?? []) : [],
            onPurchase: (coin, result) => {
                this.status.farm.deepSea.coin = coin;
                if (this.lastDeepSeaHome)
                    this.lastDeepSeaHome = { ...this.lastDeepSeaHome, coin };
                this.syncDeepSeaOreStock(result);
            },
            log: (message) => this.log('farm', message),
        });
        return this.lastDeepSeaHome;
    }
    /** 0x768a24 checks the fleet and performs any home read before 0x768a40 checks orders. */
    async checkDeepSeaClock() {
        if (this.deepSeaArrivalRequest || this.deepSeaOrderRequest)
            return;
        await this.checkDeepSeaWork();
        await this.checkDeepSeaOrders();
    }
    async checkDeepSeaWork() {
        const allowed = this.workGate();
        const revision = this.ranchAuthRevision;
        const active = () => this.farm.qtAuto && revision === this.ranchAuthRevision && allowed('farm');
        const markFuelShortage = (home) => {
            if (this.farm.qtAutoOil && (experienceInteger(home.vt1580) ?? 0) > 0) {
                this.deepSeaPaidRequested = true;
            }
        };
        const stopped = (reply) => {
            if (revision !== this.ranchAuthRevision)
                return true;
            if (reply.authExpired)
                this.handleAuthExpired(reply.message);
            return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
        };
        const reload = () => this.refreshDeepSeaHome(revision, active);
        const isDue = ({ index, action, stamp }, now) => {
            if (stamp > now)
                return false;
            const attempt = this.deepSeaAttempts.get(index);
            return !attempt || attempt.action !== action || attempt.stamp !== stamp || now >= attempt.until;
        };
        const inspectDispatch = () => {
            if (!this.farm.qtAutoGo || !this.farm.qtAutoOil)
                this.deepSeaPaidRequested = false;
            const home = this.lastDeepSeaHome;
            if (!this.farm.qtAutoGo || !home || (experienceInteger(home.stamp) ?? 0) <= 0)
                return;
            const now = this.farmNowSec();
            const awaitingDeparture = Array.isArray(home.vSubmarine) && home.vSubmarine.some((row) => {
                const attempt = this.deepSeaAttempts.get(experienceInteger(row?.index) ?? -1);
                return experienceInteger(row?.status) === 0 && attempt?.action === 'NCQTGo' && now < attempt.until;
            });
            if (awaitingDeparture)
                return;
            const ores = this.gamedata.deepSeaOres();
            const next = nextDeepSeaDeparture(home, ores, this.farm);
            if (next.needsFuel)
                markFuelShortage(home);
            if (next.departure)
                return { home, ores };
        };
        const inspectUpgrade = () => this.lastDeepSeaHome && this.farmNowSec() >= (this.deepSeaUpgradeRetryAt ?? 0)
            ? planDeepSeaUpgrade(this.lastDeepSeaHome, this.farm) : undefined;
        if (!active() || this.deepSeaArrivalRequest)
            return;
        const tick = this.farmNowSec();
        if (!inspectUpgrade() && !inspectDispatch() && !this.deepSeaPaidRequested
            && !timedDeepSeaArrivals(this.lastDeepSeaHome).some((arrival) => isDue(arrival, tick)))
            return;
        const task = withAutomaticWork((domain) => domain === 'farm' && active(), () => this.withDeepSea(async () => {
            if (!active())
                return;
            const upgrade = inspectUpgrade();
            if (upgrade) {
                const upgrading = () => active() && this.farm.qtAutoLevelUpDeep
                    && experienceInteger(this.farm.qtAutoLevelUpNumb) === upgrade.index
                    && experienceInteger(this.farm.qtAutoLevelUpToDeep) === upgrade.target;
                const result = await withAutomaticWork((domain) => domain === 'farm' && upgrading(), () => upgradeDesktopDeepSea({
                    cgi: this.cgi, active: upgrading,
                    check: (reply) => !stopped(reply),
                    log: (message) => this.log('farm', message),
                }, upgrade));
                if (revision !== this.ranchAuthRevision || !this.lastDeepSeaHome)
                    return;
                const home = this.lastDeepSeaHome;
                const fleet = home.vSubmarine.map((row, position) => position + 1 === upgrade.slot ? { ...row, high: result.high, extra: result.extra } : row);
                const updated = { ...home, vSubmarine: fleet };
                for (const part of result.parts)
                    updated[`vt${1570 + part.id}`] = part.count;
                this.lastDeepSeaHome = updated;
                this.publishDeepSeaFleet(updated);
                if (result.stock)
                    this.syncDeepSeaOreStock(result.stock);
                if (result.next === 'stopped')
                    return;
                if (result.next === 'unconfirmed')
                    this.deepSeaUpgradeRetryAt = this.farmNowSec() + 5;
                if (result.next !== 'continue') {
                    if (active())
                        await reload();
                    return;
                }
            }
            let needsHome = false;
            const dispatch = inspectDispatch();
            if (dispatch) {
                const result = await dispatchDesktopDeepSea({
                    cgi: this.cgi,
                    options: () => active() ? this.farm : undefined,
                    check: (reply) => !stopped(reply) && active(),
                    readHome: reload,
                    onFleet: (reserved) => {
                        const current = this.lastDeepSeaHome;
                        if (!current)
                            return;
                        const home = { ...current, oil: reserved.oil, vSubmarine: reserved.vSubmarine };
                        this.lastDeepSeaHome = home;
                        this.publishDeepSeaFleet(home);
                    },
                    onUnconfirmed: (index) => this.deepSeaAttempts.set(index, {
                        action: 'NCQTGo', stamp: 0, until: this.farmNowSec() + 5,
                    }),
                    onStock: (stock) => this.syncDeepSeaOreStock(stock),
                    onFuelShortage: markFuelShortage,
                    log: (message) => this.log('farm', message),
                }, dispatch.home, dispatch.ores);
                needsHome = result.needsHome;
                if (result.stopped) {
                    if ((needsHome || this.deepSeaPaidRequested) && active())
                        await reload();
                    return;
                }
            }
            for (const arrival of timedDeepSeaArrivals(this.lastDeepSeaHome)) {
                if (!active())
                    return;
                // 0x73bfe3 and 0x73c040 read the current farm time separately for each boat.
                if (!isDue(arrival, this.farmNowSec()))
                    continue;
                const { action, index, stamp } = arrival;
                const reply = await this.cgi.callNC(action, { index });
                if (stopped(reply) || !active())
                    return;
                needsHome = true;
                const data = deepSeaReplyData(reply);
                if (!data) {
                    this.deepSeaAttempts.set(index, { action, stamp, until: this.farmNowSec() + 5 });
                    continue;
                }
                if (ranchTextIsZero(data.ecode)) {
                    this.syncDeepSeaOreStock(data);
                    const goods = action === 'NCQTHarvest' && Array.isArray(data.pkg) ? data.pkg.flatMap((row) => {
                        const id = experienceInteger(row?.id);
                        const quantity = experienceInteger(row?.num);
                        if (id === undefined || quantity === undefined || quantity <= 0)
                            return [];
                        return [`${this.gamedata.stone(id)?.name ?? `物品#${id}`}×${quantity}`];
                    }).join('、') : '';
                    this.log('farm', `深海潜艇 #${index} ${action === 'NCQTCallBack' ? '返航' : '结算'}成功${goods ? `，获得 ${goods}` : ''}`);
                }
                else if (ranchInventoryInt64(data.ecode) === -10n && this.lastDeepSeaHome) {
                    // 0x73c38d and 0x73c7fc clear only the cached time for this boat.
                    const home = this.lastDeepSeaHome;
                    this.lastDeepSeaHome = { ...home, vSubmarine: home.vSubmarine.map((row) => experienceInteger(row?.index) === index ? { ...row, stamp: 0 } : row) };
                    const view = this.status.farm.deepSea.submarines?.find((row) => row.index === index);
                    if (view)
                        view.readyAt = undefined;
                }
            }
            // 0x73c095 also asks the timer for a homepage read when the patrol sets the paid-fuel flag.
            if ((needsHome || this.deepSeaPaidRequested) && active())
                await reload();
        })).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `深海探险计时任务失败：${error}`);
        });
        this.deepSeaArrivalRequest = task;
        try {
            await task;
        }
        finally {
            if (this.deepSeaArrivalRequest === task)
                this.deepSeaArrivalRequest = undefined;
        }
    }
    syncDeepSeaOreStock(stock) {
        this.lastDeepSeaOreStock = stock;
        if (this.lastDeepSeaOrders) {
            this.lastDeepSeaOrders.stock = stock;
            this.status.farm.deepSea.orders = this.lastDeepSeaOrders.rows.map(({ idx, coin, exp, needs, status, stamp }) => ({
                idx, coin, exp,
                status: status === 0 ? '待提交' : status === 1 ? '冷却中' : '未知',
                needs: needs?.map(({ id, num }) => `${this.gamedata.stone(id)?.name ?? `矿石#${id}`}×${num}`).join(' + '),
                readyAt: status === 1 && stamp !== undefined && stamp >= 0 ? stamp : undefined,
                affordable: status === 0 && needs ? canCoverDeepSeaOrder(needs, stock) : undefined,
            }));
        }
        if (this.lastDeepSeaHome && this.lastDeepSeaHome !== stock) {
            const home = { ...this.lastDeepSeaHome };
            for (const { id } of this.gamedata.deepSeaOres()) {
                const field = `vt${id}`;
                home[field] = stock[field] ?? 0;
            }
            this.lastDeepSeaHome = home;
        }
    }
    deepSeaStorageRows() {
        const stock = this.lastDeepSeaOreStock;
        // The FormShow message handler (0x688ac8) builds the entire catalogue from memory.
        return this.gamedata.deepSeaOres().map(({ id, minDepth, areas }) => {
            const meta = this.gamedata.stone(id);
            return {
                id, name: meta?.name ?? `矿石#${id}`, num: Math.max(0, experienceInteger(stock?.[`vt${id}`]) ?? 0),
                price: 0, level: 0, state: '矿石', depth: String(minDepth),
                area: areas.length ? `${'   '.repeat(areas[0])}${areas.join(' ')} ` : '', desc: meta?.desc,
            };
        });
    }
    refreshDeepSeaStorage() {
        const revision = this.ranchAuthRevision;
        return this.withDeepSea(async () => {
            if (!this.session.loggedIn || revision !== this.ranchAuthRevision)
                return { items: [], error: '农场会话未就绪' };
            // ReFreshStoneBtnClick (0x689374) calls the guarded order reader, then rebuilds the list.
            const error = this.farm.qtAutoOrder ? await this.readDeepSeaOrderHome(revision) : undefined;
            if (!this.session.loggedIn || revision !== this.ranchAuthRevision)
                return { items: [], error: '农场会话已变更' };
            return { items: this.deepSeaStorageRows(), error };
        });
    }
    async readDeepSeaOrderHome(revision) {
        const sameSession = () => this.session.loggedIn && revision === this.ranchAuthRevision;
        if (!sameSession())
            return '农场会话已变更';
        const reply = await this.cgi.getDeepSeaOrders().catch((error) => {
            if (error instanceof AutomaticWorkSuspended)
                throw error;
            return null;
        });
        if (!sameSession())
            return '农场会话已变更';
        if (reply?.authExpired)
            this.handleAuthExpired(reply.message);
        if (reply?.authExpired || reply?.banUntil || reply?.freqCooldownUntil)
            return reply.message;
        const stock = reply && deepSeaReplyData(reply);
        const rows = stock && ranchTextIsZero(stock.ecode) ? readDeepSeaOrders(stock) : undefined;
        if (!rows || !stock) {
            if (!this.lastDeepSeaOrders)
                this.deepSeaOrderRetryAt = this.farmNowSec() + 5;
            return `读取深海订单失败：${reply?.ok ? '响应缺少有效订单列表' : reply?.message || '未取得响应'}`;
        }
        this.lastDeepSeaOrders = { rows, stock, slots: stock.order.length };
        const view = this.status.farm.deepSea;
        view.viewRevision = (view.viewRevision ?? 0) + 1;
        this.syncDeepSeaOreStock(stock);
        this.deepSeaOrderRetryAt = 0;
    }
    refreshDeepSeaOrder(id) {
        const revision = this.ranchAuthRevision;
        const selected = this.lastDeepSeaOrders?.rows.find((row) => row.idx === id);
        return this.withDeepSea(async () => {
            if (!this.session.loggedIn || revision !== this.ranchAuthRevision)
                return { ok: false, message: '农场会话已变更' };
            if (!selected || !this.lastDeepSeaOrders?.rows.includes(selected)) {
                return { ok: false, message: '深海订单列表已变更，请重新选择' };
            }
            const reply = await this.cgi.callNC('NCQTOrderRefresh', { id }).catch(() => null);
            if (!this.session.loggedIn || revision !== this.ranchAuthRevision)
                return { ok: false, message: '农场会话已变更' };
            if (reply?.authExpired)
                this.handleAuthExpired(reply.message);
            if (reply?.authExpired || reply?.banUntil || reply?.freqCooldownUntil)
                return { ok: false, message: reply.message };
            const result = reply && deepSeaReplyData(reply);
            const ok = !!result && ranchTextIsZero(result.ecode);
            const message = ok ? `深海订单 #${id} 已刷新`
                : reply?.message && reply.message !== 'ok' ? reply.message : `深海订单 #${id} 刷新结果未确认`;
            this.log('farm', message);
            if (ok)
                this.syncDeepSeaOreStock(result);
            const error = await this.readDeepSeaOrderHome(revision);
            if (error)
                this.log('farm', error);
            return { ok, message: error ? `${message}。${error}` : message };
        });
    }
    async checkDeepSeaOrders() {
        const allowed = this.workGate();
        const revision = this.ranchAuthRevision;
        const active = () => this.farm.qtAuto && this.farm.qtAutoOrder && revision === this.ranchAuthRevision && allowed('farm');
        const plan = (home, stock, rows) => planDeepSeaOrders(home, stock, rows, this.gamedata.deepSeaOres(), this.farm, this.farmNowSec());
        const snapshot = this.lastDeepSeaOrders;
        const home = this.lastDeepSeaHome;
        if (!active() || !home || this.deepSeaOrderRequest || this.farmNowSec() < this.deepSeaOrderRetryAt)
            return;
        if (snapshot) {
            const pending = plan(home, snapshot.stock, snapshot.rows);
            if (!pending.due && !pending.actions.length)
                return;
        }
        const task = withAutomaticWork((domain) => domain === 'farm' && active(), () => this.withDeepSea(async () => {
            if (!active() || !this.lastDeepSeaHome)
                return;
            const current = this.lastDeepSeaOrders;
            let readBack = !current;
            if (current) {
                for (const row of current.rows) {
                    if (!active() || !this.lastDeepSeaHome)
                        return;
                    const pending = plan(this.lastDeepSeaHome, current.stock, [row]);
                    readBack ||= pending.due;
                    const operation = pending.actions[0];
                    if (!operation)
                        continue;
                    const { action, idx } = operation;
                    readBack = true;
                    const reply = await this.cgi.callNC(action, { id: idx });
                    if (revision !== this.ranchAuthRevision)
                        return;
                    if (reply.authExpired) {
                        this.handleAuthExpired(reply.message);
                        return;
                    }
                    if (reply.banUntil || reply.freqCooldownUntil || !active())
                        return;
                    const result = deepSeaReplyData(reply);
                    if (!result) {
                        this.deepSeaOrderRetryAt = this.farmNowSec() + 5;
                        continue;
                    }
                    if (!ranchTextIsZero(result.ecode))
                        continue;
                    this.syncDeepSeaOreStock(result);
                    if (action === 'NCQTOrderCommit') {
                        const addedCoin = experienceInteger(result.addCoin) ?? 0;
                        const addedExp = experienceInteger(result.addExp) ?? 0;
                        const latestHome = this.lastDeepSeaHome;
                        if (latestHome) {
                            const coin = (experienceInteger(latestHome.coin) ?? 0) + addedCoin;
                            const exp = (experienceInteger(latestHome.exp) ?? 0) + addedExp;
                            this.lastDeepSeaHome = { ...latestHome, coin, exp };
                            this.status.farm.deepSea.coin = coin;
                            this.status.farm.deepSea.exp = exp;
                        }
                        this.log('farm', `深海订单 #${idx} 已提交（深海金币 +${addedCoin}，经验 +${addedExp}）`);
                    }
                    else {
                        this.log('farm', `深海订单 #${idx} 已刷新`);
                    }
                }
            }
            if (readBack && active()) {
                const error = await this.readDeepSeaOrderHome(revision);
                if (error)
                    this.log('farm', error);
            }
        })).catch((error) => {
            if (!(error instanceof AutomaticWorkSuspended))
                this.log('farm', `深海订单计时任务失败：${error}`);
        });
        this.deepSeaOrderRequest = task;
        try {
            await task;
        }
        finally {
            if (this.deepSeaOrderRequest === task)
                this.deepSeaOrderRequest = undefined;
        }
    }
    async readTransportOrderStock(rows, reuseFruits = false) {
        const items = rows.flatMap(row => transportMenuOrder(row)?.items ?? []);
        const stock = { ...this.transportOrderStock };
        if (items.some(({ type }) => type === 5)) {
            const cached = reuseFruits ? this.cgi.cachedCropWarehouse?.() : undefined;
            if (cached)
                stock.fruits = sortedTransportFruitInventory(this.gamedata, ...cached);
            else {
                const read = await readTransportFruits(this.cgi, this.gamedata);
                stock.fruits = read.stock;
                if (read.stopped)
                    return { stock, stopped: read.stopped };
            }
        }
        if (items.some(({ type }) => type === 81)) {
            const read = await this.farmEngine.workshopStock.read(this.cgi, false);
            stock.products = read.rows && !read.uncertain ? workshopQuantities(read.rows) : undefined;
            if (read.stopped)
                return { stock, stopped: read.stopped };
        }
        return { stock };
    }
    executeTransportOrderMenu(label, index, expected) {
        const fail = (message) => ({ ok: false, message });
        if (!this.session.loggedIn)
            return Promise.resolve(fail('请先登录农场'));
        const revision = this.ranchAuthRevision;
        const uid = this.session.uId;
        const active = () => revision === this.ranchAuthRevision && this.session.loggedIn && this.session.uId === uid;
        const readHome = async () => {
            const reply = await this.farmEngine.orderDemand.read(this.cgi).catch(() => null);
            if (active() && reply?.authExpired)
                this.handleAuthExpired(reply.message);
            if (!active() || !reply || transportReadStopped(reply))
                return { error: reply?.message || '读取运输机订单失败' };
            const data = transportHomeData(reply);
            if (!data || !Array.isArray(data.info) || !this.hydrateTransportOrders(data)) {
                return { error: reply.message && reply.message !== 'ok' ? reply.message : '响应缺少订单列表' };
            }
            return { data, rows: data.info };
        };
        return this.farmEngine.withTransportOrders(() => withAutomaticWork(domain => domain === 'farm' && active(), async () => {
            if (!active())
                return fail('账号会话已变化');
            const displayed = this.status.farm.orders.find(order => order.idx === index);
            if (expected !== undefined && displayed && displayed.signature !== expected)
                return fail('订单已变化，请重新选择');
            const home = await readHome();
            if (!home.data)
                return fail(home.error ?? '读取运输机订单失败');
            const order = transportMenuOrder(home.rows[index - 1]);
            if (!order || (expected !== undefined && order.signature !== expected))
                return fail('订单已变化，请重新选择');
            const { readyAt, refreshAt } = order;
            const now = this.farmNowSec();
            if (readyAt === undefined || (label !== '提交订单' && refreshAt === undefined))
                return fail('订单冷却时间未确认');
            const deadline = Math.max(readyAt, refreshAt ?? readyAt);
            const cards = transportRefreshCards(home.data);
            const count = label === '使用刷新卡' && cards ? transportCardCount(deadline - now, cards.free, cards.paid, true) : 0;
            if (label === '提交订单' && now < readyAt)
                return fail('订单尚未到提交时间');
            if (label === '刷新订单' && now <= deadline)
                return fail('订单尚未到刷新时间');
            if (label === '使用刷新卡' && !count)
                return fail(deadline <= now ? '订单已结束冷却' : '没有可用的运输机刷新卡');
            if (label === '提交订单') {
                const inventory = await this.readTransportOrderStock([order.row]);
                if (active() && inventory.stopped?.authExpired)
                    this.handleAuthExpired(inventory.stopped.message);
                if (!active() || inventory.stopped)
                    return fail(inventory.stopped?.message ?? '账号会话已变化');
                if (this.status.farm.orders.find(row => row.idx === index)?.signature !== order.signature)
                    return fail('订单已变化，请重新选择');
                this.hydrateTransportOrders(home.data, inventory.stock);
                const ready = transportOrderGoodsReady(order.items, order.rewardType, inventory.stock);
                if (ready !== true)
                    return fail(ready === false ? '运输机订单货物不足或订单无有效奖励' : '运输机订单货物库存未确认');
            }
            const reply = label === '提交订单' ? await this.cgi.callNCOnce('NCOrderCommit', { level: index })
                : label === '刷新订单' ? await this.cgi.callNCOnce('NCOrderCancel', { level: index })
                    : await this.cgi.callNCOnce('NCOrderFreeCD', { level: index, num: count });
            if (active() && reply.authExpired)
                this.handleAuthExpired(reply.message);
            if (!active() || transportReadStopped(reply))
                return fail(reply.message || '账号会话已变化');
            const data = reply.data;
            const confirmed = transportWriteResult(reply) === 'success';
            const direction = data?.direction ?? data?.errorContent ?? data?.msg;
            const success = label === '提交订单' ? '运输机订单已提交' : label === '刷新订单' ? '运输机订单已刷新' : `订单 #${index} 使用刷新卡 ×${count}`;
            const message = confirmed ? success : typeof direction === 'string' && direction ? direction
                : reply.message && reply.message !== 'ok' ? reply.message : `${label}结果未确认`;
            let errors;
            if (confirmed && label === '使用刷新卡' && cards) {
                // 0x7152a8 uses free cards first, subtracts hours from the later date and posts a view update.
                const timeField = readyAt >= (refreshAt ?? readyAt) ? 'timestamp' : 'canRefreshTime';
                const freeUsed = Math.min(cards.free, count);
                const rows = [...home.rows];
                rows[index - 1] = { ...order.row, [timeField]: deadline - 3600 * count };
                this.hydrateTransportOrders({ ...home.data, info: rows, freeCDTimes: cards.free - freeUsed, CDTool: cards.paid - count + freeUsed });
                errors = [];
            }
            else if (label === '提交订单') {
                this.hydrateTransportOrders(home.data, {});
                errors = await this.refreshTransportOrderData(readHome, active);
            }
            else {
                const refreshed = await readHome();
                errors = refreshed.error ? [`读取运输机订单失败：${refreshed.error}`] : [];
            }
            if (confirmed && active())
                this.noteAction(message);
            if (active())
                this.log('farm', `${label} → ${message}`);
            return { ok: confirmed, message: errors.length ? `${message}。${errors.join('。')}` : message };
        })).catch(error => {
            if (error instanceof AutomaticWorkSuspended)
                return fail('运输机操作已停止');
            throw error;
        });
    }
    hydrateTransportOrders(data, stock = this.transportOrderStock ?? {}) {
        if (!data || typeof data !== 'object')
            return false;
        const home = data;
        const orders = home.info;
        if (!Array.isArray(orders))
            return false;
        this.transportOrderHome = home;
        this.transportOrderStock = stock;
        const now = this.farmNowSec();
        this.status.farm.transportCards = transportRefreshCards(home);
        this.status.farm.orders = orders.flatMap((raw, i) => {
            const order = transportMenuOrder(raw);
            if (!order)
                return [];
            const { row: rec, level, readyAt, refreshAt, signature, items, rewardType } = order;
            const conditions = Array.isArray(rec.condition) ? rec.condition : [];
            const needs = conditions.flatMap((item) => {
                const condition = (item ?? {});
                const type = ranchInventoryInt32(condition.type);
                if (type !== 5 && type !== 81)
                    return [];
                const id = ranchInventoryInt32(condition.itemid);
                const name = (type === 81 ? this.gamedata.recipe(id)?.name : this.gamedata.crop(id)?.name || CROP_NAMES[String(id)])
                    || `物品#${id}`;
                return [`${name}×${ranchInventoryInt32(condition.num)}`];
            }).join(' ');
            const reward = transportHomeReward(rec.reward, home.level);
            const label = reward?.type === 39 ? '点券' : reward?.type === 6 ? '金币' : reward?.type === 30 ? '经验' : undefined;
            return [{
                    idx: i + 1,
                    level, readyAt, refreshAt, signature,
                    goodsReady: transportOrderGoodsReady(items, rewardType, stock),
                    status: (readyAt === undefined ? ranchInventoryInt32(rec.status) !== 0 : readyAt > now) ? '冷却中' : '可提交',
                    needs: needs || '—',
                    reward: reward && label ? `${label}+${reward.base}(+${reward.bonus})` : '—',
                }];
        });
        return true;
    }
    async refreshTransportOrderData(readHome, active) {
        const errors = [];
        const readError = (message) => {
            errors.push(message);
            this.log('farm', message);
        };
        // TMain.N16Click（0x76b2b4）提交后重读果实仓库、加工成品和订单。
        const autoSale = this.workshopAutoSale(true);
        const crops = await this.storageData('crop', false).catch(() => ({ error: '未取得响应' }));
        if (crops.error)
            readError(`读取果实仓库失败：${crops.error}`);
        if (!active() || this.status.authExpired)
            return errors;
        const products = await this.farmEngine.workshopStock.read(this.cgi, false, autoSale).catch(() => undefined);
        if (!active() || this.status.authExpired)
            return errors;
        const view = products ? this.workshopStorageReply(products) : { error: '未取得响应' };
        if (view.error)
            readError(`加工成品回读：${view.error}`);
        if (!active() || this.status.authExpired)
            return errors;
        this.transportOrderStock = {
            fruits: !crops.error && 'items' in crops ? transportFruitInventory(crops.items) : undefined,
            products: products?.rows && !products.uncertain && !products.stopped
                ? workshopQuantities(products.rows) : undefined,
        };
        const orders = await readHome();
        if (orders.error)
            readError(`读取运输机订单失败：${orders.error}`);
        if (orders.error && active() && this.transportOrderHome)
            this.hydrateTransportOrders(this.transportOrderHome);
        return errors;
    }
    /** Read and publish while holding the same time-land queue as the writers. */
    async refreshTimeLandHome(revision) {
        if (revision !== this.ranchAuthRevision || !this.session.loggedIn)
            return;
        const reply = await this.cgi.getTimeSpace();
        if (revision !== this.ranchAuthRevision)
            return;
        if (reply.authExpired)
            this.handleAuthExpired(reply.message);
        const home = !timeYardBlocked(reply) && experienceReply(reply);
        if (home)
            this.hydrateTimeFarmHome(home, this.farmNowSec());
        else
            this.lastRawTimeHome = undefined;
    }
    hydrateTimeFarmHome(data, now) {
        const home = (data.res ?? data);
        this.lastRawTimeHome = Array.isArray(home.farmlandstatus) && experienceInteger(data.ecode) === 0 ? data : undefined;
        if (!Array.isArray(home.farmlandstatus))
            return;
        if (this.lastRawTimeHome)
            this.timeLandNeedsRefresh = false;
        this.timeFarmAvailable = true;
        this.lastRawTimeLands = home.farmlandstatus.filter((x) => Boolean(x && typeof x === 'object'));
        const tasks = home.tasks ?? data.tasks;
        this.lastRawTimeTasks = Array.isArray(tasks) ? tasks : undefined;
        const user = home.userinfo;
        this.lastRawTimeMoney = experienceInteger(user?.timemoney ?? home.timemoney);
        this.status.farm.timeLands = this.parseFarmlandArray(home.farmlandstatus, now);
    }
    hydrateFishPoolData(data, now = this.farmNowSec()) {
        const opened = experienceInteger(data.open);
        const registered = experienceInteger(data.reg);
        const level = experienceInteger(data.lv ?? data.level);
        const fish = this.status.farm.fish;
        if (opened !== undefined)
            fish.opened = opened > 0;
        if (registered !== undefined)
            fish.registered = registered > 0;
        if (opened === 0)
            fish.level = 0;
        else if (level !== undefined && level >= 0)
            fish.level = level;
        const closed = opened === 0 || registered === 0;
        if (!closed && !Array.isArray(data.fish)) {
            this.lastFishHome = { ...this.lastFishHome, ...data, fish: this.lastFishHome?.fish };
            return;
        }
        const rows = closed ? [] : data.fish;
        this.lastRawFish = rows.filter((row) => row !== null && typeof row === 'object' && !Array.isArray(row));
        this.lastFishHome = { ...data, fish: this.lastRawFish };
        fish.list = desktopFishRows(this.lastRawFish, (id) => this.gamedata.fish(id), now);
    }
    hydrateMusselData(data) {
        this.lastMusselHome = data;
        this.musselDeadline = musselFeedingDeadline(data);
        const fish = this.status.farm.fish;
        fish.pearl = Number(ranchInventoryInt64(data.pearl));
        fish.musselLevel = experienceInteger(data.level) ?? 0;
        const remaining = Number(ranchInventoryInt64(data.productEndTime)) - this.farmNowSec();
        fish.musselState = data.isSick
            ? '生病需治疗'
            : fish.pearl > 0
                ? '可收获珍珠'
                : remaining > 0
                    ? `产珠中 · 剩${Math.round(remaining / 60)}分`
                    : '待喂养 / 空闲';
    }
    invalidateWishStatus() {
        if (this.lastRawWish)
            this.lastRawWish = { ...this.lastRawWish, status: 100 };
    }
    hydrateWishHome(data) {
        if (!ranchTextIsZero(data.ecode))
            return;
        this.lastRawWish = data;
        this.farmEngine.observeFriendWishCount(this.session.uId, data.send, this.farmNowSec());
        const previous = this.status.farm.wish;
        this.status.farm.wish = {
            level: ranchInventoryInt32(data.lv),
            grow: Number(ranchInventoryInt64(data.grow)),
            costStar: experienceInteger(data.cost_star) ?? previous?.costStar ?? 0,
        };
    }
    /** 0x72c075 enters the wish routine from the full farm refresh. */
    refreshWishHome(uId, revision) {
        const sameSession = () => this.session.loggedIn && revision === this.ranchAuthRevision && this.session.uId === uId;
        const allowed = this.workGate();
        const farm = this.farm;
        const active = () => sameSession() && allowed('farm') && this.farm === farm;
        return this.withWishTree(async () => {
            if (!sameSession())
                return;
            const reply = await this.cgi.getWishIndex(uId);
            if (!sameSession())
                return;
            if (reply.authExpired) {
                this.handleAuthExpired(reply.message);
                return;
            }
            const data = wishHomeData(reply);
            if (data)
                this.hydrateWishHome(data);
            else if (wishHomeRejected(reply))
                this.invalidateWishStatus();
            if (!active() || !data || reply.banUntil || reply.freqCooldownUntil)
                return;
            const work = this.desktopDailyContext('farm', active);
            await withAutomaticWork((domain) => domain === 'farm' && active(), () => runDesktopWishTree({
                ...work, uId, qq: this.session.qq, options: farm, snapshot: data,
                onHome: (next) => { if (active())
                    this.hydrateWishHome(next); },
                noteAction: (label) => { if (active())
                    this.noteAction(label); },
                log: (message) => this.log('farm', message),
            }));
        });
    }
    async refreshFarmData(forceOrderStock = false) {
        const revision = this.ranchAuthRevision;
        const requestId = ++this.farmHomeRequestId;
        const num = (v) => {
            const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
            return Number.isFinite(n) ? n : 0;
        };
        const withLandWrite = async (vip, write) => {
            const allowed = () => revision === this.ranchAuthRevision && requestId >= this.farmHomeAppliedId
                && (vip ? this.vipLandMenuRevision : this.ordinaryLandMenuRevision) !== revision;
            if (!allowed())
                return;
            const run = () => allowed() ? withAutomaticWork(allowed, write).catch((error) => {
                if (error instanceof AutomaticWorkSuspended)
                    return undefined;
                throw error;
            }) : Promise.resolve(undefined);
            return vip ? this.farmEngine.withVipLands(run) : this.farmEngine.withOrdinaryLands(run);
        };
        try {
            const info = await readFarmWithOutput(this.cgi, () => this.cgi.getFarmIndex(), {
                actor: this.session.uId,
                nowSec: () => this.farmNowSec(),
                crop: (id) => this.gamedata.crop(id),
                withOrdinaryLandWrite: (write) => withLandWrite(false, write),
                withVipLandWrite: (write) => withLandWrite(true, write),
            });
            if (revision !== this.ranchAuthRevision)
                return false;
            if (info.authExpired) {
                this.handleAuthExpired(info.message);
                return false;
            }
            if (info.ok) {
                if (info.data && typeof info.data === 'object' && !Array.isArray(info.data)
                    && this.rememberOwnFarmHome(info.data, requestId)
                    && this.session.loggedIn) {
                    if (!await this.runFarmTasks(info.data, revision) || !await this.initializeFarmFriendStartup(revision))
                        return false;
                }
            }
            else {
                this.log('farm', `获取我的农场数据失败：${info.message}`);
            }
            const rawIdx = (info.data && typeof info.data === 'object' ? info.data : {});
            const userObj = (rawIdx.user && typeof rawIdx.user === 'object' ? rawIdx.user : {});
            const uId = String(userObj.uId ?? this.session.uId ?? '');
            // 分 3 批温和拉取原版全部农场子系统，避免瞬时高并发触发腾讯 -10000 限流
            const wait = (ms) => new Promise((r) => setTimeout(r, ms));
            const hiveActive = () => revision === this.ranchAuthRevision && this.session.loggedIn && requestId >= this.farmHomeAppliedId;
            const hiveWorkAllowed = this.workGate();
            const hiveOptions = this.farm;
            const previousFish = this.lastFishHome;
            const previousMusselHome = this.lastMusselHome;
            const [, fishRes, musselRes, hiveRes] = await Promise.allSettled([
                this.farmEngine.withTimeLands(() => this.refreshTimeLandHome(revision)),
                uId ? this.cgi.getFishIndex(uId) : Promise.resolve(null),
                uId ? this.cgi.getPearlMussels(uId) : Promise.resolve(null),
                uId ? refreshDesktopHive({
                    cgi: this.cgi, gamedata: this.gamedata, options: hiveOptions, farmIndex: rawIdx,
                    now: () => this.farmNowSec(), clock: this.farmEngine.hiveClock, active: hiveActive,
                    canWrite: () => this.farm === hiveOptions && hiveWorkAllowed('farm'),
                    onHome: (data) => this.hydrateHiveData(data),
                    refreshFarmWallet: () => this.refreshHiveWallet(hiveActive),
                    onAction: (label) => this.userAction(label, 'farm'),
                }) : Promise.resolve(undefined),
                uId ? this.refreshWishHome(uId, revision) : Promise.resolve(null),
            ]);
            await wait(180);
            if (revision !== this.ranchAuthRevision)
                return false;
            if (hiveActive() && hiveRes.status === 'fulfilled' && hiveRes.value?.authExpired) {
                this.handleAuthExpired(hiveRes.value.message);
                return false;
            }
            const previousEssence = this.lastRawEssence;
            const previousTransportOrders = this.status.farm.orders;
            const magicOptions = this.farm;
            const magicAllowed = this.workGate();
            const magicActive = () => revision === this.ranchAuthRevision && magicAllowed('farm') && magicOptions.autoMagicPool
                && this.farm === magicOptions && requestId >= this.farmHomeAppliedId;
            const [, orderRes, essRes, , mpLandRes] = await Promise.allSettled([
                uId ? this.cgi.getWorkIndex(uId) : Promise.resolve(null),
                this.farmEngine.orderDemand.read(this.cgi),
                this.cgi.getEssenceIndex(),
                uId ? this.refreshStallHome(revision) : Promise.resolve(null),
                this.readMagicPoolHome(magicActive),
            ]);
            const magicRead = mpLandRes.status === 'fulfilled' ? mpLandRes.value : undefined;
            if (magicRead?.reply.authExpired && revision === this.ranchAuthRevision) {
                this.handleAuthExpired(magicRead.reply.message);
                return false;
            }
            await wait(220);
            const mpCropRes = await this.cgi.getMagicCrops().then((v) => ({ status: 'fulfilled', value: v })).catch((e) => ({ status: 'rejected', reason: e }));
            await wait(260);
            await this.readMagicTowerHome().catch(() => { });
            await wait(260);
            const previousMagicHeroes = this.status.farm.magicPool.heroes;
            const mpHeroRes = await this.cgi.callNC('NCMPHero', {}).then((v) => ({ status: 'fulfilled', value: v })).catch((e) => ({ status: 'rejected', reason: e }));
            await wait(260);
            const deepSeaAllowed = this.workGate();
            await this.withDeepSea(() => this.refreshDeepSeaHome(revision, () => deepSeaAllowed('farm'), true));
            if (revision !== this.ranchAuthRevision)
                return false;
            // 2. 鱼塘 & 珍珠蚌
            if (this.lastFishHome === previousFish && fishRes.status === 'fulfilled' && fishRes.value) {
                const pond = experienceReply(fishRes.value);
                if (pond && revision === this.ranchAuthRevision)
                    this.hydrateFishPoolData({ ...pond, lv: pond.lv ?? pond.level ?? rawIdx.fish_lv });
            }
            if (revision === this.ranchAuthRevision && this.lastMusselHome === previousMusselHome && musselRes.status === 'fulfilled' && musselRes.value) {
                const md = desktopMusselReply(musselRes.value);
                if (md)
                    this.hydrateMusselData(md);
            }
            // 6. 运输机订单
            if (revision === this.ranchAuthRevision && this.status.farm.orders === previousTransportOrders && orderRes.status === 'fulfilled' && orderRes.value) {
                const orders = transportHomeData(orderRes.value);
                if (Array.isArray(orders?.info) && this.hydrateTransportOrders(orders)) {
                    const shown = this.status.farm.orders;
                    const inventory = await this.readTransportOrderStock(orders.info, !forceOrderStock);
                    if (revision === this.ranchAuthRevision && inventory.stopped?.authExpired) {
                        this.handleAuthExpired(inventory.stopped.message);
                        return false;
                    }
                    if (revision === this.ranchAuthRevision && this.status.farm.orders === shown)
                        this.hydrateTransportOrders(orders, inventory.stock);
                }
            }
            // 7. 种子精华。付费刷新在同步期间替换列表时，跳过此前的回包。
            const essenceHome = essRes.status === 'fulfilled' && essRes.value ? confirmedEssenceReply(essRes.value) : undefined;
            if (revision === this.ranchAuthRevision && this.lastRawEssence === previousEssence && essenceHome) {
                this.hydrateEssenceData(essenceHome);
                await this.refreshEssenceHistory();
            }
            // 9. 魔法池（土地 + 种子名 + 通天塔）
            if (mpCropRes.status === 'fulfilled' && mpCropRes.value?.ok && desktopEcode(mpCropRes.value) === '0'
                && revision === this.ranchAuthRevision && requestId >= (this.magicCropNames?.requestId ?? 0)) {
                const mc = mpCropRes.value.data.crop;
                if (Array.isArray(mc)) {
                    const names = new Map();
                    for (const item of mc) {
                        if (item && typeof item === 'object') {
                            const rec = item;
                            names.set(num(rec.crop_id), String(rec.name ?? ''));
                        }
                    }
                    this.magicCropNames = { requestId, names };
                }
            }
            const magicHome = magicRead && experienceReply(magicRead.reply);
            const appliedMagicHome = revision === this.ranchAuthRevision && magicRead && magicHome
                && this.hydrateMagicPoolHome(magicHome, magicRead.readId, undefined, magicActive());
            if (revision === this.ranchAuthRevision && !this.guardOperation && this.status.farm.magicPool.heroes === previousMagicHeroes
                && mpHeroRes.status === 'fulfilled' && mpHeroRes.value && desktopEcode(mpHeroRes.value) === '0') {
                const heroes = readMagicGuardSnapshots(experienceReply(mpHeroRes.value), this.magicPoolHome?.show, id => this.gamedata.magicHeroName?.(id) ?? '');
                if (heroes)
                    this.status.farm.magicPool.heroes = heroes;
            }
            if (magicHome && appliedMagicHome && !await this.runMagicPoolHomeWork(magicHome, magicOptions, magicActive))
                return false;
        }
        catch (e) {
            if (e instanceof AutomaticWorkSuspended)
                return false;
            this.log('farm', `获取我的农场异常：${e}`);
        }
        return true;
    }
    async readMagicTowerHome() {
        const revision = this.ranchAuthRevision;
        const readId = ++this.magicTowerHomeReadId;
        const reply = await this.cgi.getMagicTower();
        const home = experienceReply(reply);
        if (!home || revision !== this.ranchAuthRevision || readId < this.magicTowerHomeAppliedId)
            return reply;
        this.magicTowerHomeAppliedId = readId;
        const tower = this.status.farm.magicPool;
        const layer = experienceInteger(home.layer);
        const highest = experienceInteger(home.maxTowerLayer);
        if (layer !== undefined)
            tower.towerLayer = layer;
        if (highest !== undefined)
            tower.maxTowerLayer = highest;
        return reply;
    }
    async refreshRanchSpriteGarden(afterAction = false) {
        if (this.ranchSpriteRefresh) {
            if (!afterAction)
                return this.ranchSpriteRefresh;
            const revision = this.ranchAuthRevision;
            const previous = await this.ranchSpriteRefresh;
            if (this.ranchAuthRevision !== revision || !this.session.loggedIn)
                return previous;
            if (this.ranchSpriteRefresh)
                return this.ranchSpriteRefresh;
        }
        const refresh = this.loadRanchSpriteGarden();
        this.ranchSpriteRefresh = refresh;
        try {
            return await refresh;
        }
        finally {
            if (this.ranchSpriteRefresh === refresh)
                this.ranchSpriteRefresh = undefined;
        }
    }
    checkRanchSpriteReply(revision, reply) {
        if (this.ranchAuthRevision !== revision || !this.session.loggedIn)
            return false;
        if (reply.authExpired)
            this.handleAuthExpired(reply.message);
        return !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil;
    }
    publishRanchSpriteStock(stock) {
        this.lastRawSpriteStock = stock;
        this.status.ranch.spritePotions = { small: stock.get(395) ?? 0, medium: stock.get(396) ?? 0, large: stock.get(397) ?? 0 };
    }
    async loadRanchSpriteStock(revision) {
        // 0x6b6128 clears the counters before the bag request, including on a rejected reply.
        if (this.ranchAuthRevision === revision && this.session.loggedIn)
            this.publishRanchSpriteStock(new Map());
        const bag = await this.cgi.callMC('MCSpriteBag');
        if (this.checkRanchSpriteReply(revision, bag))
            this.publishRanchSpriteStock(readRanchSpriteInventory(bag));
        return bag;
    }
    async loadRanchSpriteGarden() {
        const revision = this.ranchAuthRevision;
        const r = await this.cgi.getPastureSprites();
        if (!this.checkRanchSpriteReply(revision, r))
            return r;
        const home = ranchSpriteSuccess(r);
        if (!home)
            return r;
        // 0x6b4612 and 0x6b4642 register an unopened garden with one of the three starter sprites.
        if (home?.regStamp === 0 || home?.regStamp === '0') {
            const start = await this.cgi.registerPastureSprites({ step: 1 });
            if (!this.checkRanchSpriteReply(revision, start))
                return start;
            const starters = [1, 3, 4];
            // The nested home call at 0x6b46a0 returns at the guard in 0x6b4432.
            const finish = await this.cgi.registerPastureSprites({ step: 2, id: starters[Math.floor(Math.random() * starters.length)] });
            this.checkRanchSpriteReply(revision, finish);
            return finish;
        }
        this.lastRawSpriteGarden = home;
        const num = (value) => experienceInteger(value) ?? 0;
        const sprites = Array.isArray(home.spriteData) ? home.spriteData : [];
        this.status.ranch.sprites = sprites
            .filter((value) => Boolean(value && typeof value === 'object' && !Array.isArray(value)))
            .map((sprite) => {
            const talents = num(sprite.tcNum) || (Array.isArray(sprite.tcList) ? sprite.tcList.length : 0);
            return {
                id: num(sprite.spriteId ?? sprite.id),
                optId: num(sprite.opt_id) > 0 ? num(sprite.opt_id) : undefined,
                name: String(sprite.name ?? `精灵#${num(sprite.spriteId)}`),
                lv: num(sprite.spriteLV ?? sprite.lv), star: num(sprite.starlv), mood: num(sprite.mood), close: num(sprite.close),
                playTime: num(sprite.playTime),
                stats: `${num(sprite.outlook)}/${num(sprite.performace ?? sprite.performance)}/${num(sprite.sport)}`,
                specialty: talents > 0 ? `${talents} 项特长` : '—',
            };
        });
        const bag = await this.loadRanchSpriteStock(revision);
        if (!this.checkRanchSpriteReply(revision, bag))
            return bag;
        for (const id of ranchSpriteLeagueGiftIds(home)) {
            if (this.ranchAuthRevision !== revision || !this.session.loggedIn)
                break;
            const gift = await this.cgi.callMCOnce('MCGetPKGift', { id });
            if (!this.checkRanchSpriteReply(revision, gift))
                return gift;
            const result = ranchSpriteSuccess(gift);
            if (result) {
                const label = typeof result.s === 'string' ? result.s.replace(/<[^>]+>/g, '').trim() : '';
                this.noteAction('领取精灵比赛奖励');
                this.log('ranch', label ? `精灵比赛奖励：${label}` : `领取精灵比赛 ${id * 9} 星奖励`);
            }
        }
        return r;
    }
    useRanchSpritePotion(optId, quantity) {
        const revision = this.ranchAuthRevision;
        const run = this.ranchSpritePotionWork.catch(() => undefined).then(async () => {
            if (!this.session.loggedIn || this.ranchAuthRevision !== revision)
                return { ok: false, message: '请先登录牧场精灵花园' };
            if (!optId || optId <= 0)
                return { ok: false, message: '请选择有效的精灵实例' };
            const sprite = this.lastRawSpriteGarden && this.status.ranch.sprites.find((entry) => entry.optId === optId);
            if (!sprite)
                return { ok: false, message: '精灵已不在当前花园，请刷新后重新选择' };
            const stock = this.lastRawSpriteStock;
            if (!stock)
                return { ok: false, message: '未能确认精灵药水库存' };
            const tier = ranchSpritePotionTier(stock, quantity);
            if (!tier) {
                const message = `药水数量不足 ${quantity} 个，请重新选择`;
                this.log('ranch', message);
                return { ok: false, message };
            }
            const used = await this.cgi.mcSpriteUsePotion(optId, tier, quantity);
            if (!this.checkRanchSpriteReply(revision, used))
                return { ok: false, message: used.message };
            const result = ranchSpriteSuccess(used);
            const detail = used.data;
            if (result && this.lastRawSpriteStock === stock) {
                const updated = new Map(stock);
                const itemId = 394 + tier;
                // 0x6b7677–0x6b7687 decrements only the chosen tier, regardless of the quantity sent.
                updated.set(itemId, (stock.get(itemId) ?? 0) - 1);
                this.publishRanchSpriteStock(updated);
            }
            const direction = typeof detail?.direction === 'string' ? detail.direction.replace(/<[^>]+>/g, '').trim() : '';
            const message = result
                ? `给「${sprite.name}」使用精灵药水×${quantity}，经验 +${experienceInteger(result.addExp) ?? 0}`
                : direction || '精灵药水使用结果未确认';
            this.log('ranch', message);
            return { ok: Boolean(result), message };
        });
        this.ranchSpritePotionWork = run;
        return run;
    }
    async refreshRanchHighHall(uId = this.session.uId) {
        const revision = this.ranchAuthRevision;
        const sequence = ++this.ranchHighReadSequence;
        this.ranchHighReadConfirmed = false;
        const reply = await this.cgi.getPastureHighAnimals(uId, this.session.qq);
        if (revision !== this.ranchAuthRevision || sequence !== this.ranchHighReadSequence)
            return { ok: false, raw: '', data: null, message: '大厅读取已被替换' };
        this.ranchHighReadConfirmed = ranchHighConfirmed(reply);
        if (!this.ranchHighReadConfirmed)
            return reply;
        const home = reply.data;
        this.lastRawHighAnimals = home;
        const now = this.ranchNowMs() / 1000;
        rememberRanchHighManagement(home, now);
        this.status.ranch.highAnimalsRevision = (this.status.ranch.highAnimalsRevision ?? 0) + 1;
        this.status.ranch.highAnimals = ranchHighSlots(home).map(({ aid, index, status, stamp, stars, stock }) => {
            const animal = this.gamedata.highAnimal?.(aid);
            const readyAt = animal && stamp !== undefined ? stamp * 1000 : undefined;
            const readyDay = animal && stamp !== undefined ? ranchServerTimestampDay(stamp) : undefined;
            const maxStars = animal?.maxStars ?? 0;
            const filled = Math.min(stars & 0xff, maxStars);
            return {
                aid, index, stars, readyAt, readyDay, name: animal?.name ?? '空位',
                levelText: '★'.repeat(filled) + '☆'.repeat(maxStars - filled), feedStock: animal ? (stock ?? 0) | 0 : undefined,
                feed: stock === undefined ? undefined : `${animal?.feedName || '饲料'} ×${stock}`,
                status: status === 0 ? '待饲养' : status === 1 && readyDay !== undefined && stamp !== undefined && stamp > 0
                    ? readyDay <= desktopRanchDay(now) ? '可收获' : '饲养中' : status === undefined ? '等待同步' : `状态 ${status}`,
            };
        });
        return reply;
    }
    publishRanchBirdTree(home) {
        const { registered, level, pieces, power, feathers, emptySlots } = home;
        this.status.ranch.birdTree = { registered, level, pieces, power, feathers, emptySlots };
        this.status.ranch.birds = home.birds.map((bird) => ({
            id: bird.id, slot: bird.slot, lv: bird.lv, rank: bird.rank, name: bird.name, reward: bird.reward, assisted: bird.status === 3,
            readyAt: bird.readyAt === undefined ? undefined : bird.readyAt * 1000,
            readyDay: bird.readyDay,
            status: bird.status === 1 ? '栖息中' : bird.status === 2 ? '觅食中' : bird.status === 3 ? '好友协助' : `状态 ${bird.status}`,
            upgrade: birdUpgradeQuote(home, bird, this.gamedata.bird?.(bird.id), this.status.ranch.goldDiamond),
        }));
    }
    async refreshRanchBirdTree(uId = this.session.uId) {
        if (this.ranchBirdRefresh)
            return this.ranchBirdRefresh;
        const revision = this.ranchAuthRevision;
        const read = (reply) => {
            if (revision === this.ranchAuthRevision && birdReplyOk(reply))
                this.ranchBirdClockBlocked = false;
            return readRanchBirdTree(reply, this.ranchNowMs() / 1000, (id) => this.gamedata.bird?.(id), this.ranchBirdVip());
        };
        const task = (async () => {
            let reply = await this.cgi.getPastureBirds(uId);
            let home = read(reply);
            // 0x6afafb reenters the home handler after sending the registration request.
            while (home?.registered === false && this.checkRanchSpriteReply(revision, reply)) {
                const registration = await this.cgi.callMCOnce('GetTreeGift', {});
                if (!this.checkRanchSpriteReply(revision, registration))
                    return { reply: registration };
                reply = await this.cgi.getPastureBirds(uId);
                home = read(reply);
            }
            if (revision !== this.ranchAuthRevision || !home)
                return { reply };
            this.lastRanchBirdTree = home;
            this.status.ranch.birdRosterRevision = (this.status.ranch.birdRosterRevision ?? 0) + 1;
            this.publishRanchBirdTree(home);
            return { reply, home };
        })();
        this.ranchBirdRefresh = task;
        try {
            return await task;
        }
        finally {
            if (this.ranchBirdRefresh === task)
                this.ranchBirdRefresh = undefined;
        }
    }
    /** 1:1 还原原版 GetMyPasture：调用 mc.qzone.qq.com/cgi-bin/cgi_enter */
    async refreshRanchData(ownOnly = false, skipTasks = false) {
        const allowed = this.ranchSessionGate(this.session.uId);
        const requestId = ++this.ranchEnterRequestId;
        const vitalsVersion = this.ranchVitalsVersion;
        try {
            const r = await this.cgi.getPastureEnter();
            if (!allowed('ranch'))
                return false;
            if (r.authExpired) {
                this.handleAuthExpired(r.message);
                return false;
            }
            if (r.ok && r.data && typeof r.data === 'object' && !Array.isArray(r.data)) {
                const d = r.data;
                const owner = d.user?.uId;
                if (owner && String(owner) !== this.session.uId)
                    return false;
                if (ownOnly && !Array.isArray(d.animal))
                    return false;
                if (requestId < this.ranchEnterAppliedId)
                    return this.lastRawEnter !== null;
                this.ranchEnterAppliedId = requestId;
                if (skipTasks)
                    this.rememberOwnPasture(d, vitalsVersion);
                else if (!await this.applyOwnPasture(d, allowed, vitalsVersion))
                    return false;
                if (requestId < this.ranchEnterAppliedId)
                    return this.lastRawEnter !== null;
                if (this.lastRawEnter !== d)
                    return false;
                const num = (v) => {
                    const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
                    return Number.isFinite(n) ? n : 0;
                };
                const user = (d.user && typeof d.user === 'object' ? d.user : {});
                const flv = num(user.flv);
                const grass = ranchInventoryInt32(d.animalFood);
                const userName = String(user.userName ?? user.nick ?? d.nick ?? '').trim();
                this.status.ranch.grass = grass;
                if (userName) {
                    this.status.ranch.userName = userName;
                    if (!this.status.farm.userName)
                        this.status.farm.userName = userName;
                    if (!this.status.nickname || this.status.nickname === this.status.qq) {
                        this.status.nickname = userName;
                    }
                }
                if (flv > 0 && this.status.farm.level === 0) {
                    this.status.farm.level = flv;
                }
                if (ownOnly)
                    return true;
                const uIdStr = String(user.uId ?? this.session.uId ?? '');
                if (uIdStr) {
                    // 1:1 还原原版 饲养大厅 / 栖息大树 / 精灵花园
                    const [hiRes, birdRes, spRes] = await Promise.allSettled([
                        this.refreshRanchHighHall(uIdStr),
                        this.refreshRanchBirdTree(uIdStr),
                        this.refreshRanchSpriteGarden(),
                    ]);
                    if (spRes.status === 'fulfilled' && (spRes.value.authExpired || spRes.value.banUntil || spRes.value.freqCooldownUntil))
                        return false;
                    if (hiRes.status === 'fulfilled' && !this.checkRanchSpriteReply(this.ranchAuthRevision, hiRes.value))
                        return false;
                    if (!allowed('ranch'))
                        return false;
                    if (birdRes.status === 'fulfilled' && !this.checkRanchSpriteReply(this.ranchAuthRevision, birdRes.value.reply))
                        return false;
                    if (!await this.refreshRanchTreasure())
                        return false;
                }
            }
            else {
                this.log('ranch', `获取我的牧场数据失败：${r.message}`);
                if (ownOnly)
                    return false;
            }
            const roster = await this.refreshRanchFriendRoster(allowed, () => requestId >= this.ranchEnterAppliedId);
            if (roster?.authExpired || !allowed('ranch'))
                return false;
            if (requestId < this.ranchEnterAppliedId)
                return this.lastRawEnter !== null;
        }
        catch (e) {
            if (e instanceof AutomaticWorkSuspended)
                return false;
            this.log('ranch', `获取我的牧场异常：${e}`);
            if (ownOnly)
                return false;
        }
        return true;
    }
    async refreshRanchFriendRoster(allowed, current = () => true) {
        if (!allowed('ranch') || !current())
            return;
        const revision = this.ranchAuthRevision;
        const roster = await this.cgi.getPastureFriendList();
        if (revision !== this.ranchAuthRevision || !allowed('ranch') || !current())
            return;
        if (roster.authExpired)
            this.handleAuthExpired(roster.message);
        if (roster.ok && !roster.authExpired && !roster.banUntil && !roster.freqCooldownUntil && Array.isArray(roster.data)) {
            this.applyRanchFriendRoster(roster.data, current);
        }
        return roster;
    }
    applyRanchFriendRoster(rows, current) {
        this.cachedFriends = parseRanchFriends(rows, this.session.uId, this.cachedFriends);
        this.ranchFriendRosterReady = true;
        this.ranchEngine.prepareFriendRoster(this.ranchFriendWorkContext(this.session.uId, current));
        this.status.ranch.friends = this.cachedFriends.map(({ qq, exactQq, uid, nick, ranchLevel, rushIn }, i) => ({ qq, exactQq, uid, nick, level: ranchLevel, rushIn, position: i + 1 }));
        this.status.ranch.friendRosterRevision = (this.status.ranch.friendRosterRevision ?? 0) + 1;
        this.status.ranch.progress = `好友 ${this.cachedFriends.length} 人`;
        return this.cachedFriends;
    }
    shopCrops(page = 0, size = 50) {
        const all = this.gamedata.crops;
        return { total: all.length, page, size, rows: all.slice(page * size, (page + 1) * size) };
    }
    async farmShopReadiness() {
        if (!this.session.loggedIn)
            return '登录农场后可查看商店商品';
        if (!this.lastRawFarm || this.status.farm.level < 1) {
            const revision = this.ranchAuthRevision;
            const requestId = ++this.farmHomeRequestId;
            const reply = await this.cgi.getFarmIndex();
            if (revision !== this.ranchAuthRevision)
                return '账号会话已变化';
            if (reply.authExpired) {
                this.handleAuthExpired(reply.message);
                return reply.message;
            }
            if (reply.ok && reply.data && typeof reply.data === 'object' && !Array.isArray(reply.data)) {
                this.rememberOwnFarmHome(reply.data, requestId);
            }
        }
        if (this.status.farm.level < 1)
            return '读取农场等级失败，请刷新后重试';
    }
    farmShopPrivileges() {
        return farmShopPrivileges(this.lastRawFarm, Math.floor(this.session.now() / 1000));
    }
    async shopFarmSeeds(includeHistory = true) {
        const error = await this.farmShopReadiness();
        if (error)
            return { rows: [], error };
        const history = includeHistory ? await this.cgi.callNC('NCMyHistory', { platform: 1, flag: 8, uId: this.session.uId }) : undefined;
        if (history?.authExpired)
            this.handleAuthExpired(history.message);
        return { rows: farmShopSeedRows(this.gamedata.crops, this.status.farm.level, this.farmShopPrivileges(), this.gamedata, history?.ok ? seedMixHistory(history.data) : undefined) };
    }
    async shopFarmFish() {
        const revision = this.ranchAuthRevision;
        const error = await this.farmShopReadiness();
        if (error)
            return { rows: [], error };
        if (revision !== this.ranchAuthRevision)
            return { rows: [], error: '账号会话已变化' };
        const reply = await this.cgi.callNC('MyFish', {});
        if (revision !== this.ranchAuthRevision)
            return { rows: [], error: '账号会话已变化' };
        if (reply.authExpired)
            this.handleAuthExpired(reply.message);
        if (!reply.ok)
            return { rows: [], error: '读取鱼池状态失败，请刷新后重试' };
        const level = farmShopPoolLevel(reply.data);
        if (level === undefined)
            return { rows: [], error: '请先开通鱼池并同步鱼池等级' };
        return { rows: farmShopFishRows(this.gamedata.fishes(), this.status.farm.level, level, this.farmShopPrivileges().vipLevel) };
    }
    async fishStockChoices() {
        const uid = this.session.uId;
        if (!this.session.loggedIn || !uid)
            return { rows: [], error: '登录农场后可读取放养鱼苗' };
        const revision = this.ranchAuthRevision;
        const [bagReply, poolReply] = await Promise.all([
            this.cgi.getUserSeed(),
            this.cgi.getFishIndex(uid),
            this.lastRawFarm ? undefined : this.readOwnFarmHome((reply) => {
                if (revision === this.ranchAuthRevision && reply.authExpired)
                    this.handleAuthExpired(reply.message);
                return revision === this.ranchAuthRevision && !!experienceReply(reply);
            }),
        ]);
        if (revision !== this.ranchAuthRevision)
            return { rows: [], error: '账号会话已变化' };
        const expiration = [bagReply, poolReply].find((reply) => reply.authExpired);
        if (expiration) {
            this.handleAuthExpired(expiration.message);
            return { rows: [], error: expiration.message };
        }
        const bag = readFishBag(bagReply);
        const pool = experienceReply(poolReply);
        const level = farmShopPoolLevel(pool);
        const rows = desktopFishStockChoices(this.gamedata, bag, this.lastRawFarm, level, this.farmNowSec());
        const error = !bag ? '鱼苗背包未读取成功' : !pool || !this.lastRawFarm ? '尚未同步农场或鱼池状态' : undefined;
        return { rows, error };
    }
    async farmSaleOptions(kind, onlyOwned) {
        if (!this.session.loggedIn)
            return { rows: [], error: '登录农场后可同步售出候选' };
        const revision = this.ranchAuthRevision;
        const catalog = this.gamedata.crops;
        const choice = (crop, quantity, locked = false) => ({
            id: crop.id, name: crop.name, level: crop.level ?? 0,
            extra: `库存 ${quantity}`, bulkSaleBlocked: crop.id === 40 || quantity <= 0 || locked,
        });
        if (kind === 'seed') {
            const [history, bag] = await Promise.all([
                this.cgi.callNC('NCMyHistory', { platform: 1, flag: 8, uId: this.session.uId }),
                this.cgi.getUserSeed(),
            ]);
            if (revision !== this.ranchAuthRevision)
                return { rows: [], error: '账号会话已变化' };
            const expired = history.authExpired ? history : bag.authExpired ? bag : undefined;
            if (expired) {
                this.handleAuthExpired(expired.message);
                return { rows: [], error: expired.message };
            }
            const counts = history.ok ? seedMixHistory(history.data) : undefined;
            const owned = bag.ok ? parseSeedMixStock(bag.data) : undefined;
            if (!counts || !owned)
                return { rows: [], error: '种子图鉴或背包未同步' };
            const priceReply = await this.cgi.getBagSeedPrices().catch(() => undefined);
            if (revision !== this.ranchAuthRevision)
                return { rows: [], error: '账号会话已变化' };
            if (priceReply?.authExpired) {
                this.handleAuthExpired(priceReply.message);
                return { rows: [], error: priceReply.message };
            }
            const metadata = priceReply && this.rememberSeedSalePrices(priceReply);
            const rows = catalog.filter((crop) => {
                if (this.farm.saleExceptMillSeeds) {
                    const tags = this.gamedata.cropShopTags(crop.id);
                    if (tags.order || tags.work)
                        return false;
                }
                const inBag = owned.has(crop.id);
                return (inBag ? crop.id !== 40 : !onlyOwned) && seedMixBookStars(crop, counts.get(crop.id) ?? 0) === 3;
            })
                .map((crop) => choice(crop, owned.get(crop.id) ?? 0, !metadata || (metadata.locks.get(crop.id) ?? crop.seedLocked)));
            return metadata ? { rows } : { rows, error: '种子出售锁未同步，暂不能加入售出名单' };
        }
        const [seasonReply, stock] = await Promise.all([
            this.cgi.callNC('NCHBHome'),
            this.storageData('crop'),
        ]);
        if (revision !== this.ranchAuthRevision)
            return { rows: [], error: '账号会话已变化' };
        if (seasonReply.authExpired) {
            this.handleAuthExpired(seasonReply.message);
            return { rows: [], error: seasonReply.message };
        }
        const season = readFriendSeasonSeeds(seasonReply);
        if (!season || stock.error)
            return { rows: [], error: stock.error ?? '当前节气未同步' };
        const owned = new Map();
        for (const item of stock.items) {
            if (item.num > 0 && !owned.has(item.id))
                owned.set(item.id, item);
        }
        return { rows: catalog.flatMap((crop) => {
                const item = owned.get(crop.id);
                if (!item)
                    return onlyOwned ? [] : [choice(crop, 0)];
                const timeFruit = crop.organicSeed && crop.level === 0 && (crop.totalGrowSeconds ?? Infinity) < 28_800;
                if (timeFruit || season.ids.has(crop.id) || (this.farm.saleExceptMill && item.pasture)
                    || (this.farm.saleExceptShop && (item.order || item.work)))
                    return [];
                return [choice(crop, item.num, item.state === '已锁定')];
            }) };
    }
    async shopFarmDecor(recheckPrices = false) {
        if (!this.session.loggedIn)
            return { rows: [], error: '登录农场后可查看装饰商品' };
        const revision = this.ranchAuthRevision;
        const current = () => revision === this.ranchAuthRevision && this.session.loggedIn;
        const changedSession = { rows: [], error: '账号会话已变化，请刷新装饰商店' };
        let catalog = this.farmDecorCatalog;
        if (recheckPrices || !catalog?.items.length || catalog.revision !== revision) {
            const shop = await this.cgi.callNC('NCItems', {});
            if (!current())
                return changedSession;
            if (shop.authExpired) {
                this.handleAuthExpired(shop.message);
                return { rows: [], error: shop.message };
            }
            if (!shop.ok || !Array.isArray(shop.data))
                return { rows: [], error: '读取装饰商店失败，请刷新后重试' };
            const expiration = catalog?.revision === revision ? new Map(catalog.expiration) : new Map();
            catalog = { revision, items: shop.data, expiration };
            this.farmDecorCatalog = catalog;
        }
        const owned = await this.cgi.callNC('MyItems', {});
        if (!current())
            return changedSession;
        if (owned.authExpired) {
            this.handleAuthExpired(owned.message);
            return { rows: [], error: owned.message };
        }
        const rows = farmShopDecorRows(catalog.items, owned.ok ? owned.data : undefined, this.farmNowSec(), catalog.expiration) ?? [];
        return { rows, ...(rows.some((row) => row.active === null) ? { error: '装饰有效期未同步，请刷新后购买' } : {}) };
    }
    async buyFarmShop(input) {
        const fail = (message) => ({ ok: false, purchased: 0, message });
        if (this.farmShopPurchaseBusy)
            return fail('该账号正在处理商店操作，请稍候');
        this.farmShopPurchaseBusy = true;
        const revision = this.ranchAuthRevision;
        const sameSession = () => revision === this.ranchAuthRevision && this.session.loggedIn;
        try {
            let result;
            if (input.kind === 'decor') {
                if (this.farmResourceBlock)
                    return fail('当前金币不足，请刷新农场或补足余额后购买装饰');
                const catalog = await this.shopFarmDecor(true);
                if (catalog.error)
                    return fail(catalog.error);
                result = await buyFarmShopDecor(this.cgi, catalog.rows, input.ids, input.maxPrice, {
                    active: () => sameSession() && !this.farmResourceBlock,
                    onReceipt: message => this.log('farm', message),
                }, input.occurrences);
            }
            else {
                const catalog = await (input.kind === 'seed' ? this.shopFarmSeeds(false) : this.shopFarmFish());
                if (catalog.error)
                    return fail(catalog.error);
                if (!sameSession())
                    return fail('账号会话已变化');
                const row = catalog.rows.find((item) => item.id === input.id);
                if (!row)
                    return fail('该账号暂不符合这个商品的购买条件');
                const price = 'replacement' in row && row.replacement ? row.replacement.price : row.price;
                if (row.currency !== input.currency || price > input.maxUnitPrice)
                    return fail('商品价格或币种已变化，请刷新后重新购买');
                const allowed = this.workGate();
                const wasWorking = allowed('farm');
                result = await buyFarmShopStock(this.cgi, row, input.count, input.kind === 'fish' ? input.confirmedUnlock : undefined, {
                    active: sameSession, fundsPaused: () => Boolean(this.farmResourceBlock),
                    onReceipt: message => this.log('farm', message),
                    onPurchaseBlocked: (reason) => {
                        if (sameSession() && (!wasWorking || allowed('farm')))
                            this.handleFarmFundsShortage(reason);
                    },
                });
            }
            if (revision !== this.ranchAuthRevision)
                return fail('账号会话已变化');
            if (result.authExpired)
                this.handleAuthExpired(result.message);
            this.log('farm', result.message);
            if (result.purchased > 0)
                this.noteAction(result.message);
            return result;
        }
        finally {
            this.farmShopPurchaseBusy = false;
        }
    }
    async seedMixReadiness() {
        if (!this.session.loggedIn)
            return '登录农场后可合成杂交种子';
        if (this.status.farm.level > 0)
            return undefined;
        const reply = await this.cgi.getFarmIndex();
        if (reply.authExpired)
            this.handleAuthExpired(reply.message);
        if (reply.ok)
            this.hydrateFarmData(reply.data);
        if (this.status.farm.level < 1)
            return '读取农场等级失败，请刷新后重试';
    }
    async readSeedMixStock() {
        const reply = await this.cgi.getUserSeed();
        if (reply.authExpired)
            this.handleAuthExpired(reply.message);
        const stock = reply.ok ? parseSeedMixStock(reply.data) : undefined;
        return stock ? { stock } : { error: '读取种子背包失败，请刷新后重试' };
    }
    async seedMixCatalog() {
        const error = await this.seedMixReadiness();
        if (error)
            return { rows: [], error };
        const bag = await this.readSeedMixStock();
        if (!this.session.loggedIn)
            return { rows: [], error: bag.error };
        const history = await this.cgi.callNC('NCMyHistory', { platform: 1, flag: 8, uId: this.session.uId });
        if (history.authExpired)
            this.handleAuthExpired(history.message);
        const rows = seedMixCatalogRows(this.gamedata.crops, this.status.farm.level, bag.stock, history.ok ? seedMixHistory(history.data) : undefined, (seriesId) => this.gamedata.cropSeriesName(seriesId));
        return { rows, ...(bag.error ? { error: bag.error } : {}) };
    }
    async mixSeeds(input) {
        const fail = (message) => ({ ok: false, message, mixed: 0, purchased: 0 });
        if (this.farmShopPurchaseBusy)
            return fail('该账号正在处理商店操作，请稍候');
        this.farmShopPurchaseBusy = true;
        try {
            const error = await this.seedMixReadiness();
            if (error)
                return fail(error);
            const bag = input.useStock ? await this.readSeedMixStock() : undefined;
            if (bag?.error)
                return fail(bag.error);
            const plan = planSeedMix(this.gamedata.crops, this.status.farm.level, input.targetId, input.count, bag?.stock);
            const result = await executeSeedMixPlan(this.cgi, plan, input.purchaseLimit);
            if (result.authExpired)
                this.handleAuthExpired(result.message);
            if (!result.purchase) {
                this.noteAction(`合成杂交种子 ${plan.target.name}`);
                this.log('farm', result.message);
            }
            return result;
        }
        catch (error) {
            return fail(error instanceof Error ? error.message : '杂交种子合成失败');
        }
        finally {
            this.farmShopPurchaseBusy = false;
        }
    }
    ranchResearchOptions() {
        const optionsFor = (house) => {
            const level = ranchResearchLevel(this.lastRawEnter, house);
            const target = house.key === 'wo' ? this.ranch.woResearchTarget : this.ranch.peResearchTarget;
            const selected = this.gamedata.animal(Number(target));
            const candidates = level === undefined ? [] : ranchResearchCandidates(this.gamedata.animals, house, level);
            return { candidates: candidates.map(animal => ({
                    id: animal.id, name: animal.name,
                    level: (this.gamedata.animal(animal.id) === animal ? this.ranchAtlas.bagLevel(animal.id) : undefined) ?? animal.level ?? 0,
                })), selected: selected?.name };
        };
        return { wo: optionsFor(ranchResearchHouses[0]), pe: optionsFor(ranchResearchHouses[1]) };
    }
    async shopAnimals(page = 0, size = 5000, includeHistory = true) {
        const revision = this.ranchAuthRevision;
        const unavailable = (error) => ({ total: 0, page, size, rows: [], error });
        if (!this.session.loggedIn)
            return unavailable('登录牧场后可查看幼崽商品');
        if (!this.lastRawEnter) {
            const allowed = this.ranchSessionGate(this.session.uId);
            const vitalsVersion = this.ranchVitalsVersion;
            const enter = await this.cgi.getPastureEnter();
            if (!allowed('ranch'))
                return unavailable('读取牧场等级失败，请刷新');
            if (enter.authExpired)
                this.handleAuthExpired(enter.message);
            if (!enter.ok || !enter.data || typeof enter.data !== 'object' || Array.isArray(enter.data)
                || !await this.applyOwnPasture(enter.data, allowed, vitalsVersion))
                return unavailable('读取牧场等级失败，请刷新');
        }
        if (this.currentRanchLevel(this.lastRawEnter) === undefined && this.status.ranch.level <= 0)
            return unavailable('牧场等级未同步，请刷新');
        const catalog = await this.cgi.callMC('GetAnimals', {});
        if (revision !== this.ranchAuthRevision)
            return unavailable('牧场账号会话已变化');
        if (catalog.authExpired)
            this.handleAuthExpired(catalog.message);
        if (!catalog.ok || !Array.isArray(catalog.data))
            return unavailable('读取牧场商店价格失败，请刷新');
        const now = this.ranchNowSec();
        this.ranchAtlas.rememberCatalog(catalog.data, this.gamedata.animals, now);
        const level = this.currentRanchLevel(this.lastRawEnter) ?? this.status.ranch.level;
        const yellow = this.ranchYellowDiamond ?? (ranchShopAccount(this.lastRawEnter).yellow === true);
        const labels = includeHistory ? this.ranchAtlas.shopHarvests() : undefined;
        const all = ranchShopAnimalRows(this.gamedata, catalog.data, level, yellow, this.ranchAtlas.catalogRates ?? now, labels) ?? [];
        return { total: all.length, page, size, rows: all.slice(page * size, (page + 1) * size) };
    }
    async shopRanchDecor() {
        if (!this.session.loggedIn)
            return { items: [], error: '登录牧场后可查看装饰商品' };
        const current = this.ranchSessionGate(this.session.uId);
        const catalog = await this.cgi.callMC('MCItems', {});
        if (!current('ranch'))
            return { items: [], error: '牧场账号会话已变化' };
        if (catalog.authExpired) {
            this.handleAuthExpired(catalog.message);
            return { items: [], error: '牧场授权已过期' };
        }
        if (!catalog.ok || !Array.isArray(catalog.data))
            return { items: [], error: '读取牧场装饰价格失败，请刷新' };
        const owned = await this.cgi.callMC('MyMCItems', {});
        if (!current('ranch'))
            return { items: [], error: '牧场账号会话已变化' };
        if (owned.authExpired) {
            this.handleAuthExpired(owned.message);
            return { items: [], error: '牧场授权已过期' };
        }
        const items = ranchShopDecorRows(catalog.data, owned.ok ? owned.data : undefined, this.ranchNowSec()) ?? [];
        return { items, ...(!owned.ok || !Array.isArray(owned.data) ? { error: '牧场装饰有效期未同步，请刷新后购买' } : {}) };
    }
    /** Native cub orders read the shared qword at 0x78dc88, independently of the pasture atlas reward. */
    currentRanchPurchaseCoins() {
        const home = this.lastRawFarm;
        if (home && home !== this.ranchPurchaseFarmHome) {
            this.ranchPurchaseFarmHome = home;
            const user = home.user;
            const { coins } = ranchCubBalances(home);
            if ((!user?.uId || String(user.uId) === this.session.uId) && (experienceInteger(user?.exp) ?? 0) > 0
                && (experienceInteger(home.errorCode) ?? 0) >= 0 && coins !== undefined)
                this.ranchPurchaseCoinBalance = coins;
        }
        return this.ranchPurchaseCoinBalance;
    }
    ranchCubRecovery() {
        return {
            balance: () => ({ coins: this.currentRanchPurchaseCoins(),
                gold: ranchCubBalances(this.lastRawEnter).gold }),
            recover: (reason) => this.handleRanchFundsShortage(reason),
        };
    }
    async buyRanchShop(input) {
        const fail = (message) => ({ ok: false, purchased: 0, message });
        const revision = this.ranchAuthRevision;
        if (this.ranchShopPurchaseRevision === revision)
            return fail('该账号正在处理牧场商店操作，请稍候');
        this.ranchShopPurchaseRevision = revision;
        const sameSession = () => revision === this.ranchAuthRevision && this.session.loggedIn;
        try {
            let result;
            if (input.kind === 'animal') {
                const catalog = await this.shopAnimals(0, this.gamedata.animals.length, false);
                if (catalog.error)
                    return fail(catalog.error);
                const row = catalog.rows.find((row) => row.id === input.id);
                if (!row)
                    return fail('当前账号暂不符合该幼崽的购买条件');
                result = await buyRanchShopAnimal(this.cgi, row, input.count, input.maxUnitPrice, sameSession, this.ranchCubRecovery());
            }
            else {
                if (this.ranchResourceBlock)
                    return fail('当前金币不足，请刷新牧场或补足余额后购买装饰');
                const catalog = await this.shopRanchDecor();
                if (catalog.error)
                    return fail(catalog.error);
                let blocked = false;
                result = await buyRanchShopDecor(this.cgi, catalog.items, input.ids, input.maxPrice, {
                    onReceipt: message => this.log('ranch', message),
                    active: () => sameSession() && !blocked && !this.ranchResourceBlock,
                    onRejected: async (count) => {
                        if (count < 3)
                            return;
                        // The third and every later rejection enter the same one-dispatch recovery routine.
                        const recovery = this.queueRanchRecoverySales();
                        if (recovery) {
                            await recovery;
                            return;
                        }
                        blocked = true;
                        await this.withRanchResourceRound(revision, () => sameSession() && this.canWork('ranch'), async () => {
                            this.pauseRanchResource('购买牧场装饰金币不足');
                            return false;
                        });
                    },
                }, input.occurrences);
            }
            if (revision !== this.ranchAuthRevision)
                return fail('账号会话已变化');
            if (result.authExpired)
                this.handleAuthExpired(result.message);
            if (result.purchased > 0)
                this.noteAction(result.message);
            this.log('ranch', result.message);
            return result;
        }
        finally {
            if (this.ranchShopPurchaseRevision === revision)
                this.ranchShopPurchaseRevision = undefined;
        }
    }
    readCubLocks() {
        const saved = loadOptions(this.accountId, 'cubBagLocks', EMPTY_CUB_LOCKS);
        return { raise: cubLockIds(saved.AnimalsLock), sell: cubLockIds(saved.AnimalsSaleLock) };
    }
    saveCubLock(kind, id, desired) {
        const db = getDb();
        db.exec('BEGIN IMMEDIATE');
        try {
            const lists = this.readCubLocks();
            const locked = desired ?? !lists[kind].has(id);
            if (locked)
                lists[kind].add(id);
            else
                lists[kind].delete(id);
            const document = {
                AnimalsLock: [...lists.raise].map(aId => ({ aId })),
                AnimalsSaleLock: [...lists.sell].map(aId => ({ aId })),
            };
            saveOptions(this.accountId, 'cubBagLocks', document);
            db.exec('COMMIT');
            return locked;
        }
        catch (error) {
            db.exec('ROLLBACK');
            throw error;
        }
    }
    isCubLocked = (kind, id) => this.readCubLocks()[kind].has(id);
    async lockMcCubs(kind, ids, desired) {
        return (await this.updateCubLocks(kind, ids, desired)).message;
    }
    async updateCubLocks(kind, ids, desired, displayedLocks) {
        if (!ids.length)
            return { message: '请先勾选幼崽', changes: [] };
        const revision = this.ranchAuthRevision;
        const stale = () => revision !== this.ranchAuthRevision;
        const changedSession = { message: '账号会话已变化，请刷新背包确认', changes: [] };
        return withRanchStorage(this.cgi, async () => {
            if (stale())
                return changedSession;
            const serverLocked = new Set();
            if (kind === 'sell' && desired === undefined && !displayedLocks) {
                const reply = await this.cgi.getPasturePackage();
                if (stale())
                    return changedSession;
                if (reply.authExpired)
                    this.handleAuthExpired(reply.message);
                const raw = ranchBagRows(reply);
                if (!raw)
                    return { message: reply.message === 'ok' ? '未取得牧场背包' : reply.message, changes: [] };
                for (const row of readRanchCubs(raw, (id) => this.gamedata.animal(id))) {
                    if (row.serverSaleLocked)
                        serverLocked.add(row.id);
                }
            }
            const changes = [];
            let synced = 0;
            const selected = Array.isArray(displayedLocks) ? ids : [...new Set(ids)];
            for (const [index, id] of selected.entries()) {
                const displayed = Array.isArray(displayedLocks) ? displayedLocks[index] : displayedLocks?.has(id);
                const target = desired ?? (displayed !== undefined ? !displayed : serverLocked.has(id) ? false : undefined);
                const locked = this.saveCubLock(kind, id, target);
                changes.push({ id, locked });
                if (kind === 'raise')
                    continue;
                const reply = await this.cgi.setRanchInventoryLock(id, locked, true);
                if (stale())
                    return changedSession;
                const status = this.reportStorageLock('cub', reply, id, locked);
                if (status === 'confirmed')
                    synced++;
                // The desktop handler advances after a parsed object without a result code.
                const missingCode = reply.ok && reply.data !== null && typeof reply.data === 'object'
                    && !Array.isArray(reply.data) && !('code' in reply.data)
                    && !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil && !reply.notFriend;
                if (status === 'stop' && !missingCode)
                    break;
            }
            const locked = changes.filter(change => change.locked).length;
            const message = `本机已保存，锁定 ${locked} 项，解锁 ${changes.length - locked} 项`;
            if (kind === 'raise')
                return { message, changes };
            if (desired !== undefined && changes.length === 1 && synced === 1)
                return { message: desired ? '已锁定' : '已解锁', changes };
            const pending = selected.length - changes.length;
            const remaining = pending ? `，未处理 ${pending} 项` : '';
            return { message: `${message}，服务器确认 ${synced}/${changes.length} 项${remaining}`, changes };
        });
    }
    async mcBagData(tab = 'both', opening = false) {
        const revision = this.ranchAuthRevision;
        const empty = { cubs: [], tools: [] };
        if (!this.session.loggedIn)
            return { ...empty, error: '请先登录牧场' };
        let bag;
        if (opening) {
            await this.warehouseStartup.get('ranch');
            if (revision !== this.ranchAuthRevision || !this.session.loggedIn)
                return { ...empty, error: '账号会话已变化' };
            bag = this.ranchCanClock.latestBag;
        }
        else {
            const reply = await this.cgi.getPasturePackage();
            if (revision !== this.ranchAuthRevision)
                return { ...empty, error: '账号会话已变化' };
            if (reply.authExpired)
                this.handleAuthExpired(reply.message);
            bag = this.ranchCanClock.bagFromReply(reply);
            if (!bag)
                return { ...empty, error: reply.message === 'ok' ? '响应缺少牧场背包列表' : reply.message };
        }
        const rows = bag?.rows ?? [];
        const stock = tab === 'mctools' ? [] : readRanchCubs(rows, (id) => this.gamedata.animal(id));
        let bagCatalog = bag?.catalog;
        // The two native refresh buttons only read MCGetBag. Older combined API requests also load metadata.
        const loadMissingMetadata = !opening && tab === 'both';
        if (loadMissingMetadata && stock.length && !this.ranchAtlas.hasHistory()) {
            const history = await this.cgi.callMC('MCMyHistory', {});
            if (revision !== this.ranchAuthRevision)
                return { ...empty, error: '账号会话已变化' };
            if (history.authExpired) {
                this.handleAuthExpired(history.message);
                return { ...empty, error: history.message };
            }
            if (ranchBagRows(history))
                this.ranchAtlas.rememberHistory(history);
        }
        const toolRows = tab === 'cubs' ? [] : bag?.tools ?? [];
        if (loadMissingMetadata && toolRows.length && !bagCatalog)
            bagCatalog = this.ranchCanClock.toolCatalog;
        if (loadMissingMetadata && toolRows.length && !bagCatalog) {
            const catalog = await this.cgi.callMC('MCTool', {});
            if (revision !== this.ranchAuthRevision)
                return { ...empty, error: '账号会话已变化' };
            if (catalog.authExpired) {
                this.handleAuthExpired(catalog.message);
                return { ...empty, error: catalog.message };
            }
            bagCatalog = this.ranchCanClock.catalogFromReply(catalog);
        }
        const tools = toolRows.map(({ id, num }) => {
            const tool = bagCatalog?.get(id);
            return { id, num, name: tool?.name ?? '', desc: tool?.desc ?? '' };
        });
        if (!stock.length)
            return { cubs: [], tools };
        const locks = this.readCubLocks();
        const cubs = stock.map((row) => {
            const animal = this.gamedata.animal(row.id);
            const stars = animal ? this.ranchAtlas.stars(animal) : undefined;
            const saleLocked = locks.sell.has(row.id) || row.serverSaleLocked;
            // The catalog initializes species +0x80 to "(未点亮)" before the history request.
            return { ...row, stars, bookLit: this.ranchAtlas.isLit(row.id) ?? (animal ? false : null),
                raiseLocked: locks.raise.has(row.id), saleLocked, lock: saleLocked };
        });
        return { cubs, tools };
    }
    async cubSaleOptions(owned, opening = false) {
        const revision = this.ranchAuthRevision;
        if (!this.session.loggedIn)
            return { rows: [], error: '请先登录牧场' };
        if (opening) {
            await this.warehouseStartup.get('ranch');
            if (revision !== this.ranchAuthRevision || !this.session.loggedIn)
                return { rows: [], error: '账号会话已变化' };
            return this.cubSaleOptionRows(owned, this.ranchCanClock.latestBag?.rows ?? []);
        }
        const [catalog, history, bag] = await Promise.all([this.cgi.getAnimals(), this.cgi.callMC('MCMyHistory', {}), this.cgi.getPasturePackage()]);
        if (revision !== this.ranchAuthRevision || !this.session.loggedIn)
            return { rows: [], error: '账号会话已变化' };
        const expired = [catalog, history, bag].find((reply) => reply.authExpired);
        if (expired)
            this.handleAuthExpired(expired.message);
        if (!catalog.ok || !Array.isArray(catalog.data) || !history.ok || !Array.isArray(history.data) || expired) {
            return { rows: [], error: expired?.message ?? '未取得牧场图鉴，暂时无法确认三星幼崽' };
        }
        this.ranchAtlas.rememberCatalog(catalog.data, this.gamedata.animals, this.ranchNowSec());
        this.ranchAtlas.rememberHistory(history);
        const raw = ranchBagRows(bag);
        if (owned && !raw)
            return { rows: [], error: '未取得牧场背包' };
        return this.cubSaleOptionRows(owned, raw);
    }
    async ranchProductSaleSnapshot(owned) {
        const { items, error } = await this.storageSnapshot('product');
        if (error)
            return { rows: [], error };
        if (owned) {
            return { rows: items.map(({ id, name, level, num, ranchRow }) => ({
                    id, name, level, extra: `库存 ${num}`, rowKey: ranchRow ?? String(id),
                })) };
        }
        // 0x690ef8 visits the sorted species catalog, taking the first match in the sorted warehouse.
        const quantity = new Map();
        for (const { id, num } of items) {
            if (!quantity.has(id))
                quantity.set(id, num);
        }
        const { ordered } = ranchSpeciesCatalog(this.gamedata.animals);
        return { rows: ordered.flatMap((animal, index) => {
                const level = this.ranchAtlas.bagLevel(animal.id) ?? animal.level ?? 0;
                return [[animal.id + 10_000, animal.name], [animal.id, animal.productName ?? '']].map(([id, name], kind) => ({
                    id, name, level, extra: `库存 ${quantity.get(id) ?? 0}`, rowKey: `${index}:${kind}`,
                }));
            }) };
    }
    cubSaleOptionRows(owned, raw) {
        const bagLevels = new Map();
        const cubs = [];
        for (const row of raw ?? []) {
            const cub = ranchCubStock(row);
            if (!cub)
                continue;
            const level = ranchInventoryInt32(row.lv);
            bagLevels.set(cub.id, level);
            cubs.push({ ...cub, level });
        }
        const quantity = new Map();
        for (const cub of desktopDescendingLevels(cubs)) {
            if (!quantity.has(cub.id))
                quantity.set(cub.id, cub.num);
        }
        return {
            rows: ranchSpeciesCatalog(this.gamedata.animals).ordered
                .filter((animal) => (!owned || quantity.has(animal.id)) && this.ranchAtlas.hasThreeStars(animal))
                .map(({ id, name, level }) => ({ id, name, level: this.ranchAtlas.bagLevel(id) ?? bagLevels.get(id) ?? level ?? 0,
                extra: raw ? `三星 · 库存 ${quantity.get(id) ?? 0}` : '三星 · 库存未知' })),
        };
    }
    async sellMcCubs(items, saleAll = false) {
        return (await this.sellCubBagSelection(items, saleAll, false)).message;
    }
    async sellCubBagSelection(items, saleAll, fromWindow) {
        if (!fromWindow && !saleAll && !items.length)
            return { message: '请先勾选要卖出的幼崽' };
        const revision = this.ranchAuthRevision;
        const active = () => this.session.loggedIn && revision === this.ranchAuthRevision;
        if (!active())
            return { message: '请先登录牧场' };
        const changed = { message: '账号会话已变化，请刷新背包确认' };
        return this.withRanchCubSale(async () => {
            if (!active())
                return changed;
            if (saleAll) {
                const reply = fromWindow
                    ? await this.runRanchWindowSale(active, () => this.cgi.callMC('SaleAllCub', { type: 0 }))
                    : await this.cgi.callMCOnce('SaleAllCub', { type: 0 });
                if (!active() || !reply)
                    return changed;
                if (reply.authExpired)
                    this.handleAuthExpired(reply.message);
                const coins = ranchInventoryInt32(reply.data?.money);
                // 0x6e38c9 branches to the success log only when the reply contains positive money.
                const status = ranchSaleStatus(reply, true);
                if (status !== 'confirmed') {
                    const reason = ranchSaleError(reply);
                    if (status === 'rejected' && reason)
                        this.log('ranch', reason);
                    return { message: reason || '未确认全部卖出幼崽', stopped: status === 'stop' ? reply : undefined };
                }
                this.noteAction('全部卖出幼崽');
                this.log('ranch', `一键回收幼崽成功 金币+${coins}`);
                return { message: `已确认全部卖出幼崽，金币 +${coins}` };
            }
            if (!items.length)
                return { message: '' };
            let stock;
            if (!fromWindow) {
                const reply = await this.cgi.getPasturePackage();
                if (!active())
                    return changed;
                if (reply.authExpired)
                    this.handleAuthExpired(reply.message);
                const raw = ranchBagRows(reply);
                if (!raw)
                    return { message: reply.message === 'ok' ? '未取得牧场背包' : reply.message, stopped: reply };
                stock = readRanchCubs(raw, (id) => this.gamedata.animal(id));
            }
            const sell = () => sellRanchCubs(this.cgi, stock, items, {
                locked: this.isCubLocked, active, nativeSale: fromWindow, logSale: message => this.log('ranch', message),
            });
            const result = fromWindow ? await this.runRanchWindowSale(active, sell) : await sell();
            if (!active() || !result)
                return changed;
            if (result.stopped?.authExpired)
                this.handleAuthExpired(result.stopped.message);
            if (result.confirmed)
                this.noteAction('卖出选中幼崽');
            const message = [`已确认卖出 ${result.confirmed} 项幼崽`, result.coins ? `金币 +${result.coins}` : '',
                result.skipped ? `跳过 ${result.skipped} 项已锁定或库存不足的幼崽` : '', result.refused,
                result.unconfirmed ? `${result.unconfirmed} 项出售结果未确认` : '',
                result.stopped && (ranchSaleError(result.stopped) || '出售中止，请刷新背包确认')].filter(Boolean).join('，');
            this.log('ranch', message);
            return { message, stopped: result.stopped };
        }, fromWindow);
    }
    async raiseMcCub(cId, num = 1) {
        if (!this.session.loggedIn)
            return '请先登录牧场';
        const revision = this.ranchAuthRevision;
        const owner = this.session.uId || this.session.qq;
        const active = () => revision === this.ranchAuthRevision && this.session.loggedIn && owner === (this.session.uId || this.session.qq);
        return withRanchStorage(this.cgi, async () => {
            if (!active())
                return '账号会话已变化，请刷新背包确认';
            if (this.isCubLocked('raise', cId))
                return '幼崽已锁定放养';
            const r = await this.cgi.mcRaiseCub(cId, num, owner);
            if (!active())
                return '账号会话已变化，请刷新背包确认';
            if (r.authExpired)
                this.handleAuthExpired(r.message);
            if (confirmedExperienceWrite(r))
                this.noteAction(`放养幼崽#${cId}`);
            const recovery = ranchProductRecoveryMessage(r);
            const message = recovery ? `${r.message}，${recovery}` : r.message;
            if (r.ranchProductRecovery === 'collected')
                this.noteAction('已补收牧场副产品');
            this.log('ranch', `放养幼崽 #${cId} × ${num}：${message}`);
            return message;
        });
    }
    async toggleStorageLock(tab, itemId, lock) {
        if (tab === 'made')
            return '加工坊成品没有仓库锁定操作';
        if (tab === 'cub')
            return this.lockMcCubs('sell', [itemId], lock);
        const revision = this.ranchAuthRevision;
        const staleProduct = () => tab === 'product' && (revision !== this.ranchAuthRevision || !this.session.loggedIn);
        return this.withStorageWork(tab, async () => {
            if (staleProduct())
                return '账号会话已变化，请刷新仓库确认';
            const reply = await this.writeStorageLock(tab, itemId, lock);
            if (staleProduct())
                return '账号会话已变化，请刷新仓库确认';
            return this.reportStorageLock(tab, reply, itemId, lock) === 'confirmed'
                ? (lock ? '已锁定' : '已解锁') : this.storageLockMessage(reply);
        });
    }
    withFruitStorageWork(run) {
        const pending = this.fruitStorageWork.then(run);
        this.fruitStorageWork = pending.then(() => { }, () => { });
        return pending;
    }
    storageLockMessage(reply) {
        const data = reply.data;
        return (typeof data?.direction === 'string' && data.direction) || ranchSaleError(reply) || '服务器未确认';
    }
    withStorageWork(tab, run) {
        if (tab === 'crop')
            return this.withFruitStorageWork(run);
        return tab === 'fish' ? withFishStorage(this.cgi, run) : withRanchStorage(this.cgi, run);
    }
    writeStorageLock(tab, id, locked) {
        if (tab === 'crop')
            return this.cgi.setFarmFruitLock(id, locked);
        if (tab === 'fish')
            return this.cgi.setFarmFishLock(id, locked);
        return this.cgi.setRanchInventoryLock(id, locked, false);
    }
    reportStorageLock(tab, reply, id, locked) {
        if (reply.authExpired)
            this.handleAuthExpired(reply.message);
        const label = { crop: '果实', fish: '成鱼', product: '副产品', cub: '幼崽' }[tab];
        const action = `${locked ? '锁定' : '解锁'}${label} #${id}`;
        const status = storageWriteStatus(reply);
        const confirmed = status === 'confirmed';
        if (confirmed)
            this.noteAction(action);
        this.log(tab === 'product' || tab === 'cub' ? 'ranch' : 'farm', `${action}：${confirmed ? '已确认' : this.storageLockMessage(reply)}`);
        return status;
    }
    async toggleStorageSelection(tab, requested) {
        return (await this.toggleStorageSelectionChanges(tab, requested)).message;
    }
    async toggleStorageSelectionChanges(tab, requested) {
        const label = { crop: '果实', fish: '成鱼', product: '副产品' }[tab];
        const unchanged = (message) => ({ message, changes: [] });
        if (!requested.length)
            return unchanged(`请先选中${label}`);
        const revision = this.ranchAuthRevision;
        const active = () => revision === this.ranchAuthRevision && this.session.loggedIn;
        if (!active())
            return unchanged('请先登录账号');
        return this.withStorageWork(tab, async () => {
            if (!active())
                return unchanged('账号会话已变化');
            const fromWindow = tab === 'product' && requested.every(row => typeof row.displayLocked === 'boolean');
            let rows;
            if (fromWindow) {
                rows = requested.map(row => ({ ...row, state: row.displayLocked ? '已锁定' : '可出售' }));
            }
            else {
                const storage = await this.storageData(tab);
                if (!active())
                    return unchanged('账号会话已变化，请刷新仓库');
                if (storage.error)
                    return unchanged(storage.error);
                rows = selectStorageRows(storage.items, requested, tab === 'product' ? ranchStorageKey : undefined);
            }
            if (!rows.length)
                return unchanged(`选中的${label}已不在仓库中`);
            const changes = [];
            const confirmedChanges = [];
            let locked = 0;
            let unlocked = 0;
            let stopped = false;
            for (const row of rows) {
                const lock = row.state !== '已锁定';
                const reply = await this.writeStorageLock(tab, row.id, lock);
                if (!active())
                    return unchanged('账号会话已变化，请刷新仓库确认');
                const status = this.reportStorageLock(tab, reply, row.id, lock);
                if (!active())
                    return unchanged('账号会话已变化，请刷新仓库确认');
                const change = { id: row.id, buyway: row.buyway, ...(row.ranchRow && { ranchRow: row.ranchRow }), ...(row.occurrence && { occurrence: row.occurrence }), locked: lock };
                // The pasture window flips the row marker when the call returns after a business rejection.
                const missingProductCode = tab === 'product' && reply.ok && reply.data !== null && typeof reply.data === 'object'
                    && !Array.isArray(reply.data) && !('code' in reply.data)
                    && !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil && !reply.notFriend;
                if (status === 'confirmed' || missingProductCode ||
                    (tab === 'product' && status === 'rejected' && !reply.notFriend && !reply.httpStatus))
                    changes.push(change);
                if (status === 'confirmed') {
                    confirmedChanges.push(change);
                    if (lock)
                        locked++;
                    else
                        unlocked++;
                }
                if (status === 'stop' && !missingProductCode) {
                    stopped = true;
                    break;
                }
            }
            for (const change of confirmedChanges)
                this.cacheConfirmedStorageLock(tab, change);
            return {
                message: `锁定 ${locked} 项，解锁 ${unlocked} 项（确认 ${locked + unlocked}/${rows.length} 项）${stopped ? '，同步中止，请刷新仓库确认' : ''}`,
                changes,
            };
        });
    }
    cacheConfirmedStorageLock(tab, { id, buyway, ranchRow, occurrence, locked }) {
        const key = tab === 'product' ? tab : `${tab}:buyway=${buyway ?? 0}`;
        const items = this.cachedStorage.get(key);
        if (!items)
            return;
        this.cachedStorage.set(key, items.map((row) => row.id === id && row.ranchRow === ranchRow && (row.occurrence ?? 0) === (occurrence ?? 0)
            ? { ...row, state: locked ? '已锁定' : '可出售' } : row));
        if (tab !== 'product')
            this.cachedStorage.delete(tab);
    }
    readSeedBagLocks() {
        // Share the snapshot within a synchronous catalogue scan, then pick up external imports.
        if (!this.seedBagLocks) {
            this.seedBagLocks = new DesktopSeedBagLocks(loadOptions(this.accountId, 'seedBagLocks', EMPTY_SEED_LOCKS));
            queueMicrotask(() => { this.seedBagLocks = undefined; });
        }
        return this.seedBagLocks;
    }
    isDesktopSeedLocked = (kind, id) => this.readSeedBagLocks().has(kind, id);
    withSeedBagWork(run) {
        const pending = this.seedBagWork.then(run);
        this.seedBagWork = pending.then(() => { }, () => { });
        return pending;
    }
    rememberFarmBagBook(reply) {
        if (!this.session.loggedIn || essenceBlocked(reply))
            return this.farmBagLitSeeds;
        const history = seedMixHistory(experienceReply(reply));
        if (!history)
            return this.farmBagLitSeeds;
        const lit = this.farmBagLitSeeds ??= new Set();
        // 0x707dac leaves an existing atlas marker untouched on zero or absent counts.
        for (const [id, count] of history)
            if (count !== null && count > 0)
                lit.add(id);
        return lit;
    }
    rememberSeedSalePrices(reply) {
        const rows = readFishBag(reply);
        if (!rows)
            return;
        const prices = this.farmSeedSalePrices ??= new Map();
        const locks = new Map();
        for (const row of rows) {
            const id = ranchInventoryInt32(row.cId);
            if (ranchInventoryInt64(row.type) !== 1n || id <= 0)
                continue;
            const price = ranchOptionalInt32(row.price);
            if (price !== undefined && price >= 0)
                prices.set(id, price);
            else
                prices.delete(id);
            const lock = ranchOptionalInt64(row.isLock);
            locks.set(id, lock === undefined ? undefined : lock === 1n);
        }
        return { prices, locks };
    }
    async bagData(includeBook = true) {
        const empty = { seeds: [], fry: [], tools: [], fishtools: [] };
        const revision = this.ranchAuthRevision;
        if (!this.session.loggedIn)
            return { ...empty, error: '请先登录农场' };
        const us = await this.cgi.getUserSeed(true);
        if (revision !== this.ranchAuthRevision)
            return { ...empty, error: '账号会话已变化' };
        if (us.authExpired)
            this.handleAuthExpired(us.message);
        const raw = readFishBag(us);
        if (!raw)
            return { ...empty, error: us.message === 'ok' ? '农场背包未读取成功' : us.message || '农场背包未读取成功' };
        // 0x6fc5f0 loads inventory before GetBag, which supplies prices and sale locks.
        const priceReply = await this.cgi.getBagSeedPrices();
        if (revision !== this.ranchAuthRevision)
            return { ...empty, error: '账号会话已变化' };
        if (priceReply.authExpired) {
            this.handleAuthExpired(priceReply.message);
            return { ...empty, error: priceReply.message };
        }
        const metadata = this.rememberSeedSalePrices(priceReply);
        if (!this.farmBagTools && raw.some((row) => [3, 24].includes(experienceInteger(row.type) ?? 0))) {
            const catalogReply = await this.cgi.getTools();
            if (revision !== this.ranchAuthRevision)
                return { ...empty, error: '账号会话已变化' };
            if (catalogReply.authExpired) {
                this.handleAuthExpired(catalogReply.message);
                return { ...empty, error: catalogReply.message };
            }
            const catalog = readFishBag(catalogReply);
            if (catalog) {
                this.farmBagTools = new Map(catalog.flatMap((row) => {
                    const type = experienceInteger(row.type);
                    const id = experienceInteger(row.tId);
                    return (type === 3 || type === 24) && id && id > 0 && typeof row.tName === 'string'
                        ? [[`${type}:${id}`, { name: row.tName, desc: typeof row.depict === 'string' ? row.depict : '' }]]
                        : [];
                }));
            }
        }
        const bag = { seeds: [], fry: [], tools: [], fishtools: [] };
        for (const rec of raw) {
            const type = experienceInteger(rec.type);
            const seed = ranchInventoryInt32(rec.type) === 1 || (type === undefined && 'cId' in rec);
            const count = rec.amount ?? rec.num ?? rec.count;
            const amount = seed ? ranchOptionalInt32(count) : experienceInteger(count);
            if (amount === undefined || amount < 0)
                continue;
            if (seed) {
                const id = ranchInventoryInt32(rec.cId ?? rec.id ?? rec.seedId);
                if (id <= 0)
                    continue;
                const crop = this.gamedata.crop(id);
                const lock = ranchInventoryInt32(rec.isLock ?? rec.lock);
                bag.seeds.push({
                    id,
                    name: crop?.name ?? String(rec.cName ?? rec.name ?? `种子#${id}`),
                    num: amount,
                    lockSell: this.isDesktopSeedLocked('sell', id),
                    lockPlant: this.isDesktopSeedLocked('plant', id),
                    serverSaleLocked: metadata?.locks.get(id) ?? ((lock & 1) !== 0),
                    serverPlantLocked: (lock & 2) !== 0,
                    level: crop?.level ?? experienceInteger(rec.level) ?? 0,
                    price: metadata?.prices.get(id) ?? null,
                    bookLit: this.farmBagLitSeeds?.has(id) ?? null,
                    score: crop ? crop.assessmentScore ?? 0 : null,
                    ...this.gamedata.cropShopTags(id),
                    pasture: Boolean(crop?.pastureFood),
                });
            }
            else if (type === 23) {
                const id = experienceInteger(rec.fId);
                if (!id || id < 0)
                    continue;
                const fish = this.gamedata.fish(id);
                bag.fry.push({ id, name: fish?.name ?? `鱼苗#${id}`, level: fish?.level ?? null, score: fish?.score ?? null, num: amount });
            }
            else if (type === 3 || type === 24) {
                const id = experienceInteger(type === 24 ? rec.fId ?? rec.tId ?? rec.id : rec.tId ?? rec.id);
                if (!id || id < 0)
                    continue;
                const metadata = this.farmBagTools?.get(`${type}:${id}`);
                const rows = type === 24 ? bag.fishtools : bag.tools;
                rows.push({
                    id,
                    name: String(metadata?.name ?? rec.tName ?? rec.cName ?? rec.name ?? `${type === 24 ? '鱼食' : '化肥'}#${id}`),
                    num: amount,
                    desc: String(metadata?.desc ?? rec.depict ?? rec.tDesc ?? ''),
                });
            }
        }
        if (includeBook && !this.farmBagLitSeeds && bag.seeds.length) {
            const history = await this.cgi.getAllInfo();
            if (revision !== this.ranchAuthRevision)
                return { ...empty, error: '账号会话已变化' };
            if (history.authExpired) {
                this.handleAuthExpired(history.message);
                return { ...empty, error: history.message };
            }
            const lit = this.rememberFarmBagBook(history);
            if (lit)
                for (const seed of bag.seeds)
                    seed.bookLit = lit.has(seed.id);
        }
        return { ...bag, seeds: desktopDescendingLevels(bag.seeds), fry: desktopDescendingLevels(bag.fry) };
    }
    refreshWorkshopStorage() {
        return this.storageData('made', true, this.workshopAutoSale(true));
    }
    enableWarehouseStartup() {
        this.warehouseStartupEnabled = true;
    }
    initializeWarehouse(domain) {
        if (!this.warehouseStartupEnabled || this.warehouseStartup.has(domain))
            return;
        const enabled = () => domain === 'farm' ? this.global.loginFarm : this.global.loginRanch;
        const revision = this.ranchAuthRevision;
        const active = () => enabled() && this.session.loggedIn && revision === this.ranchAuthRevision;
        if (!active())
            return;
        // The first self home reads stock in 0x6fcfe0 (farm) and 0x6a5128 (pasture).
        const tabs = domain === 'farm' ? ['crop', 'made', 'fish'] : ['product'];
        const task = withAutomaticWork((channel) => channel === domain && active(), async () => {
            for (const tab of tabs) {
                if (!active())
                    break;
                if (tab === 'made')
                    await this.storageData(tab, false);
                else {
                    await this.withStorageWork(tab, async () => {
                        if (tab === 'product' && active()) {
                            // 0x6a550c reads the bag immediately before the product warehouse.
                            const bag = await this.cgi.getPasturePackage();
                            if (!active() || !this.checkRanchSpriteReply(revision, bag))
                                return;
                            this.ranchCanClock.bagFromReply(bag);
                        }
                        if (active())
                            await this.storageData(tab, false);
                    });
                }
            }
        }).catch((error) => {
            if (error instanceof AutomaticWorkSuspended && this.warehouseStartup.get(domain) === task) {
                this.warehouseStartup.delete(domain);
            }
            if (active() && !(error instanceof AutomaticWorkSuspended))
                this.log(domain, `仓库预读失败：${error}`);
        });
        this.warehouseStartup.set(domain, task);
    }
    async storageSnapshot(tab) {
        const revision = this.ranchAuthRevision;
        if (tab !== 'stone') {
            await this.warehouseStartup.get(tab === 'product' ? 'ranch' : 'farm');
        }
        if (revision !== this.ranchAuthRevision || !this.session.loggedIn)
            return { items: [], error: '账号会话未就绪' };
        if (tab === 'stone')
            return { items: this.deepSeaStorageRows() };
        if (tab === 'crop' || tab === 'fish')
            return { items: this.mergedStorage(tab) };
        if (tab === 'made') {
            const rows = this.farmEngine.workshopStock.cachedRows;
            if (rows)
                return { items: this.workshopStorageItems(rows) };
        }
        return { items: this.cachedStorage.get(tab) ?? [] };
    }
    refreshStorage(tab) {
        const revision = this.ranchAuthRevision;
        return this.withStorageWork(tab, () => this.session.loggedIn && revision === this.ranchAuthRevision
            ? this.storageData(tab)
            : Promise.resolve({ items: [], error: '账号会话未就绪' }));
    }
    rememberStoragePartition(tab, rows, buyway) {
        this.cachedStorage.set(`${tab}:buyway=${buyway ?? 0}`, rows);
        this.cachedStorage.delete(tab);
    }
    mergedStorage(tab) {
        const cache = this.cachedStorage.get(tab);
        if (cache)
            return cache;
        const ordinary = this.cachedStorage.get(`${tab}:buyway=0`) ?? [];
        const purchased = this.cachedStorage.get(`${tab}:buyway=1`) ?? [];
        // 0x6ff314 and 0x7046f8 sort the merged warehouse before the form consumes it.
        const items = desktopDescendingLevels([...ordinary, ...purchased]);
        this.cachedStorage.set(tab, items);
        return items;
    }
    workshopStorageReply(stock) {
        if (stock.authExpired)
            this.handleAuthExpired(stock.authExpired);
        for (const receipt of stock.receipts)
            this.log('farm', receipt);
        const error = stock.errors.length ? stock.errors.join('。') : undefined;
        return { items: stock.rows && this.workshopStorageItems(stock.rows), error };
    }
    workshopStorageItems(rows) {
        const items = rows.map(({ id, quantity, occurrence, locked, raw }) => {
            const meta = this.gamedata.recipe(id);
            return {
                id, ...(occurrence && { occurrence }), num: quantity, name: String(meta?.name ?? raw.name ?? `成品#${id}`),
                price: meta?.sellPrice ?? experienceInteger(raw.price) ?? 0, level: meta?.level ?? 0,
                state: locked ? '已锁定' : '可出售', desc: meta?.desc,
            };
        });
        this.cachedStorage.set('made', items);
        return items;
    }
    async storageData(tab, bypassCooldown = true, autoSale) {
        const revision = this.ranchAuthRevision;
        const sameSession = () => revision === this.ranchAuthRevision;
        const sessionChanged = { items: [], error: '账号会话已变化，请重新打开仓库' };
        if (tab === 'crop') {
            const r = await this.cgi.getUserCrop(bypassCooldown);
            if (!sameSession())
                return sessionChanged;
            if (r.authExpired)
                this.handleAuthExpired(r.message);
            if (!experienceReply(r) || r.banUntil || r.freqCooldownUntil) {
                return { items: this.mergedStorage(tab), error: r.message || '读取果实仓库失败' };
            }
            const regular = readFarmFruitRows(r.data, this.gamedata);
            if (!regular)
                return { items: this.mergedStorage(tab), error: '响应缺少果实列表' };
            // 0x6ff420 appends a second GetStorage response using buyway=1.
            const extra = await this.cgi.getUserCrop(bypassCooldown, 1);
            if (!sameSession())
                return sessionChanged;
            if (extra.authExpired)
                this.handleAuthExpired(extra.message);
            if (!sameSession())
                return sessionChanged;
            const purchased = experienceReply(extra) && !extra.banUntil && !extra.freqCooldownUntil
                ? readFarmFruitRows(extra.data, this.gamedata, 1) : undefined;
            this.rememberStoragePartition(tab, regular);
            if (purchased)
                this.rememberStoragePartition(tab, purchased, 1);
            const error = purchased ? undefined : `读取购入果实失败：${extra.ok ? '响应缺少果实列表' : extra.message || '未取得响应'}`;
            return { items: this.mergedStorage(tab), error };
        }
        if (tab === 'made') {
            // 0x688ac8 opens the list from the stock cache; 0x688d08 explicitly rereads it.
            const reader = this.farmEngine.workshopStock;
            if (!autoSale && reader.cachedRows)
                return { items: this.workshopStorageItems(reader.cachedRows) };
            const stock = await reader.read(this.cgi, bypassCooldown, autoSale);
            if (!sameSession())
                return sessionChanged;
            const { items, error } = this.workshopStorageReply(stock);
            return { items: items ?? this.cachedStorage.get(tab) ?? [], error };
        }
        if (tab === 'stone') {
            return this.storageSnapshot(tab);
        }
        if (tab === 'fish') {
            const { regular, purchased, failure } = await readFishStorage(this.cgi, this.gamedata, bypassCooldown, sameSession);
            if (!sameSession())
                return sessionChanged;
            if (failure?.authExpired)
                this.handleAuthExpired(failure.message);
            if (!sameSession())
                return sessionChanged;
            const reason = failure?.ok ? '响应缺少成鱼列表' : failure?.message || '未取得响应';
            if (!regular)
                return { items: this.mergedStorage(tab), error: `读取成鱼仓库失败：${reason}` };
            this.rememberStoragePartition(tab, regular);
            if (purchased)
                this.rememberStoragePartition(tab, purchased, 1);
            return { items: this.mergedStorage(tab), error: purchased ? undefined : `读取购入成鱼失败：${reason}` };
        }
        // tab === 'product'（牧场副产品）
        const r = await this.cgi.getPastureRepertory(bypassCooldown);
        if (!sameSession())
            return sessionChanged;
        if (r.authExpired)
            this.handleAuthExpired(r.message);
        const items = this.rememberRanchStorage(r);
        if (!items)
            return { items: this.cachedStorage.get(tab) ?? [], error: r.ok ? '响应缺少牧场仓库列表' : r.message || '读取牧场仓库失败' };
        return { items };
    }
    rememberRanchStorage(reply) {
        const observed = this.ranchStorageReceipts.get(reply);
        if (observed)
            return observed;
        const items = readRanchStorage(reply, id => this.gamedata.animal(id));
        if (items) {
            this.ranchStorageReceipts.set(reply, items);
            this.cachedStorage.set('product', items);
            this.ranchProductStockNeedsRead = false;
        }
        return items;
    }
    async buySeed(seedId, num) {
        const r = await this.cgi.buySeed(seedId, num);
        if (r.authExpired)
            this.handleAuthExpired(r.message);
        if (!r.ok && /金币不足|点券不足|余额不足/.test(r.raw)) {
            this.strike(STATE_TEXT.striking);
        }
        this.noteAction(`购买种子${seedId}×${num}`);
        this.log('farm', `购买种子：${r.message}`);
        return r.message;
    }
    async sellSeeds(items) {
        return this.withSeedBagWork(async () => {
            const requested = new Map();
            for (const item of items) {
                if (!item || !Number.isSafeInteger(item.id) || !Number.isSafeInteger(item.num) || item.id <= 0 || item.num <= 0)
                    continue;
                requested.set(item.id, (requested.get(item.id) ?? 0) + item.num);
            }
            if (!requested.size)
                return '请先勾选有效的种子';
            if (Array.from(requested.keys()).every((id) => this.isDesktopSeedLocked('sell', id)))
                return '所选种子已锁定出售';
            const { seeds } = await this.bagData(false);
            const byId = new Map(seeds.map((seed) => [seed.id, seed]));
            let confirmed = 0;
            let skipped = 0;
            let lastMessage = '';
            for (const [id, wanted] of requested) {
                const seed = byId.get(id);
                if (!seed || seed.num <= 0 || seed.serverSaleLocked || this.isDesktopSeedLocked('sell', id)) {
                    skipped++;
                    continue;
                }
                const reply = await this.cgi.sellFarmSeed(id, Math.min(seed.num, wanted));
                lastMessage = reply.message;
                if (reply.authExpired)
                    this.handleAuthExpired(reply.message);
                if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil)
                    break;
                if (!confirmedExperienceWrite(reply)) {
                    const data = reply.data;
                    const outcome = experienceInteger(data?.code ?? data?.ecode ?? data?.errorCode);
                    if (outcome === undefined || outcome === -10000)
                        break;
                    continue;
                }
                confirmed++;
                this.noteAction(`卖出种子 #${id}`);
            }
            const summary = confirmed ? `已确认卖出 ${confirmed} 种种子` : '没有确认卖出的种子';
            const message = [summary, skipped ? `跳过 ${skipped} 种已锁定或库存不可用的种子` : '', lastMessage === 'ok' ? '' : lastMessage]
                .filter(Boolean).join('，');
            this.log('farm', message);
            return message;
        });
    }
    async sellWorkshopStorage(selected) {
        const revision = this.ranchAuthRevision;
        const active = () => revision === this.ranchAuthRevision && this.session.loggedIn;
        if (!active())
            return { message: '请先登录农场' };
        const block = this.farmResourceBlock;
        const result = await this.farmEngine.workshopStock.sellSelected(this.cgi, selected, {
            active, autoSale: this.workshopAutoSale(true),
        });
        if (!active())
            return { message: '农场会话已变更，请刷新仓库确认' };
        if (result.authExpired)
            this.handleAuthExpired(result.authExpired);
        if (result.sold.length && active())
            this.noteAction('卖出选中成品');
        for (const receipt of result.receipts)
            this.log('farm', receipt);
        const refresh = result.refresh;
        const view = refresh && this.workshopStorageReply(refresh);
        // 0x6890ca enters the recovery routine after the post-sale warehouse read.
        if (refresh?.rows && !refresh.stopped && !refresh.uncertain && active() && block === this.farmResourceBlock
            && this.resumeFarmResource() && this.canWork('farm'))
            void this.smallLoop(['farm'], true);
        const message = [`已确认卖出 ${result.sold.length} 项成品`,
            result.skipped ? `跳过 ${result.skipped} 项库存不可用的成品` : '', ...result.errors,
            refresh?.sold.length ? `自动出售 ${refresh.sold.length} 项超额成品` : '',
            view?.error ? `仓库回读：${view.error}` : '',
        ].filter(Boolean).join('，');
        this.log('farm', message);
        return { items: view?.items, message };
    }
    async sellStorageCategory(tab, selected, fullRanchSelectionConfirmed = false) {
        return (await this.sellWarehouseStorage(tab, selected, fullRanchSelectionConfirmed)).message;
    }
    async sellWarehouseStorage(tab, selected, fullRanchSelectionConfirmed = false, fromRanchWindow = false) {
        if (tab === 'made')
            return this.sellWorkshopStorage(selected);
        const emptyFarmSelection = selected?.length === 0 && (tab === 'crop' || tab === 'fish');
        if (selected?.length === 0 && !emptyFarmSelection)
            return { message: '请先选中要出售的库存' };
        if (tab === 'stone')
            return { message: '深海探险矿石不支持直接出售' };
        const revision = this.ranchAuthRevision;
        const active = () => revision === this.ranchAuthRevision && this.session.loggedIn;
        if (!active())
            return { message: '请先登录账号' };
        const changed = { message: '账号会话已变化，请刷新仓库确认' };
        return this.withStorageWork(tab, async () => {
            if (!active())
                return changed;
            const farmBlock = this.farmResourceBlock;
            const ranchBlock = this.ranchResourceBlock;
            // The pasture list stores the displayed quantity on each row until the window is refreshed.
            const stock = (tab === 'product' && (!selected || fromRanchWindow)) || emptyFarmSelection
                ? { items: [] } : await this.storageData(tab);
            if (!active())
                return changed;
            if (stock.error)
                return { message: stock.error };
            const finish = async (message, stopped, receiptLogged = false) => {
                if (!active())
                    return changed;
                if (stopped?.authExpired)
                    this.handleAuthExpired(stopped.message);
                if (!active())
                    return changed;
                // The desktop's sale handlers reread their own warehouse before releasing the operation.
                const canReload = !stopped || (tab === 'product' ? ranchSaleCanContinue(stopped)
                    : !stopped.authExpired && !stopped.banUntil && !stopped.freqCooldownUntil);
                const read = canReload ? await this.storageData(tab, false).catch(() => ({ items: [], error: '未取得响应' })) : undefined;
                if (!active())
                    return changed;
                const items = read?.error ? undefined : read?.items;
                if (read?.error)
                    message += `，仓库回读：${read.error}`;
                const domain = tab === 'product' ? 'ranch' : 'farm';
                if (!receiptLogged || read?.error)
                    this.log(domain, message);
                if (items && !stopped) {
                    const resumed = tab === 'product'
                        ? this.ranchResourceBlock === ranchBlock && this.resumeRanchResource()
                        : this.farmResourceBlock === farmBlock && this.resumeFarmResource();
                    if (resumed && this.canWork(domain))
                        void this.smallLoop([domain], true);
                }
                return { message, items };
            };
            if (tab === 'fish') {
                const result = await sellFishStorage(this.cgi, this.gamedata, stock.items, selected, active);
                if (result.confirmed && active())
                    this.noteAction('卖出选中成鱼');
                const message = [`已确认卖出 ${result.confirmed} 项成鱼`,
                    result.skipped ? `跳过 ${result.skipped} 项已锁定或库存不可用的成鱼` : '',
                    result.stopped ? '出售中止，部分结果未确认' : ''].filter(Boolean).join('，');
                return finish(message, result.stopped);
            }
            if (tab === 'crop') {
                const result = await sellFarmFruitSelection(this.cgi, this.gamedata, stock.items, selected, {
                    active, onLocked: (id) => this.removeLockedFruitFromSale(id, revision),
                });
                if (result.confirmed && active())
                    this.noteAction('卖出选中果实');
                const message = [`已确认卖出 ${result.confirmed} 项果实`,
                    result.skipped ? `跳过 ${result.skipped} 项已锁定或库存不可用的果实` : '',
                    result.seasonSkipped ? `跳过 ${result.seasonSkipped} 项当期节气或节气状态未确认的果实` : '',
                    result.stopped ? '出售中止，部分结果未确认' : ''].filter(Boolean).join('，');
                return finish(message, result.stopped ? result.reply : undefined);
            }
            const uId = this.session.uId || String(this.lastRawFarm?.user?.uId ?? '');
            if (!uId)
                return { message: '账号尚未同步完成，请稍后重试' };
            const saleRows = fromRanchWindow && selected ? selected : stock.items;
            const sell = () => sellRanchStorage(this.cgi, uId, saleRows, selected, {
                allForFullSelection: fullRanchSelectionConfirmed, active, nativeSale: fromRanchWindow,
                onLocked: (id) => this.removeLockedRanchProductFromSale(id, revision),
                productName: id => (this.cachedStorage.get('product') ?? stock.items).find(row => row.id === id)?.name,
                logSale: message => this.log('ranch', message),
            });
            const result = fromRanchWindow ? await this.runRanchWindowSale(active, sell) : await sell();
            if (!result)
                return changed;
            const action = result.all ? '全部卖出副产品' : '卖出选中副产品';
            if (result.confirmed && active())
                this.noteAction(action);
            const receiptLog = result.all && active() ? (result.confirmed ? `一键卖出成功 金币+${result.coins}` : result.refused) : undefined;
            if (receiptLog)
                this.log('ranch', receiptLog);
            const message = [result.all ? (result.confirmed ? '已确认全部卖出副产品' : '未确认全部卖出副产品') : `已确认卖出 ${result.confirmed} 项副产品`,
                result.skipped ? `跳过 ${result.skipped} 项已锁定或库存不可用的副产品` : '',
                result.unconfirmed ? `${result.unconfirmed} 项出售结果未确认` : '',
                result.coins ? `金币 +${result.coins}` : '', result.diamonds ? `金钻 +${result.diamonds}` : '',
                result.refused, result.stopped && (ranchSaleError(result.stopped) || '出售中止，部分结果未确认')].filter(Boolean).join('，');
            return finish(message, result.stopped, Boolean(receiptLog));
        });
    }
    async lockSeeds(kind, ids) {
        return this.withSeedBagWork(async () => {
            const valid = ids.filter((id) => Number.isInteger(id) && id > 0 && id <= 0x7fffffff);
            if (!valid.length)
                return '请先勾选有效的种子';
            const db = getDb();
            db.exec('BEGIN IMMEDIATE');
            let changes;
            try {
                const updated = new DesktopSeedBagLocks(loadOptions(this.accountId, 'seedBagLocks', EMPTY_SEED_LOCKS));
                changes = updated.toggle(kind, valid);
                saveOptions(this.accountId, 'seedBagLocks', updated.document());
                db.exec('COMMIT');
                this.seedBagLocks = undefined;
            }
            catch (error) {
                db.exec('ROLLBACK');
                throw error;
            }
            const locked = changes.filter((change) => change.locked).length;
            const label = kind === 'plant' ? '种植锁' : '卖出锁';
            const summary = `本机${label}已保存，锁定 ${locked} 种，解锁 ${changes.length - locked} 种`;
            let synced = 0;
            if (kind === 'sell') {
                for (const change of changes) {
                    const reply = await this.cgi.setFarmSeedSaleLock(change.id, change.locked);
                    if (reply.authExpired)
                        this.handleAuthExpired(reply.message);
                    if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil)
                        break;
                    const code = experienceInteger(reply.data?.code);
                    if (reply.ok && code === 1)
                        synced++;
                }
            }
            const message = kind === 'plant' ? summary : `${summary}，服务器已确认 ${synced}/${changes.length} 种`;
            this.noteAction(label);
            this.log('farm', message);
            return message;
        });
    }
    /** 1:1 好友农场与牧场实地查看（双击好友进入对方农牧场） */
    async inspectFriend(uid, qq, ranchUid = uid, opening = false) {
        const emptyRes = {
            ok: false,
            message: '账号尚未登录',
            farm: { userName: '', level: 0, dog: '—', lands: [] },
            ranch: { userName: '', level: 0, grass: 0, hunter: '—', mosquito: 0, poop: 0, animals: [] },
        };
        if (!this.session.loggedIn)
            return emptyRes;
        const actor = this.session.uId || this.session.qq;
        const revision = this.ranchAuthRevision;
        const active = () => this.session.loggedIn && (this.session.uId || this.session.qq) === actor && this.ranchAuthRevision === revision;
        const num = (v) => {
            const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
            return Number.isFinite(n) ? n : 0;
        };
        const [fRes, rRes] = await Promise.all([
            readFarmWithOutput(this.cgi, () => this.cgi.farmGetFriendIndex(uid, qq), {
                actor: this.session.uId,
                owner: uid,
                nowSec: () => this.farmNowSec(),
                crop: (id) => this.gamedata.crop(id),
            }),
            this.ranchEngine.inspectFriendPasture(this.ranchFriendWorkContext(actor, active), ranchUid, this.cachedFriends.find((friend) => friend.uid === ranchUid)?.nick ?? qq, opening),
        ]);
        if (!active())
            return { ...emptyRes, message: '登录会话已变更' };
        const expired = fRes.authExpired ? fRes : rRes?.authExpired ? rRes : undefined;
        if (expired) {
            this.handleAuthExpired(expired.message);
            return { ...emptyRes, message: '授权已过期' };
        }
        this.farmEngine.observeFriendLand(actor, uid, fRes, this.farmNowSec());
        const farmData = (fRes.data && typeof fRes.data === 'object' ? fRes.data : {});
        const fUser = (farmData.user && typeof farmData.user === 'object' ? farmData.user : farmData);
        const friendExp = experienceInteger(fUser.exp);
        const dogObj = (farmData.dog && typeof farmData.dog === 'object' ? farmData.dog : {});
        const dogId = num(dogObj.dogId);
        const dog = dogId > 0 ? (num(dogObj.isHungry) === 1 ? '饥饿' : '看门中') : '无狗';
        const rawLands = Array.isArray(farmData.farmlandStatus) ? farmData.farmlandStatus : [];
        const lands = rawLands.flatMap((l, i) => {
            if (!l || typeof l !== 'object' || Array.isArray(l))
                return [];
            const landMeta = resolveFarmLandMeta(l, false);
            const cropId = num(l.a);
            const stage = num(l.b);
            const empty = cropId <= 0 || stage === 0;
            const crop = empty ? undefined : this.gamedata.crop(cropId);
            const seedName = empty ? '空地' : crop?.name || CROP_NAMES[String(cropId)] || `作物#${cropId}`;
            const weed = num(l.f);
            const pest = num(l.g);
            const dry = cropId > 0 && isGrowing(stage) && num(l.h) === 0;
            const canSteal = cropId > 0 && stage === 6 && num(l.m) > num(l.l);
            const state = empty ? '空地' : stage === 6 ? (canSteal ? '可偷取' : '已成熟') : stage === 7 ? '已枯萎' : (crop?.stageTexts?.[stage - 1] ?? `阶段${stage}`);
            return { landId: i + 1, place: i, cropId, seedName, stage, state, weed, pest, dry, canSteal, landLabel: landMeta.landLabel, landColor: landMeta.landColor, landTier: landMeta.landTier };
        });
        const ranchHome = readRanchFriendHome(rRes);
        const hasRanchView = Boolean(rRes?.desktopRows || (Array.isArray(ranchHome?.animal) && ranchPastureReadAt(ranchHome) !== undefined));
        return {
            ok: hasRanchView,
            ranchRevision: rRes?.notFriend ? undefined : revision,
            message: hasRanchView ? undefined : rRes && !rRes.ok ? rRes.message : '暂未读取该好友牧场',
            farm: {
                userName: String(fUser.userName || fUser.nick || qq),
                level: friendExp !== undefined && friendExp >= 0 ? expToLevel(friendExp) : farmHomeLevel(farmData) ?? 0,
                dog,
                lands,
            },
            ranch: this.friendPastureView(hasRanchView && ranchHome ? ranchHome : {}, qq, this.cachedFriends.find(friend => friend.uid === ranchUid)?.ranchLevel, this.ranchEngine.friendHunterName(ranchUid), rRes?.desktopRows, hasRanchView ? this.ranchEngine.friendCleanupCounts(ranchUid) : undefined),
        };
    }
    friendPastureView(rData, qq, rosterLevel, hunter = ranchHunterName(rData), desktopRows, counts = readRanchBadInfo(rData.badinfo)) {
        const rUser = (rData.user && typeof rData.user === 'object' ? rData.user : rData);
        const { mosquito, poop } = counts;
        const animals = (desktopRows ?? ranchOwnAnimals(rData)).map(a => {
            const cId = ranchInventoryInt32(a.cId ?? a.id);
            const st = ranchInventoryInt32(a.status ?? a.state);
            const meta = this.gamedata.animal(cId);
            return {
                serial: ranchAnimalSerial(a),
                cId,
                name: meta?.name || `动物#${cId}`,
                house: meta?.house ?? (desktopRows && a.houseType === false ? 'pe' : 'wo'),
                stage: st,
                state: meta?.stageTexts?.[st - 1] ?? `阶段${st}`,
            };
        });
        return {
            userName: String(rUser.userName || rUser.nick || qq),
            level: ranchFriendEnterLevel(rData) ?? rosterLevel ?? 0,
            grass: ranchInventoryInt32(rData.animalFood),
            hunter,
            mosquito,
            poop,
            animals,
        };
    }
    async refreshFriendAfterFeed(uid, actor) {
        const sameSession = this.ranchSessionGate(actor);
        const canRead = () => sameSession('ranch') && this.status.workDomains.ranch.state !== 'resting';
        if (!canRead())
            return;
        const listed = this.cachedFriends.find(friend => friend.uid === uid);
        const friend = listed ?? { uid, qq: 0, nick: uid, ranchLevel: 0 };
        const allowed = this.workGate();
        const options = this.ranch;
        const automate = Boolean(listed && allowed('ranch') && !this.global.safeMode
            && (!options.lowLevel || listed.ranchLevel >= options.lowLevelValue));
        const active = () => canRead() && (!automate || (allowed('ranch') && this.ranch === options
            && !this.global.safeMode && this.cachedFriends.some(entry => entry.uid === uid)));
        try {
            const home = await withAutomaticWork(domain => domain === 'ranch' && active(), () => this.ranchEngine.refreshAfterManualFeed(this.ranchFriendWorkContext(actor, active), friend, automate));
            if (home && sameSession('ranch')) {
                const desktopRows = Array.isArray(home.animal) ? undefined : this.ranchEngine.loadedDesktopFriendRows(uid);
                return this.friendPastureView(home, friend.nick, listed?.ranchLevel, this.ranchEngine.friendHunterName(uid), desktopRows, this.ranchEngine.friendCleanupCounts(uid));
            }
        }
        catch (error) {
            if (active() && !(error instanceof AutomaticWorkSuspended))
                this.log('ranch', `好友 ${uid} 补草后回读失败：${error}`);
        }
    }
    /** N8Click submits 1000 grass, then enqueues the friend visit at 0x7644a0. */
    async fillFriendPasture(uid) {
        if (!this.session.loggedIn)
            return { ok: false, message: '账号未登录' };
        if (!uid || uid === ranchRosterId(this.session.uId))
            return { ok: false, message: '请选择好友牧场' };
        const actor = this.session.uId;
        const revision = this.ranchAuthRevision;
        const options = this.ranch;
        const current = () => this.session.loggedIn && revision === this.ranchAuthRevision && this.session.uId === actor;
        this.ranchEngine.prepareFriendRoster(this.ranchFriendWorkContext(actor, current));
        const reply = await this.cgi.mcFeedFriendPasture(1000, uid, actor || this.session.qq);
        if (!current()) {
            return { ok: false, message: '账号授权已变更' };
        }
        if (reply.authExpired)
            this.handleAuthExpired(reply.message);
        const nick = this.cachedFriends.find(friend => friend.uid === uid)?.nick ?? uid;
        const result = this.ranchEngine.applyFriendGrassReply(reply, uid, nick);
        if (result?.disable && this.ranch === options)
            this.disableFriendFeed();
        if (result)
            this.log('ranch', result.message);
        let outcome;
        if (!result?.success) {
            const message = result?.direction || (!reply.ok && reply.message) || '服务器未确认补草';
            if (!result)
                this.log('ranch', `给好友 ${uid} 补草失败：${message}`);
            outcome = { ok: false, message };
        }
        else {
            const message = result.added ? `已添加牧草 ${result.added} 棵` : '服务器已确认补草';
            this.noteAction('给好友加满牧草');
            outcome = { ok: true, message };
        }
        if (actor && !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil) {
            const ranch = await this.refreshFriendAfterFeed(uid, actor);
            if (ranch)
                outcome.ranch = ranch;
        }
        return outcome;
    }
    /** 对单个好友执行手动农牧操作 */
    async executeFriendAction(uid, qq, kind, placeOrSerial = 0) {
        if (!this.session.loggedIn)
            return { ok: false, message: '账号未登录' };
        if (kind === 'mcFeed')
            return this.fillFriendPasture(farmFriendId(uid));
        const revision = this.ranchAuthRevision;
        const uId = this.session.uId || this.session.qq;
        let r = null;
        if (kind === 'steal')
            r = await this.cgi.farmSteal(placeOrSerial, uid, uId);
        else if (kind === 'weed')
            r = await this.cgi.farmClearWeed(placeOrSerial, uid, uId);
        else if (kind === 'pest')
            r = await this.cgi.farmSpraying(placeOrSerial, uid, uId);
        else if (kind === 'water')
            r = await this.cgi.farmWater(placeOrSerial, uid, uId);
        else if (kind === 'doBadWeed')
            r = await this.cgi.farmDoBad(placeOrSerial, uid, uId, 'weed');
        else if (kind === 'doBadPest')
            r = await this.cgi.farmDoBad(placeOrSerial, uid, uId, 'pest');
        else if (kind === 'wishHelp')
            r = await this.cgi.blessFarmWish(uid, qq);
        if (!r)
            return { ok: false, message: `未知好友操作: ${kind}` };
        if (revision !== this.ranchAuthRevision)
            return { ok: false, message: '账号会话已变化' };
        if (r.authExpired) {
            this.handleAuthExpired(r.message);
            return { ok: false, message: r.message };
        }
        const warning = this.farmEngine.observeManualFriendAction(uId, uid, kind, r, this.farmNowSec());
        if (warning)
            this.log('farm', warning);
        this.noteAction(`好友操作:${kind}`);
        this.log('farm', `手动好友操作 [${qq}/${kind}]：${r.message}`);
        return { ok: r.ok, message: r.message };
    }
    async getTimeYardData(forPluginPanel = false) {
        const empty = { silver: 0, level: 0, rooms: [], npcs: [], stalls: [], tasks: [], treasures: [], canDraw: false, canClaimSilver: false };
        if (!this.session.loggedIn)
            return { ok: false, message: '未登录', ...empty };
        if (forPluginPanel && (!this.gamedata.timeGarden.role || !this.gamedata.timeGarden.product)) {
            return { ok: false, message: '庭院配置解析失败', ...empty };
        }
        const homeReply = forPluginPanel
            ? await this.cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'index' })
            : await this.cgi.farmTimeYardHome();
        if (homeReply.authExpired)
            this.handleAuthExpired(homeReply.message);
        const home = timeYardReply(homeReply);
        if (!home)
            return { ok: false, message: forPluginPanel ? '庭院信息获取失败' : homeReply.message, ...empty };
        const yard = parseTimeYard(home, this.gamedata.timeGarden);
        let tasks = parseTimeYardTasks(home);
        if (!forPluginPanel && tasks === undefined) {
            const reply = await this.cgi.farmTimeYardTaskHome();
            if (reply.authExpired) {
                this.handleAuthExpired(reply.message);
                return { ok: false, message: reply.message, ...empty };
            }
            const data = timeYardReply(reply);
            if (data)
                tasks = parseTimeYardTasks(data);
        }
        const badges = await this.cgi.farmTimeBadgeInfo();
        if (badges.authExpired) {
            this.handleAuthExpired(badges.message);
            return { ok: false, message: badges.message, ...empty };
        }
        const prosperityMax = experienceInteger(timeYardReply(badges)?.curfrmax);
        const treasure = await readYardTreasure(this.cgi);
        if (treasure.stopped?.authExpired) {
            this.handleAuthExpired(treasure.stopped.message);
            return { ok: false, message: treasure.stopped.message, ...empty };
        }
        const compasses = experienceInteger(treasure.info?.vt22001);
        const treasureDraws = experienceInteger(treasure.info?.drawcount);
        const treasures = parseTimeYardTreasureInventory(home, this.gamedata.timeGarden);
        const stalls = parseTimeYardStalls(home, this.gamedata.timeGarden);
        const npcs = yard.npcs.map(({ npcId, name, hobby, giftCount, giftLimit }) => {
            const room = yard.rooms.find((entry) => entry.npcId === npcId);
            const location = room ? `房${room.roomId}${room.roomStatus === 2 ? ' · 待结账' : ''}` : '闲逛';
            return { npcId, name, hobby, giftCount, giftLimit, location };
        });
        const canClaimSilver = this.farmEngine.timeYard.canClaimFreeSilver(home, this.farmNowSec());
        const rooms = this.timeYardUsesPluginVisitorRules() ? yard.rooms.map((room) => {
            const npc = yard.npcs.find(({ npcId }) => npcId === room.npcId);
            const giftId = npc && this.farmEngine.timeYard.pluginFavorTiers(npc.npcId, npc.favor, npc.flag, this.gamedata.timeGarden)[0];
            return { ...room, giftId };
        }) : yard.rooms;
        return { ...yard, ok: true, prosperityMax, canClaimSilver, compasses, treasureDraws, npcs, stalls, rooms,
            visitors: forPluginPanel ? pluginYardVisitorsSnapshot(home) : undefined,
            metrics: forPluginPanel ? pluginYardMetrics(home, timeYardReply(badges), treasure.info) : undefined,
            lists: forPluginPanel ? pluginYardLists(home, this.gamedata.timeGarden) : undefined, tasks: tasks ?? [], treasures };
    }
    async executeTimeYardAction(action, payload = {}) {
        const revision = this.ranchAuthRevision;
        return this.farmEngine.timeYard.withYard(async () => {
            const fail = (message) => ({ ok: false, message });
            const active = () => this.session.loggedIn && revision === this.ranchAuthRevision;
            if (!active())
                return fail('账号未登录或授权已变更');
            const roomId = experienceInteger(payload.roomId) ?? 0;
            const npcId = experienceInteger(payload.npcId) ?? 0;
            const giftId = experienceInteger(payload.giftId) ?? 0;
            const itemId = experienceInteger(payload.itemId) ?? 0;
            const stallId = experienceInteger(payload.stallId) ?? 0;
            let send;
            if (action === 'taskCommit' && npcId > 0)
                send = () => this.cgi.farmTimeTaskCommit(npcId, roomId > 0 ? roomId : undefined);
            if (action === 'taskCancel' && npcId > 0)
                send = () => this.cgi.farmTimeTaskCancel(npcId, roomId > 0 ? roomId : undefined);
            if (action === 'exCrop' && itemId > 0)
                send = () => this.cgi.farmTimeExCrop(itemId);
            if (action === 'xtUp' && stallId > 0 && itemId > 0) {
                const type = experienceInteger(this.gamedata.timeGarden.product?.[String(itemId)]?.type);
                if (type !== undefined && type > 0)
                    send = () => this.cgi.farmTimeStallList(stallId, itemId, type % 3 + 1);
            }
            if (action === 'xtDown' && stallId > 0)
                send = () => this.cgi.farmTimeStallRemove(stallId);
            if (['freeSilver', 'roomMoney', 'onceDraw', 'talk', 'favorGift', 'xtCollect'].includes(action)) {
                const current = await this.cgi.farmTimeYardHome();
                if (!active())
                    return fail('账号授权已变更');
                if (current.authExpired)
                    this.handleAuthExpired(current.message);
                const home = timeYardReply(current);
                if (!home)
                    return fail(current.message);
                const yard = parseTimeYard(home, this.gamedata.timeGarden);
                const room = yard.rooms.find((entry) => entry.roomId === roomId);
                if (action === 'freeSilver')
                    send = () => this.farmEngine.timeYard.claimFreeSilver(this.cgi, home, this.farmNowSec());
                if (action === 'xtCollect' && itemId > 0 && parseTimeYardStalls(home, this.gamedata.timeGarden)
                    .some((stall) => stall.id === stallId && stall.itemId === itemId && stall.canCollect)) {
                    send = () => this.cgi.farmTimeStallCollect(stallId);
                }
                if (action === 'onceDraw' && yard.canDraw)
                    send = () => this.cgi.farmTimeOnceDraw();
                if (action === 'roomMoney' && room?.canCollect)
                    send = () => this.cgi.farmTimeRoomMoney(roomId);
                if (action === 'talk' && room?.canTalk && npcId === room.npcId)
                    send = () => this.cgi.farmTimeTalk(npcId, roomId);
                if (action === 'favorGift') {
                    const npc = yard.npcs.find((entry) => entry.npcId === npcId);
                    if (npc && giftId > 0) {
                        if (this.timeYardUsesPluginVisitorRules()) {
                            const tier = this.farmEngine.timeYard.pluginFavorTiers(npcId, npc.favor, npc.flag, this.gamedata.timeGarden)[0];
                            if (giftId === tier)
                                send = () => this.farmEngine.timeYard.claimPluginFavor(this.cgi, npcId, giftId);
                        }
                        else if (giftId === nextTimeYardFavor(npc.favor, npc.flag, this.gamedata.timeGarden)) {
                            send = () => this.cgi.farmTimeNPCFavorGift(npcId, giftId);
                        }
                    }
                }
            }
            if (!send)
                return fail('时光小院当前无此可执行操作');
            const reply = await send();
            if (!active())
                return fail('账号授权已变更');
            if (!reply)
                return fail('时光小院今日已领取免费银子');
            if (reply.authExpired)
                this.handleAuthExpired(reply.message);
            const result = timeYardReply(reply);
            if (result)
                this.noteAction('时光小院互动');
            const silver = experienceInteger(result?.add_silver);
            const message = silver !== undefined && silver > 0 ? '领取银子 ' + silver
                : result && action === 'xtCollect' ? `已收取小摊 #${stallId}` : reply.message;
            this.log('farm', '时光小院 · ' + message);
            return { ok: result !== undefined, message };
        });
    }
    snapshot() {
        this.status.loggedIn = this.session.loggedIn;
        this.status.authExpired = this.session.authExpired;
        this.status.authorizationRevision = this.ranchAuthRevision;
        this.status.authMode = this.session.authMode();
        this.status.serverTime = this.session.now();
        this.status.farm.essence.serverTime = this.session.farmNow?.() ?? this.status.serverTime;
        this.status.ranch.serverTime = this.session.ranchNow?.() ?? this.status.serverTime;
        this.status.ranch.animalMenuBusy = this.ranchMenuRevisions.donate === this.ranchAuthRevision;
        this.status.ranch.trainingBusy = this.ranchMenuRevisions.train === this.ranchAuthRevision || this.ranchAutoTrainingBusy();
        const actor = this.session.loggedIn ? this.session.uId || this.session.qq : '';
        this.status.farm.friendTimings = this.farmEngine.friendListTimings(actor, this.farm, this.gamedata);
        if (this.status.ranch.friends.length) {
            const white = new Set(this.friendListsProvider?.()?.white ?? []);
            this.status.ranch.friends = this.status.ranch.friends.map((row, index) => ({ ...row,
                level: row.uid && row.uid === this.cachedFriends[index]?.uid ? this.cachedFriends[index].ranchLevel : row.level,
                inWhiteList: friendInWhiteList(white, row.qq ?? 0, row.uid ?? ''),
                timing: row.uid ? this.ranchEngine.friendListTiming(actor, row.uid, this.ranch.autoFeed) : undefined,
            }));
        }
        if (this.ranchDaily)
            this.status.ranch.today = this.ranchDaily.snapshot();
        const farmToday = this.status.farm.today = this.farmDaily.snapshot();
        delete this.status.farm.todayExact;
        for (const [field, first, second] of [['todayExp', 'harvestExp', 'helpExp'],
            ['todayMoney', 'harvestMoney', 'otherMoney'], ['todayCoupon', 'harvestCoupon', 'otherCoupon']]) {
            const sum = farmDailySum(farmToday, first, second);
            this.status.farm[field] = Number(sum);
            if (typeof sum === 'string')
                (this.status.farm.todayExact ??= {})[field] = sum;
        }
        this.status.farm.operationCount = this.farmFrequency.count;
        this.status.farm.frequencyWarning = this.farmFrequency.warning;
        this.status.ranch.operationCount = this.ranchFrequency.count;
        this.status.ranch.frequencyWarning = this.ranchFrequency.warning;
        return this.status;
    }
}
import { activeActivityModules, makeActivityRows } from '../shark/activityConfig.js';
