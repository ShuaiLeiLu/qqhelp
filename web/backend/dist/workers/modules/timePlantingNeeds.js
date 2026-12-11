import { experienceInteger as integer } from '../experience.js';
import { nativeSeedLandBitmap } from './farmOutput.js';
import { ranchInventoryInt32 } from './ranchInventoryFields.js';
import { orderFruitLevels, transportHomeData, parseTransportOrders, readTransportFruits, selectedTransportOrderLevels, transportOrderAllowed, } from './transportOrders.js';
import { timeYardBlocked } from './timeYard.js';
import { workshopQuantities, workshopHomeData, workshopAccessAfterHome, workshopCouponBalance, workshopOrderLevelAllowed, workshopOwned, workshopRate, workshopRecipeOrderLevelAllowed, workshopRecipesByDuration, workshopStockTarget, } from './workshop.js';
function expectedFruit(crop, planted = 1) {
    return Math.floor(planted * (crop.harvestNum ?? 1) * (crop.output ?? 0) * 3 / 5);
}
export class TimeFruitNeeds {
    orderDeficits;
    workshopDeficits;
    orderCatalogues;
    taggedCrops;
    fruits;
    growing;
    cursors;
    planted;
    orders = [];
    workshop = [];
    constructor(orderDeficits, workshopDeficits, orderCatalogues, taggedCrops, fruits, planted, growing, orderStart) {
        this.orderDeficits = orderDeficits;
        this.workshopDeficits = workshopDeficits;
        this.orderCatalogues = orderCatalogues;
        this.taggedCrops = taggedCrops;
        this.fruits = fruits;
        this.growing = growing;
        this.cursors = { '订单缺少果实种子': orderStart, '加工坊秘方果实': 0 };
        this.planted = new Map(planted);
        this.rebuildShortages();
    }
    rebuildShortages() {
        // Both builders call 0x717230 with the flag clear. This counts growing crops without the current plan.
        const forecast = ({ crop, remaining }) => ({
            crop, remaining: remaining - expectedFruit(crop, this.growing.get(crop.id) ?? 0),
        });
        this.orders = this.orderDeficits.map(forecast);
        this.workshop = this.workshopDeficits.map(forecast);
    }
    choose(strategy, bitmap, eligible, farmLevel, fallback = false, carried) {
        // 0x749695 uses the order list when the primary workshop list is empty. 0x748983 uses its own list.
        const kind = strategy === '加工坊秘方果实' && !this.workshop.length && !fallback ? '订单缺少果实种子' : strategy;
        const rows = kind === '加工坊秘方果实' ? this.workshop : this.orders;
        let selected = carried;
        for (let offset = 0; offset < rows.length; offset++) {
            const index = this.cursors[kind] % rows.length;
            this.cursors[kind] = (index + 1) % rows.length;
            const match = rows[index];
            if (match.remaining <= 0 || !eligible(match.crop))
                continue;
            // 0x6fb28d and 0x7495f1 debit the selected demand before checking the shop flag and account level.
            match.remaining -= expectedFruit(match.crop);
            selected = match.crop;
            break;
        }
        if (selected?.shopVisible && (selected.level ?? 0) <= (farmLevel ?? 0))
            return selected;
        const usable = (candidate) => nativeSeedLandBitmap(candidate.seedLand ?? 0) <= bitmap && eligible(candidate);
        return this.lowestStock(this.orderCatalogues, (candidate) => !this.planted.has(candidate.id) && usable(candidate))
            ?? this.lowestStock([this.taggedCrops], usable);
    }
    lowestStock(groups, eligible) {
        let candidate;
        let minimum = 0x7fff_ffff;
        for (const group of groups) {
            for (const crop of group) {
                if (!eligible(crop))
                    continue;
                const stock = this.fruits.get(crop.id);
                // 0x71fd02 ends this order at the first eligible absent fruit, preserving the counted minimum.
                if (stock === undefined) {
                    candidate = crop;
                    break;
                }
                if (stock < minimum) {
                    candidate = crop;
                    minimum = stock;
                }
            }
        }
        return candidate;
    }
    notePlant(id) {
        this.planted.set(id, (this.planted.get(id) ?? 0) + 1);
    }
}
/** 0x71ea80 / 0x71f188 build ordered shortage rows using fruit storage, recipe stock and projected crops. */
export async function readTimeFruitNeeds(cgi, account, planted, includeWorkshop, random, growing, seedAvailable) {
    const { catalog, options, orderDemand } = account;
    const ordersReply = orderDemand?.home ?? await (orderDemand?.read(cgi) ?? cgi.getOrderIndex());
    if (timeYardBlocked(ordersReply))
        return { stopped: ordersReply };
    const receivedOrders = transportHomeData(ordersReply)?.info;
    if (!includeWorkshop && !Array.isArray(receivedOrders))
        return {};
    let incomplete = !Array.isArray(receivedOrders);
    const rawOrders = Array.isArray(receivedOrders) ? receivedOrders : [];
    const orders = parseTransportOrders(rawOrders);
    const readySlots = orderDemand?.readySlots(ordersReply);
    const inventory = await readTransportFruits(cgi, catalog);
    if (inventory.stopped)
        return { stopped: inventory.stopped };
    if (!inventory.stock)
        return {};
    const fruits = inventory.stock;
    const coupon = workshopCouponBalance(account.farm);
    const user = account.farm?.user;
    const farmLevel = integer(user?.level ?? user?.ugrade);
    const selectedLevels = selectedTransportOrderLevels(options);
    const needsProducts = includeWorkshop || orders.some((order) => order.level <= rawOrders.length &&
        selectedLevels.has(order.level) && order.items.some(({ type }) => type === 81));
    let workshopLevel;
    let workshopLocked = false;
    let learned;
    let products;
    if (needsProducts) {
        const home = await cgi.getWorkIndex(account.ownerId);
        if (timeYardBlocked(home))
            return { stopped: home };
        const data = workshopHomeData(home);
        const access = workshopAccessAfterHome(home, account.workshopAccess);
        workshopLocked = access.locked === true;
        workshopLevel = access.level;
        learned = data && workshopOwned(data);
        if (!workshopLocked && (!workshopLevel || !learned))
            incomplete = true;
        if (workshopLevel && learned) {
            const stock = await account.workshopStock.read(cgi, false);
            if (stock.stopped)
                return { stopped: stock.stopped };
            if (stock.rows)
                products = workshopQuantities(stock.rows);
            else
                incomplete = true;
        }
    }
    const allowed = orders.filter((order) => transportOrderAllowed(order, options, { gamedata: catalog, farmLevel, workshopLevel, workshopLocked }));
    const orderNeeds = [];
    const workshopNeeds = [];
    const addDemand = (list, id, wanted) => {
        const crop = catalog.crop(id);
        const stock = fruits.get(id) ?? 0;
        if (!crop || stock >= wanted || ((coupon ?? 0) < 1000 && (crop.seedCouponPrice ?? 0) > 0) || !seedAvailable(crop))
            return;
        list.push({ crop, remaining: wanted - stock });
    };
    const eligibleRecipe = (recipe) => Boolean(recipe?.materials?.length && workshopLevel && recipe.level <= workshopLevel && learned
        && (learned.has(recipe.id) || (coupon !== undefined && recipe.buyCoupon !== undefined && recipe.buyCoupon <= coupon)));
    const addRecipe = (list, recipe) => {
        for (const { id, count } of recipe.materials ?? [])
            addDemand(list, id, count);
    };
    for (const order of allowed) {
        if (order.level > rawOrders.length || !selectedLevels.has(order.level) || readySlots?.has(order.slot))
            continue;
        const counts = new Map();
        for (const { type, id, count } of order.items) {
            // 0x71eb91–0x71ebdc sums every earlier row with the same item ID.
            const wanted = (counts.get(id) ?? 0) + count;
            counts.set(id, wanted);
            if (type === 5) {
                addDemand(orderNeeds, id, wanted);
            }
            else if (type === 81 && products && (products.get(id) ?? 0) < count) {
                const recipe = catalog.recipe(id);
                if (eligibleRecipe(recipe))
                    addRecipe(orderNeeds, recipe);
            }
        }
    }
    if (includeWorkshop && workshopLevel && learned) {
        if (options.workStrategy.includes('打钩')) {
            const recipe = catalog.recipe(ranchInventoryInt32(options.workSelectedRecipeId));
            if (recipe)
                addRecipe(workshopNeeds, recipe);
        }
        else {
            const recipes = catalog.workRecipes().filter(eligibleRecipe);
            if (options.workStrategy.includes('最赚点券')) {
                let best;
                let bestRate = 0;
                for (const recipe of recipes.reverse()) {
                    const rate = workshopRate(recipe) ?? 0;
                    if (rate <= bestRate)
                        continue;
                    best = recipe;
                    bestRate = rate;
                }
                if (best)
                    addRecipe(workshopNeeds, best);
            }
            else if (products) {
                for (const order of allowed) {
                    if (!workshopOrderLevelAllowed(order.level, rawOrders.length, options.forZjOrder))
                        continue;
                    for (const { type, id, count } of order.items) {
                        if (type !== 81 || (products.get(id) ?? 0) >= count)
                            continue;
                        const recipe = catalog.recipe(id);
                        if (eligibleRecipe(recipe))
                            addRecipe(workshopNeeds, recipe);
                    }
                }
                const target = workshopStockTarget(options.workStockTarget);
                let lastStockRecipe;
                for (const recipe of workshopRecipesByDuration(recipes)) {
                    if ((products.get(recipe.id) ?? 0) < target
                        && workshopRecipeOrderLevelAllowed(recipe, rawOrders.length, options.forZjOrder)) {
                        addRecipe(workshopNeeds, recipe);
                        lastStockRecipe = recipe;
                    }
                }
                // 0x71f693 retains the last qualifying stock recipe for the final material pass at 0x71f8a4.
                if (lastStockRecipe)
                    addRecipe(workshopNeeds, lastStockRecipe);
            }
        }
    }
    // 0x71fb28 scans loaded slots backward. 0x716f94 checks the level switches without checking order goods.
    const orderCatalogues = orderFruitLevels(rawOrders, selectedLevels)
        .map(level => catalog.orderFruits(level).flatMap(id => catalog.crop(id) ?? []));
    const taggedCrops = catalog.crops.filter(({ id }) => {
        const tags = catalog.cropShopTags(id);
        return tags.order || tags.work;
    }).sort((a, b) => (a.nativeCatalogIndex ?? Number.MAX_SAFE_INTEGER) - (b.nativeCatalogIndex ?? Number.MAX_SAFE_INTEGER));
    // 0x749393 initializes the order cursor with Random(List.Count). The workshop cursor starts at zero.
    return { incomplete, needs: new TimeFruitNeeds(orderNeeds, workshopNeeds, orderCatalogues, taggedCrops, fruits, planted, growing, Math.floor(random() * orderNeeds.length)) };
}
