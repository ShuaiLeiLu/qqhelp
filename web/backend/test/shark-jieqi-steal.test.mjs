import assert from 'node:assert/strict';
import test from 'node:test';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { CgiClient } from '../src/qq/cgi.ts';
import { EMPTY_JIEQI_STEAL_STATE, SharkJieqiStealRunner } from '../src/shark/jieqiSteal.ts';

const monday = new Date(2030, 0, 7, 13).getTime() / 1000;
const actor = { qq: '910001', uid: '80000000000000123' };
const firstFriend = '90000000000000991';
const secondFriend = '90000000000000992';
const steal = 'cgi_farm_steal_v2?mod=farmlandstatus&act=scrounge';
const reply = (data) => ({ ok: true, raw: '', message: 'ok', data });
const ok = (fields) => reply({ ecode: 0, ...fields });
const plan = ok({ seedList: [6101, 6102, 6103, 6104].map((id, index) => ({ id, count: index ? 1 : 5 })) });

function fixture(handle, options = {}) {
  let now = monday;
  let state = structuredClone(EMPTY_JIEQI_STEAL_STATE);
  const calls = [];
  const actions = [];
  const delays = [];
  const runner = () => new SharkJieqiStealRunner({
    cgi: { async callShark(channel, path, body) {
      calls.push({ channel, path, ...body });
      return handle(path, body, now) ?? ok();
    } },
    now: () => now, owner: () => actor,
    readState: () => structuredClone(state), saveState: (value) => { state = structuredClone(value); },
    async delay(ms) { delays.push(ms); now += ms / 1000; await options.onDelay?.(ms); },
    onAction(label) { actions.push(label); },
  });
  return { runner, calls, actions, delays, state: () => state, advance: (seconds) => { now += seconds; } };
}

test('四周计划在七个星期日序的面板剩余额度与原包解析一致', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/stealSeeds.jsc', import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['parseStealPlan','defaultQuota'].map(name => functions.find(row => row.name === name).source).join('\n');
  const original = runInNewContext(source + '\n;[parseStealPlan,defaultQuota]');
  const plans = ['', '4-2=1,2|1=7,8,9,10', '9=8|2=1，2，3，4，5', '4-3=0,0,0,10'];
  for (let week = 1; week <= 4; week++) {
    const counts = [1,1,1,1];
    counts[week - 1] = 5;
    const parsed = original[0](plans[week - 1]);
    for (let day = 1; day <= 7; day++) {
      const env = fixture((_path, fields) => {
        assert.equal(fields.act,9);
        return ok({seedList:counts.map((count,i) => ({id:6101+i,count}))});
      });
      env.advance((day - 1) * 86400);
      const runner = env.runner();
      await runner.start({jq_steal_enable:true, jq_steal_plans:plans, jq_steal_other_hour:null}, () => true);
      const panel = runner.panelSnapshot();
      assert.deepEqual([panel.plan.week,panel.plan.day],[week,day]);
      const expected = parsed.def ? original[1](counts) : parsed.map[day] ?? [0,0,0,0];
      assert.deepEqual(panel.remaining,Array.from(expected));
    }
  }
});

