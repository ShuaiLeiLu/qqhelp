import { ranchInventoryInt64, ranchInventoryText, ranchTextIsZero } from './ranchInventoryFields.js';
function row(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
export class RanchTasks {
    pending;
    /** 0x6a5224–0x6a5275 validates the self Enter before the task dispatch at 0x6a55d7. */
    run(pasture, context) {
        const task = row(pasture.task);
        const id = ranchInventoryInt64(task?.taskId);
        const flag = ranchInventoryInt64(task?.taskFlag);
        if (ranchInventoryInt64(pasture.errorCode) < 0n || ranchInventoryInt64(row(pasture.serverTime)?.time) === 0n
            || task?.taskId == null || task.taskFlag == null || id >= 10n || (flag !== 0n && flag !== 1n && flag !== 2n))
            return Promise.resolve(true);
        if (this.pending)
            return this.pending;
        const pending = this.advance(flag === 1n ? 2 : 1, context).finally(() => {
            if (this.pending === pending)
                this.pending = undefined;
        });
        this.pending = pending;
        return pending;
    }
    /** 0x6ae1b4 and 0x6ae39c call each other only after a confirmed reply. */
    async advance(firstAct, context) {
        const accepted = new Set();
        let act = firstAct;
        for (;;) {
            const reply = act === 1
                ? await context.cgi.callMCOnce('MCAcceptTask', { act: 1 })
                : await context.cgi.callMCOnce('MCUpdateTask', { act: 2 });
            if (!context.check(reply))
                return false;
            const data = row(reply.data);
            if (!reply.ok || !data || !ranchTextIsZero(data.ecode))
                return true;
            const task = row(data.task);
            if (act === 2) {
                context.note('领取新手任务奖励', ranchInventoryText(task?.taskDesc));
                act = 1;
            }
            else {
                if (!task || (ranchInventoryInt64(task.taskId) <= 0n && ranchInventoryInt64(task.taskFlag) <= 0n))
                    return true;
                const snapshot = JSON.stringify(task);
                if (accepted.has(snapshot))
                    return true;
                accepted.add(snapshot);
                act = 2;
            }
        }
    }
}
