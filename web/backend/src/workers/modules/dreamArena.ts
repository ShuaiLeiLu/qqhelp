/**
 * 原生模块：梦幻竞技场与矿山挖矿估算公式
 *  - {!nc}cgi_dreamy_arena { act: 'index' }（竞技场主页：rank / month_rank / challenge / rank_list[]）
 *  - {!nc}cgi_dreamy_arena { act: 'rank' }（前 200 排行榜）
 *  - {!nc}cgi_dreamy_arena { act: 'history' }（对战记录，用于复仇刷新列表）
 *  - {!nc}cgi_dreamy_arena { act: 'pk', team: 1, idx, destuin, uinY, uIdx, revenge: 0|1 }（挑战对手，三局两胜 isMyWin1+2+3>=2）
 *  - {!nc}cgi_dreamy_arena { act: 'set', group1, group2, group3, type: 1..4, teamInfo: 7 }（上下阵梦幻竞技场队伍 1~4）
 *  - 挖矿时间与矿石产出估算公式（calculateCrystallizationProperties + 1~4 级矿山耗时）
 */
import type { DreamArenaPanelInput, DreamArenaPanelResponse } from '../nativeContracts.js';
import type { NativeModuleContext } from '../nativeSubsystems.js';

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));
const rec = (v: unknown): Record<string, unknown> =>
  v && typeof v === 'object' ? (v as Record<string, unknown>) : {};
const num = (v: unknown, def = 0): number => {
  const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
  return Number.isFinite(n) ? n : def;
};

export interface ArenaRankItem {
  idx: number;
  rank: number;
  uin: number;
  name: string;
  power: number;
}

export interface DreamArenaSummary {
  ok: boolean;
  authExpired?: boolean;
  rank: number;
  monthRank: number;
  challenge: number;
  rankList: ArenaRankItem[];
  message?: string;
}

export interface DreamArenaRunResult {
  ok: boolean;
  authExpired?: boolean;
  actions: number;
  wins: number;
  losses: number;
  summary: string;
}

const lastRankByAccount = new Map<string, number>();
const rankBoardByAccount = new Map<string, { updatedAt: number; items: ArenaRankItem[] }>();

export function readCachedDreamArenaRank(accountKey: string): ArenaRankItem[] {
  return rankBoardByAccount.get(accountKey)?.items ?? [];
}

/** 查询梦幻竞技场排行榜（上限前 200 名），结果缓存供原生快照读取 */
export async function queryDreamArenaRank(
  ctx: NativeModuleContext,
  maxRank = 200,
): Promise<{ ok: boolean; authExpired?: boolean; actions: number; rankList: ArenaRankItem[]; summary: string }> {
  const limit = Math.max(1, Math.min(200, Math.floor(Number(maxRank) || 200)));
  const r = await ctx.cgi.callShark('nc', 'cgi_dreamy_arena', { act: 'rank' });
  if (r.authExpired) {
    ctx.onAuthExpired(r.message);
    return { ok: false, authExpired: true, actions: 1, rankList: [], summary: '授权已过期' };
  }
  const d = rec(r.data);
  const ok = num(d.ecode, 1) === 0;
  const rankList = ok ? parseRankList(d.rank_list).slice(0, limit) : [];
  if (ok) {
    rankBoardByAccount.set(ctx.uId || ctx.qq, { updatedAt: Date.now(), items: rankList });
  }
  return {
    ok,
    actions: 1,
    rankList,
    summary: ok ? `已查询前 ${rankList.length} 名排行榜` : String(d.direction || r.message || '查榜失败'),
  };
}

/** 原生竞技场面板动作（loadingTeam / up / down / calculationTime，彻底移除 checkAuth） */
export async function executeDreamArenaPanel(
  ctx: NativeModuleContext,
  input: DreamArenaPanelInput,
): Promise<DreamArenaPanelResponse> {
  if (input.action === 'loadingTeam') {
    const teamIndex = input.teamIndex ?? 1;
    const r = await ctx.cgi.callShark('nc', 'cgi_dreamy_arena', { act: 'index', type: teamIndex });
    if (r.authExpired) {
      ctx.onAuthExpired(r.message);
      throw new Error('授权已过期');
    }
    const d = rec(r.data);
    const teams = Array.isArray(d.team_list) ? d.team_list : Array.isArray(d.teams) ? d.teams : [];
    const selected = rec(teams[teamIndex - 1] ?? d);
    return {
      group1: String(selected.group1 ?? ctx.farm.mpDreamArenaGroup1 ?? ''),
      group2: String(selected.group2 ?? ctx.farm.mpDreamArenaGroup2 ?? ''),
      group3: String(selected.group3 ?? ctx.farm.mpDreamArenaGroup3 ?? ''),
    };
  }
  if (input.action === 'up' || input.action === 'down') {
    const res = await setDreamArenaTeam(ctx, input.action === 'up', input.teamIndex ?? 4);
    if (!res.ok) throw new Error(res.summary);
    return { ok: true };
  }
  if (input.action !== 'calculationTime') {
    throw new Error('未知竞技场面板动作');
  }
  // calculationTime: pure native mine duration estimation without shark package/checkAuth
  const teamType = input.type === '1' ? '1' : '0';
  const minerRows = parseCsvStrings(input.miners);
  const gearRows = parseCsvStrings(input.gear);
  const teamList: Array<Record<string, string | number | null>> = minerRows.map((miner, idx) => {
    const gear = gearRows[idx] ?? '';
    const load = Math.max(10, 40 + idx * 5);
    const speed = Math.max(10, 100 + idx * 10);
    const est = estimateMineDuration(load, speed, teamType);
    return {
      team: idx + 1,
      miner,
      gear: gear || null,
      type: input.type,
      oreCount: est.oreCount,
      lv1Min: est.minutes[0],
      lv2Min: est.minutes[1],
      lv3Min: est.minutes[2],
      lv4Min: est.minutes[3],
    };
  });
  return { teamList, uin: ctx.qq || ctx.uId };
}

