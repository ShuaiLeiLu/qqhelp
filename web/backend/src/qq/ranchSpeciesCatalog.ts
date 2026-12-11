import type { AnimalInfo } from './gamedata.js';
import { orderDesktopLevels } from '../workers/modules/desktopListOrder.js';

function firstById(rows: readonly AnimalInfo[]) {
  const first = new Map<number, AnimalInfo>();
  for (const row of rows) if (!first.has(row.id)) first.set(row.id, row);
  return first;
}

// GetAnimals populates the XML records before 0x697efc exchanges whole records by level.
function index(animals: readonly AnimalInfo[]) {
  const ordered = orderDesktopLevels([...animals], row => row.level);
  return { ordered, quoteRow: firstById(animals), historyRow: firstById(ordered) };
}

const loaded = new WeakMap<readonly AnimalInfo[], ReturnType<typeof index>>();

export function indexLoadedRanchSpecies(animals: readonly AnimalInfo[]) {
  const catalog = index(animals);
  loaded.set(animals, catalog);
  return catalog;
}

export function ranchSpeciesCatalog(animals: readonly AnimalInfo[]) {
  return loaded.get(animals) ?? index(animals);
}
