import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { tomatoRoster, TOMATO_PLUGIN } from '../src/shark/tomatoRoster.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import * as sharedPrograms from '../src/shark/activityPrograms.js';

const plugin = sharkPluginById(TOMATO_PLUGIN);
const now = Date.parse('2030-01-07T21:00:00+08:00') / 1000; // Monday
const period = { start: now - 1, end: now + 1 };
const directory = new URL('../../../_shark/' + TOMATO_PLUGIN + '/src/activities/', import.meta.url);
function functionsOf(name) {
  const { rows } = readFunctions(readFileSync(new URL(name + '.jsc', directory)));
  const bodies = [...new Set(rows.map(r => r.source).filter(s => /^(async )?function /.test(s)))];
  return bodies.filter(f => !bodies.some(other => other !== f && other.includes(f))).join('\n');
}
const runtime = functionsOf('_runtime');
const windows = new Proxy({}, {get: () => period});
const catalog = new Proxy({ activityData: {farm:[{entranceController:'ActivityYuYueLongMenEntranceController'}],ranch:[]}, activityWindows: windows, mobileGiftWindows: windows, compensationGifts: windows },
  {get: (target, key) => target[key] ?? period});
const rules = { ...Object.fromEntries(Object.keys(plugin.defaultRule).map(k => [k,true])),
  kaikaile_method: '1,1', kaikaile_open_count: 1 };
const writeOnly = new Set(['Farm30YellowGift','PastureQuanEFanLi']);
const dedicated = tomatoRoster.filter(r => !Object.hasOwn(sharedPrograms,r.module) && r.module !== 'Farm30ZhouKouLing');
assert.equal(dedicated.length,61);

for (const key of ['fsrm','yylm']) for (const clock of ['09:59:59','10:00:00']) {
  test(key+' 活动开放且无人邀请 '+clock, async t => {
    t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
    const row = tomatoRoster.find(r=>r.key===key);
    const stamp = Date.parse('2030-01-07T'+clock+'+08:00') / 1000;
    const info = {entranceController:row.id};
    const options = {[key]:{...plugin.defaultRule[key],enable:true}};
    const original = [], local = [];
    function send(trace,act) {
      trace.push(act);
      return {ecode:0,response:[],inviteList:[],req_times:0,phy:0};
    }
    const expected = await runInNewContext(functionsOf(row.module)+'\nactivityLogic()',{
      activityId:row.id,activityName:row.name,activityType:row.type, player:{rule:options},
      time:{getHours:()=>Number(clock.slice(0,2))},parseQQListStr:()=>[],logger:{log(){}},cache:new Map(),
      utils:{isActivityInPogress:()=>true,getFarmActivityInfo:()=>info},ErrCode:{SUCCESSED:'online'},
      delayRequest:({data})=>send(original,data.act),
    });
    const result = await runSharkActivity({qq:t.name,uId:'1',farmNowSeconds:()=>stamp,
      magicPoolRewards:{activityWindows:{[row.id]:{start:stamp-3600,end:stamp+3600}},activityData:{farm:[info]}},
      cgi:{callShark:(_channel,_path,fields)=>({data:send(local,fields.act)})}},row.module,options,plugin.id);
    assert.equal(expected,'online');
    assert.equal(result.status,expected);
    assert.equal(result.actions,0);
    assert.deepEqual(local,original);
    assert.deepEqual(original,key==='fsrm'?['2211001','actindex']:clock==='10:00:00'?['2231001','2231011','2231010']:[]);
  });
}

