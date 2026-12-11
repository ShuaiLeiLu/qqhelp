import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { DesktopTimeLandGrowth } from '../src/workers/modules/timeLandGrowth.ts';

const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data }, raw: '', message: 'ok' });
const quote = ok({ res: { level: '2', timemoney: '1000', timeenergy: '5' } });
const home = (count = 1, timemoney = 1900, timeenergy = 5, level = 2) => ok({ res: {
  farmlandstatus: Array.from({ length: count }, (_, index) => ({ landid: index + 1, bitmap: 1 })),
  userinfo: { timemoney, timeenergy, level },
} });

test('时光扩地保留 900 银子，先完成扩地例程内的首页，再回到调用方首页', async () => {
  const calls = [];
  let lands = 1;
  const cgi = new CgiClient({ now: () => 1_800_000_000_000, gtk: () => 0, uId: '800001', async fetch(url, init) {
    const action = new URL(url).searchParams.get('act');
    const fields = new URLSearchParams(init.body);
    calls.push([action, fields.get('appid'), fields.get('target')]);
    if (action === 'index') return Response.json((lands === 1 ? home() : home(2, 900, 0)).data);
    if (action === 'newlandcond') return Response.json(quote.data);
    if (action === 'newland') { lands++; return Response.json(ok().data); }
    if (action === 'landupcond') return Response.json(ok({ landupconds: [] }).data);
    assert.fail(action);
  } });
  const observed = [];
  const actions = [];
  const result = await new DesktopTimeLandGrowth().run({
    cgi, options: { ...FARM_DEFAULTS, openTimeLand: true, open4Land: true },
    onHome: (data) => observed.push(data.res.farmlandstatus.length), onAction: (name) => actions.push(name),
    onSettled: async ({ lands }) => { calls.push(['settle', '353', lands.length]); return true; },
  });
  const request = (action) => [action, '353', null];
  const settled = ['settle', '353', 2];
  const readThread = ['index', 'newlandcond', 'landupcond'].map(request);
  assert.deepEqual(calls, [
    ...['index', 'newlandcond', 'newland'].map(request), ...readThread, settled, ...readThread, settled,
  ]);
  assert.deepEqual(observed, [2, 2]);
  assert.deepEqual(actions, ['时光农场扩地成功']);
  assert.equal(result.actions, 1);
  assert.equal(result.refreshPending, false);
  assert.equal(result.home.money, 900n);
});

test('扩地不超过 30 块，等级、能量、银子储备和明确报价均须满足', async () => {
  for (const [snapshot, offer, expectsQuote] of [
    [home(30), quote, false], [home(1, 1899), quote, true], [home(1, 1900, 4), quote, true],
    [home(1, 1900, 5, 1), quote, true], [home(), ok({ res: { level: 2, timeenergy: 5 } }), true],
  ]) {
    const calls = [];
    const result = await new DesktopTimeLandGrowth().run({
      cgi: {
        async getTimeSpace() { calls.push('index'); return snapshot; },
        async farmTimeNewLandCond() { calls.push('quote'); return offer; },
        async callNC(name) { calls.push(name); return ok({ landupconds: [] }); },
        callNCOnce: assert.fail,
      },
      options: { ...FARM_DEFAULTS, openTimeLand: true }, onAction: assert.fail,
    });
    assert.deepEqual(calls, ['index', ...(expectsQuote ? ['quote'] : []), 'NCTimeUpgradeCheck']);
    assert.deepEqual(result, { actions: 0, refreshPending: false });
  }
});

test('扩地费用取有符号低 32 位，升级保留银子报价的完整整数', async () => {
  const calls = [];
  let expanded = false;
  const client = new CgiClient({ now: () => 1_800_000_000_000, gtk: () => 0, uId: '800001', async fetch(url) {
    const action = new URL(url).searchParams.get('act');
    calls.push(action);
    if (action === 'index') {
      const fields = expanded ? '{"level":2,"timemoney":9007199254740992,"timeenergy":5}'
        : '{"level":4294967298,"timemoney":1900,"timeenergy":4294967301}';
      return new Response(`{"ecode":0,"res":{"userinfo":${fields},"farmlandstatus":[{"landid":1,"bitmap":1}]}}`);
    }
    if (action === 'newlandcond') return new Response(expanded ? '{"ecode":-1}'
      : '{"ecode":0,"res":{"level":2,"timemoney":4294968296,"timeenergy":5}}');
    if (action === 'newland') {
      expanded = true;
      return Response.json(ok().data);
    }
    if (action === 'landupcond') return new Response(
      '{"ecode":0,"landupconds":[{"target":8,"needlv":2,"needtimemoney":9007199254740993,"needenergy":5}]}',
    );
    assert.fail(action);
  } });
  client.setPacing(false);
  const result = await new DesktopTimeLandGrowth().run({
    cgi: client, options: { ...FARM_DEFAULTS, openTimeLand: true, open4Land: true }, onAction() {},
  });
  assert.deepEqual(calls, ['index', 'newlandcond', 'newland', 'index', 'newlandcond', 'landupcond', 'index', 'newlandcond', 'landupcond']);
  assert.equal(result.home.money, 9007199254740992n);
  assert.equal(result.actions, 1);
});

