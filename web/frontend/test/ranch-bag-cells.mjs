import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const bundle = await build({ stdin: {
  contents: `import React from 'react'; import {createRoot} from 'react-dom/client'; import {BagView} from './src/components/BagView';
    function App() {
      const [visible, setVisible] = React.useState(true);
      const [revision, setRevision] = React.useState(0);
      return <><button onClick={() => setVisible(!visible)}>切换背包</button><button onClick={() => setRevision(revision+1)}>重新授权</button>
        <BagView key={revision} id={7} domain="MC" visible={visible}/></>;
    } createRoot(document.querySelector('main')).render(<App/>);`,
  resolveDir: fileURLToPath(new URL('../', import.meta.url)), loader: 'tsx',
}, bundle: true, write: false, define: { 'process.env.NODE_ENV': '"production"' } });
const browser = await chromium.launch({ executablePath: process.env.CHROMIUM_PATH, headless: true });
try {
  const page = await browser.newPage();
  const reads = [];
  const sales = [];
  const locks = [];
  await page.route('**/*', route => {
    const url = new URL(route.request().url());
    assert.equal(url.origin, 'http://offline.test');
    if (url.pathname === '/') return route.fulfill({ contentType: 'text/html', body: '<main></main><script src="/app.js"></script>' });
    if (url.pathname === '/app.js') return route.fulfill({ contentType: 'text/javascript', body: bundle.outputFiles[0].text });
    if (url.pathname === '/api/accounts/7/mc-bag') {
      const tab = url.searchParams.get('tab');
      reads.push([tab, url.searchParams.get('opening')]);
      if (tab === 'mctools') return route.fulfill({ json: { cubs: [], tools: [{ id: 8, name: '普通罐头', num: 4, desc: '' }] } });
      if (tab === 'cubs') return route.fulfill({ json: { cubs: [], tools: [] } });
      return route.fulfill({ json: {
      cubs: [
        { id: 31, name: '肉鸡', house: 'wo', saleLocked: true, raiseLocked: false, bookLit: true, level: 3, num: 2000, price: 12345, desc: '' },
        { id: 32, name: '羊', house: 'pe', saleLocked: false, raiseLocked: true, bookLit: false, level: 2, num: 1, price: 12, desc: '测试' },
        { id: 31, name: '金钻动物', house: 'wo', houseLabel: '金钻窝', saleLocked: false, raiseLocked: false, bookLit: null, level: 1, num: 1, price: 1, desc: '' },
      ],
      tools: [{ id: 8, name: '普通罐头', num: 0, desc: '' }, { id: 8, name: '普通罐头', num: 123456, desc: '' }],
    } });
    }
    if (url.pathname === '/api/accounts/7/mc-sell-cub') {
      sales.push(route.request().postDataJSON());
      return route.fulfill({ json: { message: '已确认卖出选中行', cubs: [] } });
    }
    if (url.pathname === '/api/accounts/7/mc-bag/lock') {
      const { kind, ids, rowLocks } = route.request().postDataJSON();
      locks.push({ kind, ids, rowLocks });
      return route.fulfill({ json: { message: '锁选行' + locks.length,
        changes: ids.map((id, index) => ({ id, locked: !rowLocks[index] })) } });
    }
    return route.abort();
  });
  await page.goto('http://offline.test/');
  const row = name => page.getByRole('row').filter({ has: page.getByRole('checkbox', { name: '选择 ' + name, exact: true }) });
  await row('肉鸡').waitFor();
  assert.deepEqual((await row('肉鸡').getByRole('cell').allTextContents()).slice(3), ['√', '', '√', '3', '2000', '12345', '']);
  assert.deepEqual((await row('羊').getByRole('cell').allTextContents()).slice(3), ['', '√', '', '2', '1', '12', '测试']);
  await row('肉鸡').getByRole('checkbox').check();
  await page.getByText('当前选定动物总价：24690000', { exact: true }).waitFor();
  const toggle = page.getByRole('button', { name: '切换背包' });
  await toggle.click();
  await toggle.click();
  assert.equal(await row('肉鸡').getByRole('checkbox').isChecked(), true);
  assert.deepEqual(reads, [['both', '1']]);
  const names = page.locator('tbody tr td:nth-child(2)');
  const sort = name => page.getByRole('button', { name, exact: true }).click();
  assert.equal(await row('金钻动物').getByRole('cell').nth(2).innerText(), '金钻窝');
  await sort('窝/棚');
  assert.deepEqual(await names.allTextContents(), ['肉鸡', '羊', '金钻动物']);
  await sort('点亮');
  assert.deepEqual(await names.allTextContents(), ['羊', '金钻动物', '肉鸡']);
  await sort('不养');
  assert.equal(await names.first().innerText(), '羊');
  await sort('不卖');
  assert.equal(await names.last().innerText(), '肉鸡');
  assert.equal(await row('肉鸡').getByRole('checkbox').isChecked(), true);
  await page.getByRole('tab', { name: /我的罐头/ }).click();
  const tool = page.getByRole('row').filter({ has: page.getByRole('cell', { name: '普通罐头' }) });
  assert.deepEqual(await tool.getByRole('cell').allTextContents(), ['1', '普通罐头', '0', '', '2', '普通罐头', '123456', '']);
  await sort('数量');
  assert.deepEqual(await tool.getByRole('cell').allTextContents(), ['2', '普通罐头', '123456', '', '1', '普通罐头', '0', '']);
  const refresh = page.getByRole('button', { name: '刷新', exact: true });
  await refresh.click();
  await tool.getByRole('cell', { name: '4', exact: true }).waitFor();
  await page.getByRole('tab', { name: /我的幼崽/ }).click();
  assert.equal(await row('肉鸡').getByRole('checkbox').isChecked(), true);
  assert.equal(await names.last().innerText(), '肉鸡');
  await page.getByText('当前选定动物总价：24690000', { exact: true }).waitFor();
  await refresh.click();
  await page.getByText('暂无牧场幼崽库存', { exact: true }).waitFor();
  await page.getByRole('tab', { name: /我的罐头/ }).click();
  assert.deepEqual(await tool.getByRole('cell').allTextContents(), ['1', '普通罐头', '4', '']);
  await toggle.click();
  const filling = page.waitForResponse(response => response.url().includes('tab=cubs&opening=1'));
  await toggle.click();
  await filling;
  assert.equal(await page.getByRole('tab', { name: /我的罐头/ }).getAttribute('aria-selected'), 'true');
  assert.deepEqual(reads, [['both', '1'], ['mctools', null], ['cubs', null], ['cubs', '1']]);
  await page.getByRole('button', { name: '重新授权' }).click();
  await row('肉鸡').waitFor();
  assert.equal(await row('肉鸡').getByRole('checkbox').isChecked(), false);
  assert.deepEqual(reads.at(-1), ['both', '1']);
  const readCount = reads.length;
  await row('肉鸡').getByRole('checkbox').check();
  assert.equal(await row('金钻动物').getByRole('checkbox').isChecked(), false);
  await page.getByRole('button', { name: '锁（放养）' }).click();
  await page.getByText('锁选行1', { exact: true }).waitFor();
  assert.equal(await row('肉鸡').getByRole('cell').nth(4).innerText(), '√');
  assert.equal(await row('金钻动物').getByRole('cell').nth(4).innerText(), '');
  await row('金钻动物').getByRole('checkbox').check();
  await page.getByRole('button', { name: '锁（出售）' }).click();
  await page.getByText('锁选行2', { exact: true }).waitFor();
  assert.equal(await row('肉鸡').getByRole('cell').nth(3).innerText(), '');
  assert.equal(await row('金钻动物').getByRole('cell').nth(3).innerText(), '√');
  assert.deepEqual(locks, [{ kind: 'raise', ids: [31], rowLocks: [false] },
    { kind: 'sell', ids: [31, 31], rowLocks: [true, false] }]);
  await row('金钻动物').getByRole('checkbox').uncheck();
  const sell = page.getByRole('button', { name: '卖出', exact: true });
  await sell.click();
  await page.getByRole('dialog').getByRole('button', { name: '取消', exact: true }).click();
  assert.deepEqual(sales, []);
  await sell.click();
  await page.getByRole('dialog').getByRole('button', { name: '确认卖出', exact: true }).click();
  await page.getByText('已确认卖出选中行', { exact: true }).waitFor();
  await page.getByText('暂无牧场幼崽库存', { exact: true }).waitFor();
  assert.deepEqual(sales, [{ items: [{ id: 31, num: 2000 }], saleAll: false, fromRanchWindow: true }]);
  assert.equal(reads.length, readCount);
  console.log('Pasture bag cells and selected total passed.');
} finally {
  await browser.close();
}
