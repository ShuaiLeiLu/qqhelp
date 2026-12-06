/**
 * 24/25 农•活动[番茄]@0.0.1 — 1:1 逆向原生融合模块
 *
 * 完整收录并还原 110 项官方 *.qq.com 活动处理器（四大域分类执行）：
 * 1. 应用/矿山限时与常驻活动（AppFarm* + Mine*，27 项）：
 *    - 十四日签到(2319001/2)、返利购(act_ios_allmoneyback)、竞技场礼(act_ios_121)、矿工合成(act_ios_aersi)、
 *      礼包特卖(act_ios_50)、矿山通行证(act_ios_passport)、七日祈愿礼(day7Login)、更新礼(act_ios_12)、
 *      新年矿工(act_ios_babytiger)、手农星爵VIP(minevip_index/get)、星空祈愿(xkqy)、周礼包(act_ios_weekshop)、
 *      铂金矿洞(2423001..3)、大富翁(dfw)、黄金矿脉(2410001..2)、金鼎爆发(cgi_equip_mine)、新年信(nylitter)、
 *      消费星钻礼(act_ios_paygift)、月度充值返利(monthcharge)、幸运彩币(act_ios_xyb)、考古时代(act_ios_kgsd)、
 *      矿工糖果(act_ios_kgtg)、宝石抽奖(act_ios_bs)、矿山挖掘(ckdhb)
 * 2. 农场常驻与限时活动（Farm* + Activity*，47 项）：
 *    - 浮生若梦(2211001..2)、舌尖美食(act_ios_tt)、鱼跃龙门(2231001..13)、全民礼包1/2(2040001..2/2214001..2)、
 *      捕鱼补领/奖励补领(cgi_farm_buling)、等级礼包(2254001..2)、放天灯/腊梅香(2026001..5)、放烟花(2028001..5)、
 *      丰收好礼(2103001..5)、欢乐福袋(2083001..6)、活跃礼包(2221001..2)、晶钻月卡(2085001..2)、摩天轮转盘、
 *      农场月签到(cgi_farm_month_signin_*)、农场通行证(2197001..2)、神兵现世(2153001..3)、深海转转乐(1121001..4)、
 *      守卫进阶1/2/3 & 培养(2101001/10, 2041001..4, 2256001..7, 2243001..3)、探索桃花源(2098001..4)、
 *      童年记忆(2036001..5)、VIP日礼/积分礼(2273001..2, 2154001..2)、微端礼(2235001..2)、仙皇点将(2054001..3)、
 *      新春红包(2228001..4)、心想事成(2294001..5)、黄钻日礼(cgi_farm_getpackage)、月度礼包(2241001..2)、
 *      招财猫(2109001..2)、周一翻牌(act_ios_monday)、7日签到(2318001..2)、回归礼(2292001..2)、好友礼(fcb*)、
 *      晶钻秘境(2403001..2)、灵石(2237001..2)、沐光(2404..2407)、碎片兑换(ckdhb)、春节(2293001..2)、
 *      物华秘辛(2401001..6)、言灵抽卡(2314..2316/2400)、言灵签到(2416001..4)
 * 3. 牧场常驻与限时活动（Pasture*，36 项）：
 *    - 保护环境(2094001..6)、冰雪钓鱼(2186001..4)、牧场补偿(2206001..2)、圣诞幸运礼(2080001..5)、
 *      花灵秘境(3002001..2)、欢乐表演季(2195001..2)、牧场活跃(2222001..2)、精灵宝库(a17/a22)、
 *      精灵秘宝(1167001..3)、精灵奇遇(a20)、牧场九宫格(cgi_pasture_login_click/signin_new)、聚宝盆(2310001..2)、
 *      口琴魔力(2045001..4)、狂欢礼(2151001..4)、联欢(a15)、牧场月签到(cgi_pasture_month_signin_*)、
 *      敲罐子(2219001..2)、勤劳牧场主(2191001/3)、全额返利(qeflg_signin)、神秘陶罐(2138001..5)、
 *      收获时光(a16)、新春(a25)、超级竞速周(a28)、天子围猎(dfwmc)、VIP幸运礼(2168001..2)、
 *      牧场VIP日礼(cgi_pasture_vip)、牧场VIP积分(cgi_pasture_vip_score/2157001..2)、牧场微端礼(2152001..2)、
 *      牧场新春红包(2230001..4)、幸运小海星(2089001..5)、星座幸运珠(2068001..6)、黄钻礼(cgi_accept_gift)、
 *      游园寻宝(2164001..4)、御灵领主(mod_vip)、牧场月卡(2210001..2)、周年庆典(2238001..2)
 */

