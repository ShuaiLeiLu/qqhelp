import assert from 'node:assert/strict';
import test from 'node:test';
import { setImmediate } from 'node:timers/promises';
import { startTimePanelPolling } from '../src/components/timePluginPolling.ts';

function fixture(t, initial = {}, read) {
  t.mock.timers.enable({ apis: ['setInterval', 'setTimeout', 'Date'], now: 0 });
  const state = { now: 5000, homeAt: 5000, running: false, logs: [], homeRevision: 20, ...initial };
  const reads = [], posts = [], updates = [];
  const polling = startTimePanelPolling(async signal => {
    reads.push(Date.now());
    return read ? read(state, signal) : { ...state };
  }, (value, full) => updates.push({ at: Date.now(), full, value }),
  async () => { posts.push('sync'); return true; }, assert.fail, 5);
  const tick = async seconds => {
    for (let i = 0; i < seconds; i++) { t.mock.timers.tick(1000); await setImmediate(); }
  };
  t.after(() => polling.stop());
  return { state, reads, posts, updates, polling, tick };
}

test('打开时命中缓存；每秒心跳；巡检结束另取一次完整快照', async t => {
  const { state, reads, posts, updates, tick } = fixture(t);
  await setImmediate();
  state.running = true; await tick(1);
  state.running = false; await tick(2);
  assert.deepEqual(reads, [0, 1000, 2000, 2000, 3000]);
  assert.deepEqual(updates.filter(u => u.full).map(u => u.at), [0, 2000]);
  assert.deepEqual(posts, []);
});

test('过期时只查一次游戏首页，4秒后完整回读，此后只有缓存心跳', async t => {
  const f = fixture(t, { homeAt: 4600 });
  await setImmediate();
  await f.tick(8);
  assert.deepEqual(f.posts, ['sync']);
  assert.deepEqual(f.updates.filter(u => u.full).map(u => u.at), [0, 4000]);
});

for (const [action, limit] of Object.entries({ refresh: 6, yard: 6, harvest: 8, dig: 8, ripen: 8, score: 10, steal: 10 })) {
  test(action + ' 每3秒回读，命中上限后退出，继续心跳不再完整回读', async t => {
    const f = fixture(t);
    await setImmediate();
    f.state.homeAt = 1;
    const done = f.polling.after(action);
    await f.tick(3 * limit + 2);
    assert.equal(await done, false);
    assert.deepEqual(f.updates.filter(u => u.full).map(u => u.at), Array.from({length: limit + 1}, (_, i) => i * 3000));
    assert.deepEqual(f.posts, []);
  });
}

for (const action of ['refresh', 'yard', 'harvest', 'score', 'steal']) {
  test(action + ' 满足各自条件才提前退出', async t => {
    const f = fixture(t, { steal: { syncRevision: 4, logs: ['旧记录'] }, yard: {revision: 8} });
    await setImmediate();
    f.state.homeAt = 1;
    const done = f.polling.after(action);
    await f.tick(3);
    Object.assign(f.state, { homeAt: 5000, homeRevision: 21, score: {plan:'A'}, yard:{revision:9},
      steal: { syncRevision: 5, logs: [] } });
    await f.tick(3);
    f.state.steal.logs = ['新记录'];
    await f.tick(4);
    assert.equal(await done, true);
    assert.deepEqual(f.updates.filter(u => u.full).map(u => u.at), action === 'steal' ? [0,3000,6000,9000] : [0,3000,6000]);
  });
}

test('批量收获按已发布的地块版本退出，其他面板动作仍在途也可退出', async t => {
  const f = fixture(t);
  await setImmediate();
  const done = f.polling.after('harvest');
  f.state.panelBusy = true;
  await f.tick(6);
  f.state.homeRevision++;
  await f.tick(3);
  assert.equal(await done, true);
  assert.deepEqual(f.updates.filter(update => update.full).map(update => update.at), [0, 3000, 6000, 9000]);
});

