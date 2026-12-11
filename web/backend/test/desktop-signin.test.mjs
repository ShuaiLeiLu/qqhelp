import assert from 'node:assert/strict';
import { test } from 'node:test';
import { CgiClient } from '../src/qq/cgi.ts';
import { claimFarmReturnGift, runMonthlySignin, runRanchSignin } from '../src/workers/modules/desktopSignin.ts';

const ok = (data = {}) => ({ ok: true, data, raw: '', message: '完成' });
const expired = { ok: false, authExpired: true, data: { ecode: -10004 }, raw: '', message: '授权失效' };
const signinDay = (month_days, can_draw = 1) => ({ code: 1, month_days, can_draw });
const runFarmSignin = async (ctx) => await claimFarmReturnGift(ctx) && runMonthlySignin(ctx, 'farm');

function context(replies) {
  const calls = [];
  const notes = [];
  const cgi = {};
  for (const method of ['callNC', 'callNCOnce', 'callMC', 'callMCOnce']) {
    cgi[method] = async (name, params = {}) => {
      calls.push([name, params, method.endsWith('Once')]);
      const response = replies[name]?.shift();
      assert.ok(response, `收到额外请求 ${name}`);
      return response;
    };
  }
  return { calls, notes, cgi, check: (reply) => !reply.authExpired, note: (...args) => notes.push(args) };
}

test('农场先按离线天数领回归礼包，再按签到回包和首页累计日数分别领档', async () => {
  const ctx = context({
    BeforeSign: [ok({ code: 1, timespan: '8' })], NCComeBack: [ok({ ecode: 0 })],
    SignHome: [ok({ ...signinDay(6), today_signin: '0', signin_can_draw_id: 42 })],
    SignDay: [ok(signinDay(7))], SignDraw: [ok({ code: true }), ok({ code: '1' })],
  });
  assert.equal(await runFarmSignin(ctx), true);
  assert.deepEqual(ctx.calls, [
    ['BeforeSign', { v: 1 }, false], ['NCComeBack', {}, true], ['SignHome', {}, false],
    ['SignDay', {}, true], ['SignDraw', { id: 3 }, true], ['SignDraw', { id: 2 }, true],
  ]);
  assert.deepEqual(ctx.notes, [
    ['领取农场回归礼包', '离线 8 天'], ['农场每日签到', '本月累计 7 天'],
    ['农场月签领奖', '第 3 档'], ['农场月签领奖', '第 2 档'],
  ]);
});

test('农场月签在边界按原版分档，当天已签仍可领奖', async () => {
  for (const [days, id] of [[0, 6], [1, 6], [2, 1], [3, 1], [4, 2], [6, 2], [7, 3], [11, 3],
    [12, 4], [17, 4], [18, 5], [24, 5], [25, 6], [31, 6]]) {
    const ctx = context({ BeforeSign: [ok({ code: 1, timespan: 0 })],
      SignHome: [ok({ ...signinDay(days), today_signin: 1 })], SignDraw: [ok({ code: 0 })] });
    assert.equal(await runFarmSignin(ctx), true);
    assert.deepEqual(ctx.calls.slice(1), [['SignHome', {}, false], ['SignDraw', { id }, true]], `第 ${days} 天`);
    assert.deepEqual(ctx.notes, []);
  }
});

test('首页和签到回包指向同档时只发一笔，授权失效后停止', async () => {
  const ctx = context({ BeforeSign: [ok({ code: 1, timespan: 0 })],
    SignHome: [ok({ ...signinDay(12), today_signin: 0 })], SignDay: [ok(signinDay(13))],
    SignDraw: [{ ok: false, data: null, raw: '', message: '提交结果未知' }],
  });
  assert.equal(await runFarmSignin(ctx), true);
  assert.deepEqual(ctx.calls.map(([name]) => name), ['BeforeSign', 'SignHome', 'SignDay', 'SignDraw']);
  const lost = context({ BeforeSign: [ok({ code: 1, timespan: 0 })],
    SignHome: [ok({ ...signinDay(12), today_signin: 0 })], SignDay: [expired],
  });
  assert.equal(await runFarmSignin(lost), false);
  assert.deepEqual(lost.calls.map(([name]) => name), ['BeforeSign', 'SignHome', 'SignDay']);
});

