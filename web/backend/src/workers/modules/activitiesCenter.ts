import { experienceDay } from '../experience.js';
import type {
  ActivitiesCenterExports,
  ActivitiesSnapshotView,
  ActivityClaimJournal,
  ActivityItemView,
  ActivityOptions,
  ActivityRunInput,
  ActivitySuiteResult,
  ActivityWorkContext,
  NativeWorkContext,
  SharedActivityClaims,
} from '../nativeContracts.js';
import type { NativeModuleContext } from '../nativeSubsystems.js';
import {
  ACTIVITY_CENTER_CATALOG,
  ACTIVITY_SPEC_BY_ID,
  buildNativeActivityRule,
  buildProtocolLabel,
  DEFAULT_ACTIVITY_SCHEDULE_HOURS,
  extractConverterChoices,
  normalizeActivityOptions,
  parseActivityScheduleHours,
  resolveActivityConfigActive,
  SPECIAL_CONFIG_IDS,
  type ActivityDomain,
  type ActivityGroup,
  type ActivityRunStatus,
  type ActivitySpec,
} from './activitiesCatalog.js';
import {
  executeNativeActivity,
  type ActivityExecEnv,
  type WeeklyCommandFetcher,
} from './activitiesExecutors.js';
import {
  ACTIVITY_JOURNAL_PREFIX,
  activityJournalSection,
  beijingDayStart,
  beijingHour,
  computeActivityExpiry,
  createActivityClaims,
  createMemoryActivityJournal,
  createPersistentActivityJournal,
  journalCacheView,
  journalForClaims,
  PERSISTED_ACTIVITY_MARKERS,
  type ActivityJournalPersistedPayload,
  type ActivityJournalStore,
  type ManagedActivityJournal,
} from './activitiesJournal.js';

export {
  ACTIVITY_CENTER_CATALOG,
  ACTIVITY_JOURNAL_PREFIX,
  ACTIVITY_SPEC_BY_ID,
  activityJournalSection,
  computeActivityExpiry,
  createActivityClaims,
  createMemoryActivityJournal,
  createPersistentActivityJournal,
  DEFAULT_ACTIVITY_SCHEDULE_HOURS,
  extractConverterChoices,
  normalizeActivityOptions,
  parseActivityScheduleHours,
  PERSISTED_ACTIVITY_MARKERS,
  SPECIAL_CONFIG_IDS,
  type ActivityDomain,
  type ActivityGroup,
  type ActivityJournalPersistedPayload,
  type ActivityJournalStore,
  type ActivityRunStatus,
  type ActivitySpec,
  type ManagedActivityJournal,
};

/** 运行时可选注入扩展（完全兼容标准 ActivityWorkContext）。 */
export interface ActivityCenterContext extends ActivityWorkContext {
  journal?: ActivityClaimJournal;
  farmVipExpiresAt?: () => number;
  ranchActivityVip?: () => { expiresAt: number; vip: number } | undefined;
  farmLevel?: () => number;
  playerClient?: { platform: number; version: string | number };
  queryAttempts?: 1 | 3 | 4;
  weeklyCommandGet?: WeeklyCommandFetcher;
  nativeCtx?: NativeModuleContext;
  /** 仅用于测试或特定调用覆盖项间等待毫秒（默认 350ms）。 */
  interItemDelayMs?: number;
}

export interface ActivityRuntimeRecord {
  lastRunAt: number;
  status: ActivityRunStatus;
  detail: string;
}

interface AccountCenterState {
  records: Map<string, ActivityRuntimeRecord>;
  fallbackJournal: ManagedActivityJournal;
  running: boolean;
  day: string;
  usedSlots: Set<number>;
  pendingRetryIds: string[];
  retryUsedForSlot: boolean;
  retryAt: number | null;
  warning: string | null;
  lastFarmRunAt: number;
  lastRanchRunAt: number;
}

const INACTIVE_CACHE_MS = 6 * 3600 * 1000;
const DAY_SECONDS = 86_400;
const accountStates = new Map<string, AccountCenterState>();

function stateKey(accountId: number, qq: string, uid: string): string {
  return JSON.stringify([accountId, qq, uid]);
}

