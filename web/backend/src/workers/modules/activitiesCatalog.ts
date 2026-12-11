import type { ActivityOptions, Choice } from '../nativeContracts.js';
import type { MagicPoolRewardCatalog } from '../../qq/gamedata.js';
import type { ActivityCacheView } from './activitiesJournal.js';

export type ActivityDomain = 'farm' | 'ranch';
export type ActivityGroup = 'farm' | 'mine_app' | 'vip_weekly' | 'pasture';
export type ActivityRunStatus = 'idle' | 'claimed' | 'online' | 'inactive' | 'disabled' | 'error';

export interface ActivitySpec {
  id: string;
  name: string;
  domain: ActivityDomain;
  group: ActivityGroup;
  /** 配置表来源域（个别牧场活动在官方配置表中归属 farm，如 PastureHuaLingMiJing）。 */
  configSource: 'farm' | 'ranch';
  /** 活动入口控制器/配置 ID（用于匹配官方活动开放窗口 configActive）。 */
  controllerId: string;
  /** 内部策略键（供统一规则桥接读取开关）。 */
  ruleKey: string;
  realm: 'nc' | 'mc' | 'ncf';
  queryPath: string;
  queryParams: Record<string, string | number>;
  claimPath?: string;
  claimParams?: Record<string, string | number>;
  extraClaimParams?: Array<Record<string, string | number>>;
  requiresLottery?: boolean;
  requiresExchange?: boolean;
  optionalExchange?: boolean;
  hasSpecialConfig?: boolean;
  playerFields?: 'both' | 'version';
  mobileGift?: 'activityweekgift' | 'activitydzlh' | 'activityjrlbact';
  customHandler?: 'xingjubianliang' | 'mofachi_2245' | 'farm_month_signin' | 'pasture_month_signin' | 'xianhuang' | 'gold_daily';
}

export const SPECIAL_CONFIG_IDS: ReadonlySet<string> = new Set([
  'Farm30XingJuBianLiang',
  'FarmYanLingChouKa',
  'FarmWuHuaMiXin',
  'FarmMuGuang',
  'Farm30ShenHaiZhuanZhuanLe',
  'Farm30XianHuangDianJiang',
  'FarmFriend',
  'Farm30Passport',
  'AppFarm30Passport',
  'AppFarm30XinNianKuangGong',
  'AppFarmYueDuChongZhiFanLi',
  'AppFarmJingDing',
  'MineActivitymineunearth',
  'FarmPartConversion',
  'MineBaoShiChouJiang',
  'PastureJingLingQiYu',
  'PastureShouHuoShiGuang',
  'ActivityFuShengRuoMeng',
  'ActivityYuYueLongMen',
  'ActivitySheJianMeiShi',
]);

function qe(
  id: string,
  name: string,
  domain: ActivityDomain,
  group: ActivityGroup,
  controllerId: string,
  ruleKey: string,
  qAct: number,
  cAct: number,
  extra?: {
    extraActs?: number[];
    requiresLottery?: boolean;
    requiresExchange?: boolean;
    optionalExchange?: boolean;
    configSource?: 'farm' | 'ranch';
    customHandler?: ActivitySpec['customHandler'];
  },
): ActivitySpec {
  return {
    id,
    name,
    domain,
    group,
    configSource: extra?.configSource ?? (domain === 'ranch' ? 'ranch' : 'farm'),
    controllerId,
    ruleKey,
    realm: 'nc',
    queryPath: 'query',
    queryParams: { act: qAct, appid: 353 },
    claimPath: 'exchange',
    claimParams: { act: cAct, appid: 353 },
    extraClaimParams: extra?.extraActs?.map((a) => ({ act: a, appid: 353 })),
    requiresLottery: extra?.requiresLottery,
    requiresExchange: extra?.requiresExchange,
    optionalExchange: extra?.optionalExchange,
    hasSpecialConfig: SPECIAL_CONFIG_IDS.has(id),
    customHandler: extra?.customHandler,
  };
}

function specEntry(
  input: Omit<ActivitySpec, 'configSource' | 'hasSpecialConfig'> & { configSource?: 'farm' | 'ranch' },
): ActivitySpec {
  return {
    ...input,
    configSource: input.configSource ?? (input.domain === 'ranch' ? 'ranch' : 'farm'),
    hasSpecialConfig: SPECIAL_CONFIG_IDS.has(input.id),
  };
}

/**
 * 原生互动活动中心唯一注册表：精确 112 项并集（0 重复 ID）。
 * - 106 项通用活动 + 4 项扩展独有（FarmBackGift / MineBaoShiChouJiang / PastureBingXueDiaoYu / PastureYellowGift）
 *   + 2 项进阶独有（Farm30XingJuBianLiang / FarmMoFaChi）= 112 项。
 * - 独立保留 Farm30LaMeiXiang 与 Farm30FangTianDeng，规范命名 Farm30FengShouHaoLi 为「农场丰收好礼」。
 */
