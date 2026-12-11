import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const { chromium } = createRequire(import.meta.url)(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const bundle = await build({ stdin: {
  contents: `import React from 'react'; import {createRoot} from 'react-dom/client';
    import {MainWorkspace} from './src/components/MainWorkspace';
    import {System20View} from './src/components/System20View';
    import {createStorageWindows} from './src/components/StorageView';
    const root = createRoot(document.querySelector('main'));
    const storageWindows = createStorageWindows();
    window.appliedRevisions = [];
    function View({gold, revision, friends, ranchTime, purchaseStopWarning}) {
      const value = Number(gold);
      const status = {serverTime: 1800000000000, loggedIn:true, authorizationRevision:revision, farm:{lands:[],friends:[]},
        ranch:{serverTime:ranchTime,animals:[{sId:7,cId:31,buyTime:123,name:'同栏羊',level:1,nextStageLabel:'成长期'}],friends,birds:[],research:[],highAnimals:[],hunter:gold === null ? '' : '猎人甲',purchaseStopWarning,
          today:{harvestExp:Number('9223372036854775807'),helpExp:1,harvestMoney:value,otherMoney:0,
            exact:{harvestExp:'9223372036854775807',harvestMoney:gold ?? '0'}},
          wage:value,goldDiamond:gold === null ? undefined : value,goldDiamondExact:Number.isSafeInteger(value)?undefined:gold}};
      const props = {id:7,options:{farm:{},ranch:{}},status,ranchTimeMode:React.useState(false),
        onStatusUpdate: result => window.appliedRevisions.push(result.authorizationRevision)};
      return <><MainWorkspace {...props} tab="MC" storageWindows={storageWindows} visible/><System20View {...props}/></>;
    }
    window.renderBalance = (gold, revision = 1, friends = [], ranchTime, purchaseStopWarning) =>
      root.render(<View gold={gold} revision={revision} friends={friends} ranchTime={ranchTime} purchaseStopWarning={purchaseStopWarning}/>);`,
  resolveDir: fileURLToPath(new URL('../', import.meta.url)), loader: 'tsx',
}, bundle: true, write: false, define: { 'process.env.NODE_ENV': '"production"' } });

const browser = await chromium.launch({ executablePath: process.env.CHROMIUM_PATH, headless: true });
try {
  const page = await browser.newPage();
  page.on('pageerror', error => console.error(error.message));
  await page.route('**/*', route => route.request().url() === 'http://offline.test/'
    ? route.fulfill({ contentType: 'text/html', body: '<main></main>' }) : route.abort());
  await page.goto('http://offline.test/');
  await page.addScriptTag({content:bundle.outputFiles[0].text});
  await page.evaluate(() => window.renderBalance('9007199254740993'));
  await page.getByText('9,223,372,036,854,775,807+1', {exact:true}).waitFor();
  await page.getByText('9,007,199,254,740,993+0', {exact:true}).waitFor();
  await page.getByText('牧场 2.0', {exact:true}).click();
  for (const [value, formatted] of [['9007199254740993', '9,007,199,254,740,993'], ['42', '42'], ['0', '0']]) {
    await page.evaluate(gold => window.renderBalance(gold), value);
    const balance = page.getByTitle(formatted + ' · 猎人甲', {exact:true});
    await balance.nth(1).waitFor({timeout:5000});
    assert.equal(await balance.count(), 2);
  }
  await page.evaluate(() => window.renderBalance(null));
  const cleared = page.getByTitle('0 · —', {exact:true});
  await cleared.nth(1).waitFor({timeout:5000});
  assert.equal(await cleared.count(), 2);
  const animal = page.getByRole('row').filter({hasText:'同栏羊'}).first();
  const donate = page.getByRole('menuitem', {name:'捐赠', exact:true});
  await animal.click({button:'right'});
  await donate.waitFor();
  await page.evaluate(() => window.renderBalance('42', 2));
  await donate.waitFor({state:'detached'});
  const pending = Promise.withResolvers();
  const arrived = Promise.withResolvers();
  let requests = 0;
  await page.route('**/api/accounts/7/action', async route => {
    const revision = ++requests === 1 ? 2 : 3;
    if (revision === 2) { arrived.resolve(); await pending.promise; }
    await route.fulfill({json:{ok:true,status:{accountId:7,authorizationRevision:revision}}});
  });
  await animal.click({button:'right'});
  await donate.click();
  await arrived.promise;
  await page.evaluate(() => window.renderBalance('0', 3));
  await page.getByTitle('0 · 猎人甲', {exact:true}).first().waitFor();
  pending.resolve();
  await animal.click({button:'right'});
  await donate.click();
  await page.waitForFunction(() => window.appliedRevisions.includes(3));
  assert.deepEqual(await page.evaluate(() => window.appliedRevisions), [3]);
  assert.equal(requests, 2);
  await page.clock.install({time: new Date('2027-01-01T00:00:00Z')});
  await page.clock.pauseAt(new Date('2027-01-01T00:01:00Z'));
  await page.evaluate(() => {
    const timing = at => ({ at, whenDue: '成长期→饥饿', suffix: '→饥饿' });
    window.renderBalance('0', 3, [
      { uid: '82000000000000009', qq: 0, exactQq: '9007199254740993', nick: '纪元好友', timing: timing(0) },
      { uid: '2', nick: '纪元前好友', timing: timing(-1) },
      { uid: '3', nick: '无摘要好友' },
      { uid: '4', nick: '待回访好友', timing: timing(1800000002) },
      { uid: '5', nick: '阶段覆盖', timing: { at: 1, whenDue: '收获期', baseStageLabel: '待产期' } },
      { uid: '6', nick: '阶段未知', timing: { at: 1, whenDue: '=', suffix: '→饥饿', baseStageLabel: null } },
    ].map((row, i) => ({ ...row, position: i + 1, level: 1 })));
  });
  await page.getByText('牧场好友', { exact: true }).first().click();
  const friendRows = page.locator('table.mac-friend-table--ranch tbody tr');
  const times = friendRows.locator('td:nth-child(5)');
  await times.nth(3).waitFor();
  assert.deepEqual(await times.allTextContents(), ['成长期→饥饿', '成长期→饥饿', '=', '00:00:02→饥饿', '收获期', '待产期→饥饿']);
  const search = page.getByPlaceholder('搜索 QQ 号码或好友昵称…');
  await search.fill('阶段未知');
  assert.deepEqual(await times.allTextContents(), ['成长期→饥饿']);
  await search.fill('纪元');
  assert.deepEqual(await times.allTextContents(), ['成长期→饥饿', '成长期→饥饿']);
  await search.fill('9007199254740993');
  assert.deepEqual(await times.allTextContents(), ['成长期→饥饿']);
  await search.fill('');
  await page.clock.runFor(3000);
  assert.equal(await times.nth(3).textContent(), '成长期→饥饿');
  const midnight = ((45000 - 25569) * 86400 - 28800) * 1000;
  const boundaryFriend = { uid: '7', position: 1, level: 1, nick: '日期边界',
    timing: { at: midnight / 1000 + 7, stageDay: 45000 + 7 / 86400, whenDue: '成长期→饥饿', suffix: '→饥饿' } };
  for (const [offset, expected] of [[1000, '00:00:05→饥饿'], [7000, '成长期→饥饿']]) {
    await page.evaluate(([friend, time]) => window.renderBalance('0', 3, [friend], time), [boundaryFriend, midnight + offset]);
    await times.filter({ hasText: expected }).first().waitFor();
    assert.deepEqual(await times.allTextContents(), [expected]);
  }
  const feedStarted = Promise.withResolvers();
  const finishFeed = Promise.withResolvers();
  await page.route('**/api/accounts/7/action', async route => {
    feedStarted.resolve(route.request().postDataJSON());
    await finishFeed.promise;
    await route.fulfill({json:{ok:true,message:'旧授权补草回执',status:{accountId:7,authorizationRevision:3}}});
  });
  const selected = friendRows.first().getByRole('checkbox', {name:'选择好友 日期边界'});
  await selected.check();
  await page.getByRole('button', {name:/给选中好友加满牧草/}).click();
  assert.deepEqual((await feedStarted.promise).targetIds, ['7']);
  await friendRows.first().getByRole('button', {name:'查看', exact:true}).click();
  const detail = page.getByRole('dialog', {name:/日期边界/});
  await detail.waitFor();
  await page.evaluate(friend => window.renderBalance('0', 4, [friend]), boundaryFriend);
  await detail.waitFor({state:'detached'});
  assert.equal(await selected.isChecked(), false);
  const feedResponse = page.waitForResponse(res => res.url().endsWith('/api/accounts/7/action'));
  finishFeed.resolve();
  await (await feedResponse).finished();
  await page.clock.runFor(100);
  assert.equal(await page.getByText('旧授权补草回执', {exact:true}).count(), 0);
  assert.deepEqual(await page.evaluate(() => window.appliedRevisions), [3]);
  await page.route('**/api/accounts/7/action', route => route.fulfill({json:{ok:true}}));
  await page.evaluate(() => window.renderBalance('0', 4, [], undefined, {
    id: 9, message: '您设置了黄钻动物，购买失败。请确认您是否开通黄钻',
  }));
  const purchaseWarning = page.locator('[aria-label="牧场购崽警告"]');
  await purchaseWarning.getByText('您设置了黄钻动物，购买失败。请确认您是否开通黄钻', {exact:true}).waitFor();
  for (const [label, confirmed] of [['继续牧场工作', false], ['确认停止牧场', true]]) {
    const request = page.waitForRequest(r => r.url().endsWith('/api/accounts/7/action'));
    await purchaseWarning.getByRole('button', {name:label}).click();
    assert.deepEqual((await request).postDataJSON(), { label:'处理牧场购崽警告', channel:'ranch', warningId:9, confirmed });
  }
  console.log('两套牧场概览均准确显示长整数金钻提示，刷新到 42 和 0 时清除旧值。');
} finally {
  await browser.close();
}