test('单独开启每档升级时只提交对应报价，扩地开关独立', async () => {
  for (const [key, expected] of [['open1Land', 1], ['open2Land', 2], ['open3Land', 4], ['open4Land', 8]]) {
    const submitted = [];
    const cgi = {
      async getTimeSpace() { return home(); },
      async callNC() {
        const targets = submitted.length ? [] : [8, 1, 4, 2];
        return ok({ landupconds: targets.map(target => ({ target, needlv: 1, needenergy: 1, needtimemoney: 1 })) });
      },
      async callNCOnce(name, { target }) { assert.equal(name, 'NCTimeUpgrade'); submitted.push(target); return ok(); },
    };
    await new DesktopTimeLandGrowth().run({ cgi, options: { ...FARM_DEFAULTS, [key]: true }, onAction() {} });
    assert.deepEqual(submitted, [expected]);
  }
});

test('时光升级按服务报价顺序且共用首页资源，重复报价仍由服务端判断', async () => {
  const calls = [];
  let checked = false;
  const cgi = {
    async getTimeSpace() { calls.push('home'); return home(10, 2000, 31, 7); },
    async callNC(name) {
      calls.push(name);
      if (checked) return ok({ landupconds: [] });
      checked = true;
      const cost = (target, needtimemoney, needenergy = 5, needlv = 1) => ({ target, needtimemoney, needenergy, needlv });
      return ok({ landupconds: [cost(8, 1000), cost(3, 0), cost(4, 1500), cost(2, 800), cost(1, 0, 0, 8), cost(8, 1)] });
    },
    async callNCOnce(name, params) {
      calls.push([name, params.target]);
      return params.target === 4 ? ok({ ecode: '00' }) : ok({ res: { timemoney: 0, timeenergy: 0 } });
    },
  };
  const notices = [];
  const result = await new DesktopTimeLandGrowth().run({
    cgi, options: { ...FARM_DEFAULTS, open1Land: true, open2Land: true, open3Land: true, open4Land: true },
    onAction: (name) => notices.push(name),
  });
  assert.deepEqual(calls, [
    'home', 'NCTimeUpgradeCheck', ['NCTimeUpgrade', 8], ['NCTimeUpgrade', 4], ['NCTimeUpgrade', 2],
    ['NCTimeUpgrade', 8], 'home', 'NCTimeUpgradeCheck',
  ]);
  assert.deepEqual(notices, ['时光农场升级至 4 级土地', '时光农场升级至 2 级土地', '时光农场升级至 4 级土地']);
  assert.equal(result.actions, 3);
  assert.equal(result.refreshPending, false);
});

test('确认扩地后首页持续返回原样，保留内外回读并只提交一次', async () => {
  const calls = [];
  let count = 0;
  const result = await new DesktopTimeLandGrowth().run({
    cgi: {
      async getTimeSpace() { calls.push('index'); return home(); },
      async farmTimeNewLandCond() { calls.push('quote'); return quote; },
      async callNCOnce(name) {
        calls.push(name);
        assert.equal(++count, 1);
        return ok();
      },
      async callNC(name) { calls.push(name); return ok({ landupconds: [] }); },
    },
    options: { ...FARM_DEFAULTS, openTimeLand: true }, onAction() {},
  });
  assert.deepEqual(calls, ['index', 'quote', 'NCTimeOpenLand', ...Array(2).fill(['index', 'quote', 'NCTimeUpgradeCheck']).flat()]);
  assert.equal(result.actions, 1);
  assert.equal(result.refreshPending, false);
});

test('从 27 块扩到 30 块后汇入已解析地块，返回时补齐各外层首页', async () => {
  const calls = [];
  const observed = [];
  let count = 27;
  const result = await new DesktopTimeLandGrowth().run({
    cgi: {
      async getTimeSpace() {
        calls.push('index');
        return home(count, 900 + (30 - count) * 1000, (30 - count) * 5);
      },
      async farmTimeNewLandCond() { calls.push('newlandcond'); return quote; },
      async callNCOnce(name) { calls.push(name); count++; return ok(); },
      async callNC(name) { calls.push(name); return ok({ landupconds: [] }); },
    },
    options: { ...FARM_DEFAULTS, openTimeLand: true },
    onHome: data => observed.push(data.res.farmlandstatus.length),
    onAction() {},
  });
  const expansion = ['newlandcond', 'NCTimeOpenLand', 'index'];
  const outer = ['index', 'NCTimeUpgradeCheck'];
  assert.deepEqual(calls, [
    'index', ...expansion, ...expansion, ...expansion, 'newlandcond', 'NCTimeUpgradeCheck', ...outer, ...outer, ...outer,
  ]);
  assert.deepEqual(observed, [30, 30, 30, 30]);
  assert.equal(result.actions, 3);
  assert.equal(result.refreshPending, false);
  assert.equal(result.home.lands.length, 30);
});

