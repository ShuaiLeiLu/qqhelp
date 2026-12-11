import { experienceInteger as integer } from '../experience.js';
const width = 100;
const chestDelay = { 5: 61, 6: 151, 7: 601 };
const chestNames = { 5: '初级宝箱', 6: '中级宝箱', 7: '高级宝箱' };
const adjacent = [[-1, 0], [0, -1], [1, 0], [0, 1]];
function row(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
function success(reply) {
    const data = row(reply.data);
    if (reply.ok && data && (data.ecode === 0 || data.ecode === '0'))
        return data;
}
function pickaxes(data) {
    return (integer(data.vt1033) ?? 0) + (integer(data.vt1029) ?? 0);
}
class TreasureMap {
    plots = new Map();
    at(row, column) {
        if (row >= 0 && column >= 0 && column < width)
            return this.plots.get(row * width + column + 1);
    }
    /** 0x6b83a8 merges the returned plots into the current map. */
    merge(items, level) {
        for (const item of items) {
            const data = row(item);
            const id = integer(data?.id);
            const type = integer(data?.type);
            const status = integer(data?.status);
            if (!id || id < 1 || !type || type < 1 || status === undefined)
                continue;
            const stamp = integer(data?.stamp) ?? 0;
            this.plots.set(id, {
                id, row: Math.floor((id - 1) / width), column: (id - 1) % width, type, status,
                readyAt: stamp ? stamp + (chestDelay[type] ?? 0) : 0,
                reachable: this.plots.get(id)?.reachable ?? false, exposed: 0,
            });
        }
        for (const plot of this.plots.values()) {
            plot.exposed = 0;
            if (plot.status === 0) {
                for (const [dy, dx] of adjacent) {
                    for (const distance of [1, 2]) {
                        const y = plot.row + dy * distance;
                        const x = plot.column + dx * distance;
                        if (y >= 0 && x >= 0 && !this.at(y, x))
                            plot.exposed++;
                    }
                }
            }
            else if (plot.status === 1 || plot.status === 2) {
                for (const [dy, dx] of adjacent) {
                    const next = this.at(plot.row + dy, plot.column + dx);
                    if (next)
                        next.reachable = next.status === 0 && (chestDelay[next.type] !== undefined || next.type <= level);
                }
            }
        }
    }
    /** 0x6b8d20 visits the grid backwards. An already opening chest ends the scan. */
    select() {
        let fallback;
        let target;
        let foundChest = false;
        let largestChest = 0;
        let distance = Infinity;
        for (const plot of [...this.plots.values()].sort((a, b) => b.id - a.id)) {
            if (!foundChest && plot.status === 0 && plot.reachable && plot.exposed >= (fallback?.exposed ?? 0))
                fallback = plot;
            if (chestDelay[plot.type] === undefined)
                continue;
            if (plot.status === 1)
                return plot;
            if (plot.status !== 0 || plot.readyAt !== 0)
                continue;
            foundChest = true;
            if (plot.reachable) {
                if (plot.type > largestChest) {
                    largestChest = plot.type;
                    target = plot;
                    distance = 0;
                }
            }
            else if (distance > 0) {
                const next = this.searchFrontier(plot, target, distance);
                target = next.target;
                distance = next.distance;
            }
        }
        return target ?? fallback;
    }
    searchFrontier(chest, target, distance) {
        for (let dy = 0; dy <= width && dy <= distance; dy++) {
            for (let dx = 0; dx <= width && dy + dx <= distance; dx++) {
                const corners = [
                    this.at(chest.row + dy, chest.column + dx), this.at(chest.row + dy, chest.column - dx),
                    this.at(chest.row - dy, chest.column + dx), this.at(chest.row - dy, chest.column - dx),
                ];
                for (const plot of corners) {
                    if (plot?.reachable && plot.status === 0 && plot.exposed >= (target?.exposed ?? 0)) {
                        target = plot;
                        distance = dy + dx;
                    }
                }
            }
        }
        return { target, distance };
    }
    get(id) { return this.plots.get(id); }
}
export class RanchTreasure {
    map = new TreasureMap();
    level = 0;
    tools = 0;
    ready = false;
    selected;
    reading;
    writing;
    get hasMap() { return this.ready; }
    refresh(context) {
        if (this.reading)
            return this.reading;
        const pending = (this.writing ?? Promise.resolve(true)).then((ok) => ok && this.readHome(context)).finally(() => {
            if (this.reading === pending)
                this.reading = undefined;
        });
        this.reading = pending;
        return pending;
    }
    async tick(context) {
        if (this.reading || this.writing || !this.ready || !context.active())
            return;
        if (this.selected === undefined)
            this.selected = this.map.select() ?? null;
        const target = this.selected;
        if (!target)
            return;
        const harvest = target.status === 1;
        if (harvest ? context.now() <= target.readyAt : this.tools <= 0)
            return;
        const pending = this.act(context, target, harvest).finally(() => {
            if (this.writing === pending)
                this.writing = undefined;
        });
        this.writing = pending;
        await pending;
    }
    async readHome(context) {
        if (!context.active())
            return false;
        const reply = await context.cgi.callMC('GetMCXunBaoHome');
        if (!context.check(reply))
            return false;
        const data = success(reply);
        if (data) {
            if (Array.isArray(data.land)) {
                // 0x6b8221 merges the grid before 0x6b824c stores the new level.
                this.map.merge(data.land, this.level);
                this.selected = undefined;
                this.ready = true;
            }
            this.level = integer(data.level) ?? 0;
            this.tools = pickaxes(data);
        }
        return true;
    }
    async act(context, target, harvest) {
        const reply = await context.cgi.callMCOnce(harvest ? 'MCXunBaoHarvest' : 'MCXunBaoDig', { index: target.id });
        if (!context.check(reply))
            return false;
        const data = success(reply);
        if (!data) {
            this.ready = false;
            return this.readHome(context);
        }
        this.tools = pickaxes(data);
        target.status = harvest ? 2 : 1;
        target.reachable = false;
        if (!harvest && Array.isArray(data.land))
            this.map.merge(data.land, this.level);
        const chest = chestNames[target.type];
        if (harvest) {
            const rewards = Array.isArray(data.pkg) ? data.pkg.flatMap((value) => {
                const prize = row(value);
                const amount = integer(prize?.num);
                return typeof prize?.name === 'string' && amount !== undefined ? [`${prize.name}×${amount}`] : [];
            }) : [];
            context.note(`打开${chest}`, rewards.join('、') || `坐标 ${target.id}`);
        }
        else if (chest) {
            const current = this.map.get(target.id) ?? target;
            current.status = 1;
            current.readyAt = context.now() + chestDelay[target.type];
            context.note(`开启${chest}`, `坐标 ${target.id}`);
        }
        else {
            context.note('牧场寻宝挖掘', `${target.type} 级地块 ${target.id}，剩余镐头 ${this.tools}`);
        }
        this.selected = undefined;
        return true;
    }
}
