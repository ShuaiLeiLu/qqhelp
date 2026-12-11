import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { test } from 'node:test';
import { runInNewContext } from 'node:vm';
import JSON5 from 'json5';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { createFarmPlugin } from '../src/shark/farmPlugin/runtime.ts';
import { resolveStoredSharkRule, runSharkPlugin } from '../src/shark/engine.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';

const dir='农•功能[番茄]@0.0.1';
const original=new URL('../../../_shark/'+dir+'/',import.meta.url);
const defaults=JSON5.parse(readFileSync(new URL('shark.json5',original),'utf8'))['default-rule'];
const base=Date.parse('2026-12-09T03:00:00+08:00')/1000;
function fixture(handler=()=>({ecode:0}), persisted={}, host={}) {
  const calls=[], waits=[], errors=[], expired=[];
  let now=base,active=true;
  const runtime=createFarmPlugin({
    cgi:{async callShark(channel,path,data){const call={channel,path,data:structuredClone(data)};calls.push(call);
      const result=await handler(call);return result?.reply ?? {ok:true,message:'ok',data:structuredClone(result)};}},
    now:()=>now,identity:()=>({qq:'22',uid:'11',vipLevel:0}), readCache:()=>persisted,
    saveCache(value){
      for(const key of Object.keys(persisted)) delete persisted[key];
      Object.assign(persisted,structuredClone(value));
    }, delay:async s=>{waits.push(s);},
    log:text=>errors.push(text),expired:message=>expired.push(message),
    crops:()=>[{id:1,name:'果实'}],itemName:(_t,id)=>'物品'+id,otherConfig:k=>({[k]:k==='formula'?[{id:8,name:'配方'}]:[]}),lock:(_key,fn)=>fn(),...host,
  });
  const run=(patch,key,manual=false)=>runtime.run({...defaults,...patch},()=>active,manual,key);
  const panel=(action,patch={},key)=>runtime.panel({...defaults,...patch},()=>active,action,key);
  return {calls,waits,errors,expired,run,panel,runtime,advance:s=>{now+=s;},stop:()=>{active=false;}};
}
test('原包身份、125 个默认值、20 秒主循环与 600 秒异常重启',()=>{
  assert.equal(createHash('sha256').update(readFileSync(new URL('../../../shark-plugins/'+dir+'.spz',import.meta.url))).digest('hex'),'d63e4a25e389091791341ffec494a3b40f0f47c5bc0771ad70b24afde2319855');
  const p=sharkPluginById(dir);assert.deepEqual(p.defaultRule,defaults);assert.equal(Object.keys(defaults).length,125);
  const text=readFunctions(readFileSync(new URL('main.jsc',original))).rows.find(r=>r.name==='pluginMain').source;
  const main=readFunctions(readFileSync(new URL('main.jsc',original))).rows.find(r=>r.moduleRoot);
  assert.match(Buffer.from(main.code).toString('hex'),/bc145f1200/); // push_i8 20, put_var_ref TICK_SECONDS
  assert.equal((text.match(/run\w+Auto\(\)\.catch/g)||[]).length,13);assert.match(text,/delay\(600\)/);
  assert.equal(resolveStoredSharkRule(p,{enabled:true,rule:{pkg_interval:90}}).pkg_interval_hour,2);
});
test('关闭全部模块零请求；手动四条既有执行器及新增入口保留同一份规则',async()=>{
  const f=fixture(); await f.run({});assert.deepEqual(f.calls,[]);
  const seen=[];const run=name=>async rule=>{seen.push(name);assert.equal(rule.om_freecd_last,true);return {ok:true,actions:0,summary:name};};
  const r=await runSharkPlugin(dir,{enable_transport:true,enable_sfm:true,enable_bee:true,enable_fish:true,enable_qt:true},
    {runTransport:run('transport'),runSeedEssence:run('sfm'),runHive:run('bee'),runFish:run('fish'),runFarmPluginExtras:run('extras')});
  assert.equal(r.ok,true);assert.deepEqual(seen,['transport','sfm','bee','fish','extras']);
});
test('整包分派与执行器都按商店显式关闭、包裹显式开启判断旧规则',async()=>{
  const f=fixture(()=>({ecode:0,pkg:[]}));
  const rule={...defaults,enable_stat:0,pkg_auto_open:'true',stat_charm_hour:3};
  for(const key of Object.keys(defaults).filter(key=>key.startsWith('stat_') && typeof defaults[key]==='boolean')) rule[key]=key==='stat_charm';
  await runSharkPlugin(dir,rule,{runFarmPluginExtras:options=>f.run(options)});
  assert.deepEqual(f.calls.map(call=>call.path),['act_vipland_shop']);
});
test('包裹 item 字段、勾选、全量打开、24 小时间隔、刷新只读快照',async()=>{
  const f=fixture(({data})=>data.act==='index'?{ecode:0,item:[{id:171,num:3},{id:99,num:5},{id:31,num:0}]}:{ecode:0,s:'奖励'});
  await f.run({pkg_auto_open:true});await f.run({pkg_auto_open:true});
  const state=await f.panel('status');
  assert.deepEqual(f.calls.map(c=>c.data),[{act:'index',showtype:1},{act:'use',itemid:171,num:3}]);
  assert.equal(state.pkg.totalOpened,3);assert.equal(state.pkg.items.length,3);
  f.advance(86400);await f.run({pkg_auto_open:true});assert.equal(f.calls.length,4);
});
test('订单小屋钻石优先，原包同轮复用 limit 快照；严格大于三天才刷新',async()=>{
  const order={ecode:0,limit:7,bonus0:2,bonus1:1,dd0:[{rep:1,num:1},{rep:2,num:2}],dd1:[{rep:1,num:1},{rep:2,num:2}],ref_t:base-259200};
  const f=fixture(({data})=>data.act==='index'?order:{ecode:0});
  const rule={enable_xiaowu:true,xiaowu_refresh:true};
  await f.run(rule);assert.deepEqual(f.calls.map(c=>c.data.id),[undefined,2,1]);
  order.bonus1=2;f.calls.length=0;await f.run({...rule,xiaowu_orders:[1]},'xiaowu',true);
  assert.deepEqual(f.calls.map(c=>c.data.act),['index']);f.advance(1);await f.run({...rule,xiaowu_orders:[1]},'xiaowu',true);
  assert.deepEqual(f.calls.at(-1).data,{act:'ref',platform:14,market:16,appid:353});
});
test('失败重试使用 2/7 秒退避，业务拒绝下轮再试；授权失效后停止整个回合',async()=>{
  let busy=2;
  const f=fixture(()=>busy-->0?{ecode:-1,direction:'服务器繁忙'}:{ecode:-1,direction:'条件不足'});
  const r={enable_exchange:true,exchangeCoupon:1};
  await f.run(r);await f.run(r,'exchange',true);assert.equal(f.calls.length,4);assert.deepEqual(f.waits,[2,7]);
  const g=fixture(()=>({reply:{ok:false,authExpired:true,message:'授权失效',data:null}}));
  const stopped=await g.run({pkg_auto_open:true,enable_exchange:true,exchangeCoupon:1});
  assert.equal(stopped.ok,false);assert.equal(g.calls.length,1);assert.deepEqual(g.expired,['授权失效']);
});
test('铜银金福袋逐个消耗库存，仅打开勾选类型',async()=>{
  const f=fixture(({path})=>path.endsWith('get_virtualtools')?{ecode:0,virtualtool:[{id:245,num:2},{id:246,num:9},{id:247,num:1}]}:{ecode:0});
  await f.run({enable_exchange:true,copperLuckyBags:true,goldenLuckyBag:true});
  assert.deepEqual(f.calls.slice(1).map(c=>c.data),[{id:245,num:1},{id:245,num:1},{id:247,num:1}]);
});
test('潜艇付费扳手默认关闭，单独开启后保留阈值，低油后换下一桶',async()=>{
  const f=fixture(({path})=>path==='query'?{ecode:0,level:1,vt1580:5,vOil:[0,0,0,0,0]}:{ecode:0,add:2});
  await f.run({enable_qt:true});assert.equal(f.calls.length,1);
  await f.run({enable_qt:true,wrench:true,wrenchLimit:3},'qt',true);
  assert.deepEqual(f.calls.slice(2).map(c=>c.data),[{act:2110007,cmd:'draw',id:1},{act:2110007,cmd:'ref'},{act:2110007,cmd:'draw',id:2}]);
});
test('小仙只收本人金币，关掉子开关时手动触发也不发包',async()=>{
  const f=fixture(()=>({ecode:0,money:20}));await f.run({getMoney:true},'xiaoxian',true);assert.equal(f.calls.length,0);
  await f.run({enable_xiaoxian:true,getMoney:true});await f.run({enable_xiaoxian:true,getMoney:true});
  assert.deepEqual(f.calls.map(c=>c.path),['cgi_farm_sx_get_money']);assert.match((await f.panel('status')).states.xiaoxian.summary,/20/);
});
test('许愿树收获、魔法棒与剩余一次抽奖',async()=>{
  const f=fixture(({path})=>path.endsWith('wish_index')?{ecode:0,status:4,tool:1,starlist:[1],vstar:20,cost_star:5,star_limit:2}:{ecode:0});
  await f.run({enable_wish:true,wish_magicwand:true,wish_vstar:2});
  assert.deepEqual(f.calls.map(c=>c.path),['cgi_farm_wish_index','cgi_farm_wish_harvest','cgi_farm_wish_star','cgi_farm_wish_star']);
  assert.deepEqual(f.calls.slice(2).map(c=>c.data),[{type:1},{act:'random'}]);
});
test('加工坊同一轮加速和收获；超额产品按保留量出售',async()=>{
  const f=fixture(({path})=>path.endsWith('work_index')?{ecode:0,freeCDTimes:3,workdata:{canNextWorkTime:base+7200,workRecipe:9,num:1}}:
    path.endsWith('productList')?{ecode:0,product:[{id:8,num:5}]}:{ecode:0});
  await f.run({enable_sm:true,sm_sale:2,sm_freecd:true});
  assert.deepEqual(f.calls.filter(c=>/freecd|harvest|sale$/.test(c.path)).map(c=>[c.path,c.data]),
    [['cgi_farm_work_freecd',{num:2}],['cgi_farm_work_harvest',{}],['cgi_farm_work_sale',{id:8,num:3}]]);
});

