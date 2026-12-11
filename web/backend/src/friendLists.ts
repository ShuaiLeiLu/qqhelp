export type FriendWhiteListId = number | string;

export interface FriendsLists {
  /** Numeric entries are legacy QQ numbers. Strings are exact game UIDs. */
  white: FriendWhiteListId[];
  bless: (number | string)[];
  gift: number[];
}

export const EMPTY_FRIEND_LISTS: FriendsLists = { white: [], bless: [], gift: [] };

export function friendInWhiteList(list: ReadonlySet<FriendWhiteListId>, qq: string | number, uid: string): boolean {
  const qqNumber = Number(qq);
  return list.has(uid) || (Number.isSafeInteger(qqNumber) && qqNumber > 0 && list.has(qqNumber));
}

export function preserveLongFriendId(key: string, value: unknown, context?: { source: string }): unknown {
  if ((key === 'uId' || key === 'uin' || key === 't') && typeof value === 'number' && !Number.isSafeInteger(value)
      && context && /^[1-9]\d*$/.test(context.source)) {
    return context.source;
  }
  return value;
}
