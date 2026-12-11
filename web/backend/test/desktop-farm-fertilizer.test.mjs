import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { DesktopFarmFertilizer } from '../src/workers/modules/desktopFarmFertilizer.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const start = Date.parse('2026-12-07T19:30:00+08:00') / 1000;
const ownerId = '80000000000000009';
const qq = '910009';
const toolRows = [
  { type: 3, tId: 1, tName: '普通化肥', effect: 600 },
  { type: 3, tId: 2, tName: '高速化肥', effect: 1200 },
  { type: 3, tId: 3, tName: '有机化肥', effect: 900 },
  { type: 3, tId: 31, tName: '点券化肥（小）', effect: 60 },
  { type: 3, tId: 32, tName: '点券化肥（大）', effect: 1600 },
  { type: 3, tId: 9107, tName: '高速化肥礼包', effect: 0 },
  { type: 24, tId: 2, tName: '高级鱼食', effect: 1200 },
];
const tools = (...pairs) => pairs.map(([tId, amount]) => ({ type: 3, tId, amount }));
const seed = (id) => ({
  id, name: `作物 ${id}`, growthStageSeconds: [300, 600, 900, 1800, 3000, 3000],
  lastGrowthStage: 5, matureSeconds: 3000, seedLand: 0,
  ...(id === 2 ? { seedCouponPrice: 50 } : id === 3 ? { organicSeed: true } : {}),
});
const plot = (id, elapsed, rest) => ({ a: id, b: 3, q: start - elapsed, ...rest });

function scenario({ lands, toolBag = tools([1, 20], [2, 1], [31, 1], [32, 1]), replies = [],
  options, user = {}, seasonal = [], toolCatalog = toolRows }) {
  const requests = [];
  const notes = [];
  const workerNotes = [];
  let now = start;
  const initial = { user: { uId: ownerId, ...user }, farmlandStatus: lands };
  let snapshot = initial;
  const session = {
    qq, uId: ownerId, loggedIn: true, now: () => now * 1000, farmNow: () => now * 1000,
    hasCredentials: () => true, authMode: () => 'oauth', gtk: () => '1234',
    async fetch(address, init) {
      const url = new URL(address);
      const act = url.searchParams.get('act');
      const form = Object.fromEntries(new URLSearchParams(init.body));
      requests.push({ act, form, url });
      if (act === 'run') return Response.json(snapshot);
      if (act === 'getTools') return Response.json(toolCatalog);
      if (act === 'getUserSeed') return Response.json(toolBag);
      if (act === 'fertilize') {
        const response = replies.length ? replies.shift() : { code: 1 };
        if (response === 'unreadable') return new Response('connection lost');
        return Response.json(response);
      }
      return Response.json({ ecode: -5 });
    },
  };
  const cgi = new CgiClient(session, '');
  cgi.setPacing(false);
  const configuration = { ...FARM_DEFAULTS, fertilizeRule: 'everyStage', ...options };
  const state = new DesktopFarmFertilizer();
  const context = {
    cgi, options: configuration, home: initial, ownerId, qq, now: () => now, crop: seed,
    seasonal: (id) => seasonal.includes(id), current: (candidate) => candidate === snapshot && session.loggedIn,
    check: reply => !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil,
    refreshHome: async () => snapshot = (await cgi.getFarmIndex()).data,
    onAction: (label) => notes.push(label),
  };
  const worker = new AccountWorker(1, session, cgi, { crop: seed }, { push: (...args) => workerNotes.push(args) },
    configuration, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false });
  const puts = () => requests.filter(({ act }) => act === 'fertilize').map(({ form }) => [Number(form.place), Number(form.tId)]);
  return {
    state, initial, worker, workerNotes, requests, notes, context, puts,
    latest: () => snapshot, advance: (seconds) => { now += seconds; },
    adopt: (next) => { snapshot = next; },
    run: () => state.run({ ...context, home: snapshot }),
  };
}

