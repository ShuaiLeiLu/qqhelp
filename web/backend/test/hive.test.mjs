import assert from 'node:assert/strict';
import { mkdtempSync, readFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { openDb } from '../src/db.ts';
import { test } from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { parseOtherXml } from '../src/qq/gamedata.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { SharkHiveRunner } from '../src/shark/hive.ts';
import { hiveTiming, refreshDesktopHive, runDesktopHive } from '../src/workers/modules/hive.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const now = 1_700_000_000;
const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data }, raw: '', message: 'ok' });
const unknown = { ok: false, data: null, raw: '', message: '写入结果未知' };
const hiveHome = (options = {}) => ({
  level: 10, status: 1, stamp: now - 100, honey: 0, fwj: 0, freeCD: 0, payCD: 0, beelevel: [], ...options,
});
const bee = (id, lv, jinhua = 0) => ({ id, lv, jinhua });
const game = {
  hiveLevel: (level) => level >= 1 && level <= 30 ? { workSeconds: 14400, restSeconds: 7200, couponCost: (level - 4) * 100 } : undefined,
  beeUpgradeCost: (level) => level === 10 || level === 25 ? 0 : 100,
  beeMaxLevel: () => 45,
};

function desktop({ home = hiveHome(), options, wallet = {}, handle, gamedata = game, clock, refresh = false }) {
  const calls = [];
  const updates = [];
  const actions = [];
  let seconds = now;
  let state = home;
  let cached = home;
  const mutate = (patch) => { state = { ...state, ...patch }; };
  const cgi = {
    async getHiveIndex() { calls.push(['NCHiveHome']); return ok(state); },
    async callNCOnce(action, params) { calls.push([action, params]); return handle?.(action, params, mutate) ?? ok(); },
  };
  return {
    calls, updates, actions, mutate, advance: (time) => { seconds += time; },
    writes: () => calls.filter(([name]) => name !== 'NCHiveHome'),
    run: () => (refresh ? refreshDesktopHive : runDesktopHive)({
      cgi, gamedata, farmIndex: { user: wallet }, snapshot: cached, options: { ...FARM_DEFAULTS, ...options },
      clock, now: () => seconds, onHome: (data) => { cached = data; updates.push(data); }, onAction: (label) => actions.push(label),
    }),
  };
}

function shark({ home, wallet = {}, handle, gamedata = game }) {
  const calls = [];
  const logs = [];
  let seconds = now;
  const cgi = {
    setPacing() {},
    async callShark(channel, path, params = {}) {
      calls.push([channel, path, params]);
      if (path === 'cgi_farm_hive_index') return ok(home);
      if (path === 'cgi_farm_index') return ok({ user: wallet });
      return handle?.(path, params) ?? ok();
    },
  };
  return {
    calls, logs, cgi, now: () => seconds, advance: (delta) => { seconds += delta; },
    writes: () => calls.filter(([, path]) => /^cgi_farm_hive_(?!index)/.test(path)).map(([, path, params]) => [path, params]),
    runner: new SharkHiveRunner({ cgi, gamedata, owner: () => '301', now: () => seconds, log: message => logs.push(message), noteAction() {} }),
  };
}

test('原版 XML 提供蜂巢与蜂箱等级表，桌面和插件各自保留到期边界', () => {
  const xml = readFileSync(new URL('../../../xml/other.xml', import.meta.url), 'utf8');
  const config = parseOtherXml(xml);
  assert.equal(config.hiveLevels.size, 30);
  assert.equal(config.beeUpgradeCosts.size, 45);
  assert.equal(config.beeUpgradeCosts.get(9), 1300);
  const first = config.hiveLevels.get(1);
  assert.deepEqual(first, { workSeconds: 14400, restSeconds: 1200, couponCost: 100 });
  const home = hiveHome({ status: 1, stamp: now - 14400 });
  assert.equal(hiveTiming(home, first, now, 0, false).phase, 'work');
  assert.equal(hiveTiming(home, first, now, 0, true).phase, 'harvest');
  assert.equal(hiveTiming(hiveHome({ status: 2, stamp: now }), first, now, 4, false).phase, 'dispatch');
});

