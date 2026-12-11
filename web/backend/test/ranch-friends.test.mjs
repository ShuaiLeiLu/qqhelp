import assert from 'node:assert/strict';
import { deflateSync } from 'node:zlib';
import { decodeDesktopPlantingSettings } from '../src/desktopPlantingImport.ts';
import { importDesktopAnimals } from '../src/desktopAnimalsImport.ts';
import { mkdtempSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test, { after } from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { loadOptions, loadRanchFriendObservations, openDb, saveOptions, saveRanchFriendObservation, upsertAccount } from '../src/db.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { RANCH_DAILY_TOTALS } from '../src/workers/modules/ranchDaily.ts';
import { parseAnimals } from '../src/qq/gamedata.ts';
import { RanchCanClock } from '../src/workers/modules/ranchCanClock.ts';
import { RanchEngine } from '../src/workers/ranchEngine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { experienceDay } from '../src/workers/experience.ts';
import { parseRanchFriends, ranchReplyPausesFriendRead, ranchSmallHandNeedsVisit, readRanchSmallHand } from '../src/workers/modules/ranchFriends.ts';
import { ranchHelpSlots, readRanchBadInfo } from '../src/workers/modules/ranchHelp.ts';
import { DESKTOP_RANCH_CACHE_PREFIX, cachedRanchFriendActivityUntil, canStealPastureProducts, pastureStealBlocked, ranchCanTargetAt, ranchFriendActiveAt, ranchFriendDormancy, ranchFriendDue, ranchFriendRevisit, ranchFriendRevisitDue, readPastureSteal } from '../src/workers/modules/ranchProducts.ts';

const actor = '80000000000000001';
const now = 1_800_000_000;
const delphiDay = Math.floor(25569 + (now + 8 * 3600) / 86400);
const roster = Array.from({ length: 13 }, (_, i) => ({
  uid: String(80000000000000100n + BigInt(i)), qq: 910100 + i, nick: `好友 ${i}`, ranchLevel: i === 0 ? 1 : 5,
}));
const ok = (data) => ({ ok: true, data, raw: JSON.stringify(data), message: 'ok' });
const error = { ok: false, data: null, raw: '', message: '' };
const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-ranch-friends-')));
after(() => db.close());

function ranchCycle(options = {}, friends = roster) {
  let clock = now;
  const calls = [];
  const log = [];
  const state = {
    hand: () => ok({ userFlag: Object.fromEntries(friends.map(({ uid }) => [uid, { g: Math.floor(25569 + (clock + 28800) / 86400) + 1 }])) }),
    enter: () => ok({ animal: [] }),
    help: (type) => ok(type === 1 ? { num: 1, addExp: 1 } : { num: 1, repNum: 1 }),
    steal: () => ok([[31, 2]]),
    post: () => ok({ code: 1, addExp: 1, animal: [{ cId: 31, status: 4 }, { cId: 32, status: 3 }] }),
    feed: () => ok({ code: 1, added: 4 }),
  };
  const cgi = new Proxy({
    callMC: async (name, params) => {
      if (name !== 'GetMCHelp') return error;
      calls.push([name, params]);
      return state.hand();
    },
    getFriendPasture: async (uid, uIdx) => {
      calls.push(['Enter', uid, uIdx]);
      return state.enter(uid);
    },
    mcHelpPasture: async (type, uid, uIdx, pos, count) => {
      calls.push(['Help', type, uid, uIdx, pos, count]);
      return state.help(type, uid, pos, count);
    },
    mcPostPasture: async (uIdx, uid = '') => {
      calls.push(['Post', uid, uIdx]);
      return state.post();
    },
    mcStealPasture: async (uid, uIdx) => {
      calls.push(['Steal', uid, uIdx]);
      return state.steal();
    },
    mcFeedFriendPasture: async (foodnum, uid, uIdx) => {
      calls.push(['Feed', foodnum, uid, uIdx]);
      return state.feed();
    },
  }, { get: (target, key) => target[key] ?? (async () => error) });
  return {
    engine: new RanchEngine(), state, calls, log, advance(seconds) { clock += seconds; },
    ctx: {
      uId: actor, qq: '910001', cgi, nowSec: () => clock, whiteList: new Set(),
      gamedata: { animal: (id) => ({ id, name: `动物 ${id}`, house: 'wo', goldDiamond: false }) },
      global: { ...GLOBAL_DEFAULTS, safeMode: false },
      ranch: { ...RANCH_DEFAULTS, closeLoginSign: true, myHelp: false, myPost: false, helpScan: true, friendHelp: true,
        friendPost: true, autoFeed: false, noScrounge: false, autoCallFlyHelp: false, autoFeedHigh: false,
        spritePlayGame: false, scanFriendRest: false, scanFriendDelayLow: 1, scanFriendDelayHigh: 1, scroungeDelay: false, ...options },
      friends, rawEnter: null, rawHighAnimals: null, rawBirds: [], rawSprites: [],
      log: (_scope, value) => log.push(value), noteAction() {}, onAuthExpired: (value) => log.push(value), onStrike() {},
    },
  };
}

test('切号后旧好友访问和排队小手均不阻塞新批次，旧回包不释放新批次', async () => {
  const [first, second, third] = roster;
  const { engine, ctx, state, calls } = ranchCycle();
  const oldRead = Promise.withResolvers(), newRead = Promise.withResolvers();
  state.enter = uid => uid === first.uid ? oldRead.promise : uid === second.uid ? newRead.promise : ok({ animal: [] });
  let oldActive = true;
  const oldCtx = { ...ctx, active: () => oldActive };
  const newCtx = { ...ctx, uId: '900007', active: () => true };
  const old = engine.refreshAfterManualFeed(oldCtx, first, false);
  const queued = engine.visitCheckedSmallHand(oldCtx, { [third.uid]: { p: now + 1 } });
  oldActive = false;
  engine.resetPastureSession();
  const fresh = engine.refreshAfterManualFeed(newCtx, second, false);
  assert.deepEqual(calls, [['Enter', first.uid, actor], ['Enter', second.uid, newCtx.uId]]);
  oldRead.resolve(ok({ animal: [] }));
  await old;
  const next = engine.refreshAfterManualFeed(newCtx, third, false);
  await new Promise(setImmediate);
  assert.equal(calls.length, 2);
  newRead.resolve(ok({ animal: [] }));
  await Promise.all([queued, fresh, next]);
  assert.deepEqual(calls.slice(2), [['Enter', third.uid, newCtx.uId]]);
});

test('牧场名册按 pf 过滤，从 pastrueExp 算等级并交换排序，保留长 UID 和 QQ', () => {
  const [first, second] = roster;
  assert.deepEqual(parseRanchFriends([
    { uId: actor, uin: '910001', pf: true },
    { uId: first.uid, uin: first.qq, pf: '1', userName: '长 UID', pastrueExp: '600', level: 50, rushIn: '20' },
    { uId: first.uid, uin: first.qq },
    { uId: second.uid, uin: second.qq, pf: 0 },
    { uId: Number(second.uid), uin: second.qq, pf: 1 },
    { uId: '9007199254740994', uin: '9007199254740993', pf: 1, pastrueExp: 600 },
    { uId: '123', uin: '987', pf: '0', pastrueExp: 2000 },
  ], '0' + actor), [
    { uid: '123', qq: 987, nick: '', ranchLevel: 4, rushIn: null },
    { uid: '9007199254740994', qq: 0, exactQq: '9007199254740993', nick: '', ranchLevel: 2, rushIn: null },
    { uid: first.uid, qq: first.qq, nick: '长 UID', ranchLevel: 2, rushIn: 20 },
  ]);
});

test('牧场名册按原版 JSON 布尔访问器区分缺失、数值零和非空文本', () => {
  const flags = [undefined, null, false, 0, '', true, 1, 2, -1, 0.1, '0', 'False', ' ', [], {}];
  const rows = flags.map((pf, i) => ({ uId: String(100 + i), uin: '910001', ...(pf === undefined ? {} : { pf }) }));
  assert.deepEqual(parseRanchFriends(rows, actor).map(friend => friend.uid),
    ['105', '106', '107', '108', '109', '110', '111', '112', '113', '114']);
});

test('牧场名册以完整整数排除自己并合并同号，保留首条昵称和长 QQ', async () => {
  const uid = '9007199254740993';
  const client = new CgiClient({ now: Date.now, gtk: () => '', uId: uid,
    fetch: async () => new Response('[{"pf":1,"uId":"+$20000000000001"},{"pf":1,"uId":9007199254740995,"uin":9007199254740997,"userName":"甲"},{"pf":1,"uId":"009007199254740995","userName":"乙"}]') });
  const reply = await client.getPastureFriendList();
  const friends = parseRanchFriends(reply.data, uid);
  assert.deepEqual(friends.map(({ uid, exactQq, nick }) => [uid, exactQq, nick]),
    [['9007199254740995', '9007199254740997', '甲']]);
});

test('牧场名册昵称只读 userName，保留空名和名称两端的空格', () => {
  for (const [userName, expected] of [[undefined, ''], [null, ''], ['', ''], ['   ', '   '], ['  好友  ', '  好友  '],
    [true, 'true'], [1.5, '1'], [[1, 2], '[1,2]'], [{}, '{}']]) {
    const [friend] = parseRanchFriends([{ pf: 1, uId: '101', uin: '301', nick: '备用', nickname: '别名', userName }], actor);
    assert.equal(friend.nick, expected);
  }
});

test('牧场好友名册只认 pastrueExp，按有符号低位计算入列等级', () => {
  for (const [pastrueExp, expected] of [[undefined, 0], [199, 0], [199.5, 1], [375, 1], [599, 1], [600, 2],
    ['+$1000004b0', 3], [-1000, 0], [2147483622, 4633], [2147483623, 1], [2147483647, 1]]) {
    const [friend] = parseRanchFriends([{ uId: '101', pf: true, level: 10, pastureExp: 600, pastrueExp }], actor);
    assert.equal(friend.ranchLevel, expected, String(pastrueExp));
  }
});

test('牧场回读名册保留已有 UID，追加新好友后整表排序，旧授权回包不会带回名单', async () => {
  const session = { uId: actor, qq: '910001', loggedIn: true, now: () => now * 1000, authMode: () => 'oauth' };
  const cgi = new CgiClient(session);
  const worker = new AccountWorker(1, session, cgi, {}, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
  worker.ranchFriendCache = () => undefined;
  const refresh = () => worker.refreshRanchFriendRoster(() => true);
  const row = (i, exp, nick) => ({ uId: roster[i].uid, uin: roster[i].qq, pf: 1, pastrueExp: exp, userName: nick });
  cgi.getPastureEnter = async () => ok({ animal: [], extra: { friends: [row(3, 1200, '首页附带行')] } });
  const originalRevision = worker.status.ranch.friendRosterRevision;
  assert.equal(await worker.refreshRanchData(true, true), true);
  assert.deepEqual(worker.status.ranch.friends, []);
  assert.equal(worker.status.ranch.friendRosterRevision, originalRevision);
  let reply = [row(0, 200, '甲'), { ...row(1, 200, '乙'), uin: '9007199254740993' }];
  cgi.getPastureFriendList = async () => ok(reply);
  await refresh();
  reply = [{ ...row(0, 1200, '改名'), uId: '00' + roster[0].uid },
    { ...row(2, 600, '丙'), uId: '+$' + BigInt(roster[2].uid).toString(16), uin: '+$1234' }];
  await refresh();
  const displayed = () => worker.status.ranch.friends.map(({ nick, level, position }) => [nick, level, position]);
  assert.deepEqual(displayed(), [['丙', 2, 1], ['乙', 1, 2], ['甲', 1, 3]]);
  assert.equal(worker.status.ranch.friends[1].exactQq, '9007199254740993');
  assert.equal(worker.status.ranch.friends[0].qq, 4660);
  reply = [];
  await refresh();
  assert.deepEqual(displayed(), [['丙', 2, 1], ['乙', 1, 2], ['甲', 1, 3]]);
  let finish;
  cgi.getPastureFriendList = () => new Promise(resolve => { finish = resolve; });
  const pending = refresh();
  worker.clearRanchSession();
  finish(ok([row(3, 600, '旧授权')]));
  await pending;
  assert.deepEqual(displayed(), []);
  cgi.getPastureFriendList = async () => ok([row(0, 1200, '改名')]);
  await refresh();
  assert.deepEqual(displayed(), [['改名', 3, 1]]);
});

test('同 QQ 的牧场好友按规范化 UID 保留首行，同一账号的两位好友各自保留等级', () => {
  const uid = '9007199254740993';
  const qq = '9007199254740997';
  const rows = [
    { uId: '+$20000000000001', uin: qq, pf: 1, userName: ' 甲 ', pastrueExp: 600 },
    { uId: uid, uin: qq, pf: 1, userName: '重复', pastrueExp: 2000 },
    { uId: '9007199254740994', uin: qq, pf: 1, userName: '乙', pastrueExp: 200 },
  ];
  assert.deepEqual(parseRanchFriends(rows, actor).map(friend =>
    [friend.uid, friend.exactQq, friend.nick, friend.ranchLevel]), [
    [uid, qq, ' 甲 ', 2], ['9007199254740994', qq, '乙', 1],
  ]);
});

test('牧场好友连续四次 limit 或繁忙后暂停，其他好友、恢复入口及账号各自计数', async () => {
  const [first, other] = roster;
  const { ctx, calls, engine, log, state, advance } = ranchCycle({}, [first, other]);
  const limit = { errorType: 'limit' };
  const busy = { errorContent: '牧场服务器繁忙' };
  let data = limit;
  state.enter = (uid) => ok(uid === first.uid ? data : { animal: [] });
  const read = () => engine.readFriendPasture(ctx, first.uid, first.nick);
  await read();
  await read();
  data = { errorType: 'limited', direction: '繁忙' };
  await read();
  for (const reply of [limit, busy, limit, busy]) {
    data = reply;
    assert.deepEqual((await read()).data, reply);
  }
  assert.equal(await read(), undefined);
  assert.equal(await engine.refreshAfterManualFeed(ctx, first, false), undefined);
  assert.equal(calls.filter(([, uid]) => uid === first.uid).length, 7);
  assert.ok(log.some(line => line.includes(first.nick) && line.includes('暂停读取')));
  assert.equal(await engine.runCycle(ctx), true);
  assert.deepEqual(calls.filter(([action]) => action === 'Enter').at(-1), ['Enter', other.uid, actor]);
  assert.equal(calls.filter(([, uid]) => uid === first.uid).length, 7);

  engine.resetHelpDetection(ctx);
  assert.equal(await read(), undefined);
  engine.resetHelpDetection(ctx, true);
  assert.deepEqual((await read()).data, busy);
  assert.equal(await read(), undefined);
  advance(86_400);
  data = { animal: [] };
  assert.deepEqual((await read()).data, data);
  data = limit;
  for (let n = 0; n < 4; n++) assert.ok(await read());
  assert.equal(await read(), undefined);
  const secondActor = '80000000000000003';
  assert.ok(await engine.readFriendPasture({ ...ctx, uId: secondActor }, first.uid, first.nick));
  assert.deepEqual(calls.at(-1), ['Enter', first.uid, secondActor]);
});

test('好友首页解析成功的标量或数组清除繁忙计数，畸缺正文和 HTTP 失败保留计数', async () => {
  const [friend] = roster;
  for (const [response, clears] of [[ok(0), true], [ok(null), true], [ok(''), true], [ok([]), true],
    [{ ...ok(null), raw: 'callback( null );', ranchFriendParsed: true }, true],
    [{ ...error, data: '{', raw: '{' }, false], [{ ...error, raw: 'null', httpStatus: 503 }, false]]) {
    const { ctx, engine, state } = ranchCycle({}, [friend]);
    const read = () => engine.readFriendPasture(ctx, friend.uid, friend.nick);
    const busy = ok({ errorType: 'limit' });
    state.enter = () => busy;
    for (let i = 0; i < 3; i++) await read();
    state.enter = () => response;
    await read();
    state.enter = () => busy;
    await read();
    assert.equal(Boolean(await read()), clears);
  }
});

test('好友首页按原版区分超时、已解码的标量和带时钟的普通业务码', async () => {
  const friend = { ...roster[0] };
  const { ctx, engine, calls } = ranchCycle({ friendHelp: false, noScrounge: true }, [friend]);
  const serverTime = { time: now };
  const body = { serverTime, errorType: 'timeout', errorCode: -10000, code: 0, user: { exp: 600 }, animal: [
    { cId: 31, buyTime: now - 60, status: 3, statusNext: 4 },
  ] };
  const responses = ['callback( null );', JSON.stringify(body), JSON.stringify({ serverTime, ecode: '-$2710', animal: [] }),
    JSON.stringify({ serverTime, errorType: 'timeOut', animal: [] })];
  let requests = 0;
  const cgi = new CgiClient({ uId: actor, now: () => now * 1000, gtk: () => '', syncServerUnixSec() {},
    async fetch() { return new Response(responses[requests++]); } });
  cgi.setPacing(false);
  cgi.setMaxRetries(2);
  ctx.cgi.getFriendPasture = cgi.getFriendPasture.bind(cgi);

  const read = await engine.readFriendPasture(ctx, friend.uid, friend.nick);
  assert.deepEqual([read.ranchFriendParsed, read.data, read.attempts, requests], [true, null, 1, 1]);
  await engine.refreshAfterManualFeed(ctx, friend, true);
  assert.equal(requests, 2, '根 errorCode 和小写 timeout 均不触发原版好友首页重试');
  assert.deepEqual(calls, [['Post', friend.uid, actor]]);
  assert.equal(friend.ranchLevel, 2);
  assert.equal(engine.friendObservations.get(friend.uid).stealAt, now + 15);

  const timeout = await engine.inspectFriendPasture(ctx, friend.uid, friend.nick);
  assert.deepEqual([timeout.attempts, timeout.ok, requests], [2, false, 4]);
  assert.equal(engine.friendObservations.get(friend.uid).selectedAnimal, null);
  assert.equal(engine.friendListTiming(actor, friend.uid, false).whenDue, '空地');
  assert.equal(calls.length, 1);
});

test('第四次繁忙回包跨午夜返回，暂停从回包当天生效', async () => {
  const [friend] = roster;
  const { ctx, engine, calls, state, advance } = ranchCycle({}, [friend]);
  advance(86399 - (now + 8 * 3600) % 86400);
  const read = () => engine.readFriendPasture(ctx, friend.uid, friend.nick);
  const busy = ok({ errorContent: '服务器繁忙' });
  state.enter = () => busy;
  for (let i = 0; i < 3; i++) await read();
  const reply = Promise.withResolvers();
  state.enter = () => reply.promise;
  const fourth = read();
  advance(2);
  reply.resolve(busy);
  await fourth;
  assert.equal(await read(), undefined);
  assert.equal(calls.length, 4);
  advance(86400);
  state.enter = () => ok({ animal: [] });
  assert.ok(await read());
});

test('同一牧场好友读取尚未完成时不重复发包，旧会话回包不会暂停当前会话', async () => {
  const [friend] = roster;
  const { ctx, calls, engine, state } = ranchCycle({}, [friend]);
  const limit = ok({ errorType: 'limit' });
  state.enter = () => limit;
  for (let n = 0; n < 3; n++) await engine.readFriendPasture(ctx, friend.uid, friend.nick);
  const { promise: waitForReply, resolve } = Promise.withResolvers();
  state.enter = () => waitForReply;
  const inFlight = engine.readFriendPasture(ctx, friend.uid, friend.nick);
  assert.equal(await engine.readFriendPasture(ctx, friend.uid, friend.nick), undefined);
  assert.equal(calls.length, 4);
  engine.resetPastureSession();
  state.enter = () => limit;
  for (let n = 0; n < 3; n++) assert.ok(await engine.readFriendPasture(ctx, friend.uid, friend.nick));
  resolve(limit);
  await inFlight;
  assert.ok(await engine.readFriendPasture(ctx, friend.uid, friend.nick));
  assert.equal(await engine.readFriendPasture(ctx, friend.uid, friend.nick), undefined);
  assert.equal(calls.length, 8);
});

test('牧场工作轮不会重复派发登录与分时签到、敲罐子及奖励', async () => {
  const { ctx, engine, calls } = ranchCycle({ closeLoginSign: false, helpScan: false }, []);
  ctx.cgi.callMC = async (name, params) => {
    calls.push([name, params]);
    return ok({ ecode: 0, list: [{ id: 13 }] });
  };
  ctx.cgi.mc = async (path, params) => { calls.push([path, params]); return ok({ ecode: 0 }); };
  assert.equal(await engine.runCycle(ctx), true);
  assert.ok(calls.every(([name]) => !['SignHomeMC', 'SignDayMC', 'SignDrawMC', 'MCBeforeSign', 'MCSign', 'MCHitCanHome', 'MCHitCan'].includes(name)));
  assert.deepEqual(calls.filter(([name]) => /pasture_vip|VIPGift/.test(name)), []);
  assert.ok(calls.every(([name]) => !['MCCheckGifts', 'MCRecvNewGifts', 'MCSendGifts', 'MCGetGift', 'MCVIP', 'MCFreeSPHome', 'MCFreeSPGet'].includes(name)));
});

test('开启飞鸟求助时普通好友巡检只读牧场小手和好友首页', async () => {
  const [friend] = roster;
  const { ctx, engine, calls } = ranchCycle({ autoCallFlyHelp: true }, [friend]);
  const callMC = ctx.cgi.callMC;
  ctx.cgi.callMC = (...args) => {
    assert.notEqual(args[0], 'BirdHelpList');
    return callMC(...args);
  };
  assert.equal(await engine.runCycle(ctx), true);
  assert.deepEqual(calls, [['GetMCHelp', { uidlist: friend.uid, optflag: 1, expflag: 0 }], ['Enter', friend.uid, actor]]);
});

test('按 UID 比较 b/p/t 更新时间，g 按原版日期数值和赶产开关判断', () => {
  const uid = roster[0].uid;
  const opts = { dejecta: true, mosquitoes: true, stealing: true, friendPost: true };
  const visit = (row, options = opts) => ranchSmallHandNeedsVisit(readRanchSmallHand(ok({ userFlag: { [uid]: row } })), uid, now, now, options);
  assert.equal(visit({ b: now, p: now - 1, t: now }), false);
  assert.equal(visit({ b: String(now + 1) }), true);
  for (const key of ['b', 'p', 't']) {
    assert.equal(visit({ [key]: '+$' + (now + 1).toString(16) }), true);
  }
  assert.equal(visit({ p: now + 1 }, { ...opts, mosquitoes: false }), false);
  assert.equal(visit({ t: now + 1 }, { ...opts, stealing: false }), false);
  assert.equal(visit({ g: delphiDay }), true);
  assert.equal(visit({ g: '$' + delphiDay.toString(16) }), true);
  assert.equal(visit({ g: '-9223372036854775808' }), true);
  assert.equal(visit({ g: delphiDay + 1 }), false);
  assert.equal(visit({ g: delphiDay }, { ...opts, friendPost: false }), false);
  assert.equal(visit({ g: 'x' }), false);
  const canReadCold = (userFlag) => ranchSmallHandNeedsVisit(userFlag, uid, 0, now,
    { dejecta: false, mosquitoes: false, stealing: false, friendPost: false });
  assert.equal(canReadCold({}), false);
  assert.equal(canReadCold({ [uid]: {} }), false);
  assert.equal(canReadCold({ [uid]: { g: delphiDay + 1 } }), true);
  assert.equal(canReadCold({ [uid]: { g: '9223372036854775807' } }), true);
  assert.equal(readRanchSmallHand(ok({ status: { [uid]: { b: 1 } } })), undefined);
});

test('小手原始长整数保留符号，已读好友只因较新的状态时间回访', async () => {
  const uid = roster[0].uid;
  const client = new CgiClient({ now: Date.now, gtk: () => '', uId: actor,
    fetch: async () => new Response(`{"userFlag":{"${uid}":{"p":9223372036854775807,"g":9223372036854775807}}}`) });
  const hand = readRanchSmallHand(await client.callMC('GetMCHelp', { uidlist: uid, optflag: 1, expflag: 0 }));
  const options = { dejecta: false, mosquitoes: false, stealing: false, friendPost: true };
  assert.equal(ranchSmallHandNeedsVisit(hand, uid, now, now, options), false);
  assert.equal(ranchSmallHandNeedsVisit(hand, uid, now, now, { ...options, mosquitoes: true }), true);
  assert.equal(ranchSmallHandNeedsVisit(hand, uid, 0, now, options), true);
});

test('周期小手只补读带未来赶产时点的未读好友，牧场可独立完成首次遍历', async (t) => {
  t.mock.method(globalThis, 'setTimeout', (callback) => setImmediate(callback));
  const [absent, empty, future] = roster.slice(1);
  const { ctx, state, calls, engine } = ranchCycle({ friendHelp: false, friendPost: false, noScrounge: true }, [absent, empty, future]);
  state.hand = () => ok({ userFlag: { [empty.uid]: {}, [future.uid]: { g: delphiDay + 1 } } });
  await engine.runCycle(ctx);
  assert.deepEqual(calls.map(([action, uid]) => action === 'Enter' ? uid : action), ['GetMCHelp', future.uid]);

  calls.length = 0;
  await engine.initializeFriendSmallHand(ctx);
  await engine.runDueFriendPastures(ctx);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls.map(([action, uid]) => action === 'Enter' ? uid : action), ['GetMCHelp', absent.uid, empty.uid]);
});

test('牧场定时进场在途时独立读取一次周期小手，随后串行应用好友状态', async (t) => {
  t.mock.method(globalThis, 'setTimeout', (callback) => setImmediate(callback));
  const [friend] = roster;
  const { ctx, state, calls, engine } = ranchCycle({}, [friend]);
  ctx.farmRosterReady = true;
  const home = Promise.withResolvers();
  const entered = Promise.withResolvers();
  state.enter = () => {
    state.enter = () => ok({ animal: [] });
    entered.resolve();
    return home.promise;
  };
  state.hand = () => ok({ userFlag: { [friend.uid]: { b: now + 1 } } });
  const due = engine.runDueFriendPastures(ctx);
  await entered.promise;
  const scan = engine.runPeriodicFriendSmallHand(ctx);
  await new Promise(setImmediate);
  await engine.runPeriodicFriendSmallHand(ctx);
  const before = [['Enter', friend.uid, actor], ['GetMCHelp', { uidlist: friend.uid, optflag: 1, expflag: 0 }]];
  assert.deepEqual(calls, before);
  home.resolve(ok({ animal: [] }));
  await Promise.all([due, scan]);
  assert.deepEqual(calls, [...before, ['Enter', friend.uid, actor]]);
});

test('牧场周期到点消费时钟，安全档绕过两项帮助上限，手动查询不改周期', async (t) => {
  let clock = now * 1000;
  t.mock.method(Date, 'now', () => clock);
  for (const [preset, key] of [['默认', 'mosquitoFull'], ['秒偷', 'poopFull']]) {
    const { ctx, engine, calls, state } = ranchCycle({ oneKeyPreset: preset, helpScanMinutes: 10 }, roster.slice(0, 1));
    ctx.loadHelpLimits = () => ({ uid: actor, day: experienceDay(now), [key]: true });
    state.hand = () => ok({ userFlag: {} });
    await engine.runPeriodicFriendSmallHand(ctx);
    assert.deepEqual(calls, []);
    ctx.ranch.oneKeyPreset = '安全';
    clock += 599_999;
    await engine.runPeriodicFriendSmallHand(ctx);
    assert.deepEqual(calls, []);
    clock++;
    await engine.runPeriodicFriendSmallHand(ctx);
    assert.deepEqual(calls.map(([name]) => name), ['GetMCHelp']);
    clock += 599_999;
    await engine.visitCheckedSmallHand(ctx, {});
    clock++;
    await engine.runPeriodicFriendSmallHand(ctx);
    assert.deepEqual(calls.map(([name]) => name), ['GetMCHelp', 'GetMCHelp']);
  }
});

test('好友牧场工作按精确 UID 和旧 QQ 排除白名单，只操作相邻的未保护 UID', async () => {
  const friends = [
    { ...roster[1], uid: '9007199254740993' },
    { ...roster[2], uid: '9007199254740992' },
    roster[3],
  ];
  const saved = { MCWhiteNoHelp: '0', MCWhiteNoScrounge: 'false', MCWhiteGift: 0, MCNoScrounge: '' };
  const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify(saved)));
  assert.deepEqual(ranchOptions, { mcWhiteNoHelp: true, mcWhiteNoScrounge: true, mcWhiteGift: false, noScrounge: false });
  const { ctx, engine, calls, state } = ranchCycle({ friendPost: false, mcWhiteNoHelp: false, mcWhiteNoScrounge: false, ...ranchOptions }, friends);
  ctx.whiteList = new Set([friends[0].uid, friends[2].qq]);
  state.hand = () => ok({ userFlag: Object.fromEntries(friends.map(({ uid }) => [uid, { p: now + 1 }])) });
  state.enter = () => ok({ animal: [], mosquito: 2, dejecta: 2 });
  await engine.runCycle(ctx);
  assert.deepEqual(calls.filter(([action]) => action === 'Enter').map(([, uid]) => uid), [friends[1].uid]);
});

