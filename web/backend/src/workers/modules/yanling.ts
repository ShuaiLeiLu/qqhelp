/**
 * [REA 05/25] 言灵升星升级[佚名]@1.0.1 — 1:1 忠实还原自 QuickJS 字节码
 * 归属原生板块：2.0系统 · 农场 2.0 → 魔法池
 *
 * 精确协议：
 *   1. 查询：{!nc}magicquery?act=2010118  data={ uinY, uIdx, farmTime, appid:'353', version:'1' }
 *      读取 res.yanlingList（YanlingId / YanlingLevel / YanlingStar）、res.rep、res.yanlingPieceList、res.vt*
 *   2. 资质培养：{!nc}magicexchange?act=2010121  data={ uinY, index:String(id), num:String(count), uIdx, farmTime, appid:'353', version:'1' }
 *   3. 言灵升星：{!nc}magicexchange?act=2010122  data={ uinY, index:String(id), uIdx, farmTime, appid:'353', version:'1' }
 *
 * 精确常量与双线规则（严格取自 model.jsc / rule.jsc / logic.jsc）：
 *   PILL_ID = 11001, pieceId(id) = 11100 + id, MAX_STAR = 16, MAX_LEVEL = 50
 *   LEVEL_COST[1..49], STAR_COST[0..15]
 *   指定规则双线分离：升星线各言灵独立；资质线严格串行（前排未达标阻塞后续与全局资质）
 */
import type { FarmOptions } from '../../config.js';
import type { CgiClient } from '../../qq/cgi.js';

export const YANLING_PILL_ID = 11001;
export const YANLING_MAX_STAR = 16;
export const YANLING_MAX_LEVEL = 50;
export const yanlingPieceId = (id: number) => 11100 + id;

export const YANLING_LEVEL_COST: Record<number, number> = {
  1: 50, 2: 55, 3: 60, 4: 65, 5: 70, 6: 75, 7: 80, 8: 85, 9: 90, 10: 95,
  11: 100, 12: 105, 13: 110, 14: 115, 15: 120, 16: 125, 17: 130, 18: 135, 19: 140, 20: 145,
  21: 155, 22: 165, 23: 175, 24: 185, 25: 195, 26: 205, 27: 215, 28: 225, 29: 235, 30: 245,
  31: 255, 32: 265, 33: 275, 34: 285, 35: 295, 36: 305, 37: 315, 38: 325, 39: 335, 40: 345,
  41: 365, 42: 385, 43: 405, 44: 425, 45: 445, 46: 465, 47: 485, 48: 505, 49: 525,
};

export const YANLING_STAR_COST: Record<number, number> = {
  0: 20, 1: 20, 2: 20, 3: 40, 4: 40, 5: 40, 6: 40, 7: 80,
  8: 60, 9: 60, 10: 60, 11: 120, 12: 100, 13: 100, 14: 100, 15: 200,
};

const REQ_RETRY_DELAY_MS = 5000;
const REQ_MAX_RETRY = 3;
const OP_DELAY_MS = 3000;
const RETRY_DELAY_MS = 10000;
const MAX_RETRY = 3;

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));

export interface YanlingCtx {
  uId: string;
  qq: string;
  cgi: CgiClient;
  farm: FarmOptions;
  log: (channel: 'farm' | 'ranch' | 'system', text: string) => void;
  noteAction: (label: string) => void;
  onAuthExpired: (reason: string) => void;
}

export interface YanlingItem {
  id: number;
  level: number;
  star: number;
  pieces: number;
}

export interface YanlingSpecificRule {
  yanlingId: number;
  type: 'star' | 'level';
  target: number;
}

export interface ParsedYanlingRules {
  globalLevel: number;
  globalStar: number;
  specific: YanlingSpecificRule[];
  ignore: number[];
}

