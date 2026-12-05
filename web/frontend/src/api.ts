export interface Account {
  id: number; qq: string; nickname: string; remember: number;
  state: string; stateText: string; loggedIn: boolean;
}
export interface Land { landId: number; seedName: string; state: string; ripeIn: number | null; level?: number; season?: string; }
export interface Status {
  accountId: number; qq: string; nickname: string;
  state: string; stateText: string; loggedIn: boolean; serverTime: number;
  lastAction: string; opCount: number; onlineSince: number | null; shutdownIn: number | null;
  farm: { lands: Land[]; todayExp: number; todayMoney: number; todayCoupon: number; level: number; userName: string; dogFood: number; dog: string };
  ranch: { animals: Array<{ sId: number; name: string; house: string; level: number; state: string }>;
    friends: Array<{ nick: string; level: number; rushIn: number | null }>;
    grass: number; money: number; level: number; userName: string;
    wage: number; hunter: string; progress: string };
}
export interface LogLine { id: number; accountId: number; channel: string; ts: string; text: string; }
export interface Options {
  farm: Record<string, unknown>;
  ranch: Record<string, unknown>;
  global: Record<string, unknown>;
}

async function jget<T>(url: string): Promise<T> {
  const r = await fetch(url);
  if (!r.ok) throw new Error(`${url} -> ${r.status}`);
  return r.json() as Promise<T>;
}
async function jsend<T>(url: string, method: string, body?: unknown): Promise<T> {
  const r = await fetch(url, {
    method,
    headers: body ? { 'content-type': 'application/json' } : undefined,
    body: body ? JSON.stringify(body) : undefined,
  });
  if (!r.ok) throw new Error(`${url} -> ${r.status}`);
  return r.json() as Promise<T>;
}

export const api = {
  accounts: () => jget<Account[]>('/api/accounts'),
  account: (id: number) => jget<{ account: Account; options: Options; status: Status }>(`/api/accounts/${id}`),
  login: (qq: string, password: string, verifycode: string, remember: boolean) =>
    jsend<{ account: Account; login: { ok: boolean; message: string; needCaptcha?: boolean } }>('/api/accounts', 'POST', { qq, password, verifycode, remember: remember ? 1 : 0 }),
  saveOptions: (id: number, part: Partial<Options>) =>
    jsend<{ options: Options }>(`/api/accounts/${id}/options`, 'PUT', part),
  start: (id: number) => jsend<{ status: Status }>(`/api/accounts/${id}/start`, 'POST'),
  stop: (id: number) => jsend<{ status: Status | null }>(`/api/accounts/${id}/stop`, 'POST'),
  log: (id: number, after: number, channel?: string) =>
    jget<{ lines: LogLine[]; lastId: number }>(`/api/accounts/${id}/log?after=${after}${channel ? `&channel=${channel}` : ''}`),
  logHistory: (id: number, limit = 200) =>
    jget<{ rows: Array<{ id: number; channel: string; ts: string; text: string }> }>(`/api/accounts/${id}/log/history?limit=${limit}`),
  events: (accountId: number, onLine: (l: LogLine) => void): (() => void) => {
    const es = new EventSource(`/api/events?account=${accountId}`);
    es.onmessage = (ev) => { try { onLine(JSON.parse(ev.data)); } catch { /* ignore */ } };
    return () => es.close();
  },
  gamedata: () => jget<{ crops: number; animals: number; lastFetch: number; sample: { crops: unknown[]; animals: unknown[] } }>('/api/gamedata'),
  qrStart: () => jsend<{ token: string; qrImage: string; ptqrtoken: string; message?: string }>('/api/qr/start', 'POST', {}),
  qrPoll: (token: string, ptqrtoken: string, qq: string) =>
    jsend<{ account: Account | null; login: { ok: boolean; message: string } }>('/api/qr/poll', 'POST', { token, ptqrtoken, qq }),
  resume: (id: number) => jsend<{ account: Account; status: Status }>(`/api/accounts/${id}/resume`, 'POST'),
  shop: (id: number, page = 0, size = 50) =>
    jget<{ total: number; page: number; size: number; rows: Array<Record<string, unknown>> }>(`/api/accounts/${id}/shop?page=${page}&size=${size}`),
  bag: (id: number) => jget<{ seeds: unknown }>(`/api/accounts/${id}/bag`),
  buy: (id: number, seedId: number, num: number) => jsend<{ message: string }>(`/api/accounts/${id}/buy`, 'POST', { seedId, num }),
  sell: (id: number, items: Array<{ id: number; num: number }>) => jsend<{ message: string }>(`/api/accounts/${id}/sell`, 'POST', { items }),
  lock: (id: number, kind: 'plant' | 'sell', ids: number[]) => jsend<{ message: string }>(`/api/accounts/${id}/lock`, 'POST', { kind, ids }),
  action: (id: number, label: string, channel = 'farm') => jsend<{ ok: boolean }>(`/api/accounts/${id}/action`, 'POST', { label, channel }),
  friends: (id: number) => jget<{ lists: { white: number[]; bless: number[]; gift: number[] }; chat: unknown[] }>(`/api/accounts/${id}/friends`),
  saveFriends: (id: number, lists: { white: number[]; bless: number[]; gift: number[] }, label?: string) =>
    jsend<{ ok: boolean }>(`/api/accounts/${id}/friends`, 'POST', { lists, label }),
  updateCheck: () => jget<{ current: string; remote: string | null; newer: boolean; message: string; faq: string; bbs: string }>('/api/update-check'),
  system: (id: number, action: string, seconds?: number) => jsend<{ ok: boolean; status: Status }>(`/api/accounts/${id}/system`, 'POST', { action, seconds }),
};