import assert from 'node:assert/strict';
import { test } from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { DesktopFishFeeding } from '../src/workers/modules/fishFood.ts';
import { desktopFishStockChoices, runDesktopFishStock } from '../src/workers/modules/fishStock.ts';
import { desktopFishRows } from '../src/workers/modules/fishHarvest.ts';
import { parseOtherXml } from '../src/qq/gamedata.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const now = 1_800_000_000;
const uid = '1314159265358979';
const qq = '910008';
const actor = { uIdx: uid, uinY: qq };
const feedWrite = (tid, index) => ['UseFishTool', { ...actor, tid, index }];
const success = (values = {}) => {
  const data = { code: 1, ...values };
  return { ok: true, data, raw: JSON.stringify(data), message: 'ok' };
};
const array = (data) => ({ ...success(), data });
const unknown = { ok: false, data: null, raw: '', message: 'no reply' };
const fry = (fId, amount) => ({ type: 23, fId, amount });
const food = (fId, amount) => ({ type: 24, fId, amount });
const definition = (tId, tName, effect) => ({ type: 24, tId, tName, effect });

const ordinary = { id: 4, name: '蝶鱼', capacity: 2, buyPrice: 40, couponPrice: 0, stockVisible: true,
  moneyPerHour: 8, grossPerHour: 20, level: 0, poolLevel: 1, growthSeconds: [40, 80, 120] };
const cheap = { ...ordinary, id: 2, name: '金鱼', capacity: 1, buyPrice: 10, moneyPerHour: 5, grossPerHour: 30 };
const coupon = { ...ordinary, id: 51, name: '点券鱼', couponPrice: 30, moneyPerHour: 30, grossPerHour: 50 };
const reserved = { ...coupon, id: 108, name: '稀有鱼', stockVisible: false, capacity: 1 };
const vipFish = { ...coupon, id: 225, name: '星座鱼', moneyPerHour: 50, farmVip: true };
const fishes = [ordinary, cheap, coupon, reserved, vipFish];
const game = { fish: (id) => fishes.find((value) => value.id === id), fishes: () => fishes, fishPoolLevels: () => [
  { level: 11, capacity: 6, requiredFry: [{ id: 108, quantity: 1 }] },
  { level: 12, capacity: 6, requiredFry: [{ id: 108, quantity: 2 }] },
] };

function desktop(responses) {
  const requests = [];
  const actions = [];
  const cgi = {
    async callNCOnce(name, params) {
      requests.push([name, params]);
      return responses[name]?.(params) ?? success();
    },
  };
  return { requests, actions, cgi, onAction: (label) => actions.push(label) };
}

async function stock(responses, options = {}, snapshot = [], user = {}, catalog = game) {
  const run = desktop({ MyFish: () => success({ lv: 11, fish: snapshot }), ...responses });
  const blocks = [];
  const stopped = await runDesktopFishStock({
    ...run, game: catalog, options: { ...FARM_DEFAULTS, ...options }, fish: snapshot, poolLevel: 11, now, uid,
    farm: { user: { level: 10, money: 1000, coupon: 200, ...user } },
    onPurchaseBlocked: (reason, retry) => { blocks.push(reason); return retry?.(); },
  });
  return { ...run, blocks, stopped, writes: run.requests.filter(([name]) => name !== 'MyFish') };
}

test('经验跨过 11 级时，放养列表和后台购苗同步改变资格，背包行仍可查看', async () => {
  const fish = { ...coupon, level: 11 };
  const catalog = { ...game, fishes: () => [fish], fish: id => id === fish.id ? fish : undefined };
  for (const [exp, level, eligible] of [[13199, 11, false], [13200, 10, true]]) {
    const user = { exp, level };
    const choices = desktopFishStockChoices(catalog, [fry(fish.id, 1)], { user }, 11, now);
    assert.deepEqual(choices.map(row => row.source), eligible ? ['bag', 'shop'] : ['bag']);
    const run = await stock({ NCBag: () => array([]) }, {}, [], user, catalog);
    assert.deepEqual(run.writes, eligible
      ? [['NCBag', {}], ['NCBuyDQ', { tId: fish.id, number: 3, type: 23 }]]
      : [['NCBag', {}]]);
  }
});

