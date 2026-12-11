import type { CgiReply } from '../../qq/cgi.js';
import { desktopJsonKeyHash } from '../../qq/desktopJsonKey.js';
import { ranchInventoryInt64, ranchTextIsZero } from './ranchInventoryFields.js';
import type { CropInfo } from '../../qq/gamedata.js';
import { experienceInteger, experienceReply, expToLevel } from '../experience.js';
import { orderDesktopLevels } from './desktopListOrder.js';
import { ordinaryCropMaturesAt } from './farmOutput.js';
import { friendHasFedDog } from './friendCrops.js';

export interface FarmFriend {
  uid: string;
  qq: string;
  nick: string;
  farmLevel: number;
}

export interface FarmFriendLandSnapshot {
  lands: readonly unknown[];
  observedAt: number;
  fedDog: boolean;
  nativeHarvestTimes?: readonly (number | null)[];
}

export interface FarmFriendPondSnapshot {
  fish: readonly unknown[];
  observedAt: number;
  nativeHarvestTimes?: readonly (number | null)[];
}

export interface FriendListTiming {
  at: number | null;
  whenDue: string;
  suffix?: string;
}

export type FarmFriendSnapshot = FarmFriendLandSnapshot | FarmFriendPondSnapshot;

export interface FarmFriendObservationStore {
  load(actor: string): Array<{ uid: string; snapshot: FarmFriendSnapshot }>;
  save(actor: string, uid: string, snapshot: FarmFriendSnapshot): void;
  remove(actor: string, uid: string): void;
}

const DAY_SECONDS = 86_400;
const cleanupThresholds = new Map([
  ['删除12个月没收种菜好友', 365],
  ['删除6个月没收种菜好友', 183],
  ['删除3个月没收种菜好友', 91],
  ['删除1个月没收种菜好友', 30],
]);

function record(value: unknown): Record<string, unknown> | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Record<string, unknown>;
}

export function farmFriendId(value: unknown): string | undefined {
  if (typeof value === 'string' && /^[1-9]\d*$/.test(value)) return value;
  if (typeof value === 'number' && Number.isSafeInteger(value) && value > 0) return String(value);
}

function rosterLevel(value: unknown): number {
  const exp = typeof value === 'string' && /^-?\d+$/.test(value) ? BigInt(value) : BigInt(experienceInteger(value) ?? 0);
  const signed = Number(BigInt.asIntN(32, exp));
  // 0x6f102e adds 25 in a signed register before division and square root.
  // Overflow produces a zero initial level; the native correction then advances it once.
  if (signed > 0x7fffffff - 25) return 1;
  return expToLevel(signed);
}

export function parseFarmFriendRoster(roster: unknown, selfUid: string, selfQq: string, existing: readonly FarmFriend[] = []): FarmFriend[] {
  if (!Array.isArray(roster)) return [];
  const friends = [...existing];
  // 0x6fdd18 searches both 64-bit identifiers for the incoming game UID.
  const knownIds = new Set(existing.flatMap(({ uid, qq }) => [uid, qq]));
  for (const row of roster) {
    if (!row || typeof row !== 'object') continue;
    const uid = farmFriendId(row.uId);
    const qq = farmFriendId(row.uin);
    // 0x6fd95c compares the incoming uId with the actor's game UID.
    const isSelf = selfUid ? uid === selfUid : qq === selfQq;
    if (!uid || !qq || isSelf || knownIds.has(uid)) continue;
    const farmLevel = rosterLevel(row.exp);
    const nick = String(row.userName ?? '');
    friends.push({ uid, qq, nick, farmLevel });
    knownIds.add(uid);
    knownIds.add(qq);
  }
  // 0x6fd898 sorts the same farm roster used by the first traversal and GetHelp.
  return orderDesktopLevels(friends, ({ farmLevel }) => farmLevel);
}

export function farmSmallHandStatus(reply: CgiReply): Record<string, unknown> | undefined {
  if (!reply.ok || reply.authExpired || reply.banUntil || reply.freqCooldownUntil) return undefined;
  return record(record(reply.data)?.status);
}

export function farmSmallHandFriend(status: Record<string, unknown> | undefined, uid: string): Record<string, unknown> | undefined {
  return status && Object.hasOwn(status, uid) ? record(status[uid]) : undefined;
}

/** The desktop JSON tree iterates descending unsigned key hashes, breaking collisions by ordinal key. */
export function nativeSmallHandFriends<T extends { uid: string }>(friends: readonly T[], status: Record<string, unknown>): T[] {
  return friends.flatMap((friend) => {
    if (!Object.hasOwn(status, friend.uid)) return [];
    return [{ friend, hash: desktopJsonKeyHash(friend.uid) }];
  }).sort((a, b) => b.hash - a.hash || Number(a.friend.uid > b.friend.uid) - Number(a.friend.uid < b.friend.uid))
    .map(({ friend }) => friend);
}

export function farmFriendCleanupThreshold(setting: string): number | undefined {
  return cleanupThresholds.get(setting);
}

