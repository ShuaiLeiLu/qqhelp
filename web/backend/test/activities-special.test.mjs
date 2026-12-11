import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS } from '../src/config.ts';
import {
  createActivityClaims,
  createMemoryActivityJournal,
  normalizeActivityOptions,
  readActivities,
  resetActivityCenterState,
  runActivities,
} from '../src/workers/modules/activitiesCenter.ts';
import { withPastureTreasury } from '../src/workers/nativeLocks.ts';

function makeEnv(t, {
  accountId = 1,
  qq = '10001',
  uid = 'u1',
  now,
  options = {},
  magicPoolRewards = { yanlingTasks: {} },
  callShark,
  weeklyCommandGet,
  farmVipExpiresAt = () => now + 86400,
  farmLevel = () => 100,
}) {
  resetActivityCenterState(accountId, qq, uid);
  t.mock.method(globalThis, 'setTimeout', (cb) => {
    queueMicrotask(cb);
    return { unref() {} };
  });
  let currentNow = now;
  const logs = [];
  const journal = createMemoryActivityJournal(() => currentNow);
  const cgi = {
    callShark: async (channel, path, data = {}, attempts = 1) => {
      return callShark(channel, path, data, attempts);
    },
  };
  const base = {
    accountId,
    uid,
    qq,
    cgi,
    gamedata: { magicPoolRewards },
    nowSeconds: () => currentNow,
    active: () => true,
    log: (scope, message) => logs.push([scope, message]),
    onAuthExpired: (msg) => logs.push(['authExpired', msg]),
  };
  const claims = createActivityClaims(base, journal);
  const ctx = {
    ...base,
    options: normalizeActivityOptions({ ...FARM_DEFAULTS, ...options }),
    claims,
    journal,
    farmVipExpiresAt,
    farmLevel,
    weeklyCommandGet,
    interItemDelayMs: 0,
  };
  return {
    ctx,
    cgi,
    journal,
    logs,
    setNow(ts) {
      currentNow = ts;
    },
  };
}

test('FarmMuGuang：两遍校验、异常 taskList 报错、功德/图鉴按 pkg 确认、末日 20 点分支与零元购安全保护', async (t) => {
  const end = Date.parse('2030-05-03T23:59:59+08:00') / 1000;
  const win = { start: end - 86400, end };

  // 1) 末日 21:00：两遍任务(第一项拒绝对后续不中断) + 功德无 pkg 不计数 + 图鉴有 pkg 无 ecode 成功 + 2406002 延后游戏内确认
  const calls = [];
  let passSeen = 0;
  const env = makeEnv(t, {
    accountId: 101,
    now: Date.parse('2030-05-03T21:00:00+08:00') / 1000,
    options: {
      activityAutoExchange: true,
      actMuguangExchange: true,
      actMuguangGongde: true,
      actMuguangDianji: true,
    },
    magicPoolRewards: {
      yanlingTasks: {},
      activityWindows: { ActivityMuGuangEntranceController: win },
    },
    callShark: (_ch, path, data) => {
      calls.push([path, String(data.act), data.id]);
      switch (String(data.act)) {
        case '2404001':
          return {
            data: {
              ecode: 0,
              l_gift: 0,
              taskList: passSeen++ === 0
                ? [{ flag: 0, taskid: 101 }, { flag: 0, taskid: 102 }]
                : [{ flag: 1, taskid: 101 }],
            },
          };
        case '2404002':
          return { data: data.id === 101 ? { ecode: -1, direction: '暂不可领' } : { ecode: 0, pkg: [{ name: '草还丹', num: 2 }] } };
        case '2405001':
          return { data: { ecode: 0, vt10017: 30, limit8: 4, limit9: 5, limit10: 5, limit11: 50, limit13: 50 } };
        case '2405002':
          // 仅 ecode === 0 无 pkg -> 走失败分支，不计成功
          return { data: { ecode: 0 } };
        case '2407001':
          return { data: { ecode: 0, flag: [0], vt20201: 1 } };
        case '2407002':
          // 有 pkg 无 ecode -> 确认成功
          return { data: { pkg: [{ name: '典籍礼', num: 1 }] } };
        case '2406001':
          return { data: { ecode: 0, limit1: 0 } };
        default:
          assert.fail('不应发出未确认付费写请求: ' + data.act);
      }
    },
  });

  const res = await runActivities(env.ctx, { reason: 'manual', domain: 'farm', activityId: 'FarmMuGuang' });
  assert.equal(res.actions, 2, '仅 102 任务与图鉴解锁 2 项成功，功德无 pkg 不计数，2406002 被拦截');
  assert.deepEqual(
    calls.map((c) => c[1]),
    ['2404001', '2404002', '2404002', '2404001', '2405001', '2405002', '2407001', '2407002', '2406001'],
  );

  // 2) taskList 为 null / 含 null 元素时必须判 error，不静默吞错
  for (const badList of [null, 'invalid', [null]]) {
    const badEnv = makeEnv(t, {
      accountId: 102,
      now: Date.parse('2030-05-03T21:00:00+08:00') / 1000,
      magicPoolRewards: { yanlingTasks: {}, activityWindows: { ActivityMuGuangEntranceController: win } },
      callShark: () => ({ data: { ecode: 0, taskList: badList } }),
    });
    await runActivities(badEnv.ctx, { reason: 'manual', domain: 'farm', activityId: 'FarmMuGuang' });
    const item = readActivities(badEnv.ctx).items.find((i) => i.id === 'FarmMuGuang');
    assert.equal(item?.status, 'error');
  }

  // 3) 第二遍主页查询失败必须中止本项并标 error
  let qCount = 0;
  const fail2Env = makeEnv(t, {
    accountId: 103,
    now: Date.parse('2030-05-03T21:00:00+08:00') / 1000,
    magicPoolRewards: { yanlingTasks: {}, activityWindows: { ActivityMuGuangEntranceController: win } },
    callShark: (_ch, _path, data) => {
      if (String(data.act) === '2404001') {
        qCount++;
        return { data: qCount === 1 ? { ecode: 0, taskList: [] } : { ecode: -50, direction: '二遍查询失败' } };
      }
      assert.fail('二遍失败后不应继续调用 ' + data.act);
    },
  });
  await runActivities(fail2Env.ctx, { reason: 'manual', domain: 'farm', activityId: 'FarmMuGuang' });
  assert.equal(readActivities(fail2Env.ctx).items.find((i) => i.id === 'FarmMuGuang')?.status, 'error');
});

