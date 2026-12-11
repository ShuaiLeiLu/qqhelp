/**
 * 原生模块：老农梦境全套系统（逆向还原自 老农梦境[婷婷]@9.8.0）
 * 严格忠实官方 {!mc}cgi_pasture_kingdoms / cgi_pasture_kingdoms_arena / cgi_pasture_kingdoms_activity 协议：
 *  1. 资源收获与日常礼：modfield/modfeed/modmultifunc(opt=6)、modvip(opt=1/3)、dreamland(opt=1/2)、gift(g_index)、randevent(opt=1,id=2)、modtask(opt=1/2,taskid=0..8)、modshop(shopid=1/2,opt=2)
 *  2. 建筑升级：modhall/modschool/modcamp/modfield/modfeed/modmultifunc (opt=2)
 *  3. 学府课程与兵法：modschool(opt=1)、modcourse(opt=2,type=1/2/3)、modart(opt=1解锁/2升级/3研习/4十连)
 *  4. 军营练兵/装备锻造/武将培养/每周首领/山寨：modcamp(opt=5练兵/6收兵/9补兵)、a10draw(锻造)、modhero(opt=2升级/3升星/4技能/5合成/7穿戴)、modequip(opt=4分解)、modpet(opt=2觉醒/3宝物)、weekboss(opt=1/2/3/4)、play/fight
 *  5. 演武竞技场：cgi_pasture_kingdoms_arena (index / match / opt=1布阵·2补兵·3领奖·4刷新 / pk / reward)
 *  6. 常驻与限时活动：召唤台 draw、a2登录、a4丰收好礼、a5、a6森林奇遇、a7、a10锻造、a13双倍首领/练兵冲榜、a14森林抽奖兑换、a15联军挑战、a19江湖黑市、牧场家族联军 fbindex
 */
import type { NativeModuleContext, NativeMetric, NativeRow } from '../nativeSubsystems.js';

export type DreamlandContext = Pick<
  NativeModuleContext,
  'qq' | 'uId' | 'cgi' | 'ranch' | 'log' | 'noteAction' | 'onAuthExpired'
>;

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));
const rec = (v: unknown): Record<string, unknown> =>
  v && typeof v === 'object' ? (v as Record<string, unknown>) : {};
const num = (v: unknown, def = 0): number => {
  const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
  return Number.isFinite(n) ? n : def;
};
const arr = (v: unknown): Array<Record<string, unknown>> =>
  Array.isArray(v) ? v.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object')) : [];

export interface DreamlandRunResult {
  ok: boolean;
  authExpired?: boolean;
  actions: number;
  summary: string;
}

function parseIntList(raw: string): number[] {
  return String(raw || '')
    .split(/[,，;；\s/|]+/)
    .map((s) => parseInt(s.trim(), 10))
    .filter((n) => Number.isFinite(n) && n > 0);
}

