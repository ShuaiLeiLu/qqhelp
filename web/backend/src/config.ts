/**
 * 选项模型 —— 1:1 完整对照原软件 QQHelper_1547.exe (TNCOptionForm 11 页签 + TMCOptionForm 7 页签)。
 * 运行默认值兼顾原版加载行为与已有网页账号。桌面「还原默认设置」的写入表见 desktopOptionDefaults.ts。
 */

export type FertilizeRule = 'none' | 'beforeHarvest' | 'everyStage' | 'normal' | 'high' | 'speed' | 'super';
export type FishFoodRule = 'none' | 'beforeHarvest' | 'everyStage' | 'normal' | 'high';
export type WishGift = 'random' | 'fertilizerFirst' | 'fishFoodFirst' | 'seedFirst' | 'expFirst' | 'crystalFirst' | 'highFertilizer' | 'money' | 'exp' | 'other';
export type WishPool = 'restFirst' | 'allWish' | 'advanceOnly' | 'keepOnly' | 'selfFirst' | 'none';
export type SellHoney = 'keep' | 'sell' | 'upgrade';
export const RANCH_BAG_FIRST_RANKINGS = {
  bagFirstTopLevel: 'topLevel', bagFirstTopMoney: 'topMoney', bagFirstTopExp: 'topExp',
} as const;
export type RanchStockRanking = typeof RANCH_BAG_FIRST_RANKINGS[keyof typeof RANCH_BAG_FIRST_RANKINGS];
export type WoSelect = 'bagFirst' | 'bag' | RanchStockRanking | keyof typeof RANCH_BAG_FIRST_RANKINGS;
export type PeSelect = WoSelect;

export const RANCH_FEED_COINS_THEN_COUPONS = '金币优先，失败时用点券';

/** 农场设置（TNCOptionForm 全 11 页签） */
export interface StallShelfSaleOptions {
  enabled?: boolean;
  cropId?: number;
  fallbackCrops?: string;
  currency?: '点券' | '金币';
  priceMode?: '最大' | '最小';
  advertise?: boolean;
  upgrade?: boolean;
  upgradeQuality?: boolean;
}

export const LAND_FALLBACK_STRATEGIES = [
  '订单缺少果实种子', '加工坊秘方果实', '最赚点券', '最赚金币', '最高经验', '列表打钩种子',
] as const;

export const LAND_PRIMARY_STRATEGIES = [
  '背包内最赚钱种子', '列表打钩种子', '订单缺少果实种子', '加工坊秘方果实', '最赚点券', '最赚金币',
  '最高经验', '点亮图鉴', '急速点亮(收获一季挖掉)', '点亮3星图鉴', '节气种子',
] as const;

export interface LandPlantingRule {
  enabled?: boolean;
  inheritPrevious?: boolean;
  primary?: typeof LAND_PRIMARY_STRATEGIES[number];
  primarySeedId?: number;
  fallback?: typeof LAND_FALLBACK_STRATEGIES[number];
  fallbackSeedId?: number;
  inheritanceSaved?: true;
}

export type TimeLandRule = LandPlantingRule;

export interface FarmFunctionRules {
  transport?: {
    intervalMinutes?: number;
    orderKinds?: number[];
    currencies?: number[];
    fixedLimit?: number;
    refreshOnStock?: boolean;
    refreshOnMaterials?: boolean;
    freeCooldownLast?: boolean;
  };
  essence?: { intervalMinutes?: number };
  hive?: { intervalMinutes?: number; logEvolutionRewards?: boolean };
  stall?: { intervalMinutes?: number };
  workshop?: { intervalMinutes?: number; unlockRecipes?: boolean; claimPresents?: boolean };
  wish?: { intervalMinutes?: number; friendQqs?: string[] };
  orderHouse?: { intervalMinutes?: number; orderIds?: number[] };
  fish?: { feed?: boolean; pair?: boolean; compositeMussel?: boolean; stockIds?: number[] };
  package?: { intervalMinutes?: number };
  shop?: { buyFishingRewards?: boolean };
}

export interface LandStrategy {
  refuseHarvestIds: number[];
  refuseDigIds: number[];
  gloveWeekdays: number[];
  secondSeasonWeekdays: number[];
}

export interface TimeFarmStrategy {
  seedPlans: Record<string, number[]>;
  fallbackSeedId: number;
  ripenToolId: number;
  fertilizeIntervalMinutes: number;
  fertilizerBySeasonStage: number[][];
  fertilizeSeedIds: number[];
}

export interface JieqiScorePlan {
  weekTargets: number[];
  taskLimit: number;
  threshold: number;
  allowSpecial: boolean;
  allowExceed: boolean;
  rewardHour: number | null;
  exchangeHour: number | null;
  skillIds: number[];
  skillTargetLevel: number;
}

export interface JieqiScorePlans {
  active: 'A' | 'B' | 'C';
  A: JieqiScorePlan;
  B: JieqiScorePlan;
  C: JieqiScorePlan;
}

export interface VipGardenStrategy {
  plots: number[];
  legacyPlots: number[];
  useLandTool: boolean;
  landToolId: number;
  useSpeedTool: boolean;
  useLeafTool: boolean;
  useCooldownTool: boolean;
  maxVines: number;
  minDaysForTool: number;
  maxGrowthForTool: number;
}

export interface DreamArenaSchedule {
  consumeAt: string | null;
  removeDefenseAt: string | null;
  restoreDefenseAt: string | null;
  rankWatch: number[];
  revengeRefresh: boolean;
  defenseTeam: 1 | 2 | 3 | 4;
}

export type RanchFamilyActionKey =
  | 'goldTree' | 'lordGift' | 'dailyGift' | 'feed' | 'levelUp' | 'train' | 'play'
  | 'culture' | 'upgradeAbility' | 'familyTasks' | 'league' | 'rankMatch'
  | 'rankRewards' | 'familyBattle' | 'battleReward' | 'battleLike';

export interface RanchFamilyRulesConfig {
  hours: number[];
  openLuckyBagIds: number[];
  releaseSpriteIds: number[];
  homeSpriteIds: number[];
  awaySpriteIds: number[];
  actions: Partial<Record<RanchFamilyActionKey, boolean>>;
}

export interface RanchEnhancementsConfig {
  goldCardBookOnly: boolean;
  birdFriendHelp: boolean;
  birdFriendHelpTypes: number[];
  friendProduceHelp: boolean;
  warehouseSellKeep: number;
  showFreeStaminaOnly: boolean;
}

export interface ActivityOptions {
  activityAutoEnable: boolean;
  activityFarmEnable: boolean;
  activityRanchEnable: boolean;
  activityAutoLottery: boolean;
  activityAutoExchange: boolean;
  activityLastDayOnly: boolean;
  activityEarlyWarning: boolean;
  activityDisabledIds: string[];
  activityScheduleHours: string;
  activityEveningEnabled: boolean;
  activityRetryMinutes: 5 | 60;
  actPartConvMode: 'preset' | 'selected';
  actPartConvPrizeIds: number[];
  actPartConvMaterialIds: number[];
  // 农场特色活动专项配置
  actXingjuExchange: boolean;
  actXingjuExchange500: boolean;
  actYanlingFreeOnly: boolean;
  actYanlingExchange: boolean;
  actWuhuamixinExchange: boolean;
  actMuguangExchange: boolean;
  actMuguangGongde: boolean;
  actMuguangDianji: boolean;
  actZhuanzhuanleOn20: boolean;
  actXianhuangBet: boolean;
  actMineJingding: boolean;
  actXianhuangExchange: boolean;
  actFarmFriendNo: boolean;
  actFarmPassportNormal: boolean;
  actFarmPassportMaster: boolean;
  actFarmPassportFinal: boolean;
  actFarmPassportMasterFinal: boolean;
  // 矿山特色活动专项配置
  actMinePassportNormal: boolean;
  actMinePassportMaster: boolean;
  actMinePassportFinal: boolean;
  actMinePassportMasterFinal: boolean;
  actMineXinnianGet: boolean;
  actMineXinnianTimeGet: boolean;
  actMineYdczfl7000: boolean;
  actMineUnearthChange: boolean;
  actPartConvEnable: boolean;
  actPartConvExTime: string;
  actPartConvOrderXsmpy: string;
  actPartConvOrderGjsp: string;
  actPartConvOrderCjjj: string;
  actKaikaileEnable: boolean;
  actKaikaileMethod: string;
  actKaikaileOpenCount: string;
  actKaikaileExchangeList: string;
  actKaikaileTicketTarget: string;
  actKaikaileReserveBaoshi: string;
  actKaikaileLastDay: boolean;
  // 牧场特色活动专项配置
  actJinglingQiyuRaffle: boolean;
  actJinglingQiyuExchange: boolean;
  actShouhuoExchange: boolean;
  actShouhuoNoLp: boolean;
  actShouhuoList: string;
  // 三大联机互动活动（浮生若梦 / 鱼跃龙门 / 舌尖美食）
  actFsrmEnable: boolean;
  actFsrmAutoSearch: boolean;
  actFsrmAgreeModel: string;
  actFsrmInviteQqList: string;
  actYylmEnable: boolean;
  actYylmAutoJump: boolean;
  actYylmAutoGet: boolean;
  actYylmAutoGetRankGift: boolean;
  actYylmAgreeModel: string;
  actYylmInviteQqList: string;
  actSjmsEnable: boolean;
  actSjmsFree: boolean;
  actSjmsCook: boolean;
  actSjmsCookArea: string;
  actSjmsMap: boolean;
  actSjmsMeishi: boolean;
  actSjmsXunzhang: boolean;
}

export interface FarmOptions extends ActivityOptions {
  // ===== 1. 基本设置 · 我的农场 · 普通农地 =====
  refreshMyFarm: boolean;
  ncMyBeatBeast: boolean;
  ncFriendBeatBeast: boolean;
  refreshMyFarmMinutes: number;
  myHelp: boolean;
  openLand: boolean;
  openRedLand: boolean;
  openBlackLand: boolean;
  openGlodLand: boolean;
  openPurpleLand: boolean;
  openBlueLand: boolean;
  openBlackGoldLand: boolean;
  openViPLand: boolean;
  fertilizeRule: FertilizeRule;
  fertilizeFirst: boolean;
  firstToolPriority: string;
  fishFoodRule: FishFoodRule;
  autoUpgradeLevel: number;
  autoFreshExpOnly: boolean;
  autoFreshExp: boolean;
  noHarvest: boolean;
  noHarvestMinutes: number;
  useDqTool: boolean;
  useDqFish: boolean;

  // ===== 我的农场 · 许愿树 =====
  wishGift: WishGift;
  noMakeWish: boolean;
  noToSelfWish: boolean;
  noAllStars: boolean;
  wishPool: WishPool;

  // ===== 我的农场 · 蜂巢 =====
  autoHiveUpgrade: boolean;
  autoHiveUpgradeLevel: number;
  autoFeedHive: boolean;
  noPayFeed: boolean;
  noPayFeedButFree: boolean;
  autoSellHoney: SellHoney;

  // ===== 我的农场 · 运输机 =====
  autoUseFlyTool: boolean;
  autoCommitFlyId: string;
  autoCommit24: boolean;
  noWorkOrder: boolean;
  autoUseFlyToolEdt: string;
  autoFreshFlyEdt: string;
  autoCommit1: boolean;
  autoCommit3: boolean;
  autoCommit5: boolean;
  autoCommit6: boolean;
  autoCommit7: boolean;
  autoCommit8: boolean;

