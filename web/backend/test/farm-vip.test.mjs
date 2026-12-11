import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { buildFarmSign } from '../src/qq/session.ts';
import { runFarmVipDaily } from '../src/workers/modules/farmVip.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const qq = '910003';
const uid = '80000000000000001';
const now = 1925409600;
const newGift = '2273002';
const oldGift = 'get';
const open = '2033003';
const upgrade = '2033007';
const vipActions = new Set([newGift, oldGift, open, upgrade]);

function fixture(tier = 2, lvGift = 0, lands = [{ level: 1 }, { level: 2 }]) {
  const home = { errorCode: 0, user: { uId: uid, vip: tier, lv_gift: lvGift, last_t: now + 600, exp: 500 },
    newland: lands, farmlandStatus: [] };
  const sent = [];
  const notes = [];
  const replies = new Map();
  const session = {
    qq, uId: uid, loggedIn: true, now: () => now * 1000, farmNow: () => now * 1000,
    authMode: () => 'oauth', gtk: () => '1234', syncServerUnixSec() {},
    markExpired() { this.loggedIn = false; this.authExpired = true; },
    async fetch(address, init) {
      const url = new URL(address);
      const act = url.searchParams.get('act');
      const form = Object.fromEntries(new URLSearchParams(init.body));
      sent.push({ act, url, form });
      const response = replies.get(act)?.shift() ?? (vipActions.has(act) ? { ecode: 0 } : { ecode: -5 });
      if (response instanceof Error) throw response;
      if (response instanceof Response) return response;
      return Response.json(response);
    },
  };
  const cgi = new CgiClient(session, '');
  cgi.setPacing(false);
  const context = { cgi, qq, home: () => home, now: () => now, upgradeEnabled: () => true, check: (reply) => !reply.authExpired,
    note: (...args) => notes.push(args) };
  const actions = () => sent.filter(({ act }) => vipActions.has(act)).map(({ act, form }) => [act, form.id]);
  return { home, context, notes, session, cgi, sent, replies, actions };
}

test('有效 VIP 依次领取新版两档和旧版档位，补齐容量后按原地块编号升到三级', async () => {
  const { context, sent, replies, notes, actions } = fixture();
  replies.set(newGift, [{ ecode: 3 }, { ecode: '0', pkg: [{ name: '化肥', num: '2' }] }]);
  replies.set(oldGift, [{ ecode: 0, direction: '已经领取' }, { ecode: 0 }]);
  replies.set(upgrade, [{ ecode: 0, level: 2 }, { ecode: 0, level: 3 }, { ecode: 0, level: 3 }]);
  assert.equal(await runFarmVipDaily(context), true);
  assert.deepEqual(actions(), [[newGift, '1'], [newGift, '2'], [oldGift, '1'], [oldGift, '2'],
    [open, '0'], [upgrade, '1'], [upgrade, '1'], [upgrade, '2']]);
  const base = { ...buildFarmSign(now), appid: '353', uIdx: '0', uinY: qq };
  for (const { url, act, form } of sent) {
    assert.equal(url.hostname, 'nc.qzone.qq.com');
    assert.equal(url.searchParams.get('g_tk'), '1234');
    assert.equal(url.pathname, act === oldGift ? '/cgi-bin/cgi_farm_vip' : '/cgi-bin/exchange');
    assert.deepEqual(form, { ...base, id: form.id, ...([newGift, oldGift].includes(act) ? { uinX: '' } : {}) });
  }
  assert.deepEqual(notes, [['领取VIP每日礼包成功：化肥×2 '], ['领取VIP2礼包成功'], ['扩建VIP土地成功'],
    ['升级[V2]号地到 2 级'], ['升级[V2]号地到 3 级'], ['升级[V3]号地到 3 级']]);
});

test('部分领取仍逐档访问旧礼包，新版奖励保留数量原文', async () => {
  const { context, home, replies, notes, actions } = fixture(3, '101');
  delete home.newland;
  replies.set(newGift, [{ ecode: 0, pkg: [{ name: '化肥', num: '02' }] }, { ecode: 1 }]);
  replies.set(oldGift, [{ direction: '已经领取' }, { ecode: 0 }, { direction: '已经领取' }]);
  assert.equal(await runFarmVipDaily(context), true);
  assert.deepEqual(actions(), [[newGift, '1'], [newGift, '2'], [oldGift, '1'], [oldGift, '2'], [oldGift, '3']]);
  assert.deepEqual(notes, [['领取VIP每日礼包成功：化肥×02 '], ['领取VIP2礼包成功']]);
});

