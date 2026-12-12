import { createHash, randomBytes, scrypt, timingSafeEqual } from 'node:crypto';
import express, { type Express, type Request, type RequestHandler, type Response } from 'express';
import { getDb, inImmediateTransaction } from './db.js';

type Role = 'admin' | 'user';
interface UserRow {
  id: number;
  username: string;
  role: Role;
  password_hash: string;
  disabled_at: number | null;
  created_at: number;
  last_login_at: number | null;
}

function publicUser(row: UserRow) {
  return { id: row.id, username: row.username, role: row.role, disabled: row.disabled_at !== null,
    createdAt: row.created_at, lastLoginAt: row.last_login_at };
}
function adminUser(row: UserRow) {
  const rowCount = getDb().prepare('SELECT count(*) AS count FROM accounts WHERE owner_user_id = ?').get(row.id) as { count: number };
  return { ...publicUser(row), accountCount: rowCount.count };
}

export interface WebSession {
  key: string;
  user: ReturnType<typeof publicUser>;
  expiresAt: number;
  remember: boolean;
}

interface AuthLifecycle {
  migrateLegacyAccounts(ownerId: number): void;
  initialized(): void;
  revokeSession(key: string): void;
  revokeUser(userId: number): void;
  disableUser(userId: number): void;
}

export class WebAuthError extends Error {
  constructor(readonly status: number, readonly code: string, message: string, readonly retryAfterSec?: number) {
    super(message);
  }
}

const COOKIE = 'qqhelp_session';
const WEEK = 604_800;
const MONTH = 2_592_000;
const WINDOW = 900;
const LIMIT = 5;
const HASH_OPTIONS = { N: 65536, r: 8, p: 1, maxmem: 128 * 1024 * 1024 };
const HASH_PREFIX = 'scrypt$1$65536$8$1';
const dummySalt = Buffer.alloc(16);
let hashesRunning = 0;

function derive(password: string, salt: Buffer): Promise<Buffer> {
  if (hashesRunning >= 2) throw new WebAuthError(429, 'RATE_LIMITED', '认证服务繁忙，请稍后重试。', 1);
  hashesRunning++;
  return new Promise<Buffer>((resolve, reject) => {
    scrypt(password, salt, 32, HASH_OPTIONS, (error, value) => error ? reject(error) : resolve(value));
  }).finally(() => { hashesRunning--; });
}

async function hashPassword(password: string) {
  const salt = randomBytes(16);
  return [HASH_PREFIX, salt.toString('hex'), (await derive(password, salt)).toString('hex')].join('$');
}

async function passwordMatches(password: string, hash?: string) {
  const parts = hash?.split('$');
  const valid = parts?.length === 7 && parts.slice(0, 5).join('$') === HASH_PREFIX
    && /^[0-9a-f]{32}$/.test(parts[5]) && /^[0-9a-f]{64}$/.test(parts[6]);
  const actual = await derive(password, valid ? Buffer.from(parts![5], 'hex') : dummySalt);
  const equal = timingSafeEqual(actual, valid ? Buffer.from(parts![6], 'hex') : Buffer.alloc(32));
  return Boolean(valid && equal);
}

function usernameOf(value: unknown): string {
  const name = typeof value === 'string' ? value.trim() : '';
  if (!/^[a-zA-Z0-9_-]{3,32}$/.test(name)) throw bad('用户名须为 3–32 个字母、数字、下划线或短横线。');
  return name;
}

function passwordOf(value: unknown, newPassword = true): string {
  if (typeof value !== 'string' || Buffer.byteLength(value) > 512
    || (newPassword && (!value.trim() || [...value].length < 8 || [...value].length > 128))) {
    throw bad('密码须为 8–128 个字符、最多 512 字节且不可全为空白。');
  }
  return value;
}

