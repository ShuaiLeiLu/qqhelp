import assert from 'node:assert/strict';
import test from 'node:test';
import { RANCH_DEFAULTS } from '../src/config.ts';
import {
  actRanchNative,
  ranchFamilyFields,
  readRanchNative,
  runRanchNativeRound,
} from '../src/workers/modules/ranchNative.ts';
import { resetRanchFamilyRuntimeState } from '../src/workers/modules/ranchFamily.ts';
import {
  ranchOrdinaryVacancies,
  ranchStockCheckDue,
  stockRanchHouse,
} from '../src/workers/modules/ranchStock.ts';

function makeReply(data, extra = {}) {
  return { ok: true, raw: JSON.stringify(data), data, message: '', ...extra };
}

function makeGamedata() {
  const animals = [
    { id: 101, name: '金丝猴', house: 'wo', level: 1, goldDiamond: true },
    { id: 102, name: '雪豹', house: 'pe', level: 2, goldDiamond: true },
    { id: 201, name: '绵羊', house: 'pe', level: 1, goldDiamond: false },
  ];
  return {
    animals,
    animal: (id) => animals.find((a) => a.id === id),
    ranchGoldBookChapters: () => [
      {
        name: '第一章',
        type: 1,
        volume: 1,
        chapter: 1,
        animals: [
          { id: 101, level: 4, green: 2, blue: 1, red: 0 },
        ],
      },
    ],
  };
}

function createClaims() {
  const claimedKeys = new Set();
  return {
    claimedKeys,
    async execute(rewardKey, read, claim) {
      if (claimedKeys.has(rewardKey)) {
        return { ok: true, actions: 0, summary: `${rewardKey}:already_claimed` };
      }
      const state = await read();
      if (state === 'claimed') {
        claimedKeys.add(rewardKey);
        return { ok: true, actions: 0, summary: `${rewardKey}:claimed` };
      }
      const res = await claim();
      if (res.ok) claimedKeys.add(rewardKey);
      return res;
    },
  };
}

function createWorkContext(handler, optionsOverrides = {}, extra = {}) {
  const calls = [];
  const logs = [];
  let expiredReason = '';
  const cgi = {
    async callShark(channel, endpoint, params = {}) {
      calls.push({ channel, endpoint, params });
      return handler(channel, endpoint, params, calls.length);
    },
  };
  const claims = extra.claims ?? createClaims();
  const ctx = {
    accountId: extra.accountId ?? 42,
    uid: '8000042001',
    qq: '42001',
    cgi,
    gamedata: makeGamedata(),
    options: { ...RANCH_DEFAULTS, ...optionsOverrides },
    claims,
    nowSeconds: () => extra.nowSec ?? Date.UTC(2031, 0, 1, 6, 0, 0) / 1000, // 14:00 Beijing time
    active: () => extra.active ?? true,
    log: (scope, message) => logs.push({ scope, message }),
    onAuthExpired: (message) => { expiredReason = message; },
  };
  return { ctx, calls, logs, claims, getExpired: () => expiredReason };
}

test('ranchFamilyFields: 仅返回冻结原生字段键，零插件 ID 与零鲨鱼文案', () => {
  const { fields } = ranchFamilyFields(makeGamedata());
  assert.ok(fields.length >= 40, `expected >=40 native fields, got ${fields.length}`);
  const allowedKinds = new Set(['boolean', 'integer', 'choice', 'multi', 'text']);
  const keys = new Set();
  for (const field of fields) {
    assert.ok(
      field.key.startsWith('mcFamily') || field.key.startsWith('ranchFamilyRules.') || field.key.startsWith('sprite'),
      `unexpected non-native field key: ${field.key}`,
    );
    assert.equal(keys.has(field.key), false, `duplicate field key: ${field.key}`);
    keys.add(field.key);
    assert.ok(allowedKinds.has(field.kind), `invalid kind ${field.kind} on ${field.key}`);
    assert.equal(/shark|plugin|番茄|戒版|赞赏码|朝暮夕阳/i.test(`${field.key} ${field.label}`), false);
    if (field.options) {
      for (const opt of field.options) {
        assert.equal(typeof opt.id, 'number');
        assert.equal(typeof opt.name, 'string');
      }
    }
  }
});

