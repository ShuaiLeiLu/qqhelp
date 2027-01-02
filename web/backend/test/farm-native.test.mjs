import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS } from '../src/config.ts';
import {
  actFarmHelperPanel,
  actFarmNative,
  actLandPanel,
  actTimeFarm,
  actTimeYard,
  farmNativeExports,
  readFarmNative,
  readTimeFarmStatus,
  readTimeYard,
  runFarmNativeRound,
} from '../src/workers/modules/farmNative.ts';
import {
  COIN_FISH_WHITELIST,
  ESSENCE_EXCLUDED_SEED_IDS,
  matchTransportOrder,
  resetFarmRuntimeState,
} from '../src/workers/modules/farmNativeHelpers.ts';
import {
  CLASSIC_TIME_SEED_PLANS,
  computeTimeFarmNextWake,
  resetTimeRuntimeState,
  resolveTimeSeedPlan,
} from '../src/workers/modules/timeNativeHelpers.ts';

const NOW = 1_735_000_000;
const okReply = (data = {}) => ({ ok: true, raw: '', message: 'ok', data: { ecode: 0, ...data } });
const unknownReply = { ok: false, raw: '', message: '网络超时', data: null };

function makeCtx(accountId, handler, optionOverrides = {}) {
  const logs = [];
  let expiredMsg = '';
  const calls = [];
  const options = {
    ...FARM_DEFAULTS,
    activityEveningEnabled: false,
    activityRetryMinutes: 60,
    actPartConvMode: 'preset',
    actPartConvPrizeIds: [],
    actPartConvMaterialIds: [],
    activityScheduleHours: '6,16',
    ...optionOverrides,
  };
  const cgi = {
    async callShark(realm, path, params = {}) {
      calls.push(['callShark', realm, path, params]);
      return (await handler('callShark', path, params, realm)) ?? okReply();
    },
    async callNC(action, params = {}) {
      calls.push(['callNC', action, params]);
      return (await handler('callNC', action, params)) ?? okReply();
    },
    async callNCOnce(action, params = {}) {
      calls.push(['callNCOnce', action, params]);
      return (await handler('callNCOnce', action, params)) ?? okReply();
    },
    async getTimeSpace() {
      calls.push(['getTimeSpace']);
      return (await handler('getTimeSpace', 'getTimeSpace', {})) ?? okReply({ res: { farmlandstatus: [], userinfo: { timemoney: 0 } } });
    },
    async timeBatchHarvest() {
      calls.push(['timeBatchHarvest']);
      return (await handler('timeBatchHarvest', 'timeBatchHarvest', {})) ?? okReply({ res: { farmlandstatus: [] } });
    },
    async timeBatchDig() {
      calls.push(['timeBatchDig']);
      return (await handler('timeBatchDig', 'timeBatchDig', {})) ?? okReply({ res: { farmlandstatus: [] } });
    },
    async timePlant(landId, cropId) {
      calls.push(['timePlant', landId, cropId]);
      return (await handler('timePlant', 'timePlant', { landId, cropId })) ?? okReply();
    },
    async timeFertilize(landId, toolId) {
      calls.push(['timeFertilize', landId, toolId]);
      return (await handler('timeFertilize', 'timeFertilize', { landId, toolId })) ?? okReply();
    },
    async farmTimeYardHome() {
      calls.push(['farmTimeYardHome']);
      return (await handler('farmTimeYardHome', 'farmTimeYardHome', {})) ?? okReply({ silver: 1200, lv: 5, room: [], npc: [], xt: [], task: [] });
    },
    async farmTimeYardTaskHome() {
      calls.push(['farmTimeYardTaskHome']);
      return (await handler('farmTimeYardTaskHome', 'farmTimeYardTaskHome', {})) ?? okReply({ task: [] });
    },
    async farmTimeBadgeInfo() {
      calls.push(['farmTimeBadgeInfo']);
      return (await handler('farmTimeBadgeInfo', 'farmTimeBadgeInfo', {})) ?? okReply({ curfrmax: 500 });
    },
    async farmTimeOnceDraw() {
      calls.push(['farmTimeOnceDraw']);
      return (await handler('farmTimeOnceDraw', 'farmTimeOnceDraw', {})) ?? okReply();
    },
    async farmTimeExCrop(itemId) {
      calls.push(['farmTimeExCrop', itemId]);
      return (await handler('farmTimeExCrop', 'farmTimeExCrop', { itemId })) ?? okReply();
    },
    async farmTimeRoomMoney(roomId) {
      calls.push(['farmTimeRoomMoney', roomId]);
      return (await handler('farmTimeRoomMoney', 'farmTimeRoomMoney', { roomId })) ?? okReply({ add_silver: 300 });
    },
    async farmTimeTaskCommit(npcId, roomId) {
      calls.push(['farmTimeTaskCommit', npcId, roomId]);
      return (await handler('farmTimeTaskCommit', 'farmTimeTaskCommit', { npcId, roomId })) ?? okReply();
    },
    async farmTimeTaskCancel(npcId, roomId) {
      calls.push(['farmTimeTaskCancel', npcId, roomId]);
      return (await handler('farmTimeTaskCancel', 'farmTimeTaskCancel', { npcId, roomId })) ?? okReply();
    },
    async farmTimeStallList(stallId, itemId, type) {
      calls.push(['farmTimeStallList', stallId, itemId, type]);
      return (await handler('farmTimeStallList', 'farmTimeStallList', { stallId, itemId, type })) ?? okReply();
    },
    async farmTimeStallRemove(stallId) {
      calls.push(['farmTimeStallRemove', stallId]);
      return (await handler('farmTimeStallRemove', 'farmTimeStallRemove', { stallId })) ?? okReply();
    },
    async farmTimeStallCollect(stallId) {
      calls.push(['farmTimeStallCollect', stallId]);
      return (await handler('farmTimeStallCollect', 'farmTimeStallCollect', { stallId })) ?? okReply();
    },
    async farmTimeTalk(npcId, roomId) {
      calls.push(['farmTimeTalk', npcId, roomId]);
      return (await handler('farmTimeTalk', 'farmTimeTalk', { npcId, roomId })) ?? okReply();
    },
    async farmTimeNPCFavorGift(npcId, giftId) {
      calls.push(['farmTimeNPCFavorGift', npcId, giftId]);
      return (await handler('farmTimeNPCFavorGift', 'farmTimeNPCFavorGift', { npcId, giftId })) ?? okReply();
    },
  };
  const crops = [
    { id: 1, name: '白萝卜', level: 1, harvestNum: 1, matureSeconds: 3600, totalGrowSeconds: 3600 },
    { id: 501, name: '节气梅花', level: 10, harvestNum: 2, matureSeconds: 7200, totalGrowSeconds: 14400 },
    { id: 502, name: '节气竹笋', level: 12, harvestNum: 1, matureSeconds: 7200, totalGrowSeconds: 7200 },
    { id: 6085, name: '时光水稻', level: 1, harvestNum: 1, matureSeconds: 3600, totalGrowSeconds: 3600 },
    { id: 10001, name: '苹果', level: 1, harvestNum: 1, matureSeconds: 3600, totalGrowSeconds: 3600 },
  ];
  const gamedata = {
    crop: (id) => crops.find((c) => c.id === id),
    crops,
    cropShopTags: () => new Map(),
    hiveLevel: (lv) => (lv >= 1 && lv <= 5 ? { level: lv, workSeconds: 3600, restSeconds: 3600, couponCost: 1000 } : undefined),
    beeMaxLevel: () => 30,
    beeUpgradeCost: (lv) => lv * 10,
    timeGarden: { role: {}, product: { '701': { type: 2, name: '青花瓷' } } },
  };
  return {
    calls,
    logs,
    expired: () => expiredMsg,
    ctx: {
      accountId,
      uid: '800001',
      qq: '900001',
      cgi,
      gamedata,
      options,
      nowSeconds: () => NOW,
      active: () => true,
      log: (scope, msg) => logs.push([scope, msg]),
      onAuthExpired: (msg) => { expiredMsg = msg; },
    },
  };
}