function bad(error: string) { return new WebAuthError(400, 'INVALID_INPUT', error); }
function unauthorized() { return new WebAuthError(401, 'UNAUTHORIZED', '请先登录网站。'); }
function forbidden() { return new WebAuthError(403, 'FORBIDDEN', '没有访问权限。'); }
function initialized() { return Boolean(getDb().prepare('SELECT 1 FROM users LIMIT 1').get()); }
function requireInitialized() {
  if (!initialized()) throw new WebAuthError(409, 'SETUP_REQUIRED', '请先初始化管理员。');
}
function requireUninitialized() {
  if (initialized()) throw new WebAuthError(409, 'SETUP_COMPLETE', '网站已经初始化。');
}
function allowRegistration() {
  const row = getDb().prepare('SELECT allow_registration FROM auth_settings WHERE id = 1').get();
  return row?.allow_registration === 1;
}
function userByName(name: string) {
  return getDb().prepare('SELECT * FROM users WHERE username_key = ?').get(name) as unknown as UserRow | undefined;
}
function userById(id: number) {
  return getDb().prepare('SELECT * FROM users WHERE id = ?').get(id) as unknown as UserRow | undefined;
}
function requireUser(id: number): UserRow {
  const user = userById(id);
  if (!user) throw new WebAuthError(404, 'USER_NOT_FOUND', '找不到该用户。');
  return user;
}
function nowSeconds() { return Math.floor(Date.now() / 1000); }

function bodyOf(req: Request): Record<string, unknown> {
  if (!req.body || typeof req.body !== 'object' || Array.isArray(req.body)) throw bad('请提交 JSON 对象。');
  return req.body as Record<string, unknown>;
}

function rememberOf(body: Record<string, unknown>) {
  if (body.rememberMe !== undefined && typeof body.rememberMe !== 'boolean') throw bad('记住登录值无效。');
  return body.rememberMe === true;
}

function insertUser(username: string, password: string, role: Role) {
  return getDb().prepare(`INSERT INTO users(username, username_key, password_hash, role, created_at)
    VALUES (?, ?, ?, ?, ?) RETURNING *`).get(username, username.toLowerCase(), password, role, nowSeconds()) as unknown as UserRow;
}

function tokenKey(req: Request) {
  const cookies = req.headers.cookie?.split(';') ?? [];
  const item = cookies.find(cookie => cookie.trim().startsWith(COOKIE + '='));
  const token = item?.trim().slice(COOKIE.length + 1);
  return token && /^[A-Za-z0-9_-]{43}$/.test(token) ? createHash('sha256').update(token).digest('hex') : undefined;
}

function deleteSession(key: string) {
  getDb().prepare('DELETE FROM web_sessions WHERE token_hash = ?').run(Buffer.from(key, 'hex'));
}

function deleteUserSessions(userId: number) {
  getDb().prepare('DELETE FROM web_sessions WHERE user_id = ?').run(userId);
}

type Bucket = readonly [scope: string, key: string];

function limited(retryAfterSec: number): never {
  throw new WebAuthError(429, 'RATE_LIMITED', '尝试次数过多，请稍后重试。', retryAfterSec);
}

function clearAttempts(buckets: readonly Bucket[]) {
  const statement = getDb().prepare('DELETE FROM auth_throttles WHERE scope = ? AND bucket_key = ?');
  for (const bucket of buckets) statement.run(...bucket);
}

/** Reserve before password verification so concurrent requests share the same limits. */
function reserveAttempts(buckets: readonly Bucket[], limit = LIMIT) {
  const database = getDb();
  const now = nowSeconds();
  inImmediateTransaction(() => {
    database.prepare('DELETE FROM auth_throttles WHERE window_end <= ?').run(now);
    const select = database.prepare('SELECT failures, window_end FROM auth_throttles WHERE scope = ? AND bucket_key = ?');
    const rows = buckets.map(bucket => select.get(...bucket) as { failures: number; window_end: number } | undefined);
    const retry = Math.max(0, ...rows.map(row => row && row.failures >= limit ? row.window_end - now : 0));
    if (retry) limited(retry);
    const save = database.prepare(`INSERT INTO auth_throttles(scope, bucket_key, failures, window_end)
      VALUES (?, ?, ?, ?) ON CONFLICT(scope, bucket_key) DO UPDATE SET
      failures = excluded.failures, window_end = excluded.window_end`);
    for (const [index, bucket] of buckets.entries()) {
      const row = rows[index];
      const failures = (row?.failures ?? 0) + 1;
      save.run(...bucket, failures, failures === limit ? now + WINDOW : row?.window_end ?? now + WINDOW);
    }
  });
}

