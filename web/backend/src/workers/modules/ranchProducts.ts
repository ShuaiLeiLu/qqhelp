import { isRetryableError, type CgiReply } from '../../qq/cgi.js';
import type { AnimalInfo } from '../../qq/gamedata.js';
import { ranchProductionCycle } from './ranchHourlyRates.js';
import { experienceInteger as integer } from '../experience.js';
import type { FriendListTiming } from './farmFriends.js';
import { ranchInt32Text, ranchInventoryInt32, ranchInventoryInt64, ranchInventoryText } from './ranchInventoryFields.js';

function record(value: unknown): Record<string, unknown> | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Record<string, unknown>;
}

export function ranchProductRecoveryMessage(reply: CgiReply): string | undefined {
  if (reply.ranchProductRecovery === 'collected') return '已补收牧场副产品';
  if (reply.ranchProductRecovery === 'unconfirmed') return '牧场副产品补收结果未确认';
}

/** 0x69dc48 uses the JSON boolean accessor; nonempty strings including "0" are true. */
export function ranchAnimalHungry(animal: Record<string, unknown>): boolean {
  return Boolean(animal.hungry);
}

function occupied(animal: Record<string, unknown>): boolean {
  return ranchInventoryInt64(animal.buyTime) !== 0n;
}

/** 0x69d85b stores the serial in the first byte of the ordinary animal record. */
export function ranchAnimalSerial(animal: Record<string, unknown>): number {
  return ranchInventoryInt32(animal.serial) & 0xff;
}

/** 0x69d728 omits unoccupied slots from both own and friend pasture records. */
export function ranchOwnAnimals(pasture: Record<string, unknown>): Record<string, unknown>[] {
  if (!Array.isArray(pasture.animal)) return [];
  return pasture.animal.flatMap((value) => {
    const row = record(value);
    return row && occupied(row) ? [row] : [];
  });
}

export function ranchPastureReadAt(pasture: unknown): number | undefined {
  const seconds = ranchInventoryInt64(record(record(pasture)?.serverTime)?.time);
  return seconds !== 0n ? Number(seconds) : undefined;
}

/** 0x6a3631 identifies hay as type 4, tId 40, using the last matching bag row. */
export function ranchGrassInBag(rows: readonly Record<string, unknown>[]): number | undefined {
  for (let index = rows.length - 1; index >= 0; index--) {
    const row = rows[index];
    if (ranchInventoryInt64(row.type) === 4n && ranchInventoryInt64(row.tId) === 40n) return ranchInventoryInt32(row.amount);
  }
}

export function ranchGrassAmount(value: unknown): number | undefined {
  return value == null ? undefined : ranchInventoryInt32(value);
}

/** Both valid Enter handlers read animalFood with the integer getter, including when the key is absent. */
export function ranchHomeGrass(home: Record<string, unknown>): unknown {
  return home.animalFood ?? (ranchPastureReadAt(home) !== undefined ? 0 : undefined);
}

function grassReplyObject(reply: CgiReply) {
  const data = record(reply.data);
  if (!data || reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil || reply.httpStatus
    || data.errorContent === '请重新登录') return;
  return data;
}

/** Action 75 formats the server's added value as text, even when it is zero or absent. */
export function ranchFriendGrassResult(reply: CgiReply, nick: string, bagGrass: number) {
  const data = grassReplyObject(reply);
  if (!data) return;
  const success = ranchInventoryInt64(data.code) === 1n;
  const added = ranchInventoryText(data.added);
  const direction = ranchInventoryText(data.direction);
  const prefix = `在 【${nick}】 的牧场添加牧草`;
  const disable = !success && (bagGrass < 1000 || (prefix + '失败 ' + direction).includes('仓库牧草存量不足'));
  const message = success ? `${prefix} ${added} 棵`
    : `${prefix}失败 ${direction}${disable ? '←自己背包牧草少于1000，关闭自动给好友加草功能' : ''}`;
  return { success, added, direction, message, disable };
}

/** 0x6e3d85–0x6e3df5 records the cleaned direction only for integer code 1. */
export function ranchGrassPurchaseResult(reply: CgiReply) {
  const data = grassReplyObject(reply);
  if (!data) return;
  if (ranchInventoryInt64(data.code) !== 1n) return { confirmed: false, message: '' };
  const raw = ranchInventoryText(data.direction);
  // The desktop's ANSI substring search ends at NUL, but the returned string keeps its suffix.
  const nul = raw.indexOf('\0');
  let message = nul < 0 ? raw : raw.slice(0, nul);
  const until = performance.now() + 500;
  while (performance.now() < until) {
    const start = message.indexOf('<');
    const end = message.indexOf('>', start + 1);
    if (start < 0 || end < 0) break;
    message = message.replaceAll(message.slice(start, end + 1), '');
    if (end === start + 1) break;
  }
  return { confirmed: true, message: nul < 0 ? message : message + raw.slice(nul) };
}

