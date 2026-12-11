import assert from 'node:assert/strict';
import { readHostSort } from './shark-host-table-sort.mjs';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const require = createRequire(import.meta.url);
const hostSort = process.env.SHARK_627_PLAYER_SAMPLE && readHostSort(process.env.SHARK_627_PLAYER_SAMPLE);
const { chromium } = require(process.env.PLAYWRIGHT_CORE || 'playwright-core');
const bundle = await build({
  stdin: { resolveDir: fileURLToPath(new URL('..',import.meta.url)), loader: 'tsx', contents: `
    import React from 'react';
    import { createRoot } from 'react-dom/client';
    import { api } from './src/api';
    import { NativeModulePanel } from './src/components/NativeModulePanel';
    import { SubmarineRules } from './src/components/SubmarineRules';
    import { System20View } from './src/components/System20View';
    import { fields } from './src/data/submarineRules.json';
    const rule = Object.fromEntries(fields.map(f => [f.key, f.key === 'mainSwitch' ? 1 : f.key === 'runMode' ? 2 : f.type === 'muti-select' ? [] : f.type === 'text' ? '' : 0]));
    Object.assign(rule,{mainSwitch:'1',runMode:'2',oresLength:99,autoUnlockArea:null,
      oilSwitch:[2,2,'1',99],shipIdArr:[3],areaIdArr:[3,1],keepPaidWrench:'007'});
    window.operations = [];
    const rows = [{ id:'sub-2',name:'2号潜艇',installLabel:'2号[探险家号] 空闲 (槽: 空 | 探险1 | 空)',status:'空闲',col1:'Lv.1',col2:'空 | 探险1 | 空' },
      { id:'skill-6',name:'探险',col1:'深度+2',col2:'碎片50/50',status:'仓库',action:{payload:{skillindex:6,name:'探险',level:1}}},
      { id:'skill-11',name:'节能',col1:'',col2:'',status:'仓库',action:{disabled:true,payload:{skillindex:11,name:'节能',level:10}}},
      { id:'skill-2',name:'抵御',col1:'',col2:'',status:'仓库',action:{disabled:true,payload:{skillindex:2,name:'抵御',level:1}}},
      { id:'frag-3',name:'探索碎片',col1:'99',col2:'',status:'仓库',action:{disabled:true,payload:{sid:3}}},
      { id:'frag-4',name:'节能碎片',col1:'0',col2:'',status:'仓库',action:{disabled:true,payload:{sid:4}}},
      { id:'frag-2',name:'加速碎片',col1:'100',col2:'',status:'仓库',action:{disabled:false,payload:{sid:2,name:'加速碎片'}}}];
    const snap = {ok:true,rows,metrics:[],columns:['潜艇','等级','技能','状态']};
    api.sharkRules = async () => ({config:{'潜艇自动化_柠檬_1_0_8':{enabled:false,rule}}});
    api.saveSharkRule = async (...args) => { window.operations.push(args); return {ok:true}; };
    let reads = 0;
    api.nativeModule = async () => {
      window.operations.push('refresh');
      if (++reads === 1) return {...snap,ok:false,rows:[],message:'读取深海数据失败'};
      if (window.failRead) throw window.failRead;
      if (window.emptyRead) return {...snap,rows:[],metrics:[]};
      return snap;
    };
    api.nativeAction = async (...args) => {
      window.operations.push(args);
      if (window.failTransport) throw Error('连接中断');
      const action = args[2];
      const message = action === 'skill_levelup' ? '碎片不足' : action === 'skill_install' ? '[探险]已安装到2号潜艇[探险家号]槽3!' : '技能[加速碎片]合成成功!';
      return {result:{ok:action !== 'skill_levelup',message},snapshot:snap};
    };
    const root = createRoot(document.getElementById('app'));
    root.render(<><SubmarineRules id={7}/><NativeModulePanel id={7} module="deepsea" title="深海" quickActions={[]} /></>);
    window.startAccountReplay = () => {
      window.readAccounts = [];
      window.ruleWrites = [];
      api.sharkRules = async id => {
        window.readAccounts.push(id);
        if (id === 8) await new Promise(resolve => { window.releaseRead = resolve; });
        return {config:{'潜艇自动化_柠檬_1_0_8':{enabled:id===7,rule:{...rule, keepPaidWrench:String(id),shipIdArr:[id]}}}};
      };
      api.saveSharkRule = async (id, plugin, changes) => {
        window.ruleWrites.push({id,changes});
        if (id === 7) await new Promise(resolve => { window.releaseSave = resolve; });
        return {ok:true};
      };
      window.switchAccount = id => root.render(<System20View id={id} ranchTimeMode={[false,()=>{}]} options={{farm:{},ranch:{}}}
        status={{serverTime:1000000,loggedIn:true,farm:{},ranch:{}}} onSavedOptions={()=>{}} />);
      window.switchAccount(7);
    };
  `}, bundle:true, write:false, format:'iife', jsx:'automatic', define:{'process.env.NODE_ENV':'"production"'}
});

