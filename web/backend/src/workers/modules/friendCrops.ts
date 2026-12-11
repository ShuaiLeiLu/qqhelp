import type { FarmOptions } from '../../config.js';
import type { CgiReply } from '../../qq/cgi.js';
import type { CropInfo } from '../../qq/gamedata.js';
import { experienceInteger as integer, experienceReply } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64 } from './ranchInventoryFields.js';

type CropOptions = Pick<FarmOptions, 'isDog' | 'noRedLand' | 'noStealByValue' | 'noStealByValueMin' | 'alwaysDq' | 'always20'>;
type SeasonalCropOptions = Pick<FarmOptions, 'noScrounge' | 'hbNoScroungeSeed' | 'hbOnlyWeekSeed'>;

export interface FriendSeasonSeeds {
  ids: ReadonlySet<number>;
  orderedIds: readonly (number | undefined)[];
  weekId?: number;
}

export interface FriendTributeCount {
  uid: string;
  day: string;
  count: number | string;
}

export const EMPTY_FRIEND_TRIBUTE_COUNT: FriendTributeCount = { uid: '', day: '', count: 0 };

function record(value: unknown): Record<string, unknown> | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Record<string, unknown>;
}

/** 0x6eded0 applies hard exclusions before the independent override tests. */
export function canStealFriendCrop(
  land: Record<string, unknown>,
  crop: CropInfo | undefined,
  options: CropOptions,
  fedDog: boolean,
  belongsToFarm20: () => boolean,
): boolean {
  if (!crop || (options.noRedLand && integer(land.bitmap2) === 1)) return false;
  if (crop.organicSeed && crop.level === 0 && crop.totalGrowSeconds !== undefined && crop.totalGrowSeconds < 28_800) return false;
  return crop.id === 40
    || (options.alwaysDq && (crop.seedCouponPrice ?? 0) > 0)
    || (options.always20 && belongsToFarm20())
    || (options.noStealByValue ? crop.sellPrice >= options.noStealByValueMin : !options.isDog || !fedDog);
}

export function friendHasFedDog(value: unknown): boolean {
  const dog = record(value);
  return (integer(dog?.dogId) ?? 0) > 0
    && dog?.isHungry !== true
    && dog?.isHungry !== 'true'
    && (integer(dog?.isHungry) ?? 0) === 0;
}

/** 0x6f1c78 restricts tribute by items[31].itemId. */
export function canOfferFriendTribute(items: unknown, onlyXianHuang: boolean, onlyTuDiGong: boolean): boolean {
  const id = farmTributeDeity(items)?.id;
  if (id === undefined) return false;
  return (!onlyXianHuang && !onlyTuDiGong) || (onlyXianHuang && id === 92004) || (onlyTuDiGong && id === 92002);
}

const TRIBUTE_DEITIES = ['小仙女', '土地公公', '财神爷', '仙皇'];

/** 0x6f1c78 reads decoration slot 31 and resolves four deity IDs. */
export function farmTributeDeity(items: unknown): { id: number; name: string } | undefined {
  const slot = Array.isArray(items) ? items[31] : record(items)?.['31'];
  const id = ranchInventoryInt32(record(slot)?.itemId);
  const name = TRIBUTE_DEITIES[id - 92001];
  if (name) return { id, name };
}

