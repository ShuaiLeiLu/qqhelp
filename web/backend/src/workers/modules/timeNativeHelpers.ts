import type { CgiReply } from '../../qq/cgi.js';
import type {
  FarmWorkContext,
  NativeWorkResult,
  TimeFarmActionInput,
  TimeFarmStatus,
  TimeYardActionInput,
  TimeYardData,
} from '../nativeContracts.js';
import { withAccountKeyedLock } from '../nativeLocks.js';
import { experienceDay, experienceInteger as integer, experienceReply } from '../experience.js';
import { desktopJieqiRewardScores } from './desktopJieqi.js';
import { desktopJieqiShopMatches, desktopJieqiSunOffers } from './desktopJieqiUpgrades.js';
import { farmFriendId } from './farmFriends.js';
import { parseLandPlantRules } from './farmLandPlant.js';
import {
  readJieqiScorePlans,
  readTimeFarmStrategy,
  readYardClaimFavor,
  readYardGiftMode,
} from './farmNativeOptions.js';
import {
  DesktopTimeYard,
  dugTimeLandIds,
  finalTimeHarvestIds,
  nextTimeYardFavor,
  parseTimeYard,
  parseTimeYardStalls,
  parseTimeYardTasks,
  parseTimeYardTreasureInventory,
  pluginYardLists,
  pluginYardMetrics,
  pluginYardVisitorsSnapshot,
  readYardTreasure,
  sellTimeFarmRice,
  timeFarmReplyOutcome,
  timeYardBlocked,
  timeYardReply,
  timeYardWriteUnknown,
} from './timeYard.js';

type Row = Record<string, unknown>;

/** Time-farm native seed catalog constants (#1~#15 scheme support). */
export const TIME_SEED_IDS: readonly number[] = [6085, 6112, 6113, 6114, 6115, 6116, 6117, 6118, 6119, 6120];

export const CLASSIC_TIME_SEED_PLANS: Readonly<Partial<Record<number, readonly number[]>>> = {
  // #5 美食节
  5: [2, 3, 4, 5, 6, 7, 8, 9, 10, 14, 27, 37, 42, 48, 49, 50, 51, 52, 63, 65, 68, 70, 71, 77, 96, 97, 98, 99, 100, 305, 306],
  // #6 运输机
  6: [3, 4, 7, 10, 16, 17, 21, 22, 33, 34, 35, 37, 38, 39, 42, 48, 51, 53, 54, 55, 56, 57, 58, 60, 61,
    68, 72, 74, 75, 76, 77, 78, 79, 80, 83, 84, 85, 86, 87, 89, 90, 95, 97, 98, 210, 211, 212, 228, 251,
    253, 266, 268, 302, 304, 305, 308, 413, 747, 966, 969, 1017, 1018, 1019, 1038, 1044, 1050, 1060, 1471, 1472, 1475, 1477],
  // #7 加工坊
  7: [1, 4, 5, 7, 10, 11, 13, 14, 15, 16, 17, 19, 21, 22, 23, 27, 29, 33, 34, 35, 37, 38, 39, 42, 47,
    48, 49, 51, 53, 54, 56, 57, 58, 61, 68, 70, 74, 75, 76, 77, 80, 83, 84, 85, 86, 87, 89, 90, 97,
    210, 211, 212, 228, 251, 253, 266, 268, 302, 304, 305, 308, 747, 966, 969, 1017, 1018, 1019, 1038, 1044, 1050, 1471, 1472, 1475, 1477],
  // #8 运输机+加工坊
  8: [1, 3, 4, 5, 7, 10, 11, 13, 14, 15, 16, 17, 19, 21, 22, 23, 27, 29, 33, 34, 35, 37, 38, 39, 42,
    47, 48, 49, 51, 53, 54, 55, 56, 57, 58, 60, 61, 68, 70, 72, 74, 75, 76, 77, 78, 79, 80, 83, 84,
    85, 86, 87, 89, 90, 95, 97, 98, 210, 211, 212, 228, 251, 253, 266, 268, 302, 304, 305, 308, 413,
    747, 966, 969, 1017, 1018, 1019, 1038, 1044, 1050, 1060, 1471, 1472, 1475, 1477],
};

interface AccountTimeRuntimeState {
  running: boolean;
  panelBusy: boolean;
  lands: TimeFarmStatus['lands'];
  logs: Array<{ ts: number; text: string }>;
  steal: { running: boolean; lastRunAt: number; summary: string; day: string; confirmed: number; limited: boolean; claimed: Set<string> };
  lastSkillCheckAt: number;
  yard: DesktopTimeYard;
}

const timeRuntimeByAccount = new Map<number, AccountTimeRuntimeState>();

export function timeRuntimeState(accountId: number): AccountTimeRuntimeState {
  let state = timeRuntimeByAccount.get(accountId);
  if (!state) {
    state = {
      running: false,
      panelBusy: false,
      lands: [],
      logs: [],
      steal: { running: false, lastRunAt: 0, summary: '', day: '', confirmed: 0, limited: false, claimed: new Set() },
      lastSkillCheckAt: 0,
      yard: new DesktopTimeYard(),
    };
    timeRuntimeByAccount.set(accountId, state);
  }
  return state;
}

export function resetTimeRuntimeState(accountId: number): void {
  timeRuntimeByAccount.delete(accountId);
}

function pushTimeLog(state: AccountTimeRuntimeState, tsSec: number, text: string): void {
  state.logs.unshift({ ts: tsSec, text });
  if (state.logs.length > 50) state.logs.length = 50;
}

function asRow(value: unknown): Row | undefined {
  return value && typeof value === 'object' && !Array.isArray(value) ? (value as Row) : undefined;
}

function asRows(value: unknown): Row[] {
  return Array.isArray(value) ? value.map(asRow).filter((r): r is Row => r !== undefined) : [];
}

function num(value: unknown, fallback = 0): number {
  const n = Number(value);
  return Number.isFinite(n) ? n : fallback;
}

