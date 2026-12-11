import assert from 'node:assert/strict';
import { mkdtempSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { test } from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { loadOptions, openDb, upsertAccount } from '../src/db.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { SharkTransportRunner } from '../src/shark/transport.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const now = 1_700_000_000;
const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data }, message: 'ok', raw: '' });
const unknown = { ok: false, data: null, message: '连接超时', raw: '' };
const fruit = (itemid, num) => ({ type: 5, itemid, num });
const product = (itemid, num) => ({ type: 81, itemid, num });
const order = (level, options = {}) => ({
  level, timestamp: now - 20, canRefreshTime: now - 2, reward: [{ type: 39, num: 50 }],
  condition: [fruit(50, 2)], ...options,
});

function fixture({ home, crops = [{ cId: 50, amount: 8 }], products = [], onWrite = () => ok() }) {
  const calls = [];
  const written = () => calls.filter(([path]) => /order_(commit|freecd|refresh)$/.test(path));
  const cgi = {
    setPacing() {},
    async callShark(channel, path, params = {}) {
      assert.equal(channel === 'mc', false);
      calls.push([path, params]);
      if (path === 'cgi_farm_order_index') return ok(home);
      if (path === 'cgi_farm_getusercrop') return ok({ crop: crops });
      if (path === 'cgi_farm_work_productList') return ok({ product: products });
      return onWrite(path, params);
    },
  };
  let seconds = now;
  let stored = { day: '', count: 0 };
  const runner = new SharkTransportRunner({
    cgi, now: () => seconds, noteAction() {}, log() {}, loadCount: () => stored,
    saveCount: (value) => { stored = value; },
  });
  return { cgi, calls, written, runner, now: () => seconds, advance: (by) => { seconds += by; } };
}

const enabled = { enable_transport: true };

test('独立运输按 info 顺序核对库存，区分不符合筛选和缺料，发包使用原始参数', async () => {
  const { calls, written, runner } = fixture({
    home: { info: [order(1), order(3, { reward: [{ type: 30 }] }),
      order(5, { condition: [fruit(50, 2), product(55, 1)] }),
      order(6, { condition: [fruit(50, 2)] }), order(7, { timestamp: now - 4 })] },
    crops: [{ cId: 50, amount: 4 }], products: [{ id: 55, num: 1 }],
  });
  const result = await runner.run({ ...enabled, om_currency: [39], om_refresh_enough: true, om_refresh_material: true });
  assert.deepEqual(calls.slice(0, 3), [
    ['cgi_farm_order_index', { queryData: 1 }], ['cgi_farm_getusercrop', { f: '1' }], ['cgi_farm_work_productList', {}],
  ]);
  assert.deepEqual(written(), [
    ['cgi_farm_order_commit', { level: 1 }], ['cgi_farm_order_refresh', { level: 3 }],
    ['cgi_farm_order_commit', { level: 5 }], ['cgi_farm_order_refresh', { level: 6 }],
  ]);
  assert.equal(result.actions, 4);
});

test('运输等级规则识别 102 和 104，保留双列表的原脚本筛选顺序', async () => {
  const home = { info: [order(1), order(2), order(3), order(4), order(5)] };
  const fixed = fixture({ home });
  await fixed.runner.run({ ...enabled, om_type: [102, 104], om_currency: [39] });
  assert.deepEqual(fixed.written().map(([, params]) => params.level), [2, 4]);
  const sentinel = fixture({ home });
  await sentinel.runner.run({ ...enabled, om_type: [-1], om_currency: [-1] });
  assert.deepEqual(sentinel.written().map(([, params]) => params.level), [2, 4]);
});

