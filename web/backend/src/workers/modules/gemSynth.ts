/**
 * 宝石合成[佚名]@1.1.0，协议、调度与回放见 docs/shark-plugins/08.md。
 * 归属原生板块：2.0系统 · 农场 2.0 → 魔法池
 *
 * 精确协议：
 *   1. 查询宝石背包：{!nc}magicquery?act=2010058（读取 vt<gemId>，失败降级用合成接口 op=1, id=2807）
 *   2. 合成宝石：{!nc}magicexchange?act=2010072  data={ op: 1(单次)|2(一键), id }，ecode===-10000 重试 3 次
 *   3. 逐孔镶嵌/卸载：{!nc}magicexchange?act=2010074  data={ eid, place: slot+1, gemid(0=卸载) }
 *   4. 查询守卫装备：{!nc}magicquery?act=2010039  data={ heroindex }
 *   5. 原包保留未启用的守卫一键镶嵌：{!nc}magicexchange?act=2010076  data={ heroindex }
 *
 * 精确宝石 ID 映射表（严格取自字节码）：
 *   红玛瑙(1武器): 2786..2792, 8级2821, 9级2822
 *   绿翡翠(3戒指): 2793..2799, 8级2825, 9级2826
 *   蓝水晶(2护甲): 2800..2806, 8级2823, 9级2824
 *   虎眼石(4饰品): 2807..2813, 8级2827, 9级2828
 */
import type { FarmOptions } from '../../config.js';
import { AutomaticWorkSuspended, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import { withMagicEquipment } from './magicPoolGemVault.js';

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

export const EQUIP_GEM_TYPE: Readonly<Partial<Record<string, GemType>>> = {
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
interface SharkGemSession {
  initialized: boolean;
  startupRule?: Record<string, unknown>;
  nextAt: number;
}

const sharkGemSessions = new WeakMap<CgiClient, SharkGemSession>();

export function nextGemRoundAt(cgi: CgiClient) {
  return sharkGemSessions.get(cgi)?.nextAt ?? 0;
}

export function resetSharkGemSession(cgi: CgiClient) {
  sharkGemSessions.delete(cgi);
  gemPanels.delete(cgi);
}

const lastGemRoundAt = new Map<string, number>();

export interface GemSynthCtx {
  uId: string;
  qq: string;
  cgi: CgiClient;
  readGuardPlayerVersion?: () => string;
  farmNowSeconds?: () => number;
  farm: FarmOptions;
  log: (channel: 'farm' | 'ranch' | 'system', text: string) => void;
  noteAction: (label: string) => void;
  onAuthExpired: (reason: string) => void;
}

function baseData(ctx: GemSynthCtx): Record<string, string | number> {
  const u = String(ctx.qq || ctx.uId || '');
  return {
    uinY: u,
    uIdx: ctx.uId || u,
    farmTime: ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000),
    appid: '353',
    version: ctx.readGuardPlayerVersion?.() ?? '',
  };
}

async function gemRequest(ctx: GemSynthCtx, name: string, path: string, fields: Record<string, string | number | null>): Promise<CgiReply> {
  let reply: CgiReply = { ok: false, data: null, raw: '', message: '宝石请求无返回' };
  for (let attempt = 0; attempt <= MAX_RETRY; attempt++) {
    let failed = false;
    try {
      reply = await ctx.cgi.callShark('nc', path, fields);
      if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil) return reply;
      if (typeof reply.data === 'string') {
        try { reply = { ...reply, data: JSON.parse(reply.data) }; } catch { /* 原包保留非 JSON 文本 */ }
      }
      if (reply.data) return reply;
    } catch (error) {
      if (error instanceof AutomaticWorkSuspended) throw error;
      failed = true;
      reply = { ok: false, data: null, raw: '', message: error instanceof Error ? error.message : String(error) };
    }
    if (attempt < MAX_RETRY) {
      ctx.log('farm', `⚠️ [${name}] ${failed ? '请求异常' : '无返回'}, 5秒后重试(${attempt + 1}/${MAX_RETRY})`);
      await sleep(5000);
    } else {
      ctx.log('farm', `❌ [${name}] 重试${MAX_RETRY}次后仍${failed ? '异常: ' + reply.message : '无返回'}`);
    }
  }
  return reply;
}

type GemStock = Record<number, number | string | null>;

function incrementStock(bag: GemStock, id: number) {
  const count = bag[id] || 0;
  // The package adds to the stored value before a later snapshot can replace it.
  bag[id] = typeof count === 'string' ? count + '1' : count + 1;
}

