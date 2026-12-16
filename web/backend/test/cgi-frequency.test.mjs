import assert from 'node:assert/strict';
import { test } from 'node:test';
import { setImmediate } from 'node:timers/promises';
import { AutomaticWorkSuspended, CgiClient, withAutomaticWork } from '../src/qq/cgi.ts';
import { WorkshopStockReader } from '../src/workers/modules/workshop.ts';
import { claimDesktopMagicHistory, claimDesktopMagicMissions, claimDesktopMagicVip } from '../src/workers/modules/magicPoolDaily.ts';

function mockClient(replies, events = {}) {
  const calls = [];
  const cooldowns = [];
  const sentAt = [];
  const forms = [];
  const session = {
    qq: '910123', uId: '80000000000000123', hasCredentials: () => true,
    now: Date.now,
    gtk: () => '',
    fetch: async (url, init) => {
      calls.push(url);
      sentAt.push(Date.now());
      forms.push(new URLSearchParams(init.body));
      const next = replies.shift();
      const raw = typeof next === 'function' ? await next() : next;
      assert.notEqual(raw, undefined, '发出了额外请求');
      if (raw instanceof Error) throw raw;
      return new Response(raw);
    },
  };
  const client = new CgiClient(session, '', {
    onFreqCooldown: (until) => cooldowns.push(until),
    ...events,
  });
  return { client, calls, cooldowns, session, sentAt, forms };
}

function cgiClock(t) {
  t.mock.timers.enable({ apis: ['Date', 'setTimeout'], now: 1_800_000_000_000 });
  return async (ms = 1000) => {
    t.mock.timers.tick(ms);
    await setImmediate();
  };
}

for (const [domain, read] of [
  ['农场', client => client.getFarmIndex()],
  ['牧场', client => client.getPastureEnter()],
]) {
  test(`${domain}首页依次重试无法解码、timeOut 和 -10000，再接受第四次回包`, async t => {
    const tick = cgiClock(t);
    const { client, calls } = mockClient(['<html>暂不可读</html>', '{"errorType":"timeOut"}', '{"ecode":-10000}', 'cb({"ecode":0});']);
    const pending = read(client);
    await setImmediate();
    assert.equal(calls.length, 1);
    await tick(999);
    assert.equal(calls.length, 1);
    await tick(1);
    assert.equal(calls.length, 2);
    await tick();
    assert.equal(calls.length, 3);
    await tick();
    const reply = await pending;
    assert.equal(reply.ok, true);
    assert.deepEqual(reply.data, { ecode: 0 });
    assert.equal(reply.attempts, 4);
    assert.equal(new Set(calls).size, 1);
  });
}

test('查询关闭节拍后仍重试传输错误，耗尽后的 timeOut 不能视为成功', async t => {
  const tick = cgiClock(t);
  const responses = [new Error('读不到响应'), 'null', 'false', '{"errorType":"timeOut"}', '{"ecode":0}'];
  const { client, calls } = mockClient(responses);
  const pending = client.getUserSeed();
  await setImmediate();
  for (let i = 0; i < 3; i++) await tick();
  const reply = await pending;
  assert.equal(reply.ok, false);
  assert.equal(reply.attempts, 4);
  assert.equal(calls.length, 4);
  assert.deepEqual(responses, ['{"ecode":0}']);
});

