import type { CgiReply } from '../../qq/cgi.js';
import type { CropInfo } from '../../qq/gamedata.js';
import type {
  FarmHelperPanelInput,
  FarmHelperPanelResult,
  FarmWorkContext,
  LandPanelInput,
  LandResult,
  NativeWorkResult,
} from '../nativeContracts.js';
import { withAccountKeyedLock } from '../nativeLocks.js';
import { experienceDay, experienceInteger as integer, experienceReply } from '../experience.js';
import { farmFriendId } from './farmFriends.js';
import { parseLandPlantRules } from './farmLandPlant.js';
import { farmShopPrivileges } from './farmShop.js';
import {
  parseIntIdList,
  readFarmFunctionRules,
  readLandStrategy,
  readVipGardenStrategy,
  readXiaoxianContribution,
} from './farmNativeOptions.js';
import { hiveBoxes, hiveQuantity, hiveRecord, hiveRequestStopped, hiveTiming, withHiveWork } from './hive.js';
import { musselReply, musselTools, withMusselWork } from './mussel.js';
import { NutrientTasks } from './nutrientTasks.js';
import { essenceRecord, parseEssenceSlots, withEssenceWork } from './seedEssence.js';
import { seedMixHistory } from './seedMix.js';
import { timeFarmReplyOutcome, timeYardBlocked, timeYardWriteUnknown } from './timeYard.js';

type Row = Record<string, unknown>;

/**
 * 159-item static exclusion set for Seed Essence extraction
 * (union of food material IDs and transport/workshop material IDs).
 */
export const ESSENCE_EXCLUDED_SEED_IDS: readonly number[] = [
  1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 14, 15, 16, 17, 19, 20, 21, 22, 23, 24, 27, 29,
  33, 34, 35, 37, 38, 39, 40, 42, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 60, 61, 63, 65,
  68, 70, 71, 72, 74, 75, 76, 77, 78, 79, 80, 83, 84, 85, 86, 87, 89, 90, 95, 96, 97, 98, 99, 100,
  199, 201, 202, 203, 204, 205, 208, 209, 210, 211, 212, 226, 227, 228, 229, 235, 242, 243, 244, 246,
  247, 249, 250, 251, 253, 262, 264, 266, 268, 269, 301, 302, 304, 305, 306, 308, 371, 380, 410, 413,
  461, 463, 466, 467, 468, 469, 471, 703, 704, 706, 707, 747, 933, 934, 966, 969, 981, 983, 984, 985,
  1016, 1017, 1018, 1019, 1038, 1044, 1050, 1060, 1205, 1211, 1252, 1258, 1471, 1472, 1475, 1477,
  6112, 6113, 6114, 6115, 6116, 6117, 6118, 6119, 6120, 6236, 6263,
];

/** Fish pool 99999 auto-stock whitelist (coin & coupon fish IDs). */
export const COIN_FISH_WHITELIST: readonly number[] = [
  2, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 17, 18, 19, 30, 31, 32, 33, 34, 35,
];
export const COUPON_FISH_WHITELIST: readonly number[] = [50, 51, 102, 103, 104, 105, 106, 107, 225];

const MULTI_PKG_NAMES: Readonly<Record<number, string>> = {
  31: '铂金红包',
  105: '神兽材料随机包',
  171: '应龙包裹',
};

const IMMORTAL_NAMES = ['小仙女', '土地公', '财神爷', '仙皇'] as const;
const IMMORTAL_FERT_NAMES: Readonly<Record<number, string>> = {
  3: '极速化肥',
  7: '飞速化肥',
  32: '极速有机化肥',
};

const FERTILIZER_DURATIONS: Readonly<Record<number, number>> = {
  1: 3600,
  2: 9000,
  3: 19800,
  7: 28800,
  30: 3600,
  31: 9000,
  32: 19800,
  33: 28800,
};

export interface ScannedPackageItem {
  id: number;
  name: string;
  num: number;
}

export interface ShopStatsSnapshot {
  updatedAt: number;
  shopItems: Array<{ id: number; name: string; price: number; limit: number; bought: number }>;
  totalCount: number;
}

interface AccountFarmRuntimeState {
  packages: ScannedPackageItem[];
  packagesScannedAt: number;
  shopStats?: ShopStatsSnapshot;
  fixedTransportCount: { day: string; count: number };
  starShop?: { pkg: Row[]; s: number; ref_t: number; fetchedAt: number };
  nutrientTasks: NutrientTasks;
  gloveUntil: Map<number, number>;
  firstSeasonDone: Map<number, number>;
  lastFertilizeAt: Map<string, number>;
  cachedPlots: Row[];
}

const runtimeByAccount = new Map<number, AccountFarmRuntimeState>();

export function farmRuntimeState(accountId: number): AccountFarmRuntimeState {
  let state = runtimeByAccount.get(accountId);
  if (!state) {
    state = {
      packages: [],
      packagesScannedAt: 0,
      fixedTransportCount: { day: '', count: 0 },
      nutrientTasks: new NutrientTasks(),
      gloveUntil: new Map(),
      firstSeasonDone: new Map(),
      lastFertilizeAt: new Map(),
      cachedPlots: [],
    };
    runtimeByAccount.set(accountId, state);
  }
  return state;
}

export function resetFarmRuntimeState(accountId: number): void {
  runtimeByAccount.delete(accountId);
}

function asRow(value: unknown): Row | undefined {
  return value && typeof value === 'object' && !Array.isArray(value) ? (value as Row) : undefined;
}

function asRows(value: unknown): Row[] {
  return Array.isArray(value) ? value.map(asRow).filter((r): r is Row => r !== undefined) : [];
}

function num(value: unknown, fallback = 0): number {
  const n = Number(value);
  return Number.isFinite(n) ? n : fallback;
}

function stoppedReply(reply: CgiReply): boolean {
  return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
}

function checkReplyAuth(ctx: FarmWorkContext, reply: CgiReply): boolean {
  if (reply.authExpired) {
    ctx.onAuthExpired(reply.message);
    return false;
  }
  return !reply.banUntil && !reply.freqCooldownUntil && ctx.active();
}

function confirmedEcode(reply: CgiReply): Row | undefined {
  if (!reply.ok || stoppedReply(reply)) return;
  const data = asRow(reply.data);
  if (!data) return;
  const code = integer(data.ecode);
  if (code === 0) return data;
}

function unknownWriteReply(reply: CgiReply): boolean {
  if (stoppedReply(reply)) return true;
  if (!reply.ok) return true;
  const data = asRow(reply.data);
  if (!data) return true;
  return integer(data.ecode) === undefined && integer(data.code) === undefined;
}

function farmPlantRows(reply: CgiReply): Row[] {
  if (!reply.ok || stoppedReply(reply)) return [];
  if (Array.isArray(reply.data)) return asRows(reply.data);
  const single = asRow(reply.data);
  return single ? [single] : [];
}

function farmPlantUnknownReply(reply: CgiReply): boolean {
  if (stoppedReply(reply) || !reply.ok) return true;
  const rows = farmPlantRows(reply);
  if (rows.length === 0) return true;
  return rows.some((row) =>
    integer(row.ecode) === undefined
    && integer(row.code) === undefined
    && row.status === undefined
    && row.planttime === undefined
    && row.term24SkillData === undefined,
  );
}

function farmPlantConfirmed(reply: CgiReply): boolean {
  const rows = farmPlantRows(reply);
  if (rows.length === 0) return false;
  return rows.some((row) =>
    integer(row.code) === 1
    || integer(row.ecode) === 0
    || (row.status !== undefined && integer(row.code) !== 0 && (integer(row.ecode) ?? 0) === 0),
  );
}

function bjWeekday(nowSec: number): number {
  return new Date((nowSec + 8 * 3600) * 1000).getUTCDay();
}

function weekdayAllowed(days: readonly number[], nowSec: number): boolean {
  return days.length === 0 || days.includes(bjWeekday(nowSec));
}

function inventoryMap(value: unknown, idKey: string, qtyKey: string): Map<number, number> {
  const out = new Map<number, number>();
  for (const item of asRows(value)) {
    const id = integer(item[idKey]);
    const qty = integer(item[qtyKey] ?? item.num);
    if (id !== undefined && id > 0 && qty !== undefined && !out.has(id)) out.set(id, qty);
  }
  return out;
}

/** Fine-grained transport order matching absorbed from transport rules. */
export function matchTransportOrder(
  level: number,
  rewardType: number | undefined,
  orderKinds: readonly number[],
  currencies: readonly number[],
): boolean {
  const fixed = level === 2 || level === 4;
  const rating = level <= 2 ? 1 : level <= 4 ? 2 : level - 2;
  const allTypes = orderKinds.length === 0 || orderKinds.includes(-1);
  const allCurrencies = currencies.length === 0 || currencies.includes(-1);
  const wantCurrency = rewardType !== undefined && currencies.includes(rewardType);
  const explicitFixed = orderKinds.includes(100 + level);
  const wantType = explicitFixed || (!fixed && orderKinds.includes(rating));
  if (orderKinds.length > 0 && currencies.length > 0 && (explicitFixed || !fixed)) {
    return wantType && wantCurrency;
  }
  return (allTypes && allCurrencies) || (allCurrencies && wantType) || (allTypes && wantCurrency);
}

/** 1. Transport Order Native Extension (fine-grained filter + fixed daily limit + free CD cards). */
export async function runNativeTransportExt(ctx: FarmWorkContext, manual = false): Promise<NativeWorkResult> {
  if (!manual && !ctx.options.funcTransportEnable) {
    return { ok: true, actions: 0, summary: '运输机未开启' };
  }
  return withAccountKeyedLock('farm_transport', String(ctx.accountId), async () => {
    if (!ctx.active()) return { ok: false, actions: 0, summary: '账号状态已停止' };
    const rules = readFarmFunctionRules(ctx.options).transport ?? {};
    const orderKinds = rules.orderKinds ?? [];
    const currencies = rules.currencies ?? [];
    const fixedLimit = rules.fixedLimit ?? 0;
    const refreshOnMaterials = rules.refreshOnMaterials ?? ctx.options.funcTransportAutoRefresh;
    const refreshOnStock = rules.refreshOnStock ?? false;
    const freeCooldownLast = rules.freeCooldownLast ?? false;

    const home = await ctx.cgi.callShark('nc', 'cgi_farm_order_index', { queryData: 1 });
    if (!checkReplyAuth(ctx, home)) return { ok: false, actions: 0, summary: home.message, authExpired: home.authExpired };
    const data = experienceReply(home);
    if (!data || integer(data.ecode) !== 0 || !Array.isArray(data.info)) {
      return { ok: false, actions: 0, summary: home.message || '读取运输机订单失败' };
    }
    const orders = asRows(data.info);
    const cropReply = await ctx.cgi.callShark('nc', 'cgi_farm_getusercrop', { f: '1' });
    if (!checkReplyAuth(ctx, cropReply)) return { ok: false, actions: 0, summary: cropReply.message, authExpired: cropReply.authExpired };
    const productReply = await ctx.cgi.callShark('nc', 'cgi_farm_work_productList', {});
    if (!checkReplyAuth(ctx, productReply)) return { ok: false, actions: 0, summary: productReply.message, authExpired: productReply.authExpired };

    const cropData = experienceReply(cropReply);
    const productData = experienceReply(productReply);
    const fruits = inventoryMap(
      Array.isArray(cropReply.data) && cropReply.ok ? cropReply.data : cropData?.crop ?? asRow(cropData?.data)?.crop,
      'cId',
      'amount',
    );
    const products = inventoryMap(productData?.product ?? productData?.list, 'id', 'num');

    const state = farmRuntimeState(ctx.accountId);
    const now = ctx.nowSeconds();
    const day = experienceDay(now + 10);
    if (state.fixedTransportCount.day !== day) state.fixedTransportCount = { day, count: 0 };

    let committed = 0;
    let refreshed = 0;
    let cardsUsed = 0;
    let unknownStopped: CgiReply | undefined;

    for (const row of orders) {
      if (!ctx.active() || unknownStopped) break;
      const level = integer(row.level);
      const readyAt = integer(row.timestamp);
      const reward = integer(asRows(row.reward)[0]?.type);
      if (!level || readyAt === undefined || now < readyAt + 5 || reward === undefined || !Array.isArray(row.condition)) continue;
      const fixed = level === 2 || level === 4;
      const selected = matchTransportOrder(level, reward, orderKinds, currencies);
      const conds = asRows(row.condition).map((c) => {
        const type = integer(c.type);
        return {
          id: integer(c.itemid) ?? 0,
          count: integer(c.num) ?? 0,
          stock: type === 5 ? fruits : type === 81 ? products : undefined,
        };
      });
      const enough = conds.length === row.condition.length && conds.every(({ stock, id, count }) => {
        const have = stock?.get(id);
        return have !== undefined && count > 0 && have >= count;
      });
      const overFixed = fixed && fixedLimit > 0 && state.fixedTransportCount.count >= fixedLimit;
      if (selected && enough && !overFixed) {
        const r = await ctx.cgi.callShark('nc', 'cgi_farm_order_commit', { level });
        if (!checkReplyAuth(ctx, r)) return { ok: false, actions: committed + refreshed + cardsUsed, summary: r.message, authExpired: r.authExpired };
        if (unknownWriteReply(r)) { unknownStopped = r; break; }
        if (confirmedEcode(r)) {
          committed++;
          if (fixed) state.fixedTransportCount.count++;
          for (const { stock, id, count } of conds) if (stock) stock.set(id, (stock.get(id) ?? 0) - count);
          ctx.log('farm', `[运输机] 提交订单 #${level} 成功`);
        }
        continue;
      }
      const allowRefresh = selected ? refreshOnMaterials : refreshOnStock;
      if (allowRefresh && now >= (integer(row.canRefreshTime) ?? 0)) {
        const r = await ctx.cgi.callShark('nc', 'cgi_farm_order_refresh', { level });
        if (!checkReplyAuth(ctx, r)) return { ok: false, actions: committed + refreshed + cardsUsed, summary: r.message, authExpired: r.authExpired };
        if (unknownWriteReply(r)) { unknownStopped = r; break; }
        if (confirmedEcode(r)) {
          refreshed++;
          ctx.log('farm', `[运输机] 刷新订单 #${level} 成功`);
        }
      }
    }

    let cards = Math.max(0, integer(data.freeCDTimes) ?? 0);
    if (ctx.options.funcTransportFreeCd && cards > 0 && !unknownStopped && ctx.active()) {
      const targets = freeCooldownLast ? orders.slice(-1) : orders;
      for (const row of targets) {
        if (!cards || unknownStopped || !ctx.active()) break;
        const level = integer(row.level);
        const readyAt = integer(row.timestamp);
        if (!level || readyAt === undefined) continue;
        const count = Math.min(cards, Math.floor((readyAt - now) / 3600));
        for (let k = 0; k < count; k++) {
          const r = await ctx.cgi.callShark('nc', 'cgi_farm_order_freecd', { level, num: 1 });
          if (!checkReplyAuth(ctx, r)) return { ok: false, actions: committed + refreshed + cardsUsed, summary: r.message, authExpired: r.authExpired };
          if (unknownWriteReply(r)) { unknownStopped = r; break; }
          if (!confirmedEcode(r)) break;
          cards--;
          cardsUsed++;
        }
      }
    }
    const actions = committed + refreshed + cardsUsed;
    if (unknownStopped) {
      return { ok: false, actions, summary: `运输机写入未确认，已停止后续提交：${unknownStopped.message}` };
    }
    return {
      ok: true,
      actions,
      summary: `订单${orders.length}个：提交${committed}，刷新${refreshed}，免费卡${cardsUsed}，固定单今日${state.fixedTransportCount.count}`,
    };
  });
}

