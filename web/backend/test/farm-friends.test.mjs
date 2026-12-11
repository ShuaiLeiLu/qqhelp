import assert from 'node:assert/strict';
import { deflateSync } from 'node:zlib';
import { decodeDesktopPlantingSettings } from '../src/desktopPlantingImport.ts';
import { mkdtempSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { deleteAccount, farmFriendObservationStore, loadOptions, openDb, saveOptions, upsertAccount } from '../src/db.ts';
import { decodeDesktopDaily, importDesktopDaily } from '../src/desktopDailyImport.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { desktopJsonKeyHash } from '../src/qq/desktopJsonKey.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { FarmFriendLimits } from '../src/workers/modules/farmFriendLimits.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import {
  farmSmallHandStatus, nativeSmallHandFriends, parseFarmFriendRoster,
  farmFriendActivityDays, farmFriendActivityTime, farmFriendCleanupAge, farmFriendCleanupThreshold, farmSmallHandWork, freshFriendLand, friendCropMaturesBy,
} from '../src/workers/modules/farmFriends.ts';
import {
  canOfferFriendTribute, canStealFriendCrop, friendHasFedDog, friendSeasonCropAllowed,
  hasFriendSeasonLimit, readFriendCropSteal, readFriendSeasonSeeds,
} from '../src/workers/modules/friendCrops.ts';

const actor = '80000000000000001';
test('好友等级匹配原版累计升级门槛、低位读取和有符号溢出回放', () => {
  for (const [exp, expected] of [
    [0, 0], [199, 0], [200, 1], [599, 1], [600, 2], [1199, 2], [1200, 3],
    [2147483622, 4633], [2147483623, 1], [2147483647, 1], [2147483648, 0],
    ['4294967496', 1], ['9007199254741192', 1],
  ]) {
    const [friend] = parseFarmFriendRoster([{ uId: '101', uin: '202', exp }], actor, '1');
    assert.equal(friend.farmLevel, expected, String(exp));
  }
});
test('农场名册保留 userName 空格和空值', () => {
  for (const [fields, expected] of [
    [{ userName: ' 甲 ' }, ' 甲 '], [{ userName: '' }, ''], [{ userName: null }, ''], [{}, ''],
  ]) {
    const [friend] = parseFarmFriendRoster([{
      uId: '101', uin: '202', nick: '别名', nickname: '备用昵称', ...fields,
    }], actor, '1');
    assert.equal(friend.nick, expected);
  }
});
test('农场小手从已解析回包的 status 对象取好友键', () => {
  const status = { '80000000000000001': { last: 123 } };
  assert.deepEqual(farmSmallHandStatus({ ok: true, data: { status } }), status);
  for (const value of [JSON.stringify(status), null, []]) {
    assert.equal(farmSmallHandStatus({ ok: true, data: { status: value } }), undefined);
  }
});
test('小手回包键散列冲突时按 UTF-16 码元顺序派发', () => {
  const first = { uid: 'Z\u0400' };
  const second = { uid: 'ay' };
  assert.equal(desktopJsonKeyHash(first.uid), desktopJsonKeyHash(second.uid));
  for (const rows of [[second, first], [first, second]]) {
    const status = Object.fromEntries(rows.map(row => [row.uid, {}]));
    assert.deepEqual(nativeSmallHandFriends(rows, status), [first, second]);
  }
});
const friends = [
  { uId: '80000000000000002', uin: '910002', userName: '甲', exp: 1200 },
  { uId: '80000000000000003', uin: '910003', userName: '乙', exp: 1200 },
  { uId: '80000000000000004', uin: '910004', userName: '丙', exp: 1200 },
];
const start = 1_800_000_000;
const ok = (data) => ({ ok: true, data, raw: JSON.stringify(data), message: 'ok' });
const failed = { ok: false, data: null, raw: '', message: '' };
const crop = (id) => id === 1 ? { id, name: '作物', matureSeconds: 600, seedLand: 1, sellPrice: 30 } : undefined;

function farmCycle(farm = {}) {
  let clock = start;
  const requests = [];
  const errors = [];
  const actions = [];
  const state = {
    hand: (uidList) => ok({ status: Object.fromEntries(uidList.split(',').filter(Boolean).map(uid => [uid, {}])) }),
    land: () => ok({ farmlandStatus: [{ a: 0, b: 0 }] }),
    roster: () => ok(friends),
    steal: (places) => ok(places.map((farmlandIndex) => ({ farmlandIndex, code: 1 }))),
    help: undefined,
    pond: () => ok({ open: 0 }),
    fishSteal: () => failed,
    season: () => ok({ ecode: 0, seedList: [] }),
    tributeCheck: () => ok({ ecode: 0 }),
    tribute: () => ok({ cost: -1 }),
    remove: () => ok({ ecode: 0 }),
    invite: () => ok({ ecode: 0, list: [] }),
    accept: () => ok({ ecode: 0 }),
  };
  const cgi = new Proxy({
    getFarmFriendList: async () => { requests.push(['GetFriend']); return state.roster(); },
    farmStatusFilter: async (...args) => { requests.push(['GetHelp', ...args]); return state.hand(args[1]); },
    farmGetFriendIndex: async (...args) => { requests.push(['土地', ...args]); return state.land(args[0], clock); },
    getFriendFishIndex: async (...args) => { requests.push(['MyFish', ...args]); return state.pond(args[0]); },
    farmClearWeed: async (...args) => { if (!state.help) return failed; requests.push(['ClearWeed', ...args]); return state.help(...args); },
    farmSpraying: async (...args) => { if (!state.help) return failed; requests.push(['Spraying', ...args]); return state.help(...args); },
    farmWater: async (...args) => { if (!state.help) return failed; requests.push(['Water', ...args]); return state.help(...args); },
    farmStealBatch: async (...args) => { requests.push(['Scrounge', ...args]); return state.steal(args[0]); },
    getFarmIndex: async () => { requests.push(['GetMyFarm']); return ok({ farmlandStatus: [] }); },
    callNC: async (name, params) => {
      if (name === 'NCHBHome') { requests.push([name]); return state.season(); }
      if (name === 'NCInvitList') { requests.push([name]); return state.invite(); }
      if (name !== 'NCCheckSG') return failed;
      requests.push([name, params]);
      return state.tributeCheck();
    },
    callNCOnce: async (name, params) => {
      if (name === 'FishSteal') { requests.push([name, params]); return state.fishSteal(params); }
      if (name === 'NCDelFri') { requests.push([name, params]); return state.remove(params.fuin); }
      if (name !== 'NCDoSG') return failed;
      requests.push([name, params]);
      return state.tribute();
    },
    farmAcceptFriend: async (fuin, t, id = 1) => { requests.push(['NCAcceptFri', fuin, t, id]); return state.accept(fuin, id); },
  }, { get: (target, key) => target[key] ?? (async () => failed) });
  return {
    engine: new FarmEngine(), requests, errors, actions, state, advance(seconds) { clock += seconds; },
    ctx: {
      cgi, uId: actor, qq: '910001', nowSec: () => clock,
      gamedata: { crop, fish: () => undefined, wishStarEventActive: () => false },
      global: { ...GLOBAL_DEFAULTS, safeMode: false },
      farm: { ...FARM_DEFAULTS, closeLoginSign: true, myHelp: false, helpScan: true, noWish: true,
        friendHelp: true, noScrounge: true, noFish: false, autoBad: false, scanFriendRest: false, autoAcceptFriends: false,
        autoHbOrderCommit: false, autoHbCommitLastDay: false, hbAutoShopBuy: false, hbWishSkill: false, jieqiScoreReward: false,
        scanFriendDelayLow: 1, scanFriendDelayHigh: 1, scroungeDelay: false, ...farm },
      rawFarmIndex: null, rawTimeLands: [], rawFishList: [], rawHive: null, rawWish: null, rawEssence: null,
      whiteList: new Set(), log() {}, noteAction: (label) => actions.push(label), onAuthExpired: (message) => errors.push(message), onStrike() {},
    },
  };
}

async function scanFriendPonds({ engine, state, ctx }) {
  const previous = state.hand;
  state.hand = uidList => ok({ status: Object.fromEntries(uidList.split(',').filter(Boolean).map(uid => [uid, { 6: ctx.nowSec() + 1 }])) });
  engine.resetCooldowns();
  try {
    await engine.runCycle(ctx);
  } finally {
    state.hand = previous;
  }
}

const day = 86_400;
const cleanupSetting = '删除1个月没收种菜好友';
const cleanupOnly = { autoDelFriendsActive: cleanupSetting, helpScan: false, friendHelp: false, noFish: true };

async function completeFriendLogin(engine, ctx) {
  await engine.initializeFriendRoster(ctx.uId, ctx.qq, ctx.cgi, ctx.isCurrentFarmSession ?? (() => true));
  return engine.completeFarmFriendStartup(ctx);
}

test('原版农场限额分别统计四位零经验好友、三次普通偷菜与三次偷鱼，凌晨分时保留节气计数', () => {
  const limits = new FarmFriendLimits();
  limits.useDay('2027-01-15');
  const noExperience = ok([{ code: 1, exp: 0 }, { code: 0, exp: 8 }]);
  const cropFullReply = ok({ ecode: '-100', direction: '今天偷取次数已到上限' });
  const seasonFullReply = ok({ ecode: -100, direction: '节气种子偷取已到上限' });
  const fishFullReply = ok({ ecode: -4, direction: '今天鱼塘偷取次数已到上限' });
  for (let n = 0; n < 4; n++) limits.observeHelp('甲', noExperience);
  for (const uid of ['乙', '丙']) limits.observeHelp(uid, noExperience);
  limits.observeHelp('丁', ok([{ code: 1, exp: 0 }, { code: 1, exp: 1 }]));
  for (const uid of ['甲', '乙', '丙']) limits.observeHelp(uid, noExperience);
  assert.equal(limits.helpFull, false);
  assert.equal(limits.observeHelp('丁', noExperience), '今日帮忙已达上限');
  limits.observeHelp('戊', ok({ code: 1, exp: 2 }));
  assert.equal(limits.helpFull, true);

  limits.observeCropSteal(cropFullReply);
  limits.observeCropSteal(ok({ ecode: -100, direction: '节气种子活动上限' }));
  limits.observeCropSteal(cropFullReply);
  limits.observeCropSteal(seasonFullReply);
  limits.observeCropSteal(cropFullReply);
  assert.equal(limits.cropFull, false);
  limits.observeCropSteal(cropFullReply);
  assert.equal(limits.cropFull, true);
  assert.equal(limits.seasonReplies, 1);
  limits.observeCropSteal(ok([]));
  assert.equal(limits.cropFull, false);

  limits.observeFishSteal(fishFullReply);
  limits.observeFishSteal(fishFullReply);
  limits.observeFishSteal(ok([]));
  limits.observeFishSteal(fishFullReply);
  limits.observeFishSteal(fishFullReply);
  assert.equal(limits.fishFull, false);
  limits.observeFishSteal(fishFullReply);
  assert.equal(limits.fishFull, true);
  limits.reset(false);
  assert.deepEqual([limits.helpFull, limits.cropFull, limits.fishFull, limits.seasonReplies], [false, false, false, 1]);
  limits.useDay('2027-01-16');
  assert.equal(limits.seasonReplies, 0);
});

