import assert from 'node:assert/strict';
import { mkdtempSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { deflateSync } from 'node:zlib';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { openDb } from '../src/db.ts';
import { restoreDesktopRanchOptions } from '../src/desktopOptionDefaults.ts';
import { decodeDesktopPlantingSettings } from '../src/desktopPlantingImport.ts';
import { MC_ACTIONS } from '../src/qq/actionRegistry.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { RanchEngine } from '../src/workers/ranchEngine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { planRanchAtlasStock } from '../src/workers/modules/ranchAtlasStock.ts';
import { buyRanchShopAnimal } from '../src/workers/modules/ranchShop.ts';
import { ranchGoldHouseCapacity, ranchOrdinaryVacancies } from '../src/workers/modules/ranchStock.ts';
import { canStealPastureProducts, ranchCanTargetAt, ranchFriendDormancy, ranchFriendDue, ranchObservedProducts, ranchOwnAnimals, ranchOwnAnimalStageDue } from '../src/workers/modules/ranchProducts.ts';
import { RanchAtlas } from '../src/workers/modules/ranchAtlas.ts';

const actor = '80000000000000001';
const start = 1_800_000_000;
test('自家巡检遇到时钟回拨仍处理已待产栏，其他栏位要求正日期并已到期', () => {
  const ready = { buyTime: start - 300, status: 3 };
  assert.equal(ranchOwnAnimalStageDue([ready], start, start - 1, true), true);
  assert.equal(ranchOwnAnimalStageDue([ready], start, start - 1, false), false);
  const producing = { ...ready, status: 4, growTimeNext: 0 };
  assert.equal(ranchOwnAnimalStageDue([producing], start, start - 1, true), false);
  assert.equal(ranchOwnAnimalStageDue([producing], start, start, false), true);
  const zeroDay = -25569 * 86400 - 28800;
  assert.equal(ranchOwnAnimalStageDue([producing], zeroDay, zeroDay + 1, true), false);
});
test('普通窝棚按八级封顶计算空位，九级以上科研场地不额外开放普通栏', () => {
  const animals = [{ cId: 31 }, { cId: 32 }, { cId: 35 }, { cId: 99999 }];
  const metadata = id => id === 99999 ? undefined : { house: id === 32 ? 'pe' : 'wo', goldDiamond: id === 35 };
  for (const [level, wo, pe] of [[0, 0, 0], [2, 2, 3], [3, 4, 4], [7, 8, 8], [8, 9, 9], [9, 9, 9], [12, 9, 9]]) {
    assert.deepEqual(ranchOrdinaryVacancies({ items: { 2: { lv: level }, 3: { lv: level } } }, animals, metadata), { wo, pe });
  }
  const den = [1, 2, 3, 5, 6, 7, 8, 9, 10, 10];
  const partial = { serverTime: { time: start }, items: { 3: { lv: 1 }, woMax: 6 }, woNum: 8, peNum: 9 };
  assert.deepEqual(ranchOrdinaryVacancies(partial, [], metadata), { wo: 1, pe: 3 });
  assert.deepEqual(ranchOrdinaryVacancies({ ...partial, items: {} }, [], metadata), { wo: 1, pe: 0 });
  assert.deepEqual(ranchOrdinaryVacancies({ woNum: 8, peNum: 9 }, [], metadata), { wo: 8, pe: 9 });
  const shed = [0, 3, 4, 5, 6, 7, 8, 9, 10, 10];
  for (let level = 0; level < den.length; level++) {
    for (const occupied of [0, 2, 5, 10, 11]) {
      const herd = Array.from({ length: occupied }, () => [{ cId: 31 }, { cId: 32 }]).flat();
      assert.deepEqual(ranchOrdinaryVacancies({ items: { 2: { lv: level }, 3: { lv: level } } }, herd, metadata),
        { wo: Math.max(0, den[level] - occupied), pe: Math.max(0, shed[level] - occupied) });
    }
  }
});
const path = (action) => new URL(MC_ACTIONS[action].url).pathname;
const animal = (cId, serial, status, extra = {}) => ({ cId, serial, status, buyTime: start - 8000, ...extra });

function fixture(overrides = {}, cubLocked, catalogAnimals = []) {
  let now = start;
  const calls = [];
  const log = [];
  const actions = [];
  const strikes = [];
  const state = { product: [4, [], [[31, 2]]], mature: [7, [13, 15, '15', 999]], after: { animal: [] }, reads: [], buy: {}, raise: { code: 1 }, post: { code: 1 }, catalog: [],
    bag: [{ type: 9, tId: 31, amount: 10 }, { type: 9, tId: 32, amount: 10 }], bagReads: [], addGrass: [], buyGrass: [], series: new Map(), atlas: new Map() };
  const session = {
    uId: actor, qq: '970005', loggedIn: true, now: () => now * 1000, ranchNow: () => now * 1000,
    gtk: () => '', authMode: () => 'oauth', syncServerUnixSec() {},
    async fetch(url, init) {
      const endpoint = new URL(url).pathname;
      const fields = Object.fromEntries(new URLSearchParams(init.body));
      calls.push([endpoint, fields]);
      let data = {};
      if (endpoint === path('HarvestA')) data = fields.harvesttype === '2' ? state.mature : state.product;
      if (endpoint === path('GetMyPasture')) {
        const next = state.reads.shift();
        if (next?.harvest) state.mature = next.harvest;
        const home = next?.home ?? state.after;
        data = home?.serverTime ? { task: { taskId: 10 }, ...home } : home;
      }
      if (endpoint === path('MCGetBag')) data = state.bagReads.shift() ?? state.bag;
      if (endpoint === path('MCUseTool')) data = state.canReceipts?.shift() ?? { ecode: 0 };
      if (endpoint === path('AddFood')) data = state.addGrass.shift() ?? {};
      if (endpoint === path('BuyFood')) data = state.buyGrass.shift() ?? {};
      if (endpoint === path('GetAnimals')) data = state.catalog;
      if (endpoint === path('MCReSearch')) data = state.research?.shift() ?? { ecode: 0 };
      if (endpoint === path('Post')) data = state.post;
      if (endpoint === path('RaiseCub')) data = typeof state.raise === 'function' ? state.raise(fields) : state.raise;
      if (endpoint === path('BuyAnimal')) data = typeof state.buy === 'function' ? state.buy(fields) : state.buy;
      return data instanceof Response ? data : new Response(JSON.stringify(data));
    },
  };
  const cgi = new CgiClient(session);
  cgi.setPacing(false);
  const engine = new RanchEngine();
  const ctx = {
    cgi, uId: actor, qq: '970005', nowSec: () => now, whiteList: new Set(), friends: [], rawHighAnimals: null, rawBirds: [], rawSprites: [], cubLocked,
    global: { ...GLOBAL_DEFAULTS, safeMode: true },
    ranch: { ...RANCH_DEFAULTS, closeLoginSign: true, noMcFullBag: true, autoXunBao: false, autoBuyFood: false, myHelp: false,
      myPost: false, woAutoStock: false, peAutoStock: false, helpScan: false, ...overrides },
    gamedata: {
      animals: catalogAnimals, animalSeriesName: () => undefined,
      animalBookSeries: () => state.series,
      ranchVipGrassCapacity: (level) => level === 3 ? 2500 : undefined,
      animal: (id) => catalogAnimals.find((item) => item.id === id) ?? { id, name: `动物 ${id}`, house: id === 32 ? 'pe' : 'wo' },
    },
    ranchAtlasProgress: ({ id }) => state.atlas.get(id),
    log: (_, message) => log.push(message), noteAction: label => actions.push(label), onAuthExpired() {}, onStrike: (message) => strikes.push(message),
    refreshRanchAtlas: async () => { await cgi.callMC('MCMyHistory'); return true; },
    refreshOwnPastureAfterHarvest: async () => {
      const reply = await cgi.getPastureEnter();
      if (!reply.ok) return null;
      engine.rememberOwnPastureProducts(reply.data, now);
      return reply.data;
    },
  };
  return { calls, log, actions, strikes, state, engine, cgi, session, ctx, setTime: (seconds) => { now = start + seconds; }, tick: async (seconds, rawEnter) => {
    now = start + seconds;
    return engine.runCycle({ ...ctx, rawEnter });
  } };
}

const grassStack = (amount) => ({ type: 4, tId: 40, amount });
const pastureGrassActions = (calls) => calls.map(([endpoint, fields]) => [endpoint, fields.foodnum]);

test('同一会话的背包缺少牧草行时保留库存，明确零库存和重授权会清除它', async () => {
  const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({
    AutoBuyFood: true, AutoBuyFoodLow: '+$1F4', AutoBuyFeed: false,
  })));
  const { engine, state, calls, cgi, session, ctx, tick } = fixture(ranchOptions);
  const worker = new AccountWorker(1, session, cgi, ctx.gamedata, { push() {} }, FARM_DEFAULTS, ctx.ranch,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  worker.ranchEngine = engine;
  const observe = amount => {
    const reply = { ok: true, raw: '', data: [grassStack(amount)] };
    return worker.observeRanchNativeReply('MCGetBag', reply).then(() => reply);
  };
  const older = await observe(40);
  await observe(24);
  assert.equal(engine.rememberBagGrass(older, older.data), 24);
  state.bag = [{ type: 9, tId: 40, amount: 999 }];
  state.after = { animal: [], animalFood: 524 };
  state.addGrass.push({ added: 24, total: 524 });
  const home = () => ({ animal: [], animalFood: 500 });
  const readBag = cgi.getPasturePackage.bind(cgi);
  cgi.getPasturePackage = async () => older;
  state.addGrass.unshift({ added: 24, total: 524 });
  await tick(0, home());
  assert.deepEqual(pastureGrassActions(calls.splice(0)), [[path('AddFood'), '24'], [path('GetMyPasture'), undefined]]);
  cgi.getPasturePackage = readBag;
  await tick(0, home());
  assert.deepEqual(pastureGrassActions(calls.splice(0)), [[path('MCGetBag'), undefined], [path('AddFood'), '24'], [path('GetMyPasture'), undefined]]);
  await observe(0);
  await tick(1, home());
  assert.deepEqual(pastureGrassActions(calls.splice(0)), [[path('MCGetBag'), undefined]]);
  await observe(35);
  engine.resetPastureSession();
  await tick(2, home());
  assert.deepEqual(pastureGrassActions(calls), [[path('MCGetBag'), undefined]]);
});

test('补草巡检读取旧阈值的全宽值，与设置窗的显示范围独立', async () => {
  for (const [threshold, expected] of [['9007199254741027', true], ['-4294966796', false], ['5', false]]) {
    const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({ AutoBuyFood: true, AutoBuyFoodLow: threshold })));
    const { calls, state, tick } = fixture({ ...ranchOptions, autoBuy: false });
    state.bag = [];
    await tick(0, { animal: [], animalFood: 100 });
    assert.equal(calls.some(([endpoint]) => endpoint === path('MCGetBag')), expected, threshold);
  }
});

test('自家有效首页缺 animalFood 时按零补草，忽略 grass 字段', async () => {
  const { engine, calls, state, tick } = fixture({ autoBuyFood: true, autoBuyFoodLow: 5, autoBuy: false });
  const home = { serverTime: { time: start }, animal: [], grass: 999 };
  assert.equal(engine.ownGrassBlocked(home), true);
  state.bag = [grassStack(8)];
  state.addGrass.push({ added: 8, total: 8 });
  state.after = { ...home, animalFood: 8 };
  await tick(0, home);
  assert.deepEqual(pastureGrassActions(calls), [[path('MCGetBag'), undefined], [path('AddFood'), '8'], [path('GetMyPasture'), undefined]]);
  assert.equal(engine.ownGrassBlocked(state.after), false);
});

test('导入关闭自动补草后，即使购草开启也不在空草槽触发购买', async () => {
  const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({ AutoBuyFood: 0, AutoBuyFeed: '0' })));
  const { calls, tick } = fixture({ autoBuyFood: true, autoBuy: false, ...ranchOptions });
  await tick(0, { animal: [], animalFood: 0 });
  assert.deepEqual(calls, []);
});

