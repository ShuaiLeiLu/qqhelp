import assert from 'node:assert/strict';
import {createRequire} from 'node:module';
import {readFileSync} from 'node:fs';
import {fileURLToPath} from 'node:url';
import {build} from 'esbuild';

const {chromium}=createRequire(import.meta.url)(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const root=fileURLToPath(new URL('../',import.meta.url));
const vue=readFileSync(new URL('../../../_shark/农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0/rule.vue',import.meta.url),'utf8');
const keys=[...vue.matchAll(/v-model="shark.rule.(\w+)"/g)].map(m=>m[1]);
const labels=[...vue.matchAll(/<el-text>([^<]+)<\/el-text>/g)].map(m=>m[1]);
const help=vue.match(/<el-tooltip[^>]*content="([^"]+)"/)[1];
const {outputFiles}=await build({stdin:{resolveDir:root,loader:'tsx',contents:
  "import {createRoot} from 'react-dom/client';import {StorageLockRules} from './src/components/StorageLockRules';createRoot(document.querySelector('main')).render(<StorageLockRules id={7}/>);"},
  jsx:'automatic',bundle:true,write:false,define:{'process.env.NODE_ENV':'"production"'}});
const css=readFileSync(new URL('../src/styles/components.css',import.meta.url),'utf8');
const plugin='农场仓库作物果实锁定_解锁_朝暮夕阳_5_0';
const browser=await chromium.launch({headless:true,executablePath:process.env.CHROMIUM_PATH});
try {
  const context=await browser.newContext();
  const page=await context.newPage();
  const calls=[], errors=[], patches=[];
  let state={enabled:false,rule:{}};
  let pendingRuleRead;
  page.on('pageerror',e=>errors.push(e.message));
  await context.route('**/*',async route=>{
    const req=route.request(),path=decodeURIComponent(new URL(req.url()).pathname);
    if(path==='/')return route.fulfill({contentType:'text/html',body:'<meta charset="utf-8"><link rel="stylesheet" href="/app.css"><main></main><script src="/app.js"></script>'});
    if(path==='/app.js')return route.fulfill({contentType:'application/javascript',body:outputFiles[0].text});
    if(path==='/app.css')return route.fulfill({contentType:'text/css',body:css});
    calls.push([req.method(),path]);
    if(path==='/api/accounts/7/shark'){
      await pendingRuleRead;
      return route.fulfill({json:{config:{[plugin]:state}}});
    }
    if(path==='/api/accounts/7/shark/'+plugin && req.method()==='PUT'){
      const patch=req.postDataJSON();
      patches.push(patch);
      state={...state,...patch,rule:{...state.rule,...patch.rule}};
      return route.fulfill({json:{state}});
    }
    if(path==='/api/accounts/7/shark/'+plugin+'/run' && req.method()==='POST')
      return route.fulfill({json:{result:{summary:'模拟仓库轮次完成'}}});
    errors.push(path);return route.abort();
  });
  await page.goto('http://offline.test');
  await page.locator('summary').click();
  const selects=page.locator('select'),expected={};
  assert.equal(keys.length,9);
  assert.equal(await selects.count(),keys.length);
  for(const [i,key] of keys.entries()){
    const select=selects.nth(i);
    assert.equal(await select.evaluate(el=>el.labels[0].firstChild.textContent),labels[i]);
    const options=[...vue.split('const '+key+'Options = [')[1].split(']')[0]
      .matchAll(/value: (\d),\s*label: '([^']+)'/g)].map(m=>[m[1],m[2]]);
    assert.deepEqual(await select.locator('option').evaluateAll(rows=>rows.map(r=>[r.value,r.text])),[['','无'],...options]);
    assert.equal(await select.inputValue(),'');
    const value=options.at(-1)[0];
    await select.selectOption(value);
    expected[key]=Number(value);
  }
  const button=page.getByRole('button',{name:'特殊情况说明'}),tip=page.locator('[role=tooltip]');
  assert.equal(await tip.isVisible(),false);
  await button.hover();assert.equal(await tip.innerText(),help);
  await page.locator('summary').hover();assert.equal(await tip.isVisible(),false);
  await selects.last().focus();await page.keyboard.press('Tab');
  assert.equal(await tip.isVisible(),true);
  await page.keyboard.press('Tab');assert.equal(await tip.isVisible(),false);
  assert.equal(calls.length,1);
  const run=page.getByRole('button',{name:'执行已保存规则'});
  assert.equal(await run.isDisabled(),true);
  await page.getByLabel('启用自动执行').check();
  await page.getByText('保存规则',{exact:true}).click();
  await page.getByText('规则已保存',{exact:true}).waitFor();
  assert.deepEqual(state.rule,expected);
  assert.equal(state.enabled,true);
  await page.reload();await page.locator('summary').click();
  await page.waitForFunction(()=>!document.querySelector('fieldset').disabled);
  for(const [i,key] of keys.entries())assert.equal(await selects.nth(i).inputValue(),String(expected[key]));
  assert.equal(await page.getByLabel('启用自动执行').isChecked(),true);
  await selects.first().selectOption('0');
  expected[keys[0]]=0;
  await page.getByText('保存规则',{exact:true}).click();
  await page.getByText('规则已保存',{exact:true}).waitFor();
  assert.deepEqual(state.rule,expected);
  await run.click();
  await page.getByText('模拟仓库轮次完成',{exact:true}).waitFor();
  assert.deepEqual(calls.map(c=>c[0]),['GET','PUT','GET','PUT','POST']);
  const save=page.getByRole('button',{name:'保存规则',exact:true});
  const toggle=page.getByLabel('启用自动执行');
  await selects.first().selectOption('1');
  await toggle.uncheck();
  await selects.first().selectOption('0');
  assert.equal(await save.isEnabled(),true);
  await toggle.check();
  assert.equal(await save.isDisabled(),true);
  assert.equal(await run.isEnabled(),true);
  assert.deepEqual(calls.map(c=>c[0]),['GET','PUT','GET','PUT','POST']);
  state={enabled:false,rule:{isLock2:'1',isLock3:1,isLock8:'2',isLock9:null}};
  await page.reload();await page.locator('summary').click();
  await page.waitForFunction(()=>!document.querySelector('fieldset').disabled);
  const selectFor=key=>selects.nth(keys.indexOf(key));
  const labelFor=key=>selectFor(key).locator('option:checked').innerText();
  assert.equal(await labelFor('isLock2'),'1');
  assert.equal(await labelFor('isLock3'),'1');
  assert.equal(await labelFor('isLock8'),'2');
  assert.equal(await labelFor('isLock9'),'无');
  await page.getByLabel('启用自动执行').check();
  await page.getByText('保存规则',{exact:true}).click();
  await page.getByText('规则已保存',{exact:true}).waitFor();
  assert.deepEqual(state.rule,{isLock2:'1',isLock3:1,isLock8:'2',isLock9:null});
  await selectFor('isLock2').selectOption({label:'锁定'});
  await page.getByText('保存规则',{exact:true}).click();
  await page.getByText('规则已保存',{exact:true}).waitFor();
  assert.deepEqual(state.rule,{isLock2:1,isLock3:1,isLock8:'2',isLock9:null});
  // Another window saves the pasture setting while the fruit edit is still a draft.
  await selectFor('isLock2').selectOption({label:'解锁'});
  const beforeHide=calls.length;
  await page.locator('summary').click();
  assert.equal(calls.length,beforeHide);
  assert.equal(state.rule.isLock2,1);
  const other=await context.newPage();
  await other.goto('http://offline.test');
  await other.locator('summary').click();
  await other.locator('select').nth(keys.indexOf('isLock9')).selectOption({label:'锁定'});
  await other.getByRole('button',{name:'保存规则',exact:true}).click();
  await other.getByText('规则已保存',{exact:true}).waitFor();
  assert.deepEqual(patches.at(-1),{rule:{isLock9:1}});
  await other.close();
  const beforeShow=calls.length;
  let finishRuleRead;
  pendingRuleRead=new Promise(resolve=>{ finishRuleRead=resolve; });
  const request=page.waitForRequest(req=>new URL(req.url()).pathname==='/api/accounts/7/shark');
  await page.locator('summary').click();
  await request;
  await page.waitForFunction(()=>document.querySelector('fieldset').disabled);
  assert.equal(await run.isDisabled(),true);
  assert.equal(await save.isDisabled(),true);
  finishRuleRead();
  pendingRuleRead=undefined;
  await page.waitForFunction(()=>!document.querySelector('fieldset').disabled);
  assert.equal(await labelFor('isLock2'),'解锁');
  assert.equal(await labelFor('isLock9'),'锁定');
  assert.equal(await run.isDisabled(),true);
  assert.deepEqual(calls.slice(beforeShow),[['GET','/api/accounts/7/shark']]);
  await page.getByText('保存规则',{exact:true}).click();
  await page.waitForFunction(()=>document.querySelector('select').value==='2' &&
    !document.querySelector('fieldset').disabled &&
    [...document.querySelectorAll('button')].find(b=>b.textContent==='保存规则').disabled);
  assert.deepEqual(patches.at(-1),{rule:{isLock2:2}});
  assert.deepEqual(state.rule,{isLock2:2,isLock3:1,isLock8:'2',isLock9:1});
  assert.equal(await labelFor('isLock9'),'锁定');
  const reference=process.env.SHARK_627_PLAYER_SAMPLE && await createRequire(import.meta.url)('../scripts/mount-shark-host-controls.cjs')(browser,`
    {let app;window.loadRule=(rule,fields)=>{
      app?.unmount();
      const model=Ft(rule);
      window.savedRule=model;
      app=IC({setup(){return ()=>M('div',null,fields.map(([key,options])=>M(app.component('ElSelect'),{
        modelValue:model[key],placeholder:'无','onUpdate:modelValue':value=>model[key]=value,
      },{default:()=>options.map(option=>M(app.component('ElOption'),option))})))}});app.use(zte).mount('#app');
    };}
  `);
  const oldRule={isLock2:[1],isLock3:{id:1},isLock8:{value:1},isLock9:false};
  state={enabled:false,rule:structuredClone(oldRule)};
  await page.reload();await page.locator('summary').click();
  await page.waitForFunction(()=>!document.querySelector('fieldset').disabled);
  assert.deepEqual(await Promise.all(Object.keys(oldRule).map(labelFor)),['无','解锁','','false']);
  if(reference){
    const fields=keys.map(key=>[key,[...vue.split('const '+key+'Options = [')[1].split(']')[0]
      .matchAll(/value: (\d),\s*label: '([^']+)'/g)].map(m=>({value:Number(m[1]),label:m[2]}))]);
    await reference.evaluate(([rule,fields])=>window.loadRule(rule,fields),[oldRule,fields]);
    assert.deepEqual(await reference.locator('#app .el-select').allInnerTexts(),await Promise.all(keys.map(labelFor)));
    assert.deepEqual(await reference.evaluate(()=>({...window.savedRule})),oldRule);
    await reference.close();
  }
  await page.getByLabel('启用自动执行').check();
  await page.getByText('保存规则',{exact:true}).click();
  await page.getByText('规则已保存',{exact:true}).waitFor();
  assert.deepEqual(state.rule,oldRule);
  assert.deepEqual(errors,[]);
  console.log('04 号仓库九项规则、悬停和键盘帮助、保存及重开回放通过');
} finally {await browser.close();}
