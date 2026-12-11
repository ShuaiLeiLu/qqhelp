import { AutomaticWorkSuspended, type CgiClient } from '../../qq/cgi.js';
import { withPastureTreasury } from './treasury.js';
import { bundledFamilyActivities, type FamilyActivities } from './activities.js';
import { familyRound } from './round.js';

type Window = { start: number; end: number };
type CacheEntry = { expired: number; value: unknown };
type CacheSnapshot = Record<string, CacheEntry>;
export interface FamilyEnvironment {
  now(): number;
  loadCache?(): { day: string; values: Record<string, string | CacheEntry> };
  saveCache?(day: string, values: CacheSnapshot): void;
  delay(seconds: number): Promise<void>;
  log(message: string): void;
  qq: string;
  cgi: Pick<CgiClient, 'callShark'>;
  animals: Record<number, string>;
  tools: Record<number, string>;
  activities?: FamilyActivities | null;
  harvest?: Window;
  party?: Window;
  ventures?: Window;
}

const offset = 8 * 3600_000;
function day(ms: number) { return new Date(ms + offset).toISOString().slice(0, 10); }
const loadedSchedules = new WeakMap<FamilyEnvironment['cgi'], RanchFamilySchedule>();

// Match the game's calendar even on a UTC server.
class PastureDate extends Date {
  constructor(value: number, month?: number, date?: number) {
    super(month === undefined ? value : Date.UTC(value, month, date) - offset);
  }
  private wall() { return new Date(this.getTime() + offset); }
  getFullYear() { return this.wall().getUTCFullYear(); }
  getMonth() { return this.wall().getUTCMonth(); }
  getDate() { return this.wall().getUTCDate(); }
  getDay() { return this.wall().getUTCDay(); }
  getHours() { return this.wall().getUTCHours(); }
  getMinutes() { return this.wall().getUTCMinutes(); }
  getSeconds() { return this.wall().getUTCSeconds(); }
  setHours(hour: number, min: number, sec: number, ms: number) {
    return this.setTime(this.wall().setUTCHours(hour, min, sec, ms) - offset);
  }
}

export class RanchFamilySchedule {
  get running() { return this.busy; }
  private entries?: CacheSnapshot;
  private saveAfter?: number;
  private cacheEnv?: FamilyEnvironment;
  private cacheTimer?: ReturnType<typeof setInterval>;
  private busy = false;
  private readonly roundState = { battleinfo: undefined };

  // Called by the host heartbeat, including while a request is in flight.
  tickCache() {
    const env = this.cacheEnv;
    if (this.saveAfter === undefined || !env?.saveCache || !this.entries) return;
    const now = env.now();
    if (Math.floor(now / 1000) <= this.saveAfter) return;
    env.saveCache(day(now), structuredClone(this.entries));
    this.saveAfter = undefined;
    this.stopCacheTimer();
  }

  private stopCacheTimer() {
    clearInterval(this.cacheTimer);
    this.cacheTimer = undefined;
  }

  private startCacheTimer(env: FamilyEnvironment) {
    if (!env.saveCache || this.cacheTimer || loadedSchedules.get(env.cgi) !== this) return;
    this.cacheTimer = setInterval(() => {
      try {
        this.tickCache();
      } catch (err) {
        this.stopCacheTimer();
        env.log('牧场家族缓存快照保存失败：' + String(err));
      }
    }, 1000);
    this.cacheTimer.unref?.();
  }

  private cacheEntries(env: FamilyEnvironment) {
    if (this.entries) return this.entries;
    const saved = env.loadCache?.();
    const entries: CacheSnapshot = Object.create(null);
    if (saved) {
      // Older snapshots assigned every string value the midnight following saved.day.
      const legacyExpiry = Date.parse(saved.day + 'T00:00:00+08:00') / 1000 + 86400;
      for (const [key, row] of Object.entries(saved.values)) {
        if (typeof row === 'string' && Number.isFinite(legacyExpiry)) {
          entries[key] = { expired: legacyExpiry, value: row };
        } else if (typeof row === 'object' && row && Object.hasOwn(row, 'value') && Number.isFinite(row.expired)) {
          entries[key] = { ...row };
        }
      }
    }
    this.entries = entries;
    return entries;
  }

