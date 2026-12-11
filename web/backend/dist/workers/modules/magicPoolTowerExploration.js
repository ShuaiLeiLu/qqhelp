import { isRetryableError } from '../../qq/cgi.js';
import { experienceInteger as integer, experienceReply } from '../experience.js';
const width = 6;
const cellCount = width * width;
const ascending = Array.from({ length: cellCount }, (_, offset) => offset + 1);
const descending = [...ascending].reverse();
const enemy = (cell) => cell.type === 2 || cell.type === 4;
/** 0x733ae1 and 0x734405 select the friendly side separately in each combat round. */
function battleDamage(history) {
    if (!history || typeof history !== 'object' || !('roundList' in history) || !Array.isArray(history.roundList))
        return;
    let total = 0;
    let healed = false;
    for (const rawRound of history.roundList) {
        if (!rawRound || typeof rawRound !== 'object')
            return;
        const round = rawRound;
        const end = round.endData;
        const heroes = end?.[integer(round.flag) === 1 ? 'heroListA' : 'heroListB'];
        if (!Array.isArray(heroes))
            return;
        for (const hero of heroes) {
            const loss = integer(hero?.lostBlood);
            if (loss === undefined)
                return;
            total += loss;
            if (loss < 0)
                healed = true;
        }
    }
    if (Number.isSafeInteger(total))
        return { total, healed };
}
class TowerBoard {
    cells = Array.from({ length: cellCount + 1 }, () => ({ type: 0, status: 0, reachable: false }));
    constructor(rows) {
        for (const row of rows) {
            if (!row || typeof row !== 'object')
                continue;
            const record = row;
            const id = integer(record.id);
            const status = integer(record.status);
            const type = integer(record.type);
            if (id === undefined || id < 1 || id > cellCount || status === undefined || type === undefined)
                continue;
            const cell = this.cells[id];
            cell.type = type;
            cell.status = status;
            if (enemy(cell) ? status === 2 : (type === 0 || type === 1 || type === 3) && status === 1)
                this.open(id);
        }
    }
    open(id) {
        this.cells[id].reachable = false;
        if (id % width !== 0)
            this.reveal(id + 1);
        if (id % width !== 1)
            this.reveal(id - 1);
        if (id + width <= cellCount)
            this.reveal(id + width);
        if (id - width >= 1)
            this.reveal(id - width);
    }
    reveal(id) {
        this.cells[id].reachable = this.cells[id].status === 0;
    }
    canAdvance(onlyBoss) {
        if (!this.cells.some((cell) => cell.type === 4 && cell.status === 2))
            return false;
        return onlyBoss || (this.cells.filter((cell) => cell.type === 2 && cell.status === 2).length >= 3
            && this.cells.filter((cell) => cell.type === 3 && cell.status === 1).length >= 3);
    }
}
/** 0x735ce8 checks revealed enemies, then reachable cells in descending and ascending order. */
export async function exploreDesktopMagicTower(ctx) {
    const attempts = integer(ctx.home.vt1133);
    const guard = Array.isArray(ctx.home.show) ? integer(ctx.home.show[0]) : undefined;
    if (!ctx.active() || attempts === undefined || (guard ?? 0) <= 0 || !Array.isArray(ctx.home.data))
        return {};
    if (attempts <= 0)
        return { exhausted: true };
    const board = new TowerBoard(ctx.home.data);
    const wait = ctx.wait ?? ((milliseconds) => new Promise((resolve) => setTimeout(resolve, milliseconds)));
    const advance = async () => {
        if (!ctx.active())
            return {};
        const reply = await ctx.cgi.callNCOnce('NCMPTowerUP', {});
        if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil)
            return { stopped: reply };
        if (integer(experienceReply(reply)?.ecode) === 0 && ctx.active())
            ctx.onAdvance();
        return { readHome: true, attemptedAdvance: true };
    };
    if (board.canAdvance(ctx.onlyBoss))
        return advance();
    const passes = [
        { ids: descending, ready: (cell) => enemy(cell) && cell.status === 1 },
        { ids: descending, ready: (cell) => cell.reachable },
        { ids: ascending, ready: (cell) => cell.reachable },
    ];
    for (const { ids, ready } of passes) {
        for (const id of ids) {
            const cell = board.cells[id];
            if (!ready(cell))
                continue;
            let previousReveal;
            while (ctx.active()) {
                await wait(1000);
                if (!ctx.active())
                    return {};
                const reply = await ctx.cgi.callNCOnce('NCMPTowerDig', { from: 1, index: id });
                if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil)
                    return { stopped: reply };
                if (!ctx.active())
                    return {};
                const code = integer(reply.data?.ecode);
                if (code === -10)
                    return { exhausted: true };
                if (code === undefined || isRetryableError(reply.data))
                    return { readHome: true, stopped: reply };
                if (code !== 0)
                    break;
                const data = experienceReply(reply);
                const remaining = integer(data?.vt1133);
                const type = integer(data?.type);
                const status = integer(data?.status);
                if (remaining === undefined || remaining < 0)
                    return { readHome: true };
                if (type === undefined || status === undefined)
                    return { exhausted: remaining === 0, readHome: true };
                cell.type = type;
                cell.status = status;
                ctx.onDig(id, cell);
                if (enemy(cell) && status === 1) {
                    if (integer(data?.isSucc) === 0)
                        return { withdrawal: { cause: 'defeat' } };
                    if (remaining === 0)
                        return { exhausted: true };
                    if (previousReveal !== undefined && remaining >= previousReveal)
                        return { readHome: true };
                    previousReveal = remaining;
                    continue;
                }
                if (enemy(cell) && status === 2) {
                    const damage = battleDamage(data?.history);
                    if (!damage?.healed && ctx.active()) {
                        const stopped = await ctx.onBattleWon?.();
                        if (stopped?.authExpired || stopped?.banUntil || stopped?.freqCooldownUntil)
                            return { stopped };
                    }
                    if (!ctx.active())
                        return {};
                    if (damage && ctx.battleLossLimit !== undefined && damage.total >= ctx.battleLossLimit) {
                        return { withdrawal: { cause: 'damage', damage: damage.total } };
                    }
                }
                if (remaining === 0)
                    return { exhausted: true };
                board.open(id);
                if (board.canAdvance(ctx.onlyBoss))
                    return advance();
                break;
            }
            if (!ctx.active())
                return {};
        }
    }
    return {};
}