function applyBag(res: Record<string, unknown> | null, bag: GemStock): boolean {
  if (!res) return false;
  let has = false;
  for (const [k, v] of Object.entries(res)) {
    if (k.startsWith('vt')) {
      const id = parseInt(k.slice(2), 10);
      if (GEM_ID_INFO[id]) {
        bag[id] = typeof v === 'string' || v === null ? v : Number(v);
        has = true;
      }
    }
  }
  return has;
}

export async function fetchGemBag(ctx: GemSynthCtx, bag: GemStock = gemPanel(ctx.cgi).bag): Promise<{
  ok: boolean;
  authExpired?: boolean;
  bag: GemStock;
  totalGems: number;
  query: CgiReply;
}> {
  const panel = gemPanel(ctx.cgi);
  const qRes = await gemRequest(ctx, '宝石数量查询', 'magicquery?act=2010058', baseData(ctx));
  if (qRes.authExpired) {
    ctx.onAuthExpired(qRes.message);
    return { ok: false, authExpired: true, bag, totalGems: 0, query: qRes };
  }
  const qData = qRes.data && typeof qRes.data === 'object' ? (qRes.data as Record<string, unknown>) : null;
  let ok = applyBag(qData, bag);
  if (ok) ctx.log('farm', '✅ 背包快照已同步(查询接口)');
  if (!ok && !qRes.banUntil && !qRes.freqCooldownUntil) {
    ctx.log('farm', 'ℹ️ 查询接口未取到数据, 降级用合成接口同步背包...');
    const sRes = await gemRequest(ctx, `宝石合成${gemName(GEM_ID_MAP['虎眼石'][1])}(op=1)`, 'magicexchange?act=2010072', {
      ...baseData(ctx),
      op: 1,
      id: GEM_ID_MAP['虎眼石'][1],
    });
    if (sRes.authExpired) {
      ctx.onAuthExpired(sRes.message);
      return { ok: false, authExpired: true, bag, totalGems: 0, query: qRes };
    }
    const sData = sRes.data && typeof sRes.data === 'object' ? (sRes.data as Record<string, unknown>) : null;
    ok = applyBag(sData, bag);
    if (ok) ctx.log('farm', '✅ 背包快照已同步(合成接口降级)');
  }
  if (bag !== panel.bag) Object.assign(panel.bag, bag);
  if (!ok) ctx.log('farm', '⚠️ 背包同步失败, 检查登录态');
  panel.lastSync = Date.now();
  panel.status = Object.keys(panel.bag).length ? 'done' : 'idle';
  const totalGems = Object.values(bag).reduce<number>((a, b) => a + Number(b || 0), 0);
  return { ok, bag, totalGems, query: qRes };
}

interface GemPanelState {
  bag: GemStock;
  equipGems: Record<number, number>;
  embedConfig: ReturnType<typeof parseGemEmbedConfig> | null;
  lastSync: number;
  totalSynth: number;
  roundSynth: number;
  status: 'idle' | 'running' | 'done' | 'error';
  targets: Partial<Record<GemType, number>>;
  jobs: Map<GemType, object>;
}

const gemPanels = new WeakMap<CgiClient, GemPanelState>();

function gemPanel(cgi: CgiClient) {
  let state = gemPanels.get(cgi);
  if (!state) {
    state = { targets: {}, jobs: new Map(), bag: {}, equipGems: {}, embedConfig: null, lastSync: 0, totalSynth: 0, roundSynth: 0, status: 'idle' };
    gemPanels.set(cgi, state);
  }
  return state;
}

export function cachedGemBag(cgi: CgiClient) {
  const { lastSync, bag } = gemPanel(cgi);
  if (!lastSync) return;
  return { ok: Object.keys(bag).length > 0, authExpired: false, bag: { ...bag },
    totalGems: Object.values(bag).reduce<number>((sum, count) => sum + Number(count || 0), 0) };
}

export function gemPanelTypes(cgi: CgiClient) {
  const state = gemPanel(cgi);
  return GEM_TYPES.map(type => ({ type, target: state.targets[type] ?? 8, running: state.jobs.has(type) }));
}

function parseGemEmbedConfig(rule: Record<string, unknown>) {
  const list = (value: unknown) => String(value || '').split(',').map(part => part.trim()).filter(Boolean);
  const level = (value: unknown) => Math.min(GEM_MAX_LV, Math.max(1, Number(value) || 7));
  return {
    embedOn: rule.embedOn !== false, embedLv: level(rule.embedLv), ungemThreshold: level(rule.ungemThreshold),
    ignoreNames: list(rule.ignoreNames), priorityHeroes: list(rule.priorityHeroes).map(s => parseInt(s, 10)).filter(Number.isFinite),
    fallbackToLowLv: rule.fallbackToLowLv === true,
  };
}

