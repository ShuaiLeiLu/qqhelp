import { withAccountKeyedLock, withPastureTreasury } from '../nativeLocks.js';
/**
 * 原生模块：牧场家族任务、商店与联动精灵日常
 * 严格忠实官方 {!mc} 与 {!nc} CGI 协议（含腾讯官方字段拼写 sponorShip / tooId / draw_id）：
 *  - {!mc}cgi_pasture_family { act: 'index' | 'sign' (id:1普通/2粮票) | 'task' (query/exchange, draw_id) | 'shop' (query/exchange, draw_id) }
 *  - {!mc}cgi_pasture_altas_fudai { type, num }（开启牧场福袋）
 *  - {!mc}cgi_pasture_sprite_garden { act: 'mod_vip', opt: 3 }（0级领主每日礼）& { act: 'taskindex' | 'taskdraw' | 'taskex' }（月度福利）
 *  - {!mc}cgi_pasture_sprite { act: 'goldfield', opt: 6(收)|2(普通升)|4(加速升) }（金钻树）& { act: 'play' | 'upgrade' | 'upqz' | 'newpk' | 'pkgift' }
 *  - {!mc}cgi_pasture_multiperforme { act: 'sponorShip', Id: 1(查)|3(收) }（赞助箱）& { act: 'dailyMission', missionId? }（表演场日常任务）
 *  - {!mc}cgi_pasture_performe { act: 'wareHouse', Id: 3, tooId, num }（售出赞助箱物品）& { act: 'bilityUp', spId, Id }（能力提升）
 *  - {!mc}cgi_pasture_kingdoms_activity { act: 'a17index'/'a17draw' (精灵宝库) | 'a22index'/'a22draw' (奇幻商店) | 'a16*' (收获时光) | 'a20*' (精灵奇遇) }
 *  - {!mc}cgi_pasture_kingdoms { act: 'modshop', opt: 2, shopid: 5, num: 1, index }（精灵商店 523..536）
 *  - {!mc}cgi_pasture_sprite_battle { act: 'arena_index' | 'arena_match' | 'arena_pk' | 'arena_opt' | 'arena_reward' }（竞技排位赛）
 */
import type { CgiReply } from '../../qq/cgi.js';
import type { SharedActivityClaims } from '../nativeContracts.js';
import type { NativeModuleContext, NativeMetric, NativeRow } from '../nativeSubsystems.js';

export type RanchFamilyActionKey =
  | 'goldTree' | 'lordGift' | 'dailyGift' | 'feed' | 'levelUp' | 'train' | 'play'
  | 'culture' | 'upgradeAbility' | 'familyTasks' | 'league' | 'rankMatch'
  | 'rankRewards' | 'familyBattle' | 'battleReward' | 'battleLike';

export interface RanchFamilyRulesConfig {
  hours?: number[];
  openLuckyBagIds?: number[];
  releaseSpriteIds?: number[];
  homeSpriteIds?: number[];
  awaySpriteIds?: number[];
  actions?: Partial<Record<RanchFamilyActionKey, boolean>>;
}

export type RanchFamilyContext = Pick<
  NativeModuleContext,
  'qq' | 'uId' | 'cgi' | 'ranch' | 'log' | 'noteAction' | 'onAuthExpired'
> & {
  accountId?: number;
  claims?: SharedActivityClaims;
  ranchFamilyRules?: RanchFamilyRulesConfig;
  warehouseSellKeep?: number;
  nowSec?: () => number;
};

interface RanchFamilyRuntimeState {
  signedDay: string;
  noFamilyUntil: number;
}

const NO_FAMILY_COOLDOWN_SEC = 6 * 3600;
const NO_FAMILY_RE = /没有加入家族|未加入家族|还未加入家族|无家族/;
const ALREADY_SIGNED_RE = /已经签过到|已签到|重复签到/;
const ranchFamilyRuntime = new Map<string, RanchFamilyRuntimeState>();

function familyAccountKey(ctx: RanchFamilyContext): string {
  return String(ctx.accountId ?? (ctx.uId || ctx.qq));
}

function familyNowSec(ctx: RanchFamilyContext): number {
  return ctx.nowSec ? ctx.nowSec() : Math.floor(Date.now() / 1000);
}

function beijingDay(nowSec: number): string {
  return new Date((nowSec + 8 * 3600) * 1000).toISOString().slice(0, 10);
}

function familyState(ctx: RanchFamilyContext): RanchFamilyRuntimeState {
  const key = familyAccountKey(ctx);
  let state = ranchFamilyRuntime.get(key);
  if (!state) {
    state = { signedDay: '', noFamilyUntil: 0 };
    ranchFamilyRuntime.set(key, state);
  }
  return state;
}

export function resetRanchFamilyRuntimeState(accountKey?: string | number): void {
  if (accountKey === undefined) ranchFamilyRuntime.clear();
  else ranchFamilyRuntime.delete(String(accountKey));
}

