import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { DesktopTimeQuiz, TimeQuizAnswerService } from '../src/workers/modules/timeQuiz.ts';
import { DesktopPublicSite } from '../src/workers/modules/desktopPublicHosts.ts';
import { FarmWeeklyGiftKeys } from '../src/workers/modules/farmWeeklyGift.ts';

const now = 1_800_000_000;
const interval = 8 * 60 * 60;
const title = '哪一件是客栈的珍品？';
const question = { qinfo: { title } };
const ok = (data = {}) => ({ ok: true, data: { ecode: '0', ...data }, raw: '', message: 'ok' });
const unknown = { ok: false, data: null, raw: '', message: '请求超时' };

function quizAnswers(handler) {
  return {
    async lookup(title) {
      const option = await handler(title);
      if (option !== undefined) return { option, report: (feedback) => handler(title, feedback) };
    },
    report: handler,
  };
}

test('答案服务表单保留中文题目，查询只发送 t，反馈发送有符号的 a', async () => {
  const payloads = [];
  let response = ' 3\r\n';
  const send = async (url, options) => {
    const target = new URL(url);
    assert.equal(target.origin, 'http://ad.qqfarmer.com.cn');
    assert.equal(target.pathname, '/tsnpc.php');
    assert.ok(target.searchParams.has('r'));
    assert.equal(options.method, 'POST');
    assert.deepEqual(options.headers, { 'Content-Type': 'application/x-www-form-urlencoded' });
    assert.equal(options.followRedirects, false);
    const form = new URLSearchParams(options.body);
    assert.deepEqual([...form.keys()], ['n']);
    payloads.push(JSON.parse(form.get('n')));
    return { ok: true, text: async () => response };
  };
  const service = new TimeQuizAnswerService(send);
  const answer = await service.lookup(title);
  assert.equal(answer.option, 3);
  await answer.report(-3);
  assert.deepEqual(payloads, [{ t: title }, { t: title, a: -3 }]);
});

test('答案主备两组按原版顺序查找，成功站优先，已选答案反馈始终回原站一次', async () => {
  const hosts = ['ad.qqfarmer.com.cn', 'bakad.qqfarmer.com.cn', 'ad.qqssq.com', 'bakad.qqssq.com'];
  const calls = [];
  let valid = hosts[3];
  const service = new TimeQuizAnswerService(async (url, options) => {
    const host = new URL(url).hostname;
    const payload = JSON.parse(new URLSearchParams(options.body).get('n'));
    assert.deepEqual(options.allowedHosts, [host]);
    calls.push([host, payload.a]);
    if ('a' in payload || host === hosts[0] && host !== valid) throw new Error('连接超时');
    if (host === valid) return { ok: true, text: async () => '  4\r\n' };
    if (host === hosts[1]) return { ok: false, text: assert.fail };
    return { ok: true, text: async () => '5' };
  });

  const first = await service.lookup(title);
  assert.equal(first.option, 4);
  assert.deepEqual(calls.splice(0), hosts.map(host => [host, undefined]));
  assert.equal((await service.lookup(title)).option, 4);
  assert.deepEqual(calls.splice(0), [[hosts[3], undefined]]);

  valid = hosts[0];
  assert.equal(await service.lookup(title), undefined);
  await first.report(-4);
  await service.report(title, 1);
  assert.deepEqual(calls.splice(0), [[hosts[3], undefined], [hosts[3], -4], [hosts[3], 1]]);

  valid = undefined;
  assert.equal(await service.lookup(title), undefined);
  assert.deepEqual(calls, [[hosts[3], undefined]]);
});

test('口令与问答并发首次取站，迟到旧站结果由已选站结果替代', async () => {
  const site = new DesktopPublicSite();
  const calls = [];
  let finishFirst;
  const keys = new FarmWeeklyGiftKeys(async url => {
    const host = new URL(url).hostname;
    calls.push(host);
    if (calls.length === 1) await new Promise(resolve => { finishFirst = resolve; });
    return { status: 200, body: Buffer.from(host) };
  }, site);
  const quiz = new TimeQuizAnswerService(async url => ({
    ok: new URL(url).hostname === 'bakad.qqfarmer.com.cn', text: async () => '2',
  }), site);
  const pending = keys.read();
  assert.equal((await quiz.lookup(title)).option, 2);
  finishFirst();
  assert.equal(await pending, 'bakad.qqfarmer.com.cn');
  assert.deepEqual(calls, ['ad.qqfarmer.com.cn', 'bakad.qqfarmer.com.cn']);
});

test('四站返回无效选项时等候下次题目查询', async () => {
  for (const response of ['0', '5', '3xx', '<html>3</html>']) {
    const service = new TimeQuizAnswerService(async () => ({ ok: true, text: async () => response }));
    assert.equal(await service.lookup(title), undefined);
  }
});

