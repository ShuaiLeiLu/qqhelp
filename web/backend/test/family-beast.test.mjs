import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS } from '../src/config.ts';
import {
  fmtBeastCounts,
  parseQuadConf,
  queryAllBeastMaterials,
  runFamilyBeastDonate,
} from '../src/workers/modules/familyBeast.ts';

function makeCtx(farmOverrides = {}, handler = async () => ({ ok: true, raw: '', message: 'ok', data: { code: 1 } })) {
  const calls = [];
  const logs = [];
  const notes = [];
  let expired = null;
  const ctx = {
    uId: `u-${Math.random().toString(36).slice(2)}`,
    qq: '100001',
    farm: { ...FARM_DEFAULTS, ...farmOverrides },
    cgi: {
      async callShark(realm, path, params) {
        calls.push([realm, path, params]);
        return handler(realm, path, params);
      },
    },
    log: (_ch, text) => logs.push(text),
    noteAction: (label) => notes.push(label),
    onAuthExpired: (reason) => { expired = reason; },
  };
  return { ctx, calls, logs, notes, getExpired: () => expired };
}

test('parseQuadConf 与 fmtBeastCounts 正确解析和格式化四部位配置', () => {
  assert.deepEqual(parseQuadConf('2-0-5-1000'), { 1: 2, 2: 0, 3: 5, 4: 0 });
  assert.deepEqual(parseQuadConf(''), { 1: 0, 2: 0, 3: 0, 4: 0 });
  assert.equal(fmtBeastCounts({ 1: 10, 2: 0, 3: 20, 4: 30 }, true), '魂10 牙不限 羽20 血30');
});

test('queryAllBeastMaterials 正常读取四神兽十六项材料，失败与授权过期正确返回', async () => {
  const ok = makeCtx({}, async () => ({
    ok: true, raw: '', message: 'ok',
    data: { vt2292: 35, vt2293: 12, vt2288: 20, vt2296: 50, vt2300: 10 },
  }));
  const res = await queryAllBeastMaterials(ok.ctx);
  assert.equal(res.ok, true);
  assert.equal(res.materials[1][1], 35);
  assert.equal(res.materials[1][2], 12);
  assert.equal(res.materials[2][1], 20);
  assert.equal(res.materials[3][1], 50);
  assert.equal(res.materials[4][1], 10);

  const expired = makeCtx({}, async () => ({ ok: false, authExpired: true, raw: '', message: '登录失效', data: null }));
  const expRes = await queryAllBeastMaterials(expired.ctx);
  assert.equal(expRes.ok, false);
  assert.equal(expRes.authExpired, true);
  assert.equal(expired.getExpired(), '登录失效');
});

test('runFamilyBeastDonate 校验次数为0、启动门槛、总保留预算、真灵即停及授权中断', async () => {
  const zero = makeCtx({ familyBeastDonateLimit: 0 });
  const rZero = await runFamilyBeastDonate(zero.ctx, true);
  assert.equal(rZero.ok, true);
  assert.equal(rZero.totalCount, 0);
  assert.equal(zero.calls.length, 0);

  const below = makeCtx({ familyBeastStartThreshold: 100, familyBeastKeepCount: 0 }, async () => ({
    ok: true, raw: '', message: 'ok', data: { vt2292: 50 },
  }));
  const rBelow = await runFamilyBeastDonate(below.ctx, true);
  assert.equal(rBelow.ok, true);
  assert.equal(rBelow.totalCount, 0);
  assert.match(rBelow.summary, /未达供奉启动门槛/);

  // Normal donate with zhenling stop triggers 1 donation and immediately stops without sleep
  const donate = makeCtx({
    familyBeastStartThreshold: 10,
    familyBeastKeepCount: 10,
    familyBeastDonateLimit: 5,
    familyBeastZhenlingStop: true,
    familyBeastZhuqueCounts: '2,0,0,0',
  }, async (_realm, path) => {
    if (path === 'query') return { ok: true, raw: '', message: 'ok', data: { vt2292: 40 } };
    return {
      ok: true, raw: '', message: 'ok',
      data: { code: 1, pkg: [{ name: '经验', num: 100 }, { name: '仙币', num: 50 }, { name: '真灵', num: 1 }] },
    };
  });
  const rDonate = await runFamilyBeastDonate(donate.ctx, true);
  assert.equal(rDonate.ok, true);
  assert.equal(rDonate.totalCount, 1);
  assert.equal(rDonate.totalExp, 100);
  assert.equal(rDonate.totalCoin, 50);
  assert.equal(rDonate.totalZhenling, 1);
  assert.equal(donate.calls.length, 2);

  // Auth expired during donate stops immediately
  const authStop = makeCtx({
    familyBeastStartThreshold: 10,
    familyBeastKeepCount: 0,
    familyBeastDonateLimit: 3,
  }, async (_realm, path) => {
    if (path === 'query') return { ok: true, raw: '', message: 'ok', data: { vt2292: 30 } };
    return { ok: false, authExpired: true, raw: '', message: '过期', data: null };
  });
  const rExp = await runFamilyBeastDonate(authStop.ctx, true);
  assert.equal(rExp.ok, false);
  assert.equal(rExp.authExpired, true);
  assert.equal(authStop.getExpired(), '过期');
});
