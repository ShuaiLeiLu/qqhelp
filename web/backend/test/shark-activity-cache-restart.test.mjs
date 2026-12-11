import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { openDb, upsertAccount } from '../src/db.ts';
import { attachActivityCache } from '../src/shark/activityCache.ts';
import { RING_PLUGIN } from '../src/shark/ringRoster.ts';
import { TOMATO_PLUGIN } from '../src/shark/tomatoRoster.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

test('双包工作器按首写截止保存，重开数据库后读取有效奖励与面板缓存', async t => {
  const dir = mkdtempSync(join(tmpdir(), 'shark-activity-save-'));
  let db = openDb(dir);
  t.after(() => { db.close(); rmSync(dir, { recursive: true, force: true }); });
  const account = upsertAccount('9000311', '离线活动回放');
  const other = upsertAccount('9000312', '另一账号');
  const start = Date.parse('2030-01-03T14:00:00+08:00') / 1000;
  let now = start;
  let heartbeat;
  t.mock.method(globalThis, 'setInterval', (callback, ms) => {
    assert.equal(ms, 1000);
    heartbeat = callback;
    return { unref() {} };
  });
  t.mock.method(globalThis, 'setTimeout', callback => queueMicrotask(callback));
  const redpacket = 'ActivityNewRedpacketEntranceController';
  const convert = 'ActivityPartConversionEntranceController';
  const window = { start, end: start + 2*86400 };
  const catalog = { magicPoolRewards: { activityWindows: { [redpacket]: window, [convert]: window },
    activityData: { ranch: [], farm: [{ entranceController: redpacket }, { entranceController: convert,
      left_item: [{ tips: '转换工具' }], right_item: [{ tips: '兑换奖励' }] }] } } };
  const calls = [];
  const awards = new Set();
  function workerFor(owner = account, uid = '1001') {
    const session = { qq: owner.qq, uId: uid, loggedIn: true, authMode: () => 'oauth', farmNow: () => now*1000, now: () => now*1000 };
    const cgi = { setPacing() {}, callShark(domain, path, data) {
      calls.push(data.act);
      const key = [owner.id, uid, Math.floor((now+28800)/86400)].join(':');
      if (data.act === '2228003') {
        if (awards.has(key)) return { data: { ecode: -11, direction: '已领取' } };
        awards.add(key);
      }
      return { data: { ecode: 0, score: 0 } };
    } };
    attachActivityCache(cgi, owner.id);
    const worker = new AccountWorker(owner.id, session, cgi, catalog, { push() {} },
      { ...FARM_DEFAULTS }, { ...RANCH_DEFAULTS }, { ...GLOBAL_DEFAULTS, loginFarm: false });
    worker.lastRawFarm = { user: { last_t: window.end } };
    return worker;
  }
  async function run(worker, plugin) {
    const from = calls.length;
    await runSharkActivity(worker.nativeCtx(true), 'Farm30XinCunHongBao', { farm_xincunhongbao: true }, plugin);
    return calls.slice(from);
  }
  const query = ['2228001'], both = [...query, '2228003'];
  const first = workerFor();
  first.startDesktopFarmCalendar();
  assert.deepEqual(await run(first, TOMATO_PLUGIN), both);
  now += 4;
  await runSharkActivity(first.nativeCtx(true), 'FarmPartConversion', { app_farm_partConversion: true }, TOMATO_PLUGIN);
  assert.deepEqual(await run(first, RING_PLUGIN), both);
  assert.equal(awards.size, 1);
  now = start + 10;
  heartbeat();
  assert.deepEqual(await run(workerFor(), TOMATO_PLUGIN), both);
  now++;
  heartbeat();
  let fresh = workerFor();
  assert.deepEqual(await run(fresh, TOMATO_PLUGIN), query);
  assert.deepEqual(fresh.getCachedTomatoConverterNames(), [{ tools: ['转换工具'], prizes: ['兑换奖励'] }]);
  assert.deepEqual(await run(fresh, RING_PLUGIN), both);
  now = start + 15;
  heartbeat();
  db.close();
  db = openDb(dir);
  fresh = workerFor();
  assert.deepEqual(await run(fresh, TOMATO_PLUGIN), query);
  assert.deepEqual(await run(fresh, RING_PLUGIN), query);
  assert.deepEqual(await run(workerFor(account, '1002'), TOMATO_PLUGIN), both);
  assert.deepEqual(await run(workerFor(other), TOMATO_PLUGIN), both);
  now = Date.parse('2030-01-04T00:00:00+08:00') / 1000;
  assert.deepEqual(await run(fresh, TOMATO_PLUGIN), both);
  assert.deepEqual(await run(fresh, RING_PLUGIN), both);
  assert.equal(awards.size, 4);
});