test('原版选站测速按主站 50ms 门槛决定是否测备站并切换优先顺序，首组失败后进入次组', async () => {
  // 0x767fb4–0x7681a5: primary <= 50ms skips backup probe; primary > 50ms probes backup and promotes strictly faster backup.
  const probed = [];
  const tried = [];
  const site = new DesktopPublicSite(undefined, undefined, async (host) => {
    probed.push(host);
    if (host === 'ad.qqfarmer.com.cn') return 80;
    if (host === 'bakad.qqfarmer.com.cn') return 20;
    if (host === 'ad.qqssq.com') return 45;
    return 10;
  });
  const service = new TimeQuizAnswerService(async (url) => {
    const host = new URL(url).hostname;
    tried.push(host);
    return { ok: host === 'ad.qqssq.com', text: async () => host === 'ad.qqssq.com' ? '4' : '' };
  }, site);
  const answer = await service.lookup(title);
  assert.equal(answer?.option, 4);
  assert.deepEqual(probed, ['ad.qqfarmer.com.cn', 'bakad.qqfarmer.com.cn', 'ad.qqssq.com']);
  assert.deepEqual(tried, ['bakad.qqfarmer.com.cn', 'ad.qqfarmer.com.cn', 'ad.qqssq.com']);
  assert.equal(site.current, 'ad.qqssq.com');
});

test('通过真正 CGI 客户端查询题目和提交服务选项，按原版字段回报并记奖励', async () => {
  const calls = [];
  const cgi = new CgiClient({ now: () => now * 1000, gtk: () => 0, uId: '700001', async fetch(url, init) {
    const target = new URL(url);
    const form = new URLSearchParams(init.body);
    calls.push([target.pathname, target.searchParams.get('act'), form.get('appid'), form.get('opt'), form.get('ans')]);
    const answer = { result: 1, pkg: [{ name: '银子', num: '024' }, null, { name: '种子', num: 0 }] };
    return Response.json({ ecode: '0', ...(target.pathname.endsWith('/query') ? { ...question, fin: 0 } : answer) });
  } }, { pacing: false });
  const reports = [];
  const quiz = new DesktopTimeQuiz(quizAnswers(async (...args) => { reports.push(args); return args.length === 1 ? 3 : undefined; }));
  const actions = [];
  await quiz.run({ cgi, now, onAction: (message) => actions.push(message) });
  assert.deepEqual(calls, [
    ['/cgi-bin/query', '2268001', '353', null, null], ['/cgi-bin/exchange', '2268002', '353', '3', null],
  ]);
  assert.deepEqual(reports, [[title], [title, 3]]);
  assert.deepEqual(actions, ['在时光农场NPC答题获得奖励：银子×024 种子×0 ']);
});

test('八小时边界才再查询，完成标志为真时既有结果只反馈一次', async () => {
  const reports = [];
  let reads = 0;
  const cgi = {
    async callNC() { reads++; return ok({ ...question, fin: true, opt: '4', result: '-1' }); },
    async callNCOnce() { assert.fail('已答题不提交'); },
  };
  const quiz = new DesktopTimeQuiz(quizAnswers(async (...args) => { reports.push(args); }));
  const run = (at) => quiz.run({ cgi, now: at, onAction: assert.fail });
  await run(now);
  await run(now + interval - 1);
  assert.equal(reads, 1);
  await run(now + interval);
  assert.equal(reads, 2);
  assert.deepEqual(reports, [[title, -4]]);
  quiz.reset();
  await run(now + interval);
  assert.equal(reads, 3);
  assert.deepEqual(reports, [[title, -4], [title, -4]]);
});

test('题目和提交分别按文本零确认，00 不能触发选项查询或结果反馈', async () => {
  const reports = [];
  let writes = 0;
  let reads = 0;
  const quiz = new DesktopTimeQuiz(quizAnswers(async (...args) => { reports.push(args); return 3; }));
  const cgi = {
    async callNC() { return ok({ ...question, fin: false, ecode: reads++ ? 0 : '00' }); },
    async callNCOnce() { writes++; return ok({ ecode: '00', result: 1 }); },
  };
  await quiz.run({ cgi, now, onAction: assert.fail });
  assert.deepEqual(reports, []);
  await quiz.run({ cgi, now: now + interval, onAction: assert.fail });
  assert.deepEqual(reports, [[title]]);
  assert.equal(writes, 1);
});

test('无服务选项不提交，回包未知不反馈，隔八小时回读确认后才反馈', async () => {
  let selected;
  let result = question;
  const reports = [];
  const writes = [];
  const quiz = new DesktopTimeQuiz(quizAnswers(async (...args) => { reports.push(args); return selected; }));
  const cgi = {
    async callNC() { return ok(result); },
    async callNCOnce(name, body) { writes.push([name, body.opt]); return unknown; },
  };
  const run = (at) => quiz.run({ cgi, now: at, onAction: assert.fail });
  await run(now);
  assert.deepEqual(writes, []);
  selected = 2;
  await run(now + interval);
  await run(now + interval + 1);
  assert.deepEqual(writes, [['NCTimeAnswerNPC', 2]]);
  assert.deepEqual(reports, [[title], [title]]);
  result = { ...question, fin: 1, result: '1', opt: 2 };
  await run(now + 2 * interval);
  assert.deepEqual(reports, [[title], [title], [title, 2]]);
  assert.equal(writes.length, 1);
});

