import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const id = 'Farm30DengJiLiBao';
const rewards = parseMagicPoolRewardConfig(readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url),'utf8'));
const sources = [
  ['活动[戒]@2.7.1/src','9b304060829562df5ece0545528d5ed54a56edd87c539a62c2eb35b2d512bf9e'],
  ['农•活动[番茄]@0.0.1/src/activities','98d778711ff2a85e02a6975c1cddfcbd959ef30a49964c0cac90640c13fbe297'],
].map(([dir, hash])=>{
  const file=readFileSync(new URL('../../../_shark/'+dir+'/'+id+'.jsc',import.meta.url));
  assert.equal(createHash('sha256').update(file).digest('hex'),hash);
  const s=file.map(x=>x^123).toString(), start=s.indexOf('async function activityLogic(');
  assert.ok(start>=0);
  return '('+s.slice(start,s.indexOf('\n}',start)+2)+')()';
});

for(const [label,level,bit] of [
  ['closed',100,0],['below',9,0],['threshold',10,0],['multiple',39,0],['completed',110,10],
  ['last tier',100,9],['string counter',100,'0'],['string threshold',30,'2'],['failed second',40,0],['bad home',20,1],
  ['decimal zero code',10,0],['boolean false code',10,0],['missing code',10,0],
]) test('等级礼包双包回放 '+label,async t=>{
  t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
  const now = label==='closed'?rewards.farmLevelGift.end+1:rewards.farmLevelGift.start;
  const response = (path, data)=>path==='query'?{ecode:label==='bad home'?-1:0,get_bit:bit}
    :{ecode:label==='failed second'&&data.id===2?-1:label==='decimal zero code'?'0.0'
      :label==='boolean false code'?false:label==='missing code'?undefined:0,pkg:[]};
  const calls=[];
  const r=await runSharkActivity({farmLevel:()=>level,farmNowSeconds:()=>now,magicPoolRewards:rewards,
    cgi:{callShark(ch,path,data){calls.push([ch,path,data]);return {data:response(path,data)};}}},id);
  for(const source of sources){
    const expected=[];
    const status=await runInNewContext(source,{player:{farm_level:level,rule:{farm_dengjilibao:true}},
      activityId:id,activityName:id,activityType:'farm',utils:{isActivityInPogress:()=>label!=='closed',convertPkgToStr(){}},
      logger:{log(){}},ErrCode:{NOT_POGRESS:'inactive',FAILED:'error',SUCCESSED:'ok'},
      delayRequest:({url,data})=>{const path=url.slice(5);expected.push(['nc',path,{...data}]);return response(path,data);}});
    assert.deepEqual(calls,expected);
    assert.equal(['online','claimed'].includes(r.status)?'ok':r.status,status);
    assert.equal(r.actions,expected.filter(([,path,data])=>path==='exchange'&&response(path,data).ecode==0).length);
  }
});

test('等级礼包缺少 get_bit 时逐包记录与本地的差异', async t => {
  t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
  const now = rewards.farmLevelGift.start;
  for (const source of sources) {
    const trace = [];
    const status = await runInNewContext(source, {
      player: { farm_level: 10, rule: { farm_dengjilibao: true } }, activityId: id, activityName: id,
      activityType: 'farm', utils: { isActivityInPogress: () => true }, ErrCode: { FAILED: 'error' },
      delayRequest({ url, data }) {
        trace.push([url, { ...data }]);
        return { ecode: url === '{!nc}query' ? 0 : -1 };
      },
    });
    assert.equal(status, 'error');
    assert.deepEqual(trace, [['{!nc}query', { act: '2254001' }], ['{!nc}exchange', { act: '2254002', id: NaN }]]);
  }
  const trace = [];
  const result = await runSharkActivity({ farmLevel: () => 10, farmNowSeconds: () => now, magicPoolRewards: rewards,
    cgi: { callShark(channel, path, data) { trace.push([channel, path, data]); return { data: { ecode: 0 } }; } },
  }, id);
  assert.equal(result.status, 'error');
  assert.equal(result.actions, 0);
  assert.deepEqual(trace, [['nc', 'query', { act: '2254001' }]]);
});
