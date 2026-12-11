import { createHash } from 'node:crypto';
import { AutomaticWorkSuspended, isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import type { FarmOptions } from '../../config.js';
import type { DeepSeaOreInfo } from '../../qq/gamedata.js';
import { SHOP_GOODS, type ShopGoodConfig } from '../../qq/deepSeaShopCatalog.js';
import { experienceInteger as integer } from '../experience.js';
import { withAccountKeyedLock } from '../nativeLocks.js';
import type { NativeMetric, NativeModuleContext, NativeRow } from '../nativeSubsystems.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchOptionalInt32, ranchTextIsZero } from './ranchInventoryFields.js';

export { SHOP_GOODS, type ShopGoodConfig } from '../../qq/deepSeaShopCatalog.js';

function confirmed(reply: CgiReply) {
  const data = deepSeaReplyData(reply);
  return ranchTextIsZero(data?.ecode) ? data : undefined;
}

export function deepSeaReplyData(reply: CgiReply): Record<string, unknown> | undefined {
  if (reply.httpStatus !== undefined && reply.httpStatus !== 200) return;
  const { data } = reply;
  if (!data || typeof data !== 'object' || Array.isArray(data)) return;
  const receipt = data as Record<string, unknown>;
  if (!ranchTextIsZero(receipt.ecode) || !isRetryableError(receipt)) return receipt;
}

interface DeepSeaHomeContext {
  cgi: Pick<CgiClient, 'getDeepSeaIndex' | 'callNC'>;
  qq: string;
  vip: number;
  allowDraw: () => boolean;
  paidRequested?: () => boolean;
  clearPaidRequest?: () => void;
  recordFuel: (amount: number) => number;
  check: (reply: CgiReply) => boolean;
  onHome: (home: Record<string, unknown>) => void;
  log: (message: string) => void;
}

/** 0x73a8b0 refreshes the oil buckets from the five-bucket average, then opens each eligible empty position. */
export async function syncDesktopDeepSea(ctx: DeepSeaHomeContext): Promise<Record<string, unknown> | undefined> {
  const initial = await ctx.cgi.getDeepSeaIndex();
  if (!ctx.check(initial)) return;
  let home = confirmed(initial);
  if (!home) return;
  if (ranchInventoryInt64(home.stamp) === 0n) {
    const open = await ctx.cgi.callNC('NCQTHome', { id: 1, uin: ctx.qq });
    if (!ctx.check(open)) return;
    const opened = await ctx.cgi.getDeepSeaIndex();
    if (!ctx.check(opened)) return;
    home = confirmed(opened);
    if (!home || (integer(home.stamp) ?? 0) <= 0) return;
  }
  if (!Array.isArray(home.vSubmarine)) return;
  ctx.onHome(home);
  const level = integer(home.level);
  const oil = integer(home.oil);
  let free = integer(home.vt1579) ?? 0;
  let paid = integer(home.vt1580) ?? 0;
  if ((integer(home.stamp) ?? 0) <= 0 || level === undefined || level < 0 || oil === undefined || oil < 0
    || !Array.isArray(home.vOil)) return home;
  const buckets = home.vOil.map(integer);
  if (!buckets.every((entry): entry is number => entry !== undefined)) return home;

  const fuelLimit = 150 + level * 10 + ctx.vip * 5;
  const average = Math.floor(fuelLimit / 5);
  let count = buckets.filter((entry) => entry > 0).length;
  let collected = buckets.reduce((total, entry) => total + entry, 0);
  const refresh = async () => {
    if (count !== buckets.length && collected <= average * count) return true;
    const reply = await ctx.cgi.callNC('NCQTOilRef', {});
    if (!ctx.check(reply)) return false;
    const result = deepSeaReplyData(reply);
    // 0x73abdf and 0x73acbb reset the totals after the refresh handler returns, regardless of its receipt.
    count = 0;
    collected = 0;
    if (ranchTextIsZero(result?.ecode)) ctx.log('深海探险已刷新油桶');
    return true;
  };
  if (!await refresh()) return home;
  for (const [slot, value] of buckets.entries()) {
    if (!ctx.allowDraw()) break;
    if (ctx.paidRequested?.()) {
      if (paid <= 0) {
        ctx.clearPaidRequest?.();
        break;
      }
    } else if (free <= 0) break;
    if (value !== 0) continue;
    const reply = await ctx.cgi.callNC('NCQTGetOil', { id: slot + 1 });
    if (!ctx.check(reply)) break;
    const result = deepSeaReplyData(reply);
    if (!result) break;
    let gained = 0;
    if (result && ranchTextIsZero(result.ecode)) {
      gained = integer(result.add) ?? 0;
      free = integer(result.vt1579) ?? 0;
      paid = integer(result.vt1580) ?? 0;
      ctx.clearPaidRequest?.();
      buckets[slot] = gained;
      const balance: number = (integer(home.oil) ?? 0) + gained;
      home = { ...home, oil: balance, vt1579: free, vt1580: paid, vOil: [...buckets] };
      ctx.onHome(home);
      const total = ctx.recordFuel(gained);
      ctx.log(`深海探险获得燃油 +${gained}，拥有燃油 ${balance}，免费扳手 ${free}，付费扳手 ${paid}，单次领油上限 ${fuelLimit}，总计领油 ${total}`);
    }
    // 0x73b450 returns the default zero on rejection or an unreadable reply.
    count++;
    collected += gained;
    if (!await refresh()) break;
  }
  return home;
}

const shipUnlockCost = [0, 100, 800, 2700, 6400, 12500, 21600, 34300, 51200, 72900, 100000, 133100, 172800, 219700, 274400];
const orderUnlockCost = [0, 1000, 5000, 10000, 50000, 100000, 500000, 1000000];

interface DeepSeaUnlockContext {
  cgi: Pick<CgiClient, 'callNC'>;
  options: () => Pick<FarmOptions, 'qtAutoUnlockQt' | 'qtAutoUnlockOrder'> | undefined;
  check: (reply: CgiReply) => boolean;
  loadHome: () => Promise<Record<string, unknown> | undefined>;
  orderSlots: () => number | undefined;
  log: (message: string) => void;
}

/** 0x73b18f–0x73b1be re-enters the homepage after each confirmed unlock. */
export async function unlockDesktopDeepSea(ctx: DeepSeaUnlockContext, home: Record<string, unknown> | undefined) {
  while (home && ranchInventoryInt64(home.stamp) > 0n) {
    const options = ctx.options();
    const level = ranchOptionalInt32(home.level);
    const coin = ranchOptionalInt32(home.coin);
    if (!options || level === undefined || coin === undefined || !Array.isArray(home.vSubmarine)) break;
    const boats = home.vSubmarine.length;
    const shipCost = shipUnlockCost[boats];
    if (options.qtAutoUnlockQt && shipCost > 0 && level >= boats * 5 && coin >= shipCost) {
      const reply = await ctx.cgi.callNC('NCQTUnlockQT', {});
      if (!ctx.check(reply)) return home;
      const result = deepSeaReplyData(reply);
      if (!result) {
        home = await ctx.loadHome();
        break;
      }
      if (ranchTextIsZero(result.ecode)) {
        ctx.log(`深海解锁 #${boats + 1} 潜艇（深海金币 ${shipCost}）`);
        home = await ctx.loadHome();
        if (!Array.isArray(home?.vSubmarine) || home.vSubmarine.length <= boats) break;
        continue;
      }
    }
    if (!ctx.options()?.qtAutoUnlockOrder) break;
    // 0x73e7df uses the saved order array. The normal homepage tail updates it after unlock checks.
    const slots = ctx.orderSlots() ?? 0;
    const orderCost = orderUnlockCost[slots];
    if (!(orderCost > 0) || level < slots * 5 || coin < orderCost) break;
    const reply = await ctx.cgi.callNC('NCQTUnlockOrder', {});
    if (!ctx.check(reply)) break;
    const result = deepSeaReplyData(reply);
    if (!result) {
      home = await ctx.loadHome();
      break;
    }
    if (!ranchTextIsZero(result.ecode)) break;
    ctx.log(`深海解锁 #${slots + 1} 订单槽（深海金币 ${orderCost}）`);
    home = await ctx.loadHome();
    // The order count remains cached during re-entry, so stop if the new home shows no spend.
    const balance = ranchOptionalInt32(home?.coin);
    if (balance === undefined || balance >= coin) break;
  }
  return home;
}

type UpgradeOptions = Pick<FarmOptions, 'qtAutoLevelUpDeep' | 'qtAutoLevelUpNumb' | 'qtAutoLevelUpToDeep'>;

interface DeepSeaUpgrade {
  slot: number;
  index: number;
  high: number;
  extra: number;
  target: number;
  parts: Array<{ id: number; count: number }>;
}

/** 0x73fe90 finds the configured vessel by index, and each mutation uses its one-based array position. */
export function planDeepSeaUpgrade(home: Record<string, unknown>, options: UpgradeOptions): DeepSeaUpgrade | undefined {
  const index = integer(options.qtAutoLevelUpNumb);
  const target = integer(options.qtAutoLevelUpToDeep);
  if (!options.qtAutoLevelUpDeep || !Array.isArray(home.vSubmarine) || index === undefined || index <= 0 || target === undefined) return;
  const position = home.vSubmarine.findIndex((row) => integer(row?.index) === index);
  if (position < 0) return;
  const row = home.vSubmarine[position];
  const high = integer(row.high);
  const extra = integer(row.extra);
  if (integer(row.status) !== 0 || high === undefined || high >= target || extra === undefined || extra < 0) return;
  const parts = [4, 3, 2, 1].map((id) => ({ id, count: integer(home[`vt${1570 + id}`]) ?? 0 }));
  if (extra === 0 && !parts.some(({ count }) => count > 0)) return;
  return { slot: position + 1, index, high, extra, target, parts };
}

interface DeepSeaUpgradeContext {
  cgi: Pick<CgiClient, 'callNC'>;
  active: () => boolean;
  check: (reply: CgiReply) => boolean;
  log: (message: string) => void;
}

type DeepSeaUpgradeNext = 'continue' | 'refresh' | 'unconfirmed' | 'stopped';

/** 0x73ff7c spends existing points, then 0x73ff85 selects the highest available part. */
export async function upgradeDesktopDeepSea(ctx: DeepSeaUpgradeContext, plan: DeepSeaUpgrade) {
  const { slot, index, target } = plan;
  const parts = plan.parts.map((part) => ({ ...part }));
  let { high, extra } = plan;
  let stock: Record<string, unknown> | undefined;
  let depthResult = -1;
  const finish = (next: DeepSeaUpgradeNext) => ({ next, high, extra, parts, stock });
  const send = (action: 'NCQTPlusDeep' | 'NCQTLevelUpQT', fields: Record<string, number>) =>
    ctx.cgi.callNC(action, fields).catch((error) => {
      if (!(error instanceof AutomaticWorkSuspended)) throw error;
    });
  const spendDepthPoints = async (): Promise<'unconfirmed' | 'stopped' | undefined> => {
    while (extra > 0 && ctx.active()) {
      // 0x73fbac records the current depth even when the write that follows is rejected.
      depthResult = high;
      if (high >= target) break;
      const reply = await send('NCQTPlusDeep', { index: slot, type: 5 });
      if (!reply) return 'unconfirmed';
      if (!ctx.check(reply)) return 'stopped';
      const result = deepSeaReplyData(reply);
      // Stop the upgrade batch when a write reply cannot be read.
      if (!result) return 'unconfirmed';
      if (!ranchTextIsZero(result.ecode)) {
        // 0x73fcd7 spends one cached point on a definite rejection without advancing depth.
        extra--;
        continue;
      }
      stock = result;
      const nextHigh = integer(result.high);
      const nextExtra = integer(result.extra) ?? 0;
      if (nextHigh === undefined || nextHigh < high || nextExtra < 0
        || (nextHigh === high && nextExtra >= extra)) return 'unconfirmed';
      high = nextHigh;
      depthResult = high;
      extra = nextExtra;
      ctx.log(`深海潜艇 #${index} 深度提升至 ${high}`);
    }
    if (!ctx.active()) return 'stopped';
  };

  // The initial call at 0x73ff7c proceeds to part selection even if existing points reached the target.
  const issue = await spendDepthPoints();
  if (issue) return finish(issue);
  while (ctx.active()) {
    const part = parts.find(({ count }) => count > 0);
    if (!part) break;
    const reply = await send('NCQTLevelUpQT', { index: slot, num: 1, id: part.id });
    if (!reply) return finish('unconfirmed');
    if (!ctx.check(reply)) return finish('stopped');
    const result = deepSeaReplyData(reply);
    if (!result) return finish('unconfirmed');
    if (ranchTextIsZero(result.ecode)) {
      stock = result;
      extra = integer(result.extra) ?? 0;
      ctx.log(`深海潜艇 #${index} 使用零件 #${part.id}（剩余深度点 ${extra}）`);
      if (extra > 0) {
        const issue = await spendDepthPoints();
        if (issue) {
          part.count--;
          return finish(issue);
        }
        if (high >= target) break;
      }
    }
    // 0x73ffd3 reduces the local part count before selecting the next available part.
    part.count--;
  }
  if (!ctx.active()) return finish('stopped');
  return finish(depthResult > 0 ? 'refresh' : 'continue');
}

function shopOfferSelected(offer: ShopGoodConfig, options: readonly string[]): boolean {
  // 0x73ea89 sends the eight seaweed offers to the return branch without an automatic checkbox.
  if (offer.id >= 36 && offer.id <= 43) return false;
  const name = offer.name.replace(/^深海/, '');
  const category = name.split('×', 1)[0];
  return options.some((entry) => {
    const choice = String(entry).trim().replace(/^深海/, '');
    return choice === category || choice === name || choice === String(offer.id);
  });
}

/** 0x73f675 and 0x73f6aa scan from the low bit, starting at offer 1 and offer 32. */
function availableDeepSeaShopOffers(shop: Record<string, unknown>): ShopGoodConfig[] {
  const offers: ShopGoodConfig[] = [];
  for (const [flag, limit, start] of [['exShop', 'exShopLimit', 1], ['exShop2', 'exShopLimit2', 32]] as const) {
    const available = integer(shop[flag]) ?? 0;
    const exhausted = integer(shop[limit]) ?? 0;
    const eligible = available & ~exhausted;
    for (let bit = 0; bit < 32; bit++) {
      const offer = SHOP_GOODS[start + bit - 1];
      if (offer && ((eligible >>> bit) & 1)) offers.push(offer);
    }
  }
  return offers;
}

interface DeepSeaShopContext {
  cgi: Pick<CgiClient, 'callNC'>;
  balance: number;
  options: () => readonly string[];
  check: (reply: CgiReply) => boolean;
  onPurchase: (balance: number, result: Record<string, unknown>) => void;
  log: (message: string) => void;
}

export async function exchangeDesktopDeepSeaShop(ctx: DeepSeaShopContext): Promise<{ unconfirmed: boolean }> {
  let balance = ctx.balance;
  const reply = await ctx.cgi.callNC('NCQTShopHome', {});
  if (!ctx.check(reply)) return { unconfirmed: false };
  const shop = deepSeaReplyData(reply);
  if (!shop || !ranchTextIsZero(shop.ecode)) return { unconfirmed: false };
  for (const offer of availableDeepSeaShopOffers(shop)) {
    if (offer.price > balance || !shopOfferSelected(offer, ctx.options())) continue;
    const buy = await ctx.cgi.callNC('NCQTShopBuy', { id: offer.id });
    if (!ctx.check(buy)) return { unconfirmed: false };
    const result = deepSeaReplyData(buy);
    if (!result) {
      ctx.log(`深海商店兑换 #${offer.id} ${offer.name} 结果未确认`);
      return { unconfirmed: true };
    }
    if (!ranchTextIsZero(result.ecode)) continue;
    balance -= offer.price;
    ctx.onPurchase(balance, result);
    const received = Array.isArray(result.pkg) ? result.pkg.flatMap((row) => {
      const quantity = integer(row?.num);
      return typeof row?.name === 'string' && row.name.trim() && quantity !== undefined && quantity > 0
        ? [`${row.name.trim()}×${quantity}`] : [];
    }) : [];
    ctx.log(`深海商店兑换 #${offer.id} ${received.join('、') || '成功'}（深海金币 −${offer.price}）`);
  }
  return { unconfirmed: false };
}

type DispatchOptions = Pick<FarmOptions, 'qtAutoGo' | 'qtBanNumb' | 'qtBanNumbList'>;

interface DispatchShip {
  index: number;
  status: number;
  area: number;
  depth: number;
  saving: number;
}

export type DeepSeaDeparture = { index: number; areaid: number; ore: number };

const minimumAreaDepth = [0, 5, 7, 11, 17, 24, 33, 44, 57, 72, 89];

function deepSeaSkills(home: Record<string, unknown>) {
  const skills = new Map<number, { id: number; level: number }>();
  if (Array.isArray(home.skill)) {
    for (const entry of home.skill) {
      const index = integer(entry?.index);
      const id = integer(entry?.id);
      const level = integer(entry?.level);
      if (index !== undefined && id !== undefined && level !== undefined && level > 0 && !skills.has(index)) skills.set(index, { id, level });
    }
  }
  return skills;
}

function deepSeaSkillEffects(ids: unknown, skills: ReturnType<typeof deepSeaSkills>) {
  let bonus = 0;
  let saving = 0;
  for (const id of Array.isArray(ids) ? ids : []) {
    const skill = skills.get(integer(id) ?? -1);
    if (skill?.id === 3) bonus = skill.level * 2;
    if (skill?.id === 4) saving = skill.level * 4 - 2;
  }
  return { bonus, saving };
}

/** 0x76fc4f displays the position and 0x76fc72–0x76fd0b renders the cached attributes. */
export function deepSeaFleetSnapshot(home: Record<string, unknown>) {
  if (!Array.isArray(home.vSubmarine)) return [];
  const skills = deepSeaSkills(home);
  return home.vSubmarine.flatMap((row, position) => {
    const index = ranchInventoryInt32(row?.index);
    if (index <= 0) return [];
    const state = ranchOptionalInt32(row.status);
    const stamp = Number(ranchInventoryInt64(row.stamp));
    return [{ slot: position + 1, index, level: ranchInventoryInt32(row.level), high: ranchInventoryInt32(row.high),
      explorationBonus: deepSeaSkillEffects(row.skill, skills).bonus, area: ranchOptionalInt32(row.areaid),
      durability: ranchOptionalInt32(row.jg), armament: ranchOptionalInt32(row.wz), evasion: ranchOptionalInt32(row.shb), luck: ranchOptionalInt32(row.xy),
      status: state === 0 ? '待命' : state === 1 ? '探险中' : state === 2 ? '待结算' : '未知',
      readyAt: (state === 1 || state === 2) && stamp > 0 ? stamp : undefined }];
  });
}

/** 0x73a5d4 uses this series for levels 0–70 and a fixed fallback afterwards. */
export function deepSeaExperienceTarget(level: number): number {
  return level >= 0 && level <= 70 ? (level + 1) ** 2 * 100 : 999999;
}

function dispatchShips(home: Record<string, unknown>): DispatchShip[] {
  if (!Array.isArray(home.vSubmarine)) return [];
  const skills = deepSeaSkills(home);
  return home.vSubmarine.flatMap((row) => {
    const index = ranchInventoryInt32(row?.index);
    const high = ranchOptionalInt32(row?.high);
    const status = ranchOptionalInt32(row?.status);
    if (index <= 0 || high === undefined || high < 0 || status === undefined) return [];
    const { bonus, saving } = deepSeaSkillEffects(row.skill, skills);
    return [{ index, status, area: ranchInventoryInt32(row.areaid), depth: high + bonus, saving }];
  });
}

/** 0x73e0bc stores values in signed 32-bit inventory fields. */
export function deepSeaOreCount(stock: Record<string, unknown> | undefined, id: number): number {
  return ranchInventoryInt32(stock?.[`vt${id}`]);
}

/** 0x73dfac uses exchanges, with deeper ore first when their inventories are equal. */
function reachableDeepSeaOres(ores: readonly DeepSeaOreInfo[], unlocked: number, depth: number, stock: Record<string, unknown>) {
  const availableOres = ores.flatMap((ore) => ore.minDepth <= depth && ore.areas[0] <= unlocked
    ? [{ ...ore, stock: deepSeaOreCount(stock, ore.id) }] : []);
  for (let index = 0; index < availableOres.length - 1; index++) {
    for (let other = index + 1; other < availableOres.length; other++) {
      const a = availableOres[index];
      const b = availableOres[other];
      if (b.stock < a.stock || (b.stock === a.stock && b.minDepth > a.minDepth)) {
        availableOres[index] = b;
        availableOres[other] = a;
      }
    }
  }
  return availableOres;
}

export function nextDeepSeaDeparture(home: Record<string, unknown>, ores: readonly DeepSeaOreInfo[], options: DispatchOptions,
  { startRank = 0, rankLimit = Infinity, stock = home, canDepart }: {
    startRank?: number; rankLimit?: number; stock?: Record<string, unknown>; canDepart?: (index: number) => boolean;
  } = {}) {
  let needsFuel = false;
  const unlocked = ranchOptionalInt32(home.unlockArea);
  const fuel = ranchOptionalInt32(home.oil);
  if (!options.qtAutoGo || unlocked === undefined || unlocked < 1 || fuel === undefined) {
    return { needsFuel, rankCount: 0 };
  }
  const ships = dispatchShips(home);
  const idle = ships.filter(({ index, status }) => status === 0 && (!canDepart || canDepart(index)));
  const greatestDepth = Math.max(0, ...ships.map(({ depth }) => depth));
  const banned = new Set(options.qtBanNumb ? String(options.qtBanNumbList).split(/[\s/,，、]+/).map(integer) : []);
  const availableOres = reachableDeepSeaOres(ores, unlocked, greatestDepth, stock);
  const rankCount = availableOres.length;
  for (let position = startRank; position < Math.min(rankCount, rankLimit); position++) {
    const ore = availableOres[position];
    for (const area of [...ore.areas].reverse()) {
      if (area > unlocked || !minimumAreaDepth[area]) continue;
      const depthRequired = Math.max(minimumAreaDepth[area], ore.minDepth);
      let candidate: DispatchShip | undefined;
      for (const ship of idle) {
        if (!banned.has(ship.index) && ship.depth >= depthRequired && (!candidate || ship.depth < candidate.depth)) candidate = ship;
      }
      if (!candidate) continue;
      const cost = 40 + (area - 1) * 5;
      if (fuel < cost - candidate.saving) { needsFuel = true; continue; }
      const firstInArea = ships.find((ship) => ship.area === area);
      const next = availableOres[position + 1];
      const refreshAfterDeparture = !firstInArea || firstInArea.depth < ore.minDepth;
      if (refreshAfterDeparture || (next && next.stock - ore.stock > 5)) {
        const departure: DeepSeaDeparture = { index: candidate.index, areaid: area, ore: ore.id };
        return { departure, needsFuel, nextRank: position + 1, rankCount, refreshAfterDeparture };
      }
      break;
    }
  }
  return { needsFuel, rankCount };
}

function reserveDeepSeaDeparture(home: Record<string, unknown>, { index, areaid }: DeepSeaDeparture, departed: boolean) {
  return {
    ...home,
    // 0x73be9f reserves the base cost before sending, even when a saving skill made the trip affordable.
    oil: (integer(home.oil) ?? 0) - (40 + (areaid - 1) * 5),
    vSubmarine: (home.vSubmarine as Array<Record<string, unknown> | null>).map((row) => integer(row?.index) === index
      ? { ...row, areaid, ...(departed ? { status: 1, stamp: 0 } : {}) }
      : row),
  };
}

export function planDeepSeaDispatch(home: Record<string, unknown>, ores: readonly DeepSeaOreInfo[], options: DispatchOptions) {
  const departures: DeepSeaDeparture[] = [];
  let needsFuel = false;
  let rank = 0;
  let pending = home;
  for (;;) {
    const next = nextDeepSeaDeparture(pending, ores, options, { startRank: rank });
    needsFuel ||= next.needsFuel;
    if (!next.departure) break;
    rank = next.nextRank;
    departures.push(next.departure);
    pending = reserveDeepSeaDeparture(pending, next.departure, true);
  }
  return { departures, needsFuel };
}

interface DeepSeaDispatchContext {
  cgi: Pick<CgiClient, 'callNC'>;
  options: () => DispatchOptions | undefined;
  canDepart?: (index: number) => boolean;
  check: (reply: CgiReply) => boolean;
  readHome: () => Promise<Record<string, unknown> | undefined>;
  onFleet: (home: Record<string, unknown>) => void;
  onUnconfirmed: (index: number) => void;
  onStock: (stock: Record<string, unknown>) => void;
  onFuelShortage: (home: Record<string, unknown>) => void;
  log: (message: string) => void;
}

/** 0x73c9b8 reorders the ore stock on success and re-enters the homepage immediately for -11. */
export async function dispatchDesktopDeepSea(ctx: DeepSeaDispatchContext, home: Record<string, unknown>, ores: readonly DeepSeaOreInfo[]) {
  let stock = home;
  let rank = 0;
  let initialRankCount: number | undefined;
  let needsHome = false;
  const unconfirmed = new Set<number>();
  const canDepart = (index: number) => !unconfirmed.has(index) && (!ctx.canDepart || ctx.canDepart(index));
  for (;;) {
    const options = ctx.options();
    if (!options?.qtAutoGo) break;
    const next = nextDeepSeaDeparture(home, ores, options, { startRank: rank, rankLimit: initialRankCount, stock, canDepart });
    initialRankCount ??= next.rankCount;
    if (next.needsFuel) ctx.onFuelShortage(home);
    if (!next.departure) break;
    rank = next.nextRank;
    const { index, areaid } = next.departure;
    const reply = await ctx.cgi.callNC('NCQTGo', { index, areaid });
    if (!ctx.check(reply)) return { stopped: true, needsHome: false };
    // The inventory-gap branch at 0x73bf18 does not set the outer read flag.
    needsHome ||= next.refreshAfterDeparture;
    const data = deepSeaReplyData(reply);
    const result = ranchTextIsZero(data?.ecode) ? data : undefined;
    home = reserveDeepSeaDeparture(home, next.departure, Boolean(result));
    ctx.onFleet(home);
    if (result) {
      stock = result;
      ctx.onStock(stock);
      ctx.log(`深海潜艇 #${index} 出发探险（海域 ${areaid}）`);
    } else if (ranchInventoryInt64(data?.ecode) === -11n) {
      const latest = await ctx.readHome();
      if (latest) home = stock = latest;
    } else if (!data) {
      // The request handler at 0x73cb30 returns to the patrol after a reply cannot be read.
      unconfirmed.add(index);
      ctx.onUnconfirmed(index);
    }
  }
  return { stopped: false, needsHome };
}

export interface DeepSeaArrival {
  index: number;
  stamp: number;
  action: 'NCQTCallBack' | 'NCQTHarvest';
}

/** 0x73bfbb / 0x73c01c use the cached time of each boat in fleet order. */
export function timedDeepSeaArrivals(home?: Record<string, unknown>): DeepSeaArrival[] {
  if (!Array.isArray(home?.vSubmarine)) return [];
  return home.vSubmarine.flatMap((raw: unknown) => {
    const row = raw as Record<string, unknown> | null;
    const index = ranchInventoryInt32(row?.index);
    const status = ranchOptionalInt32(row?.status);
    const stamp = Number(ranchInventoryInt64(row?.stamp));
    if (index <= 0 || stamp <= 0) return [];
    if (status === 1 || status === 2) return [{ index, stamp, action: status === 1 ? 'NCQTCallBack' : 'NCQTHarvest' }];
    return [];
  });
}

export interface DeepSeaOrder {
  idx: number;
  coin: number;
  exp: number;
  status: number;
  stamp?: number;
  needs?: Array<{ id: number; num: number }>;
}

export function canCoverDeepSeaOrder(needs: NonNullable<DeepSeaOrder['needs']>, stock: Record<string, unknown>): boolean {
  return needs.every(({ id, num }) => deepSeaOreCount(stock, id) >= num);
}

export function readDeepSeaOrders(data: Record<string, unknown>): DeepSeaOrder[] | undefined {
  if (!Array.isArray(data.order)) return;
  return data.order.flatMap((raw: unknown, index) => {
    const row = raw as Record<string, unknown> | null;
    if (!row || typeof row !== 'object' || Array.isArray(row)) return [];
    const status = ranchInventoryInt32(row.status);
    const needs = Array.isArray(row.o) ? row.o.flatMap((entry) => {
      const id = ranchInventoryInt32(entry?.id);
      const num = ranchInventoryInt32(entry?.num);
      return id > 0 && num > 0 ? [{ id, num }] : [];
    }) : undefined;
    return [{ idx: index + 1, status, stamp: Number(ranchInventoryInt64(row.stamp)), coin: ranchInventoryInt32(row.addCoin),
      exp: ranchInventoryInt32(row.addExp), needs: Array.isArray(row.o) && row.o.length === needs?.length ? needs : undefined }];
  });
}

type OrderOptions = Pick<FarmOptions, 'qtAutoOrderLow' | 'qtAutoOrderMuch'>;

/** 0x73da40 examines available orders in slot order using the stock returned by the order endpoint. */
export function planDeepSeaOrders(home: Record<string, unknown>, stock: Record<string, unknown>,
  orders: readonly DeepSeaOrder[], ores: readonly DeepSeaOreInfo[], options: OrderOptions, now: number) {
  const level = ranchOptionalInt32(home.level);
  const unlocked = ranchOptionalInt32(home.unlockArea);
  const depth = Math.max(0, ...dispatchShips(home).map((ship) => ship.depth));
  const configured = integer(options.qtAutoOrderLow) ?? 2;
  const counts = new Map(ores.map(({ id }) => [id, deepSeaOreCount(stock, id)]));
  const eligible = unlocked !== undefined ? reachableDeepSeaOres(ores, unlocked, depth, stock) : [];
  // 0x73d9fc reads the two highest-stock entries from the end of the reachable list.
  const top = new Set(eligible.slice(-2).map(({ id }) => id));
  const reachable = new Set(eligible.map(({ id }) => id));
  const minimum = level !== undefined && level < 5 && unlocked !== undefined && unlocked > 1 && depth < 14
    ? 1 : Math.max(2, Math.min(configured, eligible.length - 1));
  const canRerollShortage = [...counts.values()].filter((count) => count > 10).length >= Math.max(2, configured);
  const actions: Array<{ idx: number; action: 'NCQTOrderCommit' | 'NCQTOrderRefresh' }> = [];
  let due = false;
  for (const { idx, status, stamp, needs } of orders) {
    // 0x73d338 converts the Unix value to a Delphi date before the native date comparison.
    if (status === 1 && stamp !== undefined && stamp >= 0 && stamp <= now) due = true;
    if (status !== 0 || !needs || level === undefined || unlocked === undefined || !Array.isArray(home.vSubmarine)
      || !needs.every(({ id }) => counts.has(id))) continue;
    const affordable = canCoverDeepSeaOrder(needs, stock);
    if (needs.some(({ id }) => !reachable.has(id))) actions.push({ idx, action: 'NCQTOrderRefresh' });
    else if (options.qtAutoOrderMuch && affordable && needs.some(({ id }) => top.has(id))) actions.push({ idx, action: 'NCQTOrderCommit' });
    else if (needs.length < minimum) actions.push({ idx, action: 'NCQTOrderRefresh' });
    else if (affordable) actions.push({ idx, action: 'NCQTOrderCommit' });
    else if (canRerollShortage) actions.push({ idx, action: 'NCQTOrderRefresh' });
  }
  return { actions, due };
}

// --- Absorbed native submarine automation (INV-4 single deepSea owner) ---
export interface ShipConfig {
  value: number;
  name: string;
  maxLevel: number;
  maxHigh: number;
  unlockLevel: number;
  unlockCoin: number;
}

export interface AreaConfig {
  value: number;
  name: string;
  oil: number;
  minHigh: number;
  maxHigh: number;
  items: number[];
}

export const SHIPS: ShipConfig[] = [
  { value: 1, name: '初心者号', maxLevel: 30, maxHigh: 63, unlockLevel: 1, unlockCoin: 0 },
  { value: 2, name: '探险家号', maxLevel: 35, maxHigh: 73, unlockLevel: 5, unlockCoin: 100 },
  { value: 3, name: '勇气号', maxLevel: 40, maxHigh: 83, unlockLevel: 10, unlockCoin: 800 },
  { value: 4, name: '阳光号', maxLevel: 45, maxHigh: 93, unlockLevel: 15, unlockCoin: 2700 },
  { value: 5, name: '挑战者号', maxLevel: 50, maxHigh: 103, unlockLevel: 20, unlockCoin: 6400 },
  { value: 6, name: '梦想号', maxLevel: 55, maxHigh: 113, unlockLevel: 25, unlockCoin: 12500 },
  { value: 7, name: '寻宝者号', maxLevel: 60, maxHigh: 123, unlockLevel: 30, unlockCoin: 21600 },
  { value: 8, name: '追光者号', maxLevel: 65, maxHigh: 133, unlockLevel: 35, unlockCoin: 34300 },
  { value: 9, name: '海恋号', maxLevel: 70, maxHigh: 143, unlockLevel: 40, unlockCoin: 51200 },
  { value: 10, name: '终结者号', maxLevel: 75, maxHigh: 153, unlockLevel: 45, unlockCoin: 72900 },
  { value: 11, name: '外星人号', maxLevel: 80, maxHigh: 163, unlockLevel: 50, unlockCoin: 100000 },
  { value: 12, name: '大鲨鱼号', maxLevel: 85, maxHigh: 173, unlockLevel: 55, unlockCoin: 133100 },
  { value: 13, name: '魔法球号', maxLevel: 90, maxHigh: 183, unlockLevel: 60, unlockCoin: 172800 },
  { value: 14, name: '三栖豪车', maxLevel: 95, maxHigh: 193, unlockLevel: 65, unlockCoin: 219700 },
  { value: 15, name: '土豪金号', maxLevel: 100, maxHigh: 203, unlockLevel: 70, unlockCoin: 274400 },
];

export const ORDER_UNLOCK_COIN = [0, 0, 1000, 5000, 10000, 50000, 100000, 500000, 1000000];
export const AUTO_GOODS = [1574, 1573, 1572, 1571, 1553, 1552, 1554];

export const AREAS: AreaConfig[] = [
  { value: 1, name: '1号海域(最大深度9)', oil: 40, minHigh: 5, maxHigh: 9, items: [1501, 1502, 1503, 1504, 1561, 1575] },
  { value: 2, name: '2号海域(最大深度14)', oil: 45, minHigh: 7, maxHigh: 14, items: [1503, 1504, 1505, 1506, 1562, 1575] },
  { value: 3, name: '3号海域(最大深度20)', oil: 50, minHigh: 11, maxHigh: 20, items: [1505, 1506, 1507, 1508, 1563, 1575] },
  { value: 4, name: '4号海域(最大深度28)', oil: 55, minHigh: 17, maxHigh: 28, items: [1507, 1508, 1509, 1510, 1564, 1576] },
  { value: 5, name: '5号海域(最大深度38)', oil: 60, minHigh: 24, maxHigh: 38, items: [1509, 1510, 1511, 1512, 1565, 1576] },
  { value: 6, name: '6号海域(最大深度50)', oil: 65, minHigh: 33, maxHigh: 50, items: [1511, 1512, 1513, 1514, 1566, 1576] },
  { value: 7, name: '7号海域(最大深度64)', oil: 70, minHigh: 44, maxHigh: 64, items: [1513, 1514, 1515, 1516, 1567, 1577] },
  { value: 8, name: '8号海域(最大深度80)', oil: 75, minHigh: 57, maxHigh: 80, items: [1515, 1516, 1517, 1518, 1568, 1577] },
  { value: 9, name: '9号海域(最大深度98)', oil: 80, minHigh: 72, maxHigh: 98, items: [1517, 1518, 1519, 1520, 1569, 1578] },
  { value: 10, name: '10号海域(最大深度118)', oil: 85, minHigh: 89, maxHigh: 118, items: [1519, 1520, 1521, 1522, 1578] },
];

export const ITEM_OBJ: Record<string, string> = {
  1500: '',
  1501: '大理石', 1502: '硼砂', 1503: '蓝铜矿', 1504: '黄铜矿', 1505: '赤铁矿',
  1506: '自然硫', 1507: '自然铂', 1508: '玉髓', 1509: '绿帘石', 1510: '石英',
  1511: '锆石', 1512: '黑曜石', 1513: '琥珀', 1514: '萤石', 1515: '硬玉',
  1516: '绿松石', 1517: '金绿宝石', 1518: '红宝石', 1519: '天蓝石', 1520: '蓝宝石',
  1521: '透辉石', 1522: '异极矿',
  1551: '抵御碎片', 1552: '加速碎片', 1553: '探索碎片', 1554: '节能碎片', 1555: '掠夺碎片',
  1561: '地图2碎片', 1562: '地图3碎片', 1563: '地图4碎片', 1564: '地图5碎片', 1565: '地图6碎片',
  1566: '地图7碎片', 1567: '地图8碎片', 1568: '地图9碎片', 1569: '地图10碎片',
  1570: '', 1571: '初级零件', 1572: '中级零件', 1573: '高级零件', 1574: '超级零件',
  1575: '深海红晶石', 1576: '深海蓝晶石', 1577: '深海绿晶石', 1578: '深海黄晶石',
  2471: '改装晶块', 276: '白色营养液', 274: '红色营养液', 275: '黄色营养液',
  4276: '叉枝藻', 4272: '粗枝软骨藻', 4271: '鹅掌菜', 4278: '海人草',
  4275: '海蛇草', 4277: '拟厚膜藻', 4274: '石莼', 4273: '小石花菜',
  2173: '三色精华', 2174: '七彩精华',
};

export const SKILL_CFG: Record<number, { id: number; name: string; depthBonus: (lv: number) => number; oilSave: (lv: number) => number }> = {
  1: { id: 1, name: '抵御', depthBonus: () => 0, oilSave: () => 0 },
  2: { id: 2, name: '加速', depthBonus: () => 0, oilSave: () => 0 },
  3: { id: 3, name: '探险', depthBonus: (lv) => lv * 2, oilSave: () => 0 },
  4: { id: 4, name: '节能', depthBonus: () => 0, oilSave: (lv) => lv * 4 - 2 },
  5: { id: 5, name: '掠夺', depthBonus: () => 0, oilSave: () => 0 },
};

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));
const rec = (v: unknown): Record<string, unknown> =>
  v && typeof v === 'object' ? (v as Record<string, unknown>) : {};
