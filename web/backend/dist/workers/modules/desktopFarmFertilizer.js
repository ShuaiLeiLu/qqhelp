import { experienceInteger as integer } from '../experience.js';
import { ranchInventoryInt64 } from './ranchInventoryFields.js';
import { cropPhaseAt, isGrowing, nativeSeedLandBitmap, ordinaryCropMaturesAt } from './farmOutput.js';
import { isLegacyVipLand } from './farmVip.js';
const row = (value) => value && typeof value === 'object' && !Array.isArray(value) ? value : undefined;
const ordinary = (tool) => !tool.name.includes('有机') && !tool.name.includes('点券');
const legacyPriorities = new Map([['normal', 1], ['speed', 2], ['high', 3], ['super', 7]]);
/** 0x6f0c48 uses the configured daily start and an eight-hour window, including yesterday's start. */
function inHealthWindow(home, now) {
    const mode = row(row(home.user)?.healthMode);
    if (!mode || (mode.set !== true && integer(mode.set) !== 1 && mode.set !== 'true'))
        return false;
    const begin = integer(mode.beginTime);
    const end = integer(mode.endTime);
    if (begin === undefined || end === undefined || now < begin || now > end)
        return false;
    // 0x6f0c48 passes LeftStr(time, 2) and RightStr(time, 2) to StrToIntDef with default zero.
    const time = typeof mode.time === 'string' ? mode.time : '';
    const hour = integer(time.slice(0, 2).trim()) ?? 0;
    const minute = integer(time.slice(-2).trim()) ?? 0;
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59)
        return false;
    const seconds = (now + 8 * 3600) % 86400;
    const elapsed = (seconds - (hour * 60 + minute) * 60 + 86400) % 86400;
    return elapsed <= 8 * 3600;
}
/** 0x6eff24 calculates the phase from q, including land speed and the minimum phase of later seasons. */
function currentStage(land, crop, season, elapsed) {
    const boundaries = crop.growthStageSeconds;
    if (!boundaries?.length)
        return 0;
    const bitmap = integer(land.bitmap2) ?? 0;
    const boost = crop.seedLand !== undefined && nativeSeedLandBitmap(crop.seedLand) < bitmap;
    const [numerator, denominator] = !boost ? [1, 1] : bitmap === 2 || bitmap === 4 ? [4, 5]
        : bitmap === 8 ? [3, 4] : bitmap === 16 || bitmap === 32 ? [18, 25] : [1, 1];
    const stage = cropPhaseAt(boundaries, elapsed, numerator, denominator);
    return stage && Math.max(stage, season > 0 ? 3 : 1);
}
function candidates(home, options, now, cropFor, seasonal) {
    const rule = options.fertilizeRule;
    if ((rule !== 'beforeHarvest' && rule !== 'everyStage' && !legacyPriorities.has(rule)) || !Array.isArray(home.farmlandStatus))
        return [];
    const health = inHealthWindow(home, now);
    const separateVipSlots = Array.isArray(home.newland);
    return home.farmlandStatus.flatMap((value, place) => {
        const land = row(value);
        if (!land)
            return [];
        const id = integer(land.a) ?? 0;
        if (id <= 0 || !isGrowing(integer(land.b)) || seasonal(id))
            return [];
        if (isLegacyVipLand(land, separateVipSlots))
            return [];
        const crop = cropFor(id);
        if (!crop)
            return [];
        const coupon = (crop.seedCouponPrice ?? 0) > 0;
        if (coupon ? !options.useDqTool : health || crop.organicSeed)
            return [];
        const planted = integer(land.q);
        const mature = ordinaryCropMaturesAt(land, crop);
        if (planted === undefined || planted > now || mature === undefined || mature <= now)
            return [];
        const season = integer(land.j) ?? 0;
        const phase = currentStage(land, crop, season, now - planted);
        if (phase <= 0 || phase >= 6 || (integer(land.o) ?? 0) >= phase)
            return [];
        if (options.fertilizeRule === 'beforeHarvest' && phase !== crop.lastGrowthStage)
            return [];
        return [{ place, crop, phase, season, planted, mature, coupon }];
    });
}
function toolsById(reply) {
    if (!reply.ok || !Array.isArray(reply.data))
        return;
    const tools = new Map();
    for (const value of reply.data) {
        const entry = row(value);
        const id = integer(entry?.tId);
        const seconds = integer(entry?.effect);
        if (integer(entry?.type) === 3 && id !== undefined && id > 0 && !tools.has(id)
            && seconds !== undefined && seconds >= 0 && typeof entry?.tName === 'string') {
            tools.set(id, { id, name: entry.tName, seconds });
        }
    }
    return tools;
}
function stockedTools(reply, tools) {
    if (!reply.ok || !Array.isArray(reply.data))
        return;
    return reply.data.flatMap(value => {
        const entry = row(value);
        const tool = integer(entry?.type) === 3 ? tools.get(integer(entry?.tId) ?? 0) : undefined;
        const amount = integer(entry?.amount);
        return tool && amount !== undefined && amount >= 0 ? [{ ...tool, amount }] : [];
    });
}
function configuredTool(tools, options) {
    const legacy = legacyPriorities.get(options.fertilizeRule);
    if (legacy !== undefined)
        return tools.get(legacy);
    const priority = options.firstToolPriority.trim();
    const id = integer(priority);
    if (id !== undefined)
        return tools.get(id);
    return [...tools.values()].find(tool => tool.name === priority) ?? tools.get(1);
}
/** 0x701e4c and 0x73168c select a stocked tool for the computed phase. */
function selectTool(plot, stock, preferred, beforeHarvest, annual, now) {
    const remaining = plot.mature - now;
    if (remaining <= 0)
        return;
    if (plot.coupon) {
        const tool = stock.find(tool => tool.amount > 0 && tool.name.includes('点券'));
        if (tool && (!beforeHarvest || tool.seconds >= remaining))
            return tool;
        return;
    }
    const first = stock.find(tool => tool.seconds > 0);
    if (!first || !ordinary(first))
        return;
    const base = first.amount > 0 ? first : stock.find(tool => tool.amount > 0 && tool.seconds > 0 && ordinary(tool));
    if (!base)
        return;
    const preferredStock = stock.find(tool => tool.amount > 0 && tool.id === preferred?.id && ordinary(tool)) ?? base;
    if (plot.phase !== plot.crop.lastGrowthStage) {
        return plot.phase === 1 && plot.crop.growthStageSeconds?.[0] === 3600 ? base : preferredStock;
    }
    if (preferredStock.seconds < remaining)
        return;
    if (preferred && preferred.id <= 1 && !annual && remaining <= Math.trunc(preferred.seconds / 2))
        return;
    if (preferredStock === base || remaining >= base.seconds + Math.trunc(preferredStock.seconds / 10))
        return preferredStock;
    if (remaining <= base.seconds)
        return base;
}
export class DesktopFarmFertilizer {
    tools;
    stock;
    stockUntil = 0;
    scan;
    attempts = new Map();
    async choices(cgi, check) {
        const tools = await this.loadTools(cgi, check);
        if (!tools)
            return { rows: [], error: '无法读取化肥目录' };
        return { rows: [...tools.values()].filter(tool => ordinary(tool) && !tool.name.includes('礼包'))
                .map(({ id, name }) => ({ id, name })) };
    }
    async loadTools(cgi, check) {
        if (!this.tools) {
            const reply = await cgi.getTools();
            if (check(reply))
                this.tools = toolsById(reply);
        }
        return this.tools;
    }
    alreadyTried(plot, home, now) {
        const attempt = this.attempts.get(plot.place);
        return !!attempt && attempt.crop === plot.crop.id && attempt.season === plot.season && plot.planted <= attempt.planted
            && ((attempt.retryAt !== Infinity && now < attempt.retryAt)
                || (attempt.phase === plot.phase && (attempt.home === home || attempt.retryAt === Infinity)));
    }
    due(context) {
        const { home, options, crop, seasonal } = context;
        const now = context.now();
        if (this.scan?.home === home && this.scan.options === options && now < this.scan.at)
            return false;
        this.scan = { home, options, at: now + 1 };
        const plots = candidates(home, options, now, crop, seasonal).filter(plot => !this.alreadyTried(plot, home, now));
        if (!plots.length)
            return false;
        if (now >= this.stockUntil)
            return true;
        if (!this.tools || !this.stock)
            return false;
        const stock = this.stock;
        const preferred = configuredTool(this.tools, options);
        const annual = ranchInventoryInt64(row(home.user)?.yellowstatus) === 2n;
        return plots.some(plot => selectTool(plot, stock, preferred, options.fertilizeRule === 'beforeHarvest', annual, now));
    }
    async readStock(context, home) {
        this.stock = undefined;
        this.stockUntil = context.now() + 15;
        const tools = await this.loadTools(context.cgi, reply => context.check(reply) && context.current(home));
        if (!tools || !context.current(home))
            return;
        const reply = await context.cgi.getUserSeed();
        if (!context.check(reply) || !context.current(home))
            return;
        this.stock = stockedTools(reply, tools);
        if (this.stock)
            this.stockUntil = context.now() + 60;
        return this.stock;
    }
    async run(context) {
        const { cgi, check, options, current, crop, seasonal, now } = context;
        let home = context.home;
        if (!current(home))
            return;
        let stock = now() < this.stockUntil ? this.stock : undefined;
        stock ??= await this.readStock(context, home);
        if (!stock || !this.tools || !current(home))
            return;
        const preferred = configuredTool(this.tools, options);
        for (const coupon of [false, true]) {
            const annual = ranchInventoryInt64(row(home.user)?.yellowstatus) === 2n;
            const plots = candidates(home, options, now(), crop, seasonal).filter(plot => plot.coupon === coupon);
            let refresh = false;
            for (const plot of plots) {
                if (!current(home))
                    return;
                if (this.alreadyTried(plot, home, now()))
                    continue;
                const tool = selectTool(plot, stock, preferred, options.fertilizeRule === 'beforeHarvest', annual, now());
                if (!tool)
                    continue;
                const reply = await cgi.callNCOnce('NCUseTool', {
                    place: plot.place, tId: tool.id, __gact: 1007002, ownerId: context.ownerId, uIdx: context.ownerId, uinY: context.qq,
                });
                if (!check(reply) || !current(home))
                    return;
                const response = row(reply.data);
                const success = reply.ok && ranchInventoryInt64(response?.code) === 1n;
                const unknown = !response || (!Object.hasOwn(response, 'code') && integer(response.ecode ?? response.errorCode) === undefined);
                this.attempts.set(plot.place, { home, crop: plot.crop.id, phase: plot.phase, season: plot.season, planted: plot.planted,
                    retryAt: success ? Infinity : now() + (!coupon || unknown ? 15 * 60 : 0) });
                if (success) {
                    tool.amount--;
                    refresh = true;
                    context.onAction(`对自己农场第 [${plot.place + 1}] 块地施肥 [${tool.name}]`);
                }
                else if (unknown) {
                    // A reply without a result may have consumed the tool. Reload before sending another write.
                    refresh = true;
                    break;
                }
            }
            if (refresh) {
                this.stockUntil = 0;
                const updated = await context.refreshHome();
                if (!updated || !current(updated))
                    return;
                home = updated;
                const latest = await this.readStock(context, home);
                if (!latest)
                    return;
                stock = latest;
            }
        }
    }
}