// Run to completion after a business rejection, including any subsequent calls.
for (const row of dedicated) {
  test(row.module + ' 普通拒绝后的请求与活动结果', async t => {
    t.mock.method(globalThis,'setTimeout',cb => queueMicrotask(cb));
    const original = [], local = [];
    const client = { platform:13, version:'03.0+ replay' };
    const refuse = (trace, url, fields) => {
      assert.ok(trace.length < 20, row.module + ' 意外重复请求');
      trace.push([url, Object.fromEntries(Object.entries(fields ?? {}).map(([k,v]) => [k,String(v)]))]);
      return {ecode:-33, direction:'离线业务拒绝'};
    };
    const bindings = { player:{rule:rules,...client,farm_vip_expired:now+1}, timestamp:()=>now,
      activityName:row.name, activityType:row.type, activityId:row.id, cache:new Map(),
      time:{getDayOfWeek:()=>1,getHours:()=>21,isToday:()=>false}, delay(){}, logger:{log(){},warn(){},info(){},error(){}},
      utils:{isActivityInPogress:()=>true,getActivityInfo:()=>period,getFarmActivityInfo:()=>period},
      ErrCode:{SUCCESSED:'online',FAILED:'error',NOT_ENABLE:'disabled',NOT_POGRESS:'inactive'},
      request:opts=>refuse(original,opts.url,opts.data) };
    const expected = await runInNewContext(runtime+'\n'+functionsOf(row.module)+'\nactivityLogic()',bindings);
    const actual = await runSharkActivity({qq:t.name,uId:'1',farm:{},readActivityPlayerClient:()=>client,
      farmVipExpiresAt:()=>now+1,farmNowSeconds:()=>now,magicPoolRewards:catalog,
      cgi:{callShark:(channel,path,fields)=>({data:refuse(local,'{!'+channel+'}'+path,fields)})}},row.module,rules,plugin.id);
    assert.deepEqual(local,original);
    assert.equal(actual.actions,0);
    assert.equal(actual.status,expected);
  });
}

// Week-command uses its own HTTP reader. All other non-generated modules have a
// game request we can intercept before any inventory, account or gift is changed.
for (const row of dedicated) {
  test(row.module + ' 首请求与番茄原包声明', async t => {
    t.mock.method(globalThis,'setTimeout',cb => queueMicrotask(cb));
    const end = new Error('end of trace');
    let original, local;
    const request = opts => { original = opts; throw end; };
    const client = { platform: 13, version: '03.0+ replay' };
    const bindings = { player:{rule:rules,...client,farm_vip_expired:now+1}, timestamp:() => now,
      activityName:row.name, activityType:row.type, activityId:row.id, cache:new Map(),
      time:{getDayOfWeek:() => 1,getHours:() => 21,isToday:() => false}, delay(){}, logger:{log(){},warn(){},info(){}},
      utils:{isActivityInPogress:() => true, getActivityInfo:() => period, getFarmActivityInfo:() => period}, request };
    await assert.rejects(runInNewContext(runtime+'\n'+functionsOf(row.module)+'\nactivityLogic()',bindings),e => e===end);
    const ctx={qq:t.name, uId:'1', farm:{}, readActivityPlayerClient:()=>client,
      farmVipExpiresAt:()=>now+1, farmNowSeconds:()=>now, magicPoolRewards:catalog,
      cgi:{callShark(channel,path,fields,limit=1){local={url:'{!'+channel+'}'+path,fields,limit};throw end;}}};
    await assert.rejects(runSharkActivity(ctx,row.module,rules,plugin.id),e => e===end);
    assert.equal(local.url, original.url);
    assert.equal(String(local.fields.act),String(original.data?.act));
    for (const key of ['platform', 'version']) {
      assert.equal(Object.hasOwn(local.fields, key), Object.hasOwn(original.data ?? {}, key), key);
      assert.equal(local.fields[key], original.data?.[key], key);
    }
    assert.equal(original.retryCount,writeOnly.has(row.module)?undefined:3);
    assert.equal(local.limit,writeOnly.has(row.module)?1:4);
  });
}

function transport(t, id, rules, replies) {
  t.mock.method(globalThis,'setTimeout',cb => queueMicrotask(cb));
  const sent = [];
  let unexpected;
  const cgi = new CgiClient({ qq:t.name, uId:'123', gtk:()=>0, now:()=>now*1000,
    async fetch(url, init) {
      const data = new URLSearchParams(init.body);
      const key = new URL(url).pathname.split('/').at(-1) + '/' + (data.get('act') ?? '');
      const reply = replies[sent.length];
      sent.push(key);
      if (!reply || key !== reply[0]) { unexpected=key; return Response.json({ecode:-9}); }
      return Response.json(reply[1]);
    } });
  return runSharkActivity({qq:t.name,uId:'123',cgi,farm:{},farmNowSeconds:()=>now,magicPoolRewards:catalog},id,rules,plugin.id)
    .then(result => {assert.equal(unexpected,undefined);assert.deepEqual(sent,replies.map(([key])=>key));return result;});
}