const num = (v: unknown, def = 0): number => {
  const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
  return Number.isFinite(n) ? n : def;
};

// The plugin uses Number for text inputs. The native options also accept integer prefixes.
function ruleNumber(value: unknown, fallback = 0): number {
  if (value === '' || value == null) return fallback;
  const n = Number(value);
  return Number.isNaN(n) ? fallback : n;
}

function less(a: unknown, b: unknown) {
  return typeof a === 'string' && typeof b === 'string' ? a < b : Number(a) < Number(b);
}

function numberOrText(value: unknown): string | number {
  return typeof value === 'string' ? value : num(value);
}

interface SkillEntry {
  index: string | number;
  id: number | string;
  level: string | number;
}

interface SubEntry {
  save?: number;
  index: string | number;
  level: string | number;
  exp: string | number;
  extra: number;
  high: number;
  status: unknown;
  stamp: number;
  areaid: number;
  jg: number;
  wz: number;
  shb: number;
  xy: number;
  skill: (string | number)[];
}

interface SharkOilState {
  shopCheck: number;
  selectedUpgrade?: { index: number; depth: number; automatic: boolean };
  pendingGoods: boolean;
  orderIncome: boolean;
  restartAt: number;
  nextCheck: number;
  startIndex: number;
  cacheUntil: number;
}
const sharkOilStates = new WeakMap<NativeModuleContext['cgi'], SharkOilState>();
const barrelStartIdxByAccount = new Map<string, number>();

