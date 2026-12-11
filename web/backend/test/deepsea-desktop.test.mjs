import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { GameData } from '../src/qq/gamedata.ts';
import { dispatchDesktopDeepSea, exchangeDesktopDeepSeaShop, planDeepSeaDispatch, planDeepSeaOrders, planDeepSeaUpgrade, readDeepSeaOrders, syncDesktopDeepSea,
  unlockDesktopDeepSea, upgradeDesktopDeepSea } from '../src/workers/modules/deepSea.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const ok = (data = {}) => ({ ok: true, raw: '', message: 'ok', data: { ecode: 0, ...data } });
const home = (overrides = {}) => ({ stamp: 50, level: 5, oil: 10, vt1579: 3, vt1580: 4, vOil: [40, 0, 0, 0, 0], vSubmarine: [], ...overrides });
const oreCatalog = [
  { id: 1501, minDepth: 5, areas: [1] }, { id: 1502, minDepth: 7, areas: [1] },
  { id: 1503, minDepth: 9, areas: [2] }, { id: 1504, minDepth: 13, areas: [2] },
  { id: 1505, minDepth: 28, areas: [5] },
];
const orderHome = (overrides = {}) => home({ unlockArea: 2,
  vSubmarine: [{ index: 3, status: 0, high: 13 }], ...overrides });
const need = (id, num = 1) => ({ id, num });
const order = (o, overrides = {}) => ({ id: 98, addCoin: 1, addExp: 3, status: 0, stamp: 0, o, ...overrides });
const shopMask = (start, ids) => ids.reduce((mask, id) => mask | (1 << (id - start)), 0);

function fixture({ pages = [home()], results = [], active = true, vip = 0, paidMode = false } = {}) {
  const calls = [];
  const viewed = [];
  let paidPending = paidMode;
  const input = {
    qq: '100001', vip, allowDraw: () => active, check: (reply) => !reply.authExpired, log() {},
    paidRequested: () => paidPending, clearPaidRequest: () => { paidPending = false; },
    recordFuel: (amount) => amount,
    onHome: (data) => viewed.push(data),
    cgi: {
      async getDeepSeaIndex() { calls.push(['home']); return ok(pages.shift()); },
      async callNC(name, params) { calls.push([name, params]); return results.shift() ?? ok(); },
    },
  };
  return { calls, viewed, paidRequested: () => paidPending, run: () => syncDesktopDeepSea(input) };
}

test('免费桶从首个空位按原编号领油，均值等号不刷新，随后超过均值立即刷新', async () => {
  const run = fixture({ results: [ok({ add: 40, vt1579: 2, vt1580: 4 }), ok({ add: 50, vt1579: 0, vt1580: 4 }), ok()] });
  assert.equal((await run.run()).oil, 100);
  assert.deepEqual(run.calls, [['home'], ['NCQTGetOil', { id: 2 }], ['NCQTGetOil', { id: 3 }], ['NCQTOilRef', {}]]);
  assert.deepEqual(run.viewed.at(-1).vOil, [40, 40, 50, 0, 0]);
});

test('已有油桶使用有效 VIP 的平均值，已开完时刷新且当轮不重开同一桶', async () => {
  const vip = fixture({ vip: 2, active: false, pages: [home({ vOil: [42, 0, 0, 0, 0] })] });
  await vip.run();
  assert.deepEqual(vip.calls, [['home']]);
  const open = fixture({ pages: [home({ vOil: [1, 1, 1, 1, 1] })] });
  await open.run();
  assert.deepEqual(open.calls, [['home'], ['NCQTOilRef', {}]]);

  const paidOnly = fixture({ pages: [home({ vt1579: 0 })] });
  await paidOnly.run();
  assert.deepEqual(paidOnly.calls, [['home']]);
});

test('油桶刷新被明确拒绝仍重置统计，领油拒绝计零后继续下一个空桶', async () => {
  const run = fixture({ pages: [home({ vt1579: 2, vOil: [50, 0, 0, 0, 0] })], results: [
    { ok: false, data: { ecode: -10 } }, { ok: false, data: { ecode: -10000 } },
    { ok: false, data: { ecode: '0', add: 70, vt1579: 0 } },
  ] });
  const current = await run.run();
  assert.deepEqual(run.calls, [['home'], ['NCQTOilRef', {}], ['NCQTGetOil', { id: 2 }], ['NCQTGetOil', { id: 3 }]]);
  assert.deepEqual(current.vOil, [50, 0, 70, 0, 0]);
  assert.equal(current.oil, 80);
  assert.equal(current.vt1580, 0);
  const short = fixture({ pages: [home({ vOil: [1, 1, 1] })] });
  assert.deepEqual((await short.run()).vOil, [1, 1, 1]);
  assert.deepEqual(short.calls, [['home'], ['NCQTOilRef', {}]]);
});

test('缺油标记先检查付费扳手，成功后清标记并在后续桶检查免费扳手', async () => {
  const exhausted = fixture({ paidMode: true, pages: [home({ vt1579: 2, vt1580: 0 })] });
  await exhausted.run();
  assert.equal(exhausted.paidRequested(), false);
  assert.deepEqual(exhausted.calls, [['home']]);

  const run = fixture({ paidMode: true, pages: [home({ vt1579: 1, vt1580: 1 })], results: [
    { ok: false, data: { ecode: -7 } }, ok({ add: 30, vt1579: 1, vt1580: 0 }), ok({ add: 32 }),
  ] });
  const current = await run.run();
  assert.equal(run.paidRequested(), false);
  assert.deepEqual(run.calls, [['home'], ['NCQTGetOil', { id: 2 }], ['NCQTGetOil', { id: 3 }], ['NCQTGetOil', { id: 4 }]]);
  assert.deepEqual(current.vOil, [40, 0, 30, 32, 0]);
  assert.equal(current.vt1579, 0);
  assert.equal(current.vt1580, 0);
});

test('领油日志跨首页累加当日燃油量，农场换日后重新计数', async () => {
  let now = 16 * 3600 - 1;
  const messages = [];
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS }, ranchAuthRevision: 1, log(_domain, message) { messages.push(message); },
    session: { loggedIn: true, now: () => now * 1000 },
    status: { state: 'working', farm: { deepSea: { orders: [] } } },
    cgi: {
      async getDeepSeaIndex() { return ok(home({ oil: 10, vt1579: 1 })); },
      async callNC(action) { return action === 'NCQTGetOil' ? ok({ add: 32, vt1579: 0, vt1580: 2 }) : ok(); },
    },
  });
  await worker.refreshDeepSeaHome(1, () => true);
  await worker.refreshDeepSeaHome(1, () => true);
  now++;
  await worker.refreshDeepSeaHome(1, () => true);
  assert.equal(messages.length, 3);
  assert.match(messages[0], /拥有燃油 42，免费扳手 0，付费扳手 2，单次领油上限 200，总计领油 32$/);
  assert.match(messages[1], /总计领油 64$/);
  assert.match(messages[2], /总计领油 32$/);
});

test('深海领油和刷新在最后一份可读回包前沿用同一表单最多尝试四次', async () => {
  await Promise.all([
    ['NCQTGetOil', { id: 2 }, 'draw', '2'], ['NCQTOilRef', {}, 'ref', null],
  ].map(async ([action, fields, command, bucket]) => {
    const calls = [];
    const responses = [() => new Response('not json'), () => Response.json({ errorType: 'timeOut' }),
      () => Response.json({ ecode: -10000 }), () => Response.json({ ecode: -10 })];
    const client = new CgiClient({ now: () => 100_000, gtk: () => '', async fetch(url, init) {
      const query = new URL(url).searchParams;
      calls.push([query.get('act'), query.get('cmd'), new URLSearchParams(init.body).get('id')]);
      return responses[calls.length - 1]();
    } });
    client.setPacing(false);
    const reply = await client.callNC(action, fields);
    assert.deepEqual(calls, Array.from({ length: 4 }, () => ['2110007', command, bucket]));
    assert.equal(reply.attempts, 4);
    assert.equal(reply.data.ecode, -10);
  }));
});

test('原版空时间戳先开通一次再回读，结果未知时停止本轮领油', async () => {
  const run = fixture({ pages: [home({ stamp: 0 }), home()], results: [ok(), { ok: false, data: null }] });
  await run.run();
  assert.deepEqual(run.calls, [['home'], ['NCQTHome', { id: 1, uin: '100001' }], ['home'], ['NCQTGetOil', { id: 2 }]]);
  assert.equal(run.viewed.at(-1).oil, 10);
});

test('开通返回明确拒绝时仍回读，首页已经开通则继续显示', async () => {
  const run = fixture({ pages: [home({ stamp: 0 }), home({ stamp: 50, vt1579: 0 })],
    results: [{ ok: false, data: { ecode: -10 } }] });
  assert.equal((await run.run()).stamp, 50);
  assert.deepEqual(run.calls, [['home'], ['NCQTHome', { id: 1, uin: '100001' }], ['home']]);
});

test('农场独立计时按原艇号返航、结算，精确到期时发一次并回读', async () => {
  const calls = [];
  let now = 99;
  let boats = [
    { index: 9, level: 8, high: 17, status: 1, stamp: 100 },
    { index: 2, level: 3, high: 11, status: 2, stamp: 101 },
    { index: 7, level: 5, high: 11, status: 2, stamp: 0 },
  ];
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS }, log() {}, ranchAuthRevision: 1,
    gamedata: { deepSeaOres: () => oreCatalog },
    session: { loggedIn: true, qq: '100001', now: () => now * 1000 },
    workPhase: { farm: { state: 'working', revision: 2 } }, manualWork: { farm: true },
    lastDeepSeaHome: home({ vSubmarine: boats }), deepSeaQueue: Promise.resolve(), deepSeaAttempts: new Map(),
    status: { state: 'working', farm: { deepSea: { orders: [] } } },
    cgi: {
      async getDeepSeaIndex() { calls.push(['home']); return ok(home({ vt1579: 0, vSubmarine: boats })); },
      async callNC(name, params) {
        calls.push([name, params]);
        if (name === 'NCQTShopHome') return ok();
        boats = boats.map((boat) => boat.index !== params.index ? boat : { ...boat, status: name === 'NCQTCallBack' ? 2 : 0 });
        return ok();
      },
    },
  });
  await worker.checkDeepSeaWork();
  assert.deepEqual(calls, []);
  now = 100;
  await Promise.all([worker.checkDeepSeaWork(), worker.checkDeepSeaWork()]);
  assert.deepEqual(calls, [['NCQTCallBack', { index: 9 }], ['home'], ['NCQTShopHome', {}]]);
  assert.equal(worker.status.farm.deepSea.submarines[0].status, '待结算');
  now = 101;
  await worker.checkDeepSeaWork();
  assert.deepEqual(calls.slice(3), [['NCQTHarvest', { index: 9 }], ['NCQTHarvest', { index: 2 }], ['home'], ['NCQTShopHome', {}]]);
  assert.equal(worker.status.farm.deepSea.submarines[0].status, '待命');
});

