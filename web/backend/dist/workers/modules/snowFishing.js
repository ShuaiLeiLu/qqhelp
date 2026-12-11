import { experienceDay } from '../experience.js';
export async function runSnowFishing(ctx, exchange) {
    const config = ctx.magicPoolRewards?.snowFishing;
    const clock = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
    let actions = 0, authExpired = false, cooldown = false;
    let error = '';
    const result = (status, detail) => ({ status, actions, claimed: actions > 0, authExpired, cooldown, detail });
    if (!config || clock() < config.start || clock() > config.end)
        return result('inactive', '冰雪钓鱼未开放');
    const request = async (path, params) => {
        await new Promise(resolve => setTimeout(resolve, 2000));
        const reply = await ctx.cgi.callShark('nc', path, params, path === 'query' ? ctx.activityQueryAttempts : 1);
        const data = reply.data;
        authExpired = Boolean(reply.authExpired);
        cooldown = Boolean(reply.banUntil || reply.freqCooldownUntil);
        if (authExpired || cooldown || !data || data.ecode != 0) {
            error = authExpired ? '登录失效' : cooldown ? '请求冷却中' : String(data?.direction ?? '冰雪钓鱼请求失败');
            return;
        }
        if (path === 'exchange')
            actions++;
        return data;
    };
    const failed = () => result('error', error);
    const home = await request('query', { act: '2186001' });
    if (!home)
        return failed();
    let stock = home, catches = Number(home.l_diaoyu), claimed = Number(home.l_diaoyu_limit);
    while (Number(stock.vt1961) > 0) {
        const draw = await request('exchange', { act: '2186002' });
        if (!draw)
            return failed();
        stock = draw;
        catches++;
    }
    for (const gift of config.gifts) {
        const bit = 1 << (gift.id - 1);
        if (catches < gift.threshold || (claimed & bit))
            continue;
        if (!await request('exchange', { act: '2186004', id: gift.id }))
            return failed();
        claimed |= bit;
    }
    const now = clock();
    if (exchange && experienceDay(now) === experienceDay(config.end) && new Date((now + 28800) * 1000).getUTCHours() >= 20) {
        const sorted = [...config.gifts].sort((a, b) => (b.first + b.second) - (a.first + a.second));
        const counters = { ...home };
        for (let round = 0; round < 100; round++) {
            const gift = sorted.find(g => !(Number(stock.vt2437) < g.first || Number(stock.vt2438) < g.second ||
                (g.cap !== undefined && Number(counters['l_ym_limit_libao' + g.id]) >= g.cap)));
            if (!gift)
                break;
            const draw = await request('exchange', { act: '2186003', id: String(gift.id) });
            if (!draw)
                return failed();
            stock = draw;
            const key = 'l_ym_limit_libao' + gift.id;
            if (Object.hasOwn(counters, key))
                counters[key] = Number(counters[key]) + 1;
        }
    }
    return result(actions ? 'claimed' : 'online', actions ? '冰雪钓鱼已完成 ' + actions + ' 次操作' : '本轮无可领取奖励');
}
