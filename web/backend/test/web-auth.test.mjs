import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { once } from 'node:events';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import express from 'express';
import { openDb, upsertAccount } from '../src/db.ts';
import { createWebAuth } from '../src/webAuth.ts';

const password = 'example-pass';
const nextPassword = 'example-new-pass';
const credentials = { username: 'Root_Admin', password };

async function fixture(t, env = {}) {
  const path = mkdtempSync(join(tmpdir(), 'qqhelp-web-auth-'));
  let db = openDb(path);
  const revoked = [];
  const lifecycle = {
    migrateLegacyAccounts() {}, initialized() {},
    revokeSession(key) { revoked.push(key); },
    revokeUser(id) { revoked.push(id); },
    disableUser(id) { revoked.push(['disable', id]); },
  };
  const servers = new Set();
  async function start(config = env) {
    const app = express();
    app.get('/api/health', (_req, res) => res.json({ ok: true }));
    app.use('/api', (_req, res, next) => { res.set('Cache-Control', 'no-store'); next(); });
    const auth = createWebAuth(app, lifecycle, config);
    await auth.provisionEnvironmentAdmin();
    auth.mountPublic();
    app.use('/api', auth.requireLogin, auth.writeGuard, express.json());
    auth.mountPrivate();
    app.get('/api/accounts', (_req, res) => res.json([]));
    const server = app.listen(0, '127.0.0.1');
    servers.add(server);
    await once(server, 'listening');
    const origin = 'http://127.0.0.1:' + server.address().port;
    return async (route, method = 'GET', body, cookie, overrides = {}) => {
      const headers = { ...(method === 'GET' ? {} : { Origin: origin, 'Content-Type': 'application/json' }),
        ...(cookie ? { Cookie: cookie } : {}), ...overrides };
      for (const [key, value] of Object.entries(headers)) if (value === null) delete headers[key];
      const response = await fetch(origin + '/api/' + route, { method, headers,
        body: method === 'GET' ? undefined : JSON.stringify(body ?? {}) });
      const json = await response.json();
      const cookieHeader = response.headers.get('set-cookie') ?? '';
      return { status: response.status, json, cookie: cookieHeader.split(';')[0], cookieHeader, headers: response.headers };
    };
  }
  async function stop() {
    await Promise.all([...servers].map(server => new Promise(resolve => {
      server.close(resolve);
      server.closeAllConnections();
    })));
    servers.clear();
  }
  t.after(async () => {
    await stop();
    db.close();
    rmSync(path, { recursive: true, force: true });
  });
  return { start, revoked, db: () => db, async restart() {
    await stop();
    db.close();
    db = openDb(path);
    return start();
  } };
}