test('原版领油、返航与结算在实际 CGI 中保持动作与字段', async () => {
  const calls = [];
  const client = new CgiClient({ now: () => 100_000, gtk: () => '', async fetch(url, init) {
    const query = new URL(url).searchParams;
    const params = new URLSearchParams(init.body);
    calls.push([query.get('act'), query.get('cmd'), params.get('id'), params.get('index')]);
    return new Response('{"ecode":0}');
  } });
  await client.callNCOnce('NCQTGetOil', { id: 3 });
  await client.callNC('NCQTCallBack', { index: 15 });
  await client.callNC('NCQTHarvest', { index: 15 });
  assert.deepEqual(calls, [['2110007', 'draw', '3', null], ['2110009', 'end', null, '15'], ['2110009', 'draw', null, '15']]);
});

test('首页先按原版等级和金币门槛解锁潜艇，使用回读余额后再解锁订单槽', async () => {
  const calls = [];
  let slots = 1;
  let cachedSlots = 1;
  let data = home({ coin: 1100, vSubmarine: [{ index: 1 }] });
  const ctx = {
    options: () => ({ qtAutoUnlockQt: true, qtAutoUnlockOrder: true }),
    check: () => true, log() {},
    async loadHome() { calls.push(['home']); return data; },
    orderSlots: () => cachedSlots,
    cgi: { async callNC(action, fields) {
      calls.push([action, fields]);
      if (action === 'NCQTUnlockQT') data = { ...data, coin: 1000, vSubmarine: [...data.vSubmarine, { index: 2 }] };
      if (action === 'NCQTUnlockOrder') { data = { ...data, coin: 0 }; slots++; }
      return ok();
    } },
  };
  const result = await unlockDesktopDeepSea(ctx, data);
  assert.equal(result.coin, 0);
  assert.equal(result.vSubmarine.length, 2);
  assert.equal(slots, 2);
  assert.deepEqual(calls, [['NCQTUnlockQT', {}], ['home'], ['NCQTUnlockOrder', {}], ['home']]);
  cachedSlots = slots;
  calls.length = 0;
  await unlockDesktopDeepSea(ctx, { ...data, level: 9, coin: 99999 });
  assert.deepEqual(calls, []);
  calls.length = 0;
  await unlockDesktopDeepSea(ctx, { ...data, level: 10, coin: 799 });
  assert.deepEqual(calls, []);
});

test('潜艇明确拒绝后检查订单，订单成功回读后从潜艇开始并沿用原订单缓存', async () => {
  const calls = [];
  let fleet = [{ index: 9 }];
  let coin = 2100;
  let shipAttempts = 0;
  let orderAttempts = 0;
  const read = () => home({ coin, vSubmarine: fleet });
  const result = await unlockDesktopDeepSea({
    options: () => ({ qtAutoUnlockQt: true, qtAutoUnlockOrder: true }), check: () => true, log() {},
    orderSlots: () => 1,
    async loadHome() { calls.push(['home', coin]); return read(); },
    cgi: { async callNC(action, fields) {
      assert.deepEqual(fields, {});
      calls.push([action, coin]);
      if (action === 'NCQTUnlockQT' && ++shipAttempts === 2) {
        fleet = [...fleet, { index: 11 }];
        coin -= 100;
        return { ok: false, data: { ecode: '0' } };
      }
      if (action === 'NCQTUnlockOrder' && ++orderAttempts === 1) { coin -= 1000; return ok(); }
      return { ok: false, data: { ecode: -10 } };
    } },
  }, read());
  assert.equal(result.coin, 1000);
  assert.deepEqual(calls, [['NCQTUnlockQT', 2100], ['NCQTUnlockOrder', 2100], ['home', 1100],
    ['NCQTUnlockQT', 1100], ['home', 1000], ['NCQTUnlockOrder', 1000]]);
});

test('没有订单槽缓存时先完成首页，下一次刷新才使用已读槽位解锁', async () => {
  const calls = [];
  let slots = 1;
  let coin = 1000;
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS, qtAutoOrder: true, qtAutoUnlockOrder: true }, log() {}, ranchAuthRevision: 1,
    session: { loggedIn: true, qq: '100001', now: () => 100_000 }, gamedata: { deepSeaOres: () => [] },
    status: { state: 'working', farm: { deepSea: { orders: [] } } },
    cgi: {
      async getDeepSeaIndex() { calls.push('home'); return ok(home({ coin, vt1579: 0 })); },
      async getDeepSeaOrders() { calls.push('orders'); return ok({ order: Array.from({ length: slots }, () => order([])) }); },
      async callNC(action) {
        calls.push(action);
        if (action === 'NCQTUnlockOrder') { slots++; coin -= 1000; }
        return ok();
      },
    },
  });
  await worker.refreshDeepSeaHome(1, () => true);
  assert.deepEqual(calls, ['home', 'orders', 'NCQTShopHome']);
  await worker.refreshDeepSeaHome(1, () => true);
  assert.deepEqual(calls.slice(3), ['home', 'NCQTUnlockOrder', 'home', 'orders', 'NCQTShopHome']);
  assert.equal(worker.status.farm.deepSea.orders.length, 2);
});

test('解锁返回未确认且回读同一艇数时只发一笔写请求', async () => {
  const calls = [];
  const data = home({ coin: 1800, vSubmarine: [{ index: 1 }] });
  await unlockDesktopDeepSea({
    options: () => ({ qtAutoUnlockQt: true, qtAutoUnlockOrder: false }),
    check: () => true, log() {},
    cgi: { async callNC(action) { calls.push(action); return { ok: false, data: null }; } },
    async loadHome() { calls.push('home'); return data; },
    orderSlots: assert.fail,
  }, data);
  assert.deepEqual(calls, ['NCQTUnlockQT', 'home']);
});

test('订单槽解锁成功但回读余额未变时结束当前解锁批次', async () => {
  const calls = [];
  const data = home({ coin: 1000 });
  const result = await unlockDesktopDeepSea({
    options: () => ({ qtAutoUnlockQt: false, qtAutoUnlockOrder: true }),
    check: () => true, log() {}, orderSlots: () => 1,
    cgi: { async callNC(action) { calls.push(action); return ok(); } },
    async loadHome() { calls.push('home'); return data; },
  }, data);
  assert.equal(result.coin, 1000);
  assert.deepEqual(calls, ['NCQTUnlockOrder', 'home']);
});

test('开通、潜艇解锁和订单槽解锁都沿用原表单尝试四次', async () => {
  await Promise.all([
    ['NCQTHome', { id: 1, uin: '100001' }, '2110001', null, '1', '100001'],
    ['NCQTUnlockQT', {}, '2110002', null, null, null],
    ['NCQTUnlockOrder', {}, '2110008', 'unlock', null, null],
  ].map(async ([action, fields, act, cmd, id, uin]) => {
    const forms = [];
    const replies = [() => new Response('not json'), () => Response.json({ errorType: 'timeOut' }),
      () => Response.json({ ecode: -10000 }), () => Response.json({ ecode: -10 })];
    const client = new CgiClient({ now: () => 100_000, gtk: () => '', async fetch(url, init) {
      const query = new URL(url).searchParams;
      const params = new URLSearchParams(init.body);
      forms.push([query.get('act'), query.get('cmd'), params.get('id'), params.get('uin')]);
      return replies[forms.length - 1]();
    } });
    client.setPacing(false);
    const result = await client.callNC(action, fields);
    assert.deepEqual(forms, Array.from({ length: 4 }, () => [act, cmd, id, uin]));
    assert.equal(result.attempts, 4);
    assert.equal(result.data.ecode, -10);
  }));
});

test('计时先给指定的待命艇消耗已有深度点，再按高级到低级单件升级并回读', async () => {
  const calls = [];
  const other = { index: 8, status: 1, stamp: 10, high: 11, extra: 1 };
  let selected = { index: 9, status: 0, level: 3, high: 5, extra: 1 };
  let data = home({ vt1579: 0, vt1573: 1, vt1574: 1, unlockArea: 2, vSubmarine: [other, selected] });
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS, qtAutoLevelUpDeep: true, qtAutoLevelUpNumb: 9, qtAutoLevelUpToDeep: 7 },
    log() {}, ranchAuthRevision: 1, gamedata: { deepSeaOres: () => oreCatalog },
    session: { loggedIn: true, qq: '100001', now: () => 99_000 },
    workPhase: { farm: { state: 'working', revision: 2 } }, manualWork: { farm: true },
    lastDeepSeaHome: data, deepSeaQueue: Promise.resolve(), deepSeaAttempts: new Map(),
    status: { state: 'working', farm: { deepSea: { orders: [] } } },
    cgi: {
      async getDeepSeaIndex() { calls.push(['home']); return ok(data); },
      async callNC(name, fields) {
        calls.push([name, fields]);
        if (name === 'NCQTShopHome') return ok();
        if (name === 'NCQTPlusDeep') selected = { ...selected, high: selected.high + 1, extra: selected.extra - 1 };
        if (name === 'NCQTLevelUpQT') {
          selected = { ...selected, extra: fields.id === 3 ? 1 : 0 };
          data = { ...data, [`vt${1570 + fields.id}`]: 0 };
        }
        data = { ...data, vSubmarine: [other, selected] };
        return ok({ high: selected.high, extra: selected.extra });
      },
    },
  });
  await Promise.all([worker.checkDeepSeaWork(), worker.checkDeepSeaWork()]);
  assert.deepEqual(calls, [
    ['NCQTPlusDeep', { index: 2, type: 5 }],
    ['NCQTLevelUpQT', { index: 2, num: 1, id: 4 }],
    ['NCQTLevelUpQT', { index: 2, num: 1, id: 3 }],
    ['NCQTPlusDeep', { index: 2, type: 5 }],
    ['home'], ['NCQTShopHome', {}],
  ]);
  assert.equal(worker.status.farm.deepSea.submarines[1].high, 7);
  assert.equal(worker.status.farm.deepSea.unlockArea, 2);
  assert.equal(planDeepSeaUpgrade(data, { ...worker.farm, qtAutoLevelUpNumb: 8, qtAutoLevelUpToDeep: 12 }), undefined);
});

