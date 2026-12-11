import { specialActivityClient } from './activityPlayerClient.js';
import { experienceDay } from '../workers/experience.js';
export async function runGemLottery(ctx, rule, tomatoPlugin = false) {
    let actions = 0;
    const outcome = (status, detail, authExpired = false, cooldown = false) => ({ actions, claimed: actions > 0, status, detail, authExpired, cooldown });
    const success = () => outcome(actions ? 'claimed' : 'online', `宝石抽奖与兑奖完成 ${actions} 次`);
    const method = String(rule.kaikaile_method || '').trim();
    const target = Number(rule.kaikaile_open_count);
    const validTarget = tomatoPlugin ? Boolean(target) : Number.isSafeInteger(target) && target > 0;
    if (!rule.kaikaile_enable || !method || !validTarget) {
        return outcome('disabled', '未开启抽奖或未设置目标次数');
    }
    const clock = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
    const window = ctx.magicPoolRewards?.mobileGiftWindows?.activitygemgamble;
    const now = clock();
    if (!window || now < window.start || now > window.end)
        return outcome('inactive', '宝石抽奖未开放');
    const mobile = specialActivityClient(ctx);
    const request = async (path, fields) => {
        await new Promise(resolve => setTimeout(resolve, 2000));
        const reply = await ctx.cgi.callShark('nc', path, fields, fields.act === 'index' ? ctx.activityQueryAttempts ?? 3 : 1);
        const stop = reply.authExpired ? outcome('error', '登录态失效', true)
            : reply.freqCooldownUntil || reply.banUntil ? outcome('idle', '活动请求冷却', false, true)
                : undefined;
        return { data: (reply.data ?? {}), stop };
    };
    const index = () => request('act_ios_bs', { act: 'index', ...mobile, appid: 353 });
    const mine = await request('cgi_ios_mine', { act: 'index' });
    if (mine.stop)
        return mine.stop;
    let gems = mine.data.ecode == 0 ? Number(mine.data.baoshi) : NaN;
    if (tomatoPlugin)
        gems = mine.data.ecode == 0 ? gems || 0 : -1;
    const home = await index();
    if (home.stop)
        return home.stop;
    if (home.data.ecode != 0)
        return outcome('error', '读取抽奖进度失败');
    const remaining = target - (Number(home.data.draw) || 0);
    if (remaining < 0)
        return success();
    const [pool, batch] = method.split(',');
    const size = Number(batch) === 10 ? 10 : 1;
    const reserve = Number(rule.kaikaile_reserve_baoshi) || 0;
    const ticketTarget = Number(rule.kaikaile_ticket_target) || 0;
    const startTickets = Number(home.data.s) || 0;
    let retries = 0;
    for (let left = remaining; left >= size;) {
        if (!tomatoPlugin && (!Number.isFinite(gems) || gems < 0))
            return outcome('error', '无法确认宝石余额');
        const belowReserve = tomatoPlugin ? gems >= 0 && gems < reserve : gems - 200 * size < reserve;
        if (belowReserve || ticketTarget > 0 && startTickets >= ticketTarget)
            break;
        const draw = await request('act_ios_bs', { act: 'rand', id: pool, count: size, ...mobile });
        if (draw.stop)
            return draw.stop;
        if (draw.data.ecode != 0) {
            if ((!tomatoPlugin && draw.data.ecode == null) || draw.data.direction || ++retries > 3)
                return outcome('error', String(draw.data.direction || '抽奖未确认'));
            await new Promise(resolve => setTimeout(resolve, 5000));
            continue;
        }
        retries = 0;
        actions++;
        left -= size;
        gems -= 200 * size;
    }
    const list = String(rule.kaikaile_exchange_list || '').trim();
    if (!list)
        return success();
    if (!/^[1-6]([ .,;，；][1-6]){0,5}$/.test(list))
        return outcome('error', '兑换序号应为 1 至 6');
    if (rule.kaikaile_the_last_day && experienceDay(clock()) !== experienceDay(window.end))
        return success();
    const refreshed = await index();
    if (refreshed.stop)
        return refreshed.stop;
    if (refreshed.data.ecode != 0)
        return outcome('error', '读取奖券失败');
    let tickets = Number(refreshed.data.s) || 0;
    for (const gift of new Set(list.split(/[ .,;，；]/))) {
        const cost = gift === '6' ? 10 : 15;
        const limit = gift === '6' ? Infinity : 5 - (Number(refreshed.data['limit' + gift]) || 0);
        for (let count = 0; count < limit && tickets >= cost; count++) {
            const exchange = await request('act_ios_bs', { act: 'ex', id: gift, ...mobile });
            if (exchange.stop)
                return exchange.stop;
            if (exchange.data.ecode != 0) {
                if (exchange.data.ecode == -12 && tickets > cost)
                    tickets = cost - 1;
                break;
            }
            tickets -= cost;
            actions++;
        }
    }
    return success();
}
