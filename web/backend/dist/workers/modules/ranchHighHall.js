import { RANCH_FEED_COINS_THEN_COUPONS } from '../../config.js';
import { isRetryableError } from '../../qq/cgi.js';
import { desktopJsonKeyHash } from '../../qq/desktopJsonKey.js';
import { desktopRanchDay, ranchServerTimestampDay } from './ranchProducts.js';
import { experienceInteger as integer } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64 } from './ranchInventoryFields.js';
function record(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
function rows(value) {
    return Array.isArray(value) ? value.map(record) : [];
}
function highReceipt(reply) {
    const body = record(reply.data);
    if (!body || reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil
        || reply.httpStatus || body.errorContent === '请重新登录' || isRetryableError(body))
        return;
    if (reply.ok || Number(body.ecode ?? body.errorCode) < 0)
        return body;
}
export function ranchHighConfirmed(reply) {
    return ranchInventoryInt64(highReceipt(reply)?.code) === 1n;
}
/** 0x69F248 builds the hall from occupied feedListJson slots, with the original ordinal. */
export function ranchHighSlots(home) {
    const animals = rows(home.animalJson);
    const tools = rows(home.toolJson);
    return rows(home.feedListJson).flatMap((row, ordinal) => {
        if (!row || ranchInventoryInt64(row.aid) === 0n)
            return [];
        const aid = ranchInventoryInt32(row.aid);
        const speciesId = BigInt(aid);
        const animal = animals.find(item => item && ranchInventoryInt64(item.aid) === speciesId);
        const tool = tools.find(item => item && ranchInventoryInt64(item.tid) === speciesId);
        return [{
                aid, index: (ordinal & 0xff) + 1, status: ranchInventoryInt32(row.status) & 0xff,
                stamp: row.stamp == null ? undefined : Number(ranchInventoryInt64(row.stamp)),
                stars: ranchInventoryInt32(animal?.stars) & 0xff,
                stock: Array.isArray(home.toolJson) ? ranchInventoryInt32(tool?.num) : undefined,
            }];
    });
}
const hallManagement = new WeakMap();
function readHallManagement(home, now) {
    return ranchInventoryInt64(home.helperWorkTime) > 0n && highDaysRemaining(Number(ranchInventoryInt64(home.helperVailTime)), now) > 0;
}
/** 0x69f725 stores the management flag while processing a confirmed own hall. */
export function rememberRanchHighManagement(home, now) {
    hallManagement.set(home, readHallManagement(home, now));
}
export function ranchHighManaged(home, now) {
    return hallManagement.get(home) ?? readHallManagement(home, now);
}
// The hall stores both VIP counters as signed 32-bit subtraction results.
function highRemaining(limit, used) {
    return (limit - ranchInventoryInt32(used)) | 0;
}
function highDaysRemaining(stamp, now) {
    return ranchServerTimestampDay(stamp) - desktopRanchDay(now);
}
function highToolsNeeded(stamp, now, secondsPerTool) {
    const seconds = Math.trunc(Math.abs(highDaysRemaining(stamp, now)) * 86400);
    return Math.ceil(seconds / secondsPerTool);
}
/** 0x6B3D90 requests a new home for a due slot or an affordable first-slot acceleration. */
export function ranchHighNeedsRefresh(home, now, options, animal, vip) {
    if (!options.autoFeedHigh || ranchHighManaged(home, now))
        return false;
    const slots = ranchHighSlots(home);
    if (slots.some(({ aid, status, stamp }) => animal(aid) && status === 1 && stamp !== undefined && stamp > 0 && highDaysRemaining(stamp, now) <= 0))
        return true;
    const first = slots[0];
    if (!options.autoHighTool || first?.status !== 1 || first.stamp === undefined || highDaysRemaining(first.stamp, now) <= 0)
        return false;
    const info = animal(first.aid);
    if (!info)
        return false;
    const needed = highToolsNeeded(first.stamp, now, info.secondsPerTool);
    if (!(needed > 0 && needed <= 0x7fffffff))
        return false;
    return Boolean((vip && highRemaining(vip.speedups, home.vipFree) > 0) || ranchInventoryInt32(home.cuihuaji) >= needed);
}
function highActionsAllowed(ctx, fallback) {
    const own = ctx.currentOwnHall ? ctx.currentOwnHall() : fallback;
    return own !== null && !ranchHighManaged(own, ctx.now());
}
function highFeedPaymentTypes(mode) {
    switch (mode) {
        case '金币购买饲料': return [5];
        case '点券购买饲料': return [1];
        case RANCH_FEED_COINS_THEN_COUPONS: return [5, 1];
        default: return [];
    }
}
function highFeedRejected(reply) {
    const body = highReceipt(reply);
    if (!body)
        return false;
    const code = integer(body?.code);
    return code === 0 || (code !== undefined && code < 0) || (code === undefined && (integer(body?.ecode ?? body?.errorCode) ?? 0) < 0);
}
/** 0x6AF230 runs the self hall before 0x69F8CA sells the snapshot's finished products. */
export async function runRanchHighHall(ctx, home, options) {
    const changedSlots = new Set();
    const paymentTypes = highFeedPaymentTypes(options.highFeedBuyMode);
    for (let pass = 0; pass < 12; pass++) {
        if (!highActionsAllowed(ctx, home))
            return true;
        const slots = ranchHighSlots(home);
        let free = ctx.vipLimits ? highRemaining(ctx.vipLimits.speedups, home.vipFree) : 0;
        let tools = ranchInventoryInt32(home.cuihuaji);
        let refresh = false;
        let continueSlots = false;
        for (const [position, { aid, index, status, stamp, stock }] of slots.entries()) {
            const animal = ctx.animal(aid);
            if (!animal)
                continue;
            const key = `${index}:${aid}`;
            if (status === 1 && stamp !== undefined && stamp > 0 && highDaysRemaining(stamp, ctx.now()) <= 0) {
                if (changedSlots.has(`harvest:${key}:${stamp}`) || !highActionsAllowed(ctx, home))
                    continue;
                changedSlots.add(`harvest:${key}:${stamp}`);
                const reply = await ctx.cgi.mcHighHarvest(aid, index);
                if (!ctx.check(reply))
                    return false;
                refresh = true;
                if (ranchHighConfirmed(reply)) {
                    continueSlots = true;
                    const body = record(reply.data);
                    const count = ranchInventoryInt32(body?.add);
                    ctx.note('大厅收获', `收获[${animal.name}]副产品成功  ${animal.cubName}×${count}  金钻+${Math.imul(animal.cubPrice, count)}  经验+${ranchInventoryInt64(body?.exp)}`);
                }
                continue;
            }
            let end = stamp;
            let fed = false;
            if (status === 0 && options.autoFeedHigh && stock !== undefined && !changedSlots.has(`feed:${key}`)) {
                changedSlots.add(`feed:${key}`);
                if (stock < 1) {
                    let remaining = stock;
                    for (const type of paymentTypes) {
                        if (!highActionsAllowed(ctx, home))
                            break;
                        const bought = await ctx.cgi.callMCOnce('BuyHighFeed', { id: aid, num: 1, type });
                        if (!(ctx.checkPurchase ?? ctx.check)(bought))
                            return false;
                        refresh = true;
                        // 0x69fe90 searches for 不 before reading code; the current hall round can finish after pausing.
                        const stopForFeed = bought.raw?.includes('不');
                        if (stopForFeed)
                            ctx.pauseForFeed?.();
                        if (!stopForFeed && ranchHighConfirmed(bought)) {
                            remaining++;
                            continueSlots = true;
                            const cost = type === 5 ? `金币-${animal.feedCoins}` : `点券-${animal.feedCoupons}`;
                            ctx.note('大厅购买饲料', `购买[${animal.name}]饲料×1  ${cost}`);
                            if (remaining > 0)
                                break;
                            continue;
                        }
                        if (!highFeedRejected(bought))
                            break;
                    }
                    if (remaining < 1)
                        continue;
                }
                if (!highActionsAllowed(ctx, home))
                    continue;
                const reply = await ctx.cgi.mcHighFeed(aid, index);
                if (!ctx.check(reply))
                    return false;
                refresh = true;
                if (!ranchHighConfirmed(reply))
                    continue;
                fed = true;
                continueSlots = true;
                end = Number(ranchInventoryInt64(record(reply.data)?.stamp));
                ctx.note('大厅喂养', `喂养[${animal.name}]成功  ${animal.feedName}-1`);
            }
            if (position !== 0 || (status !== 1 && !fed) || end === undefined || end <= 0)
                continue;
            const now = ctx.now();
            if (!fed && highDaysRemaining(end, now) <= 0)
                continue;
            if (!(options.autoHighTool || (fed && free > 0)) || changedSlots.has(`speed:${key}:${end}`))
                continue;
            const num = highToolsNeeded(end, now, animal.secondsPerTool);
            if (!(num > 0 && num <= 0x7fffffff) || (free <= 0 && num > tools) || !highActionsAllowed(ctx, home))
                continue;
            changedSlots.add(`speed:${key}:${end}`);
            const reply = await ctx.cgi.callMCOnce('HighUseTool', { aid, index, num });
            if (!ctx.check(reply))
                return false;
            refresh = true;
            if (ranchHighConfirmed(reply)) {
                if (free > 0) {
                    free--;
                    ctx.note('大厅加速', '牧场VIP免费加速高级动物成功');
                }
                else {
                    tools -= num;
                    ctx.note('大厅加速', `使用魔力棒加速[${animal.name}] 魔力棒-${num}`);
                }
            }
        }
        if (options.autoSaleHigh) {
            for (const row of rows(home.cubJson)) {
                if (!row || ranchInventoryInt64(row.num) <= 0n)
                    continue;
                const id = ranchInventoryInt32(row.aid);
                const num = ranchInventoryInt32(row.num);
                const animal = id ? ctx.animal(id) : undefined;
                if (!animal || num <= 0 || !highActionsAllowed(ctx, home))
                    continue;
                const reply = await ctx.cgi.callMCOnce('SaleHigh', { id, num });
                if (!ctx.check(reply))
                    return false;
                refresh = true;
                if (ranchHighConfirmed(reply))
                    ctx.note('大厅出售', `卖出[${animal.cubName}]×${num} 成功  金钻+${Math.imul(animal.cubPrice, num)}`);
            }
        }
        if (!refresh || !ctx.refresh)
            return true;
        const result = await ctx.refresh();
        if (!ctx.check(result))
            return false;
        const latest = record(result.data);
        if (!continueSlots || !ranchHighConfirmed(result) || !latest)
            return true;
        home = latest;
    }
    return true;
}
export function ranchHighHelpQuota(home, vip) {
    return Math.max(0, highRemaining(vip?.helps ?? 5, home.helptimes));
}
/** 0x6AF6AC enumerates highanimal before matching each QQ against the roster. */
export function ranchHighHelpCandidates(reply) {
    if (!reply.ok || reply.authExpired)
        return [];
    let value = record(reply.data)?.highanimal;
    if (typeof value === 'string') {
        try {
            value = JSON.parse(value);
        }
        catch {
            return [];
        }
    }
    const candidates = Object.entries(record(value) ?? {}).flatMap(([key, flag]) => {
        const id = ranchInventoryInt64(key);
        if (id <= 0n || ranchInventoryInt64(flag) !== 1n)
            return [];
        const qq = Number.isSafeInteger(Number(id)) ? Number(id) : id.toString();
        return [{ qq, key, hash: desktopJsonKeyHash(key) }];
    });
    // The native tree iterator visits higher hashes first, then lower UTF-16 keys on a collision.
    candidates.sort((a, b) => b.hash - a.hash || Number(a.key > b.key) - Number(a.key < b.key));
    return candidates.map(({ qq }) => qq);
}
export async function runRanchHighFriends(ctx, own, friends, allowHelp) {
    const latest = ctx.currentOwnHall ? ctx.currentOwnHall() : own;
    if (!latest)
        return true;
    let quota = ranchHighHelpQuota(latest, ctx.vipLimits);
    if (!quota || !friends.length)
        return true;
    const reply = await ctx.cgi.callMC('GetMCHelp', { uidlist: friends.map(({ uid }) => uid).join(','), optflag: 4, expflag: 0 });
    if (!ctx.check(reply))
        return false;
    for (const qq of ranchHighHelpCandidates(reply)) {
        for (const friend of friends) {
            if (quota <= 0)
                return true;
            if (String(qq) !== String(friend.exactQq ?? friend.qq))
                continue;
            const detail = await ctx.cgi.getPastureHighAnimals(friend.uid, qq);
            if (!ctx.check(detail))
                return false;
            const hall = record(detail.data);
            if (!ranchHighConfirmed(detail) || !hall || allowHelp?.(friend) === false)
                continue;
            // 0x69f9ce checks quota before the slot loop. 0x6a091e checks delegation at each write.
            for (const { aid, index, status, stamp } of ranchHighSlots(hall)) {
                const animal = ctx.animal(aid);
                if (status !== 1 || stamp === undefined || highDaysRemaining(stamp, ctx.now()) <= 0 || !animal)
                    continue;
                if (!highActionsAllowed(ctx, own))
                    continue;
                const help = await ctx.cgi.callMCOnce('HelpHigh', { uId: friend.uid, aid, index, uin: qq });
                quota--;
                if (!ctx.check(help))
                    return false;
                if (ranchHighConfirmed(help))
                    ctx.note('大厅抚摸', `在 【${friend.nick}】 的饲养大厅  抚摸[${animal.name}]成功  牧草+100`);
                else if (ranchInventoryInt64(highReceipt(help)?.ecode) === -101n)
                    quota = 0;
            }
        }
    }
    return true;
}
/** 0x76743C and 0x6B9D73 request one five-can bundle. */
export async function buyRanchGoldCans(cgi) {
    return cgi.callMCOnce('BuyHighFeed', { id: 1, num: 1, type: 6 });
}
