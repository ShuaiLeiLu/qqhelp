/**
 * 选项模型 —— 1:1 完整对照原软件 QQHelper_1547.exe (TNCOptionForm 11 页签 + TMCOptionForm 7 页签)。
 * 默认值严格取自原版二进制 DFM（_unpacked/rsrc.bin），并完整保留已有键名兼容。
 */

export type FertilizeRule = 'none' | 'beforeHarvest' | 'everyStage' | 'normal' | 'high' | 'speed' | 'super';
export type FishFoodRule = 'none' | 'beforeHarvest' | 'everyStage' | 'normal' | 'high';
export type WishGift = 'random' | 'fertilizerFirst' | 'fishFoodFirst' | 'seedFirst' | 'expFirst' | 'crystalFirst' | 'highFertilizer' | 'money' | 'exp' | 'other';
export type WishPool = 'restFirst' | 'allWish' | 'advanceOnly' | 'keepOnly' | 'selfFirst' | 'none';
export type SellHoney = 'keep' | 'sell' | 'upgrade';
export type WoSelect = 'bagFirst' | 'topLevel' | 'topMoney' | 'topExp' | 'bag';
export type PeSelect = 'bagFirst' | 'topLevel' | 'topMoney' | 'topExp' | 'bag';

/** 农场设置（TNCOptionForm 全 11 页签） */
export interface FarmOptions {
  // ===== 1. 基本设置 · 我的农场 · 普通农地 =====
  refreshMyFarm: boolean;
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
  autoPlantTimeSeed: boolean;
  timeLandPlantStrategy: string;
  timeLandPlantFallback: string;
  timeLandSameToPre: boolean;

  // ===== 3. 鱼塘设置 =====
  autoBuyFish: boolean;
  fishBagFirst: boolean;
  fishStockMode: string;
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
  workSelectedRecipeId: number;
  noPayWorkTool: boolean;
  forZjOrder: boolean;

  // ===== 5. 种子精华 =====
  autoFuse: boolean;
  fuseMode: string;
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
  buyFromFri: boolean;
  xtFriendType: string;
  xtQqNum: string;
  buyFriMoneyType: string;
  buyFriCropType: string;
  buyFromAd: boolean;
  buyAdMoneyType: string;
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
  autoDown5BloodPct: number;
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
  autoSaleCropsKeep: number;
  saleExceptMill: boolean;
  saleExceptShop: boolean;
  saleOnlyIHaveSeeds: boolean;
  autoSaleSeeds: boolean;
  autoSaleSeedsKeep: number;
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
  autoBuySeeds: boolean;
  priorityMissingFruit: boolean;
  fertilizeMode: string;
  fertilizeInterval: number;
  fertilizePreHarvestRules: string;
  fertilizeVipRules: string;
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
  timeAutoSellRice: boolean;
  timeAutoAnswerNpc: boolean;
  timeAutoClaimTask: boolean;
  yardAutoGongfeng: boolean;
  yardAutoVisitorTasks: boolean;
  yardFixedRoomCheckIn: boolean;
  yardTreasureSingle: boolean;
  yardTreasureTen: boolean;
  yardAutoSellTreasure: boolean;
  yardAutoExchangeTreasure: boolean;
  vipGardenEnable: boolean;
  vipGardenSmartMode: boolean;
  vipGardenAutoUpgrade: boolean;
  vipGardenAutoSale: boolean;
  jqPlan: string;
  jqStealEnable: boolean;
  jqStealFriends: string;
  jqStealOtherHour: number;
  // 19/25 农场助手[毛巴马] 原生扩展
  farmJudgeScore: boolean;
  moneyCouponChange: string;
  vipBuyFertilizer: boolean;
  couponBuyFertilizerMin: number;
  farmExpMode: string;
  farmUpgradeLands: string[];
  vipLandPlantRules: string;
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
  xiaoxianAddFriends: string[];
  xiaoxianDeleteFriend: boolean;
  jieqiScoreReward: boolean;
  jieqiSkillUpgrade: boolean;
  jieqiToolExchange: boolean;
  // 20/25 农•功能[番茄] 原生扩展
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
  // 22/25 魔法池L[王叔] 原生扩展
  mpAutoTower: boolean;
  mpAutoArena: boolean;
  mpAutoTrialTower: boolean;
  mpAutoDailyModules: boolean;
  mpAutoFamilyBattles: boolean;
  // 23/25 魔法池[婷婷] 增量原生扩展
  mpTsmjEnable: boolean;
  mpTsmjAutoReward: boolean;
  mpAutoWeekGifts: boolean;
  mpAutoJzzPotion: boolean;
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

  // ===== 15. 农场 2.0 原生扩展：家族科技升级 & 神兽供奉 =====
  familyTechAutoUpgrade: boolean;
  familyTechKeepPoints: number;
  familyTechPriority: string;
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

