import { NC_ACTIONS } from '../../qq/actionRegistry.js';
import { experienceDay, experienceInteger as integer } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchTextIsZero } from './ranchInventoryFields.js';
import { transportHomeReward } from './transportOrders.js';
import { workshopHomeLocked } from './workshop.js';
import { fishHarvestReceipts } from './fishHarvest.js';
import { confirmedPlotRows } from './farmLandMenu.js';
export const FARM_DAILY_TOTALS = {
    harvestExp: 0, helpExp: 0,
    harvestMoney: 0, otherMoney: 0,
    harvestCoupon: 0, otherCoupon: 0,
};
export function farmDailySum(totals, first, second) {
    const a = totals.exact?.[first] ?? totals[first];
    const b = totals.exact?.[second] ?? totals[second];
    if ((typeof a === 'number' && !Number.isInteger(a)) || (typeof b === 'number' && !Number.isInteger(b))) {
        return Number(a) + Number(b);
    }
    const sum = BigInt(a) + BigInt(b);
    return Number.isSafeInteger(Number(sum)) ? Number(sum) : sum.toString();
}
export function setFarmDailyCounter(state, key, value) {
    const amount = BigInt.asIntN(64, value);
    state[key] = Number(amount);
    if (!Number.isSafeInteger(state[key]))
        (state.exact ??= {})[key] = amount.toString();
    else if (state.exact)
        delete state.exact[key];
}
// The action bit table at 0x6d8e38 chooses HExp/HMoney/HDQ.
const HARVEST_GROUP = new Set([2, 3, 4, 7, 9, 10, 43, 45, 79, 80, 82, 177, 216, 229, 232, 245]);
function record(value) {
    return value && typeof value === 'object' && !Array.isArray(value) ? value : undefined;
}
function rows(value) {
    return (Array.isArray(value) ? value : [value]).map(record).filter((item) => item !== undefined);
}
function confirmedOrdinaryRows(value) {
    const entries = rows(value);
    if (entries.length === 1 && !Array.isArray(value) && integer(entries[0].code) === undefined) {
        const flat = entries[0];
        return Object.keys(flat).flatMap((key) => {
            const index = /^(\d+)\.code$/.exec(key)?.[1];
            return index !== undefined && integer(flat[key]) === 1 ? [{ exp: flat[`${index}.exp`] }] : [];
        });
    }
    return entries.filter((entry) => integer(entry.code) === 1);
}
export class FarmDailyLedger {
    context;
    state;
    hiveLevel;
    workshop;
    orderRewards = new Map();
    shelfCurrency = new Map();
    jieqiTasks = [];
    constructor(context) {
        this.context = context;
    }
    resetInputs() {
        this.hiveLevel = undefined;
        this.workshop = undefined;
        this.orderRewards.clear();
        this.shelfCurrency.clear();
        this.jieqiTasks = [];
    }
    current() {
        const { uid, now } = this.context.identity();
        const day = experienceDay(now);
        if (this.state?.uid === uid && this.state.day === day)
            return this.state;
        if (this.state?.uid !== uid)
            this.resetInputs();
        const saved = this.context.load?.();
        return this.state = saved?.uid === uid && saved.day === day ? saved : { ...FARM_DAILY_TOTALS, uid, day };
    }
    snapshot() {
        const { harvestExp, helpExp, harvestMoney, otherMoney, harvestCoupon, otherCoupon, exact } = this.current();
        return { harvestExp, helpExp, harvestMoney, otherMoney, harvestCoupon, otherCoupon,
            ...(exact && Object.keys(exact).length ? { exact: { ...exact } } : {}) };
    }
    /** 0x6d2aac values confirmed yields at the catalog sale price, independently of the current wallet. */
    observe(action, reply, params) {
        if (action === 'NCWorkHome' && workshopHomeLocked(reply) &&
            String(params.ownerId ?? params.uid ?? params.uId) === this.context.identity().uid) {
            this.workshop = undefined;
            return;
        }
        if (!reply.ok || reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil)
            return;
        const state = this.current();
        const data = record(reply.data);
        const ecode = integer(data?.ecode);
        if (!state.uid || (ecode ?? 0) !== 0)
            return;
        let exp = 0;
        let money = 0;
        let coupon = 0;
        let harvestGroup = HARVEST_GROUP.has(NC_ACTIONS[action].id);
        const addCrop = (id, count) => {
            const cropId = integer(id);
            const amount = integer(count);
            const crop = cropId && this.context.catalog.crop(cropId);
            if (!crop || !amount || amount < 0)
                return;
            if ((crop.seedCouponPrice ?? 0) > 0)
                coupon += crop.sellPrice * amount;
            else
                money += crop.sellPrice * amount;
        };
        const addFish = (id, count) => {
            const fid = integer(id);
            const amount = integer(count);
            const fish = fid && this.context.catalog.fish(fid);
            if (!fish || !amount || amount < 0)
                return;
            if (fish.couponPrice > 0)
                coupon += fish.sellPrice * amount;
            else
                money += fish.sellPrice * amount;
        };
        switch (action) {
            case 'Planting':
            case 'Scarify':
                for (const entry of confirmedPlotRows(reply.data, action))
                    exp += ranchInventoryInt32(entry.exp);
                break;
            case 'NCBuyItem':
                for (const entry of confirmedOrdinaryRows(reply.data))
                    exp += integer(entry.exp) ?? 0;
                break;
            case 'PlantingVIP':
            case 'ScarifyVIP':
                if (ranchTextIsZero(data?.ecode))
                    exp = ranchInventoryInt32(data?.exp);
                break;
            case 'ClearWeed':
            case 'Spraying':
            case 'Water':
                for (const entry of confirmedOrdinaryRows(reply.data)) {
                    exp += integer(entry.exp) ?? 0;
                    money += integer(entry.money) ?? 0;
                }
                break;
            case 'Harvest':
                for (const entry of confirmedOrdinaryRows(reply.data)) {
                    const crop = record(entry.status);
                    exp += integer(entry.exp) ?? 0;
                    addCrop(crop?.cId, entry.harvest);
                }
                break;
            case 'HarvestVIP':
                if (ecode !== 0)
                    break;
                for (const entry of rows(data?.harvest)) {
                    const crop = record(entry.status);
                    exp += integer(entry.exp) ?? 0;
                    addCrop(crop?.cropId, crop?.output);
                }
                break;
            case 'Scrounge':
                for (const entry of confirmedOrdinaryRows(reply.data)) {
                    if (integer(entry.isTerm24Seed) === 1 || [1, 3].includes(integer(entry.poptype) ?? 0))
                        continue;
                    addCrop(record(entry.status)?.cId, entry.harvest);
                }
                break;
            case 'NCTimeHarvest':
            case 'NCTimeDig':
            case 'NCTimePlant': {
                if (ecode !== 0)
                    break;
                const res = record(data?.res);
                exp = integer(res?.tmpexp) ?? 0;
                if (action === 'NCTimeHarvest') {
                    for (const entry of rows(res?.farmlandstatus))
                        addCrop(entry.a, entry.k);
                }
                break;
            }
            case 'FishHarvest':
                if (integer(params.place) === 1 && integer(params.flag) === 0) {
                    exp = integer(data?.exp) ?? 0;
                    break;
                }
                for (const row of fishHarvestReceipts(reply, id => this.context.catalog.fish(id))) {
                    exp += row.exp;
                    if (row.value <= 0 || !row.fish)
                        continue;
                    if (row.fish.couponPrice > 0)
                        coupon += row.value;
                    else
                        money += row.value;
                }
                break;
            case 'FishSteal':
                for (const entry of confirmedOrdinaryRows(reply.data)) {
                    addFish(record(entry.status)?.fid ?? entry['status.fid'], entry.harvest);
                }
                break;
            case 'NCSendGifts':
                if (ecode === 0)
                    exp = 2;
                break;
            case 'NCHelpWish': {
                if (ecode !== 0)
                    break;
                const gift = record(data?.gift);
                const type = integer(gift?.type ?? data?.['gift.type']);
                const amount = integer(gift?.num ?? data?.['gift.num']) ?? 0;
                if (type === 6)
                    money = amount;
                if (type === 30)
                    exp = amount;
                break;
            }
            case 'NCXTSaleNPC':
                if (ecode !== 0)
                    break;
                if (integer(params.type) === 0)
                    money = integer(data?.money) ?? 0;
                if (integer(params.type) === 1)
                    coupon = integer(data?.money) ?? 0;
                break;
            case 'NCXTHome': {
                const { qq } = this.context.identity();
                if (ecode !== 0 || !qq || String(params.uin) !== qq || integer(params.from) !== 0 || !Array.isArray(data?.shelf))
                    return;
                this.shelfCurrency.clear();
                data.shelf.forEach((raw, shelf) => {
                    const row = record(raw);
                    const currency = integer(record(row?.saleInfo)?.saleMoneyType ?? row?.['saleInfo.saleMoneyType']);
                    if (currency === 0 || currency === 1)
                        this.shelfCurrency.set(shelf, currency);
                });
                return;
            }
            case 'NCXTHarvest': {
                if (ecode !== 0)
                    break;
                const shelf = integer(params.shelf) ?? -1;
                const type = this.shelfCurrency.get(shelf);
                this.shelfCurrency.delete(shelf);
                const add = integer(data?.add) ?? 0;
                if (type === 0)
                    money = add;
                if (type === 1)
                    coupon = add;
                harvestGroup = true;
                break;
            }
            case 'NCHBOrderHome':
            case 'NCHBOrderRefresh':
            case 'NCHBOrderCommit': {
                if (data?.ecode !== 0 && data?.ecode !== '0')
                    return;
                const previous = this.jieqiTasks;
                this.jieqiTasks = Array.isArray(data.tasks) ? data.tasks : [];
                if (action !== 'NCHBOrderCommit')
                    return;
                const slot = integer(params.task) ?? 0;
                for (const reward of rows(record(previous[slot - 1])?.rewards)) {
                    const type = integer(reward.type);
                    const amount = integer(reward.num) ?? 0;
                    if (type === 6)
                        money += amount;
                    if (type === 39)
                        coupon += amount;
                }
                harvestGroup = true;
                break;
            }
            case 'NCOrderHome': {
                if (!ranchTextIsZero(data?.ecode) || !Array.isArray(data?.info))
                    return;
                this.orderRewards.clear();
                for (const [slot, raw] of data.info.entries()) {
                    const reward = transportHomeReward(record(raw)?.reward, data.level);
                    if (reward)
                        this.orderRewards.set(slot + 1, reward);
                }
                return;
            }
            case 'NCOrderCommit': {
                if (!ranchTextIsZero(data?.ecode))
                    break;
                const level = integer(params.level) ?? 0;
                const reward = this.orderRewards.get(level);
                if (!reward)
                    break;
                this.orderRewards.delete(level);
                const activity = this.context.transportEventActive?.(this.context.identity().now);
                const times = activity ? ranchInventoryInt64(data?.times) : 1n;
                const amount = BigInt(reward.base) * times + BigInt(reward.bonus);
                const key = reward.type === 6 ? 'harvestMoney' : reward.type === 30 ? 'harvestExp' : reward.type === 39 ? 'harvestCoupon' : undefined;
                if (key && amount !== 0n) {
                    setFarmDailyCounter(state, key, BigInt(state.exact?.[key] ?? Math.trunc(state[key])) + amount);
                    this.context.save?.(state);
                }
                return;
            }
            case 'NCHiveHome':
                if (ecode === 0)
                    this.hiveLevel = integer(data?.level);
                return;
            case 'NCHiveHarvest':
                if (ecode === 0)
                    coupon = (this.hiveLevel ?? 0) * 40;
                break;
            case 'NCWorkHome': {
                const owner = String(params.ownerId || params.uId || params.uid || '');
                if (!ranchTextIsZero(data?.ecode) || (owner && owner !== state.uid))
                    return;
                const job = record(data?.workdata);
                this.rememberWorkshop(job?.workRecipe, job?.num);
                return;
            }
            case 'NCWorkPlant':
                if (ranchTextIsZero(data?.ecode))
                    this.rememberWorkshop(params.recipe, params.num);
                return;
            case 'NCWorkHarvest': {
                if (!ranchTextIsZero(data?.ecode) || !this.workshop)
                    break;
                const { recipe, count } = this.workshop;
                this.workshop = undefined;
                coupon = Math.imul(count + ranchInventoryInt32(data?.add), this.context.catalog.recipe(recipe)?.sellPrice ?? 0);
                break;
            }
            default: return;
        }
        if (!exp && !money && !coupon)
            return;
        const add = (key, delta) => {
            if (!delta)
                return;
            if (!state.exact?.[key] && (!Number.isInteger(state[key]) || !Number.isInteger(delta))) {
                state[key] += delta;
                return;
            }
            setFarmDailyCounter(state, key, BigInt(state.exact?.[key] ?? state[key]) + BigInt(Math.trunc(delta)));
        };
        add(harvestGroup ? 'harvestExp' : 'helpExp', exp);
        add(harvestGroup ? 'harvestMoney' : 'otherMoney', money);
        add(harvestGroup ? 'harvestCoupon' : 'otherCoupon', coupon);
        this.context.save?.(state);
    }
    rememberWorkshop(recipeId, recipeCount) {
        const recipe = ranchInventoryInt32(recipeId);
        const count = ranchInventoryInt32(recipeCount);
        this.workshop = recipe > 0 && count > 0 ? { recipe, count } : undefined;
    }
}
