import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import { mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { DatabaseSync } from 'node:sqlite';
import test from 'node:test';
import { fileURLToPath, pathToFileURL } from 'node:url';
import { decryptSharkAuth } from '../src/qq/authStore.ts';

const password = 'example-password';
const loginOptions = { autoWorkAfterLogin: false, loginFarm: true, loginRanch: false };

function legacyDiskAccount(data, qq) {
  mkdirSync(join(data, 'accounts', qq), { recursive: true });
  writeFileSync(join(data, 'accounts', qq, 'account.json'), JSON.stringify({ account: qq, nickname: 'Legacy ' + qq }));
}

function fixture(t) {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelp-web-isolation-'));
  const file = join(directory, 'qqhelper.db');
  const legacy = new DatabaseSync(file);
  legacy.exec("CREATE TABLE accounts (id INTEGER PRIMARY KEY AUTOINCREMENT, qq TEXT NOT NULL UNIQUE, nickname TEXT NOT NULL, remember INTEGER NOT NULL DEFAULT 0, cookie TEXT NOT NULL DEFAULT '', created_at TEXT NOT NULL DEFAULT (datetime('now')))");
  legacy.exec("INSERT INTO accounts (qq,nickname) VALUES ('900001','Legacy SQLite')");
  legacy.exec("CREATE TABLE settings (account_id INTEGER, section TEXT, value TEXT, PRIMARY KEY(account_id,section))");
  legacy.prepare("INSERT INTO settings VALUES (1,'global',?)").run(JSON.stringify({ bossKey: 'Ctrl+F12' }));
  legacy.exec("CREATE TABLE logs (id INTEGER PRIMARY KEY AUTOINCREMENT, account_id INTEGER NOT NULL, channel TEXT NOT NULL, ts TEXT NOT NULL DEFAULT (datetime('now')), text TEXT NOT NULL)");
  legacy.exec("INSERT INTO logs (account_id,channel,text) VALUES (1,'system','Legacy history')");
  legacy.close();
  legacyDiskAccount(directory, '900005');

  const preload = join(directory, 'offline.mjs');
  writeFileSync(preload, String.raw`
import net from 'node:net';
import https from 'node:https';
import { EventEmitter } from 'node:events';
import { Readable } from 'node:stream';
import { syncBuiltinESMExports } from 'node:module';
let releaseQr;
process.on('message', message => { if (message === 'release-qr') releaseQr?.(); });
https.request = (url, options, callback) => {
  const request = new EventEmitter();
  request.setTimeout = request.write = () => request;
  request.destroy = error => request.emit('error', error);
  request.end = () => {
    const path = url.pathname;
    const headers = { date: new Date().toUTCString() };
    let body = Buffer.alloc(0);
    let status = 200;
    if (path.endsWith('/ptqrshow')) {
      headers['set-cookie'] = ['qrsig=fixture-signature'];
      body = Buffer.from('89504e470d0a1a0a', 'hex');
    } else if (path.endsWith('/ptqrlogin')) {
      body = Buffer.from("ptuiCB('0','','auth://tauth.qq.com/?openid=900004&access_token=fixture-qr','0','','');");
    } else if (path.endsWith('/cgi_farm_index')) {
      const qq = /(?:^|; )openid=(\d+)(?:;|$)/.exec(options.headers.Cookie ?? '')?.[1] ?? '900001';
      body = Buffer.from(JSON.stringify({ ecode: 0, user: { uinLogin: qq, uId: '77' + qq, nick: 'Fixture ' + qq } }));
    } else if (!path.endsWith('/xlogin') && options.method !== 'HEAD') {
      status = 404;
    }
    const send = () => callback(Object.assign(Readable.from([body]), { statusCode: status, headers }));
    if (path.endsWith('/cgi_farm_index') && (options.headers.Cookie ?? '').includes('token=fixture-qr')) {
      releaseQr = send;
      process.send('qr-in-flight');
    } else {
      queueMicrotask(send);
    }
  };
  return request;
};
syncBuiltinESMExports();
const listen = net.Server.prototype.listen;
net.Server.prototype.listen = function(port, ...args) {
  if (typeof port !== 'number') return listen.call(this, port, ...args);
  this.once('listening', () => process.send(this.address().port));
  return listen.call(this, 0, '127.0.0.1', ...args);
};
`);
  let child;
  async function stop() {
    if (!child || child.exitCode !== null || child.signalCode !== null) return;
    const exited = once(child, 'exit', { signal: AbortSignal.timeout(3_000) });
    child.kill();
    await exited;
  }
  t.after(async () => {
    await stop();
    rmSync(directory, { recursive: true, force: true });
  });
  async function start() {
    let diagnostics = '';
    child = spawn(process.execPath, ['--import', 'tsx', '--import', pathToFileURL(preload).href, 'src/server.ts'], {
      cwd: fileURLToPath(new URL('../', import.meta.url)),
      env: { ...process.env, PORT: '0', QQHELPER_DATA: directory, QQHELPER_DESKTOP_ROOT: '',
        QQHELP_ADMIN_USER: 'FixtureAdmin', QQHELP_ADMIN_PASS: password, QQHELP_PUBLIC_ORIGIN: '' },
      stdio: ['ignore', 'ignore', 'pipe', 'ipc'],
    });
    child.stderr.on('data', bytes => { diagnostics += bytes; });
    const [port] = await Promise.race([
      once(child, 'message', { signal: AbortSignal.timeout(12_000) }),
      once(child, 'exit').then(([code]) => { throw new Error('测试服务退出 ' + code + '\n' + diagnostics); }),
    ]);
    const origin = 'http://127.0.0.1:' + port;
    async function raw(path, cookie, method = 'GET', body) {
      return fetch(origin + '/api/' + path, {
        signal: AbortSignal.timeout(8_000), method,
        headers: { ...(cookie ? { Cookie: cookie } : {}),
          ...(method === 'GET' || method === 'HEAD' ? {} : { Origin: origin, 'Content-Type': 'application/json' }) },
        body: method === 'GET' || method === 'HEAD' ? undefined : JSON.stringify(body ?? {}),
      });
    }
    async function api(...args) {
      const response = await raw(...args);
      return { status: response.status, json: await response.json(),
        cookie: response.headers.get('set-cookie')?.split(';')[0] };
    }
    const login = (username, mode = 'login') => api('auth/' + mode, undefined, 'POST', { username, password });
    return { raw, api, login };
  }
  return { start, stop, file, directory,
    onQrHeld: () => once(child, 'message', { signal: AbortSignal.timeout(6_000) }),
    releaseQr() { child.send('release-qr'); } };
}

async function stream(raw, cookie, query = '') {
  const response = await raw('events' + query, cookie);
  assert.equal(response.status, 200);
  assert.match(response.headers.get('content-type'), /^text\/event-stream/);
  const reader = response.body.pipeThrough(new TextDecoderStream()).getReader();
  let buffer = '';
  return {
    async until(predicate) {
      while (true) {
        const { value, done } = await reader.read();
        if (done) return buffer;
        buffer += value;
        if (predicate(buffer)) return buffer;
      }
    },
    close: () => reader.cancel(),
  };
}

test('真实 API 隔离账号路由、选项、持久日志与 SSE，登出与禁用各自生效', async t => {
  const f = fixture(t);
  const { api, raw, login } = await f.start();
  assert.deepEqual((await api('health')).json, { ok: true });
  for (const route of ['health', 'auth/status']) assert.equal((await raw(route, undefined, 'HEAD')).status, 401);
  for (const route of ['accounts', 'gamedata', 'events', 'unknown']) assert.equal((await api(route)).status, 401);
  const admin = await login('FixtureAdmin');
  const alice = await login('Alice', 'register');
  const bob = await login('Bob', 'register');
  for (const result of [admin, alice, bob]) assert.ok(result.cookie, JSON.stringify(result.json));
  const imports = [alice, bob].map((user, index) => api('accounts/import-auth', user.cookie, 'POST', {
    openid: index === 0 ? '900002' : '900003', token: 'example-private-token-' + index, loginOptions,
  }));
  const [a, b] = (await Promise.all(imports)).map(result => {
    assert.equal(result.status, 200, JSON.stringify(result.json));
    assert.doesNotMatch(JSON.stringify(result.json), /example-private-token/);
    return result.json.account.id;
  });
  assert.deepEqual((await api('accounts', admin.cookie)).json.map(row => row.qq), ['900001', '900005']);
  assert.deepEqual((await api('accounts', alice.cookie)).json.map(row => row.id), [a]);
  assert.deepEqual((await api('accounts', bob.cookie)).json.map(row => row.id), [b]);
  assert.equal((await api('accounts/1', admin.cookie)).json.options.global.bossKey, 'Ctrl+F12');
  assert.equal((await api('accounts/1/log/history', admin.cookie)).json.rows[0].text, 'Legacy history');
  const serverSource = readFileSync(new URL('../src/server.ts', import.meta.url), 'utf8');
  const accountRoutes = [...serverSource.matchAll(/^accountRoutes\.(get|post|put|delete)\('(\/:id[^']*)'/gm)];
  assert.ok(accountRoutes.length >= 64);
  for (const [, method, route] of accountRoutes) {
    const suffix = route.replaceAll(/:[a-zA-Z]+/g, 'test');
    const path = 'accounts/' + a + suffix.slice('/test'.length);
    assert.equal((await api(path, bob.cookie, method.toUpperCase())).status, 404, method + ' ' + path);
  }
  for (const query of ['0', '-1', '1.5', '1e5', 'abc', '9007199254740992']) {
    assert.equal((await api('accounts/' + query, alice.cookie)).status, 404);
  }
  assert.equal((await api('accounts/' + a, admin.cookie)).status, 404);
  assert.equal((await api('accounts/1/log/desktop?channel=farm', alice.cookie)).status, 403);
  assert.equal((await api('accounts/' + a + '/log/desktop?channel=farm', admin.cookie)).status, 404);
  assert.equal((await api('rea/coverage', alice.cookie)).status, 403);
  const qqAuthorization = await api('accounts/1/friend-chat', admin.cookie, 'POST');
  assert.equal(qqAuthorization.status, 409);
  assert.equal(qqAuthorization.json.code, 'QQ_AUTH_REQUIRED');
  assert.equal((await api('auth/me', admin.cookie)).status, 200);
  assert.equal((await api('events?account=' + a, bob.cookie)).status, 404);
  for (const query of ['-1', 'abc', '1&account=2']) assert.equal((await api('events?account=' + query, bob.cookie)).status, 400);

  const aliceStream = await stream(raw, alice.cookie, '?account=0');
  const bobStream = await stream(raw, bob.cookie);
  t.after(async () => { await aliceStream.close(); await bobStream.close(); });
  assert.equal((await api('accounts/' + a + '/start', alice.cookie, 'POST')).json.status.state, 'working');
  assert.equal((await api('accounts/' + b + '/start', bob.cookie, 'POST')).json.status.state, 'working');
  for (const [id, owner, s] of [[a, alice, aliceStream], [b, bob, bobStream]]) {
    const output = await s.until(buffer => buffer.includes('event: state_change'));
    const data = output.split('\n').filter(line => line.startsWith('data: ')).map(line => JSON.parse(line.slice(6)));
    assert.ok(data.length >= 2);
    assert.ok(data.every(line => line.accountId === id));
    const logs = (await api('accounts/' + id + '/log', owner.cookie)).json.lines;
    const history = (await api('accounts/' + id + '/log/history', owner.cookie)).json.rows;
    for (const lines of [logs, history]) assert.deepEqual(lines.map(line => line.id), lines.map((_, index) => index + 1));
  }
  assert.deepEqual((await api('auth/logout', alice.cookie, 'POST')).json, { ok: true });
  assert.equal((await api('accounts', alice.cookie)).status, 401);
  await aliceStream.until(() => false);
  const aliceAgain = await login('Alice');
  assert.equal((await api('accounts/' + a, aliceAgain.cookie)).json.status.state, 'working');

  const bobId = bob.json.user.id;
  assert.equal((await api('admin/users/' + bobId, admin.cookie, 'PATCH', { disabled: true })).status, 200);
  await bobStream.until(() => false);
  assert.equal((await api('accounts', bob.cookie)).status, 401);
  assert.equal((await api('admin/users/' + bobId, admin.cookie, 'PATCH', { disabled: false })).status, 200);
  const bobAgain = await login('Bob');
  const bobDetail = (await api('accounts/' + b, bobAgain.cookie)).json;
  assert.equal(bobDetail.status.state, 'idle');
  assert.equal(bobDetail.account.hasAuth, true);

  legacyDiskAccount(f.directory, '900006');
  await f.stop();
  const restarted = await f.start();
  assert.deepEqual((await restarted.api('accounts', admin.cookie)).json.map(row => row.qq), ['900001', '900005']);
});

test('跨用户绑定原子竞争，扫码严格绑定浏览器会话且吊销后无法入库', async t => {
  const f = fixture(t);
  const { api, login } = await f.start();
  const admin = await login('FixtureAdmin');
  const alice = await login('Alice', 'register');
  const secondAlice = await login('Alice');
  const request = (user, token) => api('accounts/import-auth', user.cookie, 'POST', { openid: '900002', token, loginOptions });
  const contenders = [[admin, 'example-admin-token'], [alice, 'example-alice-token']];
  const results = await Promise.all(contenders.map(([user, token]) => request(user, token)));
  assert.deepEqual(results.map(result => result.status).sort(), [200, 409]);
  const winner = results.findIndex(result => result.status === 200);
  assert.equal(results[1 - winner].json.code, 'QQ_ALREADY_BOUND');
  const [owner, winnerToken] = contenders[winner];
  const db = new DatabaseSync(f.file, { readOnly: true });
  try {
    const row = db.prepare("SELECT * FROM accounts WHERE qq = '900002'").get();
    assert.equal(row.owner_user_id, owner.json.user.id);
    assert.equal(decryptSharkAuth(row.cookie).token, winnerToken);
    const mirror = join(f.directory, 'accounts', '900002', 'authdata.txt');
    assert.equal(decryptSharkAuth(readFileSync(mirror, 'utf8')).token, winnerToken);
    assert.equal((await request(owner, 'example-refreshed-token')).json.account.id, row.id);
    assert.equal(decryptSharkAuth(readFileSync(mirror, 'utf8')).token, 'example-refreshed-token');

    const qr = await api('qr/start', alice.cookie, 'POST');
    assert.equal(qr.json.ok, true);
    assert.doesNotMatch(JSON.stringify(qr.json), /fixture-signature/);
    const body = { sessionId: qr.json.sessionId, loginOptions };
    for (const user of [admin, secondAlice]) {
      assert.equal((await api('qr/poll', user.cookie, 'POST', body)).json.state, 'expired');
      assert.equal((await api('qr/cancel', user.cookie, 'POST', body)).json.cancelled, false);
    }
    async function completePoll(user, payload, duringPoll = async () => {}) {
      const waiting = f.onQrHeld();
      const poll = api('qr/poll', user.cookie, 'POST', payload);
      try {
        const [message] = await waiting;
        assert.equal(message, 'qr-in-flight');
        await duringPoll();
      } finally {
        f.releaseQr();
        await poll.catch(() => {});
      }
      return poll;
    }
    const revoked = await completePoll(alice, body, async () => {
      assert.equal((await api('auth/logout', alice.cookie, 'POST')).status, 200);
    });
    assert.equal(revoked.status, 401);
    assert.equal(db.prepare("SELECT id FROM accounts WHERE qq = '900004'").get(), undefined);

    const secondQr = await api('qr/start', secondAlice.cookie, 'POST');
    const accepted = await completePoll(secondAlice, { ...body, sessionId: secondQr.json.sessionId });
    assert.equal(accepted.status, 200);
    assert.equal(accepted.json.state, 'success');
    assert.equal(accepted.json.account.qq, '900004');
    const duplicateQr = await api('qr/start', admin.cookie, 'POST');
    const rejected = await completePoll(admin, { ...body, sessionId: duplicateQr.json.sessionId });
    assert.equal(rejected.status, 409);
    assert.equal(rejected.json.code, 'QQ_ALREADY_BOUND');
    assert.equal(db.prepare("SELECT owner_user_id FROM accounts WHERE qq = '900004'").get().owner_user_id, alice.json.user.id);
  } finally {
    db.close();
  }
});
