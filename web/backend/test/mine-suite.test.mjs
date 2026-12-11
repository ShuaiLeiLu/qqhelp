import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import {
  fetchMineSubSnapshot,
  runClassicMineRound,
  runDreamMineRound,
  runMineCooperationRound,
  runMineFurnaceAndTasksRound,
  runMineShopAndArenaRound,
} from '../src/workers/modules/mineSuite.ts';

function makeCtx(farmOverrides, handler) {
  const calls = [];
  let expired = null;
  const ctx = {
    uId: 'u-mine',
    qq: '100001',
    farm: { ...FARM_DEFAULTS, ...farmOverrides },
    ranch: { ...RANCH_DEFAULTS },
    cgi: {
      async callShark(realm, path, params) {
        calls.push([realm, path, params]);
        return handler(realm, path, params);
      },
    },
    log() {},
    noteAction() {},
    onAuthExpired: (reason) => { expired = reason; },
  };
  return { ctx, calls, getExpired: () => expired };
}

test('runClassicMineRound 执行收获、自家派遣、砸蛋与升级并处理拒绝/过期', async () => {
  const past = Math.floor(Date.now() / 1000) - 60;
  const ok = makeCtx(
    { mineAutoDispatch: true, mineAutoOutside: false, mineAutoEgg: true, mineAutoUpgrade: true },
    async (_r, _p, params) => {
      if (params.act === 'index') {
        return {
          ok: true, raw: '', message: 'ok',
          data: {
            code: 1, lv: 5,
            miner: [{ id: 10, status: 1, end_t: past, hp: 100 }],
            pit: [{ id: 1, unlock: 1, miner_id: 0 }],
          },
        };
      }
      return { ok: true, raw: '', message: 'ok', data: { code: 1 } };
    },
  );
  const res = await runClassicMineRound(ok.ctx);
  assert.ok(res.actions >= 6);
  assert.match(res.summary, /收矿x1/);
  assert.match(res.summary, /派矿工x1/);

  const denied = makeCtx({}, async () => ({
    ok: true, raw: '', message: 'ok', data: { code: 0, direction: '矿山维护' },
  }));
  const rDen = await runClassicMineRound(denied.ctx);
  assert.equal(rDen.actions, 0);
  assert.match(rDen.summary, /矿山维护/);

  const exp = makeCtx({}, async () => ({ ok: false, authExpired: true, raw: '', message: '失效', data: null }));
  const rExp = await runClassicMineRound(exp.ctx);
  assert.equal(rExp.authExpired, true);
});

test('runDreamMineRound 开关门控、结算与授权失效中止', async () => {
  const off = makeCtx({ mineMenghuanEnable: false }, async () => {
    assert.fail('关闭时不应发请求');
  });
  const rOff = await runDreamMineRound(off.ctx);
  assert.equal(rOff.actions, 0);

  const past = Math.floor(Date.now() / 1000) - 30;
  const on = makeCtx({ mineMenghuanEnable: true }, async (_r, _p, params) => {
    if (params.act === 'index') {
      return {
        ok: true, raw: '', message: 'ok',
        data: { code: 1, dispatch: [{ end_t: past, create_index: 2, destUin: '100001', mineId: 3 }] },
      };
    }
    return { ok: true, raw: '', message: 'ok', data: { code: 1 } };
  });
  const rOn = await runDreamMineRound(on.ctx);
  assert.ok(rOn.actions >= 1);

  const exp = makeCtx({ mineMenghuanEnable: true }, async () => ({
    ok: false, authExpired: true, raw: '', message: '过期', data: null,
  }));
  const rExp = await runDreamMineRound(exp.ctx);
  assert.equal(rExp.authExpired, true);
});

test('矿山合作、熔炉任务、商店竞技场与快照查询正常返回', async () => {
  const generic = makeCtx(
    {
      mineCoopEnable: true,
      mineFurnaceEnable: true,
      mineTaskEnable: true,
      mineShopEnable: true,
      mineArenaEnable: true,
    },
    async () => ({ ok: true, raw: '', message: 'ok', data: { code: 1, ecode: 0, lv: 3, miner: [], pit: [] } }),
  );
  const cRes = await runMineCooperationRound(generic.ctx);
  assert.ok(!cRes.authExpired);
  const fRes = await runMineFurnaceAndTasksRound(generic.ctx);
  assert.ok(!fRes.authExpired);
  const sRes = await runMineShopAndArenaRound(generic.ctx);
  assert.ok(!sRes.authExpired);
  const snap = await fetchMineSubSnapshot('mine', generic.ctx);
  assert.equal(snap.ok, true);
  assert.ok(Array.isArray(snap.metrics));
});
