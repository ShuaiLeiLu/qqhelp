import type { FarmOptions } from '../../config.js';
import { AutomaticWorkSuspended, isRetryableError, MAX_WORKSHOP_SALE_ATTEMPTS, withAutomaticWork, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import type { WorkRecipeInfo } from '../../qq/gamedata.js';
import { parseTransportOrders, transportOrderAllowed, type TransportEligibility } from './transportOrders.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchOptionalInt64, ranchTextIsZero } from './ranchInventoryFields.js';

interface WorkshopStockItem {
  id: number;
  occurrence?: number;
  quantity: number;
  locked: boolean;
  raw: Record<string, unknown>;
}

type WorkshopStockCgi = Pick<CgiClient, 'callNC' | 'getWorkProductList'>;

type WorkshopSelectionItem = { id: number; num: number; occurrence?: number };

/** 0x72bbbc stops at the first match and translates its not-found sentinel to zero. */
export function workshopQuantities(rows: readonly WorkshopStockItem[] = []): Map<number, number> {
  const quantities = new Map<number, number>();
  for (const row of rows) {
    if (!quantities.has(row.id)) quantities.set(row.id, row.quantity === 0x7fffffff ? 0 : row.quantity);
  }
  return quantities;
}

export interface WorkshopAutoSale {
  requestTarget: (retrying?: boolean) => number | undefined;
  stockTarget: () => number;
}

export interface WorkshopStock {
  rows?: WorkshopStockItem[];
  sold: Array<{ id: number; quantity: number }>;
  receipts: string[];
  errors: string[];
  authExpired?: string;
  stopped?: CgiReply;
  uncertain: boolean;
  skipped?: number;
}

function integer(value: unknown): number | undefined {
  const parsed = typeof value === 'string' && /^-?\d+$/.test(value) ? Number(value) : value;
  return typeof parsed === 'number' && Number.isSafeInteger(parsed) ? parsed : undefined;
}

function receiptText(value: unknown): string {
  return typeof value === 'number' || typeof value === 'string' ? String(value) : '';
}

function record(value: unknown): Record<string, unknown> | undefined {
  return value && typeof value === 'object' && !Array.isArray(value) ? value as Record<string, unknown> : undefined;
}

export function workshopHomeLocked(reply: CgiReply): boolean {
  return !reply.authExpired && !reply.notFriend && !reply.banUntil && !reply.freqCooldownUntil &&
    !reply.httpStatus && ranchInventoryInt64(record(reply.data)?.ecode) === -109n;
}

export function workshopHomeData(reply: CgiReply): Record<string, unknown> | undefined {
  const home = record(reply.data);
  if (reply.ok && !reply.authExpired && !reply.notFriend && !reply.banUntil && !reply.freqCooldownUntil
      && !reply.httpStatus && ranchTextIsZero(home?.ecode)) return home;
}

export interface WorkshopAccess { level?: number; locked?: boolean }

/** 0x70ffb8 preserves level on -109 and preserves both fields on other errors. */
export function workshopAccessAfterHome(reply: CgiReply, previous: WorkshopAccess = {}): WorkshopAccess {
  if (workshopHomeLocked(reply)) return { level: previous.level, locked: true };
  const home = workshopHomeData(reply);
  if (home) return { level: ranchInventoryInt32(home.level), locked: false };
  return previous;
}

/** 0x70ffb8 initializes the remaining workshop rounds from the two homepage counters. */
export function workshopRemainingTimes(data: Record<string, unknown>): number | undefined {
  return (ranchInventoryInt32(data.free_work) + ranchInventoryInt32(data.work)) | 0;
}

export function workshopOwned(data: Record<string, unknown>): Set<number> | undefined {
  const recipes = data.recipeList;
  if (!Array.isArray(recipes)) return;
  return new Set(recipes.map(ranchInventoryInt32).filter(id => id !== 0));
}

export function workshopCouponBalance(data: Record<string, unknown> | null | undefined): bigint | undefined {
  return ranchOptionalInt64(record(data?.user)?.coupon ?? data?.coupon);
}

function workshopBatches(recipe: WorkRecipeInfo, materials: ReadonlyMap<number, number>): number | undefined {
  if (!recipe.materials?.length) return;
  return Math.min(...recipe.materials.map(({ id, count }) => Math.floor((materials.get(id) ?? 0) / count)));
}

export function workshopRate(recipe: WorkRecipeInfo): number | null {
  return recipe.workSeconds ? Math.imul(recipe.sellPrice, 60) / recipe.workSeconds : null;
}

/** WorkView 0x679284 uses the unlocked level, product count, one-batch eligibility and learned list. */
export function workshopRecipeRows(
  recipes: readonly WorkRecipeInfo[], level: number, owned: ReadonlySet<number> | undefined,
  materials: ReadonlyMap<number, number> | undefined, products: ReadonlyMap<number, number> | undefined, coupon: bigint | undefined,
) {
  return recipes.filter((recipe) => !recipe.productOnly && recipe.level <= level).map((recipe) => {
    const learned = owned?.has(recipe.id);
    const batches = materials && workshopBatches(recipe, materials);
    let ready: boolean | null = null;
    if (batches === 0 || (learned === false && recipe.buyCoupon !== undefined && coupon !== undefined && coupon < recipe.buyCoupon)) ready = false;
    else if (batches && (learned || (learned === false && recipe.buyCoupon !== undefined && coupon !== undefined))) ready = true;
    return {
      id: recipe.id, name: recipe.name, level: recipe.level, stock: products ? products.get(recipe.id) ?? 0 : null,
      ready, learned: learned ?? null, buyCoupon: recipe.buyCoupon ?? null, sellPrice: recipe.sellPrice,
      minutes: recipe.workSeconds === undefined ? null : Math.trunc(recipe.workSeconds / 60),
      couponPerMinute: workshopRate(recipe), materials: recipe.materialText ?? recipe.desc,
    };
  });
}

/** Manual and automatic sales share the stock read, queue and uncertain-sale tracking. */
export class WorkshopStockReader {
  private queue = Promise.resolve();
  private uncertainSales = new Map<number, { occurrence: number; quantity: number }>();
  private revision = 0;
  private stockRevision = 0;
  private stockRows?: readonly WorkshopStockItem[];

  get cachedRows(): readonly WorkshopStockItem[] | undefined {
    return this.stockRows;
  }

  invalidateStock(): void {
    this.stockRevision++;
    this.stockRows = undefined;
  }

  reset(): void {
    this.revision++;
    this.invalidateStock();
    this.uncertainSales.clear();
  }

  read(
    cgi: WorkshopStockCgi,
    bypassCooldown: boolean,
    autoSale?: WorkshopAutoSale,
  ): Promise<WorkshopStock> {
    const revision = this.revision;
    return this.enqueue(() => this.readAndSell(cgi, bypassCooldown, { autoSale }, () => revision === this.revision));
  }

  sellSelected(cgi: WorkshopStockCgi, requested?: readonly WorkshopSelectionItem[], options?: {
    active?: () => boolean;
    autoSale?: WorkshopAutoSale;
  }): Promise<WorkshopStock & { refresh?: WorkshopStock }> {
    const amounts = requested && [...new Map(requested.map(row => [`${row.id}:${row.occurrence ?? 0}`, row])).values()];
    const revision = this.revision;
    const active = () => revision === this.revision && (options?.active?.() ?? true);
    return this.enqueue(async () => {
      if (amounts?.length === 0) {
        const refresh = await this.readAndSell(cgi, true, { autoSale: options?.autoSale }, active);
        return { sold: [], receipts: [], errors: [], uncertain: refresh.uncertain, authExpired: refresh.authExpired, refresh };
      }
      const result = await this.readAndSell(cgi, false, { amounts }, active);
      if (!result.rows || result.stopped || !active()) return result;
      // 0x6890ac runs the same refresh as the warehouse button before releasing the sale.
      const autoSale = options?.autoSale;
      const refresh = await this.readAndSell(cgi, true, {
        autoSale: autoSale && {
          ...autoSale,
          requestTarget: (retrying) => result.uncertain && this.uncertainSales.size ? undefined : autoSale.requestTarget(retrying),
        },
      }, active);
      return { ...result, refresh };
    });
  }

  private enqueue<T>(run: () => Promise<T>): Promise<T> {
    const next = this.queue.then(run);
    this.queue = next.then(() => {}, () => {});
    return next;
  }

  private async readAndSell(
    cgi: WorkshopStockCgi,
    bypassCooldown: boolean,
    plan: { autoSale: WorkshopAutoSale | undefined } | { amounts?: readonly WorkshopSelectionItem[] },
    active: () => boolean,
  ): Promise<WorkshopStock> {
    const result: WorkshopStock = { sold: [], receipts: [], errors: [], uncertain: false };
    if (!active()) return result;
    const stockRevision = this.stockRevision;
    const reply = await cgi.getWorkProductList(bypassCooldown);
    if (!active()) return result;
    if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil) result.stopped = reply;
    if (reply.authExpired) result.authExpired = reply.message || '授权已过期';
    const data = record(reply.data);
    const stock = data?.product;
    if (!reply.ok || result.stopped || isRetryableError(data) || (data?.ecode !== 0 && data?.ecode !== '0')) {
      result.errors.push(reply.message && reply.message !== 'ok' ? reply.message : '读取加工成品未获成功回包');
      return result;
    }
    if (!Array.isArray(stock)) {
      result.errors.push('响应缺少加工成品列表');
      return result;
    }

    const entries: WorkshopStockItem[] = [];
    const byId = new Map<number, WorkshopStockItem[]>();
    for (const item of stock) {
      const raw = record(item);
      const id = integer(raw?.id ?? raw?.cId);
      const quantity = integer(raw?.num ?? raw?.amount);
      if (!raw || id === undefined || id <= 0 || quantity === undefined || quantity < 0) continue;
      const locked = raw.lock === true || raw.isLock === true || (integer(raw.lock ?? raw.isLock) ?? 0) > 0;
      const group = byId.get(id);
      const entry = { id, quantity, locked, raw, ...(group && { occurrence: group.length }) };
      entries.push(entry);
      if (group) group.push(entry);
      else byId.set(id, [entry]);
    }
    result.rows = entries;
    for (const [id, previous] of this.uncertainSales) {
      if (byId.get(id)?.[previous.occurrence]?.quantity !== previous.quantity) this.uncertainSales.delete(id);
    }
    result.uncertain = this.uncertainSales.size > 0;

    const manual = !('autoSale' in plan);
    const amounts = manual ? plan.amounts : undefined;
    const autoSale = manual ? undefined : plan.autoSale;
    const targets = amounts ? amounts.map(({ id, num, occurrence }) => ({ id, item: byId.get(id)?.[occurrence ?? 0], limit: num }))
      : entries.map(item => ({ id: item.id, item, limit: Infinity }));
    // 0x714080 removes only the amount above RadioGroup_WorkEdt; 0x689034 submits selected stock.
    for (const { id, item, limit } of targets) {
      const keep = manual ? 0 : autoSale?.requestTarget();
      if (keep === undefined) break;
      if (this.uncertainSales.has(id)) {
        result.uncertain = true;
        result.errors.push(`成品 #${id} 的上一笔出售仍待库存确认`);
        continue;
      }
      const observed = item?.quantity ?? 0;
      const excess = Math.min(observed - keep, limit);
      if (!item || excess <= 0) {
        if (manual) result.skipped = (result.skipped ?? 0) + 1;
        continue;
      }
      const submit = () => cgi.callNC('NCWorkSale', { id, num: excess });
      const sale = await withAutomaticWork((_domain, _action, attempts) => active() && (manual || (attempts > 0
        ? autoSale?.requestTarget(true) !== undefined : autoSale?.requestTarget() === keep)), submit)
        .catch((error: unknown) => {
          if (error instanceof AutomaticWorkSuspended) return undefined;
          throw error;
        });
      if (!sale || !active()) break;
      const data = record(sale.data);
      const code = integer(data?.code);
      const sold = integer(data?.num);
      if (sale.authExpired) result.authExpired = sale.message || '授权已过期';
      if (result.authExpired || sale.banUntil || sale.freqCooldownUntil) {
        result.stopped = sale;
        result.errors.push(`成品 #${item.id} 出售中止：${sale.message || result.authExpired || '请求已暂停'}`);
        break;
      }
      const timedOut = isRetryableError(data);
      // The desktop dispatcher returns the fourth raw reply to 0x714760, including a parsed timeout object.
      const readableReply = data !== undefined && (!timedOut || sale.attempts === MAX_WORKSHOP_SALE_ATTEMPTS);
      // 0x7142a3 rereads the configured target after sale; 0x714760 logs the reported sale separately.
      if (autoSale && readableReply) item.quantity = Math.min(observed, autoSale.stockTarget());
      if (data && !timedOut && sale.ok && code === 1) {
        result.receipts.push(`卖出仓库中的加工坊成品 [${receiptText(data.name)}]×${receiptText(data.num)} 点券+${receiptText(data.sale)}`);
      }
      if (readableReply && !timedOut && sale.ok && code === 1 && sold !== undefined && sold > 0 && sold <= excess) {
        if (manual) item.quantity -= sold;
        result.sold.push({ id: item.id, quantity: sold });
        if (sold < excess) result.errors.push(`成品 #${item.id} 已确认出售 ${sold}/${excess} 个`);
      } else if (readableReply && !timedOut && code !== undefined && code !== 1) {
        result.errors.push(`成品 #${item.id} 出售被拒绝：${sale.message}`);
      } else if (readableReply) {
        result.errors.push(`成品 #${item.id} 的回包未确认成交数量`);
      } else {
        this.uncertainSales.set(item.id, { occurrence: byId.get(id)!.indexOf(item), quantity: observed });
        result.uncertain = true;
        result.errors.push(`成品 #${item.id} 出售结果未确认，等待库存更新`);
        break;
      }
    }
    if (!manual && active() && stockRevision === this.stockRevision) this.stockRows = result.rows;
    return result;
  }
}

