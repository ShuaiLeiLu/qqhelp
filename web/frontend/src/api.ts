export interface LoginOptions {
  loginFarm: boolean;
  loginRanch: boolean;
  autoWorkAfterLogin: boolean;
}

export interface Account {
  id: number;
  qq: string;
  uid?: string;
  nickname: string;
  avatar?: string;
  remember: number;
  hasAuth?: boolean;
  authExpired?: boolean;
  authMode?: 'oauth' | 'legacy' | 'none';
  state: string;
  stateText: string;
  loggedIn: boolean;
  loginOptions?: LoginOptions;
}
export interface Land {
  landId: number;
  timeStage?: number;
  timePanelCrop?: string;
  stageTime?: { at: number; elapsed: boolean };
  vipSlot?: number;
  seedName: string;
  state: string;
  ripeIn: number | null;
  level?: number;
  season?: string;
  bitmap?: number;
  bitmap2?: number;
  landTier?: number;
  landLabel?: string;
  landColor?: string;
}

interface McBagReply {
  cubs: Array<{ id: number; name: string; house: string; houseLabel?: string; level: number; num: number; price: number; desc: string;
    raiseLocked: boolean; saleLocked: boolean; stars?: number; bookLit: boolean | null }>;
  tools: Array<{ id: number; name: string; num: number; desc: string }>;
  error?: string;
}

export interface StorageItem {
  occurrence?: number;
  id: number;
  ranchRow?: string;
  name: string;
  num: number;
  price: number;
  level?: number;
  state: string;
  buyway?: 1;
  order?: boolean;
  work?: boolean;
  pasture?: boolean;
  depth?: string;
  area?: string;
  desc?: string;
}

export interface SmallHandRow {
  uid: string;
  qq: string;
  nick: string;
  fields: Array<
    | { label: string; kind: 'flag'; value: boolean }
    | { label: string; kind: 'time' | 'countdown'; value: number }
  >;
}

export interface FriendChatProfile {
  qq: string;
  nick: string;
  farmLevel?: number | string;
  ranchLevel?: number | string;
  money?: number | string;
}

export interface FriendChatSnapshot {
  profile?: FriendChatProfile;
  rows: FriendChatProfile[];
  notice: string;
  connection: 'offline' | 'connecting' | 'online';
  receiving: boolean;
  automatic: boolean;
  nextSendAt: number;
}

export type FriendChatAction = 'open' | 'hide' | 'receive' | 'automatic' | 'send' | 'clear';

export type FriendWhiteListId = number | string;
export interface FriendsLists { white: FriendWhiteListId[]; bless: (number | string)[]; gift: number[] }

export interface SeedMixRow {
  id: number;
  name: string;
  level: number;
  quantity: number | null;
  sourceName: string | null;
  series: string | null;
  bookStars: number | null;
}

export interface SeedMixPurchase {
  id: number;
  name: string;
  count: number;
  currency: 'coins' | 'coupons';
  unitPrice: number;
}

export interface FarmShopStockRow {
  id: number;
  name: string;
  level: number;
  price: number;
  currency: 'coins' | 'coupons';
  score: number;
}

export interface FarmShopSeedRow extends FarmShopStockRow {
  ordinal: number;
  land: number;
  seasons: number;
  order: boolean;
  work: boolean;
  pastureFood: boolean;
  series: string | null;
  bookStars: number | null;
  bookLabel: string;
}

export interface FarmShopFishRow extends FarmShopStockRow {
  ordinal: number;
  poolLevel: number;
  capacity: number;
  moneyPerHour: number | null;
  expPerHour: number | null;
  unlock?: { coins: number; crystals: string };
  replacement?: { id: number; name: string; price: number; unlock?: { coins: number; crystals: string } };
}

export interface FarmShopDecorRow {
  occurrence: number;
  id: number;
  name: string;
  price: number;
  experience: number;
  score: number;
  pricePerExperience: number;
  validTime: number;
  active: boolean | null;
}

export interface RanchShopAnimalRow {
  id: number;
  name: string;
  house: 'wo' | 'pe';
  level: number;
  yellow: boolean;
  price: number;
  sellPrice: number | null;
  moneyPerHour: number | null;
  expPerHour: number | null;
  series: string | null;
  bookStars: number | null;
  bookLabel: string;
}

export interface RanchShopDecorRow {
  id: number;
  occurrence: number;
  name: string;
  price: number;
  experience: number | null;
  pricePerExperience: number | null;
  validTime: number;
  active: boolean | null;
}

export type WorkDomain = 'farm' | 'ranch';

interface FriendPastureView {
  userName: string;
  level: number;
  grass: number;
  hunter: string;
  mosquito: number;
  poop: number;
  animals: Array<{ serial: number; cId: number; name: string; house: string; stage: number; state: string }>;
}

export interface FriendListTiming {
  at: number | null;
  whenDue: string;
  suffix?: string;
}

