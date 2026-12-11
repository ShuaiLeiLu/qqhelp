/**
 * 原生模块：灵宝自动处理（逆向还原自 灵宝自动处理[王叔]@1.6.1）
 * 神铸与守卫穿戴协议：
 *  - {!nc}query { act: 2291001 }（常驻神铸灵宝：dailyTool / vt2991 仙铸灵粹 / vt12001 灵宝晶片 / total）
 *  - {!nc}exchange { act: 2291002 }（常驻免费1次） / { act: 2291003, num: 1|10 } / { act: 2291004, id }（常驻累抽奖）
 *  - {!nc}query { act: 2288001 }（特选神铸灵宝：l_dailyTool / vt2991 / vt12001 / total）
 *  - {!nc}exchange { act: 2288007, id: 1|2 }（选择特选奖池：1=玉扇剑 / 2=琴氅瓶）
 *  - {!nc}exchange { act: 2288002 }（特选免费1次） / { act: 2288003, num: 1|10 } / { act: 2288004, id }（特选累抽奖）
 *  - {!nc}magicquery { act: 2010058 }（获取守卫 hero[] 与灵宝 lingbaos[]）
 *  - {!nc}magicexchange { act: 2010092, heroindex, index }（穿戴灵宝）
 *  - {!nc}magicexchange { act: 2010093, index }（卸下灵宝）
 */
import { AutomaticWorkSuspended, type CgiReply } from '../../qq/cgi.js';
import type { LingbaoPanelResponse } from '../nativeContracts.js';
import { withMagicEquipment } from './magicPoolGemVault.js';
import type { NativeModuleContext, NativeMetric, NativeRow } from '../nativeSubsystems.js';

function activityRewardText(items: unknown): string {
  return Array.isArray(items)
    ? items
        .map((v) =>
          typeof v === 'object' && v
            ? `${String((v as Record<string, unknown>).name ?? (v as Record<string, unknown>).id ?? '道具')}x${String((v as Record<string, unknown>).num ?? 1)}`
            : String(v),
        )
        .join('、')
    : String(items ?? '');
}

export const LB_QUALITY_NAME: Record<number, string> = {
  1: '精良(蓝)',
  2: '史诗(紫)',
  3: '传奇(橙)',
};

export const TX_POOL_NAME: Record<number, string> = {
  1: '玉、扇、剑',
  2: '琴、氅、瓶',
};

export const LB_ATTR_TYPE: Record<number, string> = {
  1: '攻击',
  2: '防御',
  4: '速度',
  5: '真言增伤',
  6: '真言减伤',
  15: '合击增幅',
  16: '合击减伤',
};

export interface LingbaoMeta {
  id: number;
  name: string;
  place: number; // 1..12
  quality: number; // 1=蓝, 2=紫, 3=橙
}

export const LB_DATA: Record<number, LingbaoMeta> = {
  1: { id: 1, name: '青云净心扇', place: 1, quality: 1 },
  2: { id: 2, name: '青云甘露瓶', place: 2, quality: 1 },
  3: { id: 3, name: '青云幽谷琴', place: 3, quality: 1 },
  4: { id: 4, name: '青云龙泉剑', place: 4, quality: 1 },
  5: { id: 5, name: '青云蓝田玉', place: 5, quality: 1 },
  6: { id: 6, name: '青云鹤羽氅', place: 6, quality: 1 },
  7: { id: 7, name: '青云逸尘履', place: 7, quality: 1 },
  8: { id: 8, name: '青云静拂尘', place: 8, quality: 1 },
  9: { id: 9, name: '青云自在镜', place: 9, quality: 1 },
  10: { id: 10, name: '青云正气符', place: 10, quality: 1 },
  11: { id: 11, name: '青云宝葫芦', place: 11, quality: 1 },
  13: { id: 13, name: '紫电流萤扇', place: 1, quality: 2 },
  14: { id: 14, name: '紫电凝霜瓶', place: 2, quality: 2 },
  15: { id: 15, name: '紫电焦尾琴', place: 3, quality: 2 },
  16: { id: 16, name: '紫电霜寒剑', place: 4, quality: 2 },
  17: { id: 17, name: '紫电凌霜玉', place: 5, quality: 2 },
  18: { id: 18, name: '紫电流云氅', place: 6, quality: 2 },
  19: { id: 19, name: '紫电流云履', place: 7, quality: 2 },
  20: { id: 20, name: '紫电寂拂尘', place: 8, quality: 2 },
  21: { id: 21, name: '紫电无忧镜', place: 9, quality: 2 },
  22: { id: 22, name: '紫电镇魔符', place: 10, quality: 2 },
  23: { id: 23, name: '紫电乾坤葫', place: 11, quality: 2 },
  25: { id: 25, name: '星耀逸霞扇', place: 1, quality: 3 },
  26: { id: 26, name: '星耀润雪瓶', place: 2, quality: 3 },
  27: { id: 27, name: '星耀松风琴', place: 3, quality: 3 },
  28: { id: 28, name: '星耀秋水剑', place: 4, quality: 3 },
  29: { id: 29, name: '星耀寒烟玉', place: 5, quality: 3 },
  30: { id: 30, name: '星耀披霞氅', place: 6, quality: 3 },
  31: { id: 31, name: '星耀逸尘履', place: 7, quality: 3 },
  32: { id: 32, name: '星耀祥拂尘', place: 8, quality: 3 },
  33: { id: 33, name: '星耀无尘镜', place: 9, quality: 3 },
  34: { id: 34, name: '星耀护身符', place: 10, quality: 3 },
  35: { id: 35, name: '星耀灵韵葫', place: 11, quality: 3 },
};

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));
const rec = (v: unknown): Record<string, unknown> =>
  v && typeof v === 'object' ? (v as Record<string, unknown>) : {};
