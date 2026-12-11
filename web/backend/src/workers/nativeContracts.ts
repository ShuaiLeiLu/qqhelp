import type { FarmOptions as CurrentFarmOptions, RanchOptions } from '../config.js';
import type { CgiClient } from '../qq/cgi.js';
import type { GameData } from '../qq/gamedata.js';
import type { StorageSelectionKey } from './modules/storageSelection.js';
import type { NativeModuleSnapshot as CurrentNativeModuleSnapshot } from './nativeSubsystems.js';
import type { AccountStatus, AccountWorker, LandSnapshot, RanchSnapshot } from './scheduler.js';

export type RunReason = 'scheduled' | 'manual';
export type NativeScope = 'farm' | 'ranch' | 'system';

export interface NativeWorkContext {
  accountId: number;
  uid: string;
  qq: string;
  cgi: CgiClient;
  gamedata: GameData;
  nowSeconds(): number;
  /** Rechecks ownership, authorization and configuration before work continues. */
  active(): boolean;
  log(scope: NativeScope, message: string): void;
  onAuthExpired(message: string): void;
}

export interface NativeWorkResult {
  ok: boolean;
  actions: number;
  summary: string;
  nextWakeAt?: number;
  authExpired?: boolean;
}

export type ClaimState = 'claimed' | 'available' | 'unknown';
export type ClaimRecord = 'claimed' | 'verify';

export interface ActivityClaimEntry {
  state: ClaimRecord;
  expiresAt: number;
  meta?: unknown;
}

export interface ActivityClaimJournal {
  /** A stored entry is usable only while the account clock's nowSeconds() < expiresAt. */
  read(key: string): ActivityClaimEntry | undefined;
  write(key: string, state: ClaimRecord, expiresAt: number, meta?: unknown): void;
  clear(key: string): void;
}

export interface SharedActivityClaims {
  /** Serializes journal reads, verification and claims in memory by (accountId, rewardKey). */
  execute(
    rewardKey: string,
    read: () => Promise<ClaimState>,
    claim: () => Promise<NativeWorkResult>,
  ): Promise<NativeWorkResult>;
}

type CurrentActivityKeys = Extract<keyof CurrentFarmOptions, `activity${string}` | `act${Capitalize<string>}`>;

export interface ActivityOptions extends Pick<CurrentFarmOptions, CurrentActivityKeys> {
  /** Default false. */
  activityEveningEnabled: boolean;
  /** Default 60. */
  activityRetryMinutes: 5 | 60;
  /** Default 'preset'. */
  actPartConvMode: 'preset' | 'selected';
  actPartConvPrizeIds: number[];
  actPartConvMaterialIds: number[];
  /** Default '6,16'. Saved valid account hours take precedence. */
  activityScheduleHours: string;
}

export interface FarmOptions extends CurrentFarmOptions, ActivityOptions {}

export type FarmWorkContext = NativeWorkContext & { options: Readonly<FarmOptions> };
export type RanchWorkContext = NativeWorkContext & { options: Readonly<RanchOptions>; claims: SharedActivityClaims };
export type MagicWorkContext = FarmWorkContext & { claims: SharedActivityClaims };
export type ActivityWorkContext = NativeWorkContext & { options: Readonly<ActivityOptions>; claims: SharedActivityClaims };

export interface Choice {
  id: number;
  name: string;
}

export interface ActivityItemView {
  id: string;
  name: string;
  domain: 'farm' | 'ranch';
  group: 'farm' | 'mine_app' | 'vip_weekly' | 'pasture';
  protocol: string;
  enabled: boolean;
  requiresLottery: boolean;
  requiresExchange: boolean;
  lastRunAt: number;
  status: 'idle' | 'claimed' | 'online' | 'inactive' | 'disabled' | 'error';
  detail: string;
  configActive: boolean | null;
  hasSpecialConfig: boolean;
}