  // ===== 我的农场 · 杂项 =====
  autoBuy25Tool: boolean;
  autoBuy25ToolLow: number;
  autoYearTool: boolean;
  closeLoginSign: boolean;
  autoExchangeDq: boolean;
  autoExchangeDqLow: number;
  autoExchangeDqTarget: string;
  noFullBag: boolean;
  autoBuy25FishTool: boolean;
  autoBuy25FishToolLow: number;
  beikeExchangeYouji: boolean;

  // ===== 我的农场 · 时光农地 =====
  openTimeLand: boolean;
  autoFreshTimeExpOnly: boolean;
  open1Land: boolean;
  open2Land: boolean;
  open3Land: boolean;
  open4Land: boolean;
  timeAutoTool: boolean;

  // ===== 基本设置 · 好友农场 =====
  friendHelp: boolean;
  lowLevel: boolean;
  lowLevelValue: number;
  scroungeDelay: boolean;
  scroungeDelayLow: number;
  scroungeDelayHigh: number;
  isDog: boolean;
  helpScan: boolean;
  helpScanMinutes: number;
  noScrounge: boolean;
  noFish: boolean;
  shangGong: boolean;
  noRedLand: boolean;
  autoBad: boolean;
  onlyXianHuang: boolean;
  noWish: boolean;
  noStealByValue: boolean;
  noStealByValueMin: number;
  alwaysGrass: boolean;
  onlyTuDiGong: boolean;
  always20: boolean;
  onlyDqFish: boolean;
  alwaysDq: boolean;

  // ===== 基本设置 · 家族 =====
  jzExchange: boolean;
  jzExchangeItem: string;
  autoJoinFamily: boolean;
  autoAcceptFamily: boolean;
  autoOutFamily: boolean;
  autoFamilySignJs: boolean;
  familyXianBiExchange: string[];

  // ===== 基本设置 · 深海探险 =====
  qtAuto: boolean;
  qtAutoOil: boolean;
  qtAutoGo: boolean;
  qtAutoOrder: boolean;
  qtAutoOrderLow: number;
  qtAutoUnlockQt: boolean;
  qtAutoUnlockOrder: boolean;
  qtAutoLevelUpDeep: boolean;
  qtAutoLevelUpNumb: number;
  qtAutoLevelUpToDeep: number;
  qtBanNumb: boolean;
  qtBanNumbList: string;
  qtAutoOrderMuch: boolean;
  qtExchangeItems: string[];
  qtExtensionAuto: boolean;
  qtRunMode: string;
  qtUseFreeWrench: boolean;
  qtUsePaidWrench: boolean;
  qtKeepPaidWrench: number;
  qtOresLength: string;
  qtOrderMinCoin: number;
  qtOrderMinExp: number;
  qtOrderMinOre: number;
  qtKeepCoin: number;
  qtAutoResetShip: boolean;
  qtAutoSkill: boolean;
  qtAutoInstallSkill: boolean;
  qtAutoUnlockArea: string;
  qtGoodsIds: string;
  qtMinShipDepth: number;
  qtAutoSelectShip: boolean;
  qtShipIds: string;
  qtAutoSelectArea: string;
  qtAreaIds: string;
  qtUpgradeShipId: number;
  qtUpgradeDepth: number;

  // ===== 基本设置 · 好友增删 =====
  autoDelFriendsActive: string;
  autoAcceptFriends: boolean;

  // ===== 基本设置 · 节气系统 =====
  hbOrderKeep: string;
  autoHbOrderCommit: boolean;
  autoHbCommitLastDay: boolean;
  hbOnlyWeekSeed: boolean;
  hbOrderLastOne: boolean;
  hbOrderLastOneMax: number;
  hbOrderSunRadio: boolean;
  hbOrderSunRadioMin: number;
  hbWeekScoreLimit: boolean;
  hbWeekScoreLimitMax: number;
  hbTodayOrderLimit: boolean;
  hbTodayOrderLimitMax: number;
  hbOrderExcept: boolean;
  hbNoScroungeSeed: boolean;
  hbAutoShopBuy: boolean;
  hbAutoShopBuyItem: string;
  hbWishSkill: boolean;
  hbWishSkillItem: string;
  hbOnlyWedGift: boolean;
  hbSpOrderMust: boolean;
  hbFirstSeed: boolean;
  hbFirstSeedIdx: string;
  hbFirstWeekScoreLimit: boolean;

  // ===== 基本设置 · 时光农场 =====
  autoTimeLimitedSeed: boolean;
  autoTimeFriend: boolean;
  timeOnlyInRoom: boolean;
  timeStopGift: boolean;
  timeOnlyTopLand: boolean;

  // ===== 2. 播种设置 =====
  autoPlantSeed: boolean;
  landPlantStrategy: string;
  landPlantFallback: string;
  landSameToPre: boolean;
  farmPlotRules: Record<string, LandPlantingRule>;
  autoPlantTimeSeed: boolean;
  timeLandPlantStrategy: string;
  timeLandPlantFallback: string;
  timeLandPrimarySeedId: number;
  timeLandFallbackSeedId: number;
  timeLandSameToPre: boolean;
  timeLandRules: Record<string, TimeLandRule>;

  // ===== 3. 鱼塘设置 =====
  autoBuyFish: boolean;
  fishBagFirst: boolean;
  fishStockMode: string;
  fishStockId: number;
  mustDouble: boolean;
  levelUpPool: boolean;
  noHarvestFish: boolean;
  autoMussels: boolean;
  autoExchangeMussel: boolean;
  autoExchangeMusselItem: string;

  // ===== 4. 加工坊 =====
  autoWorkUpgrade: boolean;
  autoWorkUpgradeLevel: number;
  autoWorkRecipe: boolean;
  autoWorkRecipeCount: number;
  autoSaleRecipe: boolean;
  workUseCdTool: boolean;
  workStrategy: string;
  workStockTarget: number;
  workSelectedRecipeId: number | string;
  noPayWorkTool: boolean;
  forZjOrder: boolean;

  // ===== 5. 种子精华 =====
  autoFuse: boolean;
  fuseMode: string;
  fuseSeedId: number;
  autoSaleFuse: boolean;
  autoSaleFuseKeep: number;

  // ===== 6. 路边小摊 =====
  autoSaleNpc: boolean;
  autoSaleNpcCurrency: string;
  xtNoFull: boolean;
  xtSaleMoney: boolean;
  xtSaleCurrency: string;
  xtPriceMode: string;
  xtLevelUpShelf: boolean;
  xtLevelUpQuality: boolean;
  xtAutoAd: boolean;
  xtShelfSales: Record<string, StallShelfSaleOptions>;
  buyFromFri: boolean;
  xtFriendType: string;
  xtQqNum: string;
  buyFriMoneyType: string;
  buyFriCropType: string;
  friCrops: string;
  buyFromAd: boolean;
  buyAdMoneyType: string;
  xtAdCrops: string;
  xtBuyOrder: boolean;
  xtBuyWork: boolean;
  xtBuyLeast: boolean;

  // ===== 7. 魔法池 =====
  autoMagicPool: boolean;
  mpOpenLand: boolean;
  mpUpgradeLand: boolean;
  mpAutoPlant: boolean;
  mpLowHpLands: number;
  mpLowXlLands: number;
  mpUseTool: boolean;
  mpToolTarget: string;
  mpAddFood: boolean;
  mpOnlyBag: boolean;
  mpAutoPk: boolean;
  autoMpTower: boolean;
  autoMpTowerSquad: string;
  autoDown5: boolean;
  autoDown5Floor: number;
  onlyBoss: boolean;
  autoDown5Blood: boolean;
  autoDown5BloodPct: number; // Existing settings key for the absolute lostBlood threshold.
  mpNoUp: boolean;
  mpTowerNoFeed: boolean;
  mpSpeedFirst: boolean;
  mpDestinyFirst: boolean;
  mpSpGreenExp: boolean;
  mpSpGreenHp: boolean;
  mpSpGreenXl: boolean;
  mpSpGreenXuanYuan: boolean;
  mpXuanYuanFirstCount: number;
  noZhuZao: boolean;
  mpExchangeItems: string[];

  // ===== 8. 出售设置 =====
  saleOnlyIHave: boolean;
  autoSaleCrops: boolean;
  autoSaleFruitIds: string;
  autoSaleCropsKeep: number | string;
  saleExceptMill: boolean;
  saleExceptShop: boolean;
  saleOnlyIHaveSeeds: boolean;
  autoSaleSeeds: boolean;
  autoSaleSeedIds: string;
  autoSaleSeedsKeep: number | string;
  saleExceptMillSeeds: boolean;
  autoSaleFishes: boolean;

  // ===== 9. 白名单 =====
  ncWhiteNoScrounge: boolean;
  ncWhiteNoHelp: boolean;
  ncWhiteNoBad: boolean;

  // ===== 10. 系统设置 =====
  scanFriendRest: boolean;
  scanFriendEvery: number;
  scanFriendRestLow: number;
  scanFriendRestHigh: number;
  scanFriendDelayLow: number;
  scanFriendDelayHigh: number;
  checkServerTime: boolean;
  checkServerTimeMinutes: number;
  restDelay: boolean;
  workMinutes: number;
  restDelayMinutes: number;
  workUntil: boolean;
  workUntilMinutes: number;
  workUntilAction: string;
  onlyOneTime: boolean;
  closeIsMin: boolean;
  oneKeyPreset: string;

