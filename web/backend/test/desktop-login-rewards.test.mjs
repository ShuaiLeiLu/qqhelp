import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { CgiClient, withAutomaticWork } from '../src/qq/cgi.ts';
import { buildFarmSign } from '../src/qq/session.ts';
import { claimFarmAtlasActivityPack, runFarmAssessment, runFarmMobileRewards, runRanchMobileRewards } from '../src/workers/modules/desktopLoginRewards.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const now = 1925409600;
const qq = '910003';
const uid = '80000000000000001';
const wheelHome = 'cgi_farm_ios_zhuanpan_index';
const wheelDraw = 'cgi_farm_ios_zhuanpan_gift';
const alarm = 'exchange_gift';
const mobileInfo = 'gift_info';
const mobileClaim = 'gift_send';
const assessmentHome = 'cgi_farm_judge_score_index';
const assessmentDraw = 'cgi_farm_judge_score_draw';
const activityPaths = new Set([wheelHome, wheelDraw, alarm, mobileInfo, mobileClaim, assessmentHome, assessmentDraw]);

function fixture() {
  const calls = [];
  const notes = [];
  const replies = {
    [wheelHome]: { ecode: -11 },
    [wheelDraw]: { ecode: '0', gift: [{ type: 1, id: 37, num: 3 }, { type: 6, num: 80 }, { type: 23, id: 29, num: 2 }, { type: 99, id: 15 }] },
    [alarm]: { ecode: 0, item: [{ type: 101, id: 37, num: 5 }, { type: 106, num: 90 }, { type: 106, num: 0 }] },
    [mobileInfo]: 'callback({"login":{"count":"1"}});',
    [mobileClaim]: { ecode: 0, gifts: [{ type: 101, id: 37 }, { type: 106, val: 60, num: 100 }] },
    [assessmentHome]: { code: '1', land: 12, crop: 25, fish: '51', item: 5, dog: 7, score: 90 },
    [assessmentDraw]: { ecode: 0 },
  };
  const session = {
    qq, uId: uid, loggedIn: true, now: () => now * 1000, farmNow: () => now * 1000,
    authMode: () => 'oauth', gtk: () => '1234', syncServerUnixSec() {},
    markExpired() { this.loggedIn = false; this.authExpired = true; },
    async fetch(address, init) {
      const url = new URL(address);
      const path = url.pathname.split('/').at(-1);
      const form = Object.fromEntries(new URLSearchParams(init.body));
      calls.push({ path, url, form, headers: init.headers, method: init.method });
      const value = replies[path === alarm && form.actid === '1006' ? form.packid : path] ?? { ecode: -1 };
      if (value instanceof Error) throw value;
      return typeof value === 'string' ? new Response(value) : Response.json(value);
    },
  };
  const cgi = new CgiClient(session, '');
  cgi.setPacing(false);
  const cropName = (id) => id === 37 ? '白璧无瑕' : undefined;
  const fishName = (id) => id === 29 ? '锦鲤' : undefined;
  const context = { cgi, qq, check: (r) => !r.authExpired, note: (...args) => notes.push(args), itemName: cropName, fishName };
  return { calls, cgi, context, notes, replies, session, cropName, fishName };
}

test('转盘首页和领取沿用同一原版表单，闹钟和手机签到按各自字段解析奖励', async () => {
  const { calls, context, notes } = fixture();
  assert.equal(await runFarmMobileRewards(context), true);
  assert.deepEqual(calls.map(({ path }) => path), [wheelHome, wheelDraw, alarm, mobileInfo, mobileClaim]);
  const signed = { ...buildFarmSign(now), uIdx: '0', uinY: qq, market: '1', appid: '353', version: '3.0.0', platform: '14' };
  assert.deepEqual(calls.map(({ form }) => form), [signed, signed,
    { packid: '437', actid: '3006', appid: '200' }, { cb: '0', uin: qq, appid: '353', types: '2' },
    { market: '12', appid: '353', level: '1', version: '2.28', platform: '14', type: '2' }]);
  assert.deepEqual(calls.map(({ url }) => url.hostname), ['nc.qzone.qq.com', 'nc.qzone.qq.com',
    'hydra.qzone.qq.com', 'hydra.qzone.qq.com', 'hydra.qzone.qq.com']);
  assert.ok(calls.every(({ url, method }) => url.searchParams.get('g_tk') === '1234' && method === 'POST'));
  assert.equal(new URL(calls[4].headers.Referer).pathname, '/cgi-bin/index/appbase_run_unity.cgi');
  assert.deepEqual(notes, [
    ['领取手机农场大转轮奖励', '白璧无瑕×3、金币+80、锦鲤×2'],
    ['领取农场每日QQ闹钟应用奖励', '白璧无瑕×1、金币+90'],
    ['手机农场签到成功', '白璧无瑕×1、金币+60'],
  ]);
});