test('原版设置导入的牧场小手分钟与等级门槛独立生效', async (t) => {
  const settings = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({
    HelpScanNum: 17, MCHelpScan: 'false', MCHelpScanNum: 21, MCLowLevel: 1, MCLowLevelNum: '3',
    MCFriendHelp: true, MCNoScrounge: true, FriendPost: false,
  })));
  const [low, high] = roster;
  const { ctx, engine, calls } = ranchCycle({ helpScan: false, lowLevel: false, ...settings.ranchOptions }, [low, high]);
  let clock = now * 1000;
  t.mock.method(Date, 'now', () => clock);
  await engine.runCycle(ctx);
  assert.equal(calls.filter(([action]) => action === 'GetMCHelp').length, 1);
  assert.deepEqual(calls.filter(([action]) => action === 'Enter').map(([, uid]) => uid), [high.uid]);
  clock += 21 * 60_000 - 1;
  await engine.runCycle(ctx);
  assert.equal(calls.filter(([action]) => action === 'GetMCHelp').length, 1);
  clock++;
  await engine.runCycle(ctx);
  assert.equal(calls.filter(([action]) => action === 'GetMCHelp').length, 2);
});

test('牧场首次翻阅独立应用批次休息，而且低于等级门槛的好友留给后续定时器', async (t) => {
  const friends = roster.slice(0, 4);
  const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({
    MCScanFriendRest: '0', MCScanFriendNum: '2', MCScanFriendRestH: 20,
    MCScroungeDelay: 0, MCScroungeDelayH: 600, ScroungeDelayH: 900,
  })));
  assert.equal(ranchOptions.scroungeDelay, false);
  assert.equal(ranchOptions.scroungeDelayHigh, 600);
  const { ctx, engine, state } = ranchCycle({ friendPost: false, noScrounge: true, lowLevel: true, lowLevelValue: 3,
    scanFriendRest: false, ...ranchOptions }, friends);
  ctx.farmRosterReady = true;
  const trace = [];
  state.enter = (uid) => { trace.push(uid); return ok({ animal: [] }); };
  t.mock.method(Math, 'random', () => 0);
  t.mock.method(globalThis, 'setTimeout', (callback, delay) => {
    trace.push(delay);
    return setImmediate(callback);
  });
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(trace, [1000, friends[1].uid, 1000, friends[2].uid, 15_000, 1000, friends[3].uid]);
  trace.length = 0;
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(trace, [friends[0].uid]);
});

test('旧动物库的 Delphi 零日期才触发首读，Unix 零秒与零日后的毫秒均属已读', async (t) => {
  const friends = roster.slice(1, 4);
  const account = upsertAccount('910079', '旧库首读日期', 0, '', actor);
  const dates = ['1970-01-01T08:00:00.000', '1899-12-30T00:00:00.250', '1899-12-30T00:00:00.000'];
  const records = friends.map((friend, i) => ({ uId: friend.uid, sId: 10100000, AnimalID: 31,
    NowStatus: 2, NextStatus: 3, HouseType: false, HarvestTime: '2030-01-01T12:00:00.000', UpdateTime: dates[i] }));
  assert.equal(importDesktopAnimals(account.id, actor, records, false, now).imported, 3);
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  for (const method of ['timer', 'hand']) {
    const { ctx, calls, engine } = ranchCycle({ friendPost: false, friendHelp: false, noScrounge: true }, friends);
    ctx.friendCache = { load: () => loadRanchFriendObservations(account.id, actor), save() {}, consume: () => true };
    ctx.farmRosterReady = true;
    engine.prepareFriendRoster(ctx);
    assert.equal(engine.activeFriendCount(ctx), 3, '未来阶段使三位好友均计入活跃人数');
    if (method === 'timer') await engine.runDueFriendPastures(ctx);
    else await engine.visitCheckedSmallHand(ctx, Object.fromEntries(friends.map(friend => [friend.uid, { g: delphiDay + 1 }])));
    assert.deepEqual(calls.filter(([name]) => name === 'Enter').map(([, uid]) => uid), [friends[2].uid], method);
  }
});

test('旧库读时刻按原版转换整秒后与小手的更新字段比较', async (t) => {
  const friends = roster.slice(1, 4);
  const account = upsertAccount('910081', '旧库小手整秒', 0, '', actor);
  const localNow = new Date((now + 8 * 3600) * 1000).toISOString().slice(0, 19);
  const dates = ['1899-12-30T00:00:00.000', localNow + '.250', localNow + '.750'];
  const records = friends.map((friend, i) => ({ uId: friend.uid, sId: 10100000, AnimalID: 31,
    NowStatus: 2, NextStatus: 3, HouseType: false, HarvestTime: '2030-01-01T12:00:00.000', UpdateTime: dates[i] }));
  assert.equal(importDesktopAnimals(account.id, actor, records, false, now).imported, 3);
  const { ctx, calls, engine } = ranchCycle({ friendHelp: true, friendPost: false, noScrounge: true }, friends);
  ctx.friendCache = { load: () => loadRanchFriendObservations(account.id, actor), save() {}, consume: () => true };
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  await engine.visitCheckedSmallHand(ctx, Object.fromEntries(friends.map((friend, i) =>
    [friend.uid, { b: i === 0 ? 0 : now + 1 }])));
  assert.deepEqual(calls.filter(([name]) => name === 'Enter').map(([, uid]) => uid), [friends[1].uid]);
});

test('牧场首次翻阅保留低等级、已读取与末尾无作业行的休息位置', async (t) => {
  const [low, first, cached, next] = roster;
  const tail = { ...roster[4], ranchLevel: low.ranchLevel };
  const { ctx, engine, state } = ranchCycle({ friendHelp: false, friendPost: false, noScrounge: true, lowLevel: true, lowLevelValue: 3,
    scanFriendRest: true, scanFriendEvery: 1, scanFriendRestHigh: 20 }, [first, low, cached, next, tail]);
  ctx.farmRosterReady = true;
  assert.ok(await engine.inspectFriendPasture(ctx, cached.uid, cached.nick));
  const trace = [];
  state.enter = (uid) => { trace.push(uid); return ok({ animal: [] }); };
  t.mock.method(Math, 'random', () => 0.999);
  t.mock.method(globalThis, 'setTimeout', (callback, delay) => {
    trace.push(delay);
    return setImmediate(callback);
  });
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(trace, [1000, first.uid, 19_000, 19_000, 19_000, 1000, next.uid, 19_000]);
});

test('关闭周期小手的牧场登录仍请求一次，先处理小手所标记的好友再翻阅其余名单', async (t) => {
  const [first, marked] = roster.slice(1, 3);
  const { ctx, engine, state, calls } = ranchCycle({ helpScan: false, noScrounge: true, friendPost: false }, [first, marked]);
  ctx.farmRosterReady = true;
  const delayed = Promise.withResolvers();
  state.hand = () => delayed.promise;
  let current = true;
  let changed = false;
  ctx.active = () => current;
  t.mock.method(globalThis, 'setTimeout', (callback) => setImmediate(() => {
    if (!changed) { current = false; changed = true; }
    callback();
  }));
  const initial = engine.initializeFriendSmallHand(ctx);
  const duplicate = engine.initializeFriendSmallHand(ctx);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls, [['GetMCHelp', { uidlist: `${first.uid},${marked.uid}`, optflag: 1, expflag: 0 }]]);
  delayed.resolve(ok({ userFlag: { [marked.uid]: { b: now + 1 } } }));
  await Promise.all([initial, duplicate]);
  assert.equal(engine.friendStartupReady(actor), true);
  await engine.initializeFriendSmallHand(ctx);
  await engine.runDueFriendPastures(ctx);
  assert.equal(calls.length, 1);
  current = true;
  await engine.runDueFriendPastures(ctx);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls.slice(1), [['Enter', marked.uid, actor], ['Enter', first.uid, actor]]);
});

test('牧场同一 UID 换授权时，晚到的登录小手回包不进入新任务队列', async (t) => {
  const [first, stale] = roster.slice(1, 3);
  const { ctx, engine, state, calls } = ranchCycle({ helpScan: false, noScrounge: true, friendPost: false }, [first, stale]);
  t.mock.method(globalThis, 'setTimeout', (callback) => setImmediate(callback));
  const delayed = Promise.withResolvers();
  state.hand = () => delayed.promise;
  const old = engine.initializeFriendSmallHand(ctx);
  engine.resetPastureSession();
  state.hand = () => ok({ userFlag: { [first.uid]: { b: now + 1 } } });
  await engine.initializeFriendSmallHand(ctx);
  delayed.resolve(ok({ userFlag: { [stale.uid]: { b: now + 1 } } }));
  assert.equal(await old, undefined);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls.filter(([name]) => name === 'Enter'), [['Enter', first.uid, actor]]);
});

test('牧场小手在首位之前等一秒，停工后取消后续访问且不进入批次休息', async (t) => {
  const friends = roster.slice(1, 3);
  const { ctx, engine, state, calls } = ranchCycle({ friendPost: false, noScrounge: true, scanFriendRest: true,
    scanFriendEvery: 1, scanFriendRestHigh: 45 }, friends);
  const trace = [];
  let active = true;
  ctx.active = () => active;
  state.enter = (uid) => { trace.push(uid); return ok({ animal: [] }); };
  t.mock.method(globalThis, 'setTimeout', (callback, delay) => {
    const timer = setImmediate(() => {
      if (trace.includes(friends[1].uid)) active = false;
      callback();
    });
    trace.push(delay);
    return timer;
  });
  await engine.runCycle(ctx);
  assert.deepEqual(trace, [1000, friends[1].uid, 1000]);
  assert.deepEqual(calls.map(([action]) => action), ['GetMCHelp', 'Enter']);
});

test('好友牧场按原版阶段计算单只候选，短时点不延后，未来组以首项为基准且不足 15 秒才合并', () => {
  const animal = { cId: 31, buyTime: now - 60, growTimeNext: 2, growTime: 8, status: 1, statusNext: 2 };
  const growth = { ...animal, status: 2, statusNext: 3 };
  const due = (animals, autoFeed = false) => {
    const { postAt, stealAt, feedQuantity } = ranchFriendDue(animals, now, autoFeed);
    return { postAt, stealAt, feedQuantity };
  };
  assert.deepEqual(due([animal]), { postAt: now + 12, stealAt: Infinity, feedQuantity: 0 });
  assert.deepEqual(due([growth]), { postAt: now + 2, stealAt: Infinity, feedQuantity: 0 });
  assert.deepEqual(due([{ ...growth, growTimeNext: undefined }]), { postAt: now, stealAt: Infinity, feedQuantity: 0 });
  assert.deepEqual(due([{ ...growth, status: 3, growTimeNext: 30 }]), { postAt: now, stealAt: Infinity, feedQuantity: 0 });
  assert.deepEqual(due([{ ...growth, buyTime: 0 }]), { postAt: Infinity, stealAt: Infinity, feedQuantity: 0 });
  assert.deepEqual(due([
    { ...animal, status: 4, statusNext: 5, growTimeNext: 17 },
    { ...growth, growTimeNext: 2 },
    { ...animal, status: 4, statusNext: 5, growTimeNext: 16 },
  ]), { postAt: Infinity, stealAt: now + 16, feedQuantity: 0 });
  assert.deepEqual(due([growth, { ...animal, status: 4, statusNext: 5, growTimeNext: 17 }]),
    { postAt: now + 2, stealAt: Infinity, feedQuantity: 0 });
  assert.deepEqual(due([{ ...growth, growTimeNext: 1 }, { ...animal, status: 4, statusNext: 5, growTimeNext: 16 }]),
    { postAt: Infinity, stealAt: now + 16, feedQuantity: 0 });
  const hungry = { ...growth, hungry: true };
  const later = { ...growth, growTimeNext: 25 };
  assert.deepEqual(due([hungry, later]), { postAt: now + 25, stealAt: Infinity, feedQuantity: 0 });
  assert.deepEqual(due([hungry, later], true), { postAt: now + 2, stealAt: Infinity, feedQuantity: 4 });
});

test('好友牧场全过期时允许挑中下一阶段为终态的产物动物，存在未来时点时跳过该项', () => {
  const base = { cId: 31, buyTime: now - 60 };
  const terminal = { ...base, status: 4, statusNext: 6, growTimeNext: -7 };
  const post = { ...base, status: 2, statusNext: 3, growTimeNext: -2 };
  assert.deepEqual(ranchFriendDue([post, terminal], now, false), {
    postAt: Infinity, stealAt: now - 7, feedQuantity: 0, candidate: { at: now - 7, boughtAt: now - 60 }, selectedAnimal: 1,
  });
  assert.deepEqual(ranchFriendDue([post, terminal, { ...post, growTimeNext: 20 }], now, false),
    { postAt: now - 2, stealAt: Infinity, feedQuantity: 0, candidate: { at: now - 2, boughtAt: now - 60 }, selectedAnimal: 0 });
  assert.deepEqual(ranchFriendDue([{ ...base, status: 6, statusNext: 6, growTimeNext: 0 }], now, false),
    { postAt: Infinity, stealAt: Infinity, feedQuantity: 0, candidate: { at: now, boughtAt: now - 60 }, selectedAnimal: 0 });
});

test('终态动物不触发普通赶产、偷取或补草，活动期内只按 UID 时点迟到回访', async () => {
  const friend = { ...roster[0], uid: '80000000000000040' };
  const { ctx, state, calls, engine, advance } = ranchCycle({ autoFeed: true }, [friend]);
  state.enter = () => ok({ animalFood: 0,
    animal: [{ serial: 1, cId: 31, buyTime: now - 60, hungry: true, status: 6, statusNext: 6, growTimeNext: 0 }] });
  await engine.runCycle(ctx);
  calls.length = 0;
  advance(3599);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls, []);
  advance(1);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls, [['Enter', friend.uid, actor]]);
  await engine.runDueFriendPastures(ctx);
  assert.equal(calls.length, 1);
});

test('已到期而补草受限的好友仍按 UID 时点迟到回访', async () => {
  const friend = { ...roster[0], uid: '80000000000000040' };
  for (const { autoFeed, ownHay, hay, hungry, earlyRead } of [
    { autoFeed: false, ownHay: 20, hay: 5, hungry: false, earlyRead: false },
    { autoFeed: false, ownHay: 20, hay: 6, hungry: true, earlyRead: false },
    { autoFeed: true, ownHay: 4, hay: 5, hungry: false, earlyRead: false },
    { autoFeed: false, ownHay: 20, hay: 6, hungry: false, earlyRead: true },
  ]) {
    const { ctx, state, calls, engine, advance } = ranchCycle({ autoFeed, friendHelp: false, noScrounge: true, lowLevel: false }, [{ ...friend }]);
    ctx.rawEnter = { animalFood: ownHay };
    state.enter = () => ok({ serverTime: { time: ctx.nowSec() }, animalFood: hay, animal: [
      { serial: 1, cId: 31, status: 2, statusNext: 3, growTimeNext: 2, buyTime: now - 60, hungry },
    ] });
    await engine.inspectFriendPasture(ctx, friend.uid, friend.nick);
    calls.length = 0;
    advance(1);
    await engine.runDueFriendPastures(ctx);
    advance(1);
    await engine.runDueFriendPastures(ctx);
    if (earlyRead) {
      assert.deepEqual(calls, [['Enter', friend.uid, actor]]);
      continue;
    }
    assert.deepEqual(calls, []);
    advance(3597);
    await engine.runDueFriendPastures(ctx);
    assert.deepEqual(calls, []);
    advance(1);
    await engine.runDueFriendPastures(ctx);
    assert.deepEqual(calls, [['Enter', friend.uid, actor]]);
  }
});

test('牧场定时器仍访问低等级好友，逐人派发时跳过已被手动读取的待办', async (t) => {
  const [first, second] = roster.slice(0, 2).map(friend => ({ ...friend }));
  const { ctx, state, calls, engine, advance } = ranchCycle({
    autoFeed: false, friendHelp: false, noScrounge: true, lowLevel: true, lowLevelValue: 8,
  }, [first, second]);
  const home = () => ok({ serverTime: { time: ctx.nowSec() }, animalFood: 20, user: { exp: 0 }, animal: [
    { serial: 1, cId: 31, status: 2, statusNext: 3, growTimeNext: 2, buyTime: now - 60 },
  ] });
  state.enter = home;
  await engine.inspectFriendPasture(ctx, first.uid, first.nick);
  await engine.inspectFriendPasture(ctx, second.uid, second.nick);
  assert.ok(first.ranchLevel < ctx.ranch.lowLevelValue && second.ranchLevel < ctx.ranch.lowLevelValue);
  calls.length = 0;
  advance(1);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls, []);

  const started = Promise.withResolvers();
  const release = Promise.withResolvers();
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  advance(1);
  state.enter = uid => {
    if (uid !== first.uid) return home();
    started.resolve();
    return release.promise.then(home);
  };
  const pending = engine.runDueFriendPastures(ctx);
  await Promise.race([started.promise, pending.then(() => assert.fail('定时器没有读取第一位低等级好友'))]);
  try {
    assert.equal(engine.friendDisplayRereads.has(second.uid), true);
    await engine.inspectFriendPasture(ctx, second.uid, second.nick);
    assert.equal(engine.friendDisplayRereads.has(second.uid), false);
  } finally {
    release.resolve();
    await pending;
  }
  assert.deepEqual(calls, [['Enter', first.uid, actor], ['Enter', second.uid, actor]]);
});

test('牧场完成整轮补草再按名册派发首页，安全档保留两位好友的回读', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  for (const preset of ['默认', '安全']) {
    const [first, second] = roster.slice(0, 2).map(friend => ({ ...friend }));
    const { ctx, state, calls, engine, advance } = ranchCycle({ autoFeed: true, friendHelp: false, noScrounge: true }, [first, second]);
    let fed = false;
    ctx.rawEnter = { animalFood: 30 };
    state.enter = (uid) => ok({ serverTime: { time: ctx.nowSec() }, animalFood: 9, animal: [
      { serial: 1, cId: 31, status: 2, statusNext: 3, growTimeNext: uid === first.uid ? 2 : 60,
        buyTime: now - 60, hungry: uid === second.uid && !fed },
    ] });
    state.feed = () => { fed = true; return ok({ code: 1, added: 4 }); };
    for (const friend of [first, second]) await engine.inspectFriendPasture(ctx, friend.uid, friend.nick);
    calls.length = 0;
    advance(1);
    await engine.runDueFriendPastures(ctx);
    assert.deepEqual(calls, []);
    ctx.ranch.oneKeyPreset = preset;
    advance(1);
    await engine.runDueFriendPastures(ctx);
    const feed = ['Feed', 4, second.uid, actor];
    if (preset === '安全') {
      assert.deepEqual(calls, [feed]);
      assert.equal(engine.friendDisplayRereads.has(first.uid), true);
      assert.equal(engine.friendDisplayRereads.has(second.uid), true);
      await engine.runDueFriendPastures(ctx);
      assert.deepEqual(calls, [feed]);
      ctx.ranch.oneKeyPreset = '默认';
      await engine.runDueFriendPastures(ctx);
    }
    assert.deepEqual(calls, [feed, ['Enter', first.uid, actor], ['Enter', second.uid, actor]]);
  }
});

