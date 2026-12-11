import assert from 'node:assert/strict';
import { test } from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { experienceDay } from '../src/workers/experience.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { farmSmallHandStatus } from '../src/workers/modules/farmFriends.ts';
import { resolveWishFriends, wishScanTargets } from '../src/workers/modules/friendWishes.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const self = { uid: '80000000000000001', qq: '900001' };
const first = { uid: '80000000000000002', qq: '900002' };
const second = { uid: '80000000000000003', qq: '900003' };
const roster = [self, first, second].map(({ uid, qq }) => ({ uId: uid, uin: Number(qq) }));
const success = { ok: true, data: { ecode: 0 }, message: 'ok', raw: '' };
const unavailable = { ok: false, data: null, message: '', raw: '' };
const wishTarget = ({ uid, qq }) => ({ ownerId: uid, uIdx: self.uid, uinX: qq, uinY: self.qq });
const bless = (friend) => ['NCHelpWish', wishTarget(friend)];
const readWish = (friend) => ['NCGetWish', wishTarget(friend)];
const readLand = ({ uid, qq }) => ['GetFriendFarm', uid, qq];
const sendTimes = (...qqs) => ['NCWorkSendTimes', { uins: qqs.join(',') }];

test('小摊使用的好友名单解析器排除本人、已删好友和重复项', () => {
  assert.deepEqual(resolveWishFriends(roster, [`uid:${second.uid}`, 'uid:900002', 900002], self.uid, self.qq), [second, first]);
  const list = [900003, 900004, 900001, 900003, 900002];
  assert.deepEqual(resolveWishFriends(roster, list, self.uid, self.qq), [second, first]);
  assert.deepEqual(resolveWishFriends({ uId: first.uid }, list, self.uid, self.qq), []);
});

test('普通扫描只接受小手 status 中该好友的 12 标志为 1', () => {
  const reply = { ...success, data: { status: { [first.uid]: { 12: '1' }, [second.uid]: { 12: 0 }, '118': { 12: 1 } } } };
  assert.deepEqual([...wishScanTargets(farmSmallHandStatus(reply), [first, second])], [first.uid]);
  assert.equal(wishScanTargets(farmSmallHandStatus({ ...reply, ok: false }), [first, second]).size, 0);
  assert.equal(wishScanTargets(farmSmallHandStatus({ ...reply, data: { status: [] } }), [first, second]).size, 0);
});

function fixture(options = {}, response = () => success, home = () => ({
  ...success, data: { ecode: 0, status: 2, gift: '目标礼物', w_num: 3, max_wish: 4 },
})) {
  const calls = [];
  let now = 1_800_000_000;
  const cgi = new Proxy({
    getFarmFriendList: async () => { calls.push('GetFriend'); return { ...success, data: roster }; },
    farmGetFriendIndex: async (uid, qq) => {
      calls.push(readLand({ uid, qq }));
      return { ...success, data: { user: { uId: uid }, serverTime: { time: now }, farmlandStatus: [] } };
    },
    getFriendWishIndex: async (uid, qq) => { calls.push(readWish({ uid, qq })); return home(uid); },
    blessFarmWish: async (uid, qq) => { calls.push(bless({ uid, qq })); return response(wishTarget({ uid, qq })); },
    callNCOnce: async (action, params) => { calls.push([action, params]); return response(params); },
  }, { get: (target, key) => target[key] ?? (async () => unavailable) });
  const ctx = {
    uId: self.uid, qq: self.qq, cgi,
    gamedata: { crop: () => undefined, wishStarEventActive: () => false },
    farm: { ...FARM_DEFAULTS, closeLoginSign: true, helpScan: false, autoAcceptFriends: false, ...options },
    global: { ...GLOBAL_DEFAULTS, safeMode: false },
    whiteList: new Set([900004]),
    rawFarmIndex: null, rawTimeLands: [], rawFishList: [], rawMussel: null, rawHive: null,
    rawEssence: null, friends: [], nowSec: () => now,
    log() {}, noteAction() {}, onAuthExpired: (message) => calls.push(message), onStrike() {},
  };
  const runList = (engine, list = [900002, 900003]) => engine.blessDesktopWishList(ctx, list,
    () => !ctx.farm.noWish && !ctx.global.safeMode);
  const loadRoster = (engine) => engine.loadStartupFriendRoster(self.uid, self.qq, cgi, () => true);
  return { calls, ctx, runList, loadRoster, nextDay: () => { now += 86400; } };
}