function getAccountState(accountId: number, qq: string, uid: string, clock: () => number): AccountCenterState {
  const key = stateKey(accountId, qq, uid);
  let state = accountStates.get(key);
  if (!state) {
    state = {
      records: new Map(),
      fallbackJournal: createMemoryActivityJournal(clock),
      running: false,
      day: '',
      usedSlots: new Set(),
      pendingRetryIds: [],
      retryUsedForSlot: false,
      retryAt: null,
      warning: null,
      lastFarmRunAt: 0,
      lastRanchRunAt: 0,
    };
    accountStates.set(key, state);
  }
  return state;
}

/** 供账号换授权/登出或测试清理运行时状态。 */
export function resetActivityCenterState(accountId?: number, qq?: string, uid?: string): void {
  if (accountId === undefined) {
    accountStates.clear();
    return;
  }
  if (qq !== undefined && uid !== undefined) {
    accountStates.delete(stateKey(accountId, qq, uid));
    return;
  }
  const prefix = `[${accountId},`;
  for (const key of accountStates.keys()) {
    if (key.startsWith(prefix)) accountStates.delete(key);
  }
}

export function computeNextScheduledRunAt(
  nowSeconds: number,
  hours: readonly number[],
  usedSlots: ReadonlySet<number>,
  dayMatches: boolean,
): number | null {
  if (hours.length === 0) return null;
  const dayStart = beijingDayStart(nowSeconds);
  const currentHour = beijingHour(nowSeconds);
  for (const h of hours) {
    if (dayMatches && usedSlots.has(h)) continue;
    const slotTs = dayStart + h * 3600;
    if (h >= currentHour) {
      return Math.max(nowSeconds, slotTs);
    }
  }
  return dayStart + DAY_SECONDS + hours[0] * 3600;
}

function resolveJournal(ctx: ActivityCenterContext, state: AccountCenterState): ActivityClaimJournal {
  return ctx.journal ?? journalForClaims(ctx.claims) ?? state.fallbackJournal;
}

function isActivityItemEnabled(spec: ActivitySpec, options: Readonly<ActivityOptions>, disabledSet: ReadonlySet<string>): boolean {
  if (disabledSet.has(spec.id)) return false;
  if (spec.id === 'AppFarmJingDing' && !options.actMineJingding) return false;
  return true;
}

/** 校验执行入参（供 server.ts 路由前置返回 400）。 */
export function validateActivityRunInput(input: {
  domain?: string;
  activityId?: string;
}): { ok: true; domain: 'farm' | 'ranch' | 'all'; activityId?: string } | { ok: false; message: string } {
  const domain = input.domain ?? 'all';
  if (domain !== 'farm' && domain !== 'ranch' && domain !== 'all') {
    return { ok: false, message: `未知活动领域: ${domain}` };
  }
  if (input.activityId !== undefined && input.activityId !== '') {
    const spec = ACTIVITY_SPEC_BY_ID.get(input.activityId);
    if (!spec) {
      return { ok: false, message: `未知活动 ID: ${input.activityId}` };
    }
    if (domain !== 'all' && spec.domain !== domain) {
      return { ok: false, message: `活动 ${input.activityId} 属于 ${spec.domain} 域，与请求域 ${domain} 不匹配` };
    }
    return { ok: true, domain, activityId: spec.id };
  }
  return { ok: true, domain };
}

