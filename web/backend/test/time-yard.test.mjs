import assert from 'node:assert/strict';
import test from 'node:test';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { CgiClient } from '../src/qq/cgi.ts';
import { GameData, parseTimeGardenConfig } from '../src/qq/gamedata.ts';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS } from '../src/config.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { DesktopTimeYard, farmTimeYardVisitors, parseTimeYard, parseTimeYardTasks, sellTimeFarmRice } from '../src/workers/modules/timeYard.ts';

const now = 1_800_000_000;
const ok = (data = {}) => ({ ok: true, data: { ecode: '0', ...data }, raw: '', message: 'ok' });
const rejected = { ok: false, data: { ecode: -5 }, raw: '', message: '稍后再试' };
const catalog = {
  product: {},
  roleHanGandu: [1, 10, 20, 30], roomName: ['春风十里', '国色天香', '竹林松韵'], role: { id158: { name: '李白' } },
};
const home = {
  oncegift: '0', silver: 145, npclist: [{ npc_id: 158, favor_lv: '20', favor_flag: 1 }],
  roomlist: [
    { roomid: '1', roomstatus: 0, giftnum: 99 },
    { roomid: 2, roomstatus: 1, vistorid: '158', giftnum: 50 },
    { roomid: 3, roomstatus: '2', vistorid: 301, vistorname: '过客', giftnum: 26 },
  ],
  tasklist: [{ npcid: 850, tasktype: 2, taskcurnum: 9, totalnum: 9 }],
};

test('庭院首页使用原版字段、目录房名、NPC 和好感档位，余额和房租状态分别解读', async () => {
  const game = new GameData();
  await game.refresh();
  assert.equal(game.timeGarden.roomName[0], '春风十里');
  assert.equal(game.timeGarden.role.id158.name, '李白');
  assert.deepEqual(game.timeGarden.product['20005'], { id: 20005, name: '杜康果酿', qulity: 5, type: 1, needCrop: 6118, needCropNum: 131, god: 2 });
  assert.deepEqual(game.timeGarden.roleHanGandu, [1, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100]);
  const yard = parseTimeYard(home, game.timeGarden);
  assert.equal(yard.canDraw, true);
  assert.equal(yard.silver, 145);
  assert.deepEqual(yard.rooms.map((r) => [r.name, r.npcName, r.canCollect, r.canTalk, r.giftId]), [
    ['春风十里', '空闲', false, false, undefined], ['国色天香', '李白', false, true, 2], ['竹林松韵', '过客', true, false, undefined],
  ]);
  assert.deepEqual(parseTimeYard({ npclist: home.npclist, oncegift: '1' }, catalog).rooms, []);
  assert.deepEqual(parseTimeYardTasks({ tasklist: [{ npcid: 15, desc: '庭院对话', tasktype: 6, taskcurnum: 1, totalnum: '2', reward: '37_20005_1_杜康果酿,2_500_银子' }] })[0], {
    npcId: 15, taskId: 1, roomId: undefined, taskType: 6, npcType: undefined, current: 1, total: 2,
    title: '庭院对话', description: '庭院对话', guestName: undefined, reportedTaskId: undefined, reward: '杜康果酿 · 银子', status: '进行中', complete: false,
  });
});