for (const [inventory, read] of [
  ['背包', client => client.getPasturePackage()],
  ['仓库', client => client.getPastureRepertory()],
]) {
  test(`牧场${inventory}按原版条件重试，第四份有效数组结束读取`, async t => {
    const tick = cgiClock(t);
    const { client, calls, sentAt, forms } = mockClient([
      '{"type":', '{"errorType":"timeOut"}', '{"ecode":"-$2710"}', 'cb([]);',
    ]);
    client.setMaxRetries(1);
    const pending = read(client);
    await setImmediate();
    assert.equal(calls.length, 1);
    await tick(999);
    assert.equal(calls.length, 1);
    await tick(1);
    await tick();
    await tick();
    const reply = await pending;
    assert.equal(reply.ok, true);
    assert.equal(reply.attempts, 4);
    assert.deepEqual(reply.data, []);
    assert.equal(new Set(calls).size, 1);
    assert.deepEqual(sentAt.map(time => time - sentAt[0]), [0, 1000, 2000, 3000]);
    assert.ok(forms.every(form => form.get('uIdx') === '80000000000000123' && form.get('appid') === '358'));
  });

  test(`牧场${inventory}收到可解码标量和非原版超时字段时只提交一次`, async () => {
    const bodies = ['cb(null)', 'false', '{"errorType":"timeout","errorCode":-10000}', '{"ecode":-4294977296}'];
    const { client, calls } = mockClient([...bodies]);
    for (const [index, value] of [null, false, { errorType: 'timeout', errorCode: -10000 }, { ecode: -4294977296 }].entries()) {
      const reply = await read(client);
      assert.equal(reply.attempts, 1);
      assert.equal(calls.length, index + 1);
      assert.deepEqual(reply.data, value);
    }
  });
}

test('成品出售沿用相同编号和数量重试，仅处理最后一份响应', async t => {
  const tick = cgiClock(t);
  const observed = [];
  const { client, calls, sentAt, forms } = mockClient([
    '<html>暂不可读</html>', '{"errorType":"timeOut"}', '{"ecode":-10000}', '{"code":1,"num":3,"name":"样本成品","sale":17}',
  ], { onFarmNativeReply: (name, reply) => observed.push([name, reply.data]) });
  const pending = client.callNC('NCWorkSale', { id: 55, num: 3 });
  await setImmediate();
  await tick(999);
  assert.equal(calls.length, 1);
  await tick(1);
  await tick();
  await tick();
  const reply = await pending;
  assert.equal(reply.attempts, 4);
  assert.deepEqual(observed, [['NCWorkSale', { code: 1, num: 3, name: '样本成品', sale: 17 }]]);
  assert.deepEqual(forms.map(form => [form.get('id'), form.get('num')]), Array.from({ length: 4 }, () => ['55', '3']));
  assert.deepEqual(sentAt.slice(1).map((value, index) => value - sentAt[index]), [1000, 1000, 1000]);

  const denied = mockClient(['{"code":-1}', '{"code":1}']);
  assert.equal((await denied.client.callNC('NCWorkSale', { id: 56, num: 1 })).attempts, 1);
  assert.equal(denied.calls.length, 1);
});

test('自动售成品将第四次可解析超时与不可读回包分别用于缓存和待确认库存', async t => {
  const tick = cgiClock(t);
  for (const terminal of ['{"ecode":-10000}', '<html>仍不可读</html>']) {
    const { client, calls, forms } = mockClient(['{"ecode":-10000}', 'null', '{"errorType":"timeOut"}', terminal, '{"code":1,"num":2}']);
    client.getWorkProductList = async () => ({ ok: true, data: { ecode: 0, product: [{ id: 55, num: 6 }, { id: 56, num: 6 }] } });
    const reader = new WorkshopStockReader();
    let keep = 3;
    const pending = reader.read(client, false, { requestTarget: () => keep, stockTarget: () => keep });
    await setImmediate();
    keep = 4;
    for (let i = 0; i < 3; i++) await tick();
    const result = await pending;
    const parsed = terminal.startsWith('{');
    assert.equal(result.uncertain, !parsed);
    assert.equal(result.rows[0].quantity, parsed ? 4 : 6);
    assert.deepEqual(result.sold, parsed ? [{ id: 56, quantity: 2 }] : []);
    assert.deepEqual(forms.slice(0, 4).map(form => [form.get('id'), form.get('num')]), Array.from({ length: 4 }, () => ['55', '3']));
    assert.equal(calls.length, parsed ? 5 : 4);
  }
});

test('停工取消成品出售的后续重试，同时保留首笔结果未确认', async t => {
  const tick = cgiClock(t);
  const { client, calls } = mockClient(['{"ecode":-10000}', '{"code":1,"num":3}']);
  client.getWorkProductList = async () => ({ ok: true, data: { ecode: 0, product: [{ id: 55, num: 6 }] } });
  const reader = new WorkshopStockReader();
  let working = true;
  const pending = reader.read(client, false, { requestTarget: () => working ? 3 : undefined, stockTarget: () => 3 });
  await setImmediate();
  working = false;
  await tick();
  const result = await pending;
  assert.equal(calls.length, 1);
  assert.equal(result.uncertain, true);
  assert.equal(result.rows[0].quantity, 6);
});

