import assert from 'node:assert/strict';
import { test } from 'node:test';
import { deflateSync } from 'node:zlib';
import { decodeDesktopPlantingSettings } from '../src/desktopPlantingImport.ts';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { AutomaticWorkSuspended, CgiClient, withAutomaticWork } from '../src/qq/cgi.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { FriendSmallHandJobs } from '../src/workers/modules/friendSmallHandJobs.ts';

function createWorker(farm = {}, ranch = {}, global = {}) {
  const logs = [];
  const calls = [];
  const session = {
    qq: '9000007', uId: '8000007', nickname: '隔离验收', loggedIn: true, authExpired: false,
    authMode: () => 'oauth', now: Date.now, hasCredentials: () => true,
    markExpired() { this.loggedIn = false; this.authExpired = true; },
  };
  const worker = new AccountWorker(1, session, { setPacing() {} }, {}, {
    push: (_id, channel, message) => logs.push({ channel, message }),
  }, { ...FARM_DEFAULTS, ...farm }, { ...RANCH_DEFAULTS, ...ranch }, { ...GLOBAL_DEFAULTS, ...global });
  // 无需启动真实计时器，可逐个推进入口使用的时间坐标。
  worker.scheduleLoops = () => {};
  worker.ranchFriendCache = () => undefined;
  worker.refreshFarmData = async () => { calls.push('farm read'); return true; };
  worker.refreshRanchData = async () => { calls.push('ranch read'); return true; };
  worker.runDomainCycle = async (domain) => { calls.push(`${domain} cycle`); };
  return { worker, logs, calls };
}

test('家族调度按农场时钟跨十一点和午夜去重，授权切换后忽略旧签到回包', async () => {
  const { worker, logs } = createWorker({ autoFamilySignJs: true, closeLoginSign: false, jzExchange: false,
    autoOutFamily: false, autoAcceptFamily: false, familyXianBiExchange: [] });
  let clock = Date.parse('2026-12-07T02:59:59Z');
  const actions = [];
  const success = data => ({ ok: true, data: { ecode: 0, ...data } });
  worker.workGate = () => domain => domain === 'farm';
  worker.session.farmNow = () => clock;
  worker.cgi.readFarmFamilyTeam = async () => { actions.push('team'); return success(); };
  worker.cgi.callNC = async name => {
    actions.push(name);
    return success(name === 'NCJZHome' ? { family: { lv: 1 }, my: { level: 5, sign_ts: 0 } } : {});
  };
  worker.cgi.callNCOnce = async () => success();
  for (const time of [clock, clock, clock + 1000, clock + 2000, Date.parse('2026-12-07T16:00:00Z')]) {
    clock = time;
    await worker.refreshDesktopFarmFamily();
  }
  assert.equal(actions.filter(name => name === 'team').length, 3);
  assert.equal(actions.filter(name => name === 'NCJZTreeHome').length, 1);
  worker.workEnabled = worker.canWork = domain => domain === 'farm';
  let exp = 21;
  worker.farmEngine.activeFriendCount = () => 0;
  worker.refreshFarmData = async () => {
    worker.farmHomeAppliedId = ++worker.farmHomeRequestId;
    worker.lastRawFarm = { user: { exp } };
    return true;
  };
  await worker.refreshFarm();
  await worker.refreshFarm();
  assert.equal(actions.filter(name => name === 'team').length, 5);
  exp = 0;
  await worker.refreshFarm();
  assert.equal(actions.filter(name => name === 'team').length, 5);
  worker.lastRawFarm = { user: { exp: 21 } };
  worker.refreshFarmData = async () => { worker.farmHomeRequestId++; return true; };
  await worker.refreshFarm();
  assert.equal(actions.filter(name => name === 'team').length, 5);
  worker.refreshFarmData = async () => false;
  await worker.refreshFarm();
  assert.equal(actions.filter(name => name === 'team').length, 5);
  const before = logs.length;
  worker.cgi.callNCOnce = async () => { worker.ranchAuthRevision++; return success(); };
  await worker.refreshDesktopFarmFamily('manual');
  assert.equal(logs.length, before);
});

test('家族申请重读次数跨工作时段保留，手动刷新和定时刷新各自重置', async () => {
  const { worker } = createWorker({ autoJoinFamily: true });
  let clock = Date.parse('2026-12-07T02:59:59Z');
  let homes = 0;
  worker.session.farmNow = () => clock;
  worker.workEnabled = worker.canWork = () => true;
  worker.workGate = () => () => true;
  worker.refreshDesktopJieqi = worker.runDesktopFarmTributePayout = worker.runDesktopNutrientsWhileWorking = async () => {};
  worker.farmEngine.activeFriendCount = () => 0;
  worker.refreshFarmData = async () => {
    worker.farmHomeAppliedId = ++worker.farmHomeRequestId;
    worker.lastRawFarm = { user: { exp: 1 } };
    return true;
  };
  worker.cgi.readFarmFamilyTeam = async () => ({ ok: true });
  worker.cgi.callNC = async name => {
    if (name === 'NCJZHome') homes++;
    return { ok: true, data: { ecode: 0, recommend: [], myrecord: [] } };
  };
  await worker.refreshDesktopFarmFamily();
  assert.equal(homes, 12);
  clock += 1000;
  await worker.refreshDesktopFarmFamily();
  assert.equal(homes, 13);
  await worker.executePopupAction('刷新数据', 'farm', {});
  assert.equal(homes, 25);
  await worker.refreshFarm();
  assert.equal(homes, 37);
});

test('菜单刷新只用本次首页派发家族，等待期间被更新的首页不复用', async () => {
  const { worker } = createWorker();
  const calls = [];
  worker.runDesktopFarmTributePayout = worker.runDesktopNutrientsWhileWorking = async () => {};
  worker.refreshDesktopFarmFamily = async trigger => { calls.push(trigger); };
  worker.lastRawFarm = { user: { exp: 35 } };
  for (const state of ['旧首页', '零经验', '已被替换', '本次首页']) {
    worker.refreshFarmData = async () => {
      const id = ++worker.farmHomeRequestId;
      if (state !== '旧首页') {
        worker.lastRawFarm = { user: { exp: state === '零经验' ? 0 : 35 } };
        worker.farmHomeAppliedId = id;
      }
      return true;
    };
    worker.refreshDesktopJieqi = async () => {
      if (state === '已被替换') worker.farmHomeAppliedId = ++worker.farmHomeRequestId;
    };
    await worker.executePopupAction('刷新数据', 'farm', {});
    assert.deepEqual(calls, state === '本次首页' ? ['manual'] : []);
  }
});

test('普通作业只用本轮首页触发家族，经验高位非零也可通过', async () => {
  const { worker } = createWorker();
  worker.startDesktopFarmCalendar = () => {};
  worker.refreshDesktopJieqi = worker.runDesktopNutrientsWhileWorking = async () => {};
  worker.runDesktopFarmLoginDaily = async () => true;
  let rounds = 0;
  worker.refreshDesktopFarmFamily = async () => { rounds++; };
  worker.start('farm');
  worker.lastRawFarm = { user: { exp: 21 } };
  for (const exp of [undefined, 0, 4294967296]) {
    worker.refreshFarmData = async () => {
      const requestId = ++worker.farmHomeRequestId;
      if (exp !== undefined) {
        worker.farmHomeAppliedId = requestId;
        worker.lastRawFarm = { user: { exp } };
      }
      return true;
    };
    await worker.smallLoop(['farm']);
    assert.equal(rounds, exp === 4294967296 ? 1 : 0);
  }
  worker.stop();
});