  // ===== 16. 农场 2.0 原生板块：限时活动中心 =====
  activityAutoEnable: boolean;
  activityAutoLottery: boolean;
  activityAutoExchange: boolean;
  activityLastDayOnly: boolean;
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
  autoBuyFoodLow: number;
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
  mcAutoSaleKeep: number;
  mcCubOnlyIHave: boolean;
  mcAutoCubSale: boolean;
  mcAutoCubSaleKeep: number;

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
  dreamlandAutoStudy: boolean;
  dreamlandAutoForge: boolean;
  dreamlandAutoArena: boolean;
  dreamlandAutoGift: boolean;
  dreamlandDreamPrayer: boolean;
  dreamlandWeekBoss: boolean;
  dreamlandShanzhaiLevel: number;
  dreamlandTrainBatchNum: number;
  dreamlandArenaTimes: number;
  dreamlandShopBuyIds: string;
  dreamlandExploreBuyIds: string;
  dreamlandAdvCourseIds: string;
  dreamlandWarartHeroIds: string;
  dreamlandAutoActivities: boolean;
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
  autoExchangeDq: false, autoExchangeDqLow: 0, autoExchangeDqTarget: '点券',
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
  qtExchangeItems: [],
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
  autoPlantSeed: false, landPlantStrategy: '背包内最赚钱种子', landPlantFallback: '订单缺少果实种子', landSameToPre: false,
  autoPlantTimeSeed: false, timeLandPlantStrategy: '背包内最赚钱种子', timeLandPlantFallback: '订单缺少果实种子', timeLandSameToPre: false,
  // 鱼塘设置
  autoBuyFish: true, fishBagFirst: true, fishStockMode: '放养最赚点券',
  mustDouble: false, levelUpPool: false, noHarvestFish: true, autoMussels: true,
  autoExchangeMussel: false, autoExchangeMusselItem: '白色&黄色营养液和升级所需稀有鱼碎片',
  // 加工坊
  autoWorkUpgrade: true, autoWorkUpgradeLevel: 2, autoWorkRecipe: true, autoWorkRecipeCount: 2,
  autoSaleRecipe: false, workUseCdTool: false, workStrategy: '每个都加工达到库存N个', workStockTarget: 3, workSelectedRecipeId: 0,
  noPayWorkTool: false, forZjOrder: false,
  // 种子精华
  autoFuse: false, fuseMode: '只用已3星种子', autoSaleFuse: false, autoSaleFuseKeep: 200,
  // 路边小摊
  autoSaleNpc: false, autoSaleNpcCurrency: '点券', xtNoFull: false,
  xtSaleMoney: false, xtSaleCurrency: '点券', xtPriceMode: '最大',
  xtLevelUpShelf: false, xtLevelUpQuality: false, xtAutoAd: false,
  buyFromFri: false, xtFriendType: '任意好友', xtQqNum: '', buyFriMoneyType: '任意', buyFriCropType: '任意',
  buyFromAd: false, buyAdMoneyType: '任意', xtBuyOrder: false, xtBuyWork: false, xtBuyLeast: false,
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
  saleOnlyIHave: true, autoSaleCrops: false, autoSaleCropsKeep: 200,
  saleExceptMill: true, saleExceptShop: true,
  saleOnlyIHaveSeeds: true, autoSaleSeeds: false, autoSaleSeedsKeep: 200, saleExceptMillSeeds: true,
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
  plantingRules: '', autoBuySeeds: true, priorityMissingFruit: false,
  fertilizeMode: 'stage', fertilizeInterval: 30, fertilizePreHarvestRules: '', fertilizeVipRules: '',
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
  timeAutoSellRice: true, timeAutoAnswerNpc: true, timeAutoClaimTask: true,
  yardAutoGongfeng: true, yardAutoVisitorTasks: true, yardFixedRoomCheckIn: true,
  yardTreasureSingle: false, yardTreasureTen: false, yardAutoSellTreasure: true, yardAutoExchangeTreasure: true,
  vipGardenEnable: false, vipGardenSmartMode: true, vipGardenAutoUpgrade: false, vipGardenAutoSale: true,
  jqPlan: 'a', jqStealEnable: false, jqStealFriends: '', jqStealOtherHour: 12,
  farmJudgeScore: true, moneyCouponChange: '', vipBuyFertilizer: false, couponBuyFertilizerMin: 0,
  farmExpMode: 'off', farmUpgradeLands: [], vipLandPlantRules: '',
  vipGardenAutoShow: false, vipGardenMaxLevel: 100, vipGardenSaveVcoin: 140000,
  vipGardenSaleMaxMl: 500, vipGardenSaveAmount: 0, vipGardenLeafToolId: 24, vipGardenMaxToolCount: 50,
  friendFarmScanEnable: false, friendFarmScanModes: ['operable'], friendFarmPriorityUins: '',
  xiaoxianAddFriends: [], xiaoxianDeleteFriend: false,
  jieqiScoreReward: true, jieqiSkillUpgrade: false, jieqiToolExchange: false,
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
  mpAutoGemSynth: false, mpGemTypes: ['红玛瑙', '绿翡翠', '蓝水晶', '虎眼石'], mpGemTargetLevel: 8,
  mpGemRoundGap: 12, mpGemEmbedOn: true, mpGemEmbedLv: 7, mpGemUngemThreshold: 7,
  mpGemFallbackLowLv: false, mpGemPriorityHeroes: '', mpGemIgnoreEquipNames: '',
  mpAutoGuardEquip: false, mpGuardEquipExcludeQualities: [],
  mpAutoYanling: false, mpYanlingMode: 'both', mpYanlingRules: '', mpYanlingIgnore: '',
  mpDreamArenaEnable: false, mpDreamArenaAutoUnset: false, mpDreamArenaMaxPower: 0,
  mpDreamArenaExcludeQQs: '', mpDreamArenaSpecifyQQs: '', mpDreamArenaPkIndex: 0,
  mpDreamArenaPkPower: 0, mpDreamArenaMonthRewardSkip: true, mpDreamArenaPkQQNumbers: '',
  mpDreamArenaPkQQPower: 0, mpDreamArenaMinSelfRank: 0,
  mpDreamArenaGroup1: '', mpDreamArenaGroup2: '', mpDreamArenaGroup3: '',
  mpPastureBattleEnable: false, mpPastureBattleAutoTeam: true, mpPastureBattleTeamMode: '0',
  mpPastureBattleTeam1: '0', mpPastureBattleTeam2: '0', mpPastureBattleTeam3: '0',
  mpPastureBattleYanling1: 0, mpPastureBattleYanling2: 0, mpPastureBattleYanling3: 0,
  mpPastureBattleTeamJoin: false, mpPastureBattleShareGift: false,
  mpAutoTower: false, mpAutoArena: false, mpAutoTrialTower: false, mpAutoDailyModules: false, mpAutoFamilyBattles: false,
  mpTsmjEnable: false, mpTsmjAutoReward: true, mpAutoWeekGifts: false, mpAutoJzzPotion: false,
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
  // 矿山 & 矿工装备组套
  mineAutoEnable: false, mineAutoDispatch: true, mineAutoUpgrade: false, mineAutoEgg: true,
  mineAutoFurnace: true, mineAutoCooperation: true, mineAutoEquipSuit: false, mineEquipSuitCount: 0,
  mineEquipIgnoreIdx: '', mineEquipExcludeQualities: [],
  mineAutoOutside: false, mineMenghuanEnable: true, mineAutoAddHp: true, mineFurnaceHighTier: false, mineAutoTasks: true,
  // 灵宝
  lingbaoAutoEnable: false, lingbaoAutoLottery: false, lingbaoAutoDecompose: false, lingbaoKeepLocked: true, lingbaoAutoEquip: false,
  lingbaoNormalDraws: [], lingbaoSpecialDraws: [], lingbaoLingcuiChoice: '1', lingbaoSpecialPool: '1',
  lingbaoReplaceOrder: '1', lingbaoHeroIndices: '', lingbaoForbid1Star: false, lingbaoForbid1Level: false,
  lingbaoForbidSameQuality: false, lingbaoIntervalMinutes: 60,
  // 家族科技 & 神兽供奉
  familyTechAutoUpgrade: false, familyTechKeepPoints: 30000, familyTechPriority: '',
  familyBeastAutoDonate: false, familyBeastDonateLimit: -1, familyBeastKeepCount: 0,
  familyBeastStartThreshold: 100, familyBeastZhenlingStop: false,
  familyBeastZhuqueCounts: '', familyBeastQinglongCounts: '', familyBeastBaihuCounts: '', familyBeastXuanwuCounts: '',
  familyBeastZhuqueKeep: '', familyBeastQinglongKeep: '', familyBeastBaihuKeep: '', familyBeastXuanwuKeep: '',
  familyBeastRoundGap: 12,
  // 限时活动中心
  activityAutoEnable: false, activityAutoLottery: false, activityAutoExchange: false, activityLastDayOnly: true,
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
  woSelect: 'bagFirst', peSelect: 'topLevel', woBagFirst: true, peBagFirst: false,
  mcBookAnimal: false, lightAllAnimals: false, autoGoldAnimal: false, mchBookAnimal: false,
  // 大厅|大树|花园
  autoFeedHigh: true, autoSaleHigh: true, highFeedBuyMode: '金币购买饲料',
  autoHighTool: true, jzBuyTools: true,
  autoCallFlyHelp: true, autoSaleFly: true,
  birdDispatchRewards: ['金钻', '金币', '经验', '精力', '点券', '奇遇币'],
  birdLevelUpRewards: ['金钻', '金币', '经验', '精力', '点券', '奇遇币'],
  spritePlayGame: true, autoBuyToyJz: true, autoBuyToyJb: true,
  // 科研设置
  woResearch: true, woResearchTarget: '自动选择', upWoKy: false,
  peResearch: true, peResearchTarget: '自动选择', upPeKy: false,
  // 出售设置
  mcSaleOnlyIHave: true, mcAutoSale: false, mcAutoSaleKeep: 200,
  mcCubOnlyIHave: true, mcAutoCubSale: false, mcAutoCubSaleKeep: 200,
  // 白名单
  mcWhiteNoHelp: true, mcWhiteNoScrounge: true, mcWhiteGift: true,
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
  mcFamilyEnable: false, mcFamilySignMode: 'normal', mcFamilyAutoTask: true, mcFamilyShopItems: '', mcFamilySponsorBox: true,
  mcFamilyDailyMission: true, mcFamilyBaokuFree: true, mcFamilyQihuanFree: true, mcFamilySpriteShopIds: '',
  mcFamilyMonthTaskDraw: true, mcFamilyMonthTaskExcIds: '', mcFamilyShiguangEnable: false, mcFamilyShiguangExcIds: '',
  mcFamilySpriteBattleEnable: false,
  dreamlandEnable: false, dreamlandAutoUpgrade: false, dreamlandAutoStudy: false,
  dreamlandAutoForge: false, dreamlandAutoArena: false, dreamlandAutoGift: true,
  dreamlandDreamPrayer: true, dreamlandWeekBoss: true, dreamlandShanzhaiLevel: 0,
  dreamlandTrainBatchNum: 50, dreamlandArenaTimes: 5,
  dreamlandShopBuyIds: '', dreamlandExploreBuyIds: '',
  dreamlandAdvCourseIds: '', dreamlandWarartHeroIds: '', dreamlandAutoActivities: true,
};