test('工作轮按好感、已退房收益、每日一抽、回读与任务阶段执行，免费银子按游戏日领取', async () => {
  const calls = [];
  const notices = [];
  let sampled = home;
  const cgi = {
    async farmTimeYardHome() { calls.push(['home']); return ok(sampled); },
    async farmTimeNPCFavorGift(npc, gift) { calls.push(['favor', npc, gift]); return ok({ favor_flag: gift === 2 ? 3 : 7 }); },
    async farmTimeRoomMoney(id) { calls.push(['rent', id]); return ok(); },
    async farmTimeOnceDraw() { calls.push(['draw']); return ok(); },
    async farmTimeYardTaskHome() { calls.push(['tasks']); return ok({ tasklist: [
      { npcid: 51, tasktype: 6, taskcurnum: 0, totalnum: 1 },
      { npcid: 52, tasktype: 2, taskcurnum: 2, totalnum: 2 },
      { npcid: 53, tasktype: 9, taskcurnum: 2, totalnum: 3 },
      { npcid: 54, tasktype: 3, taskcurnum: 3, totalnum: 3 },
    ] }); },
    async farmTimeTalk(...args) { calls.push(['talk', ...args]); return ok(); },
    async farmTimeTaskCommit(...args) { calls.push(['commit', ...args]); return ok(); },
    async farmTimeTaskCancel(...args) { calls.push(['cancel', ...args]); return ok(); },
    async farmTimeFreeSilver() { calls.push(['silver']); return ok({ add_silver: 99 }); },
  };
  const yard = new DesktopTimeYard();
  const run = (time, timeFarmSnapshot) => yard.run({ cgi, catalog, now: time, timeFarmSnapshot,
    onAction: (message) => notices.push(message) });
  assert.equal(await run(now), undefined);
  assert.deepEqual(calls, [
    ['home'], ['favor', 158, 2], ['favor', 158, 3], ['rent', 3], ['draw'], ['tasks'],
    ['talk', 158, 2], ['commit', 51], ['commit', 52], ['cancel', 53], ['cancel', 54], ['silver'],
  ]);
  assert.ok(notices.some((line) => line.includes('免费银子 99')));
  calls.length = 0;
  sampled = { roomlist: [], npclist: [], tasklist: [], oncegift: 1 };
  await run(now + 599);
  assert.deepEqual(calls, []);
  const refreshedTimeFarm = [];
  await run(now + 599, refreshedTimeFarm);
  await run(now + 86_400, refreshedTimeFarm);
  assert.deepEqual(calls, [['home'], ['home'], ['silver']]);
});

test('畸形庭院及限频不发送写请求，未确认的房租不触发任务列表回读', async () => {
  const calls = [];
  const yard = new DesktopTimeYard();
  let reply = rejected;
  const cgi = {
    async farmTimeYardHome() { calls.push('home'); return reply; },
    async farmTimeRoomMoney() { calls.push('rent'); return rejected; },
    async farmTimeYardTaskHome() { calls.push('tasks'); return rejected; },
    async farmTimeFreeSilver() { calls.push('silver'); return rejected; },
  };
  const run = (time) => yard.run({ cgi, catalog, now: time, onAction: assert.fail });
  await run(now);
  assert.deepEqual(calls, ['home']);
  reply = { ...ok(), freqCooldownUntil: now + 80 };
  assert.equal(await run(now + 60), reply);
  assert.deepEqual(calls, ['home', 'home']);
  reply = ok({ roomlist: [{ roomid: 3, roomstatus: 2 }], tasklist: [] });
  await run(now + 90);
  assert.deepEqual(calls, ['home', 'home', 'home', 'rent', 'silver']);
});

test('退房收益刷新任务后先更换普通入住单，特殊住客使用目录指定空房', async () => {
  const calls = [];
  const cgi = {
    async farmTimeYardHome() { return ok({ ...home, oncegift: 1, npclist: [{ npc_id: 158, name: '李白' }, { npc_id: 92, name: '常客' }] }); },
    async farmTimeYardTaskHome() { return ok({ tasklist: [
      { tasktype: 0, npcid: 7, npctype: 0 }, { tasktype: 0, npcid: 92, npctype: 1 },
    ] }); },
    async farmTimeRoomMoney(id) { calls.push(['rent', id]); return ok(); },
    async farmTimeTaskCommit(npc, room) { calls.push(['commit', npc, room]); return ok(); },
    async farmTimeTaskCancel(npc) { calls.push(['cancel', npc]); return ok(); },
    async farmTimeFreeSilver() { return ok(); },
  };
  const rooms = { ...catalog, UpStarEffect: { 1: { NPC: '常客', roomName: '竹林松韵' } } };
  await new DesktopTimeYard().run({ cgi, catalog: rooms, now, onAction() {} });
  assert.deepEqual(calls, [['rent', 3], ['cancel', 7], ['commit', 92, 3]]);
});

