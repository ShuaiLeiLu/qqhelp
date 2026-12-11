import assert from 'node:assert/strict';
import { mkdtempSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { deflateSync } from 'node:zlib';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS, RANCH_FEED_COINS_THEN_COUPONS } from '../src/config.ts';
import { openDb, upsertAccount } from '../src/db.ts';
import { decodeDesktopPlantingSettings } from '../src/desktopPlantingImport.ts';
import { MC_ACTIONS } from '../src/qq/actionRegistry.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { GameData, parseHighAnimals, parseRanchVipHallLimits } from '../src/qq/gamedata.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { ranchServerTimestampDay } from '../src/workers/modules/ranchProducts.ts';
import { ranchHighHelpCandidates, ranchHighHelpQuota, ranchHighManaged, ranchHighNeedsRefresh, runRanchHighFriends, runRanchHighHall, ranchHighSlots } from '../src/workers/modules/ranchHighHall.ts';

const uid = '80000000000000001';
const qq = '980001';
const now = Date.UTC(2031, 4, 5, 18, 5) / 1000;
const path = (name) => new URL(MC_ACTIONS[name].url).pathname;
const hall = (feedListJson = [], extras = {}) => ({ code: 1, feedListJson, toolJson: [], ...extras });
const on = { ...RANCH_DEFAULTS, autoSaleHigh: true, autoHighTool: true };
const slots = (aid, status, stamp) => ({ aid, status, stamp, index: 99 });
const info = (aid) => aid > 0 && aid <= 3
  ? { name: `动物 ${aid}`, feedName: `饲料 ${aid}`, cubName: `产物 ${aid}`, secondsPerTool: 60, maxStars: 5,
    feedCoins: 100000, feedCoupons: 300, cubPrice: 40 } : undefined;
const form = (attrs) => ({ farmTime: String(now), appid: '358', uIdx: uid, ...attrs });

function fixture(answers = {}) {
  const requests = [];
  const notes = [];
  const details = [];
  const session = {
    uId: uid, qq, loggedIn: true, now: () => now * 1000, ranchNow: () => now * 1000, farmNow: () => now * 1000,
    gtk: () => '', authMode: () => 'oauth', syncServerUnixSec() {},
    async fetch(url, init) {
      const endpoint = new URL(url).pathname;
      const fields = Object.fromEntries(new URLSearchParams(init.body));
      requests.push([endpoint, fields]);
      const source = answers[endpoint];
      const data = typeof source === 'function' ? source(fields) : source;
      return new Response(typeof data === 'string' ? data : JSON.stringify(data ?? { code: 1 }));
    },
  };
  const cgi = new CgiClient(session);
  cgi.setPacing(false);
  const ctx = { cgi, animal: info, now: () => now, check: (r) => !r.authExpired && !r.banUntil && !r.freqCooldownUntil,
    note(label, message) { notes.push(label); details.push(message); } };
  return { session, cgi, ctx, requests, notes, details };
}

test('大厅代管标记随确认首页更新，收获与首槽巡检按槽记录日期判断', async () => {
  const stamp = 1800000000;
  const own = hall([slots(2, 1, stamp)], { helperWorkTime: 1, helperVailTime: stamp });
  let reply = own;
  const { session, cgi, requests } = fixture({ [path('GetMyHigh')]: () => reply });
  let clock = stamp;
  session.ranchNow = () => clock * 1000;
  const worker = new AccountWorker(1, session, cgi, { highAnimal: info }, { push() {} }, FARM_DEFAULTS, { ...on, jzBuyTools: true }, GLOBAL_DEFAULTS);
  const first = await worker.refreshRanchHighHall();
  assert.equal(worker.snapshot().ranch.highAnimals[0].status, '饲养中');
  clock += 0.25;
  assert.equal(ranchHighManaged(first.data, clock), true);
  assert.equal(ranchHighNeedsRefresh(first.data, clock, on, info), false);
  reply = { code: 0 };
  await worker.refreshRanchHighHall();
  assert.equal(worker.lastRawHighAnimals, first.data);
  assert.equal(await worker.runRanchGoldCans(), true);
  assert.deepEqual(requests.map(([endpoint]) => endpoint), [path('GetMyHigh'), path('GetMyHigh')]);
  reply = own;
  const second = await worker.refreshRanchHighHall();
  assert.equal(ranchHighManaged(second.data, clock), false);
  assert.equal(worker.snapshot().ranch.highAnimals[0].status, '可收获');
  assert.equal(ranchHighNeedsRefresh(second.data, clock, on, info), true);
});

test('大厅喂养回执按完整整数确认，只在传输正常且确认后加速', async () => {
  const home = hall([slots(2, 0)], { toolJson: [{ tid: 2, num: 1 }], cuihuaji: 1 });
  for (const [code, ecode, status, speed] of [
    [true, -18, 200, true], ['+$1', 0, 200, true], [1.49, 0, 200, true],
    [1.5, 0, 200, false], [4294967297, 0, 200, false], [1, -18, 503, false],
  ]) {
    const { ctx, requests, session } = fixture({
      [path('FeedHigh')]: { code, ecode, stamp: now + 45 },
    });
    const fetch = session.fetch;
    session.fetch = async (...args) => {
      const reply = await fetch(...args);
      return new Response(reply.body, { status });
    };
    await runRanchHighHall(ctx, home, on);
    assert.deepEqual(requests.map(([url]) => url), (speed ? ['FeedHigh', 'HighUseTool'] : ['FeedHigh']).map(path));
  }
});

