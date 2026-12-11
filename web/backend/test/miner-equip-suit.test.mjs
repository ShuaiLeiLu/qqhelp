import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS } from '../src/config.ts';
import {
  buildMinerEquipSets,
  fmtMinerEquip,
  formatMinerPlanIds,
  getMinerEquipName,
  parseExcludeQualities,
  parseIgnoreIdx,
  syncAndBuildMinerEquipSets,
} from '../src/workers/modules/minerEquipSuit.ts';

function makeEquip(overrides) {
  return { id: 600, idx: 1, type: 0, quality: 6, jiejinglv: 1, star: 1, lv: 1, ...overrides };
}

test('矿工装备名称、品质过滤与忽略序号解析正确', () => {
  assert.equal(getMinerEquipName(600), '神话矿工帽');
  assert.equal(getMinerEquipName(507), '传说矿工手套');
  assert.equal(getMinerEquipName(999), '未知装备(999)');
  assert.deepEqual(parseExcludeQualities(['优质', '6', '2', '99']), [2, 6]);
  assert.deepEqual(parseIgnoreIdx('10, 20 30'), [10, 20, 30]);
  const text = fmtMinerEquip({ id: 600, idx: 7, type: 0, quality: 6, jiejinglv: 4, star: 25, lv: 100 });
  assert.match(text, /神话矿工帽.*满级,满星,满阶/);
});

test('buildMinerEquipSets 按阶>星>级>品质择优组套并尊重排除与上限', () => {
  const equips = [
    // Slot 0: idx 101 stronger than idx 102; idx 103 ignored; idx 104 excluded quality 2
    makeEquip({ idx: 101, type: 0, quality: 6, jiejinglv: 3, star: 10, lv: 50 }),
    makeEquip({ idx: 102, type: 0, quality: 5, jiejinglv: 2, star: 20, lv: 90 }),
    makeEquip({ idx: 103, type: 0, quality: 6, jiejinglv: 4, star: 25, lv: 100 }),
    makeEquip({ idx: 104, type: 0, quality: 2, jiejinglv: 4, star: 25, lv: 100 }),
    // Complete remaining 7 slots for set 1
    ...[1, 2, 3, 4, 5, 6, 7].map((t) => makeEquip({ idx: 200 + t, type: t, quality: 5, jiejinglv: 2 })),
  ];
  const { plans, poolCount, unusedCount } = buildMinerEquipSets(equips, {
    setCount: 2,
    ignoreIdx: [103],
    excludeQualities: [2],
  });
  assert.equal(poolCount, 9);
  assert.equal(plans.length, 2);
  assert.equal(plans[0].complete, true);
  assert.equal(plans[0].parts[0].idx, 101);
  assert.equal(plans[1].complete, false);
  assert.equal(plans[1].parts[0].idx, 102);
  assert.equal(unusedCount, 0);
  assert.equal(formatMinerPlanIds(plans), '101,201,202,203,204,205,206,207;102,-1,-1,-1,-1,-1,-1,-1');
});

test('syncAndBuildMinerEquipSets 覆盖正常同步、业务拒绝与授权过期', async () => {
  const baseCtx = (reply) => {
    let expired = null;
    const ctx = {
      uId: 'u1',
      qq: '100001',
      farm: { ...FARM_DEFAULTS, mineEquipSuitCount: 1, mineEquipIgnoreIdx: '', mineEquipExcludeQualities: [] },
      cgi: { async callShark() { return reply; } },
      log() {},
      noteAction() {},
      onAuthExpired: (msg) => { expired = msg; },
    };
    return { ctx, getExpired: () => expired };
  };

  const ok = baseCtx({
    ok: true, raw: '', message: 'ok',
    data: { code: 1, miner: [{ id: 1 }], equipList: [makeEquip({ idx: 11, type: 0 })] },
  });
  const rOk = await syncAndBuildMinerEquipSets(ok.ctx);
  assert.equal(rOk.ok, true);
  assert.equal(rOk.equipCount, 1);
  assert.equal(rOk.minerCount, 1);
  assert.equal(rOk.plans.length, 1);

  const refused = baseCtx({ ok: true, raw: '', message: 'err', data: { code: 0 } });
  const rRef = await syncAndBuildMinerEquipSets(refused.ctx);
  assert.equal(rRef.ok, false);
  assert.match(rRef.summary, /同步失败/);

  const exp = baseCtx({ ok: false, authExpired: true, raw: '', message: '授权失效', data: null });
  const rExp = await syncAndBuildMinerEquipSets(exp.ctx);
  assert.equal(rExp.ok, false);
  assert.equal(rExp.authExpired, true);
  assert.equal(exp.getExpired(), '授权失效');
});