/** 实时查询老农梦境全板块快照 */
export async function fetchDreamlandSnapshot(ctx: DreamlandContext): Promise<{
  ok: boolean;
  authExpired?: boolean;
  message?: string;
  metrics: NativeMetric[];
  rows: NativeRow[];
}> {
  const [rIdx, rData1, rData2, rArena] = await Promise.all([
    ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms?act=index', {}),
    ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms?act=moddata', { opt: 1 }),
    ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms?act=moddata', { opt: 2 }),
    ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms_arena?act=index', {}),
  ]);
  if ([rIdx, rData1, rData2, rArena].some((x) => x.authExpired)) {
    ctx.onAuthExpired('授权已过期');
    return { ok: false, authExpired: true, message: '授权已过期', metrics: [], rows: [] };
  }
  const di = rec(rIdx.data);
  const d1 = rec(rData1.data);
  const d2 = rec(rData2.data);
  const da = rec(rArena.data);

  const hallLv = num(rec(d1.hall).level ?? di.hallLv ?? d1.hallLv);
  const camps = arr(d2.camp ?? d2.camps ?? d1.camp);
  const totalSoldiers = camps.reduce((acc, c) => acc + num(c.num ?? c.soldiers ?? c.s_num), 0) || num(d2.troops ?? di.troops);
  const heroes = arr(d1.hero ?? d1.heros ?? d1.heroList);
  const arenaRank = num(da.rank ?? da.myRank ?? da.myrank);
  const ok = rIdx.ok || rData1.ok;

  const rows: NativeRow[] = [
    {
      id: 'dl-gift',
      name: '资源收获 · 每日礼包 · 活动任务（丰收/森林/双倍首领/联军）',
      col1: `武将 ${heroes.length} 名`,
      col2: 'modfield/modfeed/modvip/dreamland/modtask + a2/a4/a5/a6/a7/a13/a14/a15',
      status: ok ? '可一键执行' : rIdx.message,
      action: { label: '收取领奖', actionId: 'gift' },
    },
    {
      id: 'dl-hall',
      name: '大殿 · 学府 · 军营 · 农田 · 饲养厂建筑升级',
      col1: `大殿 Lv.${hallLv}`,
      col2: 'modhall/modschool/modcamp/modfield/modfeed/modmultifunc (opt=2)',
      status: ok ? '已同步' : rIdx.message,
      action: { label: '建筑升级', actionId: 'upgrade' },
    },
    {
      id: 'dl-study',
      name: '学府课程（战斗/辅助/进阶）与兵法解锁升级研习',
      col1: '学府 & 兵法',
      col2: 'modcourse (type=1/2/3) + modart (opt=1/2/3/4)',
      status: ok ? '可运行' : rIdx.message,
      action: { label: '研习课程', actionId: 'study' },
    },
    {
      id: 'dl-forge',
      name: '军营收兵/练兵/补兵 · 锻造装备 · 武将与首领山寨',
      col1: `兵力 ${totalSoldiers.toLocaleString()} · 军营 ${camps.length} 座`,
      col2: 'modcamp(opt=5/6/9) + a10draw + modhero + weekboss + fight',
      status: ok ? '可运行' : rIdx.message,
      action: { label: '练兵锻造', actionId: 'forge' },
    },
    {
      id: 'dl-arena',
      name: '演武竞技场（补兵/匹配/自动PK/领奖）',
      col1: arenaRank > 0 ? `排名 #${arenaRank}` : '已连接',
      col2: 'cgi_pasture_kingdoms_arena (match / opt=2·3 / pk / reward)',
      status: rArena.ok ? '已同步' : rArena.message,
      action: { label: '演武挑战', actionId: 'arena' },
    },
    {
      id: 'dl-activities',
      name: '召唤台免费抽 · 江湖黑市 · 牧场家族联军',
      col1: '常驻活动',
      col2: 'draw(pool=1,type=1) + a19 + cgi_pasture_family?act=fbindex',
      status: ok ? '可运行' : rIdx.message,
      action: { label: '巡检活动', actionId: 'activities' },
    },
  ];

  return {
    ok,
    metrics: [
      { label: '梦境大殿', value: `Lv.${hallLv}`, tone: 'accent' },
      { label: '武将 / 军营', value: `${heroes.length} 名 / ${camps.length} 座`, tone: 'green' },
      { label: '当前兵力', value: totalSoldiers.toLocaleString(), tone: 'orange' },
      { label: '演武排名', value: arenaRank > 0 ? `#${arenaRank}` : '已连接' },
    ],
    rows,
  };
}

