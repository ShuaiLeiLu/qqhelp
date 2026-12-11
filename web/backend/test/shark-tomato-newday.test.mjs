import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import JSON5 from 'json5';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { TOMATO_PLUGIN } from '../src/shark/tomatoRoster.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const plugin = sharkPluginById(TOMATO_PLUGIN);
const ring = sharkPluginById('活动[戒]@2.7.1');
const at = time => Date.parse(time + '+08:00');
const loaded = at('2030-01-03T23:59:58');
const due = at('2030-01-04T00:00:01');
const morning = at('2030-01-09T06:05:00');
const period = { start: morning / 1000 - 86400, end: morning / 1000 + 86400 };
const pkg = new URL('../../../_shark/' + TOMATO_PLUGIN + '/', import.meta.url);
const read = name => readFileSync(new URL(name, pkg));

function fixture(t, options = {}) {
  const clock = { wall: loaded, game: morning };
  t.mock.method(Date, 'now', () => clock.wall);
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const calls = [], results = [];
  const rule = Object.fromEntries(Object.keys(plugin.defaultRule).map(k => [k, false]));
  Object.assign(rule, { enable_activity: true, farm_spring: true });
  const saved = { enabled: true, rule };
  const account = { awarded: false };
  const ctx = {
    qq: t.name, uId:'101', farm:{}, farmNowSeconds:() => Math.floor(clock.game / 1000),
    magicPoolRewards:{ activityWindows:{ActivitySpringFestivalGiftEntranceController:period, mc_act_qlmcz:period} },
    cgi:{ async callShark(channel, path, fields) {
      calls.push([channel, path, fields.act]);
      switch (fields.act) {
        case '2293001': return { data:{ecode:options.homeCode?.() ?? 0,award1:Number(account.awarded),award2:1} };
        case '2293002':
          assert.equal(fields.id,1); assert.equal(account.awarded,false);
          account.awarded=true;
          if (options.onAward) await options.onAward();
          return { data:{ecode:0,pkg:[]} };
        default: throw Error('Unexpected action ' + fields.act);
      }
    } },
  };
  // Use the ordinary 20s poll entry; only the account, clock and transport are fixtures.
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session:{qq:ctx.qq,uId:ctx.uId,loggedIn:true}, workGate:() => () => true, canWork:() => true,
    farmNowSec:ctx.farmNowSeconds, nativeCtx:() => ctx, gamedata:{magicPoolRewards:ctx.magicPoolRewards},
    activitySchedules:new Map(), sharkRestartAt:new Map(),
    sharkConfigProvider:() => ({[plugin.id]:saved}), onSharkRunResult:(_id,r) => results.push(r),
    log:(_channel,message) => {
      if (!/活动模块开始执行|所有活动执行完毕|分钟后重新尝试|本场不再重试/.test(message) || message.startsWith('活动插件调度失败')) throw Error(message);
    },
  });
  return { worker, clock, saved, calls, results, account, tick:() => worker.checkSharkActivities(),
    schedule:() => worker.activitySchedules.get(plugin.id), panel:() => worker.getTomatoActivityPanel() };
}

test('番茄原包 newday 与活动空闲换日的作用范围', () => {
  assert.equal(JSON5.parse(read('shark.json5').toString()).restart,'newday');
  const main = readFunctions(read('main.jsc')).rows.find(r => r.name === 'pluginMain').source;
  for (const enabled of [true,false,undefined]) {
    const calls=[];
    runInNewContext('('+main+')()', {player:{rule:{enable_activity:enabled}},logger:{log(){}},TICK_SECONDS:20,
      runActivityAuto:()=>calls.push('activity'), delay:seconds=>{calls.push(seconds);return new Promise(()=>{});} });
    assert.deepEqual(calls,enabled === false ? [20] : ['activity',20]);
  }
  const fn = readFunctions(read('src/activity.jsc')).rows.find(r => r.name === 'runActivityAuto').source;
  const state = {running:false,cycleDay:'old',doneSlots:new Set(['am']),results:new Map([['A',0]]),lastTs:123};
  const call = () => runInNewContext('('+fn+')()', {state,dayKey:() => 'new',time:{getHours:() => 0},RUN_SLOTS:[{hour:6,key:'am'}]});
  state.running = true; call(); assert.equal(state.cycleDay,'old'); assert.equal(state.doneSlots.size,1);
  state.running = false; call(); assert.equal(state.cycleDay,'new'); assert.equal(state.doneSlots.size,0);
  assert.equal(state.results.get('A'),0); assert.equal(state.lastTs,123);
});