test('牧场按回包领取连续和旧版奖励，再做月签及独立敲罐子', async () => {
  const ctx = context({
    MCBeforeSign: [ok({ code: 1, days: '9', bonus: 1, singin_data: '<signin/>' })],
    MCSign: [ok({ code: 1 }), ok({ code: 1, canNum: 2 }), ok({ code: 1, canNum: 1 }), ok({ code: 1, canNum: 0 })],
    SignHomeMC: [ok({ ...signinDay(24, 0), today_signin: 0 })],
    SignDayMC: [ok(signinDay(25))], SignDrawMC: [ok({ code: 1 })],
    MCHitCanHome: [ok({ ecode: -2 })], MCHitCan: [ok({ ecode: '0', pkg: [
      { name: '牧草', num: '8' }, { name: '罐头', num: 2 }, { name: '未知数量' },
    ] })],
  });
  assert.equal(await runRanchSignin(ctx, false), true);
  const oldDaily = ['MCSign', { flag: 2, pid: 0, yellow: 1, v: 1 }, false];
  assert.deepEqual(ctx.calls, [
    ['MCBeforeSign', { v: 1 }, false], ['MCSign', { flag: 1, days: 9, v: 1 }, false],
    oldDaily, oldDaily, oldDaily, ['SignHomeMC', {}, false], ['SignDayMC', {}, false],
    ['SignDrawMC', { id: 6 }, false], ['MCHitCanHome', {}, false], ['MCHitCan', { type: 1 }, false],
  ]);
  assert.deepEqual(ctx.notes.at(-1), ['牧场敲罐子', '牧草×8、罐头×2、未知数量×']);
});

test('牧场月签到分别处理签到和首页的同档奖励，状态按原版字段读取', async () => {
  const ctx = context({
    SignHomeMC: [ok({ code: 'false', today_signin: 0.5, can_draw: '4294967296', month_days: 4294967299 })],
    SignDayMC: [ok({ code: 'accepted', can_draw: 1, month_days: '9007199254740995' })],
    SignDrawMC: [ok({ code: 2 }), ok({ code: false })],
  });
  assert.equal(await runMonthlySignin(ctx, 'ranch'), true);
  assert.deepEqual(ctx.calls, [['SignHomeMC', {}, false], ['SignDayMC', {}, false],
    ['SignDrawMC', { id: 1 }, false], ['SignDrawMC', { id: 1 }, false]]);
  assert.deepEqual(ctx.notes, [['牧场每日签到', '本月累计 9007199254740995 天'], ['牧场月签领奖', '第 1 档']]);
  const text = context({ SignHomeMC: [ok({ code: 1, today_signin: '00', can_draw: 1, month_days: 4 })], SignDrawMC: [ok({ code: 1 })] });
  assert.equal(await runMonthlySignin(text, 'ranch'), true);
  assert.deepEqual(text.calls, [['SignHomeMC', {}, false], ['SignDrawMC', { id: 2 }, false]]);
});

test('牧场月签首页与领奖分别用第四份回包的布尔 code', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const calls = [];
  const notes = [];
  const replies = new Map([
    ['2064001', [new Response('{"code":true}', { status: 206 }), new Response('{'), { ecode: '-$2710' },
      { errorType: 'timeOut', code: true, today_signin: '0', can_draw: 0 }]],
    ['2064002', [{ code: true, month_days: 7, can_draw: 1 }]],
    ['2064003', [new Response('{'), { errorType: 'timeOut' }, { ecode: -10000 }, { ecode: -10000, code: 2 }]],
  ]);
  const cgi = new CgiClient({ uId: '90001', now: () => 1800000000000, gtk: () => '', authMode: () => 'oauth',
    async fetch(address, init) {
      const act = new URL(address).searchParams.get('act');
      calls.push([act, new URLSearchParams(init.body).get('id')]);
      const next = replies.get(act).shift();
      return next instanceof Response ? next : Response.json(next);
    },
  });
  assert.equal(await runMonthlySignin({ cgi, check: () => true, note: (...args) => notes.push(args) }, 'ranch'), true);
  assert.deepEqual(calls, [...Array(4).fill(['2064001', null]), ['2064002', null], ...Array(4).fill(['2064003', '3'])]);
  assert.deepEqual(notes, [['牧场每日签到', '本月累计 7 天'], ['牧场月签领奖', '第 3 档']]);
});

