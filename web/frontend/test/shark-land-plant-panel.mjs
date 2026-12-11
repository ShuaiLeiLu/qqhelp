import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';
const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const root = fileURLToPath(new URL('../',import.meta.url));
const rulePage = readFileSync(new URL('../../../_shark/农场土地种植[戒]@1.6.3/rule.vue',import.meta.url),'utf8');
function originalOptions(name){
  const start=rulePage.indexOf('const '+name+' = [');
  assert.ok(start>=0);
  const end=rulePage.indexOf('];',start);
  assert.ok(end>start);
  return JSON.parse(runInNewContext(rulePage.slice(start,end+2)+'\nJSON.stringify('+name+')'));
}
const {outputFiles} = await build({ stdin:{contents:"import {createRoot} from 'react-dom/client'; import {LandPlantPanel} from './src/components/LandPlantPanel'; createRoot(document.querySelector('main')).render(<LandPlantPanel id={7}/>);",
  resolveDir:root,loader:'tsx'},jsx:'automatic', bundle:true,write:false,define:{'process.env.NODE_ENV':'"production"'} });
const browser=await chromium.launch({executablePath:process.env.CHROMIUM_PATH,headless:true});
try {
  const page=await browser.newPage();
  const errors=[],requests=[];
  page.on('pageerror',e=>errors.push(e.message));
  page.setDefaultTimeout(5000);
  const plugin='农场土地种植_戒_1_6_3';
  let state={enabled:false,rule:{autoBuySeeds:true,visible:true,delayHarvest:0,purchaseJieQiLimit:1}};
  let actionFailure;
  let holdCropQuery;
  const cropQueries=[];
  const manyCrops=Array.from({length:30},(_,index)=>({id:120-index,name:'同名作物',isRed:index%3===0}));
  // Run the original rule handler with the same ordered catalog reply.
  const originalLookup=rulePage.slice(rulePage.indexOf('const cropName = ref('),rulePage.indexOf('</script>'));
  const originalRows=await runInNewContext(originalLookup+"\ncropName.value='同名'; findCropId().then(()=>cropInfo.value)",{
    ref:value=>({value}),shark:{invoke:(method,filter,partial)=>{
      assert.deepEqual([method,filter.name,partial],['@getCropConfigs','同名',true]);
      return manyCrops;
    }},
  });
  const rows=[{land:1,level:'普通土地',crop:'豌豆',stage:'发芽',seconds:2},{land:2,level:'普通土地',crop:'水稻',stage:'发芽',seconds:3605},
    {land:3,level:'普通土地',crop:'空',stage:'',seconds:0},{land:4,level:'普通土地',crop:'小麦',stage:'发芽',seconds:2}];
  await page.route('**/*',async route=>{
    const r=route.request(),path=new URL(r.url()).pathname;
    if(path==='/')return route.fulfill({contentType:'text/html',body:'<!doctype html><meta charset=utf-8><main></main><script src="/app.js"></script>'});
    if(path==='/app.js')return route.fulfill({contentType:'application/javascript',body:outputFiles[0].text});
    if(path==='/shark-land-plant-author.png') return route.fulfill({path:fileURLToPath(new URL('../public/shark-land-plant-author.png',import.meta.url))});
    if(path.endsWith('/shark'))return route.fulfill({json:{config:{[plugin]:state}}});
    if(r.method()==='PUT' && decodeURIComponent(path).endsWith('/shark/'+plugin)){state=r.postDataJSON();return route.fulfill({json:{state}});}
    if(path.endsWith('/land-plugin/crops')){
      const q=new URL(r.url()).searchParams.get('q');
      cropQueries.push(q);
      if(q==='迟到的查询' && holdCropQuery) return holdCropQuery(route);
      assert.ok(q);
      if(q==='模拟失败')return route.fulfill({status:500,body:'error'});
      if(q==='空配置')return route.fulfill({json:{items:null}});
      if(q==='同名')return route.fulfill({json:{items:manyCrops}});
      return route.fulfill({json:{items:q==='豌豆'?[{id:8,name:'豌豆',isRed:true},{id:9,name:'白豌豆',isRed:false}]:[]}});
    }
    if(path.endsWith('/land-plant/panel')){
      const data=r.postDataJSON();requests.push(data);
      if (actionFailure && data.action!=='show') return route.fulfill({json:actionFailure});
      return route.fulfill({json:{ok:true,summary:'完成',rows:data.action==='show'?rows:undefined}});
    }
    errors.push('unexpected request '+path);await route.abort();
  });
  const open=async()=>{await page.goto('http://land.fixture/');await page.locator('summary').first().click();
    await page.getByRole('cell',{name:'豌豆',exact:true}).waitFor();};
  const button=name=>page.getByRole('button',{name,exact:true});
  await open();
  const originalToggle=rulePage.match(/const tipExpanded = ref\(false\);[\s\S]*?const toggleTips = \(\) => \{[\s\S]*?\};/);
  assert.ok(originalToggle);
  const tipsModel=runInNewContext(originalToggle[0]+'\n({tipExpanded,toggleTips})',{ref:value=>({value})});
  const tips=button('重要提示');
  const tipText=page.getByText('请开启自动种植。逐地指定优先，其次为运输机缺果，再按所选方案种植。',{exact:true});
  async function checkTips(){
    assert.equal(await tips.getAttribute('aria-expanded'),String(tipsModel.tipExpanded.value));
    assert.equal(await tipText.isVisible(),tipsModel.tipExpanded.value);
  }
  await checkTips();
  await tips.click();tipsModel.toggleTips();await checkTips();
  await page.getByLabel('显示不重要功能').uncheck();
  assert.equal(await tips.count(),0);
  await page.getByLabel('显示不重要功能').check();await checkTips();
  await tips.click();tipsModel.toggleTips();await checkTips();
  await tips.click();tipsModel.toggleTips();await checkTips();
  await open();
  assert.equal(await tips.getAttribute('aria-expanded'),'false');
  const choices=label=>page.getByLabel(label,{exact:true}).locator('option').evaluateAll(opts=>opts.slice(1).map(o=>[o.value,o.textContent]));
  assert.deepEqual(await choices('种植方案'),originalOptions('plantTools').map(o=>[o.id,o.name]));
  assert.deepEqual(await choices('1季 2阶段'),originalOptions('fertilizerTools').map(o=>[String(o.tId),o.tName]));
  const mode=page.getByRole('group',{name:'施肥模式',exact:true});
  const originalModeGroup=rulePage.match(/<el-radio-group v-model="shark\.rule\.fertilizeMode">([\s\S]*?)<\/el-radio-group>/);
  assert.ok(originalModeGroup);
  const modeOptions=Object.fromEntries([...originalModeGroup[1].matchAll(/<el-radio label="([^"]+)">([^<]+)<\/el-radio>/g)]
    .map(([,value,label])=>[value,label]));
  assert.deepEqual(await mode.locator('label').allTextContents(),Object.values(modeOptions));
  const stageMode=mode.getByRole('radio',{name:modeOptions.stage,exact:true});
  const timeMode=mode.getByRole('radio',{name:modeOptions.time,exact:true});
  assert.equal(await stageMode.isChecked(),true);
  await timeMode.check();
  const interval=page.getByRole('spinbutton',{name:'间隔（分钟）',exact:true});
  assert.equal(await interval.inputValue(),'30');
  await button('增加五分钟').click();assert.equal(await interval.inputValue(),'35');
  await interval.fill('7.5');await interval.press('ArrowUp');assert.equal(await interval.inputValue(),'12.5');
  await interval.press('ArrowDown');assert.equal(await interval.inputValue(),'7.5');
  await interval.fill('1439');await button('增加五分钟').click();
  assert.equal(await interval.inputValue(),'1440');assert.equal(await button('增加五分钟').isDisabled(),true);
  await interval.fill('3');await button('减少五分钟').click();
  assert.equal(await interval.inputValue(),'1');assert.equal(await button('减少五分钟').isDisabled(),true);
  await interval.fill('');await button('保存规则').click();await page.getByText('规则已保存',{exact:true}).waitFor();
  assert.equal(state.rule.fertilizeInterval,null);
  assert.equal(state.rule.fertilizeMode,'time');
  await interval.fill('7.5');await stageMode.check();
  assert.deepEqual(await page.locator('tbody tr td:first-child').allTextContents(),['1','2','3','4']);
  assert.equal(await page.getByLabel('启用插件').isChecked(),false);
  assert.equal(await page.getByLabel('自动种植',{exact:true}).isChecked(),false);
  assert.equal(await page.getByRole('group',{name:'手套使用日期',exact:true}).count(),0);
  await page.getByLabel('启用插件').check();await page.getByLabel('自动种植',{exact:true}).check();
  await page.getByLabel('种植方案',{exact:true}).selectOption('ysj_ids');
  await page.getByLabel('优先运输机缺果').check();
  await page.getByLabel('1季 2阶段',{exact:true}).selectOption('33');
  const bronze=page.getByRole('checkbox',{name:'青铜手套',exact:true});
  const gold=page.getByRole('checkbox',{name:'黄金手套',exact:true});
  const gloveDays=page.getByRole('group',{name:'手套使用日期',exact:true});
  const wednesday=gloveDays.getByRole('checkbox',{name:'周三',exact:true});
  await bronze.check();
  assert.equal(await gold.isDisabled(),true);
  assert.deepEqual(await gloveDays.locator('label').allTextContents(),
    originalOptions('gloveHarvestDateList').map(o=>o.label));
  await wednesday.check();
  await page.getByLabel('本期节气全熟即用').check();
  await bronze.uncheck();
  assert.equal(await wednesday.isChecked(),true);
  assert.equal(await page.getByLabel('本期节气全熟即用').isChecked(),true);
  await page.getByLabel('指定种植').fill('1-3=#5');
  await button('保存规则').click();await page.getByText('规则已保存',{exact:true}).waitFor();
  assert.deepEqual(state.rule.gloveHarvestDate,[3]);assert.equal(state.rule.toolId_0_1,33);
  assert.deepEqual(state.rule.gloveHarvest,[]);
  assert.equal(state.rule.fertilizeInterval,7.5);
  assert.equal(state.rule.fertilizeMode,'stage');
  await open();
  assert.equal(await page.getByLabel('指定种植').inputValue(),'1-3=#5');
  assert.equal(await bronze.isChecked(),false);
  assert.equal(await gold.isChecked(),false);
  assert.equal(await page.getByLabel('本期节气全熟即用').isChecked(),true);
  await gold.check();
  assert.equal(await bronze.isDisabled(),true);
  assert.equal(await wednesday.isChecked(),true);
  await page.getByLabel('查找作物 ID').fill('豌豆');await button('查询').click();
  const resultRows=page.getByLabel('作物查询结果').locator('div');
  await resultRows.first().waitFor();
  assert.deepEqual(await resultRows.allTextContents(),['豌豆 - ID: 8 🌟红土地作物','白豌豆 - ID: 9']);
  const input=page.getByLabel('查找作物 ID');
  const waiting=new Promise(resolve=>{holdCropQuery=resolve;});
  await input.fill('迟到的查询');
  await input.press('Enter');
  const delayed=await waiting;
  assert.equal(await input.isEnabled(),true);
  assert.equal(await page.getByLabel('指定种植').isEnabled(),true);
  await input.fill('没有这种作物');
  await button('查询').click();
  await page.getByText('未找到该作物',{exact:true}).waitFor();
  await input.fill('');await input.press('Enter');await page.locator('output').waitFor({state:'hidden'});
  await delayed.fulfill({json:{items:[{id:123,name:'迟到结果'}]}});
  await page.getByText('迟到结果 - ID: 123',{exact:true}).waitFor();
  assert.deepEqual(cropQueries,['豌豆','迟到的查询','没有这种作物']);
  for(const [query,expected] of [[' 豌豆 ','未找到该作物'],['模拟失败','查询出错'],['空配置','未找到该作物']]){
    await input.fill(query);await input.press('Enter');await page.getByText(expected,{exact:true}).waitFor();
  }
  await input.fill('同名');await input.press('Enter');await resultRows.last().waitFor();
  assert.deepEqual(await resultRows.allTextContents(),originalRows.map(crop=>crop.name+' - ID: '+crop.id+(crop.isRed?' 🌟红土地作物':'')));
  assert.ok(await page.getByLabel('作物查询结果').evaluate(list=>list.clientHeight===200 && list.scrollHeight>list.clientHeight));
  await resultRows.last().scrollIntoViewIfNeeded();
  assert.ok(await page.getByLabel('作物查询结果').evaluate(list=>list.scrollTop>0));
  await input.fill('');await button('查询').click();await page.locator('output').waitFor({state:'hidden'});
  const first=page.locator('tbody tr').first();
  page.once('dialog',d=>d.dismiss());await first.getByRole('button',{name:'铲除',exact:true}).click();
  assert.equal(requests.filter(r=>r.action==='dig').length,0);
  const cases=[[first.getByRole('button',{name:'秒熟'}),'ripe',false,1],[first.getByRole('button',{name:'铲除'}),'dig',false,1],
    [button('一键秒熟农场作物'),'ripe',false,undefined],[button('一键铲除农场作物'),'dig',false,undefined],
    [button('秒熟时光作物'),'ripe',true,undefined],[button('铲除时光作物'),'dig',true,30],
    [button('秒熟时光作物'),'ripe',true,1],[button('铲除时光作物'),'dig',true,undefined]];
  for(const [target,action,time,land] of cases) {
    const count=requests.length;
    const dialog=page.getByRole('dialog');
    const choice=dialog.getByRole('combobox');
    if(time){
      await target.click();
      assert.equal(await choice.inputValue(),'all');
      assert.deepEqual(await choice.locator('option').allTextContents(),['全部',...Array.from({length:30},(_,i)=>'第'+(i+1)+'块')]);
      await choice.selectOption('12');
      if(action==='dig') await page.keyboard.press('Escape');
      else await dialog.getByRole('button',{name:'取消'}).click();
    }else{
      page.once('dialog',d=>d.dismiss());
      await target.click();
    }
    await page.getByText('已取消'+(action==='dig'?'铲除':time?'秒熟':'有机化肥秒熟')+(time?'时光作物':'作物'),{exact:true}).waitFor();
    assert.equal(requests.length,count);
    const refreshed=page.waitForResponse(r=>r.url().endsWith('/panel')&&r.request().postDataJSON().action==='show');
    if(time){
      await target.click();
      assert.equal(await choice.inputValue(),'all');
      if(land)await choice.selectOption(String(land));
      await dialog.getByRole('button',{name:'确定'}).click();
      await page.getByText('已'+(action==='dig'?'铲除':'秒熟')+(land?'第'+land+'块':'全部')+'时光作物',{exact:true}).waitFor();
    }else{
      page.once('dialog',d=>d.accept());
      await target.click();
    }
    await refreshed;
    const last=requests.filter(r=>r.action!=='show').at(-1);
    assert.deepEqual([last.action,last.time,last.land,last.confirmed],[action,time,land,true]);
  }
  const summary=page.locator('summary').first();
  const start=requests.length;
  const previousPlanting=state.rule.planting_rules;
  await page.getByLabel('指定种植').fill('2-4=#3');
  await summary.click(); await summary.click();
  await page.getByRole('cell',{name:'豌豆',exact:true}).waitFor();
  assert.equal(await page.getByLabel('指定种植').inputValue(),'2-4=#3');
  assert.equal(state.rule.planting_rules,previousPlanting);
  assert.deepEqual(requests.slice(start),[]);
  await open();
  assert.equal(await page.getByLabel('指定种植').inputValue(),previousPlanting);
  assert.deepEqual(requests.slice(start).map(r=>r.action),['show']);
  for (const [refreshPanel,reason] of [[true,'铲除未生效'],[false,'成长数据缺失']]) {
    actionFailure={ok:false,summary:reason,refreshPanel};
    const count=requests.length;
    page.once('dialog',d=>d.accept());
    const done=refreshPanel ? page.waitForResponse(r=>r.url().endsWith('/panel')&&r.request().postDataJSON().action==='show') : Promise.resolve();
    await button('一键铲除农场作物').click();await done;
    await page.getByText(reason,{exact:true}).waitFor();
    assert.deepEqual(requests.slice(count).map(r=>r.action),refreshPanel?['dig','show']:['dig']);
  }
  const historySource=rulePage.slice(rulePage.indexOf('const versionLogs = ref('),rulePage.indexOf('onMounted(',rulePage.indexOf('const currentVersionLog')));
  const history=runInNewContext(historySource+'\n({versionLogs,selectedVersion,currentVersionLog})',{
    ref:value=>({value}),computed:get=>({get value(){return get();}}),
  });
  const entries=JSON.parse(JSON.stringify(history.versionLogs.value));
  const historyPanel=page.getByRole('region',{name:'原包更新日志'});
  const versionSelect=historyPanel.getByRole('combobox');
  assert.equal(await versionSelect.isVisible(),true);
  assert.equal(await versionSelect.inputValue(),history.selectedVersion.value);
  assert.deepEqual(await versionSelect.locator('option').allTextContents(),entries.map(v=>v.version+' ('+v.date+')'));
  for(const entry of entries){
    await versionSelect.selectOption(entry.version);
    history.selectedVersion.value=entry.version;
    const original=history.currentVersionLog.value;
    assert.equal(await historyPanel.getByRole('heading',{level:4}).textContent(),original.version+' - '+original.date);
    assert.deepEqual(await historyPanel.getByRole('listitem').allTextContents(),Array.from(original.logs));
  }
  const priorRule=structuredClone(state.rule);
  state.rule={...priorRule,priorityPlanting:'旧方案'};
  await open();
  const scheme=page.getByLabel('种植方案',{exact:true});
  assert.equal(await scheme.locator('option:checked').innerText(),'旧方案');
  await page.getByText('指定种植填写说明',{exact:true}).click();
  await page.getByText('1-6=8|7-10=9|11-20=#3',{exact:true}).waitFor();
  const guide=page.locator('details').filter({has:page.getByText('指定种植填写说明',{exact:true})}).last();
  assert.ok((await guide.innerText()).includes(originalOptions('plantTools').map((v,i)=>'#'+(i+1)+' '+v.name).join('，')));
  await page.getByLabel('指定种植').fill('11-20=#3');
  await button('保存规则').click();await page.getByText('规则已保存',{exact:true}).waitFor();
  assert.equal(state.rule.priorityPlanting,'旧方案');
  assert.equal(state.rule.planting_rules,'11-20=#3');
  state.rule={...priorRule,gloveHarvest:[85,148]};
  await open();
  assert.equal(await gold.isChecked(),true);
  assert.equal(await bronze.isChecked(),true);
  await gold.uncheck();
  assert.equal(await bronze.isChecked(),true);
  assert.equal(await gold.isDisabled(),true);
  await button('保存规则').click();await page.getByText('规则已保存',{exact:true}).waitFor();
  assert.deepEqual(state.rule.gloveHarvest,[148]);
  const upgrades=['cgi_farm_upgrade','旧土地'];
  state.rule={...priorRule,gloveHarvest:[148],instantCookedTwo:true,
    gloveHarvestDate:[3,'3',3,0],instantCookedTwoDate:[6,1],upgradeTheLand:upgrades};
  await open();
  const dates=page.getByRole('group',{name:'手套使用日期',exact:true});
  const wed=dates.getByLabel('周三',{exact:true});
  await wed.click();
  assert.equal(await wed.isChecked(),true);
  await button('保存规则').click();await page.getByText('规则已保存',{exact:true}).waitFor();
  assert.deepEqual(state.rule.gloveHarvestDate,['3',3,0]);
  for (const [key,label] of [['gloveHarvestDate','手套使用日期'],['instantCookedTwoDate','秒熟日期'],['upgradeTheLand','自动开垦与升级']]){
    const before=structuredClone(state.rule);
    await button('清空'+label).click();
    assert.equal(await button('清空'+label).isDisabled(),true);
    await button('保存规则').click();await page.getByText('规则已保存',{exact:true}).waitFor();
    assert.deepEqual(state.rule,{...before,[key]:[]});
  }
  for(const legacy of [undefined,0,null,'false']) {
    state.rule={...priorRule,priorityPlanting:'jieqi',planting:true,toolId:7,visible:legacy};
    await open();
    assert.equal(await page.getByLabel('显示不重要功能').isChecked(),false);
    for(const label of ['自动种植','不足时用星钻购买','铲除上期节气','当期第一天节气秒熟','每阶段默认']){
      assert.equal(await page.getByLabel(label,{exact:true}).count(),0);
    }
    assert.equal(await page.getByText('重要提示',{exact:true}).count(),0);
    assert.equal(await page.getByLabel('领取节气种子',{exact:true}).count(),1);
    await button('保存规则').click();await page.getByText('规则已保存',{exact:true}).waitFor();
    assert.equal(state.rule.visible,legacy === undefined ? undefined : false);
    await page.getByLabel('显示不重要功能').check();
    assert.equal(await page.getByLabel('自动种植',{exact:true}).isChecked(),true);
    assert.equal(await page.getByLabel('每阶段默认',{exact:true}).inputValue(),'7');
  }
  const reference = process.env.SHARK_627_PLAYER_SAMPLE && await require('../scripts/mount-shark-host-controls.cjs')(browser,`
    let app;
    window.loadRule = stored => {
      app?.unmount();
      const rule = Ft(stored);
      window.referenceRule = rule;
      const toggle = key => M(IG,{key,modelValue:rule[key],'onUpdate:modelValue':v=>{rule[key]=v;}});
      app = IC({setup(){return () => M('div',null,[rule.visible ? toggle('planting') : null,
        toggle('autoBuySeeds'),toggle('operateLand'),toggle('instantCookedTwo'),toggle('visible')]);}});
      app.use(zte).mount('#app');
    };`);
  for (const [visible, checked, showChild, savedVisible, savedPlanting] of [
    [false,false,false,false,'false'], ['false',false,false,false,false],
    ['',true,false,'','false'], ['model-value',true,true,'model-value',false],
    [true,true,true,true,false],
  ]) {
    const rule={visible,planting:'false',priorityPlanting:'back_ids',purchaseJieQi:'true',
      autoBuySeeds:'true',operateLand:1,instantCookedTwo:null,fertilizeMode:'stage',fertilizeInterval:30};
    const expected={...rule,visible:savedVisible,planting:savedPlanting,autoBuySeeds:false,operateLand:false,instantCookedTwo:false};
    if(reference){
      await reference.evaluate(r=>window.loadRule(r),rule);
      assert.deepEqual(await reference.evaluate(()=>({...window.referenceRule})),expected);
      assert.equal(await reference.getByRole('switch').last().isChecked(),checked);
      assert.equal(await reference.getByRole('switch').count(),showChild ? 5 : 4);
    }
    state.rule=rule;
    await open();
    assert.equal(await page.getByLabel('显示不重要功能').isChecked(),checked);
    assert.equal(await page.getByLabel('自动种植',{exact:true}).count(),Number(showChild));
    for (const label of ['缺种时购买（金币或点券）','除草、浇水、除虫','秒熟第二季'])
      assert.equal(await page.getByLabel(label,{exact:true}).isChecked(),false);
    await page.getByLabel('指定种植',{exact:true}).fill('1-6=8');
    await button('保存规则').click();
    await page.getByText('规则已保存',{exact:true}).waitFor();
    assert.deepEqual(state.rule,{...expected,planting_rules:'1-6=8'});
    if (visible === false) {
      if (reference) {
        await reference.getByRole('switch').last().click();
        assert.equal(await reference.evaluate(()=>window.referenceRule.planting),false);
      }
      await page.getByLabel('显示不重要功能').check();
      assert.equal(await page.getByLabel('自动种植',{exact:true}).isChecked(),false);
      await Promise.all([page.waitForResponse(r=>r.request().method()==='PUT'),button('保存规则').click()]);
      assert.deepEqual(state.rule,{...expected,planting_rules:'1-6=8',visible:true,planting:false});
    }
  }
  if(reference) await reference.close();
  state.rule=priorRule;
  state.rule.fertilizeMode='旧模式';
  state.rule.fertilizeInterval='007.5';
  Object.assign(state.rule,{toolId:'2',toolId_0_0:'33',toolId_1_4:999,fertilizeToolId:'30'});
  await open();
  const selectedText=label=>page.getByLabel(label,{exact:true}).locator('option:checked').innerText();
  assert.equal(await selectedText('每阶段默认'),'2');
  assert.equal(await selectedText('1季 1阶段'),'33');
  assert.equal(await selectedText('2季 5阶段'),'999');
  await page.getByLabel('1季 1阶段',{exact:true}).selectOption({label:'飞速有机化肥'});
  assert.equal(await mode.locator('input:checked').count(),0);
  assert.equal(await interval.count(),0);
  await button('保存规则').click();await page.getByText('规则已保存',{exact:true}).waitFor();
  assert.equal(state.rule.fertilizeMode,'旧模式');
  assert.equal(state.rule.fertilizeInterval,'007.5');
  assert.deepEqual([state.rule.toolId,state.rule.toolId_0_0,state.rule.toolId_1_4,state.rule.fertilizeToolId],['2',33,999,'30']);
  await timeMode.check();
  assert.equal(await selectedText('间隔化肥'),'30');
  await page.getByLabel('间隔化肥',{exact:true}).selectOption('');
  assert.equal(await interval.inputValue(),'7.5');
  await button('保存规则').click();await page.getByText('规则已保存',{exact:true}).waitFor();
  assert.equal(state.rule.fertilizeInterval,7.5);
  assert.deepEqual([state.rule.toolId,state.rule.toolId_0_0,state.rule.toolId_1_4,state.rule.fertilizeToolId],['2',33,999,null]);
  state.rule={...state.rule,purchaseJieQi:true,purchaseJieQiLimit:'005.5',delayHarvest:'010.5'};
  await open();
  for (const [label,start,cap] of [['延迟收获（秒）','10.5',9999],['节气累计购买上限','5.5',100]]) {
    const field=page.getByRole('spinbutton',{name:label,exact:true});
    assert.equal(await field.inputValue(),start);
    await field.press('ArrowUp');assert.equal(await field.inputValue(),String(Number(start)+1));
    await field.fill(String(cap+1));await field.press('Tab');assert.equal(await field.inputValue(),String(cap));
    await field.fill('');await field.press('Tab');assert.equal(await field.inputValue(),'');
  }
  await button('保存规则').click();await page.getByText('规则已保存',{exact:true}).waitFor();
  assert.deepEqual([state.rule.delayHarvest,state.rule.purchaseJieQiLimit],[null,null]);
  await page.clock.install({time:new Date('2030-01-01T00:00:00Z')});
  await page.clock.pauseAt(new Date('2030-01-01T00:01:00Z'));
  await open();
  const times=()=>page.locator('tbody tr td:nth-child(4)').allTextContents();
  assert.deepEqual((await times()).map(v=>v.trim()),['发芽 00:00:02','发芽 01:00:05','00:00:00','发芽 00:00:02']);
  await page.clock.fastForward(60000);
  await page.getByText('发芽 01:00:04',{exact:true}).waitFor();
  await summary.evaluate(el=>el.click());
  await page.clock.runFor(2000);
  await summary.evaluate(el=>el.click());
  await page.getByText('发芽 01:00:02',{exact:true}).waitFor();
  assert.deepEqual((await times()).map(v=>v.trim()),['发芽 00:00:00','发芽 01:00:02','00:00:00','发芽 00:00:00']);
  // Run panel.vue's refresh and timer on the same paused browser clock as the local panel.
  const panelSource=readFileSync(new URL('../../../_shark/农场土地种植[戒]@1.6.3/panel.vue',import.meta.url),'utf8');
  const timerSource=panelSource.slice(panelSource.indexOf('const formatTime'),panelSource.indexOf('function tableRowClassName'));
  await page.evaluate(({timerSource,seconds})=>{
    const data={value:null},loading={value:false};
    const shark={invoke:async()=>({planting:{tableData:[{time:seconds}]}})};
    window.originalRefresh=new Function('data','loading','shark',timerSource+'\nreturn refreshPanel;')(data,loading,shark);
    window.originalTime=()=>data.value.planting.tableData[0].time;
    return window.originalRefresh();
  },{timerSource,seconds:rows[1].seconds});
  await page.clock.runFor(650);
  await page.evaluate(()=>window.originalRefresh());
  await button('刷新土地').evaluate(el=>el.click());
  await page.getByText('发芽 01:00:05',{exact:true}).waitFor();
  for(const [millis,expected] of [[350,'01:00:05'],[649,'01:00:05'],[1,'01:00:04'],[1000,'01:00:03']]){
    await page.clock.runFor(millis);
    assert.equal(await page.evaluate(()=>window.originalTime()),expected);
    assert.equal((await times())[1].trim(),'发芽 '+expected);
  }
  assert.deepEqual(errors,[]);console.log('土地面板离线回放通过：配置回读、查询、倒计时、取消、六种操作与历史版本。');
} finally { await browser.close(); }