test('普通轮询用独立宿主毫秒时钟重建一次；规则、周口令和另一版不受影响',async t => {
  const f=fixture(t);
  f.saved.enabled=false; await f.tick(); assert.equal(f.schedule(),undefined);
  f.saved.enabled=true; await f.tick();
  const first=f.schedule();
  const ringSchedule={}; f.worker.activitySchedules.set(ring.id,ringSchedule);
  assert.equal(f.results[0].actions,1);
  f.clock.game=at('2030-01-10T00:00:00'); // game day advanced well before host expiry
  f.clock.wall=due-1; await f.tick();
  assert.equal(f.schedule(),first); assert.equal(f.panel().lastTs,morning/1000);
  assert.equal(f.panel().activities.find(r=>r.module==='FarmSpring').status,'成功');
  f.worker.sharkRestartAt.set(plugin.id,due+600000);
  f.clock.wall=due; await f.tick();
  const next=f.schedule(); assert.notEqual(next,first);
  assert.equal(next.weeklyCommand,first.weeklyCommand);
  assert.equal(f.worker.activitySchedules.get(ring.id),ringSchedule);
  assert.equal(f.worker.sharkRestartAt.has(plugin.id),false);
  assert.equal(f.panel().lastTs,0); assert.ok(f.panel().activities.every(r=>r.status==='等待执行'));
  await f.tick(); f.clock.wall++; await f.tick(); assert.equal(f.schedule(),next);
  assert.deepEqual(f.calls.map(c=>c[2]),['2293001','2293002']);
  // The new instance waits for game-time 06:00 and re-reads the account's grant.
  f.clock.game=at('2030-01-10T06:00:00'); await f.tick(); await f.tick();
  assert.deepEqual(f.calls.map(c=>c[2]),['2293001','2293002','2293001']);
  assert.deepEqual(f.results.map(r=>r.actions),[1,0]);
});

test('到期时已发领奖先结算，旧场次不启动下一活动',async t => {
  const issued=Promise.withResolvers(), ack=Promise.withResolvers();
  const f=fixture(t,{onAward:()=>{issued.resolve();return ack.promise;}});
  f.saved.rule.pasture_qinlaomuchangzhu=true;
  const pending=f.tick(); await issued.promise;
  const first=f.schedule(); f.clock.wall=due; f.clock.game=at('2030-01-10T00:00:00');
  await f.tick(); assert.equal(f.schedule(),first); assert.equal(f.panel().running,true);
  ack.resolve(); await pending;
  assert.equal(f.results.length,1); assert.equal(f.results[0].actions,1);
  await f.tick(); const next=f.schedule(); assert.notEqual(next,first); await f.tick(); assert.equal(f.schedule(),next);
  assert.equal(f.account.awarded,true); assert.deepEqual(f.calls.map(c=>c[2]),['2293001','2293002']);
});

test('关闭活动版块仍装载宿主，午夜首秒内启动候选落在再下一天',async t => {
  const f=fixture(t); f.saved.rule.enable_activity=false;
  await f.worker.runSharkPluginNow(plugin.id); const first=f.schedule(); assert.ok(first);
  f.clock.wall=due-500; await f.tick(); assert.equal(f.schedule(),first);
  f.clock.wall=due; await f.tick(); assert.equal(f.schedule(),first);
  f.clock.wall=due+86400000-1; await f.tick(); assert.equal(f.schedule(),first);
  f.clock.wall++; await f.tick(); assert.notEqual(f.schedule(),first); assert.deepEqual(f.calls,[]);
});

test('宿主重建丢弃旧失败队列，新上午场依保存规则检查服务端进度',async t => {
  let code=-33;
  const f=fixture(t,{homeCode:()=>code}); await f.tick();
  assert.equal(f.results[0].ok,false); assert.equal(f.panel().running,true);
  const first=f.schedule();
  f.clock.wall=due-1; f.clock.game+=3599999; await f.tick();
  assert.equal(f.schedule(),first); assert.equal(f.calls.length,1);
  // Game time is still one millisecond short of the old retry deadline.
  f.clock.wall++; code=0; await f.tick();
  assert.notEqual(f.schedule(),first); assert.equal(f.results[1].actions,1);
  assert.equal(f.panel().running,false);
  f.clock.game++; await f.tick();
  assert.deepEqual(f.calls.map(c=>c[2]),['2293001','2293001','2293002']);
});
