import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { arenaAuthorized } from '../src/shark/dreamArenaPackage.ts';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { AccountWorker } from '../src/workers/scheduler.ts';

const dir = '梦幻竞技场[戒]@1.3.2';
const id = '梦幻竞技场_戒_1_3_2';
const file = name => readFileSync(new URL('../../../_shark/' + dir + '/' + name, import.meta.url));
const encrypted = file('rule.vue').toString().match(/'([A-Za-z0-9+/=]{60,})'/)[1];
const noon = Date.parse('2026-03-01T12:00:00+08:00') / 1000;
// The 09 fixed-PE replay checks T=R=1796788800532, delay=43200468 milliseconds.
const load = 1796788800532;
const due = 1796832001000;
const dayMs = 86400000;

function harness(t, rule, respond) {
  const clock = { wall: load, farm: noon };
  t.mock.method(Date, 'now', () => clock.wall);
  const calls = [], results = [], logs = [];
  const settings = { enabled: true, rule: { encrypted, ...rule } };
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    activitySchedules: new Map(), session: { loggedIn: true, qq: '91', uId: '191' },
    canWork: () => true, workGate: () => () => true, farmNowSec: () => clock.farm,
    sharkConfigProvider: () => ({ [id]: settings }),
    cgi: { async callShark(channel, path, data) {
      assert.deepEqual([channel, path], ['nc', 'cgi_dreamy_arena']);
      calls.push(data);
      return { ok: true, data: await respond(data) };
    } },
    onSharkRunResult: (_, result) => results.push(result),
    log: (_, message) => logs.push(message),
  });
  worker.onSharkConfigChanged(id);
  return { worker, clock, calls, settings, results, logs, beat: () => worker.checkDreamArena() };
}

test('固定原包 main 顶层六个独立条件调用，防守分别传 1 和 0', () => {
  assert.equal(JSON.parse(file('shark.json5')).restart, 'newday');
  const bytes = file('main.jsc');
  assert.equal(createHash('sha256').update(bytes).digest('hex'), 'bc6a3b028fc720f2ec13bf6b43ef85fbda72476ecf9270d339a2eb577de0ec10');
  const { rows, imports, atoms } = readFunctions(bytes);
  const branches = [
    ['is_time', 'main'], ['specify_qq', 'getRankList'], ['is_rank', 'isRank'],
    ['is_one', 'winTheFirstPlace'], ['auto_team', 'automaticTeam', 'b5'], ['up_team', 'automaticTeam', 'b4'],
  ];
  const atom = key => {
    assert.ok(atoms.includes(key));
    return (224 + atoms.indexOf(key)).toString(16) + '000000';
  };
  const checks = branches.map(([flag, fn, argument]) => {
    const index = imports.findIndex(row => row.name === fn && row.dependency === './src/logic.js');
    assert.ok(index >= 0);
    return '65010041' + atom('rule') + '41' + atom(flag) + (argument ? 'ea07' : 'ea06')
      + '65' + index.toString(16).padStart(2, '0') + '00' + (argument ? argument + 'ef' : 'ee') + '0e';
  });
  assert.equal(Buffer.from(rows.find(r => r.moduleRoot).code).toString('hex'), '08ea0229' + checks.join('') + '062e');
});

test('普通入口以宿主毫秒重载；业务午夜可执行定点任务，查榜仍按间隔', async t => {
  const h = harness(t, { specify_qq: '8', refreshTime: 6, is_time: true, time: '00:00:00',
    auto_team: true, autoTime: '00:00:02' }, ({act}) => {
    if (act === 'rank') return {ecode:0, rank_list:[]};
    if (act === 'index') return {ecode:0, challenge:0};
    assert.equal(act,'set'); return {ecode:0};
  });
  const {worker, clock, beat, calls, settings} = h;
  clock.farm = noon + 12 * 3600 - 2;
  await worker.dreamArenaPanel('checkAuth', {});
  assert.equal(worker.dreamArena.restartAt, 0);
  await beat();
  const old = worker.dreamArena;
  assert.equal(old.restartAt, due);
  clock.farm += 2; clock.wall = due - 1;
  await beat(); await beat();
  assert.equal(worker.dreamArena, old);
  assert.deepEqual(calls.map(x => x.act), ['rank','index']);
  settings.rule = {...settings.rule, specify_qq: '77', group1: '1,9'};
  clock.farm++; clock.wall = due;
  await worker.dreamArenaPanel('checkAuth', {});
  assert.equal(worker.dreamArena, old);
  await Promise.all([beat(), beat()]);
  const fresh = worker.dreamArena;
  assert.notEqual(fresh, old);
  assert.equal(fresh.restartAt, due + dayMs);
  assert.deepEqual(calls.map(x => x.act), ['rank','index','rank']);
  assert.ok(h.logs.at(-2).includes('QQ[77]'));
  clock.farm++; await beat();
  assert.deepEqual(calls.at(-1), {act:'set', type:4, teamInfo:7, group1:'1,9'});
  clock.farm += 5; await beat();
  assert.equal(calls.at(-1).act, 'rank');
  clock.wall = due + dayMs - 1; await beat();
  assert.equal(worker.dreamArena, fresh);
  clock.wall++; await beat(); await beat();
  assert.notEqual(worker.dreamArena, fresh);
  assert.equal(worker.dreamArena.restartAt, due + 2*dayMs);
  assert.deepEqual(calls.map(x => x.act), ['rank','index','rank','set','rank','rank']);
});

