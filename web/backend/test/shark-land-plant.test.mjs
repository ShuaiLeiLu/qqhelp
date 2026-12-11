import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import vm from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { LandPlantSession } from '../src/shark/landPlant.ts';
import { landSeedPools } from '../src/shark/landSeedPools.ts';
import { runSharkPlugin } from '../src/shark/engine.ts';
import { originalCacheInstance } from './support/shark-01-cache-host.mjs';

const root = new URL('../../../_shark/农场土地种植[戒]@1.6.3/', import.meta.url);
function read(file, hash) {
  const bytes = readFileSync(new URL(file, root));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
  return readFunctions(bytes).rows;
}
const logic = read('src/logic.jsc','0ea46f232255392e91cb1490364beebc7580eb16369c1b16ff54049cedd4a040');
const utils = read('src/utils.jsc','72294c2c180b6f7efe994ca61ccf37cb177fecd15077058d34093272dc44658f');
const handle = read('handle.jsc','496c574b217544c8989bddd31ab8f99479947c8c24df1ea240fe8e973081ec7c');

// BC v19 fixed-hash module initializer. Reconstruct the literal arrays on the VM stack
// independently of the production table, including define_field for elements past index 31.
function packagedPools() {
  const code = Buffer.from(logic.find(f=>f.moduleRoot).code);
  const stack = [], pools = {};
  const keys = ['jgf_ids','sjms_ids','ysj_ids','ysj_jgf_ids','xiaotan',...[1,2,3,4,5,6].map(i=>'xiaowu'+i+'_ids')];
  let p=885;
  while (p<2470) {
    const op=code[p++];
    if (op>=180 && op<=187) stack.push(op-180);
    else if (op===188) stack.push(code.readInt8(p++));
    else if (op===189) { stack.push(code.readInt16LE(p)); p+=2; }
    else if (op===38) { const len=code.readUInt16LE(p);p+=2;stack.push(stack.splice(stack.length-len)); }
    else if (op===76) { const i=code.readUInt32LE(p)&0x7fffffff;p+=4;const val=stack.pop();stack.at(-1)[i]=val; }
    else if (op===95) { pools[keys[code.readUInt16LE(p)-14]]=stack.pop();p+=2; }
    else assert.fail('unexpected initializer opcode '+op);
  }
  return pools;
}
const ids = packagedPools();
const defaultRule = { planting:true, autoBuySeeds:true, purchaseJieQiLimit:1, delayHarvest:0, visible:true };
const now = 1800000000;
const weekday = (Math.floor((now+28800)/86400)+4)%7;
const seed = (id, amount=1) => ({ type:1,cId:id,cName:'种'+id,lifecycle:1,amount });
const empty = { a:0,b:0,s:0,h:1 };
const crop = { id:8,name:'豌豆',harvestNum:2,seedLand:0,growthStageSeconds:[600,1800,3600,7200,14400],stageTexts:['甲','乙','丙','丁','成熟'] };
const growing = { a:8,b:2,s:0,j:0,q:now-300,h:1 };
const org = { tId:30,tName:'普通有机化肥',amount:50 };
const response = data=>({ok:true, data:structuredClone(data), message:'ok'});
function fixture(opts={}) {
  const calls=[], waits=[], logs=[];
  const home={ farmlandStatus:opts.lands??[empty],user:{money:1000} };
  let stamp=now;
  const request=(path,params)=>{
    const trace={path, ...Object.fromEntries(Object.entries(params).map(([k,v])=>[k,String(v)]))};
    calls.push(trace);
    const special=opts.reply?.(path,params,calls);
    if(special!==undefined)return structuredClone(special);
    if(path==='cgi_farm_index')return structuredClone(home);
    if(path==='cgi_farm_seedhb' && params.act===9)return {ecode:0,seedList:[{id:101}],l_seed_ex:1,beginTime:now,endTime:now+86400};
    if(path==='cgi_farm_getuserseed')return structuredClone(opts.stock??[seed(8),seed(101),org]);
    if(path==='cgi_farm_getusercrop')return {crop:opts.fruit??[]};
    if(path==='cgi_farm_get_virtualtools')return {ecode:0,virtualtool:[{id:148,num:1,name:'青铜手套'}]};
    if(path==='cgi_farm_order_index')return {ecode:0,info:[{condition:[{type:5,itemid:7,num:12}]}]};
    if(path==='act_ios_dingdan')return {ecode:0,lv:2};
    if(path==='cgi_farm_time_space' && params.act==='index')return {res:{farmlandstatus:structuredClone(opts.lands??[])}};
    return {code:1,ecode:0,stamp:160};
  };
  const callbacks=[];
  const ctx={defer:(seconds,job)=>callbacks.push({due:stamp+seconds,job}),uid:'local',qq:'offline',cgi:{callShark:async (ch,path,params)=>response(request(path,params))},
    crop:()=>crop,readPlayerVersion:()=>opts.version ?? 'test',now:()=>stamp,wait:async s=>{waits.push(s)},log:s=>logs.push(s)};
  return {ctx,calls,waits,request,logs,callbacks,advance:s=>{stamp+=s},async flush(){
    for (const entry of [...callbacks]) if (entry.due<=stamp) {
      callbacks.splice(callbacks.indexOf(entry),1); await entry.job();
    }
  }};
}
const named = logic.filter(f=>f.source && f.name!=='#0').map(f=>f.source)
  .concat(utils.filter(f=>['actpost','actpostByOne'].includes(f.name)).map(f=>f.source)).join('\n');
async function original(f,rule,cmd,host={}) {
  const cache=host.cache ?? new Map(), tier={name:'普通土地',time:1};
  const context = {
    ids, planting:{}, props:null, seedList:[], backpackFruit:null, xiaowuInfo:null, sleep:[],
    reduceTime:{0:tier,1:tier,2:{name:'黑土地',time:.8}},
    fertilizerTools:[{tId:30,tName:'普通有机化肥',amount:0,time:3600},{tId:31,tName:'高速有机化肥',amount:0,time:9000},
      {tId:32,tName:'极速有机化肥',amount:0,time:19800},{tId:33,tName:'飞速有机化肥',amount:0,time:28800},
      {tId:1,tName:'普通化肥',amount:0,time:3600}],
    logger:{ log:s=>f.logs.push(s),error:s=>f.logs.push(s) }, player:{rule,uid:'local',uin:'offline',version:f.ctx.readPlayerVersion()},
    time:{getDayOfWeek:()=>weekday,isToday:t=>t===now},timestamp:f.ctx.now,
    utils:{getCropConfigs:host.crops ?? (()=>[{name:crop.name,harvestNum:2,cropGrow:crop.growthStageSeconds.join(','),nextText:crop.stageTexts.join(',')}]),convertPkgToStr:()=>''},
    cache:host.cacheApi ?? {get:k=>cache.get(k),delete:k=>cache.delete(k),set:(k,v)=>cache.set(k,v)},
    delay:host.delay ?? (async s=>{f.waits.push(s)}), request:async ({url,data})=>f.request(url.replace(/^\{!ncf?\}/,''),data),
  };
  // Bound only the outer loop. Timers and module state can span both cycles of a timing replay.
  context.rounds = host.rounds ?? 1;
  const body = named.replace('async function main() {\r\n    while (1 === 1)', 'async function main() {\r\n    for (let round = 0; round < rounds; round++)');
  assert.notEqual(body,named);
  let entry='main()';
  if(cmd) {
    const [offset,args] = cmd.action==='show' ? [1906,[]] : cmd.action==='dig' ? [6726,[cmd.time?'sg':'nc',cmd.land]]
      : cmd.time ? [8255,[cmd.land]] : [5337,[cmd.land?'cookedInAnInstant':'allCookedInAnInstant',cmd.land]];
    entry='('+handle.find(f=>f.offset===offset).source+')(...args)';
    context.args=args;
  }
  return vm.runInNewContext(body+'\n'+entry,context,{timeout:5000});
}
async function compare(rule,opts={},cmd) {
  const a=fixture(opts),b=fixture(opts);
  const merged={...defaultRule,...rule};
  const expected=await original(a,merged,cmd);
  const res=await new LandPlantSession().run(b.ctx,merged,cmd);
  await b.flush();
  assert.deepEqual(b.calls,a.calls);
  return {res,expected,...b};
}