const num = (v: unknown, def = 0): number => {
  const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
  return Number.isFinite(n) ? n : def;
};

interface LingbaoItem {
  lingbaoIndex: number;
  lingbaoId: number;
  lingbaoLevel: number;
  lingbaoStar: number;
  heroIndex: number;
  lock: number;
  quality: number;
  place: number;
  ability: number;
  attrTypeSum: number;
  randAttr: Array<{ attrType: number; attrValue: number }>;
}

interface HeroItem {
  heroIndex: number;
  heroId: number;
  heroLevel: string | number;
  attack: number;
  defend: number;
  physical: number;
  ability: number;
  lbList: number[];
}

export interface LingbaoRunResult {
  ok: boolean;
  authExpired?: boolean;
  retryAfterMinutes?: number;
  actions: number;
  summary: string;
}

type LingbaoContext = NativeModuleContext & {
  packageRule?: Record<string, unknown>;
  onAttempt?: () => void;
  onResult?: (data: Record<string, unknown>, request: Record<string, string | number>) => void;
  setPanelLock?: (locked: boolean) => void;
  markPanelChanged?: () => void;
};
class LingbaoCooldown extends Error {}

// Hold one position in the cross-plugin equipment queue while admitted
// dayManage calls overlap. Each caller resumes under its own session guard.
type EquipmentGroup = { ready: Promise<void>; release: () => void; users: number };
const equipmentGroups = new WeakMap<NativeModuleContext['cgi'], EquipmentGroup>();

async function withLingbaoEquipment(ctx: LingbaoContext, run: () => Promise<LingbaoRunResult>) {
  let group = equipmentGroups.get(ctx.cgi);
  if (!group) {
    let release!: () => void;
    const finished = new Promise<void>(resolve => { release = resolve; });
    const ready = new Promise<void>((resolve, reject) => {
      withMagicEquipment(ctx.cgi, () => { resolve(); return finished; }).catch(reject);
    });
    group = { ready, release, users: 0 };
    equipmentGroups.set(ctx.cgi, group);
  }
  group.users++;
  try {
    await group.ready;
    return await run();
  } finally {
    if (--group.users === 0) {
      equipmentGroups.delete(ctx.cgi);
      group.release();
    }
  }
}

function lingbaoRuleContext(ctx: NativeModuleContext, rule: Record<string, unknown>): LingbaoContext {
  const modes = ['免费一次', '神铸一次', '神铸十次', '领取累抽奖励'];
  // Non-empty legacy lists still trigger a query even when no entry enables a draw.
  const selections = (value: unknown) => Array.isArray(value)
    ? value.map(id => typeof id === 'number' ? (modes[id - 1] ?? '') : '') : [];
  return { ...ctx, packageRule: rule, farm: { ...ctx.farm,
    lingbaoAutoLottery: false, lingbaoAutoEquip: false,
    lingbaoNormalDraws: selections(rule.xzlb_cj), lingbaoSpecialDraws: selections(rule.txlb_cj),
    lingbaoForbid1Star: Boolean(rule.forbid_1star), lingbaoForbid1Level: Boolean(rule.forbid_1level),
    lingbaoForbidSameQuality: Boolean(rule.forbid_same_quality), lingbaoKeepLocked: Boolean(rule.forbid_locked),
  } };
}

async function organize(scoped: NativeModuleContext): Promise<LingbaoRunResult> {
  const pool = await actpost(scoped, 'magicquery', { act: 2010058 });
  if (pool.reply.authExpired || pool.data.ecode !== 0) {
    return { ok: false, authExpired: pool.reply.authExpired, actions: 1, summary: '读取魔法池失败' };
  }
  parsePackagePool(pool.data);
  try {
    const equip = await runLingbaoAutoEquip(scoped, false, true);
    return { ...equip, actions: 1 + equip.actions };
  } catch (error) {
    if (error instanceof AutomaticWorkSuspended || error instanceof LingbaoCooldown) throw error;
    scoped.log('farm', `[灵宝整理] ${error}`);
    return { ok: false, actions: 1, summary: String(error) };
  }
}

function findLingbaoActivity(ctx: LingbaoContext) {
  return ctx.magicPoolRewards?.activityData?.farm.find(row =>
    row.activitymodule === 'GameActivityCenterModule' && row.tx_expireTime);
}