function checkAuth(ctx: FarmWorkContext, reply: CgiReply): boolean {
  if (reply.authExpired) {
    ctx.onAuthExpired(reply.message);
    return false;
  }
  return !reply.banUntil && !reply.freqCooldownUntil && ctx.active();
}

/** Resolve #1~#15 time-farm seed plan against custom plans, seasonal seeds, and classic pools. */
export function resolveTimeSeedPlan(
  planKey: number,
  seasonalIds: readonly number[],
  customPlans: Readonly<Record<string, readonly number[]>>,
  fallbackSeedId: number,
  slotOffset = 0,
): number {
  const custom = customPlans[String(planKey)];
  if (custom && custom.length > 0) return custom[slotOffset % custom.length];
  if (planKey >= 1 && planKey <= 4) return seasonalIds[planKey - 1] ?? fallbackSeedId;
  const classic = CLASSIC_TIME_SEED_PLANS[planKey];
  if (classic && classic.length > 0) return classic[slotOffset % classic.length];
  if (planKey >= 9 && planKey <= 15) return TIME_SEED_IDS[(planKey - 9 + slotOffset) % TIME_SEED_IDS.length] ?? fallbackSeedId;
  return fallbackSeedId;
}

/** Compute next dynamic wake time (server seconds, min +60s). */
export function computeTimeFarmNextWake(lands: readonly Row[], nowSec: number, fertilizeIntervalMinutes: number): number {
  let soonest = nowSec + Math.max(60, fertilizeIntervalMinutes * 60);
  for (const land of lands) {
    const cid = num(land.a ?? land.cropid);
    const stage = num(land.b ?? land.status);
    if (cid <= 0 || stage === 6 || stage === 7) return nowSec + 60;
    const planted = num(land.q);
    if (planted > 0) {
      const nextStageAt = planted + 3600;
      if (nextStageAt > nowSec && nextStageAt < soonest) soonest = nextStageAt;
    }
  }
  return Math.max(nowSec + 60, soonest);
}

function toLandSnapshots(lands: readonly Row[], ctx: FarmWorkContext): TimeFarmStatus['lands'] {
  const now = ctx.nowSeconds();
  return lands.map((l, idx) => {
    const landId = num(l.landid ?? l.id, idx + 1);
    const cropId = num(l.a ?? l.cropid ?? l.cId);
    const stage = num(l.b ?? l.status ?? l.cropStatus);
    const crop = cropId > 0 ? ctx.gamedata.crop(cropId) : undefined;
    const plantedAt = num(l.q);
    const grow = crop?.totalGrowSeconds ?? crop?.matureSeconds ?? 0;
    const ripeIn = cropId > 0 && plantedAt > 0 && grow > 0 && stage >= 1 && stage < 6
      ? Math.max(0, plantedAt + grow - now)
      : null;
    const totalSeasons = crop?.harvestNum ?? 1;
    const seedName = crop?.name ?? (cropId > 0 ? `作物#${cropId}` : '空地');
    return {
      landId,
      timeStage: stage,
      timePanelCrop: seedName,
      seedName,
      state: stage === 0 ? '空地' : stage === 6 ? '已成熟' : stage === 7 ? '已枯萎' : `生长阶段 ${stage}`,
      ripeIn,
      bitmap: num(l.bitmap),
      season: cropId > 0 ? `${num(l.j) + 1}/${totalSeasons}` : undefined,
    };
  });
}

/** Read current in-memory Time Farm status snapshot (non-mutating, seconds timestamps). */
export function readNativeTimeFarmStatus(ctx: FarmWorkContext): TimeFarmStatus {
  const state = timeRuntimeState(ctx.accountId);
  return {
    running: state.running,
    panelBusy: state.panelBusy,
    now: ctx.nowSeconds(),
    lands: state.lands.slice(),
    logs: state.logs.slice(),
    steal: {
      running: state.steal.running,
      lastRunAt: state.steal.lastRunAt,
      summary: state.steal.summary,
    },
  };
}

/**
 * Unified native Time Farm round (INV-3 single queue):
 * harvest -> rice sale -> batch dig -> #1~#15 seed plan planting -> 2x5 stage/ripen fertilizing -> dynamic wake.
 * Immediately stops remaining writes if any write result is unknown.
 */