/** 0x6a6858–0x6a687b uses total for the pasture and added for the result. */
export function ranchGrassFeedResult(reply: CgiReply) {
  const data = grassReplyObject(reply);
  if (!data) return;
  return {
    total: ranchInventoryInt32(data.total), added: ranchInventoryInt64(data.added),
    addedText: ranchInventoryText(data.added), errorText: ranchInventoryText(data.errorContent),
  };
}

export function ranchHasProducts(animal: Record<string, unknown>): boolean {
  return ranchInventoryInt32(animal.totalCome) > 0;
}

function readyProductSpecies(pasture: Record<string, unknown>): Set<number> {
  const ids = new Set<number>();
  for (const [key, flag] of Object.entries(record(pasture.stealflag) ?? {})) {
    if (ranchInventoryInt32(flag) !== 3) continue;
    const id = ranchInt32Text(key) ?? 0;
    if (id > 0) ids.add(id);
  }
  return ids;
}

/** 0x69e72c initializes the self-pasture clock for flag 3 with available output. */
export function ranchObservedProducts(pasture: Record<string, unknown>, animals: readonly Record<string, unknown>[]): boolean {
  const ready = readyProductSpecies(pasture);
  return animals.some(animal => ready.has(ranchInventoryInt32(animal.cId)) && ranchHasProducts(animal));
}

/** 0x6e2c46 and 0x6e2e8a read harvested animal serials from reply[1]. */
export function ranchHarvestedSpecies(reply: CgiReply, animals: unknown): Array<number | undefined> {
  if (!reply.ok || reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil
    || !Array.isArray(reply.data) || !Array.isArray(reply.data[1])) return [];
  const bySlot = new Map<number, number>();
  for (const animal of Array.isArray(animals) ? animals : []) {
    const row = record(animal);
    if (!row || !occupied(row)) continue;
    const slot = ranchAnimalSerial(row);
    // 0x69f215 stops at the first occupied record with this serial, before reading its species.
    if (!bySlot.has(slot)) bySlot.set(slot, ranchInventoryInt32(row.cId));
  }
  return reply.data[1].map(value => {
    const id = bySlot.get(ranchInventoryInt32(value));
    return id !== undefined && id > 0 ? id : undefined;
  });
}

/** 0x69b8b0 and 0x6a22c5 use one Post for the first non-hungry status-3 animal. */
export function canPostRanchAnimal(animal: Record<string, unknown>): boolean {
  return ranchAnimalPhase(animal.status) === 3 && occupied(animal) && !ranchAnimalHungry(animal);
}

/** 0x69ba4b, 0x69ed11 and 0x6a230a schedule the posted animal 15 seconds from the current clock. */
const fractionalPredictions = new WeakSet<Record<string, unknown>>();

export function ranchPostPrediction(animal: Record<string, unknown>, secondsSinceRead: number): Record<string, unknown> {
  const remaining = secondsSinceRead + 15;
  const predicted = { ...animal, status: 4, statusNext: 3, growTimeNext: remaining };
  if (!Number.isInteger(remaining)) fractionalPredictions.add(predicted);
  return predicted;
}

export interface RanchFriendDue {
  postAt: number;
  stealAt: number;
  feedQuantity: number;
  candidate: { at: number; boughtAt: number | null } | null;
  selectedAnimal: number | null;
}

const pastureStage = [0, 0, 1, 3, 4, 2, 5];

/** 0x69daed dispatches on EAX and stores the mapped phase as a byte. */
export function ranchAnimalPhase(value: unknown): number {
  return pastureStage[ranchInventoryInt32(value)] ?? 0;
}

/** 0x69c1bc leaves the previous flag alone when the selected animal has no purchase time. */
export function ranchFriendDormancy(animal: Record<string, unknown> | undefined, now: number): boolean | undefined {
  if (!animal) return;
  const boughtAt = Number(ranchInventoryInt64(animal.buyTime));
  const purchaseDay = ranchServerTimestampDay(boughtAt);
  if (!boughtAt || purchaseDay <= 0) return;
  return (ranchAnimalHungry(animal) || ranchAnimalPhase(animal.status) === 5) && !ranchPurchaseActiveAt(purchaseDay, now);
}

export interface RanchFriendStage {
  at: number;
  status: number;
  next: number;
  hungry: boolean;
}

// 0x6a86ca updates only the parsed animal's stage time. The next Enter supplies new animal records.
const fedStageTimes = new WeakMap<Record<string, unknown>, number>();
const stageReadTimes = new WeakMap<Record<string, unknown>, number>();

/** 0x69de26 uses the adjusted pasture clock when it parses a new animal record. */
export function rememberRanchStageReadTimes(home: Record<string, unknown>, now: number): void {
  for (const animal of ranchOwnAnimals(home)) {
    if (!stageReadTimes.has(animal)) stageReadTimes.set(animal, now);
  }
}

export function rememberRanchFeedTime(animal: Record<string, unknown>, now: number): void {
  fedStageTimes.set(animal, now);
}

