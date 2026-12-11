import assert from 'node:assert/strict';
import { createServer } from 'node:http';
import { createRequire } from 'node:module';
import { readFile } from 'node:fs/promises';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';
import { test } from 'node:test';

const require = createRequire(import.meta.url);
const backend = createRequire(new URL('../../backend/package.json',import.meta.url));
const { chromium } = require(process.env.PLAYWRIGHT_CORE || 'playwright-core');
const path = new URL('../../../_shark/农•功能[番茄]@0.0.1/shark.json5',import.meta.url);
const defaults = backend('json5').parse(await readFile(path,'utf8'))['default-rule'];

function buildPanel(){
  return build({bundle:true,write:false,jsx:'automatic',stdin:{loader:'tsx',
    resolveDir:fileURLToPath(new URL('../',import.meta.url)),contents:
    "import {createRoot} from 'react-dom/client';import {FarmPluginControls} from './src/components/FarmPluginControls';createRoot(document.getElementById('root')).render(<FarmPluginControls id={1} loggedIn/>);"}});
}

test('01 点击立即执行后先显示启动回执，第 3 秒和第 8 秒读取状态', async t=>{
  const {outputFiles}=await buildPanel();
  const browser=await chromium.launch({headless:true,executablePath:process.env.CHROMIUM_PATH});
  t.after(()=>browser.close());
  const page=await browser.newPage();
  await page.clock.install({time:new Date('2026-01-01T00:00:00Z')});
  await page.clock.pauseAt(new Date('2026-01-01T00:00:01Z'));
  await page.setContent('<main id="root"></main>');
  await page.evaluate(defaults=>{
    const begin=Date.now();
    const snapshot={states:{},alerts:[],pkg:{items:[],logs:[]},stat:{},pool:{pools:{}}};
    window.farmCalls=[];
    window.fetch=async (url,options)=>{
      if(url.endsWith('/farm-plugin')) return Response.json({enabled:true,pluginId:'01',defaults,rule:defaults,labels:{}});
      const input=JSON.parse(options.body);
      window.farmCalls.push([input.action,input.key,Date.now()-begin]);
      if(input.action==='status') return Response.json(snapshot);
      if(input.action==='run') return Response.json({started:true});
      return Response.json([]);
    };
  },defaults);
  await page.addScriptTag({content:outputFiles[0].text});
  await page.getByText('番茄 · 农场功能与规则',{exact:true}).click();
  const transport=page.getByRole('row').filter({has:page.getByRole('button',{name:'运输机',exact:true})});
  await transport.getByRole('button',{name:'立即执行'}).click();
  await page.getByText('已开始执行，稍后自动刷新状态',{exact:true}).waitFor();
  // Keep the normal five-second state-page polling out of the manual-run trace.
  await page.getByRole('button',{name:'包裹管理',exact:true}).click();
  const reads=()=>page.evaluate(()=>window.farmCalls.filter(([action])=>action==='status').map(([, ,time])=>time));
  assert.deepEqual(await reads(),[0]);
  await page.clock.runFor(2999);
  assert.deepEqual(await reads(),[0]);
  await page.clock.runFor(1);
  assert.deepEqual(await reads(),[0,3000]);
  await page.clock.runFor(5000);
  assert.deepEqual(await reads(),[0,3000,8000]);
});

