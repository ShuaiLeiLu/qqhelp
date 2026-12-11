import { readActivityPlayerClient, specialActivityClient } from '../../shark/activityPlayerClient.js';
import { withPastureTreasury } from '../../shark/ranchFamily/treasury.js';
/**
 * 互动活动的原生注册表与执行器。两套 Shark 插件的场次和规则由 SharkActivitySchedule 管理。
 *
 * 特性：
 * - 每项活动支持独立启用/禁用（activityDisabledIds 黑名单，默认全启）
 * - 自动按后台大循环定时执行 + 支持按域（农场/牧场/全部）或单项立即执行
 * - 保留每项活动实时状态（上次执行时间 / 状态 / 奖励明细），供「互动活动」页面实时展示
 * - 全部严格走官方 *.qq.com HTTPS CGI，0 第三方外连
 */

import type { NativeModuleContext } from '../nativeSubsystems.js';
import { runRingActivity } from '../../shark/ringActivities.js';
import { isRingPluginId, ringSpecificIds } from '../../shark/ringRoster.js';
import { isRetryableError } from '../../qq/cgi.js';
import { experienceDay, experienceInteger as integer, experienceReply } from '../experience.js';
import { activityCache } from '../../shark/activityCache.js';
import { isActivityReward, runActivityReward } from '../../shark/activityRewards.js';
import { sharkPluginById } from '../../shark/catalog.js';
import { hasActivityProgram, runActivityProgram } from '../../shark/activityHost.js';
import { TOMATO_PLUGIN } from '../../shark/tomatoRoster.js';
import { declaredActivityQueryAttempts } from '../../shark/ringRequest.js';
import { runGemLottery } from '../../shark/gemLottery.js';
import { runGuardEvent } from './guardEvents.js';
import { runSnowFishing } from './snowFishing.js';
import { runFestivalActivity } from './wintersweet.js';
import { runMagicGoldActivity } from './magicPoolGold.js';
import { runMagicXingju } from './magicPoolXingju.js';
import { runMagicDragonGate } from './magicPoolDragonGate.js';
import {
  runActivitiesExtRound,
  runSpecialInteractiveActivity,
  type SpecialActivityHandlerKey,
} from './activitiesExt.js';

const SPECIAL_HANDLER_BY_ID: Record<string, SpecialActivityHandlerKey> = {
  ActivityFuShengRuoMeng: 'fsrm',
  ActivitySheJianMeiShi: 'sjms',
  FarmPartConversion: 'part_conv',
  FarmWuHuaMiXin: 'wuhuamixin',
  FarmYanLingChouKa: 'yanling_chouka',
  FarmMuGuang: 'muguang',
  PastureShouHuoShiGuang: 'shouhuo_shiguang',
};

export type ActivityDomain = 'farm' | 'ranch';
export type ActivityGroup = 'farm' | 'mine_app' | 'vip_weekly' | 'pasture';
export type ActivityRunStatus = 'idle' | 'claimed' | 'online' | 'inactive' | 'disabled' | 'error';

export interface ActivitySpec {
  id: string;
  name: string;
  domain: ActivityDomain;
  group: ActivityGroup;
  realm: 'nc' | 'mc' | 'ncf';
  queryPath: string;
  queryParams: Record<string, string | number>;
  claimPath?: string;
  claimParams?: Record<string, string | number>;
  extraClaimParams?: Array<Record<string, string | number>>;
  requiresLottery?: boolean;
  requiresExchange?: boolean;
  optionalExchange?: boolean;
  playerFields?: 'both' | 'version';
  mobileGift?: 'activityweekgift' | 'activitydzlh' | 'activityjrlbact';
  customHandler?: 'xingjubianliang' | 'mofachi_2245' | 'farm_month_signin' | 'pasture_month_signin' | 'xianhuang' | 'gold_daily';
}

export interface ActivityRuntimeRecord {
  lastRunAt: number;
  status: ActivityRunStatus;
  detail: string;
}

export interface ActivityItemView {
  id: string;
  name: string;
  domain: ActivityDomain;
  group: ActivityGroup;
  protocol: string;
  enabled: boolean;
  requiresLottery: boolean;
  requiresExchange: boolean;
  lastRunAt: number;
  status: ActivityRunStatus;
  detail: string;
}

export interface ActivitiesSnapshotView {
  ok: boolean;
  updatedAt: number;
  autoEnable: boolean;
  autoFarmEnable: boolean;
  autoRanchEnable: boolean;
  autoLottery: boolean;
  autoExchange: boolean;
  lastDayOnly: boolean;
  scheduleHours: string;
  lastFarmRunAt: number;
  lastRanchRunAt: number;
  farmTotal: number;
  farmEnabled: number;
  farmClaimed: number;
  ranchTotal: number;
  ranchEnabled: number;
  ranchClaimed: number;
  items: ActivityItemView[];
}

export interface ActivitySuiteResult {
  actions: number;
  summary: string;
  authExpired?: boolean;
  claimedNames: string[];
}

export function runSharkActivity(ctx: NativeModuleContext, id: string, rule: Record<string, unknown> = {}, pluginId = 'native') {
  pluginId = sharkPluginById(pluginId)?.dir ?? pluginId;
  if (pluginId === TOMATO_PLUGIN || isRingPluginId(pluginId)) {
    ctx = { ...ctx, activityQueryAttempts: declaredActivityQueryAttempts, activityPlayerClient: readActivityPlayerClient(ctx) };
  }
  if (isRingPluginId(pluginId) && ringSpecificIds.includes(id)) return runRingActivity(ctx, id, rule);
  if (pluginId !== 'native' && hasActivityProgram(id)) return runActivityProgram(ctx, id, rule, pluginId);
  let spec = ACTIVITY_CATALOG.find(item => item.id === id);
  if (spec?.playerFields && ctx.activityPlayerClient) {
    const client = spec.playerFields === 'both' ? ctx.activityPlayerClient : { version: ctx.activityPlayerClient.version };
    spec = { ...spec, queryParams: { ...spec.queryParams, ...client },
      claimParams: spec.claimParams && { ...spec.claimParams, ...client } };
  }
  if (isActivityReward(id)) {
    const collect = Boolean(id === 'AppFarmDaFuWeng' ? rule.app_farm_dafuweng_exchange : rule.farm_jingzuanmijing_exchange);
    return runActivityReward(ctx, id, collect, getState(ctx.qq).dailyRewardDays ??= new Map(), pluginId);
  }
  if (id === 'MineBaoShiChouJiang') return runGemLottery(ctx, rule, pluginId === TOMATO_PLUGIN);
  if (!spec) throw new Error(`找不到活动 ${id}`);
  if (id === 'Farm30Passport' || id === 'AppFarm30Passport') return runPassport(ctx, rule, pluginId, id);
  if (id === 'AppFarm30XinNianKuangGong') return runNewYearMiner(ctx, spec, pluginId,
    Boolean(rule.app_farm_xinniankuanggong_get), Boolean(rule.app_farm_xinniankuanggong_time_get));
  if (id === 'PastureJiuGongGe') return runPastureGrid(ctx, pluginId);
  if (id === 'AppFarm30FanLiGou' || id === 'Farm30ShouWeiJinJie') return runDailyActivityReward(ctx, spec, pluginId);
  if (id === 'Farm30ShouWeiJinJie2') return runGuardEvent(ctx, id, Boolean(rule.farm_showweijinjie2_exchange));
  if (id === 'Farm30ShouWeiJinJie3') return runGuardEvent(ctx, id, Boolean(rule.farm_showweijinjie3_exchange));
  if (id === 'Farm30MoTianLun') return runFerrisWheel(ctx, spec);
  if (id === 'PastureBingXueDiaoYu') return runSnowFishing(ctx, Boolean(rule.pasture_bingxuediaoyu_exchange));
  if (id === 'Farm30LaMeiXiang') return runFestivalActivity(ctx, id, Boolean(rule.farm_lameixiang_exchange));
  if (id === 'Farm30FangTianDeng') return runFestivalActivity(ctx, id, Boolean(rule.farm_fangtiandeng_exchange));
  if (id === 'Farm30FengShouHaoLi') return runFestivalActivity(ctx, id, Boolean(rule.farm_fengshouhaoli_exchange));
  if (id === 'Farm30FangYanHua') return runFestivalActivity(ctx, id, Boolean(rule.farm_fangyanhua_exchange));
  return executeSingleActivity(ctx, spec, false, pluginId);
}

interface AccountActivityState {
  dailyRewardDays?: Map<string, string>;
  farmSigninDay?: string;
  pastureSigninDay?: string;
  records: Map<string, ActivityRuntimeRecord>;
  lastFarmRunAt: number;
  lastRanchRunAt: number;
}

const accountStates = new Map<string, AccountActivityState>();