export function ranchAnimalStage(animal: Record<string, unknown>, observedAt: number, defaultRemaining?: number): (RanchFriendStage & { boughtAt: number }) | undefined {
  const boughtAt = Number(ranchInventoryInt64(animal.buyTime));
  if (boughtAt === 0) return;
  const status = ranchAnimalPhase(animal.status);
  const next = ranchAnimalPhase(animal.statusNext);
  const remaining = animal.growTimeNext == null ? defaultRemaining : ranchInventoryInt64(animal.growTimeNext);
  if (remaining === undefined && status !== 3) return;
  const delta = BigInt(remaining ?? 0);
  const seconds = status === 3 ? 0n : status === 0
    ? BigInt.asIntN(64, 2n * delta + ranchInventoryInt64(animal.growTime)) : delta;
  const stageRemaining = fractionalPredictions.has(animal) ? Number(animal.growTimeNext) : Number(seconds);
  return { at: fedStageTimes.get(animal) ?? (stageReadTimes.get(animal) ?? observedAt) + stageRemaining, boughtAt, status, next, hungry: ranchAnimalHungry(animal) };
}

/** 0x769e27 compares the next stage to 3 and excludes current stage 4. */
export function ranchCanTargetAt(animal: Record<string, unknown>, observedAt: number | undefined) {
  if (observedAt === undefined) return;
  const stage = ranchAnimalStage(animal, observedAt, 0);
  if (stage?.next === 3 && stage.status !== 4) return stage.at;
}

/** The timer reads the Delphi date stored by IncSecond when Enter parsed the row. */
export function ranchAnimalStageDay(animal: Record<string, unknown>, observedAt: number, at: number): number {
  const readAt = fedStageTimes.get(animal) ?? stageReadTimes.get(animal) ?? observedAt;
  return desktopRanchDay(readAt) + (at - readAt) / 86400;
}

export function ranchCanTargetDay(animal: Record<string, unknown>, observedAt: number | undefined) {
  if (observedAt === undefined) return;
  const target = ranchCanTargetAt(animal, observedAt);
  if (target === undefined) return;
  return ranchAnimalStageDay(animal, observedAt, target);
}

/** 0x6abb93 checks the self-pasture stage time, then MyPost for phases below production. */
export function ranchOwnAnimalStageDue(animals: readonly Record<string, unknown>[], observedAt: number, now: number, myPost: boolean): boolean {
  const nowDay = desktopRanchDay(now);
  return animals.some((animal) => {
    const stage = ranchAnimalStage(animal, observedAt, 0);
    if (!stage || (stage.status < 4 && !myPost)) return false;
    if (stage.status === 3) return true;
    const stageDay = ranchAnimalStageDay(animal, observedAt, stage.at);
    return stageDay > 0 && stageDay <= nowDay;
  });
}

export const DESKTOP_RANCH_CACHE_PREFIX = 'desktop-animals:';

export function desktopFriendDetailRows(signature: string, rereadPending = false, useLoadedRows = false) {
  if (!signature.startsWith(DESKTOP_RANCH_CACHE_PREFIX)) return;
  try {
    const rows: unknown = JSON.parse(signature.slice(DESKTOP_RANCH_CACHE_PREFIX.length));
    if (!Array.isArray(rows) || !rows.length) return;
    const lastRead = rows.at(-1)?.observedAt;
    if (!useLoadedRows && (!Number.isFinite(lastRead) || desktopRanchDay(lastRead) === 0)) return;
    // 0x69c74b clears a pending reread when Jet restored any hungry animal.
    if (!useLoadedRows && rereadPending && !rows.some(row => row?.hungry === true)) return;
    const result: { serial: number; cId: number; status: number; houseType?: boolean }[] = [];
    for (const row of rows) {
      const status = pastureStage.indexOf(row?.status, 1);
      if (status < 1 || !Number.isInteger(row.serial) || !Number.isInteger(row.animalId)) return;
      result.push({ serial: row.serial, cId: row.animalId, status, houseType: row.houseType });
    }
    return result;
  } catch { return; }
}

/** 0x69be68 selects one animal from the known stage times. */
export function selectRanchFriendStage<T extends RanchFriendStage>(stages: T[], autoFeed: boolean, now: number,
  toStageDay: (seconds: number) => number = desktopRanchDay): T | undefined {
  if (!stages.length) return undefined;

  // 0x69bdb8 swaps only when the left time is greater, including when other rows share a time.
  for (let left = 0; left < stages.length - 1; left++) {
    for (let right = left + 1; right < stages.length; right++) {
      if (stages[left].at > stages[right].at) [stages[left], stages[right]] = [stages[right], stages[left]];
    }
  }

  const available = (row: typeof stages[number]) => autoFeed || !row.hungry;
  const overdue = (row: typeof stages[number]) => available(row) && (row.next === 3 || row.next === 4 || row.status === 4);
  let selected = 0;
  if (stages[stages.length - 1].at < now) {
    selected = Math.max(0, stages.findIndex(overdue));
  } else {
    const past = stages.findIndex(row => row.at < now && row.next !== 5 && overdue(row));
    if (past >= 0) selected = past;
    else {
      selected = Math.max(0, stages.findIndex(row => row.at > now && available(row) && row.next !== 5
        && ((row.next >= 1 && row.next <= 4) || row.status === 4)));
      // 0x69c180 compares whole seconds between the two stored Delphi dates.
      const firstDay = toStageDay(stages[selected].at);
      while (selected + 1 < stages.length && stages[selected + 1].at > now
        && (toStageDay(stages[selected + 1].at) - firstDay) * 86400 < 15) selected++;
    }
  }
  return stages[selected];
}

