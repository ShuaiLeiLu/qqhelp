import assert from 'node:assert/strict';
import test from 'node:test';
import { CgiClient } from '../src/qq/cgi.ts';
import { DesktopJieqiClaims } from '../src/workers/modules/desktopJieqi.ts';
import { DesktopJieqiOrders } from '../src/workers/modules/desktopJieqiOrders.ts';
import { FarmDailyLedger } from '../src/workers/modules/farmDaily.ts';
import { activeFarmVipMember } from '../src/workers/modules/farmVip.ts';
import { desktopJieqiSkillDetails } from '../src/workers/modules/desktopJieqiUpgrades.ts';
import { FARM_DEFAULTS } from '../src/config.ts';

const wednesday = Date.UTC(2030, 0, 8, 16) / 1000; // 北京时间周三零点
const ok = (payload = {}) => ({ ok: true, data: { ecode: 0, ...payload }, raw: '', message: '成功' });
const bad = { ok: false, raw: '', data: null, message: '连接中断' };

function fixture(home = {}, respond = () => ok()) {
  const calls = [];
  const notes = [];
  const snapshot = { score: 8000, score_gift_ex: 1010010, l_seed_ex: 0, beginTime: 1, endTime: 2, ...home };
  const implementation = new DesktopJieqiClaims();
  const cgi = {
    async callNC(name, body) {
      calls.push([name, body]);
      return name === 'NCHBHome' ? ok(snapshot) : ok();
    },
    async callNCOnce(name, body) { calls.push([name, body]); return respond(name, body); },
  };
  const run = (options = {}) => implementation.run({ cgi, now: () => wednesday, onlyWednesday: true,
    seed: true, rewards: true, onAction: (label) => notes.push(label), ...options });
  return { calls, notes, run, snapshot, implementation };
}

test('桌面七档奖励按降序跳过已领取位，然后领取每日种子并刷新背包', async () => {
  const fake = fixture();
  const result = await fake.run();
  assert.equal(result.claimedRewards, 4);
  assert.equal(result.claimedSeed, true);
  assert.deepEqual(fake.calls, [['NCHBHome', {}], ...[6, 4, 3, 1].map(id => ['NCHBSunGift', { id }]),
    ['NCHBGetSeeds', {}], ['NCBag', {}]]);
  fake.calls.length = 0;
  assert.equal((await fake.run()).claimedRewards, 0);
  assert.deepEqual(fake.calls, [['NCHBHome', {}]]);
  fake.snapshot.endTime = 3;
  assert.equal((await fake.run({ seed: false })).claimedRewards, 4);
});

test('同日同节气切换授权清空已领状态，延迟成功回包不会重新占用种子或积分档位', async () => {
  for (const seed of [true, false]) {
    let active = true;
    let delay = false;
    const sent = Promise.withResolvers();
    const reply = Promise.withResolvers();
    const f = fixture({ score: 200, score_gift_ex: 0 }, () => {
      if (!delay) return ok();
      sent.resolve();
      return reply.promise;
    });
    const options = { seed, rewards: !seed };
    await f.run(options);
    f.implementation.resetClaims();
    delay = true;
    const waiting = f.run({ ...options, active: () => active });
    await sent.promise;
    active = false;
    f.implementation.resetClaims();
    reply.resolve(ok());
    const ignored = await waiting;
    assert.deepEqual([ignored.claimedSeed, ignored.claimedRewards, f.notes.length], [false, 0, 1]);
    delay = false;
    const fresh = await f.run(options);
    assert.deepEqual([fresh.claimedSeed, fresh.claimedRewards], [seed, seed ? 0 : 1]);
  }
});

test('周三判断跟随游戏时钟，前一秒仍可领取种子', async () => {
  const fake = fixture({ score: 600, score_gift_ex: 0 });
  await fake.run({ now: () => wednesday - 1 });
  assert.deepEqual(fake.calls, [['NCHBHome', {}], ['NCHBGetSeeds', {}], ['NCBag', {}]]);
  fake.calls.length = 0;
  await fake.run({ now: () => wednesday });
  assert.deepEqual(fake.calls, [['NCHBHome', {}], ['NCHBSunGift', { id: 2 }], ['NCHBSunGift', { id: 1 }],
    ['NCHBGetSeeds', {}], ['NCBag', {}]]);
});