test('跨周配置先匹配，指定好友优先去重，零基地块与成熟监视表单按原版提交', async () => {
  const first = [{ a: 11 }, { a: 6101, s: 2, q: monday - 55_000 }, { a: 6101, s: 4, q: monday - 55_000 }];
  const future = [{ a: 6102, s: 32, q: monday - 49_248 + 30 }];
  const env = fixture((path, fields) => {
    if (fields.act === 9) return plan;
    if (path === 'cgi_farm_getFriendList') return reply([{ uId: firstFriend, uin: '910002', nickname: '指定好友' }]);
    if (path === 'cgi_farm_getFriendList?mod=friend') return reply([{ uId: firstFriend }, { uId: secondFriend, nickname: '普通好友' }]);
    if (path === 'cgi_farm_index') return ok({ user: { uId: fields.ownerId }, farmlandStatus: fields.ownerId === firstFriend ? first : future });
  });
  const worker = env.runner();
  const result = await worker.start({ jq_steal_enable: true, jq_steal_friends: '910002', jq_steal_other_hour: 12,
    jq_steal_plans: ['4-2=1,1,0,0|1=8,8,0,0'] }, () => true);
  assert.match(result.summary, /确认 2 颗/);
  assert.deepEqual(env.calls, [
    { channel: 'nc', path: 'cgi_farm_seedhb', act: 9, uinY: actor.qq, uIdx: actor.uid },
    { channel: 'nc', path: 'cgi_farm_getFriendList', uinlist: '910002' },
    { channel: 'nc', path: 'cgi_farm_getFriendList?mod=friend' },
    { channel: 'nc', path: 'cgi_farm_index', act: 'run', ownerId: firstFriend },
    { channel: 'nc', path: steal, v_client: 1, place: 1, ownerId: firstFriend },
    { channel: 'nc', path: 'cgi_farm_index', act: 'run', ownerId: secondFriend },
    { channel: 'nc', path: 'cgi_farm_index', act: 'run', ownerId: secondFriend },
    { channel: 'nc', path: steal, v_client: 1, place: 0, ownerId: secondFriend },
  ]);
  assert.deepEqual(worker.snapshot(), { confirmed: 2, remaining: [0, 0, 0, 0], scanned: 2, watching: 0, complete: true, running: false });
  assert.equal(env.delays[0], 1000);
  assert.equal(env.actions.length, 2);
  worker.invalidateScan();
  assert.equal(worker.start({}, () => true, true), undefined);
});

test('换周期和重建工作器保留当日剩余额度与地块防重，换日才重置', async () => {
  const lands = [{ a: 6101, q: monday - 90_000 }];
  const env = fixture((path, fields) => {
    if (fields.act === 9) return plan;
    if (path.startsWith('cgi_farm_getFriendList')) return reply([{ uId: firstFriend }]);
    if (path === 'cgi_farm_index') return ok({ farmlandStatus: lands });
  });
  const writes = () => env.calls.filter((call) => call.path === steal);
  const rule = { jq_steal_enable: true, jq_steal_other_hour: 0, jq_steal_plans: ['1-7=2,0,0,0'] };
  const worker = env.runner();
  await worker.start(rule, () => true);
  assert.equal(writes().length, 1);
  assert.deepEqual(worker.snapshot().remaining, [1, 0, 0, 0]);
  const ledger = structuredClone(env.state());
  assert.ok(worker.panelSnapshot().logs.length);
  worker.resetHost();
  const reload = worker.panelSnapshot();
  assert.deepEqual([reload.plan, reload.logs, reload.remaining, reload.scanned, reload.confirmed], [undefined, [], [], 0, 1]);
  assert.deepEqual(env.state(), ledger);
  await worker.start(rule, () => true);
  assert.equal(writes().length, 1);
  assert.deepEqual(worker.snapshot().remaining, [1, 0, 0, 0]);
  const resumed = env.runner();
  await resumed.start(rule, () => true);
  assert.equal(writes().length, 1);
  lands.push({ a: 6101, q: monday - 91_000 });
  await resumed.start(rule, () => true);
  assert.deepEqual(writes().map(({ place }) => place), [0, 1]);
  assert.equal(resumed.start(rule, () => true), undefined);
  env.advance(86_400);
  await resumed.start(rule, () => true);
  assert.deepEqual(writes().map(({ place }) => place), [0, 1, 0, 1]);
  assert.equal(env.state().confirmed, 2);
});

