import assert from 'node:assert/strict';
import test from 'node:test';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import vm from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { SharkTimeFarmRunner } from '../src/shark/timeFarm.ts';

const home = [
  { landid: 8, a: 6085, b: 1, s: 1, q: 9800 },
  { landid: 11, a: 6085, b: 6 }, { landid: 19, a: 0, b: 7 }, { landid: 25, a: 0, b: 0 },
];
const ok = data => ({ ok: true, raw: '', message: 'ok', data: { ecode: 0, ...data } });
function setup(replies) {
  const calls = [];
  const snapshots = [];
  const runner = new SharkTimeFarmRunner({
    now: () => 10_000, owner: () => ({ qq: 'demo', uid: 'demo' }), isFarmVip: () => false,
    cropGrowth: () => [1000, 10000, 18000],
    cgi: { async callShark(channel, path, fields) {
      calls.push([channel, path, fields]);
      const next = replies.shift();
      assert.ok(next, 'unexpected request');
      if (next instanceof Error) throw next;
      return next;
    } },
    onHome: data => snapshots.push(data), onAction() {},
    runYard: assert.fail, readState: assert.fail, saveState: assert.fail,
  });
  return { runner, calls, snapshots };
}
const index = (plots = home) => ok({ res: { farmlandstatus: plots } });

test('面板状态回读只取账号缓存，同秒两次读首页也有不同版本，庭院刷新只执行一次', async () => {
  const { runner, calls } = setup([index(), index()]);
  const plugin = sharkPluginById('农•时光[番茄]@0.0.1');
  const worker = Object.create(AccountWorker.prototype);
  worker.sharkTimeFarm = runner;
  worker.sharkJieqiSteal = { panelSnapshot: () => ({ logs: [], syncRevision: 0 }) };
  worker.farmNowSec = () => 10000;
  worker.status = { farm: { timeLands: [] } };
  worker.session = { loggedIn: true };
  worker.sharkConfigProvider = () => ({ [plugin.id]: { enabled: true, rule: {} } });
  let yardReads = 0;
  const visitors = { rooms: [], npcs: [{ name: '甲', where: '闲逛', hobby: '-', gift: '1/2' }] };
  worker.getTimeYardData = async includeVisitors => {
    assert.equal(includeVisitors, true);
    yardReads++; return { ok: true, level: 2, silver: 100, visitors };
  };

  for (let i = 0; i < 2; i++) {
    await runner.panel('refresh', {});
    const snapshot = worker.getTimePluginState();
    assert.equal(snapshot.homeRevision, i + 1);
    assert.equal(snapshot.homeAt, 10000);
  }
  assert.equal((await worker.runTimePanelAction('yard')).ok, true);
  for (let i = 0; i < 30; i++) {
    assert.deepEqual(worker.getTimePluginState().yard, { revision: 1, syncAt: 10000, ok: true, direction: '', level: 2, silver: 100, visitors });
  }
  assert.equal(yardReads, 1);
  worker.getTimeYardData = async () => ({ ok: false, level: 0, silver: 0 });
  worker.farmNowSec = () => 10100;
  const failure = await worker.runTimePanelAction('yard');
  assert.equal(failure.actions, 0);
  assert.equal(failure.ok, false);
  assert.deepEqual(worker.getTimePluginState().yard, { revision: 2, syncAt: 10100, ok: false, direction: '庭院信息获取失败', level: 2, silver: 100, visitors });
  worker.getTimeYardData = async () => { throw Error('模拟读取异常'); };
  assert.equal((await worker.runTimePanelAction('yard')).summary, '模拟读取异常');
  assert.equal(worker.getTimePluginState().yard.direction, '模拟读取异常');
  const emptyVisitors = { rooms: [], npcs: [] };
  worker.getTimeYardData = async () => ({ ok: true, level: 3, silver: 0, visitors: emptyVisitors });
  assert.equal((await worker.runTimePanelAction('yard')).ok, true);
  assert.deepEqual(worker.getTimePluginState().yard, { revision: 4, syncAt: 10100, ok: true, direction: '', level: 3, silver: 0, visitors: emptyVisitors });
  assert.deepEqual(calls.map(([, , fields]) => fields), [{ act: 'index' }, { act: 'index' }]);
});

