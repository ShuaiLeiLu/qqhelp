import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import type { CropInfo } from '../../qq/gamedata.js';

export const MAX_SEED_MIX_COUNT = 10_000;
const SEEDS_PER_MIX = 4;

type Currency = 'coins' | 'coupons';

export interface SeedMixPurchase {
  id: number;
  name: string;
  count: number;
  currency: Currency;
  unitPrice: number;
}

export interface SeedMixRequest {
  targetId: number;
  count: number;
  useStock: boolean;
  purchaseLimit?: SeedMixPurchase;
}

export interface SeedMixResult {
  ok: boolean;
  message: string;
  mixed: number;
  purchased: number;
  purchase?: SeedMixPurchase;
  authExpired?: boolean;
}

interface SeedMixPlan {
  target: CropInfo;
  purchase?: SeedMixPurchase;
  stages: Array<{ source: CropInfo; target: CropInfo; count: number }>;
}

function record(value: unknown): Record<string, unknown> | undefined {
  return value && typeof value === 'object' && !Array.isArray(value) ? value as Record<string, unknown> : undefined;
}

function integer(value: unknown): number | undefined {
  if (typeof value !== 'number' && (typeof value !== 'string' || !/^-?\d+$/.test(value))) return undefined;
  const parsed = Number(value);
  return Number.isSafeInteger(parsed) ? parsed : undefined;
}

/** 0x6FC5F0 fills seed inventory only for type=1 and retains the first positive quantity. */
export function parseSeedMixStock(data: unknown): Map<number, number> | undefined {
  if (!Array.isArray(data)) return undefined;
  const stock = new Map<number, number>();
  for (const item of data) {
    const row = record(item);
    const id = integer(row?.cId);
    const amount = integer(row?.amount);
    if (integer(row?.type) === 1 && id !== undefined && id > 0 && amount !== undefined && amount > 0 && !stock.has(id)) {
      stock.set(id, amount);
    }
  }
  return stock;
}

export function seedMixHistory(data: unknown): Map<number, number | null> | undefined {
  const rows = record(data)?.repertory;
  if (!Array.isArray(rows)) return undefined;
  const history = new Map<number, number | null>();
  for (const item of rows) {
    const row = record(item);
    const id = integer(row?.cId);
    const harvested = integer(row?.harvestNumber);
    if (id !== undefined && id > 0) history.set(id, harvested !== undefined && harvested >= 0 ? harvested : null);
  }
  return history;
}

function predecessorByTarget(crops: readonly CropInfo[]): Map<number, CropInfo> {
  const source = new Map<number, CropInfo>();
  for (const crop of crops) {
    if (crop.hybridNextId && !source.has(crop.hybridNextId)) source.set(crop.hybridNextId, crop);
  }
  return source;
}

function isEligible(crop: CropInfo, level: number): boolean {
  return (crop.hybridStar ?? 0) > 0 && crop.level !== undefined && crop.level <= level;
}

export function seedMixBookStars(crop: CropInfo, harvested: number | null): number | null {
  if (harvested === null) return null;
  if (harvested <= 0) return 0;
  if (crop.harvestNum === undefined || crop.output === undefined) return null;
  const perPlant = Math.imul(crop.harvestNum, crop.output);
  // The desktop tests signed 32-bit thresholds from three stars down.
  if (harvested >= Math.imul(perPlant, 11)) return 3;
  if (harvested >= Math.imul(perPlant, 7)) return 2;
  return harvested >= Math.imul(perPlant, 3) ? 1 : 0;
}

export function seedMixCatalogRows(
  crops: readonly CropInfo[],
  level: number,
  stock: ReadonlyMap<number, number> | undefined,
  history: ReadonlyMap<number, number | null> | undefined,
  seriesName: (id: number) => string | undefined,
) {
  const predecessors = predecessorByTarget(crops);
  return crops.filter((crop) => isEligible(crop, level)).map((crop) => {
    const source = predecessors.get(crop.id);
    const harvested = history?.get(crop.id);
    return {
      id: crop.id,
      name: crop.name,
      level: crop.level ?? 0,
      quantity: stock ? stock.get(crop.id) ?? 0 : null,
      sourceName: source?.name ?? null,
      series: crop.seriesId ? seriesName(crop.seriesId) ?? null : null,
      bookStars: history ? seedMixBookStars(crop, harvested === undefined ? 0 : harvested) : null,
    };
  });
}