test('授权失效及明确拒绝立即结束查询，单次购苗和插件写入不重发', async () => {
  const { client, calls } = mockClient(['{"ecode":-10004,"errorType":"timeOut"}', '{"ecode":-7}',
    '{"errorType":"timeOut"}', '{"ecode":-10000}']);
  assert.equal((await client.getFarmIndex()).authExpired, true);
  assert.deepEqual((await client.getPastureEnter()).data, { ecode: -7 });
  const write = await client.callNCOnce('BuyFish', { fid: 2, num: 1 });
  assert.equal(write.ok, false);
  assert.equal(write.attempts, 1);
  assert.equal((await client.callShark('nc', 'cgi_farm_seed_sell', { cId: 2 })).attempts, 1);
  assert.equal(calls.length, 4);
});

test('重试等待期间授权切换、冷却或停工都阻止旧查询继续', async t => {
  const tick = cgiClock(t);
  let revision = 1;
  let working = true;
  const waitRead = async ({ client }) => {
    const pending = { reply: client.getFarmIndex() };
    await setImmediate();
    return pending;
  };
  const old = mockClient(['{"ecode":-10000}'], { ranchSessionRevision: () => revision });
  const { reply: stale } = await waitRead(old);
  revision++;
  await tick();
  assert.equal((await stale).attempts, 1);
  assert.equal(old.calls.length, 1);

  const cooling = mockClient(['{"ecode":-10000}']);
  const { reply: paused } = await waitRead(cooling);
  cooling.client.cooldownUntil = Date.now() + 180_000;
  await tick();
  assert.equal((await paused).freqCooldownUntil, cooling.client.cooldownUntil);
  assert.equal(cooling.calls.length, 1);

  const stopped = mockClient(['{"ecode":-10000}']);
  const allowed = withAutomaticWork(() => working, () => stopped.client.getFarmIndex());
  const rejected = assert.rejects(allowed, AutomaticWorkSuspended);
  await setImmediate();
  working = false;
  await tick();
  await rejected;
  assert.equal(stopped.calls.length, 1);
});

test('农场偷取的原版空格错误标志终止请求并标记非好友', async () => {
  const { client, calls } = mockClient(['NOT FOUND KEY ErrNotFriend']);
  const reply = await client.farmStealBatch([0, 3], '12345', '67890', '123');
  assert.equal(reply.notFriend, true);
  assert.equal(reply.attempts, 1);
  assert.equal(calls.length, 1);
});

const desktopLogin = JSON.stringify({ errorContent: '请重新登录' });
const ownHome = '{"ecode":0,"user":{"uId":80000000000000123,"uin":910123}}';
const paths = calls => calls.map(url => new URL(url).pathname.split('/').at(-1));

test('首次读农场时用模块目录中的加载地址，取得 UID 后改用自家字段', async () => {
  const { client, forms, session } = mockClient([ownHome, ownHome]);
  session.uId = '';
  await client.getFarmIndex();
  const first = forms[0];
  assert.equal(first.get('0'), 'http://appimg.qq.com/happyfarm/module/loading2_v_3.swf');
  assert.deepEqual(['uIdx', 'uinY', 'ownerId', 'uinX', 'flag'].map(key => first.get(key)), ['', '', null, null, null]);
  session.uId = '80000000000000123';
  await client.getFarmIndex();
  assert.deepEqual(['0', 'uIdx', 'uinY', 'ownerId', 'uinX', 'flag'].map(key => forms[1].get(key)),
    [null, session.uId, session.qq, '0', session.qq, '1']);
});

