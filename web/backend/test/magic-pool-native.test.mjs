import assert from 'node:assert/strict';
import test from 'node:test';
import { readFileSync } from 'node:fs';
import { FARM_DEFAULTS } from '../src/config.ts';
import { withMagicEquipment, withStorageWorkLock } from '../src/workers/nativeLocks.ts';
import {
  exchangeDesktopDeepSeaShop,
  runSubmarineAutoRound,
  runSubmarineSkillOp,
} from '../src/workers/modules/deepSea.ts';
import { equipGuardOne, guardPanelSnapshot } from '../src/workers/modules/guardEquip.ts';
import { embedHeroGems } from '../src/workers/modules/gemSynth.ts';
import { equipLingbaoOne, unequipLingbaoOne } from '../src/workers/modules/lingbao.ts';
import { runMagicGemVault } from '../src/workers/modules/magicPoolGemVault.ts';
import { runMagicXingju } from '../src/workers/modules/magicPoolXingju.ts';
import { runMagicDragonGate } from '../src/workers/modules/magicPoolDragonGate.ts';
import { runMagicZxz } from '../src/workers/modules/magicPoolZxz.ts';
import {
  actDreamArenaPanel,
  actMagicNative,
  actStorageLock,
  readFamilyTech,
  readLingbaoPanel,
  readMagicNative,
  runMagicNativeRound,
} from '../src/workers/modules/magicPoolNative.ts';
import { readStorageLockSnapshot, runStorageFruitLock } from '../src/workers/modules/storageLock.ts';

function deferred() {
  let resolve;
  const promise = new Promise((r) => { resolve = r; });
  return { promise, resolve };
}

function makeClaims() {
  const claimedKeys = new Set();
  const calls = [];
  return {
    claimedKeys,
    calls,
    claims: {
      async execute(rewardKey, read, claim) {
        calls.push(rewardKey);
        if (claimedKeys.has(rewardKey)) {
          return { ok: true, actions: 0, summary: '已领取（共享账本去重）' };
        }
        const state = await read();
        if (state === 'claimed') {
          claimedKeys.add(rewardKey);
          return { ok: true, actions: 0, summary: '已领取' };
        }
        const res = await claim();
        if (res.ok && res.actions > 0) claimedKeys.add(rewardKey);
        return res;
      },
    },
  };
}

function makeMagicCtx(farmOverrides = {}, callSharkImpl = async () => ({ ok: true, raw: '', message: 'ok', data: { ecode: 0, code: 1 } })) {
  const calls = [];
  const logs = [];
  const { claims, claimedKeys } = makeClaims();
  const cgi = {
    async callShark(realm, path, params) {
      calls.push([realm, path, params]);
      return callSharkImpl(realm, path, params);
    },
  };
  const ctx = {
    accountId: 77,
    uid: '77001',
    qq: '100077',
    cgi,
    gamedata: {},
    options: {
      ...FARM_DEFAULTS,
      activityEveningEnabled: false,
      activityRetryMinutes: 60,
      actPartConvMode: 'preset',
      actPartConvPrizeIds: [],
      actPartConvMaterialIds: [],
      activityScheduleHours: '6,16',
      ...farmOverrides,
    },
    claims,
    nowSeconds: () => Math.floor(Date.parse('2026-12-11T15:00:00+08:00') / 1000),
    active: () => true,
    log: (scope, message) => logs.push([scope, message]),
    onAuthExpired: () => {},
  };
  return { ctx, calls, logs, claimedKeys };
}

test('WP-B 冻结门面导出全部契约函数，guardEquip 去壳无 pluginLoaded/wornGroups/freeEquips', async () => {
  const { ctx } = makeMagicCtx();
  const equipSnap = await readMagicNative(ctx, 'mp_equip');
  assert.equal(equipSnap.ok, true);
  assert.ok(equipSnap.guard);
  assert.equal('pluginLoaded' in equipSnap.guard, false);
  assert.equal('wornGroups' in equipSnap.guard, false);
  assert.equal('freeEquips' in equipSnap.guard, false);

  const direct = guardPanelSnapshot({
    uId: ctx.uid, cgi: ctx.cgi, farm: ctx.options, log() {}, noteAction() {}, onAuthExpired() {},
  });
  assert.equal('pluginLoaded' in direct, false);
  assert.equal('wornGroups' in direct, false);
  assert.equal('freeEquips' in direct, false);

  const ft = readFamilyTech(ctx);
  assert.equal(ft.items.length, 22);
  assert.equal(ft.status, 'idle');

  const round = await runMagicNativeRound(ctx, 'scheduled');
  assert.equal(round.ok, true);
});

