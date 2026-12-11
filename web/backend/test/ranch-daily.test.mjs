import assert from 'node:assert/strict';
import { mkdtempSync, mkdirSync, writeFileSync } from 'node:fs';
import { spawnSync } from 'node:child_process';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test, { after } from 'node:test';
import { fileURLToPath } from 'node:url';
import { deflateSync } from 'node:zlib';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { accountExperienceLimits, loadOptions, openDb, saveOptions, upsertAccount } from '../src/db.ts';
import { decodeDesktopDaily, discoverDesktopDaily, importDesktopDaily } from '../src/desktopDailyImport.ts';
import { decodeDesktopPlantingSettings } from '../src/desktopPlantingImport.ts';
import { MC_ACTIONS } from '../src/qq/actionRegistry.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { GameData, parseAnimals } from '../src/qq/gamedata.ts';
import { EMPTY_EXPERIENCE_LIMITS, experienceDay } from '../src/workers/experience.ts';
import { RanchDailyLedger, RANCH_DAILY_TOTALS } from '../src/workers/modules/ranchDaily.ts';
import { readRanchDonation } from '../src/workers/modules/ranchTraining.ts';
import { buyRanchShopAnimal } from '../src/workers/modules/ranchShop.ts';
import { EMPTY_RANCH_HELP_LIMITS } from '../src/workers/modules/ranchHelp.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const uid = '80000000000000001';
const beforeMidnight = Date.UTC(2031, 1, 3, 15, 59, 30) / 1000;
const spriteDailyPaths = ['/cgi-bin/cgi_pasture_kingdoms_activity', '/cgi-bin/cgi_farm_get_virtualtools'];
const loginFriendPaths = ['/cgi-bin/cgi_farm_getFriendList', '/cgi-bin/cgi_get_Exp'];
const signinDailyPaths = ['/cgi-bin/gift/gift_info', '/cgi-bin/cgi_pasture_login_click', '/cgi-bin/cgi_pasture_signin_new',
  '/cgi-bin/cgi_pasture_month_signin_home', '/cgi-bin/query', '/cgi-bin/exchange'];
const defaults = { ...RANCH_DAILY_TOTALS, uid: '', day: '' };
const limitDefaults = { uid: '', day: '', mosquitoFull: false, poopFull: false };
const dataDir = mkdtempSync(join(tmpdir(), 'qqhelper-ranch-daily-'));
const db = openDb(dataDir);
after(() => db.close());

const delphiTime = (localTime) => (Date.parse(localTime) - Date.UTC(1899, 11, 30)) / 86_400_000;
const desktopFile = (data) => deflateSync(Buffer.from(JSON.stringify(data)));

test('导入关闭自动签到只影响牧场旧版签到与月签，敲罐仍派发', async () => {
  const account = upsertAccount('910195', '签到开关导入', 0, '', uid);
  const { worker, requests } = dailyFixture(account);
  for (const [value, closed] of [['0', true], [0, false], [null, false], ['false', true]]) {
    worker.ranch.closeLoginSign = !closed;
    Object.assign(worker.ranch, decodeDesktopPlantingSettings(desktopFile({ MCLoginSign: value })).ranchOptions);
    requests.length = 0;
    await worker.runRanchLoginSignin(() => true);
    assert.deepEqual(requests, closed ? [signinDailyPaths[0], ...signinDailyPaths.slice(-2)] : signinDailyPaths);
  }
});

test('开启智能喂罐头后登录先取工具目录，首页成功后读背包；重复初始化沿用会话', async () => {
  const account = upsertAccount('910077', '罐头登录测试', 0, '', uid);
  const { worker, requests } = dailyFixture(account, { ownPasture: { serverTime: { time: beforeMidnight }, animal: [] } });
  Object.assign(worker.ranch, decodeDesktopPlantingSettings(desktopFile({ MCUseTool: '0' })).ranchOptions);
  await worker.initializeRanchLogin();
  const path = name => new URL(MC_ACTIONS[name].url).pathname;
  assert.deepEqual(requests.slice(0, 3), ['MCTool', 'GetMyPasture', 'MCGetBag'].map(path));
  await worker.initializeRanchLogin();
  assert.equal(requests.filter(url => url === path('MCTool')).length, 1);
});

function dailyFixture(account, options = {}) {
  let ranchTime = beforeMidnight;
  let farmTime = beforeMidnight;
  let reply = {};
  const requests = [];
  const forms = [];
  const vipActs = [];
  const rewardReply = (name, fallback) => {
    const next = options.rewardReplies?.[name]?.shift() ?? { ecode: fallback };
    return next instanceof Response ? next : Response.json(next);
  };
  const session = {
    uId: account.uid, qq: account.qq, loggedIn: true, nickname: account.nickname,
    now: () => ranchTime * 1000, ranchNow: () => ranchTime * 1000, farmNow: () => farmTime * 1000,
    authMode: () => 'oauth', gtk: () => '', syncServerUnixSec() {}, async fetch(url, init) {
      const parsed = new URL(url);
      const path = parsed.pathname;
      requests.push(path);
      options.onRequest?.(path);
      forms.push(Object.fromEntries(new URLSearchParams(init.body)));
      if (path === loginFriendPaths[0]) return new Response('[]');
      if (path === loginFriendPaths[1]) return new Response('{"userFlag":{}}');
      if (path === new URL(MC_ACTIONS.GetAnimals.url).pathname) {
        return new Response(JSON.stringify(options.catalog ?? [{ cId: 31, productprice: 60, byproductprice: 7 }, { cId: 35, productprice: 10, byproductprice: 5 }]));
      }
      if (options.storage && path === new URL(MC_ACTIONS.MCGetStorage.url).pathname) {
        const storage = typeof options.storage === 'function' ? await options.storage() : options.storage;
        return new Response(JSON.stringify(storage));
      }
      if (options.yellowReward && path === '/cgi-bin/cgi_accept_gift') {
        return rewardReply('yellow', options.yellowCode ?? 0);
      }
      if (options.ownPasture && path === '/cgi-bin/cgi_enter') {
        const home = typeof options.ownPasture === 'function' ? await options.ownPasture() : options.ownPasture;
        return new Response(typeof home === 'string' ? home : JSON.stringify(home?.serverTime ? { task: { taskId: 10 }, ...home } : home));
      }
      if (path === '/cgi-bin/cgi_pasture_vip') {
        const act = parsed.searchParams.get('act');
        vipActs.push(act);
        return rewardReply(act, act === 'get' ? options.privilegeCode ?? 0 : options.giftCode ?? '0');
      }
      return reply instanceof Response ? reply : new Response(JSON.stringify(await reply));
    },
  };
  const ledger = new RanchDailyLedger(account.id, () => ({ uid: session.uId, now: ranchTime }));
  const cgi = new CgiClient(session, '', {
    ranchSessionRevision: () => worker.ranchSessionRevision,
    onRanchNativeReply: (action, result) => worker.observeRanchNativeReply(action, result),
  });
  const worker = new AccountWorker(account.id, session, cgi,
    options.gamedata ?? { animals: [{ id: 31 }, { id: 35, goldDiamond: true }],
      animal: (id) => id === 31 || id === 35 ? { goldDiamond: id === 35 } : undefined,
      fishes: () => [] }, { push() {} },
    FARM_DEFAULTS, { ...RANCH_DEFAULTS, autoBuyToyJb: false, autoBuyToyJz: false, noMcFullBag: true },
    { ...GLOBAL_DEFAULTS, loginRanch: true, enablePacing: false }, undefined, undefined, undefined, undefined, ledger,
    undefined, options.onExperience, accountExperienceLimits(account.id, () => session.uId));
  worker.lastRawEnter = { animal: [{ serial: 13, cId: 31, buyTime: 1 }, { serial: 15, cId: 35, buyTime: 2 }] };
  return {
    worker, cgi, requests, forms, vipActs, session, setRanchTime: (s) => { ranchTime = s; }, setFarmTime: (s) => { farmTime = s; },
    async send(action, data) { reply = data; return cgi.callMCOnce(action, {}); },
  };
}