test('缺领取标记时不写入，结果未知时等下一次首页确认', async () => {
  const incomplete = fixture({ score_gift_ex: undefined, l_seed_ex: undefined });
  await incomplete.run();
  assert.deepEqual(incomplete.calls, [['NCHBHome', {}]]);
  const unknown = fixture({ score_gift_ex: 0 }, () => bad);
  assert.equal((await unknown.run()).stopped, bad);
  assert.deepEqual(unknown.calls, [['NCHBHome', {}], ['NCHBSunGift', { id: 7 }]]);
});

test('桌面手动与工作轮排队，从新首页读取领取状态且只发一笔领种', async () => {
  const fake = fixture({ score: 0 });
  const [first, second] = await Promise.all([fake.run(), fake.run({ rewards: false })]);
  assert.equal(first.claimedSeed, true);
  assert.equal(second.claimedSeed, false);
  assert.deepEqual(fake.calls, [['NCHBHome', {}], ['NCHBGetSeeds', {}], ['NCBag', {}], ['NCHBHome', {}]]);
});

const crop = 6101;
const phase = { score: 2050, beginTime: wednesday - 2 * 86_400, endTime: wednesday + 3 * 86_400, seedList: [{ id: crop }] };
const slot = (special, needNum, extra = {}) => ({ id: 999, status: 1, special, needId: crop, needNum, sunRatio: 12, ...extra });
const board = (tasks, finishcount = 2, specialcount = 12) => ok({ tasks, finishcount, specialcount });

function orderFixture(first, next = [], { normal = 20, purchased = 0, ordinaryRows, purchasedRows, ...options } = {}) {
  const writes = [];
  const calls = [];
  const checks = new DesktopJieqiOrders();
  const replays = [...next];
  const cgi = {
    async callNC(name, params) {
      calls.push([name, params]);
      if (name === 'NCHBOrderHome') return first;
      const cropRows = params.buyway ? purchasedRows ?? [{ cId: crop, amount: purchased }]
        : ordinaryRows ?? [{ cId: crop, amount: normal }];
      return { ...ok(), data: { code: 1, crop: cropRows } };
    },
    async callNCOnce(name, params) {
      writes.push([name, params]);
      return replays.shift() ?? board([]);
    },
  };
  const run = (overrides = {}) => checks.run({ cgi, now: () => wednesday, vip: () => false, home: async () => phase,
    farm: { ...FARM_DEFAULTS, hbOnlyWeekSeed: false, autoHbOrderCommit: true, autoHbCommitLastDay: false,
      hbTodayOrderLimit: false, hbWeekScoreLimit: false, hbFirstWeekScoreLimit: false, ...options },
    onAction: () => {}, ...overrides });
  return { checks, run, writes, calls };
}

test('桌面按原槽位和回包重选订单，同级重号条目按当前首条正库存扣减', async () => {
  const f = orderFixture(board([null, slot(2, 10), slot(2, 15)]), [
    board([slot(1, 5), null, slot(2, 15)], 3), board([null, null, slot(2, 15)], 3), board([], 4),
  ], { normal: 10, purchased: 15 });
  const result = await f.run();
  assert.deepEqual([result.submitted, result.abandoned], [2, 1]);
  assert.deepEqual(f.calls, [['NCHBOrderHome', { type: 1 }], ['GetStorage', {}], ['GetStorage', { buyway: 1 }]]);
  assert.deepEqual(f.writes, [['NCHBOrderCommit', { task: 2 }], ['NCHBOrderRefresh', { task: 1 }], ['NCHBOrderCommit', { task: 3 }]]);
});

