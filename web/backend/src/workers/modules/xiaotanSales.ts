import type { FarmOptions, StallShelfSaleOptions } from '../../config.js';
import { isRetryableError, STALL_CROP_WAREHOUSE, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import type { GameData } from '../../qq/gamedata.js';
import { experienceDay, experienceInteger as integer, experienceReply } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchTextEquals, ranchTextIsZero } from './ranchInventoryFields.js';

function record(value: unknown): Record<string, unknown> | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Record<string, unknown>;
}

export function stallWriteData(reply: CgiReply): Record<string, unknown> | undefined {
  if (reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil || isRetryableError(reply.data)
    || (reply.httpStatus !== undefined && reply.httpStatus !== 200)) return;
  return record(reply.data);
}

export function confirmedStallWrite(reply: CgiReply): boolean {
  return reply.ok && ranchTextIsZero(stallWriteData(reply)?.ecode);
}

function unconfirmedStallWrite(reply: CgiReply): boolean {
  const data = stallWriteData(reply);
  return !data || (ranchTextIsZero(data.ecode) && !reply.ok);
}

/** 0x71a8d7 stores the low dword of saleMoneyType before choosing the currency label. */
export function stallShelfCurrency(row: Record<string, unknown>): 0 | 1 | undefined {
  const type = ranchInventoryInt32(record(row.saleInfo)?.saleMoneyType ?? row['saleInfo.saleMoneyType']);
  if (type === 0 || type === 1) return type;
}

interface FruitStock { id: number; count: number }

function fruitStock(rows: readonly unknown[]): FruitStock[] {
  return rows.flatMap((value) => {
    const row = record(value);
    const id = ranchInventoryInt32(row?.cId ?? row?.id);
    const count = ranchInventoryInt32(row?.amount);
    if (id <= 0 || count <= 0) return [];
    return [{ id, count }];
  });
}

/** 0x6d99c4 derives four unit prices from crop.xml sale. Coins use 200× the coupon price before truncation. */
export function stallUnitPrice(sale: number, currency: 0 | 1, mode: '最大' | '最小'): number {
  if (!Number.isSafeInteger(sale) || sale <= 0) return 0;
  if (currency === 0) return sale * (mode === '最大' ? 5 : 3);
  return Math.floor(mode === '最大' ? sale / 4 : sale * 3 / 20) / 10;
}

export function stallListingWait(level: number): number {
  return 28800 - (level > 1 ? (Math.floor((level - 2) / 3) + 1) * 288 : 0);
}

export function stallAdvertisingWait(level: number): number {
  return 28800 - Math.floor(level / 3) * 288;
}

export interface StallSaleContext {
  cgi: Pick<CgiClient, 'callNCOnce' | 'getUserCrop'> & Partial<Pick<CgiClient, 'cachedCropWarehouse'>>;
  gamedata: Pick<GameData, 'crop' | 'cropShopTags' | 'stallExperienceTarget'>;
  options: FarmOptions;
  home: Record<string, unknown>;
  now: () => number;
  check: (reply: CgiReply) => boolean;
  log: (message: string) => void;
  noteWrite?: () => void;
  preparedNpc?: ReadonlySet<number>;
  refreshHome?: () => Promise<Record<string, unknown> | undefined | false>;
  onShelfUnavailable?: (shelf: number) => void;
}

type StallNpcContext = Pick<StallSaleContext, 'cgi' | 'check' | 'options' | 'home' | 'now' | 'log' | 'noteWrite'> & {
  mayMaintain?: () => boolean;
};

async function readStallFruitStock(ctx: Pick<StallSaleContext, 'cgi' | 'check'>, force = false): Promise<FruitStock[] | undefined | false> {
  const cached = !force && ctx.cgi.cachedCropWarehouse?.(STALL_CROP_WAREHOUSE);
  if (cached) return cached.flatMap(fruitStock);
  const own = await ctx.cgi.getUserCrop();
  if (!ctx.check(own)) return false;
  const additional = await ctx.cgi.getUserCrop(false, 1);
  if (!ctx.check(additional)) return false;
  if (ctx.cgi.cachedCropWarehouse) return ctx.cgi.cachedCropWarehouse({ maxAgeMs: STALL_CROP_WAREHOUSE.maxAgeMs })?.flatMap(fruitStock);
  const regular = experienceReply(own)?.crop;
  const purchased = experienceReply(additional)?.crop;
  if (Array.isArray(regular) && Array.isArray(purchased)) return [...fruitStock(regular), ...fruitStock(purchased)];
}

