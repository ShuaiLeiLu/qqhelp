import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';
import { claimDesktopMagicHistory, claimDesktopMagicMissions, claimDesktopMagicVip } from '../src/workers/modules/magicPoolDaily.ts';
import { runMagicPoolFullExtras } from '../src/workers/modules/magicPoolFull.ts';
import { runMagicPoolDailyModules, runMagicPoolTreasureRound } from '../src/workers/modules/magicPoolL.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { executeNativeModuleAction } from '../src/workers/nativeSubsystems.ts';
import { runActivitiesByDomain } from '../src/workers/modules/activitiesSuite.ts';
import { runMagicGoldActivity } from '../src/workers/modules/magicPoolGold.ts';
import { EMPTY_GEM_VAULT_JOURNAL, runMagicGemVault } from '../src/workers/modules/magicPoolGemVault.ts';
import { EMPTY_FARM_BOARD_JOURNAL, runMagicFarmBoard } from '../src/workers/modules/magicPoolFarmBoard.ts';
import { EMPTY_XINGJU_JOURNAL, runMagicXingju } from '../src/workers/modules/magicPoolXingju.ts';
import { EMPTY_DRAGON_GATE_STATE, readDragonGateHelp, runMagicDragonGate } from '../src/workers/modules/magicPoolDragonGate.ts';
import { EMPTY_ZXZ_STATE, runMagicZxz } from '../src/workers/modules/magicPoolZxz.ts';
import { EMPTY_ZXZ_OUTFIT } from '../src/workers/modules/magicPoolZxzOutfits.ts';
import { readZxzPanel, readZxzTeamConfig } from '../src/workers/modules/magicPoolZxzPanel.ts';

const at = local => Date.parse(`${local}+08:00`) / 1000;
const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data } });
const denied = { ok: false, data: { ecode: -1 } };
const unknown = { ok: false, data: null };

function fixture(data, ...results) {
  const calls = [];
  const received = [];
  const ctx = {
    active: () => true,
    onReward: (...event) => received.push(event),
    cgi: {
      async callNC(name, fields) { calls.push([name, fields]); return ok(data); },
      async callNCOnce(name, fields) {
        calls.push([name, fields]);
        assert.ok(results.length);
        return results.shift();
      },
    },
  };
  return { ctx, calls, received };
}

test('按类别和领取差值生成魔法任务编号，领取 4、8、12 分箱中未领的档', async () => {
  const state = fixture({
    mission_complete_times_list: [3, 2, 4, 1],
    mission_ex_times_list: [1, 2, 3, null],
    score: 12, score_ex_flag: '010',
  }, ok({ pkg: [{ name: '晶石', num: '10' }] }), denied, ok(), ok(), ok(), ok());
  assert.deepEqual(await claimDesktopMagicMissions(state.ctx), { claimed: true });
  assert.deepEqual(state.calls, [
    ['NCMPMissionHome', {}], ['NCMPMissionGift', { id: 2 }], ['NCMPMissionGift', { id: 3 }],
    ['NCMPMissionGift', { id: 24 }], ['NCMPMissionGift', { id: 31 }], ['NCMPMissionBox', { id: 1 }], ['NCMPMissionBox', { id: 3 }],
  ]);
  assert.deepEqual(state.received[0], ['魔法池任务奖励 #2', '魔法池每日任务领取奖励：晶石×10 ']);
  assert.equal(state.received.length, 5);
});

test('任务一笔结果未知仍检查后续任务和积分箱，积分不足或三档已领时跳过宝箱', async () => {
  const state = fixture({
    mission_complete_times_list: [2], mission_ex_times_list: [0], score: 4, score_ex_flag: 0,
  }, unknown, ok({ pkg: [{ name: '晶石', num: '005' }] }), denied);
  assert.deepEqual(await claimDesktopMagicMissions(state.ctx), { claimed: true, unresolved: true, stopped: unknown });
  assert.deepEqual(state.calls, [['NCMPMissionHome', {}], ['NCMPMissionGift', { id: 1 }],
    ['NCMPMissionGift', { id: 2 }], ['NCMPMissionBox', { id: 1 }]]);
  assert.deepEqual(state.received, [['魔法池任务奖励 #2', '魔法池每日任务领取奖励：晶石×005 ']]);
  for (const data of [{ score: 3, score_ex_flag: 0 }, { score: 12, score_ex_flag: 111 }]) {
    const skipped = fixture(data);
    await claimDesktopMagicMissions(skipped.ctx);
    assert.deepEqual(skipped.calls, [['NCMPMissionHome', {}]]);
  }
});

test('任务先比较完整计数，再按有符号低位生成实际领奖编号', async () => {
  const state = fixture({ ecode: 0.25,
    mission_complete_times_list: ['4294967298', 2], mission_ex_times_list: ['4294967297', '4294967297'],
  }, ok());
  await claimDesktopMagicMissions(state.ctx);
  assert.deepEqual(state.calls, [['NCMPMissionHome', {}], ['NCMPMissionGift', { id: 2 }]]);
});

test('守卫胜利与每日道具使用回包时间戳，今日道具从北京时间 20 点起拾取', async () => {
  const today = at('2026-12-07T09:00:00');
  const yesterday = at('2026-12-06T09:00:00');
  const data = {
    history: [
      { limit: 1, isVictory: 1, stamp: 11 },
      { limit: 0, isVictory: 0, stamp: 12 },
      { limit: '0', isVictory: '1', stamp: 13 },
    ],
    mDay: [
      { leftTool: 1, stamp: today }, { leftTool: 2, stamp: yesterday },
      { leftTool: 0, stamp: yesterday + 1 },
    ],
  };
  const before = fixture(data, denied, ok());
  await claimDesktopMagicHistory(before.ctx, () => at('2026-12-07T19:59:59'));
  assert.deepEqual(before.calls, [
    ['NCMPHistory', {}], ['NCMPPickUp', { key: 13, ty: 2 }], ['NCMPPickUp', { key: yesterday, ty: 1 }],
  ]);
  const exact = fixture(data, ok(), ok(), ok());
  await claimDesktopMagicHistory(exact.ctx, () => at('2026-12-07T20:00:00'));
  assert.deepEqual(exact.calls, [
    ['NCMPHistory', {}], ['NCMPPickUp', { key: 13, ty: 2 }],
    ['NCMPPickUp', { key: today, ty: 1 }], ['NCMPPickUp', { key: yesterday, ty: 1 }],
  ]);
});

test('历史拾取按低位时间戳和完整状态筛选，未知同项跳过，剩余奖励继续领取', async () => {
  const previousDay = at('2026-12-06T09:00:00');
  const data = {
    history: [{ stamp: '4294967309', isVictory: true }, { stamp: 13, isVictory: 1 },
      { stamp: 14, isVictory: '4294967297' }, { stamp: 16, limit: '9007199254740992', isVictory: 1 }],
    mDay: [{ stamp: String(4294967296 + previousDay), leftTool: '9007199254740993' }],
  };
  const state = fixture(data, unknown, ok({ pkg: [{ name: '晶石', num: '9007199254740993' }] }));
  assert.deepEqual(await claimDesktopMagicHistory(state.ctx, () => at('2026-12-07T19:59:59')),
    { claimed: true, unresolved: true, stopped: unknown });
  assert.deepEqual(state.calls, [['NCMPHistory', {}], ['NCMPPickUp', { key: 13, ty: 2 }],
    ['NCMPPickUp', { key: previousDay, ty: 1 }]]);
  assert.deepEqual(state.received, [['魔法池拾取奖励', '魔法池拾取奖励 晶石×9007199254740993 ']]);
});

test('魔法会员只在首页确认未领时提交空表单，授权撤销期间不派发', async () => {
  const state = fixture({ drawday: '0' }, ok({ pkg: [{ name: '晶石', num: 5 }] }));
  await claimDesktopMagicVip(state.ctx);
  assert.deepEqual(state.calls, [['NCMPVIPHome', {}], ['NCMPVIPDayGift', {}]]);
  assert.deepEqual(state.received, [['魔法池会员日礼', '领取魔法池贵族每日礼包：晶石×5 ']]);
  for (const data of [{ drawday: 1 }, { drawday: '9007199254740992' }, { ecode: -1 }]) {
    const skip = fixture(data);
    await claimDesktopMagicVip(skip.ctx);
    assert.deepEqual(skip.calls, [['NCMPVIPHome', {}]]);
  }
  const inactive = fixture({ drawday: 0 });
  inactive.ctx.active = () => false;
  await claimDesktopMagicVip(inactive.ctx);
  assert.deepEqual(inactive.calls, []);
});