export const SPRITE_SHOP_ITEMS: Array<{ value: number; label: string }> = [
  { value: 523, label: '普通精灵玩具x3[金钻]' },
  { value: 524, label: '初级进修辅导书x1[金钻VIP]' },
  { value: 535, label: '初级进修辅导书x3[人气]' },
  { value: 525, label: '精灵升级药水(小)x5[金钻]' },
  { value: 536, label: '花园精华x3[金币]' },
  { value: 528, label: '花园精华x3[金钻]' },
  { value: 526, label: '小鱼苗x5[金钻]' },
  { value: 527, label: '宠物时代x5[金钻]' },
  { value: 529, label: '星辉硬币x1[奇遇币]' },
  { value: 530, label: '小鱼苗x5[奇遇币]' },
  { value: 531, label: '宠物时代x5[奇遇币]' },
  { value: 532, label: '精灵升级药水(小)x10[奇遇币]' },
  { value: 533, label: '普通精灵玩具x5[奇遇币]' },
  { value: 534, label: '花园精华x5[奇遇币]' },
];

export const MONTH_WELFARE_ITEMS: Array<{ value: number; label: string; price: number }> = [
  { value: 1, label: 'SS随机精灵x1[1000]', price: 1000 },
  { value: 2, label: '高级技能书x1[150]', price: 150 },
  { value: 3, label: '小鱼苗x100[600]', price: 600 },
  { value: 4, label: '萌宠时代x100[600]', price: 600 },
  { value: 5, label: '高级训练糖果x50[300]', price: 300 },
];

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));
const rec = (v: unknown): Record<string, unknown> =>
  v && typeof v === 'object' ? (v as Record<string, unknown>) : {};
const num = (v: unknown, def = 0): number => {
  const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
  return Number.isFinite(n) ? n : def;
};
const arr = (v: unknown): Array<Record<string, unknown>> =>
  Array.isArray(v) ? v.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object')) : [];

function parseCsvList(raw: string): string[] {
  return String(raw || '')
    .split(/[,，;；\s]+/)
    .map((s) => s.trim())
    .filter(Boolean);
}

function parseIntList(raw: string): number[] {
  return parseCsvList(raw)
    .map((s) => parseInt(s, 10))
    .filter((n) => Number.isFinite(n) && n > 0);
}

export interface RanchFamilyRunResult {
  ok: boolean;
  authExpired?: boolean;
  actions: number;
  summary: string;
}

/** 查询牧场家族实时快照（主页 + 任务列表 + 商店商品） */
export async function fetchRanchFamilySnapshot(ctx: RanchFamilyContext): Promise<{
  ok: boolean;
  authExpired?: boolean;
  message?: string;
  metrics: NativeMetric[];
  rows: NativeRow[];
}> {
  const [rFam, rTask, rShop] = await Promise.all([
    ctx.cgi.callShark('mc', 'cgi_pasture_family', { act: 'index' }),
    ctx.cgi.callShark('mc', 'cgi_pasture_family', { act: 'task', task_type: 'query' }),
    ctx.cgi.callShark('mc', 'cgi_pasture_family', { act: 'shop', shop_type: 'query' }),
  ]);
  if ([rFam, rTask, rShop].some((x) => x.authExpired)) {
    ctx.onAuthExpired('授权已过期');
    return { ok: false, authExpired: true, message: '授权已过期', metrics: [], rows: [] };
  }

  const df = rec(rFam.data);
  const dtk = rec(rTask.data);
  const dsh = rec(rShop.data);
  const famName = String(df.name ?? df.familyName ?? rec(df.family).name ?? '牧场家族');
  const contrib = num(rec(df.my).contribution ?? df.contribution ?? df.point ?? df.money ?? dsh.point);
  const tasks = arr(dtk.task ?? dtk.tasks ?? dtk.list);
  const shopItems = arr(dsh.gifts ?? dsh.goods ?? dsh.shop ?? dsh.items ?? dsh.list);

  const rows: NativeRow[] = [];
  for (let i = 0; i < tasks.length; i++) {
    const t = tasks[i];
    const drawId = num(t.draw_id ?? t.drawid ?? t.id ?? i + 1);
    const cur = num(t.compeleted_num ?? t.cur ?? t.num ?? t.progress);
    const max = num(t.needNum ?? t.max ?? t.target ?? t.limit, 1);
    const status = t.bit == null ? num(t.status) : num(t.bit) ? 3 : cur >= max ? 2 : 0;
    rows.push({
      id: `mft-${drawId}`,
      name: String(t.taskName ?? t.name ?? t.title ?? t.desc ?? `家族任务 #${drawId}`),
      col1: `${cur}/${max}`,
      col2: String(t.reward ?? t.desc ?? '家族贡献/奖励'),
      status: status === 2 ? '可领取' : status === 3 ? '已领取' : '进行中',
      action: { label: '领取', actionId: 'task_claim', disabled: status !== 2, payload: { id: drawId } },
    });
  }
  for (let i = 0; i < shopItems.length; i++) {
    const s = shopItems[i];
    const drawId = num(s.drawid ?? s.draw_id ?? s.id ?? i + 1);
    rows.push({
      id: `mfs-${drawId}`,
      name: `商店 · ${String(s.name ?? s.goodsName ?? `商品#${drawId}`)}`,
      col1: `需 ${num(s.price ?? s.cost ?? (Array.isArray(dsh.conf) ? dsh.conf[i] : 0))} 贡献`,
      col2: `限购 ${num(s.left ?? s.limit) || '-'}`,
      status: '商店兑换',
      action: { label: '兑换', actionId: 'shop_buy', payload: { id: drawId } },
    });
  }
  if (rows.length === 0) {
    rows.push(
      {
        id: 'mf-sign',
        name: `${famName} · 家族签到`,
        col1: ctx.ranch.mcFamilySignMode === 'ticket' ? '粮票签到(id=2)' : '普通签到(id=1)',
        col2: 'cgi_pasture_family act=sign',
        status: rFam.ok ? '已同步' : rFam.message,
        action: { label: '立即签到', actionId: 'sign' },
      },
      {
        id: 'mf-sponsor',
        name: '精灵表演场赞助箱 & 每日活跃礼',
        col1: 'sponorShip + dailyMission',
        col2: '收取赞助箱、领取表演场任务和累计活跃点奖励',
        status: '可执行',
        action: { label: '收取领奖', actionId: 'sponsor_and_daily' },
      },
    );
  }

  return {
    ok: rFam.ok || rTask.ok,
    metrics: [
      { label: '牧场家族', value: famName },
      { label: '家族贡献', value: contrib.toLocaleString(), tone: 'accent' },
      { label: '家族任务', value: `${tasks.length} 项`, tone: 'orange' },
      { label: '签到方式', value: ctx.ranch.mcFamilySignMode === 'ticket' ? '粮票签到' : '普通签到', tone: 'green' },
    ],
    rows,
  };
}

