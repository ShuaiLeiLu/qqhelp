import { inflateSync } from 'node:zlib';

export function decodeDesktopDataFile(contents: Buffer, reviver?: Parameters<typeof JSON.parse>[1]): unknown {
  const bytes = inflateSync(contents, { maxOutputLength: 64 * 1024 * 1024 });
  let text: string;
  try {
    text = new TextDecoder('utf-8', { fatal: true }).decode(bytes);
  } catch {
    text = new TextDecoder('gb18030', { fatal: true }).decode(bytes);
  }
  return JSON.parse(text, reviver);
}