test('桌面按工作与休息期限分别收蜜和派蜂，确认后更新缓存', async () => {
  const cropped = desktop({
    home: hiveHome({ status: 1, stamp: now - 14401 }),
    handle(action, _, mutate) {
      assert.equal(action, 'NCHiveHarvest');
      mutate({ status: 2, stamp: now, honey: 35 });
      return ok({ stamp: now, add: 25 });
    },
  });
  await cropped.run();
  assert.deepEqual(cropped.calls, [['NCHiveHarvest', {}]]);
  assert.equal(cropped.updates.at(-1).honey, 35);
  const dispatch = desktop({
    home: hiveHome({ status: 2, stamp: now - 7201 }),
    handle(_, __, mutate) { mutate({ status: 1, stamp: now }); },
  });
  await dispatch.run();
  assert.deepEqual(dispatch.writes(), [['NCHiveWork', {}]]);
  const assistant = desktop({ home: hiveHome({ stamp: now - 15000, helperWorktime: 4, helperVaildTime: now + 1 }) });
  await assistant.run();
  assert.deepEqual(assistant.calls, []);
});

test('桌面加速区分免费、允许付费补足、用光付费与金币四条分支', async () => {
  const resting = hiveHome({ status: 2, stamp: now - 4900, beelevel: [bee(1, 11), bee(2, 2)] });
  for (const [freeCD, payCD, options, expected] of [
    [15, 0, {}, { free: 1 }],
    [5, 10, { noPayFeedButFree: true }, { free: 1 }],
    [0, 15, { noPayFeedButFree: true }, undefined],
    [0, 15, { noPayFeed: true }, { free: 1 }],
    [0, 15, { noPayFeed: true, noPayFeedButFree: true, autoFeedHive: true }, { free: 1 }],
    [0, 15, { noPayFeedButFree: true, autoFeedHive: true }, {}],
    [4, 10, { noPayFeed: true, noPayFeedButFree: true }, undefined],
    [2, 2, { autoFeedHive: true }, {}],
  ]) {
    const check = desktop({ home: { ...resting, freeCD, payCD }, options });
    await check.run();
    assert.deepEqual(check.writes(), expected ? [['NCHiveFeed', expected]] : []);
  }
  const soon = desktop({ home: { ...resting, stamp: now - 6200, freeCD: 25 }, options: { autoFeedHive: true } });
  await soon.run();
  assert.deepEqual(soon.writes(), []);
});

test('养蜂加速错误回读并暂停本次后续加速，正常到期仍派蜂', async () => {
  for (const direction of ['金币不足以喂养蜜蜂', 'NOT FOUND KEY']) {
    const clock = {};
    const fixture = desktop({ clock, home: hiveHome({ status: 2, stamp: now - 4900 }), options: { autoFeedHive: true },
      handle(action, _, mutate) {
        if (action === 'NCHiveFeed') return { ...unknown, data: { ecode: -110, direction } };
        mutate({ status: 1, stamp: now + 2301 });
        return ok();
      },
    });
    await fixture.run();
    assert.deepEqual(fixture.calls, [['NCHiveFeed', {}], ['NCHiveHome']]);
    assert.equal(clock.feedPaused, true);
    await fixture.run();
    assert.equal(fixture.writes().length, 1);
    fixture.advance(2300);
    await fixture.run();
    assert.equal(fixture.writes().length, 1);
    fixture.advance(1);
    await fixture.run();
    assert.deepEqual(fixture.writes().at(-1), ['NCHiveWork', {}]);
  }
});

test('加速确认后，旧休息时点未变化也会在下一秒派蜂', async () => {
  const fixture = desktop({ clock: {}, home: hiveHome({ status: 2, stamp: now - 4900, freeCD: 10 }) });
  await fixture.run();
  await fixture.run();
  assert.deepEqual(fixture.writes(), [['NCHiveFeed', { free: 1 }]]);
  fixture.advance(1);
  await fixture.run();
  await fixture.run();
  assert.deepEqual(fixture.writes(), [['NCHiveFeed', { free: 1 }], ['NCHiveWork', {}]]);
});