test('farmNative 精确导出冻结 FarmNativeExports 全套门面且不包含重叠域', async () => {
  assert.deepEqual(Object.keys(farmNativeExports).sort(), [
    'actFarmHelperPanel',
    'actFarmNative',
    'actLandPanel',
    'actTimeFarm',
    'actTimeYard',
    'readFarmNative',
    'readTimeFarmStatus',
    'readTimeYard',
    'runFarmNativeRound',
  ]);
  const { ctx, calls } = makeCtx(901, async (kind, path) => {
    if (path === 'cgi_multipkg') return okReply({ item: [{ id: 105, num: 2 }] });
    if (path === 'cgi_farm_get_virtualtools') return okReply({ virtualtool: [{ id: 245, num: 3 }] });
    if (path === 'cgi_farm_buling') return okReply({ list: [{ itemtype: 3, itemId: 30, name: '有机肥', exnum: 10, limit: 1, bought: 0 }] });
  });
  resetFarmRuntimeState(901);
  const snap = await readFarmNative(ctx, 'farm_ext');
  assert.equal(snap.ok, true);
  assert.equal(snap.module, 'farm_ext');
  // Ensure no overlapping deepsea / storage_lock / ranch_family actions or deprecated open_packs/shop_stats
  const actionIds = snap.rows.map((r) => r.action?.actionId).filter(Boolean);
  assert.ok(actionIds.includes('package_scan'));
  assert.ok(actionIds.includes('package_open'));
  assert.ok(actionIds.includes('shop_refresh'));
  assert.ok(actionIds.includes('fish'));
  assert.ok(actionIds.includes('nutrient_claim'));
  assert.ok(actionIds.includes('immortal_offer'));
  assert.ok(actionIds.includes('vip_garden'));
  assert.ok(actionIds.includes('friend_scan'));
  assert.ok(!actionIds.includes('open_packs'));
  assert.ok(!actionIds.includes('shop_stats'));
  assert.ok(!calls.some(([, , p]) => String(p).includes('qt') || String(p).includes('submarine') || String(p).includes('ranch')));
});

