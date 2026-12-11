import { isRetryableError, type CgiReply } from '../../qq/cgi.js';
import { ranchOptionalInt64 } from './ranchInventoryFields.js';

export interface StorageSelectionKey { id: number; buyway?: 1; ranchRow?: string; occurrence?: number; displayLocked?: boolean }
export interface StorageSelectionItem extends StorageSelectionKey { num: number }

export function storageSelectionKey(row: StorageSelectionKey): string {
  return `${row.buyway ?? 0}:${row.id}${row.occurrence ? ':' + row.occurrence : ''}`;
}

export function selectStorageRows<T extends StorageSelectionKey>(rows: readonly T[], requested: readonly StorageSelectionKey[],
  keyOf = storageSelectionKey): T[] {
  const byKey = new Map(rows.map((row) => [keyOf(row), row]));
  return Array.from(new Set(requested.map(keyOf))).flatMap((key) => {
    const row = byKey.get(key);
    return row ? [row] : [];
  });
}

export function storageWriteStatus(reply: CgiReply, codeField: 'code' | 'ecode' = 'code'): 'confirmed' | 'rejected' | 'stop' {
  if (reply.authExpired || reply.freqCooldownUntil || reply.banUntil || isRetryableError(reply.data)
    || (reply.httpStatus !== undefined && reply.httpStatus !== 200)) return 'stop';
  const data = reply.data as Record<string, unknown> | null;
  const result = ranchOptionalInt64(data?.[codeField]);
  if (result === undefined || result === -10000n) return 'stop';
  return reply.ok && result === (codeField === 'code' ? 1n : 0n) ? 'confirmed' : 'rejected';
}