test('按原版当前池容量购买指定鱼苗，持有的指定鱼苗独立于背包优先开关', async () => {
  const run = await stock({ NCBag: () => array([fry(4, 1), fry(2, 9)]), FishRaise: ({ fid }) => success({ fid }), BuyFish: () => success({ num: 1 }) },
    { fishStockId: 4, fishStockMode: '只下面打钩的鱼苗', fishBagFirst: false }, [{ fid: 51, i: 0 }]);
  assert.deepEqual(run.requests[0], ['MyFish', { ownerId: uid }]);
  assert.deepEqual(run.writes, [['NCBag', {}], ['FishRaise', { fid: 4 }], ['BuyFish', { fid: 4, num: 1 }]]);
  assert.equal(run.actions.length, 2);
});

test('金币和点券收益相等时保留目录首项，收益为零时跳过候选', async () => {
  for (const paid of [false, true]) {
    const options = { fishStockMode: paid ? '放养最赚点券' : '放养最赚金币', fishBagFirst: false };
    for (const value of [1, 0]) {
      const list = [4, 3].map((id) => ({ ...ordinary, id, moneyPerHour: value, couponPrice: paid ? 1 : 0 }));
      const catalog = { ...game, fish: (id) => list.find((row) => row.id === id), fishes: () => list };
      const run = await stock({ NCBag: () => array([]) }, options, [], {}, catalog);
      const purchase = paid ? ['NCBuyDQ', { tId: 4, number: 3, type: 23 }] : ['BuyFish', { fid: 4, num: 3 }];
      assert.deepEqual(run.writes, value ? [['NCBag', {}], purchase] : [['NCBag', {}]]);
    }
  }
});

test('点券排序没有候选时结束放养，即使有可买的金币鱼和可用的背包鱼苗', async () => {
  const list = [ordinary, { ...coupon, moneyPerHour: 0 }];
  const catalog = { ...game, fishes: () => list };
  const bag = { NCBag: () => array([fry(4, 1)]) };
  const run = await stock(bag, { fishStockMode: '放养最赚点券', fishBagFirst: true }, [], {}, catalog);
  assert.deepEqual(run.requests, [['MyFish', { ownerId: uid }], ['NCBag', {}]]);
});

test('放养候选先列有效背包鱼苗，再按农场、鱼池及 VIP 门槛列商店鱼苗', () => {
  const advanced = { ...ordinary, id: 5, level: 11 };
  const largerPool = { ...ordinary, id: 6, poolLevel: 12 };
  const bag = [fry(108, 2), fry(4, 3), fry(4, 1), fry(2, 0), food(51, 1), fry(5, 1), fry(9999, 1)];
  const catalog = [...fishes, advanced, largerPool];
  const source = { fish: (id) => catalog.find((fish) => fish.id === id), fishes: () => catalog };
  const rows = desktopFishStockChoices(source, bag, { user: { level: 10, vip: 2, last_t: now } }, 11, now);
  assert.deepEqual(rows.map(({ id, source, quantity }) => [id, source, quantity]), [
    [5, 'bag', 1], [4, 'bag', 3], [4, 'bag', 1], [108, 'bag', 2], [2, 'shop', null], [51, 'shop', null], [4, 'shop', null],
  ]);
  assert.equal(rows[1].moneyPerHour, ordinary.grossPerHour);
  assert.equal(rows.at(-1).moneyPerHour, ordinary.moneyPerHour);
  assert.equal(rows.find(({ id }) => id === 51).currency, 'coupons');
  assert.deepEqual(desktopFishStockChoices(source, undefined, { user: { level: 11, vip: 2, last_t: now + 1 } }, 12, now)
    .map(({ id }) => id), [5, 2, 51, 225, 4, 6]);
  assert.deepEqual(desktopFishStockChoices(source, bag, null, undefined, now).map(({ id }) => id), [5, 4, 4, 108]);
  const reordered = desktopFishStockChoices(source, [fry(108, 2), fry(4, 3), fry(5, 0)], null, undefined, now);
  assert.deepEqual(reordered.map(({ id }) => id), [4, 108]);
});

test('整池点券成本按低 32 位有符号数与余额比较', async () => {
  const fish = { ...coupon, capacity: 1, couponPrice: 50000 };
  const catalog = { ...game, fishes: () => [ordinary, fish],
    fishPoolLevels: () => [{ level: 11, capacity: 50000, requiredFry: [] }] };
  const run = await stock({ NCBag: () => array([]) }, { fishBagFirst: false }, [], { coupon: 0 }, catalog);
  assert.deepEqual(run.writes, [['NCBag', {}], ['NCBuyDQ', { tId: fish.id, number: 50000, type: 23 }]]);
});

