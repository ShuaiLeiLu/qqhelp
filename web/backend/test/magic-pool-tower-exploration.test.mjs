import assert from 'node:assert/strict';
import test from 'node:test';
import { CgiClient } from '../src/qq/cgi.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { exploreDesktopMagicTower } from '../src/workers/modules/magicPoolTowerExploration.ts';

const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data } });
const seen = (id, type = 0, status = 1) => ({ id, type, status });
const dig = (index) => ['NCMPTowerDig', { from: 1, index }];
const up = ['NCMPTowerUP', {}];
const depleted = { ok: false, data: { ecode: -10 } };

function fixture(data, replies, options = {}) {
  const calls = [];
  const entered = [];
  const state = { active: true };
  const input = {
    ...options,
    home: { show: [41], vt1133: 50, data, ...options.home },
    cgi: { async callNCOnce(action, body) { calls.push([action, body]); return replies.shift() ?? depleted; } },
    active: () => state.active, onDig: () => {}, onAdvance: () => entered.push(true), wait: async () => {},
  };
  return { calls, entered, state, input };
}

test('先按降序探查已发现的怪物和 Boss，再按降序探查相邻可达格', async () => {
  const state = fixture([seen(6), seen(25, 2), seen(36, 4)], [
    ok({ vt1133: 49, type: 4, status: 2 }), ok({ vt1133: 48, type: 2, status: 2 }), depleted,
  ]);
  assert.deepEqual(await exploreDesktopMagicTower(state.input), { exhausted: true });
  assert.deepEqual(state.calls, [dig(36), dig(25), dig(35)]);
  assert.deepEqual(state.entered, []);
});

test('按 6×6 边界更新邻格，已扫过的更大编号留给第三遍顺序扫描', async () => {
  const boundary = fixture([seen(6)], [ok({ vt1133: 49, type: 0, status: 1 }), depleted]);
  await exploreDesktopMagicTower(boundary.input);
  assert.deepEqual(boundary.calls, [dig(12), dig(11)]);
  const third = fixture([seen(1)], [
    ok({ vt1133: 49, type: 0, status: 1 }), ok({ vt1133: 48, type: 0, status: 1 }), depleted,
  ]);
  await exploreDesktopMagicTower(third.input);
  assert.deepEqual(third.calls, [dig(7), dig(2), dig(3)]);
});

test('同一格刚揭出怪物时继续该格，已清 Boss 时按选项升层', async () => {
  const calls = [];
  const cgi = new CgiClient({
    qq: '910083', gtk: () => 1, now: () => 1_700_000_000_000,
    async fetch(url, init) {
      const act = new URL(url).searchParams.get('act');
      const form = new URLSearchParams(init.body);
      calls.push([act, form.get('from'), form.get('index')]);
      if (act === '2010034') return Response.json({ ecode: 0 });
      return Response.json({ ecode: 0, vt1133: 50 - calls.length, type: 4, status: calls.length });
    },
  });
  const { input, entered } = fixture([seen(29)], [], { onlyBoss: true });
  assert.deepEqual(await exploreDesktopMagicTower({ ...input, cgi }), { readHome: true, attemptedAdvance: true });
  assert.deepEqual(calls, [['2010033', '1', '35'], ['2010033', '1', '35'], ['2010034', null, null]]);
  assert.deepEqual(entered, [true]);
});

test('常规模式要求 Boss、三怪和三箱，满足后用原版空表单升层', async () => {
  const complete = [seen(36, 4, 2), seen(1, 2, 2), seen(2, 2, 2), seen(3, 2, 2),
    seen(4, 3), seen(5, 3), seen(6, 3)];
  const state = fixture(complete, [ok()]);
  assert.deepEqual(await exploreDesktopMagicTower(state.input), { readHome: true, attemptedAdvance: true });
  assert.deepEqual(state.calls, [up]);
  const missing = fixture(complete.slice(0, -1), [depleted]);
  await exploreDesktopMagicTower(missing.input);
  assert.deepEqual(missing.calls, [dig(35)]);
});

test('探查不明、阵容缺失、地图缺失或次数归零时不猜坐标和升层', async () => {
  const unknown = { ok: false, data: { ecode: -10000 } };
  const state = fixture([seen(24)], [unknown], { onlyBoss: true });
  assert.deepEqual(await exploreDesktopMagicTower(state.input), { readHome: true, stopped: unknown });
  assert.deepEqual(state.calls, [dig(30)]);
  for (const home of [{ show: [0, 41] }, { data: undefined }, { vt1133: 0 }]) {
    const blocked = fixture([seen(36, 4, 2)], [], { home, onlyBoss: true });
    await exploreDesktopMagicTower(blocked.input);
    assert.deepEqual(blocked.calls, []);
  }
});

test('工作轮次升层后使用同一次回读继续开下一层，次数低于 50 且塔内有人仍可续刷', async () => {
  const calls = [];
  const rows = [ok({ show: [41], layer: 8, maxTowerLayer: 9, vt1133: 50, data: [seen(36, 4, 2)] }),
    ok({ show: [41], layer: 9, maxTowerLayer: 9, vt1133: 49, data: [seen(1)] })];
  const worker = new FarmEngine();
  assert.equal(await worker.runMagicTower({
    cgi: {
      async getMagicTower() { calls.push('read'); return rows.shift(); },
      async callNCOnce(action, fields) { calls.push([action, fields]); return action === 'NCMPTowerUP' ? ok() : depleted; },
    },
    farm: { onlyBoss: true, mpNoUp: true, mpTowerNoFeed: true },
    nowSec: () => Date.UTC(2026, 0, 2, 1) / 1000,
    noteAction() {}, log() {},
  }, () => true), true);
  assert.deepEqual(calls, ['read', up, 'read', dig(7)]);
});

test('探查前按原版等待一秒，等待期间停工时不提交', async () => {
  const state = fixture([seen(1)], []);
  state.input.wait = async (milliseconds) => {
    assert.equal(milliseconds, 1000);
    state.state.active = false;
  };
  assert.deepEqual(await exploreDesktopMagicTower(state.input), {});
  assert.deepEqual(state.calls, []);
});
