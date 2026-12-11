import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS, nativeOptionRangeError } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { GameData, parseOtherXml } from '../src/qq/gamedata.ts';
import { buildFarmSign } from '../src/qq/session.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const now = 1925409600;
const qq = '910003';
const uid = '80000000000000001';
const exchange = 'cgi_farm_money_coupon_change';
const homePath = 'cgi_farm_index';
const ownHome = (coupon, money = '9000000') => ({ code: 1, user: { uId: uid, exp: 1, coupon, money }, farmlandStatus: [] });

const gamedata = new GameData();
await gamedata.refresh();

function fixture(t, { coupon = '4999999999', options = {}, reply = { code: '1', add_coupon: '5280', cost_money: '10000000' } } = {}) {
  const calls = [];
  const logs = [];
  const home = ownHome(coupon);
  let updatedHome = ownHome('5000005279', '8000000');
  const session = {
    qq, uId: uid, loggedIn: true, now: () => now * 1000, farmNow: () => now * 1000,
    authMode: () => 'oauth', gtk: () => '1234', syncServerUnixSec() {},
    markExpired() { this.loggedIn = false; },
    async fetch(address, init) {
      const url = new URL(address);
      const path = url.pathname.split('/').at(-1);
      calls.push({ path, url, form: Object.fromEntries(new URLSearchParams(init.body)) });
      if (path === exchange) {
        if (reply instanceof Error) throw reply;
        return Response.json(reply);
      }
      return Response.json(path === homePath ? updatedHome : { ecode: -1 });
    },
  };
  const cgi = new CgiClient(session, '');
  const worker = new AccountWorker(1, session, cgi, gamedata, { push: (_, __, text) => logs.push(text) },
    { ...FARM_DEFAULTS, autoExchangeDq: true, autoExchangeDqLow: 500, autoExchangeDqTarget: '4', ...options }, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, loginFarm: true, enablePacing: false, autoWorkAfterLogin: false });
  t.after(() => worker.clearRanchSession());
  return { calls, logs, home, worker, setUpdatedHome: (data) => { updatedHome = data; } };
}

test('金币换点券按原版 XML 行顺序列出五档，门槛只允许三位整数', () => {
  assert.deepEqual(gamedata.farmCouponExchangeTiers(), [
    { id: 1, description: '100', money: 200000 },
    { id: 2, description: '500', money: 1000000 },
    { id: 3, description: '2000（送100）', money: 4000000 },
    { id: 4, description: '5000（送280）', money: 10000000 },
    { id: 5, description: '50000（送3000）', money: 100000000 },
  ]);
  const reordered = '<coupon_money_change type="json"><![CDATA[{"coupon_money_change":[null,{"id":9,"desc":"500","money":1000000},{"desc":2.5,"money":9007199254750993},{"desc":"002","money":"-$2710"}]}]]></coupon_money_change>';
  assert.deepEqual(parseOtherXml(reordered).couponTiers, [
    { id: 1, description: '', money: 0 }, { id: 2, description: '500', money: 1000000 },
    { id: 3, description: '2', money: 10001 }, { id: 4, description: '002', money: -10000 },
  ]);
  assert.equal(nativeOptionRangeError('farm', { autoExchangeDqLow: 999 }, FARM_DEFAULTS), undefined);
  assert.match(nativeOptionRangeError('farm', { autoExchangeDqLow: 1000 }, FARM_DEFAULTS), /0 至 999/);
});

test('暂停登录时只按选定档位兑换，确认成功后回读自家农场并更新余额', async (t) => {
  const { calls, logs, home, worker } = fixture(t);
  assert.equal(worker.canWork('farm'), false);
  await Promise.all([worker.initializeDesktopFarmLogin(home), worker.initializeDesktopFarmLogin(home)]);
  const index = calls.findIndex(({ path }) => path === exchange);
  assert.ok(index >= 0);
  assert.deepEqual(calls.slice(index, index + 2).map(({ path }) => path), [exchange, homePath]);
  assert.deepEqual(calls[index].form, { ...buildFarmSign(now), appid: '353', chgid: '4' });
  assert.equal(calls[index].url.searchParams.get('g_tk'), '1234');
  assert.equal(calls.filter(({ path }) => path === exchange).length, 1);
  assert.equal(calls.some(({ path }) => /dq_seed|buy_dq|decoration/i.test(path)), false);
  assert.ok(logs.some(text => text.includes('点券低于 500千万 自动兑换  点券+5280  金币-10000000')));
  assert.equal(worker.snapshot().farm.wallet.coupon, 5000005279);
  assert.equal(worker.snapshot().farm.wallet.money, 8000000);
});

