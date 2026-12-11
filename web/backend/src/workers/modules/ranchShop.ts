import { ranchInventoryInt32, ranchInventoryInt64, ranchNonnegativeInt32, ranchOptionalInt32, ranchOptionalInt64, ranchRosterName } from './ranchInventoryFields.js';
import { shopBookLabel } from './shopBookLabel.js';
import { ranchExperienceLevel } from '../experience.js';
import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import type { GameData } from '../../qq/gamedata.js';
import { ranchSpeciesCatalog } from '../../qq/ranchSpeciesCatalog.js';
import { ranchBookStars, readRanchHarvestHistory } from './ranchAtlas.js';
import { ranchHourlyRates, type RanchCatalogAvailability } from './ranchHourlyRates.js';
import { ranchProductRecoveryMessage } from './ranchProducts.js';
import { buyShopDecor, buyShopDecorOffers, type DecorPurchaseContext } from './shopDecor.js';

export type RanchShopPurchase =
  | { kind: 'animal'; id: number; count: number; maxUnitPrice?: number }
  | { kind: 'decor'; ids: number[]; occurrences?: number[]; maxPrice?: number };

export interface RanchShopPurchaseResult {
  ok: boolean;
  purchased: number;
  message: string;
  authExpired?: boolean;
}

export interface RanchShopAnimalRow {
  id: number;
  name: string;
  house: 'wo' | 'pe';
  level: number;
  purchaseType: number;
  goldPrice?: number;
  yellow: boolean;
  price: number;
  sellPrice: number | null;
  moneyPerHour: number | null;
  expPerHour: number | null;
  series: string | null;
  bookStars: number | null;
  bookLabel: string;
}

export interface RanchShopDecorRow {
  id: number;
  occurrence: number;
  receiptName?: string;
  name: string;
  price: number;
  experience: number | null;
  pricePerExperience: number | null;
  validTime: number;
  active: boolean | null;
}

function record(value: unknown): Record<string, unknown> | undefined {
  return value && typeof value === 'object' && !Array.isArray(value) ? value as Record<string, unknown> : undefined;
}

function integer(value: unknown): number | undefined {
  if (typeof value !== 'number' && (typeof value !== 'string' || !/^-?\d+$/.test(value))) return undefined;
  const number = Number(value);
  return Number.isSafeInteger(number) ? number : undefined;
}

/** 0x6A5330 and 0x6A5385 load these fields before the shop reads account level and Yellow Diamond status. */
export function ranchShopAccount(data: unknown): { level?: number; yellow?: boolean } {
  const user = record(record(data)?.user);
  return {
    // 0x69E650 advances a level at 100 × level × (level + 1) cumulative experience.
    level: user ? ranchExperienceLevel(ranchInventoryInt32(user.exp)) : undefined,
    yellow: user?.yellowstatus === undefined ? undefined : ranchInventoryInt64(user.yellowstatus) !== 0n,
  };
}

export function parseRanchShopPurchase(data: unknown): RanchShopPurchase | undefined {
  const body = record(data);
  if (!body) return undefined;
  const { kind, id, count, maxUnitPrice, ids, maxPrice, cId, num, itemId } = body;
  if (kind === 'animal' && typeof id === 'number' && Number.isSafeInteger(id) && id > 0 &&
      typeof count === 'number' && Number.isSafeInteger(count) && count >= 1 && count <= 99 &&
      typeof maxUnitPrice === 'number' && Number.isSafeInteger(maxUnitPrice) && maxUnitPrice >= 0) {
    return { kind, id, count, maxUnitPrice };
  }
  if (kind === 'decor' && Array.isArray(ids) && ids.length > 0 && ids.every((id) => Number.isSafeInteger(id) && id > 0) &&
      typeof maxPrice === 'number' && Number.isSafeInteger(maxPrice) && maxPrice > 0) {
    const occurrences = body.occurrences;
    if (occurrences === undefined) return { kind, ids, maxPrice };
    if (Array.isArray(occurrences) && occurrences.length === ids.length &&
        occurrences.every(n => Number.isSafeInteger(n) && n >= 0)) return { kind, ids, occurrences, maxPrice };
    return;
  }
  if (kind !== undefined) return undefined;
  if (itemId !== undefined && cId === undefined) {
    const id = integer(itemId);
    if (id !== undefined && id > 0) return { kind: 'decor', ids: [id] };
  }
  if (cId !== undefined && itemId === undefined) {
    const id = integer(cId);
    const count = num === undefined ? 1 : integer(num);
    if (id !== undefined && id > 0 && count !== undefined && count >= 1 && count <= 99) return { kind: 'animal', id, count };
  }
  return undefined;
}

