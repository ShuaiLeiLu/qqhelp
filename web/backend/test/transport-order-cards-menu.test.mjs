import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { buildFarmSign } from '../src/qq/session.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const now = 1_800_000_000;
const path = (name) => `/cgi-bin/cgi_farm_order_${name}`;

function fixture(t, overrides = {}) {
  const calls = [];
  let clock = now;
  let writeReply = { ecode: '0' };
  const row = { level: 7, condition: [{ type: 5, itemid: 40, num: 3 }], reward: [{ type: 39, num: 20 }],
    timestamp: now + 2000, canRefreshTime: now + 3601, ...overrides.row };
  const home = { ecode: 0, freeCDTimes: 1, CDTool: 4, ...overrides.cards, info: [null, row] };
  const session = {
    qq: '900001', uId: '80000000000000001', loggedIn: true, now: () => now * 1000, farmNow: () => clock * 1000,
    authMode: () => 'oauth', gtk: () => '1234',
    async fetch(address, init) {
      const url = new URL(address);
      const form = Object.fromEntries(new URLSearchParams(init.body));
      calls.push({ path: url.pathname, form });
      if (url.pathname === path('index')) return Response.json(home);
      if (writeReply instanceof Error) throw writeReply;
      return Response.json(writeReply);
    },
  };
  const worker = new AccountWorker(1, session, new CgiClient(session, ''), { crop: id => ({ name: `种子${id}` }) }, { push() {} },
    FARM_DEFAULTS, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false });
  t.after(() => worker.clearRanchSession());
  return { calls, worker, home, row, setClock: value => { clock = value; }, setReply: value => { writeReply = value; },
    run: (label, expectedOrder) => worker.executePopupAction(label, 'farm', { menu: 'OrderMenu', targetId: 2, expectedOrder }) };
}

test('运输右键使用刷新卡取较晚的冷却，按一小时向上取整，优先使用免费卡并拒绝旧选择', async (t) => {
  const { calls, worker, home, run } = fixture(t);
  assert.equal(worker.canWork('farm'), false);
  worker.hydrateTransportOrders(home);
  const signature = worker.snapshot().farm.orders[0].signature;
  const [applied, duplicate] = await Promise.all([run('使用刷新卡', signature), run('使用刷新卡', signature)]);
  assert.deepEqual(applied, { ok: true, message: '订单 #2 使用刷新卡 ×2' });
  assert.equal(duplicate.ok, false);
  assert.deepEqual(calls.map(call => call.path), [path('index'), path('freecd')]);
  assert.deepEqual(calls[1].form, { ...buildFarmSign(now), appid: '353', level: '2', num: '2' });
  const { orders, transportCards } = worker.snapshot().farm;
  assert.deepEqual(transportCards, { free: 0, paid: 3 });
  assert.deepEqual(orders.map(({ idx, level, readyAt, refreshAt }) => [idx, level, readyAt, refreshAt]), [[2, 7, now + 2000, now - 3599]]);
});

test('运输刷新严格跨过两个时间门槛，订单变化时拒绝旧选择，明确拒绝后回读', async (t) => {
  const { calls, worker, home, row, run, setClock, setReply } = fixture(t);
  setClock(now + 3601);
  assert.match((await run('刷新订单')).message, /尚未到刷新时间/);
  assert.deepEqual(calls.splice(0).map(call => call.path), [path('index')]);

  const expected = worker.snapshot().farm.orders[0].signature;
  setClock(now + 3602);
  row.condition[0].num = 4;
  assert.match((await run('刷新订单', expected)).message, /订单已变化/);
  assert.deepEqual(calls.splice(0).map(call => call.path), [path('index')]);

  setReply({ ecode: -1, direction: '暂不可刷新' });
  assert.deepEqual(await run('刷新订单', worker.snapshot().farm.orders[0].signature), { ok: false, message: '暂不可刷新' });
  assert.deepEqual(calls.map(call => call.path), [path('index'), path('refresh'), path('index')]);
  assert.deepEqual(calls[1].form, { ...buildFarmSign(now), appid: '353', level: '2' });
  assert.equal(home.info[1].condition[0].num, 4);
});

test('刷新卡库存不足时按库存提交，回包不明只回读且保留确认余额', async (t) => {
  const settings = { cards: { freeCDTimes: 0, CDTool: 1 }, row: { timestamp: now + 14_400 } };
  const { calls, worker, run, setReply } = fixture(t, settings);
  setReply(new Error('未收到应答'));
  assert.equal((await run('使用刷新卡')).ok, false);
  assert.deepEqual(calls.splice(0).map(call => [call.path, call.form.num]), [[path('index'), undefined], [path('freecd'), '1'], [path('index'), undefined]]);
  assert.deepEqual(worker.snapshot().farm.transportCards, { free: 0, paid: 1 });
  assert.equal(worker.snapshot().farm.orders[0].readyAt, now + 14_400);

  setReply({ ecode: 0 });
  assert.equal((await run('使用刷新卡')).ok, true);
  assert.deepEqual(worker.snapshot().farm.transportCards, { free: 0, paid: 0 });
  assert.equal(worker.snapshot().farm.orders[0].readyAt, now + 10_800);
  assert.equal(worker.snapshot().farm.orders[0].refreshAt, now + 3601);
});