test('扩地内层首页被拒绝时仍执行调用方回读', async () => {
  const calls = [];
  let reads = 0;
  const result = await new DesktopTimeLandGrowth().run({
    cgi: {
      async getTimeSpace() {
        calls.push('index');
        if (++reads === 2) return ok({ ecode: -7 });
        return reads === 1 ? home() : home(2, 900, 0);
      },
      async farmTimeNewLandCond() { calls.push('quote'); return quote; },
      async callNCOnce(name) { calls.push(name); return ok(); },
      async callNC(name) { calls.push(name); return ok({ landupconds: [] }); },
    },
    options: { ...FARM_DEFAULTS, openTimeLand: true }, onAction() {},
  });
  assert.deepEqual(calls, ['index', 'quote', 'NCTimeOpenLand', 'index', 'index', 'quote', 'NCTimeUpgradeCheck']);
  assert.equal(result.actions, 1);
  assert.equal(result.refreshPending, false);
  assert.equal(result.home.lands.length, 2);
});

test('升级回读取得新位值和任务后，同轮重新按服务条件升级', async () => {
  const calls = [];
  let bitmap = 1;
  const result = await new DesktopTimeLandGrowth().run({
    cgi: {
      async getTimeSpace() {
        calls.push(['index', bitmap]);
        const reply = home(2);
        reply.data.res.farmlandstatus[0].bitmap = bitmap;
        reply.data.res.tasks = [{ id: bitmap }];
        return reply;
      },
      async callNC(name) {
        calls.push(name);
        return ok({ landupconds: bitmap < 4 ? [{ target: bitmap * 2, needlv: 2, needenergy: 5, needtimemoney: 1000 }] : [] });
      },
      async callNCOnce(name, { target }) { calls.push([name, target]); bitmap = target; return ok(); },
    },
    options: { ...FARM_DEFAULTS, open2Land: true, open3Land: true },
    onAction() {},
  });
  assert.deepEqual(calls, [
    ['index', 1], 'NCTimeUpgradeCheck', ['NCTimeUpgrade', 2],
    ['index', 2], 'NCTimeUpgradeCheck', ['NCTimeUpgrade', 4], ['index', 4], 'NCTimeUpgradeCheck',
  ]);
  assert.equal(result.actions, 2);
  assert.equal(result.refreshPending, false);
  assert.deepEqual(result.home.tasks, [{ id: 4 }]);
});

test('运行中暂停或授权切换不提交扩地；结果未知的升级停止后续写入', async () => {
  const calls = [];
  const unknown = { ok: false, data: null, raw: '', message: '回包超时' };
  const cgi = {
    async getTimeSpace() { return home(); },
    async farmTimeNewLandCond() { return quote; },
    async callNC() { return ok({ landupconds: [8, 4].map((target) => ({ target, needlv: 1, needenergy: 1, needtimemoney: 500 })) }); },
    async callNCOnce(name, { target }) { calls.push([name, target]); return unknown; },
  };
  const growth = new DesktopTimeLandGrowth();
  await growth.run({ cgi, options: { ...FARM_DEFAULTS, openTimeLand: true }, canWrite: () => false, onAction: assert.fail });
  assert.deepEqual(calls, []);
  const result = await growth.run({ cgi, options: { ...FARM_DEFAULTS, open3Land: true, open4Land: true }, onAction: assert.fail });
  assert.deepEqual(calls, [['NCTimeUpgrade', 8]]);
  assert.deepEqual(result, { actions: 0, refreshPending: true, stopped: unknown });
});

test('账号主循环和融合入口同时检查扩地时只执行一条写入链', async () => {
  const calls = [];
  const ready = Promise.withResolvers();
  const growth = new DesktopTimeLandGrowth();
  let opened = false;
  const run = () => growth.run({
    cgi: {
      async getTimeSpace() { calls.push('home'); return opened ? home(2, 900, 0) : ready.promise; },
      async farmTimeNewLandCond() { calls.push('quote'); return quote; },
      async callNCOnce(name) { calls.push(name); opened = true; return ok(); },
      async callNC(name) { calls.push(name); return ok({ landupconds: [] }); },
    },
    options: { ...FARM_DEFAULTS, openTimeLand: true }, onAction() {},
  });
  const background = run();
  const manual = run();
  ready.resolve(home());
  assert.deepEqual(await background, await manual);
  assert.deepEqual(calls, ['home', 'quote', 'NCTimeOpenLand', 'home', 'quote', 'NCTimeUpgradeCheck', 'home', 'quote', 'NCTimeUpgradeCheck']);
});