test('前一毫秒已发的 PK 先结算，重载保留五分钟业务冷却与旧轮结果', async t => {
  let release, entered;
  const pending = new Promise(resolve => { entered = resolve; });
  const target = {idx:1, rank:1, uin:7, power:0};
  const h = harness(t, {is_one:true, pkIndex:1, pkTime:5, startTime:'12:00:01'}, async ({act}) => {
    if (act === 'rank') return {ecode:0,rank_list:[target]};
    if (act === 'index') return {ecode:0,rank:3,challenge:1,rank_list:[target]};
    assert.equal(act,'pk');
    if (!release) { entered(); await new Promise(resolve => { release = resolve; }); }
    return {ecode:0,isMyWin1:1,isMyWin2:1,isMyWin3:0};
  });
  await h.beat();
  h.clock.wall = due - 1; h.clock.farm++;
  const old = h.worker.dreamArena;
  const run = h.beat(); await pending;
  h.clock.wall = due;
  await h.beat(); await h.beat();
  assert.equal(h.worker.dreamArena, old);
  assert.equal(old.retiring, true);
  assert.deepEqual(h.calls.map(x => x.act), ['rank','index','pk']);
  release(); await run;
  assert.equal(h.results.at(-1).actions, 3);
  assert.equal(h.results.at(-1).ok, true);
  await h.beat(); await h.beat();
  assert.notEqual(h.worker.dreamArena, old);
  h.clock.farm += 299; await h.beat();
  assert.equal(h.calls.length, 3);
  h.clock.farm++; await h.beat();
  assert.deepEqual(h.calls.map(x => x.act), ['rank','index','pk','rank','index','pk']);
});

// Run each packaged loop up to its first sleep, with the same clock and account as the worker.
async function originalIteration(h, names, context) {
  const fns = readFunctions(file('src/logic.jsc')).rows;
  const logic = names.map(name => fns.find(fn => fn.name === name).source).join('\n');
  const stop = new Error('end of one iteration');
  await assert.rejects(runInNewContext(logic + '\n' + names.at(-1) + '()', {
    player: { rule: h.settings.rule },
    checkAuth: code => arenaAuthorized(code, '91', h.clock.farm),
    delay: () => { throw stop; },
    ...context,
  }), err => err === stop);
}

function workerMessages(h) {
  return h.logs.map(msg => msg.replace(/^\[[^\]]+\] /u, ''));
}

test('指定 QQ 查榜按回包类型比较，保留重复项并在拒绝后等待', async t => {
  const board = { ecode:0, rank_list:[{uin:8, name:'甲', rank:2}, {uin:'9', name:'乙', rank:3}] };
  const h = harness(t, {specify_qq:'008, 8,09, 9,9,9,99', refreshTime:2}, () => board);
  const originalLogs = [];
  for (const ecode of [0, -1, 0]) {
    board.ecode = ecode;
    await originalIteration(h, ['getRank', 'getRankList'], {
      logger: { log: msg => originalLogs.push(msg) }, actpost: () => board,
    });
    await h.beat();
    assert.equal(h.results.at(-1).ok,true);
    assert.deepEqual(workerMessages(h), originalLogs);
    h.clock.farm += 2;
  }
  assert.deepEqual(h.calls.map(c => c.act), ['rank', 'rank', 'rank']);
});

