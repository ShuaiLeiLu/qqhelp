import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { moduleConstants, readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { SharkActivitySchedule } from '../src/shark/activitySchedule.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { runSharkPlugin } from '../src/shark/engine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS } from '../src/config.ts';

const at = time => Date.parse(time + '+08:00') / 1000;
const options = { enable_activity: true, farm_month_signin: true, pasture_month_signin: true };
const farm = 'Farm30MonthSignin', pasture = 'PastureMonthSignin';

function fixture(edition, start) {
  let seconds = at(start);
  const calls = [];
  const schedule = new SharkActivitySchedule(edition);
  const failed = new Set();
  const run = (rule = options) => runSharkPlugin(edition === 'tomato' ? '农•活动[番茄]@0.0.1' : '活动[戒]@2.7.1',
    rule, { runActivities: merged => schedule.run(merged, () => seconds, async id => {
      calls.push(id);
      return { status: failed.has(id) ? 'error' : 'online', actions: 0 };
    }) });
  return { calls, failed, run, set: time => { seconds = at(time); } };
}

for (const [edition, dir, dispatcher, folder, retry] of [
  ['tomato','农•活动[番茄]@0.0.1','src/activity.jsc','src/activities',3600],
  ['ring','活动[戒]@2.7.1','main.jsc','src',300],
]) test(edition + ' 活动抛异常后的两条日志、失败状态和下一轮', async () => {
  const artifact = path => readFunctions(readFileSync(new URL('../../../_shark/' + dir + '/' + path, import.meta.url)));
  const execute = artifact(dispatcher).rows.find(row => row.name === 'executeActivity').source;
  const [activityName] = moduleConstants(artifact(folder + '/' + farm + '.jsc'));
  const fault = new TypeError('模拟读取失败');
  const expected = [], actual = [];
  let failed = true;
  const activity = {activityName, activityLogic() { if (failed) throw fault; return 'ok'; }};
  const results = new Map();
  const bindings = {activity, ErrCode:{FAILED:'error'}, MAX_FAIL_PER_RUN:2,
    state:{results,failCounts:new Map()}, activityExecuteResult:results, logger:{error:value=>expected.push(value)}};
  const schedule = new SharkActivitySchedule(edition);
  let seconds = at('2030-01-03T20:05:00'), calls = 0;
  const run = () => schedule.run({enable_activity:true,farm_month_signin:true}, () => seconds, async id => {
    assert.equal(id, farm);
    calls++;
    return {status:activity.activityLogic() === 'ok' ? 'online' : 'error', actions:0};
  }, value => actual.push(value));
  const status = () => edition === 'tomato'
    ? schedule.tomatoPanel(new Set()).activities.find(row => row.name === activityName).status
    : schedule.getShowData().activityDatas.find(row => row.name === activityName).status;
  const reference = () => runInNewContext(execute + '\nexecuteActivity([activity])', bindings);
  assert.equal((await reference()).length, 1);
  assert.equal((await run()).ok, false);
  const errors = () => actual.filter(line => line === fault || line === fault.message || String(line).endsWith('运行出错!'));
  assert.deepEqual(errors(), expected);
  assert.equal(errors().length, 2);
  assert.equal(status(), edition === 'tomato' ? '失败' : '执行出错');
  failed = false;
  seconds += retry - 1;
  await run();
  assert.equal(calls, 1);
  seconds++;
  assert.equal((await reference()).length, 0);
  assert.equal((await run()).ok, true);
  assert.equal(calls, 2);
  assert.deepEqual(errors(), expected);
  assert.equal(status(), edition === 'tomato' ? '成功' : '执行完毕');

  const logs = [];
  const session = {qq:'42',uId:'43',loggedIn:true,authMode:()=>'oauth',now:()=>seconds*1000};
  const worker = new AccountWorker(7,session,{setPacing() {}},{},{
    push:(account, channel, line)=>logs.push([account, channel, line]),
  },FARM_DEFAULTS,RANCH_DEFAULTS,GLOBAL_DEFAULTS);
  const plugin = sharkPluginById(dir);
  const rule = Object.fromEntries(Object.keys(plugin.defaultRule).map(key=>[key,false]));
  Object.assign(rule, {enable_activity:true, farm_zhoukouling:true});
  worker.activitySchedules.set(plugin.id, new SharkActivitySchedule(edition, '42', {
    run:async () => {throw fault;},
  }));
  const round = await worker.runShark(plugin.id, rule);
  assert.equal(round.ok, false);
  const weeklyName = edition === 'tomato' ? '农场周口令' : '周口令';
  assert.deepEqual(logs.filter(([, , line]) => line.includes('运行出错!') || line.includes(fault.message)), [
    [7,'farm',weeklyName + '运行出错!'], [7,'farm',edition === 'tomato' ? fault.message : String(fault)],
  ]);
});
const onlySignins = { ...Object.fromEntries(Object.keys(sharkPluginById('农•活动[番茄]@0.0.1').defaultRule).map(key => [key, false])), ...options };