test('庭院交付按是否有房间序列化，取消和免费银子用原版动作，未知结果仅发一次', async () => {
  const calls = [];
  const cgi = new CgiClient({ gtk: () => '', now: () => now * 1000, async fetch(url, init) {
    const action = new URL(url).searchParams.get('act');
    const fields = new URLSearchParams(init.body);
    calls.push([action ?? fields.get('act'), fields.get('npcid'), fields.get('roomid'), fields.get('type')]);
    return new Response('{"ecode":-10000}');
  } });
  cgi.setPacing(false);
  await cgi.farmTimeTaskCommit(54);
  await cgi.farmTimeTaskCommit(19, 2);
  await cgi.farmTimeTaskCancel(21);
  await cgi.farmTimeBadgeInfo();
  await cgi.farmTimeFreeSilver();
  assert.deepEqual(calls, [['accept', '54', null, null], ['accept', '19', '2', null], ['giveup', '21', null, null],
    ['drawsilver', null, null, '1'], ['drawsilver', null, null, '2']]);
});

test('手动收收益、对话和好感礼包核对最新房间，过期的按钮目标不会发包', async () => {
  const calls = [];
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { loggedIn: true, now: () => now * 1000 }, farmEngine: { timeYard: new DesktopTimeYard() }, gamedata: { timeGarden: catalog },
    log() {}, noteAction() {},
    cgi: {
      farmTimeYardHome: async () => ok(home),
      farmTimeBadgeInfo: async () => ok({ curfrmax: 500 }),
      async callShark(channel, path, fields) {
        assert.deepEqual([channel, path, fields], ['nc', 'query', { act: 2275001 }]);
        return ok({ vt22001: '0', drawcount: 300 });
      },
      async farmTimeRoomMoney(...args) { calls.push(['rent', ...args]); return ok(); },
      async farmTimeTalk(...args) { calls.push(['talk', ...args]); return ok(); },
      async farmTimeNPCFavorGift(...args) { calls.push(['favor', ...args]); return ok(); },
    },
  });
  const yardData = await worker.getTimeYardData();
  assert.equal(yardData.rooms.length, 3);
  assert.deepEqual([yardData.compasses, yardData.treasureDraws], [0, 300]);
  assert.equal(yardData.prosperityMax, 500);
  assert.equal((await worker.executeTimeYardAction('roomMoney', { roomId: 2 })).ok, false);
  assert.equal((await worker.executeTimeYardAction('talk', { roomId: 2, npcId: 999 })).ok, false);
  assert.equal((await worker.executeTimeYardAction('favorGift', { npcId: 158, giftId: 1 })).ok, false);
  assert.deepEqual(calls, []);
  assert.equal((await worker.executeTimeYardAction('roomMoney', { roomId: 3 })).ok, true);
  assert.equal((await worker.executeTimeYardAction('talk', { roomId: 2, npcId: 158 })).ok, true);
  assert.equal((await worker.executeTimeYardAction('favorGift', { npcId: 158, giftId: 2 })).ok, true);
  assert.deepEqual(calls, [['rent', 3], ['talk', 158, 2], ['favor', 158, 2]]);
});

