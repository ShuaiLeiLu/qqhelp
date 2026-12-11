import { shopBookLabel } from './shopBookLabel.js';
import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import { desktopDescendingLevels, type CropInfo, type FishInfo, type GameData } from '../../qq/gamedata.js';
import { seedMixBookStars } from './seedMix.js';
import { buyShopDecor, buyShopDecorOffers, type DecorPurchaseContext } from './shopDecor.js';
import { ranchInventoryInt64, ranchOptionalInt64, ranchRosterName } from './ranchInventoryFields.js';

export type FarmShopCurrency = 'coins' | 'coupons';

export interface FarmShopPurchaseResult {
  ok: boolean;
  message: string;
  purchased: number;
  authExpired?: boolean;
  fishUnlock?: FishUnlockQuote;
}

interface FishUnlockQuote { coins: number; crystals: string }

export type FarmShopPurchase =
  | { kind: 'seed' | 'fish'; id: number; count: number; maxUnitPrice: number; currency: FarmShopCurrency; confirmedUnlock?: FishUnlockQuote }
  | { kind: 'decor'; ids: number[]; maxPrice: number; occurrences?: number[] };

export interface FarmShopSeedRow {
  catalogName: string;
  id: number;
  ordinal: number;
  name: string;
  land: number;
  level: number;
  price: number;
  currency: FarmShopCurrency;
  seasons: number;
  score: number;
  order: boolean;
  work: boolean;
  pastureFood: boolean;
  series: string | null;
  bookStars: number | null;
  bookLabel: string;
}

export interface FarmShopFishRow {
  id: number;
  ordinal: number;
  name: string;
  level: number;
  poolLevel: number;
  price: number;
  currency: FarmShopCurrency;
  score: number;
  capacity: number;
  moneyPerHour: number | null;
  expPerHour: number | null;
  unlock?: FishUnlockQuote;
  replacement?: { id: number; name: string; price: number; unlock?: FishUnlockQuote };
}

export interface FarmShopDecorRow {
  occurrence: number;
  id: number;
  name: string;
  price: number;
  experience: number;
  score: number;
  pricePerExperience: number;
  validTime: number;
  active: boolean | null;
}

function object(value: unknown): Record<string, unknown> | undefined {
  return value && typeof value === 'object' && !Array.isArray(value) ? value as Record<string, unknown> : undefined;
}

function int(value: unknown): number | undefined {
  if (typeof value !== 'number' && (typeof value !== 'string' || !/^-?\d+$/.test(value))) return undefined;
  const result = Number(value);
  return Number.isSafeInteger(result) ? result : undefined;
}

function message(reply: CgiReply, fallback: string): string {
  const data = object(reply.data);
  const value = data?.direction ?? data?.errorContent ?? data?.msg;
  return typeof value === 'string' && value ? value : reply.message === 'ok' ? fallback : reply.message || fallback;
}

/** 0x70272f searches the BuyFish response for 锁定 before calling Unlock. */
export function fishPurchaseLocked(reply: CgiReply): boolean {
  if (reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil) return false;
  if (reply.httpStatus !== undefined && reply.httpStatus !== 200) return false;
  if (isRetryableError(reply.data) || ranchInventoryInt64(object(reply.data)?.code) === -10000n) return false;
  return typeof reply.raw === 'string' && reply.raw.includes('锁定');
}

export function fishCoinReceipt(data: Record<string, unknown>): string {
  return `购买鱼苗 [${ranchRosterName(data.name)}]×${ranchRosterName(data.num)}  金币${ranchRosterName(data.money)}`;
}

export function fishCouponReceipt(name: string, count: number, coupon: unknown): string {
  return `在【点券商店】购买鱼苗 [${name}]×${count} 点券${ranchRosterName(coupon)}`;
}

export function fishUnlockReceipt(name: string, money: unknown): string {
  return `解锁鱼苗 [${name}] 成功  金币${ranchRosterName(money)}`;
}

