import { readDesktopRows } from './desktopDatabase.js';
import { getDb, loadRanchFriendObservations, ranchAnimalImportRevision, saveOptions, saveRanchFriendObservation } from './db.js';
import { farmFriendId } from './workers/modules/farmFriends.js';
import {
  DESKTOP_RANCH_CACHE_PREFIX, ranchFriendActivityUntil, ranchFriendRevisit, selectRanchFriendStage, type RanchFriendStage,
} from './workers/modules/ranchProducts.js';

export interface DesktopAnimalRow {
  uId: string | null;
  sId: number | null;
  AnimalID: number | null;
  NowStatus: number | null;
  NextStatus: number | null;
  HouseType: boolean;
  HarvestTime: string | null;
  UpdateTime: string | null;
}

interface DesktopAnimal extends RanchFriendStage {
  sId: number;
  serial: number;
  animalId: number;
  houseType: boolean;
  observedAt: number;
  boughtAt: number | null;
}

export function readDesktopAnimals(path: string): DesktopAnimalRow[] {
  return readDesktopRows<DesktopAnimalRow>(path, 'animals');
}

function animalTime(value: string | null): number | null {
  const milliseconds = value ? Date.parse(value + '+08:00') : NaN;
  return Number.isFinite(milliseconds) ? milliseconds / 1000 : null;
}

function decodeDesktopAnimal(row: DesktopAnimalRow): DesktopAnimal | undefined {
  const { sId, AnimalID, HouseType, NowStatus, NextStatus } = row;
  const at = animalTime(row.HarvestTime);
  const observedAt = animalTime(row.UpdateTime);
  if (sId === null || !Number.isSafeInteger(sId) || sId < 0 || sId > 0x7fffffff || AnimalID === null || !Number.isSafeInteger(AnimalID)
    || AnimalID <= 0 || NowStatus === null || NowStatus !== (NowStatus | 0)
    || NextStatus === null || NextStatus !== (NextStatus | 0)
    || at === null || observedAt === null) return;

  // 0x69d1da packs the Delphi purchase day with the serial. Earlier rows used the serial alone.
  const packed = sId >= 10_000_000;
  const serial = (packed ? Math.floor(sId / 100_000) - 100 : sId) & 0xff;
  const purchaseDay = packed ? sId % 100_000 : 0;
  const boughtAt = purchaseDay > 0 ? (purchaseDay - 25_569) * 86_400 - 8 * 3600 : null;
  const hungry = AnimalID > 100_000;
  return {
    sId, serial, animalId: hungry ? AnimalID - 100_000 : AnimalID, houseType: HouseType,
    observedAt, boughtAt, at, status: NowStatus & 0xff, next: NextStatus & 0xff, hungry,
  };
}

function newerAnimalSnapshot(snapshot: DesktopAnimal[], existing: { observedAt: number; signature: string; feedingGuard: number },
  unreadableSlots?: ReadonlySet<number | null>): boolean {
  if (!existing.signature.startsWith(DESKTOP_RANCH_CACHE_PREFIX)) {
    return !unreadableSlots && snapshot.every(row => Math.floor(row.observedAt) > existing.observedAt);
  }
  let previous: unknown;
  try { previous = JSON.parse(existing.signature.slice(DESKTOP_RANCH_CACHE_PREFIX.length)); }
  catch { /* Older summaries can lack per-row read times. */ }
  const cached = Array.isArray(previous) ? previous : [];
  if (existing.feedingGuard !== 0 && unreadableSlots) return false;
  // A live Enter can update the guard and read time without replacing the imported animal rows.
  const lastRowTime = cached.at(-1)?.observedAt;
  if (Number.isFinite(lastRowTime) && existing.observedAt > Math.floor(lastRowTime)
    && (unreadableSlots || snapshot.some(row => Math.floor(row.observedAt) <= existing.observedAt))) return false;
  if (cached.length === snapshot.length && snapshot.every((row, index) =>
    cached[index]?.sId === row.sId && Number.isFinite(cached[index].observedAt))) {
    let updated = false;
    for (const [index, row] of snapshot.entries()) {
      const old = cached[index];
      if (row.observedAt < old.observedAt) return false;
      if (row.observedAt > old.observedAt) {
        if (existing.feedingGuard !== 0 && Math.floor(row.observedAt) <= existing.observedAt) return false;
        updated = true;
      }
      else {
        // Older imports dropped positive Delphi days up to 1970-01-01. The same sId contains the date.
        const recoverDate = old.boughtAt === null && row.boughtAt !== null && row.boughtAt <= -8 * 3600;
        if (Object.entries(row).some(([key, value]) => old[key] !== value && !(recoverDate && key === 'boughtAt'))) return false;
        if (recoverDate) updated = true;
      }
    }
    return updated;
  }
  // A changed slot list cannot prove which rows survived. Keep the whole-snapshot comparison.
  if (unreadableSlots && (!cached.length || cached.some(row => unreadableSlots.has(row?.sId)))) return false;
  let latest = existing.observedAt;
  for (const row of cached) if (Number.isFinite(row?.observedAt)) latest = Math.max(latest, row.observedAt);
  return snapshot.every(row => row.observedAt > latest &&
    (existing.feedingGuard === 0 || Math.floor(row.observedAt) > existing.observedAt));
}

