import { ranchInventoryInt32, ranchInventoryInt64, ranchTextIsZero } from './ranchInventoryFields.js';
import { farmFriendId, farmSmallHandFriend, parseFarmFriendRoster } from './farmFriends.js';
/** The native WishList resolves each uId to a current friend. Older web lists store QQ numbers. */
export function resolveWishFriends(roster, list, selfUid, selfQq) {
    const byQq = new Map();
    const byUid = new Map();
    for (const { uid, qq } of parseFarmFriendRoster(roster, selfUid, selfQq)) {
        byUid.set(uid, qq);
        if (!byQq.has(qq))
            byQq.set(qq, uid);
    }
    const used = new Set();
    const friends = [];
    for (const entry of list ?? byQq.keys()) {
        const savedUid = typeof entry === 'string' && entry.startsWith('uid:') ? entry.slice(4) : undefined;
        const qq = savedUid === undefined ? farmFriendId(entry) : byUid.get(savedUid);
        const uid = savedUid ?? (qq ? byQq.get(qq) : undefined);
        if (!qq || !uid || used.has(uid))
            continue;
        used.add(uid);
        friends.push({ qq, uid });
    }
    return friends;
}
/** 0x6fee28 uses status[uid][12] to select wish work during a small-hand scan. */
export function wishScanTargets(status, friends) {
    return new Set(friends.filter(({ uid }) => {
        const flag = farmSmallHandFriend(status, uid)?.['12'];
        return flag === 1 || flag === '1';
    }).map(({ uid }) => uid));
}
/** 0x6f5cad and 0x6f6235 exclude unwished and finished gifts before the friend blessing. */
export function friendWishAcceptingBlessings(reply) {
    const home = reply.data;
    if (!reply.ok || reply.authExpired || !home || !ranchTextIsZero(home.ecode))
        return false;
    const status = ranchInventoryInt32(home.status);
    return status !== 0 && status !== 3 && status !== 4
        && ((typeof home.gift === 'string' && home.gift.length > 0) || typeof home.gift === 'number')
        && ranchInventoryInt64(home.w_num) < ranchInventoryInt64(home.max_wish);
}
