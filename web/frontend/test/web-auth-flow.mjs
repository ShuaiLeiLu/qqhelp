import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || process.env.PLAYWRIGHT_CORE || 'playwright-core');
const root = fileURLToPath(new URL('../', import.meta.url));

const bundle = await build({
  stdin: {
    contents: `
      import React from 'react';
      import { createRoot } from 'react-dom/client';
      import App from './src/App';
      import { api } from './src/api';
      window.__api = api;
      createRoot(document.body.appendChild(document.createElement('main'))).render(<App />);
    `,
    resolveDir: root,
    loader: 'tsx',
  },
  bundle: true,
  write: false,
  define: { 'process.env.NODE_ENV': '"production"' },
  plugins: [{
    name: 'stub-heavy-views',
    setup(b) {
      b.onResolve({ filter: /^\.\/components\/(MainWorkspace|System20View|ActivitiesView|FriendsView|ConsoleDrawer|SettingsView)$/ }, (args) => ({
        path: args.path.split('/').pop(),
        namespace: 'stub',
      }));
      b.onLoad({ filter: /.*/, namespace: 'stub' }, (args) => {
        if (args.path === 'SettingsView') {
          return { contents: 'export const GlobalConfigModal = () => null;', loader: 'tsx', resolveDir: root };
        }
        if (args.path === 'MainWorkspace') {
          return { contents: 'import React from "react"; export function MainWorkspace({ id }) { return <div data-testid="workspace">workspace-{id}</div>; }', loader: 'tsx', resolveDir: root };
        }
        return { contents: `export const ${args.path} = () => null;`, loader: 'tsx', resolveDir: root };
      });
    },
  }],
});

const browser = await chromium.launch({ headless: true, executablePath: process.env.CHROMIUM_PATH });

async function createPage(handler) {
  const page = await browser.newPage();
  const pageErrors = [];
  page.on('pageerror', (err) => pageErrors.push(String(err)));
  await page.addInitScript(() => {
    window.__sseInstances = [];
    window.EventSource = class MockEventSource {
      constructor(url) {
        this.url = url;
        this.readyState = 1;
        this.closed = false;
        this.listeners = {};
        window.__sseInstances.push(this);
      }
      addEventListener(type, fn) {
        (this.listeners[type] ||= []).push(fn);
      }
      close() {
        this.closed = true;
        this.readyState = 2;
      }
    };
  });
  await page.route('http://auth.test/**', async (route) => {
    const req = route.request();
    const url = new URL(req.url());
    if (url.pathname === '/') {
      return route.fulfill({ contentType: 'text/html', body: '<meta charset="utf-8"><body><script src="/app.js"></script></body>' });
    }
    if (url.pathname === '/app.js') {
      return route.fulfill({ contentType: 'text/javascript', body: bundle.outputFiles[0].text });
    }
    return handler(route, req, url);
  });
  return { page, pageErrors };
}

const adminUser = {
  id: 1, username: 'admin', role: 'admin', disabled: false,
  createdAt: 1700000000000, lastLoginAt: 1700000001000,
};