export function farmFriendActivityTime(row: Record<string, unknown> | undefined): number | undefined {
  if (!row) return undefined;
  const value = row.last;
  if (typeof value === 'number') {
    // The desktop integer getter rounds a floating-point midpoint to the even integer.
    const lower = Math.floor(value);
    const seconds = value - lower === 0.5 && lower % 2 === 0 ? lower : Math.round(value);
    return Number.isSafeInteger(seconds) ? seconds : undefined;
  }
  if (typeof value === 'boolean') return Number(value);
  if (typeof value !== 'string') return 0;
  // The getter accepts leading ASCII spaces and signed decimal or hexadecimal text.
  const match = /^ *([+-]?)(?:(?:0?x|\$)([0-9a-f]+)|(\d+))$/i.exec(value);
  if (!match || match[0].length !== value.length) return 0;
  const magnitude = match[2] ? Number.parseInt(match[2], 16) : Number(match[3]);
  if (Number.isSafeInteger(magnitude)) return match[1] === '-' ? -magnitude : magnitude;
}

export function farmFriendActivityDays(row: Record<string, unknown> | undefined, now: number): number | undefined {
  const last = farmFriendActivityTime(row);
  if (last !== undefined) return farmFriendElapsedDays(last, now);
}

export function farmFriendElapsedDays(last: number, now: number): number {
  // The native cache converts signed Unix seconds, then compares absolute whole days.
  return Math.floor(Math.abs(now - last) / DAY_SECONDS);
}

/** 0x7400f4 only forwards new requests initiated by the other farm. */
export function parseFarmFriendInvites(reply: CgiReply): Array<{ fuin: string; t: string | number }> | undefined {
  if (!reply.ok || reply.authExpired || reply.banUntil || reply.freqCooldownUntil) return undefined;
  const data = record(reply.data);
  if (!data || !ranchTextIsZero(data.ecode) || !Array.isArray(data.list)) return undefined;
  return data.list.flatMap((entry) => {
    const row = record(entry);
    if (ranchInventoryInt64(row?.owner) !== 2n || ranchInventoryInt64(row?.status) !== 0n) return [];
    const fuin = farmFriendId(row?.uin);
    if (!fuin) return [];
    const t = ranchInventoryInt64(row?.t);
    return [{ fuin, t: t === 0n ? 0 : t.toString() }];
  });
}

export function farmFriendLandSnapshot(reply: CgiReply, owner: string, observedAt: number): FarmFriendLandSnapshot | undefined {
  if (reply.notFriend || reply.banUntil || reply.freqCooldownUntil) return undefined;
  const data = experienceReply(reply);
  const returnedOwner = record(data?.user)?.uId;
  if (returnedOwner !== undefined && farmFriendId(returnedOwner) !== owner) return undefined;
  if (Array.isArray(data?.farmlandStatus)) {
    return { lands: data.farmlandStatus, observedAt, fedDog: friendHasFedDog(data.dog) };
  }
}

export function freshFriendLand(snapshot: FarmFriendLandSnapshot | undefined, now: number): snapshot is FarmFriendLandSnapshot {
  return snapshot !== undefined && Math.abs(now - snapshot.observedAt) < DAY_SECONDS;
}

interface FarmFriendMaturityOptions {
  uid: string;
  actor: string;
  crop: (id: number) => CropInfo | undefined;
  canSteal: (land: Record<string, unknown>, crop: CropInfo) => boolean;
}

/** 0x6f8390 stores the selected crop and retry deadline independently. */
export function farmFriendLandTiming(snapshot: FarmFriendLandSnapshot, options: FarmFriendMaturityOptions) {
  const retryDelay = (60 + Number(BigInt(options.uid) % 60n)) * 60;
  let earliestMaturity = Infinity;
  let retryAt = Infinity;
  let fallbackMaturity: number | undefined;
  let firstMaturity: number | undefined;
  let earliestLand: Record<string, unknown> | undefined;
  let fallbackLand: Record<string, unknown> | undefined;
  for (const [index, value] of snapshot.lands.entries()) {
    const land = record(value);
    const id = experienceInteger(land?.a);
    const stage = experienceInteger(land?.b);
    if (!land || id === undefined || id < 0 || (id > 0 && (stage === undefined || stage < 0))) return undefined;
    if (id === 0) {
      retryAt = snapshot.observedAt + retryDelay;
      continue;
    }
    const crop = options.crop(id);
    const matureAt = snapshot.nativeHarvestTimes?.[index] ?? ordinaryCropMaturesAt(land, crop);
    if (!crop || matureAt === undefined) return undefined;
    if (index === 0) firstMaturity = matureAt;
    if (stage === 0) {
      if (matureAt < retryAt) retryAt = snapshot.observedAt + retryDelay;
      continue;
    }
    const yieldCount = experienceInteger(land.m) ?? 0;
    const exhausted = yieldCount > 0 && (experienceInteger(land.l) ?? 0) >= yieldCount;
    if (stage === 7 || (stage === 6 && (exhausted || alreadyStoleFriendCrop(land, options.actor)))) {
      if (matureAt >= retryAt) continue;
      fallbackMaturity = matureAt;
      fallbackLand = land;
      const seasons = crop.harvestNum ?? 1;
      const season = (experienceInteger(land.j) ?? 0) + 1;
      if (season < seasons) {
        if (crop.totalGrowSeconds === undefined || crop.matureSeconds === undefined) return undefined;
        const repeatSeconds = (crop.totalGrowSeconds - crop.matureSeconds) / (seasons - 1);
        retryAt = snapshot.observedAt + Math.trunc(repeatSeconds / 3);
      } else {
        retryAt = snapshot.observedAt + retryDelay;
      }
    } else if (matureAt < earliestMaturity && (stage !== 6 || options.canSteal(land, crop))) {
      earliestMaturity = matureAt;
      earliestLand = land;
    }
  }
  const hasAvailableCrop = Number.isFinite(earliestMaturity);
  return {
    maturity: hasAvailableCrop ? earliestMaturity : fallbackMaturity ?? firstMaturity ?? null,
    selectedLand: earliestLand ?? fallbackLand ?? record(snapshot.lands[0]),
    retryAt: Number.isFinite(retryAt) ? retryAt : null,
    hasAvailableCrop,
  };
}

