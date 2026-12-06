/**
 * 25/25 活动[戒]@2.7.1 — 1:1 逆向原生增量补全模块
 *
 * 严格补全相对 24/25 农•活动[番茄] 的全部增量活动处理器（全部走官方 *.qq.com CGI）：
 * 1. 星聚汴梁 / 农神灵韵（Farm30XingJuBianLiang.js）：
 *    - {!nc}cgi_common_activity { act: 'ncslqy_index', platform: 14 }
 *    - { act: 'ncslqy_buy', id: 1, platform: 14 }（免费礼包 b1 === 0）
 *    - { act: 'ncslqy_draw', platform: 14 }（抽取奖励，受 activityAutoLottery 控制）
 *    - { act: 'ncslqy_cal', id: 1..6, platform: 14 }（累计礼包）
 *    - { act: 'ncslqy_ex', id, platform: 14 }（积分兑换，受 activityAutoExchange 控制）
 * 2. 魔法池周期任务活动（FarmMoFaChi.js）：
 *    - {!nc}query { act: '2245001', appid: '353' }
 *    - 精确阈值表 gift_limit (l1..l52) + 任务领奖 {!nc}exchange { act: '2245002', id: completeTimes + i * 10, appid: '353' }
 *    - 累进阶段 [4, 8, 12] 位掩码 (score_ex_flag & (1 << i)) === 0 领奖 {!nc}exchange { act: '2245003', id: i + 1, appid: '353' }
 */

import type { NativeModuleContext } from '../nativeSubsystems.js';

export interface ActivitiesExtResult {
  actions: number;
  summary: string;
  authExpired?: boolean;
}

const GIFT_LIMIT_2245: Record<string, number> = {
  l1: 1, l2: 5, l3: 10,
  l11: 1, l12: 3, l13: 5,
  l21: 1, l22: 3,
  l31: 5, l32: 10, l33: 30,
  l41: 5, l42: 10, l43: 30,
  l51: 1, l52: 2,
};

function num(v: unknown, def = 0): number {
  const n = Number(v);
  return Number.isFinite(n) ? n : def;
}

function arr<T = any>(v: unknown): T[] {
  return Array.isArray(v) ? (v as T[]) : [];
}

/** 执行 活动[戒]@2.7.1 增量活动（星聚汴梁 + 魔法池周期任务 2245） */
export async function runActivitiesExtRound(ctx: NativeModuleContext): Promise<ActivitiesExtResult> {
  let actions = 0;
  let authExpired = false;
  const notes: string[] = [];

  // 1. 星聚汴梁 / 农神灵韵（ncslqy_*）
  const xjIdx = await ctx.cgi.callShark('nc', 'cgi_common_activity', {
    act: 'ncslqy_index',
    platform: 14,
  });
  if (xjIdx.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  const xjd = (xjIdx.data ?? {}) as Record<string, any>;
  if (num(xjd.ecode, -1) === 0) {
    // 免费礼包 b1 === 0
    if (num(xjd.b1) === 0) {
      const b1 = await ctx.cgi.callShark('nc', 'cgi_common_activity', {
        act: 'ncslqy_buy',
        id: 1,
        platform: 14,
      });
      if (num((b1.data as any)?.ecode, -1) === 0) {
        actions++;
        notes.push('星聚免费礼');
      }
    }
    // 免费/道具抽奖（受 activityAutoLottery 控制）
    if (ctx.farm.activityAutoLottery && num(xjd.tool ?? xjd.free) > 0) {
      let draws = 0;
      for (let i = 0; i < Math.min(num(xjd.tool ?? xjd.free), 10); i++) {
        const dr = await ctx.cgi.callShark('nc', 'cgi_common_activity', {
          act: 'ncslqy_draw',
          platform: 14,
        });
        if (num((dr.data as any)?.ecode, -1) !== 0) break;
        draws++;
        actions++;
      }
      if (draws) notes.push(`星聚抽x${draws}`);
    }
    // 累计礼包 ncslqy_cal
    let calClaimed = 0;
    for (let id = 1; id <= 6; id++) {
      const cr = await ctx.cgi.callShark('nc', 'cgi_common_activity', {
        act: 'ncslqy_cal',
        platform: 14,
        id,
      });
      if (num((cr.data as any)?.ecode, -1) === 0) {
        calClaimed++;
        actions++;
      }
    }
    if (calClaimed) notes.push(`星聚累礼x${calClaimed}`);
  }

  // 2. 魔法池周期任务活动（2245001 / 2245002 / 2245003）
  const mfIdx = await ctx.cgi.callShark('nc', 'query', {
    act: 2245001,
    appid: 353,
  });
  if (mfIdx.authExpired) {
    authExpired = true;
    return { actions, summary: '登录态失效', authExpired };
  }
  const mfd = (mfIdx.data ?? {}) as Record<string, any>;
  if (num(mfd.ecode, -1) === 0) {
    const completeList = arr<number>(mfd.mission_complete_times_list).map((v) => num(v));
    const exList = arr<number>(mfd.mission_ex_times_list).map((v) => num(v));
    const subList = arr<number>(mfd.sub_mission_complete_times).map((v) => num(v));
    let score = num(mfd.score);
    let taskClaimed = 0;

    for (let i = 0; i < completeList.length; i++) {
      for (let j = 0; j < 3; j++) {
        if (completeList[i] > (exList[i] ?? 0)) {
          const exId = completeList[i] + i * 10;
          const ex = await ctx.cgi.callShark('nc', 'exchange', {
            act: 2245002,
            id: exId,
            appid: 353,
          });
          const ecode = num((ex.data as any)?.ecode, -1);
          if (ecode === 0) {
            score++;
            exList[i] = (exList[i] ?? 0) + 1;
            const nextKey = `l${completeList[i] + i * 10 + 1}`;
            if (GIFT_LIMIT_2245[nextKey] && GIFT_LIMIT_2245[nextKey] <= (subList[i] ?? 0)) {
              completeList[i]++;
            }
            taskClaimed++;
            actions++;
          } else if (ecode === -10 || String((ex.data as any)?.direction || '') === '已经领取过了') {
            exList[i] = completeList[i];
          } else {
            break;
          }
        }
      }
    }

    // 累进阶段 [4, 8, 12] 领奖（2245003）
    const thresholds = [4, 8, 12];
    const flag = num(mfd.score_ex_flag);
    let stepClaimed = 0;
    for (let i = 0; i < thresholds.length; i++) {
      if (score >= thresholds[i] && (flag & (1 << i)) === 0) {
        const sr = await ctx.cgi.callShark('nc', 'exchange', {
          act: 2245003,
          id: i + 1,
          appid: 353,
        });
        if (num((sr.data as any)?.ecode, -1) === 0) {
          stepClaimed++;
          actions++;
        }
      }
    }
    if (taskClaimed || stepClaimed) {
      notes.push(`魔法池任务2245(任务x${taskClaimed}/阶段x${stepClaimed})`);
    }
  }

  return {
    actions,
    summary: notes.length ? notes.join(' / ') : '活动增量巡检完成',
    authExpired,
  };
}
