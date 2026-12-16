/**
 * QQ 农场/牧场/鱼塘/2.0/鲨鱼插件统一 CGI 客户端 (0x6ebda4 / 0x69a0c4 / 0x6cffe8 / 0x6e0d04 / 0x6ceeb8)：
 *   - 签名：farmTime + farmKey/farmKey2（Delete(salt, 1, farmTime mod 10) 后 MD5）+ appid (353/358) + g_tk 自动追加
 *   - 362 项原生动作表：callNC(267 项 TNCActionType) / callMC(95 项 TMCActionType)
 *   - 25 鲨鱼插件统一通道：callShark('nc'|'ncf'|'mc', path, params)（严格 *.qq.com HTTPS 白名单）
 *   - 已确认的桌面查询、赶产、清理和成品出售对不可读与超时回包最多尝试四次，每次重试前等待 1000 毫秒
 *   - 桌面农牧请求使用独立队列，普通回包后分别等 1 秒和 5 秒。网页节拍可用 pacing=false 关闭
 *       * 回包 serverTime.time 自动校时 + 自适应平均 RTT 统计
 *       * 频率过快 / 外挂警告 3 连触发 180s 熔断冷却；解析 direction 中 yyyy-mm-dd HH:MM:SS 解封时间
 *       * NOT_FOUND_KEY_ErrNotFriend 标记非好友；统一 authExpired=true 触发单账号隔离停机
 */