function reason(reply: CgiReply, fallback: string): string {
  const data = record(reply.data);
  const text = data?.direction ?? data?.errorContent ?? data?.msg;
  return typeof text === 'string' && text ? text : reply.message === 'ok' ? fallback : reply.message || fallback;
}

export type RanchStockOffer = RanchShopAnimalRow & { goldPrice: number; couponPrice: number; goldDiamond?: boolean };

/** Join 0x69804C's GetAnimals response to XML before applying the two shop filters at 0x694A5C and 0x694F28. */
export function ranchShopAnimalRows(
  gamedata: Pick<GameData, 'animals' | 'animalSeriesName'>,
  data: unknown,
  level: number,
  yellow: boolean,
  availability: number | RanchCatalogAvailability,
  history?: unknown,
  includeGoldHouses = false,
): RanchStockOffer[] | undefined {
  if (!Array.isArray(data)) return undefined;
  const catalog = new Map<number, Record<string, unknown>>();
  const yellowRequired = new Set<number>();
  for (const entry of data) {
    const row = record(entry);
    const id = ranchInventoryInt32(row?.cId);
    if (!row || id <= 0) continue;
    catalog.set(id, row);
    if (ranchInventoryInt64(row.isvip) === 1n) yellowRequired.add(id);
  }
  const harvests: Map<number, number | null> | undefined = history instanceof Map ? history : readRanchHarvestHistory(history, true);
  const savedRates = typeof availability !== 'number' && 'get' in availability ? availability : undefined;
  const species = ranchSpeciesCatalog(gamedata.animals);
  return species.ordered.flatMap((animal) => {
    if (species.quoteRow.get(animal.id) !== animal) return [];
    const row = catalog.get(animal.id);
    const house = animal.goldDiamond ? includeGoldHouses && animal.house : animal.shopHouse;
    const type = animal.purchaseType;
    const minimum = savedRates?.get(animal.id)?.level ?? animal.level;
    const onSale = typeof availability === 'number'
      ? !animal.purchaseDeadline || animal.purchaseDeadline >= availability : availability.has(animal.id);
    if (!row || !house || !type || minimum === undefined || minimum > level || !onSale) return [];
    const vipOnly = yellowRequired.has(animal.id) || savedRates?.get(animal.id)?.yellow === true;
    const price = ranchNonnegativeInt32(row.price);
    const goldPrice = row.goldprice == null ? 0 : ranchNonnegativeInt32(row.goldprice);
    if ((vipOnly && !yellow) || price === undefined || goldPrice === undefined) return [];
    const count = species.historyRow.get(animal.id) === animal ? harvests?.get(animal.id) : undefined;
    const harvestCount = count == null ? (count === undefined && harvests ? 0 : null) : Math.max(0, count);
    const series = animal.seriesId ? gamedata.animalSeriesName(animal.seriesId) ?? null : null;
    const bookStars = harvestCount === null ? null : ranchBookStars(harvestCount, true);
    return [{
      id: animal.id,
      name: animal.name,
      house,
      level: minimum,
      purchaseType: type,
      yellow: vipOnly,
      price,
      ...(animal.goldDiamond ? { goldDiamond: true } : {}),
      goldPrice,
      couponPrice: animal.couponPrice ?? 0,
      sellPrice: ranchInventoryInt32(row.productprice),
      ...(savedRates?.get(animal.id) ?? ranchHourlyRates(animal, row)),
      series, bookStars,
      bookLabel: shopBookLabel(animal.seriesId, series, harvestCount, bookStars),
    }];
  });
}

