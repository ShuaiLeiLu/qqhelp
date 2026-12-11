import { FARM_DEFAULTS, RANCH_DEFAULTS, RANCH_FEED_COINS_THEN_COUPONS } from './config.js';
/** Writes in 0x6bf7b8, called by the farm restore command at 0x6773de. */
const farmReset = {
    ncMyBeatBeast: true,
    ncFriendBeatBeast: true,
    refreshMyFarm: true,
    refreshMyFarmMinutes: 30,
    noHarvestMinutes: 30,
    autoHiveUpgradeLevel: 25,
    firstToolPriority: '1',
    wishGift: 'fertilizerFirst',
    autoYearTool: true,
    autoUseFlyTool: true,
    beikeExchangeYouji: true,
    autoCommit24: true,
    autoCommit1: true,
    autoCommit3: true,
    autoCommit5: true,
    autoCommit6: true,
    autoCommit7: true,
    autoCommit8: true,
    friendHelp: true,
    scroungeDelay: true,
    scroungeDelayHigh: 1000,
    helpScan: true,
    helpScanMinutes: 15,
    autoBad: false,
    autoAcceptFriends: true,
    autoJoinFamily: true,
    autoFamilySignJs: true,
    jzExchange: true,
    jzExchangeItem: '红色&白色营养液',
    qtAuto: true,
    qtAutoOil: true,
    qtAutoGo: true,
    qtAutoOrder: true,
    qtAutoOrderLow: 4,
    qtAutoLevelUpNumb: 1,
    qtAutoLevelUpToDeep: 5,
    openTimeLand: true,
    autoTimeLimitedSeed: true,
    // 0x6bfc54–0x6bffd1 follows the two per-plot writes.
    autoWorkRecipe: true,
    workUseCdTool: true,
    workStockTarget: 1,
    autoBuyFish: true,
    fishStockId: 102,
    levelUpPool: true,
    autoExchangeMusselItem: '白色&黄色营养液',
    mpAddFood: true,
    mpAutoPlant: true,
    mpUseTool: false,
    mpLowHpLands: 1,
    autoMpTower: true,
    autoDown5: true,
    autoDown5Floor: 999,
    autoDown5Blood: true,
    autoDown5BloodPct: 10,
    mpXuanYuanFirstCount: 20,
    onlyBoss: true,
    hbOrderKeep: '点券和节气订单',
    autoHbOrderCommit: true,
    autoHbCommitLastDay: true,
    hbOnlyWeekSeed: true,
    hbAutoShopBuy: true,
    hbWishSkill: true,
    hbAutoShopBuyItem: '节气点',
    hbWishSkillItem: '收获果实数量增加',
    saleExceptShop: true,
    saleExceptMill: true,
    saleExceptMillSeeds: true,
    autoSaleCropsKeep: 200,
    autoSaleSeedsKeep: 200,
    ncWhiteNoScrounge: true,
    ncWhiteNoHelp: true,
    ncWhiteNoBad: true,
    restDelay: true,
    workMinutes: 120,
    restDelayMinutes: 30,
    scanFriendDelayHigh: 1000,
    scanFriendRest: true,
    scanFriendEvery: 30,
    scanFriendRestHigh: 20,
    checkServerTime: true,
    checkServerTimeMinutes: 120,
    onlyOneTime: true,
};
/** Writes in 0x6bec70, called by the ranch restore command at 0x68ff4e. */
const ranchReset = {
    refreshMyPasture: true,
    refreshMyPastureMinutes: 30,
    myHelp: true,
    myPost: true,
    upWo: false,
    upPe: false,
    autoBuyFood: true,
    autoBuyFoodLow: 500,
    autoBuy: true,
    autoXunBao: true,
    lowLevel: false,
    lowLevelValue: 0,
    friendHelp: true,
    friendPost: true,
    scroungeDelay: true,
    scroungeDelayHigh: 1000,
    isHunter: false,
    helpScan: true,
    helpScanMinutes: 15,
    fullPost: true,
    autoFeed: false,
    noScrounge: false,
    woAutoStock: true,
    woAnimalId: 0,
    woBagFirst: true,
    peAutoStock: true,
    peAnimalId: 0,
    peBagFirst: true,
    autoFeedHigh: true,
    autoSaleFly: true,
    spritePlayGame: true,
    mcAutoSaleKeep: 200,
    mcAutoCubSaleKeep: 200,
    woResearch: false,
    woResearchTarget: '1100',
    peResearch: false,
    peResearchTarget: '1605',
    mcWhiteNoScrounge: true,
    mcWhiteNoHelp: true,
    restDelay: true,
    workMinutes: 120,
    restDelayMinutes: 30,
    scanFriendDelayHigh: 1000,
    scanFriendRest: true,
    scanFriendEvery: 30,
    scanFriendRestHigh: 20,
    checkServerTime: true,
    checkServerTimeMinutes: 120,
};
const deepSeaResetParts = ['初级零件', '中级零件', '高级零件', '超级零件'];
const birdRewards = ['金钻', '金币', '经验', '精力', '点券', '奇遇币'];
export function createDesktopFarmOptions() {
    return restoreDesktopFarmOptions({ ...FARM_DEFAULTS, workUntil: false });
}
/** 0x6bdd0d–0x6bdd15 creates an empty settings object before running both native default writers. */
export function createDesktopAccountOptions() {
    return {
        farm: createDesktopFarmOptions(),
        ranch: restoreDesktopRanchOptions({
            ...RANCH_DEFAULTS,
            // 0x6bec70 writes only WoBagFirst and PeBagFirst. The ranking and toy-purchase flags start absent.
            woSelect: 'bagFirst', peSelect: 'bagFirst',
            autoBuyToyJb: false, autoBuyToyJz: false, workUntil: false, onlyOneTime: true,
            // These web extensions have separate controls outside the 1.5.4.603 pasture form.
            mcStealHelpProduce: false, mcAutoLuckyBag: false, mcFamilyEnable: false,
            dreamlandEnable: false, spriteGoldTree: false, spriteLordDailyGift: false,
        }),
    };
}
export function desktopTimePlotDefaults() {
    const rules = {};
    // Both native loops write literal keys 0..29. Only positive IDs identify web plots.
    for (let plot = 1; plot < 30; plot++) {
        rules[String(plot)] = {
            enabled: true, inheritPrevious: false,
            primary: plot < 20 ? '节气种子' : '订单缺少果实种子', primarySeedId: 0,
            fallback: '订单缺少果实种子', fallbackSeedId: 0,
        };
    }
    return rules;
}
export function restoreDesktopFarmOptions(current) {
    const timeLandRules = { ...current.timeLandRules, ...desktopTimePlotDefaults() };
    const farmPlotRules = { ...current.farmPlotRules };
    for (let plot = 1; plot <= 30; plot++) {
        // The continuation at 0x6bfb97 writes only the enable flag and primary strategy for ordinary plots.
        farmPlotRules[String(plot)] = {
            ...farmPlotRules[String(plot)], enabled: true,
            primary: plot <= 14 ? '节气种子' : '订单缺少果实种子',
        };
    }
    return {
        ...current,
        ...farmReset,
        // Older web options encode the preferred fertilizer in the every-stage mode itself.
        fertilizeRule: current.fertilizeRule === 'none' || current.fertilizeRule === 'beforeHarvest'
            ? current.fertilizeRule : 'everyStage',
        // 0x7164d0 checks FuseSelected before the FuseMax flag that this reset enables.
        fuseMode: current.fuseMode === '只下面打钩的种子' ? current.fuseMode : '数量最多种子',
        qtExchangeItems: [...new Set([...current.qtExchangeItems, ...deepSeaResetParts])],
        timeLandRules,
        farmPlotRules,
    };
}
export function restoreDesktopRanchOptions(current) {
    return {
        ...current,
        ...ranchReset,
        woSelect: restoreStockMode(current.woSelect),
        peSelect: restoreStockMode(current.peSelect),
        // 0x6bee74 enables coins and leaves the saved coupon switch in place.
        highFeedBuyMode: current.highFeedBuyMode === '点券购买饲料' || current.highFeedBuyMode === RANCH_FEED_COINS_THEN_COUPONS
            ? RANCH_FEED_COINS_THEN_COUPONS : '金币购买饲料',
        birdDispatchRewards: [...birdRewards],
        birdLevelUpRewards: [...birdRewards],
    };
}
function restoreStockMode(mode) {
    // Once the bag runs out, 0x6a266b/0x6a2a76 continue through the saved ranking switches.
    switch (mode) {
        case 'topLevel': return 'bagFirstTopLevel';
        case 'topMoney': return 'bagFirstTopMoney';
        case 'topExp': return 'bagFirstTopExp';
        default: return mode;
    }
}
