const treasuryJobs = new WeakMap<object, Promise<void>>();

/** The free-draw flag and the draw must be observed as one operation per account. */
export function withPastureTreasury<T>(client: object, run: () => Promise<T>): Promise<T> {
  const next = (treasuryJobs.get(client) ?? Promise.resolve()).then(run);
  treasuryJobs.set(client, next.then(() => {}, () => {}));
  return next;
}
