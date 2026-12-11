import type { GameData } from '../../qq/gamedata.js';
import { experienceInteger as integer } from '../experience.js';

const LAND_TIME_REDUCTION = [10, 1810, 3610, 7210, 10810, 14410];

export interface MagicPoolPlanting {
  landId: number;
  cropId: number;
  plantTime: number;
  matureAt: number;
}

/** 0x72841c subtracts the land-level allowance before 0x7284fa adds the crop duration. */
export function magicPoolPlantings(lands: readonly Record<string, unknown>[], catalog: Pick<GameData, 'magicCrop'>): MagicPoolPlanting[] {
  return lands.flatMap((land) => {
    const landId = integer(land.landid);
    const cropId = integer(land.crop_id);
    const plantTime = integer(land.plantTime);
    const level = integer(land.level);
    if (!landId || landId < 0 || !cropId || cropId < 0 || plantTime === undefined || plantTime < 0 || level === undefined) return [];
    const crop = catalog.magicCrop(cropId);
    if (!crop) return [];
    const matureAt = plantTime + crop.growSeconds - (LAND_TIME_REDUCTION[level] ?? 0);
    return Number.isSafeInteger(matureAt) ? [{ landId, cropId, plantTime, matureAt }] : [];
  });
}
