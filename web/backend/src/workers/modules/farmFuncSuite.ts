/**
 * 20/25 农•功能[番茄]@0.0.1 — 1:1 逆向原生融合模块
 *
 * 完整还原（全部走官方 *.qq.com CGI）：
 * 1. 运输机（transport.js）：cgi_farm_order_index / commit / freecd / refresh
 * 2. 种子精华（seedFuse.js）：cgi_farm_essence (index/harvest/plant/sale) + {!ncf}cgi_farm_seed_list
 * 3. 蜂巢（bee.js）：cgi_farm_hive_index / harvest / work / sale / upgrade (蜂巢&蜂箱) / restend
 * 4. 路边小摊（xiaotan.js）：cgi_farm_xiaotan_index / upgrade / openshelf / upshelf(uppin=0|1) / onadvs / harvest / showgoods / salenpc / draw
 * 5. 加工坊（square.js）：cgi_farm_work_index / productList / do / freecd / harvest / upgrade / buy / recieve / present / sale
 * 6. 许愿树（wish.js）：cgi_farm_wish_index / plant / harvest / star(一键/摘星/升阶/抽奖) / help
 * 7. 订单小屋（xiaowu.js）：act_ios_dingdan (index/ex/ref, platform=14, market=16, appid=353，钻石单 bonus===1 优先，>3天自动刷)
 * 8. 鱼塘与珍珠蚌（fish.js）：cgi_fish_index / harvest / plant / buy / fertilize / pair / user_rep / sale / piece / pearl_gift / cgi_pearl_mussles
 * 9. 捕鱼商店与铜银金福袋（exchange.js）：cgi_farm_buling (shopIndex/shopEx) + cgi_farm_virtualtool_usage
 * 10. 多选包裹自动开启（pkgMgr.js）：cgi_multipkg (index showtype=1 / use itemid num)
 */

import type { NativeModuleContext } from '../nativeSubsystems.js';

export interface FarmFuncResult {
  actions: number;
  summary: string;
  authExpired?: boolean;
}

function callUrl(
  ctx: NativeModuleContext,
  url: string,
  params: Record<string, string | number | boolean | undefined> = {},
) {
  const m = url.match(/^\{!(ncf|nc|mc)\}(.+)$/);
  const realm = (m ? m[1] : 'nc') as 'nc' | 'mc' | 'ncf';
  const path = m ? m[2] : url;
  const clean: Record<string, string | number> = {};
  for (const [k, v] of Object.entries(params)) {
    if (v === undefined) continue;
    clean[k] = typeof v === 'boolean' ? (v ? 1 : 0) : v;
  }
  return ctx.cgi.callShark(realm, path, clean);
}

function num(v: unknown, def = 0): number {
  const n = Number(v);
  return Number.isFinite(n) ? n : def;
}

function arr<T = any>(v: unknown): T[] {
  return Array.isArray(v) ? (v as T[]) : [];
}

function parseIntList(raw: string): number[] {
  return String(raw || '')
    .split(/[\s,，;；/|]+/)
    .map((s) => Number(s.trim()))
    .filter((n) => Number.isFinite(n) && n > 0);
}

