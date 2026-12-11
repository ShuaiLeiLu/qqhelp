import { desktopGameTime, readDesktopRows } from './desktopDatabase.js';
import { farmFriendObservationStore, getDb } from './db.js';
import { farmFriendId, type FarmFriendSnapshot } from './workers/modules/farmFriends.js';

export interface DesktopLandRow {
  uId: string | null;
  LandID: number | null;
  CropID: number | null;
  NowHarvestNum: number | null;
  IsRed: number | null;
  Status: number | null;
  OutPut: number | null;
  NowNum: number | null;
  KeepNum: number | null;
  StolenList: string | null;
  HarvestTime: string | null;
  UpdateTime: string | null;
}

export function readDesktopLands(path: string): DesktopLandRow[] {
  return readDesktopRows<DesktopLandRow>(path, 'lands');
}

interface LegacySlot {
  values: Record<string, unknown>;
  maturity: number | null;
  observedAt: number;
}

export function importDesktopLands(accountId: number, actor: string, rows: readonly DesktopLandRow[]) {
  const lands = new Map<string, Map<number, LegacySlot>>();
  const ponds = new Map<string, Map<number, LegacySlot>>();
  let ignoredRows = 0;
  for (const row of rows) {
    const key = row.uId ?? '';
    const isPond = key.endsWith('fish');
    const uid = farmFriendId(isPond ? key.slice(0, -4) : key);
    const slot = row.LandID;
    const crop = row.CropID;
    const observedAt = desktopGameTime(row.UpdateTime);
    const maturity = desktopGameTime(row.HarvestTime);
    // The ordinary land range ends at the native VIP boundary, initially 30.
    if (!uid || uid === actor || slot === null || !Number.isSafeInteger(slot) || slot < 0 || (!isPond && slot >= 30)
      || crop === null || !Number.isSafeInteger(crop) || crop < 0 || observedAt === null || (crop > 0 && maturity === null)
      || (!isPond && crop > 0 && (row.Status === null || !Number.isSafeInteger(row.Status) || row.Status < 0 || row.Status > 7))) {
      ignoredRows++;
      continue;
    }

    const groups = isPond ? ponds : lands;
    const slots = groups.get(uid) ?? new Map<number, LegacySlot>();
    groups.set(uid, slots);
    const prior = slots.get(slot);
    if (prior && prior.observedAt >= observedAt) {
      ignoredRows++;
      continue;
    }
    if (prior) ignoredRows++;

    const values = isPond
      ? { i: slot, fid: crop, o: row.OutPut ?? 0, l: row.NowNum ?? 0, s: row.StolenList ?? '' }
      : { a: crop, b: crop === 0 ? 0 : row.Status, j: Math.max(0, (row.NowHarvestNum ?? 1) - 1),
          bitmap2: row.IsRed ?? 0, k: row.OutPut ?? 0, m: row.NowNum ?? 0, l: row.KeepNum ?? 0, n: row.StolenList ?? '' };
    slots.set(slot, { values, maturity, observedAt });
  }

  const store = farmFriendObservationStore(accountId);
  const db = getDb();
  let importedLands = 0;
  let importedPonds = 0;
  let retainedSnapshots = 0;
  db.exec('BEGIN IMMEDIATE');
  try {
    const current = new Map(store.load(actor).map(({ uid, snapshot }) => [`${uid}:${'lands' in snapshot ? 'land' : 'pond'}`, snapshot]));
    for (const [kind, groups] of [['land', lands], ['pond', ponds]] as const) {
      for (const [uid, slots] of groups) {
        const sorted = [...slots].sort(([a], [b]) => a - b).map(([, value]) => value);
        const observedAt = sorted[sorted.length - 1].observedAt;
        const existing = current.get(`${uid}:${kind}`);
        if (existing && sorted.some(slot => slot.observedAt <= existing.observedAt)) {
          retainedSnapshots++;
          continue;
        }
        const values = sorted.map(slot => slot.values);
        const nativeHarvestTimes = sorted.map(slot => slot.maturity);
        const snapshot: FarmFriendSnapshot = kind === 'land'
          ? { lands: values, observedAt, fedDog: false, nativeHarvestTimes }
          : { fish: values, observedAt, nativeHarvestTimes };
        store.save(actor, uid, snapshot);
        if (kind === 'land') importedLands++;
        else importedPonds++;
      }
    }
    db.exec('COMMIT');
  } catch (error) {
    db.exec('ROLLBACK');
    throw error;
  }
  return { importedLands, importedPonds, retainedSnapshots, ignoredRows };
}
