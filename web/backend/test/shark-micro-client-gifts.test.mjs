import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const packages = [
  ['活动[戒]@2.7.1/src','c45769bc45360865cfa662b072495cc6d9d86d1fdf59e1b0737c280443ffed02','7745663b5e6e073e61a9dd1aeca433ffceb0b5c6a49e3b48d9a649a88f901cfe'],
  ['农•活动[番茄]@0.0.1/src/activities','b52cd76c63b449da83d1c164d79b620303d01cd2015a4d0cd61b31225e23cfae','1d82321e7a305bdff7d3650bec8835e91b4e1082f28a03afd0e259ec677fcbdd'],
];
for (const farm of [true,false]) {
  const id = farm ? 'Farm30WeiDuanGift' : 'PastureWeiDuanGift';
  for (const [label, flags, failure] of [
    ['未领取', {}], ['已领取', { l_week_gift:1,l_limit:1,l_week:1 }],
    ['字符串标记', {l_week_gift:'0',l_limit:'0'}], ['只领日礼', {l_week:1}],
    ['未开放', {ecode:-10}], ['查询失败', {ecode:9}], ['日礼失败', {},'1'], ['周礼失败', {},'2'],
  ]) test(id+' '+label, async t=>{
    t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
    const response=(path,data)=>path==='query'?{ecode:0,...flags}:{ecode:data.id===failure?-1:0,pkg:[]};
    const actual=[];
    const result=await runSharkActivity({cgi:{callShark(ch,path,data){
      actual.push([ch,path,data]);return {data:response(path,data)};
    }}},id);
    for(const pkg of packages){
      const bytes=readFileSync(new URL('../../../_shark/'+pkg[0]+'/'+id+'.jsc',import.meta.url));
      assert.equal(createHash('sha256').update(bytes).digest('hex'),pkg[farm?1:2]);
      const src=bytes.map(x=>x^123).toString(), start=src.indexOf('async function activityLogic(');
      assert.ok(start>=0);
      const expected=[];
      const ref=await runInNewContext('('+src.slice(start,src.indexOf('\n}',start)+2)+')()',{
        player:{rule:{farm_weiduan_week_gift:true,pasture_weiduan_gift:true}},activityName:id,logger:{log(){}},
        ErrCode:{SUCCESSED:'ok',FAILED:'error',NOT_POGRESS:'inactive'},utils:{convertPkgToStr(){}},
        delayRequest:({url,data})=>{const path=url.slice(5);expected.push(['nc',path,{...data}]);return response(path,data);},
      });
      assert.equal(ref,['claimed','online'].includes(result.status)?'ok':result.status);
      assert.deepEqual(actual,expected);
      assert.equal(result.actions,expected.filter(([,p,d])=>p==='exchange'&&d.id!==failure).length);
    }
  });
}
