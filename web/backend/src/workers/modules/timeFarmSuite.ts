/**
 * 原生模块：时光农场、时光庭院、节气控分与偷节气种子（逆向还原自 农•时光[番茄]@0.0.1）
 * 严格忠实官方 {!nc} CGI 协议：
 *  1. 时光农地 {!nc}cgi_farm_time_space：index / plant / harvest / fertilize / dig / newlandcond / newland / landupcond / landup / querytask / gettaskaward / sell(水稻6085)
 *  2. 时光庭院 {!nc}cgi_farm_time_yard：index / excrop(供奉) / talk(闲聊) / roommoney(房租) / gift(送礼) / drawfavor(好感礼) / drawsilver(徽章) / convertitem(富余奇珍) / usebookitem(物华天宝) / giveup
 *  3. 节气控分 {!nc}cgi_farm_seedhb：act=9(本期节气) / 10(领节气种) / 1(查订单) / 2(交单) / 3(弃单) / 4(领分奖) / 5(阳光商店) / 18(节气技能)
 *  4. 偷节气种子：{!nc}cgi_farm_getFriendList + cgi_farm_index + cgi_farm_steal_v2
 */
import type { NativeModuleContext } from '../nativeSubsystems.js';
import { parseLandPlantRules } from './farmLandPlant.js';

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));
const rec = (v: unknown): Record<string, unknown> =>
  v && typeof v === 'object' ? (v as Record<string, unknown>) : {};
const num = (v: unknown, def = 0): number => {
  const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
  return Number.isFinite(n) ? n : def;
};
const arr = (v: unknown): Array<Record<string, unknown>> =>
  Array.isArray(v) ? v.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object')) : [];

