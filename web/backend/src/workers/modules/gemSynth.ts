/**
 * [REA 06/25] 宝石合成[佚名]@1.1.0 — 1:1 忠实还原自 QuickJS 字节码
 * 归属原生板块：2.0系统 · 农场 2.0 → 魔法池
 *
 * 精确协议：
 *   1. 查询宝石背包：{!nc}magicquery?act=2010058（读取 vt<gemId>，失败降级用合成接口 op=1, id=2807）
 *   2. 合成宝石：{!nc}magicexchange?act=2010072  data={ op: 1(单次)|2(一键), id }，ecode===-10000 重试 3 次
 *   3. 逐孔镶嵌/卸载：{!nc}magicexchange?act=2010074  data={ eid, place: slot+1, gemid(0=卸载) }
 *   4. 查询守卫装备：{!nc}magicquery?act=2010039  data={ heroindex }
 *   5. 守卫一键镶嵌：{!nc}magicexchange?act=2010076  data={ heroindex }
 *
 * 精确宝石 ID 映射表（严格取自字节码）：
 *   红玛瑙(1武器): 2786..2792, 8级2821, 9级2822
 *   绿翡翠(3戒指): 2793..2799, 8级2825, 9级2826
 *   蓝水晶(2护甲): 2800..2806, 8级2823, 9级2824
 *   虎眼石(4饰品): 2807..2813, 8级2827, 9级2828
 */
import type { FarmOptions } from '../../config.js';
import type { CgiClient } from '../../qq/cgi.js';

export const GEM_TYPES = ['红玛瑙', '绿翡翠', '蓝水晶', '虎眼石'] as const;
export type GemType = (typeof GEM_TYPES)[number];

export const GEM_MAX_LV = 9;
export const GEM_SYNTH_COST = 3;
const ECODE_BUSY = -10000;
const SYNTH_GAP_MS = 1000;
const OP_GAP_MS = 1000;
const RETRY_DELAY_MS = 3000;
const MAX_RETRY = 3;

export const GEM_ID_MAP: Record<GemType, Record<number, number>> = {
  红玛瑙: { 1: 2786, 2: 2787, 3: 2788, 4: 2789, 5: 2790, 6: 2791, 7: 2792, 8: 2821, 9: 2822 },
  绿翡翠: { 1: 2793, 2: 2794, 3: 2795, 4: 2796, 5: 2797, 6: 2798, 7: 2799, 8: 2825, 9: 2826 },
  蓝水晶: { 1: 2800, 2: 2801, 3: 2802, 4: 2803, 5: 2804, 6: 2805, 7: 2806, 8: 2823, 9: 2824 },
  虎眼石: { 1: 2807, 2: 2808, 3: 2809, 4: 2810, 5: 2811, 6: 2812, 7: 2813, 8: 2827, 9: 2828 },
};

export const EQUIP_GEM_TYPE: Record<number, GemType> = {
  1: '红玛瑙',
  2: '蓝水晶',
  3: '绿翡翠',
  4: '虎眼石',
};

const QUALITY_ORDER: Record<string, number> = { '3': 0, '2': 1, '1': 2 };
const NAME_ORDER = ['狂战', '战士', '刺客', '游侠'];

export const GEM_ID_INFO: Record<number, { type: GemType; lv: number }> = (() => {
  const m: Record<number, { type: GemType; lv: number }> = {};
  for (const type of GEM_TYPES) {
    for (const [lvStr, id] of Object.entries(GEM_ID_MAP[type])) {
      m[id] = { type, lv: Number(lvStr) };
    }
  }
  return m;
})();

export function gemName(id: number): string {
  const info = GEM_ID_INFO[id];
  return info ? `${info.type}${info.lv}级` : `物品${id}`;
}

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));
const lastGemRoundAt = new Map<string, number>();

export interface GemSynthCtx {
  uId: string;
  qq: string;
  cgi: CgiClient;
  farm: FarmOptions;
  log: (channel: 'farm' | 'ranch' | 'system', text: string) => void;
  noteAction: (label: string) => void;
  onAuthExpired: (reason: string) => void;
}

function baseData(ctx: GemSynthCtx): Record<string, string | number> {
  const u = String(ctx.qq || ctx.uId || '');
  return {
    uinY: u,
    uIdx: u,
    farmTime: Math.floor(Date.now() / 1000),
    appid: '353',
    version: '1',
  };
}

function applyBag(res: Record<string, unknown> | null, bag: Record<number, number>): boolean {
  if (!res) return false;
  let has = false;
  for (const [k, v] of Object.entries(res)) {
    if (k.startsWith('vt')) {
      const id = parseInt(k.slice(2), 10);
      if (GEM_ID_INFO[id]) {
        bag[id] = Number(v || 0);
        has = true;
      }
    }
  }
  return has;
}