test('一轮巡检按上限分别停止好友帮忙、偷菜和偷鱼，自家操作继续且复位后重开', async () => {
  const { engine, requests, state, ctx, advance } = farmCycle({ noFish: false, noScrounge: false, myHelp: true });
  const roster = Array.from({ length: 6 }, (_, index) => ({
    uId: String(80000000000001000n + BigInt(index)),
    uin: String(910100 + index), userName: `好友${index}`, exp: 1200,
  }));
  state.roster = () => ok(roster);
  state.hand = () => ok({ status: Object.fromEntries(roster.map(({ uId }) => [uId, { 1: ctx.nowSec() + 1 }])) });
  const land = { a: 1, b: 6, f: 1, g: 1, h: 0, q: start - 600, m: 10, l: 1 };
  const warnings = [];
  ctx.log = (_domain, message) => { if (message.includes('上限')) warnings.push(message); };
  const ownPlot = { ...land, b: 2, g: 0, h: 1 };
  ctx.rawFarmIndex = { farmlandStatus: [{ ...ownPlot, f: 2 }, ownPlot] };
  state.land = () => ok({ farmlandStatus: [{ ...land, f: 2, g: 2 }, land] });
  state.help = (place) => ok({ code: 1, farmlandIndex: place, exp: 0 });
  state.pond = () => ok({ open: 1, fish: [{ i: 1, fid: 1, o: 1, l: 6, p: start - 600, b: 3 }] });
  ctx.gamedata.fish = () => ({ growthSeconds: [0, 0, 600] });
  state.steal = () => ok({ ecode: -100, direction: '普通农作物次数已达上限' });
  state.fishSteal = () => ok({ ecode: -1, direction: '今天偷鱼次数已到上限' });
  const outbound = (name) => requests.filter(([action]) => action === name);

  ctx.farm.oneKeyPreset = '安全';
  await engine.runCycle(ctx);
  await scanFriendPonds({ engine, state, ctx });
  assert.equal(outbound('Scrounge').length, 3);
  assert.equal(outbound('FishSteal').length, 3);
  assert.equal(outbound('MyFish').length, 3);
  assert.equal(new Set(outbound('ClearWeed').map(([, , uid]) => uid).filter((uid) => uid !== actor)).size, 4);
  assert.ok(outbound('ClearWeed').filter(([, , uid]) => uid !== actor).every(([, places]) => places === '0,0,1'));
  assert.equal(outbound('Water').filter(([, , uid]) => uid !== actor).length, 3);
  const firstVisited = outbound('ClearWeed').find(([, , uid]) => uid !== actor)[2];
  const firstFriendCare = requests.filter(([action, , uid]) =>
    uid === firstVisited && ['ClearWeed', 'Spraying', 'Water'].includes(action));
  assert.deepEqual(firstFriendCare.map(([action, places]) => [action, places]), [
    ['ClearWeed', '0,0,1'], ['Spraying', '0,0,1'], ['Water', '0,1'],
  ]);
  assert.equal(warnings.length, 3);

  requests.length = 0;
  await engine.runCycle(ctx);
  assert.deepEqual(outbound('ClearWeed').map(([, places, uid]) => [places, uid]), [['0', actor]]);
  for (const name of ['土地', 'MyFish', 'FishSteal', 'Scrounge']) assert.equal(outbound(name).length, 0);

  ctx.rawFarmIndex = { farmlandStatus: [{ ...ownPlot, f: 0, g: 2, h: 0 }] };
  requests.length = 0;
  await engine.runCycle(ctx);
  assert.deepEqual(outbound('Spraying').map(([, places, uid]) => [places, uid]), [['0', actor]]);
  assert.equal(outbound('Water').length, 0);
  ctx.rawFarmIndex = { farmlandStatus: [{ ...ownPlot, f: 0, g: 0, h: 0 }] };
  requests.length = 0;
  await engine.runCycle(ctx);
  assert.equal(outbound('Water').length, 0);

  engine.resetLimitDetection();
  engine.resetCooldowns();
  requests.length = 0;
  await engine.runCycle(ctx);
  await scanFriendPonds({ engine, state, ctx });
  assert.equal(outbound('Scrounge').length, 3);
  assert.equal(outbound('FishSteal').length, 3);
  advance(day);
  engine.resetCooldowns();
  requests.length = 0;
  await engine.runCycle(ctx);
  await scanFriendPonds({ engine, state, ctx });
  assert.equal(outbound('Scrounge').length, 3);
  assert.equal(outbound('FishSteal').length, 3);
});

test('自动放草只尝试首块合格地，并随自家首页和成功回包更新余量', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const { ctx, engine, state } = farmCycle({ autoBad: true, noFish: true });
  const friend = friends[0];
  const hand = ok({ status: { [friend.uId]: { 1: start + 1 } } });
  state.roster = () => ok([friend]);
  const land = { a: 1, b: 2, h: 1 };
  state.land = () => ok({ farmlandStatus: [{ ...land, vip: true }, { ...land, b: 6 }, { ...land, f: 2 }, land] });
  const places = [];
  let reply = ok({ code: 0, canbad: 0 });
  ctx.cgi.farmDoBad = async place => { places.push(place); return reply; };
  const visit = () => engine.visitCheckedSmallHand(ctx, [{ uid: friend.uId, qq: friend.uin, farmLevel: 10 }], hand);
  engine.observeOwnWeedAllowance(actor, 0);
  await visit();
  assert.deepEqual(places, []);
  engine.observeOwnWeedAllowance(actor, 2);
  await visit();
  assert.deepEqual(places, [2]);
  reply = ok([{ code: 1, canbad: 0 }]);
  await visit();
  await visit();
  assert.deepEqual(places, [2, 2]);
  engine.observeOwnWeedAllowance(actor, 1);
  await visit();
  assert.deepEqual(places, [2, 2, 2]);
});

test('自家和好友照料按普通地号收集空地与成熟地，兼容独立及旧版 VIP 地', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  for (const separate of [false, true]) {
    const { ctx, engine, requests, state } = farmCycle({ myHelp: true, friendHelp: true, noFish: true });
    const friend = friends[0];
    state.roster = () => ok([friend]);
    state.hand = () => ok({ status: { [friend.uId]: { 1: start + 1 } } });
    state.help = () => ok({ code: 1, exp: 1 });
    const vip = { a: 1, b: 2, f: 3, g: 1, h: 0, vip: true };
    const index = { farmlandStatus: [
      { a: 0, b: 0, f: 1, h: 0 }, { a: 1, b: 6, g: 2, h: true }, vip,
    ], ...(separate ? { newland: [vip] } : {}) };
    ctx.rawFarmIndex = index;
    state.land = () => ok(index);
    await engine.runCycle(ctx);
    for (const owner of [actor, friend.uId]) {
      const care = requests.filter(([act, , uid]) => uid === owner && ['ClearWeed', 'Spraying', 'Water'].includes(act));
      assert.deepEqual(care.map(([act, places]) => [act, places]), [
        ['ClearWeed', separate ? '0,2,2,2' : '0'], ['Spraying', separate ? '1,1,2' : '1,1'],
        ['Water', separate ? '0,2' : '0'],
      ], JSON.stringify({ owner, requests }));
    }
  }
});

test('农场好友初始化接受空名单，并隔离授权切换时仍未返回的旧名单', async () => {
  const { engine, requests, state, ctx } = farmCycle();
  const first = Promise.withResolvers();
  state.roster = () => first.promise;
  const initialize = (uid = actor) => engine.initializeFriendRoster(uid, ctx.qq, ctx.cgi, () => true);
  const initial = initialize();
  const duplicate = initialize();
  const nextActor = friends[0].uId;
  try {
    assert.equal(engine.friendRosterReady(actor), false);
    assert.deepEqual(requests, [['GetFriend']]);
    engine.resetFriendSession();
    state.roster = () => failed;
    await initialize(nextActor);
    assert.equal(engine.friendRosterReady(nextActor), false);
  } finally {
    first.resolve(ok(friends));
    await Promise.all([initial, duplicate]);
  }
  assert.equal(engine.friendRosterReady(actor), false);
  state.roster = () => ok([]);
  await initialize(nextActor);
  assert.equal(engine.friendRosterReady(nextActor), true);
  await initialize(nextActor);
  assert.equal(requests.length, 4);
  assert.deepEqual(requests.at(-1), ['GetHelp', nextActor, '', '']);
});

test('祝福查询还未保存巡检名单时，登录仍会初始化完整名册和小手', async () => {
  const { engine, ctx, requests } = farmCycle();
  await engine.blessDesktopWishList(ctx, [Number(friends[0].uin)], () => true);
  assert.equal(engine.friendRosterReady(actor), false);
  assert.deepEqual(engine.currentFarmFriends(actor), []);

  await engine.initializeFriendRoster(actor, ctx.qq, ctx.cgi, () => true);
  assert.equal(engine.friendRosterReady(actor), true);
  assert.deepEqual(engine.currentFarmFriends(actor).map(({ uid }) => uid), friends.map(({ uId }) => uId));
  assert.deepEqual(requests.at(-1), ['GetHelp', actor, friends.map(({ uId }) => uId).join(','), friends.map(({ uin }) => uin).join(',')]);
});

test('农场只用当前名单中已到期的土地核对同 UID 的牧场好友', async () => {
  const { engine, ctx, state, requests } = farmCycle({ noFish: true, hbNoScroungeSeed: true });
  state.hand = () => ok({ status: { [friends[0].uId]: {}, [friends[1].uId]: {}, [friends[2].uId]: { last: start - 60 } } });
  state.land = uid => ok({ farmlandStatus: [{
    a: 1, b: 2, q: uid === friends[0].uId ? start - 590 : start - 32 * day - 600,
  }] });
  await engine.runCycle(ctx);
  const names = requests.map(([name]) => name);
  assert.equal(names.filter(name => name === '土地').length, 3);
  const ranch = new Set(friends.map(({ uId }) => uId));
  const due = now => engine.ranchFriendTiming(actor, now, ranch, ctx.farm, ctx.gamedata);
  assert.equal(engine.activeFriendCount(actor, start, ctx.farm, ctx.gamedata), 2);
  assert.equal(engine.activeFriendCount(actor, start + 31 * day + 10, ctx.farm, ctx.gamedata), 0);
  assert.equal(engine.activeFriendCount(friends[0].uId, start, ctx.farm, ctx.gamedata), 0);
  assert.deepEqual(due(start + 9), { wake: [friends[2].uId], inactive: [friends[1].uId] });
  assert.deepEqual(due(start + 10), { wake: [friends[0].uId, friends[2].uId], inactive: [] });
  assert.deepEqual(engine.ranchFriendTiming(actor, start + 10, new Set([friends[0].uin]), ctx.farm, ctx.gamedata), { wake: [], inactive: [] });
  assert.deepEqual(engine.ranchFriendTiming(friends[0].uId, start + 10, ranch, ctx.farm, ctx.gamedata), { wake: [], inactive: [] });
  assert.deepEqual(requests.map(([name]) => name), names);
});

test('小手显式返回零或负时间戳会替换旧活动时间，未返回的好友保留缓存', async () => {
  const { engine, ctx, state } = farmCycle({ helpScan: false, noFish: true });
  state.roster = () => ok(friends);
  state.hand = () => ok({ status: Object.fromEntries(friends.map(fr => [fr.uId, { last: start }])) });
  await engine.initializeFriendRoster(actor, ctx.qq, ctx.cgi, () => true);
  const count = () => engine.activeFriendCount(actor, start, ctx.farm, ctx.gamedata);
  assert.equal(count(), 3);
  await engine.visitCheckedSmallHand(ctx, engine.currentFarmFriends(actor), ok({ status: {
    [friends[0].uId]: { last: 0 }, [friends[1].uId]: { last: '-1' },
  } }));
  assert.equal(count(), 1);
  await engine.visitCheckedSmallHand(ctx, engine.currentFarmFriends(actor), ok({ status: { [friends[2].uId]: {} } }));
  assert.equal(count(), 0);
});

test('好友活动时间按原版整数读取器转换输入', () => {
  for (const [last, seconds] of [[null, 0], [false, 0], [true, 1], [{ a: 1 }, 0], [[3], 0],
    ['bad', 0], ['  -42', -42], ['42 ', 0], ['+$a', 10], ['-0x10', -16], ['x10', 16],
    ['1.5', 0], [1.5, 2], [2.5, 2], [-1.5, -2]]) {
    assert.equal(farmFriendActivityTime({ last }), seconds);
  }
});

test('不活跃好友使用原版四档整日阈值和关联土地顺序，恰好一天的快照已过期', () => {
  assert.equal(farmFriendActivityDays({ last: String(start + 31 * day) }, start), 31);
  assert.equal(farmFriendActivityDays({ last: start + 31 * day - 1 }, start), 30);
  assert.equal(farmFriendActivityDays({ last: 0 }, start), Math.floor(start / day));
  assert.equal(farmFriendActivityDays({ last: -1 }, start), Math.floor((start + 1) / day));
  assert.equal(farmFriendActivityDays({}, start), Math.floor(start / day));
  assert.equal(farmFriendActivityDays(undefined, start), undefined);
  assert.deepEqual([12, 6, 3, 1].map((n) => farmFriendCleanupThreshold(`删除${n}个月没收种菜好友`)), [365, 183, 91, 30]);
  assert.equal(farmFriendCleanupThreshold('不删除任何好友'), undefined);
  assert.equal(freshFriendLand({ observedAt: start - day + 1 }, start), true);
  assert.equal(freshFriendLand({ observedAt: start - day }, start), false);

  const land = (days, b = 6, data = {}) => ({ a: 1, b, q: start - days * day - 600, m: 10, l: 1, ...data });
  const age = (lands, canSteal = () => true) => farmFriendCleanupAge({ lands, observedAt: start, fedDog: false }, {
    uid: friends[0].uId, actor, now: start, activityDays: 360, crop, canSteal,
  });
  assert.equal(age([{ a: 0, b: 0 }]), 360);
  assert.equal(age([land(29), land(43, 4)]), 43);
  assert.equal(age([land(29), land(43, 4)], () => false), 43);
  assert.equal(age([land(81, 7), land(29, 6, { n: actor }), land(3)], () => false), 29);
  assert.equal(age([land(81, 7), land(29, 6, { l: 10 }), land(3, 4)]), 3);
  assert.equal(age([land(29), land(43)], () => false), 29);
  assert.equal(age([land(43, 7, { a: 999 })]), undefined);
});