test('牧场自动休息时补草可重试，复工后派发已排队的好友首页', async (t) => {
  const friend = { ...roster[0] };
  const account = upsertAccount('919083', '牧场休息计时', 0, '', actor);
  const requests = [];
  let clock = now;
  let hungry = true;
  let feedAttempts = 0;
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const session = {
    uId: actor, qq: account.qq, loggedIn: true, now: () => clock * 1000, ranchNow: () => clock * 1000,
    gtk: () => '', authMode: () => 'oauth', syncServerUnixSec() {},
    async fetch(url) {
      const path = new URL(url).pathname;
      requests.push(path);
      if (path.endsWith('/cgi_feed_food')) {
        if (++feedAttempts === 1) return Response.json({ errorType: 'timeOut' });
        hungry = false;
        return Response.json({ code: 1, added: 4 });
      }
      assert.ok(path.endsWith('/cgi_enter'));
      return Response.json({ serverTime: { time: clock }, animalFood: 9, animal: [
        { serial: 1, cId: 31, status: 2, statusNext: 3, growTimeNext: 60, buyTime: now - 60, hungry },
      ] });
    },
  };
  const worker = new AccountWorker(account.id, session, new CgiClient(session), {
    animal: id => ({ id, name: '动物', house: 'wo' }),
  }, { push() {} }, FARM_DEFAULTS,
  { ...RANCH_DEFAULTS, autoFeed: true, friendPost: true, friendHelp: false, noScrounge: true, helpScan: false },
  { ...GLOBAL_DEFAULTS, loginRanch: true, enablePacing: false, safeMode: false });
  worker.cachedFriends = [friend];
  worker.lastRawEnter = { animalFood: 30 };
  worker.workPhase.ranch = { state: 'resting', since: now * 1000, revision: 1 };
  worker.status.state = 'resting';
  worker.status.workDomains.ranch.state = 'resting';
  const seed = worker.ranchFriendWorkContext(actor, () => true);
  await worker.ranchEngine.inspectFriendPasture(seed, friend.uid, friend.nick);
  requests.length = 0;

  clock++;
  await worker.checkRanchFriendClock();
  clock++;
  worker.manualRestEndsAt = (clock + 20) * 1000;
  await worker.checkRanchFriendClock();
  assert.deepEqual(requests, []);
  worker.manualRestEndsAt = null;
  await worker.checkRanchFriendClock();
  const feedRequests = ['/cgi-bin/cgi_feed_food', '/cgi-bin/cgi_feed_food'];
  assert.deepEqual(requests, feedRequests);
  assert.equal(worker.ranchEngine.friendDisplayRereads.has(friend.uid), true);
  clock++;
  await worker.checkRanchFriendClock();
  assert.deepEqual(requests, feedRequests);

  worker.workPhase.ranch = { state: 'working', since: clock * 1000, revision: 2 };
  worker.status.state = 'working';
  worker.status.workDomains.ranch.state = 'working';
  await worker.checkRanchFriendClock();
  assert.deepEqual(requests, [...feedRequests, '/cgi-bin/cgi_enter']);
  assert.equal(worker.ranchEngine.friendDisplayRereads.has(friend.uid), false);
});

test('白名单免帮时只推进缓存阶段，重选候选并从同一快照继续', async () => {
  const friend = { ...roster[0] };
  const { ctx, state, calls, log, engine, advance } = ranchCycle({ friendHelp: false, noScrounge: true }, [friend]);
  const saved = new Map();
  ctx.friendCache = { load: () => Array.from(saved.values()), save: row => saved.set(row.uid, row), consume: () => true };
  state.enter = () => ok({ animalFood: 20, animal: [
    { serial: 1, cId: 31, buyTime: now - 60, status: 2, statusNext: 3, growTimeNext: 2 },
    { serial: 2, cId: 32, buyTime: now - 40, status: 2, statusNext: 3, growTimeNext: 17 },
  ] });
  await engine.runCycle(ctx);
  assert.equal(saved.get(friend.uid).selectedAnimal, 0);
  ctx.whiteList.add(friend.qq);
  ctx.ranch.mcWhiteNoHelp = true;
  ctx.ranch.oneKeyPreset = '安全';
  calls.length = 0;
  advance(1);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls, []);
  advance(1);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls, []);
  const next = saved.get(friend.uid);
  assert.deepEqual([next.observedAt, next.postAt, next.selectedAnimal], [now, now + 17, 1]);
  assert.deepEqual(JSON.parse(next.signature)[1].map(row => row.slice(3, 6)), [[4, 3, 17], [2, 3, 17]]);

  const restored = new RanchEngine();
  advance(14);
  await restored.runDueFriendPastures(ctx);
  assert.deepEqual(calls, []);
  advance(1);
  await restored.runDueFriendPastures(ctx);
  assert.deepEqual(calls, []);
  assert.deepEqual(JSON.parse(saved.get(friend.uid).signature)[1].map(row => row.slice(3, 6)), [[4, 3, 17], [4, 3, 32]]);
  assert.equal(log.filter(line => line.includes('赶 [动物 31] 生产')).length, 0);
});

test('白名单免帮时对 Animals 缓存只推进选中一栏并保留各栏读取日期', async () => {
  const friend = { ...roster[0] };
  const { ctx, calls, engine, advance } = ranchCycle({
    friendHelp: false, noScrounge: true, mcWhiteNoHelp: true,
  }, [friend]);
  const rows = [
    { at: now + 2, observedAt: now - 1, boughtAt: now - 60, status: 2, next: 3, hungry: false, serial: 1, animalId: 31 },
    { at: now + 17, observedAt: now, boughtAt: now - 60, status: 2, next: 3, hungry: false, serial: 2, animalId: 32 },
  ];
  let snapshot = {
    uid: friend.uid, observedAt: now, animalReadAt: null, feedingGuard: 0, selectedAnimal: 0, farmWakeAttemptAt: 0,
    signature: DESKTOP_RANCH_CACHE_PREFIX + JSON.stringify(rows), feedQuantity: 0,
    postAt: now + 2, stealAt: null, revisitAt: null, revisitUntil: null, animalActivityUntil: null,
  };
  ctx.friendCache = { load: () => [snapshot], save: row => { snapshot = row; }, consume: () => true };
  ctx.whiteList.add(friend.qq);
  advance(1);
  await engine.runDueFriendPastures(ctx);
  advance(1);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls, []);
  const savedRows = JSON.parse(snapshot.signature.slice(DESKTOP_RANCH_CACHE_PREFIX.length));
  assert.deepEqual(savedRows, [{ ...rows[0], at: now + 17, status: 4, next: 3 }, rows[1]]);
  assert.deepEqual([snapshot.observedAt, snapshot.selectedAnimal, snapshot.postAt], [now, 1, now + 17]);
});

test('迟到回访按精确长 UID 的小时和分钟偏移，超过 30 个整日的旧动物有独立边界', () => {
  const candidate = { at: now + 2, boughtAt: now - 30 * 86_400 };
  const expectedUntil = now + 86_400;
  assert.deepEqual(ranchFriendRevisit('80000000000000040', now, candidate),
    { revisitAt: now + 3_600, revisitUntil: expectedUntil });
  assert.deepEqual(ranchFriendRevisit('80000000000000041', now, candidate),
    { revisitAt: now + 7_260, revisitUntil: expectedUntil });
  assert.deepEqual(ranchFriendRevisit('80000000000000040', now, { ...candidate, boughtAt: now - 31 * 86_400 }),
    { revisitAt: null, revisitUntil: null });
  assert.deepEqual(ranchFriendRevisit('80000000000000040', now, { ...candidate, at: now + 9_000, boughtAt: now - 31 * 86_400 }),
    { revisitAt: now + 9_000, revisitUntil: now + 9_000 });
  assert.deepEqual(ranchFriendRevisit('80000000000000040', now, null), { revisitAt: null, revisitUntil: null });
  const savedAnimals = [[1, 31, candidate.boughtAt, 2, 3, 2, null, false, 0]];
  assert.equal(cachedRanchFriendActivityUntil(JSON.stringify(savedAnimals), now, false), expectedUntil);
  assert.equal(cachedRanchFriendActivityUntil(JSON.stringify([5, savedAnimals]), now, false), expectedUntil);
  assert.equal(cachedRanchFriendActivityUntil('[0,[]]', now, false), 0);
  assert.equal(cachedRanchFriendActivityUntil('', now, false), null);
});

test('未来购买时间在越过 31 个整日边界的首个毫秒恢复活跃', () => {
  const boughtAt = now + 32 * 86400;
  const until = boughtAt + 31 * 86400 - 1;
  const observed = { signature: JSON.stringify([5, [[1, 31, boughtAt, 2, 3, 0, 0, false, 0]]]),
    observedAt: now, selectedAnimal: 0, animalActivityUntil: until, revisitUntil: until };
  assert.equal(ranchFriendActiveAt(observed, now, false), true);
  assert.equal(ranchFriendActiveAt(observed, now + 1, false), false);
  assert.equal(ranchFriendActiveAt(observed, now + 86400, false), false);
  assert.equal(ranchFriendActiveAt(observed, now + 86400 + 0.001, false), true);
  assert.equal(ranchFriendActiveAt(observed, now + 86401, false), true);
  assert.equal(ranchFriendActiveAt(observed, until, false), true);
  assert.equal(ranchFriendActiveAt(observed, until + 0.75, false), true);
  assert.equal(ranchFriendActiveAt(observed, until + 1, false), true);
  assert.equal(ranchFriendActiveAt(observed, until + 1.001, false), false);
  assert.equal(ranchFriendRevisit('80000000000000040', now, { at: now, boughtAt }).revisitAt, now + 86400 + 0.001);
  assert.equal(ranchFriendActiveAt({ ...observed, signature: '旧摘要' }, now + 1, false), true);
});

test('恢复旧快照后活跃人数和已排队的迟到回访共同等待未来购买窗口', async () => {
  const [friend] = roster;
  const { ctx, engine, calls, advance } = ranchCycle({ friendPost: false, noScrounge: true }, [friend]);
  const boughtAt = now + 32 * 86400;
  const until = boughtAt + 31 * 86400 - 1;
  let clock = now;
  ctx.friendClockSeconds = () => clock;
  ctx.friendCache = {
    load: () => [{ uid: friend.uid, observedAt: now - 7200, selectedAnimal: 0, postAt: null, stealAt: null,
      feedQuantity: 0, feedingGuard: 0, farmWakeAttemptAt: 0, revisitAt: now, revisitUntil: until, animalActivityUntil: until,
      signature: JSON.stringify([5, [[1, 31, boughtAt, 2, 3, 7198, 0, false, 0]]]) }],
    consume: () => true, save() {}, remove: assert.fail,
  };
  advance(86400);
  clock += 86400;
  assert.equal(engine.activeFriendCount(ctx), 0);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls, []);
  clock += 0.001;
  assert.equal(engine.activeFriendCount(ctx), 1);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls, [['Enter', friend.uid, actor]]);
});

test('活跃判断按首页存下的 Delphi 阶段日期比较，日期相等时仍有效', () => {
  const boughtAt = now - 35 * 86_400;
  const observation = seconds => ({
    signature: JSON.stringify([5, [[1, 31, boughtAt, 2, 3, seconds, 0, false, 0]]]),
    observedAt: now, selectedAnimal: 0, animalActivityUntil: now + seconds, revisitUntil: null,
  });
  assert.equal(ranchFriendActiveAt(observation(1), now + 1, false), true);
  assert.equal(ranchFriendActiveAt(observation(1), now + 1.001, false), false);
  assert.equal(ranchFriendActiveAt(observation(2), now + 1.999, false), true);
  assert.equal(ranchFriendActiveAt(observation(2), now + 2, false), false);
});

test('旧快照的整秒截止值不会提前取消所选动物的迟到回访', () => {
  const [friend] = roster;
  const boughtAt = now - 31 * 86400;
  const observed = {
    uid: friend.uid, observedAt: now - 100_000, selectedAnimal: 0,
    revisitAt: now - 30, revisitUntil: now - 1, animalActivityUntil: now - 1,
    signature: JSON.stringify([5, [[1, 31, boughtAt, 2, 3, 99_000, 0, false, 0]]]),
  };
  assert.equal(ranchFriendRevisitDue(observed, now - 0.25), true);
  assert.equal(ranchFriendActiveAt(observed, now - 0.25, false), true);
  assert.equal(ranchFriendActiveAt(observed, now, false), true);
  assert.equal(ranchFriendRevisitDue(observed, now), true);
  assert.equal(ranchFriendDormancy({ buyTime: boughtAt, status: 6 }, now), false);
  assert.equal(ranchFriendActiveAt(observed, now + 0.001, false), false);
  assert.equal(ranchFriendRevisitDue(observed, now + 0.001), false);
  assert.equal(ranchFriendRevisitDue({ ...observed, revisitAt: null, revisitUntil: null }, now - 0.25), false);

  // For the next second's purchase time, the original double conversion gives exactly 31 days.
  const exact = { ...observed, signature: JSON.stringify([5, [[1, 31, boughtAt + 1, 2, 3, 99_000, 0, false, 0]]]) };
  assert.equal(ranchFriendRevisitDue(exact, now + 0.75), true);
  assert.equal(ranchFriendActiveAt(exact, now + 1, false), false);
  assert.equal(ranchFriendRevisitDue(exact, now + 1), false);
  assert.equal(ranchFriendDormancy({ buyTime: boughtAt + 1, status: 6 }, now + 1), true);
});

test('Animals 未来读取时刻照常恢复，迟到回访按选中行的绝对整分钟差派发并消费', async () => {
  const friend = { ...roster[1], uid: '80000000000000040' };
  for (const [difference, expected] of [[3601, true], [3600, true], [3599, false], [-3599, false], [-3600, false], [-3600.5, true]]) {
    const { ctx, engine, calls } = ranchCycle({ friendPost: false, noScrounge: true }, [friend]);
    const readAt = now + difference;
    const candidate = { at: now - 9000, boughtAt: now - 86400 };
    const clock = ranchFriendRevisit(friend.uid, readAt, candidate, true);
    const claims = [];
    ctx.farmRosterReady = true;
    ctx.friendCache = {
      load: () => [{ ...clock, uid: friend.uid, observedAt: now + 9, selectedAnimal: 0, postAt: null, stealAt: null,
        feedQuantity: 0, feedingGuard: 0, farmWakeAttemptAt: 0, animalActivityUntil: clock.revisitUntil,
        signature: 'desktop-animals:' + JSON.stringify([{ ...candidate, status: 5, next: 5, observedAt: readAt }]) }],
      consume: (_, consumeRevisit) => { claims.push(consumeRevisit); return true; }, save() {}, remove: assert.fail,
    };
    await engine.runDueFriendPastures(ctx);
    assert.deepEqual(calls, expected ? [['Enter', friend.uid, actor]] : []);
    assert.deepEqual(claims, expected ? [true] : []);
  }
});

test('好友牧场在小手周期内独立到期，赶产确认后 15 秒回读，安全档只暂停计时派发', async () => {
  const [friend] = roster;
  const { ctx, state, calls, engine, advance } = ranchCycle({}, [friend]);
  const animal = { serial: 1, cId: 31, buyTime: now - 100, status: 2, statusNext: 3, growTimeNext: 2 };
  state.enter = () => ok({ animal: [animal] });
  await engine.runCycle(ctx);
  assert.deepEqual(calls.map(([name]) => name), ['GetMCHelp', 'Enter']);

  advance(1);
  await engine.runDueFriendPastures(ctx);
  assert.equal(calls.length, 2);
  advance(1);
  state.enter = () => ok({ animal: [{ ...animal, status: 3, statusNext: 4, growTimeNext: 30 }] });
  await Promise.all([engine.runDueFriendPastures(ctx), engine.runDueFriendPastures(ctx)]);
  assert.deepEqual(calls.slice(2), [['Enter', friend.uid, actor], ['Post', friend.uid, actor]]);

  advance(14);
  await engine.runDueFriendPastures(ctx);
  assert.equal(calls.length, 4);
  advance(1);
  ctx.ranch.oneKeyPreset = '安全';
  await engine.runDueFriendPastures(ctx);
  assert.equal(calls.length, 4);
  ctx.ranch.oneKeyPreset = '默认';
  let exposesProducts = true;
  state.enter = () => ok({ animal: [{ ...animal, status: 4, statusNext: 5, totalCome: 3 }],
    stealflag: { '+$1f': exposesProducts ? '4294967299' : 1 } });
  state.steal = () => {
    exposesProducts = false;
    return ok([[31, 2]]);
  };
  await engine.runDueFriendPastures(ctx);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls.slice(4), [['Enter', friend.uid, actor], ['Steal', friend.uid, actor], ['Enter', friend.uid, actor]]);
});

test('普通赶产返回后固定回访所提交的首只动物，业务拒绝仍排 15 秒且继续清理', async () => {
  const [friend] = roster;
  for (const response of [{ code: 0, addExp: 999 }, { code: 1, addExp: 2 }, { code: 0, direction: '目标不在好友列表' }]) {
    const { ctx, state, calls, log, engine, advance } = ranchCycle({}, [friend]);
    const saved = new Map();
    ctx.friendCache = { load: () => [], save: row => saved.set(row.uid, row), consume: () => true, remove: assert.fail };
    const ready = { cId: 31, buyTime: now - 60, status: 3, statusNext: 4 };
    state.enter = () => ok({ code: 1, animalFood: 20, badinfo: [{ num: 1 }], animal: [
      { ...ready, serial: 1, hungry: true }, { ...ready, serial: 2, status: '+$100000003' }, { ...ready, serial: 3 },
    ] });
    state.post = () => ok(response);
    await engine.runCycle(ctx);
    assert.deepEqual(calls.slice(1), [
      ['Enter', friend.uid, actor], ['Post', friend.uid, actor], ['Help', 1, friend.uid, actor, 1, 1],
    ]);
    const prediction = saved.get(friend.uid);
    assert.deepEqual([prediction.postAt, prediction.stealAt, prediction.selectedAnimal], [null, now + 15, 1]);
    assert.deepEqual(JSON.parse(prediction.signature)[1].map(row => row[3]), [3, 4, 3]);
    assert.equal(log.filter(line => line.includes('一键抓取')).length, response.code);

    calls.length = 0;
    state.enter = () => ok({ code: 1, animal: [] });
    advance(14);
    await engine.runDueFriendPastures(ctx);
    assert.deepEqual(calls, []);
    advance(1);
    await engine.runDueFriendPastures(ctx);
    assert.deepEqual(calls, response.direction ? [] : [['Enter', friend.uid, actor]]);
  }
});

test('距成熟不足二十秒才为下一拍设好回访，首次看到已到期的阶段只设标记', async () => {
  const [friend] = roster;
  for (const firstPassRemaining of [20, 19]) {
    const { ctx, state, calls, engine, advance } = ranchCycle({ friendHelp: false, noScrounge: true }, [friend]);
    const animal = { cId: 31, buyTime: now - 60, status: 2, statusNext: 3, growTimeNext: firstPassRemaining };
    state.enter = () => ok({ animal: [animal] });
    await engine.runCycle(ctx);
    await engine.runDueFriendPastures(ctx);
    assert.deepEqual(calls.map(([name]) => name), ['GetMCHelp', 'Enter']);
    state.enter = () => ok({ animal: [] });
    advance(firstPassRemaining);
    await engine.runDueFriendPastures(ctx);
    assert.equal(calls.length, firstPassRemaining === 20 ? 2 : 3);
    advance(1);
    await engine.runDueFriendPastures(ctx);
    assert.deepEqual(calls.map(([name]) => name), ['GetMCHelp', 'Enter', 'Enter']);
  }
});

test('牧场好友计时按 Animals 的 Delphi 整秒值在二十秒边界置位', async () => {
  const friend = { ...roster[0] };
  const { ctx, engine, calls, advance } = ranchCycle({ friendHelp: false, noScrounge: true }, [friend]);
  const at = now + 22;
  ctx.friendCache = {
    load: () => [{
      uid: friend.uid, observedAt: now, animalReadAt: null, selectedAnimal: 0,
      signature: DESKTOP_RANCH_CACHE_PREFIX + JSON.stringify([
        { at, observedAt: now, boughtAt: now - 60, status: 2, next: 3, hungry: false },
      ]),
      postAt: at, stealAt: null, feedQuantity: 0, feedingGuard: 0, farmWakeAttemptAt: 0,
      revisitAt: null, revisitUntil: null, animalActivityUntil: null,
    }],
    consume: () => true, save() {}, remove: assert.fail,
  };
  advance(2);
  await engine.runDueFriendPastures(ctx);
  assert.equal(engine.armedFriendClocks.has(friend.uid), true);
  assert.deepEqual(calls, []);
  advance(20);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls, [['Enter', friend.uid, actor]]);
});

test('已置位的候选受猎人门槛保护，冷启动首次检查仍可提交已到点的迟到回访', async () => {
  const [friend] = roster;
  for (const armBeforeDeadline of [true, false]) {
    const { ctx, calls, engine, advance } = ranchCycle({ isHunter: true, friendHelp: false, noScrounge: true }, [friend]);
    ctx.friendCache = {
      load: () => [{ uid: friend.uid, observedAt: now - 7200, signature: '旧观察', postAt: now, stealAt: null,
        feedQuantity: 0, feedingGuard: 1, revisitAt: now, revisitUntil: now + 120, farmWakeAttemptAt: 0 }],
      save() {}, consume: () => true, remove() {},
    };
    if (armBeforeDeadline) {
      advance(-1);
      await engine.runDueFriendPastures(ctx);
      advance(1);
    }
    await engine.runDueFriendPastures(ctx);
    assert.deepEqual(calls, armBeforeDeadline ? [] : [['Enter', friend.uid, actor]]);
  }
});

test('到期回访未获新快照时当次候选不重派，关闭授权许可后不处理迟到的读取', async () => {
  const [friend] = roster;
  const { ctx, state, calls, engine, advance } = ranchCycle({}, [friend]);
  const animal = { cId: 31, buyTime: now - 60, status: 2, statusNext: 3, growTimeNext: 7 };
  state.enter = () => ok({ animal: [animal] });
  await engine.runCycle(ctx);
  await engine.runDueFriendPastures(ctx);
  advance(7);
  await engine.runDueFriendPastures(ctx);
  advance(7);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls.map(([name]) => name), ['GetMCHelp', 'Enter', 'Enter']);

  state.hand = () => ok({ userFlag: { [friend.uid]: { g: delphiDay } } });
  engine.resetCooldowns();
  await engine.runCycle(ctx);
  await engine.runDueFriendPastures(ctx);
  advance(7);
  const response = Promise.withResolvers();
  state.enter = () => response.promise;
  let active = true;
  const pending = engine.runDueFriendPastures({ ...ctx, active: () => active });
  active = false;
  response.resolve(ok({ animal: [{ ...animal, status: 3 }] }));
  await pending;
  assert.deepEqual(calls.map(([name]) => name), ['GetMCHelp', 'Enter', 'Enter', 'GetMCHelp', 'Enter', 'Enter']);
});

test('阶段读回失败后保留按 UID 排定的迟到回访，到点只读该好友并用确认的新首页重置间隔', async () => {
  const friend = { ...roster[0], uid: '80000000000000040' };
  const { ctx, state, calls, engine, advance } = ranchCycle({ friendHelp: false, noScrounge: true }, [friend]);
  const animal = { cId: 31, buyTime: now - 60, status: 2, statusNext: 3, growTimeNext: 2 };
  state.enter = () => ok({ animal: [animal] });
  await engine.runCycle(ctx);
  await engine.runDueFriendPastures(ctx);
  state.enter = () => error;
  advance(2);
  await engine.runDueFriendPastures(ctx);
  ctx.ranch.friendPost = false;
  advance(3_597);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls.map(([name]) => name), ['GetMCHelp', 'Enter', 'Enter']);

  advance(1);
  state.enter = () => ok({ animal: [{ ...animal, status: 6, statusNext: 6, growTimeNext: 0 }] });
  await Promise.all([engine.runDueFriendPastures(ctx), engine.runDueFriendPastures(ctx)]);
  advance(1);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls.slice(3), [['Enter', friend.uid, actor]]);
  advance(3_600);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls.slice(3), [['Enter', friend.uid, actor], ['Enter', friend.uid, actor]]);
});