test('登录的完整首页可在未开始工作时读取家族，零经验和过期授权跳过', async () => {
  const { worker } = createWorker({ autoFamilySignJs: true }, {}, { loginFarm: true });
  const seen = [];
  worker.startDesktopFarmCalendar = worker.rememberOwnFarmHome = () => {};
  worker.runDesktopFarmLoginQuiz = worker.runFarmTasks = worker.initializeFarmFriendStartup = async () => true;
  worker.refreshDesktopJieqi = async () => {};
  worker.runDesktopFarmLoginDaily = async () => true;
  worker.workGate = () => () => false;
  worker.cgi.readFarmFamilyTeam = async () => { seen.push('team'); return { ok: true }; };
  worker.cgi.callNC = async name => { seen.push(name); return { ok: false, data: { ecode: -1 } }; };
  for (const exp of [0, 21]) await worker.initializeDesktopFarmLogin({ user: { exp } }, false);
  assert.deepEqual(seen, ['team', 'NCJZHome']);
  worker.runDesktopFarmLoginDaily = async () => { worker.ranchAuthRevision++; return true; };
  await worker.initializeDesktopFarmLogin({ user: { exp: 21 } }, false);
  assert.deepEqual(seen, ['team', 'NCJZHome']);
});

test('农场修改分钟数并关闭刷新后，已注册回调仍按新分钟数采样', async t => {
  const { worker, logs, calls } = createWorker({ refreshMyFarm: true, refreshMyFarmMinutes: 37 });
  const intervals = new Map();
  t.mock.method(globalThis, 'setInterval', (cb, ms) => { intervals.set(ms, cb); return 1; });
  t.mock.method(globalThis, 'setTimeout', () => 1);
  for (const name of ['farmPluginTick', 'checkRanchFamily', 'checkPasture', 'smallLoop', 'checkSharkTimeFarm']) {
    worker[name] = () => {};
  }
  worker.workEnabled = worker.canWork = domain => domain === 'farm';
  worker.workGate = () => worker.canWork;
  worker.lastRawFarm = { user: {} };
  worker.farmEngine.activeFriendCount = () => 123;
  const samples = [];
  worker.farmFrequency.timedRefresh = (minutes, friends) => samples.push([minutes, friends]);
  AccountWorker.prototype.scheduleLoops.call(worker);
  worker.farm = { ...worker.farm, refreshMyFarm: false, refreshMyFarmMinutes: 59 };
  assert.equal(intervals.has(59 * 60_000), false);
  intervals.get(37 * 60_000)();
  await new Promise(setImmediate);
  assert.deepEqual(calls, ['farm read']);
  assert.deepEqual(samples, [[59, 123]]);
  assert.ok(logs.some(entry => entry.message.includes('每37分钟刷新我的农场')));
});

test('已注册的牧场刷新按原间隔运行，操作频率取保存后的分钟数', async t => {
  const imported = (value, minutes) => decodeDesktopPlantingSettings(deflateSync(JSON.stringify({
    RefreshMyPasture: value, RefreshMyPastureNum: minutes,
  }))).ranchOptions;
  const { worker, logs, calls } = createWorker({}, { refreshMyPasture: false, ...imported('0', 37) });
  const intervals = new Map();
  t.mock.method(globalThis, 'setInterval', (callback, ms) => { intervals.set(ms, callback); return 1; });
  t.mock.method(globalThis, 'setTimeout', () => 1);
  for (const name of ['farmPluginTick', 'checkRanchFamily', 'checkPasture', 'smallLoop', 'checkSharkTimeFarm']) {
    worker[name] = () => {};
  }
  worker.workGate = () => domain => domain === 'ranch';
  worker.lastRawEnter = { animal: [] };
  worker.ranchEngine.activeFriendCount = () => 123;
  const samples = [];
  worker.ranchFrequency.timedRefresh = (minutes, friends) => samples.push([minutes, friends]);
  AccountWorker.prototype.scheduleLoops.call(worker);
  worker.ranch = { ...worker.ranch, ...imported(0, 59) };
  assert.equal(worker.ranch.refreshMyPasture, false);
  assert.equal(intervals.has(59 * 60_000), false);
  intervals.get(37 * 60_000)();
  await new Promise(setImmediate);
  assert.deepEqual(calls, ['ranch read']);
  assert.deepEqual(samples, [[59, 123]]);
  assert.ok(logs.some(entry => entry.message.includes('每37分钟刷新我的牧场')));
});

test('两小时回读在停工期间执行，先读农场再读已初始化的牧场，拒绝旧授权回包', async t => {
  const { worker } = createWorker({}, {}, { serverTimeSync: false });
  worker.cgi = new CgiClient(worker.session);
  let clock = Date.parse('2026-12-07T08:00:00Z');
  let tick;
  t.mock.method(Date, 'now', () => clock);
  t.mock.method(globalThis, 'setInterval', (callback, ms) => {
    assert.equal(ms, 1000);
    tick = callback;
    return { unref() {} };
  });
  for (const name of ['checkDesktopWarehouseAutoSaleClock', 'checkDesktopFarmOverflow', 'checkDesktopFarmEarlyReset', 'runDesktopFarmRollover']) {
    worker[name] = () => {};
  }
  worker.global.loginFarm = true;
  worker.workGate = () => () => false;
  const calls = [];
  let finishFarm, finishRanch;
  worker.farmEngine.runFarmFriendInvites = () => {
    calls.push('farm');
    return new Promise(resolve => { finishFarm = resolve; });
  };
  worker.cgi.getPastureFriendList = () => {
    calls.push('ranch');
    return new Promise(resolve => { finishRanch = resolve; });
  };
  worker.ranchFriendCache = () => undefined;
  const flush = () => new Promise(setImmediate);
  worker.startDesktopFarmCalendar();
  clock += 7_199_999;
  tick();
  assert.deepEqual(calls, []);
  clock++;
  tick();
  assert.deepEqual(calls, ['farm']);
  worker.lastRawEnter = { animal: [] };
  finishFarm(true);
  await flush();
  assert.deepEqual(calls.splice(0), ['farm', 'ranch']);
  const reply = { ok: true, data: [{ uId: '200', uin: '9002', pf: 1 }] };
  finishRanch(reply);
  await flush();
  assert.deepEqual(worker.cachedFriends.map(friend => friend.uid), ['200']);
  clock += 7_200_000;
  tick();
  worker.lastRawEnter = null;
  finishFarm(true);
  await flush();
  assert.deepEqual(calls.splice(0), ['farm']);
  worker.lastRawEnter = { animal: [] };
  worker.global.loginFarm = false;
  clock += 7_200_000;
  tick();
  clock += 7_200_000;
  tick(); // A pending read owns the callback until it settles.
  await flush();
  assert.deepEqual(calls.splice(0), ['ranch']);
  worker.clearRanchSession();
  finishRanch(reply);
  await flush();
  assert.deepEqual(worker.cachedFriends, []);
  worker.session.loggedIn = false;
  worker.runDesktopTimedFriendRosters();
  await flush();
  assert.deepEqual(calls, []);
});