test('自动祝福使用独立名单和登录 UID，关掉普通扫描不影响名单，NOWish 与安全模式均阻止写入', async () => {
  const { ctx, calls, runList, loadRoster } = fixture();
  const engine = new FarmEngine();
  assert.equal(await runList(engine), true);
  assert.deepEqual(calls, []);
  await loadRoster(engine);
  assert.equal(await runList(engine, [900002, `uid:${first.uid}`, 900003]), true);
  assert.deepEqual(calls.splice(0), ['GetFriend', bless(first), bless(first), bless(second)]);
  await engine.runCycle(ctx);
  assert.equal(calls.filter(([action]) => action === 'NCHelpWish').length, 0);

  for (const disabled of [{ noWish: true }, {}]) {
    const candidate = fixture(disabled);
    candidate.ctx.global.safeMode = !disabled.noWish;
    const disabledEngine = new FarmEngine();
    await candidate.loadRoster(disabledEngine);
    await candidate.runList(disabledEngine);
    assert.deepEqual(candidate.calls, ['GetFriend']);
  }
});

test('原版 -400 会终止当日后续好友祝福，跨日恢复；授权失效会停止整个农场循环', async () => {
  const { calls, runList, loadRoster, nextDay } = fixture({}, () => ({ ...unavailable, data: { ecode: '-400' } }));
  const engine = new FarmEngine();
  await loadRoster(engine);
  await runList(engine);
  assert.equal(calls.filter(Array.isArray).length, 1);
  engine.resetCooldowns();
  await runList(engine);
  assert.equal(calls.filter(Array.isArray).length, 1);
  nextDay();
  engine.resetCooldowns();
  await runList(engine);
  assert.equal(calls.filter(Array.isArray).length, 2);

  const expired = fixture({}, () => ({ ...unavailable, authExpired: true, message: '授权已失效' }));
  const expiredEngine = new FarmEngine();
  await expired.loadRoster(expiredEngine);
  assert.equal(await expired.runList(expiredEngine), false);
  assert.deepEqual(expired.calls, ['GetFriend', bless(first), '授权已失效']);
});

test('自家祝福收到 -400 也停止当天自动好友祝福，次日恢复', async () => {
  const { calls, ctx, runList, loadRoster, nextDay } = fixture();
  const engine = new FarmEngine();
  await loadRoster(engine);
  assert.deepEqual(calls.splice(0), ['GetFriend']);
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { uId: self.uid, now: () => ctx.nowSec() * 1000 }, farmEngine: engine,
    farmFrequency: { observe() {} }, farmDaily: { observe() {} },
  });
  worker.observeFarmNativeReply('NCHelpWish', { ...success, data: { ecode: -400 } }, wishTarget(self));
  assert.equal(await runList(engine), true);
  assert.deepEqual(calls, []);
  nextDay();
  assert.equal(await runList(engine), true);
  assert.deepEqual(calls, [bless(first), bless(second)]);
});

