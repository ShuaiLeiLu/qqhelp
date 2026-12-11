import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS } from '../src/config.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { buyDesktopFarmToolPacks, runFarmOverflowRewards, runFarmDailyForge, claimFarmBookSeriesRewards, claimDesktopFarmTributeCoins,
  farmFertilizerPrivilege, fillFarmMemberFertilizer } from '../src/workers/modules/desktopFarmDailyRewards.ts';

function fixture(reply) {
  const calls = [];
  const notes = [];
  const form = { uIdx: '80000000000000009', uinY: '910009' };
  const cgi = new CgiClient({
    qq: form.uinY, uId: form.uIdx, gtk: () => '711', now: () => 1796610000000,
    fetch: async (url, init) => {
      const parsed = new URL(url);
      const path = parsed.pathname.split('/').at(-1);
      const act = parsed.searchParams.get('act');
      const fields = Object.fromEntries(new URLSearchParams(init.body));
      calls.push({ host: parsed.hostname, path, act, fields, gtk: parsed.searchParams.get('g_tk') });
      return Response.json(reply(path, act, fields));
    },
  });
  cgi.setPacing(false);
  return { calls, notes, context: { cgi, form,
    check: (response) => !response.authExpired && !response.banUntil && !response.freqCooldownUntil,
    note: (...args) => notes.push(args),
  } };
}

test('溢出领取用动态键和一基槽，贝壳按有机肥物品码、预算和限购兑换', async () => {
  const { calls, notes, context } = fixture((_path, act, fields) => {
    if (act === 'index') return { ecode: '0', gift: [{ 2: [{}] }, { 2: [{}] }, { 3: [] }, {}, {}, { 6: [{}] }] };
    if (act === 'get') return { ecode: 0, pkg: fields.id === '6' ? [] : [
      { name: '贝壳', num: '03' }, { name: '种子' }, { num: 0 },
    ] };
    if (act === 'shopIndex') return { ecode: 0, beike: 19, list: [
      { itemtype: 3, itemid: 33, buylimit: 0, exnum: 2 }, { itemtype: 3, itemid: 30, buylimit: 0, exnum: 15 },
      { itemtype: 3, itemid: 31, buylimit: 1, exnum: 5 }, { itemtype: 3, itemid: 32, buylimit: 0, exnum: 20 },
      { itemtype: 4, itemid: 32, buylimit: 0, exnum: 15 }, { itemtype: 3, itemid: 32, buylimit: 0, exnum: 19 },
    ] };
    if (act === 'shopEx' && fields.id === '2') return { ecode: -1 };
    return { ecode: 0, beike: '02', pkg: [{ id: 32, name: '其他名字', num: '01' }, { id: 33, num: 2 }] };
  });
  assert.equal(await runFarmOverflowRewards({ ...context, exchangeEnabled: () => true }), true);
  assert.deepEqual(calls.map(({ act, fields }) => [act, fields.id]), [
    ['index', '0'], ['get', '2'], ['get', '6'], ['shopIndex', undefined], ['shopEx', '2'], ['shopEx', '6'],
  ]);
  assert.ok(calls.every(({ fields }) => fields.uIdx === context.form.uIdx && fields.uinY === context.form.uinY));
  assert.deepEqual(notes, [['补领体力溢出奖励成功：贝壳×03 种子× ×0 '], ['补领体力溢出奖励成功：'],
    ['使用贝壳兑换[极速有机肥]×01 剩余贝壳：02'], ['使用贝壳兑换[飞速有机肥]×2 剩余贝壳：02']]);
});

test('补领与兑换逐槽判断文本零，缺成功码继续下一槽，兑换按首页余额低位比较', async () => {
  const { context, calls, notes } = fixture((_path, act, fields) => {
    if (act === 'index') return { ecode: 0, gift: [{ 1: [{}] }, { 2: [{}] }] };
    if (act === 'shopIndex') return { ecode: '0', beike: '4294967301', list: [
      { itemtype: 3, itemid: 30, exnum: 6 }, { itemtype: 3, itemid: 31, exnum: 5 },
      { itemtype: 3, itemid: '$20', exnum: 1 }, { itemtype: 3, itemid: 4294967326, exnum: 1 },
    ] };
    if (act === 'get' && fields.id === '1' || act === 'shopEx' && fields.id === '2') return {};
    return { ecode: fields.id === '4' ? '00' : '0', pkg: [{ name: '奖励', num: 1 }] };
  });
  await runFarmOverflowRewards({ ...context, exchangeEnabled: () => true });
  assert.deepEqual(calls.map(({ act, fields }) => [act, fields.id]), [
    ['index', '0'], ['get', '1'], ['get', '2'], ['shopIndex', undefined], ['shopEx', '2'], ['shopEx', '3'], ['shopEx', '4'],
  ]);
  assert.deepEqual(notes.map(([name]) => name), ['补领体力溢出奖励成功：奖励×1 ', '使用贝壳兑换[未知有机肥]×1 剩余贝壳：']);
});

