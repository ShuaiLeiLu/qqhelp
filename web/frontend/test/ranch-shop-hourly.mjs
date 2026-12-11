import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const root = fileURLToPath(new URL('../', import.meta.url));
const bundle = await build({
  stdin: {
    contents: `import React from 'react'; import {createRoot} from 'react-dom/client'; import {ShopView} from './src/components/ShopView';
      const root = createRoot(document.getElementById('app'));
      window.showShop = visible => root.render(<ShopView id={7} domain="MC" visible={visible}/>);
      window.showShop(true);`,
    resolveDir: root, loader: 'tsx',
  },
  bundle: true, write: false, define: { 'process.env.NODE_ENV': '"production"' },
});
const rows = [1.80001, 1.80004].map((rate, index) => ({
  id: 31 + index, name: `动物${index + 1}`, house: 'wo', level: 1, price: 10, sellPrice: 20,
  moneyPerHour: rate, expPerHour: index ? null : 1500.5, bookLabel: '未点亮',
}));
const browser = await chromium.launch({ executablePath: process.env.CHROMIUM_PATH, headless: true });
try {
  const page = await browser.newPage();
  let animalReads = 0;
  const decorations = [[12, 1], [20, 1], [-5, 1], [10001, 20000], [1, -30000], [-3, 20000], [8, 0]].map(([price, experience], occurrence) => ({
    id: 7, occurrence, name: occurrence === 6 ? '' : '装饰' + occurrence, price, experience, pricePerExperience: experience ? price / experience : null,
    validTime: 0, active: false,
  }));
  await page.route('**/*', async route => {
    const url = new URL(route.request().url());
    assert.equal(url.origin, 'http://offline.test');
    if (url.pathname === '/') return route.fulfill({ contentType: 'text/html', body: '<main id="app"></main><script src="/app.js"></script>' });
    if (url.pathname === '/app.js') return route.fulfill({ contentType: 'text/javascript', body: bundle.outputFiles[0].text });
    if (url.pathname === '/api/accounts/7/mc-shop') {
      if (url.searchParams.get('kind') !== 'animal') return route.fulfill({ json: { items: decorations } });
      animalReads++;
      const updated = rows.map(row => ({ ...row, bookLabel: '★★★' }));
      return route.fulfill({ json: { rows: animalReads === 1 ? rows :
        [...updated, { ...rows[0], id: 41, name: '棚动物', house: 'pe', bookLabel: '★☆☆' }] } });
    }
    if (url.pathname.endsWith('/mc-buy')) return route.fulfill({ json: { ok: true, purchased: 1, message: '已购买' } });
    return route.abort();
  });
  await page.goto('http://offline.test/');
  await page.getByRole('cell', { name: '动物1', exact: true }).waitFor();
  const cells = column => page.locator(`tbody tr td:nth-child(${column})`).allTextContents();
  assert.deepEqual(await cells(6), ['1.8000', '1.8000']);
  assert.deepEqual(await cells(7), ['1500.5000', '—']);
  await page.getByRole('button', { name: '金钱/小时' }).click();
  assert.deepEqual(await cells(2), ['动物1', '动物2']);
  const animalCell = page.getByRole('cell', { name: '动物1', exact: true });
  await page.evaluate(() => window.showShop(false));
  await animalCell.waitFor({ state: 'hidden' });
  await page.evaluate(() => window.showShop(true));
  await page.getByRole('tab', { name: '棚养动物' }).click();
  await page.getByRole('cell', { name: '棚动物', exact: true }).waitFor();
  assert.deepEqual(await cells(8), ['★☆☆']);
  await page.getByRole('tab', { name: '窝养动物' }).click();
  assert.equal(animalReads, 2);
  assert.deepEqual(await cells(8), ['未点亮', '未点亮']);
  await page.getByRole('button', { name: '刷新商店' }).click();
  await page.getByRole('cell', { name: '★★★', exact: true }).first().waitFor();
  assert.deepEqual(await cells(8), ['★★★', '★★★']);
  assert.equal(animalReads, 3);
  await page.getByRole('tab', { name: '装饰', exact: true }).click();
  assert.equal(await page.getByLabel('选择装饰 7 第 7 行').isEnabled(), true);
  assert.equal((await cells(2))[6], '');
  assert.deepEqual(await cells(5), ['12.0000', '20.0000', '-5.0000', '0.5001', '0.0000', '-0.0002', '']);
  await page.getByLabel('选择装饰1').check();
  assert.equal(await page.getByLabel('选择装饰0').isChecked(), false);
  assert.equal(await page.getByLabel('选择装饰2').isDisabled(), true);
  await page.getByRole('button', { name: '购价', exact: true }).click();
  assert.equal(await page.getByLabel('选择装饰1').isChecked(), true);
  await page.getByRole('button', { name: '购买选中装饰' }).click();
  const request = page.waitForRequest(req => req.url().endsWith('/mc-buy'));
  await page.getByRole('button', { name: '确认购买' }).click();
  assert.deepEqual((await request).postDataJSON(), { kind: 'decor', ids: [7], occurrences: [1], maxPrice: 20 });
  console.log('Pasture hourly cells and equal-text column ordering passed.');
} finally {
  await browser.close();
}