test('普通肥和点券肥分批巡检，按顺序消耗背包，分别读主页和背包', async () => {
  const run = scenario({
    lands: [
      plot(1, 50), plot(1, 55, { o: 1 }), plot(2, 100), plot(3, 100),
      plot(4, 100), plot(1, 100, { vip: 1 }), ...Array.from({ length: 7 }, () => plot(1, 50)),
      plot(2, 1900),
    ],
    seasonal: [4], options: { firstToolPriority: '2', useDqTool: true },
  });
  await run.run();
  assert.deepEqual(run.puts(), [[0, 2], [6, 1], [7, 1], [8, 1], [9, 1], [10, 1], [11, 1], [12, 1], [2, 31], [13, 32]]);
  assert.deepEqual(run.requests.map(({ act }) => act).filter(act => act !== 'fertilize'),
    ['getTools', 'getUserSeed', 'run', 'getUserSeed', 'run', 'getUserSeed']);
  for (const { form, url } of run.requests.filter(({ act }) => act === 'fertilize')) {
    assert.equal(url.pathname, '/cgi-bin/cgi_farm_plant');
    assert.equal(url.hostname, 'nc.qzone.qq.com');
    assert.equal(url.searchParams.get('mod'), 'farmlandstatus');
    assert.equal(url.searchParams.get('g_tk'), '1234');
    assert.equal(form.__gact, '1007002');
    assert.equal(form.ownerId, ownerId);
    assert.equal(form.uIdx, ownerId);
    assert.equal(form.uinY, qq);
    assert.ok(form.farmKey);
  }
  assert.equal(run.notes.length, 10);
});

test('普通和点券施肥按完整整数一确认，成功日志使用一基地号和肥料名', async () => {
  const f = scenario({ lands: [plot(1, 50), plot(2, 100)], options: { firstToolPriority: '2', useDqTool: true },
    replies: [{ code: '$1' }, { code: true }] });
  await f.run();
  assert.deepEqual(f.notes, ['对自己农场第 [1] 块地施肥 [高速化肥]', '对自己农场第 [2] 块地施肥 [点券化肥（小）]']);
  const rejected = scenario({ lands: [plot(1, 50)], replies: [{ code: '4294967297' }] });
  await rejected.run();
  assert.deepEqual(rejected.notes, []);
  assert.deepEqual(rejected.requests.map(r => r.act), ['getTools', 'getUserSeed', 'fertilize', 'run', 'getUserSeed']);
});

test('普通肥被拒后继续同批并回读，点券肥单独被拒时不触发批次回读', async () => {
  const run = scenario({ lands: [plot(1, 40), plot(1, 50), plot(2, 60)],
    toolBag: tools([1, 1], [31, 1]), options: { useDqTool: true },
    replies: [{ code: 0 }, { code: 1 }, { code: 0 }] });
  await run.run();
  assert.deepEqual(run.puts(), [[0, 1], [1, 1], [2, 31]]);
  assert.deepEqual(run.notes, ['对自己农场第 [2] 块地施肥 [普通化肥]']);
  assert.deepEqual(run.requests.map(r => r.act), [
    'getTools', 'getUserSeed', 'fertilize', 'fertilize', 'run', 'getUserSeed', 'fertilize',
  ]);
});

test('普通施肥用完整的已施肥阶段和低位背包数量选地及扣库存', async () => {
  const run = scenario({ lands: [plot(1, 30, { o: '9007199254740993' }), plot(1, 40, { o: '$1' }), plot(1, 50), plot(1, 60)],
    toolCatalog: [{ type: '4294967299', tId: 1, tName: '错误条目', effect: 1200 },
      { type: '$3', tId: '4294967297', tName: '普通化肥', effect: '4294967896' }],
    toolBag: [{ type: '4294967299', tId: '9007199254740993', amount: '4294967297' }] });
  await run.run();
  assert.deepEqual(run.puts(), [[2, 1]]);
  assert.deepEqual(run.notes, ['对自己农场第 [3] 块地施肥 [普通化肥]']);
});

test('关闭点券肥时跳过点券作物，普通作物仍使用指定的优先肥', async () => {
  const run = scenario({
    lands: [plot(2, 100), plot(1, 50)],
    options: { firstToolPriority: '2', useDqTool: false },
  });
  await run.run();
  assert.deepEqual(run.puts(), [[1, 2]]);
});