/** The desktop reads a decoded fish receipt's signed Int64 code, defaulting a missing field to zero. */
export function settledFishWriteCode(reply: CgiReply): bigint | undefined {
  if (reply.httpStatus !== undefined && reply.httpStatus !== 200) return;
  const data = object(reply.data);
  if (!data) return;
  const code = ranchInventoryInt64(data.code);
  if (code === -10000n || (code === 1n && !reply.ok) || isRetryableError(reply.data)
    || reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil) return;
  return code;
}

function purchaseFailureIncludes(reply: CgiReply, text: string): boolean {
  if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil) return false;
  const data = object(reply.data);
  return [reply.raw, data?.direction, data?.errorContent, data?.msg, reply.message]
    .some((value) => typeof value === 'string' && value.includes(text));
}

// 0x70282b, 0x70b0b3 and 0x702aa3 enter farm recovery for these replies.
const purchaseBlocks = {
  BuyFish: ['金币不足', '购买鱼苗金币不足'],
  NCBuyDQ: ['没有足够的', '购买鱼苗点券不足'],
  Unlock: ['无法解锁', '鱼苗解锁失败'],
} as const;

export function fishPurchaseBlock(reply: CgiReply, action: keyof typeof purchaseBlocks): string | undefined {
  const [text, reason] = purchaseBlocks[action];
  if ((action === 'Unlock' || ranchInventoryInt64(object(reply.data)?.code) !== 1n) && purchaseFailureIncludes(reply, text)) return reason;
}

export function seedCouponPurchaseBlock(reply: CgiReply): string | undefined {
  // 0x70b450 and 0x70b4af handle these two server messages for NCBuyDQ with type 1.
  if (purchaseFailureIncludes(reply, '没有足够的')) return '购买种子点券不足';
  if (purchaseFailureIncludes(reply, 'VIP用户才能购买')) return '购买种子需要农场 VIP';
}

/** 0x6FD1D1–0x6FD288 and 0x724158 read the farm index member fields and compare expiration to server time. */
export function farmShopPrivileges(data: unknown, now: number) {
  const user = object(object(data)?.user);
  const expiration = int(user?.last_t) ?? 0;
  return { yellow: (int(user?.yellowstatus) ?? 0) !== 0, vipLevel: expiration > now ? int(user?.vip) ?? 0 : 0 };
}

/** 0x684E94/0x684714 filter the source's seven isRed classes by shop visibility, level and membership. */
export function farmShopSeedRows(
  crops: readonly CropInfo[],
  level: number,
  privileges: ReturnType<typeof farmShopPrivileges>,
  metadata: Pick<GameData, 'cropSeriesName' | 'cropShopTags'>,
  history?: ReadonlyMap<number, number | null>,
): FarmShopSeedRow[] {
  const landCounts = new Map<number, number>();
  return crops.flatMap((crop) => {
    if (!crop.shopVisible || crop.seedLand === undefined || crop.seedLand < 0 || crop.seedLand > 6 || crop.level === undefined || crop.level > level ||
        (crop.yellowVipSeed && !privileges.yellow) || (crop.farmVipSeed && privileges.vipLevel === 0)) return [];
    const couponPrice = crop.seedCouponPrice ?? 0;
    const count = history?.get(crop.id);
    const harvestCount = count === undefined && history ? 0 : count ?? null;
    const series = crop.seriesId ? metadata.cropSeriesName(crop.seriesId) ?? null : null;
    const bookStars = seedMixBookStars(crop, harvestCount);
    const ordinal = (landCounts.get(crop.seedLand) ?? 0) + 1;
    landCounts.set(crop.seedLand, ordinal);
    const designation = crop.yellowVipSeed ? '[黄钻]' : crop.organicSeed ? '[有机]' : crop.farmVipSeed ? '[VIP]' : '';
    const catalogName = (couponPrice > 0 ? '(点券)' : '') + crop.name;
    return [{
      id: crop.id,
      ordinal,
      name: designation + catalogName,
      catalogName,
      land: crop.seedLand,
      level: crop.level,
      price: couponPrice > 0 ? couponPrice : crop.seedPrice,
      currency: couponPrice > 0 ? 'coupons' : 'coins',
      seasons: crop.harvestNum ?? 0,
      score: crop.assessmentScore ?? 30,
      ...metadata.cropShopTags(crop.id),
      pastureFood: Boolean(crop.pastureFood),
      series, bookStars,
      bookLabel: shopBookLabel(crop.seriesId, series, harvestCount, bookStars),
    }];
  });
}

