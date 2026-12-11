import { isRetryableError } from '../../qq/cgi.js';
import { confirmedExperienceWrite } from '../experience.js';
import { ranchBagRows, readRanchCubs } from './ranchCubBag.js';
import { ranchAnimalSerial, ranchAnimalStage, ranchProductRecoveryMessage } from './ranchProducts.js';
import { ranchInventoryInt32, ranchInventoryText, ranchTextIsZero } from './ranchInventoryFields.js';
import { orderRanchCubs } from './ranchShop.js';
/** N12Click copies the catalog's house text. 0x7649d3 takes the chicken branch only for exactly 窝. */
export function ranchTrainingHouse(animal) {
    if (animal?.houseLabel === undefined)
        return animal?.house;
    return animal.houseLabel === '窝' ? 'wo' : 'pe';
}
// N12Click selects the house. 0x7649dc/0x764a52 select the cub ID.
export const RANCH_TRAINING_CUB = {
    wo: { id: 1040, purchaseType: 4, name: '肉鸡' },
    pe: { id: 1501, purchaseType: 1, name: '羊' },
};
function donationReceipt(reply) {
    if (reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil || (reply.httpStatus ?? 200) !== 200
        || !reply.data || typeof reply.data !== 'object' || Array.isArray(reply.data) || isRetryableError(reply.data))
        return;
    const data = reply.data;
    if (data.errorContent !== '请重新登录')
        return data;
}
/** 0x6e3d17 keeps only EAX, and zero skips the donation log and daily totals. */
export function ranchDonationMoney(reply) {
    return ranchInventoryInt32(donationReceipt(reply)?.money);
}
export function readRanchDonation(reply) {
    return ranchDonationMoney(reply) !== 0;
}
/** 0x6aa7fc uses the first meat chicken, then the latest future Wo transition, then row zero. */
export function ranchAutomaticTrainingSerial(animals, house, observedAt = 0, now = observedAt) {
    let target = animals.length ? ranchAnimalSerial(animals[0]) : -1;
    let latest = now;
    for (const row of animals) {
        const id = ranchInventoryInt32(row.cId);
        const serial = ranchAnimalSerial(row);
        if (id === RANCH_TRAINING_CUB.wo.id)
            return serial;
        if (house(id) !== 'wo')
            continue;
        const stage = ranchAnimalStage(row, observedAt, 0);
        if (stage && stage.at > latest) {
            target = serial;
            latest = stage.at;
        }
    }
    return target;
}
export function readRanchTrainingRaise(reply, currentSerial) {
    const data = confirmedExperienceWrite(reply);
    if (!data)
        return;
    const full = ranchTextIsZero(data.addExp);
    const animal = Array.isArray(data?.animal) ? data.animal[0] : undefined;
    // 0x6a6e80 replaces the stored slot only when the first animal's serial text is nonempty.
    const serial = ranchInventoryText(animal?.serial) === '' ? currentSerial : ranchInventoryInt32(animal?.serial);
    return { full, serial };
}
/** 0x764918 reuses the returned animal serial at the start of the next training round. */
export async function runRanchTraining(ctx) {
    const { cgi, uid, house, check, active } = ctx;
    const cub = RANCH_TRAINING_CUB[house];
    const headline = `${house === 'wo' ? '窝' : '棚'}捐赠刷经验`;
    const blocked = () => ctx.cubLocked('raise', cub.id);
    const paused = () => ({ ok: false, message: `${headline}已停止` });
    const failed = (action, reply) => {
        const reason = [reply?.message === 'ok' ? undefined : reply?.message, reply && ranchProductRecoveryMessage(reply)]
            .filter(Boolean).join('，');
        return { ok: false, message: `${headline}：${action}${reason ? `失败，${reason}` : '结果未确认'}` };
    };
    const full = { ok: true, message: `${headline}完成，今日捐赠经验已刷满` };
    const donate = (serial) => cgi.callMCOnce('MCAnimalDonate', { serial, uIdx: uid });
    const finishTraining = async (previousSerial) => {
        if (ctx.leaveTrainingAnimal())
            return full;
        // 0x764b75 passes the serial saved at entry to this round, including after a purchase.
        const cleared = await donate(previousSerial);
        if (!check(cleared) || !donationReceipt(cleared))
            return failed('清理训练动物', cleared);
        if (readRanchDonation(cleared))
            ctx.note(`清理训练${cub.name}`);
        return full;
    };
    let serial = ctx.target;
    let stock;
    let lastBag;
    const cubQuantities = (rows) => readRanchCubs(rows, () => undefined).filter(row => row.id === cub.id).map(row => row.num);
    const useLatestBag = () => {
        const rows = ctx.bagSnapshot?.();
        if (rows && rows !== lastBag) {
            stock = cubQuantities(rows);
            lastBag = rows;
        }
    };
    const readStock = async () => {
        const before = ctx.bagSnapshot?.();
        const reply = await cgi.getPasturePackage();
        const rows = check(reply) ? ranchBagRows(reply) : undefined;
        if (!rows)
            return { reply, quantities: undefined };
        lastBag = ctx.bagSnapshot?.();
        // A later bag may already have been observed before this request returns to training.
        return { reply, quantities: cubQuantities(lastBag && lastBag !== before ? lastBag : rows) };
    };
    while (active()) {
        if (ctx.level() < 3)
            return { ok: false, message: '牧场达到 3 级才能捐赠刷经验' };
        if (blocked())
            return { ok: false, message: `${headline}：${cub.name}已锁定放养` };
        if (serial > 0) {
            const reply = await donate(serial);
            if (!check(reply) || !donationReceipt(reply))
                return failed(`捐赠（序号 ${serial}）`, reply);
            if (readRanchDonation(reply))
                ctx.note(`捐赠刷经验（序号 ${serial}）`);
        }
        if (!active())
            return paused();
        useLatestBag();
        if (stock === undefined) {
            const { reply, quantities } = await readStock();
            if (!quantities)
                return failed(`读取${cub.name}库存`, reply);
            stock = quantities;
        }
        // The form sets its stored slot to 1 when a round starts without a positive target.
        const currentSerial = serial > 0 ? serial : 1;
        if (!stock.some(num => num > 0)) {
            if (!active())
                return paused();
            if (blocked())
                return { ok: false, message: `${headline}：${cub.name}已锁定放养` };
            const { reply } = await orderRanchCubs(cgi, { ...cub, get price() { return ctx.purchasePrice?.(); } }, 30, () => active() && !blocked(), ctx.recovery);
            if (!check(reply))
                return failed(`购买${cub.name}`, reply);
            const confirmation = confirmedExperienceWrite(reply);
            if (!confirmation)
                return failed(`购买${cub.name}`, reply);
            ctx.note(`补买${cub.name}刷经验`);
            if (!active())
                return paused();
            const reachedCap = ranchTextIsZero(confirmation.addExp);
            if (reachedCap)
                ctx.onFull();
            const { reply: bag, quantities } = await readStock();
            if (!active())
                return paused();
            if (ctx.isFull())
                return finishTraining(serial);
            if (!quantities?.some(num => num > 0))
                return failed(`确认${cub.name}到账`, bag);
            stock = quantities;
            // Both purchase branches rejoin the continuation check before the next raise.
            if (ctx.betweenRounds && !await ctx.betweenRounds(serial, currentSerial))
                return paused();
            serial = currentSerial;
            continue;
        }
        if (!active())
            return paused();
        if (blocked())
            return { ok: false, message: `${headline}：${cub.name}已锁定放养` };
        const reply = await cgi.mcRaiseCub(cub.id, 1, uid);
        const raised = check(reply) && readRanchTrainingRaise(reply, currentSerial);
        if (!raised)
            return failed(`放养${cub.name}`, reply);
        ctx.note(`放养${cub.name}刷经验`);
        if (!active())
            return paused();
        // 0x6a6394 checks any positive row, but 0x6a5da8 returns the first matching ID.
        stock[0] = (stock[0] - 1) | 0;
        if (raised.full)
            ctx.onFull();
        if (ctx.isFull())
            return finishTraining(serial);
        if (ctx.betweenRounds && !await ctx.betweenRounds(serial, raised.serial))
            return paused();
        serial = raised.serial;
    }
    return paused();
}