test('好友祝福确认后用同一目标收获，回读仍可祝福时继续处理该好友', async () => {
  const full = { ...success, data: { ecode: 0, self_status: 4 } };
  for (const { harvest, status, shouldRead, shouldBless } of [
    { harvest: success, status: 2, shouldRead: true, shouldBless: true },
    { harvest: success, status: 4, shouldRead: true, shouldBless: false },
    { harvest: unavailable, status: 2, shouldRead: false, shouldBless: false },
  ]) {
    const { calls, ctx, loadRoster, runList } = fixture({}, () => full, () => ({
      ...success, data: { ecode: '0', status, gift: '礼物', w_num: 0, max_wish: 4 },
    }));
    ctx.cgi.wishHarvest = async (uid, qq) => {
      calls.push(['NCHarvWish', wishTarget({ uid, qq })]);
      return harvest;
    };
    const engine = new FarmEngine();
    await loadRoster(engine);
    assert.equal(await runList(engine, [`uid:${first.uid}`]), true);
    assert.deepEqual(calls, [
      'GetFriend', bless(first), ['NCHarvWish', wishTarget(first)],
      ...(shouldRead ? [readWish(first)] : []), ...(shouldBless ? [bless(first)] : []),
    ]);
  }
});

test('农场开启小手后接着扫描其他农场好友，不依赖牧场好友缓存', async () => {
  const { ctx, calls } = fixture({ helpScan: true, friendHelp: false, noScrounge: true,
    hbNoScroungeSeed: true, autoBad: false, noFish: true, shangGong: false });
  ctx.cgi.farmStatusFilter = async (...args) => {
    calls.push(['GetHelp', ...args]);
    return { ...success, data: { status: { [first.uid]: { 12: 1 }, [second.uid]: { 12: 0 } } } };
  };
  assert.equal(await new FarmEngine().runCycle(ctx), true);
  assert.deepEqual(calls, [
    'GetFriend',
    ['GetHelp', self.uid, `${first.uid},${second.uid}`, `${first.qq},${second.qq}`],
    readLand(first), readWish(first), bless(first),
  ]);
});

test('农场小手共用同一笔回包，按原版键序处理普通好友的祝福', async (t) => {
  const { ctx, calls } = fixture({ helpScan: true, friendHelp: false, noScrounge: true,
    hbNoScroungeSeed: true, autoBad: false, noFish: true, shangGong: false });
  t.mock.method(globalThis, 'setTimeout', (callback) => setImmediate(callback));
  ctx.cgi.farmStatusFilter = async (...args) => {
    calls.push(['GetHelp', ...args]);
    return { ...success, data: { status: { [first.uid]: { 12: 1 }, [second.uid]: { 12: 1 } } } };
  };
  assert.equal(await new FarmEngine().runPeriodicFriendSmallHand(ctx), true);
  assert.deepEqual(calls, ['GetFriend', ['GetHelp', self.uid, `${first.uid},${second.uid}`, `${first.qq},${second.qq}`],
    readLand(second), readWish(second), bless(second), readLand(first), readWish(first), bless(first)]);
});

test('有效好友土地首页按原版追加祝福检查，土地和小手同时标记时仅检查一次', async (t) => {
  t.mock.method(globalThis, 'setTimeout', (callback) => setImmediate(callback));
  const { ctx, calls } = fixture({ helpScan: true, friendHelp: true, noFish: true });
  ctx.cgi.farmStatusFilter = async () => ({ ...success, data: { status: { [first.uid]: { 12: 1 }, [second.uid]: { 2: 1 } } } });
  assert.equal(await new FarmEngine().runPeriodicFriendSmallHand(ctx), true);
  assert.deepEqual(calls, ['GetFriend', readLand(second), readWish(second), bless(second),
    readLand(first), readWish(first), bless(first)]);
});