/** 2. Seed Essence Native Extension (159-item exclusion list + shared withEssenceWork lock). */
export async function runNativeSeedEssenceExt(ctx: FarmWorkContext, manual = false): Promise<NativeWorkResult> {
  if (!manual && !ctx.options.funcSeedEssenceEnable) {
    return { ok: true, actions: 0, summary: '种子精华未开启' };
  }
  return withEssenceWork(ctx.cgi, async () => {
    if (!ctx.active()) return { ok: false, actions: 0, summary: '账号状态已停止' };
    const excluded = new Set<number>(ESSENCE_EXCLUDED_SEED_IDS);
    const timeShop = await ctx.cgi.callShark('nc', 'query', { act: 2280001, shopid: 1 });
    if (!checkReplyAuth(ctx, timeShop)) return { ok: false, actions: 0, summary: timeShop.message, authExpired: timeShop.authExpired };
    for (const row of asRows(experienceReply(timeShop)?.shop)) {
      const id = integer(row.itemid);
      if (id) excluded.add(id);
    }
    const season = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 9, uinY: ctx.qq, uIdx: ctx.uid || ctx.qq });
    if (!checkReplyAuth(ctx, season)) return { ok: false, actions: 0, summary: season.message, authExpired: season.authExpired };
    for (const row of asRows(experienceReply(season)?.seedList)) {
      const id = integer(row.id);
      if (id) excluded.add(id);
    }
    const home = await ctx.cgi.callShark('nc', 'cgi_farm_essence', { act: 'index' });
    if (!checkReplyAuth(ctx, home)) return { ok: false, actions: 0, summary: home.message, authExpired: home.authExpired };
    const data = experienceReply(home);
    const slots = parseEssenceSlots(data?.list);
    if (!slots || integer(data?.ecode) !== 0) {
      return { ok: false, actions: 0, summary: home.message || '读取种子精华工作台失败' };
    }
    const seedReply = await ctx.cgi.callShark('ncf', 'cgi_farm_seed_list', {});
    if (!checkReplyAuth(ctx, seedReply)) return { ok: false, actions: 0, summary: seedReply.message, authExpired: seedReply.authExpired };
    const seeds = seedReply.ok ? asRows(Array.isArray(seedReply.data) ? seedReply.data : experienceReply(seedReply)?.list) : [];
    const historyReply = await ctx.cgi.callShark('ncf', 'cgi_farm_getallinfo', {
      act: 'getAllInfo', mod: 'chat', flag: 8, uId: ctx.uid || ctx.qq, ownerId: ctx.uid || ctx.qq,
    });
    if (!checkReplyAuth(ctx, historyReply)) return { ok: false, actions: 0, summary: historyReply.message, authExpired: historyReply.authExpired };
    const history = seedMixHistory(experienceReply(historyReply));

    const crops: readonly CropInfo[] = Array.isArray(ctx.gamedata.crops) ? ctx.gamedata.crops : [];
    const byName = new Map(crops.map((c) => [c.name, c.id]));
    const selected = new Set(
      String(ctx.options.funcSeedEssenceIds ?? '')
        .trim()
        .split(/[ .,;，；、/|]+/)
        .flatMap((token) => {
          const id = integer(token) ?? byName.get(token);
          return id && id > 0 ? [id] : [];
        }),
    );
    const keepSeed = Math.max(0, integer(ctx.options.funcSeedEssenceKeep) ?? 0);
    const saleKeep = integer(ctx.options.funcSeedEssenceSaleKeep) ?? 1_000_000;
    const candidates = seeds
      .flatMap((row) => {
        const id = integer(row.cId);
        const amount = integer(row.amount);
        if (!id || excluded.has(id) || integer(row.show) !== 0 || amount === undefined || amount <= 0) return [];
        if (!(Number(history?.get(id)) > 0)) return [];
        return (selected.size ? selected.has(id) : amount > keepSeed) ? [{ id, amount }] : [];
      })
      .sort((a, b) => b.amount - a.amount);

    let total = integer(data?.num) ?? 0;
    let harvested = 0;
    let planted = 0;
    let sold = 0;
    const collected = new Set<number>();
    const now = ctx.nowSeconds();

    for (const { box, cid, finishAt } of slots) {
      if (!ctx.active()) return { ok: false, actions: harvested + planted, summary: '账号状态已停止' };
      if (cid <= 0 || finishAt <= 0 || finishAt > now) continue;
      const r = await ctx.cgi.callShark('nc', 'cgi_farm_essence', { act: 'harvest', box });
      if (!checkReplyAuth(ctx, r)) return { ok: false, actions: harvested, summary: r.message, authExpired: r.authExpired };
      const body = essenceRecord(r.data);
      if (!r.ok || !body || integer(body.ecode) === undefined) {
        return { ok: false, actions: harvested, summary: `槽位 #${box} 收取结果未确认，已停止后续投放` };
      }
      if (integer(body.ecode) === 0) {
        harvested++;
        total += integer(body.add) ?? 0;
        collected.add(box);
      }
    }
    for (const { box, cid, finishAt } of slots) {
      if (!ctx.active()) break;
      if (cid > 0 && finishAt > 0 && !collected.has(box)) continue;
      const next = candidates.shift();
      if (!next) break;
      const r = await ctx.cgi.callShark('nc', 'cgi_farm_essence', { act: 'plant', box, cid: next.id });
      if (!checkReplyAuth(ctx, r)) return { ok: false, actions: harvested + planted, summary: r.message, authExpired: r.authExpired };
      if (unknownWriteReply(r)) {
        return { ok: false, actions: harvested + planted, summary: `槽位 #${box} 投放结果未确认，已停止后续投放` };
      }
      if (confirmedEcode(r)) {
        planted++;
        ctx.log('farm', `[种子精华] 槽位 #${box} 投放 #${next.id}`);
      }
    }
    if (total > saleKeep && saleKeep >= 0 && ctx.active()) {
      const amount = total - saleKeep;
      const r = await ctx.cgi.callShark('nc', 'cgi_farm_essence', { act: 'sale', num: amount });
      if (!checkReplyAuth(ctx, r)) return { ok: false, actions: harvested + planted, summary: r.message, authExpired: r.authExpired };
      if (unknownWriteReply(r)) {
        return { ok: false, actions: harvested + planted, summary: '出售种子精华结果未确认' };
      }
      if (confirmedEcode(r)) {
        sold = amount;
        total -= amount;
        ctx.log('farm', `[种子精华] 出售 ×${amount}`);
      }
    }
    return {
      ok: true,
      actions: harvested + planted + (sold > 0 ? 1 : 0),
      summary: `槽位${slots.length}：收取${harvested}，提炼${planted}，售出${sold}，精华${total}`,
    };
  });
}