test('FarmPartConversion：小时级精度（20:59:59 跳过 / 21:00:00 触发）与双列表模式及未确认回包保护', async (t) => {
  const end = Date.parse('2030-05-03T23:59:59+08:00') / 1000;
  const info = {
    entranceController: 'ActivityPartConversionEntranceController',
    left_item: [{ tips: '小生命瓶', id: 1, index: 4, num: 2, jifen: 3 }],
    right_item: [{ tips: '测试奖励', limit: 2, jifen: 5 }],
  };
  const rewards = {
    yanlingTasks: {},
    activityWindows: { ActivityPartConversionEntranceController: { start: end - 86400, end } },
    activityData: { farm: [info], ranch: [] },
  };

  // 1) 配置 21:30，20:59:59 不触发任何 CGI
  const earlyCalls = [];
  const earlyEnv = makeEnv(t, {
    accountId: 111,
    now: Date.parse('2030-05-03T20:59:59+08:00') / 1000,
    options: {
      activityAutoExchange: true,
      actPartConvEnable: true,
      actPartConvExTime: '21:30',
      actPartConvMode: 'selected',
      actPartConvPrizeIds: [1],
      actPartConvMaterialIds: [4],
    },
    magicPoolRewards: rewards,
    callShark: (_c, _p, data) => {
      earlyCalls.push(data.act);
      return { data: { ecode: 0 } };
    },
  });
  await runActivities(earlyEnv.ctx, { reason: 'manual', domain: 'farm', activityId: 'FarmPartConversion' });
  assert.deepEqual(earlyCalls, []);

  // 2) 21:00:00 触发双列表转换+兑换，材料不足时提前终止，并缓存 converters
  const state = { score: 2, item1: 4, ex1: 0 };
  const acts = [];
  const onTimeEnv = makeEnv(t, {
    accountId: 112,
    now: Date.parse('2030-05-03T21:00:00+08:00') / 1000,
    options: {
      activityAutoExchange: true,
      actPartConvEnable: true,
      actPartConvExTime: '21:30',
      actPartConvMode: 'selected',
      actPartConvPrizeIds: [1],
      actPartConvMaterialIds: [4],
    },
    magicPoolRewards: rewards,
    callShark: (_c, _p, data) => {
      acts.push(data.act);
      if (data.act === 'ckdhb_convert') {
        state.item1 -= Number(data.num);
        state.score += (3 * Number(data.num)) / 2;
      } else if (data.act === 'ckdhb_ex') {
        state.ex1 += Number(data.num);
        state.score -= 5 * Number(data.num);
        return { data: { ecode: 0, ...state, s: '测试奖励x1' } };
      }
      return { data: { ecode: 0, ...state } };
    },
  });
  const r = await runActivities(onTimeEnv.ctx, { reason: 'manual', domain: 'farm', activityId: 'FarmPartConversion' });
  assert.equal(r.actions, 2);
  assert.deepEqual(acts, ['ckdhb_exindex', 'ckdhb_convert', 'ckdhb_ex']);
  assert.deepEqual(state, { score: 3, item1: 0, ex1: 1 });
  assert.ok(onTimeEnv.logs.some(([, m]) => m.includes('测试奖励x1')));

  // 3) 双列表均未选择时跳过且不发 CGI
  const emptyCalls = [];
  const emptyEnv = makeEnv(t, {
    accountId: 113,
    now: Date.parse('2030-05-03T21:00:00+08:00') / 1000,
    options: {
      activityAutoExchange: true,
      actPartConvEnable: true,
      actPartConvExTime: '21:30',
      actPartConvMode: 'selected',
      actPartConvPrizeIds: [],
      actPartConvMaterialIds: [],
    },
    magicPoolRewards: rewards,
    callShark: (_c, _p, data) => {
      emptyCalls.push(data.act);
      return { data: { ecode: 0 } };
    },
  });
  await runActivities(emptyEnv.ctx, { reason: 'manual', domain: 'farm', activityId: 'FarmPartConversion' });
  assert.deepEqual(emptyCalls, []);

  // 4) 回包缺 ex1 与 score（未确认写入）必须返回 error
  const unconfirmedEnv = makeEnv(t, {
    accountId: 114,
    now: Date.parse('2030-05-03T21:00:00+08:00') / 1000,
    options: {
      activityAutoExchange: true,
      actPartConvEnable: true,
      actPartConvExTime: '21:30',
      actPartConvMode: 'selected',
      actPartConvPrizeIds: [1],
      actPartConvMaterialIds: [],
    },
    magicPoolRewards: rewards,
    callShark: (_c, _p, data) => {
      if (data.act === 'ckdhb_exindex') return { data: { ecode: 0, score: 10, ex1: 0 } };
      return { data: { ecode: 0 } };
    },
  });
  await runActivities(unconfirmedEnv.ctx, { reason: 'manual', domain: 'farm', activityId: 'FarmPartConversion' });
  assert.equal(readActivities(unconfirmedEnv.ctx).items.find((i) => i.id === 'FarmPartConversion')?.status, 'error');
});