test('牧场按旧版 XML 奖励 ID 记录连续礼、首笔日礼和后续黄钻礼', async () => {
  const catalog = `<?xml version="1.0" encoding="utf-8"?>
    <signin>
      <!-- <entry id="4"><gift><item name="注释" num="99"/></gift></entry> -->
      <entry id="1"><gift><item name="牧草" num="8"/></gift></entry>
      <entry id='2'><gift><item name='罐头 &amp; 饲料' num='3'/><item name='第二件' num='1'/></gift></entry>
      <entry id="2"><gift><item name="重复编号" num="44"/></gift></entry>
      <entry id="3"><gift><item name="幼崽&#x7f8a;" num="2"/></gift></entry>
      <entry id="4"><ignored><gift><item name="内层" num="90"/></gift></ignored></entry>
    </signin>`;
  const ctx = context({
    MCBeforeSign: [ok({ code: 1, days: '9', bonus: 1, singin_data: catalog })],
    MCSign: [ok({ code: 1, id: '3' }), ok({ code: 1, id: 2, canNum: 2 }), ok({ code: 1, id: 1, canNum: 1 }),
      ok({ code: 1, id: 4, canNum: 0 })],
    SignHomeMC: [ok({ code: 0 })], MCHitCanHome: [ok({ ecode: 0 })], MCHitCan: [ok({ ecode: -1 })],
  });
  assert.equal(await runRanchSignin(ctx, false), true);
  assert.deepEqual(ctx.notes, [
    ['领取牧场连续签到奖励', '连续 9 天，幼崽羊×2'],
    ['领取牧场旧版签到奖励', '罐头 & 饲料×3，连续 9 天'],
    ['领取牧场黄钻签到奖励', '牧草×8，连续 9 天'],
  ]);
});

test('牧场旧版奖励表在同一会话内可复用，损坏的 XML 不影响领奖或串到另一会话', async () => {
  const valid = `<root><row id="12"><gift><item name="牧草" num="15"/></gift></row></root>`;
  const broken = `<root><row id="7"><gift><item name="不完整" num="99"/></gift></row>`;
  const rewardCall = (singin_data, id) => context({
    MCBeforeSign: [ok({ code: 1, days: 1, singin_data })], MCSign: [ok({ code: 1, id, canNum: 0 })],
    SignHomeMC: [ok({ code: 0 })], MCHitCanHome: [ok({ ecode: 0 })], MCHitCan: [ok({ ecode: -1 })],
  });
  const catalog = {};
  const first = rewardCall(valid, 12);
  const missing = rewardCall(undefined, 12);
  const malformed = rewardCall(broken, 7);
  const separate = rewardCall(undefined, 12);
  assert.equal(await runRanchSignin(first, false, catalog), true);
  assert.equal(await runRanchSignin(missing, false, catalog), true);
  assert.equal(await runRanchSignin(malformed, false, catalog), true);
  assert.equal(await runRanchSignin(separate, false), true);
  assert.deepEqual(first.notes, [['领取牧场旧版签到奖励', '牧草×15，连续 1 天']]);
  assert.deepEqual(missing.notes, first.notes);
  assert.deepEqual(malformed.notes, []);
  assert.deepEqual(separate.notes, []);
  assert.deepEqual([...catalog.rewards.keys()], [12]);
});

