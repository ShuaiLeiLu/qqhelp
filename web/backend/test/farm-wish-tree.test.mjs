import assert from 'node:assert/strict';
import { test } from 'node:test';
import { FARM_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { parseOtherXml } from '../src/qq/gamedata.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { runDesktopWishClock, runDesktopWishTree } from '../src/workers/modules/wishTree.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const unavailable = { ok: false, data: null, raw: '', message: '' };
const success = { ok: true, data: { ecode: 0 }, raw: '', message: 'ok' };
const confirmedHome = (home) => ({ ...success, data: { ...home, ecode: 0 } });
const readyToPlant = {
  ecode: 0,
  status: '0',
  star_lv: '5',
  gift_list: [{ id: 70, type: 1 }, { id: '312', type: '3' }, { id: 315, type: 3 }],
};

const now = 1_700_000_000;
const actor = { uIdx: '800001', uinY: '900001' };
const ownTarget = { ...actor, ownerId: actor.uIdx, uinX: actor.uinY };

async function wishActions(rawWish, options = {}, plantReply = success, scenario = {}) {
  const calls = [];
  const pages = [...(scenario.pages ?? [])];
  const drawReplies = [...(scenario.drawReplies ?? [])];
  async function write(action, params) {
    if (action === 'NCPlantWish') {
      calls.push({ action, params });
      return plantReply;
    }
    if (['NCTreeStar', 'NCWishPool', 'NCOpenWishPool'].includes(action)) {
      calls.push({ action, params });
      if (action === 'NCTreeStar' && params.type === 1 && scenario.wandReply) return scenario.wandReply;
      if (action === 'NCWishPool') return drawReplies.shift() ?? scenario.drawReply ?? success;
      return success;
    }
    return unavailable;
  }
  const cgi = new Proxy({
    wishHarvest: async () => {
      calls.push({ action: 'NCHarvWish', params: ownTarget });
      return scenario.harvestReply ?? success;
    },
    blessFarmWish: async (ownerId, uinX) => {
      calls.push({ action: 'NCHelpWish', params: { ...actor, ownerId, uinX } });
      return scenario.blessReply ?? success;
    },
    getWishIndex: async (uId) => {
      calls.push({ action: 'NCGetWish', params: { uId } });
      return pages.shift() ?? scenario.refreshed ?? unavailable;
    },
    callNC: write,
    callNCOnce: write,
  }, { get: (target, name) => target[name] ?? (async () => unavailable) });

  const context = {
    cgi, uId: actor.uIdx, qq: actor.uinY, nick: '农场主人', options: { ...FARM_DEFAULTS, ...options }, snapshot: rawWish,
    check: (reply) => !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil,
    onHome: (home) => scenario.views?.push(home),
    log: message => scenario.logs?.push(message), noteAction() {},
  };
  if (scenario.clock) {
    await runDesktopWishClock({
      ...context, clock: scenario.clock,
      farmUser: scenario.rawFarmIndex?.user, now: () => now,
      eventActive: () => scenario.eventActive ?? false,
    });
    return calls;
  }
  assert.equal(await runDesktopWishTree(context), true);
  return calls;
}

function clockActions(home, options = {}, scenario = {}) {
  return wishActions(home, options, success, { ...scenario, clock: scenario.clock ?? {} });
}

const plant = { action: 'NCPlantWish', params: { ...ownTarget, id: 312, idlist: '312_312_312' } };
const bless = { action: 'NCHelpWish', params: ownTarget };
const reread = { action: 'NCGetWish', params: { uId: '800001' } };

test('关掉祝福只阻止自家祝福，仍按首页的礼物类型和星级许愿', async () => {
  assert.deepEqual(await wishActions(readyToPlant, { noToSelfWish: true }), [plant]);
  assert.deepEqual(await wishActions(readyToPlant), [plant, bless]);
});

test('许愿回包失败或没有确认成功时不祝福', async () => {
  assert.deepEqual(await wishActions(readyToPlant, {}, unavailable), [plant]);
  assert.deepEqual(await wishActions(readyToPlant, {}, { ...success, data: {} }), [plant]);
});

test('新愿望祝福后直接满愿，收获确认才重入首页并处理新星池状态', async () => {
  const harvest = { action: 'NCHarvWish', params: ownTarget };
  const blessReply = { ...success, data: { ecode: 0, self_status: 4 } };
  assert.deepEqual(await wishActions(readyToPlant, {}, success, { blessReply, harvestReply: unavailable }), [plant, bless, harvest]);
  const home = { status: 0, star_lv: 2, star_exp: 250, star_limit: 0, vstar: 50 };
  assert.deepEqual(await wishActions(readyToPlant, { wishPool: 'advanceOnly' }, success, {
    blessReply,
    pages: [confirmedHome(home), confirmedHome({ ...home, star_exp: 300, star_lv: 3, vstar: 0 })],
  }), [plant, bless, harvest, reread, upgrade(50), reread]);
});

test('关掉许愿只阻止新愿望，状态为 3 或 4 且达到祝福次数时仍收获', async () => {
  assert.deepEqual(await wishActions(readyToPlant, { noMakeWish: true }), []);
  const harvest = [{ action: 'NCHarvWish', params: ownTarget }, reread];
  assert.deepEqual(await wishActions({ ecode: 0, status: 3, w_num: '5', max_wish: 5 }, { noMakeWish: true }), harvest);
  assert.deepEqual(await wishActions({ ecode: 0, status: 4, w_num: 6, max_wish: 5 }), harvest);
  assert.deepEqual(await wishActions({ ecode: 0, status: 3, w_num: 1, max_wish: 5 }), []);
  assert.deepEqual(await wishActions({ ecode: 0, status: 4, w_num: 0, max_wish: 0 }), []);
});

test('首页状态、礼物类型或星级缺失时不猜测写入参数', async () => {
  assert.deepEqual(await wishActions(null), []);
  assert.deepEqual(await wishActions({ ...readyToPlant, ecode: -1 }), []);
  assert.deepEqual(await wishActions({ ...readyToPlant, status: '' }), []);
  assert.deepEqual(await wishActions({ ...readyToPlant, star_lv: undefined }), []);
  assert.deepEqual(await wishActions(readyToPlant, { wishGift: 'fishFoodFirst' }), [reread]);
});

const picked = { ecode: 0, status: 2, starlist: [8, '10'], tool: 1, freeStarTime: now - 21600 };
const roll = { action: 'NCWishPool', params: { ...actor, id: 1 } };
const upgrade = (num) => ({ action: 'NCOpenWishPool', params: { ...actor, num } });
const collect = (type, id) => ({
  action: 'NCTreeStar',
  params: id === undefined ? { ...actor, type } : { ...actor, type, id },
});

test('魔法棒开关只选择 type=1，关掉仍按免费时间摘最后一个空位', async () => {
  assert.deepEqual(await clockActions(picked, { noAllStars: true, wishPool: 'keepOnly' }), [collect(1), reread]);
  assert.deepEqual(await clockActions(picked, { noAllStars: false }), []);
  const due = { ...picked, tool: 0, freeStarTime: now - 28801 };
  assert.deepEqual(await clockActions(due, { noAllStars: true, wishPool: 'keepOnly' }), [collect(0, 9), reread]);
  assert.deepEqual(await clockActions(due, { wishPool: 'none' }), [collect(0, 9), reread]);
  assert.deepEqual(await clockActions({ ...due, starlist: [1, 2, 3, 4, 5, 6, 7, 8, 9, 10] }), []);
  assert.deepEqual(await wishActions(due), []);
});

test('按原版时间窗口处理免费摘星和活动摘星', async () => {
  const window = { rawFarmIndex: { user: { last_t: now + 60 } } };
  assert.deepEqual(await clockActions(picked, {}, window), []);
  assert.deepEqual(await clockActions({ ...picked, freeStarTime: now - 21601 }, {}, window), [collect(0, 9), reread]);
  assert.deepEqual(await clockActions({ ...picked, freeStarTime: now - 28800 }), []);
  const event = { ...picked, allStarsTimes: '0', tool: 0 };
  assert.deepEqual(await clockActions(event), []);
  assert.deepEqual(await clockActions(event, {}, { eventActive: true }), [collect(1), reread]);
});

test('魔法棒明确被拒绝才回落普通摘星，频率提醒和超时不追加请求', async () => {
  const options = { noAllStars: true };
  const failure = { ...unavailable, data: { ecode: -1 } };
  assert.deepEqual(await clockActions(picked, options, { wandReply: failure }), [collect(1), collect(0, 9), reread]);
  assert.deepEqual(await clockActions(picked, options, { wandReply: unavailable }), [collect(1), reread]);
  assert.deepEqual(await clockActions(picked, options, { wandReply: { ...failure, message: '操作频繁，请稍后再试' } }), [collect(1), reread]);
  assert.deepEqual(await clockActions(picked, options, { wandReply: { ...failure, data: { ecode: -10000 } } }), [collect(1), reread]);
});

test('自家祝福严格超过服务器截止点，限状态 2/3、十次内且未停用', async () => {
  const ready = { ecode: 0, status: 2, self: 9, self_lasttime: now - 1 };
  assert.deepEqual(await clockActions(ready), [bless, reread]);
  assert.deepEqual(await clockActions({ ...ready, status: 3, self: '0' }), [bless, reread]);
  assert.deepEqual(await clockActions({ ...ready, self_lasttime: now }), []);
  assert.deepEqual(await clockActions({ ...ready, self_lasttime: 0 }), []);
  assert.deepEqual(await clockActions({ ...ready, self: 10 }), []);
  assert.deepEqual(await clockActions({ ...ready, status: 4 }), []);
  assert.deepEqual(await clockActions(ready, { noToSelfWish: true }), []);
});

test('摘星回读后的到期祝福返回满愿时立即收获，使用祝福回包的成长数据', async () => {
  const home = { ...picked, self: 9, self_lasttime: now - 1 };
  const views = [];
  const logs = [];
  assert.deepEqual(await clockActions(home, { noAllStars: true, noMakeWish: true }, {
    pages: [confirmedHome({ ...home, status: 3, starlist: [8, 9, 10] }), confirmedHome({ status: 0, lv: 12, grow: 215 })],
    blessReply: { ...success, data: { ecode: 0, self_status: 4, self_lv: 12, self_grow: 216, self_next_lv: 300, gift_type: 30, gift_num: 7 } },
    views, logs,
  }), [collect(1), reread, bless, { action: 'NCHarvWish', params: ownTarget }, reread]);
  assert.ok(logs.includes('给 【农场主人】 的农场许愿树祝福 经验+7 自家许愿树(12级)成长值216/300'));
  assert.ok(views.some(({ grow, status }) => grow === 215 && status === 0));
});

test('祝福分支的收获回包未知且首页仍是同一满愿时不在回读后重发收获', async () => {
  const home = { ecode: 0, status: 3, self: 9, self_lasttime: now - 1 };
  assert.deepEqual(await clockActions(home, {}, {
    blessReply: { ...success, data: { ecode: 0, self_status: 4 } },
    harvestReply: unavailable,
    refreshed: confirmedHome({ ...home, status: 4, w_num: 7, max_wish: 7 }),
  }), [bless, { action: 'NCHarvWish', params: ownTarget }, reread]);
});

test('相同摘星时点与祝福时点在回包未知或首页未变更时只提交一轮', async () => {
  const clock = {};
  const home = { ...picked, self: 9, self_lasttime: now - 1 };
  const options = { noAllStars: true, wishPool: 'none' };
  assert.deepEqual(await clockActions(home, options, { clock, refreshed: confirmedHome(home), blessReply: unavailable }),
    [collect(1), reread, bless, reread]);
  assert.deepEqual(await clockActions(home, options, { clock }), []);
  assert.deepEqual(await clockActions({ ...home, self: 0, self_lasttime: now - 2 }, options, { clock }), [bless, reread]);
});

test('摘星后的首页明确拒绝才使原祝福状态失效，空回包保留已到期祝福', async () => {
  const home = { ...picked, self: 9, self_lasttime: now - 1 };
  const options = { noAllStars: true, wishPool: 'none' };
  const rejected = { ...success, data: { ecode: '-204' } };
  assert.deepEqual(await clockActions(home, options, { refreshed: rejected }), [collect(1), reread]);
  assert.deepEqual(await clockActions(home, options, { refreshed: unavailable }), [collect(1), reread, bless, reread]);
  assert.deepEqual(await clockActions(home, options, { refreshed: { ...unavailable, banUntil: now + 1200 } }), [collect(1), reread]);
});

test('自家和好友普通首页错误只置自家状态 100，登记回包与摘星快照独立', async () => {
  const calls = [];
  const home = { ...picked, lv: 3, grow: 181, star_lv: 4, self: 9, self_lasttime: now - 1 };
  const rejected = { ...success, data: { ecode: '-204' } };
  let response = rejected;
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { loggedIn: true, uId: actor.uIdx, qq: actor.uinY, now: () => now * 1000 },
    ranchAuthRevision: 1, lastRawWish: home, wishClock: {}, wishQueue: Promise.resolve(),
    farm: { ...FARM_DEFAULTS, noAllStars: true, noMakeWish: true, wishPool: 'none' },
    farmFrequency: { observe() {} }, farmDaily: { observe() {} }, farmEngine: new FarmEngine(),
    status: { farm: { wish: { level: 3, grow: 181, costStar: 0 } } },
    gamedata: { wishStarEventActive: () => false }, workGate: () => () => true, log() {}, noteAction() {},
    cgi: {
      async getWishIndex(uId) { calls.push({ action: 'NCGetWish', params: { uId } }); return response; },
      async callNCOnce(action, params) { calls.push({ action, params }); return success; },
      async blessFarmWish() { calls.push(bless); return success; },
    },
  });
  worker.observeFarmNativeReply('NCGetWish', rejected, { ownerId: actor.uIdx, reg: 1 });
  assert.equal(worker.lastRawWish.status, 2);
  worker.observeFarmNativeReply('NCGetWish', rejected, { ownerId: '9007199254740993' });
  assert.deepEqual(worker.lastRawWish, { ...home, status: 100 });
  await worker.refreshWishHome(actor.uIdx, 1);
  assert.deepEqual(worker.lastRawWish, { ...home, status: 100 });
  assert.equal(worker.status.farm.wish.grow, 181);
  await worker.checkFarmWishClock();
  assert.deepEqual(calls.splice(0), [reread, collect(1), reread]);

  response = confirmedHome({ ...home, starlist: Array.from({ length: 10 }, (_, i) => i + 1) });
  await worker.refreshWishHome(actor.uIdx, 1);
  assert.equal(worker.lastRawWish.status, 2);
  await worker.checkFarmWishClock();
  assert.deepEqual(calls, [reread, bless, reread]);
});

