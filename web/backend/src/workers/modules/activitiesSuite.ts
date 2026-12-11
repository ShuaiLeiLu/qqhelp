/**
 * 互动活动兼容桥接层：所有核心逻辑统一收敛至纯原生 activitiesCenter.ts。
 * 互动活动过渡适配层：路由至纯原生 activitiesCenter.ts 与 activitiesExecutors.ts。
 */

import type { GameData } from '../../qq/gamedata.js';
import type {
  ActivitiesSnapshotView,
  ActivityItemView,
  ActivityOptions,
  ActivitySuiteResult,
} from '../nativeContracts.js';
import type { NativeModuleContext } from '../nativeSubsystems.js';
import {
  ACTIVITY_CENTER_CATALOG,
  ACTIVITY_SPEC_BY_ID,
  createActivityClaims,
  createMemoryActivityJournal,
  normalizeActivityOptions,
  readActivities,
  runActivities,
  type ActivityCenterContext,
  type ActivityDomain,
  type ActivityGroup,
  type ActivityRunStatus,
  type ActivityRuntimeRecord,
  type ActivitySpec,
} from './activitiesCenter.js';
import { buildNativeActivityRule } from './activitiesCatalog.js';
import { executeNativeActivity } from './activitiesExecutors.js';
import { journalCacheView, type ManagedActivityJournal } from './activitiesJournal.js';

export type {
  ActivitiesSnapshotView,
  ActivityDomain,
  ActivityGroup,
  ActivityItemView,
  ActivityRunStatus,
  ActivityRuntimeRecord,
  ActivitySpec,
  ActivitySuiteResult,
};

/** 原生互动活动 112 项唯一目录（与 activitiesCenter.ACTIVITY_CENTER_CATALOG 同一数组）。 */
export const ACTIVITY_CATALOG: readonly ActivitySpec[] = ACTIVITY_CENTER_CATALOG;

type BridgeJournalEntry = { journal: ManagedActivityJournal; clockRef: { now: () => number } };
const bridgeJournals = new WeakMap<object, Map<string, BridgeJournalEntry>>();
const nativeBridgeJournals = new Map<string, BridgeJournalEntry>();

function getBridgeJournal(ctx: NativeModuleContext, scope = 'native'): ManagedActivityJournal {
  const clock = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  if (scope === 'native') {
    const key = JSON.stringify([ctx.qq ?? '', ctx.uId ?? '']);
    let entry = nativeBridgeJournals.get(key);
    if (!entry) {
      const clockRef = { now: clock };
      entry = { journal: createMemoryActivityJournal(() => clockRef.now()), clockRef };
      nativeBridgeJournals.set(key, entry);
    } else {
      entry.clockRef.now = clock;
    }
    return entry.journal;
  }
  let byAccount = bridgeJournals.get(ctx.cgi);
  if (!byAccount) {
    byAccount = new Map();
    bridgeJournals.set(ctx.cgi, byAccount);
  }
  const key = JSON.stringify([ctx.qq ?? '', ctx.uId ?? '', scope]);
  let entry = byAccount.get(key);
  if (!entry) {
    const clockRef = { now: clock };
    entry = { journal: createMemoryActivityJournal(() => clockRef.now()), clockRef };
    byAccount.set(key, entry);
  } else {
    entry.clockRef.now = clock;
  }
  return entry.journal;
}

function toActivityCenterContext(ctx: NativeModuleContext, scope = 'native'): ActivityCenterContext {
  const clock = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  const journal = getBridgeJournal(ctx, scope);
  const base = {
    accountId: 0,
    uid: ctx.uId ?? '',
    qq: ctx.qq ?? '',
    cgi: ctx.cgi,
    gamedata: { magicPoolRewards: ctx.magicPoolRewards } as unknown as GameData,
    nowSeconds: clock,
    active: () => ctx.magicRewardsActive?.() ?? true,
    log: (scope: 'farm' | 'ranch' | 'system', message: string) => {
      if (scope === 'farm' || scope === 'ranch') ctx.log?.(scope, message);
      else ctx.log?.('farm', message);
    },
    onAuthExpired: (message: string) => {
      ctx.log?.('farm', `[互动活动] ${message}`);
    },
  };
  const claims = createActivityClaims(base, journal);
  const playerClient = ctx.activityPlayerClient ?? ctx.readActivityPlayerClient?.() ?? { platform: 14, version: 1 };
  return {
    ...base,
    options: normalizeActivityOptions((ctx.farm ?? {}) as Partial<ActivityOptions>),
    claims,
    journal,
    farmVipExpiresAt: ctx.farmVipExpiresAt,
    ranchActivityVip: ctx.ranchActivityVip,
    farmLevel: ctx.farmLevel,
    playerClient,
    queryAttempts: ctx.activityQueryAttempts ?? 3,
    nativeCtx: ctx,
  };
}