test('好友土地回包须包含对应账号和有效时间，达到祝福上限后保留普通土地检查', async (t) => {
  t.mock.method(globalThis, 'setTimeout', (callback) => setImmediate(callback));
  for (const reply of [
    { ...success, data: { farmlandStatus: [] } },
    { ...success, data: { serverTime: { time: 0 }, farmlandStatus: [] } },
    { ...success, data: { serverTime: { time: 1_800_000_001 } } },
    { ...success, data: { user: { uId: second.uid }, serverTime: { time: 1_800_000_001 }, farmlandStatus: [] } },
    { ...success, notFriend: true },
  ]) {
    const { ctx, calls } = fixture({ helpScan: true, friendHelp: true });
    ctx.cgi.farmStatusFilter = async () => ({ ...success, data: { status: { [first.uid]: { 12: 1 } } } });
    ctx.cgi.farmGetFriendIndex = async (uid, qq) => { calls.push(readLand({ uid, qq })); return reply; };
    assert.equal(await new FarmEngine().runPeriodicFriendSmallHand(ctx), true);
    assert.deepEqual(calls, ['GetFriend', readLand(first)]);
  }

  const { ctx, calls } = fixture({ helpScan: true, noFish: true }, () => ({ ...unavailable, data: { ecode: '-400' } }));
  ctx.cgi.farmStatusFilter = async () => ({ ...success, data: { status: { [first.uid]: { 12: 1 }, [second.uid]: { 2: 1 } } } });
  const engine = new FarmEngine();
  assert.equal(await engine.runPeriodicFriendSmallHand(ctx), true);
  assert.deepEqual(calls, ['GetFriend', readLand(second), readWish(second), bless(second), readLand(first)]);
  ctx.farm.friendHelp = false;
  ctx.farm.noScrounge = true;
  ctx.farm.hbNoScroungeSeed = true;
  ctx.farm.autoBad = false;
  ctx.farm.shangGong = false;
  engine.resetCooldowns();
  calls.length = 0;
  assert.equal(await engine.runPeriodicFriendSmallHand(ctx), true);
  assert.deepEqual(calls, []);
});

test('小手有标志仍按好友愿望、礼物和剩余名额判断，自己首页 send 达到 12 时当日停发', async () => {
  const scenarios = [
    { status: 0, gift: '礼物', w_num: 0, max_wish: 4 },
    { status: 3, gift: '礼物', w_num: 3, max_wish: 4 },
    { status: 4, gift: '礼物', w_num: 3, max_wish: 4 },
    { status: 2, gift: '', w_num: 3, max_wish: 4 },
    { status: 2, gift: '礼物', w_num: 4, max_wish: 4 },
  ];
  for (const home of scenarios) {
    const { ctx, calls } = fixture({ helpScan: true }, undefined, () => ({ ...success, data: { ...home, ecode: 0 } }));
    ctx.cgi.farmStatusFilter = async () => ({ ...success, data: { status: { [first.uid]: { 12: 1 } } } });
    assert.equal(await new FarmEngine().runCycle(ctx), true);
    assert.deepEqual(calls, ['GetFriend', readLand(first), readWish(first)]);
  }
  const { calls, ctx, nextDay, runList, loadRoster } = fixture();
  const engine = new FarmEngine();
  await loadRoster(engine);
  assert.deepEqual(calls.splice(0), ['GetFriend']);
  engine.observeFriendWishCount(self.uid, '4294967296', ctx.nowSec());
  engine.observeFriendWishCount(self.uid, '11', ctx.nowSec());
  await runList(engine);
  assert.deepEqual(calls, []);
  nextDay();
  await runList(engine);
  assert.deepEqual(calls, [bless(first), bless(second)]);
});

