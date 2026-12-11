import assert from 'node:assert/strict';
import { mkdtempSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { openDb } from '../src/db.ts';
import { test } from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { SharkSeedEssenceRunner } from '../src/shark/seedEssence.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { essencePickerRows, parseEssenceSlots, runEssenceMenuAction, runNativeSeedEssence } from '../src/workers/modules/seedEssence.ts';

const now = 1_700_000_000;
const success = (data = {}) => ({ ok: true, data: { ecode: 0, ...data }, raw: '', message: 'ok' });
const unknown = { ok: false, data: null, raw: '', message: '未确认' };
const slot = (box, cid = 0, finish = 0) => ({ box, cid, plant_time: finish });
const seed = (cId, amount, more = {}) => ({ cId, amount, type: 1, show: 0, ...more });
const crop = (id, level, totalGrowSeconds, more = {}) => ({
  id, level, totalGrowSeconds, name: `种子 ${id}`, harvestNum: 1, output: 10, ...more,
});
const rec = (cId, harvestNumber) => ({ cId, harvestNumber });

function nativeFixture({ options, slots = [], quantity = 0, crops = [], seeds = [], history = [], seasonal = [],
  homeFlags = {}, writeOverride, seedLocked } = {}) {
  const calls = [];
  const updates = [];
  const actions = [];
  let data = { list: slots, num: quantity, ...homeFlags };
  return {
    calls, updates, actions,
    writes: () => calls.filter(([action]) => /^NCFuse(Plant|Harvest|Sale)$/.test(action)),
    run: (timerOnly = false) => runNativeSeedEssence({
      cgi: {
        async getEssenceIndex() { calls.push(['NCFuseHome']); return success(data); },
        async seedList() { calls.push(['seedList']); return { ...success(), data: seeds }; },
        async callNC(name, params) { calls.push([name, params]); return success({ seedList: seasonal.map((id) => ({ id })) }); },
        async getAllInfo() { calls.push(['getAllInfo']); return success({ repertory: history }); },
        async callNCOnce(name, params) {
          calls.push([name, params]);
          const override = writeOverride?.(name, params);
          if (override) return override;
          if (name === 'NCFuseSale') data = { ...data, num: data.num - params.num };
          else {
            const planted = name === 'NCFusePlant';
            const list = data.list.map((row) => row.box !== params.box ? row : slot(row.box, params.cid ?? 0, planted ? now + 3600 : 0));
            data = { ...data, list, num: data.num + (planted ? 0 : 60) };
          }
          return success();
        },
      },
      gamedata: { crop: (id) => crops.find((row) => row.id === id) },
      options: { ...FARM_DEFAULTS, ...options }, snapshot: data, now: () => now, seedLocked, timerOnly,
      onHome: (home) => updates.push(home), onAction: message => actions.push(message),
    }),
  };
}

test('桌面原版五种提取模式依据种子库存、图鉴和选中项，发送 act=plant', async () => {
  const rows = {
    slots: [slot(0)],
    crops: [
      crop(10001, 20, 70), crop(10002, 10, 90), crop(10003, 30, 110),
      crop(10004, 1, 500), crop(10005, 1, 500), crop(10006, 1, 500, { shopVisible: true }),
      crop(10007, 1, 500), crop(10008, 1, 500, { hybridStar: 1 }),
    ],
    seeds: [
      seed(10001, 4), seed(10002, 8), seed(10003, 6), seed(10004, 25), seed(10005, 25, { saleLock: 1 }),
      seed(10006, 25), seed(10007, 25), seed(10008, 25),
    ],
    history: [rec(10001, 110), rec(10002, 45), rec(10003, 75), rec(10004, 160), rec(10005, 150), rec(10006, 160), rec(10008, 160)],
    seasonal: [10004],
  };
  for (const [mode, cid] of [
    ['只用已3星种子', 10001], ['等级最低种子', 10002], ['数量最多种子', 10002], ['成熟时间最长种子', 10003],
    ['只下面打钩的种子', 10008],
  ]) {
    const f = nativeFixture({ ...rows, options: { autoFuse: true, fuseMode: mode, fuseSeedId: 10008 } });
    await f.run();
    assert.deepEqual(f.writes(), [['NCFusePlant', { act: 'plant', box: 0, cid }]], mode);
    assert.deepEqual(f.actions, [`开始提取种子精华 消耗[种子 ${cid}]×1`], mode);
  }
  const locked = nativeFixture({ ...rows, options: { autoFuse: true, fuseMode: '只下面打钩的种子', fuseSeedId: 10005 } });
  await locked.run();
  assert.deepEqual(locked.writes(), []);
  const plantLock = nativeFixture({ ...rows, seeds: [seed(10008, 5, { isLock: 2 })],
    options: { autoFuse: true, fuseMode: '只下面打钩的种子', fuseSeedId: 10008 } });
  await plantLock.run();
  assert.deepEqual(plantLock.writes(), []);
  for (const kind of ['plant', 'sell']) {
    const desktopLock = nativeFixture({ ...rows,
      options: { autoFuse: true, fuseMode: '只下面打钩的种子', fuseSeedId: 10008 },
      seedLocked: (checkedKind, cId) => checkedKind === kind && cId === 10008,
    });
    await desktopLock.run();
    assert.deepEqual(desktopLock.writes(), [], kind);
  }
});

test('关闭自动投放仍可收取并出售，出售量依据收取后的工作台余额', async () => {
  const f = nativeFixture({
    options: { autoFuse: false, autoSaleFuse: true, autoSaleFuseKeep: 200 }, quantity: 180,
    slots: [slot(3, 10001, now - 1), slot(4, 10002, now)],
  });
  await f.run();
  assert.deepEqual(f.calls, [
    ['NCFuseHome'], ['NCFuseHarvest', { box: 3 }], ['NCFuseHome'], ['NCFuseSale', { num: 40 }], ['NCFuseHome'],
  ]);
  assert.equal(f.updates.at(-1).num, 200);
});

test('工作台和写入区分文本零与异常成功码，投放拒绝后回读种子及工作台', async () => {
  for (const ecode of ['00', '-0', null]) {
    const home = nativeFixture({ quantity: 241, homeFlags: { ecode }, options: { autoSaleFuse: true, autoSaleFuseKeep: 200 } });
    await home.run();
    assert.deepEqual(home.calls, [['NCFuseHome']]);
    assert.deepEqual(home.updates, []);
  }
  for (const ecode of ['0', '00', '-0']) {
    const writeOverride = () => success({ ecode });
    const plant = nativeFixture({ slots: [slot(2)], seeds: [seed(11, 1)], crops: [crop(11, 1, 60)],
      options: { autoFuse: true, fuseMode: '只下面打钩的种子', fuseSeedId: 11 }, writeOverride });
    const harvest = nativeFixture({ slots: [slot(3, 11, now - 1)], writeOverride });
    const sale = nativeFixture({ quantity: 241, options: { autoSaleFuse: true, autoSaleFuseKeep: 200 }, writeOverride });
    for (const f of [plant, harvest, sale]) {
      await f.run();
      assert.equal(f.actions.length, ecode === '0' ? 1 : 0);
    }
    assert.deepEqual(plant.calls.slice(3), [['NCFusePlant', { act: 'plant', box: 2, cid: 11 }],
      ...(ecode === '0' ? [] : [['seedList']]), ['NCFuseHome']]);
    assert.deepEqual(harvest.calls, [['NCFuseHome'], ['NCFuseHarvest', { box: 3 }], ['NCFuseHome']]);
    assert.deepEqual(sale.calls, [['NCFuseHome'], ['NCFuseSale', { num: 41 }], ...(ecode === '0' ? [['NCFuseHome']] : [])]);
  }
});

test('精华收取回包按文本显示新增数量，缺成功码仍回读工作台', async () => {
  for (const [raw, text] of [
    ['{"ecode":0.5,"add":2.5}', '2'], ['{"ecode":"0","add":"002"}', '002'],
    ['{"ecode":0,"add":9007199254740999}', '9007199254740999'], ['{"add":10}', undefined],
  ]) {
    const calls = [];
    const logs = [];
    const snapshot = { ecode: 0, list: [slot(3, 11, now - 1)], num: 0 };
    const cgi = new CgiClient({ now: () => now * 1000, gtk: () => '', async fetch(url) {
      const act = new URL(url).searchParams.get('act');
      calls.push(act);
      return act === 'index' ? Response.json(snapshot) : new Response(raw);
    } });
    await runNativeSeedEssence({ cgi, snapshot, gamedata: { crop() {} }, options: FARM_DEFAULTS,
      timerOnly: true, now: () => now, onAction: message => logs.push(message) });
    assert.deepEqual(calls, ['index', 'harvest', 'index']);
    assert.deepEqual(logs, text === undefined ? [] : [`提取种子精华成功 种子精华+${text}`]);
  }
});

test('独立计时收取后按工作台顺序先补空槽再出售超额精华', async () => {
  const f = nativeFixture({ slots: [slot(3, 11, now - 1)], seeds: [seed(12, 1)], crops: [crop(12, 1, 60)],
    quantity: 180, options: { autoFuse: true, fuseMode: '只下面打钩的种子', fuseSeedId: 12,
      autoSaleFuse: true, autoSaleFuseKeep: 200 } });
  await f.run(true);
  assert.deepEqual(f.writes(), [
    ['NCFuseHarvest', { box: 3 }], ['NCFusePlant', { act: 'plant', box: 3, cid: 12 }], ['NCFuseSale', { num: 40 }],
  ]);
  assert.equal(f.updates.at(-1).num, 200);
  assert.equal(f.updates.at(-1).list[0].cid, 12);
});

test('精华余额达到保留量时不出售，超出一个只出售一个', async () => {
  for (const quantity of [199, 200, 201]) {
    const f = nativeFixture({ quantity, options: { autoFuse: false, autoSaleFuse: true, autoSaleFuseKeep: 200 } });
    await f.run();
    assert.deepEqual(f.writes(), quantity === 201 ? [['NCFuseSale', { num: 1 }]] : [], String(quantity));
  }
});

test('精华出售按原版 32 位差值筛选数量', async () => {
  for (const [quantity, sale] of [['$c9', 1], ['4294967496', 0], ['4294967497', 1],
    ['2147483848', 0], ['2147483648', 2147483448]]) {
    const f = nativeFixture({ quantity, options: { autoSaleFuse: true, autoSaleFuseKeep: 200 } });
    await f.run();
    assert.deepEqual(f.writes(), sale ? [['NCFuseSale', { num: sale }]] : [], quantity);
  }
});

test('精华自动出售通过实际表单仅提交超额数量，成功后回读余额', async () => {
  const requests = [];
  const updates = [];
  const snapshot = { list: [], num: 243 };
  const cgi = new CgiClient({
    now: () => now * 1000, gtk: () => '',
    async fetch(url, init) {
      const { pathname, searchParams } = new URL(url);
      const act = searchParams.get('act');
      requests.push([pathname, act, new URLSearchParams(init.body).get('num')]);
      return Response.json(act === 'sale' ? { ecode: 0 }
        : { ...snapshot, num: requests.length === 1 ? JSON.rawJSON('9007199254741235') : 200, ecode: 0 });
    },
  });
  await runNativeSeedEssence({
    cgi, snapshot, gamedata: { crop() {} }, now: () => now,
    options: { ...FARM_DEFAULTS, autoFuse: false, autoSaleFuse: true, autoSaleFuseKeep: 200 },
    onHome: home => updates.push(home.num), onAction() {},
  });
  const path = '/cgi-bin/cgi_farm_essence';
  assert.deepEqual(requests, [[path, 'index', null], [path, 'sale', '43'], [path, 'index', null]]);
  assert.equal(updates.at(-1), 200);
});

test('助手有效期间不投放或收取，仍可按独立出售开关保留指定余额', async () => {
  const f = nativeFixture({
    options: { autoFuse: true, autoSaleFuse: true, autoSaleFuseKeep: 200 },
    quantity: 240, slots: [slot(0), slot(1, 10002, now - 1)],
    homeFlags: { helperWorkTime: 1, helperVailTime: now + 1 },
  });
  await f.run();
  assert.deepEqual(f.calls, [['NCFuseHome'], ['NCFuseSale', { num: 40 }], ['NCFuseHome']]);
});

test('精华槽读取低位编号和整数成熟时间，零时间保留槽位', async () => {
  const slots = [{ box: '4294967298', cid: '$2711', plant_time: '$' + (now - 1).toString(16) },
    { box: 3, cid: 10002, plant_time: -1 }, { box: 4 }, { box: 5, plant_time: now }];
  const f = nativeFixture({ slots });
  await f.run(true);
  assert.deepEqual(f.writes(), [['NCFuseHarvest', { box: 2 }]]);
  assert.deepEqual(parseEssenceSlots(slots).map(({ box, cid, finishAt }) => [box, cid, finishAt]), [
    [2, 10001, now - 1], [3, 10002, 0], [4, 0, 0], [5, 0, now],
  ]);
});

test('精华定时器按行检查相同槽号，第二行成熟时提交原槽号', async () => {
  const slots = [slot(7, 10002, now + 1), slot(7, 10003, now - 1)];
  const f = nativeFixture({ slots });
  assert.deepEqual(parseEssenceSlots(slots).map(row => row.cid), [10002, 10003]);
  await f.run(true);
  assert.deepEqual(f.writes(), [['NCFuseHarvest', { box: 7 }]]);
});

test('精华助手按有符号整数读取标记，代管截止秒恢复成熟槽收取', async () => {
  for (const [work, expiry, active] of [
    ['9007199254740993', '$' + (now + 1).toString(16), true],
    [1.5, now + 1, true], [0.5, now + 1, false], ['-$1', now + 1, false],
    [true, now, false], [true, now - 1, false],
  ]) {
    const f = nativeFixture({ slots: [slot(0, 10002, now - 2)],
      homeFlags: { helperWorkTime: work, helperVailTime: expiry } });
    await f.run(true);
    assert.deepEqual(f.writes(), active ? [] : [['NCFuseHarvest', { box: 0 }]]);
  }
});

test('桌面原版投放只消耗已经确认的种子，未知写入不继续占用其他槽位', async () => {
  const f = nativeFixture({
    options: { autoFuse: true, fuseMode: '数量最多种子' }, slots: [slot(0), slot(1)],
    crops: [crop(10101, 10, 70), crop(10102, 20, 80)], seeds: [seed(10101, 1), seed(10102, 1)],
    history: [rec(10101, 110), rec(10102, 110)],
  });
  await f.run();
  assert.deepEqual(f.writes().map(([, params]) => params.cid), [10101, 10102]);
  const stalled = nativeFixture({
    options: { autoFuse: true, fuseMode: '数量最多种子' }, slots: [slot(0), slot(1)],
    crops: [crop(10101, 10, 70)], seeds: [seed(10101, 2)], history: [rec(10101, 110)], writeOverride: () => unknown,
  });
  assert.equal(await stalled.run(), unknown);
  assert.equal(stalled.writes().length, 1);
});

function sharkFixture({ slots = [], seeds = [], history = [], crops = [], quantity = 0, writeOverride = () => undefined } = {}) {
  const calls = [];
  let seconds = now;
  const context = {
    cgi: {
      setPacing() {},
      async callShark(channel, name, params = {}) {
        calls.push([channel, name, params]);
        if (name === 'query') return success({ shop: [{ itemid: 10006 }] });
        if (name === 'cgi_farm_seedhb') return success({ seedList: [{ id: 10005 }] });
        if (name === 'cgi_farm_seed_list') return { ...success(), data: seeds };
        if (name === 'cgi_farm_getallinfo') return success({ repertory: history });
        if (name === 'cgi_farm_essence' && params.act === 'index') return success({ list: slots, num: quantity });
        return writeOverride(params) ?? success(params.act === 'harvest' ? { add: 40 } : {});
      },
    },
    owner: () => ({ uid: '10', qq: '901' }), crops: () => crops, now: () => seconds, noteAction() {}, log() {},
  };
  return {
    calls, cgi: context.cgi, crops, now: () => seconds, advance: (by) => { seconds += by; },
    writes: () => calls.filter(([, action, params]) => action === 'cgi_farm_essence' && params.act !== 'index').map((entry) => entry[2]),
    runner: new SharkSeedEssenceRunner(context),
  };
}

test('插件按库存倒序为每个槽取不同候选，排除两套静态名单、时光、节气、未点亮和上架种子', async () => {
  const f = sharkFixture({
    slots: [slot(1, 10002, now), slot(2), slot(3), slot(4, 10002, now + 1)],
    seeds: [
      seed(10001, 40), seed(10002, 50), seed(10003, 10), seed(47, 70), seed(6112, 80),
      seed(10004, 90, { show: 1 }), seed(10005, 90), seed(10006, 90), seed(10007, 90),
    ],
    history: [47, 6112, 10001, 10002, 10003, 10004, 10005, 10006].map((id) => rec(id, 1)),
    quantity: 205,
  });
  const result = await f.runner.run({ enable_sfm: true, sfm_seed_exceeded: 10, sfm_essence_sale: 200 });
  assert.deepEqual(f.calls.slice(0, 5), [
    ['nc', 'query', { act: 2280001, shopid: 1 }], ['nc', 'cgi_farm_seedhb', { act: 9, uinY: '901', uIdx: '10' }],
    ['nc', 'cgi_farm_essence', { act: 'index' }], ['ncf', 'cgi_farm_seed_list', {}],
    ['ncf', 'cgi_farm_getallinfo', { act: 'getAllInfo', mod: 'chat', flag: 8, ownerId: '10', uId: '10' }],
  ]);
  assert.deepEqual(f.writes(), [
    { act: 'harvest', box: 1 }, { act: 'plant', box: 1, cid: 10002 }, { act: 'plant', box: 2, cid: 10001 },
    { act: 'sale', num: 45 },
  ]);
  assert.equal(result.actions, 4);
});

test('独立插件按种子名或编号指定少量库存，未知收取结果不继续投放', async () => {
  const options = { enable_sfm: true, sfm_seed_select: '洋菇；10002', sfm_seed_exceeded: 20 };
  const inputs = { slots: [slot(0), slot(1)], seeds: [seed(10001, 1), seed(10002, 1), seed(10101, 4)],
    crops: [crop(10001, 1, 1, { name: '洋菇' })], history: [rec(10001, 1), rec(10002, 1), rec(10101, 1)] };
  const f = sharkFixture(inputs);
  await f.runner.run(options);
  assert.deepEqual(f.writes().map(({ cid }) => cid), [10001, 10002]);
  const stopped = sharkFixture({ ...inputs, slots: [slot(0, 10001, now - 1), slot(1)], writeOverride: () => unknown });
  assert.equal((await stopped.runner.run(options)).stopped, unknown);
  assert.deepEqual(stopped.writes(), [{ act: 'harvest', box: 0 }]);
});

test('融合设置与插件的手动、定时入口共享种子精华扫描间隔和同一规则', async t => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-seed-essence-')));
  t.after(() => db.close());
  const f = sharkFixture({ slots: [slot(1)], seeds: [seed(10001, 1), seed(10002, 15)], history: [rec(10001, 1), rec(10002, 1)] });
  const plugin = sharkPluginById('农•功能[番茄]@0.0.1');
  const saved = { [plugin.id]: { enabled: true, rule: { enable_sfm: true, sfm_seed_select: '10001', sfm_interval: 1 } } };
  const worker = new AccountWorker(100, {
    qq: '901', uId: '10', nickname: '', loggedIn: true, authExpired: false, now: () => f.now() * 1000, authMode: () => 'oauth',
  }, f.cgi, { crops: f.crops }, { push() {} }, { ...FARM_DEFAULTS, funcSeedEssenceEnable: true, funcSeedEssenceIds: '10002' },
  RANCH_DEFAULTS, GLOBAL_DEFAULTS, undefined, undefined, () => saved);
  worker.workGate = () => () => true;
  await worker.runNativeModuleAction('farm_ext', 'seed_essence');
  await worker.scanSharkFarmFunctions();
  assert.equal(f.writes().length, 1);
  f.advance(61);
  await worker.scanSharkFarmFunctions();
  await worker.runSharkPluginNow(plugin.id);
  assert.deepEqual(f.writes().map(({ cid }) => cid), [10001, 10001, 10001]);
});

