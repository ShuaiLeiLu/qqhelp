import test from 'node:test';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {readFileSync} from 'node:fs';
import JSON5 from 'json5';
import {createPasture} from '../src/shark/pasture/runtime.js';
import {pastureConfig} from '../src/shark/pasture/config.js';

test('牧场插件按 XML 原名查询金钻动物，返回的编号可反查同一名称', () => {
  for (const name of ['金钱龟', '金钻貔貅', '树蛙', '蜂猴']) {
    const lookup = filter => pastureConfig.getXmlConfigElement('config_mc_animal_info', 'main', 'animals', filter)?.attributes;
    const matches = pastureConfig.getJsonConfigElement('', 'animals');
    const gold = [...matches.values()].find(row => row.goldDiamond && row.name === name);
    assert.ok(gold);
    assert.equal(lookup({id: gold.id}).name, name);
    assert.equal(lookup({name}).name, name);
  }
});
import {sharkPluginById} from '../src/shark/catalog.ts';
import {runSharkPlugin} from '../src/shark/engine.ts';

const dir = '牧•功能[番茄]@0.0.1';
const defaults = sharkPluginById(dir).defaultRule;
const now = 1800000000, ok = {ecode:0};
const friend = {uId:'211',uin:'311',nickname:'乙'};
const home = {user:{lv:99,money:999999},nick:'甲',animalFood:1000,animal:[],items:{2:{lv:1},3:{lv:1}}};
const animal = {cId:1350,serial:7,buyTime:1,status:1,statusNext:2,growTimeNext:3600};
const showHome = {...ok,free_tili:1,vt2279:3,cellNum:5,spriteData:[],spriteDataId:[]};
const hall = {...ok,feedListJson:[],toolJson:[],cubJson:[],helptimes:0};
const tree = {...ok,list:[],tree_lv:1,flimit:0,fuin:0};
const path = (p) => new URL('../../../'+p,import.meta.url);
function fixture(responses = {}, extra = {}) {
  const requests=[], waits=[], errors=[];
  let clock=now, active=true;
  const exec=createPasture({uid:'111',uin:'101',timestamp:()=>clock,delay:async sec=>{waits.push(sec);},log(){},
    async call(channel,url,data) {
      requests.push({channel,url,data});
      const fn=responses[url];
      if (!Object.hasOwn(responses,url)) { errors.push(url); throw Error('Unexpected '+url); }
      const v=typeof fn==='function'?await fn(data):fn;
      return v?.$reply ? v.$reply : {ok:true,data:structuredClone(v),message:'ok'};
    },...extra});
  const run=(rule,action='',args={},manual=false)=>exec({...defaults,...rule},()=>active,action,args,manual);
  return {run, requests, waits, errors, advance:n=>{clock+=n;}, stop:()=>{active=false;},
    data:url=>requests.filter(c=>c.url===url).map(c=>c.data),
    async good(...args){
      const r=await run(...args);
      assert.equal(r.ok,true,r.summary);
      if (args[1]==='runPastureModule') {
        await new Promise(resolve=>setImmediate(resolve));
        const state=(await run({},'getPastureData')).data[args[2].module];
        assert.equal(state.running,false);
        assert.equal(state.ok,true,state.direction);
      }
      assert.deepEqual(errors,[]);return r;
    }};
}
function aqua(overrides={},extra) {
  return fixture({cgi_enter:home,cgi_get_package:[],...overrides},extra);
}
const enabled = name=>({['enable_'+name]:true});
const show = overrides=>fixture({
  cgi_pasture_multiperforme:{ecode:-101},cgi_pasture_performe:d=>d.act==='wareHouse'?{...ok,wareHouseData:[{moneyList:[]}]}:showHome,
  cgi_pasture_sprite_garden:{...ok,repSpriteData:[]},...overrides});

function bookCache(chapters) {
  const value=Object.fromEntries(chapters.map(c=>[
    [c.type,c.zj_index,c.cj_index,'c'].join('-'),
    {list:c.c_animal_sec.map(animal=>({...animal}))},
  ]));
  return ()=>[['mgn-aquaculture-illustratedBook',{until:now+86400,value}]];
}

function packagedFunctions(file,hash,offsets,terminator='\n}') {
  const bytes=readFileSync(path('_shark/'+dir+'/src/'+file+'.jsc'));
  assert.equal(createHash('sha256').update(bytes).digest('hex'),hash);
  const decoded=bytes.map(b=>b^123);
  return offsets.map(offset=>{
    const body=decoded.subarray(offset),end=body.indexOf(terminator);
    assert.ok(end>0);
    return body.subarray(0,end+terminator.length).toString();
  }).join('\n');
}

test('P01 · 原包指纹、全部72项默认值、五开关全关', async()=>{
  assert.equal(createHash('sha256').update(readFileSync(path('shark-plugins/'+dir+'.spz'))).digest('hex'),'5288ede90d3492a4092ebab2614ec6c744ab177bf36ebfe48eb50acb26c58713');
  assert.deepEqual(defaults,JSON5.parse(readFileSync(path('_shark/'+dir+'/shark.json5'),'utf8'))['default-rule']);
  assert.equal(Object.keys(defaults).length,72);
  const f=fixture();assert.equal((await f.good({})).ran,false);
  assert.equal((await runSharkPlugin(dir,{},{})).actions,0);
  const r=await runSharkPlugin(dir,enabled('hall'),{runPasture:rule=>fixture({cgi_pasture_high_animal_index:hall}).good(rule)});
  assert.equal(r.actions,1);
});

test('P02 · 分模块独立间隔，手动和自动共用防重入',async()=>{
  let release;
  const f=fixture({cgi_pasture_high_animal_index:()=>new Promise(resolve=>{release=()=>resolve(hall);})});
  const rule={enable_hall:true,hf_interval:5};
  const first=f.run(rule);
  assert.equal((await f.good(rule)).actions,0);
  assert.match((await f.run(rule,'runPastureModule',{module:'hall'})).summary,/正在执行/);
  release();await first;
  f.advance(299);assert.equal((await f.good(rule)).ran,false);
  f.advance(1);const next=f.run(rule);release();assert.equal((await next).actions,1);
  assert.deepEqual((await f.run({},'runPastureModule',{module:'bird'})).data,{ok:true,started:true});
});

test('14 号自动分派与运行器共用旧配置开关的解读', async () => {
  for (const [value, expected] of [[true, 1], [1, 1], ['true', 1], [false, 0], [0, 0], ['false', 0]]) {
    const env = fixture({ cgi_pasture_high_animal_index: hall });
    const rule = { enable_hall: value };
    const checked = [];
    const result = await runSharkPlugin(dir, rule, {
      runPasture(options) {
        checked.push(options.enable_hall);
        return env.good(options);
      },
    });
    assert.equal(result.ok, true, result.summary);
    assert.equal(result.actions, expected);
    assert.equal(result.ran, expected === 1);
    assert.deepEqual(checked, expected ? [value] : []);
    assert.deepEqual(env.data('cgi_pasture_high_animal_index'), expected ? [{ regist: 1, uin: '101', uId: '111' }] : []);
  }
});

test('手动回调逐项对照原包的启动、重复点击、关闭子项和未知模块',async()=>{
  const {runInNewContext}=await import('node:vm');
  const bytes=readFileSync(path('_shark/'+dir+'/src/handle.jsc'));
  assert.equal(createHash('sha256').update(bytes).digest('hex'),'06558b83518cfc2be961ff07ec5c3af44b84827ed68ec1be221346caacb78f4d');
  const body=bytes.map(b=>b^123).subarray(2474);
  const end=body.indexOf('\n}');
  assert.ok(end>0);
  const pending=Promise.withResolvers();
  const pasture={hall:{running:false,lastTime:9,nextTime:8},bird:{running:false,lastTime:9,nextTime:8}};
  const handler=runInNewContext('('+body.subarray(0,end+2).toString()+')',{
    pluginStatus:{pasture},logger:{error:assert.fail},
    RUNNERS:{async hall(){pasture.hall.running=true;await pending.promise;pasture.hall.running=false;},bird(){}},
  });
  const f=fixture({cgi_pasture_high_animal_index:()=>pending.promise});
  for(const module of ['hall','hall','bird','unknown']){
    const orig=await handler({module});
    const result=await f.run(enabled('hall'),'runPastureModule',{module});
    assert.deepEqual(result.ok?result.data:{ok:false,msg:result.summary},structuredClone(orig));
    if(module in pasture){
      const state=(await f.run({},'getPastureData')).data[module];
      for(const field of ['running','lastTime','nextTime'])assert.equal(state[field],pasture[module][field]);
    }
  }
  assert.equal(f.requests.length,1);
  pending.resolve(hall);await new Promise(resolve=>setImmediate(resolve));
  assert.equal((await f.run({},'getPastureData')).data.hall.ok,true);
});

test('手动任务回包晚于启动应答时，授权过期仍报告一次',async()=>{
  const response=Promise.withResolvers(), expired=Promise.withResolvers();
  const reasons=[];
  const run=createPasture({uid:'1',uin:'2',timestamp:()=>now,log(){},call:()=>response.promise});
  const r=await run(enabled('hall'),()=>true,'runPastureModule',{module:'hall'},true,reason=>{
    reasons.push(reason);expired.resolve();
  });
  assert.deepEqual(r.data,{ok:true,started:true});
  assert.deepEqual(reasons,[]);
  response.resolve({authExpired:true,message:'授权过期',data:{}});
  await expired.promise;
  assert.deepEqual(reasons,['授权过期']);
  const state=(await run({},()=>true,'getPastureData')).data.hall;
  assert.equal(state.ok,false);assert.equal(state.running,false);
});

test('P32 · 科研和飞鸟候选读取异常返回空表，对照原包面板回调', async () => {
  const {runInNewContext} = await import('node:vm');
  const {readFunctions} = await import('../scripts/shark-bytecode-functions.mjs');
  const bytes = readFileSync(path('_shark/' + dir + '/src/handle.jsc'));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), '06558b83518cfc2be961ff07ec5c3af44b84827ed68ec1be221346caacb78f4d');
  const {rows} = readFunctions(bytes);

  for (const [action, endpoint, offset, getter] of [
    ['getOwnedBirdList', 'cgi_bird_index', 9181, 'getOwnedBirds'],
    ['getAScientificAnimal', 'cgi_get_animals', 9299, 'getScientificAnimals'],
  ]) {
    const original = runInNewContext('(' + rows.find(row => row.offset === offset).source + ')', {
      [getter]: async () => { throw Error('未收到有效回包'); },
    });
    const invalid = fixture({[endpoint]: {$reply: {data: null, message: '未收到有效回包'}}});
    const invalidResult = await invalid.good({}, action);
    assert.deepEqual(invalidResult.data, structuredClone(await original()));
    assert.equal(invalidResult.actions, 1);

    const expired = fixture({[endpoint]: {$reply: {data: {}, authExpired: true, message: '授权过期'}}});
    const expiredResult = await expired.run({}, action);
    assert.equal(expiredResult.ok, false);
    assert.equal(expiredResult.authExpired, true);
    assert.equal(expiredResult.summary, '授权过期');
  }
});