  // ===== 11. 逆向融合原生扩展：菜地/仓库/时光/节气增强 =====
  plantingRules: string;
  landPlantRulesEnable: boolean;
  landPlantRules: string;
  autoBuySeeds: boolean;
  priorityMissingFruit: boolean;
  fertilizeMode: string;
  fertilizeInterval: number;
  fertilizePreHarvestRules: string;
  fertilizeVipRules: string;
  fertilizeVipPreHarvestRules: string;
  gloveHarvestType: string;
  gloveHarvestJieqiOnly: boolean;
  instantCookedJieqi: boolean;
  instantCookedSecondSeason: boolean;
  farmLandPurchaseJieqi: boolean;
  farmLandPurchaseJieqiLimit: number;
  farmLandFertilizeToolId: number;
  yingyangyeTask: boolean;
  yingyangyeFreeBuy: boolean;
  xiaoxianEnable: boolean;
  xiaoxianTargets: string[];
  autoLockJieqiCrop: boolean;
  autoLockCropIds: string;
  autoLockFishIds: string;
  storageLockFoodFest: string;
  storageLockJieqiCurr: string;
  storageLockJieqiPast: string;
  storageLockPlaneOrder: string;
  storageLockXiaotan: string;
  storageLockWorkshop: string;
  storageLockOrderHouse: string;
  storageLockGrass: string;
  storageLockOtherUnlock: string;
  timePlantingRules: string;
  timeAutoBuySeed: boolean;
  timeAutoRipen: boolean;
  timeAutoDigExpired: boolean;
  timePlantSourceMode: string;
  timeFertilizeToolId: number;
  timeFertilizeStage: string;
  timeAutoSellRice: boolean;
  timeAutoAnswerNpc: boolean;
  timeAutoClaimTask: boolean;
  yardAutoGongfeng: boolean;
  yardAutoGongfengLj: boolean;
  yardAutoVisitorTasks: boolean;
  yardAbandonTasks: string;
  yardForbiddenNpcs: string;
  yardKeepTreasures: string;
  yardGiftMode: string;
  yardClaimFavor: boolean;
  yardAutoClaimBadge: boolean;
  yardFixedRoomCheckIn: boolean;
  yardTreasureSingle: boolean;
  yardTreasureTen: boolean;
  yardTreasureMax: number;
  yardAutoClaimTreasureReward: boolean;
  yardSubmitTreasureQualities: string[];
  yardAutoSellTreasure: boolean;
  yardAutoExchangeTreasure: boolean;
  vipGardenEnable: boolean;
  vipGardenSmartMode: boolean;
  vipGardenAutoUpgrade: boolean;
  vipGardenAutoSale: boolean;
  jqStealEnable: boolean;
  jqStealFriends: string;
  jqStealOtherHour: number;
  // 农场助手原生扩展
  farmJudgeScore: boolean;
  moneyCouponChange: string;
  vipBuyFertilizer: boolean;
  couponBuyFertilizerMin: number;
  farmExpMode: string;
  farmUpgradeLands: string[];
  vipLandPlantRules: string;
  vipLandAutoBuySeeds: boolean;
  vipGardenAutoShow: boolean;
  vipGardenMaxLevel: number;
  vipGardenSaveVcoin: number;
  vipGardenSaleMaxMl: number;
  vipGardenSaveAmount: number;
  vipGardenLeafToolId: number;
  vipGardenMaxToolCount: number;
  friendFarmScanEnable: boolean;
  friendFarmScanModes: string[];
  friendFarmPriorityUins: string;
  friendFarmScanIntervalMinutes: number;
  xiaoxianAddFriends: string[];
  xiaoxianDeleteFriend: boolean;
  xiaoxianContribution: string[];
  jieqiScoreReward: boolean;
  jieqiSkillUpgrade: boolean;
  jieqiToolExchange: boolean;
  farmFunctionRules: FarmFunctionRules;
  landStrategy: LandStrategy;
  timeFarmStrategy: TimeFarmStrategy;
  jieqiScorePlans: JieqiScorePlans;
  vipGardenStrategy: VipGardenStrategy;
  // 农场综合功能原生扩展
  funcTransportEnable: boolean;
  funcTransportAutoRefresh: boolean;
  funcTransportFreeCd: boolean;
  funcSeedEssenceEnable: boolean;
  funcSeedEssenceIds: string;
  funcSeedEssenceKeep: number;
  funcSeedEssenceSaleKeep: number;
  funcBeeEnable: boolean;
  funcBeeHoneyMode: string;
  funcXiaotanEnable: boolean;
  funcXiaotanAutoUpgrade: boolean;
  funcXiaotanAutoAdv: boolean;
  funcWorkshopEnable: boolean;
  funcWorkshopAutoUpgrade: boolean;
  funcWorkshopFreeCd: boolean;
  funcWorkshopRecipeIds: string;
  funcWorkshopSaleKeep: number;
  funcWishEnable: boolean;
  funcWishMagicWand: boolean;
  funcWishVstarMode: string;
  funcWishHelpFriend: boolean;
  funcOrderHouseEnable: boolean;
  funcOrderHouseDiamondOnly: boolean;
  funcOrderHouseAutoRefresh: boolean;
  funcFishEnable: boolean;
  funcFishFoodId: number;
  funcFishPieceCompose: boolean;
  funcBulingExchangeIds: string;
  funcOpenLuckyBags: boolean;
  funcPkgAutoOpen: boolean;
  funcPkgIds: string;

  // ===== 12. 农场 2.0 原生扩展：魔法池(宝石/守卫装备/言灵/梦幻竞技场/牧野争霸) =====
  mpAutoGemSynth: boolean;
  mpGemTypes: string[];
  mpGemTargetLevel: number;
  mpGemRoundGap: number;
  mpGemEmbedOn: boolean;
  mpGemEmbedLv: number;
  mpGemUngemThreshold: number;
  mpGemFallbackLowLv: boolean;
  mpGemPriorityHeroes: string;
  mpGemIgnoreEquipNames: string;
  mpAutoGuardEquip: boolean;
  mpGuardEquipExcludeQualities: string[];
  mpAutoYanling: boolean;
  mpYanlingMode: string;
  mpYanlingRules: string;
  mpYanlingIgnore: string;
  mpDreamArenaEnable: boolean;
  mpDreamArenaAutoUnset: boolean;
  mpDreamArenaMaxPower: number;
  mpDreamArenaExcludeQQs: string;
  mpDreamArenaSpecifyQQs: string;
  mpDreamArenaPkIndex: number;
  mpDreamArenaPkPower: number;
  mpDreamArenaMonthRewardSkip: boolean;
  mpDreamArenaPkQQNumbers: string;
  mpDreamArenaPkQQPower: number;
  mpDreamArenaMinSelfRank: number;
  mpDreamArenaGroup1: string;
  mpDreamArenaGroup2: string;
  mpDreamArenaGroup3: string;
  mpDreamArenaSchedule: DreamArenaSchedule;
  mpPastureBattleEnable: boolean;
  mpPastureBattleAutoTeam: boolean;
  mpPastureBattleTeamMode: string;
  mpPastureBattleTeam1: string;
  mpPastureBattleTeam2: string;
  mpPastureBattleTeam3: string;
  mpPastureBattleYanling1: number;
  mpPastureBattleYanling2: number;
  mpPastureBattleYanling3: number;
  mpPastureBattleTeamJoin: boolean;
  // 魔法池活动与日常原生扩展
  mpAutoTower: boolean;
  mpAutoArena: boolean;
  mpAutoTrialTower: boolean;
  mpAutoDailyModules: boolean;
  mpXbgEnable: boolean;
  mpXbgDraws: number;
  mpXbgResets: number;
  mpXbgMinutes: number;
  mpXhdjEnable: boolean;
  mpXhdjSingle: boolean;
  mpXhdjFive: boolean;
  mpXhdjExchange: boolean;
  mpXhdjExchangeTime: string;
  mpXhdjExchangeItems: string[];
  mpDailyNobleGift: boolean;
  mpDailyCrystalRefresh: boolean;
  mpDailyRechargeGift: boolean;
  mpDailyYanlingGift: boolean;
  mpDailySealShop: boolean;
  mpDailySaleOffer: boolean;
  mpGoldEnable: boolean;
  mpGoldDailyGift: boolean;
  mpGoldAuraItems: string[];
  mpGoldBullionItems: string[];
  mpGoldMinutes: number;
  mpGemVaultEnable: boolean;
  mpGemVaultInlay: boolean;
  mpGemVaultCompose: boolean;
  mpGemVaultIdle: boolean;
  mpGemVaultBuy: boolean;
  mpGemVaultPoints: boolean;
  mpGemVaultBuyType: string;
  mpGemVaultProtected: string;
  mpGemVaultMinutes: number;
  mpFarmBoardEnable: boolean;
  mpFarmBoardSingle: boolean;
  mpFarmBoardFive: boolean;
  mpFarmBoardAuraBuy: boolean;
  mpFarmBoardCrystalBuy: boolean;
  mpFarmBoardReward: string;
  mpFarmBoardMinutes: number;
  mpXingjuEnable: boolean;
  mpXingjuDraw: boolean;
  mpXingjuCumulative: boolean;
  mpXingjuFree: boolean;
  mpXingjuAuraBuy: boolean;
  mpXingjuExchange: boolean;
  mpXingjuItems: string[];
  mpXingjuMinutes: number;
  mpDragonEnable: boolean;
  mpDragonHour: number;
  mpDragonHeight: number;
  mpDragonMinutes: number;
  mpDragonJump: boolean;
  mpDragonInvite: boolean;
  mpDragonQqList: string;
  mpDragonHeightGift: boolean;
  mpDragonRankGift: boolean;
  mpDragonFruit: boolean;
  mpDragonStall: boolean;
  mpDragonFertilize: boolean;
  mpDragonLand: number;
  mpDragonTool: string;
  mpAutoFamilyBattles: boolean;
  // 魔法池秘境与战事原生扩展
  mpTsmjEnable: boolean;
  mpTsmjAutoReward: boolean;
  mpTsmjChoice: string;
  mpTsmjHeroList: string;
  mpTsmjYanling: string;
  mpTsmjAutoDailyReward1: boolean;
  mpTsmjAutoDailyReward2: boolean;
  mpTsmjAutoDailyGift1: boolean;
  mpTsmjAutoDailyGift2: boolean;
  mpAutoWeekGifts: boolean;
  mpAutoWeek1Gift: boolean;
  mpAutoWeek2Gift: boolean;
  mpAutoJzzPotion: boolean;
  mpYzAutoTeam: boolean;
  mpYzLevel: number;
  mpSltSkipTime: boolean;
  mpZxzOnlyEquip: boolean;
  mpZxzOutfitEnable: boolean;
  mpZxzUndressForHeal: boolean;
  mpZxzOutfit1: string;
  mpZxzOutfit2: string;
  mpZxzOutfit3: string;
  mpZxzNoAttackTeam1: boolean;
  mpZxzSkipAttackTeam1: boolean;
  mpZxzEnable: boolean;
  mpZxzAutoReward: boolean;
  mpZxzTeamMode: string;
  mpZxzTeam1: string;
  mpZxzTeam2: string;
  mpZxzTeam3: string;
  mpZxzSeconds: number;
  mpZxzAutoAttack: boolean;
  mpZxzHealMode: string;
  mpZxzMinLife: number;
  mpZxzWaitEnabled: boolean;
  mpZxzWaitHour: number;
  mpZxzDefaultOrder: boolean;
  mpZxzAttackRules: string;
  mpJzzYanling: string;
  mpTtYanling: string;
  mpSltYanling: string;
  mpJjcYanling: string;
  mpJjcDiamondRefresh: boolean;
  mpJjcDiamondMax: number;
  mpPastureBattleShareGift: boolean;
  mpPastureBattleJifenGift: boolean;
  mpPastureBattleAchieveGift: boolean;
  mpPastureBattleShop: boolean;
  mpPastureBattleZxtcExc: string;
  mpPastureBattleXgmgExc: string;
  mpPastureBattleQmbzExc: string;
  mpPlantEnable: boolean;
  mpPlantHarvestDelay: number;
  mpPlantDisabledSeeds: string[];
  mpPlantXuanyuanMode: string;
  mpPlantXuanyuanRequireGreenTea: boolean;
  mpPlantGreenTeaPerSeed: number;
  mpPlantAutoGetRewards: boolean;
  mpPlantScoreTarget: number;
  mpPlantUseAdvSeed: boolean;
  mpPlantTargetBuffer: number;
  mpPlantPlanWeek1: string;
  mpPlantPlanWeek2: string;
  mpPlantPlanWeek3: string;
  mpPlantPlanWeek4: string;
  mpPlantPlanScoreTarget: string;
  mpPlantAdvSeedThreshold: number;
  mpPlantAdvSeedDays: string;
  mpPlantSkipPeriods: number;
  mpPlantPeriodSeedThreshold: number;
  mpPlantWeekSeedThreshold: number;
  mpPlantCountUnlimited: boolean;
  mpPlantPriority: string[];
  mpPlantExpNormalBuy: boolean;
  mpPlantStaminaNormalBuy: boolean;
  mpPlantRefineNormalBuy: boolean;
  mpPlantAllocExpNormal: number;
  mpPlantAllocStaminaNormal: number;
  mpPlantAllocRefineNormal: number;
  mpPlantMatureRemainRatio: number;
  mpPlantMatureSpecifyCrop: string[];

