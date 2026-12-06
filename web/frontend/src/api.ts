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
}
export interface Land {
  landId: number;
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
export interface Status {
  accountId: number; qq: string; nickname: string;
  state: string; stateText: string; loggedIn: boolean; authExpired?: boolean; authMode?: string; serverTime: number;
  lastAction: string; opCount: number; onlineSince: number | null;
  farm: {
    lands: Land[];
    timeLands?: Land[];
    fish?: {
      level: number;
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
      status: string;
      bees: Array<{ id: number; lv: number }>;
    };
    wish?: { level: number; grow: number; costStar: number };
    work?: { level: number; cdTool: number; freeCd: number; recipeCount: number };
    orders?: Array<{ idx: number; level: number; status: string; needs: string; reward: string }>;
    essence?: {
      num: number;
      boxes: Array<{ box: number; cid: number; name: string; state: string }>;
      compose: Array<{ cid: number; name: string; price: number }>;
    };
    xiaotan?: {
      level: number;
      npcLevel: number;
      shelves: Array<{ idx: number; name: string; num: number; price: number; status: string }>;
    };
    magicPool?: {
      altarLevel: number;
      towerLayer: number;
      maxTowerLayer: number;
      lands: Array<{ landId: number; level: number; cropName: string; state: string }>;
    };
    deepSea?: {
      level: number;
      coin: number;
      oil: number;
      submarines: Array<{ index: number; level: number; high: number; status: string }>;
      orders: Array<{ idx: number; coin: number; exp: number; status: string }>;
    };
    todayExp: number; todayMoney: number; todayCoupon: number; level: number; userName: string; dogFood: number; dog: string;
  };
  ranch: {
    animals: Array<{ sId: number; name: string; house: string; level: number; state: string }>;
    research?: Array<{ slot: string; house: 'wo' | 'pe'; animalName: string; state: string }>;
    highAnimals?: Array<{ aid: number; name: string; stars: number; status: string }>;
    birds?: Array<{ id: number; name: string; lv: number; rank: number; status: string }>;
    sprites?: Array<{ id: number; name: string; lv: number; star: number; mood: number; close: number; playTime: number }>;
    friends: Array<{ qq?: number; uid?: number; nick: string; level: number; rushIn: number | null }>;
    grass: number; money: number; level: number; userName: string;
    wage: number; hunter: string; progress: string;
  };
}
export interface LogLine { id: number; accountId: number; channel: string; ts: string; text: string; }
export interface AccountEvent {
  type: 'auth_expires' | 'auth_success' | 'state_change';
  accountId: number;
  qq: string;
  nickname?: string;
  isNew?: boolean;
  reason?: string;
  state?: string;
  stateText?: string;
  loggedIn?: boolean;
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

async function jget<T>(url: string): Promise<T> {
  const r = await fetch(url, { credentials: 'same-origin' });
  if (!r.ok) throw new Error(`${url} -> ${r.status}`);
  return r.json() as Promise<T>;
}
async function jsend<T>(url: string, method: string, body?: unknown): Promise<T> {
  const r = await fetch(url, {
    method,
    credentials: 'same-origin',
    headers: body ? { 'content-type': 'application/json' } : undefined,
    body: body ? JSON.stringify(body) : undefined,
  });
  const data = await r.json().catch(() => null);
  if (!r.ok) {
    const msg = (data && typeof data === 'object' && 'message' in data && typeof (data as { message: unknown }).message === 'string')
      ? (data as { message: string }).message
      : `${url} -> ${r.status}`;
    throw new Error(msg);
  }
  return data as T;
}

export interface SharkKey { key: string; def: unknown; desc: string }
export interface SharkFeature { id: string; name: string; desc: string; canonical: boolean; merged: string[]; keys: SharkKey[] }
export interface SharkModule { id: string; name: string; features: SharkFeature[] }
export interface SharkPlugin {
  id: string;
  plugin: string;
  dir: string;
  author: string;
  version: string;
  domain: 'farm' | 'ranch';
  description: string;
  restart: string;
  order: number | null;
  spz: string;
  sha256: string;
  cgiEndpoints?: string[];
  defaultRule?: Record<string, unknown>;
  modules: SharkModule[];
  dedupNotes: string;
}
export interface SharkPluginUserState {
  enabled: boolean;
  rule: Record<string, unknown>;
  lastRunAt?: number;
  lastResult?: string;
}
export interface SharkStats {
  plugins: number;
  farm: { plugins: number; modules: number; features: number; canonical: number; mergedSources: number; keys: number };
  ranch: { plugins: number; modules: number; features: number; canonical: number; mergedSources: number; keys: number };
  mergedPlugins: string[];
}
export interface SharkCatalog {
  domains: Array<{ id: 'farm' | 'ranch'; label: string }>;
  plugins: SharkPlugin[];
  stats: SharkStats;
}

export const api = {
  accounts: () => jget<Account[]>('/api/accounts'),
  account: (id: number) => jget<{ account: Account; options: Options; status: Status }>(`/api/accounts/${id}`),
  importAuth: (payload: { authdata?: string; appid?: string; openid?: string; token?: string }) =>
    jsend<{ ok: boolean; account: Account | null; message: string }>('/api/accounts/import-auth', 'POST', payload),
  saveOptions: (id: number, part: Partial<Options>) =>
    jsend<{ options: Options }>(`/api/accounts/${id}/options`, 'PUT', part),
  start: (id: number) => jsend<{ ok?: boolean; message?: string; status: Status }>(`/api/accounts/${id}/start`, 'POST'),
  stop: (id: number) => jsend<{ status: Status | null }>(`/api/accounts/${id}/stop`, 'POST'),
  logout: (id: number) => jsend<{ ok: boolean; status: Status | null }>(`/api/accounts/${id}/logout`, 'POST'),
  deleteAccount: (id: number) => jsend<{ ok: boolean }>(`/api/accounts/${id}`, 'DELETE'),
  log: (id: number, after: number, channel?: string) =>
    jget<{ lines: LogLine[]; lastId: number }>(`/api/accounts/${id}/log?after=${after}${channel ? `&channel=${channel}` : ''}`),
  logHistory: (id: number, limit = 200) =>
    jget<{ rows: Array<{ id: number; channel: string; ts: string; text: string }> }>(`/api/accounts/${id}/log/history?limit=${limit}`),
  events: (accountId: number, onLine: (l: LogLine) => void): (() => void) => {
    const es = new EventSource(`/api/events?account=${accountId}`);
    es.onmessage = (ev) => { try { onLine(JSON.parse(ev.data)); } catch { /* ignore */ } };
    return () => es.close();
  },
  accountEvents: (onEvent: (ev: AccountEvent) => void): (() => void) => {
    const es = new EventSource('/api/events?account=0');
    const bind = (name: AccountEvent['type']) => {
      es.addEventListener(name, (e) => {
        try { onEvent(JSON.parse((e as MessageEvent).data) as AccountEvent); } catch { /* ignore */ }
      });
    };
    bind('auth_expires');
    bind('auth_success');
    bind('state_change');
    return () => es.close();
  },
  gamedata: () => jget<{ crops: number; animals: number; lastFetch: number; sample: { crops: unknown[]; animals: unknown[] } }>('/api/gamedata'),
  qrStart: () => jsend<QrStartRes>('/api/qr/start', 'POST', { randomValue: Math.random().toString() }),
  qrPoll: (sessionId: string) => jsend<QrPollRes>('/api/qr/poll', 'POST', { sessionId }),
  qrCancel: (sessionId: string) => jsend<{ ok: boolean; cancelled: boolean }>('/api/qr/cancel', 'POST', { sessionId }),
  resume: (id: number, verify = true) =>
    jsend<{ ok?: boolean; message?: string; account: Account; status: Status }>(`/api/accounts/${id}/resume`, 'POST', { verify }),
  shop: (id: number, page = 0, size = 50) =>
    jget<{ total: number; page: number; size: number; rows: Array<Record<string, unknown>> }>(`/api/accounts/${id}/shop?page=${page}&size=${size}`),
  bag: (id: number) =>
    jget<{
      seeds: unknown;
      tools?: Array<{ id: number; name: string; num: number; desc: string }>;
      fishtools?: Array<{ id: number; name: string; num: number; desc: string }>;
    }>(`/api/accounts/${id}/bag`),
  storage: (id: number, tab: 'crop' | 'fish' | 'product' | 'made' | 'stone') =>
    jget<{
      tab: string;
      total?: number;
      items: Array<{
        id: number;
        name: string;
        num: number;
        price: number;
        level?: number;
        state: string;
        depth?: string;
        area?: string;
        desc?: string;
      }>;
      error?: string;
    }>(`/api/accounts/${id}/storage?tab=${tab}`),
  sellStorage: (
    id: number,
    tab: 'crop' | 'fish' | 'product' | 'made' | 'stone',
    items?: Array<{ id: number; num: number }>,
  ) =>
    jsend<{ ok: boolean; message: string }>(`/api/accounts/${id}/storage/sell`, 'POST', { tab, ...(items ? { items } : {}) }),
  toggleStorageLock: (id: number, tab: 'crop' | 'fish' | 'product' | 'made' | 'cub', itemId: number, lock: boolean) =>
    jsend<{ message: string }>(`/api/accounts/${id}/storage/lock`, 'POST', { tab, itemId, lock }),
  mcShop: (id: number, page = 0, size = 5000) =>
    jget<{
      total: number;
      page: number;
      size: number;
      rows: Array<{ id: number; name: string; house: 'wo' | 'pe'; level?: number; price: number; produceMoney: number; produceExp: number; growHours: number }>;
      items: Array<{ id: number; name: string; price: number; desc: string }>;
    }>(`/api/accounts/${id}/mc-shop?page=${page}&size=${size}`),
  mcBuy: (id: number, payload: { cId?: number; num?: number; cType?: number; itemId?: number }) =>
    jsend<{ message: string }>(`/api/accounts/${id}/mc-buy`, 'POST', payload),
  mcBag: (id: number) =>
    jget<{
      cubs: Array<{ id: number; name: string; house: string; level: number; num: number; lock: boolean; price: number }>;
      tools: Array<{ id: number; name: string; num: number; desc: string }>;
    }>(`/api/accounts/${id}/mc-bag`),
  mcSellCub: (id: number, items: Array<{ id: number; num: number }>, saleAll = false) =>
    jsend<{ message: string }>(`/api/accounts/${id}/mc-sell-cub`, 'POST', { items, saleAll }),
  mcRaiseCub: (id: number, cId: number, num = 1) =>
    jsend<{ message: string }>(`/api/accounts/${id}/mc-raise-cub`, 'POST', { cId, num }),
  buy: (id: number, seedId: number, num: number) => jsend<{ message: string }>(`/api/accounts/${id}/buy`, 'POST', { seedId, num }),
  sell: (id: number, items: Array<{ id: number; num: number }>) => jsend<{ message: string }>(`/api/accounts/${id}/sell`, 'POST', { items }),
  lock: (id: number, kind: 'plant' | 'sell', ids: number[]) => jsend<{ message: string }>(`/api/accounts/${id}/lock`, 'POST', { kind, ids }),
  action: (id: number, label: string, channel = 'farm', extra?: Record<string, unknown>) =>
    jsend<{ ok: boolean; message?: string; status?: Status }>(`/api/accounts/${id}/action`, 'POST', {
      label,
      channel,
      ...(extra ?? {}),
    }),
  friends: (id: number) =>
    jget<{
      lists: { white: number[]; bless: number[]; gift: number[] };
      friends?: Array<{ qq: number; uid: number; nick: string; farmLevel: number; ranchLevel: number; fishLevel: number }>;
      chat: unknown[];
    }>(`/api/accounts/${id}/friends`),
  saveFriends: (id: number, lists: { white: number[]; bless: number[]; gift: number[] }, label?: string) =>
    jsend<{ ok: boolean }>(`/api/accounts/${id}/friends`, 'POST', { lists, label }),
  system: (id: number, action: string, seconds?: number) => jsend<{ ok: boolean; status: Status }>(`/api/accounts/${id}/system`, 'POST', { action, seconds }),
  shark: () => jget<SharkCatalog>('/api/shark'),
  sharkAccountConfig: (id: number) => jget<{ config: Record<string, SharkPluginUserState> }>(`/api/accounts/${id}/shark`),
  saveSharkPlugin: (id: number, pluginId: string, payload: { enabled?: boolean; rule?: Record<string, unknown> }) =>
    jsend<{ ok: boolean; state: SharkPluginUserState }>(`/api/accounts/${id}/shark/${encodeURIComponent(pluginId)}`, 'PUT', payload),
  runSharkPlugin: (id: number, pluginId: string, rule?: Record<string, unknown>) =>
    jsend<{ result: { ok: boolean; pluginId: string; pluginName: string; actions: number; summary: string }; status: Status }>(
      `/api/accounts/${id}/shark/${encodeURIComponent(pluginId)}/run`,
      'POST',
      rule ? { rule } : {},
    ),
  reaCoverage: () => jget<Record<string, unknown>>('/api/rea/coverage'),
  friendInspect: (id: number, uid: string | number, qq?: string | number) =>
    jget<{
      ok: boolean;
      message?: string;
      farm: {
        userName: string;
        level: number;
        dog: string;
        lands: Array<{ landId: number; place: number; cropId: number; seedName: string; stage: number; state: string; weed: number; pest: number; dry: boolean; canSteal: boolean; landLabel?: string; landColor?: string; landTier?: number }>;
      };
      ranch: {
        userName: string;
        level: number;
        grass: number;
        hunter: string;
        mosquito: number;
        poop: number;
        animals: Array<{ serial: number; cId: number; name: string; house: string; stage: number; state: string; canPost: boolean; canSteal: boolean }>;
      };
    }>(`/api/accounts/${id}/friend-inspect?uid=${encodeURIComponent(String(uid))}&qq=${encodeURIComponent(String(qq ?? uid))}`),
  friendAction: (id: number, uid: string | number, qq: string | number, kind: string, target = 0) =>
    jsend<{ ok: boolean; message: string }>(`/api/accounts/${id}/friend-action`, 'POST', { uid, qq, kind, target }),
  timeYard: (id: number) =>
    jget<{
      ok: boolean;
      message?: string;
      silver: number;
      level: number;
      rooms: Array<{ roomId: number; name: string; npcId: number; npcName: string; money: number; status: string }>;
      tasks: Array<{ taskId: number; npcId: number; roomId: number; title: string; reward: string; status: string }>;
    }>(`/api/accounts/${id}/timeyard`),
  timeYardAction: (id: number, action: string, payload?: { roomId?: number; npcId?: number; giftId?: number; itemId?: number }) =>
    jsend<{ ok: boolean; message: string }>(`/api/accounts/${id}/timeyard/action`, 'POST', { action, ...(payload ?? {}) }),
  gamedataList: (kind: 'crops' | 'animals', q = '', limit = 150) =>
    jget<{ kind: string; total: number; items: Array<{ id: number; name: string; level: number; extra: string }> }>(
      `/api/gamedata/list?kind=${kind}&q=${encodeURIComponent(q)}&limit=${limit}`,
    ),
};