test('好友偷取受限期间保留阶段回访候选，360 秒后的读取继续经过当前选项', async () => {
  const [friend] = roster;
  const { ctx, state, calls, engine, advance } = ranchCycle({ friendPost: false, friendHelp: false }, [friend]);
  const animal = { cId: 31, buyTime: now - 60, status: 4, statusNext: 5, growTimeNext: 25, totalCome: 2 };
  state.enter = () => ok({ animal: [animal], stealflag: { 31: 3 } });
  state.steal = () => ({ ...ok({ errorCode: -11006 }), ok: false });
  await engine.runCycle(ctx);
  assert.deepEqual(calls.map(([name]) => name), ['GetMCHelp', 'Enter', 'Steal', 'Enter']);
  advance(359);
  await engine.runDueFriendPastures(ctx);
  assert.equal(calls.length, 4);
  advance(1);
  await engine.runDueFriendPastures(ctx);
  assert.equal(calls.length, 4);
  advance(0.001);
  state.enter = () => ok({ animal: [{ ...animal, totalCome: 0, status: 6, statusNext: 6 }], stealflag: { 31: 1 } });
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls.slice(4), [['Enter', friend.uid, actor]]);
});

test('农场在两整小时后置位休眠牧场好友，牧场复工后独立派发一次', async () => {
  const [dormant, active] = roster;
  const { ctx, state, calls, engine, advance } = ranchCycle({ friendPost: false, friendHelp: false, noScrounge: true }, [dormant, active]);
  const firstObservation = { observedAt: now - 7_199, signature: 'old', postAt: null, stealAt: null, feedQuantity: 0,
    feedingGuard: 0, animalActivityUntil: now - 1, farmWakeAttemptAt: 0, revisitAt: null, revisitUntil: null };
  ctx.friendCache = {
    load: () => [{ ...firstObservation, uid: dormant.uid, signature: '[0,[]]', animalActivityUntil: null },
      { ...firstObservation, uid: active.uid, animalActivityUntil: now + 200 }],
    save() {}, consume: assert.fail, remove: assert.fail,
  };
  const farm = { ...ctx, active: () => farmWorking };
  let farmWorking = true;
  let ranchWorking = true;
  ctx.active = () => ranchWorking;
  const farmReady = () => ({ wake: [dormant.uid, active.uid, '80000000000009999'], inactive: [] });
  engine.applyFarmFriendTiming(farm, farmReady);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls, []);
  advance(2); // Beyond the two-hour boundary even after Delphi date rounding.
  ranchWorking = false;
  engine.applyFarmFriendTiming(farm, farmReady);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls, []);

  farmWorking = false;
  ranchWorking = true;
  state.enter = () => ok({ animal: [] });
  await Promise.all([engine.runDueFriendPastures(ctx), engine.runDueFriendPastures(ctx)]);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls, [['Enter', dormant.uid, actor]]);
});

test('牧场联动唤醒按旧库末行日期的绝对整小时判断，活跃好友跳过', () => {
  const friends = roster.slice(1, 6);
  const dates = [-7200.25, -7199.75, 7199.75, 7200.25, 7201].map(offset => now + offset);
  const { ctx, engine } = ranchCycle({}, friends);
  ctx.friendCache = { load: () => friends.map(({ uid }, i) => ({
    uid, observedAt: Math.floor(dates[i]), selectedAnimal: 0, farmWakeAttemptAt: 0,
    animalActivityUntil: i === 4 ? now + 1 : now - 1, revisitUntil: null,
    signature: 'desktop-animals:' + JSON.stringify([{ observedAt: dates[i], at: now - 10, status: 5, next: 5 }]),
  })) };
  engine.applyFarmFriendTiming(ctx, eligible => {
    assert.deepEqual([...eligible], [friends[0].uid, friends[3].uid]);
    return { wake: [], inactive: [] };
  });
});

test('农场休眠标记只抑制启动补读，按长 UID 匹配且保留后续唤醒', async () => {
  const [dormant, neighbor] = roster;
  const other = { ...neighbor, qq: dormant.qq };
  const { ctx, calls, state, engine, advance } = ranchCycle({ helpScan: false, friendPost: false, friendHelp: false, noScrounge: true }, [dormant, other]);
  ctx.farmRosterReady = true;
  engine.applyFarmFriendTiming(ctx, () => ({ wake: [], inactive: [dormant.uid, String(other.qq)] }));
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls, [['Enter', other.uid, actor]]);
  advance(1);
  state.enter = () => ok({ code: 0, errorType: 'limit' });
  engine.applyFarmFriendTiming(ctx, () => ({ wake: [dormant.uid], inactive: [] }));
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls.at(-1), ['Enter', dormant.uid, actor]);
  advance(1);
  await engine.runDueFriendPastures(ctx);
  assert.equal(calls.length, 2);
  state.enter = () => ok({ code: 1, animal: [] });
  assert.ok(await engine.inspectFriendPasture(ctx, dormant.uid, dormant.nick));
  assert.equal(calls.length, 3);
});

test('农场传播休眠时以当前服务器时间重选缓存动物，饥饿或终态超过 30 个整日才保留标记', async () => {
  const [friend] = roster;
  const { ctx, calls, state, engine, advance } = ranchCycle({ friendPost: false, friendHelp: false }, [friend]);
  const row = { buyTime: now - 31 * 86_400, status: 2 };
  assert.equal(ranchFriendDormancy(row, now), false);
  assert.equal(ranchFriendDormancy({ ...row, hungry: true }, now - 1), false);
  assert.equal(ranchFriendDormancy({ ...row, hungry: true }, now), false);
  assert.equal(ranchFriendDormancy({ ...row, hungry: true }, now + 1), true);
  assert.equal(ranchFriendDormancy({ ...row, status: 6 }, now + 1), true);
  assert.equal(ranchFriendDormancy(undefined, now), undefined);
  const saved = new Map();
  ctx.friendCache = { load: () => [], save: (value) => saved.set(value.uid, value) };
  state.enter = () => ok({ animalFood: 20, animal: [
    { ...row, serial: 1, cId: 31, statusNext: 2, growTimeNext: 2 },
    { ...row, serial: 2, cId: 32, status: 4, statusNext: 5, growTimeNext: 20 },
  ] });
  await engine.runCycle(ctx);
  assert.deepEqual([saved.get(friend.uid).selectedAnimal, saved.get(friend.uid).postAt], [0, now + 2]);
  calls.length = 0;
  advance(3);
  engine.applyFarmFriendTiming(ctx, () => ({ wake: [], inactive: [friend.uid] }));
  const next = saved.get(friend.uid);
  assert.deepEqual([next.observedAt, next.selectedAnimal, next.postAt, next.stealAt], [now, 1, null, now + 20]);
  assert.deepEqual(calls, []);
});

test('牧场小手发送全名单，冷启动访问合格的第十一位之后，已有快照只选更新的好友', async () => {
  const { ctx, state, calls, engine, advance } = ranchCycle({ lowLevel: true, lowLevelValue: 2 });
  await engine.runCycle(ctx);
  const query = ['GetMCHelp', { uidlist: roster.map(({ uid }) => uid).join(','), optflag: 1, expflag: 0 }];
  assert.deepEqual(calls[0], query);
  assert.deepEqual(calls.slice(1), roster.slice(1).reverse().map(({ uid }) => ['Enter', uid, actor]));

  calls.length = 0;
  advance(60);
  engine.resetCooldowns();
  const [poop, mosquito, product, post, skip] = roster.slice(1);
  ctx.whiteList.add(skip.qq);
  state.hand = () => ok({ userFlag: {
    [poop.uid]: { b: String(now + 1) }, [mosquito.uid]: { p: now + 1 },
    [product.uid]: { t: now + 1 }, [post.uid]: { g: delphiDay }, [skip.uid]: { b: now + 1, t: now + 1 },
    [roster[0].uid]: { p: now + 1 }, [roster[12].uid]: { t: now },
    '80000000000099999': { b: now + 1 },
  } });
  let exposesProducts = true;
  state.steal = () => {
    exposesProducts = false;
    return ok([[31, 2]]);
  };
  state.enter = (uid) => ok({
    animal: uid === product.uid ? [{ cId: 31, buyTime: now - 60, totalCome: 5, status: 2 }]
      : uid === post.uid ? [{ cId: 32, buyTime: now - 60, status: 3 }, { cId: 33, buyTime: now - 60, status: 3 }] : [],
    stealflag: uid === product.uid && exposesProducts ? { 31: 3 } : {},
    badinfo: uid === poop.uid ? [{ num: 0 }, { num: 1 }] : uid === mosquito.uid ? [{ num: 1 }] : [],
  });
  await engine.runCycle(ctx);
  assert.deepEqual(calls, [
    query,
    ['Enter', post.uid, actor], ['Post', post.uid, actor],
    ['Enter', product.uid, actor], ['Steal', product.uid, actor], ['Enter', product.uid, actor],
    ['Enter', mosquito.uid, actor], ['Help', 1, mosquito.uid, actor, 1, 1],
    ['Enter', poop.uid, actor], ['Help', 2, poop.uid, actor, 0, 1],
  ]);
});

test('四名好友的打蚊回包在零经验时计入上限，收便便独立且满产选项控制赶产', async (t) => {
  t.mock.method(globalThis, 'setTimeout', (callback) => setImmediate(callback));
  const targets = roster.slice(0, 9);
  const { ctx, state, calls, log, engine, advance } = ranchCycle({ fullPost: false, noScrounge: true }, targets);
  await engine.runCycle(ctx);
  calls.length = 0;
  advance(10);
  engine.resetCooldowns();
  const post = targets[0];
  const poop = targets.at(-1);
  const mosquito = targets.slice(1, -1).reverse();
  state.hand = () => ok({ userFlag: Object.fromEntries([
    ...mosquito.map(({ uid }) => [uid, { p: now + 1 }]), [post.uid, { g: delphiDay }], [poop.uid, { b: now + 1 }],
  ]) });
  state.enter = (uid) => ok({
    animal: uid === post.uid ? [{ serial: 98, buyTime: now - 60, status: 3 }] : [],
    badinfo: uid === post.uid ? [] : uid === poop.uid ? [{ num: 0 }, { num: 1 }] : [{ num: 1 }],
  });
  state.help = (type, uid) => {
    if (type === 2) return ok({ num: 1, repNum: 1 });
    return { ...ok({ ecode: -7, num: 1, addExp: uid === mosquito[1].uid ? 1 : 0 }), ok: false };
  };
  await engine.runCycle(ctx);
  assert.deepEqual(calls.filter(([name]) => name === 'Help' || name === 'Post'), [
    ['Help', 2, poop.uid, actor, 0, 1], ...mosquito.slice(0, 6).map(({ uid }) => ['Help', 1, uid, actor, 1, 1]),
  ]);
  assert.equal(log.filter((entry) => entry === '今日打蚊子已达上限').length, 1);

  calls.length = 0;
  ctx.ranch.fullPost = true;
  ctx.ranch.oneKeyPreset = '安全';
  engine.resetCooldowns();
  await engine.runCycle(ctx);
  assert.deepEqual(calls.slice(1), [['Enter', post.uid, actor], ['Post', post.uid, actor]]);
});

test('打蚊请求跨午夜返回时从新日计数，清便便保留此前三个好友', async () => {
  const friends = roster.slice(0, 7);
  const { ctx, engine, state, calls } = ranchCycle({ friendPost: false, noScrounge: true }, friends);
  let clock = Date.parse('2031-02-03T23:59:59+08:00') / 1000;
  ctx.nowSec = () => clock;
  const limits = [];
  ctx.saveHelpLimits = row => limits.push(row);
  state.enter = () => ok({ animal: [], badinfo: [{ num: 1 }, { num: 1 }] });
  state.help = (type, uid) => {
    if (type === 1 && uid === friends[3].uid) clock++;
    return ok({ num: 1, addExp: 0, repNum: 0 });
  };
  for (const fr of friends) await engine.refreshAfterManualFeed(ctx, fr, true);
  assert.deepEqual(limits, [
    { uid: actor, day: '2031-02-04', mosquitoFull: false, poopFull: true },
    { uid: actor, day: '2031-02-04', mosquitoFull: true, poopFull: true },
  ]);
  assert.deepEqual(calls.filter(([action, type]) => action === 'Help' && type === 1).map(row => row[2]), friends.map(fr => fr.uid));
  assert.deepEqual(calls.filter(([action, type]) => action === 'Help' && type === 2).map(row => row[2]), friends.slice(0, 4).map(fr => fr.uid));
});

test('好友列表异常同时检查提示文本与完整的整数业务码', () => {
  const direction = '目标不在好友列表';
  for (const code of [undefined, null, 0, '+$0', 0.5]) assert.equal(ranchReplyPausesFriendRead(ok({ direction, code })), true);
  for (const code of [1, '4294967296', -1]) assert.equal(ranchReplyPausesFriendRead(ok({ direction, code })), false);
  assert.equal(ranchReplyPausesFriendRead(ok({ code: 0, direction: '稍后再试' })), false);
});

test('清理回包的好友列表异常保留已读记录并发完当批槽位，跨日可重新读取', async () => {
  const [first, other] = roster;
  const { ctx, state, calls, log, engine, advance } = ranchCycle({ friendPost: false, noScrounge: true }, [first, other]);
  const saved = new Map();
  ctx.friendCache = { load: () => [], save: (value) => saved.set(value.uid, value), remove: () => assert.fail('应保留已有观察') };
  state.hand = () => ok({ userFlag: { [first.uid]: { p: now + 1 }, [other.uid]: { p: now + 1 } } });
  state.enter = (uid) => ok({ animal: [], badinfo: uid === first.uid ? [{ num: 4 }, { num: 2 }] : [{ num: 1 }] });
  state.help = (type, uid, pos) => {
    if (type === 2) return ok({ num: 1, repNum: 1 });
    if (uid === first.uid && pos === 1) return { ...ok({ direction: '目标不在好友列表' }), ok: false };
    return ok({ num: 1, addExp: 1 });
  };
  await engine.runCycle(ctx);
  assert.deepEqual(calls.filter(([name]) => name === 'Help'), [
    ['Help', 1, other.uid, actor, 1, 1],
    ['Help', 1, first.uid, actor, 1, 2], ['Help', 1, first.uid, actor, 2, 2],
    ['Help', 2, first.uid, actor, 0, 1], ['Help', 2, first.uid, actor, 1, 1],
  ]);
  assert.ok(saved.has(first.uid));
  assert.equal(log.filter((value) => value.includes('牧场清理提示好友列表异常')).length, 1);
  assert.equal(await engine.readFriendPasture(ctx, first.uid, first.nick), undefined);
  calls.length = 0;
  engine.resetCooldowns();
  await engine.runCycle(ctx);
  assert.deepEqual(calls.filter(([name]) => name === 'Enter'), [['Enter', other.uid, actor]]);
  advance(86400);
  assert.ok(await engine.readFriendPasture(ctx, first.uid, first.nick));
});

test('badinfo 按数组位置计数，蚊子 1 到 6 分槽，便便从 0 开始逐份提交', () => {
  assert.deepEqual(readRanchBadInfo([{ num: '5' }, { num: 2 }]), { mosquito: 5, poop: 2 });
  assert.deepEqual(readRanchBadInfo([null, { num: -1 }]), { mosquito: 0, poop: 0 });
  assert.deepEqual(readRanchBadInfo([{ num: 4294967295 }, { num: 4294967296 }]), { mosquito: 0, poop: 0 });
  assert.deepEqual(readRanchBadInfo([{ num: 2.5 }, { num: 1.5 }]), { mosquito: 2, poop: 2 });
  const previous = { mosquito: 4, poop: 2 };
  for (const incomplete of [null, {}, []]) assert.deepEqual(readRanchBadInfo(incomplete, previous), previous);
  assert.deepEqual(readRanchBadInfo(undefined, previous), { mosquito: 0, poop: 0 });
  assert.deepEqual(readRanchBadInfo([{ num: 1 }], previous), { mosquito: 1, poop: 2 });
  assert.deepEqual(readRanchBadInfo([null], previous), { mosquito: 0, poop: 2 });
  assert.deepEqual(Array.from({ length: 8 }, (_, count) => [...ranchHelpSlots(1, count)]), [
    [], [[1, 1]], [[1, 2]], [[1, 2], [2, 1]], [[1, 2], [2, 2]], [[1, 3], [2, 2]], [[1, 3], [2, 3]], [],
  ]);
  assert.deepEqual([...ranchHelpSlots(2, 3)], [[0, 1], [1, 1], [2, 1]]);
});

test('好友部分 badinfo 按位置更新，清理完成后不会从空数组恢复已消费的计数', async () => {
  const friend = { ...roster[0] };
  const { ctx, state, calls, engine } = ranchCycle({ friendHelp: true, friendPost: false, noScrounge: true }, [friend]);
  const home = { serverTime: { time: now }, animal: [] };
  const inspect = async fields => {
    state.enter = () => ok({ ...home, ...fields });
    await engine.inspectFriendPasture(ctx, friend.uid, friend.nick);
  };
  const counts = () => engine.friendCleanupCounts(friend.uid);
  await inspect({ badinfo: [{ num: 3 }, { num: 2 }] });
  await inspect({ badinfo: null });
  assert.deepEqual(counts(), { mosquito: 3, poop: 2 });
  await inspect({ badinfo: [null] });
  assert.deepEqual(counts(), { mosquito: 0, poop: 2 });

  state.enter = () => ok({ ...home, badinfo: [] });
  calls.length = 0;
  await engine.refreshAfterManualFeed(ctx, friend, true);
  assert.deepEqual(calls, [['Enter', friend.uid, actor], ['Help', 2, friend.uid, actor, 0, 1], ['Help', 2, friend.uid, actor, 1, 1]]);
  assert.deepEqual(counts(), { mosquito: 0, poop: 0 });
  calls.length = 0;
  await engine.refreshAfterManualFeed(ctx, friend, true);
  assert.deepEqual(calls, [['Enter', friend.uid, actor]]);

  await inspect({ badinfo: [{ num: 3 }, { num: 2 }] });
  await inspect({});
  assert.deepEqual(counts(), { mosquito: 0, poop: 0 });
});

test('自家首页只更新蚊子数时沿用上次便便计数，清理后两项都清零', async () => {
  const { ctx, calls, engine } = ranchCycle({ myHelp: true, helpScan: false }, []);
  engine.rememberOwnHome({ animal: [], badinfo: [{ num: 1 }, { num: 2 }] }, now);
  ctx.rawEnter = { animal: [], badinfo: [{ num: 3 }] };
  engine.rememberOwnHome(ctx.rawEnter, now + 1);
  await engine.runCycle(ctx, { ownOnly: true });
  assert.deepEqual(calls.filter(([name]) => name === 'Help'), [
    ['Help', 1, actor, actor, 1, 2], ['Help', 1, actor, actor, 2, 1],
    ['Help', 2, actor, actor, 0, 1], ['Help', 2, actor, actor, 1, 1],
  ]);
  calls.length = 0;
  ctx.rawEnter = { animal: [], badinfo: [] };
  await engine.runCycle(ctx, { ownOnly: true });
  assert.equal(calls.some(([name]) => name === 'Help'), false);
});

test('从旧设置分别启停自家清理与赶产', async () => {
  for (const [help, post, clean, produce] of [[0, '', false, false], ['0', 0, true, false],
    [null, 'false', false, true], [1, true, true, true]]) {
    const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({ MyMCHelp: help, MyPost: post })));
    const { ctx, calls, engine } = ranchCycle({ helpScan: false, myHelp: !clean, myPost: !produce, ...ranchOptions }, []);
    ctx.rawEnter = { animal: [{ cId: 31, serial: 12, status: 3, buyTime: now - 1 }],
      badinfo: [{ num: 1 }, { num: 1 }] };
    await engine.runCycle(ctx);
    assert.deepEqual(calls.filter(([name]) => name === 'Help').map(([, type]) => type), clean ? [1, 2] : []);
    assert.equal(calls.filter(([name]) => name === 'Post').length, Number(produce));
  }
});

test('自家打蚊期间恢复清便上限，同轮进入清便分支时读取新标记', async () => {
  const { ctx, calls, state, engine } = ranchCycle({ myHelp: true, helpScan: false }, []);
  ctx.rawEnter = { animal: [], badinfo: [{ num: 3 }, { num: 2 }] };
  let imported;
  ctx.loadHelpLimits = () => imported;
  state.help = () => {
    imported = { uid: actor, day: experienceDay(now), mosquitoFull: true, poopFull: true };
    return ok({ num: 1, addExp: 1 });
  };
  await engine.runCycle(ctx);
  assert.deepEqual(calls.filter(([name]) => name === 'Help'), [
    ['Help', 1, actor, actor, 1, 2], ['Help', 1, actor, actor, 2, 1],
  ]);
});

test('自家按相同槽位先打蚊再收便便，并按 addExp 与 repNum 记奖励', async () => {
  const { ctx, calls, log, engine, state } = ranchCycle({ myHelp: true, helpScan: false }, []);
  ctx.rawEnter = { animal: [], badinfo: [{ num: '+$100000003' }, { num: 4294967298 }] };
  state.help = (type, _uid, pos) => type === 1 ? ok({ num: 4294967296 + pos, addExp: '+$2' })
    : ok({ num: 1, repNum: pos ? 143165576 : 4294967298 });
  assert.equal(await engine.runCycle(ctx), true);
  const clean = calls.filter(([name]) => name === 'Help');
  assert.deepEqual(clean, [
    ['Help', 1, actor, actor, 1, 2], ['Help', 1, actor, actor, 2, 1],
    ['Help', 2, actor, actor, 0, 1], ['Help', 2, actor, actor, 1, 1],
  ]);
  assert.ok(log.includes('我的牧场打蚊子 2 只，经验 +2'));
  assert.ok(log.includes('我的牧场收便便 2 份，金币 +60'));
  assert.equal(log.filter(line => line.includes('份，金币')).length, 1);
  await engine.runCycle(ctx);
  assert.deepEqual(calls.filter(([name]) => name === 'Help'), clean);
});

test('收便便得到 repNum 奖励或回包 num 为零时清空已累计的好友', async () => {
  const friends = roster.slice(0, 9).reverse();
  const { ctx, calls, log, engine, state } = ranchCycle({ friendPost: false, noScrounge: true }, friends);
  state.enter = () => ok({ badinfo: [{ num: 0 }, { num: 1 }] });
  state.help = (_type, uid) => ok({
    num: uid === friends[3].uid ? 0 : '4294967296',
    repNum: uid === friends[1].uid ? 2 : '4294967296',
    addExp: 0,
  });
  await engine.runCycle(ctx);
  assert.deepEqual(calls.filter(([name]) => name === 'Help').map(([, , uid]) => uid), friends.slice(0, 8).map(({ uid }) => uid));
  assert.ok(log.includes(`【${friends[1].nick}】的牧场收便便 2 份，金币 +60`));
  assert.equal(log.filter((entry) => entry === '今日收集便便已达上限').length, 1);
});

test('两种清理 CGI 共用 cgi_help_pasture 并编码独立的操作账号和目标 UID', async () => {
  const uid = roster[0].uid;
  const requests = [];
  const cgi = new CgiClient({ now: () => now * 1000, gtk: () => '', async fetch(url, init) {
    assert.ok(new URL(url).pathname.endsWith('/cgi_help_pasture'));
    const fields = Object.fromEntries(new URLSearchParams(init.body));
    delete fields.farmTime;
    requests.push(fields);
    return new Response('{"num":1}');
  } });
  cgi.setPacing(false);
  await cgi.mcHelpPasture(1, uid, actor, 2, 3);
  await cgi.mcHelpPasture(2, actor, actor, 0, 1);
  assert.deepEqual(requests, [
    { appid: '358', uId: uid, uIdx: actor, type: '1', pos: '2', num: '3' },
    { appid: '358', uId: actor, uIdx: actor, type: '2', pos: '0', num: '1' },
  ]);
});

test('牧场清理重试无法读取的回包，英文错误串只作为普通业务数据', async () => {
  const uid = roster[0].uid;
  const bodies = [];
  const replies = [
    'NOT FOUND KEY ErrNotFriend',
    'NOT_FOUND_KEY_ErrNotFriend',
    '',
    '{"ecode":-7,"num":1,"addExp":3,"direction":"NOT_FOUND_KEY_ErrNotFriend"}',
  ];
  const cgi = new CgiClient({ now: () => now * 1000, gtk: () => '', async fetch(_url, init) {
    bodies.push(init.body);
    return new Response(replies.shift());
  } });
  cgi.setPacing(false);
  const reply = await cgi.mcHelpPasture(1, uid, actor, 2, 3);
  assert.deepEqual(bodies, Array(4).fill(bodies[0]));
  assert.equal(reply.attempts, 4);
  assert.equal(reply.ok, false);
  assert.equal(reply.notFriend, undefined);
  assert.deepEqual(reply.data, { ecode: -7, num: 1, addExp: 3, direction: 'NOT_FOUND_KEY_ErrNotFriend' });
});