/** 0x69d728 computes the stage times, then 0x69be68 selects one animal. */
export function ranchFriendDue(
  animals: readonly Record<string, unknown>[], observedAt: number, autoFeed: boolean, rawHay?: unknown,
  now = observedAt,
): RanchFriendDue {
  const stages: Array<RanchFriendStage & { index: number; boughtAt: number }> = [];
  for (const [index, animal] of animals.entries()) {
    const stage = ranchAnimalStage(animal, observedAt, 0);
    if (stage) stages.push({ ...stage, index });
  }
  // Live deadlines are offsets from the same stored pasture clock. Jet rows hold independent dates.
  const observedDay = desktopRanchDay(observedAt);
  const row = selectRanchFriendStage(stages, autoFeed, now, at => observedDay + (at - observedAt) / 86400);
  if (!row) return { postAt: Infinity, stealAt: Infinity, feedQuantity: 0, candidate: null, selectedAnimal: null };
  return {
    postAt: row.status < 4 ? row.at : Infinity,
    stealAt: row.status === 4 ? row.at : Infinity,
    feedQuantity: row.status === 5 && row.next === 5 ? 0 : friendPastureFeedQuantity(animals, rawHay, row.hungry),
    candidate: { at: row.at, boughtAt: row.boughtAt },
    selectedAnimal: row.index,
  };
}

const purchaseActivityDays = 31;
const purchaseActivityWindow = purchaseActivityDays * 86_400;

function ranchPurchaseActiveAt(purchaseDay: number, now: number): boolean {
  return Math.abs(desktopRanchDay(now) - purchaseDay) < purchaseActivityDays;
}

/** 0x69ee1c–0x69ee98 offsets overdue rereads with the exact friend UID and the animal's read time. */
function revisitInterval(uid: string): number {
  const id = BigInt(uid);
  return (60 * (1 + Number(id % 24n)) + Number(id % 60n)) * 60;
}

export function ranchFriendRevisit(uid: string, observedAt: number, candidate: RanchFriendDue['candidate'], imported = false): {
  revisitAt: number | null; revisitUntil: number | null;
} {
  if (!candidate || !/^\d+$/.test(uid) || desktopRanchDay(observedAt) <= 0) {
    return { revisitAt: null, revisitUntil: null };
  }
  const interval = revisitInterval(uid);
  const revisitUntil = ranchFriendActivityUntil(candidate, imported);
  if (imported && candidate.at <= observedAt - interval) {
    return { revisitAt: candidate.at, revisitUntil };
  }
  let revisitAt = Math.max(candidate.at, observedAt + interval);
  if (revisitAt > candidate.at && candidate.boughtAt !== null) {
    const boundary = candidate.boughtAt - purchaseActivityWindow;
    const purchaseDay = imported ? desktopRanchDay(candidate.boughtAt) : ranchServerTimestampDay(candidate.boughtAt);
    const firstActive = ranchPurchaseActiveAt(purchaseDay, boundary) ? boundary : boundary + 0.001;
    revisitAt = Math.max(revisitAt, firstActive);
  }
  return revisitAt <= revisitUntil ? { revisitAt, revisitUntil } : { revisitAt: null, revisitUntil: null };
}

/** 0x69f108 accepts the time boundary itself or an animal bought within 30 whole days. */
export function ranchFriendActivityUntil(candidate: RanchFriendDue['candidate'], imported = false): number {
  if (!candidate) return 0;
  if (candidate.boughtAt === null) return candidate.at;
  const boundary = candidate.boughtAt + purchaseActivityWindow;
  const purchaseDay = imported ? desktopRanchDay(candidate.boughtAt) : ranchServerTimestampDay(candidate.boughtAt);
  const lastActive = ranchPurchaseActiveAt(purchaseDay, boundary) ? boundary : boundary - 0.001;
  return Math.max(candidate.at, lastActive);
}

export function ranchFriendSignature(animals: readonly Record<string, unknown>[], hay: unknown): string {
  return JSON.stringify([hay, animals.map(animal => {
    const { serial, cId, buyTime, status, statusNext, growTimeNext, growTime, hungry, totalCome } = animal;
    const row = [serial, cId, buyTime, status, statusNext, growTimeNext, growTime, hungry, totalCome];
    // Old snapshots have nine fields. The optional marker preserves a locally predicted fraction.
    if (fractionalPredictions.has(animal)) row.push(true);
    return row;
  })]);
}