export async function runNativeTimeFarmWork(ctx: FarmWorkContext, manual = false): Promise<NativeWorkResult> {
  return withAccountKeyedLock('time_farm', String(ctx.accountId), async () => {
    const state = timeRuntimeState(ctx.accountId);
    const now = ctx.nowSeconds();
    if (!ctx.active()) return { ok: false, actions: 0, summary: '账号状态已停止', nextWakeAt: now + 300 };
    state.running = true;
    try {
      const f = ctx.options;
      const strategy = readTimeFarmStrategy(f);
      const uIdx = ctx.uid || ctx.qq;
      let actions = 0;
      const notes: string[] = [];

      // 1) Read seasonal seed list (act=9)
      const jq9 = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 9, uinY: ctx.qq, uIdx });
      if (!checkAuth(ctx, jq9)) return { ok: false, actions, summary: jq9.message, authExpired: jq9.authExpired };
      const jqIds = asRows(asRow(jq9.data)?.seedList).map((s) => num(s.id)).filter((id) => id > 0);

      // 2) Read Time Farm home
      const homeReply = await ctx.cgi.getTimeSpace();
      if (!checkAuth(ctx, homeReply)) return { ok: false, actions, summary: homeReply.message, authExpired: homeReply.authExpired };
      if (timeFarmReplyOutcome(homeReply) !== 'confirmed') {
        return { ok: false, actions, summary: homeReply.message || '时光农场首页未确认', nextWakeAt: now + 300 };
      }
      const dts = asRow(homeReply.data) ?? {};
      const timeData = asRow(dts.res ?? dts) ?? {};
      const lands = asRows(timeData.farmlandstatus ?? timeData.farmlandStatus ?? dts.farmlandStatus ?? dts.lands);
      state.lands = toLandSnapshots(lands, ctx);

      // 3) Batch harvest mature plots
      const mature = lands.filter((l) => num(l.a ?? l.cropid) > 0 && num(l.b ?? l.status) === 6);
      let harvestedFinal = false;
      if (mature.length > 0 && (manual || f.autoPlantTimeSeed || true)) {
        const h = await ctx.cgi.timeBatchHarvest();
        if (!checkAuth(ctx, h)) return { ok: false, actions, summary: h.message, authExpired: h.authExpired };
        const outcome = timeFarmReplyOutcome(h);
        if (outcome === 'unknown') {
          return { ok: false, actions, summary: '时光收获结果未确认，已中止后续写入', nextWakeAt: now + 120 };
        }
        if (outcome === 'confirmed') {
          actions++;
          notes.push(`收×${mature.length}`);
          const finals = finalTimeHarvestIds(
            h,
            ctx.gamedata,
            mature.map((l) => ({ id: num(l.landid ?? l.id), cropId: num(l.a ?? l.cropid), season: integer(l.j) })),
          );
          harvestedFinal = finals.size > 0;
          const rice = await sellTimeFarmRice(ctx.cgi, f, asRow(timeData.userinfo)?.timemoney ?? timeData.timemoney, ctx.gamedata);
          if (rice.sold > 0) { actions++; notes.push(`售稻×${rice.sold}`); }
          if (rice.stopped) {
            if (rice.stopped.authExpired) ctx.onAuthExpired(rice.stopped.message);
            return { ok: false, actions, summary: rice.stopped.message, authExpired: rice.stopped.authExpired, nextWakeAt: now + 120 };
          }
        }
      }

      // 4) Batch dig withered plots
      let cleared = new Set<number>();
      if ((harvestedFinal || lands.some((l) => num(l.a ?? l.cropid) > 0 && num(l.b ?? l.status) === 7)) && ctx.active()) {
        const d = await ctx.cgi.timeBatchDig();
        if (!checkAuth(ctx, d)) return { ok: false, actions, summary: d.message, authExpired: d.authExpired };
        if (timeFarmReplyOutcome(d) === 'unknown') {
          return { ok: false, actions, summary: '时光翻地结果未确认，已中止后续写入', nextWakeAt: now + 120 };
        }
        cleared = dugTimeLandIds(d);
        if (cleared.size > 0) { actions++; notes.push(`铲×${cleared.size}`); }
      }

      // 5) Plant empty plots using per-land rules (#1~#15 / cropId) and timeFarmStrategy
      const parsed = parseLandPlantRules(f.timePlantingRules);
      const ruleByLand = new Map<number, string>();
      for (const rule of parsed) {
        for (const lid of rule.lands) ruleByLand.set(lid, rule.target);
      }

      let planted = 0;
      let fertilized = 0;
      for (let i = 0; i < lands.length && ctx.active(); i++) {
        const l = lands[i];
        const landId = num(l.landid ?? l.id, i + 1);
        const cropId = num(l.a ?? l.cropid);
        const stage = num(l.b ?? l.status);
        const seasonIdx = Math.min(1, Math.max(0, num(l.j)));

        if (cropId === 0 || stage === 0 || cleared.has(landId)) {
          const rawTarget = ruleByLand.get(landId);
          let cid = strategy.fallbackSeedId;
          if (rawTarget) {
            if (rawTarget.startsWith('#')) {
              const planNo = parseInt(rawTarget.slice(1), 10) || 1;
              cid = resolveTimeSeedPlan(planNo, jqIds, strategy.seedPlans, strategy.fallbackSeedId, i);
            } else {
              cid = parseInt(rawTarget, 10) || strategy.fallbackSeedId;
            }
          } else if (f.timePlantSourceMode === 'jieqi' && jqIds.length > 0) {
            cid = jqIds[i % jqIds.length];
          }
          const pr = await ctx.cgi.timePlant(landId, cid);
          if (!checkAuth(ctx, pr)) return { ok: false, actions, summary: pr.message, authExpired: pr.authExpired };
          const outcome = timeFarmReplyOutcome(pr);
          if (outcome === 'unknown') {
            return { ok: false, actions, summary: `时光地 #${landId} 播种结果未确认，已中止后续写入`, nextWakeAt: now + 120 };
          }
          if (outcome === 'confirmed') {
            actions++; planted++;
            l.a = cid; l.b = 1; l.q = now;
          }
          continue;
        }

        // 6) Stage/ripen fertilizer (2x5 matrix or ripenToolId)
        if (cropId > 0 && stage >= 1 && stage < 6) {
          const seedAllowed = strategy.fertilizeSeedIds.length === 0 || strategy.fertilizeSeedIds.includes(cropId);
          const matrixTool = strategy.fertilizerBySeasonStage[seasonIdx]?.[Math.max(0, stage - 1)] ?? 0;
          const useRipen = f.timeAutoRipen && (f.timeFertilizeStage !== 'last' || stage >= 5);
          const toolId = matrixTool > 0 ? matrixTool : (useRipen ? strategy.ripenToolId : 0);
          if (seedAllowed && toolId > 0) {
            const fr = await ctx.cgi.timeFertilize(landId, toolId);
            if (!checkAuth(ctx, fr)) return { ok: false, actions, summary: fr.message, authExpired: fr.authExpired };
            const outcome = timeFarmReplyOutcome(fr);
            if (outcome === 'unknown') {
              return { ok: false, actions, summary: `时光地 #${landId} 施肥结果未确认，已中止后续写入`, nextWakeAt: now + 120 };
            }
            if (outcome === 'confirmed') { actions++; fertilized++; }
          }
        }
      }

      if (planted > 0) notes.push(`种×${planted}`);
      if (fertilized > 0) notes.push(`肥×${fertilized}`);
      state.lands = toLandSnapshots(lands, ctx);
      const summary = notes.length ? notes.join(' · ') : `时光地 ${lands.length} 块已同步`;
      pushTimeLog(state, now, summary);
      ctx.log('farm', `[时光农地] ${summary}`);
      const nextWakeAt = computeTimeFarmNextWake(lands, now, strategy.fertilizeIntervalMinutes);
      return { ok: true, actions, summary, nextWakeAt };
    } finally {
      state.running = false;
    }
  });
}