test('现有点数已达到目标仍按原版选零件，得到新点数后结束并保留余量', async () => {
  const calls = [];
  const options = { qtAutoLevelUpDeep: true, qtAutoLevelUpNumb: 9, qtAutoLevelUpToDeep: 6 };
  const data = home({ vt1574: 2, vt1573: 1, vt1572: 1, vSubmarine: [{ index: 9, status: 0, high: 5, extra: 2 }] });
  const replies = [ok({ high: 6, extra: 1 }), { ok: false, data: { ecode: -3 } }, ok({ extra: 0 }), ok({ extra: 3 })];
  const logs = [];
  await upgradeDesktopDeepSea({
    cgi: { async callNC(name, fields) {
      calls.push([name, fields]);
      assert.ok(replies.length, '达到目标后不应再把新获得的点数用于加深');
      return replies.shift();
    } },
    active: () => true, check: () => true, log: (message) => logs.push(message),
  }, planDeepSeaUpgrade(data, options));
  assert.deepEqual(calls, [
    ['NCQTPlusDeep', { index: 1, type: 5 }],
    ['NCQTLevelUpQT', { index: 1, id: 4, num: 1 }],
    ['NCQTLevelUpQT', { index: 1, id: 4, num: 1 }],
    ['NCQTLevelUpQT', { index: 1, id: 3, num: 1 }],
  ]);
  assert.equal(logs.at(-1), '深海潜艇 #9 使用零件 #3（剩余深度点 3）');
  assert.equal(planDeepSeaUpgrade({ ...data, vSubmarine: [{ ...data.vSubmarine[0], high: 6, extra: 3 }] }, options), undefined);
});

test('加深回包未给出实际深度时结束本次处理', async () => {
  const calls = [];
  const data = home({ vt1574: 1, vSubmarine: [{ index: 9, status: 0, high: 5, extra: 2 }] });
  const upgrade = planDeepSeaUpgrade(data, { qtAutoLevelUpDeep: true, qtAutoLevelUpNumb: 9, qtAutoLevelUpToDeep: 7 });
  await upgradeDesktopDeepSea({
    cgi: { async callNC(name, fields) { calls.push([name, fields]); return ok(); } },
    active: () => true, check: () => true, log() {},
  }, upgrade);
  assert.deepEqual(calls, [['NCQTPlusDeep', { index: 1, type: 5 }]]);
});

test('加深和零件升级被明确拒绝后消耗本轮缓存，继续尝试剩余点数和低级零件', async () => {
  const calls = [];
  const logs = [];
  const results = [{ ecode: -2 }, { ecode: -2 }, { ecode: -3 }, { ecode: 0, extra: 1 }, { ecode: 0, high: 6, extra: 0 }];
  const client = new CgiClient({ now: () => 100_000, gtk: () => '', async fetch(url, init) {
    const act = new URL(url).searchParams.get('act');
    const fields = new URLSearchParams(init.body);
    calls.push([act, fields.get('index'), fields.get('type'), fields.get('id'), fields.get('num')]);
    assert.ok(results.length, '不应追加写入');
    return new Response(`callback(${JSON.stringify(results.shift())});`);
  } });
  const data = home({ vt1574: 1, vt1573: 1, vSubmarine: [{ index: 8 }, { index: 9, status: 0, high: 5, extra: 2 }] });
  const upgrade = planDeepSeaUpgrade(data, { qtAutoLevelUpDeep: true, qtAutoLevelUpNumb: 9, qtAutoLevelUpToDeep: 6 });
  await upgradeDesktopDeepSea({ cgi: client, active: () => true, check: () => true, log: (message) => logs.push(message) }, upgrade);
  assert.deepEqual(calls, [
    ['2110014', '2', '5', null, null], ['2110014', '2', '5', null, null],
    ['2110003', '2', null, '4', '1'], ['2110003', '2', null, '3', '1'],
    ['2110014', '2', '5', null, null],
  ]);
  assert.deepEqual(logs, ['深海潜艇 #9 使用零件 #3（剩余深度点 1）', '深海潜艇 #9 深度提升至 6']);
});

test('加深或使用零件最终不可读、授权中断或频率保护时结束批次', async () => {
  const replies = [
    { ok: false, data: null },
    { ok: false, data: { ecode: -10004 }, authExpired: true },
    { ok: false, data: { ecode: -3 }, freqCooldownUntil: 100_000 },
  ];
  for (const reply of replies) {
    for (const extra of [0, 2]) {
      const calls = [];
      const data = home({ vt1574: 2, vt1573: 1, vSubmarine: [{ index: 9, status: 0, high: 5, extra }] });
      const upgrade = planDeepSeaUpgrade(data, { qtAutoLevelUpDeep: true, qtAutoLevelUpNumb: 9, qtAutoLevelUpToDeep: 7 });
      const result = await upgradeDesktopDeepSea({
        cgi: { async callNC(name) { calls.push(name); return reply; } },
        active: () => true, check: (result) => !result.authExpired && !result.freqCooldownUntil,
        log() { assert.fail('未确认的操作不应记录成功'); },
      }, upgrade);
      assert.deepEqual(calls, [extra ? 'NCQTPlusDeep' : 'NCQTLevelUpQT']);
      assert.equal(result.next, reply.data === null ? 'unconfirmed' : 'stopped');
    }
  }
});

test('升深的两种表单重试四次，最后一份可读超时仍返回调用方', async () => {
  await Promise.all([
    ['NCQTPlusDeep', { index: 2, type: 5 }, ['2110014', '2', '5', null, null]],
    ['NCQTLevelUpQT', { index: 2, id: 4, num: 1 }, ['2110003', '2', null, '4', '1']],
  ].map(async ([action, form, expected]) => {
    const calls = [];
    const responses = [() => new Response('not json'), () => Response.json({ errorType: 'timeOut' }),
      () => Response.json({ ecode: -10000 }), () => Response.json({ ecode: -10000 })];
    const client = new CgiClient({ now: () => 100_000, gtk: () => '', async fetch(url, init) {
      const fields = new URLSearchParams(init.body);
      calls.push([new URL(url).searchParams.get('act'), ...['index', 'type', 'id', 'num'].map((name) => fields.get(name))]);
      return responses[calls.length - 1]();
    } });
    client.setPacing(false);
    const reply = await client.callNC(action, form);
    assert.deepEqual(calls, Array.from({ length: 4 }, () => expected));
    assert.equal(reply.attempts, 4);
    assert.equal(reply.data.ecode, -10000);
  }));
});

test('最后一份可读超时仍按拒绝消耗当轮缓存并继续选择下一件零件', async () => {
  const calls = [];
  const responses = [{ ecode: -10000 }, { errorType: 'timeOut' }, { ecode: -10000 }, { ecode: '0', vt1502: 6 }];
  const plan = planDeepSeaUpgrade(home({ vt1574: 1, vt1573: 1, vSubmarine: [{ index: 9, status: 0, high: 5, extra: 2 }] }),
    { qtAutoLevelUpDeep: true, qtAutoLevelUpNumb: 9, qtAutoLevelUpToDeep: 7 });
  const outcome = await upgradeDesktopDeepSea({
    cgi: { async callNC(action, fields) {
      calls.push([action, fields.id]);
      return { ok: false, data: responses.shift() };
    } },
    active: () => true, check: () => true, log() {},
  }, plan);
  assert.deepEqual(calls, [['NCQTPlusDeep', undefined], ['NCQTPlusDeep', undefined], ['NCQTLevelUpQT', 4], ['NCQTLevelUpQT', 3]]);
  assert.equal(outcome.next, 'refresh');
  assert.equal(outcome.high, 5);
  assert.equal(outcome.extra, 0);
  assert.ok(outcome.parts.every(({ count }) => count === 0));
  assert.equal(outcome.stock.vt1502, 6);
});

test('零件成功后加深无法读取时保留已确认的扣件与矿石', async () => {
  const plan = planDeepSeaUpgrade(home({ vt1574: 2, vSubmarine: [{ index: 9, status: 0, high: 5, extra: 0 }] }),
    { qtAutoLevelUpDeep: true, qtAutoLevelUpNumb: 9, qtAutoLevelUpToDeep: 7 });
  const result = await upgradeDesktopDeepSea({
    cgi: { async callNC(action) { return action === 'NCQTLevelUpQT' ? ok({ extra: 1, vt1501: 7 }) : { ok: false, data: null }; } },
    active: () => true, check: () => true, log() {},
  }, plan);
  assert.equal(result.next, 'unconfirmed');
  assert.equal(result.parts[0].count, 1);
  assert.equal(result.extra, 1);
  assert.equal(result.stock.vt1501, 7);
});

test('只耗零件时保留库存调整并处理同轮到期潜艇，失败首页也保留缓存', async () => {
  const calls = [];
  const data = home({ vt1574: 1, vt1501: 9, vSubmarine: [
    { index: 9, status: 0, high: 5, extra: 0 }, { index: 8, status: 1, stamp: 99 },
  ] });
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS, qtAutoLevelUpDeep: true, qtAutoLevelUpNumb: 9, qtAutoLevelUpToDeep: 7 },
    ranchAuthRevision: 1, log() {}, session: { loggedIn: true, now: () => 100_000 },
    gamedata: { deepSeaOres: () => oreCatalog }, workPhase: { farm: { state: 'working', revision: 2 } },
    manualWork: { farm: true }, lastDeepSeaHome: data, deepSeaQueue: Promise.resolve(), deepSeaAttempts: new Map(),
    status: { state: 'working', farm: { deepSea: { orders: [] } } },
    cgi: {
      async callNC(action, fields) {
        calls.push([action, fields]);
        return action === 'NCQTLevelUpQT' ? ok({ vt1502: 4 }) : { ok: false, data: { ecode: -7 } };
      },
      async getDeepSeaIndex() { calls.push(['home']); return { ok: false, data: { ecode: -7 } }; },
    },
  });
  await worker.checkDeepSeaWork();
  assert.deepEqual(calls, [['NCQTLevelUpQT', { index: 1, id: 4, num: 1 }], ['NCQTCallBack', { index: 8 }], ['home']]);
  assert.equal(worker.lastDeepSeaHome.vt1574, 0);
  assert.equal(worker.lastDeepSeaHome.vt1501, 0);
  assert.equal(worker.lastDeepSeaHome.vt1502, 4);
  await worker.checkDeepSeaWork();
  assert.deepEqual(calls.slice(3), [['NCQTCallBack', { index: 8 }], ['home']]);
});

