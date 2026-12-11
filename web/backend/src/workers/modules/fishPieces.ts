import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import type { FishInfo, FishPoolLevelInfo, GameData } from '../../qq/gamedata.js';
import { compareDesktopJsonKeys } from '../../qq/desktopJsonKey.js';
import { experienceInteger as integer, experienceReply } from '../experience.js';
import { farmShopPoolLevel } from './farmShop.js';
import { fishRewardItems } from './fishPair.js';
import { withMusselWork } from './mussel.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchOptionalInt32, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

interface DesktopFishExtrasRound {
  cgi: Pick<CgiClient, 'callNCOnce'>;
  game: Pick<GameData, 'fish' | 'fishes' | 'fishPoolLevels'>;
  uid: string;
  now: () => number;
  pool?: Record<string, unknown>;
  currentBag?: () => readonly Record<string, unknown>[] | undefined;
  exchange?: string;
  upgrade?: boolean;
  onLevel?: (level: number) => void;
  onPearl?: (balance: number) => void;
  foodName?: (id: number) => string | undefined;
  onAction: (label: string) => void;
}

type FreeDrawContext = Pick<DesktopFishExtrasRound, 'cgi' | 'now' | 'onAction' | 'foodName'> & { game?: Pick<GameData, 'fish'> };
type FishBookContext = Pick<DesktopFishExtrasRound, 'cgi' | 'game' | 'onAction'>;

interface FreeDrawWindow { used: number; stamp: bigint }

function freeDrawWindow(data: Record<string, unknown>): FreeDrawWindow | undefined {
  const used = ranchOptionalInt32(data.free_times);
  if (used !== undefined && ((5 - used) | 0) > 0) return { used, stamp: ranchInventoryInt64(data.free_stamp) };
}

interface FishBook {
  stars: Map<number, number>;
  flags: Record<string, unknown>;
}

function fishBook(reply: CgiReply): FishBook | undefined {
  const data = reply.data as Record<string, unknown> | null;
  if (!reply.ok || requestStopped(reply) || !data || !ranchTextIsZero(data.ecode) || !Array.isArray(data.list)) return;
  const stars = new Map<number, number>();
  for (const row of data.list) {
    const id = ranchInventoryInt32(row?.fid);
    const count = ranchInventoryInt32(row?.num) >>> 0;
    stars.set(id, count >= 10 ? 3 : count >= 5 ? 2 : count >= 1 ? 1 : 0);
  }
  const flags = data.flag && typeof data.flag === 'object' && !Array.isArray(data.flag) ? data.flag : {};
  return { stars, flags: flags as Record<string, unknown> };
}

function bookRewards(book: FishBook, fishes: readonly FishInfo[]) {
  const series = new Map<number, { size: number; stars: number }>();
  for (const fish of fishes) {
    if (fish.bookSeries === undefined) continue;
    const group = series.get(fish.bookSeries) ?? { size: 0, stars: 0 };
    group.size++;
    group.stars += book.stars.get(fish.id) ?? 0;
    series.set(fish.bookSeries, group);
  }
  return Object.keys(book.flags).sort(compareDesktopJsonKeys).flatMap(key => {
    const id = ranchInventoryInt32(key);
    const group = series.get(id);
    if (!group || group.size <= 0) return [];
    const flag = ranchInventoryInt32(book.flags[key]);
    const total = group.size * 3;
    if (flag === 0 && group.stars >= Math.floor(total / 5)) return [{ id, type: 1 }];
    if (flag === 2 && group.stars >= Math.floor(total / 2)) return [{ id, type: 2 }];
    if (flag === 6 && group.stars >= total) return [{ id, type: 3 }];
    return [];
  });
}

function fryStock(reply: CgiReply): Map<number, number> | undefined {
  if (!reply.ok || reply.authExpired || reply.banUntil || reply.freqCooldownUntil || !Array.isArray(reply.data)) return;
  return fryStockRows(reply.data);
}

function fryStockRows(rows: readonly Record<string, unknown>[]): Map<number, number> {
  const stock = new Map<number, number>();
  for (const row of rows) {
    if (ranchInventoryInt64(row?.type) !== 23n) continue;
    const id = ranchInventoryInt32(row.fId);
    const num = ranchInventoryInt32(row.amount);
    if (num > 0 && !stock.has(id)) stock.set(id, num);
  }
  return stock;
}