export function workshopStockTarget(value: number): number {
  return Math.min(99, Math.max(1, Math.trunc(Number(value)) || 3));
}

interface WorkshopSelection {
  recipes: readonly WorkRecipeInfo[];
  owned: ReadonlySet<number>;
  materials: ReadonlyMap<number, number>;
  products: ReadonlyMap<number, number>;
  couponBalance: bigint | undefined;
  level: number;
  count: number;
  strategy: string;
  stockTarget: number;
  selectedRecipeId: number;
  orderNeeds?: ReadonlyMap<number, number>;
  canStockRecipe?: (recipe: WorkRecipeInfo) => boolean;
}

export function workshopRecipeOrderLevelAllowed(recipe: WorkRecipeInfo, loadedOrders: number, forZjOrder: boolean): boolean {
  return workshopOrderLevelAllowed(recipe.orderLevel ?? 0, loadedOrders, forZjOrder);
}

export function workshopOrderLevelAllowed(level: number, loadedOrders: number, forZjOrder: boolean): boolean {
  return level <= loadedOrders || forZjOrder;
}

/** 0x711c64 and 0x71f0dc swap immediately on a strictly shorter recipe. */
export function workshopRecipesByDuration(recipes: readonly WorkRecipeInfo[]): WorkRecipeInfo[] {
  const ordered = recipes.filter((recipe): recipe is WorkRecipeInfo & { workSeconds: number } => recipe.workSeconds !== undefined);
  for (let first = 0; first < ordered.length; first++) {
    for (let next = first + 1; next < ordered.length; next++) {
      if (ordered[next].workSeconds < ordered[first].workSeconds) {
        [ordered[first], ordered[next]] = [ordered[next], ordered[first]];
      }
    }
  }
  return ordered;
}

