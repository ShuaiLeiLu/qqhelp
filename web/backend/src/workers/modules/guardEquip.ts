/**
 * [REA 04/25] 守卫装备管理[佚名]@1.0.0 — 1:1 忠实还原自 QuickJS 字节码
 * 归属原生板块：2.0系统 · 农场 2.0 → 魔法池
 *
 * 精确协议：
 *   1. 查询守卫：{!nc}magicquery  data={ act: '2010058', from: 1, appid: 353, version: '1' } -> res.hero
 *   2. 查询装备：{!nc}magicquery  data={ act: '2010039', version: '1' } -> res.equip
 *      限频 ecode === -9982 时等待 attempt*5s 重试（最多 3 次）
 *   3. 穿戴/卸下：{!nc}magicexchange  data={ act: '2010040', heroindex, op: 1(卸下)|2(穿戴), equipindex, type: equipType, version: '1' }
 *
 * 精确常量：
 *   SLOT_NAMES = { 1:'武器', 2:'护甲', 3:'戒指', 4:'饰品' }
 *   QUALITY_NAMES = { 1:'普通', 2:'精良', 3:'史诗' }
 *   UNEQUIP_OP = 1, EQUIP_OP = 2, BATCH_DELAY = 2s, MAX_RETRY = 3, RETRY_DELAY = 2s
 */
import type { FarmOptions } from '../../config.js';
import type { CgiClient, CgiReply } from '../../qq/cgi.js';

export const GUARD_SLOT_NAMES: Record<number, string> = { 1: '武器', 2: '护甲', 3: '戒指', 4: '饰品' };
export const GUARD_QUALITY_NAMES: Record<number, string> = { 1: '普通', 2: '精良', 3: '史诗' };
const QUALITY_NAME_TO_ID: Record<string, number> = { 普通: 1, 精良: 2, 史诗: 3 };

const UNEQUIP_OP = 1;
const EQUIP_OP = 2;
const BATCH_DELAY_MS = 2000;
const MAX_RETRY = 3;
const RETRY_DELAY_MS = 2000;

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));

export interface GuardEquipCtx {
  uId: string;
  cgi: CgiClient;
  farm: FarmOptions;
  log: (channel: 'farm' | 'ranch' | 'system', text: string) => void;
  noteAction: (label: string) => void;
  onAuthExpired: (reason: string) => void;
}

export interface GuardEquipObj {
  equipIndex: number;
  equipId: number;
  heroIndex: number;
  name: string;
  type: number;
  typeName: string;
  quality: number;
  qualityName: string;
  lv: number;
  star: number;
  maxStar: number;
  juling: number;
  gems: number[];
}

export interface GuardHeroObj {
  heroIndex: number;
  heroId: number;
  name: string;
  level: number;
}

export interface GuardEquipSyncResult {
  ok: boolean;
  authExpired?: boolean;
  heroes: GuardHeroObj[];
  equips: GuardEquipObj[];
  wornCount: number;
  freeCount: number;
  summary: string;
}

function parseMagicRes(res: CgiReply): { ok: boolean; code: number | null; ecode: number | null; msg: string; raw: Record<string, unknown> | null } {
  const d = res.data && typeof res.data === 'object' ? (res.data as Record<string, unknown>) : null;
  if (!d) return { ok: false, code: null, ecode: null, msg: res.message || '无返回', raw: null };
  const code = d.code !== undefined ? Number(d.code) : null;
  const ecode = d.ecode !== undefined ? Number(d.ecode) : null;
  const ok = (ecode !== null && ecode === 0) || (ecode === null && code === 1);
  const msg = String(d.msg ?? d.err ?? d.error ?? d.direction ?? '');
  return { ok, code, ecode, msg, raw: d };
}

export function parseGuardExcludeQualities(raw: string[] | undefined): number[] {
  if (!Array.isArray(raw)) return [];
  const out: number[] = [];
  for (const s of raw) {
    const n = QUALITY_NAME_TO_ID[String(s).trim()] ?? Number(s);
    if (Number.isFinite(n) && n >= 1 && n <= 3 && !out.includes(n)) out.push(n);
  }
  return out;
}

async function fetchMagicWithRetry(
  ctx: GuardEquipCtx,
  tag: string,
  data: Record<string, string | number>,
): Promise<{ authExpired?: boolean; raw: Record<string, unknown> | null }> {
  for (let attempt = 1; attempt <= 3; attempt++) {
    const res = await ctx.cgi.callShark('nc', 'magicquery', data);
    if (res.authExpired) {
      ctx.onAuthExpired(res.message);
      return { authExpired: true, raw: null };
    }
    const p = parseMagicRes(res);
    if (p.ok) return { raw: p.raw };
    if (p.ecode === -9982) {
      const waitSec = attempt * 5;
      ctx.log('farm', `[守卫装备] ${tag}被限频(-9982)，${waitSec}s 后重试(${attempt}/3)`);
      await sleep(waitSec * 1000);
      continue;
    }
    ctx.log('farm', `[守卫装备] ${tag}异常 code=${p.code} ecode=${p.ecode} ${p.msg}`);
    return { raw: p.raw };
  }
  return { raw: null };
}

