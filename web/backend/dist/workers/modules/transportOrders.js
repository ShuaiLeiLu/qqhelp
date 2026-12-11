import { desktopDescendingLevels } from '../../qq/gamedata.js';
import { experienceInteger as integer, experienceReply } from '../experience.js';
import { workshopQuantities } from './workshop.js';
import { ranchInventoryInt32, ranchOptionalInt32, ranchOptionalInt64, ranchTextIsZero } from './ranchInventoryFields.js';
function record(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
export function transportHomeData(reply) {
    const data = record(reply.data);
    if (reply.ok && !transportReadStopped(reply) && ranchTextIsZero(data?.ecode) && Array.isArray(data?.info))
        return data;
}
/** A confirmed order home starts with zeroed +0x28 flags. The transport worker updates them. */
export class TransportOrderDemandCache {
    sequence = 0;
    applied = 0;
    current;
    get home() { return this.current?.home; }
    reset() {
        this.applied = ++this.sequence;
        this.current = undefined;
    }
    async read(cgi) {
        const request = ++this.sequence;
        const home = await cgi.getOrderIndex();
        if (request > this.applied && transportHomeData(home)) {
            this.applied = request;
            this.current = { home, ready: new Set() };
        }
        return home;
    }
    readyLevels(home) {
        const slots = this.readySlots(home);
        if (slots)
            return new Set(parseTransportOrders(transportHomeData(home)?.info)
                .filter(order => slots.has(order.slot)).map(order => order.level));
    }
    readySlots(home) {
        if (this.current?.home === home)
            return new Set(this.current.ready);
    }
    recordReadiness(home, level, ready, slot) {
        if (this.current?.home !== home || ready === undefined)
            return;
        slot ??= parseTransportOrders(transportHomeData(home)?.info).find(order => order.level === level)?.slot;
        if (slot === undefined)
            return;
        if (ready)
            this.current.ready.add(slot);
        else
            this.current.ready.delete(slot);
    }
}
function transportOrderItems(conditions) {
    if (!Array.isArray(conditions))
        return;
    const items = [];
    for (const raw of conditions) {
        const item = record(raw);
        const type = ranchOptionalInt32(item?.type);
        const id = ranchOptionalInt32(item?.itemid);
        const count = ranchOptionalInt32(item?.num);
        if (type === undefined || id === undefined || id <= 0 || count === undefined || count <= 0)
            return;
        items.push({ type, id, count });
    }
    return items;
}
export function transportHomeReward(rewards, homeLevel) {
    const first = Array.isArray(rewards) ? record(rewards[0]) : undefined;
    if (!first)
        return;
    const base = ranchInventoryInt32(first.num);
    const extraLevels = Math.max(0, ranchInventoryInt32(homeLevel) - 1);
    return { type: ranchInventoryInt32(first.type), base,
        bonus: Math.trunc(Math.imul(Math.imul(base, extraLevels), 10) / 100) };
}
function transportTimestamp(value) {
    const seconds = ranchOptionalInt64(value);
    if (seconds !== undefined)
        return Number(seconds);
}
export function transportMenuOrder(raw) {
    const row = record(raw);
    const level = ranchOptionalInt32(row?.level);
    if (!row || level === undefined || level < 1)
        return;
    const readyAt = transportTimestamp(row.timestamp);
    const refreshAt = transportTimestamp(row.canRefreshTime);
    const items = transportOrderItems(row.condition);
    const rewardType = Array.isArray(row.reward) ? ranchOptionalInt32(record(row.reward[0])?.type) : undefined;
    const signature = JSON.stringify([level, readyAt, refreshAt,
        Array.isArray(row.condition) ? row.condition.map(item => [ranchOptionalInt32(item?.type), ranchOptionalInt32(item?.itemid), ranchOptionalInt32(item?.num)]) : null,
        Array.isArray(row.reward) ? row.reward.map(item => [ranchOptionalInt32(item?.type), ranchOptionalInt32(item?.itemid), ranchOptionalInt32(item?.num)]) : null,
    ]);
    return { row, level, readyAt, refreshAt, signature, items, rewardType };
}
export function transportRefreshCards(data) {
    return {
        free: Math.max(0, ranchInventoryInt32(data.freeCDTimes)),
        paid: Math.max(0, ranchInventoryInt32(data.CDTool)),
    };
}
/** 0x71fb28 walks home slots backward, even if their goods are unavailable. */
export function orderFruitLevels(rows, selected) {
    if (!Array.isArray(rows))
        return [];
    const levels = [];
    for (let i = rows.length - 1; i >= 0; i--) {
        const level = ranchOptionalInt32(record(rows[i])?.level);
        if (level !== undefined && level <= rows.length && selected.has(level))
            levels.push(level);
    }
    return levels;
}
export function parseTransportOrders(rows) {
    if (!Array.isArray(rows))
        return [];
    const orders = [];
    for (const [slot, raw] of rows.entries()) {
        const row = record(raw);
        const level = ranchOptionalInt32(row?.level);
        if (!row || level === undefined || level < 1 || level > 8)
            continue;
        const items = transportOrderItems(row.condition);
        if (!items)
            continue;
        const reward = Array.isArray(row.reward) ? record(row.reward[0]) : undefined;
        orders.push({ slot, level, reward: ranchOptionalInt32(reward?.type), rewardCount: ranchOptionalInt32(reward?.num) ?? 0,
            readyAt: transportTimestamp(row.timestamp), refreshAt: transportTimestamp(row.canRefreshTime), items });
    }
    return orders.reverse();
}
export function selectedTransportOrderLevels(options) {
    const chosen = [false, options.autoCommit1, options.autoCommit24, options.autoCommit3, options.autoCommit24,
        options.autoCommit5, options.autoCommit6, options.autoCommit7, options.autoCommit8];
    return new Set(chosen.flatMap((enabled, level) => enabled ? [level] : []));
}
export function transportOrderAllowed(order, options, account) {
    const mode = options.autoCommitFlyId;
    if (mode.includes('所有'))
        return true;
    const rewardName = order.reward === 39 ? '点券' : order.reward === 6 ? '金币' : order.reward === 30 ? '经验' : '';
    if (!rewardName || !mode.includes(rewardName))
        return false;
    const { gamedata, farmLevel, workshopLevel, workshopLocked } = account;
    if (order.level >= 6 && options.noWorkOrder) {
        // 0x7132ac: crop sale / 4 rounded down to tenths, and product sale_coupon.
        const valuation = order.items.reduce((sum, { type, id, count }) => {
            if (type === 5)
                return sum + count * Math.floor((gamedata.crop(id)?.sellPrice ?? 0) * 2.5);
            if (type === 81)
                return sum + 10 * Math.imul(count, gamedata.recipe(id)?.sellPrice ?? 0);
            return sum;
        }, 0);
        const threshold = (order.level - 4) * 1000;
        if (valuation > 0) {
            const reward = order.rewardCount;
            const good = order.reward === 39
                ? (reward >= threshold && 100 * reward >= 14 * valuation) || 100 * reward >= 15 * valuation
                : valuation >= threshold * 10;
            if (!good)
                return false;
        }
    }
    const farmCanUse = (id) => farmLevel === undefined || farmLevel <= 0 || (gamedata.crop(id)?.level ?? 0) <= farmLevel;
    return order.items.every(({ type, id }) => {
        if (type === 5)
            return farmCanUse(id);
        if (type !== 81)
            return true;
        if (workshopLocked)
            return false;
        const recipe = gamedata.recipe(id);
        return (workshopLevel === undefined || workshopLevel <= 0 || !recipe || recipe.level <= workshopLevel)
            && (recipe?.materials?.every((material) => farmCanUse(material.id)) ?? true);
    });
}
export function transportFruitInventory(...groups) {
    const fruits = new Map();
    for (const rows of groups) {
        for (const entry of rows) {
            const row = record(entry);
            const id = ranchInventoryInt32(row?.cId ?? row?.id);
            const amount = ranchInventoryInt32(row?.amount ?? row?.num);
            if (id <= 0 || amount <= 0 || fruits.has(id))
                continue;
            fruits.set(id, amount);
        }
    }
    return fruits;
}
function fruitRequirements(items) {
    const needed = new Map();
    const prior = new Map();
    for (const { type, id, count } of items) {
        const total = (prior.get(id) ?? 0) + count;
        prior.set(id, total);
        if (type === 5)
            needed.set(id, total);
    }
    return needed;
}
/** 0x716d90 checks cumulative fruit rows and checks each finished-product row individually. */
export function transportOrderGoodsReady(items, rewardType, stock) {
    if (!items || rewardType === undefined)
        return undefined;
    if (rewardType !== 6 && rewardType !== 30 && rewardType !== 39)
        return false;
    const { fruits, products } = stock;
    const needed = fruitRequirements(items);
    const productRows = items.filter(({ type }) => type === 81);
    if (fruits && [...needed].some(([id, count]) => (fruits.get(id) ?? 0) < count))
        return false;
    if (products && productRows.some(({ id, count }) => (products.get(id) ?? 0) < count))
        return false;
    return (needed.size > 0 && !fruits) || (productRows.length > 0 && !products) ? undefined : true;
}
export function transportReadStopped(reply) {
    return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
}
export async function readTransportFruits(cgi, warehouseCatalog) {
    const ordinary = await cgi.getUserCrop();
    if (transportReadStopped(ordinary))
        return { stopped: ordinary };
    const purchased = await cgi.getUserCrop(false, 1);
    if (transportReadStopped(purchased))
        return { stopped: purchased };
    const a = experienceReply(ordinary)?.crop;
    const b = experienceReply(purchased)?.crop;
    if (!Array.isArray(a) || !Array.isArray(b))
        return {};
    if (!warehouseCatalog)
        return { stock: transportFruitInventory(a, b) };
    return { stock: sortedTransportFruitInventory(warehouseCatalog, a, b) };
}
/** 0x6ff314 sorts both warehouses together before 0x7087d8 selects the first positive row. */
export function sortedTransportFruitInventory(catalog, ...groups) {
    const rows = groups.flatMap(group => group.flatMap((entry) => {
        const row = record(entry);
        const id = ranchInventoryInt32(row?.cId ?? row?.id);
        return id <= 0 ? [] : [{ id, amount: row?.amount ?? row?.num, level: catalog.crop(id)?.level ?? 0 }];
    }));
    return transportFruitInventory(desktopDescendingLevels(rows));
}
// 0x714db4: one card advances an hour, with up to thirty minutes of overshoot for an automatic request.
export function transportCardCount(remaining, free, paid, allowOvershoot = false) {
    const count = Math.max(0, Math.min(free + paid, Math.ceil(remaining / 3600)));
    if (!count || allowOvershoot)
        return count;
    return count > free || count * 3600 - remaining >= 1800 ? count - 1 : count;
}
export function transportWriteResult(reply) {
    const raw = record(reply.data)?.ecode;
    if (ranchTextIsZero(raw))
        return reply.ok ? 'success' : undefined;
    const code = integer(raw);
    if (code !== undefined && code !== -10000)
        return 'rejected';
}
export async function runTransportOrders(input) {
    const { cgi, options, account, onAction, orderDemand } = input;
    const readHome = () => orderDemand?.read(cgi) ?? cgi.getOrderIndex();
    let products = input.products && new Map(input.products);
    const levels = selectedTransportOrderLevels(options);
    let home = input.home ?? await readHome();
    if (transportReadStopped(home))
        return home;
    let data = transportHomeData(home);
    let orders = parseTransportOrders(data?.info);
    let loaded = Array.isArray(data?.info) ? data.info.length : 0;
    const candidates = orders.filter((order) => levels.has(order.level) && order.level <= loaded);
    let fruits;
    if (candidates.some((order) => order.items.some(({ type }) => type === 5) && transportOrderAllowed(order, options, account))) {
        const read = await readTransportFruits(cgi, account.gamedata);
        if (read.stopped)
            return read.stopped;
        fruits = read.stock;
    }
    const reloadHome = async (stock) => {
        home = await readHome();
        if (transportReadStopped(home))
            return home;
        data = transportHomeData(home);
        orders = parseTransportOrders(data?.info);
        loaded = Array.isArray(data?.info) ? data.info.length : 0;
        if (data && Array.isArray(data.info))
            input.onOrders?.(data, stock);
    };
    const eligibleStock = (order) => {
        if (!transportOrderGoodsReady(order.items, order.reward, { fruits, products }))
            return false;
        const needed = fruitRequirements(order.items);
        return !orders.some((higher) => higher.level > order.level && higher.level <= loaded
            && levels.has(higher.level) && transportOrderAllowed(higher, options, account)
            && Array.from(fruitRequirements(higher.items)).some(([id, count]) => needed.has(id)
                && (fruits?.get(id) ?? 0) < count + (needed.get(id) ?? 0)));
    };
    const reloadAfterCommit = async (committed) => {
        const read = await readTransportFruits(cgi, account.gamedata);
        if (read.stopped)
            return read.stopped;
        fruits = read.stock;
        if (input.refreshProducts) {
            const stock = await input.refreshProducts();
            if (stock.stopped)
                return stock.stopped;
            products = stock.rows && !stock.uncertain ? workshopQuantities(stock.rows) : undefined;
        }
        else {
            for (const { id, count, type } of committed?.items ?? []) {
                if (type === 81 && products)
                    products.set(id, (products.get(id) ?? 0) - count);
            }
        }
        return reloadHome({ fruits, products });
    };
    // 0x714510 scans from the last order and ends the pass after an action triggers a refresh.
    for (const { level, slot } of orders) {
        let order = orders.find((entry) => entry.slot === slot && entry.level === level);
        if (!order || level > loaded || !order.reward || !order.items.length)
            continue;
        orderDemand?.recordReadiness(home, level, transportOrderGoodsReady(order.items, order.reward, { fruits, products }), slot);
        if (!levels.has(level) || order.readyAt === undefined)
            continue;
        const allowed = transportOrderAllowed(order, options, account);
        const refreshAt = order.refreshAt === undefined ? undefined : Math.max(order.readyAt, order.refreshAt);
        if (allowed && !eligibleStock(order))
            continue;
        const now = input.now();
        if (!allowed && refreshAt !== undefined && now > refreshAt) {
            const cancelled = await cgi.callNCOnce('NCOrderCancel', { level });
            const result = transportWriteResult(cancelled);
            if (transportReadStopped(cancelled) || result === undefined)
                return cancelled;
            if (result === 'success')
                onAction('cancel', level);
            return reloadHome();
        }
        const until = allowed ? order.readyAt : refreshAt;
        if (until === undefined)
            continue;
        const { free, paid } = transportRefreshCards(data ?? {});
        const event = !allowed && Boolean(input.refreshEventActive?.(now));
        const count = allowed
            ? (options.autoUseFlyTool ? transportCardCount(until - now, free, options.autoUseFlyToolEdt === '免费和付费刷新卡' ? paid : 0) : 0)
            : (options.autoFreshFlyEdt === '用免费刷新卡加速' ? transportCardCount(until - now, free, event ? paid : 0, event) : 0);
        let usedCards = false;
        if (count > 0) {
            const cooled = await cgi.callNCOnce('NCOrderFreeCD', { level, num: count });
            const result = transportWriteResult(cooled);
            if (transportReadStopped(cooled) || result === undefined)
                return cooled;
            if (result === 'success') {
                usedCards = true;
                onAction('cards', level, count);
                if (!allowed)
                    return reloadHome();
                order = { ...order, readyAt: until - count * 3600 };
            }
            else {
                // 0x7153dc reads the home on a card rejection before control returns to the scan.
                const stopped = await reloadHome();
                if (stopped)
                    return stopped;
                order = orders.find((entry) => entry.slot === slot && entry.level === level);
                if (!allowed || !order || !transportOrderAllowed(order, options, account) || !eligibleStock(order))
                    continue;
            }
        }
        if (!allowed || order.readyAt === undefined || input.now() < order.readyAt) {
            // Even when there was no commit, 0x714677 propagates the card-success flag to the stock refresh.
            if (usedCards)
                return reloadAfterCommit();
            continue;
        }
        const committed = await cgi.callNCOnce('NCOrderCommit', { level });
        const result = transportWriteResult(committed);
        if (transportReadStopped(committed))
            return committed;
        if (result === undefined && !usedCards)
            return committed;
        if (result === 'success')
            onAction('commit', level);
        return reloadAfterCommit(result === 'success' ? order : undefined);
    }
}
