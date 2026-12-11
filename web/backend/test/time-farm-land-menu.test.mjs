import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

test('时光农地右键按原始编号单地翻地，结果明确或不明都回读地块', async (t) => {
  const calls = [];
  const now = 1_800_000_000;
  const uid = '80000000000000001';
  let timeout = false;
  let lands = [{ landid: 57, a: 6, b: 6 }, { landid: '103', a: 6, b: 7 }];
  const session = {
    qq: '900001', uId: uid, loggedIn: true, now: () => now * 1000, farmNow: () => now * 1000,
    authMode: () => 'oauth', gtk: () => '1234',
    async fetch(url, init) {
      const address = new URL(url);
      const act = address.searchParams.get('act');
      const form = Object.fromEntries(new URLSearchParams(init.body));
      calls.push({ path: address.pathname, act, form });
      if (act === 'index') return Response.json({ ecode: 0, res: { farmlandstatus: lands } });
      if (act === 'dig') {
        lands = lands.map(row => String(row.landid) === form.landid ? { ...row, a: 0, b: 0 } : row);
        if (timeout) throw new Error('未收到翻地回包');
        return Response.json({ ecode: '0' });
      }
      assert.fail(`Unexpected request ${address.pathname} ${act}`);
    },
  };
  const catalog = { crop: id => ({ id, name: `种子${id}` }) };
  const worker = new AccountWorker(1, session, new CgiClient(session, ''), catalog, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, autoWorkAfterLogin: false, enablePacing: false });
  t.after(() => worker.clearRanchSession());
  const act = (label, targetId) => worker.executePopupAction(label, 'farm', { menu: 'FarmMenu', timeLand: true, targetId });
  assert.equal((await act('翻地刷经验', 103)).ok, false);
  assert.equal((await worker.executePopupAction('翻地', 'farm', { timeLand: true, targetId: 103 })).ok, false);
  assert.deepEqual(calls, []);
  assert.equal((await act('翻地', 2)).ok, false);
  assert.deepEqual(calls.splice(0).map(call => call.act), ['index']);

  const earlier = Promise.withResolvers();
  const earlierWork = worker.farmEngine.withTimeLands(() => earlier.promise);
  const request = act('翻地', 103);
  assert.equal((await act('翻地', 57)).ok, false);
  assert.deepEqual(calls, []);
  earlier.resolve();
  await earlierWork;
  assert.equal((await request).ok, true);
  assert.deepEqual(calls.splice(0).map(({ path, act, form }) => [path, act, form.landid]), [
    ['/cgi-bin/cgi_farm_time_space', 'index', undefined], ['/cgi-bin/cgi_farm_time_space', 'dig', '103'],
    ['/cgi-bin/cgi_farm_time_space', 'index', undefined],
  ]);
  assert.deepEqual(worker.snapshot().farm.timeLands.map(({ landId, seedName }) => [landId, seedName]), [[57, '种子6'], [103, '空地']]);

  timeout = true;
  const unknown = await act('翻地', 57);
  assert.equal(unknown.ok, false);
  assert.match(unknown.message, /翻地结果未确认/);
  assert.deepEqual(calls.map(({ act, form }) => [act, form.landid]), [['index', undefined], ['dig', '57'], ['index', undefined]]);
  assert.equal(worker.snapshot().farm.timeLands[0].state, '空地');

  calls.length = 0;
  const untilLogout = Promise.withResolvers();
  const blocker = worker.farmEngine.withTimeLands(() => untilLogout.promise);
  const queued = act('翻地', 103);
  worker.clearRanchSession();
  untilLogout.resolve();
  await blocker;
  assert.equal((await queued).ok, false);
  assert.deepEqual(calls, []);
});
