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
      import React, { useState } from 'react';
      import { createRoot } from 'react-dom/client';
      import { Titlebar } from './src/components/Titlebar';
      import { AdminUsersModal } from './src/components/AdminUsersModal';

      function Harness({ initialUser }) {
        const [user, setUser] = useState(initialUser);
        const [adminOpen, setAdminOpen] = useState(false);
        const [allowReg, setAllowReg] = useState(true);
        window.__setUser = setUser;
        window.__getAllowReg = () => allowReg;
        return (
          <div>
            <Titlebar
              currentView="main"
              hasAccount={false}
              status={null}
              mainTab="NC"
              isDark={false}
              webUser={user}
              onChangeMainTab={() => {}}
              onOpenMobileMenu={() => {}}
              onToggleWork={() => {}}
              onResume={() => {}}
              onOpenGlobalSettings={() => {}}
              onToggleTheme={() => {}}
              onConfigureBossKey={() => {}}
              onHideWorkspace={() => {}}
              onOpenChangePassword={() => {}}
              onOpenAdminUsers={() => setAdminOpen(true)}
              onLogoutWeb={() => {}}
            />
            <AdminUsersModal
              open={adminOpen}
              currentUser={user}
              allowRegistration={allowReg}
              onAllowRegistrationChange={setAllowReg}
              onClose={() => setAdminOpen(false)}
            />
          </div>
        );
      }

      const init = window.__initialUser;
      createRoot(document.body.appendChild(document.createElement('main'))).render(<Harness initialUser={init} />);
    `,
    resolveDir: root,
    loader: 'tsx',
  },
  bundle: true,
  write: false,
  define: { 'process.env.NODE_ENV': '"production"' },
});

const browser = await chromium.launch({ headless: true, executablePath: process.env.CHROMIUM_PATH });

const adminUser = {
  id: 1, username: 'root_admin', role: 'admin', disabled: false,
  createdAt: 1765477000, lastLoginAt: 1765477050,
};
const normalUser = {
  id: 2, username: 'alice', role: 'user', disabled: false,
  createdAt: 1765477010, lastLoginAt: 1765477060,
};

try {
  // 1. Normal user cannot see「用户管理」in UserMenu
  {
    const page = await browser.newPage();
    const errors = [];
    page.on('pageerror', (e) => errors.push(String(e)));
    await page.route('http://admin.test/**', async (route) => {
      const url = new URL(route.request().url());
      if (url.pathname === '/') {
        return route.fulfill({
          contentType: 'text/html',
          body: `<meta charset="utf-8"><script>window.__initialUser=${JSON.stringify(normalUser)};</script><body><script src="/app.js"></script></body>`,
        });
      }
      if (url.pathname === '/app.js') {
        return route.fulfill({ contentType: 'text/javascript', body: bundle.outputFiles[0].text });
      }
      return route.fulfill({ status: 404, json: { ok: false } });
    });

    await page.goto('http://admin.test/');
    await page.getByRole('button', { name: /当前站点用户 alice/ }).click();
    await page.getByRole('button', { name: '修改密码' }).waitFor();
    assert.equal(await page.getByRole('button', { name: '用户管理' }).count(), 0, '普通用户菜单严禁展示「用户管理」');
    assert.deepEqual(errors, []);
    await page.close();
  }

  // 2. Admin user opens AdminUsersModal: list, accountCount, self-disable guard, toggle registration, toggle disable, reset password, 400 error
  {
    const page = await browser.newPage();
    const errors = [];
    page.on('pageerror', (e) => errors.push(String(e)));
    let allowRegistration = true;
    const users = [
      { ...adminUser, accountCount: 2 },
      { ...normalUser, accountCount: 3 },
      { id: 3, username: 'bob_admin', role: 'admin', disabled: false, accountCount: 1, createdAt: 1765477020000, lastLoginAt: null },
    ];
    const apiLog = [];

    await page.route('http://admin.test/**', async (route) => {
      const req = route.request();
      const url = new URL(req.url());
      if (url.pathname === '/') {
        return route.fulfill({
          contentType: 'text/html',
          body: `<meta charset="utf-8"><script>window.__initialUser=${JSON.stringify(adminUser)};</script><body><script src="/app.js"></script></body>`,
        });
      }
      if (url.pathname === '/app.js') {
        return route.fulfill({ contentType: 'text/javascript', body: bundle.outputFiles[0].text });
      }
      apiLog.push({ method: req.method(), path: url.pathname, ct: req.headers()['content-type'] || '', body: req.postData() || '' });

      if (url.pathname === '/api/admin/users' && req.method() === 'GET') {
        return route.fulfill({ json: { ok: true, users, nextAfter: null, allowRegistration } });
      }
      if (url.pathname === '/api/admin/settings' && req.method() === 'PUT') {
        const body = req.postDataJSON();
        allowRegistration = Boolean(body.allowRegistration);
        return route.fulfill({ json: { ok: true, allowRegistration } });
      }
      if (url.pathname === '/api/admin/users/2' && req.method() === 'PATCH') {
        const body = req.postDataJSON();
        users[1] = { ...users[1], disabled: Boolean(body.disabled) };
        if (body.disabled) {
          const { accountCount: _omitted, ...partial } = users[1];
          return route.fulfill({ json: { ok: true, user: partial } });
        }
        return route.fulfill({ json: { ok: true, user: users[1] } });
      }
      if (url.pathname === '/api/admin/users/3' && req.method() === 'PATCH') {
        return route.fulfill({ status: 400, json: { ok: false, code: 'LAST_ADMIN_PROTECTED', error: '至少保留一名管理员' } });
      }
      if (url.pathname === '/api/admin/users/2/reset-password' && req.method() === 'POST') {
        return route.fulfill({ json: { ok: true, user: users[1] } });
      }
      return route.fulfill({ status: 404, json: { ok: false } });
    });

    await page.goto('http://admin.test/');
    await page.getByRole('button', { name: /当前站点用户 root_admin/ }).click();
    await page.getByRole('button', { name: '用户管理' }).click();

    await page.getByRole('heading', { name: '站点用户管理' }).or(page.getByText('站点用户管理')).waitFor();
    await page.getByText('共 3 位用户 · 启用 3 位 · 托管 QQ 总数 6 个').waitFor();

    // Verify Unix seconds and ms timestamps render real 202x year (never 1970) and null renders '—'
    const tableText = await page.locator('table[aria-label="站点用户列表"]').innerText();
    assert.match(tableText, /2025\//, 'Unix 秒级与毫秒级时间戳应渲染为真实年份 202x');
    assert.doesNotMatch(tableText, /1970/, '时间戳不得误按毫秒解析成 1970 年');
    await page.getByRole('row').filter({ hasText: 'bob_admin' }).getByRole('cell', { name: '—', exact: true }).waitFor();

    // Verify self disable button is disabled
    const selfRow = page.getByRole('row').filter({ hasText: 'root_admin' });
    await selfRow.getByText('当前').waitFor();
    assert.equal(await selfRow.getByRole('button', { name: '禁用' }).isDisabled(), true, '当前登录管理员自身禁用按钮必须置灰');

    // Toggle allowRegistration switch -> PUT /api/admin/settings
    const regSwitch = page.getByRole('switch', { name: '开放自助注册' });
    assert.equal(await regSwitch.isChecked(), true);
    await regSwitch.click();
    await page.getByRole('status').getByText('已关闭自助注册').waitFor();
    assert.equal(await page.evaluate(() => window.__getAllowReg()), false);
    const settingsReq = apiLog.find((r) => r.method === 'PUT' && r.path === '/api/admin/settings');
    assert.ok(settingsReq);
    assert.match(settingsReq.ct, /application\/json/i);
    assert.deepEqual(JSON.parse(settingsReq.body), { allowRegistration: false });

    // Disable normal user alice -> PATCH /api/admin/users/2 (also verifies accountCount preserved even if omitted)
    const aliceRow = page.getByRole('row').filter({ hasText: 'alice' });
    await aliceRow.getByRole('cell', { name: '3', exact: true }).waitFor();
    await aliceRow.getByRole('button', { name: '禁用' }).click();
    await aliceRow.getByText('已禁用').waitFor();
    await aliceRow.getByRole('cell', { name: '3', exact: true }).waitFor();
    await page.getByText('共 3 位用户 · 启用 2 位 · 托管 QQ 总数 6 个').waitFor();
    await page.getByRole('status').getByText(/已禁用用户「alice」/).waitFor();
    const patchReq = apiLog.find((r) => r.method === 'PATCH' && r.path === '/api/admin/users/2');
    assert.deepEqual(JSON.parse(patchReq.body), { disabled: true });

    // Re-enable alice
    await aliceRow.getByRole('button', { name: '启用' }).click();
    await aliceRow.getByText('正常').waitFor();
    await aliceRow.getByRole('cell', { name: '3', exact: true }).waitFor();

    // Backend 400 LAST_ADMIN_PROTECTED renders friendly alert
    const bobRow = page.getByRole('row').filter({ hasText: 'bob_admin' });
    await bobRow.getByRole('button', { name: '禁用' }).click();
    await page.getByRole('alert').getByText('站内至少需保留一名启用状态的管理员').waitFor();

    // Reset password for alice (validation + POST /api/admin/users/2/reset-password)
    await aliceRow.getByRole('button', { name: '重置密码' }).click();
    const pwdInput = page.getByLabel('为 alice 输入新密码');
    await pwdInput.fill('short');
    await page.getByRole('button', { name: '确认重置' }).click();
    await page.getByRole('alert').getByText(/8–128/).waitFor();

    await pwdInput.fill('ResetStrong#2026');
    await page.getByRole('button', { name: '确认重置' }).click();
    await page.getByRole('status').getByText(/已重置用户「alice」的密码/).waitFor();
    const resetReq = apiLog.find((r) => r.method === 'POST' && r.path === '/api/admin/users/2/reset-password');
    assert.ok(resetReq);
    assert.deepEqual(JSON.parse(resetReq.body), { newPassword: 'ResetStrong#2026' });
    assert.deepEqual(errors, []);
    await page.close();
  }

  // 3. 403 Forbidden renders graceful permission error
  {
    const page = await browser.newPage();
    const errors = [];
    page.on('pageerror', (e) => errors.push(String(e)));
    await page.route('http://admin.test/**', async (route) => {
      const url = new URL(route.request().url());
      if (url.pathname === '/') {
        return route.fulfill({
          contentType: 'text/html',
          body: `<meta charset="utf-8"><script>window.__initialUser=${JSON.stringify(adminUser)};</script><body><script src="/app.js"></script></body>`,
        });
      }
      if (url.pathname === '/app.js') {
        return route.fulfill({ contentType: 'text/javascript', body: bundle.outputFiles[0].text });
      }
      if (url.pathname === '/api/admin/users') {
        return route.fulfill({ status: 403, json: { ok: false, code: 'FORBIDDEN', error: '需要管理员权限' } });
      }
      return route.fulfill({ status: 404, json: { ok: false } });
    });

    await page.goto('http://admin.test/');
    await page.getByRole('button', { name: /当前站点用户 root_admin/ }).click();
    await page.getByRole('button', { name: '用户管理' }).click();
    await page.getByRole('alert').getByText('当前账号无管理员权限，无法访问用户管理').waitFor();
    assert.deepEqual(errors, []);
    await page.close();
  }

  console.log('web-admin-users.mjs OK (role gating, user list, self-lockout guard, settings switch, disable/enable, reset-password & 403 passed)');
} finally {
  await browser.close();
}