test('慢启动回执以到达时已显示的版本为基线，启动前不额外读取缓存', async t => {
  const f = fixture(t);
  await setImmediate();
  const refresh = f.polling.after('refresh');
  f.state.homeRevision++;
  await f.tick(3);
  assert.equal(await refresh, true);
  const readsAtAck = f.reads.length;
  const harvest = f.polling.after('harvest');
  assert.equal(f.reads.length, readsAtAck);
  await f.tick(3);
  f.state.homeRevision++;
  await f.tick(3);
  assert.equal(await harvest, true);
  assert.deepEqual(f.updates.filter(update => update.full).map(update => update.at), [0, 3000, 6000, 9000]);
});

test('页面离开时取消按钮等待和在途GET；迟到快照不更新页面', async t => {
  let release, hold = false, signal;
  const f = fixture(t, {}, async (s, input) => {
    signal = input;
    if (hold) await new Promise(resolve => { release = resolve; });
    return { ...s };
  });
  await setImmediate();
  const stopped = assert.rejects(f.polling.after('dig'), { name: 'AbortError' });
  hold = true;
  await f.tick(2);
  assert.equal(f.reads.length, 2);
  f.polling.stop();
  assert.equal(signal.aborted, true);
  release(); await stopped; await f.tick(12);
  assert.equal(f.reads.length, 2);
  assert.equal(f.updates.length, 1);
});

test('原包 panel.vue 按钮一次调用、每 3 秒读取缓存；挂载后每秒读缓存且停轮多读一次', async t => {
  const { readFileSync } = await import('node:fs');
  const { runInNewContext } = await import('node:vm');
  const path = new URL('../../../_shark/农•时光[番茄]@0.0.1/panel.vue', import.meta.url);
  const script = readFileSync(path, 'utf8').split('<script setup>')[1].split('</script>')[0].replace(/^import .*;$/gm, '');
  t.mock.timers.enable({ apis: ['setInterval','setTimeout','Date'], now: 1000000 });
  const calls = [];
  let mount, leave;
  let data = { ok: false, syncTime: 0, engine: { running: false }, tableData: [] };
  const buttons = runInNewContext(script + '\n;[manualTimeRefresh, manualYardRefresh, harvestTimeAll, ripenTimeAll, eradicateTimeAll, runJieqi, runSteal]', {
    Date, setInterval, clearInterval, setTimeout,
    window: { addEventListener() {}, removeEventListener() {} },
    localStorage: { getItem() {}, setItem() {} },
    ElMessage: { success() {}, info() {}, warning() {} },
    ref: value => ({ value }), computed: fn => ({ get value() { return fn(); } }),
    onMounted: fn => { mount = fn; }, onUnmounted: fn => { leave = fn; },
    inject: () => ({ rule: { time_interval: 5 }, invoke: async name => {
      calls.push([name, Date.now()]);
      return name === 'getTimeData' ? structuredClone(data) : { started: true };
    } }),
  });
  const expected = [['refreshTime',6], ['refreshYard',6], ['harvestTimeLand',8], ['ripenTimeLand',8],
    ['eradicateTimeLand',8], ['runJieqiScore',10], ['runStealSeeds',10]];
  for (const [i, [name, limit]] of expected.entries()) {
    calls.length = 0;
    const start = Date.now();
    const finished = buttons[i]();
    await setImmediate();
    for (let n = 1; n <= limit; n++) {
      t.mock.timers.tick(3000);
      await setImmediate();
    }
    await finished;
    assert.deepEqual(calls, [[name, start], ...Array.from({length: limit}, (_, k) => ['getTimeData', start + (k+1)*3000])]);
  }
  data = { ...data, ok: true, syncTime: Date.now()/1000, engine: { running: true } };
  calls.length = 0;
  const concurrent = [buttons[3](), buttons[3](), buttons[2]()];
  await setImmediate();
  assert.deepEqual(calls.map(([name]) => name), ['ripenTimeLand','harvestTimeLand']);
  t.mock.timers.tick(3000); await setImmediate();
  await Promise.all(concurrent);
  calls.length = 0;
  const start = Date.now();
  await mount();
  t.mock.timers.tick(1000); await setImmediate();
  data.engine.running = false;
  t.mock.timers.tick(1000); await setImmediate();
  leave();
  t.mock.timers.tick(5000); await setImmediate();
  assert.deepEqual(calls, [0, 1, 2, 2].map(s => ['getTimeData', start + 1000*s]));
});
