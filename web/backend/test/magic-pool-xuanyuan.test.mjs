import assert from 'node:assert/strict';
import test from 'node:test';
import { AutomaticWorkSuspended, CgiClient } from '../src/qq/cgi.ts';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { claimDesktopXuanyuan } from '../src/workers/modules/magicPoolXuanyuan.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

test('玄元原表单依次领取上期排行、未领日奖和已达门槛的周奖', async () => {
  const requests = [];
  const received = [];
  const cgi = new CgiClient({
    qq: '910058', uId: '80000000000000009', now: () => 1_700_000_000_000,
    farmNow: () => 1_700_000_000_000, gtk: () => 1,
    async fetch(url, init) {
      const { pathname, searchParams } = new URL(url);
      const act = searchParams.get('act');
      const id = new URLSearchParams(init.body).get('id');
      requests.push([pathname, act, id]);
      if (act === '2309001') return Response.json({ ecode: 0, rankaward: '0', daycount: 15, dayaward: 10, weekscore: 1400 });
      if (act === '2309002' && id === '3') return Response.json({ ecode: -3 });
      return Response.json({ ecode: 0, pkg: [{ name: '点券', num: '15' }] });
    },
  });
  assert.deepEqual(await claimDesktopXuanyuan({ cgi, active: () => true, onClaim: (...args) => received.push(args) }), { daycount: 15 });
  const exchange = '/cgi-bin/magicexchange';
  assert.deepEqual(requests, [
    ['/cgi-bin/magicquery', '2309001', null], [exchange, '2309003', '0'],
    [exchange, '2309004', '3'], [exchange, '2309004', '1'],
    [exchange, '2309002', '4'], [exchange, '2309002', '3'], [exchange, '2309002', '2'], [exchange, '2309002', '1'],
  ]);
  assert.deepEqual(received, [
    ['玄元上期排行奖励', 0, '点券×15'], ['玄元每日次数奖励', 3, '点券×15'], ['玄元每日次数奖励', 1, '点券×15'],
    ['玄元每周积分奖励', 4, '点券×15'], ['玄元每周积分奖励', 2, '点券×15'], ['玄元每周积分奖励', 1, '点券×15'],
  ]);
});

test('玄元成功回包的缺失计数和领奖字段按零处理，暂停时不发送首页', async () => {
  const data = { ecode: 0, daycount: 15, weekscore: 499 };
  const queries = [];
  const claims = [];
  const cgi = {
    async callNC(action) { queries.push(action); return { ok: true, data }; },
    async callNCOnce(action, params) { claims.push([action, params.id]); return { ok: false, data: { ecode: -1 } }; },
  };
  const context = { cgi, active: () => false, onClaim: () => assert.fail('unexpected claim event') };
  await claimDesktopXuanyuan(context);
  assert.deepEqual(queries, []);
  assert.deepEqual(await claimDesktopXuanyuan({ ...context, active: () => true }), { daycount: 15 });
  assert.deepEqual(queries, ['NCMPXYHome']);
  assert.deepEqual(claims.splice(0), [['NCMPXYGetDailyLastGift', 0], ...[3, 2, 1].map(id => ['NCMPXYGetDailyGift', id])]);
  Object.assign(data, { daycount: 4, dayaward: 0, rankaward: 1 });
  await claimDesktopXuanyuan({ ...context, active: () => true });
  assert.deepEqual(queries, ['NCMPXYHome', 'NCMPXYHome']);
  assert.deepEqual(claims, []);
  delete data.daycount;
  assert.deepEqual(await claimDesktopXuanyuan({ ...context, active: () => true }), { daycount: 0 });
});

