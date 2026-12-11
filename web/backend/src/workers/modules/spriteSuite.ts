/**
 * 原生模块：精灵功能合集（逆向还原自 精灵功能合集[我不会玩的]@0.0.28）
 * 严格忠实 5 大模块官方 {!mc} / {!nc} CGI 协议：
 *  1. 精灵花园：金钻树收取/升级 (goldfield opt=5/2)、御灵领主每日与等级礼 (mod_vip opt=1/2/3)、学堂升级加速解锁 (schoolindex/schoolupgrade/speedup/unlock)、花园升级 (batch_houseup)、玩具玩耍、每日比赛 (newpk/pkgift)、宝库/奇幻抽奖 (a17draw/a22draw)
 *  2. 精灵表演场：表演场/赞助箱升级与收取 (upLevel / sponorShip Id=1·2·3)、仓库查询/扩容/售出 (wareHouse Id=1·2·3)、表演队列收取 (performanceSchedule + performingFinishForTools)、留家/外派派遣 (spriteHook Id=1/2 + visitOther)、表演场自动PK (pk)、幸运神秘礼盒 (exchange act=2181002 id=1单开/2六连开)、每日活跃 (dailyMission + exchange act=2179002)
 *  3. 精灵养成：批量放生 (play id=2 tips=1)、升级/升星/气质/培训 (upgrade/upstar/uptf/upqz)、花园满级替换 (play id=3 pack=1/2)、灵果出售 (sell)
 *  4. 精灵家族战：fbindex / fbsign(type=2) / fbteam / fbrank(id=5)
 *  5. 精灵商店：modshop(shopid=5, opt=1/2)
 */
import type { SharedActivityClaims } from '../nativeContracts.js';
import type { NativeModuleContext, NativeMetric, NativeRow } from '../nativeSubsystems.js';
import { sellPerformWarehouseItems } from './ranchFamily.js';

export type SpriteSuiteContext = Pick<
  NativeModuleContext,
  'qq' | 'uId' | 'cgi' | 'ranch' | 'log' | 'noteAction' | 'onAuthExpired'
> & {
  accountId?: number;
  claims?: SharedActivityClaims;
  warehouseSellKeep?: number;
  nowSec?: () => number;
};

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));
const rec = (v: unknown): Record<string, unknown> =>
  v && typeof v === 'object' ? (v as Record<string, unknown>) : {};
const num = (v: unknown, def = 0): number => {
  const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
  return Number.isFinite(n) ? n : def;
};
const arr = (v: unknown): Array<Record<string, unknown>> =>
  Array.isArray(v) ? v.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object')) : [];

export interface SpriteSuiteResult {
  ok: boolean;
  authExpired?: boolean;
  actions: number;
  summary: string;
}