test('普通施肥只检查最终选中的肥料类别，背包首条点券肥不挡已指定的普通肥', async () => {
  const run = scenario({ lands: [plot(1, 50), plot(1, 2500)], toolBag: tools([31, 20], [2, 2]),
    options: { firstToolPriority: '2' } });
  await run.run();
  assert.deepEqual(run.puts(), [[0, 2], [1, 2]]);

  const rejected = scenario({ lands: [plot(1, 50)], toolBag: tools([2, 1], [31, 1]),
    options: { firstToolPriority: '31' } });
  await rejected.run();
  assert.deepEqual(rejected.puts(), []);
});

test('收获前按肥料减时选择优先肥、回退普通肥或等待，年费黄钻允许最后半段使用普通肥', async () => {
  const lands = [1200, 1000, 720, 719, 600, 300, 299].map(remaining => plot(1, 3000 - remaining));
  const priority = scenario({ lands, options: { fertilizeRule: 'beforeHarvest', firstToolPriority: '高速化肥' },
    toolBag: tools([1, 20], [2, 20]) });
  await priority.run();
  assert.deepEqual(priority.puts(), [[1, 2], [2, 2], [4, 1], [5, 1], [6, 1]]);
  const plain = scenario({ lands, options: { fertilizeRule: 'beforeHarvest' } });
  await plain.run();
  assert.deepEqual(plain.puts(), [[4, 1]]);
  const annual = scenario({ lands, user: { yellowstatus: '2' }, options: { fertilizeRule: 'beforeHarvest' } });
  await annual.run();
  assert.deepEqual(annual.puts(), [[4, 1], [5, 1], [6, 1]]);
});

test('失效的正优先肥编号不触发一号肥的半时长限制', async () => {
  const lands = [plot(1, 3000 - 299)];
  for (const [id, expected] of [['999999', [[0, 1]]], ['1', []]]) {
    const f = scenario({ lands, options: { fertilizeRule: 'beforeHarvest', firstToolPriority: id } });
    await f.run();
    assert.deepEqual(f.puts(), expected);
  }
});

test('普通肥半时长窗口按完整黄钻状态判定，库存缓存命中时也用同一规则', async () => {
  for (const [yellowstatus, annual] of [['$2', true], [2.5, true], ['4294967298', false], [true, false]]) {
    const f = scenario({ lands: [plot(1, 3000 - 299)], options: { fertilizeRule: 'beforeHarvest' } });
    await f.run();
    assert.deepEqual(f.puts(), []);
    const home = { ...f.initial, user: { ...f.initial.user, yellowstatus } };
    f.adopt(home);
    assert.equal(f.state.due({ ...f.context, home }), annual);
    await f.run();
    assert.deepEqual(f.puts(), annual ? [[0, 1]] : []);
  }
});

test('按土地加速和换季计算实际阶段，点券肥每阶段与收获前分别应用窗口', async () => {
  const lands = [plot(2, 1090, { bitmap2: 8, o: 4 }), plot(2, 111, { j: 1, o: 2 }),
    plot(2, 1900), plot(2, 2940, { o: 4 })];
  const every = scenario({ lands, options: { useDqTool: true }, toolBag: tools([31, 20]) });
  await every.run();
  assert.deepEqual(every.puts(), [[1, 31], [2, 31], [3, 31]]);
  const before = scenario({ lands, options: { fertilizeRule: 'beforeHarvest', useDqTool: true }, toolBag: tools([31, 20]) });
  await before.run();
  assert.deepEqual(before.puts(), [[3, 31]]);
});

test('首页生长状态触发目录阶段计算，换季后超出最后阶段仍跳过', async () => {
  const run = scenario({ lands: [
    ...[0, 6, 7, 8, -1].map(b => plot(1, 100, { b, j: 1, o: 2 })),
    plot(1, 3001, { b: 8, j: 1, o: 2 }),
    plot(0, 100, { b: 8 }),
  ], toolBag: tools([1, 5]) });
  run.context.crop = id => ({ ...seed(id), matureSeconds: 3100,
    growthStageSeconds: [300, 600, 900, 1800, 3100, 3100] });
  await run.run();
  assert.deepEqual(run.puts(), [[3, 1], [4, 1]]);
});