test('每日礼包两档共用奖励明细，旧礼包按回包原文记日志', async () => {
  const { context, home, replies, notes } = fixture(3);
  delete home.newland;
  replies.set(newGift, [
    { ecode: 0, pkg: [{ name: '种子', num: '02' }, { name: '化肥', num: 1 }] },
    { ecode: 0, pkg: [{ name: '金币', num: 50 }] },
  ]);
  replies.set(oldGift, [{ ecode: -3 }, { ecode: 3, direction: '已经领取' }, new Error('连接中断')]);
  await runFarmVipDaily(context);
  assert.deepEqual(notes, [
    ['领取VIP每日礼包成功：种子×02 化肥×1 '],
    ['领取VIP每日礼包成功：种子×02 化肥×1 金币×50 '],
    ['领取VIP1礼包成功'],
  ]);
});

test('每日礼包保留缺字段的奖励条目及原有顺序', async () => {
  const { context, home, replies, notes } = fixture(1, 1);
  delete home.newland;
  replies.set(newGift, [
    { ecode: 0, pkg: [{ name: '种子' }, { num: '02' }, {}, { name: '', num: 0 }] },
    { ecode: 3 },
  ]);
  await runFarmVipDaily(context);
  assert.deepEqual(notes, [['领取VIP每日礼包成功：种子× ×02 × ×0 ']]);
});

test('会员字段按原版位宽读取，礼包和升地保留大整数及文本零规则', async () => {
  const { context, home, replies, notes, actions } = fixture('4294967298', '4294967307', [{ level: '$1' }, { level: '4294967299' }]);
  home.user.last_t = `$${(now + 1).toString(16)}`;
  replies.set(oldGift, [{ ecode: -10004 }]);
  replies.set(newGift, [new Response('{"ecode":0.5,"pkg":[{"name":"点券","num":9007199254740993},{"name":"种子","num":2.5}]}'),
    new Response('{"ecode":"0","pkg":[{"name":"金币","num":99}]}', { status: 201 })]);
  replies.set(open, [new Response('{"ecode":"0"}', { status: 201 })]);
  replies.set(upgrade, [{ ecode: '0', level: '异常' }, new Response('{"ecode":0,"level":9007199254740993}')]);
  assert.equal(await runFarmVipDaily(context), true);
  assert.deepEqual(actions(), [[newGift, '1'], [newGift, '2'], [open, '0'], [upgrade, '1'], [upgrade, '1']]);
  assert.deepEqual(notes, [['领取VIP每日礼包成功：点券×9007199254740993 种子×2 '],
    ['升级[V2]号地到 异常 级'], ['升级[V2]号地到 9007199254740993 级']]);
});

test('会员到期等于当前时间时跳过，旧礼包已全部领完仍领取新版并允许补地', async () => {
  const { context, home, actions, sent } = fixture(3, '111', [{ level: 1 }, { level: 1 }, { level: 1 }]);
  home.user.last_t = now;
  assert.equal(await runFarmVipDaily(context), true);
  assert.deepEqual(actions(), []);
  home.user.last_t++;
  context.upgradeEnabled = () => false;
  assert.equal(await runFarmVipDaily(context), true);
  assert.deepEqual(actions(), [[newGift, '1'], [newGift, '2'], [open, '0'], [open, '0']]);
  sent.length = 0;
  delete home.newland;
  assert.equal(await runFarmVipDaily(context), true);
  assert.deepEqual(actions(), [[newGift, '1'], [newGift, '2']]);
});

test('扩建完成后读取一次升级开关，本轮沿用入口值，下一轮重新读取', async () => {
  const { context, actions, sent, replies, home } = fixture(2, 11, [{ level: 1 }, { level: 2 }]);
  const reads = [];
  context.upgradeEnabled = () => {
    reads.push(actions().at(-1));
    return reads.length === 1;
  };
  replies.set(upgrade, [{ ecode: 0, level: 2 }, { ecode: 0, level: 3 }, { ecode: 0, level: 3 }]);
  await runFarmVipDaily(context);
  assert.deepEqual(reads, [[open, '0']]);
  assert.deepEqual(actions().slice(-3), [[upgrade, '1'], [upgrade, '1'], [upgrade, '2']]);
  sent.length = 0;
  home.newland.push({ level: 1 });
  await runFarmVipDaily(context);
  assert.deepEqual(reads, [[open, '0'], [newGift, '2']]);
  assert.deepEqual(actions(), [[newGift, '1'], [newGift, '2']]);
});