test('神铸免费领取独立于自动开关，按每次返回的正余额继续', async () => {
  const remaining = [2, 1, 1, 0];
  const { calls, notes, context } = fixture((_path, act) => {
    if (act === '2291001') return { ecode: 0, dailyTool: 0, vt2991: 12 };
    if (act === '2291002') return { ecode: 0 };
    return { ecode: 0, vt2991: remaining.shift() };
  });
  assert.equal(await runFarmDailyForge({ ...context, autoForge: () => false }), true);
  assert.deepEqual(calls.splice(0).map(({ act, fields }) => [act, fields.num]), [['2291001', undefined], ['2291002', undefined]]);
  assert.equal(await runFarmDailyForge({ ...context, autoForge: () => true }), true);
  assert.deepEqual(calls.map(({ act, fields }) => [act, fields.num]), [
    ['2291001', undefined], ['2291002', undefined], ['2291003', '10'], ['2291003', '1'], ['2291003', '1'], ['2291003', '1'],
  ]);
  assert.deepEqual(notes.map(([name]) => name), ['神铸灵宝免费铸造一次', '神铸灵宝免费铸造一次', '神铸灵宝铸造[10]次',
    '神铸灵宝铸造[1]次', '神铸灵宝铸造[1]次', '神铸灵宝铸造[1]次']);
});

test('神铸按文本零判断回包，免费拒绝后仍按首页灵粹低位数量铸造', async () => {
  for (const code of ['00', '0']) {
    const { context, calls, notes } = fixture((_path, act) => {
      if (act === '2291001') return { ecode: code, vt2991: '4294967306' };
      if (act === '2291002') return {};
      return { ecode: '-0', vt2991: 9 };
    });
    await runFarmDailyForge({ ...context, autoForge: () => true });
    assert.deepEqual(calls.map(({ act, fields }) => [act, fields.num]), code === '00'
      ? [['2291001', undefined]] : [['2291001', undefined], ['2291002', undefined], ['2291003', '10']]);
    assert.deepEqual(notes, []);
  }
});

test('图鉴只提交已全部点亮且未领的系列，并从确认数量更新金币', async () => {
  const { calls, notes, context } = fixture((path) => {
    if (path === 'cgi_farm_getallinfo') return { repertory: [
      { cId: 40, harvestNumber: 1 }, { cId: 41, harvestNumber: 7 }, { cId: 42, harvestNumber: 1 },
      { cId: 43, harvestNumber: 1 }, { cId: 44, harvestNumber: 0 }, { cId: 45, harvestNumber: 2 },
    ] };
    if (path === 'cgi_farm_bookgift_list') return { list: [21] };
    return { num: 200 };
  });
  const series = new Map([[21, '已领'], [22, '已点亮'], [23, '缺作物'], [24, '无成员']]);
  const crops = [[40, 21], [41, 21], [42, 22], [43, 22], [44, 23], [45, 23]].map(([id, seriesId]) => ({ id, seriesId }));
  let balance = 800n;
  assert.equal(await claimFarmBookSeriesRewards({ ...context, series, crops, onCoins: (coins) => balance += coins }), true);
  assert.deepEqual(calls.map(({ path }) => path), ['cgi_farm_getallinfo', 'cgi_farm_bookgift_list', 'cgi_farm_bookgift_accept']);
  assert.equal(calls[0].fields.uId, context.form.uIdx);
  assert.equal(calls[0].fields.flag, '8');
  assert.equal(calls[2].fields.id, '22');
  assert.equal(calls[2].fields.platform, '1');
  assert.ok(calls.every(({ gtk }) => gtk === '711'));
  assert.equal(calls[0].fields.g_tk, '711');
  assert.equal(calls[2].fields.g_tk, '711');
  assert.equal(balance, 1000n);
  assert.deepEqual(notes, [['领取图鉴 [已点亮] 奖励 金币+200']]);
});

