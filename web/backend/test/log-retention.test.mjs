import assert from 'node:assert/strict';
import test from 'node:test';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { appendLog, openDb, pruneOldLogs, readLogs } from '../src/db.ts';

test('readLogs 返回最新 N 条并保持 1..N 编号，pruneOldLogs 按账号裁剪旧日志', () => {
  const dir = mkdtempSync(join(tmpdir(), 'qqhelp-log-prune-'));
  try {
    openDb(dir);
    for (let i = 1; i <= 150; i++) appendLog(1, 'farm', `acc1-${i}`);
    for (let i = 1; i <= 60; i++) appendLog(2, 'ranch', `acc2-${i}`);

    const latest5 = readLogs(1, null, 0, 5);
    assert.deepEqual(latest5.map((r) => r.id), [1, 2, 3, 4, 5]);
    assert.deepEqual(latest5.map((r) => r.text), ['acc1-146', 'acc1-147', 'acc1-148', 'acc1-149', 'acc1-150']);

    const deleted = pruneOldLogs(100);
    assert.equal(deleted, 50);

    const acc1All = readLogs(1, null, 0, 500);
    assert.equal(acc1All.length, 100);
    assert.equal(acc1All[0].text, 'acc1-51');
    assert.equal(acc1All[99].text, 'acc1-150');

    const acc2All = readLogs(2, null, 0, 500);
    assert.equal(acc2All.length, 60);
    assert.equal(acc2All[0].text, 'acc2-1');
  } finally {
    rmSync(dir, { recursive: true, force: true });
  }
});