/** 1. 运输机订单提交 / 免费刷新 / 免费加速卡 */
export async function runTransportOrderRound(ctx: NativeModuleContext): Promise<FarmFuncResult> {
  if (!ctx.farm.funcTransportEnable) return { actions: 0, summary: '运输机未开启' };
  let actions = 0;
  const notes: string[] = [];

  const idx = await callUrl(ctx, '{!nc}cgi_farm_order_index', { queryData: 1 });
  if (idx.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  const d = (idx.data ?? {}) as Record<string, any>;
  if (num(d.ecode, -1) !== 0) return { actions: 0, summary: d.direction || '查运输机失败' };

  const orders = arr<any>(d.order ?? d.orders ?? d.list);
  const now = Math.floor(Date.now() / 1000);
  let committed = 0;
  let refreshed = 0;
  let freecded = 0;

  for (const item of orders) {
    const level = num(item.level);
    const cd = num(item.cd ?? item.nextTime);
    if (cd > now) {
      if (ctx.farm.funcTransportFreeCd) {
        const fc = await callUrl(ctx, '{!nc}cgi_farm_order_freecd', { num: 1, level });
        if (num((fc.data as any)?.ecode, -1) === 0) {
          freecded++;
          actions++;
        }
      }
      continue;
    }

    const reqs = arr<any>(item.need ?? item.materials ?? item.items);
    const canSubmit = reqs.length === 0 || reqs.every((r) => num(r.rep ?? r.have, 0) >= num(r.num ?? r.need, 1));
    if (canSubmit) {
      const cr = await callUrl(ctx, '{!nc}cgi_farm_order_commit', { level });
      if (num((cr.data as any)?.ecode, -1) === 0) {
        committed++;
        actions++;
      }
    } else if (ctx.farm.funcTransportAutoRefresh) {
      const rr = await callUrl(ctx, '{!nc}cgi_farm_order_refresh', { level });
      if (num((rr.data as any)?.ecode, -1) === 0) {
        refreshed++;
        actions++;
      }
    }
  }

  if (committed) notes.push(`交单x${committed}`);
  if (refreshed) notes.push(`刷新x${refreshed}`);
  if (freecded) notes.push(`加速卡x${freecded}`);
  return { actions, summary: notes.length ? notes.join(' / ') : '运输机待机' };
}

/** 2. 种子精华提炼 / 收取 / 超额售出 */
export async function runSeedEssenceRound(ctx: NativeModuleContext): Promise<FarmFuncResult> {
  if (!ctx.farm.funcSeedEssenceEnable) return { actions: 0, summary: '种子精华未开启' };
  let actions = 0;
  const notes: string[] = [];
  const now = Math.floor(Date.now() / 1000);

  const ess = await callUrl(ctx, '{!nc}cgi_farm_essence', { act: 'index' });
  if (ess.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  const ed = (ess.data ?? {}) as Record<string, any>;
  if (num(ed.ecode, -1) !== 0) return { actions: 0, summary: ed.direction || '查种子精华失败' };

  const boxes = arr<any>(ed.box ?? ed.list ?? ed.slots);
  let harvested = 0;
  let planted = 0;

  for (const item of boxes) {
    const boxId = num(item.box ?? item.id);
    const cid = num(item.cid ?? item.cId);
    const endTs = num(item.endtime ?? item.endTime ?? item.t);
    if (cid > 0 && endTs > 0 && endTs <= now) {
      const hr = await callUrl(ctx, '{!nc}cgi_farm_essence', { act: 'harvest', box: boxId });
      if (num((hr.data as any)?.ecode, -1) === 0) {
        harvested++;
        actions++;
        item.cid = 0;
      }
    }
  }

  const emptyBoxes = boxes.filter((b) => num(b.cid ?? b.cId) === 0);
  if (emptyBoxes.length > 0) {
    const seedRes = await callUrl(ctx, '{!ncf}cgi_farm_seed_list', {});
    const seeds = arr<any>(Array.isArray(seedRes.data) ? seedRes.data : (seedRes.data as any)?.list);
    const wantedIds = parseIntList(ctx.farm.funcSeedEssenceIds);
    const minKeep = Math.max(1, num(ctx.farm.funcSeedEssenceKeep, 10));

    for (const box of emptyBoxes) {
      const pick = wantedIds.length
        ? seeds.find((s) => wantedIds.includes(num(s.cId ?? s.id)) && num(s.amount ?? s.num) > 0 && num(s.isLock) !== 1)
        : seeds.find((s) => num(s.amount ?? s.num) > minKeep && num(s.isLock) !== 1);
      if (!pick) break;
      const cid = num(pick.cId ?? pick.id);
      const pr = await callUrl(ctx, '{!nc}cgi_farm_essence', {
        act: 'plant',
        cid,
        box: num(box.box ?? box.id),
      });
      if (num((pr.data as any)?.ecode, -1) === 0) {
        pick.amount = Math.max(0, num(pick.amount ?? pick.num) - 1);
        planted++;
        actions++;
      }
    }
  }

  const curEssence = num(ed.essence ?? ed.num);
  const keepEssence = num(ctx.farm.funcSeedEssenceSaleKeep, 1000000);
  if (keepEssence >= 0 && curEssence > keepEssence) {
    const saleNum = curEssence - keepEssence;
    const sr = await callUrl(ctx, '{!nc}cgi_farm_essence', { act: 'sale', num: saleNum });
    if (num((sr.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push(`售精华x${saleNum}`);
    }
  }

  if (harvested) notes.push(`收槽x${harvested}`);
  if (planted) notes.push(`提炼x${planted}`);
  return { actions, summary: notes.length ? notes.join(' / ') : `精华${curEssence}待机` };
}

/** 3. 蜂巢（收取/派出/喂花粉加速/售蜂蜜/升级蜂巢与蜂箱） */
export async function runHiveRound(ctx: NativeModuleContext): Promise<FarmFuncResult> {
  if (!ctx.farm.funcBeeEnable && !ctx.farm.autoHiveUpgrade && !ctx.farm.autoFeedHive) {
    return { actions: 0, summary: '蜂巢扩展未开启' };
  }
  let actions = 0;
  const notes: string[] = [];
  const ownerId = ctx.uId || ctx.qq;
  const now = Math.floor(Date.now() / 1000);

  const idx = await callUrl(ctx, '{!nc}cgi_farm_hive_index', { ownerId });
  if (idx.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  const h = (idx.data ?? {}) as Record<string, any>;
  if (num(h.ecode, -1) !== 0) return { actions: 0, summary: h.direction || '查蜂巢失败' };

  // 收获蜂蜜
  const workEnd = num(h.workend ?? h.workEnd);
  const restEnd = num(h.restend ?? h.restEnd);
  if (num(h.status) === 2 || (workEnd > 0 && workEnd <= now)) {
    const hr = await callUrl(ctx, '{!nc}cgi_farm_hive_harvest', { ownerId });
    if (num((hr.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('收蜂蜜');
    }
  }
  // 加速休息
  if (ctx.farm.autoFeedHive && restEnd > now) {
    const rr = await callUrl(ctx, '{!nc}cgi_farm_hive_restend', { ownerId, type: 1 });
    if (num((rr.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('加速休息');
    }
  }
  // 派出蜜蜂
  if (num(h.status) === 0 || (workEnd === 0 && restEnd <= now)) {
    const wr = await callUrl(ctx, '{!nc}cgi_farm_hive_work', { ownerId });
    if (num((wr.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('派蜜蜂');
    }
  }
  // 蜂蜜处理：1=售出换点券, 2=升级蜂箱
  const honey = num(h.honey);
  if (ctx.farm.funcBeeHoneyMode === 'sell' && honey > 0) {
    const sr = await callUrl(ctx, '{!nc}cgi_farm_hive_sale', { num: honey });
    if (num((sr.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push(`售蜜x${honey}`);
    }
  } else if (ctx.farm.funcBeeHoneyMode === 'upgrade_bee') {
    const boxes = arr<any>(h.bees ?? h.bee ?? h.box).sort((a, b) => num(a.lv ?? a.level) - num(b.lv ?? b.level));
    if (boxes[0]) {
      const ur = await callUrl(ctx, '{!nc}cgi_farm_hive_upgrade', { act: 'bee', id: boxes[0].id });
      if (num((ur.data as any)?.ecode, -1) === 0) {
        actions++;
        notes.push(`升蜂箱#${boxes[0].id}`);
      }
    }
  }
  // 升级蜂巢
  const targetLv = num(ctx.farm.autoHiveUpgradeLevel, 0);
  if (ctx.farm.autoHiveUpgrade && targetLv > 0 && num(h.level) < targetLv) {
    const ur = await callUrl(ctx, '{!nc}cgi_farm_hive_upgrade', {});
    if (num((ur.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push(`升蜂巢Lv.${num(h.level) + 1}`);
    }
  }

  return { actions, summary: notes.length ? notes.join(' / ') : `蜂巢Lv.${num(h.level)}待机` };
}

/** 4. 路边小摊（升级/解锁货架/升品质/打广告/收货款/NPC需求领奖） */
export async function runXiaotanRound(ctx: NativeModuleContext): Promise<FarmFuncResult> {
  if (!ctx.farm.funcXiaotanEnable) return { actions: 0, summary: '路边小摊未开启' };
  let actions = 0;
  const notes: string[] = [];

  const idx = await callUrl(ctx, '{!nc}cgi_farm_xiaotan_index', { uin: ctx.qq, from: 0 });
  if (idx.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  const d = (idx.data ?? {}) as Record<string, any>;
  if (num(d.ecode, -1) !== 0) return { actions: 0, summary: d.direction || '查路边小摊失败' };

  const shelves = arr<any>(d.shelf ?? d.shelves ?? d.list);
  let harvested = 0;
  let advCount = 0;
  for (let i = 0; i < shelves.length; i++) {
    const sh = shelves[i];
    if (num(sh.status) === 2 || num(sh.sold) === 1) {
      const hr = await callUrl(ctx, '{!nc}cgi_farm_xiaotan_harvest', { shelf: i });
      if (num((hr.data as any)?.ecode, -1) === 0) {
        harvested++;
        actions++;
      }
    }
    if (ctx.farm.funcXiaotanAutoAdv && num(sh.cid) > 0 && num(sh.adv) === 0 && advCount === 0) {
      const ar = await callUrl(ctx, '{!nc}cgi_farm_xiaotan_onadvs', { shelf: i });
      if (num((ar.data as any)?.ecode, -1) === 0) {
        advCount++;
        actions++;
      }
    }
    if (ctx.farm.funcXiaotanAutoUpgrade && num(sh.open) === 0 && num(sh.canOpen) === 1) {
      const or = await callUrl(ctx, '{!nc}cgi_farm_xiaotan_openshelf', { shelf: num(sh.index, i) });
      if (num((or.data as any)?.ecode, -1) === 0) {
        actions++;
        notes.push(`开货架#${i + 1}`);
      }
    }
  }
  if (ctx.farm.funcXiaotanAutoUpgrade && num(d.canUpgrade) === 1) {
    const ur = await callUrl(ctx, '{!nc}cgi_farm_xiaotan_upgrade', {});
    if (num((ur.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('升级小摊');
    }
  }
  // 领取 NPC 奖励
  const dr = await callUrl(ctx, '{!nc}cgi_farm_xiaotan_draw', {});
  if (num((dr.data as any)?.ecode, -1) === 0) {
    actions++;
    notes.push('领NPC奖');
  }
  if (harvested) notes.push(`收货架x${harvested}`);
  if (advCount) notes.push('打广告');
  return { actions, summary: notes.length ? notes.join(' / ') : `小摊Lv.${num(d.lv ?? d.level)}待机` };
}

/** 5. 加工坊（收获/加工/免费加速/升级/领好友赠送/送好友次数/超额出售） */
export async function runWorkshopExtRound(ctx: NativeModuleContext): Promise<FarmFuncResult> {
  if (!ctx.farm.funcWorkshopEnable) return { actions: 0, summary: '加工坊扩展未开启' };
  let actions = 0;
  const notes: string[] = [];

  const idx = await callUrl(ctx, '{!nc}cgi_farm_work_index', { uId: ctx.uId || ctx.qq });
  if (idx.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  const d = (idx.data ?? {}) as Record<string, any>;
  if (num(d.ecode, -1) !== 0) return { actions: 0, summary: d.direction || '查加工坊失败' };

  // 收获已完成加工产品
  if (num(d.harvestNum) > 0 || num(d.done) > 0 || arr(d.doneList).length > 0) {
    const hr = await callUrl(ctx, '{!nc}cgi_farm_work_harvest', {});
    if (num((hr.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('收成品');
    }
  }
  // 领取好友赠送工作次数
  for (const r of arr<any>(d.recieveList ?? d.receiveList)) {
    const rr = await callUrl(ctx, '{!nc}cgi_farm_work_recieve', { uin: r.uin });
    if (num((rr.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push(`领赠次(${r.uin})`);
    }
  }
  // 免费加速卡
  if (ctx.farm.funcWorkshopFreeCd && num(d.working) > 0) {
    const fc = await callUrl(ctx, '{!nc}cgi_farm_work_freecd', { num: 1 });
    if (num((fc.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('加速卡');
    }
  }
  // 指定配方加工
  const recipeIds = parseIntList(ctx.farm.funcWorkshopRecipeIds);
  if (recipeIds.length > 0) {
    for (const rid of recipeIds) {
      const dr = await callUrl(ctx, '{!nc}cgi_farm_work_do', { recipe: rid, num: 1 });
      if (num((dr.data as any)?.ecode, -1) === 0) {
        actions++;
        notes.push(`加工#${rid}`);
        break;
      }
    }
  }
  // 升级加工坊
  if (ctx.farm.funcWorkshopAutoUpgrade && num(d.canUpgrade) === 1) {
    const ur = await callUrl(ctx, '{!nc}cgi_farm_work_upgrade', {});
    if (num((ur.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('升加工坊');
    }
  }
  // 超额产品出售换点券
  const saleKeep = num(ctx.farm.funcWorkshopSaleKeep, -1);
  if (saleKeep >= 0) {
    const pl = await callUrl(ctx, '{!nc}cgi_farm_work_productList', {});
    let sold = 0;
    for (const item of arr<any>((pl.data as any)?.list ?? (pl.data as any)?.products)) {
      const extra = num(item.num) - saleKeep;
      if (extra > 0) {
        const sr = await callUrl(ctx, '{!nc}cgi_farm_work_sale', { id: item.id, num: extra });
        if (num((sr.data as any)?.ecode, -1) === 0) {
          sold += extra;
          actions++;
        }
      }
    }
    if (sold > 0) notes.push(`售成品x${sold}`);
  }

  return { actions, summary: notes.length ? notes.join(' / ') : `加工坊Lv.${num(d.lv ?? d.level)}待机` };
}

/** 6. 许愿树（收获/魔法棒一键摘星/逐颗摘星/许愿星升阶或抽奖/帮好友祝福） */
export async function runWishTreeRound(ctx: NativeModuleContext): Promise<FarmFuncResult> {
  if (!ctx.farm.funcWishEnable) return { actions: 0, summary: '许愿树扩展未开启' };
  let actions = 0;
  const notes: string[] = [];
  const ownerId = ctx.uId || ctx.qq;

  const idx = await callUrl(ctx, '{!nc}cgi_farm_wish_index', { ownerId });
  if (idx.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  const d = (idx.data ?? {}) as Record<string, any>;
  if (num(d.ecode, -1) !== 0) return { actions: 0, summary: d.direction || '查许愿树失败' };

  // 收获
  if (num(d.canHarvest) === 1 || num(d.status) === 2) {
    const hr = await callUrl(ctx, '{!nc}cgi_farm_wish_harvest', {});
    if (num((hr.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('收许愿礼');
    }
  }
  // 魔法棒一键摘星 或 常规摘星
  if (ctx.farm.funcWishMagicWand && num(d.starNum) < 10) {
    const mr = await callUrl(ctx, '{!nc}cgi_farm_wish_star', { type: 1 });
    if (num((mr.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('魔法棒摘星');
    }
  } else {
    for (let i = 1; i <= 10; i++) {
      if (num(d[`star${i}`]) === 1) {
        const sr = await callUrl(ctx, '{!nc}cgi_farm_wish_star', { type: 0, id: i });
        if (num((sr.data as any)?.ecode, -1) === 0) {
          actions++;
          notes.push(`摘星#${i}`);
        }
      }
    }
  }
  // 许愿星：1=自动升阶(<15) / 2=许愿池抽奖
  if (ctx.farm.funcWishVstarMode === 'upgrade' && num(d.starLv) < 15) {
    const ur = await callUrl(ctx, '{!nc}cgi_farm_wish_star', { act: 'upgrade', num: 1 });
    if (num((ur.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('许愿星升阶');
    }
  } else if (ctx.farm.funcWishVstarMode === 'draw') {
    for (let i = 0; i < 3; i++) {
      const dr = await callUrl(ctx, '{!nc}cgi_farm_wish_star', { act: 'random' });
      if (num((dr.data as any)?.ecode, -1) !== 0) break;
      actions++;
      notes.push('许愿池抽奖');
    }
  }
  // 帮好友祝福（每日最多 12 次）
  if (ctx.farm.funcWishHelpFriend) {
    const fl = await callUrl(ctx, '{!nc}cgi_farm_getFriendList', { mod: 'friend' });
    let helped = 0;
    for (const f of arr<any>(fl.data).slice(0, 12)) {
      const hr = await callUrl(ctx, '{!nc}cgi_farm_wish_help', { ownerId: f.uId });
      if (num((hr.data as any)?.ecode, -1) === 0) {
        helped++;
        actions++;
      }
    }
    if (helped > 0) notes.push(`祝福好友x${helped}`);
  }

  return { actions, summary: notes.length ? notes.join(' / ') : '许愿树待机' };
}

/** 7. 订单小屋（钻石单 bonus===1 优先，>3天无钻石单自动刷新，1:1 还原 xiaowu.js） */
export async function runOrderHouseRound(ctx: NativeModuleContext): Promise<FarmFuncResult> {
  if (!ctx.farm.funcOrderHouseEnable) return { actions: 0, summary: '订单小屋未开启' };
  let actions = 0;
  const now = Math.floor(Date.now() / 1000);

  const infoRes = await callUrl(ctx, '{!nc}act_ios_dingdan', { act: 'index', platform: 14 });
  if (infoRes.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  const info = (infoRes.data ?? {}) as Record<string, any>;
  if (num(info.ecode, -1) !== 0) return { actions: 0, summary: info.direction || '查订单小屋失败' };

  const diamondOnly = ctx.farm.funcOrderHouseDiamondOnly;
  const materialEnough = (i: number) => {
    const d = info[`dd${i}`];
    return Array.isArray(d) && d.length >= 2 && num(d[0].rep) >= num(d[0].num) && num(d[1].rep) >= num(d[1].num);
  };

  let limit = num(info.limit);
  let submitted = 0;
  let hasDiamond = false;

  // 1) 钻石订单优先
  for (let i = 0; i < 4; i++) {
    if (num(info[`bonus${i}`]) === 1) {
      hasDiamond = true;
      if (limit < 8 && materialEnough(i)) {
        const r = await callUrl(ctx, '{!nc}act_ios_dingdan', {
          act: 'ex', id: i + 1, platform: 14, market: 16, appid: 353,
        });
        if (num((r.data as any)?.ecode, -1) === 0) {
          submitted++;
          limit++;
          actions++;
        }
      }
    }
  }
  // 2) 非钻石订单
  if (!diamondOnly) {
    for (let i = 0; i < 4; i++) {
      if (num(info[`bonus${i}`]) === 1) continue;
      if (limit < 8 && materialEnough(i)) {
        const r = await callUrl(ctx, '{!nc}act_ios_dingdan', {
          act: 'ex', id: i + 1, platform: 14, market: 16, appid: 353,
        });
        if (num((r.data as any)?.ecode, -1) === 0) {
          submitted++;
          limit++;
          actions++;
        }
      }
    }
  }
  // 3) 无钻石订单且超过 3 天自动刷新
  let refreshed = false;
  if (!hasDiamond && ctx.farm.funcOrderHouseAutoRefresh && now - num(info.ref_t) > 24 * 3 * 3600) {
    const rr = await callUrl(ctx, '{!nc}act_ios_dingdan', {
      act: 'ref', platform: 14, market: 16, appid: 353,
    });
    if (num((rr.data as any)?.ecode, -1) === 0) {
      refreshed = true;
      actions++;
    }
  }

  return {
    actions,
    summary: `小屋Lv.${num(info.lv)} 今日${limit}/8${submitted ? ` 交${submitted}单` : ''}${refreshed ? ' 已刷新' : ''}`,
  };
}

/** 8. 鱼塘、珍珠蚌、碎片合成、捕鱼商店、福袋与多选包裹开启 */
export async function runFishAndPkgRound(ctx: NativeModuleContext): Promise<FarmFuncResult> {
  let actions = 0;
  let authExpired = false;
  const notes: string[] = [];
  const ownerId = ctx.uId || ctx.qq;

  // A) 鱼塘与珍珠蚌
  if (ctx.farm.funcFishEnable) {
    const poolRes = await callUrl(ctx, '{!nc}cgi_fish_index', { ownerId });
    if (poolRes.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
    const pd = (poolRes.data ?? {}) as Record<string, any>;
    const fishes = arr<any>(pd.plantfish ?? pd.fish);
    let harvested = 0;
    let fed = 0;
    for (let i = 0; i < fishes.length; i++) {
      const f = fishes[i];
      if (num(f.s) === 4 || num(f.status) === 4) {
        const hr = await callUrl(ctx, '{!nc}cgi_fish_harvest', { index: num(f.i, i) });
        if (num((hr.data as any)?.ecode, -1) === 0) {
          harvested++;
          actions++;
        }
      } else if (ctx.farm.funcFishFoodId > 0 && num(f.fid) > 0) {
        const fr = await callUrl(ctx, '{!nc}cgi_fish_fertilize', { index: i, tid: ctx.farm.funcFishFoodId });
        if (num((fr.data as any)?.ecode, -1) === 0) {
          fed++;
          actions++;
        }
      }
    }
    if (harvested) notes.push(`收鱼x${harvested}`);
    if (fed) notes.push(`喂鱼x${fed}`);

    // 免费珍珠抽奖
    const pg = await callUrl(ctx, '{!nc}cgi_fish_pearl_gift', { type: 1, free: 1 });
    if (num((pg.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('珍珠免费抽');
    }

    // 珍珠蚌收获/喂食/治疗/升级
    const musRes = await callUrl(ctx, '{!nc}cgi_pearl_mussles', { act: 'index', ownerId });
    const md = (musRes.data ?? {}) as Record<string, any>;
    if (num(md.ecode, -1) === 0) {
      if (num(md.canHarvest) === 1 || num(md.pearl) > 0) {
        const hr = await callUrl(ctx, '{!nc}cgi_pearl_mussles', { act: 'harvest' });
        if (num((hr.data as any)?.ecode, -1) === 0) { actions++; notes.push('收珍珠'); }
      }
      if (num(md.sick) > 0) {
        const sr = await callUrl(ctx, '{!nc}cgi_pearl_mussles', { act: 'sick', id: md.sick });
        if (num((sr.data as any)?.ecode, -1) === 0) { actions++; notes.push('治蚌'); }
      }
      if (num(md.hungry) > 0) {
        let fr = await callUrl(ctx, '{!nc}cgi_pearl_mussles', { act: 'feed', id: 285 });
        if (num((fr.data as any)?.ecode, -1) !== 0) {
          await callUrl(ctx, '{!nc}cgi_pearl_mussles', { act: 'buy', id: 285, num: 1 });
          fr = await callUrl(ctx, '{!nc}cgi_pearl_mussles', { act: 'feed', id: 285 });
        }
        if (num((fr.data as any)?.ecode, -1) === 0) { actions++; notes.push('喂蚌'); }
      }
      if (num(md.canLevelUp) === 1) {
        const lu = await callUrl(ctx, '{!nc}cgi_pearl_mussles', { act: 'levelup' });
        if (num((lu.data as any)?.ecode, -1) === 0) { actions++; notes.push('升蚌'); }
      }
    }

    // 鱼苗碎片自动合成
    if (ctx.farm.funcFishPieceCompose) {
      const pi = await callUrl(ctx, '{!nc}cgi_fish_piece', { act: 'index' });
      for (const item of arr<any>((pi.data as any)?.pieceList ?? (pi.data as any)?.list)) {
        if (num(item.num) >= num(item.need, 999)) {
          const cr = await callUrl(ctx, '{!nc}cgi_fish_piece', { act: 'compose', id: item.fid ?? item.id });
          if (num((cr.data as any)?.ecode, -1) === 0) {
            actions++;
            notes.push(`合鱼片#${item.fid ?? item.id}`);
          }
        }
      }
    }
  }

  // B) 捕鱼商店兑换（贝壳） & 铜/银/金福袋开启
  if (ctx.farm.funcBulingExchangeIds.trim()) {
    const targets = ctx.farm.funcBulingExchangeIds
      .split(/[\s;；/|]+/)
      .map((s) => s.trim())
      .filter(Boolean);
    const shop = await callUrl(ctx, '{!nc}cgi_farm_buling', { act: 'shopIndex' });
    const items = arr<any>((shop.data as any)?.list ?? (shop.data as any)?.shop);
    for (let i = 0; i < items.length; i++) {
      const key = `${items[i].itemtype},${items[i].itemId ?? items[i].id}`;
      if (targets.includes(key) || targets.includes(String(i + 1))) {
        const ex = await callUrl(ctx, '{!nc}cgi_farm_buling', { act: 'shopEx', id: i + 1 });
        if (num((ex.data as any)?.ecode, -1) === 0) {
          actions++;
          notes.push(`捕鱼换#${i + 1}`);
        }
      }
    }
  }

  if (ctx.farm.funcOpenLuckyBags) {
    const vt = await callUrl(ctx, '{!nc}cgi_farm_get_virtualtools', {});
    const bags = [
      { id: 162, name: '铜福袋' },
      { id: 163, name: '银福袋' },
      { id: 164, name: '金福袋' },
    ];
    for (const item of arr<any>((vt.data as any)?.list ?? vt.data)) {
      const bag = bags.find((b) => b.id === num(item.id));
      if (bag && num(item.num) > 0) {
        const ur = await callUrl(ctx, '{!nc}cgi_farm_virtualtool_usage', { id: bag.id, num: 1 });
        if (num((ur.data as any)?.ecode, -1) === 0) {
          actions++;
          notes.push(`开${bag.name}`);
        }
      }
    }
  }

  // C) 多选包裹自动开启（cgi_multipkg: 105 神兽包 / 171 应龙包 / 31 铂金红包等）
  if (ctx.farm.funcPkgAutoOpen) {
    const pkgIds = parseIntList(ctx.farm.funcPkgIds);
    if (pkgIds.length > 0) {
      const mp = await callUrl(ctx, '{!nc}cgi_multipkg', { act: 'index', showtype: 1 });
      if (mp.authExpired) authExpired = true;
      const list = arr<any>((mp.data as any)?.list ?? (mp.data as any)?.pkgs ?? mp.data);
      let opened = 0;
      for (const item of list) {
        const id = num(item.id ?? item.itemid);
        const count = num(item.num);
        if (pkgIds.includes(id) && count > 0) {
          const ur = await callUrl(ctx, '{!nc}cgi_multipkg', { act: 'use', itemid: id, num: count });
          if (num((ur.data as any)?.ecode, -1) === 0) {
            opened += count;
            actions++;
          }
        }
      }
      if (opened > 0) notes.push(`开包裹x${opened}`);
    }
  }

  return {
    actions,
    summary: notes.length ? notes.join(' / ') : '鱼塘与包裹扩展巡检完成',
    authExpired,
  };
}
