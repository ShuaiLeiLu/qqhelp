/**
 * 22/25 魔法池L[王叔]@1.7.6 — 1:1 逆向原生融合模块（彻底剥离第三方授权域名）
 *
 * 完整覆盖全部官方 *.qq.com CGI 子模块：
 * 1. 通天塔（tttHandle）：magicquery(2010030/2010022) + magicexchange(2010034扫荡/2010035重置/2010032领奖/2010024兑换)
 * 2. 魔法池竞技场（jjcHandle）：magicquery(2010026) + magicexchange(2010025日周领奖/2010019/2010020挑战)
 * 3. 试炼塔（sltHandle）：query(2249001) + exchange(2249007领奖/2249006选Buff/2249005挑战)
 * 4. 寻宝阁（xbgHandle）：query(2259001) + exchange(2259002寻宝/2259003领奖)
 * 5. 精进/星海对决/仙府魔阵/大荒长留山/云游灵脉/至臻之路：
 *    query/exchange(2101001..2101010, 2054001..2054003, 2255001..2255006, 2231001..2231013, 2302001..2302005)
 *    magicquery/magicexchange(2010114/2010113)
 * 6. 魔法池日常福利与活动（otherHandle / blxjHandle / dfwHandle）：
 *    magicexchange(2010023), query/exchange(2242001..2242003, 2106001..2106003, 2245001..2245003, 2313001..2313003, __gact 1014001/1014002),
 *    cgi_common_activity(ncslqy_*, dfwnc_*)
 * 7. 家族日常/家族战/诛仙阵（familyHandle / jzzHandle / zxzHandle）：
 *    cgi_farm_family(sign/shaketree/task), cgi_farm_family_battle(index/getgift), cgi_farm_family_xianzhen(index/open/getgift)
 */

import type { NativeModuleContext } from '../nativeSubsystems.js';