test('原版收蜜奖励来自 add，成功 stamp 让旧的蜂巢首页不会覆盖已确认的产量', async () => {
  const fixture = desktop({ clock: {}, home: hiveHome({ stamp: now - 14401, honey: 5 }),
    handle: () => ok({ stamp: now, add: '7' }),
  });
  await fixture.run();
  assert.deepEqual(fixture.writes(), [['NCHiveHarvest', {}]]);
  assert.deepEqual(fixture.actions, ['蜂巢收取蜂蜜，额外奖励 ×7']);
  assert.equal(fixture.updates.at(-1).honey, 22);
  assert.equal(fixture.updates.at(-1).status, 2);
});

test('蜂巢独立时钟使用农场时间，对到期相等、暂停工作及并发轮询正确处理', async () => {
  let seconds = now;
  let home = hiveHome({ stamp: now - 14400 });
  const calls = [];
  const cgi = {
    setPacing() {},
    async getHiveIndex() { calls.push(['index']); return ok(home); },
    async callNCOnce(action, params) {
      calls.push([action, params]);
      home = { ...home, status: 2, stamp: seconds, honey: 12 };
      return ok({ stamp: seconds, add: 2 });
    },
  };
  const session = { uId: '80101', qq: '90101', loggedIn: true, authMode: () => 'oauth', now: () => 1, farmNow: () => seconds * 1000 };
  const worker = new AccountWorker(1, session, cgi, game, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
  worker.hydrateHiveData(home);
  await worker.checkFarmHiveClock();
  worker.status.state = 'working';
  worker.manualWork.farm = true;
  worker.workPhase.farm = { state: 'working', revision: 1 };
  await worker.checkFarmHiveClock();
  assert.deepEqual(calls, []);
  seconds++;
  await Promise.all([worker.checkFarmHiveClock(), worker.checkFarmHiveClock()]);
  assert.deepEqual(calls, [['NCHiveHarvest', {}]]);
  assert.equal(worker.snapshot().farm.hive.honey, 12);
  assert.equal(worker.snapshot().farm.hive.status, '休息中');
});

test('整页刷新仅接纳同一授权下已确认的蜂巢首页', async () => {
  for (const [ecode, switchAccount, expectedHoney] of [['0', false, 88], ['00', false, 12], [0, true, 12]]) {
    const started = Promise.withResolvers();
    const pending = Promise.withResolvers();
    const cgi = new Proxy({
      setPacing() {},
      getHiveIndex() { started.resolve(); return pending.promise; },
    }, { get: (target, key) => target[key] ?? (async () => unknown) });
    const session = { uId: '80101', qq: '90101', loggedIn: true, authMode: () => 'oauth', now: () => now * 1000 };
    const worker = new AccountWorker(1, session, cgi, game, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
    worker.hydrateHiveData(hiveHome({ honey: 12 }));
    const refresh = worker.refreshFarmData();
    await started.promise;
    if (switchAccount) worker.ranchAuthRevision++;
    pending.resolve(ok(hiveHome({ honey: 88, ecode })));
    assert.equal(await refresh, !switchAccount);
    assert.equal(worker.snapshot().farm.hive.honey, expectedHoney);
  }
});

test('桌面按万份分批出售蜂蜜，余额或已满级会限制两类升级', async () => {
  const sale = desktop({ refresh: true, home: hiveHome({ honey: 23001 }), options: { autoSellHoney: 'sell' } });
  await sale.run();
  assert.deepEqual(sale.writes(), [['NCHiveSale', { num: 10000 }], ['NCHiveSale', { num: 10000 }], ['NCHiveSale', { num: 3001 }]]);
  assert.equal(sale.updates.at(-1).honey, 0);
  const hiveUpgrade = desktop({
    refresh: true, home: hiveHome({ level: 5 }), wallet: { coupon: 100 },
    options: { autoHiveUpgrade: true, autoHiveUpgradeLevel: 10 },
    handle(action, params, mutate) { assert.deepEqual([action, params], ['NCHiveUpgrade', {}]); mutate({ level: 6 }); },
  });
  await hiveUpgrade.run();
  assert.deepEqual(hiveUpgrade.writes(), [['NCHiveUpgrade', {}]]);
  const boxUpgrade = desktop({
    refresh: true, home: hiveHome({ beelevel: [bee(2, 3), bee(1, 4)], honey: 100 }),
    options: { autoSellHoney: 'upgrade' },
    handle(_, __, mutate) { mutate({ beelevel: [bee(1, 4), bee(2, 4)], honey: 0 }); },
  });
  await boxUpgrade.run();
  assert.deepEqual(boxUpgrade.writes(), [['NCBeeUpgrade', { id: 2 }]]);
});

test('蜂巢升级收到可读拒绝后按回读等级续派，同一级别只提交一次', async () => {
  for (const nextLevel of [5, 6]) {
    let attempts = 0;
    const upgrade = desktop({
      refresh: true, home: hiveHome({ level: 5 }), wallet: { coupon: 200 },
      options: { autoHiveUpgrade: true, autoHiveUpgradeLevel: 7 },
      handle(action, _, mutate) {
        assert.equal(action, 'NCHiveUpgrade');
        if (++attempts === 1) {
          mutate({ level: nextLevel });
          return { ...unknown, data: { ecode: -7 } };
        }
        mutate({ level: 7 });
        return ok();
      },
    });
    await upgrade.run();
    assert.deepEqual(upgrade.calls.map(([action]) => action), [
      'NCHiveHome', 'NCHiveUpgrade', 'NCHiveHome', ...(nextLevel === 6 ? ['NCHiveUpgrade', 'NCHiveHome'] : []),
    ]);
    assert.deepEqual(upgrade.actions, nextLevel === 6 ? ['自动升级蜂巢 当前等级：7 点券-200'] : []);
  }
});

test('定时收蜜后的售蜜点券记入农场钱包，供下一轮蜂巢升级使用', async () => {
  const calls = [];
  let home = hiveHome({ level: 5, stamp: now - 14401 });
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { loggedIn: true, now: () => now * 1000 }, ranchAuthRevision: 1, workGate: () => () => true,
    status: { farm: { hive: {}, essence: {} } }, farmEngine: { hiveClock: {} }, gamedata: game,
    farm: { ...FARM_DEFAULTS, autoSellHoney: 'sell', autoHiveUpgrade: true, autoHiveUpgradeLevel: 7 },
    farmCouponReadRevision: 0, lastRawHive: home, lastRawFarm: { user: { exp: 1, coupon: 19 } },
    hydrateHiveData(data) { this.lastRawHive = data; }, userAction() {}, log() {},
    cgi: {
      async getHiveIndex() { calls.push('NCHiveHome'); return ok(home); },
      async callNCOnce(name) {
        calls.push(name);
        if (name === 'NCHiveHarvest') return ok({ stamp: now, add: 1 });
        if (name === 'NCHiveUpgrade') home = { ...home, level: 6 };
        return ok();
      },
    },
  });
  worker.hydrateFarmData(worker.lastRawFarm);
  await worker.checkFarmHiveClock();
  assert.deepEqual(calls.splice(0), ['NCHiveHarvest', 'NCHiveSale']);
  assert.equal(worker.status.farm.wallet.coupon, 259);
  assert.equal(worker.lastRawFarm.user.coupon, 259);
  assert.equal(worker.status.farm.essence.couponBalance, 259);

  home = hiveHome({ level: 5 });
  await refreshDesktopHive({
    cgi: worker.cgi, gamedata: game, options: worker.farm, farmIndex: worker.lastRawFarm,
    now: () => now, wallet: worker.hiveCouponWallet(() => true), onAction() {},
  });
  assert.deepEqual(calls, ['NCHiveHome', 'NCHiveUpgrade', 'NCHiveHome']);
  assert.equal(worker.status.farm.wallet.coupon, 159);
  assert.equal(worker.lastRawFarm.user.coupon, 159);
});