test('农场定时器独立于常规轮次并串行读取有效的许愿树快照', async () => {
  const calls = [];
  const home = { ecode: 0, status: 2, self: 9, self_lasttime: now - 1 };
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    loopBusy: true, farm: { ...FARM_DEFAULTS, noMakeWish: true }, ranchAuthRevision: 1, wishClock: {}, wishQueue: Promise.resolve(),
    lastRawWish: home, log() {}, noteAction() {},
    session: { loggedIn: true, uId: actor.uIdx, qq: actor.uinY, now: () => now * 1000 },
    farmEngine: new FarmEngine(),
    workPhase: { farm: { state: 'working', revision: 2 } }, manualWork: { farm: true },
    status: { state: 'working', farm: {} },
    cgi: {
      async blessFarmWish(ownerId, uinX) { calls.push({ action: 'NCHelpWish', params: { ...actor, ownerId, uinX } }); return success; },
      async getWishIndex(uId) { calls.push({ action: 'NCGetWish', params: { uId } }); return confirmedHome(home); },
    },
  });
  await Promise.all([worker.checkFarmWishClock(), worker.checkFarmWishClock()]);
  await worker.checkFarmWishClock();
  assert.deepEqual(calls, [bless, reread]);
  assert.equal(worker.lastRawWish.self_lasttime, now - 1);
});