test('未领成功的转盘只发一次，领取资格严格等于 1，闹钟拒绝后继续读取手机签到', async () => {
  const { calls, context, notes, replies } = fixture();
  replies[wheelDraw] = new Error('响应丢失');
  replies[alarm] = { ecode: '00' };
  replies[mobileInfo] = { login: { count: 2 } };
  assert.equal(await runFarmMobileRewards(context), true);
  assert.deepEqual(calls.map(({ path }) => path), [wheelHome, wheelDraw, alarm, mobileInfo]);
  assert.deepEqual(notes, []);
});

test('等级评估从首页回包读六个字段，首页未确认时不提交领奖', async () => {
  const { calls, context, notes, replies } = fixture();
  replies[assessmentHome] = { code: 0, score: 500, can_draw: 1 };
  assert.equal(await runFarmAssessment(context), true);
  assert.deepEqual(calls.map(({ path }) => path), [assessmentHome]);
  assert.deepEqual(notes, []);
  replies[assessmentHome].code = 1;
  Object.assign(replies[assessmentHome], { land: 1, crop: 2, fish: 3, item: 4, dog: 5 });
  assert.equal(await runFarmAssessment(context), true);
  assert.deepEqual(calls.map(({ path }) => path), [assessmentHome, assessmentHome, assessmentDraw]);
  assert.deepEqual(notes, [
    ['等级评估信息', '[土地 1]+[作物 2]+[鱼 3]+[装饰 4%]+[狗 5%]=[总分 500]'],
    ['自动领取等级评估奖励'],
  ]);
  assert.deepEqual(calls[2].form, { ...buildFarmSign(now), appid: '353', uIdx: '0', uinY: qq });
});

test('农场图鉴活动包独立提交一次，首个奖品缺少数量时不使用后续奖品补账', async () => {
  const { calls, context, notes, replies } = fixture();
  replies[307] = new Error('领取结果未确认');
  replies[308] = { ecode: 0, item: [{}, { num: 1000 }] };
  replies[309] = { ecode: '0', item: [{ num: '100' }, { num: 1000 }] };
  assert.equal(await claimFarmAtlasActivityPack(context, 307), undefined);
  assert.equal(await claimFarmAtlasActivityPack(context, 308), undefined);
  assert.deepEqual(await claimFarmAtlasActivityPack(context, 309), { field: 'exp', amount: 100 });
  assert.deepEqual(calls.map(({ path, form }) => [path, form]), ['307', '308', '309'].map(packid =>
    [alarm, { packid, appid: '353', actid: '1006' }]));
  assert.ok(calls.every(({ url, method }) => url.origin === 'https://hydra.qzone.qq.com'
    && url.pathname === '/cgi-bin/activity/exchange_gift' && url.search === '?g_tk=1234' && method === 'POST'));
  assert.deepEqual(notes, [['领取图鉴奖励', '经验+100']]);
});