test('免费卡只处理指定范围，逐张扣减，并在一次扫描内阻止重复执行', async () => {
  const { runner, written, advance } = fixture({
    home: { freeCDTimes: 3, info: [order(1, { timestamp: now + 7200 }), order(3, { timestamp: now + 3700 })] },
  });
  const rule = { ...enabled, om_freecd: true, om_freecd_last: true, om_interval: 1 };
  const [first, inFlight] = await Promise.all([runner.run(rule), runner.run(rule)]);
  assert.equal(first.actions, 1);
  assert.equal(inFlight.actions, 0);
  assert.equal((await runner.run(rule)).actions, 0);
  assert.deepEqual(written(), [['cgi_farm_order_freecd', { level: 3, num: 1 }]]);
  advance(61);
  await runner.run({ ...rule, om_freecd_last: false });
  assert.deepEqual(written().slice(1), [['cgi_farm_order_freecd', { level: 1, num: 1 }], ['cgi_farm_order_freecd', { level: 3, num: 1 }]]);
});

test('明确业务拒绝可继续检查下单，未确认或失效的写回包停止本轮', async () => {
  const home = { info: [order(1), order(3)] };
  const rejected = fixture({ home, onWrite: (_path, { level }) => level === 1 ? ok({ ecode: 8 }) : ok() });
  assert.equal((await rejected.runner.run(enabled)).actions, 1);
  const stalled = fixture({ home, onWrite: () => unknown });
  assert.equal((await stalled.runner.run(enabled)).stopped, unknown);
  assert.equal(stalled.written().length, 1);
  const expired = { ...unknown, authExpired: true };
  const auth = fixture({ home, onWrite: () => expired });
  assert.equal((await auth.runner.run(enabled)).stopped, expired);
  assert.equal(auth.written().length, 1);
});

test('融合与01共用扫描间隔；01固定单只在轮内计数，桌面单独恢复SQLite计数', async () => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-shark-transport-')));
  try {
    const acc = upsertAccount('900000017', '运输机测试');
    const other = upsertAccount('900000018', '运输机隔离测试');
    const { cgi, calls, written, now: clock, advance } = fixture({ home: { info: [order(1), order(2), order(4)] } });
    const plugin = sharkPluginById('农•功能[番茄]@0.0.1');
    const config = { [plugin.id]: { enabled: true, rule: { ...enabled, om_interval: 1, om_type: [102, 104], om_currency: [39], om_fixedlimit: true } } };
    const make = (account) => new AccountWorker(account.id, {
      qq: account.qq, uId: '10', nickname: '', loggedIn: true, authExpired: false, now: () => clock() * 1000, authMode: () => 'oauth',
    }, cgi, {}, { push() {} }, { ...FARM_DEFAULTS, funcTransportEnable: true }, RANCH_DEFAULTS, GLOBAL_DEFAULTS, undefined, undefined, () => config);
    const worker = make(acc);
    worker.workGate = () => () => true;
    await worker.runNativeModuleAction('farm_ext', 'transport');
    await worker.runSharkPluginNow(plugin.id);
    const scans = () => calls.filter(([path]) => path === 'cgi_farm_order_index').length;
    assert.equal(scans(), 2);
    await worker.scanSharkFarmFunctions();
    assert.equal(scans(), 2);
    advance(61);
    await worker.scanSharkFarmFunctions();
    assert.equal(scans(), 3);
    assert.deepEqual(written().map(([, params]) => params.level), [2,2,2]);
    assert.equal(loadOptions(acc.id, 'sharkTransport', { count: 0 }).count, 1);
    assert.equal(loadOptions(other.id, 'sharkTransport', { count: 0 }).count, 0);
    await make(acc).runNativeModuleAction('farm_ext', 'transport');
    assert.equal(written().length, 3);
    await make(acc).runSharkPluginNow(plugin.id);
    assert.equal(written().length, 4);
    await make(other).runSharkPluginNow(plugin.id);
    assert.equal(written().length, 5);
    assert.equal(loadOptions(other.id, 'sharkTransport', { count: 0 }).count, 0);
    advance(86_400);
    await make(acc).runSharkPluginNow(plugin.id);
    assert.equal(written().length, 6);
  } finally {
    db.close();
  }
});