const timeout = {ecode:-10000};
for (const [label, prefix, final] of [
  ['首发成功',0,{ecode:0,num:1}],['一次超时',1,{ecode:0,num:1}],['第四次成功',3,{ecode:0,num:1}],
  ['耗尽',3,timeout],['业务拒绝',0,{ecode:-10}],
]) test('共用适配器 '+label,async t=>{
  const replies = [...Array(prefix).fill(timeout),final].map(body=>['act_ios_50/index',body]);
  const result=await transport(t,'AppFarm30LiBaoTeMai',{app_farm_libaotemai:true},replies);
  assert.equal(result.status, final.ecode===0?'online':'error');
  assert.equal(result.actions,0);
});

test('专用感恩回馈主页第四次成功，声明三次的领奖只发一次',async t=>{
  const home='query/2292001';
  const result=await transport(t,'FarmBackGift',{},[[home,timeout],[home,timeout],[home,timeout],
    [home,{ecode:0,rewardst:0}],['exchange/2292002',timeout]]);
  assert.equal(result.status,'error');assert.equal(result.actions,0);
});

test('鱼跃龙门 exchange 查询允许第四次成功，跳跃不重发',async t=>{
  const read='exchange/2231011';
  const result=await transport(t,'ActivityYuYueLongMen',{yylm:{enable:true,auto_jump:true}},[
    ['query/2231001',{ecode:0,phy:1}],[read,timeout],[read,timeout],[read,timeout],[read,{ecode:0}],
    ['exchange/2231010',{ecode:0}],['exchange/2231002',timeout]]);
  assert.equal(result.status,'error');assert.equal(result.actions,0);
});

test('宝石余额、抽奖主页分别允许四次，抽奖业务拒绝只提交一次',async t=>{
  const balance='cgi_ios_mine/index', home='act_ios_bs/index';
  const result=await transport(t,'MineBaoShiChouJiang',{kaikaile_enable:true,kaikaile_method:'1,1',kaikaile_open_count:1},[
    ...Array(3).fill([balance,timeout]),[balance,{ecode:0,baoshi:8000}],
    ...Array(3).fill([home,timeout]),[home,{ecode:0,draw:0,s:0}],['act_ios_bs/rand',{ecode:-33,direction:'拒绝'}]]);
  assert.equal(result.status,'error');assert.equal(result.actions,0);
});

test('冰雪好运礼同一主页的第二处查询省略重试，超时只发一次',async t=>{
  const home='query/2080001';
  const result=await transport(t,'PastureChristmasLuckGift',{pasture_christmas_luck_gift:true},[
    [home,timeout],[home,{ecode:0,vt1022:1,l_fail:1,l_times:0}],
    ['exchange/2080002',{ecode:0}],[home,timeout],['exchange/2080002',{ecode:-33}]]);
  assert.equal(result.actions,1);
});

test('鱼跃龙门周助力及排行查询可重发，排行领奖单次', async t => {
  const weekly = 'exchange/2231010', rank = 'exchange/2231004';
  const result = await transport(t, 'ActivityYuYueLongMen', { yylm: { enable:true, auto_get_rank_gift:true } }, [
    ['query/2231001',{ecode:0}], ['exchange/2231011',{ecode:0,inviteList:[]}],
    ...Array(3).fill([weekly,timeout]), [weekly,{ecode:0}],
    ...Array(3).fill([rank,timeout]), [rank,{ecode:0,getRankGiftFlag:0}], ['exchange/2231008',timeout],
  ]);
  assert.equal(result.status,'error'); assert.equal(result.actions,0);
});
test('两版包装函数将 retryCount 原样交给 shark.request', async () => {
  const paths = [new URL('_runtime.jsc',directory),
    new URL('../../../_shark/活动[戒]@2.7.1/src/utils.jsc',import.meta.url)];
  for (const path of paths) {
    const module = readFunctions(readFileSync(path));
    assert.ok(module.imports.some(i => i.name === 'request' && i.dependency === 'shark'));
    const body = module.rows.find(r => r.name === 'delayRequest').source;
    for (const extra of [{}, {retryCount:3}]) {
      const options = {url:'{!nc}query',data:{act:'2231001'},...extra};
      const trace = [];
      const response = await runInNewContext('('+body+')(options)', {
        options, delay: seconds => trace.push(seconds), request: input => {
          assert.strictEqual(input,options);
          trace.push(Object.hasOwn(input,'retryCount') ? input.retryCount : '省略');
          return {ecode:0};
        },
      });
      assert.equal(response.ecode,0);
      assert.deepEqual(trace,[2,extra.retryCount ?? '省略']);
    }
  }
});
