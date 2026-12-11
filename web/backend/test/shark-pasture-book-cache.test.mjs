import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {mkdtempSync, readFileSync, rmSync} from 'node:fs';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import test from 'node:test';
import {runInNewContext} from 'node:vm';
import {readFunctions} from '../scripts/shark-bytecode-functions.mjs';
import {FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS} from '../src/config.ts';
import {loadOptions, openDb, saveOptions, upsertAccount} from '../src/db.ts';
import {sharkPluginById} from '../src/shark/catalog.ts';
import {createPasture} from '../src/shark/pasture/runtime.js';
import {ANIMAL_SEC_LIST} from '../src/shark/pasture/tables.ts';
import {AccountWorker} from '../src/workers/scheduler.ts';

const plugin = '牧•功能[番茄]@0.0.1';
const key = 'mgn-aquaculture-illustratedBook';
const section = '1-1-1-c';
const base = Date.parse('2024-02-29T00:00:00+08:00')/1000;
const expiry = Date.parse('2034-03-01T00:00:00+08:00')/1000;
const chapters = [{type:1,zj_index:1,cj_index:1,c_animal_sec:[{animal_id:1350,animal_name:'测试动物'}]}];
const skeleton = () => ({[section]:{list:structuredClone(chapters[0].c_animal_sec)}});
const game = (harvest,release,stock) => ({
  cgi_enter:{user:{},animal:Array.from({length:release},()=>({cId:1350}))},
  cgi_get_rep_history:[{cId:11350,harvest}],cgi_get_package:[{tId:1350,type:9,amount:stock}],
});
const bookRow = (harvest,release,stock) => ({keyName:'窝-1-1-c',compoundId:section+'-1350',
  islightUp:harvest>0,isMaxLv:harvest>=10,animal_id:1350,animal_name:'测试动物',harvest,release,backpack:stock});
