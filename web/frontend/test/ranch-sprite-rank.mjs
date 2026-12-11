import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const root = fileURLToPath(new URL('../', import.meta.url));

const harnessSource = `
import React, { useState } from 'react';
import { createRoot } from 'react-dom/client';
import { SpriteRankBadge } from './src/components/SpriteRankBadge';
import { RanchBookPanel } from './src/components/RanchBookPanel';

function App() {
  const [authRev, setAuthRev] = useState(1);
  const [rankState, setRankState] = useState({
    spriteCount: 6,
    spriteRank: 7,
    spriteYesterdayRank: '9007199254740993',
    spriteRankReward: {
      exp: '9007199254740995',
      gold: '9007199254740997',
      popularity: '9007199254740999',
    },
  });

  return (
    <div>
      <button
        type="button"
        onClick={() => setRankState({ spriteCount: 4, spriteRank: 0, spriteYesterdayRank: '0', spriteRankReward: null })}
      >
        模拟未上榜
      </button>
      <button
        type="button"
        onClick={() => {
          setAuthRev((v) => v + 1);
          setRankState({ spriteCount: 0, spriteRank: undefined, spriteYesterdayRank: null, spriteRankReward: null });
        }}
      >
        模拟切换授权
      </button>
      <SpriteRankBadge
        spriteCount={rankState.spriteCount}
        spriteRank={rankState.spriteRank}
        spriteYesterdayRank={rankState.spriteYesterdayRank}
        spriteRankReward={rankState.spriteRankReward}
      />
      <RanchBookPanel id={7} authorizationRevision={authRev} loggedIn={true} />
    </div>
  );
}

createRoot(document.getElementById('app')).render(<App />);
`;

const script = await build({
  stdin: { contents: harnessSource, resolveDir: root, loader: 'tsx' },
  bundle: true,
  write: false,
  define: { 'process.env.NODE_ENV': '"production"' },
});

const browser = await chromium.launch({
  executablePath: process.env.CHROMIUM_PATH || undefined,
  headless: true,
});