  // ===== 13. 农场 2.0 原生板块：矿山 & 矿工装备组套 =====
  mineAutoEnable: boolean;
  mineAutoDispatch: boolean;
  mineAutoUpgrade: boolean;
  mineAutoEgg: boolean;
  mineAutoFurnace: boolean;
  mineAutoCooperation: boolean;
  mineAutoPk: boolean;
  mineOutsideMinLv: number;
  mineOutsideMaxLv: number;
  mineStudyEnable: boolean;
  mineDreamSearchFree: boolean;
  mineChijingReward: boolean;
  mineZywjnEnable: boolean;
  mineZywjnMinBaoshi: number;
  mineEquipDecomposeLv: boolean;
  mineEquipDecomposeLan: boolean;
  mineEquipWearAuto: boolean;
  mineCoopAutoSale: boolean;
  mineCoopAutoWork: boolean;
  mineCoopShopItems: string;
  mineShopEnable: boolean;
  mineShopBuyIds: string;
  mineDreamArenaEnable: boolean;
  mineDreamArenaAutoReward: boolean;
  mineAutoEquipSuit: boolean;
  mineEquipSuitCount: number;
  mineEquipIgnoreIdx: string;
  mineEquipExcludeQualities: string[];
  mineAutoOutside: boolean;
  mineMenghuanEnable: boolean;
  mineAutoAddHp: boolean;
  mineFurnaceHighTier: boolean;
  mineAutoTasks: boolean;

  // ===== 14. 农场 2.0 原生板块：灵宝 =====
  lingbaoAutoEnable: boolean;
  lingbaoAutoLottery: boolean;
  lingbaoAutoDecompose: boolean;
  lingbaoKeepLocked: boolean;
  lingbaoAutoEquip: boolean;
  lingbaoNormalDraws: string[];
  lingbaoSpecialDraws: string[];
  lingbaoLingcuiChoice: string;
  lingbaoSpecialPool: string;
  lingbaoReplaceOrder: string;
  lingbaoHeroIndices: string;
  lingbaoForbid1Star: boolean;
  lingbaoForbid1Level: boolean;
  lingbaoForbidSameQuality: boolean;
  lingbaoIntervalMinutes: number;
  lingbaoKeepHigherPower: boolean;

  // ===== 15. 农场 2.0 原生扩展：家族科技升级 & 神兽供奉 =====
  familyTechAutoUpgrade: boolean;
  familyTechKeepPoints: number;
  familyTechPriority: string;
  familyTechMinCoupons: number;
  familyBeastAutoDonate: boolean;
  familyBeastDonateLimit: number;
  familyBeastKeepCount: number;
  familyBeastStartThreshold: number;
  familyBeastZhenlingStop: boolean;
  familyBeastZhuqueCounts: string;
  familyBeastQinglongCounts: string;
  familyBeastBaihuCounts: string;
  familyBeastXuanwuCounts: string;
  familyBeastZhuqueKeep: string;
  familyBeastQinglongKeep: string;
  familyBeastBaihuKeep: string;
  familyBeastXuanwuKeep: string;
  familyBeastRoundGap: number;

  // ===== 16. 互动活动中心（继承 ActivityOptions） =====
  nativeAutoMigratedV2: boolean;
}

/** 牧场设置（TMCOptionForm 全 7 页签） */
export interface RanchOptions {
  // ===== 1. 基本设置 · 我的牧场 =====
  refreshMyPasture: boolean;
  refreshMyPastureMinutes: number;
  myHelp: boolean;
  upWo: boolean;
  upPe: boolean;
  myPost: boolean;
  autoBuyFood: boolean;
  autoBuyFoodLow: number | string;
  autoBuy: boolean;
  useTool: boolean;
  autoFreshExp: boolean;
  autoFreshExpOnly: boolean;
  closeLoginSign: boolean;
  noHarvest: boolean;
  noHarvestMinutes: number;
  noMcFullBag: boolean;
  autoXunBao: boolean;

  // ===== 基本设置 · 好友牧场 =====
  helpScan: boolean;
  helpScanMinutes: number;
  friendHelp: boolean;
  lowLevel: boolean;
  lowLevelValue: number;
  scroungeDelay: boolean;
  scroungeDelayLow: number;
  scroungeDelayHigh: number;
  friendPost: boolean;
  fullPost: boolean;
  autoFeed: boolean;
  noScrounge: boolean;
  isHunter: boolean;

  // ===== 2. 动物设置 =====
  woAutoStock: boolean;
  peAutoStock: boolean;
  woSelect: WoSelect;
  peSelect: PeSelect;
  woBagFirst: boolean;
  peBagFirst: boolean;
  woAnimalId: number;
  peAnimalId: number;
  mcBookAnimal: boolean;
  lightAllAnimals: boolean;
  autoGoldAnimal: boolean;
  mchBookAnimal: boolean;

  // ===== 3. 大厅 | 大树 | 花园 =====
  autoFeedHigh: boolean;
  autoSaleHigh: boolean;
  highFeedBuyMode: string;
  autoHighTool: boolean;
  jzBuyTools: boolean;
  autoCallFlyHelp: boolean;
  autoSaleFly: boolean;
  birdDispatchRewards: string[];
  birdLevelUpRewards: string[];
  spritePlayGame: boolean;
  autoBuyToyJz: boolean;
  autoBuyToyJb: boolean;

  // ===== 4. 科研设置 =====
  woResearch: boolean;
  woResearchTarget: string;
  upWoKy: boolean;
  peResearch: boolean;
  peResearchTarget: string;
  upPeKy: boolean;

  // ===== 5. 出售设置 =====
  mcSaleOnlyIHave: boolean;
  mcAutoSale: boolean;
  mcAutoSaleKeep: number | string;
  mcSaleProductIds: string;
  mcCubOnlyIHave: boolean;
  mcAutoCubSale: boolean;
  mcAutoCubSaleKeep: number | string;
  mcCubSaleIds: string;

  // ===== 6. 白名单 =====
  mcWhiteNoHelp: boolean;
  mcWhiteNoScrounge: boolean;
  mcWhiteGift: boolean;

  // ===== 7. 系统设置 =====
  scanFriendRest: boolean;
  scanFriendEvery: number;
  scanFriendRestLow: number;
  scanFriendRestHigh: number;
  scanFriendDelayLow: number;
  scanFriendDelayHigh: number;
  checkServerTime: boolean;
  checkServerTimeMinutes: number;
  restDelay: boolean;
  workMinutes: number;
  restDelayMinutes: number;
  workUntil: boolean;
  workUntilMinutes: number;
  workUntilAction: string;
  onlyOneTime: boolean;
  closeIsMin: boolean;
  oneKeyPreset: string;

  // ===== 8. 逆向融合原生扩展：牧场养殖/偷产物/精灵表演场/牧场家族/老农梦境 =====
  mcAutoBookExchange: boolean;
  mcAutoGoldCard: boolean;
  mcGoldCardMin: number;
  mcGoldCardMature: boolean;
  mcAutoLuckyBag: boolean;
  mcStealHelpProduce: boolean;
  mcJingzuanExchangeTypes: string;
  mcLuckyBagIds: string;
  mcAutoUsePropIds: string;
  mcHallFriendHelp: boolean;
  spritePerformHome: boolean;
  spritePerformAway: boolean;
  spritePerformKeepLast: boolean;
  spritePerformAutoPk: boolean;
  spritePerformPkMax: number;
  spriteSecretBox: boolean;
  spriteSecretBoxSixOnly: boolean;
  spriteWarehouseUpLv: number;
  spriteAutoSellWarehouse: boolean;
  spriteGoldTree: boolean;
  spriteGoldTreeUpgrade: boolean;
  spriteAutoSchool: boolean;
  spriteAutoDailyMatch: boolean;
  spriteLordDailyGift: boolean;
  spritePerformHomeNum: number;
  spritePerformAwayNum: number;
  spriteUpgradePerforme: boolean;
  spriteKeepLuckyNum: number;
  spriteFamilyBattle: boolean;
  spriteNurtureEnable: boolean;
  spriteNurtureUpgrade: boolean;
  spriteNurtureUpstar: boolean;
  spriteShopEnable: boolean;
  spriteShopBuyIds: string;
  mcFamilyEnable: boolean;
  mcFamilySignMode: string;
  mcFamilyAutoTask: boolean;
  mcFamilyShopItems: string;
  mcFamilySponsorBox: boolean;
  mcFamilyDailyMission: boolean;
  mcFamilyBaokuFree: boolean;
  mcFamilyQihuanFree: boolean;
  mcFamilySpriteShopIds: string;
  mcFamilyMonthTaskDraw: boolean;
  mcFamilyMonthTaskExcIds: string;
  mcFamilyShiguangEnable: boolean;
  mcFamilyShiguangExcIds: string;
  mcFamilySpriteBattleEnable: boolean;
  dreamlandEnable: boolean;
  dreamlandAutoUpgrade: boolean;
  dreamlandUpgradeAccel: boolean;
  dreamlandBuildingMaxLv: number;
  dreamlandAutoStudy: boolean;
  dreamlandAutoForge: boolean;
  dreamlandSoldierType: number;
  dreamlandSoldiersSpeed: boolean;
  dreamlandAutoArena: boolean;
  dreamlandAutoGift: boolean;
  dreamlandDreamPrayer: boolean;
  dreamlandWeekBoss: boolean;
  dreamlandBoss1: boolean;
  dreamlandBoss2: boolean;
  dreamlandBoss3: boolean;
  dreamlandBoss4: boolean;
  dreamlandShanzhaiLevel: number;
  dreamlandShanzhaiTimes: number;
  dreamlandTrainBatchNum: number;
  dreamlandArenaTimes: number;
  dreamlandEquipWear: boolean;
  dreamlandEquipDecompose: boolean;
  dreamlandComposeHero: boolean;
  dreamlandOpenBag: boolean;
  dreamlandActDraw: boolean;
  dreamlandActFenshou: boolean;
  dreamlandActSenlin: boolean;
  dreamlandActBossRank: boolean;
  dreamlandActAlliance: boolean;
  dreamlandShopBuyIds: string;
  dreamlandExploreBuyIds: string;
  dreamlandAdvCourseIds: string;
  dreamlandWarartHeroIds: string;
  dreamlandAutoActivities: boolean;
  ranchFamilyRules: RanchFamilyRulesConfig;
  ranchEnhancements: RanchEnhancementsConfig;
  nativeAutoMigratedV2: boolean;
}

/** 全局/系统（主窗体 + 关闭提示 + 登录） */
export interface GlobalOptions {
  autoWorkAfterLogin: boolean;
  loginFarm: boolean;
  loginRanch: boolean;
  safeMode: boolean;
  serverTimeSync: boolean;
  antiFreqGuard: boolean;
  enablePacing: boolean;
  bossKey: string;
  autoShutdownSeconds: number;
}