test('首次引导原子迁移账号，验证初始化、Cookie、注册和管理员管理契约', async t => {
  const f = await fixture(t);
  const legacy = upsertAccount('10000', '旧账号', 0, '');
  const api = await f.start();
  assert.deepEqual((await api('health')).json, { ok: true });
  assert.deepEqual((await api('auth/status')).json, {
    ok: true, initialized: false, setupRequired: true, allowRegistration: false,
    setupTokenRequired: false, user: null, expiresAt: null,
  });
  assert.equal((await api('accounts')).status, 401);
  for (const route of ['login', 'register']) {
    const result = await api('auth/' + route, 'POST', credentials);
    assert.equal(result.status, 409);
    assert.equal(result.json.code, 'SETUP_REQUIRED');
  }
  const results = await Promise.all([
    api('auth/setup', 'POST', credentials),
    api('auth/setup', 'POST', { ...credentials, username: 'Other_Admin' }),
  ]);
  const [admin] = results.filter(value => value.status === 201);
  assert.equal(results.filter(value => value.status === 201).length, 1);
  assert.equal(results.find(value => value.status === 409).json.code, 'SETUP_COMPLETE');
  assert.equal((await api('auth/setup', 'POST', credentials)).json.code, 'SETUP_COMPLETE');
  assert.equal(admin.json.user.role, 'admin');
  assert.equal(admin.json.allowRegistration, true);
  assert.match(admin.cookieHeader, /Max-Age=604800/);
  assert.match(admin.cookieHeader, /Path=\/.*HttpOnly.*SameSite=Lax/);
  assert.doesNotMatch(admin.cookieHeader, /;\s*Secure/);
  assert.equal(f.db().prepare('SELECT owner_user_id FROM accounts WHERE id = ?').get(legacy.id).owner_user_id, admin.json.user.id);
  assert.throws(() => upsertAccount('10001', '无归属', 0, ''), /owner required/);
  const tokens = f.db().prepare('SELECT token_hash FROM web_sessions').all();
  assert.equal(tokens.length, 1);
  assert.deepEqual(Buffer.from(tokens[0].token_hash), createHash('sha256').update(admin.cookie.split('=')[1]).digest());
  const hash = f.db().prepare('SELECT password_hash FROM users').get().password_hash;
  assert.match(hash, /^scrypt\$1\$65536\$8\$1\$[a-f\d]{32}\$[a-f\d]{64}$/);
  const me = await api('auth/me', 'GET', undefined, admin.cookie);
  assert.deepEqual(me.json, { ...admin.json, allowRegistration: true });
  assert.equal(me.headers.get('cache-control'), 'no-store');
  assert.equal((await api('auth/status', 'GET', undefined, admin.cookie)).json.setupRequired, false);

  assert.equal((await api('admin/settings', 'PUT', { allowRegistration: false }, admin.cookie)).json.allowRegistration, false);
  const userCredentials = { username: 'Alice', password };
  assert.equal((await api('auth/register', 'POST', userCredentials)).json.code, 'REGISTRATION_DISABLED');
  assert.equal((await api('admin/settings', 'PUT', { allowRegistration: true }, admin.cookie)).json.allowRegistration, true);
  const registered = await api('auth/register', 'POST', { ...userCredentials, role: 'admin', rememberMe: true });
  assert.equal(registered.status, 201);
  assert.equal(registered.json.user.role, 'user');
  assert.equal(registered.json.allowRegistration, true);
  assert.match(registered.cookieHeader, /Max-Age=2592000/);
  assert.equal((await api('auth/register', 'POST', { ...userCredentials, username: ' aLiCe ' })).json.code, 'USERNAME_TAKEN');
  for (const input of [{ username: 'alice.dot' }, { password: 'short' }, { password: ' '.repeat(9) },
    { password: '😀'.repeat(129) }, { rememberMe: 'true' }]) {
    assert.equal((await api('auth/register', 'POST', { ...userCredentials, ...input })).status, 400);
  }
  assert.equal((await api('admin/settings', 'GET', undefined, registered.cookie)).json.code, 'FORBIDDEN');
  const first = await api('admin/users?limit=1', 'GET', undefined, admin.cookie);
  assert.equal(first.json.nextAfter, admin.json.user.id);
  assert.equal(first.json.users[0].accountCount, 1);
  assert.ok(first.json.users[0].lastLoginAt > 0);
  assert.equal(first.json.allowRegistration, true);
  const second = await api('admin/users?after=' + first.json.nextAfter, 'GET', undefined, admin.cookie);
  assert.equal(second.json.nextAfter, null);
  assert.equal(second.json.users[0].accountCount, 0);
  assert.equal(Object.hasOwn(second.json.users[0], 'qq'), false);
  for (const input of [{ role: 'user' }, { disabled: true }]) {
    const result = await api('admin/users/' + admin.json.user.id, 'PATCH', input, admin.cookie);
    assert.equal(result.status, 400);
    assert.equal(result.json.code, 'SELF_LOCKOUT_FORBIDDEN');
  }
  assert.deepEqual((await api('auth/logout', 'POST')).json, { ok: true });
});