function npcFruitIds(home: Record<string, unknown>): number[] {
  const npc: unknown[] = Array.isArray(home.npc) ? home.npc : [];
  return npc.slice(0, 2).map((row) => integer(record(row)?.id)).filter((id): id is number => id !== undefined && id > 0);
}

/** 0x71a284 handles NPC demands from the own-stall home before attempting empty shelf upgrades. */
export async function reconcileStallNpc(ctx: StallNpcContext, pending = new Set<number>()): Promise<boolean> {
  const { options, home, cgi } = ctx;
  if (!options.autoSaleNpc || !Array.isArray(home.npc) || home.npc.length === 0) return true;
  const requests = options.xtNoFull ? home.npc.slice(0, 2) : home.npc;
  const needs = requests.flatMap((raw, index) => {
    const row = record(raw);
    const id = integer(row?.id);
    const max = integer(row?.max);
    const sold = integer(row?.num);
    return id !== undefined && id > 0 && max !== undefined && max > 0 && sold !== undefined && sold >= 0
      ? [{ index, id, remaining: max - sold }] : [];
  });
  if (needs.length !== requests.length || (options.xtNoFull && needs.length !== 2)) return true;
  const stock = options.xtNoFull || needs.some(({ remaining }) => remaining > 0) ? await readStallFruitStock(ctx) : undefined;
  if (stock === false) return false;
  // 0x719f53 and 0x719f71 use 0x7087d8's first positive row and compare its quantity.
  const available = (id: number) => stock?.find((fruit) => fruit.id === id && fruit.count > 0 && !pending.has(id));
  // 0x71ab7d–0x71ac7c checks both records before either sale changes inventory.
  if (options.xtNoFull && !needs.every(({ id, remaining }) => {
    const fruit = available(id);
    return fruit && remaining <= fruit.count;
  })) return true;

  for (const need of needs) {
    if (ctx.mayMaintain?.() === false) return true;
    if (need.remaining <= 0) continue;
    const fruit = available(need.id);
    if (!fruit) continue;
    const type = options.autoSaleNpcCurrency === '金币' ? 0 : 1;
    const num = Math.min(need.remaining, fruit.count);
    const reply = await cgi.callNCOnce('NCXTSaleNPC', { itemid: need.id, num, index: need.index, type });
    ctx.noteWrite?.();
    if (!ctx.check(reply)) return false;
    if (confirmedStallWrite(reply)) {
      fruit.count -= num;
      need.remaining -= num;
      ctx.log(`小摊 NPC 收购 #${need.index + 1} 确认出售果实 #${need.id} ×${num}`);
    } else if (unconfirmedStallWrite(reply)) {
      pending.add(need.id);
    }
  }
  const giftEligible = options.xtNoFull ? needs.every(({ id }) => !pending.has(id)) : needs.every(({ remaining }) => remaining === 0);
  const giftTime = integer(home.gifttime);
  if (ctx.mayMaintain?.() !== false && giftTime !== undefined && giftTime >= 0
    && experienceDay(giftTime) !== experienceDay(ctx.now()) && giftEligible) {
    const reply = await cgi.callNCOnce('NCXTNPCGift', {});
    ctx.noteWrite?.();
    if (!ctx.check(reply)) return false;
    if (confirmedStallWrite(reply)) ctx.log('领取小摊 NPC 礼物成功');
  }
  return true;
}

type StallSalePage = ReturnType<typeof salePage>;