import { AsyncLocalStorage } from 'node:async_hooks';
import { readFileSync } from 'node:fs';
import { join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { SaxesParser } from 'saxes';
import { preserveLongFriendId } from '../friendLists.js';
import { ranchIntegerReviver, ranchInventoryInt32, ranchInventoryInt64, ranchJsonLongInteger, ranchRosterName, ranchTextIsZero } from '../workers/modules/ranchInventoryFields.js';
import { buildFarmSign, isSharkAuthExpired, QqSession } from './session.js';
import { MC_ACTIONS, NC_ACTIONS, type ActionDef, type McActionName, type NcActionName } from './actionRegistry.js';

export type CgiWorkDomain = 'farm' | 'ranch';
export const MAX_WORKSHOP_SALE_ATTEMPTS = 4;
type AutomaticWorkPermission = (domain: CgiWorkDomain, action: string, attempts: number) => boolean;
const automaticWork = new AsyncLocalStorage<AutomaticWorkPermission>();

export class AutomaticWorkSuspended extends Error {
  constructor() { super('当前场景的自动工作已暂停'); }
}

export function withAutomaticWork<T>(allowed: AutomaticWorkPermission, run: () => Promise<T>): Promise<T> {
  const parent = automaticWork.getStore();
  return automaticWork.run(parent ? (domain, action, attempts) => parent(domain, action, attempts) && allowed(domain, action, attempts) : allowed, run);
}

/** Posted work starts with the permission for its own task. */
export function withIndependentAutomaticWork<T>(allowed: AutomaticWorkPermission, run: () => Promise<T>): Promise<T> {
  return automaticWork.run(allowed, run);
}

export interface CgiReply {
  ok: boolean;
  raw: string;
  data: unknown;
  message: string;
  authExpired?: boolean;
  notFriend?: boolean;
  banUntil?: number;
  freqCooldownUntil?: number;
  httpStatus?: number;
  ranchFriendParsed?: boolean;
  ranchRewardReadReturned?: boolean;
  ranchWriteReturned?: boolean;
  ranchCubExperienceId?: number | null;
  ranchProductRecovery?: 'collected' | 'unconfirmed';
  ranchStealAmounts?: number[];
  rttMs?: number;
  attempts?: number;
}

export interface CgiRuntimeEvents {
  onFreqCooldown?: (untilMs: number, reason: string) => void;
  onBanDetected?: (untilMs: number, direction: string) => void;
  ranchSessionRevision?: () => number;
  onDesktopAuthExpired?: (reason: string) => void;
  onAuthWarning?: (detail: string) => void;
  onRanchNativeReply?: (action: McActionName, reply: CgiReply) => void | Promise<void>;
  onFarmNativeReply?: (action: NcActionName, reply: CgiReply, params: Readonly<Record<string, string | number>>) => void;
}

const nativeFarmRoutes = new Map<string, Array<{ name: NcActionName; channel: string; fields: [string, string][] }>>();
for (const def of Object.values(NC_ACTIONS)) {
  const { name, channel, url } = def;
  if (!url || ('disabled' in def && def.disabled)) continue;
  const address = new URL(url.replaceAll('%s', 'qzone'));
  const route = address.pathname.slice(address.pathname.lastIndexOf('/') + 1);
  const actions = nativeFarmRoutes.get(route) ?? [];
  actions.push({ name, channel, fields: [...address.searchParams] });
  nativeFarmRoutes.set(route, actions);
}

function nativeFarmAction(actionKey: string, channel: string, rawUrl: string,
  params: Readonly<Record<string, string | number>>): NcActionName | undefined {
  if (Object.hasOwn(NC_ACTIONS, actionKey)) return actionKey as NcActionName;
  if (actionKey.startsWith('shark:') || (channel !== 'nc' && channel !== 'farm')) return undefined;
  const [path, query] = rawUrl.split('?');
  const route = path.slice(path.lastIndexOf('/') + 1);
  const fields = new URLSearchParams(query);
  return nativeFarmRoutes.get(route)?.filter((definition) =>
    definition.fields.every(([key, value]) => (fields.get(key) ?? String(params[key] ?? '')) === value))
    .sort((a, b) => b.fields.length - a.fields.length || Number(b.channel === channel) - Number(a.channel === channel))[0]?.name;
}

function unavailableNativeAction(def: ActionDef): CgiReply {
  const reason = def.disabled ? '原版动作已停用' : '原版端点未确认';
  return { ok: false, raw: '', data: null, message: `${reason} (${def.name})` };
}

// QQHelper 0x6ebda4 / 0x69a0c4 同时把部分服务端繁忙提示计为频率警告。
const FREQ_WARN_RE = /操作频率过快|操作太频繁|请求过于频繁|访问过于频繁|操作频繁[,，]请(?:在1分钟后重试|稍后再试|歇会再试)|过于频繁[,，]歇一会再来|系统繁忙[,，]请稍候重试/;
// 鲨鱼扩展/活动接口（shark:*）对过期/未开放活动经常返回「系统繁忙，请稍候重试」，仅真正频率警告才计入 180s 全局熔断。
const SHARK_FREQ_WARN_RE = /操作频率过快|操作太频繁|请求过于频繁|访问过于频繁|操作频繁[,，]请(?:在1分钟后重试|稍后再试|歇会再试)|过于频繁[,，]歇一会再来/;
const BAN_DATE_RE = /(\d{4}-\d{2}-\d{2}\s+\d{2}:\d{2}:\d{2})/;

/** 1:1 鲨鱼 Next (host_executor.rs)：仅当响应 JSON 的 ecode === -10004 时判定为授权过期，不额外猜测其他错误码或文案 */
function detectAuthExpired(data: unknown): boolean {
  return isSharkAuthExpired(data);
}

const desktopLoginMessage = '请重新登录';
const authExpiredMessage = '账号授权已过期，请重新扫码授权';

function desktopLoginRefused(domain: CgiWorkDomain, raw: string, data: unknown): boolean {
  const reply = data as Record<string, unknown> | null;
  return reply?.errorContent === desktopLoginMessage || (domain === 'farm'
    && (raw.includes('NOT FOUND KEY NoLogin') || raw.includes('Your browse does not support frame!')));
}

type DesktopSessionCheck = 'valid' | 'expired' | 'unavailable';

interface DesktopLoginState {
  revision?: number;
  misses: number;
  firstAt: number;
  nextCheckAt: number;
  check?: Promise<DesktopSessionCheck>;
}

export function isRetryableError(data: unknown): boolean {
  if (!data || typeof data !== 'object') return false;
  const rec = data as Record<string, unknown>;
  if (String(rec.errorType ?? '').toLowerCase() === 'timeout') return true;
  const ecode = Number(rec.ecode ?? rec.errorCode);
  if (ecode === -10000) return true;
  return false;
}

/** Native dispatchers check the errorType text and signed Int64 ecode (0x6ec8ac and 0x69a8c0). */
function desktopNativeTimedOut(data: unknown): boolean {
  if (!data || typeof data !== 'object') return false;
  const receipt = data as Record<string, unknown>;
  return receipt.errorType === 'timeOut' || ranchInventoryInt64(receipt.ecode) === -10000n;
}

function extractDirection(data: unknown): string {
  if (!data || typeof data !== 'object') return '';
  const rec = data as Record<string, unknown>;
  return String(rec.direction ?? rec.errorContent ?? rec.msg ?? '');
}

function preserveLongFamilyId(key: string, value: unknown, context?: { source: string }): unknown {
  if (key === 'needNum' || key === 'compeleted_num') {
    return ranchJsonLongInteger(value, context) ?? value;
  }
  return preserveLongFriendId(key === 'QQ' || key === 'family_id' || key === 'id' ? 'uin' : key, value, context);
}

function familyShopField(this: unknown, key: string, value: unknown, context?: { source: string }): unknown {
  if (Array.isArray(this) || ['daily_shop_draw', 'xianbi', 'type', 'id', 'num'].includes(key)) {
    return ranchJsonLongInteger(value, context) ?? value;
  }
  return preserveLongFamilyId(key, value, context);
}

export const birdHelpListReviver = ranchIntegerReviver('rank', 'lv');
function birdFieldsWithName(...integerFields: string[]) {
  const integers = ranchIntegerReviver(...integerFields);
  return function(this: unknown, key: string, value: unknown, context?: { source: string }) {
    if (key === 'name' && typeof value === 'number') return ranchRosterName(value, context?.source);
    return integers.call(this, key, value, context);
  };
}
const familyTreeFields = ranchIntegerReviver('shake_num', 'max_hongbaoNum', 'shake_ts');
const familyApplicationFields = ranchIntegerReviver('apply_ts', 'id', 'status');
const familyApplicantFields = ranchIntegerReviver('QQ', 'farm_lv');
const familyMemberFields = ranchIntegerReviver('level', 'day_contribution_ts', 'uin');
const deepSeaFields = ranchIntegerReviver('ecode', 'index', 'status', 'stamp', 'level', 'unlockArea', 'oil', 'coin', 'exp',
  'addCoin', 'addExp', 'id', 'num', 'high', 'areaid', 'jg', 'wz', 'shb', 'xy', /^vt\d+$/);
function familyHomeFields(key: string, value: unknown, context?: { source: string }): unknown {
  if (['lv', 'level', 'memNum', 'family_id', 'shop_lv', 'curr_num', 'contribution', 'sign_ts'].includes(key)) return ranchJsonLongInteger(value, context) ?? value;
  return preserveLongFamilyId(key, value, context);
}
const pastureFields = ranchIntegerReviver('money', 'user.money', 'goldDiamond', 'exp', 'yellowstatus', 'vip', 'last_t',
  'wo_zj', 'wo_tj', 'peng_zj', 'peng_tj', 'animalFood', 'striketime', 'totalCome', 'cId', 'buyTime', 'serial',
  'status', 'statusNext', 'growTime', 'growTimeNext', 'num', 'lv', 'animalid', 'index', 'endtime', 'time', 'taskId', 'taskFlag', 'errorCode', 'ecode');
// JSON visits a flag value before revealing its parent key. Keep the exact token until that visit.
const pendingFlagIntegers = new WeakMap<object, Map<string, string>>();
const pendingGuardNames = new WeakMap<object, string>();
function pastureHomeReviver(this: unknown, key: string, value: unknown, context?: { source: string }) {
  if (value && typeof value === 'object') {
    if (key === 'guard') {
      const name = pendingGuardNames.get(value);
      if (name !== undefined) (value as Record<string, unknown>).name = name;
    }
    if (key === 'stealflag') {
      for (const [id, exact] of pendingFlagIntegers.get(value) ?? []) (value as Record<string, unknown>)[id] = exact;
    }
    pendingFlagIntegers.delete(value);
  } else if (key === 'name' && typeof value === 'number' && this && typeof this === 'object') {
    pendingGuardNames.set(this, ranchRosterName(value, context?.source));
  } else if (this && typeof this === 'object' && !Array.isArray(this) && /^ *[+$\-0-9x]/i.test(key)) {
    const exact = ranchJsonLongInteger(value, context);
    if (exact !== undefined) {
      const entries = pendingFlagIntegers.get(this) ?? new Map<string, string>();
      entries.set(key, exact);
      pendingFlagIntegers.set(this, entries);
    }
  }
  return pastureFields.call(this, key, value, context);
}
function namedRanchRows(nameField: string, ...integerFields: string[]) {
  const fields = ranchIntegerReviver(...integerFields);
  const numericNames = new WeakMap<object, string>();
  return function(this: unknown, key: string, value: unknown, context?: { source: string }) {
    if (key === nameField && typeof value === 'number' && this && typeof this === 'object') {
      numericNames.set(this, ranchRosterName(value, context?.source));
    }
    if (key === '' && Array.isArray(value)) {
      for (const row of value) {
        const name = numericNames.get(row);
        if (name !== undefined) row[nameField] = name;
      }
    }
    return fields.call(this, key, value, context);
  };
}

function pastureSaleReviver(key: string, value: unknown, context?: { source: string }) {
  if (key === 'errorContent') return ranchRosterName(value, context?.source);
  if (key === 'money' || key === 'goldDiamond' || key === 'ecode') return ranchJsonLongInteger(value, context) ?? value;
  return preserveLongFriendId(key, value, context);
}

function ranchRewardPackageReviver(key: string, value: unknown, context?: { source: string }) {
  if ((key === 'name' || key === 'num') && typeof value === 'number') return ranchRosterName(value, context?.source);
  if (key === 'ecode' || key === 'vt1033' || key === 'vt1029') return ranchJsonLongInteger(value, context) ?? value;
  return preserveLongFriendId(key, value, context);
}

function ranchSpriteReceiptFields(key: string, value: unknown, context?: { source: string }) {
  if ((key === 's' || key === 'direction' || key === 'QQ') && typeof value === 'number') return ranchRosterName(value, context?.source);
  if (key === 'ecode' || key === 'addExp') return ranchJsonLongInteger(value, context) ?? value;
  return preserveLongFriendId(key, value, context);
}

const farmLandQuoteFields = ranchIntegerReviver('code', 'ecode', 'level', 'money', 'coupon', 'place', 'cd',
  'bai', 'huang', 'red', 'cropid', 'qicai', 'sanse', 'lan');
const farmLandActions = new Set([
  'CheckNewLand', 'OpenLand', 'CheckNewRedLand', 'OpenRedLand', 'OpenBlackLand', 'OpenGoldLand',
  'OpenPurpleLand', 'OpenBlueLand', 'OpenBlackGoldLand',
]);

const ranchReplyRevivers = new Map<string, ReturnType<typeof ranchIntegerReviver>>([
  ['NCMPHome', ranchIntegerReviver('level', 'landlevel', 'landlevel2', 'vt2464', 'vt2173', 'vt2174', 'vt2537', 'add', /^\d+$/)],
  ['NCMPUseTool', ranchIntegerReviver('vt2537')],
  ['NCMPPKHome', ranchIntegerReviver('vt853', 'dayLeftPkNums', 'dayLeftRefreshNums', 'dayGiftStamp', 'monthGiftStamp', 'finduin', /^\d+$/)],
  ['NCMPPKMatchPK', ranchIntegerReviver('zhanli')],
  ['NCMPPKDayGift', ranchIntegerReviver('name', 'num')],
  ['NCMPPKMonthGift', ranchIntegerReviver('name', 'num')],
  ['NCMPPKExchangeHome', ranchIntegerReviver('vt853', 'exShop', 'exShopLimit', 'exShop2', 'exShopLimit2')],
  ['NCMPPKExchange', ranchIntegerReviver('vt853', 'name', 'num')],
  ['NCMPHero', ranchIntegerReviver('heroIndex', 'heroId', 'heroLevel', 'heroExp', 'attack', 'defend', 'physical',
    'attackCanAdd', 'defendCanAdd', 'physicalCanAdd', 'leftPhysical')],
  ['NCMPCrop', ranchIntegerReviver('crop_id', 'crop_num', 'seed_num')],
  ['NCMPAddFood', ranchIntegerReviver('addAttack', 'addDefend', 'addPhysical', 'level', 'heroExp', 'leftPhysical')],
  ['NCMPMissionHome', ranchIntegerReviver('ecode', 'score', 'score_ex_flag', /^\d+$/)],
  ['NCMPMissionGift', ranchIntegerReviver('ecode', 'num')],
  ['NCMPMissionBox', ranchIntegerReviver('ecode', 'num')],
  ['NCMPHistory', ranchIntegerReviver('ecode', 'limit', 'isVictory', 'stamp', 'leftTool')],
  ['NCMPPickUp', ranchIntegerReviver('ecode', 'num')],
  ['NCMPVIPHome', ranchIntegerReviver('ecode', 'drawday')],
  ['NCMPVIPDayGift', ranchIntegerReviver('ecode', 'num')],
  ['NCMPXYHome', ranchIntegerReviver('ecode', 'rankaward', 'daycount', 'dayaward', 'weekscore')],
  ['NCMPXYGetDailyLastGift', ranchIntegerReviver('ecode', 'num')],
  ['NCMPXYGetDailyGift', ranchIntegerReviver('ecode', 'num')],
  ['NCMPXYGetWeeklyGift', ranchIntegerReviver('ecode', 'num')],
  ['MyFish', ranchIntegerReviver('fid', 'num', 'pearl')],
  ['NCFishHistory', ranchIntegerReviver('fid', 'num', /^\d+$/)],
  ['NCFishGetBookGift', ranchIntegerReviver('pearl')],
  ['NCLevelUpPool', ranchIntegerReviver('fid', 'need')],
  ['NCBag', ranchIntegerReviver('fId', 'cId', 'id', 'tId', 'amount', 'type', 'isLock')],
  ['GetBag', ranchIntegerReviver('cId', 'type', 'price', 'isLock')],
  ['SaleSeed', ranchIntegerReviver('code')],
  ['SaleCrop', ranchIntegerReviver('code')],
  ['SaleAll', ranchIntegerReviver('code')],
  ['FishSale', ranchIntegerReviver('code')],
  ['NCGetTimeFarm', ranchIntegerReviver('id', 'status', 'count', 'timemoney', 'timeenergy', 'level')],
  ['cgi_farm_time_space', ranchIntegerReviver('timemoney', 'timeenergy', 'level')],
  ['NCTimeUpgradeCheck', ranchIntegerReviver('target', 'needlv', 'needenergy', 'needtimemoney')],
  ['NCCheckTimeSeed', ranchIntegerReviver('itemtype', 'itemid', 'id', 'limitmax', 'curnum')],
  ['NCTimeBuySeed', ranchIntegerReviver('id', 'num')],
  ['NCTimePlant', ranchIntegerReviver('tmpexp')],
  ['Planting', ranchIntegerReviver(/^(?:\d+\.)?(?:code|exp|farmlandIndex|cId)$/)],
  ['PlantingVIP', ranchIntegerReviver('ecode', 'exp', 'landid', 'cId')],
  ['BuySeed', ranchIntegerReviver('code', 'ecode')],
  ['Scarify', ranchIntegerReviver(/^(?:\d+\.)?(?:code|exp|farmlandIndex|cId)$/)],
  ['ScarifyVIP', ranchIntegerReviver('exp', 'landid', 'id', 'num')],
  ['NCTimeGetTaskGift', ranchIntegerReviver('num')],
  ['NCTimeNPCGift', ranchIntegerReviver('ecode', 'name', 'num', 'add_silver', 'add_favor', 'favor_lv', 'favor', 'favormax')],
  ['NCTimeExCrop', ranchIntegerReviver('ecode', /^(?:vt|crop)_\d+$/)],
  ['FishRaise', ranchIntegerReviver('code', 'fid')],
  ['BuyFish', ranchIntegerReviver('code', 'ecode', 'name', 'num', 'money')],
  ['Unlock', ranchIntegerReviver('code', 'ecode', 'money')],
  ['NCBuyDQ', ranchIntegerReviver('code', 'ecode', 'coupon')],
  ['FishStore', ranchIntegerReviver('fid', 'num')],
  ['FishHarvest', ranchIntegerReviver('code', 'fid', 'o', 'exp')],
  ['NCTool', ranchIntegerReviver('tId', 'effect', 'type')],
  ['NCUseTool', ranchIntegerReviver('code', 'ecode', 'errorCode')],
  ['UseFishTool', ranchIntegerReviver('code')],
  ['NCFishUsePearl', ranchIntegerReviver('free_stamp', 'free_times', 'type', 'id', 'num')],
  ['NCFishPiece', ranchIntegerReviver('free_stamp', 'free_times', 'id', 'index', 'type', 'exnum', 'ex')],
  ['NCMussleGift', ranchIntegerReviver('pearl')],
  ['NCFishPDHome', ranchIntegerReviver('id', 'male_stamp', /^fmale_stamp\d*$/)],
  ['NCFishGet', ranchIntegerReviver('id', 'num', 'type')],
  ['NCMussleHome', ranchIntegerReviver('pearl', 'productCalcTime', 'productEndTime')],
  ['NCMussleHarvest', ranchIntegerReviver('pearl')],
  ['NCMussleTool', ranchIntegerReviver('id', 'num')],
  ['NCMussleFeed', ranchIntegerReviver('productCalcTime', 'productEndTime')],
  ['NCMussleSick', ranchIntegerReviver('productCalcTime', 'nextSickTime')],
  ['NCGetWish', ranchIntegerReviver('ecode', 'reg', 'send', 'status', 'w_num', 'max_wish', 'lv', 'grow', 'next_lv',
    'self', 'self_lasttime', 'tool', 'freeStarTime', 'star_lv', 'star_exp', 'star_limit', 'vstar', 'cost_star', 'type', 'id')],
  ['NCHelpWish', ranchIntegerReviver('ecode', 'gift_type', 'gift_num', 'self_lv', 'self_grow', 'self_next_lv', 'self_status')],
  ['NCHiveHome', ranchIntegerReviver('honey')],
  ['NCWorkHome', function (key, value, context) {
    if (Array.isArray(this) || ['level', 'free_work', 'work', 'freeCDTimes', 'cdtool', 'workRecipe', 'num', 'worktime', 'canNextWorkTime', 'index', 'uin'].includes(key)) {
      return ranchJsonLongInteger(value, context) ?? value;
    }
    return preserveLongFriendId(key, value, context);
  }],
  ['NCOrderHome', ranchIntegerReviver('ecode', 'level', 'type', 'itemid', 'num', 'freeCDTimes', 'CDTool', 'timestamp', 'canRefreshTime')],
  ['NCOrderCommit', ranchIntegerReviver('ecode', 'times')],
  ['NCOrderCancel', ranchIntegerReviver('ecode')],
  ['NCOrderFreeCD', ranchIntegerReviver('ecode')],
  ['NCXTHome', ranchIntegerReviver('ecode', /^(?:saleInfo\.)?sale(?:MoneyType|Itemid|ItemNum)$/)],
  ['NCXTHarvest', ranchIntegerReviver('ecode', 'add')],
  ['farmNewVipGift', ranchIntegerReviver('ecode', 'name', 'num')],
  ['OpenVIPLand', ranchIntegerReviver('ecode')],
  ['farmUpgradeVipLand', ranchIntegerReviver('ecode', 'level')],
  ['NCHBHome', ranchIntegerReviver('score', 'id')],
  ['NCHBOrderHome', ranchIntegerReviver('ecode', 'type', 'num', 'needId', 'needNum', 'sunRatio', 'status', 'special')],
  ['NCHBOrderRefresh', ranchIntegerReviver('ecode', 'type', 'num', 'needId', 'needNum', 'sunRatio', 'status', 'special')],
  ['NCHBOrderCommit', ranchIntegerReviver('ecode', 'type', 'num', 'needId', 'needNum', 'sunRatio', 'status', 'special')],
  ['NCWorkHarvest', ranchIntegerReviver('add', 'ecode')],
  ['cgi_farm_getusercrop', ranchIntegerReviver('cId', 'amount', 'isLock')],
  ['GetStorage', ranchIntegerReviver('cId', 'amount', 'isLock')],
  ['Steal', function (key, value, context) {
    if (Array.isArray(this) || key === 'ecode' || key === 'errorCode') return ranchJsonLongInteger(value, context) ?? value;
    return preserveLongFriendId(key, value, context);
  }],
  ['HarvestP', ranchIntegerReviver()],
  ['HarvestA', function (key, value, context) {
    if (Array.isArray(this) || key === 'newanimal' || key === 'newstart3' || key === 'newseries') {
      return ranchJsonLongInteger(value, context) ?? value;
    }
    return preserveLongFriendId(key, value, context);
  }],
  ['GetMyPasture', pastureHomeReviver],
  ['SaleAnimal', pastureSaleReviver],
  ['SaleAllAnimal', pastureSaleReviver],
  ['SaleAllCub', pastureSaleReviver],
  ['SaleCub', function (key, value, context) {
    if ((key === 'name' || key === 'num') && typeof value === 'number') return ranchRosterName(value, context?.source);
    // The retry branch reads ecode as Int64 before the sale handler compares its text.
    if (key === 'ecode' || key === 'money') return ranchJsonLongInteger(value, context) ?? value;
    return preserveLongFriendId(key, value, context);
  }],
  ['LockAnimal', ranchIntegerReviver('code', 'ecode')],
  ['GetMCXunBaoHome', ranchIntegerReviver('ecode', 'id', 'type', 'status', 'stamp', 'level', 'vt1033', 'vt1029')],
  ['MCXunBaoDig', ranchIntegerReviver('ecode', 'id', 'type', 'status', 'stamp', 'vt1033', 'vt1029')],
  ['MCXunBaoHarvest', ranchRewardPackageReviver],
  ['MCHitCanHome', ranchIntegerReviver('ecode')],
  ['MCHitCan', ranchRewardPackageReviver],
  ['MCVIP', ranchIntegerReviver('ecode')],
  ['MCVIPGift', ranchIntegerReviver('ecode')],
  ['MCFreeSPHome', ranchIntegerReviver('ecode')],
  ['MCFreeSPGet', ranchSpriteReceiptFields],
  ['MCSpriteBuyTool', ranchIntegerReviver('ecode')],
  ['MCSpriteBag', ranchIntegerReviver('ecode', 'type', 'id', 'num')],
  ['MCGetSprite', ranchIntegerReviver('ecode', 'regStamp', 'rankNo', 'GiftMcexp', 'GiftGold', 'GiftRenqi', 'l_star', 'l_draw',
    'pkTime', 'pkTime2', 'pkTime3', 'opt_id', 'mood')],
  ['MCGetPKGift', ranchSpriteReceiptFields],
  ['MCSpriteUseTool', ranchSpriteReceiptFields],
  ['MCSpriteRank', ranchSpriteReceiptFields],
  ['MCSpritePlay', ranchIntegerReviver('ecode', 'add_exp', 'add_coin', 'add_mcExp')],
  ['MCSpritePK', ranchIntegerReviver('ecode', 'score', 'pk_addCoin', 'pk_addGold', 'pk_addHouseExp', 'pk_addToy')],
  ['SignHomeMC', ranchIntegerReviver('ecode', 'can_draw', 'month_days')],
  ['SignDayMC', ranchIntegerReviver('ecode', 'can_draw', 'month_days')],
  ['SignDrawMC', ranchIntegerReviver('ecode')],
  ['MCBeforeSign', ranchIntegerReviver('ecode', 'code', 'bonus', 'days')],
  ['MCSign', ranchIntegerReviver('ecode', 'code', 'id', 'canNum')],
  ['ranchMobileSigninInfo', ranchIntegerReviver('count')],
  ['ranchMobileSignin', ranchIntegerReviver('ecode', 'type', 'id', 'val')],
  ['ranchAlarmGift', ranchIntegerReviver('ecode', 'type', 'id', 'num')],
  ['MCAcceptTask', ranchIntegerReviver('ecode', 'taskId', 'taskFlag')],
  ['MCUpdateTask', function (key, value, context) {
    if (key === 'taskDesc') return ranchRosterName(value, context?.source);
    if (key === 'ecode') return ranchJsonLongInteger(value, context) ?? value;
    return preserveLongFriendId(key, value, context);
  }],
  ['GetMCFriend', namedRanchRows('userName', 'pastrueExp', 'uId', 'uin')],
  ['GetMCHelp', ranchIntegerReviver('b', 'p', 't', 'g')],
  ['MCItems', namedRanchRows('itemName', 'itemId', 'price', 'exp')],
  ['MCBuyItem', ranchIntegerReviver('code', 'addExp', 'money')],
  ['MyMCItems', ranchIntegerReviver('itemId', 'itemValidTime')],
  ['MCAnimalDonate', ranchIntegerReviver('cId', 'money', 'ecode')],
  ['Post', ranchIntegerReviver('code', 'status', 'cId', 'addExp')],
  ['KillMosquito', ranchIntegerReviver('num', 'addExp', 'code')],
  ['ClearDejecta', ranchIntegerReviver('num', 'repNum', 'code')],
  ['BuyAnimal', ranchIntegerReviver('errorCode', 'ecode', 'addExp', 'num')],
  ['RaiseCub', ranchIntegerReviver('cId', 'serial', 'addExp', 'ecode')],
  ['MCGetBooksGift', ranchIntegerReviver('num')],
  ['NCGetBooksGift', ranchIntegerReviver('num')],
  ['NCWeeklyGift', function(key, value, context) {
    if (key === 'itemTip' && typeof value === 'number') return ranchRosterName(value, context?.source);
    return preserveLongFriendId(key, value, context);
  }],
  ['NCGetSXMoney', ranchIntegerReviver('money')],
  ['NCDoSG', ranchIntegerReviver('cost')],
  ['NCExchangeDQ', function(key, value, context) {
    if (key === 'code') return ranchJsonLongInteger(value, context) ?? value;
    if ((key === 'add_coupon' || key === 'cost_money') && typeof value === 'number') return ranchRosterName(value, context?.source);
    return preserveLongFriendId(key, value, context);
  }],
  ['NCFuseHome', ranchIntegerReviver('num', 'box', 'cid', 'price', 'plant_time', 'helperWorkTime', 'helperVailTime')],
  ['NCFuseHarvest', function(key, value, context) {
    if (key === 'add' && typeof value === 'number') return ranchRosterName(value, context?.source);
    return preserveLongFriendId(key, value, context);
  }],
  ['MCBooksShare', ranchIntegerReviver('code')],
  ['OpenWoPe', ranchIntegerReviver('code', 'lv', 'money')],
  ['CheckWoPe', ranchIntegerReviver('level', 'money')],
  ['MCReSearch', ranchIntegerReviver('ecode')],
  ['MCCheckBooksList', ranchIntegerReviver()],
  ['MCGetBag', ranchIntegerReviver('ecode', 'type', 'tId', 'amount', 'price', 'lv')],
  ['BirdBag', ranchIntegerReviver('id', 'num')],
  ['MCFullBag', ranchIntegerReviver('id', 'ecode')],
  ['AddFood', ranchIntegerReviver('ecode', 'total', 'added', 'errorContent')],
  ['AddFriendFood', ranchIntegerReviver('code', 'ecode', 'added', 'direction')],
  ['BuyFood', ranchIntegerReviver('code', 'ecode', 'direction')],
  ['GetMyHigh', ranchIntegerReviver('code', 'aid', 'tid', 'status', 'stamp', 'stars', 'num',
    'helperWorkTime', 'helperVailTime', 'vipFree', 'cuihuaji', 'helptimes')],
  ['FeedHigh', ranchIntegerReviver('code', 'stamp')],
  ['HelpHigh', ranchIntegerReviver('code', 'ecode')],
  ['BuyHighFeed', ranchIntegerReviver('code')],
  ['HarvestHigh', ranchIntegerReviver('code', 'exp', 'add')],
  ['HighUseTool', ranchIntegerReviver('code')],
  ['SaleHigh', ranchIntegerReviver('code')],
  ['GetTreeHome', birdFieldsWithName('reg', 'id', 'lv', 'rank', 'status', 'work_t', 'ftime', 'tree_lv', 'piece', 'power', 'feather', 'flimit', 'sz_s', 'sz_t')],
  ['BirdHelpList', birdHelpListReviver],
  ['BirdHarvest', ranchIntegerReviver('output', 'power', 'feather')],
  ['HelpBirdHarvest', birdFieldsWithName('num', 'power')],
  ['MCTool', ranchIntegerReviver('type', 'id', 'effect')],
  ['MCUseTool', ranchIntegerReviver('ecode')],
  ['MCGetStorage', namedRanchRows('cName', 'ecode', 'type', 'cId', 'amount', 'price', 'lv')],
  ['GetAnimals', ranchIntegerReviver('cId', 'price', 'goldprice', 'productprice', 'byproductprice', 'output', 'harvestpExp', 'harvestbExp', 'isvip')],
  ['MCMyHistory', ranchIntegerReviver('cId', 'harvest', 'scrounge')],
]);

function preserveFarmTaskId(key: string, value: unknown, context?: { source: string }): unknown {
  if (key === 'money' || key === 'exp' || key === 'coupon' || key === 'yellowstatus' || key === 'itemId' || key === 'o'
    || key === 'vip' || key === 'lv_gift' || key === 'last_t' || key === 'level') return ranchJsonLongInteger(value, context) ?? value;
  if ((key === 'taskId' || key === 'taskFlag') && typeof value === 'number' && context && !Number.isSafeInteger(value)
    && /^-?\d+$/.test(context.source)) return context.source;
  return preserveLongFriendId(key, value, context);
}

function farmTaskUpdateField(key: string, value: unknown, context?: { source: string }): unknown {
  if (key === 'direction' && typeof value === 'number') return ranchRosterName(value, context?.source);
  return preserveFarmTaskId(key, value, context);
}

export function extractServerTimeSec(data: unknown, domain?: CgiWorkDomain): number | null {
  if (!data || typeof data !== 'object') return null;
  const rec = data as Record<string, unknown>;
  const st = rec.serverTime as Record<string, unknown> | number | undefined;
  if (domain === 'ranch') {
    // 0x69a2a6 checks the full integer. 0x6e4e20 sign-extends its low dword for the clock offset.
    const seconds = ranchInventoryInt64(st && typeof st === 'object' ? st.time : undefined);
    return seconds === 0n ? null : Number(BigInt.asIntN(32, seconds));
  }
  if (typeof st === 'number' && Number.isFinite(st) && st > 1_000_000_000) return st;
  if (st && typeof st === 'object') {
    const t = Number(st.time);
    if (Number.isFinite(t) && t > 1_000_000_000) return t;
  }
  const topT = Number(rec.time);
  if (Number.isFinite(topT) && topT > 1_000_000_000) return topT;
  return null;
}

function sleep(ms: number): Promise<void> {
  return new Promise(resolve => setTimeout(resolve, ms));
}

type CropWarehousePage = { rows: readonly unknown[]; requestedAt: number; pendingStallReturn?: boolean };
// These actions read a snapshot. The NCGetWish registration form is a separate write.
const desktopReadActions = new Set([
  'GetMyFarm', 'cgi_farm_index', 'GetFriend', 'GetHelp', 'GetStorage', 'cgi_farm_getusercrop',
  'GetBag', 'cgi_farm_seed_list', 'NCBag', 'NCTool', 'MyItems', 'NCGetTimeFarm',
  'NCInvitList',
  'MyFish', 'NCFishHistory', 'NCFishPDHome', 'NCMussleHome', 'NCGetWish', 'NCHiveHome',
  'NCWorkHome', 'NCMyWorkList', 'NCOrderHome', 'NCFuseHome', 'NCXTHome',
  'NCMPHome', 'NCMPHero', 'NCMPCrop', 'NCMPTowerHome', 'NCMPXYHome', 'NCQTHome', 'NCQTOrderHome', 'NCQTShopHome',
  'GetMyPasture', 'GetMCFriend', 'GetMCHelp', 'MCGetBag', 'MCGetStorage', 'GetAnimals', 'GetTreeHome', 'BirdBag',
]);
const cropWarehouseWrites = new Set([
  'cgi_farm_set_lock', 'cgi_farm_sale', 'cgi_farm_saleall', 'cgi_farm_steal_v2', 'cgi_farm_work_do', 'cgi_farm_order_commit',
  'cgi_farm_xiaotan_salenpc', 'cgi_farm_xiaotan_showgoods', 'cgi_farm_xiaotan_offgoods', 'cgi_farm_xiaotan_buygoods',
]);

// 0x7087d8 looks up the current warehouse record without an age check.
export const STALL_CROP_WAREHOUSE = { allowPendingReturns: true, maxAgeMs: Infinity } as const;

export class CgiClient {
  avgRttMs = 0;
  cooldownUntil = 0;
  banUntil = 0;
  private lastAuxiliaryAction = '';
  private lastAuxiliaryReplyAt = 0;
  private desktopWire: Record<CgiWorkDomain, Promise<void>> = { farm: Promise.resolve(), ranch: Promise.resolve() };
  private freqWarnStreak = 0;
  private pacingEnabled = false;
  private maxRetries?: number;
  private desktopLogin: DesktopLoginState = { misses: 0, firstAt: 0, nextCheckAt: 0 };
  private oauthVerifyState?: { auth: unknown; validUntil: number; inFlight?: Promise<'valid' | 'expired'> };
  private oauthWarnAt = new Map<string, number>();
  private cropWarehouse = new Map<boolean, CropWarehousePage>();
  private cropWarehouseLastRead = new Map<boolean, number>();
  private cropWarehouseRevision = 0;
  private cropWarehouseSequence = 0;
  private cropWarehouseWritesPending = 0;
  private wishHomeSession?: { actor: string; revision?: number; closed: boolean; queue: Promise<void> };

  constructor(
    private sess: QqSession,
    private zone = '',
    private events: CgiRuntimeEvents = {},
  ) {}

  /** 开启或关闭本账号的发包节拍。 */
  setPacing(enabled: boolean): void { this.pacingEnabled = enabled; }
  setMaxRetries(n: number): void { this.maxRetries = Math.max(1, Math.min(4, Math.floor(n))); }

  private appendGtkIfNeeded(url: string, channel: 'nc' | 'farm' | 'mc' | 'hydra' | 'ams'): string {
    if (channel === 'mc') return url;
    const gtk = this.sess.gtk();
    if (!gtk || /[?&]g_tk=/.test(url)) return url;
    return `${url}${url.includes('?') ? '&' : '?'}g_tk=${encodeURIComponent(gtk)}`;
  }

  private async paceAuxiliary(actionKey: string): Promise<void> {
    if (!this.pacingEnabled || this.lastAuxiliaryReplyAt === 0) return;
    const minGap = actionKey === this.lastAuxiliaryAction ? 800 : 350 + Math.floor(Math.random() * 300);
    const elapsed = Date.now() - this.lastAuxiliaryReplyAt;
    if (elapsed < minGap) await sleep(minGap - elapsed);
  }

  private async takeDesktopWire(domain: CgiWorkDomain): Promise<() => void> {
    const previous = this.desktopWire[domain];
    let release!: () => void;
    this.desktopWire[domain] = new Promise<void>(resolve => { release = resolve; });
    await previous;
    return release;
  }

  private updateRtt(rttMs: number): void {
    if (this.avgRttMs === 0) this.avgRttMs = rttMs;
    else if (rttMs < this.avgRttMs * 2) this.avgRttMs = Math.round((this.avgRttMs + rttMs) / 2);
  }

  private blockedRequest(bypassCooldown: boolean): CgiReply | undefined {
    const now = Date.now();
    if (this.banUntil > now) {
      return { ok: false, raw: '', data: null, message: `系统限制冷却中，解封时间 ${new Date(this.banUntil).toLocaleString()}`, banUntil: this.banUntil };
    }
    if (!bypassCooldown && this.cooldownUntil > now) {
      return { ok: false, raw: '', data: null, message: '操作频率过快，180秒冷却中', freqCooldownUntil: this.cooldownUntil };
    }
  }

  private desktopLoginState(revision: number | undefined): DesktopLoginState {
    if (this.desktopLogin.revision !== revision) this.desktopLogin = { revision, misses: 0, firstAt: 0, nextCheckAt: 0 };
    return this.desktopLogin;
  }

  private noteDesktopLogout(state: DesktopLoginState): void {
    if (state.misses++ === 0) state.firstAt = Date.now();
  }

  private emitAuthWarning(key: string, detail: string, throttleMs = 60_000): void {
    if (!this.events.onAuthWarning) return;
    const now = Date.now();
    if (throttleMs > 0 && now - (this.oauthWarnAt.get(key) ?? 0) < throttleMs) return;
    this.oauthWarnAt.set(key, now);
    try { this.events.onAuthWarning(detail); } catch { /* ignore */ }
  }

  /**
   * 收到单接口 ecode=-10004 时，对 OAuth 主凭据做一次去重二次校验，防止腾讯接口偶发 -10004 误杀正常在线会话。
   * 仅当 QqSession 持有 OAuth auth 且具备 verify() 方法时启用（兼容无 auth 的 mock/旧会话单测）。
   */
  private async confirmOAuthExpired(actionKey: string, url: string, raw: string): Promise<'valid' | 'expired'> {
    const auth = this.sess.auth;
    if (!auth || typeof this.sess.verify !== 'function') return 'expired';
    if (!this.oauthVerifyState || this.oauthVerifyState.auth !== auth) {
      this.oauthVerifyState = { auth, validUntil: 0 };
    }
    const state = this.oauthVerifyState;
    const shortUrl = (() => { try { const u = new URL(url); return `${u.pathname}${u.search}`.slice(0, 80); } catch { return url.slice(0, 80); } })();
    const snippet = raw.replace(/\s+/g, ' ').slice(0, 120);
    if (Date.now() < state.validUntil) {
      this.emitAuthWarning(actionKey, `接口 ${actionKey}(${shortUrl}) 返回 ecode=-10004，主授权刚校验有效，已忽略误报`);
      return 'valid';
    }
    if (!state.inFlight) {
      state.inFlight = (async (): Promise<'valid' | 'expired'> => {
        await sleep(600);
        if (this.sess.auth !== auth) return 'valid';
        const check = await this.sess.verify(() => this.sess.auth === auth, false);
        if (this.sess.auth !== auth) return 'valid';
        if (check.expired) return 'expired';
        if (check.ok) state.validUntil = Date.now() + 15_000;
        return 'valid';
      })().finally(() => { state.inFlight = undefined; });
    }
    const verdict = await state.inFlight;
    if (verdict === 'expired') {
      this.emitAuthWarning(`expired:${actionKey}`, `接口 ${actionKey}(${shortUrl}) 返回 ecode=-10004（${snippet}），主授权二次校验确认已失效`, 0);
    } else {
      this.emitAuthWarning(actionKey, `接口 ${actionKey}(${shortUrl}) 返回 ecode=-10004（${snippet}），二次校验主授权仍有效，已忽略误报并继续运行`);
    }
    return verdict;
  }

  private expireDesktopAuthorization(reply: CgiReply): CgiReply {
    this.events.onDesktopAuthExpired?.(authExpiredMessage);
    return { ...reply, ok: false, authExpired: true, message: authExpiredMessage };
  }

  private verifyDesktopSession(domain: CgiWorkDomain, state: DesktopLoginState): Promise<DesktopSessionCheck> {
    if (state.check) return state.check;
    if (Date.now() < state.nextCheckAt) return Promise.resolve('unavailable');
    const { qq, uId } = this.sess;
    const check = async (): Promise<DesktopSessionCheck> => {
      if (!this.sess.hasCredentials() || (!qq && !uId)) return 'expired';
      const options = { desktopRecovery: false };
      const reply = domain === 'farm'
        ? await this.request('nc', NC_ACTIONS.GetMyFarm.url, this.farmHomeForm('0', ''), 'GetMyFarm', false, false, 1, options)
        : await this.request('mc', MC_ACTIONS.GetMyPasture.url, { flag: 1, newitem: 2 }, 'GetMyPasture', false, false, 1, options);
      if (state.revision !== this.events.ranchSessionRevision?.() || qq !== this.sess.qq || uId !== this.sess.uId) return 'unavailable';
      if (reply.authExpired || desktopLoginRefused(domain, reply.raw, reply.data)) {
        if (this.sess.auth && typeof this.sess.verify === 'function') {
          const verdict = await this.confirmOAuthExpired(
            domain === 'farm' ? 'GetMyFarm(verify)' : 'GetMyPasture(verify)',
            domain === 'farm' ? NC_ACTIONS.GetMyFarm.url : MC_ACTIONS.GetMyPasture.url,
            reply.raw,
          );
          if (state.revision !== this.events.ranchSessionRevision?.() || qq !== this.sess.qq || uId !== this.sess.uId) return 'unavailable';
          if (verdict === 'valid') {
            state.misses = 0;
            state.nextCheckAt = 0;
            return 'valid';
          }
        }
        return 'expired';
      }
      if (!reply.ok || isRetryableError(reply.data)) return 'unavailable';
      const home = reply.data as { user?: { uId?: string | number; uinLogin?: string | number; uin?: string | number } } | null;
      const user = home?.user;
      const uid = String(user?.uId ?? '');
      const account = String(user?.uinLogin ?? user?.uin ?? '');
      if ((uid && uId && uid !== uId) || (account && qq && account !== qq)) return 'expired';
      if (!(uid && uid === uId) && !(account && account === qq)) return 'unavailable';
      state.misses = 0;
      state.nextCheckAt = 0;
      return 'valid';
    };
    state.nextCheckAt = Date.now() + 30_000;
    state.check = check().finally(() => { state.check = undefined; });
    return state.check;
  }

  resetCropWarehouse(): void {
    this.cropWarehouse.clear();
    this.cropWarehouseLastRead.clear();
    this.cropWarehouseRevision++;
  }

  cachedCropWarehouse({ allowPendingReturns = false, maxAgeMs = 60_000 } = {}): [readonly unknown[], readonly unknown[]] | undefined {
    const ordinary = this.cropWarehouse.get(false);
    const purchased = this.cropWarehouse.get(true);
    if (this.cropWarehouseWritesPending || !ordinary || !purchased
      || (!allowPendingReturns && (ordinary.pendingStallReturn || purchased.pendingStallReturn))
      || performance.now() - Math.min(ordinary.requestedAt, purchased.requestedAt) >= maxAgeMs) return;
    return [ordinary.rows, purchased.rows];
  }

  private debitCropWarehouse(pages: Map<boolean, CropWarehousePage>, params: Record<string, string | number>): void {
    const id = Number(params.itemid);
    const count = Number(params.num);
    if (!Number.isSafeInteger(id) || id <= 0 || !Number.isSafeInteger(count) || count <= 0) return;
    for (const bought of [false, true]) {
      const page = pages.get(bought);
      if (!page) return;
      const index = page.rows.findIndex((value) => {
        const row = value as Record<string, unknown> | null;
        return row && ranchInventoryInt32(row.cId ?? row.id) === id && ranchInventoryInt32(row.amount) > 0;
      });
      if (index < 0) continue;
      const rows = [...page.rows];
      const row = rows[index] as Record<string, unknown>;
      const remaining = ranchInventoryInt32(row.amount) - count;
      if (remaining < 0) return;
      rows[index] = { ...row, amount: remaining };
      this.cropWarehouse = new Map(pages).set(bought, { ...page, rows });
      return;
    }
  }

  /** 底层统一执行器（对应 0x6ebda4 NC & 0x69a0c4 MC） */
  private async execute(
    channel: 'nc' | 'farm' | 'mc' | 'hydra' | 'ams', rawUrl: string, params: Record<string, string | number>,
    actionKey: string, syncClock = false, bypassCooldown = false, attemptLimit?: number,
  ): Promise<CgiReply> {
    const observe = this.events.onFarmNativeReply;
    const native = observe && nativeFarmAction(actionKey, channel, rawUrl, params);
    const request = async () => {
      const revision = this.events.ranchSessionRevision?.();
      const reply = await this.request(channel, rawUrl, params, actionKey, syncClock, bypassCooldown, attemptLimit);
      if (native && revision === this.events.ranchSessionRevision?.()) observe(native, reply, params);
      return reply;
    };
    if (channel !== 'nc' && channel !== 'farm') return request();
    const [path, query] = rawUrl.split('?');
    const route = path.slice(path.lastIndexOf('/') + 1);
    const fields = new URLSearchParams(query);
    if (route === 'cgi_farm_getusercrop') {
      const purchased = String(params.buyway ?? fields.get('buyway') ?? '') === '1';
      const revision = this.cropWarehouseRevision;
      const requestedAt = performance.now();
      const sequence = ++this.cropWarehouseSequence;
      const reply = await request();
      if (!this.cropWarehouseWritesPending && revision === this.cropWarehouseRevision
        && (this.cropWarehouseLastRead.get(purchased) ?? 0) < sequence) {
        this.cropWarehouseLastRead.set(purchased, sequence);
        const data = reply.data as Record<string, unknown> | null;
        if (reply.ok && !reply.authExpired && Number(data?.ecode ?? data?.errorCode ?? 0) === 0
          && Number(data?.code ?? 1) === 1 && Array.isArray(data?.crop)) {
          this.cropWarehouse.set(purchased, { rows: data.crop, requestedAt });
        } else this.cropWarehouse.delete(purchased);
      }
      return reply;
    }

    const act = String(params.act ?? fields.get('act') ?? '');
    const seedLock = route === 'cgi_farm_set_lock' && String(params.locktype ?? fields.get('locktype')) === '1';
    const changesStock = (!seedLock && cropWarehouseWrites.has(route)) || (route === 'cgi_farm_plant' && act === 'harvest')
      || (route === 'cgi_farm_seedhb' && act === '2')
      || (route === 'cgi_farm_time_space' && (act === 'batchharvest' || act === 'sell')) || (route === 'exchange' && act === '2033004');
    if (!changesStock) return request();
    const delisting = route === 'cgi_farm_xiaotan_offgoods';
    const debitsStock = route === 'cgi_farm_xiaotan_showgoods' || route === 'cgi_farm_xiaotan_salenpc';
    const previous = (delisting || debitsStock) && this.cachedCropWarehouse(STALL_CROP_WAREHOUSE) && new Map(this.cropWarehouse);
    this.cropWarehouseWritesPending++;
    this.resetCropWarehouse();
    const revision = this.cropWarehouseRevision;
    let reply: CgiReply | undefined;
    try {
      reply = await request();
      return reply;
    } finally {
      const uncontested = revision === this.cropWarehouseRevision && this.cropWarehouseWritesPending === 1;
      this.cropWarehouseWritesPending--;
      this.resetCropWarehouse();
      const data = reply?.data as Record<string, unknown> | null | undefined;
      if (previous && uncontested && reply && !reply.authExpired && !reply.banUntil
        && !reply.freqCooldownUntil && !isRetryableError(data)) {
        const code = data?.ecode;
        const confirmed = reply.ok && ranchTextIsZero(code);
        const error = typeof code === 'number' || typeof code === 'string' ? Number(code) : NaN;
        if (delisting && confirmed) {
          // 0x71cf60 leaves the warehouse unchanged after a successful delisting.
          for (const [bought, page] of previous) this.cropWarehouse.set(bought, { ...page, pendingStallReturn: true });
        } else if (delisting && Number.isSafeInteger(error) && error < 0) {
          this.cropWarehouse = previous;
        } else if (debitsStock && confirmed) {
          this.debitCropWarehouse(previous, params);
        }
      }
    }
  }

  private async request(
    channel: 'nc' | 'farm' | 'mc' | 'hydra' | 'ams',
    rawUrl: string,
    params: Record<string, string | number>,
    actionKey: string,
    syncClock = false,
    bypassCooldown = false,
    attemptLimit?: number,
    options?: { domain?: CgiWorkDomain; referer?: string; desktopRecovery?: boolean },
  ): Promise<CgiReply> {
    const allowed = automaticWork.getStore();
    const domain = options?.domain ?? (channel === 'mc' || Object.hasOwn(MC_ACTIONS, actionKey) ? 'ranch' : 'farm');
    if (allowed && !allowed(domain, actionKey, 0)) throw new AutomaticWorkSuspended();
    const blocked = this.blockedRequest(bypassCooldown);
    if (blocked) return blocked;

    let url = rawUrl.replace(/^http:\/\//i, 'https://').replace(/%s/g, this.zone || 'qzone');
    if (!url.startsWith('https://')) {
      const host = channel === 'mc'
        ? `mc.${this.zone || 'qzone'}.qq.com`
        : channel === 'farm'
          ? `farm.${this.zone || 'qzone'}.qq.com`
          : (this.zone ? `farm.${this.zone}.qq.com` : 'nc.qzone.qq.com');
      url = `https://${host}/cgi-bin/${url.replace(/^\/+/, '')}`;
    }
    url = this.appendGtkIfNeeded(url, channel);
    const host = new URL(url).hostname;
    const nativeFarm = (channel === 'nc' || channel === 'farm') && Object.hasOwn(NC_ACTIONS, actionKey);
    const ranchFriendEnter = channel === 'mc' && actionKey === 'GetMyPasture' && params.uId !== undefined;
    const spriteRegistration = actionKey === 'MCGetSprite' && (String(params.step) === '1' || String(params.step) === '2');
    const spriteContest = actionKey === 'MCSpritePK' && params.team !== undefined;
    const ranchInventoryRead = channel === 'mc' && (actionKey === 'MCGetBag' || actionKey === 'MCGetStorage');
    const ranchRewardRead = channel === 'mc' && attemptLimit === undefined
      && (actionKey === 'GetMCXunBaoHome' || actionKey === 'MCHitCanHome' || actionKey === 'SignHomeMC' || actionKey === 'MCBeforeSign'
        || actionKey === 'MCFreeSPHome' || actionKey === 'MCSpriteBag' || (actionKey === 'MCGetSprite' && !spriteRegistration)
        || actionKey === 'MCSpriteRank' || (actionKey === 'MCSpritePK' && !spriteContest));
    const ranchRead = ranchInventoryRead || ranchRewardRead;
    const ranchPost = channel === 'mc' && actionKey === 'Post';
    const ranchGrass = channel === 'mc' && (actionKey === 'AddFood' || actionKey === 'AddFriendFood' || actionKey === 'BuyFood');
    const ranchFeed = ranchGrass || (channel === 'mc' && actionKey === 'MCUseTool');
    const ranchCleanup = channel === 'mc' && (actionKey === 'KillMosquito' || actionKey === 'ClearDejecta');
    const ranchSale = channel === 'mc' && attemptLimit === undefined
      && (actionKey === 'SaleAnimal' || actionKey === 'SaleCub' || actionKey === 'SaleAllAnimal' || actionKey === 'SaleAllCub');
    const ranchMutation = channel === 'mc' && attemptLimit === undefined
      && (actionKey === 'MCAnimalDonate' || actionKey === 'BuyAnimal' || actionKey === 'RaiseCub'
        || actionKey === 'MCAcceptTask' || actionKey === 'MCUpdateTask'
        || actionKey === 'MCXunBaoDig' || actionKey === 'MCXunBaoHarvest'
        || actionKey === 'MCVIP' || actionKey === 'MCVIPGift' || actionKey === 'MCHitCan'
        || actionKey === 'MCFreeSPGet' || actionKey === 'MCSpriteBuyTool'
        || spriteRegistration || spriteContest || actionKey === 'MCGetPKGift' || actionKey === 'MCSpriteUseTool' || actionKey === 'MCSpritePlay'
        || actionKey === 'SignDayMC' || actionKey === 'SignDrawMC' || actionKey === 'MCSign' || actionKey === 'MCFullBag'
        || actionKey === 'MCGetBooksGift' || actionKey === 'MCBooksShare');
    const ranchLock = channel === 'mc' && attemptLimit === undefined && actionKey === 'LockAnimal';
    const ranchWrite = ranchSale || ranchMutation || ranchLock;
    const ranchAcceptDecoded = ranchFriendEnter || ranchRead || ranchWrite;
    const workshopSale = actionKey === 'NCWorkSale';
    const farmTask = actionKey === 'NCAcceptTask' || actionKey === 'NCUpdateTask';
    const farmVipWrite = actionKey === 'farmNewVipGift' || actionKey === 'OpenVIPLand' || actionKey === 'farmUpgradeVipLand';
    const farmFriendAccept = actionKey === 'NCAcceptFri';
    const farmHome = actionKey === 'GetMyFarm';
    const farmLand = farmLandActions.has(actionKey);
    const farmLandQuote = farmLand && (actionKey === 'CheckNewLand' || actionKey === 'CheckNewRedLand'
      || params.op === 0 || params.op === '0');
    const deepSeaOpen = actionKey === 'NCQTHome' && (params.id === 1 || params.id === '1');
    const deepSeaWrite = deepSeaOpen || actionKey === 'NCQTUnlockQT' || actionKey === 'NCQTUnlockOrder'
      || actionKey === 'NCQTGo' || actionKey === 'NCQTCallBack' || actionKey === 'NCQTHarvest'
      || actionKey === 'NCQTOrderCommit' || actionKey === 'NCQTOrderRefresh' || actionKey === 'NCQTShopBuy'
      || actionKey === 'NCQTPlusDeep' || actionKey === 'NCQTLevelUpQT'
      || actionKey === 'NCQTGetOil' || actionKey === 'NCQTOilRef';
    const familyAction = actionKey.startsWith('NCJZ');
    const desktopRead = farmLandQuote || (!deepSeaOpen && desktopReadActions.has(actionKey)
      && (actionKey !== 'NCGetWish' || params.reg === undefined));
    const retryUnreadable = desktopRead || ranchPost || ranchCleanup || ranchFeed || ranchWrite || ranchRewardRead
      || workshopSale || deepSeaWrite || farmTask || farmFriendAccept;
    const limit = attemptLimit ?? (workshopSale ? MAX_WORKSHOP_SALE_ATTEMPTS
      : ranchPost || ranchCleanup || ranchFeed || ranchWrite || ranchRead || deepSeaWrite || farmTask || farmFriendAccept
        ? 4 : this.maxRetries ?? (desktopRead ? 4 : 2));
    const revision = this.events.ranchSessionRevision?.();
    const desktop = (channel === 'nc' || channel === 'farm' || channel === 'mc') && !actionKey.startsWith('shark:');
    const loginState = desktop && options?.desktopRecovery !== false ? this.desktopLoginState(revision) : undefined;
    const retryDesktopRead = desktopRead && attemptLimit === undefined
      ? async (attempts: number): Promise<CgiReply> => {
        const reply = await this.request(channel, rawUrl, params, actionKey, syncClock, bypassCooldown, 1,
          { ...options, desktopRecovery: false });
        return { ...reply, attempts: attempts + (reply.attempts ?? 0) };
      }
      : undefined;

    let attempts = 0;
    const writePending = ranchWrite ? { ranchWriteReturned: false } : {};
    let lastReply: CgiReply = { ok: false, raw: '', data: null, message: channel === 'mc' ? '牧场发包错误' : '农场发包错误',
      ...writePending };
    const hasWorkPermission = () => {
      if (!allowed || allowed(domain, actionKey, attempts)) return true;
      // Preserve the uncertain result when an in-flight write loses permission to retry.
      if ((workshopSale || ranchWrite) && attempts > 0) return false;
      throw new AutomaticWorkSuspended();
    };

    while (attempts < limit) {
      if (attempts > 0) await sleep(1000);
      if (!desktop) await this.paceAuxiliary(actionKey);
      // The original account waits for login recovery before sending queued requests.
      const checkingSession = loginState?.check;
      const checkedSession = checkingSession ? await checkingSession : undefined;
      if (!hasWorkPermission()) return lastReply;
      if (revision !== this.events.ranchSessionRevision?.()) return lastReply;
      if (checkedSession === 'expired') return this.expireDesktopAuthorization(lastReply);
      if (checkedSession === 'unavailable') return lastReply;
      const releaseWire = desktop && this.pacingEnabled ? await this.takeDesktopWire(domain) : undefined;
      try {
        if (loginState?.check && loginState.check !== checkingSession) continue;
        if (!hasWorkPermission()) return lastReply;
        if (revision !== this.events.ranchSessionRevision?.()) return lastReply;
        const block = this.blockedRequest(bypassCooldown);
        if (block) return attempts ? { ...block, attempts } : block;
        attempts++;

        const farmSec = Math.floor((channel === 'mc' ? this.sess.ranchNow?.() ?? this.sess.now() : this.sess.now()) / 1000);
        const merged: Record<string, string> = {};
        if (channel === 'mc') {
          // 0x6e0d04 serializes farmTime and appid=358.
          merged.farmTime = String(farmSec);
          merged.appid = '358';
          if (this.sess.uId && params.uIdx === undefined) merged.uIdx = this.sess.uId;
        } else if (channel !== 'hydra') {
          // 0x6cffe8 serializes the farm signature and appid=353.
          const sign = buildFarmSign(farmSec);
          merged.farmTime = sign.farmTime;
          merged.farmKey = sign.farmKey;
          merged.farmKey2 = sign.farmKey2;
          merged.appid = '353';
          if (familyAction) {
            merged.uIdx = this.sess.uId || '0';
            merged.uinY = this.sess.qq;
          }
        }
        for (const [k, v] of Object.entries(params)) {
          if (v !== undefined && v !== null) merged[k] = String(v);
        }

        const body = new URLSearchParams(merged).toString();
        const t0 = Date.now();
        const res = await this.sess.fetch(url, {
          method: 'POST',
          headers: {
            'Content-Type': 'application/x-www-form-urlencoded',
            'Referer': options?.referer ?? `https://${host}/`,
            'X-Requested-With': 'XMLHttpRequest',
          },
          body,
        });
        const rttMs = Date.now() - t0;
        const raw = await res.text();
        if (revision !== this.events.ranchSessionRevision?.()) return { ...lastReply, attempts };
        const receivedAt = Date.now();
        if (!desktop) {
          this.lastAuxiliaryReplyAt = receivedAt;
          this.lastAuxiliaryAction = actionKey;
        }
        this.updateRtt(rttMs);

        // 0x6cd3e4 supplies a response body only for HTTP 200.
        if ((nativeFarm || ranchGrass || ranchRead || ranchWrite) && res.status !== 200) {
          const action = channel === 'mc' ? '牧场' : farmTask ? '农场任务' : farmHome ? '农场首页' : farmLand ? '农场土地' : '农场';
          lastReply = { ok: false, raw: channel === 'mc' ? raw : '', data: null, httpStatus: res.status, rttMs, attempts,
            message: `${action}请求失败（HTTP ${res.status}）`, ...writePending };
          if (retryUnreadable && attempts < limit) continue;
          return lastReply;
        }

        const participantUins = actionKey === 'shark:nc:cgi_farm_family_xianzhen'
          || (actionKey === 'shark:nc:cgi_farm_family' && params.act === 'manager' && params.manager_type === 'look')
          || (actionKey === 'shark:nc:query' && String(params.act) === '2010029')
          || (actionKey === 'shark:nc:exchange' && [2231010, 2231011].includes(Number(params.act)));
        const reviver = actionKey.startsWith('NCQT') ? deepSeaFields
          : actionKey === 'NCJZShopList' || actionKey === 'NCJZXBHome' ? familyShopField
          : actionKey === 'NCJZHome' ? familyHomeFields
          : actionKey === 'NCJZTreeHome' ? familyTreeFields
          : actionKey === 'NCJZMyJoin' ? familyApplicationFields
          : actionKey === 'NCJZAcceptList' ? familyApplicantFields
          : actionKey === 'NCJZMemberList' ? familyMemberFields
          : familyAction ? preserveLongFamilyId
          : farmLand ? farmLandQuoteFields
          : actionKey === 'NCUpdateTask' ? farmTaskUpdateField
          : actionKey === 'GetMyFarm' || actionKey === 'cgi_farm_index' || actionKey === 'shark:nc:cgi_farm_index'
          || actionKey === 'NCAcceptTask' ? preserveFarmTaskId
          : actionKey === 'GetFriend'
          || actionKey === 'NCInvitList' || actionKey === 'shark:mc:cgi_farm_getFriendList'
          || actionKey === 'shark:nc:cgi_farm_getFriendList' || participantUins
          ? preserveLongFriendId : ranchReplyRevivers.get(actionKey);
        let data: unknown = null;
        let parsed = false;
        try {
          data = JSON.parse(raw, reviver);
          parsed = true;
        } catch {
          const cbMatch = raw.match(/^\s*[A-Za-z0-9_$.]+\(([\s\S]*)\)\s*;?\s*$/);
          if (cbMatch) {
            try {
              data = JSON.parse(cbMatch[1], reviver);
              parsed = true;
            } catch { data = raw; }
          } else {
            data = raw;
          }
        }
        // A decoded scalar or array can reach the grass handlers, where its named fields are empty.
        if (parsed && ranchFeed && (data === null || typeof data !== 'object' || (ranchGrass && Array.isArray(data)))) data = {};

        // Registered pasture actions use 0x69a0c4. Its HTTP reader (0x6cd3e4)
        // supplies a response body only for status 200.
        const failedPastureHttp = channel === 'mc' && Object.hasOwn(MC_ACTIONS, actionKey) && res.status !== 200;
        if (syncClock && !failedPastureHttp && (domain !== 'ranch' || !allowed || allowed(domain, actionKey, attempts))) {
          const st = extractServerTimeSec(data, domain);
          if (st !== null) this.sess.syncServerUnixSec(st, domain);
        }

        // 0x6ec706–0x6ec721 checks the spaced raw marker for farm steal. Keep the deployed underscore variant.
        if ((actionKey === 'Scrounge' && raw.includes('NOT FOUND KEY ErrNotFriend'))
          || (!ranchPost && !ranchCleanup && raw.includes('NOT_FOUND_KEY_ErrNotFriend'))) {
          return { ok: false, raw, data, message: '对方不是好友(ErrNotFriend)', notFriend: true, rttMs, attempts };
        }

        const dir = extractDirection(data);
        // 连续第 3 次警告即开启 180 秒冷却，保留 Web 端已有的保护阈值。
        const freqRe = actionKey.startsWith('shark:') ? SHARK_FREQ_WARN_RE : FREQ_WARN_RE;
        if (freqRe.test(raw) || freqRe.test(dir)) {
          this.freqWarnStreak++;
          if (this.freqWarnStreak >= 3) {
            this.freqWarnStreak = 0;
            this.cooldownUntil = Date.now() + 180_000;
            this.events.onFreqCooldown?.(this.cooldownUntil, '操作频率过快，已触发 180 秒自动冷却');
            return { ok: false, raw, data, message: '操作频率过快，请检查设置（180秒冷却）', freqCooldownUntil: this.cooldownUntil, rttMs, attempts };
          }
        } else {
          this.freqWarnStreak = 0;
        }

        // 1:1 0x6ebda4 lines 473-549：解析系统封禁截止时间 yyyy-mm-dd HH:MM:SS
        const banMatch = dir.match(BAN_DATE_RE);
        if (banMatch && /限制|封禁|外挂|关闭|禁止|锁定/.test(dir)) {
          const until = Date.parse(banMatch[1].replace(' ', 'T') + '+08:00');
          if (Number.isFinite(until) && until > Date.now()) {
            this.banUntil = until;
            this.events.onBanDetected?.(until, dir);
            return { ok: false, raw, data, message: dir, banUntil: until, rttMs, attempts };
          }
        }

        const authExpired = detectAuthExpired(data);
        if (authExpired) {
          if (options?.desktopRecovery !== false && this.sess.auth && typeof this.sess.verify === 'function') {
            releaseWire?.();
            const verdict = await this.confirmOAuthExpired(actionKey, url, raw);
            if (revision !== this.events.ranchSessionRevision?.()) return { ...lastReply, attempts };
            if (verdict === 'valid') {
              return { ok: false, raw, data, message: dir || '接口返回临时授权异常(-10004)，主授权仍有效已跳过', rttMs, attempts };
            }
          }
          return { ok: false, raw, data, message: authExpiredMessage, authExpired: true, rttMs, attempts };
        }

        // 0x6ec81f and 0x69a838 store the current action before comparing it. A serial reply waits from receipt.
        if (releaseWire && data !== null && typeof data === 'object') {
          const wait = (domain === 'farm' ? 1000 : 5000) - (Date.now() - receivedAt);
          if (wait > 0) await sleep(wait);
          if (revision !== this.events.ranchSessionRevision?.()) return { ...lastReply, attempts };
        }

        if (desktop && desktopLoginRefused(domain, raw, data)) {
          const refused = { ok: false, raw, data, message: desktopLoginMessage, rttMs, attempts };
          if (!loginState) return refused;
          releaseWire?.();
          // 0x69a93c–0x69a9f2 does a single short reread while fewer than five rereads have failed.
          if (domain === 'ranch' && loginState.misses < 5 && retryDesktopRead) {
            const retry = await retryDesktopRead(attempts);
            if (revision !== this.events.ranchSessionRevision?.() || retry.authExpired || retry.banUntil || retry.freqCooldownUntil) return retry;
            if (retry.data === null || typeof retry.data !== 'object' || desktopLoginRefused(domain, retry.raw, retry.data)) {
              this.noteDesktopLogout(loginState);
            } else loginState.misses = 0;
            return retry;
          }
          this.noteDesktopLogout(loginState);
          if (loginState.misses >= 5) {
            const checked = await this.verifyDesktopSession(domain, loginState);
            if (revision !== this.events.ranchSessionRevision?.()) return refused;
            if (checked === 'expired') return this.expireDesktopAuthorization(refused);
            if (checked === 'valid' && retryDesktopRead) {
              if (domain === 'ranch') await sleep(500);
              if (revision !== this.events.ranchSessionRevision?.()) return refused;
              return retryDesktopRead(attempts);
            }
            return refused;
          }
          if (!desktopRead || (data !== null && typeof data === 'object')) return refused;
          lastReply = refused;
          continue;
        }
        if (loginState?.misses && domain === 'farm' && Date.now() - loginState.firstAt >= 30_000) {
          loginState.misses = 0;
          loginState.nextCheckAt = 0;
        }

        if (failedPastureHttp) {
          lastReply = { ok: false, raw, data: null, httpStatus: res.status, message: `牧场请求失败（HTTP ${res.status}）`, rttMs, attempts };
          if (retryUnreadable && attempts < limit) continue;
          return lastReply;
        }

        // 0x6ec8ac / 0x69a8c0 retry an unreadable reply, timeOut or ecode=-10000.
        const timedOut = nativeFarm || ranchAcceptDecoded || ranchFeed ? desktopNativeTimedOut(data) : isRetryableError(data);
        // 0x69ab68 passes the fourth parseable receipt to the action handler even when it reports a timeout.
        const finalDecodedReceipt = (ranchFeed || ranchWrite || ranchRewardRead) && parsed && attempts === 4;
        const unreadable = ranchAcceptDecoded ? !parsed : data === null || typeof data !== 'object';
        const friendDecoding = ranchFriendEnter ? { ranchFriendParsed: parsed } : {};
        if ((timedOut && !finalDecodedReceipt) || (retryUnreadable && unreadable)) {
          const message = timedOut ? dir || '请求超时'
            : ranchPost ? '牧场赶产回包无法读取' : ranchCleanup ? '牧场清理回包无法读取'
              : ranchMutation ? '牧场操作回包无法读取' : deepSeaWrite ? '深海操作回包无法读取' : farmTask ? '农场任务回包无法读取'
                : ranchLock ? '牧场锁定回包无法读取' : '查询回包无法读取';
          lastReply = { ok: false, raw, data, message, rttMs, attempts, ...friendDecoding, ...writePending,
            ...(res.ok ? {} : { httpStatus: res.status }) };
          continue;
        }

        const receipt = data && typeof data === 'object' ? data as Record<string, unknown> : undefined;
        const code = receipt?.ecode ?? receipt?.errorCode ?? 0;
        const ecode = actionKey === 'BuyAnimal' ? Number(ranchInventoryInt64(code))
          : actionKey === 'MCUseTool' || ranchMutation ? Number(ranchInventoryInt64(receipt?.ecode)) : Number(code);
        const ok = res.ok && !(Number.isFinite(ecode) && ecode < 0) && !/error|失败/i.test(typeof data === 'string' ? data : '');
        const reportHttpStatus = !res.ok || (res.status > 200 && (farmVipWrite || /^(?:NCOrder|NCXT|NCHBOrder)/.test(actionKey)));
        return { ok, raw, data, message: ok ? 'ok' : (dir || (channel === 'mc' ? '牧场发包错误' : '农场发包错误')), rttMs, attempts, ...friendDecoding,
          ...(ranchWrite ? { ranchWriteReturned: true } : {}),
          ...(ranchRewardRead ? { ranchRewardReadReturned: true } : {}),
          ...(reportHttpStatus ? { httpStatus: res.status } : {}) };
      } catch (e) {
        if (e instanceof AutomaticWorkSuspended) throw e;
        lastReply = { ok: false, raw: String(e), data: null, message: channel === 'mc' ? '牧场发包错误' : '无法连接服务器，请稍后再试',
          attempts, ...writePending };
        if (attempts < limit && (retryUnreadable || this.pacingEnabled)) continue;
        break;
      } finally {
        releaseWire?.();
      }
    }
    return lastReply;
  }

  /** 按 Delphi 原名调用已定位端点的农场动作。 */
  callNC(action: NcActionName, params: Record<string, string | number> = {}, bypassCooldown = false): Promise<CgiReply> {
    return this.executeNC(action, params, action === 'GetMyFarm', bypassCooldown);
  }

  /** 0x737105 switches NCJZHome to the team index for the first read. */
  readFarmFamilyTeam(): Promise<CgiReply> {
    const action = NC_ACTIONS.NCJZHome;
    const url = new URL(action.url);
    url.searchParams.set('act', 'indexteam');
    return this.execute(action.channel, url.toString(), {}, action.name, false, false);
  }

  /** Inventory mutations without a request ID must not replay automatically after an uncertain reply. */
  callNCOnce(action: NcActionName, params: Record<string, string | number>): Promise<CgiReply> {
    return this.executeNC(action, params, false, false, 1);
  }

  private executeNC(action: NcActionName, params: Record<string, string | number>, syncClock: boolean,
    bypassCooldown: boolean, attemptLimit?: number): Promise<CgiReply> {
    const def = NC_ACTIONS[action];
    if (def.url === null || ('disabled' in def && def.disabled)) return Promise.resolve(unavailableNativeAction(def));
    const form = action === 'NCWorkHome' || action === 'NCWorkPlant' || action === 'NCWorkSendTimes' || action === 'NCWorkGetTimes'
      ? { ...this.ownFarmRewardForm(), ...params }
      : params;
    return this.execute(def.channel, def.url, form, action, syncClock, bypassCooldown, attemptLimit);
  }

  /** 按 Delphi 原名调用已定位端点的牧场动作。 */
  callMC(action: McActionName, params: Record<string, string | number> = {}, bypassCooldown = false): Promise<CgiReply> {
    if (action === 'MCMyHistory') return this.readRanchHarvestHistory(params, bypassCooldown);
    return this.executeMC(action, params, bypassCooldown);
  }

  /** 0x6ac166 retries unreadable harvest history up to three more times. */
  private async readRanchHarvestHistory(params: Record<string, string | number>, bypassCooldown: boolean): Promise<CgiReply> {
    const revision = this.events.ranchSessionRevision?.();
    const read = () => this.executeMC('MCMyHistory', params, bypassCooldown, { attemptLimit: 1 });
    let reply = await read();
    for (let attempt = 1; attempt < 4; attempt++) {
      if (revision !== this.events.ranchSessionRevision?.() || reply.authExpired || reply.banUntil
        || reply.freqCooldownUntil || reply.notFriend) break;
      const unreadable = reply.data === null || typeof reply.data === 'string';
      if (!unreadable && !isRetryableError(reply.data)) break;
      reply = await read();
    }
    return reply;
  }

  /** 牧场写操作在结果不明确时交给新一轮状态查询确认。 */
  callMCOnce(action: McActionName, params: Record<string, string | number>): Promise<CgiReply> {
    return this.executeMC(action, params, false, { attemptLimit: 1 });
  }

  private async executeMC(
    action: McActionName, params: Record<string, string | number>, bypassCooldown: boolean,
    options?: { attemptLimit?: number; url?: string; beforeAmendedPurchaseReceipt?: (reply: CgiReply) => void },
  ): Promise<CgiReply> {
    const def = MC_ACTIONS[action];
    if (def.url === null || ('disabled' in def && def.disabled)) return unavailableNativeAction(def);
    const { attemptLimit, beforeAmendedPurchaseReceipt } = options ?? {};
    const revision = this.events.ranchSessionRevision?.();
    const reply = await this.execute(def.channel, options?.url ?? def.url, params, action, action === 'GetMyPasture' && attemptLimit === undefined,
      bypassCooldown, attemptLimit);
    if (revision !== this.events.ranchSessionRevision?.()) return reply;
    if (action === 'GetMyPasture' && params.uId === undefined) {
      const allowed = automaticWork.getStore();
      if (allowed && !allowed('ranch', action, reply.attempts ?? 0)) throw new AutomaticWorkSuspended();
    }
    if (reply.ranchWriteReturned !== undefined && (action === 'BuyAnimal' || action === 'RaiseCub')) {
      const data = reply.data as Record<string, unknown> | null;
      const buying = action === 'BuyAnimal';
      const code = ranchInventoryInt64(buying ? data?.errorCode : data?.ecode);
      const applied = reply.ranchWriteReturned && code !== -11015n
        && (!buying || code >= 0n || beforeAmendedPurchaseReceipt !== undefined);
      reply.ranchCubExperienceId = applied ? ranchInventoryInt32(buying ? params.cId : params.type) : null;
      if (applied) beforeAmendedPurchaseReceipt?.(reply);
      if (revision !== this.events.ranchSessionRevision?.()) return reply;
    }
    await this.events.onRanchNativeReply?.(action, reply);
    if (revision !== this.events.ranchSessionRevision?.()) return reply;
    if ((action !== 'BuyAnimal' && action !== 'RaiseCub') || reply.ranchWriteReturned === false
      || reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil) return reply;
    const data = reply.data as Record<string, unknown> | null;
    if (action === 'BuyAnimal') {
      if (ranchInventoryInt64(data?.errorCode) !== -11015n) return reply;
    } else if (ranchInventoryInt64(data?.ecode) !== -11015n) return reply;

    // 0x6a0f69 and 0x6a6df3 call HarvestP and leave the blocked purchase or placement unconfirmed.
    const harvest = await this.callMCOnce('HarvestP', {
      type: -1, harvesttype: 1, version: 1, uIdx: this.sess.uId || params.uIdx || '',
    });
    const collected = harvest.ok && Array.isArray(harvest.data)
      && (Number(harvest.data[0]) > 0 || (Array.isArray(harvest.data[2]) && harvest.data[2].length > 0));
    return {
      ...reply, authExpired: harvest.authExpired, banUntil: harvest.banUntil, freqCooldownUntil: harvest.freqCooldownUntil,
      ranchProductRecovery: collected ? 'collected' : 'unconfirmed',
      message: harvest.authExpired ? harvest.message : reply.message,
    };
  }

  /** 1:1 鲨鱼插件统一协议通道（支持 {!nc} / {!ncf} / {!mc} 原始路径，强制 *.qq.com HTTPS） */
  callShark(channel: 'nc' | 'ncf' | 'mc', pathWithQuery: string, params: Record<string, string | number | null> = {}, attempts: 1 | 3 | 4 = 1): Promise<CgiReply> {
    const clean = pathWithQuery.replace(/^\{!(?:nc|ncf|mc)\}/i, '').replace(/^\/+/, '');
    const mapped = channel === 'ncf' ? 'farm' : channel;
    const fields = Object.fromEntries(Object.entries(params).filter(
      (entry): entry is [string, string | number] => entry[1] !== null,
    ));
    // 6.2.7 encodes an explicit null guard selector as the four ASCII bytes "null".
    if (channel === 'nc' && clean === 'magicquery?act=2010039' && Object.hasOwn(params, 'heroindex') && params.heroindex === null) {
      fields.heroindex = 'null';
    }
    return this.execute(mapped, clean, fields, `shark:${channel}:${clean.split('?')[0]}`, false, false, attempts);
  }

  private post(path: string, params: Record<string, string | number>, syncClock = false, bypassCooldown = false): Promise<CgiReply> {
    return this.execute('nc', path, params, path.split('?')[0], syncClock, bypassCooldown);
  }

  private postFarm(path: string, params: Record<string, string | number>): Promise<CgiReply> {
    return this.execute('farm', path, params, path.split('?')[0], false);
  }

  // —— 农场（cgi_farm_*，字段名已按 0x6cffe8 1:1 校对）——
  getFarmIndex() {
    const uid = this.sess.uId || '0';
    return this.callNC('GetMyFarm', this.farmHomeForm(uid, uid === '0' ? '' : this.sess.qq));
  }

  /** Action 0 compares the target UID with the account UID before rewriting its form. */
  private farmHomeForm(targetUid: string, targetQq: string): Record<string, string | number> {
    const uid = this.sess.uId || '0';
    const form: Record<string, string | number> = this.ownFarmRewardForm();
    if (targetUid !== '0') form.ownerId = targetUid;
    if (targetQq && targetQq !== '0') form.uinX = targetQq;
    if (targetUid !== uid) return form;
    if (uid !== '0') return { ...form, flag: 1, ownerId: '0' };

    form.uIdx = '';
    form.uinY = '';
    // 0x6cfab8 loads loading/@url for the literal field "0" on the first read.
    const directory = process.env.QQHELPER_XML ?? fileURLToPath(new URL('../../../../xml/', import.meta.url));
    const parser = new SaxesParser();
    let loadingUrl = '';
    parser.on('opentag', tag => {
      if (tag.name === 'loading') loadingUrl = tag.attributes.url ?? '';
    });
    try {
      parser.write(readFileSync(join(directory, 'NCload_main.xml'), 'utf8')).close();
      if (loadingUrl) form['0'] = loadingUrl;
    } catch {
      // No loading URL is available without a readable module configuration.
    }
    return form;
  }
  getTimeSpace()     { return this.callNC('NCGetTimeFarm', {}); }
  getUserCrop(bypassCooldown = false, buyway?: 1) {
    return this.post('cgi_farm_getusercrop?f=1', buyway ? { buyway } : {}, false, bypassCooldown);
  }
  getHiveIndex()                 { return this.callNC('NCHiveHome', {}); }
  getWishIndex(ownerId: string) {
    return this.readWishHome(ownerId, this.sess.qq, true);
  }
  getFriendWishIndex(ownerId: string, ownerQq: string) {
    return this.readWishHome(ownerId, ownerQq, false);
  }

  /** 0x6f56e3 and 0x6f62a8 share the server's closed-home flag for self and friends. */
  private readWishHome(ownerId: string, ownerQq: string, register: boolean): Promise<CgiReply> {
    const actor = this.sess.uId;
    const revision = this.events.ranchSessionRevision?.();
    let session = this.wishHomeSession;
    if (session?.actor !== actor || session.revision !== revision) {
      session = { actor, revision, closed: false, queue: Promise.resolve() };
      this.wishHomeSession = session;
    }
    const current = () => actor === this.sess.uId && revision === this.events.ranchSessionRevision?.();
    const task = session.queue.then(async (): Promise<CgiReply> => {
      if (!current()) return { ok: false, raw: '', data: null, message: '登录状态已变化' };
      if (session.closed) {
        return { ok: false, raw: '', data: { ecode: -100 }, message: '许愿树首页当前不可用' };
      }
      const params = this.wishTargetForm(ownerId, ownerQq);
      const reply = await this.callNC('NCGetWish', params);
      if (!current() || reply.authExpired || reply.banUntil || reply.freqCooldownUntil) return reply;
      const data = reply.data as Record<string, unknown> | null;
      if (ranchInventoryInt64(data?.ecode) === -100n) {
        session.closed = true;
        return reply;
      }
      if (!register || ownerId !== actor || !reply.ok || !data || !ranchTextIsZero(data.ecode)
        || ranchInventoryInt64(data.reg) !== 0n) return reply;
      // 0x6f5851 stores the registration reply separately from the home used by the current round.
      const registered = await this.callNCOnce('NCGetWish', { ...params, reg: 1 });
      return registered.authExpired || registered.banUntil || registered.freqCooldownUntil ? registered : reply;
    });
    session.queue = task.then(() => {}, () => {});
    return task;
  }
  blessFarmWish(ownerId: string, ownerQq: string) {
    return this.callNCOnce('NCHelpWish', this.wishTargetForm(ownerId, ownerQq));
  }
  private wishTargetForm(ownerId: string, ownerQq: string) {
    return { ...this.ownFarmRewardForm(), ownerId, uinX: ownerQq };
  }
  getWorkIndex(ownerId: string) {
    return this.callNC('NCWorkHome', { uid: this.sess.uId || ownerId, ownerId, uinX: this.sess.qq });
  }
  getOrderIndex()               { return this.callNC('NCOrderHome', {}); }
  getEssenceIndex()             { return this.callNC('NCFuseHome', {}); }
  getXiaotanIndex(uin: string) { return this.callNC('NCXTHome', { from: 0, uin }); }
  getMagicLand()                { return this.callNC('NCMPHome', {}); }
  /** 0x72619f uses the NCMPHome action number with the reward URL and the same form. */
  claimMagicPoolRefineFruit() {
    return this.execute('nc', 'https://nc.qzone.qq.com/cgi-bin/magicexchange?act=2010013', {}, 'NCMPHome', false, false, 1);
  }
  getMagicCrops()               { return this.callNC('NCMPCrop', {}); }
  getMagicTower()               { return this.callNC('NCMPTowerHome', {}); }
  getDeepSeaIndex(bypassCooldown = false) { return this.callNC('NCQTHome', { id: 0, uin: this.sess.qq }, bypassCooldown); }
  getDeepSeaOrders()            { return this.callNC('NCQTOrderHome', {}); }
  getUserSeed(bypassCooldown = false) { return this.callNC('NCBag', this.ownFarmRewardForm(), bypassCooldown); }
  getBagSeedPrices() { return this.callNC('GetBag', this.ownFarmRewardForm()); }
  /** 1:1 0x6cffe8 case 1：字段为 cId / number */
  buySeed(cId: number, number: number) { return this.callNC('BuySeed', { cId, number }); }
  seedList()         { return this.postFarm('cgi_farm_seed_list', {}); }
  /** 0x6fff40 uses the single-seed serializer at 0x6d0abb. */
  sellFarmSeed(cId: number, number: number) {
    return this.callNCOnce('SaleSeed', { cId, number, onlineTime: 0 });
  }
  sellFarmSeedIds(ids: readonly number[]) {
    return this.callNCOnce('SaleSeed', { place: '', cIds: ids.join(',') });
  }
  getTools()         { return this.callNC('NCTool', this.ownFarmRewardForm()); }
  buyTools(itemId: string | number, itemNum: number, buytype = 1) {
    return this.callNC('GetYTool', { itemId, itemNum, buytype, pays: 3 });
  }
  buyItem(itemId: string | number, num = 1) { return this.callNC('NCBuyItem', { itemId, num }); }
  shop()             { return this.postFarm('cgi_farm_shop?mod=item&act=shop', {}); }
  getUserItems()     { return this.callNC('MyItems', {}); }
  getAllInfo(bypassCooldown = false) {
    const uId = this.sess.uId || '0';
    return this.callNC('NCMyHistory', {
      ...this.ownFarmRewardForm(), ...(uId !== '0' ? { ownerId: uId } : {}), uinX: this.sess.qq,
      platform: 1, flag: 8, g_tk: this.sess.gtk(), uId,
    }, bypassCooldown);
  }
  getPackage()       { return this.callNC('VIP', {}); }
  /** 0x705c2c encodes the operation in crop and uses the seed locktype for both directions. */
  setFarmSeedSaleLock(cId: number, locked: boolean) {
    return this.callNCOnce('LockCrop', { crop: `${cId}:${locked ? 1 : 2}`, locktype: 1 });
  }
  setFarmFruitLock(cId: number, locked: boolean) {
    return this.callNCOnce('LockCrop', { crop: `${cId}:${locked ? 1 : 2}` });
  }
  moneyCouponChange(chgid: number) { return this.callNCOnce('NCExchangeDQ', { chgid }); }
  taskAccept() { return this.callNC('NCAcceptTask', { uIdx: 0, uinY: this.sess.qq }); }
  taskUpdate() { return this.callNC('NCUpdateTask', { uIdx: 0, uinY: this.sess.qq }); }
  mobileAlarmGift(domain: CgiWorkDomain) {
    return this.request('hydra', 'https://hydra.qzone.qq.com/cgi-bin/activity/exchange_gift',
      { packid: domain === 'farm' ? 437 : 448, actid: 3006, appid: 200 }, `${domain}AlarmGift`, false, false, 1, { domain });
  }
  farmAtlasActivityPack(packid: number) {
    return this.request('hydra', 'https://hydra.qzone.qq.com/cgi-bin/activity/exchange_gift',
      { packid, appid: 353, actid: 1006 }, 'farmAtlasActivityPack', false, false, 1);
  }
  mobileSigninInfo(domain: CgiWorkDomain) {
    return this.request('hydra', 'https://hydra.qzone.qq.com/cgi-bin/gift/gift_info',
      { cb: 0, uin: this.sess.qq, appid: domain === 'farm' ? 353 : 358, types: 2 }, `${domain}MobileSigninInfo`,
      false, false, domain === 'ranch' ? 1 : this.maxRetries ?? 2, { domain });
  }
  mobileSignin(domain: CgiWorkDomain) {
    const farm = domain === 'farm';
    return this.request('hydra', 'https://hydra.qzone.qq.com/cgi-bin/gift/gift_send',
      { market: 12, appid: farm ? 353 : 358, level: farm ? 1 : 47, version: farm ? '2.28' : '1.2', platform: 14, type: 2 },
      `${domain}MobileSignin`, false, false, 1, { domain,
        referer: 'http://appbase.qzone.qq.com/cgi-bin/index/appbase_run_unity.cgi?appid=353&max=0&qz_height=600&qz_width=760&qz_ver=6&appcanvas=1&via=QZ.MYAPP',
      });
  }
  upgrade(kind: string)  { return this.post(`cgi_farm_upgrade_${kind}`, {}); }
  reclaim()          { return this.callNCOnce('OpenLand', {}); }
  reclaimPay()       { return this.callNC('CheckNewLand', {}); }
  getFarmFriendList(bypassCooldown = false) { return this.callNC('GetFriend', {}, bypassCooldown); }
  farmAcceptFriend(fuin: string, t: string | number, id: 1 | 2 = 1): Promise<CgiReply> {
    if (id === 2) return this.callNC('NCAcceptFri', { fuin, t });
    const action = NC_ACTIONS.NCAcceptFri;
    const url = new URL(action.url);
    url.searchParams.set('id', '1');
    return this.execute(action.channel, url.toString(), { fuin, t }, action.name, false, false);
  }

  // —— 农场实操（收获/铲地/播种/除草/杀虫/浇水/施肥/偷菜/出售/签到/家族） ——
  farmHarvest(place: number | string, ownerId: string) {
    return this.callNC('Harvest', { place, ownerId, uIdx: ownerId });
  }
  farmScarify(place: number | string, ownerId: string, cropStatus = 7) {
    return this.callNC('Scarify', { place, ownerId, uIdx: ownerId, cropStatus });
  }
  farmPlanting(place: number | string, cId: number, ownerId: string) {
    return this.callNC('Planting', { place, cId, ownerId, uIdx: ownerId, __gact: 1007002 });
  }
  farmClearWeed(place: number | string, ownerId: string, uIdx: string) {
    return this.callNC('ClearWeed', { place, ownerId, uIdx });
  }
  farmSpraying(place: number | string, ownerId: string, uIdx: string) {
    return this.callNC('Spraying', { place, ownerId, uIdx });
  }
  farmWater(place: number | string, ownerId: string, uIdx: string) {
    return this.callNC('Water', { place, ownerId, uIdx });
  }
  farmScatterSeed(place: number | string, ownerId: string, uIdx: string) {
    return this.post('cgi_farm_opt?mod=farmlandstatus&act=scatterSeed', { place, ownerId, uIdx });
  }
  farmDoBad(place: number | string, ownerId: string, uIdx: string, kind: 'weed' | 'pest' = 'weed') {
    if (kind === 'pest') {
      return this.post('cgi_farm_opt?mod=farmlandstatus&act=pest', { place, ownerId, uIdx });
    }
    return this.callNC('NCDoBad', { place, ownerId, uIdx });
  }
  farmUpgradeVipLand(id: number) {
    return this.execute('nc', 'exchange?act=2033007', { id, uIdx: 0, uinY: this.sess.qq }, 'farmUpgradeVipLand', false, false, 1);
  }
  farmHarvestVipLands() {
    return this.callNCOnce('HarvestVIP', { uIdx: 0, uinY: this.sess.qq });
  }
  farmScarifyVipLand(id: number) {
    // 0x6d0a99 removes the generic place field before writing the one-based id.
    return this.callNCOnce('ScarifyVIP', { id, uIdx: 0, uinY: this.sess.qq });
  }
  farmPlantVipLand(landid: number, crop_id: number) {
    // 0x6d09fe removes place and moves the selected slot to landid.
    return this.callNCOnce('PlantingVIP', { crop_id, landid, uIdx: 0, uinY: this.sess.qq });
  }
  farmNewVipGift(id: 1 | 2) {
    return this.execute('nc', 'exchange?act=2273002', { id, uIdx: 0, uinY: this.sess.qq, uinX: '' }, 'farmNewVipGift', false, false, 1);
  }
  private ownFarmRewardForm() { return { uIdx: this.sess.uId || '0', uinY: this.sess.qq }; }

  farmBuLingIndex() {
    return this.execute('nc', 'cgi_farm_buling?act=index', { ...this.ownFarmRewardForm(), id: 0 }, 'NCBuLing', false);
  }
  farmZhuZaoQuery() {
    return this.execute('nc', 'query?act=2291001', this.ownFarmRewardForm(), 'NCFreeZhuZao', false);
  }
  farmZhuZaoClaim() {
    return this.execute('nc', 'exchange?act=2291002', this.ownFarmRewardForm(), 'NCFreeZhuZao', false, false, 1);
  }
  claimFarmBookSeries(id: number) {
    return this.callNCOnce('NCGetBooksGift', { ...this.ownFarmRewardForm(), platform: 1, id, g_tk: this.sess.gtk() });
  }
  farmTimeNewLandCond() {
    return this.post('cgi_farm_time_space?act=newlandcond', { appid: 353 });
  }
  farmTimeYardHome() {
    return this.callNC('NCTimeYardHome', {});
  }
  farmTimeYardTaskHome() {
    return this.callNC('NCTimeYardTaskHome', {});
  }
  farmTimeRoomMoney(roomid: number) {
    return this.callNCOnce('NCTimeRoomMoney', { roomid });
  }
  farmTimeFreeSilver() {
    return this.callNCOnce('NCTimeFreeSilver', { type: 2 });
  }
  farmTimeBadgeInfo() {
    return this.callShark('nc', 'cgi_farm_time_yard', { act: 'drawsilver', type: 1 });
  }
  farmTimeOnceDraw() {
    return this.callNCOnce('NCTimeOnceDraw', {});
  }
  farmTimeTalk(npcid: number, roomid: number) {
    return this.callNCOnce('NCTimeTalk', { npcid, roomid });
  }
  farmTimeTaskCommit(npcid: number, roomid?: number) {
    return this.callNCOnce('NCTimeTaskCommit', roomid ? { npcid, roomid } : { npcid });
  }
  farmTimeTaskCancel(npcid: number, roomid?: number) {
    return this.callNCOnce('NCTimeTaskCancel', roomid ? { npcid, roomid } : { npcid });
  }
  farmTimeNPCGift(npcid: number, itemid: number) {
    return this.callNCOnce('NCTimeNPCGift', { npcid, itemid });
  }
  farmTimeExCrop(itemid: number) {
    return this.callNCOnce('NCTimeExCrop', { itemid });
  }
  farmTimeSellCrop(cropid: number, num: number) {
    return this.callNCOnce('NCTimeSellCrop', { appid: 353, cropid, type: 1, num });
  }
  farmTimeStallList(xtid: number, itemid: number, needtype: number) {
    return this.callNCOnce('NCTimeXTUp', { xtid, itemid, itemnum: 1, needtype, type: 1 });
  }
  farmTimeStallRemove(xtid: number) {
    return this.callNCOnce('NCTimeXTDown', { xtid, type: 2 });
  }
  farmTimeStallCollect(xtid: number) {
    return this.callShark('nc', 'cgi_farm_time_yard', { act: 'xiaotan', type: 4, xtid });
  }
  farmTimeNPCFavorGift(npcid: number, giftid: number) {
    return this.callNCOnce('NCTimeNPCFavorGift', { npcid, giftid });
  }
  farmSteal(place: number | string, ownerId: string, uIdx: string) {
    return this.callNC('Scrounge', { place, ownerId, uIdx });
  }
  farmStealBatch(places: readonly number[], ownerId: string, uIdx: string, uinX: string) {
    return this.callNCOnce('Scrounge', { place: places.join(','), ownerId, uIdx, uinX });
  }
  farmGetFriendIndex(ownerId: string, uinX: string) {
    return this.executeNC('GetMyFarm', this.farmHomeForm(ownerId || '0', uinX), false, false);
  }
  farmSaleCrop(cId: number, number: number, uIdx: string) {
    return this.callNC('SaleCrop', { cId, number, uIdx, onlineTime: 0 });
  }
  sellSelectedFarmFruit(cId: number, number: number, purchased: boolean) {
    return this.callNCOnce('SaleCrop', { cId, number, onlineTime: 0, ...(purchased ? { buyway: 1 } : {}) });
  }
  sellFarmFruitIds(ids: readonly number[]) {
    return this.callNCOnce('SaleAll', { cIds: ids.join(','), onelineTime: 0 });
  }
  farmStatusFilter(uIdx: string, friendUids: string, friendUins = '') {
    const uins = friendUins || friendUids;
    return this.callNC('GetHelp', { uIdx, ...(friendUids ? { friend_uids: friendUids } : {}),
      ...(uins ? { friend_uins: uins } : {}), cmd: 1, op: 0 });
  }
  claimFarmVipFertilizer(buytype: 0 | 1, itemNum: number) {
    return this.callNCOnce('GetYTool', { ...this.ownFarmRewardForm(), buytype, itemId: 1, pays: 3, itemNum });
  }
  claimFarmTributeCoins() {
    return this.callNCOnce('NCGetSXMoney', this.ownFarmRewardForm());
  }
  farmFamilySign(uIdx: string) { return this.callNC('NCJZSign', { uIdx }); }

  // —— 时光农场动作 ——
  timeBatchHarvest() { return this.callNCOnce('NCTimeHarvest', {}); }
  timeBatchDig()     { return this.callNCOnce('NCTimeDigAll', {}); }
  timePlant(landid: number, cropid: number) { return this.callNCOnce('NCTimePlant', { landid, cropid }); }
  timeFertilize(landid: number, toolid: number) { return this.callNCOnce('NCTimeUseTool', { appid: 353, landid, toolid }); }

  // —— 2.0 动作（蜂巢/许愿树/加工坊/订单/精华） ——
  hiveHarvest(uId: string) { return this.callNC('NCHiveHarvest', { uId, ownerId: uId }); }
  hiveWork(uId: string)    { return this.callNC('NCHiveWork', { uId, ownerId: uId }); }
  wishHarvest(ownerId: string, ownerQq = this.sess.qq) { return this.callNCOnce('NCHarvWish', this.wishTargetForm(ownerId, ownerQq)); }
  workHarvest(uId: string) { return this.callNC('NCWorkHarvest', { uId, ownerId: uId }); }
  getWorkProductList(bypassCooldown = false) { return this.callNC('NCMyWorkList', {}, bypassCooldown); }
  essenceHarvest(box: number, uIdx: string) { return this.callNC('NCFuseHarvest', { box, uIdx }); }

  // —— 鱼塘（cgi_fish_*）——
  getFishIndex(ownerId: string) { return this.callNC('MyFish', { ownerId }); }
  getFriendFishIndex(ownerId: string, uIdx: string, uinX: string) {
    return this.callNC('MyFish', { ownerId, uIdx, uinX });
  }
  getPearlMussels(ownerId: string) { return this.callNC('NCMussleHome', { ownerId }); }
  musselHarvest() { return this.callNCOnce('NCMussleHarvest', {}); }
  musselFeed(id: number) { return this.callNCOnce('NCMussleFeed', { id }); }
  musselTreat(id: number) { return this.callNCOnce('NCMussleSick', { id }); }
  fishHarvest(index: number, uIdx: string, place = 1, flag = 0) { return this.callNC('FishHarvest', { place, index, flag, uIdx }); }
  fishPlant(_index: number, fid: number, uIdx: string) { return this.callNC('FishRaise', { fid, uIdx }); }
  fishFertilize(index: number, tid: number, uIdx: string) {
    return this.callNCOnce('UseFishTool', { tid, index, uIdx, uinY: this.sess.qq });
  }
  fishUserRep(bypassCooldown = false, buyway?: 1) { return this.callNC('FishStore', buyway ? { buyway } : {}, bypassCooldown); }
  fishBuy(fid: number, num: number)   { return this.callNC('BuyFish', { fid, num }); }
  sellFarmFishIds(ids: readonly number[]) { return this.callNCOnce('FishSale', { fIds: ids.join(',') }); }
  sellFarmCouponFish(id: number, num: number) {
    return this.callNCOnce('FishSale', { fIds: id, num, flag: 'single', buyway: 1 });
  }
  fishUnlock(fid: number)             { return this.callNC('Unlock', { fid }); }
  fishRegister() { return this.callNCOnce('FishOpen', {}); }
  setFarmFishLock(fId: number, locked: boolean) {
    return this.callNCOnce('LockFish', { fId, flag: locked ? 'lock' : 'unlock' });
  }

  // —— 牧场（mc.*.qq.com，已按 0x69a0c4 / 0x6e0d04 1:1 补全 farmTime + appid=358 + 精确字段）——
  mc(path: string, params: Record<string, string | number> = {}, syncClock = false): Promise<CgiReply> {
    return this.execute('mc', path, params, path.split('?')[0], syncClock);
  }
  getPastureEnter() {
    return this.callMC('GetMyPasture', { flag: 1, newitem: 2 });
  }
  async getFriendPasture(uId: string, uIdx: string) {
    const reply = await this.callMC('GetMyPasture', { flag: 1, newitem: 2, uId, uIdx });
    // The friend Enter handler checks serverTime.time before updating any cached fields.
    if (reply.ok && extractServerTimeSec(reply.data, 'ranch') === null) {
      return { ...reply, ok: false, message: '好友牧场首页缺少有效服务器时间' };
    }
    return reply;
  }
  getPastureFriendList(bypassCooldown = false) { return this.callMC('GetMCFriend', { user: 'true', mc: 1 }, bypassCooldown); }
  getPastureRepertory(bypassCooldown = false)  { return this.callMC('MCGetStorage', {}, bypassCooldown); }
  getPasturePackage()                { return this.callMC('MCGetBag', {}); }
  getPastureHighAnimals(uId: string, uin: string | number) { return this.callMC('GetMyHigh', { uId, regist: 1, uin }); }
  getPastureBirds(uId: string)       { return this.callMC('GetTreeHome', { ownerId: uId }); }
  getPastureSprites()                { return this.callMC('MCGetSprite'); }
  registerPastureSprites(params: { step: 1 } | { step: 2; id: 1 | 3 | 4 }) {
    return this.callMC('MCGetSprite', params);
  }
  getAnimals()                       { return this.callMC('GetAnimals', {}); }
  /** 0x6b4074 and 0x6b4108 both send action 4, with a different act in the first URL. */
  claimRanchVipPrivilege(uIdx: string) {
    const url = new URL(MC_ACTIONS.MCVIPGift.url);
    url.searchParams.set('act', 'get');
    return this.executeMC('MCVIPGift', { pays: 3, uIdx }, false, { url: url.toString() });
  }
  buyAnimal(cId: number, number: number, cType = 1, beforeAmendedReceipt?: (reply: CgiReply) => void) {
    return this.executeMC('BuyAnimal', { cId, number, cType }, false, { beforeAmendedPurchaseReceipt: beforeAmendedReceipt });
  }
  /** Action 92 enters the common pasture sender at 0x6aa5d3. */
  mcDonateAnimal(serial: number, uIdx: string) { return this.callMC('MCAnimalDonate', { serial, uIdx }); }
  mcHarvestProducts(uIdx: string) {
    return this.callMC('HarvestP', { type: -1, harvesttype: 1, version: 1, uIdx });
  }
  mcHarvestAnimals(uIdx: string) {
    return this.callMC('HarvestA', { serial: -1, serialIndex: 1, harvesttype: 2, version: 1, uIdx });
  }
  mcClaimAtlasSeries(sid: number) {
    const gtk = this.sess.gtk();
    return this.callMC('MCGetBooksGift', { sid, platform: 1, ...(gtk ? { g_tk: gtk } : {}) });
  }
  mcPostPasture(uIdx: string, uId = '') {
    const params: Record<string, string | number> = { serial: -1, uIdx };
    if (uId && uId !== uIdx) params.uId = uId;
    return this.callMC('Post', params);
  }
  mcFeedFood(foodnum: number, uIdx: string) {
    return this.callMC('AddFood', { foodnum, type: 0, uIdx });
  }
  mcFeedFriendPasture(foodnum: number, uId: string, uIdx: string) {
    return this.callMC('AddFriendFood', { foodnum, type: 0, uId, uIdx });
  }
  mcBuyFood(foodnum: number, uIdx: string) {
    return this.callMC('BuyFood', { tId: 1, foodnum, uIdx });
  }
  mcHelpPasture(type: 1 | 2, uId: string, uIdx: string, pos: number, num: number) {
    return this.callMC(type === 2 ? 'ClearDejecta' : 'KillMosquito', { type, pos, num, uId, uIdx });
  }
  mcRaiseCub(cId: number, number: number, uIdx: string) {
    return this.callMC('RaiseCub', { type: cId, number, uIdx });
  }
  mcStealPasture(uId: string, uIdx: string) {
    return this.callMCOnce('Steal', { type: -1, version: 1, uId, uIdx });
  }
  mcSaleProduct(cId: number, number: number, uIdx: string, saleAll = 0, nativeSale = false) {
    const action = saleAll ? 'SaleAllAnimal' : 'SaleAnimal';
    const fields: Record<string, string | number> = saleAll ? { saleAll: 1, uIdx } : { cId, num: number, uIdx };
    return nativeSale ? this.callMC(action, fields) : this.callMCOnce(action, fields);
  }
  setRanchInventoryLock(cId: number, locked: boolean, cub: boolean, native = cub) {
    const params: Record<string, string | number> = { cId, target: locked ? 'lock' : 'unlock' };
    if (cub) params.locktype = 1;
    return native ? this.callMC('LockAnimal', params) : this.callMCOnce('LockAnimal', params);
  }
  mcUpgradeHouse(type: 1 | 2, uIdx: string) { return this.callMCOnce('OpenWoPe', { type, uIdx }); }
  mcHighHarvest(aid: number, index: number) { return this.callMCOnce('HarvestHigh', { aid, index }); }
  mcHighFeed(aid: number, index: number)    { return this.callMCOnce('FeedHigh', { aid, index }); }
  mcBirdHarvest(id: number) { return this.callMCOnce('BirdHarvest', { id }); }
  mcBirdWork(id: number)    { return this.callMCOnce('BirdWork', { id }); }
  mcSpritePlay(spId: number, toolid: number) { return this.callMC('MCSpritePlay', { id: 1, toolid, spId }); }
  mcSpritePk(team: string, stage: number)    { return this.callMC('MCSpritePK', { type: 1, team, stage }); }
  mcSpriteUsePotion(spId: number, tid: number, num: number) {
    return this.callMC('MCSpriteUseTool', { id: 1, tid, num, spId });
  }
}