test('自家补草在阈值等号先读背包，只添原版牧草库存，并用 added 和 total 更新结果', async () => {
  const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({ AutoBuyFood: '0', AutoBuyFeed: 0, AutoBuyFoodLow: 500 })));
  const { calls, log, state, tick } = fixture({ autoBuyFood: false, autoBuy: true, ...ranchOptions });
  const home = { animal: [], animalFood: 500 };
  state.bag = [{ type: 9, tId: 40, amount: 500 }, grassStack(124), grassStack(24)];
  state.addGrass.push({ added: 24, total: 524 });
  state.after = { animal: [], animalFood: 524 };
  await tick(0, { ...home, animalFood: 501 });
  assert.deepEqual(calls, []);
  await tick(0, home);
  assert.deepEqual(pastureGrassActions(calls), [[path('MCGetBag'), undefined], [path('AddFood'), '24'], [path('GetMyPasture'), undefined]]);
  assert.deepEqual(calls[1][1], { farmTime: String(start), appid: '358', uIdx: actor, foodnum: '24', type: '0' });
  assert.equal(home.animalFood, 524);
  assert.ok(log.includes('添加牧草+24'));
});

test('补草按首页草量和末条匹配库存的低位计算，缺口溢出时结束', async () => {
  const { cgi, calls, state, tick, engine } = fixture({ autoBuyFood: true, autoBuyFoodLow: 500, autoBuy: false });
  state.reads.push({ home: new Response('{"animal":[],"animalFood":9007199254741491}') });
  const { data: home } = await cgi.getPastureEnter();
  state.bag = new Response('[{"type":4,"tId":40,"amount":124},{"type":"$4","tId":"$28","amount":9007199254741017},' +
    '{"type":4294967300,"tId":40,"amount":7},{"type":4,"tId":4294967336,"amount":9}]');
  state.addGrass.push({ added: 25, total: 524 });
  state.after = { animal: [], animalFood: 524 };
  calls.length = 0;
  await tick(0, home);
  assert.deepEqual(pastureGrassActions(calls), [[path('MCGetBag'), undefined], [path('AddFood'), '25'], [path('GetMyPasture'), undefined]]);
  assert.equal(engine.ownGrassBlocked({ animalFood: '4294967300' }), true);
  assert.equal(engine.ownGrassBlocked({ animalFood: '4294967301' }), false);
  calls.length = 0;
  state.bag = [grassStack(25)];
  await tick(1, { animal: [], animalFood: '2147483648' });
  assert.deepEqual(pastureGrassActions(calls), [[path('MCGetBag'), undefined]]);
});

test('有效 VIP 按容量补草，参数拒绝后买一千棵，重新读包并添加到容量', async () => {
  const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({ AutoBuyFood: 1, AutoBuyFeed: 'false', AutoBuyFoodLow: 500 })));
  const { calls, state, tick } = fixture({ autoBuyFood: false, autoBuy: false, ...ranchOptions });
  const home = { animal: [], animalFood: 400, vip: '9007199254740995', last_t: '$' + (start + 1).toString(16), user: { money: 200000 } };
  state.bagReads.push([grassStack(1500)], [grassStack(2500)]);
  state.addGrass.push({ added: 0, total: 400 }, { added: 2100, total: 2500 });
  state.buyGrass.push({ code: 0, direction: '请求参数错误' }, { code: 1, direction: '购买成功' });
  state.after = { ...home, animalFood: 2500 };
  await tick(0, home);
  assert.deepEqual(pastureGrassActions(calls), [
    [path('MCGetBag'), undefined], [path('AddFood'), '2100'], [path('BuyFood'), '2100'], [path('BuyFood'), '1000'],
    [path('MCGetBag'), undefined], [path('AddFood'), '2100'], [path('GetMyPasture'), undefined],
  ]);
  for (const [, form] of calls.filter(([endpoint]) => endpoint === path('BuyFood'))) assert.equal(form.tId, '1');
});

test('购草每笔独立确认，只记录清理标签后的 direction 并保留原空格', async () => {
  for (const [direction, expected] of [
    ['  <b>购买成功</b>  ', '  购买成功  '], ['<x>甲<x>乙<>丙<tag>', '甲乙丙<tag>'],
    ['甲\0乙<tag>', '甲\0乙<tag>'], ['<b>', ''], [undefined, ''],
  ]) {
    const { calls, state, tick, log } = fixture({ autoBuyFood: true, autoBuyFoodLow: 500, autoBuy: true });
    state.bagReads.push([grassStack(1)], [grassStack(2)]);
    state.addGrass.push({ total: 400, added: 0 }, { total: 2500, added: 2100 });
    state.buyGrass.push({ code: '+$1', ecode: -18, direction: '<b>请求参数错误</b>' },
      { code: true, direction, msg: '通用提示' });
    state.after = { animal: [], animalFood: 2500 };
    await tick(0, { animal: [], animalFood: 400, vip: 3, last_t: start + 1 });
    assert.deepEqual(calls.filter(([url]) => url === path('BuyFood')).map(([, fields]) => fields.foodnum), ['2100', '1000']);
    const first = log.indexOf('请求参数错误');
    assert.ok(first >= 0);
    assert.deepEqual(log.slice(first, log.indexOf('添加牧草+2100')), expected ? ['请求参数错误', expected] : ['请求参数错误']);
  }
});

test('购草回包同时提示金币不够和参数错误时优先恢复资金，只提交一次购买', async () => {
  const { calls, state, tick, strikes } = fixture({ autoBuyFood: true, autoBuyFoodLow: 500, autoBuy: true });
  state.bag = [grassStack(20)];
  state.addGrass.push({ added: 0, total: 400 });
  state.buyGrass.push({ code: 0, direction: '请求参数错误，金币不够' });
  await tick(0, { animal: [], animalFood: 400, vip: 3, last_t: start + 1, user: { money: 200000 } });
  assert.deepEqual(pastureGrassActions(calls), [[path('MCGetBag'), undefined], [path('AddFood'), '2100'], [path('BuyFood'), '2100']]);
  assert.deepEqual(strikes, ['购买牧草失败，金币不足']);
});

test('有效 VIP 查不到草槽容量时只读包，不按普通容量添加或购买', async () => {
  const { calls, state, tick } = fixture({ autoBuyFood: true, autoBuyFoodLow: 500, autoBuy: true });
  state.bag = [grassStack(20)];
  await tick(0, { animal: [], animalFood: 300, vip: 9, last_t: start + 1 });
  assert.deepEqual(pastureGrassActions(calls), [[path('MCGetBag'), undefined]]);
});

test('补草分别按整数确认添加量、按原文记录日志，HTTP 失败到上限不更新草槽', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  for (const [added, status, expected] of [
    ['"0024"', 200, '0024'], ['9007199254740995', 200, '9007199254740995'], ['"0024"', 503, undefined],
  ]) {
    const { calls, state, tick, log } = fixture({ autoBuyFood: true, autoBuyFoodLow: 500, autoBuy: true });
    const home = { animal: [], animalFood: 500 };
    state.bag = [grassStack(24)];
    for (let i = 0; i < (status === 503 ? 4 : 1); i++) {
      state.addGrass.push(new Response(`{"total":9007199254741517,"added":${added},"ecode":-18}`, { status }));
    }
    state.after = { animal: [], animalFood: 525 };
    await tick(0, home);
    const expectedActions = expected ? ['MCGetBag', 'AddFood', 'GetMyPasture'] : ['MCGetBag', ...Array(4).fill('AddFood')];
    assert.deepEqual(calls.map(([url]) => url), expectedActions.map(path));
    assert.equal(home.animalFood, expected ? 525 : 500);
    assert.deepEqual(log.filter(line => line.startsWith('添加牧草+')), expected ? ['添加牧草+' + expected] : []);
  }
});

test('补草回包均不可解码时结束该作业，金币不足时交给牧场资金恢复', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const { calls, strikes, state, tick } = fixture({ autoBuyFood: true, autoBuyFoodLow: 500, autoBuy: true });
  const home = { animal: [], animalFood: 300, vip: 3, last_t: start, user: { money: '$3e8' } };
  state.bag = [grassStack(20)];
  state.after = { ...home };
  for (let i = 0; i < 4; i++) state.addGrass.push(new Response('{"total":'));
  await tick(0, home);
  assert.deepEqual(pastureGrassActions(calls.splice(0)), [[path('MCGetBag'), undefined], ...Array(4).fill([path('AddFood'), '700'])]);
  assert.deepEqual(strikes, []);
  state.addGrass.push({ added: 0, total: 300, errorContent: '背包牧草不足' });
  await tick(0, home);
  assert.deepEqual(pastureGrassActions(calls), [[path('MCGetBag'), undefined], [path('AddFood'), '700']]);
  assert.deepEqual(strikes, ['当前金钱不足以购买牧草']);
});

test('补草及购草最多提交四次，第四份超时正文仍按两种动作各自的字段处理', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const { calls, state, tick, log, actions, ctx } = fixture({ autoBuyFood: true, autoBuyFoodLow: 500, autoBuy: true });
  const totals = [];
  ctx.onOwnGrassTotal = (_pasture, total) => totals.push(total);
  const home = { animal: [], animalFood: 400, vip: 3, last_t: start + 1 };
  state.bagReads.push([grassStack(20)], [grassStack(25)]);
  state.addGrass.push(new Response('{"ecode":-10004,"added":9}', { status: 206 }), new Response('{"added":'),
    { errorType: 'timeOut' }, { ecode: '-$2710' }, { total: 2500, added: '2500' });
  state.buyGrass.push({ errorType: 'timeOut' }, new Response('{"code":'), { ecode: -10000 },
    { errorType: 'timeOut', code: 1, direction: '<b>购草到账</b>' });
  state.after = { ...home, animalFood: 2500 };
  await tick(0, home);
  assert.deepEqual(pastureGrassActions(calls), [
    [path('MCGetBag'), undefined], ...Array(4).fill([path('AddFood'), '2100']),
    ...Array(4).fill([path('BuyFood'), '2100']), [path('MCGetBag'), undefined],
    [path('AddFood'), '2500'], [path('GetMyPasture'), undefined],
  ]);
  assert.deepEqual(totals, [0, 2500]);
  assert.deepEqual(log.filter(line => /添加牧草|购草到账/.test(line)), ['添加牧草失败：', '购草到账', '添加牧草+2500']);
  assert.deepEqual(actions.filter(action => action === '购买牧草'), ['购买牧草']);
});

test('购草未确认且新背包仍缺草时照常执行第二轮补草，第二次购后结束', async () => {
  const { calls, state, tick, actions } = fixture({ autoBuyFood: true, autoBuyFoodLow: 500, autoBuy: true });
  state.bagReads.push([grassStack(20)], [grassStack(10)]);
  state.addGrass.push({ total: 200, added: 0 }, { total: 200, added: 0 });
  state.buyGrass.push({ code: 0, direction: '购买被拒' }, { code: 1 });
  state.after = { animal: [], animalFood: 1000 };
  await tick(0, { animal: [], animalFood: 300 });
  assert.deepEqual(pastureGrassActions(calls), [
    [path('MCGetBag'), undefined], [path('AddFood'), '700'], [path('BuyFood'), '700'],
    [path('MCGetBag'), undefined], [path('AddFood'), '800'], [path('BuyFood'), '800'],
    [path('GetMyPasture'), undefined],
  ]);
  assert.deepEqual(actions.filter(action => action === '购买牧草'), ['购买牧草']);
});

test('背包传输重试耗尽时自家补草仍使用上次有效的牧草库存', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const { calls, state, tick, engine } = fixture({ autoBuyFood: true, autoBuyFoodLow: 500, autoBuy: false });
  const old = { ok: true, data: [grassStack(24)], raw: '', message: 'ok' };
  engine.rememberBagGrass(old, old.data);
  for (let attempt = 0; attempt < 4; attempt++) state.bagReads.push(new Response('', { status: 503 }));
  state.addGrass.push({ total: 524, added: 24 });
  state.after = { animal: [], animalFood: 524 };
  await tick(0, { animal: [], animalFood: 500 });
  assert.deepEqual(pastureGrassActions(calls), [
    ...Array(4).fill([path('MCGetBag'), undefined]), [path('AddFood'), '24'], [path('GetMyPasture'), undefined],
  ]);
});

