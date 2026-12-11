import test from 'node:test';
import assert from 'node:assert/strict';
import { runSharkPlugin } from '../src/shark/engine.ts';
import { runSharkSubmarine } from '../src/workers/modules/submarineAuto.ts';
import { unequipGuardOne, unequipGuardBatch } from '../src/workers/modules/guardEquip.ts';

test('潜艇主开关关闭时无请求；默认手动配置跳过订单查询', async () => {
  const calls = [];
  const native = { qtOresLength: '1', qtUsePaidWrench: true, qtAutoUnlockOrder: true };
  const ctx = { qq: 'owner', farm: native, cgi: { callShark(channel, path, data) {
    calls.push([channel, path, data]); return { data: { ecode: -1 } };
  } } };
  const run = rule => runSharkPlugin('潜艇自动化[柠檬]@1.0.8', rule, { runSubmarine: options => runSharkSubmarine(ctx, options) });
  assert.equal((await run({ mainSwitch: 0 })).actions, 0);
  await run({});
  assert.deepEqual(calls.splice(0), [['nc', 'query', { act: 2110001, uin: 'owner' }]]);
  await run({ oresLength: 1 });
  assert.deepEqual(calls, [['nc', 'exchange', { act: 2110008, cmd: 'index' }]]);
});

test('卸下后验证登录过期时不会误报成功', async t => {
  t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
  let modified = false;
  const ctx = { uId: 'guard-owner', log() {}, noteAction: assert.fail, onAuthExpired() {},
    cgi: { callShark(channel, path, data) {
      if (modified) return { authExpired: true, message: 'expired' };
      if (path === 'magicexchange') { modified = true; return { data: { code: 1 } }; }
      return { data: { code: 1, hero: [], equip: [{ equipIndex: 12, heroIndex: 2, equipType: 1 }] } };
    } } };
  const result = await unequipGuardOne(ctx, 12, 2);
  assert.equal(result.ok, false);
  assert.equal(result.authExpired, true);
});

test('批量卸下按110秒预算退出并回读剩余装备', async t => {
  let now = 1;
  t.mock.method(Date, 'now', () => now);
  t.mock.method(globalThis, 'setTimeout', (fn, ms) => { now += ms; queueMicrotask(fn); });
  let exchanged = 0, syncs = 0;
  const ctx = { uId: 'guard-batch', log() {}, noteAction() {}, cgi: { callShark(channel, path, data) {
    if (path === 'magicexchange') { exchanged++; now += 108000; return { data: { code: 1 } }; }
    if (data.act === '2010058') return { data: { code: 1, hero: [] } };
    syncs++;
    return { data: { code: 1, equip: [{ equipIndex: syncs, heroIndex: 2, equipType: 1 }] } };
  } } };
  const result = await unequipGuardBatch(ctx);
  assert.equal(exchanged, 1);
  assert.equal(syncs, 2);
  assert.match(result.summary, /剩余穿戴 1 件/);
});

test('潜艇订单用最新库存回包逐项判断，查询和成功提交均等待原版间隔', async t => {
  const delays = [], commands = [];
  t.mock.method(globalThis, 'setTimeout', (fn, ms) => { delays.push(ms); queueMicrotask(fn); });
  const item = { status: 0, o: [{ id: 61, num: 2 }] };
  const ctx = { qq: 'orders', farm: {}, cgi: { callShark(channel, path, data) {
    commands.push(data.cmd ?? 'main');
    if (data.cmd === 'index') return { data: { ecode: 0, order: [item, item, item] } };
    if (commands.length === 2) return { data: { ecode: 0, vt61: 1 } };
    if (commands.length === 3) return { data: { ecode: 0, vt61: 2 } };
    return { data: { ecode: -1 } };
  } } };
  await runSharkSubmarine(ctx, { oresLength: 1 });
  assert.deepEqual(commands, ['index', 'draw', 'ref', 'draw']);
  assert.deepEqual(delays, [1000, 2000, 2000]);
});

test('原插件领油不截断到30次，每半日执行一次，跨轮复用零基油桶索引', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  let now = Date.parse('2030-01-03T11:59:59+08:00') / 1000;
  const draws = [];
  let supply = 31;
  const ctx = { qq: 'ship-oil', farm: {}, log() {}, noteAction() {}, farmNowSeconds: () => now,
    cgi: { callShark(channel, path, data) {
      if (data.act === 2110001) return { data: { ecode: 0, level: 1, vt1579: supply, vOil: [0,0,80,0,0] } };
      if (data.cmd === 'draw') draws.push(data.id);
      return { data: { ecode: 0, add: 80 } };
    } } };
  const rule = { oilSwitch: [1] };
  await runSharkSubmarine(ctx, rule);
  assert.deepEqual(draws.splice(0), Array(31).fill(3));
  await runSharkSubmarine(ctx, rule);
  assert.deepEqual(draws, []);
  now++;
  supply = 1;
  await runSharkSubmarine(ctx, rule);
  assert.deepEqual(draws, [2]);
});