export async function syncGuardEquips(ctx: GuardEquipCtx): Promise<GuardEquipSyncResult> {
  const [hRes, eRes] = await Promise.all([
    fetchMagicWithRetry(ctx, '守卫数据', { act: '2010058', from: 1, appid: 353, version: '1' }),
    fetchMagicWithRetry(ctx, '装备数据', { act: '2010039', version: '1' }),
  ]);
  if (hRes.authExpired || eRes.authExpired) {
    return { ok: false, authExpired: true, heroes: [], equips: [], wornCount: 0, freeCount: 0, summary: '账号授权已过期' };
  }

  const rawHeroes = Array.isArray(hRes.raw?.hero)
    ? hRes.raw!.hero.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
    : [];
  const rawEquips = Array.isArray(eRes.raw?.equip)
    ? eRes.raw!.equip.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
    : [];

  const heroes: GuardHeroObj[] = rawHeroes.map((h) => {
    const idx = Number(h.heroIndex ?? 0);
    const hid = Number(h.heroId ?? h.heroConfigId ?? h.type ?? 0);
    return {
      heroIndex: idx,
      heroId: hid,
      name: String(h.nickName || `守卫${idx}`),
      level: Number(h.heroLevel ?? 0),
    };
  });

  const equips: GuardEquipObj[] = rawEquips.map((e) => {
    const q = Number(e.quality ?? 0);
    const t = Number(e.equipType ?? 0);
    return {
      equipIndex: Number(e.equipIndex ?? 0),
      equipId: Number(e.equipId ?? 0),
      heroIndex: Number(e.heroIndex ?? 0),
      name: String(e.name ?? `装备#${e.equipIndex}`),
      type: t,
      typeName: GUARD_SLOT_NAMES[t] || `部位${t}`,
      quality: q,
      qualityName: GUARD_QUALITY_NAMES[q] || `品质${q}`,
      lv: Number(e.equipLevel ?? 0),
      star: Number(e.equipStarLevel ?? 0),
      maxStar: Number(e.equipMaxStarLevel ?? 0),
      juling: Number(e.julingLevel ?? 0),
      gems: Array.isArray(e.gem) ? e.gem.map(Number) : [],
    };
  });

  const wornCount = equips.filter((e) => e.heroIndex > 0).length;
  const freeCount = equips.length - wornCount;
  const summary = `同步守卫 ${heroes.length} 名，装备 ${equips.length} 件（已穿戴 ${wornCount} / 空闲 ${freeCount}）`;
  ctx.log('farm', `[守卫装备] ${summary}`);
  return { ok: true, heroes, equips, wornCount, freeCount, summary };
}

async function exchangeGuardEquip(
  ctx: GuardEquipCtx,
  equipIndex: number,
  heroIndex: number,
  op: number,
  equipType: number,
): Promise<{ ok: boolean; authExpired?: boolean; message: string }> {
  const res = await ctx.cgi.callShark('nc', 'magicexchange', {
    act: '2010040',
    heroindex: heroIndex,
    op,
    equipindex: equipIndex,
    type: equipType,
    version: '1',
  });
  if (res.authExpired) {
    ctx.onAuthExpired(res.message);
    return { ok: false, authExpired: true, message: '授权已过期' };
  }
  const p = parseMagicRes(res);
  return { ok: p.ok, message: p.ok ? '成功' : `code=${p.code} ecode=${p.ecode} ${p.msg}` };
}

