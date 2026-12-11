import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import { experienceReply } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchOptionalInt64, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

const dailyTiers = [[3, 15], [2, 10], [1, 5]] as const;
const weeklyTiers = [[5, 1600], [4, 1400], [3, 1200], [2, 800], [1, 500]] as const;

interface XuanyuanContext {
  cgi: Pick<CgiClient, 'callNC' | 'callNCOnce'>;
  active: () => boolean;
  onDaycount?: (count: number) => void;
  onClaim: (label: string, id: number, gifts: string) => void;
}

interface XuanyuanHomeResult {
  daycount?: number;
  stopped?: CgiReply;
}

type XuanyuanGiftAction = 'NCMPXYGetDailyLastGift' | 'NCMPXYGetDailyGift' | 'NCMPXYGetWeeklyGift';

/** 0x755684 claims the previous ranking, daily harvest tiers, and weekly score tiers in order. */
export async function claimDesktopXuanyuan(ctx: XuanyuanContext): Promise<XuanyuanHomeResult> {
  if (!ctx.active()) return {};
  const home = await ctx.cgi.callNC('NCMPXYHome', {});
  if (home.authExpired || home.banUntil || home.freqCooldownUntil) return { stopped: home };
  const data = experienceReply(home);
  if (!data || !ranchTextIsZero(data.ecode) || isRetryableError(data)) return {};

  // The original integer getter returns zero for an absent field. These three counters store its low dword.
  const rank = ranchInventoryInt64(data.rankaward);
  const day = ranchInventoryInt32(data.daycount);
  const outcome: XuanyuanHomeResult = { daycount: day };
  const dailyClaims = ranchInventoryInt32(data.dayaward);
  const score = ranchInventoryInt32(data.weekscore);
  const claim = async (action: XuanyuanGiftAction, id: number, label: string): Promise<CgiReply | undefined> => {
    const reply = await ctx.cgi.callNCOnce(action, { id });
    const code = (reply.data as Record<string, unknown> | null)?.ecode;
    if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil || isRetryableError(reply.data) || ranchOptionalInt64(code) === undefined) {
      return reply;
    }
    const reward = experienceReply(reply);
    if (!reward || !ranchTextIsZero(code) || !ctx.active()) return;
    const gifts = Array.isArray(reward.pkg) ? reward.pkg.flatMap((item) => {
      const name = ranchRosterName(item?.name);
      return name ? [`${name}×${ranchRosterName(item?.num)}`] : [];
    }).join('、') : '';
    ctx.onClaim(label, id, gifts);
  };

  // 0x75575f checks the previous ranking before 0x755771 stores the daily quota.
  try {
    if (rank === 0n && ctx.active()) {
      const stopped = await claim('NCMPXYGetDailyLastGift', 0, '玄元上期排行奖励');
      if (stopped) return { ...outcome, stopped };
    }
  } finally {
    ctx.onDaycount?.(day);
  }

  const claims = [
    ...dailyTiers.flatMap(([id, minimum]) => day >= minimum
      && Math.floor((dailyClaims % 10 ** id) / 10 ** (id - 1)) <= 0
      ? [{ action: 'NCMPXYGetDailyGift' as const, id, label: '玄元每日次数奖励' }] : []),
    ...weeklyTiers.flatMap(([id, minimum]) => score >= minimum
      ? [{ action: 'NCMPXYGetWeeklyGift' as const, id, label: '玄元每周积分奖励' }] : []),
  ];
  for (const { action, id, label } of claims) {
    if (!ctx.active()) return outcome;
    const stopped = await claim(action, id, label);
    if (stopped) return { ...outcome, stopped };
  }
  return outcome;
}
