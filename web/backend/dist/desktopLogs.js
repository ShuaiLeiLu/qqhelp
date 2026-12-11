import { createHash } from 'node:crypto';
import { readFile } from 'node:fs/promises';
import { resolve } from 'node:path';
import { redactSecrets } from './log.js';
import { readDesktopLogRtf } from './desktopLogRtf.js';
const logNames = {
    farm: { txt: 'NCLog.txt', rtf: '农场日志.rtf' },
    ranch: { txt: 'MCLog.txt', rtf: '牧场日志.rtf' },
};
export const DESKTOP_LOG_PAGE_SIZE = 200;
function decodeLog(bytes) {
    if (bytes[0] === 0xff && bytes[1] === 0xfe)
        return new TextDecoder('utf-16le', { fatal: true }).decode(bytes);
    if (bytes[0] === 0xfe && bytes[1] === 0xff)
        return new TextDecoder('utf-16be', { fatal: true }).decode(bytes);
    if (bytes[0] === 0xef && bytes[1] === 0xbb && bytes[2] === 0xbf) {
        return new TextDecoder('utf-8', { fatal: true }).decode(bytes);
    }
    return new TextDecoder('gbk', { fatal: true }).decode(bytes);
}
/** The desktop text lists use Insert(0, line). The save routine preserves that order. */
export async function readDesktopLogs(root, qq, channel, offset, format = 'txt') {
    if (!/^[1-9]\d*$/.test(qq))
        throw new Error('原版日志目录要求使用数字 QQ 号。');
    const file = logNames[channel][format];
    let bytes;
    try {
        bytes = await readFile(resolve(root, qq, file));
    }
    catch (error) {
        const { code } = error;
        if (code === 'ENOENT' || code === 'ENOTDIR')
            return;
        throw error;
    }
    const end = offset + DESKTOP_LOG_PAGE_SIZE;
    const base = { file, version: createHash('sha256').update(bytes).digest('hex'),
        previousOffset: offset > 0 ? Math.max(0, offset - DESKTOP_LOG_PAGE_SIZE) : null };
    if (format === 'rtf') {
        const lines = readDesktopLogRtf(bytes);
        const rows = [];
        const richRows = lines.slice(offset, end).map((runs) => {
            const content = runs.map(({ text }) => text).join('');
            const text = redactSecrets(content);
            rows.push(text);
            return content === text ? runs : [{ text }];
        });
        return { ...base, rows, richRows, nextOffset: end < lines.length ? end : null };
    }
    const text = decodeLog(bytes);
    const lines = text ? text.split(/\r\n|\n|\r/) : [];
    if (lines.at(-1) === '')
        lines.pop();
    return {
        ...base,
        rows: lines.slice(offset, end).map(redactSecrets),
        nextOffset: end < lines.length ? end : null,
    };
}
