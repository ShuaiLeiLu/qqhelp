import type { CgiReply } from '../../qq/cgi.js';
import { ranchInventoryInt32, ranchInventoryInt64 } from './ranchInventoryFields.js';

export type RanchHelpType = 1 | 2;

export interface RanchHelpLimits {
  mosquitoFull: boolean;
  poopFull: boolean;
}

export interface RanchHelpLimitState extends RanchHelpLimits {
  uid: string;
  day: string;
}

export const EMPTY_RANCH_HELP_LIMITS: RanchHelpLimitState = { uid: '', day: '', mosquitoFull: false, poopFull: false };

function record(value: unknown): Record<string, unknown> | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Record<string, unknown>;
}

export interface RanchBadInfo { mosquito: number; poop: number }

export const EMPTY_RANCH_BAD_INFO: RanchBadInfo = { mosquito: 0, poop: 0 };

/** 0x69e31c clears a missing badinfo field and writes each available array row in order. */
export function readRanchBadInfo(value: unknown, previous = EMPTY_RANCH_BAD_INFO): RanchBadInfo {
  if (value === undefined) return EMPTY_RANCH_BAD_INFO;
  if (!Array.isArray(value) || value[0] === undefined) return { ...previous };
  return {
    mosquito: Math.max(0, ranchInventoryInt32(record(value[0])?.num)),
    poop: value[1] === undefined ? previous.poop : Math.max(0, ranchInventoryInt32(record(value[1])?.num)),
  };
}

/** 0x69b2a0 splits up to six mosquitoes across slots 1 and 2, then visits each poop slot. */
export function* ranchHelpSlots(type: RanchHelpType, count: number): Iterable<[pos: number, num: number]> {
  if (type === 2) {
    for (let pos = 0; pos < count; pos++) yield [pos, 1];
  } else if (count > 0 && count <= 6) {
    const first = count <= 2 ? count : Math.ceil(count / 2);
    yield [1, first];
    if (count > first) yield [2, count - first];
  }
}

/** 0x6e2554 reads cleanup counts and rewards independently of the business status. */
export function readRanchHelpResult(type: RanchHelpType, reply: CgiReply) {
  if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil) return;
  const data = record(reply.data);
  if (!data) return undefined;
  const count = ranchInventoryInt64(data.num);
  const reward = ranchInventoryInt32(type === 1 ? data.addExp : data.repNum);
  return { count: Number(BigInt.asIntN(32, count)), positiveCount: count > 0n, reward,
    money: type === 2 ? Math.imul(reward, 30) : 0 };
}
