import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const dirs = ['活动[戒]@2.7.1/src', '农•活动[番茄]@0.0.1/src/activities'];
const configSource = readFileSync(new URL('../../../xml/UCConfig.json',import.meta.url),'utf8').replace(/^\uFEFF/,'');
const config = JSON.parse(configSource);
const controllers = ['ActivityBuChangEntranceController','ActivityGiftForAllEntranceController'];
for (const controller of controllers) {
  const entry = config.ActivityConfig.ActivityList.find(x=>x.entranceController===controller);
  Object.assign(entry,{g1:'a',g2:'b',g3:'c',g4:'',g0:'ignored'});
}
const catalog = parseMagicPoolRewardConfig(JSON.stringify(config));
for (const [id, controller, ...hashes] of [
  ['Farm30BuChangGift', controllers[0], '4f5f2224cecb074971ac8775a84037768a78942e7a7c552cde42a3f81a71e9a4','b15370d2c638a3286a5e540e41fc939a8c239672e6d79b878a9e4f4a92968bf5'],
  ['Farm30BuChangGift2', controllers[1], '317d5d7e0596a0963e7fd1d670c32d6336f57aabebdb0293c4af838688bedbb6','bb7d1f8d432ee357a681a98aa950a33a02d8f7c552c5c55d7ecdd40c385fe8ab'],
]) {
  const sources = dirs.map((dir,i)=>{
    const bytes=readFileSync(new URL('../../../_shark/'+dir+'/'+id+'.jsc',import.meta.url));
    assert.equal(createHash('sha256').update(bytes).digest('hex'),hashes[i]);
    const text=bytes.map(b=>b^123).toString(), start=text.indexOf('async function activityLogic(');
    assert.ok(start>=0);
    return '('+text.slice(start,text.indexOf('\n}',start)+2)+')()';
  });
  for (const scenario of ['closed','all claimed','one remaining','server skips next','-101','failure after first','bad home','next day']) {
    test(id+' 双轮回放 '+scenario, async t=>{
      t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
      const start=catalog.compensationGifts[id].start+(scenario==='closed'?-1:0);
      const time=round=>start+(scenario==='next day'?86400*round:0);
      let round=0;
      function respond(path,data) {
        if(path==='query')return {ecode:scenario==='bad home'?-1:0,l_limit:scenario==='all claimed'?7:scenario==='one remaining'?5:0};
        return {ecode:scenario==='-101'?-101:scenario==='failure after first'&&data.id===2?-2:0,
          l_limit:scenario==='server skips next'&&data.id===1?3:(1<<data.id)-1,pkg:[]};
      }
      const actual=[],statuses=[];
      const ctx={qq:id+scenario,magicPoolRewards:catalog,farmNowSeconds:()=>time(round),
        cgi:{callShark(channel,path,data){actual.push([channel,path,data]);return {data:respond(path,data)};}}};
      for(round=0;round<2;round++){
        const r=await runSharkActivity(ctx,id);
        statuses.push(['online','claimed'].includes(r.status)?'ok':r.status);
      }
      for(const source of sources){
        const expected=[], cache=new Map();
        for(round=0;round<2;round++){
          if(round&&scenario==='next day')cache.clear();
          const status=await runInNewContext(source,{cache,activityName:id,activityType:'farm',activityId:controller,
            player:{rule:{farm_buchanggift:true,farm_buchanggift2:true}},logger:{log(){}},
            utils:{isActivityInPogress:()=>scenario!=='closed',getFarmActivityInfo:()=>config.ActivityConfig.ActivityList.find(x=>x.entranceController===controller),convertPkgToStr(){}},
            ErrCode:{SUCCESSED:'ok',FAILED:'error',NOT_POGRESS:'inactive'},
            delayRequest:({url,data})=>{const path=url.slice(5);expected.push(['nc',path,{...data}]);return respond(path,data);}});
          assert.equal(status,statuses[round]);
        }
        assert.deepEqual(actual,expected);
      }
    });
  }
}