test('仓库按作物等级交换整行，选中的重号库存耗尽后才使用下一行', async () => {
  const other = crop + 1;
  const task = slot(2, 14, { status: '4294967297', special: '4294967298', needId: '4294973397' });
  const rows = { ordinaryRows: [{ cId: crop, amount: 5 }], purchasedRows: [{ cId: crop, amount: '4294967316' }] };
  const after = [board([null, slot(2, 6)], 3), board([null, null, slot(2, 6)], 4)];
  const unchanged = orderFixture(board([task]), after, rows);
  assert.equal((await unchanged.run()).submitted, 0);
  const sorted = orderFixture(board([task]), after, { ...rows, purchasedRows: [...rows.purchasedRows, { cId: other, amount: 0 }] });
  assert.equal((await sorted.run({ cropLevel: id => id === other ? 2 : 1 })).submitted, 2);
  assert.deepEqual(sorted.writes, [['NCHBOrderCommit', { task: 1 }], ['NCHBOrderCommit', { task: 2 }]]);
  const huge = orderFixture(board([slot(2, '4294967301')]), [], { normal: 90 });
  assert.equal((await huge.run()).submitted, 0);
  assert.deepEqual(huge.writes, []);
});

test('节气交弃单通过 CGI 传送一基槽号，下一笔采用上一笔响应中的订单板', async () => {
  const replies = [
    board([null, slot(2, 10, { rewards: [{ name: '金币', num: 21 }, { name: '点券', num: '9' }] })]).data,
    { code: 1, crop: [{ cId: crop, amount: 10 }] }, { code: 1, crop: [] },
    board([slot(1, 5, { rewards: [{ name: '积分', num: 10 }] })], 3).data, board([], 3).data,
  ];
  const calls = [];
  const cgi = new CgiClient({ qq: '900001', uId: '80000000000000009', now: Date.now, gtk: () => '',
    async fetch(raw, init) {
      const url = new URL(raw);
      const form = new URLSearchParams(init.body);
      calls.push([url.pathname, url.search, form.get('type'), form.get('buyway'), form.get('task')]);
      return Response.json(replies.shift());
    } });
  const notices = [];
  const result = await orderFixture(board([])).run({ cgi, cropName: id => id === crop ? '节气果' : undefined,
    onAction: label => notices.push(label) });
  assert.deepEqual(notices, ['提交节气 [2] 号订单:节气果-10  获得：金币×21 点券×9    今日订单(含特殊):3  积分：2050', '放弃节气订单第 1 槽']);
  assert.deepEqual([result.submitted, result.abandoned], [1, 1]);
  const orders = '/cgi-bin/cgi_farm_seedhb';
  const storage = '/cgi-bin/cgi_farm_getusercrop';
  assert.deepEqual(calls, [
    [orders, '?act=1', '1', null, null], [storage, '?f=1', null, null, null],
    [storage, '?f=1', null, '1', null], [orders, '?act=2', null, null, '2'],
    [orders, '?act=3', null, null, '1'],
  ]);
});

test('节气订单沿用已确认仓库，交单后撤销其他入口可见的旧库存', async () => {
  const calls = [];
  const cgi = new CgiClient({ gtk: () => '', now: Date.now, async fetch(raw, init) {
    const url = new URL(raw);
    const params = new URLSearchParams(init.body);
    if (url.pathname.endsWith('/cgi_farm_getusercrop')) {
      const buyway = params.get('buyway');
      calls.push(['warehouse', buyway]);
      return Response.json({ code: 1, crop: buyway ? [] : [{ cId: crop, amount: 10 }] });
    }
    calls.push(['board', url.search, params.get('task')]);
    return Response.json((url.search === '?act=1' ? board([slot(2, 10)]) : board([], 3)).data);
  } });
  await cgi.getUserCrop();
  await cgi.getUserCrop(false, 1);
  assert.ok(cgi.cachedCropWarehouse());
  const result = await orderFixture(board([])).run({ cgi });
  assert.equal(result.submitted, 1);
  assert.deepEqual(calls, [['warehouse', null], ['warehouse', '1'], ['board', '?act=1', null], ['board', '?act=2', '1']]);
  assert.equal(cgi.cachedCropWarehouse(), undefined);
});