test('面板刷新只读，收获只提交成熟作物实际地号，逐块铲除不会写到别的地块', async () => {
  for (const [action, land, expected] of [['refresh', undefined, []], ['harvest', undefined, [11]], ['dig', 8, [8]], ['ripen', 11, []]]) {
    const replies = [index(), ...expected.map(() => ok({})), ...(action === 'refresh' ? [] : [index()])];
    const { runner, calls, snapshots } = setup(replies);
    assert.equal((await runner.panel(action, {}, land)).ok, true);
    assert.deepEqual(calls.filter(c => c[2].act !== 'index').map(c => c[2]), expected.map(landid => ({ act: action, landid })));
    assert.equal(snapshots.length, 1);
    assert.equal(replies.length, 0);
  }
});

for (const [action, offset] of [['harvest', 9292], ['dig', 11143], ['ripen', 12708]]) {
  test(action + ' 首次查询缺少地块时仅再刷新面板，刷新后的成熟作物不触发写入', async () => {
    const base = new URL('../../../_shark/农•时光[番茄]@0.0.1/src/', import.meta.url);
    const source = (name, hash, offset) => {
      const bytes = readFileSync(new URL(name, base));
      assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
      return readFunctions(bytes).rows.find(row => row.offset === offset).source;
    };
    const button = source('handle.jsc', '0e31ce64b477b72241776be2de2e37d672a338fc093baaf9705050870acd4161', offset);
    const batch = source('plantEngine.jsc', '68675e4df0b7df0105f63a1aef5d3e28209078ba1c14fcef2110ec813ffc11e8', 49837);
    const originalCalls = [], finalSync = Promise.withResolvers();
    const started = await vm.runInNewContext(batch + '\n(' + button + ')()', {
      ncApi: { timeSpaceIndex() { originalCalls.push('index'); return { res: {} }; } },
      runTimeSync(force) { assert.equal(force, true); originalCalls.push('index'); finalSync.resolve(); },
      logger: { log() {}, error: assert.fail },
    });
    assert.equal(started.started, true);
    await finalSync.promise;
    assert.deepEqual(originalCalls, ['index', 'index']);
    const { runner, calls, snapshots } = setup([ok({ res: {} }), index()]);
    const result = await runner.panel(action, {});
    assert.deepEqual([result.ok, result.actions], [false, 0]);
    assert.deepEqual(calls.map(call => call[2].act), originalCalls);
    assert.equal(snapshots.length, 1);
    assert.deepEqual(snapshots[0].res.farmlandstatus, home);
    assert.equal(runner.snapshot().homeRevision, 1);
  });
}

test('批量铲除回读后只补残留；写入不明后保留待核对地块', async () => {
  const partial = home.map(plot => plot.landid === 8 ? plot : { ...plot, a: 0, b: 0 });
  for (const uncertain of [false, true]) {
    const { runner, calls } = setup([index(), uncertain ? { ok: false, raw: '', message: 'timeout' } : ok({}),
      index(partial), ...(uncertain ? [] : [ok({}), index([])])]);
    assert.equal((await runner.panel('dig', {})).ok, !uncertain);
    assert.deepEqual(calls.filter(c => c[2].act === 'dig').map(c => c[2].landid), uncertain ? ['8,11,19,25'] : ['8,11,19,25', 8]);
  }
});

test('原包手动批铲包括空地，补铲按回读地块顺序，指定空地只提交一次', async () => {
  const base = new URL('../../../_shark/农•时光[番茄]@0.0.1/src/', import.meta.url);
  function source(file, hash, offset, end) {
    const bytes = readFileSync(new URL(file, base));
    assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
    const body = bytes.map(byte => byte ^ 123).subarray(offset);
    assert.ok(body.indexOf(end) > 0);
    return body.subarray(0, body.indexOf(end) + end.length).toString();
  }
  const callback = source('handle.jsc','0e31ce64b477b72241776be2de2e37d672a338fc093baaf9705050870acd4161',10514,'\n  }');
  const batch = source('plantEngine.jsc','68675e4df0b7df0105f63a1aef5d3e28209078ba1c14fcef2110ec813ffc11e8',49837,'\n}');
  for (const lanid of [undefined, 25]) {
    const log = [], replies = [], homes = [home, [...home].reverse()];
    const read = () => {
      const list = homes.shift() ?? [];
      replies.push(index(list));
      log.push('index');
      return {res:{farmlandstatus:list}};
    };
    const write = id => { log.push(id); replies.push(ok({})); return {ecode:0}; };
    await vm.runInNewContext(batch + '\n(' + callback + ')()', {
      lanid, logger:{log(){},error:assert.fail}, addTimeLog(){}, runTimeSync:read,
      timeDig:id => { write(id); return true; }, ncApi:{timeSpaceIndex:read,timeSpaceDig:write},
    });
    const { runner, calls } = setup(replies);
    assert.equal((await runner.panel('dig', {}, lanid)).ok, true);
    assert.deepEqual(calls.map(([, , fields]) => fields.landid ?? fields.act), log);
    assert.equal(replies.length, 0);
  }
});

