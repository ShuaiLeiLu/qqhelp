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
      import { OptionFormPanel } from './src/components/OptionFormPanel';
      function Settings() {
        const [options, setOptions] = React.useState(window.initial);
        return <OptionFormPanel id={7} domain="farm" scope="2.0" initialTab="Activities"
          options={options} onSaved={setOptions} />;
      }
      createRoot(document.querySelector('main')).render(<Settings />);`,
    loader: 'tsx',
    resolveDir: fileURLToPath(new URL('../', import.meta.url)),
  },
  bundle: true,
  write: false,
  define: { 'process.env.NODE_ENV': '"production"' },
});

const options = {
  farm: {
    actFarmPassportFinal: false,
    actFarmPassportMasterFinal: false,
    actMinePassportFinal: true,
    actMinePassportMasterFinal: true,
  },
  ranch: {},
  global: {},
};

const browser = await chromium.launch({
  executablePath: process.env.CHROMIUM_PATH,
  headless: true,
});

try {
  const page = await browser.newPage();
  const writes = [];
  const unexpected = [];

  await page.route('**/*', async (route) => {
    const req = route.request();
    const url = new URL(req.url());
    assert.equal(url.origin, 'http://activities-passport.fixture');
    if (url.pathname === '/') {
      return route.fulfill({
        contentType: 'text/html',
        body:
          '<meta charset="utf-8"><main></main><script>window.initial=' +
          JSON.stringify(options) +
          '</script><script src="/app.js"></script>',
      });
    }
    if (url.pathname === '/app.js') {
      return route.fulfill({ contentType: 'text/javascript', body: bundle.outputFiles[0].text });
    }
    if (url.pathname === '/api/accounts/7/options' && req.method() === 'PUT') {
      const change = req.postDataJSON();
      writes.push(change);
      Object.assign(options.farm, change.farm);
      return route.fulfill({ json: { options } });
    }
    unexpected.push(`${req.method()} ${url.pathname}`);
    return route.abort();
  });

  await page.goto('http://activities-passport.fixture/');
  for (const [domain, key, original] of [
    ['农场', 'actFarmPassportMasterFinal', false],
    ['矿山', 'actMinePassportMasterFinal', true],
  ]) {
    const tab = page.getByRole('tab', { name: `${domain}专项`, exact: true });
    const normal = page.getByRole('switch', { name: `${domain}通行证：领取普通最终礼包` });
    const master = page.getByRole('switch', { name: `${domain}通行证：领取进阶最终礼包` });
    await tab.click();
    assert.equal(await normal.isChecked(), original);
    assert.equal(await master.isChecked(), original);
    const before = writes.length;
    await master.click();
    assert.equal(writes.length, before);
    await page.getByRole('button', { name: '保存设置', exact: true }).click();
    await page.getByText('农场设置已保存', { exact: true }).waitFor();
    assert.deepEqual(writes.slice(before), [{ farm: { [key]: !original } }]);
    await page.reload();
    await tab.click();
    assert.equal(await normal.isChecked(), original);
    assert.equal(await master.isChecked(), !original);
  }
  assert.deepEqual(unexpected, []);
  console.log('原生通行证分项保存、重开回归通过');
} finally {
  await browser.close();
}