test('family 动作使用冻结 beast_donate，mp_arena 新增 rank_query 且无 checkAuth，lingbao metrics 输出金/紫/蓝计数并支持 equip_one/unequip_one', async () => {
  const { ctx, calls } = makeMagicCtx(
    { familyBeastStartThreshold: 1000, mpDreamArenaGroup1: '1,2', mpDreamArenaGroup2: '3', mpDreamArenaGroup3: '4' },
    async (_realm, path, params) => {
      if (path === 'query' && String(params.act) === '2010047') {
        return { ok: true, raw: '', message: 'ok', data: { vt2292: 10 } };
      }
      if (path === 'cgi_dreamy_arena' && params.act === 'rank') {
        return {
          ok: true, raw: '', message: 'ok',
          data: { ecode: 0, rank_list: [{ idx: 1, rank: 1, uin: 20001, name: '甲', power: 9999 }] },
        };
      }
      if (path === 'cgi_dreamy_arena' && params.act === 'index') {
        return { ok: true, raw: '', message: 'ok', data: { ecode: 0, rank: 12, month_rank: 5, challenge: 3, rank_list: [] } };
      }
      if (path === 'magicquery' && Number(params.act) === 2010058) {
        return {
          ok: true, raw: '', message: 'ok',
          data: {
            ecode: 0,
            hero: [{ heroIndex: 1, heroId: 3, heroLevel: 30, attack: 100, defend: 100, physical: 100 }],
            lingbaos: [
              { lingbaoIndex: 501, lingbaoId: 25, lingbaoLevel: 1, lingbaoStar: 1, heroIndex: 0, lock: 0, quality: 3, randAttr: [] },
              { lingbaoIndex: 502, lingbaoId: 13, lingbaoLevel: 1, lingbaoStar: 1, heroIndex: 0, lock: 0, quality: 2, randAttr: [] },
              { lingbaoIndex: 503, lingbaoId: 1, lingbaoLevel: 1, lingbaoStar: 1, heroIndex: 1, lock: 0, quality: 1, randAttr: [] },
            ],
          },
        };
      }
      if (path === 'magicexchange' && (Number(params.act) === 2010092 || Number(params.act) === 2010093)) {
        return { ok: true, raw: '', message: 'ok', data: { ecode: 0 } };
      }
      return { ok: true, raw: '', message: 'ok', data: { ecode: 0, code: 1, vt2991: 5, vt12001: 2, dailyTool: 0 } };
    },
  );

  // family beast_donate
  const beastRes = await actMagicNative(ctx, 'family', 'beast_donate', {});
  assert.equal(beastRes.ok, true);

  // mp_arena rank_query & actDreamArenaPanel (no checkAuth)
  const rq = await actMagicNative(ctx, 'mp_arena', 'rank_query', { maxRank: 50 });
  assert.equal(rq.ok, true);
  const arenaSnap = await readMagicNative(ctx, 'mp_arena');
  assert.equal(arenaSnap.rows.length, 1);
  assert.match(arenaSnap.rows[0].name, /#1 甲/);

  const calc = await actDreamArenaPanel(ctx, { action: 'calculationTime', type: '1', miners: '矿工A', gear: '套装1' });
  assert.ok('teamList' in calc && calc.teamList.length === 1);

  // lingbao snapshot metrics contain 金/紫/蓝 counts
  const lbSnap = await readMagicNative(ctx, 'lingbao');
  assert.ok(lbSnap.metrics.some((m) => m.label.includes('金/紫/蓝') && m.value === '1 / 1 / 0'));

  const panel = await readLingbaoPanel(ctx, undefined, true);
  assert.deepEqual(panel.counts, { gold: 1, purple: 1, blue: 0 });

  // lingbao equip_one & unequip_one validate and refresh
  const eq = await actMagicNative(ctx, 'lingbao', 'equip_one', { lingbaoId: 501, heroIndex: 1, slot: 1 });
  assert.equal(eq.ok, false); // hero 1 slot 1 already occupied by lingbao 503
  assert.match(eq.summary, /已有灵宝/);

  const uneq = await actMagicNative(ctx, 'lingbao', 'unequip_one', { lingbaoId: 503 });
  assert.equal(uneq.ok, true);
  assert.ok(calls.some(([, p, d]) => p === 'magicexchange' && Number(d.act) === 2010093 && d.index === 503));
});

test('exchangeDesktopDeepSeaShop 遇不可读响应立即停止并返回 unconfirmed: true', async () => {
  const calls = [];
  const res = await exchangeDesktopDeepSeaShop({
    balance: 200,
    options: () => ['初级零件', '中级零件'],
    check: () => true,
    onPurchase() {},
    log() {},
    cgi: {
      async callNC(action, params) {
        calls.push([action, params.id]);
        if (action === 'NCQTShopHome') return { ok: true, raw: '', message: 'ok', data: { ecode: 0, exShop: 0b111 } };
        if (params.id === 1) return { ok: false, raw: '', message: 'eof', data: null };
        assert.fail('不可读后不应继续购买后续商品');
      },
    },
  });
  assert.deepEqual(res, { unconfirmed: true });
  assert.deepEqual(calls, [['NCQTShopHome', undefined], ['NCQTShopBuy', 1]]);
});

test('INV-4：深海潜艇自动轮次与技能操作通过同账号互斥锁串行执行', async () => {
  const order = [];
  const gate = deferred();
  const base = makeMagicCtx({ qtRunMode: 2, qtOresLength: 0, qtGoodsIds: '' }, async (_r, path, params) => {
    order.push(`start:${path}:${params.act}`);
    if (path === 'query' && Number(params.act) === 2110001) {
      await gate.promise;
    }
    order.push(`end:${path}:${params.act}`);
    return { ok: true, raw: '', message: 'ok', data: { ecode: 0, level: 5, coin: 0, oil: 0, unlockArea: 1, vSubmarine: [], skill: [] } };
  });
  const adapted = {
    uId: base.ctx.uid, qq: base.ctx.qq, cgi: base.ctx.cgi, farm: base.ctx.options, ranch: {},
    farmNowSeconds: base.ctx.nowSeconds, log() {}, noteAction() {}, onAuthExpired() {},
  };
  const p1 = runSubmarineAutoRound(adapted);
  const p2 = runSubmarineSkillOp(adapted, 'compose', { sid: 1, name: '抵御碎片' });
  await Promise.resolve();
  assert.deepEqual(order, ['start:query:2110001']);
  gate.resolve();
  await Promise.all([p1, p2]);
  assert.deepEqual(order, [
    'start:query:2110001',
    'end:query:2110001',
    'start:exchange:2110006',
    'end:exchange:2110006',
  ]);
});

test('INV-5：仓库分类锁与手动单项锁共用 withStorageWorkLock 串行并刷新锁态快照', async () => {
  const order = [];
  const gate = deferred();
  const { ctx } = makeMagicCtx(
    { autoLockJieqiCrop: true, storageLockJieqiCurr: '1' },
    async (_r, path, params) => {
      order.push(`start:${path}`);
      if (path === 'cgi_farm_seedhb') await gate.promise;
      order.push(`end:${path}`);
      if (path === 'cgi_farm_seedhb') return { ok: true, raw: '', message: 'ok', data: { ecode: 0, seedList: [{ id: 101 }] } };
      if (path === 'cgi_farm_getusercrop') return { ok: true, raw: '', message: 'ok', data: { crop: [{ cId: 101, cName: '白萝卜', isLock: 1 }] } };
      if (path === 'cgi_fish_user_rep') return { ok: true, raw: '', message: 'ok', data: [] };
      return { ok: true, raw: '', message: 'ok', data: { ecode: 0, code: 1 } };
    },
  );
  const adapted = {
    accountId: ctx.accountId, uId: ctx.uid, qq: ctx.qq, cgi: ctx.cgi, farm: ctx.options, ranch: {},
    farmNowSeconds: ctx.nowSeconds, log() {}, noteAction() {}, onAuthExpired() {},
  };
  const batch = runStorageFruitLock(adapted, { manual: true });
  const manual = actStorageLock(ctx, { tab: 'crop', itemId: 101, lock: false });
  await Promise.resolve();
  await Promise.resolve();
  assert.deepEqual(order, ['start:cgi_farm_seedhb']);
  gate.resolve();
  await Promise.all([batch, manual]);
  assert.equal(order.at(-2), 'start:cgi_farm_set_lock');
  assert.equal(order.at(-1), 'end:cgi_farm_set_lock');
  const snap = readStorageLockSnapshot(ctx.accountId);
  assert.equal(snap?.crops.get(101), false);
});

test('INV-7：guardEquip/gemSynth/lingbao/magicPoolZxz/magicPoolGemVault 共用 nativeLocks.withMagicEquipment 互斥队列', async () => {
  const order = [];
  const gate = deferred();
  const { ctx } = makeMagicCtx(
    { mpGemVaultEnable: true, mpAutoDailyModules: true, mpZxzEnable: false },
    async (_r, path, params) => {
      order.push(`cgi:${path}:${params.act ?? ''}`);
      if (path === 'magicquery' && String(params.act) === '2010058') {
        return { ok: true, raw: '', message: 'ok', data: { code: 1, ecode: 0, hero: [], lingbaos: [] } };
      }
      if (path === 'magicquery' && String(params.act) === '2010039') {
        return { ok: true, raw: '', message: 'ok', data: { code: 1, ecode: 0, equip: [] } };
      }
      return { ok: true, raw: '', message: 'ok', data: { code: 1, ecode: 0 } };
    },
  );
  const adapted = {
    uId: ctx.uid, qq: ctx.qq, cgi: ctx.cgi, farm: ctx.options, ranch: {},
    farmNowSeconds: ctx.nowSeconds, magicRewardsActive: () => true,
    log() {}, noteAction() {}, onAuthExpired() {},
  };

  // Hold the shared nativeLocks.withMagicEquipment lock first
  const holder = withMagicEquipment(ctx.cgi, async () => {
    order.push('holder:start');
    await gate.promise;
    order.push('holder:end');
  });

  const pGuard = equipGuardOne(adapted, 1, 1);
  const pGem = embedHeroGems(adapted, 1, true);
  const pLb = unequipLingbaoOne(adapted, { lingbaoId: 999 });
  const pZxz = runMagicZxz(adapted, false);
  const pVault = runMagicGemVault(adapted);

  await Promise.resolve();
  await Promise.resolve();
  // None of the 5 equipment modules may touch cgi while nativeLocks.withMagicEquipment is held
  assert.deepEqual(order, ['holder:start']);

  gate.resolve();
  await Promise.all([holder, pGuard, pGem, pLb, pZxz, pVault]);
  assert.equal(order[0], 'holder:start');
  assert.equal(order[1], 'holder:end');
  assert.ok(order.length > 2);
});

test('INV-1：magicPoolXingju 与 magicPoolDragonGate 接入 ctx.claims 共享账本不重复领奖', async () => {
  const { ctx, calls, claimedKeys } = makeMagicCtx(
    {
      mpAutoDailyModules: true,
      mpXingjuEnable: true,
      mpXingjuFree: true,
      mpDragonEnable: true,
      mpDragonQqList: '20002',
      mpDragonHeightGift: true,
      mpDragonRankGift: true,
      mpDragonInvite: false,
      mpDragonJump: false,
      mpDragonHour: 0,
    },
    async (_r, path, params) => {
      if (path === 'cgi_common_activity' && params.act === 'ncslqy_index') {
        return { ok: true, raw: '', message: 'ok', data: { ecode: 0, b1: 0, b2: 1, tool: 0, total: 0, totallimit: 0 } };
      }
      if (path === 'cgi_common_activity' && params.act === 'ncslqy_buy') {
        return { ok: true, raw: '', message: 'ok', data: { ecode: 0, b1: 1 } };
      }
      if (Number(params.act) === 2231001) {
        return { ok: true, raw: '', message: 'ok', data: { ecode: 0, phy: 0, height: 25, getDoorGiftFlag: '0' } };
      }
      if (Number(params.act) === 2231003) {
        return { ok: true, raw: '', message: 'ok', data: { ecode: 0, recordList: [] } };
      }
      if (Number(params.act) === 2231004) {
        return { ok: true, raw: '', message: 'ok', data: { ecode: 0, getRankGiftFlag: 0 } };
      }
      if (Number(params.act) === 2231009) {
        return { ok: true, raw: '', message: 'ok', data: { ecode: 0, missionCompleteFlag: '11111111' } };
      }
      if (Number(params.act) === 2231010 || Number(params.act) === 2231011) {
        return { ok: true, raw: '', message: 'ok', data: { ecode: 0, helpList: [], inviteList: [] } };
      }
      return { ok: true, raw: '', message: 'ok', data: { ecode: 0, getDoorGiftFlag: '1' } };
    },
  );
  const nowSec = ctx.nowSeconds();
  const adapted = {
    uId: ctx.uid, qq: ctx.qq, cgi: ctx.cgi, farm: ctx.options, ranch: {},
    claims: ctx.claims,
    farmNowSeconds: () => nowSec,
    magicRewardsActive: () => true,
    magicPoolRewards: {
      xingju: { start: nowSec - 3600, end: nowSec + 86400, cumulative: [], items: [] },
      dragonGate: { start: nowSec - 3600, end: nowSec + 86400, heights: [{ id: 1, height: 20 }] },
    },
    log() {}, noteAction() {}, onAuthExpired() {},
  };

  // First Xingju run claims gift #1 and records in shared claims
  await runMagicXingju(adapted, 'magic');
  const buyCalls1 = calls.filter(([, p, d]) => p === 'cgi_common_activity' && d.act === 'ncslqy_buy').length;
  assert.equal(buyCalls1, 1);

  // Second Xingju run with same shared claims must NOT send ncslqy_buy again even if server returns b1=0
  await runMagicXingju(adapted, 'magic');
  const buyCalls2 = calls.filter(([, p, d]) => p === 'cgi_common_activity' && d.act === 'ncslqy_buy').length;
  assert.equal(buyCalls2, 1);

  // First DragonGate run claims height #1 and rank gift
  await runMagicDragonGate(adapted, 'magic', async () => {});
  const dgClaims1 = calls.filter(([, , d]) => Number(d.act) === 2231005 || Number(d.act) === 2231008).length;
  assert.equal(dgClaims1, 2);

  // Second DragonGate run with same shared claims must NOT duplicate claims
  await runMagicDragonGate(adapted, 'magic', async () => {});
  const dgClaims2 = calls.filter(([, , d]) => Number(d.act) === 2231005 || Number(d.act) === 2231008).length;
  assert.equal(dgClaims2, 2);
  assert.ok(claimedKeys.size >= 3);
});

test('WP-B 后端生产模块 0 src/shark/ import 且 0 违禁域名', () => {
  const files = [
    'deepSea.ts', 'submarineAuto.ts', 'familyTech.ts', 'guardEquip.ts', 'gemSynth.ts',
    'lingbao.ts', 'storageLock.ts', 'dreamArena.ts', 'magicPoolXingju.ts',
    'magicPoolDragonGate.ts', 'magicPoolGemVault.ts', 'magicPoolZxz.ts', 'magicPoolNative.ts',
  ];
  for (const name of files) {
    const src = readFileSync(new URL(`../src/workers/modules/${name}`, import.meta.url), 'utf8');
    assert.equal(/from\s+['"][^'"]*shark\//.test(src), false, `${name} 不应 import src/shark/`);
    assert.equal(/qqhelper\.net|shark5\.cn|vicp\.fun|bizhi\.likew\.net/i.test(src), false, `${name} 不应含非官方域名`);
  }
});