test('确认售蜜更新长整数钱包，期间出现更新的钱包回读时以回读为准', async () => {
  for (const newerRead of [false, true]) {
    const started = Promise.withResolvers();
    const pending = Promise.withResolvers();
    const worker = Object.assign(Object.create(AccountWorker.prototype), {
      session: { loggedIn: true, now: () => now * 1000 }, status: { farm: { essence: {} } },
      lastRawFarm: { user: { exp: 1, coupon: '9007199254740993' } }, farmCouponReadRevision: 0,
    });
    worker.hydrateFarmData(worker.lastRawFarm);
    const work = refreshDesktopHive({
      cgi: {
        async getHiveIndex() { return ok(hiveHome({ honey: 1 })); },
        async callNCOnce() { started.resolve(); return pending.promise; },
      },
      gamedata: game, options: { ...FARM_DEFAULTS, autoSellHoney: 'sell' }, farmIndex: worker.lastRawFarm,
      now: () => now, wallet: worker.hiveCouponWallet(() => true), onAction() {},
    });
    await started.promise;
    if (newerRead) {
      worker.lastRawFarm = { user: { exp: 1, coupon: '9007199254741037' } };
      worker.hydrateFarmData(worker.lastRawFarm);
    }
    pending.resolve(ok());
    await work;
    const expected = newerRead ? '9007199254741037' : '9007199254741033';
    assert.equal(worker.status.farm.wallet.couponExact, expected);
    assert.equal(worker.lastRawFarm.user.coupon, expected);
  }
});