test('小院快照按徽章查询回包显示繁荣度，完整呈现住客、闲逛 NPC 和三个小摊状态', async () => {
  const calls = [];
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { loggedIn: true, now: () => now * 1000 }, farmEngine: { timeYard: new DesktopTimeYard() },
    gamedata: { timeGarden: { ...catalog, product: { 20005: { name: '杜康果酿' } } } },
    cgi: {
      async farmTimeYardHome() {
        calls.push('home');
        return ok({ ...home, fanrong: '181', uplimit: '4', exlimit: 5, fsilver: '0', npclist: [
          { npc_id: 158, hobby: 1, giftcount: 4, npc_power: '10' },
          { npc_id: 301, name: '过客', hobby: 3, giftcount: 0, npc_power: 8 },
          { npc_id: 602, name: '苏轼', hobby: 2, giftcount: '1', npc_power: '2' },
        ], xiaotanlist: [
          { xtid: '1', itemid: 0, needid: 0, exstatus: 0 },
          { xtid: 2, itemid: 20005, needid: 20120, exstatus: 0 },
          { xtid: 3, itemid: 20005, needid: 20005, exstatus: 1 },
        ] });
      },
      async farmTimeBadgeInfo() { calls.push('badge info'); return ok({ curfrmax: '550' }); },
      async callShark(_channel, _path, fields) {
        if (fields.act === 'index') return this.farmTimeYardHome();
        calls.push('treasure info'); return ok();
      },
    },
  });
  const data = await worker.getTimeYardData();
  assert.deepEqual(calls, ['home', 'badge info', 'treasure info']);
  calls.length = 0;
  const manualPanel = await worker.getTimeYardData(true);
  assert.deepEqual(manualPanel.metrics, { prosperity: 181, prosperityMax: 550, listings: 4, trades: 5, compasses: 0, draws: 0 });
  assert.deepEqual(calls, ['home', 'badge info', 'treasure info']);
  assert.deepEqual([data.prosperity, data.prosperityMax, data.stallListings, data.stallTrades, data.canClaimSilver], [181, 550, 4, 5, true]);
  assert.deepEqual(data.npcs.map(({ name, location, hobby, giftCount, giftLimit }) => [name, location, hobby, giftCount, giftLimit]), [
    ['李白', '房2', '酒', 4, 10], ['过客', '房3 · 待结账', '茶', 0, 8], ['苏轼', '闲逛', '美食', 1, 2],
  ]);
  assert.deepEqual(data.stalls.map(({ id, item, wanted, status }) => [id, item, wanted, status]), [
    [1, undefined, undefined, '空摊'], [2, '杜康果酿', '珍品 #20120', '求购中'], [3, '杜康果酿', '杜康果酿', '可收取'],
  ]);
});

test('手动庭院同步使用原包表单，首页任务字段缺失时仍只查询三次', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['syncYardStatus', 'getYardIndex', 'yardGetMbxz'].map(name => functions.find(f => f.name === name).source).join('\n');
  for (const tasklist of [undefined, [], home.tasklist]) {
    const initial = { ecode: 0, ...(tasklist && { tasklist }) };
    const expected = [], actual = [];
    const result = await runInNewContext(source + '\nsyncYardStatus()', {
      initYardConfig: () => true, yardSnapshot() {}, addTimeLog() {}, yard: {},
      ncApi: {
        timeYardIndex() { expected.push(['cgi_farm_time_yard', 'index', null]); return initial; },
        timeYardDrawSilver(type) { expected.push(['cgi_farm_time_yard', 'drawsilver', String(type)]); return { ecode: 0 }; },
        mbxzQuery() { expected.push(['query', '2275001', null]); return { ecode: 0 }; },
      },
    });
    const cgi = new CgiClient({ gtk: () => '', now: () => now * 1000, async fetch(url, init) {
      const fields = new URLSearchParams(init.body);
      actual.push([new URL(url).pathname.split('/').at(-1), fields.get('act'), fields.get('type')]);
      return Response.json(fields.get('act') === 'index' ? initial : { ecode: 0 });
    } });
    cgi.setPacing(false);
    const worker = Object.assign(Object.create(AccountWorker.prototype), { cgi, gamedata: { timeGarden: catalog },
      session: { loggedIn: true, now: () => now * 1000 }, farmEngine: { timeYard: new DesktopTimeYard() } });
    const panel = await worker.getTimeYardData(true);
    assert.equal(panel.ok, result);
    assert.deepEqual(actual, expected);
    assert.equal(panel.lists.tasks.length, tasklist?.length ?? 0);
  }
});

test('原包庭院初始化只选 timefarm 模块，忽略其他模块的同名节点', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const source = readFunctions(bytes).rows.find(row => row.name === 'initYardConfig').source;
  const other = { module: 'warehouse', timeGarden: { role: {}, product: { 401: { name: '其他模块产品' } } } };
  const target = { module: 'timefarm', timeGarden: { role: {}, product: { 501: { name: '庭院产品' } } } };
  for (const systems of [[other, target], [target, other], [other], [{ module: 'timefarm' }, other]]) {
    const yard = { role: [], zptype: {}, zpindex: {} };
    const filters = [];
    const ready = await runInNewContext(source + '\ninitYardConfig()', {
      yard, yardCfgWarned: false, logger: { error() {} }, utils: {
        getJsonConfigElement(group, section, list, filter, field) {
          if (section === 'ActivityConfig') return {};
          filters.push([group, section, list, filter.module, field]);
          return systems.find(entry => entry.module === filter.module)?.[field];
        },
      },
    });
    const local = parseTimeGardenConfig(JSON.stringify({ SystemConfig: { SystemList: systems } }));
    assert.deepEqual(filters, [['UnityCommonConfig', 'SystemConfig', 'SystemList', 'timefarm', 'timeGarden']]);
    assert.equal(Boolean(local.role && local.product), ready);
    assert.deepEqual(Object.keys(local.product ?? {}), Object.keys(yard.product ?? {}));
  }
});