test('原版牧场动作按回包和目录价格分项记账，金钻和只记日志的售价不混入金币', async () => {
  const account = upsertAccount('910001', '牧场统计测试', 0, '', uid);
  const { worker, send, requests } = dailyFixture(account);
  await send('BuyAnimal', { addExp: 5, money: 950 });
  await send('RaiseCub', { addExp: 6 });
  await send('HarvestA', [7, [13, 15]]);
  await send('HarvestP', [4, [], [[31, 2], [35, 10]]]);
  await send('HarvestHigh', { code: '+$1', exp: '9007199254741001', ecode: -18 });
  await send('HarvestHigh', { code: 4294967297, exp: 800 });
  const beforeGift = requests.length;
  assert.match((await send('MCSendGifts', { ecode: '0' })).message, /原版动作已停用/);
  assert.equal(requests.length, beforeGift);
  await send('MCBuyItem', { code: 1, addExp: 3, money: 100 });
  await send('KillMosquito', { num: 3, addExp: 3 });
  await send('ClearDejecta', { num: 1, repNum: 2 });
  await send('Post', { code: 1, addExp: 5 });
  await send('Post', { code: 0, addExp: 900 });
  await send('Steal', [[31, 3], [35, 10], [-2, 8]]);
  await send('MCAnimalDonate', { money: 19 });
  await send('SaleAnimal', { money: 4000, addExp: 20 });
  await send('MCGetStorage', [{ type: 2, cId: 31, price: 8 }, { type: 3, cId: 10031, price: 70 }]);
  await send('Steal', [[31, 2]]);
  await send('HarvestA', [0, [13]]);
  await send('BuyAnimal', { ecode: -1234, addExp: 900 });
  assert.equal(requests.filter((path) => path === new URL(MC_ACTIONS.GetAnimals.url).pathname).length, 1);
  assert.deepEqual(worker.snapshot().ranch.today, { harvestExp: 34, helpExp: 8, harvestMoney: 144, otherMoney: 116 });
});

test('赶产按完整 code 确认并以有符号低位累计帮忙经验', async () => {
  const account = upsertAccount('910090', '赶产回执', 0, '', uid);
  const { worker, send } = dailyFixture(account);
  for (const [code, exp, ecode, expected] of [
    ['"+$1"', '9007199254740995', 0, 3], ['4294967297', '7', 0, 0],
    ['1', '4294967295', 0, -1], ['0', '5', 0, 0], ['1', '2.5', -7, 2], ['1', '2', -10000, 0],
  ]) {
    const before = worker.snapshot().ranch.today.helpExp;
    await send('Post', new Response(`{"code":${code},"addExp":${exp},"ecode":${ecode}}`));
    assert.equal(worker.snapshot().ranch.today.helpExp - before, expected);
  }
});

test('牧场装饰按完整 code 记收获经验，日志中的金币不计作收入', async () => {
  const account = upsertAccount('910190', '装饰回执经验', 0, '', uid);
  const { worker, send } = dailyFixture(account);
  for (const [code, ecode, exp] of [['"+$1"', -7, 3], ['4294967297', 0, 0], ['1', -10000, 0]]) {
    const before = worker.snapshot().ranch.today;
    await send('MCBuyItem', new Response(`{"code":${code},"ecode":${ecode},"addExp":9007199254740995,"money":55}`));
    assert.deepEqual(worker.snapshot().ranch.today, { ...before, harvestExp: before.harvestExp + exp });
  }
});

test('购崽和放养的今日经验取整数低位，与训练上限的文本比较分开', async () => {
  const account = upsertAccount('910089', '幼崽经验', 0, '', uid);
  const { worker, send } = dailyFixture(account);
  for (const action of ['RaiseCub', 'BuyAnimal']) {
    for (const [token, amount] of [['0.5',0], ['1.5',2], ['2.5',2], ['9007199254740995',3], ['4294967295',-1]]) {
      const before = worker.snapshot().ranch.today.harvestExp;
      await send(action, new Response(`{"ecode":0,"addExp":${token}}`));
      assert.equal(worker.snapshot().ranch.today.harvestExp - before, amount);
    }
  }
});

test('购崽与放养按原版处理分支独立记经验，不以成交结果代替入账条件', async () => {
  const account = upsertAccount('910209', '幼崽经验处理分支', 0, '', uid);
  const { worker, cgi, session } = dailyFixture(account);
  worker.rememberOwnPasture({ user: { uId: uid, exp: 598, money: 199 }, animal: [] });
  const day = experienceDay(beforeMidnight);
  const full = () => worker.experienceLimits.isFull('ranch', day);
  const exp = () => worker.snapshot().ranch.today.harvestExp;
  const receipts = [
    { errorCode: -8, addExp: 500 },
    { errorCode: -7, ecode: -7, addExp: 3, direction: '等级不足' },
    { ecode: -7, addExp: '0' },
    { ecode: 0, addExp: 100 },
    { ecode: -11015, addExp: 100 }, [0, [], []],
    { ecode: -8, addExp: -1 },
  ];
  session.fetch = async () => Response.json(receipts.shift());
  const recovery = [];
  const result = await buyRanchShopAnimal(cgi, { id: 31, name: '动物 31', price: 200, purchaseType: 1 }, 2, 200,
    () => true, { balance: () => ({ coins: 199 }), recover: message => recovery.push([message, exp()]) });
  assert.equal(result.purchased, 0);
  assert.deepEqual(recovery.map(([, at]) => at), [0, 3]);
  assert.equal(exp(), 3);
  assert.equal(worker.snapshot().ranch.level, 2);
  assert.equal(full(), false);

  await cgi.mcRaiseCub(31, 1, uid);
  assert.equal(full(), true);
  await cgi.mcRaiseCub(99999, 1, uid);
  await cgi.mcRaiseCub(31, 1, uid);
  assert.equal(exp(), 3);
  assert.equal(full(), true);
  await cgi.mcRaiseCub(31, 1, uid);
  assert.equal(exp(), 2);
  assert.equal(full(), false);
});

test('副产品收获按回执顺序累计有符号数量，原始长整数保留经验和物种低位', async () => {
  const account = upsertAccount('910092', '副产品回执', 0, '', uid);
  const animals = parseAnimals('<root><animal id="31" house="棚" product="羊毛" u="份"/><animal id="35" house="金钻窝" product="幼崽" u="只"/></root>');
  const { worker, send } = dailyFixture(account, { gamedata: { animals, animal: id => animals.find(row => row.id === id) } });
  const logs = [];
  worker.log = (scope, message) => { if (scope === 'ranch' && message.startsWith('收获 副产品 ')) logs.push(message); };
  for (const rows of [[[31, 2], [99999, 1], [31, 3]], [[99999, 0]], [[31]], null]) {
    await send('HarvestP', [6, [], rows]);
    assert.deepEqual(worker.snapshot().ranch.today, { harvestExp: 0, helpExp: 0, harvestMoney: 0, otherMoney: 0 });
  }
  assert.deepEqual(logs, []);
  await send('HarvestP', new Response('[9007199254740995,[],[[9007199254741023,9007199254740997],["+$1f",4294967295],[35,20]]]'));
  assert.deepEqual(worker.snapshot().ranch.today, { harvestExp: 3, helpExp: 0, harvestMoney: 28, otherMoney: 0 });
  await send('HarvestP', [0, [], []]);
  await send('HarvestP', { ecode: -7 });
  assert.deepEqual(logs, ['收获 副产品 [羊毛]×5份 [羊毛]×-1份 [幼崽]×20只 经验+3 金币+28 金钻+100',
    '收获 副产品 经验+0 金币+0']);
});

test('普通捐赠按回执金币的有符号低位记账和显示，拒绝或超时时不确认续训', async () => {
  const account = upsertAccount('910088', '捐赠回执', 0, '', uid);
  const { worker, send } = dailyFixture(account, { gamedata: { animal: id => id === 31 ? { name: '测试羊' } : undefined } });
  const logs = [];
  worker.log = (scope, message) => logs.push([scope, message]);
  for (const [token, code, status, amount, confirmed] of [
    ['9007199254740993', 0, 200, 1, true], ['4294967296', 0, 200, 0, false],
    ['4294967295', 0, 200, -1, true], ['"+$10"', -7, 200, 16, true],
    ['1.5', 0, 200, 2, true], ['9', -10000, 200, 0, false], ['8', 0, 500, 0, false],
  ]) {
    const before = worker.snapshot().ranch.today.otherMoney;
    logs.length = 0;
    const reply = await send('MCAnimalDonate', new Response(`{"cId":9007199254741023,"money":${token},"ecode":${code}}`, { status }));
    assert.equal(readRanchDonation(reply), confirmed);
    assert.equal(worker.snapshot().ranch.today.otherMoney, before + amount);
    assert.deepEqual(logs.filter(([, message]) => message.startsWith('捐赠 [')), amount ? [['ranch', `捐赠 [测试羊] 金币+${amount}`]] : []);
  }
});