export const ACTIVITY_CENTER_CATALOG: readonly ActivitySpec[] = [
  // ===== 一、农场 · VIP / 周常 / 补领（11 项） =====
  specEntry({
    id: 'AppFarm30XingJue', name: '矿山星爵福利', domain: 'farm', group: 'vip_weekly',
    controllerId: '', ruleKey: 'app_farm_xingjue', playerFields: 'both',
    realm: 'nc', queryPath: 'cgi_farm_mobile_vip',
    queryParams: { act: 'minevip_index', appid: '353', platform: 14, version: 1 },
    claimPath: 'cgi_farm_mobile_vip',
    claimParams: { act: 'minevip_get', appid: '353', platform: 14, version: 1 },
  }),
  specEntry({
    id: 'AppFarmYueDuChongZhiFanLi', name: '矿山星钻月度充值返利', domain: 'farm', group: 'vip_weekly',
    controllerId: 'activityrechargerebate', ruleKey: 'app_farm_ydczfl',
    realm: 'nc', queryPath: 'cgi_farm_mobile_vip', queryParams: { act: 'monthcharge_index' },
    claimPath: 'cgi_farm_mobile_vip', claimParams: { act: 'monthcharge_get' },
  }),
  specEntry({
    id: 'AppFarm30ZhouLiBao', name: '矿山周礼包', domain: 'farm', group: 'vip_weekly',
    controllerId: 'activityweekgift', ruleKey: 'app_farm_zhoulibao', mobileGift: 'activityweekgift',
    realm: 'nc', queryPath: 'act_ios_weekshop', queryParams: { act: 'weekgift_index' },
    claimPath: 'act_ios_weekshop', claimParams: { act: 'weekgift_get' },
  }),
  specEntry({
    id: 'Farm30ZhouYiFanPai', name: '农场周一翻牌', domain: 'farm', group: 'vip_weekly',
    controllerId: '', ruleKey: 'farm_zhouyifanpai', playerFields: 'version',
    realm: 'nc', queryPath: 'act_ios_monday', queryParams: { act: 'index', appid: '353', platform: 13, version: 1 },
  }),
  specEntry({
    id: 'Farm30ZhouKouLing', name: '农场周口令', domain: 'farm', group: 'vip_weekly',
    controllerId: '', ruleKey: 'farm_zhoukouling',
    realm: 'nc', queryPath: 'cgi_multipkg', queryParams: { act: 'ex' },
  }),
  specEntry({
    id: 'Farm30JiangLiBuLing', name: '农场奖励补领', domain: 'farm', group: 'vip_weekly',
    controllerId: 'ActivityBuLingEntranceController', ruleKey: 'farm_jianglibuling',
    realm: 'nc', queryPath: 'cgi_farm_buling', queryParams: { act: 'index' },
    claimPath: 'cgi_farm_buling', claimParams: { act: 'get' },
  }),
  specEntry({
    id: 'Farm30BuyuBuLing', name: '农场捕鱼补领', domain: 'farm', group: 'vip_weekly',
    controllerId: 'ActivityBuYuEntranceController', ruleKey: 'farm_buyubuling',
    realm: 'nc', queryPath: 'cgi_farm_buling', queryParams: { act: 'fishIdx' },
    claimPath: 'cgi_farm_buling', claimParams: { act: 'getGift' },
  }),
  specEntry({
    id: 'Farm30YellowGift', name: '农场黄钻礼包', domain: 'farm', group: 'vip_weekly',
    controllerId: '', ruleKey: 'farm_yellow_gift',
    realm: 'ncf', queryPath: 'cgi_farm_getpackage', queryParams: { pays: '0' },
  }),
  qe('Farm30VipDayGift', '农场VIP每日礼包', 'farm', 'vip_weekly', '', 'farm_vipdaygift', 2273001, 2273002),
  qe('Farm30VipGift', '农场VIP礼包', 'farm', 'vip_weekly', 'ActivityVipGiftEntranceController', 'farm_vipgift', 2154001, 2154002),
  specEntry({
    id: 'Farm30JingZuanYueKa', name: '农场晶钻月卡', domain: 'farm', group: 'vip_weekly',
    controllerId: 'ActivityJingZuanYueKaEntranceController', ruleKey: 'farm_jingzuanyueka', playerFields: 'both',
    realm: 'nc', queryPath: 'query', queryParams: { act: '2085001', appid: '353', platform: 14, version: 1 },
    claimPath: 'exchange', claimParams: { act: '2085002', id: 2, appid: '353', platform: 14, version: 1 },
  }),

  // ===== 二、农场 · 矿山 / 应用端活动（21 项） =====
  qe('AppFarm14QianDao', '矿山十四日签到', 'farm', 'mine_app', 'ActivityFourteenDaySignModule', 'app_farm_fourteenqiandao', 2319001, 2319002),
  qe('AppFarmBoJinMine', '矿山隐秘的铂金矿洞', 'farm', 'mine_app', 'ActivityBoJinMineEntranceController', 'app_farm_bojinmine', 2423001, 2423002, { extraActs: [2423003] }),
  qe('AppFarmGoldVeinRank', '矿山全服积分礼', 'farm', 'mine_app', 'ActivityGoldVeinRankListEntranceController', 'app_farm_goldvein', 2410001, 2410002),
  specEntry({
    id: 'AppFarm30FanLiGou', name: '矿山全额返利购', domain: 'farm', group: 'mine_app',
    controllerId: 'activityqeflg', ruleKey: 'app_farm_fanligou', playerFields: 'both',
    realm: 'nc', queryPath: 'act_ios_allmoneyback',
    queryParams: { act: 'index', appid: '353', platform: 14, version: 1 },
    claimPath: 'act_ios_allmoneyback',
    claimParams: { act: 'signin', appid: '353', platform: 14, version: 1 },
  }),
  specEntry({
    id: 'AppFarm30JingJiChangGift', name: '矿山竞技场礼包', domain: 'farm', group: 'mine_app',
    controllerId: 'activityjrlbact', ruleKey: 'app_farm_jingjichang_gift', mobileGift: 'activityjrlbact',
    realm: 'nc', queryPath: 'act_ios_121', queryParams: { act: 'index' },
    claimPath: 'act_ios_121', claimParams: { act: 'get' }, extraClaimParams: [{ act: 'comget' }],
  }),
  specEntry({
    id: 'AppFarm30KuangGongHeCheng', name: '矿山矿工合成', domain: 'farm', group: 'mine_app',
    controllerId: 'activitybsxr', ruleKey: 'app_farm_kuanggonghecheng',
    realm: 'nc', queryPath: 'act_ios_aersi', queryParams: { act: 'index' },
    claimPath: 'act_ios_aersi', claimParams: { act: 'sign' }, extraClaimParams: [{ act: 'getlogingift' }],
  }),
  specEntry({
    id: 'AppFarm30LiBaoTeMai', name: '矿山礼包特卖', domain: 'farm', group: 'mine_app',
    controllerId: 'activityminelbtm', ruleKey: 'app_farm_libaotemai',
    realm: 'nc', queryPath: 'act_ios_50', queryParams: { act: 'index' },
  }),
  specEntry({
    id: 'AppFarm30Passport', name: '矿山通行证', domain: 'farm', group: 'mine_app',
    controllerId: 'activityminebattlepass', ruleKey: 'app_farm_passport_normal',
    realm: 'nc', queryPath: 'act_ios_passport', queryParams: { act: 'index' },
    claimPath: 'act_ios_passport', claimParams: { act: 'ex' },
  }),
  specEntry({
    id: 'AppFarm30QiRiQiYuanLi', name: '矿山七日祈愿礼', domain: 'farm', group: 'mine_app',
    controllerId: 'activityqiyuanjuan', ruleKey: 'app_farm_qiriqiyuanli', playerFields: 'both',
    realm: 'nc', queryPath: 'cgi_common_activity',
    queryParams: { act: 'day7Login_index', appid: '353', platform: 14, version: 1 },
    claimPath: 'cgi_common_activity',
    claimParams: { act: 'day7Login_draw', id: 0, appid: '353', platform: 14, version: 1 },
  }),
  specEntry({
    id: 'AppFarm30UpdateGift', name: '矿山更新礼包', domain: 'farm', group: 'mine_app',
    controllerId: 'activitydzlh', ruleKey: 'app_farm_update_gift', mobileGift: 'activitydzlh',
    realm: 'nc', queryPath: 'act_ios_12', queryParams: { act: 'index' },
    claimPath: 'act_ios_12', claimParams: { act: 'get' }, extraClaimParams: [{ act: 'comget' }],
  }),
  specEntry({
    id: 'AppFarm30XinNianKuangGong', name: '矿山新年矿工', domain: 'farm', group: 'mine_app',
    controllerId: 'activitybabytigger', ruleKey: 'app_farm_xinniankuanggong',
    realm: 'nc', queryPath: 'act_ios_babytiger', queryParams: { act: 'index' },
    claimPath: 'act_ios_babytiger', claimParams: { act: 'light' }, extraClaimParams: [{ act: 'exchange' }],
  }),
  specEntry({
    id: 'AppFarm30XingKongQiYuan', name: '矿山星空祈愿', domain: 'farm', group: 'mine_app',
    controllerId: 'activityxingkongqiyuan', ruleKey: 'app_farm_xingkongqiyuan',
    realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'xkqy_index' },
    claimPath: 'cgi_common_activity', claimParams: { act: 'xkqy_drawtask' }, extraClaimParams: [{ act: 'xkqy_ex' }],
    optionalExchange: true,
  }),
  specEntry({
    id: 'AppFarmDaFuWeng', name: '矿山大富翁', domain: 'farm', group: 'mine_app',
    controllerId: 'activitydafuweng', ruleKey: 'app_farm_dafuweng',
    realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'dfw_index' },
    claimPath: 'cgi_common_activity', claimParams: { act: 'dfw_play' }, requiresLottery: true,
  }),
  specEntry({
    id: 'AppFarmJingDing', name: '矿山金鼎精气大爆发', domain: 'farm', group: 'mine_app',
    controllerId: 'MineActivityJindingJingqiBigBangEntraceController', ruleKey: 'app_farm_jingding', playerFields: 'both',
    realm: 'nc', queryPath: 'cgi_ios_mine', queryParams: { act: 'index', appid: '353', platform: 14, version: 1 },
  }),
  specEntry({
    id: 'AppFarmNewYear', name: '矿山新年的一封信', domain: 'farm', group: 'mine_app',
    controllerId: 'MineActivityNewYearLetterEntraceController', ruleKey: 'app_farm_newyear', playerFields: 'both',
    realm: 'nc', queryPath: 'cgi_common_activity',
    queryParams: { act: 'nylitter_index', appid: '353', platform: 14, version: 1 },
    claimPath: 'cgi_common_activity',
    claimParams: { act: 'nylitter_reward', appid: '353', platform: 14, version: 1 },
  }),
  specEntry({
    id: 'AppFarmXiaoFeiXIngZuanLi', name: '矿山消费星钻礼', domain: 'farm', group: 'mine_app',
    controllerId: 'activityxfshl', ruleKey: 'app_farm_xfshl',
    realm: 'nc', queryPath: 'act_ios_paygift', queryParams: { act: 'index' },
    claimPath: 'act_ios_paygift', claimParams: { act: 'get' },
  }),
  specEntry({
    id: 'MineCaiBi', name: '矿山幸运彩币', domain: 'farm', group: 'mine_app',
    controllerId: 'mineactivityluckycoin', ruleKey: 'app_farm_caibi',
    realm: 'nc', queryPath: 'act_ios_xyb', queryParams: { act: 'index' },
    claimPath: 'act_ios_xyb', claimParams: { act: 'ex' }, requiresExchange: true,
  }),
  specEntry({
    id: 'MineKaoGuShiDai', name: '矿山考古时代', domain: 'farm', group: 'mine_app',
    controllerId: 'mineactivityarchaeology', ruleKey: 'app_farm_kaogushidai',
    realm: 'nc', queryPath: 'act_ios_kgsd', queryParams: { act: 'index' },
    claimPath: 'act_ios_kgsd', claimParams: { act: 'ex' }, requiresExchange: true,
  }),
  specEntry({
    id: 'MineTangGuo', name: '矿山矿工糖果', domain: 'farm', group: 'mine_app',
    controllerId: 'mineactivitycandy', ruleKey: 'app_farm_tangguo',
    realm: 'nc', queryPath: 'act_ios_kgtg', queryParams: { act: 'index' },
    claimPath: 'act_ios_kgtg', claimParams: { act: 'ex' }, requiresExchange: true,
  }),
  specEntry({
    id: 'MineBaoShiChouJiang', name: '矿山宝石抽奖', domain: 'farm', group: 'mine_app',
    controllerId: 'activitygemgamble', ruleKey: 'kaikaile_enable',
    realm: 'nc', queryPath: 'act_ios_bs', queryParams: { act: 'index' },
    claimPath: 'act_ios_bs', claimParams: { act: 'rand' }, requiresLottery: true,
  }),
  specEntry({
    id: 'MineActivitymineunearth', name: '矿山限时分享礼', domain: 'farm', group: 'mine_app',
    controllerId: 'ActivityMineUnearthEntranceController', ruleKey: 'app_farm_activitymineunearth',
    realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'ckdhb_index' },
    claimPath: 'cgi_common_activity', claimParams: { act: 'ckdhb_share' },
  }),

  // ===== 三、农场 · 限时与常驻活动（42 项） =====
  specEntry({
    id: 'Farm30MonthSignin', name: '农场月度签到', domain: 'farm', group: 'farm',
    controllerId: 'ActivityMonthSighEntranceController', ruleKey: 'farm_month_signin',
    realm: 'nc', queryPath: 'cgi_farm_month_signin_home', queryParams: {},
    claimPath: 'cgi_farm_month_signin_day', claimParams: {}, customHandler: 'farm_month_signin',
  }),
  specEntry({
    id: 'Farm30MoTianLun', name: '农场摩天轮', domain: 'farm', group: 'farm',
    controllerId: '', ruleKey: 'farm_motianlun', playerFields: 'version',
    realm: 'nc', queryPath: 'cgi_farm_ios_zhuanpan_index',
    queryParams: { appid: '353', platform: 13, version: 1 },
    claimPath: 'cgi_farm_ios_zhuanpan_gift',
    claimParams: { appid: '353', platform: 13, version: 1 }, requiresLottery: true,
  }),
  specEntry({
    id: 'FarmFriend', name: '农场唤友重聚', domain: 'farm', group: 'farm',
    controllerId: 'ActivityFriendsEntranceController', ruleKey: 'farm_friend',
    realm: 'nc', queryPath: 'cgi_farm_friend', queryParams: { act: 'fcbindex' },
    claimPath: 'cgi_farm_friend', claimParams: { act: 'fcbdaygift' }, extraClaimParams: [{ act: 'fcbscoregift' }],
  }),
  specEntry({
    id: 'ActivitySheJianMeiShi', name: '舌尖美食', domain: 'farm', group: 'farm',
    controllerId: 'ActivityABiteOfFoodEntranceController', ruleKey: 'sjms',
    realm: 'nc', queryPath: 'act_ios_tt', queryParams: { act: 'index' },
    claimPath: 'act_ios_tt', claimParams: { act: 'get' }, extraClaimParams: [{ act: 'harvest' }],
  }),
  specEntry({
    id: 'FarmPartConversion', name: '矿山工具转换器', domain: 'farm', group: 'mine_app',
    controllerId: 'ActivityPartConversionEntranceController', ruleKey: 'app_farm_partConversion',
    realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'ckdhb_exindex' },
    claimPath: 'cgi_common_activity', claimParams: { act: 'ckdhb_ex' }, requiresExchange: true,
  }),
  specEntry({
    id: 'Farm30XingJuBianLiang', name: '农场星聚汴梁', domain: 'farm', group: 'farm',
    controllerId: 'activitysenlinqiyu', ruleKey: 'farm_xingjubianliang',
    realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'ncslqy_index', platform: 14 },
    customHandler: 'xingjubianliang', optionalExchange: true,
  }),
  specEntry({
    id: 'FarmMoFaChi', name: '农场魔法池每日任务', domain: 'farm', group: 'farm',
    controllerId: 'ManaPoolDailyTask', ruleKey: 'farm_mofachi',
    realm: 'nc', queryPath: 'query', queryParams: { act: 2245001, appid: 353 },
    customHandler: 'mofachi_2245',
  }),
  qe('ActivityFuShengRuoMeng', '浮生若梦', 'farm', 'farm', 'ActivityFuShengRuoMengEntranceController', 'fsrm', 2211001, 2211002),
  qe('ActivityYuYueLongMen', '鱼跃龙门', 'farm', 'farm', 'ActivityYuYueLongMenEntranceController', 'yylm', 2231001, 2231002),
  qe('Farm30BuChangGift', '农场全民礼包一', 'farm', 'farm', 'ActivityBuChangEntranceController', 'farm_buchanggift', 2040001, 2040002),
  qe('Farm30BuChangGift2', '农场全民礼包二', 'farm', 'farm', 'ActivityGiftForAllEntranceController', 'farm_buchanggift2', 2214001, 2214002),
  qe('Farm30DengJiLiBao', '农场等级礼包', 'farm', 'farm', 'ActivityLevelGiftEntranceController', 'farm_dengjilibao', 2254001, 2254002),
  specEntry({
    id: 'Farm30LaMeiXiang', name: '农场元旦腊梅香', domain: 'farm', group: 'farm',
    controllerId: 'ActivityWintersweetOfNewYearEntranceController', ruleKey: 'farm_lameixiang',
    realm: 'nc', queryPath: 'query', queryParams: { act: '2026001' }, optionalExchange: true,
  }),
  specEntry({
    id: 'Farm30FangTianDeng', name: '农场放天灯', domain: 'farm', group: 'farm',
    controllerId: 'ActivityFangTianDengEntranceController', ruleKey: 'farm_fangtiandeng',
    realm: 'nc', queryPath: 'query', queryParams: { act: '2026001' }, optionalExchange: true,
  }),
  specEntry({
    id: 'Farm30FangYanHua', name: '农场放烟花', domain: 'farm', group: 'farm',
    controllerId: 'ActivityFangYanHuaEntranceController', ruleKey: 'farm_fangyanhua',
    realm: 'nc', queryPath: 'query', queryParams: { act: '2028001' }, optionalExchange: true,
  }),
  specEntry({
    id: 'Farm30FengShouHaoLi', name: '农场丰收好礼', domain: 'farm', group: 'farm',
    controllerId: 'ActivityFengShouEntranceController', ruleKey: 'farm_fengshouhaoli',
    realm: 'nc', queryPath: 'query', queryParams: { act: '2103001' }, optionalExchange: true,
  }),
  qe('Farm30HuanLeFuDai', '农场欢乐福袋', 'farm', 'farm', 'ActivityFuDaoEntranceController', 'farm_huanlefudai', 2083001, 2083002, { extraActs: [2083003], optionalExchange: true }),
  qe('Farm30HuoYueLiBao', '农场活跃大礼包', 'farm', 'farm', 'ActivityWeekActiveGiftEntranceController', 'farm_huoyuelibao', 2221001, 2221002),
  qe('Farm30Passport', '农场通行证', 'farm', 'farm', 'ActivityPassportEntranceController', 'farm_passport_normal', 2197001, 2197002),
  qe('Farm30ShenBingXianShi', '农场神兵现世', 'farm', 'farm', 'ActivityShenBingXianShiEntranceController', 'farm_shenbingxianshi', 2153001, 2153002, { extraActs: [2153003] }),
  qe('Farm30ShenHaiZhuanZhuanLe', '农场深海转转乐', 'farm', 'farm', 'ActivityRotaryRaffleEntranceController', 'farm_zhuanzhuanle', 1121001, 1121002, { requiresLottery: true }),
  qe('Farm30ShouWeiJinJie', '农场守卫进阶一', 'farm', 'farm', 'ActivityShouWeiEntranceController', 'farm_showweijinjie', 2101001, 2101010, { customHandler: 'gold_daily' }),
  qe('Farm30ShouWeiJinJie2', '农场守卫进阶二', 'farm', 'farm', 'ActivityYuXiLianYeEntranceController', 'farm_showweijinjie2', 2041001, 2041002, { optionalExchange: true }),
  qe('Farm30ShouWeiJinJie3', '农场山海洪荒', 'farm', 'farm', 'ActivityQMHJEntranceController', 'farm_showweijinjie3', 2256001, 2256004, { optionalExchange: true }),
  qe('Farm30ShouWeiPeiYang', '农场守卫培养', 'farm', 'farm', 'ActivityShouWeiPeiYangEntranceController', 'farm_shouweipeiyang', 2243001, 2243002, { extraActs: [2243003] }),
  qe('Farm30TanSuoTaoHuaYuan', '农场探索桃花源', 'farm', 'farm', 'ActivityTaoHuaYuanEntranceController', 'farm_tansuotaohuayuan', 2098001, 2098002, { optionalExchange: true }),
  qe('Farm30TongNianJiYi', '农场童年记忆', 'farm', 'farm', 'ActivityTongNianEntranceController', 'farm_tongnianjiyi', 2036001, 2036002, { optionalExchange: true }),
  qe('Farm30WeiDuanGift', '农场新微端礼包', 'farm', 'vip_weekly', '', 'farm_weiduan_week_gift', 2235001, 2235002),
  qe('Farm30XianHuangDianJiang', '农场仙皇点将', 'farm', 'farm', 'ActivityXianHuangEntranceController', 'farm_xianhuangdianjiang', 2054001, 2054002, { extraActs: [2054003], customHandler: 'xianhuang', optionalExchange: true }),
  qe('Farm30XinCunHongBao', '农场新春红包', 'farm', 'farm', 'ActivityNewRedpacketEntranceController', 'farm_xincunhongbao', 2228001, 2228003, { extraActs: [2228004], optionalExchange: true }),
  qe('Farm30XinXiangShiCheng', '农场新想饰成', 'farm', 'farm', 'ActivityDecorateController', 'farm_xinxiangshicheng', 2294001, 2294002, { optionalExchange: true }),
  qe('Farm30YueDuLiBao', '农场月度礼包', 'farm', 'farm', 'ActivityYueDuLiBaoEntranceController', 'farm_yuedulibao', 2241001, 2241002),
  qe('Farm30ZhaoCaiMao', '农场招财猫', 'farm', 'farm', 'ActivityZhaoCaiMaoEntranceController', 'farm_zhaocaimao', 2109001, 2109002),
  qe('Farm7QianDao', '农场七日签到', 'farm', 'farm', 'ActivitySevenDaySignEntranceController', 'farm_sevenqiandao', 2318001, 2318002),
  specEntry({
    id: 'FarmBackGift', name: '农场感恩回馈', domain: 'farm', group: 'farm',
    controllerId: 'ActivityBackGiftModel', ruleKey: 'farm_backgift',
    realm: 'nc', queryPath: 'query', queryParams: { act: '2292001' },
    claimPath: 'exchange', claimParams: { act: '2292002' },
  }),
  qe('FarmJingZuanMiJing', '农场晶池聚韵', 'farm', 'farm', 'ActivityJingZuanMiJingEntranceController', 'farm_jingzuanmijing', 2403001, 2403002, { optionalExchange: true }),
  qe('FarmLingShi', '农场喜迎周年', 'farm', 'farm', 'ActivityTaskGiftEntranceController', 'farm_lingshi', 2237001, 2237002),
  qe('FarmMuGuang', '农场暮光传记', 'farm', 'farm', 'ActivityMuGuangEntranceController', 'farm_muguang', 2404001, 2404002, { extraActs: [2405002, 2406002, 2407002], optionalExchange: true }),
  qe('FarmSpring', '农场春节礼包', 'farm', 'farm', 'ActivitySpringFestivalGiftEntranceController', 'farm_spring', 2293001, 2293002),
  qe('FarmWuHuaMiXin', '农场物华弥新', 'farm', 'farm', 'ActivityWuHuaMiXinModule', 'farm_wuhuamixin', 2401001, 2401002, { extraActs: [2401003], optionalExchange: true }),
  qe('FarmYanLingChouKa', '农场言灵抽卡', 'farm', 'farm', 'ActivityyanlingchoukaEntranceController', 'farm_yanlingchouka', 2314001, 2314002, { extraActs: [2315002, 2316002, 2400002], optionalExchange: true }),
  qe('FarmYanLingSign', '农场言灵签到', 'farm', 'farm', 'ActivityYanLingSignEntranceController', 'farm_yanling', 2416001, 2416002, { extraActs: [2416003] }),

  // ===== 四、牧场 · VIP / 黄钻 / 月卡 / 积分（6 项） =====
  specEntry({
    id: 'PastureYellowGift', name: '牧场黄钻礼包', domain: 'ranch', group: 'vip_weekly',
    controllerId: '', ruleKey: 'pasture_yellow_gift',
    realm: 'mc', queryPath: 'cgi_accept_gift', queryParams: {},
  }),
  specEntry({
    id: 'PastureVipDayGift', name: '牧场每日VIP礼包', domain: 'ranch', group: 'vip_weekly',
    controllerId: 'vipGiftMCActivity', ruleKey: 'pasture_vipdaygift',
    realm: 'mc', queryPath: 'cgi_pasture_vip', queryParams: { act: 'index' },
    claimPath: 'cgi_pasture_vip', claimParams: { act: 'daygift' }, extraClaimParams: [{ act: 'get' }],
  }),
  specEntry({
    id: 'PastureVipGift', name: '牧场VIP礼包', domain: 'ranch', group: 'vip_weekly',
    controllerId: 'mc_act_vipgift', ruleKey: 'pasture_vipgift',
    realm: 'mc', queryPath: 'cgi_pasture_vip_score', queryParams: { act: 'index' },
    claimPath: 'cgi_pasture_vip_score', claimParams: { act: 'get' },
  }),
  specEntry({
    id: 'PastureLiangPiaoYueKa', name: '牧场粮票月卡', domain: 'ranch', group: 'vip_weekly',
    controllerId: 'mc_act_liangpiaoyueka', ruleKey: 'pasture_liangpiaoyueka',
    realm: 'nc', queryPath: 'query', queryParams: { act: 'mc_act_liangpiaoyueka' },
    claimPath: 'exchange', claimParams: { id: 2 },
  }),
  qe('PastureYueKa', '牧场表演体力月卡', 'ranch', 'vip_weekly', 'mc_act_yueka', 'pasture_biaoyanyueka', 2210001, 2210002),
  qe('PastureWeiDuanGift', '牧场微端礼包', 'ranch', 'vip_weekly', '', 'pasture_weiduan_gift', 2152001, 2152002),

  // ===== 五、牧场 · 限时与常驻活动（32 项） =====
  specEntry({
    id: 'PastureJiuGongGe', name: '牧场幸运九宫格', domain: 'ranch', group: 'pasture',
    controllerId: '', ruleKey: 'pasture_jiugongge_signin',
    realm: 'mc', queryPath: 'cgi_pasture_login_click', queryParams: {},
    claimPath: 'cgi_pasture_signin_new', claimParams: {},
  }),
  specEntry({
    id: 'PastureMonthSignin', name: '牧场月度签到', domain: 'ranch', group: 'pasture',
    controllerId: '', ruleKey: 'pasture_month_signin',
    realm: 'nc', queryPath: 'cgi_pasture_month_signin_home', queryParams: {},
    claimPath: 'cgi_pasture_month_signin_day', claimParams: {}, customHandler: 'pasture_month_signin',
  }),
  specEntry({
    id: 'PastureQuanEFanLi', name: '牧场全额返利购', domain: 'ranch', group: 'pasture',
    controllerId: 'mc_act_quanefanli', ruleKey: 'pasture_quanefanli',
    realm: 'mc', queryPath: 'cgi_common_activity', queryParams: { act: 'qeflg_signin' },
  }),
  specEntry({
    id: 'PastureJingLingBaoKu', name: '牧场精灵宝库', domain: 'ranch', group: 'pasture',
    controllerId: 'elfin_treasury', ruleKey: 'pasture_jinglingbaoku',
    realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a22index' },
    claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a22draw', type: 1, opt: 1 },
    extraClaimParams: [{ act: 'a17draw', type: 1, opt: 1 }],
  }),
  specEntry({
    id: 'PastureJingLingQiYu', name: '牧场精灵奇遇', domain: 'ranch', group: 'pasture',
    controllerId: 'mc_act_spriteventures', ruleKey: 'pasture_jing_ling_qi_yu',
    realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a20index' },
    claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a20drawtask' },
    extraClaimParams: [{ act: 'a20draw' }], optionalExchange: true,
  }),
  specEntry({
    id: 'PastureLianHuan', name: '牧场精灵联欢', domain: 'ranch', group: 'pasture',
    controllerId: 'mc_act_spritelianhuan', ruleKey: 'pasture_lian_huan',
    realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a15index' },
    claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a15drawtask' },
    extraClaimParams: [{ act: 'a15drawcum' }],
  }),
  specEntry({
    id: 'PastureShouHuoShiGuang', name: '牧场收获时光', domain: 'ranch', group: 'pasture',
    controllerId: 'mc_act_shsgentrance', ruleKey: 'pasture_shouhuo_shiguang',
    realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a16index' },
    claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a16task' },
    extraClaimParams: [{ act: 'a16draw' }], optionalExchange: true,
  }),
  specEntry({
    id: 'PastureSpringFestival', name: '牧场新春活动', domain: 'ranch', group: 'pasture',
    controllerId: 'mc_act_springfestivalentrance', ruleKey: 'pasture_springfestival',
    realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a25index' },
    claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a25task' }, optionalExchange: true,
  }),
  specEntry({
    id: 'PastureSuperRaceWeek', name: '牧场超级比赛周', domain: 'ranch', group: 'pasture',
    controllerId: 'MC_SuperRaceWeekModule', ruleKey: 'pasture_superraceweek',
    realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a28index' },
    claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a28task' },
  }),
  specEntry({
    id: 'PastureTianZiWeiLie', name: '牧场天子围猎', domain: 'ranch', group: 'pasture',
    controllerId: 'mc_act_tianziweilie', ruleKey: 'pasture_tianziweilie',
    realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'dfwmc_index' },
    claimPath: 'cgi_common_activity', claimParams: { act: 'dfwmc_play' }, requiresLottery: true,
  }),
  specEntry({
    id: 'PastureYuLinLingZhu', name: '牧场御灵领主', domain: 'ranch', group: 'pasture',
    controllerId: 'mc_act_yulinglingzhu', ruleKey: 'pasture_yulinglingzhu',
    realm: 'mc', queryPath: 'cgi_pasture_sprite_garden', queryParams: { act: 'mod_vip', opt: 1 },
    claimPath: 'cgi_pasture_sprite_garden', claimParams: { act: 'mod_vip', opt: 2 },
  }),
  specEntry({
    id: 'PastureSSJingLing', name: '牧场SS精灵', domain: 'ranch', group: 'pasture',
    controllerId: 'mc_act_yuedu', ruleKey: 'pasture_yuedu',
    realm: 'nc', queryPath: 'query', queryParams: { act: 'mc_act_yuedu' },
    claimPath: 'exchange', claimParams: { act: 'mc_act_yuedu_ex' }, requiresExchange: true,
  }),
  qe('PastureBaoHuHuanJing', '牧场保护环境', 'ranch', 'pasture', 'mc_act_baohuhaiyangentrance', 'pasture_baohuhuanjing', 2094001, 2094002, { optionalExchange: true }),
  specEntry({
    id: 'PastureBingXueDiaoYu', name: '牧场冰雪钓鱼', domain: 'ranch', group: 'pasture',
    controllerId: 'SnowfishingAct', ruleKey: 'pasture_bingxuediaoyu',
    realm: 'nc', queryPath: 'query', queryParams: { act: '2186001' }, optionalExchange: true,
  }),
  qe('PastureBuChangGift', '牧场全民礼包', 'ranch', 'pasture', 'mc_act_tempgiftentrance', 'pasture_buchanggift', 2206001, 2206002),
  qe('PastureChristmasLuckGift', '牧场冰雪好运礼', 'ranch', 'pasture', 'mc_act_christmasluckentrance', 'pasture_christmas_luck_gift', 2080001, 2080002, { optionalExchange: true }),
  qe('PastureHuaLingMiJing', '牧场花灵秘境', 'ranch', 'pasture', 'MC_JingZuanMiJingModule', 'farm_hualingmijing', 3002001, 3002002, { configSource: 'farm', optionalExchange: true }),
  qe('PastureHuanLeBiaoYanJi', '牧场欢乐表演季', 'ranch', 'pasture', 'mc_act_biaoyanentrance', 'pasture_biaoyanentrance', 2195001, 2195002),
  qe('PastureHuoYueLiBao', '牧场活跃大礼包', 'ranch', 'pasture', 'mc_act_weekactivegift', 'pasture_huoyuelibao', 2222001, 2222002),
  qe('PastureJingLingMiBao', '牧场精灵秘宝', 'ranch', 'pasture', 'mc_act_jinglingxunbao', 'pasture_jinglingmibao', 1167001, 1167002, { optionalExchange: true }),
  qe('PastureJuBaoPeng', '牧场聚宝盆', 'ranch', 'pasture', 'mc_act_jvbaopenentrance', 'pasture_jubaopeng', 2310001, 2310002),
  qe('PastureKouQinDeMoLi', '牧场口琴的魔力', 'ranch', 'pasture', 'mc_act_kouqin', 'pasture_kuoqindemoli', 2045001, 2045002, { optionalExchange: true }),
  qe('PastureKuangHuanLi', '牧场狂欢礼', 'ranch', 'pasture', 'mc_act_kuanghuanli', 'pasture_kuanghuanli', 2151001, 2151002),
  qe('PastureQiaoGuanZi', '牧场敲罐子', 'ranch', 'pasture', 'mc_act_qiaoguanzientrance', 'pasture_qiaoguanzi', 2219001, 2219002),
  qe('PastureQinLaoMuChangZhu', '牧场风云录', 'ranch', 'pasture', 'mc_act_qlmcz', 'pasture_qinlaomuchangzhu', 2191001, 2191003),
  qe('PastureShenMiDeTaoGuan', '牧场神秘的陶罐', 'ranch', 'pasture', 'mc_act_shenmitaoguan', 'pasture_shenmitaoguan', 2138001, 2138002, { optionalExchange: true }),
  qe('PastureVIPXingYunLi', '牧场VIP幸运礼', 'ranch', 'pasture', 'mc_act_vipxingyunentrance', 'pasture_vipxingyunli', 2168001, 2168002),
  qe('PastureXinCunHongBao', '牧场集福送好礼', 'ranch', 'pasture', 'mc_act_newredpacketentrance', 'pasture_xincunhongbao', 2230001, 2230003, { extraActs: [2230004], optionalExchange: true }),
  qe('PastureXingYunXiaoHaiXing', '牧场幸运小海星', 'ranch', 'pasture', 'mc_act_starfish', 'pasture_xingyunxiaohaixing', 2089001, 2089002, { optionalExchange: true }),
  qe('PastureXingZuoXingYunZhu', '牧场星座幸运珠', 'ranch', 'pasture', 'mc_act_starluckball', 'pasture_xingzuoxingyunzhu', 2068001, 2068002, { optionalExchange: true }),
  qe('PastureYouYuanXunBao', '牧场游园寻宝', 'ranch', 'pasture', 'mc_act_zhounianqing', 'pasture_youyuanxunbao', 2164001, 2164002, { optionalExchange: true }),
  qe('PastureZhouNianQingDian', '牧场周年庆典', 'ranch', 'pasture', 'mc_act_zhouniangift', 'pasture_zhounianqingdian', 2238001, 2238002),
];