export function parseYanlingRules(farm: FarmOptions): ParsedYanlingRules {
  const r: ParsedYanlingRules = { globalLevel: 0, globalStar: 0, specific: [], ignore: [] };
  const mode = String(farm.mpYanlingMode || 'both');
  if (mode === 'both' || mode === 'level') r.globalLevel = YANLING_MAX_LEVEL;
  if (mode === 'both' || mode === 'star') r.globalStar = YANLING_MAX_STAR;

  const ignRaw = String(farm.mpYanlingIgnore || '').trim();
  if (ignRaw) {
    for (const s of ignRaw.split(/[,，|｜\s]+/).map((x) => x.trim()).filter(Boolean)) {
      const n = parseInt(s, 10);
      if (!Number.isNaN(n)) r.ignore.push(n);
    }
  }

  const raw = String(farm.mpYanlingRules || '').trim();
  if (raw) {
    const parts = raw.split(/[,，|｜\s]+/).map((s) => s.trim()).filter(Boolean);
    for (const part of parts) {
      const eq = part.indexOf('=');
      const name = (eq >= 0 ? part.slice(0, eq) : part).trim();
      const lv = eq >= 0 ? parseInt(part.slice(eq + 1), 10) : 0;
      if (!name || Number.isNaN(lv) || lv < 1) continue;
      const isStar = /[sS]$/.test(name);
      const id = parseInt(isStar ? name.slice(0, -1) : name, 10);
      if (Number.isNaN(id)) continue;
      r.specific.push({
        yanlingId: id,
        type: isStar ? 'star' : 'level',
        target: Math.min(isStar ? YANLING_MAX_STAR : YANLING_MAX_LEVEL, lv),
      });
    }
  }
  return r;
}

function buildRepMap(res: Record<string, unknown>): Record<number, number> {
  const repMap: Record<number, number> = {};
  if (Array.isArray(res.rep)) {
    for (const it of res.rep) {
      if (it && typeof it === 'object') {
        const rec = it as Record<string, unknown>;
        repMap[Number(rec.id)] = Number(rec.num ?? 0);
      }
    }
  }
  if (Array.isArray(res.yanlingPieceList)) {
    for (const p of res.yanlingPieceList) {
      if (p && typeof p === 'object') {
        const rec = p as Record<string, unknown>;
        const id = Number(rec.id);
        if (repMap[id] === undefined) repMap[id] = Number(rec.num ?? 0);
      }
    }
  }
  for (const [k, v] of Object.entries(res)) {
    if (k.startsWith('vt')) {
      const id = parseInt(k.slice(2), 10);
      if (!Number.isNaN(id) && repMap[id] === undefined) repMap[id] = Number(v ?? 0);
    }
  }
  return repMap;
}

async function reqWithRetry(
  ctx: YanlingCtx,
  url: string,
  data: Record<string, string | number>,
): Promise<{ authExpired?: boolean; data: Record<string, unknown> | null }> {
  for (let attempt = 0; attempt <= REQ_MAX_RETRY; attempt++) {
    const res = await ctx.cgi.callShark('nc', url, data);
    if (res.authExpired) {
      ctx.onAuthExpired(res.message);
      return { authExpired: true, data: null };
    }
    if (res.data && typeof res.data === 'object') {
      return { data: res.data as Record<string, unknown> };
    }
    if (attempt < REQ_MAX_RETRY) await sleep(REQ_RETRY_DELAY_MS);
  }
  return { data: null };
}

export async function queryYanlingState(ctx: YanlingCtx): Promise<{
  ok: boolean;
  authExpired?: boolean;
  pillNum: number;
  yanlings: YanlingItem[];
  repMap: Record<number, number>;
  message?: string;
}> {
  const u = String(ctx.qq || ctx.uId || '');
  const r = await reqWithRetry(ctx, 'magicquery?act=2010118', {
    uinY: u,
    uIdx: u,
    farmTime: Math.floor(Date.now() / 1000),
    appid: '353',
    version: '1',
  });
  if (r.authExpired) return { ok: false, authExpired: true, pillNum: 0, yanlings: [], repMap: {}, message: '授权已过期' };
  const d = r.data;
  if (!d || (Number(d.code) !== 1 && Number(d.ecode) !== 0)) {
    return { ok: false, pillNum: 0, yanlings: [], repMap: {}, message: '言灵信息查询失败' };
  }
  const repMap = buildRepMap(d);
  const rawList = Array.isArray(d.yanlingList) ? d.yanlingList : [];
  const yanlings: YanlingItem[] = rawList
    .filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
    .map((y) => {
      const id = Number(y.YanlingId ?? y.id ?? 0);
      return {
        id,
        level: Number(y.YanlingLevel ?? y.level ?? 0),
        star: Number(y.YanlingStar ?? y.star ?? 0),
        pieces: repMap[yanlingPieceId(id)] ?? 0,
      };
    });
  return { ok: true, pillNum: repMap[YANLING_PILL_ID] ?? 0, yanlings, repMap };
}