function getState(qq: string): AccountActivityState {
  let st = accountStates.get(qq);
  if (!st) {
    st = { records: new Map(), lastFarmRunAt: 0, lastRanchRunAt: 0 };
    accountStates.set(qq, st);
  }
  return st;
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

function formatReward(data: unknown): string {
  if (!data || typeof data !== 'object') return '';
  const d = data as Record<string, any>;
  if (Array.isArray(d.pkg) && d.pkg.length > 0) {
    return d.pkg
      .slice(0, 4)
      .map((p: any) => `${p.name || p.id || '道具'}x${p.num ?? 1}`)
      .join(', ');
  }
  if (typeof d.s === 'string' && d.s.trim()) return d.s.replace(/\s+/g, ' ').trim().slice(0, 60);
  if (typeof d.itemTip === 'string' && d.itemTip.trim()) return d.itemTip.trim().slice(0, 60);
  if (typeof d.direction === 'string' && d.direction.trim()) return d.direction.trim().slice(0, 60);
  return '';
}

function qe(
  id: string,
  name: string,
  domain: ActivityDomain,
  group: ActivityGroup,
  qAct: number,
  cAct: number,
  extra?: { extraActs?: number[]; requiresLottery?: boolean; requiresExchange?: boolean },
): ActivitySpec {
  return {
    id,
    name,
    domain,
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

/** 原生互动活动页使用的注册表。 */
export const ACTIVITY_CATALOG: ActivitySpec[] = [
  // ===== 一、农场 · VIP / 周常 / 补领 =====
  { id: 'AppFarm30XingJue', playerFields: 'both', name: '手农星爵VIP', domain: 'farm', group: 'vip_weekly', realm: 'nc', queryPath: 'cgi_farm_mobile_vip',
    queryParams: { act: 'minevip_index', appid: '353', platform: 14, version: 1 }, claimPath: 'cgi_farm_mobile_vip',
    claimParams: { act: 'minevip_get', appid: '353', platform: 14, version: 1 } },
  { id: 'AppFarmYueDuChongZhiFanLi', name: '星钻月度返利', domain: 'farm', group: 'vip_weekly', realm: 'nc', queryPath: 'cgi_farm_mobile_vip', queryParams: { act: 'monthcharge_index' }, claimPath: 'cgi_farm_mobile_vip', claimParams: { act: 'monthcharge_get' } },
  { id: 'AppFarm30ZhouLiBao', mobileGift: 'activityweekgift', name: '矿山周礼包', domain: 'farm', group: 'vip_weekly', realm: 'nc', queryPath: 'act_ios_weekshop', queryParams: { act: 'weekgift_index' }, claimPath: 'act_ios_weekshop', claimParams: { act: 'weekgift_get' } },
  { id: 'Farm30ZhouYiFanPai', playerFields: 'version', name: '周一翻牌', domain: 'farm', group: 'vip_weekly', realm: 'nc', queryPath: 'act_ios_monday', queryParams: { act: 'index', appid: '353', platform: 13, version: 1 } },
  { id: 'Farm30JiangLiBuLing', name: '奖励补领', domain: 'farm', group: 'vip_weekly', realm: 'nc', queryPath: 'cgi_farm_buling', queryParams: { act: 'index' }, claimPath: 'cgi_farm_buling', claimParams: { act: 'get' } },
  { id: 'Farm30BuyuBuLing', name: '捕鱼补领', domain: 'farm', group: 'vip_weekly', realm: 'nc', queryPath: 'cgi_farm_buling', queryParams: { act: 'fishIdx' }, claimPath: 'cgi_farm_buling', claimParams: { act: 'getGift' } },
  { id: 'Farm30YellowGift', name: '农场黄钻日礼', domain: 'farm', group: 'vip_weekly', realm: 'ncf', queryPath: 'cgi_farm_getpackage', queryParams: { pays: '0' } },
  qe('Farm30VipDayGift', '农场VIP日礼', 'farm', 'vip_weekly', 2273001, 2273002),
  qe('Farm30VipGift', '农场VIP积分礼', 'farm', 'vip_weekly', 2154001, 2154002),
  { id: 'Farm30JingZuanYueKa', playerFields: 'both', name: '晶钻月卡', domain: 'farm', group: 'vip_weekly', realm: 'nc',
    queryPath: 'query', queryParams: { act: '2085001', appid: '353', platform: 14, version: 1 },
    claimPath: 'exchange', claimParams: { act: '2085002', id: 2, appid: '353', platform: 14, version: 1 } },

  // ===== 二、农场 · 矿山 / 应用端活动 =====
  { id: 'Farm30LaMeiXiang', name: '农场元旦腊梅香', domain: 'farm', group: 'farm', realm: 'nc', queryPath: 'query',
    queryParams: { act: '2026001' }, optionalExchange: true },
  qe('AppFarm14QianDao', '十四日签到', 'farm', 'mine_app', 2319001, 2319002),
  qe('AppFarmBoJinMine', '隐秘铂金矿洞', 'farm', 'mine_app', 2423001, 2423002, { extraActs: [2423003] }),
  qe('AppFarmGoldVeinRank', '黄金矿脉排行礼', 'farm', 'mine_app', 2410001, 2410002),
  { id: 'AppFarm30FanLiGou', playerFields: 'both', name: '矿山返利购', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_allmoneyback',
    queryParams: { act: 'index', appid: '353', platform: 14, version: 1 }, claimPath: 'act_ios_allmoneyback',
    claimParams: { act: 'signin', appid: '353', platform: 14, version: 1 } },
  { id: 'AppFarm30JingJiChangGift', mobileGift: 'activityjrlbact', name: '竞技场礼包', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_121', queryParams: { act: 'index' }, claimPath: 'act_ios_121', claimParams: { act: 'get' }, extraClaimParams: [{ act: 'comget' }] },
  { id: 'AppFarm30KuangGongHeCheng', name: '矿工合成签到', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_aersi', queryParams: { act: 'index' }, claimPath: 'act_ios_aersi', claimParams: { act: 'sign' }, extraClaimParams: [{ act: 'getlogingift' }] },
  { id: 'AppFarm30LiBaoTeMai', name: '礼包特卖', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_50', queryParams: { act: 'index' } },
  { id: 'AppFarm30Passport', name: '矿山通行证', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_passport', queryParams: { act: 'index' }, claimPath: 'act_ios_passport', claimParams: { act: 'ex' } },
  { id: 'AppFarm30QiRiQiYuanLi', playerFields: 'both', name: '七日祈愿礼', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'cgi_common_activity',
    queryParams: { act: 'day7Login_index', appid: '353', platform: 14, version: 1 }, claimPath: 'cgi_common_activity',
    claimParams: { act: 'day7Login_draw', id: 0, appid: '353', platform: 14, version: 1 } },
  { id: 'AppFarm30UpdateGift', mobileGift: 'activitydzlh', name: '更新礼包', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_12', queryParams: { act: 'index' }, claimPath: 'act_ios_12', claimParams: { act: 'get' }, extraClaimParams: [{ act: 'comget' }] },
  { id: 'AppFarm30XinNianKuangGong', name: '新年矿工', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_babytiger', queryParams: { act: 'index' }, claimPath: 'act_ios_babytiger', claimParams: { act: 'light' }, extraClaimParams: [{ act: 'exchange' }] },
  { id: 'AppFarm30XingKongQiYuan', name: '星空祈愿', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'xkqy_index' }, claimPath: 'cgi_common_activity', claimParams: { act: 'xkqy_drawtask' }, extraClaimParams: [{ act: 'xkqy_ex' }] },
  { id: 'AppFarmDaFuWeng', name: '矿山大富翁', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'dfw_index' }, claimPath: 'cgi_common_activity', claimParams: { act: 'dfw_play' }, requiresLottery: true },
  { id: 'AppFarmNewYear', playerFields: 'both', name: '新年的一封信', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'nylitter_index', appid: '353', platform: 14, version: 1 }, claimPath: 'cgi_common_activity', claimParams: { act: 'nylitter_reward', appid: '353', platform: 14, version: 1 } },
  { id: 'AppFarmXiaoFeiXIngZuanLi', name: '消费星钻礼', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_paygift', queryParams: { act: 'index' }, claimPath: 'act_ios_paygift', claimParams: { act: 'get' } },
  { id: 'MineCaiBi', name: '幸运彩币', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_xyb', queryParams: { act: 'index' }, claimPath: 'act_ios_xyb', claimParams: { act: 'ex' }, requiresExchange: true },
  { id: 'MineKaoGuShiDai', name: '考古时代', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_kgsd', queryParams: { act: 'index' }, claimPath: 'act_ios_kgsd', claimParams: { act: 'ex' }, requiresExchange: true },
  { id: 'MineTangGuo', name: '矿工糖果', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_kgtg', queryParams: { act: 'index' }, claimPath: 'act_ios_kgtg', claimParams: { act: 'ex' }, requiresExchange: true },
  { id: 'MineBaoShiChouJiang', name: '宝石抽奖', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'act_ios_bs', queryParams: { act: 'index' }, claimPath: 'act_ios_bs', claimParams: { act: 'rand' }, requiresLottery: true },
  { id: 'MineActivitymineunearth', name: '矿山挖掘分享', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'ckdhb_index' }, claimPath: 'cgi_common_activity', claimParams: { act: 'ckdhb_share' } },

  // ===== 三、农场 · 限时与常驻活动（含 活动[戒] 增量 2 项） =====
  { id: 'Farm30MonthSignin', name: '农场月签到', domain: 'farm', group: 'farm', realm: 'nc', queryPath: 'cgi_farm_month_signin_home', queryParams: {}, claimPath: 'cgi_farm_month_signin_day', claimParams: {}, customHandler: 'farm_month_signin' },
  { id: 'Farm30MoTianLun', playerFields: 'version', name: '摩天轮转盘', domain: 'farm', group: 'farm', realm: 'nc',
    queryPath: 'cgi_farm_ios_zhuanpan_index', queryParams: { appid: '353', platform: 13, version: 1 },
    claimPath: 'cgi_farm_ios_zhuanpan_gift', claimParams: { appid: '353', platform: 13, version: 1 }, requiresLottery: true },
  { id: 'FarmFriend', name: '农场好友日礼', domain: 'farm', group: 'farm', realm: 'nc', queryPath: 'cgi_farm_friend', queryParams: { act: 'fcbindex' }, claimPath: 'cgi_farm_friend', claimParams: { act: 'fcbdaygift' }, extraClaimParams: [{ act: 'fcbscoregift' }] },
  { id: 'ActivitySheJianMeiShi', name: '舌尖美食', domain: 'farm', group: 'farm', realm: 'nc', queryPath: 'act_ios_tt', queryParams: { act: 'index' }, claimPath: 'act_ios_tt', claimParams: { act: 'get' }, extraClaimParams: [{ act: 'harvest' }] },
  { id: 'FarmPartConversion', name: '农场碎片兑换', domain: 'farm', group: 'farm', realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'ckdhb_exindex' }, claimPath: 'cgi_common_activity', claimParams: { act: 'ckdhb_ex' }, requiresExchange: true },
  { id: 'Farm30XingJuBianLiang', name: '星聚汴梁/农神灵韵', domain: 'farm', group: 'farm', realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'ncslqy_index', platform: 14 }, customHandler: 'xingjubianliang' },
  { id: 'FarmMoFaChi', name: '魔法池周期任务(2245)', domain: 'farm', group: 'farm', realm: 'nc', queryPath: 'query', queryParams: { act: 2245001, appid: 353 }, customHandler: 'mofachi_2245' },
  qe('ActivityFuShengRuoMeng', '浮生若梦', 'farm', 'farm', 2211001, 2211002),
  qe('ActivityYuYueLongMen', '鱼跃龙门', 'farm', 'farm', 2231001, 2231002),
  qe('Farm30BuChangGift', '全民礼包一', 'farm', 'farm', 2040001, 2040002),
  qe('Farm30BuChangGift2', '全民礼包二', 'farm', 'farm', 2214001, 2214002),
  qe('Farm30DengJiLiBao', '等级礼包', 'farm', 'farm', 2254001, 2254002),
  { id: 'Farm30FangTianDeng', name: '农场放天灯', domain: 'farm', group: 'farm', realm: 'nc', queryPath: 'query',
    queryParams: { act: '2026001' }, optionalExchange: true },
  { id: 'Farm30FangYanHua', name: '农场放烟花', domain: 'farm', group: 'farm', realm: 'nc', queryPath: 'query',
    queryParams: { act: '2028001' }, optionalExchange: true },
  { id: 'Farm30FengShouHaoLi', name: '农场丰收好礼', domain: 'farm', group: 'farm', realm: 'nc', queryPath: 'query',
    queryParams: { act: '2103001' }, optionalExchange: true },
  qe('Farm30HuanLeFuDai', '欢乐福袋', 'farm', 'farm', 2083001, 2083002, { extraActs: [2083003] }),
  qe('Farm30HuoYueLiBao', '农场活跃礼包', 'farm', 'farm', 2221001, 2221002),
  qe('Farm30Passport', '农场通行证', 'farm', 'farm', 2197001, 2197002),
  qe('Farm30ShenBingXianShi', '神兵现世', 'farm', 'farm', 2153001, 2153002, { extraActs: [2153003] }),
  qe('Farm30ShenHaiZhuanZhuanLe', '深海转转乐', 'farm', 'farm', 1121001, 1121002, { requiresLottery: true }),
  { ...qe('Farm30ShouWeiJinJie', '守卫进阶1', 'farm', 'farm', 2101001, 2101010), customHandler: 'gold_daily' },
  qe('Farm30ShouWeiJinJie2', '守卫进阶2', 'farm', 'farm', 2041001, 2041002),
  qe('Farm30ShouWeiJinJie3', '守卫进阶3', 'farm', 'farm', 2256001, 2256004),
  qe('Farm30ShouWeiPeiYang', '守卫培养', 'farm', 'farm', 2243001, 2243002, { extraActs: [2243003] }),
  qe('Farm30TanSuoTaoHuaYuan', '探索桃花源', 'farm', 'farm', 2098001, 2098002),
  qe('Farm30TongNianJiYi', '童年记忆', 'farm', 'farm', 2036001, 2036002),
  qe('Farm30WeiDuanGift', '农场微端礼', 'farm', 'farm', 2235001, 2235002),
  { ...qe('Farm30XianHuangDianJiang', '仙皇点将', 'farm', 'farm', 2054001, 2054002,
    { extraActs: [2054003] }), customHandler: 'xianhuang' },
  qe('Farm30XinCunHongBao', '农场新春红包', 'farm', 'farm', 2228001, 2228003, { extraActs: [2228004] }),
  qe('Farm30XinXiangShiCheng', '心想事成', 'farm', 'farm', 2294001, 2294002),
  qe('Farm30YueDuLiBao', '农场月度礼包', 'farm', 'farm', 2241001, 2241002),
  qe('Farm30ZhaoCaiMao', '招财猫', 'farm', 'farm', 2109001, 2109002),
  qe('Farm7QianDao', '7日签到', 'farm', 'farm', 2318001, 2318002),
  { id: 'FarmBackGift', name: '感恩回馈', domain: 'farm', group: 'farm', realm: 'nc', queryPath: 'query', queryParams: { act: '2292001' }, claimPath: 'exchange', claimParams: { act: '2292002' } },
  { id: 'AppFarmJingDing', playerFields: 'both', name: '矿山金鼎精气大爆发', domain: 'farm', group: 'mine_app', realm: 'nc', queryPath: 'cgi_ios_mine', queryParams: { act: 'index', appid: '353', platform: 14, version: 1 } },
  qe('FarmJingZuanMiJing', '晶钻秘境', 'farm', 'farm', 2403001, 2403002),
  qe('FarmLingShi', '灵石福利', 'farm', 'farm', 2237001, 2237002),
  qe('FarmMuGuang', '沐光系列', 'farm', 'farm', 2404001, 2404002, { extraActs: [2405002, 2406002, 2407002] }),
  qe('FarmSpring', '农场春节礼', 'farm', 'farm', 2293001, 2293002),
  qe('FarmWuHuaMiXin', '物华秘辛', 'farm', 'farm', 2401001, 2401002, { extraActs: [2401003] }),
  qe('FarmYanLingChouKa', '言灵抽卡礼', 'farm', 'farm', 2314001, 2314002, { extraActs: [2315002, 2316002, 2400002] }),
  qe('FarmYanLingSign', '言灵签到', 'farm', 'farm', 2416001, 2416002, { extraActs: [2416003] }),

  // ===== 四、牧场 · VIP / 黄钻 / 月卡 / 积分 =====
  { id: 'PastureYellowGift', name: '牧场黄钻日礼', domain: 'ranch', group: 'vip_weekly', realm: 'mc', queryPath: 'cgi_accept_gift', queryParams: {} },
  { id: 'PastureVipDayGift', name: '牧场VIP日礼', domain: 'ranch', group: 'vip_weekly', realm: 'mc', queryPath: 'cgi_pasture_vip', queryParams: { act: 'index' }, claimPath: 'cgi_pasture_vip', claimParams: { act: 'daygift' }, extraClaimParams: [{ act: 'get' }] },
  { id: 'PastureVipGift', name: '牧场VIP积分礼', domain: 'ranch', group: 'vip_weekly', realm: 'mc', queryPath: 'cgi_pasture_vip_score', queryParams: { act: 'index' }, claimPath: 'cgi_pasture_vip_score', claimParams: { act: 'get' } },
  qe('PastureVipScoreAct', '牧场VIP积分活动', 'ranch', 'vip_weekly', 2157001, 2157002),
  qe('PastureYueKa', '牧场月卡', 'ranch', 'vip_weekly', 2210001, 2210002),

  // ===== 五、牧场 · 限时与常驻活动 =====
  { id: 'PastureJiuGongGe', name: '牧场九宫格', domain: 'ranch', group: 'pasture', realm: 'mc', queryPath: 'cgi_pasture_login_click', queryParams: {}, claimPath: 'cgi_pasture_signin_new', claimParams: {} },
  { id: 'PastureMonthSignin', name: '牧场月签到', domain: 'ranch', group: 'pasture', realm: 'nc', queryPath: 'cgi_pasture_month_signin_home', queryParams: {}, claimPath: 'cgi_pasture_month_signin_day', claimParams: {}, customHandler: 'pasture_month_signin' },
  { id: 'PastureQuanEFanLi', name: '牧场全额返利签到', domain: 'ranch', group: 'pasture', realm: 'mc', queryPath: 'cgi_common_activity', queryParams: { act: 'qeflg_signin' } },
  { id: 'PastureJingLingBaoKu', name: '精灵宝库/奇幻', domain: 'ranch', group: 'pasture', realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity',
    queryParams: { act: 'a22index' }, claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a22draw', type: 1, opt: 1 },
    extraClaimParams: [{ act: 'a17draw', type: 1, opt: 1 }] },
  { id: 'PastureJingLingQiYu', name: '精灵奇遇', domain: 'ranch', group: 'pasture', realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a20index' }, claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a20drawtask' }, extraClaimParams: [{ act: 'a20draw' }] },
  { id: 'PastureLianHuan', name: '牧场联欢', domain: 'ranch', group: 'pasture', realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a15index' }, claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a15drawtask' }, extraClaimParams: [{ act: 'a15drawcum' }] },
  { id: 'PastureShouHuoShiGuang', name: '收获时光', domain: 'ranch', group: 'pasture', realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a16index' }, claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a16task' }, extraClaimParams: [{ act: 'a16draw' }] },
  { id: 'PastureSpringFestival', name: '牧场新春', domain: 'ranch', group: 'pasture', realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a25index' }, claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a25task' } },
  { id: 'PastureSuperRaceWeek', name: '超级竞速周', domain: 'ranch', group: 'pasture', realm: 'mc', queryPath: 'cgi_pasture_kingdoms_activity', queryParams: { act: 'a28index' }, claimPath: 'cgi_pasture_kingdoms_activity', claimParams: { act: 'a28task' } },
  { id: 'PastureTianZiWeiLie', name: '天子围猎', domain: 'ranch', group: 'pasture', realm: 'nc', queryPath: 'cgi_common_activity', queryParams: { act: 'dfwmc_index' }, claimPath: 'cgi_common_activity', claimParams: { act: 'dfwmc_play' }, requiresLottery: true },
  { id: 'PastureYuLinLingZhu', name: '御灵领主日礼', domain: 'ranch', group: 'pasture', realm: 'mc', queryPath: 'cgi_pasture_sprite_garden', queryParams: { act: 'mod_vip', opt: 1 }, claimPath: 'cgi_pasture_sprite_garden', claimParams: { act: 'mod_vip', opt: 2 } },
  qe('PastureBaoHuHuanJing', '保护环境', 'ranch', 'pasture', 2094001, 2094002),
  { id: 'PastureBingXueDiaoYu', name: '牧场冰雪钓鱼', domain: 'ranch', group: 'pasture', realm: 'nc', queryPath: 'query',
    queryParams: { act: '2186001' }, optionalExchange: true },
  qe('PastureBuChangGift', '牧场全民礼', 'ranch', 'pasture', 2206001, 2206002),
  qe('PastureChristmasLuckGift', '圣诞幸运礼', 'ranch', 'pasture', 2080001, 2080002),
  qe('PastureHuaLingMiJing', '花灵秘境', 'ranch', 'pasture', 3002001, 3002002),
  qe('PastureHuanLeBiaoYanJi', '欢乐表演季', 'ranch', 'pasture', 2195001, 2195002),
  qe('PastureHuoYueLiBao', '牧场活跃礼', 'ranch', 'pasture', 2222001, 2222002),
  qe('PastureJingLingMiBao', '精灵秘宝', 'ranch', 'pasture', 1167001, 1167002),
  qe('PastureJuBaoPeng', '聚宝盆', 'ranch', 'pasture', 2310001, 2310002),
  qe('PastureKouQinDeMoLi', '口琴的魔力', 'ranch', 'pasture', 2045001, 2045002),
  qe('PastureKuangHuanLi', '牧场狂欢礼', 'ranch', 'pasture', 2151001, 2151002),
  qe('PastureQiaoGuanZi', '敲罐子', 'ranch', 'pasture', 2219001, 2219002),
  qe('PastureQinLaoMuChangZhu', '勤劳牧场主', 'ranch', 'pasture', 2191001, 2191003),
  qe('PastureShenMiDeTaoGuan', '神秘的陶罐', 'ranch', 'pasture', 2138001, 2138002),
  qe('PastureVIPXingYunLi', '牧场VIP幸运礼', 'ranch', 'pasture', 2168001, 2168002),
  qe('PastureWeiDuanGift', '牧场微端礼', 'ranch', 'pasture', 2152001, 2152002),
  qe('PastureXinCunHongBao', '牧场新春红包', 'ranch', 'pasture', 2230001, 2230003, { extraActs: [2230004] }),
  qe('PastureXingYunXiaoHaiXing', '幸运小海星', 'ranch', 'pasture', 2089001, 2089002),
  qe('PastureXingZuoXingYunZhu', '星座幸运珠', 'ranch', 'pasture', 2068001, 2068002),
  qe('PastureYouYuanXunBao', '游园寻宝', 'ranch', 'pasture', 2164001, 2164002),
  qe('PastureZhouNianQingDian', '周年庆典', 'ranch', 'pasture', 2238001, 2238002),
];

function buildProtocolLabel(spec: ActivitySpec): string {
  const act = spec.queryParams.act !== undefined ? `?act=${spec.queryParams.act}` : '';
  return `{!${spec.realm}}${spec.queryPath}${act}`;
}

/** 构造「互动活动」独立页面所需的全量实时快照 */
export function getActivitiesSnapshot(ctx: NativeModuleContext): ActivitiesSnapshotView {
  const st = getState(ctx.qq);
  const disabledSet = new Set(ctx.farm.activityDisabledIds ?? []);
  const items: ActivityItemView[] = ACTIVITY_CATALOG.map((spec) => {
    const enabled = !disabledSet.has(spec.id) && (spec.id !== 'AppFarmJingDing' || Boolean(ctx.farm.actMineJingding));
    const rec = st.records.get(spec.id);
    return {
      id: spec.id,
      name: spec.name,
      domain: spec.domain,
      group: spec.group,
      protocol: buildProtocolLabel(spec),
      enabled,
      requiresLottery: Boolean(spec.requiresLottery),
      requiresExchange: Boolean(spec.requiresExchange || spec.optionalExchange),
      lastRunAt: rec?.lastRunAt ?? 0,
      status: !enabled ? 'disabled' : (rec?.status ?? 'idle'),
      detail: !enabled ? '已关闭' : (rec?.detail ?? '待自动巡检'),
    };
  });

  const farmItems = items.filter((i) => i.domain === 'farm');
  const ranchItems = items.filter((i) => i.domain === 'ranch');

  return {
    ok: true,
    updatedAt: Date.now(),
    autoEnable: ctx.farm.activityAutoEnable,
    autoFarmEnable: ctx.farm.activityFarmEnable,
    autoRanchEnable: ctx.farm.activityRanchEnable,
    autoLottery: ctx.farm.activityAutoLottery,
    autoExchange: ctx.farm.activityAutoExchange,
    lastDayOnly: ctx.farm.activityLastDayOnly,
    scheduleHours: ctx.farm.activityScheduleHours,
    lastFarmRunAt: st.lastFarmRunAt,
    lastRanchRunAt: st.lastRanchRunAt,
    farmTotal: farmItems.length,
    farmEnabled: farmItems.filter((i) => i.enabled).length,
    farmClaimed: farmItems.filter((i) => i.status === 'claimed').length,
    ranchTotal: ranchItems.length,
    ranchEnabled: ranchItems.filter((i) => i.enabled).length,
    ranchClaimed: ranchItems.filter((i) => i.status === 'claimed').length,
    items,
  };
}

const INACTIVE_CACHE_MS = 6 * 3600 * 1000;
const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));

async function runXianhuangActivity(ctx: NativeModuleContext) {
  const catalog = ctx.magicPoolRewards?.summon;
  const now = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  let actions = 0;
  let authExpired = false;
  let cooldown = false;
  let stopped: string | undefined;
  const rewards: string[] = [];
  const result = (status: ActivityRunStatus, detail: string) => ({
    actions, claimed: actions > 0, authExpired, cooldown, status, detail: [...rewards, detail].filter(Boolean).join(' / '),
  });
  if (!catalog || now < catalog.start || now > catalog.end) return result('inactive', '本期未开放');

  const request = async (path: 'query' | 'exchange', fields: Record<string, number>) => {
    if (stopped || !(ctx.magicRewardsActive?.() ?? true)) return;
    const reply = await ctx.cgi.callShark('nc', path, fields);
    authExpired = Boolean(reply.authExpired);
    cooldown = Boolean(reply.banUntil || reply.freqCooldownUntil);
    if (authExpired || cooldown || !(ctx.magicRewardsActive?.() ?? true)) {
      stopped = authExpired ? '登录态失效' : cooldown ? '当前请求冷却中' : '工作状态已改变';
      return;
    }
    const code = integer((reply.data as Record<string, unknown> | null)?.ecode);
    const data = experienceReply(reply);
    if (code !== 0 || !data) {
      stopped = code === undefined || isRetryableError(reply.data) || code === 0
        ? '请求结果待确认' : '服务器拒绝了本次操作';
      return;
    }
    if (path === 'exchange') {
      actions++;
      const reward = formatReward(data);
      if (reward) rewards.push(reward);
    }
    return data;
  };

  const home = await request('query', { act: 2054001 });
  if (!home) return result('error', stopped ?? '查询未执行');
  if (ctx.farm.activityAutoLottery && ctx.farm.actXianhuangBet) {
    const key = Object.keys(home).find((key) => key.startsWith('vt') && !key.startsWith('vt1') && (integer(home[key]) ?? 0) > 0);
    let count = key ? integer(home[key]) ?? 0 : 0;
    for (let i = 0; key && count > 0 && i < 100; i++) {
      const drawn = await request('exchange', { act: 2054002, ci: 1 });
      if (!drawn) break;
      count = (integer(drawn[key]) || count - 1);
      home.vt1868 = drawn.vt1868;
      home.vt1869 = drawn.vt1869;
    }
  }

  const hour = new Date((now + 28_800) * 1000).getUTCHours();
  if (!stopped && ctx.farm.activityAutoExchange && ctx.farm.actXianhuangExchange
    && hour >= 20 && experienceDay(now) === experienceDay(catalog.end)) {
    for (let i = 0; i < 100; i++) {
      let selected: (typeof catalog.gifts)[number] | undefined;
      for (const gift of catalog.gifts) {
        const balance = integer(gift.id <= 3 ? home.vt1868 : home.vt1869);
        const used = integer(home[`l_limit${gift.id}`]);
        if (balance === undefined || balance < gift.price || (gift.limit !== undefined && (used ?? Infinity) >= gift.limit)) continue;
        if (!selected || (gift.priority !== undefined && selected.priority !== undefined && gift.priority > selected.priority)) selected = gift;
      }
      if (!selected) break;
      const redeemed = await request('exchange', { act: 2054003, id: selected.id });
      if (!redeemed) break;
      home.vt1868 = redeemed.vt1868;
      home.vt1869 = redeemed.vt1869;
      if (selected.limit !== undefined) {
        const key = `l_limit${selected.id}`;
        home[key] = integer(redeemed[key]) ?? ((integer(home[key]) ?? 0) + 1);
      }
    }
  }
  return result(stopped ? 'error' : actions ? 'claimed' : 'online', stopped ?? (actions ? '仙皇点将操作完成' : '当前无可执行操作'));
}

function dailyActivityMarker(ctx: NativeModuleContext, plugin: string, key: string, value: string | number | boolean = 1) {
  const clock = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  if (plugin !== 'native') {
    const cache = activityCache(ctx.cgi, ctx.qq, ctx.uId, plugin, clock);
    return { has: () => Boolean(cache.get(key)), mark: () => cache.set(key, value, 'tomorrow') };
  }
  const days = getState(ctx.qq).dailyRewardDays ??= new Map<string, string>();
  return { has: () => days.get(key) === experienceDay(clock()), mark: () => { days.set(key, experienceDay(clock())); } };
}

async function runPassport(ctx: NativeModuleContext, rule: Record<string, unknown>, pluginId: string, id: 'Farm30Passport' | 'AppFarm30Passport') {
  const mine = id === 'AppFarm30Passport';
  const prefix = mine ? 'app_farm_passport_' : 'farm_passport_';
  const marker = dailyActivityMarker(ctx, pluginId, 'farm_passport_today');
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false) =>
    ({ actions: Number(status === 'claimed'), claimed: status === 'claimed', status, detail, authExpired, cooldown });
  if (!['normal', 'master', 'normal_final', 'master_final'].some(part => rule[prefix + part])) {
    return result('disabled', '通行证领奖开关均已关闭');
  }
  if (mine) {
    const window = ctx.magicPoolRewards?.mobileGiftWindows?.activityminebattlepass;
    const now = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
    if (!window || now < window.start || now > window.end) return result('inactive', '矿山通行证未开放');
  } else if (marker.has()) return result('online', '今日通行证已处理');
  const request = async (path: string, fields: Record<string, number | string>) => {
    await sleep(2000);
    return mine ? ctx.cgi.callShark('nc', 'act_ios_passport', { ...fields, appid: '353', ...specialActivityClient(ctx) }, path === 'query' ? ctx.activityQueryAttempts : 1)
      : ctx.cgi.callShark('nc', path, fields, path === 'query' ? ctx.activityQueryAttempts : 1);
  };
  const stop = (reply: Awaited<ReturnType<typeof request>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.banUntil || reply.freqCooldownUntil) return result('idle', '请求冷却中', false, true);
  };
  const home = await request('query', { act: mine ? 'index' : '2197001' });
  const homeStop = stop(home);
  if (homeStop) return homeStop;
  const data = home.data as Record<string, unknown> | null;
  if (!mine && data?.ecode == -10) return result('inactive', '通行证未开放');
  if (data?.ecode != 0) return result('error', '读取通行证失败');
  const add = (a: unknown, b: unknown) => typeof a === 'string' || typeof b === 'string' ? String(a) + String(b) : Number(a) + Number(b);
  let experience = add(data.l_old_jy, data.l_new_jy);
  if (!mine && Number(experience) % 600 === 0) experience = add(experience, 1);
  const level = Math.ceil(Number(experience) / 600);
  // 原入口直接返回首个异步领奖函数的 Promise，有奖励时本轮只领一档。
  let fields: Record<string, number | string> | undefined;
  for (const type of [1, 2]) {
    const master = type === 2;
    if (master ? !rule[prefix + 'master'] || !data.v_master : !rule[prefix + 'normal']) continue;
    const mask = Number(master ? data.l_draw_master : data.l_draw_normal);
    for (let id = 1; id <= 10 && id <= level; id++) {
      const unclaimed = mine ? Math.floor(mask / 10 ** (id - 1)) % 10 === 0 : (mask & (1 << (id - 1))) === 0;
      if (unclaimed) { fields = { act: mine ? 'ex' : '2197002', type, id }; break; }
    }
    if (fields) break;
  }
  if (!fields && level >= 10) {
    if (rule[prefix + 'normal_final'] && !(Number(data.l_draw_day) & 1)) fields = { act: mine ? 'exd' : '2197004' };
    else if (rule[prefix + 'master_final'] && data.v_master && !(Number(data.l_draw_final) & 1)) fields = { act: mine ? 'exf' : '2197003' };
  }
  if (!fields) {
    if (!mine) marker.mark();
    return result('online', '本轮无可领取通行证奖励');
  }
  const claim = await request('exchange', fields);
  const claimStop = stop(claim);
  if (claimStop) return claimStop;
  if ((claim.data as Record<string, unknown> | null)?.ecode != 0) return result('error', '通行证领取失败');
  return result('claimed', formatReward(claim.data) || '已领取通行证奖励');
}

