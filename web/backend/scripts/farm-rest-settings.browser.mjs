import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import test from 'node:test';
import { fileURLToPath } from 'node:url';

const frontend = fileURLToPath(new URL('../../frontend/', import.meta.url));
const require = createRequire(new URL('../../frontend/package.json', import.meta.url));
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || process.env.PLAYWRIGHT_CORE || 'playwright-core');

test('农场系统设置限幅保存及跨页快捷保存', async t => {
  const { outputFiles } = await require('esbuild').build({
    stdin: { resolveDir: frontend, loader: 'tsx', contents: `
      import React from 'react';
      import { createRoot } from 'react-dom/client';
      import { OptionFormPanel } from './src/components/OptionFormPanel';
      import { ActivitiesView } from './src/components/ActivitiesView';
      import { System20View } from './src/components/System20View';
      import { MainWorkspace } from './src/components/MainWorkspace';
      const status = { serverTime: Date.now(), farm: { lands: [] }, ranch: { animals: [], friends: [] } };
      function App() {
        const [options, setOptions] = React.useState(window.initial);
        const props = { id: 1, options, status, ranchTimeMode: [false, () => {}], onSavedOptions: setOptions };
        if (location.pathname === '/system20') return <System20View {...props}/>;
        if (location.pathname === '/workspace') return <MainWorkspace {...props} visible tab="NC"/>;
        if (location.pathname === '/activities') {
          return <ActivitiesView id={1} options={options} onSavedOptions={setOptions}/>;
        }
        return <OptionFormPanel id={1} domain="farm" initialTab="System" options={options} onSaved={setOptions}/>;
      }
      createRoot(document.querySelector('main')).render(<App/>);` },
    jsx: 'automatic', bundle: true, write: false, define: { 'process.env.NODE_ENV': '"production"' },
  });
  const browser = await chromium.launch({ executablePath: process.env.CHROMIUM_PATH });
  t.after(() => browser.close());
  const context = await browser.newContext();
  const page = await context.newPage();
  const options = { farm: { scanFriendRestHigh: 20, scanFriendRest: true, workUntil: false }, ranch: {}, global: {} };
  const writes = [];
  const payloads = [];
  await context.route('**/*', async route => {
    const req = route.request();
    const path = new URL(req.url()).pathname;
    if (['/', '/activities', '/system20', '/workspace'].includes(path)) return route.fulfill({ contentType: 'text/html; charset=utf-8',
      body: '<main></main><script>window.initial=' + JSON.stringify(options) + '</script><script src="/app.js"></script>' });
    if (path === '/app.js') return route.fulfill({ contentType: 'text/javascript', body: outputFiles[0].text });
    if (path === '/api/accounts/1/options' && req.method() === 'PUT') {
      const payload = req.postDataJSON();
      payloads.push(payload);
      const { farm } = payload;
      writes.push(farm.scanFriendRestHigh);
      Object.assign(options.farm, farm);
      return route.fulfill({ json: { options } });
    }
    if (path === '/api/accounts/1/activities') return route.fulfill({ json: { items: [] } });
    return route.abort();
  });
  await page.goto('http://settings.test/');
  const input = page.getByRole('spinbutton', { name: /翻阅休息上限/ });
  assert.equal(await input.inputValue(), '25');
  assert.equal(options.farm.scanFriendRestHigh, 20);
  assert.deepEqual(writes, []);
  const save = page.getByRole('button', { name: '保存设置', exact: true });
  for (const [typed, expected] of [[undefined, 25], ['46', 45], ['31', 31], ['19', 25]]) {
    if (typed !== undefined) await input.fill(typed);
    await save.click();
    await page.getByText('农场设置已保存', { exact: true }).waitFor();
    assert.equal(options.farm.scanFriendRestHigh, expected);
    await page.reload();
    assert.equal(await input.inputValue(), String(expected));
  }
  assert.deepEqual(writes, [25, 45, 31, 25]);
  const phaseFields = page.locator('.mac-setting-row').filter({ hasText: '循环工作与自动休息' }).getByRole('spinbutton');
  const stop = page.getByRole('spinbutton', { name: '累计工作定时停止' });
  for (const [work, rest, minutes] of [[1, 2, 3], [999, 999, 9999], [0, 0, 0]]) {
    await phaseFields.nth(0).fill(String(work));
    await phaseFields.nth(1).fill(String(rest));
    await stop.fill(String(minutes));
    await phaseFields.nth(0).fill('1000');
    await phaseFields.nth(1).fill('1000');
    await stop.fill('10000');
    await save.click();
    await page.getByText('农场设置已保存', { exact: true }).waitFor();
    assert.deepEqual([options.farm.workMinutes, options.farm.restDelayMinutes, options.farm.workUntilMinutes],
      [work, rest, minutes]);
    await page.reload();
  }
  const activities = await context.newPage();
  await activities.goto('http://settings.test/activities');
  const lottery = activities.getByRole('checkbox', { name: '自动免费抽奖' });
  await lottery.waitFor();
  const system20 = await context.newPage();
  await system20.goto('http://settings.test/system20');
  await system20.getByRole('tab', { name: '矿山', exact: true }).click();
  const workspace = await context.newPage();
  await workspace.goto('http://settings.test/workspace');
  await workspace.getByRole('tab', { name: '节气系统', exact: true }).click();
  const closeIsMin = page.getByLabel('关闭时最小化', { exact: true });
  await closeIsMin.click();
  await save.click();
  await page.getByText('农场设置已保存', { exact: true }).waitFor();
  assert.equal(options.farm.closeIsMin, true);
  const saved = activities.waitForResponse(r => r.request().method() === 'PUT');
  await lottery.click();
  await saved;
  assert.deepEqual(payloads.at(-1), { farm: { activityAutoLottery: true } });
  for (const [tab, fields] of [
    [system20, { mineAutoEnable: true }],
    [workspace, { autoHbOrderCommit: true, jieqiScoreReward: true }],
  ]) {
    const response = tab.waitForResponse(r => r.request().method() === 'PUT');
    await tab.getByTitle('已暂停，点击恢复自动托管', { exact: true }).click();
    await response;
    assert.deepEqual(payloads.at(-1), { farm: fields });
  }
  await page.reload();
  assert.equal(await closeIsMin.getAttribute('aria-checked'), 'true');
});
