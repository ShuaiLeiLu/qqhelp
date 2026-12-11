/** 0x5edbdc hashes UTF-16 code units with unsigned 32-bit arithmetic. */
export function desktopJsonKeyHash(key: string): number {
  let hash = 0;
  for (let index = 0; index < key.length; index++) {
    hash = (Math.imul(hash, 129) + key.charCodeAt(index) + 0x9e370001) >>> 0;
  }
  return hash;
}

export function compareDesktopJsonKeys(a: string, b: string): number {
  return desktopJsonKeyHash(b) - desktopJsonKeyHash(a) || Number(a > b) - Number(a < b);
}
