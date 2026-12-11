import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';
import { comparePanelClocks } from './lingbao-panel-clock.mjs';

const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const root = fileURLToPath(new URL('../', import.meta.url));

const script = await build({
  stdin: {
    contents: `
      import React from 'react';
      import { createRoot } from 'react-dom/client';
      import { NativeModulePanel } from './src/components/NativeModulePanel';
      import { GuardEquipPanel } from './src/components/GuardEquipPanel';
      createRoot(document.getElementById('app')).render(
        <div>
          <NativeModulePanel
            id={7}
            module="lingbao"
            title="灵宝系统"
            quickActions={[
              { label: '神铸抽奖', actionId: 'lottery' },
              { label: '一键整理', actionId: 'organize' },
            ]}
          />
          <GuardEquipPanel id={7} />
        </div>
      );
    `,
    resolveDir: root,
    loader: 'tsx',
  },
  bundle: true,
  write: false,
  define: { 'process.env.NODE_ENV': '"production"' },
});

const browser = await chromium.launch({
  executablePath: process.env.CHROMIUM_PATH,
  headless: true,
});

try {
  const page = await browser.newPage();
  const errors = [];
  const actions = [];
  let gold = 2;
  page.on('pageerror', (err) => errors.push(err.message));

  await page.route('**/*', async (route) => {
    const url = new URL(route.request().url());
    const path = url.pathname;
    assert.equal(url.origin, 'http://offline.test');
    if (path === '/') {
      return route.fulfill({
        contentType: 'text/html',
        body: '<meta charset="utf-8"><main id="app"></main><script src="/app.js"></script>',
      });
    }
    if (path === '/app.js') return route.fulfill({ contentType: 'text/javascript', body: script.outputFiles[0].text });
    if (path === '/api/accounts/7/native/lingbao') {
      return route.fulfill({
        json: {
          ok: true,
          module: 'lingbao',
          updatedAt: Date.now(),
          metrics: [
            { label: '仙铸灵粹 / 晶片', value: '15 / 30', tone: 'orange' },
            { label: '金/紫/蓝灵宝(未穿)', value: `${gold} / 4 / 6`, tone: 'accent' },
          ],
          rows: [
            { id: 'lb-501', name: '星耀逸霞扇 [传奇(橙)]', col1: 'Lv.1 · 1星 · 战48', col2: '攻击+10 · 未锁定', status: '背包空闲' },
          ],
          columns: ['灵宝', '等级/战力', '属性/锁态', '状态'],
        },
      });
    }
    if (path === '/api/accounts/7/native/lingbao/action') {
      const body = route.request().postDataJSON();
      actions.push(body);
      if (body.action === 'organize') gold = 1;
      return route.fulfill({
        json: {
          result: { ok: true, module: 'lingbao', action: body.action, actions: 1, message: '灵宝操作完成' },
          snapshot: {
            ok: true,
            module: 'lingbao',
            updatedAt: Date.now(),
            metrics: [
              { label: '仙铸灵粹 / 晶片', value: '15 / 30', tone: 'orange' },
              { label: '金/紫/蓝灵宝(未穿)', value: `${gold} / 4 / 6`, tone: 'accent' },
            ],
            rows: [],
            columns: ['灵宝', '等级/战力', '属性/锁态', '状态'],
          },
          status: {},
        },
      });
    }
    if (path === '/api/accounts/7/native/mp_equip') {
      return route.fulfill({
        json: {
          ok: true,
          module: 'mp_equip',
          updatedAt: Date.now(),
          metrics: [],
          rows: [],
          columns: ['装备', '属性', '归属', '状态'],
          guard: {
            status: 'done',
            wornCount: 1,
            freeCount: 1,
            heroCount: 1,
            equipCount: 2,
            heroes: [{ heroIndex: 1, heroId: 3, name: '大圣', level: 30 }],
            equips: [
              { equipIndex: 10, equipId: 100, heroIndex: 1, name: '精良长剑', type: 1, typeName: '武器', quality: 2, qualityName: '精良', lv: 10, star: 2, maxStar: 5, juling: 1, gems: [2786] },
              { equipIndex: 11, equipId: 101, heroIndex: 0, name: '史诗护甲', type: 2, typeName: '护甲', quality: 3, qualityName: '史诗', lv: 12, star: 3, maxStar: 5, juling: 2, gems: [] },
            ],
          },
        },
      });
    }
    throw new Error(`unexpected route ${path}`);
  });

  await page.goto('http://offline.test/', { waitUntil: 'networkidle' });
  await page.getByText('2 / 4 / 6').waitFor();
  await page.getByText('精良长剑').waitFor();
  await page.getByRole('button', { name: '一键整理', exact: true }).click();
  await page.getByText('1 / 4 / 6').waitFor();
  assert.equal(actions.length, 1);
  assert.equal(actions[0].action, 'organize');

  const bodyText = await page.locator('main').innerText();
  assert.equal(/王叔|插件|戒版|柠檬|婷婷|赞赏码/.test(bodyText), false, '原生灵宝/守卫装备面板不得含插件或作者文案');
  assert.deepEqual(errors, []);

  await comparePanelClocks(browser);
  console.log('原生灵宝与守卫装备面板回放通过');
} finally {
  await browser.close();
}
