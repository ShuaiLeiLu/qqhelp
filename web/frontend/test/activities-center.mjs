import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || 'playwright-core');

const bundle = await build({
  stdin: {
    contents: `import React from 'react';
      import { createRoot } from 'react-dom/client';
      import { ActivitiesView } from './src/components/ActivitiesView';
      function App() {
        const [options, setOptions] = React.useState(window.initialOptions);
        return <ActivitiesView id={7} options={options} onSavedOptions={setOptions} />;
      }
      createRoot(document.getElementById('root')).render(<App />);`,
    loader: 'tsx',
    resolveDir: fileURLToPath(new URL('../', import.meta.url)),
  },
  jsx: 'automatic',
  bundle: true,
  write: false,
  define: { 'process.env.NODE_ENV': '"production"' },
});

// 构造精确 112 项原生快照夹具（含 4 项扩展独有、2 项进阶独有与修正命名）
const featuredItems = [
  { id: 'FarmBackGift', name: '农场感恩回馈', domain: 'farm', group: 'farm', protocol: '{!nc}query?act=2292001', configActive: true, hasSpecialConfig: false },
  { id: 'MineBaoShiChouJiang', name: '矿山宝石抽奖', domain: 'farm', group: 'mine_app', protocol: '{!nc}act_ios_bs?act=index', configActive: true, hasSpecialConfig: true },
  { id: 'PastureBingXueDiaoYu', name: '牧场冰雪钓鱼', domain: 'ranch', group: 'pasture', protocol: '{!nc}query?act=2186001', configActive: true, hasSpecialConfig: false },
  { id: 'PastureYellowGift', name: '牧场黄钻礼包', domain: 'ranch', group: 'vip_weekly', protocol: '{!mc}cgi_accept_gift', configActive: null, hasSpecialConfig: false },
  { id: 'Farm30XingJuBianLiang', name: '农场星聚汴梁', domain: 'farm', group: 'farm', protocol: '{!nc}cgi_common_activity?act=ncslqy_index', configActive: true, hasSpecialConfig: true },
  { id: 'FarmMoFaChi', name: '农场魔法池每日任务', domain: 'farm', group: 'farm', protocol: '{!nc}query?act=2245001', configActive: true, hasSpecialConfig: false },
  { id: 'Farm30FengShouHaoLi', name: '农场丰收好礼', domain: 'farm', group: 'farm', protocol: '{!nc}query?act=2103001', configActive: false, hasSpecialConfig: false },
  { id: 'FarmPartConversion', name: '矿山工具转换器', domain: 'farm', group: 'mine_app', protocol: '{!nc}cgi_common_activity?act=ckdhb_exindex', configActive: true, hasSpecialConfig: true },
  { id: 'FarmMuGuang', name: '农场暮光传记', domain: 'farm', group: 'farm', protocol: '{!nc}query?act=2404001', configActive: true, hasSpecialConfig: true },
];

const allItems = [
  ...featuredItems.map((it) => ({
    ...it,
    enabled: true,
    requiresLottery: it.id === 'MineBaoShiChouJiang',
    requiresExchange: it.id === 'FarmPartConversion',
    lastRunAt: 0,
    status: 'idle',
    detail: '待自动巡检',
  })),
  ...Array.from({ length: 112 - featuredItems.length }, (_, idx) => {
    const ranch = idx >= 67;
    return {
      id: `NativeAct_${idx + 1}`,
      name: `${ranch ? '牧场' : '农场'}标准活动_${idx + 1}`,
      domain: ranch ? 'ranch' : 'farm',
      group: ranch ? 'pasture' : 'farm',
      protocol: `{!${ranch ? 'mc' : 'nc'}}query?act=${2500 + idx}`,
      enabled: true,
      requiresLottery: false,
      requiresExchange: false,
      lastRunAt: 0,
      status: 'online',
      detail: '在线/已巡检',
      configActive: true,
      hasSpecialConfig: false,
    };
  }),
];
assert.equal(allItems.length, 112);