test('桌面自动售蜜被拒绝后按已确认的新余额处理，未知结果保留已确认扣量', async () => {
  const rejected = { ...unknown, data: { ecode: -7, direction: '蜂蜜不足' } };
  for (const { failed, balance, retry } of [
    { failed: rejected, balance: 412, retry: true },
    { failed: rejected, balance: 13001, retry: false },
    { failed: unknown, balance: 412, retry: false },
  ]) {
    let batches = 0;
    const sale = desktop({
      refresh: true, home: hiveHome({ honey: 23001 }), options: { autoSellHoney: 'sell' },
      handle(_, __, mutate) {
        if (++batches !== 2) return ok();
        mutate({ honey: balance });
        return failed;
      },
    });
    await sale.run();
    assert.deepEqual(sale.writes(), [
      ['NCHiveSale', { num: 10000 }], ['NCHiveSale', { num: 10000 }], ...(retry ? [['NCHiveSale', { num: 412 }]] : []),
    ]);
    assert.deepEqual(sale.actions, ['自动出售蜂蜜×10000 点券+400000', ...(retry ? ['自动出售蜂蜜×412 点券+16480'] : [])]);
    assert.deepEqual(sale.calls.map(([name]) => name), [
      'NCHiveHome', 'NCHiveSale', 'NCHiveSale', ...(failed === rejected ? ['NCHiveHome'] : []), ...(retry ? ['NCHiveSale'] : []),
    ]);
    assert.equal(sale.updates.at(-1).honey, retry ? 0 : 13001);
  }
});

test('插件收蜜确认后记录蜂蜜、蜂王浆、金币及神秘礼物，明确拒绝不记奖励', async () => {
  const home = hiveHome({ status: 1, stamp: now - 14400 });
  const payload = { stamp: now, addHoney: '10', add: '4', addTool: 2, addMoney: '500',
    pkg: [{ itemid: 77, num: 3 }, { itemid: '88', num: '1' }] };
  const harvested = shark({ home, handle: () => ok(payload) });
  await harvested.runner.run({ enable_bee: true, hive_auto: true });
  assert.deepEqual(harvested.logs, ['收蜜成功，蜂蜜 +14，蜂王浆 +2，金币 +500，神秘礼物 77×3 88×1']);

  const rejected = shark({ home, handle: () => ({ ...unknown, data: { ...payload, ecode: -7, direction: '蜂巢未到期' } }) });
  await rejected.runner.run({ enable_bee: true, hive_auto: true });
  assert.deepEqual(rejected.logs, ['收取蜂蜜失败：蜂巢未到期']);
});