test('庭院首次同步区分配置缺失与首页失败，空角色表和空产品表均可初始化', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['syncYardStatus', 'initYardConfig', 'getYardIndex'].map(name => functions.find(f => f.name === name).source).join('\n');
  for (const garden of [undefined, {}, { role: {} }, { product: {} }, { role: {}, product: {} }]) {
    const originalReads = [], localReads = [];
    let originalReason;
    const original = await runInNewContext(source + '\nsyncYardStatus()', {
      utils: { getJsonConfigElement: (_name, group) => group === 'SystemConfig' ? garden : {} },
      yard: { role: [], zptype: {}, zpindex: {} }, logger: { error() {} }, yardCfgWarned: false,
      ncApi: { timeYardIndex() { originalReads.push('index'); return { ecode: -5 }; } },
      yardSnapshot(_ok, reason) { originalReason = reason; },
    });
    const config = JSON.stringify({ SystemConfig: { SystemList: [{ module: 'timefarm', timeGarden: garden }] } });
    const worker = Object.assign(Object.create(AccountWorker.prototype), {
      session: { loggedIn: true }, gamedata: { timeGarden: parseTimeGardenConfig(config) },
      cgi: { callShark(_channel, _path, fields) { localReads.push(fields.act); return rejected; } },
    });
    const result = await worker.getTimeYardData(true);
    assert.equal(result.ok, original);
    assert.equal(result.message, originalReason);
    assert.deepEqual(localReads, originalReads);
  }
});

test('手动领取免费银子与后台共用游戏日记录，并在发包前检查服务器的领取状态', async () => {
  const calls = [];
  let flag = 1;
  const timeYard = new DesktopTimeYard();
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { loggedIn: true, now: () => now * 1000 }, farmEngine: { timeYard }, gamedata: { timeGarden: {} },
    log() {}, noteAction() {},
    cgi: {
      async farmTimeYardHome() { return ok({ fsilver: flag, tasklist: [], oncegift: 1 }); },
      async farmTimeFreeSilver() { calls.push('silver'); return ok({ add_silver: 24 }); },
    },
  });
  assert.equal((await worker.executeTimeYardAction('freeSilver')).ok, false);
  flag = 0;
  const results = await Promise.all([worker.executeTimeYardAction('freeSilver'), worker.executeTimeYardAction('freeSilver')]);
  assert.deepEqual(results.map(({ ok }) => ok), [true, false]);
  await timeYard.run({ cgi: worker.cgi, catalog: {}, now, onAction: assert.fail });
  assert.deepEqual(calls, ['silver']);
});

test('桌面访客设置在退房后的新任务上识别关键词，并保留住店三日任务', async () => {
  const calls = [];
  const cgi = {
    async farmTimeYardHome() {
      return ok({ oncegift: 1, roomlist: [{ roomid: 3, roomstatus: 2 }], tasklist: [],
        xiaotanlist: [{ xtid: 6, itemid: 3, exstatus: 1 }, { xtid: 7, itemid: 3, exstatus: 0 }, { xtid: 8, itemid: 0, exstatus: 1 }] });
    },
    async farmTimeRoomMoney(id) { calls.push(['rent', id]); return ok(); },
    async farmTimeYardTaskHome() { return ok({ tasklist: [
      { npcid: 1, tasktype: 0, npctype: 2, desc: '住店3日并完成闲聊' },
      { npcid: 2, tasktype: 6, desc: '小院闲聊', taskcurnum: 1, totalnum: 1 },
      { npcid: 3, tasktype: 2, name: '闲聊', desc: '普通订单', taskcurnum: 1, totalnum: 1 },
    ] }); },
    async farmTimeTaskCancel(id) { calls.push(['cancel', id]); return ok(); },
    async farmTimeTaskCommit(id) { calls.push(['commit', id]); return ok(); },
    async farmTimeStallCollect(id) { calls.push(['collect', id]); return ok(); },
  };
  const run = (enabled) => new DesktopTimeYard().run({ cgi, catalog, now, autoClaimBadge: false,
    visitorOptions: farmTimeYardVisitors({ yardAutoVisitorTasks: enabled, yardAbandonTasks: '供奉，闲聊|上架' }), onAction() {} });
  await run(true);
  assert.deepEqual(calls, [['rent', 3], ['cancel', 2], ['commit', 3], ['collect', 6]]);
  calls.length = 0;
  await run(false);
  assert.deepEqual(calls, [['rent', 3]]);
});