test('捐赠共用发送器只登记最终回包的金币', async t => {
  t.mock.timers.enable({ apis: ['setTimeout'] });
  const account = upsertAccount('910109', '捐赠重试记账', 0, '', uid);
  const { worker, cgi, session } = dailyFixture(account);
  const before = worker.snapshot().ranch.today.otherMoney;
  let attempts = 0;
  session.fetch = async () => Response.json({ cId: 31, ecode: -10000, money: ++attempts === 4 ? 7 : 99 });
  const pending = cgi.mcDonateAnimal(13, uid);
  for (let attempt = 0; attempt < 3; attempt++) {
    await new Promise(setImmediate);
    assert.equal(attempts, attempt + 1);
    assert.equal(worker.snapshot().ranch.today.otherMoney, before);
    t.mock.timers.tick(1000);
  }
  const reply = await pending;
  assert.equal(reply.attempts, 4);
  assert.equal(readRanchDonation(reply), true);
  assert.equal(worker.snapshot().ranch.today.otherMoney, before + 7);
});

test('成熟收获逐项匹配首只占栏动物，同栏重复回执分别计价，经验只计一次', async () => {
  const account = upsertAccount('910081', '重复收获栏位', 0, '', uid);
  const animals = [{ id: 31, name: '绵羊' }, { id: 35, name: '金钻羊', goldDiamond: true }, { id: 36, name: '绵羊' }];
  const { worker, send } = dailyFixture(account, { gamedata: { animals, animal: id => animals.find(a => a.id === id) },
    catalog: [{ cId: 31, productprice: 60 }, { cId: 35, productprice: 10 }, { cId: 36, productprice: 70 }] });
  const logs = [];
  worker.log = (_, message) => logs.push(message);
  worker.lastRawEnter = { animal: [
    { serial: 13, cId: 35 }, { serial: 13, cId: 35, buyTime: 0 },
    { serial: '+$10d', cId: '4294967327', buyTime: -1 }, { serial: 13, cId: 35, buyTime: 2 },
    { serial: 14, cId: 35, buyTime: 1 }, { serial: 15, cId: 36, buyTime: 1 },
  ] };
  await send('HarvestA', new Response('[9007199254740999,[9007199254741005,14,"+$d",15]]'));
  assert.deepEqual(worker.snapshot().ranch.today, { harvestExp: 7, helpExp: 0, harvestMoney: 190, otherMoney: 0 });
  assert.deepEqual(logs.filter(message => message.startsWith('收获 动物 ')), ['收获 动物 [绵羊]×3 [金钻羊]×1 经验+7 金币+190 金钻+10']);
});

test('牧场清理从异常业务回包读取实际奖励并计入今日收益', async () => {
  const account = upsertAccount('910013', '牧场清理回包', 0, '', uid);
  const { worker, send } = dailyFixture(account);
  const mosquito = await send('KillMosquito', { ecode: -7, num: 1, addExp: 5 });
  const poop = await send('ClearDejecta', { ecode: -7, num: 1, repNum: 2 });
  assert.equal(mosquito.ok, false);
  assert.equal(poop.ok, false);
  await send('KillMosquito', { ecode: -7, num: 1 });
  await send('ClearDejecta', { ecode: -7 });
  assert.deepEqual(worker.snapshot().ranch.today, { harvestExp: 0, helpExp: 5, harvestMoney: 0, otherMoney: 60 });
});

test('清理回执的原始长整数进入今日帮忙收益，便便金币取乘积的有符号低位', async () => {
  const account = upsertAccount('910091', '清理收益位宽', 0, '', uid);
  const { worker, send } = dailyFixture(account);
  await send('KillMosquito', new Response('{"num":2,"addExp":9007199254740995}'));
  await send('ClearDejecta', new Response('{"num":1,"repNum":9007199254740994}'));
  assert.deepEqual(worker.snapshot().ranch.today, { harvestExp: 0, helpExp: 3, harvestMoney: 0, otherMoney: 60 });
  await send('ClearDejecta', { num: 1, repNum: 143165576 });
  assert.equal(worker.snapshot().ranch.today.otherMoney, 44);
});

test('收获回执含未知栏位时整笔不记入今日收益，后续完整回执独立处理', async () => {
  const account = upsertAccount('910082', '收获回执缺栏', 0, '', uid);
  const { worker, send } = dailyFixture(account);
  const logs = [];
  worker.log = (_, message) => logs.push(message);
  for (const serials of [[13, 99, 13], [269, 13], [13, 99]]) {
    await send('HarvestA', [7, serials]);
    assert.deepEqual(worker.snapshot().ranch.today, { harvestExp: 0, helpExp: 0, harvestMoney: 0, otherMoney: 0 });
  }
  assert.deepEqual(logs.filter(message => message.startsWith('收获 动物 ')), []);
  await send('HarvestA', [7, [13, 13]]);
  assert.deepEqual(worker.snapshot().ranch.today, { harvestExp: 7, helpExp: 0, harvestMoney: 120, otherMoney: 0 });
});

test('重复栏号首条已占栏记录缺物种时，后条同栏记录不能替代它计价', async () => {
  const account = upsertAccount('910083', '重复栏号缺物种', 0, '', uid);
  const { worker, send } = dailyFixture(account);
  const animals = worker.lastRawEnter.animal;
  const first = { serial: 13, buyTime: 2, cId: 0 };
  animals.unshift(first);
  for (const cId of [0, 99999]) {
    first.cId = cId;
    await send('HarvestA', [7, [15, 13]]);
    assert.equal(worker.snapshot().ranch.today.harvestExp, 0);
    assert.equal(worker.snapshot().ranch.today.harvestMoney, 0);
  }
  first.buyTime = 0;
  await send('HarvestA', [7, [13]]);
  assert.equal(worker.snapshot().ranch.today.harvestMoney, 60);
});

test('牧场原生回包即时跨等级，同时保持钱包和今日收益分开', async () => {
  const published = [];
  const account = upsertAccount('910006', '牧场实时等级', 0, '', uid);
  const { worker, send, requests } = dailyFixture(account, { onExperience: (level, progress) => published.push([level, pastExperience(progress)]) });
  const state = () => worker.snapshot().ranch;
  worker.rememberOwnPasture({ user: { uId: uid, exp: 598, money: 700 }, animal: [{ serial: 13, cId: 31, buyTime: 1 }] });
  assert.deepEqual([state().level, pastExperience(state().experience)], [1, [398, 400]]);
  await send('HarvestA', [3, [13]]);
  assert.deepEqual([state().level, pastExperience(state().experience), state().money], [2, [1, 600], 700]);
  await send('Post', { code: 1, addExp: 2 });
  await send('Post', { code: 0, addExp: 100 });
  await send('BuyAnimal', { errorCode: -5, addExp: 100 });
  await send('MCAnimalDonate', { money: 50 });
  assert.deepEqual(published, [[1, [398, 400]], [2, [1, 600]], [2, [3, 600]]]);
  assert.deepEqual(state().today, { harvestExp: 3, helpExp: 2, harvestMoney: 60, otherMoney: 50 });
  assert.equal(state().money, 700);
  assert.equal(requests.includes(new URL(MC_ACTIONS.GetMyPasture.url).pathname), false);
});

function pastExperience({ current, target }) {
  return [current, target];
}