test('首次翻阅后清理不活跃好友，土地与小手均证实过期才按十进制 QQ 删除', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const { ctx, engine, requests, state, actions } = farmCycle(cleanupOnly);
  const [inactive, boundary, recentCrop, tooOld, unknown] = [
    { ...friends[0], uin: '9007199254740997' }, friends[1], friends[2],
    { uId: '80000000000000005', uin: '910005' }, { uId: '80000000000000006', uin: '910006' },
  ];
  state.roster = () => ok([inactive, boundary, recentCrop, tooOld, unknown]);
  state.hand = () => ok({ status: {
    [inactive.uId]: { last: String(start - 31 * day) },
    [boundary.uId]: { last: start - 31 * day + 1 },
    [recentCrop.uId]: { last: start - 80 * day },
    [tooOld.uId]: { last: start - 4000 * day },
  } });
  state.land = (uid) => ok({ user: { uId: uid }, farmlandStatus: uid === recentCrop.uId
    ? [{ a: 1, b: 7, q: start - 2 * day, j: 0 }] : [] });
  state.remove = () => {
    state.roster = () => ok([boundary, recentCrop, tooOld, unknown]);
    return ok({ ecode: '0' });
  };
  assert.equal(await completeFriendLogin(engine, ctx), true);
  assert.deepEqual(requests.filter(([cmd]) => cmd === '土地').map(([, uid]) => uid),
    [inactive, boundary, recentCrop, tooOld, unknown].map(({ uId }) => uId));
  assert.deepEqual(requests.slice(0, 2).map(([cmd]) => cmd), ['GetFriend', 'GetHelp']);
  assert.deepEqual(requests.slice(-2), [['NCDelFri', { fuin: inactive.uin }], ['GetFriend']]);
  assert.deepEqual(actions, ['清理不活跃农场好友']);
  engine.resetCooldowns();
  assert.equal(await engine.runCycle(ctx), true);
  assert.equal(requests.filter(([cmd]) => cmd === 'NCDelFri').length, 1);
});

test('删除回包未确认、名册仍有该好友时，继续检查其他人且同一会话不重发', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const { ctx, engine, requests, state, actions } = farmCycle(cleanupOnly);
  const [submitted, pending, eligible] = friends;
  state.roster = () => ok([submitted, pending, eligible]);
  state.hand = () => ok({ status: Object.fromEntries(friends.map(fr => [fr.uId, { last: start - 31 * day }])) });
  state.land = uid => uid === pending.uId ? failed : ok({ user: { uId: uid }, farmlandStatus: [] });
  state.remove = () => failed;
  await completeFriendLogin(engine, ctx);
  const submittedIds = () => requests.filter(([name]) => name === 'NCDelFri').map(([, form]) => form.fuin);
  assert.deepEqual(submittedIds(), [submitted.uin, eligible.uin]);
  assert.equal(requests.at(-1)[0], 'GetFriend');
  assert.ok(engine.currentFarmFriends(actor).some(({ uid }) => uid === submitted.uId));
  engine.resetCooldowns();
  await engine.runCycle(ctx);
  assert.deepEqual(submittedIds(), [submitted.uin, eligible.uin]);
  assert.deepEqual(actions, []);
  assert.equal(requests.at(-1)[0], 'GetFriend');
});

test('同一账号重登后，旧删除确认及旧名册回读不覆盖新名册', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  for (const waitFor of ['delete', 'roster']) {
    const { ctx, engine, state, actions, requests } = farmCycle(cleanupOnly);
    const [oldFriend, newFriend] = friends;
    const started = Promise.withResolvers(), late = Promise.withResolvers();
    let oldSession = true;
    ctx.isCurrentFarmSession = () => oldSession;
    state.roster = () => ok([oldFriend]);
    state.hand = () => ok({ status: { [oldFriend.uId]: { last: start - 31 * day } } });
    state.land = () => ok({ user: { uId: oldFriend.uId }, farmlandStatus: [] });
    state.remove = () => {
      if (waitFor === 'delete') { started.resolve(); return late.promise; }
      state.roster = () => { started.resolve(); return late.promise; };
      return failed;
    };
    const previous = completeFriendLogin(engine, ctx);
    try {
      assert.equal(await Promise.race([started.promise.then(() => 'started'), previous.then(() => 'finished')]), 'started');
      oldSession = false;
      engine.resetFriendSession();
      state.roster = () => ok([newFriend]);
      await engine.initializeFriendRoster(actor, ctx.qq, ctx.cgi, () => true);
      const count = requests.length;
      late.resolve(waitFor === 'delete' ? ok({ ecode: 0 }) : ok([oldFriend]));
      await previous;
      assert.deepEqual(engine.currentFarmFriends(actor).map(friend => friend.uid), [newFriend.uId]);
      assert.deepEqual(actions, []);
      assert.equal(requests.length, count);
    } finally {
      started.resolve();
      late.resolve(failed);
      await previous;
    }
  }
});

test('清理在身份错误、授权失效及暂停后的处理以新一轮名册为准', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const { ctx, engine, requests, state, errors, actions } = farmCycle(cleanupOnly);
  const [absent, wrongOwner, expired] = friends;
  state.hand = () => ok({ status: Object.fromEntries(friends.map(({ uId }) => [uId, { last: start - 31 * day }])) });
  state.land = (uid) => uid === expired.uId ? { ...failed, authExpired: true, message: '会话已结束' }
    : ok({ user: { uId: uid === wrongOwner.uId ? actor : uid }, farmlandStatus: [] });
  assert.equal(await completeFriendLogin(engine, ctx), false);
  assert.deepEqual(errors, ['会话已结束']);
  assert.ok(requests.every(([cmd]) => cmd !== 'NCDelFri'));

  engine.resetFriendSession();
  state.roster = () => ok([absent]);
  let active = true;
  ctx.canCleanFriends = () => active;
  state.land = () => { active = false; return ok({ farmlandStatus: [] }); };
  assert.equal(await completeFriendLogin(engine, ctx), true);
  assert.ok(requests.every(([cmd]) => cmd !== 'NCDelFri'));

  engine.resetFriendSession();
  active = true;
  state.land = () => ok({ farmlandStatus: [] });
  state.remove = () => { state.roster = () => ok([]); return failed; };
  assert.equal(await completeFriendLogin(engine, ctx), true);
  assert.deepEqual(requests.slice(-2), [['NCDelFri', { fuin: absent.uin }], ['GetFriend']]);
  assert.deepEqual(actions, []);
  const requestCount = requests.length;
  engine.resetCooldowns();
  assert.equal(await engine.runCycle(ctx), true);
  assert.equal(requests.length, requestCount);
});

test('好友申请按原版 owner/status 选择全部新申请，发送各自的 t 并仅在明确错误时请求备用动作', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const { ctx, engine, requests, state, actions } = farmCycle({
    autoAcceptFriends: true, helpScan: false, friendHelp: false, noFish: true,
  });
  const valid = Array.from({ length: 12 }, (_, index) => ({ owner: '2', status: '0', uin: String(910050 + index), t: start + index }));
  valid[0].uin = '9007199254740997';
  valid[0].t = '9007199254740999';
  state.invite = () => ok({ ecode: '0', list: [
    { owner: 1, status: 0, uin: 910099, t: start },
    ...valid,
    { owner: 2, status: 1, uin: 910098, t: start },
    { owner: 2, status: 0, uId: '80000000000000002', t: start },
    { owner: 2, status: 0, uin: 910097 },
  ] });
  state.accept = (qq, id) => {
    if (qq === valid[0].uin && id === 1) return { ...failed, data: { ecode: -45 } };
    if (qq === valid[1].uin) return failed;
    return ok({ ecode: 0 });
  };
  assert.equal(await completeFriendLogin(engine, ctx), true);
  assert.deepEqual(requests.filter(([cmd]) => ['GetFriend', 'NCInvitList', 'NCAcceptFri'].includes(cmd)).slice(0, 5), [
    ['GetFriend'], ['NCInvitList'],
    ['NCAcceptFri', valid[0].uin, valid[0].t, 1], ['NCAcceptFri', valid[0].uin, valid[0].t, 2],
    ['NCAcceptFri', valid[1].uin, String(valid[1].t), 1],
  ]);
  assert.deepEqual(requests.at(-3), ['NCAcceptFri', valid[11].uin, String(valid[11].t), 1]);
  assert.deepEqual(requests.at(-2), ['NCAcceptFri', '910097', 0, 1]);
  assert.deepEqual(requests.at(-1), ['GetFriend']);
  assert.equal(requests.filter(([cmd]) => cmd === 'NCAcceptFri').length, 14);
  assert.deepEqual(actions, Array(11).fill('通过农场好友申请'));
});

test('申请列表和接受结果分别按原版零文本判断', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  for (const listCode of ['00', '0']) {
    const { ctx, engine, requests, state, actions } = farmCycle({ autoAcceptFriends: true, helpScan: false, friendHelp: false, noFish: true });
    state.invite = () => ok({ ecode: listCode, code: 0, list: [
      { owner: 2, status: 0, uin: '910003', t: 1 }, { owner: 2, status: 0, uin: '910004', t: 2 },
    ] });
    state.accept = qq => ok({ ecode: qq === '910003' ? '00' : '0' });
    const logs = [];
    ctx.log = (_channel, message) => logs.push(message);
    await completeFriendLogin(engine, ctx);
    assert.deepEqual(requests.filter(([name]) => name === 'NCAcceptFri'), listCode === '0' ? [
      ['NCAcceptFri', '910003', '1', 1], ['NCAcceptFri', '910003', '1', 2], ['NCAcceptFri', '910004', '2', 1],
    ] : []);
    assert.deepEqual(actions, listCode === '0' ? ['通过农场好友申请'] : []);
    assert.deepEqual(logs.filter(message => message.startsWith('同意好友添加请求')), listCode === '0' ? ['同意好友添加请求：QQ:910004'] : []);
  }
});

test('好友申请按原版整数读取器比较完整 owner 和 status', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const { ctx, engine, requests, state } = farmCycle({ autoAcceptFriends: true, helpScan: false, friendHelp: false, noFish: true });
  const fields = [{ owner: 2 }, { owner: '$2', status: null }, { owner: 1.5, status: false },
    { owner: 2, status: 'bad' }, { owner: 2, status: true }, { owner: 4294967298, status: 0 },
    { owner: 2, status: 4294967296 }, { status: 0 }];
  state.invite = () => ok({ ecode: 0, list: fields.map((row, i) => ({ ...row, uin: 910100 + i, t: 1 })) });
  state.accept = () => ok({ ecode: 0 });
  await completeFriendLogin(engine, ctx);
  assert.deepEqual(requests.filter(([name]) => name === 'NCAcceptFri').map(([, qq]) => qq),
    ['910100', '910101', '910102', '910103']);
});

test('好友申请启动时检查名额，定时名册满两小时才回读', async (t) => {
  const { ctx, engine, requests, state } = farmCycle({ autoAcceptFriends: true, helpScan: false, friendHelp: false, noFish: true });
  let clock = start * 1000;
  t.mock.method(Date, 'now', () => clock);
  state.roster = () => ok(friends.concat(Array.from({ length: 1497 }, (_, i) => ({ uId: 100000 + i, uin: 900000 + i }))));
  ctx.global.safeMode = true;
  assert.equal(await completeFriendLogin(engine, ctx), true);
  const startup = requests.slice();
  assert.deepEqual(startup.map(([name]) => name), ['GetFriend', 'GetHelp', 'GetFriend']);
  assert.equal(engine.currentFarmFriends(actor).length, 1500);
  state.roster = () => ok(friends);
  let tick;
  t.mock.method(globalThis, 'setInterval', callback => {
    tick = callback;
    return { unref() {} };
  });
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { uId: actor, qq: ctx.qq, loggedIn: true }, farm: ctx.farm, farmEngine: engine, cgi: ctx.cgi,
    global: { ...ctx.global, loginFarm: true }, farmNowSec: ctx.nowSec, farmFriendContext: () => ctx,
    checkDesktopWarehouseAutoSaleClock() {}, checkDesktopFarmOverflow() {}, checkDesktopFarmEarlyReset() {},
  });
  worker.startDesktopFarmCalendar();
  clock += 7_199_999;
  tick();
  assert.deepEqual(requests, startup);
  clock++;
  tick();
  await worker.desktopFriendRosterRequest;
  assert.deepEqual(requests, [...startup, ['GetFriend']]);
  assert.equal(engine.currentFarmFriends(actor).length, 1500);
});