export function farmShopPoolLevel(data: unknown): number | undefined {
  const row = object(data);
  if (int(row?.open) === 0 || int(row?.reg) === 0) return undefined;
  const level = int(row?.lv ?? row?.level);
  return level !== undefined && level >= 0 ? level : undefined;
}

/** 0x683D08 reads the fish master table built by 0x6C14E0. */
export function farmShopFishRows(fishes: readonly FishInfo[], farmLevel: number, poolLevel: number, vipLevel: number): FarmShopFishRow[] {
  const fallback = fishes.find(({ id }) => id === 2);
  return desktopFishCatalogOrder(fishes)
    .filter((fish) => fish.shopVisible && fish.level <= farmLevel && fish.poolLevel <= poolLevel && (!fish.farmVip || vipLevel >= 2))
    .map((fish, index) => ({
      id: fish.id,
      ordinal: index + 1,
      name: fish.name,
      level: fish.level,
      poolLevel: fish.poolLevel,
      price: fish.couponPrice > 0 ? fish.couponPrice : fish.buyPrice,
      currency: fish.couponPrice > 0 ? 'coupons' : 'coins',
      score: fish.score,
      capacity: fish.capacity,
      moneyPerHour: fish.moneyPerHour,
      expPerHour: fish.expPerHour,
      unlock: fishUnlockQuote(fish),
      replacement: fallback && fish.couponPrice <= 0 && desktopCoinFishId(fish, farmLevel) !== fish.id
        ? { id: fallback.id, name: fallback.name, price: fallback.buyPrice, unlock: fishUnlockQuote(fallback) }
        : undefined,
    }));
}

function fishUnlockQuote(fish: FishInfo): FishUnlockQuote | undefined {
  if (fish.unlockCoins !== undefined) return { coins: fish.unlockCoins, crystals: fish.unlockCrystals ?? '' };
}

/** 0x7026cf chooses fish 2 for a coin purchase outside the normal ID or level range. */
export function desktopCoinFishId(fish: Pick<FishInfo, 'id' | 'level'>, farmLevel: number): number {
  return fish.id >= 1 && fish.id <= 99 && fish.level <= farmLevel ? fish.id : 2;
}

/** 0x6c39dc exchanges any later entry with a higher farm level. */
export function desktopFishCatalogOrder(fishes: readonly FishInfo[]): FishInfo[] {
  return desktopDescendingLevels(fishes);
}

/** 0x705FAC reads the shop array, and 0x706398 reads MyItems.items with validTime as Unix seconds. */
export function farmShopDecorRows(catalog: unknown, owned: unknown, now: number,
  expiration = new Map<number, number | null>()): FarmShopDecorRow[] | undefined {
  if (!Array.isArray(catalog)) return undefined;
  const ownedRecord = object(owned);
  const items = int(ownedRecord?.code) === 1 && Array.isArray(ownedRecord?.items) ? ownedRecord.items : undefined;
  for (const item of items ?? []) {
    const record = object(item);
    const id = int(record?.itemId);
    const validTime = int(record?.validTime);
    // MyItems writes the low dword to +0x1c; the shop reads it back as signed.
    if (id !== undefined) expiration.set(id, validTime === undefined ? null : validTime | 0);
  }
  const rows: FarmShopDecorRow[] = [];
  const counts = new Map<number, number>();
  for (const item of catalog) {
    const record = object(item);
    const id = int(record?.itemId);
    const price = int(record?.price);
    const experience = int(record?.exp);
    const name = record?.itemName;
    if (!id || id < 1) continue;
    const occurrence = counts.get(id) ?? 0;
    counts.set(id, occurrence + 1);
    if (!price || price < 1 || !experience || experience < 1 || typeof name !== 'string') continue;
    const expiry = occurrence === 0 ? expiration.get(id) : 0;
    const validTime = expiry ?? 0;
    rows.push({ id, occurrence, name, price, experience, score: int(record?.score_rate) ?? 0, validTime, active: items && expiry !== null ? validTime > 0 && validTime > now : null, pricePerExperience: price / experience });
  }
  for (const id of expiration.keys()) {
    if (!counts.has(id)) expiration.delete(id);
  }
  return rows;
}