test('P32 · 科研候选按字符串编号异步回读动物配置', async () => {
  const animalIds = [];
  const f = fixture({cgi_get_animals: [{cId: 1350}, {cId: 1351, cName: '科研名称'}]}, {
    utils: {
      async getXmlConfigElement(group, root, list, {id}) {
        assert.deepEqual([group, root, list], ['config_mc_animal_info', 'main', 'animals']);
        animalIds.push(id);
        return {attributes: {house: id === '1350' ? '金钻窝' : '棚', name: '图鉴名称'}};
      },
    },
  });
  const {data} = await f.good({}, 'getAScientificAnimal');
  assert.deepEqual(animalIds, ['1350', '1351']);
  assert.deepEqual(data.map(({id, name, house}) => ({id, name, house})), [
    {id: 1350, name: '图鉴名称', house: '金钻窝'},
    {id: 1351, name: '科研名称', house: '棚'},
  ]);
  assert.deepEqual(f.data('cgi_get_animals'), [{op: 1}]);
});

test('P03 · 业务繁忙与 50x 最多五次，退避；失效、冷却、支付、未知提交停止',async()=>{
  for(const reply of [{direction:'繁忙'},{__status__:503},{$reply:{httpStatus:502,data:'Bad Gateway'}}]){
    const f=fixture({cgi_pasture_high_animal_index:reply});
    assert.equal((await f.run(enabled('hall'))).ok,false);assert.equal(f.requests.length,5);assert.deepEqual(f.waits,[2,7,12,17,22]);
  }
  for(const terminal of [{authExpired:true},{freqCooldownUntil:now+180},{banUntil:now+600},{data:{pay_url:'https://example.invalid'}},{data:{need_pay:1}},{data:null}]){
    const f=fixture({cgi_pasture_high_animal_index:{$reply:{ok:false,message:'停止',...terminal}}});
    const r=await f.run(enabled('hall'));assert.equal(r.ok,false);assert.equal(r.actions,1);assert.equal(r.authExpired,!!terminal.authExpired);
  }
  let n=0;const f=fixture({cgi_pasture_high_animal_index:()=>++n===1?{direction:'频繁'}:hall});
  assert.equal((await f.good(enabled('hall'))).actions,2);assert.deepEqual(f.waits,[2]);
});

test('P04 · 窝棚各升一级、库存草优先、清理与生产落地再收',async()=>{
  const f=aqua({cgi_enter:{...home,animalFood:100,badinfo:[{type:1,num:2},{type:2,num:3}],animal:[{...animal,status:3,statusNext:6},{...animal,status:6,statusNext:6}]},
    cgi_get_package:[{tId:40,amount:30}],cgi_buy_food:ok,cgi_feed_food:ok,cgi_up_animalhouse:ok,cgi_help_pasture:ok,
    cgi_post_product:{ecode:1},cgi_harvest_product:[0,0,[],0,[]]});
  await f.good({enable_aqua:true,aq_upgrade_house:true,aq_upgrade_shed:true,aq_food_buy:true});
  assert.deepEqual(f.data('cgi_up_animalhouse').map(p=>p.type),[1,2]);
  assert.deepEqual(f.data('cgi_feed_food').map(p=>p.foodnum),[30,870]);
  assert.deepEqual(f.data('cgi_buy_food'),[{foodnum:870,tId:1}]);
  assert.deepEqual(f.data('cgi_help_pasture').map(p=>p.pos),[2,3]);
  assert.ok(f.waits.includes(16));assert.deepEqual(f.data('cgi_harvest_product'),[{type:'-1',harvesttype:'1'},{}]);
  const low=aqua({cgi_enter:{...home,user:{lv:0,money:0},animalFood:0},cgi_feed_food:ok});
  await low.good({enable_aqua:true,aq_upgrade_house:true,aq_upgrade_shed:true});assert.equal(low.data('cgi_buy_food').length,0);
});

test('P05 · 科研已确认拒绝后继续开下一项，待完成位按预约和固定间隔执行',async()=>{
  const f=aqua({cgi_enter:{...home,researchext:{den:[{animalid:12,endtime:now},{},{animalid:10,endtime:now+100}],shed:[{}]}},cgi_pasture_research:p=>p.action===1?{ecode:-1}:ok});
  const rule={enable_aqua:true,aq_house_research:[13,14],aq_shed_research:[15]};
  await f.good(rule);assert.deepEqual(f.data('cgi_pasture_research').map(x=>[x.action,x.target,x.aid]),[[1,0,0],[0,0,13],[0,0,14],[0,1,15]]);
  f.advance(99);assert.equal((await f.good(rule)).ran,false);
  f.advance(1);assert.equal((await f.good(rule)).ran,false);
  f.advance(500);assert.equal((await f.good(rule)).ran,true);
});

test('科研到期逐请求对照原包，成功后中断本轮，明确拒绝后继续处理孔位',async()=>{
  const {runInNewContext}=await import('node:vm');
  const functions=packagedFunctions('pasture/aquaculture','f576769d4224ae9e87170b37cae8984fe8a308e1ee617fd7b000edb540c78aed',[34064,35782,36645]);
  const rule={enable_aqua:true,aq_house_research:[13,14],aq_shed_research:[15]};
  const index={...home,researchext:{den:[{animalid:12,endtime:now},{}],shed:[{}]}};
  for(const harvest of [ok,{ecode:'0',animals:[{id:12,num:2}]},{ecode:-1}]){
    const requests=[];
    const reply=p=>p.action===1?harvest:ok;
    const orig=runInNewContext(functions+'\npassResearch({},index,[])',{
      index,player:{rule},timestamp:()=>now,P:'养殖',MC:'{!mc}',delay(){},slog(){},getAnimalName:String,
      actpost(_seconds,_label,_url,params){requests.push({...params});return reply(params);},
    });
    let originalError='';
    try{await orig;}catch(e){originalError=e.message;}
    const f=aqua({cgi_enter:index,cgi_pasture_research:reply});
    const result=await f.run(rule);
    const state=(await f.run({},'getPastureData')).data.aqua;
    assert.equal(state.ok,!originalError);
    assert.equal(state.direction,originalError);
    assert.equal(result.ok,!originalError);
    assert.deepEqual(f.data('cgi_pasture_research'),requests);
    assert.equal(f.data('cgi_get_package').length,originalError?0:1);
    assert.equal(state.running,false);
  }
});

test('P06 · 单阶段罐头筛选、库存选择及重复检查',async()=>{
  for(const [id,threshold,allowed,book,expected,cId=1350] of [[0,3600,'1350',true,4],[2,0,'',false,2],[0,3599,'',false,0],[0,0,'222',true,0],[0,0,'',true,0,999999],[0,0,'',true,4,135]]){
    const f=aqua({cgi_enter:{...home,animal:[{...animal,cId}]},cgi_get_package:[{tId:4,amount:1},{tId:2,amount:1}],cgi_feedcan:{...ok,increase:10}});
    const rule={enable_aqua:true,aq_canned:true,aq_canned_id:id,aq_canned_threshold:threshold,aq_canned_ids:allowed,aq_canned_book_only:book};
    await f.good(rule);await f.good(rule,'runPastureModule',{module:'aqua'});
    assert.deepEqual(f.data('cgi_feedcan').map(p=>p.tid),expected?[expected]:[]);
  }
});

test('P07 · 背包六种放养策略、指定购买、企鹅和金动物',async()=>{
  const animals=[{tId:1350,type:9,amount:1,lv:10},{tId:1232,type:9,amount:3,lv:1}];
  const utils={...pastureConfig,getXmlConfigElement:()=>({attributes:{house:'窝',name:'动物'}})};
  for(const [mode,first] of [[0,1232],[1,1232],[3,1350],[4,1350],[5,1232]]) {
    const f=aqua({cgi_get_package:animals,cgi_raise_cub:ok},{utils});
    await f.good({enable_aqua:true,aq_release:true,aq_animals:mode,aq_release_ids:'1232'});assert.equal(f.data('cgi_raise_cub')[0].type,first);
  }
  const f=aqua({cgi_enter:{...home,wo_zj:2,peng_zj:2},cgi_get_package:[{tId:2439,type:9,amount:1}],cgi_buy_animal:ok,cgi_raise_cub:ok},{utils});
  await f.good({enable_aqua:true,aq_release:true,aq_animals:2,aq_happy_penguin:true,aq_animal_priority:[1,3,2],aq_house_id:'1350',aq_shed_id:'1232',aq_gold_animal:true});
  assert.equal(f.data('cgi_raise_cub')[0].type,2439);assert.deepEqual(f.data('cgi_buy_animal').map(p=>p.cId),[1232,1350,2001,2002]);
});

test('P08 · 8种兑换、4种福袋、指定道具、黄金卡严格阈值',async()=>{
  for(const [n,c249,use] of [[1,0,false],[2,0,true],[2,now+60,false]]){
    const tools=[248,250,251,350,351,352,353,249].map(id=>({id,num:id===249?n:3}));
    const f=aqua({cgi_enter:{...home,animal:[animal],c249},cgi_new_handbox:ok,cgi_farm_get_virtualtools:{...ok,virtualtool:tools},
      cgi_pasture_altas_fudai:ok,cgi_farm_virtualtool_exchange:ok});
    await f.good({enable_aqua:true,aq_jingzuan:[1,2,3,4,5,6,7,8],aq_lucky_bag:'350,351,352,353',aq_props:[248,250,251],aq_gold_card:true,aq_gold_card_min:1});
    assert.deepEqual(f.data('cgi_new_handbox').map(p=>p.type),[1,2,3,4,5,6,7,8]);
    assert.deepEqual(f.data('cgi_pasture_altas_fudai').map(p=>p.type),[0,1,2,3]);
    assert.deepEqual(f.data('cgi_farm_virtualtool_exchange').map(p=>p.id),[248,250,251,...use?[249]:[]]);
  }
});

