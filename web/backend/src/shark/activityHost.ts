import { readActivityPlayerClient } from './activityPlayerClient.js';
import { activityCache } from './activityCache.js';
import * as programs from './activityPrograms.js';
import { TOMATO_PLUGIN, tomatoRoster } from './tomatoRoster.js';
import { isRingPluginId, ringRoster } from './ringRoster.js';
import { activityQueryAttempts } from './ringRequest.js';
import { experienceDay } from '../workers/experience.js';
import { parseMagicPoolActivityWindow } from '../qq/gamedata.js';
import type { NativeModuleContext } from '../workers/nativeSubsystems.js';
import type { ActivityRunStatus } from '../workers/modules/activitiesSuite.js';

type Rule = Record<string, unknown>;
export function activityRewardText(items: unknown): string {
  return Array.isArray(items) ? items.map(v => typeof v === 'object' && v
    ? String(v.name ?? v.id ?? '道具') + 'x' + String(v.num ?? 1) : String(v)).join('、') : String(items ?? '');
}
type RequestOptions = { url: string; data?: Record<string, string | number>; query?: Record<string, string>; name?: string; retryCount?: number };
export function cachedTomatoConverterNames(cgi: object, qq: string, uid: string, now = Date.now() / 1000) {
  const raw = activityCache(cgi, qq, uid, TOMATO_PLUGIN, () => now).get('ptc_names');
  if (typeof raw !== 'string') return [];
  try {
    const entries = JSON.parse(raw);
    return Array.isArray(entries) ? entries.filter(e => Array.isArray(e?.tools) && Array.isArray(e.exItems))
      .map(e => ({ tools: e.tools as string[], prizes: e.exItems as string[] })) : [];
  } catch { return []; }
}
const statuses = { FAILED: 'error', SUCCESSED: 'online', NOT_ENABLE: 'disabled', NOT_POGRESS: 'inactive' } as const;
// Preserve the response checks from activities that distinguish numeric zero from text.
const strictActivityCodes = new Set([
  'FarmFriend', 'FarmPartConversion', 'FarmSpring', 'FarmYanLingSign',
  'PastureChristmasLuckGift', 'PastureJingLingQiYu', 'PastureLianHuan', 'PastureShouHuoShiGuang',
]);
const strictActionCodes: Readonly<Record<string, readonly string[]>> = {
  FarmWuHuaMiXin: ['2401001', '2401002', '2401005'],
  FarmYanLingChouKa: ['2314001', '2314002', '2400001', '2316002', '2315001'],
};
const pause = (seconds: number) => new Promise(resolve => setTimeout(resolve, seconds * 1000));
export const hasActivityProgram = (id: string) => Object.hasOwn(programs, id) || id === 'AppFarm30LiBaoTeMai';

function offerNumber(value: unknown, expected: 0 | 1) {
  return value === expected || value === String(expected);
}

function firstOffer(items: unknown, key: 'id' | 'index') {
  if (!Array.isArray(items)) return;
  // Count numeric aliases as conflicting rows, but require the selected key to be canonical.
  const matches = items.filter(row => row?.[key] == 1);
  if (matches.length === 1 && offerNumber(matches[0][key], 1)) return matches[0] as Record<string, unknown>;
}