export async function fetchGemBag(ctx: GemSynthCtx): Promise<{
  ok: boolean;
  authExpired?: boolean;
  bag: Record<number, number>;
  totalGems: number;
}> {
  const bag: Record<number, number> = {};
  const qRes = await ctx.cgi.callShark('nc', 'magicquery?act=2010058', baseData(ctx));
  if (qRes.authExpired) {
    ctx.onAuthExpired(qRes.message);
    return { ok: false, authExpired: true, bag, totalGems: 0 };
  }
  const qData = qRes.data && typeof qRes.data === 'object' ? (qRes.data as Record<string, unknown>) : null;
  let ok = applyBag(qData, bag);
  if (!ok) {
    const sRes = await ctx.cgi.callShark('nc', 'magicexchange?act=2010072', {
      ...baseData(ctx),
      op: 1,
      id: GEM_ID_MAP['虎眼石'][1],
    });
    if (sRes.authExpired) {
      ctx.onAuthExpired(sRes.message);
      return { ok: false, authExpired: true, bag, totalGems: 0 };
    }
    const sData = sRes.data && typeof sRes.data === 'object' ? (sRes.data as Record<string, unknown>) : null;
    ok = applyBag(sData, bag);
  }
  const totalGems = Object.values(bag).reduce((a, b) => a + b, 0);
  return { ok, bag, totalGems };
}

async function synthOnce(ctx: GemSynthCtx, id: number, bag: Record<number, number>): Promise<{ ok: boolean; authExpired?: boolean }> {
  for (let attempt = 0; attempt <= MAX_RETRY; attempt++) {
    const res = await ctx.cgi.callShark('nc', 'magicexchange?act=2010072', { ...baseData(ctx), op: 1, id });
    if (res.authExpired) {
      ctx.onAuthExpired(res.message);
      return { ok: false, authExpired: true };
    }
    const d = res.data && typeof res.data === 'object' ? (res.data as Record<string, unknown>) : null;
    if (d && Number(d.code) === 1) {
      const info = GEM_ID_INFO[id];
      const targetId = d.targetid !== undefined && d.targetid !== null
        ? Number(d.targetid)
        : GEM_ID_MAP[info.type][Math.min(info.lv + 1, GEM_MAX_LV)];
      bag[id] = Math.max((bag[id] || 0) - GEM_SYNTH_COST, 0);
      bag[targetId] = (bag[targetId] || 0) + 1;
      applyBag(d, bag);
      ctx.noteAction(`合成${gemName(targetId)}`);
      ctx.log('farm', `[宝石合成] ${gemName(id)} ×${GEM_SYNTH_COST} → ${gemName(targetId)}`);
      return { ok: true };
    }
    applyBag(d, bag);
    if (d && Number(d.ecode) === ECODE_BUSY && attempt < MAX_RETRY) {
      await sleep(RETRY_DELAY_MS);
      continue;
    }
    return { ok: false };
  }
  return { ok: false };
}

function equipPriority(eq: Record<string, unknown>): number {
  const q = QUALITY_ORDER[String(eq.quality)] ?? 9;
  const name = String(eq.name ?? '');
  let n = 9;
  for (let i = 0; i < NAME_ORDER.length; i++) {
    if (name.includes(NAME_ORDER[i])) { n = i; break; }
  }
  return q * 1_000_000 + n * 10_000 + (9 - Number(eq.equipStarLevel || 0)) * 100 + (30 - Number(eq.equipLevel || 0));
}

function pickBestGem(
  equipType: number,
  embedLv: number,
  bag: Record<number, number>,
  excludeIds: number[],
  fallbackToLowLv: boolean,
): number {
  const gemType = EQUIP_GEM_TYPE[equipType];
  if (!gemType) return 0;
  const levels = GEM_ID_MAP[gemType];
  const floors = fallbackToLowLv ? [embedLv, 1] : [embedLv];
  for (const minLv of floors) {
    for (let lv = GEM_MAX_LV; lv >= minLv; lv--) {
      const gid = levels[lv];
      if (excludeIds.includes(gid)) continue;
      if ((bag[gid] || 0) >= 1) return gid;
    }
  }
  return 0;
}