for (const first of [0, '0', 7]) {
  test(`查自己排名按原包缓存和记录 ${typeof first} ${first}`, async t => {
    const responses = [{ecode:0, rank:first}, {ecode:0, rank:'7'}, {ecode:0, rank:7}, {ecode:1}];
    const query = (index) => responses[Math.min(index, responses.length - 1)];
    let localCount = 0, originalCount = 0;
    const h = harness(t, {is_rank:true, rank_refreshTime:1}, () => query(localCount++));
    const originalLogs = [], entries = new Map();
    for (const offset of [0, 1, 59, 60, 61, 120, 121, 181]) {
      h.clock.farm = noon + offset;
      await originalIteration(h, ['getTeam', 'isRank'], {
        logger: {log: msg => originalLogs.push(msg)},
        actpost: () => query(originalCount++),
        cache: {
          get(key) { const item = entries.get(key); if (item && offset < item.until) return item.value; },
          set(key, value, unit, ttl) { entries.set(key, {value, until:unit === 'now' ? offset + ttl : Infinity}); },
        },
      });
      await h.beat();
      assert.equal(localCount, originalCount, `请求次数 @${offset}s`);
      assert.deepEqual(workerMessages(h), originalLogs);
    }
  });
}

test('防守业务恰好到期仍执行一次，重载沿用未过期的 60 秒排名缓存', async t => {
  const h = harness(t, {is_rank:true, rank_refreshTime:60, up_team:true, upTime:'12:00:01'},
    ({act}) => act === 'index' ? {ecode:0, rank:7} : {ecode:0});
  await h.beat();
  h.clock.wall = due - 1;
  await h.beat();
  assert.deepEqual(h.calls.map(c => c.act), ['index']);
  h.clock.wall++; h.clock.farm++;
  await Promise.all([h.beat(), h.beat()]);
  assert.deepEqual(h.calls.map(c => c.act), ['index','set']);
  assert.deepEqual(h.calls[1], {act:'set', type:4, teamInfo:7});
  h.clock.farm += 59; await h.beat();
  assert.equal(h.calls.length, 2);
  h.clock.farm++; await h.beat();
  assert.deepEqual(h.calls.map(c => c.act), ['index','set','index']);
});

test('重载等待旧读返回，切换前不再派发后续挑战；新规则只启动查榜', async t => {
  let release, entered;
  const waiting = new Promise(resolve => { entered = resolve; });
  const h = harness(t, {is_one:true, pkIndex:1, startTime:'12:00:01'}, async ({act}) => {
    assert.equal(act,'rank');
    if (!release) { entered(); await new Promise(resolve => { release = resolve; }); }
    return {ecode:0, rank_list:[{rank:1,uin:7,power:0}]};
  });
  await h.beat();
  h.clock.wall = due - 1; h.clock.farm++;
  const old = h.beat(); await waiting;
  h.settings.rule = { encrypted, specify_qq:'7' };
  h.clock.wall++; await h.beat();
  release(); await old;
  assert.equal(h.calls.length, 1);
  await h.beat(); await h.beat();
  assert.deepEqual(h.calls.map(c => c.act), ['rank','rank']);
  assert.ok(h.logs.at(-2).includes('QQ[7]'));
});

test('规则全关仍装载 newday，停工和手动入口均不消费候选', async t => {
  const h = harness(t, {}, () => assert.fail('空入口不应请求'));
  h.settings.enabled = false;
  await h.beat(); assert.equal(h.worker.dreamArena.restartAt, 0);
  h.settings.enabled = true; h.worker.onSharkConfigChanged(id);
  h.clock.wall = due - 1;
  await h.beat();
  const old = h.worker.dreamArena;
  assert.equal(old.restartAt, due + dayMs); // 装载发生在新历日的第一秒内。
  h.clock.wall = due + dayMs;
  h.worker.canWork = () => false;
  await h.beat();
  await h.worker.runSharkPluginNow(id);
  assert.equal(h.worker.dreamArena, old);
  h.worker.canWork = () => true;
  await h.beat(); await h.beat();
  assert.equal(h.worker.dreamArena.restartAt, due + 2*dayMs);
  assert.equal(h.calls.length, 0);
});

test('首次普通装载按已保存的六项规则启动，手动覆盖不占用宿主截止点', async t => {
  const h = harness(t, {specify_qq:'8'}, ({act}) =>
    act === 'rank' ? {ecode:0,rank_list:[]} : {ecode:0,rank:5});
  await h.worker.runSharkPluginNow(id,{specify_qq:'',is_rank:true});
  assert.deepEqual(h.calls.map(c => c.act), ['index']);
  assert.equal(h.worker.dreamArena.restartAt, 0);
  await h.beat();
  assert.deepEqual(h.calls.map(c => c.act), ['index','rank']);
  assert.equal(h.worker.dreamArena.restartAt, due);
});