test('大厅以完整编号判空和匹配，按记录字段宽度读取状态、星级与库存', async () => {
  const { ctx, requests } = fixture({ [path('GetMyHigh')]: `{"code":1,
    "feedListJson":[{"aid":0},{"aid":9007199254740994,"status":256},{"aid":4294967296,"status":257},{"aid":-1,"status":1}],
    "animalJson":[{"aid":4294967298,"stars":99},{"aid":2,"stars":259},{"aid":2,"stars":6}],
    "toolJson":[{"tid":4294967298,"num":0},{"tid":2,"num":9007199254740995},{"tid":2,"num":0}]}` });
  const { data } = await ctx.cgi.getPastureHighAnimals(uid, qq);
  assert.deepEqual(ranchHighSlots(data), [
    { aid: 2, index: 2, status: 0, stars: 3, stock: 3, stamp: undefined },
    { aid: 0, index: 3, status: 1, stars: 0, stock: 0, stamp: undefined },
    { aid: -1, index: 4, status: 1, stars: 0, stock: 0, stamp: undefined },
  ]);
  await runRanchHighHall(ctx, data, on);
  assert.deepEqual(requests.slice(1), [[path('FeedHigh'), form({ aid: '2', index: '2' })]]);
  const wrapped = hall([...Array(256).fill({ aid: 0 }), { aid: 1, status: 257, stamp: now }]);
  await runRanchHighHall(ctx, wrapped, on);
  assert.deepEqual(requests.at(-1), [path('HarvestHigh'), form({ aid: '1', index: '1' })]);
});

test('大厅逐行出售已知物种的副产品，包含无在养槽和重复物种', async () => {
  const { ctx, requests } = fixture({ [path('GetMyHigh')]: `{"code":1,"feedListJson":[],"cubJson":[
    {"aid":9007199254740995,"num":4294967298},{"aid":3,"num":5},{"aid":3,"num":-1},
    {"aid":1,"num":4294967296},{"id":2,"num":4},{"aid":999,"num":3}]}` });
  const home = await ctx.cgi.getPastureHighAnimals(uid, qq);
  await runRanchHighHall(ctx, home.data, on);
  assert.deepEqual(requests.slice(1), ['2', '5'].map(num => [path('SaleHigh'), form({ id: '3', num })]));
});

test('大厅按导入的原版开关出售副产品，缺键保留账号原值', async () => {
  for (const [document, previous, sells] of [
    [{}, false, false], [{}, true, true], [{ AutoSaleHigh: false }, true, false],
    [{ AutoSaleHigh: 0 }, true, false], [{ AutoSaleHigh: '' }, true, false],
    [{ AutoSaleHigh: 'false' }, false, true], [{ AutoSaleHigh: 1 }, false, true],
  ]) {
    const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify(document)));
    const { ctx, requests } = fixture();
    const home = hall([], { cubJson: [{ aid: 3, num: 2 }] });
    await runRanchHighHall(ctx, home, { ...on, autoSaleHigh: previous, ...ranchOptions });
    assert.deepEqual(requests, sells ? [[path('SaleHigh'), form({ id: '3', num: '2' })]] : []);
  }
});

test('大厅代管按完整时间戳判断，工具和 VIP 额度使用有符号 32 位字段', async () => {
  const { ctx, requests } = fixture({ [path('GetMyHigh')]: `{"code":1,"helperWorkTime":9007199254740993,
    "helperVailTime":"$7fffffff","vipFree":9007199254740993,"helptimes":9007199254740996,
    "cuihuaji":4294967296,"feedListJson":[{"aid":2,"status":1,"stamp":${now + 62}}]}` });
  const { data } = await ctx.cgi.getPastureHighAnimals(uid, qq);
  assert.equal(ranchHighManaged(data, now), true);
  assert.equal(ranchHighManaged(data, 0x7fffffff), false);
  const unmanaged = { ...data, helperWorkTime: 0 };
  assert.equal(ranchHighNeedsRefresh(unmanaged, now, on, info), false);
  const vip = { speedups: 2, helps: 12 };
  assert.equal(ranchHighNeedsRefresh(unmanaged, now, on, info, vip), true);
  await runRanchHighHall({ ...ctx, vipLimits: vip }, unmanaged, on);
  assert.deepEqual(requests.slice(1), [[path('HighUseTool'), form({ aid: '2', index: '1', num: '2' })]]);
  assert.equal(ranchHighHelpQuota(data, vip), 8);
  assert.equal(ranchHighHelpQuota({}), 5);
  assert.equal(ranchHighHelpQuota({ helptimes: -2147483648 }), 0);
});