test('P09 · 图鉴七模式、玛瑙差额、窝棚章节与背包优先',async()=>{
  const ids=[101,102,103,104];
  const handbook=ids.flatMap((id,i)=>[1,2].map(type=>({type,zj_index:i+1,cj_index:1,c_animal_sec:[{animal_id:id+type*100,green_mn:1}]})));
  const utils={getJsonConfigElement:()=>handbook,getXmlConfigElement:(_g,_r,_l,{id})=>({attributes:{name:'动物',house:Number(id)<300?'窝':'棚'}})};
  for(const mode of ['1','2','3','4','5','6','7']){
    const f=aqua({cgi_get_rep_history:[],cgi_get_package:mode==='7'?[{tId:201,type:9,amount:1},{tId:301,type:9,amount:1}]:[],
      cgi_raise_cub:ok,cgi_new_handbox:d=>d.act==='index'?{...ok,green_mn:0}:ok},{utils,readCache:bookCache(handbook)});
    await f.good({enable_aqua:true,aq_green_mn:true,aq_book_house:mode,aq_book_shed:mode});
    const target=mode==='7'||+mode<3?0:+mode-3;
    const raised=f.data('cgi_raise_cub').map(x=>x.type);
    assert.deepEqual([...new Set(raised)],[201+target,301+target]);
    assert.equal(f.data('cgi_new_handbox').some(p=>p.act==='gold_buy'),mode!=='7');
  }
});

test('图鉴冷启动和已有缓存，逐行对照原包面板及再次读取',async()=>{
  const {runInNewContext}=await import('node:vm');
  const {ANIMAL_SEC_LIST}=await import('../src/shark/pasture/tables.ts');
  const helpers=packagedFunctions('pasture/aquaculture','f576769d4224ae9e87170b37cae8984fe8a308e1ee617fd7b000edb540c78aed',[57638,60216]);
  const handle=packagedFunctions('handle','06558b83518cfc2be961ff07ec5c3af44b84827ed68ec1be221346caacb78f4d',[5197]);
  const chapters=[{type:1,zj_index:1,cj_index:1,c_animal_sec:[{animal_id:1350,animal_name:'动物'}]}];
  const key='mgn-aquaculture-illustratedBook', bag=[{tId:1350,type:9,amount:2}];
  const replies={cgi_enter:{...home,animal:[animal]},cgi_get_rep_history:[{cId:11350,harvest:6}],cgi_get_package:bag};
  for(const cached of [false,true]){
    const readCache=cached?bookCache(chapters):()=>[];
    const cache=new Map(readCache().map(([k,v])=>[k,v.value]));
    const trace=[];
    const request=(url,data)=>{trace.push([url,data]);return replies[url.slice(5)];};
    const actpost=(_delay,_label,url,data)=>request(url,data);
    const host={actpost,bizUtils:{actpost},MC:'{!mc}',P:'养殖',BOOK_CACHE_KEY:key,cache,ANIMAL_SEC_LIST,
      getBackpack:()=>request('{!mc}cgi_get_package',{}),getJsonCfg:()=>chapters,getAnimalName:String};
    const handler=runInNewContext(helpers+'\n('+handle+')',host);
    const f=aqua(replies,{utils:{...pastureConfig,getJsonConfigElement:()=>chapters},readCache});
    for(let i=0;i<2;i++){
      const expected=structuredClone(await handler());
      assert.equal(expected.rows.length,cached?1:0);
      assert.deepEqual((await f.good({},'getIllustrated')).data,expected);
    }
    assert.deepEqual(f.requests.map(r=>'{!'+r.channel+'}'+r.url),trace.map(([url])=>url));
  }
});

test('P10 · 图鉴点亮与星级奖励、已领位与未达成长门槛',async()=>{
  const chapter={type:1,zj_index:1,cj_index:1,c_animal_sec:Array.from({length:10},(_,i)=>({animal_id:100+i}))};
  const utils={...pastureConfig,getJsonConfigElement:()=>[chapter]};
  const f=aqua({cgi_enter:{...home,animal:[animal]},cgi_get_rep_history:chapter.c_animal_sec.map(a=>({cId:a.animal_id+10000,harvest:10})),
    cgi_new_handbox:p=>p.act==='index'?{...ok,tj_pack_bits:[{type:1,zj_index:1,tj_index:1,bits:3}]}:ok},{utils,readCache:bookCache([chapter])});
  await f.good({enable_aqua:true,aq_claim_book:true});assert.deepEqual(f.data('cgi_new_handbox').filter(p=>p.act==='get_tj_pack').map(p=>[p.gift_type,p.id]),[[2,3],[1,1],[1,2],[1,3]]);
});

test('P11 · 秒熟按阶段重查、黄金卡图鉴范围、无罐头部分失败',async()=>{
  for(const allowed of [true,false]){
    let calls=0;
    const f=aqua({cgi_enter:()=>({...home,c249:now+120,animal:[{...animal,cId:allowed?1350:999999,status:calls++>=3?6:1,statusNext:calls>=4?6:2}]}),
      cgi_farm_get_virtualtools:{...ok,virtualtool:[]},cgi_get_package:[{tId:30,amount:1}],cgi_feedcan:ok});
    await f.good({enable_aqua:true,aq_gold_card_mature:true,aq_gold_card_book_only:true});assert.equal(f.data('cgi_feedcan').length,allowed?1:0);
  }
  const f=aqua({cgi_enter:{...home,animal:[animal]}});const r=await f.run({},'instantMature');
  assert.deepEqual(r.data,{ok:true,started:true});
  await new Promise(resolve=>setImmediate(resolve));
  assert.match((await f.good({},'getPastureData')).data.aqua.logs.at(-1),/秒熟任务：.*0\/1/);
});

test('P12 · 大厅购买币种、投喂序号、收获边界、魔力棒筛选、售出',async()=>{
  for(const mode of [0,1,2]){
    const f=fixture({cgi_pasture_high_animal_index:{...hall,feedListJson:[{aid:0},{aid:1,status:0},{aid:2,status:0},{aid:3,status:1,stamp:now-5},{aid:4,status:1,stamp:now+55}],
      toolJson:[{num:0},{num:3}],cubJson:[{aid:1,num:5}],cuihuaji:2},cgi_pasture_high_animal_buy:ok,cgi_pasture_high_animal_sale:ok,
      cgi_pasture_high_animal_feed:ok,cgi_pasture_high_animal_use:ok,cgi_pasture_high_animal_harvest:ok});
    await f.good({enable_hall:true,hf_food_buy:mode,hf_feed_ids:'1',hf_magic:true,hf_magic_ids:'4',hf_sale:true});
    assert.deepEqual(f.data('cgi_pasture_high_animal_buy').map(x=>x.type),mode?[mode===1?5:1]:[]);
    assert.deepEqual(f.data('cgi_pasture_high_animal_feed'),mode?[{aid:1,index:2}]:[]);
    assert.deepEqual(f.data('cgi_pasture_high_animal_harvest'),[{aid:3,index:4}]);
    assert.deepEqual(f.data('cgi_pasture_high_animal_use'),[{aid:4,num:1,index:5}]);assert.deepEqual(f.data('cgi_pasture_high_animal_sale'),[{id:1,num:5}]);
  }
});

test('P13 · 今日次数作为抚摸入口条件，帮过的账号按原类型比较',async()=>{
  const f=fixture({cgi_pasture_high_animal_index:p=>p.regist?{...hall,helptimes:4}:{...hall,feedListJson:[{aid:1,status:1,help:[101],stamp:now+30},...[2,3,4].map(aid=>({aid,status:1,help:[],stamp:now+30}))]},
    cgi_enter:{...home,vip:0},cgi_farm_getFriendList:[friend],cgi_get_Exp:{...ok,highanimal:{311:1}},cgi_pasture_high_animal_help:ok});
  await f.good({enable_hall:true,hf_help:true});assert.deepEqual(f.data('cgi_pasture_high_animal_help'),[1,2,3,4].map(aid=>({aid,index:aid,uin:'311',uId:'211'})));
});

test('P34 · 大厅按原 VIP 表位置检查累计次数，普通拒绝后继续下一槽', async () => {
  const {runInNewContext} = await import('node:vm');
  const xml = readFileSync(path('xml/mcini_qzone.xml'), 'utf8');
  const vipRows = JSON.parse(xml.match(/<gameVIPJson\b[^>]*>\s*<!\[CDATA\[([\s\S]*?)\]\]>/)[1]);
  assert.deepEqual(vipRows.map(row => [row.lv, row.help_highAnimal]),
    [[1,8], [2,10], [3,12], [4,16], [5,20], [6,25], [7,28], [8,33]]);
  const source = packagedFunctions('pasture/hallFeeding', 'c3c43aaba4e218a05264d5fc3b643c40dd4fe6dbf2a64a4fe43f60cee859a43b',
    [6017, 11746, 13677]);
  const slots = [1, 2].map(aid => ({aid, status: 1, stamp: now + 30, help: []}));
  for (const [vip, vip_s, helptimes, writes, hf_help = true] of [
    [1, 1, 8, 2], [1, 1, 10, 0], [8, 1, 4, 2], [8, 1, 5, 0], [1, 0, 5, 0], [1, 1, 8, 0, false],
  ]) {
    const replies = {
      cgi_pasture_high_animal_index: p => p.regist ? {...hall, helptimes} : {...hall, feedListJson: slots},
      cgi_enter: {...home, vip, vip_s},
      cgi_farm_getFriendList: [friend],
      cgi_get_Exp: {...ok, highanimal: {311: 1}},
      cgi_pasture_high_animal_help: p => p.aid === 1 ? {ecode: -1, direction: '当前动物已被帮助'} : ok,
    };
    const expected = [], waits = [], logs = [], state = {};
    const rule = {...defaults, enable_hall: true, hf_help};
    await runInNewContext(source + '\npassHall(state)', {
      player: {uid: '111', uin: '101', rule}, MC: '{!mc}', P: '饲养大厅', hallConfig: null, vipConfigCache: null,
      utils: pastureConfig, getJsonCfg: () => vipRows, timestamp: () => now, idList: () => [],
      delay: seconds => waits.push(seconds), slog: (_state, line) => logs.push(line), state,
      async actpost(_sec, _name, url, data) {
        const endpoint = url.slice(5);
        expected.push({channel: 'mc', url: endpoint, data: structuredClone(data)});
        const response = replies[endpoint];
        return structuredClone(typeof response === 'function' ? response(data) : response);
      },
    });
    const local = fixture(replies);
    await local.good(rule);
    assert.deepEqual(local.requests, expected);
    assert.deepEqual(local.waits, waits);
    assert.deepEqual(local.data('cgi_pasture_high_animal_help'), [1,2].slice(0, writes)
      .map(aid => ({aid, index: aid, uin: '311', uId: '211'})));
    const visible = (await local.good({}, 'getPastureData')).data.hall;
    assert.equal(visible.summary, state.summary);
    assert.deepEqual(visible.logs.map(line => line.replace(/^\[[^\]]+\] /, '')), logs);
    if (writes) assert.equal(visible.summary, '本轮：抚摸x1');
  }
});