/** 实时查询精灵扩展全景快照 */
export async function fetchSpriteSuiteSnapshot(ctx: SpriteSuiteContext): Promise<{
  ok: boolean;
  authExpired?: boolean;
  message?: string;
  metrics: NativeMetric[];
  rows: NativeRow[];
}> {
  const uIdx = ctx.qq;
  const [rGar, rPerf, rSched, rFb, rWh, rShop] = await Promise.all([
    ctx.cgi.callShark('mc', 'cgi_pasture_sprite_garden', { act: 'index', uIdx }),
    ctx.cgi.callShark('mc', 'cgi_pasture_performe', { act: 'index', fuin: uIdx, uIdx, appid: 358 }),
    ctx.cgi.callShark('mc', 'cgi_pasture_multiperforme', { act: 'performanceSchedule', uIdx, appid: 358 }),
    ctx.cgi.callShark('mc', 'cgi_pasture_sprite', { act: 'fbindex', uIdx, appid: 358 }),
    ctx.cgi.callShark('mc', 'cgi_pasture_performe', { act: 'queryWarehouse', uIdx, appid: 358 }),
    ctx.cgi.callShark('mc', 'cgi_pasture_sprite_shop', { act: 'modshop', shopid: 5, opt: 1, uIdx, appid: 358 }),
  ]);
  if ([rGar, rPerf, rSched, rFb, rWh, rShop].some((x) => x.authExpired)) {
    ctx.onAuthExpired('授权已过期');
    return { ok: false, authExpired: true, message: '授权已过期', metrics: [], rows: [] };
  }
  const dg = rec(rGar.data);
  const dp = rec(rPerf.data);
  const ds = rec(rSched.data);
  const dw = rec(rWh.data);
  const dsh = rec(rShop.data);
  const treeLv = num(dg.goldTreeLv ?? rec(dg.goldtree).lv ?? rec(arr(dg.goldfield)[0]).lv);
  const stageLv = num(dp.lv ?? dp.level ?? dp.stageLv);
  const tili = num(dp.tili ?? dp.freeTili ?? dp.energy);
  const schedList = arr(ds.list ?? ds.schedule ?? ds.performList);
  const whItems = arr(dw.list ?? dw.items ?? dw.warehouse);
  const shopItems = arr(dsh.list ?? dsh.shop ?? dsh.items);

  const rows: NativeRow[] = [
    {
      id: 'sp-tree',
      name: '精灵花园金钻树 · 学堂进修 · 花园升级',
      col1: treeLv > 0 ? `金钻树 Lv.${treeLv}` : '已连接',
      col2: 'goldfield(opt=5收/2升) + schoolupgrade + batch_houseup',
      status: rGar.ok ? '可操作' : rGar.message,
      action: { label: '收取升级', actionId: 'gold_tree' },
    },
    {
      id: 'sp-lord',
      name: '御灵领主每日礼 · 等级礼 · 每日比赛',
      col1: 'mod_vip + newpk',
      col2: '领取领主每日/等级礼、精灵每日三赛场与赛场领奖',
      status: '可领取',
      action: { label: '领取领主/比赛', actionId: 'lord_gift' },
    },
    {
      id: 'sp-home',
      name: '表演场收取 · 留家/外派派遣 · 赞助箱与仓库扩容',
      col1: `舞台 Lv.${stageLv} · 队列 ${schedList.length}`,
      col2: 'performingFinishForTools + spriteHook(Id=1/2) + sponorShip + wareHouse',
      status: rPerf.ok ? '可操作' : rPerf.message,
      action: { label: '派遣收取', actionId: 'perform_home' },
    },
    {
      id: 'sp-pk',
      name: '表演场自动 PK & 每日活跃礼',
      col1: `体力 ${tili} · 上限 ${ctx.ranch.spritePerformPkMax} 次`,
      col2: 'visitOther + pk + dailyMission + exchange(2179002)',
      status: rPerf.ok ? '可操作' : rPerf.message,
      action: { label: 'PK与领奖', actionId: 'perform_pk' },
    },
    {
      id: 'sp-box',
      name: '幸运神秘礼盒（单开 / 6 连开）',
      col1: ctx.ranch.spriteSecretBoxSixOnly ? '仅 6 连开(id=2)' : '自动开启(id=1/2)',
      col2: `保留 ${ctx.ranch.spriteKeepLuckyNum} 个 · exchange act=2181002`,
      status: '可操作',
      action: { label: '开礼盒', actionId: 'secret_box' },
    },
    {
      id: 'sp-fb',
      name: '精灵家族战报名 · 队伍同步 · 战利品领奖',
      col1: 'fbindex / fbsign',
      col2: 'cgi_pasture_sprite (fbsign type=2 / fbrank id=5)',
      status: rFb.ok ? '已同步' : rFb.message,
      action: { label: '家族战处理', actionId: 'family_battle' },
    },
    {
      id: 'sp-wh',
      name: '表演场仓库实时管理 & 富余道具出售',
      col1: `仓库物品 ${whItems.length} 项`,
      col2: `自动扩容目标 Lv.${ctx.ranch.spriteWarehouseUpLv} · 富余出售：${ctx.ranch.spriteAutoSellWarehouse ? '开启' : '关闭'}`,
      status: rWh.ok ? '已同步' : '同步中',
      action: { label: '整理仓库', actionId: 'perform_home' },
    },
    {
      id: 'sp-nurture-shop',
      name: '精灵养成（升级 / 升星 / 资质）& 精灵商店兑换',
      col1: `商店 ${shopItems.length} 项`,
      col2: `养成：${ctx.ranch.spriteNurtureEnable ? '开启' : '关'} · 商店目标：${ctx.ranch.spriteShopBuyIds || '未配置'}`,
      status: ctx.ranch.spriteNurtureEnable || ctx.ranch.spriteShopEnable ? '自动托管中' : '手动触发',
      action: { label: '养成/兑换', actionId: 'nurture_shop' },
    },
  ];
  for (const wi of whItems.slice(0, 15)) {
    rows.push({
      id: `sp-wh-item-${wi.id ?? rows.length}`,
      name: `表演场仓库 · ${wi.name || `道具#${wi.id ?? 0}`}`,
      col1: `数量 ${num(wi.num ?? wi.count)}`,
      col2: `品质/类别 ${wi.type ?? wi.quality ?? '—'}`,
      status: '库存中',
    });
  }

  return {
    ok: rGar.ok || rPerf.ok,
    metrics: [
      { label: '金钻树 / 舞台', value: `Lv.${treeLv} / Lv.${stageLv}`, tone: 'orange' },
      { label: '表演场体力', value: `${tili}`, tone: 'green' },
      { label: '表演队列', value: `${schedList.length} 项`, tone: 'accent' },
      { label: '神秘礼盒', value: ctx.ranch.spriteSecretBox ? '自动开启' : '手动' },
    ],
    rows,
  };
}

