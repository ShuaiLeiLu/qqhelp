import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const { chromium } = createRequire(import.meta.url)(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const bundle = await build({
  stdin: {
    resolveDir: fileURLToPath(new URL('../', import.meta.url)), loader: 'tsx',
    contents: `import React from 'react';
      import { createRoot } from 'react-dom/client';
      import { System20View } from './src/components/System20View';
      const heroes = Array.from({ length: 22 }, (_, row) => ({
        index: 41, heroId: 7, name: '守卫', level: 30, attack: 100 + row,
        defend: 200, physical: 300, leftPhysical: 250, attackCanAdd: 5, defendCanAdd: 10, physicalCanAdd: 12,
      }));
      function App() {
        return <System20View id={7} options={{farm:{}, ranch:{}}} ranchTimeMode={React.useState(false)}
          status={{serverTime:0, loggedIn:true, farm:{magicPool:{heroes}}, ranch:{}}} />;
      }
      createRoot(document.querySelector('main')).render(<App/>);`,
  },
  bundle: true, write: false, define: { 'process.env.NODE_ENV': '"production"' },
});
const browser = await chromium.launch({ headless: true, executablePath: process.env.CHROMIUM_PATH });
try {
  const page = await browser.newPage();
  page.setDefaultTimeout(5000);
  await page.route('**/*', route => {
    const path = new URL(route.request().url()).pathname;
    if (path === '/') return route.fulfill({ contentType: 'text/html', body: '<main></main>' });
    if (path === '/api/accounts/7/action') return route.fulfill({ json: { ok: true } });
    return route.abort();
  });
  await page.goto('http://offline.test/');
  await page.addScriptTag({ content: bundle.outputFiles[0].text });
  await page.getByText('魔法池', { exact: true }).click();
  await page.getByText('守卫', { exact: true }).click();
  await page.getByRole('button', { name: '下一页' }).click();
  const rows = page.locator('tr').filter({ has: page.getByLabel('守卫洗练菜单') });
  assert.equal(await rows.count(), 2);
  for (const [row, label] of ['洗练到任意一项为0', '把所有项都洗到0'].entries()) {
    if (row === 0) await rows.nth(row).click({ button: 'right' });
    else await rows.nth(row).getByLabel('守卫洗练菜单').click();
    const posted = page.waitForRequest(req => req.url().endsWith('/api/accounts/7/action'));
    await page.getByRole('menuitem', { name: label }).click();
    assert.deepEqual((await posted).postDataJSON(), {
      label, channel: 'farm', targetId: 41, heroId: 7, heroRow: 20 + row, menu: 'MagicPoolMenu',
    });
  }
} finally {
  await browser.close();
}