test('补草失败到达时按更新过的背包库存决定是否购草', async () => {
  const { calls, state, tick, cgi, engine } = fixture({ autoBuyFood: true, autoBuyFoodLow: 500, autoBuy: true });
  state.bagReads.push([grassStack(20)], [grassStack(900)]);
  state.addGrass.push({ total: 300, added: 0 }, { total: 1000, added: 700 });
  state.after = { animal: [], animalFood: 1000 };
  const feed = cgi.mcFeedFood.bind(cgi);
  cgi.mcFeedFood = async (...args) => {
    const reply = await feed(...args);
    if (reply.data.added === 0) {
      const latest = { ok: true, data: [grassStack(900)], raw: '', message: 'ok' };
      engine.rememberBagGrass(latest, latest.data);
    }
    return reply;
  };
  await tick(0, { animal: [], animalFood: 300 });
  assert.deepEqual(pastureGrassActions(calls), [
    [path('MCGetBag'), undefined], [path('AddFood'), '700'],
    [path('MCGetBag'), undefined], [path('AddFood'), '700'], [path('GetMyPasture'), undefined],
  ]);
});

test('关闭买草时明确添加失败锁住旧快照，新首页恢复时钟', async () => {
  const { calls, engine, state, tick } = fixture({ autoBuyFood: true, autoBuyFoodLow: 500, autoBuy: false });
  const home = { animal: [], animalFood: 25 };
  state.bag = [grassStack(15)];
  state.addGrass.push({ code: 0, added: 0, total: 25 });
  state.after = { ...home };
  await tick(0, home);
  assert.deepEqual(pastureGrassActions(calls), [[path('MCGetBag'), undefined], [path('AddFood'), '15'], [path('GetMyPasture'), undefined]]);
  assert.equal(engine.ownGrassBlocked(home), true);
  assert.equal(engine.ownGrassBlocked(state.after), false);
});

function workingPastureClock(t, options = {}) {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-own-pasture-clock-')));
  t.after(() => db.close());
  t.mock.timers.enable({ apis: ['setTimeout'] });
  const env = fixture({ noHarvest: false, ...options });
  const worker = new AccountWorker(1, env.session, env.cgi, env.ctx.gamedata, { push() {} }, FARM_DEFAULTS,
    env.ctx.ranch, { ...GLOBAL_DEFAULTS, enablePacing: false });
  worker.status.state = 'working';
  worker.manualWork.ranch = true;
  worker.workPhase.ranch = { state: 'working', revision: 1 };
  return { ...env, worker, flush: () => new Promise(setImmediate) };
}

test('一级棚三栏已满时不用刷新，四只占栏时仅在启用棚补栏后重查', t => {
  const { worker, ctx } = workingPastureClock(t, { peAutoStock: true });
  const home = { serverTime: { time: start }, animalFood: 10, items: { 3: { lv: 1 } },
    animal: [1, 2, 3].map(serial => animal(32, serial, 1)) };
  worker.lastRawEnter = home;
  assert.equal(worker.ranchOwnClockDue(), false);
  home.animal.push(animal(32, 4, 1));
  assert.equal(worker.ranchOwnClockDue(), true);
  assert.equal(ranchOrdinaryVacancies(home, home.animal, ctx.gamedata.animal).pe, 0);
  worker.ranch.peAutoStock = false;
  assert.equal(worker.ranchOwnClockDue(), false);
});

test('自家计时器科研连续缺钱时共用首次出售标记，暂停后仍完成本批到期槽回读', async (t) => {
  const { worker, ctx, state, calls, flush } = workingPastureClock(t, { woResearch: true, woResearchTarget: '1100' });
  ctx.gamedata.animals.push({ id: 1100, name: '雪怪', researchable: true, researchHouseLevel: 9, house: 'wo' });
  const home = { serverTime: { time: start }, animalFood: 10, animal: [], items: { 2: { lv: 11 } },
    researchext: { den: [{ animalid: 0 }, { animalid: 0 }, { animalid: 1100, endtime: start - 1 }] } };
  worker.lastRawEnter = home;
  state.reads.push({ home });
  state.after = { ...home, researchext: { den: [{ animalid: 0 }, { animalid: 0 }, { animalid: 0 }] } };
  state.research = [{ ecode: -11007 }, { ecode: -11007 }, { ecode: 0 }];
  let sales = 0;
  worker.runDesktopRanchAutoSale = async () => { sales++; };
  worker.runDesktopFarmAutoSale = async () => {};
  const task = worker.checkRanchOwnClock();
  await flush();
  assert.equal(sales, 1);
  assert.equal(worker.ranchResourceBlock?.reason, '科研金币不足');
  assert.deepEqual(calls.filter(([endpoint]) => endpoint === path('MCReSearch')).map(([, form]) => [form.action, form.index]),
    [['0', '0'], ['0', '1'], ['1', '2']]);
  t.mock.timers.tick(1000);
  await task;
  assert.equal(calls.filter(([endpoint]) => endpoint === path('GetMyPasture')).length, 2);
  assert.equal(worker.canWork('ranch'), false);
});

test('自家牧场状态显示只从 animalFood 读取草量', async (t) => {
  const { worker, state } = workingPastureClock(t);
  for (const [fields, expected] of [[{ animalFood: 7, grass: 999 }, 7], [{ grass: 999 }, 0]]) {
    state.after = { serverTime: { time: start }, animal: [], ...fields };
    assert.equal(await worker.refreshRanchData(true, true), true);
    assert.equal(worker.snapshot().ranch.grass, expected);
  }
});

test('自家到期计时器读新首页，按一秒回读处理部分产物余量，合并并发检查', async (t) => {
  const { worker, state, calls, setTime, flush } = workingPastureClock(t);
  const pasture = (seconds, count) => ({ serverTime: { time: start + seconds }, animalFood: 5,
    animal: [animal(31, 12, 4, { totalCome: count, growTimeNext: count ? 0 : 300 })], stealflag: { 31: count ? 3 : 0 } });
  worker.lastRawEnter = { ...pasture(0, 0), animal: [animal(31, 12, 4, { totalCome: 0, growTimeNext: 5 })] };
  state.reads.push({ home: pasture(5, 3) }, { home: pasture(6, 1) });
  state.after = pasture(7, 0);

  setTime(4);
  await worker.checkRanchOwnClock();
  assert.deepEqual(calls, []);
  setTime(5);
  const work = worker.checkRanchOwnClock();
  await worker.checkRanchOwnClock();
  await flush();
  const actions = () => calls.map(([endpoint, fields]) => fields.harvesttype ?? endpoint);
  assert.deepEqual(actions(), [path('GetMyPasture'), '1', path('MCGetBag')]);
  t.mock.timers.tick(999);
  await flush();
  assert.equal(calls.length, 3);
  setTime(6);
  state.product = [2, [], [[31, 1]]];
  t.mock.timers.tick(1);
  await flush();
  assert.deepEqual(actions(), [path('GetMyPasture'), '1', path('MCGetBag'), path('GetMyPasture'), '1', path('MCGetBag')]);
  setTime(7);
  t.mock.timers.tick(1000);
  await work;
  assert.equal(calls.at(-1)[0], path('GetMyPasture'));
  assert.equal(worker.snapshot().ranch.animals[0].produceCount, 0);
});

test('自家赶产业务拒绝仍预测已派发栏位，15 秒到期才重读', async (t) => {
  const { worker, state, calls, setTime, flush } = workingPastureClock(t, { myPost: true });
  const pasture = (seconds, rows) => ({ serverTime: { time: start + seconds }, animalFood: 5, animal: rows });
  worker.lastRawEnter = pasture(0, [animal(31, 12, 3)]);
  state.reads.push({ home: pasture(0, [animal(31, 12, 3)]) });
  state.after = pasture(15, [animal(31, 12, 4, { growTimeNext: 30 })]);
  state.post = { code: 0, addExp: 50 };
  const work = worker.checkRanchOwnClock();
  await flush();
  assert.deepEqual(calls.map(([endpoint]) => endpoint), [path('GetMyPasture'), path('Post')]);
  t.mock.timers.tick(150);
  await work;
  assert.equal(worker.lastRawEnter.animal[0].status, 4);
  setTime(14);
  await worker.checkRanchOwnClock();
  assert.equal(calls.length, 2);
  setTime(15);
  await worker.checkRanchOwnClock();
  assert.deepEqual(calls.map(([endpoint]) => endpoint), [path('GetMyPasture'), path('Post'), path('GetMyPasture')]);
});

test('自家首页省略建筑时保留本账号的窝棚等级，空建筑对象重新读取两级', t => {
  const { worker } = workingPastureClock(t);
  const enter = fields => {
    worker.rememberOwnPasture({ serverTime: { time: start }, animal: [], ...fields });
    return ranchOrdinaryVacancies(worker.lastRawEnter, [], () => undefined);
  };
  assert.deepEqual(enter({ items: { 2: { lv: 4 }, 3: { lv: 7 } } }), { wo: 6, pe: 9 });
  assert.deepEqual(enter({}), { wo: 6, pe: 9 });
  assert.deepEqual(enter({ items: { 3: { lv: 3 } } }), { wo: 1, pe: 5 });
  assert.deepEqual(enter({}), { wo: 1, pe: 5 });
  assert.deepEqual(enter({ items: {} }), { wo: 1, pe: 0 });
  assert.deepEqual(enter({ items: null }), { wo: 3, pe: 5 });
  assert.deepEqual(enter({}), { wo: 3, pe: 5 });
  worker.clearRanchSession();
  enter({});
  assert.equal(worker.lastRawEnter.items, undefined);
});

test('独立罐头巡检用牧场时钟进入减时窗口，开工且同栏只派发一次', async (t) => {
  const { worker, calls, setTime, state } = workingPastureClock(t, { useTool: true, myPost: false });
  setTime(0.75);
  worker.rememberOwnPasture({ serverTime: { time: '+$' + start.toString(16) },
    animal: [animal(31, 12, 2, { statusNext: 3, growTimeNext: 60 })] });
  const ok = data => ({ ok: true, data, raw: JSON.stringify(data), message: '' });
  await worker.observeRanchNativeReply('MCTool', ok([{ type: 7, id: 8, name: '罐头', effect: 5 }]));
  state.bag = [{ type: 7, tId: 8, amount: 1 }];
  await worker.observeRanchNativeReply('MCGetBag', ok(state.bag));
  setTime(54);
  await worker.checkRanchOwnClock();
  assert.deepEqual(calls, []);
  setTime(54.5);
  await worker.checkRanchOwnClock();
  assert.deepEqual(calls, []);
  setTime(55);
  worker.manualWork.ranch = false;
  await worker.checkRanchOwnClock();
  assert.deepEqual(calls, []);
  worker.manualWork.ranch = true;
  assert.equal(worker.ranchOwnClockDue(), false);
  worker.loopBusy = true;
  worker.farmLoopActive = true;
  await Promise.all([worker.checkRanchOwnClock(), worker.checkRanchOwnClock()]);
  assert.deepEqual(calls.map(([endpoint]) => endpoint), [path('MCUseTool'), path('MCGetBag'), path('GetMyPasture')]);
  assert.equal(calls[0][1].tid, '8');
  assert.equal(calls[0][1].serial, '12');
});

async function advanceFeedRetries(t, calls) {
  for (let attempt = 1; attempt <= 3; attempt++) {
    await new Promise(setImmediate);
    t.mock.timers.tick(999);
    await new Promise(setImmediate);
    assert.equal(calls.length, attempt);
    t.mock.timers.tick(1);
  }
}