test('领取后按新首页计算补地，扩建后重新检查有效期和升级槽位', async () => {
  for (const expire of [false, true]) {
    const { context, home, actions, replies } = fixture(2, 0, [{ level: 1 }]);
    let clock = now;
    let latest = home;
    context.home = () => latest;
    context.now = () => clock;
    let newGifts = 0;
    context.note = (label) => {
      if (label.startsWith('领取VIP每日礼包成功') && ++newGifts === 2) {
        latest = { ...home, user: { ...home.user, vip: 1, lv_gift: 1, last_t: now + 1 }, newland: [{ level: 3 }] };
      }
      if (label === '扩建VIP土地成功') {
        latest = { ...latest, newland: [{ level: 3 }, { level: 2 }] };
        if (expire) clock = now + 1;
      }
    };
    replies.set(upgrade, [{ ecode: 0, level: 3 }]);
    assert.equal(await runFarmVipDaily(context), true);
    const expected = [[newGift, '1'], [newGift, '2'], [open, '0']];
    if (!expire) expected.push([upgrade, '2']);
    assert.deepEqual(actions(), expected);
  }
});

test('升级成功回包省略等级时用完当前地块的次数后转到下一块', async () => {
  const { context, replies, actions, notes } = fixture(1, 1, [{ level: 1 }, { level: 2 }]);
  replies.set(upgrade, [{ ecode: 0 }, { ecode: 0 }, { ecode: 0, level: 3 }]);
  assert.equal(await runFarmVipDaily(context), true);
  assert.deepEqual(actions(), [[newGift, '1'], [newGift, '2'], [upgrade, '1'], [upgrade, '1'], [upgrade, '2']]);
  assert.deepEqual(notes.filter(([label]) => label.startsWith('升级')), [
    ['升级[V2]号地到  级'], ['升级[V2]号地到  级'], ['升级[V3]号地到 3 级'],
  ]);
});

test('升级日志保留等级原文，升级次数仍按整数等级判断', async () => {
  const { context, replies, notes, actions } = fixture(1, 1, [{ level: 1 }, { level: 3 }]);
  replies.set(upgrade, [{ ecode: 0, level: '02' }, { ecode: 0, level: '03' }]);
  await runFarmVipDaily(context);
  assert.deepEqual(actions().slice(2), [[upgrade, '1'], [upgrade, '1']]);
  assert.deepEqual(notes.slice(-2), [['升级[V2]号地到 02 级'], ['升级[V2]号地到 03 级']]);
});

test('服务端直接返回满级时跳到下一块，任一升级明确拒绝后结束升级', async () => {
  const { context, replies, actions } = fixture(3, 111, [{ level: 1 }, { level: 1 }, { level: 1 }, { level: 3 }, { level: 3 }]);
  replies.set(upgrade, [{ ecode: 0, level: 3 }, { ecode: 4 }]);
  assert.equal(await runFarmVipDaily(context), true);
  assert.deepEqual(actions(), [[newGift, '1'], [newGift, '2'], [upgrade, '1'], [upgrade, '2']]);
});

test('六档会员按容量逐个补地，拒绝后仍处理剩余缺口', async () => {
  for (const [tier, capacity] of [[1, 2], [2, 3], [3, 5], [4, 6], [5, 7], [6, 8], [7, 0]]) {
    const { context, replies, actions, notes } = fixture(tier, '1'.repeat(tier), [{ level: 3 }]);
    context.upgradeEnabled = () => false;
    replies.set(open, [{ ecode: 3 }]);
    await runFarmVipDaily(context);
    const missing = Math.max(0, capacity - 1);
    assert.deepEqual(actions().slice(2), Array.from({ length: missing }, () => [open, '0']));
    assert.equal(notes.filter(([label]) => label === '扩建VIP土地成功').length, Math.max(0, missing - 1));
  }
});

