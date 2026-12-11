import type { AnimalInfo } from '../../qq/gamedata.js';
import { ranchInventoryInt32 } from './ranchInventoryFields.js';

export interface RanchHourlyRates {
  moneyPerHour: number | null;
  expPerHour: number | null;
}

export interface RanchCatalogOffer extends RanchHourlyRates {
  yellow?: boolean;
  sellPrice?: number | null;
  level?: number;
}

export type RanchCatalogAvailability = ReadonlySet<number> | ReadonlyMap<number, RanchCatalogOffer>;

// Both x87 divisions round to a 64-bit significand. The final store rounds once more to binary64.
// For these integer operands the exponent is always below 63, so scaling uses a left shift.
function extendedQuotient(numerator: bigint, denominator: bigint) {
  let exponent = numerator.toString(2).length - denominator.toString(2).length;
  const belowPowerOfTwo = exponent >= 0 ? numerator < (denominator << BigInt(exponent))
    : (numerator << BigInt(-exponent)) < denominator;
  if (belowPowerOfTwo) exponent--;
  const scale = exponent - 63;
  const scaled = numerator << BigInt(-scale);
  let significand = scaled / denominator;
  const twiceRemainder = (scaled % denominator) * 2n;
  if (twiceRemainder > denominator || (twiceRemainder === denominator && (significand & 1n) === 1n)) significand++;
  return { significand, scale };
}

function perHour(total: number, hours: ReturnType<typeof extendedQuotient> | undefined): number | null {
  if (!hours) return null;
  if (total === 0) return 0;
  const rate = extendedQuotient(BigInt(Math.abs(total)), hours.significand);
  return Math.sign(total) * Number(rate.significand) * 2 ** (rate.scale - hours.scale);
}

/** 0x697c50 builds the production period and batch count from the species' nextTime list. */
export function ranchProductionCycle(animal: AnimalInfo) {
  const times = animal.nextTimes;
  const startsAt = (((times?.[0] ?? 0) | 0) + ((times?.[1] ?? 0) | 0)) | 0;
  const period = (((times?.[3] ?? 0) | 0) + ((times?.[4] ?? 0) | 0)) | 0;
  const batches = period > 0 ? Math.ceil(((times?.[2] ?? 0) | 0) / period) : 0;
  return { startsAt, period, batches };
}

/** 0x698950 computes signed 32-bit totals before converting to a floating point hourly rate. */
export function ranchHourlyRates(animal: AnimalInfo, quote: Record<string, unknown>): RanchHourlyRates {
  if (animal.goldDiamond) return { moneyPerHour: 0, expPerHour: 0 };
  const seconds = (animal.nextTimes?.[5] ?? 0) | 0;
  const { batches } = ranchProductionCycle(animal);
  const cost = ranchInventoryInt32(quote.price);
  const adult = ranchInventoryInt32(quote.productprice);
  const product = ranchInventoryInt32(quote.byproductprice);
  const output = ranchInventoryInt32(quote.output);
  const adultExp = ranchInventoryInt32(quote.harvestpExp);
  const productExp = ranchInventoryInt32(quote.harvestbExp);
  const money = (Math.imul(Math.imul(output, product), batches) + adult - cost) | 0;
  const exp = (Math.imul((productExp + 5) | 0, batches) + adultExp) | 0;
  const hours = seconds > 0 ? extendedQuotient(BigInt(seconds), 3600n) : undefined;
  return { moneyPerHour: perHour(money, hours), expPerHour: perHour(exp, hours) };
}
