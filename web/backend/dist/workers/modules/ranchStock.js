import { RANCH_BAG_FIRST_RANKINGS } from '../../config.js';
import { experienceInteger as integer } from '../experience.js';
import { readRanchCubs } from './ranchCubBag.js';
import { ranchResearchHouses, ranchResearchLevel } from './ranchResearch.js';
import { ranchInventoryInt32, ranchInventoryInt64 } from './ranchInventoryFields.js';
export function ranchVipProfile(pasture) {
    return { vip: ranchInventoryInt32(pasture.vip), expiresAt: Number(ranchInventoryInt64(pasture.last_t)) };
}
export function ranchActiveVipLevel(pasture, now) {
    const { vip, expiresAt } = ranchVipProfile(pasture);
    return expiresAt > now ? Math.max(0, vip) : 0;
}
export function ranchStockCubs(rows, animal) {
    return readRanchCubs(rows, animal).flatMap((cub) => {
        const meta = animal(cub.id);
        return meta ? [{ ...cub, goldDiamond: meta.goldDiamond === true }] : [];
    });
}
/** 0x6a53c5–0x6a54bd derive Gold Diamond capacity from the badges and valid ranch VIP. */
export function ranchGoldHouseCapacity(pasture, now) {
    const vip = ranchActiveVipLevel(pasture, now);
    const base = (zj, tj) => Number(ranchInventoryInt64(zj) > 1n || ranchInventoryInt64(tj) === 6n);
    return {
        wo: base(pasture.wo_zj, pasture.wo_tj) + Number(vip >= 1),
        pe: base(pasture.peng_zj, pasture.peng_tj) + Number(vip >= 3),
    };
}
/** 0x6aac68 and 0x6aacec count occupied ordinary stalls against both house levels. */
function ranchOrdinarySpace(pasture, animals, animal) {
    const items = pasture.items;
    const wo = ranchResearchLevel(pasture, ranchResearchHouses[0]);
    const pe = ranchResearchLevel(pasture, ranchResearchHouses[1]);
    const free = {
        wo: wo === undefined ? integer(items?.woMax ?? pasture.woNum) ?? 0 : Math.min(8, wo) + (wo <= 2 ? 1 : 2),
        pe: pe === undefined ? integer(items?.peMax ?? pasture.peNum) ?? 0 : pe > 0 ? Math.min(8, pe) + 2 : 0,
    };
    for (const row of animals) {
        const meta = animal(ranchInventoryInt32(row.cId));
        if (meta && !meta.goldDiamond)
            free[meta.house]--;
    }
    return { wo: free.wo, pe: free.pe, overfullShed: pe !== undefined && pe > 0 && free.pe < 0 };
}
export function ranchOrdinaryVacancies(...args) {
    const { wo, pe } = ranchOrdinarySpace(...args);
    return { wo: Math.max(0, wo), pe: Math.max(0, pe) };
}
export function ranchStockCheckDue(options, ...args) {
    const { wo, pe, overfullShed } = ranchOrdinarySpace(...args);
    // 0x6aacec returns MaxInt for an overfull built shed. Both timer gates test for a positive result.
    return (options.woAutoStock && wo > 0) || (options.peAutoStock && (pe > 0 || overfullShed));
}
export function topRanchOffer(offers, mode) {
    if (mode === 'topLevel')
        return offers.find((offer) => offer.couponPrice <= 0);
    const metric = mode === 'topMoney' ? 'moneyPerHour' : 'expPerHour';
    let best;
    for (const offer of offers) {
        if ((offer[metric] ?? 0) > (best?.[metric] ?? 0))
            best = offer;
    }
    return best;
}
function hasBagRanking(mode) {
    return Object.hasOwn(RANCH_BAG_FIRST_RANKINGS, mode);
}
/** Ordinary stalls select a strategy even when eligible cubs are already in the bag. */
export async function stockRanchHouse(ctx) {
    if (ctx.free <= 0)
        return;
    const cubs = ctx.cubs.filter((cub) => cub.house === ctx.house && !cub.goldDiamond);
    const locked = (id) => ctx.locked?.('raise', id) === true;
    let free = ctx.free;
    const raiseAvailable = async (cub, selectedForPurchase = false) => {
        while (free > 0 && cub.num > 0 && (selectedForPurchase || !locked(cub.id))) {
            if (!await ctx.raise(cub))
                return false;
            cub.num--;
            free--;
        }
        return true;
    };
    const offers = async () => (await ctx.loadOffers())?.filter((offer) => offer.house === ctx.house && !offer.goldDiamond);
    let preferred;
    const mode = ctx.mode;
    if (mode === 'bagFirst' || hasBagRanking(mode)) {
        let lastCub;
        for (const cub of cubs) {
            if (cub.num <= 0 || locked(cub.id))
                continue;
            lastCub = cub;
            if (!await raiseAvailable(cub) || free === 0)
                return;
        }
        const catalog = await offers();
        if (!catalog?.length)
            return;
        const selected = mode === 'bagFirst' ? catalog.find((offer) => offer.id === lastCub?.id)
            : topRanchOffer(catalog, RANCH_BAG_FIRST_RANKINGS[mode]);
        preferred = selected ?? topRanchOffer(catalog, 'topMoney');
    }
    else {
        const catalog = await offers();
        const id = mode === 'bag' ? ctx.selectedId : catalog && topRanchOffer(catalog, mode)?.id;
        preferred = catalog?.find((offer) => offer.id === id);
        const cub = cubs.find((entry) => entry.id === id);
        // 0x6a640c/0x6a641f retains inventory for the selected species when it is also purchasable.
        if (cub && (!await raiseAvailable(cub, Boolean(preferred)) || free === 0))
            return;
        if (!preferred) {
            for (const fallback of cubs) {
                if (!await raiseAvailable(fallback) || free === 0)
                    return;
            }
            preferred = catalog && topRanchOffer(catalog, 'topMoney');
        }
    }
    if (preferred)
        await ctx.buy(preferred, free);
}
/** 0x6a1c7c consumes eligible bag inventory, or buys only when the house starts with none. */
export async function stockRanchGoldHouse(ctx) {
    if (ctx.free <= 0)
        return;
    const available = (cub) => cub.num > 0 && !ctx.locked?.('raise', cub.id);
    const goldCubs = ctx.cubs.filter((cub) => cub.house === ctx.house && cub.goldDiamond);
    if (goldCubs.some(available)) {
        let free = ctx.free;
        for (const cub of goldCubs) {
            while (free > 0 && available(cub)) {
                if (!await ctx.raise(cub))
                    return;
                cub.num--;
                free--;
            }
            if (!free)
                return;
        }
        return;
    }
    const offers = (await ctx.loadOffers())?.filter((offer) => offer.house === ctx.house && offer.goldDiamond);
    const preferred = offers && topRanchOffer(offers, 'topLevel');
    if (preferred)
        await ctx.buy(preferred, ctx.free);
}
