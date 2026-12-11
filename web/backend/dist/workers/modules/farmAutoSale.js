import { withAutomaticWork } from '../../qq/cgi.js';
import { desktopDescendingLevels } from '../../qq/gamedata.js';
import { readFarmFruitRows, sellFarmFruitSelection } from './farmFruitStorage.js';
import { readFishStorage, sellFishStorage, withFishStorage } from './fishStorage.js';
import { readFriendSeasonSeeds } from './friendCrops.js';
import { ranchInventoryInt32 } from './ranchInventoryFields.js';
import { storageWriteStatus } from './storageSelection.js';
export function desktopFarmSaleIds(value) {
    return new Set((value ?? '').split(/[\s/,，、|;]+/).filter(token => /^[1-9]\d*$/.test(token)).map(Number).filter(id => id <= 0x7fffffff));
}
function accountBlocked(reply) {
    return Boolean(reply?.authExpired || reply?.banUntil || reply?.freqCooldownUntil);
}
function unavailable(reply) {
    return !reply.ok || accountBlocked(reply);
}
function autoSaleCropAllowed(id, crop) {
    return id !== 40
        && !(crop?.organicSeed && crop.level === 0 && (crop.totalGrowSeconds ?? Infinity) < 28_800);
}
/** 0x70049c checks NC.Sale before applying KeepLow and the original storage rules. */
async function sellFruit(ctx) {
    const { cgi, gamedata: game, farm } = ctx;
    const ids = desktopFarmSaleIds(farm.autoSaleFruitIds);
    if (!ids.size) {
        ctx.onAutoSaleCompleted?.();
        return;
    }
    const regular = await cgi.getUserCrop();
    if (unavailable(regular))
        return regular;
    const rows = readFarmFruitRows(regular.data, game);
    if (!rows)
        return regular;
    const bought = await cgi.getUserCrop(false, 1);
    if (unavailable(bought))
        return bought;
    const purchased = readFarmFruitRows(bought.data, game, 1);
    if (!purchased)
        return bought;
    const keep = Math.max(0, Number(farm.autoSaleCropsKeep));
    const eligible = desktopDescendingLevels([...rows, ...purchased]).filter((row) => ids.has(row.id) && row.num > keep && row.state !== '已锁定'
        && autoSaleCropAllowed(row.id, game.crop(row.id)) && (!farm.saleExceptMill || !row.pasture)
        && (!farm.saleExceptShop || (!row.order && !row.work)));
    if (!eligible.length) {
        ctx.onAutoSaleCompleted?.();
        return;
    }
    const home = await cgi.callNC('NCHBHome');
    const season = readFriendSeasonSeeds(home);
    if (!season)
        return home;
    const selected = eligible.filter(({ id }) => !season.ids.has(id));
    const sale = await sellFarmFruitSelection(cgi, game, selected, undefined, { season, onLocked: ctx.onFruitSaleLocked, automaticKeep: keep });
    if (sale.confirmed)
        ctx.log('farm', `自动出售果实：已确认 ${sale.confirmed} 项，保留 ${keep}`);
    if (accountBlocked(sale.reply))
        return sale.reply;
    if (!sale.stopped)
        ctx.onAutoSaleCompleted?.();
    // 0x70049c sets the refresh flag for every positive-reserve sale or any ordinary bulk row.
    if (sale.stopped || selected.some(({ id }) => keep > 0 || (game.crop(id)?.seedCouponPrice ?? 0) <= 0)) {
        for (const partition of [undefined, 1]) {
            const refreshed = await cgi.getUserCrop(false, partition);
            if (unavailable(refreshed) || !readFarmFruitRows(refreshed.data, game, partition))
                return refreshed;
        }
    }
    if (sale.stopped)
        return sale.reply;
}
/** 0x708870 checks NC.SeedsSale. A zero reserve uses 0x708cb0's batch form. */
async function sellSeeds(ctx) {
    const { cgi, gamedata: game, farm, seedLocked } = ctx;
    const ids = desktopFarmSaleIds(farm.autoSaleSeedIds);
    if (!ids.size) {
        ctx.onAutoSaleCompleted?.();
        return;
    }
    const bag = await cgi.getUserSeed();
    if (unavailable(bag) || !Array.isArray(bag.data))
        return bag;
    const keep = Math.max(0, Number(farm.autoSaleSeedsKeep));
    const inventory = bag.data.flatMap((item) => {
        const id = ranchInventoryInt32(item?.cId ?? item?.id);
        if (ranchInventoryInt32(item?.type) !== 1 || id <= 0)
            return [];
        const crop = game.crop(id);
        return [{ id, crop, level: crop?.level ?? 0, amount: ranchInventoryInt32(item.amount), lock: ranchInventoryInt32(item.isLock) }];
    });
    const rows = desktopDescendingLevels(inventory).filter(({ id, crop, amount, lock }) => {
        if (amount <= keep || !ids.has(id) || !autoSaleCropAllowed(id, crop))
            return false;
        if ((lock & 1) !== 0 || seedLocked?.('sell', id))
            return false;
        if (farm.saleExceptMillSeeds) {
            const tags = game.cropShopTags(id);
            if (tags.order || tags.work)
                return false;
        }
        return true;
    });
    const unblocked = (id) => !seedLocked?.('sell', id);
    let confirmed = 0;
    let attempted = false;
    let stopped;
    if (keep === 0 && rows.length) {
        const batch = rows.map(({ id }) => id).filter(unblocked);
        if (batch.length) {
            const reply = await withAutomaticWork(() => batch.every(unblocked), () => cgi.sellFarmSeedIds(batch));
            const status = storageWriteStatus(reply);
            attempted = true;
            if (status === 'stop')
                stopped = reply;
            if (status === 'confirmed')
                confirmed = batch.length;
        }
    }
    else {
        for (const { id, amount } of rows) {
            if (!unblocked(id))
                continue;
            const reply = await withAutomaticWork(() => unblocked(id), () => cgi.sellFarmSeed(id, amount - keep));
            const status = storageWriteStatus(reply);
            attempted = true;
            if (status === 'stop') {
                stopped = reply;
                break;
            }
            if (status === 'confirmed')
                confirmed++;
        }
    }
    if (confirmed)
        ctx.log('farm', `自动出售种子：已确认 ${confirmed} 项，保留 ${keep}`);
    if (accountBlocked(stopped))
        return stopped;
    if (!stopped)
        ctx.onAutoSaleCompleted?.();
    if (attempted) {
        const refreshed = await cgi.getUserSeed();
        if (unavailable(refreshed) || !Array.isArray(refreshed.data))
            return refreshed;
        const prices = await cgi.getBagSeedPrices();
        if (unavailable(prices))
            return prices;
        ctx.onSeedPricesRead?.(prices);
    }
    return stopped;
}
export async function runDesktopFarmAutoSale(ctx) {
    const { cgi, gamedata, farm } = ctx;
    const proceed = (reply) => {
        if (reply?.authExpired)
            ctx.onAuthExpired(reply.message);
        return !reply?.authExpired;
    };
    if (farm.autoSaleCrops) {
        const run = () => sellFruit(ctx);
        const stopped = await (ctx.withFruitStorage ? ctx.withFruitStorage(run) : run());
        // 0x72bc60 queues the three inventory jobs separately.
        if (accountBlocked(stopped))
            return proceed(stopped);
    }
    if (farm.autoSaleSeeds) {
        const run = () => sellSeeds(ctx);
        const stopped = await (ctx.withSeedBag ? ctx.withSeedBag(run) : run());
        if (accountBlocked(stopped))
            return proceed(stopped);
    }
    if (!farm.autoSaleFishes)
        return true;
    return withFishStorage(cgi, async () => {
        const rep = await readFishStorage(cgi, gamedata, true);
        if (rep.failure)
            return proceed(rep.failure);
        const rows = desktopDescendingLevels([...(rep.regular ?? []), ...(rep.purchased ?? [])]);
        const sale = await sellFishStorage(cgi, gamedata, rows);
        if (sale.confirmed)
            ctx.log('farm', `自动出售成鱼：已确认 ${sale.confirmed} 项`);
        if (!sale.stopped)
            ctx.onAutoSaleCompleted?.();
        return proceed(sale.stopped);
    });
}