export function readCachedRanchFriend(signature: string): { animals: Record<string, unknown>[]; hay: unknown } | undefined {
  if (!signature) return;
  try {
    const decoded: unknown = JSON.parse(signature);
    if (!Array.isArray(decoded)) return;
    const legacy = decoded.every(Array.isArray);
    const tuples: unknown = legacy ? decoded : decoded[1];
    if (!Array.isArray(tuples) || !tuples.every(row => Array.isArray(row) && (row.length === 9 || row.length === 10))) return;
    const animals = tuples.map(([serial, cId, buyTime, status, statusNext, growTimeNext, growTime, hungry, totalCome, prediction]) => {
      const animal = { serial, cId, buyTime, status, statusNext, growTimeNext, growTime, hungry, totalCome };
      if (prediction === true && typeof growTimeNext === 'number' && Number.isFinite(growTimeNext)) fractionalPredictions.add(animal);
      return animal;
    });
    return { animals, hay: legacy ? undefined : decoded[0] };
  } catch {
    return;
  }
}

const friendStageLabels = ['幼仔', '成长期', '待产期', '生产期', '生产中', '收获期'];

export function ranchAnimalListFields(animal: Record<string, unknown>, meta: AnimalInfo, observedAt: number) {
  const stage = ranchAnimalStage(animal, observedAt, 0)!;
  const { startsAt, period, batches } = ranchProductionCycle(meta);
  let current = 1;
  if (stage.status !== 0 && stage.status !== 3 && period > 0) {
    const elapsed = BigInt.asIntN(64, ranchInventoryInt64(animal.growTime) - BigInt(startsAt));
    const ceiling = elapsed / BigInt(period) + (elapsed % BigInt(period) > 0n ? 1n : 0n);
    current = Math.max(1, Number(BigInt.asIntN(32, ceiling)));
  }
  const harvest = stage.status === 2 && stage.next === 5;
  const hunger = stage.hungry ? '→饥饿' : '';
  const timing = { at: stage.at, suffix: hunger + (harvest ? '→收获期' : ''),
    whenDue: harvest ? '收获期' : friendStageLabels[stage.next] + hunger };
  const observedDay = desktopRanchDay(observedAt);
  const house = meta.houseLabel === undefined ? meta.house : meta.houseLabel.includes('窝') ? 'wo' : 'pe';
  const listHouse = observedDay > 40000 && observedDay < 60000 ? house : undefined;
  const stageDay = ranchAnimalStageDay(animal, observedAt, stage.at);
  return { production: `${current}/${batches}`, timing, listHouse, stageDay, nextStageLabel: friendStageLabels[stage.next] };
}

/** 0x69bc96 clears the hunger byte on every cached animal after the feed reply. */
export function clearRanchFriendHunger(signature: string) {
  if (signature.startsWith(DESKTOP_RANCH_CACHE_PREFIX)) {
    try {
      const animals = JSON.parse(signature.slice(DESKTOP_RANCH_CACHE_PREFIX.length));
      if (Array.isArray(animals) && animals.every(row => row && typeof row === 'object')) {
        return { signature: DESKTOP_RANCH_CACHE_PREFIX + JSON.stringify(animals.map(row => ({ ...row, hungry: false }))), feedQuantity: 0 };
      }
    } catch { /* Incomplete legacy records have no animal array to update. */ }
    return;
  }
  const snapshot = readCachedRanchFriend(signature);
  if (!snapshot) return;
  for (const animal of snapshot.animals) animal.hungry = false;
  return { signature: ranchFriendSignature(snapshot.animals, snapshot.hay),
    feedQuantity: friendPastureFeedQuantity(snapshot.animals, snapshot.hay, false) };
}

function readDesktopRanchRows(signature: string): unknown[] | undefined {
  try {
    const animals: unknown = JSON.parse(signature.slice(DESKTOP_RANCH_CACHE_PREFIX.length));
    if (Array.isArray(animals)) return animals;
  } catch { return; }
}

/** 0x69ba10 walks the loaded order, including records restored by the Animals reader. */
export function desktopRanchFriendPostCandidate(signature: string, fallbackReadAt: number) {
  if (!signature.startsWith(DESKTOP_RANCH_CACHE_PREFIX)) return;
  const rows = readDesktopRanchRows(signature);
  if (!rows) return;
  for (const [index, value] of rows.entries()) {
    const animal = record(value);
    if (animal?.status !== 3 || animal.hungry === true) continue;
    const readAt = animal.observedAt;
    const boughtAt = animal.boughtAt;
    return {
      index,
      readAt: typeof readAt === 'number' && Number.isFinite(readAt) ? readAt : fallbackReadAt,
      boughtAt: typeof boughtAt === 'number' && Number.isFinite(boughtAt) ? boughtAt : null,
      signatureAfterPost(at: number) {
        rows[index] = { ...animal, status: 4, next: 3, at };
        return DESKTOP_RANCH_CACHE_PREFIX + JSON.stringify(rows);
      },
    };
  }
}