export function decodeShopBitmask(value = 0, baseValue = 0, packageMask = false): ShopGoodConfig[] {
  const out: ShopGoodConfig[] = [];
  let v = packageMask ? value : Number.isFinite(value) ? Math.floor(value) : 0;
  for (let i = 1 + baseValue; v > 0; i++) {
    if (v % 2 === 1) {
      const item = SHOP_GOODS[i - 1];
      if (!item && packageMask) throw new Error(`深海商店货位 ${i} 无效`);
      if (item) out.push(item);
    }
    v = packageMask ? v >> 1 : Math.floor(v / 2);
  }
  return out;
}

function getSkillDepth(skillIds: (string | number)[], skillMap: Map<string, SkillEntry>): number {
  let depth = 0;
  for (const idx of skillIds) {
    const s = skillMap.get(String(idx));
    if (s && s.id === 3) depth += Number(s.level) * 2;
  }
  return depth;
}

function parseIntList(raw: string): number[] {
  return String(raw || '')
    .split(/[,，;；\s/|]+/)
    .map((x) => parseInt(x.trim(), 10))
    .filter((n) => Number.isFinite(n) && n > 0);
}

export interface SubmarineRunResult {
  ok: boolean;
  authExpired?: boolean;
  nextWakeAt?: number;
  actions: number;
  summary: string;
}

