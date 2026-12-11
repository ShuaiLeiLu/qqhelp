import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';

const require = createRequire(import.meta.url);
const { build } = require('esbuild');
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const root = fileURLToPath(new URL('../', import.meta.url));

const entrySource = `
import React, { useState } from 'react';
import { createRoot } from 'react-dom/client';
import { LandPlantingSettings } from './src/components/LandPlantingSettings';
import { FarmLandQuickBar } from './src/components/FarmLandQuickBar';
import { TimeFarmQuickBar } from './src/components/TimeFarmQuickBar';

function Harness() {
  const [rules, setRules] = useState({});
  const [rangeRules, setRangeRules] = useState('1-3=#1');
  const [strategy, setStrategy] = useState({ refuseHarvestIds: [10001], refuseDigIds: [], gloveWeekdays: [1], secondSeasonWeekdays: [] });
  return (
    <div>
      <LandPlantingSettings
        accountId={7}
        domain="farm"
        value={rules}
        defaults={{ autoPlantSeed: true, landPlantStrategy: '节气种子', landPlantFallback: '白萝卜' }}
        onChange={setRules}
        rangeRules={rangeRules}
        onRangeRulesChange={setRangeRules}
        strategy={strategy}
        onStrategyChange={setStrategy}
      />
      <FarmLandQuickBar accountId={7} landIds={[1, 2, 3]} />
      <TimeFarmQuickBar
        accountId={7}
        status={{
          running: false,
          panelBusy: false,
          now: 1735000000,
          lands: [{ landId: 1, seedName: '节气梅花', state: '生长阶段 3', ripeIn: 1200 }],
          logs: [{ ts: 1735000000, text: '时光地 1 块已同步' }],
          steal: { running: false, lastRunAt: 1735000000, summary: '今日累计 2/10' },
        }}
      />
      <pre id="state">{JSON.stringify({ rangeRules, strategy })}</pre>
    </div>
  );
}
createRoot(document.getElementById('app')).render(<Harness />);
`;

const bundle = await build({
  stdin: { contents: entrySource, resolveDir: root, loader: 'tsx' },
  bundle: true,
  write: false,
  nodePaths: process.env.NODE_PATH ? process.env.NODE_PATH.split(':').filter(Boolean) : undefined,
  define: { 'process.env.NODE_ENV': '"production"' },
});

const browser = await chromium.launch({ executablePath: process.env.CHROMIUM_PATH, headless: true });
try {
  const page = await browser.newPage();
  const requests = [];

  await page.route('**/*', async (route) => {
    const req = route.request();
    const url = new URL(req.url());
    assert.equal(url.origin, 'http://offline.test');
    if (url.pathname === '/') {
      return route.fulfill({ contentType: 'text/html', body: '<main id="app"></main><script src="/app.js"></script>' });
    }
    if (url.pathname === '/app.js') {
      return route.fulfill({ contentType: 'text/javascript', body: bundle.outputFiles[0].text });
    }
    if (url.pathname === '/api/accounts/7') {
      return route.fulfill({ json: { status: { farm: { lands: [{ landId: 1, bitmap2: 0 }, { landId: 2, bitmap2: 1 }], timeLands: [] } } } });
    }
    if (url.pathname === '/api/accounts/7/land-plant/panel' && req.method() === 'POST') {
      const body = req.postDataJSON();
      requests.push(['land-panel', body]);
      return route.fulfill({ json: { ok: true, actions: 1, summary: `菜地面板完成:${body.action}` } });
    }
    if (url.pathname === '/api/accounts/7/time-farm/action' && req.method() === 'POST') {
      const body = req.postDataJSON();
      requests.push(['time-farm', body]);
      return route.fulfill({ json: { result: { ok: true, actions: 1, summary: `时光操作完成:${body.action}` } } });
    }
    if (url.pathname === '/api/accounts/7/timeyard') {
      requests.push(['timeyard', null]);
      return route.fulfill({ json: { ok: true, level: 4, silver: 2500 } });
    }
    return route.abort();
  });

  await page.goto('http://offline.test/');
  await page.getByLabel('菜地快捷操作栏').waitFor();

  // 1) Static DOM guard: zero plugin/author/donation words or assets
  const bodyText = await page.locator('body').innerText();
  for (const banned of ['插件', '番茄', '毛巴马', '戒版', '赞赏码', 'donation.png', 'shark-land-plant-author']) {
    assert.equal(bodyText.includes(banned), false, `Forbidden token found in DOM: ${banned}`);
  }

  // 2) LandPlantingSettings range rule helper & weekday toggle
  await page.getByRole('button', { name: '#2', exact: true }).click();
  await page.getByRole('button', { name: '追加规则' }).click();
  const stateJson = JSON.parse(await page.locator('#state').innerText());
  assert.equal(stateJson.rangeRules, '1-3=#1|1-6=#2');

  // 3) FarmLandQuickBar requires confirmation before sending dig with confirmed:true
  const landBar = page.getByLabel('菜地快捷操作栏');
  await landBar.getByRole('button', { name: '同步菜地' }).click();
  await landBar.getByRole('button', { name: '一键铲除' }).click();
  assert.equal(requests.filter(([k, b]) => k === 'land-panel' && b.action === 'dig').length, 0);
  await landBar.getByRole('button', { name: '确认执行' }).click();
  await page.waitForFunction(() => document.body.innerText.includes('菜地面板完成:dig'));
  const digCall = requests.find(([k, b]) => k === 'land-panel' && b.action === 'dig');
  assert.ok(digCall);
  assert.equal(digCall[1].confirmed, true);

  // 4) TimeFarmQuickBar dispatches score/steal/yard and confirms ripen
  const timeBar = page.getByLabel('时光农地与节气操作条');
  await timeBar.getByRole('button', { name: '节气控分' }).click();
  await timeBar.getByRole('button', { name: '同步小院' }).click();
  await timeBar.getByRole('button', { name: '一键秒熟' }).click();
  assert.equal(requests.filter(([k, b]) => k === 'time-farm' && b.action === 'ripen').length, 0);
  await timeBar.getByRole('button', { name: '确认执行' }).click();
  await page.waitForFunction(() => document.body.innerText.includes('时光操作完成:ripen'));
  const ripenCall = requests.find(([k, b]) => k === 'time-farm' && b.action === 'ripen');
  assert.equal(ripenCall[1].confirmed, true);
  await timeBar.getByRole('button', { name: '展开节气概览' }).click();
  assert.ok((await timeBar.innerText()).includes('今日累计 2/10'));
  assert.ok((await timeBar.innerText()).includes('时光地 1 块已同步'));

  console.log('farm-land-plant.mjs PASS');
} finally {
  await browser.close();
}