test('主页已有 VIP 地省略等级时保留槽位，从零级升至三级', async () => {
  const { context, replies, actions } = fixture(1, 1, [{ level: 3 }, { cropId: 0 }]);
  replies.set(upgrade, [1, 2, 3].map(level => ({ ecode: 0, level })));
  await runFarmVipDaily(context);
  assert.deepEqual(actions().slice(2), [[upgrade, '2'], [upgrade, '2'], [upgrade, '2']]);
});

test('首个扩建回包丢失后仍处理第二个缺口，只记录已确认的扩建', async () => {
  const { context, sent, replies, actions, notes } = fixture(1, 1, []);
  replies.set(open, [new Error('未收到回包')]);
  assert.equal(await runFarmVipDaily(context), true);
  assert.deepEqual(actions(), [[newGift, '1'], [newGift, '2'], [open, '0'], [open, '0']]);
  assert.equal(notes.filter(([label]) => label === '扩建VIP土地成功').length, 1);
  sent.length = 0;
  replies.set(newGift, [{ ecode: -10004 }]);
  assert.equal(await runFarmVipDaily(context), false);
  assert.deepEqual(actions(), [[newGift, '1']]);
});

test('暂停登录和凌晨分时共用自家快照，签到开关关闭仍执行且新授权清除旧会员状态', async (t) => {
  const { home, cgi, session, sent, replies, actions } = fixture(1, 1, [{ level: 3 }, { level: 3 }]);
  const worker = new AccountWorker(1, session, cgi, { fishes: () => [] }, { push() {} },
    { ...FARM_DEFAULTS, closeLoginSign: true, noFullBag: true }, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, enablePacing: false, loginFarm: true, autoWorkAfterLogin: false });
  t.after(() => worker.clearRanchSession());
  assert.equal(worker.canWork('farm'), false);
  await Promise.all([worker.initializeDesktopFarmLogin(home), worker.initializeDesktopFarmLogin(home)]);
  assert.deepEqual(actions(), [[newGift, '1'], [newGift, '2']]);
  assert.deepEqual(sent.filter(({ act, url }) => vipActions.has(act) || url.pathname.includes('zhuanpan_index')).map(({ act }) => act),
    [newGift, newGift, null]);
  replies.set(newGift, [{ ecode: 0 }, { ecode: -10004 }]);
  assert.equal(await worker.runDesktopFarmDaily(), false);
  assert.equal(session.loggedIn, false);
  assert.deepEqual(actions(), [[newGift, '1'], [newGift, '2'], [newGift, '1'], [newGift, '2']]);
  session.loggedIn = true;
  await worker.initializeDesktopFarmLogin();
  assert.equal(actions().length, 4);
});