test('关闭牧场签到仍检查并敲罐子，敲罐子首页授权失效时停止', async () => {
  const closed = context({ MCHitCanHome: [ok({})], MCHitCan: [ok({ ecode: 0 })] });
  assert.equal(await runRanchSignin(closed, true), true);
  assert.deepEqual(closed.calls, [['MCHitCanHome', {}, false], ['MCHitCan', { type: 1 }, false]]);
  const stale = context({ MCBeforeSign: [ok({ code: 0, singin_data: '<signin/>' })],
    MCSign: [ok({ code: 1, canNum: 8 }), ok({ code: 1, canNum: 0 })],
    SignHomeMC: [ok({ code: 0 })], MCHitCanHome: [expired],
  });
  assert.equal(await runRanchSignin(stale, false), false);
  assert.deepEqual(stale.calls.map(([name]) => name), ['MCBeforeSign', 'MCSign', 'MCSign', 'SignHomeMC', 'MCHitCanHome']);
});

test('敲罐子首页重试耗尽后仍敲罐，第四份可解析回包按文本业务码和奖品记账', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const requests = [];
  const notes = [];
  const replies = new Map([
    ['2219001', [new Response('{'), Response.json({ ecode: -10000 }), Response.json({ errorType: 'timeOut' }), new Response('{')]],
    ['2219002', [new Response('{"ecode":0}', { status: 206 }), Response.json({ ecode: '-$2710' }), Response.json({ errorType: 'timeOut' }),
      new Response('{"ecode":0.5,"errorType":"timeOut","pkg":[{"name":"罐头","num":9007199254740993},{"name":"牧草","num":"002"}]}')]],
  ]);
  const session = { uId: '90001', now: () => 1800000000000, gtk: () => '', authMode: () => 'oauth',
    async fetch(address, init) {
      const act = new URL(address).searchParams.get('act');
      requests.push([act, new URLSearchParams(init.body).get('type')]);
      return replies.get(act).shift();
    },
  };
  const cgi = new CgiClient(session);
  assert.equal(await runRanchSignin({ cgi, check: () => true, note: (...args) => notes.push(args) }, true), true);
  assert.deepEqual(requests, [...Array(4).fill(['2219001', null]), ...Array(4).fill(['2219002', '1'])]);
  assert.deepEqual(notes, [['牧场敲罐子', '罐头×9007199254740993、牧草×002']]);
});

test('牧场首笔日礼被拒时停止，黄钻追加按当前回包的正数次数继续', async () => {
  const run = async (draws) => {
    const ctx = context({ MCBeforeSign: [ok({ code: 1, singin_data: '<signin><entry id="1"><gift><item name="牧草" num="8"/></gift></entry></signin>' })],
      MCSign: draws.map(fields => ok({ id: 1, ...fields })), SignHomeMC: [ok({ code: 0 })],
      MCHitCanHome: [ok({ ecode: 0 })], MCHitCan: [ok({ ecode: -1 })] });
    assert.equal(await runRanchSignin(ctx, false), true);
    assert.equal(ctx.calls.filter(([name]) => name === 'MCSign').length, draws.length);
    return ctx.notes.map(([label]) => label);
  };
  assert.deepEqual(await run([{ code: 0, canNum: 2 }]), []);
  assert.deepEqual(await run([{ code: 1, canNum: '4294967296' }, { code: -7, canNum: '4294967296' },
    { code: 1, canNum: 3 }, { code: 1, canNum: 0 }]),
    ['领取牧场旧版签到奖励', '领取牧场黄钻签到奖励', '领取牧场黄钻签到奖励']);
});