test('首次名册按游戏 UID 排除本人，同 QQ 的其他游戏 UID 仍进入小手名单', async () => {
  const { ctx, engine, requests, state } = farmCycle({ helpScan: false });
  state.roster = () => ok([
    { ...friends[0], uId: actor },
    { ...friends[1], uin: ctx.qq },
    friends[2],
  ]);
  await engine.initializeFriendRoster(actor, ctx.qq, ctx.cgi, () => true);
  assert.deepEqual(requests, [['GetFriend'], ['GetHelp', actor,
    [friends[1].uId, friends[2].uId].join(','), [ctx.qq, friends[2].uin].join(',')]]);
});

test('好友名额按去重后的名册计算，本人和重复 UID 不占名额', async () => {
  const { ctx, engine, requests, state } = farmCycle({ autoAcceptFriends: true, helpScan: false, friendHelp: false, noFish: true });
  const distinct = Array.from({ length: 1499 }, (_, index) => ({ uId: 100000 + index, uin: 900000 + index }));
  state.roster = () => ok([...distinct, distinct[0], { uId: actor, uin: ctx.qq }]);
  ctx.global.safeMode = true;
  await completeFriendLogin(engine, ctx);
  assert.deepEqual(requests.map(([name]) => name), ['GetFriend', 'GetHelp', 'NCInvitList', 'GetFriend']);
  assert.equal(engine.currentFarmFriends(actor).length, 1499);
});

test('入站申请为空或无合格记录也回读好友名册', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  for (const list of [[], [{ owner: 1, status: 0, uin: 910050, t: 1 }]]) {
    const { ctx, engine, requests, state, actions } = farmCycle({
      autoAcceptFriends: true, helpScan: false, friendHelp: false, noFish: true,
    });
    state.roster = () => ok([friends[0], friends[2]]);
    state.invite = () => {
      state.roster = () => ok([{ ...friends[0], userName: '改名', exp: 0 },
        { ...friends[2], uId: friends[2].uin }, friends[1]]);
      return ok({ ecode: 0, list });
    };
    await completeFriendLogin(engine, ctx);
    assert.deepEqual(requests.map(([name]) => name), ['GetFriend', 'GetHelp', '土地', '土地', 'NCInvitList', 'GetFriend']);
    const roster = engine.currentFarmFriends(actor);
    assert.deepEqual(roster.map(friend => friend.uid), [friends[0].uId, friends[2].uId, friends[1].uId]);
    assert.equal(roster[0].nick, friends[0].userName);
    assert.deepEqual(actions, []);
  }
});

test('好友申请和陌生农场回包保留未引号的大整数，确认和备用请求使用各自的查询值', async () => {
  const calls = [];
  const cgi = new CgiClient({
    now: () => start * 1000, gtk: () => '1', qq: '910001', uId: actor,
    fetch: async (url, init) => {
      const path = new URL(url);
      calls.push({ query: Object.fromEntries(path.searchParams), form: Object.fromEntries(new URLSearchParams(init.body)) });
      if (path.searchParams.get('act') === 'invitlist') {
        return new Response('callback({"ecode":0,"list":[{"owner":2,"status":0,"uin":9007199254740997,"t":9007199254740999}]})');
      }
      if (path.pathname.endsWith('/cgi_farm_index')) return new Response('{"user":{"uId":80000000000000002},"farmlandStatus":[]}');
      return new Response('{"ecode":0}');
    },
  });
  cgi.setPacing(false);
  const invites = await cgi.callNC('NCInvitList');
  assert.deepEqual(invites.data.list, [{ owner: 2, status: 0, uin: '9007199254740997', t: '9007199254740999' }]);
  const { uin, t } = invites.data.list[0];
  await cgi.farmAcceptFriend(uin, t);
  await cgi.farmAcceptFriend(uin, t, 2);
  assert.deepEqual(calls.slice(1).map(({ query, form }) => [query.act, query.id, form.fuin, form.t]), [
    ['accept', '1', uin, t], ['accept', '2', uin, t],
  ]);
  assert.equal((await cgi.farmGetFriendIndex(friends[0].uId, friends[0].uin)).data.user.uId, friends[0].uId);
  const { query, form } = calls.at(-1);
  assert.equal(query.wd, undefined);
  assert.deepEqual([form.uIdx, form.uinY, form.ownerId, form.uinX], [actor, '910001', friends[0].uId, friends[0].uin]);
  await cgi.farmGetFriendIndex(friends[0].uId, '0');
  assert.equal(calls.at(-1).form.uinX, undefined);
  await cgi.getFarmIndex();
  const own = calls.at(-1);
  assert.equal(own.query.wd, undefined);
  assert.deepEqual([own.form.uIdx, own.form.uinY, own.form.flag, own.form.uinX, own.form.ownerId],
    [actor, '910001', '1', '910001', '0']);
});

test('农场小手有对应回包才补读空土地，土地优先，鱼塘可先于上贡回读', () => {
  const options = { landReadAt: start, fishReadAt: start, helping: true, tribute: false,
    landEnabled: true, fishEnabled: true, emptyLand: false };
  assert.deepEqual(farmSmallHandWork(undefined, { ...options, emptyLand: true }), []);
  assert.deepEqual(farmSmallHandWork({}, options), []);
  assert.deepEqual(farmSmallHandWork({}, { ...options, emptyLand: true }), ['land']);
  assert.deepEqual(farmSmallHandWork({ 1: start, 6: start, 7: start + 1, 12: 1 }, options), []);
  assert.deepEqual(farmSmallHandWork({ 2: '1', 6: start + 1 }, options), ['land']);
  assert.deepEqual(farmSmallHandWork({ 3: 1, 6: 'invalid' }, { ...options, helping: false }), []);
  assert.deepEqual(farmSmallHandWork({ 6: start + 1, 7: String(start + 1) }, { ...options, tribute: true }), ['fish', 'land']);
  assert.deepEqual(farmSmallHandWork({ 1: start + 1, 6: start + 1, 7: start + 1 }, { ...options, tribute: true }), ['land']);
});

test('农场枯萎地触发图鉴回读，工作轮无登录签到和旧好友礼物请求', async () => {
  const { ctx, engine, requests } = farmCycle({ closeLoginSign: false, helpScan: false });
  ctx.rawFarmIndex = { farmlandStatus: [{ a: 1, b: 7, j: 1 }] };
  ctx.onFarmAtlasReady = async () => {
    requests.push(['图鉴回读']);
    return true;
  };
  assert.equal(await engine.runCycle(ctx), true);
  assert.ok(requests.every(([name]) => !['BeforeSign', 'NCComeBack', 'SignHome', 'SignDay', 'SignDraw'].includes(name)));
  assert.ok(requests.some(([name]) => name === '图鉴回读'));
  assert.ok(requests.every(([name]) => !['NCGetBooksGift', 'NCBooksGift', 'NCGetGift', 'NCRecvNewGifts', 'NCSendGifts'].includes(name)));
});

test('定期小手先读取回包中未读的土地，之后按键序回读各自变化的土地和鱼塘', async () => {
  const { ctx, engine, state, requests, advance } = farmCycle();
  await engine.runCycle(ctx);
  assert.deepEqual(requests.map(([command]) => command), ['GetFriend', 'GetHelp', '土地', '土地', '土地']);
  assert.deepEqual(requests[1], ['GetHelp', actor, friends.map(({ uId }) => uId).join(','), friends.map(({ uin }) => uin).join(',')]);
  await scanFriendPonds({ engine, state, ctx });

  state.hand = () => ok({ status: {
    [friends[0].uId]: { 1: start, 2: '1', 6: start, 12: 1 },
    [friends[1].uId]: { 1: start - 1, 3: '0', 6: String(start + 1) },
    [friends[2].uId]: { 1: start, 6: start, 12: 1 },
    'unrelated-uid': { 1: start + 1, 6: start + 1 },
  } });
  requests.length = 0;
  advance(60);
  engine.resetCooldowns();
  await engine.runCycle(ctx);
  assert.deepEqual(requests, [
    ['GetHelp', actor, friends.map(({ uId }) => uId).join(','), friends.map(({ uin }) => uin).join(',')],
    ['MyFish', friends[1].uId, actor, friends[1].uin], ['土地', friends[0].uId, friends[0].uin],
  ]);
});

test('农场周期小手的回包未完成时拒绝同域重复周期任务', async () => {
  const { ctx, engine, state, requests } = farmCycle({ noFish: true, noWish: true });
  const returned = Promise.withResolvers();
  const started = Promise.withResolvers();
  state.hand = () => { started.resolve(); return returned.promise; };
  const first = engine.runCycle(ctx);
  try {
    assert.equal(await Promise.race([started.promise.then(() => 'started'), first.then(() => 'finished')]), 'started');
    await engine.runCycle(ctx);
    assert.equal(requests.filter(([action]) => action === 'GetHelp').length, 1);
  } finally {
    started.resolve();
    returned.resolve(ok({ status: {} }));
    await first;
  }
  engine.resetCooldowns();
  await engine.runCycle(ctx);
  assert.equal(requests.filter(([action]) => action === 'GetHelp').length, 2);
});

test('农场周期小手用已就绪名册，默认档受帮忙上限限制，安全档和休息按原版计时', async (t) => {
  let clock = start * 1000;
  t.mock.method(Date, 'now', () => clock);
  const { ctx, engine, requests, state } = farmCycle({ oneKeyPreset: '默认', helpScanMinutes: 10 });
  let working = true;
  ctx.canWorkFriends = () => working;
  state.hand = () => ok({ status: {} });
  await engine.initializeFriendRoster(actor, ctx.qq, ctx.cgi, () => true);
  for (const uid of ['11', '12', '13', '14']) {
    engine.observeManualFriendAction(actor, uid, 'weed', ok({ code: 1, exp: 0 }), start);
  }
  const initial = requests.slice();
  clock += 600_000;
  await engine.runPeriodicFriendSmallHand(ctx);
  assert.deepEqual(requests, initial);
  ctx.farm.oneKeyPreset = '安全';
  engine.resetCooldowns({ friendScan: false });
  clock += 599_999;
  await engine.runPeriodicFriendSmallHand(ctx);
  assert.deepEqual(requests, initial);
  clock++;
  await engine.runPeriodicFriendSmallHand(ctx);
  assert.deepEqual(requests, [...initial, initial.at(-1)]);
  clock += 600_000;
  working = false;
  await engine.runPeriodicFriendSmallHand(ctx);
  working = true;
  await engine.runPeriodicFriendSmallHand(ctx);
  assert.deepEqual(requests, [...initial, initial.at(-1)]);
  clock += 599_999;
  await engine.visitCheckedSmallHand(ctx, engine.currentFarmFriends(actor), ok({ status: {} }));
  clock++;
  await engine.runPeriodicFriendSmallHand(ctx);
  assert.deepEqual(requests, [...initial, initial.at(-1), initial.at(-1)]);
});

test('已缓存土地从种植时间判定到期，到期回读后只偷取当前未捞过的槽位', async () => {
  const { ctx, engine, state, requests, advance } = farmCycle({ noFish: true, noScrounge: false, friendHelp: false });
  state.roster = () => ok(friends.slice(0, 1));
  const planted = { a: 1, b: 4, q: start - 570, n: '' };
  const stolen = { ...planted, n: `99,${actor},100` };
  state.land = (_owner, clock) => ok({ farmlandStatus: clock < start + 30
    ? [stolen, planted] : [{ ...stolen, b: 6, m: 10, l: 1 }, { ...planted, b: 6, m: 10, l: 1 }] });
  assert.equal(friendCropMaturesBy([stolen], actor, crop, start, start + 30), false);
  assert.equal(friendCropMaturesBy([planted], actor, crop, start, start + 29), false);
  await engine.runCycle(ctx);
  ctx.farm.helpScan = false;
  advance(29);
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests.map(([cmd]) => cmd), ['GetFriend', 'GetHelp', '土地']);
  advance(1);
  await engine.runDueFarmFriends(ctx);
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests.slice(3), [
    ['土地', friends[0].uId, friends[0].uin],
    ['NCHBHome'],
    ['Scrounge', [1], friends[0].uId, actor, friends[0].uin],
  ]);
});

