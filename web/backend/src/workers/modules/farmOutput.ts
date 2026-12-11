import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import type { CropInfo } from '../../qq/gamedata.js';
import { isLegacyVipLand, workingVipLands } from './farmVip.js';

type GrowthData = Pick<CropInfo, 'matureSeconds' | 'seedLand'>;

function record(value: unknown): Record<string, unknown> | undefined {
  return value && typeof value === 'object' && !Array.isArray(value) ? value as Record<string, unknown> : undefined;
}

function integer(value: unknown): number | undefined {
  const parsed = typeof value === 'string' && /^\d+$/.test(value) ? Number(value) : value;
  return typeof parsed === 'number' && Number.isSafeInteger(parsed) ? parsed : undefined;
}

function accountId(value: unknown): string | undefined {
  if (typeof value === 'string' && /^[1-9]\d*$/.test(value)) return value;
  if (typeof value === 'number' && Number.isSafeInteger(value) && value > 0) return String(value);
}

export function nativeSeedLandBitmap(seedLand: number): number {
  return seedLand > 6 ? 99 : seedLand >= 3 ? 1 << (seedLand - 1) : seedLand;
}

/** 0x6eff24 and 0x6f8918 keep a crop in its current phase through the boundary second. */
export function cropPhaseAt(boundaries: readonly number[], elapsed: number, numerator: number, denominator: number): number {
  const index = boundaries.findIndex((seconds, position) => {
    const duration = Math.floor(seconds * numerator / denominator);
    const limit = position >= boundaries.length - 2 && duration >= 600 ? Math.floor(duration / 600) * 600 : duration;
    return elapsed <= limit;
  });
  return index + 1;
}

/** 0x6f06d5–0x6f0968 computes the ordinary land's maturity from q and bitmap2. */
export function ordinaryCropMaturesAt(land: Record<string, unknown>, crop: GrowthData | undefined): number | undefined {
  const plantedAt = integer(land.q);
  const base = crop?.matureSeconds;
  if (!plantedAt || !base || plantedAt < 0 || base < 0) return undefined;
  const bitmap = integer(land.bitmap2);
  const seedLand = crop?.seedLand;
  if (!bitmap || seedLand === undefined || seedLand < 0) return plantedAt + base;
  if (nativeSeedLandBitmap(seedLand) >= bitmap) return plantedAt + base;
  let tenMinuteBlocks: number;
  switch (bitmap) {
    case 2:
    case 4: tenMinuteBlocks = Math.floor(base * 4 / 3_000); break;
    case 8: tenMinuteBlocks = Math.floor(base * 3 / 2_400); break;
    case 16:
    case 32: tenMinuteBlocks = Math.floor(base * 18 / 15_000); break;
    default: return plantedAt + base;
  }
  return plantedAt + tenMinuteBlocks * 600;
}

/** 0x6efdc8 and 0x6f7b28 classify ordinary and VIP home status values identically. */
export function isGrowing(stage: number | undefined): boolean {
  return stage !== undefined && stage !== 0 && stage !== 6 && stage !== 7;
}

export function vipMaturesAt(land: Record<string, unknown>, crop: GrowthData | undefined): number | undefined {
  const plantedAt = integer(land.plantTime);
  const base = crop?.matureSeconds;
  if (!plantedAt || plantedAt < 0 || !base || base < 0) return undefined;
  const upgraded = (integer(land.level) ?? 0) >= 2;
  return plantedAt + (upgraded ? Math.floor(base * 4 / 3_000) * 600 : base);
}

interface FarmOutputContext {
  actor: string;
  owner?: string;
  nowSec: () => number;
  crop: (id: number) => GrowthData | undefined;
  withOrdinaryLandWrite?: (write: () => Promise<CgiReply>) => Promise<CgiReply | undefined>;
  withVipLandWrite?: (write: () => Promise<CgiReply>) => Promise<CgiReply | undefined>;
}

export async function readFarmWithOutput(
  cgi: Pick<CgiClient, 'callNCOnce'>,
  read: () => Promise<CgiReply>,
  context: FarmOutputContext,
): Promise<CgiReply> {
  const initial = await read();
  const home = initial.ok && record(initial.data);
  if (!home) return initial;
  const returnedOwner = accountId(record(home.user)?.uId);
  const actor = accountId(context.actor) ?? (context.owner === undefined ? returnedOwner : undefined);
  const owner = context.owner === undefined ? returnedOwner ?? actor : accountId(context.owner);
  if (!actor || !owner || (returnedOwner && returnedOwner !== owner)) return initial;

  // 0x6f0290–0x6f02c8 builds the ordinary records with zero-based positions.
  // 0x6f1f20 considers those records still in the growth stage after their due time.
  const lands = Array.isArray(home.farmlandStatus) ? home.farmlandStatus : [];
  const separateVipSlots = Array.isArray(home.newland);
  let refreshed = false;
  for (const [place, value] of lands.entries()) {
    const land = record(value);
    if (!land || isLegacyVipLand(land, separateVipSlots)) continue;
    const cropId = integer(land.a);
    if (!cropId || cropId < 0 || !isGrowing(integer(land.b))) continue;
    const matureAt = ordinaryCropMaturesAt(land, context.crop(cropId));
    if (matureAt === undefined || context.nowSec() <= matureAt) continue;
    const write = () => cgi.callNCOnce('SetOutPut', { place, uIdx: actor, ownerId: owner });
    const reply = context.withOrdinaryLandWrite ? await context.withOrdinaryLandWrite(write) : await write();
    if (!reply) continue;
    if (reply.authExpired) return reply;
    if (reply.banUntil || reply.freqCooldownUntil) return initial;
    refreshed ||= reply.ok;
  }

  // 0x6f81d8 scans every own VIP plot and dispatches once when any is due.
  const currentTime = context.nowSec();
  const vip = context.owner === undefined ? workingVipLands(home, currentTime) : undefined;
  const vipDue = vip?.some((land) => {
    const cropId = integer(land?.cropId) ?? 0;
    if (!land || cropId <= 0 || !isGrowing(integer(land.cropStatus))) return false;
    const matureAt = vipMaturesAt(land, context.crop(cropId));
    return matureAt !== undefined && currentTime >= matureAt;
  });
  if (vipDue) {
    const write = () => cgi.callNCOnce('SetVIPOutPut', {});
    const reply = context.withVipLandWrite ? await context.withVipLandWrite(write) : await write();
    if (reply?.authExpired) return reply;
    if (reply?.banUntil || reply?.freqCooldownUntil) return initial;
    refreshed ||= reply?.ok === true;
  }

  if (!refreshed) return initial;
  const current = await read();
  return current.ok || current.authExpired ? current : initial;
}
