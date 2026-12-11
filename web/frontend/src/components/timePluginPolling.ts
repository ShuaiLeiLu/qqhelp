import type { TimePluginStatus } from '../api';

export type TimePanelAction = 'sync' | 'refresh' | 'yard' | 'harvest' | 'ripen' | 'dig' | 'score' | 'steal';
type Snapshot = TimePluginStatus;

function fresh(snapshot: Snapshot, interval: number) {
  return snapshot.homeAt !== undefined && snapshot.now !== undefined &&
    snapshot.now - snapshot.homeAt <= (interval || 60) * 60 + 60;
}

// One instance belongs to a mounted, authorized account panel. Both clocks
// share in-flight cache reads. Only entry synchronization may request game data here.
export function startTimePanelPolling(
  read: (signal: AbortSignal) => Promise<Snapshot>,
  publish: (snapshot: Snapshot, full: boolean) => void,
  sync: () => Promise<boolean>,
  report: (error: unknown) => void,
  interval: number,
) {
  const controller = new AbortController();
  const { signal } = controller;
  let pending: Promise<Snapshot> | undefined;
  let running = false;
  let ticking = false;
  let homeRevision = 0, yardRevision = 0, stealRevision = 0;
  const cache = () => pending ??= read(signal).finally(() => { pending = undefined; });

  async function load(full: boolean) {
    signal.throwIfAborted();
    const snapshot = await cache();
    signal.throwIfAborted();
    if (full) {
      homeRevision = snapshot.homeRevision ?? 0;
      yardRevision = snapshot.yard?.revision ?? 0;
    }
    stealRevision = snapshot.steal?.syncRevision ?? 0;
    publish(snapshot, full);
    return snapshot;
  }

  function wait(ms: number) {
    signal.throwIfAborted();
    return new Promise<void>((resolve, reject) => {
      const cancel = () => { clearTimeout(timer); reject(signal.reason); };
      const timer = setTimeout(() => { signal.removeEventListener('abort', cancel); resolve(); }, ms);
      signal.addEventListener('abort', cancel, { once: true });
    });
  }

  const heartbeat = setInterval(async () => {
    if (ticking) return;
    ticking = true;
    try {
      const snapshot = await load(false);
      const finished = running && !snapshot.running;
      running = snapshot.running;
      if (finished) await load(true);
    } catch (error) { if (!signal.aborted) report(error); }
    finally { ticking = false; }
  }, 1000);
  void (async () => {
    try {
      const initial = await load(true);
      running = initial.running;
      if (!signal.aborted && !fresh(initial, interval) && await sync()) {
        await wait(4000);
        await load(true);
      }
    } catch (error) { if (!signal.aborted) report(error); }
  })();

  return {
    signal,
    async after(action: TimePanelAction) {
      const beforeHome = homeRevision, beforeYard = yardRevision, beforeSteal = stealRevision;
      const limit = action === 'refresh' || action === 'yard' ? 6 : action === 'score' || action === 'steal' ? 10 : 8;
      for (let i = 0; i < limit; i++) {
        await wait(3000);
        let next: Snapshot;
        try { next = await load(true); }
        catch (error) { if (signal.aborted) throw error; continue; }
        if (action === 'refresh' && fresh(next, interval)) return true;
        if (action === 'yard' && (next.yard?.revision ?? 0) > beforeYard) return true;
        if (action === 'score' && next.score) return true;
        if (action === 'steal' && next.steal?.logs.length &&
          next.steal.syncRevision > beforeSteal) return true;
        if (['dig', 'ripen', 'harvest'].includes(action) && next.homeAt !== undefined &&
          (next.homeRevision ?? 0) > beforeHome) return true;
      }
      return false;
    },
    stop() { clearInterval(heartbeat); controller.abort(); },
  };
}