export const ACTIVITY_SPEC_BY_ID: ReadonlyMap<string, ActivitySpec> = new Map(
  ACTIVITY_CENTER_CATALOG.map((spec) => [spec.id, spec]),
);

export const DEFAULT_ACTIVITY_SCHEDULE_HOURS = '6,16';

export const DEFAULT_EXTENDED_ACTIVITY_OPTIONS = {
  activityEveningEnabled: false,
  activityRetryMinutes: 60 as 5 | 60,
  actPartConvMode: 'preset' as 'preset' | 'selected',
  actPartConvPrizeIds: [] as number[],
  actPartConvMaterialIds: [] as number[],
  activityScheduleHours: DEFAULT_ACTIVITY_SCHEDULE_HOURS,
};

/** 解析基础场次小时（0-23 去重升序），若开启 20 点场次则防重复合并 20。 */
export function parseActivityScheduleHours(raw: string | undefined, eveningEnabled = false): number[] {
  const source = typeof raw === 'string' && raw.trim() ? raw : DEFAULT_ACTIVITY_SCHEDULE_HOURS;
  const set = new Set<number>();
  for (const part of source.split(/[,，\s;；]+/)) {
    const trimmed = part.trim();
    if (!/^\d+$/.test(trimmed)) continue;
    const h = Number.parseInt(trimmed, 10);
    if (Number.isInteger(h) && h >= 0 && h <= 23) set.add(h);
  }
  if (set.size === 0) {
    set.add(6);
    set.add(16);
  }
  if (eveningEnabled) set.add(20);
  return Array.from(set).sort((a, b) => a - b);
}