const rewardCatalog = parseMagicPoolRewardConfig(readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8'));

function pluginDaily(options, getReply, localTime = '2026-11-13T15:00:00') {
  const calls = [];
  const logs = [];
  const ctx = {
    qq: '90001', farm: { mpAutoDailyModules: true, mpXbgDraws: 1, mpXbgResets: 0, ...options },
    magicPoolRewards: rewardCatalog, farmNowSeconds: () => at(localTime), log: (_, message) => logs.push(message),
    cgi: { async callShark(channel, path, params) {
      assert.equal(channel, path === 'cgi_farm_getuserseed' ? 'ncf' : 'nc');
      calls.push([path, params]);
      return getReply(path, params) ?? denied;
    } },
  };
  const waits = [];
  return { calls, logs, ctx, waits, run: (includeYanling) => runMagicPoolDailyModules(ctx, includeYanling, async ms => waits.push(ms)) };
}

function vaultFixture(options, reply) {
  const f = pluginDaily({ mpGemVaultEnable: true, ...options }, reply);
  f.ctx.uId = '80000000000000001';
  let state = { ...EMPTY_GEM_VAULT_JOURNAL };
  f.ctx.magicGemVaultJournal = { load: () => state, save: next => { state = next; } };
  return { ...f, vault: () => runMagicGemVault(f.ctx), state: () => state };
}

function boardFixture(options, reply, localTime = '2026-11-11T21:00:00') {
  const f = pluginDaily({ mpFarmBoardEnable: true, mpFarmBoardSingle: true, ...options }, reply, localTime);
  f.ctx.uId = '80000000000000001';
  let state = { ...EMPTY_FARM_BOARD_JOURNAL };
  f.ctx.magicFarmBoardJournal = { load: () => state, save: next => { state = next; } };
  return { ...f, board: () => runMagicFarmBoard(f.ctx), state: () => state };
}

function xingjuFixture(options, reply, localTime = '2026-12-02T12:00:00') {
  const f = pluginDaily({ mpXingjuEnable: true, ...options }, reply, localTime);
  f.ctx.uId = '80000000000000001';
  let state = { ...EMPTY_XINGJU_JOURNAL };
  f.ctx.magicXingjuJournal = { load: () => state, save: next => { state = next; } };
  return { ...f, xingju: mode => runMagicXingju(f.ctx, mode), state: () => state };
}

function dragonFixture(options, reply, localTime = '2026-12-07T15:00:00') {
  const f = pluginDaily({ mpDragonEnable: true, mpDragonQqList: '90002,90003', ...options }, reply, localTime);
  f.ctx.uId = '80000000000000001';
  let state = { ...EMPTY_DRAGON_GATE_STATE };
  f.ctx.magicDragonGateStore = { load: () => state, save: next => { state = next; } };
  return { ...f, gate: mode => runMagicDragonGate(f.ctx, mode, async ms => f.waits.push(ms)), state: () => state };
}

test('鱼跃龙门 L 依任务位补体力、交果实和施肥，按白名单互助且达到五次目标就停止', async () => {
  assert.deepEqual(rewardCatalog.dragonGate.heights.map(({ height }) => height), [300, 1000, 2000, 3100, 4500, 5800, 7500, 9300, 11000, 13000]);
  const options = { mpDragonInvite: true, mpDragonJump: true, mpDragonHeightGift: true, mpDragonRankGift: true,
    mpDragonFruit: true, mpDragonStall: true, mpDragonFertilize: true, mpDragonLand: 7, mpDragonTool: '2' };
  const f = dragonFixture(options, (path, fields) => {
    const { act } = fields;
    if (act === 2231001) return ok({ phy: 3, height: 280, helpHeight: 20, getDoorGiftFlag: 0 });
    if (act === 2231010) return ok({ helpList: [{ uin: '90002' }] });
    if (act === 2231011) return ok({ helpTimesLimit: 1, inviteList: [{ uin: 90003 }, { uin: 90004 }] });
    if (act === 2010029) return ok({ name: fields.uinlist.split(',').map(uin => ({ uin, nick: `好友${uin}` })) });
    if (act === 2231003) return ok({ recordList: [20, 20, 21, 21, 19].map(height => ({ height })) });
    if (act === 2231009) return ok({ missionCompleteFlag: '00000000' });
    if (act === 2010058) return ok({ crop: [{ crop_id: 9, crop_num: 1, name: '体力种子' }], hero: [{ heroIndex: 77, leftPhysical: 1, physical: 2 }] });
    if (path === 'cgi_farm_getusercrop') return { ok: true, data: { crop: [{ cId: 10, amount: 2 }] } };
    if (path === 'cgi_farm_xiaotan_index') return { ok: true, data: { npc: [{ id: 20, max: 1, num: 1 }, { id: 10, max: 2, num: 1 }] } };
    if (path === 'cgi_farm_getuserseed') return { ok: true, data: [{ tId: 2, amount: 4 }] };
    if (path === 'cgi_farm_plant') return { ok: true, data: { status: [] } };
    if (act === 2231002) return ok({ jumpHeight: 20, height: 300, phy: 2 });
    if (act === 2231004) return ok({ index: 1, getRankGiftFlag: 0 });
    return ok();
  });
  const result = await f.gate('magic');
  assert.equal(result.actions, 9);
  assert.deepEqual(f.calls.filter(([, { act }]) => typeof act === 'number').map(([, { act, id, apply, frienduin }]) => [act, id ?? null, apply ?? null, frienduin ?? null]), [
    [2231001, null, null, null], [2231010, null, null, null], [2231011, null, null, null], [2010029, null, null, null], [2231003, null, null, null],
    [2231009, null, null, null], [2010058, null, null, null], [2010007, 9, null, null],
    [2231012, null, null, '90003'], [2231013, null, 2, '90004'], [2231013, null, 1, '90003'], [2231011, null, null, null],
    [2231002, null, null, null], [2231003, null, null, null], [2231005, 1, null, null], [2231004, null, null, null], [2231008, null, null, null],
  ]);
  const sale = f.calls.find(([path]) => path === 'cgi_farm_xiaotan_salenpc')[1];
  assert.deepEqual([sale.index, sale.itemid, sale.num], [1, 10, 1]);
  const fertilizer = f.calls.find(([path]) => path === 'cgi_farm_plant')[1];
  assert.deepEqual([fertilizer.place, fertilizer.tId, fertilizer.ownerId], [6, 2, '80000000000000001']);
  assert.deepEqual(f.state().tasks, ['fruit', 'stall', 'fertilizer']);
});

test('互动鱼跃龙门 10 点开始，进入领奖阶段后跳过邀请并核对高度与排行标记', async () => {
  const opts = { actYylmAutoJump: true, actYylmAutoGet: true, actYylmAutoGetRankGift: true, actYylmInviteQqList: '90003' };
  const reply = (_path, { act }) => {
    if (act === 2231001) return ok({ height: 1000, getDoorGiftFlag: 1, phy: 2, helpHeight: 40 });
    if (act === 2231011) return ok({ inviteList: [{ uin: 90003, status: 1 }], helpTimesLimit: 2 });
    if (act === 2231002) return { ok: false, data: { ecode: -102 } };
    if (act === 2231004) return ok({ getRankGiftFlag: 1 });
    return ok();
  };
  const early = dragonFixture(opts, reply, '2026-12-07T09:59:59');
  assert.equal((await early.gate('activities')).nextAt, at('2026-12-07T10:00:00'));
  assert.deepEqual(early.calls, []);
  const f = dragonFixture(opts, reply);
  assert.equal((await f.gate('activities')).actions, 1);
  assert.deepEqual(f.calls.map(([, { act, id }]) => [act, id]), [
    [2231001, undefined], [2231011, undefined], [2231010, undefined], [2231002, undefined], [2231005, 2], [2231004, undefined],
  ]);
  assert.ok(f.calls.every(([, { uinY, uIdx }]) => uinY === undefined && uIdx === undefined));
});

test('鱼跃龙门跳跃回包不明时两个入口都等首页变化，保留明确体力才续跳', async () => {
  let phy = 2;
  let response = unknown;
  const f = dragonFixture({ mpDragonJump: true, actYylmAutoJump: true }, (_path, { act }) => {
    if (act === 2231001) return ok({ height: 1000, phy, getDoorGiftFlag: 0 });
    if (act === 2231010) return ok({ helpList: [] });
    if (act === 2231011) return ok({ inviteList: [], helpTimesLimit: 0 });
    if (act === 2231003) return ok({ recordList: [] });
    if (act === 2231002) return response;
    return denied;
  });
  assert.equal((await f.gate('magic')).unresolved, true);
  assert.equal(f.state().jumpPhy, 2);
  f.calls.length = 0;
  assert.equal((await f.gate('activities')).actions, 0);
  assert.deepEqual(f.calls, [['query', { act: 2231001 }]]);
  phy = 1;
  response = ok({ phy: 0, height: 1050, jumpHeight: 20 });
  assert.equal((await f.gate('activities')).actions, 1);
  assert.equal(f.state().jumpPhy, -1);
});

test('鱼跃龙门互助面板按互助名单顺序显示双向状态，只把已同意的助力记为我已助', async () => {
  const friend = '90071992547409835';
  let calls = 0;
  let time = at('2026-12-07T15:00:00');
  const f = dragonFixture({ mpDragonInvite: true, mpDragonQqList: `90002,${friend},90003,90002,90001` }, (_path, fields) => {
    if (fields.act === 2231001) return ok({ helpHeight: 20 });
    if (fields.act === 2231010) return ok({ helpList: [{ uin: 90002 }] });
    if (fields.act === 2231011) {
      const inviteList = [{ uin: 90003 }];
      if (calls++ === 0) inviteList.push({ uin: friend }, { uin: '90004' });
      return ok({ helpTimesLimit: 1, inviteList: inviteList.reverse() });
    }
    if (fields.act === 2010029) return ok({ name: fields.uinlist.split(',').map(uin => ({ uin, nick: uin === friend ? '长号好友' : `好友${uin}` })) });
    if (fields.act === 2231003) return ok({ recordList: [] });
    if (fields.act === 2231012 && fields.frienduin === '90003') return { ok: false, data: { ecode: -9, direction: '已经邀请' } };
    return ok();
  });
  f.ctx.farmNowSeconds = () => time;
  const before = readDragonGateHelp(f.ctx);
  assert.equal(before.updatedAt, 0);
  assert.ok(before.rows.every(row => row.status.length === 0));
  assert.deepEqual(f.calls, []);
  await f.gate('magic');
  assert.equal(f.calls.find(([, fields]) => fields.act === 2010029)[1].uinlist, `90002,${friend},90003,90004`);
  const beforePanel = f.calls.length;
  assert.deepEqual(readDragonGateHelp(f.ctx), {
    updatedAt: time, message: undefined,
    rows: [
      { order: 1, qq: '90002', nickname: '好友90002', status: ['已助我'] },
      { order: 2, qq: friend, nickname: '长号好友', status: ['未助我', '我已助'] },
      { order: 3, qq: '90003', nickname: '好友90003', status: ['未助我', '待我助'] },
    ],
  });
  assert.equal(f.calls.length, beforePanel);
  assert.deepEqual(f.state().panel.refused, ['90004']);
  assert.equal(f.state().panel.attempts[friend][0].result, 'sent');
  assert.equal(f.state().panel.attempts['90003'][0].message, '已经邀请');
  time = at('2026-12-10T08:00:00');
  const expired = readDragonGateHelp(f.ctx);
  assert.equal(expired.updatedAt, 0);
  assert.ok(expired.rows.every(row => row.status.length === 0));
  assert.equal(expired.rows[1].nickname, '长号好友');
  f.ctx.uId = '80000000000000005';
  assert.equal(readDragonGateHelp(f.ctx).rows[1].nickname, undefined);
});

test('鱼跃龙门只用已读到的名单覆盖互助状态，互动活动不会改写魔法池的互助缓存', async () => {
  let mode = 'magic';
  const f = dragonFixture({ mpDragonInvite: false }, (_path, { act }) => {
    if (act === 2231001) return ok({ helpHeight: 0 });
    if (act === 2231010) return ok({ helpList: mode === 'magic' ? [{ uin: '90002' }] : [] });
    if (act === 2231011) return mode === 'partial' ? denied : ok({ helpTimesLimit: 1, inviteList: [{ uin: '90003', status: 1 }] });
    if (act === 2231003) return ok({ recordList: [] });
    return ok();
  });
  await f.gate('magic');
  const started = f.state().panel;
  mode = 'activities';
  await f.gate('activities');
  assert.deepEqual(f.state().panel, started);
  mode = 'partial';
  await f.gate('magic');
  assert.deepEqual(readDragonGateHelp(f.ctx).rows.map(row => row.status), [['未助我'], ['未助我', '待我助']]);
});

test('鱼跃龙门同意助力按名单优先级排序，大号排第一即使在接口末尾也先被同意', async () => {
  const f = dragonFixture({
    mpDragonInvite: true,
    mpDragonQqList: '9626471,63468563,1315510783',
  }, (_path, { act }) => {
    if (act === 2231001) return ok({ helpHeight: 20, phy: 0 });
    if (act === 2231010) return ok({ helpList: [] });
    // 模拟腾讯接口按数字/字典序返回，大号 9626471 排在最后，且只有 1 次助力名额
    if (act === 2231011) return ok({ helpTimesLimit: 1, inviteList: [{ uin: '1315510783', status: 1 }, { uin: '63468563', status: 1 }, { uin: '9626471', status: 1 }] });
    if (act === 2231003) return ok({ recordList: [] });
    return ok();
  });
  await f.gate('magic');
  const accepts = f.calls.filter(([, fields]) => fields.act === 2231013 && fields.apply === 1).map(([, fields]) => fields.frienduin);
  assert.deepEqual(accepts, ['9626471']);
});

test('鱼跃龙门多账号协同：大号未满前小号暂缓发起其他邀请并预留名额，大号满员后立即放行', async () => {
  const runtime = new Map();
  const list = '9626471,63468563,709654557';
  const makeCoord = () => ({
    peers: (event, now) => ['9626471', '63468563', '709654557'].map((qq) => {
      const live = runtime.get(qq);
      return live && live.event === event && live.weekUntil > now
        ? live
        : { qq, active: true, helpers: [], helped: [], requests: [], inviteLimitUntil: 0, weekUntil: now + 86400, event };
    }),
    report: (state) => { runtime.set(state.qq, state); },
  });

  // 1) 小号 63468563 先运行，此时大号 9626471 尚未发来邀请，只有小号 709654557 的邀请
  let small1State = { ...EMPTY_DRAGON_GATE_STATE };
  const small1Store = { load: () => small1State, save: (next) => { small1State = next; } };
  const small1 = dragonFixture({ mpDragonInvite: true, mpDragonQqList: list }, (_path, { act }) => {
    if (act === 2231001) return ok({ helpHeight: 60, phy: 0 });
    if (act === 2231010) return ok({ helpList: [] });
    if (act === 2231011) return ok({ helpTimesLimit: 3, inviteList: [{ uin: '709654557', status: 1 }] });
    if (act === 2231003) return ok({ recordList: [] });
    return ok();
  });
  small1.ctx.qq = '63468563';
  small1.ctx.magicDragonGateStore = small1Store;
  small1.ctx.dragonGateCoordinator = makeCoord();
  const r1 = await small1.gate('magic');
  // 暂缓发邀请，也不提前消耗名额去同意 709654557，并缩短重试时间
  assert.equal(small1.calls.some(([, fields]) => fields.act === 2231012), false);
  assert.equal(small1.calls.some(([, fields]) => fields.act === 2231013 && fields.apply === 1), false);
  assert.equal(r1.nextAt, small1.ctx.farmNowSeconds() + 90);

  // 2) 大号 9626471 运行：不受限，立刻邀请全部小号
  const main = dragonFixture({ mpDragonInvite: true, mpDragonQqList: list }, (_path, { act }) => {
    if (act === 2231001) return ok({ helpHeight: 60, phy: 0 });
    if (act === 2231010) return ok({ helpList: [] });
    if (act === 2231011) return ok({ helpTimesLimit: 3, inviteList: [] });
    if (act === 2231003) return ok({ recordList: [] });
    return ok();
  });
  main.ctx.qq = '9626471';
  main.ctx.dragonGateCoordinator = makeCoord();
  await main.gate('magic');
  assert.deepEqual(
    main.calls.filter(([, fields]) => fields.act === 2231012).map(([, fields]) => fields.frienduin),
    ['63468563', '709654557'],
  );

  // 3) 两个小号收到大号邀请后：先同意大号 9626471；两个小号都助力完大号后，大号满员，小号放行发出其他邀请
  const small1Again = dragonFixture({ mpDragonInvite: true, mpDragonQqList: list }, (_path, { act }) => {
    if (act === 2231001) return ok({ helpHeight: 60, phy: 0 });
    if (act === 2231010) return ok({ helpList: [] });
    if (act === 2231011) return ok({ helpTimesLimit: 3, inviteList: [{ uin: '709654557', status: 1 }, { uin: '9626471', status: 1 }] });
    if (act === 2231003) return ok({ recordList: [] });
    return ok();
  });
  small1Again.ctx.qq = '63468563';
  small1Again.ctx.magicDragonGateStore = small1Store;
  small1Again.ctx.dragonGateCoordinator = makeCoord();
  await small1Again.gate('magic');
  // 优先同意 9626471，再顺带同意 709654557，但因 709654557 还没帮大号，暂缓发出自己的邀请
  assert.deepEqual(
    small1Again.calls.filter(([, fields]) => fields.act === 2231013 && fields.apply === 1).map(([, fields]) => fields.frienduin),
    ['9626471', '709654557'],
  );
  assert.equal(small1Again.calls.some(([, fields]) => fields.act === 2231012), false);

  const small2 = dragonFixture({ mpDragonInvite: true, mpDragonQqList: list }, (_path, { act }) => {
    if (act === 2231001) return ok({ helpHeight: 60, phy: 0 });
    if (act === 2231010) return ok({ helpList: [] });
    if (act === 2231011) return ok({ helpTimesLimit: 3, inviteList: [{ uin: '9626471', status: 1 }] });
    if (act === 2231003) return ok({ recordList: [] });
    return ok();
  });
  small2.ctx.qq = '709654557';
  small2.ctx.dragonGateCoordinator = makeCoord();
  await small2.gate('magic');
  assert.deepEqual(
    small2.calls.filter(([, fields]) => fields.act === 2231013 && fields.apply === 1).map(([, fields]) => fields.frienduin),
    ['9626471'],
  );

  // 4) 现在所有本机活跃小号都已助力大号 -> 小号再次巡检立即放行发送其他邀请
  const small1Released = dragonFixture({ mpDragonInvite: true, mpDragonQqList: list }, (_path, { act }) => {
    if (act === 2231001) return ok({ helpHeight: 40, phy: 0 });
    if (act === 2231010) return ok({ helpList: [] });
    if (act === 2231011) return ok({ helpTimesLimit: 1, inviteList: [] });
    if (act === 2231003) return ok({ recordList: [] });
    return ok();
  });
  small1Released.ctx.qq = '63468563';
  small1Released.ctx.magicDragonGateStore = small1Store;
  small1Released.ctx.dragonGateCoordinator = makeCoord();
  await small1Released.gate('magic');
  assert.deepEqual(
    small1Released.calls.filter(([, fields]) => fields.act === 2231012).map(([, fields]) => fields.frienduin),
    ['9626471', '709654557'],
  );
});

test('汴梁星聚按 L 原版十连后单抽，累抽倒序且按选择顺序兑换', async () => {
  const shop = rewardCatalog.xingju.shop;
  assert.deepEqual(rewardCatalog.xingju.cumulative, [10, 50, 100, 150, 200, 250, 300]);
  assert.deepEqual(shop.slice(0, 2).map(({ id, price, limit }) => [id, price, limit]), [[1, 1250, 40], [2, 400, 50]]);
  const f = xingjuFixture({ mpXingjuDraw: true, mpXingjuCumulative: true, mpXingjuFree: true, mpXingjuAuraBuy: true,
    mpXingjuExchange: true, mpXingjuItems: [shop[1].key, shop[0].key, shop[2].key] }, (_path, { act, type }) => {
    if (act === 'ncslqy_index') return ok({ tool: 11, total: 290, totallimit: 5, b1: 0, b2: 0, tool1: 500,
      score: 1250, s1: 39, s2: 49, s3: 49 });
    if (act === 'ncslqy_draw') return type === 2 ? ok({ tool: 1, total: 300 }) : ok({ tool: 0, total: 301 });
    return ok();
  });
  assert.equal((await f.xingju()).actions, 11);
  assert.deepEqual(f.calls.map(([, { act, id, type }]) => [act, id ?? type]), [
    ['ncslqy_index', undefined], ['ncslqy_draw', 2], ['ncslqy_draw', 1],
    ['ncslqy_cal', 7], ['ncslqy_cal', 6], ['ncslqy_cal', 5], ['ncslqy_cal', 4], ['ncslqy_cal', 2],
    ['ncslqy_buy', 1], ['ncslqy_buy', 2], ['ncslqy_ex', 2], ['ncslqy_ex', 3],
  ]);
  assert.ok(f.calls.every(([, { platform, version }]) => platform === 14 && version === 1));
});

test('互动汴梁先领礼包后单抽，使用累抽状态且最后一天 20 点才自动选档', async () => {
  const opts = { activityAutoLottery: true, activityAutoExchange: true, actXingjuExchange: true, actXingjuExchange500: true };
  const reply = (_path, { act }) => {
    if (act === 'ncslqy_index') return ok({ tool: 1, total: 49, totallimit: 1, b1: 0, b2: 0, tool1: 500,
      score: 400, s1: 0, s2: 49 });
    if (act === 'ncslqy_draw') return ok({ tool: 0, total: 50 });
    return ok();
  };
  const early = xingjuFixture(opts, reply, '2026-12-02T19:59:59');
  assert.equal((await early.xingju('activities')).actions, 4);
  const possible = early.calls.map(([, { act, id, type }]) => [act, id ?? type]);
  assert.deepEqual(possible, [['ncslqy_index', undefined], ['ncslqy_buy', 1], ['ncslqy_buy', 2], ['ncslqy_draw', 1], ['ncslqy_cal', 2]]);
  const late = xingjuFixture(opts, reply, '2026-12-02T20:00:00');
  const result = await runActivitiesByDomain(late.ctx, 'farm', { activityId: 'Farm30XingJuBianLiang', manual: true });
  assert.equal(result.actions, 5);
  assert.deepEqual(late.calls.map(([, { act, id, type }]) => [act, id ?? type]), [...possible, ['ncslqy_ex', 2]]);
  assert.ok(late.calls.every(([, { platform, version }]) => platform === 14 && version === undefined));
  const cycle = xingjuFixture(opts, () => undefined);
  await runActivitiesByDomain(cycle.ctx, 'farm', { activityId: 'FarmMoFaChi', manual: true });
  assert.deepEqual(cycle.calls, [['query', { act: 2245001, appid: 353 }]]);
});

test('汴梁气韵购买未知后另一个入口也只读首页，服务端标记更新后续行', async () => {
  let marker = 0;
  const f = xingjuFixture({ mpXingjuAuraBuy: true, actXingjuExchange500: true, activityAutoLottery: true }, (_path, { act }) => {
    if (act === 'ncslqy_index') return ok({ tool: 1, b1: 1, b2: marker, tool1: 500, total: 5, totallimit: 0 });
    if (act === 'ncslqy_buy') return unknown;
    if (act === 'ncslqy_draw') return ok({ tool: 0, total: 6 });
  });
  assert.equal((await f.xingju()).unresolved, true);
  assert.equal(f.state().field, 'b2');
  f.calls.length = 0;
  assert.equal((await f.xingju('activities')).actions, 0);
  assert.deepEqual(f.calls.map(([, { act }]) => act), ['ncslqy_index']);
  marker = 1;
  assert.equal((await f.xingju('activities')).actions, 1);
  assert.equal(f.state().field, '');
  assert.deepEqual(f.calls.map(([, { act }]) => act), ['ncslqy_index', 'ncslqy_index', 'ncslqy_draw']);
});

test('农场大富翁先按活动价格气韵购买、再领四圈奖励，五连后使用单骰', async () => {
  assert.equal(rewardCatalog.farmBoard.auraCost, 1880);
  assert.equal(rewardCatalog.farmBoard.prizes[2].name, '神兽材料随机包x350');
  let auraBought = false;
  let reward = 0;
  const f = boardFixture({ mpFarmBoardAuraBuy: true, mpFarmBoardFive: true, mpFarmBoardReward: '3' }, (_path, { act, id }) => {
    if (act === 'dfwnc_index') return ok({ round: 4, drawid: reward, qybuy: Number(auraBought), dice: 6, qy: 1880 });
    if (act === 'dfwnc_buy') auraBought = true;
    if (act === 'dfwnc_ex') reward = id;
    return ok();
  });
  assert.equal((await f.board()).nextAt, at('2026-11-11T21:00:02'));
  assert.equal((await f.board()).actions, 1);
  assert.equal((await f.board()).actions, 2);
  const identity = { version: 1, platform: 14, uinY: '90001', uIdx: '80000000000000001' };
  assert.deepEqual(f.calls.map(([, fields]) => fields), [
    { act: 'dfwnc_index' }, { act: 'dfwnc_buy', id: 2, ...identity },
    { act: 'dfwnc_index' }, { act: 'dfwnc_ex', id: 3, ...identity },
    { act: 'dfwnc_index' }, { act: 'dfwnc_play', type: 1, ...identity }, { act: 'dfwnc_play', type: 0, ...identity },
  ]);
});

test('农场大富翁仅五连而不足五枚时延至次日，晶钻购买仅开放最后一天且核对账号余额', async () => {
  const reply = (_path, { act }) => act === 'dfwnc_index' ? ok({ round: 3, drawid: 0, dice: 4 }) : undefined;
  const five = boardFixture({ mpFarmBoardSingle: false, mpFarmBoardFive: true }, reply);
  assert.equal((await five.board()).nextAt, at('2026-11-12T00:00:01'));
  assert.deepEqual(five.calls, [['cgi_common_activity', { act: 'dfwnc_index' }]]);
  for (const [date, qq, balance, approved] of [
    ['2026-11-10T21:00:00', 90001, 188, false], ['2026-11-11T21:00:00', 90002, 188, false],
    ['2026-11-11T21:00:00', 90001, 187, false], ['2026-11-11T21:00:00', 90001, 188, true],
  ]) {
    const f = boardFixture({ mpFarmBoardCrystalBuy: true }, (path, { act }) => {
      if (act === 'dfwnc_index') return ok({ round: 3, drawid: 0, dice: 0 });
      if (path === 'cgi_farm_index') return ok({ user: { uinLogin: qq }, jingzuan: balance });
      return ok();
    }, date);
    assert.equal((await f.board()).actions, Number(approved));
    const purchase = f.calls.find(([, { act }]) => act === 'dfwnc_buy')?.[1];
    assert.equal(Boolean(purchase), approved);
    if (purchase) assert.deepEqual([purchase.type, purchase.num, purchase.id], [1, 1, undefined]);
  }
});

test('农场大富翁扣费不明后只读旧首页，确认新增骰子才恢复正常投掷', async () => {
  let dice = 0;
  const f = boardFixture({ mpFarmBoardCrystalBuy: true }, (path, { act }) => {
    if (act === 'dfwnc_index') return ok({ round: 3, drawid: 0, dice });
    if (path === 'cgi_farm_index') return ok({ user: { uinLogin: 90001 }, jingzuan: 188 });
    return act === 'dfwnc_buy' ? unknown : ok();
  });
  assert.equal((await f.board()).unresolved, true);
  assert.equal(f.state().kind, 'crystal');
  f.calls.length = 0;
  assert.equal((await f.board()).nextAt, at('2026-11-11T21:01:00'));
  assert.deepEqual(f.calls, [['cgi_common_activity', { act: 'dfwnc_index' }]]);
  dice = 1;
  assert.equal((await f.board()).actions, 1);
  assert.equal(f.state().kind, '');
  assert.ok(f.calls.every(([, { act }]) => act !== 'dfwnc_buy'));
});

test('仙府密藏按积分、任务位和购买选项发送带 QQ、UID 的原版表单', async () => {
  assert.deepEqual(rewardCatalog.gemVault.taskTimes, [1, 1, 3, 5, 1, 1]);
  assert.deepEqual(rewardCatalog.gemVault.costs, [15, 8, 8, 5]);
  const f = vaultFixture({ mpGemVaultPoints: true, mpGemVaultBuy: true, mpGemVaultBuyType: '4' }, (path, { act }) => {
    if (act === 2255001) return ok({ total: 600, award_1: 0, award_2: 1, data: [0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0] });
    if (path === 'cgi_farm_index') return ok({ user: { uinLogin: 90001 }, jingzuan: 5 });
    return ok();
  });
  const result = await f.vault();
  assert.equal(result.actions, 4);
  assert.equal(result.nextAt, at('2026-11-13T15:00:05'));
  const identity = { uinY: '90001', uIdx: '80000000000000001', version: 1 };
  assert.deepEqual(f.calls, [
    ['query', { act: 2255001, ...identity }], ['exchange', { act: 2255006, id: 1, ...identity }],
    ['magicquery', { act: 2010058 }], ['exchange', { act: 2255004, id: 1, ...identity }],
    ['cgi_farm_index', { mod: 'user', act: 'run', v_client: 1 }],
    ['exchange', { act: 2255002, id: 4, num: 1, ...identity }], ['exchange', { act: 2255004, id: 2, ...identity }],
  ]);
  assert.equal(f.state().purchaseDay, '2026-11-13');
  f.calls.length = 0;
  await f.vault();
  assert.ok(f.calls.every(([, { act }]) => act !== 2255002));
});

test('仙府密藏等待竞技场与通天塔进度，完成一次镶嵌、按原顺序合成并跳过保护装备', async () => {
  const f = vaultFixture({ mpGemVaultInlay: true, mpGemVaultCompose: true, mpGemVaultIdle: true, mpGemVaultProtected: '20' },
    (_path, { act }) => {
      if (act === 2255001) return ok({ data: [0, 0, 0, 0, 0, 1, 1, 3, 4, 0, 0, 3] });
      if (act === 2010058) return ok({ vt2786: 2, vt2800: 3, vt2793: 10 });
      if (act === 2010039) return ok({ equip: [
        { equipIndex: 10, heroIndex: 99, gem: [0, 2786] }, { equipIndex: 20, heroIndex: 0, gem: [2786] },
        { equipIndex: 30, heroIndex: 0, gem: [2793, 0, 2800] },
      ] });
      return ok();
    });
  assert.equal((await f.vault()).actions, 8);
  assert.deepEqual(f.calls.filter(([, { act }]) => act === 2255004).map(([, { id }]) => id), [3, 5, 6]);
  assert.deepEqual(f.calls.filter(([, { act }]) => act === 2010074).map(([, fields]) => fields), [
    { act: 2010074, gemid: 0, place: 2, eid: 10 }, { act: 2010074, gemid: 2786, place: 2, eid: 10 },
    { act: 2010074, gemid: 0, place: 1, eid: 30 }, { act: 2010074, gemid: 0, place: 3, eid: 30 },
  ]);
  assert.deepEqual(f.calls.find(([, { act }]) => act === 2010072), ['magicexchange', { act: 2010072, op: 1, id: 2800 }]);
  assert.equal(f.state().equip, 0);
});

test('仙府密藏暂卸回包未知时保存原孔，重入先按实际孔位恢复', async () => {
  let empty = false;
  let restored = false;
  const f = vaultFixture({ mpGemVaultInlay: true }, (_path, { act, gemid }) => {
    if (act === 2255001) return ok({ data: [0, 0, 0, 0, 0, 1, 1, 3, 5, Number(restored), 1, restored ? 63 : 47] });
    if (act === 2010039) return ok({ equip: [{ equipIndex: 10, heroIndex: 99, gem: [empty ? 0 : 2786] }] });
    if (act === 2010074 && gemid === 0) { empty = true; return unknown; }
    if (act === 2010074 && gemid === 2786) { empty = false; restored = true; }
    return ok();
  });
  assert.equal((await f.vault()).unresolved, true);
  assert.deepEqual(f.state(), { owner: '90001/80000000000000001', equip: 10, hero: 99, place: 1, gem: 2786, purchaseDay: '' });
  f.calls.length = 0;
  assert.equal((await f.vault()).actions, 1);
  assert.deepEqual(f.calls.slice(0, 2), [
    ['magicquery', { act: 2010039 }], ['magicexchange', { act: 2010074, gemid: 2786, place: 1, eid: 10 }],
  ]);
  assert.equal(f.state().equip, 0);
});

test('诛仙阵记录装备和灵宝后，仙府密藏跨轮保护后来卸下的装备并隔离账号', async () => {
  let equipped = true;
  let snapshot;
  const f = vaultFixture({ mpGemVaultIdle: true, mpGemVaultProtected: '30' }, (_path, { act }) => {
    if (act === 2255001) return ok({ data: [0, 0, 0, 0, 0, 1, 1, 3, 5, 1, 1, 63] });
    if (act === 2010058) return ok({
      hero: [{ heroIndex: 9 }, { heroIndex: 7, attack: 10 }, { heroIndex: 11 }],
      lingbaos: [{ heroIndex: 9, lingbaoId: 35, lingbaoIndex: 82 }],
    });
    if (act === 2010039) return ok({ equip: [
      { equipIndex: 10, equipType: 2, heroIndex: equipped ? 7 : 0, gem: [2786] },
      { equipIndex: 20, equipType: 1, heroIndex: 0, gem: [2793] },
      { equipIndex: 30, equipType: 1, heroIndex: 0, gem: [2800] },
    ] });
    return ok();
  });
  f.ctx.magicZxzEquipment = { load: () => snapshot, save: value => { snapshot = value; } };
  const result = await executeNativeModuleAction('mp_battles', 'zxz_record_equipment', f.ctx);
  assert.equal(result.ok, true);
  assert.equal(result.actions, 0);
  assert.deepEqual(f.calls, [['magicquery', { act: 2010058 }], ['magicquery', { act: 2010039 }]]);
  assert.deepEqual(snapshot, {
    owner: '90001/80000000000000001',
    rows: [
      { i: 7, e: [0, 10, 0, 0], l: Array(12).fill(0) },
      { i: 9, e: [0, 0, 0, 0], l: [...Array(10).fill(0), 82, 0] },
    ],
  });
  equipped = false;
  f.calls.length = 0;
  await f.vault();
  assert.deepEqual(f.calls.filter(([, { act }]) => act === 2010074).map(([, { eid }]) => eid), [20]);
  assert.equal(snapshot.rows[0].e[1], 10);
  f.ctx.uId = '80000000000000002';
  f.calls.length = 0;
  await f.vault();
  assert.deepEqual(f.calls.filter(([, { act }]) => act === 2010074).map(([, { eid }]) => eid), [10, 20]);
});

test('诛仙阵装备出现新守卫时重读名单，授权失效保留上次记录，确认空装时更新', async () => {
  let readPool = 0;
  let mode = 'refresh';
  let snapshot;
  const f = vaultFixture({}, (_path, { act }) => {
    if (act === 2010058) return ok({ hero: [{ heroIndex: ++readPool === 1 ? 7 : 9 }] });
    if (mode === 'expired') return { ...unknown, authExpired: true };
    return ok({ equip: mode === 'refresh' ? [{ equipIndex: 10, equipType: 4, heroIndex: 9 }] : [] });
  });
  f.ctx.magicZxzEquipment = { load: () => snapshot, save: value => { snapshot = value; } };
  const record = () => executeNativeModuleAction('mp_battles', 'zxz_record_equipment', f.ctx);
  assert.equal((await record()).ok, true);
  assert.deepEqual(f.calls.map(([, { act }]) => act), [2010058, 2010039, 2010058]);
  assert.deepEqual(snapshot.rows[0].e, [0, 0, 0, 10]);
  mode = 'expired';
  assert.equal((await record()).authExpired, true);
  assert.deepEqual(snapshot.rows[0].e, [0, 0, 0, 10]);
  mode = 'empty';
  assert.equal((await record()).ok, true);
  assert.deepEqual(snapshot.rows, []);
});

const zxzStart = at('2026-11-06T08:00:00');
const zxzEnd = at('2026-11-15T04:00:00');
const zxzWindow = { startTime: zxzStart, endTime: zxzEnd };
const zxzPath = 'cgi_farm_family_xianzhen';
const zxzReward = `${zxzPath}?act=getgift`;

function zxzFixture(options, reply, localTime = '2026-11-08T12:00:00') {
  const f = pluginDaily({ mpZxzEnable: true, mpZxzTeamMode: '2', ...options }, (path, fields) => {
    if (path === 'cgi_farm_family?act=index') return ok({ l_53790: 0, l_53791: 0 });
    if (fields.act === 2010058) return ok({ hero: [], zzshow: [] });
    if (fields.act === 2010039) return ok({ equip: [] });
    return reply(path, fields);
  }, localTime);
  f.ctx.uId = '80000000000000001';
  let state = EMPTY_ZXZ_STATE;
  f.ctx.magicZxzState = { load: () => state, save: value => { state = value; } };
  return { ...f, round: () => runMagicZxz(f.ctx), state: () => state };
}

test('诛仙阵报名后按战力排除家园守卫，设队并按同类战力和配置真言，确认满编后才锁队', async () => {
  let first = true;
  const roster = [
    { heroIndex: 40, heroId: 36, attack: 9 },
    { heroIndex: 41, heroId: 15, attack: 90 },
    { heroIndex: 42, heroId: 1, attack: 4 },
    { heroIndex: 43, heroId: 36, attack: 7 },
    { heroIndex: 44, heroId: 15, attack: 12 },
    { heroIndex: 45, heroId: 36, attack: 5 },
    { heroIndex: 46, heroId: 36, attack: 1 },
    { heroIndex: 47, heroId: 1, attack: 7 },
  ];
  const chosen = '44,40,43,47,45,42,46';
  const f = zxzFixture({ mpZxzTeamMode: '1' }, (_path, { act }) => {
    if (act === 'index') return ok({ ...zxzWindow, isJoined: first ? 0 : 1,
      userData: first ? { isTeamLocked: 0 } : { isTeamLocked: 0, teamData_1: { heroList: chosen.split(',').map(Number) } } });
    return ok();
  });
  const call = f.ctx.cgi.callShark;
  f.ctx.cgi.callShark = async (...args) => {
    const result = await call(...args);
    return args[2].act === 2010058 ? ok({ hero: roster, zzshow: [41] }) : result;
  };
  assert.equal(rewardCatalog.heroAttribution[36], 1);
  assert.equal(rewardCatalog.heroAttribution[15], 2);
  assert.equal(rewardCatalog.heroAttribution[1], 3);
  const round = await f.round();
  assert.equal(round.actions, 3);
  assert.equal(round.nextAt, Infinity);
  const identity = { uinY: '90001', uIdx: '80000000000000001', version: 1 };
  assert.deepEqual(f.calls, [
    ['cgi_farm_family?act=index', identity], [zxzPath, { act: 'index', ...identity }],
    ['magicquery', { act: 2010058, ...identity }], ['magicquery', { act: 2010039, ...identity }],
    [`${zxzPath}?act=open`, identity],
    [zxzPath, { act: 'setteam', teamindex: 1, herolist: chosen, ...identity }],
    ['magicexchange', { act: 2010097, showtype: 7, teamindex: 1, ods: '1,2,3', ...identity }],
  ]);
  first = false;
  f.calls.length = 0;
  assert.equal((await f.round()).actions, 1);
  assert.deepEqual(f.calls.at(-1), [zxzPath, { act: 'lockteam', ...identity }]);
});

test('诛仙阵指定守卫保序，写入结果未确认则等下次首页并尊重原有未满编队伍', async () => {
  let hasTeam = false;
  const f = zxzFixture({ mpZxzTeam1: ',8,10,7,' }, (_path, { act }) => {
    if (act === 'index') return ok({ ...zxzWindow, isJoined: 1, userData: {
      isTeamLocked: 0, ...(hasTeam ? { teamData_1: { heroList: [8, 10, 7] } } : {}),
    } });
    if (act === 'setteam') { hasTeam = true; return unknown; }
    return denied;
  });
  assert.equal((await f.round()).unresolved, true);
  assert.equal(f.calls.at(-1)[1].herolist, '8,10,7');
  f.calls.length = 0;
  assert.match((await f.round()).summary, /第 1 队人数不足/);
  assert.ok(f.calls.every(([, { act }]) => act !== 'setteam' && act !== 'lockteam'));
});

test('诛仙阵按开战七日后的北京时间 04:00 判定领奖，已领及 -105 都不会重领', async () => {
  let giftTs = 0;
  let reply = { ok: false, data: { ecode: -105 } };
  const f = zxzFixture({ mpZxzAutoReward: true }, (path, { act }) => {
    if (act === 'index') return ok({ ...zxzWindow, isJoined: 1, rewardTime: 999, userData: { isTeamLocked: 1, giftTs } });
    if (path === zxzReward) return reply;
    return denied;
  });
  f.ctx.farmNowSeconds = () => at('2026-11-13T03:59:59');
  assert.equal((await f.round()).actions, 0);
  assert.ok(f.calls.every(([path]) => path !== zxzReward));
  f.ctx.farmNowSeconds = () => at('2026-11-13T04:00:00');
  await f.round();
  assert.equal(f.calls.filter(([path]) => path === zxzReward).length, 1);
  assert.equal(f.state().rewardSeason, `${zxzStart}/${zxzEnd}`);
  reply = ok();
  await f.round();
  assert.equal(f.calls.filter(([path]) => path === zxzReward).length, 1);
  f.ctx.uId = '80000000000000002';
  giftTs = 202;
  await f.round();
  assert.equal(f.calls.filter(([path]) => path === zxzReward).length, 1);
  f.ctx.uId = '80000000000000003';
  giftTs = 0;
  f.ctx.farm.mpZxzAutoReward = false;
  await f.round();
  f.ctx.farm.mpZxzAutoReward = true;
  f.ctx.farmNowSeconds = () => zxzEnd;
  await f.round();
  assert.equal(f.calls.filter(([path]) => path === zxzReward).length, 1);
});

test('诛仙阵休战按回包日期排到北京时间 08:01，休战缓存只作用于当前账号', async () => {
  const f = zxzFixture({}, () => ({ ok: false, data: { ecode: -10, direction: '2026年11月9日开放' } }));
  assert.equal((await f.round()).nextAt, at('2026-11-09T08:01:00'));
  assert.equal(f.calls.length, 2);
  assert.equal(f.state().closedUntil, at('2026-11-09T08:01:00'));
  f.ctx.farmNowSeconds = () => at('2026-11-09T08:00:59');
  await f.round();
  assert.equal(f.calls.length, 2);
  f.ctx.uId = '80000000000000003';
  await f.round();
  assert.equal(f.calls.length, 4);
  f.ctx.farmNowSeconds = () => at('2026-11-09T08:01:00');
  await f.round();
  assert.equal(f.calls.length, 6);
});

const zxzTeam = (life, battleTimesLimit, reviveTimes = 0, totalLife = 10_000) => ({
  life, battleTimesLimit, reviveTimes, totalLife,
});
const zxzFormation = (lives, lv = 12, battleTs = at('2026-11-08T11:58:00')) => ({
  lv, battleTs, physical: lives.map(life => ({ life })),
});

function zxzCombatFixture(options, reply, localTime) {
  const f = pluginDaily({
    mpZxzEnable: true, mpZxzAutoAttack: true, mpZxzHealMode: '1', mpZxzDefaultOrder: true, ...options,
  }, reply, localTime ?? '2026-11-08T12:00:00');
  f.ctx.uId = '80000000000000001';
  return { ...f, round: () => runMagicZxz(f.ctx) };
}

test('诛仙阵先补一颗最低阶体力果，刷新后按等级自定义顺序出战并选最高星的言灵', async () => {
  let team = zxzTeam(0, 1);
  let formation = zxzFormation([30, 20, 10, 100]);
  let plain = 2;
  const f = zxzCombatFixture({ mpZxzHealMode: '2', mpZxzDefaultOrder: false, mpZxzAttackRules: '10-20|1|3,2,1' },
    (path, { act }) => {
      if (path === 'cgi_farm_family?act=index') return ok({ l_53790: 0, l_53791: 0 });
      if (act === 'index') return ok({ ...zxzWindow, isJoined: 1, addCropRatio: 1, xianzhen: formation,
        userData: { isTeamLocked: 1, maxReviveTimes: 1, teamData_1: team } });
      if (act === 2010058) return ok({ hero: [], crop: [{ crop_id: 4, crop_num: plain }, { crop_id: 8, crop_num: 9 }] });
      if (act === 2010039) return ok({ equip: [] });
      if (act === 2302001) return ok({ lv: 1 });
      if (act === 'revive') { plain--; team = zxzTeam(100, 1, 1); return ok({ teamData_1: team }); }
      if (act === 2010118) return ok({ yanlingList: [
        { YanlingId: 101, YanlingStar: 1, YanlingLevel: 100, ShowId: [71] },
        { YanlingId: 102, YanlingStar: 2, YanlingLevel: 31, ShowId: [] },
        { YanlingId: 103, YanlingStar: 2, YanlingLevel: 30, ShowId: [] },
      ] });
      if (act === 2010120) return ok();
      if (act === 'battle') {
        team = zxzTeam(0, 0, 1);
        formation = zxzFormation([30, 20, 0, 100]);
        return ok({ xianzhenData: formation, teamData_1: team });
      }
    });
  assert.equal((await f.round()).actions, 3);
  assert.deepEqual(f.calls.map(([, { act }]) => act), [
    undefined, 'index', 2010058, 2010039, 2302001, 'revive', 'index', 2010058, 2010039, 2302001, 2010118, 2010120, 'battle', 2302001,
  ]);
  const identity = { uinY: '90001', uIdx: '80000000000000001', version: 1 };
  assert.deepEqual(f.calls.find(([, { act }]) => act === 'revive'), [zxzPath, { act: 'revive', teamindex: 1, cropid: 4, num: 1, ...identity }]);
  assert.deepEqual(f.calls.find(([, { act }]) => act === 2010120), ['magicexchange', { act: 2010120, content: 102, showid: 71, ...identity }]);
  assert.deepEqual(f.calls.find(([, { act }]) => act === 'battle'), [zxzPath, { act: 'battle', teamindex: 1, lv: 12, zhenfaindex: 3, ...identity }]);
});

test('诛仙阵补满应用贵族加成，库存均不足时选择合计恢复量最大的体力果', async () => {
  const teams = [zxzTeam(0, 1, 0, 5_000), zxzTeam(0, 1, 0, 14_000)];
  const f = zxzCombatFixture({ mpZxzHealMode: '3', mpZxzDefaultOrder: false }, (path, { act, teamindex }) => {
    if (path === 'cgi_farm_family?act=index') return ok({ l_53790: 1, l_53791: 0 });
    if (act === 'index') return ok({ ...zxzWindow, isJoined: 1, addCropRatio: 1, xianzhen: zxzFormation([10, 10, 10, 10]),
      userData: { isTeamLocked: 1, maxReviveTimes: 1, teamData_1: teams[0], teamData_2: teams[1] } });
    if (act === 2010058) return ok({ hero: [], crop: [{ crop_id: 8, crop_num: 1 }, { crop_id: 6, crop_num: 1 }, { crop_id: 5, crop_num: 20 }] });
    if (act === 2010039) return ok({ equip: [] });
    if (act === 2302001) return ok({ lv: 8 });
    if (act === 'revive') {
      teams[teamindex - 1] = zxzTeam(1_000, 1, 1);
      return ok({ [`teamData_${teamindex}`]: teams[teamindex - 1] });
    }
  });
  assert.equal((await f.round()).actions, 2);
  assert.deepEqual(f.calls.filter(([, { act }]) => act === 'revive').map(([, data]) => [data.teamindex, data.cropid, data.num]), [
    [1, 8, 1], [2, 5, 20],
  ]);
});

test('诛仙阵只有超过等待时间才忽略外围血量限制，未确认挑战不重放', async () => {
  let stamp = at('2026-11-08T21:59:59');
  const f = zxzCombatFixture({
    mpZxzHealMode: '1', mpZxzMinLife: 100, mpZxzWaitEnabled: true, mpZxzWaitHour: 22,
  }, (path, { act }) => {
    if (path === 'cgi_farm_family?act=index') return ok({ l_53790: 0, l_53791: 0 });
    if (act === 'index') return ok({ ...zxzWindow, isJoined: 1, xianzhen: zxzFormation([1, 1, 1, 1]),
      userData: { isTeamLocked: 1, maxReviveTimes: 1, teamData_1: zxzTeam(20, 1) } });
    if (act === 2010058) return ok({ hero: [] });
    if (act === 2010039) return ok({ equip: [] });
    if (act === 'battle') return unknown;
  });
  f.ctx.farmNowSeconds = () => stamp;
  assert.equal((await f.round()).actions, 0);
  assert.ok(f.calls.every(([, { act }]) => act !== 'battle'));
  stamp++;
  assert.equal((await f.round()).unresolved, true);
  assert.deepEqual(f.calls.filter(([, { act }]) => act === 'battle').map(([, { zhenfaindex }]) => zhenfaindex), [2]);
});

test('诛仙阵优先让无外围次数的队伍打中阵，一队用尽补血后跳过，成功回包状态不变则暂停', async () => {
  const formation = zxzFormation([0, 10, 10, 100]);
  const team = zxzTeam(100, 0, 1);
  const f = zxzCombatFixture({ mpZxzNoAttackTeam1: true }, (path, { act }) => {
    if (path === 'cgi_farm_family?act=index') return ok({ l_53790: 1, l_53791: 0 });
    if (act === 'index') return ok({ ...zxzWindow, isJoined: 1, xianzhen: formation,
      userData: { isTeamLocked: 1, maxReviveTimes: 1, teamData_1: team, teamData_2: team } });
    if (act === 2010058) return ok({ hero: [] });
    if (act === 2010039) return ok({ equip: [] });
    if (act === 2010118) return ok({ yanlingList: [{ YanlingId: 101, YanlingStar: 9, ShowId: [72] }] });
    if (act === 'battle') return ok({ xianzhenData: formation, teamData_2: team });
  });
  assert.equal((await f.round()).unresolved, true);
  assert.deepEqual(f.calls.filter(([, { act }]) => act === 'battle').map(([, { teamindex, zhenfaindex }]) => [teamindex, zhenfaindex]), [[2, 4]]);
  assert.ok(f.calls.every(([, { act }]) => act !== 2010120));
});

test('诛仙阵破完四阵后等 wave 十分钟，全队倒地且不补血时等次日 06:01', async () => {
  let state = 'wave';
  const f = zxzCombatFixture({}, (path, { act }) => {
    if (path === 'cgi_farm_family?act=index') return ok({ l_53790: 0, l_53791: 0 });
    if (act === 'index') return ok({ ...zxzWindow, isJoined: 1,
      xianzhen: zxzFormation(state === 'wave' ? [0, 0, 0, 0] : [10, 10, 10, 10]),
      userData: { isTeamLocked: 1, maxReviveTimes: 1, teamData_1: zxzTeam(state === 'wave' ? 1 : 0, 1) } });
    if (act === 2010058) return ok({ hero: [] });
    if (act === 2010039) return ok({ equip: [] });
  });
  assert.equal((await f.round()).nextAt, at('2026-11-08T12:08:00'));
  state = 'exhausted';
  assert.equal((await f.round()).nextAt, at('2026-11-09T06:01:00'));
  assert.ok(f.calls.every(([, { act }]) => act !== 'battle' && act !== 'revive'));
});

function outfitFixture(settings = {}, initialWearer = 8) {
  const owner = '90001/80000000000000001';
  const equipment = new Map([[70, 7], [80, initialWearer]]);
  const artifacts = new Map([[111, 7], [350, 8]]);
  const presets = new Map([[7, new Map()], [8, new Map()]]);
  const artifactSlots = (id = 0) => [id, ...Array(11).fill(0)];
  let journal = EMPTY_ZXZ_OUTFIT;
  let timeout = false;
  let life = 100;
  let revived = 0;
  let swords = [10, 10, 10, 10];
  const team = () => ({ ...zxzTeam(life, 1, revived, equipment.get(70) === 7 ? 3500 : 2500), heroList: [7] });
  const initial = { owner, rows: [
    { i: 7, e: [70, 0, 0, 0], l: artifactSlots(111) },
    { i: 8, e: [initialWearer ? 80 : 0, 0, 0, 0], l: artifactSlots(350) },
  ] };
  const f = zxzCombatFixture({
    mpZxzOutfitEnable: true, mpZxzOutfit1: `80,0,0,0;${artifactSlots(350).join(',')}`, ...settings,
  }, (path, fields) => {
    const { act } = fields;
    if (path === 'cgi_farm_family?act=index') return ok({ l_53790: 0, l_53791: 0 });
    if (act === 'index') return ok({ ...zxzWindow, isJoined: 1, addCropRatio: 1, xianzhen: zxzFormation(swords),
      userData: { isTeamLocked: 1, maxReviveTimes: 1, teamData_1: team() } });
    if (act === 2010058) return ok({
      hero: Array.from(presets, ([heroIndex, schemes]) => ({
        heroIndex, lingbaoPreset: Array.from(schemes, ([presetId, indexs]) => ({ presetId, indexs })),
      })),
      lingbaos: Array.from(artifacts, ([lingbaoIndex, heroIndex]) => ({ lingbaoIndex, heroIndex, lingbaoId: 1 })),
      crop: [{ crop_id: 5, crop_num: 6 }, { crop_id: 6, crop_num: 2 }],
    });
    if (act === 2010039) return ok({ equip: Array.from(equipment, ([equipIndex, heroIndex]) => ({ equipIndex, heroIndex, equipType: 1 })) });
    if (path === 'magicexchange?act=2010105') {
      presets.get(fields.heroIndex).set(fields.presetid, fields.lingbaoindexs.split(',').map(Number));
      return ok();
    }
    if (path.startsWith('magicexchange?act=2010106')) {
      const query = new URLSearchParams(path.split('?')[1]);
      const hero = Number(query.get('heroIndex'));
      const [id] = presets.get(hero).get(Number(query.get('presetid')));
      for (const [item, wearer] of artifacts) if (wearer === hero) artifacts.set(item, 0);
      if (id) artifacts.set(id, hero);
      return ok();
    }
    if (act === 2010040) {
      assert.equal(equipment.get(fields.equipindex), fields.op === 1 ? fields.heroindex : 0);
      equipment.set(fields.equipindex, fields.op === 1 ? 0 : fields.heroindex);
      if (timeout) { timeout = false; return unknown; }
      return ok();
    }
    if (act === 'revive') { life = 100; revived++; return ok({ teamData_1: team() }); }
    if (act === 'battle') {
      assert.equal(equipment.get(80), 7);
      life = 0;
      swords = [10, 0, 10, 10];
      return ok({ xianzhenData: zxzFormation(swords), teamData_1: team() });
    }
    if (act === 2302001) return ok({ lv: 1 });
    if (act === 2010118) return ok({ yanlingList: [] });
  });
  f.ctx.magicZxzEquipment = { load: () => initial, save: () => assert.fail('换装不改写初始记录') };
  f.ctx.magicZxzOutfit = { load: () => journal, save: value => { journal = value; } };
  return { ...f, equipment, artifacts, presets, journal: () => journal, timeout: () => { timeout = true; }, down: () => { life = 0; } };
}

test('诛仙阵配置三套灵宝方案，换装出战后恢复原持有人及原先为空的槽位', async () => {
  const f = outfitFixture();
  const outcome = await f.round();
  assert.equal(outcome.unresolved, false, outcome.summary);
  assert.deepEqual([...f.equipment], [[70, 0], [80, 7]]);
  assert.deepEqual([...f.artifacts], [[111, 0], [350, 7]]);
  assert.deepEqual(f.calls.filter(([path]) => path === 'magicexchange?act=2010105')
    .map(([, fields]) => [fields.heroIndex, fields.presetid]), [[7, 1], [8, 1], [7, 2], [7, 3]]);
  assert.deepEqual(new Set(f.journal().touched), new Set([7, 8]));
  const record = await executeNativeModuleAction('mp_battles', 'zxz_record_equipment', f.ctx);
  assert.equal(record.ok, false);
  assert.match(record.message, /先恢复/);
  f.calls.length = 0;
  assert.equal((await f.round()).unresolved, false);
  assert.deepEqual([...f.equipment], [[70, 7], [80, 8]]);
  assert.deepEqual([...f.artifacts], [[111, 7], [350, 8]]);
  assert.deepEqual(f.journal(), EMPTY_ZXZ_OUTFIT);
  assert.ok(f.calls.some(([path]) => path === 'magicexchange?act=2010106&presetid=1&cmd=1&heroIndex=8'));
});

test('诛仙阵装备写入超时保留恢复记录，续跑读回后先恢复，其他账号的手动恢复不写入', async () => {
  const f = outfitFixture({ mpZxzOnlyEquip: true, mpZxzOutfit1: '80,0,0,0' });
  f.timeout();
  assert.equal((await f.round()).unresolved, true);
  assert.equal(f.journal().recover, true);
  assert.equal(f.equipment.get(70), 0);
  assert.ok(f.calls.every(([, { act }]) => act !== 'battle'));
  f.calls.length = 0;
  f.ctx.uId = '80000000000000033';
  assert.equal((await executeNativeModuleAction('mp_battles', 'zxz_restore_equipment', f.ctx)).actions, 0);
  assert.deepEqual(f.calls, []);
  assert.equal(f.journal().recover, true);
  f.ctx.uId = '80000000000000001';
  assert.equal((await f.round()).unresolved, false);
  assert.deepEqual(f.calls.map(([, { act }]) => act), [2010058, 2010039, 2010040, 2010058, 2010039]);
  assert.equal(f.equipment.get(70), 7);
  assert.deepEqual([...f.artifacts], [[111, 7], [350, 8]]);
  assert.deepEqual(f.journal(), EMPTY_ZXZ_OUTFIT);
});

test('诛仙阵脱装补满按卸装后的生命读数选体力果，恢复顺序不动灵宝', async () => {
  const f = outfitFixture({ mpZxzOnlyEquip: true, mpZxzOutfit1: '80,0,0,0', mpZxzUndressForHeal: true, mpZxzHealMode: '3' });
  f.down();
  assert.equal((await f.round()).unresolved, false);
  const effects = f.calls.filter(([, { act }]) => [2010040, 'revive', 'battle'].includes(act));
  assert.deepEqual(effects.map(([, fields]) => [fields.act, fields.op ?? fields.cropid ?? 0, fields.equipindex ?? fields.num ?? 0]), [
    [2010040, 1, 70], ['revive', 6, 2], [2010040, 1, 80], [2010040, 2, 80], ['battle', 0, 0],
  ]);
  assert.equal((await executeNativeModuleAction('mp_battles', 'zxz_restore_equipment', f.ctx)).ok, true);
  assert.deepEqual([...f.equipment], [[70, 7], [80, 8]]);
  assert.ok(f.calls.every(([path]) => !path.startsWith('magicexchange?')));
});

test('诛仙阵恢复后把原本闲置的临时装备卸回库存', async () => {
  const f = outfitFixture({ mpZxzOnlyEquip: true, mpZxzOutfit1: '80,0,0,0' }, 0);
  assert.equal((await f.round()).unresolved, false);
  assert.equal(f.equipment.get(80), 7);
  f.calls.length = 0;
  assert.equal((await executeNativeModuleAction('mp_battles', 'zxz_restore_equipment', f.ctx)).ok, true);
  assert.deepEqual([...f.equipment], [[70, 7], [80, 0]]);
  assert.deepEqual(f.calls.filter(([, { act }]) => act === 2010040).map(([, { op, equipindex }]) => [op, equipindex]),
    [[1, 80], [2, 70]]);
});

test('诛仙阵操作面板显示实际体力和次数，按原队伍顺序加载守卫及装备灵宝', async () => {
  const f = pluginDaily({ mpZxzEnable: true }, (_path, { act }) => {
    if (act === 'index') return ok({ userData: { maxReviveTimes: 3, teamData_2: {
      heroList: [8, 7], life: 60, totalLife: 80, reviveTimes: 1, battleTimesLimit: 2,
    } } });
    if (act === 2010058) return ok({ hero: [{ heroIndex: 7 }, { heroIndex: 8 }],
      lingbaos: [{ heroIndex: 7, lingbaoId: 2, lingbaoIndex: 88 }] });
    if (act === 2010039) return ok({ equip: [{ heroIndex: 8, equipType: 3, equipIndex: 55 }] });
  });
  assert.deepEqual((await readZxzPanel(f.ctx, 'teams')).rows, [{ team: 2, cells: ['2', '60', '75.00%', '1/3', '2'] }]);
  assert.equal((await readZxzTeamConfig(f.ctx, 2, false, false)).value, '8,7');
  assert.equal((await readZxzTeamConfig(f.ctx, 2, true, false)).value,
    `0,0,55,0;${Array(12).fill(0).join(',')}|0,0,0,0;${[0, 88, ...Array(10).fill(0)].join(',')}`);
  assert.equal((await readZxzTeamConfig(f.ctx, 2, true, true)).value, '0,0,55,0|0,0,0,0');
  assert.equal((await readZxzTeamConfig(f.ctx, 1, false, false)).ok, false);
  assert.ok(f.calls.every(([, { act }]) => ['index', 2010058, 2010039].includes(act)));
});

test('诛仙阵个人与全员记录按时间排序，族内排行交叉成员和昵称，积分用原版阵法系数', async () => {
  const stamp = at('2026-11-08T08:01:04');
  const other = '90071992547409955';
  const f = pluginDaily({ mpZxzEnable: true }, (_path, fields) => {
    if (fields.act === 'index') return ok();
    if (fields.act === 'manager') return ok({ member: [{ uin: 90001 }, { uin: other }] });
    if (fields.act === 2010029) return ok({ name: fields.uinlist.split(',').map(uin => ({ uin, nick: uin === '90001' ? '本账号' : '其他成员' })) });
    if (fields.act === 'getfamilybattlehistory') return ok({ logs: [
      { uin: 90001, ts: stamp - 1, lv: 12, physical: 73000, zhenfaIndex: 2, isVictory: 0 },
      { uin: other, ts: stamp, lv: 12, physical: 41100, zhenfaIndex: 3, isVictory: 1 },
      { uin: 90001, ts: stamp + 1, lv: 55, physical: 50000, zhenfaIndex: 4, isVictory: 1 },
    ] });
    if (fields.act === 'getrank') return ok({ familyUserRankList: [
      { uin: 90001, score: 5 }, { uin: other, score: 8 }, { uin: 1234, score: 100 },
    ] });
  });
  f.ctx.uId = '80000000000000001';
  assert.deepEqual((await readZxzPanel(f.ctx, 'personal')).rows.map(({ cells }) => cells), [
    ['1', '本账号', '诛仙剑', '55', '50000', '?', '已破阵', '2026-11-08 08:01:05'],
    ['2', '本账号', '戮仙剑', '12', '73000', '2', '未破阵', '2026-11-08 08:01:03'],
  ]);
  assert.deepEqual((await readZxzPanel(f.ctx, 'members')).rows[1].cells,
    ['2', '其他成员', '陷仙剑', '12', '41100', '2', '已破阵', '2026-11-08 08:01:04']);
  assert.deepEqual((await readZxzPanel(f.ctx, 'family-ranking')).rows.map(({ cells }) => cells),
    [['1', '其他成员', other, '8'], ['2', '本账号', '90001', '5']]);
  assert.deepEqual(f.calls.filter(([, { act }]) => act === 2010029).map(([, { uinlist }]) => uinlist), ['90001', other]);
});

test('诛仙阵个人榜按 physical 取前两百并查昵称，家族榜按 score 排序且显示万单位', async () => {
  const list = Array.from({ length: 205 }, (_, i) => ({ uin: 50000 + i, physical: i, score: 3000 - i }));
  const f = pluginDaily({ mpZxzEnable: true }, (_path, fields) => {
    if (fields.act === 'index') return ok();
    if (fields.type === 'user') return ok({ userRankList: list });
    if (fields.type === 'family') return ok({ familyRankList: [
      { lv: 9, name: '排低的家族', score: 5, physical: 999999 },
      { lv: 10, name: '这是十个汉字家族名称长', score: 8, physical: 23459 },
    ] });
    if (fields.act === 2010029) return ok({ name: [] });
  });
  const people = await readZxzPanel(f.ctx, 'player-ranking');
  assert.equal(people.rows.length, 200);
  assert.deepEqual(people.rows[0].cells, ['1', '50204', '50204', '204']);
  assert.deepEqual(people.rows.at(-1).cells, ['200', '50005', '50005', '5']);
  assert.equal(f.calls.find(([, { act }]) => act === 2010029)[1].uinlist.split(',').length, 200);
  const families = await readZxzPanel(f.ctx, 'families');
  assert.deepEqual(families.rows.map(({ cells }) => cells), [
    ['1', '10', '这是十个汉字家族名称', '2.3万'], ['2', '9', '排低的家族', '99.9万'],
  ]);
});

test('诛仙阵操作面板换装和卸装只改选中队伍，未启动挑战', async () => {
  const f = outfitFixture({ mpZxzOnlyEquip: true, mpZxzOutfit1: '80,0,0,0' }, 0);
  const call = action => executeNativeModuleAction('mp_battles', action, f.ctx, { team: 1 });
  assert.equal((await call('zxz_dress_team')).ok, true);
  assert.equal(f.equipment.get(80), 7);
  assert.equal((await call('zxz_undress_team')).ok, true);
  assert.equal(f.equipment.get(80), 0);
  assert.ok(f.calls.every(([, { act }]) => act !== 'battle' && act !== 'revive'));
});

test('封神商店从免费刷新到购买、回读和放生，只释放新增的同款一级守卫', async () => {
  let shops = 0;
  let rosters = 0;
  const existing = { heroId: 11, heroLevel: 1, heroIndex: 310 };
  const f = pluginDaily({ mpDailySealShop: true }, (path, { act }) => {
    if (path === 'query?act=2242001') {
      if (++shops === 1) return ok({ total: 0, vtool_coin: 2000, refreshNeedZuan: 0, heroList: [] });
      if (shops === 2) return ok({ total: 0, vtool_coin: 2000, refreshNeedZuan: 8, heroList: [
        { heroId: 11, name: '守卫甲', zuan: 1000, canBuy: 1, buy: 0, useCoinLimit: 1000 },
        { heroId: 12, zuan: 1000, canBuy: 1, buy: 1, useCoinLimit: 1000 },
      ] });
      return ok({ total: 1, vtool_coin: 1000, refreshNeedZuan: 8, heroList: [] });
    }
    if (act === 2010058) return ok({ hero: ++rosters === 1 ? [existing] : [existing,
      { heroId: 11, heroLevel: 1, heroIndex: 390 }, { heroId: 11, heroLevel: 2, heroIndex: 391 },
    ] });
    if (path === 'magicexchange?act=2010057') return ok({ pkg: [{ name: '真灵', num: 1 }] });
    if (path.startsWith('exchange?act=2242')) return ok();
  });
  assert.equal((await f.run()).actions, 3);
  assert.deepEqual(f.calls.slice(0, 8), [
    ['query?act=2242001', {}], ['exchange?act=2242003', {}], ['query?act=2242001', {}],
    ['magicquery', { act: 2010058 }], ['exchange?act=2242002', { id: 11, coin: 1000, type: 1 }],
    ['magicquery', { act: 2010058 }], ['magicexchange?act=2010057', { idxs: 390 }], ['query?act=2242001', {}],
  ]);
  assert.deepEqual(f.waits, [5000, 5000, 5000]);
  assert.ok(f.logs.includes('封神商店放生守卫 守卫甲：真灵×1'));
});

test('封神商店达上限或气韵不足停止，免费刷新回到旧列表时不重复提交', async () => {
  for (const shop of [{ total: 10, vtool_coin: 1500 }, { total: 0, vtool_coin: 999 }]) {
    const f = pluginDaily({ mpDailySealShop: true }, path => path === 'query?act=2242001'
      ? ok({ ...shop, refreshNeedZuan: 0, heroList: [] }) : undefined);
    assert.equal((await f.run()).actions, 0);
    assert.equal(f.calls.filter(([path]) => path.includes('224200')).length, 1);
  }
  const unchanged = pluginDaily({ mpDailySealShop: true }, path => {
    if (path === 'query?act=2242001') return ok({ total: 0, vtool_coin: 1000, refreshNeedZuan: 0, heroList: [] });
    if (path === 'exchange?act=2242003') return ok();
  });
  assert.equal((await unchanged.run()).actions, 1);
  assert.deepEqual(unchanged.calls.filter(([path]) => path.includes('224200')).map(([path]) => path),
    ['query?act=2242001', 'exchange?act=2242003', 'query?act=2242001']);
});

test('封神商店买入不明、守卫识别不唯一或在途关闭选项均不放生', async () => {
  for (const scenario of ['unknown', 'ambiguous', 'disabled']) {
    let rosters = 0;
    let active = true;
    const f = pluginDaily({ mpDailySealShop: true }, (path, { act }) => {
      if (path === 'query?act=2242001') return ok({ total: 9, vtool_coin: 1000, heroList: [
        { heroId: 20, zuan: 1000, canBuy: 1, buy: 0, useCoinLimit: 1000 },
      ] });
      if (act === 2010058) return ok({ hero: ++rosters === 1 ? [] : [500, 501].map(heroIndex => ({ heroId: 20, heroIndex, heroLevel: 1 })) });
      if (path === 'exchange?act=2242002') {
        if (scenario === 'disabled') active = false;
        return scenario === 'unknown' ? unknown : ok();
      }
    });
    f.ctx.magicSealShopActive = () => active;
    const result = await f.run();
    assert.equal(result.unresolved, scenario === 'unknown');
    assert.equal(result.actions, Number(scenario !== 'unknown'));
    assert.equal(rosters, scenario === 'ambiguous' ? 2 : 1);
    assert.ok(f.calls.every(([path]) => path !== 'magicexchange?act=2010057'));
  }
});

test('10 晶钻限购按原目录第九档、北京时间换日和已确认账号余额执行', async () => {
  assert.equal(rewardCatalog.saleOffer.id, 9);
  const opts = { mpDailySaleOffer: true };
  for (const [last, account, balance, date, actions] of [
    [at('2026-11-20T23:59:59'), '90001', 10, '2026-11-21T08:00:00', 1],
    [at('2026-11-21T00:00:00'), '90001', 10, '2026-11-21T08:00:00', 0],
    [0, '90002', 10, '2026-11-21T08:00:00', 0], [0, '90001', 9, '2026-11-21T08:00:00', 0],
    [0, '90001', 10, '2026-12-03T00:00:00', 0],
  ]) {
    const f = pluginDaily(opts, (path, { act }) => {
      if (act === 2106001) return ok({ l_limit_ts: last });
      if (path === 'cgi_farm_index') return ok({ user: { uinLogin: account }, jingzuan: balance });
      if (act === 2106003) return ok();
    }, date);
    assert.equal((await f.run()).actions, actions);
    if (actions) assert.deepEqual(f.calls.slice(0, 3), [
      ['query', { act: 2106001 }], ['cgi_farm_index', { mod: 'user', act: 'run', v_client: 1 }],
      ['exchange', { act: 2106003, vid: 0, id: 9, num: 1 }],
    ]);
    else assert.ok(f.calls.every(([, { act }]) => act !== 2106003));
  }
});

test('精金活动从原目录读取财务和限购，最后一天 20 点开始精金兑换并允许气韵跳过高价档', async () => {
  assert.deepEqual(rewardCatalog.gold.aura.slice(0, 1), [{ id: 1, name: '兑换道具：精金元宝x3', price: 30, vipLimit: 30, standardLimit: 15 }]);
  assert.deepEqual(rewardCatalog.gold.bullion.slice(0, 1), [{ id: 1, name: '超暗金守卫：羲和星君x1', price: 450, vipLimit: 1, standardLimit: 1 }]);
  const opts = { mpGoldEnable: true, mpGoldDailyGift: true, mpGoldAuraItems: ['6', '1'], mpGoldBullionItems: ['5'], mpGoldMinutes: 60 };
  const reply = (_path, { act }) => {
    if (act === 2101001) return ok({ vt10009: 60, vt2881: 2, qiyunlibao: [14], gaojilibao: [] });
    if (act === 2101010) return ok({ vt10009: 90 });
    if (act === 2101008 || act === 2101009) return ok();
  };
  const early = pluginDaily(opts, reply, '2026-11-25T19:59:59');
  early.ctx.qq = '90121';
  const before = await runMagicGoldActivity(early.ctx);
  assert.equal(before.nextAt, at('2026-11-25T20:00:00'));
  assert.deepEqual(early.calls, [['query', { act: 2101001 }], ['exchange', { act: 2101010 }]]);
  const ready = pluginDaily(opts, reply, '2026-11-25T20:00:00');
  ready.ctx.qq = early.ctx.qq;
  const after = await runMagicGoldActivity(ready.ctx);
  assert.equal(after.actions, 3);
  assert.deepEqual(ready.calls, [
    ['query', { act: 2101001 }], ['exchange', { act: 2101008, id: 1 }],
    ['exchange', { act: 2101009, id: 5 }], ['exchange', { act: 2101009, id: 5 }],
  ]);
});

test('精金活动分别使用会员限额，兑换未知后结束本轮写入', async () => {
  const opts = { mpGoldEnable: true, mpGoldAuraItems: ['1'], mpGoldBullionItems: ['5'] };
  const reply = (_path, { act }) => {
    if (act === 2101001) return ok({ vt10009: 70, vt2881: 5, qiyunlibao: [15], gaojilibao: [] });
    if (act === 2101008) return unknown;
    if (act === 2101009) return ok({ vt2881: 0 });
  };
  const standard = pluginDaily(opts, reply, '2026-11-25T20:00:00');
  assert.equal((await runMagicGoldActivity(standard.ctx)).actions, 1);
  assert.deepEqual(standard.calls, [['query', { act: 2101001 }], ['exchange', { act: 2101009, id: 5 }]]);
  const vip = pluginDaily(opts, reply, '2026-11-25T20:00:00');
  vip.ctx.magicGoldVip = () => true;
  assert.equal((await runMagicGoldActivity(vip.ctx)).unresolved, true);
  assert.deepEqual(vip.calls, [['query', { act: 2101001 }], ['exchange', { act: 2101008, id: 1 }]]);
});

test('互动活动守卫进阶一识别已领回包并与精金活动共享 QQ 当天记录', async () => {
  const fixture = () => {
    const f = pluginDaily({ mpGoldEnable: true, mpGoldDailyGift: true }, (_path, { act }) => {
      if (act === 2101001) return ok();
      if (act === 2101010) return { ok: false, data: { ecode: -10 } };
    }, '2026-11-24T15:00:00');
    f.ctx.qq = '90122';
    return f;
  };
  const interactive = fixture();
  const action = { activityId: 'Farm30ShouWeiJinJie', manual: true };
  await runActivitiesByDomain(interactive.ctx, 'farm', action);
  assert.deepEqual(interactive.calls, [['query', { act: 2101001 }], ['exchange', { act: 2101010 }]]);
  const plugin = fixture();
  await runMagicGoldActivity(plugin.ctx);
  assert.deepEqual(plugin.calls, [['query', { act: 2101001 }]]);
  const nextDay = fixture();
  nextDay.ctx.farmNowSeconds = () => at('2026-11-25T00:00:00');
  await runActivitiesByDomain(nextDay.ctx, 'farm', action);
  assert.deepEqual(nextDay.calls, interactive.calls);
});

test('寻宝阁按活动成本和账号钱包只抽一次，达到单池上限时只重置', async () => {
  assert.equal(rewardCatalog.treasure.costs[1], 40);
  assert.equal(rewardCatalog.treasure.resetCount, 29);
  const draw = pluginDaily({ mpXbgEnable: true, mpXbgDraws: 2, mpXbgResets: 99 }, (path) => {
    if (path === 'query?act=2259001') return ok({ curLotteryCount: 1, curResetCount: 0 });
    if (path === 'cgi_farm_index') return { ok: true, data: { code: 1, jingzuan: 40, user: { uinLogin: 90001 } } };
    if (path === 'exchange?act=2259003') return ok({ pkg: [{ name: '晶石', num: 3 }] });
  });
  assert.equal((await draw.run()).actions, 1);
  assert.deepEqual(draw.calls.slice(0, 3), [
    ['query?act=2259001', {}], ['cgi_farm_index', { mod: 'user', act: 'run', v_client: 1 }], ['exchange?act=2259003', {}],
  ]);
  assert.ok(draw.logs.includes('寻宝阁抽奖：晶石×3'));
  for (const curResetCount of [28, 29]) {
    const reset = pluginDaily({ mpXbgEnable: true, mpXbgResets: 99 }, (path) => {
      if (path === 'query?act=2259001') return ok({ curLotteryCount: 1, curResetCount });
      if (path === 'exchange?act=2259002') return ok();
    });
    assert.equal((await reset.run()).actions, Number(curResetCount === 28));
    assert.deepEqual(reset.calls.filter(([path]) => path.startsWith('exchange?')), curResetCount === 28 ? [['exchange?act=2259002', {}]] : []);
    assert.ok(reset.calls.every(([path]) => path !== 'cgi_farm_index'));
  }
});

test('寻宝阁拒绝其他账号和不足余额，过期不查询，明确失败时重新读钱包', async () => {
  for (const [uinLogin, jingzuan, date, expected] of [
    ['90002', 20, '2026-11-13T15:00:00', 0], ['90001', 19, '2026-11-13T15:00:00', 0],
    ['90001', 20, '2026-11-19T23:59:59', 1], ['90001', 20, '2026-11-20T00:00:00', 0],
  ]) {
    const f = pluginDaily({ mpXbgEnable: true }, (path) => {
      if (path === 'query?act=2259001') return ok({ curLotteryCount: 0 });
      if (path === 'cgi_farm_index') return ok({ user: { uinLogin }, jingzuan });
      return denied;
    }, date);
    assert.equal((await f.run()).actions, 0);
    assert.equal(f.calls.filter(([path]) => path === 'exchange?act=2259003').length, expected);
    if (date === '2026-11-20T00:00:00') assert.ok(f.calls.every(([path]) => !path.includes('2259001')));
    if (expected) assert.equal(f.calls.filter(([path]) => path === 'cgi_farm_index').length, 2);
  }
});

test('寻宝阁按原版安排两秒续派、午夜后第一秒、首页失败一分钟或常规间隔', async () => {
  const current = '2026-11-13T23:59:57';
  const time = at(current);
  const opts = { mpXbgEnable: true, mpXbgMinutes: 5 };
  const draw = pluginDaily(opts, (path) => {
    if (path === 'query?act=2259001') return ok({ curLotteryCount: 0, curResetCount: 0 });
    if (path === 'cgi_farm_index') return ok({ user: { uinLogin: 90001 }, jingzuan: 20 });
    if (path === 'exchange?act=2259003') return ok();
  }, current);
  assert.equal((await runMagicPoolTreasureRound(draw.ctx)).nextAt, time + 2);
  const full = pluginDaily(opts, () => ok({ curLotteryCount: 1, curResetCount: 0 }), current);
  assert.equal((await runMagicPoolTreasureRound(full.ctx)).nextAt, at('2026-11-14T00:00:01'));
  const invalid = pluginDaily(opts, () => denied, current);
  assert.equal((await runMagicPoolTreasureRound(invalid.ctx)).nextAt, time + 60);
  const expired = pluginDaily(opts, () => denied, '2026-11-20T00:00:00');
  assert.equal((await runMagicPoolTreasureRound(expired.ctx)).nextAt, at('2026-11-20T00:05:00'));
  assert.deepEqual(expired.calls, []);
});

test('寻宝阁扣费写入待确认时先只读恢复，新首页计数变化才允许下一笔', async () => {
  const current = '2026-11-13T15:00:00';
  const opts = { mpXbgEnable: true, mpXbgDraws: 2, mpXbgResets: 1 };
  let count = 0;
  let outcome = unknown;
  const f = pluginDaily(opts, (path) => {
    if (path === 'query?act=2259001') return ok({ curLotteryCount: count, curResetCount: 0 });
    if (path === 'cgi_farm_index') return ok({ user: { uinLogin: 90001 }, jingzuan: 60 });
    if (path === 'exchange?act=2259003') return outcome;
  }, current);
  const initial = await runMagicPoolTreasureRound(f.ctx);
  assert.equal(initial.nextAt, at(current) + 2);
  assert.deepEqual(initial.pending, { draws: 0, resets: 0 });
  f.calls.length = 0;
  const same = await runMagicPoolTreasureRound(f.ctx, initial.pending);
  assert.equal(same.nextAt, at(current) + 60);
  assert.deepEqual(f.calls, [['query?act=2259001', {}]]);
  count = 1;
  outcome = ok();
  const recovered = await runMagicPoolTreasureRound(f.ctx, same.pending);
  assert.equal(recovered.actions, 1);
  assert.equal(recovered.pending, undefined);
});

test('寻宝阁账号时钟独立续派，手动合并在途任务，停工期间随后到期不读取', async () => {
  let seconds = at('2026-11-13T15:00:00');
  let working = true;
  let draws = 0;
  let releaseFirst;
  const first = new Promise(resolve => { releaseFirst = resolve; });
  const f = pluginDaily({ mpXbgEnable: true, mpXbgDraws: 2, mpXbgMinutes: 120 }, (path) => {
    if (path === 'query?act=2259001') return ok({ curLotteryCount: draws, curResetCount: 0 });
    if (path === 'cgi_farm_index') return ok({ user: { uinLogin: 90001 }, jingzuan: 100 });
    if (path === 'exchange?act=2259003') return ++draws === 1 ? first : ok();
  });
  f.ctx.farmNowSeconds = () => seconds;
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: f.ctx.farm, gamedata: { magicPoolRewards: rewardCatalog }, ranchAuthRevision: 1,
    session: { loggedIn: true }, nativeCtx: () => f.ctx, farmNowSec: () => seconds,
    workGate: () => () => working, canWork: () => working, noteAction() {}, log() {},
  });
  const job = worker.runMagicTreasureClock();
  assert.ok(job);
  assert.strictEqual(worker.runMagicTreasureClock(true), job);
  assert.equal(worker.runMagicTreasureClock(), undefined);
  releaseFirst(ok());
  assert.equal((await job).actions, 1);
  seconds++;
  assert.equal(worker.runMagicTreasureClock(), undefined);
  seconds++;
  working = false;
  assert.equal(worker.runMagicTreasureClock(), undefined);
  working = true;
  assert.equal((await worker.runMagicTreasureClock()).actions, 1);
  assert.equal(draws, 2);
});

