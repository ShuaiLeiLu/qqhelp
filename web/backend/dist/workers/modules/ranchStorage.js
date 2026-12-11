import { isRetryableError } from '../../qq/cgi.js';
import { desktopDescendingLevels } from '../../qq/gamedata.js';
import { experienceInteger as integer } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchInventoryText, ranchOptionalInt64 } from './ranchInventoryFields.js';
import { selectStorageRows, storageSelectionKey } from './storageSelection.js';
const jobs = new WeakMap();
export function ranchStorageKey(row) {
    return row.ranchRow === undefined ? storageSelectionKey(row) : `${storageSelectionKey(row)}:${row.ranchRow}`;
}
export function withRanchStorage(cgi, run) {
    const next = (jobs.get(cgi) ?? Promise.resolve()).then(run);
    jobs.set(cgi, next.then(() => { }, () => { }));
    return next;
}
export function ranchProductSaleIds(value) {
    return new Set((value ?? '').split(/[\s/,，、|;]+/).map(Number).filter((id) => Number.isSafeInteger(id) && id > 0));
}
/** The desktop compares against the full-width reserve, then subtracts its low dword. */
export function ranchSaleQuantities(rows, allowed, reserve) {
    const keep = ranchOptionalInt64(reserve);
    if (keep === undefined)
        return [];
    return rows.flatMap(({ id, num, ranchRow }) => {
        const stock = BigInt(num);
        if (!allowed.has(id) || stock <= keep)
            return [];
        return [{ id, num: Number(BigInt.asIntN(32, stock - keep)), ...(ranchRow !== undefined && { ranchRow }) }];
    });
}
/** 0x6a4930 takes types 2, 3, and 8 and reads the price from the warehouse reply. */
export function readRanchStorage(reply, animal) {
    if (!reply.ok || reply.authExpired || reply.banUntil || reply.freqCooldownUntil || !Array.isArray(reply.data))
        return;
    const counts = new Map();
    const rows = reply.data.flatMap((value) => {
        if (!value || typeof value !== 'object' || Array.isArray(value))
            return [];
        const raw = value;
        const type = Number(ranchInventoryInt64(raw.type));
        if (type !== 2 && type !== 3 && type !== 8)
            return [];
        const id = ranchInventoryInt32(raw.cId);
        if (id <= 0)
            return [];
        const meta = type === 8 ? undefined : animal(type === 3 ? id - 10_000 : id);
        const stockName = raw.cName ?? raw.name;
        const name = type === 8 ? ranchInventoryText(raw.cName)
            : type === 2 ? meta?.productName ?? stockName ?? meta?.name : meta?.name ?? stockName;
        counts.set(id, (counts.get(id) ?? 0) + 1);
        return [{
                type, id, name: String(name ?? `副产品#${id}`), num: ranchInventoryInt32(raw.amount),
                price: ranchInventoryInt32(raw.price),
                level: ranchInventoryInt32(raw.lv),
                // The native JSON boolean getter treats any nonempty string as true, including "0".
                state: raw.lock ? '已锁定' : '可出售',
            }];
    });
    // 0x6a47ec sorts the complete warehouse by the level it got from the reply.
    const occurrences = new Map();
    return desktopDescendingLevels(rows.map(({ type, ...row }) => {
        if (counts.get(row.id) === 1)
            return row;
        // Resolve an ambiguous cId against the reread, including after a display-order change.
        const signature = JSON.stringify([row.id, type, row.name, row.level, row.price, row.num]);
        const occurrence = occurrences.get(signature) ?? 0;
        occurrences.set(signature, occurrence + 1);
        return { ...row, ranchRow: `${signature}:${occurrence}` };
    }));
}
export function ranchSaleReceipt(reply) {
    if (reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil || (reply.httpStatus ?? 200) !== 200)
        return;
    if (!reply.data || typeof reply.data !== 'object')
        return;
    const data = reply.data;
    if (integer(data.code) === -10000 || ranchInventoryInt64(data.ecode) === -10000n
        || isRetryableError(data) || data.errorContent === '请重新登录')
        return;
    return data;
}
export function ranchSaleCanContinue(reply) {
    const data = reply.data;
    return !reply.authExpired && !reply.notFriend && !reply.banUntil && !reply.freqCooldownUntil
        && reply.message !== '请重新登录' && data?.errorContent !== '请重新登录';
}
export function ranchSaleStatus(reply, all) {
    const data = ranchSaleReceipt(reply);
    if (!data)
        return 'stop';
    const coins = ranchInventoryInt32(data.money);
    const diamonds = ranchInventoryInt32(data.goldDiamond);
    // Action 0x39 only counts coins. For action 0x38, diamonds can take the place of zero coins.
    return coins > 0 || (!all && coins === 0 && diamonds > 0) ? 'confirmed' : 'rejected';
}
export function ranchSaleError(reply) {
    const data = reply.data;
    return typeof data?.errorContent === 'string' && data.errorContent ? data.errorContent : reply.message === 'ok' ? '' : reply.message;
}
export async function sellRanchStorage(cgi, uId, rows, requested, options) {
    const selection = requested ? selectStorageRows(rows, requested, ranchStorageKey) : [];
    const amounts = new Map(requested?.map(row => [ranchStorageKey(row), row.num]));
    // 0x693ea6 enters AllSaleClick when all rows are selected and there are at least two.
    const all = !requested || (options?.allForFullSelection === true && selection.length > 1 && selection.length === rows.length &&
        selection.length === amounts.size && selection.every(row => (amounts.get(ranchStorageKey(row)) ?? 0) >= row.num));
    const result = { confirmed: 0, coins: 0, diamonds: 0, unconfirmed: 0,
        skipped: amounts.size - selection.length, all,
        stopped: undefined, refused: undefined };
    const record = (reply, id, amount) => {
        const status = ranchSaleStatus(reply, all);
        if (status === 'stop') {
            if (!all && options?.nativeSale && ranchSaleCanContinue(reply))
                result.unconfirmed++;
            else
                result.stopped = reply;
            return;
        }
        const locked = id !== undefined && reply.raw?.includes('被锁定');
        if (locked) {
            options?.onLocked?.(id);
        }
        if (status === 'confirmed') {
            const data = reply.data;
            result.confirmed++;
            const coins = ranchInventoryInt32(data.money);
            const diamonds = all ? 0 : Math.max(0, ranchInventoryInt32(data.goldDiamond));
            result.coins += Math.max(0, coins);
            result.diamonds += diamonds;
            if (id !== undefined) {
                const name = id === 1506 ? '便便' : options?.productName?.(id);
                if (name !== undefined)
                    options?.logSale?.(`卖出 [${name}] ×${amount} 金币+${coins || diamonds}${diamonds ? ` 金钻+${diamonds}` : ''}`);
            }
        }
        else {
            if (id !== undefined && (id === 1506 || options?.productName?.(id) !== undefined)) {
                const reason = reply.data?.errorContent;
                options?.logSale?.(`卖出动物失败：${ranchInventoryText(reason)}`);
            }
            if (locked)
                result.skipped++;
            else
                result.refused = ranchSaleError(reply) || '服务器拒绝出售';
        }
    };
    const active = options?.active ?? (() => true);
    if (!active())
        return result;
    if (all) {
        const reply = await cgi.mcSaleProduct(0, 0, uId, 1, options?.nativeSale);
        if (active())
            record(reply);
        return result;
    }
    for (const row of selection) {
        const requestedAmount = amounts.get(ranchStorageKey(row)) ?? 0;
        // The native window carries the displayed signed count, and auto-sale supplies the wrapped difference.
        const amount = options?.nativeSale ? requestedAmount : Math.min(row.num, requestedAmount);
        if (!options?.nativeSale && amount <= 0) {
            result.skipped++;
            continue;
        }
        const reply = await cgi.mcSaleProduct(row.id, amount, uId, 0, options?.nativeSale);
        if (!active())
            break;
        record(reply, row.id, amount);
        if (result.stopped)
            break;
    }
    return result;
}