test('无奖励清理按完整 UID 去重，自家回执不清空也不增加好友计数', () => {
  const { ctx, engine, log } = ranchCycle();
  const [first, second, third, fourth] = roster;
  for (const uid of [first.uid, '0' + first.uid, second.uid, third.uid, '0' + actor]) {
    engine.recordFriendHelp(ctx, 1, uid, true, 0);
  }
  assert.equal(log.length, 0);
  engine.recordFriendHelp(ctx, 1, actor, true, 2);
  engine.recordFriendHelp(ctx, 1, fourth.uid, true, 0);
  assert.deepEqual(log, ['今日打蚊子已达上限']);
});

test('多槽位同一好友只计一次，第四位当批发完，同日重建工作器后自家也受限且换日恢复', async () => {
  const acct = upsertAccount('910001', '牧场上限测试', 0, '', actor);
  const other = upsertAccount('910009', '另一账号', 0, '', '80000000000000009');
  const { ctx, state, calls, advance } = ranchCycle({ myHelp: true, friendPost: false, noScrounge: true }, roster.slice(0, 5));
  ctx.cgi.setPacing = () => {};
  const make = (row, friends) => {
    const worker = new AccountWorker(row.id, {
      qq: row.qq, uId: row.uid, nickname: row.nickname, loggedIn: true, authExpired: false,
      now: () => ctx.nowSec() * 1000, authMode: () => 'oauth',
    }, ctx.cgi, ctx.gamedata, { push() {} }, FARM_DEFAULTS, ctx.ranch, ctx.global);
    worker.cachedFriends = friends;
    worker.workGate = () => () => true;
    return worker;
  };
  state.enter = () => ok({ badinfo: [{ num: 3 }, { num: 2 }] });
  state.help = (type) => ok(type === 1 ? { num: 1, addExp: 0 } : { num: 1, repNum: 0, addExp: 9 });
  await make(acct, ctx.friends).checkRanchFriendClock();
  assert.deepEqual(calls.filter(([name]) => name === 'Help'), [...ctx.friends].reverse().slice(0, 4).flatMap(({ uid }) => [
    ['Help', 1, uid, actor, 1, 2], ['Help', 1, uid, actor, 2, 1],
    ['Help', 2, uid, actor, 0, 1], ['Help', 2, uid, actor, 1, 1],
  ]));
  const defaults = { uid: '', day: '', mosquitoFull: false, poopFull: false };
  const stored = loadOptions(acct.id, 'ranchHelpLimits', defaults);
  assert.equal(stored.uid, actor);
  assert.equal(stored.mosquitoFull, true);
  assert.equal(stored.poopFull, true);
  assert.deepEqual(loadOptions(other.id, 'ranchHelpLimits', defaults), defaults);

  calls.length = 0;
  const restarted = make(acct, []);
  restarted.lastRawEnter = { badinfo: [{ num: 1 }, { num: 1 }] };
  await restarted.runDomainCycle('ranch');
  assert.deepEqual(calls.filter(([name]) => name === 'Help'), []);
  const separate = make(other, []);
  separate.lastRawEnter = restarted.lastRawEnter;
  await separate.runDomainCycle('ranch');
  assert.deepEqual(calls.filter(([name]) => name === 'Help'), [
    ['Help', 1, other.uid, other.uid, 1, 1], ['Help', 2, other.uid, other.uid, 0, 1],
  ]);

  calls.length = 0;
  advance(86400);
  restarted.lastRawEnter = { badinfo: [{ num: 1 }, { num: 1 }] };
  await restarted.runDomainCycle('ranch');
  assert.deepEqual(calls.filter(([name]) => name === 'Help'), [
    ['Help', 1, actor, actor, 1, 1], ['Help', 2, actor, actor, 0, 1],
  ]);
});

test('首次注册恢复原版帮忙限额后，自家牧场仍可执行另一类清理，次日恢复两类', async () => {
  const setup = [
    { qq: '920104', helpLimits: { mosquitoFull: true, poopFull: false }, allowed: 2 },
    { qq: '920105', helpLimits: { mosquitoFull: false, poopFull: true }, allowed: 1 },
  ];
  for (const { qq, helpLimits, allowed } of setup) {
    const account = upsertAccount(qq, '原版限额', 0, '', actor, '', undefined, [{
      domain: 'ranch', day: experienceDay(now), totals: RANCH_DAILY_TOTALS, helpLimits,
    }]);
    const { ctx, calls, advance } = ranchCycle({ myHelp: true, friendPost: false, noScrounge: true }, []);
    ctx.cgi.setPacing = () => {};
    const worker = new AccountWorker(account.id, {
      qq, uId: actor, nickname: account.nickname, loggedIn: true, authExpired: false,
      now: () => ctx.nowSec() * 1000, authMode: () => 'oauth',
    }, ctx.cgi, ctx.gamedata, { push() {} }, FARM_DEFAULTS, ctx.ranch, ctx.global);
    worker.cachedFriends = [];
    worker.workGate = () => () => true;
    worker.lastRawEnter = { badinfo: [{ num: 1 }, { num: 1 }] };
    await worker.runDomainCycle('ranch');
    assert.deepEqual(calls.filter(([name]) => name === 'Help').map(([, type]) => type), [allowed]);
    calls.length = 0;
    advance(86_400);
    worker.lastRawEnter = { badinfo: [{ num: 1 }, { num: 1 }] };
    await worker.runDomainCycle('ranch');
    assert.deepEqual(calls.filter(([name]) => name === 'Help').map(([, type]) => type), [1, 2]);
  }
});

test('小手授权过期停止读好友牧场，畸形回包保留已有快照', async () => {
  const { ctx, state, calls, log, engine } = ranchCycle({}, roster.slice(0, 1));
  await engine.runCycle(ctx);
  calls.length = 0;
  state.hand = () => ok({ userFlag: [] });
  engine.resetCooldowns();
  await engine.runCycle(ctx);
  assert.deepEqual(calls.map(([name]) => name), ['GetMCHelp']);

  state.hand = () => ({ ...error, authExpired: true, message: '授权已过期' });
  engine.resetCooldowns();
  assert.equal(await engine.runCycle(ctx), false);
  assert.equal(log.at(-1), '授权已过期');
  assert.deepEqual(calls.map(([name]) => name), ['GetMCHelp', 'GetMCHelp']);
});

test('stealflag 只允许标记为 3 且有剩余产量的物种，猎人和金钻规则按原版字段', () => {
  const animals = parseAnimals('<root><animal id="31" name="普通" house="棚"/><animal id="32" name="金钻" house="金钻窝"/></root>');
  const catalog = (id) => animals.find((animal) => animal.id === id);
  const home = { stealflag: { 31: '3', 32: 3 }, guard: { striketime: '1' }, parade: { p: 0 } };
  const ordinary = { cId: 31, status: 2, totalCome: '5', buyTime: now };
  assert.equal(canStealPastureProducts(home, [ordinary], false, catalog), true);
  assert.equal(canStealPastureProducts(home, [ordinary], true, catalog), false);
  assert.equal(canStealPastureProducts({ ...home, guard: { striketime: '$100000000' } }, [ordinary], true, catalog), true);
  assert.equal(canStealPastureProducts({ ...home, guard: { striketime: '$100000001' } }, [ordinary], true, catalog), false);
  assert.equal(canStealPastureProducts(home, [{ ...ordinary, cId: 32 }], false, catalog), false);
  assert.equal(canStealPastureProducts(home, [{ ...ordinary, totalCome: 0, status: 5 }], false, catalog), false);
  assert.equal(canStealPastureProducts(home, [{ ...ordinary, buyTime: 0 }], false, catalog), false);
  assert.equal(canStealPastureProducts(home, [{ ...ordinary, buyTime: undefined }], false, catalog), false);
  assert.equal(canStealPastureProducts(home, [{ ...ordinary, buyTime: null }], false, catalog), false);
  assert.equal(canStealPastureProducts({ stealflag: { 31: 1 } }, [ordinary], false, catalog), false);
  assert.deepEqual(readPastureSteal(ok([[31, '5'], [-31, '不能偷取'], [32, 0], { id: 31, num: 1 }])), [{ id: 31, count: 5 }, { id: 32, count: 0 }]);
  assert.deepEqual(readPastureSteal(ok({ code: 1 })), []);
});

test('好友副产品回执按低 32 位取物种与正数量，原始长整数不丢位', async () => {
  const client = new CgiClient({ now: Date.now, gtk: () => '', uId: actor,
    fetch: async () => new Response('[[9007199254741023,9007199254740995],["+$20",2.5],[4294967295,"拒绝"],[31,4294967296]]') });
  const reply = await client.mcStealPasture(roster[0].uid, actor);
  const errors = [];
  assert.deepEqual(readPastureSteal(reply, message => errors.push(message)), [{id:31,count:3},{id:32,count:2},{id:31,count:0}]);
  assert.deepEqual(errors, ['拒绝']);
});

test('好友副产品收取沿用缺键前的猎人拦截时间，显式清空后才提交', async () => {
  const friend = { ...roster[0] };
  const { ctx, state, calls, engine } = ranchCycle({ isHunter: true, friendPost: false }, [friend]);
  const ripe = { animal: [{ cId: 31, status: 4, buyTime: now, totalCome: 2 }], stealflag: { 31: 3 } };
  state.enter = () => ok({ ...ripe, guard: { striketime: -1, name: '' } });
  await engine.inspectFriendPasture(ctx, friend.uid, friend.nick);
  state.enter = () => ok(ripe);
  await engine.refreshAfterManualFeed(ctx, friend, true);
  assert.deepEqual(calls.map(([name]) => name), ['Enter', 'Enter']);
  state.enter = () => ok({ ...ripe, guard: null });
  state.steal = () => {
    state.enter = () => ok({ animal: [] });
    return ok([[31, 2]]);
  };
  await engine.refreshAfterManualFeed(ctx, friend, true);
  assert.deepEqual(calls.slice(2).map(([name]) => name), ['Enter', 'Steal', 'Enter']);
});

test('好友首页中缺少购买时间的空栏不会触发赶产、偷取或回读', async () => {
  const [friend] = roster;
  const { ctx, state, calls, engine } = ranchCycle({}, [friend]);
  const ghost = { cId: 31, serial: 1, status: 3, totalCome: 8 };
  const home = { animal: [ghost, { ...ghost, serial: 2, buyTime: 0 }], stealflag: { 31: 3 } };
  let visited = false;
  state.enter = () => {
    const reply = visited ? { animal: [] } : home;
    visited = true;
    return ok(reply);
  };
  assert.equal(await engine.refreshAfterManualFeed(ctx, friend, true), home);
  assert.deepEqual(calls, [['Enter', friend.uid, actor]]);
});

test('好友牧场先偷产物再赶产，零产量也在一秒后重读且首页处理不直接补草', async () => {
  const [friend] = roster;
  const { ctx, state, calls, log, engine } = ranchCycle({ autoFeed: true }, [friend]);
  let enteredAt;
  let stealAt;
  state.enter = () => {
    if (stealAt !== undefined) enteredAt = performance.now();
    return ok({
      animalFood: 8,
      animal: [
        { cId: 31, status: 3, hungry: true, totalCome: 2, buyTime: now },
        { cId: 31, status: stealAt === undefined ? 3 : 4, hungry: false, totalCome: 3, buyTime: now },
        { cId: 31, status: stealAt === undefined ? 3 : 4, hungry: false, totalCome: 3, buyTime: now },
      ],
      stealflag: { 31: stealAt === undefined ? 3 : 1 }, guard: { striketime: 0 },
    });
  };
  state.steal = () => {
    stealAt = performance.now();
    return ok([[31, 0], [-1, '副产品已被收取'], [-2, '你在等待，你在等待']]);
  };
  assert.equal(await engine.runCycle(ctx), true);
  assert.deepEqual(calls.slice(1), [
    ['Enter', friend.uid, actor], ['Steal', friend.uid, actor], ['Post', friend.uid, actor],
    ['Enter', friend.uid, actor],
  ]);
  assert.ok(enteredAt - stealAt >= 990, `在 ${enteredAt - stealAt} 毫秒后回读`);
  assert.ok(log.includes(`在 【${friend.nick}】 的牧场抓取 [] ×0`));
  assert.ok(log.includes('副产品已被收取'));
  assert.ok(log.includes(`在 【${friend.nick}】 的牧场等待，在 【${friend.nick}】 的牧场等待`));
  assert.ok(log.some((entry) => /赶产 1 次，偷取 0 次/.test(entry)));
  assert.ok(log.some((entry) => entry.endsWith('赶 [动物 31] 生产')));
  assert.ok(log.every((entry) => !entry.includes('添加牧草')));
});

test('同一好友连续回读时缺 guard 保留补草限制，显式 null 才清除', async () => {
  const friend = { ...roster[0] };
  const { ctx, state, engine } = ranchCycle({ isHunter: true }, [friend]);
  for (const [fields, expected] of [[{guard:{name:'猎人',striketime:7}}, 1], [{}, 1], [{guard:null}, 0]]) {
    state.enter = () => ok({ animal: [], ...fields });
    await engine.inspectFriendPasture(ctx, friend.uid, friend.nick);
    assert.equal(engine.friendObservations.get(friend.uid)?.feedingGuard, expected);
  }
});

test('好友首页的 animal 为 null 时用保留的实时动物收取和赶产，空数组清除旧行', async () => {
  const [friend] = roster;
  const { ctx, state, engine, calls, advance } = ranchCycle({ friendHelp: false }, [friend]);
  const serverTime = { time: now };
  const animal = { cId: 31, buyTime: now - 60, status: 3, statusNext: 4 };
  state.enter = () => ok({ serverTime, animalFood: 10, animal: [
    { ...animal, serial: 1, hungry: true }, { ...animal, serial: 2 },
    { ...animal, serial: 3, cId: 32, status: 4, totalCome: 2 },
  ] });
  await engine.inspectFriendPasture(ctx, friend.uid, friend.nick);
  advance(10);
  state.enter = () => ok({ serverTime, animalFood: 10, animal: null, stealflag: { 32: 3 } });
  state.steal = () => {
    state.enter = () => ok({ serverTime, animalFood: 10 });
    return ok([[32, 2]]);
  };
  state.post = () => ok({ code: 0 });
  calls.length = 0;
  await engine.refreshAfterManualFeed(ctx, friend, true);
  assert.deepEqual(calls, [
    ['Enter', friend.uid, actor], ['Steal', friend.uid, actor], ['Post', friend.uid, actor], ['Enter', friend.uid, actor],
  ]);
  const posted = engine.friendObservations.get(friend.uid);
  assert.deepEqual([posted.selectedAnimal, posted.animalReadAt, posted.stealAt], [1, now, now + 25]);
  assert.deepEqual(JSON.parse(posted.signature)[1].map(row => row.slice(3, 5)), [[3, 4], [4, 3], [4, 4]]);

  calls.length = 0;
  state.enter = () => ok({ serverTime, animalFood: 10, stealflag: { 32: 3 }, animal: [] });
  await engine.refreshAfterManualFeed(ctx, friend, true);
  assert.deepEqual(calls, [['Enter', friend.uid, actor]]);
  assert.equal(engine.friendObservations.get(friend.uid).selectedAnimal, null);
});

test('好友首页的 animal 为对象时可赶产从 Animals 恢复的栏位', async () => {
  const [friend] = roster;
  const { ctx, state, engine, calls } = ranchCycle({ friendHelp: false }, [friend]);
  const account = upsertAccount('910217', '部分首页赶产', 0, '', actor);
  const stamp = value => new Date((value + 8 * 3600) * 1000).toISOString().slice(0, 23);
  const row = { uId: friend.uid, sId: 10200000, AnimalID: 100041, NowStatus: 3, NextStatus: 4,
    HouseType: true, HarvestTime: stamp(now - 3), UpdateTime: stamp(now - 60.25) };
  const imported = importDesktopAnimals(account.id, actor, [row, { ...row, sId: 10300000, AnimalID: 42 }], false, now);
  assert.equal(imported.imported, 1);
  ctx.friendCache = {
    load: () => loadRanchFriendObservations(account.id, actor),
    save: value => saveRanchFriendObservation(account.id, actor, value),
  };
  state.enter = () => ok({ serverTime: { time: now }, animalFood: 8, animal: {}, stealflag: { 42: 3 } });
  state.post = () => ok({ code: 0 });
  await engine.refreshAfterManualFeed(ctx, friend, true);
  assert.deepEqual(calls, [['Enter', friend.uid, actor], ['Post', friend.uid, actor]]);
  const [posted] = ctx.friendCache.load();
  assert.deepEqual([posted.selectedAnimal, posted.stealAt, posted.animalActivityUntil], [1, now + 15, now + 15]);
  const rows = JSON.parse(posted.signature.slice(DESKTOP_RANCH_CACHE_PREFIX.length));
  assert.deepEqual(rows.map(value => [value.status, value.next, value.observedAt, value.at, value.boughtAt]), [
    [3, 4, now - 60.25, now - 3, null], [4, 3, now - 60.25, now + 15, null],
  ]);
});

test('部分首页触发的赶产回包不把保留动物写回更新的完整首页', { timeout: 5_000 }, async () => {
  const [friend] = roster;
  const { ctx, state, engine, advance } = ranchCycle({ friendHelp: false, noScrounge: true }, [friend]);
  const serverTime = { time: now };
  const animal = { serial: 1, cId: 31, buyTime: now - 60, status: 3, statusNext: 4 };
  const inspect = () => engine.inspectFriendPasture(ctx, friend.uid, friend.nick);
  state.enter = () => ok({ serverTime, animal: [animal] });
  await inspect();
  advance(1);
  state.enter = () => ok({ serverTime });
  const postStarted = Promise.withResolvers();
  const postReply = Promise.withResolvers();
  state.post = () => {
    postStarted.resolve();
    return postReply.promise;
  };
  const pending = engine.refreshAfterManualFeed(ctx, friend, true);
  await postStarted.promise;
  advance(1);
  state.enter = () => ok({ serverTime, animal: [{ ...animal, cId: 32, serial: 2, status: 2, growTimeNext: 30 }] });
  await inspect();
  const latest = engine.friendObservations.get(friend.uid);
  postReply.resolve(ok({ code: 1, addExp: 2 }));
  await pending;
  assert.equal(engine.friendObservations.get(friend.uid), latest);
  assert.deepEqual(JSON.parse(latest.signature)[1][0].slice(0, 2), [2, 32]);
});

test('部分好友首页刷新草量，保留原候选并按旧动物的饥饿栏数补草', async () => {
  const [friend] = roster;
  const { ctx, state, engine, calls, advance } = ranchCycle({ autoFeed: true, lowLevel: false,
    friendHelp: false, noScrounge: true }, [friend]);
  const selected = { serial: 1, cId: 31, buyTime: now - 60, status: 2, statusNext: 3, growTimeNext: 40 };
  const animals = [selected, { ...selected, serial: 2, growTimeNext: 95, hungry: true },
    { ...selected, serial: 3, growTimeNext: 110, hungry: true }];
  const inspect = () => engine.inspectFriendPasture(ctx, friend.uid, friend.nick);
  const observation = () => engine.friendObservations.get(friend.uid);
  const serverTime = { time: now };
  state.enter = () => ok({ serverTime, animalFood: 9, animal: animals });
  await inspect();
  assert.deepEqual([observation().selectedAnimal, observation().feedQuantity], [0, 0]);

  for (const [fields, hay, quantity] of [[{ animalFood: 5 }, 5, 8], [{ animalFood: 6 }, 6, 0], [{}, 0, 8]]) {
    advance(1);
    state.enter = () => ok({ serverTime, ...fields });
    await inspect();
    const snapshot = observation();
    assert.deepEqual([JSON.parse(snapshot.signature)[0], snapshot.selectedAnimal, snapshot.feedQuantity], [hay, 0, quantity]);
    assert.deepEqual([snapshot.animalReadAt, snapshot.postAt], [now, now + 40]);
    await engine.runDueFriendPastures(ctx);
    assert.equal(calls.some(([name]) => name === 'Feed'), false);
  }

  state.feed = () => {
    state.enter = () => ok({ serverTime, animalFood: 20, animal: [selected] });
    return ok({ code: 1, added: 8 });
  };
  calls.length = 0;
  advance(1);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls, [['Feed', 8, friend.uid, actor], ['Enter', friend.uid, actor]]);
  assert.equal(observation().feedQuantity, 0);
});

test('定时任务按已选动物和草量补草，自家剩 4 棵与猎人门槛生效，提交后按新首页继续', async () => {
  const [friend] = roster;
  const imported = value => decodeDesktopPlantingSettings(deflateSync(JSON.stringify({ isHunter: value }))).ranchOptions;
  const { ctx, state, calls, log, advance, engine } = ranchCycle({ autoFeed: true, friendHelp: false, isHunter: false, ...imported('false') }, [friend]);
  assert.equal(ctx.ranch.isHunter, true);
  const animal = { serial: 1, cId: 31, buyTime: now - 60, status: 2, statusNext: 3, growTimeNext: 40, hungry: true };
  const other = { ...animal, serial: 2, growTimeNext: 90 };
  ctx.rawEnter = { animalFood: 4 };
  state.enter = () => ok({ animalFood: 9, animal: [animal, other], guard: { striketime: '$100000001', name: '猎人' } });
  await engine.runCycle(ctx);
  await engine.runDueFriendPastures(ctx);
  advance(1);
  Object.assign(ctx.ranch, imported(0));
  await engine.runDueFriendPastures(ctx);
  ctx.rawEnter.animalFood = 5;
  ctx.ranch.isHunter = true;
  await engine.runDueFriendPastures(ctx);
  ctx.ranch.isHunter = false;
  ctx.global.safeMode = true;
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls.map(([name]) => name), ['GetMCHelp', 'Enter']);

  ctx.global.safeMode = false;
  state.feed = () => {
    state.enter = () => ok({ animalFood: 17, animal: [{ ...animal, hungry: false, growTimeNext: 39 }] });
    return ok({ code: '+$1', added: '004' });
  };
  await engine.runDueFriendPastures(ctx);
  advance(1);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls.slice(2), [['Feed', 8, friend.uid, actor], ['Enter', friend.uid, actor]]);
  assert.ok(log.includes(`在 【${friend.nick}】 的牧场添加牧草 004 棵`));
});

test('好友补草回包清除各栏饥饿标记，回读失败保留该状态，新首页重新装入', async () => {
  const [friend] = roster;
  for (const code of [0, 1]) {
    const { ctx, state, calls, engine, advance } = ranchCycle({ autoFeed: true, friendHelp: false }, [friend]);
    const a = { cId: 31, serial: 1, status: 2, statusNext: 3, growTimeNext: 60, buyTime: now - 10, hungry: true };
    const home = { animalFood: 9, animal: [a, { ...a, serial: 2, growTimeNext: 120 }] };
    state.enter = () => ok(home);
    await engine.runCycle(ctx);
    assert.equal(engine.friendListTiming(actor, friend.uid, true).suffix, '→饥饿');
    state.feed = () => ok({ code, added: code ? 2 : 0 });
    state.enter = () => {
      assert.equal(engine.friendDisplayRereads.has(friend.uid), true);
      return error;
    };
    await engine.runDueFriendPastures(ctx);
    advance(1);
    await engine.runDueFriendPastures(ctx);
    assert.deepEqual(calls.slice(-2), [['Feed', 8, friend.uid, actor], ['Enter', friend.uid, actor]]);
    assert.equal(engine.friendDisplayRereads.has(friend.uid), false);
    assert.equal(engine.friendListTiming(actor, friend.uid, true).suffix, '');
    state.enter = () => ok(home);
    await engine.inspectFriendPasture(ctx, friend.uid, friend.nick);
    assert.equal(engine.friendListTiming(actor, friend.uid, true).suffix, '→饥饿');
  }
});

