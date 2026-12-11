import { farmPluginRequest, sharedFarmRequests, waitingForFarmScan } from './farmPlugin/requests.js';
import { AutomaticWorkSuspended } from '../qq/cgi.js';
import { experienceDay, experienceInteger as integer, experienceReply } from '../workers/experience.js';
function object(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
function rows(value) {
    return Array.isArray(value) ? value.flatMap((item) => {
        const row = object(item);
        return row ? [row] : [];
    }) : [];
}
function optionList(value) {
    if (!Array.isArray(value))
        return [];
    return value.flatMap((item) => {
        const number = integer(item);
        return number === undefined ? [] : [number];
    });
}
function orderMatches(level, reward, orderTypes, currencies) {
    const fixed = level === 2 || level === 4;
    const rating = level <= 2 ? 1 : level <= 4 ? 2 : level - 2;
    const allTypes = !orderTypes.length || orderTypes.includes(-1);
    const allCurrencies = !currencies.length || currencies.includes(-1);
    const requestedCurrency = reward !== undefined && currencies.includes(reward);
    const explicitFixed = orderTypes.includes(100 + level);
    const requestedType = explicitFixed || (!fixed && orderTypes.includes(rating));
    // passTransport applies the two explicit lists last, including their original -1 behavior.
    if (orderTypes.length && currencies.length && (explicitFixed || !fixed))
        return requestedType && requestedCurrency;
    return (allTypes && allCurrencies) || (allCurrencies && requestedType) || (allTypes && requestedCurrency);
}
function inventory(value, idKey, quantityKey) {
    const items = new Map();
    for (const item of rows(value)) {
        const id = integer(item[idKey]);
        const quantity = integer(item[quantityKey] ?? item.num);
        if (id !== undefined && id > 0 && quantity !== undefined && !items.has(id))
            items.set(id, quantity);
    }
    return items;
}
function serverStopped(reply) {
    return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
}
export class SharkTransportRunner {
    ctx;
    running = false;
    lastTime;
    constructor(ctx) {
        this.ctx = ctx;
    }
    async run(rule, manual = false) {
        const idle = (summary) => ({ ok: true, actions: 0, summary });
        if (!rule.enable_transport)
            return idle('运输机未开启');
        if (this.running)
            return idle('运输机本轮执行中');
        if (!manual && waitingForFarmScan(this.lastTime, this.ctx.now(), rule.om_interval, 10))
            return idle('运输机等待下次扫描');
        this.running = true;
        try {
            return await this.pass(rule);
        }
        catch (error) {
            if (error instanceof AutomaticWorkSuspended)
                throw error;
            const summary = error instanceof Error ? error.message : String(error);
            this.ctx.log(`运输机本轮执行异常：${summary}`);
            return { ok: false, actions: 0, summary };
        }
        finally {
            this.lastTime = this.ctx.now();
            this.running = false;
        }
    }
    async pass(rule) {
        const { cgi, now, noteAction, log, loadCount, saveCount } = this.ctx;
        const pluginTransport = sharedFarmRequests.getStore()?.module === 'transport';
        let committed = 0;
        let refreshed = 0;
        let cardsUsed = 0;
        let stopped;
        const end = (summary, ok = !stopped) => ({ ok, actions: committed + refreshed + cardsUsed, summary, stopped });
        const write = async (endpoint, params, label) => {
            const response = await farmPluginRequest(cgi, 'nc', endpoint, params);
            const data = object(response.data);
            const ecode = integer(data?.ecode);
            // passTransport requires a numeric zero for each free card, while commit and refresh coerce the code.
            const confirmed = pluginTransport && endpoint === 'cgi_farm_order_freecd' ? data?.ecode === 0 : ecode === 0;
            if (serverStopped(response) || ecode === undefined)
                stopped = response;
            if (!response.ok || !confirmed || stopped) {
                log(`${label}失败：${response.message || data?.direction || '结果未确认'}`);
                return false;
            }
            noteAction(label);
            log(`${label}成功`);
            return true;
        };
        const home = await farmPluginRequest(cgi, 'nc', 'cgi_farm_order_index', { queryData: 1 });
        if (serverStopped(home)) {
            stopped = home;
            return end(home.message);
        }
        const data = experienceReply(home);
        if (!data || integer(data.ecode) !== 0 || !Array.isArray(data.info))
            return end(home.message || '读取运输机订单失败', false);
        const orders = rows(data.info);
        const cropReply = await farmPluginRequest(cgi, 'nc', 'cgi_farm_getusercrop', { f: '1' });
        if (serverStopped(cropReply)) {
            stopped = cropReply;
            return end(cropReply.message);
        }
        const productReply = await farmPluginRequest(cgi, 'nc', 'cgi_farm_work_productList');
        if (serverStopped(productReply)) {
            stopped = productReply;
            return end(productReply.message);
        }
        const cropData = experienceReply(cropReply);
        const productData = experienceReply(productReply);
        const fruits = inventory(Array.isArray(cropReply.data) && cropReply.ok ? cropReply.data : cropData?.crop ?? object(cropData?.data)?.crop, 'cId', 'amount');
        const products = inventory(productData?.product, 'id', 'num');
        const orderTypes = optionList(rule.om_type);
        const currencies = optionList(rule.om_currency);
        const day = experienceDay(now() + 10);
        // 01's numeric expiry is ignored by Shark. Its count only lives inside this pass.
        const useDesktopCount = !pluginTransport;
        const stored = useDesktopCount ? loadCount() : undefined;
        let fixedCount = stored?.day === day ? Math.max(0, integer(stored.count) ?? 0) : 0;
        for (const row of orders) {
            if (stopped)
                break;
            const level = integer(row.level);
            const readyAt = integer(row.timestamp);
            const reward = integer(rows(row.reward)[0]?.type);
            if (!level || readyAt === undefined || now() < readyAt + 5 || reward === undefined || !Array.isArray(row.condition))
                continue;
            const fixed = level === 2 || level === 4;
            const selected = orderMatches(level, reward, orderTypes, currencies);
            const items = rows(row.condition).map((condition) => {
                const type = integer(condition.type);
                return { id: integer(condition.itemid) ?? 0, count: integer(condition.num) ?? 0,
                    stock: type === 5 ? fruits : type === 81 ? products : undefined };
            });
            const enough = items.length === row.condition.length && items.every(({ stock, id, count }) => {
                const inStock = stock?.get(id);
                return inStock !== undefined && count > 0 && inStock >= count;
            });
            const limit = Boolean(rule.om_fixedlimit && fixed && fixedCount > 0);
            if (selected && enough && !limit) {
                if (await write('cgi_farm_order_commit', { level }, `提交订单 #${level}`)) {
                    committed++;
                    if (fixed) {
                        fixedCount++;
                        if (useDesktopCount)
                            saveCount({ day, count: fixedCount });
                    }
                    for (const { stock, id, count } of items)
                        if (stock)
                            stock.set(id, (stock.get(id) ?? 0) - count);
                }
                continue;
            }
            const allowRefresh = selected ? rule.om_refresh_material : rule.om_refresh_enough;
            if (allowRefresh && now() >= (integer(row.canRefreshTime) ?? 0)
                && await write('cgi_farm_order_refresh', { level }, `刷新订单 #${level}`))
                refreshed++;
        }
        let cards = Math.max(0, integer(data.freeCDTimes) ?? 0);
        if (rule.om_freecd && cards && !stopped) {
            const targets = rule.om_freecd_last ? orders.slice(-1) : orders;
            for (const row of targets) {
                if (!cards || stopped)
                    break;
                const level = integer(row.level);
                const readyAt = integer(row.timestamp);
                if (!level || readyAt === undefined)
                    continue;
                const quantity = Math.min(cards, Math.floor((readyAt - now()) / 3600));
                for (let remaining = quantity; remaining > 0; remaining--) {
                    if (!await write('cgi_farm_order_freecd', { level, num: 1 }, `订单 #${level} 使用免费刷新卡`))
                        break;
                    cards--;
                    cardsUsed++;
                }
            }
        }
        return end(`订单${orders.length}个：提交${committed}，刷新${refreshed}，免费卡${cardsUsed}，固定订单今日已提${fixedCount}`);
    }
}
