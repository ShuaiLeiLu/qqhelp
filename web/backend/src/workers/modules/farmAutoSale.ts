import type { FarmOptions } from '../../config.js';
import { AutomaticWorkSuspended, withAutomaticWork, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import { desktopDescendingLevels, type CropInfo, type GameData } from '../../qq/gamedata.js';
import { readFarmFruitRows, sellFarmFruitSelection } from './farmFruitStorage.js';
import { readFishStorage, sellFishStorage, withFishStorage } from './fishStorage.js';
import { readFriendSeasonSeeds } from './friendCrops.js';
import { ranchInventoryInt32 } from './ranchInventoryFields.js';
import type { SeedLockLookup } from './seedBagLocks.js';
import { storageWriteStatus } from './storageSelection.js';

export interface DesktopFarmAutoSaleContext {
  cgi: CgiClient;
  gamedata: GameData;
  farm: FarmOptions;
  active?: () => boolean;
  seedLocked?: SeedLockLookup;
  log: (channel: 'farm', message: string) => void;
  onAuthExpired: (reason: string) => void;
  onAutoSaleCompleted?: () => void;
  onFruitSaleLocked?: (id: number) => void;
  onSeedPricesRead?: (reply: CgiReply) => void;
  withFruitStorage?: <T>(run: () => Promise<T>) => Promise<T>;
  withFishStorage?: <T>(run: () => Promise<T>) => Promise<T>;
  withSeedBag?: <T>(run: () => Promise<T>) => Promise<T>;
}

export function desktopFarmSaleIds(value: string | undefined): Set<number> {
  return new Set((value ?? '').split(/[\s/,，、|;]+/).filter(token => /^[1-9]\d*$/.test(token)).map(Number).filter(id => id <= 0x7fffffff));
}

function accountBlocked(reply?: CgiReply): boolean {
  return Boolean(reply?.authExpired || reply?.banUntil || reply?.freqCooldownUntil);
}

function unavailable(reply: CgiReply): boolean {
  return !reply.ok || accountBlocked(reply);
}

function autoSaleCropAllowed(id: number, crop: CropInfo | undefined): boolean {
  return id !== 40
    && !(crop?.organicSeed && crop.level === 0 && (crop.totalGrowSeconds ?? Infinity) < 28_800);
}

/** 0x70049c checks NC.Sale before applying KeepLow and the original storage rules. */
async function sellFruit(ctx: DesktopFarmAutoSaleContext, active: () => boolean): Promise<CgiReply | undefined> {
  const { cgi, gamedata: game, farm } = ctx;
  const ids = desktopFarmSaleIds(farm.autoSaleFruitIds);
  if (!ids.size) { ctx.onAutoSaleCompleted?.(); return; }
  const regular = await cgi.getUserCrop();
  if (!active() || unavailable(regular)) return regular;
  const rows = readFarmFruitRows(regular.data, game);
  if (!rows) return regular;
  const bought = await cgi.getUserCrop(false, 1);
  if (!active() || unavailable(bought)) return bought;
  const purchased = readFarmFruitRows(bought.data, game, 1);
  if (!purchased) return bought;
  const keep = Math.max(0, Number(farm.autoSaleCropsKeep));
  const eligible = desktopDescendingLevels([...rows, ...purchased]).filter((row) => ids.has(row.id) && row.num > keep && row.state !== '已锁定'
    && autoSaleCropAllowed(row.id, game.crop(row.id)) && (!farm.saleExceptMill || !row.pasture)
    && (!farm.saleExceptShop || (!row.order && !row.work)));
  if (!eligible.length) { ctx.onAutoSaleCompleted?.(); return; }

  const home = await cgi.callNC('NCHBHome');
  if (!active() || accountBlocked(home)) return home;
  const season = readFriendSeasonSeeds(home);
  if (!season) return home;
  const selected = eligible.filter(({ id }) => !season.ids.has(id));
  const sale = await sellFarmFruitSelection(cgi, game, selected, undefined,
    { season, active, onLocked: ctx.onFruitSaleLocked, automaticKeep: keep });
  if (sale.confirmed) ctx.log('farm', `自动出售果实：已确认 ${sale.confirmed} 项，保留 ${keep}`);
  if (!active() || accountBlocked(sale.reply)) return sale.reply;
  if (!sale.stopped) ctx.onAutoSaleCompleted?.();
  // 0x70049c sets the refresh flag for every positive-reserve sale or any ordinary bulk row.
  if (sale.stopped || selected.some(({ id }) => keep > 0 || (game.crop(id)?.seedCouponPrice ?? 0) <= 0)) {
    for (const partition of [undefined, 1] as const) {
      const refreshed = await cgi.getUserCrop(false, partition);
      if (!active() || unavailable(refreshed) || !readFarmFruitRows(refreshed.data, game, partition)) return refreshed;
    }
  }
  if (sale.stopped) return sale.reply;
}

/** 0x708870 checks NC.SeedsSale. A zero reserve uses 0x708cb0's batch form. */
async function sellSeeds(ctx: DesktopFarmAutoSaleContext, active: () => boolean): Promise<CgiReply | undefined> {
  const { cgi, gamedata: game, farm, seedLocked } = ctx;
  const ids = desktopFarmSaleIds(farm.autoSaleSeedIds);
  if (!ids.size) { ctx.onAutoSaleCompleted?.(); return; }
  const bag = await cgi.getUserSeed();
  if (!active() || unavailable(bag) || !Array.isArray(bag.data)) return bag;
  const keep = Math.max(0, Number(farm.autoSaleSeedsKeep));
  const inventory = bag.data.flatMap((item) => {
    const id = ranchInventoryInt32(item?.cId ?? item?.id);
    if (ranchInventoryInt32(item?.type) !== 1 || id <= 0) return [];
    const crop = game.crop(id);
    return [{ id, crop, level: crop?.level ?? 0, amount: ranchInventoryInt32(item.amount), lock: ranchInventoryInt32(item.isLock) }];
  });
  const rows = desktopDescendingLevels(inventory).filter(({ id, crop, amount, lock }) => {
    if (amount <= keep || !ids.has(id) || !autoSaleCropAllowed(id, crop)) return false;
    if ((lock & 1) !== 0 || seedLocked?.('sell', id)) return false;
    if (farm.saleExceptMillSeeds) {
      const tags = game.cropShopTags(id);
      if (tags.order || tags.work) return false;
    }
    return true;
  });
  const unblocked = (id: number) => !seedLocked?.('sell', id);
  let confirmed = 0;
  let attempted = false;
  let stopped: CgiReply | undefined;
  if (keep === 0 && rows.length) {
    const batch = rows.map(({ id }) => id).filter(unblocked);
    if (batch.length) {
      const reply = await withAutomaticWork(() => batch.every(unblocked), () => cgi.sellFarmSeedIds(batch));
      const status = storageWriteStatus(reply);
      attempted = true;
      if (status === 'stop') stopped = reply;
      if (status === 'confirmed') confirmed = batch.length;
    }
  } else {
    const unconfirmedIds = new Set<number>();
    for (const { id, amount } of rows) {
      if (!active()) break;
      if (unconfirmedIds.has(id) || !unblocked(id)) continue;
      const reply = await withAutomaticWork(() => unblocked(id), () => cgi.sellFarmSeed(id, amount - keep));
      const status = storageWriteStatus(reply);
      attempted = true;
      if (accountBlocked(reply)) {
        stopped = reply;
        break;
      }
      if (status === 'stop') {
        stopped ??= reply;
        unconfirmedIds.add(id);
      }
      if (status === 'confirmed') confirmed++;
    }
  }
  if (confirmed) ctx.log('farm', `自动出售种子：已确认 ${confirmed} 项，保留 ${keep}`);
  if (!active() || accountBlocked(stopped)) return stopped;
  if (!stopped) ctx.onAutoSaleCompleted?.();
  if (attempted) {
    const refreshed = await cgi.getUserSeed();
    if (!active() || unavailable(refreshed) || !Array.isArray(refreshed.data)) return refreshed;
    const prices = await cgi.getBagSeedPrices();
    if (!active() || unavailable(prices)) return prices;
    ctx.onSeedPricesRead?.(prices);
  }
  return stopped;
}

export async function runDesktopFarmAutoSale(ctx: DesktopFarmAutoSaleContext): Promise<boolean> {
  const { cgi, gamedata, farm } = ctx;
  let blocked = false;
  let authExpired = false;
  const active = () => !blocked && (ctx.active?.() ?? true);
  const post = (run: () => Promise<CgiReply | undefined>, queue?: DesktopFarmAutoSaleContext['withFruitStorage']) => {
    const execute = () => withAutomaticWork(active, async () => {
      if (!active()) return;
      const reply = await run();
      if (accountBlocked(reply)) blocked = true;
      if (reply?.authExpired && !authExpired) {
        authExpired = true;
        ctx.onAuthExpired(reply.message);
      }
    });
    return queue ? queue(execute) : execute();
  };
  // 0x72bc60 posts separate tasks. Each inventory keeps its own queue and the account keeps its normal wire pacing.
  const jobs: Promise<void>[] = [];
  if (farm.autoSaleCrops) jobs.push(post(() => sellFruit(ctx, active), ctx.withFruitStorage));
  if (farm.autoSaleSeeds) jobs.push(post(() => sellSeeds(ctx, active), ctx.withSeedBag));
  if (farm.autoSaleFishes) jobs.push(post(async () => {
    const rep = await readFishStorage(cgi, gamedata, true, active);
    if (!active() || rep.failure) return rep.failure;
    const rows = desktopDescendingLevels([...(rep.regular ?? []), ...(rep.purchased ?? [])]);
    const sale = await sellFishStorage(cgi, gamedata, rows, undefined, active);
    if (sale.confirmed) ctx.log('farm', `自动出售成鱼：已确认 ${sale.confirmed} 项`);
    if (active() && !sale.stopped) ctx.onAutoSaleCompleted?.();
    return sale.stopped;
  }, ctx.withFishStorage ?? ((run) => withFishStorage(cgi, run))));
  for (const result of await Promise.allSettled(jobs)) {
    if (result.status === 'rejected' && !(result.reason instanceof AutomaticWorkSuspended && !active())) throw result.reason;
  }
  return !authExpired;
}
