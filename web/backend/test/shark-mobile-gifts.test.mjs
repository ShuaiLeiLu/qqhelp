import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { runInNewContext } from 'node:vm';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const catalog = parseMagicPoolRewardConfig(readFileSync(new URL('../../../xml/UCConfig.json',import.meta.url),'utf8'));
const dirs = ['活动[戒]@2.7.1/src','农•活动[番茄]@0.0.1/src/activities'];
for(const [id, module, rule, ...hashes] of [
  ['AppFarm30ZhouLiBao','activityweekgift','app_farm_zhoulibao','761d52ce09b4432f62c4fa54d599c53854cd6ea01c57a5621eaa2abe0fe0ebcc','84abc8df4ad7ceccc98c39c8a9e015ba908a767670bd6f11227be53f84571fa6'],
  ['AppFarm30UpdateGift','activitydzlh','app_farm_update_gift','0b7965012e11702a48511dea638ff24ced66a3c5a3fe501500bd230972aafa0c','b3f8c5b85912517e79a6da899c8be8e91b255c10aeedef3ad4838025715f4372'],
  ['AppFarm30JingJiChangGift','activityjrlbact','app_farm_jingjichang_gift','9bc084a7e5e5baece8b2426e55f4f533ce6d95acace5ac2d2e6902e0ab296616','4c9f7fb95f9ff137646f48e70e09835c7e3994a97f17cb1115df727ca8df6b98'],
]) {
  const sources=dirs.map((dir,i)=>{
    const bytes=readFileSync(new URL('../../../_shark/'+dir+'/'+id+'.jsc',import.meta.url));
    assert.equal(createHash('sha256').update(bytes).digest('hex'),hashes[i]);
    const text=bytes.map(b=>b^123).toString(), start=text.indexOf('async function activityLogic(');
    assert.ok(start>=0);
    return '('+text.slice(start,text.indexOf('\n}',start)+2)+')()';
  });
  for(const scene of ['closed','all available','claimed','no PK','first only','bad home','claim fails','extra fails']) {
    test(id+' 两包回放 '+scene,async t=>{
      t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
      const window=catalog.mobileGiftWindows[module];
      const now=scene==='closed'?window.end+1:window.start;
      const respond=({act})=>{
        if(act==='index'||act==='weekgift_index')return {
          ecode:scene==='bad home'?-10:0,l:scene==='claimed'?1:0,limit:scene==='claimed'?1:0,
          limit_pk:scene==='no PK'?0:1,limit_ex:['first only','claimed'].includes(scene)?1:0,
        };
        return {ecode:(scene==='claim fails'||(scene==='extra fails'&&act==='comget'))?-2:0,pkg:[]};
      };
      const actual=[];
      const ctx={magicPoolRewards:catalog,farmNowSeconds:()=>now,cgi:{callShark(channel,path,data){
        actual.push([channel,path,data]);return {data:respond(data)};
      }}};
      const result=await runSharkActivity(ctx,id);
      for(const source of sources){
        const expected=[];
        const status=await runInNewContext(source,{
          activityName:id,activityType:'farm',activityId:module,player:{rule:{[rule]:true},platform:14,version:1},
          ErrCode:{SUCCESSED:'ok',FAILED:'error',NOT_POGRESS:'inactive'},logger:{log(){}},
          utils:{isActivityInPogress:()=>scene!=='closed',getFarmActivityInfo:()=>({tip:'礼包'}),convertPkgToStr(){}},
          delayRequest:({url,data})=>{expected.push(['nc',url.slice(5),{...data}]);return respond(data);},
        });
        assert.equal(status,['online','claimed'].includes(result.status)?'ok':result.status);
        assert.deepEqual(actual,expected);
      }
    });
  }
}