export async function unequipGuardOne(
  ctx: GuardEquipCtx,
  equipIndex: number,
  heroIndex: number,
): Promise<{ ok: boolean; authExpired?: boolean; message: string }> {
  const sync = await syncGuardEquips(ctx);
  if (sync.authExpired) return { ok: false, authExpired: true, message: '授权已过期' };
  const target = sync.equips.find((x) => x.equipIndex === equipIndex);
  if (!target) return { ok: false, message: `装备 ${equipIndex} 不存在` };
  if (target.heroIndex !== heroIndex) return { ok: false, message: `装备 ${equipIndex} 当前不在守卫 ${heroIndex} 身上` };

  for (let attempt = 1; attempt <= MAX_RETRY; attempt++) {
    if (attempt > 1) await sleep(RETRY_DELAY_MS);
    const ex = await exchangeGuardEquip(ctx, equipIndex, heroIndex, UNEQUIP_OP, target.type);
    if (ex.authExpired) return ex;
    if (!ex.ok) {
      if (attempt === MAX_RETRY) return { ok: false, message: `卸下失败: ${ex.message}` };
      continue;
    }
    await sleep(500);
    const verify = await syncGuardEquips(ctx);
    const still = verify.equips.find((x) => x.equipIndex === equipIndex);
    if (!still || still.heroIndex !== heroIndex) {
      ctx.noteAction(`卸下守卫装备#${equipIndex}`);
      return { ok: true, message: `已卸下 ${target.name} [idx:${equipIndex}]` };
    }
    return { ok: false, message: `卸下未生效（仍在守卫 ${heroIndex} 身上）` };
  }
  return { ok: false, message: '卸下重试耗尽' };
}

export async function equipGuardOne(
  ctx: GuardEquipCtx,
  equipIndex: number,
  heroIndex: number,
): Promise<{ ok: boolean; authExpired?: boolean; message: string }> {
  const sync = await syncGuardEquips(ctx);
  if (sync.authExpired) return { ok: false, authExpired: true, message: '授权已过期' };
  const target = sync.equips.find((x) => x.equipIndex === equipIndex);
  if (!target) return { ok: false, message: `装备 ${equipIndex} 不存在` };
  if (target.heroIndex === heroIndex) return { ok: true, message: '该装备已在此守卫身上' };
  if (target.heroIndex > 0) return { ok: false, message: `装备当前在守卫 ${target.heroIndex} 身上，请先卸下` };
  const excludeQ = parseGuardExcludeQualities(ctx.farm.mpGuardEquipExcludeQualities);
  if (excludeQ.includes(target.quality)) {
    return { ok: false, message: `装备品质(${target.qualityName})已被规则排除` };
  }
  const ex = await exchangeGuardEquip(ctx, equipIndex, heroIndex, EQUIP_OP, target.type);
  if (ex.authExpired) return ex;
  if (!ex.ok) return { ok: false, message: `穿戴失败: ${ex.message}` };
  ctx.noteAction(`穿戴守卫装备#${equipIndex}`);
  return { ok: true, message: `已穿戴 ${target.name} [idx:${equipIndex}] → 守卫${heroIndex}` };
}

export async function unequipGuardBatch(
  ctx: GuardEquipCtx,
  heroIndexes: number[] | null = null,
): Promise<{ ok: boolean; authExpired?: boolean; done: number; summary: string }> {
  const targetSet = heroIndexes ? new Set(heroIndexes) : null;
  const isTarget = (hIdx: number) => (targetSet ? targetSet.has(hIdx) : hIdx > 0);
  const skipSet = new Set<number>();
  const failed: number[] = [];
  let done = 0;
  let lastIdx = -1;
  let sameCount = 0;

  for (let iter = 0; iter < 120; iter++) {
    const sync = await syncGuardEquips(ctx);
    if (sync.authExpired) return { ok: false, authExpired: true, done, summary: '授权已过期' };
    const worn = sync.equips.filter((e) => isTarget(e.heroIndex) && !skipSet.has(e.equipIndex));
    if (!worn.length) break;

    const e = worn[0];
    const ex = await exchangeGuardEquip(ctx, e.equipIndex, e.heroIndex, UNEQUIP_OP, e.type);
    if (ex.authExpired) return { ok: false, authExpired: true, done, summary: '授权已过期' };
    if (!ex.ok) {
      failed.push(e.equipIndex);
      skipSet.add(e.equipIndex);
      ctx.log('farm', `[守卫装备] 卸下失败 [idx:${e.equipIndex}]: ${ex.message}`);
      await sleep(BATCH_DELAY_MS);
      continue;
    }

    if (e.equipIndex === lastIdx) {
      sameCount++;
      if (sameCount >= 2) {
        skipSet.add(e.equipIndex);
        failed.push(e.equipIndex);
        sameCount = 0;
        lastIdx = -1;
        await sleep(BATCH_DELAY_MS);
        continue;
      }
    } else {
      sameCount = 0;
      lastIdx = e.equipIndex;
    }
    done++;
    ctx.noteAction(`卸下守卫装备#${e.equipIndex}`);
    await sleep(BATCH_DELAY_MS);
  }

  const summary = `共卸下 ${done} 件${failed.length ? `（跳过失败 ${failed.length} 件）` : ''}`;
  ctx.log('farm', `[守卫装备] 批量卸下完成：${summary}`);
  return { ok: true, done, summary };
}
