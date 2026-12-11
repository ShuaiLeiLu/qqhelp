import assert from 'node:assert/strict';
import test from 'node:test';
import { CgiClient } from '../src/qq/cgi.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { applyDesktopMagicGreen, magicPoolGreenTargets } from '../src/workers/modules/magicPoolGreen.ts';

const field = (landId, cropId) => ({ landId, cropId, plantTime: 500 });
const land = [field(1, 7), field(2, 8), field(19, 11), field(5, 15), field(20, 16), field(3, 14), field(7, 7)];
const rawLand = land.map(({ landId, cropId, plantTime }) => ({ landid: landId, crop_id: cropId, plantTime }));

test('四类绿液开关按原地块顺序匹配种子编号', () => {
  assert.deepEqual(magicPoolGreenTargets(rawLand, { mpSpGreenExp: true }).map(({ landId }) => landId), [1, 7]);
  assert.deepEqual(magicPoolGreenTargets(rawLand, { mpSpGreenHp: true }).map(({ landId }) => landId), [2]);
  assert.deepEqual(magicPoolGreenTargets(rawLand, { mpSpGreenXl: true }).map(({ landId }) => landId), [19]);
  assert.deepEqual(magicPoolGreenTargets(rawLand, { mpSpGreenXuanYuan: true }).map(({ landId }) => landId), [5, 20]);
});

test('绿液按原版土地分类发包，库存以每笔确认回包为准', async () => {
  const calls = [];
  const results = [{ ecode: -12 }, { ecode: 0, vt2537: 0 }];
  const uses = [];
  const cgi = new CgiClient({ now: () => 100_000, gtk: () => '', async fetch(url, init) {
    const form = new URLSearchParams(init.body);
    calls.push([new URL(url).searchParams.get('act'), form.get('landid'), form.get('type'), form.get('landtype')]);
    assert.ok(results.length);
    return Response.json(results.shift());
  } });
  const attempts = new Map();
  const result = await applyDesktopMagicGreen({ cgi, targets: [land[0], land[2], land[3]], stock: 3, active: () => true, attempts,
    onUse: (plot, stock) => uses.push([plot.landId, stock]), });
  assert.deepEqual(result, { needsHome: true });
  assert.deepEqual(calls, [['2010009', '1', '2', '1'], ['2010009', '19', '2', '2']]);
  assert.deepEqual(uses, [[19, 0]]);
  assert.deepEqual([...attempts.keys()], [19]);
});

test('单地绿液结果不明时继续下一块，同一茬只提交一次', async () => {
  const calls = [];
  const timeout = { ok: false, data: { ecode: -10000 } };
  const context = { cgi: { async callNCOnce(name, fields) { calls.push([name, fields]); return timeout; } },
    targets: [land[3], land[4]], stock: 3, active: () => true, attempts: new Map(), onUse() { assert.fail('未确认使用'); } };
  assert.deepEqual(await applyDesktopMagicGreen(context), { needsHome: true });
  assert.deepEqual(calls, [
    ['NCMPUseTool', { landid: 5, type: 2, landtype: 1 }],
    ['NCMPUseTool', { landid: 20, type: 2, landtype: 2 }],
  ]);
  assert.deepEqual(await applyDesktopMagicGreen(context), { needsHome: false });
  assert.equal(calls.length, 2);
});

test('绿液确认码按原文比较，逐地记录实际消耗并保留剩余数量文本', async () => {
  const uses = [];
  const replies = [{ ecode: '00', vt2537: 0 }, { ecode: '-0', vt2537: 0 },
    { ecode: '0', vt2537: '4294967299' }, { ecode: 0, vt2537: '0002' }, { ecode: 0 }];
  const result = await applyDesktopMagicGreen({
    cgi: { async callNCOnce() { assert.ok(replies.length); return { ok: true, data: replies.shift() }; } },
    targets: land.slice(0, 5), stock: 7, active: () => true, attempts: new Map(),
    onUse: (plot, remaining, message) => uses.push([plot.landId, remaining, message]),
  });
  assert.deepEqual(result, { needsHome: true });
  assert.deepEqual(uses, [
    [19, 3, '在魔法池对第 [19] 块土地使用 神奇绿液--4294967292 剩余神奇绿液：4294967299'],
    [5, 2, '在魔法池对第 [5] 块土地使用 神奇绿液-1 剩余神奇绿液：0002'],
    [20, 0, '在魔法池对第 [20] 块土地使用 神奇绿液-2 剩余神奇绿液：'],
  ]);
});

test('工作器先播种并按地块顺序施用绿液，再回读绑定播种时间', async () => {
  const calls = [];
  const home = { ecode: 0, vt2537: 2, land: [
    { landid: 19, level: 1, crop_id: 0 }, { landid: 5, level: 1, crop_id: 8, plantTime: 10000 },
  ] };
  const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data } });
  let now = 10100;
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { autoMagicPool: true, mpOnlyBag: true, mpSpGreenHp: true },
    gamedata: { magicCrop: () => ({ name: '体力种子', growSeconds: 3600 }) },
    ranchAuthRevision: 1, session: { loggedIn: true, now: () => now * 1000 },
    status: { farm: { magicPool: {} } }, magicPoolHomeAppliedId: 0, magicPoolPlantRetryAt: 0,
    magicPoolHarvestAttempts: new Map(), magicPoolGreenAttempts: new Map(),
    magicPoolPendingPlants: new Set(), magicPoolPendingPurchases: new Set(),
    workGate: () => () => true, noteAction() {}, log() {},
    async readMagicPoolHome() {
      calls.push(['NCMPHome']);
      return { readId: 2, reply: ok({ ...home, land: [{ ...home.land[0], crop_id: 8, plantTime: 10099 }, home.land[1]] }) };
    },
    cgi: {
      async getMagicCrops() { calls.push(['NCMPCrop']); return ok({ crop: [{ crop_id: 8, seed_num: 1 }] }); },
      async callNCOnce(action, fields) {
        calls.push([action, fields]);
        return action === 'NCMPUseTool' ? ok({ vt2537: fields.landid === 19 ? 1 : 0 }) : ok();
      },
    },
  });
  worker.hydrateMagicPoolHome(home, 1);
  await worker.checkMagicPoolPlantClock(true);
  const expected = [
    ['NCMPCrop'], ['NCMPPlant', { landid: 19, crop_id: 8, type: 2 }],
    ['NCMPUseTool', { landid: 19, type: 2, landtype: 2 }],
    ['NCMPUseTool', { landid: 5, type: 2, landtype: 1 }], ['NCMPHome'],
  ];
  assert.deepEqual(calls, expected);
  assert.equal(worker.magicPoolGreenAttempts.get(19)?.plantTime, 10099);
  now += 5;
  await worker.checkMagicPoolPlantClock(true);
  assert.deepEqual(calls, expected);
});