test('许愿树旧缓存迁移后按轮重读礼物池，好友祝福仍受首页次数限制',async()=>{
  const gifts=Array.from({length:10},(_,i)=>({id:i+1}));
  const saved={wish_gift_data:{value:JSON.stringify({1:gifts}),expires:4070880000000},
    wishtree_helpdata:{value:'[6]',expires:(base+86400)*1000}};
  let send=10, blessings=0;
  const f=fixture(({path})=>{
    if(path.endsWith('wish_index'))return {ecode:0,lv:1,status:1,gift_list:gifts,send};
    if(path.endsWith('getFriendList'))return [{uin:6,uId:9}];
    if(path.endsWith('getstatus_filter'))return {status:{6:1}};
    if(path.endsWith('wish_help')) {
      if(blessings) return {ecode:-1,direction:'已祝福'};
      blessings++;send++;
    }
    return {ecode:0};
  },saved);
  const rule={enable_wish:true,wish_helpfriend:true};
  await f.run(rule); f.advance(1800);
  await f.run(rule); f.advance(1800);
  send=12;
  await f.run(rule);
  assert.equal(f.calls.filter(c=>c.path.endsWith('wish_index')).length,6);
  assert.equal(f.calls.filter(c=>c.path.endsWith('wish_help')).length,2);
  assert.equal(blessings,1);
  assert.deepEqual(saved,{});
});
test('路边小摊回收已售货架，对空的 NPC 数据不主动领奖',async()=>{
  const f=fixture(({path})=>path.endsWith('xiaotan_index')?{ecode:0,level:1,shelf:[{level:0,status:2}]}:{ecode:0});
  await f.run({enable_xiaotan:true});
  assert.deepEqual(f.calls.filter(c=>/xiaotan_harvest|xiaotan_draw/.test(c.path)).map(c=>c.data),[{shelf:0}]);
});
test('商店九模块分渠道只查询，时段重入与重启复用，清空物品池独立于时段历史',async()=>{
  const options={enable_stat:true};for(const k of Object.keys(defaults).filter(k=>k.startsWith('stat_')&&k!=='stat_error_alert'))options[k]=k.includes('_hour')?3:true;
  const persisted={};const f=fixture(()=>({ecode:0,pkg:[{name:'测试',p:5}],gifts:[],list:[],task:[],crop_list:[],pool_gift:[]}),persisted);
  await f.run(options);assert.equal(f.calls.length,10);
  assert.equal(f.calls.filter(c=>c.channel==='mc').length,3);
  const first=await f.panel('status');assert.equal(first.stat.syncCount,1);assert.equal(first.pool.pools.charm[0].seen,1);
  await f.run(options);assert.equal(f.calls.length,10);
  f.advance(11);f.runtime.tickCache();
  const g=fixture(()=>{throw Error('重复查询');},persisted);await g.run(options);
  assert.equal(g.calls.length,0);await g.panel('clearPool');const last=await g.panel('status');assert.equal(last.pool.total,0);assert.equal(last.stat.syncCount,1);
});
test('并发手动点击与后台巡检不能重复同一个包裹查询',async()=>{
  let release;const barrier=new Promise(resolve=>{release=resolve;});
  const f=fixture(async()=>{await barrier;return {ecode:0,item:[]};});
  const first=f.run({pkg_auto_open:true});await f.run({pkg_auto_open:true},'pkg',true);release();await first;assert.equal(f.calls.length,1);
});
import ts from 'typescript';