test('番茄同场第二次失败逐项记录原因，次场重新计数', async () => {
  const source = path => readFunctions(readFileSync(new URL('../../../_shark/农•活动[番茄]@0.0.1/' + path, import.meta.url)));
  const original = source('src/activity.jsc');
  const execute = original.rows.find(row => row.name === 'executeActivity').source;
  const start = original.rows.find(row => row.name === 'runActivityAuto').source;
  const activities = [farm, pasture].map(id => ({
    activityName:moduleConstants(source('src/activities/' + id + '.jsc'))[0],
    activityLogic:()=>'error',
  }));
  const expected = [], actual = [], schedule = new SharkActivitySchedule('tomato');
  const state = {results:new Map(),failCounts:new Map(),doneSlots:new Set()};
  let now, resume;
  const allActivitys = Array.from({length:110}, (_, index) => activities[index] ?? {activityLogic:()=>'ok'});
  const sandbox = {state,allActivitys,ErrCode:{FAILED:'error'},MAX_FAIL_PER_RUN:2,RETRY_SECONDS:3600,
    RUN_SLOTS:[{hour:6,key:6,name:'早上6点场'},{hour:16,key:16,name:'下午4点场'}],
    dayKey:()=>1,time:{getTime:()=>now,getHours:()=>new Date(now*1000+28800000).getUTCHours()},
    logger:{log:line=>expected.push(line),error:assert.fail},
    delay:()=>new Promise(resolve=>{resume=resolve;})};
  for (const [time, newSlot] of [['06:00:00',true],['07:00:00',false],['16:00:00',true]]) {
    now = at('2030-01-03T'+time);
    if (newSlot) runInNewContext(execute + '\n' + start + '\nrunActivityAuto()', sandbox);
    else resume();
    await new Promise(setImmediate);
    const calls = [];
    await schedule.run(options, () => at('2030-01-03T'+time), async id => {
      calls.push(id);
      return {status:'error',actions:0};
    }, line=>actual.push(line));
    assert.deepEqual(calls,[farm,pasture]);
    assert.deepEqual(actual,expected);
    for (const row of schedule.tomatoPanel(new Set()).activities.filter(row=>calls.includes(row.module))) {
      assert.equal(row.status,'失败');
    }
  }
  assert.equal(actual.filter(line=>line.includes('本场不再重试')).length,2);
});

