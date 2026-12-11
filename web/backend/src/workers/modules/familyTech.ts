/**
 * [REA 03/25] 家族科技升级[佚名]@1.0.0 — 1:1 忠实还原自 QuickJS 字节码
 * 归属原生板块：2.0系统 · 农场 2.0 → 家族
 *
 * 精确协议：
 *   1. 查询状态：{!nc}cgi_farm_family  data={ act: 'index', uinY, uIdx, farmTime, version }
 *      字段：idx.techpoint（拥有科技点）、idx['l_' + code]（等级）、idx['c_' + code]（需科技点）、idx['d_' + code]（需点券）
 *   2. 点券校验：{!nc}cgi_farm_xiaotan_index  data={ from:'0', uIdx, uinY, uin, farmTime, appid:'353', version } -> res.coupon
 *   3. 科技升级：{!nc}cgi_farm_family  data={ act: 'techup', id: String(tech.id), ... } -> res.code === 1
 *
 * 精确常量：22 项完整 TECH_MAP（id 1..22, code 52700..52714 & 53790..53796, max），MAX_ROUND=60, DEFAULT_RESERVE=30000
 */
import { createHash } from 'node:crypto';
import type { FarmOptions } from '../../config.js';
import { AutomaticWorkSuspended, withAutomaticWork, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import type { FamilyTechPanel } from '../nativeContracts.js';

export interface FamilyTechDef {
  name: string;
  id: number;
  code: number;
  max: number;
}

export const FAMILY_TECH_LIST: FamilyTechDef[] = [
  { name: '远征队伍', id: 1, code: 52700, max: 3 },
  { name: '远征人口', id: 2, code: 52701, max: 10 },
  { name: '远征精通', id: 3, code: 52702, max: 20 },
  { name: '远征攻击', id: 4, code: 52703, max: 50 },
  { name: '远征防御', id: 5, code: 52704, max: 50 },
  { name: '远征生命', id: 6, code: 52705, max: 50 },
  { name: '远征速度', id: 7, code: 52706, max: 50 },
  { name: '家族队伍', id: 8, code: 52707, max: 2 },
  { name: '家族药剂', id: 9, code: 52708, max: 8 },
  { name: '家族血瓶', id: 10, code: 52709, max: 10 },
  { name: '家族人口', id: 11, code: 52710, max: 8 },
  { name: '家族攻击', id: 12, code: 52711, max: 50 },
  { name: '家族防御', id: 13, code: 52712, max: 50 },
  { name: '家族生命', id: 14, code: 52713, max: 50 },
  { name: '家族速度', id: 15, code: 52714, max: 50 },
  { name: '诛仙队伍', id: 16, code: 53790, max: 2 },
  { name: '诛仙人口', id: 17, code: 53791, max: 5 },
  { name: '诛仙补血', id: 18, code: 53792, max: 3 },
  { name: '诛仙攻击', id: 19, code: 53793, max: 50 },
  { name: '诛仙防御', id: 20, code: 53794, max: 50 },
  { name: '诛仙生命', id: 21, code: 53795, max: 50 },
  { name: '诛仙速度', id: 22, code: 53796, max: 50 },
];

export const FAMILY_TECH_BY_NAME: Record<string, FamilyTechDef> = Object.fromEntries(
  FAMILY_TECH_LIST.map((t) => [t.name, t]),
);

const MAX_ROUND = 60;
const DEFAULT_RESERVE = 30000;
const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));

export interface FamilyTechStateItem<Level = number> {
  name: string;
  id: number;
  code: number;
  lv: Level;
  max: number;
  needPt: number;
  needVp: number;
  full: boolean;
}

export interface FamilyTechCtx {
  uId: string;
  qq: string;
  readPlayerVersion?: () => string;
  cgi: CgiClient;
  farm: FarmOptions;
  log: (channel: 'farm' | 'ranch' | 'system', text: string) => void;
  noteAction: (label: string) => void;
  onAuthExpired: (reason: string) => void;
}

export interface TechSpec extends FamilyTechDef {
  target: number | null;
}

