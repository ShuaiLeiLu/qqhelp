export function hasOperationReply(reply) {
    return Boolean(reply.raw && reply.data && typeof reply.data === 'object' && !reply.authExpired && !reply.notFriend
        && !reply.banUntil && !reply.freqCooldownUntil);
}
export class OperationFrequency {
    count = 0;
    lastRefreshCount = 0;
    warningId = 0;
    pending;
    warning;
    reset() {
        this.count = 0;
        this.lastRefreshCount = 0;
        this.pending = undefined;
        this.warning = undefined;
    }
    /** MyNCTimer at 0x76c25d and MyMCTimer at 0x76be5e sample their own counters. */
    timedRefresh(minutes, activeFriends, now) {
        if (this.pending || this.warning)
            return;
        const previous = this.lastRefreshCount;
        const operations = this.count - previous;
        if (previous > 0 && operations > 0 && Math.floor(minutes * 60 / operations) + Math.floor(activeFriends / 100) <= 1) {
            this.pending = { id: ++this.warningId, operations, showAt: now + 60_000 };
        }
        else
            this.lastRefreshCount = this.count;
    }
    showWarning(now) {
        if (!this.pending || now < this.pending.showAt)
            return;
        const { id, operations } = this.pending;
        this.pending = undefined;
        return this.warning = { id, operations };
    }
    dismissWarning() {
        // The native timer records the next baseline after the warning dialog returns.
        if (this.pending || this.warning)
            this.lastRefreshCount = this.count;
        this.pending = undefined;
        this.warning = undefined;
    }
}