export function planSeedMix(
  crops: readonly CropInfo[],
  level: number,
  targetId: number,
  count: number,
  stock?: ReadonlyMap<number, number>,
): SeedMixPlan {
  if (!Number.isSafeInteger(count) || count < 1 || count > MAX_SEED_MIX_COUNT) throw new Error('合成数量必须在 1 到 10000 之间');
  const target = crops.find((crop) => crop.id === targetId);
  if (!target || !isEligible(target, level)) throw new Error('当前农场等级无法合成该种子');
  const predecessors = predecessorByTarget(crops);
  const plan: SeedMixPlan = { target, stages: [] };
  let crop = target;
  let needed = count;
  while (needed > 0 && (crop.hybridStar ?? 0) > 0) {
    const source = predecessors.get(crop.id);
    if (!source || (source.hybridStar ?? 0) !== (crop.hybridStar ?? 0) - 1) throw new Error(`缺少 ${crop.name} 的上一级原料资料`);
    plan.stages.push({ source, target: crop, count: needed });
    needed = Math.max(0, needed * SEEDS_PER_MIX - (stock?.get(source.id) ?? 0));
    crop = source;
  }
  if (needed > 0) {
    const usesCoupons = (crop.seedCouponPrice ?? 0) > 0;
    const unitPrice = usesCoupons ? crop.seedCouponPrice! : crop.seedPrice;
    if (unitPrice <= 0) throw new Error(`缺少基础种子 ${crop.name} 的购买资料`);
    plan.purchase = { id: crop.id, name: crop.name, count: needed, currency: usesCoupons ? 'coupons' : 'coins', unitPrice };
  }
  plan.stages.reverse();
  return plan;
}

function allowsPurchase(purchase: SeedMixPurchase, limit?: SeedMixPurchase): boolean {
  return !!limit && limit.id === purchase.id && limit.currency === purchase.currency &&
    Number.isSafeInteger(limit.count) && limit.count >= purchase.count &&
    Number.isSafeInteger(limit.unitPrice) && limit.unitPrice >= purchase.unitPrice;
}

function replyMessage(reply: CgiReply, fallback: string): string {
  const data = record(reply.data);
  const reason = data?.direction ?? data?.errorContent ?? data?.msg;
  return typeof reason === 'string' && reason ? reason : reply.message === 'ok' ? fallback : reply.message || fallback;
}

export async function executeSeedMixPlan(
  cgi: Pick<CgiClient, 'callNCOnce'>,
  plan: SeedMixPlan,
  purchaseLimit?: SeedMixPurchase,
): Promise<SeedMixResult> {
  let purchased = 0;
  let mixed = 0;
  const fail = (message: string, reply?: CgiReply): SeedMixResult => ({
    ok: false,
    message: `${message}。已确认购买原料 ${purchased} 粒，合成目标 ${mixed} 粒。`,
    mixed,
    purchased,
    ...(reply?.authExpired ? { authExpired: true } : {}),
  });

  if (plan.purchase) {
    const purchase = plan.purchase;
    if (!allowsPurchase(purchase, purchaseLimit)) {
      return { ok: false, message: '确认购买缺少的基础种子后开始合成', mixed, purchased, purchase };
    }
    const useCoupons = purchase.currency === 'coupons';
    const batchSize = useCoupons ? 1_000 : 10_000;
    while (purchased < purchase.count) {
      const count = Math.min(batchSize, purchase.count - purchased);
      const reply = useCoupons
        ? await cgi.callNCOnce('NCBuyDQ', { type: 1, tId: purchase.id, number: count })
        : await cgi.callNCOnce('BuySeed', { cId: purchase.id, number: count });
      const data = record(reply.data);
      const ecode = integer(data?.ecode);
      const accepted = reply.ok && integer(data?.code) === 1 && (data?.ecode === undefined || (ecode !== undefined && ecode >= 0));
      if (!accepted) return fail(replyMessage(reply, '基础种子购买结果未确认，请刷新背包'), reply);
      // 0x6D2AAC case 1 logs the quantity in BuySeed's num field; NCBuyDQ logs the requested quantity.
      const actual = useCoupons ? count : integer(data?.num);
      if (actual === undefined || actual < 0 || actual > count) return fail('基础种子实得数量未确认，请刷新背包', reply);
      purchased += actual;
      if (actual !== count) return fail(`基础种子本批购入 ${actual}/${count} 粒，已停止合成`);
    }
  }

  for (const stage of plan.stages) {
    let made = 0;
    while (made < stage.count) {
      // The original sends 0 as the final batch for exact multiples of 1,000.
      const count = Math.min(1_000, stage.count - made);
      const reply = await cgi.callNCOnce('NCSeedsMix', { cropid: stage.source.id, num: count });
      const data = record(reply.data);
      const actual = integer(data?.mix);
      if (!reply.ok || integer(data?.code) !== 1 || actual === undefined || actual < 0 || actual > count) {
        return fail(replyMessage(reply, `${stage.target.name}的合成结果未确认，请刷新背包`), reply);
      }
      if (stage.target.id === plan.target.id) mixed += actual;
      if (actual !== count) return fail(`${stage.target.name}本批合成 ${actual}/${count} 粒，已停止后续批次`);
      made += actual;
    }
  }
  return { ok: true, message: `已合成 ${plan.target.name} × ${mixed}`, mixed, purchased };
}