function salePage(ctx: StallSaleContext, home = ctx.home) {
  const shelves: unknown[] = Array.isArray(home.shelf) ? home.shelf : [];
  const rank = integer(home.level);
  const hasNextRank = rank !== undefined && rank > 0 && ctx.gamedata.stallExperienceTarget(rank) !== undefined
    ? ctx.gamedata.stallExperienceTarget(rank + 1) !== undefined : undefined;
  const hasActiveAd = shelves.some((raw) => {
    const row = record(raw);
    return integer(row?.status) === 1 && (integer(row?.advsTime) ?? 0) + 7200 >= ctx.now();
  });
  return { shelves, hasNextRank, hasActiveAd, npcFruit: npcFruitIds(home) };
}

function shelfAction(ctx: StallSaleContext, page: StallSalePage, row: Record<string, unknown> | undefined, rule: StallShelfSaleOptions) {
  const status = integer(row?.status);
  if (status === 2) return 'collect';
  const level = integer(row?.level);
  if (level === undefined || level < 0) return;
  const now = ctx.now();
  const shownAt = integer(row?.showTime);
  const listingReady = shownAt !== undefined && shownAt >= 0 && now > shownAt + stallListingWait(level);
  const saleEnabled = rule.enabled ?? ctx.options.xtSaleMoney;
  if (status === 0) {
    if (saleEnabled && (rule.cropId || rule.fallbackCrops) && (shownAt === undefined || shownAt === 0 || listingReady)) return 'list';
    return;
  }
  if (status !== 1) return;
  const lastAd = integer(row?.advsTime);
  if (listingReady) {
    const fruit = integer(record(row?.saleInfo)?.saleItemid);
    if (page.hasNextRank === true && lastAd !== undefined && lastAd >= 0 && now > lastAd + 7200) {
      if (saleEnabled && fruit !== undefined && fruit > 0 && !page.npcFruit.includes(fruit)) return 'replace';
      return;
    }
    if (page.hasNextRank === false && page.npcFruit.length === 0) {
      if (saleEnabled && fruit !== undefined && fruit > 0 && fruit !== integer(rule.cropId)) return 'replace';
      return;
    }
  }
  if (!page.hasActiveAd && (rule.advertise ?? ctx.options.xtAutoAd)
    && lastAd !== undefined && lastAd >= 0 && now > lastAd + stallAdvertisingWait(level)) return 'advertise';
}

function shelfObservation(row: Record<string, unknown> | undefined): string {
  return JSON.stringify([row?.status, row?.level, row?.showTime, row?.advsTime, record(row?.saleInfo)?.saleItemid]);
}

export class StallSales {
  private stockAfter = 0;
  private unconfirmedAdUntil = 0;
  private readonly unconfirmedWrites = new Map<number, { observation: string; until: number }>();

  constructor(private readonly tradePause = { until: 0 }) {}

  wakeStock(): void {
    this.stockAfter = 0;
  }

  private isAttemptPending(shelf: number, row: Record<string, unknown> | undefined, now: number): boolean {
    const pending = this.unconfirmedWrites.get(shelf);
    return pending !== undefined && now < pending.until && pending.observation === shelfObservation(row);
  }

  due(ctx: StallSaleContext): boolean {
    const page = salePage(ctx);
    const now = ctx.now();
    page.hasActiveAd ||= now < this.unconfirmedAdUntil;
    const canList = now >= this.tradePause.until && (now >= this.stockAfter || !!ctx.cgi.cachedCropWarehouse?.(STALL_CROP_WAREHOUSE));
    return page.shelves.some((raw, shelf) => {
      const row = record(raw);
      if (this.isAttemptPending(shelf, row, now)) return false;
      const action = shelfAction(ctx, page, row, ctx.options.xtShelfSales?.[String(shelf + 1)] ?? {});
      return action !== undefined && (action !== 'list' || canList);
    });
  }

