import assert from 'node:assert/strict';
import test from 'node:test';
import { RANCH_DEFAULTS } from '../src/config.ts';
import {
  fetchSpriteSuiteSnapshot,
  runSpriteFamilyBattle,
  runSpriteGardenGoldTree,
  runSpriteLordAndMatch,
  runSpriteNurtureAndShop,
  runSpritePerformManage,
  runSpritePerformPk,
  runSpriteSecretBox,
} from '../src/workers/modules/spriteSuite.ts';
import {
  runRanchFamilySponsorAndDaily,
  sellPerformWarehouseItems,
} from '../src/workers/modules/ranchFamily.ts';

function makeReply(data, extra = {}) {
  return { ok: true, raw: JSON.stringify(data), data, message: '', ...extra };
}

function createContext(handler, ranchOverrides = {}, extra = {}) {
  const calls = [];
  const logs = [];
  const notes = [];
  let expiredReason = '';
  const cgi = {
    async callShark(channel, endpoint, params = {}) {
      calls.push({ channel, endpoint, params });
      return handler(channel, endpoint, params, calls.length);
    },
  };
  const ctx = {
    accountId: 77,
    qq: '10001',
    uId: '8000010001',
    cgi,
    ranch: { ...RANCH_DEFAULTS, ...ranchOverrides },
    nowSec: () => 1700000000,
    log: (channel, text) => logs.push({ channel, text }),
    noteAction: (label) => notes.push(label),
    onAuthExpired: (reason) => { expiredReason = reason; },
    ...extra,
  };
  return { ctx, calls, logs, notes, getExpired: () => expiredReason };
}

test('spriteSuite: 快照查询汇总 6 路官方 CGI 并在授权失效时中止', async () => {
  const { ctx, calls } = createContext((_ch, ep) => {
    if (ep === 'cgi_pasture_sprite_garden') return makeReply({ ecode: 0, goldTreeLv: 6 });
    if (ep === 'cgi_pasture_performe') return makeReply({ ecode: 0, stageLv: 4, tili: 18, list: [{ id: 501, name: '金丝带', num: 12 }] });
    if (ep === 'cgi_pasture_multiperforme') return makeReply({ ecode: 0, list: [{ spId: 11, endTime: 1699999900 }] });
    if (ep === 'cgi_pasture_sprite') return makeReply({ ecode: 0 });
    if (ep === 'cgi_pasture_sprite_shop') return makeReply({ ecode: 0, list: [{ id: 523 }] });
    return makeReply({ ecode: 0 });
  });
  const snap = await fetchSpriteSuiteSnapshot(ctx);
  assert.equal(snap.ok, true);
  assert.equal(calls.length, 6);
  assert.equal(snap.metrics[0].value, 'Lv.6 / Lv.4');
  assert.equal(snap.metrics[1].value, '18');
  assert.equal(snap.rows.some((r) => r.id === 'sp-wh-item-501'), true);

  const expired = createContext((_ch, ep) => {
    if (ep === 'cgi_pasture_performe') return makeReply({}, { ok: false, authExpired: true, message: '登录失效' });
    return makeReply({ ecode: 0 });
  });
  const badSnap = await fetchSpriteSuiteSnapshot(expired.ctx);
  assert.equal(badSnap.ok, false);
  assert.equal(badSnap.authExpired, true);
  assert.equal(expired.getExpired(), '授权已过期');
});

test('spriteSuite: 金钻树收取/升级与学堂进修及授权失效中止', async () => {
  const { ctx, calls } = createContext((_ch, ep, params) => {
    if (ep === 'cgi_pasture_sprite_garden' && params.act === 'index') return makeReply({ ecode: 0, goldfield: [{ id: 1 }, { id: 2 }] });
    if (ep === 'cgi_pasture_sprite_garden' && params.act === 'schoolindex') return makeReply({ ecode: 0, school: [{ gridId: 3, tabId: 2 }] });
    return makeReply({ ecode: 0 });
  }, { spriteGoldTreeUpgrade: true, spriteAutoSchool: true });

  const res = await runSpriteGardenGoldTree(ctx);
  assert.equal(res.ok, true);
  assert.match(res.summary, /收金钻树×2/);
  assert.match(res.summary, /升金钻树×2/);
  assert.match(res.summary, /学堂进修×1/);
  assert.equal(calls.some((c) => c.endpoint === 'cgi_pasture_sprite' && c.params.opt === 5), true);
  assert.equal(calls.some((c) => c.endpoint === 'cgi_pasture_sprite' && c.params.opt === 2), true);

  const expired = createContext((_ch, _ep, params) => {
    if (params.opt === 5) return makeReply({}, { ok: false, authExpired: true, message: 'auth expired' });
    return makeReply({ ecode: 0, goldfield: [{ id: 1 }] });
  });
  const bad = await runSpriteGardenGoldTree(expired.ctx);
  assert.equal(bad.ok, false);
  assert.equal(bad.authExpired, true);
});

