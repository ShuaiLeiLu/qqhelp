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
      import React from 'react';
      import { createRoot } from 'react-dom/client';
      import { NativeModulePanel } from './src/components/NativeModulePanel';
      import { TimeFarmQuickBar } from './src/components/TimeFarmQuickBar';

      function App() {
        return (
          <>
            <TimeFarmQuickBar accountId={7} />
            <NativeModulePanel
              id={7}
              module="farm_ext"
              title="农场功能扩展"
              subtitle="原生融合铜银金福袋、神兽/应龙/铂金多选包裹、补领兑换与地块规则"
              quickActions={[
                { label: '开福袋/包裹', actionId: 'fish_pkg' },
                { label: '全套巡检', actionId: 'run', primary: true },
              ]}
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
    const pathname = new URL(req.url()).pathname;
    if (pathname === '/') {
      return route.fulfill({ contentType: 'text/html; charset=utf-8', body: '<div id="app"></div><script type="module" src="/app.js"></script>' });
    }
    if (pathname === '/app.js') {
      return route.fulfill({ contentType: 'text/javascript; charset=utf-8', body: outputFiles[0].text });
    }
    requests.push([req.method(), pathname, req.postData() || '']);
    if (pathname === '/api/accounts/7/native/farm_ext') {
      return route.fulfill({
        contentType: 'application/json',
        body: JSON.stringify({
          ok: true,
          module: 'farm_ext',
          updatedAt: Date.now(),
          metrics: [{ label: '福袋与包裹', value: '已就绪', tone: 'green' }],
          columns: ['项目', '当前状态', '说明', '结果'],
          rows: [{ id: 'pkg', name: '铜银金福袋', col1: '可开启', col2: '原生调度', status: '待执行' }],
        }),
      });
    }
    if (pathname === '/api/accounts/7/native/farm_ext/action') {
      return route.fulfill({
        contentType: 'application/json',
        body: JSON.stringify({
          result: { ok: true, module: 'farm_ext', action: 'run', actions: 1, message: '原生巡检完成' },
          snapshot: {
            ok: true,
            module: 'farm_ext',
            updatedAt: Date.now(),
            metrics: [{ label: '福袋与包裹', value: '已完成', tone: 'green' }],
            columns: ['项目', '当前状态', '说明', '结果'],
            rows: [{ id: 'pkg', name: '铜银金福袋', col1: '已处理', col2: '原生调度', status: '完成' }],
          },
          status: {},
        }),
      });
    }
    if (pathname === '/api/accounts/7/time-farm/action') {
      return route.fulfill({
        contentType: 'application/json',
        body: JSON.stringify({ result: { ok: true, summary: '时光农地已刷新' }, status: {} }),
      });
    }
    return route.fulfill({ contentType: 'application/json', body: JSON.stringify({ ok: true }) });
  });

  await page.goto('http://127.0.0.1/');
  await page.waitForSelector('text=铜银金福袋');
  const text = await page.locator('body').innerText();
  assert.equal(/农•功能|农•时光|番茄|毛巴马|戒版|启用插件/.test(text), false, '原生扩展面板不应含插件壳或作者名');

  await page.getByRole('button', { name: '同步时光地' }).click();
  await page.waitForSelector('text=时光农地已刷新');

  await page.getByRole('button', { name: '全套巡检' }).click();
  await page.waitForSelector('text=原生巡检完成');

  assert.equal(requests.some(([, p]) => /\/shark|farm-plugin|time-plugin/.test(p)), false, '不应请求废弃插件接口');
  console.log('farm-ext-panel.mjs OK');
} finally {
  await browser.close();
}