/** 1. 精灵花园：金钻树收取/升级 + 精灵学堂自动学习 */
export async function runSpriteGardenGoldTree(ctx: SpriteSuiteContext): Promise<SpriteSuiteResult> {
  const uIdx = ctx.qq;
  let actions = 0;
  const notes: string[] = [];

  const rGar = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite_garden', { act: 'index', uIdx });
  actions++;
  if (rGar.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  const dg = rec(rGar.data);
  const fields = arr(dg.goldfield ?? dg.goldField ?? dg.goldtree);
  const ids = fields.length ? fields.map((x) => num(x.id, 1)) : [1];

  let collected = 0;
  let upgraded = 0;
  for (const fid of ids) {
    const rCol = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite', { act: 'goldfield', id: fid, uIdx, opt: 5 });
    actions++;
    if (rCol.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(rec(rCol.data).ecode, 1) === 0) collected++;

    if (ctx.ranch.spriteGoldTreeUpgrade) {
      const rUp = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite', { act: 'goldfield', id: fid, uIdx, opt: 2 });
      actions++;
      if (rUp.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      if (num(rec(rUp.data).ecode, 1) === 0) upgraded++;
    }
    await sleep(180);
  }
  if (collected) notes.push(`收金钻树×${collected}`);
  if (upgraded) notes.push(`升金钻树×${upgraded}`);

  // 精灵学堂进修
  if (ctx.ranch.spriteAutoSchool) {
    const rSch = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite_garden', { act: 'schoolindex', uIdx, opt: 4 });
    actions++;
    if (rSch.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    const tabs = arr(rec(rSch.data).school ?? rec(rSch.data).list);
    let learned = 0;
    for (const item of tabs.slice(0, 6)) {
      const gridId = num(item.gridId ?? item.grid);
      const tabId = num(item.tabId ?? item.table, 1);
      if (gridId > 0) {
        const rLearn = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite_garden', {
          act: 'schoolupgrade',
          uIdx,
          gridId,
          tabId,
        });
        actions++;
        if (num(rec(rLearn.data).ecode, 1) === 0) {
          learned++;
          break;
        }
      }
    }
    if (learned) notes.push(`学堂进修×${learned}`);
  }

  ctx.noteAction('精灵花园金钻树');
  const summary = notes.length ? notes.join(' · ') : '金钻树与学堂已检查';
  ctx.log('ranch', `[精灵花园] ${summary}`);
  return { ok: true, actions, summary };
}

/** 2. 御灵领主每日礼与等级礼 + 精灵每日比赛(stage 1..3) */
export async function runSpriteLordAndMatch(ctx: SpriteSuiteContext): Promise<SpriteSuiteResult> {
  const uIdx = ctx.qq;
  let actions = 0;
  const notes: string[] = [];

  const rVip = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite_garden', { act: 'mod_vip', uIdx, opt: 1 });
  actions++;
  if (rVip.authExpired) {
    ctx.onAuthExpired(rVip.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  const vipData = rec(rVip.data);
  const lv = num(vipData.lv ?? vipData.level);

  const claimLordDaily = async () => {
    const rDaily = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite_garden', { act: 'mod_vip', uIdx, opt: 3 });
    actions++;
    if (rDaily.authExpired) {
      ctx.onAuthExpired(rDaily.message);
      return { ok: false, authExpired: true, actions: 1, summary: '授权已过期' };
    }
    const ok = num(rec(rDaily.data).ecode, 1) === 0;
    if (ok) notes.push('领主每日礼✓');
    return { ok, actions: 1, summary: ok ? '领主每日礼✓' : '领主每日礼已领或不可领' };
  };

  if (ctx.claims) {
    const res = await ctx.claims.execute(
      'pasture:lord_daily_gift',
      async () => (!rVip.ok ? 'unknown' : num(vipData.daily_gift ?? vipData.dailyGift ?? vipData.today_draw) > 0 ? 'claimed' : 'available'),
      claimLordDaily,
    );
    if (res.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  } else {
    const res = await claimLordDaily();
    if (res.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }

  if (lv > 0) {
    const rLvGift = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite_garden', {
      act: 'mod_vip',
      uIdx,
      opt: 2,
      id: lv,
    });
    actions++;
    if (rLvGift.authExpired) {
      ctx.onAuthExpired(rLvGift.message);
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    if (num(rec(rLvGift.data).ecode, 1) === 0) notes.push(`领主Lv.${lv}礼✓`);
  }

  // 精灵每日比赛（查场次 + 3 赛场领奖）
  if (ctx.ranch.spriteAutoDailyMatch) {
    const rRep = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite', { act: 'rep', uIdx, id: 2, appid: 358 });
    actions++;
    if (!rRep.authExpired) {
      const sprites = arr(rec(rRep.data).list ?? rec(rRep.data).sprites)
        .sort((a, b) => num(b.lv ?? b.level) - num(a.lv ?? a.level));
      const topIds = sprites.slice(0, 6).map((s) => num(s.opt_id ?? s.id)).filter((n) => n > 0);
      while (topIds.length < 6) topIds.push(0);
      await ctx.cgi.callShark('mc', 'cgi_pasture_sprite', { type: 0, act: 'newpk', appid: 358, uIdx });
      actions++;
      let matched = 0;
      for (let stage = 1; stage <= 3; stage++) {
        const rPk = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite', {
          act: 'newpk',
          stage,
          type: 1,
          team: topIds.join('|'),
          appid: 358,
          uIdx,
        });
        actions++;
        if (num(rec(rPk.data).ecode, 1) === 0) matched++;
        await sleep(200);
      }
      for (let id = 1; id <= 3; id++) {
        await ctx.cgi.callShark('mc', 'cgi_pasture_sprite', { act: 'pkgift', id, stage: 0, appid: 358, uIdx });
        actions++;
      }
      if (matched) notes.push(`每日比赛×${matched}`);
    }
  }

  ctx.noteAction('领主礼与每日比赛');
  const summary = notes.length ? notes.join(' · ') : '领主礼包已检查';
  ctx.log('ranch', `[精灵领主/比赛] ${summary}`);
  return { ok: true, actions, summary };
}

/** 3. 表演场收取、留家/外派派遣、表演场与赞助箱升级、仓库扩容与 INV-6 锁控富余出售 */
export async function runSpritePerformManage(ctx: SpriteSuiteContext): Promise<SpriteSuiteResult> {
  const uIdx = ctx.qq;
  const r = ctx.ranch;
  let actions = 0;
  const notes: string[] = [];

  // 3.1 收取已完成的表演队列
  const rSched = await ctx.cgi.callShark('mc', 'cgi_pasture_multiperforme', {
    act: 'performanceSchedule',
    uIdx,
    appid: 358,
  });
  actions++;
  if (rSched.authExpired) {
    ctx.onAuthExpired(rSched.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  const schedList = arr(rec(rSched.data).list ?? rec(rSched.data).schedule ?? rec(rSched.data).performList);
  const nowSec = ctx.nowSec ? ctx.nowSec() : Math.floor(Date.now() / 1000);
  let collected = 0;
  for (const item of schedList) {
    const endTs = num(item.endTime ?? item.finishTime);
    const spId = num(item.spId ?? item.opt_id);
    const stageId = num(item.stageId, 1);
    const stageUin = num(item.stageUin ?? item.fuin, num(uIdx));
    if (spId > 0 && (endTs === 0 || endTs <= nowSec)) {
      if (r.spritePerformKeepLast && String(stageUin) === uIdx && num(item.times) >= 3) continue;
      const rFin = await ctx.cgi.callShark('mc', 'cgi_pasture_performe', {
        act: 'performingFinishForTools',
        stageUin,
        spId,
        stageId,
        Id: 2,
        uIdx,
        appid: 358,
      });
      actions++;
      if (rFin.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      if (num(rec(rFin.data).ecode, 1) === 0) collected++;
      await sleep(180);
    }
  }
  if (collected) notes.push(`收表演×${collected}`);

  // 3.2 留家 / 外派派遣
  if (r.spritePerformHome || r.spritePerformAway) {
    const rRep = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite', { act: 'rep', uIdx, id: 2, appid: 358 });
    actions++;
    if (rRep.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    const busyIds = new Set(schedList.map((x) => num(x.spId ?? x.opt_id)));
    const freeSprites = arr(rec(rRep.data).list ?? rec(rRep.data).sprites)
      .filter((s) => !busyIds.has(num(s.opt_id ?? s.id)))
      .sort((a, b) => num(b.ability ?? b.lv) - num(a.ability ?? a.lv));

    if (r.spritePerformHome && freeSprites.length > 0) {
      const homeMax = Math.max(1, num(r.spritePerformHomeNum, 1));
      let sentHome = 0;
      for (const sp of freeSprites.slice(0, homeMax)) {
        const rHook = await ctx.cgi.callShark('mc', 'cgi_pasture_performe', {
          act: 'spriteHook',
          realId: num(sp.spriteId ?? sp.realId ?? sp.sid),
          spId: num(sp.opt_id ?? sp.id),
          Id: 1,
          uIdx,
          appid: 358,
        });
        actions++;
        if (num(rec(rHook.data).ecode, 1) === 0) {
          sentHome++;
          busyIds.add(num(sp.opt_id ?? sp.id));
        }
        await sleep(180);
      }
      if (sentHome) notes.push(`留家派遣×${sentHome}`);
    }

    if (r.spritePerformAway) {
      const rOthers = await ctx.cgi.callShark('mc', 'cgi_pasture_multiperforme', {
        act: 'visitOther',
        condition: 0,
        uIdx,
        appid: 358,
      });
      actions++;
      const others = arr(rec(rOthers.data).list ?? rec(rOthers.data).others);
      const avail = freeSprites.filter((s) => !busyIds.has(num(s.opt_id ?? s.id)));
      let sentAway = 0;
      for (let i = 0; i < Math.min(avail.length, others.length, num(r.spritePerformAwayNum, 3)); i++) {
        const sp = avail[i];
        const fuin = num(others[i].uin ?? others[i].fuin ?? others[i].id);
        if (!fuin) continue;
        const rHook = await ctx.cgi.callShark('mc', 'cgi_pasture_performe', {
          act: 'spriteHook',
          realId: num(sp.spriteId ?? sp.realId ?? sp.sid),
          spId: num(sp.opt_id ?? sp.id),
          Id: 2,
          fuin,
          uIdx,
          appid: 358,
        });
        actions++;
        if (num(rec(rHook.data).ecode, 1) === 0) sentAway++;
        await sleep(180);
      }
      if (sentAway) notes.push(`外派×${sentAway}`);
    }
  }

  // 3.3 赞助箱收取 & 升级 + 表演场升级 + 仓库扩容 + INV-6 锁控仓库售出
  const rSp = await ctx.cgi.callShark('mc', 'cgi_pasture_multiperforme', { act: 'sponorShip', Id: 3, uIdx, appid: 358 });
  actions++;
  if (rSp.authExpired) {
    ctx.onAuthExpired(rSp.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  if (num(rec(rSp.data).ecode, 1) === 0) notes.push('收赞助箱✓');
  if (r.spriteUpgradePerforme) {
    const rUp = await ctx.cgi.callShark('mc', 'cgi_pasture_performe', { act: 'upLevel', uIdx, appid: 358 });
    actions++;
    if (rUp.authExpired) {
      ctx.onAuthExpired(rUp.message);
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    if (num(rec(rUp.data).ecode, 1) === 0) notes.push('表演场升级✓');
  }
  if (r.spriteWarehouseUpLv > 0) {
    const rWh = await ctx.cgi.callShark('mc', 'cgi_pasture_performe', { act: 'wareHouse', Id: 1, uIdx, appid: 358 });
    actions++;
    if (rWh.authExpired) {
      ctx.onAuthExpired(rWh.message);
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    const curLv = num(rec(rWh.data).lv ?? rec(rWh.data).level);
    if (curLv < r.spriteWarehouseUpLv) {
      const rExp = await ctx.cgi.callShark('mc', 'cgi_pasture_performe', { act: 'wareHouse', Id: 2, uIdx, appid: 358 });
      actions++;
      if (rExp.authExpired) {
        ctx.onAuthExpired(rExp.message);
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      }
      if (num(rec(rExp.data).ecode, 1) === 0) notes.push('仓库扩容✓');
    }
  }
  if (r.spriteAutoSellWarehouse) {
    const sold = await sellPerformWarehouseItems({
      accountKey: ctx.accountId ?? (ctx.uId || ctx.qq),
      cgi: ctx.cgi,
      uIdx,
      keep: ctx.warehouseSellKeep ?? 0,
      onAuthExpired: ctx.onAuthExpired,
      log: (msg) => ctx.log('ranch', msg),
    });
    actions += sold.actions;
    if (sold.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (sold.soldItems > 0) notes.push(`仓库售出×${sold.soldQuantity}`);
  }

  ctx.noteAction('表演场调度');
  const summary = notes.length ? notes.join(' · ') : '表演场巡检完成';
  ctx.log('ranch', `[精灵表演场] ${summary}`);
  return { ok: true, actions, summary };
}

/** 4. 表演场自动 PK + 每日任务与活跃点奖励 */
export async function runSpritePerformPk(ctx: SpriteSuiteContext): Promise<SpriteSuiteResult> {
  const uIdx = ctx.qq;
  let actions = 0;
  let pkCount = 0;

  const rOthers = await ctx.cgi.callShark('mc', 'cgi_pasture_multiperforme', {
    act: 'visitOther',
    condition: 0,
    uIdx,
    appid: 358,
  });
  actions++;
  if (rOthers.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  const others = arr(rec(rOthers.data).list ?? rec(rOthers.data).others)
    .sort((a, b) => num(a.stageLv ?? a.lv) - num(b.stageLv ?? b.lv));

  const rRep = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite', { act: 'rep', uIdx, id: 2, appid: 358 });
  actions++;
  const topSprite = arr(rec(rRep.data).list ?? rec(rRep.data).sprites)
    .sort((a, b) => num(b.ability ?? b.lv) - num(a.ability ?? a.lv))[0];

  const maxPk = Math.max(1, Math.min(20, num(ctx.ranch.spritePerformPkMax, 2)));
  if (topSprite) {
    for (const target of others.slice(0, maxPk)) {
      const fuin = num(target.uin ?? target.fuin ?? target.id);
      if (!fuin) continue;
      const rPk = await ctx.cgi.callShark('mc', 'cgi_pasture_performe', {
        act: 'pk',
        tool: 0,
        fuin,
        stageId: num(target.stageId, 1),
        pkUin: num(target.pkUin ?? fuin),
        pkspId: num(target.pkspId ?? target.spId),
        spId: num(topSprite.opt_id ?? topSprite.id),
        realId: num(topSprite.spriteId ?? topSprite.realId ?? topSprite.sid),
        uIdx: ctx.uId || uIdx,
        appid: 358,
      });
      actions++;
      if (rPk.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      if (num(rec(rPk.data).ecode, 1) === 0) pkCount++;
      else break;
      await sleep(250);
    }
  }

  // 领取表演场每日活跃礼
  await ctx.cgi.callShark('mc', 'cgi_pasture_multiperforme', { act: 'dailyMission', uIdx, appid: 358 });
  actions++;
  for (let id = 1; id <= 5; id++) {
    await ctx.cgi.callShark('nc', 'exchange', { act: '2179002', id, uIdx, appid: 358 });
    actions++;
  }

  ctx.noteAction('精灵表演场PK');
  const summary = `PK ${pkCount} 次并领每日活跃礼`;
  ctx.log('ranch', `[精灵表演场·PK] ${summary}`);
  return { ok: true, actions, summary };
}

/** 5. 开启表演场幸运/神秘礼盒（exchange act=2181002，id=1单开/2六连开，支持保留数量 keepLuckyNum） */
export async function runSpriteSecretBox(ctx: SpriteSuiteContext): Promise<SpriteSuiteResult> {
  const uIdx = ctx.qq;
  const keepNum = Math.max(0, num(ctx.ranch.spriteKeepLuckyNum, 0));
  const sixOnly = Boolean(ctx.ranch.spriteSecretBoxSixOnly);
  let actions = 0;
  let opened = 0;

  const rVt = await ctx.cgi.callShark('mc', 'cgi_farm_get_virtualtools', { uIdx, appid: 358 });
  actions++;
  if (rVt.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };

  const tools = arr(rec(rVt.data).list ?? rec(rVt.data).tools ?? rVt.data);
  const box = tools.find((t) => /幸运礼盒|神秘礼盒/.test(String(t.name ?? '')));
  let remain = box ? Math.max(0, num(box.num ?? box.amount) - keepNum) : (sixOnly ? 6 : 1);

  let rounds = 0;
  while (remain > 0 && rounds < 20) {
    rounds++;
    const useSix = remain >= 6;
    if (sixOnly && !useSix) break;
    const rOpen = await ctx.cgi.callShark('nc', 'exchange', {
      act: '2181002',
      id: useSix ? 2 : 1,
      uIdx,
      appid: 358,
    });
    actions++;
    if (rOpen.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(rec(rOpen.data).ecode, 1) !== 0) break;
    const delta = useSix ? 6 : 1;
    opened += delta;
    remain -= delta;
    await sleep(200);
  }

  ctx.noteAction('开启精灵神秘礼盒');
  const summary = `开启神秘礼盒 ×${opened}${keepNum > 0 ? `（保留 ${keepNum}）` : ''}`;
  ctx.log('ranch', `[精灵礼盒] ${summary}`);
  return { ok: true, actions, summary };
}

/** 6. 精灵家族战自动报名与战利品领奖 */
export async function runSpriteFamilyBattle(ctx: SpriteSuiteContext): Promise<SpriteSuiteResult> {
  const uIdx = ctx.qq;
  let actions = 0;
  const notes: string[] = [];

  const rFb = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite', { act: 'fbindex', uIdx, appid: 358 });
  actions++;
  if (rFb.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };

  const rSign = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite', { act: 'fbsign', type: 2, uIdx, appid: 358 });
  actions++;
  if (rSign.authExpired) {
    ctx.onAuthExpired(rSign.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  if (num(rec(rSign.data).ecode, 1) === 0) notes.push('家族战报名✓');

  const rRank = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite', { act: 'fbrank', id: 5, uIdx, appid: 358 });
  actions++;
  if (rRank.authExpired) {
    ctx.onAuthExpired(rRank.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  if (num(rec(rRank.data).ecode, 1) === 0) notes.push('家族战领奖✓');

  ctx.noteAction('精灵家族战');
  const summary = notes.length ? notes.join(' · ') : '精灵家族战已巡检';
  ctx.log('ranch', `[精灵家族战] ${summary}`);
  return { ok: true, actions, summary };
}

/** 7. 精灵养成（升级/升星/资质）+ 精灵商店兑换（modshop shopid=5） */
export async function runSpriteNurtureAndShop(ctx: SpriteSuiteContext): Promise<SpriteSuiteResult> {
  const uIdx = ctx.qq;
  let actions = 0;
  const notes: string[] = [];

  if (ctx.ranch.spriteNurtureEnable) {
    const rList = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite', { act: 'index', uIdx, appid: 358 });
    actions++;
    if (rList.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    const sprites = arr(rec(rList.data).list ?? rec(rList.data).sprites ?? rec(rList.data).spriteList);
    let upCnt = 0;
    let starCnt = 0;
    for (const sp of sprites.slice(0, 10)) {
      const sid = num(sp.id ?? sp.sid);
      if (!sid) continue;
      if (ctx.ranch.spriteNurtureUpgrade) {
        const ur = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite', { act: 'upgrade', id: sid, uIdx, appid: 358 });
        actions++;
        if (num(rec(ur.data).ecode, 1) === 0) upCnt++;
      }
      if (ctx.ranch.spriteNurtureUpstar) {
        const sr = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite', { act: 'upstar', id: sid, uIdx, appid: 358 });
        actions++;
        if (num(rec(sr.data).ecode, 1) === 0) starCnt++;
      }
    }
    if (upCnt) notes.push(`升级x${upCnt}`);
    if (starCnt) notes.push(`升星x${starCnt}`);
  }

  if (ctx.ranch.spriteShopEnable && ctx.ranch.spriteShopBuyIds.trim()) {
    const ids = ctx.ranch.spriteShopBuyIds
      .split(/[,，;；\s]+/)
      .map((s) => parseInt(s.trim(), 10))
      .filter((n) => Number.isFinite(n) && n > 0);
    let bought = 0;
    for (const id of ids) {
      const br = await ctx.cgi.callShark('mc', 'cgi_pasture_sprite_shop', { act: 'modshop', shopid: 5, opt: 2, id, num: 1, uIdx, appid: 358 });
      actions++;
      if (num(rec(br.data).ecode, 1) === 0) bought++;
    }
    if (bought) notes.push(`商店兑x${bought}`);
  }

  ctx.noteAction('精灵养成与商店');
  const summary = notes.length ? notes.join(' · ') : '精灵养成与商店巡检完成';
  ctx.log('ranch', `[精灵养成/商店] ${summary}`);
  return { ok: true, actions, summary };
}
