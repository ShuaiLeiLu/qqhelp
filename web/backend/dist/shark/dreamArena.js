import { arenaAuthorized, arenaMining } from './dreamArenaPackage.js';
import { arenaXmlReader } from './dreamArenaXml.js';
function rows(v) {
    return Array.isArray(v) ? v.filter((x) => x && typeof x === 'object') : [];
}
function seconds(value) {
    const match = /^(\d{1,2}):(\d{1,2}):(\d{1,2})$/.exec(String(value));
    if (!match)
        return NaN;
    const [h, m, s] = match.slice(1).map(Number);
    return h < 24 && m < 60 && s < 60 ? h * 3600 + m * 60 + s : NaN;
}
function scheduledSeconds(value) {
    if (typeof value !== 'string')
        return NaN;
    const [hour, minute = 10, second = 0] = value.split(':').map(Number);
    return hour >= 0 && hour <= 23 && minute >= 0 && minute <= 59 && second >= 0 && second <= 59
        ? hour * 3600 + minute * 60 + second : NaN;
}
function interval(v) {
    return Number(v) > 0 ? Number(v) : 3600;
}
// The rule page stores numeric inputs as text. The package compares two strings lexically.
function withinPower(power, limit) {
    return typeof power === 'string' && typeof limit === 'string' ? power <= limit : Number(power) <= Number(limit);
}
function aboveLimit(value, limit) {
    return typeof value === 'string' && typeof limit === 'string' ? value > limit : Number(value) > Number(limit);
}
function dayStart(now) {
    return Math.floor((now + 28800) / 86400) * 86400 - 28800;
}
const flags = ['is_time', 'specify_qq', 'is_rank', 'is_one', 'auto_team', 'up_team'];
class ArenaCall {
    host;
    code;
    actions = 0;
    expired = false;
    lastRead = false;
    onWrite;
    constructor(host, code) {
        this.host = host;
        this.code = code;
    }
    async send(data, endpoint = 'cgi_dreamy_arena', direct = false) {
        for (let i = 0; i < 4; i++) {
            if (!this.host.active() || this.host.acceptingRequests?.() === false)
                throw Error('竞技场任务已停止');
            if (!(await arenaAuthorized(this.code, this.host.qq, this.host.now())))
                throw Error('竞技场插件授权无效或已过期');
            if (!this.host.active() || this.host.acceptingRequests?.() === false)
                throw Error('竞技场任务已停止');
            this.actions++;
            this.lastRead = data.act === 'index' || data.act === 'rank' || data.act === 'history';
            if (!this.lastRead)
                this.onWrite?.();
            const res = await this.host.request(endpoint, data);
            if (!this.host.active())
                throw Error('竞技场任务已停止');
            if (res.authExpired) {
                this.expired = true;
                this.host.expired(res.message);
                throw Error('账号授权已过期');
            }
            const d = (res.data || {});
            const busy = /频繁|繁忙|异常/.test(String(d.direction ?? '')) ||
                /^50\d$/.test(String(d.__status__ ?? res.httpStatus));
            if (!busy) {
                if (!res.ok && (d.ecode == null || Number(d.ecode) === 0))
                    throw Error(res.message || '竞技场请求失败');
                return d;
            }
            if ((data.act === 'pk' || data.act === 'set') &&
                !(Number(d.ecode) > 0 && !d.__status__ && !res.httpStatus)) {
                throw Error(String(d.direction || '写入结果未确认'));
            }
            if (direct)
                return d;
            const ms = i * 5000;
            if (ms)
                await (this.host.sleep ?? ((duration) => new Promise((r) => setTimeout(r, duration))))(ms);
        }
        return {};
    }
    pk(item, revenge = 0, direct = false) {
        return this.send({
            act: 'pk',
            team: 1,
            idx: Number(item.idx),
            destuin: String(item.uin),
            uinY: this.host.qq,
            uIdx: this.host.uid,
            revenge,
            ...(revenge === 1 ? { fetterId: '0_0_0' } : {}),
        }, 'cgi_dreamy_arena', direct);
    }
    async team(rule, index, up) {
        const data = { act: 'set', type: index, teamInfo: 7 };
        if (up)
            for (const key of ['group1', 'group2', 'group3']) {
                if (typeof rule[key] === 'string')
                    data[key] = rule[key];
            }
        const result = await this.send(data);
        const action = up ? '设置队伍' : '下阵队伍';
        this.host.log(result.ecode == 0
            ? `${action}成功,队伍1[${data.group1}],队伍2[${data.group2}],队伍3[${data.group3}]`
            : `${action}失败: ${result.direction || '未知错误'}`);
        return result;
    }
}
function checked(d) {
    if (d.ecode !== 0 && d.ecode !== '0')
        throw Error(String(d.direction || '竞技场请求失败'));
    return d;
}
export class DreamArenaPlugin {
    day;
    initialized = false;
    writeDay = new Map();
    times = new Map();
    lastRank;
    cachedRank;
    drainPass = 0;
    licenseChecked = false;
    licenseFailure = '';
    invalidTimes = [];
    usedHistory = new Set();
    lastApproach = -Infinity;
    coefficients = [1, 1.05, 1.1, 1.15];
    miningDay;
    async panel(host, rule, action, input) {
        const call = new ArenaCall(host, rule.encrypted);
        if (!rule.encrypted)
            throw Error('请先输入竞技场激活码');
        if (!(await arenaAuthorized(rule.encrypted, host.qq, host.now())))
            throw Error('竞技场插件授权无效或已过期');
        if (action === 'checkAuth')
            return {
                authorized: true,
                special: Array.isArray(rule.excludeQQs) && rule.excludeQQs.includes('无限PK次数'),
            };
        if (action === 'calculationTime') {
            const type = String(input.type);
            if (!['0', '1', '3'].includes(type))
                throw Error('无效的矿山类型');
            const day = dayStart(host.now());
            if (this.miningDay !== day) {
                this.coefficients = [1, 1.05, 1.1, 1.15];
                this.miningDay = day;
            }
            const data = await arenaMining({
                qq: host.qq,
                code: rule.encrypted,
                now: host.now,
                type,
                miners: String(input.miners ?? ''),
                gear: String(input.gear ?? ''),
                index: async () => checked(await call.send({ act: 'index' }, 'cgi_ios_mine')),
                coefficients: this.coefficients,
                log: host.log,
                xml: arenaXmlReader(),
            });
            return data;
        }
        const index = Number(input.teamIndex ?? 1);
        if (!Number.isInteger(index) || index < 1 || index > 4)
            throw Error('队伍编号应为 1 至 4');
        if (action === 'loadingTeam') {
            const data = await call.send({ act: 'index' });
            if (data.ecode != 0) {
                host.log(`获取队伍信息失败: ${data.direction || '未知错误'}`);
                checked(data);
            }
            if (!Array.isArray(data.team_list))
                throw new TypeError('竞技场回包缺少队伍列表');
            const team = data.team_list.find((row) => row.team_idx == index);
            const [group1, group2, group3] = ['group_one', 'group_two', 'group_three'].map(key => {
                const members = team?.[key];
                if (!members)
                    return '';
                if (!Array.isArray(members))
                    throw new TypeError('竞技场回包缺少有效的队伍成员列表');
                return members.map(({ idx, miner }) => `${idx},${miner}`).join(',');
            });
            host.log(`已获取队伍信息,队伍1[${group1}],队伍2[${group2}],队伍3[${group3}]`);
            return { group1, group2, group3 };
        }
        if (action !== 'up' && action !== 'down')
            throw Error('未知的竞技场面板操作');
        checked(await call.team(rule, index, action === 'up'));
        return { ok: true };
    }
    // Called only after the worker has settled operations admitted by the old instance.
    reloaded(now, rule) {
        const next = new DreamArenaPlugin();
        const day = dayStart(now);
        next.cachedRank = this.cachedRank;
        next.lastApproach = this.lastApproach;
        next.day = day;
        if (this.day === day) {
            next.lastRank = this.lastRank;
            next.usedHistory = new Set(this.usedHistory);
        }
        for (const [task, sentDay] of this.writeDay) {
            if (!rule[task] || sentDay !== day)
                continue;
            next.writeDay.set(task, day);
            next.times.set(task, this.times.get(task) ?? Infinity);
            if (task === 'is_time')
                next.drainPass = this.drainPass;
        }
        // A defense timer armed before reload is still due at equality.
        for (const [task, field] of [['auto_team', 'autoTime'], ['up_team', 'upTime']]) {
            if (rule[task] && this.times.get(task) === now && dayStart(now) + seconds(rule[field]) === now)
                next.times.set(task, now);
        }
        return next;
    }
    init(rule, now) {
        const day = dayStart(now);
        if (day !== this.day) {
            this.day = day;
            this.lastRank = undefined;
            this.usedHistory.clear();
        }
        if (this.initialized)
            return;
        this.initialized = true;
        for (const key of flags.filter((k) => rule[k])) {
            if (this.times.has(key))
                continue;
            let due = now;
            if (key === 'is_time' || key === 'auto_team' || key === 'up_team') {
                due = day + (key === 'is_time' ? scheduledSeconds(rule.time) : seconds(rule[key === 'auto_team' ? 'autoTime' : 'upTime']));
                if (key === 'is_time' && due < now)
                    due += 86400;
                if (key !== 'is_time' && due <= now)
                    due = Infinity;
            }
            if (key === 'is_one') {
                const hour = Math.floor((now - day) / 3600);
                due = Math.max(now + Math.max(0, 6 - hour) * 3600, day + seconds(rule.startTime));
            }
            if (Number.isNaN(due) || (key === 'is_one' && Number.isNaN(seconds(rule.endTime)))) {
                this.invalidTimes.push(key);
            }
            else {
                this.times.set(key, due);
            }
        }
    }
    async run(rule, host) {
        const active = host.active;
        const call = new ArenaCall(host, rule.encrypted);
        const outcome = (ok, summary, ran) => ({
            ok,
            actions: call.actions,
            authExpired: call.expired,
            summary,
            ran,
        });
        if (!flags.some((k) => rule[k]))
            return outcome(true, '未启用竞技场任务', false);
        let ok = true;
        const notes = [];
        try {
            const now = host.now();
            this.init(rule, now);
            if (this.licenseFailure)
                return outcome(false, this.licenseFailure, false);
            if (this.licenseChecked && Array.from(this.times.values()).every((t) => !(t <= now)))
                return outcome(true, '等待竞技场计划时间', false);
            this.licenseChecked = true;
            if (!(await arenaAuthorized(rule.encrypted, host.qq, now))) {
                this.times.clear();
                this.licenseFailure = rule.encrypted ? '竞技场插件授权无效或已过期' : '竞技场插件缺少授权码';
                return outcome(false, this.licenseFailure, true);
            }
            if (this.invalidTimes.length) {
                ok = false;
                notes.push('竞技场时间缺失或无效：' + this.invalidTimes.join('、'));
                this.invalidTimes = [];
            }
            for (const [task, time] of this.times) {
                if (!(time <= host.now()) || !active() || host.acceptingRequests?.() === false)
                    continue;
                this.times.set(task, Infinity);
                call.onWrite = () => this.writeDay.set(task, dayStart(host.now()));
                try {
                    const wait = await this.step(task, rule, call);
                    if (!active())
                        break;
                    if (task === 'is_time' && wait === Infinity) {
                        this.times.set(task, dayStart(host.now()) + 86400 + scheduledSeconds(rule.time));
                        this.drainPass = 0;
                    }
                    else
                        this.times.set(task, host.now() + wait);
                    notes.push(task);
                }
                catch (err) {
                    ok = false;
                    notes.push(err instanceof Error ? err.message : String(err));
                    if (call.expired || !active())
                        break;
                    if (task === 'specify_qq' || task === 'is_rank')
                        this.times.set(task, host.now() + interval(rule[task === 'is_rank' ? 'rank_refreshTime' : 'refreshTime']));
                    else if (call.lastRead && (task === 'is_time' || task === 'is_one'))
                        this.times.set(task, host.now() + 10);
                    else if (task === 'is_time') {
                        this.times.set(task, dayStart(host.now()) + 86400 + scheduledSeconds(rule.time));
                        this.drainPass = 0;
                    }
                }
            }
            return outcome(ok, notes.join(' · '), notes.length > 0);
        }
        catch (err) {
            return outcome(false, String(err), true);
        }
    }
    async step(task, rule, call) {
        const host = call.host;
        if (task === 'auto_team' || task === 'up_team') {
            checked(await call.team(rule, 4, task === 'auto_team'));
            return Infinity;
        }
        if (task === 'specify_qq') {
            const board = await call.send({ act: 'rank' });
            if (board.ecode == 0) {
                const list = rows(board.rank_list);
                for (const qq of String(rule.specify_qq).split(',')) {
                    const hit = list.find((r) => r.uin == qq);
                    host.log(hit ? `已找到QQ[${qq}],昵称[${hit.name}]的排名为[${hit.rank}]` : `未找到QQ[${qq}],排名未在前200`);
                }
            }
            const wait = interval(rule.refreshTime);
            host.log(`等待[${wait}]s后再次查找！`);
            if (board.ecode == null)
                checked(board);
            return wait;
        }
        if (task === 'is_one' && !(host.now() <= dayStart(host.now()) + seconds(rule.endTime)))
            return Infinity;
        const ranking = task === 'is_one' ? await call.send({ act: 'rank' }) : undefined;
        let state;
        if (task === 'is_rank' && this.cachedRank?.rank && this.cachedRank.until > host.now()) {
            state = { ecode: 0, rank: this.cachedRank.rank };
        }
        else {
            state = await this.readTeam(call);
        }
        if (task === 'is_rank') {
            if (state.ecode == 0)
                this.observeRank(host, state.rank);
            const wait = interval(rule.rank_refreshTime);
            host.log(`等待[${wait}]s后再次查看排名是否变化！`);
            return wait;
        }
        if (state.ecode != 0)
            return task === 'is_one' ? 11 : 10;
        const rank = Number(state.rank);
        if (!(Number(state.challenge) > 0))
            return Infinity;
        const opponents = rows(state.rank_list);
        if (task === 'is_time') {
            this.drainPass++;
            const nextPass = this.drainPass < 98 ? 1 : Infinity;
            const excluded = rule.excludeQQs;
            let remaining = Number(state.challenge);
            for (const target of opponents) {
                if (target.uin == (state.uinY ?? host.qq) ||
                    (rule.power && aboveLimit(target.power, rule.power)) ||
                    ((typeof excluded === 'string' || Array.isArray(excluded)) && excluded.includes(String(target.uin))))
                    continue;
                const result = await call.pk(target);
                if (Number.isFinite(Number(result.ecode)) && Number(result.ecode) !== 0) {
                    host.log(String(result.direction || '定点挑战被拒绝，重新读取次数'));
                    return nextPass;
                }
                checked(result);
                const wins = Number(result.isMyWin1) + Number(result.isMyWin2) + Number(result.isMyWin3);
                host.log(`定点PK 第${target.idx}名 ${wins >= 2 ? '胜' : '负'}`);
                if (--remaining <= 0)
                    return Infinity;
                if (wins >= 2)
                    break;
            }
            return nextPass;
        }
        if (ranking?.ecode != 0 || (!rule.pkIndex && !rule.pkQQNumber))
            return 1;
        const board = rows(ranking.rank_list);
        const qqs = rule.pkQQNumber ? String(rule.pkQQNumber).split(',').map(Number) : [];
        const matchesQQ = (row) => typeof row.uin === 'number' && qqs.includes(row.uin);
        const qq = opponents.find(matchesQQ);
        const rankGoal = Number(rule.pkIndex || 0);
        const seekRank = !!rankGoal && !(rule.monthReward && Number(state.month_rank) === 1);
        const ranked = seekRank ? opponents.find(r => r.idx == rule.pkIndex) : undefined;
        const rankTarget = ranked && board.some(b => b.rank == rule.pkIndex && b.rank == ranked.idx && b.uin == ranked.uin)
            ? ranked : undefined;
        for (const [target, byQQ] of [[qq, true], [rankTarget, false]]) {
            if (!target)
                continue;
            if ((byQQ && Number(rule.attack) > rank) ||
                !withinPower(target.power, byQQ ? rule.pkQQPower : rule.pkPower))
                return 2;
            if (byQQ)
                this.lastApproach = host.now();
            const result = await call.pk(target, 0, byQQ);
            if (result.ecode != 0) {
                if (result.ecode == null)
                    throw Error('写入结果未确认');
                host.log(String(result.direction || '指定目标挑战被拒绝'));
                continue;
            }
            const won = Number(result.isMyWin1) + Number(result.isMyWin2) + Number(result.isMyWin3) >= 2;
            host.log(`指定目标PK 第${target.idx}名 QQ[${target.uin}] ${won ? '胜' : '负'}`);
            return rule.pkTime ? Math.max(0, Number(rule.pkTime) * 60) : Infinity;
        }
        if (seekRank && !ranked && !board.some(b => b.rank == rule.pkIndex)) {
            host.log(`榜单中没有第${rankGoal}名，结束本次任务`);
            return Infinity;
        }
        const locateQQ = !qq && qqs.length > 0 && !!rule.is_pk_qq;
        const rankedQQ = locateQQ ? board.filter(matchesQQ).sort((a, b) => Number(b.power) - Number(a.power)) : [];
        const refreshQQ = !qq && qqs.length > 0 && (!locateQQ || rankedQQ.length > 0);
        const refreshRank = seekRank && !rankTarget;
        const strongest = rankedQQ[0];
        const leadingRank = Math.min(rankGoal || Infinity, strongest ? Number(strongest.rank) : Infinity);
        if ((Number.isFinite(leadingRank) && rank < leadingRank) ||
            (rank <= 200 && (!rule.pkIndex || Number(rule.pkIndex) > rank) && qqs.length && !rankedQQ.length))
            return 600;
        if (!refreshRank && !refreshQQ && locateQQ)
            return 1;
        const history = await call.send({ act: 'history' });
        if (history.ecode != 0)
            return 3600;
        const historyKey = (r) => [r.ts, r.uin, r.prePkRank].join('/');
        const eligible = rows(history.history_list)
            .filter((r) => r.firstFlag == 0 &&
            r.isWinner == 0 &&
            Number(r.prePkRank) > 0 &&
            Number(r.uin) > 0 &&
            String(r.uin) !== host.qq &&
            !this.usedHistory.has(historyKey(r)))
            .sort((a, b) => Number(a.ts) - Number(b.ts));
        let remaining = Number(state.challenge);
        let refresh;
        for (const [i, record] of eligible.entries()) {
            const key = historyKey(record);
            if (this.usedHistory.has(key))
                continue;
            this.usedHistory.add(key);
            refresh = await call.pk({ idx: record.prePkRank, uin: record.uin }, 1);
            if (refresh.ecode != 0 || /参数错误|挑战次数不足/.test(String(refresh.direction)))
                return 3600;
            remaining = Math.min(remaining - 1, Number(refresh.challenge ?? Infinity));
            if (refresh.rank_change == 1)
                break;
            if (!(remaining > 0) || eligible.length - i <= 2)
                return 3600;
        }
        if (refresh?.rank_change != 1)
            return 3600;
        // automaticRefresh uses its incoming rank if a cache miss triggers a fresh index.
        let approachRank = rank;
        if (this.cachedRank?.rank && this.cachedRank.until > host.now()) {
            approachRank = Number(this.cachedRank.rank);
        }
        else {
            const latest = await this.readTeam(call);
            if (latest.ecode != 0)
                return 3600;
            remaining = Math.min(remaining, Number(latest.challenge ?? remaining));
        }
        const updated = rows(refresh.rank_list);
        if (updated.some((r) => (refreshRank && r.idx == rule.pkIndex) || (refreshQQ && matchesQQ(r))))
            return 1;
        if (!(remaining > 0))
            return 3600;
        const furthestTarget = rankedQQ.length
            ? rankedQQ.reduce((furthest, entry) => aboveLimit(entry.rank, furthest.rank) ? entry : furthest)
            : undefined;
        const goal = furthestTarget ? Math.max(rankGoal, Number(furthestTarget.rank)) : rankGoal;
        const scope = Number(rule.scope);
        const near = updated
            .filter((r) => withinPower(r.power, rule.scopePower) &&
            (Number(r.idx) - goal < scope || (rule.approaching && Number(r.idx) > goal)))
            .sort((a, b) => Number(a.idx) - Number(b.idx))[0];
        if (rule.scope && rule.scopePower &&
            near && goal > 0 && Number(near.idx) > goal &&
            (approachRank - goal > scope || rule.approaching) &&
            host.now() >= this.lastApproach + 60) {
            this.lastApproach = host.now();
            const attempt = await call.pk(near, 0, true);
            if (attempt.ecode == null)
                throw Error('写入结果未确认');
            host.log(attempt.ecode == 0 ? `逐渐逼近目标 第${near.idx}名` : String(attempt.direction || '逼近挑战被拒绝'));
            return 1;
        }
        return 3600;
    }
    async readTeam(call) {
        const state = await call.send({ act: 'index' });
        if (state.ecode == 0)
            this.cachedRank = { rank: state.rank, until: call.host.now() + 60 };
        return state;
    }
    observeRank(host, rank) {
        host.log(this.lastRank && this.lastRank != rank
            ? `排名发生变化,由[${this.lastRank}]变更为[${rank}]`
            : `排名无变化,当前排名为[${rank}]`);
        this.lastRank = rank;
    }
}
