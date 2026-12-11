import { AutomaticWorkSuspended, withAutomaticWork } from '../../qq/cgi.js';
import { experienceInteger as integer, experienceReply } from '../experience.js';
import { parseSeedMixStock, seedMixBookStars, seedMixHistory } from './seedMix.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';
export function essenceRecord(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
export function parseEssencePrices(data) {
    if (!Array.isArray(data))
        return;
    const prices = [];
    for (const item of data) {
        const row = essenceRecord(item);
        const cid = ranchInventoryInt32(row?.cid);
        if (cid > 0)
            prices.push({ cid, price: ranchInventoryInt32(row?.price) });
    }
    return prices;
}
export function parseEssenceSlots(value) {
    if (!Array.isArray(value))
        return;
    const slots = [];
    for (const entry of value) {
        const item = essenceRecord(entry);
        if (!item)
            continue;
        const box = ranchInventoryInt32(item.box);
        const cid = ranchInventoryInt32(item.cid);
        const finishAt = Math.max(0, Number(ranchInventoryInt64(item.plant_time)));
        slots.push({ box, cid, finishAt });
    }
    return slots;
}
export function essenceBlocked(reply) {
    return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
}
export function confirmedEssenceReply(reply) {
    const data = reply.ok && !essenceBlocked(reply) ? essenceRecord(reply.data) : undefined;
    return ranchTextIsZero(data?.ecode) ? data : undefined;
}
const essenceWork = new WeakMap();
export async function withEssenceWork(cgi, run) {
    const previous = essenceWork.get(cgi) ?? Promise.resolve();
    const next = previous.then(run);
    const tail = next.then(() => { }, () => { });
    essenceWork.set(cgi, tail);
    try {
        return await next;
    }
    finally {
        if (essenceWork.get(cgi) === tail)
            essenceWork.delete(cgi);
    }
}
function seedLocks(data) {
    const locked = new Map();
    if (Array.isArray(data)) {
        for (const item of data) {
            const row = essenceRecord(item);
            const id = integer(row?.cId);
            if (!id || id < 0)
                continue;
            const flag = row?.isLock ?? row?.lock;
            const bits = integer(flag) ?? 0;
            const previous = locked.get(id);
            locked.set(id, {
                plantLocked: !!previous?.plantLocked || (bits & 2) !== 0 || row?.plantLock === true || integer(row?.plantLock) === 1,
                saleLocked: !!previous?.saleLocked || flag === true || (bits & 1) !== 0 || row?.saleLock === true || integer(row?.saleLock) === 1,
            });
        }
    }
    return locked;
}
function seasonalIds(data) {
    if (!Array.isArray(data))
        return;
    return new Set(data.flatMap((row) => {
        const id = integer(essenceRecord(row)?.id);
        return id && id > 0 ? [id] : [];
    }));
}
function canUseCrop(crop) {
    return !crop.shopVisible && !(crop.organicSeed && crop.level === 0 && (crop.totalGrowSeconds ?? Infinity) < 28800);
}
function inEssencePicker(crop, harvested) {
    return canUseCrop(crop) && !(crop.seedCouponPrice && crop.seedCouponPrice > 0) && !(crop.hybridStar && crop.hybridStar > 0)
        && typeof harvested === 'number' && harvested > 0;
}
/** 0x67985C shows locked entries, while 0x7164D0 checks both locks again before writing. */
export function essencePickerRows(gamedata, bag, season, book, seedLocked) {
    const stock = parseSeedMixStock(bag);
    const excluded = seasonalIds(essenceRecord(season)?.seedList);
    const history = seedMixHistory(book);
    if (!stock || !excluded || !history)
        return;
    const locks = seedLocks(bag);
    return Array.from(stock).flatMap(([id, quantity]) => {
        const crop = gamedata.crop(id);
        const harvested = history.get(id);
        if (!crop || excluded.has(id) || !inEssencePicker(crop, harvested))
            return [];
        return [{
                id, name: crop.name, level: crop.level ?? 0, quantity, seasons: crop.harvestNum ?? null,
                growSeconds: crop.totalGrowSeconds ?? crop.matureSeconds ?? null,
                bookStars: seedMixBookStars(crop, harvested ?? null),
                plantLocked: Boolean(locks.get(id)?.plantLocked || seedLocked?.('plant', id)),
                saleLocked: Boolean(locks.get(id)?.saleLocked || seedLocked?.('sell', id) || crop.seedLocked),
            }];
    });
}
export function essenceHelperActive(data, now) {
    return ranchInventoryInt64(data?.helperWorkTime) > 0n && ranchInventoryInt64(data?.helperVailTime) > now;
}
export function essenceHasDueSlot(data, now) {
    return !essenceHelperActive(data, now)
        && Boolean(parseEssenceSlots(data?.list)?.some(({ finishAt }) => finishAt > 0 && finishAt < now));
}
/** 0x76C978 gates the menu by the corresponding balance. 0x7156A4 and 0x7160FC reload on ecode=0. */
export function runEssenceMenuAction(context, request) {
    return withEssenceWork(context.cgi, async () => {
        const changed = { ok: false, message: '农场授权已变更，请重新打开种子精华菜单' };
        if (!context.active())
            return changed;
        const read = async () => {
            const reply = await context.cgi.getEssenceIndex().catch(() => undefined);
            if (!reply || !context.active())
                return { reply, data: undefined };
            const data = confirmedEssenceReply(reply);
            const valid = data && parseEssenceSlots(data.list) && parseEssencePrices(data.crop_list) ? data : undefined;
            if (valid)
                context.onHome(valid);
            return { reply, data: valid };
        };
        let write;
        let success;
        if (request.kind === 'exchange') {
            if (!Number.isSafeInteger(request.cid) || request.cid <= 0)
                return { ok: false, message: '请选择合成列表中的种子' };
            const latest = await read();
            if (!context.active())
                return changed;
            if (!latest.data)
                return { ok: false, message: '读取精华合成列表失败', stopped: latest.reply };
            const choice = parseEssencePrices(latest.data.crop_list)?.find(row => row.cid === request.cid
                && (request.expectedPrice === undefined || row.price === request.expectedPrice));
            const name = context.cropName(request.cid);
            if (!choice || name === undefined) {
                return { ok: false, message: '合成种子或价格已变化，请重新选择' };
            }
            if (ranchInventoryInt32(latest.data.num) < choice.price)
                return { ok: false, message: '种子精华不足' };
            write = await context.cgi.callNCOnce('NCFuseExchange', { act: 'exchange', cid: request.cid });
            success = `种子合成成功 [${name}]×1`;
        }
        else {
            const balance = await context.couponBalance();
            if (!context.active())
                return changed;
            if (balance === undefined)
                return { ok: false, message: '未取得当前点券余额，请刷新农场数据' };
            if (balance < 200)
                return { ok: false, message: '点券不足 200，无法刷新列表' };
            write = await context.cgi.callNCOnce('NCFuseReFresh', {});
            success = '刷新合成种子列表成功 点券-200';
        }
        if (!context.active())
            return changed;
        if (!confirmedEssenceReply(write)) {
            if (essenceBlocked(write))
                return { ok: false, message: write.message, stopped: write };
            const ecode = essenceRecord(write.data)?.ecode;
            if (integer(ecode) !== undefined && ecode !== 0 && ecode !== '0')
                return { ok: false, message: `原版接口拒绝操作（${ecode}）` };
            return { ok: false, message: '操作结果未确认', stopped: write };
        }
        const latest = await read();
        if (!context.active())
            return changed;
        return {
            ok: true, message: latest.data ? success : `${success}。读取合成列表失败`,
            stopped: latest.reply,
        };
    });
}
function preference(mode, crop, quantity, stars) {
    if (mode === '数量最多种子')
        return quantity;
    if (mode === '等级最低种子')
        return crop.level === undefined ? -Infinity : -crop.level;
    if (mode === '成熟时间最长种子')
        return crop.totalGrowSeconds ?? crop.matureSeconds ?? -Infinity;
    return mode === '只用已3星种子' && stars === 3 ? 1 : -Infinity;
}
export async function runNativeSeedEssence(input) {
    const due = essenceHasDueSlot(input.snapshot, input.now());
    if (!due && (input.timerOnly || (!input.options.autoFuse && !input.options.autoSaleFuse)))
        return;
    return withEssenceWork(input.cgi, () => withAutomaticWork(() => input.active?.() !== false, () => executeNativeSeedEssence(input)));
}
async function executeNativeSeedEssence(input) {
    const { cgi, gamedata, options, now, onHome, onAction } = input;
    let data;
    let slots;
    let stopped;
    let stock;
    let locks = new Map();
    let seasonal;
    let history;
    let seedReadsAttempted = false;
    const selected = options.fuseMode === '只下面打钩的种子';
    const helperActive = () => essenceHelperActive(data, now());
    const checkSession = () => {
        if (input.active?.() === false)
            throw new AutomaticWorkSuspended();
    };
    const readHome = async () => {
        checkSession();
        const reply = await cgi.getEssenceIndex();
        checkSession();
        if (essenceBlocked(reply))
            stopped = reply;
        data = confirmedEssenceReply(reply);
        slots = parseEssenceSlots(data?.list);
        if (data && slots)
            onHome?.(data);
    };
    const readSeeds = async () => {
        checkSession();
        const reply = await cgi.seedList();
        checkSession();
        if (essenceBlocked(reply))
            stopped = reply;
        stock = reply.ok && !stopped ? parseSeedMixStock(reply.data) : undefined;
        locks = seedLocks(reply.data);
    };
    const prepareSeeds = async () => {
        seedReadsAttempted = true;
        await readSeeds();
        if (stopped || !stock?.size)
            return;
        checkSession();
        const season = await cgi.callNC('NCHBHome', {});
        checkSession();
        if (essenceBlocked(season)) {
            stopped = season;
            return;
        }
        seasonal = seasonalIds(experienceReply(season)?.seedList);
        if (!selected) {
            const info = await cgi.getAllInfo();
            checkSession();
            if (essenceBlocked(info)) {
                stopped = info;
                return;
            }
            history = seedMixHistory(experienceReply(info));
            if (history)
                input.onHistory?.(history);
        }
    };
    const pickSeed = () => {
        if (!stock || !seasonal || (!selected && !history))
            return;
        let chosen;
        let best = -Infinity;
        // 0x7162d4 compares in inventory order. Explicit selection in 0x7164d0 bypasses the
        // history and hybrid filters, while retaining the common sale/seed locks and shop exclusion.
        for (const [id, quantity] of stock) {
            const lock = locks.get(id);
            if (quantity <= 0 || lock?.plantLocked || lock?.saleLocked || input.seedLocked?.('plant', id)
                || input.seedLocked?.('sell', id) || seasonal.has(id) || (selected && options.fuseSeedId !== id))
                continue;
            const crop = gamedata.crop(id);
            if (!crop || crop.seedLocked || !canUseCrop(crop))
                continue;
            if (selected)
                return id;
            const harvested = history?.get(id);
            if (!inEssencePicker(crop, harvested))
                continue;
            const score = preference(options.fuseMode, crop, quantity, seedMixBookStars(crop, harvested ?? null) ?? 0);
            if (score > best) {
                chosen = id;
                best = score;
            }
        }
        return chosen;
    };
    const write = async (action, params, label) => {
        checkSession();
        const reply = await cgi.callNCOnce(action, params);
        checkSession();
        if (essenceBlocked(reply) || !essenceRecord(reply.data))
            stopped = reply;
        const result = confirmedEssenceReply(reply);
        if (stopped || !result)
            return false;
        onAction(typeof label === 'function' ? label(result) : label);
        return true;
    };
    const fillAndSell = async () => {
        if (stopped || !slots)
            return;
        if (options.autoFuse && !helperActive() && slots.some(({ cid, finishAt }) => cid === 0 && finishAt === 0)) {
            if (!seedReadsAttempted)
                await prepareSeeds();
            let attemptedPlant = false;
            for (const slot of slots) {
                if (stopped)
                    break;
                if (slot.cid !== 0 || slot.finishAt !== 0)
                    continue;
                const cid = pickSeed();
                if (!cid)
                    break;
                if (await withAutomaticWork(() => !input.seedLocked?.('plant', cid) && !input.seedLocked?.('sell', cid), () => {
                    attemptedPlant = true;
                    return write('NCFusePlant', { act: 'plant', box: slot.box, cid }, `开始提取种子精华 消耗[${gamedata.crop(cid)?.name ?? ''}]×1`);
                })) {
                    stock?.set(cid, (stock.get(cid) ?? 0) - 1);
                }
                else if (!stopped) {
                    await readSeeds();
                }
            }
            if (attemptedPlant && !stopped)
                await readHome();
        }
        const keep = integer(options.autoSaleFuseKeep);
        if (!stopped && options.autoSaleFuse && data && keep !== undefined && keep >= 0) {
            // 0x715ed0 subtracts in EDX before 0x7210d8 tests the signed result.
            const quantity = (ranchInventoryInt32(data.num) - keep) | 0;
            if (quantity <= 0)
                return;
            // 0x721088 formats the signed 32-bit product of the sold quantity and 40.
            const label = `出售种子精华×${quantity} 点券+${Math.imul(quantity, 40)}`;
            if (await write('NCFuseSale', { num: quantity }, label))
                await readHome();
        }
    };
    await readHome();
    if (!input.timerOnly)
        await fillAndSell();
    // 0x768831 drives collection separately from AutoFuse. The native helper owns busy slots until expiry.
    const slotCount = slots?.length ?? 0;
    for (let index = 0; index < slotCount; index++) {
        if (stopped || !slots || helperActive())
            break;
        const current = slots[index];
        if (!current || current.finishAt <= 0 || current.finishAt >= now())
            continue;
        await write('NCFuseHarvest', { box: current.box }, result => `提取种子精华成功 种子精华+${ranchRosterName(result.add)}`);
        if (stopped)
            break;
        await readHome();
        await fillAndSell();
    }
    return stopped;
}