export function setGemEmbedConfig(cgi: CgiClient, rule: Record<string, unknown>) {
  gemPanel(cgi).embedConfig = parseGemEmbedConfig(rule);
  const session = sharkGemSessions.get(cgi);
  if (session && !session.initialized) session.startupRule = { ...rule };
}

export function gemPanelSnapshot(cgi: CgiClient) {
  const panel = gemPanel(cgi);
  return {
    synthCost: GEM_SYNTH_COST,
    types: gemPanelTypes(cgi).map(item => ({
      ...item, levels: Object.entries(GEM_ID_MAP[item.type]).map(([lv, id]) => ({
        lv: Number(lv), id, count: panel.bag[id] || 0,
      })),
    })),
    embedConfig: panel.embedConfig, equipGems: { ...panel.equipGems }, totalSynth: panel.totalSynth, roundSynth: panel.roundSynth,
    status: panel.status, lastSync: panel.lastSync,
  };
}

async function synthType(ctx: GemSynthCtx, bag: GemStock, type: GemType, target: number, job: object) {
  let count = 0;
  ctx.log('farm', `🔄 【${type}】自动合成启动, 目标: ${target}级`);
  while (gemPanels.get(ctx.cgi)?.jobs.get(type) === job) {
    let id = 0;
    for (let level = 1; level < target; level++) {
      const candidate = GEM_ID_MAP[type][level];
      if (Number(bag[candidate] || 0) >= GEM_SYNTH_COST) id = candidate;
    }
    if (!id) {
      ctx.log('farm', `🏁 【${type}】无可用材料(合成${count}次)`);
      return {count, authExpired:false};
    }
    const result = await synthOnce(ctx, id, bag);
    if (!result.ok) return { count, authExpired: result.authExpired };
    count++;
    await sleep(SYNTH_GAP_MS);
  }
  ctx.log('farm', `🛑 【${type}】已停止(合成${count}次)`);
  return { count, authExpired: false };
}

export function controlGemType(ctx: GemSynthCtx, name: unknown, target: unknown, stop: boolean,
  enqueue: (run: () => Promise<void>) => Promise<void>) {
  const type = GEM_TYPES.find(t => t === name);
  if (!type) return { ok: false, message: '无效的宝石类型' };
  const panel = gemPanel(ctx.cgi);
  if (stop) {
    if (panel.jobs.delete(type)) ctx.log('farm', `🛑 【${type}】已请求停止`);
    return { ok: true, message: type + '已请求停止' };
  }
  if (panel.jobs.has(type)) return { ok: false, message: '该类型已在合成中' };
  const parsed = parseInt(String(target), 10);
  const level = parsed > 0 ? Math.min(parsed, GEM_MAX_LV) : GEM_MAX_LV - 1;
  panel.targets[type] = level;
  if (level === 1) return { ok: true, message: '目标为 1 级，无需合成' };
  const job = {};
  panel.jobs.set(type, job);
  const active = () => gemPanels.get(ctx.cgi) === panel && panel.jobs.get(type) === job;
  void enqueue(async () => {
    if (!active()) return;
    panel.status = 'running';
    const result = await synthType(ctx, panel.bag, type, level, job);
    panel.roundSynth = result.count;
    panel.totalSynth += result.count;
    panel.status = 'done';
  }).catch(error => {
    if (active()) panel.status = 'error';
    ctx.log('farm', '[宝石合成] ' + String(error));
  }).finally(() => {
    if (active()) panel.jobs.delete(type);
  });
  return { ok: true, message: type + '自动合成已启动' };
}

export function gemSelectionError(ctx: GemSynthCtx, id: number) {
  const info = GEM_ID_INFO[id];
  if (!info) return '无效的宝石id';
  if (gemPanels.get(ctx.cgi)?.jobs.has(info.type)) return '该类型自动合成中，请先停止';
  if (info.lv >= GEM_MAX_LV) return '已是最高等级，无法合成';
}