test('2 项进阶独有活动：FarmMoFaChi (2245 l1..l52 + [4,8,12]) 与 Farm30XingJuBianLiang (total/totallimit + 末日 20 点兑换)', async (t) => {
  // 1) FarmMoFaChi
  const mfCalls = [];
  const mfEnv = makeEnv(t, {
    accountId: 121,
    now: Date.parse('2030-05-03T12:00:00+08:00') / 1000,
    callShark: (_c, _p, data) => {
      mfCalls.push([String(data.act), data.id]);
      if (String(data.act) === '2245001') {
        return {
          data: {
            ecode: 0,
            score: 3,
            score_ex_flag: 0,
            mission_complete_times_list: [1, 0],
            mission_ex_times_list: [0, 0],
            sub_mission_complete_times: [5, 0],
          },
        };
      }
      if (String(data.act) === '2245002') {
        return { data: { ecode: 0, pkg: [{ name: '魔法液', num: 1 }] } };
      }
      if (String(data.act) === '2245003') {
        return { data: { ecode: 0, pkg: [{ name: '阶段箱', num: 1 }] } };
      }
      return { data: { ecode: -1 } };
    },
  });
  const mfRes = await runActivities(mfEnv.ctx, { reason: 'manual', domain: 'farm', activityId: 'FarmMoFaChi' });
  // 任务 1：l1->l2(sub=5 >= 5) 连续领 id=1, id=2，score 从 3 -> 5，触发 4 次阶段奖励 (2245003 id=1)
  assert.equal(mfRes.actions, 3);
  assert.deepEqual(mfCalls, [
    ['2245001', undefined],
    ['2245002', 1],
    ['2245002', 2],
    ['2245003', 1],
  ]);

  // 2) Farm30XingJuBianLiang：严格按 total/totallimit 领累抽 + 末日 20 点后兑换
  const end = Date.parse('2030-05-03T23:59:59+08:00') / 1000;
  const xjCalls = [];
  const xjState = { ecode: 0, b1: 0, b2: 1, tool: 1, total: 9, totallimit: 0, score: 100, s1: 0 };
  const xjEnv = makeEnv(t, {
    accountId: 122,
    now: Date.parse('2030-05-03T20:30:00+08:00') / 1000,
    options: {
      activityAutoLottery: true,
      activityAutoExchange: true,
      actXingjuExchange: true,
    },
    magicPoolRewards: {
      yanlingTasks: {},
      xingju: {
        start: end - 86400,
        end,
        cumulative: [10],
        shop: [{ id: 1, key: 'k1', name: '星聚礼盒', price: 50, limit: 1 }],
      },
    },
    callShark: (_c, _p, data) => {
      xjCalls.push([String(data.act), data.id ?? data.type]);
      if (data.act === 'ncslqy_index') return { ok: true, data: { ...xjState } };
      if (data.act === 'ncslqy_buy') {
        xjState.b1 = 1;
        return { ok: true, data: { ...xjState } };
      }
      if (data.act === 'ncslqy_draw') {
        xjState.tool = 0;
        xjState.total = 10;
        return { ok: true, data: { ...xjState } };
      }
      if (data.act === 'ncslqy_cal') {
        xjState.totallimit = 1;
        return { ok: true, data: { ...xjState } };
      }
      if (data.act === 'ncslqy_ex') {
        xjState.s1 = 1;
        xjState.score -= 50;
        return { ok: true, data: { ...xjState } };
      }
      return { ok: true, data: { ecode: -1 } };
    },
  });
  const xjRes = await runActivities(xjEnv.ctx, { reason: 'manual', domain: 'farm', activityId: 'Farm30XingJuBianLiang' });
  assert.equal(xjRes.actions, 4);
  assert.deepEqual(xjCalls, [
    ['ncslqy_index', undefined],
    ['ncslqy_buy', 1],
    ['ncslqy_draw', 1],
    ['ncslqy_cal', 1],
    ['ncslqy_ex', 1],
  ]);
});