const recovered = ['common','cropRepo','exchange','model','ncApi','pkgMgr','qt','shopApi','shopStat','square','wish','xiaotan','xiaowu','xiaoxian'];
const inFarm = new Set(['common','exchange','qt','square','wish','xiaotan','xiaowu','xiaoxian']);
const parse = source => ts.createSourceFile('module.ts',source,ts.ScriptTarget.Latest,true);
function signatures(tree) {
  const found = [];
  function fingerprint(node) {
    const children=[];
    ts.forEachChild(node,child=>{children.push(fingerprint(child));});
    const value=node.text ?? '';
    const hash=createHash('sha256').update(JSON.stringify([ts.isFunctionExpression(node)?ts.SyntaxKind.FunctionDeclaration:node.kind,value,children])).digest('hex');
    if(ts.isFunctionLike(node))found.push(hash);
    return hash;
  }
  fingerprint(tree);
  return found;
}
for(const module of recovered){
  test('原包函数结构逐项核对 '+module,()=>{
    const local=readFileSync(new URL('../src/shark/farmPlugin/'+module+'.ts',import.meta.url),'utf8');
    const names=new Set(signatures(parse(local)));
    const rows=readFunctions(readFileSync(new URL('src/'+(inFarm.has(module)?'farm/':'')+module+'.jsc',original))).rows;
    for(const {name,offset,source} of rows){
      if(!source)continue;
      // Local dictionaries key by untrusted item names, including names inherited by normal objects.
      const body=module==='shopStat' ? source.replaceAll('_pool[key] = {}','_pool[key] = Object.create(null)')
        .replaceAll('_pool[k] = {}','_pool[k] = Object.create(null)').replace('const m = {};','const m = Object.create(null);')
        .replace('? savedPool[k] : {}','? Object.assign(Object.create(null), savedPool[k]) : Object.create(null)') : source;
      const expr=parse('('+body+'\n)');
      const tree=expr.parseDiagnostics.length?parse('({'+source+'\n})'):expr;
      assert.equal(tree.parseDiagnostics.length,0,module+' @ '+offset);
      const fn=signatures(tree).at(-1);
      assert.ok(names.has(fn),name+' @ '+offset);
    }
  });
}

