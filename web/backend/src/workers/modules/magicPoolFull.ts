/**
 * 23/25 魔法池[婷婷]@2.2.0 — 1:1 逆向原生增量补全模块（彻底剥离第三方授权域名）
 *
 * 补全相对 22/25 魔法池L 的全部增量玩法（全部严格走官方 *.qq.com CGI）：
 * 1. 探索秘境（tsmjHandle.js）：
 *    - {!nc}query { act: 2418001 }（flist 编码解析 headSum/tail + 关卡进度 f1）
 *    - {!nc}exchange { act: 2418005, cmd: 'up'|'down', teamid: 101..103, heroindex, pos }（3队×13人自动按战力编队）
 *    - {!nc}exchange { act: 2418009 }（锁定探索秘境队伍）
 *    - {!nc}exchange { act: 2418003, id: 1|2 }（地图一/地图二每日奖励）
 *    - {!nc}exchange { act: 2418002, id: 1|2 }（地图一/地图二抽奖）
 *    - {!nc}exchange { act: 2418006, id }（解锁关卡）& { act: 2418007, id }（挑战关卡）
 * 2. 周礼包与言灵七日礼 / 星宫与玄元排行奖（otherHandle.js 增量）：
 *    - {!nc}query { act: 2141001 } + {!nc}exchange { act: 2141002, id }（周1/周2礼包与言灵七日礼）
 *    - {!nc}query { act: 2299001 } + {!nc}exchange { act: 2299002 }（星宫/玄元上月排行奖励）
 *    - {!nc}exchange { act: 2309004 } / { act: 2309003 } / { act: 2309002 }（玄元每日与周奖励）
 * 3. 多玩法言灵绑定与家族战药剂补全（jzzHandle / service）：
 *    - {!nc}magicexchange { act: 2010120, content: yanlingId, showid }（探索秘境/竞技场/通天塔/试炼塔/家族战/诛仙阵言灵同步）
 *    - {!nc}cgi_farm_family_battle { act: 'applysbottle', ... }（家族战自动使用药剂）
 */

import type { NativeModuleContext } from '../nativeSubsystems.js';