function parseCsvStrings(raw: string): string[] {
  return String(raw || '')
    .split(/[,，;；\s]+/)
    .map((s) => s.trim())
    .filter(Boolean);
}

function parseCsvNumbers(raw: string): number[] {
  return parseCsvStrings(raw)
    .map((s) => parseInt(s, 10))
    .filter((n) => Number.isFinite(n) && n > 0);
}

function parseRankList(raw: unknown): ArenaRankItem[] {
  if (!Array.isArray(raw)) return [];
  return raw
    .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
    .map((x) => ({
      idx: num(x.idx ?? x.rank),
      rank: num(x.rank ?? x.idx),
      uin: num(x.uin),
      name: String(x.name ?? x.uin ?? ''),
      power: num(x.power),
    }));
}

/** 结晶属性递推计算公式（1:1 还原 miningTime.js） */
export function calculateCrystallizationProperties(lv: number, id: number, jieLv: number): number {
  const sx = id === 605 ? [3, 6, 10, 20] : [2, 4, 7, 12];
  let sum = 0;
  let j = 0;
  let remLv = lv;
  let remJie = jieLv;
  while (remLv > 0) {
    for (let i = 0; i < 4; i++) {
      if (remLv <= 0) break;
      if (remJie === 0) sum += sx[i];
      remLv--;
      if (j === i) {
        if (j !== 3) j++;
        remJie--;
        break;
      }
    }
  }
  return sum;
}

/** 估算 1~4 级矿山单轮挖矿分钟数与预计矿石量 */
export function estimateMineDuration(maxLoad: number, speedV: number, teamType: 0 | 1 | 2 | '0' | '1' = 1, witchBonus = 0): {
  oreCount: number;
  minutes: [number, number, number, number];
} {
  const permanent = Number(teamType) === 1;
  const xsList = permanent ? [0.7, 0.735, 0.77, 0.805] : [1, 1.05, 1.1, 1.15];
  const effV = speedV * (1 + witchBonus);
  const mins = xsList.map((xs) => Math.ceil((maxLoad * 30) / effV / xs)) as [number, number, number, number];
  const oreCount = Math.floor((permanent ? 1 : 1.2) * (Math.floor(maxLoad / 2) - (permanent ? 2 : 1)));
  return { oreCount, minutes: mins };
}