test('查询只更新包裹列表，打开第一项业务失败仍处理下一项；不重启全部模块',async()=>{
  let release;
  const barrier=new Promise(resolve=>{release=resolve;});
  const f=fixture(async({data})=>{
    if(data.act==='index')return {ecode:0,item:[{id:105,num:2},{id:171,num:3}]};
    await barrier;
    return data.itemid===105?{ecode:-1,direction:'已耗尽'}:{ecode:0,s:'奖励'};
  });
  await f.panel('query');assert.equal(f.calls.length,1);
  assert.equal((await f.panel('open')).ok,true);
  assert.equal(f.runtime.shopSyncing(),true);
  assert.equal((await f.panel('open')).ok,false);
  release();await new Promise(setImmediate);
  assert.equal(f.runtime.shopSyncing(),false);
  assert.equal((await f.panel('status')).pkg.totalOpened,3);
  assert.deepEqual(f.calls.slice(2).map(c=>c.data),[{act:'use',itemid:105,num:2},{act:'use',itemid:171,num:3}]);
});

test('包裹索引回包不明只退出本模块，开袋写入不明仍中断后续写入', async () => {
  const reason = '包裹查询回包不明';
  const bytes = readFileSync(new URL('src/pkgMgr.jsc', original));
  const names = new Set(['pushLog', 'queryPkgs', 'checkAndOpen']);
  const source = readFunctions(bytes).rows.filter(row => names.has(row.name)).map(row => row.source).join('\n');
  const originalLogs = [], state = { running: false, logs: [] };
  await runInNewContext(source + '\ncheckAndOpen("自动")', {
    state, time: { getTime: () => base, getString: () => '模拟时刻' }, logger: { log: line => originalLogs.push(line) },
    ncApi: { multipkgIndex() { throw new Error(reason); } },
  });
  assert.equal(state.running, false);

  const rule = { pkg_auto_open: true, enable_exchange: true, copperLuckyBags: true };
  let firstRead = true, packages = 2, luckyBags = 1;
  const f = fixture(({ path, data }) => {
    if (path === 'cgi_multipkg' && data.act === 'index') {
      if (firstRead) {
        firstRead = false;
        return { reply: { ok: false, message: reason, data: null } };
      }
      return { ecode: 0, item: [{ id: 171, num: packages }] };
    }
    if (path === 'cgi_multipkg') {
      assert.equal(data.itemid, 171);
      packages -= data.num;
      return { ecode: 0 };
    }
    if (path === 'cgi_farm_get_virtualtools') return { ecode: 0, virtualtool: [{ id: 245, num: luckyBags }] };
    assert.equal(path, 'cgi_farm_virtualtool_usage');
    assert.equal(data.id, 245);
    luckyBags -= data.num;
    return { ecode: 0 };
  });
  const round = await f.run(rule);
  assert.ok(round.ok, round.summary);
  assert.equal(f.runtime.shopSyncing(), false);
  assert.deepEqual(f.errors.filter(line => line.startsWith('[包裹管理]')), originalLogs);
  assert.deepEqual(f.calls.map(call => call.path), ['cgi_multipkg', 'cgi_farm_get_virtualtools', 'cgi_farm_virtualtool_usage']);
  assert.equal(luckyBags, 0);
  assert.equal(packages, 2);

  assert.ok((await f.panel('open')).ok);
  await new Promise(setImmediate);
  assert.deepEqual(f.calls.slice(-2).map(call => call.data), [{ act: 'index', showtype: 1 }, { act: 'use', itemid: 171, num: 2 }]);
  assert.equal(packages, 0);
  assert.equal((await f.panel('status')).pkg.totalOpened, 2);

  const unknownWrite = fixture(({ data }) => data.act === 'index'
    ? { ecode: 0, item: [{ id: 171, num: 2 }, { id: 105, num: 3 }] }
    : { reply: { ok: false, data: null, message: '开袋结果未确认' } });
  const stopped = await unknownWrite.run(rule);
  assert.equal(stopped.ok, false);
  assert.equal(stopped.summary, '开袋结果未确认');
  assert.deepEqual(unknownWrite.calls.map(call => call.data), [{ act: 'index', showtype: 1 }, { act: 'use', itemid: 171, num: 2 }]);
});

