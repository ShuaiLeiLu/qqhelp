import { isRetryableError } from '../../qq/cgi.js';
import { ranchOptionalInt64 } from './ranchInventoryFields.js';
export function storageSelectionKey(row) {
    return `${row.buyway ?? 0}:${row.id}${row.occurrence ? ':' + row.occurrence : ''}`;
}
export function selectStorageRows(rows, requested, keyOf = storageSelectionKey) {
    const byKey = new Map(rows.map((row) => [keyOf(row), row]));
    return Array.from(new Set(requested.map(keyOf))).flatMap((key) => {
        const row = byKey.get(key);
        return row ? [row] : [];
    });
}
export function storageWriteStatus(reply, codeField = 'code') {
    if (reply.authExpired || reply.freqCooldownUntil || reply.banUntil || isRetryableError(reply.data)
        || (reply.httpStatus !== undefined && reply.httpStatus !== 200))
        return 'stop';
    const data = reply.data;
    const result = ranchOptionalInt64(data?.[codeField]);
    if (result === undefined || result === -10000n)
        return 'stop';
    return reply.ok && result === (codeField === 'code' ? 1n : 0n) ? 'confirmed' : 'rejected';
}
