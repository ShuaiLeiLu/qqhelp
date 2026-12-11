import assert from 'node:assert/strict';
import { mkdtempSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test, { after } from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { openDb, upsertAccount } from '../src/db.ts';
import { MC_ACTIONS } from '../src/qq/actionRegistry.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { QqSession } from '../src/qq/session.ts';
import { GameData } from '../src/qq/gamedata.ts';
import { ranchBookShareConfirmed, ranchBookStars, sendRanchBookShare } from '../src/workers/modules/ranchAtlas.ts';
import {
  ranchIntegerReviver,
  ranchInventoryInt32,
  ranchInventoryInt64,
  ranchJsonLongInteger,
  ranchOptionalInt64,
} from '../src/workers/modules/ranchInventoryFields.ts';
import { RanchEngine } from '../src/workers/ranchEngine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const uid = '80000000000000001';
const now = Date.UTC(2031, 1, 3, 18, 30) / 1000;
const path = (name) => new URL(MC_ACTIONS[name].url).pathname;
const rows = (...entries) => entries.map(([cId, harvest, scrounge]) => ({ cId, harvest, scrounge }));
const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-ranch-atlas-')));
after(() => db.close());

function fixture(qq, options = {}) {
  const account = upsertAccount(qq, '图鉴测试', 0, '', uid);
  const requests = [];
  const series = new Map([[9, '乙'], [7, '甲'], [8, '丙'], [10, '丁'], [11, '戊']]);
  const animals = [
    { id: 101, seriesId: 7, purchaseDeadline: now }, { id: 102, seriesId: 7, purchaseDeadline: now - 1 },
    { id: 103, seriesId: 9 }, { id: 104, seriesId: 8 }, { id: 105, seriesId: 8 }, { id: 106, seriesId: 10 },
    { id: 107, seriesId: 11 }, { id: 108, seriesId: 12 },
  ];
  const gamedata = { animals, animalBookSeries: () => series, animal: (id) => animals.find((animal) => animal.id === id), fishes: () => [] };
  const pasture = { serverTime: { time: now }, task: { taskId: 10 }, animal: [], user: { money: 2000, exp: 590 }, items: { 2: { lv: 1 } } };
  const state = {
    now,
    catalog: [{ cId: 101 }, { cId: 102 }, { cId: 104 }],
    claimed: [10],
    history: rows([10101, 8], [10102, 5], [10103, 6], [10104, 7, 999], [105, 30], [10106, 5], [10107, 5], [10108, 5]),
    historyReplies: [],
    harvest: [],
    shareCode: 1,
  };
  const session = {
    uId: uid, qq, loggedIn: true, now: () => state.now * 1000, ranchNow: () => state.now * 1000, farmNow: () => state.now * 1000,
    authMode: () => 'oauth', gtk: () => options.gtk ?? '', syncServerUnixSec: options.syncServerUnixSec ?? (() => {}),
    markExpired() { this.loggedIn = false; this.authExpired = true; },
    async fetch(url, init) {
      const pathname = new URL(url).pathname;
      const form = Object.fromEntries(new URLSearchParams(init.body));
      requests.push([pathname, form]);
      let result = {};
      if (pathname === path('GetMyPasture')) {
        if (state.homeReplies?.length) return state.homeReplies.shift();
        if (state.rawHome) return new Response(state.rawHome);
        result = pasture;
      }
      if (pathname === path('GetMCFriend')) result = [];
      if (pathname === path('GetMCHelp')) result = { userFlag: {} };
      if (pathname === path('GetAnimals')) {
        await state.beforeCatalog?.();
        if (state.catalog instanceof Response) return state.catalog.clone();
        result = state.catalog;
      }
      if (pathname === path('MCGetStorage')) return new Response(JSON.stringify(state.storage ?? []), { status: state.storageStatus ?? 200 });
      if (pathname === path('CheckWoPe') && state.houseQuote) {
        result = form.act === 'query' ? await state.houseQuote(form) : state.houseUpgrade ?? { code: 1 };
        if (result instanceof Response) return result;
      }
      if (pathname === path('MCMyHistory')) {
        const reply = state.historyReplies.shift();
        if (reply instanceof Response) return reply;
        result = reply ?? state.history;
        await state.beforeHistory?.();
      }
      if (pathname === path('MCCheckBooksList')) {
        result = state.claimListReply ?? { list: state.claimed };
        if (result instanceof Response) return result.clone();
      }
      if (pathname === path('MCGetBooksGift')) {
        const configured = state.gifts?.[form.sid];
        if (Array.isArray(configured)) {
          const next = configured.shift();
          if (next instanceof Response) return next.clone();
          result = next ?? { num: 0 };
        } else if (typeof configured === 'function') {
          const next = configured(form);
          if (next instanceof Response) return next;
          result = next;
        } else {
          result = configured ?? { num: { 9: 0, 7: '700', 11: 300 }[form.sid] };
          if (result instanceof Response) return result.clone();
        }
      }
      if (pathname === path('MCBooksShare')) {
        if (Array.isArray(state.shareReplies) && state.shareReplies.length) {
          const next = state.shareReplies.shift();
          if (next instanceof Response) return next;
          return new Response(JSON.stringify(next));
        }
        return new Response(JSON.stringify({ code: state.shareCode, ...state.shareFields }), { status: state.shareStatus ?? 200 });
      }
      if (state.goldBookHome && pathname === path('MCHBookHome')) result = form.act === 'index' ? state.goldBookHome : { ecode: 0 };
      if (pathname === path('HarvestA')) result = state.harvest;
      return new Response(JSON.stringify(result));
    },
  };
  const cgi = new CgiClient(session, '', { ranchSessionRevision: () => worker.ranchAuthRevision,
    onRanchNativeReply: (action, reply) => worker.observeRanchNativeReply(action, reply) });
  cgi.setPacing(false);
  const worker = new AccountWorker(account.id, session, cgi, gamedata, { push() {} }, FARM_DEFAULTS,
    { ...RANCH_DEFAULTS, autoBuyToyJb: false, autoBuyToyJz: false, noMcFullBag: true },
    { ...GLOBAL_DEFAULTS, enablePacing: false, loginRanch: true });
  return { cgi, worker, requests, state, pasture, gamedata };
}

test('牧场登录按原版目录顺序逐系列提交，只给完整且未领取的系列增加金币', async () => {
  const { worker, requests, state } = fixture('970001', { gtk: '177661' });
  assert.equal(worker.canWork('ranch'), false);
  await worker.initializeRanchLogin();
  await worker.initializeRanchLogin();
  const common = { farmTime: String(now), uIdx: uid, appid: '358' };
  const daily = [
    ['/cgi-bin/gift/gift_info', { appid: '358', cb: '0', types: '2', uin: '970001' }],
    [path('MCBeforeSign'), { ...common, v: '1' }],
    [path('MCSign'), { ...common, flag: '2', pid: '0', yellow: '1', v: '1' }],
    [path('SignHomeMC'), common], [path('MCHitCanHome'), common], [path('MCHitCan'), { ...common, type: '1' }],
  ];
  assert.deepEqual(requests.map(([request]) => request), [path('MCTool'), path('GetMyPasture'), path('GetMyHigh'), path('GetTreeHome'), path('MCSpriteRank'), path('MCGetSprite'), path('GetAnimals'), path('MCMyHistory'),
    path('MCCheckBooksList'), ...Array(3).fill(path('MCGetBooksGift')), path('GetMCXunBaoHome'),
    ...daily.map(([request]) => request), path('MCFreeSPHome'), path('MCSpriteBag'), path('GetMCFriend'), path('GetMCHelp')]);
  assert.deepEqual(requests.at(-1)[1], { ...common, optflag: '1', expflag: '0' });
  assert.deepEqual(requests.find(([request]) => request === path('MCCheckBooksList'))[1], common);
  assert.deepEqual(requests.filter(([request]) => request === path('MCGetBooksGift')).map(([, form]) => form),
    [9, 7, 11].map((sid) => ({ ...common, sid: String(sid), platform: '1', g_tk: '177661' })));
  assert.equal(worker.snapshot().ranch.money, 3000);
  assert.equal(worker.ranchCubRecovery().balance().coins, 2000n);
  worker.rememberOwnPasture({ user: { money: 2000 } }, worker.ranchVitalsVersion - 1);
  assert.equal(worker.ranchCubRecovery().balance().coins, 2000n);

  const loginRequests = requests.length;
  state.claimed = [7, 9, 10, 11];
  worker.status.state = 'working';
  worker.manualWork.ranch = true;
  worker.workPhase.ranch = { state: 'working', revision: 1 };
  await worker.checkRanchEarlyReset(100);
  await worker.checkRanchEarlyReset(200);
  assert.deepEqual(requests.slice(loginRequests), [[path('MCCheckBooksList'), common], ...daily, [path('MCFreeSPHome'), common], [path('MCSpriteBag'), common]]);
  assert.equal(worker.snapshot().ranch.money, 3000);
});

test('窝棚各自在报价返回时读取牧场等级和本地余额，图鉴奖励可用于等价升级', async () => {
  const { worker, state, pasture, requests } = fixture('970084');
  pasture.items[3] = { lv: 1 };
  await worker.initializeRanchLogin();
  assert.equal(worker.snapshot().ranch.money, 3000);
  assert.equal(worker.ranchCubRecovery().balance().coins, 2000n);
  assert.equal(worker.snapshot().ranch.level, 1);
  requests.length = 0;
  worker.ranch.upWo = worker.ranch.upPe = true;
  state.houseQuote = async ({ type }) => {
    if (type === '1') await worker.observeRanchNativeReply('Post', { ok: true, raw: '', data: { code: 1, addExp: 10 } });
    return { level: 2, money: type === '1' ? 3000 : 3001, iscdtime: false };
  };
  await worker.runRanchHouseUpgrades();
  assert.deepEqual(requests.filter(([url]) => url === path('CheckWoPe')).map(([, form]) => [form.act ?? 'upgrade', form.type]),
    [['query', '1'], ['upgrade', '1'], ['query', '2']]);
});

test('升级回执后的首页缺少建筑时保留新等级，失败回执不覆盖等级', async () => {
  const { worker, state, pasture, requests } = fixture('970119');
  pasture.items = { 2: { lv: 3 }, 3: { lv: 6 } };
  await worker.initializeRanchLogin();
  worker.ranch.upWo = true;
  worker.ranch.upPe = false;
  state.houseQuote = () => ({ level: 1, money: 1, iscdtime: false });
  state.rawHome = JSON.stringify({ ...pasture, items: undefined });
  requests.length = 0;
  for (const code of [1, 0, 0]) {
    state.houseUpgrade = { code, ecode: -7, 2: { lv: code ? 7 : 0 }, 3: { lv: code ? 4 : 0 } };
    await worker.runRanchHouseUpgrades();
    assert.deepEqual(worker.lastRawEnter.items, { 2: { lv: 4 }, 3: { lv: 7 } });
  }
  assert.deepEqual(requests.filter(([, form]) => form.act === 'query').map(([, form]) => form.level), ['3', '4', '4']);
});

test('窝棚报价精确比较 64 位牧场余额，等价可升，贵一金币则跳过', async () => {
  const { worker, state, pasture, requests } = fixture('970089');
  pasture.items[3] = { lv: 1 };
  await worker.initializeRanchLogin();
  state.rawHome = JSON.stringify({ ...pasture, user: { ...pasture.user, money: 'exact-money' } })
    .replace('"exact-money"', '9007199254740995');
  await worker.refreshRanchData(true, true);
  assert.equal(worker.snapshot().ranch.moneyExact, '9007199254740995');
  assert.equal(worker.ranchCubRecovery().balance().coins, 9007199254740995n);
  requests.length = 0;
  worker.ranch.upWo = worker.ranch.upPe = true;
  state.houseQuote = ({ type }) => new Response(`{"level":"+$1","money":${type === '1' ? '9007199254740995' : '9007199254740996'},"iscdtime":false}`);
  await worker.runRanchHouseUpgrades();
  assert.deepEqual(requests.filter(([url]) => url === path('CheckWoPe')).map(([, form]) => [form.act ?? 'upgrade', form.type]),
    [['query', '1'], ['upgrade', '1'], ['query', '2']]);
});

test('系列检查使用带一般业务负码的已领名单，传输失败的名单不触发领奖', async () => {
  const { worker, state, requests } = fixture('970079');
  state.claimListReply = new Response(JSON.stringify({ list: [] }), { status: 503 });
  await worker.initializeRanchLogin();
  const ids = () => requests.filter(([url]) => url === path('MCGetBooksGift')).map(([, form]) => form.sid);
  assert.deepEqual(ids(), []);
  state.claimListReply = new Response(JSON.stringify({ list: [7] }), { status: 206 });
  await worker.checkRanchAtlas(false);
  assert.deepEqual(ids(), []);
  state.claimListReply = { ecode: -17, errorContent: '请重新登录', list: [] };
  await worker.checkRanchAtlas(false);
  assert.deepEqual(ids(), []);
  state.claimListReply = { ecode: -17, list: [9, 10, 11] };
  await worker.checkRanchAtlas(false);
  assert.deepEqual(ids(), ['7']);
  assert.equal(worker.snapshot().ranch.money, 2700);
});

test('同编号报价写入 XML 首行，历史点亮排序后首行；两个系列独立累计', async () => {
  const { worker, cgi, gamedata, state, requests } = fixture('970085');
  const low = gamedata.animals[0];
  Object.assign(low, { level: 1, shopHouse: 'wo', purchaseType: 1 });
  const high = { ...low, level: 12, seriesId: 13 };
  gamedata.animals.push(high);
  gamedata.animalBookSeries().set(13, '重复编号单独系列');
  gamedata.animalSeriesName = id => gamedata.animalBookSeries().get(id);
  Object.assign(state.catalog[0], { price: 10, productprice: 90 });
  state.history = rows([10101, 10], [10102, 10]);
  await worker.initializeRanchLogin();
  const atlas = worker.ranchAtlas;
  assert.ok(atlas.animalsOnSale.has(low.id));
  assert.deepEqual(atlas.bookProgress(low), { lit: false, stars: 0 });
  assert.deepEqual(atlas.bookProgress(high), { lit: true, stars: 3 });
  assert.deepEqual(atlas.goldBookProgress(high.id), { lit: true, stars: 3 });
  assert.equal(atlas.seriesDeficit(7), 1);
  assert.equal(atlas.seriesDeficit(13), 0);
  assert.deepEqual(requests.filter(([url]) => url === path('MCGetBooksGift')).map(([, form]) => form.sid), ['13']);
  state.storage = [{ type: 3, cId: 10101, price: 63, amount: 0 }];
  await cgi.getPastureRepertory();
  const [offer] = (await worker.shopAnimals(0, 100, false)).rows;
  assert.equal(offer.sellPrice, 90);
  assert.equal(atlas.salePrices.animal.get(101), 63);
});

test('图鉴按 0x69a0c4 重试并在第四次有效 HTTP 200 回执入账，HTTP 错误不入账', async () => {
  const { worker, state, requests } = fixture('970078');
  state.gifts = {
    9: { ecode: -17, num: '700' },
    7: { ecode: -10000, num: 800 },
    11: new Response(JSON.stringify({ num: 900 }), { status: 503 }),
  };
  await worker.initializeRanchLogin();
  assert.deepEqual(
    requests.filter(([url]) => url === path('MCGetBooksGift')).map(([, form]) => form.sid),
    ['9', '7', '7', '7', '7', '11', '11', '11', '11'],
  );
  // 系列 9（非重试负码）+700，系列 7（第四次可解码 HTTP 200 回执）+800，系列 11（HTTP 503）不入账
  assert.equal(worker.snapshot().ranch.money, 3500);
  assert.equal(worker.ranchCubRecovery().balance().coins, 2000n);
  state.claimed = [7, 9, 10];
  state.gifts[11] = new Response(JSON.stringify({ num: 900 }), { status: 206 });
  requests.length = 0;
  await worker.checkRanchAtlas(false);
  assert.deepEqual(
    requests.filter(([url]) => url === path('MCGetBooksGift')).map(([, form]) => form.sid),
    ['11', '11', '11', '11'],
  );
  assert.equal(worker.snapshot().ranch.money, 3500);
});

test('购崽比较读取最近的有效农牧首页金币，零余额有效，好友和失效首页跳过', () => {
  const { worker, pasture } = fixture('970077');
  const balance = () => worker.ranchCubRecovery().balance().coins;
  assert.equal(balance(), undefined);
  worker.rememberOwnPasture(pasture);
  assert.equal(balance(), 2000n);
  worker.lastRawFarm = { user: { uId: uid, exp: 1, money: 1_000_000_000_000 } };
  assert.equal(balance(), 1_000_000_000_000n);
  worker.lastRawFarm = { user: { uId: 'other', exp: 1, money: 123 } };
  assert.equal(balance(), 1_000_000_000_000n);
  worker.rememberOwnPasture({ ...pasture, user: { exp: 3, money: 0 } });
  assert.equal(balance(), 0n);
  worker.lastRawFarm = { user: { uId: uid, exp: 0, money: 900 } };
  assert.equal(balance(), 0n);
  worker.rememberOwnPasture({ ...pasture, errorCode: -1 });
  assert.equal(balance(), 0n);
  worker.rememberOwnPasture({ ...pasture, serverTime: { time: 0 } });
  assert.equal(balance(), 0n);

  worker.rememberOwnPasture({ ...pasture, user: { exp: 3, money: '+$20000000000001' } });
  assert.equal(balance(), 9007199254740993n);
  assert.equal(worker.snapshot().ranch.moneyExact, '9007199254740993');
  worker.lastRawFarm = { user: { uId: uid, exp: 1, money: 198.5 } };
  assert.equal(balance(), 198n);
  worker.lastRawFarm = { user: { uId: uid, exp: 1, money: '不可读' } };
  assert.equal(balance(), 198n);
});

test('生产目录按图鉴活动顺序读取，当前商品和旧品种按各自阈值点星', async () => {
  const gamedata = new GameData();
  await gamedata.refresh();
  const series = gamedata.animalBookSeries();
  assert.deepEqual([...series].slice(0, 3), [[1, '清凉一夏'], [2, '恐龙时代'], [3, '开学文具']]);
  assert.ok(gamedata.animals.some(({ seriesId }) => series.has(seriesId)));
  assert.deepEqual([7, 8, 11, 12, 19, 20].map((harvests) => ranchBookStars(harvests, true)), [0, 1, 1, 2, 2, 3]);
  assert.deepEqual([4, 5, 7, 8, 9, 10].map((harvests) => ranchBookStars(harvests, false)), [0, 1, 1, 2, 2, 3]);
});

test('同一授权累加系列缺口，重新授权后按新历史计数并领取零星已点亮系列', async () => {
  const { worker, requests, state, gamedata } = fixture('970004');
  state.history = rows([10101, 1], [10104, 1]);
  await worker.initializeRanchLogin();
  assert.ok(!requests.some(([request]) => request === path('MCGetBooksGift')));
  assert.deepEqual(worker.ranchAtlas.bookProgress(gamedata.animal(101)), { lit: true, stars: 0 });

  state.history = rows([10102, 1], [10104, 0]);
  assert.equal(await worker.checkRanchAtlas(true), true);
  assert.ok(!requests.some(([request]) => request === path('MCGetBooksGift')));
  assert.equal(worker.ranchAtlas.seriesDeficit(7), 1);
  assert.equal(worker.ranchAtlas.seriesDeficit(8), 2);
  assert.deepEqual(worker.ranchAtlas.bookProgress(gamedata.animal(102)), { lit: true, stars: 0 });
  assert.deepEqual(worker.ranchAtlas.bookProgress(gamedata.animal(104)), { lit: true, stars: 0 });

  worker.clearRanchSession();
  state.history = rows([10101, 1], [10102, 1]);
  await worker.initializeRanchLogin();
  assert.equal(worker.ranchAtlas.seriesDeficit(7), 0);
  assert.deepEqual(requests.filter(([request]) => request === path('MCGetBooksGift')).map(([, form]) => form.sid), ['7']);
  assert.equal(worker.snapshot().ranch.money, 2700);
});

test('同一批历史后续空值保留星级，后续正数仍更新图鉴和幼崽出售名单', async () => {
  const { worker, gamedata, requests, state } = fixture('970008');
  state.history = rows([10101, 20], [10101, 0], [10102, 5], [10102, null], [10103, 1], [10103], [10104]);
  await worker.initializeRanchLogin();
  assert.deepEqual([101, 102, 103].map((id) => worker.ranchAtlas.bookProgress(gamedata.animal(id))), [
    { lit: true, stars: 3 }, { lit: true, stars: 1 }, { lit: true, stars: 0 },
  ]);
  assert.equal(worker.ranchAtlas.seriesDeficit(7), 0);
  assert.equal(worker.ranchAtlas.isLit(104), false);
  assert.ok(requests.some(([request, form]) => request === path('MCGetBooksGift') && form.sid === '7'));
  assert.deepEqual((await worker.cubSaleOptions(false)).rows.map(({ id }) => id), [101]);

  state.history = rows([10101, 20], [10101, 8], [10101, -1]);
  assert.deepEqual((await worker.cubSaleOptions(false)).rows, []);
  assert.deepEqual(worker.ranchAtlas.bookProgress(gamedata.animal(101)), { lit: true, stars: 1 });
  assert.equal(worker.ranchAtlas.isLit(102), true);
});

test('牧场黄钻商品按最近一次有效农牧首页的共用标记显示', async () => {
  const { worker, state, gamedata, pasture } = fixture('970192');
  gamedata.animalSeriesName = id => gamedata.animalBookSeries().get(id);
  Object.assign(gamedata.animal(101), { shopHouse: 'wo', level: 1, purchaseType: 1 });
  state.catalog = [{ cId: 101, price: 10, isvip: 1 }];
  const visible = async () => (await worker.shopAnimals()).rows.map(row => row.id);
  const ranch = flag => worker.rememberOwnPasture({ ...pasture, user: { ...pasture.user, yellowstatus: flag } });
  const farm = (exp, flag, uId = uid) => worker.rememberOwnFarmHome({ user: { uId, exp, yellowstatus: flag } });
  ranch(0);
  assert.deepEqual(await visible(), []);
  farm(1, '$100000000');
  assert.deepEqual(await visible(), [101]);
  farm(0, 0);
  farm(1, 0, 'other');
  assert.deepEqual(await visible(), [101]);
  ranch(undefined);
  assert.deepEqual(await visible(), []);
  ranch(1);
  farm(1, 0);
  assert.deepEqual(await visible(), []);
});

test('自家首页与幼崽商店共用原版经验低位，门槛和级内经验同步更新', async () => {
  const { cgi, worker, state, gamedata } = fixture('970191');
  gamedata.animalSeriesName = id => gamedata.animalBookSeries().get(id);
  Object.assign(gamedata.animal(101), { shopHouse: 'wo', level: 1, purchaseType: 1 });
  state.catalog = [{ cId: 101, price: 10 }];
  for (const [token, level, current] of [['9007199254741191', 0, 199], ['199.5', 1, 0],
    ['"+$100000258"', 2, 0], [undefined, 0, 0], ['2147483647', 1, 2147483447], ['4294967295', 0, -1]]) {
    state.rawHome = `{"user":{${token === undefined ? '' : '"exp":' + token + ','}"level":99},"animal":[]}`;
    worker.rememberOwnPasture((await cgi.getPastureEnter()).data);
    assert.equal(worker.status.ranch.level, level);
    assert.equal(worker.status.ranch.experience.current, current);
    assert.deepEqual((await worker.shopAnimals()).rows.map(row => row.id), level > 0 ? [101] : []);
  }
});

test('牧场累计经验保留有符号八字节，动作回执进位和借位只按低位显示等级', async () => {
  const { worker, cgi, state } = fixture('970193');
  for (const [initial, gain, expected] of [
    [9007203549708287n, 1, 9007203549708288n],
    [9007203549708288n, -1, 9007203549708287n],
    [9223372036854775807n, 1, -9223372036854775808n],
  ]) {
    state.rawHome = '{"user":{"exp":' + initial + '},"animal":[]}';
    worker.rememberOwnPasture((await cgi.getPastureEnter()).data);
    assert.equal(worker.ranchLiveExp, initial);
    await worker.observeRanchNativeReply('RaiseCub', { ok: true, data: { ecode: 0, addExp: gain } });
    assert.equal(worker.ranchLiveExp, expected);
    assert.equal(worker.status.ranch.level, 0);
    assert.equal(worker.status.ranch.experience.current, Number(BigInt.asIntN(32, expected)));
  }
});

test('商店报价在途时经验升降，按回包时的等级显示幼崽', async () => {
  const { worker, state, gamedata, pasture } = fixture('970192');
  gamedata.animalSeriesName = id => gamedata.animalBookSeries().get(id);
  Object.assign(gamedata.animal(101), { shopHouse: 'wo', level: 2, purchaseType: 1 });
  state.catalog = [{ cId: 101, price: 10 }];
  worker.rememberOwnPasture(pasture);
  for (const [addExp, level, current, visible] of [[10, 2, 0, [101]], [4294967295, 1, 399, []]]) {
    state.beforeCatalog = () => worker.observeRanchNativeReply('RaiseCub', { ok: true, data: { ecode: 0, addExp } });
    assert.deepEqual((await worker.shopAnimals()).rows.map(row => row.id), visible);
    assert.equal(worker.status.ranch.level, level);
    assert.equal(worker.status.ranch.experience.current, current);
  }
});

test('幼崽商店按首次装载时的牧场时钟定上架资格，后续购买仍须取得当前报价', async () => {
  const { worker, state, gamedata, pasture } = fixture('970079');
  gamedata.animalSeriesName = id => gamedata.animalBookSeries().get(id);
  for (const id of [101, 102, 103]) {
    Object.assign(gamedata.animal(id), { shopHouse: 'wo', level: 1, purchaseType: 1 });
  }
  worker.rememberOwnPasture(pasture);
  worker.session.now = () => (now - 180) * 1000;
  state.catalog = [{ cId: 101, price: 10 }, { cId: 102, price: 20 }];
  const offers = async () => (await worker.shopAnimals(0, 100, false)).rows.map(row => [row.id, row.price]);
  assert.deepEqual(await offers(), [[101, 10]]);
  state.now++;
  state.catalog = [{ cId: 101, price: 11 }, { cId: 103, price: 30 }];
  assert.deepEqual(await offers(), [[101, 11]]);
  state.catalog = [{ cId: 103, price: 30 }];
  assert.deepEqual(await offers(), []);
  worker.clearRanchSession();
  worker.rememberOwnPasture(pasture);
  assert.deepEqual(await offers(), [[103, 30]]);
});

test('背包回包按库存顺序改写商店等级门槛，退出登录后恢复目录值', async () => {
  const { worker, state, gamedata, pasture } = fixture('970186');
  pasture.user.exp = 2000;
  gamedata.animalSeriesName = id => gamedata.animalBookSeries().get(id);
  Object.assign(gamedata.animal(101), { name: '窝动物', shopHouse: 'wo', level: 1, purchaseType: 1, researchable: true, researchHouseLevel: 1 });
  Object.assign(gamedata.animal(104), { name: '棚动物', shopHouse: 'pe', level: 1, researchable: true, researchHouseLevel: 2 });
  pasture.items[3] = { lv: 1 };
  worker.rememberOwnPasture(pasture);
  state.catalog = [{ cId: 101, price: 50 }];
  const bag = (data, ok = true) => worker.observeRanchNativeReply('MCGetBag', { ok, data });
  const levels = async () => (await worker.shopAnimals(0, 100, false)).rows.map(row => row.level);
  const cub = (lv, amount = 2) => ({ type: 9, tId: 101, lv, amount });
  await bag([cub(99), { ...cub(0), tId: 104 }]);
  assert.deepEqual(await levels(), []);
  assert.deepEqual(worker.ranchResearchOptions().wo.candidates, [{ id: 101, name: '窝动物', level: 99 }]);
  assert.deepEqual(worker.ranchResearchOptions().pe.candidates, []);
  await bag([cub(99), cub(2), cub(87, 0), { ...cub(77), type: 7 }]);
  assert.deepEqual(await levels(), [2]);
  assert.equal(worker.ranchResearchOptions().wo.candidates[0].level, 2);
  await bag([cub(98)], false);
  await bag([]);
  assert.deepEqual(await levels(), [2]);
  assert.equal(gamedata.animal(101).level, 1);
  worker.clearRanchSession();
  worker.rememberOwnPasture(pasture);
  assert.deepEqual(await levels(), [1]);
});

test('商店刷新购价，成品售价随仓库逐行更新，重新授权后按新目录重算', async () => {
  const { worker, cgi, state, gamedata, pasture } = fixture('970086');
  gamedata.animalSeriesName = id => gamedata.animalBookSeries().get(id);
  Object.assign(gamedata.animal(101), { shopHouse: 'wo', level: 1, purchaseType: 1, nextTimes: [1, 1, 2, 1, 1, 3600] });
  worker.rememberOwnPasture(pasture);
  const quote = { cId: 101, price: 50, productprice: 90, byproductprice: 10, output: 1, harvestpExp: 8, harvestbExp: 2 };
  state.catalog = [quote];
  const values = async () => {
    const [row] = (await worker.shopAnimals(0, 100, false)).rows;
    return [row.price, row.sellPrice, row.moneyPerHour, row.expPerHour];
  };
  assert.deepEqual(await values(), [50, 90, 50, 15]);
  state.catalog = [{ ...quote, price: 60, productprice: 200, harvestpExp: 30 }];
  assert.deepEqual(await values(), [60, 90, 50, 15]);
  const storage = async (data, status = 200) => {
    state.storage = data;
    state.storageStatus = status;
    await cgi.getPastureRepertory();
  };
  await storage([{ type: 3, cId: 10101, price: 61 }, { type: 3, cId: 10101, price: 63, amount: 0 },
    { type: 2, cId: 101, price: 8 }, { type: 8, cId: 10101, price: 800 }]);
  assert.deepEqual(await values(), [60, 63, 50, 15]);
  await storage([{ type: 3, cId: 10101, price: 200 }], 503);
  await storage([]);
  assert.deepEqual(await values(), [60, 63, 50, 15]);
  await storage([{ type: 3, cId: 10101 }]);
  assert.deepEqual(await values(), [60, 0, 50, 15]);
  await storage([{ type: 3, cId: 10101, price: 61 }]);
  await storage([{ type: 3, cId: 10101, price: 0 }]);
  assert.deepEqual(await values(), [60, 0, 50, 15]);
  worker.clearRanchSession();
  worker.rememberOwnPasture(pasture);
  assert.deepEqual(await values(), [60, 200, 150, 37]);
});

test('商店保留窝棚已有星形文本，缺行和非正数不清除，下一笔正数可降星', async () => {
  const { cgi, worker, state, gamedata, pasture, requests } = fixture('970080');
  gamedata.animalSeriesName = id => gamedata.animalBookSeries().get(id);
  for (const [id, house] of [[101, 'wo'], [104, 'pe']]) {
    Object.assign(gamedata.animal(id), { shopHouse: house, level: 1, purchaseType: 1 });
  }
  worker.rememberOwnPasture(pasture);
  state.catalog = new Response('[{"cId":9007199254741093,"price":10},{"cId":104,"price":20}]');
  const labels = async () => {
    const start = requests.length;
    const result = await worker.shopAnimals();
    assert.deepEqual(requests.slice(start).map(([pathname]) => pathname), [path('GetAnimals')]);
    return Object.fromEntries(result.rows.map(row => [row.id, row.bookLabel]));
  };
  assert.match((await labels())[101], /未点亮/);
  state.historyReplies = [new Response('[{"cId":9007199254751093,"harvest":9223372036854775807},{"cId":10104,"harvest":-1},{"cId":104,"harvest":99}]')];
  await cgi.callMC('MCMyHistory', {});
  const first = await labels();
  assert.match(first[101], /★★★/);
  assert.match(first[104], /未点亮/);
  state.history = rows([10101, 0], [10104, 12]);
  assert.deepEqual(await labels(), first);
  await cgi.callMC('MCMyHistory', {});
  const next = await labels();
  assert.equal(next[101], first[101]);
  assert.match(next[104], /★★☆/);
  state.history = rows([10101, 8]);
  await cgi.callMC('MCMyHistory', {});
  const last = await labels();
  assert.match(last[101], /★☆☆/);
  assert.equal(last[104], next[104]);
});

test('金钻章节按历次历史的累计星数领奖，商店仍显示最后一次正数行的星形文本', async () => {
  const { worker, state, requests, pasture, gamedata } = fixture('970081');
  gamedata.animalBookSeries = () => new Map();
  worker.rememberOwnPasture(pasture);
  worker.ranch.mchBookAnimal = true;
  gamedata.ranchGoldBookChapters = () => [{ name: '金钻窝', type: 1, volume: 1, chapter: 1,
    animals: [{ id: 101, level: 4, green: 2, blue: 0, red: 0 }] }];
  state.goldBookHome = { ecode: 0, green_mn: 0, blue_mn: 0, red_mn: 0, tj_star_bits: [], tj_pack_bits: [] };
  state.history = rows(['4294977397', '9223372036854775807'], [10101, '+$14'], [104, 99]);
  await worker.checkRanchAtlas(true);
  await worker.checkRanchGoldBook();
  const claims = () => requests.map(([, form]) => form).filter(form => form.act === 'get_tj_pack');
  assert.deepEqual(claims(), []);
  assert.deepEqual(worker.ranchAtlas.goldBookProgress(101), { lit: true, stars: 6 });
  assert.deepEqual(worker.ranchAtlas.goldBookProgress(104), { lit: false, stars: 0 });
  worker.rememberOwnPasture({ ...pasture });
  state.history = rows([10101, 20], [10101, 8], [10104, 1]);
  await worker.checkRanchAtlas(true);
  await worker.checkRanchGoldBook();
  assert.deepEqual(claims().map(({ gift_type, id }) => [gift_type, id]), [['1', '1']]);
  assert.deepEqual(worker.ranchAtlas.goldBookProgress(101), { lit: true, stars: 10 });
  assert.deepEqual(worker.ranchAtlas.bookProgress(gamedata.animal(101)), { lit: true, stars: 1 });
  assert.deepEqual(worker.ranchAtlas.goldBookProgress(104), { lit: false, stars: 0 });
  state.history = rows([10104, 8]);
  await worker.checkRanchAtlas(true);
  assert.deepEqual(worker.ranchAtlas.goldBookProgress(104), { lit: true, stars: 0 });
  assert.ok(!requests.some(([pathname]) => pathname === path('MCCheckBooksList')));
});

test('目录存活时空历史保留点亮和累计星数，网页重新授权后从新目录起算', async () => {
  const { worker, state, pasture, gamedata } = fixture('970193');
  gamedata.animalBookSeries = () => new Map();
  worker.ranch.mchBookAnimal = true;
  const animal = gamedata.animal(103);
  const progress = async (history, lit, stars, cumulative) => {
    state.history = history;
    await worker.checkRanchAtlas(true);
    assert.deepEqual(worker.ranchAtlas.bookProgress(animal), { lit, stars });
    assert.deepEqual(worker.ranchAtlas.goldBookProgress(103), { lit, stars: cumulative });
  };
  worker.rememberOwnPasture(pasture);
  await progress(rows([10103, 10], [10103, 10], [10103, 10]), true, 3, 9);
  await progress([], true, 3, 9);
  await progress(rows([10103, 0]), true, 3, 9);
  await progress(rows([10103, 8]), true, 2, 11);
  worker.clearRanchSession();
  worker.rememberOwnPasture(pasture);
  await progress([], false, 0, 0);
  await progress(rows([10103, 8]), true, 2, 1);
});

test('图鉴星级按首次目录的截止时刻，后续商店回包及历史回读不改门槛', async () => {
  const { cgi, worker, state, gamedata } = fixture('970009');
  gamedata.animal(103).level = 9;
  state.history = rows([10101, 10], [10102, 10], [10103, 10]);
  await worker.initializeRanchLogin();
  const stars = () => [101, 102, 103].map((id) => worker.ranchAtlas.stars(gamedata.animal(id)));
  assert.deepEqual(stars(), [1, 3, 3]);

  state.now++;
  gamedata.animal(101).purchaseDeadline = now - 100;
  state.catalog = [{ cId: 103 }];
  await cgi.getAnimals();
  await worker.checkRanchAtlas(true);
  assert.deepEqual(stars(), [1, 3, 3]);
  assert.deepEqual((await worker.cubSaleOptions(false)).rows.map(({ id }) => id), [103, 102]);

  worker.clearRanchSession();
  await worker.initializeRanchLogin();
  assert.deepEqual(stars(), [3, 3, 1]);
});

test('切换授权期间迟到的幼崽名单查询不会覆盖新会话的图鉴', async () => {
  const { worker, state, gamedata } = fixture('970010');
  const started = Promise.withResolvers();
  const resume = Promise.withResolvers();
  state.history = rows([10101, 20]);
  state.beforeHistory = () => {
    started.resolve();
    return resume.promise;
  };
  const old = worker.cubSaleOptions(false);
  await started.promise;
  worker.clearRanchSession();
  state.beforeHistory = undefined;
  state.history = rows([10101, 1]);
  await worker.initializeRanchLogin();
  resume.resolve();
  assert.deepEqual(await old, { rows: [], error: '账号会话已变化' });
  assert.deepEqual(worker.ranchAtlas.bookProgress(gamedata.animal(101)), { lit: true, stars: 0 });
});

test('幼崽名单等待背包期间收到较新的历史，窗口完成读取时保留新星级', async () => {
  const { cgi, worker, state, gamedata } = fixture('970210');
  const bag = Promise.withResolvers();
  const firstHistory = Promise.withResolvers();
  const call = cgi.callMC.bind(cgi);
  cgi.callMC = async (...args) => {
    const reply = await call(...args);
    if (args[0] === 'MCMyHistory') firstHistory.resolve();
    return reply;
  };
  cgi.getPasturePackage = () => bag.promise;
  state.history = rows([10101, 20]);
  const pending = worker.cubSaleOptions(false);
  try {
    await firstHistory.promise;
    state.history = rows([10101, 1]);
    await cgi.callMC('MCMyHistory', {});
  } finally {
    bag.resolve({ ok: true, data: [] });
  }
  assert.deepEqual((await pending).rows, []);
  assert.deepEqual(worker.ranchAtlas.bookProgress(gamedata.animal(101)), { lit: true, stars: 0 });
});

test('系列检查只计入本份历史到达时已点亮的成员', async () => {
  const { cgi, worker, state, requests } = fixture('970211');
  state.history = rows([10101, 20]);
  const call = cgi.callMC.bind(cgi);
  cgi.callMC = async (...args) => {
    const reply = await call(...args);
    if (args[0] === 'MCMyHistory') {
      state.history = rows([10102, 20]);
      await call('MCMyHistory', {});
    }
    return reply;
  };
  assert.equal(await worker.checkRanchAtlas(true), true);
  assert.equal(worker.ranchAtlas.isLit(102), true);
  assert.deepEqual(worker.ranchAtlas.goldBookProgress(101), { lit: true, stars: 3 });
  assert.deepEqual(worker.ranchAtlas.goldBookProgress(102), { lit: false, stars: 0 });
  assert.equal(worker.ranchAtlas.seriesDeficit(7), 1);
  assert.ok(!requests.some(([url, form]) => url === path('MCGetBooksGift') && form.sid === '7'));
});

test('首次系列检查保留先前已点亮物种的金钻初值，后续历史从零加星', async () => {
  const { cgi, worker, state } = fixture('970212');
  state.history = rows([10101, 20]);
  await cgi.callMC('MCMyHistory', {});
  state.history = [];
  await worker.checkRanchAtlas(true);
  assert.deepEqual(worker.ranchAtlas.goldBookProgress(101), { lit: true, stars: 0 });
  assert.deepEqual(worker.ranchAtlas.goldBookProgress(102), { lit: false, stars: 0 });
  state.history = rows([10101, 8], [10102, 5]);
  await worker.checkRanchAtlas(true);
  assert.deepEqual(worker.ranchAtlas.goldBookProgress(101), { lit: true, stars: 1 });
  assert.deepEqual(worker.ranchAtlas.goldBookProgress(102), { lit: true, stars: 0 });
});

test('首页金钻按完整整数保留，购崽余额与金钻栏共用原始数量', async () => {
  const { worker, state, pasture } = fixture('970197');
  for (const [literal, expected] of [['9007199254740993', 9007199254740993n], ['"+$2A"', 42n], ['0', 0n]]) {
    state.rawHome = JSON.stringify({ ...pasture, goldDiamond: 'test-gold', wage: 999 }).replace('"test-gold"', literal);
    await worker.refreshRanchData(true, true);
    const ranch = worker.snapshot().ranch;
    assert.equal(ranch.wage, Number(expected));
    assert.equal(ranch.goldDiamond, Number(expected));
    assert.equal(ranch.goldDiamondExact, Number.isSafeInteger(Number(expected)) ? undefined : expected.toString());
    assert.equal(worker.ranchCubRecovery().balance().gold, expected);
  }
});

test('自家概览与好友详情读取 guard.name，保留空格，空名称清除上一位猎人', async () => {
  const { worker, state, pasture } = fixture('970199');
  for (const [guard, name] of [[{ name: '  守卫甲  ', striketime: 0 }, '  守卫甲  '], [{}, '']]) {
    const home = { ...pasture, guard, hunter: '替代名称', parade: { p: 1 } };
    state.rawHome = JSON.stringify(home);
    await worker.refreshRanchData(true, true);
    assert.equal(worker.snapshot().ranch.hunter, name);
    assert.equal(worker.friendPastureView(home, '123').hunter, name);
  }
  for (const [fields, expected] of [[{guard:{name:'守卫乙'}}, '守卫乙'], [{}, '守卫乙'], [{guard:null}, '']]) {
    state.rawHome = JSON.stringify({ ...pasture, ...fields });
    await worker.refreshRanchData(true, true);
    assert.equal(worker.snapshot().ranch.hunter, expected);
  }
});

test('牧场首页只对守卫的数值名称使用原版文本格式', async () => {
  const { worker, cgi, state } = fixture('970200');
  for (const [token, expected] of [['9007199254740993', '9007199254740993'], ['-0.5', '-0'], ['0.000001', '1E-6']]) {
    state.rawHome = `{"serverTime":{"time":${now}},"task":{"taskId":10},"animal":[],"guard":{"name":${token}},"other":{"name":7}}`;
    const home = (await cgi.getPastureEnter()).data;
    assert.equal(home.other.name, 7);
    assert.equal(worker.friendPastureView(home, '123').hunter, expected);
    await worker.refreshRanchData(true, true);
    assert.equal(worker.snapshot().ranch.hunter, expected);
  }
});

test('清除授权后立即清空牧场金钻猎人栏，迟到的首页不能带回旧值', async () => {
  const { worker, cgi, state, pasture } = fixture('970198');
  const home = { ...pasture, user: { ...pasture.user, exp: 1200, userName: '旧牧场' }, animalFood: 72,
    animal: [{ cId: 101, serial: 4, buyTime: now - 50, status: 2 }],
    researchext: { den: [{ animalid: 101, endtime: now + 30 }] },
    goldDiamond: '9007199254740993', guard: { name: '旧猎人' }, parade: { p: 1 } };
  state.rawHome = JSON.stringify(home);
  await worker.refreshRanchData(true, true);
  const display = () => {
    const ranch = worker.snapshot().ranch;
    return [ranch.wage, ranch.goldDiamond, ranch.goldDiamondExact, ranch.hunter];
  };
  assert.deepEqual(display(), [9007199254740992, 9007199254740992, '9007199254740993', '旧猎人']);
  const overview = () => {
    const ranch = worker.snapshot().ranch;
    return [ranch.userName, ranch.level, ranch.grass, ranch.animals.length, ranch.research.length];
  };
  const oldOverview = overview();
  assert.deepEqual(oldOverview.slice(0, 4), ['旧牧场', 3, 72, 1]);
  assert.ok(oldOverview[4] > 0);
  const pending = Promise.withResolvers();
  cgi.getPastureEnter = () => pending.promise;
  const refresh = worker.refreshRanchData(true, true);
  worker.clearRanchSession();
  assert.deepEqual(display(), [0, undefined, undefined, '']);
  assert.deepEqual(overview(), ['', 0, 0, 0, 0]);
  pending.resolve({ ok: true, data: home });
  assert.equal(await refresh, false);
  assert.deepEqual(display(), [0, undefined, undefined, '']);
  assert.deepEqual(overview(), ['', 0, 0, 0, 0]);
});

test('已领名单遇到未知系列时结束本轮，保留缺项前的标记', async () => {
  const { worker, requests, state } = fixture('970213');
  state.claimed = [9, 999, 7];
  const giftIds = () => requests.filter(([url]) => url === path('MCGetBooksGift')).map(([, form]) => form.sid);
  await worker.checkRanchAtlas(true);
  assert.deepEqual(giftIds(), []);
  state.claimed = [10, 11];
  await worker.checkRanchAtlas(false);
  assert.deepEqual(giftIds(), ['7']);
  state.claimed = [999];
  await worker.checkRanchAtlas(false);
  assert.deepEqual(giftIds(), ['7']);
});

test('已确认领取的系列在后续名单暂缺时仍保持已领取状态', async () => {
  const { worker, requests, state } = fixture('970007');
  state.history = rows([10101, 1], [10102, 1]);
  state.claimListReply = new Response('{"list":[9007199254740999]}');
  await worker.initializeRanchLogin();
  delete state.claimListReply;
  state.claimed = [];
  await worker.checkRanchAtlas(false);
  await worker.checkRanchAtlas(true);
  assert.equal(worker.ranchAtlas.seriesDeficit(7), 0);
  assert.equal(requests.filter(([request]) => request === path('MCCheckBooksList')).length, 3);
  assert.ok(!requests.some(([request]) => request === path('MCGetBooksGift')));
});

test('系列奖励用整数计算余额，日志保留回执中的数量文字', async () => {
  const { worker, state, pasture } = fixture('970087');
  worker.rememberOwnPasture(pasture);
  const messages = [];
  worker.log = (_, message) => messages.push(message);
  state.claimed = ['+$A'];
  state.gifts = { 9: { num: '9223372036854775807' }, 7: { num: '9223372036854775807' }, 11: { num: '+$7' } };
  await worker.checkRanchAtlas(true);
  assert.equal(worker.snapshot().ranch.money, 2005);
  assert.deepEqual(messages.filter(msg => msg.includes('图鉴系列')), [
    '领取牧场图鉴系列「乙」奖励 9223372036854775807 金币',
    '领取牧场图鉴系列「甲」奖励 9223372036854775807 金币',
    '领取牧场图鉴系列「戊」奖励 +$7 金币',
  ]);
});

test('系列领奖在名单确认前按轮检查，重复编号和后续缺项都不会重发已确认请求', async () => {
  const { worker, state, requests, pasture } = fixture('970120');
  worker.rememberOwnPasture(pasture);
  state.claimed = [9, 10, 11];
  state.gifts = { 7: { num: 0 } };
  const check = async (loadHistory, expectedIds, balance) => {
    requests.length = 0;
    await worker.checkRanchAtlas(loadHistory);
    assert.deepEqual(requests.filter(([url]) => url === path('MCGetBooksGift')).map(([, form]) => form.sid), expectedIds);
    assert.equal(worker.snapshot().ranch.money, balance);
  };
  await check(true, ['7'], 2000);
  state.gifts[7] = { num: 700 };
  await check(false, ['7'], 2700);
  // All three array entries resolve to the same signed low dword.
  state.claimListReply = new Response('{"list":[9007199254740999,"+$7",7]}');
  await check(false, [], 2700);
  state.claimListReply = { list: [] };
  await check(true, [], 2700);
});

test('自家首页及领奖的长整数原文进入精确余额，迟到首页和重新授权各自隔离', async () => {
  const { worker, cgi, state } = fixture('970088');
  state.rawHome = '{"user":{"money":9007199254740993}}';
  worker.rememberOwnPasture((await cgi.getPastureEnter()).data);
  const balance = () => JSON.parse(JSON.stringify(worker.snapshot().ranch));
  assert.equal(balance().moneyExact, '9007199254740993');
  const revision = worker.ranchVitalsVersion;
  state.claimed = [7, 10, 11];
  state.gifts = { 9: new Response('{"num":9007199254740995}') };
  await worker.checkRanchAtlas(true);
  worker.rememberOwnPasture({ user: { money: 12 } }, revision);
  assert.equal(balance().moneyExact, '18014398509481988');
  worker.rememberOwnPasture({ user: { money: 12 } });
  assert.equal(balance().money, 12);
  assert.equal(balance().moneyExact, undefined);
  worker.rememberOwnPasture((await cgi.getPastureEnter()).data);
  worker.clearRanchSession();
  assert.equal(balance().money, 0);
  assert.equal(balance().moneyExact, undefined);
});

test('HTTP 503 即使带有有效历史数组也不改写星级、不累计系列或继续领奖', async () => {
  const { worker, state, requests, pasture, gamedata } = fixture('970194');
  const animal = gamedata.animal(101);
  const progress = () => [worker.ranchAtlas.bookProgress(animal), worker.ranchAtlas.goldBookProgress(101),
    worker.ranchAtlas.seriesDeficit(7)];
  worker.rememberOwnPasture(pasture);
  state.history = rows([10101, 20]);
  await worker.checkRanchAtlas(true);
  const previous = progress();
  assert.deepEqual(previous, [{ lit: true, stars: 3 }, { lit: true, stars: 3 }, 1]);
  const changed = rows([10101, 8], [10102, 10]);
  state.historyReplies = Array.from({ length: 4 }, () => new Response(JSON.stringify(changed), { status: 503 }));
  requests.length = 0;
  await worker.checkRanchAtlas(true);
  assert.deepEqual(requests.map(([pathname]) => pathname), Array(4).fill(path('MCMyHistory')));
  assert.deepEqual(progress(), previous);
  state.history = changed;
  state.historyReplies = [503, 206].map(status => new Response(JSON.stringify(rows([10101, 20])), { status }));
  requests.length = 0;
  await worker.checkRanchAtlas(true);
  assert.equal(requests.filter(([pathname]) => pathname === path('MCMyHistory')).length, 3);
  assert.deepEqual(progress(), [{ lit: true, stars: 1 }, { lit: true, stars: 4 }, 1]);
});

test('图鉴登录最多四次读取未解码历史，第四次有效结果仍按目录领取', async () => {
  const { worker, requests, state } = fixture('970005');
  state.history = rows([10101, 1], [10102, 1]);
  state.historyReplies = [new Response('<html>不可读</html>'), { ecode: -10000 }, new Response('callback(截断')];
  await worker.initializeRanchLogin();
  const atlasPaths = ['MCMyHistory', 'MCCheckBooksList', 'MCGetBooksGift'].map(path);
  assert.deepEqual(requests.filter(([request]) => atlasPaths.includes(request)).map(([request, form]) => [request, form.sid]), [
    ...Array.from({ length: 4 }, () => [path('MCMyHistory'), undefined]),
    [path('MCCheckBooksList'), undefined], [path('MCGetBooksGift'), '7'],
  ]);
  assert.equal(worker.snapshot().ranch.money, 2700);
});

test('收获历史读到解码对象或授权失效即停，反复无法解码也有四次上限', async () => {
  const { cgi, requests, state } = fixture('970006');
  state.historyReplies = Array.from({ length: 5 }, () => new Response('<html>暂不可读</html>'));
  await cgi.callMC('MCMyHistory', {});
  assert.equal(requests.length, 4);
  assert.equal(state.historyReplies.length, 1);
  state.historyReplies = [{ error: 'decoded' }, { ecode: -10004 }, rows([10101, 1])];
  const decoded = await cgi.callMC('MCMyHistory', {});
  assert.deepEqual(decoded.data, { error: 'decoded' });
  const expired = await cgi.callMC('MCMyHistory', {});
  assert.equal(expired.authExpired, true);
  assert.equal(requests.length, 6);
  assert.equal(state.historyReplies.length, 1);
});

test('成熟动物回包只分享优先事件，新系列先用已有历史检查奖励', async () => {
  const { cgi, worker, requests, state, pasture } = fixture('970002');
  pasture.animal = [{ serial: 13, cId: 104, buyTime: now - 100 }];
  await worker.initializeRanchLogin();
  worker.ranchAtlas.salePrices.animal.set(104, 10);
  const claims = requests.filter(([request]) => request === path('MCGetBooksGift'));
  assert.equal(claims.length, 3);
  assert.ok(claims.every(([, form]) => !('g_tk' in form)));
  state.claimed = [7, 9, 10, 11];
  requests.length = 0;
  state.harvest = [1, [13], [], { newanimal: '9007199254751093', newstart3: 10102, newseries: 9 }];
  await cgi.mcHarvestAnimals(uid);
  assert.equal(worker.ranchLiveExp, 611n);
  state.harvest = [1, [13], [], { newstar3: 10101, newstart3: 10102, newseries: 9 }];
  await cgi.mcHarvestAnimals(uid);
  assert.equal(worker.ranchLiveExp, 632n);
  state.harvest = [1, [13], [], { newseries: 10009 }];
  await cgi.mcHarvestAnimals(uid);
  state.harvest = [1, [13], [], { newanimal: 4294967296, newstart3: 10102 }];
  await cgi.mcHarvestAnimals(uid);
  state.harvest = [0, [13], [], { newstar3: 10102 }];
  await cgi.mcHarvestAnimals(uid);
  state.harvest = [1, [], [], { newanimal: 10102 }];
  await cgi.mcHarvestProducts(uid);
  state.harvest = { ecode: -12, newanimal: 10102 };
  await cgi.mcHarvestAnimals(uid);
  assert.deepEqual(requests.filter(([request]) => request !== path('HarvestA')).map(([request, form]) => [request, form.act, form.id]), [
    [path('MCBooksShare'), '1', '101'], [path('MCBooksShare'), '3', '102'], [path('MCCheckBooksList'), undefined, undefined],
    [path('MCBooksShare'), '2', '10009'], [path('MCBooksShare'), '1', '0'],
  ]);
  assert.deepEqual(requests[1][1], { farmTime: String(now), uIdx: uid, appid: '358', act: '1', id: '101' });
  assert.equal(worker.snapshot().ranch.money, 3000);
  assert.equal(worker.ranchLiveExp, 655n);
});

test('牧场首页只按 HTTP 200 正文校时，部分回包后重读', async () => {
  const clocks = [];
  const { cgi, requests, state, pasture } = fixture('970195', { syncServerUnixSec: (...args) => clocks.push(args) });
  state.homeReplies = [new Response(JSON.stringify({ serverTime: { time: now + 1000 } }), { status: 206 })];
  const home = await cgi.getPastureEnter();
  assert.equal(home.ok, true);
  assert.deepEqual(home.data, pasture);
  assert.equal(requests.length, 2);
  assert.deepEqual(clocks, [[now, 'ranch']]);
});

test('牧场校时从嵌套字段读完整整数，非零才用带符号的低位设置时差', async () => {
  const session = new QqSession();
  const clocks = [];
  const { cgi, state } = fixture('970196', { syncServerUnixSec(seconds, domain) {
    clocks.push([seconds, domain]);
    session.syncServerUnixSec(seconds, domain);
  } });
  for (const [raw, seconds] of [
    ['{"time":1900000000}', null], ['{"serverTime":1900000000}', null],
    ['{"serverTime":{"time":0},"time":1900000000}', null],
    ['{"serverTime":{"time":"+$2A"}}', 42], ['{"serverTime":{"time":2.5}}', 2],
    ['{"serverTime":{"time":9007199254740993}}', 1], ['{"serverTime":{"time":2147483648}}', -2147483648],
    ['{"serverTime":{"time":4294967296}}', 0],
  ]) {
    clocks.length = 0;
    state.rawHome = raw;
    const before = Date.now();
    await cgi.getPastureEnter();
    assert.deepEqual(clocks, seconds === null ? [] : [[seconds, 'ranch']], raw);
    if (seconds !== null) {
      const elapsed = session.ranchNow() - seconds * 1000;
      assert.ok(elapsed >= 0 && elapsed <= Date.now() - before, raw);
    }
  }
});

test('图鉴分享按完整整数确认，动物和三星加经验，系列只记录金币消息', async () => {
  const { cgi, worker, state } = fixture('970088');
  await worker.initializeRanchLogin();
  state.claimed = [7, 9, 10, 11];
  const logs = [];
  worker.log = (_channel, message) => logs.push(message);
  for (const [event, code, gain, message, status = 200, extra] of [
    [{ newanimal: 10101 }, '+$1', 20, '领取动物点亮奖励 经验+20'],
    [{ newstart3: 10102 }, true, 20, '领取动物(★★★)奖励 经验+20'],
    [{ newseries: 10009 }, 1, 0, '领取图鉴系列点亮奖励 金币+1000'],
    [{ newanimal: 10101 }, 4294967297, 0, undefined],
    [{ newanimal: 10101 }, 1, 0, undefined, 206],
    [{ newanimal: 10101 }, 1, 20, '领取动物点亮奖励 经验+20', 200, { ecode: -7 }],
    [{ newanimal: 10101 }, 1, 20, '领取动物点亮奖励 经验+20', 200, { ecode: '-9007199254740993' }],
    [{ newanimal: 10101 }, 4294967297, 0, undefined, 200, { ecode: -7 }],
    [{ newanimal: 10101 }, 1, 20, '领取动物点亮奖励 经验+20', 200, { ecode: -10000 }],
    [{ newstart3: 10102 }, '+$1', 20, '领取动物(★★★)奖励 经验+20', 200, { errorCode: -7 }],
    [{ newseries: 10009 }, true, 0, '领取图鉴系列点亮奖励 金币+1000', 200, { ecode: -7 }],
    [{ newanimal: 10101 }, 1, 0, undefined, 200, { ecode: -7, errorContent: '请重新登录' }],
  ]) {
    logs.length = 0;
    const before = worker.ranchLiveExp;
    const money = worker.snapshot().ranch.money;
    state.shareCode = code;
    state.shareFields = extra;
    state.shareStatus = status;
    state.harvest = [0, [], [], event];
    await cgi.mcHarvestAnimals(uid);
    assert.equal(worker.ranchLiveExp, before + BigInt(gain));
    assert.equal(worker.snapshot().ranch.money, money);
    assert.deepEqual(logs.filter(line => /点亮奖励|动物\(★★★\)奖励/.test(line)), message ? [message] : []);
  }
});

test('自家成熟收获先处理新系列事件，随后读取最新历史再检查系列奖励', async () => {
  const { cgi, worker, requests, state, pasture, gamedata } = fixture('970003');
  await worker.initializeRanchLogin();
  state.claimed = [7, 9, 10, 11];
  state.history = rows([10104, 8], [10105, 5]);
  state.harvest = [1, [13], [], { newseries: 8 }];
  requests.length = 0;
  const engine = new RanchEngine();
  pasture.animal = [{ serial: 13, cId: 104, status: 6, buyTime: now - 100 },
    { serial: 15, cId: 105, status: 5, buyTime: now - 100, totalCome: 1 }];
  pasture.stealflag = { 105: 3 };
  await engine.runCycle({
    cgi, gamedata, uId: uid, qq: '970003', rawEnter: pasture, friends: [], rawBirds: [], rawSprites: [],
    ranch: { ...RANCH_DEFAULTS, noHarvest: true, noHarvestMinutes: 60, closeLoginSign: true, myHelp: false, myPost: false,
      helpScan: false, autoFeed: false, woAutoStock: false, peAutoStock: false, autoCallFlyHelp: false },
    global: { ...GLOBAL_DEFAULTS, safeMode: false }, nowSec: () => now, whiteList: new Set(),
    log() {}, noteAction() {}, onAuthExpired() {}, onStrike() {}, refreshRanchAtlas: () => worker.checkRanchAtlas(true),
  });
  const atlasPaths = ['HarvestA', 'MCCheckBooksList', 'MCBooksShare', 'MCMyHistory', 'MCGetBooksGift'].map(path);
  assert.deepEqual(requests.filter(([request]) => atlasPaths.includes(request)).map(([request, form]) =>
    [request, form.harvesttype ?? form.act ?? form.sid]), [
    [path('HarvestA'), '2'], [path('MCCheckBooksList'), undefined], [path('MCBooksShare'), '2'],
    [path('MCMyHistory'), undefined], [path('MCCheckBooksList'), undefined],
  ]);
  assert.equal(worker.ranchAtlas.seriesDeficit(8), 1);
});

test('MCGetBooksGift 按 0x69a0c4 混合重试（206/截断正文/timeOut/第四次确认）且授权过期立即中止', async () => {
  const { worker, requests, state } = fixture('970201');
  state.claimed = [7, 10, 11];
  state.gifts = {
    9: [
      new Response(JSON.stringify({ num: 500 }), { status: 206 }),
      new Response('<html>truncated</html>', { status: 200 }),
      { errorType: 'timeOut', num: 500 },
      { ecode: 0, num: 500 },
    ],
  };
  await worker.initializeRanchLogin();
  const giftReqs = requests.filter(([url]) => url === path('MCGetBooksGift'));
  assert.equal(giftReqs.length, 4);
  assert.equal(worker.snapshot().ranch.money, 2500);

  // 授权失效在第 2 次立即中止，不再继续重试且不加余额（新会话确保系列 7 尚未在内存标记已领）
  const expiredCase = fixture('970201b');
  expiredCase.state.claimed = [9, 10, 11];
  expiredCase.state.gifts = {
    7: [
      { ecode: -10000, num: 400 },
      { ecode: -10004, errorContent: '请重新登录', num: 400 },
      { ecode: 0, num: 400 },
    ],
  };
  await expiredCase.worker.initializeRanchLogin();
  assert.equal(expiredCase.requests.filter(([url]) => url === path('MCGetBooksGift')).length, 2);
  assert.equal(expiredCase.worker.snapshot().authExpired, true);
  assert.equal(expiredCase.worker.snapshot().ranch.money, 0);
  const okAfterExpire = await expiredCase.worker.checkRanchAtlas(false);
  assert.equal(okAfterExpire, false);
});

test('MCBooksShare 按 0x69a0c4 重试并支持第四次有效 HTTP 200 回执与三类奖励确认', async () => {
  const { cgi, requests, state } = fixture('970202');
  // 1. 前两次失败（206 与 timeOut），第三次成功
  state.shareReplies = [
    new Response(JSON.stringify({ code: 1 }), { status: 206 }),
    { errorType: 'timeOut', code: 1 },
    { code: 1 },
  ];
  const r1 = await sendRanchBookShare(cgi, { act: 1, id: 101 }, (reply) => !reply.authExpired);
  assert.equal(r1.ok, true);
  assert.equal(r1.confirmed, true);
  assert.equal(r1.attempts, 3);
  assert.deepEqual(r1.reward, { exp: 20, message: '领取动物点亮奖励 经验+20' });
  assert.equal(requests.filter(([u]) => u === path('MCBooksShare')).length, 3);

  // 2. 连续四次 ecode=-10000 但第四次为合法 JSON HTTP 200（0x69ab68 交调用方判断）
  requests.length = 0;
  state.shareReplies = [
    { ecode: -10000, code: 1 },
    { ecode: -10000, code: 1 },
    { ecode: -10000, code: 1 },
    { ecode: -10000, code: 1 },
  ];
  const r2 = await sendRanchBookShare(cgi, { act: 3, id: 102 }, (reply) => !reply.authExpired);
  assert.equal(r2.confirmed, true);
  assert.equal(r2.attempts, 4);
  assert.deepEqual(r2.reward, { exp: 20, message: '领取动物(★★★)奖励 经验+20' });
  assert.equal(ranchBookShareConfirmed(r2.reply, true), true);

  // 3. 连续四次 HTTP 206 始终不确认
  requests.length = 0;
  state.shareReplies = Array.from({ length: 4 }, () => new Response(JSON.stringify({ code: 1 }), { status: 206 }));
  const r3 = await sendRanchBookShare(cgi, { act: 2, id: 10009 }, (reply) => !reply.authExpired);
  assert.equal(r3.confirmed, false);
  assert.equal(r3.attempts, 4);

  // 4. 授权失效立即停止重试
  requests.length = 0;
  state.shareReplies = [
    { ecode: -10000, code: 1 },
    { ecode: -10004, errorContent: '请重新登录', code: 1 },
    { code: 1 },
  ];
  const r4 = await sendRanchBookShare(cgi, { act: 1, id: 101 }, (reply) => !reply.authExpired);
  assert.equal(r4.ok, false);
  assert.equal(r4.confirmed, false);
  assert.equal(r4.attempts, 2);
});

test('牧场 9 组含符号超过 31 字符整数边界解析（0x5ecbb4 扩容 + 0x406634 截停一致）', () => {
  // 1-2: 超过 31 字符的前导零带符号字符串（合法 64 位整数）
  assert.equal(ranchOptionalInt64('+' + '0'.repeat(32) + '42'), 42n);
  assert.equal(ranchOptionalInt64('-' + '0'.repeat(32) + '42'), -42n);

  // 3-8: 原始未加引号 JSON 超 31 字符十进制整数（逐位乘 10，超出 0x0ccccccccccccccc 即 922337203685477580 前停）
  const rawCases = [
    ['9223372036854775807' + '1'.repeat(15), '9223372036854775807', -1],
    ['-9223372036854775808' + '9'.repeat(15), '-9223372036854775808', 0],
    ['9223372036854775809' + '5'.repeat(16), '-9223372036854775807', 1],
    ['-9223372036854775809' + '5'.repeat(16), '9223372036854775807', -1],
    ['9223372036854775810' + '8'.repeat(16), '922337203685477581', -858993459],
    ['-9223372036854775810' + '8'.repeat(16), '-922337203685477581', 858993459],
  ];
  const reviver = ranchIntegerReviver('num');
  for (const [token, expectedInt64, expectedInt32] of rawCases) {
    assert.ok(token.length > 31, `token should exceed 31 chars: ${token.length}`);
    const parsed = JSON.parse(`{"num":${token}}`, reviver);
    assert.equal(parsed.num, expectedInt64, token);
    assert.equal(ranchJsonLongInteger(Number(token), { source: token }), expectedInt64, token);
    assert.equal(ranchInventoryInt32(parsed.num), expectedInt32, token);
  }

  // 9: 超过 31 字符且溢出 Int64 的 JSON 字符串值（ValInt64 返回非零错码 -> 解析为 undefined / 0n）
  const overflowStr = '-' + '9'.repeat(39);
  assert.ok(overflowStr.length > 31);
  assert.equal(ranchOptionalInt64(overflowStr), undefined);
  assert.equal(ranchInventoryInt64(overflowStr), 0n);
});
