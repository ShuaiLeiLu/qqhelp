/**
 * 账号隔离日志中心 —— 借鉴鲨鱼 Next 的按账号分目录与凭据脱敏：
 *   - 内存 ring 按 accountId 独立分桶（单账号高频日志不挤占其他账号）
 *   - 落盘按 logs/account_<id>/ 独立目录存放（农场日志 / 牧场日志 / 系统日志）
 *   - 写入前对 token / access_token / qrsig / skey / p_skey 等凭据自动脱敏
 *   - 删号时可一键清理内存桶与磁盘日志目录
 */
import { appendFileSync, mkdirSync, rmSync } from 'node:fs';
import { join } from 'node:path';

export interface LogLine {
  id: number;
  accountId: number;
  channel: 'farm' | 'ranch' | 'system';
  ts: string;
  text: string;
}

type Listener = (line: LogLine) => void;

const PER_ACCOUNT_RING_MAX = 1000;
const SENSITIVE_KV_RE = /\b(access_token|oauth_token|auth_token|token|qrsig|p_skey|skey|pt4_token|pt_login_sig)=([^;\s&'"]+)/gi;

/** 对日志中的凭据字段做脱敏（参考鲨鱼 Next <redacted:len=...>） */
export function redactSecrets(text: string): string {
  return text.replace(SENSITIVE_KV_RE, (_m, k: string, v: string) => `${k}=<redacted:len=${v.length}>`);
}

export class LogHub {
  private lastIds = new Map<number, number>();
  private rings = new Map<number, LogLine[]>();
  private listeners = new Set<Listener>();
  private dir: string | null = null;

  constructor(dataDir?: string) {
    this.dir = dataDir ?? null;
    if (this.dir) mkdirSync(this.dir, { recursive: true });
  }

  private accountDir(accountId: number): string | null {
    if (!this.dir) return null;
    const d = join(this.dir, `account_${accountId}`);
    mkdirSync(d, { recursive: true });
    return d;
  }

  push(accountId: number, channel: LogLine['channel'], text: string): LogLine {
    const safeText = redactSecrets(text);
    const id = (this.lastIds.get(accountId) ?? 0) + 1;
    this.lastIds.set(accountId, id);
    const line: LogLine = { id, accountId, channel, ts: new Date().toISOString(), text: safeText };
    let bucket = this.rings.get(accountId);
    if (!bucket) {
      bucket = [];
      this.rings.set(accountId, bucket);
    }
    bucket.push(line);
    if (bucket.length > PER_ACCOUNT_RING_MAX) {
      bucket.splice(0, bucket.length - PER_ACCOUNT_RING_MAX);
    }
    const accDir = this.accountDir(accountId);
    if (accDir) {
      const fn = channel === 'farm' ? '农场日志.log' : channel === 'ranch' ? '牧场日志.log' : '系统日志.log';
      try { appendFileSync(join(accDir, fn), `${line.ts}\t${safeText}\n`); } catch { /* 忽略落盘失败 */ }
    }
    for (const l of this.listeners) { try { l(line); } catch { /* ignore */ } }
    return line;
  }

  subscribe(fn: Listener): () => void {
    this.listeners.add(fn);
    return () => this.listeners.delete(fn);
  }

  since(accountId: number, afterId: number, limit = 500): LogLine[] {
    const bucket = this.rings.get(accountId);
    if (!bucket) return [];
    return bucket.filter(l => l.id > afterId).slice(-limit);
  }

  /** 删除账号时彻底隔离清理内存与磁盘日志目录 */
  clearAccount(accountId: number): void {
    this.lastIds.delete(accountId);
    this.rings.delete(accountId);
    if (this.dir) {
      try { rmSync(join(this.dir, `account_${accountId}`), { recursive: true, force: true }); } catch { /* ignore */ }
    }
  }
}
