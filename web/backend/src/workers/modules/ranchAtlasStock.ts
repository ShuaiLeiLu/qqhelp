import type { AnimalInfo } from '../../qq/gamedata.js';
import { ranchSpeciesCatalog } from '../../qq/ranchSpeciesCatalog.js';

type House = AnimalInfo['house'];
type Progress = { lit: boolean; stars: number };

interface AtlasStockSelection {
  animals: readonly AnimalInfo[];
  series: ReadonlyMap<number, string>;
  seriesDeficit?: (id: number) => number;
  progress: (animal: AnimalInfo) => Progress | undefined;
  canStock: (animal: AnimalInfo) => boolean;
  free: Record<House, number>;
  threeStars: boolean;
}

/** 0x6aca88 plans the two ordinary houses separately in the original series order. */
export function planRanchAtlasStock(ctx: AtlasStockSelection): Record<House, number[]> {
  const progress = new Map<AnimalInfo, Progress>();
  const deficits = new Map<number, number>();
  const unknownSeries = new Set<number>();
  for (const animal of ctx.animals) {
    const state = ctx.progress(animal);
    if (state) progress.set(animal, state);
    if (ctx.seriesDeficit) continue;
    const series = animal.seriesId;
    if (!series) continue;
    if (!state) unknownSeries.add(series);
    else if (!state.lit) deficits.set(series, (deficits.get(series) ?? 0) + 1);
  }
  const unfinished = [...ctx.series.keys()].flatMap((id) => {
    const missing = ctx.seriesDeficit?.(id) ?? deficits.get(id) ?? 0;
    return !unknownSeries.has(id) && missing > 0 ? [{ id, missing }] : [];
  });
  const ordered = ranchSpeciesCatalog(ctx.animals).ordered.filter((animal) => !animal.goldDiamond &&
    ctx.free[animal.house] > 0 && progress.has(animal) && ctx.canStock(animal));
  const unlit = ordered.filter((animal) => !progress.get(animal)?.lit);

  const best: Record<House, number[]> = { wo: [], pe: [] };
  for (const house of ['wo', 'pe'] as const) {
    const free = ctx.free[house];
    if (free <= 0) continue;
    const scratch: number[] = [];
    let bestMissing = Infinity;
    const houseUnlit = unlit.filter((animal) => animal.house === house);
    for (const { id, missing } of unfinished) {
      const members = houseUnlit.filter((animal) => animal.seriesId === id).slice(0, free);
      // 0x6acd2a writes a candidate prefix. 0x6acd9f copies the entire buffer, including its existing tail.
      for (const [index, animal] of members.entries()) scratch[index] = animal.id;
      if (members.length && missing < bestMissing) {
        best[house] = [...scratch];
        bestMissing = missing;
      }
    }
  }
  // The first ten scans have identical inputs. The eleventh admits unlit animals outside the series.
  if (unfinished.length && !best.wo.length && !best.pe.length) {
    for (const house of ['wo', 'pe'] as const) {
      best[house] = unlit.filter((animal) => animal.house === house).slice(0, ctx.free[house]).map(({ id }) => id);
    }
  }
  if (ctx.threeStars) {
    for (const house of ['wo', 'pe'] as const) {
      if (!best[house].length) {
        best[house] = ordered.filter((animal) => animal.house === house && (progress.get(animal)?.stars ?? 3) < 3).map(({ id }) => id);
      }
    }
  }
  return best;
}
