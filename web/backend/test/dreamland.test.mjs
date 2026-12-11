import assert from 'node:assert/strict';
import test from 'node:test';
import { RANCH_DEFAULTS } from '../src/config.ts';
import {
  fetchDreamlandSnapshot,
  runDreamlandActivities,
  runDreamlandArena,
  runDreamlandDailyGifts,
  runDreamlandForgeAndCamp,
  runDreamlandStudy,
  runDreamlandUpgrade,
} from '../src/workers/modules/dreamland.ts';

function makeReply(data, extra = {}) {
  return { ok: true, raw: JSON.stringify(data), data, message: '', ...extra };
}

function createContext(handler, ranchOverrides = {}) {
  const calls = [];
  const logs = [];
  let expiredReason = '';
  const cgi = {
    async callShark(channel, endpoint, params = {}) {
      calls.push({ channel, endpoint, params });
      return handler(channel, endpoint, params, calls.length);
    },
  };
  const ctx = {
    qq: '30001',
    uId: '8000030001',
    cgi,
    ranch: { ...RANCH_DEFAULTS, ...ranchOverrides },
    log: (channel, text) => logs.push({ channel, text }),
    noteAction: () => {},
    onAuthExpired: (reason) => { expiredReason = reason; },
  };
  return { ctx, calls, logs, getExpired: () => expiredReason };
}

test('dreamland: 快照聚合大殿等级、武将、兵力与演武排名，授权过期立即中止', async () => {
  const { ctx, calls } = createContext((_ch, ep, params) => {
    if (ep === 'cgi_pasture_kingdoms?act=moddata' && params.opt === 1) {
      return makeReply({ ecode: 0, hall: { level: 9 }, hero: [{ id: 1 }, { id: 2 }, { id: 3 }] });
    }
    if (ep === 'cgi_pasture_kingdoms?act=moddata' && params.opt === 2) {
      return makeReply({ ecode: 0, camp: [{ id: 1, num: 1200 }, { id: 2, num: 800 }] });
    }
    if (ep === 'cgi_pasture_kingdoms_arena?act=index') {
      return makeReply({ ecode: 0, rank: 15 });
    }
    return makeReply({ ecode: 0 });
  });
  const snap = await fetchDreamlandSnapshot(ctx);
  assert.equal(snap.ok, true);
  assert.equal(calls.length, 4);
  assert.equal(snap.metrics[0].value, 'Lv.9');
  assert.equal(snap.metrics[1].value, '3 名 / 2 座');
  assert.equal(snap.metrics[2].value, '2,000');
  assert.equal(snap.metrics[3].value, '#15');
  assert.equal(snap.rows.length, 6);

  const expired = createContext((_ch, ep) => {
    if (ep.includes('arena')) return makeReply({}, { ok: false, authExpired: true, message: '登录过期' });
    return makeReply({ ecode: 0 });
  });
  const badSnap = await fetchDreamlandSnapshot(expired.ctx);
  assert.equal(badSnap.ok, false);
  assert.equal(badSnap.authExpired, true);
  assert.equal(expired.getExpired(), '授权已过期');
});

test('dreamland: 日常资源收获、VIP 礼防重、祈愿、任务 0..8 与商店购买及授权中止', async () => {
  const { ctx, calls } = createContext((_ch, ep, params) => {
    if (ep === 'cgi_pasture_kingdoms?act=modvip' && params.opt === 1) return makeReply({ ecode: 0, daily_gift: 0 });
    return makeReply({ ecode: 0 });
  }, {
    dreamlandDreamPrayer: true,
    dreamlandShopBuyIds: '1,2',
    dreamlandExploreBuyIds: '7',
  });
  const res = await runDreamlandDailyGifts(ctx);
  assert.equal(res.ok, true);
  assert.equal(calls.some((c) => c.endpoint === 'cgi_pasture_kingdoms?act=modvip' && c.params.opt === 3), true);
  assert.equal(calls.some((c) => c.endpoint === 'cgi_pasture_kingdoms?act=dreamland' && c.params.opt === 2), true);
  assert.equal(calls.filter((c) => c.params.act === 'modtask' && c.params.opt === 2).length, 9);
  assert.equal(calls.filter((c) => c.params.act === 'modshop').length, 3);

  // 已领 VIP 日礼跳过 opt=3
  const alreadyVip = createContext((_ch, ep, params) => {
    if (ep === 'cgi_pasture_kingdoms?act=modvip' && params.opt === 1) return makeReply({ ecode: 0, daily_gift: 1 });
    return makeReply({ ecode: 0 });
  }, { dreamlandDreamPrayer: false });
  await runDreamlandDailyGifts(alreadyVip.ctx);
  assert.equal(alreadyVip.calls.some((c) => c.endpoint === 'cgi_pasture_kingdoms?act=modvip' && c.params.opt === 3), false);

  // 授权过期在第 2 步立即退出
  const expired = createContext((_ch, _ep, params) => {
    if (params.act === 'modfeed') return makeReply({}, { ok: false, authExpired: true, message: '过期' });
    return makeReply({ ecode: 0 });
  });
  const bad = await runDreamlandDailyGifts(expired.ctx);
  assert.equal(bad.ok, false);
  assert.equal(bad.authExpired, true);
  assert.equal(expired.calls.length, 2);
});

