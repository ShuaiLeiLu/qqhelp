import type {
  ActivityClaimEntry,
  ActivityClaimJournal,
  ClaimRecord,
  ClaimState,
  NativeWorkContext,
  NativeWorkResult,
  SharedActivityClaims,
} from '../nativeContracts.js';
import { withAccountKeyedLock } from '../nativeLocks.js';

export const ACTIVITY_JOURNAL_PREFIX = 'activityJournal:';

export type ActivityExpiryPolicy = 'tomorrow' | 'now' | 'next_tuesday' | 'next_thursday' | 'forever';

export interface PersistedActivityMarkerSpec {
  readonly id: string;
  readonly key: string;
  readonly policy: ActivityExpiryPolicy;
  readonly note: string;
}

/**
 * 16 项持久化活动日标记与周期到期规范。
 * 统一按 (accountId, qq, uid) 隔离存入 activityJournal: 命名空间。
 */
export const PERSISTED_ACTIVITY_MARKERS: readonly PersistedActivityMarkerSpec[] = [
  { id: 'AppFarm30FanLiGou', key: 'app_farm_fanligou_today', policy: 'tomorrow', note: '矿山全额返利购当日签到标记' },
  { id: 'AppFarm30XinNianKuangGong', key: 'app_farm_xinniankuanggong_today_get', policy: 'tomorrow', note: '矿山新年矿工限时奖励日标记' },
  { id: 'Farm30BuChangGift2', key: 'farm_buchang_gift2_today', policy: 'tomorrow', note: '农场全民礼包二当日标记' },
  { id: 'Farm30Passport', key: 'farm_passport_today', policy: 'tomorrow', note: '农场通行证当日无奖标记' },
  { id: 'Farm30ShouWeiJinJie', key: 'shou_wei_get_reward_today', policy: 'tomorrow', note: '守卫进阶一每日气韵标记' },
  { id: 'PastureJiuGongGe', key: 'pasture_jiugongge_signin_today', policy: 'tomorrow', note: '牧场幸运九宫格签到标记' },
  { id: 'Farm7QianDao', key: 'farm_sevenqiandao_<day>', policy: 'tomorrow', note: '农场七日签到按天档位标记' },
  { id: 'PastureVipDayGift', key: 'pasture_vipGiftMCActivity_today', policy: 'tomorrow', note: '牧场每日VIP特权礼日标记' },
  { id: 'Farm30YellowGift', key: 'farm_yellow_gift', policy: 'tomorrow', note: '农场黄钻日礼标记' },
  { id: 'PastureYellowGift', key: 'pasture_yellow_gift', policy: 'tomorrow', note: '牧场黄钻日礼标记' },
  { id: 'Farm30MonthSignin', key: 'farm_month_signin_today', policy: 'tomorrow', note: '农场月度签到当日标记' },
  { id: 'PastureMonthSignin', key: 'pasture_month_signin_today', policy: 'tomorrow', note: '牧场月度签到当日标记' },
  { id: 'Farm30ZhouKouLing', key: 'week_command_last_used', policy: 'next_tuesday', note: '周口令成功到下周二00:00，已领到下周二13:00，配对 week_command_used_today' },
  { id: 'PastureQiaoGuanZi', key: 'pasture_qiaoguanzi_today', policy: 'tomorrow', note: '牧场敲罐子含 -102 当日标记' },
  { id: 'PastureQuanEFanLi', key: 'pasture_quanefanli_today', policy: 'tomorrow', note: '牧场全额返利签到含 -112 当日标记' },
  { id: 'Farm30VipGift', key: 'farm_vip_gift_today', policy: 'tomorrow', note: '农场VIP积分礼只读既有日标记' },
] as const;

const BEIJING_OFFSET_SECONDS = 28_800;
const DAY_SECONDS = 86_400;

export function activityJournalSection(qq: string, uid: string): string {
  return `${ACTIVITY_JOURNAL_PREFIX}${JSON.stringify([qq, uid])}`;
}

export function beijingDayStart(nowSeconds: number): number {
  return Math.floor((nowSeconds + BEIJING_OFFSET_SECONDS) / DAY_SECONDS) * DAY_SECONDS - BEIJING_OFFSET_SECONDS;
}

export function beijingHour(nowSeconds: number): number {
  return new Date((nowSeconds + BEIJING_OFFSET_SECONDS) * 1000).getUTCHours();
}

export function beijingWeekday(nowSeconds: number): number {
  return new Date((nowSeconds + BEIJING_OFFSET_SECONDS) * 1000).getUTCDay();
}

/**
 * 计算原生账本到期时间戳（Unix 秒）。
 * 支持 'tomorrow'（次日北京时间00:00）、'now'、'next_tuesday'、'next_thursday'、'forever'。
 * 忽略非法数值型到期参数，避免错误时间戳污染账本。
 */