test('02 两轮巡检与原包使用相同的配额、成熟目标、等待和累计数', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/stealSeeds.jsc', import.meta.url));
  const functions = readFunctions(bytes).rows;
  const names = ['refreshPlan', 'weekIdxOf', 'parseStealPlan', 'defaultQuota', 'scanFriends', 'otherHourNum',
    'stealAvailTime', 'doSteal', 'delFarm', 'purgeSeed', 'markFinish', 'stealDue', 'stealCycle', 'aborted'];
  const source = names.map(name => functions.find(row => row.name === name).source).join('\n');
  const rule = { jq_steal_enable: true, jq_steal_other_hour: 0, jq_steal_plans: ['1=2,0,0,0', '1=1,0,0,0'] };
  const service = () => {
    const calls = [];
    let cycle = 0;
    const read = () => {
      calls.push('plan');
      cycle++;
      return { ecode: 0, seedList: [6101, 6102, 6103, 6104].map((id, index) => ({ id, count: index === 1 ? cycle : 1 })) };
    };
    const friends = () => { calls.push('friends'); return [{ uId: firstFriend }]; };
    const farm = (id, now) => {
      calls.push(['farm', id]);
      return { farmlandStatus: [{ a: 6101, q: now - 68400 + (cycle === 1 ? 0 : 14) }] };
    };
    const take = (place, owner) => { calls.push(['take', place, owner]); return { ecode: 0 }; };
    return { calls, read, friends, farm, take };
  };
  const ref = service();
  let clock = monday;
  const delays = [];
  const rt = { stolen: 0, dayKey: 'monday' };
  // The original automatic entry records the day change before calling stealCycle.
  const log = ['新的一天，偷取计划与配额已重置'];
  const original = runInNewContext(source + '\nstealCycle', {
    rt, player: { rule }, ncApi: { seedhb: ref.read, friendList: ref.friends,
      friendFarm: owner => ref.farm(owner, clock), stealCrop: ref.take },
    Date: class extends Date { constructor() { super(clock * 1000); } },
    time: { getTime: () => clock }, dayKey: () => 'monday', STEAL_GROW_SECONDS: 68400,
    CYCLE_SECONDS: 900, WATCH_INTERVAL: 2, CN_DAY: '一二三四五六日', addLog(message) { log.push(message); }, syncStatus() {},
    delay(seconds) { clock += seconds; delays.push(seconds * 1000); },
  });
  const local = service();
  const env = fixture((path, fields, now) => {
    if (fields.act === 9) return reply(local.read());
    if (path.startsWith('cgi_farm_getFriendList')) return reply(local.friends());
    if (path === 'cgi_farm_index') return ok(local.farm(fields.ownerId, now));
    if (path === steal) return reply(local.take(fields.place, fields.ownerId));
    assert.fail(path);
  });
  const worker = env.runner();
  for (const round of [1, 2]) {
    await original(false);
    await worker.start(rule, () => true, false, 'plugin');
    assert.deepEqual(worker.snapshot().remaining, Array.from(rt.quota));
    assert.equal(worker.snapshot().confirmed, rt.stolen);
    assert.equal(rt.stolen, round);
    assert.equal(worker.snapshot().complete, Boolean(rt.finish));
    assert.deepEqual(env.delays, delays);
    assert.deepEqual(local.calls, ref.calls);
    assert.deepEqual(worker.panelSnapshot().logs.map(line => line.replace(/^\[[^\]]+\] /, '')), [...log].reverse());
  }
  assert.equal(worker.start(rule, () => true, true, 'plugin'), undefined);
  assert.match(worker.panelSnapshot().logs[0], /今日已完成偷取，明天再来$/);
});

test('空方案保留最多计数种子的 4 颗默认额度，手动启动则绕过自动开关', async () => {
  const env = fixture((path, fields) => {
    if (fields.act === 9) return ok({ seedList: [6101, 6102, 6103, 6104].map((id, i) => ({ id, count: i === 2 ? 20 : 3 })) });
    if (path === 'cgi_farm_getFriendList') return reply([]);
  });
  const worker = env.runner();
  const rule = { jq_steal_enable: false, jq_steal_other_hour: '', jq_steal_friends: '910002' };
  assert.equal(worker.start(rule, () => true), undefined);
  await worker.start(rule, () => true, true);
  assert.deepEqual(worker.snapshot().remaining, [2, 2, 4, 2]);
  assert.deepEqual(env.calls.map(({ path }) => path), ['cgi_farm_seedhb', 'cgi_farm_getFriendList']);
});