test('仙皇点将选择后缀最大的正库存道具，先五连抽再单抽，缺少总开关不派发', async () => {
  const options = { mpXhdjEnable: true, mpXhdjFive: true, mpXhdjSingle: true };
  const reply = (path, { act }) => {
    if (act === 2054001) return ok({ vt1868: 400, vt2470: 120, vt2560: '6', vt2660: 0, tool: 777 });
    if (act === 2054002) return ok();
  };
  const active = pluginDaily(options, reply);
  assert.equal((await active.run()).actions, 2);
  assert.deepEqual(active.calls.slice(0, 3), [
    ['query', { act: 2054001 }], ['exchange', { act: 2054002, ci: 5 }], ['exchange', { act: 2054002, ci: 1 }],
  ]);
  const disabled = pluginDaily({ ...options, mpXhdjEnable: false }, reply);
  await disabled.run();
  assert.ok(disabled.calls.every(([, { act }]) => act !== 2054001));
  const refused = pluginDaily(options, (path, params) => params.act === 2054002 ? denied : reply(path, params));
  await refused.run();
  assert.deepEqual(refused.calls.filter(([, { act }]) => act === 2054002), [['exchange', { act: 2054002, ci: 5 }]]);
});

test('魔法池 L 最后一天中午启用选中物品兑换，使用抽奖后的两种余额与限购', async () => {
  assert.deepEqual(rewardCatalog.summon.gifts.map(({ id, price, limit }) => [id, price, limit]), [
    [1, 2, 3], [2, 1, 3], [3, 1, undefined], [4, 5, undefined], [5, 2, undefined], [6, 1, undefined],
  ]);
  const opts = { mpXhdjEnable: true, mpXhdjFive: true, mpXhdjExchange: true, mpXhdjExchangeTime: '2',
    mpXhdjExchangeItems: ['g5', 'g1', 'g2', 'g3', 'g6', 'g7'] };
  const reply = (_path, { act }) => {
    if (act === 2054001) return ok({ vt2577: 5, vt1868: 0, vt1869: 0, l_limit1: 2, l_limit2: 3 });
    if (act === 2054002) return ok({ vt1868: 4, vt1869: 3 });
    if (act === 2054003) return ok();
  };
  const early = pluginDaily(opts, reply, '2026-12-09T11:59:59');
  await early.run();
  assert.ok(early.calls.every(([, { act }]) => act !== 2054003));
  const ready = pluginDaily(opts, reply, '2026-12-09T12:00:00');
  assert.equal((await ready.run()).actions, 6);
  assert.deepEqual(ready.calls.filter(([, { act }]) => act === 2054002 || act === 2054003).map(([, fields]) => fields), [
    { act: 2054002, ci: 5 }, { act: 2054003, id: 5 }, { act: 2054003, id: 1 },
    { act: 2054003, id: 3 }, { act: 2054003, id: 3 }, { act: 2054003, id: 6 },
  ]);
});

