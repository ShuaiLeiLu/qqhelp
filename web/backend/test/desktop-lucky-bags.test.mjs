import assert from 'node:assert/strict';
import { mkdtempSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test, { after } from 'node:test';
import { deflateSync } from 'node:zlib';
import { decodeDesktopPlantingSettings } from '../src/desktopPlantingImport.ts';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { openDb, upsertAccount } from '../src/db.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { openDesktopLuckyBags } from '../src/workers/modules/desktopLuckyBags.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const uid = '80000000000000450';
const midday = Date.UTC(2031, 1, 3, 4) / 1000;
const early = Date.UTC(2031, 1, 3, 18) / 1000;
const farmPath = '/cgi-bin/cgi_farm_virtualtool_usage';
const ranchPath = '/cgi-bin/cgi_pasture_altas_fudai';
const assessmentHome = '/cgi-bin/cgi_farm_judge_score_index';
const assessmentDraw = '/cgi-bin/cgi_farm_judge_score_draw';
const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-full-bag-')));
after(() => db.close());

function fixture() {
  const calls = [];
  const logs = [];
  const notes = [];
  const state = { now: midday, farm: {}, ranch: {} };
  const gamedata = {
    fish: (id) => id === 501 ? { name: '锦鲤' } : undefined,
    animal: (id) => id === 707 ? { name: '布偶猫' } : undefined,
  };
  const session = {
    qq: '910001', uId: uid, loggedIn: true, now: () => state.now * 1000, farmNow: () => state.now * 1000,
    ranchNow: () => state.now * 1000, authMode: () => 'oauth', gtk: () => '', syncServerUnixSec() {},
    async fetch(url, init) {
      const endpoint = new URL(url).pathname;
      const body = Object.fromEntries(new URLSearchParams(init.body));
      calls.push([endpoint, body]);
      let data = { ecode: -20 };
      if (endpoint === farmPath) data = await (state.farm[body.id]?.shift() ?? data);
      if (endpoint === ranchPath) data = await (state.ranch[body.type]?.shift() ?? data);
      if (state.treasure && new URL(url).searchParams.get('act') === '2020001') data = state.treasure;
      if (endpoint === '/cgi-bin/cgi_pasture_high_animal_buy' && state.confirmGoldCans) data = { code: 1 };
      if (endpoint === '/cgi-bin/cgi_enter') data = { serverTime: { time: state.now }, task: { taskId: 10 }, animal: [], user: { level: 40 } };
      if (endpoint === '/cgi-bin/cgi_farm_login_home') data = { code: 1, timespan: 2 };
      if (endpoint === '/cgi-bin/cgi_farm_comeback_gift') data = { ecode: 0 };
      if (endpoint === assessmentHome) data = { code: 1, score: 250 };
      if (endpoint === assessmentDraw) data = { ecode: 0 };
      return data instanceof Response ? data : new Response(JSON.stringify(data));
    },
  };
  const cgi = new CgiClient(session, '');
  cgi.setPacing(false);
  const context = {
    cgi, active: () => true, check: (reply) => !reply.authExpired && !reply.freqCooldownUntil && !reply.banUntil,
    note: (...args) => notes.push(args), fishName: (id) => gamedata.fish(id)?.name, animalName: (id) => gamedata.animal(id)?.name,
  };
  return { cgi, context, calls, notes, logs, state, session, gamedata };
}

test('农场铜银金按道具编号开袋，逐笔按回包确认，按鱼苗目录记录碎片', async () => {
  const { state, context, calls, notes } = fixture();
  state.farm = {
    245: [{ ecode: 0, list: [{ type: 89, id: 501, num: 2 }, { type: 37, id: 501, num: 10 }] }, { ecode: '0' }],
    246: [{ ecode: -10000 }],
    247: [{ ecode: '0', list: [{ type: '89', id: '501', num: '4' }, { type: 89, id: 999, num: 2 }] }],
  };
  assert.equal(await openDesktopLuckyBags('farm', context), true);
  assert.deepEqual(calls.map(([path, { id, appid }]) => [path, id, appid]),
    [245, 245, 245, 246, 247, 247].map((id) => [farmPath, String(id), '353']));
  assert.deepEqual(notes, [
    ['打开铜福袋', '获得 [碎片]锦鲤×2'], ['打开铜福袋', undefined], ['打开金福袋', '获得 [碎片]锦鲤×4'],
  ]);
});

test('牧场保留 type=0 并循环至耗尽，授权失效终止后续福袋', async () => {
  const { state, context, calls, notes } = fixture();
  state.ranch = { 0: [new Response('{"ecode":0.5,"id":9007199254741699}'), { ecode: 0, id: 999 }, { ecode: -0.5 }],
    1: [{ ecode: '00' }], 2: [{ ecode: -10004 }] };
  assert.equal(await openDesktopLuckyBags('ranch', context), false);
  assert.deepEqual(calls.map(([path, { type, appid, uIdx }]) => [path, type, appid, uIdx]),
    [0, 0, 0, 1, 2].map((type) => [ranchPath, String(type), '358', uid]));
  assert.deepEqual(notes, [['打开简单福袋', undefined, '打开简单福袋  获得 布偶猫'], ['打开简单福袋', undefined, '打开 简单福袋 成功']]);
});

test('牧场福袋末次回包确认时继续同类，重试耗尽时换下一类', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const { state, context, calls, notes } = fixture();
  state.ranch = {
    0: [new Response('{"ecode":0}', { status: 206 }), new Response('{'), { ecode: '-$2710' },
      new Response('{"errorType":"timeOut","ecode":0.5,"id":9007199254741699}'), ...Array(4).fill({ ecode: -10000 })],
    1: [{ ecode: '00' }], 2: [{ ecode: -3 }], 3: [{ ecode: -3 }],
  };
  assert.equal(await openDesktopLuckyBags('ranch', context), true);
  assert.deepEqual(calls.map(([path, { type }]) => [path, type]),
    [...Array(8).fill('0'), '1', '2', '3'].map(type => [ranchPath, type]));
  assert.deepEqual(notes, [['打开简单福袋', undefined, '打开简单福袋  获得 布偶猫']]);
});