export function normalizeRetryMinutes(raw: unknown): 5 | 60 {
  return Number(raw) === 5 ? 5 : 60;
}

export function normalizeActivityOptions(raw: Partial<ActivityOptions>): ActivityOptions {
  const base = raw as Record<string, unknown>;
  return {
    ...(raw as ActivityOptions),
    activityScheduleHours:
      typeof base.activityScheduleHours === 'string' && base.activityScheduleHours.trim()
        ? base.activityScheduleHours
        : DEFAULT_ACTIVITY_SCHEDULE_HOURS,
    activityEveningEnabled: Boolean(base.activityEveningEnabled ?? false),
    activityRetryMinutes: normalizeRetryMinutes(base.activityRetryMinutes),
    actPartConvMode: base.actPartConvMode === 'selected' ? 'selected' : 'preset',
    actPartConvPrizeIds: Array.isArray(base.actPartConvPrizeIds)
      ? base.actPartConvPrizeIds.map(Number).filter((n) => Number.isInteger(n) && n > 0)
      : [],
    actPartConvMaterialIds: Array.isArray(base.actPartConvMaterialIds)
      ? base.actPartConvMaterialIds.map(Number).filter((n) => Number.isInteger(n) && n > 0)
      : [],
  };
}

export function buildProtocolLabel(spec: ActivitySpec): string {
  const act = spec.queryParams.act !== undefined ? `?act=${spec.queryParams.act}` : '';
  return `{!${spec.realm}}${spec.queryPath}${act}`;
}