export async function runActivityProgram(ctx: NativeModuleContext, id: string, rule: Rule, plugin: string) {
  const tomato = tomatoRoster.find(row => row.module === id)!;
  const entry = isRingPluginId(plugin) ? ringRoster.find(row => row.module === id)! : tomato;
  const activityId = entry.id ?? '';
  const clock = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  const catalog = ctx.magicPoolRewards;
  const window = catalog?.activityWindows?.[activityId];
  const inWindow = () => Boolean(window && clock() >= window.start && clock() <= window.end);
  const lastDay = () => inWindow() && experienceDay(clock()) === experienceDay(window!.end);
  const hour = () => new Date((clock() + 28800) * 1000).getUTCHours();
  const getInfo = (type: string, key: string) => {
    const farm = type === 'farm';
    const list = (farm ? catalog?.activityData?.farm : catalog?.activityData?.ranch) ?? [];
    const names = farm ? ['entranceController', 'moduleABName', 'activitymodule'] : ['id', 'module_abname', 'activity_module'];
    return key ? list.find(row => names.some(name => row[name] === key)) : undefined;
  };
  let actions = 0, authExpired = false, cooldown = false, detail = '';
  function getFarmActivityInfo(key?: string) {
    if (!key) return catalog?.activityData?.farm ?? [];
    const info = getInfo('farm', key);
    if (id === 'AppFarm30XingKongQiYuan' && info &&
        ![1, 2, 3, 4, 5].every(group => Array.isArray(info['huoyuetask' + group]))) {
      detail = '星空祈愿的活跃任务配置不完整';
      return undefined;
    }
    return info;
  }
  let deferredOffer = false;
  const result = (status: ActivityRunStatus) => ({ status, actions, authExpired, cooldown, claimed: actions > 0,
    detail: [detail || entry.name, deferredOffer ? '礼包价格需在游戏内确认' : ''].filter(Boolean).join(' / ') });
  function freeMineGift() {
    const info = getInfo('farm', activityId);
    const dates = parseMagicPoolActivityWindow(info?.start_time, info?.expire_time);
    if (!dates || dates.start !== window?.start || dates.end !== window.end) return false;
    const gift = firstOffer(info?.Tablist, 'index');
    return offerNumber(gift?.price, 0) && offerNumber(gift?.isFree, 1);
  }
  function freeStarGift() {
    if (id !== 'AppFarm30XingKongQiYuan' || !inWindow()) return false;
    const pack = firstOffer(getInfo('farm', activityId)?.chaozhilibao, 'id');
    return offerNumber(pack?.buyneed, 0);
  }
  function allowFreeOffer(act: string) {
    if (act === 'xkqy_buy' && freeStarGift()) return true;
    deferredOffer = true;
    return false;
  }
  const stop = Symbol();
  const halt = (reason: string): never => { detail = reason; throw stop; };
  let stopped = false;
  const request = async ({ url, data = {}, query, name, retryCount }: RequestOptions) => {
    if (stopped) throw stop;
    const route = /^\{!(nc|mc)\}([a-z_\d]+)$/.exec(url);
    if (!route) return halt('未知活动请求');
    const path = route[2], act = String(data.act);
    // The original labels these as free purchases. Require a zero price or leave
    // confirmation to the game client. This adapter has no payment transport.
    if (act === 'xkqy_buy' && (data.id !== 1 || !freeStarGift())) return halt('星空祈愿礼包价格未确认为零或活动已结束');
    if (act === 'buy' && !(id === 'AppFarm30LiBaoTeMai' && url === '{!nc}act_ios_50' &&
        data.id === 1 && inWindow() && freeMineGift())) return halt('礼包价格需在游戏内确认');
    if (act === '2400002' || act === '2406002') return halt('礼包价格需在游戏内确认');
    const read = path === 'query' || path === 'magicquery' || path === 'cgi_farm_index' ||
      /index$/i.test(act) || path === 'exchange' && ['2231011', '2231010', '2231004'].includes(act);
    const target = query ? path + '?' + new URLSearchParams(query) : path;
    const attempts = read && retryCount === 3 ? activityQueryAttempts(plugin) : 1;
    const reply = await ctx.cgi.callShark(route[1] as 'nc' | 'mc', target, data, attempts);
    authExpired = Boolean(reply.authExpired);
    cooldown = Boolean(reply.banUntil || reply.freqCooldownUntil);
    if (authExpired || cooldown || !reply.data || typeof reply.data !== 'object') {
      stopped = true;
      return halt(authExpired ? '登录态失效' : cooldown ? '活动请求冷却中' : '活动请求未确认');
    }
    const response = reply.data as Record<string, any>;
    const usesPackage = id === 'FarmMuGuang' && (act === '2405002' || act === '2407002');
    const strictCode = strictActivityCodes.has(id) || strictActionCodes[id]?.includes(act);
    const confirmed = usesPackage ? Boolean(response.pkg) : strictCode ? response.ecode === 0 : response.ecode == 0;
    const alreadyClaimed = id === 'FarmYanLingSign' && act === '2416003' && response.direction === '已经领取过了';
    if (!read && confirmed && !alreadyClaimed) actions++;
    if (!confirmed) detail = String(response.direction || name || '活动请求失败');
    return response;
  };
  const delayed = async (options: RequestOptions) => { await pause(2); return request(options); };
  const store = activityCache(ctx.cgi, ctx.qq, ctx.uId, plugin, clock);
  const log = (s: unknown) => {
    detail = String(s);
    ctx.log?.(tomato.type === 'pasture' ? 'ranch' : 'farm', detail);
  };
  const ranch = ctx.ranchActivityVip?.();
  const client = ctx.activityPlayerClient ?? readActivityPlayerClient(ctx);
  try {
    if (id === 'AppFarm30LiBaoTeMai') {
      if (!rule.app_farm_libaotemai) return result('disabled');
      if (!inWindow()) return result('inactive');
      const data = await delayed({ url: '{!nc}act_ios_50', data: { act: 'index', ...client, appid: '353' }, retryCount: 3 });
      if (data.ecode != 0) return result('error');
      if (data.num != 0) {
        detail = '本期礼包已处理';
        return result('online');
      }
      if (!freeMineGift()) {
        detail = '礼包可在游戏内确认领取';
        return result('online');
      }
      const gift = await delayed({url:'{!nc}act_ios_50', data:{act:'buy',id:1,...client,appid:'353'}});
      if (gift.ecode != 0) return result('error');
      log(`获得手农礼包特卖免费礼包奖励，获得[${activityRewardText(gift.pkg)}]`);
      return result('claimed');
    }
    const execute = programs[id as keyof typeof programs];
    const status = await execute({
      activityName: entry.name, activityType: tomato.type, activityId: entry.id,
      allowFreeOffer,
      player: { rule, uid: ctx.uId, uin: ctx.qq, ...client, farm_vip_expired: ctx.farmVipExpiresAt?.() ?? 0,
        pasture_vip_expired: ranch?.expiresAt ?? 0, pasture_vip_level: ranch?.vip ?? 0 },
      logger: { log, warn: log, error: log }, request, delayRequest: delayed, delay: pause, timestamp: clock,
      time: { getHours: hour, isToday: (v: unknown) => Number(v) > 0 && experienceDay(Number(v)) === experienceDay(clock()),
        getString: () => new Date((clock() + 28800) * 1000).toISOString().slice(0, 19).replace('T', ' ') },
      cache: store, ErrCode: statuses, isExchangeTime: () => hour() >= 20,
      parseQQListStr: (value: unknown) => typeof value === 'string' ? (value.match(/\d+/g) ?? []).map(Number) : [],
      utils: { isActivityInPogress: inWindow, isActivityLastDay: lastDay,
        getActivityLeftDay: () => window ? Math.max(0, Math.floor((Date.parse(experienceDay(window.end)) - Date.parse(experienceDay(clock()))) / 86400000)) : 0,
        getActivityInfo: getInfo, getFarmActivityInfo,
        getXmlConfigElement: (_file: string, _root: string, _table: string, options: {name: string}) => catalog?.activityDetails?.[options.name],
        convertPkgToStr: activityRewardText },
    });
    return result(status === 'online' && actions ? 'claimed' : status ?? 'online');
  } catch (error) {
    if (error !== stop) throw error;
    return result(cooldown ? 'idle' : 'error');
  }
}