test('every literal seed pool agrees with the package initializer',()=>assert.deepEqual(landSeedPools,ids));
for(let i=1;i<=13;i++)test('specified plan #'+i,async()=>{
  const {calls}=await compare({planting_rules:'1=#'+i});
  assert.equal(calls.at(-1).act,'planting');
});
for (const plan of ['back_ids','jgf_ids','sjms_ids','ysj_ids','ysj_jgf_ids','jieqi','xiaotan','xiaowu_ids',
  'xiaowu1_ids','xiaowu3_ids','xiaowu4_ids','xiaowu5_ids','xiaowu6_ids'])test('base scheme '+plan,async()=>{
  await compare({priorityPlanting:plan,priorityMissingFruit:true});
});
test('specified precedence, stock filter, disabled buy and exhausted stock',async()=>{
  const f=await compare({planting_rules:'1=8|1-3=7',priorityPlanting:'back_ids',autoBuySeeds:false},
    {lands:[empty,empty,empty],stock:[seed(102),seed(8),seed(7),{...seed(4),cName:'高级种子'},seed(101),{...seed(20),lifecycle:0}]});
  assert.deepEqual(f.calls.filter(c=>c.act==='planting').map(c=>c.cId),['8','7','102']);
});
test('care repeats once per weed/bug and watering follows; wilted plot waits for next snapshot',async()=>{
  const f=await compare({operateLand:true,planting_rules:'1=8'},{lands:[{...growing,b:7,f:2,g:3,h:0}]});
  assert.deepEqual(f.calls.slice(3).map(c=>c.act),['clearWeed','clearWeed','spraying','spraying','spraying','water','scarify']);
});
test('glove weekday, nonempty seasonal subset, all-place batch; per-round use only once',async()=>{
  for(const dates of [[],[weekday]]) {
    const f=await compare({gloveHarvest:[148],gloveHarvestDate:dates,gloveHarvestJie:true},{lands:[{...growing,a:101,b:6},empty]});
    assert.equal(f.calls.some(c=>c.path==='cgi_farm_virtualtool_exchange'),Boolean(dates.length));
  }
});
test('glove waits for all when no seasonal crops; empty plots cannot trigger a use',async()=>{
  const f=await compare({gloveHarvest:[148],gloveHarvestDate:[weekday],gloveHarvestJie:true},
    {lands:[{...growing,b:6},empty]});
  assert(!f.calls.some(c=>c.act==='harvest'));
});
test('claim refresh and cumulative purchase limit/price before spending',async()=>{
  for(const mode of ['claim','buy','limit','balance']){
    const reply=(p,b,calls)=>{
      if (p==='cgi_farm_seedhb' && b.act===9) return {ecode:0,seedList:[{id:101}],l_seed_ex:mode==='claim' && !calls.some(c=>c.act==='10') ? 0:1};
      if (p==='cgi_farm_seedhb' && b.act===10)return {ecode:0,pkg:[{id:101,num:1}]};
      if (p==='cgi_farm_seedhb' && b.act===11)return {ecode:0,seedList:[{id:101,itemId:99,buyTimes:mode==='limit'?1:0,buyTimesLimit:4,price:3}]};
      if (p==='cgi_farm_qzuan_query')return {ecode:0,balance:mode==='balance'?2:10};
    };
    for (const version of ['4.2.1','']) {
      const f=await compare({priorityPlanting:'jieqi',getJieQiSeed:true,purchaseJieQi:true,version:'unused-rule-version'},
        {stock:[seed(8)],reply,version});
      const purchases=f.calls.filter(c=>c.act==='12'), wallets=f.calls.filter(c=>c.path==='cgi_farm_qzuan_query');
      assert.equal(purchases.length,mode==='buy'?1:0);
      assert.equal(wallets.length,mode==='claim'?0:1);
      for (const c of [...purchases,...wallets]) assert.equal(c.version,version);
      for (const c of purchases) assert.equal(c.platform,'14');
      assert.equal(f.calls.filter(c=>c.act==='10').length,mode==='claim'?1:0);
    }
  }
});
test('quarter overrides default and interval is exclusive',async()=>{
  for(const mode of ['stage','time']) {
    const f=await compare({fertilizeMode:mode,toolId:2,toolId_0_0:1,fertilizeToolId:30},
      {lands:[growing],stock:[{tId:1,amount:3},org]});
    assert.equal(f.calls.at(-1).tId,mode==='stage'?'1':'30');
  }
});
test('second season weekday and season opening date',async()=>{
  for(const [rule,l] of [[{instantCooked:true},{...growing,a:101}],
    [{instantCookedTwo:true,instantCookedTwoDate:[weekday]},{...growing,j:1}],
    [{instantCookedTwo:true,instantCookedTwoDate:[]},{...growing,j:1}]]) await compare(rule,{lands:[l]});
});
test('upgrade probe-confirm order for all tiers, reclaim needs sufficient coins',async()=>{
  const routes=Object.keys({cgi_farm_reclaimpay:0,cgi_farm_upgrade:0,cgi_farm_upgrade_black:0,
    cgi_farm_upgrade_gold_land:0,cgi_farm_upgrade_zi:0,cgi_farm_upgrade_lan:0,cgi_farm_upgrade_newblack:0});
  for(const money of [100,1001]){
    const f=await compare({upgradeTheLand:routes},{reply:(path,args)=>routes.includes(path)
      ? {ecode:0,money,placeid:args.act==='reclaim'?2:1,place:args.confirm?3:2}:undefined});
    assert.equal(f.calls.filter(c=>c.act==='reclaim').length,money<=1000?1:0);
    assert.equal(f.calls.filter(c=>c.confirm==='1').length,6);
  }
});
test('show, individual and batch actions on ordinary and time land',async()=>{
  const lands=[{...growing,landid:2},{...empty,landid:7},{...growing,b:6,landid:8}];
  for(const time of [false,true])for(const action of ['dig','ripe'])for(const land of [undefined,time?2:1]) {
    await compare({},{lands},{action,time,land});
  }
  const {res,expected}=await compare({},{lands},{action:'show'});
  assert.deepEqual(res.rows.map(x=>[x.land,x.crop,x.seconds]),Array.from(expected.planting.tableData,x=>[x.lanId,x.cName,x.time]));
});
test('time land level 4 uses 0.8 growth multiplier',async()=>{
  await compare({},{lands:[{...growing,s:8,landid:4}]},{action:'ripe',time:true,land:4});
});
test('busy/50x retries stop after four reads or two upgrade probes',async()=>{
  for (const endpoint of ['cgi_farm_index','cgi_farm_upgrade']) {
    const f=await compare({upgradeTheLand:['cgi_farm_upgrade']},{reply:(p)=>p===endpoint?{__status__:503}:undefined});
    assert.equal(f.calls.filter(c=>c.path===endpoint).length,endpoint==='cgi_farm_index'?4:2);
    assert.equal(f.res.ok,false);
    assert.deepEqual(f.waits, endpoint==='cgi_farm_index'?[0,5,10,15]:[0,5]);
  }
});
test('plugin entry gates and dispatches original defaults',async()=>{
  const ctx={runLandPlant:async rule=>{assert.equal(rule.autoBuySeeds,true);return {ok:true,actions:3,wake:2,summary:'ok'}}};
  assert.equal((await runSharkPlugin('农场土地种植',{},ctx)).actions,0);
  assert.equal((await runSharkPlugin('农场土地种植',{planting:true},ctx)).actions,3);
});
test('delayed harvest uses the captured place without a second home or bag read',async()=>{
  const lands=[{...growing,b:6}],rule={...defaultRule,delayHarvest:10};
  const a=fixture({lands}), b=fixture({lands}), local=new LandPlantSession(), cache=new Map();
  let release;
  const host={cache,delay:s=>s===10?new Promise(r=>{release=r}):Promise.resolve()};
  await original(a,rule,undefined,host);
  assert.equal((await local.run(b.ctx,rule)).wake,20);
  assert.equal(b.callbacks.length,1);
  lands[0]={...lands[0],a:9};
  await original(a,rule,undefined,host); await local.run(b.ctx,rule);
  assert.equal(b.callbacks.length,1);
  await original(a,rule,{action:'show'},host);await local.run(b.ctx,rule,{action:'show'});
  assert.deepEqual(a.calls,b.calls);
  const mark=b.calls.length; release();await new Promise(r=>setImmediate(r));
  b.advance(10);await b.flush();
  assert.deepEqual(a.calls,b.calls);
  assert.deepEqual(b.calls.slice(mark).map(c=>[c.act,c.place]),[['harvest','0']]);
});
test('interval and glove caches survive consecutive snapshots',async()=>{
  const lands=[growing];const f=fixture({lands}),s=new LandPlantSession();
  const rule={...defaultRule,fertilizeMode:'time',fertilizeToolId:30,fertilizeInterval:1};
  await s.run(f.ctx,rule);await s.run(f.ctx,rule);f.advance(60);await s.run(f.ctx,rule);
  assert.equal(f.calls.filter(c=>c.act==='fertilize').length,2);
  lands[0]={...growing,b:6};
  const gloves={...defaultRule,gloveHarvest:[148],gloveHarvestDate:[weekday]};
  await s.run(f.ctx,gloves);await f.flush();await s.run(f.ctx,gloves);await f.flush();
  assert.equal(f.calls.filter(c=>c.path==='cgi_farm_virtualtool_exchange').length,1);
});
for (const [minutes, ttl] of [[0.5,30],[1,60],[7.5,450],[0,1800]]) {
  test('间隔施肥按原包登记时刻起算，主页慢读跨过截止点时立即生效 '+minutes, async()=>{
    const rule={...defaultRule,version:'test',fertilizeMode:'time',fertilizeToolId:30,fertilizeInterval:minutes};
    function slowFarm() {
      let slowWrite=true, slowHome=false;
      const f=fixture({lands:[growing],reply(path,params){
        if (params.act==='fertilize' && slowWrite) { slowWrite=false; f.advance(13); }
        if (path==='cgi_farm_index' && slowHome) { slowHome=false; f.advance(1); }
      }});
      return {...f,delayNextHome(){slowHome=true;}};
    }
    const a=slowFarm(), b=slowFarm(), cache=new Map(), deadlines=[];
    const host={cacheApi:{
      get(key){const row=cache.get(key); return row && a.ctx.now()<row.until ? row.value : undefined;},
      delete:key=>cache.delete(key),
      set(key,value,mode,seconds){
        const until=mode==='now' ? a.ctx.now()+seconds : Infinity;
        cache.set(key,{value,until});
        if (key.startsWith('timeFertilize_')) deadlines.push(until);
      },
    }};
    const session=new LandPlantSession();
    async function round() {
      await original(a,rule,undefined,host); await session.run(b.ctx,rule);
      assert.deepEqual(b.calls,a.calls);
      assert.equal(new Map(session.snapshot('offline').timers).get('time/0'),deadlines.at(-1));
      return b.calls.filter(c=>c.act==='fertilize').length;
    }
    assert.equal(await round(),1);
    assert.equal(deadlines[0],now+13+ttl);
    a.advance(ttl-1); b.advance(ttl-1);
    assert.equal(await round(),1);
    a.delayNextHome(); b.delayNextHome();
    assert.equal(await round(),2);
  });
}
for (const delay of [1,2]) for (const panel of [false,true]) {
  test('读地跨阶段按返回时刻选肥和显示倒计时 '+delay+'/'+panel,async()=>{
    function farm() {
      const f=fixture({lands:[{...growing,q:now-599}],stock:[org,{tId:1,amount:3}],
        reply(path){ if(path==='cgi_farm_index') f.advance(delay); }});
      return f;
    }
    const a=farm(), b=farm(), rule={...defaultRule,toolId_0_0:1,toolId_0_1:30};
    const command=panel ? {action:'show'} : undefined;
    const originalResult=await original(a,rule,command);
    const result=await new LandPlantSession().run(b.ctx,rule,command);
    assert.deepEqual(b.calls,a.calls);
    if (panel) {
      assert.equal(result.rows[0].seconds,originalResult.planting.tableData[0].time);
      assert.equal(result.rows[0].seconds,delay===1 ? 0 : 1199);
    } else assert.equal(b.calls.filter(c=>c.act==='fertilize')[0].tId,delay===1?'1':'30');
  });
}
test('同阶段回读原样作物时续记至阶段边界，跨过第一次施肥截止也不多发',async()=>{
  const a=fixture({lands:[growing]}),b=fixture({lands:[growing]});
  const rule={...defaultRule,toolId:30}, ordinaryCache=new Map();
  const config={...crop,growthStageSeconds:[7200,10800,14400,18000]};
  b.ctx.crop=()=>config;
  const host={crops:()=>[{name:crop.name,cropGrow:config.growthStageSeconds.join(','),nextText:'甲,乙,丙,丁'}],
    cacheApi:{
      get(k){const row=ordinaryCache.get(k);return row && row.until>a.ctx.now()?row.value:undefined;},
      set(k,value,mode,seconds){ordinaryCache.set(k,{value,until:mode==='now'?a.ctx.now()+seconds:Infinity});},
      delete:k=>ordinaryCache.delete(k),
    }};
  let session=new LandPlantSession();
  for(const elapsed of [0,100,3200]){
    a.advance(elapsed);b.advance(elapsed);
    await original(a,rule,undefined,host);await session.run(b.ctx,rule);
    assert.deepEqual(b.calls,a.calls);
    const state=session.snapshot('offline');
    const until=ordinaryCache.get('landid1-8-0-0').until;
    assert.equal(until,now+(elapsed===0?3300:6900));
    assert.equal(new Map(state.timers).get('0/8/0/0'),until);
    session=new LandPlantSession(state);
  }
  assert.equal(b.calls.filter(c=>c.act==='fertilize').length,1);
});
test('account authorization loss stops at failing request',async()=>{
  const f=fixture();let calls=0;
  const send=f.ctx.cgi.callShark;
  f.ctx.cgi.callShark=async(...args)=>++calls===2?{ok:false,authExpired:true,message:'失效'}:send(...args);
  const res=await new LandPlantSession().run(f.ctx,defaultRule);
  assert.equal(res.ok,false);assert.equal(res.authExpired,true);assert.equal(calls,2);
});