test('手动秒熟未选肥时按阶段先选足量单件有机肥，自动模式保持关闭', async () => {
  const { runner, calls } = setup([index(), ok({ res: [{ tId: 1, amount: 999 }, { tId: 30, tName: '有机肥', amount: 1 }, { tId: 31, tName: '有机肥', amount: 1 }] }),
    ok({}), ok({}), index()]);
  assert.equal((await runner.panel('ripen', { time_auto_ripen: false }, 8)).actions, 2);
  assert.deepEqual(calls.filter(c => c[2].act === 'fertilize').map(c => c[2]), [
    { act: 'fertilize', landid: 8, toolid: 30 }, { act: 'fertilize', landid: 8, toolid: 31 },
  ]);
});

test('未选秒熟工具时按有机肥名称及归一化编号选择，同编号取末行数量', async () => {
  const bag = [{ tId: 30, amount: 2 }, { tId: 31, amount: 3, tName: '有机肥' },
    { tId: 31, amount: 0, tName: '有机肥' }, { tId: '32', amount: 2, tName: '有机肥' }];
  const {runner, calls} = setup([index(), ok({res:bag}), ok({}), ok({}), index()]);
  assert.equal((await runner.panel('ripen', {}, 8)).actions, 2);
  assert.deepEqual(calls.filter(c => c[2].act === 'fertilize').map(c=>c[2].toolid), [32,32]);
});

test('控分查询失败发布失败原因并保留上次分数与商店，恢复后清掉原因', async () => {
  const season = ok({score:70,seedList:[]});
  const {runner} = setup([season,ok({tasks:[]}),ok({crop:[]}),ok({sun:15,itemList:[{itemId:13,price:20,buyTimes:1}]}),
    ok({ecode:-1}),ok({score:90,seedList:[]}),ok({tasks:[]}),ok({crop:[]})]);
  await runner.panel('score',{jq_score_enable:true,jq_exchange:[13]});
  await runner.panel('score',{jq_score_enable:true});
  const failed = runner.snapshot().score;
  assert.deepEqual([failed.direction,failed.score,failed.sun,failed.shop.length],['查询节气订单失败',70,15,1]);
  await runner.panel('score',{jq_score_enable:true});
  const fresh = runner.snapshot().score;
  assert.deepEqual([fresh.direction,fresh.score,fresh.sun],['',90,15]);
});

test('手动控分遵守独立开关；授权失效时停止，不回读、不补发', async () => {
  const { runner, calls } = setup([index(), { ok: false, authExpired: true, message: '授权失效', raw: '' }]);
  assert.equal((await runner.panel('score', { jq_score_enable: false })).actions, 0);
  assert.equal(calls.length, 0);
  assert.equal((await runner.panel('harvest', {})).authExpired, true);
  assert.deepEqual(calls.map(c => c[2].act), ['index', 'harvest']);
});