export async function buyFarmShopStock(
  cgi: Pick<CgiClient, 'callNCOnce'>,
  row: FarmShopSeedRow | FarmShopFishRow,
  count: number,
  confirmedUnlock?: FishUnlockQuote,
  options?: { onPurchaseBlocked?: (reason: string) => void; onReceipt?: (message: string) => void; active?: () => boolean; fundsPaused?: () => boolean },
): Promise<FarmShopPurchaseResult> {
  if (!Number.isSafeInteger(count) || count < 1 || count > 10_000) return { ok: false, message: '购买数量必须在 1 到 10000 之间', purchased: 0 };
  const fish = 'poolLevel' in row;
  const target = fish ? row.replacement ?? row : row;
  if (target.price <= 0) return { ok: false, message: '该商品暂无有效价格', purchased: 0 };
  const coupons = row.currency === 'coupons';
  const cap = !fish && coupons ? 1000 : 10_000;
  const active = options?.active ?? (() => true);
  let purchased = 0;
  let unlockError: string | undefined;
  const changedSession = () => ({ ok: false, purchased, message: '账号会话已变化，请刷新背包确认' });
  while (purchased < count) {
    if (!active()) return changedSession();
    if ((!fish || coupons) && options?.fundsPaused?.()) {
      const progress = purchased ? `已确认购买 ${purchased}/${count} 个。\n` : '';
      return { ok: false, purchased, message: `${progress}农场已暂停，请刷新农场后购买${coupons ? '点券' : '金币'}${fish ? '鱼苗' : '种子'}` };
    }
    const number = Math.min(cap, count - purchased);
    const buyFish = () => cgi.callNCOnce('BuyFish', { fid: target.id, num: number });
    let reply = coupons
      ? await cgi.callNCOnce('NCBuyDQ', { tId: row.id, number, type: fish ? 23 : 1 })
      : fish
        ? await buyFish()
        : await cgi.callNCOnce('BuySeed', { cId: row.id, number });
    if (!active()) return changedSession();
    let submitted = number;
    if (!fish && !coupons && (int(object(reply.data)?.ecode) ?? 0) < 0
      && !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil && !isRetryableError(reply.data)) {
      // 0x6f963c retries once with one seed, then enters farm funds recovery.
      submitted = 1;
      reply = await cgi.callNCOnce('BuySeed', { cId: row.id, number: submitted });
      if (!active()) return changedSession();
      options?.onPurchaseBlocked?.(`购买种子【${row.name}】失败`);
    }
    const quote = 'unlock' in target ? target.unlock : undefined;
    if (fish && !coupons && target.id <= 99 && quote && fishPurchaseLocked(reply)) {
      if (options?.fundsPaused?.()) return { ok: false, purchased, message: '农场已暂停，请刷新农场后解锁鱼苗' };
      if (!confirmedUnlock || quote.coins !== confirmedUnlock.coins || quote.crystals !== confirmedUnlock.crystals) {
        return { ok: false, purchased, message: '鱼苗尚未解锁，请确认解锁所需资源', fishUnlock: quote };
      }
      const unlock = await cgi.callNCOnce('Unlock', { fid: target.id });
      if (!active()) return changedSession();
      const unlockCode = settledFishWriteCode(unlock);
      const reason = fishPurchaseBlock(unlock, 'Unlock');
      if (reason) options?.onPurchaseBlocked?.(reason);
      if (unlockCode === 1n) {
        options?.onReceipt?.(fishUnlockReceipt(target.name, object(unlock.data)?.money));
      } else {
        unlockError = message(unlock, '解锁结果未确认，请刷新商店');
        if (unlockCode === undefined) {
          return { ok: false, purchased, message: unlockError, authExpired: unlock.authExpired };
        }
      }
      // 0x702758 makes one more BuyFish request even when the unlock was explicitly rejected.
      reply = await buyFish();
      if (!active()) return changedSession();
    }
    const data = object(reply.data);
    if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil || isRetryableError(data)) {
      return { ok: false, purchased, message: `购买结果未确认，请刷新背包。已确认购买 ${purchased} 个。`, authExpired: reply.authExpired };
    }
    const confirmed = fish ? settledFishWriteCode(reply) === 1n : reply.ok && int(data?.code) === 1;
    if (fish && data && confirmed) {
      options?.onReceipt?.(coupons ? fishCouponReceipt(row.name, submitted, data.coupon) : fishCoinReceipt(data));
    }
    if (!fish && reply.ok && int(data?.code) === 1 && options?.onReceipt) {
      if (coupons) {
        const amount = typeof data?.coupon === 'string' || typeof data?.coupon === 'number' ? String(data.coupon) : '';
        options.onReceipt(`在【点券商店】购买种子 [${row.catalogName}]×${submitted} 点券${amount}`);
      } else {
        const seed = Array.isArray(data?.seeds) ? object(data.seeds[0]) : undefined;
        const name = typeof seed?.cName === 'string' ? seed.cName : '';
        options.onReceipt(`在【商店】购买种子 [${name}]×${(int(data?.num) ?? 0) | 0} 金币${(int(data?.total) ?? 0) | 0}`);
      }
    }
    const actual = coupons ? number : fish ? Number(ranchOptionalInt64(data?.num) ?? -1n) : int(data?.num);
    if (!confirmed || actual === undefined || actual < 0 || actual > submitted) {
      const reason = fish ? fishPurchaseBlock(reply, coupons ? 'NCBuyDQ' : 'BuyFish')
        : coupons ? seedCouponPurchaseBlock(reply) : undefined;
      if (reason) options?.onPurchaseBlocked?.(reason);
      const failure = message(reply, '购买结果未确认，请刷新背包');
      return { ok: false, purchased, message: [unlockError, failure, `已确认购买 ${purchased} 个。`].filter(Boolean).join('。'), authExpired: reply.authExpired };
    }
    purchased += actual;
    if (actual !== number) return { ok: false, purchased, message: `本次已确认购入 ${purchased}/${count} 个${target.name}` };
  }
  return { ok: true, purchased, message: `已购买 ${target.name} × ${purchased}` };
}

