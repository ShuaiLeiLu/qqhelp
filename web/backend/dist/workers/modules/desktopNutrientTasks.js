import { experienceDay, experienceInteger as integer } from '../experience.js';
import { timeYardBlocked, timeYardReply, timeYardWriteUnknown } from './timeYard.js';
// 0x721d7d–0x722017 handles yellow tasks by actual ID.
const yellowTargets = [10, 5, 5, 5, 1, 30, 15, 15];
function mask64(value) {
    if (typeof value === 'number' && !Number.isSafeInteger(value))
        return;
    if ((typeof value !== 'number' && typeof value !== 'string') || !/^\d+$/.test(String(value)))
        return;
    const mask = BigInt(value);
    if (mask < 1n << 64n)
        return mask;
}
function eligible(items, type, mask) {
    if (!Array.isArray(items))
        return [];
    return items.flatMap((entry) => {
        if (!entry || typeof entry !== 'object' || Array.isArray(entry))
            return [];
        const item = entry;
        const id = integer(item.taskid);
        const done = integer(item.compeleted_num ?? item.completed_num);
        if (id === undefined || id < 1 || id > 64 || done === undefined)
            return [];
        const target = type === 1 ? 1 : yellowTargets[id - 1];
        if (target === undefined || done < target)
            return [];
        // 0x721c3a: red = taskid-1. 0x721d1c–0x721d39: yellow = 16-taskid.
        const bit = type === 1 ? id - 1 : 16 - id;
        return (mask & (1n << BigInt(bit))) === 0n ? [{ id, type }] : [];
    });
}
export class DesktopNutrientTasks {
    queue = Promise.resolve();
    day = '';
    boughtDay = '';
    lastFreeAttempt;
    claimed = new Set();
    run(options) {
        const pending = this.queue.then(() => this.collect(options));
        this.queue = pending.then(() => undefined, () => undefined);
        return pending;
    }
    async collect(options) {
        const { cgi, active, onAction } = options;
        const result = { actions: 0, received: 0, bought: false };
        if ((!options.tasks && !options.free) || !active())
            return result;
        const reply = await cgi.callNC('NCNewLandHome', {});
        result.actions++;
        const data = timeYardReply(reply);
        if (!data)
            return { ...result, stopped: timeYardBlocked(reply) ? reply : undefined };
        const day = experienceDay(options.now());
        if (day !== this.day) {
            this.day = day;
            this.claimed.clear();
        }
        const ticks = (options.monotonic ?? performance.now.bind(performance))();
        // 0x721bfa dispatches the free offer first. The wrapper uses a five-minute monotonic throttle.
        if (options.free && integer(data.ex_times) === 0 && this.boughtDay !== day
            && (this.lastFreeAttempt === undefined || ticks - this.lastFreeAttempt >= 300_000) && active()) {
            this.lastFreeAttempt = ticks;
            const purchase = await cgi.callNCOnce('NCNewLandBuy', {});
            result.actions++;
            if (timeYardBlocked(purchase) || timeYardWriteUnknown(purchase))
                return { ...result, stopped: purchase };
            if (timeYardReply(purchase)) {
                this.boughtDay = day;
                result.bought = true;
                onAction('领取每日免费营养液');
            }
        }
        const mask = mask64(data.draw_limit);
        if (!options.tasks || mask === undefined)
            return result;
        const attempted = new Set(this.claimed);
        for (const { type, id } of [...eligible(data.red_task_status, 1, mask), ...eligible(data.huang_task_status, 2, mask)]) {
            if (!active())
                break;
            const key = `${type}/${id}`;
            if (attempted.has(key))
                continue;
            attempted.add(key);
            const claim = await cgi.callNCOnce('NCNewLandTask', { type, id });
            result.actions++;
            if (timeYardBlocked(claim) || timeYardWriteUnknown(claim))
                return { ...result, stopped: claim };
            if (timeYardReply(claim)) {
                this.claimed.add(key);
                result.received++;
                onAction(`领取${type === 1 ? '红色' : '黄色'}营养液任务 ${id}`);
            }
        }
        return result;
    }
}