const browser = await chromium.launch({headless:true, executablePath: process.env.CHROMIUM_EXECUTABLE || undefined});
try {
  const page = await browser.newPage();
  page.setDefaultTimeout(5000);
  await page.route('**/*',r=>r.abort());
  await page.setContent('<div id="app"></div>');
  await page.addScriptTag({content:bundle.outputFiles[0].text});
  const button = name => page.getByRole('button',{name,exact:true});
  await page.getByText('潜艇自动化 · 柠檬 1.0.8',{exact:true}).click();
  const mode = page.getByLabel('运行模式',{exact:true});
  const main = page.getByRole('checkbox',{name:'主开关',exact:true});
  assert.equal(await mode.locator('option:checked').innerText(),'2');
  assert.equal(await page.getByLabel('订单提交',{exact:true}).locator('option:checked').innerText(),'99');
  assert.equal(await main.isChecked(),false);
  await button('保存插件设置').click();
  const untouched = await page.evaluate(()=>window.operations.find(Array.isArray)[2].rule);
  assert.equal(untouched.runMode,'2');
  assert.equal(untouched.mainSwitch,'1');
  assert.equal(untouched.oresLength,99);
  assert.equal(untouched.autoUnlockArea,null);
  await main.check();
  await mode.selectOption({label:'手动设置'});
  assert.equal(await mode.locator('option:checked').innerText(),'手动设置');
  await page.getByLabel('筛选购买商品',{exact:true}).fill('超级');
  const check = name => page.getByRole('checkbox',{name,exact:true});
  await check('超级零件').check();
  await button('清空购买商品').click();
  await check('超级零件').check();
  await page.getByLabel('筛选购买商品',{exact:true}).fill('初级');
  await check('初级零件').check();
  await check('使用收费扳手').click();
  assert.equal(await check('使用收费扳手').isChecked(),true);
  assert.equal(await check('使用免费扳手').isChecked(),false);
  await check('使用免费扳手').check();
  await check('初心者号').check();
  await button('保存插件设置').click();
  const saved = await page.evaluate(()=>window.operations.filter(Array.isArray).at(-1));
  assert.equal(saved[0],7); assert.equal(saved[2].rule.runMode,2);
  assert.equal(saved[2].rule.mainSwitch,1);
  assert.deepEqual(saved[2].rule.goodsIdArr,[1574,1571]);
  assert.deepEqual(saved[2].rule.oilSwitch,[2,'1',99,1]);
  assert.deepEqual(saved[2].rule.shipIdArr,[3,1]);
  assert.deepEqual(saved[2].rule.areaIdArr,[3,1]);
  assert.equal(saved[2].rule.keepPaidWrench,'007');
  assert.equal(saved[2].enabled,false);
  await page.getByText('更新日志',{exact:true}).click();
  assert.equal(await page.getByLabel('版本',{exact:true}).inputValue(),'1.0.8');
  await page.getByLabel('版本',{exact:true}).selectOption('1.0.0');
  await page.getByText('增加全自动模式',{exact:true}).waitFor();
  await page.getByText('说明',{exact:true}).click();
  await page.getByText('读取深海数据失败',{exact:true}).waitFor();
  assert.equal(await page.getByRole('table',{name:'技能列表'}).count(),0);
  await button('刷新').click();
  await page.getByText('读取深海数据失败',{exact:true}).waitFor({state:'hidden'});
  const skills = page.getByRole('table',{name:'技能列表'});
  const skillRow = skills.getByRole('row').filter({hasText:'探险'});
  const fragments = page.getByRole('table',{name:'技能碎片'});
  const firstColumn = table => table.locator('tbody tr td:first-child').allTextContents();
  const skillData = [{index:6,level:1},{index:11,level:10},{index:2,level:1}];
  const fragData = [{name:'探索碎片',count:99},{name:'节能碎片',count:0},{name:'加速碎片',count:100}];
  function checkHostOrder(data,key,step,display,expected) {
    if (!hostSort) return;
    const order = ['ascending','descending',null][step];
    const sorted = order ? hostSort(data,key,order) : data;
    assert.deepEqual(Array.from(sorted,row=>String(row[display])),expected);
  }
  for (const [column, sequences] of [
    ['序号',[['2','6','11'],['11','6','2'],['6','11','2']]],
    ['名称 / 等级',[['6','2','11'],['11','2','6'],['6','11','2']]],
  ]) {
    for (const [step,expected] of sequences.entries()) {
      checkHostOrder(skillData,column === '序号' ? 'index' : 'level',step,'index',expected);
      await skills.getByRole('button',{name:column,exact:true}).click();
      assert.deepEqual(await firstColumn(skills),expected);
    }
  }
  for (const [step,expected] of [['节能碎片','探索碎片','加速碎片'],['加速碎片','探索碎片','节能碎片'],['探索碎片','节能碎片','加速碎片']].entries()) {
    checkHostOrder(fragData,'count',step,'name',expected);
    await fragments.getByRole('button',{name:'数量',exact:true}).click();
    assert.deepEqual(await firstColumn(fragments),expected);
  }
  await skillRow.getByRole('button',{name:'升级',exact:true}).click();
  await page.getByText('碎片不足',{exact:true}).waitFor();
  for (const title of ['已满级','碎片不足, 升级需要50个']) {
    assert.ok(await skills.getByTitle(title,{exact:true}).getByRole('button',{name:'升级'}).isDisabled());
  }
  for (const close of ['escape','backdrop','button']) {
    await skillRow.getByRole('button',{name:'安装',exact:true}).click();
    const dialog = page.getByRole('dialog',{name:'安装技能'});
    await dialog.waitFor();
    await page.getByLabel('槽位',{exact:true}).selectOption('2');
    if (close === 'escape') await page.keyboard.press('Escape');
    if (close === 'backdrop') await page.mouse.click(1,1);
    if (close === 'button') await dialog.getByRole('button',{name:'关闭安装窗口'}).click();
    await dialog.waitFor({state:'hidden'});
  }
  await skillRow.getByRole('button',{name:'安装',exact:true}).click();
  assert.equal(await page.getByLabel('槽位',{exact:true}).inputValue(),'');
  await page.getByText('探险 (序号6)',{exact:true}).waitFor();
  await button('确定安装').click();
  await page.getByRole('alert').getByText('请先选择潜艇和槽位!').waitFor();
  await page.getByLabel('槽位',{exact:true}).selectOption('1');
  await button('确定安装').click();
  await button('取消').click();
  await skillRow.getByRole('button',{name:'安装',exact:true}).click();
  assert.equal(await page.getByLabel('槽位',{exact:true}).inputValue(),'');
  await page.getByRole('combobox',{name:'潜艇',exact:true}).selectOption({label:'2号[探险家号] 空闲 (槽: 空 | 探险1 | 空)'});
  await button('确定安装').click();
  await page.getByText('请先选择潜艇和槽位!',{exact:true}).waitFor();
  await page.getByLabel('槽位',{exact:true}).selectOption('3');
  await button('确定安装').click();
  await page.getByText('[探险]已安装到2号潜艇[探险家号]槽3!',{exact:true}).waitFor();
  assert.ok(await page.getByRole('row').filter({hasText:'探索碎片'}).getByRole('button').isDisabled());
  await page.getByRole('row').filter({hasText:'加速碎片'}).getByRole('button').click();
  await page.getByText('技能[加速碎片]合成成功!',{exact:true}).waitFor();
  const ops = await page.evaluate(()=>window.operations);
  assert.equal(ops.filter(v=>v==='refresh').length,2);
  assert.deepEqual(ops.filter(v=>Array.isArray(v) && v[1]==='deepsea').map(v=>v.slice(2)),[
    ['skill_levelup',{skillindex:6,name:'探险',level:1}],['skill_install',{skillindex:6,name:'探险',shipIndex:2,bit:3}],['skill_compose',{sid:2,name:'加速碎片'}]
  ]);
  await page.evaluate(()=>{window.failTransport=true});
  await skillRow.getByRole('button',{name:'升级',exact:true}).click();
  await page.getByText('操作失败: 连接中断',{exact:true}).waitFor();
  assert.equal(await page.evaluate(()=>window.operations.filter(v=>v==='refresh').length),3);
  for (const [failure,message] of [[{errmsg:'查询超时'},'查询超时'],['读取中断','读取中断'],[{},'面板数据加载失败']]) {
    await page.evaluate(error=>{window.failRead=error},failure);
    await button('刷新').click();
    await page.getByText(message,{exact:true}).waitFor();
    assert.equal(await skills.count(),0);
    await page.evaluate(()=>{window.failRead=null});
    await button('刷新').click();
    await skills.waitFor();
    assert.equal(await page.getByText(message,{exact:true}).count(),0);
  }
  await page.evaluate(()=>{window.emptyRead=true});
  await button('刷新').click();
  await page.getByText('还未同步数据, 稍后再刷新试试!',{exact:true}).waitFor();
  assert.equal(await skills.count(),0);
  await page.evaluate(()=>{window.emptyRead=false});
  await button('刷新').click();
  await skills.waitFor();
  await page.evaluate(() => window.startAccountReplay());
  const rulesSummary = page.getByText('潜艇自动化 · 柠檬 1.0.8',{exact:true});
  const reserve = page.getByLabel('保留收费扳手数量',{exact:true});
  await rulesSummary.click();
  await reserve.fill('71');
  await button('保存插件设置').click();
  await page.waitForFunction(() => typeof window.releaseSave === 'function');
  await page.evaluate(() => window.switchAccount(8));
  await page.waitForFunction(() => typeof window.releaseRead === 'function');
  await rulesSummary.click();
  assert.equal(await button('保存插件设置').count(),0);
  await page.evaluate(() => window.switchAccount(9));
  await rulesSummary.click();
  await reserve.waitFor();
  assert.equal(await reserve.inputValue(),'9');
  await page.evaluate(async () => {
    window.releaseRead();
    window.releaseSave();
    await new Promise(resolve => requestAnimationFrame(() => requestAnimationFrame(resolve)));
  });
  assert.equal(await reserve.inputValue(),'9');
  assert.equal(await page.getByText('已保存潜艇插件规则',{exact:true}).count(),0);
  await button('保存插件设置').click();
  await page.getByText('已保存潜艇插件规则',{exact:true}).waitFor();
  assert.deepEqual(await page.evaluate(() => window.ruleWrites.map(({id,changes}) =>
    [id, changes.enabled, changes.rule.keepPaidWrench, changes.rule.shipIdArr])), [[7,true,'71',[7]],[9,false,'9',[9]]]);
  assert.deepEqual(await page.evaluate(() => window.readAccounts),[7,8,9]);
  console.log('通过：规则保存、技能操作和排序、首次失败、空快照、刷新失败和恢复');
} finally { await browser.close(); }
