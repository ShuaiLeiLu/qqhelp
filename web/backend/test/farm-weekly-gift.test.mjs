import assert from 'node:assert/strict';
import test from 'node:test';
import { mkdtempSync, writeFileSync, utimesSync, rmSync } from 'node:fs';
import { join } from 'node:path';
import { tmpdir } from 'node:os';
import { DesktopPublicSite, restorePublicSite, savedPublicHost } from '../src/workers/modules/desktopPublicHosts.ts';
import { openDb } from '../src/db.ts';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { buildFarmSign } from '../src/qq/session.ts';
import { FarmWeeklyGiftKeys, runFarmWeeklyGift } from '../src/workers/modules/farmWeeklyGift.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const qq = '910003';
const uid = '80000000000000001';
const now = 1925409600;
const gbKey = Buffer.from('2009b2e2cad4bfdac1ee0d0a', 'hex');
const publicHosts = ['ad.qqfarmer.com.cn', 'bakad.qqfarmer.com.cn', 'ad.qqssq.com', 'bakad.qqssq.com'];

test('读取原版站点缓存，先试已存备站，再试同组主站', async t => {
  const dir = mkdtempSync(join(tmpdir(), 'qqhelper-public-host-'));
  t.after(() => rmSync(dir, { recursive: true, force: true }));
  const path = join(dir, 'user.dat.cnt');
  assert.equal(savedPublicHost(dir), undefined);
  for (const host of publicHosts) {
    writeFileSync(path, '[other]\ns=ignored\n[svrls]\ns=' + Buffer.from(host).toString('base64'));
    assert.equal(savedPublicHost(dir), host);
  }
  const site = new DesktopPublicSite(savedPublicHost(dir));
  const encoded = Buffer.from(publicHosts[3]).toString('base64');
  for (const [encoding, quote] of [['utf16le', '"'], ['utf8', "'"]]) {
    const bom = encoding === 'utf16le' ? '\ufeff' : '';
    writeFileSync(path, Buffer.from(bom + '[SvRls]\r\nS = ' + quote + encoded + quote + '\r\n', encoding));
    assert.equal(savedPublicHost(dir), publicHosts[3]);
  }
  writeFileSync(path, '[svrls]\ns=' + encoded + ' ;note');
  assert.equal(savedPublicHost(dir), undefined);
  const visits = [];
  const keys = new FarmWeeklyGiftKeys(async url => {
    visits.push(new URL(url).hostname);
    return { status: visits.length === 1 ? 503 : 200, body: gbKey };
  }, site);
  assert.equal(site.current, publicHosts[3]);
  assert.equal(await keys.read(), '测试口令');
  assert.deepEqual(visits, [publicHosts[3], publicHosts[2]]);
  assert.equal(site.current, publicHosts[2]);
  writeFileSync(path, '[svrls]\ns=' + Buffer.from('unknown.example').toString('base64'));
  assert.equal(savedPublicHost(dir), undefined);
});

test('网页重启后恢复上次成功站点，同组切换持久化，失败读取保留原记录', async t => {
  const root = mkdtempSync(join(tmpdir(), 'qqhelper-site-restart-'));
  t.after(() => rmSync(root, { recursive: true, force: true }));
  const file = join(root, 'user.dat.cnt');
  writeFileSync(file, '[svrls]\ns=' + Buffer.from(publicHosts[1]).toString('base64'));
  let db = openDb(root);
  try {
    const first = restorePublicSite(root);
    assert.equal(first.current, publicHosts[1]);
    await first.read(async host => host === publicHosts[0] ? '有效' : undefined);
    db.close();
    db = openDb(root);
    const restarted = restorePublicSite(root);
    assert.equal(restarted.current, publicHosts[0]);
    assert.equal(await restarted.read(async () => undefined), undefined);
    assert.equal(restorePublicSite(root).current, publicHosts[0]);
    assert.equal(savedPublicHost(root), publicHosts[1]);
  } finally { db.close(); }
});