async function gemSlotOp(
  ctx: GemSynthCtx,
  eid: number,
  place: number,
  gemid: number,
): Promise<{ ok: boolean; authExpired?: boolean; data: Record<string, unknown> | null }> {
  for (let attempt = 0; attempt <= MAX_RETRY; attempt++) {
    const res = await ctx.cgi.callShark('nc', 'magicexchange?act=2010074', { ...baseData(ctx), eid, place, gemid });
    if (res.authExpired) {
      ctx.onAuthExpired(res.message);
      return { ok: false, authExpired: true, data: null };
    }
    const d = res.data && typeof res.data === 'object' ? (res.data as Record<string, unknown>) : null;
    if (d && Number(d.ecode) === ECODE_BUSY && attempt < MAX_RETRY) {
      await sleep(RETRY_DELAY_MS);
      continue;
    }
    return { ok: Boolean(d && Number(d.code) === 1), data: d };
  }
  return { ok: false, data: null };
}

export async function embedHeroGems(
  ctx: GemSynthCtx,
  heroIndex: number | null,
  fromPanel = false,
): Promise<{ ok: boolean; authExpired?: boolean; done: number; summary: string }> {
  const bagRes = await fetchGemBag(ctx);
  if (bagRes.authExpired) return { ok: false, authExpired: true, done: 0, summary: '授权已过期' };
  const bag = bagRes.bag;

  const eqRes = await ctx.cgi.callShark('nc', 'magicquery?act=2010039', heroIndex !== null ? { ...baseData(ctx), heroindex: heroIndex } : baseData(ctx));
  if (eqRes.authExpired) {
    ctx.onAuthExpired(eqRes.message);
    return { ok: false, authExpired: true, done: 0, summary: '授权已过期' };
  }
  const d = eqRes.data && typeof eqRes.data === 'object' ? (eqRes.data as Record<string, unknown>) : null;
  const equips = d && Number(d.code) === 1 && Array.isArray(d.equip)
    ? d.equip.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
    : [];

  const ignoreNames = String(ctx.farm.mpGemIgnoreEquipNames || '')
    .split(/[,，\s]+/).map((s) => s.trim()).filter(Boolean);
  const embedLv = Math.min(Math.max(Number(ctx.farm.mpGemEmbedLv) || 7, 1), GEM_MAX_LV);
  const fallback = fromPanel ? true : Boolean(ctx.farm.mpGemFallbackLowLv);

  const list = equips
    .filter((eq) => (heroIndex === null || Number(eq.heroIndex) === heroIndex))
    .filter((eq) => fromPanel || !ignoreNames.some((k) => String(eq.name || '').includes(k)))
    .sort((a, b) => equipPriority(a) - equipPriority(b));

  let done = 0;
  for (const eq of list) {
    const holes = Array.isArray(eq.gem) ? eq.gem.map(Number) : [0, 0, 0];
    for (let slot = 0; slot < holes.length; slot++) {
      if (holes[slot] !== 0) continue;
      let gid = pickBestGem(Number(eq.equipType), embedLv, bag, holes, false);
      if (!gid && fallback) gid = pickBestGem(Number(eq.equipType), 1, bag, holes, false);
      if (!gid) continue;

      const op = await gemSlotOp(ctx, Number(eq.equipIndex), slot + 1, gid);
      if (op.authExpired) return { ok: false, authExpired: true, done, summary: '授权已过期' };
      if (op.ok) {
        applyBag(op.data, bag);
        bag[gid] = Math.max((bag[gid] || 0) - 1, 0);
        holes[slot] = gid;
        done++;
        ctx.noteAction(`镶嵌${gemName(gid)}`);
        ctx.log('farm', `[宝石镶嵌] ${String(eq.name || eq.equipIndex)} 孔${slot + 1} 镶入 ${gemName(gid)}`);
      }
      await sleep(OP_GAP_MS);
    }
  }
  return { ok: true, done, summary: `逐孔镶嵌完成，共镶入 ${done} 颗` };
}