function upgradeFryNeeded(level: number, levels: readonly FishPoolLevelInfo[], stock: ReadonlyMap<number, number>): Set<number> {
  if (level === levels.at(-1)?.level) return new Set();
  return new Set(levels.filter((entry) => entry.level >= level).flatMap((entry) => entry.requiredFry
    .filter((fish) => (stock.get(fish.id) ?? 0) < fish.quantity)
    .map((fish) => fish.id)));
}

function requestStopped(reply: CgiReply): boolean {
  return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
}

/** 0x72cdb0 (fish book), 0x70306e (compose), 0x71965c (draw and exchange). */
export class DesktopFishExtras {
  private book?: FishBook;
  private bookRequest?: Promise<CgiReply | undefined>;
  private nextDraw?: FreeDrawWindow;
  private attemptedDraw?: FreeDrawWindow;
  private revision = 0;

  resetBook(): void {
    this.book = undefined;
    this.bookRequest = undefined;
    this.nextDraw = undefined;
    this.attemptedDraw = undefined;
    this.revision++;
  }

  /** 0x6fd36f reads the fish book during the first farm home. */
  runBook(input: FishBookContext): Promise<CgiReply | undefined> {
    if (this.bookRequest) return this.bookRequest;
    const revision = this.revision;
    const task: Promise<CgiReply | undefined> = withMusselWork(input.cgi, () => this.readBook(input, revision)).catch((error) => {
      if (this.bookRequest === task) this.bookRequest = undefined;
      throw error;
    });
    return this.bookRequest = task;
  }

  private async readBook(input: FishBookContext, revision: number): Promise<CgiReply | undefined> {
    for (let attempt = 0; attempt < 4; attempt++) {
      if (revision !== this.revision) return;
      const history = await input.cgi.callNCOnce('NCFishHistory', {});
      if (revision !== this.revision) return;
      if (requestStopped(history)) return history;
      if (!history.data || typeof history.data !== 'object') continue;
      const book = fishBook(history);
      if (!book) return history;
      this.book = book;
      for (const reward of bookRewards(book, input.game.fishes())) {
        const claimed = await input.cgi.callNCOnce('NCFishGetBookGift', { act: 'series', ...reward });
        if (revision !== this.revision) return;
        if (requestStopped(claimed)) return claimed;
        const data = claimed.data as Record<string, unknown> | null;
        if (claimed.ok && ranchTextIsZero(data?.ecode)) input.onAction(`领取鱼苗图鉴奖励 珍珠+${ranchRosterName(data?.pearl)}`);
      }
      return;
    }
  }

  runShop(input: DesktopFishExtrasRound): Promise<CgiReply | undefined> {
    const revision = this.revision;
    return withMusselWork(input.cgi, () => this.revision === revision ? this.shop(input, revision) : Promise.resolve(undefined));
  }

  /** 0x70306e combines the captured pond's pieces after the pairing check. */
  runCompose(input: DesktopFishExtrasRound): Promise<CgiReply | undefined> {
    const revision = this.revision;
    const pieces = input.pool?.piece;
    if (!Array.isArray(pieces)) return Promise.resolve(undefined);
    return withMusselWork(input.cgi, async () => {
      for (const row of pieces) {
        if (revision !== this.revision) return;
        const fish = input.game.fish(ranchInventoryInt32(row?.fid));
        const required = fish ? ranchInventoryInt32(fish.composePieces) : 0;
        if (!fish || required <= 0 || ranchInventoryInt64(row?.num) < BigInt(required)) continue;
        const reply = await input.cgi.callNCOnce('NCFishMaker', { id: fish.id });
        if (revision !== this.revision) return;
        if (requestStopped(reply)) return reply;
        const data = reply.data as Record<string, unknown> | null;
        if (reply.ok && ranchTextIsZero(data?.ecode)) input.onAction(`碎片组合成功 获得 ${fish.name}`);
      }
    });
  }

  runUpgrade(input: DesktopFishExtrasRound, level: number) {
    const revision = this.revision;
    return withMusselWork(input.cgi, () => this.upgradePool(input, level, revision));
  }