test('设置在升深重试等待时改变，取消旧写请求并回读首页', async () => {
  const calls = [];
  const data = home({ vSubmarine: [{ index: 9, status: 0, high: 5, extra: 1 }], vt1579: 0 });
  const cgi = new CgiClient({ now: () => 100_000, gtk: () => '', async fetch(url) {
    const act = new URL(url).searchParams.get('act');
    calls.push(act);
    if (act === '2110014') {
      worker.farm.qtAutoLevelUpToDeep = 9;
      return new Response('not json');
    }
    return Response.json({ ecode: 0 });
  } });
  cgi.setPacing(false);
  cgi.getDeepSeaIndex = async () => { calls.push('home'); return ok(data); };
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS, qtAutoLevelUpDeep: true, qtAutoLevelUpNumb: 9, qtAutoLevelUpToDeep: 7 },
    ranchAuthRevision: 1, log() {}, session: { loggedIn: true, now: () => 100_000 },
    gamedata: { deepSeaOres: () => oreCatalog }, workPhase: { farm: { state: 'working', revision: 2 } },
    manualWork: { farm: true }, lastDeepSeaHome: data, deepSeaQueue: Promise.resolve(), deepSeaAttempts: new Map(), cgi,
    status: { state: 'working', farm: { deepSea: { orders: [] } } },
  });
  await worker.checkDeepSeaWork();
  assert.deepEqual(calls, ['2110014', 'home', '2110010']);
  assert.equal(worker.lastDeepSeaHome.vSubmarine[0].extra, 1);
});

test('实际 CGI 保留解锁、单件升级和增加深度的端点与表单', async () => {
  const calls = [];
  const client = new CgiClient({ now: () => 100_000, gtk: () => '', async fetch(url, init) {
    const query = new URL(url).searchParams;
    const params = new URLSearchParams(init.body);
    calls.push([query.get('act'), query.get('cmd'), params.get('index'), params.get('id'), params.get('num'), params.get('type')]);
    return new Response('{"ecode":0}');
  } });
  await client.callNCOnce('NCQTUnlockQT', {});
  await client.callNCOnce('NCQTUnlockOrder', {});
  await client.callNCOnce('NCQTLevelUpQT', { index: 2, id: 4, num: 1 });
  await client.callNCOnce('NCQTPlusDeep', { index: 2, type: 5 });
  assert.deepEqual(calls, [
    ['2110002', null, null, null, null, null],
    ['2110008', 'unlock', null, null, null, null],
    ['2110003', null, '2', '4', '1', null],
    ['2110014', null, '2', null, null, '5'],
  ]);
});

test('商店同时按两组可买位和限购位筛选，再按编号与原版价格扣余额', async () => {
  const calls = [];
  const balances = [];
  const log = [];
  await exchangeDesktopDeepSeaShop({
    balance: 540,
    options: () => ['黄色营养液', '36', '红晶石', '初级零件'],
    check: () => true,
    log: (message) => log.push(message),
    onPurchase: (balance) => balances.push(balance),
    cgi: {
      async callNC(action, params) {
        calls.push(params.id === undefined ? [action] : [action, params.id]);
        if (action === 'NCQTShopHome') return ok({
          exShop: String(shopMask(1, [1, 2, 3, 23, 32])), exShopLimit: shopMask(1, [2, 7]),
          exShop2: shopMask(32, [32, 35, 36, 44, 48]), exShopLimit2: shopMask(32, [33]),
          list: [{ id: 58, name: '初级零件' }],
        });
        return params.id === 44 ? ok({ pkg: [{ name: '深海红晶石', num: '2' }] }) : ok();
      },
    },
  });
  assert.deepEqual(calls, [['NCQTShopHome'], ...[1, 3, 23, 32, 32, 35, 44].map((id) => ['NCQTShopBuy', id])]);
  assert.deepEqual(balances, [530, 480, 380, 340, 300, 200, 0]);
  assert.match(log.at(-1), /#44 深海红晶石×2（深海金币 −200）/);
});

test('首页在订单回读后兑换，确认只更新矿石和金币，最后无法读取时回读首页', async () => {
  const calls = [];
  let coin = 100;
  let parts = 2;
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS, qtAutoOrder: true, qtExchangeItems: ['初级零件', '中级零件'] },
    log() {}, ranchAuthRevision: 1,
    gamedata: { deepSeaOres: () => oreCatalog },
    session: { loggedIn: true, qq: '100001', now: () => 100_000 },
    status: { state: 'working', farm: { deepSea: { orders: [] } } },
    cgi: {
      async getDeepSeaIndex() { calls.push(['home']); return ok(home({ coin, vt1571: parts, vt1579: 0 })); },
      async getDeepSeaOrders() { calls.push(['orders']); return ok({ order: [], vt1501: 9 }); },
      async callNC(name, { id }) {
        if (name === 'NCQTShopHome') { calls.push([name]); return ok({ exShop: shopMask(1, [1, 2, 3, 4]) }); }
        calls.push([name, id]);
        if (id === 1) return { ok: false, data: { errorType: 'timeOut' } };
        if (id === 2) {
          assert.equal(worker.status.farm.deepSea.coin, 100);
          coin -= 20;
          parts += 2;
          return { ok: false, data: { ecode: '0', vt1571: parts, vt1502: 6 } };
        }
        if (id === 3) {
          assert.equal(worker.status.farm.deepSea.coin, 80);
          assert.equal(worker.lastDeepSeaHome.vt1571, 2);
          assert.equal(worker.lastDeepSeaHome.vt1501, 0);
          assert.equal(worker.lastDeepSeaHome.vt1502, 6);
          coin -= 50;
          return { ok: false, data: null };
        }
        throw new Error('上笔兑换结果未确认');
      },
    },
  });
  await worker.refreshDeepSeaHome(1, () => true);
  assert.deepEqual(calls, [
    ['home'], ['orders'], ['NCQTShopHome'], ['NCQTShopBuy', 1], ['NCQTShopBuy', 2], ['NCQTShopBuy', 3], ['home'],
  ]);
  assert.equal(worker.status.farm.deepSea.coin, 30);
  assert.equal(worker.lastDeepSeaHome.coin, 30);
  assert.equal(worker.lastDeepSeaHome.vt1571, 4);
  calls.length = 0;
  await worker.refreshDeepSeaHome(1, () => false, true);
  assert.deepEqual(calls, [['home'], ['orders']]);
});

test('原版深海流程在未勾选兑换商品时仍查询商店', async () => {
  const calls = [];
  await exchangeDesktopDeepSeaShop({
    balance: 100, options: () => [], check: () => true, log() {}, onPurchase: assert.fail,
    cgi: { async callNC(action) { calls.push(action); return ok({ exShop: 1 }); } },
  });
  assert.deepEqual(calls, ['NCQTShopHome']);
});

test('深海商店四次尝试使用同一兑换编号，最后一份解析回包交给商店', async () => {
  const calls = [];
  const replies = [() => new Response('not json'), () => Response.json({ errorType: 'timeOut' }),
    () => Response.json({ ecode: -10000 }), () => Response.json({ ecode: -10 })];
  const client = new CgiClient({ now: () => 100_000, gtk: () => '', async fetch(url, init) {
    const parsed = new URL(url);
    const params = new URLSearchParams(init.body);
    calls.push([parsed.pathname, parsed.searchParams.get('act'), params.get('id')]);
    return replies[calls.length - 1]();
  } });
  client.setPacing(false);
  const reply = await client.callNC('NCQTShopBuy', { id: 32 });
  assert.deepEqual(calls, Array.from({ length: 4 }, () => ['/cgi-bin/exchange', '2110012', '32']));
  assert.equal(reply.attempts, 4);
  assert.equal(reply.data.ecode, -10);
});

test('订单按原数组编号、矿石可达性与库存判定，金币和响应内 id 不参与', () => {
  const rows = readDeepSeaOrders({ order: [
    null, order([need(1501), need(1502), need(1503)]),
    order([need(1501), need(1502)], { addCoin: 10000 }),
    order([need(1505), need(1501), need(1502)]),
    order([need(1501, 12), need(1502), need(1503)]),
    order(undefined, { status: 1, stamp: 100 }),
    order([need(1501, '1x')]),
    order([]),
  ] });
  assert.deepEqual(rows.map(({ idx }) => idx), [2, 3, 4, 5, 6, 7, 8]);
  const stock = { vt1501: 11, vt1502: 12, vt1503: 10, vt1505: 20 };
  const options = { qtAutoOrderLow: 3, qtAutoOrderMuch: false };
  const plan = planDeepSeaOrders(orderHome(), stock, rows, oreCatalog, options, 99);
  assert.deepEqual(plan, { due: false, actions: [
    { idx: 2, action: 'NCQTOrderCommit' },
    { idx: 3, action: 'NCQTOrderRefresh' },
    { idx: 4, action: 'NCQTOrderRefresh' },
    { idx: 5, action: 'NCQTOrderRefresh' },
    { idx: 8, action: 'NCQTOrderRefresh' },
  ] });
  const threshold = planDeepSeaOrders(orderHome(), { ...stock, vt1505: 10 }, rows, oreCatalog, options, 100);
  assert.equal(threshold.due, true);
  assert.equal(threshold.actions.some(({ idx }) => idx === 5), false);
  const expired = readDeepSeaOrders({ order: [order(undefined, { status: 1, stamp: 0 })] });
  assert.equal(planDeepSeaOrders(orderHome(), stock, expired, oreCatalog, options, 99).due, true);
});