/** 1. 资源收获 + VIP礼 + 梦境祈愿 + 在线礼 + 奇遇 + 日常任务(0..8) + 杂货/探险商店 */
export async function runDreamlandDailyGifts(ctx: DreamlandContext): Promise<DreamlandRunResult> {
  let actions = 0;
  let okCount = 0;

  const call = async (ep: string, data: Record<string, string | number>) => {
    const r = await ctx.cgi.callShark('mc', ep, data);
    actions++;
    if (r.authExpired) {
      ctx.onAuthExpired(r.message);
      return null;
    }
    if (num(rec(r.data).ecode, 1) === 0 || num(rec(r.data).code) === 1) okCount++;
    await sleep(160);
    return rec(r.data);
  };

  // 收农田/饲养厂/多功能产出
  if (!(await call('cgi_pasture_kingdoms', { act: 'modfield', opt: 6 }))) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  if (!(await call('cgi_pasture_kingdoms', { act: 'modfeed', opt: 6 }))) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  if (!(await call('cgi_pasture_kingdoms', { act: 'modmultifunc', opt: 6 }))) return { ok: false, authExpired: true, actions, summary: '授权已过期' };

  // VIP 每日福利
  const vip = await call('cgi_pasture_kingdoms?act=modvip', { opt: 1 });
  if (!vip) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  if (num(vip.daily_gift, 0) === 0) await call('cgi_pasture_kingdoms?act=modvip', { opt: 3 });

  // 梦境祈愿
  if (ctx.ranch.dreamlandDreamPrayer) {
    const dl = await call('cgi_pasture_kingdoms?act=dreamland', { opt: 1 });
    if (!dl) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    await call('cgi_pasture_kingdoms?act=dreamland', { opt: 2 });
  }

  // 随机奇遇 & 每日礼包(1..3)
  await call('cgi_pasture_kingdoms?act=randevent', { opt: 1, id: 2 });
  for (let g = 1; g <= 3; g++) {
    if (!(await call('cgi_pasture_kingdoms?act=gift', { g_index: g }))) {
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
  }

  // 日常任务与活跃宝箱 (taskid 0..8)
  await call('cgi_pasture_kingdoms?act=modtask', { opt: 1 });
  for (let tid = 0; tid <= 8; tid++) {
    if (!(await call('cgi_pasture_kingdoms', { act: 'modtask', opt: 2, taskid: tid }))) {
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
  }

  // 杂货铺 (shopid=1) & 探险商店 (shopid=2) 购买
  for (const idx of parseIntList(ctx.ranch.dreamlandShopBuyIds)) {
    await call('cgi_pasture_kingdoms', { act: 'modshop', shopid: 1, opt: 2, num: 1, index: idx });
  }
  for (const idx of parseIntList(ctx.ranch.dreamlandExploreBuyIds)) {
    await call('cgi_pasture_kingdoms', { act: 'modshop', shopid: 2, opt: 2, num: 1, index: idx });
  }

  ctx.noteAction('老农梦境日常');
  const summary = `完成 ${actions} 步巡检（成功 ${okCount} 项）`;
  ctx.log('ranch', `[老农梦境·日常] ${summary}`);
  return { ok: true, actions, summary };
}

/** 2. 建筑自动升级（大殿/学府/军营/农田/饲养厂/多功能） */
export async function runDreamlandUpgrade(ctx: DreamlandContext): Promise<DreamlandRunResult> {
  let actions = 0;
  let upgraded = 0;
  const rData1 = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms?act=moddata', { opt: 1 });
  actions++;
  if (rData1.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  const d1 = rec(rData1.data);

  const tryUp = async (ep: string, data: Record<string, string | number>) => {
    const r = await ctx.cgi.callShark('mc', ep, data);
    actions++;
    if (r.authExpired) {
      ctx.onAuthExpired(r.message);
      return false;
    }
    if (num(rec(r.data).ecode, 1) === 0) upgraded++;
    await sleep(180);
    return true;
  };

  if (!(await tryUp('cgi_pasture_kingdoms?act=modhall', { opt: 2 }))) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  if (!(await tryUp('cgi_pasture_kingdoms?act=modschool', { opt: 2 }))) return { ok: false, authExpired: true, actions, summary: '授权已过期' };

  for (const c of arr(d1.camp ?? d1.camps).slice(0, 6)) {
    const cid = num(c.id ?? c.campid);
    if (cid > 0 && !(await tryUp('cgi_pasture_kingdoms?act=modcamp', { opt: 2, c_id: cid }))) {
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
  }
  for (const fd of arr(d1.field ?? d1.fields).slice(0, 6)) {
    const fid = num(fd.fieldid ?? fd.id);
    if (fid > 0 && !(await tryUp('cgi_pasture_kingdoms?act=modfield', { opt: 2, fieldid: fid }))) {
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
  }
  for (const ff of arr(d1.feed ?? d1.feeds).slice(0, 6)) {
    const fid = num(ff.feedid ?? ff.id);
    if (fid > 0 && !(await tryUp('cgi_pasture_kingdoms?act=modfeed', { opt: 2, feedid: fid }))) {
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
  }
  for (const mf of arr(d1.multifunc).slice(0, 4)) {
    const mid = num(mf.id);
    if (mid > 0 && !(await tryUp('cgi_pasture_kingdoms?act=modmultifunc', { opt: 2, id: mid }))) {
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
  }

  ctx.noteAction('梦境建筑升级');
  const summary = `检查 ${actions - 1} 座建筑 · 升级 ${upgraded} 次`;
  ctx.log('ranch', `[老农梦境·建筑] ${summary}`);
  return { ok: true, actions, summary };
}

/** 3. 学府课程学习（战斗 type=1 / 辅助 type=2 / 进阶 type=3）+ 武将兵法(modart opt=1/2/3/4) */
export async function runDreamlandStudy(ctx: DreamlandContext): Promise<DreamlandRunResult> {
  let actions = 0;
  let studied = 0;
  const rSch = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms?act=modschool', { opt: 1 });
  actions++;
  if (rSch.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };

  // 战斗课程 (type=1)
  const rFight = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms?act=modcourse', { opt: 2, type: 1 });
  actions++;
  if (rFight.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  if (num(rec(rFight.data).ecode, 1) === 0) studied++;

  // 辅助课程 (type=2, course=1..6)
  for (let c = 1; c <= 6; c++) {
    const rAux = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms?act=modcourse', {
      opt: 2,
      type: 2,
      course: c,
      pays: 3,
    });
    actions++;
    if (rAux.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(rec(rAux.data).ecode, 1) === 0) {
      studied++;
      break;
    }
    await sleep(150);
  }

  // 进阶课程 (type=3)
  const advIds = parseIntList(ctx.ranch.dreamlandAdvCourseIds);
  for (const cid of advIds.slice(0, 4)) {
    const rAdv = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms?act=modcourse', {
      opt: 2,
      type: 3,
      course: cid,
    });
    actions++;
    if (rAdv.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(rec(rAdv.data).ecode, 1) === 0) {
      studied++;
      break;
    }
  }

  // 兵法研习（针对指定武将 ID 列表或高星主力武将）
  const warartHeroIds = parseIntList(ctx.ranch.dreamlandWarartHeroIds);
  if (warartHeroIds.length > 0) {
    for (const hid of warartHeroIds.slice(0, 4)) {
      for (let slot = 1; slot <= 4; slot++) {
        const rArt = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms?act=modart', {
          opt: 3,
          index: slot,
          hid,
        });
        actions++;
        if (rArt.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        if (num(rec(rArt.data).ecode, 1) === 0) studied++;
        await sleep(150);
      }
    }
  }

  ctx.noteAction('梦境学府兵法');
  const summary = `学府课程与兵法研习成功 ${studied} 项`;
  ctx.log('ranch', `[老农梦境·学府] ${summary}`);
  return { ok: true, actions, summary };
}

/** 4. 军营收兵/练兵/补兵 + 装备锻造 + 每周首领(weekboss) + 山寨讨伐 */
export async function runDreamlandForgeAndCamp(ctx: DreamlandContext): Promise<DreamlandRunResult> {
  let actions = 0;
  const notes: string[] = [];

  const rData2 = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms?act=moddata', { opt: 2 });
  actions++;
  if (rData2.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  const camps = arr(rec(rData2.data).camp ?? rec(rData2.data).camps);

  let harvested = 0;
  let trained = 0;
  const trainNum = Math.max(10, num(ctx.ranch.dreamlandTrainBatchNum, 50));
  for (const c of camps.slice(0, 6)) {
    const cid = num(c.campid ?? c.id);
    if (!cid) continue;
    const rCol = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms', { act: 'modcamp', opt: 6, c_id: cid });
    actions++;
    if (rCol.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(rec(rCol.data).ecode, 1) === 0) harvested++;

    const rTr = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms', {
      act: 'modcamp',
      opt: 5,
      c_id: cid,
      s_id: num(c.s_id ?? cid + 1),
      s_num: trainNum,
    });
    actions++;
    if (rTr.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(rec(rTr.data).ecode, 1) === 0) trained++;
    await sleep(180);
  }
  if (harvested || trained) notes.push(`收兵${harvested}/练兵${trained}`);

  // 装备锻造 (a10index + a10draw opt=1/2)
  const rA10 = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms_activity?act=a10index', {});
  actions++;
  if (rA10.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  const rForge = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms_activity?act=a10draw', { opt: 1, type: 1 });
  actions++;
  if (rForge.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  if (num(rec(rForge.data).ecode, 1) === 0) notes.push('锻造✓');
  await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms_activity?act=a10draw', { opt: 2 });
  actions++;

  // 每周首领 (weekboss opt=1查/2打/3领进度/4领排行)
  if (ctx.ranch.dreamlandWeekBoss) {
    const rWb = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms?act=weekboss', { opt: 1 });
    actions++;
    if (rWb.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    const rAtk = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms', { act: 'weekboss', opt: 2 });
    actions++;
    if (num(rec(rAtk.data).ecode, 1) === 0) notes.push('首领战✓');
    await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms?act=weekboss', { opt: 3 });
    await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms?act=weekboss', { opt: 4 });
    actions += 2;
  }

  // 山寨讨伐
  if (ctx.ranch.dreamlandShanzhaiLevel > 0) {
    await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms?act=play', { id: 1 });
    const rFt = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms?act=fight', {
      f_level: ctx.ranch.dreamlandShanzhaiLevel,
    });
    actions += 2;
    if (num(rec(rFt.data).ecode, 1) === 0) notes.push(`山寨Lv.${ctx.ranch.dreamlandShanzhaiLevel}✓`);
  }

  ctx.noteAction('梦境军营锻造');
  const summary = notes.length ? notes.join(' · ') : '已检查军营与锻造';
  ctx.log('ranch', `[老农梦境·军营锻造] ${summary}`);
  return { ok: true, actions, summary };
}

/** 5. 演武竞技场（匹配/领奖/自动挑战） */
export async function runDreamlandArena(ctx: DreamlandContext): Promise<DreamlandRunResult> {
  let actions = 0;
  let fought = 0;
  const rMatch = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms_arena?act=match', { opt: 1 });
  actions++;
  if (rMatch.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  const dm = rec(rMatch.data);

  // 领取每日/排行奖励
  await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms_arena?act=opt', { opt: 3, sys: 0 });
  actions++;
  for (let i = 1; i <= 3; i++) {
    await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms_arena', { act: 'reward', opt: i });
    actions++;
  }

  // 挑选战力最低对手挑战（受每日次数上限控制）
  const maxTimes = Math.max(1, Math.min(10, num(ctx.ranch.dreamlandArenaTimes, 5)));
  const targets = arr(dm.list ?? dm.match ?? dm.users).sort((a, b) => num(a.power) - num(b.power));
  for (const t of targets.slice(0, maxTimes)) {
    const fuin = num(t.id ?? t.uin ?? t.fuin);
    if (!fuin) continue;
    const rPk = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms_arena', {
      act: 'pk',
      pays: 0,
      fuin,
      teamindex: '0,1,2,3',
    });
    actions++;
    if (rPk.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(rec(rPk.data).ecode, 1) === 0) fought++;
    else break;
    await sleep(300);
  }

  ctx.noteAction('梦境演武竞技');
  const summary = `挑战 ${fought} 场并巡检领奖`;
  ctx.log('ranch', `[老农梦境·演武] ${summary}`);
  return { ok: true, actions, summary };
}

/** 6. 老农梦境全套限时/常驻活动（召唤台免费抽 / 丰收好礼 a4 / a5 / 森林奇遇 a6·a14 / a7 / 双倍首领 a13 / 联军挑战 a15 / 家族联军 fbindex） */
export async function runDreamlandActivities(ctx: DreamlandContext): Promise<DreamlandRunResult> {
  let actions = 0;
  let claimed = 0;

  const call = async (ep: string, data: Record<string, string | number>) => {
    const r = await ctx.cgi.callShark('mc', ep, data);
    actions++;
    if (r.authExpired) {
      ctx.onAuthExpired(r.message);
      return null;
    }
    const d = rec(r.data);
    if (num(d.ecode, 1) === 0) claimed++;
    await sleep(160);
    return d;
  };

  // 召唤台免费抽
  const rAct = await call('cgi_pasture_kingdoms_activity?act=index', {});
  if (!rAct) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  if (ctx.ranch.dreamlandActDraw) {
    await call('cgi_pasture_kingdoms_activity', { act: 'draw', pool: 1, type: 1 });
  }

  // a2 登录礼
  await call('cgi_pasture_kingdoms_activity?act=a2index', {});
  await call('cgi_pasture_kingdoms_activity?act=a2draw', {});

  // a4 丰收好礼 & a5
  if (ctx.ranch.dreamlandActFenshou) {
    await call('cgi_pasture_kingdoms_activity?act=a4index', {});
    for (let id = 1; id <= 5; id++) await call('cgi_pasture_kingdoms_activity?act=a4task', { id });
    for (let id = 1; id <= 3; id++) await call('cgi_pasture_kingdoms_activity?act=a4draw', { id });
    await call('cgi_pasture_kingdoms_activity?act=a5index', {});
    for (let id = 1; id <= 5; id++) await call('cgi_pasture_kingdoms_activity?act=a5task', { id });
  }

  // a6 奇遇 & a14 森林奇遇
  if (ctx.ranch.dreamlandActSenlin) {
    await call('cgi_pasture_kingdoms_activity?act=a6index', {});
    await call('cgi_pasture_kingdoms_activity?act=a6qy', { type: 1 });
    await call('cgi_pasture_kingdoms_activity?act=a14index', {});
    for (const tid of [18, 46, 49]) await call('cgi_pasture_kingdoms_activity?act=a14drawtask', { id: tid });
  }

  // a13 双倍首领/练兵冲榜 & a15 联军挑战
  if (ctx.ranch.dreamlandActBossRank) {
    await call('cgi_pasture_kingdoms_activity?act=a13index', {});
    for (const tid of [36, 42]) await call('cgi_pasture_kingdoms_activity?act=a13drawtask', { id: tid });
    await call('cgi_pasture_kingdoms_activity?act=a13rank', { type: 1 });
  }
  if (ctx.ranch.dreamlandActAlliance) {
    await call('cgi_pasture_kingdoms_activity?act=a15index', {});
    await call('cgi_pasture_kingdoms_activity?act=a15rank', { type: 1 });
    await call('cgi_pasture_family?act=fbindex', {});
  }

  ctx.noteAction('老农梦境活动');
  const summary = `巡检 9 项梦境常驻/限时活动（响应 ${claimed}/${actions}）`;
  ctx.log('ranch', `[老农梦境·活动] ${summary}`);
  return { ok: true, actions, summary };
}
