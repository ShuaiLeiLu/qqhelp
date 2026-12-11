import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import type { AnimalInfo } from '../../qq/gamedata.js';
import { ranchSpeciesCatalog } from '../../qq/ranchSpeciesCatalog.js';
import { ranchHourlyRates, type RanchCatalogOffer } from './ranchHourlyRates.js';
import { experienceInteger as integer } from '../experience.js';
import { ranchBagRows, ranchCubStock } from './ranchCubBag.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchInventoryText } from './ranchInventoryFields.js';

export interface RanchBookShare {
  act: 1 | 2 | 3;
  id: number;
}

function record(value: unknown): Record<string, unknown> | undefined {
  return value && typeof value === 'object' && !Array.isArray(value) ? value as Record<string, unknown> : undefined;
}

function seriesReceipt(reply: CgiReply, allowFinalTimeout = false): Record<string, unknown> | undefined {
  const receipt = record(reply.data);
  if (!receipt || reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil
    || reply.httpStatus || receipt.errorContent === '请重新登录') return;
  const finalDecoded = allowFinalTimeout || reply.ranchWriteReturned === true || (reply.attempts !== undefined && reply.attempts >= 4);
  if (!finalDecoded && isRetryableError(receipt)) return;
  const code = Number(receipt.ecode ?? receipt.errorCode);
  return reply.ok || finalDecoded || (Number.isFinite(code) && code < 0) ? receipt : undefined;
}

function isAtlasRetryable(reply: CgiReply): boolean {
  if (reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil) return false;
  if (reply.httpStatus) return true;
  const receipt = record(reply.data);
  if (!receipt) return true;
  if (receipt.errorContent === '请重新登录') return false;
  return isRetryableError(receipt);
}

/** 0x6adda0 confirms the decoded share receipt with a full-width code of one. */
export function ranchBookShareConfirmed(reply: CgiReply, allowFinalTimeout = false): boolean {
  return ranchInventoryInt64(seriesReceipt(reply, allowFinalTimeout)?.code) === 1n;
}

export interface RanchBookShareOutcome {
  ok: boolean;
  confirmed: boolean;
  reply: CgiReply;
  attempts: number;
  reward?: { exp: number; message: string };
}

/**
 * 0x6adda0 sends MCBooksShare through 0x69a0c4 (up to 4 attempts on unreadable/HTTP!=200/timeOut/ecode=-10000).
 * Per 0x69ab68, a fourth parseable HTTP 200 receipt is still evaluated by the caller.
 */
export async function sendRanchBookShare(
  cgi: Pick<CgiClient, 'callMC' | 'callMCOnce'>,
  share: RanchBookShare,
  check: (reply: CgiReply) => boolean,
): Promise<RanchBookShareOutcome> {
  let totalAttempts = 0;
  let reply!: CgiReply;
  for (;;) {
    reply = await cgi.callMC('MCBooksShare', { ...share });
    totalAttempts += Math.max(1, reply.attempts ?? 1);
    if (!check(reply)) return { ok: false, confirmed: false, reply, attempts: totalAttempts };
    if (totalAttempts >= 4 || reply.ranchWriteReturned || !isAtlasRetryable(reply)) break;
  }
  const confirmed = ranchBookShareConfirmed(reply, totalAttempts >= 4);
  if (!confirmed) return { ok: true, confirmed: false, reply, attempts: totalAttempts };
  const reward = share.act === 2
    ? { exp: 0, message: '领取图鉴系列点亮奖励 金币+1000' }
    : { exp: 20, message: share.act === 1 ? '领取动物点亮奖励 经验+20' : '领取动物(★★★)奖励 经验+20' };
  return { ok: true, confirmed: true, reply, attempts: totalAttempts, reward };
}

function rememberHarvestLabel(labels: Map<number, number | null>, id: number, harvests: number | null): void {
  // 0x6ac29e skips the label write for zero and negative harvest counts.
  if ((harvests ?? 0) > 0 || (labels.get(id) ?? 0) <= 0) labels.set(id, harvests);
}