test('农场周期与定时巡检用原版精确 UID 和旧 QQ 名单排除好友', async () => {
  const { ctx, engine, state, requests, advance } = farmCycle({ noFish: true, noScrounge: false, friendHelp: false });
  const roster = [
    { ...friends[0], uId: '9007199254740993' },
    { ...friends[1], uId: '9007199254740992' },
    friends[2],
  ];
  ctx.whiteList = new Set([roster[0].uId, Number(roster[2].uin)]);
  state.roster = () => ok(roster);
  state.land = () => ok({ farmlandStatus: [{ a: 1, b: 4, q: start - 570 }] });
  await engine.runCycle(ctx);
  assert.deepEqual(requests.filter(([action]) => action === '土地').map(([, uid]) => uid), [roster[1].uId]);
  requests.length = 0;
  advance(29);
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests, []);
  advance(1);
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests.filter(([action]) => action === '土地').map(([, uid]) => uid), [roster[1].uId]);
});

test('原版设置导入的农场刷新分钟与等级门槛参与小手巡检', async (t) => {
  const settings = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({
    HelpScan: true, HelpScanNum: 17, LowLevel: true, LowLevelNum: '3', FriendHelp: true, NCNoScrounge: true,
  })));
  const { ctx, engine, state, requests } = farmCycle({ noFish: true, ...settings.farmOptions });
  state.roster = () => ok([{ ...friends[0], exp: 0 }, friends[1]]);
  state.hand = () => ok({ status: { [friends[1].uId]: { 1: start + 1 } } });
  let now = start * 1000;
  t.mock.method(Date, 'now', () => now);
  await engine.runCycle(ctx);
  assert.equal(requests.filter(([action]) => action === 'GetHelp').length, 1);
  assert.deepEqual(requests.filter(([action]) => action === '土地').map(([, uid]) => uid), [friends[1].uId]);
  now += 17 * 60_000 - 1;
  await engine.runCycle(ctx);
  assert.equal(requests.filter(([action]) => action === 'GetHelp').length, 1);
  now++;
  await engine.runCycle(ctx);
  assert.equal(requests.filter(([action]) => action === 'GetHelp').length, 2);
});

test('首次翻阅只有在开启批次休息且人数为零时才跳过各行', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  for (const enabled of [true, false]) {
    const { ctx, engine, state } = farmCycle({ helpScan: false, noFish: true, scanFriendEvery: 0, scanFriendRest: enabled });
    state.roster = () => ok(friends);
    state.hand = () => ok({ status: {} });
    const visited = [];
    state.land = uid => { visited.push(uid); return ok({ farmlandStatus: [] }); };
    await engine.initializeFriendRoster(actor, ctx.qq, ctx.cgi, () => true);
    await engine.runDueFarmFriends(ctx);
    assert.deepEqual(visited, enabled ? [] : friends.map(fr => fr.uId));
  }
});

test('农场首次翻阅先等一秒进场，批次休息在下一人前触发并计入原版进度', async (t) => {
  const { ctx, engine, state, requests } = farmCycle({ helpScan: false, noFish: true, scanFriendRest: true, scanFriendEvery: 2,
    scanFriendRestHigh: 20, scanFriendRestLow: 1 });
  const roster = [{ ...friends[0], exp: 199 }, { ...friends[1], exp: 0 }, { ...friends[2], exp: 600 },
    { ...friends[0], exp: 199, uin: '910005', uId: '80000000000000005' }];
  // Native immediate swaps move the second level-zero friend ahead of the first.
  const [first, second, third, fourth] = [roster[2], roster[1], roster[0], roster[3]];
  state.roster = () => ok(roster);
  state.hand = () => ok({ status: {} });
  const trace = [];
  state.land = (uid) => { trace.push(uid); return ok({ farmlandStatus: [] }); };
  t.mock.method(Math, 'random', () => 0.999);
  t.mock.method(globalThis, 'setTimeout', (callback, delay) => {
    trace.push(delay);
    return setImmediate(callback);
  });
  await engine.initializeFriendRoster(actor, ctx.qq, ctx.cgi, () => true);
  const expected = [first, second, third, fourth];
  assert.deepEqual(requests.at(-1), ['GetHelp', actor, expected.map(fr => fr.uId).join(','), expected.map(fr => fr.uin).join(',')]);
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(trace, [1000, first.uId, 1000, second.uId, 19_000, 1000, third.uId, 19_000, 1000, fourth.uId]);
});

test('农场首次翻阅在低等级、已有缓存和末尾跳过行前检查批次休息', async (t) => {
  const { ctx, engine, state } = farmCycle({ helpScan: false, noFish: true, noScrounge: true, lowLevel: true,
    lowLevelValue: 3, scanFriendRest: true, scanFriendEvery: 1, scanFriendRestHigh: 20 });
  const first = friends[0];
  const low = { ...friends[1], exp: 0 };
  const cached = friends[2];
  const late = { ...first, uin: '910005', uId: '80000000000000005' };
  const next = { ...first, uin: '910006', uId: '80000000000000006' };
  const tail = { ...low, uin: '910007', uId: '80000000000000007' };
  state.roster = () => ok([first, low, cached, late, next, tail]);
  state.hand = () => ok({ status: {} });
  await engine.initializeFriendRoster(actor, ctx.qq, ctx.cgi, () => true);
  const observe = ({ uId }) => engine.observeFriendLand(actor, uId, ok({ user: { uId }, farmlandStatus: [] }), start);
  observe(cached);
  const trace = [];
  state.land = (uid) => { trace.push(uid); return ok({ farmlandStatus: [] }); };
  t.mock.method(Math, 'random', () => 0);
  t.mock.method(globalThis, 'setTimeout', (callback, delay) => {
    trace.push(delay);
    if (trace.length === 3) observe(late);
    return setImmediate(callback);
  });
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(trace, [1000, first.uId, 15_000, 15_000, 15_000, 1000, next.uId, 15_000, 15_000]);
});

test('登录农场只请求一次小手，回包就绪后优先处理所标记的好友再首次翻阅', async (t) => {
  const { ctx, engine, state, requests } = farmCycle({ helpScan: false, noFish: true, noScrounge: true });
  const first = friends[0];
  const marked = { ...friends[1], exp: 4200 };
  state.roster = () => ok([first, marked]);
  const { promise, resolve } = Promise.withResolvers();
  state.hand = () => promise;
  t.mock.method(globalThis, 'setTimeout', (callback) => setImmediate(callback));
  const login = () => engine.initializeFriendRoster(actor, ctx.qq, ctx.cgi, () => true);
  const initial = login();
  const duplicate = login();
  try {
    await new Promise(setImmediate);
    assert.equal(engine.friendRosterReady(actor), false);
    await engine.runDueFarmFriends(ctx);
    assert.deepEqual(requests, [['GetFriend'], ['GetHelp', actor, `${marked.uId},${first.uId}`, `${marked.uin},${first.uin}`]]);
  } finally {
    resolve(ok({ status: { [marked.uId]: { '2': 1, last: start } } }));
    await Promise.all([initial, duplicate]);
  }
  await login();
  assert.equal(engine.friendRosterReady(actor), true);
  await engine.runDueFarmFriends(ctx);
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests.slice(2), [
    ['土地', marked.uId, marked.uin], ['MyFish', marked.uId, actor, marked.uin], ['土地', first.uId, first.uin],
  ]);
});

test('登录首次翻阅返回后才处理申请，关闭自动接受也回读一次名册', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  for (const autoAcceptFriends of [false, true]) {
    const { ctx, engine, state, requests } = farmCycle({ ...cleanupOnly, autoAcceptFriends });
    state.roster = () => ok([friends[0]]);
    state.hand = () => ok({ status: {} });
    const land = Promise.withResolvers();
    const entered = Promise.withResolvers();
    state.land = () => { entered.resolve(); return land.promise; };
    await engine.initializeFriendRoster(actor, ctx.qq, ctx.cgi, () => true);
    const sweep = engine.runDueFarmFriends(ctx);
    try {
      assert.equal(await Promise.race([entered.promise.then(() => 'entered'), sweep.then(() => 'finished')]), 'entered');
      await engine.runCycle(ctx);
      assert.deepEqual(requests.map(([name]) => name), ['GetFriend', 'GetHelp', '土地']);
    } finally {
      entered.resolve();
      land.resolve(ok({ farmlandStatus: [] }));
      await sweep;
    }
    await engine.runCycle(ctx);
    const afterSweep = autoAcceptFriends ? ['NCInvitList', 'GetFriend'] : ['GetFriend'];
    assert.deepEqual(requests.slice(3).map(([name]) => name), afterSweep);
    await engine.runCycle(ctx);
    assert.deepEqual(requests.slice(3).map(([name]) => name), afterSweep);
  }
});

test('农场同一玩家换授权后丢弃上次登录晚到的小手回包', async (t) => {
  const { ctx, engine, state, requests } = farmCycle({ helpScan: false, noFish: true });
  const [first, stale] = friends;
  state.roster = () => ok([first, stale]);
  t.mock.method(globalThis, 'setTimeout', (callback) => setImmediate(callback));
  const delayed = Promise.withResolvers();
  state.hand = () => delayed.promise;
  const old = engine.initializeFriendRoster(actor, ctx.qq, ctx.cgi, () => true);
  try {
    await new Promise(setImmediate);
    assert.equal(requests.filter(([name]) => name === 'GetHelp').length, 1);
    engine.resetFriendSession();
    state.roster = () => ok([stale, first]);
    state.hand = () => ok({ status: { [first.uId]: { '2': 1 } } });
    await engine.initializeFriendRoster(actor, ctx.qq, ctx.cgi, () => true);
    delayed.resolve(ok({ status: { [stale.uId]: { '2': 1 } } }));
    assert.equal(await old, undefined);
    await engine.runDueFarmFriends(ctx);
    assert.deepEqual(requests.filter(([name]) => name === '土地'), [
      ['土地', first.uId, first.uin], ['土地', stale.uId, stale.uin],
    ]);
  } finally {
    delayed.resolve(failed);
    await old;
  }
});

test('农场小手先分别等待一秒，休息或切换授权后不派发排队好友', async (t) => {
  const { ctx, engine, state, requests } = farmCycle({ noFish: true, scanFriendRest: true, scanFriendEvery: 1,
    scanFriendRestHigh: 45 });
  const trace = [];
  let active = true;
  ctx.canWorkFriends = () => active;
  state.roster = () => ok(friends.slice(0, 2));
  state.land = (uid) => { trace.push(uid); return ok({ farmlandStatus: [] }); };
  t.mock.method(globalThis, 'setTimeout', (callback, delay) => {
    const timer = setImmediate(() => {
      if (trace.includes(friends[1].uId)) active = false;
      callback();
    });
    trace.push(delay);
    return timer;
  });
  await engine.runCycle(ctx);
  assert.deepEqual(trace, [1000, friends[1].uId, 1000]);
  assert.deepEqual(requests.map(([action]) => action), ['GetFriend', 'GetHelp', '土地']);
});

