import { isRetryableError } from '../../qq/cgi.js';
import { desktopEcode, experienceInteger as integer, experienceReply } from '../experience.js';
const openingPrices = [
    0, 5000, 8000, 12000, 16000, 20000, 25000, 30000, 35000,
    41000, 47000, 53000, 60000, 67000, 74000, 81000, 88000, 95000,
    103000, 112000, 122000, 133000, 145000, 158000, 172000, 187000, 203000,
    220000, 238000, 257000, 277000, 298000, 320000, 343000, 367000, 392000,
];
const thirdTierBottles = [
    1000, 1100, 1200, 1300, 1400, 1500, 1700, 1900, 2100,
    2300, 2500, 2700, 3000, 3300, 3600, 3900, 4200, 4500,
];
function interrupted(reply) {
    return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
}
function writeStatus(reply) {
    const code = desktopEcode(reply);
    if (code === undefined || isRetryableError(reply.data))
        return 'unknown';
    if (code !== '0')
        return 'rejected';
    return experienceReply(reply) ? 'confirmed' : 'unknown';
}
/** 0x72627b–0x726532 use the total upgrade slots of each 18-plot group. */
function canUpgrade(home, levelKey) {
    const level = integer(home[levelKey]);
    const bottles = integer(home.vt2464);
    if (level === undefined || level < 0 || level >= 54 || bottles === undefined)
        return false;
    if (level < 18)
        return bottles >= 100 + 10 * level;
    const threeColor = integer(home.vt2173);
    if (threeColor === undefined)
        return false;
    if (level < 36) {
        const step = level - 18;
        return bottles >= 300 + 30 * step && threeColor >= 50 * (step + 1);
    }
    const step = level - 36;
    const sevenColor = integer(home.vt2174);
    return bottles >= thirdTierBottles[step] && threeColor >= 100 * (step + 1)
        && sevenColor !== undefined && sevenColor >= 50 * (step + 1);
}
export async function upgradeDesktopMagicLands(ctx, first) {
    const home = experienceReply(first);
    if (desktopEcode(first) !== '0' || !home || !Array.isArray(home.land))
        return first;
    for (const [type, key] of [[2, 'landlevel2'], [1, 'landlevel']]) {
        if (!ctx.active())
            break;
        if (!canUpgrade(home, key))
            continue;
        const reply = await ctx.cgi.callNCOnce('NCPMUpgradeLand', { type });
        if (interrupted(reply) || !ctx.active())
            return reply;
        const status = writeStatus(reply);
        if (status === 'unknown')
            return ctx.cgi.getMagicLand();
        if (status === 'confirmed')
            ctx.onAction('升级魔法土地', '魔法土地升级成功');
    }
    return first;
}
/** 0x7298c0 starts at the land array length plus one, then 0x726a34 checks the exact slot price. */
export async function openDesktopMagicLands(ctx, first) {
    const home = experienceReply(first);
    const level = integer(home?.level);
    let balance = ctx.coupon;
    if (desktopEcode(first) !== '0' || !home || !Array.isArray(home.land) || level === undefined || level < 1 || balance === undefined || balance < 0)
        return first;
    const capacity = level >= 15 ? 36 : ctx.catalog.magicPoolLandCount(level);
    if (capacity === undefined)
        return first;
    let changed = false;
    for (let id = home.land.length + 1; id <= capacity && ctx.active(); id++) {
        const price = openingPrices[id - 1];
        if (price > balance)
            break;
        const reply = await ctx.cgi.callNCOnce('NCMPOpenLand', { id, type: 1 });
        if (interrupted(reply))
            return reply;
        if (!ctx.active())
            return first;
        const status = writeStatus(reply);
        if (status === 'unknown') {
            ctx.onBalance(undefined);
            return ctx.cgi.getMagicLand();
        }
        if (status === 'rejected')
            continue;
        changed = true;
        balance -= price;
        ctx.onBalance(balance);
        ctx.onAction('开垦魔法土地', `魔法池开[${id}]号地成功 点券-${price}`);
    }
    return changed && ctx.active() ? ctx.cgi.getMagicLand() : first;
}