test('桌面与插件入口为同一账号串行读取工作台，已收取的槽位不会重复收取', async () => {
  const writes = [];
  let slots = [slot(1, 10001, now - 1)];
  const initial = { list: slots, num: 0 };
  let release;
  const wait = new Promise((resolve) => { release = resolve; });
  let started;
  const reading = new Promise((resolve) => { started = resolve; });
  const cgi = {
    async getEssenceIndex() { started(); await wait; return success({ list: slots, num: 0 }); },
    async callNCOnce(name) {
      writes.push(name);
      slots = [slot(1)];
      return success();
    },
    async callShark(_channel, path, params) {
      if (path === 'cgi_farm_essence' && params.act === 'index') return success({ list: slots, num: 0 });
      if (path === 'cgi_farm_essence') { writes.push(params.act); return success(); }
      if (path === 'cgi_farm_seed_list') return { ...success(), data: [seed(10001, 2)] };
      return success();
    },
  };
  const plugin = new SharkSeedEssenceRunner({
    cgi, crops: () => [], owner: () => ({ uid: '10', qq: '901' }), now: () => now, log() {}, noteAction() {},
  });
  const native = runNativeSeedEssence({
    cgi, gamedata: { crop() {} }, snapshot: initial, options: FARM_DEFAULTS, now: () => now, onAction() {},
  });
  await reading;
  const extension = plugin.run({ enable_sfm: true });
  release();
  await Promise.all([native, extension]);
  assert.deepEqual(writes, ['NCFuseHarvest']);
});