test('ranch_ext: 图鉴同步、二次确认拦截、章节/金钻8项兑换与黄金卡249阈值秒熟', async () => {
  const { ctx, calls } = createWorkContext((_ch, ep, params) => {
    if (ep === 'cgi_enter') {
      return makeReply({
        ecode: 0,
        c249: 0,
        animal: [{ serial: 7, cId: 101, status: 2, statusNext: 3, buyTime: 1700000000, growTimeNext: 7200 }],
      });
    }
    if (ep === 'cgi_new_handbox' && params.act === 'index') {
      return makeReply({ ecode: 0, green_mn: 4, blue_mn: 2, red_mn: 0 });
    }
    if (ep === 'cgi_new_handbox' && params.act === 'dui') {
      return makeReply({ ecode: 0, free_cnt: 1 });
    }
    if (ep === 'cgi_new_handbox' && params.act === 'pai_open') {
      return makeReply({ ecode: 0 });
    }
    if (ep === 'cgi_new_handbox' && params.act === 'exchange') {
      return makeReply({ ecode: 0 });
    }
    if (ep === 'cgi_get_package') {
      return makeReply([
        { type: 9, tId: 101, amount: 2 },
        { type: 7, tId: 30, amount: 5 }, // 1h 有机罐头 x5
      ]);
    }
    if (ep === 'cgi_farm_get_virtualtools') {
      return makeReply({ ecode: 0, virtualtool: [{ id: 249, name: '黄金动物卡', num: 3 }] });
    }
    if (ep === 'cgi_get_rep_history') {
      return makeReply([{ cId: 10101, harvest: 6 }]);
    }
    return makeReply({ ecode: 0 });
  }, { mcAutoGoldCard: true, mcGoldCardMin: 1 });

  // 1. atlas_refresh 并验证 readRanchNative('ranch_ext') 回显图鉴行
  const ref = await actRanchNative(ctx, 'ranch_ext', 'atlas_refresh', {});
  assert.equal(ref.ok, true);
  assert.match(ref.summary, /共 1 项/);
  const snap = await readRanchNative(ctx, 'ranch_ext');
  assert.equal(snap.module, 'ranch_ext');
  assert.equal(snap.rows.some((r) => r.id === 'atlas-101'), true);

  // 2. atlas_exchange 缺少 confirmed: true 必须拒绝且零请求
  calls.length = 0;
  const rejectedEx = await actRanchNative(ctx, 'ranch_ext', 'atlas_exchange', { items: [{ itemId: 101, count: 1 }] });
  assert.equal(rejectedEx.ok, false);
  assert.equal(calls.length, 0);

  // 3. atlas_exchange 带 confirmed: true：服务端现查玛瑙余额，兑换章节幼崽 101 + 自动翻牌 + 金钻 8 项 #1
  const okEx = await actRanchNative(ctx, 'ranch_ext', 'atlas_exchange', {
    items: [{ itemId: 101, count: 1 }, { itemId: 1, count: 1 }],
    confirmed: true,
  });
  assert.equal(okEx.ok, true);
  assert.equal(calls.some((c) => c.endpoint === 'cgi_new_handbox' && c.params.act === 'index'), true);
  assert.equal(calls.some((c) => c.endpoint === 'cgi_new_handbox' && c.params.act === 'dui' && c.params.id === 101), true);
  assert.equal(calls.some((c) => c.endpoint === 'cgi_new_handbox' && c.params.act === 'pai_open'), true);
  assert.equal(calls.some((c) => c.endpoint === 'cgi_new_handbox' && c.params.act === 'exchange' && c.params.type === 1), true);

  // 4. gold_card_mature 缺少 confirmed: true 拒绝；带 confirmed: true 激活 249 并贪心喂 2 瓶 1h 有机罐头(tId=30)
  calls.length = 0;
  const rejectedMat = await actRanchNative(ctx, 'ranch_ext', 'gold_card_mature', { all: true });
  assert.equal(rejectedMat.ok, false);
  assert.equal(calls.length, 0);

  const okMat = await actRanchNative(ctx, 'ranch_ext', 'gold_card_mature', { all: true, confirmed: true });
  assert.equal(okMat.ok, true);
  assert.equal(calls.some((c) => c.endpoint === 'cgi_farm_virtualtool_exchange' && c.params.id === 249), true);
  const feedCall = calls.find((c) => c.endpoint === 'cgi_feedcan');
  assert.ok(feedCall);
  assert.equal(feedCall.params.tid, 30);
  assert.equal(feedCall.params.serial, 7);
  assert.equal(feedCall.params.num, 2);
});

