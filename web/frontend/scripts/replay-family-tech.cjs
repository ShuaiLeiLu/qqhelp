// Run from web/frontend with Playwright Core and a local Chrome installation.
const { chromium } = require(process.env.PLAYWRIGHT_CORE || 'playwright-core');
const assert = require('node:assert/strict');
const { buildSync } = require('esbuild');
const { resolve } = require('node:path');
const {readFileSync} = require('node:fs');
const {runInNewContext} = require('node:vm');
const mountHostControls = require('./mount-shark-host-controls.cjs');

function mountHostNumberControl(browser, init) {
  const mount = `let referenceApp;
    window.loadRule = stored => {
      referenceApp?.unmount();
      const shark = {rule: Ft(stored)};
      ${init}
      window.referenceRule = shark.rule;
      referenceApp = IC({setup(){return () => M(u4,{modelValue:shark.rule.reservePoint,min:0,controls:false,
        'onUpdate:modelValue':v=>{shark.rule.reservePoint=v;}});}});
      referenceApp.use(zte).mount('#app');
    };`;
  return mountHostControls(browser, mount);
}

async function replay() {
  const bundle = buildSync({ stdin: { contents: `
    import React from 'react';
    import { createRoot } from 'react-dom/client';
    import { FamilyTechRules } from './src/components/FamilyTechRules';
    createRoot(document.querySelector('main')).render(<FamilyTechRules id={9}/>);
  `, resolveDir: resolve(__dirname, '..'), loader: 'tsx' }, bundle: true, write: false,
  define: { 'process.env.NODE_ENV': '"production"' } }).outputFiles[0].text;
  const vue = readFileSync(resolve(__dirname, '../../../_shark/家族科技升级[佚名]@1.0.0/rule.vue'), 'utf8');
  const init = vue.slice(vue.indexOf('if (typeof shark.rule.techName'), vue.indexOf('const data = ref'));
  assert.match(init,/shark.rule.reservePoint = 30000/);
  const browser = await chromium.launch(process.env.CHROMIUM_PATH
    ? {executablePath:process.env.CHROMIUM_PATH,headless:true} : {channel:'chrome',headless:true});
  try {
    const page = await browser.newPage();
    const plugin = '家族科技升级_佚名_1_0_0';
    const base = '/api/accounts/9/shark';
    let saved = { enabled: false, rule: { techName: '', reservePoint: 30000 } };
    let runs = 0;
    let statusRead = async route => route.fulfill({ json: { status: 'idle', lastResult: '' } });
    await page.route('**/*', async route => {
      const req = route.request(), path = decodeURIComponent(new URL(req.url()).pathname);
      if (path === '/') return route.fulfill({ contentType: 'text/html',
        body: '<meta charset=utf-8><main></main><script src=/app.js></script>' });
      if (path === '/app.js') return route.fulfill({ contentType: 'text/javascript', body: bundle });
      if (path === base) return route.fulfill({ json: { config: { [plugin]: saved } } });
      if (path === base + '/' + plugin + '/show-data') return statusRead(route);
      if (path === base + '/' + plugin && req.method() === 'PUT') {
        saved = req.postDataJSON();
        return route.fulfill({ json: { state: saved } });
      }
      if (path === base + '/' + plugin + '/run' && req.method() === 'POST') {
        runs++;
        return route.fulfill({ json: { result: { summary: '离线任务完成' } } });
      }
      throw Error('意外请求 ' + path);
    });
    async function open() {
      await page.goto('http://family-tech.test/');
      await page.waitForLoadState('networkidle');
      await page.getByText('家族科技升级插件规则').click();
      await page.waitForFunction(() => document.querySelector('fieldset')?.disabled === false);
    }
    await open();
    const reserve = page.getByRole('spinbutton'), tech = page.getByRole('textbox');
    const run = page.getByRole('button', { name: '执行已保存规则', exact: true });
    assert.equal(await reserve.inputValue(), '30000');
    const limits = [...vue.matchAll(/\{ name: '([^']+)', max: (\d+) \}/g)].map(m => m[1]+' '+m[2]);
    assert.equal(limits.length,22);
    assert.deepEqual((await page.locator('[aria-label="各科技等级上限"] > div').allTextContents()).flatMap(line=>line.split('、')),limits);
    await page.getByRole('checkbox').check();
    await tech.fill('诛仙生命=1');
    await reserve.fill('0');
    assert.equal(await run.isDisabled(), true);
    await page.getByRole('button', { name: '保存规则', exact: true }).click();
    await page.getByText('规则已保存').waitFor();
    assert.deepEqual(saved, { enabled: true, rule: { techName: '诛仙生命=1', reservePoint: 0 } });
    await open();
    assert.equal(await reserve.inputValue(), '30000');
    assert.equal(saved.rule.reservePoint, 0);
    assert.equal(await tech.inputValue(), '诛仙生命=1');
    await run.click();
    await page.getByText('离线任务完成').waitFor();
    assert.equal(runs, 1);
    await page.getByRole('button',{name:'清空科技名称'}).click();
    assert.equal(await tech.inputValue(),'');
    assert.equal(await run.isDisabled(),true);
    const reserveControl = vue.match(/<el-input-number v-model="shark\.rule\.reservePoint" :min="(\d+)"/);
    assert.ok(reserveControl);
    const minReserve = Number(reserveControl[1]);
    const reference = process.env.SHARK_627_PLAYER_SAMPLE ? await mountHostNumberControl(browser,init) : undefined;
    for(const value of [null,'invalid','0',14.5,100000001,-21,'-3','00045']){
      saved.rule.reservePoint=value;
      const rule={...saved.rule};
      runInNewContext(init,{shark:{rule}});
      if (reference) await reference.evaluate(value=>window.loadRule({techName:'',reservePoint:value}),value);
      await open();
      assert.equal(await reserve.inputValue(),String(Math.max(minReserve, Number(rule.reservePoint))));
      const nextName = saved.rule.techName === '远征生命=2' ? '远征攻击=3' : '远征生命=2';
      await tech.fill(nextName);
      const reply=page.waitForResponse(r=>r.request().method()==='PUT');
      await page.getByRole('button',{name:'保存规则',exact:true}).click();
      await reply;
      assert.deepEqual(saved.rule,{techName:nextName,reservePoint:Math.max(minReserve,Number(rule.reservePoint))});
      if (reference) {
        assert.equal(await reserve.inputValue(),await reference.getByRole('spinbutton').inputValue());
        assert.equal(saved.rule.reservePoint,await reference.evaluate(()=>window.referenceRule.reservePoint));
      }
    }
    for(const [value,expected] of [['',null],['7.5',7.5],['-2',minReserve],['100000001',100000001]]){
      await reserve.fill(value);
      await page.getByRole('button',{name:'保存规则',exact:true}).click();
      await page.waitForFunction(()=>document.querySelector('[role=status]')?.textContent==='规则已保存');
      assert.equal(saved.rule.reservePoint,expected);
      assert.equal(await reserve.inputValue(), expected === null ? '' : String(expected));
    }
    await reserve.fill('7.5');
    const wheelCanceled = field => field.evaluate(input => !input.dispatchEvent(
      new WheelEvent('wheel',{bubbles:true,cancelable:true,deltaY:100})));
    await reserve.focus();
    assert.equal(await wheelCanceled(reserve),true);
    await tech.focus();
    assert.equal(await wheelCanceled(reserve),false);
    if (reference) {
      await reference.evaluate(()=>window.loadRule({techName:'',reservePoint:7.5}));
      const hostField = reference.getByRole('spinbutton');
      await hostField.focus();
      assert.equal(await wheelCanceled(hostField),true);
      await hostField.blur();
      assert.equal(await wheelCanceled(hostField),false);
      for (const [key,expected] of [['ArrowUp',8.5],['ArrowDown',7.5]]) {
        await hostField.press(key);
        assert.equal(await reference.evaluate(()=>window.referenceRule.reservePoint),expected);
      }
      await hostField.fill('0.5');
      for (const [key,expected] of [['ArrowDown',0],['ArrowDown',0],['ArrowUp',1]]) {
        await hostField.press(key);
        assert.equal(await reference.evaluate(()=>window.referenceRule.reservePoint),expected);
      }
    }
    await reserve.press('ArrowUp');
    assert.equal(await reserve.inputValue(),'8.5');
    await reserve.press('ArrowDown');
    assert.equal(await reserve.inputValue(),'7.5');
    await reserve.fill('0.5');
    await reserve.press('ArrowDown');
    assert.equal(await reserve.inputValue(),'0');
    await reserve.press('ArrowDown');
    assert.equal(await reserve.inputValue(),'0');
    await reserve.press('ArrowUp');
    await page.getByRole('button',{name:'保存规则',exact:true}).click();
    await page.waitForFunction(()=>document.querySelector('[role=status]')?.textContent==='规则已保存' &&
      [...document.querySelectorAll('button')].find(b=>b.textContent==='保存规则')?.disabled);
    assert.equal(saved.rule.reservePoint,1);
    if (reference) await reference.close();
    // Hold the first read past a tick, then hold a later one while another tick fires.
    const summary=page.getByText('家族科技升级插件规则',{exact:true});
    await tech.fill('未保存的名称');
    await reserve.fill('12');
    await summary.click();
    saved.rule={...saved.rule,techName:'家族防御=4',reservePoint:0};
    await summary.click();
    await page.waitForFunction(()=>document.querySelector('fieldset')?.disabled === false);
    assert.equal(await tech.inputValue(),'未保存的名称');
    assert.equal(await reserve.inputValue(),'12');
    assert.equal(await run.isDisabled(),true);
    await open();
    assert.equal(await tech.inputValue(),'家族防御=4');
    assert.equal(await reserve.inputValue(),'30000');
    assert.equal(saved.rule.reservePoint,0);
    assert.equal(await page.getByRole('button',{name:'保存规则',exact:true}).isDisabled(),true);
    await page.goto('http://family-tech.test/');
    await page.clock.install({time:new Date('2026-01-01T00:00:00Z')});
    await page.clock.pauseAt(new Date('2026-01-01T00:00:01Z'));
    const held=[];
    statusRead=route=>{held.push(route);};
    await summary.click();
    const waitCount=async n=>{
      for(let i=0;i<100 && held.length<n;i++)await new Promise(resolve=>setTimeout(resolve,10));
      assert.equal(held.length,n);
    };
    await waitCount(1);
    await page.clock.runFor(4000);
    assert.equal(held.length,1);
    await held[0].fulfill({json:{status:'done',lastResult:'首查完成'}});
    await page.getByText(/首查完成/).waitFor();
    await summary.click();
    await page.clock.runFor(2000);
    await waitCount(2);
    await summary.click();
    await page.clock.runFor(3000);
    await waitCount(3);
    const refreshSource=vue.slice(vue.indexOf('const refresh ='),vue.indexOf('const onManualUpgrade'));
    const pending=[];
    const original=runInNewContext('let alive=true;const data={value:null};'+refreshSource+
      '\n({refresh,isAlive:()=>alive,last:()=>data.value})',{shark:{invoke:()=>new Promise((resolve,reject)=>pending.push({resolve,reject}))}});
    const earlier=original.refresh(),later=original.refresh();
    pending[1].reject(new Error('模拟失败'));
    await later;
    assert.equal(original.isAlive(),false);
    await Promise.all([
      page.waitForEvent('requestfinished',request=>request===held[2].request()),
      held[2].fulfill({status:500,body:'状态查询失败'}),
    ]);
    await page.clock.runFor(6000);
    assert.equal(held.length,3);
    assert.equal(await page.getByText(/首查完成/).isVisible(),true);
    assert.equal(await page.getByRole('status').count(),0);
    const delayedStatus={status:'done',lastResult:'迟到的第二查'};
    pending[0].resolve(delayedStatus);
    await earlier;
    assert.equal(original.isAlive(),true);
    await held[1].fulfill({json:delayedStatus});
    await page.getByText(new RegExp(original.last().lastResult)).waitFor();
    await page.clock.runFor(3000);
    await waitCount(4);
    await Promise.all([
      page.waitForEvent('requestfinished',request=>request===held[3].request()),
      held[3].fulfill({status:500,body:'状态查询失败'}),
    ]);
    await summary.click();await summary.click();
    await page.clock.runFor(6000);
    assert.equal(held.length,4);
    // A manual run reads the snapshot even when the failed timer is dormant.
    await run.click();
    await waitCount(5);
    await held[4].fulfill({json:{status:'done',lastResult:'手动执行后恢复'}});
    await page.getByText(/手动执行后恢复/).waitFor();
    await page.clock.runFor(3000);
    await waitCount(6);
    await held[5].fulfill({json:{status:'done',lastResult:'定时读取已恢复'}});
    await page.getByText(/定时读取已恢复/).waitFor();
    statusRead=route=>route.fulfill({json:{status:'done',lastResult:'重新装载后恢复'}});
    await open();
    await page.getByText(/重新装载后恢复/).waitFor();
    await summary.click();
    console.log('通过：规则初始化、清空和数字保存、零值重开、仅执行一次已保存规则');
  } finally {
    await browser.close();
  }
}
replay().catch(error => { console.error(error); process.exitCode = 1; });