async function runWithRule(ctx: NativeModuleContext, rule: Record<string, unknown>,
  task: (scoped: LingbaoContext) => Promise<LingbaoRunResult>, changed?: () => void) {
  const scoped = lingbaoRuleContext(ctx, rule);
  const activity = findLingbaoActivity(ctx);
  let attempts = 0;
  scoped.onAttempt = () => { attempts++; };
  scoped.onResult = (data, request) => {
    const act = Number(request.act);
    const special = act >= 2288001 && act <= 2288007;
    const log = (message: string) => ctx.log('farm', message);
    const failure = (message: string) => log('direction' in data ? `${message}[${data.direction}]` : message);
    const isDraw = act === 2291002 || act === 2291003 || act === 2288002 || act === 2288003;
    const isReward = act === 2291004 || act === 2288004;
    if (act === 2291001 || act === 2288001) {
      if (data.ecode == 0) {
        const period = typeof activity?.tx_time === 'string' ? activity.tx_time.replace(/^.+(?=时间)/, '') : '';
        log(`获取成功${special && period ? ',' + period : ''}[仙铸灵粹:${data.vt2991},灵宝晶片:${data.vt12001},累抽:${data.total}]`);
      } else failure('获取失败');
    }
    if (act === 2288007) {
      if (data.ecode == 0) log('选取成功');
      else failure('选取失败');
    }
    if (data.ecode != 0 && isDraw) failure(special ? '特选神铸失败' : '神铸失败');
    if (data.ecode != 0 && isReward) failure('领取失败');
    if (data.ecode != 0) return;
    if (isDraw) {
      const drops = (Array.isArray(data.lingbaoids) ? data.lingbaoids : []).map(id => {
        const meta = packageItem(id);
        if (!meta) throw new Error(`未知的神铸灵宝编号 ${id}`);
        return {name: meta.name, num: 1};
      });
      log(`${special ? '特选神铸' : '神铸'}成功，获得[${activityRewardText(drops)}]`);
      changed?.();
    }
    if (isReward && 'pkg' in data) {
      const tier = Number(request.id) - 1;
      const configured = special ? activity?.tx_Rewardnum : activity?.Rewardnum;
      const count = (Array.isArray(configured) ? configured : ctx.magicPoolRewards?.lingbao?.rewardCounts)?.[tier];
      log(`领取${special ? '特选神铸' : '神铸'}灵宝累计${count}奖励完成，获得[${activityRewardText(data.pkg)}]`);
      changed?.();
    }
  };
  try {
    return { ...await task(scoped), actions: attempts };
  } catch (error) {
    if (!(error instanceof LingbaoCooldown)) throw error;
    return { ok: false, actions: attempts, summary: error.message };
  }
}

export function organizeSharkLingbao(ctx: LingbaoContext, rule: Record<string, unknown>) {
  return runWithRule(ctx, rule, organize);
}

type LingbaoPanelCache = {
  revision: number;
  generation: number;
  counts?: { gold: number; purple: number; blue: number };
  pending: boolean;
};
const lingbaoPanels = new WeakMap<NativeModuleContext['cgi'], LingbaoPanelCache>();

function panelCacheFor(cgi: NativeModuleContext['cgi']): LingbaoPanelCache {
  let state = lingbaoPanels.get(cgi);
  if (!state) {
    state = { revision: 0, generation: 1, pending: false };
    lingbaoPanels.set(cgi, state);
  }
  return state;
}

function updateLingbaoPanelCounts(cgi: NativeModuleContext['cgi'], lingbaos: readonly LingbaoItem[]) {
  const state = panelCacheFor(cgi);
  const count = (quality: number) => lingbaos.filter((item) => item.quality == quality && item.heroIndex == 0).length;
  state.counts = { gold: count(3), purple: count(2), blue: count(1) };
  state.revision++;
  state.pending = false;
  return state.counts;
}

export async function readLingbaoPanelState(
  ctx: NativeModuleContext,
  since?: number,
  checkOnly = false,
): Promise<LingbaoPanelResponse> {
  const state = panelCacheFor(ctx.cgi);
  if (checkOnly) {
    const pending = since !== undefined ? state.revision <= since && state.pending : state.pending;
    return { revision: state.revision, generation: state.generation, pending, ...(state.counts ? { counts: state.counts } : {}) };
  }
  const counts = await readSharkLingbaoPanel(ctx);
  if (counts) {
    state.counts = counts;
    state.revision++;
    state.pending = false;
  }
  return {
    revision: state.revision,
    generation: state.generation,
    pending: state.pending,
    ...(state.counts ? { counts: state.counts } : {}),
  };
}

export async function readSharkLingbaoPanel(ctx: NativeModuleContext) {
  const pool = await actpost(ctx, 'magicquery', { act: 2010058 });
  if (pool.reply.authExpired || pool.reply.banUntil || pool.reply.freqCooldownUntil) throw new Error(pool.reply.message);
  if (pool.data.ecode !== 0) return undefined;
  const { lingbaos } = parsePackagePool(pool.data);
  return updateLingbaoPanelCounts(ctx.cgi, lingbaos);
}

export function runSharkLingbao(ctx: LingbaoContext, rule: Record<string, unknown>, changed?: () => void): Promise<LingbaoRunResult> {
  return runWithRule(ctx, rule, runLingbaoRound, changed);
}

async function runLingbaoRound(scoped: LingbaoContext): Promise<LingbaoRunResult> {
  const lottery = await runLingbaoLottery(scoped, true);
  if (!scoped.magicPoolRewards?.lingbao) return { ...lottery, retryAfterMinutes: 15 };
  if (lottery.authExpired) return lottery;
  const equip = await organize(scoped);
  return { ok: lottery.ok && equip.ok, authExpired: equip.authExpired, actions: lottery.actions + equip.actions,
    summary: [lottery.summary, equip.summary].join('；') };
}

async function actpost(
  ctx: LingbaoContext,
  endpoint: string,
  postdata: Record<string, string | number>,
): Promise<{ reply: CgiReply; data: Record<string, unknown> }> {
  let lastReply: CgiReply = { ok: false, message: '未请求', data: {}, raw: '' };
  let data: Record<string, unknown> = {};
  for (let i = 0; i <= 3; i++) {
    ctx.onAttempt?.();
    const r = await ctx.cgi.callShark('nc', endpoint, postdata);
    lastReply = r;
    if (r.authExpired) {
      ctx.onAuthExpired(r.message);
      return { reply: r, data: rec(r.data) };
    }
    const d = rec(r.data);
    const direction = String(d.direction ?? '');
    if (r.freqCooldownUntil || r.banUntil) {
      if (ctx.packageRule) throw new LingbaoCooldown(r.message);
      return { reply: r, data: {} };
    }
    if (!/^50\d$/.test(String(r.httpStatus)) && !/^50\d$/.test(String(d.__status__)) && !/繁|忙|异常/.test(direction)) {
      if (i === 0) await sleep(2000);
      data = r.httpStatus && r.httpStatus >= 400 ? {} : d;
      break;
    }
    await sleep((2 + i * 4) * 1000);
  }
  ctx.onResult?.(data, postdata);
  return { reply: lastReply, data };
}