test('手动补满按原版重试同一份表单，第四份可解码超时回包按 code 确认', async (t) => {
  const friend = { ...roster[0] };
  const account = upsertAccount('919084', '好友补草重试', 0, '', actor);
  const replies = [
    '{"code":',
    '{"errorType":"timeOut"}',
    '{"ecode":"-$2710"}',
    'reply({"ecode":-10000,"code":1,"added":"004"})',
    '{"errorType":"timeout","errorCode":-10000,"ecode":-4294977296,"code":1,"added":"005"}',
    'reply(null)',
  ];
  const forms = [];
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const session = { uId: actor, qq: account.qq, loggedIn: true, now: () => now * 1000,
    gtk: () => '', authMode: () => 'oauth',
    async fetch(url, init) {
      assert.ok(new URL(url).pathname.endsWith('/cgi_feed_food'));
      forms.push(Object.fromEntries(new URLSearchParams(init.body)));
      assert.ok(replies.length);
      return new Response(replies.shift());
    },
  };
  const worker = new AccountWorker(account.id, session, new CgiClient(session), {}, { push() {} }, FARM_DEFAULTS,
    { ...RANCH_DEFAULTS, autoFeed: true }, { ...GLOBAL_DEFAULTS, enablePacing: false });
  worker.cachedFriends = [friend];
  worker.status.workDomains.ranch.state = 'resting';
  const fill = () => worker.executeFriendAction(friend.uid, String(friend.qq), 'mcFeed');

  assert.deepEqual(await fill(), { ok: true, message: '已添加牧草 004 棵' });
  const form = { farmTime: String(now), appid: '358', foodnum: '1000', type: '0', uId: friend.uid, uIdx: actor };
  assert.deepEqual(forms, Array(4).fill(form));
  assert.deepEqual(await fill(), { ok: true, message: '已添加牧草 005 棵' });
  assert.equal(forms.length, 5);
  assert.equal((await fill()).ok, false);
  assert.equal(forms.length, 6);
  assert.equal(worker.ranch.autoFeed, false);
  assert.deepEqual(replies, []);
});

test('手动补满等待超时回包时账号 UID 变化，取消其余尝试和好友首页读取', async (t) => {
  const friend = { ...roster[0] };
  const account = upsertAccount('919085', '好友补草换号重试', 0, '', actor);
  const sent = Promise.withResolvers();
  const reply = Promise.withResolvers();
  const paths = [];
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const session = { uId: actor, qq: account.qq, loggedIn: true, now: () => now * 1000,
    gtk: () => '', authMode: () => 'oauth',
    async fetch(url) {
      paths.push(new URL(url).pathname);
      sent.resolve();
      return reply.promise;
    },
  };
  const worker = new AccountWorker(account.id, session, new CgiClient(session), {}, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  const pending = worker.executeFriendAction(friend.uid, String(friend.qq), 'mcFeed');
  await Promise.race([sent.promise, pending.then(() => assert.fail('未提交首笔补草'))]);
  session.uId = '80000000000000007';
  reply.resolve(Response.json({ errorType: 'timeOut' }));
  assert.deepEqual(await pending, { ok: false, message: '账号授权已变更' });
  assert.deepEqual(paths, ['/cgi-bin/cgi_feed_food']);
});

test('补草回包的完整 code 为零且提示好友列表异常时暂停该好友首页，换日开放', async () => {
  for (const code of ['0', '4294967296']) {
    const friend = { ...roster[0] };
    const { ctx, state, calls, engine, advance } = ranchCycle({ autoFeed: true, friendHelp: false }, [friend]);
    ctx.rawEnter = { animalFood: 20 };
    state.enter = () => ok({ serverTime: { time: ctx.nowSec() }, animalFood: 9, animal: [
      { serial: 1, cId: 31, status: 2, statusNext: 3, growTimeNext: 60, buyTime: now - 60, hungry: true },
    ] });
    await engine.inspectFriendPasture(ctx, friend.uid, friend.nick);
    state.feed = () => ok({ code, direction: '目标不在好友列表' });
    calls.length = 0;
    advance(1);
    await engine.runDueFriendPastures(ctx);
    advance(1);
    await engine.runDueFriendPastures(ctx);
    const feed = ['Feed', 4, friend.uid, actor];
    const read = ['Enter', friend.uid, actor];
    if (code !== '0') {
      assert.deepEqual(calls, [feed, read]);
      continue;
    }
    assert.deepEqual(calls, [feed]);
    assert.equal(await engine.inspectFriendPasture(ctx, friend.uid, friend.nick), undefined);
    assert.deepEqual(calls, [feed]);
    advance(86400);
    assert.ok(await engine.inspectFriendPasture(ctx, friend.uid, friend.nick));
    assert.deepEqual(calls, [feed, read]);
  }
});

test('手动补草只清除目标好友的内存标记，并保留数据库中的上次首页', async () => {
  const [first, second] = roster;
  const { ctx, engine, state } = ranchCycle({ autoFeed: true }, [first, second]);
  const animal = { cId: 31, serial: 1, status: 2, statusNext: 3, growTimeNext: 60, buyTime: now - 10, hungry: true };
  const account = upsertAccount('910052', '补草栏位缓存', 0, '', actor);
  const load = () => loadRanchFriendObservations(account.id, actor);
  ctx.friendCache = { load, save: row => saveRanchFriendObservation(account.id, actor, row) };
  state.enter = () => ok({ animalFood: 9, animal: [animal] });
  for (const friend of [first, second]) await engine.inspectFriendPasture(ctx, friend.uid, friend.nick);
  const original = load();
  assert.equal(original.length, 2);
  const requests = [];
  const session = { uId: actor, qq: '910001', loggedIn: true, now: () => now * 1000, gtk: () => '', authMode: () => 'oauth',
    async fetch(url) {
      const path = new URL(url).pathname;
      requests.push(path);
      return Response.json(path.endsWith('/cgi_enter') ? { ecode: -18 } : { code: 1, added: 1 });
    } };
  const worker = new AccountWorker(account.id, session, new CgiClient(session), {}, { push() {} }, FARM_DEFAULTS, ctx.ranch,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  worker.ranchEngine = engine;
  worker.ranchFriendCache = () => ctx.friendCache;
  await worker.executeFriendAction(first.uid, '', 'mcFeed');
  assert.deepEqual(requests, ['/cgi-bin/cgi_feed_food', '/cgi-bin/cgi_enter']);
  assert.equal(engine.friendListTiming(actor, first.uid, true).suffix, '');
  assert.equal(engine.friendListTiming(actor, second.uid, true).suffix, '→饥饿');
  assert.deepEqual(load(), original);
});

test('好友草量恰好五棵时无饥饿按五棵补，业务拒绝也回读，同一首页不会立刻重放', async () => {
  const [friend] = roster;
  const { ctx, state, calls, advance, engine } = ranchCycle({ autoFeed: true, friendHelp: false }, [friend]);
  const animal = { serial: 1, cId: 31, buyTime: now - 60, status: 2, statusNext: 3, growTimeNext: 40 };
  const stable = { animalFood: '$100000005', animal: [animal], guard: { striketime: 1, name: '' } };
  ctx.ranch.isHunter = true;
  state.enter = () => ok(stable);
  state.feed = () => ok({ code: 0, direction: '库存不足' });
  await engine.runCycle(ctx);
  advance(1);
  await engine.runDueFriendPastures(ctx);
  advance(1);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls.slice(2), [['Feed', 5, friend.uid, actor], ['Enter', friend.uid, actor]]);
  assert.equal(ctx.ranch.autoFeed, false);
  advance(38);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls.slice(4), [['Enter', friend.uid, actor]]);
  assert.equal(ranchFriendDue([animal], now, true, 6).feedQuantity, 0);
  assert.equal(ranchFriendDue([animal], now, true, '$100000006').feedQuantity, 0);
  for (const flag of ['false', '0', 0.5, -1, [], {}]) {
    assert.equal(ranchFriendDue([{ ...animal, hungry: flag }], now, true, 6).feedQuantity, 4);
  }
  assert.equal(ranchFriendDue([animal, { ...animal, growTimeNext: 80, hungry: true }], now, true, 6).feedQuantity, 0);
  assert.equal(ranchFriendDue([{ ...animal, status: 6, statusNext: 6, hungry: true }], now, true, 5).feedQuantity, 0);
});

test('有效好友首页缺草量按零申请五棵，旧快照的未知草量仍不触发补草', async () => {
  const friend = { ...roster[0] };
  const { ctx, state, calls, advance, engine } = ranchCycle({ autoFeed: true, friendHelp: false }, [friend]);
  const animal = { serial: 1, cId: 31, buyTime: now - 60, status: 2, statusNext: 3, growTimeNext: 40 };
  state.enter = () => ok({ serverTime: { time: now }, user: { exp: 600 }, animal: [animal] });
  state.feed = () => ok({ code: 0, direction: '库存不足' });
  await engine.runCycle(ctx);
  advance(1);
  await engine.runDueFriendPastures(ctx);
  advance(1);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls.filter(([name]) => name === 'Feed'), [['Feed', 5, friend.uid, actor]]);
  assert.equal(ranchFriendDue([animal], now, true, null).feedQuantity, 0);
});

test('经验已满时按满经验赶产设置决定补草，授权过期回包终止后续读回', async () => {
  const [friend] = roster;
  const imported = values => decodeDesktopPlantingSettings(deflateSync(JSON.stringify(values))).ranchOptions;
  const options = imported({ MCFriendHelp: 0, FriendPost: 'false', AutoFeed: '0', FullPost: '' });
  assert.deepEqual(options, { friendHelp: false, friendPost: true, autoFeed: true, fullPost: false });
  const { ctx, state, calls, log, advance, engine } = ranchCycle(options, [friend]);
  ctx.loadHelpLimits = () => ({ uid: actor, day: experienceDay(now), mosquitoFull: true, poopFull: false });
  state.enter = () => ok({ animalFood: 5, animal: [{ cId: 31, buyTime: now, status: 2, statusNext: 3, growTimeNext: 40 }] });
  state.feed = () => ({ ...error, authExpired: true, message: '替身授权过期' });
  await engine.initializeFriendSmallHand(ctx);
  await engine.runDueFriendPastures(ctx);
  advance(1);
  await engine.runDueFriendPastures(ctx);
  assert.deepEqual(calls.map(([name]) => name), ['GetMCHelp', 'Enter']);
  Object.assign(ctx.ranch, imported({ FullPost: 1 }));
  await engine.runDueFriendPastures(ctx);
  assert.equal(await engine.runDueFriendPastures(ctx), false);
  assert.deepEqual(calls.slice(2), [['Feed', 5, friend.uid, actor]]);
  assert.ok(log.includes('替身授权过期'));
});

test('非零 ecode 原地重发一次，后续首页仍有候选就继续重入，超时只触发重读', async () => {
  const [friend] = roster;
  const { ctx, state, calls, engine, log } = ranchCycle({ friendPost: false, friendHelp: false }, [friend]);
  let reads = 0;
  state.enter = () => ok({ animal: [{ cId: 31, buyTime: now, totalCome: 2 }],
    stealflag: { 31: ++reads < 4 ? 3 : 1 } });
  ctx.gamedata.animal = id => ({ id, productName: '鸡蛋', productUnit: '枚' });
  const mixed = { ...ok([[31, 2], [-1, '已取'], [31, 1]]), ranchStealAmounts: [18, 9] };
  const outcomes = [ok({ ecode: '+$100000000' }), { ...ok({ ecode: -201 }), ok: false }, mixed, error];
  state.steal = () => {
    const reply = outcomes.shift();
    assert.ok(reply, '意外重发偷取');
    return reply;
  };
  await engine.runCycle(ctx);
  assert.deepEqual(calls.map(([name]) => name), [
    'GetMCHelp', 'Enter', 'Steal', 'Steal', 'Enter', 'Steal', 'Enter', 'Steal', 'Enter',
  ]);
  assert.deepEqual(log.filter(entry => entry.includes('的牧场抓取') || entry === '已取'),
    [`在 【${friend.nick}】 的牧场抓取 [鸡蛋] ×2枚 金币+18`, '已取', `在 【${friend.nick}】 的牧场抓取 [鸡蛋] ×1枚 金币+9`]);
  assert.deepEqual(outcomes, []);
});

test('牧场在一秒重入等待期间停工，不再读取或处理该好友', async () => {
  const [friend] = roster;
  const { ctx, state, calls, engine } = ranchCycle({ friendPost: false, friendHelp: false }, [friend]);
  let active = true;
  ctx.active = () => active;
  state.enter = () => ok({ animal: [{ cId: 31, buyTime: now, totalCome: 2 }], stealflag: { 31: 3 } });
  state.steal = () => {
    setTimeout(() => { active = false; }, 25);
    return ok([[31, 2]]);
  };
  assert.equal(await engine.runCycle(ctx), true);
  assert.deepEqual(calls.map(([name]) => name), ['GetMCHelp', 'Enter', 'Steal']);
});

test('原版偷取错误保留好友等待时间，满六个整分钟才恢复这一好友的批量请求', async () => {
  const [friend] = roster;
  const { ctx, state, calls, engine, advance } = ranchCycle({ friendHelp: false, friendPost: false }, [friend]);
  let time = now;
  state.hand = () => ok({ userFlag: { [friend.uid]: { t: time } } });
  state.enter = () => ok({ animal: [{ cId: 31, totalCome: 2, buyTime: now }], stealflag: { 31: 3 } });
  state.steal = () => ({ ...ok({ errorCode: -11006 }), ok: false });
  assert.equal(pastureStealBlocked(ok({ ecode: '-20000' })), true);
  assert.equal(pastureStealBlocked(ok({ ecode: '-$4e20' })), true);
  assert.equal(pastureStealBlocked(ok({ errorCode: '-$2afe' })), true);
  assert.equal(pastureStealBlocked(ok({ ecode: 4294947296 })), false);
  assert.equal(pastureStealBlocked(ok({ ecode: '-10000' })), false);
  await engine.runCycle(ctx);
  assert.equal(calls.filter(([name]) => name === 'Steal').length, 1);
  time += 359;
  advance(359);
  engine.resetCooldowns();
  await engine.runCycle(ctx);
  assert.equal(calls.filter(([name]) => name === 'Steal').length, 1);
  time += 1;
  advance(1);
  engine.resetCooldowns();
  await engine.runCycle(ctx);
  assert.equal(calls.filter(([name]) => name === 'Steal').length, 1);
  time += 1;
  advance(1);
  engine.resetCooldowns();
  await engine.runCycle(ctx);
  assert.equal(calls.filter(([name]) => name === 'Steal').length, 2);
});

function mockCanFeed(cgi, feed) {
  const original = cgi.callMC.bind(cgi);
  cgi.callMC = (action, form) => action === 'MCUseTool' ? feed(action, form) : original(action, form);
}

function canInspection(ctx) {
  const clock = new RanchCanClock();
  return async () => {
    const result = await clock.inspect(ctx.rawEnter, ctx.gamedata, ctx.cgi, ctx.uId, ctx.nowSec,
      () => true, () => true, message => ctx.log('ranch', message));
    if (result === 'refresh') await ctx.refreshOwnPastureAfterHarvest();
  };
}

test('自家动物缺少剩余秒数时按首页读取时刻进入罐头窗口', async () => {
  const { ctx } = ranchCycle({ useTool: true }, []);
  const clock = new RanchCanClock();
  const animal = { cId: 21, serial: 3, status: 2, statusNext: 3, buyTime: now - 30 };
  const home = { serverTime: { time: now }, animal: [{ ...animal, serial: 2, growTimeNext: 90 }, animal] };
  const bag = ok([{ type: 7, tId: 1, amount: 1 }]);
  clock.observe('MCTool', ok([{ type: 7, id: 1, effect: 5 }]));
  clock.observe('MCGetBag', bag);
  assert.equal(clock.due(home, now + 6, ctx.gamedata), false);
  const sent = [];
  mockCanFeed(ctx.cgi, async (action, form) => { sent.push([action, form]); return ok({ ecode: 0 }); });
  ctx.cgi.getPasturePackage = async () => ok([]);
  assert.equal(await clock.inspect(home, ctx.gamedata, ctx.cgi, ctx.uId, () => now,
    () => true, () => true, () => {}), 'refresh');
  assert.deepEqual(sent, [['MCUseTool', { tid: 1, serial: 3, uIdx: ctx.uId }]]);
});

test('罐头巡检只为正的 Delphi 阶段日期查询目录和库存', async () => {
  const { ctx } = ranchCycle({ useTool: true }, []);
  const readAt = (45000 - 25569) * 86400 - 8 * 3600;
  for (const second of [-1, 0, 1]) {
    const clock = new RanchCanClock();
    const remaining = -45000 * 86400 + second;
    const home = { serverTime: { time: readAt }, animal: [{ cId: 21, serial: 3, status: 2,
      statusNext: 3, buyTime: readAt - 60, growTimeNext: remaining }] };
    const calls = [];
    const cgi = { callMC: async action => { calls.push(action); return ok([{ type: 7, id: 8, effect: 5 }]); },
      getPasturePackage: async () => { calls.push('MCGetBag'); return ok([]); } };
    await clock.inspect(home, ctx.gamedata, cgi, ctx.uId, () => readAt, () => true, () => true, () => {});
    assert.deepEqual(calls, second > 0 ? ['MCTool', 'MCGetBag'] : []);
    clock.observe('MCTool', ok([{ type: 7, id: 8, effect: 5 }]));
    clock.observe('MCGetBag', ok([{ type: 7, tId: 8, amount: 1 }]));
    assert.equal(clock.due(home, readAt + remaining, ctx.gamedata), second > 0);
  }
});

test('罐头窗口从已存日期取整秒差，两侧七秒均可落入六秒减时', () => {
  const { ctx } = ranchCycle({ useTool: true }, []);
  const readAt = (45000 - 25569) * 86400 - 8 * 3600;
  for (const direction of [-1, 1]) {
    for (const [seconds, effect, expected] of [[6, 5, false], [7, 6, true], [8, 6, false]]) {
      const clock = new RanchCanClock();
      clock.observe('MCTool', ok([{ type: 7, id: 1, effect }]));
      clock.observe('MCGetBag', ok([{ type: 7, tId: 1, amount: 1 }]));
      const home = { serverTime: { time: readAt }, animal: [{ cId: 21, serial: 3, status: 2,
        statusNext: 3, buyTime: readAt - 60, growTimeNext: direction * seconds }] };
      assert.equal(clock.due(home, readAt, ctx.gamedata), expected);
    }
  }
  const clock = new RanchCanClock();
  clock.observe('MCTool', ok([{ type: 7, id: 1, effect: 5 }]));
  clock.observe('MCGetBag', ok([{ type: 7, tId: 1, amount: 1 }]));
  for (const [readSecond, expected] of [[0, true], [1, false]]) {
    const home = { serverTime: { time: readAt + readSecond }, animal: [{ cId: 21, serial: 3, status: 2,
      statusNext: 3, buyTime: readAt - 60, growTimeNext: 7 }] };
    assert.equal(clock.due(home, readAt + readSecond + 1, ctx.gamedata), expected);
  }
});

test('后到的罐头目录不替换现有减时或重建库存，下一次背包读取纳入新编号', () => {
  const { ctx } = ranchCycle({ useTool: true }, []);
  const clock = new RanchCanClock();
  const home = { serverTime: { time: now }, animal: [{
    cId: 31, serial: 1, status: 2, statusNext: 3, growTimeNext: 10, buyTime: now - 30,
  }] };
  const tool = (id, effect) => ({ type: 7, id, effect });
  const bag = ok([1, 2].map(tId => ({ type: 7, tId, amount: 2 })));
  clock.observe('MCGetBag', bag);
  clock.observe('MCTool', ok([tool(1, 20)]));
  assert.equal(clock.due(home, now, ctx.gamedata), false);
  clock.observe('MCGetBag', bag);
  clock.observe('MCTool', ok([tool(1, 3), tool(2, 5)]));
  assert.equal(clock.due(home, now, ctx.gamedata), true);
  clock.observe('MCGetBag', bag);
  assert.equal(clock.due(home, now, ctx.gamedata), false);
  clock.observe('MCGetBag', ok([{ type: 7, tId: 1, amount: 2 }]));
  assert.equal(clock.due(home, now, ctx.gamedata), true);
});

test('非正减时罐头仅在正减时库存耗尽后换用，后续栏位按换用的减时判断', async () => {
  const { ctx } = ranchCycle({ useTool: true }, []);
  const home = { serverTime: { time: now }, animal: [1, 1, 0].map((growTimeNext, serial) => ({
    cId: 31, serial, status: 2, statusNext: 3, growTimeNext, buyTime: now - 30,
  })) };
  for (const effect of [0, -1]) {
    const clock = new RanchCanClock();
    clock.observe('MCTool', ok([{ type: 7, id: 1, effect }, { type: 7, id: 2, effect: 5 }]));
    const stock = { type: 7, tId: 1, amount: 2 };
    clock.observe('MCGetBag', ok([stock]));
    assert.equal(clock.due(home, now, ctx.gamedata), false);
    clock.observe('MCGetBag', ok([stock, { type: 7, tId: 2, amount: 1 }]));
    const sent = [];
    const cgi = { callMC: async (_, { serial, tid }) => { sent.push([serial, tid]); return ok({ ecode: 0 }); },
      getPasturePackage: async () => ok([]) };
    assert.equal(await clock.inspect(home, ctx.gamedata, cgi, ctx.uId, () => now,
      () => true, () => true, () => {}), 'refresh');
    assert.deepEqual(sent, effect === 0 ? [[0, 2], [1, 1], [2, 1]] : [[0, 2], [1, 1]]);
  }
});

test('同批罐头先用最短减时，耗尽后按背包顺序换用，不重复读取目录', async () => {
  const { ctx, log } = ranchCycle({ useTool: true, helpScan: false, woAutoStock: false, peAutoStock: false }, []);
  const inspect = canInspection(ctx);
  const calls = [];
  ctx.rawEnter = { serverTime: { time: now }, animal: [5, 10, 5, 20].map((growTimeNext, serial) => ({
    cId: 31, serial, status: 2, statusNext: 3, hungry: serial === 0, growTimeNext, buyTime: now - 30,
  })) };
  ctx.cgi.callMC = async () => {
    calls.push('catalog');
    return ok([30, 5, 15].map((effect, i) => ({ type: 7, id: i + 1, name: `加速罐${i + 1}`, effect })));
  };
  ctx.cgi.getPasturePackage = async () => {
    calls.push('bag');
    return ok([1, 2, 3].map(tId => ({ type: 7, tId, amount: 1 })));
  };
  mockCanFeed(ctx.cgi, async (_action, form) => { calls.push([form.serial, form.tid]); return ok({ ecode: 0 }); });
  ctx.refreshOwnPastureAfterHarvest = async () => { calls.push('home'); return ctx.rawEnter; };
  await inspect();
  assert.deepEqual(calls, ['catalog', 'bag', [0, 2], [2, 1], [3, 3], 'bag', 'home']);
  assert.deepEqual(log, ['对自己牧场第 [0] 号动物喂罐头[加速罐2]', '对自己牧场第 [2] 号动物喂罐头[加速罐1]',
    '对自己牧场第 [3] 号动物喂罐头[加速罐3]']);
});

test('罐头目录按低位类型匹配，背包按完整类型准入，数量回绕后只使用正库存', async () => {
  const { ctx } = ranchCycle({ useTool: true }, []);
  ctx.rawEnter = { serverTime: { time: now }, animal: [1, 2, 3].map(serial => ({
    serial, cId: 31, status: 2, statusNext: 3, growTimeNext: 5, buyTime: now - 30,
  })) };
  ctx.cgi.callMC = async () => ok([
    { type: 7, id: 1, effect: 1 }, { type: 7, id: 2, effect: 5 },
    { type: '4294967303', id: '4294967299', effect: 15 },
  ]);
  ctx.cgi.getPasturePackage = async () => ok([
    { type: '4294967303', tId: 1, amount: 9 },
    { type: 7, tId: 2, amount: '4294967296' },
    { type: 7, tId: 2, amount: '4294967295' },
    { type: 7, tId: '4294967299', amount: '4294967298' },
  ]);
  const fed = [];
  mockCanFeed(ctx.cgi, async (action, form) => { fed.push([action, form.serial, form.tid]); return ok({ ecode: 0 }); });
  ctx.refreshOwnPastureAfterHarvest = async () => ctx.rawEnter;
  await canInspection(ctx)();
  assert.deepEqual(fed, [['MCUseTool', 1, 3], ['MCUseTool', 2, 3]]);
});