test('普通菜地用 bitmap2 计算施肥阶段，忽略同一行的 bitmap', async () => {
  const run = scenario({ lands: [
    plot(1, 250, { bitmap: 8, bitmap2: 0, o: 1 }),
    plot(1, 250, { bitmap: 0, bitmap2: 8, o: 1 }),
    plot(1, 250, { bitmap: 8, o: 1 }),
  ], toolBag: tools([1, 5]) });
  await run.run();
  assert.deepEqual(run.puts(), [[1, 1]]);
});

test('健康模式跨午夜暂停普通肥，点券肥独立；优先肥列表按原版名称过滤', async () => {
  const run = scenario({
    lands: [plot(1, 110), plot(2, 100)], options: { useDqTool: true },
    user: { healthMode: { set: true, beginTime: start - 86400, endTime: start + 86400, time: '22:00' } },
  });
  run.advance(5 * 3600);
  run.adopt({ ...run.initial, farmlandStatus: [plot(1, -5 * 3600 + 110), plot(2, -5 * 3600 + 100)] });
  assert.deepEqual(await run.state.choices(run.context.cgi, run.context.check),
    { rows: [{ id: 1, name: '普通化肥' }, { id: 2, name: '高速化肥' }] });
  await run.run();
  assert.deepEqual(run.puts(), [[1, 31]]);
});

test('健康模式从首尾各两位读时分，八小时结束时刻仍暂停普通肥', async () => {
  for (const [time, delta, expected] of [
    ['1130', 0, []], ['11:30', 1, [[0, 1]]], ['19:59:00', 0, []], ['19:xx', 0, []],
  ]) {
    const run = scenario({ lands: [plot(1, 50)], user: {
      healthMode: { set: true, beginTime: start - 86400, endTime: start + 86400, time },
    } });
    run.advance(delta);
    await run.run();
    assert.deepEqual(run.puts(), expected, time);
  }
});

test('未知施肥暂停批次并重读库存，普通肥失败的重查边界为十五分钟', async () => {
  const run = scenario({ lands: [plot(1, 40), plot(1, 50)], replies: ['unreadable'] });
  await run.run();
  assert.deepEqual(run.puts(), [[0, 1]]);
  assert.equal(run.requests.filter(({ act }) => act === 'run').length, 1);
  await run.run();
  assert.deepEqual(run.puts(), [[0, 1], [1, 1]]);
  run.advance(900);
  await run.run();
  assert.ok(run.puts().slice(2).every(([index]) => index !== 0));
  run.advance(1);
  await run.run();
  assert.ok(run.puts().slice(2).some(([index]) => index === 0));
});

test('普通菜地独立时钟按减时到点施肥，停止后无写入，下一作物阶段可再次施肥', async () => {
  const run = scenario({ lands: [plot(1, 2399)], options: { fertilizeRule: 'beforeHarvest' } });
  const { worker } = run;
  worker.scheduleLoops = () => {};
  worker.smallLoop = async () => {};
  worker.rememberOwnFarmHome(run.initial);
  worker.start('farm');
  await worker.checkDesktopFarmLandClock();
  assert.deepEqual(run.puts(), []);
  run.advance(1);
  await worker.checkDesktopFarmLandClock();
  assert.deepEqual(run.puts(), [[0, 1]]);
  run.advance(1);
  await worker.checkDesktopFarmLandClock();
  assert.deepEqual(run.puts(), [[0, 1]]);
  worker.stop('farm');
  worker.rememberOwnFarmHome({ ...run.latest(), farmlandStatus: [plot(1, 2401)] });
  await worker.checkDesktopFarmLandClock();
  assert.deepEqual(run.puts(), [[0, 1]]);

  const stages = scenario({ lands: [plot(1, 300)] });
  await stages.run();
  stages.advance(1);
  await stages.run();
  assert.deepEqual(stages.puts(), [[0, 1], [0, 1]]);
});
