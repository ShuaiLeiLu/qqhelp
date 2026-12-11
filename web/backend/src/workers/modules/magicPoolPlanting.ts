import type { FarmOptions } from '../../config.js';
import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import { compareDesktopJsonKeys } from '../../qq/desktopJsonKey.js';
import type { GameData } from '../../qq/gamedata.js';
import { readMagicCropStock, readMagicRows } from './guardWash.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

type PlantOptions = Pick<FarmOptions, 'mpAutoPlant' | 'mpOnlyBag' | 'mpDestinyFirst' | 'mpSpeedFirst' | 'mpLowHpLands' | 'mpLowXlLands' | 'mpXuanYuanFirstCount'>;

interface MagicPoolPlantingContext {
  cgi: Pick<CgiClient, 'getMagicCrops' | 'callNCOnce'>;
  bagReply?: CgiReply;
  catalog: Pick<GameData, 'magicCrop'>;
  home: Record<string, unknown>;
  xuanyuanDaycount?: number;
  options: PlantOptions;
  coupon: () => bigint | undefined;
  active: () => boolean;
  pendingLands: Set<number>;
  pendingPurchases: Set<number>;
  onPurchase: (crop: number, price: number) => void;
  onPlant: (land: number, crop: number) => void;
}

interface PlantOutcome {
  needsHome: boolean;
  stopped?: CgiReply;
  requiredCoupon?: number;
  stockBlockReason?: string;
}

const seedCouponShortage = '魔法池购买种子失败（点券不足）';

function ecode(reply: CgiReply): unknown {
  return (reply.data as Record<string, unknown> | null)?.ecode;
}

function confirmed(reply: CgiReply): boolean {
  return reply.ok && !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil
    && !isRetryableError(reply.data) && ranchTextIsZero(ecode(reply));
}

export function magicPoolEmptyLands(home: Record<string, unknown>): number[] {
  if (!Array.isArray(home.land)) return [];
  return home.land.flatMap((row) => {
    const id = ranchInventoryInt32(row?.landid);
    return id > 0 && ranchInventoryInt32(row?.crop_id) === 0 ? [id] : [];
  });
}

