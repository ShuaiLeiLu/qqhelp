/** The desktop rejects automatic submissions while this callback is queued or active. */
export class FriendSmallHandJobs {
  private readonly pending = new Set<symbol>();

  begin(mode: 'automatic' | 'manual'): (() => void) | undefined {
    if (mode === 'automatic' && this.pending.size > 0) return;
    const job = Symbol();
    this.pending.add(job);
    return () => { this.pending.delete(job); };
  }

  reset(): void {
    this.pending.clear();
  }
}