export function computeActivityExpiry(
  nowSeconds: number,
  until: string | number,
  offsetSeconds = 0,
): number | undefined {
  if (typeof until !== 'string') return undefined;
  const offset = Number.isFinite(offsetSeconds) ? offsetSeconds : 0;
  const date = new Date((nowSeconds + BEIJING_OFFSET_SECONDS) * 1000);
  const dayStart = beijingDayStart(nowSeconds);
  let expires = dayStart + DAY_SECONDS;
  if (until === 'now') {
    expires = nowSeconds;
  } else if (until === 'forever') {
    date.setUTCFullYear(date.getUTCFullYear() + 10);
    expires = Math.floor(date.getTime() / 1000) - BEIJING_OFFSET_SECONDS;
  } else if (until === 'next_tuesday' || until === 'next_thursday') {
    const weekday = until === 'next_tuesday' ? 2 : 4;
    const daysAhead = (weekday - date.getUTCDay() + 7) % 7 || 7;
    expires = dayStart + daysAhead * DAY_SECONDS;
  }
  return expires + offset;
}

export interface ActivityJournalPersistedPayload {
  entries: Array<[string, ActivityClaimEntry]>;
}

export interface ActivityJournalStore {
  load(accountId: number, section: string): ActivityJournalPersistedPayload | undefined;
  save(accountId: number, section: string, payload: ActivityJournalPersistedPayload): void;
}

export interface ManagedActivityJournal extends ActivityClaimJournal {
  dump(): Array<[string, ActivityClaimEntry]>;
  flush(nowSeconds?: number, force?: boolean): boolean;
}

function normalizeEntry(raw: unknown): ActivityClaimEntry | undefined {
  if (!raw || typeof raw !== 'object') return undefined;
  const rec = raw as Record<string, unknown>;
  const expiresAt = Number(rec.expiresAt ?? rec.expires);
  if (!Number.isFinite(expiresAt)) return undefined;
  const state: ClaimRecord = rec.state === 'verify' ? 'verify' : 'claimed';
  if ('meta' in rec) return { state, expiresAt, meta: rec.meta };
  if ('value' in rec) return { state, expiresAt, meta: { value: rec.value } };
  return { state, expiresAt };
}

export function createMemoryActivityJournal(
  clock: () => number,
  initial?: Iterable<[string, ActivityClaimEntry]>,
): ManagedActivityJournal {
  const entries = new Map<string, ActivityClaimEntry>();
  if (initial) {
    for (const [key, raw] of initial) {
      const normalized = normalizeEntry(raw);
      if (typeof key === 'string' && normalized) entries.set(key, normalized);
    }
  }
  return {
    read(key: string): ActivityClaimEntry | undefined {
      const entry = entries.get(key);
      if (!entry) return undefined;
      if (clock() >= entry.expiresAt) return undefined;
      return entry;
    },
    write(key: string, state: ClaimRecord, expiresAt: number, meta?: unknown): void {
      if (!Number.isFinite(expiresAt)) return;
      entries.set(key, meta === undefined ? { state, expiresAt } : { state, expiresAt, meta });
    },
    clear(key: string): void {
      entries.delete(key);
    },
    dump(): Array<[string, ActivityClaimEntry]> {
      return Array.from(entries.entries());
    },
    flush(): boolean {
      return false;
    },
  };
}

export function createPersistentActivityJournal(
  accountId: number,
  qq: string,
  uid: string,
  clock: () => number,
  store: ActivityJournalStore,
  options: { debounceSeconds?: number } = {},
): ManagedActivityJournal {
  const section = activityJournalSection(qq, uid);
  const debounceSeconds = Math.max(0, options.debounceSeconds ?? 0);
  const entries = new Map<string, ActivityClaimEntry>();
  const saved = store.load(accountId, section);
  if (Array.isArray(saved?.entries)) {
    for (const row of saved.entries) {
      if (!Array.isArray(row) || typeof row[0] !== 'string') continue;
      const normalized = normalizeEntry(row[1]);
      if (normalized) entries.set(row[0], normalized);
    }
  }
  let dirtySince: number | undefined;

  const persistNow = () => {
    const now = clock();
    const live: Array<[string, ActivityClaimEntry]> = [];
    for (const [k, v] of entries) {
      if (now < v.expiresAt) live.push([k, v]);
    }
    store.save(accountId, section, { entries: live });
    dirtySince = undefined;
  };

  const markDirty = () => {
    const now = clock();
    if (debounceSeconds === 0) {
      persistNow();
    } else {
      dirtySince ??= now;
    }
  };

  return {
    read(key: string): ActivityClaimEntry | undefined {
      const entry = entries.get(key);
      if (!entry) return undefined;
      if (clock() >= entry.expiresAt) return undefined;
      return entry;
    },
    write(key: string, state: ClaimRecord, expiresAt: number, meta?: unknown): void {
      if (!Number.isFinite(expiresAt)) return;
      entries.set(key, meta === undefined ? { state, expiresAt } : { state, expiresAt, meta });
      markDirty();
    },
    clear(key: string): void {
      if (!entries.delete(key)) return;
      markDirty();
    },
    dump(): Array<[string, ActivityClaimEntry]> {
      return Array.from(entries.entries());
    },
    flush(nowSeconds = clock(), force = false): boolean {
      if (dirtySince === undefined) return false;
      if (!force && nowSeconds <= dirtySince + debounceSeconds) return false;
      persistNow();
      return true;
    },
  };
}

