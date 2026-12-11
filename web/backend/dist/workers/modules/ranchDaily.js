import { getAccountById, getDb, loadOptions, saveOptions } from '../../db.js';
import { experienceDay, experienceInteger as integer } from '../experience.js';
import { ranchHarvestedSpecies, readPasturePost, readPastureSteal } from './ranchProducts.js';
import { readRanchHelpResult } from './ranchHelp.js';
import { ranchHighConfirmed } from './ranchHighHall.js';
import { ranchInventoryInt32 } from './ranchInventoryFields.js';
import { ranchDonationMoney } from './ranchTraining.js';
import { ranchDecorReceipt } from './ranchShop.js';
export const RANCH_DAILY_TOTALS = { harvestExp: 0, helpExp: 0, harvestMoney: 0, otherMoney: 0 };
export function setRanchDailyCounter(state, key, value) {
    const total = BigInt.asIntN(64, value);
    state[key] = Number(total);
    if (!Number.isSafeInteger(state[key]))
        (state.exact ??= {})[key] = String(total);
    else if (state.exact) {
        delete state.exact[key];
        if (!Object.keys(state.exact).length)
            delete state.exact;
    }
}
function record(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
/** 0x6e2554 extracts gains per action and uses the bitset at 0x6e4d8c to select totals. */
export function ranchRevenue(action, reply, ownAnimals, animal) {
    if (action === 'MCBuyItem') {
        const receipt = ranchDecorReceipt(reply);
        return receipt && { harvest: true, exp: receipt.exp };
    }
    if (action === 'Post') {
        const result = readPasturePost(reply);
        return result && { harvest: false, exp: result.experience };
    }
    if (action === 'MCAnimalDonate') {
        const money = ranchDonationMoney(reply);
        return money ? { harvest: false, exp: 0, money } : undefined;
    }
    if (action === 'HarvestHigh') {
        return ranchHighConfirmed(reply) ? { harvest: true, exp: ranchInventoryInt32(record(reply.data)?.exp) } : undefined;
    }
    if (action === 'KillMosquito' || action === 'ClearDejecta') {
        const result = readRanchHelpResult(action === 'KillMosquito' ? 1 : 2, reply);
        if (!result)
            return;
        return action === 'KillMosquito' ? { harvest: false, exp: result.reward }
            : { harvest: false, exp: 0, money: result.money };
    }
    if (!reply.ok || reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil)
        return;
    const body = record(reply.data);
    if ((integer(body?.ecode) ?? 0) < 0 || (integer(body?.errorCode) ?? 0) < 0)
        return;
    switch (action) {
        case 'BuyAnimal':
        case 'RaiseCub': return { harvest: true, exp: ranchInventoryInt32(body?.addExp) };
        case 'MCSendGifts': return body?.ecode === 0 || body?.ecode === '0' ? { harvest: true, exp: 2 } : undefined;
        case 'Steal': return { harvest: false, exp: 0, units: readPastureSteal(reply), price: 'product' };
        case 'HarvestA':
        case 'HarvestP': {
            const mature = action === 'HarvestA';
            if (!Array.isArray(reply.data))
                return;
            const rows = reply.data[mature ? 1 : 2];
            if (!Array.isArray(rows))
                return;
            const slots = mature ? ranchHarvestedSpecies(reply, ownAnimals) : undefined;
            const price = mature ? 'animal' : 'product';
            const units = [];
            for (const [index, row] of rows.entries()) {
                const product = Array.isArray(row) && row.length >= 2 ? row : undefined;
                const id = slots ? slots[index] : product && ranchInventoryInt32(product[0]);
                if (id === undefined || !animal(id))
                    return { harvest: true, incomplete: true, exp: 0, units, price };
                units.push({ id, count: mature ? 1 : ranchInventoryInt32(product?.[1]) });
            }
            return { harvest: true, exp: ranchInventoryInt32(reply.data[0]), units, price };
        }
        default: return undefined;
    }
}
export class RanchDailyLedger {
    accountId;
    identity;
    period;
    priceRequests = new WeakMap();
    constructor(accountId, identity) {
        this.accountId = accountId;
        this.identity = identity;
    }
    current() {
        const { uid, now } = this.identity();
        const day = experienceDay(now);
        if (this.period?.uid !== uid || this.period.day !== day)
            this.period = { uid, day };
        return this.period;
    }
    load(period) {
        const stored = loadOptions(this.accountId, 'ranchDaily', { ...RANCH_DAILY_TOTALS, exact: {}, uid: '', day: '' });
        return stored.uid === period.uid && stored.day === period.day ? stored : { ...RANCH_DAILY_TOTALS, ...period };
    }
    snapshot() {
        const { harvestExp, helpExp, harvestMoney, otherMoney, exact } = this.load(this.current());
        return { harvestExp, helpExp, harvestMoney, otherMoney, ...(exact && Object.keys(exact).length ? { exact } : {}) };
    }
    async recordRevenue(result, atlas, animal, loadPrices, active = () => true, logHarvest, stealAmounts, onPriced) {
        if (!result || (!logHarvest && !result.exp && !result.money && !result.units?.length))
            return;
        const period = this.current();
        let money = result.money ?? 0;
        let gold = 0;
        const products = [];
        const animalCounts = new Map();
        if (result.units && result.price) {
            const prices = atlas.salePrices[result.price];
            const pending = this.priceRequests.get(atlas) ?? {};
            this.priceRequests.set(atlas, pending);
            const request = (source) => {
                pending[source] ??= loadPrices(source).catch(() => undefined).finally(() => { delete pending[source]; });
                return pending[source];
            };
            const units = result.units.filter(({ id }) => animal(id));
            if (!atlas.catalogRates && units.some(({ id }) => !prices.has(id)))
                await request('catalog');
            for (const [index, { id, count }] of result.units.entries()) {
                if (!animal(id))
                    continue;
                if (!active())
                    return;
                if (this.current() !== period)
                    return onPriced?.();
                // Each receipt row uses its price immediately after the desktop's zero-price storage read.
                if (!prices.get(id))
                    await request('storage');
                // 0x6e4298 sign-extends the per-receipt dword before adding it to the daily qword.
                const meta = animal(id);
                const amount = Math.imul(prices.get(id) ?? 0, count);
                if (stealAmounts)
                    stealAmounts[index] = amount;
                if (meta?.goldDiamond)
                    gold = (gold + amount) | 0;
                else
                    money = (money + amount) | 0;
                if (logHarvest && result.price === 'animal') {
                    const name = meta?.name ?? `动物#${id}`;
                    animalCounts.set(name, (animalCounts.get(name) ?? 0) + count);
                }
                else if (logHarvest)
                    products.push(`[${meta?.productName ?? ''}]×${count}${meta?.productUnit ?? ''} `);
            }
        }
        if (result.incomplete || !active())
            return;
        if (this.current() !== period)
            return onPriced?.();
        if (logHarvest) {
            const animals = result.price === 'animal';
            const details = animals ? Array.from(animalCounts, ([name, count]) => `[${name}]×${count} `) : products;
            logHarvest(`收获 ${animals ? '动物' : '副产品'} ${details.join('')}经验+${result.exp} 金币+${money}${gold > 0 ? ` 金钻+${gold}` : ''}`);
        }
        onPriced?.();
        if (!result.exp && !money)
            return;
        const db = getDb();
        db.exec('BEGIN IMMEDIATE');
        try {
            if (getAccountById(this.accountId)) {
                const state = this.load(period);
                const expKey = result.harvest ? 'harvestExp' : 'helpExp';
                const moneyKey = result.harvest ? 'harvestMoney' : 'otherMoney';
                setRanchDailyCounter(state, expKey, BigInt(state.exact?.[expKey] ?? state[expKey]) + BigInt(result.exp));
                setRanchDailyCounter(state, moneyKey, BigInt(state.exact?.[moneyKey] ?? state[moneyKey]) + BigInt(money));
                saveOptions(this.accountId, 'ranchDaily', state);
            }
            db.exec('COMMIT');
        }
        catch (error) {
            db.exec('ROLLBACK');
            throw error;
        }
    }
}