export interface ActivitiesSnapshotView {
  ok: boolean;
  updatedAt: number;
  autoEnable: boolean;
  autoFarmEnable: boolean;
  autoRanchEnable: boolean;
  autoLottery: boolean;
  autoExchange: boolean;
  lastDayOnly: boolean;
  scheduleHours: string;
  lastFarmRunAt: number;
  lastRanchRunAt: number;
  farmTotal: number;
  farmEnabled: number;
  farmClaimed: number;
  ranchTotal: number;
  ranchEnabled: number;
  ranchClaimed: number;
  running: boolean;
  eveningEnabled: boolean;
  retryMinutes: ActivityOptions['activityRetryMinutes'];
  nextRunAt: number | null;
  retryAt: number | null;
  warning: string | null;
  items: ActivityItemView[];
  converters: Array<{ activityId: string; prizes: Choice[]; materials: Choice[] }>;
}

export type ActivityDomain = 'farm' | 'ranch' | 'all';

export interface ActivityRunInput {
  reason: RunReason;
  domain: ActivityDomain;
  activityId?: string;
}

export interface ActivitySuiteResult {
  actions: number;
  summary: string;
  authExpired?: boolean;
  claimedNames: string[];
}

export interface NativeRanchSnapshot extends RanchSnapshot {
  spriteYesterdayRank?: string | null;
  spriteRankReward?: { exp: string; gold: string; popularity: string } | null;
}

export interface NativeAccountStatus extends Omit<AccountStatus, 'ranch'> {
  ranch: NativeRanchSnapshot;
}

export type NativeModuleId = Exclude<CurrentNativeModuleSnapshot['module'], 'activities'>;

export interface NativeModuleSnapshot extends Omit<CurrentNativeModuleSnapshot, 'module' | 'guard'> {
  module: NativeModuleId;
  guard?: Omit<NonNullable<CurrentNativeModuleSnapshot['guard']>, 'pluginLoaded'>;
}

export interface NativeActionResult {
  ok: boolean;
  module: NativeModuleId;
  action: string;
  actions: number;
  message: string;
  authExpired?: boolean;
}

export interface NativeActionResponse {
  result: NativeActionResult;
  snapshot: NativeModuleSnapshot | null;
  status: NativeAccountStatus;
}

export interface ActivitiesRunResponse {
  result: ActivitySuiteResult;
  snapshot: ActivitiesSnapshotView;
  status: NativeAccountStatus;
}

export interface TimeFarmStatus {
  running: boolean;
  panelBusy: boolean;
  now: number;
  lands: LandSnapshot[];
  logs: Array<{ ts: number; text: string }>;
  steal?: { running: boolean; lastRunAt: number; summary: string };
}

export type TimeFarmActionInput = {
  landId?: number;
  acknowledgeStart?: boolean;
} & (
  | { action: 'refresh' | 'harvest' | 'score' | 'steal'; confirmed?: boolean }
  | { action: 'dig' | 'ripen'; confirmed: true }
);

export interface TimeFarmActionResponse {
  result: Omit<NativeWorkResult, 'nextWakeAt'>;
  status: NativeAccountStatus;
}

export type TimeYardData = Awaited<ReturnType<AccountWorker['getTimeYardData']>>;

export interface TimeYardActionInput {
  action: 'taskCommit' | 'taskCancel' | 'exCrop' | 'xtUp' | 'xtDown' | 'freeSilver' |
    'roomMoney' | 'onceDraw' | 'talk' | 'favorGift' | 'xtCollect';
  roomId?: number;
  npcId?: number;
  giftId?: number;
  itemId?: number;
  stallId?: number;
}

export type LandPanelInput = { time?: boolean; land?: number } & (
  { action: 'show'; confirmed?: boolean } | { action: 'dig' | 'ripe'; confirmed: true }
);

export interface LandResult {
  ok: boolean;
  actions: number;
  summary: string;
  authExpired?: boolean;
  wake: number;
  refreshPanel?: boolean;
  rows?: Array<{ land: number; crop: string; level: string; planted: number; stage: string; seconds: number }>;
}

