// The JSON getter returns Int64; inventory records store its low signed dword.
export function ranchInventoryInt64(value) {
    if (typeof value === 'boolean')
        return value ? 1n : 0n;
    if (typeof value === 'number') {
        const lower = Math.floor(value);
        const rounded = value - lower === 0.5 && lower % 2 === 0 ? lower : Math.round(value);
        return Number.isFinite(rounded) ? BigInt.asIntN(64, BigInt(rounded)) : 0n;
    }
    if (typeof value !== 'string')
        return 0n;
    const match = /^ *([+-]?)(?:(?:0?x|\$)([\da-f]+)|(\d+))$/i.exec(value);
    if (!match || match[0] !== value)
        return 0n;
    const [, sign, hex, decimal] = match;
    const magnitude = BigInt(hex ? '0x' + hex : decimal);
    const signed = sign === '-' ? -magnitude : magnitude;
    if (hex ? magnitude >= 1n << 64n : BigInt.asIntN(64, signed) !== signed)
        return 0n;
    return BigInt.asIntN(64, signed);
}
export function ranchInventoryInt32(value) {
    return Number(BigInt.asIntN(32, ranchInventoryInt64(value)));
}
