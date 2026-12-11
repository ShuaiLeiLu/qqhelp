import { ranchOptionalInt32 } from './modules/ranchInventoryFields.js';
const experienceLimitKinds = ['ordinaryFarm', 'timeFarm', 'ranch'];
export const EMPTY_EXPERIENCE_LIMITS = { uid: '', ordinaryFarm: '', timeFarm: '', ranch: '', farmHelper: '', observedDays: {} };
export function mergeDesktopExperienceLimits(state, uid, day, limits) {
    const current = state.uid === uid ? state : { ...EMPTY_EXPERIENCE_LIMITS, uid };
    let merged = state;
    for (const kind of experienceLimitKinds) {
        const full = limits[kind];
        if (full === undefined || current[kind] >= day || (current.observedDays[kind] ?? '') >= day)
            continue;
        if (merged === state)
            merged = { ...current, observedDays: { ...current.observedDays } };
        merged[kind] = full ? day : '';
        merged.observedDays[kind] = day;
    }
    return merged;
}
/** 桌面 NCToday/MCToday 与农场助手 crop_exp_cap 各有独立的当日标记。 */
export class DailyExperienceLimits {
    storage;
    state;
    constructor(storage) {
        this.storage = storage;
    }
    current(refresh = false) {
        const uid = this.storage?.owner() ?? '';
        if (this.state?.uid !== uid || (refresh && this.storage)) {
            const saved = this.storage?.load();
            this.state = saved?.uid === uid ? { ...EMPTY_EXPERIENCE_LIMITS, ...saved } : { ...EMPTY_EXPERIENCE_LIMITS, uid };
        }
        return this.state;
    }
    isFull(kind, day) {
        return this.current(kind === 'ranch')[kind] === day;
    }
    // The desktop importer and the worker share one row across the farm and ranch.
    update(change) {
        const write = () => {
            const current = this.current(true);
            const next = change(current);
            if (next !== current)
                this.storage?.save(next);
            this.state = next;
        };
        if (this.storage?.transaction)
            this.storage.transaction(write);
        else
            write();
    }
    set(kind, day, full) {
        this.update(state => {
            if (state[kind] > day || (state.observedDays[kind] ?? '') > day)
                return state;
            const value = full ? day : '';
            if (state[kind] === value && state.observedDays[kind] === day)
                return state;
            return { ...state, [kind]: value, observedDays: { ...state.observedDays, [kind]: day } };
        });
    }
    clear(day, ...kinds) {
        this.update(state => {
            if (!kinds.some(kind => state[kind] || state.observedDays[kind] !== day))
                return state;
            const next = { ...state, observedDays: { ...state.observedDays } };
            for (const kind of kinds) {
                next[kind] = '';
                next.observedDays[kind] = day;
            }
            return next;
        });
    }
    reload() {
        this.state = undefined;
    }
}
export function experienceInteger(value) {
    if (typeof value !== 'number' && (typeof value !== 'string' || !/^-?\d+$/.test(value)))
        return undefined;
    const integer = Number(value);
    return Number.isSafeInteger(integer) ? integer : undefined;
}
/** 农牧游戏统计按北京时间换日。 */
export function experienceDay(serverSeconds) {
    return new Date((serverSeconds + 8 * 60 * 60) * 1000).toISOString().slice(0, 10);
}
/** Farm home 0x6fd28e reads user.exp before 0x6f1008 recalculates the account level. */
export function expToLevel(exp) {
    if (!Number.isFinite(exp) || exp <= 0)
        return 0;
    return Math.floor((Math.sqrt(1 + (4 * exp) / 100) - 1) / 2);
}
/** 0x69e650 and 0x6f1008 calculate the level from the signed low dword of cumulative experience. */
export function ranchExperienceLevel(exp) {
    const quotient = Math.trunc(((exp + 25) | 0) / 100);
    // The low dword of the x87 invalid integer result is zero for a negative square root.
    const level = (Math.sqrt(quotient) - 0.5) | 0;
    return exp >= 100 * (level + 1) * (level + 2) ? level + 1 : level;
}
export function farmHomeLevel(home) {
    if (!home)
        return;
    const user = home.user;
    const exp = ranchOptionalInt32(user?.exp ?? home.exp);
    if (exp !== undefined)
        return ranchExperienceLevel(exp);
    return experienceInteger(user?.level ?? user?.ugrade ?? home.level ?? home.ugrade);
}
export function desktopEcode(reply) {
    const value = reply.data?.ecode;
    // Keep the received spelling for the desktop comparison against the literal "0".
    return experienceInteger(value) === undefined ? undefined : String(value);
}
export function experienceReply(reply) {
    if (!reply.ok || reply.authExpired || !reply.data || typeof reply.data !== 'object' || Array.isArray(reply.data))
        return undefined;
    const data = reply.data;
    const code = experienceInteger(data.code);
    const error = experienceInteger(data.ecode ?? data.errorCode);
    if ((code !== undefined && code !== 1) || (error !== undefined && error !== 0))
        return undefined;
    return data;
}
export function confirmedExperienceWrite(reply) {
    const data = experienceReply(reply);
    if (!data)
        return undefined;
    return ['code', 'ecode', 'errorCode'].some((field) => experienceInteger(data[field]) !== undefined) ? data : undefined;
}
