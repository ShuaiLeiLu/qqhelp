import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { buildFarmSign } from '../src/qq/session.ts';
import { FarmTasks } from '../src/workers/modules/farmTasks.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const now = 1925409600;
const uid = '80000000000000001';
const qq = '910003';
const home = (taskId, taskFlag, exp = 500) => ({ user: { uId: uid, exp }, task: { taskId, taskFlag }, farmlandStatus: [] });

function fixture(t) {
  const requests = [];
  const replies = [];
  const logs = [];
  const session = {
    uId: uid, qq, loggedIn: true, now: () => now * 1000, farmNow: () => now * 1000,
    authMode: () => 'oauth', gtk: () => '1234', syncServerUnixSec() {},
    markExpired() { this.loggedIn = false; this.authExpired = true; },
    async fetch(url, init) {
      const address = new URL(url);
      if (!address.pathname.includes('cgi_farm_task_')) return Response.json({ ecode: -1 });
      requests.push([address, Object.fromEntries(new URLSearchParams(init.body))]);
      return Response.json(replies.shift() ?? { ecode: 0 });
    },
  };
  const cgi = new CgiClient(session, '');
  cgi.setPacing(false);
  const worker = new AccountWorker(1, session, cgi, { fishes: () => [] }, { push: (_, __, message) => logs.push(message) },
    { ...FARM_DEFAULTS, closeLoginSign: true, noFullBag: true }, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false, loginFarm: true });
  t.after(() => worker.clearRanchSession());
  return { cgi, logs, session, requests, replies, worker };
}

test('暂停登录按自家任务推进并使用农场签名表单，两种后继任务号取自不同字段', async (t) => {
  const { logs, requests, replies, worker } = fixture(t);
  replies.push({ ecode: 0, direction: '农场奖励', task: { taskId: 3 } }, { ecode: '0', taskId: 6 },
    { ecode: 0, direction: '最后奖励', taskId: 9, task: { taskId: 0 } });
  assert.equal(worker.canWork('farm'), false);
  await worker.initializeDesktopFarmLogin(home(3, 1));
  assert.deepEqual(requests.map(([url]) => [url.hostname, url.pathname, ...url.searchParams.values()]), [
    ['farm.qzone.qq.com', '/cgi-bin/cgi_farm_task_update', 'task', 'update', '1234'],
    ['farm.qzone.qq.com', '/cgi-bin/cgi_farm_task_accept', 'task', 'accept', '1234'],
    ['farm.qzone.qq.com', '/cgi-bin/cgi_farm_task_update', 'task', 'update', '1234'],
  ]);
  for (const [, form] of requests) assert.deepEqual(form, { ...buildFarmSign(now), appid: '353', uIdx: '0', uinY: qq });
  assert.deepEqual(logs.filter((line) => line.includes('领取新手任务奖励')), ['领取新手任务奖励:农场奖励', '领取新手任务奖励:最后奖励']);
});

test('接取遇超时或不可读回包可重试至第四次，推进超过四次则停止本轮', async t => {
  const { requests, replies, cgi } = fixture(t);
  const delays = [];
  t.mock.method(globalThis, 'setTimeout', (callback, ms) => { delays.push(ms); return setImmediate(callback); });
  replies.push('bad body', { errorType: 'timeOut' }, { ecode: -10000 }, { ecode: 0, taskId: 3 },
    ...Array(4).fill({ ecode: -10000 }), { ecode: 0, direction: '未领取' });
  const notes = [];
  await new FarmTasks().run(home(1, 2), { cgi, check: () => true, note: (...args) => notes.push(args) });
  assert.deepEqual(requests.map(([url]) => url.searchParams.get('act')), [...Array(4).fill('accept'), ...Array(4).fill('update')]);
  assert.equal(delays.filter(ms => ms === 1000).length, 6);
  assert.deepEqual(notes, []);
  assert.equal(replies.length, 1);
});

