import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import type { GameData } from '../../qq/gamedata.js';
import { experienceInteger as integer } from '../experience.js';
import { readFriendSeasonSeeds, type FriendSeasonSeeds } from './friendCrops.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchTextIsZero } from './ranchInventoryFields.js';
import { selectStorageRows, storageSelectionKey, storageWriteStatus, type StorageSelectionItem } from './storageSelection.js';

interface FruitStorageRow extends StorageSelectionItem { state: string }

/** 0x747164 submits the first 999 before the remainder and returns the first batch's result. */
export async function sellTimeFruitBatches(cgi: CgiClient, id: number, quantity: number,
  active: () => boolean, onConfirmed?: (data: Record<string, unknown>, quantity: number) => void) {
  let firstConfirmed = false;
  let allConfirmed = true;
  for (let remaining = quantity; remaining > 0 && active(); remaining -= 999) {
    const count = Math.min(remaining, 999);
    const reply = await cgi.farmTimeSellCrop(id, count);
    const data = reply.data as Record<string, unknown> | null;
    if (!active() || reply.authExpired || reply.banUntil || reply.freqCooldownUntil || !data || typeof data !== 'object'
      || isRetryableError(data) || ranchInventoryInt64(data.ecode) === -10000n) return { firstConfirmed, allConfirmed: false, stopped: reply };
    const confirmed = reply.ok && ranchTextIsZero(data.ecode);
    if (remaining === quantity) firstConfirmed = confirmed;
    if (confirmed) onConfirmed?.(data, count);
    else allConfirmed = false;
  }
  return { firstConfirmed, allConfirmed: allConfirmed && quantity > 0 && active() };
}

export function readFarmFruitRows(data: unknown, game: Pick<GameData, 'crop' | 'cropShopTags'>, buyway?: 1) {
  const value = (data as Record<string, unknown> | null)?.crop;
  if (!Array.isArray(value)) return;
  const counts = new Map<number, number>();
  return value.flatMap((entry) => {
    const row = entry as Record<string, unknown> | null;
    const id = ranchInventoryInt32(row?.cId ?? row?.id);
    if (!row || id <= 0) return [];
    const amount = ranchInventoryInt32(row.amount);
    const occurrence = counts.get(id) ?? 0;
    counts.set(id, occurrence + 1);
    const meta = game.crop(id);
    const lock = ranchInventoryInt64(row.isLock);
    return [{
      id, num: amount, name: String(meta?.name ?? row.cName ?? row.name ?? `作物#${id}`),
      ...(occurrence && { occurrence }),
      price: meta?.sellPrice ?? integer(row.price) ?? 0, level: meta?.level ?? integer(row.level) ?? 0,
      // Both partitions in 0x6ff420 apply the catalogue default only to lock code 0.
      state: lock === 1n || (lock === 0n && meta?.seedLocked === true) ? '已锁定' : '可出售',
      ...game.cropShopTags(id), pasture: meta?.pastureFood === true,
      ...(buyway ? { buyway } : {}),
    }];
  });
}

/** 0x687950 dispatches each special fruit first, then sells ordinary IDs together via 0x700a04. */
export async function sellFarmFruitSelection(
  cgi: CgiClient, gamedata: Pick<GameData, 'crop'>, rows: readonly FruitStorageRow[], requested?: readonly StorageSelectionItem[],
  options?: { season?: FriendSeasonSeeds; onLocked?: (id: number) => void; active?: () => boolean; automaticKeep?: number },
): Promise<{ confirmed: number; skipped: number; seasonSkipped: number; reply?: CgiReply; stopped: boolean }> {
  const amounts = new Map(requested?.filter(({ num }) => Number.isSafeInteger(num) && num > 0)
    .map((row) => [storageSelectionKey(row), row.num]));
  const selection = requested ? selectStorageRows(rows, requested) : rows;
  const automatic = options?.automaticKeep !== undefined;
  const ordinary: number[] = [];
  const unconfirmedIds = new Set<number>();
  let confirmed = 0;
  let skipped = (requested ? new Set(requested.map(storageSelectionKey)).size : rows.length) - selection.length;
  let reply: CgiReply | undefined;
  let unconfirmed: CgiReply | undefined;
  let stopped = false;
  let season = options?.season;
  let seasonChecked = season !== undefined;
  let seasonSkipped = 0;
  const active = options?.active ?? (() => true);
  for (const row of selection) {
    if (!active()) break;
    if (unconfirmedIds.has(row.id)) continue;
    const amount = requested ? Math.min(row.num, amounts.get(storageSelectionKey(row)) ?? 0) : row.num - (options?.automaticKeep ?? 0);
    if (row.state === '已锁定' || amount <= 0) { skipped++; continue; }
    const meta = gamedata.crop(row.id);
    // Automatic sale action 0x1f derives buyway from crop +0x154, even for stock in the purchased partition.
    const purchased = (meta?.seedCouponPrice ?? 0) > 0 || (!automatic && row.buyway === 1);
    const timeFruit = !purchased && meta?.organicSeed === true && meta.level === 0 &&
      (meta.totalGrowSeconds ?? Infinity) < 28_800;
    if (!purchased && !timeFruit && amount === row.num) { ordinary.push(row.id); continue; }
    if (purchased) {
      // 0x70018b skips current seasonal IDs before submitting the point-coupon sale.
      if (!seasonChecked) {
        const seasonReply = await cgi.callNC('NCHBHome');
        if (!active()) break;
        seasonChecked = true;
        if (seasonReply.authExpired || seasonReply.freqCooldownUntil || seasonReply.banUntil) {
          reply = seasonReply;
          stopped = true;
          break;
        }
        season = readFriendSeasonSeeds(seasonReply);
      }
      if (!season || season.ids.has(row.id)) { seasonSkipped++; continue; }
    }
    if (timeFruit) {
      const result = await sellTimeFruitBatches(cgi, row.id, amount, active);
      if (result.allConfirmed) confirmed++;
      if (!result.stopped) continue;
      reply = result.stopped;
      stopped = true;
      break;
    }
    reply = await cgi.sellSelectedFarmFruit(row.id, amount, purchased);
    if (!active()) break;
    // 0x7001f6 checks the single SaleCrop response before dispatching the usual sale result.
    if (!reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil && reply.raw?.includes('被锁定')) {
      options?.onLocked?.(row.id);
      skipped++;
      continue;
    }
    const status = storageWriteStatus(reply);
    if (status === 'confirmed') confirmed++;
    if (status !== 'stop') continue;
    if (!automatic || reply.authExpired || reply.banUntil || reply.freqCooldownUntil) {
      stopped = true;
      break;
    }
    unconfirmed ??= reply;
    unconfirmedIds.add(row.id);
  }
  if (!stopped && ordinary.length && active()) {
    reply = await cgi.sellFarmFruitIds(ordinary);
    const status = storageWriteStatus(reply);
    if (status === 'confirmed') confirmed += ordinary.length;
    stopped = status === 'stop';
  }
  return { confirmed, skipped, seasonSkipped, reply: stopped ? reply : unconfirmed ?? reply, stopped: stopped || unconfirmed !== undefined };
}
