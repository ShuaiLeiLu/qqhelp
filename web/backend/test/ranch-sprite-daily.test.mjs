import assert from 'node:assert/strict';
import { mkdtempSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test, { after } from 'node:test';
import { deflateSync } from 'node:zlib';
import { decodeDesktopPlantingSettings } from '../src/desktopPlantingImport.ts';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { openDb, upsertAccount } from '../src/db.ts';
import { MC_ACTIONS } from '../src/qq/actionRegistry.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const uid = '80000000000000001';
const beforeMidnight = Date.UTC(2031, 2, 8, 15, 59, 55) / 1000;
const early = Date.UTC(2031, 2, 8, 20, 0) / 1000;
const actions = ['GetMyPasture', 'MCSpriteRank', 'MCGetSprite', 'MCFreeSPHome', 'MCFreeSPGet', 'MCSpriteBuyTool', 'MCSpriteBag', 'GetMCXunBaoHome', 'GetMCFriend', 'GetMCHelp'];
const ignoredLoginUrls = new Set([
  MC_ACTIONS.MCTool.url,
  MC_ACTIONS.GetMyHigh.url,
  MC_ACTIONS.GetTreeHome.url,
  'https://hydra.qzone.qq.com/cgi-bin/gift/gift_info',
  'https://nc.qzone.qq.com/cgi-bin/query?act=2219001',
  'https://nc.qzone.qq.com/cgi-bin/exchange?act=2219002',
]);
const byUrl = new Map(actions.map((action) => [MC_ACTIONS[action].url, action]));
const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-ranch-sprite-daily-')));
const workers = [];
after(() => { for (const worker of workers) worker.clearRanchSession(); db.close(); });

function fixture(qq, options = {}) {
  const account = upsertAccount(qq, '牧场精灵替身', 0, '', uid);
  const calls = [];
  const logs = [];
  const state = { now: beforeMidnight, farmTime: beforeMidnight, home: { ecode: '0', free: false }, draw: { ecode: 0, s: '玉灵' },
    buy: { 1: [], 2: [] }, homeReplies: [], drawReplies: [], bagReplies: [] };
  const session = {
    uId: uid, qq, loggedIn: true, now: () => state.now * 1000, ranchNow: () => state.now * 1000, farmNow: () => state.farmTime * 1000,
    authMode: () => 'oauth', gtk: () => '', syncServerUnixSec() {},
    markExpired() { this.loggedIn = false; this.authExpired = true; },
    async fetch(url, init) {
      if (ignoredLoginUrls.has(url)) return Response.json({ ecode: -1 });
      const action = byUrl.get(url);
      assert.ok(action, url);
      const fields = Object.fromEntries(new URLSearchParams(init.body));
      calls.push([action, fields]);
      let body = { ecode: -25 };
      if (action === 'GetMyPasture') body = { serverTime: { time: state.now }, task: { taskId: 10 }, user: { money: 950_000 }, animal: [] };
      if (action === 'GetMCFriend') body = [];
      if (action === 'GetMCHelp') body = { userFlag: {} };
      if (action === 'MCFreeSPHome') body = state.homeReplies.shift() ?? state.home;
      if (action === 'MCFreeSPGet') body = state.drawReplies.shift() ?? state.draw;
      if (action === 'MCSpriteBuyTool') body = state.buy[fields.payid].shift() ?? body;
      if (action === 'MCSpriteBag') body = state.bagReplies.shift() ?? { ecode: 0, virtualtool: [] };
      return body instanceof Response ? body : new Response(typeof body === 'string' ? body : JSON.stringify(body));
    },
  };
  const cgi = new CgiClient(session, '');
  cgi.setPacing(false);
  const worker = new AccountWorker(account.id, session, cgi, {}, { push: (_account, _domain, message) => logs.push(message) },
    FARM_DEFAULTS, { ...RANCH_DEFAULTS, spritePlayGame: false, closeLoginSign: true, noMcFullBag: true, ...options },
    { ...GLOBAL_DEFAULTS, autoWorkAfterLogin: false, loginRanch: true, enablePacing: false });
  workers.push(worker);
  return { worker, state, session, logs, calls };
}

test('牧场登录与签到和自动工作独立，先领免费精灵，再依次用两种币买同一玩具', async () => {
  const { worker, state, calls, logs } = fixture('976001');
  state.buy[1] = [{ ecode: 0 }, { ecode: '0' }, { ecode: 7 }, { ecode: 0 }];
  state.buy[2] = Array.from({ length: 5 }, () => ({ ecode: 0 }));
  assert.equal(worker.canWork('ranch'), false);
  await Promise.all([worker.initializeRanchLogin(), worker.initializeRanchLogin()]);
  await worker.initializeRanchLogin();
  assert.deepEqual(calls.map(([action]) => action), ['GetMyPasture', 'MCSpriteRank', 'MCGetSprite', 'GetMCXunBaoHome', 'MCFreeSPHome', 'MCFreeSPGet',
    ...Array(7).fill('MCSpriteBuyTool'), 'MCSpriteBag', 'GetMCFriend', 'GetMCHelp']);
  const common = { farmTime: String(beforeMidnight), appid: '358', uIdx: uid };
  assert.deepEqual(calls[3][1], common);
  assert.deepEqual(calls[4][1], common);
  assert.deepEqual(calls[5][1], { ...common, opt: '1' });
  assert.deepEqual(calls.filter(([action]) => action === 'MCSpriteBuyTool').map(([, form]) => form),
    [1, 1, 1, 2, 2, 2, 2].map((payid) => ({ ...common, toolid: '400', payid: String(payid) })));
  assert.deepEqual(calls.find(([action]) => action === 'MCSpriteBag')[1], common);
  assert.equal(state.buy[1].length, 1);
  assert.equal(state.buy[2].length, 1);
  assert.ok(logs.includes('牧场免费领精灵：玉灵'));
  assert.equal(logs.filter((row) => row.endsWith('金币 -50000')).length, 2);
  assert.equal(logs.filter((row) => row.endsWith('金钻 -50')).length, 4);
  assert.equal(worker.snapshot().ranch.money, 950_000);
});

test('旧设置分别控制精灵玩耍、金币买玩具和金钻买玩具', async () => {
  for (const [index, [play, coins, gold, expectedPlay, expectedPayments]] of [
    [0, '', null, false, []], ['false', '0', 0, true, ['1']],
    ['', false, 1, false, ['2']], [1, true, 'false', true, ['1', '2']],
  ].entries()) {
    const saved = { SpritePlayGame: play, AutoBuyToyJB: coins, AutoBuyToyJZ: gold };
    const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify(saved)));
    const { worker, calls } = fixture(String(976020 + index), { spritePlayGame: !expectedPlay,
      autoBuyToyJb: !expectedPayments.includes('1'), autoBuyToyJz: !expectedPayments.includes('2'), ...ranchOptions });
    assert.equal(worker.ranch.spritePlayGame, expectedPlay);
    await worker.initializeRanchLogin();
    assert.deepEqual(calls.filter(([action]) => action === 'MCSpriteBuyTool').map(([, fields]) => fields.payid), expectedPayments);
  }
});