/** The desktop checks the full Int64 before looking up the low dword minus 10000. */
function* ranchHarvestEntries(history: unknown[], acceptPlainIds = false) {
  for (const entry of history) {
    const row = record(entry);
    const encodedId = ranchInventoryInt64(row?.cId);
    const nativeId = encodedId >= 10000n;
    if (!nativeId && (!acceptPlainIds || encodedId <= 0n)) continue;
    const id = Number(BigInt.asIntN(32, nativeId ? encodedId - 10000n : encodedId));
    if (id <= 0) continue;
    // Consumers compare counts only to the star thresholds (at most 20).
    const harvest = nativeId ? Number(ranchInventoryInt64(row?.harvest)) : integer(row?.harvest) ?? null;
    yield { id, harvest };
  }
}

export function readRanchHarvestHistory(history: unknown, acceptPlainIds = false): Map<number, number | null> | undefined {
  if (!Array.isArray(history)) return undefined;
  const harvests = new Map<number, number | null>();
  for (const { id, harvest } of ranchHarvestEntries(history, acceptPlainIds)) rememberHarvestLabel(harvests, id, harvest);
  return harvests;
}

export function ranchBookStars(harvests: number, currentCatalogAnimal: boolean): number {
  return (currentCatalogAnimal ? [8, 12, 20] : [5, 8, 10]).filter((count) => harvests >= count).length;
}

/** 0x6e2cb8 handles at most one transient event, in this priority order. */
export function ranchHarvestBookShare(reply: CgiReply): RanchBookShare | undefined {
  if (!reply.ok || reply.authExpired || reply.banUntil || reply.freqCooldownUntil || !Array.isArray(reply.data)) return undefined;
  const event = record(reply.data[3]);
  const newAnimal = ranchInventoryInt64(event?.newanimal);
  const newThirdStar = ranchInventoryInt64(event?.newstart3);
  const newSeries = ranchInventoryInt64(event?.newseries);
  const eventId = newAnimal || newThirdStar || newSeries;
  if (!eventId) return;
  const value = Number(BigInt.asIntN(32, eventId));
  const act = newAnimal ? 1 : newThirdStar ? 3 : 2;
  const id = act !== 2 && value >= 10000 ? value - 10000 : value;
  return { act, id };
}

interface RanchAtlasContext {
  cgi: CgiClient;
  animals: readonly AnimalInfo[];
  series: ReadonlyMap<number, string>;
  now: () => number;
  check: (reply: CgiReply) => boolean;
  reward: (series: string, coins: bigint, display: string) => void;
}

export class RanchAtlas {
  private catalog?: ReturnType<typeof ranchSpeciesCatalog>;
  private currentCatalogAnimals?: Map<number, RanchCatalogOffer>;
  private readonly bagLevels = new Map<number, number>();
  readonly salePrices = { animal: new Map<number, number>(), product: new Map<number, number>() };
  get animalsOnSale(): ReadonlySet<number> | undefined {
    return this.currentCatalogAnimals && new Set(this.currentCatalogAnimals.keys());
  }
  get catalogRates(): ReadonlyMap<number, RanchCatalogOffer> | undefined { return this.currentCatalogAnimals; }
  bagLevel(id: number): number | undefined { return this.bagLevels.get(id); }
  private history?: Map<number, number | null>;
  private readonly historyByReceipt = new WeakMap<CgiReply, ReadonlyMap<number, number | null>>();
  private readonly seriesCounts = new Map<number, { members: number; lit: number; pending: boolean }>();
  private readonly claimedSeries = new Set<number>();
  private goldBookCounts?: Map<number, number>;

  quoteMatchesCurrentAnimal(id: number): boolean {
    return this.catalog?.quoteRow.get(id) === this.catalog?.historyRow.get(id);
  }

  rememberCatalog(data: unknown, animals: readonly AnimalInfo[], now: number): void {
    // 0x698892 sets the threshold flag when the catalog is first loaded.
    if (this.currentCatalogAnimals || !Array.isArray(data) || !animals.length) return;
    this.catalog = ranchSpeciesCatalog(animals);
    const listed = new Map<number, RanchCatalogOffer>();
    for (const value of data) {
      const row = record(value);
      const id = ranchInventoryInt32(row?.cId);
      if (!row || id <= 0) continue;
      const animal = this.catalog.quoteRow.get(id);
      if (!animal) continue;
      const adult = ranchInventoryInt32(row.productprice);
      const product = ranchInventoryInt32(row.byproductprice);
      if (this.quoteMatchesCurrentAnimal(id)) {
        this.salePrices.animal.set(id, adult);
        this.salePrices.product.set(id, product);
      }
      if (!animal.purchaseDeadline || animal.purchaseDeadline >= now) {
        const level = this.quoteMatchesCurrentAnimal(id) ? this.bagLevels.get(id) : undefined;
        const yellow = listed.get(id)?.yellow || ranchInventoryInt64(row.isvip) === 1n;
        listed.set(id, { ...ranchHourlyRates(animal, row), sellPrice: adult, ...(yellow && { yellow }), ...(level !== undefined && { level }) });
      }
    }
    this.currentCatalogAnimals = listed;
  }