test('魔法池 L 即时兑换可独立执行，拒绝停止该档，未知写入结束本轮', async () => {
  const opts = { mpXhdjEnable: true, mpXhdjExchange: true, mpXhdjExchangeTime: '1', mpXhdjExchangeItems: ['g2', 'g1', 'g3'] };
  const f = pluginDaily(opts, (_path, { act, id }) => {
    if (act === 2054001) return ok({ vt1868: 5, l_limit1: 0, l_limit2: 2 });
    if (act === 2054003) return id === 2 ? denied : unknown;
  });
  assert.equal((await f.run()).unresolved, true);
  assert.deepEqual(f.calls, [
    ['query', { act: 2054001 }], ['exchange', { act: 2054003, id: 2 }], ['exchange', { act: 2054003, id: 1 }],
  ]);
});

test('互动活动只在抽奖设置有效时带 ci 单抽，20 点后以兑换回包余额决定下一档', async () => {
  const opts = { activityAutoLottery: true, actXianhuangBet: true, activityAutoExchange: true, actXianhuangExchange: true };
  const reply = (_path, { act, id }) => {
    if (act === 2054001) return ok({ vt2300: 1, vt2500: 99, vt1868: 0, vt1869: 0, l_limit1: 2, l_limit2: 3 });
    if (act === 2054002) return ok({ vt2300: 0, vt1868: 2, vt1869: 2 });
    if (act === 2054003 && id === 1) return ok({ vt1868: 0, vt1869: 2 });
    if (act === 2054003 && id === 5) return ok({ vt1868: 0, vt1869: 0 });
  };
  const activity = { activityId: 'Farm30XianHuangDianJiang', manual: true };
  const early = pluginDaily(opts, reply, '2026-12-09T19:59:59');
  assert.equal((await runActivitiesByDomain(early.ctx, 'farm', activity)).actions, 1);
  assert.deepEqual(early.calls, [['query', { act: 2054001 }], ['exchange', { act: 2054002, ci: 1 }]]);
  const ready = pluginDaily(opts, reply, '2026-12-09T20:00:00');
  assert.equal((await runActivitiesByDomain(ready.ctx, 'farm', activity)).actions, 3);
  assert.deepEqual(ready.calls, [...early.calls, ['exchange', { act: 2054003, id: 1 }], ['exchange', { act: 2054003, id: 5 }]]);
  const disabled = pluginDaily({ ...opts, actXianhuangBet: false, actXianhuangExchange: false }, reply, '2026-12-09T20:00:00');
  assert.equal((await runActivitiesByDomain(disabled.ctx, 'farm', activity)).actions, 0);
  assert.deepEqual(disabled.calls, [['query', { act: 2054001 }]]);
});

