import assert from 'node:assert/strict';
import { once } from 'node:events';
import { createConnection, createServer } from 'node:net';
import { setTimeout as delay } from 'node:timers/promises';
import test from 'node:test';
import { deflateSync, inflateSync } from 'node:zlib';
import { FarmFriendChat, farmFriendChatAnnouncement } from '../src/workers/modules/farmFriendChat.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const qq = '9007199254740997';
const profile = { qq, nick: '农场好友😀', farmLevel: 41, ranchLevel: 9, money: 1000 };

test('互加资料分别省略零值并保留非零有符号数', () => {
  for (const [field, key] of [['farmLevel', 'nLv'], ['ranchLevel', 'mLv'], ['money', 'fM']]) {
    for (const value of [undefined, 0, -1, 1]) {
      const packet = farmFriendChatAnnouncement({ ...profile, [field]: value });
      const decoded = JSON.parse(inflateSync(packet));
      assert.equal(Object.hasOwn(decoded, key), value === -1 || value === 1);
      if (value) assert.equal(decoded[key], value);
    }
  }
});

async function until(predicate) {
  for (let i = 0; i < 50; i++) {
    if (predicate()) return;
    await delay(10);
  }
  assert.fail('等待互加好友平台测试回包超时');
}

test('生产默认禁连并拒绝非回环端点，仅允许显式回环端点本地调试', () => {
  let dialed = 0;
  const offline = new FarmFriendChat(() => profile, () => true, () => {
    dialed++;
    throw new Error('should not dial');
  });
  offline.act('open');
  assert.equal(dialed, 0);
  assert.equal(offline.snapshot().connection, 'offline');
  assert.match(offline.snapshot().notice, /禁连|离线/);
  assert.match(offline.act('send'), /禁连|离线/);
  offline.reset();

  const rejected = new FarmFriendChat(() => profile, () => true, () => {
    dialed++;
    throw new Error('should not dial remote');
  }, { host: 'example.invalid', port: 8888 });
  rejected.act('open');
  assert.equal(dialed, 0);
  assert.equal(rejected.snapshot().connection, 'offline');
  assert.match(rejected.act('send'), /禁连|离线/);
  rejected.reset();
});

test('互加好友本地 TCP 接收分片压缩包、无分隔 JSON、公告与长 QQ，发送有五秒间隔', async (t) => {
  const server = createServer();
  server.listen(0, '127.0.0.1');
  await once(server, 'listening');
  const { port } = server.address();
  let peer;
  let autoAccept = true;
  let clock = 1_800_000_000_000;
  t.mock.method(Date, 'now', () => clock);
  const chat = new FarmFriendChat(() => profile, () => autoAccept, ({ host, port: originalPort }) => {
    assert.equal(host, '127.0.0.1');
    assert.equal(originalPort, port);
    return createConnection({ host, port: originalPort });
  }, { host: '127.0.0.1', port });
  try {
    const connected = once(server, 'connection');
    chat.act('open');
    [peer] = await connected;
    await until(() => chat.snapshot().connection === 'online');
    assert.equal(chat.snapshot().automatic, true);

    const notice = deflateSync(Buffer.concat([Buffer.from('{"c":0,"nt":"'), Buffer.from([0xb9, 0xab, 0xb8, 0xe6]), Buffer.from('"}')]));
    const message = deflateSync('{"c":1,"q":9007199254740999,"n":"另一个农场","nLv":16}{"c":1,"q":"900002","n":"一位菜友","mLv":10}');
    peer.write(notice.subarray(0, 3));
    await delay(12);
    peer.write(Buffer.concat([notice.subarray(3), message]));
    await until(() => chat.snapshot().rows.length === 2);
    assert.equal(chat.snapshot().notice, '公告');
    assert.deepEqual(chat.snapshot().rows.map((row) => [row.qq, row.nick, row.farmLevel, row.ranchLevel]), [
      ['9007199254740999', '另一个农场', 16, undefined], ['900002', '一位菜友', undefined, 10],
    ]);

    peer.write(deflateSync('{"c":1,"q":"900002","n":""}{"c":1,"q":"900002"}{"c":1,"q":"900002","n":" 甲 "}'));
    await until(() => chat.snapshot().rows.length === 5);
    assert.deepEqual(chat.snapshot().rows.slice(2).map(({ qq, nick }) => [qq, nick]), [
      ['900002', ''], ['900002', ''], ['900002', ' 甲 '],
    ]);

    const outgoing = once(peer, 'data');
    peer.write(deflateSync('{"c":1,"q":"301","nLv":"007","mLv":"00","fM":9223372036854775807}'));
    await until(() => chat.snapshot().rows.length === 6);
    const large = chat.snapshot().rows.at(-1);
    assert.deepEqual([large.farmLevel, large.ranchLevel, large.money], ['007', '00', '9223372036854775807']);
    assert.equal(chat.act('send'), undefined);
    const [payload] = await outgoing;
    const raw = inflateSync(payload).toString();
    assert.match(raw, /"q":9007199254740997\}/);
    const sent = JSON.parse(raw);
    assert.deepEqual([sent.c, sent.n, sent.nLv, sent.mLv, sent.fM], [1, profile.nick, 41, 9, 1000]);
    clock += 4999;
    assert.match(chat.act('send'), /5 秒/);
    clock++;
    const second = once(peer, 'data');
    assert.equal(chat.act('send'), undefined);
    assert.deepEqual((await second)[0], payload);

    autoAccept = false;
    assert.match(chat.act('automatic', true), /自动通过/);
    assert.equal(chat.snapshot().automatic, false);
    chat.act('clear');
    assert.deepEqual(chat.snapshot().rows, []);
    chat.act('receive', false);
    assert.equal(chat.snapshot().connection, 'offline');
    assert.equal(chat.snapshot().receiving, false);
  } finally {
    chat.reset();
    peer?.destroy();
    await new Promise((resolve) => server.close(resolve));
  }
});

