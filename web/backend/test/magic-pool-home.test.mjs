import assert from 'node:assert/strict';
import test from 'node:test';
import { CgiClient } from '../src/qq/cgi.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const pending = { ecode: 0, newData: '0' };
const ready = { ecode: 0, newData: 1, land: [] };
const success = data => ({ ok: true, data });

function workerWith(cgi) {
  const events = [];
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    cgi, session: { loggedIn: true, now: () => Date.now() },
    farm: { autoMagicPool: true }, ranchAuthRevision: 1,
    magicPoolHomeReadId: 0, magicPoolHomeAppliedId: 0, magicPoolFields: [],
    status: { farm: { magicPool: { lands: [] } } }, magicPoolPendingPlants: new Set(),
    noteAction() {}, log(_channel, line) { events.push(line); },
  });
  return { worker, events };
}

test('newData=0 用 NCMPHome 签名表单领高级洗练果实，随后重跑玄元和普通首页', async () => {
  const requests = [];
  let landReads = 0;
  const cgi = new CgiClient({
    now: () => 1_700_000_000_000, gtk: () => 88,
    async fetch(input, init) {
      const { pathname, searchParams } = new URL(input);
      const act = searchParams.get('act');
      requests.push({ pathname, method: init.method, act, body: Object.fromEntries(new URLSearchParams(init.body)) });
      if (act === '2010048') return Response.json(++landReads === 1 ? pending : ready);
      if (act === '2010013') return Response.json({ ecode: '0', add: '007' });
      if (act === '2309001') return Response.json({ ecode: 0, rankaward: 1, daycount: 0 });
      if (act === '2010026') return Response.json({ ecode: 0, dayGiftStamp: Math.floor(Date.now() / 1000), show: [] });
      return Response.json({ ecode: 0, daycount: 0 });
    },
  });
  const { worker, events } = workerWith(cgi);
  const result = await worker.readMagicPoolHome(() => true);
  assert.deepEqual(result.reply.data, ready);
  assert.deepEqual(requests.map(({ act }) => act), ['2309001', '2010048', '2010013', '2309001', '2010048', '2245001', '2010047', '2010044', '2010026', '2010045']);
  assert.deepEqual(requests[2], {
    pathname: '/cgi-bin/magicexchange', method: 'POST', act: '2010013', body: requests[1].body,
  });
  assert.deepEqual(Object.keys(requests[2].body).sort(), ['appid', 'farmKey', 'farmKey2', 'farmTime']);
  assert.deepEqual(events, ['领取高级洗练果实+007']);
});

test('高级洗练果实结果未知后只回读，持续的零标记不重发，停工和缺少明确标记均不领取', async () => {
  const calls = [];
  let page = pending;
  const { worker, events } = workerWith({
    async callNC(action) { calls.push(action); return success({ ecode: 0, rankaward: 1, dayGiftStamp: Math.floor(Date.now() / 1000) }); },
    async getMagicCrops() { calls.push('NCMPCrop'); return success({ ecode: 0, crop: [] }); },
    async getMagicLand() { calls.push('NCMPHome'); return success(page); },
    async claimMagicPoolRefineFruit() { calls.push('fruit'); return { ok: false, data: null }; },
  });
  await worker.readMagicPoolHome(() => false);
  assert.deepEqual(calls.splice(0), ['NCMPHome']);
  await worker.readMagicPoolHome(() => true);
  assert.deepEqual(calls.splice(0), ['NCMPXYHome', 'NCMPHome', 'fruit', 'NCMPXYHome', 'NCMPHome']);
  await worker.readMagicPoolHome(() => true);
  assert.deepEqual(calls.splice(0), ['NCMPXYHome', 'NCMPHome']);
  page = { ecode: 0, land: [] };
  await worker.readMagicPoolHome(() => true);
  assert.deepEqual(calls, ['NCMPXYHome', 'NCMPHome', 'NCMPMissionHome', 'NCMPHero', 'NCMPCrop', 'NCMPPKHome', 'NCMPHistory']);
  assert.deepEqual(events, []);
});