test('周口令重建后分包读取每日标记，周二按首次兑换回包选择到期时刻', async t => {
  const { SharkWeeklyCommand } = await import('../src/shark/weeklyCommand.ts');
  const { flushActivityCache } = await import('../src/shark/activityCache.ts');
  const dir = mkdtempSync(join(tmpdir(), 'shark-weekly-save-'));
  const db = openDb(dir);
  t.after(() => { db.close(); rmSync(dir, { recursive: true, force: true }); });
  t.mock.method(globalThis, 'setTimeout', callback => queueMicrotask(callback));
  const account = upsertAccount('9000311', '周口令');
  const monday = Date.parse('2030-01-07T23:59:30+08:00') / 1000;
  const tuesday = monday + 30;
  let now = monday;
  const calls = [];
  function instance(ecode = 0) {
    const cgi = { callShark(_domain, path) {
      calls.push(path);
      return { data: { ecode, direction: ecode ? '已经领取' : '' } };
    } };
    attachActivityCache(cgi, account.id);
    return { qq: account.qq, uId: '1001', cgi, farmNowSeconds: () => now };
  }
  const command = new SharkWeeklyCommand(async url => {
    if (url.endsWith('/news')) {
      calls.push('公告');
      return { status: 200, data: '本周口令：春禾</p>' };
    }
    calls.push('列表');
    return { status: 200, data: '<a href="/webplat/info/news_version3/news">' };
  });
  const read = ['列表', '公告'], exchange = [...read, 'cgi_multipkg'];
  async function round(ctx, plugin, expected) {
    calls.length = 0;
    await command.run(ctx, plugin);
    assert.deepEqual(calls, expected);
  }
  const first = instance();
  await round(first, TOMATO_PLUGIN, exchange);
  now += 11;
  flushActivityCache(first.cgi, now);
  const second = instance(-11);
  await round(second, TOMATO_PLUGIN, []);
  await round(second, RING_PLUGIN, exchange);
  now += 11;
  flushActivityCache(second.cgi, now);
  now = tuesday;
  const next = instance();
  await round(next, TOMATO_PLUGIN, exchange);
  await round(next, RING_PLUGIN, read);
  now += 13 * 3600 - 1;
  await round(instance(), RING_PLUGIN, read);
  now++;
  await round(instance(), RING_PLUGIN, exchange);
  // The copy which inspected the announcement at midnight marked Tuesday as checked.
  await round(next, RING_PLUGIN, []);
});