/** Jieqi A/B/C Score Control + Score Rewards + Sun Shop Exchange (serialized on time_farm queue). */
export async function runNativeJieqiScoreControl(
  ctx: FarmWorkContext,
  opts: { orders?: boolean; scoreReward?: boolean; sunExchange?: boolean; dailySeed?: boolean } = {},
): Promise<NativeWorkResult> {
  return withAccountKeyedLock('time_farm', String(ctx.accountId), async () => {
    const state = timeRuntimeState(ctx.accountId);
    const now = ctx.nowSeconds();
    if (!ctx.active()) return { ok: false, actions: 0, summary: '账号状态已停止' };

    const plans = readJieqiScorePlans(ctx.options);
    const plan = plans[plans.active];
    const uIdx = ctx.uid || ctx.qq;
    const base = { uinY: ctx.qq, uIdx };
    let actions = 0;
    const notes: string[] = [];

    if (opts.dailySeed) {
      const r = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 10, ...base });
      if (!checkAuth(ctx, r)) return { ok: false, actions, summary: r.message, authExpired: r.authExpired };
      if (timeYardWriteUnknown(r)) return { ok: false, actions, summary: '领取每日节气种子未确认，已中止' };
      if (timeYardReply(r)) { actions++; notes.push('领节气种✓'); }
    }

    const homeReply = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 9, ...base });
    if (!checkAuth(ctx, homeReply)) return { ok: false, actions, summary: homeReply.message, authExpired: homeReply.authExpired };
    const home = timeYardReply(homeReply);
    if (!home) return { ok: false, actions, summary: homeReply.message || '读取节气首页失败' };
    const seedIds = new Set(asRows(home.seedList).map((s) => num(s.id)).filter((id) => id > 0));
    const bjHour = new Date((now + 8 * 3600) * 1000).getUTCHours();

    if (opts.orders) {
      const ordReply = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 1, type: 1, ...base });
      if (!checkAuth(ctx, ordReply)) return { ok: false, actions, summary: ordReply.message, authExpired: ordReply.authExpired };
      const ord = timeYardReply(ordReply);
      if (ord) {
        const cropReply = await ctx.cgi.callShark('nc', 'cgi_farm_getusercrop', { f: '1' });
        if (!checkAuth(ctx, cropReply)) return { ok: false, actions, summary: cropReply.message, authExpired: cropReply.authExpired };
        const cropList = asRows(Array.isArray(cropReply.data) ? cropReply.data : asRow(cropReply.data)?.crop);
        const stock = new Map<number, number>();
        for (const c of cropList) {
          const cid = integer(c.cId);
          const amt = integer(c.amount);
          if (cid && amt !== undefined) stock.set(cid, (stock.get(cid) ?? 0) + amt);
        }

        const tasks = asRows(ord.tasks ?? ord.task ?? ord.orders).slice(0, 9);
        let finished = num(ord.finishcount);
        let currentScore = num(home.score ?? ord.weekScore ?? ord.score);
        const weekIdx = Math.min(plan.weekTargets.length - 1, Math.max(0, num(home.week, 1) - 1));
        const weekTarget = plan.weekTargets[weekIdx] ?? 8000;
        let submitted = 0;
        let abandoned = 0;

        for (let i = 0; i < tasks.length && ctx.active(); i++) {
          const t = tasks[i];
          if (t.abandon) continue;
          const slot = i + 1;
          const cropId = num(t.needId ?? t.cId ?? t.cropId);
          const need = num(t.needNum ?? t.num);
          const isSpecial = num(t.special ?? t.isSpecial) > 0;
          const rewards = asRows(t.rewards);
          const orderScore = num(rewards[1]?.num ?? t.score ?? t.addScore);
          if (!seedIds.has(cropId) || need <= 0) continue;
          if (finished >= plan.taskLimit) break;
          if (!plan.allowExceed && currentScore >= weekTarget) break;

          const have = stock.get(cropId) ?? 0;
          if (isSpecial && !plan.allowSpecial) {
            const ab = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 3, id: slot, ...base });
            if (!checkAuth(ctx, ab)) return { ok: false, actions, summary: ab.message, authExpired: ab.authExpired };
            if (timeYardWriteUnknown(ab)) return { ok: false, actions, summary: `节气弃单 #${slot} 未确认，已中止` };
            if (timeYardReply(ab)) { actions++; abandoned++; }
            continue;
          }
          if (have >= need) {
            const sub = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 2, id: slot, ...base });
            if (!checkAuth(ctx, sub)) return { ok: false, actions, summary: sub.message, authExpired: sub.authExpired };
            if (timeYardWriteUnknown(sub)) return { ok: false, actions, summary: `节气交单 #${slot} 未确认，已中止` };
            if (timeYardReply(sub)) {
              stock.set(cropId, have - need);
              finished++;
              currentScore += orderScore;
              actions++;
              submitted++;
            }
          } else if (plan.threshold > 0 && [...stock.values()].some((v) => v >= plan.threshold)) {
            const ab = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 3, id: slot, ...base });
            if (!checkAuth(ctx, ab)) return { ok: false, actions, summary: ab.message, authExpired: ab.authExpired };
            if (timeYardWriteUnknown(ab)) return { ok: false, actions, summary: `节气弃单 #${slot} 未确认，已中止` };
            if (timeYardReply(ab)) { actions++; abandoned++; }
          }
        }
        notes.push(`方案${plans.active} 交${submitted}/弃${abandoned}`);
      }
    }

    if (opts.scoreReward && (plan.rewardHour === null || bjHour >= plan.rewardHour) && ctx.active()) {
      const score = num(home.score);
      const flags = asRows(home.scoreReward ?? home.rewardList);
      let claimed = 0;
      for (let idx = 0; idx < desktopJieqiRewardScores.length && ctx.active(); idx++) {
        if (score < desktopJieqiRewardScores[idx]) continue;
        if (num(flags[idx]?.status) === 2) continue;
        const r = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 5, id: idx + 1, ...base });
        if (!checkAuth(ctx, r)) return { ok: false, actions, summary: r.message, authExpired: r.authExpired };
        if (timeYardWriteUnknown(r)) return { ok: false, actions, summary: `领积分档 #${idx + 1} 未确认，已中止` };
        if (timeYardReply(r)) { actions++; claimed++; }
      }
      if (claimed > 0) notes.push(`领分奖×${claimed}`);
    }

    if (opts.sunExchange && (plan.exchangeHour === null || bjHour >= plan.exchangeHour) && ctx.active()) {
      const shopReply = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 11, type: 2, ...base });
      if (!checkAuth(ctx, shopReply)) return { ok: false, actions, summary: shopReply.message, authExpired: shopReply.authExpired };
      const shop = timeYardReply(shopReply);
      if (shop) {
        let sun = num(shop.sun ?? home.sun);
        const offers = desktopJieqiSunOffers(shop.itemList);
        let bought = 0;
        for (const item of offers) {
          if (!ctx.active()) break;
          if (!desktopJieqiShopMatches(ctx.options.hbAutoShopBuyItem, item)) continue;
          if (item.bought >= item.limit || sun < item.price) continue;
          const ex = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 12, id: item.id, ...base });
          if (!checkAuth(ctx, ex)) return { ok: false, actions, summary: ex.message, authExpired: ex.authExpired };
          if (timeYardWriteUnknown(ex)) return { ok: false, actions, summary: `阳光兑换 #${item.id} 未确认，已中止` };
          const res = timeYardReply(ex);
          if (res) {
            sun = res.sun !== undefined ? num(res.sun) : sun - item.price;
            actions++;
            bought++;
          }
        }
        if (bought > 0) notes.push(`阳光兑×${bought}`);
      }
    }

    const summary = notes.length ? notes.join(' · ') : `节气方案 ${plans.active} 巡检完成`;
    pushTimeLog(state, now, summary);
    return { ok: true, actions, summary };
  });
}

