import assert from 'node:assert/strict';
import test from 'node:test';
import { GameData } from '../src/qq/gamedata.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { openDesktopMagicLands, upgradeDesktopMagicLands } from '../src/workers/modules/magicPoolLandDevelopment.ts';

const catalog = new GameData();
await catalog.refresh();
const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data } });
const refused = { ok: false, data: { ecode: -1 } };
const unknown = { ok: false, data: null };
const slots = count => Array.from({ length: count }, (_, index) => ({ landid: index + 1, level: 0, crop_id: 0 }));
const open = id => ['NCMPOpenLand', { id, type: 1 }];
const upgrade = type => ['NCPMUpgradeLand', { type }];

function fixture(coupon, replies) {
  const calls = [];
  const messages = [];
  const ctx = {
    active: () => true, coupon: () => BigInt(coupon ?? 0), catalog,
    onAction: (_, message) => messages.push(message), attempted: new Set(),
    cgi: {
      async callNCOnce(action, fields) {
        calls.push([action, fields]);
        assert.ok(replies.length, `Unexpected write ${action}`);
        return replies.shift();
      },
    },
  };
  return { ctx, calls, messages };
}

test('祭坛低阶按原版目录开地，每块独立检查当前钱包余额', async () => {
  assert.deepEqual([1, 4, 9, 14].map(level => catalog.magicPoolLandCount(level)), [2, 8, 18, 18]);
  const state = fixture(30000, [ok(), ok(), ok({ ecode: 0.5 })]);
  assert.deepEqual(await openDesktopMagicLands(state.ctx, ok({ level: 4, land: slots(5) })), { opened: true });
  assert.deepEqual(state.calls, [open(6), open(7), open(8)]);
  assert.deepEqual(state.messages, [
    '魔法池开[6]号地成功 点券-20000', '魔法池开[7]号地成功 点券-25000', '魔法池开[8]号地成功 点券-30000',
  ]);

  const capped = fixture(999999, []);
  await openDesktopMagicLands(capped.ctx, ok({ level: 14, land: slots(18) }));
  assert.deepEqual(capped.calls, []);
});

test('15 级祭坛补开至 36 块，35 和 36 号仍发送原版固定 type=1', async () => {
  const state = fixture(392000n, [ok(), ok()]);
  assert.deepEqual(await openDesktopMagicLands(state.ctx, ok({ level: 15, land: slots(34) })), { opened: true });
  assert.deepEqual(state.calls, [open(35), open(36)]);
  assert.deepEqual([...state.ctx.attempted], [35, 36]);
});

test('开垦拒绝及未知结果后都检查后续编号，重入中不重复已确认或待确认的地块', async () => {
  const current = ok({ level: 4, land: slots(5) });
  const state = fixture(30000, [refused, unknown, ok(), ok()]);
  assert.deepEqual(await openDesktopMagicLands(state.ctx, current), { opened: true });
  assert.deepEqual(state.calls, [open(6), open(7), open(8)]);
  assert.deepEqual([...state.ctx.attempted], [7, 8]);
  assert.deepEqual(await openDesktopMagicLands(state.ctx, current), { opened: true });
  assert.deepEqual(state.calls, [open(6), open(7), open(8), open(6)]);
});

test('两组土地升级沿用同一首页材料，第二组被拒后仍检查第一组', async () => {
  const current = ok({ level: 9, land: slots(18), landlevel: 18, landlevel2: 36, vt2464: 1300, vt2173: 150, vt2174: 50 });
  for (const reply of [ok(), ok({ ecode: 0.5 }), ok({ ecode: '00' }), ok({ ecode: '-0' }), refused, unknown]) {
    const state = fixture(undefined, [reply, ok()]);
    assert.equal(await upgradeDesktopMagicLands(state.ctx, current), current);
    assert.deepEqual(state.calls, [upgrade(2), upgrade(1)]);
    assert.deepEqual(state.messages, Array(reply.data?.ecode === 0 || reply.data?.ecode === 0.5 ? 2 : 1).fill('魔法土地升级成功'));
  }
});

test('魔瓶与两档精华按等级段判定，达到 54 槽即结束', async () => {
  for (const [level, material] of [
    [0, { vt2464: 100 }],
    [17, { vt2464: 270 }],
    [18, { vt2464: 300, vt2173: 50 }],
    [35, { vt2464: 810, vt2173: 900 }],
    [36, { vt2464: 1000, vt2173: 100, vt2174: 50 }],
    [53, { vt2464: 4500, vt2173: 1800, vt2174: 900 }],
    [54, { vt2464: 9999, vt2173: 9999, vt2174: 9999 }],
  ]) {
    const current = ok({ level: 15, land: slots(36), landlevel: 54, landlevel2: level, ...material });
    const state = fixture(undefined, level < 54 ? [unknown] : []);
    await upgradeDesktopMagicLands(state.ctx, current);
    assert.deepEqual(state.calls, level < 54 ? [upgrade(2)] : []);
  }
});

test('确认开地后先走本轮土地处理，再完整重读首页，同一快照不重复开地', async () => {
  const calls = [];
  const now = Date.parse('2026-12-07T12:00:00+08:00') / 1000;
  const home = () => ({ ecode: 0, level: 15, land: slots(34), show: [], teamshow: [] });
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { autoMagicPool: true, mpOpenLand: true }, gamedata: catalog,
    ranchAuthRevision: 1, magicPoolHomeReadId: 0, magicPoolHomeAppliedId: 0,
    session: { loggedIn: true, now: () => now * 1000 }, lastRawFarm: { user: { coupon: '$5fb40' } },
    status: { farm: { magicPool: {} } }, magicPoolPendingPlants: new Set(), noteAction() {}, log() {},
    async checkMagicPoolLandClock() { return false; },
    async checkMagicPoolPlantClock() { calls.push(['土地处理']); },
    cgi: {
      async callNC(action) { calls.push([action]); return ok({ rankaward: 1, dayGiftStamp: now, hero: [] }); },
      async getMagicCrops() { calls.push(['NCMPCrop']); return ok({ crop: [] }); },
      async getMagicLand() { calls.push(['NCMPHome']); return ok(home()); },
      async callNCOnce(action, fields) { calls.push([action, fields]); return ok(); },
    },
  });
  const active = () => true;
  const read = await worker.readMagicPoolHome(active);
  worker.hydrateMagicPoolHome(read.reply.data, read.readId);
  assert.equal(await worker.runMagicPoolHomeWork(read.reply.data, worker.farm, active), true);
  const overview = [['NCMPXYHome'], ['NCMPHome'], ['NCMPMissionHome'], ['NCMPHero'], ['NCMPCrop'], ['NCMPPKHome'], ['NCMPHistory']];
  assert.deepEqual(calls, [...overview, open(35), open(36), ['土地处理'], ...overview, ['土地处理']]);
});