test('库存前二须齐备全部矿石，同库存优先浅层矿，低等级特例把提交门槛降到一条', () => {
  const rows = readDeepSeaOrders({ order: [
    order([need(1501)]), order([need(1502)]), order([need(1503)]), order([need(1501), need(1504, 11)]),
  ] });
  const stock = { vt1501: 10, vt1502: 10, vt1503: 10, vt1504: 10, vt1505: 100 };
  const options = { qtAutoOrderLow: 3, qtAutoOrderMuch: true };
  const actions = planDeepSeaOrders(orderHome(), stock, rows, oreCatalog, options, 10).actions;
  assert.deepEqual(actions.map(({ action }) => action), [
    'NCQTOrderCommit', 'NCQTOrderCommit', 'NCQTOrderRefresh', 'NCQTOrderRefresh',
  ]);
  assert.deepEqual(planDeepSeaOrders(orderHome({ level: 4 }), stock, rows, oreCatalog, options, 10).actions
    .map(({ idx }) => idx), [1, 2, 3]);
  const deeperBoat = orderHome({ level: 4, skill: [{ index: 6, id: 3, level: 1 }],
    vSubmarine: [{ index: 3, status: 0, high: 13, skill: [6] }] });
  assert.deepEqual(planDeepSeaOrders(deeperBoat, stock, rows, oreCatalog, options, 10).actions, actions);
});

test('订单首页按低 32 位解析状态、奖励和矿石，省略的冷却秒按零处理', () => {
  const rows = readDeepSeaOrders({ order: [null, {
    status: '4294967296', addCoin: '4294967297', addExp: '4294967295',
    o: [{ id: '4294968797', num: '$100000003' }, need(1502, 2)],
  }, { status: '4294967297' }] });
  assert.deepEqual(rows, [
    { idx: 2, status: 0, stamp: 0, coin: 1, exp: -1, needs: [need(1501, 3), need(1502, 2)] },
    { idx: 3, status: 1, stamp: 0, coin: 0, exp: 0, needs: undefined },
  ]);
  const result = planDeepSeaOrders(orderHome(), { vt1501: '4294967299', vt1502: 2 }, rows, oreCatalog,
    { qtAutoOrderLow: 2, qtAutoOrderMuch: false }, 100);
  assert.deepEqual(result, { actions: [{ idx: 2, action: 'NCQTOrderCommit' }], due: true });
});

function orderWorker({ data, write }) {
  const calls = [];
  const messages = [];
  const clock = { now: 99 };
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS, qtAutoOrder: true }, log(_domain, message) { messages.push(message); }, userAction() {}, ranchAuthRevision: 1,
    session: { loggedIn: true, qq: '100001', now: () => clock.now * 1000 },
    workPhase: { farm: { state: 'working', revision: 2 } }, manualWork: { farm: true },
    gamedata: { deepSeaOres: () => oreCatalog, stone: (id) => id === 1501 ? { name: '原版矿石' } : undefined },
    lastDeepSeaHome: orderHome(), deepSeaQueue: Promise.resolve(), deepSeaOrderHomeRetryAt: 0,
    status: { state: 'working', farm: { deepSea: { orders: [] } } },
    cgi: {
      async getDeepSeaOrders() { calls.push(['home']); return ok(data()); },
      async callNC(name, params) { calls.push([name, params]); return write(name, params); },
    },
  });
  return { worker, calls, clock, messages };
}

test('订单写入用最新回包库存重算后续槽，并在冷却截止时回读', async () => {
  let rows = [null, order([need(1501, 3), need(1502, 2)]), order([need(1501, 3), need(1502, 2)])];
  let stock = { vt1501: 3, vt1502: 2 };
  const { worker, calls, clock } = orderWorker({ data: () => ({ order: rows, ...stock }), write() {
    rows = [null, order(undefined, { status: 1, stamp: 100 }), rows[2]];
    stock = { vt1501: 0, vt1502: 0 };
    return ok(stock);
  } });
  await worker.checkDeepSeaOrders();
  assert.equal(worker.status.farm.deepSea.orders[0].needs, '原版矿石×3 + 矿石#1502×2');
  assert.equal(worker.status.farm.deepSea.orders[0].affordable, true);
  assert.equal(worker.lastDeepSeaHome.vt1501, 3);
  await Promise.all([worker.checkDeepSeaOrders(), worker.checkDeepSeaOrders()]);
  assert.deepEqual(calls, [['home'], ['NCQTOrderCommit', { id: 2 }], ['home']]);
  assert.equal(worker.lastDeepSeaHome.vt1501, 0);
  assert.equal(worker.status.farm.deepSea.orders[0].readyAt, 100);
  assert.equal(worker.status.farm.deepSea.orders[1].affordable, false);
  await worker.checkDeepSeaOrders();
  assert.equal(calls.length, 3);
  clock.now = 100;
  await worker.checkDeepSeaOrders();
  assert.deepEqual(calls.at(-1), ['home']);
  assert.equal(calls.length, 4);
});

test('非 200 或与超时冲突的成功码不入账，下一单仍按原版位宽更新库存和余额', async () => {
  for (const uncertain of [{ ...ok({ addCoin: 99 }), httpStatus: 201 }, ok({ addCoin: 99, errorType: 'timeOut' })]) {
    const slot = order([need(1501, 3), need(1502, 2)]);
    const initial = { order: [slot, slot], vt1501: 3, vt1502: 2 };
    let reads = 0;
    const { worker, calls, messages } = orderWorker({
      data: () => ++reads === 1 ? initial : {},
      write: (_action, { id }) => id === 1 ? uncertain : ok({
        addCoin: '9007199254740993', addExp: '4294967299', vt1501: '4294967298', vt1502: '4294967295',
      }),
    });
    Object.assign(worker.lastDeepSeaHome, { coin: 2147483647, exp: -1 });
    await worker.checkDeepSeaOrders();
    await worker.checkDeepSeaOrders();
    assert.deepEqual(calls, [['home'], ['NCQTOrderCommit', { id: 1 }], ['NCQTOrderCommit', { id: 2 }], ['home']]);
    assert.equal(worker.status.farm.deepSea.coin, -2147483648);
    assert.equal(worker.status.farm.deepSea.exp, 2);
    assert.equal(worker.lastDeepSeaHome.vt1501, 2);
    assert.equal(worker.lastDeepSeaHome.vt1502, -1);
    assert.equal(worker.deepSeaStorageRows().find(({ id }) => id === 1502).num, -1);
    assert.ok(messages.includes('深海订单 #2 已提交（深海金币 +9007199254740993，经验 +4294967299）'));
    assert.equal(messages.some(message => message.includes('#1 已提交')), false);
  }
});

test('深海 CGI 保留完整奖励数和矿石高位供业务解码', async () => {
  const cgi = new CgiClient({ now: () => 100_000, gtk: () => '', async fetch() {
    return new Response('{"ecode":0,"addCoin":9007199254740993,"vt1501":9007199254740995}');
  } });
  const reply = await cgi.callNC('NCQTOrderCommit', { id: 2 });
  assert.equal(reply.data.addCoin, '9007199254740993');
  assert.equal(reply.data.vt1501, '9007199254740995');
});

test('一个订单槽回包不可读时，另一槽到期仍按时回读首页', async () => {
  const initial = { order: [order([need(1501, 3), need(1502, 2)]), order(undefined, { status: 1, stamp: 100 })],
    vt1501: 3, vt1502: 2 };
  let reads = 0;
  const { worker, calls, clock } = orderWorker({
    data: () => {
      reads++;
      if (reads === 1) return initial;
      if (reads === 2) return {};
      return { order: initial.order.map(() => order(undefined, { status: 1, stamp: 200 })) };
    },
    write: () => ({ ok: false, data: null }),
  });
  await worker.checkDeepSeaOrders();
  await worker.checkDeepSeaOrders();
  assert.deepEqual(calls, [['home'], ['NCQTOrderCommit', { id: 1 }], ['home']]);
  clock.now = 100;
  await worker.checkDeepSeaOrders();
  assert.deepEqual(calls, [['home'], ['NCQTOrderCommit', { id: 1 }], ['home'], ['home']]);
});

test('深海首页分别展示原艇位和艇号、经验门槛、探索深度及四项属性', async () => {
  let level = 5;
  const { worker } = orderWorker({ data: () => ({ order: [] }) });
  worker.cgi.getDeepSeaIndex = async () => ok(orderHome({ level, exp: '1250', vt1579: 0,
    skill: [{ index: 42, id: 3, level: 2 }, { index: 43, id: 4, level: 4 }],
    vSubmarine: [null, { index: 9, level: 3, high: 13, status: 1, stamp: 115, areaid: 3, skill: [42, 43],
      jg: 7, wz: '8', shb: 9, xy: '10' }],
  }));
  await worker.refreshDeepSeaHome(1, () => false);
  const deepSea = worker.status.farm.deepSea;
  assert.equal(deepSea.exp, 1250);
  assert.equal(deepSea.expTarget, 3600);
  assert.deepEqual(deepSea.submarines, [{ slot: 2, index: 9, level: 3, high: 13, status: '探险中', readyAt: 115,
    explorationBonus: 4, area: 3, durability: 7, armament: 8, evasion: 9, luck: 10 }]);
  level = 71;
  await worker.refreshDeepSeaHome(1, () => false);
  assert.equal(deepSea.expTarget, 999999);
});

test('深海首页读回后至少显示第一海域，未读取时保留未知状态', async () => {
  const { worker } = orderWorker({ data: () => ({ order: [] }) });
  assert.equal(worker.status.farm.deepSea.unlockArea, undefined);
  for (const [fields, expected] of [[{ unlockArea: '4' }, 4], [{}, 1], [{ unlockArea: -1 }, 1], [{ unlockArea: 1 }, 1]]) {
    worker.cgi.getDeepSeaIndex = async () => ok(home({ ...fields, vt1579: 0 }));
    await worker.refreshDeepSeaHome(1, () => false);
    assert.equal(worker.status.farm.deepSea.unlockArea, expected);
  }
});

