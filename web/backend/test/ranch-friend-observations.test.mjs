import assert from 'node:assert/strict';
import { mkdtempSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { DatabaseSync } from 'node:sqlite';
import test from 'node:test';
import { GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import {
  claimRanchFarmWake, consumeRanchFriendObservation, deleteAccount, loadRanchFriendObservations, openDb, removeRanchFriendObservation,
  saveRanchFriendObservation, upsertAccount,
} from '../src/db.ts';
import { RanchEngine } from '../src/workers/ranchEngine.ts';
import { desktopRanchDay, ranchAnimalStage, ranchFriendSignature, ranchPostPrediction, readCachedRanchFriend } from '../src/workers/modules/ranchProducts.ts';

test('好友读取和回访使用同一秒内的精确时刻，重建工作器仍在到期点派发', async () => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-ranch-friend-milliseconds-')));
  try {
    const actor = '80000000000000001';
    const account = upsertAccount('910216', '好友毫秒回访', 0, '', actor);
    const friend = { uid: '80000000000000100', qq: 910100, nick: '隔离牧友', ranchLevel: 42 };
    const start = 1_800_000_000;
    let clock = start + 0.25;
    const reads = [];
    const ctx = {
      uId: actor, friends: [friend], nowSec: () => Math.floor(clock), friendClockSeconds: () => clock,
      whiteList: new Set(), global: { ...GLOBAL_DEFAULTS, safeMode: false },
      ranch: { ...RANCH_DEFAULTS, lowLevel: false, friendPost: true, friendHelp: false, autoFeed: false, noScrounge: true },
      rawEnter: null, gamedata: { animal: id => ({ id, goldDiamond: false }) },
      cgi: {
        async getFriendPasture(target) {
          reads.push([target, clock]);
          return reads.length === 1 ? { ok: true, raw: '', message: '', data: {
            serverTime: { time: start }, animalFood: 100, animal: [{ cId: 31, buyTime: start - 60, status: 2, statusNext: 3, growTimeNext: 1 }],
          } } : { ok: false, raw: '', data: null, message: '未取得首页' };
        },
      },
      friendCache: {
        load: () => loadRanchFriendObservations(account.id, actor),
        save: row => saveRanchFriendObservation(account.id, actor, row),
        consume: (row, revisit) => consumeRanchFriendObservation(account.id, actor, row, revisit),
      },
      log() {}, noteAction() {}, onAuthExpired: assert.fail, onStrike: assert.fail,
    };
    await new RanchEngine().refreshAfterManualFeed(ctx, friend, false);
    let [saved] = ctx.friendCache.load();
    assert.deepEqual([saved.observedAt, saved.postAt], [start + 0.25, start + 1.25]);

    const restored = new RanchEngine();
    clock = start + 1.125;
    await restored.runDueFriendPastures(ctx);
    assert.deepEqual(reads, [[friend.uid, start + 0.25]]);
    clock = start + 1.25;
    await restored.runDueFriendPastures(ctx);
    assert.deepEqual(reads, [[friend.uid, start + 0.25], [friend.uid, start + 1.25]]);
    [saved] = ctx.friendCache.load();
    assert.equal(saved.postAt, null);
  } finally { db.close(); }
});

test('连续缺少动物列表的首页更新好友时钟，重启后仍按原动物时钟回访', async () => {
  const dir = mkdtempSync(join(tmpdir(), 'qqhelper-ranch-partial-clock-'));
  let db = openDb(dir);
  try {
    const actor = '80000000000000001';
    const friend = { uid: '80000000000000040', qq: 910040, nick: '隔离牧友', ranchLevel: 42 };
    const account = upsertAccount('910040', '部分牧场首页', 0, '', actor);
    const start = 1_800_000_000;
    let clock = start + 0.25;
    let home = { serverTime: { time: start }, animal: [
      { cId: 31, buyTime: start - 60, status: 6, statusNext: 6, growTimeNext: 30 },
    ] };
    const reads = [];
    const ctx = {
      uId: actor, friends: [friend], nowSec: () => Math.floor(clock), friendClockSeconds: () => clock,
      whiteList: new Set(), global: { ...GLOBAL_DEFAULTS, safeMode: false },
      ranch: { ...RANCH_DEFAULTS, lowLevel: false, friendPost: false, friendHelp: false, autoFeed: false, noScrounge: true },
      rawEnter: null,
      cgi: {
        async getFriendPasture(target) {
          reads.push([target, clock]);
          return home ? { ok: true, data: home, raw: '', message: '' }
            : { ok: false, data: null, raw: '', message: '未取得首页' };
        },
      },
      friendCache: {
        load: () => loadRanchFriendObservations(account.id, actor),
        save: row => saveRanchFriendObservation(account.id, actor, row),
        consume: (row, revisit) => consumeRanchFriendObservation(account.id, actor, row, revisit),
      },
      log() {}, noteAction() {}, onAuthExpired: assert.fail, onStrike: assert.fail,
    };
    const engine = new RanchEngine();
    const inspect = worker => worker.inspectFriendPasture(ctx, friend.uid, friend.nick);
    await inspect(engine);
    const [original] = ctx.friendCache.load();
    assert.equal(original.animalReadAt, null);
    assert.equal(engine.friendListTiming(actor, friend.uid, false).at, start + 30.25);

    for (const offset of [60.5, 120.75]) {
      clock = start + offset;
      home = { serverTime: { time: Math.floor(clock) } };
      await inspect(engine);
    }
    const [partial] = ctx.friendCache.load();
    assert.deepEqual([partial.observedAt, partial.animalReadAt, partial.revisitAt, partial.signature],
      [start + 120.75, start + 0.25, original.revisitAt, original.signature]);
    assert.equal(partial.feedQuantity, 0, '缺草的部分首页不为已经终态的动物派发补草');
    assert.equal(ctx.friendCache.consume({ ...partial, animalReadAt: null }, true), false);

    db.close();
    db = openDb(dir);
    const restored = new RanchEngine();
    restored.prepareFriendRoster(ctx);
    assert.equal(restored.friendListTiming(actor, friend.uid, false).at, start + 30.25);
    home = undefined;
    reads.length = 0;
    clock = start + 3599.25;
    await restored.runDueFriendPastures(ctx);
    assert.deepEqual(reads, []);
    clock = start + 3601.25;
    await restored.runDueFriendPastures(ctx);
    assert.deepEqual(reads, [[friend.uid, start + 3601.25]]);
    assert.equal(ctx.friendCache.load()[0].revisitAt, null);

    home = { serverTime: { time: Math.floor(clock) }, animal: [] };
    await inspect(restored);
    assert.equal(ctx.friendCache.load()[0].animalReadAt, null);
    assert.equal(restored.friendListTiming(actor, friend.uid, false).whenDue, '空地');
  } finally { db.close(); }
});

test('预测的赶产毫秒读回后仍完整，服务器的剩余秒数经整数读取', () => {
  const readAt = 1_800_000_000.25;
  const animal = { cId: 31, buyTime: 1_800_000_000 - 60, status: 2, statusNext: 3, growTimeNext: 1.5 };
  const prediction = ranchPostPrediction(animal, 1.25);
  const { animals } = readCachedRanchFriend(ranchFriendSignature([animal, prediction], 10));
  assert.deepEqual(animals.map(row => ranchAnimalStage(row, readAt).at), [readAt + 2, readAt + 16.25]);
});

test('牧场候选升级旧库后恢复，读回和缓存补草都在派发前原子消耗', async () => {
  const dir = mkdtempSync(join(tmpdir(), 'qqhelper-ranch-friend-observations-'));
  const legacy = new DatabaseSync(join(dir, 'qqhelper.db'));
  legacy.exec(`CREATE TABLE ranch_friend_observations (
    account_id INTEGER NOT NULL, actor_uid TEXT NOT NULL, friend_uid TEXT NOT NULL, observed_at INTEGER NOT NULL,
    post_at INTEGER, steal_at INTEGER, signature TEXT NOT NULL, PRIMARY KEY(account_id, actor_uid, friend_uid)
  );
  INSERT INTO ranch_friend_observations VALUES (99, 'old-actor', 'old-friend', 800, 900, NULL, '[]');`);
  legacy.close();
  const db = openDb(dir);
  try {
    assert.deepEqual(loadRanchFriendObservations(99, 'old-actor').map(row => ({ ...row })), [{
      uid: 'old-friend', observedAt: 800, animalReadAt: null, postAt: 900, stealAt: null, feedQuantity: 0, feedingGuard: 0,
      revisitAt: null, revisitUntil: null, animalActivityUntil: null, farmWakeAttemptAt: 0, selectedAnimal: null, signature: '[]',
    }]);
    const actor = '80000000000000009';
    const otherActor = '80000000000000010';
    const first = upsertAccount('910009', '好友时点', 0, '', actor);
    const second = upsertAccount('910010', '另一账号', 0, '', otherActor);
    const friend = { uid: '80000000000000011', qq: 910011, nick: '隔离牧友', ranchLevel: 42 };
    const start = 1_800_000_000;
    let now = start;
    const calls = [];
    const read = Promise.withResolvers();
    const ok = data => ({ ok: true, data, raw: '', message: '' });
    const failed = { ok: false, data: null, raw: '', message: '超时' };
    const fixture = (accountId, uid, friends) => ({
      uId: uid, friends, nowSec: () => now, whiteList: new Set(),
      global: { ...GLOBAL_DEFAULTS, safeMode: false },
      ranch: { ...RANCH_DEFAULTS, friendPost: true, noScrounge: false, myPost: false, myHelp: false,
        friendHelp: false, scanFriendRest: false, scanFriendDelayLow: 1, scanFriendDelayHigh: 1 },
      rawEnter: null, rawHighAnimals: null,
      gamedata: { animal: id => ({ id, goldDiamond: false }) },
      cgi: {
        async callMC(name) {
          if (name === 'GetMCHelp') return ok({ userFlag: Object.fromEntries(friends.map(({ uid }) => [uid, { g: Math.floor(25569 + (now + 28800) / 86400) + 1 }])) });
          return failed;
        },
        async getFriendPasture(target) {
          calls.push([uid, target, now]);
          if (now > start) return read.promise;
          return ok({ animal: [{ cId: 31, buyTime: start - 60, status: 2, statusNext: 3, growTimeNext: 2 }] });
        },
      },
      friendCache: {
        load: () => loadRanchFriendObservations(accountId, uid),
        save: row => saveRanchFriendObservation(accountId, uid, row),
        consume: (row, consumeRevisit) => consumeRanchFriendObservation(accountId, uid, row, consumeRevisit),
        claimFarmWake: (target, row, now) => claimRanchFarmWake(accountId, uid, target, row, now),
        remove: target => removeRanchFriendObservation(accountId, uid, target),
      },
      log() {}, noteAction() {}, onAuthExpired: assert.fail, onStrike: assert.fail,
    });

    await new RanchEngine().runCycle(fixture(first.id, actor, [friend]));
    const [saved] = loadRanchFriendObservations(first.id, actor);
    assert.deepEqual([saved.uid, saved.observedAt, saved.postAt, saved.stealAt], [friend.uid, start, start + 2, null]);
    assert.equal(saved.selectedAnimal, 0);
    const counter = new RanchEngine();
    const countContext = fixture(first.id, actor, [friend]);
    assert.equal(counter.activeFriendCount({ ...countContext, nowSec: () => saved.animalActivityUntil }), 1);
    assert.equal(counter.activeFriendCount({ ...countContext, nowSec: () => saved.animalActivityUntil + 1 }), 0);
    assert.deepEqual(loadRanchFriendObservations(first.id, otherActor), []);
    assert.deepEqual(loadRanchFriendObservations(second.id, actor), []);

    const restored = new RanchEngine();
    const alreadyLoaded = new RanchEngine();
    now++;
    await restored.runDueFriendPastures(fixture(first.id, actor, [friend]));
    assert.deepEqual(restored.friendListTiming(actor, friend.uid, false), {
      at: start + 2, stageDay: desktopRanchDay(start) + 2 / 86400, whenDue: '成长期', suffix: '',
    });
    assert.equal(restored.friendListTiming(otherActor, friend.uid, false), undefined);
    await alreadyLoaded.runDueFriendPastures(fixture(first.id, actor, [friend]));
    now++;
    await restored.runDueFriendPastures(fixture(first.id, actor, []));
    await new RanchEngine().runDueFriendPastures(fixture(first.id, otherActor, [friend]));
    await new RanchEngine().runDueFriendPastures(fixture(second.id, actor, [friend]));
    assert.deepEqual(calls, [[actor, friend.uid, start]]);

    const attempt = restored.runDueFriendPastures(fixture(first.id, actor, [friend]));
    assert.deepEqual(calls.at(-1), [actor, friend.uid, start + 2]);
    assert.deepEqual(loadRanchFriendObservations(first.id, actor).map(row => ({ ...row })), [{ ...saved, postAt: null }]);
    assert.equal(restored.friendListTiming(actor, friend.uid, false).at, start + 2);
    await alreadyLoaded.runDueFriendPastures(fixture(first.id, actor, [friend]));
    await new RanchEngine().runDueFriendPastures(fixture(first.id, actor, [friend]));
    assert.equal(calls.length, 2, '回包未返回就重建执行器时，同一候选已从数据库消费');
    read.resolve({ ...failed, notFriend: true });
    await attempt;
    assert.equal(restored.friendListTiming(actor, friend.uid, false), undefined);
    assert.deepEqual(loadRanchFriendObservations(first.id, actor), []);

    now = start;
    saveRanchFriendObservation(first.id, actor, { ...saved, postAt: start + 40, feedQuantity: 8 });
    const sent = Promise.withResolvers();
    const feedReply = Promise.withResolvers();
    const feedContext = fixture(first.id, actor, [friend]);
    feedContext.ranch.autoFeed = true;
    feedContext.cgi.mcFeedFriendPasture = async (...args) => {
      sent.resolve(args);
      return feedReply.promise;
    };
    let followUps = 0;
    feedContext.cgi.getFriendPasture = async () => { followUps++; return failed; };
    const feeder = new RanchEngine();
    const competingFeeder = new RanchEngine();
    await feeder.runDueFriendPastures(feedContext);
    await competingFeeder.runDueFriendPastures(feedContext);
    now++;
    const feeding = feeder.runDueFriendPastures(feedContext);
    assert.deepEqual(await sent.promise, [8, friend.uid, actor]);
    assert.equal(loadRanchFriendObservations(first.id, actor)[0].feedQuantity, 0);
    await competingFeeder.runDueFriendPastures({
      ...feedContext, cgi: { ...feedContext.cgi, mcFeedFriendPasture: assert.fail },
    });
    feedReply.resolve(ok({ code: 1, added: 8 }));
    await feeding;
    assert.equal(followUps, 1);

    // This UID delays revisits by 20 hours and 31 minutes. At the exact second,
    // subtracting the stored Delphi dates at this origin still yields 1,230 whole minutes.
    const scheduledRetry = start + 73_860;
    saveRanchFriendObservation(first.id, actor, {
      ...saved, postAt: null, revisitAt: scheduledRetry, revisitUntil: scheduledRetry + 120,
    });
    const restoredRetry = new RanchEngine();
    const competingRetry = new RanchEngine();
    const retryContext = fixture(first.id, actor, [friend]);
    retryContext.ranch.friendPost = false;
    retryContext.ranch.noScrounge = true;
    retryContext.cgi.getFriendPasture = async () => { followUps++; return failed; };
    now = scheduledRetry;
    await restoredRetry.runDueFriendPastures(retryContext);
    await competingRetry.runDueFriendPastures(retryContext);
    assert.equal(followUps, 1);
    now++;
    await Promise.all([restoredRetry.runDueFriendPastures(retryContext), competingRetry.runDueFriendPastures(retryContext)]);
    assert.equal(followUps, 2);
    assert.equal(loadRanchFriendObservations(first.id, actor)[0].revisitAt, null);

    const unread = { ...friend, uid: '80000000000000012' };
    const wakeContext = fixture(first.id, actor, [unread]);
    let wakeReads = 0;
    wakeContext.cgi.getFriendPasture = async () => { wakeReads++; return failed; };
    const wakers = [new RanchEngine(), new RanchEngine()];
    const wakeUnseen = () => ({ wake: [unread.uid], inactive: [] });
    for (const engine of wakers) engine.applyFarmFriendTiming(wakeContext, wakeUnseen);
    await Promise.all(wakers.map(engine => engine.runDueFriendPastures(wakeContext)));
    assert.equal(wakeReads, 1);
    const wake = loadRanchFriendObservations(first.id, actor).find(row => row.uid === unread.uid);
    assert.deepEqual([wake.observedAt, wake.farmWakeAttemptAt], [0, now]);
    const restoredWake = new RanchEngine();
    restoredWake.applyFarmFriendTiming(wakeContext, wakeUnseen);
    await restoredWake.runDueFriendPastures(wakeContext);
    assert.equal(wakeReads, 1);
    now++;
    restoredWake.applyFarmFriendTiming(wakeContext, wakeUnseen);
    await restoredWake.runDueFriendPastures(wakeContext);
    assert.equal(wakeReads, 2);

    const unseen = { ...friend, uid: '80000000000000013', ranchLevel: 1 };
    const startupContext = fixture(first.id, actor, [unseen]);
    startupContext.ranch = { ...startupContext.ranch, helpScan: false, lowLevel: true, lowLevelValue: 10 };
    const startupReply = Promise.withResolvers();
    let startupReads = 0;
    startupContext.cgi.getFriendPasture = async () => {
      startupReads++;
      return startupReads === 1 ? startupReply.promise : ok({ code: 1, animal: [] });
    };
    const [startup, competingStartup] = [new RanchEngine(), new RanchEngine()];
    await startup.runDueFriendPastures(startupContext);
    assert.equal(startupReads, 0);
    startupContext.farmRosterReady = true;
    startupContext.ranch.oneKeyPreset = '安全';
    await startup.runDueFriendPastures(startupContext);
    assert.equal(startupReads, 0);
    startupContext.ranch.oneKeyPreset = '默认';
    const reading = startup.runDueFriendPastures(startupContext);
    await competingStartup.runDueFriendPastures(startupContext);
    assert.equal(startupReads, 1);
    startupReply.resolve(ok({ code: 0, errorType: 'limit' }));
    await reading;
    await startup.runDueFriendPastures(startupContext);
    assert.equal(startupReads, 1);
    now++;
    await Promise.all([startup.runDueFriendPastures(startupContext), competingStartup.runDueFriendPastures(startupContext)]);
    assert.equal(startupReads, 2);
    const initialized = loadRanchFriendObservations(first.id, actor).find(row => row.uid === unseen.uid);
    assert.equal(initialized.observedAt, now);
    now++;
    await new RanchEngine().runDueFriendPastures(startupContext);
    assert.equal(startupReads, 2);

    saveRanchFriendObservation(first.id, actor, saved);
    saveRanchFriendObservation(second.id, otherActor, saved);
    deleteAccount(first.id);
    saveRanchFriendObservation(first.id, actor, saved);
    assert.deepEqual(loadRanchFriendObservations(first.id, actor), []);
    assert.deepEqual(loadRanchFriendObservations(second.id, otherActor), [saved]);
  } finally {
    db.close();
  }
});