export interface Status {
  accountId: number; qq: string; nickname: string;
  state: string; stateText: string; loggedIn: boolean; authExpired?: boolean; authMode?: string; authorizationRevision?: number; serverTime: number;
  lastAction: string; opCount: number; onlineSince: number | null;
  workDomains?: Record<WorkDomain, { state: string; nextChangeAt: number | null; reason?: string }>;
  restSmallHands?: Partial<Record<WorkDomain, { revision: number; message: string; rows: SmallHandRow[] }>>;
  farm: {
    friendTimings?: Record<string, FriendListTiming>;
    lands: Land[];
    timeLands?: Land[];
    operationCount?: number;
    frequencyWarning?: { id: number; operations: number };
    plantingStopReason?: string;
    fish?: {
      level: number;
      opened?: boolean;
      registered?: boolean;
      pearl: number;
      musselLevel: number;
      musselState: string;
      list: Array<{ slot: number; fid: number; name: string; stage: string; ripeIn: number | null }>;
    };
    hive?: {
      level: number;
      honey: number;
      fwj: number;
      freeCD: number;
      payCD?: number;
      status: string;
      feedPaused?: boolean;
      bees: Array<{ id: number; lv: number; evolution?: number }>;
    };
    wish?: { level: number; grow: number; costStar: number };
    work?: { level: number; cdTool: number; freeCd: number; recipeCount: number; remainingTimes?: number; locked?: boolean };
    orders?: Array<{ idx: number; level: number; status: string; needs: string; reward: string;
      readyAt?: number; refreshAt?: number; signature?: string; goodsReady?: boolean }>;
    transportCards?: { free: number; paid: number };
    essence?: {
      num: number;
      serverTime?: number;
      couponBalance?: number;
      boxes: Array<{ box: number; cid: number; name: string; state: string; readyAt?: number }>;
      compose: Array<{ cid: number; name: string; price: number; unknownCrop?: boolean; bookLabel?: string; bookStars?: number | null; bookLit?: boolean }>;
    };
    xiaotan?: {
      level: number;
      npcLevel: number;
      exp?: number;
      expTarget?: number;
      shelves: Array<{
        idx: number; name: string; num: number; price: number; status: string;
        itemId?: number; level?: number; quality?: number; showReadyAt?: number; adReadyAt?: number; adUntil?: number;
      }>;
    };
    magicPool?: {
      altarLevel: number;
      towerLayer: number;
      maxTowerLayer: number;
      arena?: { crystals?: number; challenges?: number; refreshes?: number };
      lands: Array<{ landId: number; level: number; cropName: string; state: string }>;
      heroes?: Array<{
        index: number;
        heroId: number;
        name: string;
        level: number;
        attack: number;
        attackCanAdd: number;
        defend: number;
        defendCanAdd: number;
        physical: number;
        leftPhysical: number;
        physicalCanAdd: number;
      }>;
    };
    deepSea?: {
      level: number;
      viewRevision?: number;
      exp?: number;
      expTarget?: number;
      coin: number;
      oil: number;
      unlockArea?: number;
      submarines: Array<{
        slot?: number; index: number; level: number; high: number; explorationBonus?: number; area?: number;
        durability?: number; armament?: number; evasion?: number; luck?: number; status: string; readyAt?: number;
      }>;
      orders: Array<{ idx: number; coin: number; exp: number; status: string; needs?: string; readyAt?: number; affordable?: boolean }>;
    };
    todayExp: number; todayMoney: number; todayCoupon: number; level: number; userName: string; dogFood: number; dog: string;
    todayExact?: Partial<Record<'todayExp' | 'todayMoney' | 'todayCoupon', string>>;
    today?: { harvestExp: number; helpExp: number; harvestMoney: number; otherMoney: number; harvestCoupon: number; otherCoupon: number; exact?: Partial<Record<'harvestExp' | 'helpExp' | 'harvestMoney' | 'otherMoney' | 'harvestCoupon' | 'otherCoupon', string>> };
    wallet?: { exp?: number; money?: number; moneyExact?: string; coupon?: number; couponExact?: string };
  };
  ranch: {
    animals: Array<{ sId: number; cId?: number; missingSpecies?: boolean; buyTime?: number | string; name: string; house: string; goldDiamond?: boolean; level: number; produceCount?: number; state: string; production?: string; timing?: FriendListTiming; stageDay?: number; nextStageLabel?: string; listHouse?: 'wo' | 'pe' }>;
    animalRosterRevision?: number;
    animalMenuBusy?: boolean;
    trainingBusy?: boolean;
    research?: Array<{ slot: string; house: 'wo' | 'pe'; animalName: string; level: number | null; readyAt?: number; readyDay?: number; state: string }>;
    researchRevision?: number;
    serverTime?: number;
    highAnimals?: Array<{ aid: number; index: number; name: string; stars: number; levelText?: string; feed?: string; feedStock?: number; readyAt?: number; readyDay?: number; status: string }>;
    highAnimalsRevision?: number;
    birds?: Array<{ id: number; slot: number; name: string; lv: number; rank: number; status: string; readyAt?: number; readyDay?: number;
      reward?: string; assisted: boolean; upgrade?: { pieces: number; feathers: number; gold: number; affordable: boolean } }>;
    birdRosterRevision?: number;
    birdTree?: { registered: boolean; level?: number; pieces?: number; power?: number; feathers?: number; emptySlots?: number[] };
    goldDiamond?: number;
    goldDiamondExact?: string;
    sprites?: Array<{ id: number; optId?: number; name: string; lv: number; star: number; mood: number; close: number; playTime: number; stats?: string; specialty?: string }>;
    spriteRank?: number;
    spriteYesterdayRank?: string | null;
    spriteRankReward?: { exp: string; gold: string; popularity: string } | null;
    spritePotions?: { small: number; medium: number; large: number };
    friends: Array<{ qq?: number; exactQq?: string; uid?: string; position?: number; nick: string; level: number; rushIn: number | null;
      inWhiteList?: boolean; timing?: FriendListTiming & { stageDay?: number; baseStageLabel?: string | null } }>;
    friendRosterRevision?: number;
    grass: number; money: number; moneyExact?: string; level: number; userName: string;
    today?: { harvestExp: number; helpExp: number; harvestMoney: number; otherMoney: number; exact?: Partial<Record<'harvestExp' | 'helpExp' | 'harvestMoney' | 'otherMoney', string>> };
    operationCount?: number;
    frequencyWarning?: { id: number; operations: number };
    purchaseStopWarning?: { id: number; message: string };
    experience?: { current: number; target: number; revision: number };
    wage: number; hunter: string; progress: string;
  };
}
export interface LogLine { id: number; accountId: number; channel: string; ts: string; text: string; }
export interface DesktopLogPage {
  file: string;
  version: string;
  rows: string[];
  richRows?: Array<Array<{ text: string; color?: string; bold?: boolean; italic?: boolean; underline?: boolean }>>;
  previousOffset: number | null;
  nextOffset: number | null;
}
export interface AccountEvent {
  type: 'auth_expires' | 'auth_success' | 'state_change' | 'ranch_experience';
  accountId: number;
  qq: string;
  nickname?: string;
  isNew?: boolean;
  reason?: string;
  state?: string;
  stateText?: string;
  loggedIn?: boolean;
  ranchExperience?: { level: number; current: number; target: number; revision: number };
}
export interface Options {
  farm: Record<string, unknown>;
  ranch: Record<string, unknown>;
  global: Record<string, unknown>;
}