test('免费精灵按原版 JSON 真值判断领取标记，首页或领取失败不会记成功', async () => {
  const { worker, calls, state, logs } = fixture('976002', { autoBuyToyJb: false, autoBuyToyJz: false });
  for (const [home, draw] of [
    [{ ecode: 0, free: true }, false], [{ ecode: 0, free: '0' }, false], [{ ecode: 1, free: false }, false],
    [{ free: false }, false], [{ ecode: '0', free: 0 }, true], [{ ecode: 0 }, true],
  ]) {
    state.home = home;
    state.draw = { ecode: 5, s: '失败时不记此名称' };
    calls.length = 0;
    await worker.initializeRanchLogin();
    assert.deepEqual(calls.map(([action]) => action), ['GetMyPasture', 'MCSpriteRank', 'MCGetSprite', 'GetMCXunBaoHome', 'MCFreeSPHome', ...(draw ? ['MCFreeSPGet'] : []),
      'MCSpriteBag', 'GetMCFriend', 'GetMCHelp']);
    worker.clearRanchSession();
  }
  assert.equal(logs.some((row) => row.includes('免费')), false);
});

test('免费精灵用共用发送器处理第四份回执，保留奖品文本', async () => {
  const { worker, calls, state, logs } = fixture('976005', { autoBuyToyJb: false, autoBuyToyJz: false });
  const uncertain = () => [new Response('{"ecode":0}', { status: 206 }), '{', { ecode: '-0x2710' }];
  state.homeReplies = [...uncertain(), { ecode: 0.5, free: '', errorType: 'timeOut' }];
  state.drawReplies = [...uncertain(), '{"ecode":0.5,"errorType":"timeOut","s":9007199254740993}'];
  await worker.initializeRanchLogin();
  assert.deepEqual(calls.filter(([action]) => action.startsWith('MCFreeSP')).map(([action]) => action),
    [...Array(4).fill('MCFreeSPHome'), ...Array(4).fill('MCFreeSPGet')]);
  assert.deepEqual(logs.filter((log) => log.startsWith('牧场免费领精灵：')), ['牧场免费领精灵：9007199254740993']);

  worker.clearRanchSession();
  state.draw = { ecode: '0', s: '  <b>玉灵</b>  ' };
  await worker.initializeRanchLogin();
  assert.ok(logs.includes('牧场免费领精灵：  <b>玉灵</b>  '));
});