export type FarmHelperPanelInput =
  | { view: 'farm' | 'jieqi' | 'xiaoxian' | 'refreshXiaoxian' | 'vip' | 'garden' | 'refreshShop'; input?: never }
  | { view: 'search'; input?: string }
  | { view: 'exchange'; input: number };

export interface FarmHelperPanelResult {
  ok: boolean;
  summary: string;
  rows?: unknown;
  pending?: boolean;
  blocked?: boolean;
  authExpired?: boolean;
}

export type FarmExtAction =
  | 'run' | 'transport' | 'seed_essence' | 'hive' | 'xiaotan' | 'workshop_ext'
  | 'wish_tree' | 'order_house' | 'land_plant' | 'time_farm' | 'time_yard' | 'jieqi'
  | 'fish' | 'package_scan' | 'package_open' | 'shop_refresh'
  | 'nutrient_claim' | 'immortal_offer' | 'vip_garden' | 'friend_scan';
export type JieqiAction = 'run' | 'daily_seed' | 'score_reward' | 'orders' | 'sun_exchange' | 'skill_up';
export type FarmGroup = 'farm_ext' | 'jieqi';
type Payload = Readonly<Record<string, unknown>>;

export type FarmNativeAction =
  | [module: 'farm_ext', action: Exclude<FarmExtAction, 'package_open'>, payload: Payload]
  | [module: 'farm_ext', action: 'package_open', payload: { itemIds: number[]; confirmed: true }]
  | [module: 'jieqi', action: JieqiAction, payload: Payload];

export type StorageLockInput =
  | { tab?: 'crop' | 'fish' | 'product' | 'made' | 'cub'; itemId: number; lock: boolean }
  | { tab: 'crop' | 'fish' | 'product'; items: StorageSelectionKey[] };
export type StorageLockChange = StorageSelectionKey & { locked: boolean };
export interface StorageLockResponse {
  message: string;
  changes?: StorageLockChange[];
}

export type MagicGroup = 'mp_equip' | 'mp_gem_yanling' | 'mp_plant' | 'mp_arena' | 'mp_battles' |
  'magic_ext' | 'mp_pasture' | 'deepsea' | 'lingbao' | 'family' | 'storage_lock';
export type FamilyAction = 'run' | 'sign_task' | 'tech_up' | 'beast_donate';
export type MagicNativeAction =
  | [module: Exclude<MagicGroup, 'family'>, action: string, payload: Payload]
  | [module: 'family', action: FamilyAction, payload: Payload];

export interface FamilyTechPanel {
  status: 'idle' | 'running' | 'done' | 'error';
  techpoint?: number | string | null;
  coupon: number;
  lastResult: string;
  items: Array<{ id: number; name: string; level: number; maxLevel: number; cost: number | null }>;
}

export type DreamArenaPanelInput =
  | { action: 'loadingTeam' | 'up' | 'down'; teamIndex?: 1 | 2 | 3 | 4 }
  | { action: 'calculationTime'; type: '0' | '1' | '3'; miners: string; gear: string };
export type DreamArenaPanelResponse =
  | { group1: string; group2: string; group3: string }
  | { ok: true }
  | { teamList: Array<Record<string, string | number | null>>; uin: string };

export interface LingbaoPanelResponse {
  revision: number;
  generation: number;
  pending?: boolean;
  counts?: { gold: number; purple: number; blue: number };
}

export type RanchGroup = 'ranch_ext' | 'ranch_family' | 'dreamland' | 'sprite_ext';
export type RanchExtAction = 'run' | 'aqua' | 'friends' | 'atlas_refresh' | 'atlas_exchange' |
  'gold_card_mature' | 'hall_friend_help' | 'bird_friend_help' | 'friend_produce';