test('领用已有矿石后即使订单首页失败，也用最新库存重算各槽可提交状态', async () => {
  const rows = [null, order([need(1501, 3)]), order([need(1502, 2)]), order(undefined, { status: 1, stamp: 100 })];
  const { worker } = orderWorker({ data: () => ({ order: rows, vt1501: 3, vt1502: 1 }) });
  await worker.readDeepSeaOrderHome(1);
  assert.equal(worker.status.farm.deepSea.viewRevision, 1);
  assert.deepEqual(worker.status.farm.deepSea.orders.map(({ idx, affordable }) => [idx, affordable]), [[2, true], [3, false], [4, undefined]]);
  worker.syncDeepSeaOreStock({ vt1502: 2 });
  worker.cgi.getDeepSeaOrders = async () => ({ ok: false, data: { ecode: -7 } });
  await worker.readDeepSeaOrderHome(1);
  assert.deepEqual(worker.status.farm.deepSea.orders.map(({ idx, affordable }) => [idx, affordable]), [[2, false], [3, true], [4, undefined]]);
  assert.equal(worker.status.farm.deepSea.viewRevision, 1);
  worker.cgi.getDeepSeaIndex = async () => ok(orderHome({ vt1579: 0 }));
  await worker.refreshDeepSeaHome(1, () => false);
  assert.deepEqual(worker.status.farm.deepSea.orders.map(({ affordable }) => affordable), [false, false, undefined]);
  assert.equal(worker.status.farm.deepSea.viewRevision, 2);
});

test('手动刷新保留数组槽号、关闭自动提交仍可使用，并串行回读合法空列表', async () => {
  let rows = [null, order(undefined, { status: 1, stamp: 180 })];
  const { worker, calls } = orderWorker({ data: () => ({ order: rows }), write() { rows = []; return ok(); } });
  worker.farm.qtAutoOrder = false;
  await worker.readDeepSeaOrderHome(1);
  const action = () => worker.executePopupAction('刷新订单', 'farm', { targetId: 2, menu: 'QTOrderMenu' });
  const [first, second] = await Promise.all([action(), action()]);
  assert.equal(first.ok, true);
  assert.equal(second.ok, false);
  assert.deepEqual(calls, [['home'], ['NCQTOrderRefresh', { id: 2 }], ['home']]);
  assert.deepEqual(worker.status.farm.deepSea.orders, []);
});

test('订单明确拒绝仍检查下一槽，成功覆盖库存并使用实际奖励，首页失败保留原订单', async () => {
  let reads = 0;
  const available = order([need(1501, 3), need(1502, 2)], { addCoin: 900, addExp: 300 });
  const rows = [null, order([need(1505)]), available, available];
  const { worker, calls, clock, messages } = orderWorker({
    data: () => ++reads === 1 ? { order: rows, vt1501: 3, vt1502: 2, vt1504: 8 } : { ecode: -7 },
    write(name) {
      return name === 'NCQTOrderRefresh' ? { ok: false, data: { ecode: -10000 } }
        : { ok: false, data: { ecode: '0', addCoin: '7' } };
    },
  });
  Object.assign(worker.lastDeepSeaHome, { coin: '40', exp: '5' });
  await worker.checkDeepSeaOrders();
  const cached = worker.lastDeepSeaOrders.rows;
  await worker.checkDeepSeaOrders();
  assert.deepEqual(calls, [['home'], ['NCQTOrderRefresh', { id: 2 }], ['NCQTOrderCommit', { id: 3 }], ['home']]);
  assert.equal(worker.lastDeepSeaOrders.rows, cached);
  assert.equal(worker.lastDeepSeaHome.vt1504, 0);
  assert.equal(worker.lastDeepSeaHome.exp, 5);
  assert.equal(worker.lastDeepSeaHome.coin, 47);
  assert.equal(worker.status.farm.deepSea.coin, 47);
  assert.ok(messages.some((message) => /#3 已提交.*金币 \+7.*经验 \+0/.test(message)));
  clock.now++;
  await worker.checkDeepSeaOrders();
  assert.deepEqual(calls.slice(4), [['NCQTOrderRefresh', { id: 2 }], ['home']]);
});

test('手动刷新收到明确失败仍回读，成功订单首页清零缺失的矿石库存', async () => {
  let reads = 0;
  const { worker, calls } = orderWorker({
    data: () => ++reads === 1 ? { order: [null, order([])], vt1501: 4 } : { order: [] },
    write: () => ({ ok: false, message: '订单已变化', data: { ecode: -10 } }),
  });
  await worker.readDeepSeaOrderHome(1);
  assert.equal(worker.lastDeepSeaHome.vt1501, 4);
  const result = await worker.executePopupAction('刷新订单', 'farm', { targetId: 2, menu: 'QTOrderMenu' });
  assert.deepEqual(result, { ok: false, message: '订单已变化' });
  assert.deepEqual(calls, [['home'], ['NCQTOrderRefresh', { id: 2 }], ['home']]);
  assert.deepEqual(worker.status.farm.deepSea.orders, []);
  assert.equal(worker.lastDeepSeaHome.vt1501, 0);
});

test('顺序尝试无法读取的写回包结束当批，首页恢复后用新订单接续', async () => {
  let reads = 0;
  const item = order([need(1501), need(1502)]);
  const { worker, calls, clock } = orderWorker({
    data() {
      reads++;
      if (reads === 2) return { ecode: -7 };
      return { order: [reads === 1 ? item : null, item], vt1501: 3, vt1502: 3 };
    },
    write(_name, { id }) { return id === 1 ? { ok: false, data: null } : ok(); },
  });
  await worker.checkDeepSeaOrders();
  await worker.checkDeepSeaOrders();
  assert.deepEqual(calls, [['home'], ['NCQTOrderCommit', { id: 1 }], ['home']]);
  clock.now += 4;
  await worker.checkDeepSeaOrders();
  assert.equal(calls.length, 3);
  // The periodic account read supplies the authoritative slots before the next timer pass.
  await worker.readDeepSeaOrderHome(1);
  await worker.checkDeepSeaOrders();
  assert.deepEqual(calls.slice(3), [['home'], ['NCQTOrderCommit', { id: 2 }], ['home']]);
});

test('订单首页、提交及重抽按原端点重试四次，全部沿用同一槽号和动作', async () => {
  await Promise.all([['NCQTOrderHome', 'index'], ['NCQTOrderCommit', 'draw'], ['NCQTOrderRefresh', 'ref']].map(async ([action, command]) => {
    const forms = [];
    const slot = command === 'index' ? null : '2';
    const replies = [() => new Response('not json'), () => Response.json({ errorType: 'timeOut' }),
      () => Response.json({ ecode: -10000 }), () => Response.json({ ecode: -10 })];
    const client = new CgiClient({ now: () => 100_000, gtk: () => '', async fetch(url, init) {
      const query = new URL(url).searchParams;
      const params = new URLSearchParams(init.body);
      forms.push([query.get('act'), query.get('cmd'), params.get('id')]);
      return replies[forms.length - 1]();
    } });
    client.setPacing(false);
    const result = command === 'index' ? await client.getDeepSeaOrders() : await client.callNC(action, { id: 2 });
    assert.deepEqual(forms, Array.from({ length: 4 }, () => ['2110008', command, slot]));
    assert.equal(result.attempts, 4);
    assert.equal(result.data.ecode, -10);
  }));
});

test('矿石仓库打开时读内存，只有显式刷新且开启订单时才请求首页', async () => {
  const { worker, calls } = orderWorker({ data: () => ({ order: [], vt1503: '11', vt1579: 55, vt1599: 19 }) });
  worker.gamedata.deepSeaOres = () => [oreCatalog[2], oreCatalog[0], { id: 1504, minDepth: 11, areas: [3, 4] }];
  worker.cgi.getDeepSeaIndex = async () => assert.fail('仓库不应自行发深海首页请求');
  assert.deepEqual((await worker.storageData('stone')).items.map(({ id, num, depth, area }) => [id, num, depth, area]), [
    [1503, 0, '9', '      2 '], [1501, 0, '5', '   1 '], [1504, 0, '11', '         3 4 '],
  ]);
  assert.deepEqual(calls, []);
  worker.farm.qtAutoOrder = false;
  assert.deepEqual((await worker.refreshDeepSeaStorage()).items.map(({ num }) => num), [0, 0, 0]);
  assert.deepEqual(calls, []);
  worker.farm.qtAutoOrder = true;
  assert.deepEqual((await worker.refreshDeepSeaStorage()).items.map(({ id, num, depth, area }) => [id, num, depth, area]), [
    [1503, 11, '9', '      2 '], [1501, 0, '5', '   1 '], [1504, 0, '11', '         3 4 '],
  ]);
  assert.equal((await worker.storageData('stone')).items[0].num, 11);
  assert.deepEqual(calls, [['home']]);
  worker.cgi.getDeepSeaOrders = async () => ({ ok: false, message: '订单读取失败' });
  const failure = await worker.refreshDeepSeaStorage();
  assert.match(failure.error, /订单读取失败/);
  assert.equal(failure.items[0].num, 11);
  worker.farm.qtAutoOrder = false;
  assert.equal((await worker.refreshDeepSeaStorage()).error, undefined);
  assert.deepEqual((await worker.storageData('stone')).items.map(({ num }) => num), [11, 0, 0]);
  assert.deepEqual(calls, [['home']]);
});

test('原版矿石从 virtual 目录读取深度及产出海域，按库存并列深度选择最浅合格艇', async () => {
  const game = new GameData();
  await game.refresh();
  const catalog = game.deepSeaOres();
  assert.equal(catalog.length, 22);
  assert.deepEqual(catalog[2], { id: 1503, minDepth: 7, areas: [1, 2] });
  assert.deepEqual(catalog.at(-1), { id: 1522, minDepth: 118, areas: [10] });

  const snapshot = { vt1501: 2, vt1503: 2, oil: 90, unlockArea: 2,
    skill: [{ index: 10, id: 3, level: 1 }],
    vSubmarine: [{ index: 1, status: 0, high: 7 }, { index: 8, status: 0, high: 5, skill: [10] }, { index: 4, status: 0, high: 10 }],
  };
  const opts = { qtAutoGo: true, qtBanNumb: true, qtBanNumbList: '1/10' };
  const result = planDeepSeaDispatch(snapshot, [catalog[0], catalog[2]], opts);
  assert.deepEqual(result.departures, [{ index: 8, ore: 1503, areaid: 2 }, { index: 4, ore: 1501, areaid: 1 }]);
  assert.equal(result.needsFuel, false);
  const locked = planDeepSeaDispatch({ ...snapshot, unlockArea: 1 }, [catalog[0], catalog[2]], opts);
  assert.equal(locked.departures[0].areaid, 1);
});

test('节能参与缺油门槛，已有能采到矿石的艇时库存差严格大于五才再派', () => {
  const ores = [{ id: 1505, minDepth: 11, areas: [2] }, { id: 1506, minDepth: 14, areas: [2, 3] }];
  const opts = { qtAutoGo: true, qtBanNumb: false, qtBanNumbList: '' };
  const idle = { index: 9, high: 14, status: 0, areaid: 0, skill: [8] };
  const data = { oil: 43, unlockArea: 2, vt1505: 1, vt1506: 6,
    skill: [{ index: 8, id: 4, level: 1 }], vSubmarine: [idle, { index: 11, high: 15, status: 1, areaid: 2 }],
  };
  assert.deepEqual(planDeepSeaDispatch(data, ores, opts), { departures: [], needsFuel: false });
  assert.deepEqual(planDeepSeaDispatch({ ...data, vt1506: 7 }, ores, opts), {
    departures: [{ index: 9, areaid: 2, ore: 1505 }], needsFuel: false,
  });
  assert.equal(planDeepSeaDispatch({ ...data, oil: 42, vt1506: 7 }, ores, opts).needsFuel, true);
  const banned = planDeepSeaDispatch({ ...data, oil: 42 }, ores, { ...opts, qtBanNumb: true, qtBanNumbList: '9' });
  assert.deepEqual(banned, { departures: [], needsFuel: false });
});

test('派遣计时器发现缺油时回读并开一次付费桶，下一轮派同一待命艇', async () => {
  const calls = [];
  const ship = { index: 9, level: 5, high: 11, status: 0 };
  let data = home({ oil: 40, vt1579: 0, vt1580: 4, unlockArea: 2, vSubmarine: [ship], vt1505: 0 });
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS, qtAutoGo: true, qtAutoOil: true }, log() {}, ranchAuthRevision: 1,
    gamedata: { deepSeaOres: () => [{ id: 1505, minDepth: 11, areas: [2, 3] }] },
    session: { loggedIn: true, qq: '100001', now: () => 100_000 },
    workPhase: { farm: { state: 'working', revision: 2 } }, manualWork: { farm: true },
    lastDeepSeaHome: data, deepSeaQueue: Promise.resolve(), deepSeaAttempts: new Map(),
    status: { state: 'working', farm: { deepSea: { orders: [] } } },
    cgi: {
      async getDeepSeaIndex() { calls.push(['home']); return ok(data); },
      async callNC(name, params) {
        calls.push([name, params]);
        if (name === 'NCQTShopHome') return ok();
        if (name === 'NCQTGetOil') {
          data = { ...data, oil: 80, vt1580: 3, vOil: [40, 40, 0, 0, 0] };
          return ok({ add: 40, vt1579: 0, vt1580: 3 });
        }
        data = { ...data, oil: 35, vSubmarine: [{ ...ship, status: 1, areaid: 2, stamp: 200 }] };
        return ok();
      },
    },
  });
  await worker.checkDeepSeaWork();
  assert.deepEqual(calls, [['home'], ['NCQTGetOil', { id: 2 }], ['NCQTShopHome', {}]]);
  assert.equal(worker.deepSeaPaidRequested, false);
  await worker.checkDeepSeaWork();
  assert.deepEqual(calls.slice(3), [['NCQTGo', { index: 9, areaid: 2 }], ['home'], ['NCQTShopHome', {}]]);
  assert.equal(worker.status.farm.deepSea.oil, 35);
});