for (const [raw, confirmed, attempts, continues] of [
  ['{"ecode":-0.5}', true, 1, true], ['{"errorCode":-7}', true, 1, true], ['{"ecode":-1.5}', false, 1, true],
  ['{"errorType":"timeOut"}', true, 4, true], ['{"errorType":"timeout"}', true, 1, true], ['{"errorType":"TIMEOUT"}', true, 1, true],
  ['{"errorCode":-10000}', true, 1, true], ['{"ecode":"-$2710"}', false, 4, true], ['{"ecode":-9999.5}', false, 4, true],
  ['{"ecode":4294957296}', false, 1, true], ['{"ecode":', false, 4, false], ['', false, 4, false],
  ...['0', '-1', '1.5', 'true', 'false', 'null', '"error"', '""'].map(raw => [raw, true, 1, true]),
]) {
  test(`独立罐头巡检解析 HTTP 回执 ${raw}`, async t => {
    const { worker, calls, setTime, state } = workingPastureClock(t, { useTool: true, myPost: true });
    const row = animal(31, 12, 2, { statusNext: 3, growTimeNext: 60 });
    const next = { ...row, serial: 13 };
    worker.lastRawEnter = { serverTime: { time: start }, animalFood: 5, animal: [row, next] };
    const ok = data => ({ ok: true, data, raw: JSON.stringify(data), message: '' });
    await worker.observeRanchNativeReply('MCTool', ok([{ type: 7, id: 8, effect: 5 }]));
    state.bag = [{ type: 7, tId: 8, amount: 2 }];
    await worker.observeRanchNativeReply('MCGetBag', ok(state.bag));
    state.canReceipts = Array.from({ length: attempts }, () => new Response(raw));
    state.reads.push({ home: { ecode: -7 } });
    setTime(55);
    const scan = worker.checkRanchOwnClock();
    if (attempts === 4) await advanceFeedRetries(t, calls);
    else {
      await new Promise(setImmediate);
      assert.equal(calls.filter(([endpoint]) => endpoint === path('MCUseTool')).length, 2);
    }
    await scan;
    const slots = Array(attempts).fill('12');
    if (continues) slots.push('13');
    assert.deepEqual(calls.filter(([endpoint]) => endpoint === path('MCUseTool')).map(([, form]) => form.serial), slots);
    assert.deepEqual(calls.map(([endpoint]) => endpoint), [...slots.map(() => path('MCUseTool')), path('MCGetBag'), path('GetMyPasture')]);
    assert.equal(ranchCanTargetAt(row, start), start + (confirmed ? 55 : 60));
    assert.equal(ranchCanTargetAt(next, start), start + (continues ? 55 : 60));
  });
}

test('喂罐第四次得到确认才换栏，四次均使用相同的动物和罐头', async t => {
  const { worker, calls, setTime, state } = workingPastureClock(t, { useTool: true, myPost: false });
  const rows = [12, 13].map(serial => animal(31, serial, 2, { statusNext: 3, growTimeNext: 60 }));
  worker.lastRawEnter = { serverTime: { time: start }, animal: rows };
  await worker.observeRanchNativeReply('MCTool', { ok: true, data: [{ type: 7, id: 8, effect: 5 }] });
  state.bag = [{ type: 7, tId: 8, amount: 2 }];
  await worker.observeRanchNativeReply('MCGetBag', { ok: true, data: state.bag });
  state.canReceipts = [new Response('{}', { status: 503 }), new Response('{"ecode":'), { errorType: 'timeOut' }, { ecode: 0 }];
  setTime(55);
  const scan = worker.checkRanchOwnClock();
  await advanceFeedRetries(t, calls);
  await scan;
  const slots = ['12', '12', '12', '12', '13'];
  const sent = calls.filter(([endpoint]) => endpoint === path('MCUseTool'));
  assert.deepEqual(sent.map(([, form]) => [form.serial, form.tid, form.uIdx]), slots.map(slot => [slot, '8', actor]));
  assert.deepEqual(calls.map(([endpoint]) => endpoint), [...slots.map(() => path('MCUseTool')), path('MCGetBag'), path('GetMyPasture')]);
  assert.deepEqual(rows.map(row => ranchCanTargetAt(row, start)), [start + 55, start + 55]);
});

test('连续四份 HTTP 206 喂罐回包均不确认，即使正文写成功也先回读再换栏', async t => {
  const { worker, calls, setTime, state } = workingPastureClock(t, { useTool: true, myPost: false });
  const rows = [12, 13].map(serial => animal(31, serial, 2, { statusNext: 3, growTimeNext: 60 }));
  worker.lastRawEnter = { serverTime: { time: start }, animal: rows };
  await worker.observeRanchNativeReply('MCTool', { ok: true, data: [{ type: 7, id: 8, effect: 5 }] });
  state.bag = [{ type: 7, tId: 8, amount: 2 }];
  await worker.observeRanchNativeReply('MCGetBag', { ok: true, data: state.bag });
  state.canReceipts = Array.from({ length: 4 }, () => new Response('{"ecode":0}', { status: 206 }));
  setTime(55);
  const scan = worker.checkRanchOwnClock();
  await advanceFeedRetries(t, calls);
  await scan;
  assert.deepEqual(calls.map(([endpoint, form]) => [endpoint, form.serial]), [
    ...Array.from({ length: 4 }, () => [path('MCUseTool'), '12']),
    [path('MCGetBag'), undefined], [path('GetMyPasture'), undefined],
  ]);
  assert.deepEqual(rows.map(row => ranchCanTargetAt(row, start)), [start + 60, start + 60]);
});

test('喂罐超时等待期间关闭智能喂食会撤销重试', async t => {
  const { worker, calls, setTime, state, flush } = workingPastureClock(t, { useTool: true, myPost: false });
  worker.lastRawEnter = { serverTime: { time: start }, animal: [animal(31, 12, 2, { statusNext: 3, growTimeNext: 60 })] };
  await worker.observeRanchNativeReply('MCTool', { ok: true, data: [{ type: 7, id: 8, effect: 5 }] });
  await worker.observeRanchNativeReply('MCGetBag', { ok: true, data: [{ type: 7, tId: 8, amount: 2 }] });
  state.canReceipts = [{ ecode: -10000 }];
  setTime(55);
  const scan = worker.checkRanchOwnClock();
  await flush();
  worker.ranch.useTool = false;
  t.mock.timers.tick(1000);
  await scan;
  assert.deepEqual(calls.map(([endpoint]) => endpoint), [path('MCUseTool')]);
});

for (const myPost of [false, true]) {
  test(`首栏喂罐后遇到目录缺项，只按自家赶产设置回读首页（${myPost}）`, async t => {
    const { worker, ctx, calls, setTime, state } = workingPastureClock(t, { useTool: true, myPost });
    const lookup = ctx.gamedata.animal;
    ctx.gamedata.animal = id => id === 99999 ? undefined : lookup(id);
    const rows = [31, 99999, 32].map((id, i) => animal(id, i + 1, 2, { statusNext: 3, growTimeNext: 60 }));
    worker.lastRawEnter = { serverTime: { time: start }, animalFood: 5, animal: rows };
    const ok = data => ({ ok: true, data, raw: JSON.stringify(data), message: '' });
    await worker.observeRanchNativeReply('MCTool', ok([{ type: 7, id: 8, effect: 5 }]));
    await worker.observeRanchNativeReply('MCGetBag', ok([{ type: 7, tId: 8, amount: 3 }]));
    state.reads.push({ home: { ecode: -7 } });
    setTime(55);
    await worker.checkRanchOwnClock();
    assert.deepEqual(calls.map(([endpoint]) => endpoint), [path('MCUseTool'), ...(myPost ? [path('GetMyPasture')] : [])]);
    assert.equal(calls[0][1].serial, '1');
    assert.equal(ranchCanTargetAt(rows[0], start), start + 55);
  });
}

for (const [catalogId, tid] of [[4294967296, '0'], [4294967295, '-1']]) {
  test(`罐头目录编号 ${catalogId} 通过独立巡检提交为 ${tid}`, async t => {
    const { worker, calls, setTime, state } = workingPastureClock(t, { useTool: true, myPost: false });
    worker.lastRawEnter = { serverTime: { time: start }, animal: [animal(31, 12, 2, { statusNext: 3, growTimeNext: 60 })] };
    await worker.observeRanchNativeReply('MCTool', { ok: true, data: [{ type: 7, id: catalogId, effect: 5 }] });
    state.bag = [{ type: 7, tId: Number(tid), amount: 1 }];
    await worker.observeRanchNativeReply('MCGetBag', { ok: true, data: state.bag });
    setTime(55);
    await worker.checkRanchOwnClock();
    const sent = calls.filter(([endpoint]) => endpoint === path('MCUseTool'));
    assert.deepEqual(sent.map(([, form]) => [form.tid, form.serial]), [[tid, '12']]);
  });
}

test('喂罐成功而首页回读失败时，旧动物记录立即到期，新首页重新决定阶段时刻', async (t) => {
  const { worker, calls, setTime, state } = workingPastureClock(t, { useTool: true, myPost: true });
  const row = animal(31, 12, 2, { statusNext: 3, growTimeNext: 60 });
  const home = { serverTime: { time: start }, animalFood: 5, animal: [row] };
  worker.lastRawEnter = home;
  const ok = data => ({ ok: true, data, raw: JSON.stringify(data), message: '' });
  await worker.observeRanchNativeReply('MCTool', ok([{ type: 7, id: 8, effect: 5 }]));
  state.bag = [{ type: 7, tId: 8, amount: 1 }];
  await worker.observeRanchNativeReply('MCGetBag', ok(state.bag));
  state.reads.push({ home: { ecode: -7 } });
  setTime(55);
  assert.equal(worker.ranchOwnClockDue(), false);
  await worker.checkRanchOwnClock();
  assert.deepEqual(calls.map(([endpoint]) => endpoint), [path('MCUseTool'), path('MCGetBag'), path('GetMyPasture')]);
  assert.equal(worker.lastRawEnter, home);
  assert.equal(worker.ranchOwnClockDue(), true);
  assert.equal(ranchCanTargetAt(row, start), start + 55);
  state.after = { ...home, serverTime: { time: start + 55 }, animal: [{ ...row, growTimeNext: 5 }] };
  await worker.checkRanchOwnClock();
  assert.equal(calls.filter(([endpoint]) => endpoint === path('MCUseTool')).length, 1);
  assert.notEqual(worker.lastRawEnter, home);
  assert.equal(worker.ranchOwnClockDue(), false);
  assert.equal(ranchCanTargetAt(worker.lastRawEnter.animal[0], start), start + 60);
});

test('部分自家首页仍按时钟和明确的科研槽触发回读，缺动物列表时不推断空栏', t => {
  const { worker, setTime } = workingPastureClock(t, { woAutoStock: true });
  const partial = { serverTime: { time: start }, animalFood: 10, items: { 2: { lv: 9 } } };
  worker.lastRawEnter = partial;
  assert.equal(worker.ranchOwnClockDue(), false);
  partial.researchext = { den: [{ animalid: 31, endtime: start - 1 }] };
  assert.equal(worker.ranchOwnClockDue(), true);
  partial.animalFood = 4;
  assert.equal(worker.ranchOwnClockDue(), false);
  setTime(661);
  assert.equal(worker.ranchOwnClockDue(), true);
});

test('自家时钟检查牧草门槛、服务器时刻、科研和普通栏位', async (t) => {
  const { worker, setTime } = workingPastureClock(t);
  const home = { serverTime: { time: start }, animalFood: 4, animal: [animal(31, 12, 4, { growTimeNext: 5 })] };
  worker.lastRawEnter = home;
  setTime(5);
  assert.equal(worker.ranchOwnClockDue(), false);
  home.animalFood = 5;
  assert.equal(worker.ranchOwnClockDue(), true);
  home.animal = [animal(31, 12, 6)];
  assert.equal(worker.ranchOwnClockDue(), true);
  home.animalFood = 4;
  setTime(659);
  assert.equal(worker.ranchOwnClockDue(), false);
  setTime(660);
  assert.equal(worker.ranchOwnClockDue(), false);
  setTime(660.25);
  assert.equal(worker.ranchOwnClockDue(), true);
  setTime(660);
  await worker.observeRanchNativeReply('GetMCHelp', { ok: true, data: { serverTime: { time: start + 640 } } });
  assert.equal(worker.ranchOwnClockDue(), false);

  worker.lastRawEnter = { ...home, animalFood: 5, animal: [], items: { 2: { lv: 9 } },
    researchext: { den: [{ animalid: 31, endtime: start + 661 }, { animalid: 32, endtime: start + 660 }] } };
  assert.equal(worker.ranchOwnClockDue(), true);
  worker.lastRawEnter.researchext.den[1].animalid = 0;
  assert.equal(worker.ranchOwnClockDue(), false);
  setTime(661);
  assert.equal(worker.ranchOwnClockDue(), true);
  worker.lastRawEnter.researchext = undefined;
  assert.equal(worker.ranchOwnClockDue(), false);
  worker.lastRawEnter.researchext = { den: [{ animalid: 31, endtime: start }] };
  setTime(0);
  assert.equal(worker.ranchOwnClockDue(), false);
  setTime(0.25);
  assert.equal(worker.ranchOwnClockDue(), true);
  worker.lastRawEnter.researchext = undefined;
  worker.ranch = { ...worker.ranch, woAutoStock: true };
  assert.equal(worker.ranchOwnClockDue(), true);
});