/** 构造「互动活动」页面所需的全量 112 项原生快照。 */
export function getActivitiesSnapshot(ctx: NativeModuleContext): ActivitiesSnapshotView {
  return readActivities(toActivityCenterContext(ctx));
}

/** 按领域（farm / ranch / all）或指定 activityId 执行活动并记录每项状态。 */
export async function runActivitiesByDomain(
  ctx: NativeModuleContext,
  domain: 'farm' | 'ranch' | 'all' = 'all',
  opts: { activityId?: string; manual?: boolean } = {},
): Promise<ActivitySuiteResult> {
  return runActivities(toActivityCenterContext(ctx), {
    reason: opts.manual || opts.activityId ? 'manual' : 'scheduled',
    domain,
    activityId: opts.activityId,
  });
}

/** 兼容分组调用入口。 */
export async function runActivitiesCatalog(
  ctx: NativeModuleContext,
  groups?: Array<ActivityGroup>,
): Promise<ActivitySuiteResult> {
  if (!groups || groups.length === 0) return runActivitiesByDomain(ctx, 'all');
  const hasPasture = groups.includes('pasture');
  const hasFarm = groups.includes('farm') || groups.includes('mine_app') || groups.includes('vip_weekly');
  if (hasPasture && !hasFarm) return runActivitiesByDomain(ctx, 'ranch');
  if (hasFarm && !hasPasture) return runActivitiesByDomain(ctx, 'farm');
  return runActivitiesByDomain(ctx, 'all');
}

/**
 * 过渡兼容入口：供未修改的 scheduler.ts 在 WP-E 集成前继续编译。
 * 路由至纯原生 executeNativeActivity。
 */
export async function runSharkActivity(
  ctx: NativeModuleContext,
  id: string,
  rule: Record<string, unknown> = {},
  pluginId = 'native',
) {
  const spec = ACTIVITY_SPEC_BY_ID.get(id);
  if (!spec) throw new Error(`找不到活动 ${id}`);
  const centerCtx = toActivityCenterContext(ctx, pluginId);
  const journal = centerCtx.journal!;
  const mergedRule: Record<string, unknown> = {
    ...buildNativeActivityRule(centerCtx.options, spec, true),
    ...rule,
    ...(pluginId !== 'native' ? { _legacyReplayScope: pluginId } : {}),
  };
  return executeNativeActivity(
    {
      accountId: centerCtx.accountId,
      qq: centerCtx.qq,
      uid: centerCtx.uid,
      cgi: centerCtx.cgi,
      gamedata: centerCtx.gamedata,
      options: centerCtx.options,
      rule: mergedRule,
      nowSeconds: centerCtx.nowSeconds,
      active: centerCtx.active,
      cache: journalCacheView(journal, centerCtx.nowSeconds),
      journal,
      claims: centerCtx.claims,
      log: centerCtx.log,
      onAuthExpired: centerCtx.onAuthExpired,
      farmVipExpiresAt: centerCtx.farmVipExpiresAt ?? (() => 0),
      ranchActivityVip: centerCtx.ranchActivityVip ?? (() => undefined),
      farmLevel: centerCtx.farmLevel ?? (() => 0),
      playerClient: centerCtx.playerClient ?? { platform: 14, version: 1 },
      queryAttempts: centerCtx.queryAttempts ?? 3,
      manual: true,
      nativeCtx: ctx,
    },
    spec,
  );
}