  private async upgradePool(input: DesktopFishExtrasRound, level: number, revision: number): Promise<{ level: number; stopped?: CgiReply }> {
    if (!input.upgrade || revision !== this.revision) return { level };
    const { cgi, game, onAction } = input;
    const levels = game.fishPoolLevels();
    const maxLevel = levels.reduce((highest, entry) => Math.max(highest, entry.level), 0);
    const config = level !== maxLevel ? levels.filter(entry => entry.level === level).at(-1) : undefined;
    if (!config) return { level };
    const cached = input.currentBag?.();
    let stock = cached ? fryStockRows(cached) : undefined;
    if (!stock && config.requiredFry.length) {
      const bag = await cgi.callNCOnce('NCBag', {});
      if (revision !== this.revision) return { level };
      if (requestStopped(bag)) return { level, stopped: bag };
      stock = fryStock(bag);
    }
    // 0x719df0 checks the presence of each configured species. The server checks the amount.
    if (!config.requiredFry.every(({ id }) => stock?.has(id))) return { level };
    const upgraded = await cgi.callNCOnce('NCLevelUpPool', {});
    if (revision !== this.revision) return { level };
    const result = upgraded.data as Record<string, unknown> | null;
    if (requestStopped(upgraded) || !result || typeof result !== 'object') return { level, stopped: upgraded };
    if (!upgraded.ok || !ranchTextIsZero(result.ecode)) return { level };
    level++;
    input.onLevel?.(level);
    const consumed = Array.isArray(result.pkg) ? result.pkg.flatMap(row => {
      const fish = game.fish(ranchInventoryInt32(row?.fid));
      return fish ? [`${fish.name}×${ranchRosterName(row?.need)}`] : [];
    }) : [];
    onAction(`鱼塘升级成功 消耗 ${consumed.join(' ')}`.trimEnd());
    return { level };
  }

  /** 0x76896b uses a positive cached deadline and fires on equality. */
  freeDrawDue(now: number): boolean {
    // 0x6cdb5c stores a Delphi local date, including the Unix epoch offset and eight hours.
    return !!this.nextDraw && this.nextDraw.stamp > -(25569n * 86400n + 28800n) && now >= this.nextDraw.stamp;
  }

  runDueDraw(input: FreeDrawContext): Promise<CgiReply | undefined> {
    const revision = this.revision;
    return withMusselWork(input.cgi, async () => {
      const window = this.nextDraw;
      if (revision !== this.revision || !window || !this.freeDrawDue(input.now())) return;
      return this.draw(input, window, revision);
    });
  }

  private rememberDraw(data: Record<string, unknown>): FreeDrawWindow | undefined {
    const window = freeDrawWindow(data);
    this.nextDraw = window && (window.used !== this.attemptedDraw?.used || window.stamp !== this.attemptedDraw?.stamp) ? window : undefined;
    return this.nextDraw;
  }

  private async draw({ cgi, game, foodName, onAction }: FreeDrawContext, window: FreeDrawWindow, revision: number): Promise<CgiReply | undefined> {
    this.nextDraw = undefined;
    this.attemptedDraw = window;
    const reply = await cgi.callNCOnce('NCFishUsePearl', { free: 1 });
    if (revision !== this.revision) return;
    const data = reply.data as Record<string, unknown> | null;
    if (!reply.ok || requestStopped(reply) || !data || !ranchTextIsZero(data.ecode)) return reply;
    this.rememberDraw(data);
    const items = fishRewardItems(reply, id => game?.fish(id)?.name, foodName);
    onAction(items ? `鱼塘免费抽奖成功 获得 ${items}` : '鱼塘免费抽奖成功');
  }