test('仅牧场工作时按两小时采样，切号、停工或关闭取时后的旧样本不登记完成', async t => {
  const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync('{"MCCheckTime":false,"MCCheckServerTimeNum":9.75}'));
  const { worker, logs } = createWorker({}, ranchOptions, { serverTimeSync: true });
  const intervals = new Map();
  t.mock.method(globalThis, 'setInterval', (callback, ms) => { intervals.set(ms, callback); return 1; });
  t.mock.method(globalThis, 'setTimeout', () => 1);
  let working = true;
  worker.workGate = () => domain => working && domain === 'ranch';
  const confirmed = () => logs.filter(entry => entry.message.includes('校对服务器时间完成')).length;
  let fetchSample;
  const applied = [];
  worker.session.gtk = () => '';
  worker.session.fetch = () => fetchSample();
  worker.session.syncServerUnixSec = (sec, domain) => applied.push([sec, domain]);
  worker.cgi = new CgiClient(worker.session, '', {
    ranchSessionRevision: () => worker.ranchAuthRevision,
    onRanchNativeReply: (action, reply) => worker.observeRanchNativeReply(action, reply),
  });
  worker.cgi.setPacing(false);
  worker.lastRanchServerTime = 1799999000;
  const sample = () => Response.json({ serverTime: { time: 1800000000 } });
  AccountWorker.prototype.scheduleLoops.call(worker);
  assert.equal(intervals.has(9.75 * 60000), false);
  const tick = intervals.get(7200000);
  for (const change of ['授权', '停工', '关闭取时']) {
    working = true;
    worker.global.serverTimeSync = true;
    const pending = Promise.withResolvers();
    const sent = Promise.withResolvers();
    fetchSample = () => { sent.resolve(); return pending.promise; };
    tick();
    await sent.promise;
    if (change === '授权') worker.ranchAuthRevision++;
    if (change === '停工') working = false;
    if (change === '关闭取时') worker.global.serverTimeSync = false;
    pending.resolve(sample());
    await new Promise(setImmediate);
    assert.equal(confirmed(), 0, change);
    assert.deepEqual(applied, [], change);
    assert.equal(worker.lastRanchServerTime, 1799999000, change);
  }
  worker.global.serverTimeSync = true;
  fetchSample = async () => sample();
  tick();
  await new Promise(setImmediate);
  assert.equal(confirmed(), 1);
  assert.deepEqual(applied, [[1800000000, 'ranch']]);
  assert.equal(worker.lastRanchServerTime, 1800000000);
});

test('自定义农牧校时分钟不改变两小时定时，网页取时遵守全局开关及工作状态', async t => {
  const { worker, logs } = createWorker({ autoAcceptFriends: false, checkServerTime: true, checkServerTimeMinutes: 7 },
    { checkServerTime: true, checkServerTimeMinutes: 13 }, { serverTimeSync: false });
  const intervals = new Map();
  t.mock.method(globalThis, 'setInterval', (callback, ms) => { intervals.set(ms, callback); return 1; });
  t.mock.method(globalThis, 'setTimeout', () => 1);
  for (const name of ['farmPluginTick', 'checkRanchFamily', 'checkPasture', 'smallLoop', 'checkSharkTimeFarm']) {
    worker[name] = () => {};
  }
  let samples = 0;
  let rosterReads = 0;
  let finishRead;
  const actor = worker.session.uId;
  worker.cgi.getFarmFriendList = async () => {
    rosterReads++;
    if (rosterReads === 3) return new Promise(resolve => { finishRead = resolve; });
    return { ok: true, data: [{ uId: String(100 + rosterReads), uin: String(200 + rosterReads) }] };
  };
  let active = true;
  worker.workGate = () => domain => active && domain === 'farm';
  worker.cgi.getFarmIndex = async () => ({ ok: true, data: ++samples === 1 ? {} : { serverTime: 1800000000 } });
  AccountWorker.prototype.scheduleLoops.call(worker);
  assert.equal(intervals.has(7 * 60_000) || intervals.has(13 * 60_000), false);
  const tick = intervals.get(7_200_000);
  const refreshRoster = () => worker.runDesktopTimedFriendRosters();
  worker.global.loginFarm = true;
  tick();
  refreshRoster();
  await new Promise(setImmediate);
  assert.equal(samples, 0);
  assert.deepEqual(worker.farmEngine.currentFarmFriends(actor).map(f => f.uid), ['101']);
  worker.global.serverTimeSync = true;
  tick();
  refreshRoster();
  await new Promise(setImmediate);
  assert.deepEqual(worker.farmEngine.currentFarmFriends(actor).map(f => f.uid), ['101', '102']);
  assert.equal(logs.filter(entry => entry.message.includes('校对服务器时间完成')).length, 0);
  tick();
  refreshRoster();
  await new Promise(setImmediate);
  assert.equal(logs.filter(entry => entry.message.includes('校对服务器时间完成')).length, 1);
  active = false;
  finishRead({ ok: true, data: [{ uId: '103', uin: '203' }] });
  await new Promise(setImmediate);
  assert.deepEqual(worker.farmEngine.currentFarmFriends(actor).map(f => f.uid), ['101', '102', '103']);
  tick();
  assert.equal(samples, 2);
  assert.equal(rosterReads, 3);

  active = true;
  worker.global.serverTimeSync = false;
  worker.farm.autoAcceptFriends = true;
  const actions = [];
  let finishList;
  worker.cgi.callNC = async name => {
    actions.push(name);
    return new Promise(resolve => { finishList = resolve; });
  };
  worker.cgi.farmAcceptFriend = async (qq, t) => {
    actions.push([qq, t]);
    return { ok: true, data: { ecode: 0 } };
  };
  refreshRoster();
  refreshRoster();
  assert.deepEqual(actions, ['NCInvitList']);
  finishList({ ok: true, data: { ecode: 0, list: [{ owner: 2, status: 0, uin: '902', t: 17 }] } });
  await new Promise(setImmediate);
  assert.deepEqual(actions, ['NCInvitList', ['902', '17']]);
  assert.equal(rosterReads, 4);
  refreshRoster();
  worker.farm = { ...worker.farm, autoAcceptFriends: false };
  finishList({ ok: true, data: { ecode: 0, list: [{ owner: 2, status: 0, uin: '903', t: 18 }] } });
  await new Promise(setImmediate);
  assert.deepEqual(actions, ['NCInvitList', ['902', '17'], 'NCInvitList']);
});

test('原生节气偷种按钮复用账号巡检，停工撤销后台工作许可', async () => {
  const { worker } = createWorker({ jqStealEnable: true, jqStealFriends: '910002；910003', jqStealOtherHour: 17 });
  worker.cgi.callNC = async () => ({ ok: true, data: { ecode: 0 }, raw: '', message: 'ok' });
  worker.cgi.callNCOnce = async () => ({ ok: true, data: { ecode: 0 }, raw: '', message: 'ok' });
  worker.cgi.callShark = async () => ({ ok: true, data: { ecode: 0 }, raw: '', message: 'ok' });
  worker.cgi.getFriends = async () => ({ ok: true, data: [], raw: '', message: 'ok' });
  worker.start('farm');
  assert.equal(worker.workGate()('farm'), true);
  const result = await worker.runNativeModuleAction('jieqi', 'steal');
  assert.equal(typeof result.message, 'string');
  assert.equal(result.module, 'jieqi');
  worker.stop('farm');
  assert.equal(worker.workGate()('farm'), false);
});

test('农牧各按本域间隔自动休息，同时保留仍在工作的另一端', async () => {
  const { worker, logs, calls } = createWorker({ workMinutes: 2, restDelayMinutes: 1 }, { workMinutes: 4, restDelayMinutes: 2 });
  worker.start();
  const started = worker.status.onlineSince;
  const originalPermit = worker.workGate();
  worker.advanceWorkSchedule(started + 120_000);
  assert.deepEqual(worker.snapshot().workDomains, {
    farm: { state: 'resting', nextChangeAt: started + 180_000 },
    ranch: { state: 'working', nextChangeAt: started + 240_000 },
  });
  assert.equal(worker.status.state, 'working');
  await worker.smallLoop();
  assert.deepEqual(calls, ['ranch read', 'ranch cycle']);
  assert.equal(originalPermit('farm'), false);
  assert.equal(originalPermit('ranch'), true);

  worker.smallLoop = async (domains) => { calls.push(`resume ${domains.join(',')}`); };
  worker.advanceWorkSchedule(started + 180_000);
  assert.equal(worker.status.workDomains.farm.state, 'working');
  assert.equal(worker.status.workDomains.farm.nextChangeAt, started + 300_000);
  assert.equal(originalPermit('farm'), false, '先前暂停的旧循环不能在恢复后继续发送请求');
  assert.equal(calls.at(-1), 'resume farm');
  worker.advanceWorkSchedule(started + 240_000);
  assert.equal(worker.status.workDomains.ranch.state, 'resting');
  assert.equal(worker.status.workDomains.ranch.nextChangeAt, started + 360_000);
  assert.ok(logs.some(({ channel, message }) => channel === 'farm' && message === '休息完毕，开启工作'));
  assert.ok(logs.some(({ channel, message }) => channel === 'ranch' && message === '自动休息'));
});