export interface QrStartRes {
  ok: boolean;
  sessionId: string;
  token: string;
  qrImage: string;
  expiresAt: number;
  message: string;
}

export interface QrPollRes {
  qrCodeState: -1 | 0 | 1;
  state: 'waiting' | 'scanned' | 'expired' | 'success' | 'error';
  account: Account | null;
  login: { ok: boolean; message: string };
}

export type WebUserRole = 'admin' | 'user';

export interface PublicWebUser {
  id: number;
  username: string;
  role: WebUserRole;
  disabled: boolean;
  createdAt: number;
  lastLoginAt: number | null;
}

export interface AuthStatusRes {
  ok: boolean;
  initialized: boolean;
  setupRequired: boolean;
  allowRegistration: boolean;
  setupTokenRequired: boolean;
  user: PublicWebUser | null;
  expiresAt: number | null;
}

export interface AuthSessionRes {
  ok: boolean;
  user: PublicWebUser;
  expiresAt: number;
  allowRegistration?: boolean;
}

export interface AdminUserRow extends PublicWebUser {
  accountCount: number;
}

export interface AdminUsersRes {
  ok: boolean;
  users: AdminUserRow[];
  nextAfter: number | null;
  allowRegistration: boolean;
}

export class ApiError extends Error {
  readonly status: number;
  readonly code?: string;
  readonly retryAfterSec?: number;

  constructor(message: string, status: number, code?: string, retryAfterSec?: number) {
    super(message);
    this.name = 'ApiError';
    this.status = status;
    this.code = code;
    this.retryAfterSec = retryAfterSec;
  }
}

type UnauthorizedListener = (detail: { url: string; message?: string }) => void;
let unauthorizedListener: UnauthorizedListener | null = null;
let unauthorizedNotified = false;

export function setUnauthorizedHandler(fn: UnauthorizedListener | null): void {
  unauthorizedListener = fn;
}

export function resetUnauthorizedGuard(): void {
  unauthorizedNotified = false;
}

function notifyUnauthorized(url: string, message?: string): void {
  if (unauthorizedNotified) return;
  unauthorizedNotified = true;
  unauthorizedListener?.({ url, message });
}

interface RequestOptions {
  suppressUnauthorized?: boolean;
}

function extractApiError(url: string, status: number, data: unknown): ApiError {
  const obj = data && typeof data === 'object' ? (data as Record<string, unknown>) : null;
  const text = (typeof obj?.error === 'string' && obj.error)
    || (typeof obj?.message === 'string' && obj.message)
    || `${url} -> ${status}`;
  const code = typeof obj?.code === 'string' ? obj.code : undefined;
  const retryAfterSec = typeof obj?.retryAfterSec === 'number' ? obj.retryAfterSec : undefined;
  return new ApiError(text, status, code, retryAfterSec);
}

async function jget<T>(url: string, signal?: AbortSignal, opts?: RequestOptions): Promise<T> {
  const r = await fetch(url, { credentials: 'same-origin', signal });
  if (!r.ok) {
    const data = await r.json().catch(() => null);
    const err = extractApiError(url, r.status, data);
    if (r.status === 401 && !opts?.suppressUnauthorized) {
      notifyUnauthorized(url, err.message);
    }
    throw err;
  }
  return r.json() as Promise<T>;
}

async function jsend<T>(url: string, method: string, body?: unknown, opts?: RequestOptions): Promise<T> {
  const isGet = method.toUpperCase() === 'GET';
  const r = await fetch(url, {
    method,
    credentials: 'same-origin',
    headers: isGet ? undefined : { 'Content-Type': 'application/json' },
    body: isGet ? undefined : JSON.stringify(body ?? {}),
  });
  const data = await r.json().catch(() => null);
  if (!r.ok) {
    const err = extractApiError(url, r.status, data);
    if (r.status === 401 && !opts?.suppressUnauthorized) {
      notifyUnauthorized(url, err.message);
    }
    throw err;
  }
  return data as T;
}

export type NativeModuleId =
  | 'mine'
  | 'mine_dream'
  | 'mine_furnace'
  | 'mine_coop_shop'
  | 'magic_ext'
  | 'mp_plant'
  | 'mp_equip'
  | 'mp_gem_yanling'
  | 'mp_arena'
  | 'mp_pasture'
  | 'mp_battles'
  | 'deepsea'
  | 'lingbao'
  | 'family'
  | 'storage_lock'
  | 'jieqi'
  | 'farm_ext'
  | 'ranch_family'
  | 'ranch_ext'
  | 'dreamland'
  | 'sprite_ext';

export interface NativeMetric {
  label: string;
  value: string;
  tone?: 'green' | 'orange' | 'accent';
}

export interface NativeRow {
  installLabel?: string;
  shipName?: string;
  voyage?: { index: number | string; level: string; status: string; remaining: string; info: string; skills: string };
  id: string;
  name: string;
  col1: string;
  col2: string;
  status: string;
  action?: { label: string; actionId: string; disabled?: boolean; payload?: Record<string, unknown> };
  secondaryAction?: NativeRow['action'];
}

export interface GuardEquipItem {
  equipIndex: number; name: string; heroIndex: number; type: number; typeName: string;
  quality: number; qualityName: string; lv: number; star: number; maxStar: number; juling: number; gems: number[];
}