export const GLOBAL_DEFAULTS: GlobalOptions = {
  autoWorkAfterLogin: true,
  loginFarm: true, loginRanch: true,
  safeMode: false, serverTimeSync: true,
  antiFreqGuard: true,
  enablePacing: true,
  bossKey: 'Ctrl+Alt+H',
  autoShutdownSeconds: 0,
};

const NATIVE_OPTION_RANGES = {
  farm: [
    ['refreshMyFarmMinutes', 15, 120, '农场刷新间隔'],
    ['helpScanMinutes', 10, 999, '农场小手刷新间隔'],
    ['autoHiveUpgradeLevel', 2, 25, '蜂巢升级目标等级'],
    ['autoWorkUpgradeLevel', 1, 20, '加工坊升级目标等级'],
    ['autoWorkRecipeCount', 1, 2, '每次自动加工数量'],
    ['workStockTarget', 1, 99, '加工坊成品库存目标'],
    ['hbOrderSunRadioMin', 9, 14, '节气订单阳光系数下限'],
    ['hbTodayOrderLimitMax', 1, 999, '节气今日订单上限'],
  ],
  ranch: [
    ['refreshMyPastureMinutes', 30, 120, '牧场刷新间隔'],
    ['helpScanMinutes', 10, 999, '牧场小手刷新间隔'],
  ],
} as const;

