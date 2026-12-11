import assert from 'node:assert/strict';
import { test } from 'node:test';
import { FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { harvestDesktopFishBatch, harvestDesktopFishSlot, openDesktopFishPool } from '../src/workers/modules/fishPool.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const uid = '1002003004567899';
const now = 1_800_000_000;
const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data }, raw: '', message: 'ok' });
const code = (data = {}) => ({ ok: true, data: { code: 1, ...data }, raw: '', message: 'ok' });
const unknown = { ok: false, data: null, raw: '', message: '无回包' };
const expired = { ...unknown, authExpired: true, message: '授权过期' };
const emptyPond = { open: 0, reg: 0, lv: 0, fish: [] };
const knownFish = { id: 108, name: '蓝帝王灯', rare: true, growthSeconds: [100, 200, 300] };

function pond(initial = emptyPond, overrides = {}) {
  const requests = [];
  const snapshots = [];
  const actions = [];
  const state = { value: initial };
  const cgi = {
    setPacing() {},
    fishUserRep(_bypass, buyway) { return this.callNCOnce('FishStore', buyway ? { buyway } : {}); },
    async callNCOnce(action, params) {
      requests.push([action, params]);
      if (typeof overrides[action] === 'function') return overrides[action](params, state);
      if (action === 'MyFish') return ok(state.value);
      if (action === 'FishStore') return { ...ok(), data: [] };
      if (action === 'FishOpen') { state.value = { ...state.value, open: 1 }; return code(); }
      if (action === 'NCOpenPool') return ok();
      if (action === 'NCLevelUpPool') { state.value = { ...state.value, reg: 1, lv: 11 }; return ok(); }
      return unknown;
    },
  };
  const setup = { cgi, uid, onHome: (snapshot) => snapshots.push(snapshot), onAction: (action) => actions.push(action) };
  return { requests, snapshots, actions, setup, state, run: () => openDesktopFishPool(setup) };
}

test('闭合鱼塘按注册、回读、初始化、首次升级的原版顺序开通', async () => {
  const fixture = pond();
  const result = await fixture.run();
  assert.equal(result.ok, true);
  assert.deepEqual(fixture.requests, [
    ['MyFish', { ownerId: uid }], ['FishOpen', {}], ['MyFish', { ownerId: uid }],
    ['NCOpenPool', {}], ['NCLevelUpPool', {}], ['MyFish', { ownerId: uid }],
  ]);
  assert.deepEqual(fixture.actions, ['注册鱼塘', '鱼池首次升级至 Lv.11']);
  assert.deepEqual(fixture.snapshots.map(({ open, reg, lv }) => [open, reg, lv]), [[0, 0, 0], [1, 0, 0], [1, 1, 11]]);
});

test('已开通只读取状态，已注册鱼塘按 reg 进入首次升级', async () => {
  const active = pond({ ...emptyPond, open: 1, reg: 1, lv: 13 });
  assert.match((await active.run()).message, /Lv\.13/);
  assert.deepEqual(active.requests, [['MyFish', { ownerId: uid }]]);

  const pending = pond({ ...emptyPond, open: '1', reg: '0' }, {
    NCOpenPool: () => ({ ...ok({ ecode: -1, direction: '已领取' }), ok: false }),
  });
  assert.equal((await pending.run()).ok, true);
  assert.deepEqual(pending.requests.map(([action]) => action), ['MyFish', 'NCOpenPool', 'NCLevelUpPool', 'MyFish']);
});

test('未知开通回包从已生效的服务端状态继续，授权过期和未知初始化结果停止后续写入', async () => {
  const registered = pond(emptyPond, { FishOpen: (_, state) => { state.value = { ...state.value, open: 1 }; return unknown; } });
  assert.equal((await registered.run()).ok, true);
  assert.equal(registered.requests.filter(([action]) => action === 'FishOpen').length, 1);

  const noChange = pond(emptyPond, { FishOpen: () => unknown });
  assert.equal((await noChange.run()).ok, false);
  assert.deepEqual(noChange.requests.map(([action]) => action), ['MyFish', 'FishOpen', 'MyFish']);

  for (const reply of [unknown, expired]) {
    const pending = pond({ ...emptyPond, open: 1 }, { NCOpenPool: () => reply });
    const result = await pending.run();
    assert.equal(result.stopped, reply);
    assert.deepEqual(pending.requests.map(([action]) => action), ['MyFish', 'NCOpenPool']);
  }
});

test('并行开通共享账号串行状态，后到的请求回读成熟状态再结束', async () => {
  const fixture = pond();
  const [first, second] = await Promise.all([fixture.run(), fixture.run()]);
  assert.equal(first.ok && second.ok, true);
  assert.equal(fixture.requests.filter(([action]) => action === 'MyFish').length, 4);
  for (const action of ['FishOpen', 'NCOpenPool', 'NCLevelUpPool']) {
    assert.equal(fixture.requests.filter(([name]) => name === action).length, 1);
  }
});