test('关闭的场景无后台请求，两边同时休息时账号显示休息', async () => {
  const { worker, calls, logs } = createWorker({ workMinutes: 1, restDelayMinutes: 3 }, {}, { loginRanch: false });
  const farmRequests = [];
  const reply = name => {
    farmRequests.push(name);
    return { ok: true, data: { ecode: 0 }, raw: '', message: 'ok' };
  };
  worker.cgi.farmBuLingIndex = async () => reply('farmBuLingIndex');
  worker.cgi.callNC = async action => reply(action);
  worker.cgi.callNCOnce = async action => reply(action);
  worker.desktopFarmLoginDaily = Promise.resolve(true);
  worker.desktopFarmLoginFollowup = { pending: Promise.resolve(true), done: true };
  worker.start();
  await worker.smallLoop();
  assert.deepEqual(calls, ['farm read', 'farm cycle'], JSON.stringify(logs));
  worker.advanceWorkSchedule(worker.status.onlineSince + 60_000);
  assert.equal(worker.status.state, 'resting');
  assert.equal(worker.status.workDomains.ranch.state, 'idle');
  const beforeRest = farmRequests.slice();
  await worker.smallLoop();
  assert.deepEqual(farmRequests, beforeRest);
  assert.deepEqual(calls, ['farm read', 'farm cycle']);
  worker.stop();
  assert.equal(worker.status.workDomains.farm.state, 'idle');
  assert.equal(worker.status.workDomains.ranch.state, 'idle');
});

test('牧场旧配置的小数分钟按整数访问器安排工作与休息', () => {
  const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync('{"MCWorkRest":true,"MCWorkTime":30.75,"MCRestTime":2.5,"MCCheckServerTimeNum":9.75}'));
  assert.equal(ranchOptions.checkServerTimeMinutes, 9.75);
  const { worker } = createWorker({}, ranchOptions);
  worker.start();
  const started = worker.status.onlineSince;
  worker.advanceWorkSchedule(started + 31 * 60000 - 1);
  assert.equal(worker.status.workDomains.ranch.state, 'working');
  worker.advanceWorkSchedule(started + 31 * 60000);
  assert.equal(worker.status.workDomains.ranch.state, 'resting');
  assert.equal(worker.status.workDomains.ranch.nextChangeAt, started + 33 * 60000);
  worker.stop();
});

test('自动休息计时到期立即查询本侧小手，常规工作并行恢复，结果按场景保存', async () => {
  const { worker, calls } = createWorker(
    { workMinutes: 1, restDelayMinutes: 1 },
    { workMinutes: 2, restDelayMinutes: 1 },
  );
  const farmRead = Promise.withResolvers();
  worker.cgi.getFarmFriendList = async () => { calls.push('farm roster'); return farmRead.promise; };
  worker.cgi.getPastureFriendList = async () => {
    calls.push('ranch roster');
    return { ok: true, data: [{ uId: '8000022', uin: '9000022', pf: 1, userName: '牧场友人' }] };
  };
  worker.cgi.farmStatusFilter = async (...fields) => {
    calls.push(['farm hand', ...fields]);
    return { ok: true, data: { status: { '8000011': { '1': 1800000001 } } } };
  };
  worker.cgi.callMC = async (action, fields) => {
    calls.push([action, fields]);
    return { ok: true, data: { userFlag: { '8000022': { b: 1800000022 } } } };
  };
  worker.smallLoop = async (domains) => { calls.push(['resume', ...domains]); };
  worker.start();
  const started = worker.status.onlineSince;
  worker.advanceWorkSchedule(started + 60_000);
  worker.advanceWorkSchedule(started + 119_999);
  assert.deepEqual(calls, []);
  worker.advanceWorkSchedule(started + 120_000);
  worker.advanceWorkSchedule(started + 120_000);
  assert.deepEqual(calls, ['farm roster', ['resume', 'farm']]);
  assert.equal(worker.status.workDomains.ranch.state, 'resting');
  farmRead.resolve({ ok: true, data: [{ uId: '8000011', uin: '9000011', userName: '农场友人' }] });
  await new Promise(setImmediate);
  assert.deepEqual(calls.at(-1), ['farm hand', '8000007', '8000011', '9000011']);
  assert.equal(worker.snapshot().restSmallHands.farm.rows[0].nick, '农场友人');
  assert.equal(worker.snapshot().restSmallHands.ranch, undefined);

  worker.advanceWorkSchedule(started + 180_000);
  await new Promise(setImmediate);
  assert.deepEqual(calls.slice(-3), ['ranch roster', ['resume', 'ranch'], ['GetMCHelp', { uidlist: '8000022', optflag: 1, expflag: 0 }]]);
  assert.equal(worker.snapshot().restSmallHands.ranch.rows[0].nick, '牧场友人');
  assert.equal(worker.status.workDomains.farm.state, 'resting');
  worker.stop();
});

test('停工撤销正在恢复的小手检查，安全模式保持关闭后台好友查询', async () => {
  const farm = { workMinutes: 1, restDelayMinutes: 1 };
  for (const safeMode of [false, true]) {
    const { worker } = createWorker(farm, {}, { loginRanch: false, safeMode });
    const roster = Promise.withResolvers();
    let queries = 0;
    worker.smallLoop = async () => {};
    worker.cgi.getFarmFriendList = async () => { queries++; return roster.promise; };
    worker.cgi.farmStatusFilter = assert.fail;
    worker.start('farm');
    const started = worker.status.onlineSince;
    worker.advanceWorkSchedule(started + 60_000);
    worker.advanceWorkSchedule(started + 120_000);
    assert.equal(queries, safeMode ? 0 : 1);
    worker.stop();
    roster.resolve({ ok: true, data: [{ uId: '8000011', uin: '9000011' }] });
    await new Promise(setImmediate);
    assert.equal(worker.snapshot().restSmallHands, undefined);
  }
});