test('监视到期先核对好友地块，作物已经换过时不提交旧监视项', async () => {
  let reads = 0;
  const env = fixture((path, fields) => {
    if (fields.act === 9) return plan;
    if (path.startsWith('cgi_farm_getFriendList')) return reply([{ uId: firstFriend }]);
    if (path === 'cgi_farm_index') return ok({ farmlandStatus: [{ a: ++reads === 1 ? 6101 : 403, q: monday - 68_400 + 25 }] });
  });
  await env.runner().start({ jq_steal_enable: true, jq_steal_other_hour: 0, jq_steal_plans: ['1=1,0,0,0'] }, () => true);
  assert.equal(reads, 2);
  assert.ok(env.calls.every(({ path }) => path !== steal));
});

test('未确认的偷种保留额度并防止复发，服务端上限跨工作器生效', async () => {
  for (const isLimit of [false, true]) {
    const env = fixture((path, fields) => {
      if (fields.act === 9) return plan;
      if (path.startsWith('cgi_farm_getFriendList')) return reply([{ uId: firstFriend }]);
      if (path === 'cgi_farm_index') return ok({ farmlandStatus: [{ a: 6101, q: monday - 80_000 }, { a: 6101, q: monday - 81_000 }] });
      if (path === steal) return isLimit ? { ok: false, message: '今日节气上限', data: { ecode: -1, direction: '今日节气上限' } }
        : { ok: false, message: '请求结果未确认', data: null };
    });
    const rule = { jq_steal_enable: true, jq_steal_other_hour: 0, jq_steal_plans: ['1=1,0,0,0'] };
    const first = await env.runner().start(rule, () => true);
    assert.equal(Boolean(first.stopped), !isLimit);
    assert.equal(env.state().limited, isLimit);
    assert.equal(env.state().confirmed, 0);
    if (!isLimit) assert.deepEqual(env.state().used, { 6101: 1 });
    await env.runner().start(rule, () => true);
    assert.equal(env.calls.filter(({ path }) => path === steal).length, 1);
  }
});

test('插件面板只统计本实例，查计划失败保留上次配额，恢复后清除原因', async () => {
  let reject = false;
  let plot = 0;
  const env = fixture((path, fields) => {
    if (fields.act === 9) return reject ? reply({ ecode: -1, direction: '暂未开场' }) : plan;
    if (path.startsWith('cgi_farm_getFriendList')) return reply([{ uId: firstFriend }]);
    if (path === 'cgi_farm_index') return ok({ farmlandStatus: [{ a: 6101, q: monday - 80000 - plot++ }] });
  });
  const rule = { jq_steal_enable: true, jq_steal_other_hour: 0, jq_steal_plans: ['1=2,0,0,0'] };
  const worker = env.runner();
  const initial = worker.panelSnapshot('plugin');
  await worker.start(rule, () => true);
  assert.deepEqual(worker.panelSnapshot('plugin'), initial);
  await worker.start(rule, () => true, true, 'plugin');
  const plugin = worker.panelSnapshot('plugin');
  assert.equal(plugin.confirmed, 1);
  assert.deepEqual(plugin.remaining, [1, 0, 0, 0]);
  await worker.start(rule, () => true);
  assert.deepEqual(worker.panelSnapshot('plugin'), plugin);
  assert.equal(worker.snapshot('desktop').confirmed, 2);
  reject = true;
  await worker.start(rule, () => true, true, 'plugin');
  const failed = worker.panelSnapshot('plugin');
  assert.equal(failed.direction, '查询节气信息失败[暂未开场]');
  assert.deepEqual(failed.remaining, plugin.remaining);
  assert.deepEqual(failed.plan, plugin.plan);
  reject = false;
  await worker.start(rule, () => true, true, 'plugin');
  assert.equal(worker.panelSnapshot('plugin').direction, undefined);
  assert.equal(worker.snapshot('plugin').confirmed, 2);
  worker.resetHost();
  assert.equal(worker.snapshot('plugin').confirmed, 0);
  assert.equal(worker.snapshot('desktop').confirmed, 3);
});

