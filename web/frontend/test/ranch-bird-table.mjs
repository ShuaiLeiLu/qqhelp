import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const { chromium } = createRequire(import.meta.url)(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const bundle = await build({ stdin: {
  contents: `import React from 'react'; import { createRoot } from 'react-dom/client'; import { System20View } from './src/components/System20View';
    const root = createRoot(document.querySelector('main'));
    function View(props) { return <System20View {...props} ranchTimeMode={React.useState(false)} />; }
    window.applied = [];
    window.saved = [];
    window.renderBirds = (revision, clock = 1000000, slots = [1,3], auth = 1, deadline = 1061500, readyDay) => root.render(<View id={7} options={{farm:{}, ranch:{}}}
      onStatusUpdate={next => window.applied.push(next.authorizationRevision)}
      onSavedOptions={next => window.saved.push(next.ranch.spriteGoldTree)}
      status={{serverTime:clock, loggedIn:true, authorizationRevision:auth, farm:{}, ranch:{research:[
        {slot:'#17',house:'wo',animalName:'原名',level:-1,readyAt:deadline,readyDay,state:'科研中'},
        {slot:'#17',house:'wo',animalName:'空闲',level:null,state:'未科研'},
        {slot:'#98',house:'pe',animalName:'棚动物',level:3,readyAt:clock,state:'可收获'}
      ], highAnimals:[
        {aid:2,index:2,name:'动物甲',stars:1,levelText:'★☆☆',feedStock:9,readyAt:deadline,readyDay,status:'饲养中'},
        {aid:1,index:5,name:'动物乙',stars:3,levelText:'★★★',feedStock:10,status:'待饲养'}
      ], birdRosterRevision:revision, birdTree:{emptySlots:[2]}, birds:slots.map(slot => ({
        slot, id:6, name:slot === 5 ? '' : '同名鸟', lv:slot === 5 ? 0 : 3,
        rank:slot === 5 ? 0 : slot === 1 ? 3 : 4, status:slot === 1 ? '觅食中' : '栖息中',
        readyAt:slot === 1 ? 1000000 : deadline,
        assisted:slot === 4, upgrade:{affordable:slot !== 1, gold:slot === 3 ? -20 : 40, feathers:2}
      }))}}} />); window.renderBirds(1);`,
  resolveDir: fileURLToPath(new URL('../', import.meta.url)), loader: 'tsx',
}, bundle: true, write: false, define: { 'process.env.NODE_ENV': '"production"' } });
const browser = await chromium.launch({ headless: true, executablePath: process.env.CHROMIUM_PATH });
try {
  const page = await browser.newPage();
  await page.clock.install({ time: new Date('2031-01-01T00:00:00Z') });
  await page.clock.pauseAt(new Date('2031-01-01T00:00:01Z'));
  await page.route('http://offline.test/**', route => route.request().method() === 'POST'
    ? route.fulfill({ json: { ok: true } })
    : route.fulfill({ contentType: 'text/html', body: '<main></main>' }));
  await page.goto('http://offline.test/');
  await page.addScriptTag({ content: bundle.outputFiles[0].text });
  await page.getByText('牧场 2.0', { exact: true }).click();
  const research = page.locator('table').filter({has:page.getByText('科研计时', {exact:true})});
  assert.deepEqual(await research.locator('th').allTextContents(), ['编号','动物名称','等级','科研计时']);
  assert.deepEqual(await research.locator('tbody td').allTextContents(),
    ['1','原名','未知','00:01:01','2','空位','','','3','棚动物','3','科研完毕']);
  const midnight = ((45000 - 25569) * 86400 - 28800) * 1000;
  const setBoundary = () => page.evaluate(t => window.renderBirds(1, t + 1000, [1,3], 1, t + 7000), midnight);
  const resetClock = () => page.evaluate(() => window.renderBirds(1));
  await setBoundary();
  await research.getByText('00:00:05', {exact:true}).waitFor();
  const setServerBoundary = () => page.evaluate(t => {
    const utcDay = 44999 + (16 * 3600 + 7) / 86400;
    window.renderBirds(1, t + 1000, [1,3], 1, t + 7000, utcDay + 1 / 3);
  }, midnight);
  await setServerBoundary();
  await research.getByText('00:00:06', {exact:true}).waitFor();
  await resetClock();
  await research.getByRole('button', {name:'编号',exact:true}).click();
  assert.equal(await research.locator('tbody tr').first().locator('td').first().textContent(), '3');
  await page.getByLabel('显示成熟时间').check();
  assert.equal(await research.locator('tbody tr').last().locator('td').last().textContent(), '1970-01-01 08:17:41');
  await page.getByText('饲养大厅', { exact: true }).last().click();
  const hall = page.locator('table').filter({has:page.getByText('收获倒计时', {exact:true})});
  assert.deepEqual(await hall.locator('tbody tr').first().locator('td').allTextContents(), ['1','动物甲','★☆☆','9','1970-01-01 08:17:41']);
  await page.getByLabel('显示成熟时间').uncheck();
  await hall.getByRole('button', {name:'饲料',exact:true}).click();
  assert.deepEqual(await hall.locator('tbody tr').first().locator('td').allTextContents(), ['2','动物乙','★★★','10','空闲']);
  assert.equal(await hall.locator('tbody tr').last().locator('td').last().textContent(), '00:01:01');
  await setBoundary();
  await hall.getByText('00:00:05', {exact:true}).waitFor();
  await setServerBoundary();
  await hall.getByText('00:00:06', {exact:true}).waitFor();
  await resetClock();
  await page.getByLabel('显示成熟时间').check();
  await page.getByText('栖息大树', { exact: true }).last().click();
  assert.equal(await page.getByLabel('显示成熟时间').isChecked(), true);
  await page.getByLabel('显示成熟时间').uncheck();
  const table = page.locator('table').filter({ has: page.getByText('飞鸟名称', { exact: true }) });
  assert.deepEqual(await table.locator('th').allTextContents(), ['编号', '飞鸟名称', '等级', '倒计时']);
  const empty = table.locator('tbody tr').nth(1);
  assert.deepEqual(await empty.locator('td').allTextContents(), ['2', '', '', '']);
  await empty.locator('td').first().click({ button: 'right' });
  assert.equal(await page.getByRole('menu').count(), 0);
  await table.getByRole('button', { name: '等级', exact: true }).click();
  const row = table.locator('tbody tr').first();
  assert.deepEqual(await row.locator('td').allTextContents(), ['3', '同名鸟', '[S](3级)', '00:01:01(休息中)']);
  await setBoundary();
  await row.getByText('00:00:05(休息中)', {exact:true}).waitFor();
  await resetClock();
  assert.equal(await table.locator('tbody tr').filter({has:page.getByRole('button', {name:'飞鸟操作菜单 · 1 同名鸟'})}).locator('td').last().innerText(), '可收获');
  await page.getByLabel('显示成熟时间').check();
  assert.equal(await row.locator('td').last().innerText(), '1970-01-01 08:17:41');
  await page.getByLabel('显示成熟时间').uncheck();
  await page.evaluate(() => window.renderBirds(1, 1061500));
  await row.getByText('空闲', { exact: true }).waitFor();
  await row.getByRole('button').click({ button: 'right' });
  assert.equal(await page.getByRole('menuitem').textContent(), '升级该飞鸟需要：飞鸟神羽×2 金钻×-20');
  const submitted = [];
  page.on('request', req => { if (req.url().endsWith('/api/accounts/7/action')) submitted.push(req); });
  await page.evaluate(() => window.renderBirds(1, 1061500, [1,3], 2));
  await page.getByRole('menuitem').waitFor({state:'detached',timeout:3000});
  assert.equal(submitted.length, 0);
  const release = Promise.withResolvers();
  let sequence = 0;
  await page.route('**/api/accounts/7/action', async route => {
    const auth = ++sequence === 1 ? 2 : 3;
    if (auth === 2) await release.promise;
    await route.fulfill({json:{ok:true, message:`授权${auth}的升级回执`,status:{accountId:7,authorizationRevision:auth}}});
  });
  const request = page.waitForRequest(req => req.url().endsWith('/api/accounts/7/action'));
  await table.getByRole('button', {name:'飞鸟操作菜单 · 3 同名鸟'}).click({button:'right'});
  await page.getByRole('menuitem').click();
  assert.deepEqual((await request).postDataJSON(), { label:'升级飞鸟', channel:'ranch', targetId:6, birdSlot:3, menu:'BirdMenu' });
  await page.evaluate(() => window.renderBirds(1, 1061500, [1,3], 3));
  await table.getByRole('button', {name:'飞鸟操作菜单 · 3 同名鸟'}).click({button:'right'});
  const oldResponse = page.waitForResponse(res => res.url().endsWith('/api/accounts/7/action'));
  release.resolve();
  await (await oldResponse).finished();
  await page.getByRole('menuitem').click();
  await page.waitForFunction(() => window.applied.includes(3));
  assert.deepEqual(await page.evaluate(() => window.applied), [3]);
  assert.equal(await page.getByText('授权2的升级回执', {exact:true}).count(), 0);
  await page.evaluate(() => window.renderBirds(2));
  await row.getByRole('button', { name: '飞鸟操作菜单 · 1 同名鸟', exact: true }).waitFor();
  await row.getByRole('button').click();
  assert.equal(await page.getByRole('menuitem').textContent(), '升级该飞鸟需要：飞鸟神羽×2 金钻×40');
  assert.equal(await page.getByRole('menuitem').isDisabled(), true);
  await page.keyboard.press('Escape');
  await page.evaluate(() => window.renderBirds(3, 1000000, [1,3,4,5]));
  const unnamed = table.getByRole('row').filter({has:page.getByRole('button', {name:'飞鸟操作菜单 · 5', exact:true})});
  await unnamed.waitFor();
  assert.deepEqual((await unnamed.locator('td').allTextContents()).slice(0, 3), ['5', '', '[](0级)']);
  const assisted = table.getByRole('row').filter({has:page.getByRole('button', {name:'飞鸟操作菜单 · 4 同名鸟'})});
  assert.equal(await assisted.locator('td').nth(1).textContent(), '同名鸟');
  await table.getByRole('button', { name:'飞鸟操作菜单 · 4 同名鸟' }).click({ button:'right' });
  assert.equal(await page.getByRole('menuitem').textContent(), '无法升级好友协助的飞鸟');
  assert.equal(await page.getByRole('menuitem').isDisabled(), true);
  await page.keyboard.press('Escape');
  await page.evaluate(() => window.renderBirds(3, 1000000, []));
  await row.getByText('2', { exact: true }).waitFor();
  assert.deepEqual(await table.locator('tbody td').allTextContents(), ['2', '', '', '']);
  await page.getByRole('tab', {name:'精灵花园', exact:true}).click();
  const toggle = page.getByTitle('已暂停，点击恢复自动托管');
  const oldSave = Promise.withResolvers();
  let writes = 0;
  await page.route('**/api/accounts/7/options', async route => {
    assert.deepEqual(route.request().postDataJSON(), {ranch:{spriteGoldTree:true,spriteLordDailyGift:true,spritePerformHome:true}});
    const old = ++writes === 1;
    if (old) await oldSave.promise;
    await route.fulfill({json:{options:{ranch:{spriteGoldTree:!old}}}});
  });
  const sent = page.waitForRequest(req => req.method() === 'PUT');
  const oldToggle = await toggle.elementHandle();
  await toggle.click();
  await sent;
  await page.evaluate(() => window.renderBirds(4, 1000000, [], 4));
  await page.waitForFunction(node => !node.isConnected, oldToggle, {timeout:3000});
  const completed = page.waitForResponse(res => res.request().method() === 'PUT');
  oldSave.resolve();
  await (await completed).finished();
  await toggle.click();
  await page.waitForFunction(() => window.saved.includes(true));
  assert.deepEqual(await page.evaluate(() => window.saved), [true]);
  console.log('飞鸟四列、等级排序、右键选中栏位和首页重建验证通过');
} finally {
  await browser.close();
}
