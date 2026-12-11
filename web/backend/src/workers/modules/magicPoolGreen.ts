import type { FarmOptions } from '../../config.js';
import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import { experienceInteger } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

type GreenOptions = Pick<FarmOptions, 'mpSpGreenExp' | 'mpSpGreenHp' | 'mpSpGreenXl' | 'mpSpGreenXuanYuan'>;

export interface MagicPoolGreenTarget {
  landId: number;
  cropId: number;
  plantTime?: number;
}

/** 0x72abf4–0x72acb3 checks the four desktop switches against planted crops. */
export function magicPoolGreenTargets(
  land: unknown, options: GreenOptions, planted?: ReadonlyMap<number, number>,
): MagicPoolGreenTarget[] {
  if (!Array.isArray(land)) return [];
  const eligible = new Set<number>();
  if (options.mpSpGreenExp) eligible.add(7);
  if (options.mpSpGreenHp) eligible.add(8);
  if (options.mpSpGreenXl) eligible.add(11);
  if (options.mpSpGreenXuanYuan) { eligible.add(15); eligible.add(16); }
  return land.flatMap(row => {
    const landId = ranchInventoryInt32(row?.landid);
    const newlyPlanted = planted?.get(landId);
    const cropId = newlyPlanted ?? ranchInventoryInt32(row?.crop_id);
    if (landId <= 0 || !eligible.has(cropId)) return [];
    return [{ landId, cropId, plantTime: newlyPlanted === undefined ? experienceInteger(row?.plantTime) : undefined }];
  });
}

export function magicPoolGreenAlreadySent(attempt: MagicPoolGreenTarget | undefined, target: MagicPoolGreenTarget): boolean {
  return attempt?.cropId === target.cropId && (attempt.plantTime === undefined || attempt.plantTime === target.plantTime);
}

interface GreenContext {
  cgi: Pick<CgiClient, 'callNCOnce'>;
  targets: readonly MagicPoolGreenTarget[];
  stock: number;
  active: () => boolean;
  attempts: Map<number, MagicPoolGreenTarget>;
  onUse: (field: MagicPoolGreenTarget, remaining: number, message: string) => void;
}

/** 0x7300f8 updates its inventory from the write response before trying the next plot. */
export async function applyDesktopMagicGreen(ctx: GreenContext): Promise<{ needsHome: boolean; stopped?: CgiReply }> {
  let stock = ctx.stock | 0;
  let needsHome = false;
  for (const field of ctx.targets) {
    if (stock <= 0 || !ctx.active()) break;
    if (magicPoolGreenAlreadySent(ctx.attempts.get(field.landId), field)) continue;
    const response = await ctx.cgi.callNCOnce('NCMPUseTool', {
      landid: field.landId, type: 2, landtype: field.landId > 18 ? 2 : 1,
    });
    if (!ctx.active()) return { needsHome };
    if (response.authExpired || response.banUntil || response.freqCooldownUntil) return { needsHome, stopped: response };
    const data = response.data as Record<string, unknown> | null;
    const zero = ranchTextIsZero(data?.ecode);
    const retryable = isRetryableError(response.data);
    if (!retryable && ranchRosterName(data?.ecode) && !zero) continue;
    ctx.attempts.set(field.landId, field);
    needsHome = true;
    if (retryable || !response.ok || !zero) continue;
    const raw = data?.vt2537;
    const remaining = ranchInventoryInt64(raw);
    const used = BigInt.asIntN(64, BigInt(stock) - remaining);
    stock = Number(BigInt.asIntN(32, remaining));
    ctx.onUse(field, stock, `在魔法池对第 [${field.landId}] 块土地使用 神奇绿液-${used} 剩余神奇绿液：${ranchRosterName(raw)}`);
  }
  return { needsHome };
}