test('自家大厅在连续操作中进入代管后保留已确认操作并回读首页', async () => {
  const actions = ['BuyHighFeed', 'FeedHigh', 'HighUseTool', 'HarvestHigh', 'SaleHigh'];
  for (const last of actions) {
    const home = hall([slots(2, 0), slots(1, 1, now - 1)], {
      cuihuaji: 4, cubJson: [{ aid: 3, num: 2 }, { aid: 2, num: 3 }],
    });
    const managed = hall([], { helperWorkTime: 1, helperVailTime: now + 60 });
    let current = home;
    const answers = Object.fromEntries(actions.map(action => [path(action), () => {
      if (action === last) current = managed;
      return { code: 1, stamp: now + 120 };
    }]));
    const { ctx, requests } = fixture({ ...answers, [path('GetMyHigh')]: managed });
    await runRanchHighHall({ ...ctx, currentOwnHall: () => current, refresh: () => ctx.cgi.getPastureHighAnimals(uid, qq) },
      home, { ...on, autoFeedHigh: true, highFeedBuyMode: '金币购买饲料' });
    const expected = [...actions.slice(0, actions.indexOf(last) + 1), 'GetMyHigh'];
    assert.deepEqual(requests.map(([endpoint]) => endpoint), expected.map(path), last);
  }
});

test('自家按实际槽序、饲料库存及确认回包处理，首条有效槽才用魔力棒', async () => {
  const { ctx, requests, notes, details } = fixture({
    [path('HarvestHigh')]: '{"code":1,"exp":9007199254740993,"add":3}',
    [path('FeedHigh')]: ({ aid }) => ({ code: 1, stamp: Number(aid) === 2 ? now + 122 : now + 60 }),
    [path('GetMyHigh')]: hall([slots(0), slots(2, 1, now + 10), slots(1, 0), slots(3, 2)], {
      toolJson: [{ tid: 1, num: 2 }], cuihuaji: 0,
    }),
  });
  const home = hall([slots(0), slots(2, 0), slots(1, 1, now), slots(3, 2)], {
    cuihuaji: 4, cubJson: [{ aid: 3, num: 7 }, { id: 2, num: 8 }, { aid: 999, num: 10 }],
  });
  await runRanchHighHall({ ...ctx, refresh: () => ctx.cgi.getPastureHighAnimals(uid, qq) }, home, on);
  const fields = [{ id: '2', num: '1', type: '5' }, { aid: '2', index: '2' }, { aid: '2', index: '2', num: '3' },
    { aid: '1', index: '3' }, { id: '3', num: '7' }, { uId: uid, regist: '1', uin: qq },
    { aid: '1', index: '3' }, { uId: uid, regist: '1', uin: qq }];
  const actions = ['BuyHighFeed', 'FeedHigh', 'HighUseTool', 'HarvestHigh', 'SaleHigh', 'GetMyHigh', 'FeedHigh', 'GetMyHigh'];
  assert.deepEqual(requests, actions.map((action, i) => [path(action), form(fields[i])]));
  assert.deepEqual(notes, ['大厅购买饲料', '大厅喂养', '大厅加速', '大厅收获', '大厅出售', '大厅喂养']);
  assert.deepEqual(details, ['购买[动物 2]饲料×1  金币-100000', '喂养[动物 2]成功  饲料 2-1', '使用魔力棒加速[动物 2] 魔力棒-3',
    '收获[动物 1]副产品成功  产物 1×3  金钻+120  经验+9007199254740993', '卖出[产物 3]×7 成功  金钻+280', '喂养[动物 1]成功  饲料 1-1']);
});

test('点券补料使用 type=1，失败时跳过喂食，代管期间跳过自家写入', async () => {
  const { ctx, requests, notes } = fixture({ [path('BuyHighFeed')]: {} });
  await runRanchHighHall(ctx, hall([slots(3, 0)]), { ...on, highFeedBuyMode: '点券购买饲料' });
  assert.deepEqual(requests.splice(0), [[path('BuyHighFeed'), form({ id: '3', num: '1', type: '1' })]]);
  assert.deepEqual(notes, []);
  await runRanchHighHall(ctx, hall([slots(1, 1, now - 10)], { cubJson: [{ aid: 1, num: 10 }], helperVailTime: now + 5, helperWorkTime: 1 }), on);
  assert.deepEqual(requests, []);
  await runRanchHighHall(ctx, hall([slots(1, 1, now - 10)], { helperVailTime: now, helperWorkTime: 1 }), {
    ...on, autoFeedHigh: false, autoSaleHigh: false,
  });
  assert.deepEqual(requests, [[path('HarvestHigh'), form({ aid: '1', index: '1' })]]);
});

test('双币种购料只在金币明确拒绝后改用点券，无法确认时回读并停止当前槽的写入', async () => {
  const saved = deflateSync(JSON.stringify({ AutoFeedHigh: '0', CoinsBuyFeed: 'false', DQBuyFeed: [] }));
  const { ranchOptions } = decodeDesktopPlantingSettings(saved);
  assert.equal(ranchOptions.autoFeedHigh, true);
  assert.equal(ranchOptions.highFeedBuyMode, RANCH_FEED_COINS_THEN_COUPONS);
  const options = { ...RANCH_DEFAULTS, ...ranchOptions };
  for (const { reply, after, types } of [
    { reply: { code: 1 }, after: ['FeedHigh', 'GetMyHigh'], types: ['5'] },
    { reply: { code: 0, ecode: -18 }, after: ['FeedHigh', 'GetMyHigh'], types: ['5', '1'] },
    { reply: { code: 0, errorType: 'timeOut' }, after: ['GetMyHigh'], types: ['5'] },
    { reply: {}, after: ['GetMyHigh'], types: ['5'] },
  ]) {
    const fresh = hall([slots(3, 0)]);
    const { ctx, requests } = fixture({ [path('BuyHighFeed')]: ({ type }) => type === '5' ? reply : { code: 1 }, [path('GetMyHigh')]: fresh });
    assert.equal(await runRanchHighHall({ ...ctx, refresh: () => ctx.cgi.getPastureHighAnimals(uid, qq) }, fresh, options), true);
    const submitted = requests.slice(0, types.length);
    assert.deepEqual(submitted, types.map(type => [path('BuyHighFeed'), form({ id: '3', num: '1', type })]));
    assert.deepEqual(requests.slice(types.length).map(([url]) => url), after.map(path));
  }
});