test('名单在登录只派发一次，跨日后由独立账号任务处理同一名单', async () => {
  const { ctx, calls, nextDay } = fixture();
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { loggedIn: true, uId: self.uid, qq: self.qq, now: () => ctx.nowSec() * 1000 },
    farm: ctx.farm, global: { ...ctx.global, loginFarm: true }, friendListsProvider: () => ({ bless: [900003, 900002] }),
    ranchAuthRevision: 1, lastRawFarm: {}, wishQueue: Promise.resolve(),
    log() {}, noteAction() {}, farmEngine: new FarmEngine(), cgi: ctx.cgi,
    canWork: () => false,
    queueFarmTraining() {},
    async runDesktopFarmLandDevelopment() { return true; },
    async initializeFarmFriendStartup(revision, phase = 'roster') {
      return phase === 'visits' || AccountWorker.prototype.initializeFarmFriendStartup.call(this, revision, phase);
    },
    async runDesktopFarmDaily() { return true; },
    async runDesktopNutrientsWhileWorking() {},
    async runDesktopWorkshopGifts() {},
  });
  assert.deepEqual(await Promise.all([worker.runDesktopFarmLoginDaily(true), worker.runDesktopFarmLoginDaily(true)]), [true, true]);
  assert.deepEqual(calls.splice(0), ['GetFriend', bless(second), bless(first)]);
  nextDay();
  await worker.runDelayedFarmRollover(experienceDay(ctx.nowSec()), 1);
  assert.deepEqual(calls, [bless(second), bless(first)]);
});

function giftWorker(roster = [self, first, second], response = () => success) {
  const calls = [], logs = [];
  let now = Date.parse('2026-12-07T15:59:59.500Z');
  const cgi = {
    async getFarmFriendList() {
      return { ...success, data: roster.map(({ uid, qq, nick }) => ({ uId: uid, uin: qq, userName: nick })) };
    },
    async farmStatusFilter() { return { ...success, data: { status: {} } }; },
    async readFarmFamilyTeam() { return unavailable; },
    async callNC() { return unavailable; },
    async callNCOnce(...args) { calls.push(args); return response(args, calls.length); },
  };
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { loggedIn: true, qq: self.qq, uId: self.uid, now: () => now },
    cgi, farmEngine: new FarmEngine(), ranchAuthRevision: 1,
    global: { ...GLOBAL_DEFAULTS, loginFarm: true, safeMode: false },
    farm: { ...FARM_DEFAULTS, noWish: true }, log: (_channel, message) => logs.push(message),
    checkDesktopWarehouseAutoSaleClock() {}, async runDesktopNutrientsWhileWorking() {},
  });
  const execute = (payload) => worker.executePopupAction('赠送加工次数', 'farm', { menu: 'WhiteMenu', ...payload });
  const rememberRoster = () => worker.farmEngine.initializeFriendRoster(self.uid, self.qq, cgi, () => true);
  return { worker, calls, logs, execute, rememberRoster, nextDay: () => { now += 1000; } };
}

test('相邻长 QQ 分别解析为目标好友，删除菜单保留所选号码的末位', async () => {
  const qqs = ['9007199254740992', '9007199254740993'];
  const rows = [first, second].map(({ uid }, i) => ({ uId: uid, uin: qqs[i] }));
  assert.deepEqual(resolveWishFriends(rows, [qqs[1]], self.uid, self.qq), [{ uid: second.uid, qq: qqs[1] }]);
  const { worker, calls } = giftWorker();
  worker.userAction = () => {};
  worker.cgi.callNC = async (...args) => { calls.push(args); return success; };
  for (const targetId of qqs) await worker.executePopupAction('删好友', 'farm', { targetId });
  assert.deepEqual(calls, qqs.map(fuin => ['NCDelFri', { fuin }]));
});

test('手动赠送按选中行顺序逐人发送精确 QQ，明确回包才记录成功', async () => {
  const long = { ...second, qq: '9007199254740993', nick: '另一位好友' };
  const replies = [{ ...success, data: { code: 1 } }, success];
  const { worker, calls, logs, execute } = giftWorker([self, first, long], () => replies.shift() ?? success);
  const multi = await execute({ targetIds: [first.qq, Number(first.qq), long.qq] });
  assert.equal(multi.ok, false);
  assert.match(multi.message, /1\/2/);
  assert.deepEqual(calls, [sendTimes(first.qq), sendTimes(long.qq)]);
  assert.deepEqual(logs, ['赠送 [另一位好友] 加工次数成功']);

  assert.equal((await execute({ targetId: 900002 })).ok, true);
  for (const targetId of [0, self.qq, first.uid, 900004]) {
    assert.equal((await execute({ targetId })).ok, false);
  }
  worker.session.loggedIn = false;
  assert.equal((await execute({ targetId: first.qq })).ok, false);
  assert.deepEqual(calls.slice(2), [sendTimes(first.qq)]);
});

