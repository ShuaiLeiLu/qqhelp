import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';
import { replayGemPolling } from './gem-panel-clock.mjs';

const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || process.env.GEM_PLAYWRIGHT_PATH || 'playwright-core');
const root = fileURLToPath(new URL('../', import.meta.url));
const bundle = await build({
  absWorkingDir: root,
  bundle: true,
  write: false,
  jsx: 'automatic',
  stdin: {
    loader: 'tsx',
    resolveDir: root,
    contents: `
      import { createRoot } from 'react-dom/client';
      import { NativeModulePanel } from './src/components/NativeModulePanel';
      const root = createRoot(document.querySelector('main'));
      window.statusUpdates = [];
      window.mountGem = (id = 8) => root.render(<NativeModulePanel id={id} module="mp_gem_yanling"
        onStatusUpdate={s => window.statusUpdates.push(s)}
        title="宝石合成" quickActions={[{label:'同步宝石背包', actionId:'gem_sync'}]} />);
      window.unmountGem = () => root.render(null);
      window.mountGem();
    `,
  },
});

const types = ['红玛瑙', '绿翡翠', '蓝水晶', '虎眼石'].map((type, index) => ({
  type,
  target: 8,
  running: false,
  levels: Array.from({ length: 9 }, (_, i) => ({
    lv: i + 1,
    count: i === 0 ? 3 : i === 8 ? (index === 0 ? 3 : 0) : i + 2 * index,
    id: i < 7 ? 2786 + 7 * index + i : [2821, 2825, 2823, 2827][index] + i - 7,
  })),
}));

const actions = [];
const errors = [];
const browser = await chromium.launch({
  headless: true,
  executablePath: process.env.CHROMIUM_PATH || process.env.GEM_CHROME_PATH,
});
try {
  const page = await browser.newPage();
  let releasePanel;
  let synthCost;
  const firstSnapshot = new Promise((resolve) => { releasePanel = resolve; });
  let delayedAction;

  function holdAction(name) {
    let release;
    let started;
    const wait = new Promise((resolve) => { release = resolve; });
    const received = new Promise((resolve) => { started = resolve; });
    delayedAction = { name, wait, started };
    return { release, received };
  }

  page.on('pageerror', (error) => errors.push(String(error)));
  await page.route('**/*', async (route) => {
    const url = new URL(route.request().url());
    assert.equal(url.hostname, 'gem.test');
    if (url.pathname === '/') return route.fulfill({ contentType: 'text/html', body: '<main></main>' });
    let data;
    if (url.pathname.endsWith('/panel')) {
      await firstSnapshot;
      data = { types, synthCost, status: 'done', equipGems: { 17: 2 } };
    } else if (url.pathname.endsWith('/action')) {
      const input = route.request().postDataJSON();
      actions.push(input);
      if (input.action === delayedAction?.name) {
        const held = delayedAction;
        delayedAction = undefined;
        held.started();
        await held.wait;
      }
      if (input.action === 'gem_start_type' || input.action === 'gem_stop_type') {
        types.find((t) => t.type === input.payload.type).running = input.action === 'gem_start_type';
      }
      data = {
        result: input.payload?.id === 2822 ? { ok: false, message: '已是最高等级，无法合成' } : { ok: true, message: '完成' },
        snapshot: null,
      };
    } else {
      assert.ok(url.pathname.endsWith('/mp_gem_yanling'), `unexpected route ${url.pathname}`);
      data = { ok: true, metrics: [], rows: [], columns: [] };
    }
    return route.fulfill({ json: data });
  });

  await page.goto('http://gem.test/');
  await page.addScriptTag({ content: bundle.outputFiles[0].text });
  const button = (name) => page.getByRole('button', { name, exact: true });
  await page.getByText('空闲', { exact: true }).waitFor();
  assert.match(await page.getByRole('alert').innerText(), /暂未同步/);
  assert.equal(/插件|王叔|戒版|柠檬|婷婷|赞赏码/.test(await page.locator('main').innerText()), false);

  releasePanel();
  await page.getByText('守卫 17 · 2 颗').waitFor();
  assert.equal(await page.getByRole('alert').count(), 0);
  assert.equal(await button('合成').count(), 36);

  await button('合成').nth(32).click();
  await page.getByText('已是最高等级，无法合成', { exact: false }).first().waitFor();
  await button('同步宝石背包').click();

  const single = holdAction('gem_single');
  await button('合成').first().click();
  await single.received;
  assert.equal(await button('合成').first().isDisabled(), true);
  assert.equal(await button('一键').first().isEnabled(), true);
  single.release();

  await page.getByLabel('红玛瑙目标').selectOption('3');
  const start = holdAction('gem_start_type');
  await button('自动合成').first().click();
  await start.received;
  await page.getByLabel('红玛瑙目标').selectOption('5');
  start.release();
  await page.getByText('红玛瑙 自动合成已启动(目标5级)', { exact: true }).waitFor();
  await button('停止').click();

  await page.getByLabel('守卫编号').fill('-1');
  await button('逐孔装载').click();
  await page.getByRole('alert').waitFor();
  await page.getByLabel('守卫编号').fill('17');
  await button('逐孔装载').click();
  await page.getByLabel('守卫编号').fill('');
  await button('逐孔卸载（所有等级）').click();

  assert.ok(actions.some((a) => a.action === 'gem_embed_all' && a.payload.heroIndex === 17));
  assert.ok(actions.some((a) => a.action === 'gem_ungem_all' && a.payload.heroIndex === 0));
  assert.equal(/插件|王叔|戒版|柠檬|婷婷|赞赏码/.test(await page.locator('main').innerText()), false);
  assert.deepEqual(errors, []);

  await replayGemPolling(browser, bundle.outputFiles[0].text);
  console.log('原生宝石面板浏览器离线回放通过');
} finally {
  await browser.close();
}