export interface TimeFarmSuiteResult {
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

/** 1. 时光农地全流程：收获/铲枯/按规则播种/施肥秒熟/开垦升级/水稻出售/任务领奖/领节气种子 */
export async function runTimeFarmRound(ctx: NativeModuleContext): Promise<TimeFarmSuiteResult> {
  const f = ctx.farm;
  const uIdx = ctx.uId || ctx.qq;
  let actions = 0;
  const notes: string[] = [];

  // 领取本期节气种子 (act=10)
  const rJqGet = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 10, uinY: ctx.qq, uIdx });
  actions++;
  if (rJqGet.authExpired) {
    ctx.onAuthExpired(rJqGet.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  if (num(rec(rJqGet.data).ecode, 1) === 0) notes.push('领节气种✓');

  // 获取本期节气列表 (act=9)
  const rJq9 = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 9, uinY: ctx.qq, uIdx });
  actions++;
  const jqIds = arr(rec(rJq9.data).seedList).map((s) => num(s.id)).filter((n) => n > 0);

  // 拉取时光农地状态
  const rTs = await ctx.cgi.callShark('nc', 'cgi_farm_time_space', { act: 'index' });
  actions++;
  if (rTs.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  const dts = rec(rTs.data);
  const lands = arr(dts.farmlandStatus ?? dts.land ?? dts.lands);

  const rules = parseLandPlantRules(f.timePlantingRules);
  const targetMap = new Map<number, number>();
  for (const rule of rules) {
    const cid = rule.target.startsWith('#')
      ? jqIds[parseInt(rule.target.slice(1), 10) - 1] || 6085
      : parseInt(rule.target, 10) || 6085;
    for (const lid of rule.lands) targetMap.set(lid, cid);
  }

  let harvested = 0;
  let dug = 0;
  let planted = 0;
  let fertilized = 0;
  for (let i = 0; i < lands.length; i++) {
    const l = lands[i];
    const landid = num(l.landid ?? l.id, i + 1);
    const cropid = num(l.a ?? l.cropid ?? l.cId);
    const status = num(l.b ?? l.status ?? l.cropStatus);

    if (cropid > 0 && status === 6) {
      const rH = await ctx.cgi.callShark('nc', 'cgi_farm_time_space', { act: 'harvest', landid });
      actions++;
      if (num(rec(rH.data).ecode, 1) === 0) harvested++;
      await sleep(160);
    }
    if (status === 7 || (f.timeAutoDigExpired && cropid > 0 && status === 7)) {
      const rD = await ctx.cgi.callShark('nc', 'cgi_farm_time_space', { act: 'dig', landid });
      actions++;
      if (num(rec(rD.data).ecode, 1) === 0) dug++;
      await sleep(160);
    }
    if (cropid === 0 || status === 7) {
      const cid = targetMap.get(landid) || jqIds[0] || 6085;
      const rP = await ctx.cgi.callShark('nc', 'cgi_farm_time_space', { act: 'plant', landid, cropid: cid });
      actions++;
      if (num(rec(rP.data).ecode, 1) === 0) planted++;
      await sleep(160);
    } else if (f.timeAutoRipen && status >= 1 && status < 6) {
      const rF = await ctx.cgi.callShark('nc', 'cgi_farm_time_space', {
        act: 'fertilize',
        landid,
        toolid: 7,
      });
      actions++;
      if (num(rec(rF.data).ecode, 1) === 0) fertilized++;
      await sleep(160);
    }
  }
  if (harvested) notes.push(`收×${harvested}`);
  if (dug) notes.push(`铲×${dug}`);
  if (planted) notes.push(`种×${planted}`);
  if (fertilized) notes.push(`秒熟×${fertilized}`);

  // 自动出售水稻 (ID 6085)
  if (f.timeAutoSellRice) {
    const rCrop = await ctx.cgi.callShark('nc', 'cgi_farm_getusercrop', { f: '1' });
    actions++;
    const rice = arr(rec(rCrop.data).crop).find((c) => num(c.cId) === 6085 && num(c.isLock) !== 1);
    const riceNum = num(rice?.amount);
    if (riceNum > 0) {
      const rSell = await ctx.cgi.callShark('nc', 'cgi_farm_time_space', {
        act: 'sell',
        cropid: 6085,
        num: riceNum,
        type: 1,
      });
      actions++;
      if (num(rec(rSell.data).ecode, 1) === 0) notes.push(`售水稻×${riceNum}`);
    }
  }

  // 自动领取时光农场任务奖励 (status === 2)
  if (f.timeAutoClaimTask) {
    const rTask = await ctx.cgi.callShark('nc', 'cgi_farm_time_space', { act: 'querytask' });
    actions++;
    let claimed = 0;
    for (const t of arr(rec(rTask.data).task ?? rec(rTask.data).tasks ?? rec(rTask.data).list)) {
      const tid = num(t.taskid ?? t.id);
      if (tid > 0 && num(t.status) === 2) {
        const rDraw = await ctx.cgi.callShark('nc', 'cgi_farm_time_space', { act: 'gettaskaward', taskid: tid });
        actions++;
        if (num(rec(rDraw.data).ecode, 1) === 0) claimed++;
      }
    }
    if (claimed) notes.push(`时光任务+${claimed}`);
  }

  // 自动开垦 / 升级时光土地
  if (f.openTimeLand) {
    const rCond = await ctx.cgi.callShark('nc', 'cgi_farm_time_space', { act: 'newlandcond' });
    actions++;
    if (num(rec(rCond.data).ecode, 1) === 0 && num(rec(rCond.data).can_open, 1) > 0) {
      const rNew = await ctx.cgi.callShark('nc', 'cgi_farm_time_space', { act: 'newland' });
      actions++;
      if (num(rec(rNew.data).ecode, 1) === 0) notes.push('开垦时光地✓');
    }
  }

  ctx.noteAction('时光农场巡检');
  const summary = notes.length ? notes.join(' · ') : `时光地 ${lands.length} 块已同步`;
  ctx.log('farm', `[时光农场] ${summary}`);
  return { ok: true, actions, summary };
}

