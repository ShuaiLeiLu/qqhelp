import { validLandPlantingRule, type FarmOptions } from '../../config.js';
import { isRetryableError, withAutomaticWork, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import type { CropInfo, GameData } from '../../qq/gamedata.js';
import { experienceDay, experienceInteger as integer, experienceReply } from '../experience.js';
import { cropPhaseAt, isGrowing, nativeSeedLandBitmap } from './farmOutput.js';
import { readFriendSeasonSeeds, seasonPlantingOrder, type FriendSeasonSeeds } from './friendCrops.js';
import { farmShopPrivileges, seedCouponPurchaseBlock } from './farmShop.js';
import { readFishBag } from './fishStock.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchOptionalInt32, ranchOptionalInt64 } from './ranchInventoryFields.js';
import { seedMixHistory } from './seedMix.js';
import { timeTrainingPlantResult } from './timeFarmTraining.js';
import type { SeedLockLookup } from './seedBagLocks.js';
import { timeFarmReplyOutcome, timeYardBlocked, timeYardReply, timeYardWriteUnknown } from './timeYard.js';
import { hasAtlasHarvest, isTimeAtlasStrategy, quickAtlasReplacement, selectTimeAtlasCrop, TIME_ATLAS_FAST, TIME_ATLAS_FIRST, TIME_ATLAS_THREE } from './timePlantingAtlas.js';
import { readTimeFruitNeeds, type TimeFruitNeeds, type TimePlantingDemandAccount } from './timePlantingNeeds.js';

type Row = Record<string, unknown>;

export interface TimePlantingLand {
  id: number;
  bitmap: number;
  cropId: number;
  stage: number;
  season?: number;
  plantedAt?: number;
}

const RICE_ID = 6085;
const ORDER_FRUIT = '订单缺少果实种子';
const WORKSHOP_FRUIT = '加工坊秘方果实';
const SEASON_SEED = '节气种子';
const PICKED_SEED = '列表打钩种子';
const PRIMARY_WITH_FALLBACK = new Set([
  '背包内最赚钱种子', PICKED_SEED, TIME_ATLAS_FIRST, TIME_ATLAS_FAST, TIME_ATLAS_THREE,
]);

function positive(value: unknown): number | undefined {
  const number = integer(value);
  return number !== undefined && number > 0 ? number : undefined;
}

function isRecord(value: unknown): value is Row {
  return value !== null && typeof value === 'object' && !Array.isArray(value);
}

function uncertainWrite(reply: CgiReply): boolean {
  return timeYardBlocked(reply) || timeYardWriteUnknown(reply);
}

/** 0x6f8b00 stores the first maturity time using the plot bitmap and the crop's special flag. */
export function timeMaturityDuration(first: number, bitmap: number, special: boolean): number {
  if (bitmap === 8) return special ? Math.floor(first * 8 / 10) : Math.floor(first * 3 / 2400) * 600;
  if (bitmap === 4) return special ? Math.floor(first * 9 / 10) : Math.floor(first * 8 / 6000) * 600;
  if (bitmap === 2 && !special) return Math.floor(first * 9 / 6000) * 600;
  return first;
}

function sameDayTier(lands: readonly TimePlantingLand[], empty: ReadonlySet<number>, now: number,
  catalog: Pick<GameData, 'crop'>, isShopCrop: (id: number) => boolean): number {
  const highest = Math.max(0, ...lands.map((land) => land.bitmap));
  if (highest === 0) return 0;
  const canFinish = (land: TimePlantingLand) => {
    if (empty.has(land.id) || land.cropId === 0 || !isGrowing(land.stage)) return true;
    const crop = catalog.crop(land.cropId);
    const first = crop?.matureSeconds;
    if (!first || !land.plantedAt || land.season === undefined) return false;
    const base = timeMaturityDuration(first, land.bitmap, isShopCrop(land.cropId) || getsTimeLandBonus(crop));
    const count = Math.max(1, crop.harvestNum ?? 1);
    const repeat = count > 1 ? ((crop.totalGrowSeconds ?? first) - first) / (count - 1) : 0;
    const end = Math.max(now, land.plantedAt + base + Math.max(0, count - land.season - 1) * repeat);
    return experienceDay(end) === experienceDay(now);
  };
  if (lands.some((land) => land.bitmap === highest && canFinish(land))) return highest;
  // 0x7490b0–0x74918e tries the first other bonus land that can finish today.
  return lands.find((land) => land.bitmap > 0 && canFinish(land))?.bitmap ?? 0;
}

const LAND_RATES: Readonly<Record<number, readonly [yieldRate: number, timeRate: number, experienceRate: number]>> = {
  1: [1.1, 1, 1],
  2: [1.2, 0.8, 1],
  4: [1.28, 0.8, 1.28],
  8: [1.3, 0.75, 1.3],
  16: [1.32, 0.72, 1.32],
  32: [1.32, 0.72, 1.4],
};

export function getsTimeLandBonus(crop: CropInfo): boolean {
  const duration = crop.totalGrowSeconds ?? crop.matureSeconds;
  return Boolean(crop.organicSeed && crop.level === 0 && duration && duration < 28800);
}

/** 0x66905d applies the selected crop's land requirement if 0x6c23d6 set the short organic crop flag. */
export function timePickedSeedMinimumBitmap(crop: CropInfo): number {
  return getsTimeLandBonus(crop) ? nativeSeedLandBitmap(crop.seedLand ?? 0) : 0;
}

export function rankLandSeed(crop: CropInfo, mode: string, bitmap: number, held: boolean, timeLand = true): number | undefined {
  const duration = crop.totalGrowSeconds ?? crop.matureSeconds;
  const seasons = crop.harvestNum ?? 1;
  if (!duration || duration <= 0) return;
  const required = nativeSeedLandBitmap(crop.seedLand ?? 0);
  const bonus = mode === '背包内最赚钱种子' ? required !== bitmap : (!timeLand || getsTimeLandBonus(crop)) && required < bitmap;
  const [yieldRate, timeRate, experienceRate] = (bonus ? LAND_RATES[bitmap] : undefined) ?? [1, 1, 1];
  const time = duration * timeRate / 3600;
  const coupons = (crop.seedCouponPrice ?? 0) > 0;
  // 0x6c31e9–0x6c3947 builds gross and net hourly scores. 0x747fca selects the gross score only for a seed already in stock.
  const gross = seasons * (crop.output ?? 0) * crop.sellPrice * yieldRate;
  const net = gross - (held ? 0 : (crop.seedCouponPrice ?? 0) || crop.seedPrice);
  switch (mode) {
    case '背包内最赚钱种子': return gross / time;
    case '最赚点券': return coupons ? net / time : undefined;
    case '最赚金币': return coupons ? undefined : net / time;
    case '最高经验': return required <= bitmap ? (seasons * crop.harvestExp * experienceRate + 5) / time : undefined;
  }
}

interface TimePlantingCycle {
  hasLimitedTimeCrop?: (id: number) => boolean;
  cgi: CgiClient;
  catalog: Pick<GameData, 'crop'>;
  options: Pick<FarmOptions, 'autoTimeLimitedSeed' | 'timeAutoBuySeed' | 'timeOnlyTopLand'
    | 'autoPlantTimeSeed' | 'timeLandPlantStrategy' | 'timeLandPlantFallback' | 'timeLandSameToPre' | 'timeLandRules'
    | 'timeLandPrimarySeedId' | 'timeLandFallbackSeedId'
    | 'hbFirstSeed' | 'hbFirstSeedIdx'>;
  now: number;
  silver?: number | bigint;
  lands: readonly TimePlantingLand[];
  empty: readonly TimePlantingLand[];
  demandAccount?: TimePlantingDemandAccount;
  seedLocked?: SeedLockLookup;
  ordinaryPlantings?: readonly number[];
  random?: () => number;
  reserveTrainingLand?: (land: TimePlantingLand) => boolean;
  readSeasonHome: () => Promise<CgiReply>;
  cachedSeason?: FriendSeasonSeeds;
  readSeedShop?: () => Promise<CgiReply>;
  onHome?: (home: Row) => void;
  onAction: (message: string) => void;
  active?: () => boolean;
  waitingForSeason?: boolean;
  onSeasonWaiting?: (waiting: boolean) => void;
  onSeedShortage?: (reason: string) => void;
}

type TimeLandRuleOptions = Pick<FarmOptions, 'autoPlantTimeSeed' | 'timeLandPlantStrategy' | 'timeLandPlantFallback'
  | 'timeLandSameToPre' | 'timeLandRules' | 'timeLandPrimarySeedId' | 'timeLandFallbackSeedId'>;
type TimeLandPlan = { enabled: boolean; primary: string; primarySeedId?: number; fallback: string; fallbackSeedId?: number };

function resolveTimeLandRules(lands: readonly { id: number }[], options: TimeLandRuleOptions, readSaved = true) {
  const plans = new Map<number, TimeLandPlan>();
  let previous: ReturnType<typeof plans.get>;
  for (const land of lands) {
    const override = options.timeLandRules?.[String(land.id)];
    const primary = override?.primary ?? options.timeLandPlantStrategy;
    const fallback = override?.fallback ?? options.timeLandPlantFallback;
    const own = {
      enabled: override?.enabled ?? options.autoPlantTimeSeed,
      primary, primarySeedId: override?.primarySeedId ?? (options.timeLandPrimarySeedId || undefined),
      fallback,
      fallbackSeedId: override?.fallbackSeedId ?? (options.timeLandFallbackSeedId || undefined),
    };
    const inherit = (override?.inheritPrevious ?? options.timeLandSameToPre) && (land.id - 1) % 30 !== 0
      && !(readSaved && override?.inheritanceSaved);
    const rule = inherit && previous ? previous : own;
    plans.set(land.id, rule);
    previous = rule;
  }
  return plans;
}

/** 0x65581c saves each time plot's resolved plan and that plot's own inheritance switch. */
export function saveTimeLandInheritance(lands: readonly { id: number }[], options: TimeLandRuleOptions): FarmOptions['timeLandRules'] {
  if (!lands.length) return options.timeLandRules;
  const rules = { ...options.timeLandRules };
  const plans = resolveTimeLandRules(lands, options, false);
  for (const [index, { id }] of lands.entries()) {
    const rule = rules[String(id)];
    const canInherit = index > 0 && (id - 1) % 30 !== 0;
    if (canInherit && (rule?.inheritPrevious ?? options.timeLandSameToPre)) {
      const saved = { ...plans.get(id), inheritPrevious: rule?.inheritPrevious, inheritanceSaved: true };
      if (validLandPlantingRule(saved)) rules[String(id)] = saved;
    } else if (rule && (rule.inheritanceSaved || (!canInherit && rule.inheritPrevious))) {
      const { inheritanceSaved, ...own } = rule;
      rules[String(id)] = canInherit ? own : { ...own, inheritPrevious: false };
    }
  }
  return rules;
}

export function growingCropIds(lands: readonly Pick<TimePlantingLand, 'cropId' | 'stage' | 'season'>[], catalog: Pick<GameData, 'crop'>): number[] {
  return lands.flatMap((land) => {
    const seasons = catalog.crop(land.cropId)?.harvestNum ?? 1;
    return land.cropId > 0 && (isGrowing(land.stage)
      || land.stage === 6 && (land.season ?? 0) + 1 < seasons) ? [land.cropId] : [];
  });
}

export function readDesktopTimeSeedShop(reply: CgiReply) {
  const shop = timeFarmReplyOutcome(reply) === 'confirmed' && isRecord(reply.data) ? reply.data.shop : undefined;
  if (!Array.isArray(shop)) return;
  const byCrop = new Map(shop.flatMap((row) => {
    if (!isRecord(row) || ranchInventoryInt64(row.itemtype) !== 1n) return [];
    const id = ranchInventoryInt32(row.itemid);
    if (id <= 0) return [];
    const product = { id, entryId: ranchOptionalInt32(row.id), limit: ranchOptionalInt32(row.limitmax), used: ranchOptionalInt32(row.curnum) };
    return [[id, product] as const];
  }));
  return [...byCrop.values()];
}

/** 0x748efc–0x749320 consumes shop seeds before per-land selection; 0x749dae–0x749e0a fills with rice. */
export async function runDesktopTimePlanting({ cgi, catalog, options, now, silver, lands, empty, demandAccount, seedLocked, hasLimitedTimeCrop,
  ordinaryPlantings = [], random = Math.random, reserveTrainingLand, readSeasonHome, cachedSeason, readSeedShop, onHome, onAction,
  active = () => true, waitingForSeason = false, onSeasonWaiting, onSeedShortage }: TimePlantingCycle): Promise<CgiReply | undefined> {
  const plans = resolveTimeLandRules(lands, options);
  const canPlant = empty.some((land) => plans.get(land.id)?.enabled);
  // 0x74a064 checks the ordinary work first, including empty, mature and withered plots.
  const quickPlots = demandAccount && !canPlant && !lands.some((land) => land.cropId > 0 && (land.stage === 6 || land.stage === 7))
    ? lands.filter((land) => plans.get(land.id)?.primary === TIME_ATLAS_FAST
    && land.cropId > 0 && isGrowing(land.stage) && (land.season ?? 0) > 0) : [];
  if (!active() || (!options.autoTimeLimitedSeed && !canPlant && !quickPlots.length)) return;
  const quote = await (readSeedShop?.() ?? cgi.callNC('NCCheckTimeSeed', { shopid: 1 }));
  if (timeYardBlocked(quote)) return quote;
  const products = readDesktopTimeSeedShop(quote);
  if (!products || !active()) return;
  products.sort((a, b) => (catalog.crop(a.id)?.nativeCatalogIndex ?? Number.MAX_SAFE_INTEGER)
    - (catalog.crop(b.id)?.nativeCatalogIndex ?? Number.MAX_SAFE_INTEGER));
  const shopCrops = new Set([RICE_ID, ...products.map((product) => product.id)]);

  const balance = typeof silver === 'bigint' ? silver : ranchOptionalInt64(silver);
  let boughtAny = false;
  if (options.autoTimeLimitedSeed && options.timeAutoBuySeed && balance !== undefined && balance >= 0n) {
    const productByCrop = new Map(products.map(product => [product.id, product]));
    const seedPrice = (crop: CropInfo | undefined) => ranchOptionalInt32(crop?.seedCouponPrice || crop?.seedPrice);
    for (const product of products) {
      if (!active()) return;
      const { id, entryId, limit, used } = product;
      const price = seedPrice(catalog.crop(id));
      if (entryId === undefined || entryId <= 0 || limit === undefined || limit < 1 || limit > 30 || used === undefined
        || used < 0 || price === undefined || price <= 0) continue;
      // 0x7474b4 divides the account's Int64 balance by the catalog price, then uses EAX.
      const affordable = Number(BigInt.asIntN(32, balance / BigInt(price)));
      const amount = Math.min((limit - used) | 0, affordable);
      if (amount <= 0) continue;

      const reply = await cgi.callNCOnce('NCTimeBuySeed', { appid: 353, shopid: 1, buyid: entryId, buycount: amount });
      if (!active()) return;
      const outcome = timeFarmReplyOutcome(reply);
      if (outcome === 'unknown') return reply;
      if (outcome !== 'confirmed' || !isRecord(reply.data)) continue;
      boughtAny = true;
      // 0x6d2ea6 processes pkg in order and updates the catalog's used quota, not the homepage balance.
      if (!Array.isArray(reply.data.pkg)) continue;
      for (const item of reply.data.pkg) {
        const cropId = ranchInventoryInt32(item?.id);
        const crop = catalog.crop(cropId);
        if (!crop) break;
        const count = ranchInventoryInt32(item?.num);
        const limitRow = productByCrop.get(cropId);
        const cost = Math.imul(seedPrice(crop) ?? 0, count);
        let message = `在时光农场【商店】购买种子 [${crop.name}]×${count} 银子-${cost}`;
        if (limitRow?.limit && limitRow.limit > 0) {
          limitRow.used = ((limitRow.used ?? 0) + count) | 0;
          message += ` 今日上限：${limitRow.used}/${limitRow.limit}`;
        }
        onAction(message);
      }
    }
  }
  if (!empty.length && !quickPlots.length && !boughtAny) return;

  // 0x748f62 reloads the bag after buying. A shop quota is never used as seed inventory.
  const bagReply = await cgi.getUserSeed();
  if (timeYardBlocked(bagReply)) return bagReply;
  const bag = readFishBag(bagReply);
  if (!bag || !active() || (!empty.length && !quickPlots.length)) return;
  const seeds = new Map<number, number>();
  const locked = new Set<number>();
  const replaceBag = (rows: typeof bag) => {
    seeds.clear();
    locked.clear();
    for (const row of rows) {
      const id = positive(row.cId);
      const stock = positive(row.amount);
      const lock = integer(row.isLock) ?? 0;
      if (integer(row.type) !== 1 || !id) continue;
      if ((lock & 2) !== 0) locked.add(id);
      else if (stock) seeds.set(id, (seeds.get(id) ?? 0) + stock);
    }
  };
  replaceBag(bag);
  const left = new Map(empty.map((land) => [land.id, land]));
  const isShopCrop = (id: number) => shopCrops.has(id) || hasLimitedTimeCrop?.(id) === true;
  const minimum = options.timeOnlyTopLand ? sameDayTier(lands, new Set(left.keys()), now, catalog, isShopCrop) : 0;
  // 0x748cd8 walks the marked crop catalog and checks the bag before each planting.
  const plantedThisRound: number[] = [];
  let needs: TimeFruitNeeds | undefined;
  const setSeasonWaiting = (waiting: boolean) => {
    if (!active() || waitingForSeason === waiting) return;
    waitingForSeason = waiting;
    onSeasonWaiting?.(waiting);
  };
  const reportShortage = (land: TimePlantingLand, detail: string) => {
    if (active()) onSeedShortage?.(`时光农地第 ${land.id} 号地播种失败，${detail}`);
  };
  const plant = async (land: TimePlantingLand, ids: readonly number[], { checkLocalLock = false, allowMissingStock = false }:
    { checkLocalLock?: boolean; allowMissingStock?: boolean } = {}): Promise<CgiReply | undefined> => {
    for (const id of ids) {
      const amount = seeds.get(id) ?? 0;
      const mayPlant = () => active() && (!checkLocalLock || !seedLocked?.('plant', id));
      if ((!allowMissingStock && amount <= 0) || !mayPlant()) continue;
      const result = await withAutomaticWork(mayPlant, () => cgi.timePlant(land.id, id));
      if (!active()) return;
      const outcome = timeFarmReplyOutcome(result);
      if (outcome === 'unknown') return result;
      if (outcome === 'rejected') {
        if (timeTrainingPlantResult(result) === 'outOfSeeds') {
          const reread = await cgi.getUserSeed();
          const refreshed = readFishBag(reread);
          if (timeYardBlocked(reread) || !refreshed || !active()) return reread;
          replaceBag(refreshed);
        }
        continue;
      }
      left.delete(land.id);
      seeds.set(id, Math.max(0, amount - 1));
      plantedThisRound.push(id);
      onAction(`时光农场第 ${land.id} 号地播种 [${catalog.crop(id)?.name ?? id}]`);
      break;
    }
  };
  if (options.autoTimeLimitedSeed) {
    const catalogIds = demandAccount?.catalog.crops?.map(crop => crop.id) ?? [];
    const specials = [...new Set([...catalogIds, ...shopCrops, ...seeds.keys()])].flatMap(id => {
      const crop = catalog.crop(id);
      return id !== RICE_ID && crop && (isShopCrop(id) || getsTimeLandBonus(crop)) ? [crop] : [];
    }).sort((a, b) => (a.nativeCatalogIndex ?? a.id) - (b.nativeCatalogIndex ?? b.id)).map(crop => crop.id);
    for (const land of left.values()) {
      const stopped = await plant(land, land.bitmap >= minimum ? [...specials, RICE_ID] : [RICE_ID]);
      if (stopped) return stopped;
    }
  }

  const regular = [...left.values()].flatMap((land) => {
    const plan = plans.get(land.id);
    if (!plan?.enabled) return [];
    if (!reserveTrainingLand?.(land)) return [{ land, plan }];
    left.delete(land.id);
    return [];
  });
  if (regular.length || quickPlots.length) {
    const rejected = new Set<number>();
    const farmUser = demandAccount?.farm?.user as Row | undefined;
    const farmLevel = integer(farmUser?.level ?? farmUser?.ugrade);
    const privileges = farmShopPrivileges(demandAccount?.farm, now);
    const vipExpires = integer(farmUser?.last_t) ?? 0;
    const vipActive = vipExpires > 0 && vipExpires > now;
    const yellowYear = integer(farmUser?.yellowstatus) === 2;
    const plantingPrivilege = (crop: CropInfo) => (!crop.yellowVipSeed || privileges.yellow) && (!crop.farmVipSeed || vipActive);
    const buyableSeed = (crop: CropInfo) => Boolean(crop.shopVisible && farmLevel !== undefined && crop.level !== undefined
      && crop.level <= farmLevel && !locked.has(crop.id) && !seedLocked?.('plant', crop.id) && !rejected.has(crop.id));
    const canBuyForPlanting = (crop: CropInfo) => buyableSeed(crop) && plantingPrivilege(crop);
    const hasSeed = (crop: CropInfo) => (seeds.get(crop.id) ?? 0) > 0 && !locked.has(crop.id);
    const eligible = (crop: CropInfo, land: TimePlantingLand) =>
      !shopCrops.has(crop.id) && !crop.seedLocked && !seedLocked?.('plant', crop.id) && timePickedSeedMinimumBitmap(crop) <= land.bitmap;
    const buyOneAndPlant = async (land: TimePlantingLand, crop: CropInfo): Promise<CgiReply | undefined> => {
      // 0x749ce7 buys one ordinary seed. 0x6f95c7 branches to 0x70b24c for coupon seeds.
      const coupon = (crop.seedCouponPrice ?? 0) > 0;
      const mayBuy = () => active() && !seedLocked?.('plant', crop.id);
      const buy = () => withAutomaticWork(mayBuy, () => coupon
        ? cgi.callNCOnce('NCBuyDQ', { type: 1, tId: crop.id, number: 1 })
        : cgi.callNCOnce('BuySeed', { cId: crop.id, number: 1 }));
      const purchaseUncertain = (reply: CgiReply) => {
        const direction = isRecord(reply.data) ? reply.data.direction : undefined;
        return isRetryableError(reply.data) || /系统繁忙|请稍候重试|请求超时/.test(`${reply.raw} ${reply.message} ${String(direction ?? '')}`);
      };
      let reply = await buy();
      if (timeYardBlocked(reply) || purchaseUncertain(reply) || !active()) return reply;
      const initialError = isRecord(reply.data) ? integer(reply.data.ecode) : undefined;
      const goldFallback = !coupon && initialError !== undefined && initialError < 0;
      const goldFailure = `购买种子【${crop.name}】失败`;
      if (goldFallback) {
        // 0x6f963c submits one seed and 0x6f967b requests funds recovery before 0x749d04 plants.
        if (!mayBuy()) return;
        reply = await buy();
        if (timeYardBlocked(reply) || !active()) return reply;
        reportShortage(land, goldFailure);
        if (purchaseUncertain(reply)) return reply;
        if (!active()) return;
      }
      const raw = isRecord(reply.data) ? reply.data : undefined;
      const code = integer(raw?.code);
      const error = integer(raw?.ecode);
      const confirmed = coupon ? code === 1 : error === 0 || code === 1;
      const refused = (error !== undefined && error < 0 && error !== -10000)
        || ((coupon || error === undefined) && code !== undefined && code !== 1 && code !== -10000);
      if (!confirmed && refused) {
        if (goldFallback) return plant(land, [crop.id], { checkLocalLock: true, allowMissingStock: true });
        rejected.add(crop.id);
        const reason = coupon ? seedCouponPurchaseBlock(reply) : goldFailure;
        if (reason) reportShortage(land, reason);
        return;
      }
      if (!confirmed || !experienceReply(reply)) return reply;
      let amount = coupon ? 1 : integer(raw?.num);
      if (amount === undefined) {
        const reread = await cgi.getUserSeed();
        if (timeYardBlocked(reread)) return reread;
        const refreshed = readFishBag(reread);
        if (!refreshed) return reread;
        amount = refreshed.some((row) => integer(row.type) === 1 && integer(row.cId) === crop.id
          && (positive(row.amount) ?? 0) > 0 && ((integer(row.isLock) ?? 0) & 2) === 0) ? 1 : 0;
      }
      if (amount < 0 || amount > 1) return reply;
      if (amount === 0) {
        if (goldFallback) return plant(land, [crop.id], { checkLocalLock: true, allowMissingStock: true });
        rejected.add(crop.id);
        return;
      }
      seeds.set(crop.id, amount);
      onAction(`时光农地购种 [${crop.name}] ×${amount}`);
      return plant(land, [crop.id], { checkLocalLock: true });
    };
    const atlasPicks = new Map<number, CropInfo>();
    let atlasReady = false;
    if (demandAccount && (quickPlots.length || regular.some(({ plan }) => isTimeAtlasStrategy(plan.primary)))) {
      const reply = await cgi.getAllInfo();
      if (timeYardBlocked(reply)) return reply;
      const body = experienceReply(reply);
      const history = body && seedMixHistory(body);
      if (history) {
        atlasReady = true;
        const atlasCrops = demandAccount.catalog.crops
          .filter((crop) => !shopCrops.has(crop.id) && !crop.seedLocked && !locked.has(crop.id) && !seedLocked?.('plant', crop.id))
          .sort((a, b) => (a.nativeCatalogIndex ?? a.id) - (b.nativeCatalogIndex ?? b.id));
        const occupied = new Set([...ordinaryPlantings, ...growingCropIds(lands, catalog), ...plantedThisRound]);
        for (const { land, plan } of regular) {
          if (!isTimeAtlasStrategy(plan.primary)) continue;
          const chosen = selectTimeAtlasCrop(plan.primary, atlasCrops, history, occupied, hasSeed, canBuyForPlanting);
          if (chosen) {
            atlasPicks.set(land.id, chosen);
            occupied.add(chosen.id);
          }
        }
        // 0x74a3d7 checks mode 8 and j + 1 > 1. 0x6c25b0 also requires a previously harvested crop and a replacement.
        if (quickPlots.length && hasAtlasHarvest(demandAccount.catalog.crops, history)) {
          for (const land of quickPlots) {
            const fits = (crop: CropInfo) => nativeSeedLandBitmap(crop.seedLand ?? 0) <= land.bitmap;
            if (!quickAtlasReplacement(atlasCrops, history, occupied,
              (crop) => fits(crop) && (hasSeed(crop) || canBuyForPlanting(crop)))) continue;
            const dig = await cgi.callNCOnce('NCTimeDig', { landid: land.id });
            if (uncertainWrite(dig)) return dig;
            if (!timeYardReply(dig)) break;
            onAction(`时光农场第 ${land.id} 号地图鉴首季翻地`);
            const fresh = await cgi.getTimeSpace();
            const home = timeYardReply(fresh);
            const snapshot = home?.res ?? home;
            if (!home || !isRecord(snapshot) || !Array.isArray(snapshot.farmlandstatus)) return fresh;
            onHome?.(home);
            return;
          }
        }
      }
    }
    const includeWorkshop = regular.some(({ plan }) => plan.primary === WORKSHOP_FRUIT
      || (PRIMARY_WITH_FALLBACK.has(plan.primary) && plan.fallback === WORKSHOP_FRUIT));
    let needsRead = false;
    let needsIncomplete = true;
    let seasonRead = false;
    let season: FriendSeasonSeeds | undefined;
    const readSeason = async () => {
      seasonRead = true;
      const reply = await readSeasonHome();
      if (timeYardBlocked(reply)) return reply;
      season = readFriendSeasonSeeds(reply) ?? cachedSeason;
    };
    let seasonOrder: number[] = [];
    if (regular.some(({ plan }) => plan.primary === SEASON_SEED)) {
      const stopped = await readSeason();
      if (stopped) return stopped;
      seasonOrder = seasonPlantingOrder(season, seeds.keys(), options);
    }

    // 0x749348–0x7499b7 selects all crops before the second loop touches their seed quantities.
    const selections: Array<{ land: TimePlantingLand; crop?: CropInfo; seasonal: boolean; uncertain: boolean }> = [];
    const growing = new Map<number, number>();
    for (const id of [...ordinaryPlantings, ...growingCropIds(lands, catalog), ...plantedThisRound]) {
      growing.set(id, (growing.get(id) ?? 0) + 1);
    }
    const projected = new Map(growing);
    for (const { land, plan } of regular) {
      if (!active()) return;
      let crop = atlasPicks.get(land.id);
      if (crop && !eligible(crop, land)) crop = undefined;
      const primaryCrop = plan.primary === PICKED_SEED && plan.primarySeedId ? catalog.crop(plan.primarySeedId) : undefined;
      let uncertain = isTimeAtlasStrategy(plan.primary) && !atlasReady;
      const choices: Array<[string, number | undefined]> = [[plan.primary, plan.primarySeedId]];
      // 0x749452 dispatches to 0x748628 only for bag, checked seed and the three atlas modes.
      if (PRIMARY_WITH_FALLBACK.has(plan.primary)) choices.push([plan.fallback, plan.fallbackSeedId]);
      for (const [index, [strategy, picked]] of choices.entries()) {
        if (crop) break;
        const fallback = index > 0;
        if (fallback) needs?.rebuildShortages(); // 0x74876e and 0x748775 rebuild both lists from the cached game state.
        if (strategy === ORDER_FRUIT || strategy === WORKSHOP_FRUIT) {
          if (!demandAccount) { uncertain = true; continue; }
          if (!needsRead) {
            needsRead = true;
            const result = await readTimeFruitNeeds(cgi, demandAccount, projected, includeWorkshop, random, growing,
              (crop) => !crop.seedLocked && !seedLocked?.('plant', crop.id) && (hasSeed(crop) || canBuyForPlanting(crop)));
            if (result.stopped) return result.stopped;
            needs = result.needs;
            needsIncomplete = !needs || !!result.incomplete;
          }
          const carried = fallback && primaryCrop && eligible(primaryCrop, land) && !locked.has(primaryCrop.id) && !needsIncomplete
            ? primaryCrop : undefined;
          crop = needs?.choose(strategy, land.bitmap,
            (crop) => eligible(crop, land) && (hasSeed(crop) || canBuyForPlanting(crop)), farmLevel, fallback, carried);
          if (!crop) uncertain ||= needsIncomplete || farmLevel === undefined;
          continue;
        }
        if (strategy === PICKED_SEED) {
          // 0x748bcc uses the existing crop before consulting the configured fallback seed.
          const choice = (fallback ? primaryCrop : undefined) ?? (picked ? catalog.crop(picked) : undefined);
          if (!choice || !eligible(choice, land) || locked.has(choice.id)) continue;
          if (hasSeed(choice) || canBuyForPlanting(choice) || fallback) crop = choice;
          else uncertain ||= choice.shopVisible === true && farmLevel === undefined;
          continue;
        }
        if (strategy === SEASON_SEED) {
          uncertain ||= !season;
          crop = seasonOrder.map((id) => catalog.crop(id))
            .find((choice) => choice && hasSeed(choice) && eligible(choice, land));
          continue;
        }
        const useCatalogOrder = strategy === '最赚点券' || strategy === '最赚金币' || strategy === '最高经验';
        const ranked: Array<{ crop: CropInfo; score: number; catalogIndex: number }> = [];
        const crops = useCatalogOrder && demandAccount ? demandAccount.catalog.crops : Array.from(seeds.keys()).flatMap((id) => {
          const known = catalog.crop(id);
          return known ? [known] : [];
        });
        for (const candidate of crops) {
          const held = hasSeed(candidate);
          if ((!held && (!useCatalogOrder || !buyableSeed(candidate))) || !eligible(candidate, land)) continue;
          // 0x6fd1f1 sets the annual yellow flag used by the native bag, profit and XP selectors.
          if ((useCatalogOrder || strategy === '背包内最赚钱种子') && yellowYear && candidate.organicSeed) continue;
          // 0x747ecc and 0x748350 use the expiry check at 0x724158 before comparing scores.
          if (useCatalogOrder && demandAccount && !plantingPrivilege(candidate)) continue;
          const score = rankLandSeed(candidate, strategy, land.bitmap, held);
          if (score !== undefined && (score > 0 || (score === 0 && useCatalogOrder))) {
            ranked.push({ crop: candidate, score, catalogIndex: candidate.nativeCatalogIndex ?? candidate.id });
          }
        }
        ranked.sort((a, b) => b.score - a.score || (useCatalogOrder ? b.catalogIndex - a.catalogIndex : 0));
        crop = ranked[0]?.crop;
        if (useCatalogOrder && farmLevel === undefined) uncertain = true;
      }
      if (crop) {
        needs?.notePlant(crop.id);
        projected.set(crop.id, (projected.get(crop.id) ?? 0) + 1);
      }
      selections.push({ land, crop, seasonal: plan.primary === SEASON_SEED, uncertain });
    }

    for (const { land, crop, seasonal, uncertain } of selections) {
      if (!active()) return;
      if (!crop) {
        if (uncertain) continue;
        if (seasonal) setSeasonWaiting(true);
        else reportShortage(land, '种子信息无效');
        continue;
      }
      if (seedLocked?.('plant', crop.id) || rejected.has(crop.id)) continue;
      const held = hasSeed(crop);
      // 0x749ccf tests the chosen crop's shop flag after the plan has been frozen.
      const soldInShop = crop.shopVisible === true;
      if (!seasonRead && (waitingForSeason || (!held && !soldInShop)) && (onSeedShortage || onSeasonWaiting)) {
        const stopped = await readSeason();
        if (stopped) return stopped;
        if (!active()) return;
      }
      if (season?.ids.has(crop.id)) setSeasonWaiting(!held);
      if (held) {
        const stopped = await plant(land, [crop.id], { checkLocalLock: true });
        if (stopped) return stopped;
        continue;
      }
      if (soldInShop) {
        const stopped = await buyOneAndPlant(land, crop);
        if (stopped) return stopped;
      } else if (!waitingForSeason && season) {
        reportShortage(land, `种子【${crop.name}】无法购买`);
      }
    }
  }

  if (options.autoTimeLimitedSeed && active()) {
    for (const land of left.values()) {
      const stopped = await plant(land, [RICE_ID]);
      if (stopped) return stopped;
    }
  }
}

interface TimeFertilizerCycle {
  hasLimitedTimeCrop?: (id: number) => boolean;
  cgi: CgiClient;
  catalog: Pick<GameData, 'crop'>;
  lands: readonly TimePlantingLand[];
  now: number;
  readSeasonHome: () => Promise<CgiReply>;
  readSeedShop: () => Promise<CgiReply>;
  onHome?: (home: Row) => void;
  onAction: (message: string) => void;
}

/** 0x74bf50/0x768e9c processes only first-season, final-stage crops in the current solar-term catalog. */
export async function runDesktopTimeFertilizer({ cgi, catalog, lands, now, readSeasonHome, readSeedShop, hasLimitedTimeCrop, onHome, onAction }: TimeFertilizerCycle): Promise<CgiReply | undefined> {
  const candidates = lands.flatMap((land) => {
    const crop = catalog.crop(land.cropId);
    if (land.cropId <= 0 || land.bitmap >= 4 || land.season !== 0 || !land.plantedAt || land.plantedAt > now
      || !crop?.lastGrowthStage || !isGrowing(land.stage) || !crop.matureSeconds) return [];
    return [{ land, crop, first: crop.matureSeconds, elapsed: now - land.plantedAt,
      special: getsTimeLandBonus(crop) || hasLimitedTimeCrop?.(land.cropId) === true }];
  });
  if (!candidates.length) return;

  const season = await readSeasonHome();
  if (timeYardBlocked(season)) return season;
  const ids = readFriendSeasonSeeds(season)?.ids;
  const seasonal = candidates.filter(({ land }) => ids?.has(land.cropId));
  const shopCrops = new Set([RICE_ID]);
  let shopKnown = false;
  if (seasonal.some(({ land, special }) => land.bitmap === 2 && !special && !shopCrops.has(land.cropId))) {
    const quote = await readSeedShop();
    if (timeYardBlocked(quote)) return quote;
    const products = readDesktopTimeSeedShop(quote);
    shopKnown = products !== undefined;
    for (const product of products ?? []) shopCrops.add(product.id);
  }
  const targets = seasonal.flatMap(({ land, crop, first, elapsed, special }) => {
    if (land.bitmap === 2 && !special && !shopCrops.has(land.cropId) && !shopKnown) return [];
    const specialCrop = special || shopCrops.has(land.cropId);
    const phase = crop.growthStageSeconds?.length
      ? cropPhaseAt(crop.growthStageSeconds, elapsed, land.bitmap === 2 && !specialCrop ? 9 : 10, 10)
      : land.stage;
    const remaining = timeMaturityDuration(first, land.bitmap, specialCrop) - elapsed;
    return phase === crop.lastGrowthStage && remaining >= 0 ? [{ land, remaining }] : [];
  });
  if (!targets.length) return;

  const bagReply = await cgi.getUserSeed();
  if (timeYardBlocked(bagReply)) return bagReply;
  const bag = readFishBag(bagReply);
  if (!bag) return;
  const catalogReply = await cgi.callNC('NCTool', {});
  if (timeYardBlocked(catalogReply)) return catalogReply;
  const tools = readFishBag(catalogReply);
  if (!tools) return;
  const organic = new Map<number, number>();
  for (const tool of tools) {
    const id = positive(tool.tId);
    const effect = positive(tool.effect);
    if (id && effect && typeof tool.tName === 'string' && tool.tName.includes('有机')) organic.set(id, effect);
  }
  const stock = bag.flatMap((item) => {
    const id = positive(item.tId);
    const amount = integer(item.amount);
    const effect = id === undefined ? undefined : organic.get(id);
    return integer(item.type) === 3 && id && amount !== undefined && effect ? [{ id, amount, effect }] : [];
  });
  let attempted = false;
  for (const { land, remaining } of targets) {
    const packs = land.bitmap === 2 ? [[9000, 1]] : [[19800, 1], [9000, 2], [3600, 5]];
    for (const [seconds, count] of packs) {
      if (remaining > seconds) continue;
      const tool = stock.find((item) => item.effect === seconds && item.amount >= count);
      if (!tool) continue;
      for (let i = 0; i < count; i++) {
        const reply = await cgi.timeFertilize(land.id, tool.id);
        const outcome = timeFarmReplyOutcome(reply);
        if (outcome === 'unknown') return reply;
        if (outcome === 'confirmed') onAction(`时光农场第 ${land.id} 号地施肥`);
      }
      // 0x74bedc debits the first matching bag row after dispatching the entire pack.
      const first = stock.find((item) => item.id === tool.id)!;
      first.amount -= count;
      attempted = true;
    }
  }
  if (attempted) {
    const fresh = await cgi.getTimeSpace();
    if (timeYardBlocked(fresh)) return fresh;
    const home = timeYardReply(fresh);
    if (home) onHome?.(home);
  }
}