test('贵族礼检查领取标记，晶石商店检查北京时间和免费次数，充晶钻好礼按回包档位领取', async () => {
  const opts = { mpDailyNobleGift: true, mpDailyCrystalRefresh: true, mpDailyRechargeGift: true, mpDailyYanlingGift: true };
  const reply = (_path, { act, __gact }) => {
    if (act === 2302001) return ok({ drawday: 0, lv: 3 });
    if (act === 2010022) return ok({ free: 1 });
    if (__gact === 1014001) return ok({ cost_qb: 5, package_status: [
      { tid: 7, get_time: 0, package_condition: { costqb: 3 } }, { tid: 8, get_time: 0, package_condition: { costqb: 6 } },
      { tid: 9, get_time: 2, package_condition: { costqb: 1 } }, { tid: 10, get_time: 0 },
    ] });
    if (act === 2302002 || act === 2010023 || __gact === 1014002) return ok();
  };
  const f = pluginDaily(opts, reply, '2026-11-13T16:00:00');
  assert.equal((await f.run(false)).actions, 3);
  assert.deepEqual(f.calls.slice(0, 6), [
    ['query', { act: 2302001 }], ['exchange', { act: 2302002, id: 1 }],
    ['magicquery', { act: 2010022 }], ['magicexchange', { act: 2010023 }],
    ['query', { __gact: 1014001 }], ['exchange', { __gact: 1014002, pack_id: 7 }],
  ]);
  const early = pluginDaily(opts, reply, '2026-11-13T15:59:59');
  await early.run();
  assert.ok(early.calls.some(([, { act }]) => act === 2313001));
  assert.ok(early.calls.every(([, { act }]) => act !== 2010022 && act !== 2010023 && act !== 2242001));
});