test('桌面种子精华投放 CGI 表单含 act、cid 与零号槽位', async () => {
  const requests = [];
  const client = new CgiClient({
    now: () => now * 1000,
    gtk: () => '',
    async fetch(url, init) {
      requests.push([new URL(url), new URLSearchParams(init.body)]);
      return { ok: true, text: async () => '{"ecode":0}' };
    },
  });
  await client.callNCOnce('NCFusePlant', { act: 'plant', box: 0, cid: 10001 });
  assert.equal(requests.length, 1);
  const [[url, form]] = requests;
  assert.equal(url.pathname, '/cgi-bin/cgi_farm_essence');
  assert.equal(form.get('act'), 'plant');
  assert.equal(form.get('cid'), '10001');
  assert.equal(form.get('box'), '0');
  assert.equal(form.has('plant'), false);
});

test('指定种子列表保留背包顺序和两种锁，排除未点亮、节气、上架、杂交及点券种子', () => {
  const crops = [
    crop(11, 5, 7200), crop(12, 6, 9999, { seedLocked: true }), crop(13, 9, 23100, { harvestNum: 3 }),
    crop(14, 2, 6400), crop(15, 4, 8200), crop(16, 3, 9999, { shopVisible: true }),
    crop(17, 5, 10000, { hybridStar: 1 }), crop(18, 7, 18000, { seedCouponPrice: 8 }),
    crop(19, 0, 20000, { organicSeed: true }),
  ];
  const bag = [seed(13, 2, { isLock: 2 }), seed(12, 1), seed(11, 10, { isLock: 1 }),
    ...[14, 15, 16, 17, 18, 19].map((id) => seed(id, 30))];
  const rows = essencePickerRows(
    { crop: (id) => crops.find((row) => row.id === id) }, bag, { seedList: [{ id: 15 }] },
    { repertory: [rec(11, 110), rec(12, 10), rec(13, 90), ...[15, 16, 17, 18, 19].map((id) => rec(id, 90))] },
  );
  assert.deepEqual(rows.map(({ id, quantity, plantLocked, saleLocked, seasons, growSeconds, bookStars }) =>
    [id, quantity, plantLocked, saleLocked, seasons, growSeconds, bookStars]), [
    [13, 2, true, false, 3, 23100, 1], [12, 1, false, true, 1, 9999, 0], [11, 10, false, true, 1, 7200, 3],
  ]);
  assert.equal(essencePickerRows({ crop: () => crops[0] }, bag, {}, { repertory: [] }), undefined);
});

