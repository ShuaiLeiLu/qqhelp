import { isRetryableError } from '../../qq/cgi.js';
import { compareDesktopJsonKeys } from '../../qq/desktopJsonKey.js';
import { desktopEcode, experienceInteger as integer, experienceReply } from '../experience.js';
import { readMagicRows } from './guardWash.js';
const seedCouponShortage = '魔法池购买种子失败（点券不足）';
export function magicPoolEmptyLands(home) {
    if (!Array.isArray(home.land))
        return [];
    return home.land.flatMap((row) => {
        const id = integer(row?.landid);
        return id && id > 0 && integer(row?.crop_id) === 0 ? [id] : [];
    });
}
/** The homepage shares the bag cache across priority seeds, bag-only sowing and quota purchases. */
export async function plantDesktopMagicPool(ctx) {
    const lands = magicPoolEmptyLands(ctx.home).filter((id) => !ctx.pendingLands.has(id));
    const outcome = { needsHome: false };
    if (!lands.length || !ctx.active())
        return outcome;
    const reply = await ctx.cgi.getMagicCrops();
    const rows = desktopEcode(reply) === '0' ? readMagicRows(experienceReply(reply), 'crop') : null;
    if (!rows)
        return { ...outcome, stopped: reply };
    const seeds = new Map();
    for (const row of rows) {
        const id = integer(row.crop_id);
        const count = integer(row.seed_num);
        if (id && id > 0)
            seeds.set(id, count ?? 0);
    }
    for (const [id, count] of seeds) {
        if (count > 0)
            ctx.pendingPurchases.delete(id);
    }
    // The priority selectors enumerate the keyed stock object, while bag-only uses the response rows.
    const seedIds = Array.from(seeds.keys()).sort((a, b) => compareDesktopJsonKeys(String(a), String(b)));
    const select = (type) => {
        let selected = 0;
        let score = 0;
        for (const id of seedIds) {
            const count = seeds.get(id);
            const config = ctx.catalog.magicCrop(id);
            if (count <= 0 || config?.type !== type || (type === 1 && id >= 14))
                continue;
            const rank = type === 3 ? id : config.gain;
            if (rank >= score) {
                selected = id;
                score = rank;
            }
        }
        return selected;
    };
    const confirmed = (response) => !isRetryableError(response.data) && Boolean(experienceReply(response)) && desktopEcode(response) === '0';
    const unresolved = (response) => {
        const code = desktopEcode(response);
        return isRetryableError(response.data) || code === undefined || code === '0';
    };
    const homeLands = ctx.home.land;
    const sow = async (crop, id = lands[0]) => {
        if (!ctx.active())
            return false;
        if (id === undefined)
            return false;
        const response = await ctx.cgi.callNCOnce('NCMPPlant', { landid: id, crop_id: crop, type: id > 18 ? 2 : 1 });
        outcome.needsHome = true;
        if (!confirmed(response)) {
            outcome.stopped = response;
            if (unresolved(response))
                ctx.pendingLands.add(id);
            return false;
        }
        lands.splice(lands.indexOf(id), 1);
        seeds.set(crop, (seeds.get(crop) ?? 1) - 1);
        ctx.pendingLands.add(id);
        ctx.onPlant(id, crop);
        return true;
    };
    // 0x729c12 subtracts the daily harvest count and the crops still on the field.
    const xuanyuanIds = [15, 16];
    const levels = new Map(homeLands.map((land) => [integer(land?.landid), integer(land?.level) ?? 0]));
    const bestLevel = Math.max(0, ...levels.values());
    const bestLands = lands.filter((id) => levels.get(id) === bestLevel);
    const growingXuanyuan = homeLands.filter((land) => xuanyuanIds.includes(integer(land?.crop_id) ?? 0)).length;
    let xuanyuanRemaining = ctx.options.mpXuanYuanFirstCount - growingXuanyuan - (ctx.xuanyuanDaycount ?? 0);
    for (const id of xuanyuanIds) {
        while (xuanyuanRemaining > 0 && bestLands.length && (seeds.get(id) ?? 0) > 0) {
            if (!await sow(id, bestLands.shift()))
                return outcome;
            xuanyuanRemaining--;
        }
    }
    // 0x729f51 and 0x72a0f6 reserve empty lands for destiny, then speed seeds.
    while (ctx.options.mpDestinyFirst && lands.length && (seeds.get(14) ?? 0) > 0) {
        if (!await sow(14))
            return outcome;
    }
    while (ctx.options.mpSpeedFirst && lands.length) {
        const seed = select(4);
        if (!seed)
            break;
        if (!await sow(seed))
            return outcome;
    }
    if (ctx.options.mpOnlyBag) {
        // 0x72a44b exits the inner plot scan and advances one original bag row.
        for (const row of rows) {
            if (!lands.length)
                break;
            const id = integer(row.crop_id);
            if (id && id > 0 && (integer(row.seed_num) ?? 0) > 0 && !await sow(id))
                break;
        }
        return outcome;
    }
    if (!ctx.options.mpAutoPlant)
        return outcome;
    const hp = homeLands.filter((row) => {
        const id = integer(row?.crop_id);
        return id && ctx.catalog.magicCrop(id)?.type === 2;
    }).length;
    let coupon = ctx.coupon;
    for (const [type, limit, fallback] of [
        [2, Math.max(0, ctx.options.mpLowHpLands - hp), 4], [3, ctx.options.mpLowXlLands, 9], [1, lands.length, 1],
    ]) {
        for (let remaining = limit; remaining > 0 && lands.length; remaining--) {
            let crop = select(type);
            if (!crop) {
                if (!ctx.active() || ctx.pendingPurchases.has(fallback))
                    return outcome;
                const price = ctx.catalog.magicCrop(fallback)?.couponPrice;
                if (price === undefined || !Number.isSafeInteger(price) || price <= 0)
                    return outcome;
                if (coupon === undefined)
                    return { ...outcome, requiredCoupon: price };
                if (coupon < price)
                    return { ...outcome, stockBlockReason: seedCouponShortage };
                const bought = await ctx.cgi.callNCOnce('NCMPBuySeed', { id: fallback, num: 1 });
                if (!confirmed(bought)) {
                    if (unresolved(bought)) {
                        ctx.pendingPurchases.add(fallback);
                    }
                    else if (!bought.authExpired && !bought.banUntil && !bought.freqCooldownUntil
                        && (bought.raw?.includes('不足') || bought.message?.includes('不足'))) {
                        // 0x725ade sends an explicit shortage through the same farm stop as the price check.
                        return { ...outcome, stopped: bought, stockBlockReason: seedCouponShortage };
                    }
                    return { ...outcome, stopped: bought };
                }
                coupon -= price;
                ctx.onPurchase(fallback, price, coupon);
                seeds.set(fallback, 1);
                crop = fallback;
            }
            if (!await sow(crop))
                return outcome;
        }
    }
    return outcome;
}