test('all ten quarter-stage slots select their own tool and missing slot falls back',async()=>{
  for (let j=0;j<2;j++) for(let index=0;index<5;index++) {
    const l={...growing,j,q:now-(index?crop.growthStageSeconds[index-1]+1:1)};
    const f=await compare({toolId:30,['toolId_'+j+'_'+index]:1},{lands:[l],stock:[org,{tId:1,amount:1}]});
    assert.equal(f.calls.at(-1).tId,'1');
  }
  const f=await compare({toolId:30},{lands:[growing]});
  assert.equal(f.calls.at(-1).tId,'30');
});
test('same seed is in previous and current terms; only the previous-only crop is dug',async()=>{
  const lands=[{...growing,a:8},{...growing,a:101}];
  let current=[8,101];
  const f=fixture({lands,reply:(path,b)=>path==='cgi_farm_seedhb' && b.act===9 ?
    {ecode:0,seedList:current.map(id=>({id})),endTime:now+86399,beginTime:now-86400*12}:undefined});
  const old=new LandPlantSession();
  await old.run(f.ctx,{...defaultRule,eradicate:true});
  const state=JSON.parse(JSON.stringify(old.snapshot('one')));
  current=[101,102];f.advance(86400);
  const reloaded=new LandPlantSession(state);
  await reloaded.run(f.ctx,{...defaultRule,eradicate:true});
  assert.deepEqual(f.calls.filter(c=>c.act==='scarify').map(c=>c.place),['0']);
});
test('failed planting leaves stock; failing weed breaks only that category',async()=>{
  const f=await compare({planting_rules:'1-2=8',operateLand:true,autoBuySeeds:false},
    {lands:[{...empty,f:3,g:1},empty],stock:[seed(8)],reply:(p,b,c)=>{
      if(b.act==='clearWeed')return {code:0,direction:'失败'};
      if(b.act==='planting' && c.filter(r=>r.act==='planting').length===1)return {code:0};
    }});
  assert.equal(f.calls.filter(c=>c.act==='clearWeed').length,1);
  assert.deepEqual(f.calls.filter(c=>c.act==='planting').map(c=>c.place),['0','1']);
});
test('busy reply can recover, HTTP 503 retries, ban interrupts further writes',async()=>{
  let count=0;
  const f=fixture();const base=f.ctx.cgi.callShark;
  f.ctx.cgi.callShark=async(...args)=>{
    if(++count===1)return {ok:false,data:null,httpStatus:503,message:'busy'};
    if(args[2].act==='planting')return {ok:false,data:null,banUntil:Date.now()+1000,message:'冷却'};
    return base(...args);
  };
  const res=await new LandPlantSession().run(f.ctx,{...defaultRule,planting_rules:'1=8'});
  assert.equal(count,6);assert.equal(res.ok,false);assert.deepEqual(f.waits,[0]);
});
test('newday, daily guard and stage suppression across serialization',async()=>{
  const f=fixture({lands:[{...growing,a:101}]});
  const s=new LandPlantSession();await s.run(f.ctx,{...defaultRule,instantCooked:true});
  const n=f.calls.filter(c=>c.act==='fertilize').length;assert(n>0);
  const restored=new LandPlantSession(JSON.parse(JSON.stringify(s.snapshot('id'))));
  await restored.run(f.ctx,{...defaultRule,instantCooked:true});
  assert.equal(f.calls.filter(c=>c.act==='fertilize').length,n);
  const t=fixture({lands:[growing]});const stage=new LandPlantSession();
  await stage.run(t.ctx,{...defaultRule,toolId:30});
  // This reduction reaches the next stage, so the original cooldown ends immediately.
  t.advance(1);
  const stop=fixture({lands:[{...growing,q:now-7300}],stock:[{tId:1,amount:5}]});
  await stage.run(stop.ctx,{...defaultRule,toolId:1});
  const next=new LandPlantSession(stage.snapshot('id'));
  await next.run(stop.ctx,{...defaultRule,toolId:1});
  assert.equal(stop.calls.filter(c=>c.act==='fertilize').length,2); // final stage is deliberately rechecked
});
test('real worker entry, SQLite cache, busy guard and config-off wake',async()=>{
  const { AccountWorker }=await import('../src/workers/scheduler.ts');
  const { CgiClient }=await import('../src/qq/cgi.ts');
  const { openDb,loadOptions }=await import('../src/db.ts');
  const { emptyLandPlantCache }=await import('../src/shark/landPlant.ts');
  const { FARM_DEFAULTS,RANCH_DEFAULTS,GLOBAL_DEFAULTS }=await import('../src/config.ts');
  const { mkdtempSync }=await import('node:fs');const {tmpdir}=await import('node:os');const {join}=await import('node:path');
  const database=openDb(mkdtempSync(join(tmpdir(),'qq-land06-')));
  try {
    const id='农场土地种植_戒_1_6_3',saved={[id]:{enabled:true,rule:{planting:true,delayHarvest:3}}};
    const session={qq:'offline',uId:'local',loggedIn:true,now:()=>now*1000,gtk:()=>'',hasCredentials:()=>true,authMode:()=>'oauth'};
    const client=new CgiClient(session), f=fixture({lands:[{...growing,b:6}]});
    let release,entered;
    const inside=new Promise(r=>entered=r),hold=new Promise(r=>release=r);
    client.callShark=async(...args)=>{if(args[1]==='cgi_farm_index'){entered();await hold;}return f.ctx.cgi.callShark(...args);};
    const logs={push(){}};
    const worker=new AccountWorker(301,session,client,{crop:()=>crop},logs,FARM_DEFAULTS,RANCH_DEFAULTS,GLOBAL_DEFAULTS,
      undefined,undefined,()=>saved);
    worker.workGate=()=>()=>true;worker.canWork=()=>true;
    const round=worker.runSharkPluginNow(id);
    await inside;
    assert.equal((await worker.runLandPlant({},true,{action:'dig'})).actions,0);
    release();assert.equal((await round).ok,true);
    const cache=loadOptions(301,'sharkLandPlantCache',emptyLandPlantCache);
    assert.equal(cache.owner,'offline/local');assert.equal(cache.delayed.length,1);assert.deepEqual(cache.season.seedList,[{id:101}]);
    const count=f.calls.length;
    await worker.checkLandPlant();assert.equal(f.calls.length,count);
    saved[id].enabled=false;worker.onSharkConfigChanged(id,true);
    await worker.checkLandPlant();assert.equal(f.calls.length,count);
  } finally {database.close();}
});

test('rules form, embedded author image and all manifest defaults match the shipped resources', async()=>{
  const JSON5=(await import('json5')).default;
  const {sharkPluginById}=await import('../src/shark/catalog.ts');
  const {resolveStoredSharkRule}=await import('../src/shark/engine.ts');
  const pkg=sharkPluginById('农场土地种植'),manifest=JSON5.parse(readFileSync(new URL('shark.json5',root),'utf8'));
  assert.equal(pkg.restart,manifest.restart);
  assert.deepEqual(pkg.defaultRule,manifest['default-rule']);
  const resolved=resolveStoredSharkRule(pkg);
  assert.equal(resolved.fertilizeMode,'stage');assert.equal(resolved.fertilizeInterval,30);
  assert.equal(resolved.planting,undefined);
  const vue=readFileSync(new URL('rule.vue',root),'utf8');
  const controls=new Set([...vue.matchAll(/v-model="shark.rule\.(\w+)"/g)].map(m=>m[1]));
  assert.equal(controls.size,33);
  assert.deepEqual(readFileSync(new URL('../../frontend/public/shark-land-plant-author.png',import.meta.url)),
    Buffer.from(vue.match(/data:image\/png;base64,([A-Za-z0-9+/=]+)/)[1],'base64'));
});
test('seed shop does not spend on missing currency data or a full offer',async()=>{
  for(const wallet of [{ecode:0},{ecode:-1,balance:100},{ecode:0,balance:100}]) {
    const f=fixture({stock:[seed(8)],reply:(p,b)=>p==='cgi_farm_qzuan_query'?wallet:
      p==='cgi_farm_seedhb' && b.act===11?{ecode:0,seedList:[{id:101,itemId:45,price:1,buyTimes:1,buyTimesLimit:1}]}:undefined});
    await new LandPlantSession().run(f.ctx,{...defaultRule,priorityPlanting:'jieqi',purchaseJieQi:true,purchaseJieQiLimit:5});
    assert(!f.calls.some(c=>c.act==='12' || c.act==='buySeed'));
  }
});
test('season and glove inner retries retain their original home and bag until the outer cycle finishes',async()=>{
  function changedFarm(){
    const attempts=new Map();
    return fixture({reply(path){
      const count=(attempts.get(path)??0)+1;
      attempts.set(path,count);
      if (path==='cgi_farm_index') return {farmlandStatus:[count===1?empty:growing],user:{money:0}};
      if (path==='cgi_farm_getuserseed') return count===1?[seed(8)]:[];
      if (['cgi_farm_seedhb','cgi_farm_get_virtualtools'].includes(path) && count<=2) return {ecode:-1};
    }});
  }
  const a=changedFarm(), b=changedFarm(), session=new LandPlantSession();
  const rule={...defaultRule,gloveHarvest:[148],gloveHarvestDate:[weekday],planting_rules:'1=8'};
  await original(a,rule,undefined,{delay:async seconds=>{a.waits.push(seconds);a.advance(seconds);}});
  for(const wait of [30,30,10,10]){
    const r=await session.run(b.ctx,rule);
    assert.equal(r.wake,wait);
    b.advance(wait);
  }
  await session.run(b.ctx,rule);
  assert.deepEqual(a.waits.filter(seconds=>seconds>0).slice(0,4),[30,30,10,10]);
  assert.deepEqual(b.calls,a.calls);
  assert.equal(b.calls.filter(c=>c.act==='planting').length,1);
  await session.run(b.ctx,rule);
  assert.equal(b.calls.filter(c=>c.path==='cgi_farm_index').length,2);
  assert.equal(b.calls.filter(c=>c.act==='planting').length,1);
});
test('ten-second glove retry, empty bag two-second wake, seasonal stockout ten-minute wake', async()=>{
  const glove=fixture({reply:p=>p==='cgi_farm_get_virtualtools'?{ecode:-1}:undefined});
  assert.equal((await new LandPlantSession().run(glove.ctx,{...defaultRule,gloveHarvest:[85],gloveHarvestDate:[weekday]})).wake,10);
  assert.equal((await new LandPlantSession().run(fixture({stock:[]}).ctx,defaultRule)).wake,2);
  assert.equal((await new LandPlantSession().run(fixture({stock:[seed(8)]}).ctx,{...defaultRule,priorityPlanting:'jieqi'})).wake,600);
});

test('missing glove list aborts the original round; empty list allows ordinary harvest',async()=>{
  const rule={...defaultRule,gloveHarvest:[148],gloveHarvestDate:[weekday]};
  for(const list of [undefined,null,{},[]]){
    const opts={lands:[{...growing,b:6},growing],reply:path=>
      path==='cgi_farm_get_virtualtools'?{ecode:0,virtualtool:list}:undefined};
    const a=fixture(opts), b=fixture(opts);
    await original(a,rule);
    const result=await new LandPlantSession().run(b.ctx,rule);
    assert.deepEqual(b.calls,a.calls);
    assert.equal(result.wake,a.waits.at(-1));
    assert.equal(result.wake,Array.isArray(list)?2:300);
    assert.equal(b.calls.filter(c=>c.act==='harvest').length,Array.isArray(list)?1:0);
  }
});
test('glove lookup follows the first saved ID and preserves the original form value',async()=>{
  for(const [selection,id,expectedUse] of [
    [['0148'],148,true],[[148],'148',true],[['0148'],'148',false],
    [[902,148],902,true],[[902,148],148,false],[[],148,false],
  ]){
    const rule={gloveHarvest:selection,gloveHarvestDate:[weekday]};
    const f=await compare(rule,{lands:[{...growing,b:6}],reply:path=>
      path==='cgi_farm_get_virtualtools'?{ecode:0,virtualtool:[{id,num:'1'}]}:undefined});
    assert.equal(f.calls.filter(c=>c.path==='cgi_farm_get_virtualtools').length,selection.length?1:0);
    assert.deepEqual(f.calls.filter(c=>c.path==='cgi_farm_virtualtool_exchange').map(c=>c.id),
      expectedUse?[String(selection[0])]:[]);
  }
});
test('no glove inventory falls back to normal harvest; unknown expiry never reserves a tool',async()=>{
  const f=await compare({gloveHarvest:[85],gloveHarvestDate:[weekday]},{
    lands:[{...growing,b:6},growing],reply:p=>p==='cgi_farm_get_virtualtools'?{ecode:0,virtualtool:[]}:undefined});
  assert.equal(f.calls.filter(c=>c.act==='harvest').length,1);
  assert(!f.calls.some(c=>c.path==='cgi_farm_virtualtool_exchange'));
});
test('non-final stage cooldown survives process reload; exact planting instant matches the source',async()=>{
  const f=fixture({lands:[growing],stock:[{tId:1,amount:4}]});
  f.ctx.crop=()=>({...crop,growthStageSeconds:[7200,10800,14400,18000]});
  const s=new LandPlantSession();
  await s.run(f.ctx,{...defaultRule,toolId:1});
  await new LandPlantSession(s.snapshot('id')).run(f.ctx,{...defaultRule,toolId:1});
  assert.equal(f.calls.filter(c=>c.act==='fertilize').length,1);
  await compare({},{lands:[{...growing,q:now}]},{action:'ripe'});
});