test('点券排名用整池成本，币种回退后背包优先保留升级鱼苗', async () => {
  const run = await stock({ NCBag: () => array([fry(108, 10), fry(2, 1)]), BuyFish: () => success({ num: 5 }) },
    {}, [], { coupon: 89 });
  assert.deepEqual(run.writes, [['NCBag', {}], ['FishRaise', { fid: 2 }], ['BuyFish', { fid: 2, num: 5 }]]);

  const nok = await stock({ NCBag: () => array([fry(108, 10), fry(2, 1)]) }, { autoBuyFish: false });
  assert.deepEqual(nok.requests, []);

  const paid = await stock({ NCBag: () => array([fry(108, 10), fry(2, 1)]) }, {}, [], { coupon: 90 });
  assert.deepEqual(paid.writes, [['NCBag', {}], ['FishRaise', { fid: 2 }], ['NCBuyDQ', { tId: 51, number: 2, type: 23 }]]);
});

test('背包优先按排好序的库存逐行消耗，空行参与排序，同号行各自占用容量', async () => {
  const advanced = { ...ordinary, id: 5, level: 11 };
  const catalog = { ...game, fish: id => id === 5 ? advanced : game.fish(id) };
  const run = await stock({ NCBag: () => array([fry(2, 1), fry(51, 1), fry(2, 1), fry(5, 0)]) },
    { fishStockMode: '只下面打钩的鱼苗', fishStockId: 4, fishBagFirst: true }, [], {}, catalog);
  assert.deepEqual(run.writes, [['NCBag', {}], ['FishRaise', { fid: 51 }], ['FishRaise', { fid: 2 }],
    ['FishRaise', { fid: 2 }], ['BuyFish', { fid: 4, num: 1 }]]);
});

test('指定鱼苗只用第一条正库存，再按剩余容量购买', async () => {
  const run = await stock({ NCBag: () => array([fry(4, 0), fry(4, 1), fry(4, 2)]) },
    { fishStockMode: '只下面打钩的鱼苗', fishStockId: 4, fishBagFirst: true });
  assert.deepEqual(run.writes, [['NCBag', {}], ['FishRaise', { fid: 4 }], ['BuyFish', { fid: 4, num: 2 }]]);
});

test('背包补苗保留后续等级所需鱼苗，达到末档才解除保留', async () => {
  const levels = [
    { level: 11, capacity: 2, requiredFry: [] },
    { level: 12, capacity: 2, requiredFry: [{ id: 108, quantity: 1 }] },
  ];
  const catalog = { ...game, fishPoolLevels: () => levels };
  async function atLevel(lv) {
    return stock({
      MyFish: () => success({ lv, fish: [] }),
      NCBag: () => array([fry(108, 2)]),
      BuyFish: () => success({ num: 1 }),
    }, { fishStockMode: '只下面打钩的鱼苗', fishStockId: 4, fishBagFirst: true }, [], {}, catalog);
  }
  assert.deepEqual((await atLevel(11)).writes, [['NCBag', {}], ['BuyFish', { fid: 4, num: 1 }]]);
  assert.deepEqual((await atLevel(12)).writes, [['NCBag', {}], ['FishRaise', { fid: 108 }], ['FishRaise', { fid: 108 }]]);
});

test('指定鱼苗无法从商店购买时，用替代鱼种的背包再执行一次放养', async () => {
  const run = await stock({ NCBag: () => array([fry(108, 1), fry(51, 1)]) },
    { fishStockMode: '只下面打钩的鱼苗', fishStockId: 108, fishBagFirst: false }, [], { coupon: 60 });
  assert.deepEqual(run.writes, [['NCBag', {}], ['FishRaise', { fid: 108 }], ['FishRaise', { fid: 51 }],
    ['NCBuyDQ', { tId: 51, number: 1, type: 23 }]]);
});

test('指定模式未勾选鱼苗时按放养后的库存重排，变化后先放替代鱼种的库存', async () => {
  const run = await stock({ NCBag: () => array([fry(51, 1), fry(225, 1)]) },
    { fishStockMode: '只下面打钩的鱼苗', fishStockId: 0, fishBagFirst: false }, [], { vip: 2, last_t: now + 3600 });
  assert.deepEqual(run.writes, [['NCBag', {}], ['FishRaise', { fid: 51 }], ['FishRaise', { fid: 225 }],
    ['NCBuyDQ', { tId: 225, number: 1, type: 23 }]]);
});