/** 0x75af74–0x75b0b4 renders the selected land once its time has passed. */
export function farmFriendListTiming(timing: ReturnType<typeof farmFriendLandTiming>, actor: string): FriendListTiming | undefined {
  if (!timing?.selectedLand) return;
  const land = timing.selectedLand;
  const stage = experienceInteger(land.b);
  const crop = experienceInteger(land.a);
  const yieldCount = experienceInteger(land.m) ?? 0;
  const whenDue = alreadyStoleFriendCrop(land, actor) ? '已摘取'
    : stage === 6 && yieldCount > 0 && (experienceInteger(land.l) ?? 0) >= yieldCount ? '已摘光'
    : crop === 0 ? '空地' : stage === 7 ? '已收获' : '已熟';
  return { at: timing.maturity, whenDue };
}

export function farmFriendMaturity(snapshot: FarmFriendLandSnapshot, options: FarmFriendMaturityOptions): number | null | undefined {
  return farmFriendLandTiming(snapshot, options)?.maturity;
}

export function farmFriendCleanupAge(
  snapshot: FarmFriendLandSnapshot, options: FarmFriendMaturityOptions & { now: number; activityDays: number },
): number | undefined {
  const selected = farmFriendMaturity(snapshot, options);
  if (selected === undefined) return undefined;
  if (selected === null) return options.activityDays;
  return Math.min(options.activityDays, Math.floor(Math.abs(options.now - selected) / DAY_SECONDS));
}

/** 0x6feb3a–0x6fee28 handles help and land first, then the fish and tribute branches. */
export function farmSmallHandWork(
  row: Record<string, unknown> | undefined,
  options: { landReadAt?: number; fishReadAt?: number; helping: boolean; tribute: boolean;
    landEnabled: boolean; fishEnabled: boolean; emptyLand: boolean },
): Array<'land' | 'fish'> {
  if (!row) return [];
  const newer = (key: string, readAt: number | undefined) => (experienceInteger(row[key]) ?? 0) > (readAt ?? 0);
  const help = options.helping && (experienceInteger(row['2']) === 1 || experienceInteger(row['3']) === 1);
  if (options.landEnabled && (help || newer('1', options.landReadAt) || options.emptyLand)) return ['land'];
  const work: Array<'land' | 'fish'> = [];
  if (options.fishEnabled && newer('6', options.fishReadAt)) work.push('fish');
  if (options.tribute && newer('7', options.landReadAt)) work.push('land');
  return work;
}

export function alreadyStoleFriendCrop(land: Record<string, unknown>, actor: string): boolean {
  return actor.length > 0 && typeof land.n === 'string' && land.n.includes(actor);
}

/** 0x7699a2 calls 0x6f2e74 to check crop maturity between small-hand requests. */
export function friendCropMaturesBy(
  lands: readonly unknown[],
  actor: string,
  crop: (id: number) => CropInfo | undefined,
  after: number,
  now: number,
  eligible?: (land: Record<string, unknown>, crop: CropInfo) => boolean,
  nativeHarvestTimes?: readonly (number | null)[],
): boolean {
  return lands.some((value, index) => {
    const land = record(value);
    if (!land || alreadyStoleFriendCrop(land, actor)) return false;
    const cid = experienceInteger(land.a) ?? 0;
    const stage = experienceInteger(land.b) ?? 0;
    if (cid <= 0 || stage < 1 || stage > 6) return false;
    const total = experienceInteger(land.m) ?? 0;
    if (stage === 6 && total > 0 && (experienceInteger(land.l) ?? 0) >= total) return false;
    const info = crop(cid);
    const readyAt = nativeHarvestTimes?.[index] ?? ordinaryCropMaturesAt(land, info);
    return readyAt !== undefined && readyAt > after && readyAt <= now && (!eligible || (info !== undefined && eligible(land, info)));
  });
}