test('大厅逐次增加有符号饲料库存，购后库存为正才喂食', async () => {
  for (const [num, feeds] of [[4294967295, true], [4294967294, false]]) {
    const { ctx, requests } = fixture();
    await runRanchHighHall(ctx, hall([slots(3, 0)], { toolJson: [{ tid: 3, num }] }),
      { ...on, highFeedBuyMode: RANCH_FEED_COINS_THEN_COUPONS });
    assert.deepEqual(requests, [
      [path('BuyHighFeed'), form({ id: '3', num: '1', type: '5' })],
      [path('BuyHighFeed'), form({ id: '3', num: '1', type: '1' })],
      ...(feeds ? [[path('FeedHigh'), form({ aid: '3', index: '1' })]] : []),
    ]);
  }
});

test('定时大厅的金币不足回包暂停牧场，保留本批点券回退、喂食与回读的许可', async () => {
  let home = hall([slots(2, 1, now), slots(3, 0)]);
  const { session, cgi, requests } = fixture({
    [path('GetMyPasture')]: { user: {}, animal: [], serverTime: { time: now }, task: { taskId: 10 } },
    [path('GetMyHigh')]: () => home,
    [path('HarvestHigh')]: () => { home = hall([slots(2, 2), slots(3, 1, now + 1000)]); return { code: 1 }; },
    [path('BuyHighFeed')]: ({ type }) => type === '5' ? { code: 0, errorContent: '金币不足' } : { code: 1 },
    [path('MCGetSprite')]: { ecode: 0, regStamp: 1, spriteData: [] },
  });
  const ranch = { ...RANCH_DEFAULTS, highFeedBuyMode: RANCH_FEED_COINS_THEN_COUPONS, autoBuyToyJb: false, autoBuyToyJz: false };
  const worker = new AccountWorker(1, session, cgi, { highAnimal: info }, { push() {} }, FARM_DEFAULTS, ranch,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  await worker.initializeRanchLogin();
  requests.length = 0;
  worker.status.state = 'working';
  worker.manualWork.ranch = true;
  worker.workPhase.ranch = { state: 'working', revision: 1 };
  await worker.checkRanchHighClock(5000);
  assert.deepEqual(requests.map(([url]) => url), ['GetMyHigh', 'HarvestHigh', 'BuyHighFeed', 'BuyHighFeed', 'FeedHigh', 'GetMyHigh'].map(path));
  assert.deepEqual(requests.filter(([url]) => url === path('BuyHighFeed')).map(([, fields]) => fields.type), ['5', '1']);
  assert.equal(worker.canWork('ranch'), false);
  assert.equal(worker.ranchResourceBlock?.reason, '购买饲养大厅饲料失败');
  await worker.checkRanchHighClock(11000);
  assert.equal(requests.length, 6);
});

test('金币请求在途时更改购料设置，旧回包不暂停牧场也不再提交点券', async () => {
  let worker;
  const { session, cgi, requests } = fixture({
    [path('GetMyPasture')]: { user: {}, animal: [], serverTime: { time: now }, task: { taskId: 10 } },
    [path('GetMyHigh')]: hall([slots(2, 1, now), slots(3, 0)]),
    [path('BuyHighFeed')]: () => {
      worker.ranch = { ...worker.ranch, highFeedBuyMode: '不购买' };
      return { code: 0, errorContent: '金币不足' };
    },
    [path('MCGetSprite')]: { ecode: 0, regStamp: 1, spriteData: [] },
  });
  const ranch = { ...RANCH_DEFAULTS, highFeedBuyMode: RANCH_FEED_COINS_THEN_COUPONS, autoBuyToyJb: false, autoBuyToyJz: false };
  worker = new AccountWorker(1, session, cgi, { highAnimal: info }, { push() {} }, FARM_DEFAULTS, ranch,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  await worker.initializeRanchLogin();
  requests.length = 0;
  worker.status.state = 'working';
  worker.manualWork.ranch = true;
  worker.workPhase.ranch = { state: 'working', revision: 1 };
  await worker.checkRanchHighClock(5000);
  assert.deepEqual(requests.map(([url]) => url), ['GetMyHigh', 'HarvestHigh', 'BuyHighFeed'].map(path));
  assert.equal(requests.at(-1)[1].type, '5');
  assert.equal(worker.canWork('ranch'), true);
  assert.equal(worker.ranchResourceBlock, undefined);
});

test('首槽巡检和实际加速都先取剩余整秒，再计算魔力棒数量', async () => {
  for (const [current, offset, expected] of [[1800000000.5, 1, 0], [1800000000.5, 60, 1],
    [1800000000.5, 61, 1], [1800000000.5, 62, 2], [1935770700, 61, 2], [1935770700, 121, 2]]) {
    const end = Math.floor(current) + offset;
    const home = hall([slots(2, 1, end)], { cuihuaji: 1 });
    assert.equal(ranchHighNeedsRefresh(home, current, on, info), expected === 1);
    for (const newlyFed of [false, true]) {
      const { ctx, requests } = fixture({ [path('FeedHigh')]: { code: 1, stamp: end } });
      await runRanchHighHall({ ...ctx, now: () => current }, hall([slots(2, newlyFed ? 0 : 1, end)], {
        toolJson: [{ tid: 2, num: 1 }], cuihuaji: 2,
      }), on);
      const amounts = requests.filter(([endpoint]) => endpoint === path('HighUseTool')).map(([, data]) => data.num);
      assert.deepEqual(amounts, expected ? [String(expected)] : []);
    }
  }
});

test('刚喂养的首槽按回执日期的绝对整秒差加速，未满一秒不提交', async () => {
  const current = 1800000000.5;
  for (const [offset, amounts] of [[-90, ['2']], [-1, ['1']], [0, []]]) {
    const { ctx, requests } = fixture({ [path('FeedHigh')]: { code: 1, stamp: Math.floor(current) + offset } });
    const home = hall([slots(2, 0)], { toolJson: [{ tid: 2, num: 1 }] });
    await runRanchHighHall({ ...ctx, now: () => current, vipLimits: { speedups: 1, helps: 0 } }, home,
      { ...on, autoHighTool: false });
    assert.deepEqual(requests.filter(([url]) => url === path('HighUseTool')).map(([, fields]) => fields.num), amounts);
  }
});

test('有效 VIP 免费加速允许新喂首槽直接使用，普通魔力棒需要足量库存', async () => {
  const { ctx, requests } = fixture({ [path('FeedHigh')]: { code: 1, stamp: now + 95 } });
  const home = hall([slots(2, 0), slots(1, 1, now + 80)], { toolJson: [{ tid: 2, num: 1 }], vipFree: 1, cuihuaji: 0 });
  await runRanchHighHall({ ...ctx, vipLimits: { speedups: 2, helps: 12 } }, home, { ...on, autoHighTool: false });
  assert.deepEqual(requests.splice(0), [
    [path('FeedHigh'), form({ aid: '2', index: '1' })],
    [path('HighUseTool'), form({ aid: '2', index: '1', num: '2' })],
  ]);
  await runRanchHighHall(ctx, hall([slots(2, 1, now + 122), slots(1, 1, now + 60)], { cuihuaji: 2 }), on);
  assert.deepEqual(requests, []);
});

test('首槽按导入的加速开关工作，刚喂养时可直接用 VIP 免费次数', async () => {
  for (const [value, previous, newlyFed, vip, speed] of [
    [0, true, false, true, false], ['', true, true, false, false],
    ['false', false, false, false, true], [1, false, true, false, true],
    [false, true, true, true, true],
  ]) {
    const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({ AutoHighTool: value })));
    const { ctx, requests } = fixture({ [path('FeedHigh')]: { code: 1, stamp: now + 90 } });
    const home = hall([slots(2, newlyFed ? 0 : 1, now + 90)], { toolJson: [{ tid: 2, num: 1 }], cuihuaji: 2 });
    await runRanchHighHall({ ...ctx, vipLimits: { speedups: Number(vip), helps: 0 } }, home,
      { ...on, autoHighTool: previous, ...ranchOptions });
    assert.deepEqual(requests.map(([url]) => url), [...(newlyFed ? [path('FeedHigh')] : []), ...(speed ? [path('HighUseTool')] : [])]);
  }
});