test('重启农场工作器后从 SQLite 恢复土地及鱼塘，各自在到期时只重读当前名单上的好友', async () => {
  const dir = mkdtempSync(join(tmpdir(), 'qqhelper-farm-friend-cache-'));
  let db = openDb(dir);
  try {
    const account = upsertAccount('910001', '好友缓存测试', 0, '', actor);
    const store = farmFriendObservationStore(account.id);
    const owner = friends[0].uId;
    const { ctx, state, requests, advance } = farmCycle({ noScrounge: false, noFish: false, friendHelp: false });
    ctx.gamedata.fish = (id) => id === 5 ? { couponPrice: 30, growthSeconds: [10, 20, 60] } : undefined;
    state.roster = () => ok(friends.slice(0, 1));
    const planted = { a: 1, b: 4, q: start - 570, n: '' };
    const growingFish = { i: 0, fid: 5, p: start - 20, o: 0, l: 10, s: '' };
    state.land = () => ok({ user: { uId: owner }, farmlandStatus: [ctx.nowSec() < start + 30
      ? planted : { ...planted, b: 6, m: 10, l: 1 }] });
    state.pond = () => ok({ open: 1, fish: [ctx.nowSec() < start + 40 ? growingFish : { ...growingFish, o: 5, l: 4 }] });
    state.steal = () => ok({ code: 1, farmlandIndex: 0, status: { cropStatus: 6, thief: actor, leavings: 1, min: 1 } });
    state.fishSteal = () => ok([{ code: 1, index: 0, o: 5, l: 1 }]);
    const initial = new FarmEngine(undefined, store);
    await initial.runCycle(ctx);
    await scanFriendPonds({ engine: initial, state, ctx });
    assert.equal(store.load(actor).length, 2);
    store.save(actor, friends[1].uId, { lands: [planted], observedAt: start, fedDog: false });
    db.close();
    db = openDb(dir);

    ctx.farm.helpScan = false;
    requests.length = 0;
    const restarted = new FarmEngine(undefined, store);
    advance(29);
    await restarted.runCycle(ctx);
    await restarted.runDueFarmFriends(ctx);
    assert.deepEqual(requests, [['GetFriend']]);
    advance(1);
    await restarted.runDueFarmFriends(ctx);
    assert.deepEqual(requests.slice(1), [
      ['土地', owner, friends[0].uin], ['NCHBHome'], ['Scrounge', [0], owner, actor, friends[0].uin],
    ]);
    advance(9);
    await restarted.runDueFarmFriends(ctx);
    assert.equal(requests.length, 4);
    advance(1);
    await restarted.runDueFarmFriends(ctx);
    await restarted.runDueFarmFriends(ctx);
    assert.equal(requests[4][1], owner);
    assert.deepEqual(requests.slice(4).map(([command]) => command), ['MyFish', 'FishSteal']);
    const snapshots = store.load(actor).filter((row) => row.uid === owner).map((row) => row.snapshot);
    assert.equal(snapshots.find((row) => row.lands).lands[0].n, actor);
    assert.equal(snapshots.find((row) => row.fish).fish[0].l, 1);
  } finally {
    db.close();
  }
});

test('农场好友记录隔离账号和登录 UID，忽略错误或过期授权回包，非好友和删号清理两类记录', async () => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-farm-friend-owners-')));
  try {
    const one = upsertAccount('910001', '缓存账号一', 0, '', actor);
    const two = upsertAccount('910009', '缓存账号二', 0, '', friends[2].uId);
    const anotherActor = friends[2].uId;
    const { uId: owner } = friends[0];
    const store = farmFriendObservationStore(one.id);
    const otherStore = farmFriendObservationStore(two.id);
    const engine = new FarmEngine(undefined, store);
    const land = { user: { uId: owner }, farmlandStatus: [{ a: 1, b: 4, q: start - 570 }] };
    engine.observeFriendLand(actor, owner, ok(land), start + 1);
    engine.observeFriendLand(actor, owner, ok({ ...land, user: { uId: anotherActor } }), start + 2);
    engine.observeFriendLand(actor, owner, { ...ok(land), freqCooldownUntil: start + 60 }, start + 3);
    engine.observeFriendLand(actor, owner, ok({ ...land, farmlandStatus: [] }), start);
    assert.deepEqual(store.load(actor), [{ uid: owner, snapshot: { lands: land.farmlandStatus, observedAt: start + 1, fedDog: false } }]);
    const display = new FarmEngine(undefined, store);
    assert.deepEqual(display.friendListTimings(actor, FARM_DEFAULTS, { crop }), {
      [owner]: { at: start + 30, whenDue: '已熟' },
    });
    assert.deepEqual(display.friendListTimings(anotherActor, FARM_DEFAULTS, { crop }), {});
    assert.deepEqual(store.load(anotherActor), []);
    assert.deepEqual(otherStore.load(actor), []);
    const pond = { fish: [], observedAt: start + 5 };
    store.save(actor, owner, pond);
    store.save(anotherActor, owner, pond);
    otherStore.save(actor, owner, pond);
    const { ctx, state } = farmCycle({ friendHelp: true, noScrounge: true, noFish: true });
    state.roster = () => ok(friends.slice(0, 1));
    state.hand = () => ok({ status: { [owner]: { '2': 1 } } });
    const readStarted = Promise.withResolvers();
    const lateReply = Promise.withResolvers();
    state.land = () => {
      readStarted.resolve();
      return lateReply.promise;
    };
    let active = true;
    ctx.isCurrentFarmSession = () => active;
    const cycle = engine.runCycle(ctx);
    try {
      assert.equal(await Promise.race([readStarted.promise.then(() => 'started'), cycle.then(() => 'finished')]), 'started');
      active = false;
      engine.resetFriendSession();
    } finally {
      readStarted.resolve();
      lateReply.resolve(ok({ ...land, farmlandStatus: [{ a: 2, b: 1 }] }));
      await cycle;
    }
    assert.equal(await cycle, false);
    assert.deepEqual(store.load(actor).find(({ snapshot }) => 'lands' in snapshot).snapshot.lands, land.farmlandStatus);
    engine.observeFriendLand(actor, owner, { ...failed, notFriend: true }, start + 6);
    assert.deepEqual(engine.friendListTimings(actor, FARM_DEFAULTS, { crop }), {});
    assert.deepEqual(store.load(actor), []);
    assert.deepEqual(store.load(anotherActor), [{ uid: owner, snapshot: pond }]);
    deleteAccount(one.id);
    store.save(actor, owner, pond);
    assert.deepEqual(store.load(actor), []);
    assert.deepEqual(store.load(anotherActor), []);
    assert.deepEqual(otherStore.load(actor), [{ uid: owner, snapshot: pond }]);
  } finally {
    db.close();
  }
});

test('一键安全档跳过土地和鱼塘的到期回访，定期小手状态变化仍触发本侧读取', async () => {
  const { ctx, engine, state, requests, advance } = farmCycle({ noScrounge: false, onlyDqFish: false });
  const [friend] = friends;
  state.roster = () => ok([friend]);
  state.land = () => ok({ farmlandStatus: [{ a: 1, b: 4, q: start - 570 }] });
  ctx.gamedata.fish = () => ({ growthSeconds: [10, 20, 60] });
  ctx.cgi.getFriendFishIndex = async (...args) => {
    requests.push(['MyFish', ...args]);
    return ok({ open: 1, fish: [{ i: 0, fid: 5, p: start - 30, o: 0, l: 3 }] });
  };
  await engine.runCycle(ctx);
  await scanFriendPonds({ engine, state, ctx });
  assert.deepEqual(requests.map(([name]) => name), ['GetFriend', 'GetHelp', '土地', 'GetHelp', 'MyFish']);

  ctx.farm.oneKeyPreset = '安全';
  advance(30);
  requests.length = 0;
  await engine.runDueFarmFriends(ctx);
  await engine.runCycle(ctx);
  assert.deepEqual(requests, []);

  state.hand = () => ok({ status: { [friend.uId]: { 1: start + 30, 6: start + 30 } } });
  engine.resetCooldowns();
  await engine.runCycle(ctx);
  assert.deepEqual(requests.map(([name]) => name), ['GetHelp', '土地']);
});

test('定时巡检先按名单逐个回访合格土地并等待一秒，再只读取首个到期鱼塘', async () => {
  const { ctx, engine, state, requests, advance } = farmCycle({
    noScrounge: false, noFish: false, friendHelp: false, noRedLand: true, onlyDqFish: false,
  });
  const [red, ordinary, third] = friends;
  const times = [];
  ctx.gamedata.fish = () => ({ growthSeconds: [10, 20, 60] });
  state.land = (uid, now) => {
    if (now >= start + 30) times.push(performance.now());
    const growing = now < start + 30;
    return ok({ farmlandStatus: [{ a: 1, b: growing ? 4 : 6, q: start - 570,
      m: 10, l: 1, bitmap2: uid === red.uId ? 1 : 0 }] });
  };
  state.pond = () => ok({ open: 1, fish: [{ i: 0, fid: 5, p: start - 30, o: 0, l: 10 }] });
  state.fishSteal = () => ok([{ code: 1, index: 0, o: 5, l: 1 }]);
  await engine.runCycle(ctx);
  await scanFriendPonds({ engine, state, ctx });
  ctx.farm.helpScan = false;
  advance(30);
  requests.length = 0;
  const active = engine.runDueFarmFriends(ctx);
  await engine.runDueFarmFriends(ctx);
  await active;
  assert.deepEqual(requests.filter(([cmd]) => cmd === '土地' || cmd === 'MyFish').map(([cmd, owner]) => [cmd, owner]), [
    ['土地', ordinary.uId], ['土地', third.uId], ['MyFish', red.uId],
  ]);
  assert.ok(times[1] - times[0] >= 950, '原版到期土地访问之间等待约一秒');
  requests.length = 0;
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests.map(([cmd, owner]) => [cmd, owner]), [['MyFish', ordinary.uId]]);
});

async function restoredFriendClock(options, rows, roster) {
  const fixture = farmCycle({ helpScan: false, friendHelp: false, noScrounge: true, hbNoScroungeSeed: true, noFish: true, ...options });
  const engine = new FarmEngine(undefined, { load: () => rows, save() {}, remove() {} });
  fixture.state.roster = () => ok(roster);
  fixture.state.hand = () => ok({ status: {} });
  await engine.initializeFriendRoster(actor, fixture.ctx.qq, fixture.ctx.cgi, () => true);
  fixture.requests.length = 0;
  return { ...fixture, engine };
}

test('首次农场翻阅按每位好友先土地后鱼塘，鱼塘访问不增加土地批次进度', async (t) => {
  const [both, pondOnly, cold] = friends;
  const tail = { ...both, uId: '80000000000000005', uin: '910005' };
  const observedAt = start - 3 * 86_400;
  const cropLand = { lands: [{ a: 1, b: 4, q: observedAt - 570 }], observedAt, fedDog: false };
  const idleLand = { lands: [{ a: 0, b: 0 }], observedAt, fedDog: false };
  const pond = { fish: [{ i: 0, fid: 5, p: observedAt - 30, o: 0, l: 10 }], observedAt };
  const rows = [
    { uid: both.uId, snapshot: cropLand }, { uid: both.uId, snapshot: pond },
    { uid: pondOnly.uId, snapshot: idleLand }, { uid: pondOnly.uId, snapshot: pond },
    { uid: tail.uId, snapshot: idleLand },
  ];
  const { ctx, engine, state, requests } = await restoredFriendClock({ scanFriendRest: true, scanFriendEvery: 2,
    scanFriendRestHigh: 20, noScrounge: true, noFish: true }, rows, [both, pondOnly, cold, tail]);
  const trace = [];
  ctx.gamedata.fish = () => ({ growthSeconds: [10, 20, 60] });
  state.land = (uid) => {
    trace.push(['土地', uid]);
    return ok({ farmlandStatus: uid === cold.uId ? [{ a: 1, b: 4, q: start - 570 }] : [] });
  };
  state.pond = (uid) => { trace.push(['MyFish', uid]); return ok({ open: 0 }); };
  t.mock.method(Math, 'random', () => 0);
  t.mock.method(globalThis, 'setTimeout', (callback, delay) => { trace.push(delay); return setImmediate(callback); });
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(trace, [1000, ['土地', both.uId], ['MyFish', both.uId], ['MyFish', pondOnly.uId],
    1000, ['土地', cold.uId], ['MyFish', cold.uId], 15_000]);
  assert.equal(requests.some(([action]) => action === 'FishSteal'), false);
});

test('安全档首次翻阅仍读取缺失的土地和活跃好友的鱼塘，尊重当日偷鱼上限', async (t) => {
  const roster = [...friends, { ...friends[0], uin: '910005', uId: '80000000000000005' }];
  const { ctx, engine, state, requests } = await restoredFriendClock({ oneKeyPreset: '安全', noFish: false, onlyDqFish: false }, [], roster);
  ctx.gamedata.fish = () => ({ growthSeconds: [10, 20, 60] });
  state.land = () => ok({ farmlandStatus: [{ a: 1, b: 4, q: start - 570 }] });
  state.pond = () => ok({ open: 1, fish: [{ i: 0, fid: 5, p: start - 600, o: 5, l: 10 }] });
  state.fishSteal = () => ok({ ecode: -4, direction: '今天鱼塘偷取次数已到上限' });
  t.mock.method(globalThis, 'setTimeout', (callback) => setImmediate(callback));
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests.filter(([action]) => action === '土地').map(([, uid]) => uid), roster.map(({ uId }) => uId));
  assert.deepEqual(requests.filter(([action]) => action === 'MyFish').map(([, uid]) => uid), friends.map(({ uId }) => uId));
  assert.equal(requests.filter(([action]) => action === 'FishSteal').length, 3);
});