test('敲罐与返利签到的已领回执在写库失败后可重试保存，开场判断顺序与原包一致', async t => {
  const { flushActivityCache } = await import('../src/shark/activityCache.ts');
  const dir = mkdtempSync(join(tmpdir(), 'shark-reward-save-'));
  const db = openDb(dir);
  t.after(() => { db.close(); rmSync(dir, { recursive: true, force: true }); });
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const account = upsertAccount('9000311', '牧场活动');
  let now = Date.parse('2030-01-03T23:59:45+08:00') / 1000;
  const window = { start: now, end: now + 12 };
  const calls = [];
  function instance() {
    const cgi = { callShark(domain, path, data) {
      calls.push(data.act);
      const reply = { '2219001': { ecode: 0, vt2562: 1 }, '2219002': { ecode: -102 }, qeflg_signin: { ecode: -112 } };
      assert.ok(reply[data.act]);
      return { data: reply[data.act] };
    } };
    attachActivityCache(cgi, account.id);
    return { qq: account.qq, uId: '1001', cgi, farmNowSeconds: () => now,
      magicPoolRewards: { activityWindows: { mc_act_qiaoguanzientrance: window, mc_act_quanefanli: window } } };
  }
  async function round(ctx, plugin, statuses, expected) {
    calls.length = 0;
    const jar = await runSharkActivity(ctx, 'PastureQiaoGuanZi', { pasture_qiaoguanzi: true }, plugin);
    const signin = await runSharkActivity(ctx, 'PastureQuanEFanLi', { pasture_quanefanli: true }, plugin);
    assert.deepEqual([jar.status, signin.status], statuses);
    assert.deepEqual([jar.actions, signin.actions], [0, 0]);
    assert.deepEqual(calls, expected);
  }
  const first = instance(), sent = ['2219001', '2219002', 'qeflg_signin'];
  await round(first, TOMATO_PLUGIN, ['error','online'], sent);
  now += 11;
  db.exec("CREATE TEMP TRIGGER reject_cache BEFORE INSERT ON settings BEGIN SELECT RAISE(FAIL, 'test cache save failure'); END");
  assert.throws(() => flushActivityCache(first.cgi, now), /test cache save failure/);
  db.exec('DROP TRIGGER reject_cache');
  await round(instance(), TOMATO_PLUGIN, ['error','online'], sent);
  flushActivityCache(first.cgi, now);
  await round(instance(), TOMATO_PLUGIN, ['online','online'], []);
  await round(instance(), RING_PLUGIN, ['error','online'], sent);
  now += 2;
  await round(instance(), TOMATO_PLUGIN, ['online','inactive'], []);
  now += 2;
  window.end = now + 86400;
  await round(instance(), TOMATO_PLUGIN, ['error','online'], sent);
});

test('VIP 积分礼先校验资格与活动窗口，再读取已有标记，未标记时每轮仍查', async t => {
  const { activityCache } = await import('../src/shark/activityCache.ts');
  const { readFunctions } = await import('../scripts/shark-bytecode-functions.mjs');
  const { readFileSync } = await import('node:fs');
  const { runInNewContext } = await import('node:vm');
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const clock = () => 120;
  for (const [plugin, dir] of [[TOMATO_PLUGIN, 'src/activities'], [RING_PLUGIN, 'src']]) {
    const path = new URL('../../../_shark/' + plugin + '/' + dir + '/Farm30VipGift.jsc', import.meta.url);
    const body = readFunctions(readFileSync(path)).rows.find(r => r.name === 'activityLogic').source;
    for (const [vip, end, expiry] of [[120, 130, 150], [130, 119, 150], [130, 130, 150], [130, 130, 120], [130, 130, 0]]) {
      const expected = [], actual = [];
      const ctx = { qq: '100', uId: '200', farmNowSeconds: clock, farmVipExpiresAt: () => vip,
        magicPoolRewards: { farmVipGift: { start: 100, end } }, cgi: { callShark(_domain, path, data) {
          actual.push([path, { ...data }]); return { data: { ecode: 0, isvip: 0 } };
        } } };
      if (expiry) activityCache(ctx.cgi, ctx.qq, ctx.uId, plugin, clock).set('farm_vip_gift_today', 1, 'now', expiry-clock());
      const rule = { farm_vipgift: true };
      for (let round = 0; round < 2; round++) {
        const status = await runInNewContext('(' + body + ')()', {
          player: { rule, farm_vip_expired: vip }, timestamp: clock, activityName: '', activityType: 'farm', activityId: '',
          cache: { get: () => expiry > clock() }, utils: { isActivityInPogress: () => clock() <= end },
          ErrCode: { NOT_POGRESS: 'inactive', SUCCESSED: 'online' },
          delayRequest: ({ url, data }) => { expected.push([url.slice(5), { ...data }]); return { ecode: 0, isvip: 0 }; },
        });
        const result = await runSharkActivity(ctx, 'Farm30VipGift', rule, plugin);
        assert.equal(result.status, status);
        assert.deepEqual(actual, expected);
      }
    }
  }
});

