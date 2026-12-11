import type { CropInfo } from '../../qq/gamedata.js';
import { seedMixBookStars } from './seedMix.js';

export const TIME_ATLAS_FIRST = '点亮图鉴';
export const TIME_ATLAS_FAST = '急速点亮(收获一季挖掉)';
export const TIME_ATLAS_THREE = '点亮3星图鉴';
type TimeAtlasStrategy = typeof TIME_ATLAS_FIRST | typeof TIME_ATLAS_FAST | typeof TIME_ATLAS_THREE;

/** 0x6c25b0 checks harvest counters on catalogue entries before permitting early digging. */
export function hasAtlasHarvest(crops: readonly CropInfo[], history: ReadonlyMap<number, number | null>): boolean {
  return crops.some((crop) => (history.get(crop.id) ?? 0) > 0);
}

/** 0x6c25b0 accepts the first eligible replacement in catalogue order before digging. */
export function quickAtlasReplacement(crops: readonly CropInfo[], history: ReadonlyMap<number, number | null>,
  occupied: ReadonlySet<number>, eligible: (crop: CropInfo) => boolean): CropInfo | undefined {
  return crops.find((crop) => !occupied.has(crop.id) && (!history.has(crop.id) || history.get(crop.id) === 0) && eligible(crop));
}

export function isTimeAtlasStrategy(strategy: string): strategy is TimeAtlasStrategy {
  return strategy === TIME_ATLAS_FIRST || strategy === TIME_ATLAS_FAST || strategy === TIME_ATLAS_THREE;
}

/** 0x74ab88 scans the native catalogue twice for unlit crops, then repeats both passes for the three-star mode. */
export function selectTimeAtlasCrop(
  strategy: TimeAtlasStrategy,
  crops: readonly CropInfo[],
  history: ReadonlyMap<number, number | null>,
  allocated: ReadonlySet<number>,
  held: (crop: CropInfo) => boolean,
  buyable: (crop: CropInfo) => boolean,
): CropInfo | undefined {
  const first = crops.filter((crop) => !allocated.has(crop.id) && (history.get(crop.id) === 0 || !history.has(crop.id)));
  const unlit = first.find(held) ?? first.find(buyable);
  if (unlit || strategy !== TIME_ATLAS_THREE) return unlit;

  // 0x707fa0 leaves the unlit marker only when harvestNumber is zero. A positive count can still have zero stars.
  const unfinished = crops.filter((crop) => {
    const amount = history.get(crop.id);
    if (allocated.has(crop.id) || amount === undefined || amount === null || amount <= 0) return false;
    const stars = seedMixBookStars(crop, amount);
    return stars !== null && stars < 3;
  });
  return unfinished.find(held) ?? unfinished.find(buyable);
}
