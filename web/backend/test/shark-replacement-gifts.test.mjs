import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const catalog = parseMagicPoolRewardConfig(readFileSync(new URL('../../../xml/UCConfig.json',import.meta.url),'utf8'));
const dirs = ['活动[戒]@2.7.1/src','农•活动[番茄]@0.0.1/src/activities'];
for (const [id, ...hashes] of [
  ['Farm30JiangLiBuLing','3184ad9b9aff800043d55033ab1cc6cc58555c076d3bf29a31ecf1ebe367cb79','4a6433fddb752d6306ceeaed36ef231ff4cb7e610b9df61c728f9e93e169e145'],
  ['Farm30BuyuBuLing','77575b7ac7fe606b67398f99d7f285ddf90659b55ef91e972f25e300c813109d','a9b73b27d87417f755ff17bdf93c50dd4dc9f01c0c73ba0a18a1f0ea43af6462'],
]) {
  const sources = dirs.map((dir,i)=>{
    const bytes = readFileSync(new URL('../../../_shark/'+dir+'/'+id+'.jsc',import.meta.url));
    assert.equal(createHash('sha256').update(bytes).digest('hex'),hashes[i]);
    const text = bytes.map(b=>b^123).toString(), start = text.indexOf('async function activityLogic(');
    assert.ok(start>=0);
    return '('+text.slice(start,text.indexOf('\n}',start)+2)+')()';
  });
  for(const scene of ['closed','empty','available','claimed','already taken','claim fails','bad home']) {
    test(id+' 原包比对 '+scene,async t=>{
      t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
      const now=catalog.replacementGifts[scene==='closed'?'end':'start']+(scene==='closed'?1:0);
      function respond(data){
        if(['index','fishIdx'].includes(data.act))return {
          ecode:scene==='bad home'?-1:0, isget:scene==='claimed'?1:0, pkg:scene==='empty'?[]:[{num:2}],
          gift:scene==='empty'?[]:[{2:[{num:0}],1:[]},{3:[{num:1}]}],
        };
        return {ecode:scene==='claim fails'?-3:scene==='already taken'&&data.id!=='3'?-102:0,pkg:[]};
      }
      const actual=[];
      const local=await runSharkActivity({magicPoolRewards:catalog,farmNowSeconds:()=>now,cgi:{callShark(ch,url,data){
        actual.push([ch,url,data]);return {data:respond(data)};
      }}},id);
      for(const source of sources){
        const expected=[];
        const status=await runInNewContext(source,{
          activityName:id,activityType:'farm',activityId:id,player:{rule:{farm_jianglibuling:true,farm_buyubuling:true},platform:14},
          utils:{getFarmActivityInfo:()=>catalog.replacementGifts,isActivityInPogress:()=>scene!=='closed',convertPkgToStr(){}},
          logger:{log(){}},ErrCode:{FAILED:'error',SUCCESSED:'ok',NOT_POGRESS:'inactive'},
          delayRequest:({url,data})=>{expected.push(['nc',url.slice(5),{...data}]);return respond(data);},
        });
        assert.equal(['claimed','online'].includes(local.status)?'ok':local.status,status);
        assert.deepEqual(actual,expected);
      }
    });
  }
}