export const FARM_DEFAULTS: FarmOptions = {
  // 普通农地
  refreshMyFarm: true, refreshMyFarmMinutes: 30,
  ncMyBeatBeast: true, ncFriendBeatBeast: true,
  myHelp: true,
  openLand: false, openRedLand: false, openBlackLand: false, openGlodLand: false,
  openPurpleLand: false, openBlueLand: false, openBlackGoldLand: false, openViPLand: false,
  fertilizeRule: 'none', fertilizeFirst: false, firstToolPriority: '普通化肥',
  fishFoodRule: 'none',
  autoUpgradeLevel: 0,
  autoFreshExpOnly: false, autoFreshExp: false,
  noHarvest: false, noHarvestMinutes: 30,
  useDqTool: false, useDqFish: false,
  // 许愿树
  wishGift: 'fertilizerFirst', noMakeWish: false, noToSelfWish: false, noAllStars: false,
  wishPool: 'restFirst',
  // 蜂巢
  autoHiveUpgrade: false, autoHiveUpgradeLevel: 2,
  autoFeedHive: false, noPayFeed: false, noPayFeedButFree: false,
  autoSellHoney: 'keep',
  // 运输机
  autoUseFlyTool: false, autoCommitFlyId: '点券订单', autoCommit24: false, noWorkOrder: false,
  autoUseFlyToolEdt: '免费刷新卡', autoFreshFlyEdt: '用免费刷新卡加速',
  autoCommit1: false, autoCommit3: false, autoCommit5: false, autoCommit6: false, autoCommit7: false, autoCommit8: false,
  // 杂项
  autoBuy25Tool: false, autoBuy25ToolLow: 0, autoYearTool: true, closeLoginSign: false,
  autoExchangeDq: false, autoExchangeDqLow: 0, autoExchangeDqTarget: '1',
  noFullBag: false, autoBuy25FishTool: false, autoBuy25FishToolLow: 0, beikeExchangeYouji: true,
  // 时光农地
  openTimeLand: false, autoFreshTimeExpOnly: false,
  open1Land: false, open2Land: false, open3Land: false, open4Land: false, timeAutoTool: false,
  // 好友农场
  friendHelp: true, lowLevel: false, lowLevelValue: 0,
  scroungeDelay: true, scroungeDelayLow: 100, scroungeDelayHigh: 1000,
  isDog: false, helpScan: true, helpScanMinutes: 60,
  noScrounge: false, noFish: false, shangGong: false, noRedLand: false,
  autoBad: true, onlyXianHuang: false, noWish: false,
  noStealByValue: false, noStealByValueMin: 0,
  alwaysGrass: false, onlyTuDiGong: false, always20: false, onlyDqFish: false, alwaysDq: false,
  // 家族
  jzExchange: false, jzExchangeItem: '红色&白色营养液', autoJoinFamily: false,
  autoAcceptFamily: false, autoOutFamily: false, autoFamilySignJs: false,
  familyXianBiExchange: [],
  // 深海探险
  qtAuto: true, qtAutoOil: false, qtAutoGo: false, qtAutoOrder: false, qtAutoOrderLow: 2,
  qtAutoUnlockQt: false, qtAutoUnlockOrder: false,
  qtAutoLevelUpDeep: false, qtAutoLevelUpNumb: 2, qtAutoLevelUpToDeep: 2,
  qtBanNumb: false, qtBanNumbList: '', qtAutoOrderMuch: false,
  qtExchangeItems: [], qtExtensionAuto: false,
  qtRunMode: '2', qtUseFreeWrench: true, qtUsePaidWrench: false, qtKeepPaidWrench: 0,
  qtOresLength: '1', qtOrderMinCoin: 0, qtOrderMinExp: 0, qtOrderMinOre: 1,
  qtKeepCoin: 10000, qtAutoResetShip: false, qtAutoSkill: false, qtAutoInstallSkill: false,
  qtAutoUnlockArea: '0', qtGoodsIds: '', qtMinShipDepth: 0,
  qtAutoSelectShip: true, qtShipIds: '', qtAutoSelectArea: '1', qtAreaIds: '',
  qtUpgradeShipId: 0, qtUpgradeDepth: 0,
  // 好友增删
  autoDelFriendsActive: '不删除任何好友', autoAcceptFriends: true,
  // 节气系统
  hbOrderKeep: '点券和节气订单', autoHbOrderCommit: true, autoHbCommitLastDay: true,
  hbOnlyWeekSeed: true, hbOrderLastOne: false, hbOrderLastOneMax: 2,
  hbOrderSunRadio: false, hbOrderSunRadioMin: 10,
  hbWeekScoreLimit: false, hbWeekScoreLimitMax: 1000,
  hbTodayOrderLimit: false, hbTodayOrderLimitMax: 15,
  hbOrderExcept: false, hbNoScroungeSeed: true,
  hbAutoShopBuy: true, hbAutoShopBuyItem: '节气点',
  hbWishSkill: true, hbWishSkillItem: '收获果实数量增加',
  hbOnlyWedGift: true, hbSpOrderMust: false,
  hbFirstSeed: true, hbFirstSeedIdx: '1', hbFirstWeekScoreLimit: false,
  // 时光农场
  autoTimeLimitedSeed: false, autoTimeFriend: false, timeOnlyInRoom: true,
  timeStopGift: false, timeOnlyTopLand: false,
  // 播种设置
  autoPlantSeed: false, landPlantStrategy: '背包内最赚钱种子', landPlantFallback: '订单缺少果实种子', landSameToPre: false, farmPlotRules: {},
  autoPlantTimeSeed: false, timeLandPlantStrategy: '背包内最赚钱种子', timeLandPlantFallback: '订单缺少果实种子', timeLandSameToPre: false, timeLandRules: {},
  timeLandPrimarySeedId: 0, timeLandFallbackSeedId: 0,
  // 鱼塘设置
  autoBuyFish: true, fishBagFirst: true, fishStockMode: '放养最赚点券', fishStockId: 0,
  mustDouble: false, levelUpPool: false, noHarvestFish: true, autoMussels: true,
  autoExchangeMussel: false, autoExchangeMusselItem: '白色&黄色营养液和升级所需稀有鱼碎片',
  // 加工坊
  autoWorkUpgrade: true, autoWorkUpgradeLevel: 2, autoWorkRecipe: true, autoWorkRecipeCount: 2,
  autoSaleRecipe: false, workUseCdTool: false, workStrategy: '每个都加工达到库存N个', workStockTarget: 3, workSelectedRecipeId: 0,
  noPayWorkTool: false, forZjOrder: false,
  // 种子精华
  autoFuse: false, fuseMode: '只用已3星种子', fuseSeedId: 0, autoSaleFuse: false, autoSaleFuseKeep: 200,
  // 路边小摊
  autoSaleNpc: false, autoSaleNpcCurrency: '点券', xtNoFull: false,
  xtSaleMoney: false, xtSaleCurrency: '点券', xtPriceMode: '最大',
  xtLevelUpShelf: false, xtLevelUpQuality: false, xtAutoAd: false, xtShelfSales: {},
  buyFromFri: false, xtFriendType: '任意好友', xtQqNum: '', buyFriMoneyType: '任意', buyFriCropType: '任意', friCrops: '',
  buyFromAd: false, buyAdMoneyType: '任意', xtAdCrops: '', xtBuyOrder: false, xtBuyWork: false, xtBuyLeast: false,
  // 魔法池
  autoMagicPool: false, mpOpenLand: false, mpUpgradeLand: false, mpAutoPlant: false,
  mpLowHpLands: 1, mpLowXlLands: 1, mpUseTool: false, mpToolTarget: '最低级',
  mpAddFood: false, mpOnlyBag: false, mpAutoPk: true,
  autoMpTower: false, autoMpTowerSquad: '全上', autoDown5: false, autoDown5Floor: 1,
  onlyBoss: false, autoDown5Blood: false, autoDown5BloodPct: 1, mpNoUp: false, mpTowerNoFeed: false,
  mpSpeedFirst: false, mpDestinyFirst: false,
  mpSpGreenExp: false, mpSpGreenHp: false, mpSpGreenXl: false, mpSpGreenXuanYuan: false,
  mpXuanYuanFirstCount: 20, noZhuZao: false, mpExchangeItems: [],
  // 出售设置
  saleOnlyIHave: true, autoSaleCrops: false, autoSaleFruitIds: '', autoSaleCropsKeep: 200,
  saleExceptMill: true, saleExceptShop: true,
  saleOnlyIHaveSeeds: true, autoSaleSeeds: false, autoSaleSeedIds: '', autoSaleSeedsKeep: 200, saleExceptMillSeeds: true,
  autoSaleFishes: false,
  // 白名单
  ncWhiteNoScrounge: true, ncWhiteNoHelp: true, ncWhiteNoBad: true,
  // 系统设置
  scanFriendRest: true, scanFriendEvery: 30, scanFriendRestLow: 15, scanFriendRestHigh: 20,
  scanFriendDelayLow: 500, scanFriendDelayHigh: 1000,
  checkServerTime: true, checkServerTimeMinutes: 120,
  restDelay: true, workMinutes: 120, restDelayMinutes: 30,
  workUntil: true, workUntilMinutes: 360, workUntilAction: '退出程序',
  onlyOneTime: true, closeIsMin: false, oneKeyPreset: '默认',
  // 菜地/仓库/时光/节气原生扩展
  plantingRules: '', landPlantRulesEnable: false, landPlantRules: '', autoBuySeeds: true, priorityMissingFruit: false,
  fertilizeMode: 'stage', fertilizeInterval: 30, fertilizePreHarvestRules: '', fertilizeVipRules: '', fertilizeVipPreHarvestRules: '',
  gloveHarvestType: 'none', gloveHarvestJieqiOnly: false,
  instantCookedJieqi: false, instantCookedSecondSeason: false,
  farmLandPurchaseJieqi: false, farmLandPurchaseJieqiLimit: 1, farmLandFertilizeToolId: 1,
  yingyangyeTask: true, yingyangyeFreeBuy: true,
  xiaoxianEnable: false, xiaoxianTargets: ['小仙女', '土地公', '财神爷', '仙皇'],
  autoLockJieqiCrop: true, autoLockCropIds: '', autoLockFishIds: '',
  storageLockFoodFest: '0', storageLockJieqiCurr: '1', storageLockJieqiPast: '0',
  storageLockPlaneOrder: '0', storageLockXiaotan: '0', storageLockWorkshop: '0',
  storageLockOrderHouse: '0', storageLockGrass: '0', storageLockOtherUnlock: '0',
  timePlantingRules: '', timeAutoBuySeed: true, timeAutoRipen: false, timeAutoDigExpired: false,
  timePlantSourceMode: 'rules', timeFertilizeToolId: 7, timeFertilizeStage: 'all',
  timeAutoSellRice: true, timeAutoAnswerNpc: true, timeAutoClaimTask: true,
  yardAutoGongfeng: true, yardAutoGongfengLj: false, yardAutoVisitorTasks: true, yardAbandonTasks: '', yardForbiddenNpcs: '', yardKeepTreasures: '',
  yardGiftMode: '1', yardClaimFavor: true,
  yardFixedRoomCheckIn: true,
  yardAutoClaimBadge: true,
  yardTreasureSingle: false, yardTreasureTen: false, yardTreasureMax: 0, yardAutoClaimTreasureReward: true,
  yardSubmitTreasureQualities: [],
  yardAutoSellTreasure: true, yardAutoExchangeTreasure: true,
  vipGardenEnable: false, vipGardenSmartMode: true, vipGardenAutoUpgrade: false, vipGardenAutoSale: true,
  jqStealEnable: false, jqStealFriends: '', jqStealOtherHour: 12,
  farmJudgeScore: true, moneyCouponChange: '', vipBuyFertilizer: false, couponBuyFertilizerMin: 0,
  farmExpMode: 'off', farmUpgradeLands: [], vipLandPlantRules: '', vipLandAutoBuySeeds: false,
  vipGardenAutoShow: false, vipGardenMaxLevel: 100, vipGardenSaveVcoin: 140000,
  vipGardenSaleMaxMl: 500, vipGardenSaveAmount: 0, vipGardenLeafToolId: 24, vipGardenMaxToolCount: 50,
  friendFarmScanEnable: false, friendFarmScanModes: ['operable'], friendFarmPriorityUins: '', friendFarmScanIntervalMinutes: 30,
  xiaoxianAddFriends: [], xiaoxianDeleteFriend: false, xiaoxianContribution: [],
  jieqiScoreReward: true, jieqiSkillUpgrade: false, jieqiToolExchange: false,
  farmFunctionRules: {},
  landStrategy: { refuseHarvestIds: [], refuseDigIds: [], gloveWeekdays: [], secondSeasonWeekdays: [] },
  timeFarmStrategy: {
    seedPlans: {}, fallbackSeedId: 6085, ripenToolId: 7,
    fertilizeIntervalMinutes: 30, fertilizerBySeasonStage: [], fertilizeSeedIds: [],
  },
  jieqiScorePlans: {
    active: 'A',
    A: { weekTargets: [1000, 2500, 5000, 8000], taskLimit: 50, threshold: 0, allowSpecial: true, allowExceed: false, rewardHour: 18, exchangeHour: 20, skillIds: [], skillTargetLevel: 30 },
    B: { weekTargets: [1000, 2500, 5000, 8000], taskLimit: 50, threshold: 0, allowSpecial: true, allowExceed: false, rewardHour: 18, exchangeHour: 20, skillIds: [], skillTargetLevel: 30 },
    C: { weekTargets: [1000, 2500, 5000, 8000], taskLimit: 50, threshold: 0, allowSpecial: true, allowExceed: false, rewardHour: 18, exchangeHour: 20, skillIds: [], skillTargetLevel: 30 },
  },
  vipGardenStrategy: {
    plots: [], legacyPlots: [], useLandTool: false, landToolId: -2,
    useSpeedTool: false, useLeafTool: false, useCooldownTool: false,
    maxVines: 0, minDaysForTool: 0, maxGrowthForTool: 0,
  },
  funcTransportEnable: false, funcTransportAutoRefresh: false, funcTransportFreeCd: false,
  funcSeedEssenceEnable: false, funcSeedEssenceIds: '', funcSeedEssenceKeep: 10, funcSeedEssenceSaleKeep: 1000000,
  funcBeeEnable: false, funcBeeHoneyMode: 'keep',
  funcXiaotanEnable: false, funcXiaotanAutoUpgrade: true, funcXiaotanAutoAdv: true,
  funcWorkshopEnable: false, funcWorkshopAutoUpgrade: true, funcWorkshopFreeCd: false, funcWorkshopRecipeIds: '', funcWorkshopSaleKeep: -1,
  funcWishEnable: false, funcWishMagicWand: false, funcWishVstarMode: 'none', funcWishHelpFriend: false,
  funcOrderHouseEnable: false, funcOrderHouseDiamondOnly: false, funcOrderHouseAutoRefresh: false,
  funcFishEnable: false, funcFishFoodId: 0, funcFishPieceCompose: false,
  funcBulingExchangeIds: '', funcOpenLuckyBags: false, funcPkgAutoOpen: false, funcPkgIds: '171,31,105',
  // 魔法池原生扩展（宝石/守卫装备/言灵/梦幻竞技场/牧野争霸）
  mpAutoGemSynth: false, mpGemTypes: [], mpGemTargetLevel: 8,
  mpGemRoundGap: 6, mpGemEmbedOn: true, mpGemEmbedLv: 7, mpGemUngemThreshold: 7,
  mpGemFallbackLowLv: false, mpGemPriorityHeroes: '', mpGemIgnoreEquipNames: '',
  mpAutoGuardEquip: false, mpGuardEquipExcludeQualities: [],
  mpAutoYanling: false, mpYanlingMode: 'both', mpYanlingRules: '', mpYanlingIgnore: '',
  mpDreamArenaEnable: false, mpDreamArenaAutoUnset: false, mpDreamArenaMaxPower: 0,
  mpDreamArenaExcludeQQs: '', mpDreamArenaSpecifyQQs: '', mpDreamArenaPkIndex: 0,
  mpDreamArenaPkPower: 0, mpDreamArenaMonthRewardSkip: true, mpDreamArenaPkQQNumbers: '',
  mpDreamArenaPkQQPower: 0, mpDreamArenaMinSelfRank: 0,
  mpDreamArenaGroup1: '', mpDreamArenaGroup2: '', mpDreamArenaGroup3: '',
  mpDreamArenaSchedule: { consumeAt: null, removeDefenseAt: null, restoreDefenseAt: null, rankWatch: [], revengeRefresh: false, defenseTeam: 1 },
  mpPastureBattleEnable: false, mpPastureBattleAutoTeam: true, mpPastureBattleTeamMode: '0',
  mpPastureBattleTeam1: '0', mpPastureBattleTeam2: '0', mpPastureBattleTeam3: '0',
  mpPastureBattleYanling1: 0, mpPastureBattleYanling2: 0, mpPastureBattleYanling3: 0,
  mpPastureBattleTeamJoin: false, mpPastureBattleShareGift: false,
  mpAutoTower: true, mpAutoArena: false, mpAutoTrialTower: false, mpAutoDailyModules: true, mpAutoFamilyBattles: true,
  mpXbgEnable: false, mpXbgDraws: 1, mpXbgResets: 0, mpXbgMinutes: 120,
  mpXhdjEnable: false, mpXhdjSingle: false, mpXhdjFive: false,
  mpXhdjExchange: false, mpXhdjExchangeTime: '2', mpXhdjExchangeItems: [],
  mpDailyNobleGift: true, mpDailyCrystalRefresh: true, mpDailyRechargeGift: true, mpDailyYanlingGift: true,
  mpDailySealShop: false, mpDailySaleOffer: false,
  mpGoldEnable: false, mpGoldDailyGift: false, mpGoldAuraItems: [], mpGoldBullionItems: [], mpGoldMinutes: 60,
  mpGemVaultEnable: false, mpGemVaultInlay: true, mpGemVaultCompose: true, mpGemVaultIdle: true,
  mpGemVaultBuy: false, mpGemVaultPoints: false, mpGemVaultBuyType: '', mpGemVaultProtected: '', mpGemVaultMinutes: 60,
  mpFarmBoardEnable: false, mpFarmBoardSingle: true, mpFarmBoardFive: false, mpFarmBoardAuraBuy: false,
  mpFarmBoardCrystalBuy: false, mpFarmBoardReward: '', mpFarmBoardMinutes: 60,
  mpXingjuEnable: false, mpXingjuDraw: false, mpXingjuCumulative: false, mpXingjuFree: false,
  mpXingjuAuraBuy: false, mpXingjuExchange: false, mpXingjuItems: [], mpXingjuMinutes: 60,
  mpDragonEnable: false, mpDragonHour: 6, mpDragonHeight: 20, mpDragonMinutes: 60,
  mpDragonJump: true, mpDragonInvite: true, mpDragonQqList: '', mpDragonHeightGift: true, mpDragonRankGift: true,
  mpDragonFruit: true, mpDragonStall: true, mpDragonFertilize: true, mpDragonLand: 1, mpDragonTool: '1',
  mpTsmjEnable: false, mpTsmjAutoReward: true,
  mpTsmjChoice: '1', mpTsmjHeroList: '', mpTsmjYanling: '101',
  mpTsmjAutoDailyReward1: true, mpTsmjAutoDailyReward2: true,
  mpTsmjAutoDailyGift1: true, mpTsmjAutoDailyGift2: true,
  mpAutoWeekGifts: true, mpAutoWeek1Gift: true, mpAutoWeek2Gift: true,
  mpAutoJzzPotion: false,
  mpYzAutoTeam: true, mpYzLevel: 36, mpSltSkipTime: true,
  mpZxzOnlyEquip: false, mpZxzNoAttackTeam1: false, mpZxzSkipAttackTeam1: false,
  mpZxzOutfitEnable: false, mpZxzUndressForHeal: false, mpZxzOutfit1: '', mpZxzOutfit2: '', mpZxzOutfit3: '',
  mpZxzEnable: false, mpZxzAutoReward: false, mpZxzTeamMode: '2', mpZxzTeam1: '', mpZxzTeam2: '', mpZxzTeam3: '', mpZxzSeconds: 60,
  mpZxzAutoAttack: true, mpZxzHealMode: '3', mpZxzMinLife: 0, mpZxzWaitEnabled: false,
  mpZxzWaitHour: 22, mpZxzDefaultOrder: true, mpZxzAttackRules: '',
  mpJzzYanling: '101', mpTtYanling: '101', mpSltYanling: '101', mpJjcYanling: '101',
  mpJjcDiamondRefresh: false, mpJjcDiamondMax: 100,
  mpPastureBattleJifenGift: false, mpPastureBattleAchieveGift: false,
  mpPastureBattleShop: false, mpPastureBattleZxtcExc: '', mpPastureBattleXgmgExc: '', mpPastureBattleQmbzExc: '',
  mpPlantEnable: false, mpPlantHarvestDelay: 0, mpPlantDisabledSeeds: [],
  mpPlantXuanyuanMode: '0', mpPlantXuanyuanRequireGreenTea: true, mpPlantGreenTeaPerSeed: 1,
  mpPlantAutoGetRewards: false, mpPlantScoreTarget: 0, mpPlantUseAdvSeed: false, mpPlantTargetBuffer: 1.1,
  mpPlantPlanWeek1: '', mpPlantPlanWeek2: '', mpPlantPlanWeek3: '', mpPlantPlanWeek4: '',
  mpPlantPlanScoreTarget: '', mpPlantAdvSeedThreshold: 21, mpPlantAdvSeedDays: '',
  mpPlantSkipPeriods: 0, mpPlantPeriodSeedThreshold: 0, mpPlantWeekSeedThreshold: 0,
  mpPlantCountUnlimited: true, mpPlantPriority: [],
  mpPlantExpNormalBuy: false, mpPlantStaminaNormalBuy: false, mpPlantRefineNormalBuy: false,
  mpPlantAllocExpNormal: 0, mpPlantAllocStaminaNormal: 0, mpPlantAllocRefineNormal: 0,
  mpPlantMatureRemainRatio: 0, mpPlantMatureSpecifyCrop: [],
  // 矿山 & 矿工装备组套（默认开启安全日常托管：收派矿/砸蛋/熔炉/合作社/梦幻/任务）
  mineAutoEnable: true, mineAutoDispatch: true, mineAutoUpgrade: false, mineAutoEgg: true,
  mineAutoFurnace: true, mineAutoCooperation: true,
  mineAutoPk: false, mineOutsideMinLv: 51, mineOutsideMaxLv: 130, mineStudyEnable: true,
  mineDreamSearchFree: true, mineChijingReward: true, mineZywjnEnable: false, mineZywjnMinBaoshi: 10000,
  mineEquipDecomposeLv: false, mineEquipDecomposeLan: false, mineEquipWearAuto: false,
  mineCoopAutoSale: true, mineCoopAutoWork: true, mineCoopShopItems: '',
  mineShopEnable: false, mineShopBuyIds: '',
  mineDreamArenaEnable: true, mineDreamArenaAutoReward: true,
  mineAutoEquipSuit: false, mineEquipSuitCount: 0,
  mineEquipIgnoreIdx: '', mineEquipExcludeQualities: [],
  mineAutoOutside: false, mineMenghuanEnable: true, mineAutoAddHp: true, mineFurnaceHighTier: false, mineAutoTasks: true,
  // 灵宝（默认开启自动巡检，抽奖/分解/装配独立开关控制）
  lingbaoAutoEnable: true, lingbaoAutoLottery: false, lingbaoAutoDecompose: false, lingbaoKeepLocked: true, lingbaoAutoEquip: false,
  lingbaoNormalDraws: [], lingbaoSpecialDraws: [], lingbaoLingcuiChoice: '1', lingbaoSpecialPool: '1',
  lingbaoReplaceOrder: '1', lingbaoHeroIndices: '', lingbaoForbid1Star: false, lingbaoForbid1Level: false,
  lingbaoForbidSameQuality: false, lingbaoIntervalMinutes: 60, lingbaoKeepHigherPower: true,
  // 家族科技 & 神兽供奉
  familyTechAutoUpgrade: false, familyTechKeepPoints: 30000, familyTechPriority: '', familyTechMinCoupons: 0,
  familyBeastAutoDonate: false, familyBeastDonateLimit: -1, familyBeastKeepCount: 0,
  familyBeastStartThreshold: 100, familyBeastZhenlingStop: false,
  familyBeastZhuqueCounts: '', familyBeastQinglongCounts: '', familyBeastBaihuCounts: '', familyBeastXuanwuCounts: '',
  familyBeastZhuqueKeep: '', familyBeastQinglongKeep: '', familyBeastBaihuKeep: '', familyBeastXuanwuKeep: '',
  familyBeastRoundGap: 12,
  // 互动活动中心（默认开启农场/牧场日常活动自动巡检，抽奖/兑换及各专项活动规则独立可控）
  activityAutoEnable: true, activityFarmEnable: true, activityRanchEnable: true,
  activityAutoLottery: false, activityAutoExchange: false, activityLastDayOnly: true,
  activityEarlyWarning: false,
  activityDisabledIds: [], activityScheduleHours: '6,16',
  activityEveningEnabled: false, activityRetryMinutes: 60,
  actPartConvMode: 'preset', actPartConvPrizeIds: [], actPartConvMaterialIds: [],
  // 农场特色活动专项配置
  actXingjuExchange: true, actXingjuExchange500: false,
  actYanlingFreeOnly: true, actYanlingExchange: false,
  actWuhuamixinExchange: true,
  actMuguangExchange: true, actMuguangGongde: true, actMuguangDianji: true,
  actZhuanzhuanleOn20: true, actXianhuangBet: false, actMineJingding: false, actXianhuangExchange: false, actFarmFriendNo: true,
  actFarmPassportNormal: true, actFarmPassportMaster: true, actFarmPassportFinal: true, actFarmPassportMasterFinal: true,
  // 矿山特色活动专项配置
  actMinePassportNormal: true, actMinePassportMaster: true, actMinePassportFinal: true, actMinePassportMasterFinal: true,
  actMineXinnianGet: true, actMineXinnianTimeGet: true,
  actMineYdczfl7000: false, actMineUnearthChange: true,
  actPartConvEnable: false, actPartConvExTime: '21:30',
  actPartConvOrderXsmpy: '3,2,6,1,4,5',
  actPartConvOrderGjsp: '1,4,2,3,5,6',
  actPartConvOrderCjjj: '1,4,2,3,5,6',
  actKaikaileEnable: false, actKaikaileMethod: '1,1', actKaikaileOpenCount: '',
  actKaikaileExchangeList: '', actKaikaileTicketTarget: '', actKaikaileReserveBaoshi: '',
  actKaikaileLastDay: true,
  // 牧场特色活动专项配置
  actJinglingQiyuRaffle: true, actJinglingQiyuExchange: true,
  actShouhuoExchange: false, actShouhuoNoLp: true, actShouhuoList: '',
  // 三大联机互动活动（浮生若梦 / 鱼跃龙门 / 舌尖美食）
  actFsrmEnable: false, actFsrmAutoSearch: false, actFsrmAgreeModel: '0', actFsrmInviteQqList: '',
  actYylmEnable: false, actYylmAutoJump: false, actYylmAutoGet: true, actYylmAutoGetRankGift: true,
  actYylmAgreeModel: '0', actYylmInviteQqList: '',
  actSjmsEnable: false, actSjmsFree: true, actSjmsCook: false, actSjmsCookArea: '1,2',
  actSjmsMap: true, actSjmsMeishi: true, actSjmsXunzhang: false,
  nativeAutoMigratedV2: true,
};