test('寻宝阁扣费结果未知时停在该笔，仙皇抽奖和其他日常不继续派发', async () => {
  const f = pluginDaily({ mpXbgEnable: true, mpXhdjEnable: true, mpXhdjSingle: true, mpDailyNobleGift: true }, (path) => {
    if (path === 'query?act=2259001') return ok({ curLotteryCount: 0 });
    if (path === 'cgi_farm_index') return ok({ user: { uinLogin: 90001 }, jingzuan: 20 });
    return unknown;
  });
  assert.equal((await f.run()).unresolved, true);
  assert.deepEqual(f.calls.map(([path]) => path), ['query?act=2259001', 'cgi_farm_index', 'exchange?act=2259003']);
});

function pluginRewards(options, getReply, time = at('2026-12-07T15:00:00')) {
  const calls = [];
  const logs = [];
  const context = {
    farm: { mpAutoWeekGifts: true, mpAutoWeek1Gift: true, mpAutoWeek2Gift: true, ...options },
    magicPoolRewards: rewardCatalog,
    farmNowSeconds: () => time,
    log: (_, message) => logs.push(message),
    cgi: { async callShark(channel, path, params) {
      assert.equal(channel, 'nc');
      calls.push([path, params.act, params.id]);
      return getReply(path, params) ?? denied;
    } },
  };
  return { calls, logs, context, run: () => runMagicPoolFullExtras(context) };
}