test('巡检按记录内的物种编号跳过金钻，向普通动物的字节栏号投罐', async () => {
  const { ctx, log } = ranchCycle({ useTool: true }, []);
  ctx.gamedata.animal = id => ({ name: id === 31 ? '金钻羊' : id === 32 ? '普通羊' : '未知' });
  const due = { status: 2, statusNext: 3, growTimeNext: 5, buyTime: -1 };
  ctx.rawEnter = { serverTime: { time: now }, animal: [
    { ...due, cId: '4294967327', serial: 2 },
    { ...due, cId: '4294967328', serial: '+$101' },
  ] };
  ctx.cgi.callMC = async () => ok([{ type: 7, id: 6, effect: 5 }]);
  ctx.cgi.getPasturePackage = async () => ok([{ type: 7, tId: 6, amount: 2 }]);
  const fed = [];
  mockCanFeed(ctx.cgi, async (action, form) => { fed.push([action, form.serial]); return ok({ ecode: 0 }); });
  ctx.refreshOwnPastureAfterHarvest = async () => ctx.rawEnter;
  await canInspection(ctx)();
  assert.deepEqual(fed, [['MCUseTool', 1]]);
  assert.deepEqual(log, ['对自己牧场第 [1] 号动物喂罐头[]']);
});

test('同栏动物只有后行进入喂罐窗口，回执按字节栏号更新首个占栏记录', async () => {
  for (const ecode of [0, -50013]) {
    const { ctx } = ranchCycle({ useTool: true }, []);
    const clock = new RanchCanClock();
    const first = { serial: 4, cId: 31, status: 2, statusNext: 3, growTimeNext: 90, buyTime: 1 };
    const second = { ...first, serial: 260, growTimeNext: 2 };
    const home = { serverTime: { time: now }, animal: [{ ...first, buyTime: 0 }, first, second] };
    clock.observe('MCTool', ok([{ type: 7, id: 6, effect: 5 }]));
    clock.observe('MCGetBag', ok([{ type: 7, tId: 6, amount: 1 }]));
    const sent = [];
    mockCanFeed(ctx.cgi, async (_, form) => { sent.push(form.serial); return ok({ ecode }); });
    ctx.cgi.getPasturePackage = async () => ok([]);
    const result = await clock.inspect(home, ctx.gamedata, ctx.cgi, ctx.uId, () => now,
      () => true, () => true, () => {});
    assert.deepEqual(sent, [4]);
    assert.equal(ranchCanTargetAt(first, now), ecode === 0 ? now : now + 90);
    assert.equal(ranchCanTargetAt(second, now), now + 2);
    assert.equal(result, ecode === 0 ? 'refresh' : 'idle');
    if (ecode === -50013) {
      assert.equal(clock.due(home, now, ctx.gamedata), true);
      assert.equal(clock.due(home, now + 90, ctx.gamedata), false);
    }
  }
});

test('等待喂罐时替换首页，同栏新动物不接收旧回执，旧扫描停止', async () => {
  const { ctx } = ranchCycle({ useTool: true }, []);
  const clock = new RanchCanClock();
  const home = { serverTime: { time: now }, animal: [1, 2].map(serial =>
    ({ serial, cId: 31, status: 2, statusNext: 3, growTimeNext: 2, buyTime: 1 })) };
  let current = home;
  clock.observe('MCTool', ok([{ type: 7, id: 6, effect: 5 }]));
  clock.observe('MCGetBag', ok([{ type: 7, tId: 6, amount: 2 }]));
  const sent = [];
  mockCanFeed(ctx.cgi, async (_, form) => {
    sent.push(form.serial);
    current = { ...home, animal: home.animal.map(row => ({ ...row, buyTime: 2, growTimeNext: 4 })) };
    return ok({ ecode: 0 });
  });
  ctx.cgi.getPasturePackage = assert.fail;
  const result = await clock.inspect(home, ctx.gamedata, ctx.cgi, ctx.uId, () => now,
    () => current === home, () => true, assert.fail);
  assert.equal(result, 'stop');
  assert.deepEqual(sent, [1]);
  assert.equal(ranchCanTargetAt(current.animal[0], now), now + 4);
  assert.equal(clock.due(current, now, ctx.gamedata), true);
});

test('投罐期间背包刷新，成功回执扣当前选中的罐头并使用它的名称', async () => {
  const { ctx } = ranchCycle({ useTool: true }, []);
  const clock = new RanchCanClock();
  const home = { serverTime: { time: now }, animal: [1, 2, 3].map(serial =>
    ({ serial, cId: 31, status: 2, statusNext: 3, growTimeNext: 2, buyTime: 1 })) };
  clock.observe('MCTool', ok([1, 2, 3].map(id => ({ type: 7, id, name: '罐' + id, effect: id * 5 }))));
  const inventory = (...ids) => ok(ids.map(tId => ({ type: 7, tId, amount: 1 })));
  clock.observe('MCGetBag', inventory(1));
  const sent = [], messages = [];
  mockCanFeed(ctx.cgi, async (_, form) => {
    sent.push(form.tid);
    if (sent.length === 1) clock.observe('MCGetBag', inventory(2, 3));
    return ok({ ecode: 0 });
  });
  ctx.cgi.getPasturePackage = async () => inventory();
  assert.equal(await clock.inspect(home, ctx.gamedata, ctx.cgi, ctx.uId, () => now,
    () => true, () => true, message => messages.push(message)), 'refresh');
  assert.deepEqual(sent, [1, 3]);
  assert.deepEqual(messages, ['对自己牧场第 [1] 号动物喂罐头[罐2]', '对自己牧场第 [2] 号动物喂罐头[罐3]']);
});

test('罐头仅按 ecode=0 记成功，批次回读背包后刷新牧场', async () => {
  for (const [data, confirmed, refresh] of [[{ ecode: 0 }, true, true], [{ ecode: '+$0' }, true, true],
    [{}, true, true], [[], true, true], [{ code: 1 }, true, true], [{ ecode: null }, true, true], [{ ecode: 0.5 }, true, true],
    [null, false, true], ['{"ecode":', false, true], [{ ecode: -7 }, false, true],
    [{ ecode: -50013 }, false, false], [{ ecode: '-$c35d' }, false, false],
    [{ ecode: 4294917283 }, false, true]]) {
    const { ctx, log } = ranchCycle({ useTool: true, helpScan: false, woAutoStock: false, peAutoStock: false }, []);
    const inspect = canInspection(ctx);
    const calls = [];
    ctx.rawEnter = { serverTime: { time: now }, animal: [{ cId: 31, serial: 2, status: 2, statusNext: 3, growTimeNext: 10, buyTime: now - 30 }] };
    ctx.cgi.callMC = async () => ok([{ type: 7, id: 6, name: '罐头', effect: 10 }]);
    ctx.cgi.getPasturePackage = async () => { calls.push('bag'); return ok([{ type: 7, tId: 6, amount: 2 }]); };
    mockCanFeed(ctx.cgi, async (action, form) => { calls.push([action, form.tid, form.serial]); return ok(data); });
    ctx.refreshOwnPastureAfterHarvest = async () => { calls.push('home'); return ctx.rawEnter; };
    await inspect();
    assert.deepEqual(calls, ['bag', ['MCUseTool', 6, 2], ...(refresh ? ['bag', 'home'] : [])]);
    assert.equal(log.some(line => line.includes('号动物喂罐头[')), confirmed);
    assert.equal(ranchCanTargetAt(ctx.rawEnter.animal[0], now), confirmed ? now : now + 10);
    if (confirmed || !refresh) {
      calls.length = 0;
      await inspect();
      assert.deepEqual(calls, []);
      ctx.rawEnter = { ...ctx.rawEnter, animal: ctx.rawEnter.animal.map(row => ({ ...row })) };
      await inspect();
      assert.ok(calls.some(call => Array.isArray(call) && call[0] === 'MCUseTool'));
    }
  }
});

test('罐头取得最终业务拒绝后下个栏位可用同一份库存，HTTP 失败则先回读', async () => {
  for (const [firstCode, next, httpStatus] of [[-50013, [2]], [-7, [2]], [-10000, [2]], ['-$2710', [2]], [-50013, [], 503]]) {
    const { ctx, log } = ranchCycle({ useTool: true }, []);
    const calls = [];
    ctx.rawEnter = { serverTime: { time: now }, animal: [1, 2].map(serial => ({
      serial, cId: 31, status: 2, statusNext: 3, growTimeNext: 5, buyTime: now - 60,
    })) };
    ctx.cgi.callMC = async () => ok([{ type: 7, id: 6, name: '罐头', effect: 10 }]);
    ctx.cgi.getPasturePackage = async () => { calls.push('bag'); return ok([{ type: 7, tId: 6, amount: 1 }]); };
    mockCanFeed(ctx.cgi, async (_action, { serial }) => {
      calls.push(serial);
      return serial === 1 ? { ...ok({ ecode: firstCode }), ok: false, httpStatus } : ok({ ecode: 0 });
    });
    ctx.refreshOwnPastureAfterHarvest = async () => { calls.push('home'); return ctx.rawEnter; };
    await canInspection(ctx)();
    assert.deepEqual(calls, ['bag', 1, ...next, 'bag', 'home']);
    assert.equal(log.filter(line => line.includes('号动物喂罐头[')).length, next.length);
  }
});

test('赶产逐只记录进入生产期的动物，自家每只显示五点经验，好友每只两点', () => {
  const { engine, ctx, log } = ranchCycle();
  const animal = [{ status: 4, cId: 31 }, { status: 4294967300, cId: 33 },
    { status: '+$4', cId: '9007199254741024' }, { status: 4, cId: 31 }];
  for (const [name, own, suffixes] of [
    ['本人', true, [' 经验+5', '', '']], ['好友甲', false, [' 经验+2', ' 经验+2', '']],
  ]) {
    const place = `在 【${name}】 的牧场`;
    log.length = 0;
    engine.recordPasturePost(ctx, ok({ code: '+$1', addExp: 5, animal }), name, own);
    assert.deepEqual(log, [31,32,31].map((id, i) => `${place} 赶 [动物 ${id}] 生产${suffixes[i]}`));
    log.length = 0;
    engine.recordPasturePost(ctx, ok({ code: 1, animal: [] }), name, own);
    assert.deepEqual(log, []);
    engine.recordPasturePost(ctx, ok({ code: 1 }), name, own);
    assert.deepEqual(log, [`${place} 一键抓取`]);
  }
});

test('自家只发一次赶产，并要求存在未饿的可赶产动物', async () => {
  const { ctx, calls, engine } = ranchCycle({ myPost: true, helpScan: false, woAutoStock: false, peAutoStock: false }, []);
  ctx.rawEnter = { animal: [{ cId: 31, serial: 11, status: 3, hungry: '1', buyTime: now - 1 }] };
  await engine.runCycle(ctx);
  assert.deepEqual(calls, []);
  ctx.rawEnter.animal.push({ cId: 31, serial: 12, status: '+$100000003', buyTime: now - 1 }, { cId: 31, serial: 13, status: 4294967299, buyTime: now - 1 });
  await engine.runCycle(ctx);
  assert.deepEqual(calls, [['Post', '', actor]]);
});

test('实际牧场批量 CGI 保留长 UID、目标参数和原版 serial，非超时赶产拒绝只提交一次', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const [friend] = roster;
  const requests = [];
  const cgi = new CgiClient({ now: () => now * 1000, gtk: () => '', async fetch(url, init) {
    const { pathname } = new URL(url);
    const fields = Object.fromEntries(new URLSearchParams(init.body));
    delete fields.farmTime;
    requests.push([pathname.split('/').at(-1), fields]);
    const ecode = pathname.endsWith('/cgi_enter') ? 0 : pathname.endsWith('/cgi_post_product') ? -7 : -10000;
    return Response.json({ ecode });
  } });
  await cgi.getFriendPasture(friend.uid, actor);
  await cgi.mcStealPasture(friend.uid, actor);
  await cgi.mcPostPasture(actor, friend.uid);
  await cgi.mcPostPasture(actor);
  await cgi.mcPostPasture(actor, actor);
  await cgi.mcFeedFriendPasture(5, friend.uid, actor);
  const login = { appid: '358', uIdx: actor };
  const target = { ...login, uId: friend.uid };
  assert.deepEqual(requests, [
    ['cgi_enter', { ...login, flag: '1', newitem: '2', uId: friend.uid }],
    ['cgi_steal_product', { ...target, type: '-1', version: '1' }],
    ['cgi_post_product', { ...target, serial: '-1' }],
    ['cgi_post_product', { ...login, serial: '-1' }],
    ['cgi_post_product', { ...login, serial: '-1' }],
    ...Array.from({ length: 4 }, () => ['cgi_feed_food', { ...target, type: '0', foodnum: '5' }]),
  ]);
});

test('赶产保留同一表单，无法解析、timeOut 或 -10000 后最多尝试四次', async () => {
  const [friend] = roster;
  const replies = ['', '{"errorType":"timeOut"}', '{"ecode":-10000}', '{"code":0,"direction":"业务拒绝"}'];
  const requests = [];
  const cgi = new CgiClient({ now: () => now * 1000, gtk: () => '', async fetch(url, init) {
    assert.equal(new URL(url).pathname, '/cgi-bin/cgi_post_product');
    requests.push(init.body);
    return new Response(replies.shift());
  } });
  cgi.setPacing(false);
  const reply = await cgi.mcPostPasture(actor, friend.uid);
  assert.equal(reply.attempts, 4);
  assert.deepEqual(requests, Array(4).fill(requests[0]));
  assert.deepEqual(reply.data, { code: 0, direction: '业务拒绝' });
});

test('好友补草拒绝按背包 1000 棵边界或仓库提示关闭并保存本账号自动补草', async () => {
  const account = upsertAccount('910051', '好友补草开关', 0, '', actor);
  for (const [stock, direction, disabled] of [[1000, '今日已满', false], [999, '今日已满', true], [1200, '仓库牧草存量不足', true]]) {
    const options = { ...RANCH_DEFAULTS, autoFeed: true, myPost: false };
    saveOptions(account.id, 'ranch', options);
    const session = { uId: actor, qq: account.qq, loggedIn: true, now: () => now * 1000, gtk: () => '', authMode: () => 'oauth',
      fetch: async url => Response.json(new URL(url).pathname.endsWith('/cgi_enter') ? { animal: [], animalFood: 5 } : { code: 0, direction }) };
    const worker = new AccountWorker(account.id, session, new CgiClient(session), {}, { push() {} }, FARM_DEFAULTS, options,
      { ...GLOBAL_DEFAULTS, enablePacing: false });
    worker.ranchEngine.rememberBagGrass({}, [{ type: 4, tId: 40, amount: stock }]);
    const result = await worker.executeFriendAction(roster[0].uid, '', 'mcFeed');
    assert.equal(result.ok, false);
    assert.equal(worker.ranch.autoFeed, !disabled);
    const saved = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
    assert.equal(saved.autoFeed, !disabled);
    assert.equal(saved.myPost, false);
  }
});

test('手动加满牧草逐个处理选中的长 UID，两个入口共用 1000 棵的请求与服务端回执', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const [first, second] = roster;
  const session = { uId: actor, qq: '910001', loggedIn: true, now: () => now * 1000, gtk: () => '', authMode: () => 'oauth',
    syncServerUnixSec() {} };
  const requests = [];
  const enters = [];
  const responses = [
    { code: 1, added: '13' }, { code: 0, direction: '仓库牧草存量不足' }, { code: true, added: '001', ecode: -18 }, { ecode: -10000 },
  ];
  session.fetch = async (url, init) => {
    const fields = Object.fromEntries(new URLSearchParams(init.body));
    if (new URL(url).pathname.endsWith('/cgi_enter')) {
      enters.push(fields.uId);
      return Response.json({ code: 1, serverTime: { time: now }, animalFood: '$10000012c', animal: [] });
    }
    assert.ok(new URL(url).pathname.endsWith('/cgi_feed_food'));
    delete fields.farmTime;
    requests.push(fields);
    return new Response(JSON.stringify(responses.shift() ?? { ecode: -10000 }));
  };
  const worker = new AccountWorker(1, session, new CgiClient(session), {}, { push() {} },
    FARM_DEFAULTS, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false });
  worker.ranchFriendCache = () => undefined;
  worker.ranchHelpContext = uid => ({ uId: uid, nowSec: () => now });
  const fill = (targetIds) => worker.executePopupAction('给好友加满牧草', 'ranch', { targetIds, menu: 'WhiteMenu' });
  assert.equal((await fill([first.uid, Number(second.uid)])).ok, false);
  assert.equal((await fill([])).ok, false);
  assert.equal(requests.length, 0);
  assert.deepEqual(await fill([first.uid, first.uid, second.uid]), { ok: false, message: '好友补草确认 1/2 · 仓库牧草存量不足' });
  const detail = await worker.executeFriendAction(second.uid, String(second.qq), 'mcFeed');
  assert.equal(detail.message, '已添加牧草 001 棵');
  assert.equal(detail.ranch.grass, 300);
  assert.equal((await fill([first.uid])).ok, false);
  assert.deepEqual(requests, [first.uid, second.uid, second.uid, first.uid, first.uid, first.uid, first.uid].map((uId) => ({
    appid: '358', uIdx: actor, uId, type: '0', foodnum: '1000',
  })));
  assert.deepEqual(enters, [first.uid, second.uid, second.uid, first.uid]);
  assert.equal(worker.snapshot().opCount, 2);
});

test('工作中的手动补草按好友设置重入并返回最新首页，安全档可读写，休息时只提交补草', async () => {
  const [friend] = roster;
  const session = { uId: actor, qq: '910001', loggedIn: true, now: () => now * 1000, gtk: () => '', authMode: () => 'oauth',
    syncServerUnixSec() {} };
  const calls = [];
  let firstHome = true;
  session.fetch = async (url, init) => {
    const action = new URL(url).pathname.split('/').at(-1);
    const fields = new URLSearchParams(init.body);
    calls.push([action, fields.get('uId'), fields.get('foodnum')]);
    if (action === 'cgi_feed_food') return Response.json({ code: 1, added: 23 });
    if (action === 'cgi_enter') return Response.json({ code: 1, serverTime: { time: now }, animalFood: firstHome ? 5 : 6, stealflag: { 31: firstHome ? 3 : 1 },
      animal: [{ cId: 31, serial: 1, buyTime: now - 300, status: 4, totalCome: 3 },
        { cId: 31, serial: 2, buyTime: now - 300, status: firstHome ? 3 : 4 }],
    });
    if (action === 'cgi_steal_product') return Response.json([[31, 2]]);
    if (action === 'cgi_post_product') {
      firstHome = false;
      return Response.json({ code: 1, animal: [{ cId: 31, status: 4 }] });
    }
    assert.fail(action);
  };
  const options = { ...RANCH_DEFAULTS, oneKeyPreset: '安全', helpScan: false, friendPost: true, autoFeed: true,
    noScrounge: false, friendHelp: false };
  const worker = new AccountWorker(1, session, new CgiClient(session), { animal: id => ({ id, name: '隔离动物' }) }, { push() {} },
    FARM_DEFAULTS, options, { ...GLOBAL_DEFAULTS, safeMode: false, enablePacing: false });
  worker.cachedFriends = [friend];
  worker.workGate = () => () => worker.status.workDomains.ranch.state === 'working';
  worker.ranchFriendCache = () => undefined;
  worker.ranchHelpContext = uid => ({ uId: uid, nowSec: () => now });
  const run = () => worker.executeFriendAction(friend.uid, String(friend.qq), 'mcFeed');

  worker.status.workDomains.ranch.state = 'working';
  const result = await run();
  assert.equal(result.ranch.grass, 6);
  assert.deepEqual(calls.splice(0), [
    ['cgi_feed_food', friend.uid, '1000'], ['cgi_enter', friend.uid, null],
    ['cgi_steal_product', friend.uid, null], ['cgi_post_product', friend.uid, null],
    ['cgi_enter', friend.uid, null],
  ]);

  worker.status.workDomains.ranch.state = 'resting';
  assert.equal((await run()).ok, true);
  assert.deepEqual(calls.splice(0), [['cgi_feed_food', friend.uid, '1000']]);
  worker.status.workDomains.ranch.state = 'idle';
  assert.equal((await run()).ranch.grass, 6);
  assert.deepEqual(calls, [['cgi_feed_food', friend.uid, '1000'], ['cgi_enter', friend.uid, null]]);
});

