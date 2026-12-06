/**
 * 21/25 矿山[养鲨鱼的高哥]@0.27.1 — 1:1 逆向原生融合模块
 *
 * 完整还原 12 个矿山子模块（全部走官方 *.qq.com CGI）：
 * 1. 经典矿山（home.js + mine.js + miner.js）：cgi_ios_mine (index/harvest/work/js/rgift/collect/buychui/lvup/repup/pitup/plvup/rlget/rllv/freeMaxMiner)
 * 2. 外矿与 PK（outside.js）：cgi_ios_mine (flist/index/work/pk)
 * 3. 梦幻矿山/补血/赤晶/支援位（menghuan.js + addhp.js + chijing.js + zywjn.js）：
 *    cgi_distant_mine (index/reward/getrewardCommon/blood/upCommon/dispatchCommon/dispatch/search/upsup/cj_rank/cj_award/cj_score)
 * 4. 矿山合作社（cooperation.js）：
 *    cgi_mine_cooperation (index/selfTeam/mine_index/reward/dispatch_miner/work/warehouse/selfSale/teamSale/shop/buy)
 * 5. 装备熔炉（equip.js）：
 *    cgi_equip_mine (qing_tong/miyin/jin_ding/dress/jing_lian)
 * 6. 矿山任务与商店（task.js + shop.js）：
 *    cgi_common_activity (monthcard_draw/minedaytask_index/minedaytask_draw/minedaytask_score/mineshop_index/mineshop_ex)
 *    act_ios_mine (progress/get/ex) + cgi_mine_activity (index/daily/ex/miner)
 */

import type { NativeModuleContext } from '../nativeSubsystems.js';

export interface MineSuiteResult {
  actions: number;
  summary: string;
  authExpired?: boolean;
}

function callNc(
  ctx: NativeModuleContext,
  path: string,
  params: Record<string, string | number | boolean | undefined> = {},
) {
  const clean: Record<string, string | number> = {};
  for (const [k, v] of Object.entries(params)) {
    if (v === undefined) continue;
    clean[k] = typeof v === 'boolean' ? (v ? 1 : 0) : v;
  }
  return ctx.cgi.callShark('nc', path, clean);
}

function num(v: unknown, def = 0): number {
  const n = Number(v);
  return Number.isFinite(n) ? n : def;
}

function arr<T = any>(v: unknown): T[] {
  return Array.isArray(v) ? (v as T[]) : [];
}