test('插件按原版回读言灵日奖并按配置领奖，周礼包只领取已达条件的第四档', async () => {
  let yanlingReads = 0;
  assert.equal(rewardCatalog.yanlingTasks.task1.length, 5);
  assert.deepEqual(rewardCatalog.xuanyuan.daily, [5, 10, 15]);
  const run = pluginRewards({}, (_path, { act }) => {
    if (act === 2313001) return ++yanlingReads === 1 ? ok({
      day: 1, missionList: [{ id: 4, status: 2 }, { id: 1, status: 2 }, { id: 2, status: 1 }, { id: 5, status: 2 }],
      topMissionList: [{ id: 1, status: 1 }],
    }) : ok({ day: 1, topMissionList: [{ id: 1, status: 2 }] });
    if (act === 2010058) return ok({ totalStar: 10, xgaward: 1 });
    if (act === 2299001) return ok({ status: 0, expiretime: 100 });
    if (act === 2309001) return ok({ daycount: 15, dayaward: 10, weekscore: 1400, weekaward: 100, rankaward: 0, lastrank: 8 });
    if (act === 2141001) {
      const gifts = Array.from({ length: 8 }, () => []);
      gifts[7] = [{ package: [{ name: '科技礼包' }] }];
      return ok({ week: 2, cost_list: [1, 2, 3, 4], yuanbao: '4', l_draw: 0, gifts });
    }
    return ok({ pkg: [{ name: '晶石', num: 2 }] });
  });
  const result = await run.run();
  assert.deepEqual(run.calls, [
    ['query', 2313001, undefined], ['exchange', 2313002, 1], ['exchange', 2313002, 4],
    ['query', 2313001, undefined], ['exchange', 2313003, 1],
    ['magicquery', 2010058, undefined], ['magicexchange', 2010098, undefined],
    ['query', 2299001, undefined], ['exchange', 2299002, undefined],
    ['magicquery', 2309001, undefined], ['magicexchange', 2309004, 1], ['magicexchange', 2309004, 3],
    ['magicexchange', 2309002, 1], ['magicexchange', 2309002, 2], ['magicexchange', 2309002, 4],
    ['magicexchange', 2309003, undefined], ['query', 2141001, undefined], ['exchange', 2141002, 4],
  ]);
  assert.equal(result.actions, 12);
  assert.ok(run.logs.includes('气韵福袋：晶石×2'));
});