test('半途关闭福袋后，不再打开当前类或剩余类别', async () => {
  const { state, context, calls } = fixture();
  state.ranch = { 0: [{ ecode: 0 }, { ecode: 0 }] };
  let enabled = true;
  context.active = () => enabled;
  context.note = () => { enabled = false; };
  assert.equal(await openDesktopLuckyBags('ranch', context), true);
  assert.deepEqual(calls.map(([path, { type }]) => [path, type]), [[ranchPath, '0']]);
});

test('农场连续成功的空奖品回包仍遵循原版开袋条件，同时允许异步停工生效', async () => {
  const { context, calls, notes } = fixture();
  let enabled = true;
  context.active = () => enabled && calls.length < 12;
  context.cgi.callNCOnce = async (action, body) => {
    calls.push([action, body]);
    return { ok: true, data: { ecode: 0 } };
  };
  setImmediate(() => { enabled = false; });
  assert.equal(await openDesktopLuckyBags('farm', context), true);
  assert.deepEqual(calls, [['NCFullBag', { id: 245 }]]);
  assert.deepEqual(notes, [['打开铜福袋', undefined]]);
});

test('农场登录先派福袋，评估和月签在福袋回包前完成，并合并并发登录派发', { timeout: 3500 }, async () => {
  const { state, session, calls, logs, cgi, gamedata } = fixture();
  const account = upsertAccount(session.qq, '福袋隔离测试', 0, '', uid);
  const worker = new AccountWorker(account.id, session, cgi, gamedata,
    { push: (_id, domain, message) => logs.push([domain, message]) },
    { ...FARM_DEFAULTS, closeLoginSign: false }, { ...RANCH_DEFAULTS, closeLoginSign: true, autoBuyToyJb: false, autoBuyToyJz: false },
    { ...GLOBAL_DEFAULTS, enablePacing: false, autoWorkAfterLogin: false, loginFarm: true, loginRanch: true });
  const copper = Promise.withResolvers();
  try {
    state.farm = { 245: [copper.promise] };
    state.ranch = { 0: [{ ecode: 0, id: 707 }] };
    const login = Promise.all([worker.initializeDesktopFarmLogin(), worker.initializeDesktopFarmLogin(),
      worker.initializeRanchLogin(), worker.initializeRanchLogin()]);
    await login;
    const farmBags = worker.desktopLuckyBagRequests.get('farm');
    assert.ok(farmBags, '农场福袋首笔请求仍在等待回包');
    assert.equal(worker.snapshot().state, 'idle');
    const farmOrder = calls.filter(([path]) => path === farmPath || /cgi_farm_(login_home|comeback_gift|judge_score_index|judge_score_draw|month_signin_home)$/.test(path))
      .map(([path]) => path);
    assert.deepEqual(farmOrder, ['/cgi-bin/cgi_farm_login_home', '/cgi-bin/cgi_farm_comeback_gift',
      farmPath, assessmentHome, assessmentDraw, '/cgi-bin/cgi_farm_month_signin_home']);
    copper.resolve({ ecode: 0 });
    assert.equal(await farmBags, true);
    await worker.desktopLuckyBagRequests.get('ranch');
    assert.deepEqual(calls.filter(([path]) => path === farmPath).map(([, { id }]) => id), ['245', '245', '246', '247']);
    assert.deepEqual(calls.filter(([path]) => path === ranchPath).map(([, { type }]) => type), ['0', '0', '1', '2', '3']);
    assert.ok(logs.some(([domain, message]) => domain === 'ranch' && message.includes('获得 布偶猫')));
    calls.length = 0;
    worker.ranch.noMcFullBag = true;
    worker.farm.closeLoginSign = true;
    state.now = early;
    await worker.runDesktopFarmDaily();
    await worker.checkRanchEarlyReset(100);
    await worker.desktopLuckyBagRequests.get('farm');
    assert.deepEqual(calls.filter(([path]) => path === farmPath).map(([, { id }]) => id), ['245', '246', '247']);
    assert.ok(calls.every(([path]) => path !== ranchPath && !/signin|login_(home|click)|comeback/.test(path)));
  } finally {
    copper.resolve({ ecode: -20 });
    worker.clearRanchSession();
  }
});