test('暂停登录和账号分时检查继续处理活动，关闭农场签到和福袋后不发对应旧请求', async (t) => {
  const { calls, cgi, notes, replies, session, cropName, fishName } = fixture();
  const worker = new AccountWorker(1, session, cgi, { crop: (id) => ({ name: cropName(id) }), fish: (id) => ({ name: fishName(id) }) },
    { push: (_, __, text) => notes.push(text) }, { ...FARM_DEFAULTS, closeLoginSign: true, noFullBag: true }, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, loginFarm: true, enablePacing: false, autoWorkAfterLogin: false });
  t.after(() => worker.clearRanchSession());
  assert.equal(worker.canWork('farm'), false);
  const expected = [wheelHome, wheelDraw, alarm, mobileInfo, mobileClaim, '307', '308', '309', assessmentHome, assessmentDraw];
  worker.rememberOwnFarmHome({ user: { uId: uid, exp: 199, money: 350 }, farmlandStatus: [] });
  replies.query = { ecode: 0, drawday: 0 };
  replies.exchange = { ecode: 0, pkg: [{ name: '晶石', num: 10 }] };
  replies[307] = { ecode: '0', item: [{ num: '1000' }, { num: 9000 }] };
  replies[308] = { ecode: 0, item: [{ num: 25 }] };
  replies[309] = { ecode: -1, item: [{ num: 9000 }] };
  await Promise.all([worker.initializeDesktopFarmLogin(), worker.initializeDesktopFarmLogin()]);
  assert.deepEqual(calls.filter(({ path }) => activityPaths.has(path))
    .map(({ path, form }) => form.actid === '1006' ? form.packid : path), expected);
  assert.deepEqual(worker.snapshot().farm.wallet, { exp: 224, money: 1350, coupon: 0 });
  assert.equal(worker.ranchCubRecovery().balance().coins, 1350n);
  assert.equal(worker.snapshot().farm.level, 1);
  assert.deepEqual(notes.filter(text => typeof text === 'string' && text.startsWith('领取图鉴奖励')),
    ['领取图鉴奖励 · 金币+1000', '领取图鉴奖励 · 经验+25']);
  assert.deepEqual(calls.map(({ url }) => url.searchParams.get('act')).filter(act => /^230200[12]$/.test(act)),
    ['2302001', '2302002']);
  assert.equal(calls.some(({ path }) => /month_signin|login_home|openbag/.test(path)), false);
  calls.length = 0;
  replies.query.drawday = 1;
  replies[307] = new Error('图鉴奖励响应丢失');
  replies[308] = { ecode: -10004 };
  assert.equal(await worker.runDesktopFarmDaily(), false);
  assert.deepEqual(calls.filter(({ path }) => activityPaths.has(path))
    .map(({ path, form }) => form.actid === '1006' ? form.packid : path),
  [wheelHome, wheelDraw, alarm, mobileInfo, mobileClaim, '307', '308']);
  assert.equal(session.loggedIn, false);
});

test('活动包回执晚于新首页时，牧场采购沿用新余额', async t => {
  const { cgi, replies, session } = fixture();
  const worker = new AccountWorker(1, session, cgi, {}, { push() {} },
    { ...FARM_DEFAULTS, closeLoginSign: true, noFullBag: true }, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, enablePacing: false, autoWorkAfterLogin: false });
  t.after(() => worker.clearRanchSession());
  const home = money => ({ user: { uId: uid, exp: 199, money }, farmlandStatus: [] });
  worker.rememberOwnFarmHome(home(350));
  replies[307] = { ecode: 0, item: [{ num: 1000 }] };
  const fetch = session.fetch.bind(session);
  let updated = false;
  session.fetch = async (address, init) => {
    const result = await fetch(address, init);
    if (!updated && new URLSearchParams(init.body).get('packid') === '307') {
      worker.rememberOwnFarmHome(home(1450));
      updated = true;
    }
    return result;
  };
  await worker.runDesktopFarmDaily(false);
  assert.equal(updated, true);
  assert.equal(worker.ranchCubRecovery().balance().coins, 1450n);
  worker.rememberOwnFarmHome(home('9007199254740993'));
  await worker.runDesktopFarmDaily(false);
  assert.equal(worker.ranchCubRecovery().balance().coins, 9007199254741993n);
  worker.rememberOwnFarmHome(home('9223372036854775807'));
  await worker.runDesktopFarmDaily(false);
  assert.equal(worker.ranchCubRecovery().balance().coins, -9223372036854774809n);
});