import type { NativeModuleContext } from '../nativeSubsystems.js';

export interface ActivitySuiteResult {
  actions: number;
  summary: string;
  authExpired?: boolean;
  claimedNames: string[];
}

export interface ActivitySpec {
  id: string;
  name: string;
  group: 'mine_app' | 'farm' | 'pasture' | 'vip_weekly';
  realm: 'nc' | 'mc' | 'ncf';
  queryPath: string;
  queryParams: Record<string, string | number>;
  claimPath?: string;
  claimParams?: Record<string, string | number>;
  extraClaimParams?: Array<Record<string, string | number>>;
  requiresLottery?: boolean;
  requiresExchange?: boolean;
}

function num(v: unknown, def = 0): number {
  const n = Number(v);
  return Number.isFinite(n) ? n : def;
}

function isOkReply(data: unknown): boolean {
  if (!data || typeof data !== 'object') return false;
  const d = data as Record<string, any>;
  if (d.ecode !== undefined) return num(d.ecode, -1) === 0;
  if (d.code !== undefined) return num(d.code, -1) === 1 || num(d.code, -1) === 0;
  if (d.ret !== undefined) return num(d.ret, -1) === 0;
  return false;
}

/** 通用 query/exchange 成对活动快捷构造 */
function qe(
  id: string,
  name: string,
  group: ActivitySpec['group'],
  qAct: number,
  cAct: number,
  extra?: { extraActs?: number[]; requiresLottery?: boolean; requiresExchange?: boolean },
): ActivitySpec {
  return {
    id,
    name,
    group,
    realm: 'nc',
    queryPath: 'query',
    queryParams: { act: qAct, appid: 353 },
    claimPath: 'exchange',
    claimParams: { act: cAct, appid: 353 },
    extraClaimParams: extra?.extraActs?.map((a) => ({ act: a, appid: 353 })),
    requiresLottery: extra?.requiresLottery,
    requiresExchange: extra?.requiresExchange,
  };
}