async function doStarUp(
  ctx: YanlingCtx,
  item: YanlingItem,
  target: number,
  repMap: Record<number, number>,
): Promise<{ count: number; authExpired?: boolean }> {
  const u = String(ctx.qq || ctx.uId || '');
  const pid = yanlingPieceId(item.id);
  let star = item.star;
  let count = 0;
  let retry = 0;

  while (star < target) {
    if (star >= YANLING_MAX_STAR) break;
    const need = YANLING_STAR_COST[star];
    if (!need) break;
    const have = repMap[pid];
    if (have === undefined || have < need) break;

    const r = await reqWithRetry(ctx, 'magicexchange?act=2010122', {
      uinY: u,
      index: String(item.id),
      uIdx: u,
      farmTime: Math.floor(Date.now() / 1000),
      appid: '353',
      version: '1',
    });
    if (r.authExpired) return { count, authExpired: true };
    const act = r.data;
    if (act && Number(act.code) === 1) {
      retry = 0;
      repMap[pid] -= need;
      let ns = star + 1;
      if (Array.isArray(act.yanlingList)) {
        const found = act.yanlingList.find(
          (v): v is Record<string, unknown> => Boolean(v && typeof v === 'object' && Number((v as Record<string, unknown>).YanlingId) === item.id),
        );
        if (found && found.YanlingStar !== undefined) ns = Number(found.YanlingStar);
      }
      star = ns;
      item.star = ns;
      item.pieces = repMap[pid];
      count++;
      ctx.noteAction(`言灵${item.id}升到${ns}星`);
      ctx.log('farm', `[言灵升星] 言灵${item.id} 升到 ${ns} 星（消耗碎片×${need}，剩余 ${repMap[pid]}）`);
      await sleep(OP_DELAY_MS);
    } else {
      retry++;
      if (retry >= MAX_RETRY) break;
      await sleep(RETRY_DELAY_MS);
    }
  }
  return { count };
}

async function doLevelUp(
  ctx: YanlingCtx,
  item: YanlingItem,
  target: number,
  repMap: Record<number, number>,
): Promise<{ count: number; authExpired?: boolean }> {
  const u = String(ctx.qq || ctx.uId || '');
  let lv = item.level;
  let count = 0;
  let retry = 0;

  while (lv < target) {
    if (lv >= YANLING_MAX_LEVEL) break;
    const need = YANLING_LEVEL_COST[lv];
    if (!need) break;
    const have = repMap[YANLING_PILL_ID];
    if (have === undefined || have < need) break;

    const r = await reqWithRetry(ctx, 'magicexchange?act=2010121', {
      uinY: u,
      index: String(item.id),
      num: '1',
      uIdx: u,
      farmTime: Math.floor(Date.now() / 1000),
      appid: '353',
      version: '1',
    });
    if (r.authExpired) return { count, authExpired: true };
    const act = r.data;
    if (act && Number(act.code) === 1) {
      retry = 0;
      repMap[YANLING_PILL_ID] -= need;
      let nlv = lv + 1;
      if (Array.isArray(act.yanlingList)) {
        const found = act.yanlingList.find(
          (v): v is Record<string, unknown> => Boolean(v && typeof v === 'object' && Number((v as Record<string, unknown>).YanlingId) === item.id),
        );
        if (found && found.YanlingLevel !== undefined) nlv = Number(found.YanlingLevel);
      }
      lv = nlv;
      item.level = nlv;
      count++;
      ctx.noteAction(`言灵${item.id}培养至Lv.${nlv}`);
      ctx.log('farm', `[言灵培养] 言灵${item.id} 升到 Lv.${nlv}（消耗资质丹×${need}，剩余 ${repMap[YANLING_PILL_ID]}）`);
      await sleep(OP_DELAY_MS);
    } else {
      retry++;
      if (retry >= MAX_RETRY) break;
      await sleep(RETRY_DELAY_MS);
    }
  }
  return { count };
}

