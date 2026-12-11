import { validLandPlantingRule, type FarmOptions } from '../../config.js';
import { withAutomaticWork, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import type { CropInfo } from '../../qq/gamedata.js';
import { confirmedExperienceWrite, experienceInteger as integer, experienceReply } from '../experience.js';
import { nativeSeedLandBitmap, ordinaryCropMaturesAt, vipMaturesAt } from './farmOutput.js';
import { farmShopPrivileges } from './farmShop.js';
import { isLegacyVipLand, workingVipLands } from './farmVip.js';
import { readFriendSeasonSeeds, seasonPlantingOrder, type FriendSeasonSeeds } from './friendCrops.js';
import type { SeedLockLookup } from './seedBagLocks.js';
import { seedMixHistory } from './seedMix.js';
import { growingCropIds, rankLandSeed } from './timePlanting.js';
import { hasAtlasHarvest, isTimeAtlasStrategy, quickAtlasReplacement, selectTimeAtlasCrop, TIME_ATLAS_FAST } from './timePlantingAtlas.js';
import { readTimeFruitNeeds, type TimeFruitNeeds, type TimePlantingDemandAccount } from './timePlantingNeeds.js';
import { timeYardBlocked } from './timeYard.js';

export interface FarmPlantingPlot {
  slot: number;
  vip: boolean;
  bitmap: number;
  cropId: number;
  stage: number;
  season: number;
}

const PICKED = '列表打钩种子';
const BAG = '背包内最赚钱种子';
const ORDER = '订单缺少果实种子';
const WORKSHOP = '加工坊秘方果实';
const SEASON = '节气种子';

type FarmPlotSlot = Pick<FarmPlantingPlot, 'slot' | 'vip'>;
const farmPlotKey = (plot: FarmPlotSlot) => plot.vip ? `V${plot.slot}` : String(plot.slot);

/** 0x6fb019 reads each plot's saved strategy. Records from before saved inheritance still use the current row order. */
export function resolveFarmPlantingPlots<Plot extends FarmPlotSlot>(plots: readonly Plot[], options: FarmOptions, readSaved = true) {
  const resolved = plots.map((plot) => {
    const rule = options.farmPlotRules?.[farmPlotKey(plot)];
    const primary = rule?.primary ?? (plot.vip ? BAG : options.landPlantStrategy);
    const fallback = rule?.fallback ?? (plot.vip ? ORDER : options.landPlantFallback);
    return { ...plot, inherit: rule?.inheritPrevious ?? (!plot.vip && options.landSameToPre), plan: {
      enabled: rule?.enabled ?? (!plot.vip && options.autoPlantSeed),
      primary, primarySeedId: rule?.primarySeedId,
      fallback, fallbackSeedId: rule?.fallbackSeedId,
    } };
  });
  for (const [index, plot] of resolved.entries()) {
    const previous = resolved[index - 1];
    const saved = readSaved && options.farmPlotRules?.[farmPlotKey(plot)]?.inheritanceSaved;
    if (!saved && plot.inherit && plot.slot !== 1 && previous?.vip === plot.vip) plot.plan = previous.plan;
  }
  return resolved;
}

/** 0x66bc3c–0x66c2c4 copies inherited values in row order before writing the formal per-plot keys. */
export function saveFarmPlotInheritance(plots: readonly FarmPlotSlot[], options: FarmOptions): FarmOptions['farmPlotRules'] {
  if (!plots.length) return options.farmPlotRules;
  const rules = { ...options.farmPlotRules };
  for (const [index, plot] of resolveFarmPlantingPlots(plots, options, false).entries()) {
    const key = farmPlotKey(plot);
    const rule = rules[key];
    const canInherit = plot.slot !== 1 && plots[index - 1]?.vip === plot.vip;
    if (canInherit && plot.inherit) {
      const saved = { ...plot.plan, inheritPrevious: rule?.inheritPrevious, inheritanceSaved: true };
      if (validLandPlantingRule(saved)) rules[key] = saved;
    } else if (rule && (rule.inheritanceSaved || (!canInherit && rule.inheritPrevious))) {
      const { inheritanceSaved, ...own } = rule;
      rules[key] = canInherit ? own : { ...own, inheritPrevious: false };
    }
  }
  return rules;
}

type PlannedPlot = ReturnType<typeof resolveFarmPlantingPlots<FarmPlantingPlot>>[number];
type Row = Record<string, unknown>;
type FarmPlantingOutcome = CgiReply | { stopReason: string } | undefined;
const num = (value: unknown) => integer(value) ?? 0;

export function farmPlantingPlots(ordinary: readonly (Row | undefined)[], vip: readonly (Row | undefined)[], farm: FarmOptions) {
  return resolveFarmPlantingPlots([
    ...ordinary.flatMap((land, index) => land && typeof land === 'object' ? [{
      slot: index + 1, vip: false, bitmap: num(land.bitmap2), cropId: num(land.a), stage: num(land.b), season: num(land.j),
    }] : []),
    ...vip.flatMap((land, index) => land ? [{
      slot: index + 1, vip: true, bitmap: num(land.bitmap), cropId: num(land.cropId), stage: num(land.cropStatus), season: num(land.harvestTimes),
    }] : []),
  ], farm);
}

/** 0x7073f0 scans ordinary plots in reverse, with the last row as its initial result. */
export function farmDailyTrainingPlot(plots: readonly PlannedPlot[]): PlannedPlot | undefined {
  for (let index = plots.length - 1; index >= 0; index--) {
    const plot = plots[index];
    if (!plot.vip && plot.plan.enabled) return plot;
  }
  return plots.at(-1);
}

/** 0x7077dc does the ordinary-work sweep before 0x707b48 checks the fast atlas. */
export function desktopFarmLandWork(home: Row, farm: FarmOptions, now: number, crop: (id: number) => CropInfo | undefined,
  mayUseVip: (slot: number) => boolean, waitingForSeason: boolean, includeOrdinary = true) {
  const separateVipSlots = Array.isArray(home.newland);
  const ordinary = includeOrdinary && Array.isArray(home.farmlandStatus)
    ? (home.farmlandStatus as Row[]).map(land => isLegacyVipLand(land, separateVipSlots) ? undefined : land) : [];
  const vip = workingVipLands(home, now) ?? [];
  const plots = farmPlantingPlots(ordinary, vip, farm);
  const ready: PlannedPlot[] = [];
  let deadline = Infinity;
  let normal = false;
  for (const plot of plots) {
    const land = (plot.vip ? vip : ordinary)[plot.slot - 1];
    if (!land) continue;
    if (plot.vip && !mayUseVip(plot.slot)) continue;
    if (plot.cropId <= 0 || plot.stage === 0) {
      normal ||= plot.plan.enabled && (!waitingForSeason || plot.plan.primary !== SEASON);
      continue;
    }
    if (plot.stage === 7 || (plot.stage === 6 && !farm.noHarvest)) {
      normal = true;
      continue;
    }
    const data = crop(plot.cropId);
    const matureAt = plot.vip ? vipMaturesAt(land, data) : ordinaryCropMaturesAt(land, data);
    if (matureAt !== undefined) {
      const due = matureAt + (farm.noHarvest ? farm.noHarvestMinutes * 60 : 0);
      if (now >= due) normal = true;
      else deadline = Math.min(deadline, due);
    }
    if ((!plot.vip || separateVipSlots) && plot.plan.primary === TIME_ATLAS_FAST && plot.season >= 1) ready.push(plot);
  }
  return { plots, normal, ready, deadline };
}

interface FarmSeedContext {
  cgi: CgiClient;
  demand: TimePlantingDemandAccount;
  now: number;
  farmLevel?: number;
  bag: readonly Row[];
  plots: readonly PlannedPlot[];
  timeCrops: readonly Pick<FarmPlantingPlot, 'cropId' | 'stage' | 'season'>[];
  seedLocked?: SeedLockLookup;
}

interface FarmPlantingContext extends FarmSeedContext {
  empty: readonly PlannedPlot[];
  readSeasonHome: () => Promise<CgiReply>;
  cachedSeason?: FriendSeasonSeeds;
  withPlot: (plot: PlannedPlot, action: () => Promise<FarmPlantingOutcome>) => Promise<FarmPlantingOutcome>;
  plant: (plot: PlannedPlot, crop: CropInfo) => Promise<CgiReply>;
  onPlanted: (plot: PlannedPlot, crop: CropInfo) => void;
  onVipBusy: (slot: number) => void;
  waitingForSeason?: boolean;
  onSeasonWaiting: (waiting: boolean) => void;
  onSeedShortage?: (reason: string) => boolean | void;
}

function strategyUsesFallback(primary: string): boolean {
  return primary === PICKED || primary === BAG || isTimeAtlasStrategy(primary);
}

function stopPlanting(plot: PlannedPlot, detail: string) {
  return { stopReason: `${plot.vip ? 'V' : ''}${plot.slot} 号地播种失败，${detail}` };
}

function prepareFarmSeeds(context: FarmSeedContext) {
  const { demand, now, bag, plots, timeCrops, seedLocked } = context;
  const { catalog, options } = demand;
  const stock = new Map<number, number>();
  const locked = new Set<number>();
  const crops = new Map((catalog.crops ?? []).map((crop) => [crop.id, crop]));
  let stockConfirmed = true;
  for (const seed of bag) {
    if (integer(seed.type) !== 1) continue;
    const id = integer(seed.cId);
    const amount = integer(seed.amount ?? seed.num);
    if (!id || id < 0 || amount === undefined || amount < 0) {
      stockConfirmed = false;
      continue;
    }
    if (((integer(seed.isLock) ?? 0) & 2) !== 0) locked.add(id);
    stock.set(id, (stock.get(id) ?? 0) + amount);
    const entry = catalog.crop(id);
    if (entry && !crops.has(id)) crops.set(id, { ...entry, id, name: entry.name || String(seed.cName ?? `种子#${id}`) });
  }
  const user = demand.farm?.user as Row | undefined;
  const level = integer(user?.level ?? user?.ugrade) ?? context.farmLevel;
  const yellowYear = integer(user?.yellowstatus) === 2;
  const privileges = farmShopPrivileges(demand.farm, now);
  const vipExpires = integer(user?.last_t) ?? 0;
  const memberSeedAllowed = (crop: CropInfo) => (!crop.yellowVipSeed || privileges.yellow)
    && (!crop.farmVipSeed || (vipExpires > 0 && vipExpires > now));
  const canUse = (crop: CropInfo, plot: PlannedPlot) => !seedLocked?.('plant', crop.id)
    && !locked.has(crop.id) && nativeSeedLandBitmap(crop.seedLand ?? 0) <= plot.bitmap;
  const held = (crop: CropInfo) => (stock.get(crop.id) ?? 0) > 0;
  const shopEligible = (crop: CropInfo) => !!crop.shopVisible && level !== undefined && crop.level !== undefined
    && crop.level <= level && memberSeedAllowed(crop);
  const canBuy = (crop: CropInfo) => options.autoBuySeeds && shopEligible(crop);
  const available = (crop: CropInfo) => held(crop) || canBuy(crop);
  const occupied = new Map<number, number>();
  for (const id of growingCropIds([...plots, ...timeCrops], { crop: id => crops.get(id) })) {
    occupied.set(id, (occupied.get(id) ?? 0) + 1);
  }
  const atlasCrops = [...crops.values()].sort((a, b) => (a.nativeCatalogIndex ?? a.id) - (b.nativeCatalogIndex ?? b.id));
  return { stock, stockConfirmed, crops, atlasCrops, canUse, canBuy, shopEligible, memberSeedAllowed, yellowYear, held, available, occupied, level, locked };
}

export async function runDesktopFarmQuickAtlas(context: FarmSeedContext & {
  ready: readonly PlannedPlot[];
  scarify: (plot: PlannedPlot, replacement: CropInfo) => Promise<CgiReply | undefined>;
}): Promise<CgiReply | undefined> {
  const reply = await context.cgi.getAllInfo();
  if (timeYardBlocked(reply)) return reply;
  const history = seedMixHistory(experienceReply(reply));
  // 0x6c25b0 requires a populated book and an unlit replacement meeting this plot's needs.
  if (!history || !hasAtlasHarvest(context.demand.catalog.crops, history)) return;
  const { atlasCrops, occupied, canUse, held, shopEligible } = prepareFarmSeeds(context);
  const allocated = new Set(occupied.keys());
  for (const plot of context.ready) {
    const eligible = (crop: CropInfo) => !crop.seedLocked && canUse(crop, plot);
    const replacement = quickAtlasReplacement(atlasCrops, history, allocated,
      (crop) => eligible(crop) && (held(crop) || shopEligible(crop)));
    if (!replacement) continue;
    const written = await context.scarify(plot, replacement);
    if (written) return written;
  }
}

/** 0x6fb0bb derives one candidate per plot. 0x6fbf4e/0x6fbfc3 consume one seed on VIP land. */
export async function runDesktopFarmPlanting(context: FarmPlantingContext): Promise<FarmPlantingOutcome> {
  const { cgi, demand, empty, seedLocked } = context;
  if (!empty.length) return;
  const { options, catalog } = demand;
  const { stock, stockConfirmed, crops, atlasCrops, canUse, canBuy, memberSeedAllowed, yellowYear, held, available, occupied, level, locked } = prepareFarmSeeds(context);
  const uses = (strategy: string) => empty.some(({ plan }) => plan.primary === strategy
    || strategyUsesFallback(plan.primary) && plan.fallback === strategy);
  let history: ReadonlyMap<number, number | null> | undefined;
  if (empty.some(({ plan }) => isTimeAtlasStrategy(plan.primary))) {
    const reply = await cgi.getAllInfo();
    if (timeYardBlocked(reply)) return reply;
    history = seedMixHistory(experienceReply(reply));
  }
  let needs: TimeFruitNeeds | undefined;
  let needsRead = false;
  let needsConfirmed = false;
  let season: FriendSeasonSeeds | undefined;
  let seasonOrder: number[] = [];
  let seasonRead = false;
  const readSeason = async () => {
    seasonRead = true;
    const reply = await context.readSeasonHome();
    if (timeYardBlocked(reply)) return reply;
    season = readFriendSeasonSeeds(reply) ?? context.cachedSeason;
    seasonOrder = seasonPlantingOrder(season, stock.keys(), options);
  };
  if (uses(SEASON)) {
    const stopped = await readSeason();
    if (stopped) return stopped;
  }
  const allocated = new Set(occupied.keys());

  const choose = (plot: PlannedPlot, strategy: string, picked: number | undefined,
    fallback: boolean, carried?: CropInfo): CropInfo | undefined => {
    const eligible = (crop: CropInfo) => canUse(crop, plot);
    if (strategy === ORDER || strategy === WORKSHOP) return needs?.choose(strategy, plot.bitmap,
      (crop) => !crop.seedLocked && eligible(crop) && available(crop), level, fallback,
      carried && eligible(carried) && needsConfirmed ? carried : undefined);
    if (strategy === PICKED && fallback) {
      // 0x6fada7 checks the existing crop first and reads SeedIDTwo only when the slot is empty.
      const crop = carried ?? crops.get(picked ?? 0);
      return crop && eligible(crop) ? crop : undefined;
    }
    if (strategy === PICKED || strategy === SEASON) {
      const ids = strategy === PICKED ? [picked] : seasonOrder;
      for (const id of ids) {
        const crop = id ? crops.get(id) : undefined;
        if (crop && eligible(crop) && (strategy === SEASON ? held(crop) : available(crop))) return crop;
      }
      return;
    }
    if (isTimeAtlasStrategy(strategy)) {
      const crop = history && selectTimeAtlasCrop(strategy, atlasCrops, history, allocated,
        (entry) => !entry.seedLocked && eligible(entry) && held(entry), (entry) => !entry.seedLocked && eligible(entry) && canBuy(entry));
      return crop || undefined;
    }
    const order = strategy === BAG ? [...stock.keys()].flatMap((id) => crops.get(id) ?? []) : atlasCrops;
    // The bag, profit and experience selectors all reject the current account's seasonal roster (0x74179c).
    const seasonalIds = (season ?? context.cachedSeason)?.ids;
    let best: CropInfo | undefined;
    let bestScore = 0;
    for (const crop of order) {
      if (seasonalIds?.has(crop.id)) continue;
      if (crop.seedLocked || !eligible(crop) || (yellowYear && crop.organicSeed) || !(strategy === BAG ? held(crop) : available(crop))) continue;
      if (strategy !== BAG && !memberSeedAllowed(crop)) continue;
      const score = rankLandSeed(crop, strategy, plot.bitmap, held(crop), false);
      if (score === undefined || score < bestScore || strategy === BAG && score === bestScore) continue;
      best = crop;
      bestScore = score;
    }
    return best;
  };

  // 0x6fafcc–0x6fb641 writes the shared ordinary/VIP plan before 0x6fb692 starts the writes.
  const projected = new Map(occupied);
  const selections: { plot: PlannedPlot; strategies: [string, number | undefined][]; crop?: CropInfo }[] = [];
  for (const plot of empty) {
    const { plan } = plot;
    const primaryCrop = plan.primary === PICKED ? crops.get(plan.primarySeedId ?? 0) : undefined;
    const strategies = [[plan.primary, plan.primarySeedId]] as Array<[string, number | undefined]>;
    if (strategyUsesFallback(plan.primary)) strategies.push([plan.fallback, plan.fallbackSeedId]);
    let selection: ReturnType<typeof choose>;
    for (const [index, [strategy, picked]] of strategies.entries()) {
      const fallback = index > 0;
      if (fallback) needs?.rebuildShortages(); // 0x6fa830 rebuilds both lists before executing the fallback strategy.
      if (!needsRead && (strategy === ORDER || strategy === WORKSHOP)) {
        needsRead = true;
        const result = await readTimeFruitNeeds(cgi, demand, projected, uses(WORKSHOP), Math.random, occupied,
          (crop) => !crop.seedLocked && !locked.has(crop.id) && !seedLocked?.('plant', crop.id) && available(crop));
        if (result.stopped) return result.stopped;
        needs = result.needs;
        needsConfirmed = needs !== undefined && !result.incomplete;
      }
      selection = choose(plot, strategy, picked, fallback, fallback ? primaryCrop : undefined);
      if (selection) break;
    }
    if (selection) {
      allocated.add(selection.id);
      projected.set(selection.id, (projected.get(selection.id) ?? 0) + 1);
      needs?.notePlant(selection.id);
    }
    selections.push({ plot, strategies, crop: selection });
  }

  let waitingForSeason = context.waitingForSeason ?? false;
  const setSeasonWaiting = (waiting: boolean) => {
    waitingForSeason = waiting;
    if (stockConfirmed) context.onSeasonWaiting(waiting);
  };
  const processOutcome = (outcome: FarmPlantingOutcome): FarmPlantingOutcome => {
    if (outcome && 'stopReason' in outcome && context.onSeedShortage?.(outcome.stopReason) === true) return;
    return outcome;
  };
  for (const { plot, strategies, crop } of selections) {
    if (!crop) {
      // 0x6fb93e/0x6fbea4 keep work active while the seasonal planting plan waits for seeds.
      if (plot.plan.primary === SEASON) {
        if (season) setSeasonWaiting(true);
        continue;
      }
      if (!stockConfirmed || !catalog.crops?.length || strategies.some(([strategy]) =>
        (strategy === ORDER || strategy === WORKSHOP) && !needsConfirmed || isTimeAtlasStrategy(strategy) && !history)) continue;
      const pickedCrops = strategies.flatMap(([strategy, picked]) => {
        const crop = strategy === PICKED && picked ? crops.get(picked) : undefined;
        return crop ? [crop] : [];
      });
      const unavailable = pickedCrops.find((crop) => canUse(crop, plot) && !available(crop));
      if (unavailable && !unavailable.shopVisible && !waitingForSeason) {
        if (!seasonRead) {
          const stopped = await readSeason();
          if (stopped) return stopped;
        }
        if (!season) continue;
      }
      if (unavailable && season?.ids.has(unavailable.id)) {
        setSeasonWaiting(true);
      }
      if (unavailable && waitingForSeason) continue;
      if (options.autoBuySeeds && level === undefined && (!unavailable || unavailable.shopVisible)) continue;
      const incompatible = pickedCrops.some((crop) => nativeSeedLandBitmap(crop.seedLand ?? 0) > plot.bitmap);
      const detail = unavailable ? `种子【${unavailable.name}】无法购买`
        : incompatible && !plot.vip ? '设置的种子无法播种在这块颜色土地上' : '种子信息无效';
      const outcome = processOutcome(await context.withPlot(plot, async () => stopPlanting(plot, detail)));
      if (outcome) return outcome;
      continue;
    }
    const stopped = await context.withPlot(plot, async () => {
      if (seedLocked?.('plant', crop.id)) return;
      return withAutomaticWork(() => !seedLocked?.('plant', crop.id), async () => {
        const inStock = held(crop);
        if (!seasonRead && (waitingForSeason || (!inStock && !crop.shopVisible))) {
          const stopped = await readSeason();
          if (stopped) return stopped;
        }
        if (season?.ids.has(crop.id)) setSeasonWaiting(!inStock);
        if (!inStock) {
          if (!canBuy(crop)) {
            if (!stockConfirmed || waitingForSeason || (!crop.shopVisible && !season)
              || (crop.shopVisible && options.autoBuySeeds && level === undefined)) return;
            return stopPlanting(plot, `种子【${crop.name}】无法购买`);
          }
          const purchase = (crop.seedCouponPrice ?? 0) > 0
            ? await cgi.callNCOnce('NCBuyDQ', { type: 1, tId: crop.id, number: 1 })
            : await cgi.callNCOnce('BuySeed', { cId: crop.id, number: 1 });
          const confirmed = confirmedExperienceWrite(purchase);
          if (!confirmed) {
            const transient = /系统繁忙|请稍候重试|请求超时|操作频率过快|操作太频繁|访问过于频繁|请求过于频繁/.test(purchase.raw + purchase.message);
            return !timeYardBlocked(purchase) && !transient && explicitRejection(purchase)
              ? stopPlanting(plot, `购买种子【${crop.name}】失败`) : purchase;
          }
          stock.set(crop.id, 1);
        }
        const reply = await context.plant(plot, crop);
        if (plot.vip && (reply.raw.includes('系统繁忙') || String((reply.data as Row | undefined)?.direction).includes('系统繁忙'))) {
          context.onVipBusy(plot.slot);
          return timeYardBlocked(reply) ? reply : undefined;
        }
        if (timeYardBlocked(reply)) return reply;
        const fields = confirmedExperienceWrite(reply);
        if (!fields) return explicitRejection(reply) ? undefined : reply;
        stock.set(crop.id, (stock.get(crop.id) ?? 1) - 1);
        context.onPlanted(plot, crop);
      });
    });
    const outcome = processOutcome(stopped);
    if (outcome) return outcome;
  }
}

function explicitRejection(reply: CgiReply): boolean {
  const body = reply.data as Row | null;
  const error = integer(body?.ecode ?? body?.errorCode);
  if (error !== undefined) return error !== 0 && error !== -10000;
  const code = integer(body?.code);
  return code !== undefined && code !== 1 && code !== -10000;
}
