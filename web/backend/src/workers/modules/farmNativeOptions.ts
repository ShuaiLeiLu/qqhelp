import type { FarmOptions } from '../nativeContracts.js';

export interface FarmFunctionRules {
  transport?: {
    intervalMinutes?: number;
    orderKinds?: number[];
    currencies?: number[];
    fixedLimit?: number;
    refreshOnStock?: boolean;
    refreshOnMaterials?: boolean;
    freeCooldownLast?: boolean;
  };
  essence?: { intervalMinutes?: number };
  hive?: { intervalMinutes?: number; logEvolutionRewards?: boolean };
  stall?: { intervalMinutes?: number };
  workshop?: { intervalMinutes?: number; unlockRecipes?: boolean; claimPresents?: boolean };
  wish?: { intervalMinutes?: number; friendQqs?: string[] };
  orderHouse?: { intervalMinutes?: number; orderIds?: number[] };
  fish?: { feed?: boolean; pair?: boolean; compositeMussel?: boolean; stockIds?: number[] };
  package?: { intervalMinutes?: number };
  shop?: { buyFishingRewards?: boolean };
}

export interface LandStrategy {
  refuseHarvestIds: number[];
  refuseDigIds: number[];
  gloveWeekdays: number[];
  secondSeasonWeekdays: number[];
}

export interface TimeFarmStrategy {
  seedPlans: Record<string, number[]>;
  fallbackSeedId: number;
  ripenToolId: number;
  fertilizeIntervalMinutes: number;
  fertilizerBySeasonStage: number[][];
  fertilizeSeedIds: number[];
}

export interface JieqiScorePlan {
  weekTargets: number[];
  taskLimit: number;
  threshold: number;
  allowSpecial: boolean;
  allowExceed: boolean;
  rewardHour: number | null;
  exchangeHour: number | null;
  skillIds: number[];
  skillTargetLevel: number;
}

export interface JieqiScorePlans {
  active: 'A' | 'B' | 'C';
  A: JieqiScorePlan;
  B: JieqiScorePlan;
  C: JieqiScorePlan;
}

export interface VipGardenStrategy {
  plots: number[];
  legacyPlots: number[];
  useLandTool: boolean;
  landToolId: number;
  useSpeedTool: boolean;
  useLeafTool: boolean;
  useCooldownTool: boolean;
  maxVines: number;
  minDaysForTool: number;
  maxGrowthForTool: number;
}

/**
 * Local compatibility view for frozen Phase 0/B1 WP-A strategy fields that WP-E
 * will merge into config.ts during serial integration.
 */
export type ExtendedFarmOptions = Readonly<FarmOptions> & {
  farmFunctionRules?: FarmFunctionRules;
  landStrategy?: Partial<LandStrategy>;
  timeFarmStrategy?: Partial<TimeFarmStrategy>;
  jieqiScorePlans?: Partial<JieqiScorePlans>;
  vipGardenStrategy?: Partial<VipGardenStrategy>;
  friendFarmScanIntervalMinutes?: number;
  xiaoxianContribution?: string[];
  yardGiftMode?: string;
  yardClaimFavor?: boolean;
};

const DEFAULT_SCORE_PLAN: JieqiScorePlan = {
  weekTargets: [1000, 2500, 5000, 8000],
  taskLimit: 50,
  threshold: 0,
  allowSpecial: true,
  allowExceed: false,
  rewardHour: 18,
  exchangeHour: 20,
  skillIds: [],
  skillTargetLevel: 30,
};

function numList(value: unknown): number[] {
  if (Array.isArray(value)) {
    return value.map(Number).filter((n) => Number.isInteger(n) && n >= 0);
  }
  if (typeof value === 'string') {
    return value
      .split(/[\s,，;；/|]+/)
      .map((s) => Number(s.trim()))
      .filter((n) => Number.isInteger(n) && n >= 0);
  }
  return [];
}

function strList(value: unknown): string[] {
  if (Array.isArray(value)) return value.map((v) => String(v).trim()).filter(Boolean);
  if (typeof value === 'string') {
    return value
      .split(/[\s,，;；/|]+/)
      .map((s) => s.trim())
      .filter(Boolean);
  }
  return [];
}