test('missing crop warehouse is only a dependency of sorted plans',async()=>{
  for(const [rule,stock,expected] of [
    [{planting_rules:'1=8'},[seed(8)],'planting'],
    [{planting_rules:'1=8'},[seed(9)],'planting'],
    [{planting_rules:'1=#1'},[seed(8)],'planting'],
    [{planting_rules:'1=#6'},[seed(101)],'planting'],
    [{priorityPlanting:'back_ids'},[seed(8)],'planting'],
    [{priorityPlanting:'jieqi'},[seed(101)],'planting'],
    [{priorityPlanting:'ysj_ids',priorityMissingFruit:true},[seed(8)],undefined],
    [{planting_rules:'1=#8'},[seed(8)],undefined],
    [{planting_rules:'1=#2'},[seed(8)],undefined],
    [{},[seed(8)],undefined],
  ]) {
    const f=await compare(rule,{stock,reply:p=>p==='cgi_farm_getusercrop'?{}:undefined});
    assert.equal(f.calls.find(c=>c.act==='planting')?.act,expected);
    if(!expected && Object.keys(rule).length) {assert.equal(f.res.wake,300);assert.equal(f.res.ok,false);}
  }
});
test('missing crop configuration aborts at the same point in automatic and panel actions',async()=>{
  for(const mode of ['show','ripe','timeRipe','dig','grow','instant','buy','plant','harvest']){
    const manual=['show','ripe','timeRipe','dig'].includes(mode);
    const command=manual?{action:mode==='timeRipe'?'ripe':mode,time:mode==='timeRipe'}:undefined;
    const land={...growing,landid:2,...(mode==='plant'||mode==='buy'?empty:mode==='harvest'?{b:6}:{})};
    const opts={lands:[land,{...growing,b:6,landid:3}],stock:mode==='buy'?[org]:[seed(8),org]};
    const a=fixture(opts),b=fixture(opts); b.ctx.crop=()=>undefined;
    const rule={...defaultRule,planting_rules:'1=8',instantCookedTwo:mode==='instant',instantCookedTwoDate:[weekday]};
    if(mode==='instant')land.j=1;
    const run=original(a,rule,command,{crops:()=>[]});
    if(manual && mode!=='dig') await assert.rejects(run); else await run;
    const res=await new LandPlantSession().run(b.ctx,rule,command);
    assert.deepEqual(b.calls,a.calls,mode);
    assert.equal(res.ok,mode==='dig',mode);
    if(mode!=='dig' && !manual){assert.equal(res.wake,300);assert.equal(a.waits.at(-1),300);}
    if(mode==='show')assert.equal(res.rows,undefined);
  }
});
test('ordinary and time panel handlers: fresh reads on reopen, no writes on missing growth, restore on later read',async()=>{
  const f=fixture({lands:[{...growing,landid:3}]}),s=new LandPlantSession();
  f.ctx.crop=()=>({...crop,growthStageSeconds:undefined});
  for(const action of ['show','show','ripe','ripe']) {
    const r=await s.run(f.ctx,{}, {action,time:action==='ripe'});
    assert.equal(r.ok,false);assert.equal(r.refreshPanel,undefined);
  }
  f.ctx.crop=()=>crop;
  const r=await s.run(f.ctx,{}, {action:'show'});
  assert.equal(r.rows.length,1);
  assert.deepEqual(f.calls.map(c=>c.act),['run','run','index','getUserSeed','index','getUserSeed','run']);
});
test('restart restores at most a per-place TTL, never executes an old closure',async()=>{
  const f=fixture({lands:[{...growing,b:6}]}),rule={...defaultRule,delayHarvest:7};
  const originalSession=new LandPlantSession();
  await originalSession.run(f.ctx,rule);
  const disk=JSON.parse(JSON.stringify(originalSession.snapshot('id')));f.callbacks.length=0;
  const restarted=new LandPlantSession(disk);
  f.advance(2);await restarted.run(f.ctx,rule);assert.equal(f.callbacks.length,0);
  f.advance(5);await restarted.run(f.ctx,rule);assert.equal(f.callbacks.length,1);
  assert(!f.calls.some(c=>c.act==='harvest'));f.advance(7);await f.flush();
  assert.equal(f.calls.filter(c=>c.act==='harvest').length,1);
});
test('two pending glove rounds use the captured batch twice but consume one glove',async()=>{
  const opts={lands:[{...growing,b:6}],reply:path=>path==='cgi_farm_virtualtool_exchange'?{ecode:'0',stamp:160}:undefined};
  const a=fixture(opts),b=fixture(opts),s=new LandPlantSession();
  const rule={...defaultRule,gloveHarvest:[148],gloveHarvestDate:[weekday],delayHarvest:7};
  const cache=new Map(),releases=[],host={cache,delay:sec=>sec===7?new Promise(r=>releases.push(r)):Promise.resolve()};
  for(let i=0;i<2;i++){await original(a,rule,undefined,host);assert.equal((await s.run(b.ctx,rule)).wake,11);}
  const mark=b.calls.length;assert.equal(b.callbacks.length,2);assert.equal(releases.length,2);
  for(const release of releases){release();await new Promise(r=>setImmediate(r));}
  b.advance(7);await b.flush();
  assert.deepEqual(a.calls,b.calls);
  assert.deepEqual(b.calls.slice(mark).map(c=>c.act??c.path),['cgi_farm_virtualtool_exchange','harvest','harvest']);
});

test('worker delayed dispatch, panel reopen, stop and restart on the same SQLite cache',async t=>{
  const {AccountWorker}=await import('../src/workers/scheduler.ts');
  const {CgiClient}=await import('../src/qq/cgi.ts');
  const {openDb}=await import('../src/db.ts');
  const {FARM_DEFAULTS,RANCH_DEFAULTS,GLOBAL_DEFAULTS}=await import('../src/config.ts');
  const {mkdtempSync}=await import('node:fs');
  const {tmpdir}=await import('node:os');
  const {join}=await import('node:path');
  const db=openDb(mkdtempSync(join(tmpdir(),'land06-defer-')));
  t.after(()=>db.close());
  t.mock.timers.enable({apis:['Date','setTimeout'],now:now*1000});
  const flush=()=>new Promise(r=>setImmediate(r));
  const tick=async ms=>{t.mock.timers.tick(ms); await flush();};
  const f=fixture({lands:[{...growing,b:6}]}), rule={...defaultRule,delayHarvest:5};
  const make=()=>{
    const session={qq:'offline',uId:'local',loggedIn:true,now:()=>Date.now(),gtk:()=>'',hasCredentials:()=>true,authMode:()=>'oauth'};
    const client=new CgiClient(session);client.callShark=f.ctx.cgi.callShark;
    const worker=new AccountWorker(306,session,client,{crop:()=>crop},{push(){}},FARM_DEFAULTS,RANCH_DEFAULTS,GLOBAL_DEFAULTS);
    worker.workGate=()=>()=>true;
    return worker;
  };
  const round=async worker=>{
    const p=worker.runLandPlant(rule,true);
    await flush(); await tick(1000); return p;
  };
  const active=make();assert.equal((await round(active)).wake,15);
  for(let i=0;i<2;i++)await active.runLandPlant({},true,{action:'show'});
  const mark=f.calls.length;
  await tick(4000);
  assert.deepEqual(f.calls.slice(mark).map(c=>[c.act,c.place]),[['harvest','0']]);
  await round(active);active.stop('farm');
  const afterStop=f.calls.length;
  const restarted=make();
  assert.equal((await restarted.runLandPlant(rule,true)).wake,1800);
  assert(!f.calls.slice(afterStop).some(c=>c.act==='harvest'));
  const beforeExpiry=f.calls.length;
  await tick(4000);assert.equal(f.calls.length,beforeExpiry);
  assert.equal((await round(restarted)).wake,15);
  await tick(4000);
  assert.deepEqual(f.calls.slice(beforeExpiry).map(c=>c.act),['run','getUserSeed','harvest']);
  restarted.stop('farm');
});

for (const time of [false,true]) {
  test('organic fertilizer inventory selection and debits match package '+(time?'time land':'ordinary land'),async()=>{
    const fast={tId:31,tName:'高速有机化肥',amount:1};
    const fastest={tId:33,tName:'飞速有机化肥',amount:4};
    for (const [stock,ack,expected] of [
      [[fastest,fast,{...org,amount:1}],{ecode:0},[30,31,33,33]],
      [[fastest,{tId:32,tName:'极速有机化肥',amount:1}],{ecode:'0'},[32,33,33,33]],
      [[{...org,tName:'普通化肥'},{...fast,tId:'31'},fastest],{ecode:0},[33,33,33,33]],
      [[org,{...org,amount:0},fast],{ecode:0},[31]],
      [[org,{...org,amount:1},fast],{ecode:0},[30,30,30,30]],
      [[{...org,amount:1},fast],{code:1},[30,30,30,30]],
      [[{...org,amount:1},fast],{ecode:-9},[30,30,30,30]],
      [[{...org,amount:1},fast],{ecode:'-9'},[30,30,30,30]],
    ]) {
      const res=await compare({},{lands:[{...growing,landid:4}],stock,
        reply:(path,params)=>params.act==='fertilize'?ack:undefined},{action:'ripe',time});
      assert.deepEqual(res.calls.filter(c=>c.act==='fertilize').map(c=>Number(c.toolid??c.tId)),expected);
    }
    const cmd={action:'ripe',time};
    const uncertain=await compare({}, {lands:[{...growing,landid:4}],stock:[org],
      reply:(path,params)=>params.act==='fertilize'?{}:undefined},cmd);
    assert.equal(uncertain.calls.filter(c=>c.act==='fertilize').length,4);
    const stages=[10800,14400];
    for (const [stock,expected] of [
      [[{...org,amount:3},fastest],[33]],
      [[{...org,amount:3},fast],[30,30,30]],
      [[{...org,amount:2},fast],[]],
    ]) {
      const opts={lands:[{...growing,landid:4}],stock};
      const a=fixture(opts),b=fixture(opts);
      b.ctx.crop=()=>({...crop,growthStageSeconds:stages});
      await original(a,{},cmd,{crops:()=>[{cropGrow:stages.join(',')}]});
      await new LandPlantSession().run(b.ctx,{},cmd);
      assert.deepEqual(b.calls,a.calls);
      assert.deepEqual(b.calls.filter(c=>c.act==='fertilize').map(c=>Number(c.toolid??c.tId)),expected);
    }
  });
}

test('missing fertilizer bag aborts the first growing plot, empty bag continues through the batch',async()=>{
  for(const time of [false,true]) for(const bag of [{},[]]) {
    const opts={lands:[{...growing,landid:1},{...growing,landid:2}],reply:p=>p==='cgi_farm_getuserseed'?bag:undefined};
    const a=fixture(opts),b=fixture(opts),cmd={action:'ripe',time};
    const pack=original(a,{},cmd);
    if(Array.isArray(bag))await pack;else await assert.rejects(pack);
    const res=await new LandPlantSession().run(b.ctx,{},cmd);
    assert.deepEqual(b.calls,a.calls);
    assert.equal(Boolean(res.refreshPanel),Array.isArray(bag));
  }
});