  private async shop(input: DesktopFishExtrasRound, revision: number): Promise<CgiReply | undefined> {
    const { cgi, game, uid, now, exchange, onAction } = input;
    let pool = input.pool;
    if (!pool) {
      const home = await cgi.callNCOnce('MyFish', { ownerId: uid });
      if (revision !== this.revision) return;
      pool = experienceReply(home);
      if (!pool) return home;
    }
    const level = farmShopPoolLevel(pool);
    if (level === undefined || level <= 0) return;

    const levels = game.fishPoolLevels();
    const maxLevel = levels.reduce((highest, entry) => Math.max(highest, entry.level), 0);

    const wantUpgrade = exchange === '升级所需稀有鱼碎片' || exchange === '白色&黄色营养液和升级所需稀有鱼碎片';
    let missingFry = new Set<number>();
    if (wantUpgrade && level < maxLevel) {
      const cached = input.currentBag?.();
      let stock = cached ? fryStockRows(cached) : undefined;
      if (!stock) {
        const bag = await cgi.callNCOnce('NCBag', {});
        if (requestStopped(bag)) return bag;
        if (revision !== this.revision) return;
        stock = fryStock(bag);
      }
      if (stock) missingFry = upgradeFryNeeded(level, levels, stock);
    }

    const wantBoth = exchange === '白色&黄色营养液' || exchange === '白色&黄色营养液和升级所需稀有鱼碎片';
    const wantsWhite = wantBoth || exchange === '白色营养液';
    const wantsYellow = wantBoth || exchange === '黄色营养液';
    const wantFragments = exchange === '未三星鱼碎片';
    let balance = ranchInventoryInt32(pool.pearl);
    let lastDraw: number | undefined;
    const openedShelves = new Set<string>();
    while (true) {
      const home = await cgi.callNCOnce('NCFishPiece', {});
      const shop = home.data as Record<string, unknown> | null;
      if (!home.ok || requestStopped(home) || !shop || !ranchTextIsZero(shop.ecode)) return home;
      if (revision !== this.revision) return;
      const window = this.rememberDraw(shop);
      if (window && (lastDraw === undefined || window.used > lastDraw) && now() > window.stamp) {
        const stopped = await this.draw(input, window, revision);
        if (stopped && requestStopped(stopped)) return stopped;
        if (revision !== this.revision) return;
        lastDraw = window.used;
      }
      if (!(wantsWhite || wantsYellow || wantUpgrade || wantFragments) || !Array.isArray(shop.list)) return;
      const shelfState = JSON.stringify([ranchTextIsZero(shop.n), shop.list.map((offer) => [
        ranchInventoryInt32(offer?.index), ranchInventoryInt32(offer?.id), ranchInventoryInt32(offer?.type),
        ranchInventoryInt64(offer?.exnum).toString(), ranchInventoryInt64(offer?.ex).toString(),
      ])]);
      if (openedShelves.has(shelfState)) return;
      openedShelves.add(shelfState);
      for (const offer of shop.list) {
        if (ranchInventoryInt64(offer?.exnum) !== 0n || ranchInventoryInt64(offer?.ex) > BigInt(balance)) continue;
        const id = ranchInventoryInt32(offer?.id);
        const index = ranchInventoryInt32(offer?.index);
        const type = ranchInventoryInt32(offer?.type);
        const white = type === 37 && id === 276 && wantsWhite;
        const yellow = type === 37 && id === 275 && wantsYellow;
        const fragment = type === 89 && (missingFry.has(id)
          || (wantFragments && game.fish(id) && (this.book?.stars.get(id) ?? 0) < 3));
        if (!white && !yellow && !fragment) continue;
        const exchanged = await cgi.callNCOnce('NCMussleGift', { id: index });
        if (revision !== this.revision) return;
        const result = exchanged.data as Record<string, unknown> | null;
        if (requestStopped(exchanged) || !result || typeof result !== 'object') return exchanged;
        if (!exchanged.ok || !ranchTextIsZero(result.ecode)) continue;
        balance = ranchInventoryInt32(result.pearl);
        input.onPearl?.(balance);
        if (fragment) {
          const name = game.fish(id)?.name;
          if (name) onAction(`鱼塘商店兑换成功：${name}碎片+1  珍珠-50`);
        } else if (index === 275 || index === 276) {
          // 0x723a45 compares the submitted shelf index, even for a nutrient offer.
          onAction(`鱼塘商店兑换成功：${index === 275 ? '黄色' : '白色'}营养液+1  珍珠-50`);
        }
      }
      if (!ranchTextIsZero(shop.n)) return;
      const refreshed = await cgi.callNCOnce('NCMussleRef', {});
      if (revision !== this.revision) return;
      if (!refreshed.ok || requestStopped(refreshed) || !ranchTextIsZero((refreshed.data as Record<string, unknown> | null)?.ecode)) return refreshed;
    }
  }
}