test('占栏按完整购买时间判非零，补草和罐头巡检读取相同栏位', async () => {
  const { cgi, state } = fixture();
  const times = ['0', '0.5', '1.5', '-1', '"0x100000000"', '9007199254740993'];
  state.reads.push({ home: new Response(`{"animal":[${times.map((value, serial) =>
    `{"serial":${serial},"cId":31,"status":2,"statusNext":3,"growTimeNext":9,"hungry":true,"buyTime":${value}}`).join(',')}]}`) });
  const { data } = await cgi.getPastureEnter();
  const rows = ranchOwnAnimals(data);
  assert.deepEqual(rows.map(row => row.serial), [2, 3, 4, 5]);
  assert.equal(rows.at(-1).buyTime, '9007199254740993');
  assert.equal(ranchCanTargetAt(rows[1], start), start + 9);
  assert.equal(ranchFriendDue(data.animal, start, true, 9).feedQuantity, 16);
  assert.equal(ranchFriendDormancy(rows[1], start), true);
  assert.equal(ranchFriendDormancy({ ...rows[1], hungry: false, status: '+$100000006' }, start), true);
  assert.equal(ranchFriendDormancy({ ...rows[1], buyTime: -2209190400 }, start), undefined);
});

test('自家计时和好友收取统一识别物种键、低位标记和有符号剩余产量', async () => {
  const { state, cgi } = fixture();
  for (const [id, flag, remaining, expected] of [
    ['031', '9007199254740995', '9007199254740993', true],
    ['+$1f', '4294967299', '1.5', true], ['31', '3', '4294967295', false],
    ['4294967327', '3', '1', false], ['$10000001f', '3', '1', false], ['31 ', '3', '1', false],
  ]) {
    state.reads.push({ home: new Response(`{"animal":[{"buyTime":1,"cId":9007199254741023,"totalCome":${remaining}}],
      "stealflag":{${JSON.stringify(id)}:${flag}},"other":{"31":9007199254740995}}`) });
    const { data } = await cgi.getPastureEnter();
    assert.equal(typeof data.other['31'], 'number');
    assert.equal(ranchObservedProducts(data, data.animal), expected);
    assert.equal(canStealPastureProducts(data, data.animal, false, id => id === 31 ? { id } : undefined), expected);
  }
});

test('导入原版副产品延时后从首次可收计时，剩余正产量保持计时，清空后重新开始', async () => {
  const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({ NOHarvest: true, NOHarvestEdt: 2 })));
  const { calls, tick, engine } = fixture(ranchOptions);
  const product = animal(31, 12, 4, { totalCome: 2, growTimeNext: -99999 });
  const stale = animal(32, 15, 5, { totalCome: 0, growTimeNext: -99999 });
  const emptySlot = animal(31, 11, 5, { buyTime: 0, totalCome: 99 });
  const pasture = (flag, animals = [product, stale, emptySlot]) => ({ animal: animals, stealflag: { 31: flag, 32: 3 } });
  await tick(0, pasture(2));
  await tick(30, pasture(3, [stale, emptySlot]));
  assert.deepEqual(calls, []);

  engine.rememberOwnPastureProducts({ animal: [product], stealflag: { '031': '4294967299' } }, start + 60);
  await tick(179, pasture(2));
  assert.deepEqual(calls, []);
  await tick(180, pasture(2));
  assert.deepEqual(calls, [
    [path('HarvestP'), { farmTime: String(start + 180), appid: '358', uIdx: actor, type: '-1', harvesttype: '1', version: '1' }],
    [path('MCGetBag'), { farmTime: String(start + 180), appid: '358', uIdx: actor }],
    [path('GetMyPasture'), { farmTime: String(start + 180), appid: '358', uIdx: actor, flag: '1', newitem: '2' }],
  ]);
  calls.length = 0;
  await tick(181, pasture(2));
  await tick(182, pasture(3));
  await tick(301, pasture(3));
  assert.deepEqual(calls, []);
  await tick(302, pasture(3));
  assert.equal(calls.filter(([request]) => request === path('HarvestP')).length, 1);
});

test('副产品先发一笔批量请求，再收成熟动物，重读实际空栏后逐窝棚放养', async () => {
  const { calls, actions, state, tick } = fixture({ woAutoStock: true, peAutoStock: true, myPost: true });
  const product = animal(35, 18, 3, { totalCome: 1 });
  const emptySlot = animal(99, 0, 6, { buyTime: 0 });
  const before = { woNum: 2, peNum: 1, animal: [animal(31, 13, '+$100000006'), animal(32, 15, 4294967302), product, emptySlot], stealflag: { 35: 3 } };
  state.after = { ...before, animal: [{ ...product, status: 4, totalCome: 0 }, emptySlot] };
  assert.equal(await tick(0, before), true);
  const common = { farmTime: String(start), appid: '358', uIdx: actor };
  assert.deepEqual(calls.map(([request]) => request), [path('HarvestP'), path('HarvestA'), path('MCMyHistory'), path('Post'),
    path('GetMyPasture'), path('MCGetBag'), path('RaiseCub'), path('RaiseCub'), path('MCGetBag'), path('GetMyPasture')]);
  assert.deepEqual(calls[0][1], { ...common, type: '-1', harvesttype: '1', version: '1' });
  assert.deepEqual(calls[1][1], { ...common, serial: '-1', serialIndex: '1', harvesttype: '2', version: '1' });
  assert.deepEqual(calls.filter(([endpoint]) => endpoint === path('RaiseCub')).map(([, { type, number }]) => [type, number]), [['31', '1'], ['32', '1']]);
  assert.ok(actions.includes('收获成熟动物'));
});

test('自动补窝棚读取 type 9 的 tId，本机放养锁跳过对应幼崽，出售锁不影响放养', async () => {
  const { calls, state, tick } = fixture({ woAutoStock: true, peAutoStock: true },
    (kind, id) => (kind === 'raise' && id === 31) || (kind === 'sell' && id === 32));
  state.bag = [{ type: 9, tId: 31, amount: 10 }, { type: 9, tId: 32, amount: 10, lock: true }];
  assert.equal(await tick(0, { woNum: 2, peNum: 1, animal: [] }), true);
  assert.deepEqual(calls.filter(([endpoint]) => endpoint === path('RaiseCub')).map(([, { type, number }]) => [type, number]), [['32', '1']]);
});

test('未知成熟回包仍检查图鉴和重读自家，未确认空栏时不放养', async () => {
  const { calls, actions, state, tick } = fixture({ noHarvest: true, noHarvestMinutes: 20, woAutoStock: true, peAutoStock: true });
  const before = { woNum: 2, peNum: 1, animal: [animal(31, 13, 6, { totalCome: 2 })], stealflag: { 31: 3 } };
  state.mature = { ecode: -18 };
  state.after = before;
  assert.equal(await tick(0, before), true);
  assert.deepEqual(calls.map(([request]) => request), [path('HarvestA'), path('MCMyHistory'), path('GetMyPasture')]);
  assert.equal(actions.includes('收获成熟动物'), false);
});

test('收获后重入自家任务，第二批成熟和新增副产品先收完再补栏', async () => {
  const { calls, actions, state, tick } = fixture({ woAutoStock: true, peAutoStock: true });
  const before = { woNum: 1, peNum: 1, animal: [animal(31, 13, 6), animal(32, 15, 5)] };
  state.mature = [7, [13]];
  state.reads.push({
    home: { ...before, animal: [animal(32, 15, 6, { totalCome: 2 })], stealflag: { 32: 3 } },
    harvest: [7, [15]],
  });
  state.after = { ...before, animal: [] };
  assert.equal(await tick(0, before), true);
  assert.deepEqual(calls.map(([endpoint, fields]) => fields.harvesttype ?? endpoint), [
    '2', path('MCMyHistory'), path('GetMyPasture'), '1', '2', path('MCMyHistory'), path('GetMyPasture'),
    path('MCGetBag'), path('RaiseCub'), path('RaiseCub'), path('MCGetBag'), path('GetMyPasture'),
  ]);
  assert.equal(actions.filter(label => label === '收获成熟动物').length, 2);
});

const stockAnimal = (id, house, level, extra = {}) => ({
  id, house, shopHouse: house, level, name: `动物 ${id}`, purchaseType: id + 1, nextTimes: [1, 1, 3600, 1800, 1800, 10800], ...extra,
});
const stockOffer = (cId, extra = {}) => ({
  cId, price: 200, productprice: 400, byproductprice: 25, harvestpExp: 20, harvestbExp: 4, output: 3, ...extra,
});
const livestockWrites = (calls) => calls.flatMap(([endpoint, { type, cId, number, cType }]) => {
  if (endpoint === path('RaiseCub')) return [['raise', type, number]];
  if (endpoint === path('BuyAnimal')) return [['buy', cId, number, cType]];
  return [];
});
const goldAnimal = (id, house, level, extra = {}) => stockAnimal(id, house, level, { shopHouse: undefined, goldDiamond: true, ...extra });

test('图鉴为两栏分别挑缺口最小的系列，保留原版候选数组的尾段', () => {
  const animals = [
    stockAnimal(31, 'wo', 48, { seriesId: 1 }), stockAnimal(33, 'wo', 40, { seriesId: 1 }),
    stockAnimal(32, 'pe', 41, { seriesId: 1 }), stockAnimal(34, 'pe', 30, { seriesId: 1 }),
    stockAnimal(35, 'wo', 10, { seriesId: 2 }), stockAnimal(36, 'wo', 5, { seriesId: 2 }),
    stockAnimal(37, 'pe', 20, { seriesId: 3 }),
  ];
  const plan = planRanchAtlasStock({
    animals, series: new Map([[1, '大'], [2, '小'], [3, '单品种']]),
    progress: () => ({ lit: false, stars: 0 }),
    canStock: ({ id }) => id !== 36, free: { wo: 2, pe: 1 }, threeStars: true,
  });
  assert.deepEqual(plan, { wo: [35, 33], pe: [37] });
});

test('图鉴补栏按历次累加的系列缺口比较同栏仍未点亮的候选', () => {
  const animals = [stockAnimal(31, 'wo', 20, { seriesId: 1 }), stockAnimal(32, 'wo', 10, { seriesId: 2 })];
  const deficits = new Map([[1, 4], [2, 2]]);
  assert.deepEqual(planRanchAtlasStock({
    animals, series: new Map([[1, '甲'], [2, '乙']]),
    seriesDeficit: (id) => deficits.get(id),
    progress: () => ({ lit: false, stars: 0 }),
    canStock: () => true, free: { wo: 1, pe: 0 }, threeStars: false,
  }), { wo: [32], pe: [] });
});

test('没有任何系列候选时允许目录外未点亮品种，三星仅作为该栏的后备', () => {
  const animals = [
    stockAnimal(31, 'wo', 20, { seriesId: 1 }), stockAnimal(32, 'wo', 3),
    stockAnimal(35, 'pe', 5), stockAnimal(37, 'pe', 30), goldAnimal(38, 'pe', 60),
  ];
  const selection = {
    animals, series: new Map([[1, '未完成']]),
    progress: ({ id }) => id === 35 || id === 37 ? { lit: true, stars: id === 35 ? 1 : 3 } : { lit: false, stars: 0 },
    canStock: ({ id }) => id !== 31, free: { wo: 1, pe: 1 }, threeStars: false,
  };
  assert.deepEqual(planRanchAtlasStock(selection), { wo: [32], pe: [] });
  assert.deepEqual(planRanchAtlasStock({ ...selection, threeStars: true }), { wo: [32], pe: [35] });
  assert.deepEqual(planRanchAtlasStock({ ...selection, series: new Map() }), { wo: [], pe: [] });
});