/** 0x7411b4 selects the first seed with the largest positive count. */
export function readFriendSeasonSeeds(reply: CgiReply): FriendSeasonSeeds | undefined {
  const list = experienceReply(reply)?.seedList;
  if (!Array.isArray(list)) return undefined;
  const ids = new Set<number>();
  const orderedIds: (number | undefined)[] = [];
  let weekId: number | undefined;
  let highestCount = 0;
  for (const value of list) {
    const row = record(value);
    const id = integer(row?.id);
    orderedIds.push(id !== undefined && id > 0 ? id : undefined);
    if (id === undefined || id <= 0) continue;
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
export function seasonPlantingOrder(season: FriendSeasonSeeds | undefined, bagIds: Iterable<number>,
  options: Pick<FarmOptions, 'hbFirstSeed' | 'hbFirstSeedIdx'>): number[] {
  if (!season) return [];
  const { orderedIds, ids, weekId } = season;
  const preferred = options.hbFirstSeed ? orderedIds[Number(options.hbFirstSeedIdx) - 1] : undefined;
  const weekIndex = weekId === undefined ? -1 : orderedIds.indexOf(weekId);
  const weekly = weekIndex < 0 ? [] : [...orderedIds.slice(weekIndex), ...orderedIds.slice(0, weekIndex)];
  const inBag = Array.from(bagIds).filter((id) => ids.has(id));
  return [...new Set([preferred, ...weekly, ...inBag])].filter((id) => id !== undefined);
}

/** 0x6eded0 filters seasonal crops. 0x6ee42e also permits a seasonal-only batch. */
export function friendSeasonCropAllowed(
  id: number,
  rawSeasonFlag: unknown,
  seeds: FriendSeasonSeeds | undefined,
  limitReplies: number,
  options: SeasonalCropOptions,
): boolean {
  const seasonal = seeds?.ids.has(id) ?? ((integer(rawSeasonFlag) ?? 0) > 0);
  if (!seasonal) return !options.noScrounge;
  return !options.hbNoScroungeSeed && limitReplies < 3 && (!options.hbOnlyWeekSeed || id === seeds?.weekId);
}

export function farmFriendReplyContains(reply: CgiReply, marker: string): boolean {
  if (reply.raw.includes(marker)) return true;
  const rows = Array.isArray(reply.data) ? reply.data : [reply.data];
  return rows.some((value) => {
    const row = record(value);
    return [value, row?.direction, row?.msg, row?.errorContent].some((part) => typeof part === 'string' && part.includes(marker));
  });
}

/** 0x6ec905 increments +0x224 for this reply text, not for a successful harvest. */
export function hasFriendSeasonLimit(reply: CgiReply): boolean {
  return farmFriendReplyContains(reply, '节气种子偷取已到上限');
}

/** 0x6f1935 only counts a negative cost as a completed tribute. */
export function friendTributeCoins(reply: CgiReply): bigint {
  if (!reply.ok || reply.notFriend || reply.authExpired || reply.banUntil || reply.freqCooldownUntil) return 0n;
  const cost = ranchInventoryInt64(record(reply.data)?.cost);
  return cost < 0n ? -cost : 0n;
}

type CropStealResult = { confirmed: boolean; land: Record<string, unknown>; message?: string };

/** 0x6ef96c recognizes code 1, and 0x6f4758 reads the outcome by farmlandIndex. */
export function readFriendCropSteal(reply: CgiReply, places: readonly number[]): Map<number, CropStealResult> {
  const results = new Map<number, CropStealResult>();
  if (!reply.ok || reply.notFriend || reply.authExpired || reply.banUntil || reply.freqCooldownUntil) return results;
  const rows = Array.isArray(reply.data) ? reply.data : [reply.data];
  for (const value of rows) {
    const row = record(value);
    if (!row) continue;
    const index = integer(row.farmlandIndex);
    if (index === undefined || !places.includes(index)) continue;
    const previous = results.get(index);
    const status = record(row.status);
    const land = { ...previous?.land };
    for (const [field, key] of [['output', 'k'], ['leavings', 'm'], ['min', 'l'], ['cropStatus', 'b']] as const) {
      const value = integer(status?.[field] ?? row[`status.${field}`]);
      if (value !== undefined && value >= 0) land[key] = value;
    }
    const thief = status?.thief ?? row['status.thief'];
    if (typeof thief === 'string') land.n = thief;
    const confirmed = integer(row.code) === 1;
    const direction = confirmed && typeof row.direction === 'string'
      ? row.direction.replace(/<[^>]*>/g, '').replace(/\s+/g, ' ').trim()
      : previous?.message;
    results.set(index, { confirmed: confirmed || previous?.confirmed === true, land, message: direction });
  }
  return results;
}
