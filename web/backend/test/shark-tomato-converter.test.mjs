import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { moduleConstants, readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { TOMATO_PLUGIN } from '../src/shark/tomatoRoster.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const module = 'FarmPartConversion';
const artifact = readFunctions(readFileSync(new URL(
  '../../../_shark/' + TOMATO_PLUGIN + '/src/activities/' + module + '.jsc', import.meta.url)));
const [activityName,activityType,activityId,CONVERTER_DEFS] = moduleConstants(artifact);
const functions = [...new Set(artifact.rows.map(r => r.source).filter(s => /^(async )?function /.test(s)))];
const source = functions.filter(f => !functions.some(g => g !== f && g.includes(f))).join('\n');
const info = {entranceController:activityId, left_item:[{tips:'小生命瓶',id:1,num:2,jifen:3,index:4}],
  right_item:[{tips:'测试奖励',limit:1,jifen:5}]};
const end = Date.parse('2030-01-03T23:59:59+08:00') / 1000;
const client = {version:'03.00',platform:13};
const selected = ['开启自动兑换'];
const noCalls = [];
const home = 'ckdhb_exindex', convert = 'ckdhb_convert', exchange = 'ckdhb_ex';

function ledger(refuseHome) {
  const state = {score:2,item1:4,ex1:0};
  const calls = [];
  function send(fields) {
    calls.push({...fields});
    if (fields.act === home && refuseHome) return {ecode:-33};
    if (fields.act === convert) {
      assert.equal(fields.index,4);
      assert.equal(fields.num,4);
      assert.ok(state.item1 >= fields.num);
      state.item1 -= fields.num;
      state.score += 3 * fields.num / 2;
    } else if (fields.act === exchange) {
      assert.equal(fields.id,1);
      assert.equal(fields.num,1);
      assert.equal(state.ex1,0);
      assert.ok(state.score >= 5);
      state.ex1++;
      state.score -= 5;
    } else assert.equal(fields.act,home);
    return {ecode:0,...state};
  }
  return {calls,state,send};
}

for (const [name, time, selection, expected, refuseHome = false, hostTime = time.slice(3)] of [
  ['非末日', '02T22:00:00', selected, noCalls],
  ['末日20:59:59', '03T20:59:59', selected, noCalls],
  ['末日21:00:00', '03T21:00:00', selected, [home,convert,exchange,home]],
  ['末日21:29:59原始空数组', '03T21:29:59', [], [home,convert,exchange,home]],
  ['末日布尔关闭', '03T21:30:00', false, noCalls],
  ['首页拒绝仍结束本项', '03T21:30:00', selected, [home,home], true],
  ['末日宿主已到点而农场时钟未到', '03T20:59:59', selected, [home,convert,exchange,home], false, '21:00:00'],
  ['末日农场时钟已到点而宿主未到', '03T21:00:00', selected, noCalls, false, '20:59:59'],
]) test('番茄转换器双轮账本 ' + name, async t => {
  t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
  const stamp = Date.parse('2030-01-' + time + '+08:00') / 1000;
  const [hostHour, hostMinute, hostSecond] = hostTime.split(':').map(Number);
  t.mock.timers.enable({apis:['Date'], now:new Date(2030, 0, Number(time.slice(0,2)), hostHour, hostMinute, hostSecond)});
  const rule = {app_farm_partConversion:selection,app_farm_partConversion_exTime:'21:30',
    app_farm_partConversion_tools_xsmpy:['小生命瓶']};
  const reference = ledger(refuseHome), local = ledger(refuseHome);
  const ctx = {qq:t.name,uId:'1',farmNowSeconds:()=>stamp,readActivityPlayerClient:()=>client,
    magicPoolRewards:{activityWindows:{[activityId]:{start:end-86400*2,end}},activityData:{farm:[info]}},
    cgi:{callShark:(domain,path,fields)=>{
      assert.deepEqual([domain,path],['nc','cgi_common_activity']);
      return {data:local.send(fields)};
    }}};
  for (let round=0; round<2; round++) {
    const original = await runInNewContext(source+'\nactivityLogic()', {
      activityName,activityType,activityId,CONVERTER_DEFS,player:{rule,...client},cache:new Map(),logger:{log(){}},
      Date:class { getHours() { return hostHour; } },
      ErrCode:{SUCCESSED:'online',FAILED:'error'},utils:{getFarmActivityInfo:()=>[info],
        isActivityInPogress:()=>true,isActivityLastDay:()=>stamp >= end-86399},
      delayRequest:({data,url})=>{assert.equal(url,'{!nc}cgi_common_activity');return reference.send(data);},
    });
    const before = local.calls.length;
    const actual = await runSharkActivity(ctx,module,rule,TOMATO_PLUGIN);
    assert.equal(original,'online');
    assert.equal(actual.status === 'claimed' ? 'online' : actual.status, original);
    assert.equal(actual.actions, local.calls.slice(before).filter(c => c.act !== home).length);
    assert.deepEqual(local.calls,reference.calls);
    assert.deepEqual(local.state,reference.state);
  }
  assert.deepEqual(local.calls.map(c=>c.act),expected);
  assert.deepEqual(local.state,expected.includes(exchange) ? {score:3,item1:0,ex1:1} : {score:2,item1:4,ex1:0});
});