function menuFixture({ wallet = 200, price = 30, balance = 50, writeReply = success(), reload = true, active = () => true } = {}) {
  const calls = [];
  const updates = [];
  let wrote = false;
  const cgi = {
    async getEssenceIndex() {
      calls.push(['index']);
      if (wrote && !reload) throw Error('reading failed');
      return success({ list: [], crop_list: [{ cid: 10001, price }], num: balance - (wrote ? price : 0) });
    },
    async callNCOnce(action, params) {
      calls.push([action, params]);
      wrote = true;
      return typeof writeReply === 'function' ? writeReply() : writeReply;
    },
  };
  return {
    calls, updates, wallet: () => wallet,
    run: (action) => runEssenceMenuAction({
      cgi, active, cropName: id => id === 10001 ? '苹果' : String(id), onHome: (value) => updates.push(value.num),
      couponBalance: async () => wallet,
    }, action),
  };
}

test('手动合成核对当前候选、价格和精华余额，确认后重读余额', async () => {
  const action = { kind: 'exchange', cid: 10001, expectedPrice: 30 };
  for (const f of [menuFixture({ price: 31 }), menuFixture({ balance: 29 })]) {
    assert.equal((await f.run(action)).ok, false);
    assert.deepEqual(f.calls, [['index']]);
  }
  const good = menuFixture();
  const completed = await good.run(action);
  assert.equal(completed.ok, true);
  assert.equal(completed.message, '种子合成成功 [苹果]×1');
  assert.deepEqual(good.calls, [['index'], ['NCFuseExchange', { act: 'exchange', cid: 10001 }], ['index']]);
  assert.deepEqual(good.updates, [50, 20]);
  const reject = menuFixture({ writeReply: { ...success(), data: { ecode: 3 } } });
  assert.equal((await reject.run(action)).ok, false);
  assert.deepEqual(reject.calls, [['index'], ['NCFuseExchange', { act: 'exchange', cid: 10001 }]]);
});