  async run(ctx: StallSaleContext): Promise<boolean> {
    const { options, cgi, gamedata } = ctx;
    if (!Array.isArray(ctx.home.shelf)) return true;
    let page = salePage(ctx);
    page.hasActiveAd ||= ctx.now() < this.unconfirmedAdUntil;
    const write: typeof cgi.callNCOnce = async (action, params) => {
      const shelf = Number(params.shelf);
      const observation = shelfObservation(record(page.shelves[shelf]));
      const reply = await cgi.callNCOnce(action, params);
      // 0x71c559 dispatches from the current shelf state on each pass. Hold only ambiguous writes.
      if (unconfirmedStallWrite(reply)) this.unconfirmedWrites.set(shelf, { observation, until: ctx.now() + 5 });
      else this.unconfirmedWrites.delete(shelf);
      ctx.noteWrite?.();
      return reply;
    };
    const rules = options.xtShelfSales ?? {};
    const pending = new Set(ctx.preparedNpc);
    if (!ctx.preparedNpc && !await reconcileStallNpc(ctx, pending)) return false;
    let canReadStock = ctx.now() >= this.stockAfter || !!cgi.cachedCropWarehouse?.(STALL_CROP_WAREHOUSE);
    let forceStockRead = false;
    let stock: FruitStock[] | undefined;
    const choose = (rule: StallShelfSaleOptions, required: number) => {
      const primary = integer(rule.cropId);
      const matches = (id: number | undefined) => {
        const entry = stock?.find((fruit) => fruit.id === id && fruit.count > 0);
        if (!entry || entry.count < required || pending.has(entry.id) || ctx.preparedNpc?.has(entry.id)) return;
        const tags = gamedata.cropShopTags(entry.id);
        if (tags.order || tags.work) return entry;
      };
      if (page.npcFruit.length < 2 || !page.npcFruit.includes(primary ?? 0)) {
        const entry = matches(primary);
        if (entry) return entry;
      }
      let best: FruitStock | undefined;
      for (const token of String(rule.fallbackCrops ?? '').split(/[\s/;,，、|]+/)) {
        const id = integer(token);
        if (id === undefined || id <= 0 || page.npcFruit.includes(id)) continue;
        const entry = matches(id);
        if (entry && (!best || entry.count > best.count)) best = entry;
      }
      return best;
    };
    const rereadSalePage = async () => {
      const latest = await ctx.refreshHome?.();
      if (!latest || !Array.isArray(latest.shelf)) return latest === false ? false : undefined;
      page = salePage(ctx, latest);
      page.hasActiveAd ||= ctx.now() < this.unconfirmedAdUntil;
      return true;
    };

    for (let shelf = 0; shelf < page.shelves.length; shelf++) {
      const row = record(page.shelves[shelf]);
      if (this.isAttemptPending(shelf, row, ctx.now())) continue;
      const rule = rules[String(shelf + 1)] ?? {};
      const action = shelfAction(ctx, page, row, rule);
      if (action === undefined) continue;
      if (action === 'collect') {
        const reply = await write('NCXTHarvest', { shelf });
        if (!ctx.check(reply)) return false;
        if (confirmedStallWrite(reply)) {
          // 0x71cc80 marks the collected shelf unavailable before the pass refreshes the home.
          ctx.onShelfUnavailable?.(shelf);
          const info = record(row?.saleInfo);
          const itemId = ranchInventoryInt32(info?.saleItemid ?? row?.['saleInfo.saleItemid']);
          const quantity = ranchInventoryInt32(info?.saleItemNum ?? row?.['saleInfo.saleItemNum']);
          const name = gamedata.crop(itemId)?.name;
          const currency = row && stallShelfCurrency(row);
          const amount = ranchInventoryInt64(record(reply.data)?.add);
          ctx.log(name && currency !== undefined
            ? `在小摊${shelf + 1}号货架出售[${name}]×${quantity} ${currency === 0 ? '金币' : '点券'}+${amount}`
            : `路边小摊货架 #${shelf + 1} 收款成功`);
        } else if (ctx.refreshHome) {
          const refreshed = await rereadSalePage();
          if (refreshed === false) return false;
        }
        continue;
      }
      if (action === 'advertise') {
        const reply = await write('NCXTADGoods', { shelf });
        if (!ctx.check(reply)) return false;
        const confirmed = confirmedStallWrite(reply);
        page.hasActiveAd = true;
        if (unconfirmedStallWrite(reply)) this.unconfirmedAdUntil = ctx.now() + 5;
        if (confirmed) ctx.log(`路边小摊货架 #${shelf + 1} 打广告成功`);
        else if (ctx.refreshHome) {
          // 0x71ca7a marks this shelf unavailable and occupies the ad slot until the next pass.
          ctx.onShelfUnavailable?.(shelf);
          const refreshed = await rereadSalePage();
          if (refreshed === false) return false;
          page.hasActiveAd = true;
        }
        continue;
      }
      let level = integer(row?.level) ?? 0;
      if (action === 'replace') {
        // 0x71c6c7 / 0x71c79e removes the old listing before 0x71b6b0 chooses its replacement.
        const removed = await write('NCXTOffGoods', { shelf });
        if (!ctx.check(removed)) return false;
        if (removed.banUntil || removed.freqCooldownUntil) return true;
        stock = undefined;
        canReadStock = true;
        forceStockRead = false;
        if (!confirmedStallWrite(removed)) {
          // 0x71d07e refreshes the home before 0x71b6b0 checks the updated listing deadline.
          const refreshed = await rereadSalePage();
          if (refreshed === false) return false;
          if (!refreshed) continue;
          const fresh = record(page.shelves[shelf]);
          const freshLevel = integer(fresh?.level);
          const freshShownAt = integer(fresh?.showTime) ?? 0;
          if (freshLevel === undefined || freshLevel < 0 || freshShownAt < 0 || ctx.now() <= freshShownAt + stallListingWait(freshLevel)) continue;
          level = freshLevel;
        }
      }
      if ((!rule.cropId && !rule.fallbackCrops) || ctx.now() < this.tradePause.until) continue;
      if (!stock) {
        if (!canReadStock) continue;
        const refreshed = await readStallFruitStock(ctx, forceStockRead);
        if (refreshed === false) return false;
        this.stockAfter = refreshed ? 0 : ctx.now() + 30;
        if (!refreshed) {
          canReadStock = false;
          continue;
        }
        stock = refreshed;
        forceStockRead = false;
      }
      const count = 40 + 2 * Math.ceil(level / 3);
      const fruit = choose(rule, count);
      if (!fruit) continue;
      const type = (rule.currency ?? options.xtSaleCurrency) === '金币' ? 0 : 1;
      const mode = (rule.priceMode ?? options.xtPriceMode) === '最小' ? '最小' : '最大';
      const price = stallUnitPrice(gamedata.crop(fruit.id)?.sellPrice ?? 0, type, mode);
      if (price <= 0) continue;
      const reply = await write('NCXTShowGoods', { shelf, itemid: fruit.id, num: count, type, price });
      if (!ctx.check(reply)) return false;
      if (confirmedStallWrite(reply)) {
        fruit.count -= count;
        const name = gamedata.crop(fruit.id)?.name || `果实 #${fruit.id}`;
        ctx.log(`货架 #${shelf + 1} 已上架 ${name} ×${count}，单价 ${price} ${type === 1 ? '点券' : '金币'}`);
        continue;
      }
      const data = stallWriteData(reply);
      if (ranchTextEquals(data?.ret, '-12') || ranchTextEquals(data?.ecode, '-103') || String(data?.direction ?? '').includes('系统繁忙')) {
        this.tradePause.until = Math.max(this.tradePause.until, ctx.now() + 600);
        continue;
      }
      if (unconfirmedStallWrite(reply)) pending.add(fruit.id);
      if (data) {
        // 0x71c0e7 refreshes the warehouse on a decoded refusal even on the final shelf.
        const refreshed = await readStallFruitStock(ctx, true);
        if (refreshed === false) return false;
        this.stockAfter = refreshed ? 0 : ctx.now() + 30;
        stock = refreshed;
        canReadStock = refreshed !== undefined;
        forceStockRead = false;
        continue;
      }
      stock = undefined;
      forceStockRead = true;
    }
    return true;
  }
}
