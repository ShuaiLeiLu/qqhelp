import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const { chromium } = createRequire(import.meta.url)(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const bundle = await build({ stdin: {
  contents: `import React from 'react'; import {createRoot} from 'react-dom/client';
    import {FriendsView} from './src/components/FriendsView';
    const root = createRoot(document.querySelector('main'));
    window.setRoster = friends => root.render(<FriendsView id={7} status={{farm:{}, ranch:{friends}, serverTime:Date.now()}}/>);
    window.setRoster(window.roster);`,
  resolveDir: fileURLToPath(new URL('../', import.meta.url)), loader: 'tsx',
}, bundle: true, write: false, define: { 'process.env.NODE_ENV': '"production"' } });

const browser = await chromium.launch({ executablePath: process.env.CHROMIUM_PATH, headless: true });
try {
  const page = await browser.newPage();
  const roster = [{ uid: '101', qq: 301, nick: '原名称', level: 2 }, { uid: '102', qq: 301, nick: '同号好友', level: 3 },
    { uid: '103', qq: 0, exactQq: '9007199254740993', nick: '长号码好友', level: 4 },
    { uid: '105', qq: 305, nick: '短号码好友', level: 1 }, { uid: '106', qq: 306, nick: '旧名单好友', level: 1 }];
  let white = ['101', '102', '104', 306, '207', '208'];
  let bless = ['uid:207', 'uid:208'];
  const chatActions = [];
  const detailRequests = [];
  let rejectedRevision;
  let releaseRefresh;
  const refreshGate = new Promise(resolve => { releaseRefresh = resolve; });
  let releaseFeed;
  const feedGate = new Promise(resolve => { releaseFeed = resolve; });
  let listWrites = 0;
  const contacts = [{ uid: '201', farmPosition: 1, qq: 301, nick: '农场好友', farmLevel: 5,
    ranchUid: '101', ranchNick: '本次回包改名', ranchLevel: 20 },
    { uid: '104', qq: 304, ranchUid: '104', ranchNick: '仅在本次回包', ranchLevel: 9 },
    { uid: '207', farmPosition: 2, qq: 307, nick: '', farmLevel: 0 },
    { uid: '208', farmPosition: 3, qq: 308, nick: ' 甲 ', farmLevel: 1, ranchUid: '207' }];
  await page.route('http://offline.test/**', route => {
    const url = new URL(route.request().url());
    if (url.pathname.endsWith('/friend-action')) {
      return feedGate.then(() => route.fulfill({ json: { ok: true, message: '补草已回读',
        ranch: { userName: '乙', level: 1, grass: 93, hunter: '', mosquito: 0, poop: 0, animals: [] } } }));
    }
    if (url.pathname.endsWith('/friend-inspect')) {
      const params = Object.fromEntries(url.searchParams);
      detailRequests.push(params);
      const refreshing = params.ranchOpening === undefined;
      const json = { ok: true, ranchRevision: 1, farm: { userName: '农场', level: 1, dog: '', lands: [] },
        ranch: { userName: refreshing ? '甲的迟到刷新' : '牧场 ' + params.ranchUid,
          level: 1, hunter: '', grass: 0, poop: 0, mosquito: 0,
          animals: [{ serial: 1, cId: 31, house: 'wo', state: '生产期', stage: 3,
            name: refreshing ? '甲的迟到刷新' : '牧场 ' + params.ranchUid }] } };
      if (params.ranchUid === '207') {
        if (rejectedRevision !== undefined) {
          return route.fulfill({ json: { ...json, ranchRevision: rejectedRevision, ok: false,
            message: '牧场读取失败', ranch: { ...json.ranch, animals: [] } } });
        }
        const animal = json.ranch.animals[0];
        animal.serial = 7;
        animal.name = refreshing ? '刷新后的羊' : '牧场 207';
        if (!refreshing) json.ranch.animals.push({ ...animal, name: '同栏第二只' });
      }
      if (refreshing) return refreshGate.then(() => route.fulfill({ json }));
      return route.fulfill({ json });
    }
    if (route.request().url().endsWith('/friend-chat')) {
      const chat = { connection: 'online', nextSendAt: 0, receiving: true, automatic: false,
        profile: { nick: '测试账号', qq: '302', ranchLevel: 7 },
        rows: [{ nick: '测试好友', qq: '301', farmLevel: '007', ranchLevel: '00', money: '9223372036854775807' }] };
      if (route.request().method() === 'GET') return route.fulfill({ json: chat });
      chatActions.push(route.request().postDataJSON().action);
      return route.fulfill({ json: { chat } });
    }
    if (route.request().url().endsWith('/friends')) {
      if (route.request().method() === 'POST') {
        listWrites++;
        ({ white, bless } = route.request().postDataJSON().lists);
        return route.fulfill({ json: { ok: true } });
      }
      return route.fulfill({ json: { friends: contacts, lists: { white, bless, gift: [] } } });
    }
    return route.fulfill({ contentType: 'text/html', body: '<main></main>' });
  });
  await page.goto('http://offline.test/');
  await page.evaluate(rows => { window.roster = rows; }, roster);
  await page.addScriptTag({ content: bundle.outputFiles[0].text });
  for (const friend of contacts.slice(-2)) {
    const row = page.getByRole('row').filter({ has: page.getByRole('cell', { name: String(friend.qq), exact: true }) });
    await row.waitFor();
    assert.equal(await row.locator('td').nth(3).textContent(), friend.nick);
    assert.equal(await row.locator('td').nth(4).textContent(), 'Lv.' + friend.farmLevel);
  }
  const openDetail = async qq => {
    await page.getByRole('row').filter({ has: page.getByRole('cell', { name: qq, exact: true }) }).dblclick();
    await page.getByText('对方牧场', { exact: true }).click();
  };
  for (const [qq, hasPasture] of [['307', false], ['308', true]]) {
    const row = page.getByRole('row').filter({ has: page.getByRole('cell', { name: qq, exact: true }) });
    await row.click({ button: 'right' });
    await page.getByRole('menu').waitFor();
    assert.equal(await page.getByRole('menuitem', { name: '给好友加满牧草' }).count(), Number(hasPasture));
    await page.keyboard.press('Escape');
  }
  await openDetail('301');
  await page.getByText('牧场 101', { exact: true }).waitFor();
  await Promise.all([page.waitForRequest(req => req.url().includes('/friend-inspect?')),
    page.getByRole('dialog').getByRole('button', { name: '刷新', exact: true }).click()]);
  assert.equal(await page.getByRole('button', { name: '给好友加满牧草' }).isDisabled(), true);
  await page.getByRole('button', { name: '关闭', exact: true }).click();
  await openDetail('308');
  await page.getByText('牧场 207', { exact: true }).waitFor();
  const oldResponse = page.waitForResponse(res => res.url().includes('/friend-inspect?uid=201') && !res.url().includes('ranchOpening'));
  releaseRefresh();
  await (await oldResponse).finished();
  assert.equal(await page.getByText('甲的迟到刷新', { exact: true }).count(), 0);
  assert.equal(await page.getByText('牧场 207', { exact: true }).count(), 1);
  const animalCells = page.getByRole('dialog').locator('tbody tr');
  assert.deepEqual(await animalCells.locator('td:first-child').allTextContents(), ['1', '2']);
  await page.getByRole('dialog').getByRole('button', { name: '刷新', exact: true }).click();
  await page.getByText('刷新后的羊', { exact: true }).waitFor();
  assert.deepEqual(await animalCells.locator('td:nth-child(2)').allTextContents(), ['刷新后的羊']);
  rejectedRevision = 1;
  await page.getByRole('dialog').getByRole('button', { name: '刷新', exact: true }).click();
  await page.getByText('牧场读取失败', { exact: false }).last().waitFor();
  assert.deepEqual(await animalCells.locator('td:nth-child(2)').allTextContents(), ['刷新后的羊']);
  const [feedRequest] = await Promise.all([page.waitForRequest(req => req.url().endsWith('/friend-action')),
    page.getByRole('button', { name: '给好友加满牧草' }).click()]);
  assert.deepEqual(feedRequest.postDataJSON(), { uid: '207', qq: 308, kind: 'mcFeed', target: 0 });
  assert.equal(await page.getByRole('dialog').getByRole('button', { name: '刷新' }).isDisabled(), true);
  releaseFeed();
  await page.getByText('补草已回读', { exact: true }).waitFor();
  await page.getByRole('dialog').getByText('93', { exact: true }).waitFor();
  await page.getByText('对方牧场暂无动物', { exact: true }).waitFor();
  rejectedRevision = 2;
  await page.getByRole('dialog').getByRole('button', { name: '刷新', exact: true }).click();
  await page.getByText('牧场资料暂不可用', { exact: true }).waitFor();
  assert.equal(await page.getByRole('dialog').getByText('93', { exact: true }).count(), 0);
  assert.deepEqual(detailRequests, [
    { uid: '201', qq: '301', ranchUid: '101', ranchOpening: '1' },
    { uid: '201', qq: '301', ranchUid: '101' },
    { uid: '208', qq: '308', ranchUid: '207', ranchOpening: '1' },
    { uid: '208', qq: '308', ranchUid: '207' },
    { uid: '208', qq: '308', ranchUid: '207' },
    { uid: '208', qq: '308', ranchUid: '207' },
  ]);
  await page.getByRole('button', { name: '关闭', exact: true }).first().click();
  for (const label of [/^祝福名单/, /^白名单/]) {
    await page.getByRole('tab', { name: label }).click();
    const names = page.locator('tr[tabindex="0"] td:nth-child(2)');
    await names.first().waitFor();
    assert.deepEqual(await names.allTextContents(), ['', ' 甲 ']);
    assert.equal(await names.last().evaluate(cell => getComputedStyle(cell).whiteSpace), 'pre-wrap');
  }
  const add = async qq => {
    await page.getByPlaceholder('输入 QQ 号码…').fill(qq);
    await page.getByRole('button', { name: '加入白名单', exact: true }).click();
  };
  await add('304');
  await page.getByText('农场名册中找不到这个 QQ 对应的好友').waitFor();
  assert.deepEqual(white, ['101', '102', '104', 306, '207', '208']);
  await Promise.all([page.waitForResponse(response => response.request().method() === 'POST'), add('301')]);
  assert.equal(white.at(-1), '201');
  await page.getByRole('tab', { name: '牧场白名单' }).click();
  const cells = page.locator('tr[tabindex="0"] td:nth-child(2)');
  await cells.first().waitFor();
  assert.deepEqual(await cells.allTextContents(), ['原名称', '同号好友', '旧名单好友']);
  assert.deepEqual(await page.locator('tr[tabindex="0"] td:nth-child(3)').allTextContents(), ['2', '3', '1']);
  await add('306');
  await page.getByText(/已在白名单中/).waitFor();
  await add('301');
  await page.getByText(/这个 QQ 对应多位牧场好友/).waitFor();
  assert.deepEqual(white, ['101', '102', '104', 306, '207', '208', '201']);
  for (const qq of ['9007199254740993', '305']) {
    await Promise.all([page.waitForResponse(response => response.request().method() === 'POST'), add(qq)]);
  }
  assert.deepEqual(white, ['101', '102', '104', 306, '207', '208', '201', '103', '105']);
  assert.deepEqual(await cells.allTextContents(), ['原名称', '同号好友', '旧名单好友', '长号码好友', '短号码好友']);
  await page.evaluate(() => window.setRoster([]));
  await cells.first().waitFor({ state: 'detached' });
  assert.deepEqual(white, ['101', '102', '104', 306, '207', '208', '201', '103', '105']);
  // Seed the three supported starting states: legacy QQ, existing UID, and no entry.
  white = [307, '208'];
  bless = ['uid:207', 'uid:208', 'uid:201'];
  await page.reload();
  await page.evaluate(rows => { window.roster = rows; }, roster);
  await page.addScriptTag({ content: bundle.outputFiles[0].text });
  await page.getByRole('tab', { name: /^祝福名单/ }).click();
  for (const uid of ['207', '208', '201']) {
    const row = page.locator('tr[tabindex="0"]').first();
    await Promise.all([page.waitForResponse(response => response.request().method() === 'POST'),
      row.getByRole('button', { name: '加入白名单' }).click()]);
    assert.equal(bless.includes('uid:' + uid), false);
    assert.deepEqual(white, uid === '201' ? [307, '208', '201'] : [307, '208']);
  }
  const priorWrites = listWrites;
  await page.getByRole('tab', { name: /^互加好友/ }).click();
  await page.getByText('互加好友平台已连接').waitFor();
  await page.getByText('我的信息：0（农） 7（牧） 金钱：0', { exact: true }).waitFor();
  const info = page.getByRole('row').filter({ hasText: '测试好友' }).locator('td').nth(1);
  assert.equal(await info.textContent(), '007（农）  00（牧）  金钱：9223372036854775807');
  assert.equal(await page.getByPlaceholder('输入 QQ 号码…').count(), 0);
  assert.equal(await page.getByRole('button', { name: '加入白名单', exact: true }).count(), 0);
  const sent = page.waitForResponse(response => response.url().endsWith('/friend-chat')
    && response.request().method() === 'POST' && response.request().postDataJSON().action === 'send');
  await page.getByRole('button', { name: '发送(5秒一次)' }).click();
  await sent;
  assert.deepEqual(chatActions, ['open', 'send']);
  assert.equal(listWrites, priorWrites);
} finally {
  await browser.close();
}
