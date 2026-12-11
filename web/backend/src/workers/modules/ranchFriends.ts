import type { CgiReply } from '../../qq/cgi.js';
import { experienceInteger as integer, experienceReply, ranchExperienceLevel } from '../experience.js';
import { orderDesktopLevels } from './desktopListOrder.js';
import { ranchDesktopUnixSecond, ranchPastureReadAt } from './ranchProducts.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchRosterName } from './ranchInventoryFields.js';

export interface RanchFriend {
  uid: string;
  qq: number;
  exactQq?: string;
  nick: string;
  ranchLevel: number;
  rushIn: number | null;
}

function record(value: unknown): Record<string, unknown> | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Record<string, unknown>;
}

export function hasPasture(row: Record<string, unknown>): boolean {
  // The native JSON boolean getter treats every nonempty string (including "0") as true.
  return Boolean(row.pf);
}

/** 0x69e650 estimates the level from a signed dword, then checks the next threshold. */
export function ranchRosterLevel(row: Record<string, unknown>): number {
  return ranchExperienceLevel(ranchInventoryInt32(row.pastrueExp));
}

/** 0x69c980 admits the decoded friend Enter body by its pasture clock. */
export function readRanchFriendHome(reply: CgiReply | undefined): Record<string, unknown> | undefined {
  if (!reply || reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil
      || (reply.httpStatus !== undefined && reply.httpStatus !== 200)) return;
  const home = record(reply.data);
  if (!home || home.errorContent === '请重新登录') return;
  if (ranchPastureReadAt(home) !== undefined) return home;
  // The CGI reader already rejects a missing server clock. Cached detail and legacy reply adapters can omit it.
  if (reply.ranchFriendParsed === undefined && !Object.hasOwn(home, 'serverTime')) return experienceReply(reply);
}

/** 0x69c98d checks the pasture clock before Enter updates the friend's experience. */
export function ranchFriendEnterLevel(home: Record<string, unknown>): number | undefined {
  if (ranchPastureReadAt(home) === undefined) return;
  return ranchExperienceLevel(ranchInventoryInt32(record(home.user)?.exp));
}

export function parseRanchFriendRow(item: unknown, selfUid: string): RanchFriend | undefined {
  const row = record(item);
  if (!row || !hasPasture(row)) return;
  const uid = ranchRosterId(row.uId);
  if (!uid || uid === ranchRosterId(selfUid)) return;
  const exactQq = ranchRosterId(row.uin);
  const qq = integer(exactQq) ?? 0;
  return { uid, qq, nick: ranchRosterName(row.userName), ranchLevel: ranchRosterLevel(row), rushIn: integer(row.rushIn) ?? null,
    ...(exactQq && exactQq !== String(qq) ? { exactQq } : {}) };
}

/** 0x6a3d2c loads the pf roster, calculates its levels and orders it through 0x6a3c54. */
export function parseRanchFriends(value: unknown, selfUid: string, existing: readonly RanchFriend[] = []): RanchFriend[] {
  if (!Array.isArray(value)) return [...existing];
  const result = new Map(existing.map(friend => [friend.uid, friend]));
  for (const item of value) {
    const friend = parseRanchFriendRow(item, selfUid);
    if (friend && !result.has(friend.uid)) result.set(friend.uid, friend);
  }
  return orderDesktopLevels([...result.values()], ({ ranchLevel }) => ranchLevel);
}

export function ranchRosterId(value: unknown): string | undefined {
  // Long JSON integer tokens come from the CGI reviver with their exact digits.
  if (typeof value === 'number' && Math.abs(value) > Number.MAX_SAFE_INTEGER) return;
  const id = ranchInventoryInt64(value);
  return id > 0n ? id.toString() : undefined;
}

export function readRanchSmallHand(reply: CgiReply): Record<string, unknown> | undefined {
  if (!reply.ok || reply.authExpired || reply.banUntil || reply.freqCooldownUntil) return undefined;
  return record(record(reply.data)?.userFlag);
}

/** 0x6a43ab and 0x6a43b7 compare g with the pasture clock in Beijing Delphi calendar days. */
export function ranchSmallHandPostAt(value: unknown): number | undefined {
  const date = ranchInventoryInt64(value);
  if (!date) return;
  const seconds = (Number(date) - 25569) * 86400 - 8 * 3600;
  if (Math.abs(seconds) <= 8.64e12) return seconds;
}

/** 0x69ac18 pauses future reads when the reply reports a friend-list error. */
export function ranchReplyPausesFriendRead(reply: CgiReply): boolean {
  const data = record(reply.data);
  return typeof data?.direction === 'string' && data.direction.includes('好友列表') && ranchInventoryInt64(data.code) === 0n;
}

/** 0x6a40e0 compares b/p/t with the cached read time and compares g directly with the server date. */
export function ranchSmallHandNeedsVisit(
  hand: Record<string, unknown> | undefined,
  uid: string,
  observedAt: number,
  nowSec: number,
  options: { dejecta: boolean; mosquitoes: boolean; stealing: boolean; friendPost: boolean },
  hasRead = observedAt !== 0,
): boolean {
  if (!hand || !Object.hasOwn(hand, uid)) return false;
  const row = record(hand[uid]);
  if (!row) return false;
  const readSecond = hasRead ? ranchDesktopUnixSecond(observedAt) : 0;
  const changed = (key: 'b' | 'p' | 't') => ranchInventoryInt64(row[key]) > readSecond;
  const postDay = ranchInventoryInt64(row.g);
  const today = 25569 + Math.floor((nowSec + 8 * 3600) / 86400);
  return (options.dejecta && changed('b'))
    || (options.mosquitoes && changed('p'))
    || (options.stealing && changed('t'))
    || (postDay !== 0n && (postDay <= today ? options.friendPost : !hasRead));
}
