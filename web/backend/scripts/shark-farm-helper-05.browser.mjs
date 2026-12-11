import assert from 'node:assert/strict';
import { test } from 'node:test';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { FarmHelperPanel } from '../src/shark/farmHelper/panel.ts';
const frontend = fileURLToPath(new URL('../../frontend/', import.meta.url));
const req = createRequire(new URL('../../frontend/package.json', import.meta.url));
const { chromium } = req(process.env.PLAYWRIGHT_CORE || 'playwright-core');
test('05 面板离线点击、配置重载和手动商店/小仙回读', {timeout:60000}, async (t) => {
  const { outputFiles } = await req('esbuild').build({
    stdin: {
      contents:
        "import { createRoot } from 'react-dom/client'; import { FarmHelperPanel } from './src/components/FarmHelperPanel'; createRoot(document.querySelector('main')).render(<FarmHelperPanel id={1}/>);",
      resolveDir: frontend,
      loader: 'tsx',
    },
    jsx: 'automatic',
    bundle: true,
    write: false,
    define: { 'process.env.NODE_ENV': '"production"' },
  });
  const browser = await chromium.launch({ headless: true, executablePath: process.env.CHROMIUM_PATH });
  t.after(() => browser.close());
  const page = await browser.newPage(),
    errors = [],
    requests = [];
  page.on('pageerror', (e) => errors.push(e.message));
  const plugin = sharkPluginById('农场助手[毛巴马]@0.7.5');
  let saved = { enabled: false, rule: plugin.defaultRule };
  const panel = new FarmHelperPanel();
  const views = [], gardenRetry = Promise.withResolvers();
  let catalogReads = 0;
  let firstGardenRead = true;
  let deityId = 92001;
  const shop = { s: 30, ref_t: 100, pkg: [{ no: 9, p: 10, limit: 0, name: '种子', num: 1 }] };
  const env = {
    now: () => 1796846400,
    qq: '101',
    rule: plugin.defaultRule,
    crops: [{ id: 40, name: '牧草' }],
    tools: [],
    farm: { farmlandStatus: [{ a: 0, b: 0, bitmap2: 0, j: 0 }] },
    gardenSnapshot() {
      if (firstGardenRead) {
        firstGardenRead = false;
        return undefined;
      }
      return { plots: [], home: { land: [], garden: [], replist: [], toollist: [], lv: 10, vcoin: 100 } };
    },
    cache: { get() {} },
    seasonal: null,
    call: async (path, data) => {
      requests.push([path, data]);
      if (path === 'cgi_farm_sx_ref') deityId = 92004;
      if (path === 'act_vipland_shop' && data.act === 'get') {
        shop.s -= shop.pkg[0].p;
        shop.pkg[0].limit = 10000;
      }
      if (path === 'act_vipland_shop' && data.act === 'ref') shop.ref_t = env.now();
      const fixture =
        path === 'query'
          ? { newland: [] }
          : path === 'cgi_vip_land'
            ? { rank: [], land: [], garden: [], replist: [], toollist: [], lv: 10, vcoin: 100 }
            : path === 'act_vipland_shop'
              ? structuredClone(shop)
              : path === 'cgi_farm_sx_list'
                ? { id: deityId, validTime: 0, item: [] }
                : path === 'cgi_farm_sx_ref'
                  ? {}
                  : assert.fail(path);
      return { ok: true, data: { ecode: 0, ...fixture } };
    },
  };
  await page.route('**/*', async (route) => {
    const rq = route.request(),
      path = decodeURIComponent(new URL(rq.url()).pathname);
    if (path === '/')
      return route.fulfill({
        contentType: 'text/html; charset=utf-8',
        body: '<main></main><script src="/app.js"></script>',
      });
    if (path === '/app.js') return route.fulfill({ contentType: 'text/javascript', body: outputFiles[0].text });
    if (path === '/api/gamedata/farm-helper/rule-catalog') {
      catalogReads++;
      return route.fulfill({ json: { crops: env.crops, choices: {} } });
    }
    if (path === '/api/accounts/1/shark') return route.fulfill({ json: { config: { [plugin.id]: saved } } });
    if (rq.method() === 'PUT' && path.endsWith('/shark/' + plugin.id)) {
      saved = rq.postDataJSON();
      return route.fulfill({ json: { state: saved } });
    }
    if (path.endsWith('/farm-helper/panel')) {
      const { view, input } = rq.postDataJSON();
      views.push(view);
      const result = await panel.run(view, input, env);
      await route.fulfill({ json: result });
      if (views.length === 6 && view === 'garden') gardenRetry.resolve();
      return;
    }
    errors.push(path);
    return route.abort();
  });
  const button = (name) => page.getByRole('button', { name, exact: true });
  const exchangeMenu = () => page.locator('details > summary').filter({ hasText: /^操作$/ });
  await page.goto('http://helper.test/', { waitUntil: 'networkidle' });
  const open = () => page.getByText('农场助手 · 毛巴马 0.7.5', { exact: true }).click();
  await open();
  await gardenRetry.promise;
  assert.deepEqual(views, ['farm','garden','vip','jieqi','xiaoxian','garden']);
  await page.getByLabel('查看',{exact:true}).selectOption('garden');
  await page.getByLabel('花园数据').selectOption('shopDatas');
  await exchangeMenu().click();
  await button('兑换').waitFor();
  await page.getByLabel('查看',{exact:true}).selectOption('farm');
  assert.equal(views.length,6);
  await page.getByLabel('启用插件').check();
  await button('展开全部').click();
  assert.equal(await page.getByLabel('积分上限').count(),0);
  await page.getByLabel('启用节气', {exact:true}).check();
  assert.equal(await page.getByLabel('显示订单原始输入').count(),0);
  await page.getByLabel('使用青铜手套').check();
  assert.equal(await page.getByLabel('延迟收获（秒）').isDisabled(),true);
  await page.getByLabel('禁止收获').check();
  assert.equal(await page.getByLabel('延迟收获（秒）').count(),0);
  await page.getByLabel('禁止收获').uncheck();
  await page.getByLabel('使用青铜手套').uncheck();
  await page.getByLabel('使用加速药水').uncheck();
  assert.equal(await page.getByLabel('使用冷却药水').isDisabled(),true);
  const saleToggle = page.getByRole('checkbox', {name:/^自动出售花藤/});
  await page.getByLabel('仓库保留数量').fill('2');
  await page.getByLabel('保留魅力值达到此数的花藤').fill('480');
  await saleToggle.uncheck();
  assert.equal(await page.getByLabel('仓库保留数量').count(),0);
  assert.equal(await page.getByLabel('保留魅力值达到此数的花藤').count(),0);
  await page.getByLabel('积分上限').fill('5000');
  await page.getByText('复制周配置', { exact: true }).click();
  page.once('dialog', (d) => d.accept());
  await button('复制到全部').click();
  const plants = page
    .locator('fieldset')
    .filter({ has: page.getByText('普通地种植规则', { exact: true }) })
    .last();
  await plants.getByRole('button', { name: '添加规则' }).click();
  await page.getByLabel('地号范围=种子编号或种子组').fill('1-2=40');
  await page.getByLabel('本期节气', { exact: true }).check();
  await button('上移 #2').click();
  assert.equal(await page.getByLabel('地号范围=种子编号或种子组').inputValue(), '1-2=#2,40');
  await button('移除 #2').click();
  await button('确定').click();
  await button('保存').click();
  await page.getByRole('status').filter({ hasText: '已保存' }).waitFor();
  assert.equal(saved.rule.garden_auto_sale,false);
  assert.equal(saved.rule.garden_save_amount,2);
  assert.equal(saved.rule.garden_sale_max_ml,480);
  assert.deepEqual(saved.rule.farm_plant, ['1-2=40']);
  assert.equal(saved.rule.weekset.week4.score_limit, 5000);
  await page.reload();
  await open();
  await page.getByText('1-2=40', { exact: true }).waitFor();
  await page.getByLabel('种子编号或名称').fill('牧草');
  await button('查询种子').click();
  await page.getByRole('status').getByText('牧草: 40', { exact: true }).waitFor();
  await page.getByLabel('查看', { exact: true }).selectOption('garden');
  await page.getByLabel('花园数据').selectOption('shopDatas');
  await exchangeMenu().click();
  await button('兑换').click();
  await page.getByRole('status').filter({ hasText: '兑换成功' }).waitFor();
  await exchangeMenu().click();
  await page.getByRole('button', { name: '兑换', exact: true, disabled: true }).waitFor();
  await button('免费刷新商店').click();
  await page.getByRole('status').filter({ hasText: '免费刷新成功' }).waitFor();
  await button('免费刷新商店').click();
  await page.getByRole('status').filter({ hasText: '两天' }).waitFor();
  await page.getByLabel('查看', { exact: true }).selectOption('xiaoxian');
  await button('刷小仙').click();
  await page.getByRole('cell', { name: '仙皇', exact: true }).waitFor();
  await page.getByText('更新日志', { exact: true }).click();
  await page.getByText('v0.7.5 · 2026-06-18 · 191', { exact: true }).waitFor();
  for (const [path, act] of [
    ['act_vipland_shop', 'get'],
    ['act_vipland_shop', 'ref'],
    ['cgi_farm_sx_ref', undefined],
  ])
    assert.equal(requests.filter(([p, data]) => p === path && data.act === act).length, 1);
  assert.deepEqual(errors, []);
  assert.equal(catalogReads, 2);
  for (const action of ['exchange', 'refreshShop']) {
    const first = views.indexOf(action);
    assert.ok(first >= 0);
    assert.deepEqual(views.slice(first + 1, first + 6), ['farm','garden','vip','jieqi','xiaoxian']);
  }
});
