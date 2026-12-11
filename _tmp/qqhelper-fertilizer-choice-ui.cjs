const assert = require('node:assert/strict');
const { createServer } = require('node:http');
const { readFileSync } = require('node:fs');
const { join, extname } = require('node:path');
const { chromium } = require(join(process.env.APPDATA, 'npm/node_modules/rea-agents/node_modules/playwright-core'));
const browserPath = join(process.env.LOCALAPPDATA, 'ms-playwright/chromium_headless_shell-1208/chrome-headless-shell-win64/chrome-headless-shell.exe');
const account = { id: 1, qq: '9000007', nickname: '隔离设置试验', loggedIn: true, hasAuth: true, state: 'idle', stateText: '空闲中', remember: 0 };
const status = { accountId: 1, qq: account.qq, loggedIn: true, state: 'idle', stateText: '空闲中', serverTime: Date.now(), farm: { lands: [], friends: [], todayExp: 0, todayMoney: 0, todayCoupon: 0, dogFood: 0, level: 30 }, ranch: { animals: [], friends: [] }, opCount: 0 };
let options = { farm: { workStrategy: '每个都加工达到库存N个', firstToolPriority: '999999', fertilizeRule: 'everyStage', workSelectedRecipeId: 0, workStockTarget: 3 }, ranch: {}, global: {} };
const writes = [];
const json = (response, body) => { response.writeHead(200, { 'content-type': 'application/json' }); response.end(JSON.stringify(body)); };
const server = createServer(async (req, res) => {
  const url = new URL(req.url, 'http://127.0.0.1');
  const path = url.pathname;
  if (path === '/api/accounts') return json(res, [account]);
  if (path === '/api/accounts/1') return json(res, { account, options, status });
  if (path === '/api/accounts/1/options' && req.method === 'PUT') {
    let body = '';
    for await (const part of req) body += part;
    const data = JSON.parse(body);
    writes.push(data);
    options = { ...options, ...data };
    return json(res, { options });
  }
  if (path === '/api/gamedata/list' && url.searchParams.get('kind') === 'recipes') {
    return json(res, { kind: 'recipes', total: 2, items: [{ id: 1, name: '白面包', level: 1 }, { id: 2, name: '爆米花', level: 1 }] });
  }
  if (path === '/api/events') { res.writeHead(204); return res.end(); }
  if (path === '/api/accounts/1/log') return json(res, { lines: [], lastId: 0 });
  if (path === '/api/accounts/1/log/history') return json(res, { rows: [] });
  if (path === '/api/accounts/1/friends') return json(res, { lists: { white: [], bless: [], gift: [] }, rows: [] });
  if (path.endsWith('/farm-fertilizer/choices')) return json(res, { rows: [{ id: 7, name: '首项肥' }, { id: 2, name: '第二项肥' }] });
  if (path === '/api/gamedata/farm-coupon-exchange') return json(res,{tiers:[]});
  if (path.startsWith('/api/')) return json(res, {});
  const filename = path === '/' ? 'index.html' : path.slice(1);
  if (!/^(?:index\.html|assets\/[\w.-]+)$/.test(filename)) { res.writeHead(404); return res.end(); }
  const mime = { '.html': 'text/html', '.js': 'text/javascript', '.css': 'text/css' }[extname(filename)];
  res.writeHead(200, { 'content-type': mime });
  res.end(readFileSync(join(__dirname, '..', 'web', 'frontend', 'dist', filename)));
});
async function run() {
  await new Promise((done) => server.listen(0, '127.0.0.1', done));
  const origin = `http://127.0.0.1:${server.address().port}`;
  const browser = await chromium.launch({ headless: true, executablePath: browserPath });
  try {
    const page = await browser.newPage({ viewport: { width: 1280, height: 900 } });
    page.setDefaultTimeout(4500);
    const errors = [];
    page.on('pageerror', (error) => errors.push(error.message));
    await page.route('**/*', (route) => route.request().url().startsWith(origin) ? route.continue() : route.abort());
    await page.goto(origin, { waitUntil: 'networkidle' });
    try { await page.getByRole('button', { name: '配置当前标签页策略', exact: true }).click(); }
    catch (error) { console.error(JSON.stringify({ errors, dom: (await page.locator('body').innerText()).slice(0, 2000) })); throw error; }
    
    const select = page.locator('select').filter({ has: page.getByRole('option', { name: '首项肥' }) });
    try { await select.waitFor(); } catch (e) { console.error(errors); console.error((await page.locator('body').innerText()).slice(-2500)); throw e; }
    assert.equal(await select.inputValue(), '7');
    await page.getByRole('button', { name: '保存设置', exact: true }).click();
    await page.getByText('农场设置已保存', {exact:true}).waitFor();
    assert.equal(writes[0].farm.firstToolPriority, '7');
    await select.selectOption('2');
    await page.getByRole('button', { name: '保存设置', exact: true }).click();
    await page.waitForTimeout(150);
    assert.equal(writes[1].farm.firstToolPriority, '2');
    assert.equal(await select.inputValue(), '2');
    assert.deepEqual(errors, []);
    console.log('浏览器验证通过：失效编号回退到首项 7，保存 7；显式改选后保存 2。');
  } finally { await browser.close(); }
}
run().catch((error) => { console.error(error); process.exitCode = 1; }).finally(() => server.close());
