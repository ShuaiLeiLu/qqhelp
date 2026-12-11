import assert from 'node:assert/strict';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const entry = `
import React from 'react';
import { createRoot } from 'react-dom/client';
import { NativeModulePanel } from './src/components/NativeModulePanel';
const root = createRoot(document.querySelector('main'));
window.mountLingbao = (id = 7) => root.render(
  <NativeModulePanel
    id={id}
    module="lingbao"
    title="灵宝系统"
    quickActions={[{ label: '一键整理', actionId: 'organize' }]}
  />,
);
window.unmountLingbao = () => root.render(null);
`;

export async function comparePanelClocks(browser) {
  const script = await build({
    stdin: {
      contents: entry,
      loader: 'tsx',
      resolveDir: fileURLToPath(new URL('../', import.meta.url)),
    },
    bundle: true,
    write: false,
    define: { 'process.env.NODE_ENV': '"production"' },
  });
  const page = await browser.newPage();
  try {
    await page.setContent('<main></main>');
    await page.evaluate(() => {
      window.calls = [];
      let releaseFirst;
      window.firstReadGate = new Promise((resolve) => { releaseFirst = resolve; });
      window.releaseFirstRead = () => releaseFirst();
      window.fetch = async (url, init) => {
        window.calls.push([init?.method || 'GET', url]);
        if (url.includes('/accounts/7/native/lingbao') && !url.endsWith('/action')) {
          await window.firstReadGate;
          return Response.json({
            ok: true,
            module: 'lingbao',
            updatedAt: Date.now(),
            metrics: [{ label: '金/紫/蓝灵宝(未穿)', value: '9 / 8 / 7' }],
            rows: [],
            columns: ['灵宝', '等级/战力', '属性/锁态', '状态'],
          });
        }
        if (url.includes('/accounts/9/native/lingbao')) {
          return Response.json({
            ok: true,
            module: 'lingbao',
            updatedAt: Date.now(),
            metrics: [{ label: '金/紫/蓝灵宝(未穿)', value: '2 / 1 / 0' }],
            rows: [],
            columns: ['灵宝', '等级/战力', '属性/锁态', '状态'],
          });
        }
        throw new Error(`unexpected ${url}`);
      };
    });
    await page.addScriptTag({ content: script.outputFiles[0].text });
    await page.evaluate(() => window.mountLingbao(7));
    // Switch account before account 7's slow snapshot resolves
    await page.evaluate(() => window.mountLingbao(9));
    await page.getByText('2 / 1 / 0').waitFor();
    await page.evaluate(() => window.releaseFirstRead());
    await page.waitForTimeout(50);
    // Late response from account 7 must NOT overwrite account 9
    assert.equal(await page.getByText('9 / 8 / 7').count(), 0);
    assert.equal(await page.getByText('2 / 1 / 0').count(), 1);
    console.log('原生灵宝面板切号防竞态验证通过');
  } finally {
    await page.close();
  }
}