test('手动小手按原版键序显示并派发，只使用这次回包中的好友', async (t) => {
  t.mock.timers.enable({ apis: ['setTimeout'] });
  const { worker } = createWorker({ friendHelp: true, noFish: true }, { friendHelp: true, friendPost: true, noScrounge: true });
  const a = '9007199254740992', b = '9007199254740993', unmarked = '9007199254740991';
  const roster = [a, b, unmarked].map((uId, index) => ({ uId, uin: String(910100 + index), pf: 1,
    exp: index === 2 ? 4200 : 600, pastrueExp: index === 2 ? 4200 : 600 }));
  const now = Date.parse('2026-12-08T23:59:56+08:00');
  const nextDay = 25569 + (now / 1000 + 4 + 28800) / 86400;
  const queries = [], visits = [];
  worker.session.ranchNow = () => now;
  worker.smallLoop = async () => {};
  const ranchContext = worker.ranchFriendWorkContext.bind(worker);
  worker.ranchFriendWorkContext = (uid, active) => ({ ...ranchContext(uid, active),
    loadHelpLimits: undefined, saveHelpLimits: undefined, friendCache: undefined });
  let ranchRosterReads = 0;
  worker.cgi.getFarmFriendList = async () => ({ ok: true, data: roster });
  worker.cgi.getPastureFriendList = async () => { ranchRosterReads++; return { ok: true, data: roster }; };
  worker.cgi.farmStatusFilter = async (_actor, uidList, qqList) => {
    assert.equal(uidList, `${unmarked},${b},${a}`);
    assert.equal(qqList, '910102,910101,910100');
    queries.push('farm');
    return { ok: true, data: { status: { [a]: { 2: 1 }, [b]: { 2: 1 }, [unmarked]: {}, '1': { 2: 1 } } } };
  };
  worker.cgi.callMC = async (action, params) => {
    assert.equal(action, 'GetMCHelp');
    assert.deepEqual(params, { uidlist: `${unmarked},${b},${a}`, optflag: 1, expflag: 0 });
    queries.push('ranch');
    return { ok: true, data: { userFlag: { [a]: { p: 1 }, [b]: { g: String(nextDay) }, [unmarked]: {}, '1': { p: 1 } } } };
  };
  worker.cgi.farmGetFriendIndex = async (uid) => {
    visits.push(['farm', uid]);
    return { ok: true, data: { user: { uId: uid }, farmlandStatus: [] } };
  };
  worker.cgi.getFriendPasture = async (uid) => {
    visits.push(['ranch', uid]);
    return { ok: true, data: { code: 1, animal: [] } };
  };
  const idle = await worker.executePopupAction('检查小手列表', 'ranch');
  assert.equal(idle.ok, true);
  assert.deepEqual(idle.smallHandRows.map(({ uid }) => uid), [b, a, unmarked]);
  assert.deepEqual(idle.smallHandRows[0].fields, [{ label: '赶产倒计时', kind: 'countdown', value: now / 1000 + 4 }]);
  assert.deepEqual(visits, []);

  worker.start();
  const checks = await Promise.all(['farm', 'ranch'].map(domain => worker.executePopupAction('检查小手列表', domain)));
  assert.deepEqual(checks.map(check => check.smallHandRows.map(({ uid }) => uid)), [[b, a, unmarked], [b, a, unmarked]]);
  for (let i = 0; i < 2; i++) {
    t.mock.timers.tick(1000);
    await new Promise(setImmediate);
  }
  assert.deepEqual(queries, ['ranch', 'ranch', 'farm']);
  assert.equal(ranchRosterReads, 1);
  assert.deepEqual(visits.filter(([domain]) => domain === 'farm'), [['farm', b], ['farm', a]]);
  assert.deepEqual(visits.filter(([domain]) => domain === 'ranch'), [['ranch', b], ['ranch', a]]);
  worker.stop();
});

for (const pendingPhase of ['名册', '状态']) {
  test(`牧场手动小手切号后丢弃旧${pendingPhase}回包，保留新账号的名单和查询结果`, async () => {
    const { worker } = createWorker();
    worker.cgi = new CgiClient(worker.session);
    const oldActor = worker.session.uId;
    const stale = Promise.withResolvers();
    const started = Promise.withResolvers();
    const friend = (uid) => ({ uId: uid, uin: uid, pf: true, userName: uid });
    const ready = (data) => ({ ok: true, data });
    const handRequests = [];
    worker.cgi.getPastureFriendList = async () => {
      if (worker.session.uId === oldActor && pendingPhase === '名册') {
        started.resolve();
        return stale.promise;
      }
      return ready([friend(worker.session.uId === oldActor ? '101' : '202')]);
    };
    worker.cgi.callMC = async (action, fields) => {
      assert.equal(action, 'GetMCHelp');
      handRequests.push(fields.uidlist);
      if (fields.uidlist === '101') {
        started.resolve();
        return stale.promise;
      }
      return ready({ userFlag: { '202': {} } });
    };
    const check = () => worker.executePopupAction('检查小手列表', 'ranch');
    const old = check();
    await started.promise;
    worker.clearRanchSession();
    worker.session.uId = '8000008';
    const fresh = await check();
    assert.deepEqual(fresh.smallHandRows.map(row => row.uid), ['202']);
    stale.resolve(pendingPhase === '名册' ? ready([friend('101')]) : ready({ userFlag: { '101': {} } }));
    assert.equal((await old).ok, false);
    assert.deepEqual(worker.status.ranch.friends.map(row => row.uid), ['202']);
    assert.deepEqual(handRequests, pendingPhase === '名册' ? ['202'] : ['101', '202']);
  });
}

test('休息恢复跳过正在派发好友的同域小手，另一域仍可检查', async (t) => {
  t.mock.timers.enable({ apis: ['setTimeout'] });
  const { worker } = createWorker({ friendHelp: true, noFish: true, noScrounge: true });
  const uid = '9007199254740993';
  const calls = [];
  const land = Promise.withResolvers();
  const roster = async () => ({ ok: true, data: [{ uId: uid, uin: '910103', pf: 1 }] });
  worker.cgi.getFarmFriendList = worker.cgi.getPastureFriendList = roster;
  worker.cgi.farmStatusFilter = async () => {
    calls.push('farm hand');
    return { ok: true, data: { status: calls.filter(name => name === 'farm hand').length === 1 ? { [uid]: { 2: 1 } } : {} } };
  };
  worker.cgi.farmGetFriendIndex = async () => { calls.push('farm visit'); return land.promise; };
  worker.cgi.callMC = async () => { calls.push('ranch hand'); return { ok: true, data: { userFlag: {} } }; };
  worker.start();

  assert.equal((await worker.executePopupAction('检查小手列表', 'farm')).ok, true);
  await worker.refreshSmallHandsAfterRest('farm');
  await worker.refreshSmallHandsAfterRest('ranch');
  assert.deepEqual(calls, ['farm hand', 'ranch hand']);
  assert.equal(worker.snapshot().restSmallHands.farm, undefined);
  assert.ok(worker.snapshot().restSmallHands.ranch);

  t.mock.timers.tick(1000);
  await new Promise(setImmediate);
  await worker.refreshSmallHandsAfterRest('farm');
  assert.deepEqual(calls, ['farm hand', 'ranch hand', 'farm visit']);
  land.resolve({ ok: true, data: { user: { uId: uid }, farmlandStatus: [{ a: 0, b: 0 }] } });
  await new Promise(setImmediate);
  await worker.refreshSmallHandsAfterRest('farm');
  assert.deepEqual(calls, ['farm hand', 'ranch hand', 'farm visit', 'farm hand']);
  assert.ok(worker.snapshot().restSmallHands.farm);
  worker.stop();
});

test('手动小手可提交同类任务，旧授权完成时保留新授权的自动任务门控', () => {
  const jobs = new FriendSmallHandJobs();
  const first = jobs.begin('manual');
  const second = jobs.begin('manual');
  assert.equal(jobs.begin('automatic'), undefined);
  first();
  assert.equal(jobs.begin('automatic'), undefined);

  jobs.reset();
  const replacement = jobs.begin('automatic');
  second();
  assert.equal(jobs.begin('automatic'), undefined);
  replacement();
  assert.ok(jobs.begin('automatic'));
});