test('插件周礼包遵守场次和领取标记，未知领奖回包不再派发', async () => {
  const makeWeek = (l_draw) => ok({ week: 2, cost_list: [1, 2, 3, 4], yuanbao: 4, l_draw,
    gifts: Array.from({ length: 8 }, (_, index) => index === 7 ? [{ package: [{ name: '天命礼包' }] }] : []),
  });
  for (const [options, time, week, queried] of [
    [{}, at('2026-12-08T00:00:00'), makeWeek(0), false],
    [{ mpAutoWeek2Gift: false }, undefined, makeWeek(0), true],
    [{}, undefined, makeWeek(8), true],
  ]) {
    const run = pluginRewards(options, (_path, { act }) => act === 2141001 ? week : denied, time);
    assert.equal((await run.run()).actions, 0);
    assert.equal(run.calls.some(([, act]) => act === 2141001), queried);
    assert.ok(!run.calls.some(([, act]) => act === 2141002));
  }
  const run = pluginRewards({}, (_path, { act }) => act === 2313001
    ? ok({ day: 1, missionList: [{ id: 1, status: 2 }, { id: 2, status: 2 }] }) : unknown);
  assert.match((await run.run()).summary, /领奖结果未确认/);
  assert.deepEqual(run.calls, [['query', 2313001, undefined], ['exchange', 2313002, 1]]);
});

test('胜利奖励返回时跨过 20 点，按提交时刻判断当日道具并保留零数量明细', async () => {
  let seconds = at('2026-12-07T19:59:59');
  const stamp = at('2026-12-07T09:00:00');
  const state = fixture({ history: [{ isVictory: 1, stamp: 13 }], mDay: [{ leftTool: 1, stamp }] },
    ok({ pkg: [{ name: '晶石', num: '05' }, { name: '道具', num: 0 }] }), ok({ ecode: '00' }));
  const send = state.ctx.cgi.callNCOnce;
  state.ctx.cgi.callNCOnce = async (...args) => { const reply = await send(...args); seconds++; return reply; };
  await claimDesktopMagicHistory(state.ctx, () => seconds);
  assert.deepEqual(state.calls, [
    ['NCMPHistory', {}], ['NCMPPickUp', { key: 13, ty: 2 }], ['NCMPPickUp', { key: stamp, ty: 1 }],
  ]);
  assert.deepEqual(state.received, [['魔法池拾取奖励', '魔法池拾取奖励 晶石×5 道具×0 ']]);
});

test('积分宝箱拒绝非标准零码，成功礼包按回包顺序保留数量文本', async () => {
  const state = fixture({ score: 12, score_ex_flag: 0 },
    ok({ ecode: '00' }), ok({ pkg: [{ name: '晶石', num: '005' }, { name: '道具', num: 0 }] }), ok());
  await claimDesktopMagicMissions(state.ctx);
  assert.deepEqual(state.received, [
    ['魔法池积分宝箱 #2', '魔法池每日任务领取奖励：晶石×005 道具×0 '],
    ['魔法池积分宝箱 #3', '魔法池每日任务领取奖励：'],
  ]);
  const vip = fixture({ ecode: '-0', drawday: 0 });
  await claimDesktopMagicVip(vip.ctx);
  assert.deepEqual(vip.calls, [['NCMPVIPHome', {}]]);
});

test('成功首页中缺失或为 null 的积分箱和日礼标记按零处理', async () => {
  for (const flag of [undefined, null]) {
    const mission = fixture({ score: 8, score_ex_flag: flag }, ok(), ok());
    await claimDesktopMagicMissions(mission.ctx);
    assert.deepEqual(mission.calls, [['NCMPMissionHome', {}], ['NCMPMissionBox', { id: 1 }], ['NCMPMissionBox', { id: 2 }]]);
    const vip = fixture({ drawday: flag }, ok());
    await claimDesktopMagicVip(vip.ctx);
    assert.deepEqual(vip.calls, [['NCMPVIPHome', {}], ['NCMPVIPDayGift', {}]]);
  }
  const failed = fixture({});
  failed.ctx.cgi.callNC = async () => ({ ok: false, data: { ecode: 0 } });
  assert.deepEqual(await claimDesktopMagicVip(failed.ctx), { claimed: false });
  assert.deepEqual(failed.calls, []);
});

test('任务计数数组中的布尔值与 null 按原版整数读取，未返回的行不生成领奖请求', async () => {
  const state = fixture({
    mission_complete_times_list: [true, 2, null, 1],
    mission_ex_times_list: [false, true, null],
  }, ok(), ok());
  await claimDesktopMagicMissions(state.ctx);
  assert.deepEqual(state.calls, [
    ['NCMPMissionHome', {}], ['NCMPMissionGift', { id: 1 }], ['NCMPMissionGift', { id: 12 }],
  ]);
});

test('积分箱标记取低 32 位，逐档按有符号余数决定领取', async () => {
  for (const [flag, tiers] of [[101, [2]], [10, [1, 3]], [-1, [1, 2, 3]],
    ['4294967297', [2, 3]], ['2147483648', [1, 2, 3]]]) {
    const state = fixture({ score: 12, score_ex_flag: flag }, ...tiers.map(() => ok()));
    await claimDesktopMagicMissions(state.ctx);
    assert.deepEqual(state.calls, [['NCMPMissionHome', {}], ...tiers.map(id => ['NCMPMissionBox', { id }])]);
  }
});
