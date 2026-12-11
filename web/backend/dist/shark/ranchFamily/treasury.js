const treasuryJobs = new WeakMap();
/** The free-draw flag and the draw must be observed as one operation per account. */
export function withPastureTreasury(client, run) {
    const next = (treasuryJobs.get(client) ?? Promise.resolve()).then(run);
    treasuryJobs.set(client, next.then(() => { }, () => { }));
    return next;
}