test('与已确认经验增量交错返回的旧首页不会回退等级，后续首页仍可校准余额和经验', async () => {
  const account = upsertAccount('910007', '牧场首页回读版本', 0, '', uid);
  let resolveHome;
  let signalEnter;
  const started = new Promise(resolve => { signalEnter = resolve; });
  const delayed = new Promise(resolve => { resolveHome = resolve; });
  const home = (exp, money) => ({ user: { uId: uid, exp, money }, animal: [] });
  let next = delayed;
  const { worker, send } = dailyFixture(account, { ownPasture: async () => { signalEnter(); return next; } });
  worker.rememberOwnPasture(home(198, 1000));
  const stale = worker.refreshRanchData(true, true);
  await started;
  await send('RaiseCub', { ecode: 0, addExp: 5 });
  resolveHome(home(198, 900));
  assert.equal(await stale, true);
  assert.deepEqual(pastExperience(worker.snapshot().ranch.experience), [3, 400]);
  assert.equal(worker.snapshot().ranch.money, 1000);
  next = home(205, 940);
  assert.equal(await worker.refreshRanchData(true, true), true);
  assert.deepEqual(pastExperience(worker.snapshot().ranch.experience), [5, 400]);
  assert.equal(worker.snapshot().ranch.money, 940);
});

test('重新授权后，前一授权中未完成的回复不写入经验进度或今日统计', { timeout: 2500 }, async () => {
  const account = upsertAccount('910008', '牧场授权切换', 0, '', uid);
  let signalRequest;
  const started = new Promise(resolve => { signalRequest = resolve; });
  const { worker, send } = dailyFixture(account, { onRequest: signalRequest });
  const home = (exp) => ({ user: { uId: uid, exp }, animal: [] });
  worker.rememberOwnPasture(home(190));
  let deliver;
  const response = new Promise(resolve => { deliver = resolve; });
  const old = send('RaiseCub', response);
  await started;
  worker.clearRanchSession();
  worker.rememberOwnPasture(home(212));
  deliver({ ecode: 0, addExp: 20 });
  await old;
  assert.deepEqual(pastExperience(worker.snapshot().ranch.experience), [12, 400]);
  assert.deepEqual(worker.snapshot().ranch.today, RANCH_DAILY_TOTALS);
});

test('等待自动训练时导入今日刷满，下一拍停止，其他经验写入保留该标志', async () => {
  const account = upsertAccount('910193', '运行中导入训练上限', 0, '', uid);
  const { worker, requests } = dailyFixture(account);
  worker.workGate = () => () => true;
  worker.canWork = () => true;
  worker.ranch.autoFreshExp = true;
  worker.lastRawEnter.user = { uId: uid, exp: 1200 };
  const day = experienceDay(beforeMidnight);
  await worker.checkRanchTrainingClock(0);
  assert.equal(worker.ranchAutoTrainingBusy(), true);
  const desktop = { domain: 'ranch', day, totals: RANCH_DAILY_TOTALS, limits: { ranch: true } };
  const otherWriter = accountExperienceLimits(account.id, () => uid);
  assert.equal(otherWriter.isFull('ordinaryFarm', day), false);
  assert.equal(importDesktopDaily(account.id, desktop, beforeMidnight).limitsImported, true);
  assert.equal(worker.ranchAutoTrainingBusy(), false);
  otherWriter.set('ordinaryFarm', day, true);
  await worker.checkRanchTrainingClock(1000);
  assert.deepEqual(requests, []);
  assert.equal(worker.ranchAutoTrainingBusy(), false);
  assert.equal(loadOptions(account.id, 'nativeExperienceLimits', EMPTY_EXPERIENCE_LIMITS).ranch, day);
  assert.equal((await worker.executePopupAction('重置经验上限检测开关', 'ranch')).ok, true);
  assert.equal(importDesktopDaily(account.id, desktop, beforeMidnight).limitsImported, false);
  await worker.checkRanchTrainingClock(2000);
  assert.equal(worker.ranchAutoTrainingBusy(), true);
  assert.equal(worker.experienceLimits.isFull('ordinaryFarm', day), true);
});

test('自动训练回读首页时导入今日刷满，保留目标动物', async () => {
  const account = upsertAccount('910194', '回读中导入训练上限', 0, '', uid);
  const { worker, requests } = dailyFixture(account);
  worker.workGate = () => () => true;
  worker.canWork = () => true;
  worker.ranch.autoFreshExp = true;
  worker.lastRawEnter.user = { uId: uid, exp: 1200 };
  const daily = decodeDesktopDaily(desktopFile({ 'MCToday.FreshExp': false,
    MCToday: { Time: delphiTime('2031-02-03T23:59:30Z'), FreshExp: '0' } }), 'ranch');
  let reads = 0;
  worker.refreshRanchData = async () => {
    reads++;
    importDesktopDaily(account.id, daily, beforeMidnight);
    return true;
  };
  await worker.checkRanchTrainingClock(0);
  await worker.checkRanchTrainingClock(1000);
  assert.equal(reads, 1);
  assert.deepEqual(requests, []);
  assert.equal(worker.ranchAutoTrainingBusy(), false);
});

test('状态栏重置保留牧场今日统计，同日恢复并按牧场服务端北京时间换日', async () => {
  const account = upsertAccount('920001', '牧场重置测试', 0, '', uid);
  const first = dailyFixture(account);
  const day = experienceDay(beforeMidnight);
  saveOptions(account.id, 'ranchHelpLimits', { uid, day, mosquitoFull: true, poopFull: true });
  await first.send('HarvestP', [4, [], [[31, 2]]]);
  await first.send('Post', { code: 1, addExp: 5 });
  const today = { harvestExp: 4, harvestMoney: 14, helpExp: 5, otherMoney: 0 };
  const restarted = dailyFixture(account);
  assert.deepEqual(restarted.worker.snapshot().ranch.today, today);
  const desktop = { domain: 'ranch', day, totals: today, limits: { ranch: true } };
  assert.deepEqual(importDesktopDaily(account.id, desktop, beforeMidnight), { statsImported: false, limitsImported: true, helpLimitsImported: false, tributeCountImported: false });
  saveOptions(account.id, 'nativeExperienceLimits', {
    ...loadOptions(account.id, 'nativeExperienceLimits', EMPTY_EXPERIENCE_LIMITS), ordinaryFarm: day,
  });
  const reset = await restarted.worker.executePopupAction('重置经验上限检测开关', 'ranch');
  assert.equal(reset.ok, true);
  assert.deepEqual(restarted.requests, []);
  assert.deepEqual(restarted.worker.snapshot().ranch.today, today);
  assert.deepEqual(loadOptions(account.id, 'ranchHelpLimits', limitDefaults), { uid, day, mosquitoFull: false, poopFull: false });
  assert.deepEqual(importDesktopDaily(account.id, desktop, beforeMidnight), { statsImported: false, limitsImported: false, helpLimitsImported: false, tributeCountImported: false });
  assert.deepEqual(loadOptions(account.id, 'nativeExperienceLimits', EMPTY_EXPERIENCE_LIMITS), {
    uid, ordinaryFarm: day, timeFarm: '', ranch: '', farmHelper: '', observedDays: { ranch: day },
  });

  restarted.setRanchTime(beforeMidnight + 60);
  assert.deepEqual(restarted.worker.snapshot().ranch.today, RANCH_DAILY_TOTALS);
  await restarted.send('KillMosquito', { num: 1, addExp: 2 });
  assert.deepEqual(loadOptions(account.id, 'ranchDaily', defaults), {
    ...RANCH_DAILY_TOTALS, helpExp: 2, uid, day: experienceDay(beforeMidnight + 60),
  });
});

test('牧场今日统计导入原始 64 位值，收获后精确跨界并可由新工作器恢复', async () => {
  const account = upsertAccount('940187', '牧场累计值位宽', 0, '', uid);
  const time = delphiTime('2031-02-03T23:59:30Z');
  const raw = `{"MCToday":{"Time":${time},"HExp":9223372036854775807,"Money":-9007199254740992},"MCToday.HMoney":9007199254740993}`;
  const daily = decodeDesktopDaily(deflateSync(Buffer.from(raw)), 'ranch');
  importDesktopDaily(account.id, daily, beforeMidnight);
  const { worker, send } = dailyFixture(account);
  assert.deepEqual(worker.snapshot().ranch.today.exact, {
    harvestExp: '9223372036854775807', harvestMoney: '9007199254740993', otherMoney: '-9007199254740992',
  });
  await send('HarvestA', [1, [13]]);
  await send('MCAnimalDonate', { money: 1 });
  const restored = dailyFixture(account).worker.snapshot().ranch.today;
  assert.deepEqual(restored.exact, { harvestExp: '-9223372036854775808', harvestMoney: '9007199254741053' });
  assert.equal(restored.otherMoney, -9007199254740991);
});