test('手动合成与付费刷新成功后按原版首页顺序补投和出售', async t => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-seed-essence-menu-')));
  t.after(() => db.close());
  for (const label of ['合成', '刷新合成列表']) {
    const exchange = label === '合成';
    const events = [];
    let num = 250;
    let list = [slot(2), slot(4, 10002, now - 1)];
    const crop_list = [{ cid: 10001, price: 30 }];
    const cgi = {
      setPacing() {},
      async getEssenceIndex() { events.push(['NCFuseHome']); return success({ list, crop_list, num }); },
      async seedList() { events.push(['seedList']); return { ...success(), data: [seed(10001, 1)] }; },
      async callNC(action, fields) { events.push([action, fields]); return success({ seedList: [] }); },
      async callNCOnce(action, fields) {
        events.push([action, fields]);
        if (action === 'NCFuseExchange') num -= 30;
        if (action === 'NCFusePlant') list = [slot(2, 10001, now + 60), list[1]];
        if (action === 'NCFuseSale') num -= fields.num;
        return success();
      },
    };
    const worker = new AccountWorker(1, {
      uId: '80101', qq: '90101', loggedIn: true, authMode: () => 'oauth', now: () => now * 1000,
    }, cgi, { crop: id => crop(id, 1, 60) }, { push() {} }, {
      ...FARM_DEFAULTS, autoFuse: true, fuseMode: '只下面打钩的种子', fuseSeedId: 10001,
      autoSaleFuse: true, autoSaleFuseKeep: 200,
    }, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
    worker.status.farm.essence.couponBalance = 200;
    worker.log = (_channel, message) => events.push(['log', message]);

    const sale = exchange ? 20 : 50;
    const message = exchange ? '种子合成成功 [种子 10001]×1' : '刷新合成种子列表成功 点券-200';
    if (!exchange) {
      assert.deepEqual(
        await worker.executePopupAction(label, 'farm', { targetId: 10001, expectedPrice: 30 }),
        { ok: false, message: '刷新列表将消耗 200点券！' },
      );
    }
    const result = await worker.executePopupAction(label, 'farm', {
      targetId: 10001, expectedPrice: 30, ...(exchange ? {} : { confirmed: true }),
    });
    assert.deepEqual(result, { ok: true, message });
    assert.deepEqual(events, [
      ['log', label],
      ...(exchange ? [['NCFuseHome'], ['NCFuseExchange', { act: 'exchange', cid: 10001 }]] : [['NCFuseReFresh', {}]]),
      ['log', message], ['NCFuseHome'], ['seedList'], ['NCHBHome', {}],
      ['NCFusePlant', { act: 'plant', box: 2, cid: 10001 }],
      ['log', '开始提取种子精华 消耗[种子 10001]×1'], ['NCFuseHome'],
      ['NCFuseSale', { num: sale }], ['log', `出售种子精华×${sale} 点券+${sale * 40}`], ['NCFuseHome'],
    ]);
    assert.equal(worker.snapshot().farm.essence.num, 200);
    assert.deepEqual(worker.snapshot().farm.essence.boxes.map(row => row.cid), [10001, 10002]);
  }
});