function packageItem(id: unknown): LingbaoMeta | undefined {
  const meta = LB_DATA[id as number];
  return meta && meta.place <= 7 ? meta : undefined;
}

// Keep wire field types for the package's loose eligibility comparisons,
// strict sort ties, and JS addition of attribute values.
function parsePackagePool(raw: Record<string, unknown>): { heroes: HeroItem[]; lingbaos: LingbaoItem[] } {
  const heroes: HeroItem[] = (Array.isArray(raw.hero) ? raw.hero : []).map(h => ({
    ...h, ability: (h.attack + h.defend) * 4 + h.physical, lbList: Array(12).fill(0),
  }));
  const byIndex = new Map(heroes.map(hero => [String(hero.heroIndex), hero]));
  const lingbaos: LingbaoItem[] = (Array.isArray(raw.lingbaos) ? raw.lingbaos : []).map(row => {
    const meta = packageItem(row.lingbaoId);
    if (!meta) return { ...row };
    let ability = row.quality == 1 ? 4 : row.quality == 2 ? 19 : 48;
    let attrTypeSum = 0;
    for (let i = 0; i < row.randAttr.length; i++) {
      const a = row.randAttr[i];
      attrTypeSum += a.attrValue;
      if (a.attrType == 1 || a.attrType == 2) ability += a.attrValue * 4;
      else if (a.attrType == 4) ability += a.attrValue;
    }
    const hero = row.heroIndex > 0 && byIndex.get(String(row.heroIndex));
    if (hero) hero.lbList[meta.place - 1] = row.lingbaoIndex;
    return { ...row, place: meta.place, quality: meta.quality, ability, attrTypeSum };
  });
  return { heroes, lingbaos };
}

function parseManaPoolLingbaos(raw: Record<string, unknown>): { heroes: HeroItem[]; lingbaos: LingbaoItem[] } {
  const rawHeros = Array.isArray(raw.hero) ? raw.hero.map((x) => rec(x)) : [];
  const rawLbs = Array.isArray(raw.lingbaos) ? raw.lingbaos.map((x) => rec(x)) : [];

  const heroes: HeroItem[] = rawHeros.map((h) => {
    const attack = num(h.attack);
    const defend = num(h.defend);
    const physical = num(h.physical);
    return {
      heroIndex: num(h.heroIndex),
      heroId: num(h.heroId),
      heroLevel: num(h.heroLevel),
      attack,
      defend,
      physical,
      ability: (attack + defend) * 4 + physical,
      lbList: new Array(12).fill(0),
    };
  });
  const heroMap = new Map<number, HeroItem>();
  for (const h of heroes) heroMap.set(h.heroIndex, h);

  const lingbaos: LingbaoItem[] = rawLbs.map((lb) => {
    const lbId = num(lb.lingbaoId);
    const meta = LB_DATA[lbId];
    const origQuality = num(lb.quality);
    const randAttr = (Array.isArray(lb.randAttr) ? lb.randAttr : [])
      .map((a) => rec(a))
      .map((a) => ({ attrType: num(a.attrType), attrValue: num(a.attrValue) }));

    let attrTypeSum = 0;
    let ability = origQuality === 1 ? 4 : origQuality === 2 ? 19 : 48;
    for (const a of randAttr) {
      attrTypeSum += a.attrValue;
      if (a.attrType === 1 || a.attrType === 2) ability += a.attrValue * 4;
      else if (a.attrType === 4) ability += a.attrValue;
    }
    const quality = meta ? meta.quality : origQuality;
    const place = meta ? meta.place : num(lb.place);
    const heroIndex = num(lb.heroIndex);
    const item: LingbaoItem = {
      lingbaoIndex: num(lb.lingbaoIndex),
      lingbaoId: lbId,
      lingbaoLevel: num(lb.lingbaoLevel),
      lingbaoStar: num(lb.lingbaoStar),
      heroIndex,
      lock: num(lb.lock),
      quality,
      place,
      ability,
      attrTypeSum,
      randAttr,
    };
    if (heroIndex > 0 && place >= 1 && place <= 12) {
      const hero = heroMap.get(heroIndex);
      if (hero) hero.lbList[place - 1] = item.lingbaoIndex;
    }
    return item;
  });

  return { heroes, lingbaos };
}

export function compareLingbaos(a: LingbaoItem, b: LingbaoItem): number {
  if (a.quality !== b.quality) return b.quality - a.quality;
  if (a.lingbaoLevel !== b.lingbaoLevel) return b.lingbaoLevel - a.lingbaoLevel;
  if (a.lingbaoStar !== b.lingbaoStar) return b.lingbaoStar - a.lingbaoStar;
  if (a.attrTypeSum !== b.attrTypeSum) return b.attrTypeSum - a.attrTypeSum;
  return b.ability - a.ability;
}

function shouldReplace(ctx: NativeModuleContext, oldlb: LingbaoItem, newlb: LingbaoItem): boolean {
  const f = ctx.farm;
  if (f.lingbaoForbid1Star && oldlb.lingbaoStar != 1) return false;
  if (f.lingbaoForbid1Level && oldlb.lingbaoLevel != 1) return false;
  if (f.lingbaoKeepLocked && oldlb.lock != 0) return false;
  if (f.lingbaoForbidSameQuality && oldlb.quality != newlb.quality) return false;
  if (oldlb.quality < newlb.quality) return true;
  if (oldlb.ability < newlb.ability && oldlb.quality == newlb.quality) return true;
  if (oldlb.ability == newlb.ability && oldlb.quality == newlb.quality && oldlb.attrTypeSum < newlb.attrTypeSum) return true;
  return false;
}