test('插件按 30 分钟边界使用花粉并派蜂，Gold 分支与 ownerId 参数各自匹配', async () => {
  const home = hiveHome({ status: 2, stamp: now - 5400, freeCD: 10 });
  const rules = { enable_bee: true, hive_auto: true, hive_pollen_use: true, hive_money_use: true };
  const pollen = shark({ home });
  await pollen.runner.run(rules);
  assert.deepEqual(pollen.calls.slice(0, 2), [
    ['nc', 'cgi_farm_hive_index', { ownerId: '301' }],
    ['nc', 'cgi_farm_index', { act: 'run', mod: 'user', v_client: 1 }],
  ]);
  assert.deepEqual(pollen.writes(), [['cgi_farm_hive_restend', { free: 1 }], ['cgi_farm_hive_work', { ownerId: '301' }]]);
  const coins = shark({ home: { ...home, freeCD: 0 }, wallet: { money: 200000 } });
  await coins.runner.run(rules);
  assert.deepEqual(coins.writes(), [['cgi_farm_hive_restend', {}], ['cgi_farm_hive_work', { ownerId: '301' }]]);
  const tooLate = shark({ home: { ...home, stamp: now - 5401 } });
  await tooLate.runner.run(rules);
  assert.deepEqual(tooLate.writes(), []);
});

test('插件保留未开箱参与排序的原逻辑，进化不成功仍扣蜂王浆', async () => {
  const mode = { enable_bee: true, hive_honey_sell: 2 };
  const closed = shark({ home: hiveHome({ honey: 500 }) });
  await closed.runner.run(mode);
  assert.deepEqual(closed.writes(), []);
  let attempts = 0;
  const evolution = shark({
    home: hiveHome({ level: 30, fwj: 200, beelevel: [bee(1, 11), bee(2, 10, 9), bee(3, 11), bee(4, 11), bee(5, 11), bee(6, 11)] }),
    handle() { return ok({ isJinhua: ++attempts === 2 ? 1 : 0 }); },
  });
  await evolution.runner.run(mode);
  assert.deepEqual(evolution.writes(), [
    ['cgi_farm_hive_upgrade', { act: 'bee', id: 2 }], ['cgi_farm_hive_upgrade', { act: 'bee', id: 2 }],
  ]);
  assert.deepEqual(evolution.logs, [
    '蜂箱 #2 进化未成，进度 9/10，已消耗蜂王浆 100',
    '蜂箱 #2 进化成功，进度 10/10，消耗蜂王浆 100',
  ]);
  const limitedJelly = shark({
    home: hiveHome({ level: 30, fwj: 100, beelevel: [bee(1, 10, 9), bee(2, 11), bee(3, 11), bee(4, 11), bee(5, 11), bee(6, 11)] }),
    handle() { return ok({ isJinhua: 0 }); },
  });
  await limitedJelly.runner.run(mode);
  assert.equal(limitedJelly.writes().length, 1);
});

test('插件仅工作期升级并保留一万点券，回包未知时停止同轮写入', async () => {
  const tier = shark({ home: hiveHome({ level: 5 }), wallet: { coupon: 10100 } });
  await tier.runner.run({ enable_bee: true, hive_upgrade: 10 });
  assert.deepEqual(tier.writes(), [['cgi_farm_hive_upgrade', {}]]);
  const paused = shark({ home: hiveHome({ level: 5, status: 2 }), wallet: { coupon: 20000 } });
  await paused.runner.run({ enable_bee: true, hive_upgrade: 10 });
  assert.deepEqual(paused.writes(), []);
  const uncertain = shark({
    home: hiveHome({ honey: 100, stamp: now - 14400 }), wallet: { coupon: 20000 }, handle: () => unknown,
  });
  assert.equal((await uncertain.runner.run({ enable_bee: true, hive_auto: true, hive_honey_sell: 1, hive_upgrade: 20 })).stopped, unknown);
  assert.deepEqual(uncertain.writes(), [['cgi_farm_hive_harvest', { ownerId: '301' }]]);
});

