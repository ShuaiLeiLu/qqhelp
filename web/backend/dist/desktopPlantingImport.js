import { readFileSync } from 'node:fs';
import { resolve } from 'node:path';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, LAND_FALLBACK_STRATEGIES, LAND_PRIMARY_STRATEGIES, RANCH_DEFAULTS } from './config.js';
import { getDb, loadOptions, saveOptions } from './db.js';
import { decodeDesktopDataFile } from './desktopDataFile.js';
import { desktopTimePlotDefaults } from './desktopOptionDefaults.js';
import { EMPTY_FRIEND_LISTS } from './friendLists.js';
import { ranchIntegerReviver, ranchInventoryInt32, ranchInventoryInt64, ranchOptionalInt64 } from './workers/modules/ranchInventoryFields.js';
import { farmFriendId } from './workers/modules/farmFriends.js';
import { EMPTY_CUB_LOCKS } from './workers/modules/ranchCubBag.js';
import { readDesktopRanchSettings } from './desktopRanchSettings.js';
import { DesktopSeedBagLocks, EMPTY_SEED_LOCKS } from './workers/modules/seedBagLocks.js';
const regularPlotCount = 30;
const vipPlotCount = 8;
const maxIdentifier = 0x7fffffff;
const plotKey = /^(0|[1-9]\d*)\.(Time)?(?:SameToPre|AutoPlant|SeedID(?:Two)?|LandSetCmb(?:Two)?)$/;
// 0x670830 reads these controls through the desktop JSON Boolean getter.
const farmBooleanControls = {
    AutoSale: 'autoSaleCrops',
    SeedsAutoSale: 'autoSaleSeeds',
    ExceptShop: 'saleExceptShop',
    ExceptMill: 'saleExceptMill',
    ExceptMillSeeds: 'saleExceptMillSeeds',
    AutoSaleFishes: 'autoSaleFishes',
    QTAuto: 'qtAuto',
    QTAutoOil: 'qtAutoOil',
    QTAutoGo: 'qtAutoGo',
    QTAutoOrder: 'qtAutoOrder',
    QTAutoUnlockQT: 'qtAutoUnlockQt',
    QTAutoUnlockOrder: 'qtAutoUnlockOrder',
    QTAutoLevelUpDeep: 'qtAutoLevelUpDeep',
    QTBanNumb: 'qtBanNumb',
    QTAutoOrder_Much: 'qtAutoOrderMuch',
    AutoMagicPool: 'autoMagicPool',
    MPOpenLand: 'mpOpenLand',
    MPAutoPlant: 'mpAutoPlant',
    MPUseTool: 'mpUseTool',
    MPAddFood: 'mpAddFood',
    MPOnlyBag: 'mpOnlyBag',
    MPAutoPK: 'mpAutoPk',
    MPSpeedFirst: 'mpSpeedFirst',
    MPUpgradeLand: 'mpUpgradeLand',
    MPDestinyFirst: 'mpDestinyFirst',
    MPSPGreen_EXP: 'mpSpGreenExp',
    MPSPGreen_HP: 'mpSpGreenHp',
    MPSPGreen_XL: 'mpSpGreenXl',
    MPSPGreen_XuanYuan: 'mpSpGreenXuanYuan',
    Always20: 'always20',
    AlwaysDQ: 'alwaysDq',
    AlwaysGrass: 'alwaysGrass',
    AutoAcceptFriends: 'autoAcceptFriends',
    AutoBuy25FishTool: 'autoBuy25FishTool',
    AutoBuy25Tool: 'autoBuy25Tool',
    AutoYearTool: 'autoYearTool',
    BeikeExchangeYouji: 'beikeExchangeYouji',
    NOFullBag: 'noFullBag',
    NOStealByValue: 'noStealByValue',
    OnlyDQFish: 'onlyDqFish',
    CheckTime: 'checkServerTime',
    RefreshMyFarm: 'refreshMyFarm',
    WorkRest: 'restDelay',
    JZExchange: 'jzExchange',
    AutoJoinFamily: 'autoJoinFamily',
    AutoAcceptFamily: 'autoAcceptFamily',
    AutoOutFamily: 'autoOutFamily',
    AutoFamilySignJS: 'autoFamilySignJs',
    AutoSaleNPC: 'autoSaleNpc',
    XTNOFull: 'xtNoFull',
    BuyFromFri: 'buyFromFri',
    BuyFromAD: 'buyFromAd',
    XTBuyOrder: 'xtBuyOrder',
    XTBuyWork: 'xtBuyWork',
    XTBuyLeast: 'xtBuyLeast',
    AutoFuse: 'autoFuse',
    AutoSaleFuse: 'autoSaleFuse',
    AutoMPTower: 'autoMpTower',
    MPNOUP: 'mpNoUp',
    MPTowerNOFeed: 'mpTowerNoFeed',
    AutoDown5: 'autoDown5',
    AutoDown5Blood: 'autoDown5Blood',
    OnlyBoss: 'onlyBoss',
    NOZhuZao: 'noZhuZao',
    AutoHBOrderCommit: 'autoHbOrderCommit',
    AutoHBCommitLastDay: 'autoHbCommitLastDay',
    HBOnlyWeekSeed: 'hbOnlyWeekSeed',
    HBFirstSeed: 'hbFirstSeed',
    HBOnlyWedGift: 'hbOnlyWedGift',
    HBOrderLastOne: 'hbOrderLastOne',
    HBOrderSunRadio: 'hbOrderSunRadio',
    HBFirstWeekSocreLimit: 'hbFirstWeekScoreLimit',
    HBWeekSocreLimit: 'hbWeekScoreLimit',
    HBSPOrderMust: 'hbSpOrderMust',
    HBTodayOrderLimit: 'hbTodayOrderLimit',
    HBOrderExcept: 'hbOrderExcept',
    HBNoScrougeSeed: 'hbNoScroungeSeed',
    HBAutoShopBuy: 'hbAutoShopBuy',
    HBWishSkill: 'hbWishSkill',
    MyHelp: 'myHelp',
    FriendHelp: 'friendHelp',
    LowLevel: 'lowLevel',
    ScroungeDelay: 'scroungeDelay',
    isDog: 'isDog',
    HelpScan: 'helpScan',
    NCNoScrounge: 'noScrounge',
    NoFish: 'noFish',
    NoRedLand: 'noRedLand',
    AutoBad: 'autoBad',
    ScanFriendRest: 'scanFriendRest',
    NCWhiteNoScrounge: 'ncWhiteNoScrounge',
    NCWhiteNoHelp: 'ncWhiteNoHelp',
    NCWhiteNOBad: 'ncWhiteNoBad',
    NOHarvest: 'noHarvest',
    AutoNCFreshExp: 'autoFreshExp',
    AutoNCFreshExpOnly: 'autoFreshExpOnly',
    NCLoginSign: 'closeLoginSign',
    UseDQTool: 'useDqTool',
    UseDQFishTool: 'useDqFish',
    OpenLand: 'openLand',
    OpenRedLand: 'openRedLand',
    OpenBlackLand: 'openBlackLand',
    OpenGlodLand: 'openGlodLand',
    OpenPurpleLand: 'openPurpleLand',
    OpenBlueLand: 'openBlueLand',
    OpenBlackGoldLand: 'openBlackGoldLand',
    OpenVIPLand: 'openViPLand',
    AutoBuyFish: 'autoBuyFish',
    FishBag: 'fishBagFirst',
    NOHarvestFish: 'noHarvestFish',
    AutoMussles: 'autoMussels',
    AutoExchangeMussle: 'autoExchangeMussel',
    MustDouble: 'mustDouble',
    LevelUpPool: 'levelUpPool',
    AutoHiveUpgrade: 'autoHiveUpgrade',
    AutoFeedHive: 'autoFeedHive',
    NOPayFeed: 'noPayFeed',
    NOPayFeedButFree: 'noPayFeedButFree',
    NOWish: 'noWish',
    NOMakeWish: 'noMakeWish',
    NOToSelfWish: 'noToSelfWish',
    NOAllStars: 'noAllStars',
    AutoUseFlyTool: 'autoUseFlyTool',
    NOWorkOrder: 'noWorkOrder',
    AutoCommit1: 'autoCommit1',
    AutoCommit24: 'autoCommit24',
    AutoCommit3: 'autoCommit3',
    AutoCommit5: 'autoCommit5',
    AutoCommit6: 'autoCommit6',
    AutoCommit7: 'autoCommit7',
    AutoCommit8: 'autoCommit8',
    AutoWorkUpgrade: 'autoWorkUpgrade',
    AutoWorkRecipe: 'autoWorkRecipe',
    AutoSaleRecipe: 'autoSaleRecipe',
    WorkUseCDTool: 'workUseCdTool',
    NOPayWorkTool: 'noPayWorkTool',
    ForZJOrder: 'forZjOrder',
};
const farmBooleans = {
    NCMyBeatBeast: 'ncMyBeatBeast',
    NCFriendBeatBeast: 'ncFriendBeatBeast',
};
// 0x655150 loads these twelve fields through 0x655344.
const timeLandBooleanControls = {
    OpenTimeLand: 'openTimeLand',
    Open1Land: 'open1Land',
    Open2Land: 'open2Land',
    Open3Land: 'open3Land',
    Open4Land: 'open4Land',
    AutoTimeLimitedSeed: 'autoTimeLimitedSeed',
    AutoFreshTimeExpOnly: 'autoFreshTimeExpOnly',
    TimeAutoTool: 'timeAutoTool',
    TimeOnlyTopLand: 'timeOnlyTopLand',
    AutoTimeFriend: 'autoTimeFriend',
    TimeStopGift: 'timeStopGift',
    TimeOnlyInRoom: 'timeOnlyInRoom',
};
const familyExchangeItems = {
    MP_XB_HMJ: '黑魔晶',
    MP_XB_KJD: '科技点',
    MP_XB_XXS: '星星石',
    MP_XB_ZQ: '朱雀1阶',
    MP_XB_SDZZ: '速度种子',
    MP_XB_SHLJS: '深海蓝晶石',
    MP_XB_SHLBS: '深海绿晶石',
    MP_XB_SHHJS: '深海黄晶石',
    MP_XB_QL: '青龙1阶',
    MP_XB_BH: '白虎1阶',
    MP_XB_XW: '玄武1阶',
    MP_XB_JLZSJZ: '精良战士戒指',
    MP_XB_JLZSSP: '精良战士饰品',
    MP_XB_JLKZF: '精良狂战斧',
    MP_XB_JLKZRJ: '精良狂战盔甲',
    MP_XB_JLKZJZ: '精良狂战戒指',
    MP_XB_JLZSHJ: '精良战士盔甲',
    MP_XB_JLZSCJ: '精良战士长剑',
    MP_XB_SSZSJZ: '史诗战士戒指',
    MP_XB_SSKZRJ: '史诗狂战刃甲',
    MP_XB_GJBJSP: '高级暴击碎片',
    MP_XB_GJFYSP: '高级格挡碎片',
    MP_XB_SSZSSP: '史诗战士饰品',
    MP_XB_SSKZF: '史诗狂战斧',
    MP_XB_SSKZJZ: '史诗狂战戒指',
    MP_XB_SSKZSP: '史诗狂战饰品',
    MP_XB_GJSBSP: '高级闪避碎片',
    MP_XB_GJXXSP: '高级吸血碎片',
    MP_XB_TJBJSP: '特级暴击碎片',
    MP_XB_TJSBSP: '特级闪避碎片',
    MP_XB_SSZSHJ: '史诗战士护甲',
    MP_XB_TJXXSP: '特级吸血碎片',
    MP_XB_TJQLSP: '特级强力碎片',
    MP_XB_TJFYSP: '特级格挡碎片',
    MP_XB_GJQLSP: '高级强力碎片',
    MP_XB_JLKZSP: '精良狂战饰品',
    MP_XB_SSZSCJ: '史诗战士长剑',
    MP_XB_XCMP: '炫彩魔瓶',
    MP_XB_SSJH: '三色精华',
    MP_XB_TJTLZZ: '特级体力种子',
    MP_XB_TJJYZZ: '特级经验种子',
    MP_XB_TMZZ: '天命种子',
    MP_XB_PTWCD: '普通忘尘丹',
    MP_XB_GJWCD: '高级忘尘丹',
    MP_XB_TJWCD: '特级忘尘丹',
};
const deepSeaExchangeItems = {
    QTExchange_CJLJ: '初级零件',
    QTExchange_ZJLJ: '中级零件',
    QTExchange_GJLJ: '高级零件',
    QTExchange_TJLJ: '超级零件',
    QTExchange_DYSP: '抵御碎片',
    QTExchange_JSSP: '加速碎片',
    QTExchange_TSSP: '探索碎片',
    QTExchange_JNSP: '节能碎片',
    QTExchange_White: '白色营养液',
    QTExchange_Yellow: '黄色营养液',
    QTExchange_Red: '红色营养液',
    QTExchange_HJS: '红晶石',
    QTExchange_LJS: '蓝晶石',
    QTExchange_LVJS: '绿晶石',
    QTExchange_HUJS: '黄晶石',
    QTExchange_LDSP: '掠夺碎片',
    QTExchange_3se: '三色精华',
    QTExchange_7se: '七彩精华',
    QTExchange_GZJK: '改装晶块',
};
const magicExchangeItems = {
    MPExchange_BJ: '暴击碎片',
    MPExchange_SB: '闪避碎片',
    MPExchange_XX: '吸血碎片',
    MPExchange_FY: '防御碎片',
    MPExchange_GBJ: '高级暴击碎片',
    MPExchange_GSB: '高级闪避碎片',
    MPExchange_GXX: '高级吸血碎片',
    MPExchange_GFY: '高级防御碎片',
    MPExchange_White: '白色营养液',
    MPExchange_Yellow: '黄色营养液',
    MPExchange_Red: '红色营养液',
    MPExchange_ZTL: '中级体力果',
    MPExchange_GTL: '高级体力果',
    MPExchange_ZJY: '中级经验果',
    MPExchange_GJY: '高级经验果',
    MPExchange_ZXL: '中级洗练果',
    MPExchange_7Colors: '七彩精华',
    MPExchange_3Colors: '三色精华',
    MPExchange_XXS: '星星石',
    MPExchange_PTWCD: '普通忘尘丹',
    MPExchange_GJWCD: '高级忘尘丹',
    MPExchange_TJWCD: '特级忘尘丹',
    MPExchange_JLZSHJ: '精良战士护甲',
    MPExchange_JLZSCJ: '精良战士长剑',
    MPExchange_JLZSJZ: '精良战士戒指',
    MPExchange_JLZSSP: '精良战士饰品',
};
const friendScanNumbers = {
    helpScanMinutes: ['HelpScanNum', 10, 999],
    lowLevelValue: ['LowLevelNum', 0, 999, true],
    scroungeDelayHigh: ['ScroungeDelayH', 500, 99999],
    scanFriendEvery: ['ScanFriendNum', 1, 999, true],
    scanFriendRestHigh: ['ScanFriendRestH', 15, 45],
    scanFriendDelayHigh: ['ScanFriendDelayH', 1000, 10000],
};
const friendScanPresets = ['默认', '秒偷', '安全'];
const farmNumbers = [
    ['AutoSaleFuseEdt', 'autoSaleFuseKeep', 0, 99999],
    ['QTAutoOrderLow', 'qtAutoOrderLow', 2, 6],
    ['QTAutoLevelUpNumb', 'qtAutoLevelUpNumb', 1, 15],
    ['QTAutoLevelUpToDeep', 'qtAutoLevelUpToDeep', 5, 118],
    ['MPLowHP', 'mpLowHpLands', 0, 36],
    ['MPLowXL', 'mpLowXlLands', 0, 36],
    ['MPXuanYuanFirstEdt', 'mpXuanYuanFirstCount', 0, 99],
    ['AutoDown5Edt', 'autoDown5Floor', 6, 999],
    ['AutoDown5BloodEdt', 'autoDown5BloodPct', 1, 99999],
    ['HBOrderLastOneEdt', 'hbOrderLastOneMax', 0, 9],
    ['HBOrderSunRadioEdt', 'hbOrderSunRadioMin', 9, 14],
    ['HBWeekSocreLimitEdt', 'hbWeekScoreLimitMax', 200, 10000],
    ['HBTodayOrderLimitEdt', 'hbTodayOrderLimitMax', 1, 999],
    ['AutoWorkRecipeEdt', 'autoWorkRecipeCount', 1, 2],
    ['RadioGroup_WorkEdt', 'workStockTarget', 1, 99],
    ['AutoHiveUpgradeEdt', 'autoHiveUpgradeLevel', 2, 25],
    ['RefreshMyFarmNum', 'refreshMyFarmMinutes', 15, 120],
];
const farmMenus = [
    ['JZExchangeCmb', 'jzExchangeItem', ['红色营养液', '黄色营养液', '白色营养液', '红色&白色营养液', '黄色&白色营养液']],
    ['AutoSaleNPCEdt', 'autoSaleNpcCurrency', ['点券', '金币']],
    ['FriendType', 'xtFriendType', ['任意好友', '指定好友']],
    ['BuyFriMoneyType', 'buyFriMoneyType', ['任意', '点券', '金币']],
    ['BuyADMoneyType', 'buyAdMoneyType', ['任意', '点券', '金币']],
    ['BuyFriCropType', 'buyFriCropType', ['任意', '指定']],
    ['MPToolBox', 'mpToolTarget', ['最低级', '最高级']],
    ['AutoMPTowerCmb', 'autoMpTowerSquad', ['全上', '1个', '2个', '3个', '4个']],
    ['HBFirstSeedEdt', 'hbFirstSeedIdx', ['1', '2', '3', '4']],
    ['HBWishSkillEdt', 'hbWishSkillItem', ['收获果实数量增加', '铲地获得种子概率', '铲地可能获得节气点数量', '铲地获得节气点概率', '成长速度', '收获经验']],
    ['HBOrderKeepCmb', 'hbOrderKeep', ['点券和节气订单', '点券和金币订单', '金币和节气订单', '金币订单', '点券订单', '节气订单', '所有订单']],
    ['HBAutoShopBuyEdt', 'hbAutoShopBuyItem', ['节气点', '有机化肥', '黄金手套', '三色精华', '七色精华', '深海红晶石', '深海蓝晶石', '深海绿晶石', '深海黄晶石', '白色营养液', '红色营养液', '黄色营养液']],
    ['AutoExchangeMussleEdt', 'autoExchangeMusselItem', ['白色营养液', '黄色营养液', '升级所需稀有鱼碎片', '白色&黄色营养液', '白色&黄色营养液和升级所需稀有鱼碎片', '未三星鱼碎片']],
    ['RadioGroup_Work', 'workStrategy', ['每个都加工达到库存N个', '加工够材料中最赚点券的', '加工下面打钩的']],
    ['AutoCommitFlyID', 'autoCommitFlyId', ['点券订单', '点券和金币订单', '点券和经验订单', '金币订单', '金币和经验订单', '经验订单', '所有订单(不换单)']],
    ['AutoUseFlyToolEdt', 'autoUseFlyToolEdt', ['免费刷新卡', '免费和付费刷新卡']],
    ['AutoFreshFlyEdt', 'autoFreshFlyEdt', ['用免费刷新卡加速', '不加速']],
];
const exchangeGroups = { mpExchangeItems: magicExchangeItems, qtExchangeItems: deepSeaExchangeItems,
    familyXianBiExchange: familyExchangeItems };