test('番茄按账户规则、两个场次及失败上限运行', async () => {
  const f = fixture('tomato', '2030-01-03T05:59:59');
  f.failed.add(farm);
  await f.run(onlySignins);
  f.set('2030-01-03T06:00:00');
  await f.run({ ...onlySignins, enable_activity: false });
  assert.deepEqual(f.calls, []);
  await f.run(onlySignins);
  assert.deepEqual(f.calls.splice(0), [farm, pasture]);
  f.set('2030-01-03T06:59:59');
  await f.run(onlySignins);
  assert.deepEqual(f.calls, []);
  f.set('2030-01-03T07:00:00');
  await f.run(onlySignins);
  f.set('2030-01-03T08:00:00');
  await f.run(onlySignins);
  assert.deepEqual(f.calls.splice(0), [farm]);
  f.set('2030-01-03T16:00:00');
  f.failed.clear();
  await f.run(onlySignins);
  assert.deepEqual(f.calls.splice(0), [farm, pasture]);
  f.set('2030-01-04T06:00:00');
  await f.run(onlySignins);
  assert.deepEqual(f.calls, [farm, pasture]);
});

for (const earlyWarningTips of [true,false]) test('戒版跨 20 点的场次日志与预警，提示=' + earlyWarningTips, async () => {
  const bytes = readFileSync(new URL('../../../_shark/活动[戒]@2.7.1/main.jsc',import.meta.url));
  const loop = readFunctions(bytes).rows.find(row=>row.name==='executeActivityUntilNotFailed').source;
  const schedule = new SharkActivitySchedule('ring');
  const original = [], local = [], waits = [];
  let now = at('2030-01-03T19:56:00'), exchange = false, warning = false, resume;
  let fail = true;
  const host = {
    allActivitys:[farm], isExchangeTime:()=>exchange, player:{rule:{earlyWarningTips}},
    warning:{enabled:()=>warning,start:()=>{warning=true;},stop:()=>{warning=false;}},
    logger:{log:message=>original.push(message)}, executeActivity:async items=>fail ? items : [],
    delay:seconds=>{waits.push(seconds);return new Promise(resolve=>{resume=resolve;});},
  };
  const run = async () => {
    await schedule.run({farm_month_signin:true,earlyWarningTips},()=>now,async id=>{
      assert.equal(id,farm);
      return {status:fail ? 'error' : 'online',actions:0};
    },line=>local.push(line));
    assert.deepEqual(local,original);
    assert.equal(schedule.getShowData().warning,warning);
  };
  const first = runInNewContext(loop+'\nexecuteActivityUntilNotFailed()',host);
  await new Promise(setImmediate);
  await run();
  assert.equal(warning,earlyWarningTips);
  now += 300;
  exchange = true;
  resume();
  await first;
  await run();
  assert.equal(original.length,1);
  assert.equal(warning,earlyWarningTips);
  fail = false;
  await runInNewContext(loop+'\nexecuteActivityUntilNotFailed()',host);
  await run();
  assert.deepEqual(waits,[300]);
  assert.equal(original.at(-1),'所有活动执行完毕');
  assert.equal(warning,false);
});

test('戒版每五分钟仅重试失败项，跨20点退出旧轮并重新执行整轮', async () => {
  const f = fixture('ring', '2030-01-03T19:54:00');
  f.failed.add(pasture);
  await f.run(options);
  f.set('2030-01-03T19:58:59');
  await f.run(options);
  assert.deepEqual(f.calls.splice(0), [farm, pasture]);
  f.set('2030-01-03T19:59:00');
  await f.run(options);
  assert.deepEqual(f.calls.splice(0), [pasture]);
  f.set('2030-01-03T20:04:00');
  await f.run(options);
  assert.deepEqual(f.calls.splice(0), [pasture]);
  f.failed.clear();
  await f.run(options);
  assert.deepEqual(f.calls.splice(0), [farm, pasture]);
  await f.run(options);
  assert.deepEqual(f.calls, []);
});

test('两版读取各自清单默认值，感恩回馈仅番茄执行', async () => {
  for (const edition of ['tomato', 'ring']) {
    const f = fixture(edition, '2030-01-03T20:00:00');
    await f.run({ enable_activity: true });
    if (edition === 'tomato') {
      assert.ok(f.calls.includes('AppFarmJingDing'));
      assert.ok(f.calls.includes('FarmBackGift'));
    } else {
      assert.deepEqual(f.calls, []);
    }
  }
});