test('开启节拍时两域可以同时首发，农场和牧场分别从回包起等待一秒和五秒', async t => {
  const tick = cgiClock(t);
  let finishFarm;
  const farmReply = new Promise(resolve => { finishFarm = resolve; });
  const { client, calls, sentAt, forms } = mockClient([() => farmReply, '{"code":1}', '[]', '[]']);
  const firstAt = Date.now();
  client.setPacing(true);
  let farmReady = false;
  const farm = client.getFarmIndex().then(reply => { farmReady = reply.ok; });
  const bag = client.getUserSeed();
  const ranch = client.getPastureEnter();
  const ranchBag = client.getPasturePackage();
  await setImmediate();
  assert.deepEqual(paths(calls), ['cgi_farm_index', 'cgi_enter']);
  await tick(300);
  finishFarm('{"ecode":0}');
  await setImmediate();
  await tick(999);
  assert.equal(farmReady, false);
  assert.equal(calls.length, 2);
  await tick(1);
  await farm;
  assert.equal(farmReady, true);
  assert.equal(paths(calls).at(-1), 'cgi_farm_getuserseed');
  assert.equal(forms.at(-1).get('farmTime'), String(Math.floor((firstAt + 1300) / 1000)));
  await tick(1000);
  assert.equal((await bag).ok, true);
  await tick(2699);
  assert.equal(calls.length, 3);
  await tick(1);
  assert.equal((await ranch).ok, true);
  assert.equal(paths(calls).at(-1), 'cgi_get_package');
  await tick(5000);
  assert.equal((await ranchBag).ok, true);
  assert.deepEqual(sentAt.map(at => at - firstAt), [0, 0, 1300, 5000]);
});

test('已解析的牧场超时经过普通回包等待，无法解析时只走一秒重试等待', async t => {
  const tick = cgiClock(t);
  const { client, calls, sentAt } = mockClient(['{"errorType":"timeOut"}', '<html>暂不可读</html>', '{"code":1}']);
  const firstAt = Date.now();
  client.setPacing(true);
  const pending = client.getPastureEnter();
  await setImmediate();
  await tick(5000);
  assert.equal(calls.length, 1);
  await tick(999);
  assert.equal(calls.length, 1);
  await tick(1);
  assert.equal(calls.length, 2);
  await tick(1000);
  assert.equal(calls.length, 3);
  await tick(5000);
  assert.equal((await pending).attempts, 3);
  assert.deepEqual(sentAt.map(at => at - firstAt), [0, 6000, 7000]);
});

test('队列等待时停工或换授权会撤回尚未提交的请求', async t => {
  const tick = cgiClock(t);
  let revision = 1;
  let working = true;
  const { client, calls } = mockClient(['{"ecode":0}', '{"ecode":0}'], { ranchSessionRevision: () => revision });
  client.setPacing(true);
  const first = client.getFarmIndex();
  const queued = withAutomaticWork(() => working, () => client.getUserSeed());
  const stopped = assert.rejects(queued, AutomaticWorkSuspended);
  const old = client.getFishIndex('80000000000000123');
  await setImmediate();
  working = false;
  revision++;
  await tick(1000);
  assert.equal((await first).ok, false);
  await stopped;
  assert.equal((await old).ok, false);
  assert.deepEqual(paths(calls), ['cgi_farm_index']);
  const fresh = client.getFishIndex('80000000000000123');
  await setImmediate();
  assert.deepEqual(paths(calls), ['cgi_farm_index', 'cgi_fish_index']);
  await tick(1000);
  assert.equal((await fresh).ok, true);
});

test('农场第五次旧式提示时合并同账号校验，随后只重放查询', async () => {
  let finishCheck;
  const gate = new Promise(resolve => { finishCheck = resolve; });
  const { client, calls, forms, session } = mockClient([
    ...Array(5).fill(desktopLogin), () => gate, '{"ecoin":20}', '{"fish":[],"open":1}',
  ]);
  for (let i = 0; i < 4; i++) {
    const unsuccessful = await client.getWishIndex('80000000000000123');
    assert.equal(unsuccessful.ok, false);
    assert.equal(unsuccessful.authExpired, undefined);
  }
  const original = client.getWishIndex('80000000000000123');
  await setImmediate();
  assert.deepEqual(paths(calls), [...Array(5).fill('cgi_farm_wish_index'), 'cgi_farm_index']);
  assert.deepEqual(['uIdx', 'uinY', 'ownerId', 'uinX', 'flag'].map(key => forms[5].get(key)),
    [session.uId, session.qq, null, null, null]);
  const waiting = client.getFishIndex('80000000000000123');
  await setImmediate();
  assert.equal(calls.length, 6);
  finishCheck(ownHome);
  const replies = await Promise.all([original, waiting]);
  assert.equal(replies.every(reply => reply.ok), true);
  assert.equal(replies[0].attempts, 2);
  assert.deepEqual(paths(calls).slice(6).sort(), ['cgi_farm_wish_index', 'cgi_fish_index']);
});

