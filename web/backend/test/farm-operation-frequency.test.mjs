import assert from 'node:assert/strict';
import test from 'node:test';
import { CgiClient } from '../src/qq/cgi.ts';
import { DailyExperienceLimits, EMPTY_EXPERIENCE_LIMITS, experienceDay } from '../src/workers/experience.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { FarmOperationFrequency } from '../src/workers/modules/farmOperationFrequency.ts';
import { RanchOperationFrequency } from '../src/workers/modules/ranchOperationFrequency.ts';

const now = 1_800_000_000;
const reply = (data = { ecode: 0 }) => ({ ok: true, raw: JSON.stringify(data), data, message: '' });

test('关闭频率提示时取新的操作基准，提示期间的回包不会触发下一次警告', () => {
  const frequency = new FarmOperationFrequency();
  const read = () => frequency.observe('GetMyFarm', reply(), {}, now, () => false);
  const start = now * 1000;
  read();
  frequency.timedRefresh(15, 0, start);
  for (let n = 0; n < 451; n++) read();
  frequency.timedRefresh(15, 0, start + 900_000);
  assert.deepEqual(frequency.showWarning(start + 960_000), { id: 1, operations: 451 });
  for (let n = 0; n < 451; n++) read();
  frequency.dismissWarning();
  read();
  frequency.timedRefresh(15, 0, start + 1_800_000);
  assert.equal(frequency.showWarning(start + 1_860_000), undefined);
  for (let n = 0; n < 451; n++) read();
  frequency.timedRefresh(15, 0, start + 2_700_000);
  assert.deepEqual(frequency.showWarning(start + 2_760_000), { id: 2, operations: 451 });
});

test('农场操作数保留原版的动作排除表和普通种植的上一次经验上限', () => {
  const frequency = new FarmOperationFrequency();
  const observe = (action, data, time = now) => frequency.observe(action, reply(data), {}, time, () => true);
  for (const action of ['SetOutPut', 'GetStorage', 'GetYTool', 'LockCrop', 'SaleSeed', 'SaleCrop', 'NCFullBag',
    'NCTimeExCrop', 'NCTimeDig', 'NCTimeDigAll', 'NCTimeOpenLand', 'NCTimeUpgradeCheck', 'NCAddFri',
    'NCQTLevelUpQT', 'NCMPHome', 'NCMPAddFood', 'NCMPPKHome', 'NCMPPKExchangeHome', 'NCMPCrop',
    'NCMPHero', 'NCMPMissionHome', 'NCMPTowerDig', 'NCXTHome']) observe(action);
  observe('Planting', [{ code: 1, exp: 3 }, { code: 1, exp: 0 }]);
  observe('Scarify');
  assert.equal(frequency.count, 0);
  observe('Planting', { '0.code': '1', '0.exp': '0', '1.code': 0, '1.exp': 10 });
  observe('Scarify');
  observe('PlantingVIP', { ecode: -10, exp: 9 });
  observe('PlantingVIP', { ecode: '0', exp: '4' });
  observe('Scarify');
  assert.equal(frequency.count, 3);
  observe('Planting', { code: 1, exp: 0 });
  observe('Scarify', undefined, now + 86_400);
  observe('GetMyFarm');
  frequency.observe('GetMyFarm', { ...reply(), authExpired: true }, {}, now + 86_400, () => true);
  frequency.observe('GetMyFarm', { ...reply(), freqCooldownUntil: 1 }, {}, now + 86_400, () => true);
  assert.equal(frequency.count, 4);
});

test('时光播种使用独立经验标记，商店限购作物不增加计数', () => {
  const frequency = new FarmOperationFrequency();
  const hasCrop = (id) => id === 42;
  frequency.observe('NCCheckTimeSeed', reply({ ecode: 0, shop: [
    { itemtype: 1, itemid: 42 }, { itemtype: 2, itemid: 43 }, { itemtype: 1, itemid: 44 },
  ] }), {}, now, hasCrop);
  const plant = (cropid, data = { ecode: 0, res: { tmpexp: 0 } }) =>
    frequency.observe('NCTimePlant', reply(data), { cropid }, now, hasCrop);
  plant(43);
  plant(42);
  assert.equal(frequency.count, 1);
  plant(44);
  plant(43, { ecode: 0, res: { tmpexp: 3 } });
  plant(43);
  assert.equal(frequency.count, 3);
});