test('交单用发出时的节气订单奖励记收益，积分和阳光按低 32 位累加', async () => {
  const submitted = slot(2, 5, { rewards: [
    { type: '4294967302', name: '金币', num: '9007199254740993' },
    { type: 39, name: '点券', num: '$a' },
    { type: 4294967333, name: '积分', num: 4294967298 },
    { type: 37, name: '阳光值', num: 4294967298 },
  ] });
  const replaced = board([slot(2, 6, { rewards: [{ type: 6, num: 500 }, { type: 39, num: 600 }] })]);
  const f = orderFixture(board([]));
  const ledger = new FarmDailyLedger({ identity: () => ({ uid: '800001', now: wednesday }), catalog: {} });
  const logs = [];
  const cgi = new CgiClient({ gtk: () => '', now: Date.now, async fetch(raw) {
    const url = new URL(raw);
    if (url.pathname.endsWith('/cgi_farm_getusercrop')) return Response.json({ code: 1, crop: [{ cId: crop, amount: 20 }] });
    if (url.search === '?act=1') {
      const text = JSON.stringify(board([submitted]).data).replace('"9007199254740993"', '9007199254740993');
      return new Response(text);
    }
    assert.equal(url.search, '?act=2');
    ledger.observe('NCHBOrderHome', replaced, { type: 1 });
    return Response.json(board([], 3).data);
  } }, '', { onFarmNativeReply: (action, reply, params) => ledger.observe(action, reply, params) });
  cgi.setPacing(false);
  f.checks.setSunBalance(8);
  const result = await f.run({ cgi, onAction: label => logs.push(label), home: async () => ({ ...phase, score: 2147483647 }) });
  assert.equal(result.submitted, 1);
  assert.equal(ledger.snapshot().exact.harvestMoney, '9007199254740993');
  assert.equal(ledger.snapshot().harvestCoupon, 10);
  assert.match(logs[0], /金币×9007199254740993.*积分：-2147483647  阳光:10$/);
});

test('交单在途切换授权后，旧回包不会写日志或增加新账号阳光', async () => {
  const pending = Promise.withResolvers();
  const order = slot(2, 5, { rewards: [{ type: 37, name: '阳光值', num: 10 }] });
  const f = orderFixture(board([order]), [pending.promise, board([])]);
  const notes = [];
  let active = true;
  const old = f.run({ active: () => active, onAction: label => notes.push(label) });
  // Wait until the request is in flight before changing the account.
  await new Promise(resolve => setImmediate(resolve));
  assert.equal(f.writes.length, 1);
  active = false;
  f.checks.setSunBalance(50);
  pending.resolve(board([]));
  assert.equal((await old).submitted, 0);
  assert.deepEqual(notes, []);
  await f.run({ force: true, home: async () => ({ ...phase }), onAction: label => notes.push(label) });
  assert.equal(notes.length, 1);
  assert.match(notes[0], /阳光:60$/);
});

test('订单首页即使有可交任务也须先确认成功码', async () => {
  for (const code of ['00', '-0', null, '0', 0]) {
    const first = board([slot(2, 5)]);
    first.data.ecode = code;
    const f = orderFixture(first);
    const result = await f.run();
    if (code === 0 || code === '0') {
      assert.equal(result.submitted, 1);
      assert.deepEqual(f.writes, [['NCHBOrderCommit', { task: 1 }]]);
    } else {
      assert.equal(result.stopped, first);
      assert.deepEqual(f.calls, [['NCHBOrderHome', { type: 1 }]]);
      assert.deepEqual(f.writes, []);
    }
  }
});

