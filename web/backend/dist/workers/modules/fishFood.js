import { experienceInteger as integer, experienceReply } from '../experience.js';
import { readFishBag } from './fishStock.js';
import { withMusselWork } from './mussel.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchRosterName } from './ranchInventoryFields.js';
function readTools(catalog) {
    const tools = new Map();
    for (const row of catalog) {
        if (ranchInventoryInt64(row.type) !== 24n)
            continue;
        const id = ranchInventoryInt32(row.tId);
        if (tools.has(id))
            continue;
        const name = ranchRosterName(row.tName);
        tools.set(id, { name, effect: ranchInventoryInt32(row.effect), coupon: name.includes('点券') });
    }
    return tools;
}
function stockWithEffects(tools, bag) {
    return bag.flatMap((row) => {
        if (ranchInventoryInt32(row.type) !== 24)
            return [];
        const id = ranchInventoryInt32(row.fId);
        const amount = ranchInventoryInt32(row.amount);
        const tool = tools.get(id);
        if (!tool)
            return [];
        return [{ ...tool, id, amount }];
    });
}
/** The monitor recalculates 0x6f2cd0's phase from p and the three cycle boundaries. */
function feedCandidates(input, fish, now) {
    if (input.options.fishFoodRule === 'none')
        return [];
    return fish.flatMap(row => {
        const id = integer(row?.fid);
        const slot = integer(row?.i);
        const planted = integer(row?.p);
        const info = id === undefined ? undefined : input.game.fish(id);
        const cycles = info?.growthSeconds;
        if (!info || id === undefined || slot === undefined || slot < 0 || planted === undefined || planted <= 0 || planted > now
            || !cycles || cycles.length < 3)
            return [];
        const coupon = info.couponPrice > 0;
        if (coupon && !input.options.useDqFish)
            return [];
        const stage = cycles.slice(0, 3).findIndex(boundary => now - planted < boundary);
        if (stage < 0 || (stage < 2 && input.options.fishFoodRule === 'beforeHarvest') || integer(row.f) === stage + 1)
            return [];
        return [{ slot, id, planted, stage, mature: planted + cycles[2], coupon }];
    });
}
function inFeedWindow(fish, effect, now) {
    const remaining = fish.mature - now;
    return remaining > 0 && (fish.stage < 2 || (remaining >= Math.floor(effect / 2) && remaining <= effect));
}
function leastOrdinaryEffect(stock) {
    return stock.reduce((first, tool) => !tool.coupon && tool.effect > 0 && (!first || tool.effect < first.effect) ? tool : first, undefined);
}
function firstInStock(stock, coupon) {
    return stock.find(tool => tool.coupon === coupon && tool.amount > 0);
}
function interrupted(reply) {
    return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
}
export class DesktopFishFeeding {
    tools;
    bag;
    stock;
    stockRetryAt = 0;
    pondRetryAt = 0;
    attempted = new Map();
    foodName(id) {
        return this.tools?.get(id)?.name;
    }
    get currentBag() {
        return this.bag;
    }
    observeBag(reply) {
        const rows = readFishBag(reply);
        if (!rows)
            return false;
        this.bag = rows;
        this.stock = this.tools && stockWithEffects(this.tools, rows);
        return true;
    }
    observeCatalog(reply) {
        const rows = readFishBag(reply);
        if (!rows)
            return false;
        this.tools = readTools(rows);
        this.stock = this.bag && stockWithEffects(this.tools, this.bag);
        return true;
    }
    invalidateStock() {
        this.bag = undefined;
        this.stock = undefined;
        this.stockRetryAt = 0;
    }
    candidates(input, fish = input.fish) {
        return feedCandidates(input, fish, input.now()).filter(row => {
            const previous = this.attempted.get(row.slot);
            return !previous || previous.id !== row.id || previous.stage !== row.stage || row.planted > previous.planted;
        });
    }
    due(input, fish = input.fish) {
        const now = input.now();
        if (now < this.pondRetryAt)
            return false;
        const candidates = this.candidates(input, fish);
        if (!candidates.length)
            return false;
        if (!this.stock)
            return now >= this.stockRetryAt;
        const ordinary = firstInStock(this.stock, false) && leastOrdinaryEffect(this.stock);
        const coupon = firstInStock(this.stock, true);
        return candidates.some(row => {
            const food = row.coupon ? coupon : ordinary;
            return food && inFeedWindow(row, food.effect, now);
        });
    }
    async readStock(input, forceBag = false) {
        if (forceBag)
            this.invalidateStock();
        this.stockRetryAt = input.now() + 15;
        const actor = { uIdx: input.uid, uinY: input.qq };
        if (!this.bag) {
            const reply = await input.cgi.callNCOnce('NCBag', actor);
            if (!input.active() || !this.observeBag(reply))
                return reply;
        }
        if (!this.tools) {
            const catalog = await input.cgi.callNCOnce('NCTool', actor);
            if (!input.active() || !this.observeCatalog(catalog))
                return catalog;
        }
    }
    async readPond(input) {
        const reply = await input.cgi.callNCOnce('MyFish', { ownerId: input.uid });
        const home = experienceReply(reply);
        if (!input.active() || interrupted(reply))
            return { reply };
        if (!Array.isArray(home?.fish)) {
            if (home && (integer(home.open) === 0 || integer(home.reg) === 0))
                input.onHome(home);
            this.pondRetryAt = input.now() + 15;
            return { reply };
        }
        input.onHome(home);
        if (integer(home.open) === 0 || integer(home.reg) === 0)
            return { reply };
        return { reply, fish: home.fish };
    }
    /** 0x768fb2 and 0x7693d5 dispatch ordinary and coupon feed as separate passes. */
    async run(input) {
        return withMusselWork(input.cgi, async () => {
            let fish = input.currentFish?.() ?? input.fish;
            if (!input.active() || !this.due(input, fish))
                return;
            if (!this.stock) {
                const stopped = await this.readStock(input);
                if (stopped)
                    return stopped;
                fish = input.currentFish?.() ?? fish;
            }
            // The desktop worker checks the cached pond before writing and reads it after each feed pass.
            for (const coupon of [false, true]) {
                if (coupon && !input.options.useDqFish)
                    break;
                let attempted = false;
                const stock = this.stock;
                if (!stock)
                    return;
                let ordinary = leastOrdinaryEffect(stock);
                for (const row of this.candidates(input, fish)) {
                    if (!input.active())
                        return;
                    if (row.coupon !== coupon)
                        continue;
                    const evaluated = coupon ? firstInStock(stock, true) : ordinary;
                    if (!evaluated || !inFeedWindow(row, evaluated.effect, input.now()))
                        continue;
                    const tool = evaluated.amount > 0 ? evaluated : firstInStock(stock, coupon);
                    if (!tool)
                        continue;
                    if (!coupon)
                        ordinary = tool;
                    const fed = await input.cgi.callNCOnce('UseFishTool', { uIdx: input.uid, uinY: input.qq, tid: tool.id, index: row.slot });
                    if (!input.active() || interrupted(fed))
                        return fed;
                    this.attempted.set(row.slot, row);
                    attempted = true;
                    const data = fed.data;
                    if (fed.ok && ranchInventoryInt64(data?.code) === 1n) {
                        tool.amount--;
                        input.onAction(`对自己渔场第 [${row.slot + 1}] 号鱼喂鱼食[${tool.name}]`);
                    }
                    else if (!data || typeof data !== 'object') {
                        // Reconcile an uncertain deduction before using the remaining stock.
                        break;
                    }
                }
                if (!attempted)
                    continue;
                const stopped = await this.readStock(input, true);
                if (stopped && interrupted(stopped))
                    return stopped;
                if (!input.active())
                    return;
                const pond = await this.readPond(input);
                if (!pond.fish)
                    return pond.reply;
                if (stopped)
                    return stopped;
                fish = pond.fish;
            }
        });
    }
}