test('spriteSuite: 御灵领主每日礼接入 INV-1 共享防重账本，已领不重复发 opt=3', async () => {
  let claimed = false;
  const claims = {
    async execute(key, read, claim) {
      assert.equal(key, 'pasture:lord_daily_gift');
      if (claimed) return { ok: true, actions: 0, summary: '已领取' };
      const st = await read();
      if (st === 'claimed') return { ok: true, actions: 0, summary: '已领取' };
      const out = await claim();
      if (out.ok) claimed = true;
      return out;
    },
  };
  const { ctx, calls } = createContext((_ch, ep, params) => {
    if (ep === 'cgi_pasture_sprite_garden' && params.opt === 1) return makeReply({ ecode: 0, lv: 2, daily_gift: 0 });
    return makeReply({ ecode: 0 });
  }, { spriteAutoDailyMatch: false }, { claims });

  const r1 = await runSpriteLordAndMatch(ctx);
  assert.equal(r1.ok, true);
  assert.equal(calls.filter((c) => c.endpoint === 'cgi_pasture_sprite_garden' && c.params.opt === 3).length, 1);

  const r2 = await runSpriteLordAndMatch(ctx);
  assert.equal(r2.ok, true);
  // 第二次调用共享账本已记 claimed，不再重复提交 mod_vip opt=3
  assert.equal(calls.filter((c) => c.endpoint === 'cgi_pasture_sprite_garden' && c.params.opt === 3).length, 1);
});

test('spriteSuite: 表演场留家/外派、低阶 PK、神秘礼盒保留量边界与业务拒绝中止', async () => {
  // 留家 + 外派 + 保留最后一场
  const manage = createContext((_ch, ep, params) => {
    if (ep === 'cgi_pasture_multiperforme' && params.act === 'performanceSchedule') {
      return makeReply({
        ecode: 0,
        list: [
          { spId: 101, stageId: 1, stageUin: 10001, endTime: 1699999000, times: 2 },
          { spId: 102, stageId: 2, stageUin: 10001, endTime: 1699999000, times: 3 }, // keepLast 应跳过
        ],
      });
    }
    if (ep === 'cgi_pasture_sprite' && params.act === 'rep') {
      return makeReply({ ecode: 0, list: [{ opt_id: 201, spriteId: 11, ability: 900 }, { opt_id: 202, spriteId: 12, ability: 500 }] });
    }
    if (ep === 'cgi_pasture_multiperforme' && params.act === 'visitOther') {
      return makeReply({ ecode: 0, list: [{ uin: 20002 }] });
    }
    return makeReply({ ecode: 0 });
  }, {
    spritePerformKeepLast: true,
    spritePerformHome: true,
    spritePerformHomeNum: 1,
    spritePerformAway: true,
    spritePerformAwayNum: 1,
  });
  const mRes = await runSpritePerformManage(manage.ctx);
  assert.equal(mRes.ok, true);
  assert.equal(manage.calls.filter((c) => c.params.act === 'performingFinishForTools').length, 1);
  assert.equal(manage.calls.filter((c) => c.params.act === 'spriteHook' && c.params.Id === 1).length, 1);
  assert.equal(manage.calls.filter((c) => c.params.act === 'spriteHook' && c.params.Id === 2).length, 1);

  // 低阶 PK：按舞台等级升序攻击，业务拒绝即停
  const pk = createContext((_ch, ep, params) => {
    if (ep === 'cgi_pasture_multiperforme' && params.act === 'visitOther') {
      return makeReply({ ecode: 0, list: [{ uin: 3003, stageLv: 9 }, { uin: 3001, stageLv: 2 }, { uin: 3002, stageLv: 5 }] });
    }
    if (ep === 'cgi_pasture_sprite' && params.act === 'rep') {
      return makeReply({ ecode: 0, list: [{ opt_id: 1, spriteId: 8, ability: 999 }] });
    }
    if (ep === 'cgi_pasture_performe' && params.act === 'pk') {
      return params.fuin === 3001 ? makeReply({ ecode: 0 }) : makeReply({ ecode: -5, direction: '体力不足' });
    }
    return makeReply({ ecode: 0 });
  }, { spritePerformPkMax: 3 });
  const pkRes = await runSpritePerformPk(pk.ctx);
  assert.equal(pkRes.ok, true);
  assert.deepEqual(
    pk.calls.filter((c) => c.params.act === 'pk').map((c) => c.params.fuin),
    [3001, 3002],
  );

  // 神秘礼盒：共 14 个、保留 5 个 -> 可开 9 个；仅 6 连开模式下只开 1 次六连（剩 8 >= 5）
  const box = createContext((_ch, ep) => {
    if (ep === 'cgi_farm_get_virtualtools') return makeReply({ ecode: 0, list: [{ id: 88, name: '幸运礼盒', num: 14 }] });
    return makeReply({ ecode: 0 });
  }, { spriteKeepLuckyNum: 5, spriteSecretBoxSixOnly: true });
  const boxRes = await runSpriteSecretBox(box.ctx);
  assert.equal(boxRes.ok, true);
  assert.deepEqual(
    box.calls.filter((c) => c.endpoint === 'exchange').map((c) => c.params.id),
    [2],
  );
  assert.match(boxRes.summary, /×6/);
});