export function nativeOptionRangeError(
  domain: keyof typeof NATIVE_OPTION_RANGES,
  patch: Record<string, unknown>,
  previous: Partial<Record<keyof FarmOptions | keyof RanchOptions, unknown>>,
): string | undefined {
  for (const [key, min, max, label] of NATIVE_OPTION_RANGES[domain]) {
    if (!Object.hasOwn(patch, key)) continue;
    const value = patch[key];
    // 旧版已保存的越界值仍可随整张表原样提交，编辑这个字段时再校验。
    if (value === previous[key]) continue;
    if (typeof value !== 'number' || !Number.isInteger(value) || value < min || value > max) {
      return `${label}须为 ${min} 至 ${max} 之间的整数`;
    }
  }
}

/** 合并默认值与存储值（兼容数组、基础类型，损坏/缺键自动回退默认） */
export function mergeOptions<T extends object>(defaults: T, stored?: Partial<T> | null): T {
  if (!stored || typeof stored !== 'object') return { ...defaults };
  const out = { ...defaults } as T;
  for (const k of Object.keys(defaults) as (keyof T)[]) {
    const defVal = defaults[k];
    const v = (stored as Record<string, unknown>)[k as string];
    if (v === undefined || v === null) continue;
    if (Array.isArray(defVal)) {
      if (Array.isArray(v)) (out as Record<string, unknown>)[k as string] = [...v];
    } else if (typeof v === typeof defVal) {
      (out as Record<string, unknown>)[k as string] = v;
    }
  }
  return out;
}
