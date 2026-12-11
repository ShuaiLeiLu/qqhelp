import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import { mkdtempSync, rmSync, writeFileSync } from 'node:fs';
import { createRequire } from 'node:module';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';
import test from 'node:test';
import { openDb, upsertAccount } from '../src/db.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { SharkActivitySchedule } from '../src/shark/activitySchedule.ts';
import { sharkHostRestartAt } from '../src/shark/hostRestart.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';

async function withServer(folder, action) {
  const preload = join(folder, 'offline.mjs');
  writeFileSync(preload, `import net from 'node:net'; import http from 'node:http'; import https from 'node:https';
    import {syncBuiltinESMExports} from 'node:module';
    const offline = () => { throw Error('offline fixture'); };
    http.get=https.get=http.request=https.request=globalThis.fetch=offline; syncBuiltinESMExports();
    const listen=net.Server.prototype.listen;
    net.Server.prototype.listen=function(port,...args) {
      this.once('listening',()=>process.send(this.address().port));
      return listen.call(this,0,'127.0.0.1',...args);
    };`);
  const child = spawn(process.execPath, ['--import','tsx','--import',pathToFileURL(preload).href,'src/server.ts'], {
    cwd: fileURLToPath(new URL('../', import.meta.url)), windowsHide: true, stdio: ['ignore','ignore','pipe','ipc'],
    env: { ...process.env, QQHELPER_DATA: folder, QQHELPER_DESKTOP_ROOT: folder, PORT: '0' },
  });
  const stopped = once(child, 'exit');
  let stderr = '';
  child.stderr.on('data', data => { stderr += data; });
  try {
    const [port] = await Promise.race([once(child, 'message', { signal: AbortSignal.timeout(20000) }),
      stopped.then(() => { throw Error(stderr); })]);
    await action('http://127.0.0.1:' + port);
  } finally {
    if (child.exitCode === null && child.signalCode === null) child.kill();
    await stopped;
  }
}

// Optional browser replay uses the real modal, API client, options routes and temporary database.
async function saveInBrowser(origin, id) {
  const require = createRequire(new URL('../../frontend/package.json', import.meta.url));
  const { chromium } = require(process.env.PLAYWRIGHT_CORE);
  const { buildSync } = require('esbuild');
  const code = buildSync({ stdin: { contents: `
    import React, { useState, useEffect } from 'react';
    import { createRoot } from 'react-dom/client';
    import { GlobalConfigModal } from './src/components/SettingsView';
    import { api } from './src/api';
    function Fixture() {
      const [options, update] = useState();
      useEffect(() => { api.account(${id}).then(result => update(result.options)); }, []);
      return options && <GlobalConfigModal id={${id}} options={options} open onSaved={update} onClose={()=>{}}/>;
    }
    createRoot(document.querySelector('main')).render(<Fixture/>);`,
    loader: 'tsx', resolveDir: fileURLToPath(new URL('../../frontend/', import.meta.url)) },
    bundle: true, write: false, define: { 'process.env.NODE_ENV': '"production"' } }).outputFiles[0].text;
  const browser = await chromium.launch({ channel: 'chrome', headless: true });
  try {
    const page = await browser.newPage();
    await page.route('**/*', route => {
      const url = new URL(route.request().url());
      if (url.origin !== origin) return route.abort();
      if (url.pathname === '/clock-fixture') return route.fulfill({ contentType: 'text/html',
        body: '<meta charset=utf-8><main></main><script src="/clock-fixture.js"></script>' });
      if (url.pathname === '/clock-fixture.js') return route.fulfill({ contentType: 'text/javascript', body: code });
      return route.continue();
    });
    await page.goto(origin + '/clock-fixture');
    const input = page.getByRole('spinbutton', { name: '鲨鱼宿主时间校准（毫秒）' });
    assert.equal(await input.inputValue(), '0');
    await input.fill('5000');
    await page.getByRole('button', { name: '保存全局设置' }).click();
    await page.getByText('全局系统设置已保存').waitFor();
    await page.reload();
    assert.equal(await input.inputValue(), '5000');
  } finally { await browser.close(); }
}