test('问答返回授权或限频状态，旧会话等待中的选项不会用新会话提交', async () => {
  const expired = { ...unknown, authExpired: true };
  const limited = { ...unknown, freqCooldownUntil: now + 500 };
  const quiz = new DesktopTimeQuiz(quizAnswers(async () => 1));
  let read = expired;
  const cgi = { async callNC() { return read; }, async callNCOnce() { return limited; } };
  const run = (at) => quiz.run({ cgi, now: at, onAction: assert.fail });
  assert.equal(await run(now), expired);
  read = ok(question);
  assert.equal(await run(now + interval), limited);

  const { promise, resolve } = Promise.withResolvers();
  const waiting = new DesktopTimeQuiz(quizAnswers(() => promise));
  const pending = waiting.run({ cgi: { ...cgi, callNCOnce: assert.fail }, now, onAction: assert.fail });
  await Promise.resolve();
  waiting.reset();
  resolve(1);
  assert.equal(await pending, undefined);
});

test('暂停登录先检查时光问答，并发登录和随后开工共用同一次查询', async (t) => {
  const trace = [];
  const result = Promise.withResolvers();
  const asked = Promise.withResolvers();
  const cgi = {
    setPacing() {},
    callNC(action, body) { trace.push([action, body]); asked.resolve(); return result.promise; },
    callNCOnce(action, body) { trace.push([action, body]); return ok({ result: 1 }); },
  };
  const session = { loggedIn: true, uId: '700001', qq: '910001', now: () => now * 1000, authMode: () => 'oauth' };
  const worker = new AccountWorker(1, session, cgi, {}, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS,
    { ...GLOBAL_DEFAULTS, loginFarm: true, autoWorkAfterLogin: false });
  worker.startDesktopFarmCalendar = () => {};
  worker.runFarmTasks = async () => { trace.push('新手任务'); return true; };
  worker.initializeFarmFriendStartup = async () => true;
  worker.refreshDesktopJieqi = async () => {};
  worker.runDesktopFarmLoginDaily = async () => true;
  worker.farmEngine.timeQuiz = new DesktopTimeQuiz(quizAnswers(async (_title, feedback) => {
    if (feedback !== undefined) trace.push(['反馈', feedback]);
    else return 3;
  }));
  assert.equal(worker.canWork('farm'), false);
  const attempts = [worker.initializeDesktopFarmLogin(), worker.initializeDesktopFarmLogin()];
  await asked.promise;
  assert.deepEqual(trace, [['NCTimeAskNPC', { appid: 353 }]]);
  result.resolve(ok(question));
  await Promise.all(attempts);
  await worker.farmEngine.timeQuiz.run({ cgi, now, onAction: assert.fail });
  assert.deepEqual(trace, [['NCTimeAskNPC', { appid: 353 }], ['NCTimeAnswerNPC', { appid: 353, opt: 3 }],
    ['反馈', 3], '新手任务', '新手任务']);
});

test('等待时光问答选项期间关闭功能会撤销提交，仍保留八小时时钟', async () => {
  let enabled = true;
  let reads = 0;
  const lookup = Promise.withResolvers();
  const waiting = Promise.withResolvers();
  const quiz = new DesktopTimeQuiz(quizAnswers(async () => { waiting.resolve(); return lookup.promise; }));
  const cgi = { callNC: async () => { reads++; return ok(question); }, callNCOnce: assert.fail };
  const run = (at = now) => quiz.run({ cgi, now: at, active: () => enabled, onAction: assert.fail });
  const attempt = run();
  await waiting.promise;
  enabled = false;
  lookup.resolve(3);
  await attempt;
  enabled = true;
  await run(now + interval - 1);
  assert.equal(reads, 1);
});

test('农场工作通过问答设置门控，无已同步的时光首页或地块时也读取题目', async () => {
  const reads = [];
  const cgi = new Proxy({
    async callNC(name) { if (name === 'NCTimeAskNPC') reads.push(name); return unknown; },
  }, { get: (target, method) => target[method] ?? (async () => unknown) });
  const engine = new FarmEngine();
  const context = {
    uId: '900001', qq: '900001', cgi, gamedata: { timeGarden: {}, crop: () => undefined },
    farm: { ...FARM_DEFAULTS, autoAcceptFriends: false, closeLoginSign: true, timeAutoAnswerNpc: false },
    global: { ...GLOBAL_DEFAULTS, safeMode: true }, whiteList: new Set(),
    rawFarmIndex: null, rawTimeLands: [], rawFishList: [], rawWish: null, rawHive: null, rawEssence: null,
    nowSec: () => now, log() {}, noteAction() {}, onAuthExpired: assert.fail, onStrike: assert.fail,
  };
  assert.equal(await engine.runCycle(context), true);
  assert.deepEqual(reads, []);
  context.farm.timeAutoAnswerNpc = true;
  assert.equal(await engine.runCycle(context), true);
  assert.equal(await engine.runCycle(context), true);
  assert.deepEqual(reads, ['NCTimeAskNPC']);
});