test('P14 · 飞鸟工作、休息、指定 ID 优先、升鸟上限与树升级',async()=>{
  const species=pastureConfig.getJsonConfigElement('','flybird');
  const [a,b,c]=species.filter(s=>!s.viplevel).slice(0,3);
  const birds=[a,b,c].map((v,i)=>({id:v.id,lv:1,rank:1,status:i===2?0:1,work_t:i===2?now-600:now-7200}));
  for(const ids of [[],[b.id]]){
    const f=fixture({cgi_enter:home,cgi_bird_index:p=>p.act==='index'?{...tree,tree_lv:3,list:birds,feather:999999,piece:999999,power:99999999}:p.act==='rep'?{...ok,rep:[{id:a.id,num:3}]}:ok});
    await f.good({enable_bird:true,bd_work_time:600,bd_dispatch:[a.sale_type],bd_dispatch_ids:ids,bd_uplv:true,bd_uplv_max:102,bd_tree_uplv:true,bd_sale_fruit:true});
    const acts=f.data('cgi_bird_index');assert.deepEqual(acts.filter(p=>p.act==='harvest').map(p=>p.id),[c.id]);
    assert.deepEqual(acts.filter(p=>p.act==='work').map(p=>p.id),ids.length?ids:[a,b].filter(s=>s.sale_type===a.sale_type).map(s=>s.id));
    assert.equal(acts.filter(p=>p.act==='lvup').length,3);assert.equal(acts.filter(p=>p.act==='treelv').length,5);
    assert.deepEqual(acts.at(-1),{act:'sale',id:a.id,num:3});
  }
});

test('P15 · 飞鸟求助筛品种与收回，不重复请求',async()=>{
  const [a,b]=pastureConfig.getJsonConfigElement('','flybird').filter((b,i,x)=>i===0 || b.sale_type!==x[0].sale_type);
  let pending=false;
  const f=fixture({cgi_enter:home,cgi_bird_index:p=>p.act==='index'?{...tree,fuin:pending?311:0,ftime:now-14400}:ok,
    cgi_farm_getFriendList:[friend],cgi_farm_getstatus_filter:{...ok,BirdList:{311:{id:a.id,rank:1,lv:1},312:{id:b.id,rank:4,lv:10}}}});
  const rule={enable_bird:true,bd_help:true,bd_help_types:[a.sale_type]};
  await f.good(rule);pending=true;await f.good(rule,'runPastureModule',{module:'bird'});
  assert.deepEqual(f.data('cgi_bird_index').filter(x=>['fput','fget'].includes(x.act)),[{act:'fput',fuin:'311'},{act:'fget'}]);
});

test('P16 · 留家/外派名单、免费与道具体力、演满保留、指定下阵',async()=>{
  for(const freeOnly of [true,false]){
    const f=show({cgi_pasture_multiperforme:p=>p.act==='visitOther'?{...ok,userList:[friend]}:{...ok,spriteData:[{opt_id:5,stageUin:'101',performeNum:3,performeTime:0,performeTotalTime:2}]},
      cgi_pasture_performe:p=>p.fuin==='311'?{...ok,stageData:[{stage_isUnlock:1}]}:p.act?ok:{...showHome,spriteData:[{opt_id:6}]},
      cgi_pasture_sprite:ok,cgi_pasture_sprite_garden:{...ok,repSpriteData:[1,2].map(opt_id=>({opt_id,spriteId:opt_id,performace:200}))}});
    await f.good({enable_show:true,pf_tili_free_only:freeOnly,pf_sprite_home:'5,1',pf_sprite_away:'2',pf_kick_id:'6',pf_keep_last:true});
    assert.deepEqual(f.data('cgi_pasture_sprite').map(p=>[p.spId,p.pack]),[[6,4],[1,3]]);
    assert.deepEqual(f.data('cgi_pasture_performe').filter(p=>p.act==='spriteHook').map(p=>p.spId),[1,2]);
    assert.equal(f.data('cgi_pasture_performe').some(p=>p.act==='performingFinishForTools'),false);
  }
});

test('P17 · 仓库扩容材料、礼盒单开/六连及出售保留量',async()=>{
  for(const six of [false,true]){
    const stock=[{tcId:2280,tcValue:6},{tcId:2281,tcValue:6},{tcId:123,tcValue:9},...[2254,2255,2273].map(tcId=>({tcId,tcValue:2}))];
    const f=show({cgi_pasture_performe:p=>p.act==='wareHouse'?{...ok,lv:p.Id===2?2:1,wareHouseData:[{moneyList:stock}]}:showHome,exchange:ok});
    await f.good({enable_show:true,pf_warehouse_uplv:2,pf_secret_box:true,pf_secret_six:six,pf_sell:'123',pf_sell_keep:4});
    assert.deepEqual(f.data('exchange').map(x=>x.id),six?[2]:[2,2,2,2,2,2]);assert.equal(f.data('cgi_pasture_performe').filter(p=>p.Id===2).length,1);
    assert.deepEqual(f.data('cgi_pasture_performe').at(-1),{act:'wareHouse',Id:3,tooId:123,num:5});
  }
});

test('P18 · PK 战力差严格大于100，每天仅配置次数',async()=>{
  let advantage=100;
  const f=show({cgi_pasture_multiperforme:p=>p.act==='visitOther'?{...ok,userList:[friend]}:{...ok,spriteData:[{performeTime:now,performeTotalTime:100000,opt_id:9}]},
    cgi_pasture_performe:p=>p.act==='pk'?ok:p.fuin==='311'?{...ok,stageData:[{stage_isUnlock:1,stage_uin:311,stage_optId:4,performace:0},{stage_isUnlock:1,performace:100}]}:p.act?ok:{...showHome,cellNum:0},
    cgi_pasture_sprite_garden:()=>({...ok,repSpriteData:[{opt_id:2,spriteId:3,performace:100+advantage}]})});
  const run=()=>f.good({enable_show:true,pf_pk:true,pf_pk_max:1},'runPastureModule',{module:'show'});
  await run();assert.equal(f.data('cgi_pasture_performe').filter(p=>p.act==='pk').length,0);
  advantage++;await run();await run();assert.equal(f.data('cgi_pasture_performe').filter(p=>p.act==='pk').length,1);
  assert.equal(f.data('cgi_pasture_performe').find(p=>p.act==='pk').stageId,1);
  f.advance(86400);await run();assert.equal(f.data('cgi_pasture_performe').filter(p=>p.act==='pk').length,2);
});

test('P19 · 好友帮抓、落地预约、保护冷却与跨日上限',async()=>{
  let reply={errorCode:-11006}, flag=0;
  const f=fixture({cgi_farm_getFriendList:[friend],cgi_get_Exp:()=>({...ok,status:{211:{6:flag}}}),
    cgi_enter:p=>p.uId?{animal:[{status:3,statusNext:6}]}:home,cgi_post_product:{...ok,animal:[{status:4,growTimeNext:16}]},
    cgi_steal_product:()=>reply});
  const rule={enable_steal:true,st_interval:30,st_help_produce:true};
  await f.good(rule);assert.deepEqual(f.data('cgi_post_product'),[{uId:'211'}]);
  f.advance(20);assert.equal((await f.good(rule)).ran,false);
  f.advance(1);assert.equal((await f.good(rule)).ran,false);
  f.advance(1779);assert.equal((await f.good(rule)).ran,true);
  assert.deepEqual(f.data('cgi_steal_product'),[{type:-1,uId:'211',nick:'甲',version:1}]);
  flag=1;await f.good(rule,'runPastureModule',{module:'steal'});assert.equal(f.data('cgi_steal_product').length,1);
  f.advance(1800);reply={errorCode:-1,errorContent:'今日已达上限'};await f.good(rule);
  const before=f.requests.length;await f.good(rule,'runPastureModule',{module:'steal'});assert.equal(f.requests.length,before);
  f.advance(86400);reply=[];await f.good({...rule,st_help_produce:false});assert.equal(f.data('cgi_post_product').length,1);
});

test('P20 · 面板按钮、批量中止、图鉴ID、概览缓存及名称查询',async()=>{
  let count=0;
  const f=aqua({cgi_new_handbox:p=>p.act==='dui'?(++count===2?{ecode:-2}:{...ok,free_cnt:1}):ok,
    cgi_get_rep_history:[],cgi_get_animals:[{cId:1350}],cgi_pasture_high_animal_index:hall,cgi_bird_index:tree,
    cgi_pasture_performe:showHome,cgi_pasture_multiperforme:{ecode:-101}});
  const book=(await f.good({},'getIllustrated')).data.rows;assert.deepEqual(book,[]);
  const item={compoundId:'1-1-1-c-1350',animal_name:pastureConfig.getXmlConfigElement('config_mc_animal_info','main','animals',{id:1350}).attributes.name};
  assert.equal((await f.good({},'findAnimal',{name:item.animal_name})).data.attributes.id,1350);
  assert.equal((await f.good({},'getAScientificAnimal')).data[0].id,1350);
  assert.deepEqual((await f.good({},'getOwnedBirdList')).data,[]);
  assert.equal((await f.good({},'getPlayerRule')).data.aq_interval,10);
  const r=await f.run({},'exchangeIllustrated',{compoundId:item.compoundId,number:3});
  assert.deepEqual(r.data,{ok:true,started:true});
  await new Promise(resolve=>setImmediate(resolve));
  const logs=(await f.good({},'getPastureData')).data.aqua.logs;
  assert.match(logs.at(-2),/第2\/3只失败/);assert.match(logs.at(-1),/图鉴兑换任务结束/);
  assert.deepEqual(f.data('cgi_new_handbox').map(p=>p.act),['dian','dui','pai_open','dian','dui']);
  assert.equal((await f.run({},'exchangeIllustrated',{compoundId:item.compoundId,number:11})).actions,0);
  assert.ok((await f.good({},'getOverview')).actions>0);assert.equal((await f.good({},'getOverview')).actions,0);
  assert.ok((await f.good({},'getOverview',{refresh:true})).actions>0);
  f.advance(60);assert.ok((await f.good({},'getOverview')).actions>0);
  assert.deepEqual(Object.keys((await f.good({},'getPastureData')).data),['aqua','hall','bird','show','steal']);
  f.stop();assert.equal((await f.run({},'getOverview')).ok,false);
});