test('手动开始和停止各自生效，停下一侧时另一侧保留当前阶段', () => {
  const { worker, calls } = createWorker({ workMinutes: 1 }, { workMinutes: 2 });
  worker.smallLoop = async (domains) => { calls.push([...domains]); };
  worker.start('farm');
  const started = worker.status.onlineSince;
  assert.equal(worker.status.workDomains.farm.state, 'working');
  assert.equal(worker.status.workDomains.ranch.state, 'idle');
  const previousFarmWork = worker.workGate();
  worker.start('ranch');
  assert.equal(worker.status.workDomains.ranch.state, 'working');
  assert.deepEqual(calls, [['ranch']]);
  const ranchData = { ...worker.status.workDomains.ranch };
  worker.stop('farm');
  assert.equal(previousFarmWork('farm'), false);
  assert.equal(worker.status.workDomains.farm.state, 'idle');
  assert.deepEqual(worker.status.workDomains.ranch, ranchData);
  assert.equal(worker.status.onlineSince, started);

  worker.start('farm');
  assert.deepEqual(calls, [['ranch'], ['farm']]);
  assert.equal(previousFarmWork('farm'), false);
  worker.stop('ranch');
  worker.stop('farm');
  assert.equal(worker.status.state, 'idle');
  assert.equal(worker.status.onlineSince, null);

  worker.start();
  assert.equal(worker.status.workDomains.farm.state, 'working');
  assert.equal(worker.status.workDomains.ranch.state, 'working');
});

test('购苗暂停只撤销农场工作许可，手动刷新后新一轮恢复', async () => {
  const { worker, calls } = createWorker({ restDelay: false }, { restDelay: false });
  worker.startDesktopFarmCalendar = () => {};
  worker.refreshDesktopJieqi = async () => {};
  worker.runDesktopNutrientsWhileWorking = async () => {};
  worker.start();
  const oldPermit = worker.workGate();
  worker.handleFarmFundsShortage('购买鱼苗金币不足');
  await worker.farmRecoverySaleRequest;
  worker.handleFarmFundsShortage('购买鱼苗金币不足');
  const pausedPermit = worker.workGate();
  assert.deepEqual(worker.snapshot().workDomains.farm, { state: 'striking', nextChangeAt: null, reason: '购买鱼苗金币不足' });
  assert.equal(worker.snapshot().workDomains.ranch.state, 'working');
  await worker.smallLoop();
  assert.deepEqual(calls, ['ranch read', 'ranch cycle']);
  assert.equal(oldPermit('farm'), false);
  assert.equal(oldPermit('ranch'), true);

  worker.smallLoop = async (domains) => { calls.push(`resume ${domains.join(',')}`); };
  await worker.executePopupAction('刷新数据', 'farm', {});
  assert.deepEqual(calls.slice(-2), ['farm read', 'resume farm']);
  assert.deepEqual(worker.snapshot().workDomains.farm, { state: 'working', nextChangeAt: null });
  assert.equal(oldPermit('farm'), false);
  assert.equal(pausedPermit('farm'), false);
  assert.equal(worker.workGate()('farm'), true);
  assert.equal(oldPermit('ranch'), true);
  worker.stop();
});

test('原版解锁拒绝只允许本次购苗续发，停工、休息及授权变化分域处理', async () => {
  for (const outcome of ['first-entry', 'finished', 'ranch-resting', 'manual-rest', 'stop', 'stop-restart', 'reauth', 'expired', 'option-change']) {
    const { worker, logs } = createWorker({
      autoBuyFish: true, fishStockMode: '只下面打钩的鱼苗', fishStockId: 4, fishBagFirst: false,
      autoMussels: false, mustDouble: false, restDelay: false,
    }, { restDelay: outcome === 'ranch-resting', workMinutes: 2, restDelayMinutes: 1 });
    worker.startDesktopFarmCalendar = () => {};
    worker.refreshDesktopJieqi = async () => {};
    worker.runDesktopNutrientsWhileWorking = async () => {};
    worker.runDesktopFarmLoginDaily = async () => true;
    worker.refreshDesktopFarmFamily = async () => {};
    worker.runDomainCycle = AccountWorker.prototype.runDomainCycle;
    worker.lastRawFarm = { user: { level: 3, coupon: 0 }, farmlandStatus: [] };
    worker.status.farm.fish = { level: 11, opened: true, registered: true };
    const fish = { id: 4, name: '蝶鱼', level: 2, poolLevel: 0, capacity: 2, buyPrice: 100, couponPrice: 0,
      moneyPerHour: 5, shopVisible: true };
    Object.assign(worker.gamedata, { fish: () => fish, fishes: () => [fish],
      fishPoolLevels: () => [{ level: 11, capacity: 6, requiredFry: [] }] });
    const requests = [];
    let buys = 0;
    worker.session.gtk = () => 0;
    worker.session.fetch = async (url, init) => {
      const route = new URL(url).pathname.split('/').at(-1);
      const fields = new URLSearchParams(init.body);
      if (route === 'cgi_fish_index') return Response.json({ ecode: 0, lv: 11, fish: [] });
      if (route === 'cgi_farm_getuserseed') return Response.json([]);
      if (route === 'cgi_fish_unlock') {
        requests.push(['unlock', fields.get('fid')]);
        return Response.json({ code: 0, direction: '无法解锁鱼苗' });
      }
      if (route === 'cgi_fish_buy') {
        requests.push(['buy', fields.get('fid'), fields.get('num')]);
        if (++buys === 1) return Response.json({ code: 0, direction: '鱼苗锁定' });
        return Response.json(outcome === 'expired' ? { ecode: -10004 } : { code: 1, num: 3 });
      }
      return Response.json({ ecode: 0 });
    };
    const cgi = new CgiClient(worker.session, '', { ranchSessionRevision: () => worker.ranchAuthRevision });
    cgi.setPacing(false);
    worker.cgi = cgi;
    const call = cgi.callNCOnce.bind(cgi);
    cgi.callNCOnce = async (action, fields) => {
      if (action === 'BuyFish' && buys === 1) {
        if (outcome === 'first-entry') {
          assert.equal(worker.snapshot().workDomains.farm.state, 'working');
          assert.equal(worker.farmRecoverySaleQueued, true);
          return call(action, fields);
        }
        assert.equal(worker.snapshot().workDomains.farm.reason, '鱼苗解锁失败');
        assert.equal(worker.snapshot().workDomains.ranch.state, outcome === 'ranch-resting' ? 'resting' : 'working');
        await assert.rejects(call('FishRaise', { fid: 4 }), AutomaticWorkSuspended);
        if (outcome === 'manual-rest') worker.rest(60);
        if (outcome === 'stop' || outcome === 'stop-restart') worker.stop('farm');
        if (outcome === 'stop-restart') worker.start('farm');
        if (outcome === 'reauth') worker.ranchAuthRevision++;
        if (outcome === 'option-change') worker.farm = { ...worker.farm, autoBuyFish: false };
      }
      return call(action, fields);
    };
    worker.start();
    if (outcome !== 'first-entry') {
      worker.resumeFarmResource();
      await worker.farmRecoverySaleRequest;
    }
    if (outcome === 'ranch-resting') {
      worker.workPhase.ranch.state = 'resting';
      worker.advanceWorkSchedule();
    }
    await worker.smallLoop(['farm']);
    assert.deepEqual(requests, [['buy', '4', '3'], ['unlock', '4'],
      ...(['first-entry', 'finished', 'ranch-resting', 'expired'].includes(outcome) ? [['buy', '4', '3']] : [])], `${outcome} ${JSON.stringify(logs)}`);
    assert.equal(worker.session.authExpired, outcome === 'expired');
    if (outcome === 'finished') assert.equal(worker.snapshot().workDomains.farm.state, 'striking');
    worker.stop();
  }
});