function nextHalfDay(now: number) {
  return (Math.floor((now + 28800) / 43200) + 1) * 43200 - 28800;
}

class SubmarineRequestError extends Error {
  constructor(message: string, readonly authExpired: boolean) { super(message); }
}

export function resetSubmarineSession(cgi: NativeModuleContext['cgi']) { sharkOilStates.delete(cgi); }

export function isSharkSubmarineEnabled(value: unknown) { return ruleNumber(value, 1) === 1; }

export function withDeepSeaWorkLock<T>(accountKey: string, fn: () => Promise<T>): Promise<T> {
  return withAccountKeyedLock('deepsea', accountKey, fn);
}

function nativeDeepSeaRestartAt(account: string, loadedAt: number): number {
  const hourMs = 3600_000;
  const timestamp = Buffer.alloc(8);
  timestamp.writeBigInt64LE(BigInt(Math.trunc(loadedAt)));
  const digest = createHash('md5').update(account).update('\0deepsea\0').update(timestamp).digest();
  const jitter = Number(digest.readBigUInt64LE() % BigInt(hourMs));
  return loadedAt + 6 * hourMs + jitter;
}

export async function runSharkSubmarine(ctx: NativeModuleContext, rule: Record<string, unknown>): Promise<SubmarineRunResult> {
  return withDeepSeaWorkLock(ctx.uId || ctx.qq || 'default', () => runSharkSubmarineUnlocked(ctx, rule));
}

async function runSharkSubmarineUnlocked(ctx: NativeModuleContext, rule: Record<string, unknown>): Promise<SubmarineRunResult> {
  if (!isSharkSubmarineEnabled(rule.mainSwitch)) {
    return { ok: true, actions: 0, summary: '潜艇主开关已关闭' };
  }
  let oilState = sharkOilStates.get(ctx.cgi);
  const loadedAt = Date.now();
  if (!oilState || loadedAt >= oilState.restartAt) {
    const cached = oilState ?? ctx.submarineOilCache?.load();
    oilState = { nextCheck: 0, shopCheck: 0, pendingGoods: false, orderIncome: false,
      startIndex: cached?.startIndex ?? 0, cacheUntil: cached?.cacheUntil ?? 0,
      restartAt: nativeDeepSeaRestartAt(ctx.qq || ctx.uId, loadedAt) };
    sharkOilStates.set(ctx.cgi, oilState);
  }
  let attempts = 0;
  const request: NativeModuleContext['cgi']['callShark'] = async (...args) => {
    attempts++;
    const reply = await ctx.cgi.callShark(...args);
    const body = rec(reply.data);
    const { ecode = 1 } = body;
    if (reply.authExpired || ecode) {
      if (reply.authExpired) ctx.onAuthExpired(reply.message);
      throw new SubmarineRequestError(String(body.direction || reply.message || '潜艇请求失败'), Boolean(reply.authExpired));
    }
    // Shared native actions expect a numeric success code after the plugin's truthiness check.
    return ecode === 0 ? reply : { ...reply, data: { ...body, ecode: 0 } };
  };
  try {
    return await runRound(ctx, request, { state: oilState, rule });
  } catch (error) {
    if (error instanceof AutomaticWorkSuspended) throw error;
    const failed = error instanceof SubmarineRequestError;
    return { ok: false, actions: attempts, authExpired: failed && error.authExpired, summary: String(error instanceof Error ? error.message : error),
      nextWakeAt: Math.min(Date.now() + (failed ? 10000 : 30000), oilState.restartAt) };
  }
}