test('浏览器离线回放：规则编辑、单模块执行、状态刷新、包裹及统计 CSV', async t=>{
  const {outputFiles} = await buildPanel();
  const settings={enabled:defaults.enable,pluginId:'01',defaults,rule:structuredClone(defaults),labels:{}};
  const calls=[];
  let releaseTransport;
  const transportReply=new Promise(resolve=>{releaseTransport=resolve;});
  t.after(()=>releaseTransport());
  const rows=[{name:'测试,"果实"',value:3,min:2,max:4,seen:2,first:'昨日',last:'今日'}];
  const idle={running:false,ok:null,lastTime:0,summary:'尚未执行',direction:'',logs:[]};
  const snapshot={states:{transport:idle,wish:idle},
    alerts:[],pkg:{items:[{id:31,name:'铂金红包',num:2},{id:171,name:'应龙包裹',num:1}],totalOpened:2,lastQuery:'今天',lastOpen:'昨天',lastResult:'本次开启2个包裹',logs:[]},
    stat:{lastUpdate:'早上',syncCount:2,running:false,stores:{}},pool:{total:3,syncCount:2,lastUpdate:'早上',
      pools:{charm:rows,fish:[...rows,{...rows[0],name:'另一个物品',seen:1}]}}};
  const server=createServer(async(req,res)=>{
    if(req.url==='/'){res.setHeader('Content-Type','text/html; charset=utf-8');res.end('<html><body><div id="root"></div><script src="/app.js"></script></body></html>');return;}
    if(req.url==='/app.js'){res.setHeader('Content-Type','text/javascript');res.end(outputFiles[0].contents);return;}
    let raw=''; for await(const part of req)raw+=part;
    const body=raw?JSON.parse(raw):{}; const respond=data=>{res.setHeader('Content-Type','application/json');res.end(JSON.stringify(data));};
    if(req.url.endsWith('/farm-plugin'))return respond(settings);
    if(req.url.endsWith('/shark/01')){Object.assign(settings.rule,body.rule);settings.enabled=body.enabled;return respond({state:settings});}
    calls.push(body);
    if(body.action==='status')return respond(snapshot);
    if(body.action==='run'){
      if(body.key==='transport')await transportReply;
      return respond({summary:'已执行 '+body.key});
    }
    if(body.action==='crops'||body.action==='formulas')return respond([{id:77,name:'离线目录',unlock_level:4}]);
    if(body.action==='clearPool'){
      snapshot.pool.pools={};snapshot.pool.total=0;
      return respond({ok:true});
    }
    return respond({message:'完成'});
  });
  await new Promise(resolve=>server.listen(0,'127.0.0.1',resolve));
  t.after(()=>{server.closeAllConnections();return new Promise(resolve=>server.close(resolve));});
  const browser=await chromium.launch({headless:true,executablePath:process.env.CHROMIUM_PATH});
  t.after(()=>browser.close());const page=await browser.newPage();const errors=[];
  page.on('pageerror',e=>errors.push(e.message));
  const origin='http://127.0.0.1:'+server.address().port;
  await page.route('**/*',route=>route.request().url().startsWith(origin)?route.continue():route.abort());
  await page.goto(origin);await page.locator('summary').click();
  const group=page.getByRole('combobox',{name:'功能模块'});
  assert.equal(await group.inputValue(),'exchange');
  assert.equal(await group.locator('option').count(),13);
  const checked=new Set();
  const formulaMenu=()=>page.getByText('选择sm_formula',{exact:true});
  const formulaQuantity=()=>page.getByRole('checkbox',{name:'加工库存少于N个的产品',exact:true});
  const formulaLimit=()=>page.getByRole('spinbutton',{name:'sm_formula_quantity',exact:true});
  const moduleRow=(name)=>page.getByRole('row').filter({has:page.getByRole('button',{name,exact:true})});
  assert.equal(await page.getByLabel('enable',{exact:true}).isChecked(),settings.enabled);
  await page.getByLabel('enable',{exact:true}).check();
  for(const module of await group.locator('option').evaluateAll(opts=>opts.map(opt=>opt.value))){
    await group.selectOption(module);
    if(module==='square'){
      assert.equal(await formulaLimit().count(),0);
      await formulaMenu().click();
      await formulaQuantity().check();
      assert.equal(Number(await formulaLimit().inputValue()),defaults.sm_formula_quantity);
      checked.add('sm_formula_quantity');
      await formulaQuantity().uncheck();
    }
    if(module==='stat')assert.equal(await page.getByLabel('stat_error_alert').count(),0);
    const widgets=await page.locator('fieldset :is(input, select, textarea)[aria-label]:not([type="search"]), fieldset [data-rule] input').evaluateAll(nodes=>nodes.map(n=>({
      key:n.getAttribute('aria-label') ?? n.closest('[data-rule]').getAttribute('data-rule'),value:n.type==='checkbox'?n.checked:n.value
    })));
    for(const w of widgets){
      if(w.key==='sub.index'||w.key==='sub.areaid'){checked.add('submarines');assert.equal(w.value,'0');continue;}
      if(w.key==='目标等级'||w.key.startsWith('upgradeSubmarine.')){checked.add('upgradeSubmarine');assert.equal(w.value,'0');continue;}
      const def=defaults[w.key];
      assert.notEqual(def,undefined,w.key);
      assert.equal(String(w.value),String(def),w.key);
      checked.add(w.key);
    }
    const arrays = await page.locator('fieldset fieldset').evaluateAll(nodes=>nodes.map(node=>({
      key:node.getAttribute('aria-label') ?? node.querySelector(':scope > legend')?.textContent,
      length:node.hasAttribute('aria-label') ? node.querySelectorAll('input:checked').length
        : node.querySelectorAll(':scope > ol > li, :scope > details > ol > li').length,
    })));
    for (const {key,length} of arrays) if (Array.isArray(defaults[key])) {
      assert.equal(length,defaults[key].length,key);
      checked.add(key);
    }
  }
  assert.deepEqual([...checked].sort(),Object.keys(defaults).filter(k=>!['enable','stat_error_alert'].includes(k)).sort());
  await group.selectOption('fish');await page.getByLabel('fishFood',{exact:true}).selectOption('2');
  await page.getByLabel('fishFood',{exact:true}).selectOption('0');
  await group.selectOption('transport');
  await page.getByLabel('om_interval',{exact:true}).fill('15');
  await page.getByRole('button',{name:'保存规则'}).click();await page.getByText('已保存',{exact:true}).waitFor();
  assert.equal(settings.rule.om_interval,15);
  await moduleRow('运输机').getByRole('button',{name:'立即执行'}).click();
  assert.equal(await moduleRow('运输机').getByRole('button',{name:'执行中',exact:true}).isDisabled(),true);
  await moduleRow('许愿树').getByRole('button',{name:'立即执行'}).click();
  await page.getByText('已执行 wish',{exact:true}).waitFor();
  releaseTransport();
  await page.getByText('已执行 transport',{exact:true}).waitFor();
  assert.ok(calls.some(c=>c.action==='run'&&c.key==='transport'));
  await group.selectOption('qt');await page.getByRole('button',{name:'新增配置位'}).click();
  assert.equal(await page.getByLabel('sub.index',{exact:true}).count(),2);
  await page.getByLabel('sub.index',{exact:true}).nth(1).selectOption('5');
  await page.getByRole('button',{name:'保存规则'}).click();await page.getByText('已保存',{exact:true}).waitFor();
  assert.deepEqual(settings.rule.submarines,[{index:0,areaid:0},{index:5,areaid:0}]);
  await page.getByRole('button',{name:'删除末位'}).click();assert.equal(await page.getByLabel('sub.index',{exact:true}).count(),1);
  await group.selectOption('xiaotan');
  await page.getByText('选择tsm_buy_crop',{exact:true}).click();
  await page.getByRole('checkbox',{name:'77-离线目录',exact:true}).waitFor();
  await page.getByRole('checkbox',{name:'加工坊材料',exact:true}).check();
  await page.getByLabel('筛选购买果实').fill('离线');
  assert.equal(await page.getByRole('checkbox',{name:'加工坊材料',exact:true}).count(),0);
  await page.getByRole('button',{name:'移除 加工坊材料',exact:true}).waitFor();
  await page.getByRole('checkbox',{name:'77-离线目录',exact:true}).waitFor();
  await group.selectOption('square');await formulaMenu().click();
  await page.getByRole('checkbox',{name:'77-离线目录(lv4)',exact:true}).waitFor();
  await page.getByRole('button',{name:'包裹管理',exact:true}).click();
  await page.getByRole('cell',{name:'铂金红包'}).waitFor();
  await page.getByText('最近结果：本次开启2个包裹').waitFor();
  await page.getByRole('button',{name:'数量',exact:true}).click();
  assert.equal(await page.locator('table:visible tbody tr').first().locator('td').first().innerText(),'171');
  await page.getByRole('button',{name:'刷新',exact:true}).click();assert.ok(!calls.some(c=>c.action==='open'));
  await group.selectOption('stat');await page.getByRole('button',{name:'立即同步勾选模块'}).click();
  await page.getByText(/累计同步 2 个时段 · 上次完成 早上/).waitFor();
  await page.getByRole('button',{name:'商店统计',exact:true}).click();
  await page.getByRole('combobox',{name:'',exact:true}).selectOption('fish');
  await page.getByRole('button',{name:'出现次数'}).click();
  assert.equal(await page.locator('table:visible tbody tr').first().locator('td').nth(1).innerText(),'另一个物品');
  await page.getByRole('combobox',{name:'',exact:true}).selectOption('charm');
  await page.getByText('完成',{exact:true}).waitFor();assert.ok(calls.some(c=>c.action==='sync'));
  for(const all of [false,true]){
    const event=page.waitForEvent('download');
    await page.getByRole('button',{name:all?'导出全部CSV':'导出当前模块CSV'}).click();
    const file=await event;assert.match(file.suggestedFilename(),/^商店统计_(全部|魅力之星)_\d{10}\.csv$/);
    const bytes=await readFile(await file.path());
    assert.equal(bytes.subarray(0,3).toString('hex'),'efbbbf');
    const csv=bytes.toString('utf8');assert.equal(csv.split('\r\n').length,all?3:2);
    assert.match(csv,/"测试,""果实"""/);assert.equal(csv.includes('另一个物品'),all);
  }
  await page.getByRole('button',{name:'清空统计'}).click();
  await page.getByRole('cell',{name:'测试,"果实"'}).waitFor({state:'detached'});
  await page.getByText('累计同步 2 个时段 · 上次 早上',{exact:true}).waitFor();
  await page.getByRole('button',{name:'导出当前模块CSV'}).click();
  await page.getByText('暂无统计数据可导出',{exact:true}).waitFor();
  assert.ok(calls.some(c=>c.action==='clearPool'));assert.deepEqual(errors,[]);
});