test('潜艇商店按北京时间中午切换；同一时段余额只够买第一件',async()=>{
  const f=fixture(({data})=>data.act===2110001?{ecode:0,level:1,coin:15}:data.act===2110010?{ecode:0,exShop:3}:{ecode:0});
  const rule={enable_qt:true,shopEnable:true,shopItemIds:[1571],freeWrench:false};
  f.advance(9*3600-1);await f.run(rule,'qt',true);await f.run(rule,'qt',true);
  assert.deepEqual(f.calls.map(c=>c.data.act),[2110001,2110010,2110012,2110001]);
  f.advance(1);await f.run(rule,'qt',true);assert.deepEqual(f.calls.slice(-3).map(c=>c.data.act),[2110001,2110010,2110012]);
});
test('小仙供奉 -10000 专用等待 60 秒，已供奉回包后同日再次查询',async()=>{
  let requests=0;
  const f=fixture(({path})=>path.endsWith('getFriendList')?[{uId:5,uin:6}]:
    path.endsWith('dedicate_list')?{ecode:0,id:92001,validTime:base+3600}:
    ++requests===1?{ecode:-10000}:{ecode:-11});
  const r={enable_xiaoxian:true,gongFdelect:[1]};await f.run(r);await f.run(r,'xiaoxian',true);
  assert.equal(requests,3);assert.ok(f.waits.includes(60));assert.equal(f.calls.filter(c=>c.path.endsWith('getFriendList')).length,2);
});
test('金币兑换失败同日及隔日再试；频控期间不会执行下一次开袋',async()=>{
  const r={enable_exchange:true,exchangeCoupon:2};const f=fixture(()=>({ecode:-1,direction:'金币不足'}));
  await f.run(r);await f.run(r,'exchange',true);assert.equal(f.calls.length,2);
  f.advance(21*3600);await f.run(r,'exchange',true);assert.equal(f.calls.length,3);
  const g=fixture(({path})=>path.endsWith('get_virtualtools')?{ecode:0,virtualtool:[{id:245,num:4},{id:246,num:2}]}:
    {reply:{ok:false,freqCooldownUntil:1,message:'频控',data:{ecode:-10000,direction:'操作频繁'}}});
  const result=await g.run({enable_exchange:true,copperLuckyBags:true,silverLuckyBag:true});
  assert.equal(g.calls.length,2);assert.deepEqual(g.waits,[]);assert.equal(result.ok,false);
});
test('加工坊99个一批，业务拒绝停止余下批次',async()=>{
  let written=0;const f=fixture(({path})=>path.endsWith('work_index')?{ecode:0,workdata:{}}:path.endsWith('productList')?
    {ecode:0,product:[{id:8,num:233}]}:path.endsWith('work_sale')&&++written===2?{ecode:-1}:{ecode:0});
  await f.run({enable_sm:true,sm_sale:10});
  assert.deepEqual(f.calls.filter(c=>c.path.endsWith('work_sale')).map(c=>c.data.num),[99,99]);
});
for (const [name, unreadable] of [['业务拒绝',false],['回包不可读',true]]) test('统计遇'+name+'仍查下一商店，再只补失败商店',async()=>{
  const calls=[], waits=[];
  let attempts=0;
  const rule={...defaults,enable_stat:true,stat_charm:true,stat_charm_hour:3,stat_family:true};
  // Advance the virtual clock through retry delays, leaving normal 2/3-second spacing observable.
  const runtime=createFarmPlugin({cgi:{callShark:async(_channel,path)=>{
    calls.push(path);
    if(!path.includes('vipland'))return {ok:true,data:{ecode:0,gifts:[{name:'同名'}]}};
    if(++attempts===1)return {ok:false,message:'暂不可用',data:unreadable ? null : {ecode:-1,direction:'暂不可用'}};
    return {ok:true,data:{ecode:0,pkg:[{name:'同名',p:1}]}};
  }},now:()=>base+waits.reduce((a,b)=>a+b,0),delay:async s=>{waits.push(s);},
    identity:()=>({qq:'22',uid:'11',vipLevel:0}),readCache:()=>({}),saveCache(){},log(){},crops:()=>[],itemName(){},otherConfig(){},lock:(_k,fn)=>fn()});
  const result=await runtime.run(rule,()=>true);
  await new Promise(setImmediate);
  assert.equal(result.ok,true);
  assert.deepEqual(calls,['act_vipland_shop','cgi_farm_family?act=shop&shop_type=query','act_vipland_shop']);
  assert.ok(waits.includes(30));const snap=await runtime.panel(rule,()=>true,'status');
  assert.equal(snap.pool.pools.family[0].seen,1);assert.equal(snap.pool.pools.charm[0].seen,1);
});
test('商店只读回包遇账号频控时停止该轮',async()=>{
  const f=fixture(({path})=>path==='act_vipland_shop'
    ?{reply:{ok:false,freqCooldownUntil:base+600,message:'账号频控',data:null}}:{ecode:0});
  const result=await f.run({enable_stat:true,stat_charm:true,stat_charm_hour:3,stat_family:true,
    enable_exchange:true,exchangeCoupon:1});
  assert.equal(result.ok,false);
  assert.equal(result.stopped?.freqCooldownUntil,base+600);
  assert.deepEqual(f.calls.map(call=>call.path),['act_vipland_shop']);
});
test('共享执行器在番茄入口恢复原包退避，独立桌面入口沿用自身策略',async()=>{
  const {farmPluginRequest,sharedFarmRequests}=await import('../src/shark/farmPlugin/requests.ts');
  let calls=0;const waits=[];
  const cgi={callShark:async()=>++calls<=2?{ok:false,httpStatus:503,data:{}}:{ok:true,data:{ecode:0}}};
  const r=await sharedFarmRequests.run({module:'transport',active:()=>true,delay:async s=>{waits.push(s);}},
    ()=>farmPluginRequest(cgi,'nc','cgi_farm_order_index',{queryData:1}));
  assert.equal(r.ok,true);assert.deepEqual(waits,[2,7]);
  calls=0;const once=await farmPluginRequest(cgi,'nc','cgi_farm_order_index',{});assert.equal(once.httpStatus,503);assert.equal(calls,1);
});