test('解析原版 other.xml 的许愿活动日期', () => {
  const xml = '<happyweekendAct type="json"><![CDATA[{"happyweekendAct":['
    + '{"id":1,"start":"2018-08-12 00:00:00","end":"2018-08-12 23:59:00"},'
    + '{"id":3,"start":"2018-8-5 00:00:00","end":"2018-08-05 23:59:00"}'
    + ']}]]></happyweekendAct>';
  assert.deepEqual(parseOtherXml(xml).wishStarEvent, {
    startSec: Date.parse('2018-08-05T00:00:00+08:00') / 1000,
    endSec: Date.parse('2018-08-05T23:59:00+08:00') / 1000,
  });
  assert.equal(parseOtherXml(xml.replace('"id":3', '"id":4')).wishStarEvent, undefined);
});

const pool = { ecode: 0, status: 2, star_lv: 2, star_exp: 100, vstar: 150, cost_star: 35, star_limit: 2 };

test('幸运星只进阶或只许愿受星级、剩余、次数和门槛约束', async () => {
  assert.deepEqual(await wishActions(pool, { wishPool: 'advanceOnly' }), [upgrade(99), reread]);
  assert.deepEqual(await wishActions({ ...pool, star_exp: 296 }, { wishPool: 'advanceOnly' }), [upgrade(4), reread]);
  assert.deepEqual(await wishActions({ ...pool, star_limit: 3 }, { wishPool: 'advanceOnly' }), []);
  assert.deepEqual(await wishActions(pool, { wishPool: 'allWish' }), [roll, reread]);
  assert.deepEqual(await wishActions({ ...pool, vstar: 34 }, { wishPool: 'allWish' }), []);
  assert.deepEqual(await wishActions({ ...pool, star_lv: 1, star_exp: 140 }, { wishPool: 'allWish' }), [upgrade(10), reread]);
  assert.deepEqual(await wishActions(pool, { wishPool: 'keepOnly' }), []);
});