function hasYellowDiamond(data: unknown) {
  const user = (data as { user?: { yellowlevel?: unknown; yellowstatus?: unknown } } | null)?.user;
  return Number(user?.yellowlevel) > 0 && Number(user?.yellowstatus) === 2;
}

async function runPastureGrid(ctx: NativeModuleContext, pluginId: string) {
  const marker = dailyActivityMarker(ctx, pluginId, 'pasture_jiugongge_signin_today', '1');
  let actions = 0;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false) =>
    ({ actions, claimed: actions > 0, status, detail, authExpired, cooldown });
  if (marker.has()) return result('online', '今日九宫格已处理');
  const request = async (path: string, data: Record<string, string | number>) => {
    await sleep(2000);
    return ctx.cgi.callShark('mc', path, data, path === 'cgi_pasture_login_click' ? ctx.activityQueryAttempts : 1);
  };
  const stop = (reply: Awaited<ReturnType<typeof request>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.freqCooldownUntil || reply.banUntil) return result('idle', '请求冷却中', false, true);
  };
  const home = await request('cgi_pasture_login_click', {});
  const homeStop = stop(home);
  if (homeStop) return homeStop;
  const data = home.data as { ecode?: unknown; sign_num?: unknown; bonus?: unknown; days: number | string } | null;
  if (data?.ecode != 0) return result('error', '读取九宫格失败');
  if (data.bonus) {
    const gift = await request('cgi_pasture_signin_new', { v: '0', flag: '1', days: data.days });
    const giftStop = stop(gift);
    if (giftStop) return giftStop;
    if ((gift.data as Record<string, unknown> | null)?.ecode == 0) actions++;
  }
  for (let count = Number(data.sign_num); count < 2; count++) {
    if (count === 1) {
      const vip = await ctx.cgi.callShark('nc', 'cgi_farm_index', { act: 'run' }, ctx.activityQueryAttempts);
      const vipStop = stop(vip);
      if (vipStop) return vipStop;
      if (!hasYellowDiamond(vip.data)) break;
    }
    const sign = await request('cgi_pasture_signin_new', { flag: '2', v: '0', pid: count === 1 ? 48 : 0, yellow: Number(count === 1) });
    const signStop = stop(sign);
    if (signStop) return signStop;
    const code = (sign.data as Record<string, unknown> | null)?.ecode;
    if (code != 0) {
      if (code == -50080) marker.mark();
      return result('error', '九宫格签到失败');
    }
    actions++;
  }
  marker.mark();
  return result(actions ? 'claimed' : 'online', '今日九宫格已处理');
}