function remainingVoyageTime(seconds: number): string {
  const total = Math.max(0, Math.floor(seconds));
  const hours = Math.floor(total / 3600);
  const minutes = Math.floor(total % 3600 / 60);
  return (hours ? `${hours}小时` : '') + (hours || minutes ? `${minutes}分` : '') + `${total % 60}秒`;
}

/** 面板数据查询（供深海探险原生态视图渲染） */
export async function fetchSubmarineSnapshot(ctx: NativeModuleContext): Promise<{
  exploration?: [string,string,string,string][];
  explorationErrorRow?: string;
  ok: boolean;
  authExpired?: boolean;
  message?: string;
  metrics: NativeMetric[];
  rows: NativeRow[];
}> {
  const r = await ctx.cgi.callShark('nc', 'query', { act: 2110001, uin: ctx.qq });
  if (r.authExpired) {
    ctx.onAuthExpired(r.message);
    return { ok: false, authExpired: true, message: '授权已过期', metrics: [], rows: [] };
  }
  const d = rec(r.data);
  const { ecode = 1, direction = '获取深海探险面板信息失败' } = d;
  if (ecode) {
    ctx.log('farm', String(r.data == null ? r.message || direction : direction));
    const message = '获取深海探险面板信息失败!';
    return { ok: false, message, explorationErrorRow: message, metrics: [], rows: [] };
  }
  const level = num(d.level, 1);
  const coin = num(d.coin);
  const oil = num(d.oil);
  const unlockArea = num(d.unlockArea, 1);
  const freeWrench = num(d.vt1579);
  const paidWrench = num(d.vt1580);
  const rawSkills = Array.isArray(d.skill) ? d.skill.map((x) => rec(x)) : [];
  const subs = (Array.isArray(d.vSubmarine) ? d.vSubmarine : []).map((x) => rec(x));
  // The adapter catches a projection error before refresh() and returns its empty tables.
  const invalidSkills = (d.skill !== undefined && !Array.isArray(d.skill))
    || rawSkills.some(skill => !Object.hasOwn(SKILL_CFG,String(skill.id)));
  const invalidShips = (d.vSubmarine !== undefined && !Array.isArray(d.vSubmarine))
    || subs.some(ship => !SHIPS[Number(ship.index)-1] || !Array.isArray(ship.skill));
  if (invalidSkills || invalidShips) {
    ctx.log('farm', invalidSkills ? '潜艇面板技能配置无法读取' : '潜艇面板船只配置无法读取');
    return {ok:true, exploration:[], metrics:[], rows:[]};
  }
  const skillMap = new Map(rawSkills.map(skill => [String(skill.index), skill]));
  const now = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  const vip = ctx.farmVipLevel?.() ?? 0;
  const rows: NativeRow[] = subs.map((s) => {
    const idx = typeof s.index === 'string' ? s.index : Number(s.index);
    const shipCfg = SHIPS[Number(idx) - 1];
    const sSkills = Array.isArray(s.skill) ? s.skill : [];
    let skDepth = s.save ?? 0;
    const state = s.status === 2 ? `海域${s.areaid}返回` : s.status === 1 ? `探险海域${s.areaid}` : '空闲中';
    const remaining = (s.status === 1 || s.status === 2) && s.stamp ? remainingVoyageTime(Number(s.stamp) - now) : '--';
    const slots = sSkills.map(index => {
      const skill = skillMap.get(String(index));
      if (!skill) return '空';
      // The panel overwrites the displayed bonus at each exploration slot.
      if (skill.id === 3) skDepth = Number(skill.level ?? 0) * 2;
      return `${SKILL_CFG[num(skill.id)]?.name ?? '技能'}${skill.level || ''}`;
    });
    return {
      id: `sub-${idx}`,
      shipName: shipCfg?.name ?? '未知',
      voyage: {
        index: idx, level: `lv.${s.level}/${shipCfg?.maxLevel ?? 0}(${s.exp}/${Number(s.level) ** 2 * 100})`,
        status: state, remaining,
        info: `深${s.high}${Number(skDepth) > 0 ? '+' + String(skDepth) : ''}|固${s.jg}|武${s.wz}|闪${s.shb}|幸${s.xy}`,
        skills: slots.join('|'),
      },
      installLabel: `${idx}号[${shipCfg?.name ?? '未知'}] ${s.status === 1 ? '探险中' : s.status === 2 ? '返航中' : '空闲'} (槽: ${slots.join(' | ')})`,
      name: `#${idx} ${shipCfg?.name || '潜艇'}`,
      col1: `Lv.${num(s.level)}/${shipCfg?.maxLevel || 0} (${num(s.exp)}/${num(s.level) ** 2 * 100}) · 深${num(s.high)}${Number(skDepth) > 0 ? `+${skDepth}` : ''}`,
      col2: `技能: ${slots.join('|') || '无'} · 固${num(s.jg)}/武${num(s.wz)}/闪${num(s.shb)}/幸${num(s.xy)}`,
      status: `${state} · ${remaining}`,
    };
  });
  for (const entry of rawSkills) {
    if (!entry.id) continue;
    const skillType = Number(entry.id);
    const rawLevel = entry.level || 0;
    const level = Number(rawLevel);
    const fragKey = typeof entry.id === 'string' ? 'vt1550' + entry.id : `vt${1550 + skillType}`;
    const frag = d[fragKey] || 0;
    const need = level * 50;
    const name = SKILL_CFG[skillType].name;
    const effects = ['', `抵御${(level * 0.5).toFixed(1)}%`, `加速${rawLevel}%`, `潜水深度+${level * 2}`, `省油${level * 4 - 2}`, `掠夺${rawLevel}%`];
    rows.push({
      id: `skill-${entry.index}`, name: `#${entry.index} ${name} Lv.${rawLevel}`,
      col1: effects[skillType], col2: `碎片 ${frag}/${level >= 10 ? '已满级' : need}`,
      status: subs.some(s => Array.isArray(s.skill) && s.skill.includes(entry.index)) ? '深海潜艇' : '仓库',
      action: { label: '升级', actionId: 'skill_levelup', disabled: !(level < 10 && Number(frag) >= need), payload: { skillindex: entry.index, name, level: rawLevel } },
    });
  }
  for (let sid = 1; sid <= 5; sid++) {
    const count = d[`vt${1550 + sid}`] || 0;
    rows.push({ id: `frag-${sid}`, name: ITEM_OBJ[1550 + sid], col1: String(count), col2: '每100片合成一个技能', status: '仓库',
      action: { label: '合成', actionId: 'skill_compose', disabled: !(Number(count) >= 100), payload: { sid, name: ITEM_OBJ[1550 + sid] } } });
  }
  const nextLevel = typeof d.level === 'string' ? d.level + '1' : Number(d.level) + 1;
  return {
    ok: true,
    exploration: [
      ['探险等级', String(d.level ?? ''), '探险经验', `${d.exp}/${(Number(nextLevel) * 10) ** 2}`],
      ['探险金币', String(d.coin ?? ''), 'vip等级', String(vip)],
      ['探险海域', `1~${d.unlockArea}`, '油量', `${d.oil}/${150 + Number(d.level) * 10 + vip * 5}`],
      ['免费扳手', String(d.vt1579 ?? ''), '付费扳手', String(d.vt1580 ?? '')],
    ],
    metrics: [
      { label: '探险等级 / 海域', value: `Lv.${level} · 1~${unlockArea}号` },
      { label: '深海金币', value: coin.toLocaleString(), tone: 'orange' },
      { label: '探险经验 / VIP', value: `${num(d.exp)}/${((level + 1) * 10) ** 2} · VIP ${vip}` },
      { label: '当前油量', value: `${oil}/${150 + level * 10 + vip * 5} 升`, tone: 'green' },
      { label: '免费 / 付费扳手', value: `${freeWrench} / ${paidWrench}`, tone: 'accent' },
    ],
    rows,
  };
}

/** 手动技能操作（升级/安装/合成） */
export async function runSubmarineSkillOp(
  ctx: NativeModuleContext,
  action: 'levelup' | 'install' | 'compose',
  payload: Record<string, unknown>,
): Promise<SubmarineRunResult> {
  return withDeepSeaWorkLock(ctx.uId || ctx.qq || 'default', () => runSubmarineSkillOpUnlocked(ctx, action, payload));
}

async function runSubmarineSkillOpUnlocked(
  ctx: NativeModuleContext,
  action: 'levelup' | 'install' | 'compose',
  payload: Record<string, unknown>,
): Promise<SubmarineRunResult> {
  if (!['levelup', 'install', 'compose'].includes(action)) return { ok: false, actions: 0, summary: '未知技能操作' };
  const valid = (v: unknown, max = Number.MAX_SAFE_INTEGER) => Number.isSafeInteger(Number(v)) && Number(v) >= 1 && Number(v) <= max;
  if (action === 'compose' ? !valid(payload.sid, 5) : !valid(payload.skillindex) ||
    (action === 'install' && (!valid(payload.shipIndex, 15) || !valid(payload.bit, 3)))) {
    return { ok: false, actions: 0, summary: '请选择有效的技能、潜艇和槽位' };
  }
  const { name = '技能' } = payload;
  let params: Record<string, string | number>;
  let success: string;
  let failure: string;
  if (action === 'install') {
    const index = numberOrText(payload.shipIndex);
    const bit = numberOrText(payload.bit);
    const { shipName = '潜艇' } = payload;
    params = { act: 2110005, cmd: 'up', skillindex: numberOrText(payload.skillindex), bit, index };
    success = `[${name}]已安装到${index}号潜艇[${shipName}]槽${bit}!`;
    failure = `安装技能[${name}]到${index}号潜艇失败`;
  } else if (action === 'levelup') {
    params = { act: 2110006, cmd: 'levelup', skillindex: numberOrText(payload.skillindex) };
    success = `技能[${name}]升级成功!`;
    failure = `升级技能[${name}]失败`;
  } else {
    params = { act: 2110006, cmd: 'compose', id: numberOrText(payload.sid) };
    success = `技能[${name}]合成成功!`;
    failure = `合成技能[${name}]失败`;
  }
  const reply = await ctx.cgi.callShark('nc', 'exchange', params);
  if (reply.authExpired) {
    ctx.onAuthExpired(reply.message);
    return { ok: false, authExpired: true, actions: 1, summary: '授权已过期' };
  }
  if (!reply.data) return { ok: false, actions: 1, summary: reply.message || failure };
  const { ecode = 1, direction = failure } = rec(reply.data);
  return { ok: !ecode, actions: 1, summary: ecode ? String(direction || '操作失败') : success };
}

/** 完整执行一轮深海潜艇自动化（1:1 还原 潜艇自动化[柠檬]@1.0.8） */
export function runSubmarineAutoRound(ctx: NativeModuleContext) {
  return withDeepSeaWorkLock(ctx.uId || ctx.qq || 'default', () => runRound(ctx, ctx.cgi.callShark.bind(ctx.cgi)));
}

