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
import { AccountWorker } from '../src/workers/scheduler.ts';

const now = 432000;
const tomato = sharkPluginById('农•功能[番茄]@0.0.1');
const lemon = sharkPluginById('潜艇自动化[柠檬]@1.0.8');
const config = {
  [tomato.id]: { enabled: true, rule: { enable_qt: true, sendEnable: true, submarines: [{ index: 1, areaid: 1 }] } },
  [lemon.id]: { enabled: true, rule: { shipIdArr: [2], areaIdArr: [1] } },
};

function functions(plugin, path, digest) {
  const bytes = readFileSync(new URL('../../../_shark/' + plugin.dir + '/' + path, import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), digest);
  return readFunctions(bytes).rows;
}

const tomatoRound = functions(tomato,'src/farm/qt.jsc','79d3db90f025728b19fe455b905cc894b5a80ec37402e70a0144921fbc58a4fc')
  .find(r=>r.name==='passQt').source;
const lemonRows = functions(lemon,'plugin.jsc','a6a4ab1d5f1ea16ccf0ff46360e6728cd2a79c9b08d041d8bd0df5225bc1c416');
const helpers = ['initData','buildData','num','nextTimestamp','getSkillDepth'].map(name=>lemonRows.find(r=>r.name===name).source);
helpers.push('const getShopList = '+lemonRows.find(r=>r.offset===31838).source+';');
const loop = lemonRows.find(r=>r.offset===56190).source;
assert.equal(loop.split('} while (1);').length,2);
const lemonRound = [...helpers,'('+loop.replace('} while (1);','} while (false);')+')()'].join('\n');

async function original(plugin, request) {
  const rule={...plugin.defaultRule,...config[plugin.id].rule};
  if(plugin===tomato) {
    return runInNewContext('('+tomatoRound+')({})',{
      player:{rule,farm_vip_level:3},timestamp:()=>now,P:'潜艇',slog(){},qtItemName:String,
      QT_SHIPS:[],QT_AREAS:[{id:1,minHigh:5,maxHigh:9,areaOil:40,itemIds:[]}],
      bizUtils:{actpost:(_s,_name,url,data)=>request(url.slice(5),data)},
    });
  }
  const errors=[];
  await runInNewContext(lemonRound,{
    DATA_CACHE:{},shopTimestamp:0,timestamp:0,enoughMoney:1,finish:0,SUBMARINE_KEY:'qt',warningStart(){},warningStop(){},
    shark:{rule,selfUin:'owner',logger:{log(){},warn(){},error:e=>errors.push(String(e))},delay(){},getFarmTime:()=>now,
      getFarmVipLevel:()=>3,getNextDayMS:()=>0,getCache(){},setCache(){},reqest:({url,data})=>request(url.slice(5),data)},
  });
  assert.deepEqual(errors,[]);
}

// Each oracle/local run starts with its own server; homepage replies never share mutable rows.
function voyage(onFirstWrite) {
  let oil=80, rewards=0;
  const ships=[1,2].map(index=>({index,status:index===1?1:0,stamp:index===1?now:0,
    level:1,high:9,areaid:index===1?1:0,skill:[0,0,0]}));
  const trace=[], writes=[];
  async function request(path, params) {
    const data=JSON.parse(JSON.stringify(params));
    trace.push([path,data]);
    if(path==='query') {
      assert.equal(data.act,2110001);
      return {ecode:0,level:1,oil,unlockArea:1,order:[],skill:[],vSubmarine:structuredClone(ships)};
    }
    assert.equal(path,'exchange'); assert.equal(data.act,2110009);
    const ship=ships.find(s=>s.index===data.index);
    writes.push([data.cmd,data.index]);
    if(writes.length===1) await onFirstWrite?.();
    if(data.cmd==='end') {
      assert.equal(ship.status,1);assert.ok(ship.stamp<=now);
      Object.assign(ship,{status:2,stamp:now});return {ecode:0,stamp:now};
    }
    if(data.cmd==='draw') {
      assert.equal(ship.status,2);assert.ok(ship.stamp<=now);
      rewards++;Object.assign(ship,{status:0,stamp:0,areaid:0});return {ecode:0,pkg:[]};
    }
    assert.equal(data.cmd,'go');assert.equal(data.areaid,1);assert.equal(ship.status,0);assert.ok(oil>=40);
    oil-=40;Object.assign(ship,{status:1,stamp:now+3600,areaid:1});return {ecode:0,stamp:ship.stamp};
  }
  return {request,trace,writes,state:()=>({oil,rewards,ships:ships.map(s=>[s.status,s.stamp])})};
}

for(const first of [tomato,lemon]) {
  test('并发：'+first.author+'先入队，到期艇返航领奖，空闲艇独立派遣',async t=>{
    const second=first===tomato?lemon:tomato;
    const baseline=voyage();
    await original(first,baseline.request);await original(second,baseline.request);
    const expected=first===tomato?[['end',1],['draw',1],['go',1],['go',2]]:[['end',1],['go',2],['draw',1],['go',1]];
    assert.deepEqual(baseline.writes,expected);

    const dir=mkdtempSync(join(tmpdir(),'shark-voyage-'));
    const db=openDb(dir);t.after(()=>{db.close();rmSync(dir,{recursive:true,force:true});});
    const account=upsertAccount('900000017','潜艇离线回放');
    const arrived=Promise.withResolvers(), release=Promise.withResolvers();
    const local=voyage(async()=>{arrived.resolve();await release.promise;});
    const cgi={setPacing(){},setRuntimeEvents(){},async callShark(domain,path,data){assert.equal(domain,'nc');return {ok:true,data:await local.request(path,data)};}};
    const session={qq:'owner',uId:'1',loggedIn:true,now:()=>now*1000,authMode:()=>'oauth'};
    const worker=new AccountWorker(account.id,session,cgi,{}, {push(){}}, {...FARM_DEFAULTS},{...RANCH_DEFAULTS},
      {...GLOBAL_DEFAULTS},undefined,undefined,()=>config);
    worker.lastRawFarm={user:{vip:3,last_t:now+86400}};
    const one=worker.runSharkPluginNow(first.id);
    const two=worker.runSharkPluginNow(second.id);
    const done=Promise.all([one,two]);
    try {
      await Promise.race([arrived.promise,done.then(()=>assert.fail('未到达首个写请求'))]);
      await new Promise(setImmediate);
      assert.deepEqual(local.trace.map(([path,d])=>[path,d.cmd]),[['query',undefined],['exchange','end']]);
    } finally { release.resolve(); }
    for(const result of await done)assert.equal(result.ok,true,result.summary);
    assert.deepEqual(local.trace,baseline.trace);
    assert.deepEqual(local.writes,expected);
    assert.deepEqual(local.state(),{oil:0,rewards:1,ships:[[1,now+3600],[1,now+3600]]});
    assert.deepEqual(local.state(),baseline.state());
  });
}