test('优先许愿先确认成功，再读取新余额，仅按当前差额进阶', async () => {
  const refreshed = { ...success, data: { ...pool, star_exp: 280, vstar: 5 } };
  assert.deepEqual(await wishActions(pool, { wishPool: 'restFirst' }, success, { refreshed }), [roll, reread, upgrade(5), reread]);
  assert.deepEqual(await wishActions(pool, { wishPool: 'selfFirst' }, success, { refreshed }), [roll, reread, upgrade(5), reread]);
  assert.deepEqual(await wishActions(pool, { wishPool: 'restFirst' }, success, { drawReply: unavailable }), [roll]);
  assert.deepEqual(await wishActions(pool, { wishPool: 'restFirst' }), [roll, reread]);
});

test('首选缺失逐次回读，找到后使用该页礼物和星级，无匹配时最多读九次后用初始末项', async () => {
  const missing = { ...readyToPlant, gift_list: [{ id: 70, type: 1 }, { id: 80, type: 37 }] };
  const match = { ...readyToPlant, star_lv: 4, gift_list: [{ id: 82, type: 23 }] };
  const fishWish = { action: 'NCPlantWish', params: { ...ownTarget, id: 82, idlist: '82_82' } };
  assert.deepEqual(await wishActions(missing, { wishGift: 'fishFoodFirst' }, success, {
    pages: [confirmedHome(missing), confirmedHome(match)],
  }), [reread, reread, fishWish, bless]);
  const fallback = { action: 'NCPlantWish', params: { ...ownTarget, id: 80, idlist: '80_80_80' } };
  const refreshed = confirmedHome({ ...missing, gift_list: [{ id: 90, type: 1 }] });
  assert.deepEqual(await wishActions(missing, { wishGift: 'fishFoodFirst' }, success, { refreshed }),
    [...Array(9).fill(reread), fallback, bless]);
  const exp = confirmedHome({ ...missing, gift_list: [{ id: 92, type: 30 }] });
  assert.deepEqual(await wishActions(missing, { wishGift: 'expFirst' }, success, { pages: [exp] }), [reread, fallback, bless]);
  assert.deepEqual(await wishActions(missing, { wishGift: 'fishFoodFirst' }, success, {
    pages: [confirmedHome({ ...missing, status: 2 })],
  }), [reread]);
});