test('图鉴兑换及秒熟在请求挂起时即返回，与原回调对照完成日志', {timeout:2000}, async()=>{
  const {runInNewContext}=await import('node:vm');
  const blocked=Promise.withResolvers();
  const local=aqua({cgi_new_handbox:async p=>{await blocked.promise;return p.act==='dui'?{ecode:-1}:ok;},
    cgi_enter:async()=>{await blocked.promise;return home;}});
  const expectedLogs=[];
  const host={pluginStatus:{pasture:{aqua:{}}},slog(_state,msg){expectedLogs.push(msg);},
    exchangeBookAnimal:async()=>{await blocked.promise;return false;},
    instantMatureRun:async()=>{await blocked.promise;return {message:'所有动物已成熟'};}};
  for (const [action,offset,args] of [
    ['exchangeIllustrated',7386,{compoundId:'1-1-1-c-1350',number:2}],['instantMature',8764,{}],
  ]) {
    const fn=packagedFunctions('handle','06558b83518cfc2be961ff07ec5c3af44b84827ed68ec1be221346caacb78f4d',[offset]);
    const ack=await runInNewContext('('+fn+')',host)(args);
    assert.equal(ack.started,true);
    assert.deepEqual((await local.run({},action,args)).data,structuredClone(ack));
  }
  assert.equal(expectedLogs.length,0);
  assert.equal((await local.good({},'getPastureData')).data.aqua.running,false);
  blocked.resolve();
  await new Promise(resolve=>setImmediate(resolve));
  const logs=(await local.good({},'getPastureData')).data.aqua.logs;
  assert.equal(expectedLogs.length,3);
  for(const line of expectedLogs)assert.ok(logs.some(entry=>entry.endsWith(line)),line);
  assert.equal(local.data('cgi_new_handbox').filter(p=>p.act==='dui').length,1);
});

test('P33 · 图鉴复用宿主装载时的账号版本，依次处理两次免费翻牌', async t => {
  const {runInNewContext} = await import('node:vm');
  const {openDb} = await import('../src/db.ts');
  const {mkdtempSync} = await import('node:fs');
  const {join} = await import('node:path');
  const {tmpdir} = await import('node:os');
  const {AccountWorker} = await import('../src/workers/scheduler.ts');
  const {CgiClient} = await import('../src/qq/cgi.ts');
  const {FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS} = await import('../src/config.ts');
  const source = packagedFunctions('pasture/aquaculture', 'f576769d4224ae9e87170b37cae8984fe8a308e1ee617fd7b000edb540c78aed', [61206]);
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-pasture-book-version-')));
  t.after(() => db.close());
  t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
  t.mock.timers.enable({apis:['Date'],now:now * 1000});

  function replies(calls, updateVersion, afterDian) {
    let drawn = 0;
    return (channel, endpoint, form) => {
      calls.push([channel, endpoint, structuredClone(form)]);
      if (form.act === 'dian') {
        updateVersion(afterDian);
        return ok;
      }
      if (form.act === 'dui') return {...ok, free_cnt: 2};
      assert.equal(form.act, 'pai_open');
      return ++drawn === 1 ? {ecode: -1, direction: '翻牌未成功'} : {...ok, pkg: [{name: '道具', num: 2}]};
    };
  }
  const plugin = sharkPluginById(dir);
  const settings = {[plugin.id]: {enabled: true, rule: {}}};
  const animalName = pastureConfig.getXmlConfigElement('config_mc_animal_info', 'main', 'animals', {id: '1350'})?.attributes.name
    || '动物(1350)';
  for (const [initialVersion, afterDian] of [['4.2.1', '4.2.2'], ['', '']]) {
    t.mock.timers.setTime(now * 1000);
    const expected = [], logs = [];
    const player = Object.freeze({uid: '111', version: initialVersion});
    const originalReply = replies(expected, () => {}, afterDian);
    const original = runInNewContext('(' + source + ')', {
      P: '养殖', MC: '{!mc}', player,
      request: async ({url, data}) => originalReply('mc', url.slice(5), data),
      actpost: async (_sec, _name, url, data) => originalReply('mc', url.slice(5), data),
      getAnimalName: async () => animalName,
      slog: (_state, message) => logs.push(message),
      delay: async () => {},
    });
    assert.equal(await original('1', '1', '1350', '1', 4, {}), true);

    const actual = [];
    const session = {qq: '101', uId: '111', farmClientVersion: initialVersion, loggedIn: true,
      authMode: () => 'oauth', now: () => now * 1000};
    const cgi = new CgiClient(session);
    const localReply = replies(actual, version => { session.farmClientVersion = version; }, afterDian);
    t.mock.method(cgi, 'callShark', async (...args) => ({ok: true, data: localReply(...args)}));
    const worker = new AccountWorker(14, session, cgi, {}, {push() {}}, FARM_DEFAULTS, RANCH_DEFAULTS,
      GLOBAL_DEFAULTS, undefined, undefined, () => settings);
    const started = await worker.pasturePanel('exchangeIllustrated', {compoundId: '1-1-1-c-1350', number: 1});
    assert.deepEqual(started.data, {ok: true, started: true});
    await new Promise(resolve => setImmediate(resolve));
    assert.deepEqual(actual, expected);
    assert.deepEqual(actual.map(([, , form]) => [form.act, form.version]), [
      ['dian', initialVersion], ['dui', initialVersion], ['pai_open', undefined], ['pai_open', undefined],
    ]);
    const state = (await worker.pasturePanel('getPastureData', {})).data.aqua;
    assert.deepEqual(state.logs.map(line => line.replace(/^\[[^\]]+\] /, '')), [...logs, '图鉴兑换任务结束']);
    t.mock.timers.setTime((now + 86401) * 1000);
    const restarted = await worker.pasturePanel('exchangeIllustrated', {compoundId: '1-1-1-c-1350', number: 1});
    assert.deepEqual(restarted.data, {ok: true, started: true});
    await new Promise(resolve => setImmediate(resolve));
    assert.deepEqual(actual.slice(4).map(([, , form]) => [form.act, form.version]), [
      ['dian', afterDian], ['dui', afterDian], ['pai_open', undefined], ['pai_open', undefined],
    ]);
  }
});

test('P21 · 购买连续503耗尽后跳过投喂、仅有礼盒的原包计数、关停后停止后续请求',async()=>{
  const f=fixture({cgi_pasture_high_animal_index:{...hall,feedListJson:[{aid:1,status:0}],toolJson:[]},
    cgi_pasture_high_animal_buy:{$reply:{ok:false,httpStatus:503,data:{},message:'失败'}}});
  assert.equal((await f.run({enable_hall:true,hf_food_buy:1})).ok,false);
  assert.equal(f.data('cgi_pasture_high_animal_buy').length,5);assert.equal(f.data('cgi_pasture_high_animal_feed').length,0);
  assert.deepEqual(f.waits,[2,7,12,17,22,1]);
  await f.good({enable_hall:true,hf_food_buy:-1});
  const box=show({cgi_pasture_performe:p=>p.act==='wareHouse'?{...ok,wareHouseData:[{moneyList:[{tcId:2280,tcValue:12}]}]}:showHome,exchange:{ecode:-1}});
  await box.good({enable_show:true,pf_secret_box:true,pf_secret_six:true});assert.equal(box.data('exchange').length,2);
  const stopped=aqua({cgi_enter:()=>{stopped.stop();return home;}});
  assert.equal((await stopped.run({enable_aqua:true,aq_gold_card:true})).ok,false);
  assert.equal(stopped.requests.length,1);
});

test('P22 · 账号重建后读取已输出的当日PK计数，隔日失效',async t=>{
  t.mock.timers.enable({apis:['setInterval']});
  let cache=[];
  const config={readCache:()=>structuredClone(cache),writeCache:entries=>{cache=structuredClone(entries);}};
  const replies={cgi_pasture_multiperforme:p=>p.act==='visitOther'?{...ok,userList:[friend]}:{...ok,spriteData:[{performeTime:now,performeTotalTime:100000,opt_id:9}]},
    cgi_pasture_performe:p=>p.act==='pk'?ok:p.fuin==='311'?{...ok,stageData:[{stage_isUnlock:1,performace:101}]}:p.act?ok:{...showHome,cellNum:0},
    cgi_pasture_sprite_garden:{...ok,repSpriteData:[{opt_id:2,spriteId:3,performace:203}]}};
  const rule={enable_show:true,pf_pk:true,pf_pk_max:1};
  const one=fixture(replies,config);await one.good(rule);
  assert.deepEqual(cache,[]);
  one.advance(11);t.mock.timers.tick(1000);
  const two=fixture(replies,config);await two.good(rule);assert.equal(two.data('cgi_pasture_performe').some(x=>x.act==='pk'),false);
  two.advance(86400);await two.good(rule);assert.equal(two.data('cgi_pasture_performe').some(x=>x.act==='pk'),true);
});

test('P23 · 已登录账号从工作器进入指定模块，使用正式CGI构造表单；停用/离线零请求', async()=>{
  const {openDb} = await import('../src/db.ts');
  const {mkdtempSync} = await import('node:fs');
  const {join} = await import('node:path');
  const {tmpdir} = await import('node:os');
  const {AccountWorker} = await import('../src/workers/scheduler.ts');
  const {CgiClient} = await import('../src/qq/cgi.ts');
  const {FARM_DEFAULTS,RANCH_DEFAULTS,GLOBAL_DEFAULTS} = await import('../src/config.ts');
  const db=openDb(mkdtempSync(join(tmpdir(),'qqhelper-pasture14-')));
  const id=sharkPluginById(dir).id;
  const saved={[id]:{enabled:false,rule:{enable_hall:true}}};
  const sent=[];
  const entered=Promise.withResolvers(), response=Promise.withResolvers();
  const session={qq:'101',uId:'111',nickname:'',loggedIn:true,authExpired:false,
    now:Date.now,gtk:()=>'',authMode:()=>'oauth',hasCredentials:()=>true,
    async fetch(url,init){sent.push([String(url),new URLSearchParams(init.body)]);entered.resolve();await response.promise;return Response.json(hall);}};
  try {
    const w=new AccountWorker(14,session,new CgiClient(session),{}, {push(){}},FARM_DEFAULTS,RANCH_DEFAULTS,
      {...GLOBAL_DEFAULTS,enablePacing:false},undefined,undefined,()=>saved);
    assert.equal((await w.runSharkPluginNow(id)).ok,false);
    saved[id].enabled=true;w.onSharkConfigChanged(id,true);
    assert.deepEqual((await w.pasturePanel('runPastureModule',{module:'hall'})).data,{ok:true,started:true});
    await entered.promise;
    assert.equal((await w.pasturePanel('getPastureData',{})).data.hall.running,true);
    assert.equal((await w.pasturePanel('runPastureModule',{module:'hall'})).ok,false);
    response.resolve();
    await new Promise(resolve=>setImmediate(resolve));
    assert.equal(sent.length,1);
    assert.match(sent[0][0],/^https:\/\/[^/]+\.qq\.com\/.*cgi_pasture_high_animal_index/);
    assert.equal(sent[0][1].get('appid'),'358');assert.equal(sent[0][1].get('uId'),'111');assert.equal(sent[0][1].get('uin'),'101');
    assert.equal((await w.pasturePanel('getPastureData',{})).data.hall.ok,true);
    let starts=0;
    w.canWork=()=>true;
    w.runShark=async()=>{starts++;throw Error('调度层失败');};
    const before=Date.now();
    await w.checkPasture();await w.checkPasture();
    assert.equal(starts,1);assert.ok(w.sharkRestartAt.get(id)>=before+600000);
    session.loggedIn=false;assert.equal((await w.pasturePanel('instantMature',{})).ok,false);assert.equal(sent.length,1);
  } finally {db.close();}
});