test('牧场旧签到重试首页与连续礼，按最后一份可解析回包继续', async (t) => {
  t.mock.method(globalThis, 'setTimeout', callback => setImmediate(callback));
  const calls = [];
  const notes = [];
  const replies = new Map([
    ['cgi_pasture_login_click', [new Response('{"code":1}', { status: 206 }), new Response('{'), { ecode: '-$2710' },
      { errorType: 'timeOut', code: 1, bonus: '4294967296', days: '+$0009',
        singin_data: '<signin><entry id="1"><gift><item name="牧草" num="8"/></gift></entry></signin>' }]],
    ['cgi_pasture_signin_new', [new Response('{'), { ecode: -10000 }, { errorType: 'timeOut' }, { ecode: -10000, code: 1, id: 1 },
      { code: 1, id: 1, canNum: 0 }]],
    ['2064001', [{ code: 0 }]], ['2219001', [{ ecode: 0 }]], ['2219002', [{ ecode: -1 }]],
  ]);
  const cgi = new CgiClient({ uId: '90001', now: () => 1800000000000, gtk: () => '', authMode: () => 'oauth',
    async fetch(address, init) {
      const url = new URL(address);
      const route = url.searchParams.get('act') ?? url.pathname.split('/').at(-1);
      calls.push([route, Object.fromEntries(new URLSearchParams(init.body))]);
      const result = replies.get(route).shift();
      return result instanceof Response ? result : Response.json(result);
    },
  });
  assert.equal(await runRanchSignin({ cgi, check: () => true, note: (...args) => notes.push(args) }, false), true);
  assert.deepEqual(calls.map(([route]) => route), [...Array(4).fill('cgi_pasture_login_click'),
    ...Array(5).fill('cgi_pasture_signin_new'), '2064001', '2219001', '2219002']);
  assert.ok(calls.slice(4, 8).every(([, form]) => form.flag === '1' && form.days === '9' && form.yellow === undefined));
  assert.equal(calls[8][1].flag, '2');
  assert.deepEqual(notes, [['领取牧场连续签到奖励', '连续 +$0009 天，牧草×8'], ['领取牧场旧版签到奖励', '牧草×8，连续 +$0009 天']]);
});

test('牧场旧签到首页重试耗尽且不可读时直接进入月签', async () => {
  const ctx = context({ MCBeforeSign: [{ ok: false, raw: '{', data: '{', message: '无法读取', attempts: 4 }],
    SignHomeMC: [ok({ code: 0 })], MCHitCanHome: [ok()], MCHitCan: [ok({ ecode: -1 })] });
  assert.equal(await runRanchSignin(ctx, false), true);
  assert.deepEqual(ctx.calls.map(([name]) => name), ['MCBeforeSign', 'SignHomeMC', 'MCHitCanHome', 'MCHitCan']);
});

test('牧场连续礼按天数文本决定表单，无奖励表时在首笔确认后结束旧签到', async () => {
  const ctx = context({ MCBeforeSign: [ok({ code: 1, days: '2147483648', bonus: 1 })],
    MCSign: [ok({ code: 1, canNum: 2 })], SignHomeMC: [ok({ code: 0 })], MCHitCanHome: [ok()], MCHitCan: [ok({ ecode: -1 })] });
  assert.equal(await runRanchSignin(ctx, false), true);
  assert.deepEqual(ctx.calls.filter(([name]) => name === 'MCSign'), [['MCSign', { flag: 2, pid: 0, yellow: 1, v: 1 }, false]]);
  assert.deepEqual(ctx.notes, []);
});

test('牧场领取旧版奖励时关闭签到，跳过随后月签并继续敲罐子', async () => {
  let closed = false;
  const ctx = context({
    MCBeforeSign: [ok({ code: 1, singin_data: '<signin><entry id="1"><gift><item name="牧草" num="8"/></gift></entry></signin>' })],
    MCSign: [ok({ code: 1, id: 1, canNum: 0 })],
    MCHitCanHome: [ok()], MCHitCan: [ok({ ecode: 0 })],
  });
  ctx.note = (label) => { if (label === '领取牧场旧版签到奖励') closed = true; };
  assert.equal(await runRanchSignin(ctx, () => closed), true);
  assert.deepEqual(ctx.calls.map(([name]) => name), ['MCBeforeSign', 'MCSign', 'MCHitCanHome', 'MCHitCan']);
});