export function readWebSession(key: string | undefined): WebSession | undefined {
  if (!key) return;
  const row = getDb().prepare('SELECT u.*, s.expires_at, s.remember FROM web_sessions s JOIN users u ON u.id = s.user_id WHERE s.token_hash = ?')
    .get(Buffer.from(key, 'hex')) as unknown as (UserRow & { expires_at: number; remember: number }) | undefined;
  if (!row) return;
  if (row.expires_at <= nowSeconds()) {
    deleteSession(key);
    return;
  }
  if (row.disabled_at === null) return { key, user: publicUser(row), expiresAt: row.expires_at, remember: row.remember === 1 };
}

function issueSession(user: UserRow, remember: boolean) {
  const token = randomBytes(32).toString('base64url');
  const expiresAt = nowSeconds() + (remember ? MONTH : WEEK);
  getDb().prepare('DELETE FROM web_sessions WHERE expires_at <= ?').run(nowSeconds());
  getDb().prepare('INSERT INTO web_sessions(token_hash,user_id,expires_at,remember) VALUES (?,?,?,?)')
    .run(createHash('sha256').update(token).digest(), user.id, expiresAt, Number(remember));
  return { token, expiresAt, remember, user: publicUser(user) };
}

type IssuedSession = ReturnType<typeof issueSession>;

export function sendWebError(res: Response, error: WebAuthError) {
  const retryAfterSec = error.retryAfterSec;
  if (retryAfterSec !== undefined) res.set('Retry-After', String(retryAfterSec));
  res.status(error.status).json({ ok: false, code: error.code, error: error.message,
    ...(retryAfterSec === undefined ? {} : { retryAfterSec }) });
}

function authHandler(fn: (req: Request, res: Response) => unknown): RequestHandler {
  return (req, res, next) => {
    Promise.resolve().then(() => fn(req, res)).catch(error => {
      if (error instanceof WebAuthError) sendWebError(res, error);
      else next(error);
    });
  };
}

function parseOrigin(input: string | undefined): string | undefined {
  if (!input) return;
  const url = new URL(input);
  if (!['http:', 'https:'].includes(url.protocol) || url.username || url.password || url.pathname !== '/'
    || url.search || url.hash) throw new Error('QQHELP_PUBLIC_ORIGIN 必须是 HTTP(S) origin。');
  return url.origin;
}

function updateLastLogin(id: number) {
  return getDb().prepare('UPDATE users SET last_login_at = ? WHERE id = ? RETURNING *')
    .get(nowSeconds(), id) as unknown as UserRow;
}

export function positiveId(value: unknown): number | undefined {
  if (typeof value !== 'string' || !/^[1-9][0-9]*$/.test(value)) return;
  const id = Number(value);
  return Number.isSafeInteger(id) ? id : undefined;
}