export async function synthSelectedGem(ctx: GemSynthCtx, id: number, batch: boolean) {
  const error = gemSelectionError(ctx, id);
  if (error) return { ok: false, message: error, authExpired: false };
  if (!batch) {
    const result = await synthOnce(ctx, id, gemPanel(ctx.cgi).bag);
    return { ...result, message: result.authExpired ? '授权已过期' : result.ok ? '合成成功' : '合成失败' };
  }
  const panel = gemPanel(ctx.cgi);
  const reply = await gemRequest(ctx, `宝石合成${gemName(id)}(op=2)`, 'magicexchange?act=2010072', { ...baseData(ctx), op: 2, id });
  if (reply.authExpired) {
    ctx.onAuthExpired(reply.message);
    return { ok: false, authExpired: true, message: '授权已过期' };
  }
  const ok = (reply.data as Record<string, unknown> | null)?.code === 1;
  applyBag(reply.data as Record<string, unknown> | null, panel.bag);
  if (ok) ctx.noteAction('批量合成' + gemName(id));
  ctx.log('farm', ok ? `✅ 一键合成: ${gemName(id)}(服务器批量)`
    : `❌ 一键合成失败: ${gemName(id)} code=${reply.data ? (reply.data as Record<string,unknown>).code : '无返回'}`);
  return { ok, message: ok ? '批量合成成功' : '批量合成失败', authExpired: false };
}

