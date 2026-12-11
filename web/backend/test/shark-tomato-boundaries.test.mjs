import assert from 'node:assert/strict';
import test from 'node:test';
import { readFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { runInNewContext } from 'node:vm';
import JSON5 from 'json5';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { activeActivityModules, makeActivityRows, queryActivityRows } from '../src/shark/activityConfig.ts';
import { resolveStoredSharkRule } from '../src/shark/engine.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { TOMATO_PLUGIN, tomatoRoster } from '../src/shark/tomatoRoster.ts';
import { SharkActivitySchedule } from '../src/shark/activitySchedule.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { cachedTomatoConverterNames } from '../src/shark/activityHost.ts';

const plugin = sharkPluginById(TOMATO_PLUGIN);
const file = path => readFileSync(new URL('../../../' + path, import.meta.url));
const raw = name => file('_shark/' + TOMATO_PLUGIN + '/' + name);
const sha = bytes => createHash('sha256').update(bytes).digest('hex');
const now = Date.parse('2030-01-03T20:00:00+08:00') / 1000;
test('原包身份、清单默认值和旧账号规则', () => {
  assert.equal(sha(file('shark-plugins/' + TOMATO_PLUGIN + '.spz')), '44b5a8b6d12ed29b68527a728a0a5c08322054c5d7c853a6e8cce9a04858f82a');
  const defaults = JSON5.parse(raw('shark.json5').toString())['default-rule'];
  assert.deepEqual(plugin.defaultRule, defaults);
  assert.equal(Object.keys(defaults).length,176);
  const groups = JSON5.parse(raw('rule.vue').toString().match(/const ACTIVITY_MODULES = (\[[\s\S]*?\n\]);/)[1]);
  assert.equal(groups.length + 3, tomatoRoster.length);
  assert.deepEqual(new Set([...groups.flatMap(g => g.keys),'enable','enable_activity','fsrm','sjms','yylm']),new Set(Object.keys(defaults)));
  const legacy = resolveStoredSharkRule(plugin, {enabled:true,rule:{fsrm:{auto_search:true}, sjms:{cook_area:'1,2'},app_farm_partConversion:[]}});
  assert.deepEqual(legacy.fsrm, {...defaults.fsrm, auto_search:true});
  assert.deepEqual(legacy.sjms.cook_area,[]); assert.deepEqual(legacy.app_farm_partConversion,[]);
  assert.equal(legacy.enable_activity,true); assert.equal(resolveStoredSharkRule(plugin).enable_activity,false);
});
test('配置查询、来源、排序和首末秒与原包 handler 对照',async () => {
  const config=readFunctions(raw('src/activityConfig.jsc')).rows.map(r=>r.source);
  const handler=readFunctions(raw('src/handle.jsc')).rows.find(r=>r.source.includes('rows.slice(start, start + pageSize)')).source;
  const period={start_time:'2030-1-3 20:00:00',expire_time:'2030-1-3 20:00:00'};
  const farm=[{name:'10',activitymodule:'A', ...period,activityType:['LAND','MINE'],configHidden:42, extra:'检索词'},
    {name:'2',activitymodule:'B', ...period},{name:'100',activitymodule:'C',start_time:'2030-01-04'}];
  const ranch=[{name:'测试',activity_module:'R',...period}];
  const rows=makeActivityRows(farm,ranch);
  assert.deepEqual([...activeActivityModules(rows,now)],['A','B','R']);
  assert.ok(!('configHidden' in rows[0]));
  for(const second of [now-1,now,now+1]) for(const options of [{},{onlyActive:true},{search:'检索词'},{source:'ranch'},{sortField:'name'},{page:2,pageSize:2},{pageSize:600,sortAsc:false}]) {
    const ymd=new Date((second+28800)*1000);
    const original=await runInNewContext(config.filter(s=>/^function (timeToNum|nowNum)\(/.test(s)).join('\n')+'\n('+handler+')(opts)',{
      opts:options,listActivityConfigRows:()=>rows,time:{getYear:()=>2030,getMonth:()=>1,getDayOfMonth:()=>3,getHours:()=>ymd.getUTCHours(),getMinutes:()=>ymd.getUTCMinutes(),getSeconds:()=>ymd.getUTCSeconds()}});
    assert.deepEqual(queryActivityRows(rows,options,second),JSON.parse(JSON.stringify(original)));
  }
});
test('原包配置行生成、全字段搜索、排序及分页在相同输入上逐行一致',async () => {
  const config = readFunctions(raw('src/activityConfig.jsc'));
  const fn = name => config.rows.find(row => row.name === name).source;
  const root = Buffer.from(config.rows.find(row => row.moduleRoot).code);
  const drops = ['TASK_ARR_', 'TARGET_ARR_', 'TIME_GAP', 'TIME_ARR', 'config'];
  const constants = drops.map(key => {
    const atom = config.atoms.indexOf(key);
    assert.ok(atom >= 0);
    const op = Buffer.alloc(5);
    op[0] = 4;
    op.writeUInt32LE(224 + atom,1);
    return op;
  });
  assert.ok(root.includes(Buffer.concat([...constants,Buffer.from([0x26,5,0])])));
  const farm = JSON.parse(file('xml/UCConfig.json')).ActivityConfig.ActivityList;
  const ranch = [{activityname:23, activity_module:503, activity_type:['甲','乙'], extra:{name:'独立样本'}},
    {abname:'9',module_abname:'503',activity_type:"['牧场']",configHidden:'独立样本'},
    ...['Infinity','-Infinity','10','00','2'].map(name => ({name}))];
  const reference = await runInNewContext(['unwrapList','fmtType','slim','listActivityConfigRows'].map(fn).join('\n')+
    '\nlistActivityConfigRows(false)',{DROP:drops,rowsCache:null,
      utils:{getJsonConfigElement:key => key === 'UnityCommonConfig' ? farm : ranch}});
  const local = makeActivityRows(farm,ranch);
  assert.deepEqual(local,JSON.parse(JSON.stringify(reference)));
  const handler = readFunctions(raw('src/handle.jsc')).rows.find(row => row.source.includes('rows.slice(start, start + pageSize)')).source;
  for (const opts of [{page:'1.5',pageSize:11},{page:'2x'},{page:'1e1',pageSize:10},
    {search:'独立样本'},{source:'ranch',sortField:'name',sortAsc:false}]) {
    const result = await runInNewContext(fn('timeToNum')+'\n('+handler+')(opts)',{opts,listActivityConfigRows:()=>reference});
    assert.deepEqual(queryActivityRows(local,opts,now),JSON.parse(JSON.stringify(result)));
  }
});
test('新场次、关版块、跨日与暂停中的规则替换',async () => {
  const schedule=new SharkActivitySchedule('tomato');
  let stamp=now, calls=0;
  const run=enable=>schedule.run({enable_activity:enable,farm_month_signin:true},()=>stamp,async()=>({actions:++calls,status:'error'}));
  const current=schedule.currentRules();schedule.invalidateRules();assert.equal(current(),false);
  await run(true);
  assert.equal(schedule.tomatoPanel(new Set()).running,true);
  stamp+=3599; await run(false); assert.equal(calls,1);
  stamp++; await run(false); assert.equal(calls,2);
  assert.equal(schedule.tomatoPanel(new Set()).running,false);
  await run(false); assert.equal(calls,2);
  stamp=Date.parse('2030-01-04T00:00:00+08:00')/1000;await run(true);
  // runActivityAuto's date check is separate from a host reload. The pending
  // retry belongs to the original slot; completing it does not start a new slot.
  assert.equal(calls,2);assert.equal(schedule.tomatoPanel(new Set()).lastTs,now);
  assert.equal(schedule.tomatoPanel(new Set()).activities.length,110);
});
test('免费礼包须有明确价格，已确认的任务仍然执行',async t=>{
  t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
  for (const price of [0,30,undefined]) {
    const calls=[];
    const key='activityxingkongqiyuan';
    const row={moduleABName:key,chaozhilibao:[{id:1,buyneed:price}],huoyuetask1:[],huoyuetask2:[],huoyuetask3:[],huoyuetask4:[],huoyuetask5:[]};
    const ctx={farmNowSeconds:()=>now,magicPoolRewards:{activityWindows:{[key]:{start:now-1,end:now+1}},activityData:{farm:[row]}},
      cgi:{callShark(channel,path,fields,attempts){calls.push([fields.act,attempts]);return {data:{ecode:0,b1:0}};}}};
    const result=await runSharkActivity(ctx,'AppFarm30XingKongQiYuan',{app_farm_xingkongqiyuan:true},plugin.id);
    assert.deepEqual(calls,price===0?[['xkqy_index',4],['xkqy_buy',1]]:[['xkqy_index',4]]);
    assert.equal(result.actions,Number(price===0));
  }
});
test('工具兑换回包未推进时退出，不重复消耗后续批次',async t=>{
  t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
  t.mock.timers.enable({apis:['Date'], now:new Date(2030, 0, 3, 20)});
  const key='ActivityPartConversionEntranceController';
  const calls=[];
  const ctx={qq:'10001',uId:'20001',farmNowSeconds:()=>now,magicPoolRewards:{activityWindows:{[key]:{start:now-1,end:now+60}},
    activityData:{farm:[{entranceController:key,left_item:[{tips:'小生命瓶'}],right_item:[{tips:'果实',jifen:5,limit:1}]}]}},
    cgi:{callShark(channel,path,fields){calls.push(fields.act);return {data:{ecode:0,score:5,ex1:0}};}}};
  await assert.rejects(runSharkActivity(ctx,'FarmPartConversion',{app_farm_partConversion:true,app_farm_partConversion_exTime:'20:00'},plugin.id),/未推进/);
  assert.deepEqual(calls,['ckdhb_exindex','ckdhb_ex']);
  assert.deepEqual(cachedTomatoConverterNames(ctx.cgi,ctx.qq,ctx.uId),[{tools:['小生命瓶'],prizes:['果实']}]);
  assert.deepEqual(cachedTomatoConverterNames(ctx.cgi,ctx.qq,'20002'),[]);
  assert.deepEqual(cachedTomatoConverterNames({},ctx.qq,ctx.uId),[]);
  const tenYears = Date.parse('2040-01-03T20:00:00+08:00') / 1000;
  assert.equal(cachedTomatoConverterNames(ctx.cgi,ctx.qq,ctx.uId,tenYears-1).length,1);
  assert.deepEqual(cachedTomatoConverterNames(ctx.cgi,ctx.qq,ctx.uId,tenYears),[]);
});
for(const [label, mode] of [['已领取','claimed'],['未领','available'],['过期','closed'],['掉线','auth'],['冷却','cooldown']]) {
  test('礼包特卖支付边界 '+label,async t=>{
    t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
    const calls=[];
    const result=await runSharkActivity({farmNowSeconds:()=>now,magicPoolRewards:{activityWindows:{activityminelbtm:{start:now,end:mode==='closed'?now-1:now}}},
      cgi:{callShark(domain,path,fields,attempts){calls.push([domain,path,fields,attempts]);return {data:{ecode:0,num:mode==='claimed'?1:0},authExpired:mode==='auth',freqCooldownUntil:mode==='cooldown'?now:0};}}},
      'AppFarm30LiBaoTeMai',{app_farm_libaotemai:true},plugin.id);
    assert.deepEqual(calls,mode==='closed'?[]:[['nc','act_ios_50',{act:'index',platform:14,version:'',appid:'353'},4]]);
    assert.equal(result.actions,0);assert.equal(Boolean(result.authExpired),mode==='auth');assert.equal(Boolean(result.cooldown),mode==='cooldown');
  });
}
