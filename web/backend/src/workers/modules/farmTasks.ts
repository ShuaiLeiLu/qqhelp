import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { ranchInventoryInt64, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

type Row = Record<string, unknown>;

interface TaskContext {
  cgi: Pick<CgiClient, 'taskAccept' | 'taskUpdate'>;
  check: (reply: CgiReply) => boolean;
  note: (action: string, detail?: string) => void;
}

function row(value: unknown): Row | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Row;
}

export class FarmTasks {
  private pending?: Promise<boolean>;

  /** 0x6fd0e9 checks the account's experience before 0x6fd44a dispatches the new-player task. */
  run(source: unknown, context: TaskContext): Promise<boolean> {
    const home = row(source);
    const task = row(home?.task);
    const flag = ranchInventoryInt64(task?.taskFlag);
    if (ranchInventoryInt64(row(home?.user)?.exp) === 0n || ranchInventoryInt64(task?.taskId) <= 0n
      || (flag !== 1n && flag !== 2n)) return Promise.resolve(true);
    if (this.pending) return this.pending;
    const pending = this.advance(flag === 1n, context).finally(() => {
      if (this.pending === pending) this.pending = undefined;
    });
    this.pending = pending;
    return pending;
  }

  /** 0x70df50 checks the nested task ID. 0x70dd74 uses the accept reply's top-level task ID. */
  private async advance(update: boolean, context: TaskContext): Promise<boolean> {
    for (;;) {
      const reply = update ? await context.cgi.taskUpdate() : await context.cgi.taskAccept();
      if (!context.check(reply)) return false;
      const data = row(reply.data);
      if (!reply.ok || !data || !ranchTextIsZero(data.ecode)) return true;
      if (update) context.note(`领取新手任务奖励:${ranchRosterName(data.direction)}`);
      if (ranchInventoryInt64(update ? row(data.task)?.taskId : data.taskId) <= 0n) return true;
      update = !update;
    }
  }
}
