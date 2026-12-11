import { getAccountById, loadOptions, saveOptions } from '../db.js';

interface Entry { value: unknown; expires: number }
interface Scope { entries: Map<string, Entry>; saveAfter?: number }
interface Session { accountId?: number; scopes: Map<string, Scope> }

const sessions = new WeakMap<object, Session>();

// The server attaches storage to a fresh CGI session before creating its worker.
export function attachActivityCache(cgi: object, accountId: number) {
  sessions.set(cgi, { accountId, scopes: new Map() });
}

function activityCacheScope(cgi: object, qq: string, uid: string, plugin: string) {
  let session = sessions.get(cgi);
  if (!session) {
    session = { scopes: new Map() };
    sessions.set(cgi, session);
  }
  const section = 'sharkActivityCache:' + JSON.stringify([qq, uid, plugin]);
  let scope = session.scopes.get(section);
  if (!scope) {
    const entries = new Map<string, Entry>();
    if (session.accountId !== undefined) {
      const saved = loadOptions(session.accountId, section, { entries: [] as [string, Entry][] });
      for (const row of saved.entries) {
        if (Array.isArray(row) && typeof row[0] === 'string' && Number.isFinite(row[1]?.expires)) {
          entries.set(row[0], row[1]);
        }
      }
    }
    scope = { entries };
    session.scopes.set(section, scope);
  }
  return scope;
}

// onTick returns the snapshot strictly after the first change's ten-second deadline.
export function flushActivityCache(cgi: object, now: number) {
  const session = sessions.get(cgi);
  if (session?.accountId === undefined) return;
  for (const [section, scope] of session.scopes) {
    if (scope.saveAfter === undefined || now <= scope.saveAfter) continue;
    if (getAccountById(session.accountId)) {
      saveOptions(session.accountId, section, { entries: Array.from(scope.entries) });
    }
    scope.saveAfter = undefined;
  }
}

export function activityCache(cgi: object, qq: string, uid: string, plugin: string, clock: () => number) {
  const scope = activityCacheScope(cgi, qq, uid, plugin);
  return {
    get(key: string) {
      const entry = scope.entries.get(key);
      return entry && clock() < entry.expires ? entry.value : undefined;
    },
    set(key: string, value: unknown, until: string | number, offset = 0) {
      // The 6.2.7 host ignores numeric deadlines supplied by some activity scripts.
      if (typeof until !== 'string') return;
      const now = clock();
      const date = new Date((now + 28800) * 1000);
      const dayStart = Math.floor((now + 28800) / 86400) * 86400 - 28800;
      let expires = dayStart + 86400;
      if (until === 'now') expires = now;
      else if (until === 'forever') {
        date.setUTCFullYear(date.getUTCFullYear() + 10);
        expires = date.getTime() / 1000 - 28800;
      } else if (until === 'next_thursday' || until === 'next_tuesday') {
        const weekday = until === 'next_tuesday' ? 2 : 4;
        expires = dayStart + ((weekday - date.getUTCDay() + 7) % 7 || 7) * 86400;
      }
      scope.entries.set(key, { value, expires: expires + offset });
      scope.saveAfter ??= now + 10;
    },
  };
}