function fuzzyMatch(target: string, pattern: string): boolean {
  const t = String(target || '').toLowerCase().trim();
  const p = String(pattern || '').toLowerCase().trim();
  if (!t || !p) return false;
  return t.includes(p) || p.includes(t);
}

export function parseTechSpecs(input: string): { ok: boolean; list: TechSpec[]; error: string | null } {
  const list: TechSpec[] = [];
  if (!input || !String(input).trim()) return { ok: true, list, error: null };

  const parts = String(input)
    .split(/[,，、\s\n]+/)
    .map((s) => s.trim())
    .filter(Boolean);

  for (const part of parts) {
    const eqIdx = part.indexOf('=');
    const namePart = (eqIdx >= 0 ? part.slice(0, eqIdx) : part).trim();
    let target: number | null = null;
    if (eqIdx >= 0) {
      const lvPart = part.slice(eqIdx + 1).trim();
      const parsed = parseInt(lvPart, 10);
      if (Number.isNaN(parsed) || parsed <= 0) {
        return { ok: false, list: [], error: `「${part}」等级无效: "=${lvPart}" 必须是正整数` };
      }
      target = parsed;
    }

    let tech: FamilyTechDef | null = Object.hasOwn(FAMILY_TECH_BY_NAME, namePart) ? FAMILY_TECH_BY_NAME[namePart] : null;
    if (!tech) {
      for (const def of FAMILY_TECH_LIST) {
        if (fuzzyMatch(def.name, namePart) || fuzzyMatch(namePart, def.name)) {
          tech = def;
          break;
        }
      }
    }
    if (!tech) {
      return { ok: false, list: [], error: `「${namePart}」不是有效科技名, 请从22个可用科技中选择` };
    }
    if (target !== null && target > tech.max) {
      return { ok: false, list: [], error: `「${namePart}」填写错误: 目标等级${target} 超过上限, ${tech.name} 最高 ${tech.max} 级` };
    }
    const exist = list.find((t) => t.name === tech!.name);
    if (exist) {
      if (target !== null) exist.target = target;
      continue;
    }
    list.push({ ...tech, target });
  }
  return { ok: true, list, error: null };
}

export function extractFamilyTechLevels(idx: Record<string, unknown>): {
  techpoint: number;
  levels: FamilyTechStateItem[];
} {
  const techpoint = Number(idx.techpoint ?? idx.techPoint ?? 0);
  return { techpoint, levels: readLevels(idx, Number) };
}

function readLevels<T>(idx: Record<string, unknown>, levelValue: (value: unknown) => T): FamilyTechStateItem<T>[] {
  return FAMILY_TECH_LIST.map((t) => {
    const lv = levelValue(idx[`l_${t.code}`] ?? 0);
    const needPt = Number(idx[`c_${t.code}`] ?? 0);
    const needVp = Number(idx[`d_${t.code}`] ?? 0);
    const full = Number(lv) >= t.max || (needVp === 0 && Number(lv) > 0);
    return { name: t.name, id: t.id, code: t.code, lv, max: t.max, needPt, needVp, full };
  });
}

interface UpgradeOptions {
  singleTechId?: number;
  techNameOverride?: string;
  reserveOverride?: number;
  manualReserve?: number | string;
  manualName?: string;
}

interface FamilyTechState {
  status: 'idle' | 'running' | 'done' | 'error';
  techpoint: unknown;
  coupon: number;
  levels: FamilyTechStateItem<unknown>[];
  logs: string[];
  lastResult: string;
}

const startupFailures = new WeakMap<CgiClient, { attempt: number; restartAt: number }>();
const states = new WeakMap<CgiClient, FamilyTechState>();
function stateFor(cgi: CgiClient): FamilyTechState {
  let state = states.get(cgi);
  if (!state) {
    state = { status: 'idle', techpoint: 0, coupon: 0, levels: [], logs: [], lastResult: '' };
    states.set(cgi, state);
  }
  return state;
}

export function getFamilyTechShowData(cgi: CgiClient) {
  const state = stateFor(cgi);
  return structuredClone({ ...state, levels: state.levels.map(({ code, ...row }) => row) });
}

