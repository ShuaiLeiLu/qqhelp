import assert from 'node:assert/strict';
import { setImmediate } from 'node:timers/promises';
import test from 'node:test';
import {
  withAccountKeyedLock, withMagicEquipment, withPastureTreasury, withStorageWorkLock,
} from '../src/workers/nativeLocks.ts';

async function checkFifo(lock, independent) {
  const gate = Promise.withResolvers();
  const trace = [];
  const first = lock(async () => {
    trace.push('first entered');
    await gate.promise;
    trace.push('first left');
    return 1;
  });
  const second = lock(async () => {
    trace.push('second');
    return 2;
  });
  const third = lock(async () => {
    trace.push('third');
    return 3;
  });
  const completed = Promise.all([first, second, third]);
  try {
    const other = independent(async () => { trace.push('independent'); });
    await setImmediate();
    assert.deepEqual(trace, ['first entered', 'independent']);
    await other;
  } finally {
    gate.resolve();
    await completed;
  }
  assert.deepEqual(await completed, [1, 2, 3]);
  assert.deepEqual(trace, ['first entered', 'independent', 'first left', 'second', 'third']);
}

test('account locks are FIFO per scope and key and allow different keys to run', async () => {
  const lock = fn => withAccountKeyedLock('claims', 'account:reward', fn);
  await checkFifo(lock, fn => withAccountKeyedLock('claims', 'account:other', fn));
  await checkFifo(lock, fn => withAccountKeyedLock('inventory', 'account:reward', fn));
});

test('a rejected operation releases the lock for already queued and later calls', async () => {
  const lock = fn => withAccountKeyedLock('claims', 'rejected', fn);
  const failure = new Error('fixture');
  const first = assert.rejects(lock(async () => { throw failure; }), { message: failure.message });
  const second = lock(async () => 'queued');
  await first;
  assert.equal(await second, 'queued');
  await assert.rejects(lock(() => { throw failure; }), { message: failure.message });
  assert.equal(await lock(async () => 'later'), 'later');
});

test('pasture treasury calls share a queue for the same CGI object', async () => {
  const cgi = {};
  const otherCgi = {};
  await checkFifo(fn => withPastureTreasury(cgi, fn), fn => withPastureTreasury(otherCgi, fn));
});

test('magic equipment calls share a queue for the same CGI object', async () => {
  const cgi = {};
  await checkFifo(fn => withMagicEquipment(cgi, fn), fn => withMagicEquipment({}, fn));
  await checkFifo(fn => withMagicEquipment(cgi, fn), fn => withPastureTreasury(cgi, fn));
});

test('storage calls share a queue per account and tab', async () => {
  const lock = fn => withStorageWorkLock(1, 'crop', fn);
  await checkFifo(lock, fn => withStorageWorkLock(1, 'fish', fn));
  await checkFifo(lock, fn => withStorageWorkLock(2, 'crop', fn));
});
