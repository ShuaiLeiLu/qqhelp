interface Queue<Key> {
  get(key: Key): Promise<void> | undefined;
  set(key: Key, tail: Promise<void>): unknown;
  delete(key: Key): boolean;
}

const accountJobs = new Map<string, Promise<void>>();
const pastureTreasuryJobs = new WeakMap<object, Promise<void>>();
const magicEquipmentJobs = new WeakMap<object, Promise<void>>();

function enqueue<Key, Result>(queue: Queue<Key>, key: Key, fn: () => Promise<Result>): Promise<Result> {
  const result = (queue.get(key) ?? Promise.resolve()).then(fn);
  const tail = result.then(() => {}, () => {});
  queue.set(key, tail);
  return result.finally(() => {
    if (queue.get(key) === tail) queue.delete(key);
  });
}

/** One FIFO queue per (scope, key). Take a lock once at the entry to a resource operation. */
export function withAccountKeyedLock<T>(scope: string, key: string, fn: () => Promise<T>): Promise<T> {
  return enqueue(accountJobs, JSON.stringify([scope, key]), fn);
}

export function withPastureTreasury<T>(cgi: object, fn: () => Promise<T>): Promise<T> {
  return enqueue(pastureTreasuryJobs, cgi, fn);
}

export function withMagicEquipment<T>(cgi: object, fn: () => Promise<T>): Promise<T> {
  return enqueue(magicEquipmentJobs, cgi, fn);
}

export function withStorageWorkLock<T>(accountId: number, tab: string, fn: () => Promise<T>): Promise<T> {
  return withAccountKeyedLock('storage', JSON.stringify([accountId, tab]), fn);
}
