import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const root = fileURLToPath(new URL('../', import.meta.url));
const fields = JSON.parse(readFileSync(new URL('../../backend/src/shark/ranchFamily/fields.json', import.meta.url)));
const plugin = '牧场家族任务与商店_朝暮夕阳_6_5';
const script = await build({ stdin: { contents: "import React from 'react'; import {createRoot} from 'react-dom/client'; import {RanchFamilyRules} from './src/components/RanchFamilyRules'; createRoot(document.getElementById('app')).render(<RanchFamilyRules id={7}/>);", resolveDir: root, loader:'tsx' }, bundle:true,write:false,define:{'process.env.NODE_ENV':'"production"'} });
const browser = await chromium.launch({ executablePath:process.env.CHROMIUM_PATH,headless:true });
try {
  let state = {enabled:false,rule:{month_taskexc:[2,5,2],jlqy_hyexc:[99999]}};
  const catalog = fields.map(field => field.key === 'jlqy_hyexc' ? {...field,options:[]} : field);
  let saves = 0;
  const errors = [];
  const page = await browser.newPage();
  page.on('pageerror',e=>errors.push(e.message));
  await page.route('**/*',async route=>{
    const url=new URL(route.request().url());
    assert.equal(url.origin,'http://offline.test');
    const path=decodeURIComponent(url.pathname);
    if(path==='/')return route.fulfill({contentType:'text/html',body:'<meta charset="utf-8"><main id="app"></main><script src="/app.js"></script>'});
    if(path==='/app.js')return route.fulfill({contentType:'text/javascript',body:script.outputFiles[0].text});
    if(path==='/api/shark/ranch-family/fields')return route.fulfill({json:catalog});
    if(path==='/api/accounts/7/shark')return route.fulfill({json:{config:{[plugin]:state}}});
    assert.equal(route.request().method(),'PUT');
    assert.equal(path,'/api/accounts/7/shark/'+plugin);
    state=route.request().postDataJSON();saves++;
    return route.fulfill({json:{state}});
  });
  await page.goto('http://offline.test');
  const expand=()=>page.getByText('牧场家族任务与商店 6.5 · 插件规则').click();
  await expand();
  await page.getByLabel('启用插件').check();
  const ordered = field => page.getByRole('list',{name:field.label+'已选顺序',exact:true});
  const month = fields.find(field => field.key==='month_taskexc');
  await ordered(month).getByRole('listitem').first().getByRole('button').click();
  const expectedMulti = {};
  for(const field of catalog){
    const input=page.getByLabel(field.label,{exact:true});
    if(field.kind==='text')await input.fill('12');
    else if(field.kind==='select')await input.selectOption(String(field.options.at(-1).value));
    else if(field.key==='month_taskexc') expectedMulti[field.key] = [5,2];
    else if(!field.options.length) {
      await ordered(field).getByRole('button',{name:'移除99999'}).click();
      expectedMulti[field.key] = [];
    } else {
      const picks = field.options.slice(-2).reverse();
      await page.getByText(field.label,{exact:true}).and(page.locator('summary')).click();
      const group = page.getByRole('group',{name:field.label,exact:true});
      for(const option of picks) await group.getByRole('checkbox',{name:option.label,exact:true}).check();
      expectedMulti[field.key] = picks.map(option=>option.value);
    }
    if(field.help)await page.getByLabel(field.label+'说明',{exact:true}).click();
  }
  assert.equal(await page.getByLabel(/允许精灵奇遇购买/).isChecked(),false);
  await page.getByRole('button',{name:'保存插件规则'}).click();
  await page.getByText('已保存').waitFor();
  assert.equal(saves,1);assert.equal(Object.keys(state.rule).length,44);
  assert.equal(state.rule.family_sign,2);assert.equal(state.enabled,true);
  await page.reload();await expand();
  assert.equal(await page.getByLabel('牧场家族自动签到',{exact:true}).inputValue(),'2');
  assert.equal(await page.getByRole('textbox',{name:'几点以后开始执行(默认12点)',exact:true}).inputValue(),'12');
  for (const field of catalog) {
    const input = page.getByLabel(field.label, {exact:true});
    const expected = field.kind === 'text' ? '12' : field.kind === 'select'
      ? field.options.at(-1).value : expectedMulti[field.key];
    assert.deepEqual(state.rule[field.key], expected, field.key);
    if (field.kind === 'multi') {
      const labels = expected.map(value => '移除'+field.options.find(o=>o.value===value).label);
      assert.deepEqual(await ordered(field).getByRole('button').evaluateAll(items=>items.map(el=>el.getAttribute('aria-label'))),labels);
    } else assert.equal(await input.inputValue(), String(expected), field.key);
  }
  assert.deepEqual(errors,[]);
  console.log('44 项规则读写、9 个说明按钮、独立付费开关和重新载入通过');
} finally { await browser.close(); }