test('missing stage text: main and show stop, manual organic fertilizer only needs growth times',async()=>{
  const opts={lands:[growing]}, c={name:'豌豆',cropGrow:crop.growthStageSeconds.join(','),harvestNum:2};
  for(const cmd of [undefined,{action:'show'},{action:'ripe'}]){
    const a=fixture(opts),b=fixture(opts);b.ctx.crop=()=>({...crop,stageTexts:undefined});
    const pack=original(a,defaultRule,cmd,{crops:()=>[c]});
    if(cmd?.action==='show')await assert.rejects(pack);else await pack;
    const res=await new LandPlantSession().run(b.ctx,defaultRule,cmd);
    assert.deepEqual(b.calls,a.calls);
    assert.equal(res.ok,cmd?.action==='ripe');
    if(!cmd)assert.equal(a.waits.at(-1),res.wake);
  }
});
const landPluginId = '农场土地种植_戒_1_6_3';
const newdayAt = Date.parse('2026-12-10T00:00:01.000+08:00');
async function newdayWorker(t, { rule, lands, start = newdayAt-5000, reply, enabled = true, stock, playerVersion = '' }) {
  const {AccountWorker} = await import('../src/workers/scheduler.ts');
  const {CgiClient} = await import('../src/qq/cgi.ts');
  const {openDb} = await import('../src/db.ts');
  const {FARM_DEFAULTS,RANCH_DEFAULTS,GLOBAL_DEFAULTS} = await import('../src/config.ts');
  const {mkdtempSync} = await import('node:fs');
  const {tmpdir} = await import('node:os');
  const {join} = await import('node:path');
  const db = openDb(mkdtempSync(join(tmpdir(),'land06-newday-')));
  const f = fixture({lands, reply, stock});
  t.mock.timers.enable({apis:['Date','setTimeout'], now:start});
  // Deliberately keep the farm server in another business day.
  const session = {qq:'offline',uId:'local',loggedIn:true,now:Date.now,farmNow:()=>now*1000,
    farmClientVersion:playerVersion,gtk:()=>' ',hasCredentials:()=>true,authMode:()=>'oauth'};
  const client = new CgiClient(session);
  client.callShark = f.ctx.cgi.callShark;
  const saved = {[landPluginId]:{enabled, rule:{...defaultRule,...rule}}};
  function makeWorker() {
    const w = new AccountWorker(308,session,client,{crop:()=>crop},{push(){}},FARM_DEFAULTS,RANCH_DEFAULTS,GLOBAL_DEFAULTS,
      undefined,undefined,()=>saved);
    w.workGate = ()=>()=>true;
    w.canWork = ()=>true;
    return w;
  }
  const worker = makeWorker();
  t.after(()=>{worker.stop('farm'); db.close();});
  const flush = ()=>new Promise(r=>setImmediate(r));
  const advance = async ms=>{t.mock.timers.tick(ms);await flush();};
  return { worker, makeWorker, saved, calls:f.calls, client, advance, flush };
}

for (const playerVersion of ['4.2.1','']) {
  test('worker uses the account version for seasonal wallet and purchase '+JSON.stringify(playerVersion),async t=>{
    const {worker,calls}=await newdayWorker(t,{
      lands:[empty],stock:[seed(8)],playerVersion,
      rule:{priorityPlanting:'jieqi',purchaseJieQi:true,version:'unused-rule-version'},
      reply(path,params){
        if(path==='cgi_farm_seedhb' && params.act===11)
          return {ecode:0,seedList:[{id:101,itemId:99,buyTimes:0,buyTimesLimit:4,price:3}]};
        if(path==='cgi_farm_qzuan_query') return {ecode:0,balance:10};
      },
    });
    await worker.runSharkPluginNow(landPluginId);
    assert.deepEqual(calls.filter(c=>c.path==='cgi_farm_qzuan_query').map(c=>c.version),[playerVersion]);
    assert.deepEqual(calls.filter(c=>c.act==='12').map(c=>[c.version,c.platform]),[[playerVersion,'14']]);
  });
}

test('newday ordinary heartbeat reloads exactly once; startup gate and business retries use separate clocks',async t=>{
  const {worker,calls,advance}=await newdayWorker(t,{lands:[empty],rule:{planting_rules:'1=#8',autoBuySeeds:false}});
  await worker.checkLandPlant();
  assert.equal(worker.sharkRestartAt.get(landPluginId),newdayAt);
  assert.deepEqual(calls,[]);
  await advance(999);await worker.checkLandPlant();assert.deepEqual(calls,[]);
  await advance(1);await worker.checkLandPlant();
  const first=worker.landPlant, mark=calls.length, oldBusinessWake=worker.landPlantDue;
  assert(first instanceof LandPlantSession);
  assert.equal(calls.filter(c=>c.path==='act_ios_dingdan').length,1);
  assert(oldBusinessWake>newdayAt);
  await advance(newdayAt-Date.now()-1);await worker.checkLandPlant();
  assert.equal(worker.landPlant,first);assert.equal(calls.length,mark);
  await advance(1);await worker.checkLandPlant();
  const second=worker.landPlant;
  assert(second instanceof LandPlantSession);assert.notEqual(second,first);
  assert.equal(worker.sharkRestartAt.get(landPluginId),newdayAt+86400000);
  assert.equal(worker.landPlantDue,newdayAt+1000);
  await worker.checkLandPlant();assert.equal(worker.landPlant,second);assert.equal(calls.length,mark);
  await advance(999);await worker.checkLandPlant();assert.equal(calls.length,mark);
  await advance(1);await worker.checkLandPlant();
  assert.equal(worker.landPlant,second);
  assert.deepEqual(calls.slice(mark).map(c=>c.path),
    ['cgi_farm_index','cgi_farm_getuserseed','cgi_farm_getusercrop','act_ios_dingdan']);
  // Volatile house level was rebuilt, but same-server-day seasonal cache survived.
  assert.equal(calls.filter(c=>c.act==='9').length,1);
});

test('enabled panel-only host reloads through the real panel without starting main; disabled plugin has no deadline',async t=>{
  const {worker,saved,calls,advance}=await newdayWorker(t,{lands:[empty],enabled:false,rule:{planting:false}});
  await worker.checkLandPlant();assert.equal(worker.sharkRestartAt.has(landPluginId),false);
  saved[landPluginId].enabled=true;worker.onSharkConfigChanged(landPluginId,true);
  const panel=()=>worker.runLandPlant({},true,{action:'show'});
  await panel();const first=worker.landPlant;
  assert.equal(worker.sharkRestartAt.get(landPluginId),newdayAt);
  await advance(newdayAt-Date.now()-1);await panel();assert.equal(worker.landPlant,first);
  await advance(1);await panel();const second=worker.landPlant;assert.notEqual(first,second);
  await panel();await worker.checkLandPlant();await advance(1000);await worker.checkLandPlant();
  assert.equal(worker.landPlant,second);
  assert.deepEqual(calls.map(c=>c.act),['run','run','run','run']);
});

test('newday retires waiting callbacks and preserves per-place TTL without replaying an old harvest',async t=>{
  const {worker,calls,advance,flush}=await newdayWorker(t,{lands:[{...growing,b:6}],rule:{delayHarvest:12}});
  await worker.checkLandPlant();await advance(1000);
  const old=worker.checkLandPlant();await flush();await advance(1000);await old;
  const before=worker.landPlant.snapshot('offline/local');
  assert.equal(before.delayed.length,1);assert.equal(worker.landPlantCallbacks.size,1);
  await advance(newdayAt-Date.now());await worker.checkLandPlant();
  assert.equal(worker.landPlantCallbacks.size,0);assert.deepEqual(worker.landPlant.snapshot('offline/local'),before);
  await advance(1000);await worker.checkLandPlant();await advance(12000);
  assert(!calls.some(c=>c.act==='harvest'));
});

test('6.2.7 跨日装载只恢复已交接的普通地和手套缓存，绝对到期不顺延', {
  skip: !process.env.SHARK_627_PLAYER_SAMPLE,
}, async () => {
  const boundary = newdayAt / 1000;
  const registeredAt = boundary - 12;
  const delayHarvest = 30;
  const rule = { ...defaultRule, delayHarvest };
  const useProps = logic.find(row => row.name === 'useProps').source;
  const cacheApi = ({ shark }) => ({ get: key => shark.getCache(key), set: (...args) => shark.setCache(...args),
    delete: key => shark.deleteCache(key) });
  const ordinary = host => {
    const { shark } = host;
    const game = fixture({ lands: [{ ...growing, b: 6 }] });
    game.ctx.now = () => shark.timestamp;
    const done = original(game, rule, undefined, { cacheApi: cacheApi(host),
      delay: seconds => seconds === delayHarvest ? shark.delayCall(seconds) : Promise.resolve() });
    return { game, done };
  };
  function glove(host, writes) {
    return vm.runInNewContext(useProps + '\nuseProps(148)', {
      props: { virtualtool: [{ id: 148, name: '青铜手套' }] }, cache: cacheApi(host),
      logger: { log() {}, error() {} }, player: { uin: 'offline', uid: 'local' },
      actpost: (_retry, _name, path, params) => {
        writes.push([path, params.id]);
        return { ecode: 0, stamp: 160 };
      },
    });
  }

  const before = originalCacheInstance(registeredAt);
  await ordinary(before).done;
  assert.equal(before.shark.timers.size, 1);
  const originalGloveWrites = [];
  await glove(before, originalGloveWrites);
  assert.equal(originalGloveWrites.length, 1);
  const unpublished = before.at(registeredAt + 10);
  const published = before.at(registeredAt + 11);
  assert.equal(unpublished, undefined);
  assert.equal(published.delayHarvest1.expired, registeredAt + 30);
  assert.equal(published.props148.expired, registeredAt + 150);

  for (const [snapshot, retained] of [[unpublished, false], [published, true]]) {
    const restored = originalCacheInstance(boundary, structuredClone(snapshot ?? {}));
    assert.equal(restored.shark.timers.size, 0);
    assert.equal(restored.shark.getCache('delayHarvest1'), retained ? true : undefined);
    assert.equal(restored.shark.getCache('props148'), retained ? true : undefined);

    const next = ordinary(restored);
    await next.done;
    assert.equal(restored.shark.timers.size, retained ? 0 : 1);
    assert.equal(next.game.calls.some(call => call.act === 'harvest'), false);
    if (retained) {
      const writes = [];
      await glove(restored, writes);
      assert.deepEqual(writes, []);
      restored.at(registeredAt + 30);
      assert.equal(restored.shark.getCache('delayHarvest1'), undefined);
      assert.equal(restored.shark.getCache('props148'), true);
      await ordinary(restored).done;
      assert.equal(restored.shark.timers.size, 1);
      assert.equal(restored.shark.cacheObj.delayHarvest1.expired, registeredAt + 60);
    }
  }
});