test('农场助手的当日刷满标记在普通播种获得经验和重启后仍有效', () => {
  const day = experienceDay(now);
  let saved = EMPTY_EXPERIENCE_LIMITS;
  const storage = { owner: () => '300001', load: () => saved, save: (state) => { saved = state; } };
  const limits = new DailyExperienceLimits(storage);
  const frequency = new FarmOperationFrequency(limits);
  limits.set('farmHelper', day, true);
  frequency.observe('Planting', reply({ code: 1, exp: 0 }), {}, now, () => true);
  assert.equal(limits.isFull('ordinaryFarm', day), true);
  frequency.observe('Planting', reply({ code: 1, exp: 2 }), {}, now, () => true);
  assert.equal(limits.isFull('ordinaryFarm', day), false);
  const restarted = new DailyExperienceLimits(storage);
  assert.equal(restarted.isFull('farmHelper', day), true);
  assert.equal(restarted.isFull('farmHelper', experienceDay(now + 86_400)), false);
});

test('农牧上限标记随账号和游戏日恢复，清零操作次数保留当天上限', () => {
  const day = experienceDay(now);
  let uid = '300001';
  let saved = EMPTY_EXPERIENCE_LIMITS;
  let saves = 0;
  const storage = {
    owner: () => uid, load: () => saved, save: (state) => { saved = state; saves++; },
  };
  const limits = new DailyExperienceLimits(storage);
  const farm = new FarmOperationFrequency(limits);
  const ranch = new RanchOperationFrequency(limits);
  const observeFarm = (action, data, time = now) => farm.observe(action, reply(data), {}, time, () => false);
  observeFarm('Planting', { code: 1, exp: 0 });
  observeFarm('NCTimePlant', { ecode: -100, direction: '土地上有作物' });
  ranch.observe('BuyAnimal', reply({ errorCode: 0, addExp: 0 }), now);
  farm.reset();
  ranch.reset();
  observeFarm('Scarify');
  ranch.observe('MCAnimalDonate', reply(), now);
  assert.deepEqual([farm.count, ranch.count, saves], [1, 1, 3]);

  const restarted = new DailyExperienceLimits(storage);
  const engine = new FarmEngine(restarted);
  assert.equal(engine.plantingExperienceFull(day), true);
  assert.equal(restarted.isFull('timeFarm', day), true);
  assert.equal(restarted.isFull('ranch', day), true);
  assert.equal(engine.plantingExperienceFull(experienceDay(now + 86_400)), false);
  uid = '300002';
  assert.equal(restarted.isFull('ranch', day), false);
  uid = '300001';
  restarted.clear(day, 'ordinaryFarm', 'timeFarm');
  assert.equal(engine.plantingExperienceFull(day), false);
  assert.equal(restarted.isFull('timeFarm', day), false);
  assert.equal(restarted.isFull('ranch', day), true);
  assert.equal(saves, 4);
});

test('CGI 只观察当前会话的原版农场回包，兼容旧的直接请求入口', async () => {
  let revision = 1;
  let result = Promise.resolve(Response.json({ ecode: 0 }));
  const observed = [];
  const cgi = new CgiClient({
    now: () => now * 1000, gtk: () => '', fetch: () => result.then((response) => response.clone()),
  }, '', {
    ranchSessionRevision: () => revision,
    onFarmNativeReply: (action, _reply, params) => observed.push([action, params]),
  });
  cgi.setPacing(false);
  await cgi.getFarmIndex();
  await cgi.farmGetFriendIndex('300001', '100001');
  await cgi.getUserCrop();
  await cgi.seedList();
  await cgi.timePlant(2, 42);
  await cgi.callShark('nc', 'cgi_farm_index?mod=user&act=run&wd=0', {});
  await cgi.callMC('GetMyPasture');
  const inFlight = Promise.withResolvers();
  result = inFlight.promise;
  const previous = cgi.getFarmIndex();
  revision++;
  inFlight.resolve(Response.json({ ecode: 0 }));
  await previous;
  assert.deepEqual(observed.map(([action]) => action), ['GetMyFarm', 'GetMyFarm', 'GetStorage', 'GetBag', 'NCTimePlant']);
  assert.deepEqual(observed.at(-1)?.[1], { landid: 2, cropid: 42 });
});