test('好友小手收到空土地列表后覆盖 SQLite 旧地块，后续计时回读直到收到有效地块', async (t) => {
  const [empty, missing] = friends;
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-farm-empty-land-')));
  try {
    const account = upsertAccount('910001', '空土地缓存测试', 0, '', actor);
    const store = farmFriendObservationStore(account.id);
    const idleTile = { a: 0, b: 0 };
    const oldLand = { lands: [idleTile], observedAt: start - 1, fedDog: false };
    const pond = { fish: [], observedAt: start - 1 };
    for (const { uId } of [empty, missing]) {
      store.save(actor, uId, oldLand);
      store.save(actor, uId, pond);
    }
    const { ctx, state, requests, advance } = farmCycle({ helpScan: false, noFish: true });
    const engine = new FarmEngine(undefined, store);
    state.roster = () => ok([empty, missing]);
    state.hand = () => ok({ status: Object.fromEntries([empty, missing].map(({ uId }) => [uId, { 2: 1 }])) });
    state.land = (uId) => ok(uId === empty.uId ? { user: { uId }, farmlandStatus: [] } : { user: { uId } });
    const landRequests = () => requests.filter(([action]) => action === '土地').map(([, uId]) => uId);
    const cachedLand = (uId) => store.load(actor).find(row => row.uid === uId && 'lands' in row.snapshot)?.snapshot;
    t.mock.method(globalThis, 'setTimeout', (callback) => setImmediate(callback));
    await engine.initializeFriendRoster(actor, ctx.qq, ctx.cgi, () => true);
    await engine.runDueFarmFriends(ctx);
    await engine.runDueFarmFriends(ctx);
    await engine.runDueFarmFriends(ctx);
    assert.deepEqual(landRequests(), [missing.uId, empty.uId]);
    const emptyLand = { ...oldLand, lands: [], observedAt: start };
    assert.deepEqual(cachedLand(empty.uId), emptyLand);
    assert.deepEqual(cachedLand(missing.uId), oldLand);

    state.land = () => ok({ farmlandStatus: {} });
    advance(1);
    await engine.runDueFarmFriends(ctx);
    await engine.runDueFarmFriends(ctx);
    assert.deepEqual(landRequests(), [missing.uId, empty.uId, empty.uId]);
    assert.deepEqual(cachedLand(empty.uId), emptyLand);

    state.land = () => ok({ farmlandStatus: [idleTile] });
    const restarted = new FarmEngine(undefined, store);
    state.hand = () => ok({ status: {} });
    await restarted.initializeFriendRoster(actor, ctx.qq, ctx.cgi, () => true);
    await restarted.runDueFarmFriends(ctx);
    advance(1);
    await restarted.runDueFarmFriends(ctx);
    assert.deepEqual(landRequests(), [missing.uId, empty.uId, empty.uId, empty.uId]);
    assert.deepEqual(cachedLand(empty.uId), { ...oldLand, observedAt: start + 1 });
    assert.deepEqual(store.load(actor).filter(row => 'fish' in row.snapshot).map(({ snapshot }) => snapshot), [pond, pond]);
    assert.equal(requests.some(([action]) => action === 'MyFish' || action === 'Scrounge'), false);
  } finally {
    db.close();
  }
});

test('农场周期小手只补读回包中空土地的好友，保留空地块并跳过缺席的好友', async (t) => {
  const [empty, idle, absent] = friends;
  const { ctx, engine, state, requests } = farmCycle({ noFish: true });
  state.hand = () => ok({ status: { [empty.uId]: { last: start }, [idle.uId]: { last: start } } });
  engine.observeFriendLand(actor, empty.uId, ok({ farmlandStatus: [] }), start);
  engine.observeFriendLand(actor, idle.uId, ok({ farmlandStatus: [{ a: 0, b: 0 }] }), start);
  t.mock.method(globalThis, 'setTimeout', (callback) => setImmediate(callback));
  await engine.runCycle(ctx);
  assert.deepEqual(requests.map(([action]) => action), ['GetFriend', 'GetHelp', '土地']);
  assert.equal(requests.at(-1)[1], empty.uId);
  requests.length = 0;
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests, [['土地', absent.uId, absent.uin]]);
});

test('十秒整仍不预置，最后九秒可预置，首次发现已经到期则留到下一拍', async () => {
  const [first, second] = friends;
  const land = { lands: [{ a: 1, b: 4, q: start - 570 }], observedAt: start, fedDog: false };
  const closedPond = { fish: [], observedAt: start };
  const rows = [first, second].flatMap(({ uId: uid }) => [{ uid, snapshot: land }, { uid, snapshot: closedPond }]);
  const fixture = await restoredFriendClock({ noScrounge: false }, rows, [first, second]);
  const { engine, advance, ctx, requests } = fixture;
  advance(20);
  await engine.runDueFarmFriends(ctx);
  advance(10);
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests, []);
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests.map(([cmd, uid]) => [cmd, uid]), [['土地', first.uId], ['土地', second.uId]]);

  const early = await restoredFriendClock({ noScrounge: false }, rows.filter(({ uid }) => uid === first.uId), [first]);
  early.advance(21);
  await early.engine.runDueFarmFriends(early.ctx);
  assert.deepEqual(early.requests, []);
  early.advance(9);
  await early.engine.runDueFarmFriends(early.ctx);
  assert.deepEqual(early.requests.map(([cmd, uid]) => [cmd, uid]), [['土地', first.uId]]);
});

test('活跃好友土地复查区分默认长 UID 间隔和跨季再生间隔', async () => {
  const [ordinary, seasonal] = friends;
  const ordinaryLand = { uid: ordinary.uId, snapshot: { lands: [{ a: 1, b: 6, q: start - 620, m: 10, l: 2 }], observedAt: start, fedDog: false } };
  const seasonalLand = { uid: seasonal.uId, snapshot: { lands: [{ a: 1, b: 7, q: start - 620, j: 0 }], observedAt: start, fedDog: false } };
  const knownPonds = [ordinary, seasonal].map(({ uId: uid }) => ({ uid, snapshot: { fish: [], observedAt: start } }));
  const { ctx, engine, advance, requests } = await restoredFriendClock({}, [ordinaryLand, seasonalLand, ...knownPonds], [ordinary, seasonal]);
  ctx.gamedata.crop = id => ({ ...crop(id), harvestNum: 3, totalGrowSeconds: 1200 });
  const uid = BigInt(ordinary.uId);
  const defaultSeconds = ((Number(uid % 24n) + 1) * 60 + Number(uid % 60n)) * 60;
  advance(99);
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests, []);
  advance(1);
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests.map(([cmd, target]) => [cmd, target]), [['土地', seasonal.uId]]);
  advance(defaultSeconds - 101);
  await engine.runDueFarmFriends(ctx);
  assert.equal(requests.length, 1);
  advance(1);
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests.map(([cmd, target]) => [cmd, target]), [['土地', seasonal.uId], ['土地', ordinary.uId]]);
});

test('长期不活跃的土地只在 UID 分配时段补查，缺少土地缓存的好友先读一次', async () => {
  const [inactive, cold] = friends;
  const offset = BigInt(inactive.uId);
  const hour = Number(offset % 24n) + 1;
  const retry = ((offset % 2n === 0n ? 24 : 48) * 60 + Number(offset % 60n)) * 60;
  const dayStart = Math.floor((start + 8 * 3600) / 86400) * 86400 - 8 * 3600;
  const scheduled = dayStart + hour * 3600;
  const row = { uid: inactive.uId, snapshot: { lands: [{ a: 1, b: 7, q: scheduled - 35 * 86400 }], observedAt: scheduled - retry, fedDog: false } };
  const { ctx, engine, advance, requests } = await restoredFriendClock({}, [row], [inactive, cold]);
  advance(scheduled - start - 1);
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests.map(([cmd, uid]) => [cmd, uid]), [['土地', cold.uId]]);
  advance(1);
  await engine.runDueFarmFriends(ctx);
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests.map(([cmd, uid]) => [cmd, uid]), [['土地', cold.uId], ['土地', inactive.uId]]);
});

test('鱼塘补查按完整 UID 计算，读失败后重新计时，关闭偷鱼仍只做读取', async () => {
  const [friend] = friends;
  const interval = (60 + Number(BigInt(friend.uId) % 60n)) * 60;
  const rows = [
    { uid: friend.uId, snapshot: { fish: [{ i: 0, fid: 5, p: start - 80, s: actor, o: 5, l: 1 }], observedAt: start } },
    { uid: friend.uId, snapshot: { lands: [{ a: 0, b: 0 }], observedAt: start, fedDog: false } },
  ];
  const { ctx, engine, state, advance, requests } = await restoredFriendClock({}, rows, [friend]);
  ctx.gamedata.fish = () => ({ growthSeconds: [10, 20, 60] });
  state.pond = () => failed;
  advance(interval - 1);
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests, []);
  advance(1);
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests.map(([name]) => name), ['MyFish']);
  advance(interval - 1);
  await engine.runDueFarmFriends(ctx);
  assert.equal(requests.length, 1);
  advance(1);
  state.pond = () => ok({ open: 1, fish: [{ i: 0, fid: 5, p: ctx.nowSec() - 60, o: 5, l: 4 }] });
  await engine.runDueFarmFriends(ctx);
  assert.deepEqual(requests.map(([name]) => name), ['MyFish', 'MyFish']);
});

test('价值门槛独立于狗，点券和加工目录可优先，红土地及短周期有机作物优先排除', () => {
  const plain = crop(1);
  const limited = { ...FARM_DEFAULTS, isDog: true, noStealByValue: true, noStealByValueMin: 100 };
  const eligible = (meta, options = limited, fed = false, farm20 = false, land = {}) =>
    canStealFriendCrop(land, meta, options, fed, () => farm20);
  assert.equal(eligible(plain), false);
  assert.equal(eligible({ ...plain, sellPrice: 100 }, limited, true), true);
  assert.equal(eligible({ ...plain, id: 40 }, limited, true), true);
  assert.equal(eligible({ ...plain, premium: true }, { ...limited, alwaysDq: true }, true), false);
  assert.equal(eligible({ ...plain, seedCouponPrice: 1 }, { ...limited, alwaysDq: true }, true), true);
  assert.equal(eligible({ ...plain, id: 2000 }, { ...limited, always20: true }, true), false);
  assert.equal(eligible(plain, { ...limited, always20: true }, true, true), true);
  assert.equal(eligible({ ...plain, id: 40 }, { ...limited, noRedLand: true }, false, false, { bitmap2: '1' }), false);
  assert.equal(eligible({ ...plain, id: 40 }, { ...limited, noRedLand: true }, false, false, { bitmap: 1, bitmap2: 2 }), true);
  assert.equal(eligible({ ...plain, id: 40, organicSeed: true, level: 0, totalGrowSeconds: 28799 }, limited), false);
  assert.equal(eligible({ ...plain, id: 40, organicSeed: true, level: 0, totalGrowSeconds: 28800 }, limited), true);
  assert.equal(friendHasFedDog({ dogId: '1', isHungry: false }), true);
  assert.equal(friendHasFedDog({ dogId: 1, isHungry: true }), false);
});

test('批量偷菜回包按 farmlandIndex 解析成功标记和状态，忽略未提交槽位', () => {
  const status = { output: '12', leavings: '4', min: 4, cropStatus: '6', thief: `12,${actor}` };
  const result = readFriendCropSteal(ok([
    { farmlandIndex: '2', code: '1', status, direction: '<b>偷取成功</b>' },
    { farmlandIndex: 0, code: 0, 'status.leavings': '2' },
    { farmlandIndex: 2, code: 0 },
    { farmlandIndex: 5, code: 1, status }, { code: 1 },
  ]), [0, 2]);
  assert.deepEqual([...result], [
    [2, { confirmed: true, land: { k: 12, m: 4, l: 4, b: 6, n: status.thief }, message: '偷取成功' }],
    [0, { confirmed: false, land: { m: 2 }, message: undefined }],
  ]);
  assert.equal(readFriendCropSteal(ok({ farmlandIndex: '0', code: 1, status }), [0]).get(0).confirmed, true);
  assert.equal(readFriendCropSteal(ok({ ecode: 0 }), [0]).size, 0);
});