function parseHeroIndices(raw: string): number[] {
  return String(raw || '')
    .split(/[,，;；\s]+/)
    .map((s) => parseInt(s.trim(), 10))
    .filter((n) => Number.isFinite(n) && n > 0);
}

/** 查询灵宝原生模块快照（常驻/特选灵粹与未穿蓝紫橙统计） */
export async function fetchLingbaoSnapshot(ctx: NativeModuleContext): Promise<{
  ok: boolean;
  authExpired?: boolean;
  message?: string;
  metrics: NativeMetric[];
  rows: NativeRow[];
}> {
  const [rPool, rSz, rTx] = await Promise.all([
    ctx.cgi.callShark('nc', 'magicquery', { act: 2010058 }),
    ctx.cgi.callShark('nc', 'query', { act: 2291001 }),
    ctx.cgi.callShark('nc', 'query', { act: 2288001 }),
  ]);
  if (rPool.authExpired || rSz.authExpired || rTx.authExpired) {
    ctx.onAuthExpired(rPool.authExpired ? rPool.message : rSz.authExpired ? rSz.message : rTx.message);
    return { ok: false, authExpired: true, message: '授权已过期', metrics: [], rows: [] };
  }
  const { lingbaos } = parseManaPoolLingbaos(rec(rPool.data));
  updateLingbaoPanelCounts(ctx.cgi, lingbaos);
  const dsz = rec(rSz.data);
  const dtx = rec(rTx.data);

  const freeGold = lingbaos.filter((a) => a.quality === 3 && a.heroIndex === 0).length;
  const freePurple = lingbaos.filter((a) => a.quality === 2 && a.heroIndex === 0).length;
  const freeBlue = lingbaos.filter((a) => a.quality === 1 && a.heroIndex === 0).length;
  const totalGold = lingbaos.filter((a) => a.quality === 3).length;
  const totalPurple = lingbaos.filter((a) => a.quality === 2).length;
  const totalBlue = lingbaos.filter((a) => a.quality === 1).length;
  const lingcui = num(dsz.vt2991 || dtx.vt2991);
  const chip = num(dsz.vt12001 || dtx.vt12001);
  const freeDaily = (num(dsz.dailyTool) === 0 ? 1 : 0) + (num(dtx.ecode, 1) === 0 && num(dtx.l_dailyTool) === 0 ? 1 : 0);

  const rows: NativeRow[] = lingbaos.slice(0, 80).map((lb) => {
    const meta = LB_DATA[lb.lingbaoId];
    const attr0 = lb.randAttr[0];
    const attrDesc = attr0 ? `${LB_ATTR_TYPE[attr0.attrType] || `属性${attr0.attrType}`}+${attr0.attrValue}` : '—';
    return {
      id: `lb-${lb.lingbaoIndex}`,
      name: `${meta?.name || `灵宝#${lb.lingbaoId}`} [${LB_QUALITY_NAME[lb.quality] || lb.quality}]`,
      col1: `Lv.${lb.lingbaoLevel} · ${lb.lingbaoStar}星 · 战${lb.ability}`,
      col2: `${attrDesc} · ${lb.lock ? '已锁定' : '未锁定'}`,
      status: lb.heroIndex > 0 ? `已穿戴(守卫#${lb.heroIndex})` : '背包空闲',
    };
  });
  if (rows.length === 0) {
    rows.push({
      id: 'lb-summary',
      name: '神铸灵宝 & 自动穿戴',
      col1: `仙铸灵粹 ${lingcui} · 晶片 ${chip}`,
      col2: `未穿 金${freeGold}/紫${freePurple}/蓝${freeBlue}`,
      status: rPool.ok ? '已同步' : rPool.message,
    });
  }

  return {
    ok: num(rec(rPool.data).ecode) === 0 || rPool.ok,
    metrics: [
      { label: '仙铸灵粹 / 晶片', value: `${lingcui} / ${chip}`, tone: 'orange' },
      { label: '金/紫/蓝灵宝(未穿)', value: `${freeGold} / ${freePurple} / ${freeBlue}`, tone: 'accent' },
      { label: '金/紫/蓝灵宝(总计)', value: `${totalGold} / ${totalPurple} / ${totalBlue}` },
      { label: '今日免费神铸', value: `${freeDaily} 次`, tone: 'green' },
      { label: '总灵宝数量', value: `${lingbaos.length} 件` },
    ],
    rows,
  };
}