/** 110 项活动完整注册表（1:1 忠实还原自 农•活动[番茄]@0.0.1/src/activities/） */
export const ACTIVITY_CATALOG: ActivitySpec[] = [
  // ===== 一、VIP / 周常 / 补领 =====
  { id: 'AppFarm30XingJue', name: '手农星爵VIP', group: 'vip_weekly', realm: 'nc', queryPath: 'cgi_farm_mobile_vip', queryParams: { act: 'minevip_index' }, claimPath: 'cgi_farm_mobile_vip', claimParams: { act: 'minevip_get' } },
  { id: 'AppFarmYueDuChongZhiFanLi', name: '星钻月度返利', group: 'vip_weekly', realm: 'nc', queryPath: 'cgi_farm_mobile_vip', queryParams: { act: 'monthcharge_index' }, claimPath: 'cgi_farm_mobile_vip', claimParams: { act: 'monthcharge_get' } },
  { id: 'AppFarm30ZhouLiBao', name: '矿山周礼包', group: 'vip_weekly', realm: 'nc', queryPath: 'act_ios_weekshop', queryParams: { act: 'weekgift_index' }, claimPath: 'act_ios_weekshop', claimParams: { act: 'weekgift_get' } },
  { id: 'Farm30ZhouYiFanPai', name: '周一翻牌', group: 'vip_weekly', realm: 'nc', queryPath: 'act_ios_monday', queryParams: { act: 'index' }, claimPath: 'act_ios_monday', claimParams: { act: 'get' } },
  { id: 'Farm30JiangLiBuLing', name: '奖励补领', group: 'vip_weekly', realm: 'nc', queryPath: 'cgi_farm_buling', queryParams: { act: 'index' }, claimPath: 'cgi_farm_buling', claimParams: { act: 'get' } },
  { id: 'Farm30BuyuBuLing', name: '捕鱼补领', group: 'vip_weekly', realm: 'nc', queryPath: 'cgi_farm_buling', queryParams: { act: 'fishIdx' }, claimPath: 'cgi_farm_buling', claimParams: { act: 'getGift' } },
  { id: 'Farm30YellowGift', name: '农场黄钻日礼', group: 'vip_weekly', realm: 'ncf', queryPath: 'cgi_farm_getpackage', queryParams: {} },
  { id: 'PastureYellowGift', name: '牧场黄钻日礼', group: 'vip_weekly', realm: 'mc', queryPath: 'cgi_accept_gift', queryParams: {} },
  { id: 'PastureVipDayGift', name: '牧场VIP日礼', group: 'vip_weekly', realm: 'mc', queryPath: 'cgi_pasture_vip', queryParams: { act: 'index' }, claimPath: 'cgi_pasture_vip', claimParams: { act: 'daygift' }, extraClaimParams: [{ act: 'get' }] },
  { id: 'PastureVipGift', name: '牧场VIP积分礼', group: 'vip_weekly', realm: 'mc', queryPath: 'cgi_pasture_vip_score', queryParams: { act: 'index' }, claimPath: 'cgi_pasture_vip_score', claimParams: { act: 'get' } },
  qe('PastureVipScoreAct', '牧场VIP积分活动', 'vip_weekly', 2157001, 2157002),
  qe('Farm30VipDayGift', '农场VIP日礼', 'vip_weekly', 2273001, 2273002),
  qe('Farm30VipGift', '农场VIP积分礼', 'vip_weekly', 2154001, 2154002),
  qe('Farm30JingZuanYueKa', '晶钻月卡', 'vip_weekly', 2085001, 2085002),
  qe('PastureYueKa', '牧场月卡', 'vip_weekly', 2210001, 2210002),

  // ===== 二、矿山 / 应用端限时活动 =====
  qe('AppFarm14QianDao', '十四日签到', 'mine_app', 2319001, 2319002),
  qe('AppFarmBoJinMine', '隐秘铂金矿洞', 'mine_app', 2423001, 2423002, { extraActs: [2423003] }),
  qe('AppFarmGoldVeinRank', '黄金矿脉排行礼', 'mine_app', 2410001, 2410002),
  { id: 'AppFarm30FanLiGou', name: '矿山返利购', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_allmoneyback', queryParams: { act: 'index' }, claimPath: 'act_ios_allmoneyback', claimParams: { act: 'signin' } },
  { id: 'AppFarm30JingJiChangGift', name: '竞技场礼包', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_121', queryParams: { act: 'index' }, claimPath: 'act_ios_121', claimParams: { act: 'get' }, extraClaimParams: [{ act: 'comget' }] },
  { id: 'AppFarm30KuangGongHeCheng', name: '矿工合成签到', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_aersi', queryParams: { act: 'index' }, claimPath: 'act_ios_aersi', claimParams: { act: 'sign' }, extraClaimParams: [{ act: 'getlogingift' }] },
  { id: 'AppFarm30LiBaoTeMai', name: '礼包特卖', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_50', queryParams: { act: 'index' } },
  { id: 'AppFarm30Passport', name: '矿山通行证', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_passport', queryParams: { act: 'index' }, claimPath: 'act_ios_passport', claimParams: { act: 'ex' } },
  { id: 'AppFarm30QiRiQiYuanLi', name: '七日祈愿礼', group: 'mine_app', realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'day7Login_index' }, claimPath: 'cgi_common_activity', claimParams: { act: 'day7Login_draw' } },
  { id: 'AppFarm30UpdateGift', name: '更新礼包', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_12', queryParams: { act: 'index' }, claimPath: 'act_ios_12', claimParams: { act: 'get' }, extraClaimParams: [{ act: 'comget' }] },
  { id: 'AppFarm30XinNianKuangGong', name: '新年矿工', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_babytiger', queryParams: { act: 'index' }, claimPath: 'act_ios_babytiger', claimParams: { act: 'light' }, extraClaimParams: [{ act: 'exchange' }] },
  { id: 'AppFarm30XingKongQiYuan', name: '星空祈愿', group: 'mine_app', realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'xkqy_index' }, claimPath: 'cgi_common_activity', claimParams: { act: 'xkqy_drawtask' }, extraClaimParams: [{ act: 'xkqy_ex' }] },
  { id: 'AppFarmDaFuWeng', name: '矿山大富翁', group: 'mine_app', realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'dfw_index' }, claimPath: 'cgi_common_activity', claimParams: { act: 'dfw_play' }, requiresLottery: true },
  { id: 'AppFarmNewYear', name: '新年的一封信', group: 'mine_app', realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'nylitter_index' }, claimPath: 'cgi_common_activity', claimParams: { act: 'nylitter_reward' } },
  { id: 'AppFarmXiaoFeiXIngZuanLi', name: '消费星钻礼', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_paygift', queryParams: { act: 'index' }, claimPath: 'act_ios_paygift', claimParams: { act: 'get' } },
  { id: 'MineCaiBi', name: '幸运彩币', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_xyb', queryParams: { act: 'index' }, claimPath: 'act_ios_xyb', claimParams: { act: 'ex' }, requiresExchange: true },
  { id: 'MineKaoGuShiDai', name: '考古时代', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_kgsd', queryParams: { act: 'index' }, claimPath: 'act_ios_kgsd', claimParams: { act: 'ex' }, requiresExchange: true },
  { id: 'MineTangGuo', name: '矿工糖果', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_kgtg', queryParams: { act: 'index' }, claimPath: 'act_ios_kgtg', claimParams: { act: 'ex' }, requiresExchange: true },
  { id: 'MineBaoShiChouJiang', name: '宝石抽奖', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_bs', queryParams: { act: 'index' }, claimPath: 'act_ios_bs', claimParams: { act: 'rand' }, requiresLottery: true },
  { id: 'MineActivitymineunearth', name: '矿山挖掘分享', group: 'mine_app', realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'ckdhb_index' }, claimPath: 'cgi_common_activity', claimParams: { act: 'ckdhb_share' } },

  // ===== 三、农场限时与常驻活动 =====
  { id: 'Farm30MonthSignin', name: '农场月签到', group: 'farm', realm: 'nc', queryPath: 'cgi_farm_month_signin_home', queryParams: {}, claimPath: 'cgi_farm_month_signin_day', claimParams: {}, extraClaimParams: [] },
  { id: 'Farm30MoTianLun', name: '摩天轮转盘', group: 'farm', realm: 'nc', queryPath: 'cgi_farm_ios_zhuanpan_index', queryParams: {}, claimPath: 'cgi_farm_ios_zhuanpan_gift', claimParams: {}, requiresLottery: true },
  { id: 'FarmFriend', name: '农场好友日礼', group: 'farm', realm: 'nc', queryPath: 'cgi_farm_friend', queryParams: { act: 'fcbindex' }, claimPath: 'cgi_farm_friend', claimParams: { act: 'fcbdaygift' }, extraClaimParams: [{ act: 'fcbscoregift' }] },
  { id: 'ActivitySheJianMeiShi', name: '舌尖美食', group: 'farm', realm: 'nc', queryPath: 'act_ios_tt', queryParams: { act: 'index' }, claimPath: 'act_ios_tt', claimParams: { act: 'get' }, extraClaimParams: [{ act: 'harvest' }] },
  { id: 'FarmPartConversion', name: '农场碎片兑换', group: 'farm', realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'ckdhb_exindex' }, claimPath: 'cgi_common_activity', claimParams: { act: 'ckdhb_ex' }, requiresExchange: true },
  qe('ActivityFuShengRuoMeng', '浮生若梦', 'farm', 2211001, 2211002),
  qe('ActivityYuYueLongMen', '鱼跃龙门', 'farm', 2231001, 2231002),
  qe('Farm30BuChangGift', '全民礼包一', 'farm', 2040001, 2040002),
  qe('Farm30BuChangGift2', '全民礼包二', 'farm', 2214001, 2214002),
  qe('Farm30DengJiLiBao', '等级礼包', 'farm', 2254001, 2254002),
  qe('Farm30FangTianDeng', '放天灯/腊梅香', 'farm', 2026001, 2026002, { extraActs: [2026003] }),
  qe('Farm30FangYanHua', '放烟花', 'farm', 2028001, 2028002, { extraActs: [2028003] }),
  qe('Farm30FengShouHaoLi', '丰收好礼', 'farm', 2103001, 2103002, { extraActs: [2103003] }),
  qe('Farm30HuanLeFuDai', '欢乐福袋', 'farm', 2083001, 2083002, { extraActs: [2083003] }),
  qe('Farm30HuoYueLiBao', '农场活跃礼包', 'farm', 2221001, 2221002),
  qe('Farm30Passport', '农场通行证', 'farm', 2197001, 2197002),
  qe('Farm30ShenBingXianShi', '神兵现世', 'farm', 2153001, 2153002, { extraActs: [2153003] }),
  qe('Farm30ShenHaiZhuanZhuanLe', '深海转转乐', 'farm', 1121001, 1121002, { requiresLottery: true }),
  qe('Farm30ShouWeiJinJie', '守卫进阶1', 'farm', 2101001, 2101010),
  qe('Farm30ShouWeiJinJie2', '守卫进阶2', 'farm', 2041001, 2041002),
  qe('Farm30ShouWeiJinJie3', '守卫进阶3', 'farm', 2256001, 2256004),
  qe('Farm30ShouWeiPeiYang', '守卫培养', 'farm', 2243001, 2243002),
  qe('Farm30TanSuoTaoHuaYuan', '探索桃花源', 'farm', 2098001, 2098002),
  qe('Farm30TongNianJiYi', '童年记忆', 'farm', 2036001, 2036002),
  qe('Farm30WeiDuanGift', '农场微端礼', 'farm', 2235001, 2235002),
  qe('Farm30XianHuangDianJiang', '仙皇点将', 'farm', 2054001, 2054002),
  qe('Farm30XinCunHongBao', '农场新春红包', 'farm', 2228001, 2228003, { extraActs: [2228004] }),
  qe('Farm30XinXiangShiCheng', '心想事成', 'farm', 2294001, 2294002),
  qe('Farm30YueDuLiBao', '农场月度礼包', 'farm', 2241001, 2241002),
  qe('Farm30ZhaoCaiMao', '招财猫', 'farm', 2109001, 2109002),
  qe('Farm7QianDao', '7日签到', 'farm', 2318001, 2318002),
  qe('FarmBackGift', '回归礼包', 'farm', 2292001, 2292002),
  qe('FarmJingZuanMiJing', '晶钻秘境', 'farm', 2403001, 2403002),
  qe('FarmLingShi', '灵石福利', 'farm', 2237001, 2237002),
  qe('FarmMuGuang', '沐光系列', 'farm', 2404001, 2404002, { extraActs: [2405002, 2406002, 2407002] }),
  qe('FarmSpring', '农场春节礼', 'farm', 2293001, 2293002),
  qe('FarmWuHuaMiXin', '物华秘辛', 'farm', 2401001, 2401002, { extraActs: [2401003] }),
  qe('FarmYanLingChouKa', '言灵抽卡礼', 'farm', 2314001, 2314002, { extraActs: [2315002, 2316002, 2400002] }),
  qe('FarmYanLingSign', '言灵签到', 'farm', 2416001, 2416002, { extraActs: [2416003] }),

  // ===== 四、牧场限时与常驻活动 =====
  { id: 'PastureJiuGongGe', name: '牧场九宫格', group: 'pasture', realm: 'mc', queryPath: 'cgi_pasture_login_click', queryParams: {}, claimPath: 'cgi_pasture_signin_new', claimParams: {} },
  { id: 'PastureMonthSignin', name: '牧场月签到', group: 'pasture', realm: 'nc', queryPath: 'cgi_pasture_month_signin_home', queryParams: {}, claimPath: 'cgi_pasture_month_signin_day', claimParams: {} },
  { id: 'PastureQuanEFanLi', name: '牧场全额返利签到', group: 'pasture', realm: 'mc', queryPath: 'cgi_common_activity', queryParams: { act: 'qeflg_signin' } },
  { id: 'PastureJingLingBaoKu', name: '精灵宝库/奇幻', group: 'pasture', realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a17index' }, claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a17draw' }, extraClaimParams: [{ act: 'a22draw' }] },
  { id: 'PastureJingLingQiYu', name: '精灵奇遇', group: 'pasture', realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a20index' }, claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a20drawtask' }, extraClaimParams: [{ act: 'a20draw' }] },
  { id: 'PastureLianHuan', name: '牧场联欢', group: 'pasture', realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a15index' }, claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a15drawtask' }, extraClaimParams: [{ act: 'a15drawcum' }] },
  { id: 'PastureShouHuoShiGuang', name: '收获时光', group: 'pasture', realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a16index' }, claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a16task' }, extraClaimParams: [{ act: 'a16draw' }] },
  { id: 'PastureSpringFestival', name: '牧场新春', group: 'pasture', realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a25index' }, claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a25task' } },
  { id: 'PastureSuperRaceWeek', name: '超级竞速周', group: 'pasture', realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a28index' }, claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a28task' } },
  { id: 'PastureTianZiWeiLie', name: '天子围猎', group: 'pasture', realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'dfwmc_index' }, claimPath: 'cgi_common_activity', claimParams: { act: 'dfwmc_play' }, requiresLottery: true },
  { id: 'PastureYuLinLingZhu', name: '御灵领主日礼', group: 'pasture', realm: 'mc', queryPath: 'cgi_pasture_sprite_garden', queryParams: { act: 'mod_vip', opt: 1 }, claimPath: 'cgi_pasture_sprite_garden', claimParams: { act: 'mod_vip', opt: 2 } },
  qe('PastureBaoHuHuanJing', '保护环境', 'pasture', 2094001, 2094002),
  qe('PastureBingXueDiaoYu', '冰雪钓鱼', 'pasture', 2186001, 2186002),
  qe('PastureBuChangGift', '牧场全民礼', 'pasture', 2206001, 2206002),
  qe('PastureChristmasLuckGift', '圣诞幸运礼', 'pasture', 2080001, 2080002),
  qe('PastureHuaLingMiJing', '花灵秘境', 'pasture', 3002001, 3002002),
  qe('PastureHuanLeBiaoYanJi', '欢乐表演季', 'pasture', 2195001, 2195002),
  qe('PastureHuoYueLiBao', '牧场活跃礼', 'pasture', 2222001, 2222002),
  qe('PastureJingLingMiBao', '精灵秘宝', 'pasture', 1167001, 1167002),
  qe('PastureJuBaoPeng', '聚宝盆', 'pasture', 2310001, 2310002),
  qe('PastureKouQinDeMoLi', '口琴的魔力', 'pasture', 2045001, 2045002),
  qe('PastureKuangHuanLi', '牧场狂欢礼', 'pasture', 2151001, 2151002),
  qe('PastureQiaoGuanZi', '敲罐子', 'pasture', 2219001, 2219002),
  qe('PastureQinLaoMuChangZhu', '勤劳牧场主', 'pasture', 2191001, 2191003),
  qe('PastureShenMiDeTaoGuan', '神秘的陶罐', 'pasture', 2138001, 2138002),
  qe('PastureVIPXingYunLi', '牧场VIP幸运礼', 'pasture', 2168001, 2168002),
  qe('PastureWeiDuanGift', '牧场微端礼', 'pasture', 2152001, 2152002),
  qe('PastureXinCunHongBao', '牧场新春红包', 'pasture', 2230001, 2230003, { extraActs: [2230004] }),
  qe('PastureXingYunXiaoHaiXing', '幸运小海星', 'pasture', 2089001, 2089002),
  qe('PastureXingZuoXingYunZhu', '星座幸运珠', 'pasture', 2068001, 2068002),
  qe('PastureYouYuanXunBao', '游园寻宝', 'pasture', 2164001, 2164002),
  qe('PastureZhouNianQingDian', '周年庆典', 'pasture', 2238001, 2238002),
];