test('仅 HTTP 200 的任务正文参与授权、奖励和后继编号判断', async t => {
  const { session, cgi } = fixture(t);
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const calls = [];
  const receipts = [
    [503, { ecode: -10004 }], [201, { ecode: 0, taskId: 88 }], [200, { ecode: 0, taskId: 3 }],
    [202, { ecode: 0, direction: '未确认' }], [200, { ecode: 0, direction: '确认' }],
  ];
  session.fetch = async address => {
    calls.push(new URL(address).searchParams.get('act'));
    const [status, data] = receipts.shift();
    return Response.json(data, { status });
  };
  const notes = [];
  await new FarmTasks().run(home(1, 2), { cgi, check: reply => !reply.authExpired, note: text => notes.push(text) });
  assert.deepEqual(calls, ['accept', 'accept', 'accept', 'update', 'update']);
  assert.deepEqual(notes, ['领取新手任务奖励:确认']);
});

test('两个入口共用任务链，相同的成功回包仍按正数后继任务号继续', async t => {
  const { cgi, replies, requests } = fixture(t);
  const accepted = { ecode: 0, taskId: 3 };
  const updated = { ecode: 0, direction: '阶段奖励', task: { taskId: 4 } };
  replies.push(accepted, updated, accepted, updated, accepted, { ecode: 0, direction: '最终奖励' });
  const tasks = new FarmTasks();
  const notes = [];
  const context = { cgi, check: () => true, note: action => notes.push(action) };
  const running = tasks.run(home(3, 2), context);
  assert.equal(tasks.run(home(3, 2), context), running);
  await running;
  assert.deepEqual(requests.map(([url]) => url.searchParams.get('act')), ['accept', 'update', 'accept', 'update', 'accept', 'update']);
  assert.deepEqual(notes, ['领取新手任务奖励:阶段奖励', '领取新手任务奖励:阶段奖励', '领取新手任务奖励:最终奖励']);
  assert.equal(replies.length, 0);
});

test('首页及两种后继任务号按有符号 64 位正数判断', async t => {
  const { cgi, requests, replies } = fixture(t);
  const notes = [];
  replies.push({ ecode: 0, taskId: '9223372036854775807' },
    { ecode: 0, task: { taskId: '09007199254740993' } }, { ecode: 0, taskId: '0' });
  await new FarmTasks().run(home(2 ** 53, 2), { cgi, check: () => true, note: action => notes.push(action) });
  assert.deepEqual(requests.map(([url]) => url.searchParams.get('act')), ['accept', 'update', 'accept']);
  assert.deepEqual(notes, ['领取新手任务奖励:']);
});

test('未加引号的 64 位任务号从首页经接取和推进保持精度，超出上限即结束', async t => {
  const { cgi, session } = fixture(t);
  const ids = ['9223372036854775807', '9223372036854775806', '9223372036854775805', '9223372036854775808'];
  const calls = [];
  session.fetch = async address => {
    calls.push(new URL(address).searchParams.get('act'));
    return new Response([
      `{"user":{"exp":5},"task":{"taskId":${ids[0]},"taskFlag":2}}`,
      `cb({"ecode":0,"taskId":${ids[1]}});`,
      `{"ecode":0,"task":{"taskId":${ids[2]}}}`,
      `{"ecode":0,"taskId":${ids[3]}}`,
    ][calls.length - 1]);
  };
  const homeReply = await cgi.getFarmIndex();
  assert.equal(homeReply.data.task.taskId, ids[0]);
  await new FarmTasks().run(homeReply.data, { cgi, check: () => true, note() {} });
  assert.deepEqual(calls, ['run', 'accept', 'update', 'accept']);
});