  rememberBagLevels(reply: CgiReply, animal: (id: number) => AnimalInfo | undefined): void {
    if (reply.notFriend || reply.httpStatus) return;
    for (const row of ranchBagRows(reply) ?? []) {
      const stock = ranchCubStock(row);
      if (!stock || !animal(stock.id)) continue;
      const { id } = stock;
      const level = ranchInventoryInt32(row.lv);
      this.bagLevels.set(id, level);
      const offer = this.currentCatalogAnimals?.get(id);
      if (offer && this.quoteMatchesCurrentAnimal(id)) offer.level = level;
    }
  }

  /** 0x6a4930 writes the warehouse price to the matched species before reading its quantity. */
  rememberStoragePrices(reply: CgiReply, animal: (id: number) => AnimalInfo | undefined): void {
    if (!reply.ok || reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil || !Array.isArray(reply.data)) return;
    for (const value of reply.data) {
      const row = record(value);
      if (!row) continue;
      const type = Number(ranchInventoryInt64(row.type));
      if (type !== 2 && type !== 3) continue;
      const rawId = ranchInventoryInt32(row.cId);
      const price = ranchInventoryInt32(row.price);
      const id = type === 3 ? rawId - 10000 : rawId;
      if (id <= 0 || !animal(id)) continue;
      if (type === 2) this.salePrices.product.set(id, price);
      else {
        this.salePrices.animal.set(id, price);
        const offer = this.currentCatalogAnimals?.get(id);
        if (offer && this.quoteMatchesCurrentAnimal(id)) offer.sellPrice = price;
      }
    }
  }

  rememberHistory(reply: CgiReply): ReadonlyMap<number, number | null> | undefined {
    if (!reply.ok) return;
    const prior = this.historyByReceipt.get(reply);
    if (prior) return prior;
    const history = readRanchHarvestHistory(reply.data);
    if (!history) return;
    const labels = new Map(this.history);
    for (const [id, harvests] of history) rememberHarvestLabel(labels, id, harvests);
    this.history = labels;
    this.historyByReceipt.set(reply, labels);
    return labels;
  }

  hasThreeStars(animal: AnimalInfo): boolean {
    return this.stars(animal) === 3;
  }

  stars(animal: AnimalInfo): number | undefined {
    if (!this.history || !this.currentCatalogAnimals) return;
    if (this.catalog?.historyRow.get(animal.id) !== animal) return 0;
    return ranchBookStars(this.history.get(animal.id) ?? 0, this.quoteMatchesCurrentAnimal(animal.id) && this.currentCatalogAnimals.has(animal.id));
  }

  hasHistory(): boolean { return this.history !== undefined; }

  shopHarvests(): ReadonlyMap<number, number | null> {
    // 0x69804c initializes the shop label to "(未点亮)" before any history has arrived.
    return this.history ?? new Map();
  }

  isLit(id: number): boolean | undefined {
    const harvests = this.history?.get(id);
    if (!this.history || harvests === null) return;
    return (harvests ?? 0) > 0;
  }

  bookProgress(animal: AnimalInfo): { lit: boolean; stars: number } | undefined {
    const lit = this.catalog?.historyRow.get(animal.id) === animal && this.isLit(animal.id);
    const stars = this.stars(animal);
    if (lit === undefined || stars === undefined) return;
    return { lit, stars };
  }

  seriesDeficit(id: number): number {
    const counts = this.seriesCounts.get(id);
    return counts ? (counts.members - counts.lit) | 0 : 0;
  }

  goldBookProgress(id: number): { lit: boolean; stars: number } | undefined {
    if (!this.goldBookCounts) return;
    const count = this.goldBookCounts.get(id) ?? -1;
    return { lit: count !== -1, stars: count === -1 ? 0 : count };
  }