try {
  // 1. loading failure + retry -> setup (without setupToken) -> app (0 QQ accounts) -> immediate logout shows Register Tab
  {
    let statusCalls = 0;
    let initialized = false;
    const calls = [];
    let setupBody = null;
    let setupContentType = '';
    const { page, pageErrors } = await createPage(async (route, req, url) => {
      calls.push(`${req.method()} ${url.pathname}`);
      if (url.pathname === '/api/auth/status') {
        statusCalls++;
        if (statusCalls === 1) {
          return route.fulfill({ status: 503, json: { ok: false, error: '服务启动中' } });
        }
        return route.fulfill({
          json: {
            ok: true, initialized, setupRequired: !initialized,
            allowRegistration: initialized, setupTokenRequired: false, user: null, expiresAt: null,
          },
        });
      }
      if (url.pathname === '/api/auth/setup' && req.method() === 'POST') {
        setupContentType = req.headers()['content-type'] || '';
        setupBody = req.postDataJSON();
        initialized = true;
        return route.fulfill({ status: 201, json: { ok: true, user: adminUser, expiresAt: Date.now() + 86400000, allowRegistration: true } });
      }
      if (url.pathname === '/api/auth/logout' && req.method() === 'POST') {
        return route.fulfill({ json: { ok: true } });
      }
      if (url.pathname === '/api/accounts') {
        return route.fulfill({ json: [] });
      }
      if (url.pathname === '/api/qr/start' && req.method() === 'POST') {
        return route.fulfill({ json: { ok: true, sessionId: 'a'.repeat(64), token: 't', qrImage: '', expiresAt: Date.now() + 60000, message: '请扫码' } });
      }
      if (url.pathname === '/api/qr/cancel' && req.method() === 'POST') {
        return route.fulfill({ json: { ok: true, cancelled: true } });
      }
      return route.fulfill({ status: 404, json: { ok: false, error: 'not found' } });
    });

    await page.goto('http://auth.test/');
    await page.getByRole('alert').getByText('服务启动中').waitFor();
    assert.equal(calls.some((c) => c.includes('/api/accounts') || c.includes('/api/qr/')), false, 'loading 失败态不得提前请求业务接口');
    assert.equal(await page.evaluate(() => window.__sseInstances.length), 0, '未登录前不得建立 SSE 连接');

    await page.getByRole('button', { name: '重新检测' }).click();
    await page.getByRole('heading', { name: '初始化站点管理员' }).waitFor();
    assert.equal(await page.locator('#setup-token').count(), 0, 'setupTokenRequired=false 时不应显示初始化令牌输入框');
    assert.equal(calls.some((c) => c.includes('/api/accounts') || c.includes('/api/auth/me')), false, 'setup 态不得调用 /api/accounts 或 /api/auth/me');

    // Validation check: short password & mismatch
    await page.fill('#setup-username', 'admin');
    await page.fill('#setup-password', '1234567');
    await page.fill('#setup-confirm', '1234567');
    await page.getByRole('button', { name: '创建管理员并进入控制台' }).click();
    await page.getByRole('alert').getByText(/8–128/).waitFor();

    await page.fill('#setup-password', 'StrongPass#1');
    await page.fill('#setup-confirm', 'Mismatch#1');
    await page.getByRole('button', { name: '创建管理员并进入控制台' }).click();
    await page.getByRole('alert').getByText('两次输入的密码不一致').waitFor();

    await page.fill('#setup-confirm', 'StrongPass#1');
    await page.getByRole('checkbox').check();
    await page.getByRole('button', { name: '创建管理员并进入控制台' }).click();

    await page.getByRole('heading', { name: '添加 / 授权 QQ 挂机账号' }).waitFor();
    await page.getByRole('heading', { name: '添加 QQ 挂机账号' }).waitFor();
    assert.match(setupContentType, /application\/json/i);
    assert.deepEqual(setupBody, { username: 'admin', password: 'StrongPass#1', rememberMe: true });
    assert.equal(await page.evaluate(() => window.__sseInstances.length), 1, '登录后才建立 SSE 连接');

    // Immediate logout after initial setup must display Register Tab without page reload
    await page.getByRole('button', { name: /当前站点用户 admin/ }).click();
    await page.getByRole('button', { name: /退出网站登录/ }).click();
    await page.getByRole('heading', { name: '站点登录' }).waitFor();
    await page.getByRole('tab', { name: '注册账号' }).waitFor();
    assert.deepEqual(pageErrors, []);
    await page.close();
  }

  // 2. setupTokenRequired=true + 403 SETUP_TOKEN_INVALID + 409 SETUP_COMPLETE -> transitions to auth
  {
    let initialized = false;
    let receivedToken = null;
    const { page, pageErrors } = await createPage(async (route, req, url) => {
      if (url.pathname === '/api/auth/status') {
        return route.fulfill({
          json: {
            ok: true, initialized, setupRequired: !initialized,
            allowRegistration: false, setupTokenRequired: !initialized, user: null, expiresAt: null,
          },
        });
      }
      if (url.pathname === '/api/auth/setup') {
        receivedToken = req.postDataJSON().setupToken;
        if (receivedToken === 'bad-token') {
          return route.fulfill({ status: 403, json: { ok: false, code: 'SETUP_TOKEN_INVALID', error: '初始化令牌无效。' } });
        }
        initialized = true;
        return route.fulfill({ status: 409, json: { ok: false, code: 'SETUP_COMPLETE', error: 'already setup' } });
      }
      if (url.pathname === '/api/auth/me') {
        return route.fulfill({ status: 401, json: { ok: false, code: 'UNAUTHORIZED', error: '未登录' } });
      }
      return route.fulfill({ status: 404, json: { ok: false } });
    });

    await page.goto('http://auth.test/');
    await page.locator('#setup-token').waitFor();
    await page.fill('#setup-username', 'admin');
    await page.fill('#setup-password', 'StrongPass#1');
    await page.fill('#setup-confirm', 'StrongPass#1');
    await page.fill('#setup-token', 'bad-token');
    await page.getByRole('button', { name: '创建管理员并进入控制台' }).click();
    await page.getByRole('alert').getByText('初始化令牌无效，请检查后重试').waitFor();

    await page.fill('#setup-token', 'token-1234567890abcdef');
    await page.getByRole('button', { name: '创建管理员并进入控制台' }).click();

    await page.getByRole('heading', { name: '站点登录' }).waitFor();
    assert.equal(receivedToken, 'token-1234567890abcdef');
    await page.getByText('当前站点已关闭自助注册，请联系管理员开通账号').waitFor();
    assert.equal(await page.getByRole('tab', { name: '注册账号' }).count(), 0);
    assert.deepEqual(pageErrors, []);
    await page.close();
  }

  // 3. auth mode: register tab, error codes (401/403/409/429), login rememberMe, change password (POST /api/auth/password), web logout decoupling
  {
    let loggedInUser = null;
    const requests = [];
    const { page, pageErrors } = await createPage(async (route, req, url) => {
      requests.push({ method: req.method(), path: url.pathname, contentType: req.headers()['content-type'] || '', rawBody: req.postData() || '' });
      if (url.pathname === '/api/auth/status') {
        return route.fulfill({
          json: {
            ok: true, initialized: true, setupRequired: false,
            allowRegistration: true, setupTokenRequired: false, user: null, expiresAt: null,
          },
        });
      }
      if (url.pathname === '/api/auth/me') {
        if (!loggedInUser) return route.fulfill({ status: 401, json: { ok: false, code: 'UNAUTHORIZED', error: '未登录' } });
        return route.fulfill({ json: { ok: true, user: loggedInUser, expiresAt: Date.now() + 86400000, allowRegistration: true } });
      }
      if (url.pathname === '/api/auth/register') {
        const body = req.postDataJSON();
        if (body.username === 'taken') {
          return route.fulfill({ status: 409, json: { ok: false, code: 'USERNAME_TAKEN', error: 'duplicate' } });
        }
        return route.fulfill({ status: 403, json: { ok: false, code: 'REGISTRATION_DISABLED', error: 'closed' } });
      }
      if (url.pathname === '/api/auth/login') {
        const body = req.postDataJSON();
        if (body.username === 'bad') {
          return route.fulfill({ status: 401, json: { ok: false, code: 'INVALID_CREDENTIALS', error: 'bad' } });
        }
        if (body.username === 'disabled_user') {
          return route.fulfill({ status: 403, json: { ok: false, code: 'USER_DISABLED', error: 'disabled' } });
        }
        if (body.username === 'ratelimit') {
          return route.fulfill({ status: 429, json: { ok: false, code: 'RATE_LIMITED', error: 'slow down', retryAfterSec: 90 } });
        }
        assert.equal(body.rememberMe, true);
        loggedInUser = adminUser;
        return route.fulfill({ json: { ok: true, user: adminUser, expiresAt: Date.now() + 30 * 86400000 } });
      }
      if (url.pathname === '/api/auth/password') {
        const body = req.postDataJSON();
        if (body.currentPassword === 'wrong-old') {
          return route.fulfill({ status: 400, json: { ok: false, code: 'INVALID_CURRENT_PASSWORD', error: '原密码错误' } });
        }
        return route.fulfill({ json: { ok: true, user: adminUser, expiresAt: Date.now() + 86400000 } });
      }
      if (url.pathname === '/api/auth/logout') {
        loggedInUser = null;
        return route.fulfill({ json: { ok: true } });
      }
      if (url.pathname === '/api/accounts') {
        return route.fulfill({ json: [{ id: 1, qq: '10001', nickname: 'FarmQQ', loggedIn: true, state: 'working', stateText: '工作中', remember: 1, autoWork: 1 }] });
      }
      if (url.pathname === '/api/accounts/1') {
        return route.fulfill({
          json: {
            account: { id: 1, qq: '10001', nickname: 'FarmQQ', loggedIn: true, state: 'working', stateText: '工作中', remember: 1, autoWork: 1 },
            options: { farm: {}, ranch: {}, global: {} },
            status: { accountId: 1, qq: '10001', nickname: 'FarmQQ', state: 'working', stateText: '工作中', loggedIn: true, serverTime: Date.now(), lastAction: 'ok', opCount: 1, onlineSince: Date.now(), farm: {}, ranch: {} },
          },
        });
      }
      if (url.pathname === '/api/accounts/1/logout' || url.pathname === '/api/accounts/1' || url.pathname === '/api/accounts/1/lingbao/organize') {
        return route.fulfill({ json: { ok: true, summary: 'ok', status: null } });
      }
      return route.fulfill({ status: 404, json: { ok: false } });
    });

    await page.clock.install();
    await page.goto('http://auth.test/');
    await page.getByRole('heading', { name: '站点登录' }).waitFor();
    assert.equal(requests.some((r) => r.path === '/api/accounts'), false, '未登录前严禁请求 /api/accounts');
    assert.equal(await page.locator('[role="status"]').count(), 0, '启动 401 探活不应弹出失效提示');

    // Switch to register tab and test 409 USERNAME_TAKEN & 403 REGISTRATION_DISABLED
    await page.getByRole('tab', { name: '注册账号' }).click();
    await page.fill('#reg-username', 'taken');
    await page.fill('#reg-password', 'StrongPass#1');
    await page.fill('#reg-confirm', 'StrongPass#1');
    await page.getByRole('button', { name: '注册并进入控制台' }).click();
    await page.getByRole('alert').getByText('该用户名已被占用，请更换其他用户名').waitFor();

    await page.fill('#reg-username', 'newuser');
    await page.getByRole('button', { name: '注册并进入控制台' }).click();
    await page.getByRole('alert').getByText('当前站点已关闭自助注册，请联系管理员').waitFor();
    await page.getByRole('heading', { name: '站点登录' }).waitFor();

    // Test 401/403/429 on login
    await page.fill('#auth-username', 'bad');
    await page.fill('#auth-password', 'wrongpass');
    await page.getByRole('button', { name: '登录控制台' }).click();
    await page.getByRole('alert').getByText('用户名或密码错误').waitFor();

    await page.fill('#auth-username', 'disabled_user');
    await page.getByRole('button', { name: '登录控制台' }).click();
    await page.getByRole('alert').getByText('该账号已被管理员禁用，请联系管理员').waitFor();

    await page.fill('#auth-username', 'ratelimit');
    await page.getByRole('button', { name: '登录控制台' }).click();
    await page.getByRole('alert').getByText('请求过于频繁，请 90 秒后再试').waitFor();

    // Successful login with rememberMe=true
    await page.fill('#auth-username', 'admin');
    await page.fill('#auth-password', 'StrongPass#1');
    await page.getByRole('checkbox').check();
    await page.getByRole('button', { name: '登录控制台' }).click();
    await page.getByTestId('workspace').waitFor();

    // C10: verify empty-body write APIs unconditionally send Content-Type: application/json and '{}'
    await page.evaluate(async () => {
      await window.__api.organizeLingbao(1);
    });
    const orgReq = requests.find((r) => r.path === '/api/accounts/1/lingbao/organize');
    assert.ok(orgReq, 'organizeLingbao 请求已发出');
    assert.match(orgReq.contentType, /application\/json/i);
    assert.equal(orgReq.rawBody, '{}');

    // C2: Change password via POST /api/auth/password (400 wrong current password stays logged in)
    await page.getByRole('button', { name: /当前站点用户 admin/ }).click();
    await page.getByRole('button', { name: '修改密码' }).click();
    await page.fill('#pwd-current', 'wrong-old');
    await page.fill('#pwd-new', 'NewStrong#2026');
    await page.fill('#pwd-confirm', 'NewStrong#2026');
    await page.getByRole('button', { name: '确认修改密码' }).click();
    await page.getByRole('alert').getByText('当前密码不正确').waitFor();
    assert.equal(await page.getByTestId('workspace').count(), 1, '400 原密码错不得踢出登录态');

    await page.fill('#pwd-current', 'StrongPass#1');
    await page.getByRole('button', { name: '确认修改密码' }).click();
    await page.getByRole('status').getByText(/密码已更新/).waitFor();
    await page.clock.runFor(700);
    assert.equal(await page.getByRole('dialog').count(), 0, '改密成功后弹窗关闭');

    // Web logout decoupling: must NOT call /api/accounts/*/logout or /stop
    await page.getByRole('button', { name: /当前站点用户 admin/ }).click();
    await page.getByText('仅退出网站，后台 QQ 挂机继续运行').waitFor();
    const beforeLogoutCount = requests.length;
    await page.getByRole('button', { name: /退出网站登录/ }).click();
    await page.getByRole('heading', { name: '站点登录' }).waitFor();
    await page.getByRole('status').getByText('已退出网站登录，后台 QQ 挂机任务仍在继续运行').waitFor();

    const logoutReqs = requests.slice(beforeLogoutCount);
    const webLogout = logoutReqs.find((r) => r.path === '/api/auth/logout');
    assert.ok(webLogout, '必须调用 POST /api/auth/logout');
    assert.match(webLogout.contentType, /application\/json/i);
    assert.equal(webLogout.rawBody, '{}');
    assert.equal(logoutReqs.some((r) => r.path.includes('/api/accounts/1/logout') || r.path.includes('/stop')), false, '退出网站登录严禁停止后台 QQ 挂机');

    // Advance 10s after logout -> zero business polling
    const countAfterLogout = requests.length;
    await page.clock.runFor(10500);
    assert.equal(requests.slice(countAfterLogout).some((r) => r.path.startsWith('/api/accounts')), false, '登出后不得继续轮询 /api/accounts');
    assert.deepEqual(pageErrors, []);
    await page.close();
  }

  // 4. Global 401 guard anti-loop + SSE onerror 401 probe
  {
    let expireNow = false;
    const accountHits = [];
    const { page, pageErrors } = await createPage(async (route, req, url) => {
      if (url.pathname === '/api/auth/status') {
        return route.fulfill({
          json: {
            ok: true, initialized: true, setupRequired: false,
            allowRegistration: true, setupTokenRequired: false, user: adminUser, expiresAt: Date.now() + 86400000,
          },
        });
      }
      if (url.pathname === '/api/auth/me') {
        if (expireNow) return route.fulfill({ status: 401, json: { ok: false, code: 'UNAUTHORIZED', error: '会话已过期' } });
        return route.fulfill({ json: { ok: true, user: adminUser, expiresAt: Date.now() + 86400000, allowRegistration: true } });
      }
      if (url.pathname.startsWith('/api/accounts')) {
        accountHits.push(url.pathname);
        if (expireNow) return route.fulfill({ status: 401, json: { ok: false, code: 'UNAUTHORIZED', error: '会话已过期' } });
        if (url.pathname === '/api/accounts') {
          return route.fulfill({ json: [{ id: 1, qq: '10001', nickname: 'FarmQQ', loggedIn: true, state: 'working', stateText: '工作中', remember: 1, autoWork: 1 }] });
        }
        return route.fulfill({
          json: {
            account: { id: 1, qq: '10001', nickname: 'FarmQQ', loggedIn: true, state: 'working', stateText: '工作中', remember: 1, autoWork: 1 },
            options: { farm: {}, ranch: {}, global: {} },
            status: { accountId: 1, qq: '10001', nickname: 'FarmQQ', state: 'working', stateText: '工作中', loggedIn: true, serverTime: Date.now(), lastAction: 'ok', opCount: 1, onlineSince: Date.now(), farm: {}, ranch: {} },
          },
        });
      }
      return route.fulfill({ status: 404, json: { ok: false } });
    });

    await page.clock.install();
    await page.goto('http://auth.test/');
    await page.getByTestId('workspace').waitFor();

    // Trigger concurrent 401s on 5s poll
    expireNow = true;
    await page.clock.runFor(5100);
    await page.getByRole('heading', { name: '站点登录' }).waitFor();
    await page.getByRole('status').getByText('会话已过期').waitFor();

    const hitsAtKick = accountHits.length;
    await page.clock.runFor(10500);
    assert.equal(accountHits.length, hitsAtKick, '触发 401 退回登录页后 10s 内不得出现死循环轮询');
    assert.equal(await page.evaluate(() => window.__sseInstances.every((s) => s.closed)), true, '401 退回登录页后必须关闭全部 SSE');
    assert.deepEqual(pageErrors, []);
    await page.close();
  }

  // 5. SSE onerror triggers /api/auth/me probe -> 401 closes stream and returns to auth
  {
    let sessionAlive = true;
    const { page, pageErrors } = await createPage(async (route, req, url) => {
      if (url.pathname === '/api/auth/status') {
        return route.fulfill({
          json: {
            ok: true, initialized: true, setupRequired: false,
            allowRegistration: true, setupTokenRequired: false, user: adminUser, expiresAt: Date.now() + 86400000,
          },
        });
      }
      if (url.pathname === '/api/auth/me') {
        if (!sessionAlive) return route.fulfill({ status: 401, json: { ok: false, code: 'UNAUTHORIZED', error: '账号已被禁用' } });
        return route.fulfill({ json: { ok: true, user: adminUser, expiresAt: Date.now() + 86400000 } });
      }
      if (url.pathname === '/api/accounts') return route.fulfill({ json: [] });
      if (url.pathname === '/api/qr/start') {
        return route.fulfill({ json: { ok: true, sessionId: 'b'.repeat(64), token: 't', qrImage: '', expiresAt: Date.now() + 60000, message: '请扫码' } });
      }
      if (url.pathname === '/api/qr/cancel') return route.fulfill({ json: { ok: true, cancelled: true } });
      return route.fulfill({ status: 404, json: { ok: false } });
    });

    await page.goto('http://auth.test/');
    await page.getByRole('heading', { name: '添加 / 授权 QQ 挂机账号' }).waitFor();

    sessionAlive = false;
    await page.evaluate(() => {
      const es = window.__sseInstances[0];
      if (es && es.onerror) es.onerror(new Event('error'));
    });

    await page.getByRole('heading', { name: '站点登录' }).waitFor();
    assert.equal(await page.evaluate(() => window.__sseInstances[0].closed), true);
    assert.deepEqual(pageErrors, []);
    await page.close();
  }

  console.log('web-auth-flow.mjs OK (setup, token, auth, C2 password, C10 JSON headers, logout decoupling, 401 anti-loop & SSE probe passed)');
} finally {
  await browser.close();
}
