import { preserveLongFriendId } from '../../friendLists.js';

// The JSON getter returns Int64; inventory records store its low signed dword.
export function ranchOptionalInt64(value: unknown): bigint | undefined {
  if (typeof value === 'boolean') return value ? 1n : 0n;
  if (typeof value === 'number') {
    const lower = Math.floor(value);
    const rounded = value - lower === 0.5 && lower % 2 === 0 ? lower : Math.round(value);
    return Number.isFinite(rounded) ? BigInt.asIntN(64, BigInt(rounded)) : undefined;
  }
  if (typeof value !== 'string') return;
  const match = /^ *([+-]?)(?:(?:0?x|\$)([\da-f]+)|(\d+))$/i.exec(value);
  if (!match || match[0] !== value) return;
  const [, sign, hex, decimal] = match;
  const magnitude = BigInt(hex ? '0x' + hex : decimal);
  const signed = sign === '-' ? -magnitude : magnitude;
  if (hex ? magnitude >= 1n << 64n : BigInt.asIntN(64, signed) !== signed) return;
  return BigInt.asIntN(64, signed);
}

export function ranchInventoryInt64(value: unknown): bigint {
  return ranchOptionalInt64(value) ?? 0n;
}

export function ranchOptionalInt32(value: unknown): number | undefined {
  const parsed = ranchOptionalInt64(value);
  return parsed === undefined ? undefined : Number(BigInt.asIntN(32, parsed));
}

export function ranchNonnegativeInt32(value: unknown): number | undefined {
  const integer = ranchOptionalInt32(value);
  return integer !== undefined && integer >= 0 ? integer : undefined;
}

export function ranchInventoryInt32(value: unknown): number {
  return Number(BigInt.asIntN(32, ranchInventoryInt64(value)));
}

/** 0x40d250 parses signed decimal text or a hexadecimal 32-bit bit pattern. */
export function ranchInt32Text(value: string): number | undefined {
  const input = value.split('\0', 1)[0];
  const match = /^ *([+-]?)(?:(?:0?x|\$)([\da-f]+)|(\d+))$/i.exec(input);
  if (!match || match[0] !== input) return;
  const [, sign, hex, decimal] = match;
  const magnitude = hex ? Number.parseInt(hex, 16) : Number(decimal);
  const decimalLimit = sign === '-' ? 0x8000_0000 : 0x7fff_ffff;
  if (magnitude > (hex ? 0xffff_ffff : decimalLimit)) return;
  return (sign === '-' ? -magnitude : magnitude) | 0;
}

export function ranchInventoryText(value: unknown): string {
  if (typeof value === 'number') return String(Math.trunc(value));
  if (value && typeof value === 'object') return JSON.stringify(value);
  return String(value ?? '');
}

// Delphi's general float format uses 15 significant digits. The JSON text getter
// removes the decimal point and everything after it, including any exponent.
function ranchFloatText(value: number): string {
  if (!Number.isFinite(value)) return value < 0 ? '-INF' : 'INF';
  if (value === 0) return '0';
  const [coefficient, power] = Math.abs(value).toExponential(14).split('e');
  const digits = coefficient.replace('.', '').replace(/0+$/, '');
  const exponent = Number(power);
  const sign = value < 0 ? '-' : '';
  if (exponent < -4 || exponent >= 15) {
    return sign + digits[0] + (digits.length === 1 ? 'E' + exponent : '');
  }
  return sign + (exponent < 0 ? '0' : digits.padEnd(exponent + 1, '0').slice(0, exponent + 1));
}

export function ranchTextEquals(value: unknown, expected: string): boolean {
  return (typeof value === 'number' ? ranchFloatText(value) : value) === expected;
}

/** Compare the native JSON text getter's result with the literal "0". */
export function ranchTextIsZero(code: unknown): boolean {
  if (typeof code !== 'number') return code === '0';
  // Scientific notation below 1e-4 starts with a nonzero digit. Negative fractions start with "-0".
  const rounded = Number(code.toPrecision(15));
  return rounded === 0 || (rounded >= 1e-4 && rounded < 1);
}

function ranchJsonDigits(digits: string): bigint {
  // 0x40678e–0x4067dc checks the accumulated digits before multiplying by ten.
  let magnitude = 0n;
  for (let i = 0; i < digits.length && magnitude <= 922337203685477580n; i++) {
    magnitude = magnitude * 10n + BigInt(digits.charCodeAt(i) - 48);
  }
  return magnitude;
}

export function ranchJsonLongInteger(value: unknown, context?: { source: string }): string | undefined {
  if (typeof value !== 'number' || Number.isSafeInteger(value) || !context || !/^-?\d+$/.test(context.source)) return;
  const negative = context.source[0] === '-';
  const magnitude = ranchJsonDigits(negative ? context.source.slice(1) : context.source);
  return BigInt.asIntN(64, negative ? -magnitude : magnitude).toString();
}

export function ranchRosterName(value: unknown, source?: string): string {
  if (typeof value !== 'number') return ranchInventoryText(value);
  source ??= String(value);
  if (/^-?\d+$/.test(source)) return ranchJsonLongInteger(value, { source }) ?? String(value);
  const currency = /^(-?)(\d+)\.(\d{1,4})$/.exec(source);
  if (!currency) return ranchFloatText(value);
  // Plain decimals with up to four fractional digits are stored as signed Currency.
  const [, sign, whole, fraction] = currency;
  const magnitude = ranchJsonDigits(whole + fraction) * 10n ** BigInt(4 - fraction.length);
  const scaled = BigInt.asIntN(64, sign ? -magnitude : magnitude);
  return scaled < 0n ? '-' + (-scaled / 10000n) : String(scaled / 10000n);
}

export function ranchIntegerReviver(...fields: (string | RegExp)[]) {
  return function(this: unknown, key: string, value: unknown, context?: { source: string }): unknown {
    const numericField = fields.length
      ? fields.some(field => typeof field === 'string' ? field === key : field.test(key))
      : Array.isArray(this);
    return (numericField ? ranchJsonLongInteger(value, context) : undefined) ?? preserveLongFriendId(key, value, context);
  };
}
