/** The desktop rejects automatic submissions while this callback is queued or active. */
export class FriendSmallHandJobs {
    pending = new Set();
    begin(mode) {
        if (mode === 'automatic' && this.pending.size > 0)
            return;
        const job = Symbol();
        this.pending.add(job);
        return () => { this.pending.delete(job); };
    }
    reset() {
        this.pending.clear();
    }
}