const dispatchOres = [
  { id: 1501, minDepth: 5, areas: [1] }, { id: 1502, minDepth: 7, areas: [2] }, { id: 1503, minDepth: 11, areas: [3] },
];
const shallowBoat = { index: 9, level: 4, high: 7, status: 0, areaid: 0 };
const deepBoat = { index: 12, level: 5, high: 11, status: 0, areaid: 0 };
const dispatchHome = (overrides = {}) => home({ oil: 160, vt1579: 0, unlockArea: 3, vt1501: 0, vt1502: 5, vt1503: 30,
  vSubmarine: [shallowBoat, deepBoat], ...overrides });

test('派遣成功后矿石库存重新排序，后续派遣从新的次序继续', async () => {
  const calls = [];
  const options = { ...FARM_DEFAULTS, qtAutoGo: true };
  const stale = planDeepSeaDispatch(dispatchHome(), dispatchOres, options);
  assert.deepEqual(stale.departures.map(({ areaid }) => areaid), [1, 2]);
  const repliedStock = { vt1501: 1, vt1502: 40, vt1503: 3 };
  const result = await dispatchDesktopDeepSea({
    options: () => options, check: () => true, onFleet() {}, onUnconfirmed() {}, onFuelShortage() {}, log() {},
    onStock: (data) => Object.hasOwn(data, 'vt1501'),
    async readHome() { throw new Error('成功回包已有矿石库存'); },
    cgi: { async callNC(action, params) {
      calls.push([action, params]);
      return calls.length === 1 ? { ok: false, data: { ecode: '0', ...repliedStock } } : ok();
    } },
  }, dispatchHome(), dispatchOres);
  assert.deepEqual(calls, [
    ['NCQTGo', { index: 9, areaid: 1 }], ['NCQTGo', { index: 12, areaid: 3 }],
  ]);
  assert.deepEqual(result, { stopped: false, needsHome: true });
});

test('派遣明确拒绝和最终可解析超时都保留油耗并继续下一候选', async () => {
  const calls = [];
  const fleet = [];
  const result = await dispatchDesktopDeepSea({
    options: () => ({ ...FARM_DEFAULTS, qtAutoGo: true }), check: () => true,
    onFleet: (home) => fleet.push(home.oil), onUnconfirmed: assert.fail, onFuelShortage() {}, log() {},
    onStock() { return false; },
    async readHome() { throw new Error('只有 -11 立即在派遣中读取首页'); },
    cgi: { async callNC(action, params) {
      calls.push([action, params]);
      return { ok: false, data: { ecode: calls.length === 1 ? -2 : -10000 } };
    } },
  }, dispatchHome(), dispatchOres);
  assert.deepEqual(calls, [
    ['NCQTGo', { index: 9, areaid: 1 }], ['NCQTGo', { index: 9, areaid: 2 }], ['NCQTGo', { index: 12, areaid: 3 }],
  ]);
  assert.deepEqual(fleet, [120, 75, 25]);
  assert.deepEqual(result, { stopped: false, needsHome: true });
});

test('派遣回包不可读后跳过该艇，同轮继续处理另一艘待命艇', async () => {
  const calls = [];
  const unconfirmed = [];
  const result = await dispatchDesktopDeepSea({
    options: () => ({ ...FARM_DEFAULTS, qtAutoGo: true }), check: () => true,
    onFleet() {}, onUnconfirmed: (index) => unconfirmed.push(index), onFuelShortage() {}, log() {}, onStock() {},
    async readHome() { assert.fail('批末回读由工作器处理'); },
    cgi: { async callNC(action, params) {
      calls.push([action, params]);
      return calls.length === 1 ? { ok: false, data: null } : ok();
    } },
  }, dispatchHome(), dispatchOres);
  assert.deepEqual(calls, [['NCQTGo', { index: 9, areaid: 1 }], ['NCQTGo', { index: 12, areaid: 2 }]]);
  assert.deepEqual(unconfirmed, [9]);
  assert.deepEqual(result, { stopped: false, needsHome: true });
});

test('下一次舰队巡检只暂缓未确认的艇，仍可派出另一艘待命艇', async () => {
  const calls = [];
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS, qtAutoGo: true }, log() {}, ranchAuthRevision: 1,
    gamedata: { deepSeaOres: () => dispatchOres.slice(0, 1) },
    session: { loggedIn: true, qq: '100001', now: () => 101_000 },
    workPhase: { farm: { state: 'working', revision: 2 } }, manualWork: { farm: true },
    lastDeepSeaHome: dispatchHome(), deepSeaQueue: Promise.resolve(),
    deepSeaAttempts: new Map([[9, { action: 'NCQTGo', stamp: 0, until: 105 }]]),
    status: { state: 'working', farm: { deepSea: { orders: [] } } },
    cgi: {
      async getDeepSeaIndex() { calls.push(['home']); return { ok: false, data: null }; },
      async callNC(action, params) { calls.push([action, params]); return ok(); },
    },
  });
  await worker.checkDeepSeaWork();
  assert.deepEqual(calls, [['NCQTGo', { index: 12, areaid: 1 }], ['home']]);
});

test('原版派遣 CGI 最多四次，成功解析的非超时回包交给派遣层', async () => {
  const forms = [];
  const replies = [() => new Response('not json'), () => Response.json({ errorType: 'timeOut' }),
    () => Response.json({ ecode: -10000 }), () => Response.json({ ecode: -11 })];
  const cgi = new CgiClient({ now: () => 100_000, gtk: () => 0, uId: '80000000000000001', async fetch(url, init) {
    const parsed = new URL(url);
    assert.equal(parsed.searchParams.get('act'), '2110009');
    assert.equal(parsed.searchParams.get('cmd'), 'go');
    const params = new URLSearchParams(init.body);
    forms.push([params.get('index'), params.get('areaid')]);
    return replies[forms.length - 1]();
  } });
  cgi.setPacing(false);
  const result = await cgi.callNC('NCQTGo', { index: 9, areaid: 2 });
  assert.deepEqual(forms, Array.from({ length: 4 }, () => ['9', '2']));
  assert.equal(result.attempts, 4);
  assert.equal(result.data.ecode, -11);
});

test('只因库存差派遣时更新本地油量和艇状态，等待下一次常规首页', async () => {
  const calls = [];
  const data = dispatchHome({ vt1502: 0, vt1503: 30,
    vSubmarine: [shallowBoat, { ...deepBoat, status: 1, areaid: 2, stamp: 200 }] });
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS, qtAutoGo: true }, log() {}, ranchAuthRevision: 1,
    gamedata: { deepSeaOres: () => dispatchOres.slice(1) },
    session: { loggedIn: true, qq: '100001', now: () => 100_000 },
    workPhase: { farm: { state: 'working', revision: 2 } }, manualWork: { farm: true },
    lastDeepSeaHome: data, deepSeaQueue: Promise.resolve(), deepSeaAttempts: new Map(),
    status: { state: 'working', farm: { deepSea: { orders: [] } } },
    cgi: {
      async getDeepSeaIndex() {
        calls.push(['home']);
        return ok({ ...data, oil: 119, vSubmarine: [{ ...shallowBoat, status: 1, areaid: 2, stamp: 300 }, data.vSubmarine[1]] });
      },
      async callNC(name, params) { calls.push([name, params]); return ok(); },
    },
  });
  await worker.checkDeepSeaWork();
  await worker.checkDeepSeaWork();
  assert.deepEqual(calls, [['NCQTGo', { index: 9, areaid: 2 }]]);
  assert.equal(worker.status.farm.deepSea.oil, 115);
  assert.equal(worker.status.farm.deepSea.submarines[0].status, '探险中');
  assert.equal(worker.status.farm.deepSea.submarines[0].readyAt, undefined);
  await worker.refreshDeepSeaHome(1, () => false);
  assert.deepEqual(calls.slice(1), [['home']]);
  assert.equal(worker.status.farm.deepSea.oil, 119);
  assert.equal(worker.status.farm.deepSea.submarines[0].readyAt, 300);
});