/** 构造通用协议执行器使用的扁平规则视图（完全由原生 ActivityOptions 推导）。 */
export function buildNativeActivityRule(
  options: Readonly<ActivityOptions>,
  spec?: ActivitySpec,
  manual = false,
): Record<string, unknown> {
  const disabled = new Set(options.activityDisabledIds ?? []);
  const on = (id: string) => manual || !disabled.has(id);
  const autoEx = manual || Boolean(options.activityAutoExchange);
  const parseNums = (raw: string) =>
    String(raw || '')
      .split(/[^0-9]+/)
      .map((x) => Number.parseInt(x, 10))
      .filter((n) => Number.isFinite(n) && n > 0);

  const rule: Record<string, unknown> = {
    enable_activity: manual || Boolean(options.activityAutoEnable),
    earlyWarningTips: Boolean(options.activityEarlyWarning),
    // 通行证
    farm_passport_normal: Boolean(options.actFarmPassportNormal),
    farm_passport_master: Boolean(options.actFarmPassportMaster),
    farm_passport_normal_final: Boolean(options.actFarmPassportFinal),
    farm_passport_master_final: Boolean(options.actFarmPassportMasterFinal),
    app_farm_passport_normal: Boolean(options.actMinePassportNormal),
    app_farm_passport_master: Boolean(options.actMinePassportMaster),
    app_farm_passport_normal_final: Boolean(options.actMinePassportFinal),
    app_farm_passport_master_final: Boolean(options.actMinePassportMasterFinal),
    // 专项选项
    farm_xingjubianliang: on('Farm30XingJuBianLiang'),
    farm_xingjubianliang_exchange: autoEx && Boolean(options.actXingjuExchange),
    farm_xingjubianliang_exchange_500: Boolean(options.actXingjuExchange500),
    farm_mofachi: on('FarmMoFaChi'),
    farm_yanlingchouka: on('FarmYanLingChouKa'),
    farm_yanlingchouka_free: Boolean(options.actYanlingFreeOnly),
    farm_yanlingchouka_exchange: autoEx && Boolean(options.actYanlingExchange),
    farm_wuhuamixin: on('FarmWuHuaMiXin'),
    farm_wuhuamixin_exchange: autoEx && Boolean(options.actWuhuamixinExchange),
    farm_muguang: on('FarmMuGuang'),
    farm_muguang_exchange: autoEx && Boolean(options.actMuguangExchange),
    farm_muguang_gongde: autoEx && Boolean(options.actMuguangGongde),
    farm_muguang_dianji: Boolean(options.actMuguangDianji),
    farm_zhuanzhuanle: on('Farm30ShenHaiZhuanZhuanLe'),
    farm_zhuanzhuanle_exchange: manual || Boolean(options.activityAutoLottery),
    farm_zhuanzhuanle_exchangeon20: Boolean(options.actZhuanzhuanleOn20),
    farm_xianhuangdianjiang: on('Farm30XianHuangDianJiang'),
    farm_xianhuangdianjiang_bet: (manual || Boolean(options.activityAutoLottery)) && Boolean(options.actXianhuangBet),
    farm_xianhuangdianjiang_exchange: autoEx && Boolean(options.actXianhuangExchange),
    farm_friend: on('FarmFriend'),
    farm_friend_no: Boolean(options.actFarmFriendNo),
    app_farm_xinniankuanggong: on('AppFarm30XinNianKuangGong'),
    app_farm_xinniankuanggong_get: Boolean(options.actMineXinnianGet),
    app_farm_xinniankuanggong_time_get: Boolean(options.actMineXinnianTimeGet),
    app_farm_ydczfl: on('AppFarmYueDuChongZhiFanLi'),
    app_farm_ydczfl_7000: Boolean(options.actMineYdczfl7000),
    app_farm_jingding: manual || (on('AppFarmJingDing') && Boolean(options.actMineJingding)),
    app_farm_activitymineunearth: on('MineActivitymineunearth'),
    app_farm_activitymineunearthChange: Boolean(options.actMineUnearthChange),
    app_farm_partConversion: manual || Boolean(options.actPartConvEnable),
    app_farm_partConversion_exTime: options.actPartConvExTime || '21:30',
    app_farm_partConversion_order_xsmpy: options.actPartConvOrderXsmpy || '3,2,6,1,4,5',
    app_farm_partConversion_order_gjsp: options.actPartConvOrderGjsp || '1,4,2,3,5,6',
    app_farm_partConversion_order_cjjj: options.actPartConvOrderCjjj || '1,4,2,3,5,6',
    kaikaile_enable: Boolean(options.actKaikaileEnable),
    kaikaile_method: options.actKaikaileMethod || '1,1',
    kaikaile_open_count: options.actKaikaileOpenCount || '',
    kaikaile_exchange_list: options.actKaikaileExchangeList || '',
    kaikaile_ticket_target: options.actKaikaileTicketTarget || '',
    kaikaile_reserve_baoshi: options.actKaikaileReserveBaoshi || '',
    kaikaile_the_last_day: Boolean(options.actKaikaileLastDay),
    // 牧场专项
    pasture_jing_ling_qi_yu: on('PastureJingLingQiYu'),
    jing_ling_qi_yu_raffle: (manual || Boolean(options.activityAutoLottery)) && Boolean(options.actJinglingQiyuRaffle),
    pasture_jing_ling_qi_yu_exchange: autoEx && Boolean(options.actJinglingQiyuExchange),
    pasture_shouhuo_shiguang: on('PastureShouHuoShiGuang'),
    pasture_shouhuo_shiguang_exchange: autoEx && Boolean(options.actShouhuoExchange),
    pasture_shouhuo_shiguang_lp: Boolean(options.actShouhuoNoLp),
    pasture_shouhuo_shiguang_list: options.actShouhuoList || '',
    // 三大联机活动
    fsrm: {
      enable: manual || Boolean(options.actFsrmEnable),
      auto_search: Boolean(options.actFsrmAutoSearch),
      agree_model: Number(options.actFsrmAgreeModel || 0),
      invite_qq_list: options.actFsrmInviteQqList || '',
    },
    yylm: {
      enable: manual || Boolean(options.actYylmEnable),
      auto_jump: Boolean(options.actYylmAutoJump),
      auto_get: Boolean(options.actYylmAutoGet),
      auto_get_rank_gift: Boolean(options.actYylmAutoGetRankGift),
      agree_model: Number(options.actYylmAgreeModel || 0),
      invite_qq_list: options.actYylmInviteQqList || '',
    },
    sjms: {
      enable: manual || Boolean(options.actSjmsEnable),
      free: Boolean(options.actSjmsFree),
      cook: Boolean(options.actSjmsCook),
      cook_area: parseNums(options.actSjmsCookArea),
      map: Boolean(options.actSjmsMap),
      meishi: Boolean(options.actSjmsMeishi),
      xunzhang: Boolean(options.actSjmsXunzhang),
    },
  };

  for (const item of ACTIVITY_CENTER_CATALOG) {
    if (rule[item.ruleKey] === undefined) {
      rule[item.ruleKey] = on(item.id);
    }
    const exKey = `${item.ruleKey}_exchange`;
    if (rule[exKey] === undefined) {
      rule[exKey] = autoEx;
    }
  }
  rule.farm_jingzuanmijing_exchange = autoEx;
  rule.app_farm_dafuweng_exchange = manual || Boolean(options.activityAutoLottery);
  if (spec && spec.id !== 'Farm30Passport' && spec.id !== 'AppFarm30Passport' && spec.id !== 'MineBaoShiChouJiang') {
    rule[spec.ruleKey] = on(spec.id);
  }
  return rule;
}

