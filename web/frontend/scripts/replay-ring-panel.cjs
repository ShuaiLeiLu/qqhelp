// Run from web/frontend with Playwright on NODE_PATH. All browser requests use local fixtures.
const assert = require('node:assert/strict');
const { readFileSync } = require('node:fs');
const path = require('node:path');
const { runInNewContext } = require('node:vm');
const { build } = require('esbuild');
const { chromium } = require(process.env.PLAYWRIGHT_CORE || 'playwright');
const JSON5 = require('../../backend/node_modules/json5');
const root = path.resolve(__dirname, '..');

async function main() {
  const rule = JSON5.parse(readFileSync(path.resolve(root, '../../_shark/活动[戒]@2.7.1/shark.json5'), 'utf8'))['default-rule'];
  let enabled = false, panel = null, holdRefresh = false, releaseRefresh, enteredRefresh;
  const refreshEntered = new Promise(resolve => { enteredRefresh = resolve; });
  const secondRule = structuredClone(rule), secondWrites = [];
  const writes = [], unexpected = [], errors = [];
  const app = await build({ stdin: { resolveDir: root, loader: 'tsx', contents:
    `import React from 'react'; import {createRoot} from 'react-dom/client'; import {ActivitiesView} from './src/components/ActivitiesView';
    const root = createRoot(document.body.appendChild(document.createElement('main')));
    window.showAccount = id => root.render(<ActivitiesView id={id} options={{farm:{},ranch:{}}} onSavedOptions={()=>{}}/>);
    window.showAccount(7);` },
    bundle: true, write: false, jsx: 'automatic', define: { 'process.env.NODE_ENV': '"production"' } });
  const browser = await chromium.launch({ headless: true, executablePath: process.env.RING_BROWSER || undefined });
  try {
    const page = await browser.newPage();
    page.on('pageerror', err => errors.push(String(err)));
    await page.route('**/*', async route => {
      const url = new URL(route.request().url());
      if (url.origin !== 'http://fixture.invalid') { unexpected.push(url.origin); return route.abort(); }
      const pathname = decodeURIComponent(url.pathname);
      if (pathname === '/') return route.fulfill({ contentType: 'text/html', body: '<!doctype html><meta charset=utf-8><body><script src="/app.js"></script>' });
      if (pathname === '/app.js') return route.fulfill({ contentType: 'application/javascript', body: app.outputFiles[0].text });
      if (/^\/api\/accounts\/[78]\/activities$/.test(pathname)) return route.fulfill({json:{items:[]}});
      if (pathname === '/api/accounts/7/shark-ring') {
        if (holdRefresh) {
          holdRefresh = false;
          enteredRefresh();
          await new Promise(resolve => { releaseRefresh = resolve; });
        }
        return route.fulfill({ json: { enabled, rule, panel } });
      }
      if (pathname === '/api/accounts/8/shark-ring') return route.fulfill({json:{enabled:false,rule:secondRule,panel:null}});
      if (pathname === '/api/accounts/8/shark/活动_戒_2_7_1' && route.request().method() === 'PUT') {
        const patch = route.request().postDataJSON();
        secondWrites.push(patch);
        Object.assign(secondRule,patch.rule);
        return route.fulfill({json:{ok:true}});
      }
      if (pathname === '/api/accounts/7/shark/活动_戒_2_7_1' && route.request().method() === 'PUT') {
        const patch = route.request().postDataJSON();
        writes.push(patch);
        enabled = patch.enabled ?? enabled;
        Object.assign(rule, patch.rule);
        return route.fulfill({ json: { ok: true } });
      }
      if (pathname === '/shark-ring-support.png') return route.fulfill({ contentType: 'image/png', body: readFileSync(path.join(root, 'public', pathname.slice(1))) });
      unexpected.push(pathname); return route.abort();
    });
    await page.goto('http://fixture.invalid/', { waitUntil: 'networkidle' });
    await page.getByText('活动[戒] 2.7.1', { exact: true }).click();
    await page.getByText('还未同步数据，稍后刷新。').waitFor();
    const tab = page.getByLabel('戒版设置页'), save = page.getByRole('button', { name: '保存设置' });
    await page.getByLabel('启用戒版调度').check();
    await tab.selectOption('矿山');
    await page.getByRole('button', { name: '一键全选' }).click();
    await save.click(); await page.getByText('已保存', { exact: true }).waitFor();
    assert.ok(writes[0].enabled);
    assert.deepEqual(Object.keys(writes[0].rule).filter(key => !key.startsWith('app_farm')), []);
    assert.ok(writes[0].rule.app_farm_jingding);
    await page.getByRole('button', { name: '一键取消' }).click(); await save.click();
    await page.waitForFunction(() => !document.querySelector('fieldset').disabled);
    assert.equal(rule.app_farm_jingding, false);
    await tab.selectOption('农场');
    const buy = page.getByLabel('星聚汴梁 · 500气韵抵扣购买');
    assert.ok(await buy.isDisabled());
    await page.getByLabel('星聚汴梁 · 自动抽取', { exact: true }).check();
    assert.equal(await buy.isChecked(), false);
    assert.equal(await buy.isDisabled(), false);
    await tab.selectOption('浮生若梦');
    await page.getByLabel('开关', { exact: true }).check();
    await page.getByLabel('接受模式').selectOption('2');
    const firstList = '123\n456，789', secondList = '456；123\n789';
    const invites = page.getByLabel('邀请列表', {exact:true});
    assert.equal(await invites.getAttribute('rows'),'10');
    await invites.fill(firstList);
    await tab.selectOption('鱼跃龙门');
    assert.equal(await invites.isDisabled(),true);
    await page.getByLabel('开关',{exact:true}).check();
    await invites.fill(secondList);
    await page.getByLabel('开关',{exact:true}).uncheck();
    await save.click();
    await page.waitForFunction(() => !document.querySelector('fieldset').disabled);
    assert.equal(rule.fsrm.agree_model, 2); assert.equal(rule.fsrm.invite_qq_list,firstList);
    assert.equal(rule.yylm.invite_qq_list,secondList);
    assert.ok(await invites.isDisabled());
    assert.equal(await invites.inputValue(),secondList);
    await tab.selectOption('矿山');
    const tools = page.getByRole('group',{name:'道具转换器 · 请选择兑换道具',exact:true});
    const materials = page.getByRole('group',{name:'道具转换器 · 请选择转换物品',exact:true});
    await tools.getByLabel('道具6').check(); await tools.getByLabel('道具1').check();
    await materials.getByLabel('物品3').check();
    assert.equal(await tools.locator('output').innerText(),'道具6 → 道具1');
    await materials.getByRole('button',{name:'清空'}).click();
    await save.click(); await page.waitForFunction(() => !document.querySelector('fieldset').disabled);
    assert.deepEqual(rule.app_farm_partConversion,['5','0']);
    assert.deepEqual(rule.app_farm_partConversionExchange,[]);
    await tab.selectOption('牧场');
    const giftOrder = page.getByPlaceholder('1-6为粮票礼包,例如:1,3,4', {exact:true});
    assert.ok(await giftOrder.isDisabled());
    await page.getByRole('checkbox', {name:'收获时光 · 自动领取',exact:true}).check();
    await page.getByRole('checkbox', {name:'收获时光 · 自动兑换',exact:true}).check();
    await giftOrder.fill('6,1,3');
    await save.click(); await page.waitForFunction(() => !document.querySelector('fieldset').disabled);
    assert.equal(rule.pasture_shouhuo_shiguang_list,'6,1,3');
    assert.equal(await giftOrder.inputValue(),'6,1,3');
    const vue = readFileSync(path.resolve(root,'../../_shark/活动[戒]@2.7.1/rule.vue'),'utf8');
    for (const [section,prefix] of [['矿山','app_farm'],['农场','farm'],['牧场','pasture']]) {
      await tab.selectOption(section);
      for (const [handler,label] of [['onClickChooseAll','一键全选'],['onClickUnChooseAll','一键取消']]) {
        const expected = structuredClone(rule);
        const start = vue.indexOf('const '+handler+' =');
        const end = vue.indexOf('\n};',start);
        assert.ok(start >= 0 && end > start);
        runInNewContext(vue.slice(start,end+3)+'\n'+handler+'(prefix)',{shark:{rule:expected},prefix});
        await page.getByRole('button',{name:label,exact:true}).click();
        await save.click(); await page.waitForFunction(() => !document.querySelector('fieldset').disabled);
        assert.deepEqual(rule,expected,section+label);
      }
    }
    await tab.selectOption('更新日志');
    assert.equal(await page.getByLabel('插件版本').locator('option').count(), 42);
    await page.getByLabel('插件版本').selectOption('0'); await page.getByText('修复神秘陶罐兑换错误', { exact: true }).waitFor();
    await tab.selectOption('赞赏'); await page.locator('img').waitFor();
    await page.waitForFunction(() => document.querySelector('img')?.naturalWidth > 0);
    const entries = [
      { id:'z', name:'农场放烟花', status:'执行出错' },
      { id:'a', name:'农场放烟花', status:'执行完毕' },
      { id:'', name:'矿山', status:'执行出错' },
      { name:'牧场微端礼', status:'等待执行' },
      { id:'Z', name:'宝石', status:'执行完毕' },
    ];
    panel = { warning: true, activityDatas: entries };
    const ring = page.locator('details').filter({has:page.getByText('活动[戒] 2.7.1',{exact:true})});
    await tab.selectOption('状态'); await ring.getByRole('button', { name: '刷新状态' }).click();
    await page.getByRole('alert').waitFor();
    const hostSort = process.env.SHARK_627_PLAYER_SAMPLE &&
      (await import('./shark-host-table-sort.mjs')).readHostSort(process.env.SHARK_627_PLAYER_SAMPLE);
    const fixtureOrder = {
      name:[[0,1,4,3,2],[2,3,4,1,0]],
      id:[[2,4,1,0,3],[3,0,1,4,2]],
      status:[[0,2,1,4,3],[3,4,1,2,0]],
    };
    for (const [key,label] of [['name','名称'],['id','ID'],['status','状态']]) {
      for (const [step,direction] of ['ascending','descending','none'].entries()) {
        const button = page.getByRole('button', {name:label, exact:true});
        await button.click();
        assert.equal(await button.locator('..').getAttribute('aria-sort'),direction);
        const actual = await ring.locator('tbody tr').evaluateAll(rows =>
          rows.map(row => Array.from(row.cells, cell => cell.textContent)));
        const cells = row => [row.name,row.id ?? '',row.status];
        if (direction === 'none') assert.deepEqual(actual, entries.map(cells));
        else if (hostSort) assert.deepEqual(actual,Array.from(hostSort(entries,key,direction),cells));
        else assert.deepEqual(actual,fixtureOrder[key][step].map(i => cells(entries[i])));
      }
    }
    await tab.selectOption('浮生若梦');
    await invites.fill('账号七未保存草稿');
    holdRefresh = true;
    await ring.getByRole('button',{name:'刷新状态'}).click();
    await refreshEntered;
    await page.evaluate(()=>window.showAccount(8));
    await page.getByText('活动[戒] 2.7.1',{exact:true}).click();
    await page.getByText('还未同步数据，稍后刷新。').waitFor();
    const oldResponse = page.waitForResponse(r=>r.url().endsWith('/7/shark-ring'));
    releaseRefresh();
    await oldResponse;
    await tab.selectOption('浮生若梦');
    assert.equal(await invites.inputValue(),'');
    assert.equal(await save.isDisabled(),true);
    await page.getByLabel('开关',{exact:true}).check();
    await invites.fill('账号八名单');
    await save.click();
    await page.waitForFunction(() => !document.querySelector('fieldset').disabled);
    assert.equal(secondWrites.length,1);
    assert.deepEqual(Object.keys(secondWrites[0].rule),['fsrm']);
    assert.equal(secondRule.fsrm.invite_qq_list,'账号八名单');
    assert.equal(rule.fsrm.invite_qq_list,firstList);
    assert.deepEqual(unexpected, []); assert.deepEqual(errors, []);
    console.log('戒版设置、保存、状态、预警、版本切换与本地赞赏图片回放通过');
  } finally { await browser.close(); }
}
main().catch(error => { console.error(error); process.exitCode = 1; });
