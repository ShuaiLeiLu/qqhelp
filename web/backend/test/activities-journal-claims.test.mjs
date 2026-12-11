import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS } from '../src/config.ts';
import {
  ACTIVITY_JOURNAL_PREFIX,
  activityJournalSection,
  computeActivityExpiry,
  createActivityClaims,
  createMemoryActivityJournal,
  createPersistentActivityJournal,
  normalizeActivityOptions,
  PERSISTED_ACTIVITY_MARKERS,
  readActivities,
  resetActivityCenterState,
  runActivities,
} from '../src/workers/modules/activitiesCenter.ts';

function makeStore() {
  const map = new Map();
  return {
    map,
    load(accountId, section) {
      return map.get(`${accountId}:${section}`);
    },
    save(accountId, section, payload) {
      map.set(`${accountId}:${section}`, structuredClone(payload));
    },
  };
}

test('TTL 到期语义：次日 00:00、周口令 next_tuesday (+0 / +13h)、next_thursday (+8h)、forever 与非法数值忽略', () => {
  const monLate = Date.parse('2030-01-07T23:59:30+08:00') / 1000; // 周一 23:59:30
  const tueStart = Date.parse('2030-01-08T00:00:00+08:00') / 1000;
  const thuStart = Date.parse('2030-01-10T00:00:00+08:00') / 1000;

  assert.equal(computeActivityExpiry(monLate, 'tomorrow'), tueStart);
  assert.equal(computeActivityExpiry(monLate, 'next_tuesday', 0), tueStart);
  assert.equal(computeActivityExpiry(monLate, 'next_tuesday', 13 * 3600), tueStart + 13 * 3600);
  assert.equal(computeActivityExpiry(monLate, 'next_thursday', 8 * 3600), thuStart + 8 * 3600);
  assert.equal(computeActivityExpiry(monLate, 'now', 18000), monLate + 18000);
  assert.ok((computeActivityExpiry(monLate, 'forever') ?? 0) > monLate + 9 * 365 * 86400);
  assert.equal(computeActivityExpiry(monLate, 1234567890), undefined, '数值到期必须忽略');
});