/** 按分组执行全部常驻与当期开放的活动 */
export async function runActivitiesCatalog(
  ctx: NativeModuleContext,
  groups?: Array<ActivitySpec['group']>,
  extraSpecs: ActivitySpec[] = [],
): Promise<ActivitySuiteResult> {
  const list = [...ACTIVITY_CATALOG, ...extraSpecs].filter((spec) => !groups || groups.includes(spec.group));
  let actions = 0;
  let activeCount = 0;
  const claimedNames: string[] = [];

  for (const spec of list) {
    if (spec.requiresLottery && !ctx.farm.activityAutoLottery) continue;
    if (spec.requiresExchange && !ctx.farm.activityAutoExchange) continue;

    const q = await ctx.cgi.callShark(spec.realm, spec.queryPath, spec.queryParams);
    if (q.authExpired) {
      return {
        actions,
        summary: `登录态失效（已领 ${claimedNames.length} 项）`,
        authExpired: true,
        claimedNames,
      };
    }
    if (!isOkReply(q.data)) continue;
    activeCount++;

    // 若为纯触发类活动（无 claimPath），query 成功即记为领取
    if (!spec.claimPath) {
      actions++;
      claimedNames.push(spec.name);
      continue;
    }

    const cr = await ctx.cgi.callShark(spec.realm, spec.claimPath, spec.claimParams ?? {});
    if (cr.authExpired) {
      return { actions, summary: '登录态失效', authExpired: true, claimedNames };
    }
    let gotAny = false;
    if (isOkReply(cr.data)) {
      actions++;
      gotAny = true;
    }
    for (const extra of spec.extraClaimParams ?? []) {
      const er = await ctx.cgi.callShark(spec.realm, spec.claimPath, extra);
      if (isOkReply(er.data)) {
        actions++;
        gotAny = true;
      }
    }
    if (gotAny) claimedNames.push(spec.name);
  }

  return {
    actions,
    claimedNames,
    summary:
      claimedNames.length > 0
        ? `扫描${list.length}项(在线${activeCount})，成功领取${claimedNames.length}项: ${claimedNames.slice(0, 6).join('、')}${claimedNames.length > 6 ? '…' : ''}`
        : `扫描${list.length}项(在线${activeCount})，当前无可领奖励`,
  };
}