test('newday waits for a dispatched glove write and its batch harvest before rebuilding',async t=>{
  const lands=[{...growing,b:6}];
  const {worker,calls,client,advance,flush}=await newdayWorker(t,{lands,rule:{gloveHarvest:[148],gloveHarvestDate:[weekday],delayHarvest:2}});
  let release;
  const hold=new Promise(r=>{release=r;});
  const send=client.callShark;
  client.callShark=async(...args)=>{
    const response=await send(...args);
    if(args[1]==='cgi_farm_virtualtool_exchange') await hold;
    if(args[2].act==='harvest') lands[0]=empty;
    return response;
  };
  await worker.checkLandPlant();await advance(1000);await worker.checkLandPlant();
  const first=worker.landPlant;
  await advance(2000);assert.equal(calls.at(-1).path,'cgi_farm_virtualtool_exchange');
  await advance(newdayAt-Date.now());await worker.checkLandPlant();
  assert.equal(worker.landPlant,first);assert.equal(worker.sharkRestartAt.get(landPluginId),newdayAt);
  release();await flush();assert.equal(calls.at(-1).act,'harvest');
  await worker.checkLandPlant();assert.notEqual(worker.landPlant,first);
  assert(worker.landPlant.snapshot('offline/local').timers.some(([key])=>key==='prop148'));
  await advance(1000);await worker.checkLandPlant();
  assert.equal(calls.filter(c=>c.act==='harvest').length,1);
  assert.equal(calls.filter(c=>c.path==='cgi_farm_virtualtool_exchange').length,1);
});

test('newday manifest and package entry wait one second only on the planting branch',()=>{
  const manifest=readFileSync(new URL('shark.json5',root),'utf8');
  assert.match(manifest,/restart:\s*'newday'/);
  const bytes=read('main.jsc','47ff2a0df228b17e867c6350a05f553f7898005dcd5cd89e199c09289b46e1c6');
  const row=bytes.find(f=>f.moduleRoot),code=Buffer.from(row.code);
  assert.equal(row.offset,136);
  const module=readFunctions(readFileSync(new URL('main.jsc',root)));
  assert.deepEqual(module.imports.map(i=>i.name),['main','delay','player']);
  // get_var_ref_check player; get_field rule; get_field planting; if_false8 -> end.
  assert.equal(code[4],101);assert.equal(code.readUInt16LE(5),2);
  for(const [pc,key] of [[7,'rule'],[12,'planting']]){
    assert.equal(code[pc],65);assert.equal(module.atoms[code.readUInt32LE(pc+1)-module.firstAtom],key);
  }
  assert.deepEqual([...code.subarray(17)],[
    234,14, 101,1,0, 181,239,139,14, // delay(1), await, drop
    101,0,0, 238,139,14, 6,46,       // main(), await, drop, undefined, return_async
  ]);
});

test('business midnight expires the season cache without resetting the house cache or scheduling an extra round',async()=>{
  const f=fixture({lands:[empty]}),s=new LandPlantSession();
  const rule={...defaultRule,planting_rules:'1=#8',autoBuySeeds:false};
  f.advance((newdayAt-2000)/1000-now); // server 23:59:59
  const a=fixture({lands:[empty]});a.advance((newdayAt-2000)/1000-now);
  await original(a,rule);
  const r=await s.run(f.ctx,rule);
  assert.deepEqual(f.calls,a.calls);
  assert.equal(a.waits.at(-1),1800);assert.equal(r.wake,1800);
  const mark=f.calls.length;f.advance(1);
  await s.run(f.ctx,rule);
  assert.deepEqual(f.calls.slice(mark).map(c=>c.path),['cgi_farm_index','cgi_farm_seedhb','cgi_farm_getuserseed','cgi_farm_getusercrop']);
});

test('newday prevents an undispatched callback even when its timer fires before the overdue heartbeat',async t=>{
  const {worker,calls,advance,flush}=await newdayWorker(t,{lands:[{...growing,b:6}],rule:{delayHarvest:4}});
  await worker.checkLandPlant();await advance(1000);
  const old=worker.checkLandPlant();await flush();await advance(1000);await old;
  assert.equal(worker.landPlantCallbacks.size,1);
  await advance(newdayAt-Date.now()); // Runs the old delay timer before calling the heartbeat.
  assert.equal(worker.landPlantCallbacks.size,0);
  assert(!calls.some(c=>c.act==='harvest'));
  const generation=worker.landPlantRevision;
  await worker.checkLandPlant();await worker.checkLandPlant();
  assert.equal(worker.landPlantRevision,generation+1);
});

test('newday load at 00:00:00.999 selects the following date; a late resume rebuilds once',async t=>{
  const {worker,advance,calls}=await newdayWorker(t,{lands:[empty],start:newdayAt-1,rule:{planting:false}});
  await worker.checkLandPlant();
  const revision=worker.landPlantRevision;
  const next=newdayAt+86400000;
  assert.equal(worker.sharkRestartAt.get(landPluginId),next);
  await advance(1);await worker.checkLandPlant();
  assert.equal(worker.landPlantRevision,revision);
  worker.canWork=()=>false;
  await advance(2*86400000+3000);await worker.checkLandPlant();
  assert.equal(worker.sharkRestartAt.get(landPluginId),next);
  worker.canWork=()=>true;
  await worker.checkLandPlant();await worker.checkLandPlant();
  assert.equal(worker.landPlantRevision,revision+1);
  assert.equal(worker.sharkRestartAt.get(landPluginId),newdayAt+3*86400000);
  assert.deepEqual(calls,[]);
});

test('newday lets a dispatched ordinary planting settle and rereads land on the next startup',async t=>{
  const lands=[empty], rule={planting_rules:'1=8',autoBuySeeds:false};
  const {worker,client,calls,advance,flush}=await newdayWorker(t,{lands,rule});
  const send=client.callShark;
  let release;
  const hold=new Promise(r=>{release=r;});
  client.callShark=async(...args)=>{
    const reply=await send(...args);
    if(args[2].act==='planting'){await hold;lands[0]={...growing};}
    return reply;
  };
  await worker.checkLandPlant();await advance(1000);
  const pending=worker.checkLandPlant();await flush();
  const old=worker.landPlant;assert.equal(calls.at(-1).act,'planting');
  await advance(newdayAt-Date.now());await worker.checkLandPlant();
  assert.equal(worker.landPlant,old);assert.equal(worker.sharkRestartAt.get(landPluginId),newdayAt);
  release();await pending;await worker.checkLandPlant();
  assert.notEqual(worker.landPlant,old);
  const mark=calls.length;await advance(1000);await worker.checkLandPlant();
  assert.deepEqual(calls.slice(mark).map(c=>c.act),['run','getUserSeed']);
  assert.equal(calls.filter(c=>c.act==='planting').length,1);
});

for (const refreshed of [[seed(8),{...org,amount:1}],[],[{...org,amount:1}]]) {
  test('秒熟后的背包用于本轮后续种植及施肥 '+JSON.stringify(refreshed),async()=>{
    const result=await compare({instantCooked:true,planting_rules:'2=8',toolId:30},{
      lands:[{...growing,a:101},empty,growing],stock:[{...org,amount:50}],
      reply(path,params,calls){
        if(path==='cgi_farm_getuserseed' && calls.filter(c=>c.path===path).length===2) return refreshed;
      }
    });
    assert.equal(result.calls.filter(c=>c.act==='buySeed').length,refreshed.some(s=>s.cId===8)?0:1);
    assert(!result.calls.some(c=>c.place==='2' && c.act==='fertilize'));
  });
}
test('第二季未设日期与空名单分别退避和继续',async()=>{
  for (const dates of [undefined,null,[],[weekday]]) {
    const a=fixture({lands:[{...growing,j:1},empty]}),b=fixture({lands:[{...growing,j:1},empty]});
    const rule={...defaultRule,instantCookedTwo:true,instantCookedTwoDate:dates,planting_rules:'2=8'};
    await original(a,rule);
    const result=await new LandPlantSession().run(b.ctx,rule);
    assert.deepEqual(b.calls,a.calls);
    assert.equal(result.wake,a.waits.at(-1));
    assert.equal(result.wake,dates==null?300:2);
  }
});
test('生长地超过末段时仍执行间隔肥或阶段零配置',async()=>{
  for (const mode of ['time','stage']) {
    const f=await compare({fertilizeMode:mode,fertilizeToolId:'030',toolId_0_0:'030'},{
      lands:[{...growing,q:now-14401}],stock:[org]
    });
    assert.deepEqual(f.calls.filter(c=>c.act==='fertilize').map(c=>c.tId),['030']);
  }
});
test('同编号肥料按背包首条判断，旧工具成功后缺少减时配置则退避',async()=>{
  for (const [tool,stock] of [[30,[{...org,amount:0},org]],[901,[{tId:901,amount:1}]]]) {
    const a=fixture({lands:[growing],stock}),b=fixture({lands:[growing],stock});
    const rule={...defaultRule,toolId:tool};
    await original(a,rule);
    const result=await new LandPlantSession().run(b.ctx,rule);
    assert.deepEqual(b.calls,a.calls);
    assert.equal(result.wake,a.waits.at(-1));
    assert.equal(b.calls.filter(c=>c.act==='fertilize').length,tool===901?1:0);
  }
});
test('字符串状态的普通收铲、护理和购买成功回执按各自分支解析',async()=>{
  const f=await compare({operateLand:true,planting_rules:'3-4=8'},{
    lands:[{...growing,b:'6',h:'0',f:2},{...growing,b:'7'},empty,empty],stock:[seed(8)],
    reply(path,p){
      if (p.act==='planting'||p.act==='clearWeed') return {code:'1'};
      if (p.act==='buySeed') return {ecode:'0'};
    }
  });
  assert.deepEqual(f.calls.filter(c=>['clearWeed','water','harvest','scarify','planting','buySeed'].includes(c.act)).map(c=>c.act),
    ['clearWeed','clearWeed','harvest','scarify','planting','buySeed','planting']);
});
test('合法空背包和无名称种子、未知方案分别沿原包分支结束当轮',async()=>{
  for (const [priorityPlanting,stock] of [['back_ids',[]],['back_ids',[{...seed(8),cName:undefined}]],['旧方案',[seed(8)]]]) {
    const opts={lands:[empty,{...growing,b:6}],stock};
    const a=fixture(opts),b=fixture(opts),rule={...defaultRule,priorityPlanting};
    await original(a,rule);
    const result=await new LandPlantSession().run(b.ctx,rule);
    assert.deepEqual(b.calls,a.calls);
    assert.equal(result.wake,a.waits.at(-1));
    assert.equal(result.wake,stock.length?300:2);
  }
});

test('订单小屋种植按回包等级原值选种，缺少该等级方案时中止当轮', async () => {
  for (const setting of [{priorityPlanting:'xiaowu_ids'}, {planting_rules:'1=#8',priorityPlanting:'back_ids'}]) {
    for (const [lv, expected] of [[2,ids.xiaowu2_ids[0]], ['2',ids.xiaowu2_ids[0]], ['02',undefined],
      [0,ids.xiaowu6_ids[0]], ['0',undefined], [7,undefined]]) {
      const a=fixture({stock:[org],reply:path=>path==='act_ios_dingdan' ? {lv} : undefined});
      const b=fixture({stock:[org],reply:path=>path==='act_ios_dingdan' ? {lv} : undefined});
      const rule={...defaultRule,...setting};
      await original(a,rule);
      const result=await new LandPlantSession().run(b.ctx,rule);
      assert.deepEqual(b.calls,a.calls);
      assert.equal(b.calls.find(c=>c.act==='planting')?.cId,expected===undefined ? undefined : String(expected));
      assert.equal(result.wake,expected===undefined ? 300 : 2);
      assert.equal(result.wake,a.waits.at(-1));
    }
  }
});