test('INV-6: spriteSuite、ranchFamily 与原生仓库售出共用账号级表演场库存锁与保留量，绝不双卖或跌破保留阈值', async () => {
  let stock = 12;
  const keep = 5;
  const timeline = [];
  let releaseFirstSell;
  const firstSellEntered = new Promise((resolve) => {
    releaseFirstSell = resolve;
  });
  let unblockFirstSell;
  const firstSellGate = new Promise((resolve) => {
    unblockFirstSell = resolve;
  });
  let sellCount = 0;

  const sharedCgi = {
    async callShark(_ch, ep, params = {}) {
      if (ep === 'cgi_pasture_performe' && params.act === 'queryWarehouse') {
        timeline.push(`query:${stock}`);
        return makeReply({ ecode: 0, list: [{ tooId: 901, num: stock }] });
      }
      if (ep === 'cgi_pasture_performe' && params.act === 'wareHouse' && params.Id === 3) {
        sellCount++;
        const qty = Number(params.num);
        timeline.push(`sell-start:${qty}`);
        if (sellCount === 1) {
          releaseFirstSell();
          await firstSellGate;
        }
        stock -= qty;
        timeline.push(`sell-end:${stock}`);
        return makeReply({ ecode: 0 });
      }
      return makeReply({ ecode: 0, list: [] });
    },
  };

  const baseCtx = {
    accountId: 888,
    qq: '20001',
    uId: '8000020001',
    cgi: sharedCgi,
    ranch: { ...RANCH_DEFAULTS, spriteAutoSellWarehouse: true },
    warehouseSellKeep: keep,
    nowSec: () => 1700000000,
    log: () => {},
    noteAction: () => {},
    onAuthExpired: () => {},
  };

  // 三个入口并发抢占同一账号表演场仓库出售：spriteSuite + ranchFamily + 原生 sellPerformWarehouseItems
  const p1 = runSpritePerformManage(baseCtx);
  await firstSellEntered;
  const p2 = runRanchFamilySponsorAndDaily(baseCtx, { sellWarehouse: true, keep });
  const p3 = sellPerformWarehouseItems({ accountKey: 888, cgi: sharedCgi, uIdx: '20001', keep });

  // 在第一个售出未完成前，后两个不得进入仓库查询或并发售出
  await new Promise((r) => setTimeout(r, 15));
  assert.deepEqual(timeline, ['query:12', 'sell-start:7']);

  unblockFirstSell();
  const [r1, r2, r3] = await Promise.all([p1, p2, p3]);
  assert.equal(r1.ok, true);
  assert.equal(r2.ok, true);
  assert.equal(r3.ok, true);
  // 严格串行：首次卖 7（12->5），后两次重查均为 5 === keep，0 重复出售，库存精确停在保留量 5
  assert.equal(stock, 5);
  assert.equal(sellCount, 1);
  assert.equal(r3.soldQuantity, 0);
  assert.deepEqual(timeline, ['query:12', 'sell-start:7', 'sell-end:5', 'query:5', 'query:5']);
});

test('spriteSuite: 家族战与养成商店正常执行及授权失效中止', async () => {
  const { ctx, calls } = createContext((_ch, ep, params) => {
    if (ep === 'cgi_pasture_sprite' && params.act === 'index') return makeReply({ ecode: 0, list: [{ id: 61 }] });
    return makeReply({ ecode: 0 });
  }, {
    spriteNurtureEnable: true,
    spriteNurtureUpgrade: true,
    spriteNurtureUpstar: true,
    spriteShopEnable: true,
    spriteShopBuyIds: '523,536',
  });
  const fb = await runSpriteFamilyBattle(ctx);
  assert.equal(fb.ok, true);
  assert.match(fb.summary, /家族战报名✓/);
  assert.match(fb.summary, /家族战领奖✓/);

  const ns = await runSpriteNurtureAndShop(ctx);
  assert.equal(ns.ok, true);
  assert.match(ns.summary, /升级x1/);
  assert.match(ns.summary, /升星x1/);
  assert.match(ns.summary, /商店兑x2/);
  assert.equal(calls.filter((c) => c.endpoint === 'cgi_pasture_sprite_shop').length, 2);

  const expired = createContext((_ch, _ep, params) => {
    if (params.act === 'fbsign') return makeReply({}, { ok: false, authExpired: true, message: 'expired' });
    return makeReply({ ecode: 0 });
  });
  const fbBad = await runSpriteFamilyBattle(expired.ctx);
  assert.equal(fbBad.ok, false);
  assert.equal(fbBad.authExpired, true);
});