test('小摊手动收取检查最新摊位和商品，避免在同一个摊位收取换货后的珍品', async () => {
  const calls = [];
  let gathered = false;
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { loggedIn: true }, farmEngine: { timeYard: new DesktopTimeYard() }, gamedata: { timeGarden: {} }, log() {}, noteAction() {},
    cgi: {
      async farmTimeYardHome() { return ok({ xiaotanlist: [{ xtid: 3, itemid: 20004, exstatus: gathered ? 0 : 1 }] }); },
      async farmTimeStallCollect(id) { gathered = true; calls.push(id); return ok(); },
    },
  });
  assert.equal((await worker.executeTimeYardAction('xtCollect', { stallId: 3, itemId: 20005 })).ok, false);
  assert.equal((await worker.executeTimeYardAction('xtCollect', { stallId: 4, itemId: 20004 })).ok, false);
  const results = await Promise.all([worker.executeTimeYardAction('xtCollect', { stallId: 3, itemId: 20004 }),
    worker.executeTimeYardAction('xtCollect', { stallId: 3, itemId: 20004 })]);
  assert.deepEqual(results.map(({ ok }) => ok), [true, false]);
  assert.deepEqual(calls, [3]);
});

test('时光农场主循环只按真实已完成任务编号领奖，同一快照曾提交的记录不会重放', async () => {
  const calls = [];
  const cgi = new Proxy({
    async callNCOnce(name, params) {
      if (name === 'NCTimeGetTaskGift') calls.push(params);
      return rejected;
    },
  }, { get: (target, method) => target[method] ?? (async () => rejected) });
  const ctx = {
    uId: '80000000000000001', qq: '900001', cgi, gamedata: { timeGarden: {}, crop: () => undefined },
    farm: { ...FARM_DEFAULTS, autoAcceptFriends: false, closeLoginSign: true, timeAutoClaimTask: true },
    global: { ...GLOBAL_DEFAULTS, safeMode: true }, whiteList: new Set(),
    rawFarmIndex: null, rawTimeLands: [{ landid: 1, a: 0, b: 0 }],
    rawTimeTasks: [{ id: '3', status: 1 }, { id: '9', status: '2' }, { id: 31, status: 2 }, { id: 'not-a-task', status: 2 }],
    rawFishList: [], rawWish: null, rawHive: null, rawEssence: null,
    nowSec: () => now, log() {}, noteAction() {}, onAuthExpired() {}, onStrike() {},
  };
  const engine = new FarmEngine();
  assert.equal(await engine.runCycle(ctx), true);
  assert.equal(await engine.runCycle(ctx), true);
  assert.deepEqual(calls, [{ appid: 353, taskid: 9 }, { appid: 353, taskid: 31 }]);
  ctx.farm.timeAutoClaimTask = false;
  ctx.rawTimeTasks = [{ id: 5, status: 2 }];
  assert.equal(await engine.runCycle(ctx), true);
  assert.equal(calls.length, 2);
});

const giftCatalog = { ...catalog, role: { id158: { name: '李白', likeItems: '37_20005_0_0_0_杜康果酿_5' } }, product: {
  20004: { name: '西域美酒', qulity: 4, type: 1, needCrop: 6114, needCropNum: 110 },
  20005: { name: '杜康果酿', qulity: 5, type: 1, needCrop: 6118, needCropNum: 131 },
  20007: { name: '荷叶鸡', qulity: 4, type: 2, needCrop: 6113, needCropNum: 110 },
} };