test('种子精华 159 静态排除名单、运输机精细过滤、鱼塘 99999 补苗与包裹二次确认校验', async () => {
  assert.equal(ESSENCE_EXCLUDED_SEED_IDS.length, 159);
  assert.equal(COIN_FISH_WHITELIST.length, 20);
  assert.equal(matchTransportOrder(2, 1, [102], [1]), true);
  assert.equal(matchTransportOrder(2, 1, [1], [1]), false);
  assert.equal(matchTransportOrder(3, 2, [2], [2]), true);

  resetFarmRuntimeState(902);
  const { ctx, calls } = makeCtx(902, async (kind, path, params) => {
    if (path === 'cgi_multipkg' && params.act === 'index') return okReply({ item: [{ id: 105, num: 2 }, { id: 171, num: 1 }] });
    if (path === 'cgi_multipkg' && params.act === 'use') return okReply({ pkg: [] });
    if (path === 'cgi_farm_essence' && params.act === 'index') return okReply({ num: 100, list: [{ box: 1, cid: 0, plant_time: 0 }] });
    if (path === 'cgi_farm_seed_list') return { ok: true, raw: '', message: 'ok', data: [{ cId: 1, amount: 50, show: 0 }, { cId: 10001, amount: 5, show: 0 }] };
    if (path === 'cgi_farm_getallinfo') return okReply({ repertory: [{ cId: 1, harvestNumber: 10 }, { cId: 10001, harvestNumber: 5 }] });
    if (path === 'cgi_farm_seedhb' && params.act === 9) return okReply({ seedList: [{ id: 501, count: 2 }] });
    if (path === 'query' && params.act === 2280001) return okReply({ shop: [] });
    if (path === 'cgi_fish_index') return okReply({ lv: 5, fish: [{ index: 0, fid: 0 }] });
    if (path === 'act_ios_dingdan') return okReply({ bonus0: 1, dd0: [{ type: 25, id: 17, rep: 0, num: 2 }] });
    if (path === 'cgi_fish_plant') return okReply({ fid: 17 });
    if (path === 'cgi_pearl_mussles') return okReply({ level: 1, status: 0 });
  }, {
    funcSeedEssenceEnable: true,
    funcSeedEssenceKeep: 0,
    funcFishEnable: true,
    farmFunctionRules: { fish: { stockIds: [99999], pair: false, compositeMussel: false } },
  });

  // 1) package_open requires confirmed:true and latest scanned IDs
  const unconfirmed = await actFarmNative(ctx, 'farm_ext', 'package_open', { itemIds: [105], confirmed: false });
  assert.equal(unconfirmed.ok, false);
  const scan = await actFarmNative(ctx, 'farm_ext', 'package_scan', {});
  assert.equal(scan.ok, true);
  const badId = await actFarmNative(ctx, 'farm_ext', 'package_open', { itemIds: [999], confirmed: true });
  assert.equal(badId.ok, false);
  const opened = await actFarmNative(ctx, 'farm_ext', 'package_open', { itemIds: [105], confirmed: true });
  assert.equal(opened.ok, true);
  assert.equal(opened.actions, 1);

  // 2) seed_essence skips excluded ID=1 (in 159 list) and plants ID=10001
  const ess = await actFarmNative(ctx, 'farm_ext', 'seed_essence', {});
  assert.equal(ess.ok, true);
  assert.ok(calls.some(([, , p, params]) => p === 'cgi_farm_essence' && params.act === 'plant' && params.cid === 10001));
  assert.ok(!calls.some(([, , p, params]) => p === 'cgi_farm_essence' && params.act === 'plant' && params.cid === 1));

  // 3) fish 99999 sentinel plants missing order fish #17
  const fish = await actFarmNative(ctx, 'farm_ext', 'fish', {});
  assert.equal(fish.ok, true);
  assert.ok(calls.some(([, , p, params]) => p === 'cgi_fish_plant' && params.fid === 17));
});