test('选站缓存只在同一本地日期恢复，跨年午夜忽略过期文件和数据库记录', async t => {
  const root = mkdtempSync(join(tmpdir(), 'qqhelper-site-date-'));
  t.after(() => rmSync(root, { recursive: true, force: true }));
  const file = join(root, 'user.dat.cnt');
  const before = new Date(2025, 11, 31, 23, 59, 59);
  const after = new Date(2026, 0, 1);
  writeFileSync(file, '[svrls]\ns=' + Buffer.from(publicHosts[3]).toString('base64'));
  utimesSync(file, before, before);
  const db = openDb(root);
  try {
    const site = restorePublicSite(root, () => before);
    assert.equal(site.current, publicHosts[3]);
    await site.read(async () => 'ok');
    assert.equal(restorePublicSite(root, () => after).current, publicHosts[0]);
    assert.equal(savedPublicHost(root, before), publicHosts[3]);
    utimesSync(file, after, after);
    assert.equal(savedPublicHost(root, before), undefined);
    assert.equal(restorePublicSite(root, () => after).current, publicHosts[3]);
  } finally { db.close(); }
});

test('口令下载在原版镜像之间切换，按原版去掉 GB18030 文本首尾空白', async () => {
  const requests = [];
  const responses = [{ status: 503, body: Buffer.from('offline') }, { status: 200, body: Buffer.from('<html>error</html>') },
    { status: 200, body: Buffer.from('\r\n') }, { status: 200, body: gbKey }, { status: 200, body: Buffer.from(' 新测试口令\n') }];
  const keys = new FarmWeeklyGiftKeys(async (url, options) => {
    requests.push([new URL(url), options]);
    return responses.shift();
  });

  assert.deepEqual(await Promise.all([keys.read(), keys.read()]), ['测试口令', '测试口令']);
  assert.deepEqual(requests.map(([url]) => url.hostname), publicHosts);
  for (const [url, options] of requests) {
    assert.equal(url.protocol, 'http:');
    assert.equal(url.pathname, '/xml/weekkey.txt');
    assert.equal(url.search, '');
    assert.deepEqual(options.allowedHosts, [url.hostname]);
    assert.equal(options.followRedirects, false);
    assert.equal(options.headers, undefined);
    assert.equal(options.body, undefined);
  }
  assert.equal(await keys.read(), '新测试口令');
  assert.equal(requests.at(-1)[0].hostname, 'bakad.qqssq.com');
});

test('选站后遇 503 本轮不切站，不复用旧口令，下轮从原站读取', async () => {
  const visits = [];
  const responses = [503, 200, 503, 200];
  const keys = new FarmWeeklyGiftKeys(async url => {
    visits.push(new URL(url).hostname);
    return { status: responses.shift(), body: Buffer.from(String(visits.length)) };
  });
  assert.equal(await keys.read(), '2');
  assert.equal(await keys.read(), '');
  assert.equal(await keys.read(), '4');
  assert.deepEqual(visits, [publicHosts[0], publicHosts[1], publicHosts[1], publicHosts[1]]);
});

test('站点不可读、重定向或只返回错误内容时保留其他登录活动的机会', async () => {
  const responses = [{ status: 302, body: gbKey }, { status: 200, body: Buffer.from(' \t') }, new Error('server unavailable'),
    { status: 200, body: Buffer.from('<!doctype html>') }];
  const keys = new FarmWeeklyGiftKeys(async () => {
    const next = responses.shift();
    if (next instanceof Error) throw next;
    return next;
  });
  const cgi = { async callNCOnce() { assert.fail('缺少有效口令时不能提交'); } };
  const ctx = { cgi, qq, active: () => true, check: () => true, note() {}, readKey: () => keys.read() };
  assert.equal(await runFarmWeeklyGift(ctx), true);
  assert.equal(responses.length, 0);
});

function cgiFixture() {
  const sent = [];
  const state = { reply: { ecode: '0', itemTip: '测试种子×1' } };
  const session = {
    qq, uId: uid, loggedIn: true, now: () => now * 1000, farmNow: () => now * 1000,
    authMode: () => 'oauth', gtk: () => '1234', syncServerUnixSec() {},
    markExpired() { this.loggedIn = false; this.authExpired = true; },
    async fetch(address, init) {
      const url = new URL(address);
      sent.push({ url, body: init.body, form: Object.fromEntries(new URLSearchParams(init.body)) });
      if (!url.pathname.endsWith('/cgi_multipkg')) return Response.json({ ecode: -1 });
      if (state.reply instanceof Error) throw state.reply;
      return Response.json(state.reply);
    },
  };
  const cgi = new CgiClient(session, '');
  cgi.setPacing(false);
  return { cgi, sent, session, state };
}