/** 0x6A9FD8 and 0x6AA348 both use top-level arrays; the ranch expiration key is itemValidTime. */
export function ranchShopDecorRows(catalog: unknown, owned: unknown, now: number): RanchShopDecorRow[] | undefined {
  if (!Array.isArray(catalog)) return undefined;
  const expirations = new Map<number, number | null>();
  if (Array.isArray(owned)) {
    for (const entry of owned) {
      const row = record(entry);
      const id = ranchInventoryInt32(row?.itemId);
      const validTime = ranchOptionalInt32(row?.itemValidTime);
      if (id && id > 0) expirations.set(id, validTime === undefined ? null : Math.max(0, validTime));
    }
  }
  const rows: RanchShopDecorRow[] = [];
  const decorGroups = new Map<number, { count: number; firstName: string }>();
  for (const entry of catalog) {
    const row = record(entry);
    const id = ranchInventoryInt32(row?.itemId);
    const price = ranchInventoryInt32(row?.price);
    const experience = ranchInventoryInt32(row?.exp);
    const name = ranchRosterName(row?.itemName);
    if (id < 1) continue;
    const group = decorGroups.get(id) ?? { count: 0, firstName: name };
    const occurrence = group.count++;
    decorGroups.set(id, group);
    if (!price) continue;
    const expiration = occurrence === 0 ? expirations.get(id) : 0;
    const validTime = expiration ?? 0;
    rows.push({
      id, occurrence, name, ...(name !== group.firstName && { receiptName: group.firstName }), price, experience, validTime,
      pricePerExperience: experience !== 0 ? price / experience : null,
      active: Array.isArray(owned) && expiration !== null ? validTime > now : null,
    });
  }
  return rows;
}

export interface RanchCubRecovery {
  balance: () => { coins?: bigint | number; gold?: bigint | number };
  recover: (reason: string) => void;
}

export function ranchCubBalances(pasture: Record<string, unknown> | null) {
  const raw = record(pasture?.user)?.money ?? pasture?.['user.money'] ?? pasture?.money;
  return { coins: ranchOptionalInt64(raw), gold: pasture ? ranchInventoryInt64(pasture.goldDiamond) : undefined };
}

/** 0x6a0e04 is shared by the shop and the automatic house stocking paths. */
export async function orderRanchCubs(cgi: Pick<CgiClient, 'buyAnimal'>,
  row: Pick<RanchShopAnimalRow, 'id' | 'purchaseType'> & { price?: number; goldPrice?: number }, count: number,
  active: () => boolean, recovery?: RanchCubRecovery) {
  const purchase = (number: number, beforeAmendedReceipt?: (reply: CgiReply) => void) =>
    cgi.buyAnimal(row.id, number, row.purchaseType, beforeAmendedReceipt);
  const returned = (reply: CgiReply) => {
    const data = record(reply.data);
    const code = ranchOptionalInt64(data?.errorCode);
    const ecode = ranchOptionalInt64(data?.ecode);
    return reply.ranchWriteReturned !== false && !reply.authExpired && !reply.notFriend && !reply.banUntil
      && !reply.freqCooldownUntil && !reply.ranchProductRecovery && (reply.httpStatus ?? 200) === 200
      && data?.errorContent !== '请重新登录' && code !== -10004n && code !== -11015n && ecode !== -10004n;
  };
  let requested = count;
  let reply = await purchase(requested);
  const firstError = ranchOptionalInt64(record(reply.data)?.errorCode);
  if (firstError === undefined || firstError >= 0n || !returned(reply) || !active()) return { requested, reply };
  if (count > 1) {
    requested = 1;
    reply = await purchase(requested, (amended) => {
      if (!returned(amended) || !active() || !recovery) return;
      const { coins, gold } = recovery.balance();
      if (row.purchaseType === 1 && coins !== undefined && row.price !== undefined && coins < row.price) recovery.recover('购买牧场幼崽金币不足');
      if (row.purchaseType === 2 && gold !== undefined && row.goldPrice !== undefined && gold < row.goldPrice) recovery.recover('购买牧场幼崽金钻不足');
    });
    if (!returned(reply) || !active()) return { requested, reply };
  }
  // The native text check follows the unit-price check and uses the last receipt.
  const keyword = reply.raw?.match(/金币|等级|不足/)?.[0];
  if (keyword) recovery?.recover(`牧场幼崽购买回包含“${keyword}”`);
  return { requested, reply };
}

