import assert from 'node:assert/strict';
import test from 'node:test';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { executeNativeModuleAction, fetchNativeModuleSnapshot } from '../src/workers/nativeSubsystems.ts';
import { reloadGuardWhenIdle } from '../src/workers/modules/guardEquip.ts';
import { readFunctions } from './shark-bytecode-functions.mjs';

const frontend = fileURLToPath(new URL('../../frontend/', import.meta.url));
const requireFront = createRequire(new URL('../../frontend/package.json', import.meta.url));
const { build } = requireFront('esbuild');
const { chromium } = requireFront(process.env.GUARD_PLAYWRIGHT || 'playwright-core');

test('守卫装备实际面板离线点击与持久化回读', async t => {
  const { outputFiles } = await build({
    stdin: { contents: "import { createRoot } from 'react-dom/client'; import { GuardEquipPanel } from './src/components/GuardEquipPanel'; createRoot(document.body.appendChild(document.createElement('main'))).render(<GuardEquipPanel id={1}/>);", loader:'tsx', resolveDir:frontend },
    absWorkingDir:frontend, bundle:true, write:false, jsx:'automatic', define:{ 'process.env.NODE_ENV':'"production"' },
  });
  const browser = await chromium.launch({ executablePath:process.env.GUARD_BROWSER, headless:true });
  t.after(() => browser.close());
  const page = await browser.newPage();
  page.setDefaultTimeout(4000);
  const errors = [];
  page.on('pageerror', e => errors.push(String(e)));
  const equip = [[11,2,'01',3,1,1],[12,2,2,1,5,2],[13,2,1,2,2,8],[14,0,2,2,3,3],[15,3,2,1,1,1]]
    .map(([equipIndex,heroIndex,equipType,quality,equipStarLevel,equipLevel]) => ({equipIndex,heroIndex,equipType,quality,equipStarLevel,equipLevel,equipMaxStarLevel:5,gem:[1,0,2],name:'装备'+equipIndex}));
  const cgi = [], actions = [], rules = [], unexpected = [], logs = [];
  const heroes = [{heroIndex:2,nickName:'Alpha'},{heroIndex:3,nickName:'Beta'},{heroIndex:4,nickName:'Gamma'}];
  const ctx = { qq:'fixture',uId:'fixture',farm:{mpGuardEquipExcludeQualities:['精良']},log(_channel,msg){logs.push(msg);},noteAction(){},onAuthExpired(){},cgi:{callShark(_ch,path,p){
    cgi.push(p.act);
    if (p.act === '2010058') return {data:{code:1,hero:heroes}};
    if (p.act === '2010039') return {data:{code:1,equip:structuredClone(equip)}};
    assert.equal(path,'magicexchange');assert.equal(p.act,'2010040');
    equip.find(e=>e.equipIndex===p.equipindex).heroIndex=p.op===1?0:p.heroindex;
    return {data:{code:1}};
  }}};
  const plugin = '守卫装备管理_佚名_1_0_0';
  reloadGuardWhenIdle(ctx.cgi, () => {});
  const legacy = ' 1，2  1,8 ';
  let saved = {enabled:false,rule:{excludeQualities:legacy}};
  const source = readFileSync(new URL('../../../_shark/守卫装备管理[佚名]@1.0.0/rule.vue', import.meta.url), 'utf8');
  let delayedRead;
  const originalRule = { excludeQualities: legacy };
  const binding = runInNewContext(source.slice(source.indexOf('const ruleQualities'), source.indexOf('const QUALITY_OPTIONS')) + '\nruleQualities',
    { shark: { rule: originalRule }, computed: spec => spec });
  await page.route('**/*',async route => {
    const req=route.request(), path=new URL(req.url()).pathname;
    if(path==='/') return route.fulfill({contentType:'text/html',body:'<!doctype html><meta charset="utf-8"><script defer src="/panel.js"></script>'});
    if(path==='/panel.js') return route.fulfill({contentType:'application/javascript',body:outputFiles[0].text});
    const snapshot = () => fetchNativeModuleSnapshot('mp_equip',ctx);
    let body;
    if(path==='/api/accounts/1/native/mp_equip') {
      body=await snapshot();
      if (delayedRead) {
        const wait = delayedRead;
        delayedRead = undefined;
        await wait;
      }
    }
    else if(path.endsWith('/mp_equip/action')) {
      const {action,payload,refreshSeparately}=req.postDataJSON();actions.push(action);
      assert.equal(refreshSeparately,true);
      const result=await executeNativeModuleAction('mp_equip',action,ctx,payload);
      body={result,snapshot:null,status:{}};
    } else if(path==='/api/accounts/1/shark') body={config:{[plugin]:saved}};
    else if(req.method()==='PUT' && decodeURIComponent(path).endsWith('/shark/'+plugin)) {
      saved=req.postDataJSON();rules.push(saved);body={state:saved};
    } else {unexpected.push(path);return route.abort();}
    return route.fulfill({json:body});
  });
  await page.goto('http://guard.fixture/');
  const button = name => page.getByRole('button',{name,exact:true});
  await button('同步数据').waitFor();
  const removeAll = page.getByRole('button',{name:/^一键卸下所有装备\(/});
  assert.equal(await removeAll.isDisabled(),true);
  assert.deepEqual(cgi,[]);
  await button('同步数据').click();
  await page.getByText('#2 Alpha').waitFor();
  const functions = readFunctions(readFileSync(new URL('../../../_shark/守卫装备管理[佚名]@1.0.0/main.jsc',import.meta.url))).rows;
  const report = ['heroName','getWornGroups','fmtEquip','logWornReport'].map(name=>functions.find(fn=>fn.name===name).source).join('\n');
  const expectedReport = [];
  runInNewContext(report+'\nlogWornReport()',{
    Model:{equipList:equip,heroList:heroes,heroMap:Object.fromEntries(heroes.map(hero=>[hero.heroIndex,hero])),log:line=>expectedReport.push(line)},
    SLOT_NAMES:{1:'武器',2:'护甲',3:'戒指',4:'饰品'}, QUALITY_NAMES:{1:'普通',2:'精良',3:'史诗'},
  });
  assert.deepEqual(logs.slice(logs.indexOf('='.repeat(90)),logs.indexOf('='.repeat(90))+expectedReport.length),expectedReport);
  const group = page.locator('section').filter({has:page.getByText('#2 Alpha',{exact:true})}).last();
  const order = () => group.locator('tbody tr td:first-child').allTextContents();
  assert.deepEqual(await order(),['11','13','12']);
  await group.getByText('部位01',{exact:true}).waitFor();
  await page.getByLabel('部位',{exact:true}).selectOption('1');
  assert.deepEqual(await order(),['13']);
  await page.getByLabel('部位',{exact:true}).selectOption('0');
  await page.getByLabel('穿戴装备排序').selectOption('star');
  assert.deepEqual(await order(),['12','13','11']);
  await page.getByLabel('穿戴装备排序').selectOption('lv');
  assert.deepEqual(await order(),['13','12','11']);
  await page.getByLabel('搜索守卫').fill(' ALP ');
  assert.equal(await page.getByText('#3 Beta').count(),0);
  await page.getByLabel('部位',{exact:true}).selectOption('2');
  await page.getByLabel('品质',{exact:true}).selectOption('2');
  await group.getByText('该守卫无符合条件的装备').waitFor();
  assert.equal(await button('穿戴').count(),1);
  await page.getByLabel('搜索守卫').fill('3');
  await page.getByText('#3 Beta').waitFor();
  await page.getByLabel('部位',{exact:true}).selectOption('0');
  await page.getByLabel('品质',{exact:true}).selectOption('0');
  await page.getByLabel('搜索守卫').fill('');
  page.once('dialog',d=>d.dismiss()); await button('卸下').first().click();
  assert.deepEqual(actions,['guard_equip']);
  const wearDialog = page.getByRole('dialog',{name:'穿戴装备'});
  const target = wearDialog.getByLabel('守卫编号');
  const confirmWear = wearDialog.getByRole('button',{name:'穿戴',exact:true});
  await button('穿戴').click();
  await target.fill('x');
  await confirmWear.click();
  await wearDialog.getByText('请输入数字编号').waitFor();
  assert.equal(await target.inputValue(),'x');
  await target.press('Escape');
  await wearDialog.waitFor({state:'detached'});
  assert.deepEqual(actions,['guard_equip']);
  await button('穿戴').click();
  await target.fill('3');
  let releaseRead;
  delayedRead=new Promise(resolve=>{releaseRead=resolve;});
  const readStarted = page.waitForRequest(req=>new URL(req.url()).pathname==='/api/accounts/1/native/mp_equip');
  await confirmWear.click();
  await readStarted;
  await page.getByRole('status').filter({hasText:'已穿戴'}).waitFor();
  assert.equal(await button('穿戴').count(),1);
  releaseRead();
  await button('穿戴').waitFor({state:'detached'});
  page.once('dialog',d=>d.accept()); await button('卸下').first().click();
  await page.getByRole('status').filter({hasText:'已卸下'}).waitFor();
  page.once('dialog',d=>d.accept()); await group.getByRole('button',{name:'一键卸下',exact:true}).click();
  await page.getByText('#2 Alpha').waitFor({state:'detached',timeout:12000});
  page.once('dialog',d=>d.accept()); await removeAll.click();
  await page.getByText('#3 Beta').waitFor({state:'detached',timeout:12000});
  assert.deepEqual(actions,['guard_equip','guard_equip_one','guard_unequip_one','guard_unequip_hero','guard_unequip_all']);
  await page.getByText('守卫装备规则',{exact:true}).click();
  await page.getByLabel('启用守卫装备插件').check();
  async function compareSave() {
    const reply = page.waitForResponse(r => r.request().method() === 'PUT');
    await button('保存规则').click();
    await reply;
    assert.deepEqual(rules.at(-1), {enabled:true,rule:structuredClone(originalRule)});
  }
  assert.deepEqual(Array.from(binding.get()),[1,2,1]);
  await compareSave();
  await page.getByLabel('普通',{exact:true}).click();
  const selected = Array.from(binding.get());
  selected.splice(selected.indexOf(1),1);
  binding.set(selected);
  await compareSave();
  assert.equal(await page.getByLabel('普通',{exact:true}).isChecked(),true);
  await page.getByLabel('史诗',{exact:true}).check();
  binding.set([...binding.get(),3]);
  await compareSave();
  await page.reload();await page.getByText('守卫装备规则',{exact:true}).click();
  await page.waitForFunction(()=>document.querySelector('fieldset:enabled'));
  assert.equal(await page.getByLabel('史诗',{exact:true}).isChecked(),true);
  await page.getByText('更新日志 · 1.0.0').click();
  await page.getByText('初版发布：守卫装备管理',{exact:true}).waitFor();
  // The packaged prompt accepts zero. An unowned item already has owner zero,
  // so the callback returns early with operating status and performs no exchange.
  const before = cgi.length;
  await button('穿戴').first().click();
  await target.fill('0');
  await confirmWear.click();
  await page.getByRole('status').filter({hasText:'已在此守卫身上'}).waitFor();
  assert.deepEqual(cgi.slice(before),['2010058','2010039']);
  await page.waitForFunction(()=>Array.from(document.querySelectorAll('button')).find(b=>b.textContent==='同步数据')?.disabled);
  assert.equal(await button('同步数据').isDisabled(),true);
  assert.equal(await button('穿戴').first().isDisabled(),true);
  assert.deepEqual(errors,[]);assert.deepEqual(unexpected,[]);
});