async function runPastureTreasury(ctx: NativeModuleContext, spec: ActivitySpec) {
  const rewards: string[] = [];
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false) =>
    ({ status, actions: rewards.length, claimed: rewards.length > 0, detail: [...rewards, detail].filter(Boolean).join(' / '), authExpired, cooldown });
  const request = async (fields: Record<string, string | number>) => {
    await sleep(2000);
    return ctx.cgi.callShark(spec.realm, spec.queryPath, fields, fields.act === 'a22index' || fields.act === 'a17index' ? ctx.activityQueryAttempts : 1);
  };
  const stop = (reply: Awaited<ReturnType<typeof request>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.banUntil || reply.freqCooldownUntil) return result('idle', '请求冷却中', false, true);
    if ((reply.data as Record<string, unknown> | null)?.ecode != 0) return result('error', reply.message || '精灵宝库请求失败');
  };
  for (const prefix of ['a22', 'a17']) {
    const home = await request({ act: prefix + 'index' });
    const homeStop = stop(home);
    if (homeStop) return homeStop;
    if ((home.data as Record<string, unknown>).free) continue;
    const draw = await request({ act: prefix + 'draw', type: 1, opt: 1 });
    const drawStop = stop(draw);
    if (drawStop) return drawStop;
    rewards.push('免费抽取一次奇幻商店获得奖励，获得[' + (draw.data as Record<string, unknown>).s + ']');
  }
  return result(rewards.length ? 'claimed' : 'online', rewards.length ? '' : '本轮无免费抽取');
}

async function runPastureMonthlyCard(ctx: NativeModuleContext) {
  let actions = 0;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false) =>
    ({ status, detail, actions, claimed: actions > 0, authExpired, cooldown });
  const request = async (path: string, fields: Record<string, string | number>) => {
    await sleep(2000);
    return ctx.cgi.callShark('nc', path, fields, path === 'query' ? ctx.activityQueryAttempts : 1);
  };
  const check = (reply: Awaited<ReturnType<typeof request>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.banUntil || reply.freqCooldownUntil) return result('idle', '当前请求冷却中', false, true);
    if ((reply.data as Record<string, unknown> | null)?.ecode != 0) return result('error', '表演体力月卡请求失败');
  };
  const home = await request('query', { act: '2210001' });
  const error = check(home);
  if (error) return error;
  const data = home.data as Record<string, unknown>;
  const rewards = [];
  for (const [index, tier] of ['l', 'h'].entries()) {
    if (!(Number(data['l_' + tier + 'days']) > 0) || data['l_' + tier + 'limit'] != 0) continue;
    const claim = await request('exchange', { act: '2210002', type: index + 1 });
    const interrupted = check(claim);
    if (interrupted) return interrupted;
    actions++;
    rewards.push(formatReward(claim.data) || (index === 0 ? '普通月卡' : '高级月卡'));
  }
  return result(actions ? 'claimed' : 'online', rewards.join('、') || '本轮无可领取月卡');
}

async function runPastureVipDayGift(ctx: NativeModuleContext, plugin: string) {
  let actions = 0;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false) =>
    ({ status, detail, actions, claimed: actions > 0, authExpired, cooldown });
  const request = async (act: string) => {
    await sleep(2000);
    return ctx.cgi.callShark('mc', 'cgi_pasture_vip', { act }, act === 'index' ? ctx.activityQueryAttempts : 1);
  };
  const stop = (reply: Awaited<ReturnType<typeof request>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.banUntil || reply.freqCooldownUntil) return result('idle', '活动请求冷却中', false, true);
  };
  const home = await request('index');
  const homeStop = stop(home);
  if (homeStop) return homeStop;
  const data = home.data as Record<string, unknown> | null;
  if (!data || data.ecode != 0) return result('error', '查询牧场 VIP 日礼失败');
  if (!data.daygift_num) {
    const daily = await request('daygift');
    const interrupted = stop(daily);
    if (interrupted) return interrupted;
    if ((daily.data as Record<string, unknown> | null)?.ecode == 0) actions++;
  }
  const marker = dailyActivityMarker(ctx, plugin, 'pasture_vipGiftMCActivity_today', true);
  if (data.vip_s == 1 && !marker.has()) {
    const privilege = await request('get');
    const interrupted = stop(privilege);
    if (interrupted) return interrupted;
    if ((privilege.data as Record<string, unknown> | null)?.ecode == 0) actions++;
    marker.mark();
  }
  return result(actions ? 'claimed' : 'online', actions ? '领取牧场 VIP 礼包 ' + actions + ' 份' : '牧场 VIP 日礼已检查');
}

