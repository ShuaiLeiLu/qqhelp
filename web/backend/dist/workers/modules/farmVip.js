import { experienceInteger as integer } from '../experience.js';
const vipLandCapacity = [0, 2, 3, 5, 6, 7, 8];
export function isLegacyVipLand(land, separateVipSlots) {
    return !separateVipSlots && (land?.vip === true || land?.isVip === true
        || (integer(land?.vip) ?? 0) > 0 || (integer(land?.isVip) ?? 0) > 0);
}
/** Preserve physical positions in full 30+8 snapshots; compact legacy lists enumerate VIP rows in order. */
function legacyVipPlots(lands) {
    const numbered = lands.slice(30, 38).some((value) => isLegacyVipLand(row(value), false));
    const plots = [];
    for (const [place, value] of (numbered ? lands.slice(30, 38) : lands.slice(0, 30)).entries()) {
        const land = row(value);
        if (!land || !isLegacyVipLand(land, false))
            continue;
        const index = numbered ? place : plots.length;
        if (index >= 8)
            continue;
        plots[index] = { ...land, cropId: land.a, cropStatus: land.b, bitmap: land.bitmap2, harvestTimes: land.j,
            plantTime: land.plantTime ?? land.q };
    }
    return plots;
}
function row(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
function validMember(home, now) {
    const user = row(home?.user);
    const expiresAt = integer(user?.last_t) ?? 0;
    if (expiresAt > 0 && expiresAt > now)
        return user;
}
/** 0x6f7c84–0x6f7ce0 reads every newland entry and retains the original array position. */
function activeVipLands(home, now) {
    if (validMember(home, now) && Array.isArray(home.newland))
        return home.newland.map(row);
}
export function workingVipLands(home, now) {
    if (Array.isArray(home.newland))
        return activeVipLands(home, now);
    if (!Array.isArray(home.farmlandStatus))
        return;
    const expiresAt = integer(row(home.user)?.last_t);
    if (expiresAt !== undefined && expiresAt > 0 && expiresAt <= now)
        return;
    const lands = legacyVipPlots(home.farmlandStatus);
    if (lands.length)
        return lands;
}
function success(reply) {
    const data = row(reply.data);
    if (reply.ok && (data?.ecode === 0 || data?.ecode === '0'))
        return data;
}
function giftDetails(data) {
    if (!Array.isArray(data.pkg))
        return '';
    const rewards = data.pkg.flatMap((value) => {
        const gift = row(value);
        if (!gift)
            return [];
        const name = typeof gift.name === 'string' ? gift.name : '';
        const amount = typeof gift.num === 'string' ? gift.num : integer(gift.num) ?? '';
        return [`${name}×${amount} `];
    });
    return rewards.join('');
}
/** 0x724190 claims both new daily gifts and then visits the old tier gifts when needed. */
async function claimVipGifts(user, tier, context) {
    let details = '';
    for (const id of [1, 2]) {
        const reply = await context.cgi.farmNewVipGift(id);
        if (!context.check(reply))
            return false;
        const data = success(reply);
        if (data) {
            details += giftDetails(data);
            context.note(`领取VIP每日礼包成功：${details}`);
        }
    }
    const claimed = String(integer(user.lv_gift) ?? 0);
    if (claimed.length === tier && /^1+$/.test(claimed))
        return true;
    for (let id = 1; id <= tier; id++) {
        const reply = await context.cgi.callNCOnce('NewVIP', { id, uIdx: 0, uinY: context.qq, uinX: '' });
        if (!context.check(reply))
            return false;
        // CgiClient sets rttMs for server replies, including rejected requests, but not for fetch exceptions.
        if (reply.rttMs !== undefined && !reply.raw.includes('已经领取')) {
            context.note(`领取VIP${id}礼包成功`);
        }
    }
    return true;
}
async function maintainVipLand(lands, tier, context) {
    const missing = (vipLandCapacity[tier] ?? 0) - lands.length;
    const { cgi, check, note } = context;
    for (let index = 0; index < missing; index++) {
        const reply = await cgi.callNCOnce('OpenVIPLand', { id: 0, uIdx: 0, uinY: context.qq });
        if (!check(reply))
            return false;
        if (success(reply))
            note('扩建VIP土地成功');
        if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil)
            return false;
    }
    // 0x72c294 reads OpenVIPLand once, after expansion and before visiting the first slot.
    if (!context.upgradeEnabled())
        return true;
    for (const [index, land] of lands.entries()) {
        if (!land)
            continue;
        const level = 'level' in land ? integer(land.level) : 0;
        if (level === undefined || level < 0)
            continue;
        for (let next = level + 1; next <= 3; next++) {
            const reply = await cgi.farmUpgradeVipLand(index + 1);
            if (!check(reply))
                return false;
            const data = success(reply);
            if (!data)
                return true;
            const confirmedLevel = integer(data.level);
            const levelText = typeof data.level === 'string' || typeof data.level === 'number' ? String(data.level) : '';
            // 0x72c442 adds one to the request id again when formatting the desktop log.
            note(`升级[V${index + 2}]号地到 ${levelText} 级`);
            // A missing level reads as zero in the desktop getter. Keep the original attempt bound.
            if ('level' in data && (confirmedLevel === undefined || confirmedLevel >= 3))
                break;
        }
    }
    return true;
}
export async function runFarmVipDaily(context) {
    const home = row(context.home);
    const user = validMember(home, context.now);
    if (!home || !user)
        return true;
    const tier = integer(user.vip) ?? 0;
    if (!await claimVipGifts(user, tier, context))
        return false;
    // 0x72c644 opens missing slots before 0x72c294 upgrades slots from the same home snapshot.
    if (!Array.isArray(home.newland))
        return true;
    return maintainVipLand(home.newland.map(row), tier, context);
}