test('环境预置只在空库生效，改密、禁用、重置和过期会吊销旧会话', async t => {
  const env = { QQHELP_ADMIN_USER: credentials.username, QQHELP_ADMIN_PASS: password };
  const f = await fixture(t, env);
  await assert.rejects(f.start({ QQHELP_ADMIN_USER: 'test' }), /密码/);
  await assert.rejects(f.start({ ...env, QQHELP_ADMIN_PASS: 'short' }), /密码/);
  const api = await f.start();
  const admin = await api('auth/login', 'POST', credentials);
  const second = await api('auth/login', 'POST', { ...credentials, rememberMe: true });
  assert.equal(admin.status, 200);
  assert.equal(admin.json.allowRegistration, true);
  const wrong = await api('auth/password', 'POST', { currentPassword: 'wrong', newPassword: nextPassword }, admin.cookie);
  assert.equal(wrong.status, 400);
  assert.equal(wrong.json.code, 'INVALID_CURRENT_PASSWORD');
  assert.equal((await api('auth/me', 'GET', undefined, admin.cookie)).status, 200);
  const updated = await api('auth/password', 'POST', { currentPassword: password, newPassword: nextPassword }, admin.cookie);
  assert.equal(updated.status, 200);
  assert.equal(updated.json.allowRegistration, true);
  assert.notEqual(updated.cookie, admin.cookie);
  const restarted = await f.restart();
  for (const cookie of [admin.cookie, second.cookie]) assert.equal((await restarted('auth/me', 'GET', undefined, cookie)).status, 401);
  assert.equal((await restarted('auth/me', 'GET', undefined, updated.cookie)).json.expiresAt, updated.json.expiresAt);
  assert.equal((await restarted('auth/login', 'POST', credentials)).json.code, 'INVALID_CREDENTIALS');
  const valid = await restarted('auth/login', 'POST', { ...credentials, password: nextPassword });
  assert.equal(valid.status, 200);
  const user = await restarted('auth/register', 'POST', { username: 'Alice', password });
  const id = user.json.user.id;
  const disabled = await restarted('admin/users/' + id, 'PATCH', { disabled: true }, valid.cookie);
  assert.equal(disabled.json.user.disabled, true);
  assert.equal(disabled.json.user.accountCount, 0);
  assert.ok(f.revoked.some(value => Array.isArray(value) && value[1] === id));
  assert.equal((await restarted('auth/me', 'GET', undefined, user.cookie)).status, 401);
  const unknown = await restarted('auth/login', 'POST', { username: 'unknown', password });
  const wrongDisabled = await restarted('auth/login', 'POST', { username: 'Alice', password: 'wrong' });
  assert.deepEqual(unknown.json, wrongDisabled.json);
  const correctDisabled = await restarted('auth/login', 'POST', { username: 'Alice', password });
  assert.equal(correctDisabled.status, 403);
  assert.equal(correctDisabled.json.code, 'USER_DISABLED');
  await restarted('admin/users/' + id, 'PATCH', { disabled: false }, valid.cookie);
  const again = await restarted('auth/login', 'POST', { username: 'Alice', password });
  assert.equal(again.status, 200);
  const reset = await restarted('admin/users/' + id + '/reset-password', 'POST', { newPassword: nextPassword }, valid.cookie);
  assert.equal(reset.status, 200);
  assert.equal(reset.json.user.accountCount, 0);
  assert.equal((await restarted('auth/me', 'GET', undefined, again.cookie)).status, 401);
  const renewed = await restarted('auth/login', 'POST', { username: 'Alice', password: nextPassword });
  assert.equal(renewed.status, 200);
  f.db().prepare('UPDATE web_sessions SET expires_at = 0 WHERE user_id = ?').run(id);
  assert.equal((await restarted('auth/me', 'GET', undefined, renewed.cookie)).status, 401);
  assert.equal(f.db().prepare('SELECT count(*) AS count FROM web_sessions WHERE user_id = ?').get(id).count, 0);
});

test('初始化令牌、同源 JSON、可信代理与登录失败频控', async t => {
  const setupToken = 'example-setup-token';
  const f = await fixture(t, { QQHELP_SETUP_TOKEN: setupToken });
  const api = await f.start();
  assert.equal((await api('auth/status')).json.setupTokenRequired, true);
  for (const headers of [{ Origin: null }, { Origin: 'null' }, { Origin: 'https://other.example' },
    { 'Sec-Fetch-Site': 'cross-site' }]) {
    assert.equal((await api('auth/setup', 'POST', credentials, undefined, headers)).json.code, 'INVALID_ORIGIN');
  }
  assert.equal((await api('auth/setup', 'POST', credentials, undefined, { 'Content-Type': 'text/plain' })).status, 415);
  assert.equal((await api('auth/setup', 'POST', { ...credentials, setupToken: 'wrong' })).json.code, 'SETUP_TOKEN_INVALID');
  assert.equal((await api('auth/setup', 'POST', { ...credentials, setupToken })).status, 201);
  for (let count = 0; count < 5; count++) {
    const result = await api('auth/login', 'POST', { ...credentials, password: 'wrong' }, undefined, {
      'X-Forwarded-For': '192.0.2.' + (count + 1),
    });
    assert.equal(result.status, 401);
  }
  const limited = await api('auth/login', 'POST', credentials);
  assert.equal(limited.status, 429);
  assert.ok(limited.json.retryAfterSec > 0);
  assert.equal(limited.headers.get('retry-after'), String(limited.json.retryAfterSec));
  f.db().exec('UPDATE auth_throttles SET window_end = 0');
  const local = await api('auth/login', 'POST', credentials, undefined, { 'X-Forwarded-Proto': 'https' });
  assert.equal(local.status, 200);
  assert.doesNotMatch(local.cookieHeader, /;\s*Secure/);
  const proxied = await f.start({ QQHELP_TRUST_PROXY: 'loopback', QQHELP_PUBLIC_ORIGIN: 'https://qq.example' });
  assert.equal((await proxied('auth/status')).json.code, 'HTTPS_REQUIRED');
  const secure = await proxied('auth/login', 'POST', credentials, undefined, {
    Origin: 'https://qq.example', 'X-Forwarded-Proto': 'https', 'X-Forwarded-For': '192.0.2.1',
  });
  assert.equal(secure.status, 200);
  assert.match(secure.cookieHeader, /;\s*Secure/);
});