test('指定鱼苗会员资格不足时直接买替代品，符合资格的指定点券鱼由服务器确认余额', async () => {
  const automatic = await stock({ NCBag: () => array([fry(51, 2)]) },
    { fishStockMode: '只下面打钩的鱼苗', fishStockId: 225, fishBagFirst: false }, [], { vip: 1, last_t: now + 3600 });
  assert.deepEqual(automatic.writes, [['NCBag', {}], ['NCBuyDQ', { tId: 51, number: 3, type: 23 }]]);

  const explicit = await stock({ NCBag: () => array([]), NCBuyDQ: () => unknown },
    { fishStockMode: '只下面打钩的鱼苗', fishStockId: 51 }, [], { coupon: 29 });
  assert.deepEqual(explicit.writes, [['NCBag', {}], ['NCBuyDQ', { tId: 51, number: 3, type: 23 }]]);
  assert.equal(explicit.stopped, unknown);
});

test('金币模式放完高等级背包鱼苗后按原数量购买 2 号鱼苗', async () => {
  const advanced = { ...ordinary, id: 7, level: 30, grossPerHour: 100 };
  const catalog = { ...game, fish: (id) => id === 7 ? advanced : game.fish(id), fishes: () => [...game.fishes(), advanced] };
  const run = await stock({ NCBag: () => array([fry(7, 1)]), BuyFish: () => success({ num: 2 }) },
    { fishStockMode: '放养最赚金币', fishBagFirst: false }, [], {}, catalog);
  assert.deepEqual(run.writes, [['NCBag', {}], ['FishRaise', { fid: 7 }], ['BuyFish', { fid: 2, num: 2 }]]);
});

test('金币鱼苗收到明确锁定回包时先解锁再买，未知写入结果不重试', async () => {
  let attempts = 0;
  const run = await stock({ NCBag: () => array([]), BuyFish: () => ++attempts === 1
    ? { ...success({ code: -1, direction: '购买失败', errorContent: '鱼苗已锁定' }), ok: false } : success({ num: 3 }) },
  { fishStockMode: '放养最赚金币' });
  assert.deepEqual(run.writes, [['NCBag', {}], ['BuyFish', { fid: 4, num: 3 }], ['Unlock', { fid: 4 }], ['BuyFish', { fid: 4, num: 3 }]]);

  const stopped = await stock({ NCBag: () => array([fry(4, 2)]), FishRaise: () => unknown }, { fishStockMode: '放养最赚金币' });
  assert.equal(stopped.stopped, unknown);
  assert.deepEqual(stopped.writes, [['NCBag', {}], ['FishRaise', { fid: 4 }]]);
});

test('指定鱼苗和背包优先均在明确拒绝后继续放养，补购使用本轮尝试后的容量', async () => {
  const rejection = { ...success({ code: -1, direction: '该鱼苗无法放养' }), ok: false };
  const selection = { fishStockMode: '只下面打钩的鱼苗', fishStockId: 4 };
  let attempts = 0;
  const selected = await stock({
    NCBag: () => array([fry(4, 2)]),
    FishRaise: () => ++attempts === 1 ? rejection : success({ fid: 2 }),
    BuyFish: () => success({ num: 1 }),
  }, { ...selection, fishBagFirst: false });
  assert.deepEqual(selected.writes, [
    ['NCBag', {}], ['FishRaise', { fid: 4 }], ['FishRaise', { fid: 4 }], ['BuyFish', { fid: 4, num: 1 }],
  ]);
  assert.deepEqual(selected.actions, ['在渔场放养鱼苗 [金鱼] (优先使用背包)', '购买鱼苗 []×1  金币']);

  const bag = await stock({
    NCBag: () => array([fry(2, 1), fry(108, 1), fry(51, 1)]),
    FishRaise: ({ fid }) => fid === 2 ? rejection : success({ fid: 9999 }),
    BuyFish: () => success({ num: 1 }),
  }, { ...selection, fishBagFirst: true });
  assert.deepEqual(bag.writes, [
    ['NCBag', {}], ['FishRaise', { fid: 2 }], ['FishRaise', { fid: 51 }], ['BuyFish', { fid: 4, num: 1 }],
  ]);
  assert.deepEqual(bag.actions, ['', '购买鱼苗 []×1  金币']);
});