test('任务链按原版整数读取编号和标志，按文本零确认后续动作', async t => {
  const { cgi, requests, replies } = fixture(t);
  const notes = [];
  replies.push({ ecode: 0.5, taskId: '$10' }, { ecode: '0', direction: 2.5, task: { taskId: 0.5 } });
  const tasks = new FarmTasks();
  const context = { cgi, check: () => true, note: text => notes.push(text) };
  await tasks.run(home(1.5, '4294967298', 1), context);
  assert.equal(requests.length, 0);
  await tasks.run(home('$1', 2.5, '$10'), context);
  assert.deepEqual(requests.map(([url]) => url.searchParams.get('act')), ['accept', 'update']);
  assert.deepEqual(notes, ['领取新手任务奖励:2']);
});

test('重新授权后迟到的推进回包不能记录奖励、继续接取或让新会话失效', async t => {
  for (const oldData of [{ ecode: 0, direction: '旧奖励', task: { taskId: 3 } }, { ecode: -10004 }]) {
    const { session, worker, logs } = fixture(t);
    const entered = Promise.withResolvers();
    const pending = Promise.withResolvers();
    const calls = [];
    session.fetch = async address => {
      calls.push(new URL(address).searchParams.get('act'));
      if (calls.length === 1) {
        entered.resolve();
        return pending.promise;
      }
      return Response.json({ ecode: 0, direction: '新奖励' });
    };
    const old = worker.runFarmTasks(home(1, 1), worker.ranchAuthRevision);
    await entered.promise;
    worker.clearRanchSession();
    session.uId = '80000000000000002';
    pending.resolve(Response.json(oldData));
    assert.equal(await old, false);
    assert.equal(session.loggedIn, true);
    assert.equal(await worker.runFarmTasks(home(1, 1), worker.ranchAuthRevision), true);
    assert.deepEqual(calls, ['update', 'update']);
    assert.deepEqual(logs.filter(line => line.includes('领取新手任务奖励')), ['领取新手任务奖励:新奖励']);
  }
});

test('推进奖励说明按原版文本保留大整数和前导零', async t => {
  const { cgi, replies } = fixture(t);
  const notes = [];
  for (const [direction, expected] of [[JSON.rawJSON('9007199254740993'), '9007199254740993'],
    [JSON.rawJSON('9223372036854775807'), '9223372036854775807'], [-0.5, '-0'], ['003', '003'], [1e-6, '1E-6']]) {
    replies.push({ ecode: 0, direction });
    await new FarmTasks().run(home(1, 1), { cgi, check: () => true, note: text => notes.push(text) });
    assert.equal(notes.at(-1), '领取新手任务奖励:' + expected);
  }
});

test('接取只读取回包顶层任务号，无经验、缺少任务和标志 0 时不发包', async (t) => {
  const { cgi, requests, replies } = fixture(t);
  const tasks = new FarmTasks();
  const context = { cgi, check: () => true, note() {} };
  for (const value of [undefined, home(3, 1, 0), home(0, 1), home(3, 0)]) await tasks.run(value, context);
  assert.equal(requests.length, 0);
  replies.push({ ecode: 0, task: { taskId: 10 } });
  await tasks.run(home('44', '2'), context);
  assert.deepEqual(requests.map(([url]) => url.searchParams.get('act')), ['accept']);
});

test('拒绝和失效回包停止任务链，批量任务未确认端点不产生网络请求', async (t) => {
  const { cgi, session, logs, requests, replies, worker } = fixture(t);
  const unresolved = await cgi.callNC('NCTaskCommit');
  assert.equal(unresolved.ok, false);
  assert.deepEqual(requests, []);
  replies.push({ ecode: '00', taskId: 5 }, { ecode: -10004, taskId: 5 });
  await worker.initializeDesktopFarmLogin(home(4, 2));
  await worker.initializeDesktopFarmLogin(home(4, 2));
  assert.deepEqual(requests.map(([url]) => url.searchParams.get('act')), ['accept', 'accept']);
  assert.equal(session.loggedIn, false);
  assert.equal(logs.some((line) => line.includes('领取新手任务奖励')), false);
});