test('与 utils.jsc 的 actpost 对跑首次返回、重试成功、重试耗尽及 509/510 边界',async()=>{
  const {retryFarmReply}=await import('../src/shark/farmPlugin/requests.ts');
  const record=readFunctions(readFileSync(new URL('src/utils.jsc',original))).rows.find(r=>r.offset===758);
  for(const sequence of [
    [{ecode:0}], [{ecode:-1,direction:'缺材料'}], [{__status__:509},{ecode:0}], [{__status__:510}],
    Array(6).fill({direction:'繁忙'}), Array(6).fill({__status__:500}),
  ]){
    const originalWaits=[], localWaits=[];
    let a=0,b=0;
    const actpost=runInNewContext('({'+record.source+'}).actpost',{
      request:async()=>sequence[a++],delay:async s=>{originalWaits.push(s);},
    });
    const expected=await actpost(3,'模拟','local',{},5);
    const actual=await retryFarmReply(async()=>({ok:true,data:sequence[b++]}),async s=>{localWaits.push(s);},3,5);
    assert.deepEqual(actual.data,JSON.parse(JSON.stringify(expected)));
    assert.deepEqual(localWaits,originalWaits);
    assert.equal(b,a);
  }
});

test('目录适配保留未知果实提示和配方解锁等级；手动点击关闭的子项清零间隔',async()=>{
  const f=fixture(()=>({ecode:0,money:3}),{},{
    otherConfig:()=>[{id:8,name:'测试配方',unlock_level:7,materials:[1]}],
  });
  assert.deepEqual(await f.panel('formulas'),[{id:8,name:'测试配方',unlock_level:7}]);
  const crops=await f.panel('crops');
  assert.ok(crops.some(c=>c.name==='未知果实'+c.id));
  const rule={enable_xiaoxian:true,getMoney:true};
  await f.run(rule);
  await f.run({getMoney:true},'xiaoxian',true);
  assert.equal((await f.panel('status')).states.xiaoxian.lastTime,0);
  assert.equal(f.calls.length,1);
  await f.run(rule);
  assert.equal(f.calls.length,2);
});