test('许愿树随机选礼按原版 0x6f5d6d 均匀索引 gift_list，空列表不发许愿且动作 220 固定传 id=1', async (t) => {
  // 0x6f5d6d–0x6f5d82 calls Randomize + Random(gift_list.length) when WishGiftBox=0 (random).
  const gifts = { ...readyToPlant, gift_list: [{ id: 101, type: 1 }, { id: 202, type: 3 }, { id: 303, type: 23 }] };
  t.mock.method(Math, 'random', () => 0.4);
  assert.deepEqual(await wishActions(gifts, { wishGift: 'random', noToSelfWish: true }), [
    { action: 'NCPlantWish', params: { ...ownTarget, id: 202, idlist: '202_202_202' } },
  ]);
  // Empty gift_list boundary must not submit NCPlantWish.
  assert.deepEqual(await wishActions({ ...readyToPlant, gift_list: [] }, { wishGift: 'random' }), []);
  // 0x6f7670 leaves Action 220 (NCWishPool, cgi_farm_wish_star?act=random) id uninitialized on stack;
  // web sends deterministic id: 1 instead of stack garbage.
  const calls = await wishActions(pool, { wishPool: 'allWish' });
  assert.deepEqual(calls[0], { action: 'NCWishPool', params: { ...actor, id: 1 } });
});