export function readFamilyTechPanel(cgi: CgiClient): FamilyTechPanel {
  const state = stateFor(cgi);
  const tp = state.techpoint;
  const techpoint = typeof tp === 'number' || typeof tp === 'string' ? tp : null;
  const items = FAMILY_TECH_LIST.map((def) => {
    const row = state.levels.find((entry) => entry.id === def.id);
    const level = row ? Number(row.lv) || 0 : 0;
    const cost = row && !row.full ? (Number.isFinite(row.needPt) ? row.needPt : null) : null;
    return { id: def.id, name: def.name, level, maxLevel: def.max, cost };
  });
  return {
    status: state.status,
    techpoint,
    coupon: state.coupon,
    lastResult: state.lastResult,
    items,
  };
}

function nativeFamilyTechRestartAt(account: string, loadedAt: number): number {
  const hourMs = 3600_000;
  const timestamp = Buffer.alloc(8);
  timestamp.writeBigInt64LE(BigInt(Math.trunc(loadedAt)));
  const digest = createHash('md5').update(account).update('\0family_tech\0').update(timestamp).digest();
  const jitter = Number(digest.readBigUInt64LE() % BigInt(hourMs));
  return loadedAt + 6 * hourMs + jitter;
}

export function resetFamilyTechStartupRetry(cgi: CgiClient) {
  startupFailures.delete(cgi);
}

export function resetFamilyTechSession(cgi: CgiClient) {
  states.delete(cgi);
  resetFamilyTechStartupRetry(cgi);
}

function recordLog(state: FamilyTechState, message: string) {
  const time = new Date().toLocaleTimeString('zh-CN', { hour12: false });
  state.logs.unshift(`[${time}] ${message}`);
  if (state.logs.length > 500) state.logs.pop();
}

function addLog(ctx: FamilyTechCtx, state: FamilyTechState, message: string) {
  recordLog(state, message);
  ctx.log('farm', `[家族科技] ${message}`);
}

type Operation = 'index' | 'coupon' | 'techup';
const operationNames = { index: '家族科技状态', coupon: '点券查询', techup: '科技升级' };
class RequestTimeout extends Error {}
class BusinessRefusal extends Error {
  constructor(readonly detail: string, message: string) { super(message); }
}
class SessionStop extends Error {
  constructor(message: string, readonly authExpired: boolean) { super(message); }
}

async function request(ctx: FamilyTechCtx, act: Operation, recordPluginLog?: (message: string) => void, id?: number) {
  const params: Record<string, string> = {
    uIdx: ctx.uId || ctx.qq, uinY: recordPluginLog ? ctx.qq : ctx.qq || ctx.uId,
    farmTime: String(Math.floor(Date.now() / 1000)), version: ctx.readPlayerVersion?.() ?? '1',
  };
  const coupon = act === 'coupon';
  if (coupon) Object.assign(params, { from: '0', uin: ctx.qq, appid: '353' });
  else params.act = act;
  if (id !== undefined) params.id = String(id);
  let expired = false;
  let timer: ReturnType<typeof setTimeout> | undefined;
  try {
    const send = () => withAutomaticWork(() => !expired, () =>
      ctx.cgi.callShark('nc', coupon ? 'cgi_farm_xiaotan_index' : 'cgi_farm_family', params));
    let reply: CgiReply;
    if (recordPluginLog) {
      // The original observes completion only after each one-second delay.
      let outcome: { reply: CgiReply } | { error: unknown } | undefined;
      send().then(value => { outcome = { reply: value }; }, error => {
        if (error instanceof AutomaticWorkSuspended || error instanceof SessionStop) {
          outcome = { error };
        } else {
          const reason = errorText(error);
          outcome = { error: new BusinessRefusal('null', reason) };
          recordPluginLog(`❌ ${operationNames[act]} 请求异常: ${reason}`);
        }
      });
      for (let tick = 0; !outcome && tick < 15; tick++) await sleep(1000);
      if (!outcome) {
        expired = true;
        throw new RequestTimeout();
      }
      if ('error' in outcome) throw outcome.error;
      reply = outcome.reply;
    } else {
      const timeout = new Promise<never>((_, reject) => {
        timer = setTimeout(() => {
          expired = true;
          reject(new RequestTimeout(`${operationNames[act]}请求超时(15s)`));
        }, 15000);
      });
      reply = await Promise.race([send(), timeout]);
    }
    if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil) {
      if (reply.authExpired) ctx.onAuthExpired(reply.message);
      throw new SessionStop(reply.message, Boolean(reply.authExpired));
    }
    const data = reply.data as Record<string, unknown> | null;
    const httpStatus = reply.httpStatus ?? 200;
    // The plugin interprets each endpoint's numeric code after the transport checks.
    const requestFailed = recordPluginLog ? httpStatus < 200 || httpStatus >= 300 || reply.notFriend : !reply.ok;
    if (requestFailed || data?.code !== 1) {
      const json = JSON.stringify(data) ?? 'null';
      throw new BusinessRefusal(String(data?.direction || (act === 'index' ? json.slice(0, 200) : json)),
        String(data?.direction || reply.message || '响应无效'));
    }
    return data;
  } catch (err) {
    if (!recordPluginLog || err instanceof BusinessRefusal || err instanceof SessionStop || err instanceof AutomaticWorkSuspended) throw err;
    if (err instanceof RequestTimeout) {
      recordPluginLog(`⏱️ ${operationNames[act]} 超时(15s)`);
      throw new RequestTimeout(`${operationNames[act]}请求超时`);
    }
    const reason = errorText(err);
    recordPluginLog(`❌ ${operationNames[act]} 请求异常: ${reason}`);
    throw new BusinessRefusal('null', reason);
  } finally {
    clearTimeout(timer);
  }
}

