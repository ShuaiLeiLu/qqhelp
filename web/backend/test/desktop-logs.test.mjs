import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { once } from 'node:events';
import { mkdirSync, mkdtempSync, rmSync, symlinkSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { fileURLToPath, pathToFileURL } from 'node:url';
import { openDb, upsertAccount } from '../src/db.ts';
import { readDesktopLogRtf } from '../src/desktopLogRtf.ts';

test('原版富文本日志按字体代码页解码，并保留颜色、段落和组内样式', () => {
  const input = String.raw`{\urtf1\ansi\ansicpg65001\deff0{\fonttbl{\f0\fcharset0\cpg437 System;}{\f1\fcharset134 System;}}
{\colortbl ;\red255\green0\blue0;\red0\green0\blue255;}{\*\generator private;}
\pard\cf1\f0\b 00:20:00: \'82\par
\cf2\b0 00:19:00: \f1\'c4\'c1\'b3\'a1 {\i\ul \{A\}} \\ \uc2\u20013\'d6\'d0\u-10179??\u-8704??
{\object\bin5 ab}cd}\par}`;
  const [first, second] = readDesktopLogRtf(Buffer.from(input));
  assert.deepEqual(first, [{ text: '00:20:00: é', color: '#ff0000', bold: true, italic: false, underline: false }]);
  assert.deepEqual(second, [
    { text: '00:19:00: 牧场 ', color: '#0000ff', bold: false, italic: false, underline: false },
    { text: '{A}', color: '#0000ff', bold: false, italic: true, underline: true },
    { text: ' \\ 中😀', color: '#0000ff', bold: false, italic: false, underline: false },
  ]);
  assert.throws(() => readDesktopLogRtf(Buffer.from(String.raw`{\rtf1 broken`)), /尚未写完/);
});

test('原版日志接口从对应 QQ 的文件保留顺序和时分秒，翻页时检测快照更换', async () => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-desktop-log-'));
  const root = join(directory, 'desktop');
  const db = openDb(directory);
  const own = upsertAccount('900014', '农场', 0, '');
  const other = upsertAccount('900015', '牧场', 0, '');
  db.close();
  for (const { qq } of [own, other]) mkdirSync(join(root, qq), { recursive: true });
  const farmPath = join(root, own.qq, 'NCLog.txt');
  const farm = Buffer.concat([Buffer.from('00:02:00: '), Buffer.from('c5a9b3a1c8d5d6be', 'hex'),
    Buffer.from('\r\n' + Array.from({ length: 200 }, (_, index) => `23:59:00: record ${index + 1}\r\n`).join(''))]);
  writeFileSync(farmPath, farm);
  writeFileSync(join(root, other.qq, 'MCLog.txt'), Buffer.from('\ufeff12:00:00: 牧场记录 token=example\r\n', 'utf16le'));
  writeFileSync(join(root, own.qq, '农场日志.rtf'), String.raw`{\rtf1\ansi\ansicpg936{\colortbl;\red255\green0\blue0;\red0\green0\blue255;}
\pard\cf1 00:02:00: \'c5\'a9\'b3\'a1\par
\cf1 00:01:00: to\cf2 ken=private\par}`);

  const preload = join(directory, 'offline.mjs');
  writeFileSync(preload, `import net from 'node:net';
import https from 'node:https';
import { syncBuiltinESMExports } from 'node:module';
https.request = () => { throw new Error('External requests disabled for this test'); };
syncBuiltinESMExports();
const listen = net.Server.prototype.listen;
net.Server.prototype.listen = function(port, ...rest) {
  if (typeof port !== 'number') return listen.call(this, port, ...rest);
  this.once('listening', () => process.send(this.address().port));
  return listen.call(this, 0, '127.0.0.1', ...rest);
};`);
  const child = spawn(process.execPath, ['--import', 'tsx', '--import', pathToFileURL(preload).href, 'src/server.ts'], {
    cwd: fileURLToPath(new URL('../', import.meta.url)), windowsHide: true,
    env: { ...process.env, PORT: '0', QQHELPER_DATA: directory, QQHELPER_DESKTOP_ROOT: root,
      QQHELP_ADMIN_USER: 'log_admin', QQHELP_ADMIN_PASS: 'example-log-password', QQHELP_PUBLIC_ORIGIN: '' },
    stdio: ['ignore','ignore','ignore','ipc'],
  });
  try {
    const [port] = await Promise.race([
      once(child, 'message', { signal: AbortSignal.timeout(15000) }),
      once(child, 'exit').then(([code]) => { throw Error('日志测试服务启动失败 ' + code); }),
    ]);
    const origin = `http://127.0.0.1:${port}`;
    const login = await fetch(origin + '/api/auth/login', {
      method: 'POST', headers: { Origin: origin, 'Content-Type': 'application/json' },
      body: JSON.stringify({ username: 'log_admin', password: 'example-log-password' }),
    });
    assert.equal(login.status, 200);
    const cookie = login.headers.get('set-cookie').split(';')[0];
    const desktopLogs = (id, query) => fetch(origin + '/api/accounts/' + id + '/log/desktop?' + query, {
      headers: { Cookie: cookie },
    });
    const page = await desktopLogs(own.id, 'channel=farm').then(response => response.json());
    assert.equal(page.file, 'NCLog.txt');
    assert.equal(page.rows.length, 200);
    assert.equal(page.rows[0], '00:02:00: 农场日志');
    assert.equal(page.rows.at(-1), '23:59:00: record 199');
    assert.equal(page.previousOffset, null);
    assert.equal(page.nextOffset, 200);
    const nextQuery = `channel=farm&offset=${page.nextOffset}&version=${page.version}`;
    const next = await desktopLogs(own.id, nextQuery).then(response => response.json());
    assert.deepEqual(next.rows, ['23:59:00: record 200']);
    assert.equal(next.previousOffset, 0);
    assert.equal(next.nextOffset, null);
    assert.equal((await desktopLogs(other.id, 'channel=farm')).status, 404);
    assert.equal((await desktopLogs(own.id, 'channel=ranch')).status, 404);
    const ranch = await desktopLogs(other.id, 'channel=ranch').then(response => response.json());
    assert.deepEqual(ranch.rows, ['12:00:00: 牧场记录 token=<redacted:len=7>']);
    const rich = await desktopLogs(own.id, 'channel=farm&format=rtf').then(response => response.json());
    assert.equal(rich.file, '农场日志.rtf');
    assert.deepEqual(rich.rows, ['00:02:00: 农场', '00:01:00: token=<redacted:len=7>']);
    assert.equal(rich.richRows[0][0].color, '#ff0000');
    assert.deepEqual(rich.richRows[1], [{ text: '00:01:00: token=<redacted:len=7>' }]);
    assert.equal((await desktopLogs(own.id, 'channel=farm&format=html')).status, 400);
    assert.equal((await desktopLogs(other.id, 'channel=farm&format=rtf')).status, 404);
    assert.equal((await desktopLogs(own.id, 'channel=system')).status, 400);
    assert.equal((await desktopLogs(own.id, 'channel=farm&offset=-1')).status, 400);
    assert.equal((await desktopLogs('invalid', 'channel=farm')).status, 404);
    writeFileSync(farmPath, Buffer.concat([Buffer.from('00:03:00: newer\r\n'), farm]));
    assert.equal((await desktopLogs(own.id, nextQuery)).status, 409);
    const newest = await desktopLogs(own.id, 'channel=farm').then(response => response.json());
    assert.equal(newest.rows[0], '00:03:00: newer');
    rmSync(farmPath);
    symlinkSync(join(root, other.qq, 'MCLog.txt'), farmPath);
    const symlink = await desktopLogs(own.id, 'channel=farm');
    assert.equal(symlink.status, 422);
    assert.doesNotMatch(JSON.stringify(await symlink.json()), /牧场记录|MCLog/);
  } finally {
    if (child.exitCode === null) {
      const exited = once(child, 'exit');
      child.kill();
      await exited;
    }
    rmSync(directory, { recursive: true, force: true });
  }
});