test('图鉴先按窝棚放养和购买，回读后才处理被顺延的金钻栏', async () => {
  const animals = [stockAnimal(31, 'wo', 9, { seriesId: 1 }), stockAnimal(34, 'wo', 7, { seriesId: 1 }),
    stockAnimal(32, 'pe', 8, { seriesId: 1 }), goldAnimal(2002, 'wo', 60)];
  const saved = { MCBookAnimal: '0', MCHBookAnimal: 0, LightAllAnimals: '', AutoGoldAnimal: 1 };
  const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify(saved)));
  assert.deepEqual(ranchOptions, { mcBookAnimal: true, mchBookAnimal: false, lightAllAnimals: false, autoGoldAnimal: true });
  const { calls, log, state, tick } = fixture({ woAutoStock: true, peAutoStock: true, ...ranchOptions }, undefined, animals);
  state.series.set(1, '图鉴');
  for (const meta of animals) state.atlas.set(meta.id, { lit: false, stars: 0 });
  state.bag = [{ type: 9, tId: 31, amount: 1 }, { type: 9, tId: 32, amount: 1 }, { type: 9, tId: 2002, amount: 1 }];
  state.catalog = [stockOffer(34)];
  state.buy = new Response('{"errorCode":0,"num":9007199254740993}');
  const home = { woNum: 2, peNum: 1, wo_zj: 2, user: { exp: 11000 }, animal: [] };
  const atlasFilled = { ...home, animal: [animal(31, 11, 1), animal(34, 12, 1), animal(32, 13, 1)] };
  state.reads = [{ home: atlasFilled }];
  state.after = { ...home, animal: [...atlasFilled.animal, animal(2002, 14, 1)] };
  assert.equal(await tick(0, home), true);
  assert.ok(log.some(message => /补栏购入 .*×1$/.test(message)));
  assert.deepEqual(livestockWrites(calls), [
    ['raise', '31', '1'], ['buy', '34', '1', '35'], ['raise', '32', '1'], ['raise', '2002', '1'],
  ]);
  assert.deepEqual(calls.map(([endpoint]) => endpoint), [
    path('MCGetBag'), path('GetAnimals'), path('RaiseCub'), path('BuyAnimal'), path('RaiseCub'),
    path('MCGetBag'), path('GetMyPasture'), path('RaiseCub'), path('MCGetBag'), path('GetMyPasture'),
  ]);
});

test('图鉴先用候选库存，再按同一选种名单购买，跳过在养和不满足购买条件的物种', async () => {
  const animals = [
    stockAnimal(31, 'wo', 20, { seriesId: 1 }), stockAnimal(33, 'wo', 10, { seriesId: 1, couponPrice: 5 }),
    stockAnimal(34, 'wo', 9, { seriesId: 1 }), stockAnimal(35, 'wo', 5, { seriesId: 1 }),
    stockAnimal(36, 'wo', 4, { seriesId: 1 }), stockAnimal(37, 'wo', 3, { seriesId: 1 }),
  ];
  const { calls, state, tick } = fixture({ mcBookAnimal: true, woAutoStock: true },
    (kind, id) => kind === 'raise' && id === 35, animals);
  state.series.set(1, '图鉴');
  for (const meta of animals) state.atlas.set(meta.id, { lit: false, stars: 0 });
  state.bag = [{ type: 9, tId: 35, amount: 1 }, { type: 9, tId: 34, amount: 1 }];
  state.catalog = [stockOffer(31), stockOffer(33), stockOffer(34), stockOffer(36, { goldprice: 99 }), stockOffer(37, { isvip: 1 })];
  state.buy = { errorCode: 0, num: 1 };
  const home = { woNum: 3, goldDiamond: 10, user: { exp: 93000, yellowstatus: 0 }, animal: [animal(31, 11, 1)] };
  state.after = { ...home, animal: [...home.animal, animal(34, 12, 1), animal(34, 13, 1)] };
  assert.equal(await tick(0, home), true);
  assert.deepEqual(livestockWrites(calls), [['raise', '34', '1'], ['buy', '34', '1', '35']]);
});

test('关闭点亮图鉴或无适用图鉴候选时继续走普通选种', async () => {
  const animals = [stockAnimal(31, 'wo', 9, { seriesId: 1 }), stockAnimal(34, 'wo', 3, { seriesId: 1 })];
  for (const mcBookAnimal of [true, false]) {
    const { calls, state, tick } = fixture({ mcBookAnimal, woAutoStock: true, lightAllAnimals: true }, undefined, animals);
    state.series.set(1, '图鉴');
    state.atlas.set(31, { lit: true, stars: 3 });
    state.atlas.set(34, { lit: true, stars: mcBookAnimal ? 3 : 1 });
    state.bag = [{ type: 9, tId: 31, amount: 1 }, { type: 9, tId: 34, amount: 1 }];
    const home = { woNum: 1, user: { exp: 11000 }, animal: [] };
    state.after = { ...home, animal: [animal(31, 11, 1)] };
    assert.equal(await tick(0, home), true);
    assert.deepEqual(livestockWrites(calls), [['raise', '31', '1']]);
  }
});

test('图鉴先按实际空位规划两栏，关闭窝的放养时普通棚策略仍生效', async () => {
  const animals = [stockAnimal(31, 'wo', 10, { seriesId: 1 }), stockAnimal(32, 'pe', 6), stockAnimal(36, 'pe', 4)];
  const { calls, state, tick } = fixture({ mcBookAnimal: true, peAutoStock: true, peSelect: 'bag', peAnimalId: 36 }, undefined, animals);
  state.series.set(1, '窝图鉴');
  for (const meta of animals) state.atlas.set(meta.id, { lit: false, stars: 0 });
  state.bag = [{ type: 9, tId: 31, amount: 1 }, { type: 9, tId: 32, amount: 1 }, { type: 9, tId: 36, amount: 1 }];
  const home = { woNum: 1, peNum: 1, user: { exp: 42000 }, animal: [] };
  state.after = { ...home, animal: [animal(36, 11, 1)] };
  assert.equal(await tick(0, home), true);
  assert.deepEqual(livestockWrites(calls), [['raise', '36', '1']]);
});

test('金钻窝棚分别比较完整的徽章整数，再叠加有效会员空位', async () => {
  const { state, cgi } = fixture();
  for (const [fields, vip, wo, pe] of [
    ['"wo_zj":1,"wo_tj":"+$6","peng_zj":9223372036854775807', 3, 2, 2],
    ['"wo_zj":-1,"wo_tj":4294967302,"peng_zj":1.5', 0, 0, 1],
    ['"wo_zj":2,"wo_tj":6,"peng_tj":6', 1, 2, 1],
  ]) {
    state.reads.push({ home: new Response(`{${fields},"vip":${vip},"last_t":${start + 1}}`) });
    const home = await cgi.getPastureEnter();
    assert.deepEqual(ranchGoldHouseCapacity(home.data, start), { wo, pe });
  }
});

test('金钻窝棚按徽章、有效 VIP 等级和在养动物计算独立空位，先窝再棚再普通栏', async () => {
  const animals = [goldAnimal(2002, 'wo', 60), goldAnimal(2001, 'pe', 60), stockAnimal(31, 'wo', 5), stockAnimal(32, 'pe', 6)];
  const { calls, state, tick } = fixture({ autoGoldAnimal: true, woAutoStock: true, peAutoStock: true, peSelect: 'bagFirst' }, undefined, animals);
  state.bag = [{ type: 9, tId: 2002, amount: 5, lv: 6, lock: true }, { type: 9, tId: 2001, amount: 5, lv: 10 },
    { type: 9, tId: 31, amount: 4, lv: 7 }, { type: 9, tId: 32, amount: 4, lv: 4 }];
  const home = { wo_zj: '1', wo_tj: '+$6', peng_zj: '9223372036854775807', peng_tj: 0, vip: '9007199254740995', last_t: start + 10, woNum: 1, peNum: 1,
    animal: [animal(2002, 80, 1), animal(2001, 81, 1, { buyTime: 0 })] };
  state.after = home;
  assert.equal(await tick(0, home), true);
  assert.deepEqual(livestockWrites(calls), [
    ['raise', '2002', '1'], ['raise', '2001', '1'], ['raise', '2001', '1'], ['raise', '31', '1'], ['raise', '32', '1'],
  ]);
  assert.equal(calls.some(([endpoint]) => endpoint === path('GetAnimals')), false);
});

test('金钻会员空位在首页读取时确定，到期前取得的首页与到期时重新读取的首页分别计算', async () => {
  const { calls, state, engine, tick } = fixture({ autoGoldAnimal: true }, undefined, [goldAnimal(2002, 'wo', 60)]);
  state.bag = [{ type: 9, tId: 2002, amount: 1 }];
  const home = { vip: 1, last_t: start + 1, animal: [] };
  const next = { ...home };
  state.after = next;
  engine.rememberOwnHome(home, start);
  await tick(1, home);
  assert.deepEqual(livestockWrites(calls), [['raise', '2002', '1']]);
  calls.length = 0;
  engine.rememberOwnHome(next, start + 1);
  await tick(2, next);
  assert.deepEqual(livestockWrites(calls), []);
});

test('金钻栏会员空位按级别和到期时间开放，无动物列表或关闭策略时不写入', async () => {
  const animals = [goldAnimal(2002, 'wo', 60), goldAnimal(2001, 'pe', 60)];
  const { calls, state, tick } = fixture({ autoGoldAnimal: true }, undefined, animals);
  state.bag = [{ type: 9, tId: 2002, amount: 3 }, { type: 9, tId: 2001, amount: 3 }];
  const home = { vip: 2, last_t: start + 1, animal: [] };
  state.after = home;
  assert.equal(await tick(0, home), true);
  assert.deepEqual(livestockWrites(calls), [['raise', '2002', '1']]);
  calls.length = 0;
  assert.equal(await tick(1, home), true);
  assert.equal(await tick(1, { vip: 3, last_t: start + 5 }), true);
  assert.deepEqual(calls, []);
  const disabled = fixture({}, undefined, animals);
  disabled.state.bag = state.bag;
  assert.equal(await disabled.tick(0, { ...home, wo_zj: 2, peng_zj: 2 }), true);
  assert.deepEqual(disabled.calls, []);
});

test('金钻栏有库存先用库存，下一次回读才为同栏采购，且普通栏不会重复写', async () => {
  const animals = [goldAnimal(2002, 'wo', 60), stockAnimal(31, 'wo', 3), stockAnimal(32, 'pe', 3)];
  const { calls, state, tick } = fixture({ autoGoldAnimal: true, woAutoStock: true }, undefined, animals);
  state.bag = [{ type: 9, tId: 2002, amount: 1 }, { type: 9, tId: 31, amount: 3 }];
  const home = { wo_zj: 2, vip: 1, last_t: start + 100, goldDiamond: 30, user: { exp: 648000 }, woNum: 1, animal: [] };
  state.reads = [{ home: { ...home, animal: [animal(2002, 81, 1)] } }];
  state.after = { ...home, animal: [animal(2002, 81, 1), animal(2002, 82, 1), animal(31, 83, 1)] };
  state.catalog = [stockOffer(2002, { goldprice: 15 }), stockOffer(31)];
  state.raise = ({ type }) => {
    if (type === '2002') state.bag[0].amount = 0;
    return { ecode: 0 };
  };
  state.buy = { errorCode: 0, num: 1 };
  assert.equal(await tick(0, home), true);
  assert.deepEqual(livestockWrites(calls), [['raise', '2002', '1'], ['raise', '31', '1'], ['buy', '2002', '1', '2003']]);
  const [firstRaise, firstHome, firstBuy] = ['RaiseCub', 'GetMyPasture', 'BuyAnimal'].map((action) =>
    calls.findIndex(([endpoint]) => endpoint === path(action)));
  assert.ok(firstRaise < firstHome && firstHome < firstBuy);
});

test('金钻采购跳过放养锁、等级、黄钻、点券和余额不合格项，独立选购窝棚动物', async () => {
  const animals = [goldAnimal(2009, 'wo', 100), goldAnimal(2007, 'wo', 80, { couponPrice: 5 }),
    goldAnimal(2006, 'wo', 77), goldAnimal(2005, 'wo', 76), goldAnimal(2002, 'wo', 60), goldAnimal(2001, 'pe', 60)];
  const { calls, state, tick } = fixture({ autoGoldAnimal: true }, (kind, id) => kind === 'raise' && id === 2007, animals);
  state.bag = [{ type: 9, tId: 2007, amount: 2 }];
  state.catalog = [stockOffer(2009), stockOffer(2007), stockOffer(2006, { goldprice: 31 }), stockOffer(2005, { isvip: 1 }),
    stockOffer(2002, { goldprice: 10 }), stockOffer(2001, { goldprice: 20 })];
  state.buy = { errorCode: 0, num: 1 };
  const home = { wo_zj: 2, peng_tj: 6, goldDiamond: '30', user: { exp: 648000, yellowstatus: 0 }, animal: [] };
  state.after = home;
  assert.equal(await tick(0, home), true);
  assert.deepEqual(livestockWrites(calls), [['buy', '2002', '1', '2003'], ['buy', '2001', '1', '2002']]);
  assert.equal(calls.filter(([endpoint]) => endpoint === path('GetAnimals')).length, 1);
});

