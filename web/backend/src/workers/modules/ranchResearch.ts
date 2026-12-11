import { isRetryableError, type CgiReply } from '../../qq/cgi.js';
import type { AnimalInfo } from '../../qq/gamedata.js';
import { ranchSpeciesCatalog } from '../../qq/ranchSpeciesCatalog.js';
import { experienceInteger as integer } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64 } from './ranchInventoryFields.js';
import { ranchPastureReadAt } from './ranchProducts.js';

export const ranchResearchHouses = [
  { key: 'wo', field: 'den', item: '2', target: 0, type: 1, label: '窝' },
  { key: 'pe', field: 'shed', item: '3', target: 1, type: 2, label: '棚' },
] as const;

export type RanchResearchHouse = typeof ranchResearchHouses[number];

function record(value: unknown): Record<string, unknown> | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Record<string, unknown>;
}

/** Enter 0x69E408 reads items.2.lv into den and items.3.lv into shed. */
export function ranchResearchLevel(pasture: Record<string, unknown> | null, house: RanchResearchHouse): number | undefined {
  const items = pasture?.items;
  const level = ranchBuildingLevel(items, house.item);
  if (level !== undefined || ranchPastureReadAt(pasture) === undefined) return level;
  if (items === undefined) return;
  // Native dotted-name lookup returns the numeric key prefix on non-object JSON roots.
  return record(items) ? 0 : Number(house.item);
}

export function ranchBuildingLevel(data: unknown, key: '2' | '3'): number | undefined {
  const lv = record(record(data)?.[key])?.lv;
  return lv === undefined ? undefined : ranchInventoryInt32(lv);
}

/** OpenWoPe uses the opposite pair of keys from a pasture Enter. */
export function ranchUpgradedHouseLevels(reply: CgiReply) {
  const data = ranchResearchReceipt(reply);
  if (!data || ranchInventoryInt64(data.code) !== 1n) return;
  return { wo: ranchBuildingLevel(data, '3') ?? 0, pe: ranchBuildingLevel(data, '2') ?? 0 };
}

/** 0x6a8ae4 stores the returned index but uses the per-house array ordinal for writes. */
export function ranchResearchSlots(pasture: Record<string, unknown>, house: RanchResearchHouse) {
  const research = record(pasture.researchext);
  const slots = research?.[house.field];
  if (!Array.isArray(slots)) return [];
  const offset = house.key === 'pe' && Array.isArray(research?.den) ? research.den.length : 0;
  return slots.flatMap((value, ordinal) => {
    const row = record(value);
    if (!row) return [];
    return [{
      ordinal, displayIndex: (offset + ranchInventoryInt32(row.index)) | 0,
      animalId: ranchInventoryInt32(row.animalid), endTime: Number(ranchInventoryInt64(row.endtime)),
    }];
  });
}

/** 0x68FA14 and 0x68F764 build the two selector lists from animal.xml. */
export function ranchResearchCandidates(animals: readonly AnimalInfo[], house: RanchResearchHouse, level: number) {
  return ranchSpeciesCatalog(animals).ordered.filter((animal) => animal.researchable && animal.shopHouse === house.key
    && (animal.researchHouseLevel ?? 0) <= level && !animal.coinExpOnly);
}

/** 0x6A91C8 prefers unfinished den entries and gives unfinished shed entries a second draw. */
export function pickRanchResearchAnimal(
  target: string, house: RanchResearchHouse, level: number, animals: readonly AnimalInfo[],
  byId: (id: number) => AnimalInfo | undefined, isThreeStar?: (animal: AnimalInfo) => boolean,
): AnimalInfo | undefined {
  const selection = target.trim();
  if (selection === '不科研') return;
  const id = integer(selection === '随机' || selection === '自动选择' || !selection ? '0' : selection);
  if (id === undefined || id < 0) return;
  let selectedId = id;
  if (id === 0) {
    const all = ranchResearchCandidates(animals, house, level);
    const unfinished = all.filter((animal) => !isThreeStar?.(animal));
    const candidates = house.key === 'pe' ? [...unfinished, ...all] : unfinished.length ? unfinished : all;
    if (!candidates.length) return;
    selectedId = candidates[Math.floor(Math.random() * candidates.length)].id;
  }
  const animal = byId(selectedId);
  return animal?.researchable && (animal.researchHouseLevel ?? 0) <= level ? animal : undefined;
}

/** 0x6A6FA4 consumes a query for the current building level before issuing an upgrade. */
export function ranchHouseCanUpgrade(reply: CgiReply, level: number | undefined, balance: number | bigint | undefined): boolean {
  const data = ranchResearchReceipt(reply);
  if (!data || level === undefined || balance === undefined || data.iscdtime) return false;
  const requiredLevel = ranchInventoryInt64(data.level);
  const cost = ranchInventoryInt64(data.money);
  return level >= requiredLevel && cost > 0n && balance >= cost;
}

/** 0x6e3c4b saves the low dword of money for the signed decimal conversion at 0x40d0a8. */
export function ranchUpgradeLog(reply: CgiReply, house: RanchResearchHouse): string {
  return `升级${house.label}等级成功 金币${ranchInventoryInt32(record(reply.data)?.money)}`;
}

function ranchResearchReceipt(reply: CgiReply): Record<string, unknown> | undefined {
  const data = record(reply.data);
  if (data && !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil && !reply.notFriend
    && !reply.httpStatus && data.errorContent !== '请重新登录' && !isRetryableError(data)) return data;
}

export function ranchResearchCode(reply: CgiReply): bigint | undefined {
  const data = ranchResearchReceipt(reply);
  if (data) return ranchInventoryInt64(data.ecode);
}