async function synthOnce(ctx: GemSynthCtx, id: number, bag: GemStock): Promise<{ ok: boolean; authExpired?: boolean }> {
  for (let attempt = 0; attempt <= MAX_RETRY; attempt++) {
    const res = await gemRequest(ctx, `宝石合成${gemName(id)}(op=1)`, 'magicexchange?act=2010072', { ...baseData(ctx), op: 1, id });
    if (res.authExpired) {
      ctx.onAuthExpired(res.message);
      return { ok: false, authExpired: true };
    }
    const d = res.data ? res.data as Record<string, unknown> : null;
    if (d && d.code === 1) {
      const info = GEM_ID_INFO[id];
      const targetKey = String(d.targetid ?? GEM_ID_MAP[info.type][Math.min(info.lv + 1, GEM_MAX_LV)]);
      const knownTarget = Object.hasOwn(GEM_ID_INFO, targetKey);
      const targetName = knownTarget ? gemName(Number(targetKey)) : `物品${targetKey}`;
      bag[id] = Math.max(Number(bag[id] || 0) - GEM_SYNTH_COST, 0);
      if (knownTarget) incrementStock(bag, Number(targetKey));
      applyBag(d, bag);
      ctx.noteAction(`合成${targetName}`);
      ctx.log('farm', `✅ 合成: ${gemName(id)} x${GEM_SYNTH_COST} → ${targetName}`);
      return { ok: true };
    }
    applyBag(d, bag);
    if (d && d.ecode === ECODE_BUSY && attempt < MAX_RETRY) {
      ctx.log('farm', `⚠️ 系统繁忙(ecode=${ECODE_BUSY}), ${RETRY_DELAY_MS / 1000}秒后重试(${attempt + 1}/${MAX_RETRY})`);
      await sleep(RETRY_DELAY_MS);
      continue;
    }
    ctx.log('farm', `❌ 合成失败: ${gemName(id)} code=${d ? d.code : '无返回'} ecode=${d?.ecode === undefined ? '-' : d.ecode} ${d?.direction || ''}`);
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
  equipType: unknown,
  embedLv: number,
  bag: GemStock,
  excludeIds: number[],
  fallbackToLowLv: boolean,
): number {
  const slot = String(equipType);
  const gemType = Object.hasOwn(EQUIP_GEM_TYPE, slot) ? EQUIP_GEM_TYPE[slot] : undefined;
  if (!gemType) return 0;
  const levels = GEM_ID_MAP[gemType];
  const floors = fallbackToLowLv ? [embedLv, 1] : [embedLv];
  for (const minLv of floors) {
    for (let lv = GEM_MAX_LV; lv >= minLv; lv--) {
      const gid = levels[lv];
      if (excludeIds.includes(gid)) continue;
      if (Number(bag[gid] || 0) >= 1) return gid;
    }
  }
  return 0;
}

async function gemSlotOp(
  ctx: GemSynthCtx,
  eid: string | number,
  place: number,
  gemid: number,
): Promise<{ ok: boolean; authExpired?: boolean; data: Record<string, unknown> | null }> {
  for (let attempt = 0; attempt <= MAX_RETRY; attempt++) {
    const res = await gemRequest(ctx, `宝石操作 eid=${eid} place=${place} gemid=${gemid}`, 'magicexchange?act=2010074', { ...baseData(ctx), eid, place, gemid });
    if (res.authExpired) {
      ctx.onAuthExpired(res.message);
      return { ok: false, authExpired: true, data: null };
    }
    const d = res.data && typeof res.data === 'object' ? (res.data as Record<string, unknown>) : null;
    if (d && d.ecode === ECODE_BUSY && attempt < MAX_RETRY) {
      ctx.log('farm', `⚠️ 系统繁忙, ${RETRY_DELAY_MS / 1000}秒后重试(${attempt + 1}/${MAX_RETRY}) eid=${eid} place=${place}`);
      await sleep(RETRY_DELAY_MS);
      continue;
    }
    return { ok: Boolean(d && d.code === 1), data: d };
  }
  return { ok: false, data: null };
}

function countEquippedGems(equips: Record<string, unknown>[]) {
  return equips.reduce((sum, eq) => sum + (Array.isArray(eq.gem) ? eq.gem.filter(id => Object.hasOwn(GEM_ID_INFO, id)).length : 0), 0);
}

function logGemSlotFailure(ctx: GemSynthCtx, equip: Record<string, unknown>, place: number,
  operation: '镶入' | '卸载', reply: Record<string, unknown> | null) {
  ctx.log('farm', `⚠️ ${equip.name}(eid=${equip.equipIndex}) 孔${place} ${operation}失败(ecode=${reply ? reply.ecode : '-'} ${reply?.direction || ''})`);
}

function updateGemSlots(holes: number[], reply: Record<string, unknown> | null, slot: number, fallback: number) {
  const attr = reply?.equipAttr as { gem?: unknown } | undefined;
  if (Array.isArray(attr?.gem)) {
    for (const [index, gem] of attr.gem.entries()) holes[index] = gem;
    return attr.gem.slice();
  }
  holes[slot] = fallback;
  return holes.slice();
}

export function embedHeroGems(
  ctx: GemSynthCtx,
  heroIndex: number | null,
  fromPanel = false,
): Promise<{ ok: boolean; authExpired?: boolean; done: number; summary: string }> {
  return withMagicEquipment(ctx.cgi, () => embedHeroGemsUnlocked(ctx, heroIndex, fromPanel));
}

async function embedHeroGemsUnlocked(
  ctx: GemSynthCtx,
  heroIndex: number | null,
  fromPanel = false,
): Promise<{ ok: boolean; authExpired?: boolean; done: number; summary: string }> {
  const panel = gemPanel(ctx.cgi);
  const bagRes = fromPanel ? { bag: panel.bag, authExpired: false } : await fetchGemBag(ctx);
  if (bagRes.authExpired) return { ok: false, authExpired: true, done: 0, summary: '授权已过期' };
  const ignoreNames = String(ctx.farm.mpGemIgnoreEquipNames || '')
    .split(/[,，\s]+/).map(s => s.trim()).filter(Boolean);
  return embedFromBag(ctx, heroIndex, fromPanel, bagRes.bag, ignoreNames);
}

async function embedFromBag(ctx: GemSynthCtx, heroIndex: number | null, fromPanel: boolean,
  bag: GemStock, ignoreNames: string[], config?: GemPanelState['embedConfig']) {
  const panel = gemPanel(ctx.cgi);
  const eqRes = await gemRequest(ctx, '装备查询' + (heroIndex == null ? '' : `(守卫${heroIndex})`), 'magicquery?act=2010039', { ...baseData(ctx), heroindex: heroIndex });
  if (eqRes.authExpired) {
    ctx.onAuthExpired(eqRes.message);
    return { ok: false, authExpired: true, done: 0, summary: '授权已过期' };
  }
  const d = eqRes.data && typeof eqRes.data === 'object' ? (eqRes.data as Record<string, unknown>) : null;
  if (d?.code !== 1 || !Array.isArray(d.equip)) return { ok: false, done: 0, summary: '装备状态获取失败' };
  const equips = d.equip.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'));

  const embedLv = config?.embedLv ?? Math.min(Math.max(Number(ctx.farm.mpGemEmbedLv) || 7, 1), GEM_MAX_LV);
  // runMain fixes the hero list and minimum level for the pass. embedHero reads
  // the fallback and ignore rules after that hero's equipment query returns.
  const currentConfig = config && panel.embedConfig;
  const ignored = currentConfig?.ignoreNames ?? ignoreNames;
  const fallback = fromPanel || (currentConfig?.fallbackToLowLv ?? Boolean(ctx.farm.mpGemFallbackLowLv));

  const list = equips
    .filter((eq) => (heroIndex === null || Number(eq.heroIndex) === heroIndex))
    .filter((eq) => fromPanel || !ignored.some((k) => String(eq.name || '').includes(k)))
    .sort((a, b) => equipPriority(a) - equipPriority(b));

  let done = 0;
  for (const eq of list) {
    const holes = Array.isArray(eq.gem) ? eq.gem.slice() : [0, 0, 0];
    for (let slot = 0; slot < holes.length; slot++) {
      if (holes[slot] !== 0) continue;
      const gid = pickBestGem(eq.equipType, fromPanel ? 1 : embedLv, bag, holes, fallback);
      if (!gid) continue;

      if (!fromPanel && GEM_ID_INFO[gid].lv < embedLv) ctx.log('farm', `[宝石镶嵌] ${eq.name} 的 ${embedLv} 级以上宝石耗尽，降级镶入 ${gemName(gid)}`);
      const op = await gemSlotOp(ctx, typeof eq.equipIndex === 'string' ? eq.equipIndex : Number(eq.equipIndex), slot + 1, gid);
      if (op.authExpired) return { ok: false, authExpired: true, done, summary: '授权已过期' };
      if (op.ok) {
        applyBag(op.data, bag);
        bag[gid] = Math.max(Number(bag[gid] || 0) - 1, 0);
        eq.gem = updateGemSlots(holes, op.data, slot, gid);
        done++;
        ctx.noteAction(`镶嵌${gemName(gid)}`);
        ctx.log('farm', `[宝石镶嵌] ${String(eq.name || eq.equipIndex)} 孔${slot + 1} 镶入 ${gemName(gid)}`);
      } else {
        logGemSlotFailure(ctx, eq, slot + 1, '镶入', op.data);
      }
      await sleep(OP_GAP_MS);
    }
  }
  if (done > 0) {
    const verify = await gemRequest(ctx, '装备刷新' + (heroIndex == null ? '' : `(守卫${heroIndex})`), 'magicquery?act=2010039', { ...baseData(ctx), heroindex: heroIndex });
    if (verify.authExpired) {
      ctx.onAuthExpired(verify.message);
      return { ok: false, authExpired: true, done, summary: '授权已过期' };
    }
    const vd = verify.data && typeof verify.data === 'object' ? (verify.data as Record<string, unknown>) : null;
    if (vd?.code === 1 && Array.isArray(vd.equip) && heroIndex !== null) {
      const refreshed = vd.equip.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'));
      panel.equipGems[heroIndex] = countEquippedGems(refreshed);
    }
  } else if (list.length && heroIndex !== null) {
    panel.equipGems[heroIndex] = countEquippedGems(equips);
  }
  return { ok: true, done, summary: `逐孔镶嵌完成，共镶入 ${done} 颗` };
}

export function ungemHeroEquips(
  ctx: GemSynthCtx,
  heroIndex: number | null,
  strictThreshold = false,
  fromPanel = true,
): Promise<{ ok: boolean; authExpired?: boolean; done: number; summary: string }> {
  return withMagicEquipment(ctx.cgi, () => ungemHeroEquipsUnlocked(ctx, heroIndex, strictThreshold, fromPanel));
}

async function ungemHeroEquipsUnlocked(
  ctx: GemSynthCtx,
  heroIndex: number | null,
  strictThreshold = false,
  fromPanel = true,
): Promise<{ ok: boolean; authExpired?: boolean; done: number; summary: string }> {
  const panel = gemPanel(ctx.cgi);
  const threshold = panel.embedConfig?.ungemThreshold ?? Math.min(Math.max(Number(ctx.farm.mpGemUngemThreshold) || 7, 1), GEM_MAX_LV);
  const eqRes = await gemRequest(ctx, '装备查询' + (heroIndex == null ? '' : `(守卫${heroIndex})`), 'magicquery?act=2010039', { ...baseData(ctx), heroindex: heroIndex });
  if (eqRes.authExpired) {
    ctx.onAuthExpired(eqRes.message);
    return { ok: false, authExpired: true, done: 0, summary: '授权已过期' };
  }
  const d = eqRes.data && typeof eqRes.data === 'object' ? (eqRes.data as Record<string, unknown>) : null;
  if (d?.code !== 1 || !Array.isArray(d.equip)) return { ok: false, done: 0, summary: '装备状态获取失败' };
  const equips = d.equip.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'));

  const ignoreNames = panel.embedConfig?.ignoreNames ?? String(ctx.farm.mpGemIgnoreEquipNames || '')
    .split(/[,，\s]+/).map((s) => s.trim()).filter(Boolean);
  const list = equips
    .filter((eq) => (heroIndex === null || Number(eq.heroIndex) === heroIndex))
    .filter((eq) => fromPanel || !ignoreNames.some((k) => String(eq.name || '').includes(k)))
    .sort((a, b) => equipPriority(a) - equipPriority(b));

  let done = 0;
  for (const eq of list) {
    const holes = Array.isArray(eq.gem) ? eq.gem.slice() : [0, 0, 0];
    for (let slot = 0; slot < holes.length; slot++) {
      const gid = holes[slot];
      if (!Object.hasOwn(GEM_ID_INFO, gid)) continue;
      const info = GEM_ID_INFO[gid];
      if (strictThreshold && info.lv >= threshold) continue;

      const op = await gemSlotOp(ctx, typeof eq.equipIndex === 'string' ? eq.equipIndex : Number(eq.equipIndex), slot + 1, 0);
      if (op.authExpired) return { ok: false, authExpired: true, done, summary: '授权已过期' };
      if (op.ok) {
        applyBag(op.data, panel.bag);
        incrementStock(panel.bag, gid);
        eq.gem = updateGemSlots(holes, op.data, slot, 0);
        done++;
        ctx.noteAction(`卸下${gemName(gid)}`);
        ctx.log('farm', `[宝石卸载] ${String(eq.name || eq.equipIndex)} 孔${slot + 1} 卸下 ${gemName(gid)}`);
      } else {
        logGemSlotFailure(ctx, eq, slot + 1, '卸载', op.data);
      }
      await sleep(OP_GAP_MS);
    }
  }
  if (done > 0) {
    const verify = await gemRequest(ctx, '装备刷新' + (heroIndex == null ? '' : `(守卫${heroIndex})`), 'magicquery?act=2010039', { ...baseData(ctx), heroindex: heroIndex });
    if (verify.authExpired) {
      ctx.onAuthExpired(verify.message);
      return { ok: false, authExpired: true, done, summary: '授权已过期' };
    }
    const vd = verify.data && typeof verify.data === 'object' ? (verify.data as Record<string, unknown>) : null;
    if (vd?.code === 1 && Array.isArray(vd.equip) && heroIndex !== null) {
      const refreshed = vd.equip.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'));
      panel.equipGems[heroIndex] = countEquippedGems(refreshed);
    }
  } else if (list.length && heroIndex !== null) {
    panel.equipGems[heroIndex] = countEquippedGems(equips);
  }
  return { ok: true, done, summary: `逐孔卸载完成，共卸下 ${done} 颗` };
}

export async function runGemSynthRound(
  ctx: GemSynthCtx, manual = false, source: 'native' | 'shark' = 'native',
) {
  const panel = gemPanel(ctx.cgi);
  try {
    return await runGemRound(ctx, manual, source);
  } catch (error) {
    if (source !== 'shark' || error instanceof AutomaticWorkSuspended) throw error;
    const session = sharkGemSessions.get(ctx.cgi);
    if (session && gemPanels.get(ctx.cgi) === panel) {
      panel.status = 'error';
      session.initialized = false;
      session.nextAt = Date.now() + 600_000;
    }
    return { ok: false, authExpired: false, totalSynth: 0, embedded: 0, summary: '宝石流程出错，600 秒后重新同步：' + String(error) };
  }
}

async function runGemRound(
  ctx: GemSynthCtx,
  manual = false,
  source: 'native' | 'shark' = 'native',
): Promise<{ ok: boolean; authExpired?: boolean; totalSynth: number; embedded: number; summary: string }> {

  let session = source === 'shark' ? sharkGemSessions.get(ctx.cgi) : undefined;
  if (source === 'shark' && !session) {
    session = { initialized: false, nextAt: 0 };
    sharkGemSessions.set(ctx.cgi, session);
  }
  const panel = gemPanel(ctx.cgi);
  const bag = panel.bag;
  if (session && !manual && Date.now() < session.nextAt) {
    return { ok: true, totalSynth: 0, embedded: 0, summary: '等待下一轮宝石合成' };
  }
  let savedDuringSync: Record<string, unknown> | undefined;
  if (session && !session.initialized) {
    delete session.startupRule;
    const snapshot = await fetchGemBag(ctx, bag);
    if (snapshot.authExpired) return { ok: false, authExpired: true, totalSynth: 0, embedded: 0, summary: '授权已过期' };
    savedDuringSync = session.startupRule;
    delete session.startupRule;
    session.initialized = true;
  }
  const currentRule = (key: string, farmKey: keyof FarmOptions) => savedDuringSync && Object.hasOwn(savedDuringSync, key)
    ? savedDuringSync[key] : ctx.farm[farmKey];
  const hours = Number(currentRule('roundGap', 'mpGemRoundGap'));
  const gapH = hours > 0 ? Math.min(hours, 24) : 12;
  const prev = lastGemRoundAt.get(ctx.uId) ?? 0;
  if (!session && !manual && prev && Date.now() < prev + gapH * 3600 * 1000) {
    return { ok: true, totalSynth: 0, embedded: 0, summary: '等待下一轮宝石合成' };
  }

  const savedTypes = currentRule('gemTypes', 'mpGemTypes');
  const selected = new Set<GemType>();
  for (const name of Array.isArray(savedTypes) ? savedTypes : []) {
    const trimmed = String(name).trim();
    const type = GEM_TYPES.find(t => t === trimmed);
    if (type) selected.add(type);
    else ctx.log('farm', `⚠️ 选中的宝石类型[${name}]无法识别, 已跳过`);
  }
  const chosenTypes = [...selected];
  const level = Number.parseInt(String(currentRule('gemTargetLv', 'mpGemTargetLevel')), 10);
  const targetLv = Number.isNaN(level) || level < 1 ? GEM_MAX_LV - 1 : Math.min(level, GEM_MAX_LV);
  if (session && !panel.embedConfig) {
    setGemEmbedConfig(ctx.cgi, {
      embedOn: ctx.farm.mpGemEmbedOn, embedLv: ctx.farm.mpGemEmbedLv, ungemThreshold: ctx.farm.mpGemUngemThreshold,
      ignoreNames: ctx.farm.mpGemIgnoreEquipNames, priorityHeroes: ctx.farm.mpGemPriorityHeroes, fallbackToLowLv: ctx.farm.mpGemFallbackLowLv,
    });
  }
  if (!session && chosenTypes.length > 0) {
    const snapshot = await fetchGemBag(ctx, bag);
    if (snapshot.authExpired) return { ok: false, authExpired: true, totalSynth: 0, embedded: 0, summary: '授权已过期' };
  }
  if (chosenTypes.length === 0) {
    if (session) session.nextAt = Date.now() + gapH * 3600 * 1000;
    return { ok: true, totalSynth: 0, embedded: 0, summary: '未选择宝石类型，跳过合成' };
  }

  panel.status = 'running';
  let totalSynth = 0;
  for (const type of chosenTypes) {
    if (panel.jobs.has(type)) continue;
    if (targetLv <= 1) {
      ctx.log('farm', `⏭️ 【${type}】目标1级, 不合成`);
      continue;
    }
    const job = {};
    panel.jobs.set(type, job);
    try {
      const result = await synthType(ctx, bag, type, targetLv, job);
      totalSynth += result.count;
      if (result.authExpired) {
        panel.status = 'error';
        return { ok: false, authExpired: true, totalSynth, embedded: 0, summary: '授权已过期' };
      }
    } finally {
      if (panel.jobs.get(type) === job) panel.jobs.delete(type);
    }
  }

  panel.totalSynth += totalSynth;
  panel.roundSynth = totalSynth;
  panel.status = 'done';
  let embedded = 0;
  const config = session ? panel.embedConfig : null;
  if (config?.embedOn ?? ctx.farm.mpGemEmbedOn) {
    const separator = /[,，\s]+/;
    const heroes = config?.priorityHeroes ?? String(ctx.farm.mpGemPriorityHeroes || '')
      .split(separator)
      .map((s) => parseInt(s.trim(), 10))
      .filter((n) => n > 0);
    const ignoreNames = config?.ignoreNames ?? String(ctx.farm.mpGemIgnoreEquipNames || '').split(separator).map(s => s.trim()).filter(Boolean);
    if (source === 'shark' && heroes.length) {
      const snapshot = await fetchGemBag(ctx, bag);
      if (snapshot.authExpired) return { ok: false, authExpired: true, totalSynth, embedded, summary: '授权已过期' };
    }
    for (const h of heroes) {
      const er = await withMagicEquipment(ctx.cgi, () => (
        source === 'shark' ? embedFromBag(ctx, h, false, bag, ignoreNames, config) : embedHeroGemsUnlocked(ctx, h, false)
      ));
      if (er.authExpired) return { ok: false, authExpired: true, totalSynth, embedded, summary: '授权已过期' };
      embedded += er.done;
      await sleep(2000);
    }
  }

  if (session) session.nextAt = Date.now() + gapH * 3600 * 1000;
  else lastGemRoundAt.set(ctx.uId, Date.now());
  return {
    ok: true,
    totalSynth,
    embedded,
    summary: `合成 ${totalSynth} 次（目标 ${targetLv} 级）${embedded > 0 ? `，自动镶嵌 ${embedded} 颗` : ''}`,
  };
}
