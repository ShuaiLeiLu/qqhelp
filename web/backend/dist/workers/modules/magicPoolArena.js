import { isRetryableError } from '../../qq/cgi.js';
import { desktopEcode as ecode, experienceInteger as integer, experienceReply } from '../experience.js';
import { readMagicRows, shownMagicGuards } from './guardWash.js';
import { magicPoolCrystalOffers } from './magicPoolCrystalShop.js';
function slots(value) {
    if (!Array.isArray(value))
        return;
    const ids = value.map(integer);
    if (ids.some(id => id === undefined || id < 0))
        return;
    return ids;
}
function interrupted(reply) {
    return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil || isRetryableError(reply.data));
}
function receiptText(value) {
    return typeof value === 'string' || typeof value === 'number' ? String(value) : '';
}
function rewardItems(value) {
    return Array.isArray(value) ? value.map(row => `${receiptText(row?.name)}×${receiptText(row?.num)} `).join('') : '';
}
function gameDate(seconds) {
    const stamp = integer(seconds);
    if (stamp === undefined || stamp < 0)
        return;
    const date = new Date(stamp * 1000 + 28_800_000);
    return Number.isFinite(date.getTime()) ? date : undefined;
}
/** 0x72d6d0 reads the classic arena once for a working magic-pool homepage. */
export async function runDesktopMagicArena(ctx) {
    if (!ctx.active())
        return;
    const homeReply = await ctx.cgi.callNC('NCMPPKHome', {});
    if (interrupted(homeReply))
        return homeReply;
    const home = experienceReply(homeReply);
    if (!home || ecode(homeReply) !== '0' || !ctx.active())
        return;
    let status = {
        crystals: integer(home.vt853),
        challenges: integer(home.dayLeftPkNums),
        refreshes: integer(home.dayLeftRefreshNums),
    };
    ctx.onStatus(status);
    const updateStatus = (changes) => {
        status = { ...status, ...changes };
        ctx.onStatus(status);
    };
    const stopped = await runArenaActivities({ ...ctx, onStatus: updateStatus }, home, status);
    if (stopped || !ctx.active() || (status.crystals ?? 0) < 100)
        return stopped;
    return runCrystalShop({ ...ctx, onStatus: updateStatus });
}
async function runArenaActivities(ctx, home, { challenges, refreshes }) {
    const date = gameDate(ctx.now());
    if (!date)
        return;
    const daily = gameDate(home.dayGiftStamp);
    const monthly = gameDate(home.monthGiftStamp);
    if (daily && daily.toISOString().slice(0, 10) !== date.toISOString().slice(0, 10)) {
        for (const [eligible, action, label] of [
            [challenges !== undefined && challenges <= 0, 'NCMPPKDayGift', '魔法竞技场每日奖励'],
            [monthly !== undefined && monthly.getUTCMonth() !== date.getUTCMonth(),
                'NCMPPKMonthGift', '魔法竞技场上月奖励'],
        ]) {
            if (!eligible || !ctx.active())
                continue;
            const reply = await ctx.cgi.callNCOnce(action, {});
            if (interrupted(reply) || ecode(reply) === undefined)
                return reply;
            const result = experienceReply(reply);
            if (result && ecode(reply) === '0' && ctx.active())
                ctx.onAction(`${label}：${rewardItems(result.pkg)}`);
        }
    }
    // 0x72d69c uses Delphi's Monday-based DayOfTheWeek, where 4 is Thursday.
    if ((date.getUTCDay() === 4 && date.getUTCHours() < 12) || !ctx.active())
        return;
    const arenaRoster = slots(home.show);
    if (!arenaRoster)
        return;
    const poolRoster = slots(ctx.pool.show);
    const team = slots(ctx.pool.teamshow);
    if (arenaRoster.includes(0) && poolRoster?.some(id => id > 0) && team) {
        const guards = await ctx.cgi.callNC('NCMPHero', {});
        if (interrupted(guards))
            return guards;
        const rows = ecode(guards) === '0' ? readMagicRows(experienceReply(guards), 'hero') : null;
        const occupied = new Set([...arenaRoster, ...team]);
        const candidates = shownMagicGuards(rows ?? [], poolRoster).flatMap(row => {
            const id = integer(row.heroIndex);
            const attack = integer(row.attack);
            return attack !== undefined && attack > 0 ? [{ id, attack, heroId: integer(row.heroId) }] : [];
        }).sort((a, b) => b.attack - a.attack);
        for (const index of arenaRoster) {
            if (index !== 0)
                continue;
            const guard = candidates.find(candidate => !occupied.has(candidate.id));
            if (!guard || !ctx.active())
                break;
            const reply = await ctx.cgi.callNCOnce('NCMPPKPutOnHeros', { index: guard.id, cmd: 'up' });
            if (interrupted(reply) || ecode(reply) === undefined)
                return reply;
            if (ecode(reply) !== '0')
                continue;
            if (!experienceReply(reply))
                return reply;
            occupied.add(guard.id);
            if (ctx.active())
                ctx.onAction(`魔法竞技场上阵：${guard.heroId === undefined ? '' : ctx.heroName(guard.heroId)}`);
        }
    }
    const opponent = integer(home.finduin);
    if (!ctx.active() || !ctx.autoMatch || challenges === undefined || challenges <= 0 || opponent === undefined || opponent < 0)
        return;
    let remainingRefreshes = refreshes;
    // 0x72e80c requests id=2 only after a definite id=1 rejection and with free refreshes remaining.
    const match = async () => {
        for (const id of [1, 2]) {
            if (!ctx.active() || (id === 2 && (remainingRefreshes ?? 0) <= 0))
                break;
            const reply = await ctx.cgi.callNCOnce('NCMPPKMatchPK', { id });
            if (interrupted(reply) || ecode(reply) === undefined)
                return { found: false, stopped: reply };
            if (ecode(reply) !== '0')
                continue;
            const result = experienceReply(reply);
            if (!result || !ctx.active())
                return { found: false, stopped: reply };
            if (id === 2 && remainingRefreshes !== undefined) {
                remainingRefreshes--;
                ctx.onStatus({ refreshes: remainingRefreshes });
            }
            const strength = integer(result.zhanli) ?? 0;
            const found = strength > 0;
            if (found)
                ctx.onAction('魔法竞技场匹配成功');
            else if (id === 2)
                ctx.onLog('魔法竞技场匹配失败');
            return { found };
        }
        return { found: false };
    };
    if (opponent === 0) {
        const matched = await match();
        if (!matched.found || !ctx.active())
            return matched.stopped;
    }
    const battle = await ctx.cgi.callNCOnce('NCMPPKDoPK', {});
    if (interrupted(battle) || ecode(battle) === undefined)
        return battle;
    if (!ctx.active())
        return;
    if (ecode(battle) !== '0')
        return (await match()).stopped;
    const result = experienceReply(battle);
    if (!result)
        return;
    const remaining = challenges - 1;
    ctx.onStatus({ challenges: remaining, refreshes: remainingRefreshes });
    const win = result.isSucc === true || integer(result.isSucc) === 1;
    ctx.onAction(`魔法竞技场挑战：${win ? '成功' : '失败'} 剩余挑战次数：${remaining}`);
}
/** 0x73135c uses the current shop wallet, then 0x7303f8 replaces it after each exchange. */
async function runCrystalShop(ctx) {
    const page = await ctx.cgi.callNC('NCMPPKExchangeHome', {});
    if (interrupted(page))
        return page;
    const shop = experienceReply(page);
    let balance = integer(shop?.vt853);
    if (!shop || ecode(page) !== '0' || balance === undefined || balance < 0 || !ctx.active())
        return;
    ctx.onStatus({ crystals: balance });
    for (const offer of magicPoolCrystalOffers(shop, ctx.exchangeItems)) {
        if (!ctx.active())
            return;
        if (balance < offer.price)
            continue;
        const reply = await ctx.cgi.callNCOnce('NCMPPKExchange', { id: offer.id });
        if (interrupted(reply) || ecode(reply) === undefined)
            return reply;
        if (ecode(reply) !== '0')
            continue;
        const result = experienceReply(reply);
        if (!result)
            return reply;
        if (!ctx.active())
            return;
        const received = rewardItems(result.pkg);
        const remaining = integer(result.vt853);
        const amount = remaining === undefined ? '' : ` 挑战晶石-${balance - remaining} 剩余晶石：${receiptText(result.vt853)}`;
        ctx.onAction(`魔法竞技场晶石兑换：${received}${amount}`);
        ctx.onStatus({ crystals: remaining !== undefined && remaining >= 0 ? remaining : undefined });
        if (remaining === undefined || remaining < 0)
            return;
        balance = remaining;
    }
}