test('普通窝棚采用原版低级容量，按背包 lv 降序逐只放养并回读确认', async () => {
  const { calls, state, tick } = fixture({ woAutoStock: true, peAutoStock: true, peSelect: 'bagFirst' }, undefined,
    [stockAnimal(31, 'wo', 12), stockAnimal(32, 'pe', 10), stockAnimal(34, 'wo', 1), stockAnimal(55, 'wo', 40, { goldDiamond: true })]);
  state.bag = [{ type: 9, tId: 31, amount: 10, lv: 3 }, { type: 9, tId: 34, amount: 1, lv: 7 },
    { type: 9, tId: 32, amount: 10, lv: 99 }, { type: 9, tId: 55, amount: 10, lv: 41 }];
  const home = { items: { 2: { lv: 2 }, 3: { lv: 0 } }, woNum: 9, peNum: 9, animal: [animal(55, 77, 1)] };
  state.after = home;
  assert.equal(await tick(0, home), true);
  assert.deepEqual(livestockWrites(calls), [['raise', '34', '1'], ['raise', '31', '1'], ['raise', '31', '1']]);
  assert.deepEqual(calls.slice(-2).map(([endpoint]) => endpoint), [path('MCGetBag'), path('GetMyPasture')]);
});

test('指定动物先用该物种库存，耗尽后按原版 cType 直接买入剩余空位', async () => {
  const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({ WoAnimal: true, WoBag: true, WoAnimalID: '+$22' })));
  const { calls, state, tick } = fixture(ranchOptions, (kind, id) => kind === 'raise' && id === 34,
    [stockAnimal(31, 'wo', 10), stockAnimal(34, 'wo', 2)]);
  state.bag = [{ type: 9, tId: 31, amount: 10, lv: 10 }, { type: 9, tId: 34, amount: 1, lv: 2 }];
  state.catalog = [stockOffer(31), stockOffer(34)];
  state.buy = { errorCode: 0, num: 2 };
  const home = { items: { 2: { lv: 2 } }, user: { exp: 100000, yellowstatus: 0 }, animal: [] };
  state.after = home;
  assert.equal(await tick(0, home), true);
  assert.deepEqual(livestockWrites(calls), [['raise', '34', '1'], ['buy', '34', '2', '35']]);
  assert.equal(calls.filter(([endpoint]) => endpoint === path('GetAnimals')).length, 1);
});

test('指定在售幼崽不经过排行的等级和金钻门槛，拒绝后不改买别种', async () => {
  for (const { level, goldPrice } of [{ level: 20, goldPrice: 0 }, { level: 2, goldPrice: 15 }]) {
    const animals = [stockAnimal(31, 'wo', 1), stockAnimal(34, 'wo', level, { purchaseType: goldPrice ? 2 : 1 })];
    const { calls, state, tick } = fixture({ woAutoStock: true, woSelect: 'bag', woAnimalId: 34 },
      (kind, id) => kind === 'raise' && id === 34, animals);
    state.bag = [{ type: 9, tId: 31, amount: 1 }, { type: 9, tId: 34, amount: 1 }];
    state.catalog = [stockOffer(31), stockOffer(34, { goldprice: goldPrice })];
    state.buy = { errorCode: -18 };
    const home = { items: { 2: { lv: 2 } }, goldDiamond: 5, user: { exp: 600 }, animal: [] };
    state.after = home;
    await tick(0, home);
    const type = goldPrice ? '2' : '1';
    assert.deepEqual(livestockWrites(calls), [['raise', '34', '1'], ['buy', '34', '2', type], ['buy', '34', '1', type]]);
  }
});

test('指定在售黄钻幼崽先用本机锁定的库存，购买时仍检查黄钻资格', async () => {
  const animals = [stockAnimal(31, 'wo', 1), stockAnimal(34, 'wo', 2)];
  const { calls, ctx, log, state, tick } = fixture({ woAutoStock: true, woSelect: 'bag', woAnimalId: 34 },
    (kind, id) => kind === 'raise' && id === 34, animals);
  const warnings = [];
  ctx.onPurchaseStopWarning = message => warnings.push(message);
  state.bag = [{ type: 9, tId: 31, amount: 1 }, { type: 9, tId: 34, amount: 1 }];
  state.catalog = [stockOffer(31), stockOffer(34, { isvip: 1 })];
  const home = { woNum: 2, user: { exp: 600, yellowstatus: 0 }, animal: [] };
  state.after = home;
  await tick(0, home);
  assert.deepEqual(livestockWrites(calls), [['raise', '34', '1']]);
  assert.deepEqual(warnings, ['您设置了黄钻动物，购买失败。请确认您是否开通黄钻']);
  assert.ok(log.includes(warnings[0]));
});

test('牧场计时器发出购崽停止确认，继续或确认停止只作用于本次牧场警告', async t => {
  const { worker, ctx, state, calls, flush } = workingPastureClock(t, { woAutoStock: true, woSelect: 'bag', woAnimalId: 34 });
  ctx.gamedata.animals.push(stockAnimal(34, 'wo', 2));
  state.catalog = [stockOffer(34, { isvip: 1 })];
  state.bag = [];
  state.after = { serverTime: { time: start }, animalFood: 10, items: { 2: { lv: 1 } },
    user: { uId: actor, exp: 600, yellowstatus: 0 }, animal: [] };
  worker.lastRawEnter = { ...state.after };
  const act = (warningId, confirmed) => worker.executePopupAction('处理牧场购崽警告', 'ranch', { warningId, confirmed });

  const firstCycle = worker.checkRanchOwnClock();
  await flush();
  const first = worker.snapshot().ranch.purchaseStopWarning;
  assert.match(first.message, /黄钻动物/);
  assert.equal((await act(first.id, false)).ok, true);
  assert.equal(worker.snapshot().ranch.purchaseStopWarning, undefined);
  assert.equal(worker.manualWork.ranch, true);
  t.mock.timers.tick(1000);
  await firstCycle;

  const secondCycle = worker.checkRanchOwnClock();
  await flush();
  const second = worker.snapshot().ranch.purchaseStopWarning;
  assert.notEqual(first.id, second.id);
  assert.equal((await act(first.id, true)).ok, false);
  worker.manualWork.farm = true;
  worker.workPhase.farm = { state: 'working', revision: 1 };
  assert.equal((await act(second.id, true)).ok, true);
  assert.equal(worker.manualWork.ranch, false);
  assert.equal(worker.manualWork.farm, true);
  t.mock.timers.tick(1000);
  await secondCycle;
  assert.deepEqual(livestockWrites(calls), []);
});

test('补栏使用首次目录的小时收益，刷新报价反转排名后仍按原候选购买', async () => {
  const animals = [stockAnimal(31, 'wo', 5), stockAnimal(34, 'wo', 5), stockAnimal(32, 'pe', 5), stockAnimal(36, 'pe', 5)];
  const { calls, state, tick, ctx } = fixture({ woAutoStock: true, woSelect: 'topMoney', peAutoStock: true, peSelect: 'topExp' }, undefined, animals);
  const original = [stockOffer(31, { productprice: 1500 }), stockOffer(34), stockOffer(32, { harvestpExp: 90 }), stockOffer(36)];
  const atlas = new RanchAtlas();
  atlas.rememberCatalog(original, animals, start);
  ctx.animalsOnSale = () => atlas.catalogRates;
  state.catalog = [stockOffer(31), stockOffer(34, { productprice: 3000 }), stockOffer(32), stockOffer(36, { harvestpExp: 150 })];
  state.bag = [];
  const home = { woNum: 1, peNum: 1, user: { exp: 42000 }, animal: [] };
  state.after = home;
  await tick(0, home);
  assert.deepEqual(livestockWrites(calls), [['buy', '31', '1', '32'], ['buy', '32', '1', '33']]);
});

test('每小时金币与经验分别按商店数据排名，共用目录并跳过黄钻和金钻门槛', async () => {
  const { calls, state, tick } = fixture({ woAutoStock: true, woSelect: 'topMoney', peAutoStock: true, peSelect: 'topExp' }, undefined,
    [stockAnimal(31, 'wo', 9), stockAnimal(34, 'wo', 3), stockAnimal(35, 'wo', 6),
      stockAnimal(32, 'pe', 10), stockAnimal(36, 'pe', 3), stockAnimal(37, 'pe', 9)]);
  state.bag = [];
  state.catalog = [stockOffer(31), stockOffer(34, { productprice: 1500 }), stockOffer(35, { productprice: 9000, isvip: 1 }),
    stockOffer(32), stockOffer(36, { harvestpExp: 1100 }), stockOffer(37, { harvestpExp: 9000, goldprice: 5 })];
  state.buy = { errorCode: '0', num: 1 };
  const home = { woNum: 1, peNum: 1, goldDiamond: 4, user: { exp: 100000, yellowstatus: 0 }, animal: [] };
  state.after = home;
  assert.equal(await tick(0, home), true);
  assert.deepEqual(livestockWrites(calls), [['buy', '34', '1', '35'], ['buy', '36', '1', '37']]);
  assert.equal(calls.filter(([endpoint]) => endpoint === path('GetAnimals')).length, 1);
});

test('不同成熟秒数得到相同原版小时收益时，金币和经验排行都保留目录靠前的物种', async () => {
  const animals = [stockAnimal(31, 'wo', 9), stockAnimal(34, 'wo', 3), stockAnimal(32, 'pe', 10), stockAnimal(36, 'pe', 3)];
  for (const animal of animals) animal.nextTimes = [0, 0, 0, 1, 0, animal.level > 3 ? 30000 : 36000];
  const { calls, state, tick } = fixture({ woAutoStock: true, woSelect: 'topMoney', peAutoStock: true, peSelect: 'topExp' }, undefined, animals);
  state.catalog = animals.map(({ id, level }) => {
    const total = level > 3 ? 15 : 18;
    return stockOffer(id, { productprice: 200 + total, harvestpExp: total });
  });
  state.bag = [];
  const home = { woNum: 1, peNum: 1, user: { exp: 42000 }, animal: [] };
  state.after = home;
  await tick(0, home);
  assert.deepEqual(livestockWrites(calls), [['buy', '31', '1', '32'], ['buy', '32', '1', '33']]);
});

for (const source of ['还原设置', '导入设置']) test(`${source}后窝棚先放养背包，耗尽后分别按旧金币和经验策略购入余下空位`, async () => {
  const options = source === '还原设置'
    ? restoreDesktopRanchOptions({ ...RANCH_DEFAULTS, woSelect: 'topMoney', peSelect: 'topExp' })
    : decodeDesktopPlantingSettings(deflateSync(JSON.stringify({
      WoAnimal: '0', PeAnimal: 1, WoBagFirst: 'false', PeBagFirst: 1, TopMoneyWoAnimal: '1', TopExpPeAnimal: true,
    }))).ranchOptions;
  const { calls, state, tick } = fixture(options, undefined,
    [stockAnimal(31, 'wo', 9), stockAnimal(34, 'wo', 3), stockAnimal(32, 'pe', 10), stockAnimal(36, 'pe', 3)]);
  state.bag = [{ type: 9, tId: 31, amount: 1, lv: 9 }, { type: 9, tId: 32, amount: 1, lv: 10 }];
  state.catalog = [stockOffer(31), stockOffer(34, { productprice: 1500 }), stockOffer(32), stockOffer(36, { harvestpExp: 1100 })];
  state.buy = { errorCode: '0', num: 1 };
  const home = { woNum: 2, peNum: 2, user: { exp: 100000 }, animal: [] };
  state.after = home;
  assert.equal(await tick(0, home), true);
  assert.deepEqual(livestockWrites(calls), [['raise', '31', '1'], ['buy', '34', '1', '35'], ['raise', '32', '1'], ['buy', '36', '1', '37']]);
  assert.equal(calls.filter(([endpoint]) => endpoint === path('GetAnimals')).length, 1);
});

test('最高等级策略排除点券动物，缺指定物种时先扫背包再买每小时最多金币的幼崽', async () => {
  const { calls, state, tick } = fixture({ woAutoStock: true, woSelect: 'topLevel', peAutoStock: true, peSelect: 'bag', peAnimalId: 98 }, undefined,
    [stockAnimal(31, 'wo', 9, { couponPrice: 50 }), stockAnimal(34, 'wo', 3), stockAnimal(32, 'pe', 10), stockAnimal(36, 'pe', 3)]);
  state.bag = [{ type: 9, tId: 32, amount: 1 }];
  state.catalog = [stockOffer(31), stockOffer(34), stockOffer(32), stockOffer(36, { productprice: 2400 })];
  state.buy = { errorCode: 0, num: 1 };
  const home = { woNum: 1, peNum: 2, user: { exp: 100000 }, animal: [] };
  state.after = home;
  assert.equal(await tick(0, home), true);
  assert.deepEqual(livestockWrites(calls), [['buy', '34', '1', '35'], ['raise', '32', '1'], ['buy', '36', '1', '37']]);
});

