import { AutomaticWorkSuspended } from '../../qq/cgi.js';
import { withPastureTreasury } from './treasury.js';
import { bundledFamilyActivities } from './activities.js';
import { familyRound } from './round.js';
const offset = 8 * 3600_000;
function day(ms) { return new Date(ms + offset).toISOString().slice(0, 10); }
const loadedSchedules = new WeakMap();
// Match the game's calendar even on a UTC server.
class PastureDate extends Date {
    constructor(value, month, date) {
        super(month === undefined ? value : Date.UTC(value, month, date) - offset);
    }
    wall() { return new Date(this.getTime() + offset); }
    getFullYear() { return this.wall().getUTCFullYear(); }
    getMonth() { return this.wall().getUTCMonth(); }
    getDate() { return this.wall().getUTCDate(); }
    getDay() { return this.wall().getUTCDay(); }
    getHours() { return this.wall().getUTCHours(); }
    getMinutes() { return this.wall().getUTCMinutes(); }
    getSeconds() { return this.wall().getUTCSeconds(); }
    setHours(hour, min, sec, ms) {
        return this.setTime(this.wall().setUTCHours(hour, min, sec, ms) - offset);
    }
}
export class RanchFamilySchedule {
    get running() { return this.busy; }
    entries;
    saveAfter;
    cacheEnv;
    cacheTimer;
    busy = false;
    roundState = { battleinfo: undefined };
    // Called by the host heartbeat, including while a request is in flight.
    tickCache() {
        const env = this.cacheEnv;
        if (this.saveAfter === undefined || !env?.saveCache || !this.entries)
            return;
        const now = env.now();
        if (Math.floor(now / 1000) <= this.saveAfter)
            return;
        env.saveCache(day(now), structuredClone(this.entries));
        this.saveAfter = undefined;
        this.stopCacheTimer();
    }
    stopCacheTimer() {
        clearInterval(this.cacheTimer);
        this.cacheTimer = undefined;
    }
    startCacheTimer(env) {
        if (!env.saveCache || this.cacheTimer || loadedSchedules.get(env.cgi) !== this)
            return;
        this.cacheTimer = setInterval(() => {
            try {
                this.tickCache();
            }
            catch (err) {
                this.stopCacheTimer();
                env.log('牧场家族缓存快照保存失败：' + String(err));
            }
        }, 1000);
        this.cacheTimer.unref?.();
    }
    cacheEntries(env) {
        if (this.entries)
            return this.entries;
        const saved = env.loadCache?.();
        const entries = Object.create(null);
        if (saved) {
            // Older snapshots assigned every string value the midnight following saved.day.
            const legacyExpiry = Date.parse(saved.day + 'T00:00:00+08:00') / 1000 + 86400;
            for (const [key, row] of Object.entries(saved.values)) {
                if (typeof row === 'string' && Number.isFinite(legacyExpiry)) {
                    entries[key] = { expired: legacyExpiry, value: row };
                }
                else if (typeof row === 'object' && row && Object.hasOwn(row, 'value') && Number.isFinite(row.expired)) {
                    entries[key] = { ...row };
                }
            }
        }
        this.entries = entries;
        return entries;
    }
    async run(rule, env, operation = 'full') {
        let actions = 0;
        let last = '';
        let errorMessage = '';
        let authExpired = false;
        let retryAt = 0;
        if (this.busy)
            return { ok: true, ran: false, actions, summary: '牧场家族任务正在执行' };
        this.busy = true;
        const report = (s) => { last = s; env.log(s); };
        const active = (w) => Boolean(w && w.start <= env.now() / 1000 && env.now() / 1000 <= w.end);
        try {
            this.cacheEnv = env;
            if (operation === 'full' && env.loadCache)
                this.cacheEntries(env);
            if (env.saveCache) {
                const previous = loadedSchedules.get(env.cgi);
                if (previous !== this) {
                    previous?.stopCacheTimer();
                    loadedSchedules.set(env.cgi, this);
                }
                if (this.saveAfter !== undefined)
                    this.startCacheTimer(env);
            }
            const activities = env.activities === undefined ? bundledFamilyActivities : env.activities;
            const sleep = await familyRound({
                state: this.roundState,
                activities: activities ?? { available: {}, sgactTime: '', sgtaskconf: [], sgshopconf: [], jllhconf: {}, jlqyConfig: { task: { index: [] } } },
                withTreasury: (run) => withPastureTreasury(env.cgi, run),
                operation, player: { rule, uin: env.qq, platform: 14, version: 1 },
                time: { getString: env.now, getTime: () => Math.floor(env.now() / 1000) },
                Date: PastureDate, animaldata: env.animals, vtooldata: env.tools,
                MC_ShsgModule: { start_time: env.harvest ? day(env.harvest.start * 1000) : '', expire_time: env.harvest ? day(env.harvest.end * 1000) : '' },
                jlqy_expire_time: env.ventures ? day(env.ventures.end * 1000) : '',
                utils: { isActivityInPogress: (_, name) => active(name === 'MC_ShsgModule' ? env.harvest : env.party) },
                cache: { get: (k) => {
                        const entry = this.cacheEntries(env)[k];
                        return entry && Math.floor(env.now() / 1000) < entry.expired ? entry.value : undefined;
                    }, set: (k, value) => {
                        const now = Math.floor(env.now() / 1000);
                        const expired = (Math.floor((now + 28800) / 86400) + 1) * 86400 - 28800;
                        this.cacheEntries(env)[k] = { value, expired };
                        this.saveAfter ??= now + 10;
                        this.startCacheTimer(env);
                    } },
                logger: { log: report, error: (s) => { errorMessage = s; report(s); } },
                delay: (seconds) => env.delay(seconds),
                request: async ({ url, data }) => {
                    const match = /^\{!(mc|nc)\}(\w+)$/.exec(url);
                    if (!match)
                        throw new Error('未知牧场家族接口');
                    actions++;
                    const reply = await env.cgi.callShark(match[1], match[2], data);
                    if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil) {
                        authExpired = Boolean(reply.authExpired);
                        retryAt = reply.banUntil || reply.freqCooldownUntil || 0;
                        throw new Error(reply.message);
                    }
                    if (reply.httpStatus && reply.httpStatus >= 500 && reply.httpStatus <= 509)
                        return { __status__: reply.httpStatus };
                    if (reply.data && typeof reply.data === 'object')
                        return reply.data;
                    return { direction: reply.message || '请求失败' };
                },
            });
            return { ok: !errorMessage, actions, authExpired, summary: errorMessage || last, nextWakeAt: Date.now() + sleep * 1000 };
        }
        catch (error) {
            if (error instanceof AutomaticWorkSuspended)
                throw error;
            const summary = error instanceof Error ? error.message : String(error);
            report(operation === 'full' && !authExpired && !retryAt
                ? '牧场出现故障,暂停10分钟后重试：' + summary : summary);
            return { ok: false, actions, authExpired, summary, nextWakeAt: retryAt || Date.now() + 600_000 };
        }
        finally {
            this.busy = false;
        }
    }
}
