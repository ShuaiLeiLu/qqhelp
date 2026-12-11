import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { confirmedFriendFish, desktopFriendFishMaturesAt, desktopFriendFishSlots } from '../src/workers/modules/fishHarvest.ts';

const actor = '80000000000000001';
const owner = '80000000000000002';
const qq = 900002;
const now = 1_800_000_000;
const ok = (data) => ({ ok: true, data, raw: JSON.stringify(data), message: 'ok' });
const fish = (id) => id === 4 || id === 5 ? { couponPrice: id === 5 ? 30 : 0, growthSeconds: [10, 20, 60] } : undefined;
const row = (i, changes = {}) => ({ i, fid: 5, p: now - 60, o: 5, l: 4, s: '', ...changes });
const getSlots = (rows, coupon = false) => desktopFriendFishSlots(rows, actor, coupon, fish);
const maturesAt = (rows, observedAt = now, after) => desktopFriendFishMaturesAt(rows, actor, true, fish, observedAt, after);

test('好友鱼塘按 o、60% 向上取整阈值、已捞 UID 和鱼种目录筛选零基槽位', () => {
  const rows = [
    null, row(0, { g: 3 }), row(1, { g: 4, o: 0 }),
    row(2, { l: 3 }), row(3, { o: 4, l: 3 }), row(4, { s: `56,${actor},3` }),
    row(5, { fid: 4, isDq: 1 }), row('6', { isDq: 0, o: '5', l: '4' }),
    row(6), row(7, { fid: 99, isDq: 1 }), row(-1), row(8, { fid: 0 }),
  ];
  assert.deepEqual(getSlots(rows), [0, 5, 6, 7]);
  assert.deepEqual(getSlots(rows, true), [0, 6]);
});

test('仅因鱼塘到期访友时，从 p 加目录时长判断到期，再按原版余量规则收集整批槽位', () => {
  const later = row(1, { p: now - 59, g: 4 });
  assert.equal(maturesAt([later]), now + 1);
  assert.equal(maturesAt([later, row(0)]), now);
  assert.equal(maturesAt([later, row(0, { s: actor })]), now + 1);
  assert.equal(maturesAt([later, row(0, { p: now - 66, o: 0, l: 0 })]), now + 1);
  assert.equal(maturesAt([later, row(0, { p: now - 65, o: 0, l: 0 })]), now - 5);
  assert.equal(maturesAt([later, row(0)], now, now), now + 1);
  assert.deepEqual(getSlots([later, row(0)], true), [1, 0]);
});

test('批量响应仅确认逐槽 code=1，支持对象和数组并排除空、非好友及已收过的响应', () => {
  const accepted = { code: '1', index: '0', o: 5, l: 2 };
  const confirm = (reply, slots = [0, 6]) => [...confirmedFriendFish(reply, slots)];
  assert.deepEqual(confirm(ok({ ...accepted, status: { o: 2, l: 1 } })), [[0, { amount: 2, remaining: 1 }]]);
  assert.deepEqual(confirm(ok([
    accepted, accepted, { code: 0, index: 6 }, { code: 1 }, { code: 1, index: 7 }, { fid: 5, index: 6 },
  ])), [[0, { amount: 5, remaining: 2 }]]);
  assert.deepEqual(confirm(ok([])), []);
  assert.deepEqual(confirm({ ...ok(accepted), notFriend: true }), []);
  assert.deepEqual(confirm({ ...ok(accepted), raw: '您已经收过了' }), []);
});