/** 1. 牧场家族签到 (id: 1=普通, 2=粮票)；支持当日已签/无家族冷却跳过，手动触发时可 force 强制请求 */
export async function runRanchFamilySign(
  ctx: RanchFamilyContext,
  opts?: { force?: boolean },
): Promise<RanchFamilyRunResult> {
  const now = familyNowSec(ctx);
  const today = beijingDay(now);
  const state = familyState(ctx);
  if (!opts?.force) {
    if (state.noFamilyUntil > now) {
      return { ok: true, actions: 0, summary: '未加入家族（冷却跳过）' };
    }
    if (state.signedDay === today) {
      return { ok: true, actions: 0, summary: '今日已签到（已跳过）' };
    }
  }
  const signId = ctx.ranch.mcFamilySignMode === 'ticket' ? 2 : 1;
  const r = await ctx.cgi.callShark('mc', 'cgi_pasture_family', { act: 'sign', id: signId });
  if (r.authExpired) {
    ctx.onAuthExpired(r.message);
    return { ok: false, authExpired: true, actions: 1, summary: '授权已过期' };
  }
  if (r.banUntil || r.freqCooldownUntil) return { ok: false, actions: 1, summary: r.message };
  const d = rec(r.data);
  const ok = num(d.ecode, 1) === 0 || num(d.code) === 1;
  const msg = String(d.direction || r.message || '');
  if (ok || ALREADY_SIGNED_RE.test(msg)) {
    state.signedDay = today;
    state.noFamilyUntil = 0;
  } else if (NO_FAMILY_RE.test(msg)) {
    state.noFamilyUntil = now + NO_FAMILY_COOLDOWN_SEC;
  }
  const summary = ok ? `${signId === 2 ? '粮票' : '普通'}签到成功` : (msg || '已签到');
  ctx.log('ranch', `[牧场家族·签到] ${summary}`);
  ctx.noteAction('牧场家族签到');
  return { ok, actions: 1, summary };
}

