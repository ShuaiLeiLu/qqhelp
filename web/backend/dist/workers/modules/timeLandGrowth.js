import { experienceInteger } from '../experience.js';
import { timeYardBlocked, timeYardReply, timeYardWriteUnknown } from './timeYard.js';
export function timeLandGrowthEnabled(options) {
    return options.openTimeLand || options.open1Land || options.open2Land || options.open3Land || options.open4Land;
}
function record(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
function nonnegative(value) {
    const number = experienceInteger(value);
    if (number !== undefined && number >= 0)
        return number;
}
function growthHome(data) {
    const home = record(data?.res) ?? data;
    const user = record(home?.userinfo);
    const level = nonnegative(user?.level);
    const energy = nonnegative(user?.timeenergy);
    const money = nonnegative(user?.timemoney);
    if (!data || level === undefined || energy === undefined || money === undefined || !Array.isArray(home?.farmlandstatus))
        return;
    const lands = home.farmlandstatus.map(record);
    if (lands.some(land => !land))
        return;
    const tasks = home.tasks ?? data.tasks;
    return { data, lands: lands, tasks: Array.isArray(tasks) ? tasks : undefined, level, energy, money };
}
export class DesktopTimeLandGrowth {
    pending;
    async run(cycle) {
        if (this.pending)
            return this.pending;
        const pending = this.runCycle(cycle);
        this.pending = pending;
        try {
            return await pending;
        }
        finally {
            this.pending = undefined;
        }
    }
    async runCycle({ cgi, options, home: snapshot, canWrite, onHome, onSettled, onAction }) {
        const result = { actions: 0, refreshPending: false };
        const read = async () => {
            const current = await cgi.getTimeSpace();
            if (timeYardBlocked(current))
                result.stopped = current;
            return growthHome(timeYardReply(current));
        };
        const write = (reply, message) => {
            if (timeYardBlocked(reply) || timeYardWriteUnknown(reply)) {
                result.stopped = reply;
                result.refreshPending = true;
                return false;
            }
            if (!timeYardReply(reply))
                return false;
            result.actions++;
            result.refreshPending = true;
            onAction(message);
            return true;
        };
        const expand = async (home, settledLandCount) => {
            // 0x74a78f–0x74a8bd checks the 30-land limit and leaves 900 silver after reclaiming.
            if (!options.openTimeLand || settledLandCount >= 30)
                return false;
            const quote = await cgi.farmTimeNewLandCond();
            if (timeYardBlocked(quote)) {
                result.stopped = quote;
                return false;
            }
            const requirements = record(timeYardReply(quote)?.res);
            const price = nonnegative(requirements?.timemoney);
            const needLevel = nonnegative(requirements?.level);
            const needEnergy = nonnegative(requirements?.timeenergy);
            if (price !== undefined && needLevel !== undefined && needEnergy !== undefined
                && home.money - price >= 900 && home.level >= needLevel && home.energy >= needEnergy && canWrite?.() !== false) {
                return write(await cgi.callNCOnce('NCTimeOpenLand', { appid: 353 }), '时光农场扩地成功');
            }
            return false;
        };
        const upgrade = async ({ level, money, energy }) => {
            const enabled = new Map([[1, options.open1Land], [2, options.open2Land], [4, options.open3Land], [8, options.open4Land]]);
            const check = await cgi.callNC('NCTimeUpgradeCheck', {});
            if (timeYardBlocked(check)) {
                result.stopped = check;
                return;
            }
            const checked = timeYardReply(check);
            const quotes = checked?.landupconds ?? record(checked?.res)?.landupconds;
            if (!Array.isArray(quotes))
                return;
            for (const row of quotes) {
                const quote = record(row);
                const target = nonnegative(quote?.target);
                const price = nonnegative(quote?.needtimemoney);
                const needLevel = nonnegative(quote?.needlv);
                const needEnergy = nonnegative(quote?.needenergy);
                if (target === undefined || !enabled.get(target) || price === undefined || needLevel === undefined || needEnergy === undefined
                    || money < price || level < needLevel || energy < needEnergy)
                    continue;
                // 0x753f78–0x754408 tests each quote against the same homepage resources.
                if (canWrite?.() === false)
                    break;
                const upgraded = await cgi.callNCOnce('NCTimeUpgrade', { target });
                write(upgraded, `时光农场升级至 ${Math.log2(target) + 1} 级土地`);
                if (result.stopped)
                    break;
            }
        };
        let home = snapshot ? growthHome(snapshot) : await read();
        let settledLandCount = home?.lands.length ?? 0;
        let outerReads = 0;
        while (!result.stopped && canWrite?.() !== false) {
            if (home) {
                const actions = result.actions;
                const opened = await expand(home, settledLandCount);
                if (!opened && !result.stopped && canWrite?.() !== false)
                    await upgrade(home);
                if (result.stopped || canWrite?.() === false)
                    break;
                if (result.actions !== actions) {
                    // Expansion reenters inside 0x74a6d0, then its caller reenters at 0x746217.
                    if (opened)
                        outerReads++;
                    home = await read();
                    continue;
                }
                // 0x74626a parses and replaces the cached lands only on this branch.
                settledLandCount = home.lands.length;
                if (result.actions > 0) {
                    result.home = home;
                    onHome?.(home.data);
                }
                result.refreshPending = false;
                if (await onSettled?.(home) === false)
                    break;
            }
            if (!outerReads || canWrite?.() === false)
                break;
            outerReads--;
            home = await read();
        }
        return result;
    }
}