test('图鉴用作物编号低 32 位查目录，正收获点亮后同包零值不撤销', async () => {
  const { calls, context } = fixture((path) => {
    if (path === 'cgi_farm_getallinfo') return { repertory: [
      { cId: '4294967337', harvestNumber: '9007199254740993' },
      { cId: 41, harvestNumber: 0 },
      { cId: '$2a', harvestNumber: 1.5 },
      { cId: 43, harvestNumber: 0.5 },
      { cId: 44, harvestNumber: '-$10' },
    ] };
    if (path === 'cgi_farm_bookgift_list') return { list: [] };
    return { num: 10 };
  });
  const crops = [41, 42, 43, 44].map(id => ({ id, seriesId: id <= 42 ? 1 : id }));
  const series = new Map([[1, '齐全'], [43, '零收获'], [44, '负收获']]);
  const coins = [];
  await claimFarmBookSeriesRewards({ ...context, series, crops, onCoins: value => coins.push(value) });
  assert.deepEqual(calls.slice(2).map(call => call.fields.id), ['1']);
  assert.deepEqual(coins, [10n]);
});

test('图鉴已领编号按原版低位整数匹配，仅提交剩下的系列', async () => {
  const crops = [1, 21, 22, 23].map(id => ({ id, seriesId: id }));
  const { calls, context } = fixture(path => {
    if (path === 'cgi_farm_getallinfo') return { repertory: crops.map(({ id }) => ({ cId: id, harvestNumber: 1 })) };
    if (path === 'cgi_farm_bookgift_list') return { list: ['$15', 4294967318, 22.5, true] };
    return { num: 8 };
  });
  const series = new Map(crops.map(({ id }) => [id, String(id)]));
  const coins = [];
  await claimFarmBookSeriesRewards({ ...context, series, crops, onCoins: value => coins.push(value) });
  assert.deepEqual(calls.slice(2).map(call => call.fields.id), ['23']);
  assert.deepEqual(coins, [8n]);
});

test('图鉴领奖回包缺 num 时继续下一系列，按原版整数读取金币', async () => {
  const series = new Map([[1, '春'], [2, '夏'], [3, '秋'], [4, '冬']]);
  const crops = [...series.keys()].map(id => ({ id, seriesId: id }));
  const { calls, notes, context } = fixture((path, _act, fields) => {
    if (path === 'cgi_farm_getallinfo') return { repertory: crops.map(({ id }) => ({ cId: id, harvestNumber: 1 })) };
    if (path === 'cgi_farm_bookgift_list') return { list: [] };
    if (fields.id === '1') return {};
    if (fields.id === '4') return { num: JSON.rawJSON('9007199254740999') };
    return { num: fields.id === '2' ? '$10' : 2.5 };
  });
  const coins = [];
  assert.equal(await claimFarmBookSeriesRewards({ ...context, series, crops, onCoins: value => coins.push(value) }), true);
  assert.deepEqual(calls.slice(2).map(call => call.fields.id), ['1', '2', '3', '4']);
  assert.deepEqual(coins, [16n, 2n, 9007199254740999n]);
  assert.deepEqual(notes, [['领取图鉴 [夏] 奖励 金币+$10'], ['领取图鉴 [秋] 奖励 金币+2'],
    ['领取图鉴 [冬] 奖励 金币+9007199254740999']]);
});

test('图鉴调度将连续的大额奖励精确累加到农场钱包并可序列化', async () => {
  const { context } = fixture(path => {
    if (path === 'cgi_farm_getallinfo') return { repertory: [{ cId: 1, harvestNumber: 1 }, { cId: 2, harvestNumber: 1 }] };
    if (path === 'cgi_farm_bookgift_list') return { list: [] };
    return { num: JSON.rawJSON('9007199254740999') };
  });
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    cgi: context.cgi, session: { uId: context.form.uIdx, qq: context.form.uinY },
    desktopDailyContext: () => context, status: { farm: { wallet: { money: 1 } } },
    gamedata: { crops: [1, 2].map(id => ({ id, seriesId: id })), cropBookSeries: () => new Map([[1, '春'], [2, '夏']]) },
  });
  assert.equal(await worker.refreshFarmBookSeries(() => true), true);
  assert.equal(JSON.parse(JSON.stringify(worker.status)).farm.wallet.moneyExact, '18014398509481999');
});