  private countGoldBookStars(rows: unknown[], labels: ReadonlyMap<number, number | null>): void {
    if (!this.currentCatalogAnimals || !this.catalog) return;
    // 0x6ac340 increments once per filled star on each positive row, including repeated species.
    // 0x6ac40c sets unlit species to -1 at the end of a pass. Before the first pass the field is zero.
    const initial = this.goldBookCounts ? -1 : 0;
    const counts = this.goldBookCounts ??= new Map<number, number>();
    if (initial === 0) {
      // An earlier list query can have lit a label before the first series check.
      // Its initial zero survives the native sweep even if this receipt omits the species.
      for (const [id, harvests] of labels) {
        if ((harvests ?? 0) > 0 && this.catalog.historyRow.has(id)) counts.set(id, 0);
      }
    }
    for (const { id, harvest } of ranchHarvestEntries(rows)) {
      const animal = this.catalog.historyRow.get(id);
      if (!animal || harvest === null || harvest <= 0) continue;
      const gained = ranchBookStars(harvest, this.quoteMatchesCurrentAnimal(id) && this.currentCatalogAnimals.has(id));
      counts.set(id, ((counts.get(id) ?? initial) + gained) | 0);
    }
  }

  async checkSeries(ctx: RanchAtlasContext, refreshHistory: boolean): Promise<boolean> {
    if (!ctx.animals.length) return true;
    this.catalog = ranchSpeciesCatalog(ctx.animals);
    if (!this.currentCatalogAnimals) {
      const catalog = await ctx.cgi.getAnimals();
      if (!ctx.check(catalog)) return false;
      if (catalog.ok) this.rememberCatalog(catalog.data, ctx.animals, ctx.now());
    }
    if (refreshHistory) {
      const history = await ctx.cgi.callMC('MCMyHistory', {});
      if (!ctx.check(history)) return false;
      if (!history.ok || !Array.isArray(history.data)) return true;
      const labels = this.rememberHistory(history);
      if (!labels) return true;
      this.countGoldBookStars(history.data, labels);
      // 0x6ac453 and 0x6ac476 add the whole catalog's counts once per native history pass.
      for (const animal of ctx.animals) {
        const id = animal.seriesId;
        if (id === undefined || id <= 0 || !ctx.series.has(id)) continue;
        const counts = this.seriesCounts.get(id) ?? { members: 0, lit: 0, pending: false };
        counts.members = (counts.members + 1) | 0;
        if (this.catalog.historyRow.get(animal.id) === animal && (labels.get(animal.id) ?? 0) > 0) {
          counts.lit = (counts.lit + 1) | 0;
        }
        this.seriesCounts.set(id, counts);
      }
    }
    if (!ctx.series.size) return true;
    const claimed = await ctx.cgi.callMC('MCCheckBooksList', {});
    if (!ctx.check(claimed)) return false;
    const claimedRows = seriesReceipt(claimed)?.list;
    if (!Array.isArray(claimedRows)) return true;
    // 0x6ac729 sets the confirmed claim flag without clearing flags absent from a later list.
    for (const row of claimedRows) {
      const id = ranchInventoryInt32(row);
      // The native lookup returns nil on a miss. Its caller then exits via the exception handler.
      if (!ctx.series.has(id)) return true;
      this.claimedSeries.add(id);
    }
    for (const id of ctx.series.keys()) {
      const counts = this.seriesCounts.get(id);
      if (counts && counts.members > 0 && counts.lit >= counts.members) counts.pending = !this.claimedSeries.has(id);
    }
    for (const [id, name] of ctx.series) {
      if (!this.seriesCounts.get(id)?.pending) continue;
      // 0x6ac644 sends MCGetBooksGift through 0x69a0c4 (up to 4 attempts; 4th decoded receipt is evaluated).
      let totalAttempts = 0;
      let claim!: CgiReply;
      for (;;) {
        claim = await ctx.cgi.mcClaimAtlasSeries(id);
        totalAttempts += Math.max(1, claim.attempts ?? 1);
        if (!ctx.check(claim) || claim.authExpired) return false;
        if (totalAttempts >= 4 || claim.ranchWriteReturned || !isAtlasRetryable(claim)) break;
      }
      const amount = seriesReceipt(claim, totalAttempts >= 4)?.num;
      const coins = ranchInventoryInt64(amount);
      if (coins > 0n) ctx.reward(name, coins, ranchInventoryText(amount));
    }
    return true;
  }
}