function friendCycle(data, result, options = {}, whitelist = [], roster = [{ uId: owner, uin: qq, userName: '好友', exp: 42000 }]) {
  const requests = [];
  const actions = [];
  const logs = [];
  let observed = now;
  const unavailable = { ok: false, data: null, raw: '', message: '' };
  const cgi = new Proxy({
    getFarmFriendList: async () => { requests.push(['GetFriend']); return ok(roster); },
    callNC: async name => {
      if (name !== 'NCInvitList') return unavailable;
      requests.push([name]);
      return ok({ ecode: 0, list: [] });
    },
    farmStatusFilter: async (_actor, uidList) => ok({ status: Object.fromEntries(uidList.split(',').filter(Boolean).map(uid => [uid, { 6: observed }])) }),
    getPastureFriendList: async () => { throw new Error('农场不能读取牧场名单'); },
    farmGetFriendIndex: async (...ids) => {
      requests.push(['GetFriendFarm', ...ids]);
      return ok({ farmlandStatus: [{ a: 0, b: 0 }], fish: [row(99)] });
    },
    callNCOnce: async (name, params) => {
      if (name !== 'FishSteal') return unavailable;
      requests.push([name, params]);
      return result;
    },
    getFriendFishIndex: async (...ids) => {
      requests.push(['MyFish', ...ids]);
      return ok(typeof data === 'function' ? data(observed) : data);
    },
  }, { get: (target, key) => target[key] ?? (async () => unavailable) });
  return {
    requests, actions, logs, engine: new FarmEngine(), advance: (seconds) => { observed += seconds; },
    ctx: {
      uId: actor, qq: '900001', cgi, gamedata: { crop: () => undefined, fish, wishStarEventActive: () => false },
      farm: { ...FARM_DEFAULTS, closeLoginSign: true, helpScan: true, autoAcceptFriends: false, myHelp: false, noWish: true,
        friendHelp: false, noScrounge: true, autoBad: false, noFish: false, onlyDqFish: true,
        scanFriendRest: false, scanFriendDelayLow: 1, scanFriendDelayHigh: 1, ...options },
      global: { ...GLOBAL_DEFAULTS, safeMode: false }, whiteList: new Set(whitelist),
      rawFarmIndex: null, rawTimeLands: [], rawFishList: [], rawMussel: null,
      rawHive: null, rawWish: null, rawEssence: null,
      nowSec: () => observed, log: (_scope, message) => logs.push(message), noteAction: (action) => actions.push(action),
      onAuthExpired: (message) => actions.push(message), onStrike() {},
    },
  };
}

test('农场工作入口从农场名单读取好友 MyFish，一笔提交两个槽，只统计服务器确认的一个', async () => {
  const fixture = friendCycle({ open: 1, fish: [row(0), row(3, { fid: 4 }), row(6)] },
    ok([{ code: 1, index: 0 }, { code: 0, index: 6 }]), { autoAcceptFriends: true });
  assert.equal(await fixture.engine.runCycle(fixture.ctx), true);
  assert.deepEqual(fixture.requests, [
    ['GetFriend'],
    ['MyFish', owner, actor, String(qq)],
    ['FishSteal', { ownerId: owner, uIdx: actor, uinX: String(qq), place: '', index: '0,6', flag: 2 }],
    ['NCInvitList'], ['GetFriend'],
  ]);
  assert.deepEqual(fixture.actions, ['偷取好友的鱼']);
  assert.ok(fixture.logs.some((message) => message.includes('偷取 1 次')));
});

test('只用开通鱼塘的 MyFish 列表，白名单和禁偷鱼设置阻止读写', async () => {
  for (const fixture of [
    friendCycle({ open: 1, f: [row(0)] }, ok([])),
    friendCycle({ open: 1, fish: [] }, ok([])),
    friendCycle({ open: 0, fish: [row(0)] }, ok([])),
  ]) {
    await fixture.engine.runCycle(fixture.ctx);
    assert.deepEqual(fixture.requests, [['GetFriend'], ['MyFish', owner, actor, String(qq)]]);
    assert.deepEqual(fixture.actions, []);
  }
  for (const [options, white] of [[{ noFish: true }, []], [{ ncWhiteNoHelp: false }, [qq]]]) {
    const fixture = friendCycle({ open: 1, fish: [row(0)] }, ok([]), { friendHelp: true, ...options }, white);
    await fixture.engine.runCycle(fixture.ctx);
    assert.deepEqual(fixture.requests, [['GetFriend'], ['GetFriendFarm', owner, String(qq)]]);
  }
});