export const RANCH_DEFAULTS: RanchOptions = {
  // 我的牧场
  refreshMyPasture: true, refreshMyPastureMinutes: 30,
  myHelp: true, upWo: false, upPe: false, myPost: true,
  autoBuyFood: true, autoBuyFoodLow: 100, autoBuy: false,
  useTool: false, autoFreshExp: false, autoFreshExpOnly: false,
  closeLoginSign: false, noHarvest: false, noHarvestMinutes: 30,
  noMcFullBag: false, autoXunBao: true,
  // 好友牧场
  helpScan: true, helpScanMinutes: 60, friendHelp: true,
  lowLevel: false, lowLevelValue: 0,
  scroungeDelay: true, scroungeDelayLow: 100, scroungeDelayHigh: 1000,
  friendPost: true, fullPost: true, autoFeed: false, noScrounge: false, isHunter: false,
  // 动物设置
  woAutoStock: true, peAutoStock: true,
  woSelect: 'bagFirst', peSelect: 'topLevel', woBagFirst: true, peBagFirst: false, woAnimalId: 0, peAnimalId: 0,
  mcBookAnimal: false, lightAllAnimals: false, autoGoldAnimal: false, mchBookAnimal: false,
  // 大厅|大树|花园
  autoFeedHigh: true, autoSaleHigh: false, highFeedBuyMode: '金币购买饲料',
  autoHighTool: false, jzBuyTools: false,
  autoCallFlyHelp: false, autoSaleFly: true,
  birdDispatchRewards: ['金钻', '金币', '经验', '精力', '点券', '奇遇币'],
  birdLevelUpRewards: ['金钻', '金币', '经验', '精力', '点券', '奇遇币'],
  spritePlayGame: true, autoBuyToyJz: true, autoBuyToyJb: true,
  // 科研设置
  woResearch: false, woResearchTarget: '1100', upWoKy: false,
  peResearch: false, peResearchTarget: '1605', upPeKy: false,
  // 出售设置
  mcSaleOnlyIHave: true, mcAutoSale: false, mcAutoSaleKeep: 200, mcSaleProductIds: '',
  mcCubOnlyIHave: true, mcAutoCubSale: false, mcAutoCubSaleKeep: 200, mcCubSaleIds: '',
  // 白名单
  mcWhiteNoHelp: true, mcWhiteNoScrounge: true, mcWhiteGift: false,
  // 系统设置
  scanFriendRest: true, scanFriendEvery: 30, scanFriendRestLow: 15, scanFriendRestHigh: 20,
  scanFriendDelayLow: 500, scanFriendDelayHigh: 1000,
  checkServerTime: true, checkServerTimeMinutes: 120,
  restDelay: true, workMinutes: 120, restDelayMinutes: 30,
  workUntil: true, workUntilMinutes: 360, workUntilAction: '退出程序',
  onlyOneTime: true, closeIsMin: false, oneKeyPreset: '默认',
  // 牧场养殖/精灵表演场/牧场家族/老农梦境原生扩展
  mcAutoBookExchange: false, mcAutoGoldCard: false, mcGoldCardMin: 5, mcGoldCardMature: false,
  mcAutoLuckyBag: true, mcStealHelpProduce: true,
  mcJingzuanExchangeTypes: '', mcLuckyBagIds: '350,351,352,353', mcAutoUsePropIds: '', mcHallFriendHelp: false,
  spritePerformHome: false, spritePerformAway: false, spritePerformKeepLast: false,
  spritePerformAutoPk: false, spritePerformPkMax: 2,
  spriteSecretBox: false, spriteSecretBoxSixOnly: false, spriteWarehouseUpLv: 0, spriteAutoSellWarehouse: false,
  spriteGoldTree: true, spriteGoldTreeUpgrade: false, spriteAutoSchool: false,
  spriteAutoDailyMatch: false, spriteLordDailyGift: true,
  spritePerformHomeNum: 1, spritePerformAwayNum: 9, spriteUpgradePerforme: false,
  spriteKeepLuckyNum: 0, spriteFamilyBattle: false,
  spriteNurtureEnable: false, spriteNurtureUpgrade: true, spriteNurtureUpstar: true,
  spriteShopEnable: false, spriteShopBuyIds: '',
  mcFamilyEnable: true, mcFamilySignMode: 'normal', mcFamilyAutoTask: true, mcFamilyShopItems: '', mcFamilySponsorBox: true,
  mcFamilyDailyMission: true, mcFamilyBaokuFree: true, mcFamilyQihuanFree: true, mcFamilySpriteShopIds: '',
  mcFamilyMonthTaskDraw: true, mcFamilyMonthTaskExcIds: '', mcFamilyShiguangEnable: false, mcFamilyShiguangExcIds: '',
  mcFamilySpriteBattleEnable: false,
  dreamlandEnable: true, dreamlandAutoUpgrade: false, dreamlandUpgradeAccel: false, dreamlandBuildingMaxLv: 30,
  dreamlandAutoStudy: false, dreamlandAutoForge: false, dreamlandSoldierType: 1, dreamlandSoldiersSpeed: false,
  dreamlandAutoArena: false, dreamlandAutoGift: true,
  dreamlandDreamPrayer: true, dreamlandWeekBoss: true,
  dreamlandBoss1: true, dreamlandBoss2: true, dreamlandBoss3: true, dreamlandBoss4: true,
  dreamlandShanzhaiLevel: 0, dreamlandShanzhaiTimes: 3,
  dreamlandTrainBatchNum: 50, dreamlandArenaTimes: 5,
  dreamlandEquipWear: false, dreamlandEquipDecompose: false, dreamlandComposeHero: true, dreamlandOpenBag: true,
  dreamlandActDraw: true, dreamlandActFenshou: true, dreamlandActSenlin: true,
  dreamlandActBossRank: true, dreamlandActAlliance: true,
  dreamlandShopBuyIds: '', dreamlandExploreBuyIds: '',
  dreamlandAdvCourseIds: '', dreamlandWarartHeroIds: '', dreamlandAutoActivities: true,
  ranchFamilyRules: { hours: [], openLuckyBagIds: [], releaseSpriteIds: [], homeSpriteIds: [], awaySpriteIds: [], actions: {} },
  ranchEnhancements: { goldCardBookOnly: false, birdFriendHelp: false, birdFriendHelpTypes: [], friendProduceHelp: false, warehouseSellKeep: 0, showFreeStaminaOnly: false },
  nativeAutoMigratedV2: true,
};

