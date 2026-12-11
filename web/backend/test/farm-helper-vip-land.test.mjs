import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS } from '../src/config.ts';
import { parseTimeCropIds } from '../src/qq/gamedata.ts';
import {
  EMPTY_FARM_HELPER_VIP_STATE, farmHelperVipRule, legacyFarmHelperVipRule, runFarmHelperVipRound,
} from '../src/workers/modules/farmHelperVipLand.ts';

const ok = (data) => ({ ok: true, data, raw: '', message: '成功' });
const seed = (cId, amount, harvestNumber = 0) => ({ cId, amount, harvestNumber });
const tool = (tId, amount) => ({ tId, amount, type: 3 });
const land = (lanid, cropId = 0, cropStatus = 0, extra = {}) => ({ lanid, cropId, cropStatus, ...extra });
const write = (act, fields) => ['nc', 'exchange', { act, ...fields }];
const plant = (landid, crop_id) => write('2033002', { landid, crop_id });
const fertilize = (id, toolid) => write('2033008', { id, toolid });
const buy = (cId) => ['ncf', 'cgi_farm_buyseed', { act: 'buySeed', cId, number: 1 }];

function fixture({ plots, bag = [], writeReply, timeCropIds, seasonal = [], advanced = [], cropGrowth } = {}) {
  const calls = [];
  let uid = 'farm-owner';
  let now = 120_000;
  let active = true;
  let saved = EMPTY_FARM_HELPER_VIP_STATE;
  const ctx = {
    now: () => now, cropGrowth: cropGrowth ?? (() => undefined), timeCropIds, active: () => active,
    load: () => structuredClone(saved), save: (data) => { saved = structuredClone(data); }, onAction: () => {},
    call: async (channel, path, fields) => {
      calls.push([channel, path, fields]);
      if (path === 'cgi_farm_getuserseed') return ok(bag);
      if (path === 'query') return ok({ ecode: 0, newland: plots });
      if (path === 'cgi_farm_seedhb') return ok(fields.act === 9
        ? { ecode: 0, seedList: seasonal } : { ecode: 0, advanceSeedList: advanced });
      return writeReply?.(path, fields, () => { active = false; })
        ?? ok(path === 'cgi_farm_buyseed' ? { ecode: 0 } : { code: 1 });
    },
  };
  return {
    calls, writes: () => calls.filter(([, path]) => path === 'exchange' || path === 'cgi_farm_buyseed'),
    run: (rule) => runFarmHelperVipRound(farmHelperVipRule(rule), { uid, ...ctx }),
    advance: (seconds) => { now += seconds; }, switchAccount: () => { uid = 'other-owner'; },
    saved: () => saved,
  };
}

test('VIP 按规则和种子组顺序选库存，补买只读首项直接编号，使用 lanid', async () => {
  const f = fixture({
    plots: [land(2), land(6), land(1), land(4), land(7), land(9), land(10), land(11), land(12), land(13), land(14, 1, 6)],
    bag: [seed(305, 2), seed(2, 1), seed(8, 1, 9), seed(24, 1), seed(25, 1), seed(26, 1),
      seed(6236, 1), seed(6112, 1), seed(7001, 1), seed(7099, 1), seed(100, 1), seed(999, 1)],
    timeCropIds: [6236, 6112],
    seasonal: [{ id: 24, count: 4 }, { id: 25, count: 1 }, { id: 26, count: 1 }],
    advanced: [{ id: 7099 }, { id: 7001 }, { id: 7099 }],
  });
  const r = await f.run({
    vip_plant: ['1-2=8,#3', '2=#3；8', '4=#6,445', '6=#3', '7=#2', '9=#1', '10=999',
      '11=#8', '12=#5,40000', '13=40001,40002'],
    farm_buy_seed: true,
  });
  assert.equal(r.actions, 11);
  assert.deepEqual(f.writes(), [
    plant(2, 2), plant(6, 8), plant(1, 100), plant(4, 7099), plant(7, 24), plant(9, 6236),
    plant(10, 999), plant(11, 305), plant(12, 305), buy(40001), plant(13, 40001),
  ]);
  assert.deepEqual(f.calls.slice(0, 4), [
    ['ncf', 'cgi_farm_getuserseed', { mod: 'repertory', act: 'getUserSeed' }],
    ['nc', 'cgi_farm_seedhb', { act: 9 }], ['nc', 'cgi_farm_seedhb', { act: 17 }],
    ['nc', 'query', { act: '2033006' }],
  ]);
});

