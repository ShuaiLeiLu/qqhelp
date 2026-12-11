export const EMPTY_FRIEND_LISTS = { white: [], bless: [], gift: [] };
export function friendInWhiteList(list, qq, uid) {
    const qqNumber = Number(qq);
    return list.has(uid) || (Number.isSafeInteger(qqNumber) && qqNumber > 0 && list.has(qqNumber));
}
export function preserveLongFriendId(key, value, context) {
    if ((key === 'uId' || key === 'uin' || key === 't') && typeof value === 'number' && !Number.isSafeInteger(value)
        && context && /^[1-9]\d*$/.test(context.source)) {
        return context.source;
    }
    return value;
}