test('导入后不开福袋与自动寻宝分别控制开袋、领取已到期宝箱', async () => {
  for (const [noBag, treasure, bagCount, claimCount] of [
    ['0', 0, 0, 0], [0, 'false', 4, 1], [true, 1, 0, 1], ['', false, 4, 0],
  ]) {
    const { state, session, calls, cgi, gamedata } = fixture();
    const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({ NOMCFullBag: noBag, AutoXunBao: treasure })));
    const worker = new AccountWorker(1, session, cgi, gamedata, { push() {} }, FARM_DEFAULTS,
      { ...RANCH_DEFAULTS, noMcFullBag: Boolean(bagCount), autoXunBao: !claimCount, ...ranchOptions },
      { ...GLOBAL_DEFAULTS, enablePacing: false });
    const acts = [];
    const fetch = session.fetch;
    session.fetch = (url, init) => {
      acts.push(new URL(url).searchParams.get('act'));
      return fetch(url, init);
    };
    state.treasure = { ecode: 0, level: 2, vt1033: 0, vt1029: 0, times: 0,
      land: [{ id: 100, type: 5, status: 1, stamp: state.now - 100 }] };
    worker.workGate = () => () => true;
    await worker.ranchTreasure.refresh(worker.ranchTreasureContext(() => true));
    worker.queueDesktopLuckyBags('ranch', () => true);
    await worker.desktopLuckyBagRequests.get('ranch');
    await worker.checkRanchTreasure();
    assert.equal(calls.filter(([path]) => path === ranchPath).length, bagCount);
    assert.equal(acts.filter(act => act === '2020003').length, claimCount);
  }
});

test('牧场登录和凌晨先派发福袋，玩具、建筑和出售可在福袋回包前继续', { timeout: 2500 }, async () => {
  const { state, session, calls, cgi, gamedata } = fixture();
  state.confirmGoldCans = true;
  const account = upsertAccount(session.qq, '牧场分时派发测试', 0, '', uid);
  const worker = new AccountWorker(account.id, session, cgi, gamedata, { push() {} },
    { ...FARM_DEFAULTS }, {
      ...RANCH_DEFAULTS, closeLoginSign: true, jzBuyTools: true, autoBuyToyJb: true, autoBuyToyJz: false, noMcFullBag: false,
    }, { ...GLOBAL_DEFAULTS, enablePacing: false, autoWorkAfterLogin: false, loginFarm: false, loginRanch: true });
  worker.runRanchHouseUpgrades = async () => { calls.push(['upgrade']); return true; };
  worker.runDesktopRanchAutoSale = async () => { calls.push(['sale']); return true; };
  const stages = () => calls.flatMap(([path, body]) => {
    if (path === '/cgi-bin/cgi_pasture_sprite' && body?.toolid === '400') return ['toys'];
    if (path === '/cgi-bin/cgi_pasture_kingdoms_activity') return ['free sprite'];
    if (path === '/cgi-bin/cgi_pasture_high_animal_buy') return ['gold cans'];
    if (path === '/cgi-bin/cgi_get_package') return ['bag refresh'];
    if (path === ranchPath) return ['lucky bags'];
    return path === 'upgrade' || path === 'sale' ? [path] : [];
  });
  let release;
  try {
    for (const login of [true, false]) {
      const response = Promise.withResolvers();
      release = response.resolve;
      state.ranch = { 0: [response.promise] };
      calls.length = 0;
      if (login) await worker.initializeRanchLogin();
      else {
        state.now = early;
        await worker.checkRanchEarlyReset(100);
        await worker.checkRanchEarlyReset(200);
      }
      const pending = worker.desktopLuckyBagRequests.get('ranch');
      assert.ok(pending, '福袋首笔请求仍在等待回包');
      assert.deepEqual(stages(), ['free sprite', 'gold cans', 'bag refresh', 'lucky bags', 'toys', 'upgrade', 'sale']);
      release({ ecode: -20 });
      assert.equal(await pending, true);
      assert.deepEqual(stages().slice(7), ['lucky bags', 'lucky bags', 'lucky bags']);
    }
  } finally {
    release?.({ ecode: -20 });
    worker.clearRanchSession();
  }
});