test('放养按排序后选中的背包记录扣减，同号记录和更新后的快照分别处理', async () => {
  const catalog = {
    ...game,
    fish: id => id === 51 ? { ...coupon, level: 12 } : game.fish(id),
    fishPoolLevels: () => [{ level: 11, capacity: 2, requiredFry: [] }],
  };
  for (const { reply, newerBag, expected } of [
    { reply: success({ fid: 4 }), expected: [2, 0, 0] },
    { reply: success({ code: -1 }), expected: [2, 0, 0] },
    { reply: unknown, expected: [2, 1, 0] },
    { reply: success({ fid: 4 }), newerBag: [fry(4, 9), fry(4, 8)], expected: [9, 8] },
  ]) {
    const cache = new DesktopFishFeeding();
    cache.observeBag(array([fry(4, 2), fry(4, 1), fry(51, 0)]));
    const run = desktop({ FishRaise: () => {
      if (newerBag) cache.observeBag(array(newerBag));
      return reply;
    } });
    await runDesktopFishStock({
      ...run, game: catalog, uid, now, fish: [], poolLevel: 11, farm: { user: { level: 10 } },
      options: { ...FARM_DEFAULTS, fishStockMode: '只下面打钩的鱼苗', fishStockId: 4 },
      currentPond: () => ({ lv: 11, fish: [] }), currentBag: () => cache.currentBag,
      consumeFry: (bag, index) => cache.consumeFry(bag, index),
    });
    assert.deepEqual(run.requests, [['FishRaise', { fid: 4 }]]);
    assert.deepEqual(cache.currentBag.map(row => row.amount), expected);
  }
});

test('点券购苗成功按目录鱼名、请求条数和回包点券记录', async () => {
  const run = await stock({ NCBag: () => array([]),
    NCBuyDQ: () => success({ name: '另一名称', num: 42, coupon: '-090', direction: '没有足够的' }),
  }, { fishStockMode: '只下面打钩的鱼苗', fishStockId: 51 });
  assert.deepEqual(run.writes, [['NCBag', {}], ['NCBuyDQ', { tId: 51, number: 3, type: 23 }]]);
  assert.deepEqual(run.actions, ['在【点券商店】购买鱼苗 [点券鱼]×3 点券-090']);
  assert.deepEqual(run.blocks, []);
});

test('自动金币和点券购苗收到超时、冷却或非 200 时不记录成交', async () => {
  for (const [fishStockId, action] of [[4, 'BuyFish'], [51, 'NCBuyDQ']]) {
    for (const reply of [success({ errorType: 'timeOut' }), { ...success(), freqCooldownUntil: now + 30 }, { ...success(), httpStatus: 201 }]) {
      const run = await stock({ NCBag: () => array([]), [action]: () => reply },
        { fishStockMode: '只下面打钩的鱼苗', fishStockId });
      assert.deepEqual(run.writes.map(([name]) => name), ['NCBag', action]);
      assert.deepEqual(run.actions, []);
      assert.equal(run.stopped, reply);
    }
  }
});

test('金币替购的解锁日志取目录名称，成交日志使用最终回包的名称、数量和金币', async () => {
  const special = { ...ordinary, id: 138 };
  const catalog = { ...game, fish: id => id === 138 ? special : game.fish(id) };
  let attempt = 0;
  const run = await stock({
    NCBag: () => array([]),
    BuyFish: () => ++attempt === 1 ? success({ code: -1, direction: '鱼苗锁定' })
      : success({ name: '服务端鱼名', num: '02', money: '-1300' }),
    Unlock: () => success({ money: -10000 }),
  }, { fishStockMode: '只下面打钩的鱼苗', fishStockId: 138 }, [], {}, catalog);
  assert.deepEqual(run.writes, [['NCBag', {}], ['BuyFish', { fid: 2, num: 3 }],
    ['Unlock', { fid: 2 }], ['BuyFish', { fid: 2, num: 3 }]]);
  assert.deepEqual(run.actions, ['解锁鱼苗 [金鱼] 成功  金币-10000', '购买鱼苗 [服务端鱼名]×02  金币-1300']);
});

test('放养的超时、频控、授权失效及无法确认回包结束当前补苗批次', async () => {
  const replies = [
    success({ code: -1, ecode: -10000 }),
    success({ code: 1, errorType: 'timeOut' }),
    { ...success(), freqCooldownUntil: now + 15 },
    { ...success(), authExpired: true },
    { ...success(), data: { direction: '无法确认' } },
  ];
  for (const reply of replies) {
    const run = await stock({
      NCBag: () => array([fry(4, 2)]),
      FishRaise: () => reply,
    }, { fishStockMode: '只下面打钩的鱼苗', fishStockId: 4, fishBagFirst: false });
    assert.equal(run.stopped, reply);
    assert.deepEqual(run.writes, [['NCBag', {}], ['FishRaise', { fid: 4 }]]);
    assert.deepEqual(run.actions, []);
  }
});