test('派遣 -11 先回读新库存和艇状态，再派其他艇及处理新出现的待结算', async () => {
  const calls = [];
  const logs = [];
  let data = dispatchHome();
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS, qtAutoGo: true }, log: (_channel, message) => logs.push(message), ranchAuthRevision: 1,
    gamedata: { deepSeaOres: () => dispatchOres, stone: (id) => id === 1501 ? { name: '大理石' } : undefined },
    session: { loggedIn: true, qq: '100001', now: () => 100_000 },
    workPhase: { farm: { state: 'working', revision: 2 } }, manualWork: { farm: true },
    lastDeepSeaHome: data, deepSeaQueue: Promise.resolve(), deepSeaAttempts: new Map(),
    status: { state: 'working', farm: { deepSea: { orders: [] } } },
    cgi: {
      async getDeepSeaIndex() { calls.push(['home']); return ok(data); },
      async callNC(action, params) {
        calls.push([action, params]);
        if (action === 'NCQTShopHome') return ok();
        if (calls.length === 1) {
          data = { ...data, vt1501: 1, vt1502: 40, vt1503: 3,
            vSubmarine: [{ ...shallowBoat, areaid: 1, status: 2, stamp: 99 }, deepBoat] };
          return { ok: false, data: { ecode: '-11' } };
        }
        if (action === 'NCQTGo') {
          data = { ...data, oil: 110, vSubmarine: [data.vSubmarine[0], { ...deepBoat, areaid: 3, status: 1, stamp: 200 }] };
          return ok();
        }
        if (action === 'NCQTHarvest') {
          data = { ...data, vt1501: 4, vSubmarine: [shallowBoat, data.vSubmarine[1]] };
          return ok({ vt1501: 4, pkg: [{ id: 1501, num: '3' }] });
        }
      },
    },
  });
  await Promise.all([worker.checkDeepSeaWork(), worker.checkDeepSeaWork()]);
  assert.deepEqual(calls, [
    ['NCQTGo', { index: 9, areaid: 1 }], ['home'], ['NCQTShopHome', {}],
    ['NCQTGo', { index: 12, areaid: 3 }], ['NCQTHarvest', { index: 9 }], ['home'], ['NCQTShopHome', {}],
  ]);
  assert.ok(logs.includes('深海潜艇 #9 结算成功，获得 大理石×3'));
  assert.equal(worker.status.farm.deepSea.submarines[1].readyAt, 200);
});

test('派遣 -11 的即时首页不可用时保留预留状态和外层回读标记', async () => {
  const trace = [];
  const result = await dispatchDesktopDeepSea({
    options: () => ({ ...FARM_DEFAULTS, qtAutoGo: true }), check: () => true,
    onFleet: ({ oil }) => trace.push(['oil', oil]), onUnconfirmed: assert.fail,
    onStock() {}, onFuelShortage() {}, log() {},
    async readHome() { trace.push(['home']); },
    cgi: { async callNC(name, { index, areaid }) {
      trace.push([name, index, areaid]);
      return { ok: false, data: { ecode: areaid === 1 ? -11 : -2 } };
    } },
  }, dispatchHome(), dispatchOres.slice(0, 2));
  assert.deepEqual(trace, [['NCQTGo', 9, 1], ['oil', 120], ['home'], ['NCQTGo', 9, 2], ['oil', 75]]);
  assert.deepEqual(result, { stopped: false, needsHome: true });
});

test('返航及结算的 -10 清除本次时间，回读失败时等待新的首页', async () => {
  const calls = [];
  const data = dispatchHome({ vSubmarine: [{ ...shallowBoat, status: 1, stamp: 100 }, { ...deepBoat, status: 2, stamp: 99 }] });
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS }, log() {}, ranchAuthRevision: 1,
    session: { loggedIn: true, qq: '100001', now: () => 100_000 },
    workPhase: { farm: { state: 'working', revision: 2 } }, manualWork: { farm: true },
    lastDeepSeaHome: data, deepSeaQueue: Promise.resolve(), deepSeaAttempts: new Map(),
    status: { state: 'working', farm: { deepSea: { orders: [], submarines: [
      { index: 9, readyAt: 100, status: '探险中' }, { index: 12, readyAt: 99, status: '待结算' },
    ] } } },
    cgi: {
      async getDeepSeaIndex() { calls.push(['home']); return { ok: false, data: null }; },
      async callNC(name, params) { calls.push([name, params]); return { ok: false, data: { ecode: -10 } }; },
    },
  });
  await worker.checkDeepSeaWork();
  await worker.checkDeepSeaWork();
  assert.deepEqual(calls, [['NCQTCallBack', { index: 9 }], ['NCQTHarvest', { index: 12 }], ['home']]);
  assert.deepEqual(worker.status.farm.deepSea.submarines.map(({ readyAt, status }) => [readyAt, status]),
    [[undefined, '探险中'], [undefined, '待结算']]);
});

test('逐艇取时可处理同轮到期项，首页失败后成功与明确拒绝没有额外冷却', async () => {
  const calls = [];
  let now = 100;
  const initial = dispatchHome({ vt1502: 12, vSubmarine: [
    { ...shallowBoat, status: 1, stamp: 100 }, { ...deepBoat, status: 2, stamp: 102 },
  ] });
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS, qtAutoGo: false }, log() {}, ranchAuthRevision: 1,
    gamedata: { deepSeaOres: () => dispatchOres, stone: () => undefined },
    session: { loggedIn: true, qq: '100001', now: () => now * 1000 },
    workPhase: { farm: { state: 'working', revision: 2 } }, manualWork: { farm: true },
    lastDeepSeaHome: initial, deepSeaQueue: Promise.resolve(), deepSeaAttempts: new Map(),
    status: { state: 'working', farm: { deepSea: { orders: [] } } },
    cgi: {
      async getDeepSeaIndex() { calls.push(['home']); return { ok: false, data: null }; },
      async callNC(name, params) {
        calls.push([name, params]);
        if (calls.length === 1) {
          now = 102;
          return { ok: false, data: { ecode: '0', vt1501: 5 } };
        }
        return { ok: false, data: { ecode: -2 } };
      },
    },
  });
  const round = [['NCQTCallBack', { index: 9 }], ['NCQTHarvest', { index: 12 }], ['home']];
  await worker.checkDeepSeaWork();
  assert.deepEqual(calls, round);
  assert.deepEqual(worker.lastDeepSeaHome.vSubmarine, initial.vSubmarine);
  assert.equal(worker.lastDeepSeaHome.vt1501, 5);
  assert.equal(worker.lastDeepSeaHome.vt1502, 0);
  now = 103;
  await worker.checkDeepSeaWork();
  assert.deepEqual(calls, [...round, ...round]);
});

test('原版返航与结算重试同一艇号，最后一份可解析回包返回调用方', async () => {
  await Promise.all([['NCQTCallBack', 'end'], ['NCQTHarvest', 'draw']].map(async ([action, command]) => {
    const forms = [];
    const replies = [() => new Response('not json'), () => Response.json({ errorType: 'timeOut' }),
      () => Response.json({ ecode: -10000 }), () => Response.json({ ecode: -10 })];
    const client = new CgiClient({ now: () => 100_000, gtk: () => '', async fetch(url, init) {
      const query = new URL(url).searchParams;
      const params = new URLSearchParams(init.body);
      forms.push([query.get('act'), query.get('cmd'), params.get('index')]);
      return replies[forms.length - 1]();
    } });
    client.setPacing(false);
    const result = await client.callNC(action, { index: 9 });
    assert.deepEqual(forms, Array.from({ length: 4 }, () => ['2110009', command, '9']));
    assert.equal(result.attempts, 4);
    assert.equal(result.data.ecode, -10);
  }));
});

test('最后仍不可读的返航回包只延后该艇，另一艘在同批结算', async () => {
  const calls = [];
  let now = 100;
  const data = dispatchHome({ vSubmarine: [
    { ...shallowBoat, status: 1, stamp: 99 }, { ...deepBoat, status: 2, stamp: 99 },
  ] });
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS, qtAutoGo: false }, log() {}, ranchAuthRevision: 1,
    gamedata: { deepSeaOres: () => dispatchOres, stone: () => undefined },
    session: { loggedIn: true, qq: '100001', now: () => now * 1000 },
    workPhase: { farm: { state: 'working', revision: 2 } }, manualWork: { farm: true },
    lastDeepSeaHome: data, deepSeaQueue: Promise.resolve(), deepSeaAttempts: new Map(),
    status: { state: 'working', farm: { deepSea: { orders: [] } } },
    cgi: {
      async getDeepSeaIndex() { calls.push(['home']); return { ok: false, data: null }; },
      async callNC(name, params) {
        calls.push([name, params]);
        return { ok: false, data: now === 100 && name === 'NCQTCallBack' ? null : { ecode: -10 } };
      },
    },
  });
  await worker.checkDeepSeaWork();
  assert.deepEqual(calls.splice(0), [['NCQTCallBack', { index: 9 }], ['NCQTHarvest', { index: 12 }], ['home']]);
  now = 101;
  await worker.checkDeepSeaWork();
  assert.deepEqual(calls.splice(0), []);
  now = 105;
  await worker.checkDeepSeaWork();
  assert.deepEqual(calls, [['NCQTCallBack', { index: 9 }], ['home']]);
  assert.deepEqual(worker.lastDeepSeaHome.vSubmarine.map(({ stamp }) => stamp), [0, 0]);
});