test('02 同类额度用尽后立即移除其余同类监视，其他种子仍按原地号处理', async () => {
  let worker;
  const counts = [];
  const env = fixture((path, fields) => {
    if (fields.act === 9) return plan;
    if (path.startsWith('cgi_farm_getFriendList')) return reply([{ uId: firstFriend }]);
    if (path === 'cgi_farm_index') return ok({ farmlandStatus: [
      { a: 6101, q: monday - 68400 + 30 }, { a: 6102, q: monday - 68400 + 30 },
      { a: 6101, q: monday - 68400 }, { a: 6103, q: monday - 68400 + 30 },
    ] });
  }, { onDelay() { counts.push(worker.panelSnapshot('plugin').watching); } });
  worker = env.runner();
  await worker.start({ jq_steal_enable: true, jq_steal_other_hour: 0, jq_steal_plans: ['1=1,1,1,0'] }, () => true, false, 'plugin');
  assert.deepEqual(counts.slice(0, 4), [1, 2, 1, 2]);
  assert.deepEqual(env.calls.filter(call => call.path === steal).map(call => call.place), [2, 1, 3]);
});

test('02 完成本日后修改计划不会再开一轮，重新装载才清本实例完成标志', async () => {
  const env = fixture((_path, fields) => fields.act === 9 ? plan : undefined);
  const worker = env.runner();
  const rule = { jq_steal_plans: ['1=0,0,0,0'] };
  await worker.start(rule, () => true, true, 'plugin');
  assert.equal(worker.snapshot('plugin').complete, true);
  rule.jq_steal_plans[0] = '1=2,0,0,0';
  worker.rulesChanged(false);
  assert.equal(worker.start(rule, () => true, true, 'plugin'), undefined);
  assert.equal(env.calls.length, 1);
  const { rows } = readFunctions(readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/stealSeeds.jsc', import.meta.url)));
  const messages = [];
  const accepted = runInNewContext('(' + rows.find(row => row.name === 'stealOnce').source + ')()', {
    player: { rule }, rt: { running: false, finish: true, dayKey: 'today' }, dayKey: () => 'today',
    syncStatus() {}, addLog: message => messages.push(message),
  });
  assert.equal(accepted, false);
  assert.ok(worker.panelSnapshot('plugin').logs[0].endsWith(' ' + messages[0]));
  worker.rulesChanged(true);
  assert.deepEqual(worker.panelSnapshot('plugin').logs, []);
  await worker.start(rule, () => true, true, 'plugin');
  assert.equal(env.calls.length, 2);
  assert.deepEqual(worker.snapshot('plugin').remaining, [2, 0, 0, 0]);
});

test('桌面结束标记独立；02 收到服务端日上限后，两个入口均停到次日', async () => {
  const lands = [{ a: 6101, q: monday - 80000 }];
  let writes = 0;
  const env = fixture((path, fields) => {
    if (fields.act === 9) return plan;
    if (path.startsWith('cgi_farm_getFriendList')) return reply([{ uId: firstFriend }]);
    if (path === 'cgi_farm_index') return ok({ farmlandStatus: lands });
    if (path === steal && ++writes === 2) return { ok: false, message: '今日节气上限', data: { ecode: -1 } };
  });
  const rule = { jq_steal_enable: true, jq_steal_other_hour: 0, jq_steal_plans: ['1-7=1,0,0,0'] };
  const worker = env.runner();
  await worker.start(rule, () => true);
  assert.equal(worker.snapshot().complete, true);
  lands.push({ a: 6101, q: monday - 81000 });
  await worker.start(rule, () => true, true, 'plugin');
  assert.equal(writes, 2);
  assert.equal(env.state().confirmed, 1);
  assert.equal(env.state().limited, true);
  const resumed = env.runner();
  for (const source of ['plugin', 'desktop']) assert.equal(resumed.start(rule, () => true, true, source), undefined);
  env.advance(86400);
  await resumed.start(rule, () => true, true, 'plugin');
  assert.equal(writes, 3);
  assert.equal(env.state().limited, false);
});

test('02 只将当前地块、当前种子的单条节气奖励回执计入面板', async () => {
  const reward = { farmlandIndex: '0', seedId: '6101', harvest: '1', isTerm24Seed: '1' };
  for (const [data, confirmed] of [
    [[reward], 1], [[], 0], [[reward, reward], 0], [[{ ...reward, farmlandIndex: 1 }], 0],
    [[{ ...reward, seedId: 6102 }], 0], [[{ ...reward, harvest: 0 }], 0],
    [[{ ...reward, isTerm24Seed: 0 }], 0], [[{ ...reward, ecode: -1 }], 0],
  ]) {
    // Exercise the same JSON parsing and success classification as a real Shark response.
    const cgi = new CgiClient({ now: () => monday * 1000, gtk: () => '', async fetch() {
      return new Response(JSON.stringify(data));
    } });
    const env = fixture((path, fields) => {
      if (fields.act === 9) return plan;
      if (path.startsWith('cgi_farm_getFriendList')) return reply([{ uId: firstFriend }]);
      if (path === 'cgi_farm_index') return ok({ farmlandStatus: [{ a: 6101, q: monday - 80000 }] });
      if (path === steal) return cgi.callShark('nc', path, fields);
    });
    const worker = env.runner();
    const result = await worker.start({ jq_steal_other_hour: 0, jq_steal_plans: ['1=1,0,0,0'] }, () => true, true, 'plugin');
    assert.equal(worker.snapshot('plugin').confirmed, confirmed);
    assert.equal(Boolean(result.stopped), !confirmed);
    assert.equal(env.calls.filter(call => call.path === steal).length, 1);
  }
});

test('手动与自动共用监视任务，停工失效后不会发送后续请求', async () => {
  let enter;
  let release;
  const sleeping = new Promise((resolve) => { enter = resolve; });
  const wait = new Promise((resolve) => { release = resolve; });
  const env = fixture((path, fields) => fields.act === 9 ? plan : reply([{ uId: firstFriend }]), {
    onDelay: async () => { enter(); await wait; },
  });
  const worker = env.runner();
  const rule = { jq_steal_enable: true, jq_steal_other_hour: 0, jq_steal_friends: '910002' };
  const pending = worker.start(rule, () => true);
  await sleeping;
  assert.equal(worker.start(rule, () => true, true), undefined);
  worker.invalidateScan();
  release();
  await pending;
  assert.deepEqual(env.calls.map(({ path }) => path), ['cgi_farm_seedhb', 'cgi_farm_getFriendList']);
  assert.equal(worker.snapshot().running, false);
});

test('Shark 好友表和好友首页保留超过安全整数的 UID 原文', async () => {
  const session = { now: () => monday * 1000, gtk: () => '', async fetch(url) {
    return new Response(new URL(url).pathname.endsWith('getFriendList')
      ? `callback([{"uId":${firstFriend},"uin":910002}])`
      : `{"ecode":0,"user":{"uId":${firstFriend}},"farmlandStatus":[]}`);
  } };
  const cgi = new CgiClient(session);
  const friends = await cgi.callShark('nc', 'cgi_farm_getFriendList?mod=friend');
  assert.equal(friends.data[0].uId, firstFriend);
  const farm = await cgi.callShark('nc', 'cgi_farm_index', { act: 'run', ownerId: firstFriend });
  assert.equal(farm.data.user.uId, firstFriend);
});