test('跨日才按名单每 10 人赠送一批，分享祝福开关不影响赠送', async t => {
  t.mock.timers.enable({ apis: ['setInterval', 'setTimeout'] });
  t.mock.method(Math, 'random', () => 1 / 60);
  const others = Array.from({ length: 23 }, (_, i) => ({ uid: String(i + 1100), qq: String(i + 1200) }));
  const { worker, calls, nextDay, rememberRoster } = giftWorker([self, ...others], (_, index) => index === 1 ? unavailable : success);
  await rememberRoster();
  worker.startDesktopFarmCalendar();
  try {
    t.mock.timers.tick(1000);
    assert.deepEqual(calls, []);
    nextDay();
    t.mock.timers.tick(1000);
    assert.deepEqual(calls, []);
    t.mock.timers.tick(1000);
    for (let i = 0; i < 6; i++) await new Promise(resolve => setImmediate(resolve));
    assert.deepEqual(calls, [others.slice(0, 10), others.slice(10, 20), others.slice(20)].map(
      group => sendTimes(...group.map(({ qq }) => qq))));
    t.mock.timers.tick(2000);
    assert.equal(calls.length, 3);
  } finally {
    clearInterval(worker.desktopFarmCalendar);
    clearTimeout(worker.desktopNutrientRetry);
  }
});

test('跨日发送在旧授权、日期变更或安全模式下停止', async () => {
  const { worker, calls, nextDay, rememberRoster } = giftWorker([self, first, second]);
  await rememberRoster();
  nextDay();
  await worker.runDesktopWorkshopGifts('2026-12-08', 0);
  await worker.runDesktopWorkshopGifts('2026-12-07', 1);
  worker.global.safeMode = true;
  await worker.runDesktopWorkshopGifts('2026-12-08', 1);
  assert.deepEqual(calls, []);
});

test('加工坊线上表单保留登录身份，赠送无 place，领取无 uinX，首页带自家 UID', async () => {
  const requests = [];
  const client = new CgiClient({
    ...self, uId: self.uid, now: () => 1_800_000_000_000, gtk: () => '',
    fetch: async (url, init) => {
      requests.push([new URL(url).pathname, new URLSearchParams(init.body)]);
      return new Response('{"ecode":0}');
    },
  });
  await client.callNCOnce('NCWorkSendTimes', { uins: `${first.qq},${second.qq}` });
  await client.callNCOnce('NCWorkGetTimes', { index: '0', cmd: 1, uin: first.qq });
  await client.getWorkIndex(self.uid);
  const shared = ['appid', 'farmKey', 'farmKey2', 'farmTime', 'uIdx', 'uinY'];
  assert.deepEqual(requests.map(([path, form]) => [path, form.get('appid'), [...form.keys()].sort()]), [
    ['/cgi-bin/cgi_farm_work_present', '353', [...shared, 'uins'].sort()],
    ['/cgi-bin/cgi_farm_work_recieve', '353', [...shared, 'cmd', 'index', 'uin'].sort()],
    ['/cgi-bin/cgi_farm_work_index', '353', [...shared, 'uid', 'ownerId', 'uinX'].sort()],
  ]);
  assert.ok(requests.every(([, form]) => form.get('uIdx') === self.uid && form.get('uinY') === self.qq));
  assert.equal(requests[0][1].get('uins'), `${first.qq},${second.qq}`);
  assert.equal(requests[1][1].get('uin'), first.qq);
  assert.equal(requests[2][1].get('uid'), self.uid);
  assert.equal(requests[2][1].get('ownerId'), self.uid);
  assert.equal(requests[2][1].get('uinX'), self.qq);
});
