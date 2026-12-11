import type { FarmOptions } from '../../config.js';
import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { desktopDescendingLevels, type FishInfo, type GameData } from '../../qq/gamedata.js';
import { experienceInteger as integer, experienceReply, farmHomeLevel } from '../experience.js';
import {
  desktopCoinFishId, desktopFishCatalogOrder, farmShopPoolLevel, farmShopPrivileges,
  fishPurchaseBlock, fishPurchaseLocked, settledFishWriteCode, fishCoinReceipt, fishCouponReceipt, fishUnlockReceipt,
} from './farmShop.js';
import { withMusselWork } from './mussel.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchOptionalInt64 } from './ranchInventoryFields.js';

interface DesktopFishStockRound {
  cgi: Pick<CgiClient, 'callNCOnce'>;
  game: Pick<GameData, 'fish' | 'fishes' | 'fishPoolLevels'>;
  options: Pick<FarmOptions, 'autoBuyFish' | 'fishBagFirst' | 'fishStockMode' | 'fishStockId'>;
  uid: string;
  fish: readonly Record<string, unknown>[];
  currentPond?: () => Record<string, unknown> | undefined;
  currentBag?: () => readonly Record<string, unknown>[] | undefined;
  consumeFry?: (bag: readonly Record<string, unknown>[], index: number) => readonly Record<string, unknown>[] | undefined;
  active?: () => boolean;
  poolLevel: number;
  farm: Record<string, unknown> | null;
  now: number;
  onAction: (label: string) => void;
  noteWrite?: () => void;
  notePurchase?: () => void;
  onPurchaseBlocked?: (reason: string, retry?: () => Promise<CgiReply>) => Promise<CgiReply | undefined> | void;
}

export function readFishBag(reply: CgiReply): Array<Record<string, unknown>> | undefined {
  if (!reply.ok || reply.authExpired || reply.banUntil || reply.freqCooldownUntil || !Array.isArray(reply.data)) return;
  return reply.data.filter((row): row is Record<string, unknown> => row !== null && typeof row === 'object' && !Array.isArray(row));
}

/** The native inventory advances the chosen row, including when the same fish ID occurs twice. */
export function consumeFishFryRow(bag: readonly Record<string, unknown>[], index: number): readonly Record<string, unknown>[] | undefined {
  const row = bag[index];
  const amount = ranchInventoryInt32(row?.amount);
  if (!row || ranchInventoryInt32(row.type) !== 23 || amount <= 0) return;
  const updated = bag.slice();
  updated[index] = { ...row, amount: amount - 1 };
  return updated;
}

function fishFryInventory(game: Pick<GameData, 'fish'>, rows: readonly Record<string, unknown>[]) {
  const inventory = rows.flatMap((row, bagIndex) => {
    if (ranchInventoryInt32(row.type) !== 23) return [];
    const id = ranchInventoryInt32(row.fId);
    const quantity = ranchInventoryInt32(row.amount);
    const fish = game.fish(id);
    return fish ? [{ fish, level: fish.level, quantity, bagIndex }] : [];
  });
  return desktopDescendingLevels(inventory);
}

function fishPurchaseAvailable(fish: FishInfo, farmLevel: number | undefined, poolLevel: number, vip: number): boolean {
  return !!(fish.stockVisible ?? fish.shopVisible) && farmLevel !== undefined && fish.level <= farmLevel
    && fish.poolLevel <= poolLevel && (!fish.farmVip || vip >= 2);
}

/** FishView data for 0x676780, with the bag rows preceding the eligible catalog. */
export function desktopFishStockChoices(
  game: Pick<GameData, 'fish' | 'fishes'>,
  bag: readonly Record<string, unknown>[] | undefined,
  farm: Record<string, unknown> | null,
  poolLevel: number | undefined,
  now: number,
) {
  const choice = (fish: FishInfo, source: 'bag' | 'shop', quantity: number | null) => ({
    id: fish.id, name: fish.name, source, quantity,
    level: fish.poolLevel > 0 ? fish.poolLevel : fish.level, requiresPool: fish.poolLevel > 0,
    maturitySeconds: fish.maturitySeconds ?? null,
    price: fish.couponPrice > 0 ? fish.couponPrice : fish.buyPrice, currency: fish.couponPrice > 0 ? 'coupons' as const : 'coins' as const,
    sellPrice: fish.sellPrice, score: fish.score, capacity: fish.capacity,
    moneyPerHour: source === 'bag' ? fish.grossPerHour ?? null : fish.moneyPerHour, expPerHour: fish.expPerHour,
  });
  const owned = fishFryInventory(game, bag ?? []).flatMap(({ fish, quantity, bagIndex }) =>
    quantity > 0 ? [{ ...choice(fish, 'bag', quantity), bagIndex }] : []);
  if (poolLevel === undefined) return owned;
  const farmLevel = farmHomeLevel(farm);
  const vip = farmShopPrivileges(farm, now).vipLevel;
  const shop = desktopFishCatalogOrder(game.fishes())
    // 0x676bef checks the display mode as well as the automatic stocking flag.
    .filter((fish) => fish.displayMode !== 0 && fishPurchaseAvailable(fish, farmLevel, poolLevel, vip))
    .map((fish) => choice(fish, 'shop', null));
  return [...owned, ...shop];
}