export interface AtlasExchangeInput {
  items: Array<{ itemId: number; count?: number }>;
  confirmed: true;
}
export interface GoldCardMatureInput {
  animalId?: number;
  all?: boolean;
  confirmed: true;
}
export type RanchNativeAction =
  | [module: Exclude<RanchGroup, 'ranch_ext'>, action: string, payload: Payload]
  | [module: 'ranch_ext', action: 'run' | 'aqua' | 'friends' | 'atlas_refresh', payload: Payload]
  | [module: 'ranch_ext', action: 'atlas_exchange', payload: AtlasExchangeInput]
  | [module: 'ranch_ext', action: 'gold_card_mature', payload: GoldCardMatureInput]
  | [module: 'ranch_ext', action: 'hall_friend_help' | 'bird_friend_help' | 'friend_produce', payload: { friendUid: string }];

export interface RanchFamilyFields {
  fields: Array<{ key: string; label: string; kind: 'boolean' | 'integer' | 'choice' | 'multi' | 'text'; options?: Choice[] }>;
}

/** Exports of WP-A's farmNative module. */
export interface FarmNativeExports {
  runFarmNativeRound(ctx: FarmWorkContext, reason: RunReason): Promise<NativeWorkResult>;
  readFarmNative(ctx: FarmWorkContext, module: FarmGroup): Promise<NativeModuleSnapshot>;
  actFarmNative(ctx: FarmWorkContext, ...action: FarmNativeAction): Promise<NativeWorkResult>;
  readTimeFarmStatus(ctx: FarmWorkContext): TimeFarmStatus;
  actTimeFarm(ctx: FarmWorkContext, input: TimeFarmActionInput): Promise<NativeWorkResult>;
  readTimeYard(ctx: FarmWorkContext): Promise<TimeYardData>;
  actTimeYard(ctx: FarmWorkContext, input: TimeYardActionInput): Promise<{ ok: boolean; message: string }>;
  actLandPanel(ctx: FarmWorkContext, input: LandPanelInput): Promise<LandResult>;
  actFarmHelperPanel(ctx: FarmWorkContext, input: FarmHelperPanelInput): Promise<FarmHelperPanelResult>;
}

/** Exports of WP-B's magicPoolNative module. */
export interface MagicNativeExports {
  runMagicNativeRound(ctx: MagicWorkContext, reason: RunReason): Promise<NativeWorkResult>;
  readMagicNative(ctx: MagicWorkContext, module: MagicGroup): Promise<NativeModuleSnapshot>;
  actMagicNative(ctx: MagicWorkContext, ...action: MagicNativeAction): Promise<NativeWorkResult>;
  actStorageLock(ctx: MagicWorkContext, input: StorageLockInput): Promise<StorageLockResponse>;
  readFamilyTech(ctx: MagicWorkContext): FamilyTechPanel;
  actDreamArenaPanel(ctx: MagicWorkContext, input: DreamArenaPanelInput): Promise<DreamArenaPanelResponse>;
  readLingbaoPanel(ctx: MagicWorkContext, since?: number, checkOnly?: boolean): Promise<LingbaoPanelResponse>;
}

/** Exports of WP-C's ranchNative module. */
export interface RanchNativeExports {
  runRanchNativeRound(ctx: RanchWorkContext, reason: RunReason): Promise<NativeWorkResult>;
  readRanchNative(ctx: RanchWorkContext, module: RanchGroup): Promise<NativeModuleSnapshot>;
  actRanchNative(ctx: RanchWorkContext, ...action: RanchNativeAction): Promise<NativeWorkResult>;
  ranchFamilyFields(gamedata: GameData): RanchFamilyFields;
}

/** Exports of WP-D's activitiesCenter module. */
export interface ActivitiesCenterExports {
  readActivities(ctx: ActivityWorkContext): ActivitiesSnapshotView;
  runActivities(ctx: ActivityWorkContext, input: ActivityRunInput): Promise<ActivitySuiteResult & { nextWakeAt?: number }>;
  createActivityClaims(ctx: NativeWorkContext, journal: ActivityClaimJournal): SharedActivityClaims;
}