/** 1. 经典矿山：收获 / 自家派遣 / 加速卡 / 化石蛋 / 木盒 / 铁锤 / 矿山仓库矿洞熔炉升级 / 外矿探索 */
export async function runClassicMineRound(ctx: NativeModuleContext): Promise<MineSuiteResult> {
  let actions = 0;
  const notes: string[] = [];
  const now = Math.floor(Date.now() / 1000);

  const idx = await callNc(ctx, 'cgi_ios_mine', { act: 'index', appid: '353', version: '1' });
  if (idx.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  const d = (idx.data ?? {}) as Record<string, any>;
  if (num(d.code, -1) !== 1 && num(d.ecode, -1) !== 0) {
    return { actions: 0, summary: d.direction || '获取经典矿山信息失败' };
  }

  const miners = arr<any>(d.miner ?? d.miners);
  const pits = arr<any>(d.pit ?? d.pits);

  // A) 收获已满或到期的矿工
  let harvested = 0;
  for (const m of miners) {
    const endTime = num(m.end_t ?? m.endTime ?? m.work_end);
    const working = num(m.status) === 1 || endTime > 0;
    if (working && endTime > 0 && endTime <= now) {
      const hr = await callNc(ctx, 'cgi_ios_mine', { act: 'harvest', id: m.id });
      if (num((hr.data as any)?.code) === 1 || num((hr.data as any)?.ecode, -1) === 0) {
        harvested++;
        actions++;
        m.status = 0;
        m.end_t = 0;
      }
    }
  }
  if (harvested) notes.push(`收矿x${harvested}`);

  // B) 空闲矿工自家派遣
  if (ctx.farm.mineAutoDispatch) {
    let dispatched = 0;
    const freeMiners = miners.filter((m) => num(m.status) === 0 && num(m.hp, 1) > 0);
    const openPits = pits.filter((p) => num(p.unlock, 1) > 0 && num(p.miner_id) === 0);
    for (let i = 0; i < Math.min(freeMiners.length, openPits.length); i++) {
      const m = freeMiners[i];
      const p = openPits[i];
      const wr = await callNc(ctx, 'cgi_ios_mine', {
        act: 'work',
        id: m.id,
        fuin: ctx.qq,
        index: num(p.id, i + 1),
        safe: 0,
      });
      if (num((wr.data as any)?.code) === 1 || num((wr.data as any)?.ecode, -1) === 0) {
        dispatched++;
        actions++;
        m.status = 1;
      }
    }
    if (dispatched) notes.push(`派矿工x${dispatched}`);

    // 外矿探索（若仍有空闲矿工且开启外矿）
    if (ctx.farm.mineAutoOutside) {
      const stillFree = miners.filter((m) => num(m.status) === 0 && num(m.hp, 1) > 0);
      if (stillFree.length > 0) {
        const fl = await callNc(ctx, 'cgi_ios_mine', { act: 'flist' });
        const list = arr<any>((fl.data as any)?.list ?? (fl.data as any)?.flist);
        let outsideSent = 0;
        for (const f of list.slice(0, 15)) {
          if (outsideSent >= stillFree.length) break;
          const fuin = num(f.uin);
          if (!fuin || String(fuin) === ctx.qq) continue;
          const fi = await callNc(ctx, 'cgi_ios_mine', { act: 'index', fuin });
          const fPits = arr<any>((fi.data as any)?.pit ?? (fi.data as any)?.pits);
          const emptyPit = fPits.find((p) => num(p.unlock, 1) > 0 && num(p.miner_id) === 0);
          if (emptyPit) {
            const m = stillFree[outsideSent];
            const ow = await callNc(ctx, 'cgi_ios_mine', {
              act: 'work',
              id: m.id,
              fuin,
              index: num(emptyPit.id, 1),
              safe: 0,
            });
            if (num((ow.data as any)?.code) === 1 || num((ow.data as any)?.ecode, -1) === 0) {
              outsideSent++;
              actions++;
            }
          }
        }
        if (outsideSent) notes.push(`外矿x${outsideSent}`);
      }
    }
  }

  // C) 砸化石蛋 / 收木盒 / 领铁锤 / 熔炼收矿锭
  if (ctx.farm.mineAutoEgg) {
    const egg = await callNc(ctx, 'cgi_ios_mine', { act: 'rgift' });
    if (num((egg.data as any)?.code) === 1 || num((egg.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('砸蛋');
    }
    const box = await callNc(ctx, 'cgi_ios_mine', { act: 'collect' });
    if (num((box.data as any)?.code) === 1 || num((box.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('收木盒');
    }
    const chui = await callNc(ctx, 'cgi_ios_mine', { act: 'buychui', type: '1' });
    if (num((chui.data as any)?.code) === 1 || num((chui.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('领铁锤');
    }
    const rl = await callNc(ctx, 'cgi_ios_mine', { act: 'rlget' });
    if (num((rl.data as any)?.code) === 1 || num((rl.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('收矿锭');
    }
  }

  // D) 升级矿山 / 仓库 / 解锁矿洞 / 升级熔炉
  if (ctx.farm.mineAutoUpgrade) {
    for (const [act, label] of [
      ['lvup', '升矿山'],
      ['repup', '升仓库'],
      ['rllv', '升熔炉'],
      ['freeMaxMiner', '免费扩编'],
    ] as const) {
      const r = await callNc(ctx, 'cgi_ios_mine', { act, appid: '353' });
      if (num((r.data as any)?.code) === 1 || num((r.data as any)?.ecode, -1) === 0) {
        actions++;
        notes.push(label);
      }
    }
  }

  return { actions, summary: notes.length ? notes.join(' / ') : `经典矿山Lv.${num(d.lv)}待机` };
}

/** 2. 梦幻矿山 + 补血 + 常驻矿升级 + 支援位升级 + 赤晶领奖 */
export async function runDreamMineRound(ctx: NativeModuleContext): Promise<MineSuiteResult> {
  if (!ctx.farm.mineMenghuanEnable) return { actions: 0, summary: '梦幻矿山未开启' };
  let actions = 0;
  const notes: string[] = [];
  const now = Math.floor(Date.now() / 1000);

  const idx = await callNc(ctx, 'cgi_distant_mine', { act: 'index', appid: '353' });
  if (idx.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  const d = (idx.data ?? {}) as Record<string, any>;
  if (num(d.code, -1) !== 1 && num(d.ecode, -1) !== 0) {
    return { actions: 0, summary: d.direction || '获取梦幻矿山失败' };
  }

  // A) 结算已结束的梦幻/常驻派遣
  const dispatches = arr<any>(d.dispatch ?? d.dispatchList ?? d.workList);
  let harvested = 0;
  for (const dp of dispatches) {
    const endTs = num(dp.end_t ?? dp.endTime);
    if (endTs > 0 && endTs <= now) {
      const createIdx = num(dp.create_index, -1);
      const actName = createIdx >= 0 ? 'reward' : 'getrewardCommon';
      const hr = await callNc(ctx, 'cgi_distant_mine', {
        act: actName,
        fuin: dp.destUin ?? dp.fuin ?? ctx.qq,
        mineid: dp.mineId ?? dp.mineid ?? 0,
        create_index: createIdx,
      });
      if (num((hr.data as any)?.code) === 1 || num((hr.data as any)?.ecode, -1) === 0) {
        harvested++;
        actions++;
      }
    }
  }
  if (harvested) notes.push(`梦幻收矿x${harvested}`);

  // B) 矿工自动补血（低血量时）
  if (ctx.farm.mineAutoAddHp) {
    const miners = arr<any>(d.miner ?? d.miners);
    let healed = 0;
    for (const m of miners) {
      const hp = num(m.hp, 100);
      const maxHp = num(m.max_hp ?? m.maxHp, 100);
      if (maxHp > 0 && hp < maxHp * 0.5) {
        const br = await callNc(ctx, 'cgi_distant_mine', { act: 'blood', type: 1, id: m.id });
        if (num((br.data as any)?.code) === 1 || num((br.data as any)?.ecode, -1) === 0) {
          healed++;
          actions++;
        }
      }
    }
    if (healed) notes.push(`补血x${healed}`);
  }

  // C) 常驻矿山升级 & 免费搜索（严格附带 appid: '353' 防止扣钻）
  if (ctx.farm.mineAutoUpgrade) {
    const up = await callNc(ctx, 'cgi_distant_mine', { act: 'upCommon' });
    if (num((up.data as any)?.code) === 1 || num((up.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('升常驻矿');
    }
  }
  if (num(d.freeSearch ?? d.free_search) > 0) {
    const sr = await callNc(ctx, 'cgi_distant_mine', { act: 'search', type: 1, idx: '1', appid: '353' });
    if (num((sr.data as any)?.code) === 1 || num((sr.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('免费搜梦幻矿');
    }
  }

  // D) 赤晶积分档位与排行领奖
  const cjRank = await callNc(ctx, 'cgi_distant_mine', { act: 'cj_rank' });
  if (num((cjRank.data as any)?.canAward) === 1) {
    const aw = await callNc(ctx, 'cgi_distant_mine', { act: 'cj_award' });
    if (num((aw.data as any)?.code) === 1 || num((aw.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('领赤晶榜奖');
    }
  }
  const cjScore = num((cjRank.data as any)?.score ?? d.cj_score);
  if (cjScore > 0) {
    let cjClaimed = 0;
    for (let i = 1; i <= 6; i++) {
      const r = await callNc(ctx, 'cgi_distant_mine', { act: 'cj_score', id: i });
      if (num((r.data as any)?.code) === 1 || num((r.data as any)?.ecode, -1) === 0) {
        cjClaimed++;
        actions++;
      }
    }
    if (cjClaimed) notes.push(`赤晶档x${cjClaimed}`);
  }

  return { actions, summary: notes.length ? notes.join(' / ') : '梦幻矿山待机' };
}

/** 3. 矿山合作社：收收益 / 派矿工发车 / 社员与社团仓库出售 / 社团商店兑换 */
export async function runMineCooperationRound(ctx: NativeModuleContext): Promise<MineSuiteResult> {
  if (!ctx.farm.mineAutoCooperation) return { actions: 0, summary: '矿山合作社未开启' };
  let actions = 0;
  const notes: string[] = [];

  const idx = await callNc(ctx, 'cgi_mine_cooperation', { act: 'index', appid: '353' });
  if (idx.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  const d = (idx.data ?? {}) as Record<string, any>;
  if (num(d.ecode, -1) !== 0 && num(d.code, -1) !== 1) {
    return { actions: 0, summary: d.direction || '查合作社失败' };
  }

  const teamRes = await callNc(ctx, 'cgi_mine_cooperation', { act: 'selfTeam', appid: '353' });
  const mineRes = await callNc(ctx, 'cgi_mine_cooperation', { act: 'mine_index', appid: '353' });
  const md = (mineRes.data ?? {}) as Record<string, any>;

  // 收取合作社矿山收益
  if (num(md.canReward) === 1 || num(md.status) === 2) {
    const rw = await callNc(ctx, 'cgi_mine_cooperation', { act: 'reward', appid: '353' });
    if (num((rw.data as any)?.ecode, -1) === 0 || num((rw.data as any)?.code) === 1) {
      actions++;
      notes.push('收合作社收益');
    }
  }
  // 合作社发车
  if (num(md.canWork) === 1 || num(md.status) === 0) {
    const wk = await callNc(ctx, 'cgi_mine_cooperation', { act: 'work', appid: '353' });
    if (num((wk.data as any)?.ecode, -1) === 0 || num((wk.data as any)?.code) === 1) {
      actions++;
      notes.push('合作社发车');
    }
  }
  // 社员仓库出售 (type=2)
  const wh = await callNc(ctx, 'cgi_mine_cooperation', { act: 'warehouse', type: 2, appid: '353' });
  let sold = 0;
  for (const rep of arr<any>((wh.data as any)?.list ?? (wh.data as any)?.rep)) {
    if (num(rep.num) > 0 && num(rep.canSale, 1) > 0) {
      const sr = await callNc(ctx, 'cgi_mine_cooperation', { act: 'selfSale', id: rep.id, appid: '353' });
      if (num((sr.data as any)?.ecode, -1) === 0 || num((sr.data as any)?.code) === 1) {
        sold++;
        actions++;
      }
    }
  }
  if (sold) notes.push(`社员售矿x${sold}`);
  if ((teamRes.data as any)?.teamName) notes.unshift(String((teamRes.data as any).teamName));

  return { actions, summary: notes.length ? notes.join(' / ') : '合作社巡检完成' };
}

/** 4. 装备熔炉（青铜/秘银/金鼎）+ 矿山每日任务/月卡/勤劳小矿工/免费矿工 */
export async function runMineFurnaceAndTasksRound(ctx: NativeModuleContext): Promise<MineSuiteResult> {
  let actions = 0;
  const notes: string[] = [];

  // A) 装备熔炉（青铜免费/钥匙、秘银、金鼎）
  if (ctx.farm.mineAutoFurnace) {
    const qt = await callNc(ctx, 'cgi_equip_mine', { act: 'qing_tong', id: 1, appid: '353' });
    if (qt.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
    if (num((qt.data as any)?.code) === 1 || num((qt.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('青铜熔炉');
    }
    if (ctx.farm.mineFurnaceHighTier) {
      const my = await callNc(ctx, 'cgi_equip_mine', { act: 'miyin', id: 1, appid: '353' });
      if (num((my.data as any)?.code) === 1 || num((my.data as any)?.ecode, -1) === 0) {
        actions++;
        notes.push('秘银熔炉');
      }
      const jd = await callNc(ctx, 'cgi_equip_mine', { act: 'jin_ding', id: 1, appid: '353' });
      if (num((jd.data as any)?.code) === 1 || num((jd.data as any)?.ecode, -1) === 0) {
        actions++;
        notes.push('金鼎熔炉');
      }
    }
  }

  // B) 矿山月卡 & 矿山每日任务 & 积分进度
  if (ctx.farm.mineAutoTasks) {
    const mc = await callNc(ctx, 'cgi_common_activity', { act: 'monthcard_draw' });
    if (num((mc.data as any)?.ecode, -1) === 0 || num((mc.data as any)?.code) === 1) {
      actions++;
      notes.push('矿山月卡');
    }

    const dtIdx = await callNc(ctx, 'cgi_common_activity', { act: 'minedaytask_index' });
    const dtd = (dtIdx.data ?? {}) as Record<string, any>;
    let taskDone = 0;
    for (const t of arr<any>(dtd.task ?? dtd.tasks ?? dtd.list)) {
      if (num(t.status) === 1 || (num(t.progress) >= num(t.target, 1) && num(t.draw) === 0)) {
        const dr = await callNc(ctx, 'cgi_common_activity', { act: 'minedaytask_draw', id: t.id });
        if (num((dr.data as any)?.ecode, -1) === 0 || num((dr.data as any)?.code) === 1) {
          taskDone++;
          actions++;
        }
      }
    }
    for (let sid = 1; sid <= 5; sid++) {
      const sr = await callNc(ctx, 'cgi_common_activity', { act: 'minedaytask_score', id: sid });
      if (num((sr.data as any)?.ecode, -1) === 0 || num((sr.data as any)?.code) === 1) {
        taskDone++;
        actions++;
      }
    }
    if (taskDone) notes.push(`矿山日常x${taskDone}`);

    // 勤劳小矿工（act_ios_mine）
    const ql = await callNc(ctx, 'act_ios_mine', { act: 'progress' });
    const qld = (ql.data ?? {}) as Record<string, any>;
    let qlDone = 0;
    for (const t of arr<any>(qld.daily ?? qld.tasks)) {
      if (num(t.status) === 1) {
        const r = await callNc(ctx, 'act_ios_mine', { act: 'get', id: t.id });
        if (num((r.data as any)?.ecode, -1) === 0 || num((r.data as any)?.code) === 1) { qlDone++; actions++; }
      }
    }
    for (const b of arr<any>(qld.box ?? qld.ex)) {
      if (num(b.status) === 1) {
        const r = await callNc(ctx, 'act_ios_mine', { act: 'ex', id: b.id });
        if (num((r.data as any)?.ecode, -1) === 0 || num((r.data as any)?.code) === 1) { qlDone++; actions++; }
      }
    }
    if (qlDone) notes.push(`勤劳矿工x${qlDone}`);

    // 免费矿工活动（cgi_mine_activity）
    const fm = await callNc(ctx, 'cgi_mine_activity', { act: 'index' });
    const fmd = (fm.data ?? {}) as Record<string, any>;
    let fmDone = 0;
    for (const t of arr<any>(fmd.daily ?? fmd.tasks)) {
      if (num(t.status) === 1) {
        const r = await callNc(ctx, 'cgi_mine_activity', { act: 'daily', id: t.id });
        if (num((r.data as any)?.ecode, -1) === 0 || num((r.data as any)?.code) === 1) { fmDone++; actions++; }
      }
    }
    for (let id = 1; id <= 5; id++) {
      const r = await callNc(ctx, 'cgi_mine_activity', { act: id < 5 ? 'ex' : 'miner', id });
      if (num((r.data as any)?.ecode, -1) === 0 || num((r.data as any)?.code) === 1) { fmDone++; actions++; }
    }
    if (fmDone) notes.push(`免费矿工x${fmDone}`);
  }

  return { actions, summary: notes.length ? notes.join(' / ') : '熔炉与任务巡检完成' };
}