test('P24 · 五个原包函数与本地同输入对比请求通道、顺序及表单', async()=>{
  const {runInNewContext}=await import('node:vm');
  const tables=await import('../src/shark/pasture/tables.ts');
  const cases=[
    {file:'aquaculture',sha:'f576769d4224ae9e87170b37cae8984fe8a308e1ee617fd7b000edb540c78aed',
      names:['feedCannedOnce'],call:'feedCannedOnce(state, animal, bag)',group:'aqua',rule:{aq_canned:true,aq_canned_id:4},only:'cgi_feedcan',
      replies:{cgi_enter:{...home,animal:[animal]},cgi_get_package:[{tId:4,amount:1}],cgi_feedcan:ok}},
    {file:'hallFeeding',sha:'c3c43aaba4e218a05264d5fc3b643c40dd4fe6dbf2a64a4fe43f60cee859a43b',
      names:['passHall'],call:'passHall(state)',group:'hall',rule:{hf_sale:true,hf_magic:true,hf_food_buy:1},
      replies:{cgi_pasture_high_animal_index:{...hall,toolJson:[{num:0}],cubJson:[{num:2,aid:1}],feedListJson:[{aid:1,status:0},{aid:2,status:1,stamp:now-6}]},
        cgi_pasture_high_animal_buy:ok,cgi_pasture_high_animal_sale:ok,cgi_pasture_high_animal_feed:ok,cgi_pasture_high_animal_harvest:ok}},
    {file:'perchingTree',sha:'ad20a63977c3c2202f80421e316aaf61c34a97823527fb1a35dae27ae8013be1',
      names:['passBird','ensureConfigs','getBirdStatus','vipData'],call:'passBird(state)',group:'bird',rule:{bd_sale_fruit:true},
      replies:{cgi_enter:home,cgi_bird_index:p=>p.act==='index'?{...tree,list:[{id:1,work_t:0,status:0}]}:p.act==='rep'?{...ok,rep:[{id:1,num:3}]}:ok}},
    {file:'elfShow',sha:'8ed8f1ed1ab905c18ecd00175daea718e250408bfc33d0429b9899f302caf166',
      names:['passShow'],call:'passShow(state)',group:'show',rule:{pf_sell:'88',pf_sell_keep:1},
      replies:{cgi_pasture_multiperforme:{...ok,spriteData:[{opt_id:4,performeTotalTime:1,performeTime:0}]},
        cgi_pasture_performe:p=>p.act==='wareHouse'?{...ok,wareHouseData:[{moneyList:[{tcId:88,tcValue:3}]}]}:p.act?ok:{...showHome,cellNum:0},cgi_pasture_sprite_garden:{...ok,repSpriteData:[]}}},
    {file:'stealAnimal',sha:'f7e850649872b53959c0be68e1119ae994036ff2e2a905537730fe9d1c5cc13b',
      names:['stealReadyFriends','stealFromFriend','applyCooldown','getSelfNick'],call:'stealReadyFriends(state, friends, [])',group:'steal',rule:{st_help_produce:false},
      replies:{cgi_farm_getFriendList:[friend],cgi_get_Exp:{...ok,status:{211:{6:1}}},cgi_enter:home,cgi_steal_product:[[1350,2]]}},
  ];
  const venue=cases.find(c=>c.file==='elfShow');
  const hallCase=cases.find(c=>c.group==='hall');
  for(const helptimes of [4,5]){
    const slots=Array.from({length:25},(_,i)=>({aid:i+1,status:1,stamp:now+10,help:i===0?['101']:[101]}));
    cases.push({...hallCase,names:['passHall','getHelpLimit','helpFriends'],checkRound:true,rule:{hf_help:true},
      replies:{cgi_pasture_high_animal_index:p=>p.regist?{...hall,helptimes}:{...hall,feedListJson:slots},
        cgi_enter:home,cgi_farm_getFriendList:[friend],cgi_get_Exp:{...ok,highanimal:{311:1}},
        cgi_pasture_high_animal_help:p=>p.aid===2?{ecode:-1}:ok}});
  }
  for(const [capacity,occupied,homeList,free=10,freeOnly=true] of [
    [5,[],[]],[4,[9],[]],[4,[],[4,3,2,1]],[5,[],[],1],[5,[],[4,3,2,1],1],
    [5,[],[],0],[5,[],[],0,false]]){
    const sprites=[1,2,3,4].map(opt_id=>({opt_id,spriteId:opt_id,performace:opt_id}));
    cases.push({...venue,names:['stageUpAndPerform','deployFromLists','passShow'],checkRound:true,
      rule:{pf_sprite_home:homeList.join(','),pf_tili_free_only:freeOnly},replies:{
        cgi_pasture_multiperforme:{ecode:-101},cgi_pasture_sprite:ok,
        cgi_pasture_performe:p=>p.act?ok:{...showHome,free_tili:free,cellNum:capacity,spriteDataId:occupied},
        cgi_pasture_sprite_garden:{...ok,repSpriteData:sprites},
      }});
  }
  for(const difference of [100,101]){
    const stageData=[
      {stage_isUnlock:1,stage_uin:311,stage_optId:4,performace:0},
      {stage_isUnlock:0,performace:0},{stage_isUnlock:1},
      {stage_isUnlock:1,performace:100},{stage_isUnlock:1,performace:100},
    ];
    cases.push({...venue,names:['stageIdle','doPk','passShow'],checkRound:true,rule:{pf_pk:true,pf_pk_max:1},
      replies:{
        cgi_pasture_multiperforme:p=>p.act==='visitOther'?{...ok,userList:[friend]}:
          {...ok,spriteData:[{opt_id:9,performeTime:now,performeTotalTime:3600}]},
        cgi_pasture_performe:p=>p.act==='pk'?(p.stageId===3?{ecode:-1,direction:'参数错误'}:ok):
          p.fuin==='311'?{...ok,stageData}:p.act?ok:{...showHome,cellNum:0},
        cgi_pasture_sprite_garden:{...ok,repSpriteData:[{opt_id:2,spriteId:3,performace:100+difference}]},
      }});
  }
  for(const [item,count,six] of [[2280,7,false],[2280,5,true],[2280,13,true],[2281,12,true],['2280',6,true]]){
    const moneyList=[{tcId:item,tcValue:count}];
    cases.push({...venue,checkRound:true,rule:{pf_secret_box:true,pf_secret_six:six},replies:{...venue.replies,
      cgi_pasture_performe:p=>p.act==='wareHouse'?{...ok,wareHouseData:[{moneyList}]}:{...showHome,cellNum:0},
      exchange:{ecode:-1}}});
  }
  for(const c of cases){
    const data=readFileSync(path('_shark/'+dir+'/src/pasture/'+c.file+'.jsc'));
    assert.equal(createHash('sha256').update(data).digest('hex'),c.sha);
    const decoded=data.map(b=>b^123).toString('utf8');
    const functions=c.names.map(name=>{
      const re=new RegExp('(?:async )?function '+name+'\\([^)]*\\) \\{[\\s\\S]*?\\n\\}');
      const match=re.exec(decoded);assert.ok(match,name);return match[0];
    });
    const expected=[],waits=[],rule={...defaults,...enabled(c.group),...c.rule};
    const host={...tables,MC:'{!mc}',P:c.group,player:{uid:'111',uin:'101',rule},utils:pastureConfig,
      PK_FREE_MAX:2,PERFORME_MAX:3,timestamp:()=>now,delay:async seconds=>{waits.push(seconds);},idList:s=>String(s||'').split(/[^0-9]+/).filter(Boolean).map(Number),state:{},slog(){},
      hallConfig:null,configTried:false,birdDataMap:null,treeConfigList:null,vipConfigList:null,getJsonCfg:pastureConfig.getJsonConfigElement,
      cache:new Map(),NICK_KEY:'nick',DAILY_LIMIT_KEY:'limit',NICK_TTL:86400,EMPTY_TTL:1800,FAIL_TTL:600,
      getAnimalName:async()=>'',animal,bag:[{tId:4,amount:1}],friends:[friend],
      actpost:async(_sec,_label,url,data)=>{
        const [,channel,endpoint]=/^\{!(mc|nc)\}(.+)$/.exec(url);
        expected.push({channel,url:endpoint,data:structuredClone(data)});
        assert.ok(Object.hasOwn(c.replies,endpoint),endpoint);
        const reply=c.replies[endpoint];return structuredClone(typeof reply==='function'?reply(data):reply);
      }};
    await runInNewContext(functions.join('\n')+'\n'+c.call,host,{timeout:1000});
    const local=fixture(c.replies);await local.good(rule);
    if(c.checkRound){
      assert.deepEqual(local.waits,waits);
      assert.equal((await local.good({},'getPastureData')).data[c.group].summary,host.state.summary);
    }
    let actual=local.requests;
    if(c.only)actual=actual.filter(r=>r.url===c.only);
    if(c.group==='steal')actual=actual.slice(1,1+expected.length);
    assert.ok(expected.length,c.file);assert.deepEqual(actual,expected,c.file);
  }
});

test('P25 · 五模块独立设定分钟数，分别在临界秒前后检查',async()=>{
  const scenarios=[
    ['aqua','aq_interval',{cgi_enter:home,cgi_get_package:[]}], ['hall','hf_interval',{cgi_pasture_high_animal_index:hall}],
    ['bird','bd_interval',{cgi_enter:home,cgi_bird_index:tree}],
    ['show','pf_interval',{cgi_pasture_multiperforme:{ecode:-101},cgi_pasture_performe:showHome,cgi_pasture_sprite_garden:ok}],
    ['steal','st_interval',{cgi_farm_getFriendList:[]}],
  ];
  for(const [module,key,replies] of scenarios){
    const f=fixture(replies),rule={...enabled(module),[key]:17};
    const first=await f.good(rule);assert.ok(first.actions>0);
    f.advance(17*60-1);assert.equal((await f.good(rule)).actions,0);
    f.advance(1);assert.equal((await f.good(rule)).actions,first.actions);
  }
});