test('点券礼包共用自家背包，按原版顺序各提交一份并记录剩余点券', async () => {
  const { calls, notes, context } = fixture((path, _act, fields) => path === 'cgi_farm_getuserseed' ? [
    { type: 3, tId: 60, tName: '高速肥', amount: 80 },
    { type: '3', tId: '2', amount: '3' },
    { type: 3, tId: 2, amount: 50 },
    { type: 24, tId: 2, amount: 50 },
    { type: 24, fId: 2, amount: 7 },
  ] : { code: '1', coupon: fields.tId === '9107' ? 66 : 55 });
  const options = { ...FARM_DEFAULTS, autoBuy25Tool: true, autoBuy25ToolLow: 4, autoBuy25FishTool: true, autoBuy25FishToolLow: 8 };
  assert.equal(await buyDesktopFarmToolPacks({ ...context, options: () => options, onInsufficient: assert.fail }), true);
  assert.deepEqual(calls.map(({ path, fields }) => [path, fields.type, fields.tId, fields.number]), [
    ['cgi_farm_getuserseed', undefined, undefined, undefined],
    ['cgi_farm_buy_tools', '3', '9107', '1'],
    ['cgi_farm_buy_tools', '24', '9201', '1'],
  ]);
  assert.ok(calls.every(({ fields, gtk }) => fields.uIdx === context.form.uIdx && fields.uinY === context.form.uinY && gtk === '711'));
  assert.ok(calls.slice(1).every(({ host }) => host === 'farm.qzone.qq.com'));
  assert.deepEqual(notes, [['购买高速化肥礼包', '剩余点券 66'], ['购买高级鱼食礼包', '剩余点券 55']]);
});

test('礼包门槛不含等值，缺项视为零，未知背包和无效库存不触发扣券', async () => {
  const options = { ...FARM_DEFAULTS, autoBuy25Tool: true, autoBuy25ToolLow: 3, autoBuy25FishTool: true, autoBuy25FishToolLow: 3 };
  for (const [bag, wanted] of [
    [[{ type: 3, tId: 2, amount: 3 }, { type: 24, fId: 2, amount: '3' }], []],
    [[{ type: 3, tId: 2 }, { type: 24, fId: 2, amount: -1 }], []],
    [{ ecode: -1 }, []],
    [[], ['9107', '9201']],
  ]) {
    const { calls, context } = fixture((path) => path === 'cgi_farm_getuserseed' ? bag : { code: 1 });
    await buyDesktopFarmToolPacks({ ...context, options: () => options, onInsufficient: assert.fail });
    assert.deepEqual(calls.slice(1).map(({ fields }) => fields.tId), wanted);
  }
  const { calls, context } = fixture(assert.fail);
  assert.equal(await buyDesktopFarmToolPacks({ ...context, options: () => FARM_DEFAULTS, onInsufficient: assert.fail }), true);
  assert.deepEqual(calls, []);
});

test('一份点券不足仍核对另一份，授权或限频中止时停止购买', async () => {
  const options = { ...FARM_DEFAULTS, autoBuy25Tool: true, autoBuy25ToolLow: 1, autoBuy25FishTool: true, autoBuy25FishToolLow: 1 };
  const { calls, context, notes } = fixture((path, _act, fields) => path === 'cgi_farm_getuserseed' ? []
    : fields.tId === '9107' ? { code: 0, direction: '没有足够的点券' } : { code: 1, coupon: 0 });
  const insufficient = [];
  assert.equal(await buyDesktopFarmToolPacks({ ...context, options: () => options, onInsufficient: (name) => insufficient.push(name) }), true);
  assert.deepEqual(insufficient, ['高速化肥礼包']);
  assert.deepEqual(notes, [['购买高级鱼食礼包', '剩余点券 0']]);
  calls.length = 0;
  let checked = 0;
  assert.equal(await buyDesktopFarmToolPacks({ ...context, options: () => options, onInsufficient: assert.fail,
    check: () => ++checked === 1,
  }), false);
  assert.deepEqual(calls.slice(1).map(({ fields }) => fields.tId), ['9107']);
});

test('年费黄钻和 VIP 普通肥按背包库存补至 99999，VIP 优先且保留原版零尾数', async () => {
  const now = 1796610000;
  assert.equal(farmFertilizerPrivilege({ user: { yellowstatus: 1 } }, now), undefined);
  assert.equal(farmFertilizerPrivilege({ user: { yellowstatus: '2', last_t: now } }, now), 0);
  assert.equal(farmFertilizerPrivilege({ user: { yellowstatus: '2', last_t: now + 1 } }, now), 1);
  const { calls, context } = fixture((path) => path === 'cgi_farm_getuserseed' ? [
    { type: 3, tId: 1, amount: 97000 }, { type: '3', tId: '1', amount: '999' },
    { type: 1, tId: 1, amount: 600 }, { type: 3, tId: 2, amount: 9000 },
  ] : { code: 1 });
  const result = await fillFarmMemberFertilizer({ ...context, buyType: 1, active: () => true });
  assert.equal(result.ok, true);
  assert.match(result.message, /2000 份/);
  assert.deepEqual(calls.map(({ path, fields }) => [path, fields.itemNum]), [
    ['cgi_farm_getuserseed', undefined], ['cgi_farm_tool_vip', '1000'], ['cgi_farm_tool_vip', '1000'], ['cgi_farm_tool_vip', '0'],
  ]);
  assert.ok(calls.every(({ fields, gtk }) => fields.uIdx === context.form.uIdx && fields.uinY === context.form.uinY && gtk === '711'));
  for (const { fields } of calls.slice(1)) {
    assert.equal(fields.itemId, '1');
    assert.equal(fields.buytype, '1');
    assert.equal(fields.pays, '3');
  }
});

