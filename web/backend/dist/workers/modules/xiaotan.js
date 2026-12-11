import { setTimeout as delay } from 'node:timers/promises';
import { STALL_CROP_WAREHOUSE } from '../../qq/cgi.js';
import { experienceInteger as integer } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchTextEquals, ranchTextIsZero } from './ranchInventoryFields.js';
import { stallWriteData } from './xiaotanSales.js';
import { workshopOrderLevelAllowed, workshopRate, workshopRecipeOrderLevelAllowed, workshopStockTarget } from './workshop.js';
import { orderFruitLevels, parseTransportOrders, selectedTransportOrderLevels, sortedTransportFruitInventory, transportOrderAllowed } from './transportOrders.js';
function record(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
function positiveId(value) {
    if (typeof value === 'string' && /^[1-9]\d*$/.test(value))
        return value;
    if (typeof value === 'number' && Number.isSafeInteger(value) && value > 0)
        return String(value);
}
function configuredIds(input) {
    return String(input ?? '').split(/[\s,，、/;|]+/).filter((value) => positiveId(value));
}
function ids(input) {
    return new Set(configuredIds(input));
}
function replyObject(reply) {
    const data = stallWriteData(reply);
    return reply.ok && ranchTextIsZero(data?.ecode) ? data : undefined;
}
function currencyAllowed(setting, currency) {
    return setting === '任意' || (setting === '点券' && currency === 1) || (setting === '金币' && currency === 0);
}
function orderedStallFriends(roster, reply) {
    const status = record(replyObject(reply)?.xiaotanList);
    if (!status)
        return [];
    const friends = roster.map((friend) => {
        const stall = record(status[friend.qq]);
        return { friend, level: integer(stall?.level) ?? 0, ready: integer(stall?.flag) === 1 };
    });
    // 0x720060 exchanges positions as it scans the rest of the array.
    for (let index = 0; index < friends.length - 1; index++) {
        for (let other = index + 1; other < friends.length; other++) {
            if (friends[other].level <= friends[index].level)
                continue;
            const prior = friends[index];
            friends[index] = friends[other];
            friends[other] = prior;
        }
    }
    return friends.flatMap(({ friend, ready }) => ready ? [friend] : []);
}
/** 0x67a2ad–0x67a30e builds both purchase lists from the flagged native crop catalog. */
export function stallPurchaseFruitRows(gamedata, stock) {
    return [...gamedata.crops]
        .sort((a, b) => (a.nativeCatalogIndex ?? Number.MAX_SAFE_INTEGER) - (b.nativeCatalogIndex ?? Number.MAX_SAFE_INTEGER))
        .flatMap((crop) => {
        const tags = gamedata.cropShopTags(crop.id);
        return tags.order || tags.work ? [{ id: crop.id, name: crop.name, level: crop.level ?? 0,
                ...tags, quantity: stock ? stock.get(crop.id) ?? 0 : null }] : [];
    });
}
function lowestStockFruit(input) {
    const { fruitLevels, gamedata, fruits } = input;
    let best;
    let minimum = 0x7fff_ffff;
    // 0x71fb28 scans enabled orders backward and their fruits in XML order. A missing
    // fruit supplies an initial candidate while the minimum tracks quantities in stock.
    for (const level of fruitLevels) {
        for (const id of gamedata.orderFruits(level)) {
            const amount = fruits.get(id);
            if (amount === undefined) {
                best ??= id;
            }
            else if (amount < minimum) {
                best = id;
                minimum = amount;
            }
        }
    }
    if (best !== undefined)
        return best;
    // The global catalog is only consulted if no order supplied a candidate.
    for (const { id } of stallPurchaseFruitRows(gamedata)) {
        const amount = fruits.get(id);
        if (amount === undefined) {
            best = id;
        }
        else if (amount < minimum) {
            best = id;
            minimum = amount;
        }
    }
    return best;
}
function shortageCandidates(input) {
    const { options, gamedata, fruits, products, owned, orders, loadedOrders, farmLevel, coupons } = input;
    const wanted = ids(options.xtAdCrops);
    const levels = selectedTransportOrderLevels(options);
    const { level: workshopLevel, locked: workshopLocked } = input.workshopAccess;
    const canBuyIngredient = (id) => (coupons ?? 0) >= 1000 || (gamedata.crop(id)?.seedCouponPrice ?? 0) < 1;
    const eligibleRecipe = (r) => Boolean(r?.materials?.length && workshopLevel !== undefined &&
        r.level <= workshopLevel && (owned?.has(r.id) || (r.buyCoupon !== undefined && coupons !== undefined && r.buyCoupon <= coupons)));
    const addMissingRecipeFruits = (recipe) => {
        const required = new Map();
        for (const { id, count } of recipe.materials ?? [])
            required.set(id, (required.get(id) ?? 0) + count);
        for (const [id, count] of required)
            if (canBuyIngredient(id) && (fruits.get(id) ?? 0) < count)
                wanted.add(String(id));
    };
    // 0x71ea80 builds the order list from the enabled, currently loaded orders.
    for (const order of orders) {
        const forOrders = options.xtBuyOrder && order.level <= loadedOrders && levels.has(order.level);
        const forWorkshop = options.xtBuyWork && !workshopLocked && options.workStrategy.includes('库存')
            && workshopOrderLevelAllowed(order.level, loadedOrders, options.forZjOrder);
        if (!forOrders && !forWorkshop)
            continue;
        if (!transportOrderAllowed(order, options, { gamedata, farmLevel, workshopLevel, workshopLocked }))
            continue;
        const missingOrderFruits = new Map();
        for (const item of order.items) {
            if (item.type === 5) {
                missingOrderFruits.set(item.id, (missingOrderFruits.get(item.id) ?? 0) + item.count);
                continue;
            }
            if (item.type !== 81 || !products || (products.get(item.id) ?? 0) >= item.count)
                continue;
            const recipe = gamedata.recipe(item.id);
            if (eligibleRecipe(recipe))
                addMissingRecipeFruits(recipe);
        }
        if (forOrders) {
            for (const [id, count] of missingOrderFruits) {
                if (canBuyIngredient(id) && (fruits.get(id) ?? 0) < count)
                    wanted.add(String(id));
            }
        }
    }
    // 0x71f188 uses the configured processing strategy and the current recipe and product data.
    if (options.xtBuyWork && !workshopLocked) {
        if (options.workStrategy.includes('打钩')) {
            const selected = gamedata.recipe(ranchInventoryInt32(options.workSelectedRecipeId));
            if (selected?.materials)
                addMissingRecipeFruits(selected);
        }
        else {
            const recipes = gamedata.workRecipes().filter(eligibleRecipe);
            if (options.workStrategy.includes('最赚点券')) {
                let best;
                let rate = 0;
                for (const recipe of recipes.reverse()) {
                    const candidateRate = workshopRate(recipe) ?? 0;
                    if (candidateRate > rate) {
                        best = recipe;
                        rate = candidateRate;
                    }
                }
                if (best)
                    addMissingRecipeFruits(best);
            }
            else if (products) {
                const target = workshopStockTarget(options.workStockTarget);
                for (const recipe of recipes) {
                    if ((products.get(recipe.id) ?? 0) < target && workshopRecipeOrderLevelAllowed(recipe, loadedOrders, options.forZjOrder)) {
                        addMissingRecipeFruits(recipe);
                    }
                }
            }
        }
    }
    if (options.xtBuyLeast) {
        const best = lowestStockFruit(input);
        if (best !== undefined)
            wanted.add(String(best));
    }
    return wanted;
}
function offers(data) {
    if (!Array.isArray(data.shelf))
        return [];
    return data.shelf.flatMap((raw, shelf) => {
        const row = record(raw);
        if (integer(row?.status) !== 1)
            return [];
        const info = record(row?.saleInfo);
        const id = positiveId(info?.saleItemid);
        const currency = integer(info?.saleMoneyType);
        const count = integer(info?.saleItemNum);
        const level = integer(row?.level);
        const price = Number(info?.salePerPrice ?? NaN);
        if (!id || (currency !== 0 && currency !== 1) || count === undefined || count <= 0 || level === undefined || level < 0 || !Number.isFinite(price) || price < 0)
            return [];
        return [{ shelf, id, currency, count, level, price }];
    });
}
function purchaseAllowance(ctx) {
    const level = integer(ctx.ownStall.level);
    const limits = level === undefined ? undefined : ctx.gamedata.stallPurchaseLimits(level);
    const usedFriend = integer(ctx.ownStall.buyFriendTimes);
    const usedStranger = integer(ctx.ownStall.buyStrangerTimes);
    return {
        friend: limits && usedFriend !== undefined && usedFriend >= 0 ? Math.max(0, limits.friend - usedFriend) : 0,
        stranger: limits && usedStranger !== undefined && usedStranger >= 0 ? Math.max(0, limits.stranger - usedStranger) : 0,
    };
}
export class StallPurchases {
    tradePause;
    advertisingAfter = 0;
    busyFriends = new Set();
    pending;
    constructor(tradePause = { until: 0 }) {
        this.tradePause = tradePause;
    }
    due(ctx, source) {
        if (ctx.now() < this.tradePause.until)
            return false;
        const { friend, stranger } = purchaseAllowance(ctx);
        return source === 'friends' ? ctx.options.buyFromFri && friend > 0
            : ctx.options.buyFromAd && stranger > 0 && ctx.now() > this.advertisingAfter;
    }
    run(ctx, source) {
        if (!this.due(ctx, source))
            return Promise.resolve(true);
        const previous = this.pending;
        const task = (async () => {
            if (previous)
                await previous.catch(() => false);
            // Both scan sources read the account's current counters when the task starts.
            const ownStall = ctx.currentOwnStall();
            if (!ownStall)
                return true;
            return this.scan({ ...ctx, ownStall }, source);
        })().finally(() => { if (this.pending === task)
            this.pending = undefined; });
        this.pending = task;
        return task;
    }
    async scan(ctx, source) {
        const { options, cgi, check } = ctx;
        if (!this.due(ctx, source))
            return true;
        const remaining = purchaseAllowance(ctx);
        const buyFriends = options.buyFromFri && remaining.friend > 0;
        const friends = ctx.currentFriends();
        const friendSellers = new Map(friends.flatMap((friend) => [[friend.qq, friend.qq], [friend.uid, friend.qq]]));
        const currentFriends = new Set(friends.map(({ qq }) => qq));
        for (const qq of this.busyFriends)
            if (!currentFriends.has(qq))
                this.busyFriends.delete(qq);
        const friendCrops = ids(options.friCrops);
        let wanted = ids(options.xtAdCrops);
        let cancelled = false;
        let stopPurchases = false;
        const visit = async (seller, allowSmallOffers) => {
            if (ctx.now() < this.tradePause.until) {
                stopPurchases = true;
                return false;
            }
            const friendQq = friendSellers.get(seller);
            const party = friendQq ? 'friend' : 'stranger';
            if (seller === ctx.selfUid || seller === ctx.selfQq || remaining[party] <= 0 || (friendQq && !buyFriends))
                return false;
            if (!friendQq && wanted.size === 0)
                return false;
            const reply = await cgi.callNC('NCXTHome', { uin: seller, from: friendQq ? 0 : 1 });
            if (!check(reply)) {
                cancelled = true;
                return false;
            }
            const home = replyObject(reply);
            if (!home) {
                if (ranchTextEquals(stallWriteData(reply)?.ret, '-12')) {
                    this.tradePause.until = Math.max(this.tradePause.until, ctx.now() + 600);
                    stopPurchases = true;
                }
                return false;
            }
            let purchased = false;
            for (const offer of offers(home)) {
                if (remaining[party] <= 0 || ctx.now() < this.tradePause.until)
                    break;
                if (!allowSmallOffers && offer.count < 40 + 2 * Math.ceil(offer.level / 3))
                    continue;
                if (!currencyAllowed(friendQq ? options.buyFriMoneyType : options.buyAdMoneyType, offer.currency))
                    continue;
                if (friendQq ? (options.buyFriCropType === '指定' && !friendCrops.has(offer.id)) : !wanted.has(offer.id))
                    continue;
                // 0x71d7b9 forwards the zero-based position, and 0x6d1319 removes uinX.
                const buy = await cgi.callNCOnce('NCXTBuyGoods', { shelf: offer.shelf, uin: seller });
                if (!check(buy)) {
                    cancelled = true;
                    break;
                }
                if (replyObject(buy)) {
                    purchased = true;
                    remaining[party]--;
                    ctx.onPurchase?.(party);
                    const name = ctx.gamedata.crop(Number(offer.id))?.name || `果实 #${offer.id}`;
                    ctx.log(`在${friendQq ? `好友 ${friendQq}` : `陌生人 ${seller}`}小摊购买 ${name} ×${offer.count}，${offer.currency === 1 ? '点券' : '金币'}-${offer.count * offer.price}`);
                    await (ctx.wait ?? delay)(500);
                }
                else {
                    const result = stallWriteData(buy);
                    if (!result) {
                        ctx.log(`小摊 ${seller} 货架 #${offer.shelf + 1} 购买结果未确认`);
                        continue;
                    }
                    const reason = result.direction;
                    if (friendQq && typeof reason === 'string' && reason.includes('生意太火爆了'))
                        this.busyFriends.add(friendQq);
                    // A failed native buy closes the purchasing loop and refreshes remaining quotas.
                    this.tradePause.until = Math.max(this.tradePause.until, ctx.now() + 600);
                    stopPurchases = true;
                    if (!buy.banUntil && !buy.freqCooldownUntil) {
                        if (ctx.refreshHome)
                            cancelled = await ctx.refreshHome() === false;
                        else {
                            const own = await cgi.getXiaotanIndex(ctx.selfQq);
                            if (!check(own))
                                cancelled = true;
                            else {
                                const latest = replyObject(own);
                                if (latest)
                                    ctx.onOwnStall?.(latest);
                            }
                        }
                    }
                    break;
                }
            }
            return purchased;
        };
        const updateWanted = () => {
            if (!options.xtBuyOrder && !options.xtBuyWork && !options.xtBuyLeast)
                return;
            const groups = cgi.cachedCropWarehouse(STALL_CROP_WAREHOUSE);
            if (!groups) {
                wanted = ids(options.xtAdCrops);
                return;
            }
            const { orderRows, ...demand } = ctx.currentDemand();
            wanted = shortageCandidates({
                ...demand, options, gamedata: ctx.gamedata,
                orders: parseTransportOrders(orderRows),
                fruitLevels: orderFruitLevels(orderRows, selectedTransportOrderLevels(options)),
                loadedOrders: orderRows?.length ?? 0,
                fruits: sortedTransportFruitInventory(ctx.gamedata, ...groups),
            });
        };
        const refreshFruitStock = async () => {
            const ordinary = await cgi.getUserCrop();
            if (!check(ordinary))
                return false;
            const extra = await cgi.getUserCrop(false, 1);
            return check(extra);
        };
        if (source === 'friends') {
            if (friends.length === 0)
                return true;
            const specified = options.xtFriendType === '指定好友';
            let sellers;
            if (specified) {
                sellers = configuredIds(options.xtQqNum).flatMap((id) => {
                    const qq = friendSellers.get(id);
                    return qq ? [qq] : [];
                });
            }
            else {
                const status = await cgi.callNC('GetHelp', {
                    cmd: 1, op: 4, friend_uids: friends.map(({ uid }) => uid).join(','), friend_uins: friends.map(({ qq }) => qq).join(','),
                });
                if (!check(status))
                    return false;
                sellers = orderedStallFriends(friends, status).map(({ qq }) => qq);
            }
            let boughtFromFriend = false;
            for (const [index, qq] of sellers.entries()) {
                if (specified && this.busyFriends.has(qq))
                    continue;
                if (await visit(qq, specified))
                    boughtFromFriend = true;
                if (cancelled || stopPurchases || remaining.friend <= 0)
                    break;
                if (!specified && index + 1 < sellers.length)
                    await (ctx.wait ?? delay)(3000);
            }
            return !cancelled && (!boughtFromFriend || await refreshFruitStock());
        }
        const reply = await cgi.callNC('NCXTGetADs', {});
        if (!check(reply))
            return false;
        const ads = replyObject(reply);
        if (!ads) {
            if (ranchTextEquals(stallWriteData(reply)?.ret, '-12'))
                this.tradePause.until = Math.max(this.tradePause.until, ctx.now() + 3600);
            return true;
        }
        this.tradePause.until = 0;
        if (!Array.isArray(ads.advslist))
            return true;
        const stamp = ranchInventoryInt64(ads.advstimestamp);
        // 0x71e44e adds 60 minutes to advstimestamp. Lists newer by less than five minutes wait another hour.
        const expires = Number(stamp) + 3600;
        if (expires - this.advertisingAfter < 300) {
            this.advertisingAfter = ctx.now() + 3600;
            return true;
        }
        this.advertisingAfter = expires;
        if (ads.advslist.length > 0 && ctx.now() < expires)
            updateWanted();
        for (const ad of ads.advslist) {
            if (cancelled || stopPurchases || remaining.stranger <= 0 || ctx.now() >= expires)
                break;
            const seller = positiveId(record(ad)?.uin);
            if (!seller)
                continue;
            // 0x71e5bc visits each ads row by position; 0x71e5e6 waits after a visit without a purchase.
            const bought = await visit(seller, false);
            if (bought && !cancelled) {
                if (!await refreshFruitStock())
                    return false;
                updateWanted();
            }
            if (stopPurchases || cancelled)
                break;
            if (!bought)
                await (ctx.wait ?? delay)(3000);
        }
        return !cancelled;
    }
}
