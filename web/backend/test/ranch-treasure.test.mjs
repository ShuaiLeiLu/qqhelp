import assert from 'node:assert/strict';
import { test } from 'node:test';
import { CgiClient } from '../src/qq/cgi.ts';
import { RanchTreasure } from '../src/workers/modules/ranchTreasure.ts';

const start = 1927863000;
const uid = '80000000000000501';
const plot = (id, type, status = 0, stamp = 0) => ({ id, type, status, stamp });
const home = (land, level = 1, vt1033 = 1, vt1029 = 0) => ({ ecode: 0, land, level, vt1033, vt1029, times: 0 });

function tester(replies) {
  const requests = [];
  const notes = [];
  const state = { now: start, active: true };
  const session = {
    now: () => state.now * 1000, ranchNow: () => state.now * 1000, uId: uid, authMode: () => 'oauth', gtk: () => '',
    async fetch(url, init) {
      const parsed = new URL(url);
      const act = Number(parsed.searchParams.get('act'));
      const form = Object.fromEntries(new URLSearchParams(init.body));
      requests.push([act, form]);
      assert.ok(replies[act]?.length, `收到额外请求 ${act}`);
      const reply = await replies[act].shift();
      return reply instanceof Response ? reply : Response.json(reply);
    },
  };
  const cgi = new CgiClient(session, '');
  cgi.setPacing(false);
  const ctx = {
    cgi, now: () => state.now, active: () => state.active,
    check: (reply) => !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil,
    note: (...args) => notes.push(args),
  };
  const treasure = new RanchTreasure();
  return {
    state, requests, notes, forms: () => requests.map(([act, body]) => [act, body.index]),
    refresh: () => treasure.refresh(ctx), tick: () => treasure.tick(ctx),
  };
}

test('可达宝箱选择高级档，按实际地块 ID 打开和收取，601 秒边界必须严格超过', async () => {
  const t = tester({
    2020001: [home([plot(202, 1, 2), plot(102, 5), plot(302, 7), plot(203, 1)], 1, 0, 1)],
    2020002: [{ ecode: '0', land: [plot(302, 7, 1, start)], vt1029: 0 }],
    2020003: [{ ecode: 0, pkg: [{ name: '牧草', num: '9' }, { name: '金币', num: 120 }] }],
  });
  await t.refresh();
  await t.tick();
  t.state.now = start + 300;
  await t.tick();
  t.state.now = start + 601;
  await t.tick();
  assert.deepEqual(t.forms(), [[2020001, undefined], [2020002, '302']]);
  t.state.now += 0.1;
  await Promise.all([t.tick(), t.tick()]);
  assert.deepEqual(t.forms(), [[2020001, undefined], [2020002, '302'], [2020003, '302']]);
  assert.ok(t.requests.every(([, fields]) => fields.appid === '358' && fields.uIdx === uid));
  assert.deepEqual(t.notes, [['开启高级宝箱', '坐标 302'], ['打开高级宝箱', '牧草×9、金币×120']]);
});

test('回读在途宝箱用服务端 stamp，初级与中级分别等待 61 和 151 秒，零镐头仍可收取', async () => {
  for (const [type, delay, name] of [[5, 61, '初级宝箱'], [6, 151, '中级宝箱']]) {
    const t = tester({ 2020001: [home([plot(100, type, 1, start - 40)], 2, 0, 0)], 2020003: [{ ecode: '0' }] });
    await t.refresh();
    t.state.now = start - 40 + delay;
    await t.tick();
    assert.deepEqual(t.forms(), [[2020001, undefined]]);
    t.state.now += 1;
    await t.tick();
    assert.deepEqual(t.forms(), [[2020001, undefined], [2020003, '100']]);
    assert.deepEqual(t.notes, [[`打开${name}`, '坐标 100']]);
  }
});

test('不可达宝箱选择附近可挖地块，挖掘增量更新可达区，耗尽镐头后不再挖', async () => {
  const t = tester({
    2020001: [home([], 1), home([plot(201, 1, 2), plot(202, 1), plot(203, 2), plot(205, 5)], 1, 1, 0)],
    2020002: [{ ecode: 0, land: [plot(202, 1, 2), plot(203, 1)], vt1029: 1 },
      { ecode: 0, land: [plot(203, 1, 2), plot(204, 1)], vt1033: 0, vt1029: 0 }],
  });
  await t.refresh();
  await t.refresh();
  await t.tick();
  await t.tick();
  await t.tick();
  assert.deepEqual(t.forms(), [[2020001, undefined], [2020001, undefined], [2020002, '202'], [2020002, '203']]);
  assert.equal(t.notes.at(-1)?.[1], '1 级地块 203，剩余镐头 0');
});

