import assert from 'node:assert/strict';
import {createRequire} from 'node:module';
import {fileURLToPath} from 'node:url';
import {join} from 'node:path';
import {execFileSync} from 'node:child_process';
import {sharkPluginById} from '../src/shark/catalog.ts';

const require = createRequire(import.meta.url);
const frontend = fileURLToPath(new URL('../../frontend/', import.meta.url));
const esbuild = createRequire(join(frontend, 'package.json'))('esbuild');
function browserTools() {
  if (process.env.PLAYWRIGHT_MODULE) return require(process.env.PLAYWRIGHT_MODULE);
  try { return require('playwright-core'); } catch {
    const globalModules = process.platform === 'win32'
      ? join(process.env.APPDATA, 'npm', 'node_modules') : execFileSync('npm', ['root','-g'], {encoding:'utf8'}).trim();
    return createRequire(join(globalModules,'rea-agents','package.json'))('playwright-core');
  }
}
const {chromium} = browserTools();
{
 const runner=await esbuild.build({stdin:{contents:"import React from 'react';import {createRoot} from 'react-dom/client';import {PasturePanel} from './src/components/PasturePanel';createRoot(document.getElementById('root')).render(<PasturePanel id={14}/>);",resolveDir:frontend,loader:'tsx'},bundle:true,jsx:'automatic',write:false,logLevel:'silent'});
 const plugin=sharkPluginById('牧•功能[番茄]@0.0.1');
 const browser=await chromium.launch({executablePath:process.env.PLAYWRIGHT_CHROMIUM_EXECUTABLE,headless:true});
 try{
  const page=await browser.newPage(), calls=[], errors=[];let saved={enabled:false,rule:{}}, started=false, refreshes=0;
  const times=[-1,0,0.5,90061.9];
  const overview={isok:true,syncTime:1800000000};
  for(const key of ['aqua','hall','bird','show']){
    overview[key]={info:key==='aqua'?{money:100}:{},tableData:times.map(time=>({time}))};
  }
  let failOverview=false;
  let pendingOverview;
  page.on('pageerror',e=>errors.push(String(e)));
  await page.route('**/*',async route=>{
   const url=new URL(route.request().url()),r=route.request();assert.equal(url.host,'127.0.0.1:38814');
   let value;
   if(url.pathname==='/')return route.fulfill({contentType:'text/html',body:'<meta charset="utf-8"><div id="root"></div><script src="/app.js"></script>'});
   if(url.pathname==='/app.js')return route.fulfill({contentType:'text/javascript',body:runner.outputFiles[0].text});
   if(url.pathname==='/api/shark/domain/ranch')value={plugins:[plugin]};
   else if(url.pathname.endsWith('/shark'))value={config:{[plugin.id]:saved}};
   else if(r.method()==='PUT'){saved=r.postDataJSON();value={ok:true,state:saved};}
   else {const action=url.pathname.split('/').pop();calls.push([action,r.postDataJSON()]);
    if(action==='getOverview' && pendingOverview) await pendingOverview;
    const book={compoundId:'1-1-1-c-1350',animal_name:'测试动物',keyName:'窝',isMaxLv:true,harvest:12,release:1,backpack:2};
    if(action==='runPastureModule')started=true;
    if(action==='getPastureData' && started)refreshes++;
    const state=started?{aqua:{running:refreshes<3,ok:true,summary:'养殖执行完成',logs:[]}}:{};
    const data={runPastureModule:{ok:true,started:true},getPastureData:state,getOverview:failOverview?{isok:false,direction:'概览回读失败'}:overview,getIllustrated:{rows:[book]},instantMature:{ok:true,started:true},exchangeIllustrated:{ok:true,started:true},findAnimal:{attributes:{id:1350}},getAScientificAnimal:[{id:1350,name:'测试动物',house:'窝'}],getOwnedBirdList:[{id:3,name:'飞鸟'}]}[action];value={ok:true,data};}
   return route.fulfill({json:value});
  });
  await page.goto('http://127.0.0.1:38814');const button=n=>page.getByRole('button',{name:n,exact:true});
  await button('规则').click();await page.getByLabel('插件总开关').check();await page.getByLabel('养殖子项总开关').check();await button('保存规则').click();await page.getByText('规则已保存',{exact:true}).waitFor();
  assert.equal(Object.keys(saved.rule).length,72);assert.equal(saved.rule.enable_aqua,true);
  const field=key=>page.locator('[data-rule="'+key+'"]');
  for(const [module,toggle,dependent,expectedSteps] of [['aqua','aq_canned','aq_canned_threshold',[100,600]],['bird','bd_uplv','bd_uplv_max',[600,10]]]){
    await page.getByLabel('模块',{exact:true}).selectOption(module);
    assert.equal(await field(dependent).count(),0);
    await field(toggle).getByRole('checkbox').check();
    assert.deepEqual(await page.locator('input[step]').evaluateAll(inputs=>inputs.map(input=>Number(input.step))),expectedSteps);
    await field(toggle).getByRole('checkbox').uncheck();
    assert.equal(await field(dependent).count(),0);
  }
  await field('bd_help').getByRole('checkbox').check();
  assert.equal(await field('bd_dispatch').locator('option[value="1"]').innerText(),'金币');
  assert.equal(await field('bd_help_types').locator('option[value="1"]').innerText(),'金钻');
  await field('bd_help').getByRole('checkbox').uncheck();
  await page.getByLabel('模块',{exact:true}).selectOption('aqua');
  await field('aq_release').getByRole('checkbox').check();
  await field('aq_animals').locator('select').selectOption('2');
  assert.equal(await field('aq_house_id').count(),1);
  assert.equal(await field('aq_release_ids').count(),0);
  await field('aq_animals').locator('select').selectOption('0');
  assert.equal(await field('aq_release_ids').count(),1);
  await field('aq_release').getByRole('checkbox').uncheck();
  for(const [module,toggle,children] of [
    ['aqua','aq_canned',['aq_canned_id','aq_canned_threshold','aq_canned_book_only','aq_canned_ids']],
    ['aqua','aq_gold_card',['aq_gold_card_min','aq_gold_card_mature']],
    ['hall','hf_feed',['hf_feed_ids','hf_food_buy']],['hall','hf_magic',['hf_magic_ids']],
    ['bird','bd_help',['bd_help_types']],['show','pf_pk',['pf_pk_max']],['show','pf_secret_box',['pf_secret_six']],
  ]){
    await page.getByLabel('模块',{exact:true}).selectOption(module);
    const checkbox=field(toggle).getByRole('checkbox'),previous=await checkbox.isChecked();
    for(const on of [false,true]){
      await checkbox.setChecked(on);
      for(const key of children)assert.equal(await field(key).count(),Number(on),key);
      if(toggle==='aq_gold_card' && on){
        await field('aq_gold_card_mature').getByRole('checkbox').check();
        assert.equal(await field('aq_gold_card_book_only').count(),1);
        await field('aq_gold_card_mature').getByRole('checkbox').uncheck();
        assert.equal(await field('aq_gold_card_book_only').count(),0);
      }
    }
    await checkbox.setChecked(previous);
  }
  await field('pf_sell').locator('input').fill('88');
  assert.equal(await field('pf_sell_keep').count(),1);
  await field('pf_sell').locator('input').fill('');
  assert.equal(await field('pf_sell_keep').count(),0);
  await page.getByLabel('模块',{exact:true}).selectOption('aqua');
  await field('aq_house_research').locator('option[value="1350"]').waitFor({state:'attached'});
  assert.ok(calls.some(([key])=>key==='getOwnedBirdList'));
  await page.getByLabel('动物名称').fill('测试动物');await button('查询').click();await page.getByText('动物 ID · 1350').waitFor();
  await button('读取窝棚科研动物').click();await page.getByLabel('追加到列表').first().selectOption('1350');
  await page.getByLabel('模块',{exact:true}).selectOption('bird');await button('读取已拥有飞鸟').click();await page.getByLabel('追加到列表').selectOption('3');await button('保存规则').click();await page.getByText('规则已保存',{exact:true}).waitFor();
  assert.deepEqual(saved.rule.aq_house_research,[1350]);assert.deepEqual(saved.rule.bd_dispatch_ids,[3]);
  await button('功能状态').click();await button('立即执行').first().click();
  await page.getByText('已开始执行，稍后自动刷新状态').waitFor();
  await page.getByRole('button',{name:'养殖',exact:true,pressed:true}).waitFor();
  await page.getByText('成功 0 · 失败 0 · 执行中 1 · 未执行 4',{exact:true}).waitFor();
  assert.ok(await button('执行中').isDisabled());
  await page.getByRole('row').filter({has:button('养殖')}).getByText('养殖执行完成',{exact:true}).waitFor();
  await page.getByText('成功 1 · 失败 0 · 执行中 0 · 未执行 4',{exact:true}).waitFor();
  assert.ok(await button('立即执行').first().isEnabled());
  await button('概览').click();assert.equal(calls.some(([key])=>key==='getOverview'),false);
  await button('刷新').click();await page.getByText('金币 100',{exact:false}).waitFor();
  const syncLabel=await page.evaluate(seconds=>'同步于 '+new Date(seconds*1000).toLocaleString(),overview.syncTime);
  await page.getByText(syncLabel,{exact:true}).waitFor();
  async function checkTimes(){
    for(const title of ['养殖','饲养大厅','栖息大树','表演场']){
      const section=page.getByRole('heading',{name:title,exact:true}).locator('..');
      assert.deepEqual(await section.locator('tbody tr td:last-child').allTextContents(),
        ['—',title==='养殖'?'00:00:00':'—','00:00:00','25:01:01']);
    }
  }
  await checkTimes();failOverview=true;
  let releaseOverview;
  pendingOverview = new Promise(resolve=>{releaseOverview=resolve;});
  const overviewRead = page.waitForRequest(request=>request.url().endsWith('/getOverview'));
  await button('刷新').click();
  await overviewRead;
  assert.equal(await button('刷新').isDisabled(),true);
  await button('图鉴').click();await page.getByText('尚未同步',{exact:true}).waitFor();
  assert.equal(calls.some(([key])=>key==='getIllustrated'),false);
  await button('刷新').click();await page.getByText('共 1 项 · 同步于',{exact:false}).waitFor();
  releaseOverview();
  await page.getByText('概览回读失败',{exact:true}).waitFor();
  await button('概览').click();
  await checkTimes();
  await button('图鉴').click();
  await page.getByLabel('测试动物').check();await page.getByText('已选 1 项',{exact:true}).waitFor();
  await page.getByLabel('每项数量').fill('2');await button('兑换选中 ×2').click();await page.getByText('已提交1项兑换任务，结果见「功能状态」页养殖日志').waitFor();
  await button('兑1只').click();await page.getByText('已提交兑换 测试动物，结果见「功能状态」页养殖日志').waitFor();
  await button('秒熟全部').click();await page.getByText('秒熟任务已开始，结果见养殖日志').waitFor();
  assert.equal(calls.filter(x=>x[0]==='getIllustrated').length,1);assert.deepEqual(calls.filter(x=>x[0]==='exchangeIllustrated').map(x=>x[1].number),[2,1]);assert.deepEqual(errors,[]);
  console.log('Browser replay passed: 72 saved fields, research and bird pickers, name lookup, status run, overview, batch/single exchange, maturity.');
 }finally{await browser.close();}
}