test('四小仙 -10002 默认不删好友，仅显式勾选 xiaoxianDeleteFriend 时删除', async () => {
  for (const allowDelete of [false, true]) {
    resetFarmRuntimeState(903);
    const { ctx, calls } = makeCtx(903, async (_kind, path, params) => {
      if (path === 'cgi_farm_sx_get_money') return okReply({ money: 500 });
      if (path === 'cgi_farm_getFriendList') return { ok: true, raw: '', message: 'ok', data: [{ uin: '123456', uId: '888' }] };
      if (path === 'cgi_farm_sx_dedicate_list') return okReply({ validTime: NOW + 3600, id: 92001 });
      if (path === 'cgi_farm_sx_dedicate') return { ok: true, raw: '', message: 'not friend', data: { ecode: -10002 } };
      if (path === 'cgi_farm_friend' && params.act === 'del') return okReply();
    }, { xiaoxianEnable: true, xiaoxianDeleteFriend: allowDelete });

    const res = await actFarmNative(ctx, 'farm_ext', 'immortal_offer', {});
    assert.equal(res.ok, true);
    const deleted = calls.some(([, , p, params]) => p === 'cgi_farm_friend' && params.act === 'del' && params.fuin === '123456');
    assert.equal(deleted, allowDelete);
  }
});

test('INV-2 防重与写未知即停：普通地策略与 VIP 花园、土地面板并发串行，拒收拒铲生效且未知回包中止', async () => {
  resetFarmRuntimeState(904);
  const order = [];
  let releaseFirst;
  const gate = new Promise((r) => { releaseFirst = r; });
  let firstHome = true;

  const { ctx, calls } = makeCtx(904, async (_kind, path, params) => {
    if (path === 'cgi_farm_index') {
      order.push('land_home_start');
      if (firstHome) {
        firstHome = false;
        await gate;
      }
      order.push('land_home_end');
      return okReply({
        farmlandStatus: [
          { landid: 0, a: 10001, b: 6, j: 0 }, // refused harvest
          { landid: 1, a: 502, b: 7, j: 0 },   // refused dig
          { landid: 2, a: 0, b: 0, j: 0 },     // empty -> #1 -> 501
          { landid: 3, a: 0, b: 0, j: 0 },     // empty -> #2 -> 502 (unknown write stops here!)
        ],
      });
    }
    if (path === 'cgi_farm_getuserseed') return { ok: true, raw: '', message: 'ok', data: [{ cId: 501, amount: 2 }, { cId: 502, amount: 2 }] };
    if (path === 'cgi_farm_seedhb' && params.act === 9) return okReply({ seedList: [{ id: 501 }, { id: 502 }] });
    if (path === 'cgi_farm_plant' && params.act === 'planting') {
      order.push(`plant_${params.place}_${params.cId}`);
      if (params.place === 2) return unknownReply; // unknown write must stop plot 3!
      return okReply({ code: 1 });
    }
    if (path === 'query' && params.act === '2033006') {
      order.push('vip_garden_start');
      return okReply({ newland: [] });
    }
    if (path === 'cgi_vip_land') return okReply({ lv: 3, vcoin: 100, land: [], seedlist: [], toollist: [] });
  }, {
    landPlantRulesEnable: true,
    plantingRules: '3=#1|4=#2',
    landStrategy: { refuseHarvestIds: [10001], refuseDigIds: [502], gloveWeekdays: [], secondSeasonWeekdays: [] },
  });

  const p1 = actFarmNative(ctx, 'farm_ext', 'land_plant', {});
  const p2 = actFarmNative(ctx, 'farm_ext', 'vip_garden', {});
  await new Promise((r) => setTimeout(r, 10));
  // p2 must still be waiting behind p1 on the farm_land lock!
  assert.deepEqual(order, ['land_home_start']);
  releaseFirst();
  const [r1, r2] = await Promise.all([p1, p2]);
  assert.equal(r1.ok, false);
  assert.match(r1.summary, /未确认/);
  assert.equal(r2.ok, true);
  // Refused harvest (10001) and refused dig (502) were skipped; unknown write at place=2 prevented place=3
  assert.ok(!calls.some(([, , p, params]) => p === 'cgi_farm_plant' && (params.act === 'harvest' || params.act === 'scarify')));
  assert.ok(!order.includes('plant_3_502'));
  // vip_garden only started after land_plant finished
  assert.ok(order.indexOf('plant_2_501') < order.indexOf('vip_garden_start'));
});