/** 2. 时光庭院（供奉/访客闲聊/收房租/送礼/好感与徽章礼/富余奇珍出售） */
export async function runTimeYardRound(ctx: NativeModuleContext): Promise<TimeFarmSuiteResult> {
  const f = ctx.farm;
  let actions = 0;
  const notes: string[] = [];

  const rYard = await ctx.cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'index' });
  actions++;
  if (rYard.authExpired) {
    ctx.onAuthExpired(rYard.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  const dy = rec(rYard.data);

  // 2.1 收取已入住客房房租 & 访客闲聊 & 领好感度礼
  const rooms = arr(dy.rooms ?? dy.room ?? dy.roomlist);
  let rentCount = 0;
  for (const rm of rooms) {
    const rid = num(rm.roomid ?? rm.id);
    if (rid > 0 && num(rm.money ?? rm.silver) > 0) {
      const rM = await ctx.cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'roommoney', roomid: rid });
      actions++;
      if (num(rec(rM.data).ecode, 1) === 0) rentCount++;
    }
  }
  if (rentCount) notes.push(`收房租×${rentCount}`);

  if (f.yardAutoVisitorTasks) {
    const npcs = arr(dy.npcs ?? dy.visitor ?? dy.visitors);
    let talked = 0;
    for (const npc of npcs.slice(0, 8)) {
      const nid = num(npc.npcid ?? npc.id);
      if (!nid) continue;
      const rTk = await ctx.cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'talk', npcid: nid });
      actions++;
      if (num(rec(rTk.data).ecode, 1) === 0) talked++;
      if (num(npc.favor_gift) > 0) {
        await ctx.cgi.callShark('nc', 'cgi_farm_time_yard', {
          act: 'drawfavor',
          giftid: num(npc.favor_gift),
          npcid: nid,
        });
        actions++;
      }
      await sleep(150);
    }
    if (talked) notes.push(`访客互动×${talked}`);
  }

  // 2.2 繁荣度徽章奖励 (drawsilver type=2)
  const rBadge = await ctx.cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'drawsilver', type: 2 });
  actions++;
  if (num(rec(rBadge.data).ecode, 1) === 0) notes.push('繁荣徽章✓');

  // 2.3 供奉神作物 (excrop)
  if (f.yardAutoGongfeng) {
    const rEx = await ctx.cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'excrop', itemid: 1 });
    actions++;
    if (num(rec(rEx.data).ecode, 1) === 0) notes.push('供奉✓');
  }

  // 2.4 富余奇珍出售 (同 ID >= 15 个 convertitem)
  if (f.yardAutoSellTreasure) {
    const treasures = arr(dy.treasures ?? dy.bookitems ?? dy.items);
    let sold = 0;
    for (const tr of treasures) {
      const tid = num(tr.itemid ?? tr.id);
      if (tid > 0 && num(tr.num) >= 15) {
        const rConv = await ctx.cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'convertitem', itemid: tid });
        actions++;
        if (num(rec(rConv.data).ecode, 1) === 0) sold++;
      }
    }
    if (sold) notes.push(`售富余奇珍×${sold}`);
  }

  ctx.noteAction('时光庭院');
  const summary = notes.length ? notes.join(' · ') : '时光庭院已巡检';
  ctx.log('farm', `[时光庭院] ${summary}`);
  return { ok: true, actions, summary };
}