test('发包队列在旧授权校验时释放发送位置，等待中的查询经验证后继续', async t => {
  const tick = cgiClock(t);
  const { client, calls } = mockClient([...Array(5).fill(desktopLogin), ownHome, '{"ecode":0}', '{"ecode":0}']);
  for (let i = 0; i < 4; i++) await client.getUserSeed();
  client.setPacing(true);
  const original = client.getUserSeed();
  const pending = client.getFishIndex('80000000000000123');
  await setImmediate();
  assert.equal(calls.length, 5);
  await tick();
  assert.equal(paths(calls).at(-1), 'cgi_farm_index');
  assert.equal(calls.length, 6);
  await tick();
  await tick();
  await tick();
  assert.equal((await Promise.all([original, pending])).every(reply => reply.ok), true);
  assert.deepEqual(paths(calls).slice(6).sort(), ['cgi_farm_getuserseed', 'cgi_fish_index']);
});

test('农场原文提示也计数，三十秒后的普通回包清除旧计数', async t => {
  const tick = cgiClock(t);
  const expired = [];
  const { client, calls } = mockClient([
    'NOT FOUND KEY NoLogin', 'Your browse does not support frame!', desktopLogin, desktopLogin,
    '{"ecode":0}', ...Array(5).fill(desktopLogin), '{"ecode":-10004}',
  ], { onDesktopAuthExpired: reason => expired.push(reason) });
  const write = () => client.callNCOnce('BuyFish', { fid: 2, num: 1 });
  for (let i = 0; i < 4; i++) assert.equal((await write()).ok, false);
  await tick(30_000);
  assert.equal((await client.getFarmIndex()).ok, true);
  for (let i = 0; i < 4; i++) assert.equal((await write()).authExpired, undefined);
  const refused = await write();
  assert.equal(refused.authExpired, true);
  assert.equal(expired.length, 1);
  assert.deepEqual(paths(calls), [...Array(4).fill('cgi_fish_buy'), 'cgi_farm_index',
    ...Array(5).fill('cgi_fish_buy'), 'cgi_farm_index']);
});

test('牧场低于五次时先补查，达到阈值后校验本场并间隔五百毫秒再查', async t => {
  const tick = cgiClock(t);
  const { client, calls } = mockClient([desktopLogin, desktopLogin, desktopLogin, '[]',
    ...Array(11).fill(desktopLogin), ownHome, '[]']);
  assert.equal((await client.getPastureFriendList()).ok, false);
  assert.deepEqual((await client.getPastureFriendList()).data, []);
  for (let i = 0; i < 5; i++) {
    assert.equal((await client.getPastureFriendList()).attempts, 2);
  }
  const pending = client.getPastureFriendList();
  await setImmediate();
  assert.deepEqual(paths(calls).slice(-2), ['cgi_farm_getFriendList', 'cgi_enter']);
  await tick(499);
  assert.equal(calls.length, 16);
  await tick(1);
  assert.deepEqual((await pending).data, []);
  assert.equal(paths(calls).at(-1), 'cgi_farm_getFriendList');
});

test('授权校验期间的账号切换会丢弃旧结果，校验到不同归属时只报告失效', async () => {
  let revision = 1;
  let finishCheck;
  const gate = new Promise(resolve => { finishCheck = resolve; });
  const expired = [];
  const { client, calls } = mockClient([
    ...Array(5).fill(desktopLogin), () => gate,
    ...Array(5).fill(desktopLogin), '{"ecode":0,"user":{"uId":"12345","uin":910123}}',
  ], { ranchSessionRevision: () => revision, onDesktopAuthExpired: reason => expired.push(reason) });
  for (let i = 0; i < 4; i++) await client.getUserSeed();
  const old = client.getUserSeed();
  await setImmediate();
  assert.equal(paths(calls).at(-1), 'cgi_farm_index');
  revision++;
  finishCheck('{"ecode":-10004}');
  assert.equal((await old).authExpired, undefined);
  assert.equal(expired.length, 0);
  for (let i = 0; i < 4; i++) assert.equal((await client.getUserSeed()).authExpired, undefined);
  assert.equal((await client.getUserSeed()).authExpired, true);
  assert.equal(expired.length, 1);
  assert.equal(calls.length, 12);
});