function errorText(err: unknown) {
  if (err instanceof AutomaticWorkSuspended || err instanceof SessionStop) throw err;
  return err instanceof Error ? err.message : String(err);
}

/** Schedule runMain startup retries without occupying the worker between attempts. */
export async function runFamilyTechPlugin(ctx: FamilyTechCtx, opts: UpgradeOptions, manual: boolean): Promise<{
  ok: boolean; upgraded: number; summary: string; authExpired?: boolean; nextWakeAt?: number;
}> {
  if (manual) return runFamilyTechUpgrade(ctx, opts, 'manual');
  const previous = startupFailures.get(ctx.cgi);
  const restartAt = previous?.restartAt ?? nativeFamilyTechRestartAt(ctx.qq || ctx.uId, Date.now());
  try {
    if (!previous && stateFor(ctx.cgi).status !== 'running') states.delete(ctx.cgi);
    ctx.log('farm', `家族科技自动升级启动, 账号: ${ctx.qq}`);
    recordLog(stateFor(ctx.cgi), `家族科技自动升级启动, 账号: ${ctx.qq}`);
  } catch (err) {
    if (err instanceof AutomaticWorkSuspended) throw err;
    const attempt = (previous?.attempt ?? 0) + 1;
    const state = stateFor(ctx.cgi);
    recordLog(state, `❌ 启动出错: ${errorText(err)}, 600s后重试(${attempt}/5)`);
    if (attempt >= 5) {
      startupFailures.delete(ctx.cgi);
      const summary = '启动失败(已达最大重试)';
      recordLog(state, '❌ 达到最大重试次数, 停止自动任务');
      Object.assign(state, { status: 'error', lastResult: summary });
      return { ok: false, upgraded: 0, summary, nextWakeAt: restartAt };
    }
    startupFailures.set(ctx.cgi, { attempt, restartAt });
    return { ok: false, upgraded: 0, summary: `启动异常：${String(err)}，600s 后重试（${attempt}/5）`,
      nextWakeAt: Date.now() + 600000 };
  }
  startupFailures.delete(ctx.cgi);
  const result = await runFamilyTechUpgrade(ctx, opts, 'auto');
  return result.authExpired ? result : { ...result, nextWakeAt: restartAt };
}