test('首页用 user.exp 校验金币快照，精确余额可被有效空字段清零', t => {
  const { cgi, session } = fixture(1, 0, []);
  const worker = new AccountWorker(1, session, cgi, {}, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  t.after(() => worker.clearRanchSession());
  worker.hydrateFarmData({ user: { exp: '4294967296', money: '9007199254740999', coupon: '9007199254740997' } });
  for (const home of [{ user: { exp: 0, money: 1 } }, { user: { money: 7 } }, { exp: 1, money: 2 }]) {
    worker.hydrateFarmData(home);
    assert.equal(worker.snapshot().farm.wallet.moneyExact, '9007199254740999');
    assert.equal(worker.snapshot().farm.wallet.couponExact, '9007199254740997');
  }
  worker.hydrateFarmData({ user: { exp: 1, money: '-$10', coupon: '$12c' } });
  assert.equal(worker.snapshot().farm.essence.couponBalance, 300);
  assert.equal(worker.snapshot().farm.wallet.couponExact, undefined);
  assert.equal(worker.snapshot().farm.wallet.money, -16);
  assert.equal(worker.snapshot().farm.wallet.moneyExact, undefined);
  worker.hydrateFarmData({ user: { exp: 1 }, money: 4, coupon: 99 });
  assert.equal(worker.snapshot().farm.wallet.money, 0);
  assert.equal(worker.snapshot().farm.wallet.coupon, 0);
  assert.equal(worker.snapshot().farm.essence.couponBalance, 0);
});

test('农场状态合计对精确分项先求和，大额相抵与换日后清除旧精确合计', t => {
  const { cgi, session } = fixture(1, 0, []);
  const worker = new AccountWorker(1, session, cgi, {}, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
  t.after(() => worker.clearRanchSession());
  let totals = { harvestExp: 1, helpExp: 2, harvestMoney: 9007199254740992, otherMoney: -9007199254740992,
    harvestCoupon: Number.MAX_SAFE_INTEGER, otherCoupon: 2, exact: { harvestMoney: '9007199254740993' } };
  t.mock.method(worker.farmDaily, 'snapshot', () => totals);
  const farm = JSON.parse(JSON.stringify(worker.snapshot().farm));
  assert.equal(farm.todayMoney, 1);
  assert.equal(farm.todayExp, 3);
  assert.deepEqual(farm.todayExact, { todayCoupon: '9007199254740993' });
  totals = { harvestExp: 0, helpExp: 0, harvestMoney: 0, otherMoney: 0, harvestCoupon: 0, otherCoupon: 0 };
  assert.equal(worker.snapshot().farm.todayExact, undefined);
});

test('精华菜单成功刷新列表后，钱包等下次农场首页校准点券', async t => {
  const { cgi, session, sent, replies } = fixture();
  const worker = new AccountWorker(1, session, cgi, {}, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  t.after(() => worker.clearRanchSession());
  worker.hydrateFarmData({ user: { exp: 1, coupon: 250 } });
  replies.set('refresh', [{ ecode: 0 }]);
  replies.set('index', [{ ecode: 0, list: [], crop_list: [], num: 3 }]);
  const result = await worker.executePopupAction('刷新合成列表', 'farm', { confirmed: true });
  assert.equal(result.message, '刷新合成种子列表成功 点券-200');
  assert.deepEqual(sent.map(({ act }) => act), ['refresh', 'index']);
  assert.equal(worker.snapshot().farm.wallet.coupon, 250);
  assert.equal(worker.snapshot().farm.essence.couponBalance, 250);
  worker.hydrateFarmData({ user: { exp: 1, coupon: 50 } });
  assert.equal(worker.snapshot().farm.wallet.coupon, 50);
  assert.equal(worker.snapshot().farm.essence.couponBalance, 50);
});

test('菜地状态保留 VIP 数组原位，按等级计算成熟时间并在会员到期时移除', (t) => {
  const { home, cgi, session } = fixture(3, 111, [
    { cropId: 0, cropStatus: 0 }, null,
    { cropId: 40, cropStatus: 3, plantTime: now - 100, level: 2, harvestTimes: 1 },
    { cropId: 40, cropStatus: 6, plantTime: now - 8000, level: 1 },
  ]);
  home.farmlandStatus = [{ a: 0, b: 0 }];
  home.serverTime = { time: now };
  const gamedata = { crop: () => ({ name: '牧草', level: 1, matureSeconds: 3600, harvestNum: 3, stageTexts: ['', '', '生长中'] }) };
  const worker = new AccountWorker(1, session, cgi, gamedata, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  t.after(() => worker.clearRanchSession());
  worker.hydrateFarmData(home);
  assert.deepEqual(worker.snapshot().farm.lands.map(({ landId, vipSlot, state, ripeIn }) => [landId, vipSlot, state, ripeIn]), [
    [1, undefined, '空地', null], [31, 1, '空地', null], [33, 3, '生长中', 2300], [34, 4, '已成熟', 0],
  ]);
  assert.equal(worker.snapshot().farm.lands[2].season, '第2/3季 · 生长中');
  worker.hydrateFarmData({ user: { exp: 601 } });
  assert.equal(worker.snapshot().farm.lands.length, 4);
  worker.hydrateFarmData({ ...home, serverTime: { time: home.user.last_t } });
  assert.equal(worker.snapshot().farm.lands.length, 1);
});

test('普通地和会员地对同一个首页时钟与特殊生长状态显示相同的成熟倒计时', t => {
  const { home, cgi, session } = fixture(1, 0, [
    { cropId: 40, cropStatus: 8, plantTime: now - 60, level: 1 },
  ]);
  home.farmlandStatus = [{ a: 40, b: -1, q: now - 60, h: 1 }];
  home.serverTime = { time: now + 10 };
  const worker = new AccountWorker(1, session, cgi, { crop: () => ({ name: '牧草', matureSeconds: 100 }) },
    { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
  t.after(() => worker.clearRanchSession());
  worker.hydrateFarmData(home);
  assert.deepEqual(worker.snapshot().farm.lands.map(l => [l.seedName, l.ripeIn]), [['牧草', 30], ['牧草', 30]]);
});

test('时光首页按地色和本账号已读商店目录更新成熟倒计时', t => {
  const { cgi, session } = fixture();
  const worker = new AccountWorker(1, session, cgi,
    { crop: id => ({ id, name: String(id), matureSeconds: 27001, level: 0, organicSeed: id === 12 }) },
    { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
  t.after(() => worker.clearRanchSession());
  const farmlandstatus = [[11, 2, 8], [12, 4, -1], [13, 8, 2], [6085, 2, 2], [11, 8, 6], [11, 8, 7]]
    .map(([a, bitmap, b], i) => ({ landid: i + 1, a, bitmap, b, q: now - 100 }));
  const read = () => {
    worker.hydrateTimeFarmHome({ ecode: 0, res: { farmlandstatus } }, now);
    return worker.snapshot().farm.timeLands.map(land => land.ripeIn);
  };
  assert.deepEqual(read(), [23900, 24200, 19700, 26901, 0, null]);
  const data = { ecode: 0, shop: [{ itemtype: 1, itemid: 13 }] };
  worker.observeFarmNativeReply('NCCheckTimeSeed', { ok: true, raw: JSON.stringify(data), data }, {});
  assert.deepEqual(read(), [23900, 24200, 21500, 26901, 0, null]);
  const emptyShop = { ecode: 0, shop: [] };
  worker.observeFarmNativeReply('NCCheckTimeSeed', { ok: true, raw: JSON.stringify(emptyShop), data: emptyShop }, {});
  assert.equal(read()[2], 21500);
  worker.hydrateFarmData({ farmlandStatus: [{ a: 11, b: 6 }] });
  assert.equal(worker.snapshot().farm.lands.length, 1);
  session.applyAuth = (_auth, meta) => { session.qq = meta.qq; session.uId = meta.uId; };
  worker.applyAuth({}, { qq: '910004', uId: '80000000000000002' });
  assert.deepEqual(worker.snapshot().farm.lands, []);
  assert.deepEqual(worker.snapshot().farm.timeLands, []);
  assert.deepEqual(read(), [23900, 24200, 19700, 26901, 0, null]);
});

test('VIP 翻地用原版表单，空位和标签矛盾均无写入，翻地后更新菜地', async (t) => {
  const { home, cgi, session, sent, replies } = fixture(2, 11, [null, { cropId: 40, cropStatus: 6, level: 2 }]);
  const cleared = { ...home, newland: [null, { cropId: 0, cropStatus: 0, level: 2 }] };
  replies.set('run', [home, home, cleared]);
  replies.set('2033005', [{ ecode: 0, landid: 2 }]);
  const worker = new AccountWorker(1, session, cgi, { crop: () => undefined, fishes: () => [] }, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  t.after(() => worker.clearRanchSession());
  const act = (slot, label = '翻地', targetId = slot) => worker.executePopupAction(label, 'farm', { menu: 'FarmMenu', vipSlot: slot, targetId });
  assert.equal((await act(1)).ok, false);
  assert.equal((await act(2, '翻地', 1)).ok, false);
  assert.equal((await act(2, '收获')).ok, false);
  assert.deepEqual(await act(2), { ok: true, message: 'V2 翻地成功' });
  assert.deepEqual(sent.map(({ act }) => act), ['run', 'run', '2033005', 'run']);
  assert.deepEqual(sent[2].form, { ...buildFarmSign(now), appid: '353', uIdx: '0', uinY: qq, id: '2' });
  assert.equal(worker.snapshot().farm.lands[0].state, '空地');
});

test('VIP 翻地刷经验按回包重复，缺牧草补 75 粒，经验刷满后按设置清理', async (t) => {
  const { home, cgi, session, sent, replies } = fixture(1, 1, [{ cropId: 0, cropStatus: 0, level: 3 }]);
  replies.set('run', [home, home]);
  replies.set('2033005', [{ ecode: 1, direction: '已是空地' }, { ecode: 0, landid: 1 }, { ecode: 0, landid: 1 }]);
  replies.set('getUserSeed', [[{ type: 2, cId: 40, amount: 100 }], [{ type: 1, cId: 40, amount: 75 }]]);
  replies.set('buySeed', [{ code: 1 }]);
  replies.set('2033002', [{ ecode: 0, exp: 2, landid: 1 }, { ecode: '0', exp: '0', landid: 1 }]);
  const worker = new AccountWorker(1, session, cgi, { fishes: () => [] }, { push() {} },
    { ...FARM_DEFAULTS, autoFreshExpOnly: true }, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false });
  t.after(() => worker.clearRanchSession());
  const result = await worker.executePopupAction('翻地刷经验', 'farm', { menu: 'FarmMenu', vipSlot: 1, targetId: 1 });
  assert.deepEqual(result, { ok: true, message: 'V1 今日种植经验已刷满' });
  assert.deepEqual(sent.map(({ act }) => act), ['run', '2033005', 'getUserSeed', 'buySeed', 'getUserSeed',
    '2033002', '2033005', '2033002', '2033005', 'run']);
  assert.deepEqual(sent.filter(({ act }) => act === '2033002').map(({ form }) => form), [1, 2].map(() => ({
    ...buildFarmSign(now), appid: '353', uIdx: '0', uinY: qq, crop_id: '40', landid: '1',
  })));
  assert.equal(sent[3].form.cId, '40');
  assert.equal(sent[3].form.number, '75');
});

test('VIP 训练遇未知回包回读菜地，授权过期立即结束', async (t) => {
  const { home, cgi, session, sent, replies } = fixture(1, 1, [{ cropId: 0, cropStatus: 0 }]);
  replies.set('run', [home, home, home]);
  replies.set('2033005', [{ ecode: 0 }, { ecode: 0 }]);
  replies.set('getUserSeed', [[{ type: 1, cId: 40, amount: 50 }], [{ type: 1, cId: 40, amount: 50 }]]);
  replies.set('2033002', [{ ecode: 0 }, { ecode: -10004 }]);
  const worker = new AccountWorker(1, session, cgi, { fishes: () => [] }, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  t.after(() => worker.clearRanchSession());
  const act = () => worker.executePopupAction('翻地刷经验', 'farm', { menu: 'FarmMenu', vipSlot: 1, targetId: 1 });
  assert.equal((await act()).ok, false);
  assert.deepEqual(sent.map(({ act }) => act), ['run', '2033005', 'getUserSeed', '2033002', 'run']);
  sent.length = 0;
  assert.equal((await act()).ok, false);
  assert.deepEqual(sent.map(({ act }) => act), ['run', '2033005', 'getUserSeed', '2033002']);
  assert.equal(session.loggedIn, false);
  assert.equal(worker.snapshot().farm.lands.length, 0);
});

test('VIP 训练写入排在后台操作后，系统繁忙标记阻止本会话再次训练', async (t) => {
  const { home, cgi, session, sent, replies } = fixture(1, 1, [{ cropId: 0, cropStatus: 0 }]);
  replies.set('run', [home, home, home]);
  replies.set('2033005', [{ ecode: 0 }]);
  replies.set('getUserSeed', [[{ type: 1, cId: 40, amount: 50 }]]);
  replies.set('2033002', [{ ecode: 1, direction: '系统繁忙，请稍候重试' }]);
  const worker = new AccountWorker(1, session, cgi, { fishes: () => [] }, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  t.after(() => worker.clearRanchSession());
  await cgi.farmHarvestVipLands();
  assert.equal(sent[0].act, '2033004');
  assert.deepEqual(sent[0].form, { ...buildFarmSign(now), appid: '353', uIdx: '0', uinY: qq });
  sent.length = 0;

  let finishAutomaticWrite;
  const inFlight = worker.farmEngine.withVipLands(() => new Promise((resolve) => { finishAutomaticWrite = resolve; }));
  const act = () => worker.executePopupAction('翻地刷经验', 'farm', { menu: 'FarmMenu', vipSlot: 1, targetId: 1 });
  const pending = act();
  await Promise.resolve();
  assert.equal(sent.length, 0);
  finishAutomaticWrite();
  await inFlight;
  assert.equal((await pending).ok, false);
  assert.equal(worker.farmEngine.busyVipSlots.has(1), true);
  assert.deepEqual(sent.map(({ act }) => act), ['run', '2033005', 'getUserSeed', '2033002', 'run']);
  sent.length = 0;
  assert.equal((await act()).ok, false);
  assert.deepEqual(sent.map(({ act }) => act), ['run']);
  worker.clearRanchSession();
  assert.equal(worker.farmEngine.busyVipSlots.has(1), false);
});
