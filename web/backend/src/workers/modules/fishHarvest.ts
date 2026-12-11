import type { CgiReply } from '../../qq/cgi.js';
import type { FishInfo } from '../../qq/gamedata.js';
import { experienceInteger as integer, experienceReply } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64 } from './ranchInventoryFields.js';

export function desktopFishRows(
  fish: readonly Record<string, unknown>[],
  catalog: (id: number) => FishInfo | undefined,
  now: number,
) {
  const stages = ['空闲', '鱼苗', '成长期', '成熟期', '可收获'];
  return fish.map((row, index) => {
    const fid = Math.max(0, integer(row.fid) ?? 0);
    const stage = integer(row.g) ?? 0;
    const slot = integer(row.i);
    const info = fid > 0 ? catalog(fid) : undefined;
    const planted = integer(row.p);
    const duration = info?.growthSeconds?.[2];
    const ripeIn = fid > 0 && stage === 4 ? 0
      : planted !== undefined && planted > 0 && duration !== undefined ? Math.max(0, planted + duration - now) : null;
    return {
      slot: slot !== undefined && slot >= 0 ? slot + 1 : index + 1,
      fid,
      name: fid > 0 ? info?.name ?? `鱼苗#${fid}` : '空位',
      stage: stages[stage] ?? `阶段${stage}`,
      ripeIn,
    };
  });
}

/** The desktop's automatic batch uses the amount field o from the native fish snapshot. */
export function desktopFishHarvestSlots(
  fish: readonly Record<string, unknown>[],
  keepRare: boolean,
  rare: (fid: number) => boolean | undefined,
): number[] {
  const slots = new Set<number>();
  for (const row of fish) {
    const slot = integer(row.i);
    const fid = integer(row.fid);
    if (slot === undefined || slot < 0 || fid === undefined || fid <= 0 || ranchInventoryInt32(row.o) <= 0) continue;
    if (keepRare && rare(fid) !== false) continue;
    slots.add(slot);
  }
  return [...slots];
}

/** 0x6d6fdf handles one harvest record or an array in reply order. */
export function fishHarvestReceipts(reply: CgiReply, catalog: (id: number) => FishInfo | undefined) {
  if (!reply.ok || reply.authExpired || reply.banUntil || reply.freqCooldownUntil) return [];
  const rows = Array.isArray(reply.data) ? reply.data : [reply.data];
  return rows.flatMap(row => {
    if (ranchInventoryInt64(row?.code) !== 1n) return [];
    const fish = catalog(ranchInventoryInt32(row.fid));
    const amount = ranchInventoryInt32(row.o);
    return [{ fish, amount, value: Math.imul(fish?.sellPrice ?? 0, amount), exp: ranchInventoryInt32(row.exp) }];
  });
}

export function confirmedFishHarvest(reply: CgiReply, requested: readonly number[]): number[] {
  if (!reply.ok || reply.authExpired || reply.banUntil || reply.freqCooldownUntil) return [];
  const results = Array.isArray(reply.data) ? reply.data : [experienceReply(reply)];
  const confirmed = new Set<number>();
  for (const row of results) {
    const code = integer(row?.code);
    const error = integer(row?.ecode);
    if (error !== undefined && error !== 0) continue;
    if (code !== 1 && !(code === undefined && (integer(row?.fid) ?? 0) > 0)) continue;
    const slot = integer(row?.index) ?? (requested.length === 1 ? requested[0] : undefined);
    if (slot !== undefined && requested.includes(slot)) confirmed.add(slot);
  }
  return [...confirmed];
}

function* observedFriendFish(
  fish: readonly unknown[],
  actor: string,
  catalog: (id: number) => FishInfo | undefined,
  nativeHarvestTimes?: readonly (number | null)[],
) {
  for (const [index, value] of fish.entries()) {
    if (!value || typeof value !== 'object') continue;
    const row = value as Record<string, unknown>;
    const slot = integer(row.i);
    const fid = integer(row.fid);
    if (slot === undefined || slot < 0 || fid === undefined || fid <= 0) continue;
    const info = catalog(fid);
    const amount = integer(row.o) ?? 0;
    const remaining = integer(row.l) ?? 0;
    const stolen = actor.length > 0 && typeof row.s === 'string' && row.s.includes(actor);
    const exhausted = amount > 0 && Math.ceil(amount * 3 / 5) >= remaining;
    const planted = integer(row.p);
    const duration = info?.growthSeconds?.[2];
    const maturity = nativeHarvestTimes?.[index]
      ?? (planted !== undefined && planted > 0 && duration !== undefined ? planted + duration : undefined);
    yield { slot, amount, remaining, maturity, unavailable: stolen || exhausted, coupon: (info?.couponPrice ?? 0) > 0 };
  }
}