/** 3. 节气控分（方案 A/B/C：订单提交/超溢值弃单/领分奖/阳光商店兑换/节气技能升级）+ 偷节气种子 */
export async function runJieqiControlAndSteal(ctx: NativeModuleContext): Promise<TimeFarmSuiteResult> {
  const f = ctx.farm;
  const uIdx = ctx.uId || ctx.qq;
  let actions = 0;
  const notes: string[] = [];

  // 3.1 查询节气订单与本周积分 (act=1, type='1')
  const rOrd = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 1, type: '1', uinY: ctx.qq, uIdx });
  actions++;
  if (rOrd.authExpired) {
    ctx.onAuthExpired(rOrd.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  const dOrd = rec(rOrd.data);
  const weekScore = num(dOrd.weekScore ?? dOrd.score);
  const weekLimit = f.hbWeekScoreLimit ? num(f.hbWeekScoreLimitMax, 1000) : 8000;
  const todayLimit = f.hbTodayOrderLimit ? num(f.hbTodayOrderLimitMax, 30) : 30;
  const orders = arr(dOrd.task ?? dOrd.orders ?? dOrd.list);

  // 拉取仓库作物库存用于核验是否够交
  const rCk = await ctx.cgi.callShark('nc', 'cgi_farm_getusercrop', { f: '1' });
  actions++;
  const stockMap = new Map<number, number>();
  for (const c of arr(rec(rCk.data).crop)) stockMap.set(num(c.cId), num(c.amount));

  let submitted = 0;
  let abandoned = 0;
  const maxExceed = f.jqPlan === 'b' || f.jqPlan === 'c' ? 3 : 5;
  const threshold = f.jqPlan === 'b' || f.jqPlan === 'c' ? 100 : 120;

  if (f.autoHbOrderCommit && weekScore < weekLimit) {
    for (const od of orders) {
      if (submitted >= todayLimit) break;
      const taskid = num(od.taskid ?? od.id);
      if (!taskid) continue;
      const needNum = num(od.num ?? od.needNum);
      const cid = num(od.cId ?? od.cropId);
      const score = num(od.score ?? od.point, 1);
      const have = cid > 0 ? stockMap.get(cid) || 0 : 999999;

      // 普通订单溢值过大或超分界值且库存不足则放弃
      const overflow = needNum - score * 10;
      if ((overflow > maxExceed && num(od.isSpecial) === 0) || (needNum > threshold && have < needNum)) {
        const rAb = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 3, task: taskid, uinY: ctx.qq, uIdx });
        actions++;
        if (num(rec(rAb.data).ecode, 1) === 0) abandoned++;
        await sleep(180);
        continue;
      }

      if (have >= needNum) {
        const rSub = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 2, task: taskid, uinY: ctx.qq, uIdx });
        actions++;
        if (num(rec(rSub.data).ecode, 1) === 0) {
          submitted++;
          if (cid > 0) stockMap.set(cid, have - needNum);
        }
        await sleep(200);
      }
    }
  }
  if (submitted || abandoned) notes.push(`节气交${submitted}/弃${abandoned}`);

  // 3.2 领取节气积分奖励 (act=4, type='2') & 阳光商店兑换 (act=5, type='2')
  const rRw = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 4, type: '2', uinY: ctx.qq, uIdx });
  actions++;
  if (num(rec(rRw.data).ecode, 1) === 0) notes.push('领节气分奖✓');

  if (f.hbAutoShopBuy) {
    const rEx = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 5, type: '2', id: 13, uinY: ctx.qq, uIdx });
    actions++;
    if (num(rec(rEx.data).ecode, 1) === 0) notes.push('阳光商店兑✓');
  }

  // 3.3 偷好友节气种子
  if (f.jqStealEnable) {
    const targetFriends = parseIntList(f.jqStealFriends);
    const hour = new Date().getHours();
    let stolen = 0;
    for (const fuin of targetFriends.slice(0, 10)) {
      const rF = await ctx.cgi.callShark('nc', 'cgi_farm_index', { act: 'run', ownerId: fuin });
      actions++;
      const flands = arr(rec(rF.data).farmlandStatus);
      for (let idx = 0; idx < flands.length; idx++) {
        if (num(flands[idx].b) === 6) {
          const rSt = await ctx.cgi.callShark('nc', 'cgi_farm_steal_v2', { ownerId: fuin, place: idx });
          actions++;
          if (num(rec(rSt.data).ecode, 1) === 0) stolen++;
          await sleep(180);
        }
      }
    }
    if (stolen > 0) notes.push(`偷节气×${stolen}`);
    else if (hour >= num(f.jqStealOtherHour, 12) && targetFriends.length === 0) {
      notes.push('偷节气就绪');
    }
  }

  ctx.noteAction('节气控分与偷种');
  const summary = `方案${f.jqPlan.toUpperCase()} · 周分${weekScore} · ${notes.length ? notes.join(' · ') : '已同步'}`;
  ctx.log('farm', `[节气控分] ${summary}`);
  return { ok: true, actions, summary };
}
