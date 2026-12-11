import { isRetryableError } from '../../qq/cgi.js';
import type { MagicPoolGoldGift } from '../../qq/gamedata.js';
import { experienceDay, experienceInteger as integer, experienceReply } from '../experience.js';
import type { NativeModuleContext } from '../nativeSubsystems.js';
import type { MagicPoolLResult } from './magicPoolL.js';

export interface MagicGoldRound extends MagicPoolLResult {
  nextAt: number;
  inactive?: boolean;
  cooldown?: boolean;
}

const claimedDayByQq = new Map<string, string>();
const runningAccounts = new Set<string>();

function magicGoldClaimKey(qq: string, uid = ''): string {
  return `${qq}::${uid}`;
}

export function hasMagicGoldDailyClaim(qq: string, nowSec: number, uid = ''): boolean {
  return Boolean(qq) && claimedDayByQq.get(magicGoldClaimKey(qq, uid)) === experienceDay(nowSec);
}

export function recordMagicGoldDailyClaim(qq: string, nowSec: number, uid = ''): void {
  if (qq) claimedDayByQq.set(magicGoldClaimKey(qq, uid), experienceDay(nowSec));
}

/** 魔法池 L 的精金商店与互动活动守卫进阶一共用每日气韵领取动作。 */
export async function runMagicGoldActivity(ctx: NativeModuleContext, mode: 'plugin' | 'daily' = 'plugin'): Promise<MagicGoldRound> {
  const now = ctx.farmNowSeconds ?? (() => Math.floor(Date.now() / 1000));
  const period = ctx.magicPoolRewards?.gold;
  const started = now();
  const interval = Math.min(9999, Math.max(1, integer(ctx.farm.mpGoldMinutes) ?? 60)) * 60;
  const day = experienceDay(started);
  const finalDay = Boolean(period && day === experienceDay(period.end));
  const evening = Math.floor((started + 28_800) / 86_400) * 86_400 - 28_800 + 20 * 3600;
  const finalExchange = () => finalDay && now() >= evening;
  let actions = 0;
  let authExpired = false;
  let cooldown = false;
  let unresolved = false;
  const messages: string[] = [];
  const outcome = (summary: string, inactive = false) => ({
    actions, authExpired, cooldown, unresolved, inactive,
    summary: messages.length ? [...messages, ...(unresolved ? ['有操作结果待确认'] : [])].join(' / ') : summary,
    nextAt: finalDay && now() < evening ? Math.min(now() + interval, evening) : now() + interval,
  });
  if (mode === 'plugin' && (!ctx.farm.mpAutoDailyModules || !ctx.farm.mpGoldEnable)) return outcome('精金活动未启用');
  if (!period || started < period.start || started > period.end) return outcome('精金活动未在开放时段', true);
  if (!ctx.qq || runningAccounts.has(ctx.qq)) return outcome('精金活动已有本账号轮次在执行');

  const active = () => !authExpired && !cooldown && !unresolved && now() <= period.end && (ctx.magicRewardsActive?.() ?? true);
  const request = async (path: 'query' | 'exchange', fields: Record<string, number>, label?: string) => {
    if (!active()) return;
    const reply = await ctx.cgi.callShark('nc', path, fields);
    authExpired ||= Boolean(reply.authExpired);
    cooldown ||= Boolean(reply.banUntil || reply.freqCooldownUntil);
    if (!active()) return;
    const raw = reply.data as Record<string, unknown> | null;
    const code = integer(raw?.ecode);
    if (fields.act === 2101010 && (code === -10 || (typeof raw?.direction === 'string' && raw.direction.includes('领取过了')))) {
      claimedDayByQq.set(magicGoldClaimKey(ctx.qq, ctx.uId ?? ''), day);
    }
    const confirmed = experienceReply(reply);
    if (code === undefined || isRetryableError(raw) || (code === 0 && !confirmed)) {
      if (label) unresolved = true;
      return;
    }
    if (code !== 0 || !confirmed) return;
    if (label) {
      actions++;
      messages.push(label);
      const contents = Array.isArray(confirmed.pkg) ? confirmed.pkg.flatMap((item) => {
        const amount = integer(item?.num);
        return typeof item?.name === 'string' && amount && amount > 0 ? [item.name + '×' + amount] : [];
      }) : [];
      ctx.log('farm', contents.length ? `${label}：${contents.join('、')}` : label);
    }
    return confirmed;
  };

  const redeem = async (home: Record<string, unknown>, gifts: readonly MagicPoolGoldGift[], selected: readonly string[],
    act: 2101008 | 2101009, walletKey: 'vt10009' | 'vt2881', countKey: 'qiyunlibao' | 'gaojilibao') => {
    const vip = ctx.magicGoldVip?.(started) ?? false;
    let balance = integer(home[walletKey]) ?? 0;
    if (!Array.isArray(home[countKey])) return;
    const counts: unknown[] = home[countKey].slice();
    for (const id of selected) {
      const gift = gifts.find((gift) => String(gift.id) === id);
      if (!gift) continue;
      if (!active() || balance <= 0) return;
      const index = gift.id - 1;
      let used = integer(counts[index]) ?? 0;
      const limit = vip ? gift.vipLimit : gift.standardLimit;
      if (used >= limit) continue;
      if (act === 2101008 && !finalExchange() && balance < gift.price) return;
      while (active() && used < limit && balance >= gift.price) {
        const exchanged = await request('exchange', { act, id: gift.id }, `${act === 2101008 ? '气韵' : '精金'}兑换 ${gift.name}`);
        if (!exchanged) break;
        const remaining = balance - gift.price;
        balance = Math.min(remaining, integer(exchanged[walletKey]) ?? remaining);
        const nextCounts = exchanged[countKey];
        if (Array.isArray(nextCounts)) Object.assign(counts, nextCounts);
        used = Math.max(used + 1, integer(counts[index]) ?? 0);
        counts[index] = used;
      }
    }
  };

  runningAccounts.add(ctx.qq);
  try {
    const home = await request('query', { act: 2101001 });
    if (!home) return outcome('精金活动首页未确认');
    if ((mode === 'daily' || ctx.farm.mpGoldDailyGift) && claimedDayByQq.get(magicGoldClaimKey(ctx.qq, ctx.uId ?? '')) !== day) {
      const gift = await request('exchange', { act: 2101010 }, '领取精金活动每日气韵');
      if (gift) {
        claimedDayByQq.set(magicGoldClaimKey(ctx.qq, ctx.uId ?? ''), day);
        if (gift.vt10009 !== undefined) home.vt10009 = gift.vt10009;
      }
    }
    if (mode === 'plugin') {
      await redeem(home, period.aura, ctx.farm.mpGoldAuraItems ?? [], 2101008, 'vt10009', 'qiyunlibao');
      if (finalExchange()) await redeem(home, period.bullion, ctx.farm.mpGoldBullionItems ?? [], 2101009, 'vt2881', 'gaojilibao');
    }
    return outcome(unresolved ? '精金活动结果待确认' : '本轮没有可处理的精金奖励');
  } finally {
    runningAccounts.delete(ctx.qq);
  }
}