/** Jieqi Skills (`pays=0` upgrade + 30-min recheck, serialized on time_farm queue). */
export async function runNativeJieqiSkills(ctx: FarmWorkContext, manual = false): Promise<NativeWorkResult> {
  return withAccountKeyedLock('time_farm', String(ctx.accountId), async () => {
    const state = timeRuntimeState(ctx.accountId);
    const now = ctx.nowSeconds();
    if (!ctx.active()) return { ok: false, actions: 0, summary: '账号状态已停止' };
    if (!manual && state.lastSkillCheckAt > 0 && now - state.lastSkillCheckAt < 1800) {
      return { ok: true, actions: 0, summary: '节气技能等待半小时回查', nextWakeAt: state.lastSkillCheckAt + 1800 };
    }
    state.lastSkillCheckAt = now;

    const plans = readJieqiScorePlans(ctx.options);
    const plan = plans[plans.active];
    const targets = plan.skillIds.length > 0
      ? plan.skillIds.map((id) => ({ id, cap: plan.skillTargetLevel }))
      : (ctx.options.hbWishSkillItem
          ? ctx.options.hbWishSkillItem.split(/[,\s;；]+/).map(Number).filter((id) => id >= 1 && id <= 24).map((id) => ({ id, cap: 30 }))
          : []);
    if (targets.length === 0) return { ok: true, actions: 0, summary: '未配置节气技能目标', nextWakeAt: now + 1800 };

    const fields = { uinY: ctx.qq, uIdx: ctx.uid || ctx.qq, pays: 0 };
    const query = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 6, ...fields });
    if (!checkAuth(ctx, query)) return { ok: false, actions: 0, summary: query.message, authExpired: query.authExpired };
    const info = timeYardReply(query);
    if (!info || !Array.isArray(info.skillList)) {
      return { ok: false, actions: 0, summary: query.message || '节气技能查询未确认', nextWakeAt: now + 1800 };
    }

    const levels = (info.skillList as Row[]).map((r) => num(r?.lv));
    let points = num(info.yinyangDian);
    let upgraded = 0;

    for (let pass = 0; pass < 50 && points > 0 && ctx.active(); pass++) {
      let acted = false;
      for (const { id, cap } of targets) {
        if (points <= 0 || !ctx.active()) break;
        const lv = levels[id - 1];
        if (lv === undefined || lv >= cap) continue;
        const r = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 7, ...fields, skillid: id });
        if (!checkAuth(ctx, r)) return { ok: false, actions: upgraded, summary: r.message, authExpired: r.authExpired };
        if (timeYardWriteUnknown(r)) {
          return { ok: false, actions: upgraded, summary: `节气技能 #${id} 升级未确认，已中止`, nextWakeAt: now + 1800 };
        }
        const changed = timeYardReply(r);
        if (!changed) return { ok: true, actions: upgraded, summary: `节气技能升级 ${upgraded} 次（#${id} 已停）`, nextWakeAt: now + 1800 };
        points = changed.yinyangDian == null ? points - 100 : num(changed.yinyangDian);
        levels[id - 1] = lv + 1;
        upgraded++;
        acted = true;
        ctx.log('farm', `[节气技能] 技能 #${id} 升至 Lv.${lv + 1}，剩余节气点 ${points}`);
      }
      if (!acted) break;
    }
    return { ok: true, actions: upgraded, summary: `节气技能本轮升级 ${upgraded} 次`, nextWakeAt: now + 1800 };
  });
}