/** 0x69ed11 advances the selected Animals row and 0x69ed20 reselects from the stored dates. */
export function advanceDesktopRanchFriendStage(signature: string, index: number, now: number, autoFeed: boolean) {
  const rows = readDesktopRanchRows(signature);
  const current = record(rows?.[index]);
  if (!rows || !current || current.hungry === true || typeof current.status !== 'number' || current.status >= 4) return;
  rows[index] = { ...current, at: now + 15, status: 4, next: 3 };
  const stages = rows.flatMap((value, index) => {
    const row = record(value);
    if (!row || typeof row.at !== 'number' || !Number.isFinite(row.at)
        || typeof row.status !== 'number' || typeof row.next !== 'number') return [];
    return [{ index, at: row.at, status: row.status, next: row.next, hungry: row.hungry === true,
      boughtAt: typeof row.boughtAt === 'number' ? row.boughtAt : null,
      readAt: typeof row.observedAt === 'number' ? row.observedAt : undefined }];
  });
  const selected = selectRanchFriendStage(stages, autoFeed, now);
  if (selected) return { selected, signature: DESKTOP_RANCH_CACHE_PREFIX + JSON.stringify(rows) };
}

export function desktopRanchDay(seconds: number): number {
  const localSeconds = seconds + 8 * 3600;
  return 25569 + Math.trunc(localSeconds / 86400) + (localSeconds % 86400) / 86400;
}

/** 0x6cdb5c adds eight hours after storing the UTC result from 0x4ad8b4 as a double. */
export function ranchServerTimestampDay(seconds: number): number {
  const utcDay = 25569 + Math.trunc(seconds / 86400) + (seconds % 86400) / 86400;
  return utcDay + 1 / 3;
}

/** 0x6cc9f0 preserves Delphi zero, otherwise converts to UTC and rounds with FISTP. */
export function ranchDesktopUnixSecond(time: number): number {
  const local = desktopRanchDay(time);
  if (local === 0) return 0;
  const utc = local - 8 / 24;
  const day = Math.floor(utc);
  const seconds = (utc - day) * 86400;
  const lower = Math.floor(seconds);
  const rounded = seconds - lower === 0.5 && lower % 2 === 0 ? lower : Math.round(seconds);
  return (day - 25569) * 86400 + rounded;
}

/** 0x69edda checks the selected animal's date before calculating the absolute minute difference. */
export function ranchFriendRevisitDue(observed: RanchActivityObservation & { uid: string;
  revisitAt: number | null }, now: number, autoFeed = false): boolean {
  if (observed.revisitAt === null || observed.revisitUntil === null) return false;
  const stage = cachedFriendStage(observed, autoFeed);
  if (!ranchObservationActiveAt(observed, stage, now, autoFeed)) return false;
  if (stage?.readAt !== undefined && /^\d+$/.test(observed.uid)) {
    const nowDay = desktopRanchDay(now);
    const readDay = desktopRanchDay(stage.readAt);
    if (readDay <= 0 || nowDay < stage.day) return false;
    const minutes = Math.trunc(Math.abs(nowDay - readDay) * 1440);
    return minutes >= revisitInterval(observed.uid) / 60;
  }
  return now >= observed.revisitAt && now <= observed.revisitUntil;
}

type RanchStageObservation = { signature: string; observedAt: number; animalReadAt?: number | null; selectedAnimal: number | null };
type RanchActivityObservation = RanchStageObservation & { animalActivityUntil: number | null; revisitUntil: number | null };
type CachedFriendStage = RanchFriendStage & { day: number; readAt?: number; purchaseDay?: number | null };

export function friendReadTime(row: Pick<RanchStageObservation, 'signature' | 'observedAt'>): number {
  if (!row.signature.startsWith(DESKTOP_RANCH_CACHE_PREFIX)) return row.observedAt;
  // Imported snapshots store whole seconds in SQL and retain the Jet fraction in the animal rows.
  try {
    const animals: unknown = JSON.parse(row.signature.slice(DESKTOP_RANCH_CACHE_PREFIX.length));
    const lastRead = Array.isArray(animals) ? animals.at(-1)?.observedAt : undefined;
    if (Number.isFinite(lastRead) && Math.floor(lastRead) === row.observedAt) return lastRead;
  } catch { /* Legacy summaries may lack per-row timestamps. */ }
  return row.observedAt;
}