/** 3. Hive Native Extension (evolution rewards logging + shared withHiveWork lock). */
export async function runNativeHiveExt(ctx: FarmWorkContext, manual = false): Promise<NativeWorkResult> {
  if (!manual && !ctx.options.funcBeeEnable) return { ok: true, actions: 0, summary: '蜂巢未开启' };
  return withHiveWork(ctx.cgi, async () => {
    if (!ctx.active()) return { ok: false, actions: 0, summary: '账号状态已停止' };
    const ownerId = ctx.uid || ctx.qq;
    const hiveRule = readFarmFunctionRules(ctx.options).hive ?? {};
    const logEvolution = hiveRule.logEvolutionRewards ?? true;
    const home = await ctx.cgi.callShark('nc', 'cgi_farm_hive_index', { ownerId });
    if (!checkReplyAuth(ctx, home)) return { ok: false, actions: 0, summary: home.message, authExpired: home.authExpired };
    const data = experienceReply(home);
    let level = hiveQuantity(data?.level);
    const config = ctx.gamedata.hiveLevel(level);
    if (!data || integer(data.ecode) !== 0 || !config) {
      return { ok: false, actions: 0, summary: home.message || '无法读取蜂巢配置' };
    }
    const auth = await ctx.cgi.callShark('nc', 'cgi_farm_index', { act: 'run', mod: 'user', v_client: 1 });
    if (!checkReplyAuth(ctx, auth)) return { ok: false, actions: 0, summary: auth.message, authExpired: auth.authExpired };
    const user = hiveRecord(experienceReply(auth)?.user);
    const now = ctx.nowSeconds();
    const vipLevel = farmShopPrivileges(experienceReply(auth), now).vipLevel;
    let coupon = hiveQuantity(user?.coupon);
    let honey = hiveQuantity(data.honey);
    let jelly = hiveQuantity(data.fwj);
    const boxes = hiveBoxes(data, true);
    const pollen = hiveQuantity(data.freeCD) + hiveQuantity(data.payCD);
    const timing = hiveTiming(data, config, now, vipLevel, true);
    let phase = timing.phase;
    let restLeft = timing.deadline - now;
    let actions = 0;
    const notes: string[] = [];

    const write = async (endpoint: string, params: Record<string, number | string>, label: string): Promise<Row | 'unknown' | undefined> => {
      const r = await ctx.cgi.callShark('nc', endpoint, params);
      if (hiveRequestStopped(r)) {
        if (r.authExpired) ctx.onAuthExpired(r.message);
        return 'unknown';
      }
      const body = hiveRecord(r.data);
      const code = integer(body?.ecode);
      if (!r.ok || code === undefined) return 'unknown';
      if (code === 0 && body) {
        actions++;
        notes.push(label);
        return body;
      }
      ctx.log('farm', `[蜂巢] ${label}失败：${String(body?.direction || r.message)}`);
    };

    if (phase === 'harvest') {
      const harvested = await write('cgi_farm_hive_harvest', { ownerId }, '收取蜂蜜');
      if (harvested === 'unknown') return { ok: false, actions, summary: '收取蜂蜜结果未确认' };
      if (harvested) {
        const addHoney = hiveQuantity(harvested.addHoney) + hiveQuantity(harvested.add);
        const gifts = asRows(harvested.pkg)
          .map((g) => `${hiveQuantity(g.itemid)}×${hiveQuantity(g.num)}`)
          .filter((s) => !s.startsWith('0×'));
        ctx.log('farm', `[蜂巢] 收蜜 +${addHoney}，蜂王浆 +${hiveQuantity(harvested.addTool)}，金币 +${hiveQuantity(harvested.addMoney)}${gifts.length ? `，神秘礼物 ${gifts.join(' ')}` : ''}`);
        honey += addHoney;
        jelly += hiveQuantity(harvested.addTool);
        phase = 'rest';
        const stamp = integer(harvested.stamp);
        restLeft = stamp === undefined ? 0 : Math.max(0, stamp + Math.max(0, config.restSeconds - (vipLevel >= 4 ? 3600 : 0)) - now);
      }
    }
    if (phase === 'rest' && restLeft >= 1800) {
      const needed = boxes.reduce((sum, b) => sum + b.count * (b.level <= 10 ? 1 : b.level <= 25 ? 2 : 3), 0);
      if (pollen >= needed) {
        const r = await write('cgi_farm_hive_restend', { free: 1 }, `花粉加速×${needed}`);
        if (r === 'unknown') return { ok: false, actions, summary: '花粉加速结果未确认' };
        if (r) phase = 'dispatch';
      } else if (ctx.options.autoFeedHive && hiveQuantity(user?.money) >= 20_000 * needed) {
        const r = await write('cgi_farm_hive_restend', {}, `金币加速×${20_000 * needed}`);
        if (r === 'unknown') return { ok: false, actions, summary: '金币加速结果未确认' };
        if (r) phase = 'dispatch';
      }
    }
    if (phase === 'dispatch') {
      const r = await write('cgi_farm_hive_work', { ownerId }, '派出蜜蜂');
      if (r === 'unknown') return { ok: false, actions, summary: '派出蜜蜂结果未确认' };
      if (r) phase = 'work';
    }
    if (ctx.options.funcBeeHoneyMode === 'sell' && honey > 0) {
      const r = await write('cgi_farm_hive_sale', { num: honey }, `出售蜂蜜×${honey}`);
      if (r === 'unknown') return { ok: false, actions, summary: '出售蜂蜜结果未确认' };
      if (r) coupon += 40 * honey;
    } else if (ctx.options.funcBeeHoneyMode === 'upgrade_bee' && (phase === 'rest' || phase === 'work')) {
      for (let pass = 0; pass < 60 && ctx.active(); pass++) {
        boxes.sort((a, b) => a.level - b.level || a.evolution - b.evolution || a.id - b.id);
        const first = boxes[0];
        if (!first || first.level <= 0 || first.level >= ctx.gamedata.beeMaxLevel()) break;
        if (first.level === 10 || first.level === 25) {
          const cost = first.level === 10 ? 100 : 200;
          const goal = first.level === 10 ? 10 : 15;
          let attempted = false;
          while (first.evolution < goal && jelly >= cost && ctx.active()) {
            const up = await write('cgi_farm_hive_upgrade', { act: 'bee', id: first.id }, `进化蜂箱#${first.id}`);
            if (up === 'unknown') return { ok: false, actions, summary: '进化蜂箱结果未确认' };
            if (!up) break;
            attempted = true;
            jelly -= cost;
            const okEvo = integer(up.isJinhua) === 1;
            if (okEvo) first.evolution++;
            if (logEvolution) {
              const rewardText = asRows(up.pkg).map((p) => `${String(p.name ?? p.itemid ?? '')}×${hiveQuantity(p.num)}`).join(' ');
              ctx.log('farm', `[蜂巢] 蜂箱 #${first.id} 进化${okEvo ? '成功' : '未成'} ${first.evolution}/${goal}（消耗蜂王浆${cost}${rewardText ? `，奖励 ${rewardText}` : ''}）`);
            }
          }
          if (first.evolution >= goal) {
            first.level++;
            first.evolution = 0;
          }
          if (!attempted) break;
        } else {
          const cost = ctx.gamedata.beeUpgradeCost(first.level);
          if (cost === undefined || honey < cost) break;
          const up = await write('cgi_farm_hive_upgrade', { act: 'bee', id: first.id }, `升级蜂箱#${first.id}`);
          if (up === 'unknown') return { ok: false, actions, summary: '升级蜂箱结果未确认' };
          if (!up) break;
          honey -= cost;
          first.level++;
        }
      }
    }
    const targetLevel = ctx.options.autoHiveUpgrade ? ctx.options.autoHiveUpgradeLevel : 0;
    while (phase === 'work' && level < targetLevel && ctx.active()) {
      const price = ctx.gamedata.hiveLevel(level)?.couponCost;
      if (price === undefined || coupon - 10_000 < price || !ctx.gamedata.hiveLevel(level + 1)) break;
      const up = await write('cgi_farm_hive_upgrade', {}, `蜂巢升至${level + 1}级`);
      if (up === 'unknown') return { ok: false, actions, summary: '升级蜂巢结果未确认' };
      if (!up) break;
      coupon -= price;
      level++;
    }
    return { ok: true, actions, summary: `蜂巢 ${level} 级${notes.length ? '：' + notes.join('，') : '，本轮无动作'}` };
  });
}

/** 4. Xiaotan Native Extension (with unknown-write immediate stop). */
export async function runNativeXiaotanExt(ctx: FarmWorkContext, manual = false): Promise<NativeWorkResult> {
  if (!manual && !ctx.options.funcXiaotanEnable) return { ok: true, actions: 0, summary: '路边小摊未开启' };
  return withAccountKeyedLock('farm_xiaotan', String(ctx.accountId), async () => {
    const idx = await ctx.cgi.callShark('nc', 'cgi_farm_xiaotan_index', { uin: ctx.qq, from: 0 });
    if (!checkReplyAuth(ctx, idx)) return { ok: false, actions: 0, summary: idx.message, authExpired: idx.authExpired };
    const d = asRow(idx.data);
    if (!d || integer(d.ecode) !== 0) return { ok: false, actions: 0, summary: String(d?.direction || '查路边小摊失败') };

    const shelves = asRows(d.shelf ?? d.shelves ?? d.list);
    let actions = 0;
    let harvested = 0;
    let advCount = 0;
    const notes: string[] = [];

    for (let i = 0; i < shelves.length && ctx.active(); i++) {
      const sh = shelves[i];
      if (num(sh.status) === 2 || num(sh.sold) === 1) {
        const hr = await ctx.cgi.callShark('nc', 'cgi_farm_xiaotan_harvest', { shelf: i });
        if (!checkReplyAuth(ctx, hr)) return { ok: false, actions, summary: hr.message, authExpired: hr.authExpired };
        if (unknownWriteReply(hr)) return { ok: false, actions, summary: `货架 #${i + 1} 收款未确认，已中止` };
        if (confirmedEcode(hr)) { harvested++; actions++; }
      }
      if (ctx.options.funcXiaotanAutoAdv && num(sh.cid) > 0 && num(sh.adv) === 0 && advCount === 0) {
        const ar = await ctx.cgi.callShark('nc', 'cgi_farm_xiaotan_onadvs', { shelf: i });
        if (!checkReplyAuth(ctx, ar)) return { ok: false, actions, summary: ar.message, authExpired: ar.authExpired };
        if (unknownWriteReply(ar)) return { ok: false, actions, summary: '打广告未确认，已中止' };
        if (confirmedEcode(ar)) { advCount++; actions++; }
      }
      if (ctx.options.funcXiaotanAutoUpgrade && num(sh.open) === 0 && num(sh.canOpen) === 1) {
        const or = await ctx.cgi.callShark('nc', 'cgi_farm_xiaotan_openshelf', { shelf: num(sh.index, i) });
        if (!checkReplyAuth(ctx, or)) return { ok: false, actions, summary: or.message, authExpired: or.authExpired };
        if (unknownWriteReply(or)) return { ok: false, actions, summary: '开货架未确认，已中止' };
        if (confirmedEcode(or)) { actions++; notes.push(`开货架#${i + 1}`); }
      }
    }
    if (ctx.options.funcXiaotanAutoUpgrade && num(d.canUpgrade) === 1 && ctx.active()) {
      const ur = await ctx.cgi.callShark('nc', 'cgi_farm_xiaotan_upgrade', {});
      if (!checkReplyAuth(ctx, ur)) return { ok: false, actions, summary: ur.message, authExpired: ur.authExpired };
      if (unknownWriteReply(ur)) return { ok: false, actions, summary: '升级小摊未确认，已中止' };
      if (confirmedEcode(ur)) { actions++; notes.push('升级小摊'); }
    }
    if (ctx.active()) {
      const dr = await ctx.cgi.callShark('nc', 'cgi_farm_xiaotan_draw', {});
      if (!checkReplyAuth(ctx, dr)) return { ok: false, actions, summary: dr.message, authExpired: dr.authExpired };
      if (confirmedEcode(dr)) { actions++; notes.push('领NPC奖'); }
    }
    if (harvested) notes.push(`收货架×${harvested}`);
    if (advCount) notes.push('打广告');
    return { ok: true, actions, summary: notes.length ? notes.join(' / ') : `小摊Lv.${num(d.lv ?? d.level)}待机` };
  });
}

/** 5. Workshop Native Extension (with recipe unlock/presents/sale + unknown-write stop). */
export async function runNativeWorkshopExt(ctx: FarmWorkContext, manual = false): Promise<NativeWorkResult> {
  if (!manual && !ctx.options.funcWorkshopEnable) return { ok: true, actions: 0, summary: '加工坊扩展未开启' };
  return withAccountKeyedLock('farm_workshop', String(ctx.accountId), async () => {
    const idx = await ctx.cgi.callShark('nc', 'cgi_farm_work_index', { uId: ctx.uid || ctx.qq });
    if (!checkReplyAuth(ctx, idx)) return { ok: false, actions: 0, summary: idx.message, authExpired: idx.authExpired };
    const d = asRow(idx.data);
    if (!d || integer(d.ecode) !== 0) return { ok: false, actions: 0, summary: String(d?.direction || '查加工坊失败') };

    const wsRules = readFarmFunctionRules(ctx.options).workshop ?? {};
    let actions = 0;
    const notes: string[] = [];

    if (num(d.harvestNum) > 0 || num(d.done) > 0 || asRows(d.doneList).length > 0) {
      const hr = await ctx.cgi.callShark('nc', 'cgi_farm_work_harvest', {});
      if (!checkReplyAuth(ctx, hr)) return { ok: false, actions, summary: hr.message, authExpired: hr.authExpired };
      if (unknownWriteReply(hr)) return { ok: false, actions, summary: '加工坊收成品未确认，已中止' };
      if (confirmedEcode(hr)) { actions++; notes.push('收成品'); }
    }
    if (wsRules.claimPresents !== false) {
      for (const r of asRows(d.recieveList ?? d.receiveList)) {
        if (!ctx.active()) break;
        const rr = await ctx.cgi.callShark('nc', 'cgi_farm_work_recieve', { uin: String(r.uin ?? '') });
        if (!checkReplyAuth(ctx, rr)) return { ok: false, actions, summary: rr.message, authExpired: rr.authExpired };
        if (unknownWriteReply(rr)) return { ok: false, actions, summary: '领取好友赠次未确认，已中止' };
        if (confirmedEcode(rr)) { actions++; notes.push(`领赠次(${String(r.uin ?? '')})`); }
      }
    }
    if (ctx.options.funcWorkshopFreeCd && num(d.working) > 0 && ctx.active()) {
      const fc = await ctx.cgi.callShark('nc', 'cgi_farm_work_freecd', { num: 1 });
      if (!checkReplyAuth(ctx, fc)) return { ok: false, actions, summary: fc.message, authExpired: fc.authExpired };
      if (unknownWriteReply(fc)) return { ok: false, actions, summary: '加工坊加速卡未确认，已中止' };
      if (confirmedEcode(fc)) { actions++; notes.push('加速卡'); }
    }
    const recipeIds = parseIntIdList(ctx.options.funcWorkshopRecipeIds);
    for (const rid of recipeIds) {
      if (!ctx.active()) break;
      const dr = await ctx.cgi.callShark('nc', 'cgi_farm_work_do', { recipe: rid, num: 1 });
      if (!checkReplyAuth(ctx, dr)) return { ok: false, actions, summary: dr.message, authExpired: dr.authExpired };
      if (unknownWriteReply(dr)) return { ok: false, actions, summary: `加工 #${rid} 未确认，已中止` };
      if (confirmedEcode(dr)) { actions++; notes.push(`加工#${rid}`); break; }
    }
    if (ctx.options.funcWorkshopAutoUpgrade && num(d.canUpgrade) === 1 && ctx.active()) {
      const ur = await ctx.cgi.callShark('nc', 'cgi_farm_work_upgrade', {});
      if (!checkReplyAuth(ctx, ur)) return { ok: false, actions, summary: ur.message, authExpired: ur.authExpired };
      if (unknownWriteReply(ur)) return { ok: false, actions, summary: '升级加工坊未确认，已中止' };
      if (confirmedEcode(ur)) { actions++; notes.push('升加工坊'); }
    }
    const saleKeep = integer(ctx.options.funcWorkshopSaleKeep) ?? -1;
    if (saleKeep >= 0 && ctx.active()) {
      const pl = await ctx.cgi.callShark('nc', 'cgi_farm_work_productList', {});
      if (!checkReplyAuth(ctx, pl)) return { ok: false, actions, summary: pl.message, authExpired: pl.authExpired };
      let sold = 0;
      for (const item of asRows(asRow(pl.data)?.list ?? asRow(pl.data)?.products ?? asRow(pl.data)?.product)) {
        const extra = num(item.num) - saleKeep;
        if (extra <= 0) continue;
        const sr = await ctx.cgi.callShark('nc', 'cgi_farm_work_sale', { id: num(item.id), num: extra });
        if (!checkReplyAuth(ctx, sr)) return { ok: false, actions, summary: sr.message, authExpired: sr.authExpired };
        if (unknownWriteReply(sr)) return { ok: false, actions, summary: '售加工成品未确认，已中止' };
        if (confirmedEcode(sr)) { sold += extra; actions++; }
      }
      if (sold > 0) notes.push(`售成品×${sold}`);
    }
    return { ok: true, actions, summary: notes.length ? notes.join(' / ') : `加工坊Lv.${num(d.lv ?? d.level)}待机` };
  });
}

