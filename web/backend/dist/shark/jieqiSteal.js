import { confirmedExperienceWrite, experienceInteger as integer } from '../workers/experience.js';
import { farmFriendId, farmFriendLandSnapshot } from '../workers/modules/farmFriends.js';
import { timeYardBlocked, timeYardReply, timeYardWriteUnknown } from '../workers/modules/timeYard.js';
export const EMPTY_JIEQI_STEAL_STATE = { day: '', used: {}, claimed: [], confirmed: 0, limited: false };
const growSeconds = 68_400;
const watchSeconds = 900;
const watchInterval = 2000;
const stealEndpoint = 'cgi_farm_steal_v2?mod=farmlandstatus&act=scrounge';
function row(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
function dayKey(date) {
    return `${date.getFullYear()}-${date.getMonth() + 1}-${date.getDate()}`;
}
/** stealSeeds.jsc 4980: first range wins, including ranges that wrap from Sunday to Monday. */
function dailyQuota(raw, day, counts) {
    const text = String(raw || '').trim();
    if (!text) {
        let largest = 0;
        for (let i = 1; i < 4; i++)
            if ((counts[i] ?? 0) > (counts[largest] ?? 0))
                largest = i;
        return Array.from({ length: 4 }, (_, index) => index === largest ? 4 : 2);
    }
    for (const entry of text.split('|')) {
        const match = entry.match(/^\s*(\d+)\s*(?:-\s*(\d+))?\s*=\s*([\d，,\s]+)$/);
        if (!match)
            continue;
        const from = Number(match[1]);
        const to = Number(match[2] ?? match[1]);
        if (from < 1 || from > 7 || to < 1 || to > 7)
            continue;
        if ((day - from + 7) % 7 > (to - from + 7) % 7)
            continue;
        const values = match[3].split(/[,，]/).map((value) => integer(value.trim()) ?? 0);
        return Array.from({ length: 4 }, (_, index) => values[index] ?? 0);
    }
    return [0, 0, 0, 0];
}
function targetAt(raw, owner, nick, place) {
    const plot = row(raw);
    const crop = integer(plot?.a);
    const planted = integer(plot?.q);
    if (!crop || crop < 0 || !planted || planted < 0)
        return;
    const land = integer(plot?.s);
    const factor = land === 2 || land === 4 ? 0.8 : land === 8 ? 0.75 : land === 16 || land === 32 ? 0.72 : 1;
    return { owner, nick, place, crop, planted, availableAt: planted + Math.ceil(growSeconds * factor) };
}
function claimKey(plot) {
    return `${plot.owner}/${plot.place}/${plot.crop}/${plot.planted}`;
}
function confirmsSeasonalSeed(reply, target) {
    if (!reply.ok || !Array.isArray(reply.data) || reply.data.length !== 1)
        return false;
    const reward = row(reply.data[0]);
    return !!reward && (reward.ecode === undefined || integer(reward.ecode) === 0)
        && integer(reward.farmlandIndex) === target.place && integer(reward.seedId) === target.crop
        && integer(reward.isTerm24Seed) === 1 && (integer(reward.harvest) ?? 0) > 0;
}
class ScanStopped {
    reply;
    constructor(reply) {
        this.reply = reply;
    }
}
class StealPanel {
    day = '';
    confirmed = 0;
    syncRevision = 0;
    plan;
    direction;
    logs = [];
    remaining = [];
    scanned = 0;
    watching = 0;
    record(message, now) {
        this.syncRevision++;
        this.logs.unshift('[' + now.toLocaleTimeString('zh-CN', { hour12: false }) + '] ' + message);
        if (this.logs.length > 50)
            this.logs.length = 50;
    }
}
export class SharkJieqiStealRunner {
    context;
    running = false;
    revision = 0;
    completedDay = {};
    lastSource = 'desktop';
    panels = { desktop: new StealPanel(), plugin: new StealPanel() };
    panelSnapshot(source = this.lastSource) {
        const panel = this.panels[source];
        const today = dayKey(new Date(this.context.now() * 1000));
        const current = panel.day === today;
        return { ...this.snapshot(source), syncRevision: panel.syncRevision, plan: current ? panel.plan : undefined,
            direction: current ? panel.direction : undefined, logs: current ? panel.logs.slice() : [] };
    }
    delay;
    constructor(context) {
        this.context = context;
        this.delay = context.delay ?? ((ms) => new Promise((resolve) => setTimeout(resolve, ms)));
    }
    invalidateScan() {
        this.revision++;
        this.panels[this.lastSource].watching = 0;
    }
    rulesChanged(reloaded) {
        this.invalidateScan();
        delete this.completedDay.desktop;
        if (reloaded) {
            delete this.completedDay.plugin;
            this.resetPanel('plugin');
        }
    }
    get busy() { return this.running; }
    resetHost() {
        this.invalidateScan();
        this.completedDay = {};
        for (const source of ['desktop', 'plugin'])
            this.resetPanel(source);
    }
    resetPanel(source) {
        const panel = new StealPanel();
        panel.syncRevision = this.panels[source].syncRevision + 1;
        this.panels[source] = panel;
        return panel;
    }
    snapshot(source = this.lastSource) {
        const today = dayKey(new Date(this.context.now() * 1000));
        const stored = this.context.readState();
        const panel = this.panels[source];
        const { scanned, watching, remaining } = panel.day === today ? panel : { scanned: 0, watching: 0, remaining: [] };
        const counts = source === 'plugin' ? panel : stored;
        return { scanned, watching, remaining: [...remaining], confirmed: counts.day === today ? counts.confirmed : 0,
            complete: this.completedDay[source] === today || (stored.day === today && stored.limited), running: this.running && this.lastSource === source };
    }
    start(rule, allowed, manual = false, source = 'desktop') {
        if (!allowed() || (!manual && (rule.enable_time === false || !rule.jq_steal_enable)))
            return;
        const now = new Date(this.context.now() * 1000);
        const today = dayKey(now);
        const stored = this.context.readState();
        const complete = this.completedDay[source] === today || (stored.day === today && stored.limited);
        if (this.running || complete) {
            if (manual && source === 'plugin') {
                const panel = this.panels.plugin.day === today ? this.panels.plugin : this.resetPanel(source);
                panel.day = today;
                panel.record(this.running ? '已有偷取周期在执行，忽略本次手动触发' : '今日已完成偷取，明天再来', now);
            }
            return;
        }
        const state = stored.day === today ? { ...stored, used: { ...stored.used }, claimed: [...stored.claimed] }
            : { ...EMPTY_JIEQI_STEAL_STATE, day: today, used: {}, claimed: [] };
        const revision = this.revision;
        const active = () => revision === this.revision && allowed() && dayKey(new Date(this.context.now() * 1000)) === today;
        this.running = true;
        this.lastSource = source;
        const panel = this.panels[source].day === today ? this.panels[source] : this.resetPanel(source);
        if (source === 'plugin' && !manual && panel.day !== today)
            panel.record('新的一天，偷取计划与配额已重置', now);
        panel.day = today;
        if (source === 'desktop') {
            panel.remaining = [];
            panel.scanned = 0;
            panel.watching = 0;
        }
        return this.cycle(rule, state, active, source, panel).catch((error) => {
            if (error instanceof ScanStopped) {
                panel.direction = error.reply.message;
                return { summary: error.reply.message, stopped: error.reply };
            }
            if (source === 'plugin' && active()) {
                panel.direction = `${manual ? '手动执行异常' : '执行异常'}[${error instanceof Error ? error.message : String(error)}]`;
                panel.record(panel.direction, new Date(this.context.now() * 1000));
            }
            throw error;
        }).then(result => {
            if (active() && (source === 'desktop' || result.stopped) && panel.logs[0]?.endsWith(' ' + result.summary) !== true)
                panel.record(result.summary, new Date(this.context.now() * 1000));
            return result;
        }).finally(() => {
            this.running = false;
            panel.watching = 0;
        });
    }
    async request(path, fields) {
        const reply = await this.context.cgi.callShark('nc', path, fields);
        if (timeYardBlocked(reply))
            throw new ScanStopped(reply);
        return reply;
    }
    async roster(rule, local, active) {
        const { uid, qq } = this.context.owner();
        const friends = new Map();
        const add = (raw) => {
            const friend = row(raw);
            const id = farmFriendId(friend?.uId);
            if (id && id !== uid && farmFriendId(friend?.uin) !== qq && !friends.has(id)) {
                friends.set(id, String(friend?.nickname || friend?.nick || id));
            }
        };
        const specified = String(rule.jq_steal_friends || '').split(/[,，\s]+/).filter(Boolean);
        for (const uin of specified) {
            if (!active())
                break;
            if (!farmFriendId(uin))
                continue;
            const friend = await this.request('cgi_farm_getFriendList', { uinlist: uin });
            if (friend.ok && Array.isArray(friend.data))
                add(friend.data[0]);
            await this.delay(1000);
        }
        const raw = rule.jq_steal_other_hour;
        const hour = raw === undefined || raw === null || raw === '' ? -1 : Number(raw);
        const allowOthers = hour === 0 || (hour > 0 && local.getHours() >= hour);
        if (active() && allowOthers) {
            const others = await this.request('cgi_farm_getFriendList?mod=friend', {});
            if (others.ok && Array.isArray(others.data))
                others.data.forEach(add);
        }
        return { friends, specified: specified.length, allowOthers };
    }
    async readLands(owner) {
        const reply = await this.request('cgi_farm_index', { act: 'run', ownerId: owner });
        return farmFriendLandSnapshot(reply, owner, this.context.now())?.lands ?? [];
    }
    async cycle(rule, state, active, source, panel) {
        const { qq, uid } = this.context.owner();
        const record = (message) => panel.record(message, new Date(this.context.now() * 1000));
        const reply = await this.request('cgi_farm_seedhb', { act: 9, uinY: qq, uIdx: uid });
        const info = timeYardReply(reply);
        if (!active())
            return { summary: '偷种巡检已结束' };
        if (!Array.isArray(info?.seedList) || info.seedList.length < 4) {
            panel.direction = !info ? `查询节气信息失败[${row(reply.data)?.direction || '无响应'}]` : '偷种节气种子列表未确认';
            if (source === 'plugin')
                record(panel.direction + '，稍后重试');
            return { summary: panel.direction };
        }
        const seeds = info.seedList.slice(0, 4).map((entry) => integer(row(entry)?.id));
        if (seeds.some((id) => id === undefined || id <= 0) || new Set(seeds).size !== 4) {
            panel.direction = '偷种节气种子编号未确认';
            if (source === 'plugin')
                record(panel.direction);
            return { summary: panel.direction };
        }
        panel.direction = undefined;
        const counts = info.seedList.slice(0, 4).map((entry) => integer(row(entry)?.count) ?? 0);
        const week = counts[3] > counts[0] ? 4 : counts[2] > counts[0] ? 3 : counts[1] > counts[0] ? 2 : 1;
        const local = new Date(this.context.now() * 1000);
        const day = (local.getDay() + 6) % 7 + 1;
        const plan = Array.isArray(rule.jq_steal_plans) ? rule.jq_steal_plans[week - 1] : undefined;
        panel.plan = { date: state.day, week, day, plan: String(plan ?? '').trim() || '默认逻辑（计数最多的种子4个，其余2个）' };
        const quota = dailyQuota(plan, day, counts);
        const used = (seed) => Math.max(0, integer(state.used[String(seed)]) ?? 0);
        // The plugin reloads its plan every cycle. The desktop budget spans the local day.
        const plugin = source === 'plugin';
        const remaining = (index) => plugin ? quota[index] : Math.max(0, quota[index] - used(seeds[index]));
        const balance = () => seeds.map((_, index) => remaining(index));
        const done = () => state.limited || balance().every((left) => left <= 0);
        const claimed = new Set(state.claimed);
        const watching = [];
        const finish = (message) => {
            if (!plugin || !active())
                return;
            this.completedDay[source] = state.day;
            watching.length = 0;
            record(`今日偷取完成：${message}（共偷${panel.confirmed}个）`);
        };
        const canTake = (target) => {
            const index = seeds.indexOf(target.crop);
            return index >= 0 && remaining(index) > 0 && !claimed.has(claimKey(target));
        };
        const update = (scanned = panel.scanned) => {
            panel.syncRevision++;
            panel.remaining = balance();
            panel.scanned = scanned;
            panel.watching = watching.length;
        };
        const attempt = async (target) => {
            if (!canTake(target) || !active() || done())
                return;
            const reply = await this.request(stealEndpoint, { v_client: 1, place: target.place, ownerId: target.owner });
            if (reply.notFriend)
                return;
            const actual = confirmedExperienceWrite(reply) || (plugin && confirmsSeasonalSeed(reply, target));
            const direction = String(row(reply.data)?.direction || reply.message);
            if (!actual && /今日节气|上限/.test(direction)) {
                state.limited = true;
                this.context.saveState(state);
                finish('服务器提示' + direction);
                return;
            }
            if (!actual && !timeYardWriteUnknown(reply)) {
                record(`偷取${target.nick}地块${target.place + 1}失败[${direction}]`);
                return;
            }
            const key = claimKey(target);
            claimed.add(key);
            state.claimed.push(key);
            state.used[target.crop] = used(target.crop) + 1;
            if (plugin) {
                const index = seeds.indexOf(target.crop);
                if (--quota[index] === 0) {
                    for (let i = watching.length - 1; i >= 0; i--) {
                        if (watching[i].crop === target.crop)
                            watching.splice(i, 1);
                    }
                }
            }
            if (actual) {
                state.confirmed++;
                panel.confirmed++;
            }
            this.context.saveState(state);
            update();
            if (!actual)
                throw new ScanStopped(reply);
            record(`偷取${target.nick}的节气种子成功（种子${seeds.indexOf(target.crop) + 1}，剩余配额[${balance().join(',')}]）`);
            if (done())
                finish('今日配额已全部偷完');
            this.context.onAction(`节气偷种 ${target.nick} 第 ${target.place + 1} 块地，已确认 ${state.confirmed} 颗`);
        };
        update(0);
        record(`第${week}周周${'一二三四五六日'[day - 1]}，本期种子[${seeds.join(',')}]，今日配额[${balance().join(',')}]（${panel.plan.plan}）`);
        if (done())
            finish(`第${week}周周${'一二三四五六日'[day - 1]}偷取计划全为0`);
        if (!done() && active()) {
            const { friends, specified, allowOthers } = await this.roster(rule, local, active);
            if (!active())
                return { summary: '偷种巡检已结束' };
            update(friends.size);
            record(`开始扫描${friends.size}个好友` + (plugin ? `（指定${specified}个，其他好友${allowOthers ? '放行' : '不放行'}）` : ''));
            for (const [owner, nick] of friends) {
                if (!active() || done())
                    break;
                const plots = await this.readLands(owner);
                for (const [place, raw] of plots.entries()) {
                    if (!active() || done())
                        break;
                    const target = targetAt(raw, owner, nick, place);
                    if (!target || !canTake(target))
                        continue;
                    if (target.availableAt <= this.context.now())
                        await attempt(target);
                    else
                        watching.push(target);
                    update();
                    if (active() && (plugin || !done()))
                        await this.delay(2000);
                }
                if (active() && !done())
                    await this.delay(5000);
            }
            const deadline = this.context.now() + watchSeconds;
            if (!plugin || (active() && !done()))
                record(`扫描完成：监视${watching.length}块节气作物`);
            while (active() && !done() && this.context.now() < deadline) {
                const now = this.context.now();
                const snapshots = new Map();
                for (const candidate of watching.filter((target) => target.availableAt <= now)) {
                    if (!active() || done())
                        break;
                    const position = watching.indexOf(candidate);
                    if (position < 0)
                        continue;
                    watching.splice(position, 1);
                    if (!canTake(candidate))
                        continue;
                    if (plugin) {
                        await attempt(candidate);
                        continue;
                    }
                    let current = snapshots.get(candidate.owner);
                    if (!current) {
                        current = await this.readLands(candidate.owner);
                        snapshots.set(candidate.owner, current);
                    }
                    const plot = targetAt(current[candidate.place], candidate.owner, candidate.nick, candidate.place);
                    if (plot && claimKey(plot) === claimKey(candidate) && plot.availableAt <= this.context.now())
                        await attempt(plot);
                }
                for (let index = watching.length - 1; index >= 0; index--) {
                    if (!canTake(watching[index]))
                        watching.splice(index, 1);
                }
                update();
                if (active() && !done())
                    await this.delay(watchInterval);
            }
        }
        update();
        if (done() && active())
            this.completedDay[source] = state.day;
        return { summary: `节气偷种确认 ${plugin ? panel.confirmed : state.confirmed} 颗，剩余额度 ${balance().join('/')}` };
    }
}
