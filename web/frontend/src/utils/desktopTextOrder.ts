import { cp936SortCorrections } from './cp936SortCorrections';

let gbkBytes: Map<string, string> | undefined;

/** Sort key for the original unsigned byte comparison on a Chinese Windows code page. */
export function desktopTextOrder(value: string): string {
  // CP936 substitutes each unrepresentable UTF-16 unit, including both halves of a surrogate pair.
  return value.replace(/[^\x00-\x7f]/g, (character) => {
    if (!gbkBytes) {
      const decoder = new TextDecoder('gbk');
      const bytes = new Uint8Array(2);
      gbkBytes = new Map([[decoder.decode(Uint8Array.of(0x80)), '\x80']]);
      for (let lead = 0x81; lead <= 0xfe; lead++) {
        bytes[0] = lead;
        for (let trail = 0x40; trail <= 0xfe; trail++) {
          if (trail === 0x7f) continue;
          bytes[1] = trail;
          const decoded = decoder.decode(bytes);
          if (!decoded.includes('\ufffd') && !gbkBytes.has(decoded)) {
            gbkBytes.set(decoded, String.fromCharCode(lead, trail));
          }
        }
      }
      for (const [unit, encoded] of cp936SortCorrections) {
        const key = encoded <= 0xff ? String.fromCharCode(encoded) : String.fromCharCode(encoded >> 8, encoded & 0xff);
        gbkBytes.set(String.fromCharCode(unit), key);
      }
    }
    return gbkBytes.get(character) ?? '?';
  });
}
