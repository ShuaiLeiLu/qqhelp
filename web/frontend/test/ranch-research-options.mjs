import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const bundle = await build({ stdin: {
  contents: `import React from 'react'; import {createRoot} from 'react-dom/client';
    import {OptionFormPanel} from './src/components/OptionFormPanel';
    function App() { const [options, setOptions] = React.useState(window.initial);
      const animals = location.search === '?animals';
      return <OptionFormPanel id={7} domain="ranch" scope={animals ? '1.0' : '2.0'} initialTab={animals ? 'Animals' : location.search ? 'HighAinmalsTree' : 'Research'} options={options} onSaved={setOptions}/>; }
    createRoot(document.querySelector('main')).render(<App/>);`,
  resolveDir: fileURLToPath(new URL('../', import.meta.url)), loader: 'tsx',
}, bundle: true, write: false, define: { 'process.env.NODE_ENV': '"production"' } });
const browser = await chromium.launch({ executablePath: process.env.CHROMIUM_PATH, headless: true });
try {
  const page = await browser.newPage();
  const options = { ranch: { woResearchTarget: '999', peResearchTarget: '202' }, farm: {}, global: {} };
  const writes = [];
  let candidateReads = 0;
  await page.route('**/*', route => {
    const url = new URL(route.request().url());
    assert.equal(url.origin, 'http://offline.test');
    if (url.pathname === '/') return route.fulfill({ contentType: 'text/html; charset=utf-8', body: '<main></main><script>window.initial=' + JSON.stringify(options) + '</script><script src="/app.js"></script>' });
    if (url.pathname === '/app.js') return route.fulfill({ contentType: 'text/javascript', body: bundle.outputFiles[0].text });
    if (url.pathname.endsWith('/mc-research-options')) {
      candidateReads++;
      return route.fulfill({ json: {
      wo: { candidates: [{ id: 101, name: '雪怪', level: 99 }], selected: '旧动物' },
      pe: { candidates: [{ id: 202, name: '食草龙', level: 8 }] },
      } });
    }
    if (url.pathname.endsWith('/options') && route.request().method() === 'PUT') {
      const changes = route.request().postDataJSON().ranch;
      writes.push(changes);
      Object.assign(options.ranch, changes);
      return route.fulfill({ json: { options } });
    }
    return route.abort();
  });
  await page.goto('http://offline.test/');
  const wo = page.getByRole('combobox', { name: '窝科研动物' });
  const pe = page.getByRole('combobox', { name: '棚科研动物' });
  await wo.locator('option[value="101"]').waitFor({ state: 'attached' });
  assert.equal(await wo.inputValue(), '0');
  assert.deepEqual(await wo.locator('option').allTextContents(), ['随机', '[99级]雪怪']);
  assert.equal(await pe.inputValue(), '202');
  await page.reload();
  await wo.locator('option[value="101"]').waitFor({ state: 'attached' });
  assert.deepEqual(writes, []);
  await page.getByRole('button', { name: '大厅 | 大树 | 花园', exact: true }).click();
  await page.getByRole('button', { name: '科研设置', exact: true }).click();
  assert.equal(await wo.inputValue(), '0');
  assert.equal(candidateReads, 2);
  await page.getByRole('button', { name: '大厅 | 大树 | 花园', exact: true }).click();
  await page.getByRole('button', { name: '保存设置', exact: true }).click();
  await page.getByText('牧场设置已保存', { exact: true }).waitFor();
  assert.deepEqual(writes, [{ woResearchTarget: '0' }]);
  options.ranch.woResearchTarget = '101';
  options.ranch.peResearchTarget = '888';
  await page.goto('http://offline.test/?hall');
  await page.getByRole('button', { name: '保存设置', exact: true }).click();
  await page.getByText('牧场设置已保存', { exact: true }).waitFor();
  assert.deepEqual(writes[1], { peResearchTarget: '0' });
  options.ranch.highFeedBuyMode = '金币购买饲料';
  await page.reload();
  const coins = page.getByRole('switch', { name: '金币购买饲料', exact: true });
  const coupons = page.getByRole('switch', { name: '点券购买饲料', exact: true });
  await coins.waitFor({ timeout: 3000 });
  assert.equal(await coins.isChecked(), true);
  assert.equal(await coupons.isChecked(), false);
  for (const [toggle, expected, coinOn, couponOn] of [
    [coupons, '金币优先，失败时用点券', true, true], [coins, '点券购买饲料', false, true],
    [coupons, '不购买', false, false], [coins, '金币购买饲料', true, false],
  ]) {
    const count = writes.length;
    await toggle.click();
    assert.equal(writes.length, count);
    await Promise.all([
      page.waitForResponse(response => response.url().endsWith('/options') && response.request().method() === 'PUT'),
      page.getByRole('button', { name: '保存设置', exact: true }).click(),
    ]);
    assert.deepEqual(writes[count], { highFeedBuyMode: expected });
    await page.reload();
    assert.equal(await coins.isChecked(), coinOn);
    assert.equal(await coupons.isChecked(), couponOn);
  }
  console.log('Both hall feed currency switches saved and restored all four modes.');
  options.ranch.birdDispatchRewards = ['经验'];
  options.ranch.birdLevelUpRewards = ['金币'];
  await page.reload();
  const dispatch = page.getByRole('group', { name: '自动派遣哪种奖励的飞鸟觅食', exact: true });
  const upgrade = page.getByRole('group', { name: '自动升级哪种奖励的飞鸟', exact: true });
  const rewardNames = ['金钻', '金币', '经验', '精力', '点券', '奇遇币'];
  async function checkSelection(group, expected) {
    assert.equal(await group.getByRole('checkbox').count(), rewardNames.length);
    for (const reward of rewardNames) {
      assert.equal(await group.getByRole('checkbox', { name: reward, exact: true }).isChecked(), expected.includes(reward));
    }
  }
  await dispatch.waitFor({ timeout: 3000 });
  await checkSelection(dispatch, ['经验']);
  await checkSelection(upgrade, ['金币']);
  for (const [group, reward, key, expected] of [
    [dispatch, '金钻', 'birdDispatchRewards', ['金钻', '经验']],
    [upgrade, '金币', 'birdLevelUpRewards', []],
  ]) {
    const count = writes.length;
    await group.getByRole('checkbox', { name: reward, exact: true }).click();
    assert.equal(writes.length, count);
    await Promise.all([
      page.waitForResponse(response => response.url().endsWith('/options') && response.request().method() === 'PUT'),
      page.getByRole('button', { name: '保存设置', exact: true }).click(),
    ]);
    assert.deepEqual(writes[count], { [key]: expected });
    await page.reload();
    await checkSelection(dispatch, ['金钻', '经验']);
    await checkSelection(upgrade, key === 'birdDispatchRewards' ? ['金币'] : []);
  }
  console.log('Bird dispatch and upgrade checkboxes saved independently and restored all twelve states.');
  Object.assign(options.ranch, { mcBookAnimal: true, lightAllAnimals: true, mchBookAnimal: true, autoGoldAnimal: false });
  await page.goto('http://offline.test/?animals');
  const atlas = page.getByRole('switch', { name: '点亮图鉴', exact: true });
  const threeStars = page.getByRole('switch', { name: '点亮 3 星', exact: true });
  const goldAtlas = page.getByRole('switch', { name: '点亮金钻窝棚图鉴', exact: true });
  const goldStock = page.getByRole('switch', { name: '自动放养金钻窝棚动物', exact: true });
  for (const enabled of [false, true]) {
    await atlas.click();
    await Promise.all([
      page.waitForResponse(response => response.url().endsWith('/options') && response.request().method() === 'PUT'),
      page.getByRole('button', { name: '保存设置', exact: true }).click(),
    ]);
    assert.deepEqual(writes.at(-1), { mcBookAnimal: enabled, workUntil: false });
    await page.reload();
    assert.equal(await atlas.isChecked(), enabled);
    for (const child of [threeStars, goldAtlas]) {
      assert.equal(await child.isChecked(), true);
      assert.equal(await child.isEnabled(), enabled);
    }
    assert.equal(await goldStock.isChecked(), false);
    assert.equal(await goldStock.isEnabled(), true);
  }
  console.log('Atlas enable/disable preserved its child selections and the independent gold stocking switch.');
  for (const [once, enabled, displayed] of [[false, true, true], [true, true, false], [true, false, false], [false, false, false]]) {
    Object.assign(options.ranch, { onlyOneTime: once, workUntil: enabled, workUntilMinutes: 45 });
    const count = writes.length;
    await page.reload();
    await page.getByRole('button', { name: '系统设置', exact: true }).click();
    assert.equal(await page.getByRole('switch', { name: '定时停止仅本次有效' }).isChecked(), once);
    assert.equal(await page.getByRole('switch', { name: '累计工作定时停止' }).isChecked(), displayed);
    assert.equal(writes.length, count);
  }
  console.log('Ranch timer settings reopened with the native one-time checkbox behavior.');
  Object.assign(options.ranch, { checkServerTime: true, checkServerTimeMinutes: 120 });
  await page.reload();
  await page.getByRole('button', { name: '系统设置', exact: true }).click();
  const clockToggle = page.getByRole('switch', { name: '自动校对服务器时间', exact: true });
  const clockMinutes = page.getByRole('spinbutton', { name: '自动校对服务器时间', exact: true });
  const beforeClock = writes.length;
  await clockMinutes.fill('47');
  await clockToggle.click();
  assert.equal(await clockMinutes.isDisabled(), true);
  assert.equal(await clockMinutes.inputValue(), '47');
  assert.equal(writes.length, beforeClock);
  await page.getByRole('button', { name: '保存设置', exact: true }).click();
  await page.getByText('牧场设置已保存', { exact: true }).waitFor();
  assert.equal(writes.at(-1).checkServerTime, false);
  assert.equal(writes.at(-1).checkServerTimeMinutes, 47);
  await page.reload();
  await page.getByRole('button', { name: '系统设置', exact: true }).click();
  assert.equal(await clockMinutes.isDisabled(), true);
  await clockToggle.click();
  assert.equal(await clockMinutes.isEnabled(), true);
  assert.equal(await clockMinutes.inputValue(), '47');
  Object.assign(options.ranch, { workMinutes: 30.75, restDelayMinutes: 2.5, checkServerTimeMinutes: 9.75 });
  await page.reload();
  await page.getByRole('button', { name: '系统设置', exact: true }).click();
  const minutes = page.locator('.mac-setting-row').filter({ hasText: '循环工作与自动休息' }).getByRole('spinbutton');
  assert.equal(await minutes.nth(0).inputValue(), '30');
  assert.equal(await minutes.nth(1).inputValue(), '2');
  assert.equal(options.ranch.workMinutes, 30.75);
  await page.getByRole('button', { name: '保存设置', exact: true }).click();
  await page.getByText('牧场设置已保存', { exact: true }).waitFor();
  assert.equal(writes.at(-1).workMinutes, 30);
  assert.equal(writes.at(-1).restDelayMinutes, 2);
  assert.equal(writes.at(-1).checkServerTimeMinutes, 9);
  for (const [edited, value, expected] of [[0, '17', [17, 2]], [1, '7', [30, 7]]]) {
    Object.assign(options.ranch, { workMinutes: 30.75, restDelayMinutes: 2.5 });
    const before = writes.length;
    await page.reload();
    await page.getByRole('button', { name: '系统设置', exact: true }).click();
    await minutes.nth(edited).fill(value);
    assert.equal(writes.length, before);
    assert.equal(options.ranch.workMinutes, 30.75);
    assert.equal(options.ranch.restDelayMinutes, 2.5);
    await page.getByRole('button', { name: '保存设置', exact: true }).click();
    await page.getByText('牧场设置已保存', { exact: true }).waitFor();
    assert.equal(writes.length, before + 1);
    assert.deepEqual([writes.at(-1).workMinutes, writes.at(-1).restDelayMinutes], expected);
    await page.reload();
    await page.getByRole('button', { name: '系统设置', exact: true }).click();
    assert.deepEqual([await minutes.nth(0).inputValue(), await minutes.nth(1).inputValue()], expected.map(String));
  }
  for (const [raw, shown] of [['9007199254741027', 35], [5, 10], [6700, 6600]]) {
    options.ranch.autoBuyFoodLow = raw;
    await page.reload();
    const count = writes.length;
    await page.getByRole('button', { name: '基本设置', exact: true }).click();
    const grass = page.getByRole('spinbutton', { name: '牧草低于阈值时自动加满' });
    assert.equal(await grass.inputValue(), String(shown));
    assert.equal(writes.length, count);
    await page.getByRole('button', { name: '保存设置', exact: true }).click();
    await page.getByText('牧场设置已保存', { exact: true }).waitFor();
    assert.equal(writes.at(-1).autoBuyFoodLow, shown);
  }
  console.log('Pasture research fallback, candidate labels and explicit save passed.');
} finally {
  await browser.close();
}