test('大厅好友按原版 QQ 键哈希顺序读取完整名册候选，详情之后才检查白名单', async () => {
  const friends = [
    { uid: '80000000000000002', qq: 970001, nick: '甲' },
    { uid: '80000000000000003', qq: 970002, nick: '乙' },
    { uid: '80000000000000004', qq: 970003, nick: '丙' },
    { uid: '80000000000000005', qq: 81234, nick: '丁' },
  ];
  const { ctx, requests } = fixture({
    [path('GetMCHelp')]: 'cb({"ignored":{"highanimal":{"970004":1}},"highanimal":{"970002":1,"81234":1,"970001":0,"970003":1}});',
    [path('GetMyHigh')]: hall([slots(0), slots(1, 1, now), slots(2, 1, now + 60), slots(3, 1, now + 70)]),
    [path('HelpHigh')]: { ecode: -101 },
  });
  await runRanchHighFriends(ctx, hall([], { helptimes: 4 }), friends, (friend) => friend.qq !== 970003);
  assert.deepEqual(requests, [
    [path('GetMCHelp'), form({ uidlist: friends.map((friend) => friend.uid).join(','), optflag: '4', expflag: '0' })],
    [path('GetMyHigh'), form({ uId: friends[2].uid, regist: '1', uin: '970003' })],
    [path('GetMyHigh'), form({ uId: friends[1].uid, regist: '1', uin: '970002' })],
    [path('HelpHigh'), form({ uId: friends[1].uid, aid: '2', index: '3', uin: '970002' })],
    [path('HelpHigh'), form({ uId: friends[1].uid, aid: '3', index: '4', uin: '970002' })],
  ]);
  requests.length = 0;
  await runRanchHighFriends(ctx, hall([], { helptimes: 5 }), friends);
  assert.deepEqual(requests, []);
});