test('零窝等级好友在休息期补草后重开保留已读草量，手动刷新取得新草量', async () => {
  const [first, second] = roster.slice(0, 2).map(friend => ({ ...friend }));
  const { ctx, engine, state, calls } = ranchCycle({}, [first, second]);
  let grass = 9;
  state.enter = () => ok({ serverTime: { time: now }, items: { 2: { lv: 0 } }, animalFood: grass, animal: [] });
  for (const friend of [first, second]) await engine.inspectFriendPasture(ctx, friend.uid, friend.nick);
  const session = { uId: actor, qq: '910001', loggedIn: true, now: () => now * 1000,
    gtk: () => '', authMode: () => 'oauth',
    async fetch(url, init) {
      assert.ok(new URL(url).pathname.endsWith('/cgi_feed_food'));
      assert.equal(new URLSearchParams(init.body).get('uId'), first.uid);
      return Response.json({ code: 1, added: 4 });
    } };
  const worker = new AccountWorker(1, session, new CgiClient(session), {}, { push() {} }, FARM_DEFAULTS, ctx.ranch,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  worker.ranchEngine = engine;
  worker.status.workDomains.ranch.state = 'resting';
  const result = await worker.executeFriendAction(first.uid, String(first.qq), 'mcFeed');
  assert.equal(result.ok, true);
  assert.equal(result.ranch, undefined);
  calls.length = 0;
  grass = 18;
  const open = friend => engine.inspectFriendPasture(ctx, friend.uid, friend.nick, true);
  assert.equal((await open(second)).data.animalFood, 9);
  assert.equal((await open(first)).data.animalFood, 9);
  assert.deepEqual(calls, []);
  assert.equal((await engine.inspectFriendPasture(ctx, first.uid, first.nick)).data.animalFood, 18);
  assert.equal((await open(first)).data.animalFood, 18);
  assert.deepEqual(calls, [['Enter', first.uid, actor]]);
});

test('零窝等级好友的零时钟回包清除待重读标志并保留有日期的详情', async () => {
  const friend = { ...roster[0] };
  const { ctx, engine, state, calls, advance } = ranchCycle({}, [friend]);
  const inspect = (opening = false) => engine.inspectFriendPasture(ctx, friend.uid, friend.nick, opening);
  const animal = { cId: 31, serial: 1, status: 2, buyTime: now - 60 };
  state.enter = () => ok({ serverTime: { time: now }, items: { 2: { lv: 0 } }, animalFood: 9, animal: [animal] });
  await inspect();
  engine.friendDisplayRereads.set(friend.uid, { kind: 'visit' });
  calls.length = 0;
  advance(15);
  state.enter = () => ok({ serverTime: { time: 0 }, items: { 2: { lv: 3 } }, animalFood: 0, animal: [] });
  const failedRefresh = await inspect(true);
  assert.deepEqual([failedRefresh.data.animalFood, failedRefresh.data.animal[0].cId], [9, 31]);
  assert.equal(engine.friendDisplayRereads.has(friend.uid), false);
  assert.equal(engine.friendObservations.get(friend.uid).observedAt, now);
  assert.equal(engine.friendNestLevels.get(friend.uid), 0);
  const reopened = await inspect(true);
  assert.deepEqual([reopened.data.animalFood, reopened.data.animal[0].cId], [9, 31]);
  assert.deepEqual(calls, [['Enter', friend.uid, actor]]);
});

test('零窝等级好友首次读取返回零时钟后，重开仍补读首页', async () => {
  const friend = { ...roster[0] };
  const { ctx, engine, state, calls } = ranchCycle({}, [friend]);
  const open = () => engine.inspectFriendPasture(ctx, friend.uid, friend.nick, true);
  state.enter = () => ok({ serverTime: { time: 0 }, animal: [] });
  assert.equal(await open(), undefined);
  state.enter = () => ok({ serverTime: { time: now }, items: { 2: { lv: 0 } }, animalFood: 9, animal: [] });
  assert.equal((await open()).data.animalFood, 9);
  assert.deepEqual(calls, [['Enter', friend.uid, actor], ['Enter', friend.uid, actor]]);
});

test('好友窝等级已知时，刷新失败和休息期补草后重开沿用已装载详情', async () => {
  const friend = { ...roster[0] };
  const { ctx, engine, state, calls } = ranchCycle({}, [friend]);
  const inspect = (opening = false) => engine.inspectFriendPasture(ctx, friend.uid, friend.nick, opening);
  const animal = { cId: 31, serial: 1, status: 2, buyTime: now - 60, hungry: true };
  state.enter = () => ok({ serverTime: { time: now }, items: { 2: { lv: 2 } }, animalFood: 9, animal: [animal] });
  await inspect();
  state.enter = () => ok({ serverTime: { time: 0 }, animalFood: 0, animal: [] });
  assert.equal(await inspect(), undefined);
  calls.length = 0;
  assert.equal((await inspect(true)).data.animal[0].cId, 31);
  assert.deepEqual(calls, []);

  const session = { uId: actor, qq: '910001', loggedIn: true, now: () => now * 1000,
    gtk: () => '', authMode: () => 'oauth',
    async fetch(url, init) {
      assert.ok(new URL(url).pathname.endsWith('/cgi_feed_food'));
      assert.equal(new URLSearchParams(init.body).get('uId'), friend.uid);
      return Response.json({ code: 1, added: 4 });
    } };
  const worker = new AccountWorker(1, session, new CgiClient(session), {}, { push() {} }, FARM_DEFAULTS, ctx.ranch,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  worker.ranchEngine = engine;
  worker.status.workDomains.ranch.state = 'resting';
  assert.equal((await worker.executeFriendAction(friend.uid, String(friend.qq), 'mcFeed')).ok, true);
  state.enter = () => ok({ serverTime: { time: now }, animalFood: 18, animal: [{ ...animal, hungry: false }] });
  const reopened = await inspect(true);
  assert.deepEqual([reopened.data.animalFood, reopened.data.animal[0].hungry], [9, false]);
  assert.deepEqual(calls, []);
  assert.equal((await inspect()).data.animalFood, 18);
  assert.deepEqual(calls, [['Enter', friend.uid, actor]]);
});

test('好友窝等级已知时重开详情直接显示已更新的赶产阶段', async () => {
  const friend = { ...roster[0] };
  const { ctx, engine, state, calls } = ranchCycle({ friendHelp: false, noScrounge: true }, [friend]);
  state.enter = () => ok({ serverTime: { time: now }, items: { 2: { lv: 2 } }, animalFood: 9,
    animal: [{ cId: 31, status: 3, statusNext: 4, serial: 1, buyTime: now - 60 }] });
  await engine.refreshAfterManualFeed(ctx, friend, true);
  assert.deepEqual(calls, [['Enter', friend.uid, actor], ['Post', friend.uid, actor]]);
  calls.length = 0;
  const reopened = await engine.inspectFriendPasture(ctx, friend.uid, friend.nick, true);
  assert.deepEqual([reopened.data.animal[0].status, reopened.data.animal[0].statusNext], [4, 3]);
  assert.deepEqual(calls, []);
});

test('多选补草回包尚未到达时换登录 UID，旧读回和下一笔补草都停止', async () => {
  const [first, second] = roster;
  const response = Promise.withResolvers();
  const sent = Promise.withResolvers();
  const targets = [];
  const session = {
    uId: actor, qq: '910001', loggedIn: true, now: () => now * 1000, gtk: () => '', authMode: () => 'oauth',
    async fetch(url, init) {
      assert.ok(new URL(url).pathname.endsWith('/cgi_feed_food'));
      targets.push(new URLSearchParams(init.body).get('uId'));
      sent.resolve();
      return response.promise;
    },
  };
  const worker = new AccountWorker(1, session, new CgiClient(session), {}, { push() {} },
    FARM_DEFAULTS, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false });
  const pending = worker.executePopupAction('给好友加满牧草', 'ranch', { targetIds: [first.uid, second.uid] });
  await sent.promise;
  assert.deepEqual(targets, [first.uid]);
  session.uId = '80000000000000007';
  response.resolve(Response.json({ code: 1, added: 13 }));
  assert.deepEqual(await pending, { ok: false, message: '好友补草确认 0/2 · 账号授权已变更' });
  assert.deepEqual(targets, [first.uid]);
});

test('首位补草已确认后在回读期间更换授权，保留确认数并停止后续目标', async () => {
  const [first, second] = roster;
  const started = Promise.withResolvers();
  const release = Promise.withResolvers();
  const targets = [];
  const session = { uId: '0' + actor, qq: '910001', loggedIn: true, now: () => now * 1000,
    gtk: () => '', authMode: () => 'oauth', async fetch(url, init) {
      assert.ok(new URL(url).pathname.endsWith('/cgi_feed_food'));
      targets.push(new URLSearchParams(init.body).get('uId'));
      return Response.json({ code: 1, added: 13 });
    } };
  const worker = new AccountWorker(1, session, new CgiClient(session), {}, { push() {} },
    FARM_DEFAULTS, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false });
  worker.refreshFriendAfterFeed = async () => { started.resolve(); return release.promise; };
  const fill = targetIds => worker.executePopupAction('给好友加满牧草', 'ranch', { targetIds });
  assert.equal((await fill([actor])).ok, false);
  assert.deepEqual(targets, []);
  const pending = fill([first.uid, second.uid]);
  await started.promise;
  worker.clearRanchSession();
  release.resolve(undefined);
  assert.deepEqual(await pending, { ok: false, message: '好友补草确认 1/2 · 账号授权已变更' });
  assert.deepEqual(targets, [first.uid]);
});

test('好友回包时钟为零时不覆盖观察记录，补草后也不据此清理', async () => {
  const friend = { ...roster[0] };
  const { ctx, calls, engine, state, advance } = ranchCycle({ noScrounge: true, friendPost: false }, [friend]);
  const saved = [];
  ctx.friendCache = { load: () => [], save: row => saved.push(row), remove: assert.fail };
  state.enter = () => ok({ serverTime: { time: now }, user: { exp: 600 }, animal: [] });
  await engine.inspectFriendPasture(ctx, friend.uid, friend.nick);
  assert.equal(saved.length, 1);
  assert.equal(friend.ranchLevel, 2);
  calls.length = 0;
  advance(30);
  state.enter = () => ok({ serverTime: { time: '0' }, user: { exp: 0 }, badinfo: [{ num: 2 }, { num: 2 }], animal: [] });
  assert.equal(await engine.refreshAfterManualFeed(ctx, friend, true), undefined);
  assert.deepEqual(calls, [['Enter', friend.uid, actor]]);
  assert.equal(saved.length, 1);
  assert.equal(saved[0].observedAt, now);
  assert.equal(friend.ranchLevel, 2);
});

test('从 Animals 恢复后打开详情按末行日期补读，手动刷新始终读牧场', async () => {
  const [first, second, third] = roster;
  const account = upsertAccount('919072', '离线详情', 0, '', actor);
  const date = '2026-12-08T18:00:00.000';
  const zero = '1899-12-30T00:00:00.000';
  const rows = [first, second, third].flatMap((friend, i) => [0, 1].map(index => ({
    uId: friend.uid, sId: (101 + index) * 100000 + 45900, AnimalID: 31 + index + (i < 2 && index === 0 ? 100000 : 0),
    NowStatus: index ? 3 : 2, NextStatus: 4, HouseType: false, HarvestTime: date,
    UpdateTime: index === i ? zero : date,
  })));
  assert.equal(importDesktopAnimals(account.id, actor, rows, false, now).imported, 3);
  const session = { uId: actor, qq: account.qq, loggedIn: true, now: () => now * 1000,
    gtk: () => '', authMode: () => 'oauth', syncServerUnixSec() {} };
  const calls = [];
  session.fetch = async (url, init) => {
    if (new URL(url).pathname.endsWith('/cgi_enter')) {
      calls.push(new URLSearchParams(init.body).get('uId'));
      return Response.json({ serverTime: { time: now }, user: { nick: '实时首页' }, animal: [] });
    }
    return Response.json({ farmlandStatus: [] });
  };
  const worker = new AccountWorker(account.id, session, new CgiClient(session),
    { crop: () => undefined, animal: id => id === 31 ? { name: String(id), house: 'wo' } : undefined },
    { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false });
  worker.cachedFriends = [first, second, third];
  const inspect = (friend, opening) => worker.inspectFriend(friend.uid, String(friend.qq), friend.uid, opening);
  const cached = (await inspect(first, true)).ranch;
  assert.equal(cached.userName, first.nick);
  assert.deepEqual(cached.animals.map(row => [row.serial, row.cId, row.stage]), [[1, 31, 5], [2, 32, 3]]);
  assert.deepEqual(cached.animals.map(row => row.house), ['wo', 'pe']);
  assert.deepEqual(calls, []);
  const clockContext = worker.ranchFriendWorkContext(actor, () => true);
  clockContext.ranch = { ...clockContext.ranch, autoFeed: false, friendPost: true, lowLevel: false };
  const deadline = Date.parse(date + '+08:00') / 1000;
  clockContext.nowSec = () => deadline + 90 * 86400;
  worker.ranchEngine.applyFarmFriendTiming(clockContext, eligible => {
    assert.ok(eligible.has(first.uid));
    return { wake: [first.uid], inactive: [] };
  });
  assert.deepEqual((await inspect(first, true)).ranch.animals, cached.animals);
  assert.deepEqual(calls, []);
  assert.equal(worker.ranchEngine.friendClockWork(clockContext, first, false), 'wake');
  clockContext.nowSec = () => deadline - 10;
  for (const friend of [first, third]) worker.ranchEngine.friendClockWork(clockContext, friend, false);
  assert.equal((await inspect(third, true)).ranch.userName, third.nick);
  clockContext.nowSec = () => deadline;
  assert.equal(worker.ranchEngine.friendClockWork(clockContext, first, false), 'wake');
  assert.equal(worker.ranchEngine.friendClockWork(clockContext, third, false), 'visit');
  assert.deepEqual((await inspect(first, true)).ranch.animals, cached.animals);
  assert.deepEqual(calls, []);
  assert.equal((await inspect(second, true)).ranch.userName, '实时首页');
  assert.equal((await inspect(third, true)).ranch.userName, '实时首页');
  assert.equal((await inspect(first, false)).ranch.userName, '实时首页');
  assert.equal(worker.ranchEngine.pendingFriendWakeReads.has(first.uid), false);
  assert.deepEqual(calls, [second.uid, third.uid, first.uid]);
});

test('手动查看好友牧场读取准确的目标 UID 并保存读取记录，独立写入入口不发包', async () => {
  const [friend] = roster;
  let pastureClock = now;
  let guardFields = '"guard":{"name":"巡护员甲","striketime":5},';
  let nestLevel = 2;
  let pastureResponse;
  const session = { uId: actor, qq: '910001', loggedIn: true, now: () => now * 1000, gtk: () => '', authMode: () => 'oauth',
    syncServerUnixSec() {} };
  let farmTime = now;
  session.farmNow = () => farmTime * 1000;
  const outputPlaces = [];
  const requests = [];
  session.fetch = async (url, init) => {
    if (new URL(url).pathname.endsWith('/cgi_farm_getFriendList')) {
      return Response.json([{ pf: true, uId: friend.uid, uin: friend.qq, pastrueExp: 600 }]);
    }
    if (new URL(url).searchParams.get('act') === 'getOutput') {
      outputPlaces.push(new URLSearchParams(init.body).get('place'));
      return Response.json({ ecode: 0 });
    }
    if (new URL(url).pathname.endsWith('/cgi_enter')) {
      const fields = Object.fromEntries(new URLSearchParams(init.body));
      delete fields.farmTime;
      requests.push(fields);
      if (pastureResponse) return Response.json(pastureResponse);
      return new Response(`{${guardFields}"serverTime":{"time":${pastureClock}},"user":{"nick":"好友牧场","exp":${pastureClock ? '9007199254741591' : '1200'},"level":99,"pastrueExp":2000},"badinfo":[{"num":9007199254740997},{"num":"+$100000002"}],
        "items":{"2":{"lv":${nestLevel}}},"animal":[{"serial":1,"cId":32,"status":3,"buyTime":0},{"serial":260,"cId":31,"status":9007199254740997,"buyTime":-1},
          {"serial":6,"cId":32,"status":"+$100000003","buyTime":1}]}`);
    }
    return Response.json({ user: { exp: 13200, level: 10 }, farmlandStatus: [
      { a: 31, b: 0 }, null, { a: 31, b: 8, h: 0, q: now - 100 }, { a: 0, b: 6 },
    ] });
  };
  const account = upsertAccount('910021', '牧场查看测试', 0, '', actor);
  const worker = new AccountWorker(account.id, session, new CgiClient(session), {
    animal: id => id === 32 ? { name: '测试动物', house: 'pe', stageTexts: ['幼仔', '成长', '生产期'] } : undefined,
    crop: () => ({ name: '测试作物', matureSeconds: 100 }),
  }, { push() {} },
    FARM_DEFAULTS, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false });
  await worker.refreshRanchFriendRoster(() => true);
  assert.equal(worker.cachedFriends[0].ranchLevel, 2);
  const view = await worker.inspectFriend(friend.uid, String(friend.qq));
  assert.equal(view.farm.level, 11);
  assert.deepEqual(view.farm.lands.map(l => [l.place, l.seedName, l.state, l.dry]), [
    [0, '空地', '空地', false], [2, '测试作物', '阶段8', true], [3, '空地', '空地', false],
  ]);
  assert.equal(view.ranch.userName, '好友牧场');
  assert.equal(view.ranch.hunter, '巡护员甲');
  assert.equal(view.ranch.level, 1);
  assert.equal(worker.snapshot().ranch.friends[0].level, 1);
  assert.deepEqual([view.ranch.mosquito, view.ranch.poop], [5, 2]);
  assert.deepEqual(view.ranch.animals, [
    { serial: 4, cId: 31, name: '动物#31', house: 'wo', stage: 5, state: '阶段5' },
    { serial: 6, cId: 32, name: '测试动物', house: 'pe', stage: 3, state: '生产期' },
  ]);
  for (const kind of ['mcPost', 'mcSteal', 'mcPoop', 'mcMosquito']) {
    assert.equal((await worker.executeFriendAction(friend.uid, String(friend.qq), kind, 4)).ok, false);
  }
  assert.deepEqual(requests, [{ appid: '358', uIdx: actor, uId: friend.uid, flag: '1', newitem: '2' }]);
  assert.deepEqual(loadRanchFriendObservations(account.id, actor).map(({ uid, observedAt }) => [uid, observedAt]), [[friend.uid, now]]);
  const prior = loadRanchFriendObservations(account.id, actor);
  pastureResponse = { user: { exp: 0 }, animal: [], guard: null };
  assert.equal((await worker.inspectFriend(friend.uid, String(friend.qq))).ok, false);
  assert.deepEqual(loadRanchFriendObservations(account.id, actor), prior);
  pastureResponse = undefined;
  assert.deepEqual(outputPlaces, []);
  farmTime++;
  pastureClock = 0;
  assert.equal((await worker.inspectFriend(friend.uid, String(friend.qq))).ranch.level, 1);
  assert.equal(worker.cachedFriends[0].ranchLevel, 1);
  assert.deepEqual(outputPlaces, ['2']);
  pastureClock = now;
  guardFields = '';
  assert.equal((await worker.inspectFriend(roster[1].uid, String(roster[1].qq))).ranch.hunter, '');
  assert.equal((await worker.inspectFriend(friend.uid, String(friend.qq))).ranch.hunter, '巡护员甲');
  guardFields = '"guard":null,';
  assert.equal((await worker.inspectFriend(friend.uid, String(friend.qq))).ranch.hunter, '');
  const open = () => worker.inspectFriend(friend.uid, String(friend.qq), friend.uid, true);
  const before = requests.length;
  assert.deepEqual((await open()).ranch.animals, view.ranch.animals);
  assert.equal(requests.length, before);
  nestLevel = 0;
  await worker.inspectFriend(friend.uid, String(friend.qq));
  assert.equal(requests.length, before + 1);
  await open();
  assert.equal(requests.length, before + 1);
  nestLevel = 2;
  await worker.inspectFriend(friend.uid, String(friend.qq));
  await open();
  assert.equal(requests.length, before + 2);
  pastureClock = 0;
  await worker.inspectFriend(friend.uid, String(friend.qq));
  pastureClock = now;
  await open();
  assert.equal(requests.length, before + 3);
  worker.clearRanchSession();
  await open();
  assert.equal(requests.length, before + 4);
  for (const [body, expected] of [[{ ecode: -7, animal: [] }, false], [{ serverTime: { time: now } }, true],
    [{ animal: [] }, false], [{ serverTime: { time: now }, animal: [] }, true],
    [{ ecode: -7, code: 0, serverTime: { time: now }, animalFood: 9, animal: [] }, true]]) {
    pastureResponse = body;
    const result = await worker.inspectFriend(friend.uid, String(friend.qq));
    assert.equal(result.ok, expected);
    if (body.animalFood === 9) assert.equal(result.ranch.grass, 9);
  }
  pastureResponse = undefined;
  await worker.inspectFriend(friend.uid, String(friend.qq));
  const populated = loadRanchFriendObservations(account.id, actor).find(row => row.uid === friend.uid);
  assert.notEqual(populated.selectedAnimal, null);
  pastureResponse = { serverTime: { time: now }, user: { exp: 600 } };
  await worker.inspectFriend(friend.uid, String(friend.qq));
  const partial = loadRanchFriendObservations(account.id, actor).find(row => row.uid === friend.uid);
  assert.equal(partial.signature, populated.signature);
  assert.equal(partial.selectedAnimal, populated.selectedAnimal);
  pastureResponse.animal = [];
  await worker.inspectFriend(friend.uid, String(friend.qq));
  const empty = loadRanchFriendObservations(account.id, actor).find(row => row.uid === friend.uid);
  assert.notEqual(empty.signature, populated.signature);
  assert.equal(empty.selectedAnimal, null);

  pastureResponse = undefined;
  await worker.inspectFriend(friend.uid, String(friend.qq));
  pastureResponse = { serverTime: { time: now }, animal: [], badinfo: [{ num: 1 }] };
  const limitedBadInfo = await worker.inspectFriend(friend.uid, String(friend.qq));
  assert.deepEqual([limitedBadInfo.ranch.mosquito, limitedBadInfo.ranch.poop], [1, 2]);
});

test('好友详情在部分首页中保留窝等级，按窝而非棚决定是否跳过重读标志', async () => {
  const friend = { ...roster[0] };
  const { ctx, engine, state, calls } = ranchCycle({}, [friend]);
  const serverTime = { time: now };
  const animal = { cId: 31, buyTime: now - 60, serial: 1, status: 2, statusNext: 3, growTimeNext: 20 };
  const inspect = (opening = false) => engine.inspectFriendPasture(ctx, friend.uid, friend.nick, opening);
  state.enter = () => ok({ serverTime, items: { 2: { lv: 4 }, 3: { lv: 7 } }, animal: [animal] });
  await inspect();
  state.enter = () => ok({ serverTime, animalFood: 9 });
  const partial = await inspect();
  assert.deepEqual([partial.data.animal[0].cId, partial.data.animalFood], [31, 9]);

  engine.friendDisplayRereads.set(friend.uid, { kind: 'visit' });
  calls.length = 0;
  assert.equal((await inspect(true)).data.animal[0].cId, 31);
  assert.deepEqual(calls, []);
  assert.equal(engine.friendDisplayRereads.has(friend.uid), true);

  state.enter = () => ok({ serverTime, items: { 3: { lv: 7 } } });
  await inspect();
  engine.friendDisplayRereads.set(friend.uid, { kind: 'visit' });
  calls.length = 0;
  state.enter = () => ok({ serverTime, animal: [{ ...animal, cId: 32 }] });
  assert.equal((await inspect(true)).data.animal[0].cId, 32);
  assert.deepEqual(calls, [['Enter', friend.uid, actor]]);

  state.enter = () => ok({ serverTime, items: null });
  await inspect();
  engine.friendDisplayRereads.set(friend.uid, { kind: 'visit' });
  calls.length = 0;
  assert.equal((await inspect(true)).data.animal[0].cId, 32);
  assert.deepEqual(calls, []);
});

test('部分首页取得非零窝等级后，Animals 详情直接显示已经恢复的动物', async () => {
  const friend = { ...roster[0] };
  const { ctx, engine, state, calls } = ranchCycle({}, [friend]);
  const account = upsertAccount('910218', '部分详情窝等级', 0, '', actor);
  assert.equal(importDesktopAnimals(account.id, actor, [{
    uId: friend.uid, sId: 10246000, AnimalID: 31, NowStatus: 1, NextStatus: 3, HouseType: true,
    HarvestTime: '2026-12-08T18:10:00', UpdateTime: '1899-12-30T00:00:00',
  }], false, now).imported, 1);
  ctx.friendCache = {
    load: () => loadRanchFriendObservations(account.id, actor),
    save: row => saveRanchFriendObservation(account.id, actor, row),
  };
  state.enter = () => ok({ serverTime: { time: now }, items: { 2: { lv: 5 } }, animalFood: 9 });
  const inspect = (opening = false) => engine.inspectFriendPasture(ctx, friend.uid, friend.nick, opening);
  const loaded = await inspect();
  assert.deepEqual([loaded.desktopRows[0].cId, loaded.data.animalFood], [31, 9]);

  engine.friendDisplayRereads.set(friend.uid, { kind: 'visit' });
  calls.length = 0;
  const reopened = await inspect(true);
  assert.deepEqual([reopened.desktopRows[0].cId, reopened.data.animalFood], [31, 9]);
  assert.deepEqual(calls, []);
  assert.equal(engine.friendDisplayRereads.has(friend.uid), true);
});

test('牧场名册按原始数字文本区分整数、定点小数与带指数的昵称', async () => {
  const examples = [
    ['1e-6', '1E-6'], ['1.2e-5', '1'], ['1e-4', '0'], ['-0.5', '-0'], ['-0.0000', '0'],
    ['9.999999999999999', '10'], ['1e15', '1E15'], ['1000000000000000', '1000000000000000'],
    ['1000000000000000.0', '-844674407370955'], ['1000000000000000.0000', '100000000000000'],
    ['1000000000000000.0e0', '1E15'], ['1.23e16', '1'], ['1e-310', '9'], ['1e309', 'INF'],
    ['"1e-6"', '1e-6'], ['{"userName":1.5}', '{"userName":1.5}'],
  ];
  const body = '[' + examples.map(([token], i) => `{"uId":${100 + i},"pf":true,"userName":${token}}`).join(',') + ']';
  for (const raw of [body, `callback(${body});`]) {
    const cgi = new CgiClient({ now: () => now * 1000, gtk: () => '', fetch: async () => new Response(raw) });
    const reply = await cgi.getPastureFriendList();
    assert.deepEqual(parseRanchFriends(reply.data, actor).map(row => row.nick), examples.map(([, name]) => name));
  }
});

test('农牧好友名单从 JSON 和 JSONP 保留相邻的未加引号长 UID', async () => {
  const [first, second] = roster;
  const body = `[{"uId":${first.uid},"uin":${first.qq},"pf":true,"userName":9007199254740993,"pastrueExp":9007199254741191},{"uId":${second.uid},"uin":${second.qq}},{"uId":123}]`;
  const cgi = new CgiClient({ now: () => now * 1000, gtk: () => '', async fetch(url) {
    return new Response(new URL(url).hostname.startsWith('mc.') ? body : `callback(${body});`);
  } });
  const [ranch, farm] = await Promise.all([cgi.getPastureFriendList(), cgi.getFarmFriendList()]);
  for (const reply of [ranch, farm]) {
    assert.deepEqual(reply.data.map((row) => row.uId), [first.uid, second.uid, 123]);
  }
  assert.equal(ranch.data[0].pastrueExp, '9007199254741191');
  const [friend] = parseRanchFriends(ranch.data, actor);
  assert.equal(friend.ranchLevel, 0);
  assert.equal(friend.nick, '9007199254740993');
});