test('融合设置、插件立即运行和独立定时轮询共用蜂巢规则', async t => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-hive-')));
  t.after(() => db.close());
  const fixture = shark({ home: hiveHome({ honey: 100 }) });
  const plugin = sharkPluginById('农•功能[番茄]@0.0.1');
  const saved = { [plugin.id]: { enabled: true, rule: { enable_bee: true, hive_honey_sell: 1, hive_interval: 1 } } };
  const worker = new AccountWorker(200, {
    qq: '901', uId: '301', nickname: '', loggedIn: true, authExpired: false, now: () => fixture.now() * 1000,
    authMode: () => 'oauth',
  }, fixture.cgi, game, { push() {} }, { ...FARM_DEFAULTS, funcBeeEnable: true }, RANCH_DEFAULTS, GLOBAL_DEFAULTS,
  undefined, undefined, () => saved);
  worker.workGate = () => () => true;
  await worker.runNativeModuleAction('farm_ext', 'hive');
  await worker.scanSharkFarmFunctions();
  assert.equal(fixture.writes().length, 1);
  fixture.advance(61);
  await worker.scanSharkFarmFunctions();
  await worker.runSharkPluginNow(plugin.id);
  assert.deepEqual(fixture.writes(), Array.from({ length: 3 }, () => ['cgi_farm_hive_sale', { num: 100 }]));
  worker.hydrateHiveData(hiveHome({ status: 2, stamp: fixture.now(), freeCD: 3, payCD: 8, beelevel: [bee(1, 10, 4)] }));
  assert.equal(worker.snapshot().farm.hive.status, '休息中');
  assert.equal(worker.snapshot().farm.hive.payCD, 8);
  assert.deepEqual(worker.snapshot().farm.hive.bees[0], { id: 1, lv: 10, evolution: 4 });
});

test('桌面蜂巢首页及升级和喂养按原版成功码确认，并发送对应表单', async () => {
  const index = ['cgi_farm_hive_index', null, null, null, null];
  for (const [snapshot, options, write] of [
    [hiveHome({ level: 5 }), { autoHiveUpgrade: true, autoHiveUpgradeLevel: 6 }, ['cgi_farm_hive_upgrade', null, null, null, null]],
    [hiveHome({ honey: 100, beelevel: [bee(1, 4), bee(2, 3)] }), { autoSellHoney: 'upgrade' }, ['cgi_farm_hive_upgrade', 'bee', '2', null, null]],
    [hiveHome({ status: 2, stamp: now - 4900, freeCD: 15, beelevel: [bee(1, 11), bee(2, 2)] }), {}, ['cgi_farm_hive_restend', null, null, '1', null]],
  ]) {
    const feeding = write[0] === 'cgi_farm_hive_restend';
    const codes = feeding ? [[0, '0'], [0, '-0']] : [['00', 0], [null, 0], ['0', '0'], [0, '-0']];
    for (const [homeCode, writeCode] of codes) {
      const requests = [];
      const actions = [];
      const client = new CgiClient({
        now: () => now * 1000, gtk: () => '',
        async fetch(url, init) {
          const { pathname, searchParams } = new URL(url);
          const route = pathname.split('/').at(-1);
          const form = new URLSearchParams(init.body);
          requests.push([route, searchParams.get('act'), form.get('id'), form.get('free'), form.get('step')]);
          return Response.json(route === index[0] ? { ...snapshot, ecode: homeCode } : { ecode: writeCode });
        },
      });
      await (feeding ? runDesktopHive : refreshDesktopHive)({
        cgi: client, snapshot, gamedata: game, options: { ...FARM_DEFAULTS, ...options },
        farmIndex: { user: { coupon: 100 } }, now: () => now, onAction: label => actions.push(label),
      });
      const validHome = homeCode === 0 || homeCode === '0';
      const confirmed = validHome && writeCode === '0';
      const readAgain = validHome && (feeding ? !confirmed : confirmed || write[1] !== 'bee');
      assert.deepEqual(requests, [...(feeding ? [] : [index]), ...(validHome ? [write] : []), ...(readAgain ? [index] : [])]);
      assert.equal(actions.length, confirmed ? 1 : 0);
    }
  }
});