test('16 项持久化日标记：activityJournal: 前缀、跨重启恢复、UID/账号隔离与北京时间零点到期', async (t) => {
  t.mock.method(globalThis, 'setTimeout', (cb) => {
    queueMicrotask(cb);
    return { unref() {} };
  });

  const store = makeStore();
  const midnight = Date.parse('2030-01-04T00:00:00+08:00') / 1000;
  let now = midnight - 30;
  const win = { start: midnight - 3600, end: midnight + 86400 };

  const markerCases = [
    ['AppFarm30FanLiGou', 'app_farm_fanligou_today', ['index', 'signin'], []],
    ['AppFarm30XinNianKuangGong', 'app_farm_xinniankuanggong_today_get', ['index', 'exchange', 'exchange', 'exchange'], ['index']],
    ['Farm30BuChangGift2', 'farm_buchang_gift2_today', ['2214001'], []],
    ['Farm30Passport', 'farm_passport_today', ['2197001'], []],
    ['Farm30ShouWeiJinJie', 'shou_wei_get_reward_today', ['2101001', '2101010'], ['2101001']],
    ['PastureJiuGongGe', 'pasture_jiugongge_signin_today', ['cgi_pasture_login_click'], []],
    ['Farm7QianDao', 'farm_sevenqiandao_1', ['2318001', '2318002'], ['2318001']],
    ['PastureVipDayGift', 'pasture_vipGiftMCActivity_today', ['index', 'daygift', 'get'], ['index', 'daygift']],
    ['Farm30YellowGift', 'farm_yellow_gift', ['cgi_farm_getpackage'], []],
    ['PastureYellowGift', 'pasture_yellow_gift', ['run', 'cgi_accept_gift'], ['run']],
    ['Farm30MonthSignin', 'farm_month_signin_today', ['cgi_farm_month_signin_home', 'cgi_farm_month_signin_day'], []],
    ['PastureMonthSignin', 'pasture_month_signin_today', ['2064001', '2064002'], []],
    ['PastureQiaoGuanZi', 'pasture_qiaoguanzi_today', ['2219001', '2219002'], []],
    ['PastureQuanEFanLi', 'pasture_quanefanli_today', ['qeflg_signin'], []],
  ];

  function buildCtx(accountId, qq, uid, calls) {
    resetActivityCenterState(accountId, qq, uid);
    const journal = createPersistentActivityJournal(accountId, qq, uid, () => now, store);
    const base = {
      accountId,
      qq,
      uid,
      cgi: {
        callShark: async (_ch, path, data = {}) => {
          calls.push(String(data.act ?? path));
          if (String(data.act) === '2219002') return { data: { ecode: -102 } };
          if (String(data.act) === 'qeflg_signin') return { data: { ecode: -112 } };
          if (path === 'cgi_farm_month_signin_day') return { data: { ecode: -102 } };
          return {
            data: {
              ecode: 0,
              l_limit: 7,
              l_draw_normal: 1023,
              l_old_jy: 600,
              l_new_jy: 0,
              l_light: '1'.repeat(28),
              l_light_num: 3,
              l_exchange: 0,
              sign_num: 2,
              day: 1,
              daygift_num: 0,
              vip_s: 1,
              vt2562: 1,
              today_signin: 0,
              month_days: 1,
              signin_can_draw_id: 99,
              user: { yellowlevel: 2, yellowstatus: 2 },
              pkg: [],
            },
          };
        },
      },
      gamedata: {
        magicPoolRewards: {
          yanlingTasks: {},
          gold: win,
          sevenDaySignin: win,
          farmVipGift: win,
          compensationGifts: { Farm30BuChangGift2: { ...win, ids: [1, 2, 3] } },
          mobileGiftWindows: { activityqeflg: win, activitybabytigger: win },
          activityWindows: { mc_act_qiaoguanzientrance: win, mc_act_quanefanli: win },
        },
      },
      nowSeconds: () => now,
      active: () => true,
      log: () => {},
      onAuthExpired: () => {},
    };
    const claims = createActivityClaims(base, journal);
    return {
      ...base,
      options: normalizeActivityOptions({
        ...FARM_DEFAULTS,
        actFarmPassportNormal: true,
        actMineXinnianGet: false,
        actMineXinnianTimeGet: true,
      }),
      claims,
      journal,
      farmVipExpiresAt: () => now + 86400,
      interItemDelayMs: 0,
    };
  }

  for (const [id, key, firstCalls, cachedCalls] of markerCases) {
    now = midnight - 30;
    store.map.clear();
    const calls = [];
    const first = buildCtx(1, '90001', 'u1', calls);
    await runActivities(first, { reason: 'manual', domain: 'all', activityId: id });
    assert.deepEqual(calls, firstCalls, `${id} 首轮调用`);

    // 确认已以 activityJournal: 前缀持久化
    const section = activityJournalSection('90001', 'u1');
    assert.ok(section.startsWith(ACTIVITY_JOURNAL_PREFIX));
    const saved = store.load(1, section);
    assert.ok(saved?.entries.some(([k]) => k === key), `${id} 缺少持久化键 ${key}`);

    // 重建实例（模拟进程重启），同账号同 UID 命中缓存
    calls.length = 0;
    const restored = buildCtx(1, '90001', 'u1', calls);
    await runActivities(restored, { reason: 'manual', domain: 'all', activityId: id });
    assert.deepEqual(calls, cachedCalls, `${id} 重启后命中缓存`);

    // 换 UID 必须隔离
    calls.length = 0;
    const otherUid = buildCtx(1, '90001', 'u2', calls);
    await runActivities(otherUid, { reason: 'manual', domain: 'all', activityId: id });
    assert.deepEqual(calls, firstCalls, `${id} 换 UID 隔离`);

    // 跨越北京时间 00:00 自动到期重新执行
    now = midnight;
    calls.length = 0;
    const nextDay = buildCtx(1, '90001', 'u1', calls);
    await runActivities(nextDay, { reason: 'manual', domain: 'all', activityId: id });
    assert.deepEqual(calls, firstCalls, `${id} 跨日零点到期`);
  }

  // 第 15 项：Farm30VipGift 读取既有 farm_vip_gift_today 标记
  now = midnight - 30;
  store.map.clear();
  const vipCalls = [];
  const vipCtx = buildCtx(2, '90002', 'u1', vipCalls);
  vipCtx.journal.write('farm_vip_gift_today', 'claimed', midnight, { value: 1 });
  await runActivities(vipCtx, { reason: 'manual', domain: 'farm', activityId: 'Farm30VipGift' });
  assert.deepEqual(vipCalls, [], 'Farm30VipGift 命中既有日标记不发查包');

  // 第 16 项：Farm30ZhouKouLing 成功到下周二 00:00，已领到下周二 13:00
  const monday = Date.parse('2030-01-07T23:59:30+08:00') / 1000;
  const tuesday = monday + 30;
  for (const [ecode, expectedNextAt] of [
    [0, tuesday],
    [-11, tuesday + 13 * 3600],
  ]) {
    now = monday;
    store.map.clear();
    const wkCalls = [];
    const runWeek = async (ts) => {
      now = ts;
      wkCalls.length = 0;
      const journal = createPersistentActivityJournal(3, '90003', 'u1', () => now, store);
      const base = {
        accountId: 3,
        qq: '90003',
        uid: 'u1',
        cgi: {
          callShark: async (_c, path) => {
            wkCalls.push(path);
            return { data: { ecode, direction: ecode ? '已经领取' : '' } };
          },
        },
        gamedata: { magicPoolRewards: { yanlingTasks: {} } },
        nowSeconds: () => now,
        active: () => true,
        log: () => {},
        onAuthExpired: () => {},
      };
      const claims = createActivityClaims(base, journal);
      await runActivities(
        {
          ...base,
          options: normalizeActivityOptions({ ...FARM_DEFAULTS }),
          claims,
          journal,
          interItemDelayMs: 0,
          weeklyCommandGet: async (url) =>
            url.endsWith('/news')
              ? { status: 200, data: '本周口令：春禾</p>' }
              : { status: 200, data: '<a href="/webplat/info/news_version3/news">' },
        },
        { reason: 'manual', domain: 'farm', activityId: 'Farm30ZhouKouLing' },
      );
      return [...wkCalls];
    };
    assert.deepEqual(await runWeek(monday), ['cgi_multipkg']);
    const afterMondaySnapshot = new Map(
      Array.from(store.map.entries()).map(([k, v]) => [k, structuredClone(v)]),
    );
    // 到期前 1 秒仍命中 week_command_last_used（不发起兑换请求）
    assert.deepEqual(await runWeek(expectedNextAt - 1), []);
    // 恢复周一落盘快照后直接推进至精确到期时刻（tuesday 00:00 或 tuesday 13:00）-> 立即到期允许兑换
    store.map.clear();
    for (const [k, v] of afterMondaySnapshot) store.map.set(k, v);
    assert.deepEqual(await runWeek(expectedNextAt), ['cgi_multipkg']);
  }

  assert.equal(PERSISTED_ACTIVITY_MARKERS.length, 16);
});