function* eligibleFriendFish(
  fish: readonly unknown[], actor: string, onlyCoupon: boolean, catalog: (id: number) => FishInfo | undefined,
  nativeHarvestTimes?: readonly (number | null)[],
) {
  for (const row of observedFriendFish(fish, actor, catalog, nativeHarvestTimes)) {
    if (!row.unavailable && (!onlyCoupon || row.coupon)) yield row;
  }
}

/** 0x6f4574 retains a display candidate even when all mature fish are exhausted. */
export function desktopFriendFishSelection(
  fish: readonly unknown[], actor: string, catalog: (id: number) => FishInfo | undefined, observedAt: number,
  nativeHarvestTimes?: readonly (number | null)[],
) {
  let upcoming: { maturity: number; unavailable: boolean } | undefined;
  let last: { maturity: number; unavailable: boolean } | undefined;
  for (const { maturity, unavailable } of observedFriendFish(fish, actor, catalog, nativeHarvestTimes)) {
    if (maturity === undefined) continue;
    const row = { maturity, unavailable };
    if (maturity <= observedAt && !unavailable) return row;
    if (maturity > observedAt && (!upcoming || maturity < upcoming.maturity)) upcoming = row;
    if (!last || maturity > last.maturity) last = row;
  }
  return upcoming ?? last;
}

/** 0x6f3751 tests maturity against the time of the cached fish observations. */
export function desktopFriendFishMaturesAt(
  fish: readonly unknown[],
  actor: string,
  onlyCoupon: boolean,
  catalog: (id: number) => FishInfo | undefined,
  observedAt: number,
  after = Number.NEGATIVE_INFINITY,
  nativeHarvestTimes?: readonly (number | null)[],
): number {
  let first = Number.POSITIVE_INFINITY;
  for (const { amount, remaining, maturity } of eligibleFriendFish(fish, actor, onlyCoupon, catalog, nativeHarvestTimes)) {
    if (maturity === undefined || maturity <= after) continue;
    if (amount + remaining === 0 && Math.abs(observedAt - maturity) > 5) continue;
    first = Math.min(first, maturity);
  }
  return first;
}

export function desktopFriendFishSlots(
  fish: readonly unknown[],
  actor: string,
  onlyCoupon: boolean,
  catalog: (id: number) => FishInfo | undefined,
): number[] {
  const slots = new Set<number>();
  // 0x6ef7f2 uses the cached quantities after selecting the friend.
  for (const { slot, amount } of eligibleFriendFish(fish, actor, onlyCoupon, catalog)) {
    if (amount > 0) slots.add(slot);
  }
  return [...slots];
}

/** 0x6f4cd4 acknowledges each slot individually in either reply shape. */
export function confirmedFriendFish(reply: CgiReply, requested: readonly number[]) {
  const confirmed = new Map<number, { amount?: number; remaining?: number }>();
  if (!reply.ok || reply.notFriend || reply.authExpired || reply.banUntil || reply.freqCooldownUntil) return confirmed;
  if (reply.raw.includes('您已经收过了')) return confirmed;
  const rows = Array.isArray(reply.data) ? reply.data : [reply.data];
  for (const value of rows) {
    if (!value || typeof value !== 'object') continue;
    const row = value as Record<string, unknown>;
    const index = integer(row.index);
    if (integer(row.code) !== 1 || index === undefined || !requested.includes(index)) continue;
    const status = Array.isArray(reply.data) ? row : row.status as Record<string, unknown> | undefined;
    confirmed.set(index, {
      amount: integer(status?.o ?? row['status.o']),
      remaining: integer(status?.l ?? row['status.l']),
    });
  }
  return confirmed;
}
