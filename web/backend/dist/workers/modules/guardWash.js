import { isRetryableError } from '../../qq/cgi.js';
import { desktopEcode, experienceReply } from '../experience.js';
const FRUIT_PER_ROUND = 50;
const MIN_SELECTABLE_FRUIT = 5;
const HERO_MAX_LEVEL = 30;
const SESSION_CHANGED = '账号会话已变化，请同步后重新选择守卫';
function integer(value) {
    const parsed = typeof value === 'string' && /^-?\d+$/.test(value) ? Number(value) : value;
    return typeof parsed === 'number' && Number.isSafeInteger(parsed) ? parsed : undefined;
}
export function readMagicRows(data, key) {
    if (!data || typeof data !== 'object')
        return null;
    const value = data[key];
    return Array.isArray(value)
        ? value.filter((row) => Boolean(row && typeof row === 'object' && !Array.isArray(row)))
        : null;
}
export function guardSnapshot(row, heroName) {
    const heroId = integer(row.heroId) ?? 0;
    const level = integer(row.heroLevel) ?? 0;
    const name = heroName?.(heroId) ?? '';
    const physical = integer(row.physical) ?? 0;
    return {
        index: integer(row.heroIndex) ?? 0,
        heroId,
        name: `${name} (Lv.${level})`,
        level,
        attack: integer(row.attack) ?? 0,
        attackCanAdd: integer(row.attackCanAdd) ?? 0,
        defend: integer(row.defend) ?? 0,
        defendCanAdd: integer(row.defendCanAdd) ?? 0,
        physical,
        leftPhysical: integer(row.leftPhysical) ?? 0,
        physicalCanAdd: integer(row.physicalCanAdd) ?? 0,
    };
}
/** 0x7276a6–0x7276e3 matches show slots to heroIndex before populating the displayed roster. */
export function shownMagicGuards(heroes, show) {
    return show.flatMap((value) => {
        const index = integer(value);
        if (index === undefined || index <= 0)
            return [];
        return heroes.filter(row => integer(row.heroIndex) === index);
    });
}
export function readMagicGuardSnapshots(data, show, heroName) {
    const rows = readMagicRows(data, 'hero');
    return rows && Array.isArray(show) ? shownMagicGuards(rows, show).map(row => guardSnapshot(row, heroName)) : null;
}
function remaining(guard) {
    return [guard.attackCanAdd, guard.defendCanAdd, guard.physicalCanAdd];
}
function sameWashAttributes(left, right) {
    return left.attack === right.attack && left.defend === right.defend && left.physical === right.physical
        && left.attackCanAdd === right.attackCanAdd && left.defendCanAdd === right.defendCanAdd
        && left.physicalCanAdd === right.physicalCanAdd;
}
function reached(guard, mode) {
    const [attack, defend, physical] = remaining(guard);
    return mode === 'any' ? attack === 0 || defend === 0 || physical === 0 : ((attack + defend + physical) | 0) <= 0;
}
function replyDetail(reply) {
    const data = reply?.data;
    const message = [data?.direction, data?.errorContent, reply?.message].find((value) => typeof value === 'string' && value.trim() && value !== 'ok');
    return String(message || '未取得有效响应');
}
function replyError(reply, label, ctx) {
    if (reply?.authExpired)
        ctx.onAuthExpired(reply.message);
    return `${label}失败：${replyDetail(reply)}`;
}
function interrupted(reply) {
    return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
}
async function readWashState(ctx, index, expectedHeroId, refreshHome, heroRow) {
    if (!ctx.active())
        return { message: SESSION_CHANGED };
    let show = ctx.cachedShow();
    if (refreshHome || !Array.isArray(show)) {
        // 0x726050 先读魔法池首页，再由 0x727498、0x72b380 读守卫与果实库存。
        const home = await ctx.readHome().catch(() => undefined);
        if (!ctx.active())
            return { message: SESSION_CHANGED };
        if (!home || interrupted(home) || isRetryableError(home.data))
            return { message: replyError(home ?? null, '读取魔法池首页', ctx) };
        const opened = experienceReply(home);
        if (!opened)
            return { message: replyError(home, '读取魔法池首页', ctx) };
        show = opened.show;
    }
    if (!Array.isArray(show))
        return { message: '读取魔法池首页失败：响应缺少出战守卫列表' };
    const heroReply = await ctx.cgi.callNC('NCMPHero', {}).catch(() => null);
    if (!ctx.active())
        return { message: SESSION_CHANGED };
    if (!heroReply?.ok || desktopEcode(heroReply) !== '0' || interrupted(heroReply) || isRetryableError(heroReply.data))
        return { message: replyError(heroReply, '读取守卫', ctx) };
    const roster = readMagicRows(experienceReply(heroReply), 'hero');
    if (!roster)
        return { message: '读取守卫失败：响应缺少有效守卫列表' };
    const records = shownMagicGuards(roster, show);
    const heroes = records.map(row => guardSnapshot(row, ctx.heroName));
    const matched = heroRow ?? heroes.findIndex(hero => hero.index === index
        && (expectedHeroId === undefined || hero.heroId === expectedHeroId));
    const guard = heroes[matched];
    if (!guard || guard.index !== index || guard.heroId <= 0
        || (expectedHeroId !== undefined && guard.heroId !== expectedHeroId)) {
        ctx.updateHeroes(heroes);
        return { message: '选中的守卫已变化，请同步后重新选择' };
    }
    const record = records[matched];
    const required = [
        record.heroId, record.heroLevel, record.attack, record.defend, record.physical,
        record.attackCanAdd, record.defendCanAdd, record.physicalCanAdd,
    ];
    if (guard.level <= 0 || required.some((value) => integer(value) === undefined)) {
        return { message: '读取守卫失败：响应缺少等级或洗练属性' };
    }
    ctx.updateHeroes(heroes);
    const cropReply = await ctx.cgi.getMagicCrops().catch(() => null);
    if (!ctx.active())
        return { message: SESSION_CHANGED };
    if (!cropReply?.ok || desktopEcode(cropReply) !== '0' || interrupted(cropReply) || isRetryableError(cropReply.data))
        return { message: replyError(cropReply, '读取洗练果库存', ctx) };
    const crops = readMagicRows(experienceReply(cropReply), 'crop');
    if (!crops)
        return { message: '读取洗练果库存失败：响应缺少有效果实列表' };
    const fruit = new Map();
    for (const crop of crops) {
        const id = integer(crop.crop_id);
        const count = integer(crop.crop_num ?? 0);
        if (id !== undefined && id > 0 && count !== undefined && ctx.cropType(id) === 3)
            fruit.set(id, count);
    }
    return { state: { heroes, guard, fruit } };
}
function deltas(data) {
    if (!data || typeof data !== 'object' || isRetryableError(data))
        return null;
    const reply = data;
    if (reply.ecode !== 0 && reply.ecode !== '0')
        return null;
    // The desktop JSON integer accessor returns zero for absent properties and JSON null.
    const attack = integer(reply.addAttack ?? 0);
    const defend = integer(reply.addDefend ?? 0);
    const physical = integer(reply.addPhysical ?? 0);
    if (attack === undefined || defend === undefined || physical === undefined)
        return null;
    return [attack, defend, physical];
}
function describeUnconfirmed(attempt, state, mode) {
    const stock = state.fruit.get(attempt.fruitId);
    const fruit = `洗练果 #${attempt.fruitId}`;
    const inventory = stock === undefined ? `回读库存中未列出${fruit}`
        : stock === attempt.stock ? `回读${fruit} 库存仍为 ${stock}`
            : `回读${fruit} 库存由 ${attempt.stock} 变为 ${stock}`;
    const attributes = reached(state.guard, mode)
        ? '回读已达到所选洗练条件'
        : sameWashAttributes(attempt.guard, state.guard)
            ? '回读守卫属性未变化'
            : '回读守卫属性已变化，尚未达到所选条件';
    return `${attributes}，${inventory}`;
}
export async function washGuard(ctx, index, expectedHeroId, mode, heroRow) {
    if (!Number.isSafeInteger(index) || index <= 0)
        return { ok: false, message: '请先选择守卫' };
    const initial = await readWashState(ctx, index, expectedHeroId, false, heroRow);
    if ('message' in initial)
        return { ok: false, message: initial.message };
    let state = initial.state;
    const heroId = state.guard.heroId;
    if (state.guard.level < HERO_MAX_LEVEL && (mode === 'all' || reached(state.guard, 'any'))) {
        return {
            ok: false,
            message: mode === 'all' ? '守卫未达到 30 级，无法使用全部洗练' : '守卫已有一项为 0，未再洗练',
        };
    }
    const wait = ctx.wait ?? ((milliseconds) => new Promise((resolve) => setTimeout(resolve, milliseconds)));
    let rounds = 0;
    let repeat;
    let problem = '';
    let attempted;
    let acknowledged;
    do {
        repeat = false;
        while (!reached(state.guard, mode)) {
            let fruitId = 0;
            for (const [id, count] of state.fruit) {
                if (id > fruitId && count >= MIN_SELECTABLE_FRUIT)
                    fruitId = id;
            }
            if (fruitId === 0) {
                problem = '没有足够的洗练果';
                break;
            }
            const stock = state.fruit.get(fruitId) ?? 0;
            const attempt = { guard: state.guard, fruitId, stock };
            const previous = remaining(state.guard);
            const minimum = Math.min(...previous);
            await wait(1000);
            if (!ctx.active())
                return { ok: false, message: SESSION_CHANGED };
            const reply = await ctx.cgi.callNCOnce('NCMPAddFood', { index, id: fruitId, num: FRUIT_PER_ROUND }).catch(() => null);
            if (!ctx.active())
                return { ok: false, message: SESSION_CHANGED };
            if (reply && interrupted(reply)) {
                const message = replyError(reply, '守卫洗练', ctx);
                return { ok: false, message: rounds ? `已确认 ${rounds} 轮洗练。${message}` : message };
            }
            const delta = reply?.ok ? deltas(reply.data) : null;
            if (!delta) {
                const code = integer(reply?.data?.ecode);
                if (code !== undefined && code !== 0 && !isRetryableError(reply?.data)) {
                    problem = replyError(reply, '守卫洗练', ctx);
                }
                else {
                    attempted = attempt;
                    problem = `洗练回包待确认（${replyDetail(reply)}）`;
                }
                break;
            }
            rounds++;
            acknowledged = attempt;
            state.fruit.set(fruitId, stock - FRUIT_PER_ROUND);
            const [attack, defend, physical] = delta;
            const guard = {
                ...state.guard,
                attack: (state.guard.attack + attack) | 0,
                defend: (state.guard.defend + defend) | 0,
                physical: (state.guard.physical + physical) | 0,
                attackCanAdd: (state.guard.attackCanAdd - attack) | 0,
                defendCanAdd: (state.guard.defendCanAdd - defend) | 0,
                physicalCanAdd: (state.guard.physicalCanAdd - physical) | 0,
            };
            state.heroes = state.heroes.map(hero => hero === state.guard ? guard : hero);
            state.guard = guard;
            ctx.updateHeroes(state.heroes);
            ctx.log(`守卫洗练 #${index}，果实 #${fruitId} ×${FRUIT_PER_ROUND}，剩余攻击 ${guard.attackCanAdd} / 防御 ${guard.defendCanAdd} / 体力 ${guard.physicalCanAdd}`);
            // 0x725555 sets the menu's repeat flag when a minimum attribute gained zero.
            repeat = delta.some((change, i) => change === 0 && previous[i] === minimum);
            if (repeat)
                break;
        }
        // 0x76f12f / 0x76f271 refresh after every pass, then check only the repeat flag.
        const refreshed = await readWashState(ctx, index, heroId, true, heroRow);
        if ('message' in refreshed) {
            problem = [problem, refreshed.message].filter(Boolean).join('。');
            break;
        }
        state = refreshed.state;
        if (attempted) {
            const note = describeUnconfirmed(attempted, state, mode);
            const confirmed = rounds ? `已确认 ${rounds} 轮洗练。` : '';
            return { ok: reached(state.guard, mode), message: `${confirmed}${problem}。${note}` };
        }
    } while (repeat);
    const completed = !problem && reached(state.guard, mode);
    if (completed) {
        const stock = acknowledged && state.fruit.get(acknowledged.fruitId);
        const note = acknowledged && stock === acknowledged.stock
            ? `。回读洗练果 #${acknowledged.fruitId} 库存仍为 ${stock}` : '';
        return { ok: true, message: rounds ? `洗练完成，共 ${rounds} 轮${note}` : '已达到所选洗练条件' };
    }
    const message = problem || (acknowledged && sameWashAttributes(acknowledged.guard, state.guard)
        ? '回读仍为本轮提交前的守卫属性，尚未达到所选条件'
        : '读回的守卫状态尚未达到所选洗练条件');
    return { ok: false, message: rounds ? `已确认 ${rounds} 轮洗练。${message}` : message };
}