export interface ActivityCacheView {
  get(key: string): unknown;
  set(key: string, value: unknown, until: string | number, offset?: number): void;
  clear(key: string): void;
}

export function journalCacheView(journal: ActivityClaimJournal, clock: () => number): ActivityCacheView {
  return {
    get(key: string): unknown {
      const entry = journal.read(key);
      if (!entry || clock() >= entry.expiresAt) return undefined;
      if (entry.meta && typeof entry.meta === 'object' && 'value' in (entry.meta as Record<string, unknown>)) {
        return (entry.meta as { value: unknown }).value;
      }
      return entry.state === 'claimed' ? 1 : undefined;
    },
    set(key: string, value: unknown, until: string | number, offset = 0): void {
      const expiresAt = computeActivityExpiry(clock(), until, offset);
      if (expiresAt === undefined) return;
      journal.write(key, 'claimed', expiresAt, { value });
    },
    clear(key: string): void {
      journal.clear(key);
    },
  };
}

const claimsToJournal = new WeakMap<SharedActivityClaims, ActivityClaimJournal>();

export function journalForClaims(claims: SharedActivityClaims | undefined): ActivityClaimJournal | undefined {
  return claims ? claimsToJournal.get(claims) : undefined;
}

/**
 * 跨模块共享活动防重执行器（INV-1）。
 * 使用 nativeLocks.withAccountKeyedLock 对同 (accountId, rewardKey) 串行化
 * read → verify → claim → write 全链路，防并发双发；
 * 写超时或未知回包写入 verify 态并中止同轮重试，等待下轮回读确认。
 */
export function createActivityClaims(ctx: NativeWorkContext, journal: ActivityClaimJournal): SharedActivityClaims {
  const claims: SharedActivityClaims = {
    execute(
      rewardKey: string,
      read: () => Promise<ClaimState>,
      claim: () => Promise<NativeWorkResult>,
    ): Promise<NativeWorkResult> {
      const lockKey = JSON.stringify([ctx.accountId, ctx.uid, rewardKey]);
      return withAccountKeyedLock('activityClaims', lockKey, async () => {
        if (!ctx.active()) {
          return { ok: false, actions: 0, summary: '账号工作状态已变更，跳过活动领取' };
        }
        const now = ctx.nowSeconds();
        const expiresAt = computeActivityExpiry(now, 'tomorrow') ?? now + DAY_SECONDS;
        const existing = journal.read(rewardKey);
        const validExisting = existing && now < existing.expiresAt ? existing : undefined;

        if (validExisting?.state === 'claimed') {
          return { ok: true, actions: 0, summary: '今日已领取（账本防重跳过）' };
        }

        if (validExisting?.state === 'verify') {
          let verified: ClaimState;
          try {
            verified = await read();
          } catch {
            verified = 'unknown';
          }
          if (verified === 'claimed') {
            journal.write(rewardKey, 'claimed', expiresAt, { reconciled: true });
            return { ok: true, actions: 0, summary: '回读确认上次写入已领取' };
          }
          if (verified === 'unknown') {
            journal.write(rewardKey, 'verify', expiresAt, { reconciled: false });
            return { ok: false, actions: 0, summary: '上次写入待回读确认，本轮中止重试' };
          }
          journal.clear(rewardKey);
        } else {
          let state: ClaimState;
          try {
            state = await read();
          } catch {
            return { ok: false, actions: 0, summary: '读取活动状态失败' };
          }
          if (state === 'claimed') {
            journal.write(rewardKey, 'claimed', expiresAt);
            return { ok: true, actions: 0, summary: '活动状态已领取' };
          }
          if (state === 'unknown') {
            return { ok: false, actions: 0, summary: '活动状态未知，跳过写入' };
          }
        }

        if (!ctx.active()) {
          return { ok: false, actions: 0, summary: '账号工作状态已变更，中止写入' };
        }

        try {
          const result = await claim();
          const endNow = ctx.nowSeconds();
          const endExpiresAt = computeActivityExpiry(endNow, 'tomorrow') ?? endNow + DAY_SECONDS;
          if (result.authExpired) {
            ctx.onAuthExpired(result.summary || '登录态失效');
            return result;
          }
          if (result.ok && result.actions > 0) {
            journal.write(rewardKey, 'claimed', endExpiresAt);
          } else if (!result.ok) {
            journal.write(rewardKey, 'verify', endExpiresAt, { reason: result.summary || 'unconfirmed' });
          }
          return result;
        } catch (err) {
          const endNow = ctx.nowSeconds();
          const endExpiresAt = computeActivityExpiry(endNow, 'tomorrow') ?? endNow + DAY_SECONDS;
          const message = err instanceof Error ? err.message : String(err);
          journal.write(rewardKey, 'verify', endExpiresAt, { reason: message || 'timeout' });
          return { ok: false, actions: 0, summary: `写入超时或回包未知(${message})，已记录待回读校验` };
        }
      });
    },
  };
  claimsToJournal.set(claims, journal);
  return claims;
}