test('偷鱼回包发现关系失效会跳过后续巡检，授权过期终止工作', async () => {
  const missing = friendCycle({ open: 1, fish: [row(0)] }, { ...ok({}), notFriend: true });
  await missing.engine.runCycle(missing.ctx);
  missing.engine.resetCooldowns();
  await missing.engine.runCycle(missing.ctx);
  assert.deepEqual(missing.requests.map(([name]) => name), ['GetFriend', 'MyFish', 'FishSteal']);
  assert.deepEqual(missing.actions, []);

  const expired = friendCycle({ open: 1, fish: [row(0)] }, { ...ok({}), message: '授权已过期', authExpired: true });
  assert.equal(await expired.engine.runCycle(expired.ctx), false);
  assert.deepEqual(expired.actions, ['授权已过期']);
});

test('好友 MyFish 和 FishSteal 实际 CGI 保留身份参数，写入超时只发送一次', async () => {
  const attempts = [];
  const cgi = new CgiClient({ now: () => now * 1000, gtk: () => '', async fetch(url, init) {
    const form = Object.fromEntries(new URLSearchParams(init.body));
    attempts.push([url, form.ownerId, form.uIdx, form.uinX, form.place, form.index, form.flag]);
    const data = url.endsWith('cgi_fish_index') ? { open: 1, fish: [] } : { ecode: -10000 };
    return { ok: true, text: async () => JSON.stringify(data) };
  } });
  assert.equal((await cgi.getFriendFishIndex(owner, actor, String(qq))).ok, true);
  const reply = await cgi.callNCOnce('FishSteal', { ownerId: owner, uIdx: actor, uinX: qq, place: '', index: '0,6', flag: 2 });
  assert.equal(reply.ok, false);
  assert.deepEqual(attempts, [
    ['https://nc.qzone.qq.com/cgi-bin/cgi_fish_index', owner, actor, String(qq), undefined, undefined, undefined],
    ['https://nc.qzone.qq.com/cgi-bin/cgi_fish_steal', owner, actor, String(qq), '', '0,6', '2'],
  ]);
});

test('巡检覆盖第 13 位以后符合等级的好友，过滤本人、重复项和无法保真传输的 UID', async () => {
  const friends = Array.from({ length: 15 }, (_, i) => ({
    uId: String(80000000000000100n + BigInt(i)),
    uin: 900100 + i,
    userName: `好友 ${i}`,
    exp: i === 0 ? '599' : '600',
  }));
  const fixture = friendCycle({ open: 1, fish: [] }, ok([]), { lowLevel: true, lowLevelValue: 2 }, [], [
    ...friends, friends[14], { uId: actor, uin: 900001 }, { uId: Number(owner), uin: 11022344, exp: 42000 },
  ]);
  await fixture.engine.runCycle(fixture.ctx);
  assert.deepEqual(fixture.requests.slice(1), friends.slice(1).reverse().map(({ uId, uin }) => ['MyFish', uId, actor, String(uin)]));
});

test('缓存的鱼到期后在常规名单周期内单独回读好友鱼塘，读取新余量后提交且不重复访问', async () => {
  const growing = row(0, { p: now - 30, o: 0, l: 10 });
  const fixture = friendCycle((time) => ({ open: 1, fish: [time < now + 30 ? growing : row(0, { p: growing.p })] }),
    ok([{ code: 1, index: 0, o: 5, l: 1 }]), { friendHelp: true });
  await fixture.engine.runCycle(fixture.ctx);
  fixture.engine.resetCooldowns();
  await fixture.engine.runCycle(fixture.ctx);
  fixture.advance(29);
  await fixture.engine.runDueFarmFriends(fixture.ctx);
  assert.deepEqual(fixture.requests.map(([name]) => name), ['GetFriend', 'GetFriendFarm', 'MyFish']);
  fixture.advance(1);
  await fixture.engine.runDueFarmFriends(fixture.ctx);
  await fixture.engine.runDueFarmFriends(fixture.ctx);
  assert.deepEqual(fixture.requests.map(([name]) => name), ['GetFriend', 'GetFriendFarm', 'MyFish', 'MyFish', 'FishSteal']);
  assert.deepEqual(fixture.actions, ['偷取好友的鱼']);
});