test('P26 · 窝建筑繁忙拒绝后的重试、棚升级与养殖日志对跑', async () => {
  const { runInNewContext } = await import('node:vm');
  const rules = {...defaults, enable_aqua:true, aq_upgrade_house:true, aq_upgrade_shed:true};
  const buildings = packagedFunctions('pasture/aquaculture',
    'f576769d4224ae9e87170b37cae8984fe8a308e1ee617fd7b000edb540c78aed',[25961]);
  const post = packagedFunctions('utils',
    'd60a1b613442f6423c57887b34a6dea9b050382d164c0165028260a8676ed2f1',[770],'\n  }');
  const logging = packagedFunctions('pasture/common',
    '152df2de5ccd39992e2a45d0ce08a09203cc06918ab5cb0edad99299b2ae8a9b',[2916]);

  function replay(denials, busyReply) {
    const calls = [], messages = [];
    let elapsed = 0;
    return {
      calls, messages, timestamp: () => now + elapsed, delay: async seconds => { elapsed += seconds; },
      log: message => messages.push(message),
      request(channel, url, data) {
        calls.push({at:elapsed, channel, url, data:structuredClone(data)});
        if (url === 'cgi_enter') return structuredClone(home);
        if (url === 'cgi_get_package') return [];
        assert.equal(url,'cgi_up_animalhouse');
        return data.type === 1 && denials-- > 0 ? busyReply : ok;
      },
    };
  }

  for (const [denials,busyReply] of [[1,{ecode:-1,direction:'系统繁忙'}],[5,{ecode:-1,direction:'系统繁忙'}],
    [5,{direction:'系统繁忙'}],[1,{__status__:500}],[5,{__status__:509}],[1,{__status__:510}]]) {
    const original = replay(denials,busyReply), local = replay(denials,busyReply);
    const state = {logs:[]}, acted = [];
    await runInNewContext(logging + '\nconst actpost = ({' + post + '}).actpost;\n'
      + buildings + '\nupgradeBuildings(state, index, acted)', {
      player:{rule:rules}, P:'养殖', MC:'{!mc}', state, acted, index:structuredClone(home),
      WO_BUILD_OBJ:[{Blv:2, NeedMcLv:1, Money:0.3}], PENG_BUILD_OBJ:[{Blv:2, NeedMcLv:6, Money:4}],
      timestamp:original.timestamp, delay:original.delay, logger:{log:original.log,error:assert.fail},
      request:({url,data}) => original.request('mc', url.slice(5), data),
    }, {timeout:1000});

    const exec = createPasture({uid:'111',uin:'101',timestamp:local.timestamp,delay:local.delay,log:local.log,
      call: async (channel,url,form) => {
        const data = local.request(channel,url,form);
        return {ok:!(data.ecode < 0), data};
      }});
    const result = await exec(rules, () => true);
    const actual = (await exec(rules, () => true, 'getPastureData')).data.aqua;
    assert.deepEqual(local.calls, [
      {at:0,channel:'mc',url:'cgi_enter',data:{}}, ...original.calls,
      {at:original.timestamp()-now,channel:'mc',url:'cgi_get_package',data:{}},
    ]);
    assert.deepEqual(local.messages, original.messages);
    assert.deepEqual(actual.logs, state.logs);
    assert.equal(actual.summary, '本轮：' + acted.join('，'));
    assert.equal(result.ok,true);
  }
});

test('窝升级重试中遇到无回包、支付或授权中断时不再升棚',async()=>{
  for (const terminal of [{data:null},
    {data:{need_pay:1}}, {authExpired:true,message:'授权失效'}]) {
    let attempts=0;
    const f=aqua({cgi_up_animalhouse:()=>++attempts===1
      ? {ecode:-1,direction:'系统繁忙'} : {$reply:{ok:false,...terminal}}});
    const result=await f.run({enable_aqua:true,aq_upgrade_house:true,aq_upgrade_shed:true});
    assert.equal(result.ok,false);
    assert.equal(result.authExpired,Boolean(terminal.authExpired));
    assert.deepEqual(f.waits,[2]);
    assert.deepEqual(f.data('cgi_up_animalhouse').map(p=>p.type),[1,1]);
    assert.equal(f.data('cgi_get_package').length,0);
    assert.deepEqual(f.errors,[]);
  }
});

test('P27 · 普通牧场调度在 UTC+8 次日 00:00:01 重建一次，业务午夜独立', async t => {
  const {openDb} = await import('../src/db.ts');
  const {mkdtempSync} = await import('node:fs');
  const {join} = await import('node:path');
  const {tmpdir} = await import('node:os');
  const {AccountWorker} = await import('../src/workers/scheduler.ts');
  const {CgiClient} = await import('../src/qq/cgi.ts');
  const {FARM_DEFAULTS,RANCH_DEFAULTS,GLOBAL_DEFAULTS} = await import('../src/config.ts');
  const plugin = sharkPluginById(dir);
  assert.equal(plugin.restart,'newday');
  const loaded = Date.parse('2024-12-09T20:00:00+08:00');
  const due = Date.parse('2024-12-10T00:00:01+08:00');
  assert.equal(due-loaded,14401000);
  let wall = loaded, game = Math.floor((due-2000)/1000);
  t.mock.method(Date,'now',()=>wall);
  const settings = {[plugin.id]:{enabled:true,rule:{enable_hall:false}}};
  let reads = 0;
  const session = {qq:'101',uId:'111',loggedIn:true,authMode:()=>'oauth',hasCredentials:()=>true,now:()=>game*1000,ranchNow:()=>game*1000};
  const cgi = new CgiClient(session);
  t.mock.method(cgi,'callShark',async (channel,path) => {
    assert.equal(channel,'mc');
    assert.equal(path,'cgi_pasture_high_animal_index');
    reads++;
    return {ok:true,data:structuredClone(hall)};
  });
  const db = openDb(mkdtempSync(join(tmpdir(),'qqhelper-pasture-newday-')));
  try {
    const worker = new AccountWorker(14,session,cgi,{}, {push(){}},FARM_DEFAULTS,RANCH_DEFAULTS,
      GLOBAL_DEFAULTS,undefined,undefined,()=>settings);
    worker.canWork = () => true;
    worker.workGate = () => () => true;
    const states = async () => (await worker.pasturePanel('getPastureData',{})).data;
    await worker.checkPasture(); // enabled plugin, five idle modules
    assert.equal(reads,0);
    settings[plugin.id].rule.enable_hall = true;
    worker.onSharkConfigChanged(plugin.id,false);
    wall = due - 1; // already past wall midnight; a first load here would target a day later
    await worker.checkPasture();
    assert.equal(reads,1);
    const before = await states();
    assert.equal(before.hall.lastTime,game);
    game++; // business clock reaches midnight
    await worker.checkPasture();
    assert.equal(reads,1);
    assert.equal(await states(),before);
    wall++;
    await worker.checkPasture();
    const after = await states();
    assert.notEqual(after,before);
    assert.equal(after.hall.lastTime,game);
    assert.equal(reads,2);
    await Promise.all([worker.checkPasture(),worker.checkPasture()]);
    assert.equal(await states(),after);
    assert.equal(reads,2);
    game+=15*60; // normal hall interval expires with wall clock unchanged
    await worker.checkPasture();
    assert.equal(reads,3);
    assert.equal(await states(),after);
    wall+=86400000;
    worker.sharkRestartAt.set(plugin.id,wall+600000);
    await worker.checkPasture();
    const nextDay = await states();
    assert.notEqual(nextDay,after);
    assert.equal(nextDay.hall.lastTime,0);
    assert.equal(reads,3);
    wall+=600000;
    await worker.checkPasture();
    assert.equal(await states(),nextDay);
    assert.equal(reads,4);
  } finally {db.close();}
});

test('P27 · newday 等候已发图鉴兑换结算；重建账号缓存按牧场秒过期',async () => {
  const due = Date.parse('2024-12-10T00:00:01+08:00');
  let wall = due-2000, game = now;
  const issued = Promise.withResolvers(), confirm = Promise.withResolvers();
  const calls = [], logs = [];
  const run = createPasture({uid:'111',uin:'101',wallNow:()=>wall,timestamp:()=>game,
    log:line=>logs.push(line),delay:async()=>{},
    readCache:()=>[['steal-daily-limit',{until:now+100,value:true}]],
    async call(channel,path,form) {
      calls.push([channel,path,form.act]);
      if (form.act==='dui') { issued.resolve(); await confirm.promise; }
      return {ok:true,data:path==='cgi_farm_getFriendList'?[]:ok};
    }});
  const status = async () => (await run({},()=>true,'getPastureData')).data;
  const before = await status();
  const started = await run({},()=>true,'exchangeIllustrated',{compoundId:'1-1-1-c-1350',number:1},true);
  assert.equal(started.data.started,true);
  await issued.promise;
  wall=due;
  assert.equal((await run(enabled('steal'),()=>true)).ran,false);
  assert.equal(await status(),before);
  assert.deepEqual(calls.map(x=>x[2]),['dian','dui']);
  confirm.resolve();
  await new Promise(resolve=>setImmediate(resolve));
  assert.ok(logs.includes('图鉴兑换任务结束'));
  const result = await run(enabled('steal'),()=>true);
  assert.equal(result.ran,true);
  assert.equal(result.actions,0); // still blocked by the account's unexpired daily limit
  const after = await status();
  assert.notEqual(after,before);
  assert.deepEqual(after.aqua.logs,[]);
  assert.equal(after.aqua.lastTime,0);
  assert.deepEqual(calls.map(x=>x[2]),['dian','dui']);
  game+=1800;
  assert.equal((await run(enabled('steal'),()=>true)).actions,1);
  assert.equal(calls.at(-1)[1],'cgi_farm_getFriendList');
  assert.equal(await status(),after);
});

test('P27 · 固定原包主入口立即派发五模块，独立任务未结束时仍进入20秒心跳',async () => {
  const {runInNewContext} = await import('node:vm');
  const hash = 'f380d234ba16b9adad9b0251aeabd02c312b59aec0debd6ac92b0047de69123e';
  const bytes = readFileSync(path('_shark/'+dir+'/main.jsc')).map(b=>b^123);
  const pushTick = 3267 + 13; // root bytecode: push_i8 20, put_var_ref TICK_SECONDS
  assert.equal(bytes[pushTick],0xbc);
  const tick = bytes.readInt8(pushTick+1);
  const source = packagedFunctions('../main',hash,[1919]);
  const pending = new Promise(()=>{});
  const calls = [], status = {};
  const tasks = ['runAquacultureAuto','runHallFeedingAuto','runPerchingTreeAuto','runElfShowAuto','runStealAnimalAuto'];
  runInNewContext(source+'\npluginMain()',{
    pluginStatus:status, TICK_SECONDS:tick, logger:{log(){},error:assert.fail},
    delay(seconds){calls.push(seconds);return pending;},
    ...Object.fromEntries(tasks.map(name=>[name,()=>{calls.push(name);return pending;}])),
  },{timeout:1000});
  assert.deepEqual(calls,[...tasks,20]);
  assert.deepEqual(status,{enabled:true,running:true});
});