test('普通候选受等级和可达标记约束，同曝光按原版网格遍历顺序处理', async () => {
  const land = [plot(312, 1, 2), plot(311, 1), plot(313, 3), plot(512, 1, 2), plot(511, 1), plot(513, 3)];
  const t = tester({ 2020001: [home(land, 1), home(land, 1)], 2020002: [{ ecode: '0' }] });
  await t.refresh();
  await t.tick();
  assert.deepEqual(t.forms(), [[2020001, undefined]]);
  await t.refresh();
  await t.tick();
  assert.deepEqual(t.forms(), [[2020001, undefined], [2020001, undefined], [2020002, '311']]);
});

test('关闭开关时不挖掘，四次失败后回读一次，拒绝回读时下轮继续使用原地图', async (testContext) => {
  testContext.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const t = tester({
    2020001: [home([plot(202, 1, 2), plot(102, 5)]), { ecode: -2 }],
    2020002: [...Array(4).fill({ ecode: -10000 }), { ecode: 0 }], 2020003: [{ ecode: 0 }],
  });
  await t.refresh();
  t.state.active = false;
  await t.tick();
  assert.deepEqual(t.forms(), [[2020001, undefined]]);
  t.state.active = true;
  await t.tick();
  assert.deepEqual(t.forms(), [[2020001, undefined], ...Array(4).fill([2020002, '102']), [2020001, undefined]]);
  assert.deepEqual(t.notes, []);
  await t.tick();
  t.state.now = start + 62;
  await t.tick();
  assert.deepEqual(t.forms().slice(-2), [[2020002, '102'], [2020003, '102']]);
});

test('寻宝三种动作独立重试，第四份回包按业务码文本及完整字段处理', async (testContext) => {
  testContext.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const t = tester({
    2020001: [new Response('{"ecode":0,"land":[]}', { status: 206 }), new Response('{'), { ecode: '-$2710' },
      { ...home([plot('+$CA', 1, 2), { id: '+$66', type: 4294967301 }], 4294967297, '+$100000001'), ecode: 0.5, errorType: 'timeOut' }],
    2020002: [new Response('{'), { ecode: -9999.5 }, { errorType: 'timeOut' }, { errorType: 'timeOut', ecode: '0' }],
    2020003: [{ errorType: 'timeOut', ecode: '0', pkg: [{ name: '不会记录', num: 1 }] }, new Response('{'), { ecode: -10000 },
      new Response('{"errorType":"timeOut","ecode":"0","pkg":[{"name":"金币","num":9007199254740993},{"name":"牧草","num":"007"}]}')],
  });
  await t.refresh();
  await t.tick();
  t.state.now = start + 62;
  await t.tick();
  assert.deepEqual(t.forms(), [...Array(4).fill([2020001, undefined]), ...Array(4).fill([2020002, '102']), ...Array(4).fill([2020003, '102'])]);
  assert.deepEqual(t.notes, [['开启初级宝箱', '坐标 102'], ['打开初级宝箱', '金币×9007199254740993、牧草×007']]);
});

test('镐头按有符号低位合计，宝箱按当时保存的 Delphi 日期收取', async () => {
  const land = [plot(202, 1, 2), plot(102, 5)];
  const t = tester({
    2020001: [home(land, 1, 2147483647, 1), home(land, 1, 4294967297, 0)],
    2020002: [{ ecode: 0 }], 2020003: [{ ecode: 0 }],
  });
  const openedAt = 1800000000;
  t.state.now = openedAt;
  await t.refresh();
  await t.tick();
  assert.deepEqual(t.forms(), [[2020001, undefined]]);
  await t.refresh();
  await t.tick();
  t.state.now = openedAt + 60.99;
  await t.tick();
  assert.deepEqual(t.forms().slice(-1), [[2020002, '102']]);
  t.state.now = openedAt + 61;
  await t.tick();
  assert.deepEqual(t.forms().slice(-1), [[2020003, '102']]);
});