test('兑换只提交原版编码的口令和签名，明确成功才记奖励，结果未确认不重放', async () => {
  const { cgi, sent, state } = cgiFixture();
  const notes = [];
  const key = '测试口令';
  const ctx = { cgi, qq, active: () => true, check: (reply) => !reply.authExpired,
    note: (...args) => notes.push(args), readKey: async () => key };
  assert.equal(await runFarmWeeklyGift(ctx), true);
  assert.equal(sent.length, 1);
  const [{ url, body, form }] = sent;
  assert.equal(url.hostname, 'nc.qzone.qq.com');
  assert.equal(url.searchParams.get('act'), 'ex');
  assert.equal(url.searchParams.get('g_tk'), '1234');
  assert.deepEqual(form, { ...buildFarmSign(now), appid: '353', uIdx: '0', uinY: qq, key });
  assert.ok(body.includes(`key=${encodeURIComponent(key)}`));
  assert.deepEqual(notes, [['领取每周口令:[测试口令] 奖励：测试种子×1']]);

  state.reply = { ecode: '00', itemTip: '未确认' };
  assert.equal(await runFarmWeeklyGift(ctx), true);
  state.reply = new Error('回包丢失');
  assert.equal(await runFarmWeeklyGift(ctx), true);
  assert.equal(sent.length, 3);
  state.reply = { ecode: -10004 };
  assert.equal(await runFarmWeeklyGift(ctx), false);
  assert.equal(sent.length, 4);
  assert.equal(notes.length, 1);
});

test('已选站点仅裁首尾空白，空文件仍派发一次兑换并省略 key', async () => {
  const bodies = ['选站', ' \t甲<乙>\n丙\r', '\r\n '];
  const hosts = [];
  const keys = new FarmWeeklyGiftKeys(async url => {
    hosts.push(new URL(url).hostname);
    return { status: 200, body: Buffer.from(bodies.shift()) };
  });
  assert.equal(await keys.read(), '选站');
  const { cgi, sent } = cgiFixture();
  const ctx = { cgi, qq, active: () => true, check: () => true, readKey: () => keys.read(), note() {} };
  await runFarmWeeklyGift(ctx);
  await runFarmWeeklyGift(ctx);
  assert.equal(sent.length, 2);
  assert.equal(sent[0].form.key, '甲<乙>\n丙');
  assert.equal(Object.hasOwn(sent[1].form, 'key'), false);
  assert.deepEqual(hosts, Array(3).fill(publicHosts[0]));
});

test('已选站点的 503 正文不作口令，等待后只兑换一次且不带旧 key', async t => {
  const delays = [];
  t.mock.method(globalThis, 'setTimeout', (callback, ms) => { delays.push(ms); return setImmediate(callback); });
  const visits = [];
  const keys = new FarmWeeklyGiftKeys(async url => {
    visits.push(new URL(url).hostname);
    return visits.length === 1 ? { status: 200, body: gbKey } : { status: 503, body: Buffer.from('error page') };
  });
  assert.equal(await keys.read(), '测试口令');
  const { cgi, sent, state } = cgiFixture();
  state.reply = { ecode: -1 };
  await runFarmWeeklyGift({ cgi, qq, active: () => true, check: () => true,
    readKey: () => keys.read(), note: () => assert.fail('拒绝不能记录奖励') });
  assert.deepEqual(visits, [publicHosts[0], publicHosts[0]]);
  assert.deepEqual(delays.filter(ms => ms === 500), [500]);
  assert.equal(sent.length, 1);
  assert.equal(Object.hasOwn(sent[0].form, 'key'), false);
});

test('已选镜像跟随 301、302、500 的 HTTPS 位置，登录完成地址不作口令来源', async () => {
  const next = `https://${publicHosts[1]}/weekkey.txt`;
  for (const status of [301, 302, 500]) {
    const visits = [];
    const keys = new FarmWeeklyGiftKeys(async (url, options) => {
      visits.push(url);
      if (visits.length === 1) return { status: 200, body: gbKey };
      if (visits.length === 2) return { status, headers: new Headers({ Location: next }) };
      if (visits.length === 3) {
        assert.deepEqual(options.allowedHosts, [publicHosts[1]]);
        return { status: 200, body: Buffer.from(' 本周新口令 ') };
      }
      return { status, headers: new Headers({ Location: next + '/loginsucc.html?para=izone' }) };
    });
    assert.equal(await keys.read(), '测试口令');
    assert.equal(await keys.read(), '本周新口令');
    assert.equal(await keys.read(), '');
    const original = `http://${publicHosts[0]}/xml/weekkey.txt`;
    assert.deepEqual(visits, [original, original, next, original]);
  }
});