export function createWebAuth(app: Express, lifecycle: AuthLifecycle, env = process.env) {
  const origin = parseOrigin(env.QQHELP_PUBLIC_ORIGIN);
  const secureOnly = origin?.startsWith('https://') === true;
  const setupToken = env.QQHELP_SETUP_TOKEN;
  if (!initialized() && setupToken !== undefined && setupToken.length < 16) {
    throw new Error('QQHELP_SETUP_TOKEN 至少需要 16 个字符。');
  }
  const proxies = env.QQHELP_TRUST_PROXY?.split(',').map(value => value.trim()).filter(Boolean) ?? [];
  if (proxies.length > 0) app.set('trust proxy', proxies);

  function requireSecure(req: Request) {
    if (secureOnly && !req.secure) throw new WebAuthError(403, 'HTTPS_REQUIRED', '请通过配置的 HTTPS 地址访问。');
  }

  const writeGuard: RequestHandler = (req, res, next) => {
    try {
      requireSecure(req);
      if (req.method === 'GET' || req.method === 'HEAD' || req.method === 'OPTIONS') return next();
      const expected = origin ?? `${req.protocol}://${req.get('host')}`;
      if (req.get('origin') !== expected || req.get('sec-fetch-site') === 'cross-site') {
        throw new WebAuthError(403, 'INVALID_ORIGIN', '请求来源与站点不一致。');
      }
      if (!req.is('application/json')) {
        throw new WebAuthError(415, 'JSON_REQUIRED', '请使用 application/json。');
      }
      next();
    } catch (error) {
      if (error instanceof WebAuthError) sendWebError(res, error);
      else next(error);
    }
  };

  function readRequest(req: Request) {
    requireSecure(req);
    return readWebSession(tokenKey(req));
  }

  function requireRequest(req: Request, admin = false): WebSession {
    const session = readRequest(req);
    if (!session) throw unauthorized();
    if (admin && session.user.role !== 'admin') throw forbidden();
    return session;
  }

  const guard = (admin: boolean): RequestHandler => (req, res, next) => {
    try { requireRequest(req, admin); next(); }
    catch (error) { if (error instanceof WebAuthError) sendWebError(res, error); else next(error); }
  };

  function cookieOptions(req: Request) {
    return { httpOnly: true, sameSite: 'lax' as const, path: '/', secure: req.secure };
  }

  function sendSession(req: Request, res: Response, status: number, result: IssuedSession) {
    res.cookie(COOKIE, result.token, { ...cookieOptions(req), maxAge: (result.remember ? MONTH : WEEK) * 1000 });
    res.status(status).json({ ok: true, user: result.user, expiresAt: result.expiresAt, allowRegistration: allowRegistration() });
  }

  function bootstrap(name: string, secret: string) {
    requireUninitialized();
    const user = insertUser(name, secret, 'admin');
    getDb().prepare('UPDATE accounts SET owner_user_id = ? WHERE owner_user_id IS NULL').run(user.id);
    lifecycle.migrateLegacyAccounts(user.id);
    return user;
  }

  async function provisionEnvironmentAdmin() {
    if (initialized()) return;
    if (env.QQHELP_ADMIN_USER === undefined && env.QQHELP_ADMIN_PASS === undefined) return;
    const name = usernameOf(env.QQHELP_ADMIN_USER);
    const secret = await hashPassword(passwordOf(env.QQHELP_ADMIN_PASS));
    inImmediateTransaction(() => {
      if (!initialized()) bootstrap(name, secret);
    });
  }

  function revokeCurrent(key: string | undefined) {
    if (!key) return;
    deleteSession(key);
    lifecycle.revokeSession(key);
  }

  function mountPublic() {
    const json = express.json({ limit: '8kb' });
    const post = (path: string, fn: (req: Request, res: Response) => unknown) =>
      app.post('/api/auth/' + path, writeGuard, json, authHandler(fn));

    app.get('/api/auth/status', authHandler((req, res) => {
      const ready = initialized();
      const session = readRequest(req);
      res.json({ ok: true, initialized: ready, setupRequired: !ready, allowRegistration: ready && allowRegistration(),
        setupTokenRequired: !ready && setupToken !== undefined, user: session?.user ?? null, expiresAt: session?.expiresAt ?? null });
    }));
    post('setup', async (req, res) => {
      requireUninitialized();
      const body = bodyOf(req);
      const buckets = [['setup', req.ip ?? 'unknown']] as const;
      reserveAttempts(buckets);
      if (setupToken !== undefined) {
        const supplied = typeof body.setupToken === 'string' ? body.setupToken : '';
        const digest = (value: string) => createHash('sha256').update(value).digest();
        if (!timingSafeEqual(digest(supplied), digest(setupToken))) {
          throw new WebAuthError(403, 'SETUP_TOKEN_INVALID', '初始化令牌无效。');
        }
      }
      const name = usernameOf(body.username);
      const remember = rememberOf(body);
      const secret = await hashPassword(passwordOf(body.password));
      const result = inImmediateTransaction(() => issueSession(updateLastLogin(bootstrap(name, secret).id), remember));
      lifecycle.initialized();
      sendSession(req, res, 201, result);
    });
    post('register', async (req, res) => {
      requireInitialized();
      const checkRegistration = () => {
        if (!allowRegistration()) throw new WebAuthError(403, 'REGISTRATION_DISABLED', '本站未开放自助注册。');
      };
      checkRegistration();
      const body = bodyOf(req);
      const name = usernameOf(body.username);
      const remember = rememberOf(body);
      reserveAttempts([['register', req.ip ?? 'unknown']], 20);
      const secret = await hashPassword(passwordOf(body.password));
      const oldKey = tokenKey(req);
      const result = inImmediateTransaction(() => {
        checkRegistration();
        if (userByName(name.toLowerCase())) throw new WebAuthError(409, 'USERNAME_TAKEN', '用户名已被使用。');
        if (oldKey) deleteSession(oldKey);
        return issueSession(updateLastLogin(insertUser(name, secret, 'user').id), remember);
      });
      if (oldKey) lifecycle.revokeSession(oldKey);
      sendSession(req, res, 201, result);
    });
    post('login', async (req, res) => {
      requireInitialized();
      const body = bodyOf(req);
      const name = usernameOf(body.username).toLowerCase();
      const remember = rememberOf(body);
      const password = passwordOf(body.password, false);
      const buckets = [['login-ip', req.ip ?? 'unknown'], ['login-user', name]] as const;
      reserveAttempts(buckets);
      const user = userByName(name);
      const matches = await passwordMatches(password, user?.password_hash);
      const oldKey = tokenKey(req);
      const result = inImmediateTransaction(() => {
        const current = userByName(name);
        if (!matches || !current || current.id !== user?.id || current.password_hash !== user.password_hash) {
          throw new WebAuthError(401, 'INVALID_CREDENTIALS', '用户名或密码错误。');
        }
        if (current.disabled_at !== null) throw new WebAuthError(403, 'USER_DISABLED', '该用户已被管理员禁用。');
        clearAttempts(buckets);
        if (oldKey) deleteSession(oldKey);
        return issueSession(updateLastLogin(current.id), remember);
      });
      if (oldKey) lifecycle.revokeSession(oldKey);
      sendSession(req, res, 200, result);
    });
    post('logout', (req, res) => {
      revokeCurrent(tokenKey(req));
      res.clearCookie(COOKIE, cookieOptions(req)).json({ ok: true });
    });
  }

  function mountPrivate() {
    app.get('/api/auth/me', authHandler((req, res) => {
      const { user, expiresAt } = requireRequest(req);
      res.json({ ok: true, user, expiresAt, allowRegistration: allowRegistration() });
    }));
    app.post('/api/auth/password', authHandler(async (req, res) => {
      const session = requireRequest(req);
      const body = bodyOf(req);
      const nextPassword = passwordOf(body.newPassword);
      const password = passwordOf(body.currentPassword, false);
      const buckets = [['password', String(session.user.id)]] as const;
      const user = requireUser(session.user.id);
      reserveAttempts(buckets);
      const matches = await passwordMatches(password, user.password_hash);
      if (!matches) throw new WebAuthError(400, 'INVALID_CURRENT_PASSWORD', '当前密码不正确。');
      const secret = await hashPassword(nextPassword);
      const result = inImmediateTransaction(() => {
        requireRequest(req);
        const current = requireUser(user.id);
        if (current.password_hash !== user.password_hash) throw unauthorized();
        getDb().prepare('UPDATE users SET password_hash = ? WHERE id = ?').run(secret, user.id);
        deleteUserSessions(user.id);
        clearAttempts(buckets);
        return issueSession(current, session.remember);
      });
      lifecycle.revokeUser(user.id);
      sendSession(req, res, 200, result);
    }));

    app.use('/api/admin', guard(true));
    app.get('/api/admin/users', authHandler((req, res) => {
      const after = req.query.after === undefined || req.query.after === '0' ? 0 : positiveId(req.query.after);
      const limit = req.query.limit === undefined ? 50 : positiveId(req.query.limit);
      if (after === undefined || limit === undefined || limit > 100) throw bad('分页参数无效。');
      const rows = getDb().prepare(`SELECT u.*, (SELECT count(*) FROM accounts a WHERE a.owner_user_id = u.id) AS account_count
        FROM users u WHERE u.id > ? ORDER BY u.id LIMIT ?`).all(after, limit + 1) as unknown as Array<UserRow & { account_count: number }>;
      const users = rows.slice(0, limit).map(row => ({ ...publicUser(row), accountCount: row.account_count }));
      res.json({ ok: true, users, nextAfter: rows.length > limit ? users.at(-1)!.id : null, allowRegistration: allowRegistration() });
    }));
    app.patch('/api/admin/users/:id', authHandler((req, res) => {
      const id = positiveId(req.params.id);
      const body = bodyOf(req);
      const { disabled, role } = body;
      if (!id || (disabled === undefined && role === undefined) || (disabled !== undefined && typeof disabled !== 'boolean')
        || (role !== undefined && role !== 'admin' && role !== 'user')
        || Object.keys(body).some(key => key !== 'disabled' && key !== 'role')) throw bad('用户修改参数无效。');
      const actor = requireRequest(req, true).user.id;
      const updated = inImmediateTransaction(() => {
        const user = requireUser(id);
        if (actor === id && (disabled === true || role === 'user')) {
          throw new WebAuthError(400, 'SELF_LOCKOUT_FORBIDDEN', '不能禁用自己或取消自己的管理员权限。');
        }
        if (user.role === 'admin' && user.disabled_at === null && (disabled === true || role === 'user')
          && !getDb().prepare("SELECT 1 FROM users WHERE role = 'admin' AND disabled_at IS NULL AND id <> ?").get(id)) {
          throw new WebAuthError(400, 'LAST_ADMIN_PROTECTED', '站点必须保留一位启用的管理员。');
        }
        const disabledAt = disabled === undefined ? user.disabled_at : disabled ? user.disabled_at ?? nowSeconds() : null;
        const row = getDb().prepare('UPDATE users SET disabled_at = ?, role = ? WHERE id = ? RETURNING *')
          .get(disabledAt, role ?? user.role, id) as unknown as UserRow;
        if (disabled === true) deleteUserSessions(id);
        return adminUser(row);
      });
      if (disabled === true) {
        lifecycle.revokeUser(id);
        lifecycle.disableUser(id);
      }
      res.json({ ok: true, user: updated });
    }));
    app.post('/api/admin/users/:id/reset-password', authHandler(async (req, res) => {
      const id = positiveId(req.params.id);
      if (!id) throw bad('用户 ID 无效。');
      requireUser(id);
      const secret = await hashPassword(passwordOf(bodyOf(req).newPassword));
      const user = inImmediateTransaction(() => {
        requireRequest(req, true);
        requireUser(id);
        const updated = getDb().prepare('UPDATE users SET password_hash = ? WHERE id = ? RETURNING *')
          .get(secret, id) as unknown as UserRow;
        deleteUserSessions(id);
        return adminUser(updated);
      });
      if (tokenKey(req) && !readWebSession(tokenKey(req))) res.clearCookie(COOKIE, cookieOptions(req));
      lifecycle.revokeUser(id);
      res.json({ ok: true, user });
    }));
    app.get('/api/admin/settings', (_req, res) => res.json({ ok: true, allowRegistration: allowRegistration() }));
    app.put('/api/admin/settings', authHandler((req, res) => {
      const { allowRegistration: allow } = bodyOf(req);
      if (typeof allow !== 'boolean') throw bad('注册开关须为布尔值。');
      getDb().prepare('UPDATE auth_settings SET allow_registration = ? WHERE id = 1').run(Number(allow));
      res.json({ ok: true, allowRegistration: allow });
    }));
  }

  return { provisionEnvironmentAdmin, mountPublic, mountPrivate, requireRequest, requireLogin: guard(false),
    requireAdmin: guard(true), writeGuard };
}
