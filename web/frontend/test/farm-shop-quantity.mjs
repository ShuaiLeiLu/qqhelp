import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const { chromium } = createRequire(import.meta.url)(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const root = fileURLToPath(new URL('../', import.meta.url));
const bundle = await build({
  stdin: {
    contents: "import React from 'react'; import {createRoot} from 'react-dom/client'; import {ShopView} from './src/components/ShopView'; createRoot(document.getElementById('app')).render(<ShopView id={7} domain='NC' visible/>);",
    resolveDir: root, loader: 'tsx',
  },
  bundle: true, write: false, define: { 'process.env.NODE_ENV': '"production"' },
});
const browser = await chromium.launch({ executablePath: process.env.CHROMIUM_PATH, headless: true });
try {
  for (const kind of ['seed', 'fish']) {
    const page = await browser.newPage();
    const orders = [];
    const base = { id: 7, name: '测试商品', price: 30, currency: 'coins' };
    await page.route('**/*', async route => {
      const req = route.request();
      const url = new URL(req.url());
      assert.equal(url.origin, 'http://offline.test');
      if (url.pathname === '/') return route.fulfill({ contentType: 'text/html', body: '<main id="app"></main><script src="/app.js"></script>' });
      if (url.pathname === '/app.js') return route.fulfill({ contentType: 'text/javascript', body: bundle.outputFiles[0].text });
      if (url.pathname.endsWith('/shop/catalog')) {
        const seeds = Array.from({ length: 7 }, (_, land) => ({ ...base, ordinal: 1, id: base.id + land, land }));
        const rows = { seed: [...seeds, { ...base, ordinal: 2, id: 99, name: '另一种子', land: 0 }],
          fish: [{ ...base, ordinal: 1, level: 9, poolLevel: 2, moneyPerHour: 5.00001, expPerHour: 2.00004 },
            { ...base, id: 8, name: '另一鱼苗', ordinal: 2, level: 8, poolLevel: 0, price: 12345,
              moneyPerHour: 5.00004, expPerHour: 2.00001 }],
          decor: [20, 50].map((price, occurrence) => ({ id: 17, occurrence, name: '同号装饰', price,
            experience: 1, score: 0, active: false, validTime: 0, pricePerExperience: price })) };
        return route.fulfill({ json: { rows: rows[url.searchParams.get('kind')] } });
      }
      if (req.method() === 'POST') {
        orders.push(req.postDataJSON());
        return route.fulfill({ json: { ok: true, message: '购买已确认' } });
      }
      return route.abort();
    });
    await page.goto('http://offline.test/');
    if (kind === 'fish') {
      await page.getByRole('tab', { name: '鱼苗', exact: true }).click();
      await page.getByRole('radio', { name: '选择另一鱼苗' }).waitFor();
      const fishCells = column => page.locator(`tbody tr td:nth-child(${column})`).allTextContents();
      assert.deepEqual(await fishCells(3), ['2', '8']);
      assert.deepEqual(await fishCells(5), ['30', '12345']);
      assert.deepEqual(await fishCells(6), ['5.0000', '5.0000']);
      assert.deepEqual(await fishCells(7), ['2.0000', '2.0000']);
      for (const name of ['金钱/小时', '经验/小时']) {
        await page.getByRole('button', { name, exact: true }).click();
        assert.deepEqual(await fishCells(1), ['1', '2']);
      }
    } else {
      const lands = page.getByRole('tablist', { name: '种子土地分类' }).getByRole('tab');
      for (let i = 0; i < 7; i++) {
        await lands.nth(i).click();
        assert.equal(await page.getByRole('button', { name: '购买种子' }).isDisabled(), true);
        await page.getByRole('radio', { name: '选择测试商品' }).check();
      }
      await lands.first().click();
      assert.equal(await page.getByRole('radio', { name: '选择测试商品' }).isChecked(), true);
      await page.getByRole('button', { name: '编号', exact: true }).click();
      assert.deepEqual(await page.locator('tbody tr td:first-child').allTextContents(), ['2', '1']);
    }
    await page.getByRole('radio', { name: '选择测试商品' }).check();
    const buy = page.getByRole('button', { name: '购买测试商品' });
    await buy.click();
    const form = page.getByRole('form', { name: '确认购买数量' });
    const quantity = form.getByRole('spinbutton');
    assert.equal(await quantity.inputValue(), '1');
    assert.equal(await form.getByRole('button', { name: '减少购买数量' }).isDisabled(), true);
    await quantity.press('ArrowDown');
    assert.equal(await quantity.inputValue(), '1');
    await form.getByRole('button', { name: '增加购买数量' }).click();
    assert.equal(await quantity.inputValue(), '2');
    await quantity.press('ArrowDown');
    assert.equal(await quantity.inputValue(), '1');
    await quantity.fill('');
    assert.equal(await form.getByRole('button', { name: '确定' }).isDisabled(), true);
    await quantity.press('Tab');
    assert.equal(await quantity.inputValue(), '1');
    await quantity.fill('00007');
    await quantity.press('Tab');
    assert.equal(await quantity.inputValue(), '00007');
    await quantity.fill('10001');
    assert.equal(await form.getByRole('button', { name: '确定' }).isDisabled(), true);
    await quantity.press('Tab');
    assert.equal(await quantity.inputValue(), '10000');
    assert.equal(orders.length, 0);
    await quantity.fill('37');
    await form.getByRole('button', { name: '取消' }).click();
    assert.equal(orders.length, 0);
    await page.getByRole('tab', { name: kind === 'fish' ? '种子' : '鱼苗', exact: true }).click();
    await page.getByRole('radio', { name: '选择测试商品' }).check();
    await buy.click();
    assert.equal(await quantity.inputValue(), '37');
    await form.getByRole('button', { name: '取消' }).click();
    await page.getByRole('tab', { name: kind === 'fish' ? '鱼苗' : '种子', exact: true }).click();
    await buy.click();
    await quantity.fill('9999');
    await quantity.press('ArrowUp');
    await quantity.press('ArrowUp');
    assert.equal(await quantity.inputValue(), '10000');
    assert.equal(await form.getByRole('button', { name: '增加购买数量' }).isDisabled(), true);
    await form.getByRole('button', { name: '减少购买数量' }).click();
    assert.equal(await quantity.inputValue(), '9999');
    await form.getByRole('button', { name: '增加购买数量' }).click();
    if (kind === 'seed') await page.getByRole('radio', { name: '选择另一种子' }).check();
    await form.getByRole('button', { name: '确定' }).click();
    await page.getByText('购买已确认').waitFor();
    assert.deepEqual(orders, [{ kind, id: kind === 'seed' ? 99 : 7, count: 10000, currency: 'coins', maxUnitPrice: 30 }]);
    if (kind === 'seed') {
      await page.getByRole('tab', { name: '装饰', exact: true }).click();
      const selectedBuy = page.getByRole('button', { name: '购买选中装饰' });
      const allBuy = page.getByRole('button', { name: '购买未购装饰' });
      const refill = () => page.waitForResponse(response => response.url().endsWith('/shop/catalog?kind=decor'));
      await Promise.all([refill(), selectedBuy.click()]);
      assert.equal(orders.length, 1);
      const boxes = page.getByRole('checkbox', { name: '选择同号装饰' });
      await boxes.nth(1).check();
      assert.equal(await boxes.first().isChecked(), false);
      await page.getByRole('button', { name: '购价', exact: true }).click();
      assert.equal(await boxes.first().isChecked(), true);
      await allBuy.click();
      await page.getByText('确定要大量购买吗？').waitFor();
      await page.getByRole('button', { name: '取消' }).click();
      assert.equal(orders.length, 1);
      assert.equal(await boxes.first().isChecked(), true);
      assert.equal(await boxes.nth(1).isChecked(), false);
      await Promise.all([refill(), selectedBuy.click()]);
      assert.deepEqual(orders[1], { kind: 'decor', ids: [17], occurrences: [1], maxPrice: 50 });
      await allBuy.click();
      await Promise.all([refill(), page.getByRole('button', { name: '确认购买' }).click()]);
      assert.deepEqual(orders[2], { kind: 'decor', ids: [17, 17], occurrences: [0, 1], maxPrice: 70 });
    }
    await page.close();
  }
} finally {
  await browser.close();
}