test('INV-1 createActivityClaims：同键并发互斥防双发 + 写超时记 verify 并在下轮回读确认', async () => {
  let now = Date.parse('2030-05-01T10:00:00+08:00') / 1000;
  const journal = createMemoryActivityJournal(() => now);
  const base = {
    accountId: 50,
    uid: 'u50',
    qq: '10050',
    cgi: {},
    gamedata: {},
    nowSeconds: () => now,
    active: () => true,
    log: () => {},
    onAuthExpired: () => {},
  };
  const claims = createActivityClaims(base, journal);

  // 1) 同 (accountId, uid, rewardKey) 并发双发 -> 严格串行，仅执行一次 read + claim
  let reads = 0;
  let writes = 0;
  let releaseFirst;
  const firstGate = new Promise((r) => {
    releaseFirst = r;
  });

  const p1 = claims.execute(
    'reward:weekly_pack',
    async () => {
      reads++;
      return 'available';
    },
    async () => {
      writes++;
      await firstGate;
      return { ok: true, actions: 1, summary: '领取成功' };
    },
  );
  const p2 = claims.execute(
    'reward:weekly_pack',
    async () => {
      reads++;
      return 'available';
    },
    async () => {
      writes++;
      return { ok: true, actions: 1, summary: '不应重复领取' };
    },
  );
  releaseFirst();
  const [r1, r2] = await Promise.all([p1, p2]);
  assert.equal(reads, 1);
  assert.equal(writes, 1);
  assert.equal(r1.actions, 1);
  assert.equal(r2.actions, 0);
  assert.equal(journal.read('reward:weekly_pack')?.state, 'claimed');

  // 2) 写超时/异常记录 verify 并中止同轮重试；下轮回读 unknown 仍不重发；回读 claimed 升级账本
  let claimCalls = 0;
  const failRes = await claims.execute(
    'reward:timeout_case',
    async () => 'available',
    async () => {
      claimCalls++;
      throw new Error('ETIMEDOUT');
    },
  );
  assert.equal(failRes.ok, false);
  assert.equal(journal.read('reward:timeout_case')?.state, 'verify');

  // 回读 unknown -> 保持 verify，中止重试
  const unknownRes = await claims.execute(
    'reward:timeout_case',
    async () => 'unknown',
    async () => {
      claimCalls++;
      return { ok: true, actions: 1, summary: '不应执行' };
    },
  );
  assert.equal(unknownRes.ok, false);
  assert.equal(claimCalls, 1);
  assert.equal(journal.read('reward:timeout_case')?.state, 'verify');

  // 回读 confirmed claimed -> 升级为 claimed，绝不双发
  const reconciled = await claims.execute(
    'reward:timeout_case',
    async () => 'claimed',
    async () => {
      claimCalls++;
      return { ok: true, actions: 1, summary: '不应执行' };
    },
  );
  assert.equal(reconciled.ok, true);
  assert.equal(reconciled.actions, 0);
  assert.equal(claimCalls, 1);
  assert.equal(journal.read('reward:timeout_case')?.state, 'claimed');
});