test('自动购苗按币种和解锁回包分别发出农场暂停原因', async () => {
  const failed = (direction, extras = {}) => ({ ...success({ code: -1, direction }), ...extras });
  const coins = { fishStockMode: '只下面打钩的鱼苗', fishStockId: 4 };
  const coupons = { ...coins, fishStockId: 51 };
  const bag = { NCBag: () => array([]) };
  const gold = await stock({ ...bag, BuyFish: () => failed('金币不足') }, coins);
  assert.deepEqual(gold.blocks, ['购买鱼苗金币不足']);
  const paid = await stock({ ...bag, NCBuyDQ: () => failed('没有足够的点券') }, coupons);
  assert.deepEqual(paid.blocks, ['购买鱼苗点券不足']);
  const locked = await stock({ ...bag, BuyFish: () => failed('鱼苗锁定'), Unlock: () => failed('无法解锁') }, coins);
  assert.deepEqual(locked.blocks, ['鱼苗解锁失败']);
  assert.deepEqual(locked.writes.map(([action]) => action), ['NCBag', 'BuyFish', 'Unlock', 'BuyFish']);

  const unknownBalance = await stock({ ...bag, BuyFish: () => failed('余额不足') }, coins);
  const cooldown = await stock({ ...bag, BuyFish: () => failed('金币不足', { freqCooldownUntil: now + 30 }) }, coins);
  const expired = await stock({ ...bag, BuyFish: () => failed('金币不足', { authExpired: true }) }, coins);
  assert.deepEqual([...unknownBalance.blocks, ...cooldown.blocks, ...expired.blocks], []);
});

test('解锁明确拒绝仍再买同一鱼种和数量，超时、冷却与授权失效结束批次', async () => {
  const responses = [
    { reply: success({ code: -1, direction: '已由另一端处理' }), retry: true },
    { reply: success({ code: -1, errorType: 'timeout' }), retry: false },
    { reply: { ...success({ code: -1 }), freqCooldownUntil: now + 10 }, retry: false },
    { reply: { ...success({ code: -1 }), authExpired: true }, retry: false },
    { reply: unknown, retry: false },
  ];
  for (const { reply, retry } of responses) {
    let attempts = 0;
    const run = await stock({
      NCBag: () => array([]),
      BuyFish: () => ++attempts === 1 ? success({ code: -1, direction: '鱼苗锁定' }) : success({ num: 3 }),
      Unlock: () => reply,
    }, { fishStockMode: '只下面打钩的鱼苗', fishStockId: 4 });
    assert.deepEqual(run.writes, [['NCBag', {}], ['BuyFish', { fid: 4, num: 3 }], ['Unlock', { fid: 4 }],
      ...(retry ? [['BuyFish', { fid: 4, num: 3 }]] : [])]);
    assert.equal(run.stopped, retry ? undefined : reply);
    assert.equal(run.actions.length, retry ? 1 : 0);
  }
});

test('重新读取鱼塘后以服务器容量判断是否还有空间，禁止对已满鱼塘继续购苗', async () => {
  const run = await stock({ MyFish: () => success({ lv: 11, fish: [{ fid: 4 }, { fid: 4 }, { fid: 4 }] }) });
  assert.deepEqual(run.requests, [['MyFish', { ownerId: uid }]]);
});

test('鱼塘列表由放养时间和生命周期生成成熟倒计时，用可收数量判断业务而非计时', () => {
  assert.deepEqual(desktopFishRows([
    { i: '1', fid: 4, p: now - 30, g: 2, o: 0 },
    { i: 3, fid: 4, p: now - 120, g: 4, o: 10 },
    { fid: 0, g: 0 },
  ], game.fish, now), [
    { slot: 2, fid: 4, name: '蝶鱼', stage: '成长期', ripeIn: 90 },
    { slot: 4, fid: 4, name: '蝶鱼', stage: '可收获', ripeIn: 0 },
    { slot: 3, fid: 0, name: '空位', stage: '空闲', ripeIn: null },
  ]);
});

test('指定放养的库存和商店均显示目录中的点券前缀，金币鱼保留原名', () => {
  const fish_info = [0, 30].map((price, i) => ({ id: i + 1, crop_name: '同名鱼', coupon_price: price, show: 1 }));
  const { fishes } = parseOtherXml('<waterPool><![CDATA[' + JSON.stringify({ fish_info }) + ']]></waterPool>');
  const catalog = { fish: id => fishes.get(id), fishes: () => [...fishes.values()] };
  const choices = desktopFishStockChoices(catalog, [fry(1, 1), fry(2, 1)], { user: { level: 10 } }, 11, now);
  for (const source of ['shop', 'bag']) {
    const names = choices.filter(row => row.source === source).map(row => row.name).sort();
    assert.deepEqual(names, ['(点券)同名鱼', '同名鱼']);
  }
});

