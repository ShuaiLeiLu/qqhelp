import assert from 'node:assert/strict';
import { createRequire } from 'node:module';
import { fileURLToPath } from 'node:url';
import { build } from 'esbuild';

const { chromium } = createRequire(import.meta.url)(process.env.PLAYWRIGHT_MODULE || 'playwright-core');
const root = fileURLToPath(new URL('../', import.meta.url));
const components = {
  Sidebar: `export function Sidebar({accounts,onSelectAccount,onAddAccount}) {
    return <>{accounts.map(a => <button key={a.id} data-logged-in={a.loggedIn} onClick={() => onSelectAccount(a)}>{a.qq}</button>)}
      <button onClick={onAddAccount}>accounts</button></>;
  }`,
  // 注销 QQ 已从侧栏移到标题栏的账号菜单（onLogoutQq）。
  Titlebar: 'export function Titlebar({onResume,onToggleWork,onLogoutQq}) { return <><button onClick={onResume}>resume</button><button onClick={() => onToggleWork("farm")}>start farm</button><button onClick={onLogoutQq}>logout</button></>; }',
  LoginView: 'export function LoginView({externalNotice,accounts,onDeleteAccount}) { window.loginMounts = (window.loginMounts || 0) + 1; return <><aside>{externalNotice}</aside>{accounts.map(a => <button key={a.id} onClick={() => onDeleteAccount(a)}>delete {a.qq}</button>)}</>; }',
  MainWorkspace: `export function MainWorkspace(props) {
    if (props.id === 1 && !window.oldWorkspace) window.oldWorkspace = props;
    return <output>{props.id}/{props.options.global.bossKey}/{props.status.stateText}</output>;
  }`,
  StorageView: 'export const createStorageWindows = () => ({retain(){},discard(){}});',
  QuickActions: 'export const BossKeyDialog = () => null;',
  SettingsView: 'export const GlobalConfigModal = () => null;',
  AuthGateView: 'export const AuthGateView = () => null; export const formatAuthError = (e) => String(e);',
  UserMenu: 'export const UserMenu = () => null; export const ChangePasswordModal = () => null;',
  AdminUsersModal: 'export const AdminUsersModal = () => null;',
  ConfirmDialog: 'export function ConfirmDialog({open,onConfirm,onCancel,confirmLabel}) { return open ? <div role="dialog" aria-modal="true"><button type="button" onClick={onCancel}>取消</button><button type="button" onClick={onConfirm}>{confirmLabel || "确认"}</button></div> : null; }',
};
const bundle = await build({
  stdin: { contents: "import React from 'react'; import {createRoot} from 'react-dom/client'; import App from './src/App'; createRoot(document.body.appendChild(document.createElement('main'))).render(<App/>);", resolveDir: root, loader: 'tsx' },
  bundle: true, write: false, define: { 'process.env.NODE_ENV': '"production"' },
  plugins: [{ name: 'isolated-workspace', setup(build) {
    build.onResolve({filter: /^\.\/components\//}, args => ({path: args.path.split('/').pop(), namespace: 'ui'}));
    build.onLoad({filter: /.*/, namespace: 'ui'}, args => ({
      contents: "import React from 'react'; " + (components[args.path] ?? `export const ${args.path} = () => null;`),
      loader: 'tsx', resolveDir: root,
    }));
    build.onResolve({filter: /^\.\/api$/}, () => ({path: 'api', namespace: 'mock'}));
    build.onLoad({filter: /.*/, namespace: 'mock'}, () => ({ contents: `
      const accounts = [1, 2].map(id => ({ id, qq: 'QQ'+id, loggedIn: true }));
      function pendingAction(id) {
        window.actionAccount = id;
        return new Promise(resolve => { window.finishAction = () => {
          accounts[id-1] = {...accounts[id-1], loggedIn:false};
          resolve({ok:false, message:'模拟登录失效'});
        }; });
      }
      export class ApiError extends Error {
        constructor(message, status, code) { super(message); this.status = status; this.code = code; }
      }
      export const api = {
        setUnauthorizedHandler: () => {},
        resetUnauthorizedGuard: () => {},
        authStatus: async () => ({
          ok: true, initialized: true, setupRequired: false, allowRegistration: true, setupTokenRequired: false,
          user: { id: 1, username: 'admin', role: 'admin', disabled: false, createdAt: 1, lastLoginAt: 1 },
          expiresAt: Date.now() + 3600000,
        }),
        authMe: async () => ({
          ok: true,
          user: { id: 1, username: 'admin', role: 'admin', disabled: false, createdAt: 1, lastLoginAt: 1 },
          expiresAt: Date.now() + 3600000, allowRegistration: true,
        }),
        authLogout: async () => ({ ok: true }),
        logout: pendingAction, resume: pendingAction,
        start: (id, domain) => new Promise((resolve, reject) => {
          window.workRequest = [id, domain];
          window.finishStart = result => result === 'error' ? reject(new Error('请求失败'))
            : resolve(result === 'ok' ? {ok:true} : {ok:false,message:'请先扫码授权 QQ 账号后再开始工作'});
        }),
        deleteAccount: id => new Promise(resolve => { window.finishDelete = () => {
          accounts.splice(accounts.findIndex(a => a.id === id), 1);
          resolve({ok:true});
        }; }),
        accounts: async () => {
          const snapshot = [...accounts];
          if (!window.holdList) return snapshot;
          window.holdList = false;
          return new Promise(resolve => { window.releaseList = () => resolve(snapshot); });
        }, accountEvents: () => () => {},
        account: async id => {
          const data = {account: accounts.find(a => a.id === id), options: {global: {bossKey:'key'+id}}, status: {loggedIn:true,stateText:'state'+id}};
          if (id === 1 && window.holdFirst) return new Promise(resolve => { window.release = loggedIn => resolve({...data,status:{...data.status,loggedIn}}); });
          if (id === 2 && window.holdSecond) return new Promise(resolve => { window.releaseSecond = () => resolve(data); });
          return data;
        }
      };` }));
  }}],
});
const browser = await chromium.launch({executablePath: process.env.CHROMIUM_PATH, headless: true});
async function openWorkspace() {
    const page = await browser.newPage();
    page.on("pageerror", error => console.error(error.message));
    await page.clock.install();
    await page.route('http://offline.test/**', route => route.request().url().endsWith('/app.js')
      ? route.fulfill({contentType:'text/javascript', body:bundle.outputFiles[0].text})
      : route.fulfill({contentType:'text/html', body:'<body><script src="/app.js"></script></body>'}));
    await page.goto('http://offline.test/');
    await page.locator('output').getByText('1/key1/state1').waitFor();
    return page;
}
try {
  for (const loggedIn of [true, false]) {
    const page = await openWorkspace();
    await page.evaluate(() => { window.holdFirst = true; });
    await page.clock.runFor(5100);
    assert.equal(await page.evaluate(() => typeof window.release), 'function');
    await page.getByRole('button',{name:'QQ2'}).click();
    await page.getByText('2/key2/state2',{exact:true}).waitFor();
    await page.evaluate(loggedIn => {
      window.oldWorkspace.onSavedOptions({global:{bossKey:'stale'}});
      window.oldWorkspace.onStatusUpdate({loggedIn:true,stateText:'stale'});
      window.release(loggedIn);
    }, loggedIn);
    await page.clock.runFor(100);
    assert.equal(await page.locator('output').allTextContents().then(rows => rows.join()), '2/key2/state2');
    await page.close();
  }
  for (const action of ['logout', 'resume']) {
    for (const switchAccount of [false, true]) {
      const page = await openWorkspace();
      await page.getByRole('button', {name:action}).click();
      assert.equal(await page.evaluate(() => window.actionAccount), 1);
      if (switchAccount) {
        await page.getByRole('button', {name:'QQ2'}).click();
        await page.getByText('2/key2/state2', {exact:true}).waitFor();
      }
      await page.evaluate(() => window.finishAction());
      await page.locator('button[data-logged-in="false"]').getByText('QQ1').waitFor();
      if (switchAccount) assert.deepEqual(await page.locator('output').allTextContents(), ['2/key2/state2']);
      else assert.deepEqual([await page.locator('aside').innerText({timeout:3000})],
        [action === 'resume' ? '模拟登录失效' : '已注销当前 QQ 挂机账号，后台任务已停止']);
      await page.close();
    }
  }
  const page = await openWorkspace();
  await page.evaluate(() => { window.holdList = true; });
  await page.clock.runFor(5100);
  assert.equal(await page.evaluate(() => typeof window.releaseList), 'function');
  await page.getByRole('button', {name:'accounts', exact:true}).click();
  await page.getByRole('button', {name:'delete QQ1'}).click();
  await page.getByRole('dialog').getByRole('button', {name:'确认移除', exact:true}).click();
  await page.getByRole('button', {name:'QQ2', exact:true}).click();
  await page.getByText('2/key2/state2', {exact:true}).waitFor();
  await page.evaluate(() => window.finishDelete());
  const deleted = page.getByRole('button', {name:'QQ1', exact:true});
  await deleted.waitFor({state:'detached'});
  await page.evaluate(() => window.releaseList());
  await page.clock.runFor(100);
  assert.equal(await deleted.count(), 0);
  assert.deepEqual(await page.locator('output').allTextContents(), ['2/key2/state2']);
  await page.close();
  for (const result of ['refused', 'error']) {
    const page = await openWorkspace();
    const start = page.getByRole('button', {name:'start farm'});
    await start.click();
    assert.deepEqual(await page.evaluate(() => window.workRequest), [1, 'farm']);
    await page.evaluate(result => window.finishStart(result), result);
    await page.getByRole('alert').getByText(result === 'error' ? '请求失败' : '请先扫码授权 QQ 账号后再开始工作').waitFor({timeout:2000});
    await start.click();
    await page.evaluate(() => window.finishStart('ok'));
    await page.getByRole('alert').waitFor({state:'detached'});
    await start.click();
    await page.getByRole('button', {name:'QQ2', exact:true}).click();
    await page.getByText('2/key2/state2', {exact:true}).waitFor();
    await page.evaluate(result => window.finishStart(result), result);
    await page.clock.runFor(100);
    assert.equal(await page.getByRole('alert').count(), 0);
    await page.close();
  }
  // Regression: switching between logged-in accounts must NOT mount LoginView (QR scan page) while detail is loading
  {
    const page = await openWorkspace();
    assert.equal(await page.evaluate(() => window.loginMounts || 0), 0, '初始加载已登录账号时不得闪出扫码登录页');
    await page.evaluate(() => { window.holdSecond = true; });
    await page.getByRole('button', { name: 'QQ2', exact: true }).click();
    await page.getByRole('status').getByText(/正在切换至/).waitFor();
    assert.equal(await page.evaluate(() => window.loginMounts || 0), 0, '切换已登录账号加载期间不得跳出扫码登录页');
    await page.evaluate(() => window.releaseSecond());
    await page.getByText('2/key2/state2', { exact: true }).waitFor();
    assert.equal(await page.evaluate(() => window.loginMounts || 0), 0);
    await page.close();
  }
  console.log('Passed 10 account-switch and work-status scenarios.');
} finally { await browser.close(); }
