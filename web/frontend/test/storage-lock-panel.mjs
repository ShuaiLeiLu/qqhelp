import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';

const root = fileURLToPath(new URL('..', import.meta.url));
const require = createRequire(new URL('../package.json', import.meta.url));
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const esbuild = require('esbuild');

const { outputFiles } = await esbuild.build({
  stdin: {
    resolveDir: root,
    loader: 'tsx',
    contents: `
      import React, { useState } from 'react';
      import { createRoot } from 'react-dom/client';
      import { StorageView, createStorageWindows } from './src/components/StorageView';
      import { TabConfigModal } from './src/components/TabConfigModal';

      const windows = createStorageWindows();
      function App() {
        const [options, setOptions] = useState({
          farm: { storageLockJieqiCurr: '1', storageLockGrass: '1', storageLockOtherUnlock: '0' },
          ranch: {},
          global: {},
        });
        const [openConfig, setOpenConfig] = useState(false);
        return (
          <>
            <StorageView
              id={7}
              domain="NC"
              window={windows.get(7, 1, 'NC')}
              onOpenLockConfig={() => setOpenConfig(true)}
            />
            <TabConfigModal
              id={7}
              options={options}
              spec={openConfig ? { domain: 'farm', scope: '1.0', allowedTabIds: ['Sale'], initialTab: 'Sale', title: '仓库分类锁定 · 配置' } : null}
              onSaved={(o) => setOptions(o)}
              onClose={() => setOpenConfig(false)}
            />
          </>
        );
      }
      createRoot(document.getElementById('app')).render(<App />);
    `,
  },
  bundle: true,
  write: false,
  format: 'esm',
  jsx: 'automatic',
  define: { 'process.env.NODE_ENV': '"production"' },
});

const browser = await chromium.launch({ executablePath: process.env.CHROMIUM_PATH, headless: true });
try {
  const page = await browser.newPage();
  const requests = [];
  await page.route('**/*', async (route) => {
    const req = route.request();
    const url = new URL(req.url());
    const pathname = url.pathname;
    if (pathname === '/') {
      return route.fulfill({ contentType: 'text/html; charset=utf-8', body: '<div id="app"></div><script type="module" src="/app.js"></script>' });
    }
    if (pathname === '/app.js') {
      return route.fulfill({ contentType: 'text/javascript; charset=utf-8', body: outputFiles[0].text });
    }
    requests.push([req.method(), pathname, req.postData() || '']);
    if (pathname.includes('/api/shark')) {
      return route.fulfill({ status: 404, contentType: 'application/json', body: JSON.stringify({ ok: false, error: 'not found' }) });
    }
    if (pathname === '/api/accounts/7/storage') {
      return route.fulfill({
        contentType: 'application/json',
        body: JSON.stringify({
          tab: url.searchParams.get('tab') || 'crop',
          items: [
            { id: 40, name: '牧草', level: 1, num: 120, price: 2, locked: true },
            { id: 6001, name: '立春花', level: 0, num: 15, price: 1000, locked: false },
          ],
        }),
      });
    }
    if (pathname === '/api/accounts/7/native/storage_lock/action') {
      return route.fulfill({
        contentType: 'application/json',
        body: JSON.stringify({
          result: { ok: true, module: 'storage_lock', action: 'run', actions: 2, message: '分类锁定已执行' },
          snapshot: null,
          status: {},
        }),
      });
    }
    if (pathname === '/api/accounts/7/options' && req.method() === 'PUT') {
      const patch = JSON.parse(req.postData() || '{}');
      return route.fulfill({
        contentType: 'application/json',
        body: JSON.stringify({ options: { farm: { ...(patch.farm || {}) }, ranch: {}, global: {} } }),
      });
    }
    return route.fulfill({ contentType: 'application/json', body: JSON.stringify({ ok: true, rows: [], items: [] }) });
  });

  await page.goto('http://127.0.0.1/');
  await page.waitForSelector('text=牧草');

  const bodyText = await page.locator('body').innerText();
  assert.equal(/朝暮夕阳|启用插件|鲨鱼宿主/.test(bodyText), false, '仓库页不应含插件壳或作者文案');

  await page.getByRole('button', { name: '立即执行分类锁定' }).click();
  await page.waitForSelector('text=分类锁定：分类锁定已执行');

  await page.getByRole('button', { name: '分类锁定设置' }).click();
  await page.waitForSelector('text=本期节气作物果实锁定/解锁');

  assert.equal(requests.some(([, p]) => p.includes('/api/shark')), false, '不应请求废弃 /api/shark 路由');
  const lockCall = requests.find(([m, p]) => m === 'POST' && p === '/api/accounts/7/native/storage_lock/action');
  assert.ok(lockCall, '应触发原生 storage_lock 动作');
  assert.deepEqual(JSON.parse(lockCall[2]), { action: 'run' });

  console.log('storage-lock-panel.mjs OK');
} finally {
  await browser.close();
}
