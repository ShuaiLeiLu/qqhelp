import { experienceInteger as integer, experienceReply } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64 } from './ranchInventoryFields.js';
export const EMPTY_FRIEND_TRIBUTE_COUNT = { uid: '', day: '', count: 0 };
function record(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
/** 0x6eded0 applies hard exclusions before the independent override tests. */
export function canStealFriendCrop(land, crop, options, fedDog, belongsToFarm20) {
    if (!crop || (options.noRedLand && integer(land.bitmap2) === 1))
        return false;
    if (crop.organicSeed && crop.level === 0 && crop.totalGrowSeconds !== undefined && crop.totalGrowSeconds < 28_800)
        return false;
    return crop.id === 40
        || (options.alwaysDq && (crop.seedCouponPrice ?? 0) > 0)
        || (options.always20 && belongsToFarm20())
        || (options.noStealByValue ? crop.sellPrice >= options.noStealByValueMin : !options.isDog || !fedDog);
}
export function friendHasFedDog(value) {
    const dog = record(value);
    return (integer(dog?.dogId) ?? 0) > 0
        && dog?.isHungry !== true
        && dog?.isHungry !== 'true'
        && (integer(dog?.isHungry) ?? 0) === 0;
}
/** 0x6f1c78 restricts tribute by items[31].itemId. */
export function canOfferFriendTribute(items, onlyXianHuang, onlyTuDiGong) {
    const id = farmTributeDeity(items)?.id;
    if (id === undefined)
        return false;
    return (!onlyXianHuang && !onlyTuDiGong) || (onlyXianHuang && id === 92004) || (onlyTuDiGong && id === 92002);
}
const TRIBUTE_DEITIES = ['小仙女', '土地公公', '财神爷', '仙皇'];
/** 0x6f1c78 reads decoration slot 31 and resolves four deity IDs. */
export function farmTributeDeity(items) {
    const slot = Array.isArray(items) ? items[31] : record(items)?.['31'];
    const id = ranchInventoryInt32(record(slot)?.itemId);
    const name = TRIBUTE_DEITIES[id - 92001];
    if (name)
        return { id, name };
}
/** 0x7411b4 selects the first seed with the largest positive count. */
export function readFriendSeasonSeeds(reply) {
    const list = experienceReply(reply)?.seedList;
    if (!Array.isArray(list))
        return undefined;
    const ids = new Set();
    const orderedIds = [];
    let weekId;
    let highestCount = 0;
    for (const value of list) {
        const row = record(value);
        const id = integer(row?.id);
        orderedIds.push(id !== undefined && id > 0 ? id : undefined);
        if (id === undefined || id <= 0)
            continue;
        ids.add(id);
        const count = integer(row?.count) ?? 0;
        if (count > highestCount) {
            highestCount = count;
            weekId = id;
        }
    }
    return { ids, orderedIds, weekId };
}
/** 0x6fa518 and 0x74792c try the configured slot, then rotate from the week seed, then scan the bag. */
export function seasonPlantingOrder(season, bagIds, options) {
    if (!season)
        return [];
    const { orderedIds, ids, weekId } = season;
    const preferred = options.hbFirstSeed ? orderedIds[Number(options.hbFirstSeedIdx) - 1] : undefined;
    const weekIndex = weekId === undefined ? -1 : orderedIds.indexOf(weekId);
    const weekly = weekIndex < 0 ? [] : [...orderedIds.slice(weekIndex), ...orderedIds.slice(0, weekIndex)];
    const inBag = Array.from(bagIds).filter((id) => ids.has(id));
    return [...new Set([preferred, ...weekly, ...inBag])].filter((id) => id !== undefined);
}
/** 0x6eded0 filters seasonal crops. 0x6ee42e also permits a seasonal-only batch. */
export function friendSeasonCropAllowed(id, rawSeasonFlag, seeds, limitReplies, options) {
    const seasonal = seeds?.ids.has(id) ?? ((integer(rawSeasonFlag) ?? 0) > 0);
    if (!seasonal)
        return !options.noScrounge;
    return !options.hbNoScroungeSeed && limitReplies < 3 && (!options.hbOnlyWeekSeed || id === seeds?.weekId);
}
export function farmFriendReplyContains(reply, marker) {
    if (reply.raw.includes(marker))
        return true;
    const rows = Array.isArray(reply.data) ? reply.data : [reply.data];
    return rows.some((value) => {
        const row = record(value);
        return [value, row?.direction, row?.msg, row?.errorContent].some((part) => typeof part === 'string' && part.includes(marker));
    });
}
/** 0x6ec905 increments +0x224 for this reply text, not for a successful harvest. */
export function hasFriendSeasonLimit(reply) {
    return farmFriendReplyContains(reply, '节气种子偷取已到上限');
}
/** 0x6f1935 only counts a negative cost as a completed tribute. */
export function friendTributeCoins(reply) {
    if (!reply.ok || reply.notFriend || reply.authExpired || reply.banUntil || reply.freqCooldownUntil)
        return 0n;
    const cost = ranchInventoryInt64(record(reply.data)?.cost);
    return cost < 0n ? -cost : 0n;
}
/** 0x6ef96c recognizes code 1, and 0x6f4758 reads the outcome by farmlandIndex. */
export function readFriendCropSteal(reply, places) {
    const results = new Map();
    if (!reply.ok || reply.notFriend || reply.authExpired || reply.banUntil || reply.freqCooldownUntil)
        return results;
    const rows = Array.isArray(reply.data) ? reply.data : [reply.data];
    for (const value of rows) {
        const row = record(value);
        if (!row)
            continue;
        const index = integer(row.farmlandIndex);
        if (index === undefined || !places.includes(index))
            continue;
        const previous = results.get(index);
        const status = record(row.status);
        const land = { ...previous?.land };
        for (const [field, key] of [['output', 'k'], ['leavings', 'm'], ['min', 'l'], ['cropStatus', 'b']]) {
            const value = integer(status?.[field] ?? row[`status.${field}`]);
            if (value !== undefined && value >= 0)
                land[key] = value;
        }
        const thief = status?.thief ?? row['status.thief'];
        if (typeof thief === 'string')
            land.n = thief;
        const confirmed = integer(row.code) === 1;
        const direction = confirmed && typeof row.direction === 'string'
            ? row.direction.replace(/<[^>]*>/g, '').replace(/\s+/g, ' ').trim()
            : previous?.message;
        results.set(index, { confirmed: confirmed || previous?.confirmed === true, land, message: direction });
    }
    return results;
}
