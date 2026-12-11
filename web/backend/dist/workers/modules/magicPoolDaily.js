import { isRetryableError } from '../../qq/cgi.js';
import { desktopEcode, experienceDay, experienceInteger as integer, experienceReply } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64 } from './ranchInventoryFields.js';
function interrupted(reply) {
    return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
}
async function claimRewards(ctx, claims) {
    let claimed = false;
    for (const { action, params, label } of claims) {
        if (!ctx.active())
            break;
        const reply = await ctx.cgi.callNCOnce(action, params);
        if (interrupted(reply) || isRetryableError(reply.data) || desktopEcode(reply) === undefined) {
            return { claimed, unresolved: true, stopped: reply };
        }
        if (desktopEcode(reply) !== '0')
            continue;
        const result = experienceReply(reply);
        if (!result)
            return { claimed, unresolved: true, stopped: reply };
        claimed = true;
        if (!ctx.active())
            break;
        const pickup = action === 'NCMPPickUp';
        const prefix = pickup ? '魔法池拾取奖励 ' : action === 'NCMPVIPDayGift' ? '领取魔法池贵族每日礼包：' : '魔法池每日任务领取奖励：';
        const gifts = Array.isArray(result.pkg) ? result.pkg.map(row => {
            const count = pickup ? integer(row?.num) ?? 0 : row?.num ?? '';
            return `${row?.name ?? ''}×${count} `;
        }).join('') : '';
        ctx.onReward(label, prefix + gifts);
    }
    return { claimed };
}
function missionCount(value) {
    if (value === null || typeof value === 'boolean')
        return Number(value);
    return integer(value);
}
function* missionClaims(home) {
    const completed = home.mission_complete_times_list;
    const received = home.mission_ex_times_list;
    if (Array.isArray(completed) && Array.isArray(received)) {
        for (let index = 0; index < completed.length; index++) {
            const count = missionCount(completed[index]);
            const claimed = missionCount(received[index]);
            if (count === undefined || claimed === undefined || claimed < 0)
                continue;
            for (let next = claimed + 1; next <= count; next++) {
                const id = index * 10 + next;
                if (!Number.isSafeInteger(id))
                    break;
                yield { action: 'NCMPMissionGift', params: { id }, label: `魔法池任务奖励 #${id}` };
            }
        }
    }
    const score = ranchInventoryInt64(home.score);
    const boxes = ranchInventoryInt32(home.score_ex_flag);
    for (const id of [1, 2, 3]) {
        // 0x745dda takes the signed remainder before dividing by the tier's place value.
        const place = 10 ** (id - 1);
        const digit = Math.floor((boxes % (10 * place)) / place);
        if (score >= BigInt(id * 4) && digit <= 0) {
            yield { action: 'NCMPMissionBox', params: { id }, label: `魔法池积分宝箱 #${id}` };
        }
    }
}
/** 0x745644 awards the completed-but-unclaimed entries, then the three score tiers. */
export async function claimDesktopMagicMissions(ctx) {
    if (!ctx.active())
        return { claimed: false };
    const page = await ctx.cgi.callNC('NCMPMissionHome', {});
    if (interrupted(page))
        return { claimed: false, stopped: page };
    const data = experienceReply(page);
    return data && desktopEcode(page) === '0' ? claimRewards(ctx, missionClaims(data)) : { claimed: false };
}
/** 0x72b844 reads victory history first and the remaining daily tools second. */
export async function claimDesktopMagicHistory(ctx, now) {
    if (!ctx.active())
        return { claimed: false };
    const page = await ctx.cgi.callNC('NCMPHistory', {});
    if (interrupted(page))
        return { claimed: false, stopped: page };
    const data = experienceReply(page);
    if (!data || desktopEcode(page) !== '0')
        return { claimed: false };
    return claimRewards(ctx, historyClaims(data, now));
}
function* historyClaims(data, now) {
    const history = Array.isArray(data.history) ? data.history : [];
    const days = Array.isArray(data.mDay) ? data.mDay : [];
    for (const entry of history) {
        const key = integer(entry?.stamp);
        if (key !== undefined && key > 0 && integer(entry?.limit ?? 0) === 0 && integer(entry?.isVictory) === 1) {
            yield { action: 'NCMPPickUp', params: { key, ty: 2 }, label: '魔法池拾取奖励' };
        }
    }
    for (const entry of days) {
        const key = integer(entry?.stamp);
        if (key === undefined || key <= 0 || key > 0xffffffff || (integer(entry?.leftTool) ?? 0) <= 0)
            continue;
        const seconds = now();
        const beforeEvening = new Date((seconds + 28_800) * 1000).getUTCHours() < 20;
        if (beforeEvening && experienceDay(key) === experienceDay(seconds))
            continue;
        yield { action: 'NCMPPickUp', params: { key, ty: 1 }, label: '魔法池拾取奖励' };
    }
}
/** 0x72d4e0 is called by the farm login and daily reset paths. */
export async function claimDesktopMagicVip(ctx) {
    if (!ctx.active())
        return { claimed: false };
    const page = await ctx.cgi.callNC('NCMPVIPHome', {});
    if (interrupted(page))
        return { claimed: false, stopped: page };
    const data = experienceReply(page);
    if (!data || desktopEcode(page) !== '0' || integer(data.drawday ?? 0) !== 0)
        return { claimed: false };
    return claimRewards(ctx, [{ action: 'NCMPVIPDayGift', params: {}, label: '魔法池会员日礼' }]);
}
