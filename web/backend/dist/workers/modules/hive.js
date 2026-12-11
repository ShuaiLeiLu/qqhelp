import { experienceInteger as integer } from '../experience.js';
import { farmShopPrivileges } from './farmShop.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchTextIsZero } from './ranchInventoryFields.js';
export function hiveRecord(value) {
    return value && typeof value === 'object' && !Array.isArray(value) ? value : undefined;
}
export function hiveQuantity(value) {
    return Math.max(0, integer(value) ?? 0);
}
export function desktopHiveHome(reply) {
    const home = !reply.ok || hiveRequestStopped(reply) ? undefined : hiveRecord(reply.data);
    return ranchTextIsZero(home?.ecode) ? home : undefined;
}
export function hiveTiming(data, config, now, vipLevel, inclusive) {
    const stamp = integer(data.stamp);
    const status = integer(data.status);
    if (!stamp || stamp < 0 || !config || (status !== 1 && status !== 2))
        return { phase: 'unknown', deadline: 0 };
    const rest = config.restSeconds - (vipLevel >= 4 ? 3600 : 0);
    const deadline = stamp + (status === 1 ? config.workSeconds : inclusive ? Math.max(0, rest) : rest);
    const due = inclusive ? now >= deadline : now > deadline;
    return { phase: status === 1 ? (due ? 'harvest' : 'work') : (due ? 'dispatch' : 'rest'), deadline };
}
function desktopBeeBoxes(data, upgradeCost) {
    const opened = Number(ranchInventoryInt64(data.level) / 5n);
    const initialCost = upgradeCost?.(1);
    const boxes = Array.from({ length: Math.min(opened, 6) }, (_, index) => ({
        id: index + 1, count: 5, level: 1, evolution: 0,
        ...(initialCost === undefined ? {} : { honeyCost: initialCost }),
    }));
    let extraPollen = 0;
    if (Array.isArray(data.beelevel)) {
        for (const item of data.beelevel) {
            const row = hiveRecord(item);
            const box = row && boxes[Number(ranchInventoryInt64(row.id)) - 1];
            if (!row || !box)
                continue;
            // 0x70cf0d overwrites the level on every matching row. A missing catalog entry leaves the previous price.
            box.level = ranchInventoryInt32(row.lv);
            box.evolution = ranchInventoryInt32(row.jinhua);
            const cost = upgradeCost?.(box.level);
            if (cost !== undefined)
                box.honeyCost = cost;
            const level = box.level >>> 0;
            if (level > 10)
                extraPollen += level > 25 ? 10 : 5;
        }
    }
    return { boxes, extraPollen };
}
export function hiveBoxes(data, plugin = false) {
    if (!plugin)
        return desktopBeeBoxes(data).boxes;
    const bees = hiveQuantity(data.level);
    const opened = Math.floor(bees / 5);
    const reported = new Map();
    if (Array.isArray(data.beelevel)) {
        for (const item of data.beelevel) {
            const box = hiveRecord(item);
            const id = integer(box?.id);
            if (id && box && !reported.has(id))
                reported.set(id, box);
        }
    }
    return Array.from({ length: 6 }, (_, index) => {
        const id = index + 1;
        const box = reported.get(id);
        return { id, count: id <= opened ? 5 : id === opened + 1 ? bees % 5 : 0,
            level: integer(box?.lv) ?? (id <= opened ? 1 : 0), evolution: hiveQuantity(box?.jinhua) };
    });
}
const hiveWork = new WeakMap();
export async function withHiveWork(cgi, run) {
    const next = (hiveWork.get(cgi) ?? Promise.resolve()).then(run);
    const tail = next.then(() => { }, () => { });
    hiveWork.set(cgi, tail);
    try {
        return await next;
    }
    finally {
        if (hiveWork.get(cgi) === tail)
            hiveWork.delete(cgi);
    }
}
export function hiveRequestStopped(reply) {
    return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
}
function helperRunning(data, now) {
    return ranchInventoryInt64(data.helperWorktime) > 0n && ranchInventoryInt64(data.helperVaildTime) > BigInt(Math.floor(now));
}
function desktopPollenCost(data) {
    return hiveQuantity(data.level) + desktopBeeBoxes(data).extraPollen;
}
function desktopFeed(data, config, restLeft, options) {
    const level = hiveQuantity(data.level);
    const roundedLeft = Math.floor(restLeft);
    if (roundedLeft <= 0 || Math.floor(config.restSeconds / roundedLeft) > Math.ceil(level / 5) + 2)
        return;
    const needed = desktopPollenCost(data);
    const free = ranchInventoryInt32(data.freeCD);
    const combined = (free + ranchInventoryInt32(data.payCD)) | 0;
    if (options.noPayFeed ? combined >= needed : options.noPayFeedButFree ? free > 0 && combined >= needed : free >= needed)
        return 'pollen';
    if (options.autoFeedHive)
        return 'coins';
}
function hiveRestKey(data) {
    return `${data.status}:${data.level}:${data.stamp}`;
}
export function desktopHiveTiming(data, config, now, vipLevel, clock) {
    const accelerated = clock?.accelerated;
    if (integer(data.status) === 2 && accelerated?.rest === hiveRestKey(data)) {
        return { phase: now > accelerated.at ? 'dispatch' : 'rest', deadline: accelerated.at };
    }
    return hiveTiming(data, config, now, vipLevel, false);
}
function hiveClockAction(input, data, vipLevel, now) {
    if (helperRunning(data, now))
        return;
    const config = input.gamedata.hiveLevel(hiveQuantity(data.level));
    const { phase, deadline } = desktopHiveTiming(data, config, now, vipLevel, input.clock);
    const action = phase === 'harvest' || phase === 'dispatch' ? phase
        : phase === 'rest' && config && !input.clock?.feedPaused ? desktopFeed(data, config, deadline - now, input.options) : undefined;
    if (!action || input.clock?.attempted === `${action}:${hiveRestKey(data)}`)
        return;
    return action;
}
export function desktopHiveDue(input) {
    const now = input.now();
    return Boolean(input.snapshot && hiveClockAction(input, input.snapshot, farmShopPrivileges(input.farmIndex, now).vipLevel, now));
}
export async function runDesktopHive(input) {
    if (!desktopHiveDue(input))
        return;
    const current = input.currentSnapshot ?? (() => input.snapshot);
    return withHiveWork(input.cgi, () => executeDesktopHive(input, current));
}
/** The full farm refresh calls the hive home before applying the configured honey and upgrade actions. */
export function refreshDesktopHive(input) {
    return withHiveWork(input.cgi, () => executeDesktopHive(input));
}
async function executeDesktopHive(input, current) {
    const { cgi, gamedata, options, farmIndex, now, onHome, onAction, clock } = input;
    const vipLevel = farmShopPrivileges(farmIndex, now()).vipLevel;
    const active = () => input.active?.() !== false;
    const canWrite = () => active() && input.canWrite?.() !== false;
    let coupon = ranchInventoryInt64(hiveRecord(farmIndex?.user)?.coupon);
    let data;
    let stopped;
    let upgradeFundsRejected = false;
    const readHome = async () => {
        if (!active())
            return;
        const reply = await cgi.getHiveIndex();
        if (!active()) {
            data = undefined;
            return;
        }
        if (hiveRequestStopped(reply))
            stopped = reply;
        data = desktopHiveHome(reply);
        if (data)
            onHome?.(data);
    };
    const config = () => data ? gamedata.hiveLevel(hiveQuantity(data.level)) : undefined;
    const write = async (action, params, label, phaseKey) => {
        if (!canWrite())
            return;
        const reply = await cgi.callNCOnce(action, params);
        if (!active())
            return;
        const result = hiveRecord(reply.data);
        const ecode = integer(result?.ecode);
        const success = ranchTextIsZero(result?.ecode);
        if (action === 'NCHiveUpgrade' && !success) {
            upgradeFundsRejected = String(result?.direction ?? '').includes('你没有足够的点券');
        }
        if (clock && phaseKey && (ecode === undefined || (reply.ok && success)))
            clock.attempted = phaseKey;
        if (action === 'NCHiveFeed' && !success && /金币不足|NOT FOUND KEY/.test(String(result?.direction ?? ''))) {
            if (clock)
                clock.feedPaused = true;
        }
        if (hiveRequestStopped(reply) || (!success && ecode === undefined))
            stopped = reply;
        if (stopped || !reply.ok || !result || !success)
            return;
        onAction(typeof label === 'function' ? label(result) : label);
        return result;
    };
    const sellHoney = async () => {
        if (stopped || !data || helperRunning(data, now()) || options.autoSellHoney !== 'sell')
            return;
        let honey = hiveQuantity(data.honey);
        const rejectedBalances = new Set();
        while (!stopped && canWrite() && honey > 0 && !rejectedBalances.has(honey)) {
            const quantity = Math.min(honey, 10_000);
            if (await write('NCHiveSale', { num: quantity }, `出售蜂蜜 ×${quantity}`)) {
                honey -= quantity;
                coupon += 40n * BigInt(quantity);
                continue;
            }
            if (stopped || !data || !canWrite())
                break;
            rejectedBalances.add(honey);
            data = { ...data, honey };
            onHome?.(data);
            // 0x70d578 reenters the hive home, which can run automatic selling on the new balance.
            await readHome();
            if (!data || helperRunning(data, now()))
                return;
            honey = hiveQuantity(data.honey);
        }
        if (data && active() && hiveQuantity(data.honey) !== honey) {
            data = { ...data, honey };
            onHome?.(data);
        }
    };
    const applyHome = async () => {
        await sellHoney();
        while (data && !stopped && canWrite() && options.autoSellHoney === 'upgrade' && !helperRunning(data, now())) {
            const first = desktopBeeBoxes(data, level => gamedata.beeUpgradeCost(level)).boxes.sort((a, b) => a.level - b.level)[0];
            const cost = first?.honeyCost;
            const honey = ranchInventoryInt32(data.honey) >>> 0;
            if (!first || cost === undefined || honey < cost)
                break;
            if (!await write('NCBeeUpgrade', { id: first.id }, `自动升级 [${first.id}] 号蜂箱 当前等级：${first.level + 1} 蜂蜜-${cost}`))
                break;
            const previousJelly = hiveQuantity(data.fwj);
            data = { ...data, honey: honey - cost };
            onHome?.(data);
            await readHome();
            const updated = data ? hiveBoxes(data).find(({ id }) => id === first.id) : undefined;
            if (!updated || (updated.level === first.level && updated.evolution === first.evolution && hiveQuantity(data?.fwj) === previousJelly))
                break;
        }
        while (data && !stopped && canWrite() && options.autoHiveUpgrade) {
            const currentTime = now();
            if (helperRunning(data, currentTime))
                break;
            const level = hiveQuantity(data.level);
            const currentConfig = config();
            if (!currentConfig || level >= options.autoHiveUpgradeLevel || !gamedata.hiveLevel(level + 1))
                break;
            const price = BigInt(currentConfig.couponCost);
            const timing = hiveTiming(data, currentConfig, currentTime, vipLevel, false);
            if (coupon < price || timing.phase !== 'work' || timing.deadline <= currentTime)
                break;
            if (!await write('NCHiveUpgrade', {}, `自动升级蜂巢 当前等级：${level + 1} 点券-${price}`)) {
                if (canWrite() && (!stopped || !hiveRequestStopped(stopped))) {
                    if (upgradeFundsRejected)
                        await input.refreshFarmWallet?.();
                    else
                        await readHome();
                }
                break;
            }
            coupon -= price;
            await readHome();
            if (!data || hiveQuantity(data.level) <= level)
                break;
        }
    };
    const recoverHome = async () => {
        if (stopped && hiveRequestStopped(stopped))
            return;
        await readHome();
        if (!stopped)
            await applyHome();
    };
    if (!current) {
        await readHome();
        await applyHome();
        return stopped;
    }
    // 0x7686b2 acts on the cached hive. Read the latest snapshot after taking the account queue.
    data = current() ?? undefined;
    if (!data || !canWrite())
        return;
    const action = hiveClockAction(input, data, vipLevel, now());
    const phaseKey = `${action}:${hiveRestKey(data)}`;
    if (action === 'harvest') {
        const harvested = await write('NCHiveHarvest', {}, (result) => {
            const bonus = hiveQuantity(result.add);
            return bonus > 0 ? `蜂巢收取蜂蜜，额外奖励 ×${bonus}` : '蜂巢收取蜂蜜';
        }, phaseKey);
        if (!harvested) {
            await recoverHome();
            return stopped;
        }
        const stamp = Number(ranchInventoryInt64(harvested.stamp));
        const honey = (ranchInventoryInt32(data.honey) + hiveQuantity(data.level) + ranchInventoryInt32(harvested.add)) >>> 0;
        data = { ...data, status: 2, stamp, honey };
        onHome?.(data);
        await sellHoney();
        return stopped;
    }
    if (action === 'pollen' || action === 'coins') {
        const fed = await write('NCHiveFeed', action === 'pollen' ? { free: 1 } : {}, action === 'pollen' ? '花粉加速蜂巢' : '金币加速蜂巢', phaseKey);
        if (fed) {
            if (clock)
                clock.accelerated = { rest: hiveRestKey(data), at: now() };
            if (action === 'pollen') {
                const freeLeft = ranchInventoryInt32(data.freeCD) - desktopPollenCost(data);
                data = { ...data, freeCD: Math.max(0, freeLeft), payCD: ranchInventoryInt32(data.payCD) + Math.min(0, freeLeft) };
            }
            onHome?.(data);
        }
        else {
            await recoverHome();
        }
    }
    else if (action === 'dispatch') {
        const dispatched = await write('NCHiveWork', {}, '派出蜜蜂', phaseKey);
        if (!dispatched) {
            await recoverHome();
            return stopped;
        }
        if (clock)
            clock.accelerated = undefined;
        data = { ...data, status: 1, stamp: Number(ranchInventoryInt64(dispatched.stamp)) };
        onHome?.(data);
    }
    return stopped;
}