test('兑换按完整整数成功码回读，日志保留金额文本及缺字段空位', async t => {
  for (const [reply, detail] of [
    [{ code: '$1', add_coupon: '005', cost_money: JSON.rawJSON('9007199254740999') }, '点券+005  金币-9007199254740999'],
    [{ code: true }, '点券+  金币-'],
    [{ code: '4294967297' }, undefined],
  ]) {
    const { calls, logs, worker, home } = fixture(t, { reply });
    worker.rememberOwnFarmHome(home);
    await worker.runDesktopFarmCouponExchange(() => true);
    assert.deepEqual(calls.map(call => call.path).filter(p => p !== 'cgi_fish_history_list'), detail ? [exchange, homePath] : [exchange]);
    assert.deepEqual(logs.filter(text => text.includes('千万 自动兑换')).map(text => text.includes(detail)), detail ? [true] : []);
  }
});

test('余额达到门槛、关闭兑换或档位无效时不兑换', async (t) => {
  for (const params of [
    { coupon: 5_000_000_000 }, { coupon: '9007199254740999' },
    { coupon: 0, options: { autoExchangeDqLow: 0 } },
    { coupon: 0, options: { autoExchangeDq: false } },
    { coupon: 0, options: { autoExchangeDqTarget: '金钻转点券' } },
    { coupon: 0, options: { autoExchangeDqTarget: '6' } },
  ]) {
    const { calls, home, worker } = fixture(t, params);
    worker.rememberOwnFarmHome(home);
    assert.equal(await worker.runDesktopFarmCouponExchange(() => true), true);
    assert.deepEqual(calls.filter(({ path }) => path !== 'cgi_fish_history_list'), [], JSON.stringify(params));
  }
});

test('兑换使用最近一次有效首页写入的钱包，经验为零的回包不能降低余额', async t => {
  const { calls, worker } = fixture(t);
  const invalid = { user: { exp: 0, coupon: 1 }, coupon: 1 };
  worker.rememberOwnFarmHome(invalid);
  await worker.runDesktopFarmCouponExchange(() => true);
  worker.rememberOwnFarmHome(ownHome('5000000000'));
  worker.rememberOwnFarmHome(invalid);
  await worker.runDesktopFarmCouponExchange(() => true);
  assert.deepEqual(calls.filter(({ path }) => path !== 'cgi_fish_history_list'), []);
});

test('零门槛仍按有符号余额比较，仅负余额且开关开启时兑换', async t => {
  for (const [coupon, enabled, exchangeExpected] of [[-1, true, true], [0, true, false],
    [1, true, false], [-1, false, false]]) {
    const { calls, worker, home } = fixture(t, { coupon, options: { autoExchangeDqLow: 0, autoExchangeDq: enabled } });
    worker.rememberOwnFarmHome(home);
    await worker.runDesktopFarmCouponExchange(() => true);
    assert.deepEqual(calls.map(call => call.path).filter(p => p !== 'cgi_fish_history_list'), exchangeExpected ? [exchange, homePath] : []);
  }
});

test('有效首页接受有符号点券余额，缺失或非数字字段按零参与兑换判断', async t => {
  for (const value of [null, '', '49万', '-$1', '$12A05F1FF']) {
    const { calls, worker, home } = fixture(t, { coupon: value });
    if (value === null) delete home.user.coupon;
    worker.rememberOwnFarmHome(home);
    await worker.runDesktopFarmCouponExchange(() => true);
    assert.deepEqual(calls.map(call => call.path).filter(p => p !== 'cgi_fish_history_list'), [exchange, homePath], String(value));
  }
});

test('分时日常兼容旧金币兑换选项，拒绝或不明回包时不重发且不记录成功', async (t) => {
  for (const reply of [{ code: 0 }, { ecode: 0 }, new Error('回包丢失')]) {
    const { calls, logs, home, worker, setUpdatedHome } = fixture(t, { reply, options: { autoExchangeDqTarget: '金币转点券' } });
    worker.rememberOwnFarmHome(home);
    assert.equal(await worker.runDesktopFarmDaily(), true);
    const writes = calls.filter(({ path }) => path === exchange);
    assert.deepEqual(writes.map(({ form }) => form.chgid), ['1']);
    assert.ok(logs.every(text => !text.includes('千万 自动兑换')));
    assert.equal(calls.some(({ path }) => path === homePath), false);
    setUpdatedHome(ownHome('5000000000'));
    calls.length = 0;
    assert.equal(await worker.runDesktopFarmCouponExchange(() => true), true);
    assert.deepEqual(calls.map(({ path }) => path), [homePath]);
  }
});
