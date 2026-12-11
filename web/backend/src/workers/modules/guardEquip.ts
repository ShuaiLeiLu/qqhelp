/** 守卫装备管理 1.0.0。原包行为与本地写入保护见 docs/shark-plugins/07.md。 */
import timers from 'node:timers';
import { withMagicEquipment } from './magicPoolGemVault.js';
import { guardEquipNames } from './guardEquipNames.js';
import type { FarmOptions } from '../../config.js';
import type { CgiClient, CgiReply } from '../../qq/cgi.js';

export const GUARD_PLUGIN_ID = '守卫装备管理_佚名_1_0_0';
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
  checkGuardHost?: () => void;
  readGuardRule?: () => { excludeQualities?: unknown } | undefined;
  playerVersion?: string;
  uId: string;
  magicRewardsActive?: () => boolean;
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
  equipmentRead?: boolean;
  heroes: GuardHeroObj[];
  equips: GuardEquipObj[];
  wornCount: number;
  freeCount: number;
  summary: string;
}

type InventoryRow = Record<string, unknown>;
const lastSync = new WeakMap<CgiClient, { uId: string; at: number; result: GuardEquipSyncResult;
  rawHeroes: InventoryRow[]; rawEquips: InventoryRow[] }>();

export function readGuardSnapshot(ctx: GuardEquipCtx): GuardEquipSyncResult {
  const cached = lastSync.get(ctx.cgi);
  if (cached?.uId === ctx.uId) return cached.result;
  return { ok: true, heroes: [], equips: [], wornCount: 0, freeCount: 0, summary: '待命' };
}

// Only the Shark loader calls reloadGuardWhenIdle. Native-only accounts use the same panel.
const loadedPlugins = new WeakMap<CgiClient, string[]>();

function appendPluginLog(logs: string[] | undefined, message: string) {
  if (!logs) return;
  logs.push(`[${new Date().toLocaleTimeString()}] ${message}`);
  if (logs.length > 200) logs.shift();
}

export function logGuardStartup(ctx: Pick<GuardEquipCtx, 'cgi' | 'log'>, rule: { excludeQualities?: unknown }) {
  const names = parseGuardExcludeQualities(rule.excludeQualities).map(q => GUARD_QUALITY_NAMES[q] || q);
  for (const message of ['守卫装备管理启动(静默模式, 按需同步)', '品质排除: ' + (names.join(',') || '无'), '待命中']) {
    appendPluginLog(loadedPlugins.get(ctx.cgi), message);
    ctx.log('farm', message);
  }
}

export function resetGuardSnapshot(cgi: CgiClient) {
  lastSync.delete(cgi);
  guardStatus.delete(cgi);
  loadedPlugins.delete(cgi);
}

async function bounded<T>(work: Promise<T>, ms: number, label: string): Promise<T> {
  let timer: ReturnType<typeof timers.setTimeout> | undefined;
  try {
    return await Promise.race([work, new Promise<never>((_, reject) => {
      timer = timers.setTimeout(() => reject(new Error(label + '超时')), ms);
    })]);
  } finally { timers.clearTimeout(timer); }
}

async function request(ctx: GuardEquipCtx, path: string, fields: Record<string, string | number>) {
  if (ctx.magicRewardsActive?.() === false) throw new Error('当前任务已停止');
  const data = { ...fields, version: ctx.playerVersion ?? '' };
  const reply = await bounded(ctx.cgi.callShark('nc', path, data), 10000, '守卫装备请求');
  if (ctx.magicRewardsActive?.() === false && !reply.authExpired) throw new Error('当前任务已停止');
  return reply;
}

function parseMagicRes(res: CgiReply): { ok: boolean; code: number | null; ecode: number | null; msg: string; raw: Record<string, unknown> | null } {
  const d = res.data && typeof res.data === 'object' ? (res.data as Record<string, unknown>) : null;
  if (!d) return { ok: false, code: null, ecode: null, msg: res.message || '无返回', raw: null };
  const code = d.code !== undefined ? Number(d.code) : null;
  const ecode = d.ecode !== undefined ? Number(d.ecode) : null;
  const ok = (ecode !== null && ecode === 0) || (ecode === null && code === 1);
  const msg = String(d.msg || d.err || d.error || '');
  return { ok, code, ecode, msg, raw: d };
}

