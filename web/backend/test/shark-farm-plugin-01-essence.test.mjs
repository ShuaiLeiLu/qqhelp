import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { mkdtempSync, readFileSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { openDb, upsertAccount } from '../src/db.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { sharedFarmRequests } from '../src/shark/farmPlugin/requests.ts';
import { SharkSeedEssenceRunner } from '../src/shark/seedEssence.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const plugin=sharkPluginById('农•功能[番茄]@0.0.1');
const now=1700000000, uid='10', qq='900000017', seed=10001;
const rule={...plugin.defaultRule,enable_sfm:true,sfm_seed_select:String(seed),sfm_essence_sale:100};
const slot=(box,cid,plant_time)=>({box,cid,plant_time});
const ok=data=>({ok:true,message:'ok',data});

function bench({applied=false,firstReply=ok({add:11}),busyRead=false}={}) {
  const inventory={essence:100,seeds:3,slots:[slot(0,seed,now),slot(1,seed,now)]};
  const events=[];
  async function delay(seconds) {
    if(seconds) events.push({wait:seconds});
  }
  async function callShark(channel,path,params) {
    let reply;
    if(path==='query' && busyRead) {busyRead=false;reply=ok({ecode:-1,direction:'繁忙'});}
    else if(path==='query') reply=ok({ecode:0,shop:[]});
    else if(path==='cgi_farm_seedhb') reply=ok({ecode:0,seedList:[]});
    else if(path==='cgi_farm_seed_list') reply=ok([{cId:seed,amount:inventory.seeds,show:0}]);
    else if(path==='cgi_farm_getallinfo') reply=ok({ecode:0,repertory:[{cId:seed,harvestNumber:1}]});
    else {
      assert.equal(path,'cgi_farm_essence');
      switch(params.act) {
        case 'index': reply=ok({ecode:0,num:inventory.essence,list:structuredClone(inventory.slots)}); break;
        case 'harvest': {
          const box=params.box;
          assert.equal(inventory.slots[box].plant_time,now);
          if(box===1 || applied) {
            inventory.essence+=box===0?11:7;
            inventory.slots[box]=slot(box,0,0);
          }
          reply=box===0?firstReply:ok({ecode:0,add:7});
          break;
        }
        case 'plant':
          assert.equal(inventory.slots[params.box].cid,0);
          assert.equal(params.cid,seed);
          inventory.slots[params.box]=slot(params.box,seed,now+3600);
          inventory.seeds--;
          reply=ok({ecode:0}); break;
        case 'sale':
          inventory.essence-=params.num;
          reply=ok({ecode:0}); break;
        default: assert.fail('未知操作 '+params.act);
      }
    }
    events.push({channel,path,params:structuredClone(params),after:structuredClone(inventory)});
    return reply;
  }
  return {cgi:{callShark,setPacing(){}},events,inventory,delay};
}

function records(path,sha256) {
  const bytes=readFileSync(new URL('../../../_shark/'+plugin.dir+'/src/'+path+'.jsc',import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'),sha256);
  return readFunctions(bytes).rows;
}
const seedFuse=records('farm/seedFuse','ba3df489cafc839889dcf5e41dce19fb8366e87d390e2db54fa90a7fe912831d');
const utils=records('utils','33ccc307f2c295e1a6490616aca93570f94c001d7b1912a45895d5053ef54f4c');
const api=records('ncApi','2738d93f4bcd3fbf0ce54fbaf7a2efdaa9c3a66c944af345f331f18a33ff54c4');

async function original(b) {
  const state={};
  const source=[
    'const bizUtils={'+utils.find(r=>r.offset===758).source+'};',
    api.find(r=>r.name==='authParams').source,
    'const ncApi={'+[2382,2635].map(offset=>api.find(r=>r.offset===offset).source).join(',')+'};',
    seedFuse.find(r=>r.name==='passSeedFuse').source,
    'passSeedFuse(state)',
  ].join('\n');
  await runInNewContext(source,{state,player:{rule,uid,uin:qq},timestamp:()=>now,P:'精华',slog(){},
    cropNameMap:()=>({}),YSJ_JGF_IDS:[],FOOD_MATERIAL_IDS:[],delay:b.delay,
    async request({url,data}) {
      const [,channel,path]=/^\{!(nc|ncf)\}(.+)$/.exec(url);
      return (await b.cgi.callShark(channel,path,data)).data;
    },
  });
  return state.summary;
}

function local(b) {
  const notes=[],logs=[];
  const runner=new SharkSeedEssenceRunner({cgi:b.cgi,owner:()=>({uid,qq}),crops:()=>[],now:()=>now,
    log:s=>logs.push(s),noteAction:s=>notes.push(s)});
  const run=()=>sharedFarmRequests.run({module:'sfm',active:()=>true,delay:b.delay},()=>runner.run(rule,true,'shark01'));
  return {run,notes,logs};
}
const writes=b=>b.events.filter(e=>e.path==='cgi_farm_essence' && e.params.act!=='index').map(e=>e.params);
const harvest=box=>({act:'harvest',box});
const expected=[harvest(0),harvest(1),{act:'plant',cid:seed,box:1},{act:'sale',num:7}];

for(const applied of [false,true]){
  test('01 对跑原函数：槽0缺 ecode，模拟服务端'+(applied?'已入账':'未入账'),async()=>{
    const a=bench({applied,busyRead:true}), b=bench({applied,busyRead:true});
    const summary=await original(a);
    const runner=local(b);
    const result=await runner.run();
    assert.deepEqual(b.events,a.events); // Each request includes its resulting server inventory.
    assert.deepEqual(writes(b),expected);
    assert.deepEqual(b.events.filter(e=>e.wait),[{wait:2}]);
    assert.deepEqual(b.inventory,{essence:applied?111:100,seeds:2,slots:[slot(0,applied?0:seed,applied?0:now),slot(1,seed,now+3600)]});
    assert.equal(summary,'槽位2：收取1，提炼1，售出7，现有精华100');
    assert.equal(result.summary,summary);
    assert.equal(result.actions,3);
    assert.equal(runner.notes.length,3);
    assert.ok(runner.logs.some(log=>log.includes('#0') && log.includes('未确认')));
  });
}

test('通过 AccountWorker 调用，01 继续槽1，桌面融合沿用停工处理',async t=>{
  const dir=mkdtempSync(join(tmpdir(),'shark-01-essence-'));
  const db=openDb(dir);
  t.after(()=>{db.close();rmSync(dir,{recursive:true,force:true});});
  const account=upsertAccount(qq,'离线精华');
  for(const source of ['desktop','shark01']){
    const b=bench();
    const worker=new AccountWorker(account.id,{qq,uId:uid,loggedIn:true,now:()=>now*1000,authMode:()=>'oauth'},
      b.cgi,{crops:[]},{push(){}},{...FARM_DEFAULTS,funcSeedEssenceEnable:true},RANCH_DEFAULTS,GLOBAL_DEFAULTS,
      undefined,undefined,()=>({[plugin.id]:{enabled:true,rule}}));
    worker.workGate=()=>()=>true;
    if(source==='desktop')await worker.runNativeModuleAction('farm_ext','seed_essence');
    else await worker.runSharkPluginNow(plugin.id);
    assert.deepEqual(writes(b),source==='desktop'?[harvest(0)]:expected);
    assert.equal(b.inventory.seeds,source==='desktop'?3:2);
    assert.equal(b.inventory.essence,100);
  }
});

test('缺码写回包即使带繁忙或503也不重发；账号停工信号与不可读回包中止整轮',async()=>{
  for(const fields of [{},{httpStatus:503},{authExpired:true},{freqCooldownUntil:now+180},{banUntil:now+3600},{data:null}]){
    const reply={ok:false,data:{direction:'服务器繁忙'},message:'模拟回包',...fields};
    const b=bench({firstReply:reply});
    const result=await local(b).run();
    const stop=Boolean(reply.authExpired||reply.freqCooldownUntil||reply.banUntil||!reply.data);
    assert.equal(result.stopped,stop?reply:undefined);
    assert.deepEqual(writes(b),stop?[harvest(0)]:expected);
    assert.deepEqual(b.events.filter(e=>e.wait),[]);
    assert.equal(result.actions,stop?0:3);
  }
});

test('01 精华保留明确业务拒绝的退避，投放或出售缺码后停在该写入',async()=>{
  for(const action of ['plant','sale']){
    const b=bench();
    const send=b.cgi.callShark.bind(b.cgi);
    let refused=false;
    const attempts=[];
    b.cgi.callShark=async(channel,path,params)=>{
      if(path==='cgi_farm_essence' && params.act!=='index'){
        attempts.push(structuredClone(params));
        if(params.act==='harvest' && params.box===1 && !refused){
          refused=true;
          return {ok:false,data:{ecode:-1,direction:'繁忙'}};
        }
        if(params.act===action)return {ok:false,httpStatus:503,data:{direction:'服务器异常'}};
      }
      return send(channel,path,params);
    };
    const result=await local(b).run();
    assert.equal(result.stopped.httpStatus,503);
    assert.deepEqual(attempts,[harvest(0),harvest(1),...expected.slice(1,action==='plant'?3:4)]);
    assert.deepEqual(b.events.filter(e=>e.wait),[{wait:2}]);
    assert.equal(result.actions,action==='plant'?1:2);
  }
});
