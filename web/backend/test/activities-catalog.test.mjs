import assert from 'node:assert/strict';
import { readdirSync, readFileSync } from 'node:fs';
import { join } from 'node:path';
import test from 'node:test';
import { FARM_DEFAULTS } from '../src/config.ts';
import {
  ACTIVITY_CENTER_CATALOG,
  ACTIVITY_SPEC_BY_ID,
  createActivityClaims,
  createMemoryActivityJournal,
  normalizeActivityOptions,
  parseActivityScheduleHours,
  PERSISTED_ACTIVITY_MARKERS,
  readActivities,
  resetActivityCenterState,
  validateActivityRunInput,
} from '../src/workers/modules/activitiesCenter.ts';
import { ACTIVITY_CATALOG } from '../src/workers/modules/activitiesSuite.ts';

const FOUR_EXTENDED_ONLY = [
  'FarmBackGift',
  'MineBaoShiChouJiang',
  'PastureBingXueDiaoYu',
  'PastureYellowGift',
];

const TWO_ADVANCED_ONLY = [
  'Farm30XingJuBianLiang',
  'FarmMoFaChi',
];

test('互动活动中心注册表精确包含 112 项并集、0 重复 ID 且独立项命名正确', () => {
  assert.equal(ACTIVITY_CENTER_CATALOG.length, 112);
  assert.equal(ACTIVITY_CATALOG.length, 112);
  const ids = ACTIVITY_CENTER_CATALOG.map((s) => s.id);
  assert.equal(new Set(ids).size, 112, '存在重复活动 ID');

  // 4 项扩展独有 + 2 项进阶独有均必须在列
  for (const id of [...FOUR_EXTENDED_ONLY, ...TWO_ADVANCED_ONLY]) {
    assert.ok(ACTIVITY_SPEC_BY_ID.has(id), `缺少活动 ${id}`);
  }

  // 独立保留 Farm30LaMeiXiang 与 Farm30FangTianDeng
  const lamei = ACTIVITY_SPEC_BY_ID.get('Farm30LaMeiXiang');
  const tiandeng = ACTIVITY_SPEC_BY_ID.get('Farm30FangTianDeng');
  assert.ok(lamei && tiandeng);
  assert.notEqual(lamei.controllerId, tiandeng.controllerId);
  assert.equal(lamei.name, '农场元旦腊梅香');
  assert.equal(tiandeng.name, '农场放天灯');

  // 修正 Farm30FengShouHaoLi 命名
  const fengshou = ACTIVITY_SPEC_BY_ID.get('Farm30FengShouHaoLi');
  assert.ok(fengshou);
  assert.equal(fengshou.name, '农场丰收好礼');

  // 16 项持久化日标记清单完整
  assert.equal(PERSISTED_ACTIVITY_MARKERS.length, 16);
});

test('场次小时解析遵循默认 6,16、20 点场次去重合并与重试间隔归一化', () => {
  assert.deepEqual(parseActivityScheduleHours(undefined, false), [6, 16]);
  assert.deepEqual(parseActivityScheduleHours('', false), [6, 16]);
  assert.deepEqual(parseActivityScheduleHours('6,16', true), [6, 16, 20]);
  // 已有 20 点时不重复入场
  assert.deepEqual(parseActivityScheduleHours('6,20,16,20', true), [6, 16, 20]);
  // 忽略越界小时，保留账户已保存合法小时
  assert.deepEqual(parseActivityScheduleHours('3,24,-1,18', false), [3, 18]);

  const norm = normalizeActivityOptions({ ...FARM_DEFAULTS, activityRetryMinutes: 5 });
  assert.equal(norm.activityRetryMinutes, 5);
  assert.equal(norm.activityEveningEnabled, false);
  assert.equal(norm.actPartConvMode, 'preset');
  assert.deepEqual(norm.actPartConvPrizeIds, []);
  assert.deepEqual(norm.actPartConvMaterialIds, []);
  assert.equal(normalizeActivityOptions({ ...FARM_DEFAULTS, activityRetryMinutes: 99 }).activityRetryMinutes, 60);
});