test('P27 · 同一牧场业务秒内，宿主到期令四路概览重新读取一次',async () => {
  const due=Date.parse('2024-12-10T00:00:01+08:00');
  let wall=due-2000;
  const f=fixture({
    cgi_enter:home,cgi_pasture_high_animal_index:hall,cgi_bird_index:tree,
    cgi_pasture_performe:showHome,cgi_pasture_multiperforme:{ecode:-101},
  },{wallNow:()=>wall});
  const before=await f.good({},'getOverview');
  assert.ok(before.actions>=4);
  const firstCalls=structuredClone(f.requests);
  wall=due-1;
  assert.equal((await f.good({},'getOverview')).actions,0);
  wall=due;
  await f.good({}); // ordinary call replaces the instance even with no enabled submodule
  assert.equal((await f.good({},'getOverview')).actions,before.actions);
  assert.deepEqual(f.requests.slice(firstCalls.length),firstCalls);
  assert.equal((await f.good({},'getOverview')).actions,0);
});

test('P28 · 表演场普通拒绝、返回计数与跨日回读逐轮对照原包', async t => {
  t.mock.timers.enable({apis:['setInterval']});
  const {runInNewContext} = await import('node:vm');
  const source = packagedFunctions('pasture/elfShow',
    '8ed8f1ed1ab905c18ecd00175daea718e250408bfc33d0429b9899f302caf166',
    [4117,8782,20389,24522,26943,29976]);
  const midnight = Date.parse('2024-12-10T00:00:00+08:00') / 1000;
  const rule = {...defaults,enable_show:true,pf_interval:5,pf_sprite_home:'1,2,3,5',
    pf_keep_last:true,pf_pk:true,pf_pk_max:1,pf_secret_box:true,pf_secret_six:true};
  const denied = {ecode:-1,errorContent:'条件不满足'};
  let phase = 0, elapsed = 0;
  const timestamp = () => midnight + (phase - 3) * 300 + elapsed;
  const replies = {
    cgi_pasture_multiperforme: p => p.act === 'visitOther' ? {...ok,userList:[friend]} : {...ok,spriteData:[
      {opt_id:9,stageUin:'101',performeTime:timestamp(),performeTotalTime:600},
      {opt_id:5,stageUin:phase===0?101:'101',performeTime:timestamp()-1000,performeTotalTime:600,performeNum:3},
    ]},
    cgi_pasture_performe: p => {
      if (p.act==='wareHouse') return {...ok,wareHouseData:[{moneyList:[{tcId:2280,tcValue:[6,0,0,12,0][phase]}]}]};
      if (p.act==='pk') return phase===0 ? denied : {...ok,pkResult:phase===1?0:1};
      if (p.act==='spriteHook') return p.spId===2 ? denied : ok;
      if (p.act==='performingFinishForTools') return ok;
      if (p.fuin===friend.uin) return {...ok,stageData:[{stage_isUnlock:1,performace:100}]};
      return {...showHome,cellNum:phase===0?5:0,free_tili:3,freepkNum:phase===3?2:0};
    },
    cgi_pasture_sprite_garden:{...ok,repSpriteData:[1,2,3].map(opt_id=>({opt_id,spriteId:opt_id,performace:201}))},
    cgi_pasture_sprite:p=>p.pack===3 && p.spId===1 ? denied : ok,
    exchange:denied, cgi_enter:home, cgi_bird_index:tree, cgi_pasture_high_animal_index:hall,
  };
  const expected=[], messages=[], localMessages=[], cacheWrites=[], localWrites=[];
  const originalCache=new Map();
  const original=runInNewContext(source+'\n;({passShow, showOverview})',{
    P:'表演场',MC:'{!mc}',PERFORME_MAX:3,PK_FREE_MAX:2,player:{uid:'111',uin:'101',rule},
    timestamp,delay:async()=>{},idList:value=>String(value||'').split(',').filter(Boolean).map(Number),
    slog:(_state,message)=>messages.push(message),
    cache:{
      get(key){const item=originalCache.get(key);return item?.day===Math.floor((timestamp()+28800)/86400)?item.value:undefined;},
      set(key,value,period){assert.equal(period,'tomorrow');originalCache.set(key,{value,day:Math.floor((timestamp()+28800)/86400)});cacheWrites.push([key,value]);},
    },
    actpost:async(_seconds,_label,path,params)=>{
      const [,channel,url]=/^\{!(mc|nc)\}(.+)$/.exec(path);
      expected.push({channel,url,data:structuredClone(params)});
      const reply=replies[url];
      return structuredClone(typeof reply==='function'?reply(params):reply);
    },
  });
  const local=fixture(replies,{timestamp,wallNow:()=>timestamp()*1000,log:line=>localMessages.push(line),
    writeCache:entries=>{const [key,entry]=entries.find(([key])=>key==='show-pk-count'); localWrites.push([key,entry.value]);}});
  const pkCalls=[], summaries=[], requestsPerRound=[];
  for (phase=0;phase<5;phase++) {
    elapsed=0;
    expected.length=messages.length=localMessages.length=0;
    const state={};
    await original.passShow(state);
    const start=local.requests.length;
    const result=await local.good(rule);
    assert.deepEqual(local.requests.slice(start),expected,'请求轨迹，轮次 '+phase);
    assert.equal(result.actions,expected.length);
    requestsPerRound.push(result.actions);
    assert.deepEqual(localMessages,messages);
    assert.equal(result.summary,state.summary);
    elapsed=11;t.mock.timers.tick(1000);
    assert.deepEqual(localWrites,cacheWrites);
    summaries.push(state.summary);
    pkCalls.push(expected.filter(p=>p.data.act==='pk').length);
    const originalView=await original.showOverview();
    const localView=(await local.good({},'getOverview',{refresh:true})).data.show;
    assert.deepEqual(localView,structuredClone(originalView));
  }
  assert.deepEqual(requestsPerRound,[15,7,4,6,7]);
  assert.deepEqual(pkCalls,[1,1,0,0,1]);
  assert.deepEqual(cacheWrites,[['show-pk-count','1'],['show-pk-count','1']]);
  assert.equal(summaries[0],'本轮：收取x1，上阵x1，礼盒x6');
  assert.equal(summaries[1],'本轮：PK');
  assert.equal(summaries[3],'本轮：礼盒x12');
});

test('P29 · 养殖资源、VIP 到期及秒熟退出逐轮对照固定原包', async () => {
  const {runInNewContext} = await import('node:vm');
  const tables = await import('../src/shark/pasture/tables.ts');
  const source = packagedFunctions('pasture/aquaculture',
    'f576769d4224ae9e87170b37cae8984fe8a308e1ee617fd7b000edb540c78aed',
    [13488,27989,37534,40445,43656,48755,57638,60216,61206,67763,71179,74237,77294,78393,79353,79767,80535]);
  const utils = {...pastureConfig, getXmlConfigElement:()=>({attributes:{name:'动物',house:'窝'}})};
  const refusal = {ecode:-1,direction:'材料不足'};
  const chapters = [{type:1,zj_index:1,cj_index:1,c_animal_sec:[{animal_id:1350}]}];
  const scenarios = [
    ...[now-1,now,now+1].map(expiry=>({
      index:{...home,animalFood:0,vip:3,vip_s:1,last_t:expiry}, rule:{aq_gold_animal:true},
      bag:[{tId:40,amount:1}], replies:{cgi_feed_food:p=>p.foodnum===1?refusal:ok,cgi_buy_animal:refusal,cgi_raise_cub:refusal},
    })),
    ...[1350,2439].map(id=>({
      rule:{aq_release:true,aq_happy_penguin:id===2439},
      bag:[{tId:id,amount:3,type:9},{tId:1232,amount:3,type:9}],
      makeReplies(){let n=0;return {cgi_raise_cub:()=>++n===2?refusal:ok};},
    })),
    {rule:{aq_release:true,aq_animals:2,aq_house_id:'1350'},replies:{cgi_buy_animal:refusal,cgi_raise_cub:refusal}},
    ...['2','7'].map(mode=>({
      rule:{aq_release:true,aq_book_house:mode}, book:true,
      bag:[{tId:1350,type:9,amount:mode==='7'?3:1},{tId:1232,type:9,amount:3}],
      makeReplies(){let n=0;return {cgi_get_rep_history:[],cgi_new_handbox:ok,cgi_raise_cub:()=>++n===2?refusal:ok};},
    })),
    ...[10,11].map(left=>({
      index:{...home,c249:now+100,animal:[{...animal,growTimeNext:left}]},
      rule:{aq_gold_card_mature:true}, replies:{cgi_farm_get_virtualtools:{...ok,virtualtool:[]}},
    })),
  ];
  for (const scenario of scenarios) {
    const index = scenario.index ?? home;
    const rules = {...defaults,enable_aqua:true,...scenario.rule};
    const replies = () => ({cgi_enter:index,cgi_get_package:scenario.bag ?? [],...scenario.replies,...scenario.makeReplies?.()});
    const expected = [], waits = [], logs = [], state = {};
    const originalReplies = replies();
    const readCache = scenario.book ? bookCache(chapters) : ()=>[];
    const sceneUtils = {...utils,getJsonConfigElement:()=>chapters};
    const vmHost = {...tables,player:{uid:'111',uin:'101',version:1,rule:rules,pasture_vip_level:index.vip||0,pasture_vip_expired:index.last_t||0},
      GOLD_SHED_ID:2001,GOLD_HOUSE_ID:2002,HAPPY_PENGUIN_ID:2439,GOLD_CARD_ID:249,P:'养殖',MC:'{!mc}',
      state,BOOK_CACHE_KEY:'mgn-aquaculture-illustratedBook',cache:new Map(readCache().map(([k,v])=>[k,v.value])),
      getJsonCfg:sceneUtils.getJsonConfigElement,timestamp:()=>now,delay:async n=>{waits.push(n);},
      slog:(_s,m)=>logs.push(m),idList:()=>[],getAnimalName:async()=>'动物',getAnimalAttr:utils.getXmlConfigElement,
      actpost:async(_sec,_label,route,form)=>{
        const [,channel,url]=/^\{!(nc|mc)\}(.+)$/.exec(route);
        expected.push({channel,url,data:structuredClone(form)});
        assert.ok(Object.hasOwn(originalReplies,url),url);
        const reply=originalReplies[url];
        return structuredClone(typeof reply==='function'?reply(form):reply);
      },
    };
    vmHost.request=({url,data})=>vmHost.actpost(0,'',url,data);
    await runInNewContext(source+'\npassAqua(state)',vmHost,{timeout:1000});
    const messages=[];
    const local=fixture(replies(),{utils:sceneUtils,readCache,log:m=>messages.push(m)});
    await local.run(rules);
    const actual=(await local.good({},'getPastureData')).data.aqua;
    assert.deepEqual(local.requests,expected);
    assert.deepEqual(local.waits,waits);
    assert.deepEqual(messages,logs);
    assert.equal(actual.ok,true,actual.direction);
    assert.equal(actual.summary,state.summary);
    assert.equal(actual.nextTime,state.nextTime||0);
  }
});
