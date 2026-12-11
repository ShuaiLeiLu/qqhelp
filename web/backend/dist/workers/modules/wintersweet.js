import { experienceDay } from '../experience.js';
const events = {
    Farm30LaMeiXiang: { config: 'wintersweet', name: '元旦腊梅香' },
    Farm30FangTianDeng: { config: 'skyLantern', name: '放天灯' },
    Farm30FengShouHaoLi: { config: 'harvestGift', name: '丰收好礼' },
    Farm30FangYanHua: { config: 'fireworks', name: '放烟花' },
};
// The original counters use JavaScript addition before comparing the totals.
function add(left, right) {
    return typeof left === 'string' || typeof right === 'string' ? String(left) + String(right) : Number(left) + Number(right);
}
export async function runFestivalActivity(ctx, id, exchangeEnabled) {
    const event = events[id];
    const config = ctx.magicPoolRewards?.[event.config];
    const fireworks = id === 'Farm30FangYanHua';
    const harvest = id === 'Farm30FengShouHaoLi';
    const prefix = harvest ? '210300' : fireworks ? '202800' : '202600';
    const clock = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
    let actions = 0, authExpired = false, cooldown = false;
    let reason = '';
    const result = (status, detail) => ({ status, actions, claimed: actions > 0, authExpired, cooldown, detail });
    if (!config || clock() < config.start || clock() > config.end)
        return result('inactive', event.name + '未开放');
    const lastDay = () => experienceDay(clock()) === experienceDay(config.end);
    const request = async (path, data) => {
        await new Promise(resolve => setTimeout(resolve, 2000));
        const reply = await ctx.cgi.callShark('nc', path, data, path === 'query' ? ctx.activityQueryAttempts : 1);
        authExpired = Boolean(reply.authExpired);
        cooldown = Boolean(reply.freqCooldownUntil || reply.banUntil);
        const body = reply.data;
        if (authExpired || cooldown || body?.ecode == null || Number(body.ecode) !== 0) {
            reason = authExpired ? '登录态失效' : cooldown ? '当前请求冷却中' : String(body?.direction ?? '活动请求失败');
            return;
        }
        if (path === 'exchange')
            actions++;
        return body;
    };
    const failed = () => result('error', reason);
    const home = await request('query', { act: prefix + '1' });
    if (!home)
        return failed();
    let inventory = home, points = home.l_jf, times = home.l_times;
    let mask = Number(home.l_draw);
    if (clock() < (ctx.farmVipExpiresAt?.() ?? 0) && (!home.vip_draw_ts || experienceDay(Number(home.vip_draw_ts)) !== experienceDay(clock()))) {
        const gift = await request('exchange', { act: prefix + '5', id: '2' });
        if (!gift)
            return failed();
        inventory = gift;
    }
    if (harvest) {
        let crops = { ...home };
        for (let i = 0; i < 100 && !(Number(inventory.vt1871) <= 0); i++) {
            const draw = await request('exchange', { act: '2103002' });
            if (!draw)
                return failed();
            inventory = draw;
            crops = { ...draw };
        }
        for (let round = 0; round < 100; round++) {
            let submitted = false;
            for (const [index, field] of ['l_52730', 'l_52731', 'l_52732'].entries()) {
                if (Number(crops[field]) < 10)
                    continue;
                if (!await request('exchange', { act: '2103003', id: index + 1 }))
                    return failed();
                crops[field] = Number(crops[field]) - 10;
                points = add(points, 10);
                submitted = true;
            }
            if (!submitted)
                break;
        }
    }
    else {
        const gifts = Object.entries(config.gifts);
        const maximum = Math.max(0, ...gifts.map(([, value]) => Number(value)));
        for (let i = 0; i < 100; i++) {
            const stock = fireworks ? add(add(add(inventory.vt1993, inventory.vt1994), inventory.vt1995), inventory.vt1996) : inventory.vt1957;
            if (Number(stock) <= 0 || ((fireworks || !lastDay()) && Number(times) >= maximum))
                break;
            if (!lastDay() && Number(add(times, stock)) < maximum)
                break;
            let item = 1;
            if (fireworks && !(Number(inventory.vt1993) > 0)) {
                item = Number(inventory.vt1994) > 0 ? 2 : Number(inventory.vt1995) > 0 || Number(inventory.vt1996) > 0 ? 3 : 0;
            }
            const draw = await request('exchange', { act: prefix + '2', id: item });
            if (!draw)
                return failed();
            inventory = draw;
            times = add(times, 1);
            points = add(points, draw.add);
        }
        for (const [key, threshold] of gifts) {
            const id = Number(key.slice(1)), bit = 1 << (id - 1);
            if (Number(times) < Number(threshold) || (mask & bit))
                continue;
            if (!await request('exchange', { act: prefix + '3', id }))
                return failed();
            mask |= bit;
        }
    }
    if (exchangeEnabled && lastDay() && new Date((clock() + 28800) * 1000).getUTCHours() >= 20) {
        const options = Object.entries(config.exchange).sort((a, b) => Number(b[1]) - Number(a[1]));
        for (let i = 0; i < 100; i++) {
            const choice = options.find(([, cost]) => !(Number(points) < Number(cost)));
            if (!choice)
                break;
            if (!await request('exchange', { act: prefix + '4', id: Number(choice[0].slice(1)) }))
                return failed();
            points = Number(points) - Number(choice[1]);
        }
    }
    return result(actions ? 'claimed' : 'online', actions ? `已完成 ${actions} 次活动操作` : '本轮无可领取奖励');
}