export async function buyRanchShopAnimal(
  cgi: Pick<CgiClient, 'buyAnimal'>, row: RanchShopAnimalRow, count: number, maxUnitPrice = row.price,
  sameSession = () => true, recovery?: RanchCubRecovery,
): Promise<RanchShopPurchaseResult> {
  if (!Number.isSafeInteger(count) || count < 1 || count > 99) return { ok: false, purchased: 0, message: '购买数量必须在 1 到 99 之间' };
  if (!Number.isSafeInteger(maxUnitPrice) || row.price > maxUnitPrice) return { ok: false, purchased: 0, message: '幼崽价格已变化，请刷新后重新确认' };
  if (!sameSession()) return { ok: false, purchased: 0, message: '账号会话已变化' };
  const { requested, reply } = await orderRanchCubs(cgi, row, count, sameSession, recovery);
  if (!sameSession()) return { ok: false, purchased: 0, message: '账号会话已变化' };
  const purchased = ranchPurchasedCubs(reply, requested);
  if (purchased === undefined) {
    const message = reply.authExpired ? reply.message : reason(reply, '幼崽购买结果未确认，请刷新背包');
    const recoveryMessage = ranchProductRecoveryMessage(reply);
    return { ok: false, purchased: 0, message: recoveryMessage ? `${message}，${recoveryMessage}` : message, authExpired: reply.authExpired };
  }
  return { ok: purchased === count, purchased, message: purchased === count ? `已购买 ${row.name} × ${purchased}` : `已确认购入 ${purchased}/${count} 只${row.name}` };
}

export function ranchPurchasedCubs(reply: CgiReply, requested: number): number | undefined {
  const data = record(reply.data);
  const errorCode = ranchOptionalInt64(data?.errorCode);
  const purchased = ranchNonnegativeInt32(data?.num);
  if ((reply.ranchWriteReturned ?? reply.ok) && errorCode !== undefined && errorCode >= 0n && purchased !== undefined && purchased <= requested) return purchased;
}

export function ranchDecorReceipt(reply: CgiReply): { exp: number; money: number } | undefined {
  if (reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil ||
      (reply.httpStatus ?? 200) >= 400 || isRetryableError(reply.data)) return;
  const data = record(reply.data);
  if (ranchInventoryInt64(data?.code) !== 1n) return;
  return { exp: ranchInventoryInt32(data?.addExp), money: ranchInventoryInt32(data?.money) };
}

export async function buyRanchShopDecor(
  cgi: Pick<CgiClient, 'callMCOnce'>, rows: readonly RanchShopDecorRow[], ids: readonly number[], maxPrice?: number,
  context: DecorPurchaseContext & { onReceipt?: (message: string) => void } = {}, occurrences?: readonly number[],
): Promise<RanchShopPurchaseResult> {
  // 0x6a9e1f–0x6a9e3e uses ecode for success, while code controls the receipt log at 0x6e35c4.
  const purchase = async (itemId: number) => {
    const reply = await cgi.callMCOnce('MCBuyItem', { yellow: 0, skinBool: 0, itemId, msgBool: 0 });
    const receipt = ranchDecorReceipt(reply);
    if (receipt && context.onReceipt && context.active?.() !== false) {
      const first = rows.find(row => row.id === itemId);
      context.onReceipt(`购买装饰 [${first?.receiptName ?? first?.name ?? ''}] 经验+${receipt.exp} 金币${receipt.money}`);
    }
    return reply;
  };
  const changed = { ok: false, purchased: 0, message: '装饰目录已变化，请刷新后重新确认' };
  if (!occurrences) {
    const selected = new Set(ids);
    const seen = new Set<number>();
    for (const row of rows) {
      if (!selected.has(row.id)) continue;
      if (seen.has(row.id) || row.price <= 0) return changed;
      seen.add(row.id);
    }
    return buyShopDecor('牧场', rows, ids, maxPrice, purchase, context);
  }
  const available = new Map(rows.map(row => [`${row.id}/${row.occurrence}`, row]));
  const offers: RanchShopDecorRow[] = [];
  for (const [index, id] of ids.entries()) {
    const key = `${id}/${occurrences[index]}`;
    const row = available.get(key);
    if (!row || row.price <= 0) return changed;
    available.delete(key);
    if (row.active === false) offers.push(row);
  }
  return buyShopDecorOffers('牧场', offers, maxPrice, purchase, context);
}