/** Jieqi Friend Seasonal Seed Steal (priority friends first, daily reset, stops immediately on limit or unknown write). */
export async function runNativeJieqiSteal(ctx: FarmWorkContext, manual = false): Promise<NativeWorkResult> {
  if (!manual && !ctx.options.jqStealEnable) return { ok: true, actions: 0, summary: '好友偷节气种子未开启' };
  return withAccountKeyedLock('time_farm', String(ctx.accountId), async () => {
    const state = timeRuntimeState(ctx.accountId);
    const now = ctx.nowSeconds();
    if (!ctx.active()) return { ok: false, actions: 0, summary: '账号状态已停止' };

    const today = experienceDay(now);
    if (state.steal.day !== today) {
      state.steal.day = today;
      state.steal.confirmed = 0;
      state.steal.limited = false;
      state.steal.claimed.clear();
    }
    if (state.steal.limited || state.steal.confirmed >= 10) {
      state.steal.summary = `今日节气偷种已达上限（${state.steal.confirmed}/10）`;
      return { ok: true, actions: 0, summary: state.steal.summary };
    }

    state.steal.running = true;
    try {
      const seasonReply = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 9, uinY: ctx.qq, uIdx: ctx.uid || ctx.qq });
      if (!checkAuth(ctx, seasonReply)) return { ok: false, actions: 0, summary: seasonReply.message, authExpired: seasonReply.authExpired };
      const seedIds = new Set(asRows(asRow(seasonReply.data)?.seedList).map((s) => num(s.id)).filter((id) => id > 0));
      if (seedIds.size === 0) return { ok: false, actions: 0, summary: '本期节气种子列表为空' };

      const rosterReply = await ctx.cgi.callShark('nc', 'cgi_farm_getFriendList', { mod: 'friend' });
      if (!checkAuth(ctx, rosterReply)) return { ok: false, actions: 0, summary: rosterReply.message, authExpired: rosterReply.authExpired };
      const friends = asRows(rosterReply.data)
        .map((f) => ({ qq: farmFriendId(f.uin), uid: farmFriendId(f.uId), nick: String(f.name ?? f.userName ?? '') }))
        .filter((f): f is { qq: string; uid: string; nick: string } => Boolean(f.qq && f.uid));

      const prioritySet = new Set(
        String(ctx.options.jqStealFriends ?? '').split(/[\s,，;；/|]+/).map((s) => s.trim()).filter(Boolean),
      );
      const bjHour = new Date((now + 8 * 3600) * 1000).getUTCHours();
      const allowOthers = bjHour >= (integer(ctx.options.jqStealOtherHour) ?? 0);
      const priorityFriends = friends.filter((f) => prioritySet.has(f.qq) || prioritySet.has(f.uid));
      const otherFriends = allowOthers ? friends.filter((f) => !prioritySet.has(f.qq) && !prioritySet.has(f.uid)) : [];
      const queue = [...priorityFriends, ...otherFriends];

      let actions = 0;
      for (const friend of queue) {
        if (!ctx.active() || state.steal.limited || state.steal.confirmed >= 10) break;
        const fHomeReply = await ctx.cgi.callShark('nc', 'cgi_farm_index', { act: 'run', mod: 'user', ownerId: friend.uid });
        if (!checkAuth(ctx, fHomeReply)) return { ok: false, actions, summary: fHomeReply.message, authExpired: fHomeReply.authExpired };
        const lands = asRows(asRow(fHomeReply.data)?.farmlandStatus);
        for (let i = 0; i < lands.length && ctx.active(); i++) {
          if (state.steal.limited || state.steal.confirmed >= 10) break;
          const plot = lands[i];
          const cropId = num(plot.a);
          const stage = num(plot.b);
          const planted = num(plot.q);
          if (!seedIds.has(cropId) || stage !== 6) continue;
          const place = num(plot.landid, i);
          const key = `${friend.uid}/${place}/${cropId}/${planted}`;
          if (state.steal.claimed.has(key)) continue;

          const steal = await ctx.cgi.callShark('nc', 'cgi_farm_steal_v2?mod=farmlandstatus&act=scrounge', {
            ownerId: friend.uid, place, uIdx: ctx.uid || ctx.qq, uinY: ctx.qq,
          });
          if (!checkAuth(ctx, steal)) return { ok: false, actions, summary: steal.message, authExpired: steal.authExpired };
          if (timeYardBlocked(steal) || (!steal.ok && !Array.isArray(steal.data) && !asRow(steal.data))) {
            return { ok: false, actions, summary: '偷节气种子回包未确认，已中止' };
          }
          const first = Array.isArray(steal.data) ? asRow(steal.data[0]) : asRow(steal.data);
          if (!first) return { ok: false, actions, summary: '偷节气种子回包为空，已中止' };
          const dir = String(first.direction ?? steal.message ?? '');
          if (/上限|已满|今日.*最多/.test(dir)) {
            state.steal.limited = true;
            break;
          }
          if ((first.ecode === undefined || integer(first.ecode) === 0) && num(first.isTerm24Seed, 1) === 1 && num(first.harvest, 1) > 0) {
            state.steal.claimed.add(key);
            state.steal.confirmed++;
            actions++;
            ctx.log('farm', `[节气偷种] 偷取 ${friend.nick || friend.qq} #${place} 作物#${cropId}（今日 ${state.steal.confirmed}/10）`);
          }
        }
      }
      state.steal.lastRunAt = now;
      state.steal.summary = `本次偷种 ${actions} 颗（今日累计 ${state.steal.confirmed}/10${state.steal.limited ? '，已达上限' : ''}）`;
      pushTimeLog(state, now, state.steal.summary);
      return { ok: true, actions, summary: state.steal.summary };
    } finally {
      state.steal.running = false;
    }
  });
}