export interface GemPanelData {
  synthCost?: number;
  types: { type: string; target: number; running: boolean; levels: { id: number; lv: number; count: number | string }[] }[];
  equipGems: Record<string, number>;
  status: 'idle' | 'running' | 'done' | 'error';
  totalSynth: number;
  roundSynth: number;
  lastSync: number;
}

export interface NativeModuleSnapshot {
  exploration?: [string,string,string,string][];
  explorationErrorRow?: string;
  guard?: { status: 'idle' | 'operating' | 'done' | 'error'; wornCount: number; freeCount: number;
    heroes: { heroIndex: number; name: string; level: number }[]; equips: GuardEquipItem[] };
  gemTypes?: Array<{ type: string; target: number; running: boolean }>;
  ok: boolean;
  module: NativeModuleId;
  updatedAt: number;
  message?: string;
  metrics: NativeMetric[];
  rows: NativeRow[];
  columns: [string, string, string, string];
}

export interface NativeActionResult {
  ok: boolean;
  module: NativeModuleId;
  action: string;
  actions: number;
  message: string;
  authExpired?: boolean;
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
  configActive?: boolean | null;
  hasSpecialConfig?: boolean;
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
  running?: boolean;
  eveningEnabled?: boolean;
  retryMinutes?: 5 | 60;
  nextRunAt?: number | null;
  retryAt?: number | null;
  warning?: string | null;
  converters?: Array<{ activityId?: string; tools: string[]; prizes: string[] }>;
  lastFarmRunAt: number;
  lastRanchRunAt: number;
  farmTotal: number;
  farmEnabled: number;
  farmClaimed: number;
  ranchTotal: number;
  ranchEnabled: number;
  ranchClaimed: number;
  items: ActivityItemView[];
}

export interface EssenceSeedStockRow {
  id: number;
  name: string;
  level: number;
  quantity: number;
  seasons: number | null;
  growSeconds: number | null;
  bookStars: number | null;
  plantLocked: boolean;
  saleLocked: boolean;
}

export interface WorkshopRecipeRow {
  id: number;
  name: string;
  level: number;
  stock: number | null;
  ready: boolean | null;
  learned: boolean | null;
  buyCoupon: number | null;
  sellPrice: number;
  minutes: number | null;
  couponPerMinute: number | null;
  materials: string;
}

export interface StallPurchaseFruit {
  id: number;
  name: string;
  level: number;
  order: boolean;
  work: boolean;
  quantity: number | null;
}

export interface FishStockChoice {
  bagIndex?: number;
  id: number;
  name: string;
  level: number;
  requiresPool: boolean;
  source: 'bag' | 'shop';
  quantity: number | null;
  maturitySeconds: number | null;
  price: number;
  currency: 'coupons' | 'coins';
  sellPrice: number;
  score: number;
  capacity: number;
  moneyPerHour: number | null;
  expPerHour: number | null;
}

export interface PlantPanelRow { land: number; crop: string; level: string; planted: number; stage: string; seconds: number }