export const GLOBAL_DEFAULTS: GlobalOptions = {
  autoWorkAfterLogin: true,
  loginFarm: true, loginRanch: true,
  safeMode: false, serverTimeSync: true,
  antiFreqGuard: true,
  enablePacing: true,
  bossKey: 'Ctrl+Alt+Q',
  autoShutdownSeconds: 0,
};

const desktopWorkTimeRanges = [
  ['workMinutes', 0, 999, '连续工作分钟数'],
  ['restDelayMinutes', 0, 999, '自动休息分钟数'],
  ['workUntilMinutes', 0, 9999, '定时停止分钟数'],
] as const;

const NATIVE_OPTION_RANGES = {
  farm: [
    ['timeLandPrimarySeedId', 0, 2147483647, '时光默认优先种子编号'],
    ['timeLandFallbackSeedId', 0, 2147483647, '时光默认备选种子编号'],
    ...desktopWorkTimeRanges,
    ['refreshMyFarmMinutes', 15, 120, '农场刷新间隔'],
    ['autoExchangeDqLow', 0, 999, '自动兑换点券余额门槛（千万）'],
    ['autoBuy25ToolLow', 0, 99999999, '高速肥库存门槛'],
    ['autoBuy25FishToolLow', 0, 99999999, '高级鱼食库存门槛'],
    ['noStealByValueMin', 0, 9999, '好友作物售价门槛'],
    ['helpScanMinutes', 10, 999, '农场小手刷新间隔'],
    ['scanFriendEvery', 0, 999, '农场翻阅批次人数'],
    ['noHarvestMinutes', 1, 2880, '农场延迟收获时间'],
    ['autoHiveUpgradeLevel', 2, 25, '蜂巢升级目标等级'],
    ['autoWorkUpgradeLevel', 1, 20, '加工坊升级目标等级'],
    ['autoWorkRecipeCount', 1, 2, '每次自动加工数量'],
    ['workStockTarget', 1, 99, '加工坊成品库存目标'],
    ['fuseSeedId', 0, 2147483647, '指定提取种子编号'],
    ['autoSaleFuseKeep', 0, 99999, '种子精华保留数量'],
    ['hbOrderSunRadioMin', 9, 14, '节气订单阳光系数下限'],
    ['hbTodayOrderLimitMax', 1, 999, '节气今日订单上限'],
    ['hbWeekScoreLimitMax', 200, 10000, '节气本周积分上限'],
    ['mpLowHpLands', 0, 36, '魔法池体力果实块数'],
    ['mpLowXlLands', 0, 36, '魔法池洗练果实块数'],
    ['mpXuanYuanFirstCount', 0, 99, '魔法池玄元种子数量'],
    ['autoSaleCropsKeep', 0, 99999, '农场果实保留数量'],
    ['autoSaleSeedsKeep', 0, 99999, '农场种子保留数量'],
    ['autoDown5Floor', 6, 999, '通天塔撤退楼层'],
    ['autoDown5BloodPct', 1, 99999, '通天塔损血阈值'],
  ],
  ranch: [
    ...desktopWorkTimeRanges,
    ['autoBuyFoodLow', 10, 6600, '牧场补草阈值'],
    ['refreshMyPastureMinutes', 30, 120, '牧场刷新间隔'],
    ['helpScanMinutes', 10, 999, '牧场小手刷新间隔'],
    ['mcAutoSaleKeep', 0, 99999, '牧场副产品保留数量'],
    ['mcAutoCubSaleKeep', 0, 99999, '牧场幼崽保留数量'],
  ],
} as const;