/** Time Farm direct action router (`refresh|harvest|dig|ripen|score|steal`). */
export async function executeNativeTimeFarmAction(
  ctx: FarmWorkContext,
  input: TimeFarmActionInput,
): Promise<NativeWorkResult> {
  if (input.action === 'score') {
    return runNativeJieqiScoreControl(ctx, { orders: true, scoreReward: true, sunExchange: true });
  }
  if (input.action === 'steal') {
    return runNativeJieqiSteal(ctx, true);
  }
  if ((input.action === 'dig' || input.action === 'ripen') && input.confirmed !== true) {
    return { ok: false, actions: 0, summary: '时光农地铲除或秒熟需要 confirmed: true 确认' };
  }
  if (input.landId !== undefined && (!Number.isInteger(input.landId) || input.landId < 1 || input.landId > 30)) {
    return { ok: false, actions: 0, summary: 'landId 必须在 1–30 之间' };
  }
  if (input.action === 'refresh') {
    return withAccountKeyedLock('time_farm', String(ctx.accountId), async () => {
      const state = timeRuntimeState(ctx.accountId);
      const reply = await ctx.cgi.getTimeSpace();
      if (!checkAuth(ctx, reply)) return { ok: false, actions: 0, summary: reply.message, authExpired: reply.authExpired };
      if (timeFarmReplyOutcome(reply) !== 'confirmed') return { ok: false, actions: 0, summary: reply.message || '时光首页刷新失败' };
      const dts = asRow(reply.data) ?? {};
      const data = asRow(dts.res ?? dts) ?? {};
      const lands = asRows(data.farmlandstatus ?? data.farmlandStatus ?? dts.lands);
      state.lands = toLandSnapshots(lands, ctx);
      return { ok: true, actions: 0, summary: `已同步 ${lands.length} 块时光农地` };
    });
  }
  if (input.action === 'harvest') {
    return runNativeTimeFarmWork(ctx, true);
  }
  return withAccountKeyedLock('time_farm', String(ctx.accountId), async () => {
    const state = timeRuntimeState(ctx.accountId);
    state.panelBusy = true;
    try {
      const strategy = readTimeFarmStrategy(ctx.options);
      if (input.action === 'dig') {
        const r = input.landId !== undefined
          ? await ctx.cgi.callShark('nc', 'cgi_farm_time_space', { act: 'dig', landid: input.landId })
          : await ctx.cgi.timeBatchDig();
        if (!checkAuth(ctx, r)) return { ok: false, actions: 0, summary: r.message, authExpired: r.authExpired };
        if (timeFarmReplyOutcome(r) === 'unknown') return { ok: false, actions: 0, summary: '时光铲除结果未确认' };
        const ok = timeFarmReplyOutcome(r) === 'confirmed';
        return { ok, actions: ok ? 1 : 0, summary: ok ? '时光铲除已确认' : r.message };
      }
      // ripen
      if (input.landId !== undefined) {
        const r = await ctx.cgi.timeFertilize(input.landId, strategy.ripenToolId);
        if (!checkAuth(ctx, r)) return { ok: false, actions: 0, summary: r.message, authExpired: r.authExpired };
        if (timeFarmReplyOutcome(r) === 'unknown') return { ok: false, actions: 0, summary: '时光秒熟结果未确认' };
        const ok = timeFarmReplyOutcome(r) === 'confirmed';
        return { ok, actions: ok ? 1 : 0, summary: ok ? `时光 #${input.landId} 秒熟已确认` : r.message };
      }
      const home = await ctx.cgi.getTimeSpace();
      if (!checkAuth(ctx, home)) return { ok: false, actions: 0, summary: home.message, authExpired: home.authExpired };
      const dts = asRow(home.data) ?? {};
      const lands = asRows((asRow(dts.res ?? dts) ?? {}).farmlandstatus);
      let actions = 0;
      for (const l of lands) {
        if (!ctx.active()) break;
        const lid = num(l.landid ?? l.id);
        const stage = num(l.b ?? l.status);
        if (lid <= 0 || stage < 1 || stage >= 6) continue;
        const r = await ctx.cgi.timeFertilize(lid, strategy.ripenToolId);
        if (!checkAuth(ctx, r)) return { ok: false, actions, summary: r.message, authExpired: r.authExpired };
        if (timeFarmReplyOutcome(r) === 'unknown') return { ok: false, actions, summary: `时光 #${lid} 秒熟未确认，已中止` };
        if (timeFarmReplyOutcome(r) === 'confirmed') actions++;
      }
      return { ok: true, actions, summary: `时光一键秒熟 ${actions} 块` };
    } finally {
      state.panelBusy = false;
    }
  });
}

/** Unified Native Time Yard Snapshot (reads unified yardGiftMode / yardClaimFavor, zero dual-track toggle). */
export async function readNativeTimeYard(ctx: FarmWorkContext): Promise<TimeYardData> {
  const empty = {
    silver: 0, level: 0, rooms: [], npcs: [], stalls: [], tasks: [], treasures: [],
    canDraw: false, canClaimSilver: false,
  };
  if (!ctx.active()) return { ok: false, message: '未登录或会话已失效', ...empty } as TimeYardData;

  const state = timeRuntimeState(ctx.accountId);
  const homeReply = await ctx.cgi.farmTimeYardHome();
  if (homeReply.authExpired) ctx.onAuthExpired(homeReply.message);
  const home = timeYardReply(homeReply);
  if (!home) return { ok: false, message: homeReply.message || '读取时光小院失败', ...empty } as TimeYardData;

  const yard = parseTimeYard(home, ctx.gamedata.timeGarden);
  let tasks = parseTimeYardTasks(home);
  if (tasks === undefined) {
    const tReply = await ctx.cgi.farmTimeYardTaskHome();
    if (tReply.authExpired) {
      ctx.onAuthExpired(tReply.message);
      return { ok: false, message: tReply.message, ...empty } as TimeYardData;
    }
    const td = timeYardReply(tReply);
    if (td) tasks = parseTimeYardTasks(td);
  }
  const badges = await ctx.cgi.farmTimeBadgeInfo();
  if (badges.authExpired) {
    ctx.onAuthExpired(badges.message);
    return { ok: false, message: badges.message, ...empty } as TimeYardData;
  }
  const prosperityMax = integer(timeYardReply(badges)?.curfrmax);
  const treasure = await readYardTreasure(ctx.cgi);
  if (treasure.stopped?.authExpired) {
    ctx.onAuthExpired(treasure.stopped.message);
    return { ok: false, message: treasure.stopped.message, ...empty } as TimeYardData;
  }
  const compasses = integer(treasure.info?.vt22001);
  const treasureDraws = integer(treasure.info?.drawcount);
  const treasures = parseTimeYardTreasureInventory(home, ctx.gamedata.timeGarden);
  const stalls = parseTimeYardStalls(home, ctx.gamedata.timeGarden);
  const npcs = yard.npcs.map(({ npcId, name, hobby, giftCount, giftLimit }) => {
    const room = yard.rooms.find((entry) => entry.npcId === npcId);
    const location = room ? `房${room.roomId}${room.roomStatus === 2 ? ' · 待结账' : ''}` : '闲逛';
    return { npcId, name, hobby, giftCount, giftLimit, location };
  });
  const canClaimSilver = state.yard.canClaimFreeSilver(home, ctx.nowSeconds());
  const useFavorClaim = readYardClaimFavor(ctx.options);
  const rooms = useFavorClaim
    ? yard.rooms.map((room) => {
        const npc = yard.npcs.find(({ npcId }) => npcId === room.npcId);
        const giftId = npc && state.yard.pluginFavorTiers(npc.npcId, npc.favor, npc.flag, ctx.gamedata.timeGarden)[0];
        return { ...room, giftId };
      })
    : yard.rooms;

  return {
    ...yard,
    ok: true,
    prosperityMax,
    canClaimSilver,
    compasses,
    treasureDraws,
    npcs,
    stalls,
    rooms,
    visitors: pluginYardVisitorsSnapshot(home),
    metrics: pluginYardMetrics(home, timeYardReply(badges), treasure.info),
    lists: pluginYardLists(home, ctx.gamedata.timeGarden),
    tasks: tasks ?? [],
    treasures,
  } as TimeYardData;
}

