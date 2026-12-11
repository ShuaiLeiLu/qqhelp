import { inflateSync } from 'node:zlib';
export function decodeDesktopDataFile(contents, reviver) {
    const bytes = inflateSync(contents, { maxOutputLength: 64 * 1024 * 1024 });
    let text;
    try {
        text = new TextDecoder('utf-8', { fatal: true }).decode(bytes);
    }
    catch {
        text = new TextDecoder('gb18030', { fatal: true }).decode(bytes);
    }
    return JSON.parse(text, reviver);
}