test('4 项扩展独有活动：FarmBackGift / MineBaoShiChouJiang / PastureBingXueDiaoYu / PastureYellowGift', async (t) => {
  const now = Date.parse('2030-05-03T12:00:00+08:00') / 1000;
  const win = { start: now - 3600, end: now + 3600 };

  // 1) FarmBackGift
  const bgEnv = makeEnv(t, {
    accountId: 131,
    now,
    magicPoolRewards: { yanlingTasks: {}, backGift: win },
    callShark: (_c, _p, data) => {
      if (String(data.act) === '2292001') return { data: { ecode: 0, rewardst: 0 } };
      if (String(data.act) === '2292002') return { data: { ecode: 0, pkg: [{ name: '感恩礼', num: 1 }] } };
      return { data: { ecode: -1 } };
    },
  });
  const bgRes = await runActivities(bgEnv.ctx, { reason: 'manual', domain: 'farm', activityId: 'FarmBackGift' });
  assert.equal(bgRes.actions, 1);

  // 2) MineBaoShiChouJiang（保留宝石护栏生效，仅抽 1 次不突破 reserve）
  const gemCalls = [];
  const gemEnv = makeEnv(t, {
    accountId: 132,
    now,
    options: {
      actKaikaileEnable: true,
      actKaikaileMethod: '1,1',
      actKaikaileOpenCount: '3',
      actKaikaileReserveBaoshi: '300',
    },
    magicPoolRewards: { yanlingTasks: {}, mobileGiftWindows: { activitygemgamble: win } },
    callShark: (_c, path, data) => {
      gemCalls.push([path, data.act]);
      if (path === 'cgi_ios_mine') return { data: { ecode: 0, baoshi: 550 } };
      if (data.act === 'index') return { data: { ecode: 0, draw: 0, s: 0 } };
      if (data.act === 'rand') return { data: { ecode: 0 } };
      return { data: { ecode: -1 } };
    },
  });
  const gemRes = await runActivities(gemEnv.ctx, { reason: 'manual', domain: 'farm', activityId: 'MineBaoShiChouJiang' });
  // 550 - 200 = 350 >= 300 抽第 1 次；350 - 200 = 150 < 300 停止
  assert.equal(gemRes.actions, 1);

  // 3) PastureBingXueDiaoYu
  const snowEnv = makeEnv(t, {
    accountId: 133,
    now,
    magicPoolRewards: { yanlingTasks: {}, snowFishing: { ...win, gifts: [] } },
    callShark: (_c, _p, data) => {
      if (String(data.act) === '2186001') return { ok: true, data: { ecode: 0, l_diaoyu: 0, l_diaoyu_limit: 0, vt1961: 0 } };
      return { ok: true, data: { ecode: 0 } };
    },
  });
  const snowRes = await runActivities(snowEnv.ctx, { reason: 'manual', domain: 'ranch', activityId: 'PastureBingXueDiaoYu' });
  assert.equal(snowRes.authExpired, undefined);
  assert.notEqual(readActivities(snowEnv.ctx).items.find((i) => i.id === 'PastureBingXueDiaoYu')?.status, 'error');

  // 4) PastureYellowGift
  const pyEnv = makeEnv(t, {
    accountId: 134,
    now,
    callShark: (_c, path) => {
      if (path === 'cgi_farm_index') return { data: { user: { yellowlevel: 3, yellowstatus: 2 } } };
      if (path === 'cgi_accept_gift') return { data: { ecode: 0 } };
      return { data: { ecode: -1 } };
    },
  });
  const pyRes = await runActivities(pyEnv.ctx, { reason: 'manual', domain: 'ranch', activityId: 'PastureYellowGift' });
  assert.equal(pyRes.actions, 1);
  // 同日二轮命中日标记不再重复发包
  const pyRes2 = await runActivities(pyEnv.ctx, { reason: 'manual', domain: 'ranch', activityId: 'PastureYellowGift' });
  assert.equal(pyRes2.actions, 0);
});