export function importDesktopAnimals(
  accountId: number, actor: string, rows: readonly DesktopAnimalRow[], autoFeed: boolean,
  now = Math.floor(Date.now() / 1000),
) {
  const groups = new Map<string, DesktopAnimal[]>();
  // 0x69c6aa checks the first sId after ORDER BY sId before parsing any row for this friend.
  const firstSlotIds = new Map<string, number>();
  for (const row of rows) {
    const uid = farmFriendId(row.uId);
    if (uid) firstSlotIds.set(uid, Math.min(firstSlotIds.get(uid) ?? Infinity, row.sId ?? -Infinity));
  }
  let ignoredRows = 0;
  const unreadableSlots = new Map<string, Set<number | null>>();
  for (const row of rows) {
    const uid = farmFriendId(row.uId);
    const firstSlot = uid ? firstSlotIds.get(uid) : undefined;
    if (!uid || uid === actor || !Number.isFinite(firstSlot) || String(firstSlot).length < 8) {
      ignoredRows++;
      continue;
    }
    const animal = decodeDesktopAnimal(row);
    if (!animal) {
      const slots = unreadableSlots.get(uid) ?? new Set<number | null>();
      slots.add(row.sId);
      unreadableSlots.set(uid, slots);
      ignoredRows++;
      continue;
    }
    const animals = groups.get(uid);
    if (animals) animals.push(animal);
    else groups.set(uid, [animal]);
  }

  const db = getDb();
  let imported = 0;
  let retainedSnapshots = 0;
  db.exec('BEGIN IMMEDIATE');
  try {
    const current = new Map(loadRanchFriendObservations(accountId, actor).map(row => [row.uid, row]));
    for (const [uid, animals] of groups) {
      const snapshot = animals.sort((left, right) => left.sId - right.sId);
      const existing = current.get(uid);
      if (existing && !newerAnimalSnapshot(snapshot, existing, unreadableSlots.get(uid))) {
        retainedSnapshots++;
        continue;
      }
      const selected = selectRanchFriendStage([...snapshot], autoFeed, now);
      if (!selected) continue;
      const candidate = { at: selected.at, boughtAt: selected.boughtAt };
      saveRanchFriendObservation(accountId, actor, {
        uid, observedAt: Math.floor(snapshot[snapshot.length - 1].observedAt), animalReadAt: null,
        postAt: selected.status < 4 ? selected.at : null,
        stealAt: selected.status === 4 ? selected.at : null,
        feedQuantity: 0, feedingGuard: existing?.feedingGuard ?? 0, selectedAnimal: snapshot.indexOf(selected),
        ...ranchFriendRevisit(uid, selected.observedAt, candidate, true),
        animalActivityUntil: ranchFriendActivityUntil(candidate, true), farmWakeAttemptAt: 0,
        signature: DESKTOP_RANCH_CACHE_PREFIX + JSON.stringify(snapshot),
      });
      imported++;
    }
    if (imported) saveOptions(accountId, 'ranchAnimalImport:' + actor, { revision: ranchAnimalImportRevision(accountId, actor) + 1 });
    db.exec('COMMIT');
  } catch (error) {
    db.exec('ROLLBACK');
    throw error;
  }
  return { imported, retainedSnapshots, ignoredRows };
}