/** 读取互动活动中心完整原生快照（精确 112 项 + 调度/重试/预警/转换器清单；只读不触发领取）。 */
export function readActivities(ctx: ActivityWorkContext): ActivitiesSnapshotView {
  const ext = ctx as ActivityCenterContext;
  const nowSec = ext.nowSeconds();
  const opts = normalizeActivityOptions(ext.options);
  const state = getAccountState(ext.accountId, ext.qq, ext.uid, ext.nowSeconds);
  const journal = resolveJournal(ext, state);
  const cacheView = journalCacheView(journal, ext.nowSeconds);
  const disabledSet = new Set(opts.activityDisabledIds ?? []);
  const catalog = ext.gamedata?.magicPoolRewards;

  const items: ActivityItemView[] = ACTIVITY_CENTER_CATALOG.map((spec) => {
    const enabled = isActivityItemEnabled(spec, opts, disabledSet);
    const rec = state.records.get(spec.id);
    return {
      id: spec.id,
      name: spec.name,
      domain: spec.domain,
      group: spec.group,
      protocol: buildProtocolLabel(spec),
      enabled,
      requiresLottery: Boolean(spec.requiresLottery),
      requiresExchange: Boolean(spec.requiresExchange || spec.optionalExchange),
      lastRunAt: rec?.lastRunAt ?? 0,
      status: !enabled ? 'disabled' : (rec?.status ?? 'idle'),
      detail: !enabled ? '已关闭' : (rec?.detail ?? '待自动巡检'),
      configActive: resolveActivityConfigActive(spec, catalog, nowSec),
      hasSpecialConfig: Boolean(spec.hasSpecialConfig || SPECIAL_CONFIG_IDS.has(spec.id)),
    };
  });

  const farmItems = items.filter((i) => i.domain === 'farm');
  const ranchItems = items.filter((i) => i.domain === 'ranch');
  const hours = parseActivityScheduleHours(opts.activityScheduleHours, opts.activityEveningEnabled);
  const today = experienceDay(nowSec);
  const scheduledNext = opts.activityAutoEnable
    ? computeNextScheduledRunAt(nowSec, hours, state.usedSlots, state.day === today)
    : null;
  const nextRunAt =
    state.retryAt !== null && scheduledNext !== null
      ? Math.min(state.retryAt, scheduledNext)
      : state.retryAt ?? scheduledNext;

  return {
    ok: true,
    updatedAt: Date.now(),
    autoEnable: Boolean(opts.activityAutoEnable),
    autoFarmEnable: Boolean(opts.activityFarmEnable),
    autoRanchEnable: Boolean(opts.activityRanchEnable),
    autoLottery: Boolean(opts.activityAutoLottery),
    autoExchange: Boolean(opts.activityAutoExchange),
    lastDayOnly: Boolean(opts.activityLastDayOnly),
    scheduleHours: opts.activityScheduleHours,
    lastFarmRunAt: state.lastFarmRunAt,
    lastRanchRunAt: state.lastRanchRunAt,
    farmTotal: farmItems.length,
    farmEnabled: farmItems.filter((i) => i.enabled).length,
    farmClaimed: farmItems.filter((i) => i.status === 'claimed').length,
    ranchTotal: ranchItems.length,
    ranchEnabled: ranchItems.filter((i) => i.enabled).length,
    ranchClaimed: ranchItems.filter((i) => i.status === 'claimed').length,
    running: state.running,
    eveningEnabled: Boolean(opts.activityEveningEnabled),
    retryMinutes: opts.activityRetryMinutes,
    nextRunAt,
    retryAt: state.retryAt,
    warning: state.warning,
    items,
    converters: extractConverterChoices(catalog, cacheView),
  };
}

const pauseMs = (ms: number) => (ms > 0 ? new Promise((resolve) => setTimeout(resolve, ms)) : Promise.resolve());