test('VIP 补买跳过首项是空种子组的规则，并在购买回包丢失时结束本轮', async () => {
  const f = fixture({
    plots: [land(1), land(2), land(3)],
    writeReply: (path) => path === 'cgi_farm_buyseed' ? { ok: false, data: null, raw: '', message: '读取超时' } : undefined,
  });
  const r = await f.run({ vip_plant: ['1=#3,8', '2-3=9,8'], farm_buy_seed: true });
  assert.deepEqual(f.writes(), [buy(9)]);
  assert.equal(r.ok, false);
  assert.match(r.summary, /V2补买种子未确认/);
  assert.equal(r.actions, 0);
});

test('VIP 阶段规则命中时屏蔽收获前规则，按秒数边界与本季阶段记号施肥', async () => {
  const f = fixture({
    plots: [land(1, 8, 4, { plantTime: 120_000 }), land(2, 8, 4, { plantTime: 120_000 }),
      land(3, 8, 3, { plantTime: 120_000, harvestTimes: 1 }), land(4, 8, 3, { plantTime: 120_000 })],
    bag: [tool(2, 2), tool(3, 1), tool(7, 5)], cropGrowth: () => [0, 9100, 18_000],
    writeReply: (path, fields) => path === 'exchange' && fields.id === 3 ? ok({ code: 0, direction: '该土地已经施过肥' }) : undefined,
  });
  const rule = {
    vip_fertilize: ['1:1:5=7', '1:1:5=2', '2：1：5=30'],
    vip_preharvest_fertilize: ['1,2:1:7', '3:2=3', '4:1=3', '4:1=7'],
  };
  assert.equal((await f.run(rule)).actions, 1);
  assert.deepEqual(f.writes(), [fertilize(3, 3), fertilize(4, 3)]);
  assert.deepEqual(f.saved().preharvest, { 3: '3:2:3:2=3', 4: '4:1:4:1=3' });
  f.advance(100);
  const start = f.writes().length;
  await f.run(rule);
  assert.deepEqual(f.writes().slice(start), [fertilize(1, 2), fertilize(4, 7)]);
  assert.equal(f.saved().stage[1], '1:1:5');
  assert.equal(f.saved().stage[2], undefined);
});

test('VIP 收获延时按地块保存，铲除和葡萄藤分支独立，拒绝与手套设置生效', async () => {
  const f = fixture({ plots: [land(1, 8, 6), land(2, 8, 7), land(3, 1, 6)] });
  const delayed = { harvest_delay: 20, scarify_refuse: true };
  assert.equal((await f.run(delayed)).nextWake, 120_020);
  assert.deepEqual(f.writes(), []);
  assert.deepEqual(f.saved().harvest, { 1: 120_020 });
  f.advance(19);
  assert.equal((await f.run(delayed)).actions, 0);
  f.advance(1);
  assert.equal((await f.run(delayed)).actions, 1);
  assert.deepEqual(f.writes(), [write('2033004', { index: 1 })]);
  assert.deepEqual(f.saved().harvest, {});
  await f.run({ harvest_delay: 20, harvest_refuse: true });
  await f.run({ harvest_delay: 20, farm_use_goldglove: true, scarify_refuse: true });
  assert.deepEqual(f.writes().slice(1), [write('2033005', { id: 2 }), write('2033004', { index: 1 })]);
});

test('VIP 延时缓存隔离账号，施肥错规则和失效授权不触发后续写入', async () => {
  const f = fixture({
    plots: [land(2, 8, 6), land(3)],
    bag: [seed(10, 1)], writeReply: () => ({ ok: false, authExpired: true, data: { ecode: -10004 }, message: '授权失效' }),
  });
  assert.equal((await f.run({ vip_fertilize: ['2:1:4=999'] })).ok, false);
  assert.deepEqual(f.calls, []);
  await f.run({ harvest_delay: 15 });
  f.advance(15);
  f.switchAccount();
  await f.run({ harvest_delay: 15 });
  assert.deepEqual(f.saved().harvest, { 2: 120_030 });
  const r = await f.run({ vip_plant: ['3=10'] });
  assert.equal(r.authExpired, true);
  assert.deepEqual(f.writes(), [write('2033004', { index: 2 })]);
});

test('VIP 网页既有规则支持分号分隔多条，时光组优先读取仓库配置', async () => {
  const rule = legacyFarmHelperVipRule({
    ...FARM_DEFAULTS, vipLandPlantRules: '1=#1；8；2=10', fertilizeVipPreHarvestRules: '1:1=32 | 2:1=33',
  });
  assert.deepEqual(rule.plant, ['1=#1；8', '2=10']);
  assert.deepEqual(rule.preharvest, ['1:1=32', '2:1=33']);
  assert.equal(rule.buySeed, false);
  assert.deepEqual(parseTimeCropIds('\uFEFF{"SystemConfig":{"SystemList":[{"module":"warehouse","timeCropIds":[6236,6112]}]}}'), [6236, 6112]);
  assert.equal(farmHelperVipRule({ farm_enable: false }), undefined);
});