test('牧场在牧场授权域请求手机签到和闹钟，分别记录 val 与 num 并使用幼崽名称', async () => {
  const { calls, context, notes, replies } = fixture();
  replies[mobileClaim] = { ecode: '00', gifts: [{ type: 101, id: 20 }, { type: 106, val: 8 }] };
  replies[alarm] = { ecode: 0, item: [{ type: 101, id: 20 }, { type: 106, num: 9 }] };
  const ranch = { ...context, itemName: (id) => id === 20 ? '小白兔' : undefined };
  assert.equal(await withAutomaticWork((domain) => domain === 'ranch', () => runRanchMobileRewards(ranch)), true);
  assert.deepEqual(calls.map(({ path, form }) => [path, form]), [
    [mobileInfo, { cb: '0', uin: qq, appid: '358', types: '2' }],
    [mobileClaim, { market: '12', appid: '358', level: '47', version: '1.2', platform: '14', type: '2' }],
    [alarm, { packid: '448', actid: '3006', appid: '200' }],
  ]);
  assert.deepEqual(notes, [['手机牧场签到成功', '小白兔×1、金币+8'], ['领取牧场每日QQ闹钟应用奖励', '小白兔×1、金币+9']]);
});

test('牧场两个写入均以 count=1 为前提，普通拒绝仍走闹钟，授权失效停止', async () => {
  const { calls, context, replies } = fixture();
  replies[mobileInfo] = { login: { count: 0 } };
  assert.equal(await runRanchMobileRewards(context), true);
  assert.deepEqual(calls.splice(0).map(({ path }) => path), [mobileInfo]);
  replies[mobileInfo].login.count = 1;
  replies[mobileClaim] = { ecode: -1 };
  assert.equal(await runRanchMobileRewards(context), true);
  assert.deepEqual(calls.splice(0).map(({ path }) => path), [mobileInfo, mobileClaim, alarm]);
  replies[mobileClaim] = { ecode: -10004 };
  assert.equal(await runRanchMobileRewards(context), false);
  assert.deepEqual(calls.map(({ path }) => path), [mobileInfo, mobileClaim]);
});

test('牧场资格一次发送，完整 count 取值且不使用首页的 ecode 否定资格', async () => {
  const { calls, context, notes, replies } = fixture();
  replies[mobileInfo] = { login: { count: 0 }, ecode: -10000 };
  assert.equal(await runRanchMobileRewards(context), true);
  assert.deepEqual(calls.splice(0).map(({ path }) => path), [mobileInfo]);

  replies[mobileInfo] = { login: { count: '4294967297' } };
  assert.equal(await runRanchMobileRewards(context), true);
  assert.deepEqual(calls.splice(0).map(({ path }) => path), [mobileInfo]);

  replies[mobileInfo] = 'callback({"ecode":-7,"login":{"count":"+$1"}});';
  replies[mobileClaim] = '{"ecode":0.5,"gifts":[{"type":"$65","id":9007199254741012,"num":4},{"type":106,"val":9007199254740993},{"type":4294967402,"val":99}]}';
  replies[alarm] = { ecode: '$0', item: [{ type: 101, id: 20, num: 4 }, { type: 106, num: '0009' }] };
  const ranch = { ...context, itemName: id => id === 20 ? '小白兔' : undefined };
  assert.equal(await runRanchMobileRewards(ranch), true);
  assert.deepEqual(calls.map(({ path }) => path), [mobileInfo, mobileClaim, alarm]);
  assert.deepEqual(notes, [['手机牧场签到成功', '小白兔×1、金币+9007199254740993'], ['领取牧场每日QQ闹钟应用奖励', '小白兔×1、金币+0009']]);
});

test('牧场签到缺少可用奖品数据时结束手机版奖励，未解析或目录缺项均不派发闹钟', async () => {
  const { calls, context, notes, replies } = fixture();
  for (const signin of ['{', { ecode: 0 }, { ecode: 0, gifts: [{ type: 106, val: 9 }, { type: 101, id: 91 }] }]) {
    replies[mobileClaim] = signin;
    assert.equal(await runRanchMobileRewards(context), true);
    assert.deepEqual(calls.splice(0).map(({ path }) => path), [mobileInfo, mobileClaim]);
    assert.deepEqual(notes, []);
  }

  replies[mobileClaim] = { ecode: 0, gifts: [] };
  replies[alarm] = { ecode: 0, item: [{ type: 106, num: 6 }, { type: 101, id: 91 }] };
  assert.equal(await runRanchMobileRewards(context), true);
  assert.deepEqual(calls.map(({ path }) => path), [mobileInfo, mobileClaim, alarm]);
  assert.deepEqual(notes, [['手机牧场签到成功', undefined]]);
});