test('原版牧场统计从 temp.dat 的 Delphi 游戏日期和四项指标读取，主文件损坏时按 QQ 找临时副本', () => {
  const data = { Time: delphiTime('2031-02-03T23:59:40Z'), HExp: 4, Exp: 5, HMoney: 8_000_000_001, Money: 20 };
  const output = { domain: 'ranch', day: '2031-02-03', totals: { harvestExp: 4, helpExp: 5, harvestMoney: 8_000_000_001, otherMoney: 20 } };
  assert.deepEqual(decodeDesktopDaily(desktopFile({ MCToday: data }), 'ranch'), output);
  const flat = Object.fromEntries(Object.entries(data).map(([key, value]) => [`MCToday.${key}`, value]));
  assert.deepEqual(decodeDesktopDaily(desktopFile(flat), 'ranch'), output);
  assert.equal(decodeDesktopDaily(desktopFile({ MCToday: { Time: 0 } }), 'ranch'), undefined);
  const mixed = { 'MCToday.Time': 0, 'MCToday.FreshExp': false, 'MCToday.Money': 71,
    MCToday: { ...data, FreshExp: '0', HExp: 1.5, Exp: 2.5, HMoney: '-$10', Money: null } };
  assert.deepEqual(decodeDesktopDaily(desktopFile(mixed), 'ranch'), {
    domain: 'ranch', day: output.day, limits: { ranch: true },
    totals: { harvestExp: 2, helpExp: 2, harvestMoney: -16, otherMoney: 0 },
  });
  mixed.MCToday.FreshExp = null;
  mixed['MCToday.FreshExp'] = true;
  assert.deepEqual(decodeDesktopDaily(desktopFile(mixed), 'ranch').limits, { ranch: false });
  assert.throws(() => decodeDesktopDaily(desktopFile({ MCToday: { Time: -5 } }), 'ranch'), /游戏日期无效/);
  const root = mkdtempSync(join(tmpdir(), 'qqhelper-ranch-desktop-'));
  const accountDir = join(root, '910009');
  mkdirSync(accountDir);
  writeFileSync(join(accountDir, 'temp.dat'), 'invalid zlib');
  writeFileSync(join(accountDir, 'temp.dat.tmp'), desktopFile(flat));
  assert.deepEqual(discoverDesktopDaily(root, '910009', 'ranch'), { source: join(accountDir, 'temp.dat.tmp'), daily: output });
  assert.equal(discoverDesktopDaily(root, '910019', 'ranch'), undefined);
  assert.throws(() => discoverDesktopDaily(root, '../910009', 'ranch'), /数字 QQ 号/);
});

test('跨日后已运行的工作器显示当天导入额，下一笔回包从导入额累计', async () => {
  const account = upsertAccount('920086', '换日后导入', 0, '', uid);
  const running = dailyFixture(account);
  const nextDay = beforeMidnight + 60;
  const engine = running.worker.ranchEngine;
  const friend = { uid: '80000000000000023', qq: 120, ranchLevel: 2 };
  const help = running.worker.ranchFriendWorkContext(uid, () => true);
  help.friends = [friend];
  help.ranch = { ...help.ranch, friendHelp: true };
  const allowed = () => {
    engine.activeFriendCount(help);
    const { mosquitoes, dejecta } = engine.friendWorkOptions(help, friend);
    return [mosquitoes, dejecta];
  };
  saveOptions(account.id, 'ranchHelpLimits', { uid, day: experienceDay(beforeMidnight), mosquitoFull: true, poopFull: false });
  assert.deepEqual(allowed(), [false, true]);
  await running.send('Post', { code: 1, addExp: 11 });
  running.setRanchTime(nextDay);
  assert.deepEqual(running.worker.snapshot().ranch.today, RANCH_DAILY_TOTALS);
  const totals = { harvestExp: 3, helpExp: 7, harvestMoney: 25, otherMoney: 40 };
  assert.deepEqual(allowed(), [true, true]);
  const imported = importDesktopDaily(account.id, { domain: 'ranch', day: experienceDay(nextDay), totals,
    helpLimits: { mosquitoFull: false, poopFull: true } }, nextDay);
  assert.equal(imported.statsImported, true);
  assert.equal(imported.helpLimitsImported, true);
  assert.deepEqual(allowed(), [true, false]);
  assert.deepEqual(running.worker.snapshot().ranch.today, totals);
  await running.send('Post', { code: 1, addExp: 2 });
  const restart = dailyFixture(account);
  restart.setRanchTime(nextDay);
  assert.deepEqual(restart.worker.snapshot().ranch.today, { ...totals, helpExp: 9 });
});

test('原版当日牧场快照用于现有账号和首次注册，继续累计并保留网页同日结果', async () => {
  const day = experienceDay(beforeMidnight);
  const totals = { harvestExp: 4, helpExp: 5, harvestMoney: 10, otherMoney: 20 };
  const desktop = { domain: 'ranch', day, totals };
  const existing = upsertAccount('910014', '原版牧场迁移', 0, '', uid);
  assert.throws(() => importDesktopDaily(existing.id, desktop, beforeMidnight + 60), /当天的快照/);
  assert.deepEqual(importDesktopDaily(existing.id, desktop, beforeMidnight), { statsImported: true, limitsImported: false, helpLimitsImported: false, tributeCountImported: false });
  const imported = dailyFixture(existing);
  await imported.send('Post', { code: 1, addExp: 3 });
  assert.deepEqual(importDesktopDaily(existing.id, desktop, beforeMidnight), { statsImported: false, limitsImported: false, helpLimitsImported: false, tributeCountImported: false });
  assert.deepEqual(loadOptions(existing.id, 'ranchDaily', defaults), { ...totals, day, uid, helpExp: 8 });
  imported.setRanchTime(beforeMidnight + 60);
  assert.deepEqual(imported.worker.snapshot().ranch.today, RANCH_DAILY_TOTALS);

  const enrolled = upsertAccount('910015', '首次迁移', 0, '', uid, '', undefined, [desktop]);
  upsertAccount(enrolled.qq, '同日重登', 0, '', uid, '', undefined, [{ ...desktop, totals: { ...totals, helpExp: 200 } }]);
  assert.deepEqual(loadOptions(enrolled.id, 'ranchDaily', defaults), { ...totals, day, uid });
});

test('牧场统计导入命令只读取指定账号的原版文件并保留同日数据', () => {
  const root = mkdtempSync(join(tmpdir(), 'qqhelper-ranch-cli-'));
  const account = upsertAccount('910016', '命令导入', 0, '', uid);
  const day = experienceDay(Date.now() / 1000);
  mkdirSync(join(root, account.qq));
  writeFileSync(join(root, account.qq, 'temp.dat'), desktopFile({ 'MCToday.Time': delphiTime(`${day}T01:00:00Z`), 'MCToday.Money': 57 }));
  writeFileSync(join(root, account.qq, 'setting.dat'), desktopFile({ TodayMCExpFull: 'false', TodayLuckFull: 0 }));
  const run = () => spawnSync(process.execPath, ['--import', 'tsx', 'src/importDesktopCache.ts', '--ranch-today',
    '--account', account.qq, '--desktop-root', root, '--data-dir', dataDir],
  { cwd: fileURLToPath(new URL('../', import.meta.url)), encoding: 'utf8' });
  const first = run();
  assert.equal(first.status, 0, first.stderr);
  assert.match(first.stdout, /导入 .*的四项牧场统计/);
  assert.match(first.stdout, /恢复牧场当日打蚊和收便便的限额检测状态/);
  assert.deepEqual(loadOptions(account.id, 'ranchDaily', defaults), { ...defaults, uid, day, otherMoney: 57 });
  assert.deepEqual(loadOptions(account.id, 'ranchHelpLimits', EMPTY_RANCH_HELP_LIMITS), { uid, day, mosquitoFull: true, poopFull: false });
  const repeated = run();
  assert.equal(repeated.status, 0, repeated.stderr);
  assert.match(repeated.stdout, /已保留该账号/);
});