/** 6. Wish Tree Native Extension (aligns with 0x6f7670 deterministic id=1 + friend blessing). */
export async function runNativeWishTreeExt(ctx: FarmWorkContext, manual = false): Promise<NativeWorkResult> {
  if (!manual && !ctx.options.funcWishEnable) return { ok: true, actions: 0, summary: '许愿树扩展未开启' };
  return withAccountKeyedLock('farm_wish', String(ctx.accountId), async () => {
    const ownerId = ctx.uid || ctx.qq;
    const idx = await ctx.cgi.callShark('nc', 'cgi_farm_wish_index', { ownerId });
    if (!checkReplyAuth(ctx, idx)) return { ok: false, actions: 0, summary: idx.message, authExpired: idx.authExpired };
    const d = asRow(idx.data);
    if (!d || integer(d.ecode) !== 0) return { ok: false, actions: 0, summary: String(d?.direction || '查许愿树失败') };

    let actions = 0;
    const notes: string[] = [];

    if (num(d.canHarvest) === 1 || num(d.status) === 2) {
      const hr = await ctx.cgi.callShark('nc', 'cgi_farm_wish_harvest', {});
      if (!checkReplyAuth(ctx, hr)) return { ok: false, actions, summary: hr.message, authExpired: hr.authExpired };
      if (unknownWriteReply(hr)) return { ok: false, actions, summary: '许愿树收获未确认，已中止' };
      if (confirmedEcode(hr)) { actions++; notes.push('收许愿礼'); }
    }
    if (ctx.options.funcWishMagicWand && num(d.starNum) < 10) {
      const mr = await ctx.cgi.callShark('nc', 'cgi_farm_wish_star', { type: 1 });
      if (!checkReplyAuth(ctx, mr)) return { ok: false, actions, summary: mr.message, authExpired: mr.authExpired };
      if (unknownWriteReply(mr)) return { ok: false, actions, summary: '魔法棒摘星未确认，已中止' };
      if (confirmedEcode(mr)) { actions++; notes.push('魔法棒摘星'); }
    } else {
      for (let i = 1; i <= 10 && ctx.active(); i++) {
        if (num(d[`star${i}`]) !== 1) continue;
        const sr = await ctx.cgi.callShark('nc', 'cgi_farm_wish_star', { type: 0, id: i });
        if (!checkReplyAuth(ctx, sr)) return { ok: false, actions, summary: sr.message, authExpired: sr.authExpired };
        if (unknownWriteReply(sr)) return { ok: false, actions, summary: `摘星 #${i} 未确认，已中止` };
        if (confirmedEcode(sr)) { actions++; notes.push(`摘星#${i}`); }
      }
    }
    if (ctx.options.funcWishVstarMode === 'upgrade' && num(d.starLv) < 15) {
      const ur = await ctx.cgi.callShark('nc', 'cgi_farm_wish_star', { act: 'upgrade', num: 1 });
      if (!checkReplyAuth(ctx, ur)) return { ok: false, actions, summary: ur.message, authExpired: ur.authExpired };
      if (unknownWriteReply(ur)) return { ok: false, actions, summary: '许愿星升阶未确认，已中止' };
      if (confirmedEcode(ur)) { actions++; notes.push('许愿星升阶'); }
    } else if (ctx.options.funcWishVstarMode === 'draw') {
      for (let i = 0; i < 3 && ctx.active(); i++) {
        // 0x6f7670 Action 220 leaves id uninitialized on stack; send deterministic id=1.
        const dr = await ctx.cgi.callShark('nc', 'cgi_farm_wish_star', { act: 'random', id: 1 });
        if (!checkReplyAuth(ctx, dr)) return { ok: false, actions, summary: dr.message, authExpired: dr.authExpired };
        if (unknownWriteReply(dr)) return { ok: false, actions, summary: '许愿池抽奖未确认，已中止' };
        if (!confirmedEcode(dr)) break;
        actions++;
        notes.push('许愿池抽奖');
      }
    }
    if (ctx.options.funcWishHelpFriend && ctx.active()) {
      const fl = await ctx.cgi.callShark('nc', 'cgi_farm_getFriendList', { mod: 'friend' });
      if (!checkReplyAuth(ctx, fl)) return { ok: false, actions, summary: fl.message, authExpired: fl.authExpired };
      const prefer = new Set(readFarmFunctionRules(ctx.options).wish?.friendQqs ?? []);
      const friends = asRows(fl.data);
      const ordered = prefer.size
        ? [...friends.filter((f) => prefer.has(String(f.uin ?? ''))), ...friends.filter((f) => !prefer.has(String(f.uin ?? '')))]
        : friends;
      let helped = 0;
      for (const f of ordered.slice(0, 12)) {
        if (!ctx.active()) break;
        const fid = farmFriendId(f.uId);
        if (!fid) continue;
        const hr = await ctx.cgi.callShark('nc', 'cgi_farm_wish_help', { ownerId: fid });
        if (!checkReplyAuth(ctx, hr)) return { ok: false, actions, summary: hr.message, authExpired: hr.authExpired };
        if (unknownWriteReply(hr)) return { ok: false, actions, summary: '祝福好友未确认，已中止' };
        if (confirmedEcode(hr)) { helped++; actions++; }
      }
      if (helped > 0) notes.push(`祝福好友×${helped}`);
    }
    return { ok: true, actions, summary: notes.length ? notes.join(' / ') : '许愿树待机' };
  });
}

/** 7. Order House Native Extension (diamond priority + >3 day auto refresh). */
export async function runNativeOrderHouse(ctx: FarmWorkContext, manual = false): Promise<NativeWorkResult> {
  if (!manual && !ctx.options.funcOrderHouseEnable) return { ok: true, actions: 0, summary: '订单小屋未开启' };
  return withAccountKeyedLock('farm_order_house', String(ctx.accountId), async () => {
    const infoRes = await ctx.cgi.callShark('nc', 'act_ios_dingdan', { act: 'index', platform: 14 });
    if (!checkReplyAuth(ctx, infoRes)) return { ok: false, actions: 0, summary: infoRes.message, authExpired: infoRes.authExpired };
    const info = asRow(infoRes.data);
    if (!info || integer(info.ecode) !== 0) return { ok: false, actions: 0, summary: String(info?.direction || '查订单小屋失败') };

    const allowOrderIds = new Set(readFarmFunctionRules(ctx.options).orderHouse?.orderIds ?? []);
    const diamondOnly = ctx.options.funcOrderHouseDiamondOnly;
    const materialEnough = (i: number) => {
      const dd = asRows(info[`dd${i}`]);
      return dd.length >= 2 && num(dd[0].rep) >= num(dd[0].num) && num(dd[1].rep) >= num(dd[1].num);
    };
    const slotAllowed = (i: number) => allowOrderIds.size === 0 || allowOrderIds.has(i + 1);

    let limit = num(info.limit);
    let submitted = 0;
    let actions = 0;
    let hasDiamond = false;

    const trySlot = async (i: number): Promise<CgiReply | undefined> => {
      if (limit >= 8 || !slotAllowed(i) || !materialEnough(i)) return;
      const r = await ctx.cgi.callShark('nc', 'act_ios_dingdan', {
        act: 'ex', id: i + 1, platform: 14, market: 16, appid: 353,
      });
      if (!checkReplyAuth(ctx, r) || unknownWriteReply(r)) return r;
      if (confirmedEcode(r)) { submitted++; limit++; actions++; }
    };

    for (let i = 0; i < 4 && ctx.active(); i++) {
      if (num(info[`bonus${i}`]) === 1) {
        hasDiamond = true;
        const stop = await trySlot(i);
        if (stop) return { ok: false, actions, summary: stop.message || '订单小屋提交未确认', authExpired: stop.authExpired };
      }
    }
    if (!diamondOnly) {
      for (let i = 0; i < 4 && ctx.active(); i++) {
        if (num(info[`bonus${i}`]) === 1) continue;
        const stop = await trySlot(i);
        if (stop) return { ok: false, actions, summary: stop.message || '订单小屋提交未确认', authExpired: stop.authExpired };
      }
    }
    let refreshed = false;
    const now = ctx.nowSeconds();
    if (!hasDiamond && ctx.options.funcOrderHouseAutoRefresh && now - num(info.ref_t) > 3 * 86400 && ctx.active()) {
      const rr = await ctx.cgi.callShark('nc', 'act_ios_dingdan', { act: 'ref', platform: 14, market: 16, appid: 353 });
      if (!checkReplyAuth(ctx, rr)) return { ok: false, actions, summary: rr.message, authExpired: rr.authExpired };
      if (unknownWriteReply(rr)) return { ok: false, actions, summary: '订单小屋刷新未确认' };
      if (confirmedEcode(rr)) { refreshed = true; actions++; }
    }
    return {
      ok: true,
      actions,
      summary: `小屋Lv.${num(info.lv)} 今日${limit}/8${submitted ? ` 交${submitted}单` : ''}${refreshed ? ' 已刷新' : ''}`,
    };
  });
}

function findMissingOrderFish(order: Row | undefined): number | undefined {
  if (!order || integer(order.ecode) !== 0) return;
  const slots = [0, 1, 2, 3];
  const ordered = [...slots.filter((s) => integer(order[`bonus${s}`]) === 1), ...slots];
  for (const s of ordered) {
    const miss = asRows(order[`dd${s}`]).find((it) => num(it.type) === 25 && num(it.rep) < num(it.num) && num(it.id) > 0);
    if (miss) return num(miss.id);
  }
}