test('玄元按原版字段位宽选择奖档，确认用文本并保留奖励原文数量', async () => {
  const calls = [];
  const claims = [];
  const cgi = new CgiClient({
    qq: '910058', uId: '80000000000000009', now: () => 1_700_000_000_000, gtk: () => 1,
    async fetch(url, init) {
      const act = new URL(url).searchParams.get('act');
      const id = new URLSearchParams(init.body).get('id');
      calls.push([act, id]);
      if (act === '2309001') return new Response('{"ecode":0.25,"rankaward":4294967296,"daycount":9007199254741007,"dayaward":4294967306,"weekscore":9007199254742392}');
      return Response.json({ ecode: id === '3' ? '00' : '0', pkg: [{ name: '点券', num: '0015' }] });
    },
  });
  cgi.setPacing(false);
  assert.deepEqual(await claimDesktopXuanyuan({ cgi, active: () => true,
    onDaycount: count => calls.push(['计数', count]), onClaim: (...args) => claims.push(args),
  }), { daycount: 15 });
  assert.deepEqual(calls, [['2309001', null], ['计数', 15], ['2309004', '3'], ['2309004', '1'],
    ['2309002', '4'], ['2309002', '3'], ['2309002', '2'], ['2309002', '1']]);
  assert.deepEqual(claims, [['玄元每日次数奖励', 1, '点券×0015'], ['玄元每周积分奖励', 4, '点券×0015'],
    ['玄元每周积分奖励', 2, '点券×0015'], ['玄元每周积分奖励', 1, '点券×0015']]);
});

test('玄元周积分在五档边界按降序派发，原版桌面路径不检查 weekaward', async () => {
  for (const [score, expected] of [
    [499, []], [500, [1]], [799, [1]], [800, [2, 1]],
    [1199, [2, 1]], [1200, [3, 2, 1]], [1399, [3, 2, 1]],
    [1400, [4, 3, 2, 1]], [1599, [4, 3, 2, 1]], [1600, [5, 4, 3, 2, 1]],
  ]) {
    const ids = [];
    const cgi = {
      async callNC() { return { ok: true, data: { ecode: 0, rankaward: 1, weekscore: score, weekaward: 11111 } }; },
      async callNCOnce(action, { id }) {
        assert.equal(action, 'NCMPXYGetWeeklyGift');
        ids.push(id);
        return { ok: false, data: { ecode: -3 } };
      },
    };
    await claimDesktopXuanyuan({ cgi, active: () => true, onClaim: () => assert.fail('拒绝回包不可计作领奖') });
    assert.deepEqual(ids, expected, String(score));
  }
});

test('玄元写入结果不明后结束本批，等待下一次首页', async () => {
  const unknown = { ok: false, data: { ecode: -10000 } };
  const writes = [];
  const cgi = {
    async callNC() { return { ok: true, data: { ecode: 0, rankaward: 0, daycount: 15, dayaward: 0, weekscore: 1600 } }; },
    async callNCOnce(action, params) { writes.push([action, params]); return unknown; },
  };
  const result = await claimDesktopXuanyuan({ cgi, active: () => true, onClaim: () => assert.fail('unexpected claim event') });
  assert.deepEqual(result, { daycount: 15, stopped: unknown });
  assert.deepEqual(writes, [['NCMPXYGetDailyLastGift', { id: 0 }]]);
});

test('魔法池首页按请求顺序执行，工作时先完成玄元领奖，停工读取保留已确认的配额', async () => {
  const { promise: claimStarted, resolve: startClaim } = Promise.withResolvers();
  const { promise: claimReply, resolve: finishClaim } = Promise.withResolvers();
  const calls = [];
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    ranchAuthRevision: 1, magicPoolHomeReadId: 0,
    session: { loggedIn: true, now: () => 1_700_000_000_000 },
    noteAction() {}, log() {},
    cgi: {
      async callNC(action) { calls.push(action); return { ok: true, data: { ecode: 0, rankaward: 1, daycount: 10, dayaward: 1 } }; },
      async callNCOnce(action, fields) { calls.push([action, fields]); startClaim(); return claimReply; },
      async getMagicLand() { calls.push('NCMPHome'); return { ok: true, data: { ecode: 0, land: [] } }; },
    },
  });
  const first = worker.readMagicPoolHome(() => true);
  await claimStarted;
  const second = worker.readMagicPoolHome(() => false);
  assert.deepEqual(calls, ['NCMPXYHome', ['NCMPXYGetDailyGift', { id: 2 }]]);
  finishClaim({ ok: true, data: { ecode: 0 } });
  const [working, paused] = await Promise.all([first, second]);
  assert.deepEqual(calls, ['NCMPXYHome', ['NCMPXYGetDailyGift', { id: 2 }], 'NCMPHome', 'NCMPHome']);
  assert.equal(working.readId, 1);
  assert.equal(paused.readId, 2);
  assert.equal(worker.magicPoolXuanyuanDaycount, 10);
});