/** Unified Native Time Yard Action (serialized on time_farm queue + DesktopTimeYard mutex). */
export async function executeNativeTimeYardAction(
  ctx: FarmWorkContext,
  input: TimeYardActionInput,
): Promise<{ ok: boolean; message: string }> {
  return withAccountKeyedLock('time_farm', String(ctx.accountId), async () => {
    const state = timeRuntimeState(ctx.accountId);
    return state.yard.withYard(async () => {
      const fail = (message: string) => ({ ok: false, message });
      if (!ctx.active()) return fail('账号未登录或授权已变更');
      const roomId = integer(input.roomId) ?? 0;
      const npcId = integer(input.npcId) ?? 0;
      const giftId = integer(input.giftId) ?? 0;
      const itemId = integer(input.itemId) ?? 0;
      const stallId = integer(input.stallId) ?? 0;
      let send: (() => Promise<CgiReply | undefined>) | undefined;

      if (input.action === 'taskCommit' && npcId > 0) send = () => ctx.cgi.farmTimeTaskCommit(npcId, roomId > 0 ? roomId : undefined);
      if (input.action === 'taskCancel' && npcId > 0) send = () => ctx.cgi.farmTimeTaskCancel(npcId, roomId > 0 ? roomId : undefined);
      if (input.action === 'exCrop' && itemId > 0) send = () => ctx.cgi.farmTimeExCrop(itemId);
      if (input.action === 'xtUp' && stallId > 0 && itemId > 0) {
        const type = integer(ctx.gamedata.timeGarden.product?.[String(itemId)]?.type);
        if (type !== undefined && type > 0) send = () => ctx.cgi.farmTimeStallList(stallId, itemId, (type % 3) + 1);
      }
      if (input.action === 'xtDown' && stallId > 0) send = () => ctx.cgi.farmTimeStallRemove(stallId);

      if (['freeSilver', 'roomMoney', 'onceDraw', 'talk', 'favorGift', 'xtCollect'].includes(input.action)) {
        const current = await ctx.cgi.farmTimeYardHome();
        if (!ctx.active()) return fail('账号授权已变更');
        if (current.authExpired) ctx.onAuthExpired(current.message);
        const home = timeYardReply(current);
        if (!home) return fail(current.message);
        const yard = parseTimeYard(home, ctx.gamedata.timeGarden);
        const room = yard.rooms.find((entry) => entry.roomId === roomId);
        if (input.action === 'freeSilver') send = () => state.yard.claimFreeSilver(ctx.cgi, home, ctx.nowSeconds());
        if (input.action === 'xtCollect' && itemId > 0
          && parseTimeYardStalls(home, ctx.gamedata.timeGarden).some((st) => st.id === stallId && st.itemId === itemId && st.canCollect)) {
          send = () => ctx.cgi.farmTimeStallCollect(stallId);
        }
        if (input.action === 'onceDraw' && yard.canDraw) send = () => ctx.cgi.farmTimeOnceDraw();
        if (input.action === 'roomMoney' && room?.canCollect) send = () => ctx.cgi.farmTimeRoomMoney(roomId);
        if (input.action === 'talk' && room?.canTalk && npcId === room.npcId) send = () => ctx.cgi.farmTimeTalk(npcId, roomId);
        if (input.action === 'favorGift') {
          const npc = yard.npcs.find((entry) => entry.npcId === npcId);
          if (npc && giftId > 0) {
            const preferUnifiedFavor = readYardClaimFavor(ctx.options) || readYardGiftMode(ctx.options) !== 'none';
            if (preferUnifiedFavor && giftId === state.yard.pluginFavorTiers(npcId, npc.favor, npc.flag, ctx.gamedata.timeGarden)[0]) {
              send = () => state.yard.claimPluginFavor(ctx.cgi, npcId, giftId);
            } else if (giftId === nextTimeYardFavor(npc.favor, npc.flag, ctx.gamedata.timeGarden)) {
              send = () => ctx.cgi.farmTimeNPCFavorGift(npcId, giftId);
            }
          }
        }
      }

      if (!send) return fail('时光小院当前无此可执行操作');
      const reply = await send();
      if (!ctx.active()) return fail('账号授权已变更');
      if (!reply) return fail('时光小院今日已领取免费银子');
      if (reply.authExpired) ctx.onAuthExpired(reply.message);
      const confirmed = input.action === 'exCrop' ? timeFarmReplyOutcome(reply) === 'confirmed' : Boolean(timeYardReply(reply));
      const result = confirmed ? asRow(reply.data) : undefined;
      const silver = integer(result?.add_silver);
      let message = silver !== undefined && silver > 0 ? `领取银子 ${silver}`
        : result && input.action === 'xtCollect' ? `已收取小摊 #${stallId}` : reply.message;
      if (input.action === 'exCrop' && !confirmed && message === 'ok') message = '时光小院供奉未确认成功';
      ctx.log('farm', `时光小院 · ${message}`);
      return { ok: result !== undefined, message };
    });
  });
}
