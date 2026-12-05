/**
 * 日志 —— 对应原软件 NCLog/MCLog（TRichEdit）+ \农场日志.rtf / \牧场日志.rtf 落盘。
 * 内存 ring + SSE 广播 + 文件追加（rtf 兼容导出）。
 */
import { appendFileSync, mkdirSync } from 'node:fs';
import { join } from 'node:path';

export interface LogLine {
  id: number;
  accountId: number;
  channel: 'farm' | 'ranch' | 'system';
  ts: string;
  text: string;
}

type Listener = (line: LogLine) => void;

export class LogHub {
  private nextId = 1;
  private ring: LogLine[] = [];
  private listeners = new Set<Listener>();
  private dir: string | null = null;

  constructor(dataDir?: string) {
    this.dir = dataDir ?? null;
    if (this.dir) mkdirSync(this.dir, { recursive: true });
  }

  push(accountId: number, channel: LogLine['channel'], text: string): LogLine {
    const line: LogLine = { id: this.nextId++, accountId, channel, ts: new Date().toISOString(), text };
    this.ring.push(line);
    if (this.ring.length > 4000) this.ring.splice(0, this.ring.length - 4000);
    if (this.dir) {
      const fn = channel === 'farm' ? '农场日志.log' : channel === 'ranch' ? '牧场日志.log' : '系统日志.log';
      try { appendFileSync(join(this.dir, fn), `${line.ts}\t${text}\n`); } catch { /* 忽略落盘失败 */ }
    }
    for (const l of this.listeners) { try { l(line); } catch { /* ignore */ } }
    return line;
  }

  subscribe(fn: Listener): () => void {
    this.listeners.add(fn);
    return () => this.listeners.delete(fn);
  }

  since(accountId: number, afterId: number, limit = 500): LogLine[] {
    return this.ring.filter(l => l.accountId === accountId && l.id > afterId).slice(-limit);
  }
}