async function runSigninOrGift(ctx: NativeModuleContext, spec: ActivitySpec, plugin: string) {
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false) =>
    ({ status, detail, authExpired, cooldown, actions: status === 'claimed' ? 1 : 0, claimed: status === 'claimed' });
  const stop = (reply: Awaited<ReturnType<typeof ctx.cgi.callShark>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.freqCooldownUntil || reply.banUntil) return result('idle', '活动请求冷却中', false, true);
  };
  const now = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  if (spec.id === 'PastureYellowGift') {
    const home = await ctx.cgi.callShark('nc', 'cgi_farm_index', { act: 'run' }, ctx.activityQueryAttempts);
    const interrupted = stop(home);
    if (interrupted) return interrupted;
    if (!hasYellowDiamond(home.data)) return result('disabled', '未开通黄钻');
    const marker = dailyActivityMarker(ctx, plugin, 'pasture_yellow_gift', '1');
    if (marker.has()) return result('online', '今日已处理');
    await sleep(2000);
    const claim = await ctx.cgi.callShark('mc', 'cgi_accept_gift', {});
    const stopped = stop(claim);
    if (stopped) return stopped;
    const code = integer((claim.data as Record<string, unknown> | null)?.ecode);
    if (code === 0 || code === -30001 || code === -11018) marker.mark();
    return code === 0 ? result('claimed', '已领取牧场黄钻礼包') : result('error', '牧场黄钻礼包领取失败');
  }
  if (spec.id === 'Farm30YellowGift') {
    const marker = dailyActivityMarker(ctx, plugin, 'farm_yellow_gift');
    if (marker.has()) return result('inactive', '今日已处理');
    await sleep(2000);
    const reply = await ctx.cgi.callShark(spec.realm, spec.queryPath, spec.queryParams);
    const interrupted = stop(reply);
    if (interrupted) return interrupted;
    const code = integer((reply.data as Record<string, unknown> | null)?.ecode);
    if (code !== 0 && code !== -30001 && code !== -11018) return result('error', '黄钻礼包领取失败');
    marker.mark();
    return code === 0 ? result('claimed', '已领取黄钻日礼') : result('online', '今日已处理');
  }
  const seven = spec.id === 'Farm7QianDao';
  const window = ctx.magicPoolRewards?.[seven ? 'sevenDaySignin' : 'fourteenDaySignin'];
  if (!window || now < window.start || now > window.end) return result('inactive', spec.name + '未开放');
  const client = { appid: '353', ...specialActivityClient(ctx) };
  await sleep(2000);
  const home = await ctx.cgi.callShark('nc', 'query', { act: seven ? '2318001' : '2319001', ...client }, ctx.activityQueryAttempts);
  const interrupted = stop(home);
  if (interrupted) return interrupted;
  const data = home.data as Record<string, unknown> | null;
  if (seven) {
    if (data?.ecode !== 0) return result('error', '七日签到状态读取失败');
    const day = data.day;
    if (typeof day !== 'string' && typeof day !== 'number') return result('error', '回包缺少签到天数');
    const marker = dailyActivityMarker(ctx, plugin, 'farm_sevenqiandao_' + day, true);
    if (marker.has()) return result('online', '今日已处理该签到档位');
    await sleep(2000);
    const draw = await ctx.cgi.callShark('nc', 'exchange', { act: '2318002', id: day, ...client });
    const stopped = stop(draw);
    if (stopped) return stopped;
    marker.mark();
    const code = (draw.data as Record<string, unknown> | null)?.ecode;
    if (code == 4) return result('online', '今日奖励已处理');
    return code === 0 ? result('claimed', '已领取七日签到奖励') : result('error', '七日签到领取失败');
  }
  if (data?.ecode !== 0 || (typeof data.reward !== 'number' && typeof data.reward !== 'string')) {
    return result('error', '十四日签到状态读取失败');
  }
  const bits = typeof data.reward === 'number' ? data.reward.toString(2) : data.reward;
  const day = data.day;
  if (bits.at(-14) === '1') return result('online', '已领取第十四日奖励');
  if (typeof day !== 'string' && typeof day !== 'number') return result('error', '回包缺少签到天数');
  const bit = bits[bits.length - Number(day)];
  if (bit && bit !== '0') return result('online', '今日已签到');
  await sleep(2000);
  const draw = await ctx.cgi.callShark('nc', 'exchange', { act: '2319002', id: day, ...client });
  const drawStop = stop(draw);
  if (drawStop) return drawStop;
  const code = (draw.data as Record<string, unknown> | null)?.ecode;
  if (code === 4 || code === '4') return result('online', '今日奖励已处理');
  return code === 0 ? result('claimed', '已领取十四日签到奖励') : result('error', '十四日签到领取失败');
}

const signInDays = [0, 2, 4, 7, 12, 18, 25];

async function runDatedActivity(ctx: NativeModuleContext, spec: ActivitySpec) {
  const furnace = spec.id === 'AppFarmJingDing';
  const window = furnace ? ctx.magicPoolRewards?.mineFurnaceEvent : ctx.magicPoolRewards?.backGift;
  const now = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  let actions = 0;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false) =>
    ({ actions, claimed: actions > 0, status, detail, authExpired, cooldown });
  if (!window || now < window.start || now > window.end) return result('inactive', '活动未开放');

  const stop = (reply: Awaited<ReturnType<typeof ctx.cgi.callShark>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.freqCooldownUntil || reply.banUntil) return result('idle', '当前请求冷却中', false, true);
  };
  await sleep(2000);
  const home = await ctx.cgi.callShark(spec.realm, spec.queryPath, spec.queryParams, ctx.activityQueryAttempts);
  const homeStop = stop(home);
  if (homeStop) return homeStop;
  const data = home.data as Record<string, unknown> | null;
  if (!data || integer(data.ecode) !== 0) return result('error', '活动状态查询失败');
  if (!furnace) {
    if (integer(data.rewardst) === 1) return result('online', '礼包已领取');
    await sleep(2000);
    const draw = await ctx.cgi.callShark('nc', 'exchange', { act: '2292002' });
    const drawStop = stop(draw);
    if (drawStop) return drawStop;
    if (!(draw.data as Record<string, unknown> | null)?.pkg) return result('error', '未返回礼包');
    actions++;
    return result('claimed', formatReward(draw.data) || '已领取感恩回馈礼包');
  }

  let points = integer(data.d_lingqi);
  if (points === undefined) return result('error', '回包缺少精气数');
  if (points >= 3000) return result('online', '已达到 3000 精气');
  if (!Array.isArray(data.equipRep)) return result('error', '回包缺少钥匙库存');
  for (const [key, act, perKey] of [[5, 'miyin', 20], [4, 'qing_tong', 3]] as const) {
    let keys = integer(data.equipRep.find(item => integer(item?.id) === key)?.num) ?? 0;
    while (keys > 0 && points < 3000) {
      const count = keys >= 10 ? 10 : 1;
      const use = await ctx.cgi.callShark('nc', 'cgi_equip_mine', {
        act, id: count === 10 ? 2 : 1, resolve: '2_3', appid: '353', ...specialActivityClient(ctx),
      });
      const useStop = stop(use);
      if (useStop) return useStop;
      if (integer((use.data as Record<string, unknown> | null)?.ecode) !== 0) return result('error', '熔炉请求失败');
      actions++;
      points += count * perKey;
      keys -= count;
    }
  }
  return result(actions ? 'claimed' : 'online', `当前精气 ${points}，${points >= 3000 ? '达到目标' : '钥匙已用完'}`);
}

const pendingSignins = new WeakMap<NativeModuleContext['cgi'], Map<string, ReturnType<typeof monthlySigninRound>>>();

function runMonthlySignin(ctx: NativeModuleContext, farm: boolean, plugin: string) {
  let pending = pendingSignins.get(ctx.cgi);
  if (!pending) pendingSignins.set(ctx.cgi, pending = new Map());
  const key = JSON.stringify([ctx.qq, ctx.uId, plugin, farm]);
  const active = pending.get(key);
  if (active) return active;
  const round = monthlySigninRound(ctx, farm, plugin).finally(() => pending.delete(key));
  pending.set(key, round);
  return round;
}

async function monthlySigninRound(ctx: NativeModuleContext, farm: boolean, plugin: string) {
  const state = getState(ctx.qq);
  const clock = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  const today = experienceDay(clock());
  const cacheKey = farm ? 'farmSigninDay' : 'pastureSigninDay';
  const store = plugin === 'native' ? undefined : activityCache(ctx.cgi, ctx.qq, ctx.uId, plugin, clock);
  const hostKey = farm ? 'farm_month_signin_today' : 'pasture_month_signin_today';
  const mark = () => {
    if (store) store.set(hostKey, farm ? 1 : '1', 'tomorrow');
    else state[cacheKey] = today;
  };
  let actions = 0;
  const notes: string[] = [];
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false) => ({
    actions, claimed: actions > 0, status, authExpired, cooldown, detail: [...notes, detail].filter(Boolean).join(' / '),
  });
  if (store ? store.get(hostKey) : state[cacheKey] === today) return result('online', '今日签到已处理');

  const prefix = farm ? 'cgi_farm_month_signin_' : 'cgi_pasture_month_signin_';
  const request = async (step: string, data: Record<string, string | number>) => {
    // 两个原包的 delayRequest 都先等待两秒，再交给宿主发送。
    await sleep(2000);
    return ctx.cgi.callShark('nc', prefix + step, data, step === 'home' ? ctx.activityQueryAttempts : 1);
  };
  const stop = (r: Awaited<ReturnType<typeof request>>) => {
    if (r.authExpired) return result('error', '登录态失效', true);
    if (r.freqCooldownUntil || r.banUntil) return result('idle', '当前请求冷却中', false, true);
  };
  const home = await request('home', farm ? {} : { act: '2064001' });
  const homeStop = stop(home);
  if (homeStop) return homeStop;
  let data = home.data as Record<string, unknown> | null;
  if (farm && integer(data?.ecode) === -10) return result('inactive', '本期未开放');
  if (!data || integer(data.ecode) !== 0) return result('error', '读取签到状态失败');

  if (!data.today_signin) {
    const sign = await request('day', farm ? { isbu: '0' } : { act: '2064002', isbu: '0' });
    const signStop = stop(sign);
    if (signStop) return signStop;
    const reply = sign.data as Record<string, unknown> | null;
    if (integer(reply?.ecode) === -102) {
      if (farm) {
        mark();
        return result('online', '今日已签');
      }
    } else {
      if (!reply || integer(reply.ecode) !== 0) return result('error', '签到失败');
      actions++;
      notes.push('日签成功');
      // 农场用签到回包选择奖励，牧场继续用进入时的快照。
      if (farm) data = reply;
    }
  }

  const first = integer(data.signin_can_draw_id);
  const days = integer(data.month_days);
  if (first !== undefined && first >= (farm ? 1 : 0) && days !== undefined) {
    for (let id = first; id < signInDays.length && days >= signInDays[id]; id++) {
      const draw = await request('draw', { act: '2064003', id: farm ? id : String(id) });
      const drawStop = stop(draw);
      if (drawStop) return drawStop;
      if (integer((draw.data as Record<string, unknown> | null)?.ecode) !== 0) {
        return result('error', '累计签到领奖失败');
      }
      actions++;
      notes.push('累签' + signInDays[id] + '天');
    }
  }
  if (!farm) mark();
  return result(actions ? 'claimed' : 'online', actions ? '' : '今日已签');
}

async function runClientGifts(ctx: NativeModuleContext, spec: ActivitySpec) {
  let actions = 0;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false) =>
    ({ status, detail, actions, claimed: actions > 0, authExpired, cooldown });
  const interrupted = (reply: Awaited<ReturnType<typeof ctx.cgi.callShark>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.banUntil || reply.freqCooldownUntil) return result('idle', '当前请求冷却中', false, true);
  };
  const farm = spec.id === 'Farm30WeiDuanGift';
  const mobile = spec.mobileGift;
  const client: Record<string, string | number> = {};
  if (mobile) {
    const window = ctx.magicPoolRewards?.mobileGiftWindows?.[mobile];
    const now = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
    if (!window || now < window.start || now > window.end) return result('inactive', '礼包活动未开放');
    Object.assign(client, { appid: '353', ...specialActivityClient(ctx) });
  }
  await sleep(2000);
  const home = await ctx.cgi.callShark('nc', spec.queryPath, mobile
    ? { ...spec.queryParams, ...client } : { act: farm ? '2235001' : '2152001' }, ctx.activityQueryAttempts);
  const stop = interrupted(home);
  if (stop) return stop;
  const data = home.data as Record<string, unknown> | null;
  if (farm && Number(data?.ecode) === -10) return result('inactive', '农场微端周礼包未开放');
  if (data?.ecode == null || Number(data.ecode) !== 0) return result('error', '读取礼包失败');
  const gifts = mobile === 'activityweekgift' ? [['l', 'weekgift_get']]
    : mobile ? [['limit', 'get'], ['limit_ex', 'comget']]
    : farm ? [['l_week_gift', '2']] : [['l_limit', '1'], ['l_week', '2']];
  for (const [flag, id] of gifts) {
    if (data[flag] || (mobile === 'activityjrlbact' && id === 'get' && !data.limit_pk)) continue;
    await sleep(2000);
    const claim = await ctx.cgi.callShark('nc', mobile ? spec.queryPath : 'exchange', mobile
      ? { act: id, ...client } : { act: farm ? '2235002' : '2152002', id });
    const claimStop = interrupted(claim);
    if (claimStop) return claimStop;
    const code = (claim.data as Record<string, unknown> | null)?.ecode;
    if (code == null || Number(code) !== 0) return result('error', '礼包领取失败');
    actions++;
  }
  return result(actions ? 'claimed' : 'online', actions ? '已领取' + spec.name : spec.name + '已处理');
}