test('互加列表只在定时检查时清空达到一千条的资料', async (t) => {
  t.mock.timers.enable({ apis: ['setInterval'] });
  const server = createServer();
  server.listen(0, '127.0.0.1');
  await once(server, 'listening');
  const { port } = server.address();
  const chat = new FarmFriendChat(() => profile, () => false, createConnection, { host: '127.0.0.1', port });
  let peer;
  try {
    assert.equal(chat.snapshot().notice.split('\n').length, 3);
    const connected = once(server, 'connection');
    chat.act('open');
    [peer] = await connected;
    const batch = (count) => deflateSync('{"c":1,"q":301,"n":"后续"}'.repeat(count));
    peer.write(deflateSync('{"c":1,"q":302,"n":"首条"}'));
    peer.write(batch(998));
    await until(() => chat.snapshot().rows.length === 999);
    t.mock.timers.tick(300_000);
    assert.equal(chat.snapshot().rows.length, 999);
    peer.write(batch(2));
    await until(() => chat.snapshot().rows.length === 1001);
    assert.equal(chat.snapshot().rows[0].nick, '首条');
    t.mock.timers.tick(300_000);
    assert.equal(chat.snapshot().rows.length, 0);
    peer.write(batch(1000));
    await until(() => chat.snapshot().rows.length === 1000);
    t.mock.timers.tick(300_000);
    assert.equal(chat.snapshot().rows.length, 0);
  } finally {
    chat.reset();
    peer?.destroy();
    await new Promise(resolve => server.close(resolve));
  }
});

test('手动发送锁住按钮时，到期的自动发送仍直接执行并更新按钮冷却', async (t) => {
  t.mock.timers.enable({ apis: ['setInterval', 'Date'], now: 1_800_000_000_000 });
  const server = createServer();
  server.listen(0, '127.0.0.1');
  await once(server, 'listening');
  const { port } = server.address();
  const chat = new FarmFriendChat(() => profile, () => true, createConnection, { host: '127.0.0.1', port });
  let peer;
  try {
    const connected = once(server, 'connection');
    chat.act('open');
    [peer] = await connected;
    await until(() => chat.snapshot().connection === 'online');
    t.mock.timers.tick(299_000);
    const manual = once(peer, 'data');
    assert.equal(chat.act('send'), undefined);
    const [packet] = await manual;
    const automatic = once(peer, 'data');
    t.mock.timers.tick(1000);
    assert.equal(chat.snapshot().nextSendAt, Date.now() + 5000);
    assert.deepEqual((await automatic)[0], packet);
    t.mock.timers.tick(4999);
    assert.match(chat.act('send'), /5 秒/);
    t.mock.timers.tick(1);
    assert.equal(chat.act('send'), undefined);
  } finally {
    chat.reset();
    peer?.destroy();
    await new Promise(resolve => server.close(resolve));
  }
});