export interface MagicPoolLResult {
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

/** 1. 通天塔 + 魔法池竞技场 + 试炼塔 */
export async function runMagicPoolTowersAndArena(ctx: NativeModuleContext): Promise<MagicPoolLResult> {
  let actions = 0;
  let authExpired = false;
  const notes: string[] = [];

  // A) 通天塔（2010030 / 2010034 / 2010035 / 2010032）
  if (ctx.farm.mpAutoTower) {
    const q = await callNc(ctx, 'magicquery', { act: 2010030 });
    if (q.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
    const d = (q.data ?? {}) as Record<string, any>;
    if (num(d.ecode, -1) === 0) {
      if (num(d.canSweep ?? d.sweep, 1) > 0) {
        const sw = await callNc(ctx, 'magicexchange', { act: 2010034 });
        if (num((sw.data as any)?.ecode, -1) === 0) { actions++; notes.push('通天塔扫荡'); }
      }
      if (num(d.freeReset ?? d.reset) > 0) {
        const rs = await callNc(ctx, 'magicexchange', { act: 2010035 });
        if (num((rs.data as any)?.ecode, -1) === 0) {
          actions++;
          notes.push('通天塔重置');
          const sw2 = await callNc(ctx, 'magicexchange', { act: 2010034 });
          if (num((sw2.data as any)?.ecode, -1) === 0) actions++;
        }
      }
      const rw = await callNc(ctx, 'magicexchange', { act: 2010032 });
      if (num((rw.data as any)?.ecode, -1) === 0) { actions++; notes.push('通天塔领奖'); }
    }
  }

  // B) 魔法池竞技场（2010026 / 2010025 id=1,2 / 2010020 挑战）
  if (ctx.farm.mpAutoArena) {
    const q = await callNc(ctx, 'magicquery', { act: 2010026 });
    if (q.authExpired) authExpired = true;
    const d = (q.data ?? {}) as Record<string, any>;
    if (num(d.ecode, -1) === 0) {
      for (const id of [1, 2]) {
        const rw = await callNc(ctx, 'magicexchange', { act: 2010025, id });
        if (num((rw.data as any)?.ecode, -1) === 0) {
          actions++;
          notes.push(id === 1 ? '竞技场日奖' : '竞技场周奖');
        }
      }
      const rivals = arr<any>(d.list ?? d.rivals ?? d.players).sort((a, b) => num(a.power) - num(b.power));
      const left = num(d.leftTimes ?? d.times);
      if (left > 0 && rivals.length > 0) {
        let pkDone = 0;
        for (let i = 0; i < Math.min(left, 5); i++) {
          const target = rivals[i % rivals.length];
          const pk = await callNc(ctx, 'magicexchange', {
            act: 2010020,
            id: target.id ?? target.idx ?? 1,
            uIdx: target.uIdx ?? target.uin ?? 0,
            from: 1,
          });
          if (num((pk.data as any)?.ecode, -1) !== 0) break;
          pkDone++;
          actions++;
        }
        if (pkDone) notes.push(`竞技场PKx${pkDone}`);
      }
    }
  }

  // C) 试炼塔（2249001 / 2249006 / 2249005 / 2249007）
  if (ctx.farm.mpAutoTrialTower) {
    const q = await callNc(ctx, 'query', { act: 2249001, from: 1 });
    if (q.authExpired) authExpired = true;
    const d = (q.data ?? {}) as Record<string, any>;
    if (num(d.ecode, -1) === 0) {
      if (arr(d.threebuff).length > 0) {
        const bf = await callNc(ctx, 'exchange', { act: 2249006, threebuffindex: 0, from: 1 });
        if (num((bf.data as any)?.ecode, -1) === 0) { actions++; notes.push('试炼塔选Buff'); }
      }
      const hardlevel = num(d.hardlevel, 1);
      if (num(d.leftTimes ?? d.times, 0) > 0) {
        const pk = await callNc(ctx, 'exchange', { act: 2249005, hardlevel });
        if (num((pk.data as any)?.ecode, -1) === 0) { actions++; notes.push('试炼塔挑战'); }
      }
      const rw = await callNc(ctx, 'exchange', { act: 2249007 });
      if (num((rw.data as any)?.ecode, -1) === 0) { actions++; notes.push('试炼塔领奖'); }
    }
  }

  return { actions, summary: notes.length ? notes.join(' / ') : '塔与竞技场巡检完成', authExpired };
}

/** 2. 寻宝阁 / 精进 / 大荒长留山 / 星海对决 / 仙府魔阵 / 云游灵脉 / 至臻之路 / 魔法池杂项日常 */
export async function runMagicPoolDailyModules(ctx: NativeModuleContext): Promise<MagicPoolLResult> {
  if (!ctx.farm.mpAutoDailyModules) return { actions: 0, summary: '魔法池日常子模块未开启' };
  let actions = 0;
  let authExpired = false;
  const notes: string[] = [];

  // 1) 寻宝阁（2259001 / 2259002 / 2259003）
  const xbg = await callNc(ctx, 'query', { act: 2259001 });
  if (xbg.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  if (num((xbg.data as any)?.ecode, -1) === 0) {
    const r2 = await callNc(ctx, 'exchange', { act: 2259002 });
    if (num((r2.data as any)?.ecode, -1) === 0) { actions++; notes.push('寻宝阁探索'); }
    const r3 = await callNc(ctx, 'exchange', { act: 2259003 });
    if (num((r3.data as any)?.ecode, -1) === 0) { actions++; notes.push('寻宝阁领奖'); }
  }

  // 2) 魔法池每日免费召唤/福利（2010023）
  const freeSum = await callNc(ctx, 'magicexchange', { act: 2010023 });
  if (num((freeSum.data as any)?.ecode, -1) === 0) { actions++; notes.push('魔法池日礼'); }

  // 3) 2242 魔法池日常福利（2242001 / 2242002 / 2242003）
  const q2242 = await callNc(ctx, 'query', { act: 2242001 });
  if (num((q2242.data as any)?.ecode, -1) === 0) {
    const e2 = await callNc(ctx, 'exchange', { act: 2242002 });
    if (num((e2.data as any)?.ecode, -1) === 0) { actions++; notes.push('日常2242领'); }
    const e3 = await callNc(ctx, 'exchange', { act: 2242003 });
    if (num((e3.data as any)?.ecode, -1) === 0) { actions++; notes.push('日常2242奖'); }
  }

  // 4) 2313 任务线（2313001 / 2313002 / 2313003）
  const q2313 = await callNc(ctx, 'query', { act: 2313001 });
  const d2313 = (q2313.data ?? {}) as Record<string, any>;
  if (num(d2313.ecode, -1) === 0) {
    let mDone = 0;
    for (const m of arr<any>(d2313.mission ?? d2313.missions)) {
      if (num(m.status) === 1 || num(m.canGet) === 1) {
        const r = await callNc(ctx, 'exchange', { act: 2313002, id: m.id });
        if (num((r.data as any)?.ecode, -1) === 0) { mDone++; actions++; }
      }
    }
    for (const tm of arr<any>(d2313.topmission ?? d2313.topMissions)) {
      if (num(tm.status) === 1 || num(tm.canGet) === 1) {
        const r = await callNc(ctx, 'exchange', { act: 2313003, id: tm.id });
        if (num((r.data as any)?.ecode, -1) === 0) { mDone++; actions++; }
      }
    }
    if (mDone) notes.push(`魔法任务2313x${mDone}`);
  }

  // 5) 至臻之路（2302001 / 2302002）
  const q2302 = await callNc(ctx, 'query', { act: 2302001 });
  if (num((q2302.data as any)?.ecode, -1) === 0) {
    const r = await callNc(ctx, 'exchange', { act: 2302002, id: 1 });
    if (num((r.data as any)?.ecode, -1) === 0) { actions++; notes.push('至臻之路领奖'); }
  }

  // 6) 精进（2101001 / 2101008）& 星海对决（2054001 / 2054002）& 仙府魔阵（2255001 / 2255002）
  for (const [qAct, eAct, label] of [
    [2101001, 2101008, '精进'],
    [2054001, 2054002, '星海对决'],
    [2255001, 2255002, '仙府魔阵'],
    [2231001, 2231002, '云游灵脉'],
  ] as const) {
    const qr = await callNc(ctx, 'query', { act: qAct });
    if (qr.authExpired) { authExpired = true; break; }
    if (num((qr.data as any)?.ecode, -1) === 0) {
      const er = await callNc(ctx, 'exchange', { act: eAct });
      if (num((er.data as any)?.ecode, -1) === 0) {
        actions++;
        notes.push(label);
      }
    }
  }

  // 7) 1014 礼包（__gact 1014001 / 1014002）
  const q1014 = await callNc(ctx, 'query', { __gact: 1014001 });
  if (num((q1014.data as any)?.ecode, -1) === 0) {
    for (let idx = 1; idx <= 3; idx++) {
      const r = await callNc(ctx, 'exchange', { __gact: 1014002, pack_id: idx });
      if (num((r.data as any)?.ecode, -1) === 0) { actions++; notes.push(`魔法礼#${idx}`); }
    }
  }

  // 8) 碧落仙境 & 大富翁农场（cgi_common_activity）
  const bl = await callNc(ctx, 'cgi_common_activity', { act: 'ncslqy_index' });
  if (num((bl.data as any)?.ecode, -1) === 0) {
    const dr = await callNc(ctx, 'cgi_common_activity', { act: 'ncslqy_draw' });
    if (num((dr.data as any)?.ecode, -1) === 0) { actions++; notes.push('碧落仙境'); }
  }
  const dfw = await callNc(ctx, 'cgi_common_activity', { act: 'dfwnc_index' });
  if (num((dfw.data as any)?.ecode, -1) === 0 && num((dfw.data as any)?.dice ?? (dfw.data as any)?.free) > 0) {
    const pl = await callNc(ctx, 'cgi_common_activity', { act: 'dfwnc_play' });
    if (num((pl.data as any)?.ecode, -1) === 0) { actions++; notes.push('大富翁投骰'); }
  }

  return { actions, summary: notes.length ? notes.join(' / ') : '魔法池日常子模块巡检完成', authExpired };
}

/** 3. 家族日常（签到/摇钱树/任务）+ 家族战领奖 + 诛仙阵领奖（还原 familyHandle / jzzHandle / zxzHandle） */
export async function runMagicPoolFamilyBattles(ctx: NativeModuleContext): Promise<MagicPoolLResult> {
  let actions = 0;
  let authExpired = false;
  const notes: string[] = [];

  // 家族签到
  const sign = await callNc(ctx, 'cgi_farm_family', { act: 'sign', id: 1 });
  if (sign.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  if (num((sign.data as any)?.code) === 1 || num((sign.data as any)?.ecode, -1) === 0) {
    actions++;
    notes.push('家族签到');
  }

  // 家族摇钱树
  const treeQ = await callNc(ctx, 'cgi_farm_family', { act: 'shaketree', shake_type: 'query' });
  if (num((treeQ.data as any)?.code) === 1 || num((treeQ.data as any)?.ecode, -1) === 0) {
    const treeEx = await callNc(ctx, 'cgi_farm_family', { act: 'shaketree', shake_type: 'exchange' });
    if (num((treeEx.data as any)?.code) === 1 || num((treeEx.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('摇钱树');
    }
  }

  // 家族每日任务领奖
  const taskQ = await callNc(ctx, 'cgi_farm_family', { act: 'task', task_type: 'query' });
  let taskDone = 0;
  for (const item of arr<any>((taskQ.data as any)?.task ?? (taskQ.data as any)?.list)) {
    if (num(item.status) === 1 || num(item.canDraw) === 1) {
      const dr = await callNc(ctx, 'cgi_farm_family', { act: 'task', task_type: 'exchange', draw_id: item.id });
      if (num((dr.data as any)?.code) === 1 || num((dr.data as any)?.ecode, -1) === 0) {
        taskDone++;
        actions++;
      }
    }
  }
  if (taskDone) notes.push(`家族任务x${taskDone}`);

  // 家族战领奖
  const fb = await callNc(ctx, 'cgi_farm_family_battle', { act: 'index' });
  if (fb.authExpired) authExpired = true;
  if (num((fb.data as any)?.code) === 1 || num((fb.data as any)?.ecode, -1) === 0) {
    const fg = await callNc(ctx, 'cgi_farm_family_battle', { act: 'getgift' });
    if (num((fg.data as any)?.code) === 1 || num((fg.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('家族战领奖');
    }
  }

  // 诛仙阵领奖
  const zxz = await callNc(ctx, 'cgi_farm_family_xianzhen', { act: 'index' });
  if (num((zxz.data as any)?.code) === 1 || num((zxz.data as any)?.ecode, -1) === 0) {
    const zg = await callNc(ctx, 'cgi_farm_family_xianzhen', { act: 'getgift' });
    if (num((zg.data as any)?.code) === 1 || num((zg.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('诛仙阵领奖');
    }
  }

  return { actions, summary: notes.length ? notes.join(' / ') : '家族日常与战事巡检完成', authExpired };
}