test('INV-3 防重与写未知即停：时光 #1~#15 选种、节气 A/B/C 控分、偷种限额停止与未知回包中止', async () => {
  assert.equal(resolveTimeSeedPlan(1, [501, 502], {}, 6085), 501);
  assert.equal(resolveTimeSeedPlan(5, [501], {}, 6085, 0), CLASSIC_TIME_SEED_PLANS[5][0]);
  assert.equal(resolveTimeSeedPlan(12, [501], { '12': [9991] }, 6085), 9991);
  assert.equal(computeTimeFarmNextWake([{ a: 0, b: 0 }], NOW, 30), NOW + 60);

  resetTimeRuntimeState(905);
  const sequence = [];
  let releaseTime;
  const gate = new Promise((r) => { releaseTime = r; });

  const { ctx } = makeCtx(905, async (kind, path, params) => {
    if (path === 'cgi_farm_seedhb' && params.act === 9) {
      sequence.push('jq9');
      if (sequence.length === 1) await gate;
      return okReply({ seedList: [{ id: 501, count: 4 }, { id: 502, count: 2 }], score: 250, week: 1 });
    }
    if (kind === 'getTimeSpace') {
      sequence.push('time_home');
      return okReply({ res: { farmlandstatus: [{ landid: 1, a: 0, b: 0 }, { landid: 2, a: 0, b: 0 }], userinfo: { timemoney: 0 } } });
    }
    if (kind === 'timePlant') {
      sequence.push(`time_plant_${params.landId}_${params.cropId}`);
      if (params.landId === 1) return unknownReply; // unknown write stops land 2!
      return okReply();
    }
    if (path === 'cgi_farm_getFriendList') {
      sequence.push('steal_roster');
      return { ok: true, raw: '', message: 'ok', data: [{ uin: '1001', uId: '100101', name: '优先友' }, { uin: '1002', uId: '100202', name: '普通友' }] };
    }
    if (path === 'cgi_farm_index') {
      sequence.push(`steal_visit_${params.ownerId}`);
      return okReply({ farmlandStatus: [{ landid: 0, a: 501, b: 6, q: NOW - 70000 }] });
    }
    if (path.startsWith('cgi_farm_steal_v2')) {
      sequence.push(`steal_exec_${params.ownerId}`);
      return { ok: true, raw: '', message: '今日已达上限', data: [{ ecode: -1, direction: '今日偷取已达上限' }] };
    }
  }, {
    timePlantingRules: '1=#1|2=#2',
    jqStealEnable: true,
    jqStealFriends: '1001',
    jqStealOtherHour: 0,
  });

  const t1 = actTimeFarm(ctx, { action: 'harvest' });
  const t2 = actTimeFarm(ctx, { action: 'steal' });
  await new Promise((r) => setTimeout(r, 10));
  assert.deepEqual(sequence, ['jq9']);
  releaseTime();
  const [res1, res2] = await Promise.all([t1, t2]);
  assert.equal(res1.ok, false);
  assert.match(res1.summary, /未确认/);
  assert.ok(!sequence.includes('time_plant_2_502'));
  assert.equal(res2.ok, true);
  // Priority friend 100101 visited first; limit-exhausted reply stops visiting 100202
  assert.ok(sequence.includes('steal_exec_100101'));
  assert.ok(!sequence.includes('steal_visit_100202'));
  const status = readTimeFarmStatus(ctx);
  assert.equal(status.now, NOW);
  assert.match(status.steal.summary, /已达上限/);
});

