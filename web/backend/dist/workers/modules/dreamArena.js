const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const rec = (v) => v && typeof v === 'object' ? v : {};
const num = (v, def = 0) => {
    const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
    return Number.isFinite(n) ? n : def;
};
const lastRankByAccount = new Map();
function parseCsvStrings(raw) {
    return String(raw || '')
        .split(/[,，;；\s]+/)
        .map((s) => s.trim())
        .filter(Boolean);
}
function parseCsvNumbers(raw) {
    return parseCsvStrings(raw)
        .map((s) => parseInt(s, 10))
        .filter((n) => Number.isFinite(n) && n > 0);
}
function parseRankList(raw) {
    if (!Array.isArray(raw))
        return [];
    return raw
        .filter((x) => Boolean(x && typeof x === 'object'))
        .map((x) => ({
        idx: num(x.idx ?? x.rank),
        rank: num(x.rank ?? x.idx),
        uin: num(x.uin),
        name: String(x.name ?? x.uin ?? ''),
        power: num(x.power),
    }));
}
/** 结晶属性递推计算公式（1:1 还原 miningTime.js） */
export function calculateCrystallizationProperties(lv, id, jieLv) {
    const sx = id === 605 ? [3, 6, 10, 20] : [2, 4, 7, 12];
    let sum = 0;
    let j = 0;
    let remLv = lv;
    let remJie = jieLv;
    while (remLv > 0) {
        for (let i = 0; i < 4; i++) {
            if (remLv <= 0)
                break;
            if (remJie === 0)
                sum += sx[i];
            remLv--;
            if (j === i) {
                if (j !== 3)
                    j++;
                remJie--;
                break;
            }
        }
    }
    return sum;
}
/** 估算 1~4 级矿山单轮挖矿分钟数与预计矿石量 */
export function estimateMineDuration(maxLoad, speedV, teamType = 1, witchBonus = 0) {
    const permanent = Number(teamType) === 1;
    const xsList = permanent ? [0.7, 0.735, 0.77, 0.805] : [1, 1.05, 1.1, 1.15];
    const effV = speedV * (1 + witchBonus);
    const mins = xsList.map((xs) => Math.ceil((maxLoad * 30) / effV / xs));
    const oreCount = Math.floor((permanent ? 1 : 1.2) * (Math.floor(maxLoad / 2) - (permanent ? 2 : 1)));
    return { oreCount, minutes: mins };
}
/** 查询梦幻竞技场实时状态（含排名变化监控） */
export async function queryDreamArenaSummary(ctx) {
    const r = await ctx.cgi.callShark('nc', 'cgi_dreamy_arena', { act: 'index' });
    if (r.authExpired) {
        ctx.onAuthExpired(r.message);
        return { ok: false, authExpired: true, rank: 0, monthRank: 0, challenge: 0, rankList: [], message: '授权已过期' };
    }
    const d = rec(r.data);
    const ok = num(d.ecode, 1) === 0;
    const rank = num(d.rank);
    const acctKey = ctx.uId || ctx.qq;
    if (ok && rank > 0) {
        const prev = lastRankByAccount.get(acctKey);
        if (prev && prev !== rank) {
            ctx.log('farm', `[梦幻竞技场] 排名变化：第 ${prev} 名 → 第 ${rank} 名`);
        }
        lastRankByAccount.set(acctKey, rank);
    }
    return {
        ok,
        rank,
        monthRank: num(d.month_rank),
        challenge: num(d.challenge),
        rankList: parseRankList(d.rank_list),
        message: String(d.direction || (r.ok ? '已同步' : r.message)),
    };
}
async function pkOpponent(ctx, idx, destuin, revenge = 0) {
    if (!await ctx.dreamArenaAuthorized?.())
        return { data: { ecode: -1, direction: '竞技场插件需要有效授权' } };
    const params = {
        act: 'pk',
        team: 1,
        idx,
        destuin,
        uinY: ctx.qq,
        uIdx: ctx.uId || ctx.qq,
        revenge,
    };
    const r = await ctx.cgi.callShark('nc', 'cgi_dreamy_arena', params);
    if (r.authExpired) {
        ctx.onAuthExpired(r.message);
        return { authExpired: true, data: rec(r.data) };
    }
    return { data: rec(r.data) };
}
/** 上下阵梦幻竞技场队伍（type=1..4，默认 4=防守队；setUp=false 时清空下阵） */
export async function setDreamArenaTeam(ctx, setUp, teamIndex = 4) {
    if (!await ctx.dreamArenaAuthorized?.())
        return { ok: false, actions: 0, wins: 0, losses: 0, summary: '竞技场插件需要有效授权' };
    if (!Number.isInteger(teamIndex) || teamIndex < 1 || teamIndex > 4)
        return { ok: false, actions: 0, wins: 0, losses: 0, summary: '队伍编号应为 1 至 4' };
    const f = ctx.farm;
    const group1 = setUp ? String(f.mpDreamArenaGroup1 || '') : '';
    const group2 = setUp ? String(f.mpDreamArenaGroup2 || '') : '';
    const group3 = setUp ? String(f.mpDreamArenaGroup3 || '') : '';
    const r = await ctx.cgi.callShark('nc', 'cgi_dreamy_arena', {
        act: 'set',
        group1,
        group2,
        group3,
        type: teamIndex,
        teamInfo: 7,
    });
    if (r.authExpired) {
        ctx.onAuthExpired(r.message);
        return { ok: false, authExpired: true, actions: 1, wins: 0, losses: 0, summary: '授权已过期' };
    }
    const d = rec(r.data);
    const ok = num(d.ecode, 1) === 0;
    const label = setUp ? `上阵队伍${teamIndex}` : `下阵队伍${teamIndex}`;
    ctx.log('farm', `[梦幻竞技场] ${label}${ok ? '成功' : `失败: ${String(d.direction || r.message)}`}`);
    ctx.noteAction(`竞技场${label}`);
    return { ok, actions: 1, wins: 0, losses: 0, summary: ok ? `${label}成功` : String(d.direction || r.message) };
}
/** 完整执行一轮梦幻竞技场自动 PK（支持指定排名/指定 QQ 狙击 + 定点消耗剩余次数 + 复仇刷新 + 前 200 查询 + 防守下阵） */
export async function runDreamArenaRound(ctx, opts = {}) {
    if (!opts.manual && ctx.dreamArenaScheduled?.())
        return { ok: true, actions: 0, wins: 0, losses: 0, summary: '由竞技场插件独立调度' };
    if (!await ctx.dreamArenaAuthorized?.())
        return { ok: false, actions: 0, wins: 0, losses: 0, summary: '竞技场插件需要有效授权' };
    const f = ctx.farm;
    let actions = 0;
    let wins = 0;
    let losses = 0;
    const notes = [];
    const now = new Date();
    const hour = now.getHours();
    if (!opts.manual && hour < 6) {
        return { ok: true, actions: 0, wins: 0, losses: 0, summary: '0~6点休战期跳过' };
    }
    // 1. 若配置自动下阵防守队伍
    if (f.mpDreamArenaAutoUnset) {
        const u = await setDreamArenaTeam(ctx, false, 4);
        actions += u.actions;
        if (u.authExpired)
            return u;
        if (u.ok)
            notes.push('已下阵防守');
    }
    // 2. 查询前 200 排行榜（用于指定 QQ 定位与指定排名校验）
    const rPhb = await ctx.cgi.callShark('nc', 'cgi_dreamy_arena', { act: 'rank' });
    actions++;
    if (rPhb.authExpired) {
        ctx.onAuthExpired(rPhb.message);
        return { ok: false, authExpired: true, actions, wins, losses, summary: '授权已过期' };
    }
    const phbList = parseRankList(rec(rPhb.data).rank_list);
    // 前 200 查找指定 QQ 日志播报
    const lookupQQs = parseCsvNumbers(f.mpDreamArenaSpecifyQQs);
    for (const qq of lookupQQs) {
        const found = phbList.find((it) => it.uin === qq);
        ctx.log('farm', found
            ? `[梦幻竞技场] 查榜 QQ[${qq}] 昵称[${found.name}] 当前排名第 ${found.rank} 名`
            : `[梦幻竞技场] 查榜 QQ[${qq}] 未进入前 200`);
    }
    // 3. 指定排名 / 指定 QQ 狙击 PK（winTheFirstPlace 逻辑）
    const pkIndex = num(f.mpDreamArenaPkIndex);
    const pkQQList = parseCsvNumbers(f.mpDreamArenaPkQQNumbers);
    const pkPower = num(f.mpDreamArenaPkPower);
    const pkQQPower = num(f.mpDreamArenaPkQQPower);
    const maxPower = num(f.mpDreamArenaMaxPower);
    const excludeQQs = new Set(parseCsvStrings(f.mpDreamArenaExcludeQQs));
    const minSelfRank = num(f.mpDreamArenaMinSelfRank);
    let state = await queryDreamArenaSummary(ctx);
    actions++;
    if (state.authExpired)
        return { ok: false, authExpired: true, actions, wins, losses, summary: '授权已过期' };
    if (!state.ok)
        return { ok: false, actions, wins, losses, summary: state.message || '查询竞技场失败' };
    if (state.challenge <= 0) {
        return { ok: true, actions, wins, losses, summary: `第${state.rank}名 · 今日已无挑战次数` };
    }
    const doPk = async (target) => {
        const res = await pkOpponent(ctx, target.idx, target.uin, 0);
        actions++;
        if (res.authExpired)
            return { ok: false, authExpired: true, win: false };
        if (num(res.data.ecode, 1) === 0) {
            const winCount = num(res.data.isMyWin1) + num(res.data.isMyWin2) + num(res.data.isMyWin3);
            const win = winCount >= 2;
            if (win)
                wins++;
            else
                losses++;
            ctx.log('farm', `[梦幻竞技场] PK第[${target.idx}]名 QQ[${target.uin}] 战力[${target.power}] → ${win ? '胜利' : '失败'}(${winCount}/3)`);
            await sleep(350);
            return { ok: true, win };
        }
        ctx.log('farm', `[梦幻竞技场] PK第[${target.idx}]名失败: ${String(res.data.direction || '未知错误')}`);
        return { ok: false, win: false };
    };
    // 3a. 狙击指定 QQ
    if (pkQQList.length > 0 && state.challenge > 0) {
        const found = state.rankList.find((it) => pkQQList.includes(it.uin));
        if (found && (pkQQPower <= 0 || found.power <= pkQQPower)) {
            if (minSelfRank <= 0 || state.rank >= minSelfRank) {
                const pr = await doPk(found);
                if (pr.authExpired)
                    return { ok: false, authExpired: true, actions, wins, losses, summary: '授权已过期' };
                if (pr.ok)
                    notes.push(`狙击QQ${found.uin}${pr.win ? '胜' : '负'}`);
            }
        }
    }
    // 3b. 狙击指定排名（含月榜第一已完成跳过）
    if (pkIndex > 0 && state.challenge > 0) {
        if (state.monthRank === 1 && f.mpDreamArenaMonthRewardSkip) {
            notes.push('本月已获第一跳过');
        }
        else {
            const found = state.rankList.find((it) => it.idx === pkIndex);
            if (found && (pkPower <= 0 || found.power <= pkPower)) {
                const pr = await doPk(found);
                if (pr.authExpired)
                    return { ok: false, authExpired: true, actions, wins, losses, summary: '授权已过期' };
                if (pr.ok)
                    notes.push(`狙击#${pkIndex}${pr.win ? '胜' : '负'}`);
            }
            else if (!found && state.rank > pkIndex) {
                // 利用历史战败记录复仇请求刷新对手列表（最多尝试 3 次）
                const rHist = await ctx.cgi.callShark('nc', 'cgi_dreamy_arena', { act: 'history' });
                actions++;
                if (!rHist.authExpired && num(rec(rHist.data).ecode, 1) === 0 && Array.isArray(rec(rHist.data).history_list)) {
                    const hist = rec(rHist.data).history_list
                        .filter((x) => num(x.firstFlag) === 0 && num(x.isWinner) === 0)
                        .sort((a, b) => num(a.ts) - num(b.ts));
                    for (const h of hist.slice(0, 3)) {
                        const ref = await pkOpponent(ctx, num(h.prePkRank), num(h.uin), 1);
                        actions++;
                        if (ref.authExpired)
                            return { ok: false, authExpired: true, actions, wins, losses, summary: '授权已过期' };
                        if (num(ref.data.rank_change) === 1) {
                            const refreshed = parseRankList(ref.data.rank_list);
                            const t = refreshed.find((it) => it.idx === pkIndex && (pkPower <= 0 || it.power <= pkPower));
                            if (t) {
                                const pr = await doPk(t);
                                if (pr.authExpired)
                                    return { ok: false, authExpired: true, actions, wins, losses, summary: '授权已过期' };
                                if (pr.ok)
                                    notes.push(`刷新狙击#${pkIndex}${pr.win ? '胜' : '负'}`);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    // 4. 常规/定点消耗剩余挑战次数（pkMain 逻辑）
    const myUin = num(ctx.qq);
    let loops = 0;
    while (loops < 10) {
        loops++;
        state = await queryDreamArenaSummary(ctx);
        actions++;
        if (state.authExpired)
            return { ok: false, authExpired: true, actions, wins, losses, summary: '授权已过期' };
        if (!state.ok || state.challenge <= 0)
            break;
        let fought = false;
        for (const opp of state.rankList) {
            if (opp.uin === myUin)
                continue;
            if (maxPower > 0 && opp.power > maxPower)
                continue;
            if (excludeQQs.has(String(opp.uin)))
                continue;
            const pr = await doPk(opp);
            if (pr.authExpired)
                return { ok: false, authExpired: true, actions, wins, losses, summary: '授权已过期' };
            fought = true;
            if (pr.win || !pr.ok)
                break;
        }
        if (!fought)
            break;
    }
    ctx.noteAction('梦幻竞技场');
    const summary = `排名#${state.rank} · 剩${state.challenge}次 · 胜${wins}/负${losses}${notes.length ? ` · ${notes.join(' · ')}` : ''}`;
    ctx.log('farm', `[梦幻竞技场] ${summary}`);
    return { ok: true, actions, wins, losses, summary };
}