function giftRound(home, options, giftReply = () => ok(), exchangeReply = id => ok({ [`vt_${id}`]: 1 })) {
  const calls = [];
  const log = [];
  const cgi = {
    async farmTimeYardHome() { return ok(home); },
    async farmTimeExCrop(id) { calls.push(['exchange', id]); return exchangeReply(id); },
    async farmTimeNPCGift(npc, id) { calls.push(['gift', npc, id]); return giftReply(npc, id); },
    async farmTimeFreeSilver() { return ok(); },
  };
  const result = new DesktopTimeYard().run({ cgi, catalog: giftCatalog, now, giftOptions: {
    autoTimeFriend: true, timeOnlyInRoom: true, timeStopGift: false, ...options,
  }, onAction: message => log.push(message) });
  return { calls, log, result };
}

const populatedYard = {
  oncegift: 1, tasklist: [], npc3_l: 5,
  roomlist: [{ roomid: 1, roomstatus: 1, vistorid: 158, vistorhobby: 1, endts: now + 86_400 }],
  npclist: [
    { npc_id: 158, favor_lv: 12, giftcount: 8, npc_power: 10 },
    { npc_id: 66, favor_lv: 5, giftcount: 9, npc_power: 10 },
  ],
  vt_20005: 1, crop_6118: 131, vt_20004: 1, crop_6113: 220,
};

test('住客先送偏好五品，库存不足按原作物配方兑换一件，只送到 NPC 体力上限', async () => {
  const { calls, result } = giftRound(populatedYard, {});
  await result;
  assert.deepEqual(calls, [['gift', 158, 20005], ['exchange', 20005], ['gift', 158, 20005]]);
});

test('访客选择按成品加可兑换量排序，住客离店当天与访客次数不足时按原版条件跳过', async () => {
  const { calls, result } = giftRound(populatedYard, { timeOnlyInRoom: false });
  await result;
  assert.deepEqual(calls.slice(-2), [['exchange', 20007], ['gift', 66, 20007]]);
  const today = giftRound({ ...populatedYard, roomlist: [{ ...populatedYard.roomlist[0], endts: now + 60 }] }, { timeOnlyInRoom: false });
  await today.result;
  assert.equal(today.calls.some(([, uid]) => uid === 66), false);
  const tooSoon = giftRound({ ...populatedYard, npc3_l: 4 }, { timeStopGift: false });
  await tooSoon.result;
  assert.deepEqual(tooSoon.calls, []);
  const skipVisitorGifts = giftRound({ ...populatedYard, npc3_l: 4 }, { timeStopGift: true });
  await skipVisitorGifts.result;
  assert.deepEqual(skipVisitorGifts.calls, [['gift', 158, 20005], ['exchange', 20005], ['gift', 158, 20005]]);
  const vacant = giftRound({ ...populatedYard, roomlist: [...populatedYard.roomlist, { roomid: 2, roomstatus: 0 }] }, { timeOnlyInRoom: false });
  await vacant.result;
  assert.deepEqual(vacant.calls, []);
});

test('赠礼回包不明时当前轮停止，跳过下一件兑换与赠礼', async () => {
  const unresolved = { ok: false, data: { ecode: -10000 }, raw: '', message: '超时' };
  const { calls, result } = giftRound(populatedYard, { timeOnlyInRoom: false }, () => unresolved);
  assert.equal(await result, unresolved);
  assert.deepEqual(calls, [['gift', 158, 20005]]);
});

test('赠礼按文本零确认，单件供奉成功后可送礼，赠礼回复的库存字段不覆盖本轮扣量', async () => {
  const receipt = { ecode: 0.5, vt_20005: 99, pkg: [{ name: '玉佩', num: '02' }],
    add_silver: '9007199254740993', add_favor: '03', favor_lv: '05', favor: '010', favormax: '100' };
  const { calls, log, result } = giftRound(populatedYard, {}, () => ok(receipt), () => ok({ ecode: 0.5, crop_6118: 0 }));
  assert.equal(await result, undefined);
  assert.deepEqual(calls, [['gift', 158, 20005], ['exchange', 20005], ['gift', 158, 20005]]);
  assert.deepEqual(log, Array(2).fill('时光庭院 情谊录 给[李白] 赠送 [杜康果酿]玉佩×02  获得：银子+9007199254740993  好感度+03 05级(010/100)'));
});

