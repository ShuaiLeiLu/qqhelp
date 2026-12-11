import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import { mkdtempSync, writeFileSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';
import test from 'node:test';
import { DatabaseSync } from 'node:sqlite';
import { openDb, upsertAccount, saveOptions } from '../src/db.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';

test('旧账号经设置 API 保存通行证与土地施肥配置，重启后保持独立', async () => {
  const dir = mkdtempSync(join(tmpdir(), 'qqhelper-passport-options-'));
  try {
    const db = openDb(dir);
    const own = upsertAccount('900001', 'fixture', 0, '');
    const other = upsertAccount('900002', 'other', 0, '');
    const old = { actFarmPassportFinal: false, actMinePassportFinal: true };
    saveOptions(own.id, 'farm', old);
    saveOptions(other.id, 'farm', old);
    const plugin = sharkPluginById('农场土地种植[戒]@1.6.3').id;
    const legacy = { enabled: false, rule: { fertilizeMode: '', fertilizeInterval: null, toolId_0_1: 33 } };
    const explicit = { enabled: false, rule: { fertilizeMode: 'time', fertilizeInterval: 0 } };
    saveOptions(own.id, 'shark', { [plugin]: legacy });
    saveOptions(other.id, 'shark', { [plugin]: explicit });
    db.close();
    const preload = join(dir, 'loopback.mjs');
    writeFileSync(preload, `import net from 'node:net';
import http from 'node:http';
import https from 'node:https';
import { syncBuiltinESMExports } from 'node:module';
const offline = () => { throw Error('Offline fixture'); };
http.request = https.request = http.get = https.get = globalThis.fetch = offline;
syncBuiltinESMExports();
const listen = net.Server.prototype.listen;
net.Server.prototype.listen = function(port, ...args) {
  this.once('listening', () => process.send(this.address().port));
  return listen.call(this, 0, '127.0.0.1', ...args);
};`);
    for (const phase of ['save','reload']) {
      const child = spawn(process.execPath, ['--import', 'tsx', '--import', pathToFileURL(preload).href, 'src/server.ts'], {
        cwd: fileURLToPath(new URL('../', import.meta.url)), windowsHide: true,
        stdio: ['ignore','ignore','pipe','ipc'], env: { ...process.env, QQHELPER_DATA: dir, QQHELPER_DESKTOP_ROOT: dir, PORT: '0' },
      });
      let errors = '';
      child.stderr.on('data', chunk => { errors += chunk; });
      const exit = once(child, 'exit');
      try {
        const ready = once(child, 'message', { signal: AbortSignal.timeout(15000) });
        const port = await Promise.race([ready.then(([port]) => port), exit.then(() => { throw Error(errors || 'server exited'); })]);
        const endpoint = 'http://127.0.0.1:' + port + '/api/accounts/';
        const rulesUrl = id => endpoint + id + '/shark';
        async function landRule(id) {
          const response = await fetch(rulesUrl(id));
          assert.equal(response.status, 200);
          return (await response.json()).config[plugin].rule;
        }
        const loaded = await landRule(own.id);
        assert.deepEqual([loaded.fertilizeMode, loaded.fertilizeInterval, loaded.toolId_0_1], ['stage', 30, 33]);
        const otherRule = await landRule(other.id);
        assert.deepEqual([otherRule.fertilizeMode, otherRule.fertilizeInterval], ['time', 0]);
        const disk = new DatabaseSync(join(dir, 'qqhelper.db'), {readOnly: true});
        try {
          const raw = id => JSON.parse(disk.prepare("SELECT value FROM settings WHERE account_id=? AND section='shark'").get(id).value)[plugin];
          if (phase === 'save') {
            assert.deepEqual(raw(own.id), legacy);
            const response = await fetch(rulesUrl(own.id) + '/' + encodeURIComponent(plugin), {
              method: 'PUT', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify({ rule: { delayHarvest: 17 } }),
            });
            assert.equal(response.status, 200);
          }
          const saved = raw(own.id).rule;
          assert.deepEqual([saved.fertilizeMode, saved.fertilizeInterval, saved.toolId_0_1, saved.delayHarvest], ['stage', 30, 33, 17]);
          assert.deepEqual(raw(other.id), explicit);
        } finally { disk.close(); }
        async function read(id) {
          const response = await fetch(endpoint + id);
          assert.equal(response.status, 200);
          return (await response.json()).options.farm;
        }
        if (phase === 'save') {
          const before = await read(own.id);
          assert.equal(before.actFarmPassportMasterFinal, false);
          assert.equal(before.actMinePassportMasterFinal, true);
          for (const farm of [{ actFarmPassportMasterFinal: true }, { actMinePassportMasterFinal: false }]) {
            const response = await fetch(endpoint + own.id + '/options', {
              method: 'PUT', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify({ farm }),
            });
            assert.equal(response.status, 200);
          }
        }
        const saved = await read(own.id), untouched = await read(other.id);
        for (const [key, value] of Object.entries(old)) {
          assert.equal(saved[key], value);
          assert.equal(untouched[key], value);
          const master = key.replace('Final','MasterFinal');
          assert.equal(saved[master], !value);
          assert.equal(untouched[master], value);
        }
      } finally {
        if (child.exitCode === null && child.signalCode === null) child.kill();
        await exit;
      }
    }
  } finally {
    rmSync(dir, { recursive: true, force: true, maxRetries: 3 });
  }
});