test('普通单比较果实个位数与阳光系数，并按实际特殊单配额放行', async () => {
  const opts = { hbOrderLastOne: true, hbOrderLastOneMax: 2, hbOrderSunRadio: true, hbOrderSunRadioMin: 11, normal: 43 };
  const f = orderFixture(board([slot(0, 42, { sunRatio: 10 }), slot(0, 42)]), [
    board([null, slot(0, 42)]), board([]),
  ], opts);
  await f.run();
  assert.deepEqual(f.writes, [['NCHBOrderRefresh', { task: 1 }], ['NCHBOrderCommit', { task: 2 }]]);
  const member = orderFixture(board([slot(0, 42)], 3, 12), [], opts);
  await member.run({ vip: () => true });
  assert.deepEqual(member.writes, [['NCHBOrderRefresh', { task: 1 }]]);
  const equal = orderFixture(board([slot(0, 42, { sunRatio: '11' })]), [], opts);
  await equal.run();
  assert.deepEqual(equal.writes, [['NCHBOrderRefresh', { task: 1 }]]);
  const ordinary = orderFixture(board([slot(0, 42)]), [], { normal: 43 });
  await ordinary.run();
  assert.deepEqual(ordinary.writes, []);
});

test('会员订单额度按有效期判断，等级为零也使用 15，到期后下一张订单板恢复 12', async () => {
  let clock = wednesday;
  const farmHome = { user: { vip: 0, last_t: wednesday + 1 } };
  const first = board([slot(0, 12)], 1, 12);
  const next = board([null, slot(0, 12)], 1, 12);
  const f = orderFixture(first, [next, board([])], { hbOrderLastOne: true, hbOrderLastOneMax: 2 });
  const result = await f.run({ now: () => clock, vip: () => Boolean(activeFarmVipMember(farmHome, clock)),
    onAction: () => { clock = wednesday + 1; } });
  assert.deepEqual([result.abandoned, result.submitted], [1, 1]);
  assert.deepEqual(f.writes, [['NCHBOrderRefresh', { task: 1 }], ['NCHBOrderCommit', { task: 2 }]]);
});

test('首周与当日上限取服务器数据，开启末日选项按节气截止时间绕过上限', async () => {
  const first = orderFixture(board([slot(2, 5)], 2), [], { hbFirstWeekScoreLimit: true });
  await first.run({ home: async () => ({ ...phase, score: 2500, beginTime: wednesday - 7 * 86_400 }) });
  assert.deepEqual(first.writes, []);
  const last = orderFixture(board([slot(1, 5)], 5), [], { autoHbOrderCommit: false, autoHbCommitLastDay: true,
    hbTodayOrderLimit: true, hbTodayOrderLimitMax: 5, hbWeekScoreLimit: true, hbWeekScoreLimitMax: 1000 });
  await last.run({ home: async () => ({ ...phase, endTime: wednesday + 86_400 }) });
  assert.deepEqual(last.writes, []);
  await last.run({ force: true, home: async () => ({ ...phase, endTime: wednesday + 86_399 }) });
  assert.deepEqual(last.writes, [['NCHBOrderCommit', { task: 1 }]]);
});

test('最早订单冷却后 901 秒严格过点才复查，拒绝库存错误后只回读仓库', async () => {
  const f = orderFixture(board([slot(2, 5, { status: 5, abandontime: wednesday + 12 }),
    slot(2, 5, { status: 5, abandontime: wednesday + 2 })]));
  await f.run();
  assert.deepEqual(f.calls, [['NCHBOrderHome', { type: 1 }]]);
  assert.equal(f.checks.due(wednesday + 903), false);
  assert.equal(f.checks.due(wednesday + 904), true);
  for (const [code, rereads] of [[-99, true], ['-99', true], ['-099', false], ['00', false]]) {
    const failure = { ...bad, ok: code === '00', data: { ecode: code } };
    const stock = orderFixture(board([slot(2, 5), slot(2, 5)]), [failure]);
    const result = await stock.run();
    assert.equal(result.stopped, failure);
    assert.equal(result.submitted, 0);
    assert.deepEqual(stock.writes, [['NCHBOrderCommit', { task: 1 }]]);
    const storage = [['GetStorage', {}], ['GetStorage', { buyway: 1 }]];
    assert.deepEqual(stock.calls, [['NCHBOrderHome', { type: 1 }], ...storage, ...(rereads ? storage : [])]);
  }
});