test('无偏好的礼物明确拒绝后按当前库存重选，文本 00 不扣赠礼额度', async () => {
  const home = { ...populatedYard, vt_20004: 5, vt_20007: 2, crop_6113: 0,
    npclist: populatedYard.npclist.map(npc => ({ ...npc, giftcount: npc.npc_id === 158 ? 10 : 9 })) };
  let attempts = 0;
  const { calls, log, result } = giftRound(home, { timeOnlyInRoom: false }, () => ok({ ecode: ++attempts === 1 ? '00' : '0' }));
  assert.equal(await result, undefined);
  assert.deepEqual(calls, [['gift', 66, 20004], ['gift', 66, 20004]]);
  assert.equal(log.length, 1);
});

test('庭院任务以当前库存补礼品、按门槛卖水稻、使用真实空摊循环上架与撤下', async () => {
  const calls = [];
  const cgi = {
    async farmTimeYardHome() { return ok({
      vt_20004: 1, crop_6114: 110, crop_6085: 2,
      roomlist: [], oncegift: 1, xiaotanlist: [{ xtid: 3, itemid: 1 }, { xtid: 9, itemid: 0 }], tasklist: [
        { tasktype: 1, npcid: 101, taskcurnum: 0, totalnum: '20004_2' },
        { tasktype: 5, npcid: 102, taskcurnum: 2, totalnum: 4 },
        { tasktype: 7, npcid: 103, taskcurnum: 1, totalnum: 3 },
        { tasktype: 10, npcid: 104, taskcurnum: 1, totalnum: 3 },
      ],
    }); },
    async farmTimeExCrop(id) { calls.push(['exchange', id]); return ok({ vt_20004: 2, crop_6114: 0 }); },
    async farmTimeSellCrop(...args) { calls.push(['sell', ...args]); return ok({ num: 2 }); },
    async farmTimeStallList(...args) { calls.push(['up', ...args]); return ok(); },
    async farmTimeStallRemove(...args) { calls.push(['down', ...args]); return ok(); },
    async farmTimeTaskCommit(id) { calls.push(['commit', id]); return ok(); },
    async farmTimeTaskCancel(id) { calls.push(['cancel', id]); return ok(); },
    async farmTimeFreeSilver() { return ok(); },
  };
  await new DesktopTimeYard().run({ cgi, catalog: giftCatalog, now, onAction() {} });
  assert.deepEqual(calls, [
    ['exchange', 20004], ['commit', 101], ['sell', 6085, 2], ['commit', 102],
    ['up', 9, 20004, 2], ['down', 9], ['up', 9, 20004, 2], ['down', 9], ['commit', 103], ['cancel', 104],
  ]);
});

test('时光农地低于十二万银子才出售未锁水稻，单笔最多 999', async () => {
  const calls = [];
  const cgi = {
    async getUserCrop(_bypass, buyway) {
      calls.push(buyway ? ['GetStorage', buyway] : ['GetStorage']);
      return ok({ crop: buyway ? [] : [{ cId: 6085, amount: 1500 }, { cId: 6120, amount: 1 }, { cId: 6085, amount: 300, isLock: 1 }] });
    },
    async farmTimeSellCrop(...args) { calls.push(args); return ok(); },
  };
  const riceCatalog = { crop: () => ({ name: '水稻', level: 1, sellPrice: 1 }), cropShopTags: () => ({ order: false, work: false }) };
  const options = { autoTimeLimitedSeed: true, timeAutoSellRice: true };
  assert.deepEqual(await sellTimeFarmRice(cgi, options, 120_000, riceCatalog), { sold: 0 });
  assert.deepEqual(await sellTimeFarmRice(cgi, { ...options, autoTimeLimitedSeed: false }, 100, riceCatalog), { sold: 0 });
  assert.deepEqual(calls.filter((c) => typeof c[0] === 'number'), []);
  calls.length = 0;
  assert.deepEqual(await sellTimeFarmRice(cgi, options, 119_999, riceCatalog), { sold: 1500 });
  assert.deepEqual(calls, [['GetStorage'], ['GetStorage', 1], [6085, 999], [6085, 501]]);
});
