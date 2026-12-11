import { orderDesktopLevels } from '../workers/modules/desktopListOrder.js';
function firstById(rows) {
    const first = new Map();
    for (const row of rows)
        if (!first.has(row.id))
            first.set(row.id, row);
    return first;
}
// GetAnimals populates the XML records before 0x697efc exchanges whole records by level.
function index(animals) {
    const ordered = orderDesktopLevels([...animals], row => row.level);
    return { ordered, quoteRow: firstById(animals), historyRow: firstById(ordered) };
}
const loaded = new WeakMap();
export function indexLoadedRanchSpecies(animals) {
    const catalog = index(animals);
    loaded.set(animals, catalog);
    return catalog;
}
export function ranchSpeciesCatalog(animals) {
    return loaded.get(animals) ?? index(animals);
}