test('同一地块回包在原包 handle 收获回调和本地动作中产生相同的地号序列', async () => {
  const base = new URL('../../../_shark/农•时光[番茄]@0.0.1/', import.meta.url);
  const bytes = readFileSync(new URL('src/handle.jsc', base));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), '0e31ce64b477b72241776be2de2e37d672a338fc093baaf9705050870acd4161');
  const decoded = bytes.map(byte => byte ^ 123);
  // The engine stores debug source following its bytecode. Decode only this pinned callback.
  const from = 8611;
  const end = decoded.indexOf(Buffer.from('\n  }'), from);
  assert.ok(end > from);
  const callback = decoded.subarray(from, end + 4).toString('utf8');
  const list = home.concat({ landid: 28, a: 6120, b: 6 }, { landid: 29, a: 6120, b: 6 });
  const results = { 11: {ecode:-1, direction:'作物已被收取'}, 28: {ecode:1}, 29: {ecode:'0'} };
  for (const lanid of [undefined, 11, 8]) {
    const original = [], originalLogs = [];
    const run = vm.runInNewContext('(' + callback + ')', {
      lanid, logger: { log(message) { originalLogs.push(message); }, error: assert.fail }, runTimeSync() {},
      ncApi: { timeSpaceIndex: () => ({ res: { farmlandstatus: list } }),
        timeSpaceHarvest(id) { original.push(id); return results[id]; } },
    });
    await run();
    const { runner, calls } = setup([index(list), ...original.map(id => ok(results[id])), index([])]);
    const result = await runner.panel('harvest', {}, lanid);
    assert.equal(result.ok, original.every(id => Number(results[id].ecode) === 0));
    assert.equal(result.actions, original.filter(id => Number(results[id].ecode) === 0).length);
    assert.deepEqual(runner.snapshot().logs.map(entry => entry.text).reverse(), originalLogs);
    assert.deepEqual(calls.filter(([, , body]) => body.act === 'harvest').map(([, , body]) => body.landid), original);
  }
});

test('手动地块动作遇异常记录原因，再刷新一次；部分收获不重放', async () => {
  const file = new URL('../../../_shark/农•时光[番茄]@0.0.1/src/handle.jsc', import.meta.url);
  const bytes = readFileSync(file);
  assert.equal(createHash('sha256').update(bytes).digest('hex'), '0e31ce64b477b72241776be2de2e37d672a338fc093baaf9705050870acd4161');
  const functions = readFunctions(bytes).rows;
  for (const [action,offset,partial] of [['harvest',9292,false], ['dig',11143,false], ['ripen',12708,false], ['harvest',9292,true]]) {
    const error = new Error('连接中断');
    const plots = [...home,{landid:28,a:6085,b:6},{landid:29,a:6085,b:6}];
    const originalCalls = [], originalLogs = [], synced = Promise.withResolvers();
    const callback = functions.find(row => row.offset === offset).source;
    const original = vm.runInNewContext('(' + callback + ')', {
      ncApi:{
        timeSpaceIndex() { originalCalls.push('index'); if (!partial) throw error; return {res:{farmlandstatus:plots}}; },
        timeSpaceHarvest(id) { originalCalls.push(id); if (id === 28) throw error; return {ecode:0}; },
      },
      logger:{log:m => originalLogs.push(m), error:m => originalLogs.push(m)},
      runTimeSync(force) { assert.equal(force,true); originalCalls.push('index'); synced.resolve(); },
    });
    assert.equal((await original()).started,true);
    await synced.promise;
    const {runner,calls,snapshots} = setup(partial ? [index(plots),ok({}),error,index([])] : [error,index([])]);
    const result = await runner.panel(action,{});
    assert.equal(result.ok,false);
    assert.equal(result.actions,partial ? 1 : 0);
    assert.deepEqual(calls.map(([, ,fields]) => fields.landid ?? fields.act),originalCalls);
    assert.deepEqual(runner.snapshot().logs.map(entry => entry.text).reverse(),originalLogs);
    assert.equal(snapshots.length,1);
  }
  const {runner,calls} = setup([index([]),new Error('最终刷新失败')]);
  await assert.rejects(runner.panel('harvest',{}), /最终刷新失败/);
  assert.equal(calls.length,2);
});