/** 8. Fish Pool / Pair / Pearl Mussel / 99999 Auto-Stock Native Extension. */
export async function runNativeFishExt(ctx: FarmWorkContext, manual = false): Promise<NativeWorkResult> {
  if (!manual && !ctx.options.funcFishEnable) return { ok: true, actions: 0, summary: '鱼塘未开启' };
  return withMusselWork(ctx.cgi, async () => {
    if (!ctx.active()) return { ok: false, actions: 0, summary: '账号状态已停止' };
    const ownerId = ctx.uid || ctx.qq;
    const fishRules = readFarmFunctionRules(ctx.options).fish ?? {};
    const poolReply = await ctx.cgi.callShark('nc', 'cgi_fish_index', { ownerId });
    if (!checkReplyAuth(ctx, poolReply)) return { ok: false, actions: 0, summary: poolReply.message, authExpired: poolReply.authExpired };
    const pool = experienceReply(poolReply);
    if (!pool || integer(pool.lv) === undefined || !Array.isArray(pool.fish)) {
      return { ok: false, actions: 0, summary: poolReply.message || '无法读取鱼塘状态' };
    }
    const now = ctx.nowSeconds();
    let actions = 0;
    const notes: string[] = [];

    // 1) Harvest mature fish slots
    for (const [idx, raw] of asRows(pool.fish).entries()) {
      if (!ctx.active()) break;
      const fid = num(raw.fid);
      const mature = num(raw.mature ?? raw.isMature) === 1 || (num(raw.harvest_time) > 0 && num(raw.harvest_time) <= now);
      if (fid <= 0 || !mature) continue;
      const hr = await ctx.cgi.callShark('nc', 'cgi_fish_harvest', { index: num(raw.index, idx), ownerId });
      if (!checkReplyAuth(ctx, hr)) return { ok: false, actions, summary: hr.message, authExpired: hr.authExpired };
      if (unknownWriteReply(hr)) return { ok: false, actions, summary: '收鱼结果未确认，已中止' };
      if (confirmedEcode(hr)) { actions++; notes.push(`收鱼#${fid}`); }
    }

    // 2) 99999 sentinel: find missing order fish or lowest-stocked coin fish from whitelist
    const stockIds = fishRules.stockIds ?? [];
    const usesSentinel = stockIds.includes(99999);
    let targetFish = stockIds.find((id) => id > 0 && id !== 99999) ?? 0;
    if (usesSentinel) {
      const orderReply = await ctx.cgi.callShark('nc', 'act_ios_dingdan', { act: 'index', platform: 14 });
      if (!checkReplyAuth(ctx, orderReply)) return { ok: false, actions, summary: orderReply.message, authExpired: orderReply.authExpired };
      targetFish = findMissingOrderFish(experienceReply(orderReply)) ?? 0;
      if (targetFish === 0) {
        const rep = await ctx.cgi.callShark('ncf', 'cgi_fish_user_rep', {});
        if (!checkReplyAuth(ctx, rep)) return { ok: false, actions, summary: rep.message, authExpired: rep.authExpired };
        const stored = asRows(rep.ok ? rep.data : undefined);
        targetFish = COIN_FISH_WHITELIST[0];
        let minStock = Infinity;
        for (const id of COIN_FISH_WHITELIST) {
          const count = num(stored.find((r) => num(r.fid) === id)?.num);
          if (count < minStock) { minStock = count; targetFish = id; }
        }
      }
    }
    const emptySlots = asRows(pool.fish).filter((f) => num(f.fid) <= 0);
    if (targetFish > 0 && emptySlots.length > 0 && ctx.active()) {
      const pr = await ctx.cgi.callShark('nc', 'cgi_fish_plant', { fid: targetFish, num: emptySlots.length });
      if (!checkReplyAuth(ctx, pr)) return { ok: false, actions, summary: pr.message, authExpired: pr.authExpired };
      if (unknownWriteReply(pr)) return { ok: false, actions, summary: '放鱼结果未确认，已中止' };
      if (confirmedEcode(pr) || num(asRow(pr.data)?.fid) > 0) {
        actions++;
        notes.push(`补苗#${targetFish}×${emptySlots.length}`);
      }
    }

    // 3) Pair fish if enabled
    if (fishRules.pair !== false && ctx.active()) {
      const pairReply = await ctx.cgi.callShark('nc', 'cgi_fish_pair', { act: 'index', ownerId });
      if (!checkReplyAuth(ctx, pairReply)) return { ok: false, actions, summary: pairReply.message, authExpired: pairReply.authExpired };
      const pairData = experienceReply(pairReply);
      if (pairData && num(pairData.canAward) === 1) {
        const aw = await ctx.cgi.callShark('nc', 'cgi_fish_pair', { act: 'award', ownerId });
        if (!checkReplyAuth(ctx, aw)) return { ok: false, actions, summary: aw.message, authExpired: aw.authExpired };
        if (unknownWriteReply(aw)) return { ok: false, actions, summary: '鱼塘配对领奖未确认，已中止' };
        if (confirmedEcode(aw)) { actions++; notes.push('配对领奖'); }
      }
    }

    // 4) Pearl Mussel maintenance
    if (fishRules.compositeMussel !== false && ctx.active()) {
      const mussel = await ctx.cgi.callShark('nc', 'cgi_pearl_mussles', { act: 'index', ownerId });
      if (!checkReplyAuth(ctx, mussel)) return { ok: false, actions, summary: mussel.message, authExpired: mussel.authExpired };
      const mData = experienceReply(mussel);
      if (mData && integer(mData.level) !== undefined) {
        const vt = await ctx.cgi.callShark('nc', 'cgi_farm_get_virtualtools', {});
        if (!checkReplyAuth(ctx, vt)) return { ok: false, actions, summary: vt.message, authExpired: vt.authExpired };
        const tools = musselTools({ virtualtool: asRows(experienceReply(vt)?.virtualtool).filter((r) => num(r.type) === 37) }) ?? [];
        const feedToolId = tools[0];
        if (feedToolId && num(mData.status) === 1 && num(mData.feed_time) <= now) {
          const fr = await ctx.cgi.callShark('nc', 'cgi_pearl_mussles', { act: 'feed', id: feedToolId, ownerId });
          if (!checkReplyAuth(ctx, fr)) return { ok: false, actions, summary: fr.message, authExpired: fr.authExpired };
          if (unknownWriteReply(fr)) return { ok: false, actions, summary: '喂养珍珠蚌未确认，已中止' };
          if (musselReply(fr)) { actions++; notes.push('喂珍珠蚌'); }
        }
      }
    }

    // 5) Piece compose
    if (ctx.options.funcFishPieceCompose && ctx.active()) {
      const shop = await ctx.cgi.callShark('nc', 'cgi_fish_piece', { act: 'index' });
      if (!checkReplyAuth(ctx, shop)) return { ok: false, actions, summary: shop.message, authExpired: shop.authExpired };
      for (const item of asRows(experienceReply(shop)?.list)) {
        if (!ctx.active()) break;
        if (num(item.num) >= num(item.need, 999999) && num(item.id) > 0) {
          const cr = await ctx.cgi.callShark('nc', 'cgi_fish_piece', { act: 'compose', id: num(item.id) });
          if (!checkReplyAuth(ctx, cr)) return { ok: false, actions, summary: cr.message, authExpired: cr.authExpired };
          if (unknownWriteReply(cr)) return { ok: false, actions, summary: '碎片合成未确认，已中止' };
          if (confirmedEcode(cr)) { actions++; notes.push(`合鱼#${num(item.id)}`); }
        }
      }
    }

    return { ok: true, actions, summary: notes.length ? notes.join(' / ') : `鱼塘Lv.${num(pool.lv)}已巡检` };
  });
}

/** 9a. Multi-select Package Scan (stores latest snapshot for package_open validation). */
export async function scanNativePackages(ctx: FarmWorkContext): Promise<{ result: NativeWorkResult; items: ScannedPackageItem[] }> {
  const reply = await ctx.cgi.callShark('nc', 'cgi_multipkg', { act: 'index', showtype: 1 });
  if (!checkReplyAuth(ctx, reply)) {
    return { result: { ok: false, actions: 0, summary: reply.message, authExpired: reply.authExpired }, items: [] };
  }
  const body = asRow(reply.data);
  if (!reply.ok || !body || integer(body.ecode) !== 0) {
    return { result: { ok: false, actions: 0, summary: reply.message || '查询多选包裹失败' }, items: [] };
  }
  const items: ScannedPackageItem[] = asRows(body.item ?? body.list ?? body.pkgs).map((row) => {
    const id = num(row.id ?? row.itemid);
    return {
      id,
      num: Math.max(0, num(row.num)),
      name: typeof row.name === 'string' && row.name ? row.name : (MULTI_PKG_NAMES[id] ?? `包裹${id}`),
    };
  }).filter((item) => item.id > 0);
  const state = farmRuntimeState(ctx.accountId);
  state.packages = items;
  state.packagesScannedAt = ctx.nowSeconds();
  const total = items.reduce((s, it) => s + it.num, 0);
  return { result: { ok: true, actions: 0, summary: `共${items.length}种包裹，合计${total}个` }, items };
}

/** 9b. Multi-select Package Open (requires confirmed:true & validates IDs against latest package scan). */
export async function openNativePackages(
  ctx: FarmWorkContext,
  payload: { itemIds?: unknown; confirmed?: unknown },
  auto = false,
): Promise<NativeWorkResult> {
  if (!auto && payload.confirmed !== true) {
    return { ok: false, actions: 0, summary: '开启指定包裹需要 confirmed: true 二次确认' };
  }
  return withAccountKeyedLock('farm_package', String(ctx.accountId), async () => {
    const state = farmRuntimeState(ctx.accountId);
    let items = state.packages;
    if (auto || state.packagesScannedAt <= 0) {
      const scanned = await scanNativePackages(ctx);
      if (!scanned.result.ok) return scanned.result;
      items = scanned.items;
    }
    const requestedIds = auto
      ? parseIntIdList(ctx.options.funcPkgIds)
      : parseIntIdList(payload.itemIds);
    if (requestedIds.length === 0) {
      return { ok: false, actions: 0, summary: '未指定要开启的包裹 ID' };
    }
    const byId = new Map(items.map((it) => [it.id, it]));
    const invalid = requestedIds.filter((id) => !byId.has(id));
    if (!auto && invalid.length > 0) {
      return { ok: false, actions: 0, summary: `包裹 ID [${invalid.join(',')}] 不在最新包裹快照中，请先扫描包裹` };
    }
    let actions = 0;
    let openedTotal = 0;
    const notes: string[] = [];
    for (const id of requestedIds) {
      if (!ctx.active()) break;
      const target = byId.get(id);
      if (!target || target.num <= 0) continue;
      const ur = await ctx.cgi.callShark('nc', 'cgi_multipkg', { act: 'use', itemid: id, num: target.num });
      if (!checkReplyAuth(ctx, ur)) return { ok: false, actions, summary: ur.message, authExpired: ur.authExpired };
      if (unknownWriteReply(ur)) return { ok: false, actions, summary: `开启包裹[${target.name}]未确认，已中止` };
      if (confirmedEcode(ur)) {
        actions++;
        openedTotal += target.num;
        target.num = 0;
        notes.push(`${target.name}×${target.num || 1}`);
        ctx.log('farm', `[包裹] 开启 [${target.name}] 成功`);
      }
    }
    // Also open lucky bags (245/246/247) when running auto package sweep
    if (auto && ctx.options.funcOpenLuckyBags && ctx.active()) {
      const vt = await ctx.cgi.callShark('nc', 'cgi_farm_get_virtualtools', {});
      if (checkReplyAuth(ctx, vt)) {
        const bags = [{ id: 245, name: '铜福袋' }, { id: 246, name: '银福袋' }, { id: 247, name: '金福袋' }];
        for (const it of asRows(asRow(vt.data)?.virtualtool ?? asRow(vt.data)?.list ?? vt.data)) {
          const bag = bags.find((b) => b.id === num(it.id));
          if (!bag || num(it.num) <= 0) continue;
          const r = await ctx.cgi.callShark('nc', 'cgi_farm_virtualtool_usage', { id: bag.id, num: 1 });
          if (!checkReplyAuth(ctx, r)) return { ok: false, actions, summary: r.message, authExpired: r.authExpired };
          if (unknownWriteReply(r)) return { ok: false, actions, summary: `开启${bag.name}未确认，已中止` };
          if (confirmedEcode(r)) { actions++; notes.push(`开${bag.name}`); }
        }
      }
    }
    return {
      ok: true,
      actions,
      summary: openedTotal > 0 || notes.length > 0 ? `已开启 ${openedTotal} 个包裹（${notes.join(' / ')}）` : '勾选包裹库存均为 0',
    };
  });
}

/** 10. Shop Refresh (fishing/buling shop stats snapshot, no ranch family overlap). */
export async function refreshNativeShopStats(ctx: FarmWorkContext): Promise<NativeWorkResult> {
  const shop = await ctx.cgi.callShark('nc', 'cgi_farm_buling', { act: 'shopIndex' });
  if (!checkReplyAuth(ctx, shop)) return { ok: false, actions: 0, summary: shop.message, authExpired: shop.authExpired };
  const body = asRow(shop.data);
  if (!shop.ok || !body || integer(body.ecode) !== 0) {
    return { ok: false, actions: 0, summary: shop.message || '刷新捕鱼补领商店失败' };
  }
  const rows = asRows(body.list ?? body.shop).map((it, idx) => ({
    id: num(it.itemId ?? it.itemid ?? it.id, idx + 1),
    name: String(it.name ?? `商品#${idx + 1}`),
    price: num(it.exnum ?? it.price),
    limit: num(it.limit ?? it.buylimit),
    bought: num(it.bought ?? it.buynum),
  }));
  const state = farmRuntimeState(ctx.accountId);
  state.shopStats = { updatedAt: ctx.nowSeconds(), shopItems: rows, totalCount: rows.length };
  let actions = 0;
  const wantBuy = readFarmFunctionRules(ctx.options).shop?.buyFishingRewards || Boolean(ctx.options.funcBulingExchangeIds.trim());
  if (wantBuy && ctx.options.funcBulingExchangeIds.trim()) {
    const targets = ctx.options.funcBulingExchangeIds.split(/[\s;；/|]+/).map((s) => s.trim()).filter(Boolean);
    const rawList = asRows(body.list ?? body.shop);
    for (let i = 0; i < rawList.length && ctx.active(); i++) {
      const key = `${num(rawList[i].itemtype)},${num(rawList[i].itemId ?? rawList[i].itemid ?? rawList[i].id)}`;
      if (!targets.includes(key) && !targets.includes(String(i + 1))) continue;
      const ex = await ctx.cgi.callShark('nc', 'cgi_farm_buling', { act: 'shopEx', id: i + 1 });
      if (!checkReplyAuth(ctx, ex)) return { ok: false, actions, summary: ex.message, authExpired: ex.authExpired };
      if (unknownWriteReply(ex)) return { ok: false, actions, summary: `补领商店兑换 #${i + 1} 未确认，已中止` };
      if (confirmedEcode(ex)) actions++;
    }
  }
  return { ok: true, actions, summary: `捕鱼补领商店已同步（${rows.length} 项，兑换 ${actions} 项）` };
}

/** 11. Nutrient Tasks Claim (red/yellow 30-bit tasks + free claim). */
export async function runNativeNutrientClaim(ctx: FarmWorkContext, manual = false): Promise<NativeWorkResult> {
  const tasks = Boolean(ctx.options.yingyangyeTask || manual);
  const free = Boolean(ctx.options.yingyangyeFreeBuy || manual);
  if (!tasks && !free) return { ok: true, actions: 0, summary: '营养液任务未开启' };
  const state = farmRuntimeState(ctx.accountId);
  const res = await state.nutrientTasks.run({
    cgi: ctx.cgi,
    source: 'desktop',
    tasks,
    free,
    active: () => ctx.active(),
    now: () => ctx.nowSeconds(),
    onAction: (label) => ctx.log('farm', `[营养液] ${label}`),
  });
  if (res.stopped?.authExpired) ctx.onAuthExpired(res.stopped.message);
  return {
    ok: !res.stopped,
    actions: res.actions,
    summary: res.stopped ? res.stopped.message : (res.actions > 0 ? `领取营养液 ${res.actions} 项` : '营养液今日无待领项'),
    authExpired: res.stopped?.authExpired,
  };
}