/** 执行互动活动中心（支持定时场次 6/16/可选20点 + 失败延迟重试 5/60分钟 + 手动按域/单项立即执行）。 */
export async function runActivities(
  ctx: ActivityWorkContext,
  input: ActivityRunInput,
): Promise<ActivitySuiteResult & { nextWakeAt?: number }> {
  const ext = ctx as ActivityCenterContext;
  const validated = validateActivityRunInput(input);
  if (!validated.ok) {
    throw new Error(validated.message);
  }

  const opts = normalizeActivityOptions(ext.options);
  const state = getAccountState(ext.accountId, ext.qq, ext.uid, ext.nowSeconds);
  const nowSec = ext.nowSeconds();
  const today = experienceDay(nowSec);
  const hours = parseActivityScheduleHours(opts.activityScheduleHours, opts.activityEveningEnabled);

  if (state.running) {
    return {
      actions: 0,
      claimedNames: [],
      summary: '互动活动正在执行中，跳过并发重复触发',
      nextWakeAt: state.retryAt ?? undefined,
    };
  }
  if (!ext.active()) {
    return {
      actions: 0,
      claimedNames: [],
      summary: '账号工作状态未就绪，已跳过活动执行',
    };
  }

  const manual = input.reason === 'manual' || Boolean(validated.activityId);
  let targetIds: string[] | undefined;
  let isRetryPass = false;

  if (!manual) {
    if (!opts.activityAutoEnable) {
      return { actions: 0, claimedNames: [], summary: '互动活动自动托管已关闭' };
    }
    if (state.day !== today) {
      state.day = today;
      state.usedSlots.clear();
      state.pendingRetryIds = [];
      state.retryUsedForSlot = false;
      state.retryAt = null;
    }

    if (state.pendingRetryIds.length > 0 && state.retryAt !== null) {
      if (nowSec < state.retryAt) {
        return {
          actions: 0,
          claimedNames: [],
          summary: '等待失败活动重试时间',
          nextWakeAt: state.retryAt,
        };
      }
      targetIds = [...state.pendingRetryIds];
      isRetryPass = true;
      state.pendingRetryIds = [];
      state.retryAt = null;
      state.retryUsedForSlot = true;
    } else {
      const currentHour = beijingHour(nowSec);
      const dueSlot = hours.find((h) => h <= currentHour && !state.usedSlots.has(h));
      if (dueSlot === undefined) {
        const nextWakeAt = computeNextScheduledRunAt(nowSec, hours, state.usedSlots, true) ?? undefined;
        return {
          actions: 0,
          claimedNames: [],
          summary: '等待下一个活动场次',
          nextWakeAt,
        };
      }
      state.usedSlots.add(dueSlot);
      state.retryUsedForSlot = false;
      state.pendingRetryIds = [];
      state.retryAt = null;
    }
  }

  const domain = validated.domain;
  let list: ActivitySpec[] = [...ACTIVITY_CENTER_CATALOG];
  if (validated.activityId) {
    const one = ACTIVITY_SPEC_BY_ID.get(validated.activityId);
    list = one ? [one] : [];
  } else if (targetIds) {
    const idSet = new Set(targetIds);
    list = list.filter((s) => idSet.has(s.id) && (domain === 'all' || s.domain === domain));
  } else if (domain !== 'all') {
    list = list.filter((s) => s.domain === domain);
  }

  if (!manual && !validated.activityId) {
    list = list.filter((s) => (s.domain === 'farm' ? opts.activityFarmEnable : opts.activityRanchEnable));
  }

  const journal = resolveJournal(ext, state);
  const cacheView = journalCacheView(journal, ext.nowSeconds);
  const disabledSet = new Set(opts.activityDisabledIds ?? []);
  const itemDelay = ext.interItemDelayMs ?? 350;

  let actions = 0;
  let activeCount = 0;
  let stoppedByCooldown = false;
  let authExpired = false;
  const claimedNames: string[] = [];
  const failedIds: string[] = [];
  const failedNames: string[] = [];

  state.running = true;
  try {
    for (const spec of list) {
      if (!ext.active()) {
        break;
      }

      if (!validated.activityId && !isActivityItemEnabled(spec, opts, disabledSet)) {
        state.records.set(spec.id, {
          lastRunAt: Date.now(),
          status: 'disabled',
          detail: spec.id === 'AppFarmJingDing' ? '未启用活动钥匙消耗' : '已关闭',
        });
        continue;
      }

      const prev = state.records.get(spec.id);
      const wallNow = Date.now();
      if (!manual && !isRetryPass && prev && prev.status === 'inactive' && wallNow - prev.lastRunAt < INACTIVE_CACHE_MS) {
        continue;
      }

      const rule = buildNativeActivityRule(opts, spec, manual);
      const execEnv: ActivityExecEnv = {
        accountId: ext.accountId,
        qq: ext.qq,
        uid: ext.uid,
        cgi: ext.cgi,
        gamedata: ext.gamedata,
        options: opts,
        rule,
        nowSeconds: ext.nowSeconds,
        active: ext.active,
        cache: cacheView,
        journal,
        claims: ext.claims,
        log: ext.log,
        onAuthExpired: ext.onAuthExpired,
        farmVipExpiresAt: ext.farmVipExpiresAt ?? (() => 0),
        ranchActivityVip: ext.ranchActivityVip ?? (() => undefined),
        farmLevel: ext.farmLevel ?? (() => 0),
        playerClient: ext.playerClient ?? { platform: 14, version: 1 },
        queryAttempts: ext.queryAttempts ?? 3,
        manual,
        weeklyCommandGet: ext.weeklyCommandGet,
        nativeCtx: ext.nativeCtx,
      };

      let outcome;
      try {
        outcome = await executeNativeActivity(execEnv, spec);
      } catch (err) {
        const message = err instanceof Error ? err.message : String(err);
        outcome = {
          actions: 0,
          claimed: false,
          status: 'error' as const,
          detail: `${spec.name}运行出错: ${message}`,
        };
      }

      if (outcome.claimed) {
        actions += Math.max(1, outcome.actions);
        claimedNames.push(spec.name);
        ext.log(spec.domain === 'ranch' ? 'ranch' : 'farm', `[互动活动] ${spec.name}：${outcome.detail}`);
      }

      if (outcome.cooldown) {
        state.records.set(spec.id, { lastRunAt: Date.now(), status: 'idle', detail: outcome.detail });
        stoppedByCooldown = true;
        break;
      }

      state.records.set(spec.id, { lastRunAt: Date.now(), status: outcome.status, detail: outcome.detail });

      if (outcome.authExpired) {
        authExpired = true;
        ext.onAuthExpired(outcome.detail || '登录态失效');
        break;
      }

      if (outcome.status === 'error') {
        failedIds.push(spec.id);
        failedNames.push(spec.name);
      } else if (outcome.status === 'claimed' || outcome.status === 'online') {
        activeCount++;
      }

      if (list.length > 1) {
        await pauseMs(itemDelay);
      }
    }
  } finally {
    state.running = false;
  }

  const finishedAt = Date.now();
  const endSec = ext.nowSeconds();

  if (authExpired) {
    return {
      actions,
      summary: `登录态失效（已领 ${claimedNames.length} 项）`,
      authExpired: true,
      claimedNames,
    };
  }

  if (!validated.activityId && !stoppedByCooldown) {
    if (domain === 'farm' || domain === 'all') state.lastFarmRunAt = finishedAt;
    if (domain === 'ranch' || domain === 'all') state.lastRanchRunAt = finishedAt;
  }

  let nextWakeAt: number | undefined;
  if (!stoppedByCooldown) {
    if (failedIds.length > 0) {
      if (opts.activityEarlyWarning) {
        state.warning = `有 ${failedIds.length} 项活动执行出错：${failedNames.slice(0, 3).join('、')}${failedNames.length > 3 ? '…' : ''}`;
      }
      if (!manual && !state.retryUsedForSlot) {
        state.pendingRetryIds = failedIds;
        state.retryAt = endSec + opts.activityRetryMinutes * 60;
        nextWakeAt = state.retryAt;
        ext.log(
          'system',
          `[互动活动] 有 ${failedIds.length} 项活动执行出错，将在 ${opts.activityRetryMinutes} 分钟后延迟重试`,
        );
      } else if (!manual) {
        state.pendingRetryIds = [];
        state.retryAt = null;
        nextWakeAt = computeNextScheduledRunAt(endSec, hours, state.usedSlots, state.day === experienceDay(endSec)) ?? undefined;
      }
    } else {
      if (!validated.activityId || state.pendingRetryIds.length === 0) {
        state.warning = null;
      }
      if (!manual) {
        state.pendingRetryIds = [];
        state.retryAt = null;
        nextWakeAt = computeNextScheduledRunAt(endSec, hours, state.usedSlots, state.day === experienceDay(endSec)) ?? undefined;
      }
    }
  }

  const label = validated.activityId
    ? (list[0]?.name ?? validated.activityId)
    : domain === 'farm'
      ? '农场活动'
      : domain === 'ranch'
        ? '牧场活动'
        : '全部农牧活动';

  if (stoppedByCooldown) {
    return {
      actions,
      claimedNames,
      summary: `${label}触发官方频率保护冷却，已领${claimedNames.length}项，冷却结束后自动续跑`,
      nextWakeAt,
    };
  }

  const summary =
    claimedNames.length > 0
      ? `${label}扫描${list.length}项(在线${activeCount})，领取${claimedNames.length}项：${claimedNames.slice(0, 6).join('、')}${claimedNames.length > 6 ? '…' : ''}`
      : failedIds.length > 0
        ? `${label}扫描${list.length}项，${failedIds.length}项失败：${failedNames.slice(0, 4).join('、')}`
        : `${label}扫描${list.length}项(在线${activeCount})，当前无可领奖励`;

  return {
    actions,
    claimedNames,
    summary,
    ...(nextWakeAt !== undefined ? { nextWakeAt } : {}),
  };
}

// 编译期契约自检：确保导出严格匹配 nativeContracts.ts 中冻结的 ActivitiesCenterExports
const _contractCheck: ActivitiesCenterExports = {
  readActivities,
  runActivities,
  createActivityClaims,
};
void _contractCheck;