function record(value: unknown): Record<string, unknown> {
  return value && typeof value === 'object' && !Array.isArray(value) ? (value as Record<string, unknown>) : {};
}

export function readFarmFunctionRules(options: Readonly<FarmOptions>): FarmFunctionRules {
  const ext = options as ExtendedFarmOptions;
  return ext.farmFunctionRules ?? {};
}

export function readLandStrategy(options: Readonly<FarmOptions>): LandStrategy {
  const ext = options as ExtendedFarmOptions;
  const raw = ext.landStrategy ?? {};
  const legacy = options as unknown as Record<string, unknown>;
  const refuseHarvestIds = numList(raw.refuseHarvestIds ?? legacy.refuseHarvestIds);
  const refuseDigIds = numList(raw.refuseDigIds ?? legacy.refuseDigIds);
  const gloveWeekdays = numList(raw.gloveWeekdays).filter((d) => d >= 0 && d <= 6);
  const secondSeasonWeekdays = numList(raw.secondSeasonWeekdays).filter((d) => d >= 0 && d <= 6);
  return { refuseHarvestIds, refuseDigIds, gloveWeekdays, secondSeasonWeekdays };
}

export function readTimeFarmStrategy(options: Readonly<FarmOptions>): TimeFarmStrategy {
  const ext = options as ExtendedFarmOptions;
  const raw = ext.timeFarmStrategy ?? {};
  const seedPlans: Record<string, number[]> = {};
  for (const [k, v] of Object.entries(record(raw.seedPlans))) {
    const ids = numList(v);
    if (ids.length > 0) seedPlans[k] = ids;
  }
  const matrix = Array.isArray(raw.fertilizerBySeasonStage)
    ? raw.fertilizerBySeasonStage.slice(0, 2).map((row) => numList(row).slice(0, 5))
    : [];
  const ripenToolId = Number.isInteger(raw.ripenToolId) && (raw.ripenToolId ?? 0) > 0
    ? raw.ripenToolId!
    : Number(options.timeFertilizeToolId) || 7;
  const fallbackSeedId = Number.isInteger(raw.fallbackSeedId) && (raw.fallbackSeedId ?? 0) > 0
    ? raw.fallbackSeedId!
    : 6085;
  const fertilizeIntervalMinutes = Number.isFinite(raw.fertilizeIntervalMinutes) && (raw.fertilizeIntervalMinutes ?? 0) > 0
    ? Math.max(1, Math.floor(raw.fertilizeIntervalMinutes!))
    : 30;
  return {
    seedPlans,
    fallbackSeedId,
    ripenToolId,
    fertilizeIntervalMinutes,
    fertilizerBySeasonStage: matrix,
    fertilizeSeedIds: numList(raw.fertilizeSeedIds),
  };
}

function normalizeScorePlan(raw: Partial<JieqiScorePlan> | undefined, options: Readonly<FarmOptions>): JieqiScorePlan {
  const weekTargets = numList(raw?.weekTargets);
  const legacyMax = Number((options as unknown as Record<string, unknown>).hbWeekMaxScore ?? options.hbWeekScoreLimit ?? 0);
  return {
    weekTargets: weekTargets.length > 0 ? weekTargets : [...DEFAULT_SCORE_PLAN.weekTargets],
    taskLimit: Number.isInteger(raw?.taskLimit) && (raw?.taskLimit ?? 0) > 0
      ? raw!.taskLimit!
      : legacyMax > 0 ? Math.min(200, Math.floor(legacyMax / 20)) : DEFAULT_SCORE_PLAN.taskLimit,
    threshold: Number.isFinite(raw?.threshold) && (raw?.threshold ?? 0) >= 0 ? raw!.threshold! : 0,
    allowSpecial: raw?.allowSpecial ?? true,
    allowExceed: raw?.allowExceed ?? false,
    rewardHour: raw?.rewardHour === null ? null : Number.isInteger(raw?.rewardHour) ? raw!.rewardHour! : DEFAULT_SCORE_PLAN.rewardHour,
    exchangeHour: raw?.exchangeHour === null ? null : Number.isInteger(raw?.exchangeHour) ? raw!.exchangeHour! : DEFAULT_SCORE_PLAN.exchangeHour,
    skillIds: numList(raw?.skillIds).filter((id) => id >= 1 && id <= 24),
    skillTargetLevel: Number.isInteger(raw?.skillTargetLevel) && (raw?.skillTargetLevel ?? 0) > 0
      ? raw!.skillTargetLevel!
      : DEFAULT_SCORE_PLAN.skillTargetLevel,
  };
}

