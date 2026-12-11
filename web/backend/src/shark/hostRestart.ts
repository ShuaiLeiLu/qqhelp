import { readSharkHostSettings } from '../db.js';
import { sharkPluginById } from './catalog.js';
import { createHash } from 'node:crypto';

type RestartMode = 'random' | 'newday' | 'random&newday';
const hourMs = 3600000;
const dayMs = 24 * hourMs;

// Raw arguments to 0x141564d00. The ordinary loader supplies T=clock+time_delta, R=time_delta.
export function sharkHostRestartDelay(account: string, plugin: string, mode: RestartMode,
  stampMs: number, referenceMs: number): number | undefined {
  if (!Number.isSafeInteger(stampMs) || !Number.isSafeInteger(referenceMs)) {
    throw new RangeError('Shark restart timestamps must be integer milliseconds');
  }
  let delay: number | undefined;
  if (mode !== 'newday' && stampMs >= referenceMs) {
    const timestamp = Buffer.alloc(8);
    timestamp.writeBigInt64LE(BigInt(stampMs));
    const digest = createHash('md5').update(account).update('\0').update(plugin).update('\0').update(timestamp).digest();
    const jitter = Number(digest.readBigUInt64LE() % BigInt(hourMs));
    delay = stampMs - referenceMs + 6 * hourMs + jitter;
  }
  if (mode !== 'random') {
    const nextDay = (Math.floor((stampMs + 8 * hourMs) / dayMs) + 1) * dayMs - 8 * hourMs + 1000;
    const untilNewDay = nextDay - referenceMs;
    if (untilNewDay >= 0 && (delay === undefined || untilNewDay < delay)) delay = untilNewDay;
  }
  return delay;
}

// Read the installation's calibration only when creating a host deadline.
export function sharkHostRestartAt(
  account: string, plugin: string, mode: RestartMode, loadedAt: number,
  timeDeltaMs = readSharkHostSettings().time_delta,
) {
  const entry = sharkPluginById(plugin);
  const identifier = entry?.dir === plugin ? entry.spz : plugin;
  return sharkHostRestartDelay(account, identifier, mode, loadedAt + timeDeltaMs, timeDeltaMs)!;
}