test('原版两个小时派发农牧自动出售，购苗暂停时农场出售仍可恢复工作', async () => {
  const { worker, calls } = createWorker({ restDelay: false, autoSaleFishes: true }, { restDelay: false, mcAutoSale: true });
  worker.startDesktopFarmCalendar = () => {};
  worker.smallLoop = async (domains) => { calls.push(`resume ${domains.join(',')}`); };
  worker.farmEngine.runAutoSale = async (ctx) => {
    calls.push('auto sale');
    assert.equal(worker.workGate()('farm'), false);
    assert.equal(worker.workGate()('ranch'), true);
    ctx.onAutoSaleCompleted();
    return true;
  };
  worker.ranchEngine.runAutoSale = async () => { calls.push('auto ranch'); return true; };
  worker.start();
  worker.farmRecoverySaleQueued = true;
  worker.pauseFarmResource('购买鱼苗金币不足');
  const due = Date.now() + 1000;
  worker.warehouseAutoSaleAt = due;
  worker.checkDesktopWarehouseAutoSaleClock(due - 1);
  assert.deepEqual(calls, []);
  worker.checkDesktopWarehouseAutoSaleClock(due);
  await worker.farmAutoSaleRequest.pending;
  assert.deepEqual(calls, ['auto sale', 'auto ranch', 'resume farm']);
  assert.equal(worker.warehouseAutoSaleAt, due + 7_200_000);
  assert.equal(worker.snapshot().workDomains.farm.state, 'working');
  worker.stop();
});

test('农场恢复首次按农牧顺序派发，后续暂停，凌晨只复位农场派发标记', async () => {
  for (const loginRanch of [true, false]) {
    const { worker, calls } = createWorker({ autoSaleFishes: true, restDelay: false },
      { mcAutoSale: true, restDelay: false }, { loginRanch });
    worker.startDesktopFarmCalendar = () => {};
    worker.refreshDesktopJieqi = async () => {};
    worker.runDesktopFarmDaily = async (sellWarehouse) => { assert.equal(sellWarehouse, false); return true; };
    worker.farmEngine.runAutoSale = async () => { calls.push('farm sale'); return true; };
    worker.ranchEngine.runAutoSale = async () => { calls.push('ranch sale'); return true; };
    worker.start();
    worker.ranchRecoverySaleQueued = true;

    await withAutomaticWork((domain) => domain === 'farm', async () => {
      worker.handleFarmFundsShortage('购买鱼苗金币不足');
      assert.equal(worker.snapshot().workDomains.farm.state, 'working');
      await worker.farmRecoverySaleRequest;
    });
    assert.deepEqual(calls, loginRanch ? ['farm sale', 'ranch sale'] : ['farm sale']);
    worker.handleFarmFundsShortage('购买鱼苗金币不足');
    assert.equal(worker.snapshot().workDomains.farm.state, 'striking');
    assert.equal(worker.farmRecoverySaleRequest, undefined);

    const due = Date.parse('2026-12-08T03:00:00+08:00') / 1000;
    worker.checkDesktopFarmEarlyReset(due - 1);
    assert.equal(worker.farmRecoverySaleQueued, true);
    const beforeReset = calls.length;
    worker.checkDesktopFarmEarlyReset(due);
    await worker.farmAutoSaleRequest.pending;
    assert.deepEqual(calls.slice(beforeReset), ['farm sale']);
    assert.equal(worker.farmRecoverySaleQueued, false);
    assert.equal(worker.ranchRecoverySaleQueued, true);
    worker.checkDesktopFarmEarlyReset(due + 1);
    assert.equal(worker.farmAutoSaleRequest, undefined);

    assert.equal(worker.resumeFarmResource(), false);
    assert.equal(worker.snapshot().workDomains.farm.state, 'striking');
    await worker.farmRecoverySaleRequest;
    await worker.refreshFarm();
    assert.equal(worker.snapshot().workDomains.farm.state, 'working');
    worker.handleFarmFundsShortage('购买鱼苗金币不足');
    assert.equal(worker.snapshot().workDomains.farm.state, 'striking');
    worker.smallLoop = async () => {};
    worker.onOptionsChanged('农场设置');
    assert.equal(worker.snapshot().workDomains.farm.state, 'working');
    await worker.farmAutoSaleRequest?.pending;
    worker.stop();
  }
});

test('仓库已确认卖出果实、成鱼后回读对应分区并恢复农场，未知出售保持暂停', async () => {
  const { worker, calls } = createWorker({ restDelay: false }, { restDelay: false });
  worker.startDesktopFarmCalendar = () => {};
  worker.smallLoop = async (domains) => { calls.push(`resume ${domains.join(',')}`); };
  worker.start();
  worker.farmRecoverySaleQueued = true;
  worker.storageData = async (tab) => {
    calls.push(`read ${tab}`);
    return { items: [{ id: 4, num: 2, state: '可出售' }] };
  };
  worker.gamedata.crop = () => ({ seedCouponPrice: 0 });
  worker.gamedata.fish = () => ({ couponPrice: 0 });
  const confirmed = { ok: true, data: { code: 1 } };
  worker.cgi.sellFarmFruitIds = async () => { calls.push('sell crop'); return confirmed; };
  let fishConfirmed = false;
  worker.cgi.sellFarmFishIds = async () => {
    calls.push('sell fish');
    return fishConfirmed ? confirmed : { ok: false, data: null };
  };
  const selection = [{ id: 4, num: 2 }];
  worker.pauseFarmResource('鱼苗解锁失败');
  await worker.sellStorageCategory('fish', selection);
  assert.equal(worker.snapshot().workDomains.farm.state, 'striking');
  assert.deepEqual(calls, ['read fish', 'sell fish', 'read fish']);

  fishConfirmed = true;
  for (const tab of ['fish', 'crop']) {
    worker.pauseFarmResource('鱼苗解锁失败');
    calls.length = 0;
    await worker.sellStorageCategory(tab, selection);
    assert.deepEqual(calls, [`read ${tab}`, `sell ${tab}`, `read ${tab}`, 'resume farm']);
    assert.equal(worker.snapshot().workDomains.farm.state, 'working');
    assert.equal(worker.snapshot().workDomains.ranch.state, 'working');
  }
  worker.stop();
});

test('成品出售收尾回读与超额出售结束后才恢复农场，未确认成交时保持暂停', async () => {
  for (const outcome of ['confirmed', 'rejected', 'unknown', 'read-error', 'empty']) {
    const { worker, calls } = createWorker({ autoSaleRecipe: true, workStockTarget: 3, restDelay: false }, { restDelay: false });
    worker.startDesktopFarmCalendar = () => {};
    worker.smallLoop = async () => { calls.push(['resume farm']); };
    worker.gamedata.recipe = (id) => ({ name: `样本成品 ${id}`, sellPrice: 2, level: 1 });
    const counts = new Map([[1, 3], [2, 7]]);
    worker.cgi.getWorkProductList = async (bypass) => {
      calls.push(['read', bypass]);
      if (bypass && outcome === 'read-error') return { ok: false, message: '回读失败' };
      return { ok: true, data: { ecode: 0, product: [...counts].map(([id, num]) => ({ id, num })) } };
    };
    worker.cgi.callNC = async (action, { id, num }) => {
      assert.equal(action, 'NCWorkSale');
      calls.push(['sell', id, num]);
      if (id === 1 && outcome === 'rejected') return { ok: true, data: { code: -1 }, message: '成交被拒绝' };
      if (id === 1 && outcome === 'unknown') return { ok: false, data: null };
      counts.set(id, counts.get(id) - num);
      return { ok: true, data: { code: 1, num } };
    };
    worker.start();
    worker.farmRecoverySaleQueued = true;
    worker.pauseFarmResource('鱼苗解锁失败');
    calls.length = 0;
    const sale = await worker.sellWarehouseStorage('made', outcome === 'empty' ? [] : [{ id: 1, num: 3 }]);
    const completed = outcome !== 'unknown' && outcome !== 'read-error';
    assert.equal(worker.snapshot().workDomains.farm.state, completed ? 'working' : 'striking');
    assert.equal(worker.snapshot().workDomains.ranch.state, 'working');
    assert.deepEqual(calls, [...(outcome === 'empty' ? [] : [['read', false], ['sell', 1, 3]]), ['read', true],
      ...(completed ? [['sell', 2, 4], ['resume farm']] : [])]);
    assert.equal(sale.items?.[1].num, outcome === 'read-error' ? undefined : completed ? 3 : 7);
    if (outcome === 'rejected') assert.match(sale.message, /成交被拒绝.*自动出售 1 项/);
    if (outcome === 'read-error') assert.match(sale.message, /仓库回读：回读失败/);
    worker.stop();
  }
});