test('背包首选遇到节气缓存跨日失效时按候选行续查，指定 #1 只读取一次', async () => {
  for (const specific of [false,true]) {
    function make() {
      const f=fixture({lands:[{...empty},{...empty}],stock:[org,seed(8),seed(99)],reply(path,p,calls) {
        if (p.act==='planting' && p.place===0) f.advance(86400);
        if (p.act===9) {
          const count=calls.filter(c=>c.act==='9').length;
          if (count===2) return {ecode:-1};
          return {ecode:0,seedList:[{id:101}],l_seed_ex:1};
        }
      }});
      return f;
    }
    const a=make(), b=make(), cache=new Map();
    const rule={...defaultRule,planting_rules:specific?'1=8|2=#1':'1=8',priorityPlanting:'back_ids'};
    await original(a,rule,undefined,{cacheApi:{
      get:key=>cache.get(key)?.expires>a.ctx.now() ? cache.get(key).value : undefined,
      set:(key,value)=>cache.set(key,{value,expires:a.ctx.now()+86400}), delete:key=>cache.delete(key),
    }});
    const result=await new LandPlantSession().run(b.ctx,rule);
    assert.deepEqual(b.calls,a.calls);
    assert.equal(b.calls.filter(c=>c.act==='9').length,specific?2:3);
    assert.deepEqual(b.calls.filter(c=>c.act==='planting').map(c=>c.cId),specific?['8']:['8','99']);
    assert.equal(result.wake,specific?300:2);
    assert.equal(result.wake,a.waits.at(-1));
  }
});


test('指定种植依原分隔及数值规则选地，播种保留原ID而买种转数字',async()=>{
  for (const [value,expected] of [['1 - 2=008|1=9','008'],['1-0=#2尾',String(ids.jgf_ids[0])],['1=8=注释','8'],['1',undefined]]) {
    const opts={stock:[org]},rule={...defaultRule,planting_rules:value};
    const a=fixture(opts),b=fixture(opts);
    await original(a,rule);
    const result=await new LandPlantSession().run(b.ctx,rule);
    assert.deepEqual(b.calls,a.calls);
    assert.equal(result.wake,a.waits.at(-1));
    assert.equal(b.calls.find(c=>c.act==='planting')?.cId,expected);
    if (expected) assert.equal(b.calls.find(c=>c.act==='buySeed').cId,String(Number(expected)));
  }
});

test('背包种子优先和指定 #1 依次提交库存行中的原始种子编号', async () => {
  for (const rule of [{priorityPlanting:'back_ids'}, {planting_rules:'1-2=#1'}]) {
    const {calls}=await compare({...rule,autoBuySeeds:false},{
      lands:[{...empty},{...empty}],stock:[seed('008'),seed('8')],
    });
    assert.deepEqual(calls.filter(c=>c.act==='planting').map(c=>[c.place,c.cId]),[['0','008'],['1','8']]);
    assert.equal(calls.filter(c=>c.act==='buySeed').length,0);
  }
});

test('正数字符串库存先播，购种成功直接续播，拒绝时继续后续地块', async () => {
  for (const [amount, expected] of [
    ['0.5',[['planting','0'],['buySeed',undefined],['buySeed',undefined],['planting','2']]],
    [-2,[['buySeed',undefined],['buySeed',undefined],['planting','1'],['buySeed',undefined],['planting','2']]],
  ]) {
    const {calls,res}=await compare({planting_rules:'1-3=008'}, {
      lands:Array.from({length:3},()=>({...empty})),stock:[seed('008',amount)],
      reply(_path,p,calls) {
        if (p.act==='buySeed') return {ecode:calls.filter(c=>c.act==='buySeed').length===1?-5:0};
      },
    });
    const writes=calls.filter(c=>c.act==='buySeed'||c.act==='planting');
    assert.deepEqual(writes.map(c=>[c.act,c.place]),expected);
    for (const write of writes) assert.equal(write.cId,write.act==='buySeed'?'8':'008');
    assert.equal(res.wake,2);
  }
});

test('节气回包无清单只在读取清单时中止，领后回读失败则下一地重查',async()=>{
  for (const mode of ['direct','back','lastDay','noReward','claimRefresh','noOffers','wallet','legacyLimit']) {
    const rule={...defaultRule,priorityPlanting:mode==='back'?'back_ids':'jieqi',getJieQiSeed:true,purchaseJieQi:true,
      purchaseJieQiLimit:mode==='legacyLimit'?101:2,planting_rules:mode==='direct'||mode==='lastDay'?'1-2=8':''};
    const opts={lands:[empty,empty],stock:[seed(8,2)],reply(path,p,calls){
      if (p.act===9) {
        if (['direct','back','lastDay'].includes(mode)) return {ecode:0,endTime:mode==='lastDay'?now+3600:now+100000,beginTime:now};
        const count=calls.filter(c=>c.act==='9').length;
        if (mode==='claimRefresh' && count===2) return {ecode:-1};
        return {ecode:0,seedList:[{id:101}],l_seed_ex:['noReward','claimRefresh'].includes(mode)&&count===1?0:1};
      }
      if (p.act===10) return mode==='noReward'?{ecode:0}:{ecode:0,pkg:[{id:101,num:2}]};
      if (p.act===11) return mode==='noOffers'?{ecode:0}:{ecode:0,seedList:[{id:101,itemId:99,price:1,
        buyTimes:mode==='legacyLimit'?100:0,buyTimesLimit:150}]};
      if (path==='cgi_farm_qzuan_query') return mode==='wallet'?{balance:5}:{ecode:0,balance:5};
    }};
    const a=fixture(opts),b=fixture(opts);
    await original(a,rule); const result=await new LandPlantSession().run(b.ctx,rule);
    assert.deepEqual(b.calls,a.calls,mode);
    assert.equal(result.wake,a.waits.at(-1),mode);
    if (mode==='claimRefresh') assert.equal(b.calls.filter(c=>c.act==='9').length,3);
    if (['wallet','legacyLimit'].includes(mode)) assert.equal(b.calls.filter(c=>c.act==='12').length,2);
  }
});
test('节气末日缓存按回包时刻登记，跨过86400秒与结束时刻',async()=>{
  for (const [endOffset,expected] of [[86401,[101]],[1,[]]]) {
    const make=()=>{
      const f=fixture({reply(path,p){
        if (p.act===9) {
          f.advance(1);
          return {ecode:0,seedList:[{id:101}],beginTime:now-86400,endTime:now+endOffset};
        }
      }});
      return f;
    };
    const a=make(),b=make(),cache=new Map(),session=new LandPlantSession();
    await original(a,defaultRule,undefined,{cache});
    await session.run(b.ctx,defaultRule);
    assert.deepEqual(b.calls,a.calls);
    assert.deepEqual(Array.from(cache.get('lastJieQiSeeds')??[]),expected);
    assert.deepEqual(session.snapshot('offline').previous,expected);
  }
});
test('成熟状态滞后及施肥减时允许立即再巡检，忙状态仍按原包退避',async()=>{
  for (const age of [600,601,14401]) {
    const opts={lands:[{...growing,q:now-age}],stock:[org]},rule={...defaultRule,toolId:30};
    const a=fixture(opts),b=fixture(opts);
    await original(a,rule);
    const result=await new LandPlantSession().run(b.ctx,rule);
    assert.deepEqual(b.calls,a.calls);
    assert.equal(result.wake,a.waits.at(-1));
    assert.ok(result.wake<0);
  }
});
test('面板遇未知土地等级中止表格读取',async()=>{
  const cmd={action:'show'},opts={lands:[empty,{...growing,s:99}]},a=fixture(opts),b=fixture(opts);
  await assert.rejects(original(a,{},cmd));
  const result=await new LandPlantSession().run(b.ctx,{},cmd);
  assert.deepEqual(b.calls,a.calls);
  assert.equal(result.ok,false);
  assert.equal(result.rows,undefined);
});


test('零秒手套收获也在回调触发后才消耗道具',async()=>{
  const opts={lands:[{...growing,b:6}]},a=fixture(opts),b=fixture(opts);
  const rule={...defaultRule,gloveHarvest:[148],gloveHarvestDate:[weekday]};
  let release,zeroWaits=0;
  await original(a,rule,undefined,{delay:seconds=>{
    if(seconds===0 && a.calls.at(-1)?.path==='cgi_farm_get_virtualtools' && ++zeroWaits===2) {
      return new Promise(resolve=>{release=resolve;});
    }
    return Promise.resolve();
  }});
  const result=await new LandPlantSession().run(b.ctx,rule);
  assert.equal(result.wake,4);
  assert.deepEqual(b.calls,a.calls);
  assert.equal(b.calls.at(-1).path,'cgi_farm_get_virtualtools');
  assert.equal(b.callbacks[0].due,now);
  release();await new Promise(resolve=>setImmediate(resolve));await b.flush();
  assert.deepEqual(b.calls,a.calls);
  assert.deepEqual(b.calls.slice(-2).map(c=>c.act??c.path),['cgi_farm_virtualtool_exchange','harvest']);
});
test('升级门槛严格大于540秒，同一地号以字符串确认时不提前巡检',async()=>{
  for (const remaining of [540,541]) {
    const opts={lands:[{...growing,q:now-(600-remaining)}],reply(path,p){
      if(path==='cgi_farm_upgrade')return {ecode:'0',place:p.confirm?'3':3};
    }};
    const a=fixture(opts),b=fixture(opts),rule={...defaultRule,upgradeTheLand:['cgi_farm_upgrade']};
    await original(a,rule);
    const result=await new LandPlantSession().run(b.ctx,rule);
    assert.deepEqual(b.calls,a.calls);
    assert.equal(result.wake,a.waits.at(-1));assert.equal(result.wake,remaining);
    assert.equal(b.calls.filter(c=>c.confirm==='1').length,remaining>540?1:0);
  }
});


// Use only the pinned host methods, without starting the player or opening a network connection.
function delayHarvestHost() {
  const bytes = readFileSync(process.env.SHARK_627_PLAYER_SAMPLE);
  assert.equal(createHash('sha256').update(bytes).digest('hex'), '3da34062e7509f5d3889ee3c6c6f81f9c08fa5ee5943a4fb5f01b916f57ce632');
  const source = bytes.subarray(40694000,40716900).map(b=>b^123).toString();
  function extract(signature, end) {
    const start = source.indexOf(signature), stop = source.indexOf(end, start);
    assert.ok(start >= 0 && stop > start);
    return source.slice(start, stop + end.length);
  }
  const methods = ['getFormatDate(ts)', 'setCache(key, value, expired, offset)', 'getCache(key)', 'delayCall(seconds)']
    .map(name=>extract(name+' {','\r\n  }'));
  const shark = vm.runInNewContext('({'+methods.join(',')+'})',{weekDate:{}});
  Object.assign(shark,{cacheObj:{},timestamp:now,timestampMs:now*1000,timerId:0,timers:new Map(),
    tickLogs:[],tickSharkRequests:[],tickCallResponses:[],executeCallback:fn=>fn()});
  const hostFunction = name => vm.runInNewContext('('+extract('function '+name,'\r\n}')+')',{shark});
  const tick = hostFunction('onTick(tickData)');
  return {shark,delay:hostFunction('delay(seconds)'),tick(ms){
    return tick({ms,ts:Math.floor(ms/1000),shark_responses:[],call_requests:[]});
  }};
}

