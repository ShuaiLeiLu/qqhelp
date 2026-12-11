export type FarmCache = Record<string, { expires: number; value: unknown }>;

// These keys were persisted by the previous adapter for numeric setCache arguments.
const ignoredLegacyKeys = new Set([
  'exchange_coupon_done', 'coupon_exchange_9107', 'coupon_exchange_9201', 'sm_dailydata',
  'wishtree_helpdata', 'wish_gift_data', 'xiaoxian_gongfeng_done', 'xiaoxian_addfris_sent',
]);

function tenYearsFrom(now: number) {
  const offset = 8 * 3600_000;
  const beijing = new Date(Math.floor(now) * 1000 + offset);
  beijing.setUTCFullYear(beijing.getUTCFullYear() + 10);
  return beijing.getTime() - offset;
}

export function farmCache(saved: FarmCache, clock: () => number, persist: (data: FarmCache) => void, active: () => void) {
  const data: FarmCache = Object.assign(Object.create(null), structuredClone(saved));
  let migrated = false;
  for (const [key, item] of Object.entries(data)) {
    if (ignoredLegacyKeys.has(key)) {
      delete data[key];
      migrated = true;
    } else if (key.startsWith('shopstat_') && item.expires === 0) {
      // Older forever entries have no write timestamp. Anchor the conversion once at upgrade.
      data[key] = { ...item, expires: tenYearsFrom(clock()) };
      migrated = true;
    }
  }
  const save = () => persist(structuredClone(data));
  if (migrated) save();
  let saveAfter: number | undefined;
  const changed = () => { saveAfter ??= Math.floor(clock()) + 10; };
  return {
    tick() {
      if (saveAfter === undefined || Math.floor(clock()) <= saveAfter) return;
      save();
      saveAfter = undefined;
    },
    get(key: string) {
      if (typeof key !== 'string') return;
      const entry = data[key];
      if (entry && clock() * 1000 < entry.expires) return entry.value;
    },
    set(key: string, value: unknown, mode: number | 'forever') {
      if (typeof key !== 'string' || mode !== 'forever') return;
      active();
      data[key] = { value, expires: tenYearsFrom(clock()) };
      changed();
    },
    delete(key: string) {
      active();
      if (Object.hasOwn(data, key)) {
        delete data[key];
        changed();
      }
    },
  };
}