test('系统设置持久化并跨账号作用于下一次宿主装载', async t => {
  const folder = mkdtempSync(join(tmpdir(), 'shark-system-clock-'));
  const db = openDb(folder);
  try {
    const one = upsertAccount('900091', '合成甲'), two = upsertAccount('900092', '合成乙');
    const delta = async (origin, id) => (await (await fetch(origin + '/api/accounts/' + id)).json()).options.sharkHost.time_delta;
    await withServer(folder, async origin => {
      const update = (id, payload) => fetch(origin + '/api/accounts/' + id + '/options', {
        method: 'PUT', headers: { 'content-type': 'application/json' }, body: JSON.stringify(payload),
      });
      assert.equal(await delta(origin, one.id), 0);
      let wall = 1733716800000;
      t.mock.method(Date, 'now', () => wall);
      const key = sharkPluginById('家族科技升级').id;
      const ctx = { qq: 'qq', uId: 'uid', farm: {}, log() {}, noteAction() {},
        cgi: { async callShark(_channel, _path, fields) {
          assert.equal(fields.act, 'index');
          return { ok: true, data: { code: 1, techpoint: 0 } };
        } } };
      const worker = Object.assign(Object.create(AccountWorker.prototype), {
        session: { qq: ctx.qq, loggedIn: true }, cgi: ctx.cgi, sharkRestartAt: new Map(),
        workGate: () => () => true, nativeCtx: () => ctx,
      });
      const load = async () => assert.equal((await worker.runShark(key, { techName: '远征队伍=1' })).ok, true);
      await load();
      assert.equal(worker.sharkRestartAt.get(key), 1733741771561);
      const midnight = 1796831999999;
      const tomato = new SharkActivitySchedule('tomato', 'test');
      tomato.forAutomaticTomatoTick(midnight);
      assert.equal(tomato.tomatoRestartAt, 1796832001000);
      if (process.env.PLAYWRIGHT_CORE) await saveInBrowser(origin, one.id);
      else assert.equal((await update(one.id, { sharkHost: { time_delta: 5000 } })).status, 200);
      assert.equal(await delta(origin, two.id), 5000);
      for (const invalid of [5001, -5001, 1.5, '0', null]) {
        assert.equal((await update(two.id, { sharkHost: { time_delta: invalid } })).status, 400);
      }
      assert.equal((await update(two.id, { global: { safeMode: true } })).status, 200);
      assert.equal(await delta(origin, one.id), 5000);
      assert.equal(worker.sharkRestartAt.get(key), 1733741771561);
      assert.equal(tomato.forAutomaticTomatoTick(midnight + 1), tomato);
      assert.equal(tomato.tomatoRestartAt, 1796832001000);
      await load();
      assert.equal(worker.sharkRestartAt.get(key), 1733739421924);
      const reloaded = new SharkActivitySchedule('tomato', 'test').forAutomaticTomatoTick(midnight);
      assert.equal(reloaded.tomatoRestartAt, 1796918396000);
      for (const dir of ['农•功能','农•时光','农•活动','农场土地种植','梦幻竞技场','牧•功能','牧场家族任务与商店']) {
        const plugin = sharkPluginById(dir);
        assert.equal(plugin.restart, 'newday');
        assert.equal(sharkHostRestartAt('test', plugin.dir, 'newday', midnight), 1796918396000);
      }
      assert.equal((await update(two.id, { sharkHost: { time_delta: -5000 } })).status, 200);
    });
    await withServer(folder, async origin => {
      assert.equal(await delta(origin, one.id), -5000);
      assert.equal(await delta(origin, two.id), -5000);
      assert.equal(sharkHostRestartAt('test','农•功能[番茄]@0.0.1','newday',1796832000001),1796832006000);
    });
  } finally {
    db.close();
    rmSync(folder, { recursive: true, force: true, maxRetries: 3 });
  }
});
