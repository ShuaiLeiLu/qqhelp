import assert from 'node:assert/strict';
import test from 'node:test';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';

const reply = (data) => ({ ok: true, data: { ecode: 0, ...data } });

function fixture(runMagicTower) {
  const state = { working: true };
  const calls = [];
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { autoMagicPool: true, autoMpTower: true },
    session: { loggedIn: true, now: () => 1_700_000_000_000 },
    ranchAuthRevision: 1, workGate: () => (domain) => domain === 'farm' && state.working,
    magicPoolHomeAppliedId: 0, magicPoolPendingPlants: new Set(),
    status: { farm: { magicPool: {} } }, log() {}, noteAction() {}, cgi: {},
    farmEngine: { runMagicTower },
    async readMagicPoolHome() {
      calls.push('pool');
      return { readId: 4, reply: reply({ land: [], show: [5], level: 9 }) };
    },
    async runMagicPoolHomeWork() { calls.push('work'); return true; },
  });
  return { worker, state, calls };
}

test('有效魔法池首页只排一个刷塔轮次，独立于普通循环等待既有守卫工作结束', async () => {
  const { promise: entered, resolve: enter } = Promise.withResolvers();
  const fixtureState = fixture(async (ctx) => {
    assert.equal(ctx.magicPoolHome.level, 2);
    enter();
  });
  const { worker } = fixtureState;
  worker.guardOperation = 'feeding';
  assert.equal(worker.hydrateMagicPoolHome({ land: [], level: 1 }, 1, undefined, true), true);
  const pending = worker.magicTowerRequest;
  assert.ok(pending);
  assert.equal(worker.hydrateMagicPoolHome({ land: [], level: 2 }, 2, undefined, true), true);
  assert.equal(worker.magicTowerRequest, pending);
  await new Promise((resolve) => setImmediate(resolve));
  assert.equal(worker.magicTowerRoundRunning, undefined);
  worker.guardOperation = undefined;
  await entered;
  await pending;
  assert.equal(worker.magicTowerRequest, undefined);
});

test('刷塔退出后延时刷新魔法池并按确认进展重新排队', async () => {
  const { promise: enteredAgain, resolve: enterAgain } = Promise.withResolvers();
  let rounds = 0;
  const { worker, calls } = fixture(async (ctx) => {
    calls.push(++rounds);
    if (rounds === 1) ctx.onReturnToMagicPool(true);
    else enterAgain();
  });
  worker.hydrateMagicPoolHome({ land: [], level: 1 }, 1, undefined, true);
  await worker.magicTowerRequest;
  assert.deepEqual(calls, [1]);
  const keepAlive = setTimeout(() => {}, 1300);
  try {
    await enteredAgain;
    await worker.magicTowerRequest;
  } finally {
    clearTimeout(keepAlive);
  }
  assert.deepEqual(calls, [1, 'pool', 'work', 2]);
  assert.equal(worker.status.farm.magicPool.altarLevel, 9);
});

test('等待回读魔法池期间停工时不再发包', async () => {
  const { worker, state, calls } = fixture(async (ctx) => ctx.onReturnToMagicPool(true));
  worker.hydrateMagicPoolHome({ land: [] }, 1, undefined, true);
  await worker.magicTowerRequest;
  state.working = false;
  await new Promise((resolve) => setTimeout(resolve, 1050));
  assert.deepEqual(calls, []);
});

test('升层写入后楼层未变化时只回读，停止递归进入同一层', async () => {
  const calls = [];
  const worker = new FarmEngine();
  const result = await worker.runMagicTower({
    farm: { onlyBoss: true, mpNoUp: true, mpTowerNoFeed: true },
    cgi: {
      async getMagicTower() {
        calls.push('map');
        return reply({ show: [7], layer: 8, maxTowerLayer: 9, vt1133: 50, data: [{ id: 31, type: 4, status: 2 }] });
      },
      async callNCOnce(action) { calls.push(action); return reply({}); },
    },
    onReturnToMagicPool: (progress) => calls.push(progress),
    nowSec: () => Date.UTC(2026, 0, 2, 1) / 1000,
    log() {}, noteAction() {},
  }, () => true);
  assert.equal(result, true);
  assert.deepEqual(calls, ['map', 'NCMPTowerUP', 'map', false]);
});
