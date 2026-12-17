import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const bundle = await build({ stdin: {
  contents: "import React from 'react'; import {createRoot} from 'react-dom/client'; import {StorageView,createStorageWindows} from './src/components/StorageView'; createRoot(document.getElementById('app')).render(<StorageView id={7} domain='MC' window={createStorageWindows().get(7,1,'MC')}/>);",
  resolveDir: fileURLToPath(new URL('../', import.meta.url)), loader: 'tsx',
}, bundle: true, write: false, define: { 'process.env.NODE_ENV': '"production"' } });
const items = [1, 1, 2, 0].map((num, i) => ({
  id: 31 + i, name: `动物${i + 1}`, price: 2147483647, num, level: 1, state: i === 1 ? '已锁定' : '可出售',
}));
items[2].ranchRow = '库存甲';
items.push({ id: items[2].id, ranchRow: '库存乙', name: '动物5', price: 0, num: 12345, level: 1, state: '可出售' });
items.push({ id: 0, ranchRow: '空仓位', name: '', price: 0, num: 0, level: 0, state: '可出售' });
const browser = await chromium.launch({ executablePath: process.env.CHROMIUM_PATH, headless: true });
try {
  const page = await browser.newPage();
  await page.route('**/*', route => {
    const url = new URL(route.request().url());
    assert.equal(url.origin, 'http://offline.test');
    if (url.pathname === '/') return route.fulfill({ contentType: 'text/html', body: '<main id="app"></main><script src="/app.js"></script>' });
    if (url.pathname === '/app.js') return route.fulfill({ contentType: 'text/javascript', body: bundle.outputFiles[0].text });
    if (url.pathname === '/api/accounts/7/storage' && route.request().method() === 'GET') return route.fulfill({ json: { items } });
    if (url.pathname === '/api/accounts/7/storage/lock' || url.pathname === '/api/accounts/7/storage/sell') {
      const payload = route.request().postDataJSON();
      if (url.pathname.endsWith('/sell') && !('items' in payload)) {
        assert.deepEqual(payload, { tab: 'product', fromRanchWindow: true });
        return route.fulfill({ json: { message: '已全部出售', items: [] } });
      }
      if (url.pathname.endsWith('/sell') && payload.items[0]?.id === 0) {
        assert.deepEqual(payload, { tab: 'product', items: [{ id: 0, num: 0, ranchRow: '空仓位' }], fromRanchWindow: true });
        return route.fulfill({ json: { message: '库存为空', items } });
      }
      const lockFields = url.pathname.endsWith('/lock') ? { displayLocked: false } : {};
      assert.deepEqual(payload, { tab: 'product', items: [{ id: 33, num: 2, ranchRow: '库存甲', ...lockFields }],
        ...(url.pathname.endsWith('/sell') && { fromRanchWindow: true }) });
      return route.fulfill({ json: { message: url.pathname.endsWith('/lock') ? '已写锁' : '已出售', changes: [{ id: 33, ranchRow: '库存甲', locked: true }] } });
    }
    return route.abort();
  });
  await page.goto('http://offline.test/');
  const total = n => page.getByText(`选中的副产品总价：${n}`, { exact: true }).waitFor();
  await page.getByRole('checkbox', { name: '选择 动物3', exact: true }).check();
  await total('-2');
  const row = name => page.getByRole('row').filter({ has: page.getByRole('checkbox', { name: `选择 ${name}`, exact: true }) });
  assert.equal(await row('动物1').getByRole('cell').nth(5).innerText(), '2147483647');
  assert.equal(await row('动物5').getByRole('cell').nth(4).innerText(), '12345');
  assert.equal(await row('动物2').getByRole('cell').nth(2).locator('[aria-hidden]').innerText(), '√');
  assert.equal(await row('动物1').getByRole('cell').nth(2).locator('[aria-hidden]').innerText(), '');
  const lock = page.getByRole('button', { name: '锁', exact: true });
  const names = page.locator('tbody tr td:nth-child(2)');
  await lock.click();
  assert.equal(await names.first().innerText(), '动物2');
  await lock.click();
  assert.equal(await names.last().innerText(), '动物2');
  assert.ok(await row('动物3').getByRole('checkbox').isChecked());
  await total('-2');
  await page.getByRole('button', { name: '全选', exact: true }).click();
  await total('4294967292');
  await page.getByRole('checkbox', { name: '选择 动物3', exact: true }).uncheck();
  await total('4294967294');
  await page.getByRole('button', { name: '反选', exact: true }).click();
  await total('-2');
  assert.equal(await row('动物5').getByRole('checkbox').isChecked(), false);
  await page.getByRole('button', { name: '锁定/解锁' }).click();
  await page.getByText('已写锁', { exact: true }).waitFor();
  assert.equal(await row('动物3').getByRole('cell').nth(2).locator('[aria-hidden]').innerText(), '√');
  assert.equal(await row('动物5').getByRole('cell').nth(2).locator('[aria-hidden]').innerText(), '');
  await page.getByRole('button', { name: '卖出', exact: true }).click();
  await page.getByRole('dialog').getByRole('button', { name: '确认卖出', exact: true }).click();
  await page.getByText('已出售', { exact: true }).waitFor();
  await row('动物3').getByRole('checkbox').uncheck();
  const empty = page.getByRole('row').filter({ has: page.locator('[title=" · #0"]') });
  assert.equal(await empty.getByRole('cell').nth(1).innerText(), '');
  assert.equal(await empty.getByRole('cell').nth(4).innerText(), '0');
  await empty.getByRole('checkbox').check();
  await total('0');
  await page.getByRole('button', { name: '卖出', exact: true }).click();
  await page.getByRole('dialog').getByRole('button', { name: '确认卖出', exact: true }).click();
  await page.getByText('库存为空', { exact: true }).waitFor();
  await page.getByRole('button', { name: '全部卖出', exact: true }).click();
  await page.getByRole('dialog').getByRole('button', { name: '确认卖出', exact: true }).click();
  await page.getByText('已全部出售', { exact: true }).waitFor();
  console.log('Pasture warehouse numeric cells, locks, selection totals and window sale requests passed.');
} finally {
  await browser.close();
}
