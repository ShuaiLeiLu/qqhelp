// @ts-nocheck
// 原包 xiaowu.jsc 的函数文本与模块初始化常量。每个账号独立创建状态。
export function xiaowuModule(modules) {
    const { player } = modules.shark;
    const { bizUtils } = modules.utils;
    const { pluginStatus } = modules.model;
    const { timestamp, slog } = modules.common;
    async function runXiaowuAuto() {
        const rule = player.rule;
        if (!rule.enable_xiaowu)
            return;
        const st = pluginStatus.other.xiaowu;
        if (st.running)
            return;
        const intervalMin = Number(rule.xiaowu_interval) || 30;
        if (st.lastTime && timestamp() - st.lastTime < intervalMin * 60)
            return;
        st.running = true;
        try {
            await passXiaowu(st);
            st.ok = true;
            st.direction = '';
        }
        catch (e) {
            st.ok = false;
            st.direction = (e && e.message) || String(e);
            slog(st, `${P}本轮执行异常[${st.direction}]`, true);
        }
        st.lastTime = timestamp();
        st.running = false;
    }
    async function passXiaowu(st) {
        const rule = player.rule;
        const info = await bizUtils.actpost(0, `${P}-查看订单信息`, '{!nc}act_ios_dingdan', { act: 'index', platform: 14 });
        if (!info || info.ecode != 0) {
            slog(st, `${P}查看订单失败[${(info && info.direction) || '未知错误'}]`, true);
            return;
        }
        // 勾选的订单奖励类型（空=全部提交）；bonus 值 1=钻石订单
        const ordersFilter = Array.isArray(rule.xiaowu_orders) && rule.xiaowu_orders.length > 0 ? rule.xiaowu_orders : null;
        const bonusSelected = (i) => (ordersFilter ? ordersFilter.some((v) => v == info['bonus' + i]) : true);
        const materialEnough = (i) => {
            const d = info['dd' + i];
            return Array.isArray(d) && d.length >= 2 && d[0].rep >= d[0].num && d[1].rep >= d[1].num;
        };
        let submitted = 0;
        let hasDiamond = false;
        // 钻石订单优先处理
        for (let i = 0; i < 4; i++) {
            if (info['bonus' + i] == 1) {
                hasDiamond = true;
                slog(st, `${P}检测到${i + 1}号订单为钻石订单，优先处理`);
                if (bonusSelected(i) && info.limit < 8 && materialEnough(i)) {
                    if (await submitOrder(st, i + 1))
                        submitted += 1;
                }
            }
        }
        // 其余订单
        for (let i = 0; i < 4; i++) {
            if (info['bonus' + i] == 1)
                continue; // 钻石订单已处理
            if (bonusSelected(i) && info.limit < 8 && materialEnough(i)) {
                if (await submitOrder(st, i + 1))
                    submitted += 1;
            }
        }
        // 无钻石订单且订单陈旧（>3天）时自动刷新
        let refreshed = false;
        if (!hasDiamond && rule.xiaowu_refresh && timestamp() - info.ref_t > 24 * 3 * 60 * 60) {
            const ret = await bizUtils.actpost(0, `${P}-刷新订单`, '{!nc}act_ios_dingdan', {
                act: 'ref', platform: 14, market: 16, appid: 353,
            });
            if (ret && ret.ecode == 0) {
                refreshed = true;
                slog(st, `${P}刷新订单成功（订单已超过3天）`);
            }
            else {
                slog(st, `${P}刷新订单失败[${(ret && ret.direction) || '未知错误'}]`, true);
            }
        }
        st.summary = `Lv${info.lv} 今日${info.limit}/8${submitted ? ` 提交${submitted}单` : ''}${refreshed ? ' 已刷新' : ''}`;
        if (submitted > 0)
            slog(st, `${P}本轮提交订单x${submitted}`);
    }
    async function submitOrder(st, order) {
        const ret = await bizUtils.actpost(0, `${P}-提交${order}号订单`, '{!nc}act_ios_dingdan', {
            act: 'ex', id: order, platform: 14, market: 16, appid: 353,
        });
        if (ret && ret.ecode == 0) {
            slog(st, `${P}提交${order}号订单成功${ret.itemTip ? `[${ret.itemTip}]` : ''}`);
            return true;
        }
        slog(st, `${P}提交${order}号订单失败[${(ret && ret.direction) || '未知错误'}]`, true);
        return false;
    }
    let P = "订单小屋";
    return { runXiaowuAuto };
}