async function runDailyActivityReward(ctx: NativeModuleContext, spec: ActivitySpec, pluginId: string) {
  const clock = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  const guard = spec.id === 'Farm30ShouWeiJinJie';
  const period = () => guard ? ctx.magicPoolRewards?.gold : ctx.magicPoolRewards?.mobileGiftWindows?.activityqeflg;
  const window = period();
  const now = clock();
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false) =>
    ({ status, detail, actions: Number(status === 'claimed'), claimed: status === 'claimed', authExpired, cooldown });
  if (!window || now < window.start || now > window.end) return result('inactive', spec.name + '未开放');
  const marker = dailyActivityMarker(ctx, pluginId, guard ? 'shou_wei_get_reward_today' : 'app_farm_fanligou_today');
  if (!guard && marker.has()) return result('online', '今日返利购已签');
  const request = async (path: string, fields: Record<string, number | string>) => {
    await sleep(2000);
    return ctx.cgi.callShark('nc', path, fields, fields.act === 'index' || fields.act === '2101001' ? ctx.activityQueryAttempts : 1);
  };
  const interrupted = (reply: Awaited<ReturnType<typeof request>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.freqCooldownUntil || reply.banUntil) return result('idle', '当前请求冷却中', false, true);
  };
  const home = await request(spec.queryPath, guard ? { act: '2101001' } : spec.queryParams);
  const homeStop = interrupted(home);
  if (homeStop) return homeStop;
  if ((home.data as Record<string, unknown> | null)?.ecode != 0) return result('error', '查询' + spec.name + '失败');
  if (guard && !period()) return result('error', '缺少守卫进阶活动配置');
  if (guard && marker.has()) return result('online', '今日封神气韵已处理');
  const claim = await request(spec.claimPath!, guard ? { act: '2101010' } : spec.claimParams!);
  const claimStop = interrupted(claim);
  if (claimStop) return claimStop;
  const data = claim.data as Record<string, unknown> | null;
  const alreadyClaimed = data?.ecode == (guard ? -10 : -12);
  if (!alreadyClaimed && data?.ecode != 0) return result('error', spec.name + '领取失败');
  marker.mark();
  return alreadyClaimed ? result('online', '今日奖励已处理') : result('claimed', formatReward(data) || '已领取' + spec.name + '奖励');
}

async function runFarmProgressGift(ctx: NativeModuleContext, spec: ActivitySpec, plugin: string) {
  const card = spec.id === 'Farm30JingZuanYueKa';
  const monthly = spec.id === 'Farm30YueDuLiBao';
  const pastureGift = spec.id === 'PastureBuChangGift';
  const vipDaily = spec.id === 'Farm30VipDayGift';
  const vipGift = spec.id === 'Farm30VipGift';
  const window = ctx.magicPoolRewards?.[pastureGift ? 'pasturePublicGift' : card ? 'crystalMonthlyCard' : vipGift ? 'farmVipGift' : monthly ? 'farmMonthlyGift' : 'farmLevelGift'];
  const now = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  let actions = 0;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false) =>
    ({ status, detail, actions, claimed: actions > 0, authExpired, cooldown });
  if ((vipDaily || vipGift) && now >= (ctx.farmVipExpiresAt?.() ?? 0)) return result('inactive', '农场 VIP 已过期');
  if (!vipDaily && (!window || now < window.start || now > window.end)) return result('inactive', spec.name + '未开放');
  if (vipGift && plugin !== 'native' && activityCache(ctx.cgi, ctx.qq, ctx.uId, plugin, () => now).get('farm_vip_gift_today')) {
    return result('online', '今日 VIP 积分礼已处理');
  }
  const stop = (reply: Awaited<ReturnType<typeof ctx.cgi.callShark>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.banUntil || reply.freqCooldownUntil) return result('idle', '当前请求冷却中', false, true);
  };
  await sleep(2000);
  const home = await ctx.cgi.callShark('nc', 'query', card ? spec.queryParams : { act: String(spec.queryParams.act) }, ctx.activityQueryAttempts);
  const interrupted = stop(home);
  if (interrupted) return interrupted;
  const data = home.data as Record<string, unknown> | null;
  if (!data || data.ecode != 0) return result('error', '查询' + spec.name + '失败');
  if (card) {
    const claimedAt = Number(data.l_limit_ts);
    const current = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
    const today = Math.floor((claimedAt + 28800) / 86400) === Math.floor((current + 28800) / 86400);
    if (Number(data.vt2053) <= 0 || today || Number(data.l_limit) >= 31) return result('online', '当前无可领取晶钻');
    await sleep(2000);
    const claim = await ctx.cgi.callShark('nc', 'exchange', spec.claimParams);
    const stopped = stop(claim);
    if (stopped) return stopped;
    const reward = claim.data as Record<string, unknown> | null;
    if (reward?.ecode != 0) return result('error', '领取晶钻月卡失败');
    actions++;
    return result('claimed', '获得[晶钻x' + reward.add + ']');
  }
  if (vipGift) {
    if (!data.isvip) return result('online', '当前无 VIP 礼包');
    let current = data;
    for (const id of ['1', '2']) {
      if (id === '1' ? current.vipgift : !current.isopen || current.openvipgift) continue;
      await sleep(2000);
      const claim = await ctx.cgi.callShark('nc', 'exchange', { act: '2154002', id });
      const stopped = stop(claim);
      if (stopped) return stopped;
      const updated = claim.data as Record<string, unknown> | null;
      if (!updated || updated.ecode != 0) return result('error', '领取 VIP 礼包失败');
      actions++;
      current = updated;
    }
    return result(actions ? 'claimed' : 'online', actions ? '已领取 VIP 礼包' : '当前无可领取礼包');
  }
  if (vipDaily) {
    let firstClaimed = Boolean(data.gift1);
    let secondClaimed = Boolean(data.gift2);
    for (let attempt = 0; attempt < 2; attempt++) {
      if (firstClaimed && (Number(data.leftdays) <= 0 || secondClaimed)) break;
      const id = firstClaimed ? 2 : 1;
      await sleep(2000);
      const claim = await ctx.cgi.callShark('nc', 'exchange', { act: '2273002', id });
      const stopped = stop(claim);
      if (stopped) return stopped;
      if ((claim.data as Record<string, unknown> | null)?.ecode != 0) return result('error', '领取 VIP 每日礼包失败');
      actions++;
      if (id === 1) firstClaimed = true;
      else secondClaimed = true;
    }
    return result(actions ? 'claimed' : 'online', actions ? '已领取 VIP 每日礼包' : '当前无可领取礼包');
  }
  if (monthly || pastureGift) {
    if (data[pastureGift ? 'l_limit' : 'l_gift']) return result('online', spec.name + '已领取');
    await sleep(2000);
    const claim = await ctx.cgi.callShark('nc', 'exchange', { act: String(spec.claimParams!.act) });
    const stopped = stop(claim);
    if (stopped) return stopped;
    if ((claim.data as Record<string, unknown> | null)?.ecode != 0) return result('error', '领取' + spec.name + '失败');
    actions++;
    return result('claimed', '已领取' + spec.name);
  }
  let received = data.get_bit;
  if (typeof received !== 'number' && typeof received !== 'string') return result('error', '缺少已领奖档位');
  for (let counter = 0; counter <= 10 && Number(received) < 10; counter++) {
    // 原包先做加法，再用乘法将结果转换为等级门槛。
    const id: string | number = typeof received === 'string' ? received + '1' : Number(received) + 1;
    if ((ctx.farmLevel?.() ?? 0) < Number(id) * 10) break;
    await sleep(2000);
    const claim = await ctx.cgi.callShark('nc', 'exchange', { act: '2254002', id });
    const stopped = stop(claim);
    if (stopped) return stopped;
    if ((claim.data as Record<string, unknown> | null)?.ecode != 0) return result('error', '领取等级礼包失败');
    actions++;
    received = Number(received) + 1;
  }
  return result(actions ? 'claimed' : 'online', actions ? '已领取等级礼包' : '当前无可领取档位');
}

async function runCompensationGifts(ctx: NativeModuleContext, spec: ActivitySpec, plugin: string) {
  const config = ctx.magicPoolRewards?.compensationGifts?.[spec.id];
  const clock = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  const now = clock();
  const second = spec.id === 'Farm30BuChangGift2';
  let actions = 0;
  const rewards: string[] = [];
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false) =>
    ({ status, detail: [...rewards, detail].filter(Boolean).join(' / '), actions, claimed: actions > 0, authExpired, cooldown });
  if (!config || now < config.start || now > config.end) return result('inactive', '补偿礼包未开放');
  const marker = second ? dailyActivityMarker(ctx, plugin, 'farm_buchang_gift2_today') : undefined;
  if (marker?.has()) return result('online', '今日已处理');
  const stop = (reply: Awaited<ReturnType<typeof ctx.cgi.callShark>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.banUntil || reply.freqCooldownUntil) return result('idle', '当前请求冷却中', false, true);
  };
  await sleep(2000);
  const home = await ctx.cgi.callShark('nc', 'query', { act: second ? '2214001' : '2040001' }, ctx.activityQueryAttempts);
  const homeStop = stop(home);
  if (homeStop) return homeStop;
  const data = home.data as Record<string, unknown> | null;
  if (!data || integer(data.ecode) !== 0) return result('error', '查询补偿礼包失败');
  let mask = Number(data.l_limit);
  for (const id of config.ids) {
    if (mask & (1 << (id - 1))) continue;
    await sleep(2000);
    const claim = await ctx.cgi.callShark('nc', 'exchange', { act: second ? '2214002' : '2040002', id });
    const claimStop = stop(claim);
    if (claimStop) return claimStop;
    const body = claim.data as Record<string, unknown> | null;
    const code = integer(body?.ecode);
    if (second && code === -101) return result(actions ? 'claimed' : 'online', '本轮结束');
    if (!body || code !== 0) return result('error', '补偿礼包领取失败');
    mask = Number(body.l_limit);
    rewards.push(formatReward(body));
    actions++;
  }
  marker?.mark();
  return result(actions ? 'claimed' : 'online', actions ? '' : '当前无可领礼包');
}

async function runReplacementGifts(ctx: NativeModuleContext, spec: ActivitySpec) {
  const fish = spec.id === 'Farm30BuyuBuLing';
  const config = ctx.magicPoolRewards?.replacementGifts;
  const now = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  let actions = 0;
  const notes: string[] = [];
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false) =>
    ({ status, detail: [...notes, detail].filter(Boolean).join(' / '), actions, claimed: actions > 0, authExpired, cooldown });
  if (!fish && (!config || now < config.start || now > config.end)) return result('inactive', '补领活动未开放');
  const request = async (data: Record<string, string | number>) => {
    await sleep(2000);
    return ctx.cgi.callShark('nc', 'cgi_farm_buling', data, data.act === 'fishIdx' || data.act === 'index' ? ctx.activityQueryAttempts : 1);
  };
  const interrupted = (r: Awaited<ReturnType<typeof request>>) => {
    if (r.authExpired) return result('error', '登录态失效', true);
    if (r.freqCooldownUntil || r.banUntil) return result('idle', '当前请求冷却中', false, true);
  };
  const home = await request(spec.queryParams);
  const stopped = interrupted(home);
  if (stopped) return stopped;
  const data = home.data as Record<string, unknown> | null;
  if (!data || integer(data.ecode) !== 0) return result('error', '读取补领状态失败');

  if (fish) {
    if (data.isget) return result('online', '今日已领取');
    if (!Array.isArray(data.pkg)) return result('error', '缺少捕鱼补偿列表');
    if (!data.pkg.length) return result('online', '当前无捕鱼补偿');
    const claim = await request({ act: 'getGift', platform: specialActivityClient(ctx).platform });
    const stop = interrupted(claim);
    if (stop) return stop;
    if (integer((claim.data as Record<string, unknown> | null)?.ecode) !== 0) return result('error', '领取捕鱼补偿失败');
    actions++;
    return result('claimed', formatReward(claim.data) || '已领取捕鱼补偿');
  }
  if (!Array.isArray(data.gift)) return result('error', '缺少奖励补领列表');
  for (const group of data.gift) {
    for (const [id, list] of Object.entries(group ?? {})) {
      if (!Array.isArray(list)) return result('error', '奖励列表格式异常');
      if (!list.length) continue;
      const item = config?.items[Number(id) - 1];
      if (!item) return result('error', '缺少奖励配置 ' + id);
      const claim = await request({ act: 'get', id, platform: specialActivityClient(ctx).platform });
      const stop = interrupted(claim);
      if (stop) return stop;
      const code = integer((claim.data as Record<string, unknown> | null)?.ecode);
      if (code === -102) continue;
      if (code !== 0) return result('error', '奖励补领失败');
      actions++;
      notes.push(item.name + item.desc + ' ' + formatReward(claim.data));
    }
  }
  return result(actions ? 'claimed' : 'online', actions ? '' : '当前无可补领奖励');
}

async function runFerrisWheel(ctx: NativeModuleContext, spec: ActivitySpec) {
  await sleep(2000);
  let reply = await ctx.cgi.callShark(spec.realm, spec.queryPath, spec.queryParams, ctx.activityQueryAttempts);
  let data = reply.data as { ecode?: unknown; free_num?: unknown; gift?: unknown } | null;
  let drew = false;
  if (!reply.authExpired && !reply.freqCooldownUntil && !reply.banUntil && data?.ecode == 0 && data.free_num) {
    await sleep(2000);
    reply = await ctx.cgi.callShark(spec.realm, spec.claimPath!, spec.claimParams);
    data = reply.data as typeof data;
    drew = true;
  }
  const cooldown = Boolean(reply.freqCooldownUntil || reply.banUntil);
  if (reply.authExpired || cooldown || data?.ecode != 0) {
    return { actions: 0, claimed: false, status: 'error' as const, detail: reply.message || '摩天轮请求失败', authExpired: reply.authExpired, cooldown };
  }
  return { actions: Number(drew), claimed: drew, status: drew ? 'claimed' as const : 'online' as const,
    detail: drew ? formatReward({ pkg: data.gift }) || '已转动摩天轮' : '本轮无免费次数' };
}