test('手动交运输单在自动休息和补苗暂停时回读并售出超额成品', async () => {
  for (const scenario of ['automatic-rest', 'resource-pause', 'rest-during-read', 'manual-rest', 'stop', 'monitor',
    'stop-during-read', 'stop-restart-during-read', 'reauth-during-read']) {
    const { worker, calls } = createWorker({
      autoSaleRecipe: true, workStockTarget: 3, restDelay: true, workMinutes: 1, restDelayMinutes: 2,
    }, {}, { loginRanch: false });
    worker.startDesktopFarmCalendar = () => {};
    worker.smallLoop = async () => {};
    worker.gamedata.recipe = () => ({ name: '样本成品', sellPrice: 2, level: 1 });
    const order = { level: 1, timestamp: 1, condition: [], reward: [{ type: 39, num: 20 }] };
    worker.cgi.getOrderIndex = async () => {
      calls.push(['home']);
      return { ok: true, data: { ecode: 0, info: [order] } };
    };
    worker.cgi.getUserCrop = async (_bypass, buyway) => {
      calls.push(['crops', buyway ?? 0]);
      return { ok: true, data: { ecode: 0, crop: [] } };
    };
    worker.cgi.getWorkProductList = async () => {
      calls.push(['products']);
      if (scenario === 'rest-during-read') worker.advanceWorkSchedule(worker.status.onlineSince + 60_000);
      if (scenario === 'stop-during-read' || scenario === 'stop-restart-during-read') worker.stop('farm');
      if (scenario === 'stop-restart-during-read') worker.start('farm');
      if (scenario === 'reauth-during-read') worker.ranchAuthRevision++;
      return { ok: true, data: { ecode: 0, product: [{ id: 55, num: 6 }] } };
    };
    worker.cgi.callNC = worker.cgi.callNCOnce = async (name, params) => {
      calls.push([name, params]);
      return name === 'NCOrderCommit' ? { ok: true, data: { ecode: 0 } }
        : { ok: true, data: { code: 1, num: params.num } };
    };

    worker.start('farm');
    if (scenario === 'resource-pause') worker.pauseFarmResource('鱼苗解锁失败');
    else if (scenario !== 'rest-during-read') worker.advanceWorkSchedule(worker.status.onlineSince + 60_000);
    if (scenario === 'manual-rest') worker.rest(60);
    if (scenario === 'stop') worker.stop('farm');
    if (scenario === 'monitor') worker.monitor(true);
    assert.equal(worker.workGate()('farm'), scenario === 'rest-during-read', scenario);

    const result = await worker.executePopupAction('提交订单', 'farm', { targetId: 1, menu: 'OrderMenu' });
    assert.equal(result.ok, true, scenario);
    const sells = scenario === 'automatic-rest' || scenario === 'resource-pause' || scenario === 'rest-during-read';
    assert.deepEqual(calls, [['home'], ['NCOrderCommit', { level: 1 }], ['crops', 0], ['crops', 1], ['products'],
      ...(sells ? [['NCWorkSale', { id: 55, num: 3 }]] : []), ...(scenario === 'reauth-during-read' ? [] : [['home']])], scenario);
    assert.equal(worker.cachedStorage.get('made')?.[0].num, scenario === 'reauth-during-read' ? undefined : sells ? 3 : 6, scenario);
    worker.stop();
  }
});

test('牧场设置明确关闭定时结束时取消农场已设的共享计时', () => {
  const { worker } = createWorker({ workUntil: true, onlyOneTime: false, workUntilMinutes: 10 }, { workUntil: false });
  worker.onOptionsChanged('农场设置', ['farm']);
  assert.equal(worker.deferredExitDomain, 'farm');
  worker.onOptionsChanged('牧场设置', ['ranch']);
  assert.equal(worker.deferredExitDomain, undefined);
  worker.start();
  assert.equal(worker.scheduledExit.domain, 'farm');
  worker.onOptionsChanged('牧场设置', ['ranch']);
  assert.equal(worker.scheduledExit, undefined);
});

test('定时退出区分持久配置和仅本次设置，独立于休息阶段继续计时', () => {
  const { worker } = createWorker(
    { workMinutes: 1, restDelayMinutes: 120, workUntil: true, onlyOneTime: false, workUntilMinutes: 10 },
    { workMinutes: 1, restDelayMinutes: 120, workUntil: true, onlyOneTime: true, workUntilMinutes: 3 },
  );
  worker.start();
  const started = worker.status.onlineSince;
  assert.equal(worker.scheduledExit.domain, 'farm');
  assert.equal(worker.scheduledExit.at, started + 600_000);
  worker.advanceWorkSchedule(started + 60_000);
  assert.equal(worker.status.state, 'resting');
  worker.onOptionsChanged('牧场设置', ['ranch']);
  const selected = worker.scheduledExit;
  assert.equal(selected.domain, 'ranch');
  worker.advanceWorkSchedule(selected.at - 1);
  assert.equal(worker.status.state, 'resting');
  worker.advanceWorkSchedule(selected.at);
  assert.equal(worker.status.state, 'idle');
  assert.equal(worker.scheduledExit, undefined);
  worker.start();
  assert.equal(worker.scheduledExit.domain, 'farm');
});

test('本域刷新失败时，有授权的另一域仍能完成工作', async () => {
  const { worker, calls } = createWorker();
  worker.start();
  worker.refreshFarmData = async () => { calls.push('farm read'); return false; };
  await worker.smallLoop();
  assert.deepEqual(calls, ['farm read', 'ranch read', 'ranch cycle']);
});

test('协议层保护请求分域，牧场通过农场主机读取精灵背包仍按牧场归属', async () => {
  const requests = [];
  const session = {
    now: Date.now, gtk: () => '', uId: '8000007',
    fetch: async (url) => { requests.push(url); return new Response('{"ecode":0}'); },
  };
  const client = new CgiClient(session);
  await assert.rejects(withAutomaticWork((domain) => domain === 'farm', () => client.callMC('MCSpriteBag')), AutomaticWorkSuspended);
  assert.equal(requests.length, 0);
  await withAutomaticWork((domain) => domain === 'farm', () => client.callNC('GetFriend', {}));
  await client.callMC('GetMCFriend', {});
  assert.equal(requests.length, 2);
});

test('禁用网站属主停止所有作业并注销当前 QQ 上下文', t => {
  const { worker } = createWorker();
  worker.cgi = new CgiClient(worker.session);
  const calls = [];
  worker.session.suspendOwner = function () {
    calls.push('suspend');
    this.loggedIn = false;
  };
  const clear = worker.clearRanchSession.bind(worker);
  t.mock.method(worker, 'clearRanchSession', () => { calls.push('clear'); clear(); });
  worker.start();
  worker.suspendForDisabledOwner();
  assert.deepEqual(calls, ['suspend', 'clear']);
  const status = worker.snapshot();
  assert.equal(status.state, 'idle');
  assert.equal(status.loggedIn, false);
  assert.equal(status.workDomains.farm.state, 'idle');
  assert.equal(status.workDomains.ranch.state, 'idle');
});