test('代管期间仍读大厅好友候选及详情，抚摸提交受代管到期点控制', async () => {
  const friend = { uid: '80000000000000002', qq: 970001, nick: '甲' };
  const { ctx, requests } = fixture({
    [path('GetMCHelp')]: { highanimal: { '970001': 1 } },
    [path('GetMyHigh')]: hall([slots(1, 1, now + 15)]),
  });
  await runRanchHighFriends(ctx, hall([], { helptimes: 4, helperWorkTime: 20, helperVailTime: now + 1 }), [friend]);
  assert.deepEqual(requests.splice(0).map(([pathname]) => pathname), [path('GetMCHelp'), path('GetMyHigh')]);
  await runRanchHighFriends(ctx, hall([], { helptimes: 4, helperWorkTime: 20, helperVailTime: now }), [friend]);
  assert.deepEqual(requests.map(([pathname]) => pathname), [path('GetMCHelp'), path('GetMyHigh'), path('HelpHigh')]);
});

test('两栏抚摸之间取得新的自家代管状态时，第二栏跳过提交', async () => {
  const friend = { uid: '80000000000000002', qq: 970001, nick: '甲' };
  const initial = hall();
  let current = initial;
  const { ctx, requests } = fixture({
    [path('GetMCHelp')]: { highanimal: { '970001': 1 } },
    [path('GetMyHigh')]: hall([slots(1, 1, now + 15), slots(2, 1, now + 30)]),
    [path('HelpHigh')]: () => {
      current = hall([], { helperWorkTime: 1, helperVailTime: now + 60 });
      return { code: 1 };
    },
  });
  await runRanchHighFriends({ ...ctx, currentOwnHall: () => current }, initial, [friend]);
  assert.deepEqual(requests.filter(([endpoint]) => endpoint === path('HelpHigh')).map(([, fields]) => fields.index), ['1']);
});

test('大厅抚摸仅在未确认且完整 ecode 等于 -101 时清除后续好友额度', async () => {
  const friends = [1, 2].map(qq => ({ uid: String(qq), qq, nick: String(qq) }));
  for (const [code, ecode, visits] of [[0, '-$65', 1], [0, 4294967195, 2], [true, -101, 2]]) {
    const { ctx, requests } = fixture({
      [path('GetMCHelp')]: { highanimal: { 1: 1, 2: 1 } },
      [path('GetMyHigh')]: hall([slots(1, 1, now + 60)]),
      [path('HelpHigh')]: { code, ecode },
    });
    await runRanchHighFriends(ctx, hall([], { helptimes: 0 }), friends);
    assert.equal(requests.filter(([url]) => url === path('HelpHigh')).length, visits);
  }
});

test('不同文本键指向同一好友时逐键检查，标志按完整整数等于一判断', async () => {
  const friend = { uid: '80000000000000002', qq: 16, nick: '甲' };
  const { ctx, requests } = fixture({
    [path('GetMCHelp')]: { highanimal: { '16': true, '$10': '0x1', '016': 1.49, '+16': 4294967297, '0016': 1.5 } },
    [path('GetMyHigh')]: hall([slots(1, 1, now + 60)]),
  });
  await runRanchHighFriends(ctx, hall([], { helptimes: 1 }), [friend]);
  assert.deepEqual(requests.map(([url]) => url),
    ['GetMCHelp', 'GetMyHigh', 'HelpHigh', 'GetMyHigh', 'HelpHigh', 'GetMyHigh', 'HelpHigh'].map(path));
});

test('大厅候选按原版哈希排序，同哈希按字符串排序，兼容字符串载荷', () => {
  const value = '{"970003":1,"97000\\u0031":1,"944570067":1,"160001":1,"872471238":1,"970002":0,"other":{"970004":1}}';
  assert.deepEqual([...ranchHighHelpCandidates({ ok: true, raw: '', data: { highanimal: value } })],
    [160001, 872471238, 944570067, 970003, 970001]);
});

test('大厅精确匹配长 QQ，详情与抚摸保留完整号码，名单内 UID 仅查详情', async () => {
  const qq = '9007199254740993';
  const friends = [
    { uid: '80000000000000002', qq: 0, exactQq: '9007199254740992', nick: '相邻号码' },
    { uid: '80000000000000003', qq: 0, exactQq: qq, nick: '名单内' },
    { uid: '80000000000000004', qq: 0, exactQq: qq, nick: '名单外' },
  ];
  const { ctx, requests } = fixture({
    [path('GetMCHelp')]: { highanimal: { ['0' + qq]: 1 } },
    [path('GetMyHigh')]: hall([slots(1, 1, now + 60)]),
  });
  await runRanchHighFriends(ctx, hall(), friends, friend => friend.uid !== friends[1].uid);
  assert.deepEqual(requests.slice(1).map(([endpoint, fields]) => [endpoint, fields.uId, fields.uin]), [
    [path('GetMyHigh'), friends[1].uid, qq], [path('GetMyHigh'), friends[2].uid, qq], [path('HelpHigh'), friends[2].uid, qq],
  ]);
});