test('第一段为零时保留成熟时间的位置，倒计时和每小时收益均使用第三项', () => {
  const fish_info = [{ id: 4, cycle: '0,80,120', output: 1, sale: 10, price: 2 }];
  const { fishes } = parseOtherXml('<waterPool><![CDATA[' + JSON.stringify({ fish_info }) + ']]></waterPool>');
  const fish = fishes.get(4);
  assert.deepEqual(fish.growthSeconds, [0, 80, 120]);
  assert.equal(fish.maturitySeconds, 120);
  assert.equal(fish.moneyPerHour, 240);
  const rows = desktopFishRows([{ i: 0, fid: 4, p: now - 30, g: 2 }], id => fishes.get(id), now);
  assert.equal(rows[0].ripeIn, 90);
});

async function feed(responses, options, fish) {
  const run = desktop({ MyFish: () => success({ lv: 11, fish }), ...responses });
  const stopped = await new DesktopFishFeeding().run({
    ...run, game, options: { ...FARM_DEFAULTS, ...options }, uid, qq, fish, now: () => now, active: () => true, onHome() {},
  });
  return { ...run, stopped };
}

test('收获前喂食按原版最终阶段的工具减时窗口及阶段喂食标志', async () => {
  const run = await feed({
    NCBag: () => array([food(3, 3), food(2, 3)]),
    NCTool: () => array([definition(3, '超级鱼食', 30), definition(2, '高级鱼食', 20)]),
  }, { fishFoodRule: 'beforeHarvest' }, [
    { i: 0, fid: 4, p: now - 110 }, // 剩余 10 秒，包含下边界。
    { i: 1, fid: 4, p: now - 111 },
    { i: 2, fid: 4, p: now - 100 }, // 剩余 20 秒，包含上边界。
    { i: 3, fid: 4, p: now - 99 },
    { i: 4, fid: 4, p: now - 105, f: 3 },
    { i: 5, fid: 4, p: now - 20 },
  ]);
  assert.deepEqual(run.requests.slice(3), [feedWrite(2, 0), feedWrite(2, 2), ['NCBag', actor], ['MyFish', { ownerId: uid }]]);
});

test('每阶段喂食从最短减时开始，耗尽后按背包顺序换取普通鱼食，点券鱼食另选首件', async () => {
  const responses = {
    NCBag: () => array([food(3, 1), food(2, 2), food(1, 1), food(7, 1), food(5, 4)]),
    NCTool: () => array([definition(3, '超级鱼食', 30), definition(2, '高级鱼食', 20), definition(1, '普通鱼食', 10),
      definition(7, '点券鱼食（大）', 30), definition(5, '点券鱼食（小）', 10)]),
  };
  const fish = [{ i: 2, fid: 51, p: now - 20 }, { i: 0, fid: 4, p: now - 20 }, { i: 1, fid: 4, p: now - 60 },
    { i: 3, fid: 4, p: now - 20, f: 1 }, { i: 4, fid: 51, p: now - 60 }];
  const run = await feed(responses, { fishFoodRule: 'everyStage', useDqFish: true }, fish);
  assert.deepEqual(run.requests.slice(3), [
    feedWrite(1, 0), feedWrite(3, 1), ['NCBag', actor], ['MyFish', { ownerId: uid }],
    feedWrite(7, 2), feedWrite(5, 4), ['NCBag', actor], ['MyFish', { ownerId: uid }],
  ]);
  const noCoupon = await feed(responses, { fishFoodRule: 'everyStage', useDqFish: false }, fish);
  assert.equal(noCoupon.actions.length, 2);
});

test('喂食轮次只使用本次背包回读的现存鱼食，礼包开关不触发补货', async () => {
  const lowStock = { autoBuy25FishTool: true, autoBuy25FishToolLow: 3 };
  const run = await feed({ NCBag: () => array([food(2, 2)]), NCTool: () => array([definition(2, '高级鱼食', 20)]) },
    { ...lowStock, fishFoodRule: 'everyStage' }, [{ i: 0, fid: 4, p: now - 20 }]);
  assert.deepEqual(run.requests, [['NCBag', actor], ['NCTool', actor], ['MyFish', { ownerId: uid }],
    feedWrite(2, 0), ['NCBag', actor], ['MyFish', { ownerId: uid }]]);
  const idle = await feed({}, lowStock, []);
  assert.deepEqual(idle.requests, []);
  const unknownBag = await feed({ NCBag: () => unknown }, { ...lowStock, fishFoodRule: 'everyStage' }, [{ i: 0, fid: 4, p: now - 20 }]);
  assert.deepEqual(unknownBag.requests, [['NCBag', actor]]);
});