function isRecord(value) {
    return !!value && typeof value === 'object' && !Array.isArray(value);
}
function nonnegativeInt32(value) {
    return typeof value === 'number' && Number.isInteger(value) && value >= 0 && value <= maxIdentifier;
}
function readFriendScanOptions(document, ranch) {
    const ranges = {};
    for (const field of Object.keys(friendScanNumbers)) {
        const [key, min, max, acceptsDecimalText] = friendScanNumbers[field];
        const stored = document[`${ranch ? 'MC' : ''}${key}`];
        const value = acceptsDecimalText && typeof stored === 'string' && /^\d{1,3}$/.test(stored) ? Number(stored) : stored;
        const minimum = !ranch && field === 'scanFriendEvery' ? 0 : min;
        if (nonnegativeInt32(value) && value >= minimum && value <= max)
            ranges[field] = value;
    }
    const savedPreset = document[ranch ? 'MCOneKeySet' : 'NCOneKeySet'];
    const presetIndex = ranch && savedPreset !== undefined ? ranchInventoryInt32(savedPreset) : savedPreset;
    const preset = nonnegativeInt32(presetIndex) ? friendScanPresets[presetIndex] : undefined;
    return {
        ...ranges,
        ...(preset === undefined ? {} : { oneKeyPreset: preset }),
        ...(ranges.scroungeDelayHigh === undefined ? {} : { scroungeDelayLow: 100 }),
        ...(ranges.scanFriendRestHigh === undefined ? {} : { scanFriendRestLow: 15 }),
        ...(ranges.scanFriendDelayHigh === undefined ? {} : { scanFriendDelayLow: 500 }),
    };
}
function readTimedExit(document) {
    const settings = {};
    if (Object.hasOwn(document, 'WorkUntil'))
        settings.workUntil = Boolean(document.WorkUntil);
    if (Object.hasOwn(document, 'OnlyOneTime'))
        settings.onlyOneTime = Boolean(document.OnlyOneTime);
    const stored = document.WaitTimeDoApp;
    const minutes = typeof stored === 'string' && /^\d{1,4}$/.test(stored) ? Number(stored) : stored;
    if (nonnegativeInt32(minutes) && minutes <= 9999)
        settings.workUntilMinutes = minutes;
    if (Object.hasOwn(document, 'DoTypeApp')) {
        const index = ranchInventoryInt32(document.DoTypeApp);
        if (index === 0)
            settings.workUntilAction = '退出程序';
        if (index === 1)
            settings.workUntilAction = '关闭电脑';
    }
    return settings;
}
function readStallCropIds(value) {
    if (!Array.isArray(value) || !value.every(id => nonnegativeInt32(id) && id > 0))
        return;
    return [...new Set(value)].join('/');
}
function readStallShelves(document) {
    const shelves = {};
    for (const [key, value] of Object.entries(document)) {
        const match = /^(0|[1-9]\d*)\.(XTSaleMoney|XTAutoAD|XTLevelUpShelf|XTLevelUpQuality|XTSaleEdt|XTMoneyEdt|CropID|XTSaleCrops)$/.exec(key);
        if (!match || !nonnegativeInt32(Number(match[1])))
            continue;
        const shelf = String(Number(match[1]) + 1);
        const rule = shelves[shelf] ?? {};
        switch (match[2]) {
            case 'XTSaleCrops': {
                const ids = readStallCropIds(value);
                if (ids === undefined)
                    continue;
                rule.fallbackCrops = ids;
                break;
            }
            case 'CropID':
                if (!nonnegativeInt32(value))
                    continue;
                rule.cropId = value;
                break;
            case 'XTSaleEdt':
                if (value !== 0 && value !== 1)
                    continue;
                rule.currency = value === 0 ? '点券' : '金币';
                break;
            case 'XTMoneyEdt':
                if (value !== 0 && value !== 1)
                    continue;
                rule.priceMode = value === 0 ? '最大' : '最小';
                break;
            default: {
                if (typeof value !== 'boolean')
                    continue;
                const field = { XTSaleMoney: 'enabled', XTAutoAD: 'advertise', XTLevelUpShelf: 'upgrade', XTLevelUpQuality: 'upgradeQuality' };
                rule[field[match[2]]] = value;
            }
        }
        shelves[shelf] = rule;
    }
    return shelves;
}
function readWorkOptions(document) {
    const timedExit = readTimedExit(document);
    const farmOptions = { ...timedExit, ...readFriendScanOptions(document, false) };
    if (Object.hasOwn(document, 'TimeAutoPlant'))
        farmOptions.autoPlantTimeSeed = Boolean(document.TimeAutoPlant);
    if (Object.hasOwn(document, 'TimeSameToPre'))
        farmOptions.timeLandSameToPre = Boolean(document.TimeSameToPre);
    for (const [key, field, strategies] of [
        ['TimeLandSetCmb', 'timeLandPlantStrategy', LAND_PRIMARY_STRATEGIES],
        ['TimeLandSetCmbTwo', 'timeLandPlantFallback', LAND_FALLBACK_STRATEGIES],
    ]) {
        if (!Object.hasOwn(document, key))
            continue;
        const index = ranchInventoryInt32(document[key]);
        if (index >= 0 && index < strategies.length)
            farmOptions[field] = strategies[index];
    }
    for (const [key, field] of [
        ['TimeSeedID', 'timeLandPrimarySeedId'], ['TimeSeedIDTwo', 'timeLandFallbackSeedId'],
    ]) {
        if (!Object.hasOwn(document, key))
            continue;
        const seedId = ranchInventoryInt32(document[key]);
        if (seedId >= 0)
            farmOptions[field] = seedId;
    }
    const ranchOptions = { ...timedExit, ...readFriendScanOptions(document, true), ...readDesktopRanchSettings(document) };
    for (const [key, field] of Object.entries(farmBooleans)) {
        const value = document[key];
        if (typeof value === 'boolean')
            farmOptions[field] = value;
    }
    for (const [key, field] of Object.entries({ ...farmBooleanControls, ...timeLandBooleanControls })) {
        if (Object.hasOwn(document, key))
            farmOptions[field] = Boolean(document[key]);
    }
    if (Object.hasOwn(document, 'CloseIsMin')) {
        const minimize = Boolean(document.CloseIsMin);
        ranchOptions.closeIsMin = minimize;
        farmOptions.closeIsMin = minimize;
    }
    for (const [listKey, listField, keepKey, keepField] of [
        ['NC.Sale', 'autoSaleFruitIds', 'KeepLow', 'autoSaleCropsKeep'],
        ['NC.SeedsSale', 'autoSaleSeedIds', 'SeedsKeepLow', 'autoSaleSeedsKeep'],
    ]) {
        const ids = farmSaleIds(document[listKey]);
        if (ids !== undefined)
            farmOptions[listField] = ids;
        if (Object.hasOwn(document, keepKey)) {
            const stored = document[keepKey];
            const keep = stored === null || stored === '' ? 0n : ranchOptionalInt64(stored);
            if (keep !== undefined && keep >= 0n && keep <= 99999n) {
                farmOptions[keepField] = typeof stored === 'string' && /^0\d{1,4}$/.test(stored) ? stored : Number(keep);
            }
        }
    }
    const wishGifts = ['random', 'fertilizerFirst', 'fishFoodFirst', 'seedFirst', 'expFirst', 'crystalFirst'];
    const wishPools = ['restFirst', 'allWish', 'advanceOnly', 'keepOnly'];
    if (Object.hasOwn(document, 'WishGiftBox')) {
        const gift = ranchInventoryInt32(document.WishGiftBox);
        if (gift >= 0 && gift < wishGifts.length)
            farmOptions.wishGift = wishGifts[gift];
    }
    if (Object.hasOwn(document, 'WishPoolEdt')) {
        const pool = ranchInventoryInt32(document.WishPoolEdt);
        if (pool >= 0 && pool < wishPools.length)
            farmOptions.wishPool = wishPools[pool];
    }
    const savedExchangeItems = {};
    for (const field of Object.keys(exchangeGroups)) {
        const exchange = Object.entries(exchangeGroups[field]).filter(([key]) => Object.hasOwn(document, key));
        if (exchange.length) {
            savedExchangeItems[field] = exchange.map(([, item]) => item);
            farmOptions[field] = exchange.filter(([key]) => Boolean(document[key])).map(([, item]) => item);
        }
    }
    if (typeof document.QTBanNumbEdt === 'string')
        farmOptions.qtBanNumbList = document.QTBanNumbEdt;
    for (const [key, field] of [['XTFriCrops', 'friCrops'], ['XTADCrops', 'xtAdCrops']]) {
        const ids = readStallCropIds(document[key]);
        if (ids !== undefined)
            farmOptions[field] = ids;
    }
    if (typeof document.XTQQNumEdt === 'string')
        farmOptions.xtQqNum = document.XTQQNumEdt;
    const shelves = readStallShelves(document);
    if (Object.keys(shelves).length)
        farmOptions.xtShelfSales = shelves;
    for (const [key, field, choices] of farmMenus) {
        if (!Object.hasOwn(document, key))
            continue;
        const index = ranchInventoryInt32(document[key]);
        if (index >= 0 && index < choices.length)
            farmOptions[field] = choices[index];
    }
    for (const [key, field] of [
        ['FishID', 'fishStockId'], ['FuseSeed', 'fuseSeedId'],
    ]) {
        if (!Object.hasOwn(document, key))
            continue;
        const id = ranchInventoryInt32(document[key]);
        if (id >= 0)
            farmOptions[field] = id;
    }
    if (['SelectedFish', 'TopMoneyFish', 'TopDQFish'].some(key => Object.hasOwn(document, key))) {
        farmOptions.fishStockMode = document.SelectedFish ? '只下面打钩的鱼苗' : document.TopMoneyFish ? '放养最赚金币' : '放养最赚点券';
    }
    if (Object.hasOwn(document, 'WorkChooseID')) {
        const recipeId = ranchInventoryInt64(document.WorkChooseID);
        const numericId = Number(recipeId);
        farmOptions.workSelectedRecipeId = Number.isSafeInteger(numericId) ? numericId : recipeId.toString();
    }
    // 0x7164d0 selects the first enabled strategy in this order.
    const fuseModes = [
        ['FuseSelected', '只下面打钩的种子'], ['FuseMax', '数量最多种子'], ['FuseLevelLow', '等级最低种子'],
        ['FuseLongGrow', '成熟时间最长种子'], ['FuseOnlyAllStars', '只用已3星种子'],
    ];
    const savedModes = fuseModes.filter(([key]) => Object.hasOwn(document, key));
    if (savedModes.length) {
        farmOptions.fuseMode = savedModes.find(([key]) => Boolean(document[key]))?.[1] ?? '';
    }
    for (const [key, field, min, max] of farmNumbers) {
        if (!Object.hasOwn(document, key))
            continue;
        const value = ranchInventoryInt64(document[key]);
        if (value >= min && value <= max)
            farmOptions[field] = Number(value);
    }
    const storedLevel = document.AutoWorkUpgradeEdt;
    const workLevel = typeof storedLevel === 'string' && /^\d{1,2}$/.test(storedLevel) ? Number(storedLevel) : storedLevel;
    if (nonnegativeInt32(workLevel) && workLevel >= 1 && workLevel <= 20)
        farmOptions.autoWorkUpgradeLevel = workLevel;
    if (Object.hasOwn(document, 'AutoSellHoneyBox')) {
        const honeyMode = ranchInventoryInt64(document.AutoSellHoneyBox);
        farmOptions.autoSellHoney = honeyMode === 1n ? 'sell' : honeyMode === 2n ? 'upgrade' : 'keep';
    }
    // These three-digit edits save text, while the native defaults writer uses integers.
    for (const [key, field] of [['WorkTime', 'workMinutes'], ['RestTime', 'restDelayMinutes'],
        ['CheckServerTimeNum', 'checkServerTimeMinutes']]) {
        const stored = document[key];
        const minutes = typeof stored === 'string' && /^\d{1,3}$/.test(stored) ? Number(stored) : stored;
        if (nonnegativeInt32(minutes) && minutes <= 999)
            farmOptions[field] = minutes;
    }
    const refreshRanch = document.RefreshMyPastureNum;
    if (nonnegativeInt32(refreshRanch) && refreshRanch >= 30 && refreshRanch <= 120)
        ranchOptions.refreshMyPastureMinutes = refreshRanch;
    const harvestDelay = document.NOHarvestEdt;
    // The original workers both read the same stored minutes, even above the pasture dialog's maximum.
    if (nonnegativeInt32(harvestDelay) && harvestDelay >= 1 && harvestDelay <= 2880) {
        farmOptions.noHarvestMinutes = harvestDelay;
        ranchOptions.noHarvestMinutes = harvestDelay;
    }
    for (const [key, field, digits] of [
        ['AutoBuy25ToolEdt', 'autoBuy25ToolLow', 8],
        ['AutoBuy25FishToolEdt', 'autoBuy25FishToolLow', 8],
        ['AutoExchangeDQEdt', 'autoExchangeDqLow', 3],
        ['NOStealByValueEdt', 'noStealByValueMin', 4],
    ]) {
        const stored = document[key];
        const value = typeof stored === 'string' && stored.length <= digits && /^\d+$/.test(stored) ? Number(stored) : stored;
        if (nonnegativeInt32(value) && value < 10 ** digits)
            farmOptions[field] = value;
    }
    const cleanupChoices = ['不删除任何好友', '删除12个月没收种菜好友', '删除6个月没收种菜好友',
        '删除3个月没收种菜好友', '删除1个月没收种菜好友'];
    const cleanup = document.AutoDelFriends_Active;
    if (nonnegativeInt32(cleanup) && cleanup < cleanupChoices.length)
        farmOptions.autoDelFriendsActive = cleanupChoices[cleanup];
    for (const [key, field] of Object.entries({ AutoExchangeDQ: 'autoExchangeDq', ShangGong: 'shangGong',
        OnlyXianHuang: 'onlyXianHuang', OnlyTuDiGong: 'onlyTuDiGong' })) {
        if (Object.hasOwn(document, key))
            farmOptions[field] = Boolean(document[key]);
    }
    // The desktop dialog resets a negative index to zero; action 222 sends index + 1.
    if (Object.hasOwn(document, 'AutoExchangeDQBox')) {
        const couponIndex = ranchInventoryInt64(document.AutoExchangeDQBox);
        farmOptions.autoExchangeDqTarget = String(couponIndex < 0n ? 1n : couponIndex + 1n);
    }
    const stageRules = ['none', 'beforeHarvest', 'everyStage'];
    for (const [key, field] of [['AutoFishToolCmb', 'fishFoodRule'], ['AutoToolCmb', 'fertilizeRule']]) {
        if (!Object.hasOwn(document, key))
            continue;
        const rule = stageRules[ranchInventoryInt32(document[key])];
        if (rule !== undefined)
            farmOptions[field] = rule;
    }
    const preferredTool = ranchInventoryInt64(document.FirstToolBox);
    if (preferredTool > 0n && preferredTool <= BigInt(maxIdentifier))
        farmOptions.firstToolPriority = String(preferredTool);
    return { farmOptions, ranchOptions, ...(Object.keys(savedExchangeItems).length ? { savedExchangeItems } : {}) };
}
function readPlot(document, id, time) {
    const prefix = time ? `${id}.Time` : `${id}.`;
    function field(name) {
        const key = prefix + name;
        if (Object.hasOwn(document, key))
            return document[key];
        // 0x6ebd88 reads each time-plot field with its unnumbered key as fallback.
        return time ? document['Time' + name] : undefined;
    }
    const enabled = Boolean(field('AutoPlant'));
    const inheritance = Boolean(field('SameToPre'));
    const primaryIndex = ranchInventoryInt32(field('LandSetCmb'));
    const fallbackIndex = ranchInventoryInt32(field('LandSetCmbTwo'));
    const primarySeedId = ranchInventoryInt32(field('SeedID'));
    const fallbackSeedId = ranchInventoryInt32(field('SeedIDTwo'));
    if (primarySeedId < 0 || fallbackSeedId < 0)
        return;
    const primary = LAND_PRIMARY_STRATEGIES[primaryIndex];
    const fallback = LAND_FALLBACK_STRATEGIES[fallbackIndex];
    if (!primary || !fallback)
        return;
    // Saved values already include any inherited settings. Each group's first plot uses its own rule.
    const inheritPrevious = inheritance && (time ? (id - 1) % regularPlotCount !== 0 : id !== 0 && id !== regularPlotCount);
    return { enabled, inheritPrevious, primary, primarySeedId, fallback, fallbackSeedId,
        ...(inheritPrevious ? { inheritanceSaved: true } : {}) };
}
/** 0x6bd3f0 inflates setting.dat, then 0x6bd414 parses its top-level JSON object. */
// The farm form loads CommaText and queries Values[IntToStr(cropId)].
// Only the first entry with that name can select the crop.
function farmSaleIds(value) {
    if (typeof value !== 'string')
        return;
    const selected = new Set();
    const seen = new Set();
    const text = value.split('\0', 1)[0];
    for (const match of text.matchAll(/"((?:[^"]|"")*)(?:"|$)|[^,\x00-\x20]+/g)) {
        const token = match[1] === undefined ? match[0] : match[1].replaceAll('""', '"');
        const separator = token.indexOf('=');
        if (separator < 1)
            continue;
        const id = token.slice(0, separator);
        if (!/^[1-9]\d*$/.test(id) || Number(id) > 0x7fffffff || seen.has(id))
            continue;
        seen.add(id);
        if (token.slice(separator + 1) === '1')
            selected.add(id);
    }
    return [...selected].join(',');
}
/** 0x6bd3f0 inflates setting.dat, then 0x6bd414 parses its top-level JSON object. */
export function decodeDesktopPlantingSettings(contents, source = 'primary') {
    const document = decodeDesktopDataFile(contents, ranchIntegerReviver(/^\d+\.(?:Time)?(?:LandSetCmb|SeedID)(?:Two)?$/, ...farmMenus.map(([key]) => key), ...farmNumbers.map(([key]) => key), 'WishGiftBox', 'WishPoolEdt', 'AutoSellHoneyBox', 'FishID', 'FuseSeed', 'WorkChooseID', 'TimeLandSetCmb', 'TimeLandSetCmbTwo', 'TimeSeedID', 'TimeSeedIDTwo', 'version', 'MPExchangeCmb', 'AutoExchangeDQBox', 'AutoFishToolCmb', 'AutoToolCmb', 'FirstToolBox', 'DoTypeApp', 'MCOneKeySet', 'WoAnimalID', 'PeAnimalID', 'WoResearchID', 'PeResearchID', 'AutoBuyFoodLow', 'MCKeepLow', 'MCCubKeepLow'));
    if (!isRecord(document))
        throw new Error('原版设置正文必须是 JSON 对象。');
    // 0x6bd49c also checks the recovered document after a primary JSON parse failure.
    // The desktop compares a signed 64-bit version. A negative high word takes
    // every upgrade branch, including the time-plot rewrite at 0x6bd605.
    const version = source === 'primary' && Object.hasOwn(document, 'version')
        ? ranchInventoryInt64(document.version) : undefined;
    if (version !== undefined) {
        if (version < 1542)
            document.WishGiftBox = 1;
        if (version < 1541)
            Object.assign(document, {
                JZExchangeCmb: 3, AutoBad: false, FriendHelp: true, BeikeExchangeYouji: true, AutoExchangeDQEdt: 1,
            });
        if (version < 1539)
            document.TimeStopGift = false;
        if (version < 1538)
            Object.assign(document, { AutoTimeFriend: true, TimeStopGift: true });
        if (version < 1536)
            Object.assign(document, { OpenTimeLand: true, AutoTimeLimitedSeed: true });
        if (version < 1535)
            Object.assign(document, {
                HBAutoShopBuy: true, HBWishSkill: true, HBAutoShopBuyEdt: 0, HBWishSkillEdt: 0,
            });
        if (version < 1534)
            document.HBOnlyWeekSeed = true;
        if (version < 1533)
            Object.assign(document, { HBOrderKeepCmb: 0, AutoHBOrderCommit: true, AutoHBCommitLastDay: true });
        if (version < 1478)
            document.AutoAcceptFriends = true;
        if (version < 1476)
            Object.assign(document, { QTAutoUnlockOrder: true, QTAutoLevelUpNumb: 1, QTAutoLevelUpToDeep: 5 });
        if (version < 1475)
            document.QTAutoLevelUpDeep = true;
        if (version < 1474)
            Object.assign(document, {
                QTAutoOrderLow: 2, QTExchange_CJLJ: true, QTExchange_ZJLJ: true, QTExchange_GJLJ: true, QTExchange_TJLJ: true,
            });
        if (version < 1473)
            document.QTAutoOrder = true;
        if (version < 1472)
            Object.assign(document, { QTAuto: true, QTAutoOil: true, QTAutoGo: true });
        if (version < 1471) {
            const choice = ranchInventoryInt32(document.MPExchangeCmb);
            if (choice === 0 || choice === 2)
                document.MPExchange_White = true;
            if (choice === 1 || choice === 2)
                document.MPExchange_Yellow = true;
        }
    }
    const farmPlotRules = {};
    const timeLandRules = version !== undefined && version < 1536
        ? desktopTimePlotDefaults() : {};
    const locks = {};
    const plotIds = { farm: new Set(), time: new Set() };
    let skippedPlots = 0;
    for (const key of Object.keys(document)) {
        const match = plotKey.exec(key);
        if (match)
            plotIds[match[2] ? 'time' : 'farm'].add(Number(match[1]));
    }
    for (const [group, ids] of Object.entries(plotIds)) {
        const time = group === 'time';
        for (const id of ids) {
            if (time && Object.hasOwn(timeLandRules, String(id)))
                continue;
            const valid = time ? id > 0 && id <= maxIdentifier : id < regularPlotCount + vipPlotCount;
            const rule = valid ? readPlot(document, id, time) : undefined;
            if (!rule) {
                skippedPlots++;
            }
            else if (time) {
                timeLandRules[String(id)] = rule;
            }
            else {
                const key = id < regularPlotCount ? String(id + 1) : `V${id - regularPlotCount + 1}`;
                farmPlotRules[key] = rule;
            }
        }
    }
    for (const key of ['SeedsLock', 'SeedsSaleLock']) {
        const rows = document[key];
        if (!Array.isArray(rows) || !rows.every(row => isRecord(row) && nonnegativeInt32(row.cId) && row.cId > 0))
            continue;
        locks[key] = rows.map(row => ({ cId: row.cId }));
    }
    const cubLocks = {};
    for (const key of ['AnimalsLock', 'AnimalsSaleLock']) {
        const entries = document[key];
        if (!Array.isArray(entries) || !entries.every(row => isRecord(row) && nonnegativeInt32(row.aId) && row.aId > 0))
            continue;
        cubLocks[key] = [...new Set(entries.map(row => row.aId))].map(aId => ({ aId }));
    }
    function readUids(rows, whiteList = false) {
        if (!Array.isArray(rows))
            return;
        const ids = [];
        for (const row of rows) {
            if (!isRecord(row))
                return;
            // The native white-list cache uses uin as its lookup string only when uId is empty.
            const value = whiteList && (row.uId == null || row.uId === '') ? row.uin : row.uId;
            if (whiteList && (value == null || value === ''))
                continue;
            const uid = farmFriendId(value);
            if (uid === undefined)
                return;
            ids.push(uid);
        }
        return whiteList ? [...new Set(ids)] : ids;
    }
    const whiteList = readUids(document.WhiteList, true);
    const wishList = readUids(document.WishList)?.map(uid => `uid:${uid}`);
    // The original boolean setters at 0x6ae114 and 0x6ae064 write these account settings.
    const mosquitoFull = document.TodayMCExpFull;
    const poopFull = document.TodayLuckFull;
    const ranchHelpLimits = mosquitoFull !== undefined || poopFull !== undefined
        ? { mosquitoFull: Boolean(mosquitoFull), poopFull: Boolean(poopFull) } : undefined;
    return { ...readWorkOptions(document), farmPlotRules, timeLandRules, locks, skippedPlots,
        ...(typeof document.HotKey === 'string' ? { bossKey: document.HotKey || GLOBAL_DEFAULTS.bossKey } : {}),
        ...(Object.keys(cubLocks).length ? { cubLocks } : {}),
        ...(wishList === undefined ? {} : { wishList }), ...(whiteList === undefined ? {} : { whiteList }), ...(ranchHelpLimits ? { ranchHelpLimits } : {}) };
}
function tryReadDesktopPlantingSettings(path) {
    const paths = /\.bak$/i.test(path) ? [path] : [path, `${path}.bak`];
    let unreadable = false;
    let recoverPrimary = false;
    for (const source of paths) {
        try {
            const mode = recoverPrimary || !/\.bak$/i.test(source) ? 'primary' : 'backup';
            return { source, settings: decodeDesktopPlantingSettings(readFileSync(source), mode) };
        }
        catch (error) {
            recoverPrimary = source === path && error instanceof SyntaxError;
            const { code } = error;
            unreadable ||= code !== 'ENOENT' && code !== 'ENOTDIR';
        }
    }
    if (unreadable)
        throw new Error('无法读取原版 setting.dat 或其备份。需要原版保存的 zlib JSON 设置文件。');
}
export function readDesktopPlantingSettings(path) {
    const result = tryReadDesktopPlantingSettings(path);
    if (!result)
        throw new Error('找不到原版 setting.dat 或其备份。');
    return result;
}
/** 0x6bd35d joins the desktop data directory, the current QQ and the setting.dat filename. */
export function discoverDesktopPlantingSettings(root, qq) {
    if (!/^[1-9]\d*$/.test(qq))
        throw new Error('原版设置目录要求使用数字 QQ 号。');
    return tryReadDesktopPlantingSettings(resolve(root, qq, 'setting.dat'));
}
export function importDesktopPlantingSettings(accountId, settings) {
    const farmPlots = Object.keys(settings.farmPlotRules).length;
    const timePlots = Object.keys(settings.timeLandRules).length;
    const lockLists = Object.keys(settings.locks).length;
    const cubLockLists = Object.keys(settings.cubLocks ?? {}).length;
    const farmOptions = Object.keys(settings.farmOptions).length;
    const ranchOptions = Object.keys(settings.ranchOptions).length;
    const { whiteList, wishList } = settings;
    const result = { farmPlots, timePlots, lockLists, cubLockLists, farmOptions, ranchOptions, whiteListEntries: whiteList?.length ?? 0,
        skippedPlots: settings.skippedPlots };
    if (!farmPlots && !timePlots && !lockLists && !cubLockLists && !farmOptions && !ranchOptions && whiteList === undefined && wishList === undefined && settings.bossKey === undefined)
        return result;
    const database = getDb();
    database.exec('BEGIN IMMEDIATE');
    try {
        if (settings.bossKey !== undefined) {
            saveOptions(accountId, 'global', { ...loadOptions(accountId, 'global', GLOBAL_DEFAULTS), bossKey: settings.bossKey });
        }
        if (farmPlots || timePlots || farmOptions) {
            const current = loadOptions(accountId, 'farm', FARM_DEFAULTS);
            const shelves = { ...current.xtShelfSales };
            for (const [id, changes] of Object.entries(settings.farmOptions.xtShelfSales ?? {})) {
                shelves[id] = { ...shelves[id], ...changes };
            }
            const exchanges = {};
            for (const field of Object.keys(settings.savedExchangeItems ?? {})) {
                const saved = new Set(settings.savedExchangeItems?.[field]);
                const retained = current[field].filter(item => !saved.has(item));
                exchanges[field] = [...retained, ...(settings.farmOptions[field] ?? [])];
            }
            saveOptions(accountId, 'farm', {
                ...current,
                ...settings.farmOptions,
                ...exchanges,
                xtShelfSales: shelves,
                farmPlotRules: { ...current.farmPlotRules, ...settings.farmPlotRules },
                timeLandRules: { ...current.timeLandRules, ...settings.timeLandRules },
            });
        }
        if (ranchOptions) {
            const current = loadOptions(accountId, 'ranch', RANCH_DEFAULTS);
            saveOptions(accountId, 'ranch', { ...current, ...settings.ranchOptions });
        }
        if (lockLists) {
            const current = loadOptions(accountId, 'seedBagLocks', EMPTY_SEED_LOCKS);
            const locks = new DesktopSeedBagLocks({ ...current, ...settings.locks });
            saveOptions(accountId, 'seedBagLocks', locks.document());
        }
        if (cubLockLists) {
            const current = loadOptions(accountId, 'cubBagLocks', EMPTY_CUB_LOCKS);
            saveOptions(accountId, 'cubBagLocks', { ...current, ...settings.cubLocks });
        }
        if (whiteList !== undefined || wishList !== undefined) {
            const current = loadOptions(accountId, 'friends', EMPTY_FRIEND_LISTS);
            const qqEntries = Array.isArray(current.white) ? current.white.filter((entry) => typeof entry === 'number') : [];
            saveOptions(accountId, 'friends', { ...current, white: whiteList === undefined ? current.white : [...qqEntries, ...whiteList], bless: wishList ?? current.bless });
        }
        database.exec('COMMIT');
        return result;
    }
    catch (error) {
        database.exec('ROLLBACK');
        throw error;
    }
}