test('固定6.2.7时钟对跑普通地与手套的原始延时、缓存和轮末候选', {skip:!process.env.SHARK_627_PLAYER_SAMPLE}, async()=>{
  const host = delayHarvestHost();
  const flush = ()=>new Promise(resolve=>setImmediate(resolve));
  for (const [raw, glove, selected, applied] of [
    ['10',false,2,2], ['10',true,'104',1], ['010',true,'0104',1],
    ['500',true,1800,1], ['10 ',true,1800,1], ['1e-2',false,'1e-210',2],
    ['0',false,2,2], [10,false,20,2], [10,true,14,1], ['NaN',true,1800,1], [NaN,true,1800,0],
  ]) {
    // Each implementation starts with two ripe plots and the same initial bag.
    async function drive(packaged) {
      const {shark,delay,tick} = host;
      shark.cacheObj={}; shark.timers.clear(); tick(now*1000);
      const registered=[], marks=[], writes=[];
      const plots=[{...growing,b:6},{...growing,b:6}];
      const rule={...defaultRule,delayHarvest:raw,...(glove?{gloveHarvest:[148],gloveHarvestDate:[weekday]}:{})};
      let cycleEnd, endAt, done=false;
      const f=fixture({lands:plots,reply(path,p){
        if(p.act==='harvest') {
          writes.push([p.place,shark.timestampMs]);
          for(const place of String(p.place).split(',').map(Number)) plots[place]=empty;
        }
      }});
      f.ctx.now=()=>shark.timestamp;
      const state=new LandPlantSession();
      function wait(seconds) {
        if(packaged && f.logs.at(-1)?.startsWith('下一次执行时间:') && endAt===undefined) {
          cycleEnd=seconds; endAt=shark.timestampMs;
          return delay(seconds);
        }
        if(Object.is(seconds,raw)) registered.push(shark.timestampMs);
        return delay(seconds);
      }
      f.ctx.wait=wait;
      f.ctx.defer=(seconds,cb)=>{void delay(seconds).then(cb);};
      const work=packaged ? original(f,rule,undefined,{
        delay:wait,cacheApi:{get:k=>shark.getCache(k),delete:k=>delete shark.cacheObj[k],set(k,v,mode,offset){
          shark.setCache(k,v,mode,offset);
          if(k.startsWith('delayHarvest')) marks.push([offset,shark.cacheObj[k].expired-shark.timestamp,Boolean(shark.getCache(k))]);
        }},
      }) : state.run(f.ctx,rule).then(result=>{
        cycleEnd=result.wake; endAt=shark.timestampMs; return delay(result.wake);
      });
      const completed=work.then(()=>{done=true;});
      await flush();
      let releasedAt;
      for(let i=0;i<120;i++) {
        const deadlines=[...shark.timers.values()].map(t=>Math.max(t.createAt+1,t.endAt)).filter(Number.isFinite);
        if(!deadlines.length)break;
        tick(Math.max(shark.timestampMs+1, Math.min(...deadlines)));
        await flush();
        if(done && releasedAt===undefined)releasedAt=shark.timestampMs;
      }
      assert.ok(done,'round failed to resume');
      await completed;
      return {cycleEnd,waitMs:releasedAt-endAt,marks,writes,registered,
        pendingNaN:[...shark.timers.values()].filter(t=>Number.isNaN(t.endAt)).length,
        used:f.calls.filter(c=>c.path==='cgi_farm_virtualtool_exchange').length};
    }
    const a=await drive(true),b=await drive(false);
    assert.equal(a.cycleEnd,selected);
    assert.equal(b.cycleEnd,typeof selected==='string'?0.001:selected);
    assert.equal(a.waitMs,b.waitMs);
    assert.equal(a.writes.length,applied);
    assert.deepEqual(b.writes.map(w=>w[0]),a.writes.map(w=>w[0]));
    assert.equal(a.used,glove&&applied?1:0);assert.equal(b.used,a.used);
    if(raw==='10' && !glove){
      assert.deepEqual(a.marks,[['10',0,false],['10',0,false]]);
      assert.deepEqual(a.writes.map((w,i)=>w[1]-a.registered[i]),[1,1]);
      assert.deepEqual(b.writes.map(w=>w[1]-now*1000),[1,1001]);
    }
    if(Number.isNaN(raw))assert.equal(a.pendingNaN,1);
  }
});

test('历史延时普通地：两地逐笔收获，明确失败下一轮重查，SQLite 重建沿用地号而不重放回调',async t=>{
  const { loadOptions }=await import('../src/db.ts');
  const { emptyLandPlantCache }=await import('../src/shark/landPlant.ts');
  const lands=[{...growing,b:6},{...growing,b:6}];
  let refused=false;
  const {worker,makeWorker,calls,advance,flush,saved}=await newdayWorker(t,{rule:{delayHarvest:'10'},lands,start:newdayAt-30000,
    reply(path,p){
      if(p.act!=='harvest')return;
      if(p.place===0 && !refused){refused=true;return {code:0,direction:'未收获'};}
      lands[p.place]=empty;
      return {code:1,ecode:0};
    }});
  const rule=saved[landPluginId].rule, snapshotOwner='offline/local';
  const writes=()=>calls.filter(c=>c.act==='harvest').map(c=>c.place);
  await worker.checkLandPlant(); await advance(1000);
  const first=worker.checkLandPlant(); await flush();
  assert.deepEqual(writes(),[]);
  const pending=worker.landPlant.snapshot(snapshotOwner);
  assert.deepEqual(pending.delayed,[['0',now]]); // expires at the registration second
  await advance(1);assert.deepEqual(writes(),['0']);
  await advance(999);assert.deepEqual(writes(),['0']);
  await advance(1);assert.deepEqual(writes(),['0','1']);
  await advance(999);await first;
  assert.equal(worker.landPlantDue-Date.now(),2000);
  const disk=loadOptions(308,'sharkLandPlantCache',emptyLandPlantCache);
  assert.equal(disk.owner,snapshotOwner);assert.deepEqual(disk.delayed,[]);
  await advance(1999);await worker.checkLandPlant();assert.deepEqual(writes(),['0','1']);
  await advance(1);
  const second=worker.checkLandPlant();await flush();await advance(1);
  assert.deepEqual(writes(),['0','1','0']);
  await advance(999);await second;
  assert.equal(calls.filter(c=>c.path==='cgi_farm_index').length,2);
  assert.deepEqual(lands,[empty,empty]);
  worker.stop('farm');
  const restarted=makeWorker();
  try {
    const before=calls.length;
    await restarted.runLandPlant(rule,true);
    assert.deepEqual(calls.slice(before).map(c=>c.path),['cgi_farm_index','cgi_farm_getuserseed','cgi_farm_getusercrop']);
    assert.equal(restarted.landPlantCallbacks.size,0);
  } finally { restarted.stop('farm'); }

  // Even a snapshot taken before the first callback cannot suppress or run a later harvest.
  const restored=new LandPlantSession(JSON.parse(JSON.stringify(pending)));
  const f=fixture({lands:[{...growing,b:6}]});
  assert.equal(f.callbacks.length,0);
  const recovered=await restored.run(f.ctx,rule);
  assert.equal(recovered.ok,true);
  assert.deepEqual(f.calls.filter(c=>c.act==='harvest').map(c=>c.place),['0']);
  assert.equal(f.calls[0].path,'cgi_farm_index');
});

test('字符串延时登记后立即停工，失效回调不写后续地块',async t=>{
  const {worker,calls,advance,flush,saved}=await newdayWorker(t,{rule:{delayHarvest:'10'},lands:[{...growing,b:6},{...growing,b:6}]});
  const pending=worker.runLandPlant(saved[landPluginId].rule,true);
  await flush();
  worker.stop('farm');
  const stopped=assert.rejects(pending,/暂停/);
  await advance(1);await advance(999);await stopped;
  assert.ok(!calls.some(c=>c.act==='harvest'));
});

for (const [raw,expected] of [['10',1],['500',1800000],['10 ',1800000],[NaN,1800000]]) {
  test('手套回调与业务截止分开 '+(typeof raw==='string'?JSON.stringify(raw):String(raw)),async t=>{
    const lands=[{...growing,b:6},{...growing,b:6}];
    const {worker,calls,advance,flush}=await newdayWorker(t,{start:newdayAt-3600000,lands,
      rule:{delayHarvest:raw,gloveHarvest:[148],gloveHarvestDate:[weekday]},
      reply(path,p){if(p.act==='harvest') lands.fill(empty);}});
    await worker.checkLandPlant();await advance(1000);await worker.checkLandPlant();
    assert.equal(worker.landPlantDue-Date.now(),expected);
    const homes=()=>calls.filter(c=>c.path==='cgi_farm_index').length;
    assert.equal(homes(),1);await worker.checkLandPlant();assert.equal(homes(),1);
    assert.ok(!calls.some(c=>c.act==='harvest'));
    await advance(1);await flush();await worker.checkLandPlant();
    assert.equal(homes(),expected===1?2:1);
    const count=Number(!Number.isNaN(raw));
    assert.equal(calls.filter(c=>c.path==='cgi_farm_virtualtool_exchange').length,count);
    assert.deepEqual(calls.filter(c=>c.act==='harvest').map(c=>c.place),count?['0,1']:[]);
    assert.equal(worker.landPlantCallbacks.size,0);
  });
}

for (const glove of [false,true]) test('字符串延迟两轮，拒绝回包及状态回读 '+(glove?'手套':'普通地'), {skip:!process.env.SHARK_627_PLAYER_SAMPLE}, async()=>{
  async function replay(packaged) {
    const {shark,delay,tick}=delayHarvestHost(), marks=[], ttl=[], waits=[], phases=[];
    const lands=[{...growing,b:6},{...growing,b:6}];
    const f=fixture({lands,reply(path,p){
      if(path==='cgi_farm_index') phases.push(lands.map(l=>l.b));
      if(p.act!=='harvest')return;
      marks.push(p.place);
      if(marks.length===1)return {code:0,direction:'未收获'};
      for(const place of String(p.place).split(',').map(Number)) lands[place]=empty;
      return {code:1,ecode:0};
    }});
    f.ctx.now=()=>shark.timestamp;
    f.ctx.wait=delay;
    f.ctx.defer=(seconds,fn)=>{void delay(seconds).then(fn);};
    const send=f.ctx.cgi.callShark;
    f.ctx.cgi.callShark=async(...args)=>{
      const reply=await send(...args);
      await delay(0); // Same one-tick reply boundary as the original actpost on its first attempt.
      return reply;
    };
    const s=new LandPlantSession(),rule={...defaultRule,delayHarvest:'10',...(glove?{gloveHarvest:[148],gloveHarvestDate:[weekday]}:{})};
    let logged=0;
    const work=packaged ? original(f,rule,undefined,{rounds:2,delay:seconds=>{
      if(f.logs.length!==logged && f.logs.at(-1)?.startsWith('下一次执行时间:')) waits.push(seconds);
      logged=f.logs.length;
      return delay(seconds);
    },cacheApi:{get:k=>shark.getCache(k),delete:k=>delete shark.cacheObj[k],set(k,v,mode,offset){
      shark.setCache(k,v,mode,offset);
      if(k.startsWith('delayHarvest'))ttl.push(shark.cacheObj[k].expired-shark.timestamp);
    }}}) : (async()=>{
      for(let i=0;i<2;i++){
        const r=await s.run(f.ctx,rule);
        waits.push(r.wake);await delay(r.wake);
      }
    })();
    let done=false;
    const finished=work.then(()=>{done=true;});
    for(let i=0;i<80;i++){
      await new Promise(resolve=>setImmediate(resolve));
      if(done && !shark.timers.size)break;
      assert.ok(shark.timers.size);
      tick(Math.min(...[...shark.timers.values()].map(t=>Math.max(t.createAt+1,t.endAt))));
    }
    assert.ok(done);await finished;
    if(packaged)assert.deepEqual(ttl,glove?[]:[0,0,0]);
    return {marks,waits,phases,calls:f.calls};
  }
  const a=await replay(true),b=await replay(false);
  assert.deepEqual(b,{...a,waits:a.waits.map(s=>typeof s==='string'?0.001:s)});
  assert.deepEqual(a.marks,glove?['0,1','0,1']:[0,1,0]);
  assert.deepEqual(a.phases,glove?[[6,6],[6,6]]:[[6,6],[6,0]]);
  assert.deepEqual(a.waits,glove?['104',0]:[2,2]);
  assert.equal(a.calls.filter(c=>c.path==='cgi_farm_virtualtool_exchange').length,glove?1:0);
});
