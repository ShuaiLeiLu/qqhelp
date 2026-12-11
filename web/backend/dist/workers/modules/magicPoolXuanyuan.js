import { isRetryableError } from '../../qq/cgi.js';
import { experienceInteger as integer, experienceReply } from '../experience.js';
const dailyTiers = [[3, 15], [2, 10], [1, 5]];
const weeklyTiers = [[5, 1600], [4, 1400], [3, 1200], [2, 800], [1, 500]];
/** 0x755684 claims the previous ranking, daily harvest tiers, and weekly score tiers in order. */
export async function claimDesktopXuanyuan(ctx) {
    if (!ctx.active())
        return {};
    const home = await ctx.cgi.callNC('NCMPXYHome', {});
    if (home.authExpired || home.banUntil || home.freqCooldownUntil)
        return { stopped: home };
    const data = experienceReply(home);
    if (!data || (data.ecode !== 0 && data.ecode !== '0') || isRetryableError(data))
        return {};
    // The original integer getter returns zero for an absent field. These three counters store its low dword.
    const rank = integer(data.rankaward) ?? 0;
    const day = (integer(data.daycount) ?? 0) | 0;
    const outcome = { daycount: day };
    const dailyClaims = (integer(data.dayaward) ?? 0) | 0;
    const score = (integer(data.weekscore) ?? 0) | 0;
    const claims = [
        ...(rank === 0 ? [{ action: 'NCMPXYGetDailyLastGift', id: 0, label: '玄元上期排行奖励' }] : []),
        ...dailyTiers.flatMap(([id, minimum]) => day >= minimum
            && Math.floor((dailyClaims % 10 ** id) / 10 ** (id - 1)) <= 0
            ? [{ action: 'NCMPXYGetDailyGift', id, label: '玄元每日次数奖励' }] : []),
        ...weeklyTiers.flatMap(([id, minimum]) => score >= minimum
            ? [{ action: 'NCMPXYGetWeeklyGift', id, label: '玄元每周积分奖励' }] : []),
    ];
    for (const { action, id, label } of claims) {
        if (!ctx.active())
            return outcome;
        const reply = await ctx.cgi.callNCOnce(action, { id });
        const code = integer(reply.data?.ecode);
        if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil || isRetryableError(reply.data) || code === undefined) {
            return { ...outcome, stopped: reply };
        }
        const reward = experienceReply(reply);
        if (!reward || code !== 0 || !ctx.active())
            continue;
        const gifts = Array.isArray(reward.pkg) ? reward.pkg.flatMap((item) => {
            const name = typeof item?.name === 'string' ? item.name : '';
            const count = integer(item?.num);
            return name && count !== undefined && count > 0 ? [`${name}×${count}`] : [];
        }).join('、') : '';
        ctx.onClaim(label, id, gifts);
    }
    return outcome;
}
