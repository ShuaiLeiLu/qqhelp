import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { experienceDay, experienceInteger as integer } from '../experience.js';
import { timeYardBlocked, timeYardReply, timeYardWriteUnknown } from './timeYard.js';

interface NutrientOptions {
  cgi: Pick<CgiClient, 'callNC' | 'callNCOnce' | 'callShark'>;
  source?: 'desktop' | 'shark';
  tasks: boolean;
  free: boolean;
  now: () => number;
  monotonic?: () => number;
  active: () => boolean;
  onAction: (label: string) => void;
}

export interface NutrientTaskResult {
  actions: number;
  received: number;
  bought: boolean;
  stopped?: CgiReply;
}

type Task = { id: number; type: 1 | 2 };

// 0x721d7d–0x722017 handles yellow tasks by actual ID.
const yellowTargets = [10, 5, 5, 5, 1, 30, 15, 15];

function mask64(value: unknown): bigint | undefined {
  if (typeof value === 'number' && !Number.isSafeInteger(value)) return;
  if ((typeof value !== 'number' && typeof value !== 'string') || !/^\d+$/.test(String(value))) return;
  const mask = BigInt(value);
  if (mask < (1n << 64n)) return mask;
}

function eligible(items: unknown, type: 1 | 2, mask: bigint, shark: boolean): Task[] {
  if (!Array.isArray(items)) return [];
  return items.flatMap((entry) => {
    if (!entry || typeof entry !== 'object' || Array.isArray(entry)) return [];
    const item = entry as Record<string, unknown>;
    const id = integer(item.taskid);
    const done = integer(item.compeleted_num ?? item.completed_num);
    if (id === undefined || id < 1 || id > 64 || done === undefined) return [];
    const target = type === 1 ? (shark && id > 9 ? undefined : 1) : yellowTargets[id - 1];
    if (target === undefined || done < target) return [];
    // 0x721c3a: red = taskid-1. 0x721d1c–0x721d39: yellow = 16-taskid.
    const bit = type === 1 ? id - 1 : shark ? 15 + id - 1 : 16 - id;
    return (mask & (1n << BigInt(bit))) === 0n ? [{ id, type }] : [];
  });
}

export class NutrientTasks {
  private queue = Promise.resolve();
  private day = '';
  private boughtDay = '';
  private lastFreeAttempt?: number;
  private readonly claimed = new Set<string>();

  run(options: NutrientOptions): Promise<NutrientTaskResult> {
    const pending = this.queue.then(() => this.collect(options));
    this.queue = pending.then(() => undefined, () => undefined);
    return pending;
  }

  private async collect(options: NutrientOptions): Promise<NutrientTaskResult> {
    const { cgi, active, onAction } = options;
    const result: NutrientTaskResult = { actions: 0, received: 0, bought: false };
    if ((!options.tasks && !options.free) || !active()) return result;
    const shark = options.source === 'shark';
    const reply = await (shark ? cgi.callShark('nc', 'query', { act: 1067001 }) : cgi.callNC('NCNewLandHome', {}));
    result.actions++;
    const data = timeYardReply(reply);
    if (!data) return { ...result, stopped: timeYardBlocked(reply) ? reply : undefined };
    const day = experienceDay(options.now());
    if (day !== this.day) { this.day = day; this.claimed.clear(); }
    // Desktop submits the free offer first. The Shark payload runs it after its task list.
    if (!shark) await this.buyFree(options, result, data.ex_times, day);
    if (result.stopped) return result;

    const mask = mask64(data.draw_limit);
    const attempted = new Set(this.claimed);
    const tasks = options.tasks && mask !== undefined
      ? [...eligible(data.red_task_status, 1, mask, shark), ...eligible(data.huang_task_status, 2, mask, shark)] : [];
    for (const { type, id } of tasks) {
      if (!active()) break;
      const key = `${type}/${id}`;
      if (attempted.has(key)) continue;
      attempted.add(key);
      const claim = await (shark ? cgi.callShark('nc', 'exchange', { act: 1067002, id, type }) : cgi.callNCOnce('NCNewLandTask', { type, id }));
      result.actions++;
      if (timeYardBlocked(claim) || timeYardWriteUnknown(claim)) return { ...result, stopped: claim };
      if (timeYardReply(claim)) {
        this.claimed.add(key);
        result.received++;
        onAction(`领取${type === 1 ? '红色' : '黄色'}营养液任务 ${id}`);
      }
    }
    if (shark) await this.buyFree(options, result, data.ex_times, day);
    return result;
  }

  private async buyFree(options: NutrientOptions, result: NutrientTaskResult, exchangeTimes: unknown, day: string): Promise<void> {
    if (!options.free || integer(exchangeTimes) !== 0 || this.boughtDay === day || !options.active()) return;
    const shark = options.source === 'shark';
    if (!shark) {
      const ticks = options.monotonic?.() ?? performance.now();
      if (this.lastFreeAttempt !== undefined && ticks - this.lastFreeAttempt < 300_000) return;
      this.lastFreeAttempt = ticks;
    }
    const purchase = await (shark ? options.cgi.callShark('nc', 'exchange', { act: 1067003 }) : options.cgi.callNCOnce('NCNewLandBuy', {}));
    result.actions++;
    if (timeYardBlocked(purchase) || timeYardWriteUnknown(purchase)) result.stopped = purchase;
    else if (timeYardReply(purchase)) {
      this.boughtDay = day;
      result.bought = true;
      options.onAction('领取每日免费营养液');
    }
  }
}
