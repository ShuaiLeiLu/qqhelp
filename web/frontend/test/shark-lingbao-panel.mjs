import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { createRequire } from 'node:module';
import { runInNewContext } from 'node:vm';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';
import { comparePanelClocks } from './lingbao-panel-clock.mjs';

// Use the local Playwright installation and Chromium, without a game session or a server.
const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const root = fileURLToPath(new URL('../', import.meta.url));
const script = await build({ stdin: {
  contents: "import React from 'react'; import {createRoot} from 'react-dom/client'; import {SharkLingbaoPanel} from './src/components/SharkLingbaoPanel'; createRoot(document.getElementById('app')).render(<SharkLingbaoPanel id={7}/>);",
  resolveDir: root, loader: 'tsx',
}, bundle: true, write: false, define: { 'process.env.NODE_ENV': '"production"' } });
const browser = await chromium.launch({ executablePath: process.env.CHROMIUM_PATH, headless: true });
try {
  const page = await browser.newPage();
  const errors = [], polls = [], writes = [];
  let organized = 0, revision = 0, generation = 0;
  page.on('pageerror', error => errors.push(error.message));
  const plugin = '灵宝自动处理_王叔_1_6_1';
  let saved = { enabled: false, rule: { setindex: '9,8,7', setindex_list: [7, 7],
    xzlb_cj: [3,1,3], txlb_cj: [4,1] } };
  await page.route('**/*', async route => {
    const url = new URL(route.request().url());
    const path = decodeURIComponent(url.pathname);
    assert.equal(url.origin, 'http://offline.test');
    if (path === '/') return route.fulfill({ contentType: 'text/html', body: '<meta charset="utf-8"><main id="app"></main><script src="/app.js"></script>' });
    if (path === '/app.js') return route.fulfill({ contentType: 'text/javascript', body: script.outputFiles[0].text });
    if (path.endsWith('/shark')) return route.fulfill({ json: { config: { [plugin]: saved } } });
    if (path.endsWith('/shark/' + plugin) && route.request().method() === 'PUT') {
      saved = route.request().postDataJSON();
      writes.push(saved);
      return route.fulfill({ json: { ok: true } });
    }
    if (path.endsWith('/lingbao/organize') && route.request().method() === 'POST') {
      organized++;
      revision++;
      return route.fulfill({ json: { ok: true, summary: '整理完成' } });
    }
    if (path.endsWith('/lingbao/panel')) {
      const check = url.searchParams.has('check');
      polls.push(check);
      return route.fulfill({ json: check ? { revision, generation, pending: false } : { revision, generation, counts: { gold: revision + 1, purple: 0, blue: 3 } } });
    }
    throw Error(path);
  });
  await page.clock.install();
  await page.goto('http://offline.test/', { waitUntil: 'networkidle' });
  const button = name => page.getByRole('button', { name, exact: true });
  await page.getByText(/未穿金色 1/).waitFor();
  await Promise.all([page.waitForResponse(r => r.url().includes('check=1')), page.clock.fastForward(5000)]);
  assert.deepEqual(polls, [false, true]);
  await page.getByLabel('启用自动处理').check();
  const resident = page.getByRole('group', { name: '常驻灵宝抽奖', exact: true });
  await resident.getByLabel('神铸十次').click();
  assert.equal(await resident.getByLabel('神铸十次').isChecked(),true);
  const specialPosition = page.getByRole('group', { name: '特选位置', exact: true });
  await specialPosition.getByRole('radio', { name: '琴、氅、瓶', exact: true }).check();
  await button('自动穿戴').click();
  assert.equal(await page.getByLabel('替换逻辑').locator('option:checked').textContent(), '0');
  await page.getByLabel('替换逻辑').selectOption({ label: '关闭' });
  assert.equal(await page.getByLabel('替换逻辑').inputValue(), '1');
  await page.getByLabel('替换逻辑').selectOption('2');
  assert.equal(await button('删除守卫 7').count(), 2);
  await button('删除守卫 9').click();
  await button('清空全部').click();
  assert.equal(await button('清空全部').count(), 0);
  const input = page.getByLabel('守卫序号', { exact: true });
  await input.fill('  ');
  await input.press('Enter');
  assert.equal(await input.inputValue(), '  ');
  await input.fill('3，1,3,错误,2a');
  await input.press('Enter');
  await input.fill('22，23');
  await button('清空输入').click();
  assert.equal(await input.inputValue(),'');
  assert.equal(await button('删除守卫 22').count(),0);
  assert.equal(await button('删除守卫 23').count(),0);
  assert.equal(await button('删除守卫 3').count(),1);
  assert.equal(await button('删除守卫 1').count(),1);
  await input.fill('错误,2a');
  await input.press('Enter');
  assert.equal(await input.inputValue(),'');
  assert.equal(await button('删除守卫 2').count(),0);
  await input.fill('4');
  await input.blur();
  await page.getByLabel('锁定灵宝').check();
  const interval = page.getByRole('group', { name: '执行间隔', exact: true });
  const cadence = name => interval.getByRole('radio', { name, exact: true });
  const minutes = page.getByLabel('分钟', { exact: true });
  const ruleVue = readFileSync(new URL('../../../_shark/灵宝自动处理[王叔]@1.6.1/rule.vue', import.meta.url), 'utf8');
  const watcher = ruleVue.match(/^watch\(timeIntervalOption,[\s\S]*?^\}\);/m);
  assert.ok(watcher, '原包执行间隔监听器');
  const original = { rule: { time_interval: 60 } };
  const select = runInNewContext(watcher[0], { shark: original, timeIntervalOption: {}, watch: (_, callback) => callback });
  for (const hours of [6, 12, 24, 1]) {
    select(hours + 'hour');
    await cadence(hours + '小时').check();
    select('custom');
    await cadence('自定义').check();
    assert.equal(await minutes.inputValue(), String(original.rule.time_interval));
    await minutes.fill('9.5');
    original.rule.time_interval = 9.5;
  }
  await minutes.fill('');
  assert.equal(await button('保存规则').isEnabled(), false);
  for (const [entered, expected] of [['0', '1'], ['3600.5', '3600'], ['1', '1'], ['3600', '3600'], ['7.5', '7.5']]) {
    await minutes.fill(entered);
    await minutes.blur();
    assert.equal(await minutes.inputValue(), expected, '分钟=' + entered);
    assert.equal(await button('保存规则').isEnabled(), true);
  }
  assert.equal(writes.length, 0);
  await button('操作').click();
  await page.getByRole('menuitem', { name: '一键整理' }).click();
  await page.getByText(/未穿金色 2/).waitFor();
  assert.equal(organized, 1);
  assert.equal(writes.length, 0);
  assert.equal(saved.enabled, false);
  assert.equal(await minutes.inputValue(), '7.5');
  await button('保存规则').click();
  await page.getByText('规则已保存').waitFor();
  assert.equal(writes.length, 1);
  assert.deepEqual(writes[0], { enabled: true, rule: {
    setorder: 2, setindex: '', setindex_list: [3, 1, 4], time_interval: 7.5, xzlb_cj: [1,3], txlb_cj: [4,1],
    xzlb_lingcui_choice: 1, tx_szlb_pool: 2, forbid_1star: false, forbid_1level: false,
    forbid_same_quality: false, forbid_locked: true,
  } });
  await button('使用说明').click();
  await page.getByText(/选择常驻时，特选池只使用免费次数/).waitFor();
  const action = button('操作');
  const organize = page.getByRole('menuitem', {name:'一键整理',exact:true});
  assert.equal(await organize.count(),0);
  await action.click();
  await organize.waitFor();
  await page.keyboard.press('Escape');
  await organize.waitFor({state:'hidden'});
  await action.click();
  await page.getByRole('heading',{name:/灵宝自动处理/}).click();
  await organize.waitFor({state:'hidden'});
  assert.equal(organized,1);
  const beforeAction = polls.filter(check=>!check).length;
  await action.click();
  await organize.click();
  await page.getByText(/未穿金色 3/).waitFor();
  assert.equal(organized, 2);
  assert.equal(polls.filter(check=>!check).length,beforeAction+1);
  generation++;
  revision++;
  const reads = polls.filter(check => !check).length;
  await page.clock.fastForward(5000);
  await page.getByText('暂无面板数据').waitFor();
  assert.equal(polls.filter(check => !check).length, reads);
  assert.equal(await action.count(), 0);
  assert.equal(await organize.count(), 0);
  revision++;
  await page.clock.fastForward(5000);
  await page.getByText(/未穿金色 5/).waitFor();
  assert.equal(polls.filter(check => !check).length, reads + 1);
  await page.reload({ waitUntil: 'networkidle' });
  assert.equal(await cadence('自定义').isChecked(), true);
  assert.equal(await minutes.inputValue(), '7.5');
  assert.equal(await button('保存规则').isEnabled(), false);
  await cadence('6小时').check();
  await button('保存规则').click();
  await page.getByText('规则已保存').waitFor();
  await page.reload({ waitUntil: 'networkidle' });
  assert.equal(await cadence('6小时').isChecked(), true);
  assert.equal(await minutes.count(), 0);
  assert.equal(writes.length, 2);
  const reference = {shark:{rule:{setindex:null,setindex_list:null}},guardNumbers:{value:[]}};
  const guardHandlers = ['validateGuardNumbers','removeGuardNumber'].map(name =>
    ruleVue.match(new RegExp('^const ' + name + ' = [\\s\\S]*?^};','m'))[0]).join('\n');
  runInNewContext(guardHandlers,reference);
  saved.rule = {...saved.rule, ...reference.shark.rule};
  await page.reload({waitUntil:'networkidle'});
  await button('自动穿戴').click();
  assert.equal(await input.inputValue(),'');
  assert.equal(await button('清空全部').count(),0);
  async function compareGuardSave() {
    const response = page.waitForResponse(r => r.request().method() === 'PUT');
    await button('保存规则').click();
    await response;
    assert.deepEqual([saved.rule.setindex,saved.rule.setindex_list],
      JSON.parse(JSON.stringify([reference.shark.rule.setindex,reference.shark.rule.setindex_list])));
  }
  await page.getByLabel('锁定灵宝').uncheck();
  await compareGuardSave();
  for (const value of ['无效','7，7,8']) {
    reference.shark.rule.setindex = value;
    runInNewContext('validateGuardNumbers()',reference);
    await input.fill(value);
    await input.press('Enter');
    await compareGuardSave();
  }
  reference.shark.rule.setindex_list = reference.guardNumbers.value = [7,8,7];
  saved.rule.setindex_list = [7,8,7];
  await page.reload({waitUntil:'networkidle'});
  await button('自动穿戴').click();
  assert.equal(await button('删除守卫 7').count(),2);
  runInNewContext('removeGuardNumber(7)',reference);
  await button('删除守卫 7').first().click();
  await compareGuardSave();
  assert.deepEqual(errors, []);
  await comparePanelClocks(browser);
  console.log('灵宝面板通过：规则加载和保存、输入与清除序号、轮询、整理和刷新');
} finally {
  await browser.close();
}