export async function buyFarmShopDecor(
  cgi: Pick<CgiClient, 'callNCOnce'>,
  rows: readonly FarmShopDecorRow[],
  ids: readonly number[],
  maxPrice: number,
  context: DecorPurchaseContext & { onReceipt?: (message: string) => void } = {},
  occurrences?: readonly number[],
): Promise<FarmShopPurchaseResult> {
  // 0x684d73–0x684dc6 submits checked rows with no active expiration.
  const purchase = async (itemId: number) => {
    const reply = await cgi.callNCOnce('NCBuyItem', { itemId });
    const data = object(reply.data);
    // Action 43 logs code=1 independently of the order's ecode result.
    if (int(data?.code) === 1 && !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil
        && !isRetryableError(data) && context.active?.() !== false) {
      const name = typeof data?.itemName === 'string' ? data.itemName : '';
      const exp = (int(data?.exp) ?? 0) | 0;
      const money = (int(data?.money) ?? 0) | 0;
      context.onReceipt?.(`在【商店】购买装饰 [${name}] 经验+${exp} 金币${money}`);
    }
    return reply;
  };
  if (!occurrences) return buyShopDecor('农场', rows, ids, maxPrice, purchase, context);
  const offers = new Map(rows.map(row => [`${row.id}/${row.occurrence}`, row]));
  const selected: FarmShopDecorRow[] = [];
  for (const [index, id] of ids.entries()) {
    const key = `${id}/${occurrences[index]}`;
    const row = offers.get(key);
    if (!row) return { ok: false, purchased: 0, message: '装饰目录已变化，请刷新后重新确认' };
    offers.delete(key);
    if (row.active === false) selected.push(row);
  }
  return buyShopDecorOffers('农场', selected, maxPrice, purchase, context);
}
