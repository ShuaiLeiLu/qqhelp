import assert from 'node:assert/strict';
import test from 'node:test';
import { nativeOptionRangeError } from '../src/config.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { exploreDesktopMagicTower } from '../src/workers/modules/magicPoolTowerExploration.ts';

const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data } });
const opponent = { id: 31, type: 4, status: 1 };
const win = { vt1133: 49, type: 4, status: 2 };
const round = (flag, lossesA, lossesB) => ({
  flag, endData: {
    heroListA: lossesA.map((lostBlood) => ({ lostBlood })),
    heroListB: lossesB.map((lostBlood) => ({ lostBlood })),
  },
});

test('Boss 损血按每回合我方累计，等号撤退并优先于升层，负损血跳过果实喂养', async () => {
  const calls = [];
  const result = await exploreDesktopMagicTower({
    cgi: {
      async callNCOnce(action, params) {
        calls.push([action, params]);
        return ok({ ...win, history: { roundList: [
          round(1, [50, '30'], [9999]), round(0, [8888], [50, -10]),
        ] } });
      },
    },
    home: { show: [7], vt1133: 50, data: [opponent] },
    onlyBoss: true, battleLossLimit: 120, active: () => true, wait: async () => {},
    onDig() {}, onAdvance() { assert.fail('unexpected ascent'); },
    async onBattleWon() { assert.fail('unexpected feeding after healing'); },
  });
  assert.deepEqual(result, { withdrawal: { cause: 'damage', damage: 120 } });
  assert.deepEqual(calls, [['NCMPTowerDig', { from: 1, index: 31 }]]);
});

test('战胜怪物后普通损血先喂养，回合不完整时只保留已确认战斗结果', async () => {
  for (const [history, expected] of [
    [{ roundList: [round(1, [119], [9999])] }, undefined],
    [{ roundList: [round(1, [120], [9999]), { flag: 0, endData: { heroListA: [] } }] }, undefined],
    [{ roundList: [round(1, [120], [9999])] }, { cause: 'damage', damage: 120 }],
  ]) {
    const events = [];
    const result = await exploreDesktopMagicTower({
      cgi: { async callNCOnce() {
        events.push('battle');
        return ok({ vt1133: 0, type: 2, status: 2, history });
      } },
      home: { show: [7], vt1133: 50, data: [{ ...opponent, type: 2 }] },
      onlyBoss: false, battleLossLimit: 120, active: () => true, wait: async () => {},
      onDig() {}, onAdvance() { assert.fail('unexpected ascent'); },
      async onBattleWon() { events.push('feeding'); },
    });
    assert.deepEqual(events, ['battle', 'feeding']);
    assert.deepEqual(result.withdrawal, expected);
    assert.equal(result.exhausted, expected ? undefined : true);
  }
});

function workerFixture(layer, reply, options = {}) {
  const calls = [];
  const saved = [];
  const farm = { autoMpTower: true, autoMpTowerSquad: '全上', mpTowerNoFeed: true, ...options };
  const battleFloor = layer;
  let remaining = 50;
  const worker = new FarmEngine();
  const ctx = {
    farm, magicPoolHome: { show: [0], teamshow: [] },
    cgi: {
      async getMagicTower() {
        calls.push(['read', layer]);
        return ok({ show: [7], layer, maxTowerLayer: 9, hp_pct: 1, vt1133: remaining, data: layer === battleFloor ? [opponent] : [] });
      },
      async callNC(action) {
        calls.push([action]);
        return ok({ hero: [{ heroIndex: 7, attack: 90, defend: 20, leftPhysical: 100 }] });
      },
      async callNCOnce(action, params) {
        calls.push([action, params]);
        if (action === 'NCMPTowerDown') { layer -= 5; return ok(); }
        if (action === 'NCMPTowerDig') remaining = reply.vt1133;
        return action === 'NCMPTowerDig' ? ok(reply) : ok();
      },
    },
    onMagicTowerOptions(patch) { saved.push(patch); Object.assign(farm, patch); },
    noteAction() {}, log() {}, nowSec: () => Date.UTC(2026, 0, 2, 1) / 1000,
  };
  return { run: () => worker.runMagicTower(ctx, () => true), calls, saved, farm };
}

test('战斗胜利后损血达标，保存当前楼层为撤退门槛再回读并下降五层', async () => {
  const state = workerFixture(8, {
    ...win, history: { roundList: [round(1, [150], [1000])] },
  }, { autoDown5Blood: true, autoDown5BloodPct: 150 });
  assert.equal(await state.run(), true);
  assert.deepEqual(state.calls, [
    ['read', 8], ['NCMPTowerDig', { from: 1, index: 31 }], ['read', 8],
    ['NCMPTowerDown', {}], ['read', 3],
  ]);
  assert.deepEqual(state.saved, [{ autoDown5: true, autoDown5Floor: 8 }]);
  assert.equal(state.farm.autoMpTower, true);
});

test('即使钻探次数归零，战败仍触发原版撤退或在第 5 层关闭刷塔并回阵', async () => {
  const defeat = { vt1133: 0, type: 4, status: 1, isSucc: '0' };
  const sixth = workerFixture(6, defeat, { autoDown5Blood: false });
  await sixth.run();
  assert.deepEqual(sixth.saved, [{ autoDown5: true, autoDown5Floor: 6 }]);
  assert.deepEqual(sixth.calls, [
    ['read', 6], ['NCMPTowerDig', { from: 1, index: 31 }], ['read', 6], ['NCMPTowerDown', {}], ['read', 1],
    ['NCMPHero'], ['NCMPTowerUD', { index: 7, cmd: 'down' }], ['NCMPUD', { index: 7, cmd: 'up' }],
  ]);
  const fifth = workerFixture(5, defeat, { autoDown5Blood: false });
  await fifth.run();
  assert.deepEqual(fifth.saved, [{ autoMpTower: false }]);
  assert.deepEqual(fifth.calls, [
    ['read', 5], ['NCMPTowerDig', { from: 1, index: 31 }], ['NCMPHero'],
    ['NCMPTowerUD', { index: 7, cmd: 'down' }], ['NCMPUD', { index: 7, cmd: 'up' }],
  ]);
});

test('损血阈值和撤退楼层使用原版输入范围，保留旧默认楼层', () => {
  assert.equal(nativeOptionRangeError('farm', { autoDown5BloodPct: 99999, autoDown5Floor: 999 }, {}), undefined);
  assert.equal(nativeOptionRangeError('farm', { autoDown5Floor: 1 }, { autoDown5Floor: 1 }), undefined);
  assert.match(nativeOptionRangeError('farm', { autoDown5BloodPct: 100000 }, {}), /99999/);
  assert.match(nativeOptionRangeError('farm', { autoDown5Floor: 5 }, {}), /6 至 999/);
});
