import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { MC_ACTIONS } from '../src/qq/actionRegistry.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const now = 1925409600;
const uid = '80000000000000001';
const task = (taskId, taskFlag) => ({ taskId, taskFlag });

function fixture(t) {
  const forms = [];
  const calls = [];
  const logs = [];
  const state = { pasture: { serverTime: { time: now }, animal: [], task: task(3, 1) }, replies: [] };
  const session = {
    uId: uid, qq: '910003', loggedIn: true, now: () => now * 1000, ranchNow: () => now * 1000,
    authMode: () => 'oauth', gtk: () => '', syncServerUnixSec() {},
    markExpired() { this.loggedIn = false; this.authExpired = true; },
    async fetch(url, init) {
      calls.push(url);
      if (url === MC_ACTIONS.GetMyPasture.url) return Response.json(state.pasture);
      if (url === MC_ACTIONS.MCAcceptTask.url) {
        forms.push(Object.fromEntries(new URLSearchParams(init.body)));
        const reply = await state.replies.shift();
        if (reply instanceof Error) throw reply;
        if (reply instanceof Response) return reply;
        return Response.json(reply ?? { ecode: 0 });
      }
      return Response.json({ ecode: 0, spriteData: [], regStamp: 1 });
    },
  };
  const cgi = new CgiClient(session, '');
  cgi.setPacing(false);
  const worker = new AccountWorker(1, session, cgi, {}, { push: (_, __, message) => logs.push(message) }, FARM_DEFAULTS,
    { ...RANCH_DEFAULTS, closeLoginSign: true, noMcFullBag: true, autoXunBao: false, helpScan: false },
    { ...GLOBAL_DEFAULTS, enablePacing: false, loginRanch: true });
  t.after(() => worker.clearRanchSession());
  return { calls, forms, logs, session, state, worker };
}

test('暂停时登录按自家任务标志推进，关闭签到时仍发送原版表单并按回包续接', async (t) => {
  const { calls, forms, logs, state, worker } = fixture(t);
  state.replies.push({ ecode: '0', task: { taskDesc: '喂养动物' } }, { ecode: 0, task: task(12, 0) },
    { ecode: 0, task: { taskDesc: '喂养完成' } }, { ecode: 0, task: task(0, 0) });
  assert.equal(worker.canWork('ranch'), false);
  await worker.initializeRanchLogin();
  assert.deepEqual(calls.slice(0, 6), [MC_ACTIONS.MCTool.url, MC_ACTIONS.GetMyPasture.url, ...Array(4).fill(MC_ACTIONS.MCAcceptTask.url)]);
  assert.deepEqual(forms, ['2', '1', '2', '1'].map((act) => ({ act, farmTime: String(now), appid: '358', uIdx: uid })));
  assert.deepEqual(logs.filter((line) => line.includes('领取新手任务奖励')), ['领取新手任务奖励 · 喂养动物', '领取新手任务奖励 · 喂养完成']);
});

test('自家刷新中标志 0 和 2 先接取，任务字段任一大于零时推进', async (t) => {
  const { forms, state, worker } = fixture(t);
  for (const flag of [0, '2']) {
    state.pasture.task = task('9', flag);
    state.replies.push({ ecode: 0, task: { taskFlag: 3 } }, { ecode: 0 }, { ecode: 0 });
    assert.equal(await worker.refreshRanchData(true), true);
  }
  assert.deepEqual(forms.map(({ act }) => act), ['1', '2', '1', '1', '2', '1']);
});

test('首页缺少任务对象或子字段时按整数零派发接取或推进', async (t) => {
  const { forms, state, worker } = fixture(t);
  for (const task of [undefined, null, {}, { taskId: 9 }, { taskId: -1, taskFlag: null }, { taskFlag: 1 }]) {
    state.pasture.task = task;
    assert.equal(await worker.refreshRanchData(true), true);
  }
  assert.deepEqual(forms.map(({ act }) => act), ['1', '1', '1', '1', '1', '2', '1']);
});

test('标志不匹配、任务号到界或无有效自家回包时跳过任务', async (t) => {
  const { forms, state, worker } = fixture(t);
  const base = state.pasture;
  for (const extra of [{ task: task(3, 4) }, { task: task(10, 1) }, { task: task(4294967296, 0) },
    { serverTime: undefined }, { serverTime: { time: 0 } }, { errorCode: -1 }]) {
    state.pasture = { ...base, ...extra };
    await worker.refreshRanchData(true);
  }
  assert.deepEqual(forms, []);
});