test('ranch_ext: 三个好友快筛/定向动作（大厅抚摸、飞鸟求助、产物偷取与帮抓）与非活跃账号零请求', async () => {
  const { ctx, calls } = createWorkContext((_ch, ep) => {
    if (ep === 'cgi_pasture_high_animal_index') return makeReply({ ecode: 0, animal: [{ aid: 5 }] });
    return makeReply({ ecode: 0 });
  });

  const h = await actRanchNative(ctx, 'ranch_ext', 'hall_friend_help', { friendUid: '9001' });
  assert.equal(h.ok, true);
  assert.equal(calls.some((c) => c.endpoint === 'cgi_pasture_high_animal_help' && c.params.uId === '9001'), true);

  const b = await actRanchNative(ctx, 'ranch_ext', 'bird_friend_help', { friendUid: '9002' });
  assert.equal(b.ok, true);
  assert.equal(calls.some((c) => c.endpoint === 'cgi_bird_index' && c.params.act === 'fput' && c.params.fuin === '9002'), true);

  const p = await actRanchNative(ctx, 'ranch_ext', 'friend_produce', { friendUid: '9003' });
  assert.equal(p.ok, true);
  assert.equal(calls.some((c) => c.endpoint === 'cgi_steal_product' && c.params.uId === '9003'), true);
  assert.equal(calls.some((c) => c.endpoint === 'cgi_post_product' && c.params.uId === '9003'), true);

  const inactive = createWorkContext(() => makeReply({ ecode: 0 }), {}, { active: false });
  const rInactive = await actRanchNative(inactive.ctx, 'ranch_ext', 'friends', {});
  assert.equal(rInactive.ok, false);
  assert.equal(inactive.calls.length, 0);
});

test('ranch_family + INV-1: 福袋350~353、赞助箱、共享活动防重账本与零手农周礼包派发', async () => {
  const claims = createClaims();
  // 模拟活动中心已先领取收获时光，牧场家族不得重复提交 a16task/a16buy
  claims.claimedKeys.add('pasture:shiguang');

  const { ctx, calls } = createWorkContext((_ch, ep, params) => {
    if (ep === 'cgi_farm_get_virtualtools') {
      return makeReply({ ecode: 0, virtualtool: [{ id: 351, name: '一般福袋', num: 3 }] });
    }
    if (ep === 'cgi_pasture_performe' && params.act === 'queryWarehouse') {
      return makeReply({ ecode: 0, list: [{ tooId: 601, num: 9 }] });
    }
    if (ep === 'cgi_pasture_sprite_garden' && params.opt === 1) {
      return makeReply({ ecode: 0, daily_gift: 0 });
    }
    return makeReply({ ecode: 0, list: [] });
  }, {
    mcFamilyEnable: true,
    mcFamilySignMode: 'ticket',
    mcFamilySponsorBox: true,
    mcFamilyDailyMission: true,
    mcFamilyShiguangEnable: true,
    mcFamilyShiguangExcIds: '4,5',
    spriteAutoSellWarehouse: true,
    ranchEnhancements: { warehouseSellKeep: 4 },
    ranchFamilyRules: {
      hours: [14],
      openLuckyBagIds: [351],
      actions: { lordGift: true },
    },
  }, { claims });

  // open_fudai 原生动作
  const fd = await actRanchNative(ctx, 'ranch_family', 'open_fudai', {});
  assert.equal(fd.ok, true);
  assert.equal(calls.some((c) => c.endpoint === 'cgi_pasture_altas_fudai' && c.params.type === 1 && c.params.num === 3), true);

  // runRanchNativeRound: 北京时间 14 点命中 hours=[14]
  calls.length = 0;
  const round = await runRanchNativeRound(ctx, 'scheduled');
  assert.equal(round.ok, true);
  // 粮票签到 id=2
  assert.equal(calls.some((c) => c.endpoint === 'cgi_pasture_family' && c.params.act === 'sign' && c.params.id === 2), true);
  // INV-1: 收获时光已被活动中心领取 -> 零 a16task/a16buy；领主日礼首次领取 1 次后记账
  assert.equal(calls.some((c) => c.params.act === 'a16task' || c.params.act === 'a16buy'), false);
  assert.equal(calls.filter((c) => c.endpoint === 'cgi_pasture_sprite_garden' && c.params.opt === 3).length, 1);
  // INV-6: 表演场仓库 9 件，保留 4 件 -> 仅卖 5 件
  const sellCall = calls.find((c) => c.endpoint === 'cgi_pasture_performe' && c.params.act === 'wareHouse' && c.params.Id === 3);
  assert.ok(sellCall);
  assert.equal(sellCall.params.num, 5);

  // 同日再次调度：领主日礼已入共享账本，不再重复发 opt=3；家族签到当日已完成，不再重复发 act=sign
  calls.length = 0;
  await actRanchNative(ctx, 'ranch_family', 'run', {});
  assert.equal(calls.filter((c) => c.endpoint === 'cgi_pasture_sprite_garden' && c.params.opt === 3).length, 0);
  assert.equal(calls.filter((c) => c.endpoint === 'cgi_pasture_family' && c.params.act === 'sign').length, 0);

  // 手动点击立即签到仍可强制发送
  calls.length = 0;
  await actRanchNative(ctx, 'ranch_family', 'sign', {});
  assert.equal(calls.filter((c) => c.endpoint === 'cgi_pasture_family' && c.params.act === 'sign').length, 1);
});

