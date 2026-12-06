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
import type { FarmOptions } from '../../config.js';
import type { CgiClient } from '../../qq/cgi.js';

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

export interface FamilyTechStateItem {
  name: string;
  id: number;
  code: number;
  lv: number;
  max: number;
  needPt: number;
  needVp: number;
  full: boolean;
}

export interface FamilyTechCtx {
  uId: string;
  qq: string;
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

    let tech: FamilyTechDef | null = FAMILY_TECH_BY_NAME[namePart] ?? null;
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
      return { ok: false, list: [], error: `「${namePart}」目标等级${target} 超过上限(${tech.max}级)` };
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
  const levels: FamilyTechStateItem[] = FAMILY_TECH_LIST.map((t) => {
    const lv = Number(idx[`l_${t.code}`] ?? 0);
    const needPt = Number(idx[`c_${t.code}`] ?? 0);
    const needVp = Number(idx[`d_${t.code}`] ?? 0);
    const full = lv >= t.max || (needVp === 0 && lv > 0);
    return { name: t.name, id: t.id, code: t.code, lv, max: t.max, needPt, needVp, full };
  });
  return { techpoint, levels };
}

function baseParams(ctx: FamilyTechCtx, act: string, extra: Record<string, string> = {}) {
  const u = String(ctx.uId || ctx.qq || '');
  return {
    act,
    uinY: u,
    uIdx: u,
    farmTime: String(Math.floor(Date.now() / 1000)),
    version: '1',
    ...extra,
  };
}

async function getCoupon(ctx: FamilyTechCtx): Promise<number> {
  const u = String(ctx.uId || ctx.qq || '');
  const r = await ctx.cgi.callShark('nc', 'cgi_farm_xiaotan_index', {
    from: '0',
    uIdx: u,
    uinY: u,
    uin: String(ctx.qq || u),
    farmTime: String(Math.floor(Date.now() / 1000)),
    appid: '353',
    version: '1',
  });
  if (!r.ok || !r.data || typeof r.data !== 'object') return -1;
  const d = r.data as Record<string, unknown>;
  if (Number(d.code) !== 1) return -1;
  return Number(d.coupon ?? 0);
}

export async function runFamilyTechUpgrade(
  ctx: FamilyTechCtx,
  opts?: { singleTechId?: number; techNameOverride?: string; reserveOverride?: number },
): Promise<{ ok: boolean; authExpired?: boolean; upgraded: number; summary: string }> {
  const keepRaw = opts?.reserveOverride ?? Number(ctx.farm.familyTechKeepPoints);
  const keep = Number.isNaN(keepRaw) || keepRaw < 0 ? DEFAULT_RESERVE : Math.min(99999999, Math.floor(keepRaw));

  let plan: TechSpec[];
  if (opts?.singleTechId) {
    const found = FAMILY_TECH_LIST.find((t) => t.id === opts.singleTechId);
    if (!found) return { ok: false, upgraded: 0, summary: `未找到科技 #${opts.singleTechId}` };
    plan = [{ ...found, target: null }];
  } else {
    const ruleName = opts?.techNameOverride ?? ctx.farm.familyTechPriority;
    const parsed = parseTechSpecs(ruleName);
    if (!parsed.ok) {
      ctx.log('farm', `[家族科技] 规则错误: ${parsed.error}`);
      return { ok: false, upgraded: 0, summary: parsed.error || '科技规则无效' };
    }
    plan = parsed.list.length > 0 ? parsed.list : FAMILY_TECH_LIST.map((t) => ({ ...t, target: null }));
  }

  let upgraded = 0;
  let lastSummary = '无需升级';
  const maxRounds = opts?.singleTechId ? 1 : MAX_ROUND;

  for (const tech of plan) {
    let globalStop = false;
    for (let round = 1; round <= maxRounds; round++) {
      const idxRes = await ctx.cgi.callShark('nc', 'cgi_farm_family', baseParams(ctx, 'index'));
      if (idxRes.authExpired) {
        ctx.onAuthExpired(idxRes.message);
        return { ok: false, authExpired: true, upgraded, summary: '账号授权已过期' };
      }
      const idx = idxRes.data && typeof idxRes.data === 'object' ? (idxRes.data as Record<string, unknown>) : null;
      if (!idx || Number(idx.code) !== 1) {
        lastSummary = `状态查询失败: ${String(idx?.direction ?? idxRes.message)}`;
        globalStop = true;
        break;
      }

      const lv = Number(idx[`l_${tech.code}`] ?? 0);
      const needPt = Number(idx[`c_${tech.code}`] ?? 0);
      const needVp = Number(idx[`d_${tech.code}`] ?? 0);
      const myPoint = Number(idx.techpoint ?? idx.techPoint ?? 0);

      if (lv >= tech.max) {
        ctx.log('farm', `[家族科技] ${tech.name} 已满级(${lv}/${tech.max})`);
        break;
      }
      if (tech.target !== null && lv >= tech.target) {
        ctx.log('farm', `[家族科技] ${tech.name} 已达目标等级(${lv}/${tech.target})`);
        break;
      }
      if (!opts?.singleTechId && myPoint <= keep + needPt) {
        lastSummary = `科技点不足(拥有${myPoint} ≤ 保留${keep}+需${needPt})`;
        ctx.log('farm', `[家族科技] ${lastSummary}，停止`);
        globalStop = true;
        break;
      }
      if (needVp > 0) {
        const coupon = await getCoupon(ctx);
        if (coupon >= 0 && coupon < needVp) {
          lastSummary = `点券不足(拥有${coupon} < 需${needVp})`;
          ctx.log('farm', `[家族科技] ${lastSummary}，停止`);
          globalStop = true;
          break;
        }
      }

      const upRes = await ctx.cgi.callShark('nc', 'cgi_farm_family', baseParams(ctx, 'techup', { id: String(tech.id) }));
      if (upRes.authExpired) {
        ctx.onAuthExpired(upRes.message);
        return { ok: false, authExpired: true, upgraded, summary: '账号授权已过期' };
      }
      const up = upRes.data && typeof upRes.data === 'object' ? (upRes.data as Record<string, unknown>) : null;
      await sleep(2000);
      if (up && Number(up.code) === 1) {
        upgraded++;
        lastSummary = `${tech.name} 升到 ${String(up.lv ?? lv + 1)} 级（剩科技点 ${String(up.techPoint ?? '')}）`;
        ctx.noteAction(`家族科技·${tech.name}`);
        ctx.log('farm', `[家族科技] ${lastSummary}`);
      } else {
        const dir = String(up?.direction ?? upRes.message ?? '升级失败');
        lastSummary = dir.includes('科技点数不足')
          ? '科技点数不足，停止'
          : dir.includes('点券数量不足')
            ? '点券数量不足，停止'
            : `${tech.name} 升级失败: ${dir}`;
        ctx.log('farm', `[家族科技] ${lastSummary}`);
        globalStop = true;
        break;
      }
    }
    if (globalStop) break;
    await sleep(1000);
  }

  return { ok: true, upgraded, summary: upgraded > 0 ? `共升级 ${upgraded} 级（${lastSummary}）` : lastSummary };
}