async function runNewYearMiner(ctx: NativeModuleContext, spec: ActivitySpec, pluginId: string,
  collectMilestones: boolean, collectSeasonal: boolean) {
  const window = ctx.magicPoolRewards?.mobileGiftWindows?.activitybabytigger;
  const clock = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  const now = clock();
  let actions = 0;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false) =>
    ({ status, detail, actions, claimed: actions > 0, authExpired, cooldown });
  if (!window || now < window.start || now > window.end) return result('inactive', '新年矿工未开放');
  const request = async (act: string, id?: number) => {
    await sleep(2000);
    return ctx.cgi.callShark(spec.realm, spec.queryPath, {
      act, ...(id === undefined ? {} : { id }), appid: '353', ...specialActivityClient(ctx),
    }, act === 'index' ? ctx.activityQueryAttempts : 1);
  };
  const stop = (reply: Awaited<ReturnType<typeof request>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.freqCooldownUntil || reply.banUntil) return result('idle', '当前请求冷却中', false, true);
    if (!reply.data || typeof reply.data !== 'object') return result('error', '新年矿工回包缺失');
  };
  const home = await request('index');
  const interrupted = stop(home);
  if (interrupted) return interrupted;
  const data = home.data as Record<string, unknown>;
  if (data.ecode != 0) return result('error', '查询新年矿工失败');
  let lights = data.l_light;
  const isLights = (value: unknown): value is string | unknown[] => typeof value === 'string' || Array.isArray(value);
  if (!isLights(lights)) return result('error', '缺少点亮记录');
  if (Number(data.l_light_num) <= 2 && Array.from(lights).filter(ch => ch == '1').length < 28) {
    const light = await request('light', 0);
    const halted = stop(light);
    if (halted) return halted;
    const response = light.data as Record<string, unknown>;
    if (response.ecode == 0) {
      actions++;
      lights = response.l_light;
    }
  }
  const marker = dailyActivityMarker(ctx, pluginId, 'app_farm_xinniankuanggong_today_get');
  let exchanged = data.l_exchange;
  for (const seasonal of [false, true]) {
    if (seasonal ? !collectSeasonal || marker.has() : !collectMilestones) continue;
    for (const id of seasonal ? [6, 7, 8] : [1, 2, 3, 4]) {
      if (!seasonal) {
        if (!isLights(lights)) return result('error', '缺少点亮记录');
        if (lights.length < id * 7) break;
      }
      if (typeof exchanged !== 'number' && typeof exchanged !== 'string') return result('error', '缺少礼包领取记录');
      if (String(exchanged).at(-id) === '1') continue;
      const gift = await request('exchange', id);
      const halted = stop(gift);
      if (halted) return halted;
      const response = gift.data as Record<string, unknown>;
      if (response.ecode != 0 && !(seasonal && response.ecode == -14)) return result('error', '领取新年矿工礼包失败');
      if (seasonal) marker.mark();
      if (response.ecode == 0) {
        actions++;
        // 原包使用 +=，字符串回包沿用原包的连接语义。
        const increment = 10 ** (id - 1);
        exchanged = typeof exchanged === 'string' ? exchanged + String(increment) : exchanged + increment;
      }
    }
  }
  return result(actions ? 'claimed' : 'online', actions ? '新年矿工奖励已领取' : '新年矿工已处理');
}

async function runMinerLogin(ctx: NativeModuleContext, spec: ActivitySpec) {
  const window = ctx.magicPoolRewards?.mobileGiftWindows?.activitybsxr;
  const clock = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  let actions = 0;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false) =>
    ({ status, detail, actions, claimed: actions > 0, authExpired, cooldown });
  const now = clock();
  if (!window || now < window.start || now > window.end) return result('inactive', '矿工合成未开放');
  const request = async (act: string) => {
    await sleep(2000);
    return ctx.cgi.callShark(spec.realm, spec.queryPath, { act, appid: '353', ...specialActivityClient(ctx) }, act === 'index' ? ctx.activityQueryAttempts : 1);
  };
  const check = (reply: Awaited<ReturnType<typeof request>>, finalGift = false) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.freqCooldownUntil || reply.banUntil) return result('idle', '当前请求冷却中', false, true);
    const code = (reply.data as Record<string, unknown> | null)?.ecode;
    if (finalGift && code == -12) return result(actions ? 'claimed' : 'online', '累计礼包已领取');
    if (code != 0) return result('error', reply.message || '矿工合成请求失败');
  };
  const home = await request('index');
  const stopped = check(home);
  if (stopped) return stopped;
  let progress = home.data as Record<string, unknown>;
  const day = (timestamp: number) => Math.floor((timestamp + 28800) / 86400);
  if (day(Number(progress.l_login_ts)) !== day(clock())) {
    const sign = await request('sign');
    const failed = check(sign);
    if (failed) return failed;
    actions++;
    progress = sign.data as Record<string, unknown>;
  }
  if (Number(progress.l_login) >= 7) {
    const gift = await request('getlogingift');
    const failed = check(gift, true);
    if (failed) return failed;
    actions++;
  }
  return result(actions ? 'claimed' : 'online', actions ? '矿工合成奖励已领取' : '今日已签到');
}

async function runMineGift(ctx: NativeModuleContext, spec: ActivitySpec) {
  const prayer = spec.id === 'AppFarm30QiRiQiYuanLi';
  const letter = spec.id === 'AppFarmNewYear';
  const clock = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false) =>
    ({ status, detail, actions: Number(status === 'claimed'), claimed: status === 'claimed', authExpired, cooldown });
  if (prayer || letter) {
    const window = ctx.magicPoolRewards?.mobileGiftWindows?.[letter ? 'activitynewyearletter' : 'activityqiyuanjuan'];
    const now = clock();
    if (!window || now < window.start || now > window.end) return result('inactive', spec.name + '未开放');
  }
  const check = (reply: Awaited<ReturnType<typeof ctx.cgi.callShark>>, claiming = false) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.freqCooldownUntil || reply.banUntil) return result('idle', '当前请求冷却中', false, true);
    const code = (reply.data as Record<string, unknown> | null)?.ecode;
    if (letter && claiming && code == 4) return result('online', '新年信分享已处理');
    if (prayer && claiming && code == -102) return result('online', '当天祈愿礼已领取');
    if (letter ? code !== 0 : code != 0) return result('error', reply.message || spec.name + '请求失败');
  };
  await sleep(2000);
  const home = await ctx.cgi.callShark(spec.realm, spec.queryPath, spec.queryParams, ctx.activityQueryAttempts);
  const stopped = check(home);
  if (stopped) return stopped;
  const data = home.data as Record<string, unknown>;
  if (letter) {
    if (data.reward != 0) return result('online', '当前无新年信分享奖励');
  } else if (prayer) {
    if (Number(data.flag) & (1 << (Number(data.days) - 1))) return result('online', '当天祈愿礼已领取');
  } else {
    const today = Math.floor((clock() + 28800) / 86400);
    if (!(Number(data.lv) > 0) || Math.floor((Number(data.dayts) + 28800) / 86400) === today) {
      return result('online', '当前无可领取星爵礼包');
    }
  }
  await sleep(2000);
  const claim = await ctx.cgi.callShark(spec.realm, spec.claimPath!, spec.claimParams);
  const failure = check(claim, true);
  if (failure) return failure;
  const reward = letter ? { pkg: (claim.data as Record<string, unknown>).items } : claim.data;
  return result('claimed', formatReward(reward) || '已领取' + spec.name);
}