export function parseGuardExcludeQualities(raw: unknown): number[] {
  const items = Array.isArray(raw) ? raw : String(raw ?? '').split(/[,，\s]+/);
  return items.map(Number).filter(n => n >= 1 && n <= 3);
}

async function fetchMagicWithRetry(
  ctx: GuardEquipCtx,
  tag: string,
  data: Record<string, string | number>,
): Promise<{ authExpired?: boolean; raw: Record<string, unknown> | null }> {
  const plugin = loadedPlugins.has(ctx.cgi);
  for (let attempt = 1; attempt <= 3; attempt++) {
    const res = await request(ctx, 'magicquery', data);
    if (res.authExpired) {
      ctx.onAuthExpired(res.message);
      return { authExpired: true, raw: null };
    }
    const p = parseMagicRes(res);
    if (p.ok) return { raw: p.raw };
    if (p.ecode === -9982) {
      const waitSec = attempt * 5;
      ctx.log('farm', plugin ? `⏳ ${tag}被限频(-9982), ${waitSec}s后重试(${attempt}/3)`
        : `[守卫装备] ${tag}被限频(-9982)，${waitSec}s 后重试(${attempt}/3)`);
      await sleep(waitSec * 1000);
      continue;
    }
    ctx.log('farm', `${plugin ? '⚠️ ' : '[守卫装备] '}${tag}异常 code=${p.code} ecode=${p.ecode} ${p.msg}`);
    return { raw: p.raw };
  }
  return { raw: null };
}