test('readActivities 返回完整冻结快照字段（含 112 项、configActive、hasSpecialConfig、converters）', () => {
  resetActivityCenterState(77);
  const now = Date.parse('2030-05-01T10:00:00+08:00') / 1000;
  const journal = createMemoryActivityJournal(() => now);
  const base = {
    accountId: 77,
    uid: 'u77',
    qq: '10077',
    cgi: { callShark: async () => ({ ok: true, data: {} }) },
    gamedata: {
      magicPoolRewards: {
        yanlingTasks: {},
        activityWindows: {
          ActivityMuGuangEntranceController: { start: now - 3600, end: now + 3600 },
          ActivityBackGiftModel: { start: now - 7200, end: now - 3600 },
        },
        activityData: {
          farm: [
            {
              entranceController: 'ActivityPartConversionEntranceController',
              left_item: [{ id: 1, index: 4, tips: '小生命瓶', num: 2, jifen: 3 }],
              right_item: [{ tips: '四星碎片包', limit: 2, jifen: 5 }],
            },
          ],
          ranch: [],
        },
      },
    },
    nowSeconds: () => now,
    active: () => true,
    log: () => {},
    onAuthExpired: () => {},
  };
  const claims = createActivityClaims(base, journal);
  const snap = readActivities({
    ...base,
    options: normalizeActivityOptions({
      ...FARM_DEFAULTS,
      activityScheduleHours: '6,16',
      activityEveningEnabled: true,
      activityRetryMinutes: 5,
    }),
    claims,
  });

  assert.equal(snap.ok, true);
  assert.equal(snap.items.length, 112);
  assert.equal(snap.farmTotal + snap.ranchTotal, 112);
  assert.equal(snap.running, false);
  assert.equal(snap.eveningEnabled, true);
  assert.equal(snap.retryMinutes, 5);
  assert.equal(snap.scheduleHours, '6,16');
  assert.equal(snap.retryAt, null);
  assert.equal(snap.warning, null);
  assert.equal(typeof snap.nextRunAt, 'number');

  const muguang = snap.items.find((i) => i.id === 'FarmMuGuang');
  assert.equal(muguang?.configActive, true);
  assert.equal(muguang?.hasSpecialConfig, true);

  const backGift = snap.items.find((i) => i.id === 'FarmBackGift');
  assert.equal(backGift?.configActive, false);
  assert.equal(backGift?.hasSpecialConfig, false);

  assert.deepEqual(snap.converters, [
    {
      activityId: 'ActivityPartConversionEntranceController',
      prizes: [{ id: 1, name: '四星碎片包' }],
      materials: [{ id: 4, name: '小生命瓶' }],
    },
  ]);
});

test('validateActivityRunInput 校验非法域、未知活动 ID 与域不匹配', () => {
  assert.equal(validateActivityRunInput({ domain: 'invalid' }).ok, false);
  assert.equal(validateActivityRunInput({ domain: 'all', activityId: 'NoSuchActivity' }).ok, false);
  assert.equal(validateActivityRunInput({ domain: 'ranch', activityId: 'FarmMuGuang' }).ok, false);
  assert.equal(validateActivityRunInput({ domain: 'farm', activityId: 'PastureYellowGift' }).ok, false);
  assert.deepEqual(validateActivityRunInput({ domain: 'farm', activityId: 'FarmMuGuang' }), {
    ok: true,
    domain: 'farm',
    activityId: 'FarmMuGuang',
  });
  assert.deepEqual(validateActivityRunInput({ domain: 'all', activityId: 'PastureYellowGift' }), {
    ok: true,
    domain: 'all',
    activityId: 'PastureYellowGift',
  });
});

test('WP-D 生产源码静态洁净门禁：0 src/shark/ 引用、0 非官方域名、0 违禁文案', () => {
  const modulesDir = new URL('../src/workers/modules', import.meta.url).pathname;
  const activityFiles = readdirSync(modulesDir).filter((f) => /^activities.*\.ts$/.test(f));
  assert.ok(activityFiles.length >= 6);

  const frontendFiles = [
    new URL('../../frontend/src/components/ActivitiesView.tsx', import.meta.url).pathname,
    new URL('../../frontend/src/data/activityCenterCatalog.ts', import.meta.url).pathname,
  ];

  const allPaths = [...activityFiles.map((f) => join(modulesDir, f)), ...frontendFiles];
  for (const filePath of allPaths) {
    const content = readFileSync(filePath, 'utf8');
    assert.doesNotMatch(content, /from\s+['"][^'"]*shark\//, `${filePath} 存在 src/shark/ import`);
    assert.doesNotMatch(content, /qqhelper\.net|shark5\.cn|vicp\.fun|bizhi\.likew\.net/i, `${filePath} 存在非官方域名`);
    assert.doesNotMatch(
      content,
      /TomatoActivityPanel|RingActivityPanel|shark-ring-support\.png|赞赏码|启用戒版调度|番茄|戒版/,
      `${filePath} 存在遗留文案或面板引用`,
    );
  }
});