/** 1. 神铸灵宝抽奖（常驻 + 特选）与累抽领奖（1:1 还原 start1） */
export async function runLingbaoLottery(ctx: LingbaoContext, packaged = false): Promise<LingbaoRunResult> {
  const f = ctx.farm;
  let actions = 0;
  const notes: string[] = [];

  const xzActs = f.lingbaoNormalDraws || [];
  const txActs = f.lingbaoSpecialDraws || [];
  const amount = packaged ? Number : num;
  const succeeded = (d: Record<string, unknown>) => packaged ? d.ecode == 0 : num(d.ecode, 1) === 0;
  const lingcuiChoice = packaged ? Number(ctx.packageRule?.xzlb_lingcui_choice ?? 1) : num(f.lingbaoLingcuiChoice) || 1;
  const txPool = packaged ? (ctx.packageRule?.tx_szlb_pool ?? 1) as number | string : num(f.lingbaoSpecialPool) || 1;

  const catalog = ctx.magicPoolRewards?.lingbao;
  if (!catalog) return { ok: false, actions, summary: '缺少神铸灵宝活动配置' };
  const now = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  const txIsOpen = now >= catalog.special.start && now <= catalog.special.end;
  const rawCounts = packaged ? findLingbaoActivity(ctx)?.Rewardnum : undefined;
  const rewardCounts = Array.isArray(rawCounts) ? rawCounts : catalog.rewardCounts;
  const reachedTier = (total: unknown, requirement: unknown) => packaged && typeof total === 'string' && typeof requirement === 'string'
    ? total >= requirement : amount(total) >= Number(requirement);

  // 常驻池
  if (xzActs.length > 0 || f.lingbaoAutoLottery) {
    const rSz = await actpost(ctx, 'query', { act: 2291001 });
    actions++;
    if (rSz.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (!succeeded(rSz.data)) return { ok: false, actions, summary: '读取常驻神铸失败' };
    let vt2991 = amount(rSz.data.vt2991);
    const dailyTool = amount(rSz.data.dailyTool);
    const total = rSz.data.total;

    if ((xzActs.includes('免费一次') || f.lingbaoAutoLottery) && dailyTool === 0 && rSz.data.dailyTool != null) {
      const rFree = await actpost(ctx, 'exchange', { act: 2291002 });
      actions++;
      if (rFree.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      if (succeeded(rFree.data)) notes.push('常驻免费×1');
    }

    if (!txIsOpen || lingcuiChoice === 1) {
      if (xzActs.includes('神铸十次')) {
        let n10 = 0;
        while (vt2991 >= 10) {
          const r10 = await actpost(ctx, 'exchange', { act: 2291003, num: 10 });
          actions++;
          if (r10.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          if (!succeeded(r10.data)) break;
          vt2991 -= 10;
          n10++;
        }
        if (n10) notes.push(`常驻十连×${n10}`);
      }
      if (xzActs.includes('神铸一次')) {
        let n1 = 0;
        while (vt2991 >= 1) {
          const r1 = await actpost(ctx, 'exchange', { act: 2291003, num: 1 });
          actions++;
          if (r1.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          if (!succeeded(r1.data)) break;
          vt2991 -= 1;
          n1++;
        }
        if (n1) notes.push(`常驻单抽×${n1}`);
      }
    }

    if (xzActs.includes('领取累抽奖励')) {
      for (let i = rewardCounts.length - 1; i >= 0; i--) {
        if (reachedTier(total, rewardCounts[i])) {
          const rEx = await actpost(ctx, 'exchange', { act: 2291004, id: i + 1 });
          actions++;
          if (rEx.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          if (!succeeded(rEx.data)) break;
          notes.push(`常驻累抽#${i + 1}`);
        }
      }
    }
  }

  // 特选池
  if (txIsOpen) {
    const rTxProbe = await actpost(ctx, 'query', { act: 2288001 });
    actions++;
    if (rTxProbe.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (!succeeded(rTxProbe.data)) return { ok: false, actions, summary: '读取特选神铸失败' };
    if (!txActs.length && !f.lingbaoAutoLottery) return { ok: true, actions, summary: notes.join(' · ') || '特选期已检查' };
    // 原插件的特选池余额取自查询快照，抽取以服务端的失败回包为终止条件。
    let vt2991 = amount(rTxProbe.data.vt2991);
    const lDailyTool = amount(rTxProbe.data.l_dailyTool);
    const total = rTxProbe.data.total;

    const selection = await actpost(ctx, 'exchange', { act: 2288007, id: txPool });
    actions++;
    if (selection.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };

    if ((txActs.includes('免费一次') || f.lingbaoAutoLottery) && lDailyTool === 0 && rTxProbe.data.l_dailyTool != null) {
      const rFree = await actpost(ctx, 'exchange', { act: 2288002 });
      actions++;
      if (rFree.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      if (succeeded(rFree.data)) notes.push('特选免费×1');
    }

    if (lingcuiChoice === 2) {
      if (txActs.includes('神铸十次')) {
        let n10 = 0;
        while (vt2991 >= 10) {
          const r10 = await actpost(ctx, 'exchange', { act: 2288003, num: 10 });
          actions++;
          if (r10.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          if (!succeeded(r10.data)) break;
          if (!packaged) vt2991 -= 10;
          n10++;
        }
        if (n10) notes.push(`特选十连×${n10}`);
      }
      if (txActs.includes('神铸一次')) {
        let n1 = 0;
        while (vt2991 >= 1) {
          const r1 = await actpost(ctx, 'exchange', { act: 2288003, num: 1 });
          actions++;
          if (r1.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          if (!succeeded(r1.data)) break;
          if (!packaged) vt2991 -= 1;
          n1++;
        }
        if (n1) notes.push(`特选单抽×${n1}`);
      }
    }

    if (txActs.includes('领取累抽奖励')) {
      for (let i = rewardCounts.length - 1; i >= 0; i--) {
        if (reachedTier(total, rewardCounts[i])) {
          const rEx = await actpost(ctx, 'exchange', { act: 2288004, id: i + 1 });
          actions++;
          if (rEx.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          if (!succeeded(rEx.data)) break;
          notes.push(`特选累抽#${i + 1}`);
        }
      }
    }
  }

  ctx.noteAction('神铸灵宝抽奖');
  const summary = notes.length ? notes.join(' · ') : (txIsOpen ? '特选期已检查' : '常驻池已检查');
  ctx.log('farm', `[灵宝抽奖] ${summary}`);
  return { ok: true, actions, summary };
}

/** 2. 一键整理自动穿戴与替换灵宝（1:1 还原 dayManage 3 轮级联替换） */
export async function runLingbaoAutoEquip(
  ctx: LingbaoContext,
  forceRun = false,
  packaged = false,
): Promise<LingbaoRunResult> {
  const f = ctx.farm;
  const setorder = packaged ? Number(ctx.packageRule?.setorder ?? 1) : num(f.lingbaoReplaceOrder) || (f.lingbaoAutoEquip ? 30 : 1);
  const disabled = packaged ? !(ctx.packageRule?.setorder ?? 1) || setorder === 1 : !setorder || setorder === 1;
  if (!forceRun && disabled) {
    return { ok: true, actions: 0, summary: '自动穿戴未开启' };
  }
  const effectiveOrder = setorder === 1 ? 30 : setorder;
  if (!packaged) {
    return withMagicEquipment(ctx.cgi, () => equipRounds(ctx, effectiveOrder, false));
  }
  // The button checked timeLock before its pre-read. dayManage sets it
  // unconditionally, even if another admitted call has entered meanwhile.
  ctx.setPanelLock?.(true);
  try {
    const result = await withLingbaoEquipment(ctx, () => equipRounds(ctx, effectiveOrder, true));
    if (result.authExpired) ctx.setPanelLock?.(false);
    return result;
  } catch (error) {
    ctx.setPanelLock?.(false);
    throw error;
  }
}

/** 单件手动穿戴灵宝（INV-7：强制串行装备锁 + 穿前核验 + 穿后刷新快照） */
export function equipLingbaoOne(
  ctx: LingbaoContext,
  input: { lingbaoId: number; heroIndex: number; slot: number },
): Promise<LingbaoRunResult> {
  const { lingbaoId, heroIndex, slot } = input;
  if (!Number.isSafeInteger(lingbaoId) || lingbaoId <= 0 || !Number.isSafeInteger(heroIndex) || heroIndex <= 0
    || !Number.isSafeInteger(slot) || slot < 1 || slot > 12) {
    return Promise.resolve({ ok: false, actions: 0, summary: '灵宝编号、守卫编号或槽位无效' });
  }
  return withMagicEquipment(ctx.cgi, async () => {
    let actions = 0;
    const pool = await actpost(ctx, 'magicquery', { act: 2010058 });
    actions++;
    if (pool.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(pool.data.ecode, 1) !== 0) return { ok: false, actions, summary: String(pool.data.direction || pool.reply.message || '读取灵宝列表失败') };
    const { heroes, lingbaos } = parseManaPoolLingbaos(pool.data);
    updateLingbaoPanelCounts(ctx.cgi, lingbaos);
    const hero = heroes.find((h) => h.heroIndex === heroIndex);
    if (!hero) return { ok: false, actions, summary: `守卫 #${heroIndex} 不存在` };
    const lb = lingbaos.find((item) => item.lingbaoIndex === lingbaoId);
    if (!lb) return { ok: false, actions, summary: `灵宝 #${lingbaoId} 不存在` };
    if (lb.heroIndex > 0) return { ok: false, actions, summary: `灵宝 #${lingbaoId} 已穿戴在守卫 #${lb.heroIndex} 身上` };
    if (lb.place > 0 && lb.place !== slot) return { ok: false, actions, summary: `灵宝 #${lingbaoId} 槽位(${lb.place})与目标槽位(${slot})不匹配` };
    if (hero.lbList[slot - 1] > 0) return { ok: false, actions, summary: `守卫 #${heroIndex} 槽位 ${slot} 已有灵宝 #${hero.lbList[slot - 1]}，请先卸下` };

    const up = await actpost(ctx, 'magicexchange', { act: 2010092, heroindex: heroIndex, index: lb.lingbaoIndex });
    actions++;
    if (up.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(up.data.ecode, 1) !== 0) {
      return { ok: false, actions, summary: String(up.data.direction || up.reply.message || '穿戴灵宝失败') };
    }
    const refreshed = await actpost(ctx, 'magicquery', { act: 2010058 });
    actions++;
    if (refreshed.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(refreshed.data.ecode, 1) === 0) {
      updateLingbaoPanelCounts(ctx.cgi, parseManaPoolLingbaos(refreshed.data).lingbaos);
    }
    ctx.noteAction(`穿戴灵宝#${lb.lingbaoIndex}`);
    const summary = `已将灵宝 #${lb.lingbaoIndex} 穿戴到守卫 #${heroIndex} 槽位 ${slot}`;
    ctx.log('farm', `[灵宝穿戴] ${summary}`);
    return { ok: true, actions, summary };
  });
}

/** 单件手动卸下灵宝（INV-7：强制串行装备锁 + 卸前核验 + 卸后刷新快照） */
export function unequipLingbaoOne(
  ctx: LingbaoContext,
  input: { lingbaoId: number },
): Promise<LingbaoRunResult> {
  const { lingbaoId } = input;
  if (!Number.isSafeInteger(lingbaoId) || lingbaoId <= 0) {
    return Promise.resolve({ ok: false, actions: 0, summary: '灵宝编号无效' });
  }
  return withMagicEquipment(ctx.cgi, async () => {
    let actions = 0;
    const pool = await actpost(ctx, 'magicquery', { act: 2010058 });
    actions++;
    if (pool.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(pool.data.ecode, 1) !== 0) return { ok: false, actions, summary: String(pool.data.direction || pool.reply.message || '读取灵宝列表失败') };
    const { lingbaos } = parseManaPoolLingbaos(pool.data);
    updateLingbaoPanelCounts(ctx.cgi, lingbaos);
    const lb = lingbaos.find((item) => item.lingbaoIndex === lingbaoId);
    if (!lb) return { ok: false, actions, summary: `灵宝 #${lingbaoId} 不存在` };
    if (lb.heroIndex <= 0) return { ok: false, actions, summary: `灵宝 #${lingbaoId} 当前未穿戴` };

    const down = await actpost(ctx, 'magicexchange', { act: 2010093, index: lb.lingbaoIndex });
    actions++;
    if (down.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(down.data.ecode, 1) !== 0) {
      return { ok: false, actions, summary: String(down.data.direction || down.reply.message || '卸下灵宝失败') };
    }
    const refreshed = await actpost(ctx, 'magicquery', { act: 2010058 });
    actions++;
    if (refreshed.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(refreshed.data.ecode, 1) === 0) {
      updateLingbaoPanelCounts(ctx.cgi, parseManaPoolLingbaos(refreshed.data).lingbaos);
    }
    ctx.noteAction(`卸下灵宝#${lb.lingbaoIndex}`);
    const summary = `已卸下守卫 #${lb.heroIndex} 的灵宝 #${lb.lingbaoIndex}`;
    ctx.log('farm', `[灵宝卸下] ${summary}`);
    return { ok: true, actions, summary };
  });
}

async function equipRounds(ctx: LingbaoContext, effectiveOrder: number, packaged: boolean): Promise<LingbaoRunResult> {
  const f = ctx.farm;
  const list = ctx.packageRule?.setindex_list;
  const specifiedList = packaged ? (Array.isArray(list) ? list : []) : parseHeroIndices(f.lingbaoHeroIndices);
  const storedOrder = packaged ? ctx.packageRule?.setorder : undefined;

  let actions = 0;
  let equipped = 0;
  let unequipped = 0;
  async function exchange(operation: '穿戴' | '卸下', data: Record<string, number>) {
    try {
      const result = await actpost(ctx, 'magicexchange', data);
      if (packaged && !result.reply.authExpired && result.data.ecode !== 0) {
        ctx.log('farm', `${operation}失败: ${result.data.direction || '未知错误'}`);
      }
      return result;
    } catch (error) {
      if (!packaged || error instanceof AutomaticWorkSuspended || error instanceof LingbaoCooldown) throw error;
      ctx.log('farm', String(error));
      return undefined;
    }
  }

  for (let kk = 0; kk < 3; kk++) {
    const rPool = await actpost(ctx, 'magicquery', { act: 2010058 });
    actions++;
    if (rPool.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (packaged ? rPool.data.ecode !== 0 : num(rPool.data.ecode, 1) !== 0) {
      // This original early return performs no lock assignment.
      return { ok: false, actions, summary: String(rPool.data.direction || rPool.reply.message) };
    }

    const { heroes, lingbaos } = packaged ? parsePackagePool(rPool.data) : parseManaPoolLingbaos(rPool.data);
    let selectHeroes: HeroItem[] = [];
    if (effectiveOrder === 2 && specifiedList.length > 0) {
      for (const hIdx of specifiedList) {
        const h = heroes.find((x) => x.heroIndex == hIdx);
        if (!h) {
          ctx.setPanelLock?.(false);
          ctx.log('farm', `[灵宝自动穿戴] 指定的守卫序号[${hIdx}]不存在`);
          return { ok: false, actions, summary: `守卫序号 ${hIdx} 不存在` };
        }
        selectHeroes.push(h);
      }
    } else if (effectiveOrder > 2) {
      selectHeroes = heroes.filter(({ heroLevel }) =>
        typeof heroLevel === 'string' && typeof storedOrder === 'string'
          ? heroLevel >= storedOrder
          : Number(heroLevel) >= effectiveOrder);
    }

    for (const hero of selectHeroes) {
      for (let j = 0; j < hero.lbList.length; j++) {
        const candidates = lingbaos
          .filter((a) => a.place == j + 1 && a.heroIndex == 0)
          .sort(compareLingbaos);
        for (const newlb of candidates) {
          if (newlb.heroIndex != 0) continue;
          if (hero.lbList[j] > 0) {
            const oldlb = lingbaos.find((a) => a.lingbaoIndex === hero.lbList[j]);
            if (oldlb && shouldReplace(ctx, oldlb, newlb) && (!packaged || oldlb.randAttr?.[0] != null)) {
              const rDown = await exchange('卸下', {
                act: 2010093,
                index: oldlb.lingbaoIndex,
              });
              actions++;
              if (!rDown) continue;
              if (rDown.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
              if (packaged ? rDown.data.ecode === 0 : num(rDown.data.ecode, 1) === 0) {
                oldlb.heroIndex = 0;
                hero.lbList[j] = 0;
                unequipped++;
              }
            }
          }
          if (hero.lbList[j] === 0 && (!packaged || newlb.randAttr?.[0] != null)) {
            const rUp = await exchange('穿戴', {
              act: 2010092,
              heroindex: hero.heroIndex,
              index: newlb.lingbaoIndex,
            });
            actions++;
            if (!rUp) continue;
            if (rUp.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
            if (packaged ? rUp.data.ecode === 0 : num(rUp.data.ecode, 1) === 0) {
              hero.lbList[j] = newlb.lingbaoIndex;
              newlb.heroIndex = hero.heroIndex;
              equipped++;
            }
          }
        }
      }
    }
  }

  if (!packaged && (equipped > 0 || unequipped > 0)) {
    const verify = await actpost(ctx, 'magicquery', { act: 2010058 });
    actions++;
    if (verify.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(verify.data.ecode, 1) === 0) {
      updateLingbaoPanelCounts(ctx.cgi, parseManaPoolLingbaos(verify.data).lingbaos);
    }
  }
  ctx.noteAction('灵宝一键整理');
  if (packaged) {
    ctx.markPanelChanged?.();
    ctx.setPanelLock?.(false);
  }
  const summary = `穿戴 ${equipped} 件 · 卸下替换 ${unequipped} 件`;
  ctx.log('farm', `[灵宝自动穿戴] ${summary}`);
  return { ok: true, actions, summary };
}