test('统一调度：6/16/20 点场次防重入 + 失败 5/60 分钟延迟重试共用账本 + 预警自动消警', async (t) => {
  t.mock.method(globalThis, 'setTimeout', (cb) => {
    queueMicrotask(cb);
    return { unref() {} };
  });

  const accountId = 88;
  resetActivityCenterState(accountId, '10088', 'u88');
  let now = Date.parse('2030-05-03T06:05:00+08:00') / 1000;
  let shouldFail = true;
  let backGiftQueries = 0;
  const journal = createMemoryActivityJournal(() => now);
  const win = { start: now - 3600, end: now + 86400 };
  // 禁用其余 111 项，只留 FarmBackGift 验证调度与重试状态机
  const disabledIds = readActivities({
    accountId: 999,
    uid: 'tmp',
    qq: 'tmp',
    cgi: {},
    gamedata: { magicPoolRewards: { yanlingTasks: {} } },
    nowSeconds: () => now,
    active: () => true,
    log: () => {},
    onAuthExpired: () => {},
    options: normalizeActivityOptions({ ...FARM_DEFAULTS }),
    claims: createActivityClaims(
      { accountId: 999, uid: 'tmp', qq: 'tmp', cgi: {}, gamedata: {}, nowSeconds: () => now, active: () => true, log: () => {}, onAuthExpired: () => {} },
      createMemoryActivityJournal(() => now),
    ),
  }).items
    .map((i) => i.id)
    .filter((id) => id !== 'FarmBackGift');

  const base = {
    accountId,
    uid: 'u88',
    qq: '10088',
    cgi: {
      callShark: async (_c, _p, data) => {
        if (String(data.act) === '2292001') {
          backGiftQueries++;
          if (shouldFail) return { data: { ecode: -500, direction: '模拟网络波动' } };
          return { data: { ecode: 0, rewardst: 0 } };
        }
        return { data: { ecode: 0, pkg: [{ name: '回馈礼', num: 1 }] } };
      },
    },
    gamedata: { magicPoolRewards: { yanlingTasks: {}, backGift: win } },
    nowSeconds: () => now,
    active: () => true,
    log: () => {},
    onAuthExpired: () => {},
  };
  const claims = createActivityClaims(base, journal);
  const ctx = {
    ...base,
    options: normalizeActivityOptions({
      ...FARM_DEFAULTS,
      activityAutoEnable: true,
      activityScheduleHours: '6,16',
      activityEveningEnabled: true,
      activityRetryMinutes: 5,
      activityEarlyWarning: true,
      activityDisabledIds: disabledIds,
    }),
    claims,
    journal,
    interItemDelayMs: 0,
  };

  // 06:05 场次执行失败 -> 触发预警并排定 5 分钟后重试
  const slot6 = await runActivities(ctx, { reason: 'scheduled', domain: 'all' });
  assert.equal(backGiftQueries, 1);
  assert.equal(slot6.nextWakeAt, now + 300);
  const snapAfterFail = readActivities(ctx);
  assert.ok(snapAfterFail.warning && snapAfterFail.warning.includes('1 项活动'));
  assert.equal(snapAfterFail.retryAt, now + 300);

  // 未到重试时刻不重复执行
  now += 299;
  await runActivities(ctx, { reason: 'scheduled', domain: 'all' });
  assert.equal(backGiftQueries, 1);

  // 到达 5 分钟重试时刻，恢复成功 -> 预警清除
  now += 1;
  shouldFail = false;
  const retried = await runActivities(ctx, { reason: 'scheduled', domain: 'all' });
  assert.equal(backGiftQueries, 2);
  assert.equal(retried.actions, 1);
  assert.equal(readActivities(ctx).warning, null);
  assert.equal(readActivities(ctx).retryAt, null);

  // 20:05 触发晚间 20 点场次，且同场再次调用不重复入场
  now = Date.parse('2030-05-03T16:05:00+08:00') / 1000;
  await runActivities(ctx, { reason: 'scheduled', domain: 'all' });
  assert.equal(backGiftQueries, 3);
  now = Date.parse('2030-05-03T20:05:00+08:00') / 1000;
  await runActivities(ctx, { reason: 'scheduled', domain: 'all' });
  assert.equal(backGiftQueries, 4);
  await runActivities(ctx, { reason: 'scheduled', domain: 'all' });
  assert.equal(backGiftQueries, 4, '20 点场次不得重复入场');
});