/** Null denotes a known empty pasture. Undefined denotes an unavailable selection. */
function cachedFriendStage(observed: RanchStageObservation, autoFeed: boolean): CachedFriendStage | null | undefined {
  const { signature, observedAt, selectedAnimal } = observed;
  if (signature.startsWith(DESKTOP_RANCH_CACHE_PREFIX)) {
    const animal = selectedAnimal === null ? undefined : record(readDesktopRanchRows(signature)?.[selectedAnimal]);
    const at = animal?.at;
    const status = integer(animal?.status);
    const next = integer(animal?.next);
    if (typeof at === 'number' && Number.isFinite(at) && status !== undefined && next !== undefined) {
      const readAt = animal?.observedAt;
      const boughtAt = animal?.boughtAt;
      return { at, day: desktopRanchDay(at), status, next, hungry: animal?.hungry === true,
        readAt: typeof readAt === 'number' && Number.isFinite(readAt) ? readAt : undefined,
        purchaseDay: typeof boughtAt === 'number' && Number.isFinite(boughtAt) ? desktopRanchDay(boughtAt) : boughtAt === null ? null : undefined };
    }
    return;
  }
  const cached = readCachedRanchFriend(signature);
  if (!cached) return;
  if (cached.animals.length === 0) return null;
  const readAt = observed.animalReadAt ?? observedAt;
  const index = selectedAnimal ?? ranchFriendDue(cached.animals, readAt, autoFeed, cached.hay).selectedAnimal;
  const animal = index === null ? undefined : cached.animals[index];
  const stage = animal && ranchAnimalStage(animal, readAt, 0);
  if (!stage) return;
  return { ...stage, day: desktopRanchDay(readAt) + (stage.at - readAt) / 86400, readAt,
    purchaseDay: ranchServerTimestampDay(stage.boughtAt) };
}

/** 0x69edc9–0x69efb0 updates the arm flag from the selected animal and the stored Delphi dates. */
export function ranchFriendClockArmed(
  observed: RanchActivityObservation & { postAt: number | null; stealAt: number | null },
  now: number, autoFeed: boolean, canFeed: boolean,
): boolean | undefined {
  const stage = cachedFriendStage(observed, autoFeed);
  if (stage === null) return;
  if (!stage || stage.readAt === undefined) return canFeed || Math.min(observed.postAt ?? Infinity, observed.stealAt ?? Infinity) < now + 20;
  if (desktopRanchDay(stage.readAt) <= 0) return;
  if (canFeed) return true;
  const nowDay = desktopRanchDay(now);
  if (nowDay >= stage.day) return stage.status !== 5 || ranchObservationActiveAt(observed, stage, now, autoFeed) === true;
  return Math.trunc((stage.day - nowDay) * 86400) < 20;
}

/** Enter replaces hay before it parses animals, so a partial reply can change feeding for the retained selection. */
export function refreshCachedRanchFriendGrass(observed: RanchStageObservation, hay: unknown, autoFeed: boolean) {
  const stage = cachedFriendStage(observed, autoFeed);
  const feedingStage = stage && (stage.status !== 5 || stage.next !== 5) ? stage : undefined;
  if (observed.signature.startsWith(DESKTOP_RANCH_CACHE_PREFIX)) {
    const rows = readDesktopRanchRows(observed.signature);
    if (!rows) return;
    const animals = rows.map(record).filter((animal): animal is Record<string, unknown> => animal !== undefined);
    const feedQuantity = feedingStage
      ? friendPastureFeedQuantity(animals, hay, feedingStage.hungry, animal => animal.hungry === true) : 0;
    return { signature: observed.signature, feedQuantity };
  }
  const cached = readCachedRanchFriend(observed.signature);
  if (!cached) return;
  return {
    signature: ranchFriendSignature(cached.animals, hay),
    feedQuantity: feedingStage ? friendPastureFeedQuantity(cached.animals, hay, feedingStage.hungry) : 0,
  };
}

/** 0x75c1b3 reads the selected stage time before looking up an expired stage's label. */
export type RanchFriendTiming = FriendListTiming & { stageDay?: number; baseStageLabel?: string | null };

export function ranchFriendListTiming(observed: RanchStageObservation,
  autoFeed: boolean, dormant: boolean): RanchFriendTiming | undefined {
  // 0x75c19e checks the last read before it even looks for a selected animal.
  if (desktopRanchDay(observed.observedAt) <= 0 && desktopRanchDay(friendReadTime(observed)) <= 0) {
    return { at: null, whenDue: '=' };
  }
  const stage = cachedFriendStage(observed, autoFeed);
  if (stage === null) return { at: null, whenDue: '空地' };
  if (!stage) return;
  const suffix = stage.hungry || dormant ? '→饥饿' : '';
  const stageDay = stage.day;
  const timing = { at: stage.at, suffix, stageDay };
  if (stageDay <= 0) return { ...timing, whenDue: '=' };
  if (!friendStageLabels[stage.status]) return { ...timing, whenDue: '=', baseStageLabel: null };
  if (stage.status === 2 && stage.next === 5) return { ...timing, whenDue: '收获期', baseStageLabel: '待产期' };
  const whenDue = `${friendStageLabels[stage.status]}${suffix}`;
  return { ...timing, whenDue };
}

/** Older observation rows recorded the animal tuples before recording their selected activity time. */
export function cachedRanchFriendActivityUntil(signature: string, observedAt: number, autoFeed: boolean): number | null {
  const snapshot = readCachedRanchFriend(signature);
  return snapshot ? ranchFriendActivityUntil(ranchFriendDue(snapshot.animals, observedAt, autoFeed).candidate) : null;
}

/** 0x69f108 accepts a future stage or an absolute purchase age of fewer than 31 whole days. */
export function ranchFriendActiveAt(observed: RanchActivityObservation, now: number, autoFeed: boolean): boolean | undefined {
  return ranchObservationActiveAt(observed, cachedFriendStage(observed, autoFeed), now, autoFeed);
}

