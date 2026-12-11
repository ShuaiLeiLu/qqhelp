import { experienceInteger as integer } from '../experience.js';

export type SeedLockKind = 'plant' | 'sell';
export type SeedLockLookup = (kind: SeedLockKind, id: number) => boolean;

interface SeedLockRow { cId: number }

export interface DesktopSeedLockDocument {
  SeedsLock: SeedLockRow[];
  SeedsSaleLock: SeedLockRow[];
}

export const EMPTY_SEED_LOCKS: DesktopSeedLockDocument = { SeedsLock: [], SeedsSaleLock: [] };

/** 0x6c2864 and 0x6c29c4 read independent lists containing cId objects. */
export class DesktopSeedBagLocks {
  private readonly lists: Record<SeedLockKind, Set<number>>;

  constructor(document: DesktopSeedLockDocument) {
    const ids = (value: unknown): Set<number> => new Set(Array.isArray(value) ? value.flatMap((item) => {
      const id = item && typeof item === 'object' ? integer(item.cId) : undefined;
      return id !== undefined && id > 0 && id <= 0x7fffffff ? [id] : [];
    }) : []);
    this.lists = { plant: ids(document.SeedsLock), sell: ids(document.SeedsSaleLock) };
  }

  has(kind: SeedLockKind, id: number): boolean {
    return this.lists[kind].has(id);
  }

  toggle(kind: SeedLockKind, ids: readonly number[]): Array<{ id: number; locked: boolean }> {
    const list = this.lists[kind];
    return Array.from(new Set(ids), (id) => {
      const locked = !list.delete(id);
      if (locked) list.add(id);
      return { id, locked };
    });
  }

  document(): DesktopSeedLockDocument {
    return {
      SeedsLock: Array.from(this.lists.plant, (cId) => ({ cId })),
      SeedsSaleLock: Array.from(this.lists.sell, (cId) => ({ cId })),
    };
  }
}
