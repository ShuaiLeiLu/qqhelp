import { desktopJsonKeyHash } from '../../qq/desktopJsonKey.js';
import { isRetryableError } from '../../qq/cgi.js';
import { desktopEcode, experienceInteger as integer } from '../experience.js';
import { guardSnapshot, readMagicRows, shownMagicGuards } from './guardWash.js';
function interrupted(reply) {
    return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil || isRetryableError(reply.data));
}
function missingStamina(guard) {
    const capacity = integer(guard.physical);
    const stamina = integer(guard.leftPhysical);
    return capacity === undefined || stamina === undefined ? 0 : capacity - stamina;
}
/** 0x7299fd handles stamina first, followed by the experience-fruit loop at 0x729b5d. */
export async function feedDesktopMagicGuards(ctx) {
    if (!Array.isArray(ctx.home.show) || !ctx.active())
        return;
    const heroReply = await ctx.cgi.callNC('NCMPHero', {});
    if (!heroReply.ok || interrupted(heroReply) || desktopEcode(heroReply) !== '0')
        return heroReply;
    const heroes = readMagicRows(heroReply.data, 'hero');
    if (!heroes || !ctx.active())
        return;
    // Each displayed slot has its own mutable record in the desktop feeding loop.
    const visible = shownMagicGuards(heroes, ctx.home.show).map(row => ({ ...row }));
    const snapshots = () => visible.map(row => guardSnapshot(row, ctx.heroName));
    ctx.onRead?.(snapshots());
    const guards = visible.filter(guard => (integer(guard.heroId) ?? 0) > 0);
    if (!guards.length)
        return;
    const stockReply = await ctx.cgi.getMagicCrops();
    if (!stockReply.ok || interrupted(stockReply) || desktopEcode(stockReply) !== '0')
        return stockReply;
    const stockById = new Map();
    for (const row of readMagicRows(stockReply.data, 'crop') ?? []) {
        const id = integer(row.crop_id);
        if (id !== undefined)
            stockById.set(id, integer(row.crop_num) ?? 0);
    }
    const fruit = Array.from(stockById).flatMap(([id, stock]) => {
        const config = ctx.catalog.get(id);
        const key = String(id);
        return stock > 0 && config ? [{ ...config, id, stock, key, hash: desktopJsonKeyHash(key) }] : [];
    }).sort((a, b) => b.hash - a.hash || Number(a.key > b.key) - Number(a.key < b.key));
    if (ctx.seen) {
        const snapshot = JSON.stringify([
            guards.map((guard) => [guard.heroIndex, guard.heroId, guard.heroLevel, guard.heroExp, guard.leftPhysical, guard.physical, guard.spriteLevel]),
            fruit.map(({ id, stock }) => [id, stock]),
        ]);
        if (ctx.seen.has(snapshot))
            return;
        ctx.seen.add(snapshot);
    }
    const choose = (type, maxGain) => {
        let best;
        for (const item of fruit) {
            if (item.type === type && item.stock > 0 && item.gain <= maxGain && item.gain >= (best?.gain ?? 1)
                && (type !== 1 || item.id < 14))
                best = item;
        }
        return best;
    };
    const wait = ctx.wait ?? ((ms) => new Promise((resolve) => setTimeout(resolve, ms)));
    const feed = async (guard, item, quantity) => {
        const index = integer(guard.heroIndex);
        await wait(1000);
        if (!ctx.active())
            return { cancelled: true };
        const reply = await ctx.cgi.callNCOnce('NCMPAddFood', { index, id: item.id, num: quantity });
        if (!ctx.active())
            return { cancelled: true };
        const data = reply.data;
        const code = desktopEcode(reply);
        if (interrupted(reply))
            return { stopped: reply };
        if (code !== undefined && code !== '0')
            return { rejected: true };
        if (!reply.ok || code !== '0')
            return { stopped: reply };
        if (item.type === 2) {
            const stamina = integer(data?.leftPhysical);
            if (stamina === undefined || stamina < 0)
                return { stopped: reply };
            guard.leftPhysical = stamina;
        }
        else {
            const level = integer(data?.level);
            const experience = integer(data?.heroExp);
            if (!level || level < 0 || experience === undefined || experience < 0)
                return { stopped: reply };
            guard.heroLevel = level;
            guard.heroExp = experience;
        }
        item.stock -= quantity;
        ctx.onHeroes(snapshots());
        ctx.log(`守卫 #${index} ${item.type === 2 ? '补充体力' : '使用经验果'}，果实 #${item.id} ×${quantity}`);
        return {};
    };
    if (ctx.options.mpAddFood) {
        for (const guard of guards) {
            while (ctx.active()) {
                const gap = missingStamina(guard);
                const item = choose(2, gap);
                if (!item)
                    break;
                const result = await feed(guard, item, Math.min(item.stock, Math.floor(gap / item.gain)));
                if (result.cancelled || result.stopped)
                    return result.stopped;
                if (result.rejected)
                    break;
            }
        }
    }
    const direction = ctx.options.mpToolTarget.includes('最高') ? -1 : 1;
    // 0x729598 tests the level cap, then breaks level ties using current experience.
    while (ctx.options.mpUseTool && ctx.active()) {
        const item = choose(1, Infinity);
        if (!item)
            break;
        const eligible = guards.flatMap((guard) => {
            const level = integer(guard.heroLevel);
            const experience = integer(guard.heroExp);
            const sprites = Array.isArray(guard.spriteLevel)
                ? guard.spriteLevel.filter((value) => (integer(value) ?? -1) !== -1).length : 0;
            return level && level > 0 && level < 30 + sprites * 5 && experience !== undefined && experience >= 0
                ? [{ guard, level, experience }] : [];
        });
        eligible.sort((a, b) => direction * (a.level - b.level || a.experience - b.experience));
        if (!eligible.length)
            break;
        const result = await feed(eligible[0].guard, item, 1);
        if (result.cancelled || result.stopped || result.rejected)
            return result.stopped;
    }
}