async function runRound(ctx: NativeModuleContext, request: NativeModuleContext['cgi']['callShark'],
  plugin?: { state: SharkOilState; rule: Record<string, unknown> }): Promise<SubmarineRunResult> {
  const sharkOil = plugin?.state;
  const rule = plugin?.rule;
  const f = ctx.farm;
  const acctKey = ctx.uId || ctx.qq;
  let actions = 0;
  const notes: string[] = [];

  const farmTime = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  const started = farmTime();
  let wake = nextHalfDay(started);
  const observeStamp = (stamp: unknown) => {
    if (sharkOil) wake = Math.min(wake, Number(stamp));
    else if (typeof stamp === 'number' && Number.isFinite(stamp)) wake = Math.min(wake, stamp);
  };

  const runMode = rule ? rule.runMode : num(f.qtRunMode, 2);
  const auto = runMode === 1;
  const list = (value: unknown): unknown[] => Array.isArray(value) ? value : [];
  const wrenchTypes = list(rule?.oilSwitch);
  const useFreeWrench = auto || (rule ? wrenchTypes.includes(1) : f.qtUseFreeWrench);
  const usePaidWrench = auto || (rule ? wrenchTypes.includes(2) : f.qtUsePaidWrench);
  const keepPaidWrench = auto ? 0 : rule ? ruleNumber(rule.keepPaidWrench) : Math.max(0, num(f.qtKeepPaidWrench));
  const oresLength = auto ? 1 : rule ? rule.oresLength : num(f.qtOresLength, f.qtAutoOrder ? 1 : 0);
  const orderMinCoin = rule ? ruleNumber(rule.orderMinCoin) : Math.max(0, num(f.qtOrderMinCoin));
  const orderMinExp = rule ? ruleNumber(rule.orderMinExp) : Math.max(0, num(f.qtOrderMinExp));
  const orderMinOre = rule ? ruleNumber(rule.orderMinOre, 1) : Math.max(1, num(f.qtOrderMinOre, f.qtAutoOrderLow || 1));
  const autoUnlockShip = auto || (rule ? rule.autoUnlockShip : f.qtAutoUnlockQt);
  const autoUnlockOrder = auto || (rule ? rule.autoUnlockOrder : f.qtAutoUnlockOrder);
  const keepCoin = auto ? 10000 : rule ? ruleNumber(rule.keepCoin, 10000) : Math.max(0, num(f.qtKeepCoin, 10000));
  const autoResetShip = auto || (rule ? rule.autoResetShip : f.qtAutoResetShip);
  const autoSkill = auto || (rule ? rule.autoSkill : f.qtAutoSkill);
  const autoInstallSkill = auto || (rule ? rule.autoInstallSkill : f.qtAutoInstallSkill);
  const autoUnlockArea = auto ? 1 : rule ? rule.autoUnlockArea : num(f.qtAutoUnlockArea);
  const userGoodsIds = rule ? list(rule.goodsIdArr) : parseIntList(f.qtGoodsIds);
  const goodsIds = auto ? [...AUTO_GOODS, ...userGoodsIds] : userGoodsIds;
  const minShipDepth = rule ? ruleNumber(rule.minShipDepth) : Math.max(0, num(f.qtMinShipDepth));
  const autoSelectShip = auto || (rule ? Number(rule.autoSelectShip) === 1 : f.qtAutoSelectShip);
  const autoAreaType = auto ? 1 : rule ? Number(rule.autoSelectArea) || 0 : num(f.qtAutoSelectArea);
  const shipIdArr = rule ? list(rule.shipIdArr) : parseIntList(f.qtShipIds);
  const areaIdArr = rule ? list(rule.areaIdArr).map(Number) : parseIntList(f.qtAreaIds);
  let upgradeShipId = auto ? -1 : rule ? Number(rule.upgradeShipId || 0) : num(f.qtUpgradeShipId);
  let targetDepth = auto ? 0 : rule ? ruleNumber(rule.depth) : num(f.qtUpgradeDepth);
  let autoUpgrade = false;

  const rememberUpgrade = !auto && (rule ? rule.upgradeShipId === -1 : upgradeShipId === -1);
  if (rememberUpgrade && sharkOil?.selectedUpgrade) {
    upgradeShipId = sharkOil.selectedUpgrade.index;
    targetDepth = sharkOil.selectedUpgrade.depth;
    autoUpgrade = sharkOil.selectedUpgrade.automatic;
  }

  const autoGoodsSet = new Set(AUTO_GOODS);

  // 1. 订单提交与刷新
  if (rule ? oresLength : Number(oresLength) > 0) {
    const rOrd = await request('nc', 'exchange', { act: 2110008, cmd: 'index' });
    actions++;
    if (rOrd.authExpired) {
      ctx.onAuthExpired(rOrd.message);
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    let ores = rec(rOrd.data);
    if (num(ores.ecode, 1) !== 0) return { ok: false, actions, summary: String(ores.direction || '订单查询失败') };
    await sleep(1000);
    if (sharkOil && !Array.isArray(ores.order)) throw new Error('深海订单列表无效');
    const orders = Array.isArray(ores.order) ? ores.order : [];
    let submitted = 0;
    let refreshed = 0;
    for (let idx = 0; idx < orders.length; idx++) {
      if (sharkOil && orders[idx] == null) throw new Error(`深海${idx + 1}号订单无效`);
      const od = rec(orders[idx]);
      if (od.status) continue;
      if (sharkOil && (!Array.isArray(od.o) || od.o.some(item => item == null))) {
        throw new Error(`深海${idx + 1}号订单的材料清单无效`);
      }
      const items = Array.isArray(od.o) ? od.o.map((x) => rec(x)) : [];
      let enough = true;
      for (const it of items) {
        const stock = ores[`vt${it.id}`];
        const short = sharkOil ? less(stock, it.num) : Number(stock) < Number(it.num);
        if (short) {
          enough = false;
          break;
        }
      }
      let pass = enough;
      if (oresLength === 2) {
        if ((sharkOil ? Number(od.addCoin) : num(od.addCoin)) < orderMinCoin) pass = false;
        if ((sharkOil ? Number(od.addExp) : num(od.addExp)) < orderMinExp) pass = false;
        if (items.length < orderMinOre) pass = false;
      }
      const cmd = pass ? 'draw' : 'ref';
      const rOp = await request('nc', 'exchange', { act: 2110008, cmd, id: idx + 1 });
      actions++;
      if (rOp.authExpired) {
        ctx.onAuthExpired(rOp.message);
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      }
      if (num(rec(rOp.data).ecode, 1) !== 0) return { ok: false, actions, summary: String(rec(rOp.data).direction || '订单操作失败') };
      ores = rec(rOp.data);
      if (sharkOil) sharkOil.orderIncome = true;
      if (pass) submitted++;
      else refreshed++;
      await sleep(2000);
    }
    if (submitted || refreshed) notes.push(`订单交${submitted}/刷${refreshed}`);
  }

  // 2. 拉取深海探险全量信息
  const rMain = await request('nc', 'query', { act: 2110001, uin: ctx.qq });
  actions++;
  if (rMain.authExpired) {
    ctx.onAuthExpired(rMain.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  let result = rec(rMain.data);
  if (num(result.ecode, 1) !== 0) {
    return { ok: false, actions, summary: String(result.direction || rMain.message || '获取深海信息失败') };
  }

  const now = sharkOil ? started : farmTime();
  const level = num(result.level, 1);
  let coin = num(result.coin);
  let oil = num(result.oil);
  let unlockArea = num(result.unlockArea, 1);
  let drums = Array.isArray(result.vOil) ? result.vOil.map((x) => num(x)) : [0, 0, 0, 0, 0];
  const orders = Array.isArray(result.order) ? [...result.order] : [];
  const readNumber = sharkOil ? numberOrText : num;
  const skills: SkillEntry[] = (Array.isArray(result.skill) ? result.skill : [])
    .map((x) => rec(x))
    .map((e) => ({ index: readNumber(e.index), id: readNumber(e.id), level: readNumber(e.level) }));
  const skillMap = new Map(skills.map(skill => [String(skill.index), skill]));

  const submarines: SubEntry[] = (Array.isArray(result.vSubmarine) ? result.vSubmarine : [])
    .map((x) => rec(x))
    .map((s) => ({
      index: readNumber(s.index),
      level: sharkOil ? readNumber(s.level) : num(s.level, 1),
      exp: readNumber(s.exp),
      extra: sharkOil ? Number(s.extra ?? 0) : num(s.extra),
      high: num(s.high, 5),
      status: sharkOil ? s.status : num(s.status),
      stamp: sharkOil ? Number(s.stamp) : num(s.stamp),
      areaid: num(s.areaid),
      jg: num(s.jg),
      wz: num(s.wz),
      shb: num(s.shb),
      xy: num(s.xy),
      save: num(s.save),
      skill: Array.isArray(s.skill) ? s.skill.map(k => readNumber(k)) : [],
    }));

  // 3. 自动重置潜艇（属性有加偏 >5 且有改装晶块 vt2471）
  if (autoResetShip) {
    let resets = 0;
    for (const s of submarines) {
      if (s.jg > 5 || s.wz > 5 || s.shb > 5 || s.xy > 5) {
        if (num(result.vt2471) < 1) continue;
        const r = await request('nc', 'exchange', { act: 2110015, index: s.index });
        actions++;
        if (r.authExpired) {
          ctx.onAuthExpired(r.message);
          return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        }
        if (num(rec(r.data).ecode, 1) === 0) {
          result = rec(r.data);
          resets++;
        }
        await sleep(sharkOil ? 2000 : 300);
      }
    }
    if (resets > 0) notes.push(`重置潜艇×${resets}`);
  }

  // 4. 自动装卸技能（卸 1抵御/5掠夺/低级同类，装最高级 3探险/4节能/2加速）
  if (autoInstallSkill) {
    const bestSkill: Record<string, SkillEntry | null> = { 2: null, 3: null, 4: null };
    for (const e of skills) {
      if (!(e.id in bestSkill)) continue;
      const cur = bestSkill[e.id];
      if (!cur || less(cur.level, e.level)) bestSkill[e.id] = e;
    }
    let changed = 0;
    for (const s of submarines) {
      if (s.status) continue;
      for (let bit = 1; bit <= 3; bit++) {
        const skIdx = s.skill[bit - 1] || 0;
        if (!skIdx) continue;
        const sk = skillMap.get(String(skIdx));
        const better = sk ? bestSkill[sk.id] : null;
        const canSwap = Boolean(sk && better && less(sk.level || 0, better.level || 0));
        if (sk && (sk.id === 1 || sk.id === 5 || canSwap)) {
          const r = await request('nc', 'exchange', {
            act: 2110005,
            cmd: 'down',
            skillindex: skIdx,
            bit,
            index: s.index,
          });
          actions++;
          if (r.authExpired) {
            ctx.onAuthExpired(r.message);
            return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          }
          if (num(rec(r.data).ecode, 1) === 0) {
            result = rec(r.data);
            s.skill[bit - 1] = 0;
            changed++;
          }
          await sleep(sharkOil ? 2000 : 250);
        }
      }
      for (const sid of [3, 4, 2]) {
        const target = bestSkill[sid];
        if (!target) continue;
        const installed = s.skill.some(idx => skillMap.get(String(idx))?.id === sid);
        if (installed) continue;
        const emptyBit = s.skill.findIndex((v) => !v) + 1;
        if (emptyBit === 0) continue;
        const r = await request('nc', 'exchange', {
          act: 2110005,
          cmd: 'up',
          skillindex: target.index,
          bit: emptyBit,
          index: s.index,
        });
        actions++;
        if (r.authExpired) {
          ctx.onAuthExpired(r.message);
          return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        }
        if (num(rec(r.data).ecode, 1) === 0) {
          result = rec(r.data);
          s.skill[emptyBit - 1] = target.index;
          changed++;
        }
        await sleep(sharkOil ? 2000 : 250);
      }
    }
    if (changed > 0) notes.push(`技能装卸×${changed}`);
  }

  // 5. 商店购买（位掩码解码 exShop/exShop2）
  const shopDue = goodsIds.length > 0 && (!sharkOil || now >= sharkOil.shopCheck || (sharkOil.pendingGoods && sharkOil.orderIncome));
  if (shopDue) {
    const rShop = await request('nc', 'query', { act: 2110010 });
    actions++;
    if (rShop.authExpired) {
      ctx.onAuthExpired(rShop.message);
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    const ds = rec(rShop.data);
    if (num(ds.ecode, 1) === 0) {
      const mask = sharkOil ? Number : num;
      const shopItems = decodeShopBitmask(mask(ds.exShop) - mask(ds.exShopLimit), 0, !!plugin).concat(
        decodeShopBitmask(mask(ds.exShop2) - mask(ds.exShopLimit2), 31, !!plugin),
      );
      let bought = 0;
      let unaffordable = false;
      if (sharkOil) await sleep(2000);
      const buyOne = async (g: ShopGoodConfig): Promise<boolean> => {
        if (coin < g.price) {
          unaffordable = true;
          if (sharkOil) { sharkOil.pendingGoods = true; sharkOil.orderIncome = false; }
          return false;
        }
        const rBuy = await request('nc', 'exchange', { act: 2110012, id: g.id });
        actions++;
        if (rBuy.authExpired) {
          ctx.onAuthExpired(rBuy.message);
          return false;
        }
        if (num(rec(rBuy.data).ecode, 1) === 0) {
          coin -= g.price;
          result = rec(rBuy.data);
          bought++;
          await sleep(sharkOil ? 2000 : 250);
          return true;
        }
        return false;
      };
      if (runMode === 1) {
        for (const gid of AUTO_GOODS) {
          const offers = shopItems.filter(item => item.goodsId === gid);
          if (!sharkOil) offers.reverse();
          for (const g of offers) {
            if (!await buyOne(g) && sharkOil) break;
          }
        }
        for (const g of shopItems) {
          if (goodsIds.includes(g.goodsId) && !autoGoodsSet.has(g.goodsId)) await buyOne(g);
        }
      } else {
        for (const g of shopItems) {
          if (goodsIds.includes(g.goodsId)) await buyOne(g);
        }
      }
      if (sharkOil && !unaffordable) {
        sharkOil.pendingGoods = false;
        sharkOil.orderIncome = true;
      }
      if (bought > 0) notes.push(`商店购×${bought}`);
    }
  }

  // 6. 潜艇零件升级与深度加点
  if ((!sharkOil || shopDue) && (auto || (rememberUpgrade && upgradeShipId === -1))) {
    const start = submarines.length >= 6 ? 6 : 1;
    const end = submarines.length >= 6 ? submarines.length : Math.min(submarines.length, 5);
    const cap = submarines.length >= 6 ? 118 : 0;
    let bestIndex = 0;
    let bestDepth = -1;
    let bestExp: SubEntry['exp'] = -1;
    for (let i = start; i <= end; i++) {
      const s = submarines[i - 1];
      if (!s) continue;
      const td = s.high + getSkillDepth(s.skill, skillMap);
      if (cap && td >= cap) continue;
      const exp = s.exp || 0;
      if (td > bestDepth || (td === bestDepth && (less(bestExp, exp) || (exp === bestExp && i > bestIndex)))) {
        bestDepth = td;
        bestExp = exp;
        bestIndex = i;
      }
    }
    if (bestIndex > 0) {
      upgradeShipId = bestIndex;
      targetDepth = cap ? 118 : 0;
      autoUpgrade = cap === 0;
    } else {
      upgradeShipId = 0;
    }
    if (rememberUpgrade && sharkOil) sharkOil.selectedUpgrade = { index: upgradeShipId, depth: targetDepth, automatic: autoUpgrade };
  }

  const validDepth = sharkOil ? /^[0-9]+$/.test(String(targetDepth)) : Number.isInteger(targetDepth) && targetDepth >= 0;
  if (sharkOil && shopDue && upgradeShipId && upgradeShipId <= submarines.length && !validDepth) {
    ctx.log('farm', '探险深度填入有误, 请输入纯数字!');
  }
  if (sharkOil && shopDue && validDepth && upgradeShipId && upgradeShipId <= submarines.length && !submarines[upgradeShipId - 1]) {
    throw new Error('升级潜艇编号无效');
  }
  if ((!sharkOil || shopDue) && validDepth && upgradeShipId > 0 && upgradeShipId <= submarines.length) {
    const s = submarines[upgradeShipId - 1];
    const requestIndex = rule && !auto && typeof rule.upgradeShipId === 'string' ? rule.upgradeShipId : upgradeShipId;
    const shipCfg = SHIPS[upgradeShipId - 1];
    const skDepth = getSkillDepth(s.skill, skillMap);
    const targetSelfDepth = autoUpgrade ? Infinity : Math.max(0, targetDepth - skDepth);
    const targetLevel = autoUpgrade ? shipCfg.maxLevel - 1 : Math.ceil((targetSelfDepth - s.high - s.extra) / 2);
    // The cap check adds the wire value before converting the sum to a number.
    const levelAtTarget = typeof s.level === 'string' ? Number(s.level + targetLevel) : s.level + targetLevel;
    if (targetLevel >= 0 && (autoUpgrade || levelAtTarget <= shipCfg.maxLevel)) {
      let upSteps = 0;
      const partCount = (value: unknown) => sharkOil ? Number(value ?? 0) : num(value);
      while (Number(s.level) <= targetLevel && (sharkOil || upSteps < 20)) {
        const total = Number(s.level) ** 2 * 100 - Number(s.exp);
        const vt1571 = partCount(result.vt1571);
        const vt1572 = partCount(result.vt1572);
        const vt1573 = partCount(result.vt1573);
        const vt1574 = partCount(result.vt1574);
        const availableExp = vt1571 * 10 + vt1572 * 50 + vt1573 * 100 + vt1574 * 500;
        if (!Number.isFinite(total) || !(availableExp >= total)) break;
        let partId = 0;
        let partNum = 0;
        if (vt1574 && total >= 500) {
          partId = 4;
          partNum = Math.min(vt1574, Math.floor(total / 500), 100);
        } else if (vt1573 && total >= 100) {
          partId = 3;
          partNum = Math.min(vt1573, Math.floor(total / 100), 100);
        } else if (vt1572 && total >= 50) {
          partId = 2;
          partNum = Math.min(vt1572, Math.floor(total / 50), 100);
        } else if (vt1571 && total >= 10) {
          partId = 1;
          partNum = Math.min(vt1571, Math.floor(total / 10), 100);
        } else {
          if (sharkOil) {
            const summary = `计算使用零件数量异常: 超级零件${vt1574}, 高级零件${vt1573}, 中级零件${vt1572}, 普通零件${vt1571}!`;
            return { ok: false, actions, summary, nextWakeAt: Date.now() };
          }
          break;
        }

        const rUp = await request('nc', 'exchange', {
          act: 2110003,
          id: partId,
          num: partNum,
          index: requestIndex,
        });
        actions++;
        if (rUp.authExpired) {
          ctx.onAuthExpired(rUp.message);
          return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        }
        const du = rec(rUp.data);
        if (num(du.ecode, 1) !== 0) break;
        // The plugin replaces the upgrade state with this receipt, including missing fields.
        s.exp = sharkOil ? Number(du.exp) : num(du.exp, Number(s.exp));
        s.extra = sharkOil ? Number(du.extra) : num(du.extra, s.extra);
        s.level = sharkOil ? Number(du.level) : num(du.level, Number(s.level));
        result = du;
        upSteps++;
        await sleep(sharkOil ? 2000 : 250);
      }
      let extraUsed = 0;
      while (s.extra > 0 && s.high < targetSelfDepth && (sharkOil || extraUsed < 30)) {
        const rExt = await request('nc', 'exchange', {
          act: 2110014,
          index: requestIndex,
          type: 5,
        });
        actions++;
        if (rExt.authExpired) {
          ctx.onAuthExpired(rExt.message);
          return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        }
        if (num(rec(rExt.data).ecode, 1) !== 0) break;
        s.high++;
        s.extra--;
        result = rec(rExt.data);
        extraUsed++;
        await sleep(sharkOil ? 2000 : 200);
      }
      if (upSteps || extraUsed) notes.push(`${shipCfg.name}升${upSteps}/深+${extraUsed}`);
    } else if (sharkOil && targetLevel >= 0) {
      ctx.log('farm', `无法提提升潜艇${shipCfg.name}到深度${targetDepth}!${shipCfg.name}当前等级lv.${s.level}(${shipCfg.maxLevel}), 深度${s.high}!`);
    }
  }

  if (sharkOil && shopDue) sharkOil.shopCheck = nextHalfDay(farmTime());

  // 7. 自动解锁潜艇 (1..15)
  if (autoUnlockShip) {
    let unlocked = 0;
    while (submarines.length < 15) {
      const next = submarines.length + 1;
      const cfg = SHIPS[next - 1];
      if (level < cfg.unlockLevel || coin - cfg.unlockCoin < keepCoin) break;
      const r = await request('nc', 'exchange', { act: 2110002 });
      actions++;
      if (r.authExpired) {
        ctx.onAuthExpired(r.message);
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      }
      if (num(rec(r.data).ecode, 1) !== 0) break;
      coin -= cfg.unlockCoin;
      result = rec(r.data);
      submarines.push({
        index: next, level: 1, exp: 0, extra: 0, high: 5, status: 0, stamp: 0, areaid: 0,
        jg: 0, wz: 0, shb: 0, xy: 0, skill: [],
      });
      unlocked++;
      await sleep(sharkOil ? 2000 : 250);
    }
    if (unlocked > 0) notes.push(`解锁潜艇+${unlocked}`);
  }

  // 8. 自动解锁订单 (1..8)
  if (autoUnlockOrder) {
    let unlockedOrd = 0;
    while (orders.length < 8) {
      const next = orders.length + 1;
      const needCoin = ORDER_UNLOCK_COIN[next] || 0;
      if (level < (next - 1) * 5 || coin - needCoin < keepCoin) break;
      const r = await request('nc', 'exchange', { act: 2110008, cmd: 'unlock' });
      actions++;
      if (r.authExpired) {
        ctx.onAuthExpired(r.message);
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      }
      if (num(rec(r.data).ecode, 1) !== 0) break;
      coin -= needCoin;
      result = rec(r.data);
      orders.push({ status: 0 });
      unlockedOrd++;
      await sleep(sharkOil ? 2000 : 250);
    }
    if (unlockedOrd > 0) notes.push(`解锁订单+${unlockedOrd}`);
  }

  // 9. 自动合成与升级技能 (sid 1..5)
  if (autoSkill) {
    const bestBySid = new Map<string, SkillEntry>();
    for (const e of skills) {
      if (!e.id) continue;
      const cur = bestBySid.get(String(e.id));
      if (!cur || less(cur.level, e.level) || (e.level === cur.level && less(e.index, cur.index))) {
        bestBySid.set(String(e.id), e);
      }
    }
    let skOps = 0;
    for (let sid = 1; sid <= 5; sid++) {
      const vtKey = `vt${1550 + sid}`;
      const best = bestBySid.get(String(sid));
      if (!best) {
        if ((sharkOil ? Number(result[vtKey] || 0) : num(result[vtKey])) >= 100) {
          const r = await request('nc', 'exchange', { act: 2110006, cmd: 'compose', id: sid });
          actions++;
          if (r.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          if (num(rec(r.data).ecode, 1) === 0) {
            result = rec(r.data);
            skOps++;
          }
          await sleep(sharkOil ? 2000 : 250);
        }
      } else if (Number(best.level) < 10) {
        const need = Number(best.level) * 50;
        if ((sharkOil ? Number(result[vtKey] || 0) : num(result[vtKey])) >= need) {
          const r = await request('nc', 'exchange', {
            act: 2110006,
            cmd: 'levelup',
            skillindex: best.index,
          });
          actions++;
          if (r.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          if (num(rec(r.data).ecode, 1) === 0) {
            result = rec(r.data);
            skOps++;
          }
          await sleep(sharkOil ? 2000 : 250);
        }
      }
    }
    if (skOps > 0) notes.push(`技能合升×${skOps}`);
  }

  // 10. 自动解锁海域 (2..10)
  if (rule ? autoUnlockArea : Number(autoUnlockArea) > 0) {
    let unlockedAreas = 0;
    while (unlockArea < 10) {
      const nextArea = unlockArea + 1;
      const vtKey = `vt${1560 + nextArea - 1}`;
      const areaCfg = AREAS[nextArea - 1];
      if (num(result[vtKey]) < 10) break;
      const depths = submarines.map((s) => s.high + getSkillDepth(s.skill, skillMap));
      const minAllDepth = depths.length ? Math.min(...depths) : 0;
      if (autoUnlockArea === 1 && minAllDepth < areaCfg.minHigh) break;
      if (autoUnlockArea === 2 && minAllDepth < areaCfg.maxHigh) break;
      const r = await request('nc', 'exchange', { act: 2110013 });
      actions++;
      if (r.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      if (num(rec(r.data).ecode, 1) !== 0) break;
      result = rec(r.data);
      unlockArea = nextArea;
      unlockedAreas++;
      await sleep(sharkOil ? 2000 : 250);
    }
    if (unlockedAreas > 0) notes.push(`解锁海域+${unlockedAreas}`);
  }

  // 11. 智能五油桶领油（扳手 vt1579 免费 / vt1580 付费）
  const freeW = num(result.vt1579);
  const paidW = num(result.vt1580);
  let wrench = (useFreeWrench ? freeW : 0) + (usePaidWrench && paidW > keepPaidWrench ? paidW - keepPaidWrench : 0);
  const oilDue = !sharkOil || now >= sharkOil.nextCheck;
  if (oilDue && wrench > 0) {
    const maxOil = 150 + level * 10 + (ctx.farmVipLevel?.() ?? 0) * 5;
    const avgOil = Math.floor(maxOil / 3.5);
    let startIndex = sharkOil
      ? (farmTime() < sharkOil.cacheUntil ? sharkOil.startIndex : 0)
      : barrelStartIdxByAccount.get(acctKey) || 0;
    if (!startIndex) {
      const found = drums.findIndex((v) => v >= avgOil);
      startIndex = found !== -1 ? found + 1 : 1;
    }
    let gainedOil = 0;
    const maxDraws = sharkOil ? wrench : Math.min(wrench, 30);
    for (let k = 0; k < maxDraws; k++) {
      if (drums.some((v) => v > 0)) {
        const rRef = await request('nc', 'exchange', { act: 2110007, cmd: 'ref' });
        actions++;
        if (rRef.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        if (num(rec(rRef.data).ecode, 1) !== 0) {
          if (sharkOil) return { ok: false, actions, summary: '刷新油桶失败' };
          break;
        }
        drums = [0, 0, 0, 0, 0];
        await sleep(sharkOil ? 2000 : 250);
      }
      const rDraw = await request('nc', 'exchange', { act: 2110007, cmd: 'draw', id: startIndex });
      actions++;
      if (rDraw.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      const dd = rec(rDraw.data);
      if (num(dd.ecode, 1) !== 0) {
        if (sharkOil) return { ok: false, actions, summary: '打开油桶失败' };
        break;
      }
      const add = num(dd.add);
      oil += add;
      gainedOil += add;
      drums[startIndex - 1] = add;
      if (avgOil > add) startIndex = (startIndex % 5) + 1;
      await sleep(sharkOil ? 2000 : 250);
    }
    const nextIdx = drums.findIndex((v) => v >= avgOil);
    if (sharkOil) {
      sharkOil.startIndex = Math.max(0, nextIdx);
      const end = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
      sharkOil.cacheUntil = nextIdx < 0 ? 0 : (Math.floor((end + 28800) / 86400) + 1) * 86400 - 28800 + 7200;
      ctx.submarineOilCache?.save(sharkOil.startIndex, sharkOil.cacheUntil);
    } else if (nextIdx !== -1) barrelStartIdxByAccount.set(acctKey, nextIdx + 1);
    else barrelStartIdxByAccount.delete(acctKey);
    if (gainedOil > 0) notes.push(`领油+${gainedOil}L`);
  }

  if (sharkOil && oilDue) {
    const end = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
    sharkOil.nextCheck = (Math.floor((end + 28800) / 43200) + 1) * 43200 - 28800;
  }

  // 12. 返航 / 结算 / 派遣潜艇
  let activeShipIds: unknown[];
  if (autoSelectShip || runMode === 1) {
    activeShipIds = submarines
      .filter((s) => (runMode === 1 ? s.high >= 7 : s.high + getSkillDepth(s.skill, skillMap) >= minShipDepth))
      .map((s) => s.index);
    if (activeShipIds.length === 0 && submarines.length > 0) {
      const s1 = submarines.find((s) => s.index === 1);
      if (s1 && !s1.status) activeShipIds = [1];
    }
  } else {
    activeShipIds = shipIdArr.filter((id) => Number(id) > 0 && Number(id) <= submarines.length);
  }

  const readySubs: Array<{ index: SubEntry['index']; name: string; high: number; save: number }> = [];
  let saveMax = 0;
  let returned = 0;
  let claimed = 0;
  for (const s of (sharkOil && !activeShipIds.length ? [] : [...submarines].reverse())) {
    const cfg = SHIPS[Number(s.index) - 1];
    const name = cfg?.name || `潜艇#${s.index}`;
    if (!(s.stamp <= now)) { observeStamp(s.stamp); continue; }
    if (s.status === 1) {
      const rEnd = await request('nc', 'exchange', { act: 2110009, cmd: 'end', index: s.index });
      actions++;
      if (rEnd.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      if (num(rec(rEnd.data).ecode, 1) === 0) {
        result = rec(rEnd.data);
        observeStamp(result.stamp);
        returned++;
      }
      await sleep(sharkOil ? 2000 : 250);
      continue;
    }
    if (s.status === 2) {
      const rDraw = await request('nc', 'exchange', { act: 2110009, cmd: 'draw', index: s.index });
      actions++;
      if (rDraw.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      const draw = rec(rDraw.data);
      if (num(draw.ecode, 1) === 0) {
        const { pkg = [] } = draw;
        if (sharkOil) {
          if (!Array.isArray(pkg) || pkg.some(item => item == null)) {
            throw new Error(`${name}返航奖励清单无效`);
          }
          const rewards = pkg.map(entry => {
            const item = rec(entry);
            return `${ITEM_OBJ[String(item.id)]}×${item.num}`;
          });
          ctx.log('farm', `收获${name}获得: ${rewards.join(', ')}!`);
        } else if (Array.isArray(pkg)) {
          for (const item of pkg) {
            const key = `vt${num(item.id)}`;
            result[key] = num(result[key]) + num(item.num);
          }
        }
        // The claim reply contains the inventory snapshot used for the next dispatch.
        result = draw;
        claimed++;
      }
      await sleep(sharkOil ? 2000 : 250);
    }
    if (activeShipIds.includes(s.index)) {
      let effHigh = s.high;
      let save = s.save ?? 0;
      for (const skIdx of s.skill) {
        const sk = skillMap.get(String(skIdx));
        if (!sk) continue;
        if (sk.id === 3) effHigh += Number(sk.level) * 2;
        else if (sk.id === 4) {
          save = Number(sk.level) * 4 - 2;
          saveMax = Math.max(saveMax, save);
        }
      }
      readySubs.push({ index: s.index, name, high: effHigh, save });
    }
  }
  if (sharkOil) readySubs.reverse();
  if (returned) notes.push(`返航×${returned}`);
  if (claimed) notes.push(`结算×${claimed}`);

  const unlockAreaIds =
    autoAreaType >= 1 && autoAreaType <= 3
      ? Array.from({ length: unlockArea }, (_, i) => i + 1)
      : areaIdArr.filter((id) => id > 0 && id <= unlockArea);

  if (readySubs.length > 0 && unlockAreaIds.length > 0) {
    const minOil = AREAS[Math.min(...unlockAreaIds) - 1].oil;
    if (saveMax + oil >= minOil) {
      const areas = unlockAreaIds.map((id) => {
        const cfg = AREAS[id - 1];
        const ares = cfg.items.slice(0, 4).map(id => sharkOil ? result[`vt${id}`] : num(result[`vt${id}`]))
          .sort((a, b) => Number(a) - Number(b));
        return { ...cfg, ares };
      });
      if (autoAreaType === 3) {
        areas.sort((a, b) => {
          for (let i = 0; i < 4; i++) {
            if (less(a.ares[i], b.ares[i])) return -1;
            if (less(b.ares[i], a.ares[i])) return 1;
          }
          return b.value - a.value;
        });
      } else {
        areas.sort((a, b) => b.value - a.value);
      }

      let dispatched = 0;
      for (const sub of readySubs) {
        for (const area of areas) {
          if (sub.high < area.minHigh) continue;
          if (autoAreaType === 2 && sub.high < area.maxHigh) continue;
          if (oil + sub.save < area.oil) continue;
          const rGo = await request('nc', 'exchange', {
            act: 2110009,
            cmd: 'go',
            index: sub.index,
            areaid: area.value,
          });
          actions++;
          if (rGo.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          if (num(rec(rGo.data).ecode, 1) === 0) {
            oil -= area.oil - sub.save;
            observeStamp(rec(rGo.data).stamp);
            dispatched++;
            await sleep(sharkOil ? 2000 : 250);
            break;
          }
        }
      }
      if (dispatched > 0) notes.push(`派遣×${dispatched}`);
    }
  }

  for (const order of orders) {
    if (sharkOil && order == null) throw new Error('深海首页含空订单');
    observeStamp(rec(order).stamp);
  }
  ctx.noteAction('潜艇自动化');
  const summary = `Lv.${level} · 金币${coin} · 油${oil}L · ${notes.length ? notes.join(' · ') : '已巡检'}`;
  ctx.log('farm', `[潜艇自动化] ${summary}`);
  const end = farmTime();
  // The 6.2.7 host never resolves a timer with a NaN deadline. Its independent reload still runs.
  const businessWakeAt = Number.isNaN(wake) ? Infinity : Date.now() + Math.max(wake + 10 - end, 60) * 1000;
  return { ok: true, actions, summary, ...(sharkOil && { nextWakeAt: Math.min(businessWakeAt, sharkOil.restartAt) }) };
}