test('许愿树免费摘星：普通8小时、VIP6小时，魔法棒失败可回落，满10颗停止',async()=>{
  for(const vipLevel of [0,1]){
    const tree={ecode:0,status:1,lv:1,tool:1,starlist:[1,3],freeStarTime:base-(vipLevel?21600:28800)+1};
    const f=fixture(({path,data})=>path.endsWith('wish_index')?tree:data.type===1?{ecode:-1}:{ecode:0},{},{
      identity:()=>({qq:'22',uid:'11',vipLevel}),
    });
    const rule={enable_wish:true,wish_magicwand:true};
    await f.run(rule); f.advance(1); await f.run(rule,'wish',true);
    tree.starlist=Array.from({length:10},(_,i)=>i+1);
    await f.run(rule,'wish',true);
    assert.deepEqual(f.calls.filter(c=>c.path.endsWith('wish_star')).map(c=>c.data),[{type:1},{type:1},{type:0,id:2}]);
  }
});

test('小摊陌生人搜索：正午开始，按数量、币种和剩余余额购买',async()=>{
  const sale=(num,currency)=>({status:1,saleInfo:{saleItemid:1,saleItemNum:num,saleMoneyType:currency,salePerPrice:2}});
  const f=fixture(({path,data})=>{
    if(path==='cgi_farm_index')return {user:{money:120,coupon:999}};
    if(path.endsWith('xiaotan_find'))return {ecode:0,uin:88};
    if(path.endsWith('xiaotan_index'))return data.from===0?{ecode:0,level:1,findTimes:148,buyStrangerTimes:0,shelf:[]}:
      {ecode:0,shelf:[sale(59,0),sale(60,1),sale(60,0)]};
    return {ecode:0};
  },{},{otherConfig:key=>key==='xiaotanLevelCfg'?[{level:1,strangerTimes:2}]:[]});
  const rule={enable_xiaotan:true,tsm_buy:[2],tsm_buy_crop:[1],tsm_buy_type:[1],tsm_buy_num:60};
  f.advance(9*3600-1);
  await f.run(rule);
  assert.equal(f.calls.filter(c=>c.path.endsWith('xiaotan_find')).length,0);
  f.advance(1);
  await f.run(rule,'xiaotan',true);
  assert.equal(f.calls.filter(c=>c.path.endsWith('xiaotan_find')).length,2);
  assert.deepEqual(f.calls.filter(c=>c.path.endsWith('buygoods')).map(c=>c.data),[{shelf:2,uin:88}]);
});

test('小摊 NPC 满额领奖沿用原函数字符串比较，按北京时间在零点换星期',async()=>{
  const rule={enable_xiaotan:true,tsm_npc:0};
  const tue=Date.parse('2026-12-08T23:59:59+08:00')/1000;
  let gift=tue;
  const f=fixture(({path})=>path.endsWith('xiaotan_index')?
    {ecode:0,level:1,shelf:[],npc:[{num:1,max:1}],gifttime:gift}:{ecode:0});
  const draws=()=>f.calls.filter(c=>c.path.endsWith('xiaotan_draw')).length;
  await f.run(rule); // Tue < Wed
  assert.equal(draws(),1);
  gift=base;
  f.advance(21*3600-1);
  await f.run(rule,'xiaotan',true);
  assert.equal(draws(),1);
  f.advance(1);
  await f.run(rule,'xiaotan',true); // Wed < Thu is false
  assert.equal(draws(),1);
  gift=0;
  await f.run(rule,'xiaotan',true);
  assert.equal(draws(),2);
});