/** 12. Four Immortals Tribute + Merit Book + Explicit -10002 Friend Cleanup. */
export async function runNativeImmortals(ctx: FarmWorkContext, manual = false): Promise<NativeWorkResult> {
  if (!manual && !ctx.options.xiaoxianEnable) return { ok: true, actions: 0, summary: '四小仙供奉未开启' };
  return withAccountKeyedLock('farm_immortals', String(ctx.accountId), async () => {
    let actions = 0;
    const notes: string[] = [];
    // 1) Collect merit book salary
    const incomeReply = await ctx.cgi.callShark('nc', 'cgi_farm_sx_get_money', {});
    if (!checkReplyAuth(ctx, incomeReply)) return { ok: false, actions, summary: incomeReply.message, authExpired: incomeReply.authExpired };
    const income = confirmedEcode(incomeReply);
    if (income) {
      const money = num(income.money);
      if (money > 0) {
        actions++;
        notes.push(`功德簿金币+${money}`);
        ctx.log('farm', `[四小仙] 好友功德簿收取 金币×${money}`);
      }
    }
    // 2) Tribute friends' active immortals in configured order
    const contrib = readXiaoxianContribution(ctx.options);
    const order = contrib.length > 0
      ? contrib.map((s) => Number(s)).filter((n) => n >= 1 && n <= 4)
      : [1, 2, 3, 4];
    const friendsReply = await ctx.cgi.callShark('nc', 'cgi_farm_getFriendList', { mod: 'friend' });
    if (!checkReplyAuth(ctx, friendsReply)) return { ok: false, actions, summary: friendsReply.message, authExpired: friendsReply.authExpired };
    const friends = asRows(friendsReply.data);
    const targets: Array<{ qq: string; uid: string; type: number }> = [];
    const now = ctx.nowSeconds();
    for (const f of friends) {
      if (!ctx.active()) break;
      const qq = farmFriendId(f.uin);
      const uid = farmFriendId(f.uId);
      if (!qq || !uid) continue;
      const deityReply = await ctx.cgi.callShark('nc', 'cgi_farm_sx_dedicate_list', { ownerId: uid, f: 1 });
      if (!checkReplyAuth(ctx, deityReply)) return { ok: false, actions, summary: deityReply.message, authExpired: deityReply.authExpired };
      const deity = confirmedEcode(deityReply);
      if (deity && num(deity.validTime) > now) {
        targets.push({ qq, uid, type: num(deity.id) - 92000 });
      }
    }
    const allowDeleteFriend = Boolean((ctx.options as unknown as Record<string, unknown>).xiaoxianDeleteFriend);
    let offered = 0;
    let deleted = 0;
    for (const type of order) {
      for (const friend of targets.filter((t) => t.type === type)) {
        if (!ctx.active()) break;
        const offerReply = await ctx.cgi.callShark('nc', 'cgi_farm_sx_dedicate', { ownerId: friend.uid });
        if (!checkReplyAuth(ctx, offerReply)) return { ok: false, actions, summary: offerReply.message, authExpired: offerReply.authExpired };
        if (unknownWriteReply(offerReply)) return { ok: false, actions, summary: '小仙供奉结果未确认，已中止' };
        const offer = asRow(offerReply.data) ?? {};
        const ecode = integer(offer.ecode);
        if (ecode === 0) {
          actions++;
          offered++;
          const typeCode = integer(offer.type);
          const rewardName = typeCode === 3
            ? (IMMORTAL_FERT_NAMES[num(offer.item)] ?? '化肥')
            : typeCode === 6 ? '金币' : typeCode === 30 ? '经验' : '';
          ctx.log('farm', `[四小仙] 供奉 ${IMMORTAL_NAMES[type - 1] ?? '小仙'}${rewardName ? ` 获得 ${rewardName}×${num(offer.num)}` : ''}`);
        } else if (ecode === -10002) {
          if (allowDeleteFriend) {
            const del = await ctx.cgi.callShark('nc', 'cgi_farm_friend', { act: 'del', fuin: friend.qq });
            if (!checkReplyAuth(ctx, del)) return { ok: false, actions, summary: del.message, authExpired: del.authExpired };
            if (confirmedEcode(del)) { actions++; deleted++; }
          } else {
            ctx.log('farm', `[四小仙] -10002 非双向好友 ${friend.qq}，未开启自动删除已跳过`);
          }
        }
      }
    }
    if (offered > 0) notes.push(`供奉×${offered}`);
    if (deleted > 0) notes.push(`清理单向好友×${deleted}`);
    return { ok: true, actions, summary: notes.length ? notes.join(' / ') : '四小仙巡检完成' };
  });
}

/** 13. VIP Garden Charming Vine Native Automation (single queue under farm_land). */
export async function runNativeVipGarden(ctx: FarmWorkContext, manual = false): Promise<NativeWorkResult> {
  const strategy = readVipGardenStrategy(ctx.options);
  const enabled = manual || Boolean((ctx.options as unknown as Record<string, unknown>).vipGardenEnable) || strategy.plots.length > 0;
  if (!enabled) return { ok: true, actions: 0, summary: 'VIP 花园迷人藤未开启' };
  return withAccountKeyedLock('farm_land', String(ctx.accountId), async () => {
    const query = await ctx.cgi.callShark('nc', 'query', { act: '2033006' });
    if (!checkReplyAuth(ctx, query)) return { ok: false, actions: 0, summary: query.message, authExpired: query.authExpired };
    const plots = asRows(asRow(query.data)?.newland);
    const gardenReply = await ctx.cgi.callShark('nc', 'cgi_vip_land', { act: 'index' });
    if (!checkReplyAuth(ctx, gardenReply)) return { ok: false, actions: 0, summary: gardenReply.message, authExpired: gardenReply.authExpired };
    const home = confirmedEcode(gardenReply);
    if (!home) return { ok: false, actions: 0, summary: gardenReply.message || '读取 VIP 花园失败' };

    const lands = asRows(home.land);
    const seeds = asRows(home.seedlist);
    const toolStock = asRows(home.toollist);
    const now = ctx.nowSeconds();
    let coins = num(home.vcoin);
    let actions = 0;
    const notes: string[] = [];

    const freePlots = plots
      .filter((p) => !num(p.cropId) && num(p.lanid) > 0)
      .map((p) => ({ id: num(p.lanid), vine: lands.find((l) => num(l.index) === num(p.lanid)) }));
    const selectedPlots = strategy.plots.length > 0
      ? freePlots.filter((p) => strategy.plots.includes(p.id))
      : freePlots;

    // 1) Harvest mature vines
    for (const { id, vine } of freePlots) {
      if (!ctx.active()) break;
      if (vine && num(vine.harvest_t) > 0 && num(vine.harvest_t) < now) {
        const hr = await ctx.cgi.callShark('nc', 'cgi_vip_land', { act: 'harvest', index: id });
        if (!checkReplyAuth(ctx, hr)) return { ok: false, actions, summary: hr.message, authExpired: hr.authExpired };
        if (unknownWriteReply(hr)) return { ok: false, actions, summary: '收获迷人藤未确认，已中止' };
        if (confirmedEcode(hr)) { actions++; notes.push(`收迷人藤#${id}`); }
      }
    }
    // 2) Plant empty selected plots (buy seed if coins >= 500)
    const liveCount = freePlots.filter((p) => p.vine && num(p.vine.id) > 0).length;
    const emptyPlot = selectedPlots.find((p) => !num(p.vine?.id));
    if (emptyPlot && (strategy.maxVines === 0 || liveCount < strategy.maxVines) && ctx.active()) {
      let seedNum = num(seeds.find((s) => num(s.id) === 1)?.num);
      if (seedNum <= 0 && coins >= 500) {
        const buy = await ctx.cgi.callShark('nc', 'cgi_vip_land', { act: 'buy', cid: 1, num: 1 });
        if (!checkReplyAuth(ctx, buy)) return { ok: false, actions, summary: buy.message, authExpired: buy.authExpired };
        if (unknownWriteReply(buy)) return { ok: false, actions, summary: '购买迷人藤种子未确认，已中止' };
        if (confirmedEcode(buy)) { seedNum++; coins -= 500; actions++; notes.push('购迷人藤种'); }
      }
      if (seedNum > 0) {
        const pl = await ctx.cgi.callShark('nc', 'cgi_vip_land', { act: 'plant', index: emptyPlot.id, cid: 1 });
        if (!checkReplyAuth(ctx, pl)) return { ok: false, actions, summary: pl.message, authExpired: pl.authExpired };
        if (unknownWriteReply(pl)) return { ok: false, actions, summary: '种植迷人藤未确认，已中止' };
        if (confirmedEcode(pl)) { actions++; notes.push(`种迷人藤#${emptyPlot.id}`); }
      }
    }
    // 3) Apply speed/cooldown/leaf/time tools on active vines
    for (const { id, vine } of selectedPlots) {
      if (!ctx.active() || !vine || !num(vine.id) || num(vine.ml) >= 10000) continue;
      const start = num(vine.plant_t) + 3600;
      const count = num(vine.sum_tool);
      const tryTool = async (tid: number, label: string): Promise<boolean | 'unknown'> => {
        if (num(toolStock.find((t) => num(t.id) === tid)?.num) <= 0) return false;
        const r = await ctx.cgi.callShark('nc', 'cgi_vip_land', { act: 'rs', index: id, tid });
        if (!checkReplyAuth(ctx, r) || unknownWriteReply(r)) return 'unknown';
        if (confirmedEcode(r)) { actions++; notes.push(`${label}#${id}`); return true; }
        return false;
      };
      if (strategy.useSpeedTool && now < start) {
        const res = await tryTool(15, '加速药水');
        if (res === 'unknown') return { ok: false, actions, summary: '花园药水未确认，已中止' };
      } else if (strategy.useCooldownTool && count === 60 && num(vine.cd) - num(vine.harvest_t) > 0 && num(vine.cd) - num(vine.harvest_t) < 10800) {
        const res = await tryTool(17, '冷却药水');
        if (res === 'unknown') return { ok: false, actions, summary: '花园冷却药水未确认，已中止' };
      } else if (strategy.useLandTool && !num(vine.rs) && strategy.landToolId > 0) {
        const res = await tryTool(strategy.landToolId, '土地药水');
        if (res === 'unknown') return { ok: false, actions, summary: '花园土地药水未确认，已中止' };
      } else if (strategy.legacyPlots.includes(id) && strategy.maxGrowthForTool > 0 && num(vine.ml) < strategy.maxGrowthForTool
        && strategy.minDaysForTool > 0 && num(vine.harvest_t) - now < strategy.minDaysForTool * 86400) {
        const res = await tryTool(14, '时间药水');
        if (res === 'unknown') return { ok: false, actions, summary: '花园时间药水未确认，已中止' };
      }
    }
    return { ok: true, actions, summary: notes.length ? notes.join(' / ') : `VIP花园Lv.${num(home.lv)}已巡检` };
  });
}