test('同账号校验暂时失败时等待下一次窗口，插件的旧式文案保持独立', async t => {
  const tick = cgiClock(t);
  const expired = [];
  const { client, calls } = mockClient([
    ...Array(5).fill(desktopLogin), '{"ecode":-7}', desktopLogin, desktopLogin, desktopLogin, ownHome, '{"ecode":0}',
  ], { onDesktopAuthExpired: reason => expired.push(reason) });
  for (let i = 0; i < 5; i++) assert.equal((await client.getUserSeed()).authExpired, undefined);
  assert.equal(calls.length, 6);
  assert.equal((await client.callShark('nc', 'cgi_farm_seed_sell')).authExpired, undefined);
  await tick(29_999);
  assert.equal((await client.getUserSeed()).authExpired, undefined);
  assert.equal(calls.length, 8);
  await tick(1);
  assert.equal((await client.getUserSeed()).ok, true);
  assert.equal(calls.length, 11);
  assert.deepEqual(expired, []);
});

test('四个间接派发的魔法池领奖动作经实际 CGI 客户端生成对应请求', async () => {
  const { client, calls, forms } = mockClient([
    { ecode: 0, mission_complete_times_list: [0, 2], mission_ex_times_list: [0, 1], score: 8, score_ex_flag: 1 },
    { ecode: 0 }, { ecode: 0 },
    { ecode: 0, history: [{ stamp: 123, limit: 0, isVictory: 1 }] }, { ecode: 0 },
    { ecode: 0, drawday: 0 }, { ecode: 0 },
  ].map(reply => JSON.stringify(reply)));
  const ctx = { cgi: client, active: () => true, onReward() {} };
  assert.equal((await claimDesktopMagicMissions(ctx)).claimed, true);
  assert.equal((await claimDesktopMagicHistory(ctx, () => 1000)).claimed, true);
  assert.equal((await claimDesktopMagicVip(ctx)).claimed, true);
  assert.deepEqual(calls.map((raw, i) => {
    const url = new URL(raw);
    return [url.pathname, url.searchParams.get('act'), forms[i].get('id'), forms[i].get('key'), forms[i].get('ty')];
  }), [
    ['/cgi-bin/query', '2245001', null, null, null],
    ['/cgi-bin/exchange', '2245002', '12', null, null],
    ['/cgi-bin/exchange', '2245003', '2', null, null],
    ['/cgi-bin/magicquery', '2010045', null, null, null],
    ['/cgi-bin/magicexchange', '2010010', null, '123', '2'],
    ['/cgi-bin/query', '2302001', null, null, null],
    ['/cgi-bin/exchange', '2302002', null, null, null],
  ]);
});

test('保留编号但端点未确认的种子红包动作不会发送节气订单请求', async () => {
  const { client, calls } = mockClient(['{"ecode":0,"tasks":[]}']);
  const read = await client.callNC('NCGetBound');
  const send = await client.callNCOnce('NCSendBound', { ids: '12' });
  const open = await client.callNC('NCOpenBound', { ids: '12' });
  for (const reply of [read, send, open]) {
    assert.equal(reply.ok, false);
    assert.match(reply.message, /原版端点未确认/);
  }
  assert.deepEqual(calls, []);
  assert.equal((await client.callNC('NCHBOrderHome', { type: 1 })).ok, true);
  const url = new URL(calls[0]);
  assert.equal(url.pathname, '/cgi-bin/cgi_farm_seedhb');
  assert.equal(url.searchParams.get('act'), '1');
});