test('新手任务按完整整数派发，奖励回执按原版文本取值', async (t) => {
  const { forms, logs, state, worker } = fixture(t);
  state.pasture.serverTime.time = '+$12345';
  state.pasture.task = task('+$9', true);
  state.replies.push(new Response('{"ecode":0.5,"task":{"taskDesc":9007199254740993}}'),
    { ecode: 0, task: { taskId: '+$100000000' } }, { ecode: '00' });
  await worker.refreshRanchData(true);
  assert.deepEqual(forms.map(({ act }) => act), ['2', '1', '2']);
  assert.deepEqual(logs.filter(line => line.includes('领取新手任务奖励')), ['领取新手任务奖励 · 9007199254740993']);
  state.pasture.task = task(9, '4294967297');
  await worker.refreshRanchData(true);
  assert.equal(forms.length, 3);
});

test('推进失败和网络未确认时当前任务不续接，下次由自家回包决定', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const { forms, logs, state, worker } = fixture(t);
  const failures = Array.from({ length: 4 }, () => new Error('连接中断'));
  state.replies.push({ ecode: '00', task: { taskDesc: '重复' } }, ...failures, { ecode: 0 }, { ecode: 0 });
  for (let i = 0; i < 3; i++) assert.equal(await worker.refreshRanchData(true), true);
  assert.deepEqual(forms.map(({ act }) => act), [...Array(6).fill('2'), '1']);
  assert.deepEqual(logs.filter((line) => line.includes('领取新手任务奖励')), ['领取新手任务奖励']);
});

test('接取和领奖分别解析第四份回包，只为文本业务码为零的领奖记日志', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const { forms, logs, state, worker } = fixture(t);
  state.pasture.task = task(3, 0);
  state.replies.push(new Response('{"ecode":0}', { status: 206 }), { ecode: '-$2710' }, new Response('{'),
    { errorType: 'timeOut', ecode: '0', task: task(3, 1) },
    { errorType: 'timeOut', ecode: 0, task: { taskDesc: '首份未确认' } }, { ecode: -9999.5 }, new Response('{'),
    { errorType: 'timeOut', ecode: '0', task: { taskDesc: '仅记录末次' } }, { ecode: 0 });
  assert.equal(await worker.refreshRanchData(true), true);
  assert.deepEqual(forms.map(({ act }) => act), ['1', '1', '1', '1', '2', '2', '2', '2', '1']);
  assert.deepEqual(logs.filter(line => line.includes('领取新手任务奖励')), ['领取新手任务奖励 · 仅记录末次']);
});

test('并发回读共用任务链，重复接取号仍按回包推进直至任务结束', async (t) => {
  const { forms, logs, state, worker } = fixture(t);
  state.pasture.task = task(3, 0);
  const accepted = { ecode: 0, task: task(3, 1) };
  let resolve;
  state.replies.push(new Promise((done) => { resolve = done; }), { ecode: 0, task: { taskDesc: '首次完成' } },
    accepted, { ecode: 0, task: { taskDesc: '再次完成' } }, { ecode: 0, task: task(0, 0) });
  const refreshes = Promise.all([worker.refreshRanchData(true), worker.refreshRanchData(true)]);
  await new Promise((done) => setImmediate(done));
  assert.deepEqual(forms.map(({ act }) => act), ['1']);
  resolve(accepted);
  assert.deepEqual(await refreshes, [true, true]);
  assert.deepEqual(forms.map(({ act }) => act), ['1', '2', '1', '2', '1']);
  assert.deepEqual(logs.filter((line) => line.includes('领取新手任务奖励')), ['领取新手任务奖励 · 首次完成', '领取新手任务奖励 · 再次完成']);
});

test('任务回包授权失效时当前登录停止，后继任务和登录奖励不发出', async (t) => {
  const { calls, forms, session, state, worker } = fixture(t);
  state.replies.push({ ecode: -10004 });
  await worker.initializeRanchLogin();
  assert.equal(session.loggedIn, false);
  assert.deepEqual(forms.map(({ act }) => act), ['2']);
  assert.deepEqual(calls, [MC_ACTIONS.MCTool.url, MC_ACTIONS.GetMyPasture.url, MC_ACTIONS.MCUpdateTask.url]);
});
