import { SaxesParser } from 'saxes';
import { experienceInteger as integer } from '../experience.js';
function responseFields(reply) {
    if (!reply.ok || !reply.data || typeof reply.data !== 'object' || Array.isArray(reply.data))
        return;
    return reply.data;
}
function confirmed(reply, field, success) {
    const data = responseFields(reply);
    if (!data)
        return;
    const value = data[field];
    if (integer(value) === success || (success === 1 && value === true))
        return data;
}
// 0x7096f6 / 0x6ba4a0 share these inclusive ranges and default case.
function monthReward(days) {
    const count = integer(days) ?? 0;
    const tier = [3, 6, 11, 17, 24].findIndex((lastDay) => count <= lastDay);
    return count < 2 || tier === -1 ? 6 : tier + 1;
}
export async function runMonthlySignin(context, domain) {
    const { cgi, check, note } = context;
    const farm = domain === 'farm';
    const label = farm ? '农场' : '牧场';
    const drawn = new Set();
    const draw = async (data) => {
        if ((integer(data.can_draw) ?? 0) <= 0)
            return true;
        const id = monthReward(data.month_days);
        if (drawn.has(id))
            return true;
        drawn.add(id);
        const reward = await (farm ? cgi.callNCOnce('SignDraw', { id }) : cgi.callMCOnce('SignDrawMC', { id }));
        if (!check(reward))
            return false;
        if (confirmed(reward, 'code', 1))
            note(`${label}月签领奖`, `第 ${id} 档`);
        return true;
    };
    const reply = await (farm ? cgi.callNC('SignHome') : cgi.callMC('SignHomeMC'));
    if (!check(reply))
        return false;
    const home = confirmed(reply, 'code', 1);
    if (!home)
        return true;
    if (integer(home.today_signin) === 0) {
        const signin = await (farm ? cgi.callNCOnce('SignDay', {}) : cgi.callMCOnce('SignDayMC', {}));
        if (!check(signin))
            return false;
        const current = confirmed(signin, 'code', 1);
        if (current) {
            note(`${label}每日签到`, `本月累计 ${integer(current.month_days) ?? 0} 天`);
            if (!await draw(current))
                return false;
        }
    }
    return draw(home);
}
/** Return gift at 0x766901 / 0x73278d. */
export async function claimFarmReturnGift(context) {
    const { cgi, check, note } = context;
    const reply = await cgi.callNC('BeforeSign', { v: 1 });
    if (!check(reply))
        return false;
    const welcome = confirmed(reply, 'code', 1);
    if (welcome && (integer(welcome.timespan) ?? 0) > 0) {
        const gift = await cgi.callNCOnce('NCComeBack', {});
        if (!check(gift))
            return false;
        if (confirmed(gift, 'ecode', 0))
            note('领取农场回归礼包', `离线 ${integer(welcome.timespan)} 天`);
    }
    return true;
}
/** 0x6a772a reads the XML sent in singin_data. The first gift and item describe each reward ID. */
function readClassicSigninRewards(xml) {
    if (typeof xml !== 'string' || !xml.trim())
        return;
    const rewards = new Map();
    const parser = new SaxesParser();
    let depth = 0;
    let reward;
    parser.on('opentag', ({ name, attributes }) => {
        depth++;
        if (depth === 2) {
            const id = integer(attributes.id?.trim());
            reward = id !== undefined && id > 0 && id <= 0x7fffffff ? { id, foundGift: false, inGift: false, foundItem: false } : undefined;
        }
        else if (reward && depth === 3 && name === 'gift' && !reward.foundGift) {
            reward.foundGift = true;
            reward.inGift = true;
        }
        else if (reward?.inGift && depth === 4 && name === 'item' && !reward.foundItem) {
            reward.foundItem = true;
            const label = attributes.name?.trim();
            const count = integer(attributes.num?.trim());
            if (label && count !== undefined && count >= 0 && !rewards.has(reward.id))
                rewards.set(reward.id, `${label}×${count}`);
        }
    });
    parser.on('closetag', () => {
        if (depth === 3 && reward)
            reward.inGift = false;
        depth--;
    });
    try {
        parser.write(xml).close();
        return rewards;
    }
    catch {
        return;
    }
}
/** 0x6a7644 uses flag 1 for the optional consecutive bonus and flag 2 for daily draws. */
async function ranchClassicSignin({ cgi, check, note }, rewards) {
    const home = await cgi.callMC('MCBeforeSign', { v: 1 });
    if (!check(home))
        return false;
    const catalog = readClassicSigninRewards(responseFields(home)?.singin_data);
    for (const [id, label] of catalog ?? []) {
        if (!rewards.has(id))
            rewards.set(id, label);
    }
    const data = confirmed(home, 'code', 1);
    const days = integer(data?.days);
    const streak = days !== undefined && days >= 0 ? `连续 ${days} 天` : undefined;
    const rewardName = (reply) => rewards.get(integer(reply.id) ?? 0);
    if (days !== undefined && days > 0 && (integer(data?.bonus) ?? 0) > 0) {
        const bonus = await cgi.callMCOnce('MCSign', { flag: 1, days, v: 1 });
        if (!check(bonus))
            return false;
        const granted = confirmed(bonus, 'code', 1);
        if (granted)
            note('领取牧场连续签到奖励', [streak, rewardName(granted)].filter(Boolean).join('，'));
    }
    let remaining = Infinity;
    while (remaining > 0) {
        const reply = await cgi.callMCOnce('MCSign', { flag: 2, pid: 0, yellow: 1, v: 1 });
        if (!check(reply))
            return false;
        const state = responseFields(reply);
        const code = typeof state?.code === 'boolean' ? Number(state.code) : integer(state?.code);
        if (state && code === 1) {
            const detail = [rewardName(state), streak].filter(Boolean).join('，');
            note(remaining === Infinity ? '领取牧场旧版签到奖励' : '领取牧场黄钻签到奖励', detail || undefined);
        }
        else if (remaining === Infinity || (code ?? -1) < 0)
            break;
        // After the first daily claim, 0x6a7c71 rejoins the canNum check even on a rejected draw.
        const count = integer(state?.canNum) ?? 0;
        if (count >= remaining)
            break;
        remaining = count;
    }
    return true;
}
export async function runRanchSignin(context, closed, classicRewards = new Map()) {
    const { cgi, check, note } = context;
    const isClosed = typeof closed === 'function' ? closed : () => closed;
    if (!isClosed() && !await ranchClassicSignin(context, classicRewards))
        return false;
    if (!isClosed() && !await runMonthlySignin(context, 'ranch'))
        return false;
    // 0x6bc744 is independent of MCLoginSign. The home state does not gate the hit.
    if (!check(await cgi.callMC('MCHitCanHome')))
        return false;
    const hit = await cgi.callMCOnce('MCHitCan', { type: 1 });
    if (!check(hit))
        return false;
    const data = confirmed(hit, 'ecode', 0);
    if (data) {
        const rewards = Array.isArray(data.pkg) ? data.pkg.flatMap((item) => {
            const name = item?.name;
            const amount = integer(item?.num);
            return typeof name === 'string' && name && amount !== undefined ? [`${name}×${amount}`] : [];
        }) : [];
        note('牧场敲罐子', rewards.length ? rewards.join('、') : undefined);
    }
    return true;
}