test('九槽全为特殊单时，缺货随机弃单使用原版前八槽的范围', async () => {
  const tasks = Array.from({ length: 9 }, () => slot(3, 100));
  const f = orderFixture(board(tasks, 1, 0), [], { normal: 90 });
  await f.run({ random: () => 0.999 });
  assert.deepEqual(f.writes, [['NCHBOrderRefresh', { task: 8 }]]);
});

test('确认订单后累加原槽位积分，达到本周上限即使回包有可交单也停止', async () => {
  const ordinary = slot(2, 5, { rewards: [{ type: 37, name: '阳光值', num: 999 }, { type: 37, name: '积分', num: 10 }] });
  const f = orderFixture(board([ordinary]), [board([slot(2, 5)], 3)], { hbWeekScoreLimit: true, hbWeekScoreLimitMax: 2060 });
  const notices = [];
  f.checks.setSunBalance(100);
  f.checks.setSunBalance('93');
  await f.run({ onAction: label => notices.push(label) });
  assert.match(notices[0], /积分：2060  阳光:1092$/);
  assert.deepEqual(f.writes, [['NCHBOrderCommit', { task: 1 }]]);
});

const offer = (itemId, name, fields = {}) => ({ itemId, name, type: 91, price: 7, buyTimes: 1, buyTimesLimit: 4, ...fields });
const skill = (id, lv, needExp) => ({ id, lv, needExp });

function maintenanceFixture({ farm, shop = {}, skills = {}, respond = () => ok() } = {}) {
  const worker = new DesktopJieqiClaims();
  const calls = [];
  const options = { farm: { ...FARM_DEFAULTS, ...farm }, onAction: () => {}, cgi: {
    async callNC(name, body) {
      calls.push([name, body]);
      if (name === 'NCHBShopHome') return ok(shop);
      if (name === 'NCHBSkillHome') return ok(skills);
      if (name === 'NCHBHome') return ok({ score: 200, score_gift_ex: 0, l_seed_ex: 0 });
      return ok();
    },
    async callNCOnce(name, body) { calls.push([name, body]); return respond(name, body); },
  } };
  return { calls, options, worker };
}

test('阳光商店采用首个合格商品和服务器余额，逐笔使用 type=2 与实际 itemId', async () => {
  const f = maintenanceFixture({ shop: { sun: 14, itemList: [offer(10, '双倍节气点'),
    offer(11, '节气点', { buyTimesLimit: 1 }), offer(37, '节气点'), offer(38, '节气点')] },
    respond: (() => { let count = 0; return () => ok({ sun: count++ === 0 ? 7 : 0 }); })() });
  assert.equal((await f.worker.runUpgrades(f.options, 'shop')).bought, 2);
  assert.deepEqual(f.calls, [['NCHBShopHome', { type: 2 }], ['NCHBShopBuy', { type: 2, id: 37 }], ['NCHBShopBuy', { type: 2, id: 37 }]]);
});

test('有机化肥支持子串，七色选项查原版的七彩名称，未配置目标时零笔兑换', async () => {
  const shop = { sun: 20, itemList: [offer(1, '小份有机化肥'), offer(9, '七彩精华')] };
  for (const [selection, match] of [['有机化肥', 1], ['七色精华', 9], ['红色营养液', undefined]]) {
    const f = maintenanceFixture({ farm: { hbAutoShopBuyItem: selection }, shop, respond: () => ok({ sun: 0 }) });
    const result = await f.worker.runUpgrades(f.options, 'shop');
    assert.equal(result.bought, match ? 1 : 0);
    assert.deepEqual(f.calls.slice(1), match ? [['NCHBShopBuy', { type: 2, id: match }]] : []);
  }
});

test('明确拒绝沿用原版本轮尝试计数，缺少确认余额结束兑换', async () => {
  let attempt = 0;
  const f = maintenanceFixture({ shop: { sun: 20, itemList: [offer(37, '节气点')] },
    respond: () => ++attempt === 1 ? { ...ok({ ecode: -2 }), ok: false } : ok() });
  const result = await f.worker.runUpgrades(f.options, 'shop');
  assert.deepEqual([attempt, result.bought, result.actions], [2, 1, 3]);
  assert.match(result.summary, /阳光余额未确认/);
});