test('自动补栏按当前共用黄钻资格选种，旧牧场首页的标记不能覆盖它', async () => {
  for (const yellow of [false, true]) {
    const { ctx, calls, state, tick } = fixture({ woAutoStock: true, woSelect: 'topLevel' }, undefined,
      [stockAnimal(31, 'wo', 1), stockAnimal(34, 'wo', 2)]);
    ctx.purchaseYellow = () => yellow;
    state.bag = [];
    state.catalog = [stockOffer(31), stockOffer(34, { isvip: 1 })];
    await tick(0, { woNum: 1, user: { exp: 1200, yellowstatus: !yellow }, animal: [] });
    assert.deepEqual(livestockWrites(calls), [yellow ? ['buy', '34', '1', '35'] : ['buy', '31', '1', '32']]);
  }
});

test('自动补栏只从已登记在售的幼崽中按等级选购，过截止后仍沿用装载时标记', async () => {
  const { ctx, calls, state, tick } = fixture({ woAutoStock: true, woSelect: 'topLevel' }, undefined,
    [stockAnimal(31, 'wo', 1, { purchaseDeadline: start }), stockAnimal(34, 'wo', 2)]);
  ctx.animalsOnSale = () => new Set([31]);
  state.bag = [];
  state.catalog = [stockOffer(31), stockOffer(34)];
  await tick(1, { woNum: 1, user: { exp: 1200 }, animal: [] });
  assert.deepEqual(livestockWrites(calls), [['buy', '31', '1', '32']]);
});

test('放养回包未确认时先回读背包和首页，同一空栏不重复放养', async () => {
  const { calls, state, tick } = fixture({ woAutoStock: true });
  const home = { woNum: 4, animal: [] };
  state.after = home;
  state.raise = {};
  assert.equal(await tick(0, home), true);
  assert.deepEqual(livestockWrites(calls), [['raise', '31', '1']]);
  assert.deepEqual(calls.map(([route]) => route), [path('MCGetBag'), path('RaiseCub'), path('MCGetBag'), path('GetMyPasture')]);
});

test('候选同等级时保留原版交换顺序，整栏购入明确失败后只重发一只', async () => {
  const setup = () => fixture({ woAutoStock: true, woSelect: 'topLevel' }, undefined,
    [stockAnimal(31, 'wo', 2), stockAnimal(34, 'wo', 2), stockAnimal(35, 'wo', 100)]);
  const home = { woNum: 3, user: { exp: 1200 }, animal: [] };
  const rejected = setup();
  rejected.state.bag = [];
  rejected.state.catalog = [stockOffer(31), stockOffer(34), stockOffer(35)];
  rejected.state.buy = ({ number }) => number === '1' ? { errorCode: 0, num: 1 } : { errorCode: -18 };
  rejected.state.after = home;
  assert.equal(await rejected.tick(0, home), true);
  assert.deepEqual(livestockWrites(rejected.calls), [['buy', '34', '3', '35'], ['buy', '34', '1', '35']]);

  const unknown = setup();
  unknown.state.bag = [];
  unknown.state.catalog = rejected.state.catalog;
  assert.equal(await unknown.tick(0, home), true);
  assert.deepEqual(livestockWrites(unknown.calls), [['buy', '34', '3', '35']]);
});

async function advanceCubWriteRetries(t, retries) {
  for (let attempt = 0; attempt < retries; attempt++) {
    await new Promise(setImmediate);
    t.mock.timers.tick(1000);
  }
}

test('自动补栏在整单超时时仅重试原数量，明确拒绝则在单只回执后检查金币', async t => {
  t.mock.timers.enable({ apis: ['setTimeout'] });
  for (const [receipt, retries, quantities, recoveries] of [
    [{ ecode: -10000 }, 3, ['2', '2', '2', '2'], []],
    [{ errorCode: -8, direction: '等级不符' }, 0, ['2', '1'], ['购买牧场幼崽金币不足']],
  ]) {
    const { state, calls, actions, strikes, tick } = fixture({ woAutoStock: true, woSelect: 'topLevel' }, undefined,
      [stockAnimal(31, 'wo', 1, { purchaseType: 1 })]);
    state.bag = [];
    state.catalog = [stockOffer(31)];
    state.buy = ({ number }) => number === '1' ? { errorCode: -8 } : receipt;
    const pending = tick(0, { woNum: 2, user: { exp: 1200, money: 199 }, animal: [] });
    await advanceCubWriteRetries(t, retries);
    await pending;
    assert.deepEqual(livestockWrites(calls).map(row => row[2]), quantities);
    assert.deepEqual(strikes, recoveries);
    assert.deepEqual(calls.slice(-2).map(([route]) => route), [path('MCGetBag'), path('GetMyPasture')]);
    assert.deepEqual(actions, []);
  }
});

test('购崽超时耗尽重试后，按回读首页的剩余空位续轮', async t => {
  t.mock.timers.enable({ apis: ['setTimeout'] });
  const { state, calls, actions, tick } = fixture({ woAutoStock: true, woSelect: 'topLevel' }, undefined,
    [stockAnimal(31, 'wo', 1)]);
  const home = { woNum: 2, user: { exp: 1200 }, animal: [] };
  state.bag = [];
  state.catalog = [stockOffer(31)];
  state.buy = ({ number }) => number === '2' ? { ecode: -10000 } : { errorCode: 0, num: 1 };
  state.reads.push({ home: { ...home, animal: [animal(31, 1, 1)] } });
  state.after = { ...home, animal: [animal(31, 1, 1), animal(31, 2, 1)] };
  const pending = tick(0, home);
  await advanceCubWriteRetries(t, 3);
  await pending;
  assert.deepEqual(livestockWrites(calls).map(([, , quantity]) => quantity), ['2', '2', '2', '2', '1']);
  assert.deepEqual(calls.map(([route]) => route), [path('MCGetBag'), path('GetAnimals'), ...Array(4).fill(path('BuyAnimal')),
    path('MCGetBag'), path('GetMyPasture'), path('GetAnimals'), path('BuyAnimal'), path('MCGetBag'), path('GetMyPasture')]);
  assert.deepEqual(actions, ['购入窝:动物 31']);
});

test('购崽结果到达时牧场许可已结束，停止改单和旧授权的读回', async () => {
  const { ctx, state, calls, tick } = fixture({ woAutoStock: true, woSelect: 'topLevel' }, undefined,
    [stockAnimal(31, 'wo', 1)]);
  let active = true;
  ctx.active = () => active;
  state.bag = [];
  state.catalog = [stockOffer(31)];
  state.buy = () => {
    active = false;
    return { errorCode: -18 };
  };
  await tick(0, { woNum: 2, user: { exp: 1200 }, animal: [] });
  assert.deepEqual(calls.map(([route]) => route), [path('MCGetBag'), path('GetAnimals'), path('BuyAnimal')]);
});

test('补栏改单按回执到达时的钱包比较，未知余额不会按零处理', async () => {
  for (const [latest, expected] of [[200, []], [199, ['购买牧场幼崽金币不足']], [undefined, []]]) {
    const { ctx, state, calls, strikes, tick } = fixture({ woAutoStock: true, woSelect: 'topLevel' }, undefined,
      [stockAnimal(31, 'wo', 1, { purchaseType: 1 })]);
    let coins = 198;
    ctx.purchaseCoins = () => coins;
    state.bag = [];
    state.catalog = [stockOffer(31)];
    state.buy = ({ number }) => {
      if (number === '1') coins = latest;
      return { errorCode: -8 };
    };
    await tick(0, { woNum: 2, user: { exp: 1200, money: 198 }, animal: [] });
    assert.deepEqual(livestockWrites(calls).map(row => row[2]), ['2', '1']);
    assert.deepEqual(strikes, expected);
  }
});

test('购买和放养按各自的 -11015 字段补收一笔，不重发原写入', async () => {
  const { calls, state, cgi, log, tick } = fixture({ noHarvest: true, noHarvestMinutes: 20, woAutoStock: true });
  state.buy = { errorCode: '-11015', direction: '副产品待收' };
  const shop = await buyRanchShopAnimal(cgi, { id: 31, name: '动物 31', price: 200, purchaseType: 4 }, 2);
  assert.deepEqual(shop, { ok: false, purchased: 0, message: '副产品待收，已补收牧场副产品', authExpired: undefined });
  assert.deepEqual(calls.splice(0).map(([endpoint, fields]) => [endpoint, fields.harvesttype]), [[path('BuyAnimal'), undefined], [path('HarvestP'), '1']]);
  state.raise = { ecode: -11015, direction: '副产品待收' };
  assert.equal(await tick(0, { woNum: 1, animal: [] }), true);
  assert.deepEqual(calls.splice(0).map(([endpoint, fields]) => [endpoint, fields.harvesttype]), [[path('MCGetBag'), undefined],
    [path('RaiseCub'), undefined], [path('HarvestP'), '1'], [path('MCGetBag'), undefined], [path('GetMyPasture'), undefined]]);
  assert.deepEqual(log, ['副产品待收，已补收牧场副产品']);

  state.buy = { ecode: -11015 };
  const wrongField = await cgi.callMCOnce('BuyAnimal', { cId: 31, number: 2, cType: 4 });
  assert.equal(wrongField.ranchProductRecovery, undefined);
  state.raise = { ecode: -11015 };
  state.product = { ecode: -10004 };
  const expired = await cgi.mcRaiseCub(31, 1, actor);
  assert.equal(expired.authExpired, true);
  assert.equal(expired.ranchProductRecovery, 'unconfirmed');
  assert.deepEqual(calls.slice(1).map(([endpoint, fields]) => [endpoint, fields.harvesttype]), [[path('RaiseCub'), undefined], [path('HarvestP'), '1']]);
});

test('购崽按有符号 64 位业务码确认、改单或补收副产品', async () => {
  const row = { id: 31, name: '动物 31', price: 200, purchaseType: 1 };
  for (const { payload, purchased, amounts, harvest } of [
    { payload: '{"errorCode":9223372036854775807,"num":2}', purchased: 2, amounts: ['2'], harvest: false },
    { payload: '{"errorCode":-9223372036854775808}', purchased: 1, amounts: ['2', '1'], harvest: false },
    { payload: '{"errorCode":"+$FFFFFFFFFFFFD4F9"}', purchased: 0, amounts: ['2'], harvest: true },
    { payload: '{"errorCode":"-$2710"}', purchased: 1, amounts: ['2', '1'], harvest: false },
  ]) {
    const { calls, state, cgi } = fixture();
    state.buy = ({ number }) => number === '2' ? new Response(payload) : { errorCode: 0, num: 1 };
    const result = await buyRanchShopAnimal(cgi, row, 2);
    assert.equal(result.purchased, purchased, payload);
    assert.deepEqual(livestockWrites(calls).map(([, , amount]) => amount), amounts, payload);
    assert.equal(calls.some(([endpoint]) => endpoint === path('HarvestP')), harvest, payload);
  }
});

test('放养重试保留物种和数量，最后收到 64 位副产品码则补收一次', async t => {
  t.mock.timers.enable({ apis: ['setTimeout'] });
  const { cgi, calls, state } = fixture();
  const replies = [new Response('{"ecode":-10004}', { status: 206 }), new Response('{'),
    { errorType: 'timeOut' }, { ecode: '+$FFFFFFFFFFFFD4F9' }];
  state.raise = () => replies.shift();
  const pending = cgi.mcRaiseCub(31, 2, actor);
  await advanceCubWriteRetries(t, 3);
  const reply = await pending;
  assert.equal(reply.ranchWriteReturned, true);
  assert.equal(reply.ranchProductRecovery, 'collected');
  assert.deepEqual(livestockWrites(calls), Array.from({ length: 4 }, () => ['raise', '31', '2']));
  assert.deepEqual(calls.map(([route]) => route), [...Array(4).fill(path('RaiseCub')), path('HarvestP')]);
});