test('账号按钮入口拦截未授权、停用、非法地号与并发点击', async () => {
  const worker = Object.create(AccountWorker.prototype);
  const plugin = sharkPluginById('农•时光[番茄]@0.0.1');
  const saved = { enabled: false, rule: { enable_time: true } };
  const calls = [];
  let release;
  worker.session = { loggedIn: false };
  worker.sharkConfigProvider = () => ({ [plugin.id]: saved });
  worker.farmEngine = { withTimeLands: job => job() };
  worker.sharkTimeFarm = { async panel(action, rule, landid) {
    calls.push([action, rule.time_scheme, landid]);
    await new Promise(resolve => { release = resolve; });
    return { ok: true, actions: 1, summary: '完成' };
  } };
  assert.equal((await worker.runTimePanelAction('dig', 8)).ok, false);
  worker.session.loggedIn = true;
  assert.equal((await worker.runTimePanelAction('dig', 8)).ok, false);
  saved.enabled = true;
  for (const id of [0, -1, '8', null]) assert.equal((await worker.runTimePanelAction('dig', id)).ok, false);
  assert.deepEqual(calls, []);
  const first = worker.runTimePanelAction('dig', 8);
  assert.equal((await worker.runTimePanelAction('dig', 8)).ok, false);
  const finishFirst = release;
  const second = worker.runTimePanelAction('ripen', 8);
  const finishSecond = release;
  const third = worker.runTimePanelAction('dig', 9);
  release();
  assert.equal((await third).ok, true);
  assert.equal((await worker.runTimePanelAction('dig', 8)).ok, false);
  finishSecond();
  finishFirst();
  assert.equal((await first).ok, true);
  assert.equal((await second).ok, true);
  assert.deepEqual(calls, [['dig', '3', 8], ['ripen', '3', 8], ['dig', '3', 9]]);
});

test('控分在首次查询未返回时连续两次确认启动，只进入一次业务', async () => {
  const base = new URL('../../../_shark/农•时光[番茄]@0.0.1/src/', import.meta.url);
  const load = (file, hash, offset) => {
    const bytes = readFileSync(new URL(file, base));
    assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
    return readFunctions(bytes).rows.find(row => row.offset === offset).source;
  };
  const handler = load('handle.jsc', '0e31ce64b477b72241776be2de2e37d672a338fc093baaf9705050870acd4161', 7705);
  const score = load('plantEngine.jsc', '68675e4df0b7df0105f63a1aef5d3e28209078ba1c14fcef2110ec813ffc11e8', 158070);
  const query = Promise.withResolvers();
  let originalRuns = 0, localRuns = 0;
  const original = vm.runInNewContext('let jqRunning = false;\n' + score + '\n(' + handler + ')', {
    player:{rule:{jq_score_enable:true}}, jqActiveSrc:() => ({}), jqQuery() { originalRuns++; return query.promise; },
    jqSnapshot() {}, addTimeLog() {}, logger:{error:assert.fail},
  });
  const worker = Object.create(AccountWorker.prototype);
  const plugin = sharkPluginById('农•时光[番茄]@0.0.1');
  worker.session = {loggedIn:true};
  worker.sharkConfigProvider = () => ({[plugin.id]:{enabled:true, rule:{jq_score_enable:true}}});
  worker.farmEngine = {withTimeLands: job => job()};
  worker.sharkTimeFarm = {async panel() { localRuns++; await query.promise; return {ok:true}; }};
  for (let i = 0; i < 2; i++) {
    assert.equal((await original()).started, true);
    const ack = await worker.runTimePanelAction('score', i === 0 ? undefined : 8, true);
    assert.deepEqual(ack, { ok:true, actions:0, summary:'节气控分已开始执行，稍后自动刷新' });
  }
  assert.deepEqual([originalRuns,localRuns],[1,1]);
  query.resolve(false);
});