export function workshopCoolantCount(remainingSeconds: number, free: number, paid: number): number {
  // 0x7149f8 在冷却状态先尝试推进一小时，再检查是否已达到结束时间。
  const needed = Math.max(1, Math.ceil(remainingSeconds / 3600));
  if (needed > free + paid) return 0;
  return needed > free && needed * 3600 - remainingSeconds >= 1800 ? needed - 1 : needed;
}

export function workshopOrderRequirements(
  orders: unknown, options: FarmOptions, account: TransportEligibility, products?: ReadonlyMap<number, number>,
): Map<number, number> {
  const needs = new Map<number, number>();
  if (!Array.isArray(orders)) return needs;
  // 0x711d10 传入标记 1，0x716f94 允许已加载的各级订单参与备货。
  for (const order of parseTransportOrders(orders)) {
    if (!workshopOrderLevelAllowed(order.level, orders.length, options.forZjOrder)) continue;
    if (!transportOrderAllowed(order, options, account)) continue;
    for (const { type, id, count } of order.items) {
      if (type !== 81 || (products?.get(id) ?? 0) >= count) continue;
      needs.set(id, Math.max(count, needs.get(id) ?? 0));
    }
  }
  return needs;
}

export function selectWorkshopRecipe(input: WorkshopSelection): { recipe: WorkRecipeInfo; count: number; buy: boolean } | undefined {
  const eligible = input.recipes.flatMap((recipe) => {
    if (recipe.level > input.level || !recipe.materials?.length) return [];
    const buy = !input.owned.has(recipe.id);
    if (buy && (input.couponBalance === undefined || recipe.buyCoupon === undefined || recipe.buyCoupon > input.couponBalance)) return [];
    return [{ recipe, available: workshopBatches(recipe, input.materials) ?? 0, buy }];
  });
  const candidates = eligible.filter(({ available }) => available >= 1);
  let stockGap = Infinity;
  let selected;
  if (input.strategy.includes('打钩')) {
    selected = candidates.find(({ recipe }) => recipe.id === input.selectedRecipeId);
  } else if (input.strategy.includes('最赚点券')) {
    // 0x711b28 从清单末尾比较，收益相等时保留先找到的项。
    let best = 0;
    for (const candidate of candidates.reverse()) {
      const rate = workshopRate(candidate.recipe) ?? 0;
      if (rate <= best) continue;
      selected = candidate;
      best = rate;
    }
  } else {
    // 0x711d10 先找订单缺的成品。暂时不能做时，留住这些订单秘方要用的原料。
    const reserved = new Set<number>();
    for (const [id, wanted] of input.orderNeeds ?? []) {
      const gap = wanted - (input.products.get(id) ?? 0);
      const candidate = eligible.find(({ recipe }) => recipe.id === id);
      if (gap <= 0 || !candidate) continue;
      if (candidate.available >= 1) {
        selected = candidate;
        break;
      }
      for (const material of candidate.recipe.materials ?? []) reserved.add(material.id);
    }
    if (!selected) {
      const ordered = workshopRecipesByDuration(input.recipes);
      const byId = new Map(candidates.map((candidate) => [candidate.recipe.id, candidate]));
      const recipe = ordered.find((item) => byId.has(item.id) && (input.products.get(item.id) ?? 0) < input.stockTarget &&
        (input.canStockRecipe?.(item) ?? true) && !item.materials?.some(({ id }) => reserved.has(id)));
      if (recipe) selected = byId.get(recipe.id);
    }
    if (selected) stockGap = input.stockTarget - (input.products.get(selected.recipe.id) ?? 0);
  }
  if (!selected) return;

  // 0x7114fc 以材料能否满足为准，不足一整批时只回退到 1 份。
  const requestedCount = Math.min(input.count, stockGap);
  if (requestedCount <= 0) return;
  const count = selected.available >= requestedCount ? requestedCount : 1;
  return { recipe: selected.recipe, count, buy: selected.buy };
}
