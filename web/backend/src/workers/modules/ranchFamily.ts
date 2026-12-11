import { withPastureTreasury } from '../../shark/ranchFamily/treasury.js';
/**
 * 原生模块：牧场家族任务、商店与联动精灵日常（逆向还原自 牧场家族任务与商店[朝暮夕阳]@6.5）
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
import type { NativeModuleContext, NativeMetric, NativeRow } from '../nativeSubsystems.js';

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
export async function fetchRanchFamilySnapshot(ctx: NativeModuleContext): Promise<{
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

/** 1. 牧场家族签到 (id: 1=普通, 2=粮票) */
export async function runRanchFamilySign(ctx: NativeModuleContext): Promise<RanchFamilyRunResult> {
  const signId = ctx.ranch.mcFamilySignMode === 'ticket' ? 2 : 1;
  const r = await ctx.cgi.callShark('mc', 'cgi_pasture_family', { act: 'sign', id: signId });
  if (r.authExpired) {
    ctx.onAuthExpired(r.message);
    return { ok: false, authExpired: true, actions: 1, summary: '授权已过期' };
  }
  if (r.banUntil || r.freqCooldownUntil) return { ok: false, actions: 1, summary: r.message };
  const d = rec(r.data);
  const ok = num(d.ecode, 1) === 0 || num(d.code) === 1;
  const summary = ok ? `${signId === 2 ? '粮票' : '普通'}签到成功` : String(d.direction || r.message || '已签到');
  ctx.log('ranch', `[牧场家族·签到] ${summary}`);
  ctx.noteAction('牧场家族签到');
  return { ok, actions: 1, summary };
}

/** 2. 牧场家族任务奖励领取 (task_type=exchange, draw_id) */
export async function runRanchFamilyTasks(
  ctx: NativeModuleContext,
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

  const rQ = await ctx.cgi.callShark('mc', 'cgi_pasture_family', { act: 'task', task_type: 'query' });
  actions++;
  if (rQ.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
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
  ctx: NativeModuleContext,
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

  const rQ = await ctx.cgi.callShark('mc', 'cgi_pasture_family', { act: 'shop', shop_type: 'query' });
  actions++;
  if (rQ.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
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

/** 4. 牧场福袋开启 + 赞助箱收取售出 + 领主礼 + 金钻树 + 表演场每日活跃 + 精灵宝库/奇幻/商店/月度福利/竞技排位 */
export async function runRanchFamilyCompanionSuite(ctx: NativeModuleContext): Promise<RanchFamilyRunResult> {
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

async function runCompanions(ctx: NativeModuleContext, request: NativeModuleContext['cgi']['callShark']): Promise<string> {
  const r = ctx.ranch;
  const notes: string[] = [];

  // 4.1 开启牧场福袋 (cgi_farm_get_virtualtools appid=358 → cgi_pasture_altas_fudai)
  if (r.mcAutoLuckyBag) {
    const rVt = await request('nc', 'cgi_farm_get_virtualtools', { appid: 358 });
    const vtList = arr(rec(rVt.data).list ?? rec(rVt.data).tools ?? rVt.data);
    let opened = 0;
    for (const item of vtList) {
      const idStr = String(item.id ?? item.tId ?? '');
      const cnt = num(item.num ?? item.amount);
      if (cnt > 0 && /福袋/.test(String(item.name ?? ''))) {
        const rFd = await request('mc', 'cgi_pasture_altas_fudai', {
          type: idStr.slice(-1),
          num: Math.min(cnt, 10),
        });
        if (num(rec(rFd.data).ecode, 1) === 0) opened += Math.min(cnt, 10);
      }
    }
    if (opened > 0) notes.push(`福袋×${opened}`);
  }

  // 4.2 表演场赞助箱 (cgi_pasture_multiperforme act=sponorShip Id=1查/3收)
  if (r.mcFamilySponsorBox) {
    await request('mc', 'cgi_pasture_multiperforme', { act: 'sponorShip', Id: 1 });
    const rSp = await request('mc', 'cgi_pasture_multiperforme', { act: 'sponorShip', Id: 3 });
    if (num(rec(rSp.data).ecode, 1) === 0) notes.push('赞助箱✓');
  }

  // 4.3 表演场每日任务与活跃点奖励
  if (r.mcFamilyDailyMission) {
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

  // 4.7 收获时光 (a16) & 精灵奇遇 (a20)
  if (r.mcFamilyShiguangEnable) {
    await request('mc', 'cgi_pasture_kingdoms_activity', { act: 'a16index' });
    for (let i = 1; i <= 6; i++) {
      await request('mc', 'cgi_pasture_kingdoms_activity', { act: 'a16task', id: i });
    }
    for (const buyId of parseIntList(r.mcFamilyShiguangExcIds)) {
      await request('mc', 'cgi_pasture_kingdoms_activity', { act: 'a16buy', id: buyId });
    }
    notes.push('收获时光✓');
  }

  // 4.8 精灵竞技排位赛奖励与点赞
  if (r.mcFamilySpriteBattleEnable) {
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