test('商店历史默认最近50条、上限500，清历史后保留物品池；无效刷新不发请求',async()=>{
  const all=Array.from({length:501},(_,i)=>({name:'物品'+i}));
  const f=fixture(undefined,{
    shopstat_changes:{expires:0,value:all},
    shopstat_pool:{expires:0,value:{charm:{物品1:{name:'物品1',seen:1}}}},
  });
  const latest=await f.panel('history');
  assert.equal(latest.total,501);assert.deepEqual(latest.list,all.slice(-50).reverse());
  const capped=await f.panel('history',{},'999');
  assert.deepEqual(capped.list,all.slice(-500).reverse());
  assert.equal((await f.panel('refreshOne',{},'缺少的商店')).ok,false);
  await f.panel('clearHistory');
  assert.equal((await f.panel('history')).total,0);
  assert.equal((await f.panel('status')).pool.total,1);
  assert.deepEqual(f.calls,[]);
});

test('VIP化肥按差额分批；点券礼包上限和普通拒绝在23:59:50前后均可再次请求',async()=>{
  let stock=98998;
  const f=fixture(({path,data})=>{
    if(path==='cgi_farm_getuserseed')return [{tId:1,amount:stock}];
    if(path==='cgi_farm_tool_vip')stock+=data.itemNum;
    if(path==='cgi_farm_buy_tools')return {ecode:-1,direction:data.tId===9107?'达到上限':'点券不足'};
    return {ecode:0};
  },{},{identity:()=>({qq:'22',uid:'11',vipLevel:1})});
  const rule={enable_exchange:true,exchangeFertilizer:true,coupon_exchange_fertilizer_20:true,coupon_exchange_yushi_20:true};
  await f.run(rule);
  assert.equal(stock,99999);
  assert.deepEqual(f.calls.filter(c=>c.path==='cgi_farm_tool_vip').map(c=>c.data.itemNum),[999,2]);
  const bought=()=>f.calls.filter(c=>c.path==='cgi_farm_buy_tools').map(c=>[c.channel,c.data.tId,c.data.type]);
  f.advance(21*3600-11);
  await f.run(rule,'exchange',true);
  const both=[['ncf',9107,3],['ncf',9201,24]];
  assert.deepEqual(bought(),[...both,...both]);
  f.advance(1);
  await f.run(rule,'exchange',true);
  assert.deepEqual(bought(),[...both,...both,...both]);
  stock=98999;
  await f.run({...rule,coupon_exchange_fertilizer_20:false,coupon_exchange_yushi_20:false},'exchange',true);
  assert.equal(f.calls.at(-1).data.itemNum,1000);
  const ordinary=fixture();
  await ordinary.run({enable_exchange:true,exchangeFertilizer:true});
  assert.deepEqual(ordinary.calls,[]);
});

test('加工坊原函数选品与实际投料：五种特殊策略、混选优先级、缺料及启动失败',async()=>{
  const source=readFunctions(readFileSync(new URL('src/farm/square.jsc',original))).rows.find(r=>r.name==='selectProducts').source;
  const formulas=[10,11,12].map((id,i)=>({id,name:'配方'+id,worktime:3600,sale_coupon:i===1?8:1,
    materials:[{itemid:1,num:id===10?3:2}]}));
  const products=[{id:10,num:1},{id:11,num:2}];
  const crops=[{cId:1,amount:2}];
  const home={ecode:0,level:1,recipeList:[10,11,12],free_work:1,workdata:{canNextWorkTime:base-5,workRecipe:0,num:0}};
  const order={ecode:0,info:[{condition:[{type:81,itemid:11,num:8},{type:81,itemid:12,num:1}]}]};
  for(const [options,threshold,expected,reject] of [
    [[999993],2,12], [[999990],0,11], [[999991],0,12], [[999992],0,11], [[999994],0,12],
    [[999992,999993],2,12], [[999992,999993],0,undefined], [[10],0,undefined], [[10,12],0,12,true],
  ]){
    const rule={enable_sm:true,sm_formula:options,sm_formula_quantity:threshold,sm_unlock:false,sm_upgrade:false};
    const choose=runInNewContext('('+source+')',{P:'模拟',bizUtils:{actpost:async()=>order}});
    const ids=await choose({},rule,home,products,formulas,crops);
    assert.equal(ids.find(id=>id!==10),expected);
    const f=fixture(({path})=>{
      if(path.endsWith('work_index'))return home;
      if(path.endsWith('productList'))return {product:products};
      if(path.endsWith('getusercrop'))return crops;
      if(path.endsWith('order_index'))return order;
      return {ecode:path.endsWith('work_do')&&reject?-1:0};
    },{},{otherConfig:()=>formulas});
    await f.run(rule);
    assert.deepEqual(f.calls.filter(c=>c.path.endsWith('work_do')).map(c=>c.data),expected?[{recipe:expected,num:1}]:[]);
    assert.equal(f.calls.filter(c=>c.path.endsWith('work_harvest')).length,expected&&!reject?1:0);
  }
});
