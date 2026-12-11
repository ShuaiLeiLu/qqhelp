// @ts-nocheck
// 原包 exchange.jsc 的函数文本与模块初始化常量。每个账号独立创建状态。
import { FarmGameDate as Date } from './gameDate.js';
export function exchangeModule(modules) {
    const { player, cache, time, delay } = modules.shark;
    const { bizUtils } = modules.utils;
    const { ncApi } = modules.ncApi;
    const { pluginStatus } = modules.model;
    const { timestamp, slog, getNextDayMS } = modules.common;
    async function runExchangeAuto() {
        const rule = player.rule;
        if (!rule.enable_exchange)
            return;
        const st = pluginStatus.other.exchange;
        if (st.running)
            return;
        const intervalMin = Number(rule.exchange_interval) || 60;
        if (st.lastTime && timestamp() - st.lastTime < intervalMin * 60)
            return;
        st.running = true;
        try {
            await passExchange(st);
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
    async function passExchange(st) {
        const rule = player.rule;
        const acts = { coupon: 0, fertilizer: 0, packs: 0, bags: 0, rating: 0, buyu: 0 };
        // ① 金币换点券（每日一次，以 cache 日戳门控替代 is_chg 校验）
        if (rule.exchangeCoupon) {
            if (cache.get('exchange_coupon_done') !== todayStr()) {
                const ret = await bizUtils.actpost(0, `${P}-金币换点券`, '{!nc}cgi_farm_money_coupon_change', { chgid: rule.exchangeCoupon });
                if (ret && ret.ecode == 0) {
                    acts.coupon += 1;
                    cache.set('exchange_coupon_done', todayStr(), 86400 * 1000);
                    slog(st, `${P}金币换点券成功[点券+${ret.add_coupon}, 金币-${ret.cost_money}]`);
                }
                else {
                    slog(st, `${P}金币换点券失败[${(ret && ret.direction) || '未知错误'}]`, true);
                    // 失败也记录当日已试，避免每轮重试刷屏
                    cache.set('exchange_coupon_done', todayStr(), 86400 * 1000);
                }
            }
        }
        // ② VIP 兑换普通化肥（背包补到 99999）
        if (rule.exchangeFertilizer && player.farm_vip_expired > timestamp()) {
            let num = 99999 - (await backpackFertilizerCount());
            while (num > 0) {
                let addNum = num > 1000 ? 999 : num;
                num -= addNum;
                const ret = await bizUtils.actpost(0, `${P}-VIP兑换化肥x${addNum}`, '{!ncf}cgi_farm_tool_vip', {
                    itemId: '1', moneytype: '1', itemNum: addNum,
                });
                if (ret && ret.ecode == 0) {
                    acts.fertilizer += addNum;
                    slog(st, `${P}VIP兑换化肥x${addNum}成功`);
                }
                else {
                    slog(st, `${P}VIP兑换化肥失败[${(ret && ret.direction) || '未知错误'}]`, true);
                    break;
                }
                await delay(2);
            }
        }
        // ③ 点券商城每日礼包（化肥包/鱼食包，各每日一次）
        // 接口：{!ncf}cgi_farm_buy_tools { number:1, type, tId }
        // type 是货架分类值，不是支付币种，也不是背包 type——取错会被服务端直接拒绝：
        //   9107 高速肥料礼包 → type 3 ；9201 高级鱼食礼包 → type 24
        for (const t of COUPON_PACKS) {
            if (!rule[t.rule])
                continue;
            const key = 'coupon_exchange_' + t.tId;
            if (cache.get(key))
                continue;
            const ret = await bizUtils.actpost(0, `${P}-购买${t.name}`, '{!ncf}cgi_farm_buy_tools', {
                number: 1, type: t.type, tId: t.tId,
            });
            if (ret && ret.ecode == 0) {
                acts.packs += 1;
                cache.set(key, true, getNextDayMS() - 10 * 1000);
                const cost = Number(ret.coupon);
                slog(st, `${P}购买${t.name}成功${cost ? `，点券-${Math.abs(cost)}` : ''}`);
            }
            else {
                const dir = (ret && ret.direction) || '未知错误';
                if (/上限/.test(dir)) {
                    // 已达当日上限：记账，避免每轮重复请求
                    cache.set(key, true, getNextDayMS() - 10 * 1000);
                    slog(st, `${P}${t.name}今日已达上限，本日不再尝试`);
                }
                else {
                    slog(st, `${P}购买${t.name}失败[${dir}]`, true);
                }
            }
        }
        // ④ 开福袋
        if (rule.copperLuckyBags || rule.silverLuckyBag || rule.goldenLuckyBag) {
            const vt = await bizUtils.actpost(0, `${P}-查看福袋`, '{!nc}cgi_farm_get_virtualtools', {});
            if (vt && vt.ecode == 0 && Array.isArray(vt.virtualtool)) {
                for (const bag of FORTUNE_BAGS) {
                    if (!rule[bag.rule])
                        continue;
                    const item = vt.virtualtool.find((v) => v.id == bag.id);
                    if (!item || item.num <= 0)
                        continue;
                    let remaining = item.num;
                    while (remaining > 0) {
                        const ret = await bizUtils.actpost(0, `${P}-使用${bag.name}`, '{!nc}cgi_farm_virtualtool_usage', { id: bag.id, num: 1 });
                        if (ret && ret.ecode == 0) {
                            acts.bags += 1;
                        }
                        else {
                            slog(st, `${P}使用${bag.name}失败[${(ret && ret.direction) || '未知错误'}]`, true);
                            break;
                        }
                        remaining -= 1;
                    }
                    if (acts.bags)
                        slog(st, `${P}使用${bag.name}x${item.num - remaining}成功`);
                }
            }
        }
        // ⑤ 土地评级奖励（每日）
        if (rule.landRating) {
            const land = await bizUtils.actpost(0, `${P}-查看土地评级`, '{!nc}cgi_farm_judge_score_index', {});
            if (land && land.ecode == 0 && !time.isToday(land.draw)) {
                const ret = await bizUtils.actpost(0, `${P}-领取评级奖励`, '{!nc}cgi_farm_judge_score_draw', {});
                if (ret && ret.ecode == 0) {
                    acts.rating += 1;
                    slog(st, `${P}领取土地评级奖励成功`);
                }
                else {
                    slog(st, `${P}领取评级奖励失败[${(ret && ret.direction) || '未知错误'}]`, true);
                }
            }
        }
        // ⑥ 捕鱼商店自动兑换（贝壳，按 itemtype/itemid 匹配；buylimit=已达限购跳过）
        if (Array.isArray(rule.buyu_buy) && rule.buyu_buy.length > 0) {
            const shop = await bizUtils.actpost(0, `${P}-捕鱼商店查询`, '{!nc}cgi_farm_buling?act=shopIndex', {});
            if (shop && Array.isArray(shop.list) && shop.list.length > 0) {
                for (let i = 0; i < shop.list.length; i++) {
                    const good = shop.list[i];
                    if (good.buylimit)
                        continue;
                    const hit = rule.buyu_buy.some((v) => {
                        const [itemtype, itemid] = String(v).split(',');
                        return Number(itemid) !== 0
                            ? (good.itemtype == itemtype && good.itemid == itemid)
                            : good.itemtype == itemtype;
                    });
                    if (!hit)
                        continue;
                    const name = good.name || `${good.itemtype}_${good.itemid}`;
                    const ret = await bizUtils.actpost(0, `${P}-捕鱼商店兑换[${name}]`, '{!nc}cgi_farm_buling?act=shopEx', { id: i + 1 });
                    if (ret && ret.ecode == 0) {
                        acts.buyu += 1;
                        slog(st, `${P}捕鱼商店兑换[${name}]成功${good.exnum ? `，消耗贝壳x${good.exnum}` : ''}`);
                    }
                    else {
                        slog(st, `${P}捕鱼商店兑换[${name}]失败[${(ret && ret.direction) || '未知错误'}]`, true);
                    }
                    await delay(2);
                }
            }
        }
        const parts = [];
        if (acts.coupon)
            parts.push('换点券1');
        if (acts.fertilizer)
            parts.push(`化肥x${acts.fertilizer}`);
        if (acts.packs)
            parts.push(`礼包${acts.packs}`);
        if (acts.bags)
            parts.push(`福袋${acts.bags}`);
        if (acts.rating)
            parts.push('评级奖励1');
        if (acts.buyu)
            parts.push(`捕鱼兑换${acts.buyu}`);
        st.summary = parts.length ? parts.join('，') : '本轮无动作';
    }
    async function backpackFertilizerCount() {
        const ret = await ncApi.getUserSeed();
        const arr = Array.isArray(ret) ? ret : [];
        const find = arr.find((item) => item && item.tId == 1);
        return find ? Number(find.amount) || 0 : 0;
    }
    function todayStr() {
        const d = new Date(timestamp() * 1000);
        return `${d.getFullYear()}-${d.getMonth() + 1}-${d.getDate()}`;
    }
    let P = "兑换";
    let FORTUNE_BAGS = [
        {
            "id": 245,
            "name": "铜福袋",
            "rule": "copperLuckyBags"
        },
        {
            "id": 246,
            "name": "银福袋",
            "rule": "silverLuckyBag"
        },
        {
            "id": 247,
            "name": "金福袋",
            "rule": "goldenLuckyBag"
        }
    ];
    let COUPON_PACKS = [
        {
            "tId": 9107,
            "type": 3,
            "rule": "coupon_exchange_fertilizer_20",
            "name": "化肥包x20（高速肥料礼包）"
        },
        {
            "tId": 9201,
            "type": 24,
            "rule": "coupon_exchange_yushi_20",
            "name": "鱼食包x20（高级鱼食礼包）"
        }
    ];
    return { runExchangeAuto };
}