test('点券种子动作缺少地址，种子价格仍通过动作 22 读取', async () => {
  const { client, calls } = mockClient(['[]']);
  assert.match((await client.callNC('GetDQSeed')).message, /原版端点未确认/);
  assert.deepEqual(calls, []);
  await client.getBagSeedPrices();
  assert.deepEqual(calls.map(url => new URL(url).pathname), ['/cgi-bin/cgi_farm_seed_list']);
});

test('仅已取证的 MyFish 动作通过鱼池首页端点', async () => {
  const { client, calls } = mockClient(['{"ecode":0,"open":1}']);
  assert.match((await client.callNC('GetFishList')).message, /原版端点未确认/);
  assert.deepEqual(calls, []);
  assert.equal((await client.getFishIndex('12345')).ok, true);
  assert.equal(new URL(calls[0]).pathname, '/cgi-bin/cgi_fish_index');
});

test('只有已确认的动作可发送精灵、购料、签到、会员礼和鲨鱼海域请求', async () => {
  const { client, calls, forms } = mockClient(Array(8).fill('{"ecode":0}'));
  const unconfirmed = [
    ...await Promise.all(['NCQTUnlockArea', 'NCGetGift', 'NCBooksGift'].map(action => client.callNCOnce(action, {}))),
    ...await Promise.all(['MCGetSpritePKHome', 'MCSpritePKRank', 'MCDoSpritePKHome', 'BirdBuy', 'MCCheckGifts',
      'MCListen', 'MCBlogToday', 'MCGetGift'].map(action => client.callMCOnce(action, {}))),
  ];
  for (const reply of unconfirmed) {
    assert.equal(reply.ok, false);
    assert.match(reply.message, /原版端点未确认/);
  }
  for (const reply of [await client.callNC('NCRecvNewGifts'), await client.callMC('MCRecvNewGifts'),
    await client.callMCOnce('MCSendGifts', {})]) {
    assert.equal(reply.ok, false);
    assert.match(reply.message, /原版动作已停用/);
  }
  assert.deepEqual(calls, []);

  for (const [action, params, path, act] of [
    ['MCGetSprite', { step: 0 }, 'cgi_pasture_sprite_garden', 'index'],
    ['MCSpriteRank', {}, 'cgi_pasture_sprite_garden', 'rank'],
    ['MCSpritePK', { type: 1, team: '1,2,3', stage: 2 }, 'cgi_pasture_sprite', 'newpk'],
    ['BirdBuyPiece', { num: 3 }, 'cgi_bird_index', 'buypiece'],
    ['MCBeforeSign', { v: 1 }, 'cgi_pasture_login_click', null],
    ['MCSign', { flag: 2, pid: 0, yellow: 1, v: 1 }, 'cgi_pasture_signin_new', null],
    ['MCVIP', { uIdx: '80000000000000123' }, 'cgi_accept_gift', null],
  ]) {
    const result = await client.callMCOnce(action, params);
    assert.equal(result.ok, true);
    const url = new URL(calls.at(-1));
    assert.equal(url.pathname, `/cgi-bin/${path}`);
    assert.equal(url.searchParams.get('act'), act);
    for (const [key, value] of Object.entries(params)) assert.equal(forms.at(-1).get(key), String(value));
  }
  assert.equal((await client.callShark('nc', 'exchange', { act: 2110013 })).ok, true);
  const area = new URL(calls.at(-1));
  assert.equal(area.pathname, '/cgi-bin/exchange');
  assert.equal(area.searchParams.get('act'), null);
  assert.equal(forms.at(-1).get('act'), '2110013');
  assert.equal(calls.length, 8);
});

const farmWarnings = [
  '操作频繁,请在1分钟后重试',
  '操作频繁，请稍后再试',
  '过于频繁,歇一会再来',
  '操作频繁，请歇会再试',
  '系统繁忙，请稍候重试',
];
const ranchWarnings = ['访问过于频繁', '系统繁忙，请稍候重试'];