test('登录和凌晨购买一个金钻罐头包后刷新普通牧场背包', async (t) => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-high-hall-')));
  t.after(() => db.close());
  const account = upsertAccount(qq, '大厅测试', 0, '', uid);
  const { session, cgi, requests } = fixture({
    [path('GetMyPasture')]: { serverTime: { time: now }, task: { taskId: 10 }, user: {}, animal: [] },
    [path('GetMyHigh')]: hall([slots(0), slots(2, 1, now + 20)], { code: true, animalJson: [{ aid: 2, stars: 4 }], toolJson: [{ tid: 2, num: 9 }] }),
    [path('BuyHighFeed')]: { code: '+$1', ecode: -18 },
    [path('MCGetSprite')]: { ecode: 0, regStamp: 1, spriteData: [] },
    [path('MCFreeSPHome')]: { ecode: 0, free: true },
  });
  const ranch = { ...RANCH_DEFAULTS, jzBuyTools: true, autoBuyToyJb: false, autoBuyToyJz: false };
  const worker = new AccountWorker(account.id, session, cgi, { highAnimal: info }, { push() {} }, FARM_DEFAULTS, ranch,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  await worker.initializeRanchLogin();
  assert.deepEqual(worker.snapshot().ranch.highAnimals, [
    { aid: 2, index: 2, stars: 4, levelText: '★★★★☆', readyAt: (now + 20) * 1000, readyDay: ranchServerTimestampDay(now + 20),
      name: '动物 2', feed: '饲料 2 ×9', feedStock: 9, status: '饲养中' },
  ]);
  const purchase = [path('BuyHighFeed'), form({ id: '1', num: '1', type: '6' })];
  const bag = [path('MCGetBag'), form({})];
  const buyAndRead = () => requests.filter(([endpoint]) => [path('BuyHighFeed'), path('MCGetBag')].includes(endpoint));
  assert.deepEqual(buyAndRead(), [purchase, bag]);
  await worker.checkRanchEarlyReset(200);
  await worker.checkRanchEarlyReset(300);
  assert.deepEqual(buyAndRead(), [purchase, bag, purchase, bag]);
});

test('大厅并发读取以后发请求为准，旧回执不能恢复旧槽位', async () => {
  const { session, cgi } = fixture();
  const worker = new AccountWorker(1, session, cgi, { highAnimal: info }, { push() {} }, FARM_DEFAULTS, on, GLOBAL_DEFAULTS);
  const pending = [];
  cgi.getPastureHighAnimals = () => new Promise(resolve => pending.push(resolve));
  const older = worker.refreshRanchHighHall();
  const newer = worker.refreshRanchHighHall();
  pending[1]({ ok: true, data: hall([slots(2, 1, now + 20)]) });
  await newer;
  pending[0]({ ok: true, data: hall([slots(3, 0)]) });
  assert.equal((await older).ok, false);
  assert.deepEqual(worker.snapshot().ranch.highAnimals.map(({ aid }) => aid), [2]);
});

test('高级动物目录把首条同编号记录用于收获和加速，零减时仍可查名称和售价', async () => {
  const catalog = parseHighAnimals(`<highAnimalsJSON><![CDATA[[
    {"id":9007199254740994,"name":"甲","cub_name":"甲蛋","sale":9007199254740995,"cd_times":"$3c"},
    {"id":2,"name":"乙","cub_name":"乙蛋","sale":10,"cd_times":600},
    {"id":1,"name":"丙","cub_name":"丙蛋","sale":5},
    {"id":1,"name":"丁","cd_times":30}]]]></highAnimalsJSON>`);
  const { ctx, requests, details } = fixture({ [path('HarvestHigh')]: { code: 1, add: 2, exp: 1 } });
  const withCatalog = { ...ctx, animal: id => catalog.get(id) };
  await runRanchHighHall(withCatalog, hall([slots(2, 1, now + 120), slots(1, 1, now)], { cuihuaji: 2 }), on);
  assert.deepEqual(details, ['使用魔力棒加速[甲] 魔力棒-2', '收获[丙]副产品成功  丙蛋×2  金钻+10  经验+1']);
  assert.equal(catalog.get(2).cubPrice, 3);
  requests.length = 0;
  await runRanchHighHall(withCatalog, hall([slots(1, 1, now + 120)], { cuihuaji: 9 }), on);
  assert.deepEqual(requests, []);
});

test('VIP 等级按文本键查找，缺少一项仍保留同级其他权益', () => {
  const levels = parseRanchVipHallLimits(`<gameVIPJson><![CDATA[[
    {"lv":"3","help_highAnimal":9007199254741004,"mucao":2500},
    {"lv":"03","help_highAnimal":99,"mucao":9999},
    {"lv":4.7,"speed_highAnimal":"$3"}]]]></gameVIPJson>`);
  assert.deepEqual(levels.get(3), { helps: 12, speedups: 0, grassCapacity: 2500 });
  assert.deepEqual(levels.get(4), { helps: 0, speedups: 3, grassCapacity: 0 });
  const { session, cgi } = fixture();
  const worker = new AccountWorker(1, session, cgi, { ranchVipHallLimits: lv => levels.get(lv) }, { push() {} }, FARM_DEFAULTS, on, GLOBAL_DEFAULTS);
  worker.ranchRewardProfile = { vip: 9, expiresAt: now + 1 };
  assert.equal(ranchHighHelpQuota({}, worker.ranchHighVipLimits()), 0);
  worker.ranchRewardProfile.expiresAt = now;
  assert.equal(ranchHighHelpQuota({}, worker.ranchHighVipLimits()), 5);
});