test('原版牧场帮忙标记与同 QQ 的游戏日配对，手动复位后保留网页状态', async () => {
  const root = mkdtempSync(join(tmpdir(), 'qqhelper-ranch-help-desktop-'));
  const day = experienceDay(beforeMidnight);
  const account = upsertAccount('910018', '原版帮忙上限', 0, '', uid);
  const source = join(root, account.qq);
  mkdirSync(source);
  const temp = join(source, 'temp.dat');
  writeFileSync(temp, desktopFile({ MCToday: { Time: delphiTime(`${day}T01:00:00Z`), HExp: 57 } }));
  writeFileSync(join(source, 'setting.dat'), 'invalid zlib');
  writeFileSync(join(source, 'setting.dat.bak'), desktopFile({ TodayMCExpFull: null, TodayLuckFull: '0' }));
  const restored = discoverDesktopDaily(root, account.qq, 'ranch');
  assert.deepEqual(restored.daily.helpLimits, { mosquitoFull: false, poopFull: true });
  assert.equal(discoverDesktopDaily(root, account.qq, 'farm'), undefined);
  assert.throws(() => importDesktopDaily(account.id, restored.daily, beforeMidnight + 60), /当天的快照/);
  assert.deepEqual(loadOptions(account.id, 'ranchHelpLimits', EMPTY_RANCH_HELP_LIMITS), EMPTY_RANCH_HELP_LIMITS);

  const dayData = { ...defaults, uid, day, harvestExp: 31 };
  saveOptions(account.id, 'ranchDaily', dayData);
  assert.deepEqual(importDesktopDaily(account.id, restored.daily, beforeMidnight), { statsImported: false, limitsImported: false, helpLimitsImported: true, tributeCountImported: false });
  assert.deepEqual(loadOptions(account.id, 'ranchDaily', defaults), dayData);
  const { worker } = dailyFixture(account);
  assert.equal((await worker.executePopupAction('重置经验上限检测开关', 'ranch')).ok, true);
  assert.deepEqual(importDesktopDaily(account.id, restored.daily, beforeMidnight), { statsImported: false, limitsImported: false, helpLimitsImported: false, tributeCountImported: false });
  assert.deepEqual(loadOptions(account.id, 'ranchHelpLimits', EMPTY_RANCH_HELP_LIMITS), { uid, day, mosquitoFull: false, poopFull: false });
});

test('目录缺少成品价格时从仓库补读一次，后续回包使用已知价格', async () => {
  const account = upsertAccount('940001', '牧场售价读取测试', 0, '', uid);
  const { worker, send, requests } = dailyFixture(account, {
    catalog: [{ cId: 31, byproductprice: 7 }], storage: [{ type: 3, cId: 10031, price: 63 }],
  });
  await send('HarvestA', [4, [13]]);
  await send('HarvestA', [2, [13]]);
  assert.deepEqual(worker.snapshot().ranch.today, { ...RANCH_DAILY_TOTALS, harvestExp: 6, harvestMoney: 126 });
  assert.equal(requests.filter((path) => path === new URL(MC_ACTIONS.GetAnimals.url).pathname).length, 1);
  assert.equal(requests.filter((path) => path === new URL(MC_ACTIONS.MCGetStorage.url).pathname).length, 1);
});

test('未知行之前的零价行逐项读仓库，后续行不读，整笔收益不入账', async () => {
  for (const [action, accountQq, badFirst, badMiddle] of [
    ['HarvestA', '940185', [5, [99, 13]], [5, [13, 13, 99, 13]]],
    ['HarvestP', '940186', [5, [], [[99, 1], [31, 1]]], [5, [], [[31, 1], [31, 2], [99, 1], [31, 3]]]],
  ]) {
    const account = upsertAccount(accountQq, '计价中途缺项', 0, '', uid);
    const { worker, send, requests } = dailyFixture(account, {
      catalog: [{ cId: 31, productprice: 0, byproductprice: 0 }], storage: [],
    });
    const storage = new URL(MC_ACTIONS.MCGetStorage.url).pathname;
    await send(action, badFirst);
    assert.equal(requests.filter(path => path === storage).length, 0);
    await send(action, badMiddle);
    assert.equal(requests.filter(path => path === storage).length, 2);
    assert.deepEqual(worker.snapshot().ranch.today, RANCH_DAILY_TOTALS);
  }
});

test('物种目录取首个相同编号，服务器报价和仓库逐行覆盖，零库存也更新售价', async () => {
  const data = new GameData();
  data.animals = parseAnimals('<animals><animal id="31" name="首只" house="窝"/><animal id="32" name="次只" house="棚"><nextTime value="10,20"/></animal><animal id="31" name="同编号" house="金钻棚"/></animals>');
  data.rebuildIndexes();
  assert.equal(data.animal(31).name, '首只');
  assert.deepEqual(data.animals.map(row => [row.id, row.nextTimes]), [[31, undefined], [32, [10, 20]], [31, undefined]]);
  const account = upsertAccount('940083', '目录与仓库重复报价', 0, '', uid);
  const { worker, send } = dailyFixture(account, { catalog: [
    { cId: 31, productprice: 60, byproductprice: 7 }, { cId: 31, productprice: 900, byproductprice: 80 },
  ] });
  await send('HarvestA', [0, [13]]);
  await send('Steal', [[31, 1]]);
  await send('MCGetStorage', [{ type: 3, cId: 10031, price: 61 }, { type: 2, cId: 31, price: 9 },
    { type: 3, cId: 10031, price: 62, amount: 0 }, { type: 8, cId: 31, price: 700 }]);
  await worker.observeRanchNativeReply('GetAnimals', { ok: true, data: [{ cId: 31, productprice: 999, byproductprice: 999 }] });
  await send('HarvestA', [0, [13]]);
  await send('Steal', [[31, 1]]);
  assert.deepEqual(worker.snapshot().ranch.today, { ...RANCH_DAILY_TOTALS, harvestMoney: 962, otherMoney: 89 });
});

test('排序后查到另一条同编号物种时，收获从仓库取得该记录售价', async () => {
  const gamedata = new GameData();
  gamedata.animals = parseAnimals('<animals><animal id="31" name="先报价" cLevel="1" house="窝"/><animal id="31" name="先查到" cLevel="12" house="窝"/></animals>');
  gamedata.rebuildIndexes();
  assert.equal(gamedata.animal(31).name, '先查到');
  const account = upsertAccount('940084', '物种分行报价', 0, '', uid);
  const { worker, send, requests } = dailyFixture(account, { gamedata, catalog: [{ cId: 31, productprice: 900 }],
    storage: [{ type: 3, cId: 10031, price: 63 }] });
  await send('HarvestA', [0, [13]]);
  assert.equal(worker.snapshot().ranch.today.harvestMoney, 63);
  assert.equal(requests.filter(url => url === new URL(MC_ACTIONS.MCGetStorage.url).pathname).length, 1);
});

test('成熟回执遇到金钻零价仍逐行查仓库，每行只采用当时的价格', async () => {
  const account = upsertAccount('940082', '牧场逐项补价', 0, '', uid);
  const { worker, send, requests } = dailyFixture(account, {
    catalog: [{ cId: 31, productprice: 60 }, { cId: 35, productprice: 0 }],
    storage: [{ type: 3, cId: 10031, price: 90 }],
  });
  await send('HarvestA', [7, [13, 15, 15, 13]]);
  assert.equal(requests.filter(path => path === new URL(MC_ACTIONS.MCGetStorage.url).pathname).length, 2);
  assert.deepEqual(worker.snapshot().ranch.today, { ...RANCH_DAILY_TOTALS, harvestExp: 7, harvestMoney: 150 });
});