test('AppFarm30LiBaoTeMai 严格免费档保护：仅 price=0 且 isFree=1 允许自动领取，正价拒绝扣费', async (t) => {
  const start = Date.parse('2030-05-01T00:00:00+08:00') / 1000;
  const end = Date.parse('2030-05-05T23:59:59+08:00') / 1000;
  const startStr = '2030-05-01 00:00:00';
  const endStr = '2030-05-05 23:59:59';

  for (const [label, tablist, expectBuy] of [
    ['零价免费', [{ index: 1, price: 0, isFree: 1 }], true],
    ['正价拦截', [{ index: 1, price: 30, isFree: 1 }], false],
    ['未标记免费拦截', [{ index: 1, price: 0, isFree: 0 }], false],
    ['重复索引歧义拦截', [{ index: 1, price: 0, isFree: 1 }, { index: '1', price: 30, isFree: 0 }], false],
  ]) {
    const acts = [];
    const env = makeEnv(t, {
      accountId: 140,
      now: start + 3600,
      magicPoolRewards: {
        yanlingTasks: {},
        activityWindows: { activityminelbtm: { start, end } },
        activityData: {
          farm: [{ entranceController: 'activityminelbtm', start_time: startStr, expire_time: endStr, Tablist: tablist }],
          ranch: [],
        },
      },
      callShark: (_c, _p, data) => {
        acts.push(data.act);
        if (data.act === 'index') return { data: { ecode: 0, num: 0 } };
        return { data: { ecode: 0, pkg: [{ name: '免费礼包', num: 1 }] } };
      },
    });
    const r = await runActivities(env.ctx, { reason: 'manual', domain: 'farm', activityId: 'AppFarm30LiBaoTeMai' });
    assert.equal(acts.includes('buy'), expectBuy, label);
    assert.equal(r.actions, expectBuy ? 1 : 0, label);
  }
});

test('PastureJingLingBaoKu 与 WP-C 共享 nativeLocks.withPastureTreasury 互斥锁，串行执行零交错', async (t) => {
  const order = [];
  let releaseExternal;
  const externalHeld = new Promise((r) => {
    releaseExternal = r;
  });

  const env = makeEnv(t, {
    accountId: 151,
    now: Date.parse('2030-05-03T12:00:00+08:00') / 1000,
    callShark: (_c, _p, data) => {
      order.push(`activity:${data.act}`);
      return { data: { ecode: 0, free: 1 } };
    },
  });

  const externalJob = withPastureTreasury(env.cgi, async () => {
    order.push('ranchFamily:start');
    await externalHeld;
    order.push('ranchFamily:end');
  });

  const activityJob = runActivities(env.ctx, { reason: 'manual', domain: 'ranch', activityId: 'PastureJingLingBaoKu' });
  await Promise.resolve();
  await Promise.resolve();
  // 外部持锁期间，活动中心不得发出任何牧场宝库请求
  assert.deepEqual(order, ['ranchFamily:start']);

  releaseExternal();
  await Promise.all([externalJob, activityJob]);
  assert.deepEqual(order, ['ranchFamily:start', 'ranchFamily:end', 'activity:a22index', 'activity:a17index']);
});