export function readJieqiScorePlans(options: Readonly<FarmOptions>): JieqiScorePlans {
  const ext = options as ExtendedFarmOptions;
  const raw = ext.jieqiScorePlans ?? {};
  const active = raw.active === 'B' || raw.active === 'C' ? raw.active : 'A';
  return {
    active,
    A: normalizeScorePlan(raw.A, options),
    B: normalizeScorePlan(raw.B, options),
    C: normalizeScorePlan(raw.C, options),
  };
}

export function readVipGardenStrategy(options: Readonly<FarmOptions>): VipGardenStrategy {
  const ext = options as ExtendedFarmOptions;
  const raw = ext.vipGardenStrategy ?? {};
  const legacy = options as unknown as Record<string, unknown>;
  return {
    plots: numList(raw.plots ?? legacy.vipGardenPlots),
    legacyPlots: numList(raw.legacyPlots ?? legacy.vipGardenLegacyPlots),
    useLandTool: Boolean(raw.useLandTool ?? legacy.vipGardenUseLandTool),
    landToolId: Number(raw.landToolId ?? legacy.vipGardenLandToolId) || -2,
    useSpeedTool: Boolean(raw.useSpeedTool ?? legacy.vipGardenUseSpeedTool),
    useLeafTool: Boolean(raw.useLeafTool ?? legacy.vipGardenUseLeafTool),
    useCooldownTool: Boolean(raw.useCooldownTool ?? legacy.vipGardenUseCooldownTool),
    maxVines: Math.max(0, Number(raw.maxVines ?? legacy.vipGardenMaxVines) || 0),
    minDaysForTool: Math.max(0, Number(raw.minDaysForTool ?? legacy.vipGardenMinDaysForTool) || 0),
    maxGrowthForTool: Math.max(0, Number(raw.maxGrowthForTool ?? legacy.vipGardenMaxGrowthForTool) || 0),
  };
}

export function readYardGiftMode(options: Readonly<FarmOptions>): string {
  const ext = options as ExtendedFarmOptions;
  const legacy = options as unknown as Record<string, unknown>;
  const modern = typeof ext.yardGiftMode === 'string' && ext.yardGiftMode.trim() ? ext.yardGiftMode.trim() : '';
  if (modern) return modern;
  const alias = typeof legacy.yardPluginGiftMode === 'string' ? legacy.yardPluginGiftMode.trim() : '';
  return alias || 'none';
}

export function readYardClaimFavor(options: Readonly<FarmOptions>): boolean {
  const ext = options as ExtendedFarmOptions;
  const legacy = options as unknown as Record<string, unknown>;
  if (typeof ext.yardClaimFavor === 'boolean') return ext.yardClaimFavor;
  return Boolean(legacy.yardPluginClaimFavor);
}

export function readXiaoxianContribution(options: Readonly<FarmOptions>): string[] {
  const ext = options as ExtendedFarmOptions;
  return strList(ext.xiaoxianContribution);
}

export function readFriendScanIntervalMinutes(options: Readonly<FarmOptions>): number {
  const ext = options as ExtendedFarmOptions;
  const v = Number(ext.friendFarmScanIntervalMinutes);
  return Number.isFinite(v) && v > 0 ? Math.floor(v) : 30;
}

export function parseIntIdList(raw: unknown): number[] {
  return numList(raw).filter((n) => n > 0);
}