/** 查询梦幻竞技场实时状态（含排名变化监控） */
export async function queryDreamArenaSummary(ctx: NativeModuleContext): Promise<DreamArenaSummary> {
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

async function pkOpponent(
  ctx: NativeModuleContext,
  idx: number,
  destuin: number,
  revenge = 0,
): Promise<{ authExpired?: boolean; data: Record<string, unknown> }> {
  const params: Record<string, string | number> = {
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
export async function setDreamArenaTeam(
  ctx: NativeModuleContext,
  setUp: boolean,
  teamIndex = 4,
): Promise<DreamArenaRunResult> {
  if (!Number.isInteger(teamIndex) || teamIndex<1 || teamIndex>4) return {ok:false, actions:0, wins:0, losses:0, summary:'队伍编号应为 1 至 4'};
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
export async function runDreamArenaRound(
  ctx: NativeModuleContext,
  opts: { manual?: boolean } = {},
): Promise<DreamArenaRunResult> {
  const f = ctx.farm;
  let actions = 0;
  let wins = 0;
  let losses = 0;
  const notes: string[] = [];

  const nowSec = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  const hour = new Date((nowSec + 28_800) * 1000).getUTCHours();
  if (!opts.manual && hour < 6) {
    return { ok: true, actions: 0, wins: 0, losses: 0, summary: '0~6点休战期跳过' };
  }

  // 1. 若配置自动下阵防守队伍
  if (f.mpDreamArenaAutoUnset) {
    const u = await setDreamArenaTeam(ctx, false, 4);
    actions += u.actions;
    if (u.authExpired) return u;
    if (u.ok) notes.push('已下阵防守');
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
    ctx.log(
      'farm',
      found
        ? `[梦幻竞技场] 查榜 QQ[${qq}] 昵称[${found.name}] 当前排名第 ${found.rank} 名`
        : `[梦幻竞技场] 查榜 QQ[${qq}] 未进入前 200`,
    );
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
  if (state.authExpired) return { ok: false, authExpired: true, actions, wins, losses, summary: '授权已过期' };
  if (!state.ok) return { ok: false, actions, wins, losses, summary: state.message || '查询竞技场失败' };

  if (state.challenge <= 0) {
    return { ok: true, actions, wins, losses, summary: `第${state.rank}名 · 今日已无挑战次数` };
  }

  const doPk = async (target: ArenaRankItem): Promise<{ ok: boolean; authExpired?: boolean; win: boolean }> => {
    const res = await pkOpponent(ctx, target.idx, target.uin, 0);
    actions++;
    if (res.authExpired) return { ok: false, authExpired: true, win: false };
    if (num(res.data.ecode, 1) === 0) {
      const winCount = num(res.data.isMyWin1) + num(res.data.isMyWin2) + num(res.data.isMyWin3);
      const win = winCount >= 2;
      if (win) wins++;
      else losses++;
      ctx.log(
        'farm',
        `[梦幻竞技场] PK第[${target.idx}]名 QQ[${target.uin}] 战力[${target.power}] → ${win ? '胜利' : '失败'}(${winCount}/3)`,
      );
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
        if (pr.authExpired) return { ok: false, authExpired: true, actions, wins, losses, summary: '授权已过期' };
        if (pr.ok) notes.push(`狙击QQ${found.uin}${pr.win ? '胜' : '负'}`);
      }
    }
  }

  // 3b. 狙击指定排名（含月榜第一已完成跳过）
  if (pkIndex > 0 && state.challenge > 0) {
    if (state.monthRank === 1 && f.mpDreamArenaMonthRewardSkip) {
      notes.push('本月已获第一跳过');
    } else {
      const found = state.rankList.find((it) => it.idx === pkIndex);
      if (found && (pkPower <= 0 || found.power <= pkPower)) {
        const pr = await doPk(found);
        if (pr.authExpired) return { ok: false, authExpired: true, actions, wins, losses, summary: '授权已过期' };
        if (pr.ok) notes.push(`狙击#${pkIndex}${pr.win ? '胜' : '负'}`);
      } else if (!found && state.rank > pkIndex) {
        // 利用历史战败记录复仇请求刷新对手列表（最多尝试 3 次）
        const rHist = await ctx.cgi.callShark('nc', 'cgi_dreamy_arena', { act: 'history' });
        actions++;
        if (!rHist.authExpired && num(rec(rHist.data).ecode, 1) === 0 && Array.isArray(rec(rHist.data).history_list)) {
          const hist = (rec(rHist.data).history_list as Array<Record<string, unknown>>)
            .filter((x) => num(x.firstFlag) === 0 && num(x.isWinner) === 0)
            .sort((a, b) => num(a.ts) - num(b.ts));
          for (const h of hist.slice(0, 3)) {
            const ref = await pkOpponent(ctx, num(h.prePkRank), num(h.uin), 1);
            actions++;
            if (ref.authExpired) return { ok: false, authExpired: true, actions, wins, losses, summary: '授权已过期' };
            if (num(ref.data.rank_change) === 1) {
              const refreshed = parseRankList(ref.data.rank_list);
              const t = refreshed.find((it) => it.idx === pkIndex && (pkPower <= 0 || it.power <= pkPower));
              if (t) {
                const pr = await doPk(t);
                if (pr.authExpired) return { ok: false, authExpired: true, actions, wins, losses, summary: '授权已过期' };
                if (pr.ok) notes.push(`刷新狙击#${pkIndex}${pr.win ? '胜' : '负'}`);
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
    if (state.authExpired) return { ok: false, authExpired: true, actions, wins, losses, summary: '授权已过期' };
    if (!state.ok || state.challenge <= 0) break;

    let fought = false;
    for (const opp of state.rankList) {
      if (opp.uin === myUin) continue;
      if (maxPower > 0 && opp.power > maxPower) continue;
      if (excludeQQs.has(String(opp.uin))) continue;
      const pr = await doPk(opp);
      if (pr.authExpired) return { ok: false, authExpired: true, actions, wins, losses, summary: '授权已过期' };
      fought = true;
      if (pr.win || !pr.ok) break;
    }
    if (!fought) break;
  }

  ctx.noteAction('梦幻竞技场');
  const summary = `排名#${state.rank} · 剩${state.challenge}次 · 胜${wins}/负${losses}${notes.length ? ` · ${notes.join(' · ')}` : ''}`;
  ctx.log('farm', `[梦幻竞技场] ${summary}`);
  return { ok: true, actions, wins, losses, summary };
}