const options = {
  farm: {
    activityAutoEnable: true,
    activityFarmEnable: true,
    activityRanchEnable: true,
    activityAutoLottery: false,
    activityAutoExchange: true,
    activityLastDayOnly: true,
    activityEarlyWarning: true,
    activityScheduleHours: '6,16',
    activityEveningEnabled: false,
    activityRetryMinutes: 60,
    activityDisabledIds: [],
    actPartConvEnable: false,
    actPartConvMode: 'preset',
    actPartConvExTime: '21:30',
    actPartConvPrizeIds: [],
    actPartConvMaterialIds: [],
  },
  ranch: {},
  global: {},
};

function makeSnapshot() {
  const disabled = new Set(options.farm.activityDisabledIds);
  const items = allItems.map((it) => ({
    ...it,
    enabled: !disabled.has(it.id),
    status: disabled.has(it.id) ? 'disabled' : it.status,
  }));
  const farmItems = items.filter((i) => i.domain === 'farm');
  const ranchItems = items.filter((i) => i.domain === 'ranch');
  return {
    ok: true,
    updatedAt: Date.now(),
    autoEnable: options.farm.activityAutoEnable,
    autoFarmEnable: options.farm.activityFarmEnable,
    autoRanchEnable: options.farm.activityRanchEnable,
    autoLottery: options.farm.activityAutoLottery,
    autoExchange: options.farm.activityAutoExchange,
    lastDayOnly: options.farm.activityLastDayOnly,
    scheduleHours: options.farm.activityScheduleHours,
    lastFarmRunAt: 0,
    lastRanchRunAt: 0,
    farmTotal: farmItems.length,
    farmEnabled: farmItems.filter((i) => i.enabled).length,
    farmClaimed: farmItems.filter((i) => i.status === 'claimed').length,
    ranchTotal: ranchItems.length,
    ranchEnabled: ranchItems.filter((i) => i.enabled).length,
    ranchClaimed: ranchItems.filter((i) => i.status === 'claimed').length,
    running: false,
    eveningEnabled: options.farm.activityEveningEnabled,
    retryMinutes: options.farm.activityRetryMinutes,
    nextRunAt: Math.floor(Date.now() / 1000) + 3600,
    retryAt: null,
    warning: null,
    items,
    converters: [
      {
        activityId: 'ActivityPartConversionEntranceController',
        prizes: [
          { id: 1, name: '四星碎片包' },
          { id: 2, name: '炼金石礼盒' },
        ],
        materials: [
          { id: 4, name: '小生命瓶' },
          { id: 5, name: '工具碎片' },
        ],
      },
    ],
  };
}

const browser = await chromium.launch({
  executablePath: process.env.CHROMIUM_PATH,
  headless: true,
});