/** 2. 牧场家族任务奖励领取 (task_type=exchange, draw_id) */
export async function runRanchFamilyTasks(
  ctx: RanchFamilyContext,
  singleDrawId?: number,
): Promise<RanchFamilyRunResult> {
  let actions = 0;
  let claimed = 0;
  if (singleDrawId && singleDrawId > 0) {
    const r = await ctx.cgi.callShark('mc', 'cgi_pasture_family', {
      act: 'task',
      task_type: 'exchange',
      draw_id: singleDrawId,
    });
    actions++;
    if (r.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(rec(r.data).ecode, 1) === 0) claimed++;
    return { ok: claimed > 0, actions, summary: claimed ? `领取任务#${singleDrawId}成功` : String(rec(r.data).direction || '未达条件') };
  }

  const now = familyNowSec(ctx);
  const state = familyState(ctx);
  if (state.noFamilyUntil > now) {
    return { ok: true, actions: 0, summary: '未加入家族（冷却跳过）' };
  }

  const rQ = await ctx.cgi.callShark('mc', 'cgi_pasture_family', { act: 'task', task_type: 'query' });
  actions++;
  if (rQ.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  const qMsg = String(rec(rQ.data).direction || rQ.message || '');
  if (NO_FAMILY_RE.test(qMsg)) {
    state.noFamilyUntil = now + NO_FAMILY_COOLDOWN_SEC;
    return { ok: true, actions, summary: qMsg };
  }
  const tasks = arr(rec(rQ.data).task ?? rec(rQ.data).tasks ?? rec(rQ.data).list);
  for (let i = 0; i < tasks.length; i++) {
    const t = tasks[i];
    const drawId = num(t.draw_id ?? t.drawid ?? t.id ?? i + 1);
    const status = num(t.status);
    if (t.bit != null ? num(t.bit) === 0 && num(t.compeleted_num) >= num(t.needNum, 1) : status === 2 || (num(t.cur) >= num(t.max, 1) && status !== 3)) {
      const rEx = await ctx.cgi.callShark('mc', 'cgi_pasture_family', {
        act: 'task',
        task_type: 'exchange',
        draw_id: drawId,
      });
      actions++;
      if (rEx.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      if (num(rec(rEx.data).ecode, 1) === 0) claimed++;
      await sleep(200);
    }
  }
  ctx.noteAction('牧场家族任务');
  const summary = `检查 ${tasks.length} 项任务 · 领取 ${claimed} 项`;
  ctx.log('ranch', `[牧场家族·任务] ${summary}`);
  return { ok: true, actions, summary };
}

/** 3. 牧场家族商店按名称或指定 draw_id 自动兑换 */
export async function runRanchFamilyShop(
  ctx: RanchFamilyContext,
  singleDrawId?: number,
): Promise<RanchFamilyRunResult> {
  let actions = 0;
  let bought = 0;
  if (singleDrawId && singleDrawId > 0) {
    const r = await ctx.cgi.callShark('mc', 'cgi_pasture_family', {
      act: 'shop',
      shop_type: 'exchange',
      draw_id: singleDrawId,
    });
    actions++;
    if (r.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(rec(r.data).ecode, 1) === 0) bought++;
    return { ok: bought > 0, actions, summary: bought ? `兑换商品#${singleDrawId}成功` : String(rec(r.data).direction || '兑换失败') };
  }

  const wantedNames = parseCsvList(ctx.ranch.mcFamilyShopItems);
  if (wantedNames.length === 0) return { ok: true, actions: 0, summary: '未配置商店兑换物品' };

  const now = familyNowSec(ctx);
  const state = familyState(ctx);
  if (state.noFamilyUntil > now) {
    return { ok: true, actions: 0, summary: '未加入家族（冷却跳过）' };
  }

  const rQ = await ctx.cgi.callShark('mc', 'cgi_pasture_family', { act: 'shop', shop_type: 'query' });
  actions++;
  if (rQ.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  const qMsg = String(rec(rQ.data).direction || rQ.message || '');
  if (NO_FAMILY_RE.test(qMsg)) {
    state.noFamilyUntil = now + NO_FAMILY_COOLDOWN_SEC;
    return { ok: true, actions, summary: qMsg };
  }
  const goods = arr(rec(rQ.data).gifts ?? rec(rQ.data).goods ?? rec(rQ.data).shop ?? rec(rQ.data).list);
  for (const [i, g] of goods.entries()) {
    const gName = String(g.name ?? g.goodsName ?? '');
    const drawId = num(g.drawid ?? g.draw_id ?? g.id ?? i + 1);
    if (!drawId || !wantedNames.some((w) => gName.includes(w))) continue;
    const rEx = await ctx.cgi.callShark('mc', 'cgi_pasture_family', {
      act: 'shop',
      shop_type: 'exchange',
      draw_id: drawId,
    });
    actions++;
    if (rEx.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(rec(rEx.data).ecode, 1) === 0) bought++;
    await sleep(250);
  }
  ctx.noteAction('牧场家族商店');
  const summary = `按名称匹配兑换 ${bought} 件`;
  ctx.log('ranch', `[牧场家族·商店] ${summary}`);
  return { ok: true, actions, summary };
}

export interface PerformWarehouseSellOptions {
  accountKey: string | number;
  cgi: Pick<NativeModuleContext['cgi'], 'callShark'>;
  uIdx: string;
  keep?: number;
  itemIds?: readonly number[];
  onAuthExpired?: (message: string) => void;
  log?: (message: string) => void;
}

export interface PerformWarehouseSellResult {
  ok: boolean;
  authExpired?: boolean;
  actions: number;
  soldItems: number;
  soldQuantity: number;
  summary: string;
}

/**
 * INV-6：表演场仓库道具出售共用唯一账号级串行锁与保留量判定（原生牧场 / 牧场家族 / 精灵合集共用）。
 * 每次进入锁内重新读取当前仓库库存，严格确保不重复卖出且剩余库存不低于 keep 保留量。
 */
export function sellPerformWarehouseItems(opts: PerformWarehouseSellOptions): Promise<PerformWarehouseSellResult> {
  return withAccountKeyedLock('ranch:performWarehouse', String(opts.accountKey), async () => {
    const reserve = Math.max(0, Math.floor(Number(opts.keep ?? 0) || 0));
    const filterSet = opts.itemIds && opts.itemIds.length > 0 ? new Set(opts.itemIds) : null;
    let actions = 0;
    let soldItems = 0;
    let soldQuantity = 0;

    const rQuery = await opts.cgi.callShark('mc', 'cgi_pasture_performe', {
      act: 'queryWarehouse',
      uIdx: opts.uIdx,
      appid: 358,
    });
    actions++;
    if (rQuery.authExpired) {
      opts.onAuthExpired?.(rQuery.message);
      return { ok: false, authExpired: true, actions, soldItems, soldQuantity, summary: '授权已过期' };
    }
    if (rQuery.banUntil || rQuery.freqCooldownUntil) {
      return { ok: false, actions, soldItems, soldQuantity, summary: rQuery.message };
    }
    const dw = rec(rQuery.data);
    let items = arr(dw.list ?? dw.items ?? dw.warehouse ?? dw.tools);
    if (items.length === 0) {
      const rAlt = await opts.cgi.callShark('mc', 'cgi_pasture_performe', {
        act: 'wareHouse',
        Id: 1,
        uIdx: opts.uIdx,
        appid: 358,
      });
      actions++;
      if (rAlt.authExpired) {
        opts.onAuthExpired?.(rAlt.message);
        return { ok: false, authExpired: true, actions, soldItems, soldQuantity, summary: '授权已过期' };
      }
      if (rAlt.banUntil || rAlt.freqCooldownUntil) {
        return { ok: false, actions, soldItems, soldQuantity, summary: rAlt.message };
      }
      const da = rec(rAlt.data);
      items = arr(da.list ?? da.items ?? da.warehouse ?? da.tools);
    }

    for (const item of items) {
      const toolId = num(item.tooId ?? item.toolId ?? item.id ?? item.tId);
      const count = num(item.num ?? item.count ?? item.amount);
      if (toolId <= 0 || count <= reserve) continue;
      if (filterSet && !filterSet.has(toolId)) continue;
      const sellNum = count - reserve;
      const rSell = await opts.cgi.callShark('mc', 'cgi_pasture_performe', {
        act: 'wareHouse',
        Id: 3,
        tooId: toolId,
        num: sellNum,
        uIdx: opts.uIdx,
        appid: 358,
      });
      actions++;
      if (rSell.authExpired) {
        opts.onAuthExpired?.(rSell.message);
        return { ok: false, authExpired: true, actions, soldItems, soldQuantity, summary: '授权已过期' };
      }
      if (rSell.banUntil || rSell.freqCooldownUntil) {
        return { ok: false, actions, soldItems, soldQuantity, summary: rSell.message };
      }
      if (num(rec(rSell.data).ecode, 1) === 0) {
        soldItems++;
        soldQuantity += sellNum;
      }
    }

    const summary = soldItems > 0
      ? `售出表演场道具 ${soldItems} 种（共 ${soldQuantity} 件，保留 ${reserve}）`
      : `表演场仓库无超保留量(${reserve})可售道具`;
    opts.log?.(`[表演场仓库] ${summary}`);
    return { ok: true, actions, soldItems, soldQuantity, summary };
  });
}

/** 独立动作：开启牧场福袋（350–353 或虚拟道具中的牧场福袋） */
export async function runRanchFamilyOpenFudai(ctx: RanchFamilyContext): Promise<RanchFamilyRunResult> {
  let actions = 0;
  let opened = 0;
  const rVt = await ctx.cgi.callShark('nc', 'cgi_farm_get_virtualtools', { appid: 358 });
  actions++;
  if (rVt.authExpired) {
    ctx.onAuthExpired(rVt.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  if (rVt.banUntil || rVt.freqCooldownUntil) return { ok: false, actions, summary: rVt.message };

  const rawData = rec(rVt.data);
  const vtList = arr(rawData.virtualtool ?? rawData.list ?? rawData.tools ?? rVt.data);
  const configuredIds = ctx.ranchFamilyRules?.openLuckyBagIds?.length
    ? ctx.ranchFamilyRules.openLuckyBagIds
    : parseIntList(ctx.ranch.mcLuckyBagIds);
  const idFilter = configuredIds.length > 0 ? new Set(configuredIds) : null;

  for (const item of vtList) {
    const id = num(item.id ?? item.tId);
    const idStr = String(item.id ?? item.tId ?? '');
    const cnt = num(item.num ?? item.amount);
    if (cnt <= 0) continue;
    const isFudaiId = id >= 350 && id <= 353;
    const isNamedFudai = /福袋/.test(String(item.name ?? ''));
    if (idFilter ? !idFilter.has(id) : !isFudaiId && !isNamedFudai) continue;
    const batch = Math.min(cnt, 10);
    const fudaiType = isFudaiId ? id - 350 : Number(idStr.slice(-1));
    if (!Number.isFinite(fudaiType) || fudaiType < 0) continue;
    const rFd = await ctx.cgi.callShark('mc', 'cgi_pasture_altas_fudai', {
      type: fudaiType,
      num: batch,
    });
    actions++;
    if (rFd.authExpired) {
      ctx.onAuthExpired(rFd.message);
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    if (rFd.banUntil || rFd.freqCooldownUntil) return { ok: false, actions, summary: rFd.message };
    if (num(rec(rFd.data).ecode, 1) === 0) opened += batch;
  }

  ctx.noteAction('开启牧场福袋');
  const summary = opened > 0 ? `开启牧场福袋 ×${opened}` : '无可开启的牧场福袋';
  ctx.log('ranch', `[牧场家族·福袋] ${summary}`);
  return { ok: true, actions, summary };
}

/** 独立动作：收取表演场赞助箱（可选按 INV-6 锁售出富余道具）并领取表演场每日活跃礼 */
export async function runRanchFamilySponsorAndDaily(
  ctx: RanchFamilyContext,
  opts?: { sellWarehouse?: boolean; keep?: number },
): Promise<RanchFamilyRunResult> {
  let actions = 0;
  const notes: string[] = [];

  const rCheck = await ctx.cgi.callShark('mc', 'cgi_pasture_multiperforme', { act: 'sponorShip', Id: 1 });
  actions++;
  if (rCheck.authExpired) {
    ctx.onAuthExpired(rCheck.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  if (rCheck.banUntil || rCheck.freqCooldownUntil) return { ok: false, actions, summary: rCheck.message };

  const rClaim = await ctx.cgi.callShark('mc', 'cgi_pasture_multiperforme', { act: 'sponorShip', Id: 3 });
  actions++;
  if (rClaim.authExpired) {
    ctx.onAuthExpired(rClaim.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  if (rClaim.banUntil || rClaim.freqCooldownUntil) return { ok: false, actions, summary: rClaim.message };
  if (num(rec(rClaim.data).ecode, 1) === 0) notes.push('赞助箱✓');

  if (opts?.sellWarehouse ?? ctx.ranch.spriteAutoSellWarehouse) {
    const sold = await sellPerformWarehouseItems({
      accountKey: ctx.accountId ?? (ctx.uId || ctx.qq),
      cgi: ctx.cgi,
      uIdx: ctx.qq,
      keep: opts?.keep ?? ctx.warehouseSellKeep ?? 0,
      onAuthExpired: ctx.onAuthExpired,
      log: (msg) => ctx.log('ranch', msg),
    });
    actions += sold.actions;
    if (sold.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (!sold.ok) return { ok: false, actions, summary: sold.summary };
    if (sold.soldItems > 0) notes.push(`售道具×${sold.soldQuantity}`);
  }

  const rDm = await ctx.cgi.callShark('mc', 'cgi_pasture_multiperforme', { act: 'dailyMission' });
  actions++;
  if (rDm.authExpired) {
    ctx.onAuthExpired(rDm.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  if (rDm.banUntil || rDm.freqCooldownUntil) return { ok: false, actions, summary: rDm.message };
  const missions = arr(rec(rDm.data).missions ?? rec(rDm.data).list);
  for (const m of missions) {
    const mid = num(m.missionId ?? m.id);
    if (mid > 0 && num(m.status) === 1) {
      const rMid = await ctx.cgi.callShark('mc', 'cgi_pasture_multiperforme', { act: 'dailyMission', missionId: mid });
      actions++;
      if (rMid.authExpired) {
        ctx.onAuthExpired(rMid.message);
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      }
    }
  }
  for (let i = 1; i <= 5; i++) {
    const rEx = await ctx.cgi.callShark('nc', 'exchange', { act: 2179002, id: i });
    actions++;
    if (rEx.authExpired) {
      ctx.onAuthExpired(rEx.message);
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
  }
  notes.push('表演场活跃礼✓');

  ctx.noteAction('赞助箱与表演场活跃');
  const summary = notes.join(' · ');
  ctx.log('ranch', `[牧场家族·赞助箱] ${summary}`);
  return { ok: true, actions, summary };
}

/** 4. 牧场福袋开启 + 赞助箱收取售出 + 领主礼 + 金钻树 + 表演场每日活跃 + 精灵宝库/奇幻/商店/月度福利/竞技排位 */
export async function runRanchFamilyCompanionSuite(ctx: RanchFamilyContext): Promise<RanchFamilyRunResult> {
  let stopped: CgiReply | undefined;
  let requests = 0;
  const request: NativeModuleContext['cgi']['callShark'] = async (...args) => {
    requests++;
    const reply = await ctx.cgi.callShark(...args);
    if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil) {
      stopped = reply;
      throw new Error(reply.message);
    }
    return reply;
  };
  try {
    const summary = await runCompanions(ctx, request);
    return { ok: true, actions: requests, summary };
  } catch (error) {
    if (!stopped) throw error;
    return { ok: false, actions: requests, authExpired: stopped.authExpired, summary: stopped.message };
  }
}

async function runCompanions(ctx: RanchFamilyContext, request: NativeModuleContext['cgi']['callShark']): Promise<string> {
  const r = ctx.ranch;
  const notes: string[] = [];

  // 4.1 开启牧场福袋 (cgi_farm_get_virtualtools appid=358 → cgi_pasture_altas_fudai)
  if (r.mcAutoLuckyBag) {
    const rVt = await request('nc', 'cgi_farm_get_virtualtools', { appid: 358 });
    const rawVt = rec(rVt.data);
    const vtList = arr(rawVt.virtualtool ?? rawVt.list ?? rawVt.tools ?? rVt.data);
    const configuredIds = ctx.ranchFamilyRules?.openLuckyBagIds?.length
      ? ctx.ranchFamilyRules.openLuckyBagIds
      : parseIntList(r.mcLuckyBagIds);
    const idFilter = configuredIds.length > 0 ? new Set(configuredIds) : null;
    let opened = 0;
    for (const item of vtList) {
      const id = num(item.id ?? item.tId);
      const idStr = String(item.id ?? item.tId ?? '');
      const cnt = num(item.num ?? item.amount);
      if (cnt <= 0) continue;
      const isFudaiId = id >= 350 && id <= 353;
      if (idFilter ? !idFilter.has(id) : !isFudaiId && !/福袋/.test(String(item.name ?? ''))) continue;
      const fudaiType = isFudaiId ? id - 350 : Number(idStr.slice(-1));
      if (!Number.isFinite(fudaiType) || fudaiType < 0) continue;
      const rFd = await request('mc', 'cgi_pasture_altas_fudai', {
        type: fudaiType,
        num: Math.min(cnt, 10),
      });
      if (num(rec(rFd.data).ecode, 1) === 0) opened += Math.min(cnt, 10);
    }
    if (opened > 0) notes.push(`福袋×${opened}`);
  }

  // 4.2 表演场赞助箱 (cgi_pasture_multiperforme act=sponorShip Id=1查/3收) + INV-6 锁控仓库售出
  if (r.mcFamilySponsorBox) {
    await request('mc', 'cgi_pasture_multiperforme', { act: 'sponorShip', Id: 1 });
    const rSp = await request('mc', 'cgi_pasture_multiperforme', { act: 'sponorShip', Id: 3 });
    if (num(rec(rSp.data).ecode, 1) === 0) notes.push('赞助箱✓');
    if (r.spriteAutoSellWarehouse) {
      const sold = await sellPerformWarehouseItems({
        accountKey: ctx.accountId ?? (ctx.uId || ctx.qq),
        cgi: { callShark: request },
        uIdx: ctx.qq,
        keep: ctx.warehouseSellKeep ?? 0,
        onAuthExpired: ctx.onAuthExpired,
        log: (msg) => ctx.log('ranch', msg),
      });
      if (sold.soldItems > 0) notes.push(`售道具×${sold.soldQuantity}`);
    }
  }

  // 4.3 表演场每日任务与活跃点奖励
  if (r.mcFamilyDailyMission || ctx.ranchFamilyRules?.actions?.dailyGift) {
    const rDm = await request('mc', 'cgi_pasture_multiperforme', { act: 'dailyMission' });
    const missions = arr(rec(rDm.data).missions ?? rec(rDm.data).list);
    for (const m of missions) {
      const mid = num(m.missionId ?? m.id);
      if (mid > 0 && num(m.status) === 1) {
        await request('mc', 'cgi_pasture_multiperforme', { act: 'dailyMission', missionId: mid });
      }
    }
    for (let i = 1; i <= 5; i++) {
      await request('nc', 'exchange', { act: 2179002, id: i });
    }
    notes.push('表演场活跃礼✓');
  }

  // 4.3b 御灵领主日礼（若由家族规则开启，须经 INV-1 共享防重账本）
  if (ctx.ranchFamilyRules?.actions?.lordGift) {
    const runLordGift = async () => {
      const rDaily = await request('mc', 'cgi_pasture_sprite_garden', { act: 'mod_vip', uIdx: ctx.qq, opt: 3 });
      const ok = num(rec(rDaily.data).ecode, 1) === 0;
      if (ok) notes.push('领主日礼✓');
      return { ok, actions: 1, summary: ok ? '领主日礼✓' : '领主日礼已领或不可领' };
    };
    if (ctx.claims) {
      await ctx.claims.execute(
        'pasture:lord_daily_gift',
        async () => {
          const rVip = await request('mc', 'cgi_pasture_sprite_garden', { act: 'mod_vip', uIdx: ctx.qq, opt: 1 });
          if (!rVip.ok) return 'unknown';
          const dv = rec(rVip.data);
          return num(dv.daily_gift ?? dv.dailyGift ?? dv.today_draw) > 0 ? 'claimed' : 'available';
        },
        runLordGift,
      );
    } else {
      await runLordGift();
    }
  }

  if (r.mcFamilyBaokuFree || r.mcFamilyQihuanFree) {
    await withPastureTreasury(ctx.cgi, async () => {
      for (const [enabled, prefix] of [[r.mcFamilyBaokuFree, 'a17'], [r.mcFamilyQihuanFree, 'a22']] as const) {
        if (!enabled) continue;
        const query = await request('mc', 'cgi_pasture_kingdoms_activity', { act: prefix + 'index' });
        if (!query.ok || num(rec(query.data).ecode, -1) !== 0 || num(rec(query.data).free, -1) !== 0) continue;
        const draw = await request('mc', 'cgi_pasture_kingdoms_activity', { act: prefix + 'draw', opt: 1, type: 1 });
        if (num(rec(draw.data).ecode, -1) === 0) notes.push(prefix === 'a17' ? '宝库免费抽✓' : '奇幻免费抽✓');
      }
    });
  }

  // 4.5 精灵商店购买 (shopid=5, index=523..536)
  for (const idx of parseIntList(r.mcFamilySpriteShopIds)) {
    const rBuy = await request('mc', 'cgi_pasture_kingdoms', {
      act: 'modshop',
      opt: 2,
      shopid: 5,
      num: 1,
      index: idx,
    });
    if (num(rec(rBuy.data).ecode, 1) === 0) notes.push(`精店#${idx}✓`);
    await sleep(200);
  }

  // 4.6 精灵花园月度福利领奖 & 兑换
  if (r.mcFamilyMonthTaskDraw) {
    const rMt = await request('mc', 'cgi_pasture_sprite_garden', { act: 'taskindex' });
    for (const t of arr(rec(rMt.data).task ?? rec(rMt.data).list)) {
      const tid = num(t.id);
      if (tid > 0 && num(t.status) === 1) {
        await request('mc', 'cgi_pasture_sprite_garden', { act: 'taskdraw', id: tid });
      }
    }
    for (const exId of parseIntList(r.mcFamilyMonthTaskExcIds)) {
      await request('mc', 'cgi_pasture_sprite_garden', { act: 'taskex', id: exId });
    }
  }

  // 4.7 收获时光 (a16) — INV-1：通过共享防重账本避免与活动中心重复派发
  if (r.mcFamilyShiguangEnable) {
    const executeShiguang = async () => {
      let actCount = 0;
      for (let i = 1; i <= 6; i++) {
        await request('mc', 'cgi_pasture_kingdoms_activity', { act: 'a16task', id: i });
        actCount++;
      }
      for (const buyId of parseIntList(r.mcFamilyShiguangExcIds)) {
        await request('mc', 'cgi_pasture_kingdoms_activity', { act: 'a16buy', id: buyId });
        actCount++;
      }
      notes.push('收获时光✓');
      return { ok: true, actions: actCount, summary: '收获时光✓' };
    };
    if (ctx.claims) {
      await ctx.claims.execute(
        'pasture:shiguang',
        async () => {
          const idx = await request('mc', 'cgi_pasture_kingdoms_activity', { act: 'a16index' });
          if (!idx.ok) return 'unknown';
          const d = rec(idx.data);
          if (num(d.ecode, 0) !== 0) return 'claimed';
          return 'available';
        },
        executeShiguang,
      );
    } else {
      await request('mc', 'cgi_pasture_kingdoms_activity', { act: 'a16index' });
      await executeShiguang();
    }
  }

  // 4.8 精灵竞技排位赛奖励与点赞
  if (r.mcFamilySpriteBattleEnable || ctx.ranchFamilyRules?.actions?.rankMatch || ctx.ranchFamilyRules?.actions?.rankRewards) {
    const rBt = await request('mc', 'cgi_pasture_sprite_battle', { act: 'arena_index' });
    if (num(rec(rBt.data).ecode, 1) === 0) {
      await request('mc', 'cgi_pasture_sprite_battle', { act: 'arena_reward', opt: 5 });
      const rMatch = await request('mc', 'cgi_pasture_sprite_battle', { act: 'arena_match' });
      const opponents = arr(rec(rMatch.data).list ?? rec(rMatch.data).match).sort((a, b) => num(a.power) - num(b.power));
      if (opponents[0]) {
        const fid = num(opponents[0].id ?? opponents[0].uin);
        if (fid > 0) {
          await request('mc', 'cgi_pasture_sprite_battle', {
            act: 'arena_pk',
            teamindex: '0,1,2',
            fuin: fid,
          });
        }
      }
      notes.push('精灵排位✓');
    }
  }

  ctx.noteAction('牧场家族联动日常');
  const summary = notes.length ? notes.join(' · ') : '牧场家族联动巡检完成';
  ctx.log('ranch', `[牧场家族·联动] ${summary}`);
  return summary;
}