test('整页刷新在可工作且农场经验非零时补投和出售，独立收取仍由计时器负责', async t => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-seed-essence-refresh-')));
  t.after(() => db.close());
  for (const [working, exp, writes] of [[true, '4294967296', true], [false, 9, false], [true, 0, false]]) {
    const events = [];
    let list = [slot(2), slot(4, 10002, now - 1)];
    let num = 245;
    const session = { uId: '80101', qq: '90101', loggedIn: true, authMode: () => 'oauth', now: () => now * 1000 };
    const cgi = new Proxy({
      setPacing() {},
      async getFarmIndex() { return success({ user: { uId: session.uId, exp } }); },
      async getEssenceIndex() { events.push(['NCFuseHome']); return success({ list, crop_list: [], num }); },
      async seedList() { events.push(['seedList']); return { ...success(), data: [seed(10001, 1)] }; },
      async callNC(action, fields) {
        if (action !== 'NCHBHome') return unknown;
        events.push([action, fields]);
        return success({ seedList: [] });
      },
      async callNCOnce(action, fields) {
        events.push([action, fields]);
        if (action === 'NCFusePlant') list = [slot(2, 10001, now + 60), list[1]];
        if (action === 'NCFuseSale') num -= fields.num;
        return success();
      },
    }, { get: (target, key) => target[key] ?? (async () => unknown) });
    const worker = new AccountWorker(1, session, cgi, { crop: id => crop(id, 1, 60) }, { push() {} }, {
      ...FARM_DEFAULTS, autoFuse: true, fuseMode: '只下面打钩的种子', fuseSeedId: 10001,
      autoSaleFuse: true, autoSaleFuseKeep: 200,
    }, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
    worker.runFarmTasks = async () => true;
    worker.initializeFarmFriendStartup = async () => true;
    worker.initializeFarmFishBook = () => {};
    worker.initializeWarehouse = () => {};
    if (working) {
      worker.status.state = 'working';
      worker.manualWork.farm = true;
      worker.workPhase.farm = { state: 'working', revision: 1 };
    }
    assert.equal(await worker.refreshFarmData(), true);
    assert.deepEqual(events, writes ? [
      ['NCFuseHome'], ['seedList'], ['NCHBHome', {}],
      ['NCFusePlant', { act: 'plant', box: 2, cid: 10001 }], ['NCFuseHome'],
      ['NCFuseSale', { num: 45 }], ['NCFuseHome'],
    ] : [['NCFuseHome']]);
    const { boxes, num: essenceBalance } = worker.snapshot().farm.essence;
    assert.equal(essenceBalance, writes ? 200 : 245);
    assert.deepEqual(boxes.map(row => row.cid), [writes ? 10001 : 0, 10002]);
  }
});