test('互加窗口重开复用原定时器，只重置隐藏发送的周期计数', async (t) => {
  t.mock.timers.enable({ apis: ['setInterval', 'Date'], now: 1_800_000_000_000 });
  const server = createServer();
  server.listen(0, '127.0.0.1');
  await once(server, 'listening');
  const { port } = server.address();
  const chat = new FarmFriendChat(() => profile, () => true, createConnection, { host: '127.0.0.1', port });
  let peer;
  try {
    const connected = once(server, 'connection');
    chat.act('open');
    [peer] = await connected;
    await until(() => chat.snapshot().connection === 'online');
    t.mock.timers.tick(300_000);
    assert.equal(chat.snapshot().nextSendAt, Date.now() + 5000);
    chat.act('hide');
    t.mock.timers.tick(299_000);
    chat.act('open');
    chat.act('hide');
    const previous = chat.snapshot().nextSendAt;
    t.mock.timers.tick(1000);
    assert.equal(chat.snapshot().nextSendAt, previous);
    t.mock.timers.tick(299_999);
    assert.equal(chat.snapshot().nextSendAt, previous);
    t.mock.timers.tick(1);
    assert.equal(chat.snapshot().nextSendAt, Date.now() + 5000);
    chat.act('receive', false);
    chat.act('hide');
    chat.act('open');
    assert.equal(chat.snapshot().receiving, false);
    assert.equal(chat.snapshot().connection, 'offline');
  } finally {
    chat.reset();
    peer?.destroy();
    await new Promise(resolve => server.close(resolve));
  }
});

test('互加平台打开时每五分钟发送，隐藏后每两个周期发送一次', async (t) => {
  const server = createServer();
  server.listen(0, '127.0.0.1');
  await once(server, 'listening');
  const { port } = server.address();
  let peer;
  let sends = 0;
  t.mock.timers.enable({ apis: ['setInterval', 'Date'], now: 1_800_000_000_000 });
  const chat = new FarmFriendChat(() => profile, () => true, createConnection, { host: '127.0.0.1', port });
  try {
    const connected = once(server, 'connection');
    chat.act('open');
    [peer] = await connected;
    peer.on('data', () => sends++);
    await until(() => chat.snapshot().connection === 'online');
    t.mock.timers.tick(299_999);
    assert.equal(sends, 0);
    t.mock.timers.tick(1);
    await until(() => sends === 1);
    chat.act('hide');
    t.mock.timers.tick(300_000);
    await until(() => sends === 2);
    t.mock.timers.tick(300_000);
    await delay(10);
    assert.equal(sends, 2);
    t.mock.timers.tick(300_000);
    await until(() => sends === 3);
    chat.act('automatic', false);
    t.mock.timers.tick(600_000);
    await delay(10);
    assert.equal(sends, 3);
  } finally {
    chat.reset();
    peer?.destroy();
    await new Promise((resolve) => server.close(resolve));
  }
});

test('互加好友邀请只用精确 QQ 请求一次并检查农场好友容量', async () => {
  const calls = [];
  const logs = [];
  let data = { ecode: '0' };
  const reply = (data) => ({ ok: true, data, message: 'ok' });
  const roster = Array.from({ length: 1499 }, (_, i) => ({ uid: String(i + 1), qq: String(i + 10000) }));
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { loggedIn: true, qq: '900000', uId: '80000000000000001' },
    farmEngine: { currentFarmFriends(actor) { assert.equal(actor, '80000000000000001'); return roster; } },
    userAction() {}, log(channel, message) { logs.push([channel, message]); },
    cgi: {
      async callNCOnce(...args) { calls.push(args); return reply(data); },
    },
  });
  assert.equal((await worker.executePopupAction('加好友', 'farm', { targetId: qq })).ok, true);
  assert.deepEqual(calls, [['NCAddFri', { fuin: qq }]]);
  assert.deepEqual(logs, [['farm', '发送添加好友请求：QQ:' + qq]]);
  for (const ecode of ['00', '-0', 2, undefined]) {
    data = { ecode };
    const refused = await worker.executePopupAction('加好友', 'farm', { targetId: qq });
    assert.equal(refused.ok, false);
    assert.equal(logs.length, 1);
  }
  data = { ecode: 0, code: 0 };
  assert.equal((await worker.executePopupAction('加好友', 'farm', { targetId: qq })).ok, true);
  roster.push({ uid: '1500', qq: '11499' });
  const result = await worker.executePopupAction('加好友', 'farm', { targetId: '900003' });
  assert.equal(result.ok, false);
  assert.match(result.message, /1500/);
  assert.equal((await worker.executePopupAction('加好友', 'farm', { targetId: '900000' })).ok, false);
  assert.equal(calls.length, 6);
  assert.deepEqual(logs.at(-1), ['farm', '好友达到腾讯规定最大数量1500个，无法再添加好友']);
});