test('每笔玩具购买独立重试，按文本确认后切换币种并回查背包', async () => {
  const { worker, calls, state, logs } = fixture('976006', { autoBuyToyJb: true, autoBuyToyJz: true });
  state.home = { ecode: 0, free: true };
  state.buy[1] = ['{', { ecode: '-0x2710' }, { errorType: 'timeOut', ecode: 0 },
    { errorType: 'timeOut', ecode: 0.5 }, { ecode: '00' }, { ecode: 0 }];
  state.buy[2] = [{ ecode: -0.5 }, { ecode: 0 }];
  state.bagReplies = [new Response('{"ecode":0}', { status: 503 }), '{', { errorType: 'timeOut' },
    '{"ecode":0.5,"errorType":"timeOut","virtualtool":[' +
    '{"type":37,"id":395,"num":2},' +
    '{"type":37,"id":9007199254741387,"num":9007199254740999},' +
    '{"type":4294967333,"id":395,"num":23},' +
    '{"type":"0x25","id":"0x18c","num":6.5},' +
    '{"type":37,"id":397,"num":4294967295}]}'];
  await worker.initializeRanchLogin();
  assert.deepEqual(calls.flatMap(([action, form]) => action === 'MCSpriteBuyTool' ? [form.payid]
    : action === 'MCSpriteBag' ? ['背包'] : []), ['1', '1', '1', '1', '1', '2', '背包', '背包', '背包', '背包']);
  assert.equal(logs.filter((row) => row.endsWith('金币 -50000')).length, 1);
  assert.equal(logs.filter((row) => row.endsWith('金钻 -50')).length, 0);
  assert.equal(state.buy[1].length, 1);
  assert.equal(state.buy[2].length, 1);
  assert.deepEqual(worker.snapshot().ranch.spritePotions, { small: 7, medium: 6, large: -1 });
});

test('跨日后十分钟只调度玩具，QQ 分时在空闲登录时同时检查免费精灵', async () => {
  const { worker, state, calls, logs } = fixture('976003', { autoBuyToyJb: false, autoBuyToyJz: false });
  state.home = { ecode: 0, free: true };
  await worker.initializeRanchLogin();
  calls.length = 0;
  worker.ranch = { ...worker.ranch, autoBuyToyJz: true };
  state.now += 6;
  await worker.checkRanchDailyClock(100);
  await worker.checkRanchDailyClock(600_099);
  assert.deepEqual(calls, []);
  await worker.checkRanchDailyClock(600_100);
  await worker.checkRanchDailyClock(600_101);
  assert.deepEqual(calls.map(([action]) => action), ['MCSpriteBuyTool', 'MCSpriteBag']);
  assert.equal(calls[0][1].payid, '2');
  assert.equal(logs.filter(message => message === '清空昨日统计数据').length, 1);

  calls.length = 0;
  state.farmTime = early;
  await worker.checkRanchDailyClock(700_000);
  await worker.checkRanchDailyClock(700_001);
  assert.equal(worker.canWork('ranch'), false);
  assert.deepEqual(calls.map(([action]) => action), ['MCFreeSPHome', 'MCSpriteBuyTool', 'MCSpriteBag']);
  state.now += 86400;
  await worker.checkRanchDailyClock(800_000);
  await worker.checkRanchDailyClock(800_001);
  assert.equal(logs.filter(message => message === '清空昨日统计数据').length, 2);
});

test('确认牧场设置仅按最新币种补玩具，授权失效中止剩余购买和背包读取', async () => {
  const { worker, session, state, calls } = fixture('976004', { autoBuyToyJb: false, autoBuyToyJz: false });
  await worker.confirmRanchOptions();
  assert.deepEqual(calls, []);
  await worker.initializeRanchLogin();
  calls.length = 0;
  worker.ranch = { ...worker.ranch, autoBuyToyJb: true, autoBuyToyJz: true };
  state.buy[1] = [{ ecode: -10004 }];
  await worker.confirmRanchOptions();
  assert.deepEqual(calls.map(([action]) => action), ['MCSpriteBuyTool']);
  assert.equal(session.loggedIn, false);
  assert.equal(worker.snapshot().authExpired, true);
  await worker.checkRanchDailyClock(900_000);
  assert.equal(calls.length, 1);
});