export async function runYanlingTrain(ctx: YanlingCtx): Promise<{
  ok: boolean;
  authExpired?: boolean;
  totalUp: number;
  summary: string;
}> {
  const rules = parseYanlingRules(ctx.farm);
  const hasGlobal = rules.globalLevel > 0 || rules.globalStar > 0;
  if (!hasGlobal && rules.specific.length === 0) {
    return { ok: true, totalUp: 0, summary: '未启用言灵升星或培养规则' };
  }

  const st = await queryYanlingState(ctx);
  if (st.authExpired) return { ok: false, authExpired: true, totalUp: 0, summary: '授权已过期' };
  if (!st.ok) return { ok: false, totalUp: 0, summary: st.message || '言灵查询失败' };
  if (st.yanlings.length === 0) return { ok: true, totalUp: 0, summary: '未拥有任何言灵' };

  let totalUp = 0;
  const repMap = st.repMap;

  if (rules.specific.length > 0) {
    // 1. 升星线：各言灵独立（碎片不共享）
    for (const rule of rules.specific.filter((s) => s.type === 'star')) {
      if (rules.ignore.includes(rule.yanlingId)) continue;
      const my = st.yanlings.find((v) => v.id === rule.yanlingId);
      if (!my || rule.target <= my.star) continue;
      const res = await doStarUp(ctx, my, rule.target, repMap);
      if (res.authExpired) return { ok: false, authExpired: true, totalUp, summary: '授权已过期' };
      totalUp += res.count;
    }

    // 2. 资质线：严格串行（前排未达标阻塞后续与全局资质）
    const lvRules = rules.specific.filter((s) => s.type === 'level');
    let lvBlocked = false;
    for (const rule of lvRules) {
      if (rules.ignore.includes(rule.yanlingId)) continue;
      const my = st.yanlings.find((v) => v.id === rule.yanlingId);
      if (!my || rule.target <= my.level) continue;
      const res = await doLevelUp(ctx, my, rule.target, repMap);
      if (res.authExpired) return { ok: false, authExpired: true, totalUp, summary: '授权已过期' };
      totalUp += res.count;
      if (my.level < rule.target) {
        ctx.log('farm', `[言灵培养] 资质线阻塞：言灵${rule.yanlingId} 未达目标 Lv.${rule.target}，保留资质丹给优先目标`);
        lvBlocked = true;
        break;
      }
    }

    if (rules.globalLevel > 0 && !lvBlocked) {
      for (const my of st.yanlings) {
        if (rules.ignore.includes(my.id) || my.level >= rules.globalLevel) continue;
        const res = await doLevelUp(ctx, my, rules.globalLevel, repMap);
        if (res.authExpired) return { ok: false, authExpired: true, totalUp, summary: '授权已过期' };
        totalUp += res.count;
      }
    }

    if (rules.globalStar > 0) {
      for (const my of st.yanlings) {
        if (rules.ignore.includes(my.id) || my.star >= rules.globalStar) continue;
        const res = await doStarUp(ctx, my, rules.globalStar, repMap);
        if (res.authExpired) return { ok: false, authExpired: true, totalUp, summary: '授权已过期' };
        totalUp += res.count;
      }
    }
  } else {
    for (const my of st.yanlings) {
      if (rules.ignore.includes(my.id)) continue;
      if (rules.globalLevel > 0 && my.level < rules.globalLevel) {
        const res = await doLevelUp(ctx, my, rules.globalLevel, repMap);
        if (res.authExpired) return { ok: false, authExpired: true, totalUp, summary: '授权已过期' };
        totalUp += res.count;
      }
      if (rules.globalStar > 0 && my.star < rules.globalStar) {
        const res = await doStarUp(ctx, my, rules.globalStar, repMap);
        if (res.authExpired) return { ok: false, authExpired: true, totalUp, summary: '授权已过期' };
        totalUp += res.count;
      }
    }
  }

  return {
    ok: true,
    totalUp,
    summary: `言灵 ${st.yanlings.length} 项（资质丹 ${repMap[YANLING_PILL_ID] ?? 0}），本轮升星/培养 ${totalUp} 次`,
  };
}