test('普通魔法池首页返回 -1 会清除土地，合并一分钟重试并走同一工作入口', async (t) => {
  t.mock.timers.enable({ apis: ['Date', 'setTimeout'], now: 1_700_000_000_000 });
  const calls = [];
  let reads = 0;
  const { worker } = workerWith({
    async callNC(action) { calls.push(action); return success({ ecode: 0, rankaward: 1, dayGiftStamp: Math.floor(Date.now() / 1000) }); },
    async getMagicCrops() { calls.push('NCMPCrop'); return success({ ecode: 0, crop: [] }); },
    async getMagicLand() {
      calls.push('NCMPHome');
      return reads++ === 0 ? { ok: false, data: { ecode: -1 } } : success(ready);
    },
  });
  worker.canWork = domain => domain === 'farm';
  worker.runMagicPoolHomeWork = async home => { calls.push(home); return true; };
  worker.magicPoolHome = { land: [{ landid: 1 }] };
  worker.magicPoolFields = [{ landId: 1 }];
  worker.status.farm.magicPool.lands = [{ landId: 1 }];
  assert.equal((await worker.readMagicPoolHome(() => true)).reply.data.ecode, -1);
  assert.equal(worker.magicPoolHome, undefined);
  assert.deepEqual(worker.magicPoolFields, []);
  assert.deepEqual(worker.status.farm.magicPool.lands, []);
  t.mock.timers.tick(59_999);
  assert.equal(await worker.readMagicPoolHome(() => true), undefined);
  assert.deepEqual(calls, ['NCMPXYHome', 'NCMPHome']);
  t.mock.timers.tick(1);
  await worker.magicPoolHomeQueue;
  await new Promise(resolve => setImmediate(resolve));
  assert.deepEqual(calls, [
    'NCMPXYHome', 'NCMPHome', 'NCMPXYHome', 'NCMPHome', 'NCMPMissionHome', 'NCMPHero', 'NCMPCrop', 'NCMPPKHome', 'NCMPHistory', ready,
  ]);
  assert.equal(worker.magicPoolHomeRetry, undefined);
});

test('无效首页不会触发领取，领奖回包按原文确认并显示数量', async () => {
  for (const [homeCode, giftCode, add, expectedCalls, expectedLogs] of [
    ['00', '0', '9', 0, []], ['-0', '0', '9', 0, []],
    ['0', '00', 5, 1, []], ['0', '-0', 5, 1, []],
    ['0', '0', 0, 1, ['领取高级洗练果实+0']], [0, 0, undefined, 1, ['领取高级洗练果实+']],
  ]) {
    let calls = 0;
    let reads = 0;
    const { worker, events } = workerWith({
      async callNC() { return success({ ecode: 0, rankaward: 1, dayGiftStamp: Math.floor(Date.now() / 1000) }); },
      async getMagicCrops() { return success({ ecode: 0, crop: [] }); },
      async getMagicLand() { return success(reads++ ? ready : { ...pending, ecode: homeCode, land: [] }); },
      async claimMagicPoolRefineFruit() { calls++; return success({ ecode: giftCode, add }); },
    });
    const result = await worker.readMagicPoolHome(() => true);
    if (!expectedCalls) assert.equal(result.reply.ok, false);
    assert.equal(calls, expectedCalls);
    assert.deepEqual(events, expectedLogs);
  }
});

test('零级祭坛启用后用同一首页地址提交 id=1，采用返回的土地且本次只提交一笔', async () => {
  for (const [working, receiptCode] of [[true, '0'], [true, '00'], [false, '0']]) {
    const forms = [];
    const first = { ecode: 0, level: 0, newData: 1 };
    const activated = { ecode: receiptCode, level: 1, newData: 1, land: [] };
    const cgi = new CgiClient({
      now: () => 1700000000000, gtk: () => 88,
      async fetch(url, init) {
        const act = new URL(url).searchParams.get('act');
        if (act !== '2010048') return Response.json({ ecode: 0, rankaward: 1, daycount: 0, dayGiftStamp: Math.floor(Date.now() / 1000) });
        const form = new URLSearchParams(init.body);
        forms.push(form.get('id'));
        return Response.json(form.has('id') ? activated : first);
      },
    });
    const { worker } = workerWith(cgi);
    const result = await worker.readMagicPoolHome(() => working);
    assert.deepEqual(forms, working ? [null, '1'] : [null]);
    assert.deepEqual(result.reply.data, working ? activated : first);
    assert.equal(result.reply.ok, !working || receiptCode === '0');
  }
});

test('魔法池先预读守卫与库存，竞技场上阵直接用本轮名单', async () => {
  const calls = [];
  const page = { ...ready, show: [19], teamshow: [] };
  const now = Date.parse('2026-12-07T12:00:00+08:00');
  const { worker } = workerWith({
    async callNC(action) {
      calls.push(action);
      if (action === 'NCMPHero') return success({ ecode: 0, hero: [{ heroIndex: 19, heroId: 3, attack: 120 }] });
      if (action === 'NCMPPKHome') return success({ ecode: 0, dayGiftStamp: now / 1000, show: [0] });
      return success({ ecode: 0, rankaward: 1 });
    },
    async getMagicLand() { calls.push('NCMPHome'); return success(page); },
    async getMagicCrops() { calls.push('NCMPCrop'); return success({ ecode: 0, crop: [] }); },
    async callNCOnce(action, params) { calls.push([action, params]); return success({ ecode: 0 }); },
  });
  worker.session.now = () => now;
  worker.gamedata = { magicHeroName: () => '大圣' };
  await worker.readMagicPoolHome(() => true);
  assert.deepEqual(calls, [
    'NCMPXYHome', 'NCMPHome', 'NCMPMissionHome', 'NCMPHero', 'NCMPCrop', 'NCMPPKHome',
    ['NCMPPKPutOnHeros', { index: 19, cmd: 'up' }], 'NCMPHistory',
  ]);
});