/** The homepage shares the bag cache across priority seeds, bag-only sowing and quota purchases. */
export async function plantDesktopMagicPool(ctx: MagicPoolPlantingContext): Promise<PlantOutcome> {
  const lands = magicPoolEmptyLands(ctx.home).filter((id) => !ctx.pendingLands.has(id));
  const outcome: PlantOutcome = { needsHome: false };
  if (!lands.length || !ctx.active()) return outcome;
  const reply = ctx.bagReply ?? await ctx.cgi.getMagicCrops();
  if (!ctx.active()) return outcome;
  const rows = confirmed(reply) ? readMagicRows(reply.data, 'crop') : null;
  if (!rows) return { ...outcome, stopped: reply };
  const seeds = readMagicCropStock(rows, 'seed_num');
  for (const [id, count] of seeds) {
    if (count > 0n) ctx.pendingPurchases.delete(id);
  }
  // The priority selectors enumerate the keyed stock object, while bag-only uses the response rows.
  const seedIds = Array.from(seeds.keys()).sort((a, b) => compareDesktopJsonKeys(String(a), String(b)));
  const select = (type: number) => {
    let selected = 0;
    let score = 0;
    for (const id of seedIds) {
      const count = seeds.get(id)!;
      const config = ctx.catalog.magicCrop(id);
      if (count <= 0n || config?.type !== type || (type === 1 && id >= 14)) continue;
      const rank = type === 3 ? id : config.gain;
      if (rank >= score) { selected = id; score = rank; }
    }
    return selected;
  };
  const unresolved = (response: CgiReply) => {
    const code = ecode(response);
    return isRetryableError(response.data) || !ranchRosterName(code) || ranchTextIsZero(code);
  };
  const homeLands = ctx.home.land as Array<Record<string, unknown> | null>;
  const sow = async (crop: number, id = lands[0], fromStock = true): Promise<boolean> => {
    if (!ctx.active()) return false;
    if (id === undefined) return false;
    if (fromStock) seeds.set(crop, (seeds.get(crop) ?? 0n) - 1n);
    const response = await ctx.cgi.callNCOnce('NCMPPlant', { landid: id, crop_id: crop, type: id > 18 ? 2 : 1 });
    if (!ctx.active()) return false;
    outcome.needsHome = true;
    if (!confirmed(response)) {
      outcome.stopped = response;
      if (unresolved(response)) ctx.pendingLands.add(id);
      return false;
    }
    lands.splice(lands.indexOf(id), 1);
    ctx.pendingLands.add(id);
    ctx.onPlant(id, crop);
    return true;
  };

  // 0x729c12 subtracts the daily harvest count and the crops still on the field.
  const xuanyuanIds = [15, 16];
  const levels = new Map(homeLands.map((land) => [ranchInventoryInt32(land?.landid), ranchInventoryInt32(land?.level)]));
  const bestLevel = Math.max(0, ...levels.values());
  const bestLands = lands.filter((id) => levels.get(id) === bestLevel);
  const growingXuanyuan = homeLands.filter((land) => xuanyuanIds.includes(ranchInventoryInt32(land?.crop_id))).length;
  let xuanyuanRemaining = (ranchInventoryInt32(ctx.options.mpXuanYuanFirstCount) - growingXuanyuan - (ctx.xuanyuanDaycount ?? 0)) | 0;
  for (const id of xuanyuanIds) {
    while (xuanyuanRemaining > 0 && bestLands.length && (seeds.get(id) ?? 0n) > 0n) {
      if (!await sow(id, bestLands.shift())) return outcome;
      xuanyuanRemaining--;
    }
  }

  // 0x729f51 and 0x72a0f6 reserve empty lands for destiny, then speed seeds.
  while (ctx.options.mpDestinyFirst && lands.length && (seeds.get(14) ?? 0n) > 0n) {
    if (!await sow(14)) return outcome;
  }
  while (ctx.options.mpSpeedFirst && lands.length) {
    const seed = select(4);
    if (!seed) break;
    if (!await sow(seed)) return outcome;
  }
  if (ctx.options.mpOnlyBag) {
    // 0x72a44b exits the inner plot scan and advances one original bag row.
    for (const row of rows) {
      if (!lands.length) break;
      const id = ranchInventoryInt32(row.crop_id);
      if (id > 0 && ranchInventoryInt64(row.seed_num) > 0n && !await sow(id)) break;
    }
    return outcome;
  }
  if (!ctx.options.mpAutoPlant) return outcome;

  const hp = homeLands.filter((row) => {
    const id = ranchInventoryInt32(row?.crop_id);
    return id > 0 && ctx.catalog.magicCrop(id)?.type === 2;
  }).length;
  for (const [type, limit, fallback] of [
    [2, (ranchInventoryInt32(ctx.options.mpLowHpLands) - hp) | 0, 4], [3, ranchInventoryInt32(ctx.options.mpLowXlLands), 9], [1, lands.length, 1],
  ] as const) {
    for (let remaining = limit; remaining > 0 && lands.length; remaining--) {
      const crop = select(type);
      if (!crop) {
        if (!ctx.active() || ctx.pendingPurchases.has(fallback)) return outcome;
        const price = ctx.catalog.magicCrop(fallback)?.couponPrice;
        if (price === undefined || !Number.isSafeInteger(price) || price <= 0) return outcome;
        const coupon = ctx.coupon();
        if (coupon === undefined) return { ...outcome, requiredCoupon: price };
        if (coupon < BigInt(price)) return { ...outcome, stockBlockReason: seedCouponShortage };
        const bought = await ctx.cgi.callNCOnce('NCMPBuySeed', { id: fallback, num: 1 });
        if (!ctx.active()) return outcome;
        if (!confirmed(bought)) {
          if (unresolved(bought)) {
            ctx.pendingPurchases.add(fallback);
          } else if (!bought.authExpired && !bought.banUntil && !bought.freqCooldownUntil
            && (bought.raw?.includes('不足') || bought.message?.includes('不足'))) {
            // 0x725ade sends an explicit shortage through the same farm stop as the price check.
            return { ...outcome, stopped: bought, stockBlockReason: seedCouponShortage };
          }
          return { ...outcome, stopped: bought };
        }
        ctx.onPurchase(fallback, price);
        if (!await sow(fallback, lands[0], false)) return outcome;
      } else if (!await sow(crop)) {
        return outcome;
      }
    }
  }
  return outcome;
}