for (const [domain, warnings] of [['农场', farmWarnings], ['牧场', ranchWarnings]]) {
  for (const warning of warnings) {
    test(`${domain}频率提醒进入冷却（${warning}）`, async () => {
      // JSON 中的 Unicode 转义使原文仅在解析响应后可见。
      const response = JSON.stringify({ ecode: -1, direction: warning }).replace(
        /[^\x00-\x7f]/g, (char) => `\\u${char.charCodeAt(0).toString(16).padStart(4, '0')}`,
      );
      const { client, calls, cooldowns } = mockClient([response, response, response]);
      const request = () => domain === '农场'
        ? client.callNC('GetMyFarm')
        : client.callMC('GetMyPasture');

      assert.equal((await request()).freqCooldownUntil, undefined);
      assert.equal((await request()).freqCooldownUntil, undefined);
      const thirdReply = await request();
      assert.ok(thirdReply.freqCooldownUntil > Date.now());
      assert.deepEqual(cooldowns, [thirdReply.freqCooldownUntil]);
      assert.equal((await request()).freqCooldownUntil, thirdReply.freqCooldownUntil);
      assert.equal(calls.length, 3);
    });
  }
}

test('普通繁忙消息中断连续警告计数', async () => {
  const warning = JSON.stringify({ ecode: -1, msg: '操作频率过快' });
  const maintenance = JSON.stringify({ ecode: -1, msg: '系统繁忙，正在维护' });
  const { client, calls, cooldowns } = mockClient([
    warning, warning, maintenance, warning, warning, warning,
  ]);

  for (let i = 0; i < 5; i++) {
    assert.equal((await client.callNC('GetMyFarm')).freqCooldownUntil, undefined);
  }
  assert.ok((await client.callNC('GetMyFarm')).freqCooldownUntil > Date.now());
  assert.equal(cooldowns.length, 1);
  assert.equal(calls.length, 6);
});

test('OAuth 会话遇单次 ecode=-10004 先二次校验，主授权有效时忽略误报并缓存 15 秒', async t => {
  const tick = cgiClock(t);
  const warnings = [];
  const verifyCalls = [];
  const { client, session } = mockClient(
    ['{"ecode":-10004,"errorContent":"请重新登录"}', '{"ecode":-10004,"errorContent":"请重新登录"}'],
    { onAuthWarning: detail => warnings.push(detail) },
  );
  session.auth = { appid: '101880988', openid: 'oid', token: 'tok' };
  session.verify = async (_active, mutate) => {
    verifyCalls.push(mutate);
    return { ok: true, expired: false };
  };

  const first = client.callNCOnce('BuyFish', { fid: 2, num: 1 });
  await setImmediate();
  await tick(600);
  const r1 = await first;
  assert.equal(r1.ok, false);
  assert.equal(r1.authExpired, undefined);
  assert.deepEqual(verifyCalls, [false]);
  assert.equal(warnings.length, 1);
  assert.match(warnings[0], /BuyFish.*主授权仍有效/);

  // 15 秒内再次遇到 -10004 直接命中有效缓存，不重复调用 verify
  const r2 = await client.callNCOnce('BuyFish', { fid: 2, num: 1 });
  assert.equal(r2.ok, false);
  assert.equal(r2.authExpired, undefined);
  assert.equal(verifyCalls.length, 1);
});

test('OAuth 会话遇 ecode=-10004 且二次校验确认过期时标记 authExpired，网络波动不误判', async t => {
  const tick = cgiClock(t);
  const warnings = [];
  const verifyResults = [
    { ok: false, expired: false, error: 'network timeout' },
    { ok: false, expired: true, error: '账号授权已过期 (ecode=-10004)' },
  ];
  const { client, session } = mockClient(
    ['{"ecode":-10004}', '{"ecode":-10004}'],
    { onAuthWarning: detail => warnings.push(detail) },
  );
  session.auth = { appid: '101880988', openid: 'oid', token: 'tok' };
  session.verify = async () => verifyResults.shift();

  const p1 = client.callNCOnce('BuyFish', { fid: 2, num: 1 });
  await setImmediate();
  await tick(600);
  const r1 = await p1;
  assert.equal(r1.authExpired, undefined);

  const p2 = client.callNCOnce('BuyFish', { fid: 2, num: 1 });
  await setImmediate();
  await tick(600);
  const r2 = await p2;
  assert.equal(r2.authExpired, true);
  assert.match(warnings.at(-1) ?? '', /主授权二次校验确认已失效/);
});
