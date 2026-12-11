import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import {
  getYanlingDisplayName,
  queryPastureBattleSummary,
  runPastureBattleRound,
} from '../src/workers/modules/pastureBattle.ts';

function makeCtx(handler) {
  const calls = [];
  let expired = null;
  const ctx = {
    uId: 'u-pb',
    qq: '100001',
    farm: { ...FARM_DEFAULTS },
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

test('getYanlingDisplayName 返回已登记与兜底言灵名', () => {
  assert.equal(getYanlingDisplayName(101), '应龙');
  assert.equal(getYanlingDisplayName(999), '言灵999');
});

test('queryPastureBattleSummary 正确汇总阵营、积分、排名及授权过期', async () => {
  const ok = makeCtx(async (_realm, _path, params) => {
    if (params.act === 2300001) {
      return {
        ok: true, raw: '', message: 'ok',
        data: { ecode: 0, day: 2, step: 1, rank: 7, vt14001: 300, userInfo: { signup: 1, zhenying: 1 } },
      };
    }
    return { ok: true, raw: '', message: 'ok', data: { ecode: 0, userscore: 1200, familyScore: 8800 } };
  });
  const res = await queryPastureBattleSummary(ok.ctx);
  assert.equal(res.ok, true);
  assert.equal(res.signup, true);
  assert.equal(res.zhenying, '西岐');
  assert.equal(res.userscore, 1200);
  assert.equal(res.familyScore, 8800);
  assert.equal(res.myRank, 7);

  const exp = makeCtx(async () => ({ ok: false, authExpired: true, raw: '', message: '登录失效', data: null }));
  const rExp = await queryPastureBattleSummary(exp.ctx);
  assert.equal(rExp.ok, false);
  assert.equal(rExp.authExpired, true);
  assert.equal(exp.getExpired(), '登录失效');
});

test('runPastureBattleRound 在魔法池拒绝、活动拒绝与授权失效时安全中止', async () => {
  const poolDenied = makeCtx(async () => ({
    ok: true, raw: '', message: 'ok', data: { ecode: -5, direction: '活动未开启' },
  }));
  const rPool = await runPastureBattleRound(poolDenied.ctx, { manual: true });
  assert.equal(rPool.ok, false);
  assert.match(rPool.summary, /魔法池信息获取失败/);

  const myzbDenied = makeCtx(async (_realm, path) => {
    if (path === 'magicquery') return { ok: true, raw: '', message: 'ok', data: { ecode: 0, hero: [], yanlingList: [] } };
    return { ok: true, raw: '', message: 'ok', data: { ecode: -10, direction: '非比赛日' } };
  });
  const rMyzb = await runPastureBattleRound(myzbDenied.ctx, { manual: true });
  assert.equal(rMyzb.ok, false);
  assert.match(rMyzb.summary, /非比赛日/);

  const exp = makeCtx(async () => ({ ok: false, authExpired: true, raw: '', message: '授权过期', data: null }));
  const rExp = await runPastureBattleRound(exp.ctx, { manual: true });
  assert.equal(rExp.ok, false);
  assert.equal(rExp.authExpired, true);
  assert.equal(exp.getExpired(), '授权过期');
});
