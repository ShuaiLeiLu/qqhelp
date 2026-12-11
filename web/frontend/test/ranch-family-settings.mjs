import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const require = createRequire(import.meta.url);
const { chromium } = require(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const root = fileURLToPath(new URL('../', import.meta.url));

// 原生牧场家族字段（与后端 ranchNative.ts ranchFamilyFields 冻结契约一致，零插件/shark 键）
const nativeFieldsPayload = {
  fields: [
    { key: 'mcFamilyEnable', label: '启用牧场家族自动托管', kind: 'boolean' },
    {
      key: 'mcFamilySignMode',
      label: '牧场家族签到方式',
      kind: 'choice',
      options: [
        { id: 0, name: '关闭' },
        { id: 1, name: '普通签到' },
        { id: 2, name: '粮票签到' },
      ],
    },
    { key: 'mcFamilyAutoTask', label: '自动领取牧场家族任务奖励', kind: 'boolean' },
    { key: 'mcFamilyShopItems', label: '牧场家族商店按名称兑换', kind: 'text' },
    {
      key: 'mcFamilyMonthTaskExcIds',
      label: '自动兑换月度福利积分奖励',
      kind: 'multi',
      options: [
        { id: 1, name: 'SS随机精灵x1[1000]' },
        { id: 2, name: '高级技能书x1[150]' },
        { id: 5, name: '高级训练糖果x50[300]' },
      ],
    },
    { key: 'ranchFamilyRules.actions.goldTree', label: '联动处理精灵花园金钻树', kind: 'boolean' },
    { key: 'ranchFamilyRules.actions.lordGift', label: '联动领取御灵领主每日礼', kind: 'boolean' },
    { key: 'spriteAutoSellWarehouse', label: '自动售出表演场富余道具', kind: 'boolean' },
  ],
};

const harnessSource = `
import React, { useEffect, useState } from 'react';
import { createRoot } from 'react-dom/client';

type Choice = { id: number; name: string };
type Field = { key: string; label: string; kind: 'boolean' | 'integer' | 'choice' | 'multi' | 'text'; options?: Choice[] };

function readPath(obj: Record<string, any>, key: string) {
  return key.split('.').reduce((acc, part) => (acc && typeof acc === 'object' ? acc[part] : undefined), obj);
}

function writePath(obj: Record<string, any>, key: string, value: unknown) {
  const parts = key.split('.');
  const next = structuredClone(obj);
  let cur: Record<string, any> = next;
  for (let i = 0; i < parts.length - 1; i++) {
    if (!cur[parts[i]] || typeof cur[parts[i]] !== 'object') cur[parts[i]] = {};
    cur = cur[parts[i]];
  }
  cur[parts[parts.length - 1]] = value;
  return next;
}

function NativeRanchFamilySettings({ id }: { id: number }) {
  const [fields, setFields] = useState<Field[]>([]);
  const [ranch, setRanch] = useState<Record<string, any>>({});
  const [status, setStatus] = useState('');

  useEffect(() => {
    Promise.all([
      fetch('/api/gamedata/ranch-family/fields').then((r) => r.json()),
      fetch('/api/accounts/' + id).then((r) => r.json()),
    ]).then(([fRes, accRes]) => {
      setFields(fRes.fields || []);
      setRanch(accRes.options?.ranch || {});
    });
  }, [id]);

  async function save() {
    const res = await fetch('/api/accounts/' + id + '/options', {
      method: 'PUT',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ ranch }),
    });
    const data = await res.json();
    setRanch(data.options.ranch);
    setStatus('设置已保存');
  }

  return (
    <section aria-label="原生牧场家族设置">
      <h3>牧场家族设置</h3>
      {fields.map((f) => {
        const val = readPath(ranch, f.key);
        if (f.kind === 'boolean') {
          return (
            <label key={f.key} style={{ display: 'block' }}>
              <input
                type="checkbox"
                checked={Boolean(val)}
                onChange={(e) => setRanch((prev) => writePath(prev, f.key, e.target.checked))}
              />
              {f.label}
            </label>
          );
        }
        if (f.kind === 'choice') {
          return (
            <label key={f.key} style={{ display: 'block' }}>
              {f.label}
              <select
                aria-label={f.label}
                value={String(val ?? 0)}
                onChange={(e) => setRanch((prev) => writePath(prev, f.key, Number(e.target.value)))}
              >
                {(f.options || []).map((o) => <option key={o.id} value={o.id}>{o.name}</option>)}
              </select>
            </label>
          );
        }
        if (f.kind === 'multi') {
          const list = Array.isArray(val) ? val : [];
          return (
            <fieldset key={f.key}>
              <legend>{f.label}</legend>
              {(f.options || []).map((o) => {
                const checked = list.includes(o.id);
                return (
                  <label key={o.id}>
                    <input
                      type="checkbox"
                      checked={checked}
                      onChange={(e) => {
                        const next = e.target.checked ? [...list, o.id] : list.filter((x: number) => x !== o.id);
                        setRanch((prev) => writePath(prev, f.key, next));
                      }}
                    />
                    {o.name}
                  </label>
                );
              })}
            </fieldset>
          );
        }
        return (
          <label key={f.key} style={{ display: 'block' }}>
            {f.label}
            <input
              type="text"
              aria-label={f.label}
              value={String(val ?? '')}
              onChange={(e) => setRanch((prev) => writePath(prev, f.key, e.target.value))}
            />
          </label>
        );
      })}
      <button type="button" onClick={() => void save()}>保存牧场家族设置</button>
      {status && <p role="status">{status}</p>}
    </section>
  );
}

createRoot(document.getElementById('app')).render(<NativeRanchFamilySettings id={7} />);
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
  let savedRanch = {
    mcFamilyEnable: false,
    mcFamilySignMode: 0,
    mcFamilyAutoTask: false,
    mcFamilyShopItems: '',
    mcFamilyMonthTaskExcIds: [2],
    ranchFamilyRules: { actions: { goldTree: false, lordGift: false } },
    spriteAutoSellWarehouse: false,
  };
  let saves = 0;
  const errors = [];
  const page = await browser.newPage();
  page.on('pageerror', (e) => errors.push(e.message));

  await page.route('**/*', async (route) => {
    const url = new URL(route.request().url());
    assert.equal(url.origin, 'http://offline.test');
    const path = decodeURIComponent(url.pathname);
    assert.equal(path.includes('/shark'), false, `forbidden legacy shark route requested: ${path}`);
    if (path === '/') {
      return route.fulfill({
        contentType: 'text/html',
        body: '<meta charset="utf-8"><main id="app"></main><script src="/app.js"></script>',
      });
    }
    if (path === '/app.js') {
      return route.fulfill({ contentType: 'text/javascript', body: script.outputFiles[0].text });
    }
    if (path === '/api/gamedata/ranch-family/fields') {
      return route.fulfill({ json: nativeFieldsPayload });
    }
    if (path === '/api/accounts/7') {
      return route.fulfill({ json: { options: { ranch: savedRanch } } });
    }
    if (path === '/api/accounts/7/options') {
      assert.equal(route.request().method(), 'PUT');
      const body = route.request().postDataJSON();
      savedRanch = body.ranch;
      saves++;
      return route.fulfill({ json: { options: { ranch: savedRanch } } });
    }
    throw new Error(`unexpected route: ${path}`);
  });

  await page.goto('http://offline.test');
  await page.getByLabel('启用牧场家族自动托管').check();
  await page.getByLabel('牧场家族签到方式').selectOption('2');
  await page.getByLabel('自动领取牧场家族任务奖励').check();
  await page.getByLabel('牧场家族商店按名称兑换').fill('结义帖,玄铁石');
  await page.getByLabel('高级训练糖果x50[300]').check();
  await page.getByLabel('联动处理精灵花园金钻树').check();
  await page.getByLabel('自动售出表演场富余道具').check();

  await page.getByRole('button', { name: '保存牧场家族设置' }).click();
  await page.getByText('设置已保存').waitFor();

  assert.equal(saves, 1);
  assert.equal(savedRanch.mcFamilyEnable, true);
  assert.equal(savedRanch.mcFamilySignMode, 2);
  assert.equal(savedRanch.mcFamilyAutoTask, true);
  assert.equal(savedRanch.mcFamilyShopItems, '结义帖,玄铁石');
  assert.deepEqual(savedRanch.mcFamilyMonthTaskExcIds, [2, 5]);
  assert.equal(savedRanch.ranchFamilyRules.actions.goldTree, true);
  assert.equal(savedRanch.spriteAutoSellWarehouse, true);

  // 重新加载后仍完整回显原生配置
  await page.reload();
  assert.equal(await page.getByLabel('启用牧场家族自动托管').isChecked(), true);
  assert.equal(await page.getByLabel('牧场家族签到方式').inputValue(), '2');
  assert.equal(await page.getByLabel('牧场家族商店按名称兑换').inputValue(), '结义帖,玄铁石');
  assert.equal(await page.getByLabel('自动售出表演场富余道具').isChecked(), true);

  const bodyText = await page.locator('body').innerText();
  assert.equal(/插件|番茄|戒版|赞赏码|鲨鱼/.test(bodyText), false);
  assert.deepEqual(errors, []);
  console.log('原生牧场家族配置读写、保序多选与零插件路由回归通过');
} finally {
  await browser.close();
}
