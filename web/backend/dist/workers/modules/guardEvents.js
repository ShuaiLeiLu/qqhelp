function mark(value, place) {
    const delta = 10 ** place;
    return typeof value === 'string' ? value + delta : Number(value) + delta;
}
async function collectTraining(home, exchange) {
    let score = Number(home.score);
    for (let group = 1; group <= 5; group++) {
        const complete = home['missionCompleteFlag_' + group];
        let taken = home['ex_flag_' + group];
        if (complete == null || taken == null)
            return '缺少守卫培养任务标志';
        for (let place = 0; place <= 10; place++) {
            if (String(complete).at(-1 - place) !== '1' || String(taken).at(-1 - place) === '1')
                continue;
            if (!await exchange('2243002', (group - 1) * 10 + place + 1))
                return '领取守卫培养任务奖励失败';
            taken = mark(taken, place);
            score++;
        }
    }
    let taken = home.scoreExFlag;
    for (const [place, minimum] of [5, 10, 20].entries()) {
        if (score < minimum)
            break;
        if (taken == null)
            return '缺少守卫培养进度标志';
        if (String(taken).at(-1 - place) === '1')
            continue;
        if (!await exchange('2243003', place + 1))
            return '领取守卫培养进度奖励失败';
        taken = mark(taken, place);
    }
}
async function forge(home, exchange) {
    let stock = home;
    for (let count = 0; count < 100; count++) {
        if (Number(stock.vt2170) <= 0)
            break;
        const updated = await exchange('2153002', 1);
        if (!updated)
            return '锻造失败';
        stock = updated;
    }
    for (let id = 1; id <= 4; id++) {
        if (!home['l_limit_' + id] && Number(stock['vt' + (10002 + id)]) >= 5) {
            if (!await exchange('2153003', id))
                return '合成失败';
        }
    }
}
async function advance(ctx, third, home, exchange, redeem, period) {
    const clock = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
    const day = (time) => Math.floor((time + 28800) / 86400);
    const stamina = third ? 'vt2844' : 'vt2082';
    let stock = home[stamina], points = home[third ? 'score' : 'l_jf'];
    const now = clock();
    if (now < (ctx.farmVipExpiresAt?.() ?? 0) && day(Number(home[third ? 'vipts' : 'vip_draw_ts'])) !== day(now)) {
        const gift = await exchange(third ? '2256007' : '2041004', third ? '1' : '2');
        if (!gift)
            return '领取 VIP 体力失败';
        stock = gift[stamina];
    }
    const config = period();
    if (!config)
        return '缺少守卫进阶配置';
    for (let i = 0; i < 100 && !(Number(stock) <= 0); i++) {
        const draw = await exchange(third ? '2256004' : '2041002', 1);
        if (!draw)
            return '使用体力失败';
        stock = draw[stamina];
        const add = draw[third ? 'score' : 'add'];
        points = typeof points === 'string' || typeof add === 'string' ? String(points) + String(add) : Number(points) + Number(add);
    }
    const endTime = clock();
    if (!redeem || day(endTime) !== day(config.end) || new Date((endTime + 28800) * 1000).getUTCHours() < 20)
        return;
    const names = ['守卫真灵', '天命种子', '科技点', '星星石', '特级经验种子',
        ...[...config.shop].sort((a, b) => b.cost - a.cost).map(item => item.name)];
    for (let round = 0; round < 100; round++) {
        let exchanged = false;
        for (const name of names) {
            for (const item of config.shop) {
                if (!item.name.includes(name))
                    continue;
                if (Number(points) < item.cost)
                    break;
                const reply = await exchange(third ? '2256006' : '2041003', item.id);
                if (!reply)
                    return '兑换守卫进阶奖励失败';
                points = third ? reply.score : Number(points) - item.cost;
                exchanged = true;
            }
        }
        if (!exchanged)
            break;
    }
}
const events = {
    Farm30ShouWeiPeiYang: ['guardTraining', '2243001'], Farm30ShenBingXianShi: ['divineForge', '2153001'],
    Farm30ShouWeiJinJie2: ['guardAdvance2', '2041001'], Farm30ShouWeiJinJie3: ['guardAdvance3', '2256001'],
};
export async function runGuardEvent(ctx, id, redeem = false) {
    const training = id === 'Farm30ShouWeiPeiYang';
    const [key, query] = events[id];
    const period = () => ctx.magicPoolRewards?.[key];
    const window = period();
    const now = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
    let actions = 0, authExpired = false, cooldown = false;
    const result = (status, detail) => ({ status, detail, actions, claimed: actions > 0, authExpired, cooldown });
    if (!window || now < window.start || now > window.end)
        return result('inactive', '活动未开放');
    const request = async (path, fields) => {
        await new Promise(resolve => setTimeout(resolve, 2000));
        const reply = await ctx.cgi.callShark('nc', path, fields, path === 'query' ? ctx.activityQueryAttempts : 1);
        authExpired = Boolean(reply.authExpired);
        cooldown = Boolean(reply.freqCooldownUntil || reply.banUntil);
        const data = reply.data;
        if (authExpired || cooldown || data?.ecode != 0)
            return;
        if (path === 'exchange')
            actions++;
        return data;
    };
    const home = await request('query', { act: query });
    if (!home)
        return result('error', '活动主页查询失败');
    if (key === 'divineForge' && !period())
        return result('error', '缺少神兵现世配置');
    const exchange = (act, item) => request('exchange', { act, id: item });
    const failure = key === 'guardAdvance2' || key === 'guardAdvance3'
        ? await advance(ctx, key === 'guardAdvance3', home, exchange, redeem, () => ctx.magicPoolRewards?.[key])
        : training ? await collectTraining(home, exchange) : await forge(home, exchange);
    if (failure)
        return result('error', failure);
    return result(actions ? 'claimed' : 'online', actions ? '已完成 ' + actions + ' 次活动操作' : '本轮无可执行操作');
}