test('精华合成保留同作物第二个报价，按所选行检查余额并提交作物编号', async () => {
  const calls = [];
  const home = { num: '4294967326', list: [], crop_list: [
    { cid: 10001, price: 45 }, { cid: '4294977297', price: '$1e' }, { cid: 10111, price: 5 },
  ] };
  const context = {
    active: () => true, cropName: id => id === 10001 ? '苹果' : undefined, onHome() {},
    cgi: { async getEssenceIndex() { calls.push('index'); return success(home); },
      async callNCOnce(action, fields) { calls.push([action, fields]); return success(); } },
  };
  for (const [cid, expectedPrice, ok] of [[10001, 45, false], [10111, 5, false], [10001, 30, true]]) {
    const result = await runEssenceMenuAction(context, { kind: 'exchange', cid, expectedPrice });
    assert.equal(result.ok, ok);
  }
  assert.deepEqual(calls, ['index', 'index', 'index', ['NCFuseExchange', { act: 'exchange', cid: 10001 }], 'index']);
});

test('精华付费刷新按原版文本读取器决定是否回读首页', async () => {
  for (const [ecode, accepted] of [[0.5, true], [0.0001, true], [-0.5, false], [1e-6, false], ['0.5', false]]) {
    const f = menuFixture({ writeReply: success({ ecode }) });
    assert.equal((await f.run({ kind: 'refresh' })).ok, accepted, String(ecode));
    assert.deepEqual(f.calls, accepted ? [['NCFuseReFresh', {}], ['index']] : [['NCFuseReFresh', {}]]);
  }
});

test('付费刷新只在够 200 点券时提交，业务成功与回读失败分别反馈', async () => {
  const low = menuFixture({ wallet: 199 });
  for (const ecode of ['00', '-0']) {
    const denied = menuFixture({ writeReply: success({ ecode }) });
    assert.equal((await denied.run({ kind: 'refresh' })).ok, false);
    assert.equal(denied.wallet(), 200);
    assert.deepEqual(denied.calls, [['NCFuseReFresh', {}]]);
  }
  assert.equal((await low.run({ kind: 'refresh' })).ok, false);
  assert.deepEqual(low.calls, []);
  const failedRead = menuFixture({ reload: false });
  const result = await failedRead.run({ kind: 'refresh' });
  assert.equal(result.ok, true);
  assert.equal(result.message, '刷新合成种子列表成功 点券-200。读取合成列表失败');
  assert.equal(failedRead.wallet(), 200);
  assert.deepEqual(failedRead.calls, [['NCFuseReFresh', {}], ['index']]);
  const uncertain = menuFixture({ writeReply: unknown });
  assert.equal((await uncertain.run({ kind: 'refresh' })).ok, false);
  assert.equal(uncertain.wallet(), 200);
  assert.deepEqual(uncertain.calls, [['NCFuseReFresh', {}]]);
  for (const writeReply of [unknown, success({ ecode: null })]) {
    const exchange = menuFixture({ writeReply });
    const result = await exchange.run({ kind: 'exchange', cid: 10001, expectedPrice: 30 });
    assert.equal(result.message, '操作结果未确认');
    assert.equal(result.stopped, writeReply);
    assert.deepEqual(exchange.calls, [['index'], ['NCFuseExchange', { act: 'exchange', cid: 10001 }]]);
  }
});

test('旧授权付费刷新返回成功时不扣新余额，排队的合成也不再发出', async () => {
  let current = true;
  const started = Promise.withResolvers();
  const pending = Promise.withResolvers();
  const f = menuFixture({ active: () => current, writeReply() { started.resolve(); return pending.promise; } });
  const refresh = f.run({ kind: 'refresh' });
  await started.promise;
  const exchange = f.run({ kind: 'exchange', cid: 10001 });
  current = false;
  pending.resolve(success());
  for (const result of await Promise.all([refresh, exchange])) {
    assert.equal(result.ok, false);
    assert.match(result.message, /授权已变更/);
  }
  assert.deepEqual(f.calls, [['NCFuseReFresh', {}]]);
  assert.deepEqual(f.updates, []);
  assert.equal(f.wallet(), 200);
});

test('精华合成图鉴在历史同步后逐行更新系列名和三星标记', () => {
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { now: () => now * 1000 }, status: { farm: { essence: {} } },
    gamedata: { crop: id => ({ ...crop(id, 1, 3600), seriesId: id === 1 ? 7 : 0 }),
      cropSeriesName: id => id === 7 ? '春花' : undefined },
  });
  worker.hydrateEssenceData({ list: [], crop_list: [1, 2, 3, 4, 5].map(cid => ({ cid, price: 5 })) });
  const labels = () => worker.status.farm.essence.compose.map(row => row.bookLabel);
  assert.deepEqual(labels(), ['春花', '其他', '其他', '其他', '其他']);
  worker.rememberEssenceHistory(new Map([[2, 1], [3, 30], [4, 70], [5, 110]]));
  assert.deepEqual(labels(), ['春花(未点亮)', '其他(☆☆☆)', '其他(★☆☆)', '其他(★★☆)', '其他(★★★)']);
});

