import { AutomaticWorkSuspended, isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import type { FarmOptions } from '../../config.js';
import type { DeepSeaOreInfo } from '../../qq/gamedata.js';
import { SHOP_GOODS, type ShopGoodConfig } from '../../qq/deepSeaShopCatalog.js';
import { experienceInteger as integer } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchOptionalInt32, ranchTextIsZero } from './ranchInventoryFields.js';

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
      if (ranchTextIsZero(result?.ecode)) {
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
    if (!ranchTextIsZero(result?.ecode)) break;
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
      // The 0x73fd0a handler exits the point loop without reaching the local decrement.
      if (!result) break;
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
    if (result && ranchTextIsZero(result.ecode)) {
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

export async function exchangeDesktopDeepSeaShop(ctx: DeepSeaShopContext): Promise<void> {
  let balance = ctx.balance;
  const reply = await ctx.cgi.callNC('NCQTShopHome', {});
  if (!ctx.check(reply)) return;
  const shop = deepSeaReplyData(reply);
  if (!shop || !ranchTextIsZero(shop.ecode)) return;
  for (const offer of availableDeepSeaShopOffers(shop)) {
    if (offer.price > balance || !shopOfferSelected(offer, ctx.options())) continue;
    const buy = await ctx.cgi.callNC('NCQTShopBuy', { id: offer.id });
    if (!ctx.check(buy)) return;
    const result = deepSeaReplyData(buy);
    if (!result) {
      ctx.log(`深海商店兑换 #${offer.id} ${offer.name} 结果未确认`);
      continue;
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