export async function runFamilyTechUpgrade(ctx: FamilyTechCtx, opts?: UpgradeOptions, pluginMode?: 'manual' | 'auto'): Promise<{
  ok: boolean; authExpired?: boolean; upgraded: number; summary: string;
}> {
  const state = stateFor(ctx.cgi);
  const log = (msg: string, pluginMessage = msg) => addLog(ctx, state, pluginMode ? pluginMessage : msg);
  if (state.status === 'running') {
    if (pluginMode !== 'auto') log('重复触发被拒：任务正在运行中', '⚠️ 手动触发被拒: 任务运行中');
    return { ok: false, upgraded: 0, summary: '任务正在运行中' };
  }
  state.status = 'running';
  let upgraded = 0;
  let summary = '无需升级';
  try {
    if (pluginMode === 'manual') log(`🖐️ 手动触发升级: techName=${opts?.manualName ?? '(空)'}, reservePoint=${opts?.manualReserve ?? '(默认)'}`);
    // The worker already parses a saved override in base 10.
    const raw = opts?.reserveOverride ?? Number.parseInt(String(ctx.farm.familyTechKeepPoints), 10);
    const keep = opts?.manualReserve ?? (Number.isNaN(raw) || raw < 0 ? DEFAULT_RESERVE : Math.min(raw, 99999999));
    const techName = opts?.techNameOverride ?? ctx.farm.familyTechPriority;
    const parsed = parseTechSpecs(techName);
    let plan: TechSpec[];
    if (opts?.singleTechId !== undefined) {
      const tech = FAMILY_TECH_LIST.find(t => t.id === opts.singleTechId);
      if (!tech) return { ok: false, upgraded, summary: `未找到科技 #${opts.singleTechId}` };
      plan = [{ ...tech, target: null }];
    } else if (parsed.error) {
      state.lastResult = '规则错误: ' + parsed.error;
      log(state.lastResult, '❌ '+state.lastResult);
      return { ok: false, upgraded, summary: parsed.error };
    } else {
      plan = parsed.list.length ? parsed.list : FAMILY_TECH_LIST.map(tech => ({ ...tech, target: null }));
    }
    log(`规则：${techName || '按顺序升级全部'}，保留科技点 ${keep}`, `📋 规则: techName="${techName}", 保留科技点=${keep}`);
    if (pluginMode) {
      const names = parsed.list.map(tech => tech.name + (tech.target === null ? '' : '='+tech.target)).join(', ');
      log(names ? `▶️ 计划升级(${plan.length}项, 按顺序): ${names}` : `▶️ 未指定科技名, 按顺序升级全部 | 保留科技点${keep}`);
    }
    const recordPluginLog = pluginMode ? log : undefined;
    const refresh = async (final = false) => {
      const data = await request(ctx, 'index', recordPluginLog);
      if (pluginMode) {
        state.levels = readLevels(data, value => value);
        state.techpoint = final ? data.techpoint : Number(data.techpoint || 0);
      } else Object.assign(state, extractFamilyTechLevels(data));
    };
    const maxRounds = opts?.singleTechId === undefined ? MAX_ROUND : 1;
    techs: for (const tech of plan) {
      const targetText = tech.target === null ? `目标满级(${tech.max})` : `目标${tech.target}级`;
      log(`开始升级：${tech.name}，目标 ${tech.target ?? tech.max} 级`, `▶️ 开始升级: ${tech.name} | ${targetText} | 保留科技点${keep}`);
      for (let round = 1; round <= maxRounds; round++) {
        try { await refresh(); } catch (err) {
          const reason = errorText(err);
          summary = '状态查询失败: ' + reason;
          log(summary, err instanceof BusinessRefusal ? `❌ 状态查询失败: ${err.detail}, 停止` : `❌ 状态查询异常: ${reason}, 停止`);
          break techs;
        }
        const { lv, needPt, needVp } = state.levels[tech.id - 1];
        const atMax = Number(lv) >= tech.max;
        if (atMax || (tech.target !== null && Number(lv) >= tech.target)) {
          log(`${tech.name} ${atMax ? '已满级' : '已达目标等级'}（${lv}级）`, atMax
            ? `🎉 ${tech.name} 已满级(${lv}/${tech.max})` : `🎯 ${tech.name} 已达目标等级(${lv}/${tech.target})`);
          break;
        }
        // manualUpgrade passes its payload through; a string keep concatenates with the cost.
        const threshold = typeof keep === 'string' ? Number(keep + needPt) : keep + needPt;
        const points = Number(state.techpoint);
        if (pluginMode ? points <= threshold : !(points > threshold)) {
          summary = `科技点不足(拥有${state.techpoint} ≤ 保留${keep}+需${needPt})`;
          log(summary, `🛑 科技点不足: 拥有${state.techpoint} ≤ 保留${keep}+需${needPt}, 停止`);
          break techs;
        }
        let coupon = -1;
        const minCoupons = Number((ctx.farm as unknown as Record<string, unknown>).familyTechMinCoupons ?? 0) || 0;
        if (needVp > 0) {
          try { coupon = Number((await request(ctx, 'coupon', recordPluginLog)).coupon || 0); }
          catch (err) { log(`点券查询失败：${errorText(err)}，由服务端校验`, `⚠️ 点券查询${err instanceof RequestTimeout ? '超时' : '失败'}, 跳过本地点券校验`); }
          if (coupon >= 0) state.coupon = coupon;
          const requiredCoupon = needVp + Math.max(0, minCoupons);
          if (coupon >= 0 && coupon < requiredCoupon) {
            summary = `点券不足(拥有${coupon} < 需${requiredCoupon})`;
            log(summary, `🛑 点券不足: 拥有${coupon} < 需${requiredCoupon}, 停止`);
            break techs;
          }
        }
        const targetMark = tech.target === null ? '' : ` → ${tech.target}`;
        const vpText = needVp > 0 ? (coupon >= 0 ? `点券${coupon}/${needVp}` : `需点券${needVp}(服务端校验)`) : '无需点券';
        log(`第${round}轮 ${tech.name} Lv.${lv}/${tech.max}，需科技点 ${needPt}，需点券 ${needVp}`,
          `[第${round}轮] ${tech.name} Lv.${lv}/${tech.max}${targetMark} | 科技点${state.techpoint} | 需科技点${needPt} | ${vpText}`);
        let up: Record<string, unknown>;
        try {
          up = await request(ctx, 'techup', recordPluginLog, tech.id);
        } catch (err) {
          const reason = errorText(err);
          if (!(err instanceof RequestTimeout)) await sleep(2000);
          summary = `${tech.name} 升级失败: ${reason}`;
          if (err instanceof BusinessRefusal) {
            const detail = err.detail;
            log(summary, detail.includes('科技点数不足') ? '🛑 科技点数不足, 停止' :
              detail.includes('点券数量不足') ? '🛑 点券数量不足, 停止' : `❌ 失败: ${detail}, 停止`);
          } else log(summary, `❌ 升级请求异常: ${reason}, 停止`);
          break techs;
        }
        await sleep(2000);
        upgraded++;
        state.lastResult = `${tech.name} 升到${pluginMode ? up.lv : up.lv ?? Number(lv) + 1}级`;
        summary = `${state.lastResult}，消耗 ${up.consume ?? '—'}，剩余科技点 ${up.techPoint ?? '—'}`;
        ctx.noteAction(`家族科技·${tech.name}`);
        log(summary, `✅ ${state.lastResult} | 消耗${up.consume} | 剩${up.techPoint}`);
        if (round === MAX_ROUND) log(`${tech.name} 达到最大轮数${MAX_ROUND}，转下一个`, `⚠️ ${tech.name} 达到最大轮数${MAX_ROUND}, 转下一个`);
      }
      await sleep(1000);
    }
    if (opts?.singleTechId === undefined) {
      try { await refresh(true); } catch (err) {
        const reason = errorText(err);
        if (!pluginMode) log('结束时刷新失败: ' + reason);
      }
    }
    state.lastResult ||= '最近一次任务完成';
    log('任务完成', '🏁 任务完成');
    return { ok: true, upgraded, summary: upgraded ? `共升级 ${upgraded} 级（${summary}）` : summary };
  } catch (err) {
    state.status = 'error';
    if (err instanceof AutomaticWorkSuspended) throw err;
    const message = err instanceof Error ? err.message : String(err);
    log(message, `❌ 出错: ${message}`);
    return { ok: false, upgraded, summary: message, authExpired: err instanceof SessionStop && err.authExpired };
  } finally {
    if (state.status === 'running') state.status = 'done';
  }
}