test('ranch_family: 未加入家族账号进入 6 小时冷却，不再刷 sign/task 请求，但联动日常正常执行', async () => {
  resetRanchFamilyRuntimeState(77);
  let nowSec = Date.UTC(2031, 0, 1, 6, 0, 0) / 1000;
  const { ctx, calls } = createWorkContext((_ch, ep, params) => {
    if (ep === 'cgi_pasture_family' && params.act === 'sign') {
      return makeReply({ ecode: -1, direction: '你还没有加入家族哦~' });
    }
    return makeReply({ ecode: 0, list: [] });
  }, {
    mcFamilyEnable: true,
    mcFamilyAutoTask: true,
    mcFamilySponsorBox: true,
  }, { accountId: 77, nowSec });
  ctx.nowSeconds = () => nowSec;

  // 首轮检测到未加入家族 -> 跳过紧随其后的 task 查询，但赞助箱仍执行
  await actRanchNative(ctx, 'ranch_family', 'run', {});
  assert.equal(calls.filter((c) => c.endpoint === 'cgi_pasture_family' && c.params.act === 'sign').length, 1);
  assert.equal(calls.filter((c) => c.endpoint === 'cgi_pasture_family' && c.params.act === 'task').length, 0);
  assert.equal(calls.some((c) => c.endpoint === 'cgi_pasture_multiperforme' && c.params.act === 'sponorShip'), true);

  // 10 分钟后再次轮询 -> sign 和 task 均为 0 请求
  calls.length = 0;
  nowSec += 600;
  await actRanchNative(ctx, 'ranch_family', 'run', {});
  assert.equal(calls.filter((c) => c.endpoint === 'cgi_pasture_family').length, 0);

  // 6 小时冷却过后重新探测一次
  calls.length = 0;
  nowSec += 6 * 3600;
  await actRanchNative(ctx, 'ranch_family', 'run', {});
  assert.equal(calls.filter((c) => c.endpoint === 'cgi_pasture_family' && c.params.act === 'sign').length, 1);
});

test('普通窝棚超容 Web 安全策略：触发重读但可补空位归零，绝不透传原版 2147483647 购买数量', async () => {
  const gamedata = makeGamedata();
  // 1 级棚容量为 3（Math.min(8, 1) + 2 = 3），当前放入 4 只普通棚动物形成超容
  const pasture = { items: { '2': { lv: 1 }, '3': { lv: 1 } } };
  const animals = Array.from({ length: 4 }, (_, i) => ({ serial: i + 1, cId: 201 }));

  assert.equal(ranchStockCheckDue({ woAutoStock: false, peAutoStock: true }, pasture, animals, gamedata.animal), true);
  const vacancies = ranchOrdinaryVacancies(pasture, animals, gamedata.animal);
  assert.equal(vacancies.pe, 0);
  assert.notEqual(vacancies.pe, 2147483647);

  let buyCalled = 0;
  let raiseCalled = 0;
  await stockRanchHouse({
    house: 'pe',
    free: vacancies.pe,
    mode: 'bag',
    selectedId: 201,
    cubs: [],
    loadCatalog: async () => [{ id: 201, name: '绵羊', house: 'pe', goldDiamond: false, couponPrice: 0, goldPrice: 0, level: 1, price: 100 }],
    loadOffers: async () => [{ id: 201, name: '绵羊', house: 'pe', goldDiamond: false, couponPrice: 0, goldPrice: 0, level: 1, price: 100 }],
    raise: async () => { raiseCalled++; return true; },
    buy: async () => { buyCalled++; },
  });
  assert.equal(buyCalled, 0);
  assert.equal(raiseCalled, 0);
});
