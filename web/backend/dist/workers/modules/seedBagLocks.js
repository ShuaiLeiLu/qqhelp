import { experienceInteger as integer } from '../experience.js';
export const EMPTY_SEED_LOCKS = { SeedsLock: [], SeedsSaleLock: [] };
/** 0x6c2864 and 0x6c29c4 read independent lists containing cId objects. */
export class DesktopSeedBagLocks {
    lists;
    constructor(document) {
        const ids = (value) => new Set(Array.isArray(value) ? value.flatMap((item) => {
            const id = item && typeof item === 'object' ? integer(item.cId) : undefined;
            return id !== undefined && id > 0 && id <= 0x7fffffff ? [id] : [];
        }) : []);
        this.lists = { plant: ids(document.SeedsLock), sell: ids(document.SeedsSaleLock) };
    }
    has(kind, id) {
        return this.lists[kind].has(id);
    }
    toggle(kind, ids) {
        const list = this.lists[kind];
        return Array.from(new Set(ids), (id) => {
            const locked = !list.delete(id);
            if (locked)
                list.add(id);
            return { id, locked };
        });
    }
    document() {
        return {
            SeedsLock: Array.from(this.lists.plant, (cId) => ({ cId })),
            SeedsSaleLock: Array.from(this.lists.sell, (cId) => ({ cId })),
        };
    }
}