function ranchObservationActiveAt(observed: RanchActivityObservation, stage: CachedFriendStage | null | undefined,
  now: number, autoFeed: boolean): boolean | undefined {
  if (stage === null) return false;
  if (stage?.purchaseDay !== undefined) {
    return desktopRanchDay(now) <= stage.day || (stage.purchaseDay !== null && ranchPurchaseActiveAt(stage.purchaseDay, now));
  }
  const until = observed.animalActivityUntil ?? observed.revisitUntil
    ?? cachedRanchFriendActivityUntil(observed.signature, observed.animalReadAt ?? observed.observedAt, autoFeed);
  if (until === null) return;
  if (now > until) return false;
  // The saved end is max(stage, purchase + maxAge). Only a far-future end can conceal an inactive gap.
  const legacyMaxAge = purchaseActivityWindow - 1;
  const latestPossiblePurchase = until - legacyMaxAge;
  if (latestPossiblePurchase - now <= legacyMaxAge) return true;
  return stage === undefined || now <= stage.at; // Older summaries may omit the selected stage.
}

/** 0x6e2554 reports status-4 entries and addExp for a confirmed Post. */
export function readPasturePost(reply: CgiReply) {
  if (reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil
      || (reply.httpStatus ?? 200) >= 400 || isRetryableError(reply.data)) return;
  const result = record(reply.data);
  if (!result || ranchInventoryInt64(result.code) !== 1n) return;
  const animals = Array.isArray(result.animal) ? result.animal.flatMap((value) => {
    const item = record(value);
    const id = ranchInventoryInt32(item?.cId);
    return ranchInventoryInt64(item?.status) === 4n && id > 0 ? [id] : [];
  }) : undefined;
  return { animals, experience: ranchInventoryInt32(result.addExp) };
}

/** 0x69eb79 checks the selected animal and hay. 0x69bb4c counts all hungry occupants. */
export function friendPastureFeedQuantity(
  animals: readonly Record<string, unknown>[], rawHay: unknown, selectedHungry: boolean,
  isHungry = (animal: Record<string, unknown>) => occupied(animal) && ranchAnimalHungry(animal),
): number {
  if (!selectedHungry && (ranchGrassAmount(rawHay) ?? Infinity) > 5) return 0;
  return 4 * animals.filter(isHungry).length || 5;
}

/** 0x69e218 reads the name from the guard object. */
export function ranchHunterName(home: Record<string, unknown>): string {
  return ranchInventoryText(record(home.guard)?.name);
}

/** 0x69e218 stores the low signed dword of striketime in the hunter record. */
export function ranchHunterStrikeTime(home: Record<string, unknown>): number {
  return ranchInventoryInt32(record(home.guard)?.striketime);
}

/** 0x69e72c combines the species flag with current remaining output. */
export function canStealPastureProducts(
  home: Record<string, unknown>,
  animals: readonly Record<string, unknown>[],
  avoidHunter: boolean,
  catalog: (id: number) => AnimalInfo | undefined,
  strikeTime = ranchHunterStrikeTime(home),
): boolean {
  if (avoidHunter && strikeTime !== 0) return false;
  const ready = readyProductSpecies(home);
  return animals.some((animal) => {
    const id = ranchInventoryInt32(animal.cId);
    if (!ready.has(id) || !occupied(animal) || !ranchHasProducts(animal)) return false;
    const species = catalog(id);
    return species !== undefined && !species.goldDiamond;
  });
}

/** 0x6e2554 decodes a list of [species ID, count] pairs for action 0x30. */
export function readPastureSteal(reply: CgiReply, onErrorRow?: (message: string) => void,
  onProductRow?: (id: number, count: number) => void): Array<{ id: number; count: number }> {
  if (!reply.ok || reply.notFriend || reply.authExpired || reply.banUntil || reply.freqCooldownUntil || !Array.isArray(reply.data)) return [];
  return reply.data.flatMap((item) => {
    if (!Array.isArray(item)) return [];
    const id = ranchInventoryInt32(item[0]);
    if (id < 0) {
      onErrorRow?.(ranchInventoryText(item[1]));
      return [];
    }
    const count = ranchInventoryInt32(item[1]);
    if (id === 0) return [];
    onProductRow?.(id, count);
    return [{ id, count }];
  });
}

/** 0x69cf7c–0x69cf96 repeats the same action once on a nonzero ecode. */
export function shouldRetryPastureSteal(reply: CgiReply): boolean {
  return ranchInventoryInt64(record(reply.data)?.ecode) !== 0n;
}

/** 0x69cfe3 sets the per-friend skip time for these server replies. */
export function pastureStealBlocked(reply: CgiReply): boolean {
  const body = record(reply.data);
  const errorCode = ranchInventoryInt64(body?.errorCode);
  return ranchInventoryInt64(body?.ecode) === -20000n || errorCode === -10000n || errorCode === -11006n;
}