test('收获确认后回读并按新的愿望状态继续，未确认收获直接结束本次写入', async () => {
  const harvest = { action: 'NCHarvWish', params: ownTarget };
  const ready = { ecode: 0, status: 4, max_wish: 7, w_num: 8 };
  const views = [];
  assert.deepEqual(await wishActions(ready, {}, success, {
    pages: [confirmedHome(readyToPlant)], views,
  }), [harvest, reread, plant, bless]);
  assert.deepEqual(views.map(({ status }) => Number(status)), [0, 2]);
  assert.deepEqual(await wishActions(ready, {}, success, { harvestReply: unavailable }), [harvest]);
});

test('连续进阶按每次首页的余额、累计经验和等级重新计算，静止快照结束批次', async () => {
  const start = { ...pool, star_exp: 220, vstar: 188 };
  assert.deepEqual(await wishActions(start, { wishPool: 'advanceOnly' }, success, { pages: [
    confirmedHome({ ...start, star_lv: 3, star_exp: 300, vstar: 108 }),
    confirmedHome({ ...start, star_lv: 3, star_exp: 399, vstar: 9 }),
    confirmedHome({ ...start, star_lv: 3, star_exp: 408, vstar: 0 }),
  ] }), [upgrade(80), reread, upgrade(99), reread, upgrade(9), reread]);
  assert.deepEqual(await wishActions(start, { wishPool: 'advanceOnly' }, success, { refreshed: confirmedHome(start) }),
    [upgrade(80), reread]);
});

test('许愿池只许愿按最新次数继续，达到上限后仅优先许愿模式会进阶余量', async () => {
  const start = { ...pool, star_limit: 1, vstar: 85 };
  const pages = [
    confirmedHome({ ...start, star_limit: 2, vstar: 50 }),
    confirmedHome({ ...start, star_limit: 3, vstar: 15 }),
    confirmedHome({ ...start, star_limit: 3, vstar: 0, star_exp: 115 }),
  ];
  assert.deepEqual(await wishActions(start, { wishPool: 'allWish' }, success, { pages }), [roll, reread, roll, reread]);
  assert.deepEqual(await wishActions(start, { wishPool: 'restFirst' }, success, { pages }),
    [roll, reread, roll, reread, upgrade(15), reread]);
});

test('优先许愿达到上限后每次成功许愿只追加一次进阶，按各层原经验差额逆序执行', async () => {
  const start = { ...pool, star_limit: 1, star_exp: 210, vstar: 300 };
  const nested = { ...start, star_limit: 2, star_exp: 240, vstar: 265 };
  const done = { ...nested, star_limit: 3, star_exp: 285, vstar: 230 };
  const afterInner = { ...done, star_lv: 3, star_exp: 345, vstar: 170 };
  const afterOuter = { ...afterInner, star_exp: 435, vstar: 80 };
  assert.deepEqual(await wishActions(start, { wishPool: 'restFirst' }, success, { pages: [
    confirmedHome(nested), confirmedHome(done), confirmedHome(afterInner), confirmedHome(afterOuter),
  ] }), [roll, reread, roll, reread, upgrade(60), reread, upgrade(90), reread]);
  assert.deepEqual(await wishActions({ ...pool, vstar: 275 }, { wishPool: 'restFirst' }, success, { pages: [
    confirmedHome({ ...done, vstar: 240 }), confirmedHome({ ...afterInner, vstar: 141 }),
  ] }), [roll, reread, upgrade(99), reread]);
});