/** 14. Friend 3-Mode Scan (priority / operable / all). */
export async function runNativeFriendScan(ctx: FarmWorkContext, manual = false): Promise<NativeWorkResult> {
  const raw = ctx.options as unknown as Record<string, unknown>;
  const enabled = manual || Boolean(raw.friendFarmScanEnable);
  const rawModes = Array.isArray(raw.friendFarmScanModes) ? raw.friendFarmScanModes.map(String) : ['priority', 'operable'];
  const modes = rawModes.filter((m) => m === 'priority' || m === 'operable' || m === 'all');
  if (!enabled || modes.length === 0) return { ok: true, actions: 0, summary: '好友三模式扫描未开启' };

  return withAccountKeyedLock('farm_friend_scan', String(ctx.accountId), async () => {
    const rosterReply = await ctx.cgi.callShark('nc', 'cgi_farm_getFriendList', { mod: 'friend' });
    if (!checkReplyAuth(ctx, rosterReply)) return { ok: false, actions: 0, summary: rosterReply.message, authExpired: rosterReply.authExpired };
    const friends = new Map<string, string>();
    const uins: string[] = [];
    const uids: string[] = [];
    for (const item of asRows(rosterReply.data)) {
      const uin = farmFriendId(item.uin);
      const uid = farmFriendId(item.uId);
      if (uin && uid) {
        friends.set(uin, uid);
        uins.push(uin);
        uids.push(uid);
      }
    }
    let operableUins: string[] = [];
    if (modes.includes('operable') && friends.size > 0) {
      const filterReply = await ctx.cgi.callShark('nc', 'cgi_farm_getstatus_filter', {
        cmd: 3, friend_uids: uids.join(','), friend_uins: uins.join(','),
      });
      if (!checkReplyAuth(ctx, filterReply)) return { ok: false, actions: 0, summary: filterReply.message, authExpired: filterReply.authExpired };
      const st = asRow(asRow(filterReply.data)?.status) ?? {};
      if (!Object.hasOwn(st, '')) {
        operableUins = Object.keys(st)
          .map((k) => farmFriendId(k) ?? farmFriendId(Number(k)))
          .filter((v): v is string => v !== undefined);
      }
    }
    const priorityList = modes.includes('priority')
      ? (String(raw.friendFarmPriorityUins ?? '').match(/\d+/g) ?? []).map((id) => id.replace(/^0+(?=\d)/, ''))
      : [];
    const selected = new Set<string>([
      ...priorityList,
      ...operableUins,
      ...(modes.includes('all') ? friends.keys() : []),
    ]);
    const ownUin = farmFriendId(ctx.qq) ?? ctx.qq;
    const counts = { spraying: 0, clearWeed: 0, water: 0 };
    let scanned = 0;
    let handled = 0;
    let exp = 0;

    for (const uin of selected) {
      if (!ctx.active()) break;
      const uid = friends.get(uin);
      if (!uid || uin === ownUin) continue;
      const homeReply = await ctx.cgi.callShark('nc', 'cgi_farm_index', { act: 'run', mod: 'user', ownerId: uid });
      if (!checkReplyAuth(ctx, homeReply)) {
        const total = counts.spraying + counts.clearWeed + counts.water;
        return { ok: false, actions: total, summary: homeReply.message, authExpired: homeReply.authExpired };
      }
      const home = asRow(homeReply.data) ?? {};
      const returnedOwner = asRow(home.user)?.uId;
      if (returnedOwner !== undefined && String(returnedOwner) !== uid) continue;
      const lands = asRows(home.farmlandStatus);
      scanned++;
      for (const [i, land] of lands.entries()) {
        if (!ctx.active()) break;
        const place = num(land.landid, i);
        if (num(land.a) <= 0 || !Number.isSafeInteger(place) || place < 0) continue;
        const before = counts.spraying + counts.clearWeed + counts.water;
        const jobs = {
          spraying: Math.max(0, integer(land.g) ?? 0),
          clearWeed: Math.max(0, integer(land.f) ?? 0),
          water: num(land.h) === 0 ? 1 : 0,
        };
        for (const act of ['spraying', 'clearWeed', 'water'] as const) {
          for (let n = 0; n < jobs[act] && ctx.active(); n++) {
            const res = await ctx.cgi.callShark('nc', 'cgi_farm_opt', {
              mod: 'farmlandstatus', act, place, ownerId: uid, v_client: 1,
            });
            if (!checkReplyAuth(ctx, res)) {
              const total = counts.spraying + counts.clearWeed + counts.water;
              return { ok: false, actions: total, summary: res.message, authExpired: res.authExpired };
            }
            const body = asRow(res.data) ?? {};
            if (integer(body.code) !== 1 && !Object.hasOwn(body, 'exp')) break;
            counts[act]++;
            exp += num(body.exp);
          }
        }
        if (counts.spraying + counts.clearWeed + counts.water > before) handled++;
      }
    }
    const actions = counts.spraying + counts.clearWeed + counts.water;
    return {
      ok: true,
      actions,
      summary: `好友${scanned}人，处理${handled}块，除虫${counts.spraying}/除草${counts.clearWeed}/浇水${counts.water}，经验+${exp}`,
    };
  });
}

/**
 * 15. Native Ordinary Land Strategy Execution (INV-2 single queue:
 * per-plot #1/#2/#3 rules, auto-buy seeds, priority missing fruit, delayed harvest,
 * second-season instant ripen, glove weekday/jieqi activation, pre-harvest fertilize,
 * refuse harvest/dig).
 */
export async function runNativeLandPlant(ctx: FarmWorkContext, manual = false): Promise<NativeWorkResult> {
  if (!manual && !ctx.options.landPlantRulesEnable && !String(ctx.options.plantingRules || '').trim()) {
    return { ok: true, actions: 0, summary: '菜地规则未开启' };
  }
  return withAccountKeyedLock('farm_land', String(ctx.accountId), async () => {
    if (!ctx.active()) return { ok: false, actions: 0, summary: '账号状态已停止' };
    const f = ctx.options;
    const strategy = readLandStrategy(f);
    const refuseHarvest = new Set(strategy.refuseHarvestIds);
    const refuseDig = new Set(strategy.refuseDigIds);
    const now = ctx.nowSeconds();
    const state = farmRuntimeState(ctx.accountId);

    const homeReply = await ctx.cgi.callShark('nc', 'cgi_farm_index', { act: 'run', mod: 'user', v_client: 1 });
    if (!checkReplyAuth(ctx, homeReply)) return { ok: false, actions: 0, summary: homeReply.message, authExpired: homeReply.authExpired };
    const home = asRow(homeReply.data);
    const lands = asRows(home?.farmlandStatus);
    if (!home || lands.length === 0) return { ok: false, actions: 0, summary: homeReply.message || '读取菜地首页失败' };
    state.cachedPlots = lands;

    const bagReply = await ctx.cgi.callShark('ncf', 'cgi_farm_getuserseed', { act: 'getUserSeed', mod: 'repertory' });
    if (!checkReplyAuth(ctx, bagReply)) return { ok: false, actions: 0, summary: bagReply.message, authExpired: bagReply.authExpired };
    const bag = asRows(bagReply.ok ? bagReply.data : undefined);
    const seedStock = new Map<number, number>();
    const toolStock = new Map<number, number>();
    for (const item of bag) {
      const cid = integer(item.cId);
      const tid = integer(item.tId);
      const amt = Math.max(0, integer(item.amount) ?? 0);
      if (cid && cid > 0) seedStock.set(cid, (seedStock.get(cid) ?? 0) + amt);
      if (integer(item.type) === 3 && tid && tid > 0) toolStock.set(tid, (toolStock.get(tid) ?? 0) + amt);
    }

    // Seasonal seeds for #1/#2/#3 placeholders and glove/instant checks
    const seasonReply = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 9, uinY: ctx.qq, uIdx: ctx.uid || ctx.qq });
    if (!checkReplyAuth(ctx, seasonReply)) return { ok: false, actions: 0, summary: seasonReply.message, authExpired: seasonReply.authExpired };
    const seasonData = asRow(seasonReply.data);
    const seasonalIds = asRows(seasonData?.seedList).map((s) => num(s.id)).filter((id) => id > 0);
    const seasonalSet = new Set(seasonalIds);

    // Optional missing-fruit priority from transport orders
    let missingFruitIds: number[] = [];
    if (f.priorityMissingFruit) {
      const ordReply = await ctx.cgi.callShark('nc', 'cgi_farm_order_index', { queryData: 1 });
      if (checkReplyAuth(ctx, ordReply)) {
        const orders = asRows(asRow(ordReply.data)?.info);
        missingFruitIds = orders.flatMap((o) => asRows(o.condition).filter((c) => num(c.type) === 5).map((c) => num(c.itemid))).filter((id) => id > 0);
      }
    }

    const parsedRules = parseLandPlantRules(f.plantingRules || f.landPlantRules || '');
    const plotRuleTarget = new Map<number, string>();
    for (const rule of parsedRules) {
      for (const lid of rule.lands) plotRuleTarget.set(lid, rule.target);
    }

    const gloveId = f.gloveHarvestType === 'bronze' ? 148 : f.gloveHarvestType === 'gold' ? 85 : 0;
    const useGlove = gloveId > 0 && weekdayAllowed(strategy.gloveWeekdays, now);
    const secondSeasonReady = f.instantCookedSecondSeason && weekdayAllowed(strategy.secondSeasonWeekdays, now);
    const ownerId = ctx.uid || ctx.qq;
    const owner = { ownerId, uIdx: ownerId, uinY: ctx.qq, v_client: 1 };

    let actions = 0;
    const notes: string[] = [];
    let harvested = 0;
    let dug = 0;
    let planted = 0;
    let fertilized = 0;

    // Pre-select & execute sequentially on the single farm_land queue; stop immediately on unknown write.
    for (let i = 0; i < lands.length && ctx.active(); i++) {
      const land = lands[i];
      const place = num(land.landid, i);
      const cropId = num(land.a);
      const stage = num(land.b);
      const seasonIdx = num(land.j);

      // 1) Mature harvest (respect refuseHarvestIds and glove batch harvest)
      if (cropId > 0 && stage === 6 && !refuseHarvest.has(cropId) && !useGlove) {
        const hr = await ctx.cgi.callShark('nc', 'cgi_farm_plant', { mod: 'farmlandstatus', act: 'harvest', place, ...owner });
        if (!checkReplyAuth(ctx, hr)) return { ok: false, actions, summary: hr.message, authExpired: hr.authExpired };
        if (farmPlantUnknownReply(hr)) return { ok: false, actions, summary: `第${place + 1}块地收获未确认，已中止` };
        if (farmPlantConfirmed(hr)) {
          actions++; harvested++;
          land.b = 7;
        }
        continue;
      }

      // 2) Withered dig (respect refuseDigIds)
      if (cropId > 0 && stage === 7 && !refuseDig.has(cropId)) {
        const dr = await ctx.cgi.callShark('nc', 'cgi_farm_plant', { mod: 'farmlandstatus', act: 'scarify', place, ...owner });
        if (!checkReplyAuth(ctx, dr)) return { ok: false, actions, summary: dr.message, authExpired: dr.authExpired };
        if (farmPlantUnknownReply(dr)) return { ok: false, actions, summary: `第${place + 1}块地铲除未确认，已中止` };
        if (farmPlantConfirmed(dr)) {
          actions++; dug++;
          land.a = 0; land.b = 0;
        }
      }

      // 3) Empty plot planting (#1/#2/#3 placeholder -> missing fruit -> auto-buy)
      if (num(land.a) === 0 || num(land.b) === 0) {
        const ruleTarget = plotRuleTarget.get(i + 1);
        let chosen = 0;
        if (ruleTarget) {
          if (ruleTarget.startsWith('#')) {
            const idx = Math.max(0, parseInt(ruleTarget.slice(1), 10) - 1);
            chosen = seasonalIds[idx] ?? 0;
          } else {
            chosen = parseInt(ruleTarget, 10) || 0;
          }
        } else if (missingFruitIds.length > 0) {
          chosen = missingFruitIds[i % missingFruitIds.length];
        }
        if (chosen <= 0) continue;
        let have = seedStock.get(chosen) ?? 0;
        if (have <= 0 && f.autoBuySeeds) {
          const buy = await ctx.cgi.callShark('ncf', 'cgi_farm_buyseed', { act: 'buySeed', cId: chosen, number: 1 });
          if (!checkReplyAuth(ctx, buy)) return { ok: false, actions, summary: buy.message, authExpired: buy.authExpired };
          if (unknownWriteReply(buy)) return { ok: false, actions, summary: `购种 #${chosen} 未确认，已中止` };
          if (confirmedEcode(buy) || integer(asRow(buy.data)?.code) === 1) {
            have = 1;
            seedStock.set(chosen, 1);
            actions++;
          }
        }
        if (have > 0) {
          const pr = await ctx.cgi.callShark('nc', 'cgi_farm_plant', { mod: 'farmlandstatus', act: 'planting', place, cId: chosen, ...owner });
          if (!checkReplyAuth(ctx, pr)) return { ok: false, actions, summary: pr.message, authExpired: pr.authExpired };
          if (farmPlantUnknownReply(pr)) return { ok: false, actions, summary: `第${place + 1}块地播种未确认，已中止` };
          if (farmPlantConfirmed(pr)) {
            seedStock.set(chosen, have - 1);
            land.a = chosen; land.b = 1;
            actions++; planted++;
          }
        }
        continue;
      }

      // 4) Growing plot: second-season instant ripen or stage/interval fertilizer
      if (cropId > 0 && stage >= 1 && stage < 6) {
        const isFirstDaySeasonal = f.instantCookedJieqi && seasonalSet.has(cropId) && (state.firstSeasonDone.get(i) ?? 0) <= now;
        const doInstant = isFirstDaySeasonal || (secondSeasonReady && seasonIdx === 1);
        const toolId = f.farmLandFertilizeToolId || 1;
        const alreadyStageFertilized = !doInstant && f.fertilizeMode === 'stage' && num(land.o) >= stage;
        if (!alreadyStageFertilized && (doInstant || f.fertilizeMode === 'time' || f.fertilizeMode === 'stage') && (toolStock.get(toolId) ?? 0) > 0) {
          const fertKey = `${i}:${cropId}:${seasonIdx}:${stage}`;
          const lastAt = state.lastFertilizeAt.get(fertKey) ?? 0;
          const cooldown = f.fertilizeMode === 'time' ? Math.max(1, f.fertilizeInterval || 30) * 60 : (FERTILIZER_DURATIONS[toolId] ?? 3600);
          if (doInstant || now - lastAt >= cooldown) {
            const fr = await ctx.cgi.callShark('nc', 'cgi_farm_plant', { mod: 'farmlandstatus', act: 'fertilize', place, tId: toolId, ...owner });
            if (!checkReplyAuth(ctx, fr)) return { ok: false, actions, summary: fr.message, authExpired: fr.authExpired };
            if (farmPlantUnknownReply(fr)) return { ok: false, actions, summary: `第${place + 1}块地施肥未确认，已中止` };
            if (farmPlantConfirmed(fr)) {
              toolStock.set(toolId, (toolStock.get(toolId) ?? 1) - 1);
              state.lastFertilizeAt.set(fertKey, now);
              if (isFirstDaySeasonal) state.firstSeasonDone.set(i, now + 86400);
              actions++; fertilized++;
            } else {
              // 已知业务拒绝（例如本阶段已施过肥）：记入冷却，避免每轮重复请求同一地块
              state.lastFertilizeAt.set(fertKey, now);
            }
          }
        }
      }
    }

    // 5) Glove batch harvest when conditions met
    if (useGlove && ctx.active()) {
      const targetLands = f.gloveHarvestJieqiOnly && seasonalIds.length > 0
        ? lands.filter((l) => seasonalSet.has(num(l.a)))
        : lands;
      const eligible = targetLands.filter((l) => num(l.a) > 0 && !refuseHarvest.has(num(l.a)));
      if (eligible.length > 0 && eligible.every((l) => num(l.b) === 6)) {
        if ((state.gloveUntil.get(gloveId) ?? 0) <= now) {
          const g = await ctx.cgi.callShark('nc', 'cgi_farm_virtualtool_exchange', { ...owner, id: gloveId });
          if (!checkReplyAuth(ctx, g)) return { ok: false, actions, summary: g.message, authExpired: g.authExpired };
          if (confirmedEcode(g)) state.gloveUntil.set(gloveId, now + Math.max(60, num(asRow(g.data)?.stamp, 300)) - 10);
        }
        const places = eligible.map((l, idx) => num(l.landid, idx)).join(',');
        const hr = await ctx.cgi.callShark('nc', 'cgi_farm_plant', { mod: 'farmlandstatus', act: 'harvest', place: places, ...owner });
        if (!checkReplyAuth(ctx, hr)) return { ok: false, actions, summary: hr.message, authExpired: hr.authExpired };
        if (farmPlantUnknownReply(hr)) return { ok: false, actions, summary: '手套批量收获未确认，已中止' };
        if (farmPlantConfirmed(hr)) {
          actions++; harvested += eligible.length;
          notes.push(`手套收×${eligible.length}`);
        }
      }
    }

    if (harvested) notes.push(`收×${harvested}`);
    if (dug) notes.push(`铲×${dug}`);
    if (planted) notes.push(`种×${planted}`);
    if (fertilized) notes.push(`肥×${fertilized}`);
    return { ok: true, actions, summary: notes.length ? notes.join(' / ') : `已巡检 ${lands.length} 块菜地` };
  });
}

