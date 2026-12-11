import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const root = fileURLToPath(new URL('../', import.meta.url));

function parseDownload(text) {
  const cell = /(?:"((?:[^"]|"")*)"|([^",\r\n]*))(,|\n)/gy;
  const records = [];
  let row = [];
  while (cell.lastIndex < text.length) {
    const match = cell.exec(text);
    assert.ok(match);
    row.push(match[1] === undefined ? match[2] : match[1].replaceAll('""', '"'));
    if (match[3] === '\n') {
      records.push(row);
      row = [];
    }
  }
  assert.equal(row.length, 0);
  return records;
}

const script = await build({
  stdin: {
    contents: `
      import { createRoot } from 'react-dom/client';
      import { DreamArenaPanel } from './src/components/DreamArenaPanel';
      createRoot(document.getElementById('app')).render(<DreamArenaPanel id={3} />);
    `,
    resolveDir: root,
    loader: 'tsx',
  },
  jsx: 'automatic',
  bundle: true,
  write: false,
  define: { 'process.env.NODE_ENV': '"production"' },
});

const browser = await chromium.launch({
  headless: true,
  executablePath: process.env.CHROMIUM_PATH,
});

try {
  const page = await browser.newPage();
  const calls = [];
  const errors = [];
  const downloads = [];
  let savedOptions = {
    mpDreamArenaEnable: false,
    mpDreamArenaAutoUnset: false,
    mpDreamArenaMaxPower: 5000,
    mpDreamArenaExcludeQQs: '',
    mpDreamArenaSpecifyQQs: '',
    mpDreamArenaPkIndex: 0,
    mpDreamArenaPkPower: 0,
    mpDreamArenaMonthRewardSkip: true,
    mpDreamArenaPkQQNumbers: '',
    mpDreamArenaPkQQPower: 0,
    mpDreamArenaMinSelfRank: 0,
    mpDreamArenaGroup1: '1,2',
    mpDreamArenaGroup2: '',
    mpDreamArenaGroup3: '',
  };

  page.on('pageerror', (e) => errors.push(String(e)));
  page.on('download', (d) => downloads.push(d.suggestedFilename()));

  await page.route('**/*', async (route) => {
    const path = new URL(route.request().url()).pathname;
    if (path === '/') {
      return route.fulfill({
        contentType: 'text/html',
        body: '<meta charset="utf-8"><main id="app"></main><script src="/panel.js"></script>',
      });
    }
    if (path === '/panel.js') return route.fulfill({ contentType: 'text/javascript', body: script.outputFiles[0].text });
    assert.equal(path.includes('/shark'), false, `不得请求插件路由: ${path}`);
    assert.equal(path.includes('checkAuth'), false, `不得请求 checkAuth: ${path}`);
    assert.equal(path.includes('donation.png'), false, `不得请求赞赏码: ${path}`);

    if (path === '/api/accounts/3' && route.request().method() === 'GET') {
      return route.fulfill({ json: { account: { id: 3 }, options: { farm: savedOptions, ranch: {}, global: {} }, status: {} } });
    }
    const body = route.request().postDataJSON();
    calls.push([path, body]);
    if (path === '/api/accounts/3/options' && route.request().method() === 'PUT') {
      savedOptions = { ...savedOptions, ...body.farm };
      return route.fulfill({ json: { options: { farm: savedOptions, ranch: {}, global: {} } } });
    }
    if (path === '/api/accounts/3/native/mp_arena/action') {
      return route.fulfill({ json: { result: { ok: true, actions: 1, message: '已查询前 200 名排行榜' }, snapshot: null, status: {} } });
    }
    if (path === '/api/accounts/3/dream-arena/loadingTeam') {
      return route.fulfill({ json: { group1: '9,8', group2: '7', group3: '6' } });
    }
    if (path === '/api/accounts/3/dream-arena/up' || path === '/api/accounts/3/dream-arena/down') {
      return route.fulfill({ json: { ok: true } });
    }
    if (path === '/api/accounts/3/dream-arena/calculationTime') {
      return route.fulfill({
        json: {
          uin: '10003',
          teamList: [
            { team: '队伍1', id: 7, starRating: 5, name: '=公式注入', pk: 1, rate: 2, power: 300, v: 50, max_load: 80, skill_0: '+2' },
          ],
        },
      });
    }
    throw new Error(`unexpected path ${path}`);
  });

  await page.goto('http://offline.test/', { waitUntil: 'networkidle' });
  const text = await page.locator('main').innerText();
  assert.equal(/启用插件|激活码|赞赏码|无限PK|戒版|\[戒\]|王叔|柠檬|婷婷/.test(text), false, '去壳竞技场面板不得含插件/激活码/赞赏码文案');
  assert.equal(await page.locator('a[href*="donation"]').count(), 0);

  await page.getByLabel(/启用梦幻竞技场自动挑战/).check();
  await page.getByRole('button', { name: '保存规则', exact: true }).click();
  await page.getByText('已保存竞技场规则').waitFor();
  assert.equal(savedOptions.mpDreamArenaEnable, true);

  await page.getByRole('button', { name: '查询前 200 排行榜', exact: true }).click();
  await page.getByText('已查询前 200 名排行榜').waitFor();

  await page.getByRole('combobox', { name: '队伍', exact: true }).selectOption('4');
  await page.getByRole('button', { name: '加载游戏中配置', exact: true }).click();
  await page.getByText('已加载游戏中配置').waitFor();
  assert.equal(await page.getByLabel('阵容 1', { exact: true }).inputValue(), '9,8');
  await page.getByRole('button', { name: '一键上阵', exact: true }).click();
  await page.getByText('队伍 4 已上阵').waitFor();

  const dlPromise = page.waitForEvent('download');
  await page.getByRole('button', { name: '导出常驻队伍信息', exact: true }).click();
  const dl = await dlPromise;
  assert.equal(dl.suggestedFilename(), '矿工数据_10003_常驻.csv');
  const parsed = parseDownload(await readFile(await dl.path(), 'utf8'));
  assert.equal(parsed[1][3], "'=公式注入");
  assert.equal(parsed[1][9], "'+2");
  assert.equal(downloads.length, 1);
  assert.deepEqual(errors, []);
  console.log('原生梦幻竞技场面板回放通过（零插件/零激活码/零赞赏码/CSV 公式转义）');
} finally {
  await browser.close();
}
