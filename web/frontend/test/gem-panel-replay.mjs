import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';
import { replayGemPolling } from './gem-panel-clock.mjs';

// The caller can use an existing Playwright installation and matching browser.
const { chromium } = createRequire(import.meta.url)(process.env.GEM_PLAYWRIGHT_PATH || 'playwright-core');
const root = fileURLToPath(new URL('../', import.meta.url));
const bundle = await build({
  absWorkingDir: root, bundle: true, write: false, jsx: 'automatic',
  stdin: { loader: 'tsx', resolveDir: root, contents: `
    import { createRoot } from 'react-dom/client';
    import { NativeModulePanel } from './src/components/NativeModulePanel';
    const root = createRoot(document.querySelector('main'));
    window.statusUpdates = [];
    window.mountGem = (id = 8) => root.render(<NativeModulePanel id={id} module="mp_gem_yanling"
      onStatusUpdate={s => window.statusUpdates.push(s)}
      title="宝石合成" quickActions={[{label:'同步宝石背包', actionId:'gem_sync'}]} />);
    window.unmountGem = () => root.render(null);
    window.mountGem();
  ` },
});
const plugin = '宝石合成_佚名_1_1_0';
const types = ['红玛瑙', '绿翡翠', '蓝水晶', '虎眼石'].map((type, index) => ({
  type, target: 8, running: false, levels: Array.from({ length: 9 }, (_, i) => ({
    lv: i + 1, count: i === 0 ? 3 : i === 8 ? (index === 0 ? 3 : 0) : (i + 2 * index),
    id: i < 7 ? 2786 + 7 * index + i : [2821,2825,2823,2827][index] + i - 7,
  })),
}));
const bag = Object.fromEntries(types.flatMap(t => t.levels.map(g => [g.id, g.count])));
const original = readFileSync(new URL('../../../_shark/宝石合成[佚名]@1.1.0/panel.vue', import.meta.url), 'utf8');
const computedSource = original.slice(original.indexOf('const FALLBACK'), original.indexOf('// 面板自动合成'));
const expected = JSON.parse(runInNewContext(computedSource + `
  data.value.bag = bag;
  JSON.stringify({ rows: levelRows.value, totals: typeTotals.value, stats: stats.value, bagTotal: bagTotal.value })
`, { bag, ref: value => ({ value }), computed: get => ({ get value() { return get(); } }) }));
const actions = [], saves = [], errors = [];
const legacyRule = {
  gemTypes: ['红玛瑙', '旧宝石', '红玛瑙', ' 蓝水晶 '], gemTargetLv: '7',
  roundGap: 1.5, embedOn: true, embedLv: 11, ungemThreshold: null,
  priorityHeroes: 17, ignoreNames: '', fallbackToLowLv: false,
};
const browser = await chromium.launch({ executablePath: process.env.GEM_CHROME_PATH });
try {
  const page = await browser.newPage();
  let releasePanel;
  let synthCost;
  const firstSnapshot = new Promise(resolve => { releasePanel = resolve; });
  let delayedAction;
  const accounts = {
    8: {enabled:false,rule:{roundGap:'6'}},
    9: {enabled:false,rule:structuredClone(legacyRule)},
  };
  function holdAction(name) {
    let release, started;
    const wait = new Promise(resolve => { release = resolve; });
    const received = new Promise(resolve => { started = resolve; });
    delayedAction = { name, wait, started };
    return { release, received };
  }
  page.on('pageerror', error => errors.push(String(error)));
  await page.route('**/*', async route => {
    const url = new URL(route.request().url());
    assert.equal(url.hostname, 'gem.test');
    if (url.pathname === '/') return route.fulfill({ contentType: 'text/html', body: '<main></main>' });
    let data;
    const account = accounts[url.pathname.split('/')[3]];
    if (url.pathname.endsWith('/shark')) data = { config: { [plugin]: account } };
    else if (decodeURIComponent(url.pathname).endsWith('/' + plugin)) {
      const changes = route.request().postDataJSON();
      saves.push(changes);
      account.enabled = changes.enabled ?? account.enabled;
      Object.assign(account.rule,changes.rule);
      data = {state:account};
    } else if (url.pathname.endsWith('/panel')) {
      await firstSnapshot;
      data = { types, synthCost, status: 'done', equipGems: {17: 2} };
    }
    else if (url.pathname.endsWith('/action')) {
      const input = route.request().postDataJSON();
      actions.push(input);
      if (input.action === delayedAction?.name) {
        const held = delayedAction;
        delayedAction = undefined;
        held.started();
        await held.wait;
      }
      if (input.action === 'gem_start_type' || input.action === 'gem_stop_type') {
        types.find(t => t.type === input.payload.type).running = input.action === 'gem_start_type';
      }
      data = { result: input.payload?.id === 2822 ? {ok:false,message:'已是最高等级，无法合成'} : { ok: true, message: '完成' }, snapshot: null };
    } else {
      assert.ok(url.pathname.endsWith('/mp_gem_yanling'));
      data = { ok: true, metrics: [], rows: [], columns: [] };
    }
    return route.fulfill({ json: data });
  });
  await page.goto('http://gem.test/');
  await page.addScriptTag({ content: bundle.outputFiles[0].text });
  const button = name => page.getByRole('button', { name, exact: true });
  await page.getByText('空闲', { exact: true }).waitFor();
  assert.match(await page.getByRole('alert').innerText(), /未响应/);
  assert.equal(await button('合成').count(), 36);
  assert.equal(await page.getByRole('button', { name: '合成', exact: true, disabled: true }).count(), 36);
  for (const { type } of types) assert.equal(await page.getByLabel(type + '目标').inputValue(), '8');
  releasePanel();
  await page.getByText('守卫 17 · 2 颗').waitFor();
  await page.getByText('背包 ' + expected.bagTotal + ' 颗', { exact: true }).waitFor();
  const table = page.getByRole('table').filter({ has: button('一键') });
  assert.deepEqual(await table.locator('thead th').allTextContents(),
    ['等级', ...expected.totals.map(t => t.type), '合计']);
  for (const row of expected.rows) {
    const tr = table.locator('tbody tr').nth(row.level - 1);
    assert.equal(await tr.locator('th').innerText(), row.level + ' 级');
    assert.equal(await tr.locator('td').last().innerText(), String(row.total));
    for (const [index, cell] of row.cells.entries()) {
      const td = tr.locator('td').nth(index);
      assert.equal(await td.innerText(), cell.num + ' 颗 合成 一键');
      for (const b of ['合成', '一键']) assert.equal(await td.getByRole('button', { name: b, exact: true }).isEnabled(), cell.canSynth);
    }
  }
  for (const [index, t] of expected.totals.entries()) {
    const group = page.locator('.mac-subbar').filter({ has: page.getByLabel(t.type + '目标') });
    assert.equal(await group.locator('span').innerText(), '库存 ' + t.total + ' 颗 · 可合成 ' + expected.stats[index].times + ' 次');
  }
  assert.equal(await page.getByRole('alert').count(), 0);
  assert.equal(await button('合成').count(), 36);
  assert.equal(await button('合成').nth(33).isDisabled(), true);
  await button('合成').nth(32).click();
  await page.getByText('已是最高等级，无法合成',{exact:false}).first().waitFor();
  await button('一键').nth(32).click();
  await button('同步宝石背包').click();
  const single = holdAction('gem_single');
  await button('合成').first().click();
  await single.received;
  assert.equal(await button('合成').first().isDisabled(), true);
  assert.equal(await button('一键').first().isEnabled(), true);
  assert.equal(await button('合成').nth(1).isEnabled(), true);
  await button('一键').first().click();
  single.release();
  await page.getByLabel('红玛瑙目标').selectOption('3');
  const start = holdAction('gem_start_type');
  await button('自动合成').first().click();
  await start.received;
  await page.getByLabel('红玛瑙目标').selectOption('5');
  start.release();
  await page.getByText('红玛瑙 自动合成已启动(目标5级)',{exact:true}).waitFor();
  await button('停止').waitFor();
  assert.equal(await button('自动合成').first().isDisabled(),true);
  assert.equal(actions.filter(a=>a.action==='gem_start_type').length,1);
  assert.equal(await page.getByLabel('绿翡翠目标').isEnabled(),true);
  await button('停止').click();
  await button('自动合成').first().click();
  await button('停止').click();
  await page.getByLabel('守卫编号').fill('-1');
  await button('逐孔装载').click();
  await page.getByRole('alert').waitFor();
  await page.getByLabel('守卫编号').fill('17');
  const equip = holdAction('gem_embed_all');
  await button('逐孔装载').click();
  await equip.received;
  assert.equal(await button('逐孔卸载（所有等级）').isDisabled(), true);
  assert.equal(await button('逐孔装载').isDisabled(), true);
  assert.equal(await button('合成').first().isEnabled(), true);
  equip.release();
  await page.getByLabel('守卫编号').fill('');
  await button('逐孔卸载（所有等级）').click();
  await page.getByText('宝石合成插件规则', { exact: true }).click();
  await page.getByLabel('启用宝石插件').check();
  await page.getByLabel('绿翡翠', { exact: true }).check();
  await page.getByLabel('优先守卫（英文逗号分隔）').fill('17,17');
  await button('保存宝石规则').click();
  await page.getByText('宝石插件规则已保存').waitFor();
  await button('更新日志').click();
  await page.getByRole('combobox',{name:'更新日志'}).selectOption('1.0.0');
  await page.getByText('初版发布: 宝石自动合成',{exact:true}).waitFor();
  assert.deepEqual(actions, [
    {action:'gem_single',payload:{id:2822}}, {action:'gem_batch',payload:{id:2822}},
    { action: 'gem_sync' }, { action: 'gem_single', payload: { id: 2786 } },
    { action: 'gem_batch', payload: { id: 2786 } },
    ...[3,5].flatMap(targetLv => [
      {action:'gem_start_type',payload:{type:'红玛瑙',targetLv}},
      {action:'gem_stop_type',payload:{type:'红玛瑙'}},
    ]),
    { action: 'gem_embed_all', payload: { heroIndex: 17 } }, { action: 'gem_ungem_all', payload: { heroIndex: 0 } },
  ]);
  assert.deepEqual(saves, [{ enabled: true, rule: { gemTypes: ['绿翡翠'], gemTargetLv: '', roundGap: 6,
    embedOn: true, embedLv: 7, ungemThreshold: 7, priorityHeroes: '17,17', ignoreNames: '', fallbackToLowLv: false } }]);
  assert.deepEqual(errors, []);
  for (const [index, cell] of expected.rows[7].cells.entries()) {
    const received = page.waitForRequest(r => r.url().endsWith('/action'));
    await table.locator('tbody tr').nth(7).locator('td').nth(index).getByRole('button', { name: '合成', exact: true }).click();
    assert.deepEqual((await received).postDataJSON(), { action: 'gem_single', payload: { id: cell.id } });
  }
  synthCost = 4;
  await button('同步宝石背包').click();
  const firstCell = table.locator('tbody tr').first().locator('td').first();
  await page.waitForFunction(() => document.querySelector('button[title="合成一次(3合1)"]')?.disabled);
  assert.equal(await firstCell.getByRole('button',{name:'一键',exact:true}).isDisabled(),true);
  assert.equal(await firstCell.getByRole('button',{name:'合成',exact:true}).getAttribute('title'),'合成一次(3合1)');
  const redStats = types[0].levels.slice(0,-1).reduce((n,g) => n + Math.floor(g.count / 4),0);
  await page.getByText('库存 ' + expected.totals[0].total + ' 颗 · 可合成 ' + redStats + ' 次',{exact:true}).first().waitFor();
  await replayGemPolling(browser, bundle.outputFiles[0].text);
  await page.evaluate(() => {
    const fetch = window.fetch.bind(window);
    window.fetch = (url, init) => {
      if (url.endsWith('/action')) return new Promise(resolve => {
        window.finishSync = () => resolve(Response.json({
          result: { ok: true, message: '旧账号已同步' }, status: { account: 8 },
        }));
      });
      if (url.includes('/accounts/9/') && url.endsWith('/panel'))
        return Promise.resolve(Response.json({ types: [], equipGems: { 19: 4 }, status: 'done' }));
      return fetch(url, init);
    };
  });
  await button('同步宝石背包').click();
  await page.waitForFunction(() => typeof window.finishSync === 'function');
  await page.evaluate(() => mountGem(9));
  await page.getByText('守卫 19 · 4 颗').waitFor();
  const newAccountReady = await button('同步宝石背包').isVisible();
  await page.evaluate(async () => {
    window.finishSync();
    await new Promise(resolve => requestAnimationFrame(() => requestAnimationFrame(resolve)));
  });
  assert.deepEqual({
    readyBeforeReply: newAccountReady,
    staleNotices: await page.getByText(/旧账号已同步/).count(),
    statusUpdates: await page.evaluate(() => window.statusUpdates),
  }, { readyBeforeReply: true, staleNotices: 0, statusUpdates: [] });
  await page.getByText('宝石合成插件规则', { exact: true }).click();
  async function saveAndRead() {
    const reply = page.waitForResponse(r => r.request().method() === 'PUT');
    await button('保存宝石规则').click();
    const response = await reply;
    return (await response.json()).state.rule;
  }
  // The original rule page only initializes missing keys for these selectors and text inputs.
  const ruleVue = readFileSync(new URL('../../../_shark/宝石合成[佚名]@1.1.0/rule.vue', import.meta.url), 'utf8');
  const init = ruleVue.slice(ruleVue.indexOf('if (!shark.rule)'), ruleVue.indexOf('const GEM_TYPES'));
  const originalStore = { rule: structuredClone(legacyRule) };
  runInNewContext(init, { shark: originalStore });
  assert.deepEqual(await saveAndRead(), originalStore.rule);
  assert.deepEqual(saves.at(-1),{rule:{}});
  assert.ok(/v-model="shark\.rule\.gemTypes"\s+multiple\s+collapse-tags\s+clearable/.test(ruleVue));
  const overflow = page.getByLabel('其余已选宝石类型');
  assert.equal(await overflow.innerText(), '+3');
  assert.equal(await button('移除「红玛瑙」').count(),1);
  const red = page.getByLabel('红玛瑙', { exact: true });
  await red.click();
  assert.equal(await red.isChecked(), true);
  assert.deepEqual(await saveAndRead(), { ...originalStore.rule, gemTypes: legacyRule.gemTypes.slice(1) });
  assert.equal(await overflow.innerText(), '+2');
  const savedCount = saves.length;
  await button('移除「旧宝石」').click();
  assert.equal(await overflow.innerText(), '+1');
  assert.equal(saves.length,savedCount);
  assert.deepEqual(await saveAndRead(), { ...originalStore.rule, gemTypes: legacyRule.gemTypes.slice(2) });
  await button('移除「红玛瑙」').click();
  assert.equal(await red.isChecked(),false);
  assert.equal(await overflow.count(),0);
  assert.deepEqual(await saveAndRead(), { ...originalStore.rule, gemTypes: [' 蓝水晶 '] });
  await button('清空类型').click();
  await page.getByLabel('镶嵌最低等级').selectOption('8');
  accounts[9].rule.ignoreNames = '其他入口修改';
  originalStore.rule.ignoreNames = '其他入口修改';
  assert.deepEqual(await saveAndRead(), { ...originalStore.rule, gemTypes: [], embedLv: 8 });
  assert.deepEqual(saves.at(-1),{rule:{gemTypes:[],embedLv:8}});
  assert.equal(await page.getByLabel('忽略装备关键词（英文逗号分隔）').inputValue(),'其他入口修改');
  const gap = page.getByRole('spinbutton', { name: '两轮间隔（小时）', exact: true });
  for (const [input, value] of [['', null], ['-2', 1], ['27', 24], ['1.75', 1.75]]) {
    await gap.fill(input);
    assert.equal((await saveAndRead()).roundGap, value);
    assert.equal(await gap.inputValue(), value === null ? '' : String(value));
  }
  await gap.fill('');
  assert.equal((await saveAndRead()).roundGap, null);
  await page.evaluate(() => mountGem(8));
  await page.getByText('守卫 17 · 2 颗').waitFor();
  await page.evaluate(() => mountGem(9));
  await page.getByText('守卫 19 · 4 颗').waitFor();
  await page.getByText('宝石合成插件规则', { exact: true }).click();
  assert.deepEqual(await saveAndRead(), { ...originalStore.rule, gemTypes: [], embedLv: 8, roundGap: 12 });
  assert.deepEqual(errors, []);
  console.log('宝石面板浏览器离线回放通过');
} finally {
  await browser.close();
}