function success(reply: CgiReply): Record<string, unknown> | undefined {
  if (settledFishWriteCode(reply) === 1n) return reply.data as Record<string, unknown>;
}

function freeCapacity(game: Pick<GameData, 'fish' | 'fishPoolLevels'>, level: number, fish: readonly Record<string, unknown>[]): number {
  let space = game.fishPoolLevels().find((row) => row.level === level)?.capacity ?? 0;
  for (const row of fish) {
    const id = integer(row?.fid);
    if (id === undefined || id < 0) return 0;
    if (id === 0) continue;
    const size = game.fish(id)?.capacity;
    if (size === undefined || size <= 0) return 0;
    space -= size;
  }
  return space;
}

/** Stock order and value comparisons in 0x703368–0x703e1c. */
export async function runDesktopFishStock(input: DesktopFishStockRound): Promise<CgiReply | undefined> {
  if (!input.options.autoBuyFish) return;
  const { cgi, game, farm, options, now, onAction } = input;
  const active = () => input.active?.() !== false;
  if (freeCapacity(game, input.poolLevel, input.fish) <= 0) return;

  return withMusselWork(cgi, async () => {
    if (!active()) return;
    let pond = input.currentPond?.();
    let poolLevel = farmShopPoolLevel(pond);
    if (!Array.isArray(pond?.fish)) {
      const reply = await cgi.callNCOnce('MyFish', { ownerId: input.uid });
      if (!active()) return;
      pond = experienceReply(reply);
      poolLevel = farmShopPoolLevel(pond);
      if (poolLevel === undefined || !Array.isArray(pond?.fish)) return reply;
    }
    poolLevel ??= input.poolLevel;
    let space = freeCapacity(game, poolLevel, pond.fish);
    if (space <= 0) return;

    let rows = input.currentBag?.();
    if (!rows) {
      const bag = await cgi.callNCOnce('NCBag', {});
      if (!active()) return;
      rows = readFishBag(bag);
      if (!rows) return bag;
      // The account observer may already have stored this same response.
      rows = input.currentBag?.() ?? rows;
    }
    let bagState = rows;
    const fry = fishFryInventory(game, rows);
    const firstStock = (id: number) => fry.find(row => row.fish.id === id && row.quantity > 0);

    const levels = game.fishPoolLevels();
    const reserved = new Set(poolLevel === levels.at(-1)?.level ? [] : levels.filter((entry) => entry.level >= poolLevel)
      .flatMap((entry) => entry.requiredFry.map((row) => row.id)));
    const user = farm?.user as Record<string, unknown> | undefined;
    const farmLevel = farmHomeLevel(farm);
    const vip = farmShopPrivileges(farm, now).vipLevel;
    const coupons = ranchInventoryInt64(user?.coupon);
    const canBuy = (fish: FishInfo) => fishPurchaseAvailable(fish, farmLevel, poolLevel, vip);
    const ordered = desktopFishCatalogOrder(game.fishes());
    const best = (coupon: boolean) => {
      let selected: FishInfo | undefined;
      let ranking = 0;
      for (const candidate of ordered) {
        if ((candidate.couponPrice > 0) !== coupon || candidate.capacity <= 0 || !(candidate.stockVisible ?? candidate.shopVisible)) continue;
        const held = firstStock(candidate.id) !== undefined;
        if (held ? coupon && reserved.has(candidate.id) : !canBuy(candidate)) continue;
        const value = held ? candidate.grossPerHour : candidate.moneyPerHour;
        if (value !== null && value !== undefined && value > ranking) {
          selected = candidate;
          ranking = value;
        }
      }
      return selected;
    };
    const automatic = () => {
      const couponFish = best(true);
      // The native coin fallback is reached only after pricing a coupon candidate.
      if (!couponFish) return;
      // Native imul followed by cdq compares the signed low 32 bits with the balance.
      const poolCost = Math.imul(Math.floor(space / couponFish.capacity), couponFish.couponPrice);
      if (coupons >= BigInt(poolCost)) return couponFish;
      return best(false);
    };
    const specified = options.fishStockMode === '只下面打钩的鱼苗';
    let candidate = specified ? game.fish(options.fishStockId) ?? automatic()
      : options.fishStockMode === '放养最赚金币' ? best(false) : automatic();

    if (!candidate) return;

    const plant = async (row: (typeof fry)[number]): Promise<CgiReply | undefined> => {
      const fish = row.fish;
      while (row.quantity > 0 && space >= fish.capacity && active()) {
        input.noteWrite?.();
        const placed = await cgi.callNCOnce('FishRaise', { fid: fish.id });
        if (!active()) return placed;
        const receipt = placed.data as Record<string, unknown> | null;
        const code = settledFishWriteCode(placed);
        if (code === undefined || ranchOptionalInt64(receipt?.code) === undefined) return placed;
        // 0x7039ba / 0x703abd advance both counters even after a definite refusal.
        row.quantity--;
        space -= fish.capacity;
        bagState = input.consumeFry?.(bagState, row.bagIndex) ?? bagState;
        if (code === 1n) {
          const placedFish = game.fish(ranchInventoryInt32(receipt?.fid));
          onAction(placedFish ? `在渔场放养鱼苗 [${placedFish.name}] (优先使用背包)` : '');
        }
      }
    };

    for (;;) {
      const own = candidate && firstStock(candidate.id);
      if (own && own.fish.capacity > 0) {
        const stopped = await plant(own);
        if (stopped) return stopped;
      } else if (options.fishBagFirst) {
        for (const row of fry) {
          if (row.quantity <= 0 || reserved.has(row.fish.id) || row.fish.capacity <= 0) continue;
          const stopped = await plant(row);
          if (stopped) return stopped;
          if (space === 0) return;
        }
      }

      if (!candidate || candidate.capacity <= 0 || space < candidate.capacity) return;
      if (!(candidate.stockVisible ?? candidate.shopVisible)) {
        // 0x703b6c restarts the bag pass with the replacement when there is room for it.
        candidate = automatic();
        if (!candidate || space < candidate.capacity) return;
        continue;
      }
      if (specified && options.fishStockId === 0) {
        // 0x703cdd reranks after stocking the bag and uses the new candidate's stock first.
        const replacement = automatic();
        if (!replacement || space < replacement.capacity) return;
        const changed = replacement.name !== candidate.name || (replacement.couponPrice > 0) !== (candidate.couponPrice > 0);
        candidate = replacement;
        if (changed) continue;
      } else if (specified && !canBuy(candidate)) {
        // 0x703c3a buys the replacement directly after a specified-fish eligibility failure.
        candidate = automatic();
      }
      break;
    }

    if (!active() || !candidate || candidate.capacity <= 0) return;
    const count = Math.floor(space / candidate.capacity);
    if (count <= 0) return;
    input.noteWrite?.();
    input.notePurchase?.();
    if (candidate.couponPrice > 0) {
      const reply = await cgi.callNCOnce('NCBuyDQ', { tId: candidate.id, number: count, type: 23 });
      if (!active()) return reply;
      const bought = success(reply);
      if (!bought) {
        const reason = fishPurchaseBlock(reply, 'NCBuyDQ');
        if (reason) await input.onPurchaseBlocked?.(reason);
        return reply;
      }
      onAction(fishCouponReceipt(candidate.name, count, bought.coupon));
      return;
    }

    const id = desktopCoinFishId(candidate, farmLevel ?? 0);
    const buy = () => cgi.callNCOnce('BuyFish', { fid: id, num: count });
    let reply = await buy();
    if (!active()) return reply;
    if (fishPurchaseLocked(reply)) {
      const unlock = await cgi.callNCOnce('Unlock', { fid: id });
      if (!active()) return unlock;
      const reason = fishPurchaseBlock(unlock, 'Unlock');
      if (settledFishWriteCode(unlock) === undefined) {
        if (reason) await input.onPurchaseBlocked?.(reason);
        return unlock;
      }
      const unlocked = success(unlock);
      const unlockedFish = game.fish(id);
      const buyAfterUnlock = () => {
        if (unlocked && unlockedFish) onAction(fishUnlockReceipt(unlockedFish.name, unlocked.money));
        return buy();
      };
      if (reason && input.onPurchaseBlocked) {
        // The resource pause takes effect now, with one continuation of 0x702614 still allowed.
        const retried = await input.onPurchaseBlocked(reason, buyAfterUnlock);
        if (!retried) return unlock;
        reply = retried;
      } else reply = await buyAfterUnlock();
    }
    if (!active()) return reply;
    const bought = success(reply);
    if (!bought) {
      const reason = fishPurchaseBlock(reply, 'BuyFish');
      if (reason) await input.onPurchaseBlocked?.(reason);
      return reply;
    }
    onAction(fishCoinReceipt(bought));
  });
}