test('农场巡检每个好友批量偷菜一次，只记逐槽确认的成功，空回包回读自己的农场', async () => {
  const { ctx, engine, state, requests, actions } = farmCycle({
    noFish: true, noScrounge: false, friendHelp: false, onlyXianHuang: true, onlyTuDiGong: true,
  });
  const mature = { a: 1, b: 6, m: 10, l: 1 };
  state.roster = () => ok(friends.slice(0, 2));
  state.land = () => ok({ farmlandStatus: [mature, { ...mature, n: actor }, mature, { ...mature, l: 10 }] });
  let attempts = 0;
  state.steal = () => ++attempts === 1
    ? ok([{ code: 1, farmlandIndex: 2 }, { code: 0, farmlandIndex: 0 }]) : ok([]);
  assert.equal(await engine.runCycle(ctx), true);
  assert.deepEqual(requests.slice(2), [
    ['土地', friends[1].uId, friends[1].uin], ['NCHBHome'], ['Scrounge', [0, 2], friends[1].uId, actor, friends[1].uin],
    ['土地', friends[0].uId, friends[0].uin], ['Scrounge', [0, 2], friends[0].uId, actor, friends[0].uin],
    ['GetMyFarm'],
  ]);
  assert.deepEqual(actions, ['偷取乙']);
});

test('仙皇及土地公开关只筛选 items[31] 的上贡对象，原版 f=2 查询后仅在本站未上贡时提交', async () => {
  const items = (itemId) => ({ 31: { itemId } });
  assert.equal(canOfferFriendTribute(items('92004'), true, false), true);
  assert.equal(canOfferFriendTribute(items(92002), true, false), false);
  assert.equal(canOfferFriendTribute(items(92002), true, true), true);
  assert.equal(canOfferFriendTribute(items(92003), false, false), true);
  assert.equal(canOfferFriendTribute(items(2), false, false), false);
  const { ctx, engine, state, requests } = farmCycle({
    noFish: true, noScrounge: true, friendHelp: false, shangGong: true, onlyXianHuang: true,
  });
  state.land = (uid) => ok({ farmlandStatus: [], items: items(uid === friends[1].uId ? 92002 : 92004) });
  const target = ({ uId, uin }) => ({ ownerId: uId, uIdx: actor, uinX: uin });
  let calls = 0;
  state.tributeCheck = () => ++calls === 1 ? ok({ ecode: 0 }) : ok({ message: `名单含账号 ${actor}，已记录` });
  assert.equal(await engine.runCycle(ctx), true);
  assert.deepEqual(requests.filter(([name]) => name.startsWith('NC')), [
    ['NCCheckSG', { ...target(friends[2]), f: 2 }], ['NCDoSG', target(friends[2])], ['NCCheckSG', { ...target(friends[0]), f: 2 }],
  ]);
});

test('实际批量 Scrounge CGI 提交零基列表和登录及好友身份，超时不重放', async () => {
  const requests = [];
  const cgi = new CgiClient({ now: () => start * 1000, gtk: () => '', async fetch(url, init) {
    const body = new URLSearchParams(init.body);
    requests.push([url, body.get('place'), body.get('ownerId'), body.get('uIdx'), body.get('uinX')]);
    return { ok: true, text: async () => '{"ecode":-10000}' };
  } });
  const friend = friends[0];
  assert.equal((await cgi.farmStealBatch([0, 2, 5], friend.uId, actor, friend.uin)).ok, false);
  assert.deepEqual(requests, [[
    'https://nc.qzone.qq.com/cgi-bin/cgi_farm_steal_v2?mod=farmlandstatus&act=scrounge', '0,2,5', friend.uId, actor, friend.uin,
  ]]);
});

test('小手错误保留未过期缓存，授权失效则停止巡检', async () => {
  const { ctx, engine, state, requests, errors } = farmCycle({ noFish: true });
  await engine.runCycle(ctx);
  requests.length = 0;
  state.hand = () => ({ ...ok({ status: [] }) });
  engine.resetCooldowns();
  await engine.runCycle(ctx);
  assert.deepEqual(requests.map(([command]) => command), ['GetHelp']);
  state.hand = () => ({ ...failed, authExpired: true, message: '授权过期' });
  engine.resetCooldowns();
  assert.equal(await engine.runCycle(ctx), false);
  assert.deepEqual(errors, ['授权过期']);
  assert.deepEqual(requests.map(([command]) => command), ['GetHelp', 'GetHelp']);
});

test('节气首页按 seedList 识别作物，周种子只取严格大于当前最大值的 count', () => {
  const season = readFriendSeasonSeeds(ok({ ecode: 0, seedList: [
    { id: 3, count: 0 }, { id: '7', count: '12' }, { id: 8, count: 12 }, { id: 9, count: '4' }, { id: 0, count: 99 },
  ] }));
  assert.deepEqual([...season.ids], [3, 7, 8, 9]);
  assert.equal(season.weekId, 7);
  assert.equal(readFriendSeasonSeeds(ok({ seedList: [{ id: 9, count: 0 }] })).weekId, undefined);
  assert.equal(readFriendSeasonSeeds(ok({ ecode: -2, seedList: [{ id: 9, count: 1 }] })), undefined);
  const options = { noScrounge: true, hbNoScroungeSeed: false, hbOnlyWeekSeed: true };
  assert.equal(friendSeasonCropAllowed(7, 0, season, 2, options), true);
  assert.equal(friendSeasonCropAllowed(8, 1, season, 2, options), false);
  assert.equal(friendSeasonCropAllowed(7, 1, season, 3, options), false);
  assert.equal(friendSeasonCropAllowed(2, 1, season, 0, { ...options, noScrounge: false }), true);
  assert.equal(friendSeasonCropAllowed(7, 1, season, 0, { ...options, hbNoScroungeSeed: true }), false);
});

test('禁普通偷菜与节气单独扫描可并存，周种子由首页决定', async () => {
  const { ctx, engine, state, requests } = farmCycle({
    noFish: true, noScrounge: true, hbNoScroungeSeed: false, hbOnlyWeekSeed: true,
    noRedLand: true, noStealByValue: true, noStealByValueMin: 200, friendHelp: false,
  });
  const ripe = { b: 6, m: 8, l: 1 };
  state.roster = () => ok(friends.slice(0, 1));
  state.season = () => ok({ seedList: [{ id: 7, count: 2 }, { id: 8, count: 8 }, { id: 9, count: 8 }] });
  state.land = () => ok({ farmlandStatus: [
    { ...ripe, a: 1, isHb: 1 }, { ...ripe, a: 9 }, { ...ripe, a: 8, bitmap2: 1 }, { ...ripe, a: 7 },
  ] });
  assert.equal(await engine.runCycle(ctx), true);
  assert.deepEqual(requests.slice(2), [
    ['土地', friends[0].uId, friends[0].uin], ['NCHBHome'],
    ['Scrounge', [2], friends[0].uId, actor, friends[0].uin],
  ]);
  assert.equal(requests.filter(([name]) => name === 'MyFish').length, 0);
});

test('节气上限提示每日累计三次，成功偷取不计入，普通作物仍可提交且换日重读节气首页', async () => {
  const { ctx, engine, state, requests, advance } = farmCycle({
    noFish: true, noScrounge: false, hbNoScroungeSeed: false, hbOnlyWeekSeed: false, friendHelp: false, autoHbOrderCommit: true,
  });
  ctx.gamedata.crop = (id) => ({ ...crop(1), id });
  const ripe = { b: 6, m: 8, l: 1 };
  const targets = Array.from({ length: 6 }, (_, index) => ({
    uId: String(80000000000000100n + BigInt(index)), uin: String(910100 + index), exp: 1200,
  }));
  state.roster = () => ok(targets);
  state.land = () => ok({ farmlandStatus: [{ ...ripe, a: 1 }, { ...ripe, a: 8 }] });
  state.season = () => ok({ seedList: [{ id: 8, count: 6 }] });
  const limited = { ...failed, data: [{ direction: '节气种子偷取已到上限' }] };
  assert.equal(hasFriendSeasonLimit(limited), true);
  let writes = 0;
  state.steal = () => {
    writes++;
    return [1, 3, 5].includes(writes) ? limited : ok([{ farmlandIndex: 0, code: 1 }, { farmlandIndex: 1, code: 1 }]);
  };
  assert.equal(await engine.runCycle(ctx), true);
  assert.deepEqual(requests.filter(([name]) => name === 'Scrounge').map(([, slots]) => slots), [[0, 1], [0, 1], [0, 1], [0, 1], [0, 1], [0]]);
  assert.equal(requests.filter(([name]) => name === 'NCHBHome').length, 1);

  requests.length = 0;
  advance(86400);
  engine.resetCooldowns();
  state.roster = () => ok(targets.slice(0, 1));
  state.hand = () => ok({ status: { [targets[0].uId]: { 1: start + 86400 } } });
  assert.equal(await engine.runCycle(ctx), true);
  assert.deepEqual(requests.filter(([name]) => name === 'Scrounge').map(([, slots]) => slots), [[0, 1]]);
  assert.equal(requests.filter(([name]) => name === 'NCHBHome').length, 1);
});

test('上贡只对负 cost 计次，按账号持久化五十次上限，重建 worker 后续用并在北京时间换日恢复', async () => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-farm-tribute-')));
  const midnight = Date.UTC(2030, 0, 1, 16) / 1000;
  const { ctx, state, requests, actions, advance } = farmCycle({
    noFish: true, noScrounge: true, friendHelp: false, shangGong: true, oneKeyPreset: '安全',
  });
  advance(midnight - 1 - start);
  try {
    const account = upsertAccount('910001', '上贡测试', 0, '', actor);
    const other = upsertAccount('910009', '上贡隔离测试', 0, '', '80000000000000009');
    const makeWorker = (row) => {
      const worker = new AccountWorker(row.id, {
        qq: row.qq, uId: row.uid, nickname: row.nickname, loggedIn: true, authExpired: false,
        now: () => ctx.nowSec() * 1000, authMode: () => 'oauth',
      }, ctx.cgi, ctx.gamedata, { push() {} }, ctx.farm, RANCH_DEFAULTS, ctx.global);
      worker.workGate = () => (domain) => domain === 'farm';
      worker.noteAction = ctx.noteAction;
      return worker;
    };
    const load = (id) => loadOptions(id, 'friendTribute', { day: '', uid: '', count: 0 });
    const day = (Date.UTC(2030, 0, 1) - Date.UTC(1899, 11, 30)) / 86_400_000;
    const desktop = decodeDesktopDaily(deflateSync(Buffer.from(JSON.stringify({
      NCToday: { Time: day }, NC: { ShangGongCnt: '$31' },
    }))), 'farm');
    assert.equal(importDesktopDaily(account.id, desktop, ctx.nowSec()).tributeCountImported, true);
    state.land = () => ok({ farmlandStatus: [], items: { 31: { itemId: 92004 } } });
    let sent = 0;
    state.tribute = () => ++sent === 1 ? ok({ ecode: 0, cost: 0 }) : ok({ cost: '-$14' });

    await makeWorker(account).checkFarmFriendClock();
    assert.equal(requests.filter(([name]) => name === 'NCDoSG').length, 2);
    assert.deepEqual(actions, ['上贡']);
    assert.deepEqual(load(account.id), { day: '2030-01-01', uid: actor, count: 50 });
    assert.equal(load(other.id).count, 0);

    saveOptions(account.id, 'friendTribute', { uid: actor, day: '2030-01-01', count: '9007199254740993' });
    requests.length = 0;
    const restarted = makeWorker(account);
    await restarted.checkFarmFriendClock();
    assert.ok(requests.some(([name]) => name === 'NCCheckSG'));
    assert.equal(requests.filter(([name]) => name === 'NCDoSG').length, 0);
    state.roster = () => ok(friends.slice(0, 1));
    await makeWorker(other).checkFarmFriendClock();
    assert.equal(load(other.id).count, 1);

    requests.length = 0;
    advance(1);
    restarted.farmEngine.resetCooldowns();
    state.hand = () => ok({ status: { [friends[0].uId]: { 7: midnight } } });
    await restarted.checkFarmFriendClock();
    assert.equal(requests.filter(([name]) => name === 'NCDoSG').length, 1);
    assert.deepEqual(load(account.id), { day: '2030-01-02', uid: actor, count: 1 });
  } finally {
    db.close();
  }
});