test('手动收获在业务回包前确认启动，执行期间拒绝重入，拒收后仍可再次启动', async () => {
  const file = new URL('../../../_shark/农•时光[番茄]@0.0.1/src/handle.jsc', import.meta.url);
  const bytes = readFileSync(file);
  assert.equal(createHash('sha256').update(bytes).digest('hex'), '0e31ce64b477b72241776be2de2e37d672a338fc093baaf9705050870acd4161');
  const decoded = bytes.map(b => b ^ 123).toString();
  const start = decoded.indexOf('async (lanid) => {\n  (async () => {');
  const end = decoded.indexOf('\n}', start);
  const body = decoded.slice(start, end + 2);
  assert.ok(body.includes('ncApi.timeSpaceHarvest'));
  const originalRead = Promise.withResolvers(), synced = Promise.withResolvers();
  const original = vm.runInNewContext('(' + body + ')', {
    ncApi: { timeSpaceIndex: () => originalRead.promise, timeSpaceHarvest: () => ({ ecode: -1 }) },
    logger: { log() {}, error: assert.fail }, runTimeSync: synced.resolve,
  });
  assert.equal((await original(11)).started, true);
  originalRead.resolve({ res: { farmlandstatus: home } });
  await synced.promise;

  const plugin = sharkPluginById('农•时光[番茄]@0.0.1');
  const worker = Object.create(AccountWorker.prototype);
  worker.session = { loggedIn: true };
  worker.sharkConfigProvider = () => ({ [plugin.id]: { enabled: true, rule: {} } });
  worker.farmEngine = { withTimeLands: job => job() };
  const completion = Promise.withResolvers(), logged = Promise.withResolvers();
  worker.sharkTimeFarm = { panel: () => completion.promise };
  worker.log = (_domain, message) => logged.resolve(message);
  const started = await worker.runTimePanelAction('harvest', 11, true);
  assert.deepEqual([started.ok, started.actions], [true, 0]);
  assert.equal((await worker.runTimePanelAction('harvest', 11, true)).ok, false);
  completion.resolve({ ok: false, actions: 0, summary: '收获被拒绝' });
  assert.match(await logged.promise, /收获被拒绝/);
  assert.equal((await worker.runTimePanelAction('harvest', 11, true)).ok, true);
});

test('时光地表按地级折算下阶段期限，成熟及无作物编号的枯萎地保留正计时时间', () => {
  const worker = Object.create(AccountWorker.prototype);
  worker.gamedata = { crop: () => ({ name: '水稻', growthStageSeconds: [100, 200, 300] }) };
  const rows = worker.parseFarmlandArray([{ landid: 8, a: 6085, b: 2, q: 1000, s: 2 },
    { landid: 12, a: 6085, b: 6, q: 800 }, { landid: 17, a: 0, b: 7, q: 920 }], 1100);
  assert.deepEqual(rows.map(r => [r.landId, r.timeStage, r.stageTime]), [
    [8, 2, {at:1180,elapsed:false}], [12, 6, {at:800,elapsed:true}], [17, 7, {at:920,elapsed:true}],
  ]);
  assert.equal(rows[2].seedName, '枯萎作物');
});

test('插件地块名称对照 buildTimeRow，独立于桌面按编号回退的名称', () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/handle.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), '0e31ce64b477b72241776be2de2e37d672a338fc093baaf9705050870acd4161');
  const source = readFunctions(bytes).rows.find(row => row.name === 'buildTimeRow').source;
  const original = vm.runInNewContext('(' + source + ')', { TIME_LAND_NAMES: {}, TIME_REDUCE: {}, time: { getTime: () => 1000 } });
  const configs = { 6085: { name: '水稻' }, 91: { name: '' } };
  const worker = Object.create(AccountWorker.prototype);
  worker.gamedata = { crop: id => configs[id] };
  const plots = [[0,0],[6085,0],[6085,1],[6085,5],[6085,6],[6085,7],[0,7],[999999,3],[999999,7],[91,3],[6085,-1],[999999,'7']]
    .map(([a,b], i) => ({ a, b, landid: i + 1 }));
  const rows = worker.parseFarmlandArray(plots, 1000);
  assert.deepEqual(rows.map(r => [r.landId,r.timeStage,r.timePanelCrop]), plots.map(p => {
    const row = original(p, configs);
    return [row.lanId,Number(row.stage),row.cName];
  }));
  assert.equal(rows[7].seedName, '作物#999999');
});

test('明确拒绝保留失败地号及原因，其他成熟地仍可收获', async () => {
  const plots = [...home, { landid: 28, a: 6085, b: 6 }];
  const { runner } = setup([index(plots), ok({ ecode: -1, direction: '作物已被收取' }), ok({}), index([])]);
  const result = await runner.panel('harvest', {});
  assert.equal(result.ok, false);
  assert.equal(result.actions, 1);
  assert.match(result.summary, /11.*作物已被收取/);
});

test('进入面板复用有效快照，强制刷新总是读', async () => {
  const { runner, calls } = setup([index(), index()]);
  await runner.panel('sync', { time_interval: 5 });
  await runner.panel('sync', { time_interval: 5 });
  await runner.panel('refresh', { time_interval: 5 });
  assert.deepEqual(calls.map(c => c[2].act), ['index', 'index']);

});