async function executeSingleActivity(
  ctx: NativeModuleContext,
  spec: ActivitySpec,
  manual = false,
  plugin = 'native',
): Promise<{
  actions: number;
  claimed: boolean;
  authExpired?: boolean;
  cooldown?: boolean;
  status: ActivityRunStatus;
  detail: string;
}> {
  if (['Farm30DengJiLiBao', 'Farm30YueDuLiBao', 'Farm30VipDayGift', 'Farm30VipGift', 'Farm30JingZuanYueKa', 'PastureBuChangGift'].includes(spec.id)) return runFarmProgressGift(ctx, spec, plugin);
  if (spec.id === 'Farm30ShouWeiJinJie2' || spec.id === 'Farm30ShouWeiJinJie3') return runGuardEvent(ctx, spec.id, ctx.farm.activityAutoExchange);
  if (spec.id === 'Farm30ShouWeiPeiYang' || spec.id === 'Farm30ShenBingXianShi') return runGuardEvent(ctx, spec.id);
  if (spec.id === 'AppFarm30FanLiGou') return runDailyActivityReward(ctx, spec, 'native');
  if (spec.id === 'PastureBingXueDiaoYu') return runSnowFishing(ctx, ctx.farm.activityAutoExchange);
  if (spec.id === 'PastureVipDayGift') return runPastureVipDayGift(ctx, plugin);
  if (spec.id === 'PastureYueKa') return runPastureMonthlyCard(ctx);
  if (spec.id === 'Farm30Passport' || spec.id === 'AppFarm30Passport') {
    const mine = spec.id === 'AppFarm30Passport';
    const settings = ctx.farm;
    const rule = mine ? {
      app_farm_passport_normal: settings.actMinePassportNormal, app_farm_passport_master: settings.actMinePassportMaster,
      app_farm_passport_normal_final: settings.actMinePassportFinal, app_farm_passport_master_final: settings.actMinePassportMasterFinal,
    } : {
      farm_passport_normal: settings.actFarmPassportNormal, farm_passport_master: settings.actFarmPassportMaster,
      farm_passport_normal_final: settings.actFarmPassportFinal, farm_passport_master_final: settings.actFarmPassportMasterFinal,
    };
    return runPassport(ctx, rule, 'native', spec.id);
  }
  if (spec.id === 'PastureJiuGongGe') return runPastureGrid(ctx, 'native');
  if (spec.id === 'PastureJingLingBaoKu') return withPastureTreasury(ctx.cgi, () => runPastureTreasury(ctx, spec));
  if (spec.id === 'AppFarm30XinNianKuangGong') return runNewYearMiner(ctx, spec, 'native',
    ctx.farm.activityAutoExchange, ctx.farm.activityAutoExchange);
  if (spec.id === 'AppFarm30KuangGongHeCheng') return runMinerLogin(ctx, spec);
  if (spec.id === 'AppFarm30XingJue' || spec.id === 'AppFarm30QiRiQiYuanLi' || spec.id === 'AppFarmNewYear') return runMineGift(ctx, spec);
  if (spec.id === 'Farm30BuChangGift' || spec.id === 'Farm30BuChangGift2') return runCompensationGifts(ctx, spec, plugin);
  if (spec.id === 'Farm30JiangLiBuLing' || spec.id === 'Farm30BuyuBuLing') return runReplacementGifts(ctx, spec);
  if (spec.mobileGift || spec.id === 'Farm30WeiDuanGift' || spec.id === 'PastureWeiDuanGift') return runClientGifts(ctx, spec);
  if (spec.id === 'Farm30LaMeiXiang' || spec.id === 'Farm30FangTianDeng' || spec.id === 'Farm30FangYanHua' || spec.id === 'Farm30FengShouHaoLi') {
    return runFestivalActivity(ctx, spec.id, ctx.farm.activityAutoExchange);
  }
  if (['Farm30YellowGift', 'PastureYellowGift', 'AppFarm14QianDao', 'Farm7QianDao'].includes(spec.id)) return runSigninOrGift(ctx, spec, plugin);
  if (spec.customHandler === 'xianhuang') return runXianhuangActivity(ctx);
  if (spec.id === 'AppFarmJingDing' || spec.id === 'FarmBackGift') return runDatedActivity(ctx, spec);
  if (spec.id === 'Farm30ZhouYiFanPai') {
    const now = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
    if (new Date((now + 28800) * 1000).getUTCDay() !== 1) {
      return { actions: 0, claimed: false, status: 'idle', detail: '等待周一' };
    }
    await sleep(2000);
    const home = await ctx.cgi.callShark(spec.realm, spec.queryPath, spec.queryParams, ctx.activityQueryAttempts);
    if (home.authExpired) return { actions: 0, claimed: false, authExpired: true, status: 'error', detail: '登录态失效' };
    if (home.freqCooldownUntil || home.banUntil) return { actions: 0, claimed: false, cooldown: true, status: 'idle', detail: '请求冷却中' };
    // 原包循环条件是 (!activityData.limit) >= 2，对任何 limit 都不进入翻牌分支。
    const ok = integer((home.data as Record<string, unknown> | null)?.ecode) === 0;
    return { actions: 0, claimed: false, status: ok ? 'online' : 'error', detail: ok ? '已读取周一翻牌状态' : '翻牌状态查询失败' };
  }
  if (spec.customHandler === 'gold_daily') {
    const gold = await runMagicGoldActivity(ctx, 'daily');
    return { ...gold, claimed: gold.actions > 0, detail: gold.summary,
      status: gold.authExpired || gold.unresolved ? 'error' : gold.inactive ? 'inactive' : gold.actions ? 'claimed' : 'online' };
  }
  if (!manual && spec.requiresLottery && !ctx.farm.activityAutoLottery) {
    return { actions: 0, claimed: false, status: 'disabled', detail: '未开自动抽奖' };
  }
  if (spec.id === 'Farm30MoTianLun') return runFerrisWheel(ctx, spec);
  if (!manual && spec.requiresExchange && !ctx.farm.activityAutoExchange) {
    return { actions: 0, claimed: false, status: 'disabled', detail: '未开自动兑换' };
  }
  if (isActivityReward(spec.id)) {
    const collect = spec.id === 'AppFarmDaFuWeng' ? ctx.farm.activityAutoLottery : ctx.farm.activityAutoExchange;
    return runActivityReward(ctx, spec.id, collect || manual, getState(ctx.qq).dailyRewardDays ??= new Map(), 'native');
  }
  // 专项子配置拦截（对应原插件各活动独立选项）
  if (!manual) {
    const id = spec.id;
    if (id === 'FarmYanLingChouKa' && ctx.farm.actYanlingFreeOnly && spec.requiresExchange && !ctx.farm.actYanlingExchange) {
      return { actions: 0, claimed: false, status: 'disabled', detail: '言灵抽卡仅免费不兑换' };
    }
    if (id === 'FarmWuHuaMiXin' && spec.requiresExchange && !ctx.farm.actWuhuamixinExchange) {
      return { actions: 0, claimed: false, status: 'disabled', detail: '物华弥新未开自动兑换' };
    }
    if (id === 'FarmMuGuang' && spec.requiresExchange && !ctx.farm.actMuguangExchange) {
      return { actions: 0, claimed: false, status: 'disabled', detail: '暮光传记未开自动兑换' };
    }
    if (id === 'PastureJingLingQiYu' && spec.requiresLottery && !ctx.farm.actJinglingQiyuRaffle) {
      return { actions: 0, claimed: false, status: 'disabled', detail: '精灵奇遇未开抽奖' };
    }
    if (id === 'PastureShouHuoShiGuang' && spec.requiresExchange && !ctx.farm.actShouhuoExchange) {
      return { actions: 0, claimed: false, status: 'disabled', detail: '收获时光未开自动兑换' };
    }
    if (id === 'ActivityFuShengRuoMeng' && !ctx.farm.actFsrmEnable) {
      return { actions: 0, claimed: false, status: 'disabled', detail: '浮生若梦未开启（点右上角齿轮配置）' };
    }
    if (id === 'ActivityYuYueLongMen' && !ctx.farm.actYylmEnable) {
      return { actions: 0, claimed: false, status: 'disabled', detail: '鱼跃龙门未开启（点右上角齿轮配置）' };
    }
    if (id === 'ActivitySheJianMeiShi' && !ctx.farm.actSjmsEnable) {
      return { actions: 0, claimed: false, status: 'disabled', detail: '舌尖美食未开启（点右上角齿轮配置）' };
    }
    if (id === 'MineBaoShiChouJiang' && !ctx.farm.actKaikaileEnable) {
      return { actions: 0, claimed: false, status: 'disabled', detail: '矿山宝石抽奖未开启（点右上角齿轮配置）' };
    }
    if (id === 'FarmPartConversion' && !ctx.farm.actPartConvEnable) {
      return { actions: 0, claimed: false, status: 'disabled', detail: '矿山工具转换器未开启（点右上角齿轮配置）' };
    }
  }

  if (spec.id === 'ActivityYuYueLongMen') {
    const gate = await runMagicDragonGate(ctx, 'activities');
    return { ...gate, claimed: gate.actions > 0, detail: gate.summary,
      status: gate.authExpired || gate.unresolved ? 'error' : gate.inactive ? 'inactive' : gate.actions ? 'claimed' : 'online' };
  }

  if (spec.id === 'MineBaoShiChouJiang') {
    const f = ctx.farm;
    return runGemLottery(ctx, {
      kaikaile_enable: manual || f.actKaikaileEnable, kaikaile_method: f.actKaikaileMethod,
      kaikaile_open_count: f.actKaikaileOpenCount, kaikaile_reserve_baoshi: f.actKaikaileReserveBaoshi,
      kaikaile_ticket_target: f.actKaikaileTicketTarget, kaikaile_exchange_list: f.actKaikaileExchangeList,
      kaikaile_the_last_day: f.actKaikaileLastDay,
    });
  }

  // 专属多步骤互动活动。
  const specialKey = SPECIAL_HANDLER_BY_ID[spec.id];
  if (specialKey) {
    const sr = await runSpecialInteractiveActivity(ctx, specialKey, manual);
    return {
      actions: sr.actions,
      claimed: sr.claimed,
      authExpired: sr.authExpired,
      cooldown: sr.cooldown,
      status: sr.authExpired ? 'error' : sr.cooldown ? 'idle' : sr.inactive ? 'inactive' : sr.claimed ? 'claimed' : 'online',
      detail: sr.summary,
    };
  }

  // 多步专属处理器
  if (spec.customHandler === 'xingjubianliang') {
    const xingju = await runMagicXingju(ctx, 'activities');
    return { ...xingju, claimed: xingju.actions > 0, detail: xingju.summary,
      status: xingju.authExpired || xingju.unresolved ? 'error' : xingju.inactive ? 'inactive' : xingju.actions ? 'claimed' : 'online' };
  }
  if (spec.customHandler === 'mofachi_2245') {
    const ext = await runActivitiesExtRound(ctx);
    return {
      actions: ext.actions,
      claimed: ext.actions > 0,
      authExpired: ext.authExpired,
      status: ext.actions > 0 ? 'claimed' : 'online',
      detail: ext.summary,
    };
  }

  if (spec.customHandler === 'farm_month_signin' || spec.customHandler === 'pasture_month_signin') {
    return runMonthlySignin(ctx, spec.customHandler === 'farm_month_signin', plugin);
  }

  // 通用协议执行：先查询是否在线，再执行主领奖 + 附带档位领奖
  const q = await ctx.cgi.callShark(spec.realm, spec.queryPath, spec.queryParams);
  if (q.authExpired) {
    return { actions: 0, claimed: false, authExpired: true, status: 'error', detail: '登录态失效' };
  }
  if (q.freqCooldownUntil) {
    return { actions: 0, claimed: false, cooldown: true, status: 'idle', detail: '频率保护冷却中，稍后自动续跑' };
  }
  if (!isOkReply(q.data)) {
    const msg = formatReward(q.data);
    return { actions: 0, claimed: false, status: 'inactive', detail: msg || '本期未开放' };
  }

  if (!spec.claimPath) {
    const reward = formatReward(q.data);
    return { actions: 1, claimed: true, status: 'claimed', detail: reward || '已领取' };
  }

  let actions = 0;
  const rewards: string[] = [];
  const cr = await ctx.cgi.callShark(spec.realm, spec.claimPath, spec.claimParams ?? {});
  if (cr.authExpired) {
    return { actions, claimed: false, authExpired: true, status: 'error', detail: '登录态失效' };
  }
  if (cr.freqCooldownUntil) {
    return { actions, claimed: actions > 0, cooldown: true, status: 'idle', detail: '频率保护冷却中，稍后自动续跑' };
  }
  if (isOkReply(cr.data)) {
    actions++;
    const rw = formatReward(cr.data);
    if (rw) rewards.push(rw);
  }
  for (const extra of spec.extraClaimParams ?? []) {
    const er = await ctx.cgi.callShark(spec.realm, spec.claimPath, extra);
    if (er.freqCooldownUntil) break;
    if (isOkReply(er.data)) {
      actions++;
      const rw = formatReward(er.data);
      if (rw) rewards.push(rw);
    }
  }
  if (actions > 0) {
    return { actions, claimed: true, status: 'claimed', detail: rewards.join('；') || '领取成功' };
  }
  return {
    actions: 0,
    claimed: false,
    status: 'online',
    detail: formatReward(cr.data) || '已领完/暂无可领',
  };
}

/** 按领域（farm / ranch / all）或指定 activityId 执行活动并记录每项状态 */
export async function runActivitiesByDomain(
  ctx: NativeModuleContext,
  domain: 'farm' | 'ranch' | 'all' = 'all',
  opts: { activityId?: string; manual?: boolean } = {},
): Promise<ActivitySuiteResult> {
  const st = getState(ctx.qq);
  const disabledSet = new Set(ctx.farm.activityDisabledIds ?? []);
  const now = Date.now();

  let list = ACTIVITY_CATALOG;
  if (opts.activityId) {
    list = list.filter((s) => s.id === opts.activityId);
  } else if (domain !== 'all') {
    list = list.filter((s) => s.domain === domain);
  }

  let actions = 0;
  let activeCount = 0;
  let stoppedByCooldown = false;
  const claimedNames: string[] = [];

  for (const spec of list) {
    if (spec.id === 'AppFarmJingDing' && !opts.activityId && !ctx.farm.actMineJingding) {
      st.records.set(spec.id, { lastRunAt: now, status: 'disabled', detail: '未启用活动钥匙消耗' });
      continue;
    }
    if (!opts.activityId && disabledSet.has(spec.id)) {
      st.records.set(spec.id, { lastRunAt: now, status: 'disabled', detail: '已关闭' });
      continue;
    }
    // 非手动强制模式下：6 小时内已确认「本期未开放」的限时活动直接跳过，避免触发频率保护
    const prev = st.records.get(spec.id);
    if (!opts.manual && !opts.activityId && prev && prev.status === 'inactive' && now - prev.lastRunAt < INACTIVE_CACHE_MS) {
      continue;
    }

    const r = await executeSingleActivity(ctx, spec, Boolean(opts.manual));
    if (r.claimed) {
      actions += Math.max(1, r.actions);
      claimedNames.push(spec.name);
      ctx.log(spec.domain === 'ranch' ? 'ranch' : 'farm', `[互动活动] ${spec.name}：${r.detail}`);
    }
    if (r.cooldown) {
      st.records.set(spec.id, { lastRunAt: Date.now(), status: 'idle', detail: r.detail });
      stoppedByCooldown = true;
      break;
    }
    st.records.set(spec.id, { lastRunAt: Date.now(), status: r.status, detail: r.detail });
    if (r.authExpired) {
      return {
        actions,
        summary: `登录态失效（已领 ${claimedNames.length} 项）`,
        authExpired: true,
        claimedNames,
      };
    }
    if (r.status === 'claimed' || r.status === 'online') activeCount++;
    await sleep(350);
  }

  const finishedAt = Date.now();
  if (!opts.activityId && !stoppedByCooldown) {
    if (domain === 'farm' || domain === 'all') st.lastFarmRunAt = finishedAt;
    if (domain === 'ranch' || domain === 'all') st.lastRanchRunAt = finishedAt;
  }

  const label = opts.activityId
    ? (list[0]?.name ?? opts.activityId)
    : domain === 'farm'
      ? '农场活动'
      : domain === 'ranch'
        ? '牧场活动'
        : '全部农牧活动';

  if (stoppedByCooldown) {
    return {
      actions,
      claimedNames,
      summary: `${label}触发官方频率保护冷却，已领${claimedNames.length}项，冷却结束后自动续跑`,
    };
  }

  return {
    actions,
    claimedNames,
    summary:
      claimedNames.length > 0
        ? `${label}扫描${list.length}项(在线${activeCount})，领取${claimedNames.length}项：${claimedNames.slice(0, 6).join('、')}${claimedNames.length > 6 ? '…' : ''}`
        : `${label}扫描${list.length}项(在线${activeCount})，当前无可领奖励`,
  };
}

/** 兼容旧分组接口调用 */
export async function runActivitiesCatalog(
  ctx: NativeModuleContext,
  groups?: Array<ActivityGroup>,
): Promise<ActivitySuiteResult> {
  if (!groups || groups.length === 0) return runActivitiesByDomain(ctx, 'all');
  const hasPasture = groups.includes('pasture');
  const hasFarm = groups.includes('farm') || groups.includes('mine_app') || groups.includes('vip_weekly');
  if (hasPasture && !hasFarm) return runActivitiesByDomain(ctx, 'ranch');
  if (hasFarm && !hasPasture) return runActivitiesByDomain(ctx, 'farm');
  return runActivitiesByDomain(ctx, 'all');
}