test('深层许愿明确被拒绝后完成已经确认的进阶，回包未知时结束整批', async () => {
  const start = { ...pool, star_limit: 1, star_exp: 240, vstar: 125 };
  const nested = { ...start, star_limit: 2, vstar: 90 };
  const refused = { ...unavailable, data: { ecode: -7 } };
  const options = { wishPool: 'restFirst' };
  assert.deepEqual(await wishActions(start, options, success, {
    drawReplies: [success, refused], pages: [confirmedHome(nested), confirmedHome({ ...nested, vstar: 0 })],
  }), [roll, reread, roll, upgrade(60), reread]);
  assert.deepEqual(await wishActions(start, options, success, {
    drawReplies: [success, unavailable], pages: [confirmedHome(nested)],
  }), [roll, reread, roll]);
});

test('优先许愿先在内层首页收获完成的愿望，再按外层的经验差额进阶', async () => {
  const start = { ...pool, star_exp: 250, vstar: 150 };
  const ready = { ...start, status: 4, w_num: 8, max_wish: 7, star_limit: 3, vstar: 115 };
  const harvested = { ...ready, status: 0, w_num: 0, vstar: 120 };
  const harvest = { action: 'NCHarvWish', params: ownTarget };
  const options = { wishPool: 'restFirst', noMakeWish: true };
  assert.deepEqual(await wishActions(start, options, success, { pages: [
    confirmedHome(ready), confirmedHome(harvested), confirmedHome({ ...harvested, star_lv: 3, star_exp: 300, vstar: 70 }),
  ] }), [roll, reread, harvest, reread, upgrade(50), reread]);
  assert.deepEqual(await wishActions(start, options, success, { pages: [confirmedHome(ready)], harvestReply: unavailable }),
    [roll, reread, harvest]);
  const newWish = { ...harvested, gift_list: readyToPlant.gift_list };
  assert.deepEqual(await wishActions(start, { wishPool: 'restFirst', noToSelfWish: true }, success, { pages: [
    confirmedHome(ready), confirmedHome(newWish), confirmedHome({ ...newWish, star_lv: 3, star_exp: 300, vstar: 70 }),
  ] }), [roll, reread, harvest, reread,
    { action: 'NCPlantWish', params: { ...ownTarget, id: 312, idlist: '312' } }, upgrade(50), reread]);
});

test('星池写入已确认但首页星币尚未更新时仍处理满愿，星币更新后才继续进阶', async () => {
  const start = { ...pool, star_exp: 250 };
  const ready = { ...start, status: 4, w_num: 8, max_wish: 7 };
  const harvested = { ...ready, status: 0, w_num: 0 };
  const harvest = { action: 'NCHarvWish', params: ownTarget };
  const options = { wishPool: 'restFirst', noMakeWish: true };

  assert.deepEqual(await wishActions(start, options, success, {
    pages: [confirmedHome(ready), confirmedHome(harvested)],
  }), [roll, reread, harvest, reread]);
  assert.deepEqual(await wishActions(start, options, success, {
    pages: [
      confirmedHome(ready),
      confirmedHome({ ...harvested, star_limit: 3, vstar: 115 }),
      confirmedHome({ ...harvested, star_limit: 3, star_lv: 3, star_exp: 300, vstar: 65 }),
    ],
  }), [roll, reread, harvest, reread, upgrade(50), reread]);
  assert.deepEqual(await wishActions(start, { ...options, wishPool: 'advanceOnly' }, success, {
    pages: [confirmedHome(ready), confirmedHome(harvested)],
  }), [upgrade(50), reread, harvest, reread]);
});