test('成功回包缺少奖励说明时仍保留原版奖励前缀', async () => {
  const { cgi, state } = cgiFixture();
  state.reply = { ecode: 0 };
  const notes = [];
  await runFarmWeeklyGift({ cgi, qq, active: () => true, check: () => true,
    readKey: async () => '本周口令', note: (...args) => notes.push(args) });
  assert.deepEqual(notes, [['领取每周口令:[本周口令] 奖励：']]);
});

test('口令兑换按文本零确认，奖励说明的数值与前导零按原版显示', async () => {
  const { cgi, state } = cgiFixture();
  const notes = [];
  for (const [ecode, itemTip] of [[0.5, JSON.rawJSON('9007199254740993')], ['0', '003'], [0, 2.5], ['0.5', '未领取']]) {
    state.reply = { ecode, itemTip };
    await runFarmWeeklyGift({ cgi, qq, active: () => true, check: () => true,
      readKey: async () => '本周口令', note: text => notes.push(text) });
  }
  assert.deepEqual(notes, ['9007199254740993', '003', '2'].map(text => '领取每周口令:[本周口令] 奖励：' + text));
});

test('公开下载期间若账号授权失效，旧账号任务不会提交兑换', async () => {
  const { cgi, sent } = cgiFixture();
  let revoke;
  let active = true;
  const pending = runFarmWeeklyGift({ cgi, qq, active: () => active, check: () => true, note() {},
    readKey: () => new Promise((resolve) => { revoke = resolve; }) });
  active = false;
  revoke('测试口令');
  assert.equal(await pending, false);
  assert.deepEqual(sent, []);
});

test('暂停登录与凌晨分时从账号调度提交口令，关闭签到及福袋时仍执行', async (t) => {
  const { cgi, sent, session } = cgiFixture();
  const notes = [];
  const keys = ['首次口令', '分时口令'];
  const worker = new AccountWorker(1, session, cgi, {}, { push: (_, __, message) => notes.push(message) },
    { ...FARM_DEFAULTS, closeLoginSign: true, noFullBag: true }, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, enablePacing: false, loginFarm: true }, undefined, undefined, undefined, undefined, undefined,
    async () => keys.shift());
  t.after(() => worker.clearRanchSession());
  assert.equal(worker.canWork('farm'), false);
  await Promise.all([worker.initializeDesktopFarmLogin(), worker.initializeDesktopFarmLogin()]);
  assert.equal(await worker.runDesktopFarmDaily(), true);
  const actions = sent.map(({ url }) => url.pathname);
  const weekly = '/cgi-bin/cgi_multipkg';
  const wheel = '/cgi-bin/cgi_farm_ios_zhuanpan_index';
  assert.deepEqual(actions.filter((path) => path === weekly || path === wheel), [weekly, wheel, weekly, wheel]);
  assert.deepEqual(sent.filter(({ url }) => url.pathname === weekly).map(({ form }) => form.key), ['首次口令', '分时口令']);
  assert.equal(notes.filter((message) => message.includes('领取每周口令:[')).length, 2);
});

test('启动测速与并发业务读取共用结果，50 毫秒边界、平局和超时决定同组先后', async () => {
  for (const [times, order, first] of [
    [[50], [0], 0], [[51, 50], [0, 1], 1], [[51, 51], [0, 1], 0],
    [[null, 90], [0, 1], 1], [[null, null], [0, 1], 0],
  ]) {
    const probes = [];
    const site = new DesktopPublicSite(undefined, undefined, async host => {
      const index = publicHosts.indexOf(host);
      probes.push(index);
      if (times[index] === null) throw new Error('timeout');
      return times[index];
    });
    const [, a, b] = await Promise.all([site.startProbe(), site.read(async h => h), site.read(async h => h)]);
    assert.deepEqual(probes, order);
    assert.equal(a, publicHosts[first]);
    assert.equal(b, a);
  }
});

test('命中缓存跳过首组测速，两站业务均失败后才测下一组', async () => {
  const trace = [];
  const site = new DesktopPublicSite(publicHosts[1], undefined, async host => {
    trace.push('p' + publicHosts.indexOf(host));
    return host === publicHosts[2] ? 51 : 20;
  });
  await site.startProbe();
  await site.read(async host => {
    trace.push('r' + publicHosts.indexOf(host));
    return host === publicHosts[3] ? 'ok' : undefined;
  });
  assert.deepEqual(trace, ['r1', 'r0', 'p2', 'p3', 'r3']);
});