test('工作台区分已知作物和未知合成候选，未知提取槽显示原版空闲名称', async () => {
  const missing = 2147483647;
  const home = { list: [slot(0), slot(3, missing, now - 1), slot(5, 10001, now)],
    crop_list: [{ cid: missing, price: 1 }, { cid: 10001, price: 1 }], num: 5 };
  const calls = [];
  const worker = new AccountWorker(1, { uId: '80101', qq: '90101', loggedIn: true, authMode: () => 'oauth', now: () => now * 1000 },
    { setPacing() {}, async getEssenceIndex() { calls.push('index'); return success(home); } },
    { crop: id => id === 10001 ? { name: '苹果' } : undefined }, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
  worker.hydrateEssenceData(home);
  const { boxes, compose } = worker.snapshot().farm.essence;
  assert.deepEqual(boxes.map(row => row.name), ['空闲', '空闲', '苹果']);
  assert.equal(boxes[1].state, '可收获');
  assert.deepEqual(compose.map(row => row.unknownCrop), [true, false]);
  const result = await worker.executePopupAction('合成', 'farm', { targetId: missing, expectedPrice: 1 });
  assert.equal(result.ok, false);
  assert.deepEqual(calls, ['index']);
});

test('桌面到期计时以农场时钟独立收取，助手代管和到期相等时不提交', async () => {
  const calls = [];
  const home = { list: [slot(0, 10001, now)], crop_list: [], num: 10 };
  const cgi = {
    setPacing() {},
    async getEssenceIndex() { calls.push(['index']); return success(home); },
    async callNCOnce(action, params) {
      calls.push([action, params]);
      if (action === 'NCFuseHarvest') {
        home.list = [slot(0)];
        home.num = 74;
        return success({ add: 64 });
      }
      home.num -= params.num;
      return success();
    },
  };
  let farmNow = now;
  const session = { uId: '80101', qq: '90101', loggedIn: true, authMode: () => 'oauth', now: () => 1, farmNow: () => farmNow * 1000 };
  const options = { ...FARM_DEFAULTS, autoFuse: false, autoSaleFuse: true, autoSaleFuseKeep: 20 };
  const worker = new AccountWorker(1, session, cgi, { crop: () => crop(10001, 10, 3600) }, { push() {} }, options, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
  worker.status.state = 'working';
  worker.manualWork.farm = true;
  const actions = [];
  worker.noteAction = label => actions.push(label);
  worker.workPhase.farm = { state: 'working', revision: 1 };
  worker.hydrateEssenceData(home);
  await worker.checkFarmEssenceClock(1000);
  assert.deepEqual(calls, []);
  farmNow++;
  worker.hydrateEssenceData({ ...home, helperWorkTime: 1, helperVailTime: now + 90 });
  await worker.checkFarmEssenceClock(2000);
  assert.deepEqual(calls, []);
  worker.hydrateEssenceData(home);
  await Promise.all([worker.checkFarmEssenceClock(3000), worker.checkFarmEssenceClock(3001)]);
  assert.deepEqual(calls, [['index'], ['NCFuseHarvest', { box: 0 }], ['index'], ['NCFuseSale', { num: 54 }], ['index']]);
  assert.deepEqual(actions, ['提取种子精华成功 种子精华+64', '出售种子精华×54 点券+2160']);
  assert.equal(worker.lastRawEssence.num, 20);
  assert.equal(worker.snapshot().farm.essence.boxes[0].state, '空闲');
});

test('到期收取期间切换授权，旧首页和旧收取结果都不会改变新账号', async () => {
  for (const delay of ['index', 'NCFuseHarvest']) {
    const started = Promise.withResolvers();
    const pending = Promise.withResolvers();
    const calls = [];
    const actions = [];
    const oldHome = { list: [slot(3, 11, now - 5)], crop_list: [], num: 120 };
    const newHome = { list: [], crop_list: [], num: 7 };
    const request = async (action, result) => {
      calls.push(action);
      if (action === delay) {
        started.resolve();
        await pending.promise;
      }
      return success(result);
    };
    const cgi = { setPacing() {}, getEssenceIndex: () => request('index', oldHome),
      callNCOnce: action => request(action, { add: 60 }) };
    const session = { uId: '80101', qq: '90101', loggedIn: true, authMode: () => 'oauth', now: () => now * 1000 };
    const options = { ...FARM_DEFAULTS, autoSaleFuse: true, autoSaleFuseKeep: 10 };
    const worker = new AccountWorker(1, session, cgi, { crop() {} }, { push() {} }, options, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
    worker.status.state = 'working';
    worker.manualWork.farm = true;
    worker.workPhase.farm = { state: 'working', revision: 1 };
    worker.noteAction = label => actions.push(label);
    worker.hydrateEssenceData(oldHome);
    const round = worker.checkFarmEssenceClock(5000);
    await started.promise;
    worker.ranchAuthRevision++;
    worker.hydrateEssenceData(newHome);
    pending.resolve();
    await round;
    assert.deepEqual(calls, delay === 'index' ? ['index'] : ['index', 'NCFuseHarvest']);
    assert.deepEqual(actions, []);
    assert.equal(worker.lastRawEssence.num, 7);
  }
});