/** 16. Land Panel Action (`show | dig | ripe`, ordinary or time land, confirmed:true guard). */
export async function executeNativeLandPanel(ctx: FarmWorkContext, input: LandPanelInput): Promise<LandResult> {
  const queueScope = input.time ? 'time_farm' : 'farm_land';
  return withAccountKeyedLock(queueScope, String(ctx.accountId), async () => {
    const now = ctx.nowSeconds();
    if (!ctx.active()) return { ok: false, actions: 0, summary: '账号状态已停止', wake: now + 300 };

    if (input.action === 'dig' || input.action === 'ripe') {
      if (input.confirmed !== true) {
        return { ok: false, actions: 0, summary: '铲除或秒熟需要 confirmed: true 二次确认', wake: now + 300 };
      }
      if (input.land !== undefined && (!Number.isInteger(input.land) || input.land < 1 || input.land > 30)) {
        return { ok: false, actions: 0, summary: '地块编号必须在 1–30 之间', wake: now + 300 };
      }
    }

    const reply = input.time
      ? await ctx.cgi.getTimeSpace()
      : await ctx.cgi.callShark('nc', 'cgi_farm_index', { act: 'run', mod: 'user', v_client: 1 });
    if (!checkReplyAuth(ctx, reply)) {
      return { ok: false, actions: 0, summary: reply.message, authExpired: reply.authExpired, wake: now + 300 };
    }
    const body = asRow(reply.data);
    const data = input.time ? asRow(body?.res ?? body) : body;
    const lands = asRows(data?.farmlandstatus ?? data?.farmlandStatus ?? data?.lands);

    const cropLabel = (cid: number): string => (cid > 0 ? (ctx.gamedata.crop(cid)?.name ?? `作物#${cid}`) : '空地');
    const stageLabel = (s: number): string => (s === 0 ? '空地' : s === 6 ? '已成熟' : s === 7 ? '已枯萎' : `生长阶段 ${s}`);
    const buildRows = (list: Row[]) => list.map((l, idx) => {
      const landNo = num(l.landid, idx + 1);
      const cid = num(l.a ?? l.cropid);
      const stage = num(l.b ?? l.status);
      const planted = num(l.q);
      const growSec = cid > 0 ? (ctx.gamedata.crop(cid)?.totalGrowSeconds ?? ctx.gamedata.crop(cid)?.matureSeconds ?? 0) : 0;
      const seconds = planted > 0 && growSec > 0 && stage >= 1 && stage < 6 ? Math.max(0, planted + growSec - now) : 0;
      return {
        land: landNo,
        crop: cropLabel(cid),
        level: String(num(l.bitmap2 ?? l.bitmap)),
        planted,
        stage: stageLabel(stage),
        seconds,
      };
    });

    if (input.action === 'show') {
      return { ok: true, actions: 0, summary: `已同步 ${lands.length} 块土地`, wake: now + 60, rows: buildRows(lands) };
    }

    const targets = input.land !== undefined
      ? lands.filter((l, idx) => num(l.landid, idx + 1) === input.land)
      : lands.filter((l) => num(l.a ?? l.cropid) > 0);
    if (targets.length === 0) {
      return { ok: false, actions: 0, summary: '未找到符合条件的地块', wake: now + 60, rows: buildRows(lands) };
    }

    let actions = 0;
    const ownerId = ctx.uid || ctx.qq;
    const owner = { ownerId, uIdx: ownerId, uinY: ctx.qq, v_client: 1 };
    for (const [idx, land] of targets.entries()) {
      if (!ctx.active()) break;
      const landId = num(land.landid, idx + 1);
      const place = input.time ? landId : (input.land !== undefined ? input.land - 1 : idx);
      let r: CgiReply;
      if (input.action === 'dig') {
        r = input.time
          ? await ctx.cgi.callShark('nc', 'cgi_farm_time_space', { act: 'dig', landid: landId })
          : await ctx.cgi.callShark('nc', 'cgi_farm_plant', { mod: 'farmlandstatus', act: 'scarify', place, ...owner });
      } else {
        const toolId = input.time ? (ctx.options.timeFertilizeToolId || 7) : (ctx.options.farmLandFertilizeToolId || 7);
        r = input.time
          ? await ctx.cgi.timeFertilize(landId, toolId)
          : await ctx.cgi.callShark('nc', 'cgi_farm_plant', { mod: 'farmlandstatus', act: 'fertilize', place, tId: toolId, ...owner });
      }
      if (!checkReplyAuth(ctx, r)) {
        return { ok: false, actions, summary: r.message, authExpired: r.authExpired, wake: now + 300 };
      }
      const unknown = input.time ? timeYardWriteUnknown(r) || timeYardBlocked(r) : farmPlantUnknownReply(r);
      if (unknown) {
        return { ok: false, actions, summary: `地块 #${landId} 写入结果未确认，已中止`, wake: now + 300, refreshPanel: true };
      }
      const okWrite = input.time
        ? timeFarmReplyOutcome(r) === 'confirmed'
        : farmPlantConfirmed(r);
      if (okWrite) actions++;
    }
    return {
      ok: true,
      actions,
      summary: `${input.action === 'dig' ? '铲除' : '秒熟'}完成 ${actions} 块`,
      wake: now + 60,
      refreshPanel: true,
      rows: buildRows(lands),
    };
  });
}

/** 17. Native Farm Helper Panel (`farm|search|jieqi|xiaoxian|refreshXiaoxian|vip|garden|refreshShop|exchange`). */
export async function executeNativeFarmHelperPanel(
  ctx: FarmWorkContext,
  input: FarmHelperPanelInput,
): Promise<FarmHelperPanelResult> {
  if (!ctx.active()) return { ok: false, summary: '账号状态已停止' };
  const state = farmRuntimeState(ctx.accountId);
  const now = ctx.nowSeconds();

  if (input.view === 'search') {
    const words = String(input.input ?? '').replace(/[ .,;，；]+$/, '').split(/[ .,;，；]+/).filter(Boolean);
    const crops: readonly CropInfo[] = Array.isArray(ctx.gamedata.crops) ? ctx.gamedata.crops : [];
    const matches = new Map<number, { id: number; name: string }>();
    for (const word of words) {
      const exactId = /^\d+$/.test(word) ? Number(word) : undefined;
      for (const crop of crops) {
        if ((exactId !== undefined ? crop.id === exactId : crop.name.includes(word)) && !matches.has(crop.id)) {
          matches.set(crop.id, { id: crop.id, name: crop.name });
        }
      }
    }
    return { ok: true, summary: `找到 ${matches.size} 种作物`, rows: [...matches.values()] };
  }

  if (input.view === 'jieqi') {
    const r = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 9, uinY: ctx.qq, uIdx: ctx.uid || ctx.qq });
    if (!checkReplyAuth(ctx, r)) return { ok: false, summary: r.message, authExpired: r.authExpired };
    const body = confirmedEcode(r);
    if (!body) return { ok: false, summary: r.message || '读取节气种子失败' };
    return { ok: true, summary: '节气种子已同步', rows: asRows(body.seedList) };
  }

  if (input.view === 'farm') {
    const r = await ctx.cgi.callShark('nc', 'cgi_farm_index', { act: 'run', mod: 'user', v_client: 1 });
    if (!checkReplyAuth(ctx, r)) return { ok: false, summary: r.message, authExpired: r.authExpired };
    const lands = asRows(asRow(r.data)?.farmlandStatus);
    state.cachedPlots = lands;
    return { ok: true, summary: `普通菜地 ${lands.length} 块`, rows: lands };
  }

  if (input.view === 'xiaoxian' || input.view === 'refreshXiaoxian') {
    if (input.view === 'refreshXiaoxian') {
      const ref = await ctx.cgi.callShark('nc', 'cgi_farm_sx_ref', {});
      if (!checkReplyAuth(ctx, ref)) return { ok: false, summary: ref.message, authExpired: ref.authExpired };
    }
    const list = await ctx.cgi.callShark('nc', 'cgi_farm_sx_list', {});
    if (!checkReplyAuth(ctx, list)) return { ok: false, summary: list.message, authExpired: list.authExpired };
    const data = confirmedEcode(list);
    if (!data) return { ok: false, summary: list.message || '读取四小仙状态失败' };
    return { ok: true, summary: '四小仙状态已同步', rows: data };
  }

  if (input.view === 'vip') {
    const q = await ctx.cgi.callShark('nc', 'query', { act: '2033006' });
    if (!checkReplyAuth(ctx, q)) return { ok: false, summary: q.message, authExpired: q.authExpired };
    const newland = asRows(asRow(q.data)?.newland);
    return { ok: true, summary: `VIP 地块 ${newland.length} 块`, rows: newland };
  }

  if (input.view === 'garden') {
    const g = await ctx.cgi.callShark('nc', 'cgi_vip_land', { act: 'index' });
    if (!checkReplyAuth(ctx, g)) return { ok: false, summary: g.message, authExpired: g.authExpired };
    const garden = confirmedEcode(g);
    if (!garden) return { ok: false, summary: g.message || '读取 VIP 花园失败' };
    const shop = await ctx.cgi.callShark('nc', 'act_vipland_shop', { act: 'index' });
    if (checkReplyAuth(ctx, shop)) {
      const sd = confirmedEcode(shop);
      if (sd && Array.isArray(sd.pkg)) {
        state.starShop = { pkg: asRows(sd.pkg), s: num(sd.s), ref_t: num(sd.ref_t), fetchedAt: now };
      }
    }
    return { ok: true, summary: `VIP 花园 Lv.${num(garden.lv)}`, rows: { garden, shop: state.starShop } };
  }

  if (input.view === 'refreshShop') {
    const shop = state.starShop ?? { pkg: [], s: 0, ref_t: 0, fetchedAt: 0 };
    if (now < shop.ref_t + 172800) return { ok: false, summary: '尚未到两天一次的免费刷新时间' };
    const r = await ctx.cgi.callShark('nc', 'act_vipland_shop', { act: 'ref', id: 0 });
    if (!checkReplyAuth(ctx, r)) return { ok: false, summary: r.message, authExpired: r.authExpired };
    if (unknownWriteReply(r)) return { ok: false, summary: '刷新星星商店未确认' };
    shop.ref_t = now;
    state.starShop = shop;
    return { ok: true, summary: '免费刷新成功' };
  }

  if (input.view === 'exchange') {
    const no = Number(input.input);
    const shop = state.starShop;
    const item = shop?.pkg.find((r) => num(r.no) === no);
    if (!Number.isSafeInteger(no) || !item || num(item.limit) > 10000) {
      return { ok: false, summary: '商品不存在或已兑换' };
    }
    const price = num(item.p, -1);
    if (price < 0 || price > (shop?.s ?? 0)) return { ok: false, summary: '星星不足或价格无效' };
    const r = await ctx.cgi.callShark('nc', 'act_vipland_shop', { act: 'get', id: no });
    if (!checkReplyAuth(ctx, r)) return { ok: false, summary: r.message, authExpired: r.authExpired };
    if (unknownWriteReply(r)) return { ok: false, summary: '星星商店兑换未确认' };
    if (!confirmedEcode(r)) return { ok: false, summary: String(asRow(r.data)?.direction || '兑换失败') };
    if (shop) shop.s -= price;
    return { ok: true, summary: '兑换成功' };
  }

  return { ok: false, summary: '未知面板操作' };
}