function isFarmSaleReserveText(key: string, value: unknown): value is string {
  return (key === 'autoSaleCropsKeep' || key === 'autoSaleSeedsKeep')
    && typeof value === 'string' && /^\d{1,5}$/.test(value);
}

function isRanchSaleReserveText(key: string, value: unknown): value is string {
  return (key === 'mcAutoSaleKeep' || key === 'mcAutoCubSaleKeep')
    && typeof value === 'string' && /^\d{1,5}$/.test(value);
}

export function nativeOptionRangeError(
  domain: keyof typeof NATIVE_OPTION_RANGES,
  patch: Record<string, unknown>,
  previous: Partial<Record<keyof FarmOptions | keyof RanchOptions, unknown>>,
): string | undefined {
  if (domain === 'farm' && Object.hasOwn(patch, 'timeLandRules') && !validTimeLandRules(patch.timeLandRules)) {
    return '时光土地的编号、播种策略或种子编号有误';
  }
  if (domain === 'farm' && Object.hasOwn(patch, 'farmPlotRules') && !validFarmPlotRules(patch.farmPlotRules)) {
    return '菜地的编号、播种策略或种子编号有误';
  }
  if (domain === 'farm') {
    if (Object.hasOwn(patch, 'activityRetryMinutes') && patch.activityRetryMinutes !== 5 && patch.activityRetryMinutes !== 60) {
      return '活动重试间隔仅支持 5 分钟或 60 分钟';
    }
    if (Object.hasOwn(patch, 'actPartConvMode') && patch.actPartConvMode !== 'preset' && patch.actPartConvMode !== 'selected') {
      return '碎片兑换模式仅支持 preset 或 selected';
    }
    for (const [key, label] of [
      ['actPartConvPrizeIds', '碎片兑换奖励列表'],
      ['actPartConvMaterialIds', '碎片兑换材料列表'],
    ] as const) {
      if (!Object.hasOwn(patch, key)) continue;
      const val = patch[key];
      if (!Array.isArray(val) || val.some((item) => typeof item !== 'number' || !Number.isInteger(item) || item <= 0)) {
        return `${label}须为正整数数组`;
      }
    }
    if (Object.hasOwn(patch, 'activityScheduleHours')) {
      const raw = patch.activityScheduleHours;
      if (typeof raw !== 'string') return '活动执行时段须为逗号分隔的 0-23 整点';
      const tokens = raw.split(/[\s,，;；]+/).filter(Boolean);
      if (tokens.some((t) => !/^\d{1,2}$/.test(t) || Number(t) < 0 || Number(t) > 23)) {
        return '活动执行时段仅允许 0 至 23 之间的整点';
      }
    }
  }
  if (domain === 'ranch') {
    for (const key of ['mcSaleProductIds', 'mcCubSaleIds']) {
      if (!Object.hasOwn(patch, key)) continue;
      const value = patch[key];
      if (typeof value !== 'string' || value.split(/[\s/,，、|;]+/).filter(Boolean)
        .some((token) => !/^\d+$/.test(token) || Number(token) <= 0 || Number(token) > 2_147_483_647)) return '牧场自动售出名单包含无效编号';
    }
  }
  for (const [key, min, max, label] of NATIVE_OPTION_RANGES[domain]) {
    if (!Object.hasOwn(patch, key)) continue;
    const value = patch[key];
    // 旧版已保存的越界值仍可随整张表原样提交，编辑这个字段时再校验。
    if (value === previous[key] || (domain === 'farm' && isFarmSaleReserveText(key, value))
      || (domain === 'ranch' && isRanchSaleReserveText(key, value))) continue;
    if (typeof value !== 'number' || !Number.isInteger(value) || value < min || value > max) {
      return `${label}须为 ${min} 至 ${max} 之间的整数`;
    }
  }
}

function validPlotNumber(id: unknown): boolean {
  return typeof id === 'number' && Number.isSafeInteger(id) && id >= 0 && id <= 2_147_483_647;
}

export function validLandPlantingRule(rule: unknown): rule is LandPlantingRule {
  if (!rule || typeof rule !== 'object' || Array.isArray(rule)) return false;
  const value = rule as LandPlantingRule;
  return (value.enabled === undefined || typeof value.enabled === 'boolean')
    && (value.inheritPrevious === undefined || typeof value.inheritPrevious === 'boolean')
    && (value.primary === undefined || LAND_PRIMARY_STRATEGIES.includes(value.primary))
    && (value.fallback === undefined || LAND_FALLBACK_STRATEGIES.includes(value.fallback))
    && (value.primarySeedId === undefined || validPlotNumber(value.primarySeedId))
    && (value.fallbackSeedId === undefined || validPlotNumber(value.fallbackSeedId))
    && (value.inheritanceSaved === undefined || value.inheritanceSaved === true);
}

function validPlotKey(id: string): boolean {
  return /^[1-9]\d*$/.test(id) && validPlotNumber(Number(id));
}

function validFarmPlotRules(value: unknown): value is FarmOptions['farmPlotRules'] {
  if (!value || typeof value !== 'object' || Array.isArray(value)) return false;
  return Object.entries(value).every(([id, rule]) => (validPlotKey(id) || /^V[1-8]$/.test(id)) && validLandPlantingRule(rule));
}

function validTimeLandRules(value: unknown): value is FarmOptions['timeLandRules'] {
  if (!value || typeof value !== 'object' || Array.isArray(value)) return false;
  return Object.entries(value).every(([id, rule]) => validPlotKey(id) && validLandPlantingRule(rule));
}

const NESTED_STRATEGY_KEYS = new Set([
  'farmFunctionRules', 'landStrategy', 'timeFarmStrategy', 'jieqiScorePlans',
  'vipGardenStrategy', 'mpDreamArenaSchedule', 'ranchFamilyRules', 'ranchEnhancements',
]);

function isPlainRecord(value: unknown): value is Record<string, unknown> {
  return Boolean(value) && typeof value === 'object' && !Array.isArray(value);
}

function mergeNestedRecord(base: Record<string, unknown>, patch: Record<string, unknown>): Record<string, unknown> {
  const result: Record<string, unknown> = { ...base };
  for (const [k, v] of Object.entries(patch)) {
    if (v === undefined) continue;
    const baseVal = base[k];
    if (Array.isArray(v)) {
      result[k] = [...v];
    } else if (isPlainRecord(baseVal) && isPlainRecord(v) && k !== 'seedPlans') {
      result[k] = mergeNestedRecord(baseVal, v);
    } else {
      result[k] = v;
    }
  }
  return result;
}

/** 合并默认值与存储值（兼容数组、基础类型，损坏/缺键自动回退默认） */
export function mergeOptions<T extends object>(defaults: T, stored?: Partial<T> | null): T {
  if (!stored || typeof stored !== 'object') return { ...defaults };
  const out = { ...defaults } as T;
  for (const k of Object.keys(defaults) as (keyof T)[]) {
    const defVal = defaults[k];
    const values = stored as Record<string, unknown>;
    let v = values[k as string];
    // 旧版本用同一个开关保存普通和进阶最终礼包；庭院赠礼读取旧字段作只读别名。
    if (v === undefined && k === 'actFarmPassportMasterFinal') v = values.actFarmPassportFinal;
    if (v === undefined && k === 'actMinePassportMasterFinal') v = values.actMinePassportFinal;
    if (v === undefined && k === 'yardGiftMode') v = values.yardPluginGiftMode;
    if (v === undefined && k === 'yardClaimFavor') v = values.yardPluginClaimFavor;
    if (v === undefined || v === null) continue;
    if (k === 'timeLandRules' && !validTimeLandRules(v)) continue;
    if (k === 'farmPlotRules' && !validFarmPlotRules(v)) continue;
    if (k === 'activityRetryMinutes' && v !== 5 && v !== 60) continue;
    if (k === 'actPartConvMode' && v !== 'preset' && v !== 'selected') continue;
    if ((k === 'actPartConvPrizeIds' || k === 'actPartConvMaterialIds') && Array.isArray(v)) {
      const seen = new Set<number>();
      const cleaned: number[] = [];
      for (const item of v) {
        const n = Number(item);
        if (Number.isInteger(n) && n > 0 && !seen.has(n)) {
          seen.add(n);
          cleaned.push(n);
        }
      }
      (out as Record<string, unknown>)[k as string] = cleaned;
      continue;
    }
    if (Array.isArray(defVal)) {
      if (Array.isArray(v)) (out as Record<string, unknown>)[k as string] = [...v];
    } else if (NESTED_STRATEGY_KEYS.has(String(k)) && isPlainRecord(defVal) && isPlainRecord(v)) {
      (out as Record<string, unknown>)[k as string] = mergeNestedRecord(defVal, v);
    } else if (isFarmSaleReserveText(String(k), v)) {
      (out as Record<string, unknown>)[k as string] = v;
    } else if ((k === 'workSelectedRecipeId' || k === 'autoBuyFoodLow' || k === 'mcAutoSaleKeep' || k === 'mcAutoCubSaleKeep')
      && typeof v === 'string' && /^-?\d{1,19}$/.test(v)
      && BigInt.asIntN(64, BigInt(v)) === BigInt(v)) {
      (out as Record<string, unknown>)[k as string] = v;
    } else if (typeof v === typeof defVal) {
      (out as Record<string, unknown>)[k as string] = v;
    }
  }
  return out;
}
