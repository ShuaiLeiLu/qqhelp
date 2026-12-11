import { isRetryableError } from '../../qq/cgi.js';
import { experienceInteger } from '../experience.js';
import { ranchTextIsZero } from './ranchInventoryFields.js';
export async function buyShopDecor(shop, rows, ids, maxPrice, purchase, context) {
    const eligible = new Map(rows.filter(row => row.active === false).map(row => [row.id, row]));
    const offers = [...new Set(ids)].flatMap(id => {
        const row = eligible.get(id);
        return row ? [row] : [];
    });
    return buyShopDecorOffers(shop, offers, maxPrice, purchase, context);
}
export async function buyShopDecorOffers(shop, offers, maxPrice, purchase, { active = () => true, onRejected }) {
    if (!offers.length)
        return { ok: false, purchased: 0, message: '没有可购买的未生效装饰，请刷新有效期' };
    if (maxPrice !== undefined && (!Number.isSafeInteger(maxPrice) || maxPrice < offers.reduce((total, row) => total + row.price, 0))) {
        return { ok: false, purchased: 0, message: '可购买装饰或总价已变化，请刷新后重新确认' };
    }
    let purchased = 0;
    const rejected = [];
    const receipt = () => `已确认购买 ${purchased} 件${shop}装饰`;
    for (const row of offers) {
        if (!active())
            return { ok: false, purchased, message: `${receipt()}。${[...rejected, '当前无法继续购买'].join('，')}。` };
        const reply = await purchase(row.id);
        const data = reply.data && typeof reply.data === 'object' && !Array.isArray(reply.data)
            ? reply.data : undefined;
        const code = data?.ecode;
        const confirmed = shop === '牧场' ? ranchTextIsZero(code) : code === 0 || code === '0';
        const readableCode = experienceInteger(code) !== undefined || (shop === '牧场' && typeof code === 'number' && Number.isFinite(code));
        const detail = data?.direction ?? data?.errorContent ?? data?.msg;
        const reason = typeof detail === 'string' && detail ? detail
            : reply.message && reply.message !== 'ok' ? reply.message : '';
        if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil || !readableCode || isRetryableError(data)
            || (shop === '牧场' && (reply.notFriend || (reply.httpStatus ?? 200) >= 400)) || (!reply.ok && confirmed)) {
            return { ok: false, purchased, message: `${row.name}：${reason || '购买结果未确认'}。${receipt()}。`, authExpired: reply.authExpired };
        }
        if (confirmed) {
            purchased++;
            continue;
        }
        rejected.push(`${row.name}：${reason || `服务器拒绝（${String(code)}）`}`);
        if (onRejected && active())
            await onRejected(rejected.length);
    }
    if (rejected.length)
        return { ok: false, purchased, message: `${receipt()}。${rejected.join('，')}。` };
    return { ok: true, purchased, message: `已购买 ${purchased} 件${shop}装饰` };
}
