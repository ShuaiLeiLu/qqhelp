/**
 * 选项模型 —— 1:1 完整对照原软件 QQHelper_1547.exe (TNCOptionForm 11 页签 + TMCOptionForm 7 页签)。
 * 运行默认值兼顾原版加载行为与已有网页账号。桌面「还原默认设置」的写入表见 desktopOptionDefaults.ts。
 */
export const RANCH_BAG_FIRST_RANKINGS = {
    bagFirstTopLevel: 'topLevel', bagFirstTopMoney: 'topMoney', bagFirstTopExp: 'topExp',
};
export const RANCH_FEED_COINS_THEN_COUPONS = '金币优先，失败时用点券';
export const LAND_FALLBACK_STRATEGIES = [
    '订单缺少果实种子', '加工坊秘方果实', '最赚点券', '最赚金币', '最高经验', '列表打钩种子',
];
export const LAND_PRIMARY_STRATEGIES = [
    '背包内最赚钱种子', '列表打钩种子', '订单缺少果实种子', '加工坊秘方果实', '最赚点券', '最赚金币',
    '最高经验', '点亮图鉴', '急速点亮(收获一季挖掉)', '点亮3星图鉴', '节气种子',
];
export const FARM_DEFAULTS = {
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
    yardUsePluginVisitorRules: false, yardPluginGiftMode: '1', yardPluginClaimFavor: true,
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
    mpZxzOnlyEquip: false, mpZxzNoAttackTeam1: false,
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
    lingbaoForbidSameQuality: false, lingbaoIntervalMinutes: 60,
    // 家族科技 & 神兽供奉
    familyTechAutoUpgrade: false, familyTechKeepPoints: 30000, familyTechPriority: '',
    familyBeastAutoDonate: false, familyBeastDonateLimit: -1, familyBeastKeepCount: 0,
    familyBeastStartThreshold: 100, familyBeastZhenlingStop: false,
    familyBeastZhuqueCounts: '', familyBeastQinglongCounts: '', familyBeastBaihuCounts: '', familyBeastXuanwuCounts: '',
    familyBeastZhuqueKeep: '', familyBeastQinglongKeep: '', familyBeastBaihuKeep: '', familyBeastXuanwuKeep: '',
    familyBeastRoundGap: 12,
    // 互动活动中心（默认开启农场/牧场日常活动自动巡检，抽奖/兑换及各专项活动规则独立可控）
    activityAutoEnable: true, activityFarmEnable: true, activityRanchEnable: true,
    activityAutoLottery: false, activityAutoExchange: false, activityLastDayOnly: true,
    activityEarlyWarning: false,
    activityDisabledIds: [], activityScheduleHours: '6,12,16,21',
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
export const RANCH_DEFAULTS = {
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
    nativeAutoMigratedV2: true,
};
export const GLOBAL_DEFAULTS = {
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
];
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
};
function isFarmSaleReserveText(key, value) {
    return (key === 'autoSaleCropsKeep' || key === 'autoSaleSeedsKeep')
        && typeof value === 'string' && /^\d{1,5}$/.test(value);
}
function isRanchSaleReserveText(key, value) {
    return (key === 'mcAutoSaleKeep' || key === 'mcAutoCubSaleKeep')
        && typeof value === 'string' && /^\d{1,5}$/.test(value);
}
export function nativeOptionRangeError(domain, patch, previous) {
    if (domain === 'farm' && Object.hasOwn(patch, 'timeLandRules') && !validTimeLandRules(patch.timeLandRules)) {
        return '时光土地的编号、播种策略或种子编号有误';
    }
    if (domain === 'farm' && Object.hasOwn(patch, 'farmPlotRules') && !validFarmPlotRules(patch.farmPlotRules)) {
        return '菜地的编号、播种策略或种子编号有误';
    }
    if (domain === 'ranch') {
        for (const key of ['mcSaleProductIds', 'mcCubSaleIds']) {
            if (!Object.hasOwn(patch, key))
                continue;
            const value = patch[key];
            if (typeof value !== 'string' || value.split(/[\s/,，、|;]+/).filter(Boolean)
                .some((token) => !/^\d+$/.test(token) || Number(token) <= 0 || Number(token) > 2_147_483_647))
                return '牧场自动售出名单包含无效编号';
        }
    }
    for (const [key, min, max, label] of NATIVE_OPTION_RANGES[domain]) {
        if (!Object.hasOwn(patch, key))
            continue;
        const value = patch[key];
        // 旧版已保存的越界值仍可随整张表原样提交，编辑这个字段时再校验。
        if (value === previous[key] || (domain === 'farm' && isFarmSaleReserveText(key, value))
            || (domain === 'ranch' && isRanchSaleReserveText(key, value)))
            continue;
        if (typeof value !== 'number' || !Number.isInteger(value) || value < min || value > max) {
            return `${label}须为 ${min} 至 ${max} 之间的整数`;
        }
    }
}
function validPlotNumber(id) {
    return typeof id === 'number' && Number.isSafeInteger(id) && id >= 0 && id <= 2_147_483_647;
}
export function validLandPlantingRule(rule) {
    if (!rule || typeof rule !== 'object' || Array.isArray(rule))
        return false;
    const value = rule;
    return (value.enabled === undefined || typeof value.enabled === 'boolean')
        && (value.inheritPrevious === undefined || typeof value.inheritPrevious === 'boolean')
        && (value.primary === undefined || LAND_PRIMARY_STRATEGIES.includes(value.primary))
        && (value.fallback === undefined || LAND_FALLBACK_STRATEGIES.includes(value.fallback))
        && (value.primarySeedId === undefined || validPlotNumber(value.primarySeedId))
        && (value.fallbackSeedId === undefined || validPlotNumber(value.fallbackSeedId))
        && (value.inheritanceSaved === undefined || value.inheritanceSaved === true);
}
function validPlotKey(id) {
    return /^[1-9]\d*$/.test(id) && validPlotNumber(Number(id));
}
function validFarmPlotRules(value) {
    if (!value || typeof value !== 'object' || Array.isArray(value))
        return false;
    return Object.entries(value).every(([id, rule]) => (validPlotKey(id) || /^V[1-8]$/.test(id)) && validLandPlantingRule(rule));
}
function validTimeLandRules(value) {
    if (!value || typeof value !== 'object' || Array.isArray(value))
        return false;
    return Object.entries(value).every(([id, rule]) => validPlotKey(id) && validLandPlantingRule(rule));
}
/** 合并默认值与存储值（兼容数组、基础类型，损坏/缺键自动回退默认） */
export function mergeOptions(defaults, stored) {
    if (!stored || typeof stored !== 'object')
        return { ...defaults };
    const out = { ...defaults };
    for (const k of Object.keys(defaults)) {
        const defVal = defaults[k];
        const values = stored;
        let v = values[k];
        // 旧版本用同一个开关保存普通和进阶最终礼包。
        if (v === undefined && k === 'actFarmPassportMasterFinal')
            v = values.actFarmPassportFinal;
        if (v === undefined && k === 'actMinePassportMasterFinal')
            v = values.actMinePassportFinal;
        if (v === undefined || v === null)
            continue;
        if (k === 'timeLandRules' && !validTimeLandRules(v))
            continue;
        if (k === 'farmPlotRules' && !validFarmPlotRules(v))
            continue;
        if (Array.isArray(defVal)) {
            if (Array.isArray(v))
                out[k] = [...v];
        }
        else if (isFarmSaleReserveText(String(k), v)) {
            out[k] = v;
        }
        else if ((k === 'workSelectedRecipeId' || k === 'autoBuyFoodLow' || k === 'mcAutoSaleKeep' || k === 'mcAutoCubSaleKeep')
            && typeof v === 'string' && /^-?\d{1,19}$/.test(v)
            && BigInt.asIntN(64, BigInt(v)) === BigInt(v)) {
            out[k] = v;
        }
        else if (typeof v === typeof defVal) {
            out[k] = v;
        }
    }
    return out;
}