const markers = [
  ['AppFarm30FanLiGou', 'app_farm_fanligou_today', 1, ['index', 'signin'], []],
  ['AppFarm30XinNianKuangGong', 'app_farm_xinniankuanggong_today_get', 1, ['index', 'exchange', 'exchange', 'exchange'], ['index']],
  ['Farm30BuChangGift2', 'farm_buchang_gift2_today', 1, ['2214001'], []],
  ['Farm30Passport', 'farm_passport_today', 1, ['2197001'], []],
  ['Farm30ShouWeiJinJie', 'shou_wei_get_reward_today', 1, ['2101001', '2101010'], ['2101001']],
  ['PastureJiuGongGe', 'pasture_jiugongge_signin_today', '1', ['cgi_pasture_login_click'], []],
  ['Farm7QianDao', 'farm_sevenqiandao_1', true, ['2318001', '2318002'], ['2318001']],
  ['PastureVipDayGift', 'pasture_vipGiftMCActivity_today', true, ['index', 'daygift', 'get'], ['index', 'daygift']],
  ['Farm30YellowGift', 'farm_yellow_gift', 1, ['cgi_farm_getpackage'], []],
  ['PastureYellowGift', 'pasture_yellow_gift', '1', ['run', 'cgi_accept_gift'], ['run']],
];
for (const [id, key, value, firstCalls, cachedCalls] of markers) {
  test(id + ' 双包日标记的保存、重建和零点到期', async t => {
    const { activityCache, flushActivityCache } = await import('../src/shark/activityCache.ts');
    const dir = mkdtempSync(join(tmpdir(), 'shark-marker-'));
    const db = openDb(dir);
    t.after(() => { db.close(); rmSync(dir, { recursive: true, force: true }); });
    t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
    const account = upsertAccount('9000311', '每日标记');
    const midnight = Date.parse('2030-01-04T00:00:00+08:00') / 1000;
    const window = { start: midnight-3600, end: midnight+3600 };
    const rule = { farm_passport_normal: true, app_farm_xinniankuanggong_time_get: true };
    const calls = [];
    let now = midnight-30;
    function instance(uid = '1') {
      const cgi = { callShark(_channel, path, data = {}) {
        calls.push(String(data.act ?? path));
        return { data: { ecode: 0, l_limit: 7, l_draw_normal: 1023, l_old_jy: 600, l_new_jy: 0,
          l_light: '1'.repeat(28), l_light_num: 3, l_exchange: 0, sign_num: 2, day: 1,
          daygift_num: 0, vip_s: 1, user: { yellowlevel: 2, yellowstatus: 2 }, pkg: [] } };
      } };
      attachActivityCache(cgi, account.id);
      return { qq: account.qq, uId: uid, cgi, farmNowSeconds: () => now,
        magicPoolRewards: { gold: window, sevenDaySignin: window, compensationGifts: { Farm30BuChangGift2: { ...window, ids: [1,2,3] } },
          mobileGiftWindows: { activityqeflg: window, activitybabytigger: window } } };
    }
    async function round(ctx, plugin, expected) {
      calls.length = 0;
      const result = await runSharkActivity(ctx, id, rule, plugin);
      assert.notEqual(result.status, 'error');
      assert.deepEqual(calls, expected);
      assert.equal(activityCache(ctx.cgi, ctx.qq, ctx.uId, plugin, () => now).get(key), value);
    }
    const first = instance();
    await round(first, TOMATO_PLUGIN, firstCalls);
    now += 11;
    flushActivityCache(first.cgi, now);
    const second = instance();
    await round(second, TOMATO_PLUGIN, cachedCalls);
    await round(second, RING_PLUGIN, firstCalls);
    now += 11;
    flushActivityCache(second.cgi, now);
    const restored = instance();
    await round(restored, RING_PLUGIN, cachedCalls);
    await round(instance('2'), TOMATO_PLUGIN, firstCalls);
    now = midnight;
    await round(restored, TOMATO_PLUGIN, firstCalls);
    await round(restored, RING_PLUGIN, firstCalls);
  });
}