test('玄元读取期间切换授权时，旧请求不写奖励也不读取魔法池首页', async () => {
  const { promise: readStarted, resolve: startRead } = Promise.withResolvers();
  const { promise: overview, resolve: finishRead } = Promise.withResolvers();
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    ranchAuthRevision: 1, magicPoolHomeReadId: 0,
    session: { loggedIn: true, now: () => 1_700_000_000_000 },
    cgi: {
      async callNC() { startRead(); return overview; },
      async callNCOnce() { assert.fail('unexpected claim under new authorization'); },
      async getMagicLand() { assert.fail('unexpected read from stale request'); },
    },
  });
  const pending = worker.readMagicPoolHome(() => true);
  await readStarted;
  worker.ranchAuthRevision++;
  finishRead({ ok: true, data: { ecode: 0, rankaward: 0 } });
  assert.equal(await pending, undefined);
});

test('已确认的玄元计数在后续档位暂停时仍留在当前授权', async () => {
  const calls = [];
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    ranchAuthRevision: 1, magicPoolHomeReadId: 0, magicPoolXuanyuanDaycount: 0,
    session: { loggedIn: true },
    cgi: {
      async callNC(action) { calls.push(action); return { ok: true, data: { ecode: 0, rankaward: 1, daycount: 10 } }; },
      async callNCOnce(action, fields) { calls.push([action, fields.id]); throw new AutomaticWorkSuspended(); },
      async getMagicLand() { calls.push('NCMPHome'); return { ok: true, data: { ecode: 0, land: [] } }; },
    },
  });
  await worker.readMagicPoolHome(() => true);
  assert.equal(worker.magicPoolXuanyuanDaycount, 10);
  assert.deepEqual(calls, ['NCMPXYHome', ['NCMPXYGetDailyGift', 2], 'NCMPHome']);
});

test('切换授权后清空魔法池面板，旧玄元回包无法回填新会话', async () => {
  const started = Promise.withResolvers();
  const oldHome = Promise.withResolvers();
  const session = { qq: '910058', uId: '80000000000000009', loggedIn: true,
    now: () => 1_700_000_000_000, authMode: () => 'oauth' };
  const cgi = new CgiClient(session);
  cgi.callNC = async () => { started.resolve(); return oldHome.promise; };
  cgi.getMagicLand = async () => assert.fail('旧账号请求读到了新会话');
  const worker = new AccountWorker(1, session, cgi, {}, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
  Object.assign(worker.status.farm.magicPool, { altarLevel: 4, towerLayer: 3, maxTowerLayer: 8,
    lands: [{ landId: 1 }], heroes: [{ id: 1 }], arena: { score: 10 } });
  worker.magicPoolXuanyuanDaycount = 9;
  const pending = worker.readMagicPoolHome(() => true);
  await started.promise;
  Object.assign(session, { qq: '910059', uId: '80000000000000010' });
  worker.clearRanchSession();
  oldHome.resolve({ ok: true, data: { ecode: 0, rankaward: 1, daycount: 15 } });
  assert.equal(await pending, undefined);
  assert.equal(worker.magicPoolXuanyuanDaycount, 0);
  assert.deepEqual(worker.status.farm.magicPool, { altarLevel: 0, towerLayer: 0, maxTowerLayer: 0, lands: [], heroes: [] });
});
