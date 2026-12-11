import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const { chromium } = createRequire(import.meta.url)(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const bundle = await build({ stdin: {
  contents: `import React from 'react'; import { createRoot } from 'react-dom/client'; import { RanchAnimalTable } from './src/components/RanchAnimalTable';
    const root = createRoot(document.querySelector('main'));
    function View({ revision, now, trainingBusy, stageDay, missingSpecies }) {
      const [absolute, setAbsolute] = React.useState(false);
      const first = { name:'同名羊', level:-1, cId:1501, sId:7, production:'3/6', listHouse:'pe', buyTime:-1, stageDay,
        timing:{at:stageDay === undefined ? 1008 : Math.round((stageDay - 25569) * 86400 - 28800),
          whenDue:'收获期', suffix:'→饥饿→收获期'} };
      const other = { ...first, sId:14, level:12, production:'1/6', buyTime:'9007199254740993',
        timing:{at:1000, whenDue:'生产中'} };
      return <RanchAnimalTable id={7} absolute={absolute} setAbsolute={setAbsolute} status={{ loggedIn:true,
        serverTime:2000000, ranch:{serverTime:now, animalRosterRevision:revision, trainingBusy,
          animals:[first, missingSpecies ? { sId:99, cId:99999, name:'目录外动物', missingSpecies:true } : { sId:99 }, other]} }} />;
    }
    window.renderAnimals = (revision, now, trainingBusy = false, stageDay, missingSpecies = false) =>
      root.render(<View revision={revision} now={now} trainingBusy={trainingBusy} stageDay={stageDay} missingSpecies={missingSpecies} />);
    window.renderAnimals(1, 1000000);`,
  resolveDir: fileURLToPath(new URL('../', import.meta.url)), loader: 'tsx',
}, bundle: true, write: false, define: { 'process.env.NODE_ENV': '"production"' } });

const browser = await chromium.launch({ headless: true, executablePath: process.env.CHROMIUM_PATH });
try {
  const page = await browser.newPage();
  await page.clock.install({ time: new Date('2031-01-01T00:00:00Z') });
  await page.clock.pauseAt(new Date('2031-01-01T00:00:01Z'));
  await page.route('http://offline.test/**', route => route.request().method() === 'POST'
    ? route.fulfill({ json: { ok: true } }) : route.fulfill({ contentType: 'text/html', body: '<main></main>' }));
  await page.goto('http://offline.test/');
  await page.addScriptTag({ content: bundle.outputFiles[0].text });
  await page.getByText('00:00:08→饥饿→收获期', { exact: true }).waitFor();
  assert.deepEqual(await page.locator('thead th').allTextContents(), ['编号','动物名称','等级','生产次数','赶产计时']);
  const rows = page.locator('tbody tr');
  assert.equal(await rows.first().getByRole('button').getAttribute('title'), '棚养动物');
  assert.deepEqual(await rows.nth(1).locator('td').allTextContents(), ['2','空位','','','']);
  assert.equal(await rows.last().locator('td').last().textContent(), '');
  await rows.nth(1).click({ button:'right' });
  assert.equal(await page.getByRole('menu').count(), 0);
  const summer = Date.UTC(1990, 6, 1);
  await page.evaluate(t => window.renderAnimals(7, t, false, 25569 + t / 86400000 + 8 / 24), summer);
  await page.getByLabel('显示成熟时间').check();
  await rows.first().getByText('1990-07-01 08:00:00', {exact:true}).waitFor();
  await page.getByLabel('显示成熟时间').uncheck();
  await page.evaluate(() => window.renderAnimals(8, 1000000));
  await rows.first().getByText('00:00:08→饥饿→收获期', {exact:true}).waitFor();
  await page.getByRole('button', { name:'编号', exact:true }).click();
  assert.deepEqual(await rows.first().locator('td').allTextContents(), ['3','同名羊','12','1/6','生产中']);
  await rows.first().click({ button:'right' });
  const request = page.waitForRequest(req => req.url().endsWith('/api/accounts/7/action'));
  await page.getByText('捐赠', { exact:true }).click();
  assert.deepEqual((await request).postDataJSON(), {
    label:'捐赠', channel:'ranch', targetId:14, cId:1501, buyTime:'9007199254740993', menu:'PastureMenu',
  });
  await page.getByLabel('显示成熟时间').check();
  assert.equal(await rows.first().locator('td').last().textContent(), '1970-01-01 08:16:40');
  assert.equal(await rows.last().locator('td').last().textContent(), '00:00:08→饥饿→收获期');
  await page.getByLabel('显示成熟时间').uncheck();
  await page.evaluate(() => window.renderAnimals(2, 1008000));
  await rows.first().getByText('收获期', {exact:true}).waitFor();
  assert.equal(await rows.last().locator('td').last().textContent(), '');
  assert.deepEqual(await rows.first().locator('td').allTextContents(), ['1','同名羊','未知','3/6','收获期']);
  await page.evaluate(() => window.renderAnimals(3, 1008000, true));
  await rows.first().click({button:'right'});
  assert.equal(await page.getByRole('menuitem', {name:'捐赠刷经验', exact:true}).isDisabled(), true);
  assert.equal(await page.getByRole('menuitem', {name:'捐赠', exact:true}).isEnabled(), true);
  const midnight = ((45000 - 25569) * 86400 - 28800) * 1000;
  await page.evaluate(t => window.renderAnimals(4, t, false, 45001.25), midnight);
  await rows.first().getByText('30:00:00→饥饿→收获期', {exact:true}).waitFor();
  await page.evaluate(t => window.renderAnimals(5, t + 1000, false, 45000 + 7 / 86400), midnight);
  await rows.first().getByText('00:00:05→饥饿→收获期', {exact:true}).waitFor();
  await page.evaluate(() => window.renderAnimals(6, 1000000, false, undefined, true));
  await rows.nth(2).waitFor({state:'detached'});
  assert.deepEqual(await rows.last().locator('td').allTextContents(), ['2','','','','']);
  await rows.last().click({button:'right'});
  assert.equal(await page.getByRole('menu').count(), 0);
  console.log('普通动物排序、同名个体的菜单目标、空行与计时显示通过');
} finally {
  await browser.close();
}