  async run(rule: Record<string, unknown>, env: FamilyEnvironment, operation: 'full' | 'open_fudai' | 'sponsor_and_daily' = 'full') {
    let actions = 0;
    let last = '';
    let errorMessage = '';
    let authExpired = false;
    let retryAt = 0;
    if (this.busy) return { ok: true, ran: false, actions, summary: '牧场家族任务正在执行' };
    this.busy = true;
    const report = (s: string) => { last = s; env.log(s); };
    const active = (w?: Window) => Boolean(w && w.start <= env.now() / 1000 && env.now() / 1000 <= w.end);
    try {
      this.cacheEnv = env;
      if (operation === 'full' && env.loadCache) this.cacheEntries(env);
      if (env.saveCache) {
        const previous = loadedSchedules.get(env.cgi);
        if (previous !== this) {
          previous?.stopCacheTimer();
          loadedSchedules.set(env.cgi, this);
        }
        if (this.saveAfter !== undefined) this.startCacheTimer(env);
      }
      const activities = env.activities === undefined ? bundledFamilyActivities : env.activities;
      const sleep = await familyRound({
        state: this.roundState,
        activities: activities ?? { available: {}, sgactTime: '', sgtaskconf: [], sgshopconf: [], jllhconf: {}, jlqyConfig: {task:{index:[]}} },
        withTreasury: (run: () => Promise<void>) => withPastureTreasury(env.cgi, run),
        operation, player: { rule, uin: env.qq, platform: 14, version: 1 },
        time: { getString: env.now, getTime: () => Math.floor(env.now() / 1000) },
        Date: PastureDate, animaldata: env.animals, vtooldata: env.tools,
        MC_ShsgModule: { start_time: env.harvest ? day(env.harvest.start * 1000) : '', expire_time: env.harvest ? day(env.harvest.end * 1000) : '' },
        jlqy_expire_time: env.ventures ? day(env.ventures.end * 1000) : '',
        utils: { isActivityInPogress: (_: string, name: string) => active(name === 'MC_ShsgModule' ? env.harvest : env.party) },
        cache: { get: (k: string) => {
          const entry = this.cacheEntries(env)[k];
          return entry && Math.floor(env.now() / 1000) < entry.expired ? entry.value : undefined;
        }, set: (k: string, value: string) => {
          const now = Math.floor(env.now() / 1000);
          const expired = (Math.floor((now + 28800) / 86400) + 1) * 86400 - 28800;
          this.cacheEntries(env)[k] = { value, expired };
          this.saveAfter ??= now + 10;
          this.startCacheTimer(env);
        } },
        logger: { log: report, error: (s: string) => { errorMessage = s; report(s); } },
        delay: (seconds: number) => env.delay(seconds),
        request: async ({url, data}: {url: string; data: Record<string, string | number>}) => {
          const match = /^\{!(mc|nc)\}(\w+)$/.exec(url);
          if (!match) throw new Error('未知牧场家族接口');
          actions++;
          const reply = await env.cgi.callShark(match[1] as 'mc' | 'nc', match[2], data);
          if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil) {
            authExpired = Boolean(reply.authExpired);
            retryAt = reply.banUntil || reply.freqCooldownUntil || 0;
            throw new Error(reply.message);
          }
          if (reply.httpStatus && reply.httpStatus >= 500 && reply.httpStatus <= 509) return { __status__: reply.httpStatus };
          if (reply.data && typeof reply.data === 'object') return reply.data;
          return { direction: reply.message || '请求失败' };
        },
      });
      return { ok: !errorMessage, actions, authExpired, summary: errorMessage || last, nextWakeAt: Date.now() + sleep * 1000 };
    } catch (error) {
      if (error instanceof AutomaticWorkSuspended) throw error;
      const summary = error instanceof Error ? error.message : String(error);
      report(operation === 'full' && !authExpired && !retryAt
        ? '牧场出现故障,暂停10分钟后重试：' + summary : summary);
      return { ok: false, actions, authExpired, summary, nextWakeAt: retryAt || Date.now() + 600_000 };
    } finally {
      this.busy = false;
    }
  }
}
