import assert from 'node:assert/strict';
import test from 'node:test';
import { GameData } from '../src/qq/gamedata.ts';
import { magicPoolPlantings } from '../src/workers/modules/magicPoolHarvest.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const gamedata = new GameData();
await gamedata.refresh();
const planting = (landid, level, crop_id = 1, plantTime = 10_000) => ({ landid, crop_id, plantTime, level });
const home = (...land) => ({ ecode: 0, level: 8, land, show: [] });
const ok = (data) => ({ ok: true, data });
const readHome = [['NCMPXYHome'], ['NCMPHome'], ['NCMPMissionHome'], ['NCMPHero'], ['NCMPCrop'], ['NCMPPKHome'], ['NCMPHistory']];

function fixture(initial, pages, replies, now = 31_590) {
  const calls = [];
  const actions = [];
  const logs = [];
  const state = { now, working: true };
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    gamedata, farm: { autoMagicPool: true }, ranchAuthRevision: 1,
    session: { loggedIn: true, now: () => state.now * 1000 },
    workGate: () => (domain) => domain === 'farm' && state.working,
    magicPoolHomeReadId: 1, magicPoolHomeAppliedId: 0, magicPoolHarvestRetryAt: 0, magicPoolHarvestAttempts: new Map(),
    magicPoolPendingPlants: new Set(),
    status: { farm: { magicPool: {} } }, log: (...entry) => logs.push(entry), noteAction: (action) => actions.push(action),
    cgi: {
      async callNC(action) { calls.push([action]); return ok({ ecode: 0, rankaward: 1, daycount: 0, dayGiftStamp: state.now }); },
      async getMagicCrops() { calls.push(['NCMPCrop']); return ok({ ecode: 0, crop: [] }); },
      async getMagicLand() { calls.push(['NCMPHome']); assert.ok(pages.length); return ok(pages.shift()); },
      async callNCOnce(action, params) { calls.push([action, params]); assert.ok(replies.length); return replies.shift(); },
    },
  });
  worker.hydrateMagicPoolHome(initial, 1);
  return { worker, state, calls, actions, logs };
}

test('魔法地块按本地原版生长期和六档土地折减计算成熟秒数', () => {
  const lands = [0, 1, 2, 3, 4, 5, 6].map((level) => planting(level + 1, level));
  lands.push(planting(8, 0, 12), planting(9, 1, 0), planting(10, 1, 9999), { ...planting(11, 2), plantTime: undefined });
  const result = magicPoolPlantings(lands, gamedata);
  assert.deepEqual(result.map(({ matureAt }) => matureAt), [31590, 29790, 27990, 24390, 20790, 17190, 31600, 38790]);
});

test('成熟时间等号只等待，超过一秒后回读首页并批量收获一次', async () => {
  const current = home(planting(1, 0), planting(2, 0));
  const { worker, calls, state, actions, logs } = fixture(current, [current, home(planting(1, 0, 0), planting(2, 0, 0))],
    [ok({ ecode: '0', harvest: [{ crop_id: 1, add: 12 }, { crop_id: 1, add: 0 }, { crop_id: 999999, add: -2 }] })]);
  assert.equal(await worker.checkMagicPoolLandClock(), false);
  state.now++;
  await Promise.all([worker.checkMagicPoolLandClock(), worker.checkMagicPoolLandClock()]);
  assert.deepEqual(calls, [...readHome, ['NCMPHarvest', {}], ...readHome]);
  assert.deepEqual(actions, ['魔法池收获']);
  assert.equal(logs[0][1], '魔法池收获 普通经验果实×12 普通经验果实×0 ×-2 ');
  assert.deepEqual(worker.status.farm.magicPool.lands.map(({ state }) => state), ['空地', '空地']);
  assert.equal(await worker.checkMagicPoolLandClock(), false);
});

test('暂停不收获，开工后缓存到期仍以最新首页的地块为准', async () => {
  const future = home(planting(1, 0, 1, 20_000));
  const { worker, calls, state } = fixture(home(planting(1, 0)), [future], [], 31_591);
  state.working = false;
  assert.equal(await worker.checkMagicPoolLandClock(), false);
  state.working = true;
  assert.equal(await worker.checkMagicPoolLandClock(), true);
  assert.deepEqual(calls, readHome);
  assert.equal(await worker.checkMagicPoolLandClock(), false);
});

test('未确认收获且回读仍见同一播种时不重发，新播种可正常到期', async () => {
  const first = home(planting(1, 0));
  const second = home(planting(1, 0, 1, 20_000));
  const { worker, calls, state, actions } = fixture(first, [first, home(planting(1, 0, 0))],
    [{ ok: false, data: null }, ok({ ecode: 0 })], 31_591);
  await worker.checkMagicPoolLandClock(first);
  assert.equal(await worker.checkMagicPoolLandClock(), false);
  assert.deepEqual(calls, [['NCMPHarvest', {}], ...readHome]);
  assert.deepEqual(actions, []);
  state.now = 41_591;
  worker.hydrateMagicPoolHome(second, ++worker.magicPoolHomeReadId);
  await worker.checkMagicPoolLandClock(second);
  assert.deepEqual(calls.slice(1 + readHome.length), [['NCMPHarvest', {}], ...readHome]);
  assert.deepEqual(actions, ['魔法池收获']);
});

test('到期检查先拾取守卫胜利奖励，当前首页停住收获，下一次已领取快照继续', async () => {
  const current = home(planting(1, 0));
  const { worker, calls, state } = fixture(current, [{ ...current }, { ...current }, home(planting(1, 0, 0))],
    [ok({ ecode: 0, pkg: [{ name: '晶石', num: 5 }] }), ok({ ecode: 0 })], 31_591);
  let won = true;
  worker.cgi.callNC = async action => {
    calls.push([action]);
    if (action === 'NCMPXYHome') return ok({ ecode: 0, rankaward: 1 });
    if (action !== 'NCMPHistory') return ok({ ecode: 0, dayGiftStamp: state.now });
    const history = won ? [{ isVictory: 1, limit: 0, stamp: 25_000 }] : [];
    won = false;
    return ok({ ecode: 0, history });
  };
  assert.equal(await worker.checkMagicPoolLandClock(), true);
  assert.deepEqual(calls, [...readHome, ['NCMPPickUp', { key: 25_000, ty: 2 }]]);
  assert.equal(await worker.checkMagicPoolLandClock(), true);
  assert.deepEqual(calls.slice(readHome.length + 1), [...readHome, ['NCMPHarvest', {}], ...readHome]);
});

test('魔法池收获只用单字符零确认，成功空清单保留原版日志前缀', async () => {
  const current = home(planting(1, 0));
  for (const ecode of ['00', '-0', 0]) {
    const { worker, logs, actions } = fixture(current, [home()], [ok({ ecode, harvest: [] })], 31_591);
    await worker.checkMagicPoolLandClock(current);
    assert.deepEqual(actions, ecode === 0 ? ['魔法池收获'] : []);
    assert.deepEqual(logs, ecode === 0 ? [['farm', '魔法池收获 ']] : []);
  }
});