test('桌面售蜜按原版文本成功码扣库存，异形零回读首页，自动请求省略 step', async () => {
  for (const ecode of [0, '0', '00', '-0']) {
    const requests = [];
    const actions = [];
    const updates = [];
    const snapshot = hiveHome({ honey: 10001 });
    const client = new CgiClient({
      now: () => now * 1000, gtk: () => '',
      async fetch(url, init) {
        const path = new URL(url).pathname;
        const form = new URLSearchParams(init.body);
        requests.push([path, form.get('step'), form.get('num')]);
        return Response.json(path.endsWith('_index') ? { ...snapshot, ecode: 0 } : { ecode });
      },
    });
    await refreshDesktopHive({
      cgi: client, gamedata: game, options: { ...FARM_DEFAULTS, autoSellHoney: 'sell' },
      now: () => now, onHome: data => updates.push(data), onAction: label => actions.push(label),
    });
    const index = ['/cgi-bin/cgi_farm_hive_index', null, null];
    const sale = num => ['/cgi-bin/cgi_farm_hive_sale', null, num];
    const success = ecode === 0 || ecode === '0';
    assert.deepEqual(requests, [index, sale('10000'), success ? sale('1') : index]);
    assert.deepEqual(actions, success ? ['自动出售蜂蜜×10000 点券+400000', '自动出售蜂蜜×1 点券+40'] : []);
    assert.equal(updates.at(-1).honey, success ? 0 : 10001);
  }
});

test('桌面售蜜按有符号低 32 位库存派发，保留 JSON 大整数的低位', async () => {
  for (const [rawHoney, expected] of [['4294967295', []], ['9007199254740993', ['1']]]) {
    const sales = [];
    const client = new CgiClient({ now: () => now * 1000, gtk: () => '', async fetch(url, init) {
      if (new URL(url).pathname.endsWith('_index')) {
        return new Response(`{"ecode":0,"level":10,"honey":${rawHoney}}`);
      }
      sales.push(new URLSearchParams(init.body).get('num'));
      return Response.json({ ecode: 0 });
    } });
    await refreshDesktopHive({
      cgi: client, gamedata: game, options: { ...FARM_DEFAULTS, autoSellHoney: 'sell' },
      farmIndex: null, now: () => now, onAction() {},
    });
    assert.deepEqual(sales, expected);
  }
});

test('同一账号的桌面与插件不得重复收取同一批蜂蜜', async () => {
  const writes = [];
  let home = hiveHome({ stamp: now - 14401 });
  let release;
  const wait = new Promise((resolve) => { release = resolve; });
  let writing;
  const started = new Promise((resolve) => { writing = resolve; });
  const cgi = {
    async getHiveIndex() { return ok(home); },
    async callNCOnce(action) {
      writes.push(action);
      writing();
      await wait;
      home = { ...home, status: 2, stamp: now };
      return ok({ stamp: now });
    },
    async callShark(_channel, path) {
      if (path === 'cgi_farm_hive_index') return ok(home);
      if (path === 'cgi_farm_index') return ok({ user: {} });
      writes.push(path);
      return ok();
    },
  };
  const native = runDesktopHive({
    cgi, gamedata: game, snapshot: home, farmIndex: null, options: FARM_DEFAULTS, now: () => now, onAction() {},
  });
  await started;
  const plugin = new SharkHiveRunner({
    cgi, gamedata: game, now: () => now, owner: () => '301', log() {}, noteAction() {},
  }).run({ enable_bee: true, hive_auto: true });
  release();
  await Promise.all([native, plugin]);
  assert.deepEqual(writes, ['NCHiveHarvest']);
});