test('从原版牧场 XML 读取高级动物名和 VIP 的两种额度', async () => {
  const gamedata = new GameData();
  await gamedata.refresh();
  assert.deepEqual(gamedata.highAnimal(1), { name: '澳洲金鸡', feedName: '金鸡饲料', cubName: '金鸡蛋', secondsPerTool: 2160, maxStars: 3,
    feedCoins: 100000, feedCoupons: 300, cubPrice: 40 });
  assert.deepEqual(gamedata.ranchVipHallLimits(3), { helps: 12, speedups: 2 });
  assert.equal(gamedata.ranchVipGrassCapacity(3), 2500);
  assert.deepEqual(ranchHighSlots(hall([slots(0), slots(999, 0)])), [
    { aid: 999, index: 2, status: 0, stamp: undefined, stars: 0, stock: 0 },
  ]);
});

test('大厅独立计时器使用带毫秒的牧场时钟判库存和提交魔力棒数量', async () => {
  const base = 1800000000;
  const home = hall([slots(2, 1, base + 61)], { cuihuaji: 1 });
  const { session, cgi, requests } = fixture({ [path('GetMyHigh')]: home });
  let time = base;
  session.ranchNow = () => time * 1000;
  const worker = new AccountWorker(1, session, cgi, { highAnimal: info }, { push() {} }, FARM_DEFAULTS, on,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  worker.lastRawHighAnimals = home;
  worker.status.state = 'working';
  worker.manualWork.ranch = true;
  worker.workPhase.ranch = { state: 'working', revision: 1 };
  await worker.checkRanchHighClock(5000);
  assert.deepEqual(requests, []);
  time += 0.5;
  await worker.checkRanchHighClock(5500);
  assert.deepEqual(requests.filter(([url]) => url === path('HighUseTool')).map(([, fields]) => fields.num), ['1']);
});

test('大厅到期由独立计时器收货一次，并读取白名单详情后抚摸其他好友', async () => {
  let home = hall([slots(2, 1, now)], { code: '$1', helptimes: 4 });
  let rejectRead = false;
  const friends = [
    { uid: '80000000000000002', qq: 970001, nick: '甲' },
    { uid: '80000000000000003', qq: 970002, nick: '乙' },
  ];
  const { session, cgi, requests } = fixture({
    [path('GetMyPasture')]: { serverTime: { time: now }, task: { taskId: 10 }, animal: [], user: {} },
    [path('GetMyHigh')]: ({ uId }) => rejectRead ? { code: 0 } : uId === uid ? home : hall([slots(1, 1, now + 60)]),
    [path('GetMCHelp')]: '{"highanimal":{"970002":1,"970001":1}}',
    [path('HarvestHigh')]: () => {
      home = hall([slots(2, 0)], { helptimes: 4 });
      return { code: 1 };
    },
    [path('MCGetSprite')]: { ecode: 0, regStamp: 1, spriteData: [] },
    [path('MCFreeSPHome')]: { ecode: 0, free: true },
  });
  const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify({ MCWhiteNoHelp: 1 })));
  const ranch = { ...RANCH_DEFAULTS, highFeedBuyMode: '不购买', autoBuyToyJb: false, autoBuyToyJz: false, mcWhiteNoHelp: false, ...ranchOptions };
  const worker = new AccountWorker(1, session, cgi, { highAnimal: info }, { push() {} }, FARM_DEFAULTS, ranch,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  await worker.initializeRanchLogin();
  worker.cachedFriends = friends;
  worker.friendListsProvider = () => ({ white: [friends[1].uid] });
  requests.length = 0;
  await worker.checkRanchHighClock(5_000);
  assert.deepEqual(requests, []);
  worker.status.state = 'working';
  worker.manualWork.ranch = true;
  worker.workPhase.ranch = { state: 'working', revision: 1 };
  rejectRead = true;
  await Promise.all([worker.checkRanchHighClock(5_000), worker.checkRanchHighClock(5_001)]);
  assert.deepEqual(requests.splice(0).map(([endpoint]) => endpoint), [path('GetMyHigh')]);
  assert.equal(worker.snapshot().ranch.highAnimals[0].status, '可收获');
  rejectRead = false;
  await worker.checkRanchHighClock(9_999);
  assert.deepEqual(requests, []);
  await worker.checkRanchHighClock(10_000);
  await worker.checkRanchHighClock(16_000);
  assert.deepEqual(requests.slice(0, 3).map(([endpoint]) => endpoint), ['GetMyHigh', 'HarvestHigh', 'GetMyHigh'].map(path));
  assert.deepEqual(requests.slice(3), [
    [path('GetMCHelp'), form({ uidlist: friends.map(({ uid }) => uid).join(','), optflag: '4', expflag: '0' })],
    [path('GetMyHigh'), form({ uId: friends[1].uid, regist: '1', uin: '970002' })],
    [path('GetMyHigh'), form({ uId: friends[0].uid, regist: '1', uin: '970001' })],
    [path('HelpHigh'), form({ uId: friends[0].uid, aid: '1', index: '1', uin: '970001' })],
  ]);
  assert.equal(worker.snapshot().ranch.highAnimals[0].status, '待饲养');
});