export interface FamilyField {
  key: string;
  label: string;
  kind: 'text' | 'select' | 'multi';
  placeholder: string;
  options?: Array<{ label: string; value: number }>;
  help?: string;
}
export const api = {
  setUnauthorizedHandler,
  resetUnauthorizedGuard,
  authStatus: () => jget<AuthStatusRes>('/api/auth/status', undefined, { suppressUnauthorized: true }),
  authMe: () => jget<AuthSessionRes>('/api/auth/me', undefined, { suppressUnauthorized: true }),
  authSetup: (payload: { username: string; password: string; setupToken?: string; rememberMe?: boolean }) =>
    jsend<AuthSessionRes>('/api/auth/setup', 'POST', payload, { suppressUnauthorized: true }),
  authLogin: (payload: { username: string; password: string; rememberMe?: boolean }) =>
    jsend<AuthSessionRes>('/api/auth/login', 'POST', payload, { suppressUnauthorized: true }),
  authRegister: (payload: { username: string; password: string; rememberMe?: boolean }) =>
    jsend<AuthSessionRes>('/api/auth/register', 'POST', payload, { suppressUnauthorized: true }),
  authLogout: () => jsend<{ ok: boolean }>('/api/auth/logout', 'POST', {}, { suppressUnauthorized: true }),
  authChangePassword: (payload: { currentPassword: string; newPassword: string }) =>
    jsend<AuthSessionRes>('/api/auth/password', 'POST', payload),
  adminUsers: (after?: number, limit?: number) => {
    const params = new URLSearchParams();
    if (after !== undefined) params.set('after', String(after));
    if (limit !== undefined) params.set('limit', String(limit));
    const qs = params.toString();
    return jget<AdminUsersRes>(`/api/admin/users${qs ? `?${qs}` : ''}`);
  },
  adminUpdateUser: (id: number, patch: { disabled?: boolean; role?: WebUserRole }) =>
    jsend<{ ok: boolean; user: AdminUserRow }>(`/api/admin/users/${id}`, 'PATCH', patch),
  adminResetPassword: (id: number, newPassword: string) =>
    jsend<{ ok: boolean; user: AdminUserRow }>(`/api/admin/users/${id}/reset-password`, 'POST', { newPassword }),
  adminGetSettings: () => jget<{ ok: boolean; allowRegistration: boolean }>('/api/admin/settings'),
  adminSaveSettings: (allowRegistration: boolean) =>
    jsend<{ ok: boolean; allowRegistration: boolean }>('/api/admin/settings', 'PUT', { allowRegistration }),
  activityConfigs: (query: URLSearchParams) => jget<{isok: true; total: number; rows: Record<string, unknown>[] } |
    {isok: false; msg: string}>(`/api/gamedata/activity-configs?${query}`),
  familyFields: () => jget<{ fields: FamilyField[] }>('/api/gamedata/ranch-family/fields'),
  familyTechPanel: (id: number) =>
    jget<{ status: 'idle' | 'running' | 'done' | 'error'; techpoint?: number | string | null; coupon: number; lastResult: string; items?: unknown[] }>(
      `/api/accounts/${id}/native/family/tech`),
  arenaPanel: <T,>(id:number, action:string, body:Record<string,unknown> = {}) =>
    jsend<T>(`/api/accounts/${id}/dream-arena/${action}`,'POST',body),
  lingbaoPanel: (id: number, since?: number) =>
    jsend<{ revision: number; generation: number; counts?: { gold: number; purple: number; blue: number } }>(
      `/api/accounts/${id}/lingbao/panel${since === undefined ? '' : '?since=' + since}`, 'GET'),
  lingbaoPanelRevision: (id: number) => jsend<{ revision: number; generation: number; pending: boolean }>(`/api/accounts/${id}/lingbao/panel?check=1`, 'GET'),
  organizeLingbao: (id: number) => jsend<{ ok: boolean; summary: string }>(`/api/accounts/${id}/lingbao/organize`, 'POST'),
  landPlantPanel: (id: number, action: 'show' | 'dig' | 'ripe', time = false, land?: number, confirmed = false) =>
    jsend<{ ok: boolean; summary: string; refreshPanel?: boolean; rows?: PlantPanelRow[] }>(`/api/accounts/${id}/land-plant/panel`, 'POST', { action, time, land, confirmed }),
  farmHelperPanel: (id: number, view:string, input?:unknown) =>
    jsend<{ok:boolean;summary:string;rows?:unknown;pending?:boolean;blocked?:boolean}>(`/api/accounts/${id}/farm-helper/panel`, 'POST', {view,input}),
  timeFarmStatus: (id: number, signal?: AbortSignal) =>
    jget<{ running: boolean; panelBusy: boolean; now: number; lands: Land[]; logs: Array<{ ts: number; text: string }>; steal?: { running: boolean; lastRunAt: number; summary: string } }>(
      `/api/accounts/${id}/time-farm/status`, signal),
  timeFarmAction: (id: number, input: { action: string; landId?: number; confirmed?: boolean }) =>
    jsend<{ result: { ok: boolean; summary: string }; status: Status }>(`/api/accounts/${id}/time-farm/action`, 'POST', input),
  accounts: () => jget<Account[]>('/api/accounts'),
  seedEssenceInventory: (id: number) =>
    jget<{ rows: EssenceSeedStockRow[]; error?: string }>(`/api/accounts/${id}/seed-essence/inventory`),
  fishStockChoices: (id: number) =>
    jget<{ rows: FishStockChoice[]; error?: string }>(`/api/accounts/${id}/fish-stock/choices`),
  farmSaleOptions: (id: number, kind: 'fruit' | 'seed', owned: boolean) =>
    jget<{ rows: { id: number; name: string; level: number; extra?: string; bulkSaleBlocked?: boolean }[]; error?: string }>(`/api/accounts/${id}/farm-sale/options?kind=${kind}&owned=${owned ? 1 : 0}`),
  workshopRecipes: (id: number, refresh = false) =>
    jget<{ rows: WorkshopRecipeRow[]; error?: string }>(`/api/accounts/${id}/workshop/recipes${refresh ? '?refresh=1' : ''}`),
  stallPurchaseFruits: (id: number) =>
    jget<{ rows: StallPurchaseFruit[]; error?: string }>(`/api/accounts/${id}/xiaotan/purchase-fruits`),
  account: (id: number) => jget<{ account: Account; options: Options; status: Status }>(`/api/accounts/${id}`),
  importAuth: (payload: { authdata?: string; appid?: string; openid?: string; token?: string; loginOptions?: LoginOptions }) =>
    jsend<{ ok: boolean; account: Account | null; message: string }>('/api/accounts/import-auth', 'POST', payload),
  saveOptions: (id: number, part: Partial<Options> & { confirmRanchOptions?: true; applyFarmOptions?: true; applyRanchOptions?: true }) =>
    jsend<{ options: Options }>(`/api/accounts/${id}/options`, 'PUT', part),
  start: (id: number, domain?: WorkDomain) => jsend<{ ok?: boolean; message?: string; status: Status }>(`/api/accounts/${id}/start`, 'POST', { domain }),
  stop: (id: number, domain?: WorkDomain) => jsend<{ status: Status | null }>(`/api/accounts/${id}/stop`, 'POST', { domain }),
  logout: (id: number) => jsend<{ ok: boolean; status: Status | null }>(`/api/accounts/${id}/logout`, 'POST'),
  deleteAccount: (id: number) => jsend<{ ok: boolean }>(`/api/accounts/${id}`, 'DELETE'),
  log: (id: number, after: number, channel?: string) =>
    jget<{ lines: LogLine[]; lastId: number }>(`/api/accounts/${id}/log?after=${after}${channel ? `&channel=${channel}` : ''}`),
  logHistory: (id: number, limit = 200) =>
    jget<{ rows: Array<{ id: number; channel: string; ts: string; text: string }> }>(`/api/accounts/${id}/log/history?limit=${limit}`),
  desktopLogs: (id: number, channel: WorkDomain, format: 'txt' | 'rtf', offset: number, version?: string) => {
    const params = new URLSearchParams({ channel, format, offset: String(offset) });
    if (version) params.set('version', version);
    return jsend<DesktopLogPage>(`/api/accounts/${id}/log/desktop?${params}`, 'GET');
  },
  events: (accountId: number, onLine: (l: LogLine) => void): (() => void) => {
    const es = new EventSource(`/api/events?account=${accountId}`);
    es.onmessage = (ev) => { try { onLine(JSON.parse(ev.data)); } catch { /* ignore */ } };
    return () => es.close();
  },
  accountEvents: (onEvent: (ev: AccountEvent) => void): (() => void) => {
    const es = new EventSource('/api/events?account=0');
    let closed = false;
    let lastProbeAt = 0;
    let probing = false;
    const bind = (name: AccountEvent['type']) => {
      es.addEventListener(name, (e) => {
        try { onEvent(JSON.parse((e as MessageEvent).data) as AccountEvent); } catch { /* ignore */ }
      });
    };
    bind('auth_expires');
    bind('auth_success');
    bind('state_change');
    bind('ranch_experience');
    es.onerror = () => {
      if (closed || probing || unauthorizedNotified) return;
      const now = Date.now();
      if (now - lastProbeAt < 5000) return;
      lastProbeAt = now;
      probing = true;
      void fetch('/api/auth/me', { credentials: 'same-origin' })
        .then((res) => {
          if (!closed && res.status === 401) {
            closed = true;
            es.close();
            notifyUnauthorized('/api/events', '登录状态已失效，请重新登录');
          }
        })
        .catch(() => { /* ignore network errors during SSE reconnect */ })
        .finally(() => { probing = false; });
    };
    return () => {
      closed = true;
      es.close();
    };
  },
  gamedata: () => jget<{ crops: number; animals: number; lastFetch: number; sample: { crops: unknown[]; animals: unknown[] } }>('/api/gamedata'),
  qrStart: () => jsend<QrStartRes>('/api/qr/start', 'POST', { randomValue: Math.random().toString() }),
  qrPoll: (sessionId: string, loginOptions?: LoginOptions) => jsend<QrPollRes>('/api/qr/poll', 'POST', { sessionId, loginOptions }),
  qrCancel: (sessionId: string) => jsend<{ ok: boolean; cancelled: boolean }>('/api/qr/cancel', 'POST', { sessionId }),
  resume: (id: number, verify = true, loginOptions?: LoginOptions) =>
    jsend<{ ok?: boolean; message?: string; account: Account; status: Status }>(`/api/accounts/${id}/resume`, 'POST', { verify, loginOptions }),
  shop: (id: number, page = 0, size = 50) =>
    jget<{ total: number; page: number; size: number; rows: Array<Record<string, unknown>> }>(`/api/accounts/${id}/shop?page=${page}&size=${size}`),
  farmShopSeeds: (id: number) => jget<{ rows: FarmShopSeedRow[]; error?: string }>(`/api/accounts/${id}/shop/catalog?kind=seed`),
  farmFertilizerChoices: (id: number) => jget<{ rows: Array<{ id: number; name: string }>; error?: string }>(`/api/accounts/${id}/farm-fertilizer/choices`),
  farmShopFish: (id: number) => jget<{ rows: FarmShopFishRow[]; error?: string }>(`/api/accounts/${id}/shop/catalog?kind=fish`),
  farmShopDecor: (id: number) => jget<{ rows: FarmShopDecorRow[]; error?: string }>(`/api/accounts/${id}/shop/catalog?kind=decor`),
  buyFarmShop: (id: number, input: { kind: 'seed' | 'fish'; id: number; count: number; currency: 'coins' | 'coupons'; maxUnitPrice: number; confirmedUnlock?: { coins: number; crystals: string } } | { kind: 'decor'; ids: number[]; occurrences?: number[]; maxPrice: number }) =>
    jsend<{ ok: boolean; message: string; purchased: number; fishUnlock?: { coins: number; crystals: string } }>(`/api/accounts/${id}/shop/purchase`, 'POST', input),
  seedMixCatalog: (id: number) => jget<{ rows: SeedMixRow[]; error?: string }>(`/api/accounts/${id}/shop/seed-mix`),
  mixSeeds: (id: number, input: { targetId: number; count: number; useStock: boolean; purchaseLimit?: SeedMixPurchase }) =>
    jsend<{ ok: boolean; message: string; mixed: number; purchased: number; purchase?: SeedMixPurchase }>(`/api/accounts/${id}/shop/seed-mix`, 'POST', input),
  bag: (id: number) =>
    jget<{
      seeds: Array<{ id: number; name: string; level: number; num: number; price: number | null;
        lockPlant: boolean; lockSell: boolean; serverPlantLocked: boolean; serverSaleLocked: boolean;
        bookLit: boolean | null; score: number | null; order: boolean; work: boolean; pasture: boolean }>;
      fry: Array<{ id: number; name: string; level: number | null; score: number | null; num: number }>;
      tools?: Array<{ id: number; name: string; num: number; desc: string }>;
      fishtools?: Array<{ id: number; name: string; num: number; desc: string }>;
      error?: string;
    }>(`/api/accounts/${id}/bag`),
  storage: (id: number, tab: 'crop' | 'fish' | 'product' | 'made' | 'stone', refresh = false) => {
    type Reply = {
      tab?: string;
      total?: number;
      items: StorageItem[];
      error?: string;
    };
    return tab === 'made' && refresh
      ? jsend<Reply>(`/api/accounts/${id}/storage/workshop/refresh`, 'POST', {})
      : jget<Reply>(`/api/accounts/${id}/storage?tab=${tab}${refresh ? '&refresh=1' : ''}`);
  },
  sellStorage: (
    id: number,
    tab: 'crop' | 'fish' | 'product' | 'made' | 'stone',
    items?: Array<{ id: number; num: number; buyway?: 1; ranchRow?: string; occurrence?: number }>,
    fullSelectionConfirmed = false,
  ) =>
    jsend<{ ok: boolean; message: string; items?: StorageItem[] }>(`/api/accounts/${id}/storage/sell`, 'POST', {
      tab, ...(items ? { items } : {}), ...(fullSelectionConfirmed ? { fullSelectionConfirmed } : {}),
      ...(tab === 'product' && { fromRanchWindow: true }),
    }),
  toggleStorageLock: (id: number, tab: 'crop' | 'fish' | 'product' | 'made' | 'cub', itemId: number, lock: boolean) =>
    jsend<{ message: string }>(`/api/accounts/${id}/storage/lock`, 'POST', { tab, itemId, lock }),
  toggleStorageSelection: (id: number, tab: 'crop' | 'fish' | 'product', items: Array<{ id: number; buyway?: 1; ranchRow?: string; occurrence?: number }>) =>
    jsend<{ message: string; changes?: Array<{ id: number; buyway?: 1; ranchRow?: string; occurrence?: number; locked: boolean }> }>(
      `/api/accounts/${id}/storage/lock`, 'POST', { tab, items },
    ),
  ranchSaleOptions: (id: number, onlyInStock: boolean) =>
    jget<{ rows: Array<{ id: number; name: string; level: number; extra: string; rowKey?: string }>; error?: string }>(
      `/api/accounts/${id}/storage/ranch-sale-options?owned=${onlyInStock ? 1 : 0}&opening=1`),
  ranchShopAnimals: (id: number) => jget<{ rows: RanchShopAnimalRow[]; error?: string }>(`/api/accounts/${id}/mc-shop?kind=animal`),
  ranchResearchOptions: (id: number) =>
    jget<Record<'wo' | 'pe', { candidates: Array<{ id: number; name: string; level: number }>; selected?: string }>>(
      `/api/accounts/${id}/mc-research-options`,
    ),
  ranchShopDecor: (id: number) => jget<{ items: RanchShopDecorRow[]; error?: string }>(`/api/accounts/${id}/mc-shop?kind=decor`),
  buyRanchShop: (id: number, input: { kind: 'animal'; id: number; count: number; maxUnitPrice: number } | { kind: 'decor'; ids: number[]; occurrences?: number[]; maxPrice: number }) =>
    jsend<{ ok: boolean; purchased: number; message: string }>(`/api/accounts/${id}/mc-buy`, 'POST', input),
  mcBag: (id: number, tab: 'cubs' | 'mctools' | 'both' = 'both', opening = false) =>
    jget<McBagReply>(`/api/accounts/${id}/mc-bag?tab=${tab}${opening ? '&opening=1' : ''}`),
  mcCubSaleOptions: (id: number, owned: boolean) =>
    jget<{ rows: Array<{ id: number; name: string; level: number; extra: string }>; error?: string }>(`/api/accounts/${id}/mc-bag/sale-options?owned=${owned ? 1 : 0}&opening=1`),
  mcLockCubs: (id: number, kind: 'raise' | 'sell', ids: number[], rowLocks: boolean[]) =>
    jsend<{ message: string; changes: { id: number; locked: boolean }[] }>(`/api/accounts/${id}/mc-bag/lock`, 'POST', { kind, ids, rowLocks }),
  mcSellCub: (id: number, items: Array<{ id: number; num: number }>, saleAll = false) =>
    jsend<{ message: string; cubs?: McBagReply['cubs'] }>(`/api/accounts/${id}/mc-sell-cub`, 'POST', { items, saleAll, fromRanchWindow: true }),
  mcRaiseCub: (id: number, cId: number, num = 1) =>
    jsend<{ message: string }>(`/api/accounts/${id}/mc-raise-cub`, 'POST', { cId, num }),
  buy: (id: number, seedId: number, num: number) => jsend<{ message: string }>(`/api/accounts/${id}/buy`, 'POST', { seedId, num }),
  sell: (id: number, items: Array<{ id: number; num: number }>) => jsend<{ message: string }>(`/api/accounts/${id}/sell`, 'POST', { items }),
  lock: (id: number, kind: 'plant' | 'sell', ids: number[]) => jsend<{ message: string }>(`/api/accounts/${id}/lock`, 'POST', { kind, ids }),
  action: (id: number, label: string, channel = 'farm', extra?: Record<string, unknown>) =>
    jsend<{ ok: boolean; message?: string; status?: Status; lists?: FriendsLists; smallHandRows?: SmallHandRow[] }>(`/api/accounts/${id}/action`, 'POST', {
      label,
      channel,
      ...(extra ?? {}),
    }),
  friends: (id: number) =>
    jget<{
      lists: FriendsLists;
      friends?: Array<{ qq: string | number; uid: string; ranchUid?: string; ranchNick?: string; nick: string; farmQq?: string; farmPosition?: number;
        farmLevel: number; ranchLevel: number; fishLevel: number }>;
      chat: FriendChatProfile[];
    }>(`/api/accounts/${id}/friends`),
  friendChat: (id: number) => jget<FriendChatSnapshot>(`/api/accounts/${id}/friend-chat`),
  friendChatAction: (id: number, action: FriendChatAction, enabled?: boolean) =>
    jsend<{ ok: boolean; message?: string; chat: FriendChatSnapshot }>(`/api/accounts/${id}/friend-chat`, 'POST', { action, enabled }),
  saveFriends: (id: number, lists: FriendsLists, label?: string) =>
    jsend<{ ok: boolean }>(`/api/accounts/${id}/friends`, 'POST', { lists, label }),
  system: (id: number, action: string, seconds?: number) => jsend<{ ok: boolean; status: Status }>(`/api/accounts/${id}/system`, 'POST', { action, seconds }),
  nativeModule: (id: number, mod: NativeModuleId) =>
    jget<NativeModuleSnapshot>(`/api/accounts/${id}/native/${mod}`),
  gemPanel: (id: number) => jget<GemPanelData>(`/api/accounts/${id}/native/mp_gem_yanling/panel`),
  gemPanelTypes: (id: number) => jget<NonNullable<NativeModuleSnapshot['gemTypes']>>(`/api/accounts/${id}/native/mp_gem_yanling/types`),
  nativeAction: (id: number, mod: NativeModuleId, action: string, payload?: Record<string, unknown>, refreshSeparately = false) =>
    jsend<{ result: NativeActionResult; snapshot: NativeModuleSnapshot | null; status: Status }>(
      `/api/accounts/${id}/native/${mod}/action`,
      'POST',
      { action, ...(payload ? { payload } : {}), ...(refreshSeparately ? { refreshSeparately } : {}) },
    ),
  zxzPanel: (id: number, view: 'teams' | 'personal' | 'members' | 'family-ranking' | 'player-ranking' | 'families') =>
    jget<{ ok: boolean; message?: string; columns: string[]; rows: Array<{ cells: string[]; team?: number }> }>(
      `/api/accounts/${id}/zxz?view=${view}`,
    ),
  zxzTeamConfig: (id: number, team: number, outfit: boolean, onlyEquip = false) =>
    jget<{ ok: boolean; value?: string; message: string }>(
      `/api/accounts/${id}/zxz/teams/${team}?part=${outfit ? 'outfit' : 'heroes'}&onlyEquip=${onlyEquip ? '1' : '0'}`,
    ),
  dragonGateHelp: (id: number) => jget<{
    rows: Array<{ order: number; qq: string; nickname?: string; status: string[] }>;
    updatedAt: number;
    message?: string;
  }>(`/api/accounts/${id}/dragon-gate/help`),
  activities: (id: number) =>
    jget<ActivitiesSnapshotView>(`/api/accounts/${id}/activities`),
  runActivities: (id: number, domain: 'farm' | 'ranch' | 'all', activityId?: string) =>
    jsend<{
      result: { actions: number; summary: string; claimedNames: string[]; authExpired?: boolean };
      snapshot: ActivitiesSnapshotView;
      status: Status;
    }>(`/api/accounts/${id}/activities/run`, 'POST', { domain, ...(activityId ? { activityId } : {}) }),
  reaCoverage: () => jget<Record<string, unknown>>('/api/rea/coverage'),
  friendInspect: (id: number, uid: string | number, qq?: string | number, ranchUid?: string, ranchOpening = false) =>
    jget<{
      ok: boolean;
      message?: string;
      ranchRevision?: number;
      farm: {
        userName: string;
        level: number;
        dog: string;
        lands: Array<{ landId: number; place: number; cropId: number; seedName: string; stage: number; state: string; weed: number; pest: number; dry: boolean; canSteal: boolean; landLabel?: string; landColor?: string; landTier?: number }>;
      };
      ranch: FriendPastureView;
    }>(`/api/accounts/${id}/friend-inspect?uid=${encodeURIComponent(String(uid))}&qq=${encodeURIComponent(String(qq ?? uid))}${ranchUid ? `&ranchUid=${encodeURIComponent(ranchUid)}` : ''}${ranchOpening ? '&ranchOpening=1' : ''}`),
  friendAction: (id: number, uid: string | number, qq: string | number, kind: string, target = 0) =>
    jsend<{ ok: boolean; message: string; ranch?: FriendPastureView }>(`/api/accounts/${id}/friend-action`, 'POST', { uid, qq, kind, target }),
  timeYard: (id: number) =>
    jget<{
      ok: boolean;
      message?: string;
      silver: number;
      level: number;
      canDraw: boolean;
      canClaimSilver: boolean;
      prosperity?: number;
      prosperityMax?: number;
      stallListings?: number;
      stallTrades?: number;
      compasses?: number;
      treasureDraws?: number;
      rooms: Array<{ roomId: number; name: string; npcId: number; npcName: string; money: number; status: string;
        canCollect: boolean; canTalk: boolean; giftId?: number }>;
      npcs: Array<{ npcId: number; name: string; hobby?: string; giftCount: number; giftLimit: number; location: string }>;
      stalls: Array<{ id: number; status: string; itemId?: number; item?: string; wanted?: string; canCollect: boolean }>;
      tasks: Array<{ taskId: number; npcId: number; roomId?: number; title: string; reward: string; status: string;
        current?: number; total?: number; complete: boolean }>;
      treasures: Array<{ id: number; name: string; type?: string; quality?: string;
        stock?: number; activated?: number; available?: number }>;
    }>(`/api/accounts/${id}/timeyard`),
  timeYardAction: (id: number, action: string, payload?: { roomId?: number; npcId?: number; giftId?: number; itemId?: number; stallId?: number }) =>
    jsend<{ ok: boolean; message: string }>(`/api/accounts/${id}/timeyard/action`, 'POST', { action, ...(payload ?? {}) }),
  farmCouponExchangeTiers: () => jget<{ tiers: Array<{ id: number; description: string; money: number }> }>('/api/gamedata/farm-coupon-exchange'),
  magicSummonGifts: () => jget<{ gifts: Array<{ id: number; name: string }> }>('/api/gamedata/magic-summon-gifts'),
  magicGoldShops: () => jget<{ aura: Array<{ id: number; name: string }>; bullion: Array<{ id: number; name: string }> }>('/api/gamedata/magic-gold-shops'),
  farmBoardPrizes: () => jget<{ prizes: Array<{ id: number; name: string }>; crystalCost?: number; auraCost?: number }>('/api/gamedata/farm-board-prizes'),
  magicXingjuShop: () => jget<{ shop: Array<{ id: number; key: string; name: string; price: number; limit: number }> }>('/api/gamedata/magic-xingju-shop'),
  farmHelperRuleCatalog: () => jget<{
    crops: { id: number; name: string; isRed?: number }[];
    choices: Record<string, [string | number, string][]>;
  }>('/api/gamedata/farm-helper/rule-catalog'),
  gamedataList: (kind: 'crops' | 'animals' | 'fishes' | 'recipes', q = '', limit = 150, house?: 'wo' | 'pe', exactName = false) =>
    jget<{ kind: string; total: number; items: Array<{ id: number; name: string; level: number; extra: string; isRed?: boolean; timeSeedMinimumBitmap?: number; farmSeedMinimumBitmap?: number }> }>(
      `/api/gamedata/list?kind=${kind}&q=${encodeURIComponent(q)}&limit=${limit}${house ? `&house=${house}` : ''}${exactName ? '&exactName=true' : ''}`,
    ),
};