export async function ungemHeroEquips(
  ctx: GemSynthCtx,
  heroIndex: number | null,
  strictThreshold = false,
  fromPanel = true,
): Promise<{ ok: boolean; authExpired?: boolean; done: number; summary: string }> {
  const threshold = Math.min(Math.max(Number(ctx.farm.mpGemUngemThreshold) || 7, 1), GEM_MAX_LV);
  const eqRes = await ctx.cgi.callShark('nc', 'magicquery?act=2010039', heroIndex !== null ? { ...baseData(ctx), heroindex: heroIndex } : baseData(ctx));
  if (eqRes.authExpired) {
    ctx.onAuthExpired(eqRes.message);
    return { ok: false, authExpired: true, done: 0, summary: '授权已过期' };
  }
  const d = eqRes.data && typeof eqRes.data === 'object' ? (eqRes.data as Record<string, unknown>) : null;
  const equips = d && Number(d.code) === 1 && Array.isArray(d.equip)
    ? d.equip.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
    : [];

  const ignoreNames = String(ctx.farm.mpGemIgnoreEquipNames || '')
    .split(/[,，\s]+/).map((s) => s.trim()).filter(Boolean);
  const list = equips
    .filter((eq) => (heroIndex === null || Number(eq.heroIndex) === heroIndex))
    .filter((eq) => fromPanel || !ignoreNames.some((k) => String(eq.name || '').includes(k)))
    .sort((a, b) => equipPriority(a) - equipPriority(b));

  let done = 0;
  for (const eq of list) {
    const holes = Array.isArray(eq.gem) ? eq.gem.map(Number) : [0, 0, 0];
    for (let slot = 0; slot < holes.length; slot++) {
      const gid = holes[slot];
      if (gid === 0) continue;
      const info = GEM_ID_INFO[gid];
      if (!info) continue;
      if (strictThreshold && info.lv >= threshold) continue;

      const op = await gemSlotOp(ctx, Number(eq.equipIndex), slot + 1, 0);
      if (op.authExpired) return { ok: false, authExpired: true, done, summary: '授权已过期' };
      if (op.ok) {
        done++;
        ctx.noteAction(`卸下${gemName(gid)}`);
        ctx.log('farm', `[宝石卸载] ${String(eq.name || eq.equipIndex)} 孔${slot + 1} 卸下 ${gemName(gid)}`);
      }
      await sleep(OP_GAP_MS);
    }
  }
  return { ok: true, done, summary: `逐孔卸载完成，共卸下 ${done} 颗` };
}

export async function runGemSynthRound(
  ctx: GemSynthCtx,
  manual = false,
): Promise<{ ok: boolean; authExpired?: boolean; totalSynth: number; embedded: number; summary: string }> {
  const gapH = Math.min(Math.max(Number(ctx.farm.mpGemRoundGap) || 12, 1), 24);
  const prev = lastGemRoundAt.get(ctx.uId) ?? 0;
  if (!manual && prev > 0 && Date.now() - prev < gapH * 3600 * 1000) {
    return { ok: true, totalSynth: 0, embedded: 0, summary: `距上轮宝石合成未满 ${gapH} 小时，跳过` };
  }

  const chosenTypes = (ctx.farm.mpGemTypes?.length ? ctx.farm.mpGemTypes : [...GEM_TYPES])
    .filter((t): t is GemType => (GEM_TYPES as readonly string[]).includes(t));
  const targetLv = Math.min(Math.max(Number(ctx.farm.mpGemTargetLevel) || 8, 1), GEM_MAX_LV);
  if (targetLv <= 1 || chosenTypes.length === 0) {
    return { ok: true, totalSynth: 0, embedded: 0, summary: '未选择宝石类型或目标等级为 1，跳过合成' };
  }

  const bagRes = await fetchGemBag(ctx);
  if (bagRes.authExpired) return { ok: false, authExpired: true, totalSynth: 0, embedded: 0, summary: '授权已过期' };
  const bag = bagRes.bag;

  let totalSynth = 0;
  for (const type of chosenTypes) {
    for (let guard = 0; guard < 300; guard++) {
      let lv = 0;
      for (let i = 1; i < targetLv; i++) {
        if ((bag[GEM_ID_MAP[type][i]] || 0) >= GEM_SYNTH_COST) lv = i;
      }
      if (lv === 0) break;
      const sr = await synthOnce(ctx, GEM_ID_MAP[type][lv], bag);
      if (sr.authExpired) return { ok: false, authExpired: true, totalSynth, embedded: 0, summary: '授权已过期' };
      if (!sr.ok) break;
      totalSynth++;
      await sleep(SYNTH_GAP_MS);
    }
  }

  let embedded = 0;
  if (ctx.farm.mpGemEmbedOn) {
    const heroes = String(ctx.farm.mpGemPriorityHeroes || '')
      .split(/[,，\s]+/)
      .map((s) => parseInt(s.trim(), 10))
      .filter((n) => !Number.isNaN(n) && n > 0);
    for (const h of heroes) {
      const er = await embedHeroGems(ctx, h, false);
      if (er.authExpired) return { ok: false, authExpired: true, totalSynth, embedded, summary: '授权已过期' };
      embedded += er.done;
      await sleep(2000);
    }
  }

  lastGemRoundAt.set(ctx.uId, Date.now());
  return {
    ok: true,
    totalSynth,
    embedded,
    summary: `合成 ${totalSynth} 次（目标 ${targetLv} 级）${embedded > 0 ? `，自动镶嵌 ${embedded} 颗` : ''}`,
  };
}