test('明确未登记时补发 reg=1，当前轮仍按登记前的首页处理', async () => {
  const wire = [];
  const client = new CgiClient({ qq: actor.uinY, uId: actor.uIdx, now: () => now * 1000, gtk: () => '', async fetch(url, init) {
    const params = new URLSearchParams(init.body);
    wire.push([new URL(url).pathname, params.get('reg'), params.get('ownerId'), params.get('uIdx'), params.get('uinX'), params.get('uinY')]);
    return new Response(JSON.stringify(wire.length === 1 ? { ecode: 0, reg: 0, status: 0 }
      : wire.length === 2 ? { ecode: 0, reg: 1, status: 4 } : { ecode: 0, reg: 1, status: 2 }));
  } });
  assert.equal((await client.getWishIndex('800001')).data.status, 0);
  assert.equal((await client.getWishIndex('800001')).data.status, 2);
  await client.getFriendWishIndex('80000000000000119', '919913');
  await client.blessFarmWish('80000000000000119', '919913');
  await client.wishHarvest(actor.uIdx);
  assert.deepEqual(wire.map((entry) => entry.slice(1)), [
    [null, '800001', '800001', '900001', '900001'], ['1', '800001', '800001', '900001', '900001'],
    [null, '800001', '800001', '900001', '900001'], [null, '80000000000000119', '800001', '919913', '900001'],
    [null, '80000000000000119', '800001', '919913', '900001'], [null, '800001', '800001', '900001', '900001'],
  ]);
  assert.deepEqual(wire.slice(3).map(([path]) => path), [
    '/cgi-bin/cgi_farm_wish_index', '/cgi-bin/cgi_farm_wish_help', '/cgi-bin/cgi_farm_wish_harvest',
  ]);
});

test('好友首页 -100 暂停同一授权内的自家和好友查询，切换授权后恢复', async () => {
  let revision = 1;
  const sent = [];
  const reply = Promise.withResolvers();
  const client = new CgiClient({
    qq: actor.uinY, uId: actor.uIdx, now: () => now * 1000, gtk: () => '',
    async fetch(_url, init) {
      sent.push(new URLSearchParams(init.body).get('ownerId'));
      return new Response(JSON.stringify(sent.length === 1 ? await reply.promise : { ecode: 0, reg: 1, status: 2 }));
    },
  }, '', { ranchSessionRevision: () => revision });
  const friend = client.getFriendWishIndex('80000000000000119', '919913');
  const own = client.getWishIndex(actor.uIdx);
  await new Promise(setImmediate);
  assert.deepEqual(sent, ['80000000000000119']);
  reply.resolve({ ecode: '-100' });
  assert.equal((await friend).data.ecode, '-100');
  assert.equal((await own).data.ecode, -100);
  assert.deepEqual(sent, ['80000000000000119']);
  revision++;
  assert.equal((await client.getWishIndex(actor.uIdx)).data.status, 2);
  assert.deepEqual(sent, ['80000000000000119', actor.uIdx]);
});

test('自家完整刷新本轮执行许愿，停止或重新授权期间不继续写入', async () => {
  const calls = [];
  let working = true;
  let auth = 3;
  let revisionAfterRead;
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS, noToSelfWish: true },
    get ranchAuthRevision() { return auth; },
    session: { loggedIn: true, uId: actor.uIdx, qq: actor.uinY, now: () => now * 1000 },
    farmEngine: new FarmEngine(), status: { farm: {} }, wishQueue: Promise.resolve(),
    workGate: () => () => working, log() {}, noteAction() {},
    cgi: {
      async getWishIndex(uId) {
        calls.push({ action: 'NCGetWish', params: { uId } });
        if (revisionAfterRead !== undefined) worker.ranchAuthRevision = revisionAfterRead;
        return confirmedHome(readyToPlant);
      },
      async callNCOnce(action, params) { calls.push({ action, params }); return success; },
    },
  });
  await worker.refreshWishHome(actor.uIdx, auth);
  assert.deepEqual(calls.splice(0), [reread, plant]);
  assert.equal(worker.lastRawWish.status, 2);
  working = false;
  await worker.refreshWishHome(actor.uIdx, auth);
  assert.deepEqual(calls.splice(0), [reread]);
  working = true;
  revisionAfterRead = 4;
  await worker.refreshWishHome(actor.uIdx, auth);
  assert.deepEqual(calls, [reread]);
});
