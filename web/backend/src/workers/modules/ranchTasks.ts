import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { ranchInventoryInt64, ranchInventoryText, ranchTextIsZero } from './ranchInventoryFields.js';

type Row = Record<string, unknown>;

interface TaskContext {
  cgi: Pick<CgiClient, 'callMC'>;
  check: (reply: CgiReply) => boolean;
  note: (action: string, detail?: string) => void;
}

function row(value: unknown): Row | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Row;
}

export class RanchTasks {
  private pending?: Promise<boolean>;

  /** 0x6a5224–0x6a5275 validates the self Enter before the task dispatch at 0x6a55d7. */
  run(pasture: Row, context: TaskContext): Promise<boolean> {
    const task = row(pasture.task);
    const id = ranchInventoryInt64(task?.taskId);
    const flag = ranchInventoryInt64(task?.taskFlag);
    // The Delphi integer getter returns zero for an absent task or task field.
    if (ranchInventoryInt64(pasture.errorCode) < 0n || ranchInventoryInt64(row(pasture.serverTime)?.time) === 0n
      || id >= 10n || (flag !== 0n && flag !== 1n && flag !== 2n)) return Promise.resolve(true);
    if (this.pending) return this.pending;
    const pending = this.advance(flag === 1n ? 2 : 1, context).finally(() => {
      if (this.pending === pending) this.pending = undefined;
    });
    this.pending = pending;
    return pending;
  }

  /** 0x6ae1b4 and 0x6ae39c call each other only after a confirmed reply. */
  private async advance(firstAct: 1 | 2, context: TaskContext): Promise<boolean> {
    let act = firstAct;
    for (;;) {
      const reply = act === 1
        ? await context.cgi.callMC('MCAcceptTask', { act: 1 })
        : await context.cgi.callMC('MCUpdateTask', { act: 2 });
      if (!context.check(reply)) return false;
      const data = row(reply.data);
      if (!reply.ok || !data || !ranchTextIsZero(data.ecode)) return true;
      const task = row(data.task);
      if (act === 2) {
        context.note('领取新手任务奖励', ranchInventoryText(task?.taskDesc));
        act = 1;
      } else {
        if (!task || (ranchInventoryInt64(task.taskId) <= 0n && ranchInventoryInt64(task.taskFlag) <= 0n)) return true;
        act = 2;
      }
    }
  }
}