test('成品和副产品价格按有符号低 32 位逐行计价，今日累计保留高位', async () => {
  const account = upsertAccount('940086', '仓库售价位宽', 0, '', uid);
  const { worker, send } = dailyFixture(account, { catalog: [{ cId: 31, productprice: 2147483647 }] });
  await send('HarvestA', [0, [13]]);
  await send('HarvestA', [0, [13]]);
  await send('HarvestA', [0, [13, 13]]);
  await send('MCGetStorage', [{ type: 3, cId: 10031, price: '4294967294' }, { type: 2, cId: 31, price: '2147483648' }]);
  await send('HarvestA', [0, [13]]);
  const receipt = await send('Steal', [[31, 2], [-1, '已取'], [31, 1]]);
  assert.deepEqual(receipt.ranchStealAmounts, [0, -2147483648]);
  assert.deepEqual(worker.snapshot().ranch.today, { ...RANCH_DAILY_TOTALS, harvestMoney: 4294967290, otherMoney: -2147483648 });
  await send('MCGetStorage', [{ type: 2, cId: 31, price: 9 }]);
  const adjustment = await send('Steal', [[31, 4294967295], [-2, '已取'], [31, 0]]);
  assert.deepEqual(adjustment.ranchStealAmounts, [-9, 0]);
  assert.equal(worker.snapshot().ranch.today.otherMoney, -2147483657);
});

test('新授权可独立向仓库补价，旧授权迟到的成品售价和收获收益不串入新授权', { timeout: 5000 }, async () => {
  const account = upsertAccount('940085', '跨授权仓库报价', 0, '', uid);
  const arrived = Promise.withResolvers();
  const oldStorage = Promise.withResolvers();
  let reads = 0;
  const { worker, send } = dailyFixture(account, {
    catalog: [{ cId: 31, productprice: 0 }],
    storage: async () => {
      if (++reads === 1) { arrived.resolve(); return oldStorage.promise; }
      return [{ type: 3, cId: 10031, price: 63 }];
    },
  });
  const home = exp => ({ user: { uId: uid, exp }, animal: [{ serial: 13, cId: 31, buyTime: 1 }] });
  worker.rememberOwnPasture(home(198));
  const first = send('HarvestA', [7, [13]]);
  try {
    await arrived.promise;
    assert.deepEqual(pastExperience(worker.snapshot().ranch.experience), [198, 200]);
    worker.clearRanchSession();
    worker.rememberOwnPasture(home(210));
    await send('HarvestA', [2, [13]]);
    assert.equal(reads, 2);
  } finally {
    oldStorage.resolve([{ type: 3, cId: 10031, price: 900 }]);
    await first;
  }
  await send('HarvestA', [1, [13]]);
  assert.equal(reads, 2);
  assert.deepEqual(pastExperience(worker.snapshot().ranch.experience), [13, 400]);
  assert.deepEqual(worker.snapshot().ranch.today, { ...RANCH_DAILY_TOTALS, harvestExp: 3, harvestMoney: 126 });
});

test('收获等待仓库补价期间导入当日统计，依照最新底数记一笔', { timeout: 5000 }, async () => {
  const account = upsertAccount('940088', '计价时导入', 0, '', uid);
  const started = Promise.withResolvers();
  const price = Promise.withResolvers();
  const { worker, send } = dailyFixture(account, {
    catalog: [{ cId: 31, productprice: 0 }],
    storage: () => { started.resolve(); return price.promise; },
  });
  const home = exp => ({ user: { uId: uid, exp }, animal: [{ serial: 13, cId: 31, buyTime: 1 }] });
  worker.rememberOwnPasture(home(198));
  const harvest = send('HarvestA', [4, [13]]);
  try {
    await started.promise;
    assert.deepEqual(pastExperience(worker.snapshot().ranch.experience), [198, 200]);
    worker.rememberOwnPasture(home(202));
    const totals = { ...RANCH_DAILY_TOTALS, harvestExp: 5, harvestMoney: 90 };
    assert.equal(importDesktopDaily(account.id, { domain: 'ranch', day: experienceDay(beforeMidnight), totals },
      beforeMidnight).statsImported, true);
  } finally {
    price.resolve([{ type: 3, cId: 10031, price: 63 }]);
    await harvest;
  }
  assert.deepEqual(pastExperience(worker.snapshot().ranch.experience), [2, 400]);
  assert.deepEqual(worker.snapshot().ranch.today, { ...RANCH_DAILY_TOTALS, harvestExp: 9, harvestMoney: 153 });
});

test('凌晨重置检测由农场服务器小时和 QQ 尾号决定，同小时重复计时不再次清除', async () => {
  const account = upsertAccount('930001', '牧场凌晨测试', 0, '', uid);
  const { worker, setFarmTime, requests } = dailyFixture(account);
  const day = experienceDay(beforeMidnight);
  saveOptions(account.id, 'ranchDaily', { ...defaults, uid, day, helpExp: 9 });
  const full = { uid, day, mosquitoFull: true, poopFull: true };
  saveOptions(account.id, 'ranchHelpLimits', full);
  setFarmTime(Date.UTC(2031, 1, 3, 17, 30) / 1000);
  await worker.checkRanchEarlyReset(100);
  assert.deepEqual(loadOptions(account.id, 'ranchHelpLimits', limitDefaults), full);
  setFarmTime(Date.UTC(2031, 1, 3, 18, 30) / 1000);
  await worker.checkRanchEarlyReset(200);
  assert.deepEqual(loadOptions(account.id, 'ranchHelpLimits', limitDefaults), { ...full, mosquitoFull: false, poopFull: false });
  saveOptions(account.id, 'ranchHelpLimits', full);
  await worker.checkRanchEarlyReset(300);
  assert.deepEqual(loadOptions(account.id, 'ranchHelpLimits', limitDefaults), full);
  assert.deepEqual(worker.snapshot().ranch.today, { ...RANCH_DAILY_TOTALS, helpExp: 9 });
  assert.deepEqual(requests, []);
});

test('凌晨分时按黄钻资格发送原版奖励表单，旧好友礼物手动入口无请求', async () => {
  const account = upsertAccount('950001', '牧场黄钻奖励测试', 0, '', uid);
  const active = dailyFixture(account, { yellowReward: true });
  const noYellow = dailyFixture(account, { yellowReward: true });
  const inactive = dailyFixture(account, { yellowReward: true });
  const opening = Date.UTC(2031, 1, 3, 18, 30) / 1000;
  for (const [i, fixture] of [active, noYellow, inactive].entries()) {
    fixture.setFarmTime(opening);
    fixture.worker.rememberOwnPasture({ serverTime: { time: beforeMidnight }, user: { yellowstatus: i === 1 ? 0 : '2' } });
    fixture.worker.status.state = 'working';
    fixture.worker.manualWork.ranch = i !== 2;
    fixture.worker.workPhase.ranch = { state: 'working', revision: 1 };
    await fixture.worker.checkRanchEarlyReset(200);
    await fixture.worker.checkRanchEarlyReset(300);
  }
  assert.deepEqual(active.requests, ['/cgi-bin/cgi_accept_gift', ...signinDailyPaths, ...spriteDailyPaths]);
  const { farmTime, ...fields } = active.forms[0];
  assert.ok(farmTime);
  assert.deepEqual(fields, { uIdx: uid, appid: '358' });
  assert.equal(active.worker.snapshot().lastAction, '领取牧场黄钻每日奖励');
  assert.deepEqual(noYellow.requests, [...signinDailyPaths, ...spriteDailyPaths]);
  assert.deepEqual(inactive.requests, active.requests);
  for (const channel of ['farm', 'ranch']) {
    const result = await active.worker.executePopupAction('领取免费礼物', channel, { idList: '12_13' });
    assert.equal(result.ok, false);
  }
  assert.deepEqual(active.requests, ['/cgi-bin/cgi_accept_gift', ...signinDailyPaths, ...spriteDailyPaths]);
});

test('登录和凌晨按首页整数资格领日礼，每笔独立用原版 ecode 文本记账', async () => {
  const account = upsertAccount('960011', '日礼回执', 0, '', uid);
  const fixture = dailyFixture(account, {
    ownPasture: `{"user":{"yellowstatus":true},"vip":9007199254740995,"last_t":"$7fffffff","serverTime":{"time":${beforeMidnight}}}`,
    yellowReward: true, yellowCode: 0.5, privilegeCode: '00', giftCode: 0.75,
  });
  const { worker, requests } = fixture;
  const rewards = [];
  const note = worker.noteAction.bind(worker);
  worker.noteAction = label => { if (label.startsWith('领取牧场')) rewards.push(label); note(label); };
  await worker.initializeRanchLogin();
  assert.equal(worker.ranchRewardProfile.vip, 3);
  fixture.setFarmTime(Date.UTC(2031, 1, 3, 18, 30) / 1000);
  await worker.checkRanchEarlyReset(200);
  assert.deepEqual(fixture.vipActs, ['get', 'daygift', 'get', 'daygift']);
  assert.equal(requests.filter(path => path === '/cgi-bin/cgi_accept_gift').length, 2);
  assert.deepEqual(rewards, ['领取牧场黄钻每日奖励', '领取牧场VIP每日礼包', '领取牧场黄钻每日奖励', '领取牧场VIP每日礼包']);
});