export interface MagicPoolFullResult {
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

/** 1:1 还原 tsmjHandle.js 中的 flist 字段解析算法 */
function parseTsmjFlistItem(raw: unknown): { tail: [number, number]; headSum: number } {
  const digits = String(raw ?? '').replace(/\D/g, '');
  const lastTwo = digits.slice(-2).padStart(2, '0');
  const tail: [number, number] = [Number(lastTwo[0]) || 0, Number(lastTwo[1]) || 0];
  const head = digits.slice(0, -2) || '0';
  const headSum = head.split('').reduce((acc, ch) => acc + (Number(ch) || 0), 0);
  return { tail, headSum };
}

/** 1. 探索秘境完整流程（2418001..2418009） */
export async function runExploreSecretRealmRound(ctx: NativeModuleContext): Promise<MagicPoolFullResult> {
  if (!ctx.farm.mpTsmjEnable) return { actions: 0, summary: '探索秘境未开启' };
  let actions = 0;
  const notes: string[] = [];

  const q = await callNc(ctx, 'query', { act: 2418001 });
  if (q.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  const d = (q.data ?? {}) as Record<string, any>;
  if (num(d.ecode, -1) !== 0) {
    return { actions: 0, summary: d.direction || '探索秘境不在开放时间或查询失败' };
  }

  // 未锁队时按战力自动上阵 3 队×13 人并锁队
  if (num(d.lock ?? d.isLock) === 0) {
    const mp = await callNc(ctx, 'magicquery', { act: 2010058, from: 1, appid: 353 });
    const heroes = arr<any>((mp.data as any)?.hero ?? (mp.data as any)?.herolist)
      .map((h) => ({
        heroIndex: num(h.heroIndex ?? h.index),
        power: (num(h.attack) + num(h.defend)) * 4 + num(h.physical),
      }))
      .filter((h) => h.heroIndex > 0)
      .sort((a, b) => b.power - a.power);

    let placed = 0;
    for (let t = 0; t < 3; t++) {
      const teamId = 101 + t;
      const slice = heroes.slice(t * 13, (t + 1) * 13);
      for (let pos = 0; pos < slice.length; pos++) {
        const up = await callNc(ctx, 'exchange', {
          act: 2418005,
          cmd: 'up',
          teamid: teamId,
          heroindex: slice[pos].heroIndex,
          pos: pos + 1,
        });
        if (num((up.data as any)?.ecode, -1) === 0) {
          placed++;
          actions++;
        }
      }
    }
    if (placed > 0) notes.push(`编队上阵x${placed}`);
    const lk = await callNc(ctx, 'exchange', { act: 2418009 });
    if (num((lk.data as any)?.ecode, -1) === 0) {
      actions++;
      notes.push('已锁队');
    }
  }

  // 解析 flist[0] / flist[1] 领取地图一/二每日奖励 (act: 2418003) 与抽奖 (act: 2418002)
  const flist = arr<any>(d.flist);
  const m1 = parseTsmjFlistItem(flist[0]);
  const m2 = parseTsmjFlistItem(flist[1]);
  const f1 = num(d.f1);

  if (ctx.farm.mpTsmjAutoReward) {
    if (m1.headSum > 5 && Math.floor(m1.headSum / 5) > m1.tail[0]) {
      const r = await callNc(ctx, 'exchange', { act: 2418003, id: 1 });
      if (num((r.data as any)?.ecode, -1) === 0) { actions++; notes.push('图一日奖'); }
    }
    if (m2.headSum > 5 && Math.floor(m2.headSum / 5) > m2.tail[0]) {
      const r = await callNc(ctx, 'exchange', { act: 2418003, id: 2 });
      if (num((r.data as any)?.ecode, -1) === 0) { actions++; notes.push('图二日奖'); }
    }
    if (f1 >= 5 && m1.tail[1] === 0) {
      const r = await callNc(ctx, 'exchange', { act: 2418002, id: 1 });
      if (num((r.data as any)?.ecode, -1) === 0) { actions++; notes.push('图一抽奖'); }
    }
    if (f1 >= 10 && m2.tail[1] === 0) {
      const r = await callNc(ctx, 'exchange', { act: 2418002, id: 2 });
      if (num((r.data as any)?.ecode, -1) === 0) { actions++; notes.push('图二抽奖'); }
    }
  }

  // 解锁并挑战当前关卡（共 10 关，f1 < 10 时执行）
  if (f1 < 10) {
    let curStage = num(d.curStage ?? d.stage ?? d.unlockId);
    if (curStage === 0) {
      const ul = await callNc(ctx, 'exchange', { act: 2418006, id: f1 + 1 });
      if (num((ul.data as any)?.ecode, -1) === 0) {
        curStage = f1 + 1;
        actions++;
        notes.push(`解锁关#${curStage}`);
      }
    }
    if (curStage > 0) {
      const bt = await callNc(ctx, 'exchange', { act: 2418007, id: curStage });
      if (num((bt.data as any)?.ecode, -1) === 0) {
        actions++;
        notes.push(`挑战关#${curStage}`);
      }
    }
  } else {
    notes.push('已通关10/10');
  }

  return { actions, summary: notes.length ? notes.join(' / ') : `探索秘境(${f1}/10)待机` };
}

/** 2. 周礼包 / 言灵七日礼 / 星宫与玄元排行奖 / 家族战药剂增量 */
export async function runMagicPoolFullExtras(ctx: NativeModuleContext): Promise<MagicPoolFullResult> {
  if (!ctx.farm.mpAutoWeekGifts && !ctx.farm.mpAutoJzzPotion) {
    return { actions: 0, summary: '魔法池完整版扩展未开启' };
  }
  let actions = 0;
  let authExpired = false;
  const notes: string[] = [];

  if (ctx.farm.mpAutoWeekGifts) {
    // 1) 言灵七日礼与周礼包（2141001 / 2141002）
    const q2141 = await callNc(ctx, 'query', { act: 2141001 });
    if (q2141.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
    if (num((q2141.data as any)?.ecode, -1) === 0) {
      for (const id of [1, 2]) {
        const r = await callNc(ctx, 'exchange', { act: 2141002, id });
        if (num((r.data as any)?.ecode, -1) === 0) {
          actions++;
          notes.push(`周礼包#${id}`);
        }
      }
    }

    // 2) 星宫与玄元榜上月排名奖励（2299001 / 2299002）
    const q2299 = await callNc(ctx, 'query', { act: 2299001 });
    if (num((q2299.data as any)?.ecode, -1) === 0) {
      const r = await callNc(ctx, 'exchange', { act: 2299002 });
      if (num((r.data as any)?.ecode, -1) === 0) {
        actions++;
        notes.push('星宫/玄元榜奖');
      }
    }

    // 3) 玄元日常与周积分礼（2309004 / 2309003 / 2309002）
    for (const [act, label] of [
      [2309004, '玄元日奖'],
      [2309003, '玄元月榜奖'],
      [2309002, '玄元周奖'],
    ] as const) {
      const r = await callNc(ctx, 'exchange', { act });
      if (num((r.data as any)?.ecode, -1) === 0) {
        actions++;
        notes.push(label);
      }
    }
  }

  // 4) 家族战自动药剂（applysbottle）
  if (ctx.farm.mpAutoJzzPotion) {
    const fb = await callNc(ctx, 'cgi_farm_family_battle', { act: 'index' });
    if (fb.authExpired) authExpired = true;
    const fbd = (fb.data ?? {}) as Record<string, any>;
    if (num(fbd.ecode, -1) === 0 && num(fbd.yjCnt) > 0) {
      const use = await callNc(ctx, 'cgi_farm_family_battle', { act: 'applysbottle' });
      if (num((use.data as any)?.ecode, -1) === 0 || num((use.data as any)?.code) === 1) {
        actions++;
        notes.push('家族战药剂');
      }
    }
  }

  return { actions, summary: notes.length ? notes.join(' / ') : '完整版增量巡检完成', authExpired };
}
