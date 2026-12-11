import assert from 'node:assert/strict';
import test from 'node:test';
import { readFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { SharkActivitySchedule } from '../src/shark/activitySchedule.ts';

function readFn(path, name, hash) {
  const bytes = readFileSync(new URL('../../../_shark/农•活动[番茄]@0.0.1/src/activities/'+path+'.jsc',import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'),hash);
  const source = bytes.map(x=>x^123).toString(), i = source.indexOf('async function '+name+'(');
  assert.ok(i >= 0);
  return source.slice(i,source.indexOf('\n}',i)+2);
}
const original = readFn('_runtime','isYellowDiamond','e67ceed2b8cc1ef978ce6e44b51eb65771906d37da0e490622c17990dd0d98fb') + '\n' +
  readFn('PastureYellowGift','activityLogic','99f96bc7336509de87f89b2b762cd4ba66a7b87a8d3ebe0ec9c850c7cf3a1ed1');

for(const [level,status,code] of [[0,2,0],[3,1,0],['1','2',0],[2,2,-30001],[1,2,-11018],[2,2,-7]]) {
  test('牧场黄钻资格与连续两轮回包 '+[level,status,code].join('/'),async t=>{
    t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
    const user={yellowlevel:level,yellowstatus:status};
    const actual=[], expected=[];
    const ctx={qq:[level,status,code].join('/'),farmNowSeconds:()=>1900000000,cgi:{callShark(ch,path,data){
      actual.push([ch,path,data]);return {data: ch==='nc'?{user}:{ecode:code}};
    }}};
    const reference=runInNewContext(original+'\nactivityLogic',{activityName:'牧场黄钻日礼',player:{rule:{pasture_yellow_gift:true}},
      logger:{log(){}},cache:new Map(),ErrCode:{SUCCESSED:'online',FAILED:'error',NOT_ENABLE:'disabled'},
      request:({url,data})=>{expected.push(['nc',url.slice(5),{...data}]);return {user}},
      delayRequest:({url})=>{expected.push(['mc',url.slice(5),{}]);return {ecode:code}},
    });
    for(let i=0;i<2;i++){
      const r=await runSharkActivity(ctx,'PastureYellowGift');
      assert.equal(r.status==='claimed'?'online':r.status,await reference());
    }
    assert.deepEqual(actual,expected);
  });
}
test('显式打开牧场黄钻日礼也仅由番茄版注册执行',async()=>{
  for(const edition of ['tomato','ring']){
    const calls=[];
    await new SharkActivitySchedule(edition).run({enable_activity:true,pasture_yellow_gift:true},()=>Date.parse('2030-01-03T20:00:00+08:00')/1000,async id=>{
      calls.push(id);return {actions:0,status:'online'};
    });
    assert.deepEqual(calls,edition==='tomato'?['PastureYellowGift']:[]);
  }
});