test('actLandPanel / actFarmHelperPanel / readTimeYard / actTimeYard 契约与二次确认门禁', async () => {
  resetFarmRuntimeState(906);
  resetTimeRuntimeState(906);
  const { ctx } = makeCtx(906, async (kind, path) => {
    if (path === 'cgi_farm_index') return okReply({ farmlandStatus: [{ landid: 1, a: 10001, b: 3, q: NOW - 100 }] });
    if (path === 'cgi_farm_plant') return okReply({ code: 1 });
    if (path === 'cgi_farm_sx_list') return okReply({ list: [] });
  });

  const panelShow = await actLandPanel(ctx, { action: 'show' });
  assert.equal(panelShow.ok, true);
  assert.equal(panelShow.rows.length, 1);

  const badDig = await actLandPanel(ctx, { action: 'dig', land: 1, confirmed: false });
  assert.equal(badDig.ok, false);
  const goodDig = await actLandPanel(ctx, { action: 'dig', land: 1, confirmed: true });
  assert.equal(goodDig.ok, true);
  assert.equal(goodDig.actions, 1);

  const search = await actFarmHelperPanel(ctx, { view: 'search', input: '苹果' });
  assert.equal(search.ok, true);
  assert.deepEqual(search.rows, [{ id: 10001, name: '苹果' }]);

  const yard = await readTimeYard(ctx);
  assert.equal(yard.ok, true);
  assert.equal(yard.silver, 1200);
  const yardAct = await actTimeYard(ctx, { action: 'exCrop', itemId: 701 });
  assert.equal(yardAct.ok, true);

  // Full native round completes cleanly with zero errors
  const round = await runFarmNativeRound(ctx, 'scheduled');
  assert.equal(round.ok, true);
});

test('runNativeLandPlant 施肥走 cgi_farm_plant，跳过已施肥阶段且已知业务拒绝不中止循环', async () => {
  resetFarmRuntimeState(907);
  const { ctx, calls } = makeCtx(907, async (_kind, path, params) => {
    if (path === 'cgi_farm_index') {
      return okReply({
        farmlandStatus: [
          { landid: 0, a: 10001, b: 2, j: 0, o: 2 }, // stage 2 already fertilized -> skip
          { landid: 1, a: 10001, b: 2, j: 0, o: 0 }, // business rejection -> record cooldown, do NOT abort
          { landid: 2, a: 10001, b: 3, j: 0, o: 0 }, // succeeds via cgi_farm_plant
        ],
      });
    }
    if (path === 'cgi_farm_getuserseed') return { ok: true, raw: '', message: 'ok', data: [{ type: 3, tId: 1, amount: 10 }] };
    if (path === 'cgi_farm_seedhb' && params.act === 9) return okReply({ seedList: [] });
    if (path === 'cgi_farm_plant' && params.act === 'fertilize') {
      if (params.place === 1) return { ok: true, raw: '', message: '已施过肥', data: { code: 0, direction: '当前阶段已施过肥' } };
      return { ok: true, raw: '', message: 'ok', data: { code: 1, status: { o: 3 } } };
    }
  }, {
    landPlantRulesEnable: true,
    fertilizeMode: 'stage',
    farmLandFertilizeToolId: 1,
  });

  const first = await actFarmNative(ctx, 'farm_ext', 'land_plant', {});
  assert.equal(first.ok, true);
  assert.equal(first.actions, 1);
  assert.match(first.summary, /肥×1/);
  const fertCalls = calls.filter(([, , p, params]) => p === 'cgi_farm_plant' && params.act === 'fertilize');
  assert.deepEqual(fertCalls.map(([, , , p]) => p.place), [1, 2]);
  assert.ok(!calls.some(([, , p, params]) => p === 'cgi_farm_opt' && params.act === 'fertilize'));

  // Same round again -> both place 1 (cooldown recorded on rejection) and place 2 (fertilized) are skipped
  calls.length = 0;
  const second = await actFarmNative(ctx, 'farm_ext', 'land_plant', {});
  assert.equal(second.ok, true);
  assert.equal(second.actions, 0);
  assert.equal(calls.filter(([, , p, params]) => p === 'cgi_farm_plant' && params.act === 'fertilize').length, 0);
});
