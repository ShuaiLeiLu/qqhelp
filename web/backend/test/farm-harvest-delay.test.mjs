import assert from 'node:assert/strict';
import { deflateSync } from 'node:zlib';
import { test } from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, nativeOptionRangeError } from '../src/config.ts';
import { decodeDesktopPlantingSettings } from '../src/desktopPlantingImport.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';

const now = 1_800_000_000;
const ownerId = '90000000000000001';
const success = { ok: true, data: { ecode: 0 }, raw: '', message: 'ok' };
const unknown = { ok: false, data: null, raw: '', message: '无明确回包' };
const logged = () => {};
const mature = (fields) => ({ a: 101, b: 6, ...fields });

async function harvest(lands, options = {}, vipData = {}, scenario = {}) {
  const calls = [];
  const cgi = new Proxy({
    farmHarvest: async (place, ownerId) => {
      calls.push(['Harvest', { place, ownerId }]);
      return success;
    },
    farmHarvestVipLands: async () => {
      calls.push(['HarvestVIP', {}]);
      return success;
    },
    farmScarify: async (place) => {
      calls.push(['Scarify', { place }]);
      return success;
    },
    farmScarifyVipLand: async (id) => {
      calls.push(['ScarifyVIP', { id }]);
      return scenario.scarifyReplies?.shift() ?? success;
    },
  }, { get: (target, property) => target[property] ?? (async () => unknown) });
  const engine = scenario.engine ?? new FarmEngine();
  assert.equal(await engine.runCycle({
    uId: ownerId,
    qq: '1002',
    cgi,
    gamedata: { crop: (id) => id === 101 ? { matureSeconds: 3600, seedLand: 0 } : undefined },
    farm: { ...FARM_DEFAULTS, closeLoginSign: true, myHelp: false, noHarvest: true, ...options },
    global: { ...GLOBAL_DEFAULTS, safeMode: true },
    canManageVipLands: scenario.canManageVipLands,
    pluginOwnsOrdinaryLands: scenario.pluginOwnsOrdinaryLands,
    whiteList: new Set(),
    rawFarmIndex: { farmlandStatus: lands, ...vipData },
    rawTimeLands: [], rawFishList: [], rawMussel: null, rawHive: null, rawWish: null, rawEssence: null,
    friends: [], nowSec: () => now, log: logged, noteAction: logged, onAuthExpired: logged, onStrike: logged,
  }), scenario.keep ?? true);
  return calls;
}

test('导入原版延迟收获后按土地加成和成熟秒数，到期普通地只发一次逗号分隔的下标', async () => {
  const { farmOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({ NOHarvest: true, NOHarvestEdt: 2 })));
  const calls = await harvest([
    mature({ q: now - 2520, bitmap2: 8 }),
    mature({ q: now - 2519, bitmap2: 8 }),
    mature({ q: now - 3720 }),
    mature({ q: now - 3719 }),
    mature({}),
    mature({ a: 9999, q: now - 3720 }),
    mature({ b: 5, q: now - 3720 }),
  ], farmOptions);
  assert.deepEqual(calls, [['Harvest', { place: '0,2', ownerId }]]);
});

test('土地插件托管后普通地让给插件，桌面仍处理独立 VIP 区', async () => {
  const actions = await harvest([mature({}), { a: 101, b: 7 }], { noHarvest: false, openLand: true }, {
    user: { last_t: now + 60 }, newland: [{ cropId: 101, cropStatus: 6 }],
  }, { pluginOwnsOrdinaryLands: () => true });
  assert.deepEqual(actions, [['HarvestVIP', {}]]);
});

test('普通地先批量收获，VIP 只发一次独立请求且跳过等待', async () => {
  const calls = await harvest([
    mature({ vip: 1 }),
    mature({ q: now - 3500 }),
    mature({ isVip: true }),
    mature({ q: now - 5400 }),
  ]);
  assert.deepEqual(calls, [['Harvest', { place: '3', ownerId }], ['HarvestVIP', {}]]);
});

test('VIP 账号回包的任一 newland 成熟即可批量收获', async () => {
  const vipLand = { cropId: 103, cropStatus: '6' };
  const active = { last_t: String(now + 1) };
  const first = await harvest([], {}, { user: active, newland: [vipLand] });
  assert.deepEqual(first, [['HarvestVIP', {}]]);
  const expired = await harvest([], {}, { user: { last_t: now }, newland: [vipLand] });
  assert.deepEqual(expired, []);
  const later = await harvest([], {}, { user: active, newland: [{ ...vipLand, cropStatus: 5 }, vipLand, vipLand] });
  assert.deepEqual(later, [['HarvestVIP', {}]]);
});

test('普通地与 VIP 收获先走批量请求，随后按原始 VIP 槽号翻枯萎地', async () => {
  const withered = { cropId: 103, cropStatus: '7' };
  const calls = await harvest([mature({ vip: 1 }), mature({ b: 7, isVip: true })], { noHarvest: false }, {
    user: { last_t: now + 1 },
    newland: [null, withered, { cropId: 103, cropStatus: 6 }, { cropId: 0, cropStatus: 7 }, withered],
  });
  assert.deepEqual(calls, [['Harvest', { place: '0', ownerId }], ['HarvestVIP', {}], ['Scarify', { place: 1 }],
    ['ScarifyVIP', { id: 2 }], ['ScarifyVIP', { id: 5 }]]);
});

test('VIP 后台跳过繁忙槽和已失效快照，授权过期时不写后续地块', async () => {
  const engine = new FarmEngine();
  engine.busyVipSlots.add(2);
  const withered = { cropId: 103, cropStatus: 7 };
  const active = { user: { last_t: now + 1 }, newland: [withered, withered, withered] };
  assert.deepEqual(await harvest([], {}, active, { engine }), [['ScarifyVIP', { id: 1 }], ['ScarifyVIP', { id: 3 }]]);
  assert.deepEqual(await harvest([], {}, active, { engine, canManageVipLands: () => false }), []);
  assert.deepEqual(await harvest([], {}, { ...active, user: { last_t: now } }, { engine }), []);
  assert.deepEqual(await harvest([], {}, active, { engine, keep: false, scarifyReplies: [{ ...unknown, authExpired: true }] }),
    [['ScarifyVIP', { id: 1 }]]);
});

test('未启用延迟收获时，已成熟普通地无需种植时间或作物时长', async () => {
  const calls = await harvest([mature({ a: 9999 }), mature({ b: 5 }), mature({ q: now })], { noHarvest: false });
  assert.deepEqual(calls, [['Harvest', { place: '0,2', ownerId }]]);
});

test('首次运行默认关闭延迟，已编辑的分钟数只能取 1 至 2880 的整数', () => {
  assert.deepEqual([FARM_DEFAULTS.noHarvest, FARM_DEFAULTS.noHarvestMinutes], [false, 30]);
  for (const value of [0, 2881, 1.5, '30']) {
    assert.match(nativeOptionRangeError('farm', { noHarvestMinutes: value }, FARM_DEFAULTS), /1 至 2880/);
  }
  for (const value of [1, 2880]) {
    assert.equal(nativeOptionRangeError('farm', { noHarvestMinutes: value }, FARM_DEFAULTS), undefined);
  }
  assert.equal(nativeOptionRangeError('farm', { noHarvestMinutes: 0 }, { noHarvestMinutes: 0 }), undefined);
});