export async function syncGuardEquips(ctx: GuardEquipCtx): Promise<GuardEquipSyncResult> {
  let expired = false;
  const plugin = loadedPlugins.has(ctx.cgi);
  const failures: unknown[] = [];
  async function query(tag: string, fields: Record<string, string | number>) {
    try {
      return await fetchMagicWithRetry(reading, tag, fields);
    } catch (error) {
      // The original Promise.all reports the first rejection. Native callers wait
      // for both replies so an expired authorization takes precedence.
      if (plugin && !expired) throw error;
      failures.push(error);
      return { raw: null };
    }
  }
  const reading = { ...ctx, magicRewardsActive: () => !expired && (ctx.magicRewardsActive?.() ?? true),
    onAuthExpired(reason: string) {
      if (!expired) ctx.onAuthExpired(reason);
      expired = true;
    },
  };
  const [hRes, eRes] = await Promise.all([
    query('守卫数据', { act: '2010058', from: 1, appid: 353 }),
    query('装备数据', { act: '2010039' }),
  ]);
  if (expired) {
    lastSync.delete(ctx.cgi);
    return { ok: false, authExpired: true, heroes: [], equips: [], wornCount: 0, freeCount: 0, summary: '账号授权已过期' };
  }
  if (failures.length) throw failures[0];
  if (ctx.magicRewardsActive?.() === false) throw new Error('当前任务已停止');

  const rawHeroes = hRes.raw?.code === 1 && Array.isArray(hRes.raw.hero)
    ? hRes.raw!.hero.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
    : [];
  const rawEquips = eRes.raw?.code === 1 && Array.isArray(eRes.raw.equip)
    ? eRes.raw!.equip.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'))
    : [];

  const cached = lastSync.get(ctx.cgi);
  if (!rawHeroes.length && !rawEquips.length && cached?.uId === ctx.uId &&
      cached.result.heroes.length && Date.now() - cached.at < 60000) {
    ctx.log('farm', plugin ? '⚠️ 查询失败, 沿用上次同步数据(1分钟内)' : '[守卫装备] 查询失败，沿用上次同步数据（1分钟内）');
    return { ...cached.result, equipmentRead: false };
  }

  const heroes: GuardHeroObj[] = rawHeroes.map((h) => {
    const idx = plugin ? Number(h.heroIndex) : Number(h.heroIndex ?? 0);
    const hid = Number(h.heroId ?? h.heroConfigId ?? h.type ?? 0);
    return {
      heroIndex: idx,
      heroId: hid,
      name: String(h.nickName || guardEquipNames[hid] || `守卫${idx}`),
      level: Number(h.heroLevel ?? 0),
    };
  });

  const equips: GuardEquipObj[] = rawEquips.map((e) => {
    const q = Number(e.quality ?? 0);
    const t = Number(e.equipType) || 0;
    return {
      equipIndex: plugin ? Number(e.equipIndex) : Number(e.equipIndex ?? 0),
      equipId: Number(e.equipId ?? 0),
      heroIndex: plugin ? Number(e.heroIndex) : Number(e.heroIndex ?? 0),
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
  const freeCount = equips.filter(e => !e.heroIndex).length;
  const summary = `同步守卫 ${heroes.length} 名，装备 ${equips.length} 件（已穿戴 ${wornCount} / 空闲 ${freeCount}）`;
  ctx.log('farm', plugin ? `✅ 同步成功: 守卫${heroes.length}名, 装备${equips.length}件` : `[守卫装备] ${summary}`);
  const equipmentRead = eRes.raw?.code === 1 && Array.isArray(eRes.raw.equip);
  const result = { ok: true, equipmentRead, heroes, equips, wornCount, freeCount, summary };
  lastSync.set(ctx.cgi, { uId: ctx.uId, at: Date.now(), result, rawHeroes, rawEquips });
  return result;
}

// Shark actions consume syncData's current model, including its one-minute fallback.
function canUseEquipment(ctx: GuardEquipCtx, inventory: GuardEquipSyncResult) {
  return loadedPlugins.has(ctx.cgi) || inventory.equipmentRead === true;
}

function guardHeroName(heroes: GuardHeroObj[], heroIndex: number) {
  return [...heroes].reverse().find(hero => hero.heroIndex === heroIndex)?.name ?? `未知守卫${heroIndex}`;
}

async function exchangeGuardEquip(
  ctx: GuardEquipCtx,
  equipIndex: number,
  heroIndex: number,
  op: number,
  equipType: number,
): Promise<{ ok: boolean; authExpired?: boolean; message: string }> {
  const res = await request(ctx, 'magicexchange', {
    act: '2010040',
    heroindex: heroIndex,
    op,
    equipindex: equipIndex,
    type: equipType,
  });
  if (res.authExpired) {
    resetGuardSnapshot(ctx.cgi);
    ctx.onAuthExpired(res.message);
    return { ok: false, authExpired: true, message: '授权已过期' };
  }
  const p = parseMagicRes(res);
  if (!p.ok) {
    if (loadedPlugins.has(ctx.cgi)) {
      const tag = op === EQUIP_OP ? '穿戴装备' : '卸下装备';
      ctx.log('farm', `  📥 ${tag}响应: ${JSON.stringify(res.data)}`);
      throw new Error(`${tag}失败 idx=${equipIndex} code=${p.code} ecode=${p.ecode} ${p.msg}`);
    }
    ctx.log('farm', `[守卫装备] ${op === EQUIP_OP ? '穿戴' : '卸下'}响应: ${JSON.stringify(p.raw)}`);
  }
  return { ok: p.ok, message: p.ok ? '成功' : `code=${p.code} ecode=${p.ecode} ${p.msg}` };
}

export async function unequipGuardOne(
  ctx: GuardEquipCtx,
  equipIndex: number,
  heroIndex: number,
): Promise<{ ok: boolean; authExpired?: boolean; message: string }> {
  const plugin = loadedPlugins.has(ctx.cgi);
  const sync = await syncGuardEquips(ctx);
  if (sync.authExpired) return { ok: false, authExpired: true, message: '授权已过期' };
  if (!canUseEquipment(ctx, sync)) return { ok: false, message: '装备归属未确认，请重新同步' };
  const target = sync.equips.find((x) => x.equipIndex === equipIndex);
  if (!target) return { ok: false, message: `装备 ${equipIndex} 不存在` };
  if (target.heroIndex !== heroIndex) {
    const rawOwner = lastSync.get(ctx.cgi)?.rawEquips.find(item => Number(item.equipIndex) === equipIndex)?.heroIndex;
    return { ok: false, message: plugin
      ? `装备 ${equipIndex} 当前不在守卫${heroIndex}身上(归属:${rawOwner || '未穿戴'})`
      : `装备 ${equipIndex} 当前不在守卫 ${heroIndex} 身上` };
  }

  for (let attempt = 1; attempt <= MAX_RETRY; attempt++) {
    if (attempt > 1) {
      ctx.log('farm', `${plugin ? '  🔄' : '[守卫装备]'} 第${attempt}次重试 [idx:${equipIndex}]`);
      await sleep(RETRY_DELAY_MS);
    }
    try {
      ctx.log('farm', plugin ? `  卸下: [idx:${equipIndex}] (守卫: ${guardHeroName(sync.heroes, heroIndex)}) op:1 type:${target.type}`
        : `[守卫装备] 卸下 [idx:${equipIndex}] 守卫#${heroIndex} op:1 type:${target.type}`);
      const ex = await exchangeGuardEquip(ctx, equipIndex, heroIndex, UNEQUIP_OP, target.type);
      if (ex.authExpired) return ex;
      if (!ex.ok) {
        if (attempt === MAX_RETRY || ex.message.includes('未生效')) return { ok: false, message: `卸下失败: ${ex.message}` };
        continue;
      }
      await sleep(500);
      const verify = await syncGuardEquips(ctx);
      if (verify.authExpired) return { ok: false, authExpired: true, message: '授权已过期' };
      if (!canUseEquipment(ctx, verify)) return { ok: false, message: '服务器未确认卸下后的归属，请重新同步' };
      const still = verify.equips.find((x) => x.equipIndex === equipIndex);
      if (!still || still.heroIndex !== heroIndex) {
        ctx.noteAction(`卸下守卫装备#${equipIndex}`);
        ctx.log('farm', `${plugin ? '✅' : '[守卫装备]'} 已卸下 [idx:${equipIndex}] ${target.name}`);
        return { ok: true, message: `已卸下 ${target.name} [idx:${equipIndex}]` };
      }
      if (plugin) throw new Error(`卸下未生效(装备仍在守卫${heroIndex}身上)`);
      return { ok: false, message: `卸下未生效（仍在守卫 ${heroIndex} 身上）` };
    } catch (error) {
      const reason = String(error);
      if (ctx.magicRewardsActive?.() === false) return { ok: false, message: reason };
      if (attempt === MAX_RETRY || reason.includes('未生效')) {
        return { ok: false, message: plugin ? `卸下未生效: ${reason}` : reason };
      }
      if (plugin) ctx.log('farm', `  ⚠️ ${reason}`);
    }
  }
  return { ok: false, message: '卸下重试耗尽' };
}

export async function equipGuardOne(
  ctx: GuardEquipCtx,
  equipIndex: number,
  heroIndex: number,
): Promise<{ ok: boolean; authExpired?: boolean; message: string; panelStatus?: 'operating' }> {
  const plugin = loadedPlugins.has(ctx.cgi);
  const sync = await syncGuardEquips(ctx);
  if (sync.authExpired) return { ok: false, authExpired: true, message: '授权已过期' };
  if (!canUseEquipment(ctx, sync)) return { ok: false, message: '装备归属未确认，请重新同步' };
  const target = sync.equips.find((x) => x.equipIndex === equipIndex);
  if (!target) return { ok: false, panelStatus: 'operating', message: `装备 ${equipIndex} 不存在` };
  if (target.heroIndex === heroIndex) return { ok: false, panelStatus: 'operating', message: '该装备已在此守卫身上' };
  const rawEquipment = plugin ? lastSync.get(ctx.cgi)?.rawEquips.find(item => Number(item.equipIndex) === equipIndex) : undefined;
  if (target.heroIndex > 0) {
    const message = plugin ? `装备 ${equipIndex} 当前在守卫${rawEquipment?.heroIndex ?? target.heroIndex}身上, 请先卸下`
      : `装备当前在守卫 ${target.heroIndex} 身上，请先卸下`;
    return { ok: false, panelStatus: 'operating', message };
  }
  if (!plugin) {
    const raw = ctx.farm.mpGuardEquipExcludeQualities;
    const exclusions = Array.isArray(raw) ? raw : String(raw ?? '').split(/[,，\s]+/);
    const ids = exclusions.map(q => QUALITY_NAME_TO_ID[String(q).trim()] ?? Number(q));
    if (target.quality >= 1 && target.quality <= 3 && ids.includes(target.quality)) {
      return { ok: false, message: `装备品质(${target.qualityName})已被规则排除` };
    }
  }
  const heroName = guardHeroName(sync.heroes, heroIndex);
  ctx.log('farm', plugin ? `穿戴: ${rawEquipment?.name} [idx:${equipIndex}] → ${heroName} type:${target.type}`
    : `[守卫装备] 穿戴 ${target.name} [idx:${equipIndex}] → 守卫#${heroIndex} type:${target.type}`);
  const ex = await exchangeGuardEquip(ctx, equipIndex, heroIndex, EQUIP_OP, target.type);
  if (ex.authExpired) return ex;
  if (!ex.ok) return { ok: false, message: `穿戴失败: ${ex.message}` };
  ctx.noteAction(`穿戴守卫装备#${equipIndex}`);
  ctx.log('farm', `${plugin ? '✅' : '[守卫装备]'} 已穿戴 [idx:${equipIndex}]`);
  const refreshed = await syncGuardEquips(ctx);
  if (refreshed.authExpired) return { ok: false, authExpired: true, message: '授权已过期' };
  return { ok: true, message: `已穿戴 ${target.name} [idx:${equipIndex}] → 守卫${heroIndex}` };
}

export async function unequipGuardBatch(
  ctx: GuardEquipCtx,
  heroIndexes: number[] | null = null,
): Promise<{ ok: boolean; authExpired?: boolean; done: number; summary: string }> {
  const plugin = loadedPlugins.has(ctx.cgi);
  const targetSet = heroIndexes ? new Set(heroIndexes) : null;
  const isTarget = (hIdx: number) => (targetSet ? targetSet.has(hIdx) : hIdx > 0);
  const skipSet = new Set<number>();
  const failed: number[] = [];
  let done = 0;
  let lastIdx = -1;
  let sameCount = 0;

  // 原包任务超时 120 秒，为最后一次同步预留 10 秒。
  const deadline = Date.now() + 110_000;
  while (Date.now() < deadline) {
    const sync = await syncGuardEquips(ctx);
    if (sync.authExpired) return { ok: false, authExpired: true, done, summary: '授权已过期' };
    if (!canUseEquipment(ctx, sync)) return { ok: false, done, summary: '装备归属未确认，已停止批量卸下' };
    const worn = sync.equips.filter((e) => isTarget(e.heroIndex) && !skipSet.has(e.equipIndex));
    if (!worn.length) break;

    const e = worn[0];
    ctx.log('farm', plugin ? `  卸下: ${e.name} [idx:${e.equipIndex}] (守卫: ${guardHeroName(sync.heroes, e.heroIndex)}) type:${e.type}`
      : `[守卫装备] 卸下 ${e.name} [idx:${e.equipIndex}] 守卫#${e.heroIndex} type:${e.type}`);
    const ex = await exchangeGuardEquip(ctx, e.equipIndex, e.heroIndex, UNEQUIP_OP, e.type)
      .catch((error): { ok: false; message: string; authExpired?: boolean } => ({ ok: false, message: String(error) }));
    if (ex.authExpired) return { ok: false, authExpired: true, done, summary: '授权已过期' };
    if (!ex.ok) {
      failed.push(e.equipIndex);
      skipSet.add(e.equipIndex);
      ctx.log('farm', `${plugin ? '  ❌' : '[守卫装备]'} 卸下失败 [idx:${e.equipIndex}]: ${ex.message}`);
      await sleep(BATCH_DELAY_MS);
      continue;
    }

    if (e.equipIndex === lastIdx) {
      sameCount++;
      if (sameCount >= 2) {
        skipSet.add(e.equipIndex);
        failed.push(e.equipIndex);
        ctx.log('farm', plugin ? `  ❌ [idx:${e.equipIndex}] 连续${sameCount}轮未生效, 跳过`
          : `[守卫装备] [idx:${e.equipIndex}] 连续${sameCount}轮未生效，跳过`);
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
    ctx.log('farm', `${plugin ? '  ✅' : '[守卫装备]'} 已卸下 [idx:${e.equipIndex}]`);
    await sleep(BATCH_DELAY_MS);
  }

  const final = await syncGuardEquips(ctx);
  if (final.authExpired) return { ok: false, authExpired: true, done, summary: '授权已过期' };
  if (!canUseEquipment(ctx, final)) return { ok: false, done, summary: '最终装备归属未确认，请重新同步' };
  const remaining = final.equips.filter(item => isTarget(item.heroIndex)).length;
  const summary = `共卸下 ${done} 件，剩余穿戴 ${remaining} 件${failed.length ? `（失败装备 ${failed.join(',')}）` : ''}`;
  ctx.log('farm', plugin ? `🏁 完成: 共卸下 ${done} 件, 剩余穿戴 ${remaining} 件`
    + (failed.length ? ` (失败${failed.length}件: ${failed.join(',')})` : '')
    : `[守卫装备] 批量卸下完成：${summary}`);
  return { ok: true, done, summary };
}

export async function startGuardBatch(ctx: GuardEquipCtx, hero: number | null, notifyTimeout?: () => void) {
  const plugin = loadedPlugins.has(ctx.cgi);
  const sync = await syncGuardEquips(ctx);
  if (sync.authExpired) return { ...sync, done: 0 };
  if (!canUseEquipment(ctx, sync)) return { ok: false, done: 0, summary: '装备归属未确认，请重新同步', authExpired: false };
  const count = hero === null ? sync.wornCount : sync.equips.filter(e => e.heroIndex === hero).length;
  if (!count) {
    ctx.log('farm', plugin ? `${hero === null ? '所有守卫都' : guardHeroName(sync.heroes, hero) + ' '}没有穿戴任何装备`
      : `[守卫装备] ${hero === null ? '所有守卫' : '守卫#' + hero}没有穿戴装备`);
    return { ok: true, done: 0, summary: '没有穿戴装备', authExpired: false };
  }
  if (plugin) {
    const owners = new Set(sync.equips.filter(e => e.heroIndex > 0).map(e => e.heroIndex));
    ctx.log('farm', hero === null ? `开始卸下全部装备: ${owners.size}名守卫 共${count}件`
      : `开始卸下 ${guardHeroName(sync.heroes, hero)} 的 ${count} 件装备`);
  } else {
    ctx.log('farm', `[守卫装备] 开始卸下${hero === null ? '全部守卫' : '守卫#' + hero}的 ${count} 件装备`);
  }
  const timeout = hero === null ? Math.max(120, count * 12 + 10) : 120;
  const work = unequipGuardBatch(ctx, hero === null ? null : [hero]);
  if (!notifyTimeout) return bounded(work, timeout * 1000, '批量卸下');
  const timer = timers.setTimeout(notifyTimeout, timeout * 1000);
  try {
    return await work;
  } finally { timers.clearTimeout(timer); }
}

export function logGuardReport(ctx: GuardEquipCtx, result: GuardEquipSyncResult) {
  const byHero = new Map(result.heroes.map(h => [h.heroIndex, h]));
  if (loadedPlugins.has(ctx.cgi)) {
    const snapshot = packagedGuardEquipment(ctx);
    const owners = new Set(snapshot.wornGroups.map(group => group.heroIndex));
    const separator = '='.repeat(90);
    ctx.log('farm', separator);
    for (const group of snapshot.wornGroups) {
      ctx.log('farm', `【${group.name}】heroIndex:${group.heroIndex} 等级:${group.level ?? '?'} 穿戴 ${group.count} 件`);
      for (const item of group.equips) {
        const gems = Array.isArray(item.gems) ? item.gems.filter(g => Number(g) > 0).length : 0;
        ctx.log('farm', `  ${item.name}(${item.qualityName}·${item.typeName}) ${item.lv}级 ${item.star}/${item.maxStar}星 聚灵${item.juling} 宝石${gems}/3 [idx:${item.equipIndex}]`);
      }
    }
    const cache = lastSync.get(ctx.cgi);
    for (const row of cache && cache.uId === ctx.uId ? cache.rawHeroes : []) {
      const heroIndex = Number(row.heroIndex);
      if (!owners.has(heroIndex)) {
        const name = byHero.get(heroIndex)?.name ?? `未知守卫${heroIndex}`;
        ctx.log('farm', `【${name}】heroIndex:${row.heroIndex} 未穿任何装备`);
      }
    }
    ctx.log('farm', separator);
    ctx.log('farm', `已穿戴 ${result.wornCount} 件 / 总 ${result.equips.length} 件`);
    return;
  }
  const owners = [...new Set(result.equips.map(e => e.heroIndex).filter(id => id > 0))].sort((a,b) => a-b);
  for (const id of owners) {
    const hero = byHero.get(id);
    const items = result.equips.filter(e => e.heroIndex === id);
    ctx.log('farm', `【${hero?.name ?? '未知守卫' + id}】#${id} 等级 ${hero?.level ?? '?'} 穿戴 ${items.length} 件`);
    for (const eq of items) ctx.log('farm', `  ${eq.name}（${eq.qualityName}·${eq.typeName}）${eq.lv}级 ${eq.star}/${eq.maxStar}星 聚灵${eq.juling} 宝石${eq.gems.filter(g => g > 0).length}/3 [idx:${eq.equipIndex}]`);
  }
  for (const hero of result.heroes) if (!owners.includes(hero.heroIndex)) ctx.log('farm', `【${hero.name}】#${hero.heroIndex} 未穿任何装备`);
  ctx.log('farm', `已穿戴 ${result.wornCount} 件 / 总 ${result.equips.length} 件`);
}

type GuardStatus = 'idle' | 'operating' | 'done' | 'error';
type GuardPanelState = {
  owner: string; status: GuardStatus; running: boolean;
  jobs: number; reload?: () => void;
};
const guardStatus = new WeakMap<CgiClient, GuardPanelState>();
export const guardPanelActions = new Set(['guard_equip', 'guard_unequip_one', 'guard_unequip_hero', 'guard_unequip_all', 'guard_equip_one']);

// A batch can return a panel timeout while its verification still owns the equipment queue.
export function reloadGuardWhenIdle(cgi: CgiClient, loaded: () => void) {
  const state = guardStatus.get(cgi);
  if (state?.jobs) {
    state.reload ??= loaded;
    return;
  }
  resetGuardSnapshot(cgi);
  loadedPlugins.set(cgi, []);
  loaded();
}

function packagedGuardEquipment(ctx: GuardEquipCtx) {
  const cache = lastSync.get(ctx.cgi);
  const raw = cache?.uId === ctx.uId ? cache : undefined;
  const owners = new Map<number, ReturnType<typeof formatGuardEquipment>[]>();
  const freeEquips = [];
  for (const item of raw?.rawEquips ?? []) {
    const owner = Number(item.heroIndex);
    const equipment = formatGuardEquipment(item);
    if (!owner) freeEquips.push(equipment);
    if (owner > 0) {
      const group = owners.get(owner);
      if (group) group.push(equipment);
      else owners.set(owner, [equipment]);
    }
  }
  const heroes = new Map(raw?.rawHeroes.map(h => [Number(h.heroIndex), h]));
  const wornGroups = [...owners].sort(([a], [b]) => a - b).map(([heroIndex, equips]) => {
    const h = heroes.get(heroIndex);
    const id = Number(h?.heroId ?? h?.heroConfigId ?? h?.type);
    return { heroIndex, heroId: h?.heroId ?? null, level: h?.heroLevel ?? null,
      name: h ? h.nickName || guardEquipNames[id] || '守卫' + heroIndex : '未知守卫' + heroIndex,
      count: equips.length, equips };
  });
  return {wornGroups, freeEquips};
}

function formatGuardEquipment(item: InventoryRow) {
  const slotKey = String(item.equipType);
  return {
    equipIndex: item.equipIndex, equipId: item.equipId, name: item.name, type: item.equipType,
    typeName: Object.hasOwn(GUARD_SLOT_NAMES, slotKey) ? GUARD_SLOT_NAMES[Number(slotKey)] : `部位${slotKey}`,
    quality: Number(item.quality), qualityName: GUARD_QUALITY_NAMES[Number(item.quality)] ?? `品质${item.quality}`,
    lv: item.equipLevel, star: item.equipStarLevel, maxStar: item.equipMaxStarLevel,
    juling: item.julingLevel, gems: item.gem || [],
  };
}

export function guardPanelSnapshot(ctx: GuardEquipCtx) {
  ctx.checkGuardHost?.();
  const state = guardStatus.get(ctx.cgi);
  const inventory = readGuardSnapshot(ctx);
  return { ...inventory, heroCount: inventory.heroes.length, equipCount: inventory.equips.length, ...packagedGuardEquipment(ctx),
    pluginLoaded: loadedPlugins.has(ctx.cgi), safeMode: false,
    excludeQualities: parseGuardExcludeQualities(ctx.readGuardRule?.()?.excludeQualities),
    status: state?.owner === ctx.uId ? state.status : 'idle' as const };
}

function validIndex(value: unknown) {
  if (typeof value !== 'number' && !(typeof value === 'string' && /^\d+$/.test(value))) return false;
  return Number.isSafeInteger(Number(value)) && Number(value) > 0;
}

type GuardActionResult = { ok: boolean; authExpired?: boolean; message: string; actions: number; panelStatus?: GuardStatus };
async function guardAction(ctx: GuardEquipCtx, action: string, payload: Record<string, unknown>, notifyTimeout: () => void): Promise<GuardActionResult> {
  if (action === 'guard_equip') {
    const data = await syncGuardEquips(ctx);
    if (data.ok) logGuardReport(ctx, data);
    return { ok: data.ok, authExpired: data.authExpired, message: data.summary, actions: 0 };
  }
  const hero = Number(payload.heroIndex);
  const plugin = loadedPlugins.has(ctx.cgi);
  const invalidHero = plugin ? Number.isNaN(hero) || (action === 'guard_unequip_hero' && hero <= 0) : !validIndex(payload.heroIndex);
  if (action !== 'guard_unequip_all' && invalidHero) return { ok: false, panelStatus: 'operating' as const, message: '守卫编号无效', actions: 0 };
  if (action === 'guard_unequip_all' || action === 'guard_unequip_hero') {
    const batch = await startGuardBatch(ctx, action === 'guard_unequip_all' ? null : hero, notifyTimeout);
    return { ok: batch.ok, authExpired: batch.authExpired, message: batch.summary, actions: batch.done };
  }
  if (plugin ? Number.isNaN(Number(payload.equipIndex)) : !validIndex(payload.equipIndex)) return { ok: false, panelStatus: 'operating' as const, message: '装备编号无效', actions: 0 };
  if (action === 'guard_equip_one') {
    const result = await equipGuardOne(ctx, Number(payload.equipIndex), hero);
    return { ...result, actions: Number(result.ok) };
  }
  const result = await unequipGuardOne(ctx, Number(payload.equipIndex), hero);
  return { ...result, actions: Number(result.ok), panelStatus: !result.ok && !result.authExpired ? 'operating' : undefined };
}

export async function runGuardPanelAction(ctx: GuardEquipCtx, action: string, payload: Record<string, unknown>) {
  ctx.checkGuardHost?.();
  const previous = guardStatus.get(ctx.cgi);
  if (previous?.owner === ctx.uId && (previous.running || previous.reload)) {
    return { ok: false, actions: 0, message: '任务进行中，稍后再试' };
  }
  const state: GuardPanelState = previous?.owner === ctx.uId ? previous : { owner: ctx.uId, status: 'idle', running: false, jobs: 0 };
  state.status = 'operating';
  state.running = true;
  state.jobs++;
  guardStatus.set(ctx.cgi, state);
  const logs = loadedPlugins.get(ctx.cgi);
  const log: GuardEquipCtx['log'] = (channel, message) => {
    appendPluginLog(logs, message);
    ctx.log(channel, message);
  };
  try {
    const task: GuardEquipCtx = { ...ctx, log,
      magicRewardsActive: () => guardStatus.get(ctx.cgi) === state && (ctx.magicRewardsActive?.() ?? true) };
    // The panel deadline can expire before the equipment queue finishes draining the original round.
    const { panelStatus, ...result } = await new Promise<GuardActionResult>((resolve, reject) => {
      const notifyTimeout = () => resolve({ ok: false, actions: 0, message: '批量卸下超时' });
      withMagicEquipment(ctx.cgi, async () => {
        try {
          return await guardAction(task, action, payload, notifyTimeout);
        } finally {
          state.jobs--;
          if (!state.jobs && state.reload && guardStatus.get(ctx.cgi) === state) {
            reloadGuardWhenIdle(ctx.cgi, state.reload);
          }
        }
      }).then(resolve, reject);
    });
    state.status = panelStatus ?? (result.ok ? 'done' : 'error');
    return result;
  } catch (error) {
    state.status = 'error';
    if (logs) log('farm', `${action === 'guard_equip' ? '同步异常: ' : '❌ '}${String(error)}`);
    return { ok: false, actions: 0, message: String(error) };
  } finally {
    state.running = false;
  }
}
