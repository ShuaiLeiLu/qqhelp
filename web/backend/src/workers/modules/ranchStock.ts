import { RANCH_BAG_FIRST_RANKINGS, type RanchStockRanking, type WoSelect } from '../../config.js';
import type { AnimalInfo } from '../../qq/gamedata.js';
import { experienceInteger as integer } from '../experience.js';
import { readRanchCubs, type CubLockLookup } from './ranchCubBag.js';
import { ranchResearchHouses, ranchResearchLevel } from './ranchResearch.js';
import type { RanchStockOffer } from './ranchShop.js';
import { ranchInventoryInt32, ranchInventoryInt64 } from './ranchInventoryFields.js';

export function ranchVipProfile(pasture: Record<string, unknown>) {
  return { vip: ranchInventoryInt32(pasture.vip), expiresAt: Number(ranchInventoryInt64(pasture.last_t)) };
}

export function ranchActiveVipLevel(pasture: Record<string, unknown>, now: number): number {
  const { vip, expiresAt } = ranchVipProfile(pasture);
  return expiresAt > now ? Math.max(0, vip) : 0;
}

export function ranchStockCubs(rows: readonly Record<string, unknown>[], animal: (id: number) => AnimalInfo | undefined) {
  return readRanchCubs(rows, animal).flatMap((cub) => {
    const meta = animal(cub.id);
    return meta ? [{ ...cub, goldDiamond: meta.goldDiamond === true }] : [];
  });
}

/** 0x6a53c5–0x6a54bd derive Gold Diamond capacity from the badges and valid ranch VIP. */
export function ranchGoldHouseCapacity(pasture: Record<string, unknown>, now: number) {
  const vip = ranchActiveVipLevel(pasture, now);
  const base = (zj: unknown, tj: unknown) => Number(ranchInventoryInt64(zj) > 1n || ranchInventoryInt64(tj) === 6n);
  return {
    wo: base(pasture.wo_zj, pasture.wo_tj) + Number(vip >= 1),
    pe: base(pasture.peng_zj, pasture.peng_tj) + Number(vip >= 3),
  };
}

/** 0x6aac68 and 0x6aacec count occupied ordinary stalls against both house levels. */
function ranchOrdinarySpace(
  pasture: Record<string, unknown>, animals: readonly Record<string, unknown>[], animal: (id: number) => AnimalInfo | undefined,
) {
  const items = pasture.items as Record<string, unknown> | undefined;
  const wo = ranchResearchLevel(pasture, ranchResearchHouses[0]);
  const pe = ranchResearchLevel(pasture, ranchResearchHouses[1]);
  const free = {
    wo: wo === undefined ? integer(items?.woMax ?? pasture.woNum) ?? 0 : Math.min(8, wo) + (wo <= 2 ? 1 : 2),
    pe: pe === undefined ? integer(items?.peMax ?? pasture.peNum) ?? 0 : pe > 0 ? Math.min(8, pe) + 2 : 0,
  };
  for (const row of animals) {
    const meta = animal(ranchInventoryInt32(row.cId));
    if (meta && !meta.goldDiamond) free[meta.house]--;
  }
  return { wo: free.wo, pe: free.pe, overfullShed: pe !== undefined && pe > 0 && free.pe < 0 };
}

export function ranchOrdinaryVacancies(...args: Parameters<typeof ranchOrdinarySpace>) {
  const { wo, pe } = ranchOrdinarySpace(...args);
  return { wo: Math.max(0, wo), pe: Math.max(0, pe) };
}

export function ranchStockCheckDue(options: { woAutoStock: boolean; peAutoStock: boolean }, ...args: Parameters<typeof ranchOrdinarySpace>) {
  const { wo, pe, overfullShed } = ranchOrdinarySpace(...args);
  // 0x6aacec returns MaxInt for an overfull built shed. Both timer gates test for a positive result.
  return (options.woAutoStock && wo > 0) || (options.peAutoStock && (pe > 0 || overfullShed));
}

type StockCub = ReturnType<typeof ranchStockCubs>[number];

interface HouseStock {
  house: 'wo' | 'pe';
  free: number;
  cubs: readonly StockCub[];
  loadOffers: () => Promise<readonly RanchStockOffer[] | undefined>;
  locked?: CubLockLookup;
  raise: (cub: StockCub) => Promise<boolean>;
  buy: (offer: RanchStockOffer, count: number) => Promise<void>;
}