test('系统菜单开启与捞取走正常账号入口，手动捞取按槽位零与 flag 1 请求', async () => {
  const fixture = pond(emptyPond, {
    NCLevelUpPool: (_, state) => { state.value = { open: 1, reg: 1, lv: 11, fish: [{ i: 0, fid: 108, o: 0, g: 3 }] }; return ok(); },
    FishHarvest: (_, state) => { state.value = { ...state.value, fish: [] }; return code({ fid: 108 }); },
  });
  const worker = new AccountWorker(50, {
    qq: '1002003', uId: uid, nickname: '', loggedIn: true, authExpired: false,
    authMode: () => 'oauth', now: () => now * 1000,
  }, fixture.setup.cgi, { fish: () => knownFish }, { push() {} },
  { ...FARM_DEFAULTS, levelUpPool: false }, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
  assert.equal((await worker.executePopupAction('开启鱼塘', 'farm')).ok, true);
  assert.equal(worker.snapshot().farm.fish.opened, true);
  assert.equal(worker.snapshot().farm.fish.registered, true);
  assert.deepEqual(worker.snapshot().farm.fish.list.map((row) => [row.slot, row.name]), [[1, '蓝帝王灯']]);

  const mark = fixture.requests.length;
  assert.equal((await worker.executePopupAction('捞取', 'farm', { targetId: 0, expectedFid: 108 })).ok, true);
  assert.deepEqual(fixture.requests.slice(mark), [
    ['MyFish', { ownerId: uid }], ['FishHarvest', { place: '', index: 0, flag: 1 }], ['MyFish', { ownerId: uid }],
  ]);
  assert.deepEqual(worker.snapshot().farm.fish.list, []);
});

test('手动槽位已换鱼时拒绝写入，未确认的捞取只刷新不重发', async () => {
  const fixture = pond({ open: 1, reg: 1, lv: 11, fish: [{ i: 0, fid: 4, o: 2 }] }, { FishHarvest: () => unknown });
  assert.equal((await harvestDesktopFishSlot(fixture.setup, 0, 108)).ok, false);
  assert.deepEqual(fixture.requests, [['MyFish', { ownerId: uid }]]);
  fixture.requests.length = 0;
  assert.equal((await harvestDesktopFishSlot(fixture.setup, 0, 4)).ok, false);
  assert.deepEqual(fixture.requests, [
    ['MyFish', { ownerId: uid }], ['FishHarvest', { place: '', index: 0, flag: 1 }], ['MyFish', { ownerId: uid }],
  ]);
});

test('自动批量收鱼仅收仍有产量的原鱼种槽位，随后回读两组仓库', async () => {
  const old = [{ i: 0, fid: 4, o: 2 }, { i: 1, fid: 4, o: 1 }, { i: 2, fid: 1, o: 10 }, { i: 3, fid: 108, o: 10 }];
  const fixture = pond({ open: 1, reg: 1, lv: 11, fish: [
    { i: 0, fid: 4, o: 0 }, { i: 1, fid: 4, o: 1 }, { i: 2, fid: 2, o: 10 }, { i: 3, fid: 108, o: 10 },
  ] }, { FishHarvest: () => ({ ...ok(), data: [{ index: 1, fid: 4, code: 1 }] }) });
  const game = { fish: (id) => ({ name: `鱼${id}`, rare: id === 108 }) };
  await harvestDesktopFishBatch({ ...fixture.setup, game }, old, true);
  assert.deepEqual(fixture.requests, [
    ['MyFish', { ownerId: uid }], ['FishHarvest', { place: '', index: '1', flag: 2 }],
    ['FishStore', {}], ['FishStore', { buyway: 1 }],
  ]);
  assert.deepEqual(fixture.actions, ['在渔场收获 [鱼4]×0  金币+0  经验+0']);
});

test('自动收鱼已返回明确拒绝仍刷新仓库，无法解码或过期回包结束收鱼批次', async () => {
  const fish = [{ i: 2, fid: 4, o: 10 }];
  const game = { fish: () => ({ rare: false }) };
  const initial = { open: 1, reg: 1, lv: 11, fish };
  for (const [reply, refreshes] of [[ok({ ecode: -1 }), 2], [unknown, 0], [expired, 0], [ok({ ecode: -10000 }), 0]]) {
    const fixture = pond(initial, { FishHarvest: () => reply });
    assert.equal(await harvestDesktopFishBatch({ ...fixture.setup, game }, fish, false), reply);
    assert.equal(fixture.requests.filter(([request]) => request === 'FishStore').length, refreshes);
    assert.deepEqual(fixture.actions, []);
  }

  let active = true;
  const fixture = pond(initial, { FishHarvest: () => code(), FishStore: () => {
    active = false;
    return { ...ok(), data: [] };
  } });
  assert.equal(await harvestDesktopFishBatch({ ...fixture.setup, game, active: () => active }, fish, false), undefined);
  assert.deepEqual(fixture.requests.slice(2), [['FishStore', {}]]);
});

test('农场工作入口在不开启常规自动升级时仍会执行首次鱼池升级', async () => {
  const fixture = pond();
  const cgi = new Proxy(fixture.setup.cgi, { get: (target, name) => target[name] ?? (async () => unknown) });
  const actions = [];
  assert.equal(await new FarmEngine().runCycle({
    uId: uid, qq: '1002003', cgi, gamedata: { fish: () => undefined, fishes: () => [], fishPoolLevels: () => [] },
    farm: { ...FARM_DEFAULTS, closeLoginSign: true, myHelp: false, autoMussels: false, autoBuyFish: false, levelUpPool: false },
    global: { ...GLOBAL_DEFAULTS, safeMode: true }, whiteList: new Set(), rawFarmIndex: null,
    rawTimeLands: [], rawFishList: [], fishPoolNeedsOpen: true, rawHive: null, rawWish: null, rawEssence: null,
    friends: [], nowSec: () => now, log() {}, noteAction: (label) => actions.push(label), onAuthExpired() {}, onStrike() {},
  }), true);
  assert.ok(actions.includes('鱼池首次升级至 Lv.11'));
  assert.equal(fixture.requests.filter(([name]) => name === 'NCLevelUpPool').length, 1);
});

test('点券选苗为空仍在同轮收鱼并依次刷新普通和购入仓库', async () => {
  const fish = [{ i: 0, fid: 4, o: 2 }];
  const fixture = pond({ open: 1, reg: 1, lv: 11, fish }, {
    NCBag: () => ({ ...ok(), data: [] }),
    FishHarvest: () => ({ ...ok(), data: [{ index: 0, code: 1 }] }),
  });
  const cgi = new Proxy(fixture.setup.cgi, { get: (target, key) => target[key] ?? (async () => unknown) });
  const species = { id: 4, capacity: 1, rare: false, couponPrice: 0 };
  await new FarmEngine().runCycle({
    uId: uid, qq: '1002003', cgi, gamedata: { fish: () => species, fishes: () => [species],
      fishPoolLevels: () => [{ level: 11, capacity: 4, requiredFry: [] }] },
    farm: { ...FARM_DEFAULTS, autoBuyFish: true, fishStockMode: '放养最赚点券', levelUpPool: false,
      mustDouble: false, closeLoginSign: true, myHelp: false, autoMussels: false },
    global: { ...GLOBAL_DEFAULTS, safeMode: true }, whiteList: new Set(), rawFarmIndex: null,
    rawTimeLands: [], rawFishList: fish, fishPoolLevel: 11, rawHive: null, rawWish: null, rawEssence: null,
    friends: [], nowSec: () => now, log() {}, noteAction() {}, onAuthExpired() {}, onStrike() {},
  });
  const actions = new Set(['MyFish', 'NCBag', 'BuyFish', 'NCBuyDQ', 'FishRaise', 'FishHarvest', 'FishStore']);
  assert.deepEqual(fixture.requests.filter(([name]) => actions.has(name)), [
    ['MyFish', { ownerId: uid }], ['NCBag', {}], ['MyFish', { ownerId: uid }],
    ['FishHarvest', { place: '', index: '0', flag: 2 }], ['FishStore', {}], ['FishStore', { buyway: 1 }],
    ['MyFish', { ownerId: uid }], ['MyFish', { ownerId: uid }],
  ]);
});

test('实际 CGI 包装将鱼塘归属、注册和 xs 初始化分别发往原版接口', async () => {
  const requests = [];
  let opened = false;
  let registered = false;
  const cgi = new CgiClient({ now: () => now * 1000, gtk: () => '', async fetch(url, init) {
    const target = new URL(url);
    const form = new URLSearchParams(init.body);
    const path = target.pathname.split('/').at(-1);
    requests.push([target.hostname, path, target.search, form.get('ownerId'), form.get('fid')]);
    let body = { ecode: 0 };
    if (path === 'cgi_fish_index') body = { open: +opened, reg: +registered, lv: registered ? 11 : 0 };
    if (path === 'cgi_fish_register') { opened = true; body = { code: 1 }; }
    if (path === 'cgi_fish_lvup') registered = true;
    return { ok: true, status: 200, text: async () => JSON.stringify(body) };
  } });
  assert.equal((await openDesktopFishPool({ cgi, uid, onHome() {} })).ok, true);
  assert.deepEqual(requests, [
    ['nc.qzone.qq.com', 'cgi_fish_index', '', uid, null], ['farm.qzone.qq.com', 'cgi_fish_register', '', null, null],
    ['nc.qzone.qq.com', 'cgi_fish_index', '', uid, null], ['nc.qzone.qq.com', 'cgi_fish_pearl_gift', '?act=xs', null, null],
    ['nc.qzone.qq.com', 'cgi_fish_lvup', '', null, null], ['nc.qzone.qq.com', 'cgi_fish_index', '', uid, null],
  ]);
});