test('普通肥窗口先用背包选中的减时判断，耗尽后首次以有库存的普通鱼食提交', async () => {
  const run = await feed({
    NCBag: () => array([food(1, 0), food(2, 2)]),
    NCTool: () => array([definition(1, '普通鱼食', 10), definition(2, '高级鱼食', 20)]),
  }, { fishFoodRule: 'beforeHarvest' }, [{ i: 0, fid: 4, p: now - 103 }, { i: 1, fid: 4, p: now - 110 }]);
  assert.deepEqual(run.requests.filter(([action]) => action === 'UseFishTool'), [feedWrite(2, 1)]);
});

test('鱼食明确拒绝后继续下一槽，未知写入结束该批且回读鱼塘和背包', async () => {
  const fish = [{ i: 0, fid: 4, p: now - 20 }, { i: 1, fid: 4, p: now - 30 }];
  const bag = {
    NCBag: () => array([food(2, 2)]), NCTool: () => array([definition(2, '高级鱼食', 20)]),
  };
  const options = { fishFoodRule: 'everyStage' };
  const refused = await feed({ ...bag, UseFishTool: ({ index }) => index === 0 ? success({ code: 0 }) : success() }, options, fish);
  assert.deepEqual(refused.requests.filter(([action]) => action === 'UseFishTool'), [feedWrite(2, 0), feedWrite(2, 1)]);
  assert.equal(refused.actions.length, 1);
  const uncertain = await feed({ ...bag, UseFishTool: () => unknown }, options, fish);
  assert.deepEqual(uncertain.requests.slice(3), [feedWrite(2, 0), ['NCBag', actor], ['MyFish', { ownerId: uid }]]);
  assert.deepEqual(uncertain.actions, []);
});

test('独立鱼塘时钟在减时窗口开启时喂鱼，回读同一阶段不会重复，停止时不写入', async () => {
  let seconds = now;
  const fish = [{ i: 0, fid: 4, p: now - 99 }];
  const run = desktop({
    MyFish: () => success({ lv: 11, open: 1, reg: 1, fish }),
    NCBag: () => array([food(2, 3)]), NCTool: () => array([definition(2, '高级鱼食', 20)]),
  });
  const worker = new AccountWorker(1, {
    uId: uid, qq, loggedIn: true, authMode: () => 'oauth', now: () => (now + 120) * 1000, farmNow: () => seconds * 1000,
  }, { ...run.cgi, setPacing() {} }, game, { push() {} }, { ...FARM_DEFAULTS, fishFoodRule: 'beforeHarvest' },
  RANCH_DEFAULTS, GLOBAL_DEFAULTS);
  worker.hydrateFishPoolData({ lv: 11, open: 1, reg: 1, fish });
  assert.equal(worker.snapshot().farm.fish.list[0].ripeIn, 21);
  await worker.checkFarmFishClock();
  assert.deepEqual(run.requests, []);
  worker.status.state = 'working';
  worker.manualWork.farm = true;
  worker.workPhase.farm = { state: 'working', revision: 1 };
  await worker.checkFarmFishClock();
  assert.deepEqual(run.requests, [['NCBag', actor], ['NCTool', actor]]);
  seconds++;
  await Promise.all([worker.checkFarmFishClock(), worker.checkFarmFishClock()]);
  assert.deepEqual(run.requests.slice(2), [
    ['MyFish', { ownerId: uid }], feedWrite(2, 0), ['NCBag', actor], ['MyFish', { ownerId: uid }],
  ]);
  seconds++;
  await worker.checkFarmFishClock();
  assert.equal(run.requests.length, 6);
});

test('暂缺有效鱼塘首页时保留已知槽位，并在回读间隔后继续检查该鱼', async () => {
  let seconds = now;
  let pondReads = 0;
  const fish = [{ i: 0, fid: 4, p: now - 20 }];
  const run = desktop({
    MyFish: () => ++pondReads === 1 ? success({ lv: 11 }) : success({ lv: 11, fish }),
    NCBag: () => array([food(2, 2)]), NCTool: () => array([definition(2, '高级鱼食', 20)]),
  });
  const feeding = new DesktopFishFeeding();
  const homes = [];
  const input = {
    ...run, game, uid, qq, fish, options: { fishFoodRule: 'everyStage' }, now: () => seconds,
    active: () => true, onHome: home => homes.push(home),
  };
  await feeding.run(input);
  assert.deepEqual(homes, []);
  seconds += 14;
  await feeding.run(input);
  assert.equal(pondReads, 1);
  seconds++;
  await feeding.run(input);
  assert.equal(pondReads, 3);
  assert.deepEqual(run.requests.filter(([action]) => action === 'UseFishTool'), [feedWrite(2, 0)]);
});