test('黄钻日礼取农牧共用标记，黄钻回执之后才检查当前牧场 VIP', async () => {
  const account = upsertAccount('960013', '日礼资格切换', 0, '', uid);
  for (const [yellow, initialVip, nextVip, expected] of [
    [0, 2, 0, ['get', 'daygift']], [1, 2, 0, []], [1, 0, 2, ['get', 'daygift']],
  ]) {
    const home = vip => ({ serverTime: { time: beforeMidnight }, user: { yellowstatus: 1 - yellow }, vip, last_t: beforeMidnight + 60 });
    const { worker, requests, vipActs } = dailyFixture(account, { yellowReward: true, onRequest(path) {
      if (path === '/cgi-bin/cgi_accept_gift') worker.rememberOwnPasture(home(nextVip));
    } });
    worker.rememberOwnPasture(home(initialVip));
    worker.rememberOwnFarmHome({ user: { uId: uid, exp: 1, yellowstatus: yellow } });
    assert.equal(await worker.claimRanchDailyRewards(uid, worker.ranchSessionGate(uid)), true);
    assert.equal(requests.filter(path => path === '/cgi-bin/cgi_accept_gift').length, yellow);
    assert.deepEqual(vipActs, expected);
    worker.clearRanchSession();
  }
});

test('黄钻与两笔 VIP 分别重试，特权末次不可解析时仍领取每日礼包', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const account = upsertAccount('960014', '日礼共用发送流程', 0, '', uid);
  const { worker, requests, forms, vipActs } = dailyFixture(account, { yellowReward: true, rewardReplies: {
    yellow: [new Response('{"ecode":0}', { status: 206 }), new Response('{'), { ecode: -10000 }, { errorType: 'timeOut', ecode: 0.5 }],
    get: Array.from({ length: 4 }, () => new Response('{')),
    daygift: [{ errorType: 'timeOut' }, { ecode: '-$2710' }, new Response('{'), { errorType: 'timeOut', ecode: '0' }],
  } });
  const rewards = [];
  worker.noteAction = label => rewards.push(label);
  worker.rememberOwnPasture({ serverTime: { time: beforeMidnight }, user: { yellowstatus: 1 }, vip: 2, last_t: beforeMidnight + 60 });
  assert.equal(await worker.claimRanchDailyRewards(uid, worker.ranchSessionGate(uid)), true);
  assert.deepEqual(requests, [...Array(4).fill('/cgi-bin/cgi_accept_gift'), ...Array(8).fill('/cgi-bin/cgi_pasture_vip')]);
  assert.deepEqual(vipActs, [...Array(4).fill('get'), ...Array(4).fill('daygift')]);
  assert.ok(forms.every((form, index) => form.uIdx === uid && form.appid === '358' && form.pays === (index < 4 ? undefined : '3')));
  assert.deepEqual(rewards, ['领取牧场黄钻每日奖励', '领取牧场VIP每日礼包']);
});

test('日礼回执到达时授权已变更，丢弃旧账号结果并结束本批', async () => {
  const account = upsertAccount('960012', '日礼授权隔离', 0, '', uid);
  const { worker, requests } = dailyFixture(account, { yellowReward: true, onRequest(path) {
    if (path === '/cgi-bin/cgi_accept_gift') worker.ranchAuthRevision++;
  } });
  const before = worker.snapshot().lastAction;
  worker.rememberOwnPasture({ serverTime: { time: beforeMidnight }, user: { yellowstatus: 1 }, vip: 2, last_t: beforeMidnight + 1 });
  assert.equal(await worker.claimRanchDailyRewards(uid, worker.ranchSessionGate(uid)), false);
  assert.deepEqual(requests, ['/cgi-bin/cgi_accept_gift']);
  assert.equal(worker.snapshot().lastAction, before);
});

test('有效牧场 VIP 在登录初始化和凌晨分时领取，第一笔失败仍提交第二笔', async () => {
  const account = upsertAccount('960001', '牧场VIP领取测试', 0, '', uid);
  const fixture = dailyFixture(account, {
    ownPasture: { vip: '2', last_t: String(beforeMidnight + 1), serverTime: { time: beforeMidnight }, user: { yellowstatus: 0 } },
    privilegeCode: -1234,
  });
  const { worker, forms, requests, vipActs } = fixture;
  assert.equal(worker.snapshot().state, 'idle');
  await Promise.all([worker.initializeRanchLogin(), worker.initializeRanchLogin()]);
  await worker.initializeRanchLogin();
  assert.deepEqual(requests, ['/cgi-bin/cgi_get_toollist', '/cgi-bin/cgi_enter', '/cgi-bin/cgi_pasture_high_animal_index', '/cgi-bin/cgi_bird_index', '/cgi-bin/cgi_pasture_sprite_garden', '/cgi-bin/cgi_pasture_sprite_garden', '/cgi-bin/query', '/cgi-bin/cgi_pasture_vip',
    '/cgi-bin/cgi_pasture_vip', ...signinDailyPaths, ...spriteDailyPaths, ...loginFriendPaths]);
  assert.deepEqual(vipActs, ['get', 'daygift']);
  assert.equal(worker.snapshot().lastAction, '领取牧场VIP每日礼包');
  for (const { farmTime, ...fields } of forms.slice(7, 9)) {
    assert.ok(farmTime);
    assert.deepEqual(fields, { uIdx: uid, appid: '358', pays: '3' });
  }

  fixture.setFarmTime(Date.UTC(2031, 1, 3, 18, 30) / 1000);
  worker.status.state = 'working';
  worker.manualWork.ranch = true;
  worker.workPhase.ranch = { state: 'working', revision: 1 };
  await worker.checkRanchEarlyReset(200);
  assert.deepEqual(vipActs, ['get', 'daygift', 'get', 'daygift']);
});

test('牧场 VIP 在到期等于服务器时钟时失效，未确认的自家回包保留已读取的等级', async () => {
  const clock = { time: beforeMidnight };
  const futureVip = { vip: 1, last_t: beforeMidnight + 1, serverTime: clock };
  const account = upsertAccount('970001', '牧场VIP有效期测试', 0, '', uid);
  for (const ownPasture of [
    { ...futureVip, last_t: beforeMidnight },
    { serverTime: clock, user: futureVip },
    { ...futureVip, errorCode: -1 },
    { ...futureVip, serverTime: {} },
    { ...futureVip, vip: 0 },
    { ...futureVip, last_t: undefined },
  ]) {
    const fixture = dailyFixture(account, { ownPasture });
    await fixture.worker.initializeRanchLogin();
    const usable = (ownPasture.errorCode ?? 0) >= 0 && Boolean(ownPasture.serverTime.time);
    assert.deepEqual(fixture.requests, usable
      ? ['/cgi-bin/cgi_get_toollist', '/cgi-bin/cgi_enter', '/cgi-bin/cgi_pasture_high_animal_index', '/cgi-bin/cgi_bird_index', '/cgi-bin/cgi_pasture_sprite_garden', '/cgi-bin/cgi_pasture_sprite_garden', '/cgi-bin/query',
        ...signinDailyPaths, ...spriteDailyPaths, ...loginFriendPaths]
      : ['/cgi-bin/cgi_get_toollist', '/cgi-bin/cgi_enter']);
  }

  const known = dailyFixture(account);
  known.worker.rememberOwnPasture(futureVip);
  known.worker.rememberOwnPasture({ vip: 0, last_t: 0, serverTime: { time: 0 } });
  await known.worker.runRanchLoginRewards();
  assert.deepEqual(known.vipActs, ['get', 'daygift']);

  const cleared = dailyFixture(account);
  cleared.worker.rememberOwnPasture(futureVip);
  cleared.worker.rememberOwnPasture({ serverTime: clock });
  await cleared.worker.runRanchLoginRewards();
  assert.deepEqual(cleared.vipActs, []);
});