function readPackage(name, hash) {
  const bytes=readFileSync(new URL('../../../_shark/'+plugin+'/src/'+name+'.jsc',import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'),hash);
  return readFunctions(bytes);
}
const aqua=readPackage('pasture/aquaculture','f576769d4224ae9e87170b37cae8984fe8a308e1ee617fd7b000edb540c78aed');
const handle=readPackage('handle','06558b83518cfc2be961ff07ec5c3af44b84827ed68ec1be221346caacb78f4d');
test('P31 · 图鉴从 shark 导入 cache，面板导入养殖模块的构建函数',()=>{
  assert.deepEqual(aqua.imports.filter(i=>i.name==='cache'),[{name:'cache',dependency:'shark'}]);
  assert.deepEqual(handle.imports.filter(i=>i.name==='buildIllustratedBook'),[{name:'buildIllustratedBook',dependency:'./pasture/aquaculture.js'}]);
  const atom=aqua.atoms.indexOf(key);
  assert.ok(atom>=0);
  const root=Buffer.from(aqua.rows.find(r=>r.moduleRoot).code);
  assert.equal(root[202],4);assert.equal(root.readUInt32LE(203),atom+aqua.firstAtom);
  assert.equal(root[207],0x5f);
  assert.equal(root.readUInt16LE(208),26);
});

// Extract the five host methods and two actual cache export wrappers from the pinned player.
function originalHost(image, saved, ts) {
  const decoded=image.subarray(40694000,40716900).map(byte=>byte^123).toString();
  function method(signature,end='\r\n  }'){
    const start=decoded.indexOf(signature+' {'), stop=decoded.indexOf(end,start);
    assert.ok(start>=0 && stop>start,signature);
    return decoded.slice(start,stop+end.length);
  }
  const ctx={global:{},player:{},weekDate:{},shark:null};
  ctx.shark=runInNewContext('({'+['getFormatDate(ts)','setCache(key, value, expired, offset)','getCache(key)'].map(s=>method(s)).join(',')+'})',ctx);
  Object.assign(ctx.shark,{deepFreeze:x=>x,timers:new Map(),tickLogs:[],tickSharkRequests:[],tickCallResponses:[]});
  runInNewContext('('+method('function onInit(initStr)','\r\n}')+')',ctx)(JSON.stringify({ts,ms:ts*1000,cache:saved,rule:{}}));
  const pulse=runInNewContext('('+method('function onTick(tickData)','\r\n}')+')',ctx);
  const cache=runInNewContext('({'+method('set(key, value, expired, offset)')+','+method('get(key)')+'})',ctx);
  return {cache,at:time=>structuredClone(pulse({ts:time,ms:time*1000,shark_responses:[],call_requests:[]}).cache)};
}
const sample=process.env.SHARK_627_PLAYER_SAMPLE;
test('P31 · 固定原包面板和 6.2.7 缓存对跑首查、续期、心跳以及重新装载',{skip:!sample},async t=>{
  const image=readFileSync(sample);
  assert.equal(createHash('sha256').update(image).digest('hex'),'3da34062e7509f5d3889ee3c6c6f81f9c08fa5ee5943a4fb5f01b916f57ce632');
  t.mock.timers.enable({apis:['setInterval']});
  const builder=aqua.rows.find(r=>r.offset===57638).source;
  const handbook=aqua.rows.find(r=>r.offset===60216).source;
  const panel=handle.rows.find(r=>r.offset===5197).source;
  for(const seeded of [false,true]){
    let now=base, data=game(0,1,3);
    let snapshot={other:{expired:base-5,value:1},...(seeded?{[key]:{expired:base+2,value:skeleton()}}:{})};
    let writes=0, reads=0;
    const traces=[[],[]];
    function request(side,endpoint,form){
      traces[side].push([endpoint,structuredClone(form)]);
      assert.ok(Object.hasOwn(data,endpoint),endpoint);
      return structuredClone(data[endpoint]);
    }
    function load() {
      const reference=originalHost(image,snapshot,now);
      const actpost=(_sec,_desc,url,form)=>request(0,url.slice(5),form);
      const handler=runInNewContext(builder+'\n'+handbook+'\n('+panel+')',{MC:'{!mc}',P:'养殖',cache:reference.cache,
        BOOK_CACHE_KEY:key,ANIMAL_SEC_LIST,bizUtils:{actpost},actpost,getJsonCfg:()=>chapters,
        getBackpack:()=>request(0,'cgi_get_package',{})});
      const local=createPasture({uid:'111',uin:'42',timestamp:()=>now,wallNow:()=>base*1000,log:assert.fail,
        utils:{getJsonConfigElement:()=>chapters},call:async(_channel,url,form)=>({data:request(1,url,form)}),
        readCache:()=>Object.entries(structuredClone(snapshot)).map(([k,{value,expired}])=>[k,{value,until:expired}]),
        writeCache:entries=>{writes++;snapshot=Object.fromEntries(entries.map(([k,{value,until}])=>[k,{value:structuredClone(value),expired:until}]));}});
      return {reference,async read(expected){
        const a=structuredClone(await handler()), b=await local({},()=>true,'getIllustrated');
        assert.ok(b.ok,b.summary);assert.deepEqual(b.data,a);assert.deepEqual(a.rows,expected);
        reads++;assert.deepEqual(traces[0],traces[1]);assert.equal(traces[0].length,3*reads);
      }};
    }
    let pair=load();
    await pair.read(seeded?[bookRow(0,1,3)]:[]);
    now+=4;assert.equal(pair.reference.at(now),undefined);
    data=game(10,2,5);await pair.read(seeded?[bookRow(10,2,5)]:[]);
    now=base+10;t.mock.timers.tick(1000);
    assert.equal(pair.reference.at(now),undefined);assert.equal(writes,0);
    now++;t.mock.timers.tick(1000);
    assert.deepEqual(snapshot,pair.reference.at(now));assert.equal(writes,1);
    assert.equal(snapshot[key].expired,expiry+4);
    assert.equal(snapshot.other.expired,base-5);
    now++;t.mock.timers.tick(1000);
    assert.equal(pair.reference.at(now),undefined);assert.equal(writes,1);
    // Branch twice from the same emitted snapshot: a hit itself renews the expiry.
    const baseline=structuredClone(snapshot);
    for(const offset of [-1,0]){
      snapshot=structuredClone(baseline);
      now=baseline[key].expired+offset;pair=load();data=game(9,0,1);
      await pair.read(seeded && offset<0?[bookRow(9,0,1)]:[]);
      now+=11;t.mock.timers.tick(1000);
      assert.deepEqual(snapshot,pair.reference.at(now));
    }
  }
});

test('P31 · 工作器按账号及 UID 输出和恢复图鉴，同名换号隔离未输出的更新',async t=>{
  t.mock.timers.enable({apis:['setInterval']});
  const dir=mkdtempSync(join(tmpdir(),'shark14-book-'));
  let db=openDb(dir);
  t.after(()=>{db.close();rmSync(dir,{recursive:true,force:true});});
  const account=upsertAccount('101','同名'), other=upsertAccount('202','同名');
  const prefix='sharkPastureCache:';
  const saved=(owner,uid)=>loadOptions(owner.id,prefix+uid,{entries:[]}).entries;
  saveOptions(account.id,prefix+'111',{entries:[[key,{until:base+3600,value:skeleton()}]]});
  let now=base, data=game(1,1,2);
  const calls=[];
  function worker(owner,uid){
    const session={qq:owner.qq,uId:uid,nickname:'同名',loggedIn:true,authMode:()=>'oauth',now:()=>now*1000,
      applyAuth(_auth,meta){Object.assign(this,meta);}};
    const cgi={setPacing(){},resetCropWarehouse(){},async callShark(channel,url){
      calls.push([owner.qq,session.uId,url]);assert.equal(channel,'mc');assert.ok(Object.hasOwn(data,url),url);
      return {data:structuredClone(data[url])};}};
    return new AccountWorker(owner.id,session,cgi,{}, {push(){}},FARM_DEFAULTS,RANCH_DEFAULTS,GLOBAL_DEFAULTS,
      undefined,undefined,()=>({[sharkPluginById(plugin).id]:{enabled:true,rule:{}}}));
  }
  async function read(w,rows){
    const before=calls.length;
    const result=await w.pasturePanel('getIllustrated',{});
    assert.ok(result.ok,result.summary);assert.deepEqual(result.data.rows,rows);
    assert.deepEqual(calls.slice(before).map(c=>c[2]),['cgi_enter','cgi_get_rep_history','cgi_get_package']);
  }
  const w=worker(account,'111');
  await read(w,[bookRow(1,1,2)]);
  now=base+10;t.mock.timers.tick(1000);assert.equal(saved(account,'111')[0][1].until,base+3600);
  now++;t.mock.timers.tick(1000);
  const first=saved(account,'111');
  assert.equal(first[0][1].until,expiry);
  assert.equal(first[0][1].value[section].list[0].harvest,1);
  data=game(10,3,7);await read(w,[bookRow(10,3,7)]);
  w.applyAuth({},{uId:'222',nickname:'同名'});
  await read(w,[]);await read(worker(other,'111'),[]);
  now+=11;t.mock.timers.tick(1000);
  assert.deepEqual(saved(account,'111'),first);
  assert.deepEqual(saved(account,'222')[0][1].value,{});
  assert.deepEqual(saved(other,'111')[0][1].value,{});
  db.close();db=openDb(dir);
  w.applyAuth({},{uId:'111',nickname:'同名'});
  await read(w,[bookRow(10,3,7)]);
  now+=11;t.mock.timers.tick(1000);
  const item=saved(account,'111')[0][1];
  assert.equal(item.value[section].isMaxLv,true);
  assert.equal(item.value[section].list[0].release,3);
  now=item.until;
  await read(worker(account,'111'),[]);
  now+=11;t.mock.timers.tick(1000);
  assert.deepEqual(saved(account,'111')[0][1].value,{});
});

test('P31 · 本地 newday 等在途图鉴结算后，仅按最后已输出的快照重载',async t=>{
  t.mock.timers.enable({apis:['setInterval']});
  const due=Date.parse('2024-03-01T00:00:01+08:00');
  let wall=due-2000, now=base, reads=0, writes=0, block=true;
  let saved=[[key,{value:skeleton(),until:base+5}]];
  const started=Promise.withResolvers(), resume=Promise.withResolvers();
  const source=game(10,1,3);
  const run=createPasture({uid:'111',uin:'42',wallNow:()=>wall,timestamp:()=>now,
    readCache:()=>{reads++;return structuredClone(saved);},
    writeCache:entries=>{writes++;saved=structuredClone(entries);},
    utils:{getJsonConfigElement:()=>chapters},log:assert.fail,
    async call(_channel,path){
      if(path==='cgi_get_rep_history' && block){block=false;started.resolve();await resume.promise;}
      return {data:structuredClone(source[path])};
    }});
  const read=()=>run({},()=>true,'getIllustrated');
  const pending=read();
  await started.promise;
  wall=due;now+=6;
  assert.equal(run.prepare(),false);
  assert.equal(reads,1);
  resume.resolve();
  assert.deepEqual((await pending).data.rows,[bookRow(10,1,3)]);
  assert.equal(writes,0);
  assert.equal(run.prepare(),true);
  assert.equal(reads,2);
  // The pre-reload read renewed the key in memory; its snapshot was not due.
  assert.deepEqual((await read()).data.rows,[]);
  now+=11;t.mock.timers.tick(1000);
  assert.equal(writes,1);
  assert.deepEqual(saved[0][1].value,{});
});

test('P31 · 普通养殖收获后图鉴用新收获史升满星，同一只成熟动物只收一次',async()=>{
  const tables=await import('../src/shark/pasture/tables.ts');
  const rule={...sharkPluginById(plugin).defaultRule,enable_aqua:true,aq_food_min:0};
  function ledger(){
    let collected=false;
    const calls=[];
    return {calls,request(endpoint,form){
      calls.push([endpoint,structuredClone(form)]);
      switch(endpoint){
        case 'cgi_enter':return {user:{},animalFood:1000,animal:collected?[]:[{cId:1350,serial:1,buyTime:1,status:6,statusNext:6}]};
        case 'cgi_get_package':return [{tId:1350,type:9,amount:2}];
        case 'cgi_get_rep_history':return [{cId:11350,harvest:collected?10:9}];
        case 'cgi_harvest_product':
          assert.deepEqual(structuredClone(form),{});assert.equal(collected,false);
          collected=true;return [1,0,[],0,[[1350,1]]];
        default:assert.fail(endpoint);
      }
    }};
  }
  const reference=ledger(), local=ledger();
  const utils={getXmlConfigElement:()=>({attributes:{name:'测试动物',house:'窝'}})};
  const host={...tables,player:{rule},MC:'{!mc}',P:'养殖',BOOK_CACHE_KEY:key,cache:new Map([[key,skeleton()]]),
    timestamp:()=>base,delay:async()=>{},slog(){},idList:()=>[],getAnimalAttr:utils.getXmlConfigElement,
    getAnimalName:async()=>'测试动物',bizUtils:{actpost:(_sec,_label,url,form)=>reference.request(url.slice(5),form)}};
  const sources=aqua.rows.filter(r=>r.source && !r.moduleRoot && r.name!=='#0').map(r=>r.source);
  const original=runInNewContext(sources.join('\n')+'\n;({passAqua, read:('+handle.rows.find(r=>r.offset===5197).source+')})',host);
  const run=createPasture({uid:'111',uin:'42',utils,timestamp:()=>base,wallNow:()=>base*1000,
    readCache:()=>[[key,{until:base+100,value:skeleton()}]],log(){},delay:async()=>{},
    call:async(_domain,path,params)=>({data:local.request(path,params)})});
  async function compare(rows){
    const expected=structuredClone(await original.read());
    const actual=await run(rule,()=>true,'getIllustrated');
    assert.ok(actual.ok,actual.summary);assert.deepEqual(actual.data,expected);assert.deepEqual(expected.rows,rows);
  }
  await compare([bookRow(9,1,2)]);
  const state={};await original.passAqua(state);
  const result=await run(rule,()=>true);
  assert.ok(result.ok,result.summary);assert.equal(result.summary,state.summary);
  await compare([bookRow(10,0,2)]);
  assert.deepEqual(local.calls,reference.calls);
  assert.deepEqual(local.calls.filter(([path])=>path==='cgi_harvest_product'),[['cgi_harvest_product',{}]]);
});