export function topRanchOffer(offers: readonly RanchStockOffer[], mode: RanchStockRanking) {
  if (mode === 'topLevel') return offers.find((offer) => offer.couponPrice <= 0);
  const metric = mode === 'topMoney' ? 'moneyPerHour' : 'expPerHour';
  let best: RanchStockOffer | undefined;
  for (const offer of offers) {
    if ((offer[metric] ?? 0) > (best?.[metric] ?? 0)) best = offer;
  }
  return best;
}

function hasBagRanking(mode: WoSelect): mode is keyof typeof RANCH_BAG_FIRST_RANKINGS {
  return Object.hasOwn(RANCH_BAG_FIRST_RANKINGS, mode);
}

/** Ordinary stalls select a strategy even when eligible cubs are already in the bag. */
export async function stockRanchHouse(ctx: HouseStock & {
  mode: WoSelect;
  selectedId: number;
  loadCatalog: HouseStock['loadOffers'];
}): Promise<void> {
  if (ctx.free <= 0) return;
  const cubs = ctx.cubs.filter((cub) => cub.house === ctx.house && !cub.goldDiamond);
  const locked = (id: number) => ctx.locked?.('raise', id) === true;
  let free = ctx.free;

  const raiseAvailable = async (cub: StockCub, selectedForPurchase = false) => {
    while (free > 0 && cub.num > 0 && (selectedForPurchase || !locked(cub.id))) {
      if (!await ctx.raise(cub)) return false;
      cub.num--;
      free--;
    }
    return true;
  };

  const offers = async () => (await ctx.loadOffers())?.filter((offer) => offer.house === ctx.house && !offer.goldDiamond);
  let preferred: RanchStockOffer | undefined;
  const mode = ctx.mode;
  if (mode === 'bagFirst' || hasBagRanking(mode)) {
    let lastCub: StockCub | undefined;
    for (const cub of cubs) {
      if (cub.num <= 0 || locked(cub.id)) continue;
      lastCub = cub;
      if (!await raiseAvailable(cub) || free === 0) return;
    }
    const catalog = await offers();
    if (!catalog?.length) return;
    const selected = mode === 'bagFirst' ? catalog.find((offer) => offer.id === lastCub?.id)
      : topRanchOffer(catalog, RANCH_BAG_FIRST_RANKINGS[mode]);
    preferred = selected ?? topRanchOffer(catalog, 'topMoney');
  } else {
    const rankedOffers = mode === 'bag' ? undefined : await offers();
    const id = mode === 'bag' ? ctx.selectedId : rankedOffers && topRanchOffer(rankedOffers, mode)?.id;
    // The configured species takes the direct purchase path while it is on sale.
    const selectedOffers = mode === 'bag' ? await ctx.loadCatalog() : rankedOffers;
    preferred = selectedOffers?.find((offer) => offer.id === id && offer.house === ctx.house && !offer.goldDiamond);
    const cub = cubs.find((entry) => entry.id === id);
    // 0x6a640c/0x6a641f retains inventory for the selected species when it is also purchasable.
    if (cub && (!await raiseAvailable(cub, Boolean(preferred)) || free === 0)) return;
    if (!preferred) {
      for (const fallback of cubs) {
        if (!await raiseAvailable(fallback) || free === 0) return;
      }
      const fallbackOffers = mode === 'bag' ? await offers() : rankedOffers;
      preferred = fallbackOffers && topRanchOffer(fallbackOffers, 'topMoney');
    }
  }

  if (preferred) await ctx.buy(preferred, free);
}

/** 0x6a1c7c consumes eligible bag inventory, or buys only when the house starts with none. */
export async function stockRanchGoldHouse(ctx: HouseStock): Promise<void> {
  if (ctx.free <= 0) return;
  const available = (cub: StockCub) => cub.num > 0 && !ctx.locked?.('raise', cub.id);
  const goldCubs = ctx.cubs.filter((cub) => cub.house === ctx.house && cub.goldDiamond);
  if (goldCubs.some(available)) {
    let free = ctx.free;
    for (const cub of goldCubs) {
      while (free > 0 && available(cub)) {
        if (!await ctx.raise(cub)) return;
        cub.num--;
        free--;
      }
      if (!free) return;
    }
    return;
  }

  const offers = (await ctx.loadOffers())?.filter((offer) => offer.house === ctx.house && offer.goldDiamond);
  const preferred = offers && topRanchOffer(offers, 'topLevel');
  if (preferred) await ctx.buy(preferred, ctx.free);
}