try {
  const actionsSent = [];
  const errors = [];
  const page = await browser.newPage();
  page.on('pageerror', (err) => errors.push(err.message));

  const syncedSnapshot = {
    ok: true,
    updatedAt: Date.now(),
    metrics: [{ label: '在养动物', value: '3 只' }],
    rows: [
      {
        id: 'atlas-101',
        name: '图鉴 · 金丝猴 (窝-1-1 第一章)',
        col1: '已点亮',
        col2: '收获 6 · 在养 1 · 背包 2',
        status: '绿2/蓝1/红0',
        action: { label: '兑1只', actionId: 'atlas_exchange', payload: { items: [{ itemId: 101, count: 1 }], confirmed: true } },
      },
      {
        id: 'atlas-102',
        name: '图鉴 · 雪豹 (棚-1-2 第二章)',
        col1: '满星',
        col2: '收获 12 · 在养 0 · 背包 0',
        status: '绿3/蓝2/红1',
        action: { label: '兑1只', actionId: 'atlas_exchange', payload: { items: [{ itemId: 102, count: 1 }], confirmed: true } },
      },
    ],
  };

  await page.route('**/*', async (route) => {
    const url = new URL(route.request().url());
    assert.equal(url.origin, 'http://offline.test');
    const path = decodeURIComponent(url.pathname);
    if (path === '/') {
      return route.fulfill({
        contentType: 'text/html',
        body: '<meta charset="utf-8"><main id="app"></main><script src="/app.js"></script>',
      });
    }
    if (path === '/app.js') {
      return route.fulfill({ contentType: 'text/javascript', body: script.outputFiles[0].text });
    }
    if (path === '/api/accounts/7/native/ranch_ext') {
      return route.fulfill({ json: syncedSnapshot });
    }
    if (path === '/api/accounts/7/native/ranch_ext/action') {
      assert.equal(route.request().method(), 'POST');
      const body = route.request().postDataJSON();
      actionsSent.push(body);
      return route.fulfill({
        json: {
          result: {
            ok: true,
            action: body.action,
            actions: 2,
            message: body.action === 'atlas_refresh'
              ? '图鉴已同步：共 2 项 · 绿4/蓝2/红1 · 黄金卡×3'
              : body.action === 'atlas_exchange'
                ? '图鉴兑换成功 ×2'
                : '秒熟 2/2 只（耗罐头×4）',
          },
          snapshot: syncedSnapshot,
        },
      });
    }
    throw new Error(`unexpected request: ${path}`);
  });

  await page.goto('http://offline.test');

  // 1. 验证精灵花园榜位完整回显（含 64 位昨日名次与昨日结算奖励防截断）
  const badge = page.getByTestId('sprite-rank-badge');
  await badge.waitFor();
  assert.match(await page.getByTestId('sprite-current-rank').textContent(), /第 7 名/);
  assert.match(await page.getByTestId('sprite-yesterday-rank').textContent(), /第 9007199254740993 名/);
  assert.match(
    await page.getByTestId('sprite-rank-reward').textContent(),
    /经验 \+9007199254740995 · 金钻 \+9007199254740997 · 人气 \+9007199254740999/,
  );

  // 2. 验证未上榜态
  await page.getByRole('button', { name: '模拟未上榜' }).click();
  assert.match(await page.getByTestId('sprite-current-rank').textContent(), /未上榜/);
  assert.match(await page.getByTestId('sprite-yesterday-rank').textContent(), /未上榜/);
  assert.equal(await page.getByTestId('sprite-rank-reward').count(), 0);

  // 3. 验证图鉴面板同步、批量兑换（显式二次确认）与黄金卡秒熟全部
  await page.getByRole('button', { name: '同步图鉴' }).click();
  await page.getByText('金丝猴').waitFor();
  assert.deepEqual(actionsSent[0], { action: 'atlas_refresh', payload: {} });

  await page.getByLabel('选择金丝猴').check();
  await page.getByLabel('每项数量').fill('2');
  await page.getByRole('button', { name: '兑换选中 ×2' }).click();
  // 未点确认前不得发出 atlas_exchange
  assert.equal(actionsSent.length, 1);
  await page.getByRole('group', { name: '确认图鉴兑换' }).getByRole('button', { name: '确认执行' }).click();
  await page.getByText('图鉴兑换成功 ×2').waitFor();
  assert.deepEqual(actionsSent[1], {
    action: 'atlas_exchange',
    payload: { items: [{ itemId: 101, count: 2 }], confirmed: true },
  });

  await page.getByRole('button', { name: '黄金卡秒熟全部' }).click();
  await page.getByRole('group', { name: '确认黄金卡秒熟' }).getByRole('button', { name: '确认执行' }).click();
  await page.getByText('秒熟 2/2 只（耗罐头×4）').waitFor();
  assert.deepEqual(actionsSent[2], {
    action: 'gold_card_mature',
    payload: { all: true, confirmed: true },
  });

  // 4. 切换授权时清空榜位与图鉴选中/状态
  await page.getByRole('button', { name: '模拟切换授权' }).click();
  assert.match(await page.getByTestId('sprite-current-rank').textContent(), /未同步/);
  assert.equal(await page.getByTestId('sprite-yesterday-rank').count(), 0);
  assert.equal(await page.getByTestId('sprite-rank-reward').count(), 0);
  await page.getByText('暂无牧场图鉴数据').waitFor();

  // 5. 负向违禁词断言：页面 DOM 不得出现插件/番茄/戒版/赞赏码
  const bodyText = await page.locator('body').innerText();
  assert.equal(/插件|番茄|戒版|赞赏码|鲨鱼/.test(bodyText), false, `unexpected forbidden text: ${bodyText}`);
  assert.deepEqual(errors, []);
  console.log('精灵榜位 64 位回显、授权清空与原生牧场图鉴/黄金卡秒熟交互回归通过');
} finally {
  await browser.close();
}