test('按原版返回顺序升级所选祝福组，每项一次，以 needExp 与实际余额判断', async () => {
  let count = 0;
  const f = maintenanceFixture({ skills: { yinyangDian: 200, skillList: [skill(2, 1, 1), skill(16, 30, 1),
    skill(13, 5, 101), skill(22, 6, 99), skill(13, 5, 1), skill(3, 6, 1)] },
    respond: () => ok({ yinyangDian: count++ === 0 ? 99 : 0, effectValue: 103 }) });
  assert.equal((await f.worker.runUpgrades(f.options, 'skills')).upgraded, 2);
  assert.deepEqual(f.calls, [['NCHBSkillHome', {}], ['NCHBSkillLevelUp', { skillid: 13 }], ['NCHBSkillLevelUp', { skillid: 22 }]]);
  assert.deepEqual(desktopJieqiSkillDetails(13, 103), { name: '立秋', group: '收获果实数量增加', effect: '1.03%' });
  assert.deepEqual(desktopJieqiSkillDetails(5, 3), { name: '清明', group: '铲地可能获得节气点数量', effect: '3' });
});

test('商店和祝福写入期间切换授权，旧回包不计成功、不发后续请求', async () => {
  for (const mode of ['shop', 'skills']) {
    const sent = Promise.withResolvers();
    const response = Promise.withResolvers();
    let active = true;
    const f = maintenanceFixture({ shop: { sun: 21, itemList: [offer(37, '节气点')] },
      skills: { yinyangDian: 200, skillList: [skill(13, 1, 1), skill(22, 1, 1)] },
      respond: () => { sent.resolve(); return response.promise; } });
    const pending = f.worker.runUpgrades({ ...f.options, active: () => active,
      onAction: () => assert.fail('旧授权写入日志') }, mode);
    await sent.promise;
    active = false;
    response.resolve(ok({ sun: 14, yinyangDian: 199 }));
    const result = await pending;
    assert.deepEqual([result.actions, result.bought, result.upgraded, result.stopped], [2, 0, 0, undefined]);
    assert.equal(f.calls.length, 2);
  }
});

test('祝福回包未知时结束当前轮，结果确认但未返节气点也结束', async () => {
  for (const outcome of [bad, ok()]) {
    const f = maintenanceFixture({ skills: { yinyangDian: 200, skillList: [skill(13, 2, 100), skill(16, 2, 1)] }, respond: () => outcome });
    const result = await f.worker.runUpgrades(f.options, 'skills');
    assert.ok(result.stopped);
    assert.deepEqual(f.calls.slice(1), [['NCHBSkillLevelUp', { skillid: 13 }]]);
  }
});

test('完整首页保持原版次序，登录暂停时仍读取两项并独立领种', async () => {
  for (const allowWrites of [false, true]) {
    const f = maintenanceFixture({ shop: { sun: 7, itemList: [offer(37, '节气点')] },
      skills: { yinyangDian: 100, skillList: [skill(13, 1, 100)] }, respond: () => ok({ sun: 0, yinyangDian: 0 }) });
    const result = await f.worker.run({ ...f.options, seed: true, rewards: allowWrites, onlyWednesday: false,
      now: () => wednesday, maintenance: { farm: f.options.farm, allowWrites } });
    assert.ok(result.claimedSeed);
    assert.deepEqual(f.calls.map(([name]) => name), allowWrites
      ? ['NCHBHome', 'NCHBShopHome', 'NCHBShopBuy', 'NCHBSkillHome', 'NCHBSkillLevelUp', 'NCHBSunGift', 'NCHBGetSeeds', 'NCBag']
      : ['NCHBHome', 'NCHBShopHome', 'NCHBSkillHome', 'NCHBGetSeeds', 'NCBag']);
  }
  const f = orderFixture(board([slot(2, 3)]));
  await f.run({ allowWrites: false });
  assert.deepEqual(f.calls, [['NCHBOrderHome', { type: 1 }]]);
  assert.deepEqual(f.writes, []);
});