export interface ConverterChoicesView {
  activityId: string;
  prizes: Choice[];
  materials: Choice[];
}

interface RawConverterItem {
  id?: unknown;
  index?: unknown;
  tips?: unknown;
  name?: unknown;
}

/** 从官方活动配置或持久化账本抽取碎片兑换（矿山工具转换器）的奖励与材料双选择清单。 */
export function extractConverterChoices(
  catalog: MagicPoolRewardCatalog | undefined,
  cache?: ActivityCacheView,
): ConverterChoicesView[] {
  const out: ConverterChoicesView[] = [];
  const farmList = catalog?.activityData?.farm ?? [];
  const instances = farmList.filter(
    (row) => row && Array.isArray(row.left_item) && Array.isArray(row.right_item),
  );

  for (const row of instances) {
    const left = row.left_item as RawConverterItem[];
    const right = row.right_item as RawConverterItem[];
    const activityId = String(
      row.entranceController || row.moduleABName || row.activitymodule || 'FarmPartConversion',
    );
    const prizes: Choice[] = right.map((item, idx) => ({
      id: idx + 1,
      name: String(item?.tips || item?.name || `奖励${idx + 1}`),
    }));
    const materials: Choice[] = left.map((item, idx) => {
      const parsedId = Number(item?.index ?? item?.id);
      return {
        id: Number.isInteger(parsedId) && parsedId > 0 ? parsedId : idx + 1,
        name: String(item?.tips || item?.name || `材料${idx + 1}`),
      };
    });
    out.push({ activityId, prizes, materials });
  }

  if (out.length === 0 && catalog?.partConversion) {
    const pc = catalog.partConversion;
    const prizes: Choice[] = (pc.right ?? []).map((item, idx) => ({
      id: idx + 1,
      name: String(item?.tips || `奖励${idx + 1}`),
    }));
    const materials: Choice[] = (pc.left ?? []).map((item, idx) => {
      const parsedId = Number(item?.index ?? item?.id);
      return {
        id: Number.isInteger(parsedId) && parsedId > 0 ? parsedId : idx + 1,
        name: String(item?.tips || `材料${idx + 1}`),
      };
    });
    if (prizes.length > 0 || materials.length > 0) {
      out.push({ activityId: 'ActivityPartConversionEntranceController', prizes, materials });
    }
  }

  if (out.length === 0 && cache) {
    const raw = cache.get('ptc_names');
    if (typeof raw === 'string') {
      try {
        const parsed = JSON.parse(raw);
        if (Array.isArray(parsed)) {
          parsed.forEach((entry: unknown, idx: number) => {
            if (!entry || typeof entry !== 'object') return;
            const rec = entry as { activityId?: string; tools?: unknown[]; exItems?: unknown[]; prizes?: unknown[]; materials?: unknown[] };
            if (Array.isArray(rec.prizes) && Array.isArray(rec.materials) && rec.prizes.every((p) => typeof p === 'object' && p !== null)) {
              out.push({
                activityId: rec.activityId || `FarmPartConversion#${idx + 1}`,
                prizes: rec.prizes as Choice[],
                materials: rec.materials as Choice[],
              });
              return;
            }
            const rightList = Array.isArray(rec.exItems) ? rec.exItems : Array.isArray(rec.prizes) ? rec.prizes : [];
            const leftList = Array.isArray(rec.tools) ? rec.tools : [];
            if (rightList.length || leftList.length) {
              out.push({
                activityId: rec.activityId || `FarmPartConversion#${idx + 1}`,
                prizes: rightList.map((name, i) => ({ id: i + 1, name: String(name || `奖励${i + 1}`) })),
                materials: leftList.map((name, i) => ({ id: i + 1, name: String(name || `材料${i + 1}`) })),
              });
            }
          });
        }
      } catch {
        // Ignore malformed cache entries
      }
    }
  }

  return out;
}

/** 根据官方活动配置窗口计算指定活动当前是否处于开放期（configActive）。 */
export function resolveActivityConfigActive(
  spec: ActivitySpec,
  catalog: MagicPoolRewardCatalog | undefined,
  nowSeconds: number,
): boolean | null {
  if (!spec.controllerId) return null;
  const win =
    catalog?.activityWindows?.[spec.controllerId] ??
    catalog?.mobileGiftWindows?.[spec.controllerId];
  if (!win) return null;
  return nowSeconds >= win.start && nowSeconds <= win.end;
}
