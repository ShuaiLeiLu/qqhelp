import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { readFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';
import { runInNewContext } from 'node:vm';
import { readHostSort } from '../scripts/shark-host-table-sort.mjs';
import JSON5 from '../../backend/node_modules/json5/lib/index.js';
const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const manifest = JSON5.parse(readFileSync(new URL('../../../_shark/农•活动[番茄]@0.0.1/shark.json5', import.meta.url), 'utf8'));
const state = { pluginId:'tomato', enabled:false, rule:{...manifest['default-rule'],
  sjms:{...manifest['default-rule'].sjms,cook_area:[3,3],legacy_note:'保留旧键'},
  kaikaile_open_count:12,app_farm_partConversion_order_xsmpy:'02,2,坏'}, converters:[],
  panel:{running:false,lastTs:1,activities:[
    {module:'A',name:'农场案例',type:'farm',status:'成功',configActive:true},
    {module:'B',name:'牧场案例',type:'pasture',status:'失败',configActive:null},
    {module:'C',name:'牧场待查',type:'pasture',status:'新状态'},
    {module:'D',name:'牧场复查',type:'pasture',status:'失败',configActive:false},
    ...['未知状态','等待执行','活动未进行','未启用'].map((status,i) =>
      ({module:'E'+i,name:'牧场'+i,type:'pasture',status,configActive:null})),
  ]} };
const { outputFiles } = await build({stdin:{contents:"import {createRoot} from 'react-dom/client';import {TomatoActivityPanel} from './src/components/TomatoActivityPanel';createRoot(document.getElementById('root')).render(<TomatoActivityPanel id={7}/>);",
  resolveDir:fileURLToPath(new URL('../',import.meta.url)),loader:'tsx'},jsx:'automatic',bundle:true,write:false,define:{'process.env.NODE_ENV':'"production"'}});
const browser = await chromium.launch({executablePath:process.env.CHROMIUM_PATH,headless:true});
try {
  const page = await browser.newPage();
  page.setDefaultTimeout(6000);
  const errors = [], queries = [], saves = [];
  page.on('pageerror',e=>errors.push(e.message));
  await page.route('**/*',async route=>{
    const req=route.request(), url=new URL(req.url());
    if (url.pathname==='/') return route.fulfill({contentType:'text/html',body:'<!doctype html><meta charset=utf-8><main id="root"></main><script src="/app.js"></script>'});
    if (url.pathname==='/app.js') return route.fulfill({contentType:'application/javascript',body:outputFiles[0].text});
    if (url.pathname==='/api/accounts/7/shark-tomato') return route.fulfill({json:state});
    if (url.pathname==='/api/accounts/7/shark/tomato' && req.method()==='PUT') {
      const change=req.postDataJSON(); saves.push(change);
      state.enabled=change.enabled??state.enabled; Object.assign(state.rule,change.rule);
      return route.fulfill({json:{state:{enabled:state.enabled,rule:state.rule}}});
    }
    if (url.pathname==='/api/gamedata/activity-configs') {
      queries.push(Object.fromEntries(url.searchParams));
      if (queries.length === 1) return route.fulfill({status:503,json:{error:'配置暂不可读'}});
      return route.fulfill({json:{total:576,rows:[{name:'配置回放',source:'牧场',module:'fixture',playType:'测试',nested:{marker:'详细字段'}}]}});
    }
    errors.push(url.pathname); await route.abort();
  });
  await page.goto('http://tomato.fixture/'); await page.locator('summary').click();
  const tab=page.getByLabel('番茄活动页'), button=name=>page.getByRole('button',{name,exact:true});
  await page.getByRole('cell',{name:'农场案例'}).waitFor();
  const vue = readFileSync(new URL('../../../_shark/农•活动[番茄]@0.0.1/panel.vue',import.meta.url),'utf8');
  const source = vue.match(/const ACT_STATUS_RANK = [^;]+;\s*const actStatusRank = [^;]+;/)[0];
  const rank = runInNewContext(source + '\nactStatusRank');
  const hostSort = process.env.SHARK_627_PLAYER_SAMPLE && readHostSort(process.env.SHARK_627_PLAYER_SAMPLE);
  const entries = state.panel.activities;
  const fixedOrder = [[1,3,0,5,7,6,4,2],[2,4,6,7,5,0,3,1]];
  for (const [step,order] of ['ascending','descending','none'].entries()) {
    await button('状态').click();
    const expected = order === 'none' ? entries : hostSort ? hostSort(entries,'status',order,null,rank) : fixedOrder[step].map(i=>entries[i]);
    const cells = await page.locator('tbody tr').evaluateAll(rows=>rows.map(row=>[row.cells[0].textContent,row.cells[1].textContent]));
    assert.deepEqual(cells,Array.from(expected,(r,i)=>[String(i+1),r.name]));
  }
  assert.equal(await page.getByRole('row').filter({hasText:'牧场待查'}).locator('td').last().innerText(),'—');
  await button('状态').click();
  assert.equal(await button('保存设置').isDisabled(),true);
  await tab.selectOption('farm');
  const mountedSave = page.waitForResponse(r => r.request().method() === 'PUT');
  await button('保存设置').click(); await mountedSave;
  assert.deepEqual(saves[0].rule,{app_farm_partConversion:[],app_farm_partConversionExchange:[]});
  await tab.selectOption('status');
  assert.equal(await page.getByRole('columnheader',{name:'状态'}).getAttribute('aria-sort'),'none');
  await page.getByLabel('活动类型').selectOption('farm'); assert.equal(await page.locator('tbody tr').count(),1);
  await page.getByLabel('搜索活动').fill('不存在'); assert.equal(await page.locator('tbody tr').count(),0);
  await page.getByText('没有匹配的活动',{exact:true}).waitFor();
  await page.getByText(/共 8 个活动/).waitFor();
  state.panel.activities = [];
  await button('刷新').click(); await page.getByText('暂无数据，等活动周期启动后点「刷新」',{exact:true}).waitFor();
  state.panel.activities = entries;
  await tab.selectOption('mine');
  await page.getByLabel('开启抽奖',{exact:true}).check();
  assert.equal(await page.getByRole('textbox',{name:'目标总抽数'}).inputValue(),'12');
  await button('一键取消').click(); await button('一键全选').click();
  const converterSwitch = page.getByLabel('开启自动兑换',{exact:true});
  assert.equal(await converterSwitch.isChecked(),false);
  assert.equal(await page.getByRole('button',{name:/小生命瓶转换器 · 转换物品/}).count(),0);
  await converterSwitch.check();
  await button('一键取消').click();
  assert.equal(await converterSwitch.isChecked(),true);
  await button('一键全选').click();
  await page.getByRole('textbox',{name:'目标总抽数',exact:true}).fill('20');
  const toolsButton = page.getByRole('button',{name:/小生命瓶转换器 · 转换物品/});
  await toolsButton.click(); await button('✓ 小生命瓶').waitFor(); await button('关闭').click();
  state.converters = [{tools:['小生命瓶旧'],prizes:['旧奖励']},{tools:['小生命瓶甲'],prizes:['奖励甲','奖励乙']},
    {tools:['工具碎片甲'],prizes:[]}];
  await toolsButton.click(); await button('小生命瓶甲').click(); await button('关闭').click();
  state.converters = [];
  await page.getByRole('button',{name:/工具碎片转换器 · 兑换顺序/}).click();
  await page.getByRole('button',{name:/物品1$/}).waitFor(); await button('取消').click();
  await page.getByRole('button',{name:/小生命瓶转换器 · 兑换顺序/}).click();
  await page.getByText('当前顺序：2 → 2',{exact:true}).waitFor();
  await button('1. 奖励乙').click(); await button('1. 奖励乙').waitFor(); await button('清空').click();
  await page.getByText('当前顺序：未选择',{exact:true}).waitFor();
  await button('奖励乙').click(); await button('奖励甲').click(); await button('确定').click();
  await tab.selectOption('sjms');
  assert.equal(await page.getByLabel('自动执行',{exact:true}).count(),0);
  assert.ok(await page.getByLabel('7',{exact:true}).isDisabled());
  await page.getByLabel('开启',{exact:true}).check(); await page.getByLabel('制作美食').check(); await page.getByLabel('7',{exact:true}).check();
  const area3 = page.getByLabel('3',{exact:true});
  await area3.click(); assert.equal(await area3.isChecked(),true);
  await area3.click(); assert.equal(await area3.isChecked(),false);
  const invitations = '900001\n900002，900003';
  await tab.selectOption('fsrm');
  assert.ok(await page.getByLabel('邀请列表').isDisabled());
  await page.getByLabel('开启',{exact:true}).check();
  await page.getByLabel('邀请列表').fill(invitations);
  await page.getByLabel('开启',{exact:true}).uncheck();
  assert.equal(await page.getByLabel('邀请列表').inputValue(),invitations);
  await tab.selectOption('yylm'); await page.getByLabel('开启',{exact:true}).check(); await page.getByLabel('接受模式').selectOption('2');
  await page.getByLabel('邀请列表').fill(invitations); await page.getByLabel('插件总开关').check(); await page.getByLabel('活动版块').check();
  await button('保存设置').click(); await page.getByText('已保存',{exact:true}).waitFor();
  assert.equal(saves.length,2); assert.equal(state.rule.kaikaile_open_count,'20'); assert.equal(state.rule.app_farm_partConversion_order_xsmpy,'2,1');
  assert.deepEqual(saves[1].rule.app_farm_partConversion,['开启自动兑换']);
  assert.equal(state.rule.fsrm.invite_qq_list,invitations);
  assert.equal(state.rule.sjms.legacy_note,'保留旧键');
  assert.equal(state.rule.yylm.invite_qq_list,invitations);
  assert.deepEqual(state.rule.app_farm_partConversion_tools_xsmpy,['红色招聘券','绿色招聘券','小勇气瓶','小生命瓶','小生命瓶甲']);assert.deepEqual(state.rule.sjms.cook_area,[7]);assert.equal(state.rule.yylm.agree_model,2);
  const ruleVue = readFileSync(new URL('../../../_shark/农•活动[番茄]@0.0.1/rule.vue',import.meta.url),'utf8');
  const modules = JSON5.parse(ruleVue.match(/const ACTIVITY_MODULES = (\[[\s\S]*?\n\]);/)[1]);
  const toggle = ruleVue.match(/function toggleActList\(on\) \{[\s\S]*?\n\}/)[0];
  for (const section of ['mine','farm','pasture']) {
    await tab.selectOption(section);
    const actList = {value:modules.filter(m => m.type === section)};
    assert.ok(actList.value.length > 0);
    for (const on of [false,true]) {
      const reference = structuredClone(state.rule);
      await runInNewContext(toggle+'\ntoggleActList(on)',{shark:{rule:reference},actList,on});
      await button(on ? '一键全选' : '一键取消').click();
      const saved = page.waitForResponse(r => r.request().method()==='PUT');
      await button('保存设置').click(); await saved;
      assert.deepEqual(state.rule,reference,section+' '+on);
    }
  }
  await page.reload(); await page.locator('summary').click(); await tab.selectOption('mine');
  assert.equal(await page.getByRole('textbox',{name:'目标总抽数',exact:true}).inputValue(),'20');
  assert.equal(queries.length,0);
  await tab.selectOption('config'); await page.getByRole('alert').waitFor();
  await tab.selectOption('status'); await tab.selectOption('config');
  await page.getByRole('cell',{name:'配置回放'}).waitFor();
  assert.equal(queries.length,2);
  await button('详情').click(); await page.getByRole('heading',{name:'配置回放 - 详情'}).waitFor();
  await page.getByText(/"marker": "详细字段"/).waitFor(); await button('关闭详情').click();
  const waitQuery = action => Promise.all([page.waitForResponse(r=>r.url().includes('/activity-configs?')),action()]);
  await page.clock.install();
  await page.clock.pauseAt(new Date(Date.now()+1000));
  const beforeSearch = queries.length;
  await page.getByLabel('搜索配置任意字段').fill('临时');
  await page.clock.runFor(250);
  await page.getByLabel('搜索配置任意字段').fill('详细字段');
  await page.clock.runFor(399);
  assert.equal(queries.length,beforeSearch);
  await waitQuery(()=>page.clock.runFor(1));
  assert.equal(queries.at(-1).search,'详细字段');
  await waitQuery(()=>page.getByLabel('配置来源').selectOption('ranch'));
  assert.equal(queries.at(-1).refresh,'false');
  await waitQuery(()=>page.getByLabel('只看进行中').check());
  assert.equal(queries.at(-1).refresh,'true');
  await waitQuery(()=>button('开始时间 ↓').click());
  assert.deepEqual([queries.at(-1).sortField,queries.at(-1).onlyActive,queries.at(-1).search,queries.at(-1).source],['expire_time','true','详细字段','ranch']);
  await waitQuery(()=>button('下一页').click()); assert.equal(queries.at(-1).page,'2');
  const beforeReturn = queries.length;
  await tab.selectOption('status'); await tab.selectOption('config');
  await page.getByRole('cell',{name:'配置回放'}).waitFor();
  assert.equal(await button('上一页').isDisabled(),false);
  assert.equal(await page.getByLabel('搜索配置任意字段').inputValue(),'详细字段');
  await page.clock.runFor(400);
  assert.equal(queries.length,beforeReturn);
  await waitQuery(()=>button('结束时间 ↓').click());
  assert.deepEqual([queries.at(-1).page,queries.at(-1).sortField],['1','name']);
  await waitQuery(()=>button('活动名称 ↓').click()); assert.equal(queries.at(-1).sortField,'start_time');
  await waitQuery(()=>button('向后五页').click()); assert.equal(queries.at(-1).page,'6');
  await waitQuery(()=>button('第 12 页').click()); assert.equal(queries.at(-1).page,'12');
  assert.equal(await button('下一页').isDisabled(),true);
  await waitQuery(()=>button('向前五页').click()); assert.equal(queries.at(-1).page,'7');
  await waitQuery(()=>button('刷新').click()); assert.equal(queries.at(-1).page,'1');
  state.rule.app_farm_partConversion = true;
  await page.reload(); await page.locator('summary').click(); await tab.selectOption('mine');
  assert.equal(await converterSwitch.isChecked(),false);
  assert.equal(state.rule.app_farm_partConversion,true);
  const legacySave = page.waitForResponse(r=>r.request().method()==='PUT');
  await button('保存设置').click(); await legacySave;
  assert.deepEqual(state.rule.app_farm_partConversion,[]);
  assert.deepEqual(errors,[]); console.log('番茄活动浏览器离线回放通过');
} finally { await browser.close(); }