test('会员肥遇明确拒绝继续原批次，未确认结果中止后续提交', async () => {
  const replies = [{ code: 0 }, { code: 1 }, {}, { code: 1 }];
  const { calls, context } = fixture((path) => path === 'cgi_farm_getuserseed'
    ? [{ type: 3, tId: 1, amount: 96499 }] : replies.shift());
  const result = await fillFarmMemberFertilizer({ ...context, buyType: 0, active: () => true });
  assert.equal(result.ok, false);
  assert.match(result.message, /1\/4 笔/);
  assert.deepEqual(calls.slice(1).map(({ fields }) => [fields.itemNum, fields.buytype]), [
    ['1000', '0'], ['1000', '0'], ['1000', '0'],
  ]);
});

test('供奉金币只对自家已识别的神像领取，实际金额从回包记录', async () => {
  const amounts = ['0030', -1, JSON.rawJSON('9007199254740999'), '$f'];
  const { calls, context, notes } = fixture(() => ({ money: amounts.shift() }));
  for (const itemId of [undefined, 92005, 92001, 92002, 92003, '92004']) {
    const home = { items: { 31: { itemId }, 30: { itemId: 92004 } } };
    assert.equal(await claimDesktopFarmTributeCoins({ ...context, home }), true);
  }
  assert.equal(calls.length, 4);
  assert.ok(calls.every(({ path, fields }) => path === 'cgi_farm_sx_get_money'
    && fields.uIdx === context.form.uIdx && fields.uinY === context.form.uinY));
  assert.deepEqual(notes, [['收取 [小仙女] 俸禄：0030'], ['收取 [财神爷] 俸禄：9007199254740999'], ['收取 [仙皇] 俸禄：$f']]);
});

test('供奉按第 31 槽识别数组与对象，用道具编号低位匹配神像', async () => {
  const { calls, context, notes } = fixture(() => ({ money: 1 }));
  const items = Array(32).fill(null);
  items[30] = { itemId: 92001 };
  for (const home of [{ items }, { items: { 31: { itemId: '$16764' } } },
    { items: [...items.slice(0, 31), { itemId: '4295059300' }] }]) {
    await claimDesktopFarmTributeCoins({ ...context, home });
  }
  assert.equal(calls.length, 2);
  assert.deepEqual(notes, [['收取 [仙皇] 俸禄：1'], ['收取 [仙皇] 俸禄：1']]);
});

test('两小时边界检查溢出奖励，与在途日常检查共用一次首页和领奖', async t => {
  let now = 1_000_000;
  let tick;
  t.mock.method(Date, 'now', () => now);
  t.mock.method(globalThis, 'setInterval', callback => {
    tick = callback;
    return { unref() {} };
  });
  let resolveHome;
  let reads = 0;
  const writes = [];
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { loggedIn: true, uId: '9001', qq: '9002' },
    global: { loginFarm: true }, farm: { beikeExchangeYouji: false }, ranchAuthRevision: 1,
    farmNowSec: () => 1700000000, checkDesktopWarehouseAutoSaleClock() {}, checkDesktopFarmEarlyReset() {},
    cgi: {
      farmBuLingIndex() { reads++; return new Promise(resolve => { resolveHome = resolve; }); },
      async callNCOnce(action, form) { writes.push([action, form]); return { ok: true, data: { ecode: 0 } }; },
    },
  });
  worker.startDesktopFarmCalendar();
  now += 7_199_999;
  tick();
  assert.equal(reads, 0);
  now++;
  tick();
  assert.equal(reads, 1);
  const daily = worker.checkDesktopFarmOverflow();
  assert.equal(reads, 1);
  resolveHome({ ok: true, data: { ecode: 0, gift: [{ 1: [{}] }] } });
  assert.equal(await daily, true);
  tick();
  assert.equal(reads, 1);
  assert.deepEqual(writes, [['NCBuLing', { uIdx: '9001', uinY: '9002', id: 1 }]]);
});