test('dreamland: 建筑升级与学府课程/兵法研习正常执行并响应授权过期', async () => {
  const up = createContext((_ch, ep, params) => {
    if (ep === 'cgi_pasture_kingdoms?act=moddata' && params.opt === 1) {
      return makeReply({ ecode: 0, camp: [{ id: 1 }], field: [{ fieldid: 2 }], feed: [{ feedid: 3 }], multifunc: [{ id: 4 }] });
    }
    return makeReply({ ecode: 0 });
  });
  const uRes = await runDreamlandUpgrade(up.ctx);
  assert.equal(uRes.ok, true);
  assert.match(uRes.summary, /升级 6 次/);

  const study = createContext((_ch, ep, params) => {
    if (ep === 'cgi_pasture_kingdoms?act=modcourse' && params.type === 2) {
      return params.course === 2 ? makeReply({ ecode: 0 }) : makeReply({ ecode: -1 });
    }
    return makeReply({ ecode: 0 });
  }, { dreamlandAdvCourseIds: '5', dreamlandWarartHeroIds: '101' });
  const sRes = await runDreamlandStudy(study.ctx);
  assert.equal(sRes.ok, true);
  // 战斗 1 + 辅助(course=2) 1 + 进阶(5) 1 + 兵法(4槽) 4 = 7
  assert.match(sRes.summary, /成功 7 项/);

  const expiredUp = createContext((_ch, ep) => {
    if (ep === 'cgi_pasture_kingdoms?act=modschool') return makeReply({}, { ok: false, authExpired: true, message: '过期' });
    return makeReply({ ecode: 0, camp: [{ id: 1 }] });
  });
  const badUp = await runDreamlandUpgrade(expiredUp.ctx);
  assert.equal(badUp.ok, false);
  assert.equal(badUp.authExpired, true);
});

test('dreamland: 军营锻造首领山寨、演武场选低战力与业务拒绝中止、以及 9 项活动巡检', async () => {
  const forge = createContext((_ch, ep, params) => {
    if (ep === 'cgi_pasture_kingdoms?act=moddata' && params.opt === 2) {
      return makeReply({ ecode: 0, camp: [{ campid: 1, s_id: 2 }] });
    }
    return makeReply({ ecode: 0 });
  }, { dreamlandTrainBatchNum: 80, dreamlandWeekBoss: true, dreamlandShanzhaiLevel: 5 });
  const fRes = await runDreamlandForgeAndCamp(forge.ctx);
  assert.equal(fRes.ok, true);
  assert.match(fRes.summary, /收兵1\/练兵1/);
  assert.match(fRes.summary, /锻造✓/);
  assert.match(fRes.summary, /首领战✓/);
  assert.match(fRes.summary, /山寨Lv\.5✓/);

  // 演武场：按战力升序挑战，遇业务拒绝即停
  const arena = createContext((_ch, ep, params) => {
    if (ep === 'cgi_pasture_kingdoms_arena?act=match') {
      return makeReply({ ecode: 0, list: [{ uin: 903, power: 5000 }, { uin: 901, power: 1000 }, { uin: 902, power: 2500 }] });
    }
    if (ep === 'cgi_pasture_kingdoms_arena' && params.act === 'pk') {
      return params.fuin === 901 ? makeReply({ ecode: 0 }) : makeReply({ ecode: -2 });
    }
    return makeReply({ ecode: 0 });
  }, { dreamlandArenaTimes: 3 });
  const aRes = await runDreamlandArena(arena.ctx);
  assert.equal(aRes.ok, true);
  assert.deepEqual(
    arena.calls.filter((c) => c.params.act === 'pk').map((c) => c.params.fuin),
    [901, 902],
  );
  assert.match(aRes.summary, /挑战 1 场/);

  // 活动巡检：按开关触发并支持授权中止
  const act = createContext(() => makeReply({ ecode: 0 }), {
    dreamlandActDraw: true,
    dreamlandActFenshou: true,
    dreamlandActSenlin: true,
    dreamlandActBossRank: true,
    dreamlandActAlliance: true,
  });
  const actRes = await runDreamlandActivities(act.ctx);
  assert.equal(actRes.ok, true);
  assert.equal(act.calls.some((c) => c.params.act === 'draw'), true);
  assert.equal(act.calls.some((c) => c.endpoint === 'cgi_pasture_family?act=fbindex'), true);

  const actExpired = createContext((_ch, ep) => {
    if (ep === 'cgi_pasture_kingdoms_activity?act=index') return makeReply({}, { ok: false, authExpired: true, message: '过期' });
    return makeReply({ ecode: 0 });
  });
  const badAct = await runDreamlandActivities(actExpired.ctx);
  assert.equal(badAct.ok, false);
  assert.equal(badAct.authExpired, true);
});