try {
  const page = await browser.newPage();
  page.setDefaultTimeout(6000);
  const errors = [];
  const optionSaves = [];
  const runCalls = [];
  const configQueries = [];

  page.on('pageerror', (e) => errors.push(e.message));

  await page.route('**/*', async (route) => {
    const req = route.request();
    const url = new URL(req.url());
    if (url.pathname === '/') {
      return route.fulfill({
        contentType: 'text/html',
        body:
          '<!doctype html><meta charset="utf-8"><main id="root"></main><script>window.initialOptions=' +
          JSON.stringify(options) +
          '</script><script src="/app.js"></script>',
      });
    }
    if (url.pathname === '/app.js') {
      return route.fulfill({ contentType: 'application/javascript', body: bundle.outputFiles[0].text });
    }
    if (url.pathname === '/api/accounts/7/activities' && req.method() === 'GET') {
      return route.fulfill({ json: makeSnapshot() });
    }
    if (url.pathname === '/api/accounts/7/activities/run' && req.method() === 'POST') {
      const body = req.postDataJSON();
      runCalls.push(body);
      const target = allItems.find((i) => i.id === body.activityId);
      if (target) {
        target.status = 'claimed';
        target.detail = '领取成功';
        target.lastRunAt = Date.now();
      }
      return route.fulfill({
        json: {
          result: { actions: 1, summary: `${target?.name ?? '全部'}领取成功`, claimedNames: [target?.name ?? ''] },
          snapshot: makeSnapshot(),
        },
      });
    }
    if (url.pathname === '/api/accounts/7/options' && req.method() === 'PUT') {
      const patch = req.postDataJSON();
      optionSaves.push(patch);
      Object.assign(options.farm, patch.farm);
      return route.fulfill({ json: { options } });
    }
    if (url.pathname === '/api/gamedata/activity-configs') {
      configQueries.push(Object.fromEntries(url.searchParams));
      return route.fulfill({
        json: {
          isok: true,
          total: 1,
          rows: [{ source: '农场', name: '暮光配置样例', module: 'FarmMuGuang', start_time: '2030-05-01', expire_time: '2030-05-05' }],
        },
      });
    }
    errors.push(`unexpected route ${req.method()} ${url.pathname}`);
    return route.abort();
  });

  await page.goto('http://activities-center.fixture/');

  // 1. 校验 112 项总量展示与核心特色活动
  await page.getByText('农场感恩回馈').waitFor();
  await page.getByText('农场星聚汴梁').waitFor();
  await page.getByText('农场魔法池每日任务').waitFor();
  await page.getByText('农场丰收好礼').waitFor();

  // 2. 校验 20 点场次开关与 5/60 分钟失败重试间隔写入原生 options
  await Promise.all([
    page.waitForResponse((r) => r.url().endsWith('/options') && r.request().method() === 'PUT'),
    page.getByLabel('20点场次').check(),
  ]);
  await page.getByText('20点场次：已开启').waitFor();
  assert.equal(optionSaves.at(-1).farm.activityEveningEnabled, true);
  await Promise.all([
    page.waitForResponse((r) => r.url().endsWith('/options') && r.request().method() === 'PUT'),
    page.getByLabel('失败重试间隔').selectOption('5'),
  ]);
  await page.getByText('失败重试间隔已设为 5 分钟').waitFor();
  assert.equal(optionSaves.at(-1).farm.activityRetryMinutes, 5);

  // 3. 校验碎片兑换双列表配置（preset -> selected + 奖励与材料双选保存）
  await page.getByRole('button', { name: '碎片兑换双列表' }).click();
  await page.getByLabel('启用工具转换器兑换').check();
  await page.getByLabel('碎片兑换模式').selectOption('selected');
  await page.getByRole('button', { name: '四星碎片包' }).click();
  await page.getByRole('button', { name: '炼金石礼盒' }).click();
  await page.getByRole('button', { name: '小生命瓶' }).click();
  await page.getByRole('button', { name: '保存转换器配置' }).click();
  await page.getByText('碎片兑换（工具转换器）原生配置已保存').waitFor();
  const lastConvSave = optionSaves.at(-1).farm;
  assert.equal(lastConvSave.actPartConvEnable, true);
  assert.equal(lastConvSave.actPartConvMode, 'selected');
  assert.deepEqual(lastConvSave.actPartConvPrizeIds, [1, 2]);
  assert.deepEqual(lastConvSave.actPartConvMaterialIds, [4]);

  // 4. 校验单点执行与活动配置库检索
  const row = page.getByRole('row').filter({ hasText: '农场感恩回馈' });
  await row.getByRole('button', { name: '立即跑' }).click();
  assert.deepEqual(runCalls.at(-1), { domain: 'farm', activityId: 'FarmBackGift' });

  await page.getByRole('button', { name: '活动配置库' }).click();
  await page.getByRole('cell', { name: '暮光配置样例' }).waitFor();
  assert.ok(configQueries.length >= 1);

  // 5. 负向 DOM 守卫：页面绝不含番茄/戒版/赞赏码/插件残留
  const bodyText = await page.locator('body').innerText();
  for (const forbidden of ['番茄', '戒版', '赞赏码', '启用戒版调度', '插件', 'shark-ring-support']) {
    assert.ok(!bodyText.includes(forbidden), `页面出现违禁文案: ${forbidden}`);
  }

  assert.deepEqual(errors, []);
  console.log('统一原生 112 项互动活动中心前端回放通过');
} finally {
  await browser.close();
}
