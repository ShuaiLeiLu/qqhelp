import assert from 'node:assert/strict';
import test from 'node:test';
import { deflateSync } from 'node:zlib';
import { decodeDesktopPlantingSettings } from '../src/desktopPlantingImport.ts';
import { setImmediate } from 'node:timers/promises';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { MC_ACTIONS, NC_ACTIONS } from '../src/qq/actionRegistry.ts';
import { AutomaticWorkSuspended, CgiClient, withAutomaticWork } from '../src/qq/cgi.ts';
import { GameData, parseBirdTreeConfig } from '../src/qq/gamedata.ts';
import { birdTreeNeedsRefresh, birdUpgradeQuote, pickBirdHelper, readRanchBirdTree, runRanchBirdTree, upgradeRanchBird } from '../src/workers/modules/ranchBirdTree.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const uid = '80000000000000001';
const qq = '980001';
// At this instant the two-hour rest and four-hour work deadlines both equal the pasture clock.
const now = Date.UTC(2031, 4, 5, 18, 5, 1) / 1000;
const defaults = { ...RANCH_DEFAULTS, autoCallFlyHelp: false, autoSaleFly: false, birdDispatchRewards: [], birdLevelUpRewards: [] };
const row = (id, status, work_t, lv = 1, rank = 1) => ({ id, status, work_t, lv, rank });
const tree = (list = [], fields = {}) => ({ ecode: '0', reg: 1, list, tree_lv: 1, piece: 2, feather: 5, power: 0, fbird: { id: 0 }, flimit: 0, ...fields });
const species = (id) => id >= 1 && id <= 7 ? {
  name: `飞鸟 ${id}`, produceName: `果实 ${id}`, reward: id === 7 ? 1 : id, salePrice: id * 10,
  ranks: new Map([[1, new Map([[1, { pieces: 6, feathers: 2 }]])]]),
} : undefined;
const levels = (lv) => lv === 1 ? { slots: 1, upgradePower: 20 } : lv === 2 ? { slots: 2, upgradePower: 35 } : undefined;
const form = (fields = {}) => ({ farmTime: String(now), appid: '358', uIdx: uid, ...fields });
const key = (action) => {
  const url = new URL(MC_ACTIONS[action].url);
  return url.pathname === '/cgi-bin/cgi_bird_index' ? url.searchParams.get('act') : url.pathname + url.search;
};
const parse = (data, vip) => readRanchBirdTree({ ok: true, data }, now, species, vip);

function fixture(answers = {}, balance = 100, events = {}) {
  const calls = [];
  const notes = [];
  const session = {
    uId: uid, qq, loggedIn: true, now: () => now * 1000, ranchNow: () => now * 1000, farmNow: () => now * 1000,
    authMode: () => 'oauth', gtk: () => '', syncServerUnixSec() {},
    async fetch(url, init) {
      const parsed = new URL(url);
      const action = parsed.pathname === '/cgi-bin/cgi_bird_index' ? parsed.searchParams.get('act') : parsed.pathname + parsed.search;
      const fields = Object.fromEntries(new URLSearchParams(init.body));
      calls.push([action, fields]);
      const source = answers[action];
      const data = typeof source === 'function' ? source(fields) : source;
      if (data instanceof Response) return data.clone();
      return new Response(JSON.stringify(data ?? { ecode: 0 }));
    },
  };
  const cgi = new CgiClient(session, '', events);
  cgi.setPacing(false);
  const ctx = { cgi, species, treeLevel: levels, now: () => now, check: (reply) => !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil,
    friends: [], blockClock() {}, stopForCoins() {}, note: (label) => notes.push(label), publish() {}, refresh: async () => undefined,
    gold: () => balance };
  return { ctx, calls, notes, cgi, session };
}

test('飞鸟独立读取求助次数和栖息减时，权益表缺级时仍按账号等级判断蓝岚', async () => {
  const { vip } = parseBirdTreeConfig(`<gameVIPJson><![CDATA[[
    {"lv":"3","flybird_idle":"$708"},{"lv":"03","flybird_idle":6000},
    {"lv":4,"help_flybird":9007199254740995},{"lv":5,"help_flybird":-3}
  ]]]></gameVIPJson>`);
  const rest = tree([row(7, 1, now - 5400)]);
  assert.equal(parse(rest, vip.get(3)).birds[0].readyAt, now);
  assert.equal(vip.get(3).helpers, 1);
  assert.equal(vip.get(5).helpers, 1);
  const { ctx, calls, session, cgi } = fixture();
  await runRanchBirdTree({ ...ctx, vip: vip.get(4), friends: [{ uid, qq: Number(qq) }] },
    parse(tree([], { flimit: 2 })), { ...defaults, autoCallFlyHelp: true });
  assert.deepEqual(calls.map(([action]) => action), [key('BirdHelpList')]);
  const worker = new AccountWorker(1, session, cgi, { birdTreeVip: lv => vip.get(lv) }, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
  worker.ranchRewardProfile = { vip: 9, expiresAt: now + 1 };
  const home = parse(tree([row(7, 1, now - 7200)]));
  const options = { ...defaults, birdDispatchRewards: [home.birds[0].reward] };
  assert.equal(birdTreeNeedsRefresh(home, now, options, 1, worker.ranchBirdVip()), true);
  worker.ranchRewardProfile.expiresAt = now;
  assert.equal(birdTreeNeedsRefresh(home, now, options, 1, worker.ranchBirdVip()), false);
});

test('派遣普通鸟期间 VIP 到期，同轮后续蓝岚重新检查资格', async () => {
  let clock = now;
  const { calls, session, cgi } = fixture({ [key('BirdWork')]: () => { clock++; return { ecode: -1 }; } });
  session.ranchNow = () => clock * 1000;
  const worker = new AccountWorker(1, session, cgi, { bird: species, birdTreeLevel: levels },
    { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false });
  worker.ranchRewardProfile = { vip: 2, expiresAt: now + 1 };
  const home = parse(tree([row(1, 1, now - 7200), row(7, 1, now - 7200)]));
  await runRanchBirdTree(worker.ranchBirdContext(worker.ranchAuthRevision), home,
    { ...defaults, birdDispatchRewards: [home.birds[0].reward] });
  assert.deepEqual(calls, [[key('BirdWork'), form({ id: '1' })]]);
});

test('大树按状态从 work_t 和 ftime 计算二小时或四小时，VIP 缩短栖息', () => {
  const data = tree([row(1, 1, now - 6000), row(2, 2, now - 14400), row(0, 1, 0)], {
    fbird: { id: 3, lv: 5, rank: 3 }, ftime: now - 15_000,
  });
  const vip = { level: 4, helpers: 3, idleReduction: 1800 };
  const home = parse(data, vip);
  assert.deepEqual(home.emptySlots, [3]);
  assert.deepEqual(parse(tree([row(256, 2, 0), row(0, 1, 0)])).emptySlots, [1, 2]);
  const partial = parse(tree([row(0, 1, 0), { id: 1, name: '未报等级', status: 2, work_t: now },
    row(2, 1, now, -1, 0)]));
  assert.deepEqual(partial.emptySlots, [1]);
  assert.deepEqual(partial.birds.map(({ slot, id, lv, rank }) => [slot, id, lv, rank]), [[2, 1, 0, 0], [3, 2, -1, 0]]);
  assert.equal(partial.occupiedForagingSlots, 1);
  assert.deepEqual(home.birds.map(({ id, slot, status, readyAt }) => [id, slot, status, readyAt]), [
    [1, 1, 1, now - 600], [2, 2, 2, now], [3, 4, 3, now - 600],
  ]);
  assert.equal(birdTreeNeedsRefresh(home, now, defaults, 1, vip), true);
  assert.equal(parse({ ...data, ecode: -18 }), undefined);
  assert.equal(parse({ ...data, reg: undefined }), undefined);
});

test('购买碎片按原版 ecode 文本决定是否继续升级', async () => {
  for (const [ecode, accepted] of [[0, true], ['0', true], ['00', false], ['-0', false], [false, false],
    [null, false], [0.5, true], [-0.5, false], [0.0001, true], [0.00009999, false],
    [0.999999999999999, true], [0.9999999999999999, false]]) {
    const { ctx, calls } = fixture({ [key('BirdBuyPiece')]: { ecode } });
    const home = parse(tree([row(3, 1, now)]));
    assert.equal(await upgradeRanchBird(ctx, home, home.birds[0]), accepted ? 'success' : 'failed', JSON.stringify(ecode));
    assert.deepEqual(calls.map(([action]) => action), accepted ? [key('BirdBuyPiece'), key('BirdLevelUp')] : [key('BirdBuyPiece')]);
  }
});

test('飞鸟菜单保留碎片富余的负数报价，自动升级另查正材料总量', async () => {
  for (const [lv, feathers, gold, enabled] of [[1, 2, -20, true], [1, 1, -20, false], [2, 0, -80, true]]) {
    const { ctx, calls } = fixture({}, 0);
    const home = parse(tree([row(2, 1, now, lv)], { piece: 8, feather: feathers }));
    const bird = home.birds[0];
    const quote = birdUpgradeQuote(home, bird, species(2), 0);
    assert.deepEqual([quote.gold, quote.affordable], [gold, enabled]);
    if (lv === 2) assert.equal(await upgradeRanchBird(ctx, home, bird), 'ineligible');
    assert.equal(await upgradeRanchBird(ctx, home, bird, true), enabled ? 'success' : 'ineligible');
    assert.deepEqual(calls.map(([action]) => action), enabled ? ['lvup'] : []);
  }
});

test('同号飞鸟升级按所选栏位记品阶、原名及升级前等级', async () => {
  const raw = '{"ecode":0,"reg":1,"tree_lv":1,"piece":2,"feather":5,"power":0,"list":[' +
    '{"id":2,"rank":1,"lv":3,"name":"旧鸟","status":1},' +
    '{"id":9007199254741250,"rank":9007199254740993,"lv":9007199254740993,"name":" 新鸟 ","status":4294967297}]}';
  for (const manual of [true, false]) {
    let reads = 0;
    const { cgi, calls, session } = fixture({ [key('GetTreeHome')]: () => ++reads === 1 ? new Response(raw) : tree([]) });
    const worker = new AccountWorker(1, session, cgi, { bird: species, birdTreeLevel: levels }, { push() {} },
      FARM_DEFAULTS, { ...defaults, birdLevelUpRewards: ['经验'] }, { ...GLOBAL_DEFAULTS, enablePacing: false });
    const notes = [];
    worker.log = (_, message) => notes.push(message);
    worker.status.ranch.goldDiamond = 40;
    await worker.refreshRanchBirdTree();
    if (manual) {
      const result = await worker.executePopupAction('升级飞鸟', 'ranch', { targetId: 2, birdSlot: 2, menu: 'BirdMenu' });
      assert.equal(result.ok, true);
    } else {
      worker.status.state = 'working';
      worker.manualWork.ranch = true;
      worker.workPhase.ranch = { state: 'working', revision: 1 };
      await worker.runCurrentRanchBirdTree();
    }
    assert.deepEqual(calls.map(([action]) => action), ['index', 'buypiece', 'lvup', 'index']);
    assert.deepEqual(calls[2][1], form({ id: '2' }));
    assert.ok(notes.includes('购买[羽毛碎片]×4 金钻-40'));
    assert.ok(notes.includes('升级飞鸟 [C] 新鸟 (1级) 成功'));
  }
});

test('飞鸟目录分项读取材料和费用，同号物种保留已载入的其他等级', async () => {
  const { birds } = parseBirdTreeConfig(`<flybirdJSON><![CDATA[[
    {"id":"1","A":[{"level":"1","lvup_piece":"$5","cost":9007199254740993}]},
    {"id":1,"name":"甲","sale_type":"1","A":[{"level":"2","lvup_feather":3},{"level":"01","cost":87}]}
  ]]]></flybirdJSON>`);
  const species = id => birds.get(id);
  const home = readRanchBirdTree({ ok: true, data: tree([
    { ...row(1, 1, now - 7200, 1, 3), name: '甲一' }, { ...row(1, 2, now, 2, 3), name: '甲二' },
  ]) }, now, species);
  const { ctx, calls } = fixture();
  const messages = [];
  await runRanchBirdTree({ ...ctx, species, treeLevel: () => ({ slots: 2, upgradePower: 100 }), note: (_, msg) => messages.push(msg) },
    home, { ...defaults, birdLevelUpRewards: ['金钻'], birdDispatchRewards: ['金钻'] });
  assert.deepEqual(calls.map(([action]) => action), ['buypiece', 'lvup', 'lvup', 'work']);
  assert.equal(calls[0][1].num, '3');
  assert.equal(home.feathers, 2);
  assert.equal(messages.at(-1), '派遣飞鸟 [A]甲一(1级) 去觅食 金币-9007199254740993');
});

test('栖息结束秒内巡检与派遣按同一日期判断，回读失败时保留新的四小时日期', async () => {
  const end = 1800000000;
  const home = parse(tree([row(1, 1, end - 7200)]));
  const options = { ...defaults, birdDispatchRewards: [home.birds[0].reward] };
  assert.equal(birdTreeNeedsRefresh(home, end, options, 1), false);
  assert.equal(birdTreeNeedsRefresh(home, end + 0.25, options, 1), true);
  const { ctx, calls } = fixture();
  await runRanchBirdTree({ ...ctx, now: () => end + 0.25 }, home, options);
  assert.deepEqual(calls.map(([action]) => action), [key('BirdWork')]);
  assert.equal(home.birds[0].readyAt, end + 0.25 + 14400);
  assert.equal(birdTreeNeedsRefresh(home, end + 1, options, 1), false);
});

test('派遣日志使用当前栏位的品阶、名字、等级与目录金币费用', async () => {
  const data = new GameData();
  await data.refresh();
  const home = readRanchBirdTree({ ok: true, data: tree([
    { ...row(1, 1, now - 7200, 1, 3), name: '第一栏' },
    { ...row(1, 1, now - 7200, 2, 3), name: '第二栏' },
    { ...row(1, 1, now - 7200, 3, 3), name: '被拒栏' },
  ]) }, now, id => data.bird(id));
  const replies = [{ ecode: 0, cost: 1 }, { ecode: 0, cost: 1 }, { ecode: -1 }];
  const { ctx, calls } = fixture({ work: () => replies.shift() });
  const messages = [];
  await runRanchBirdTree({ ...ctx, species: id => data.bird(id), note: (_, message) => messages.push(message) },
    home, { ...defaults, birdDispatchRewards: ['金钻'] });
  assert.deepEqual(calls.map(([action, fields]) => [action, fields.id]), [['work', '1'], ['work', '1'], ['work', '1']]);
  assert.deepEqual(home.birds.map(bird => bird.readyAt), [now + 14400, now + 14400, now]);
  assert.deepEqual(messages, ['派遣飞鸟 [A]第一栏(1级) 去觅食 金币-24000', '派遣飞鸟 [A]第二栏(2级) 去觅食 金币-27000']);
});

test('自动飞鸟按材料买缺口，按状态收获，按大树新容量和原版奖励顺序评估整轮派遣', async () => {
  const { ctx, calls, notes } = fixture();
  const home = parse(tree([
    row(2, 1, now - 7200), row(3, 1, now - 7200), row(1, 1, now - 7200), row(4, 2, now - 14400),
    row(5, 2, now - 14399),
  ], { power: 20 }));
  const saved = { LevelUpJB: 'false', LevelUpJZ: 0, BirdJY: 1, BirdJB: true, BirdJZ: '0', BirdJL: '' };
  const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify(saved)));
  await runRanchBirdTree(ctx, home, { ...defaults, ...ranchOptions });
  assert.deepEqual(calls, [
    [key('BirdBuyPiece'), form({ num: '4' })],
    [key('BirdLevelUp'), form({ id: '3' })],
    [key('BirdHarvest'), form({ id: '4' })],
    [key('TreeLevelUp'), form()],
    [key('BirdWork'), form({ id: '1' })],
    [key('BirdWork'), form({ id: '3' })],
    [key('BirdWork'), form({ id: '2' })],
  ]);
  assert.equal(ctx.gold(), 100);
  assert.equal(home.pieces, 0);
  assert.equal(home.feathers, 3);
  assert.deepEqual(notes, ['购买羽毛碎片', '升级飞鸟', '收取飞鸟', '升级栖息大树', '派遣飞鸟', '派遣飞鸟', '派遣飞鸟']);
});

test('代管和 VIP 蓝岚限制按原版分支生效，果实逐项使用 rep 的库存出售', async () => {
  const { ctx, calls } = fixture({
    [key('BirdBag')]: { ecode: 0, rep: [{ id: 2, num: 3 }, { id: 1, num: 0 }, { id: 3, num: 8 }] },
  });
  const data = tree([row(4, 2, now - 14400), row(7, 1, now - 7200)], { sz_s: 1, sz_t: now + 1, power: 20 });
  const on = { ...defaults, birdDispatchRewards: ['金钻'], birdLevelUpRewards: ['金钻'], autoSaleFly: true };
  await runRanchBirdTree(ctx, parse(data), on);
  assert.deepEqual(calls.splice(0), [
    [key('BirdBag'), form()], [key('BirdSale'), form({ id: '2', num: '3' })], [key('BirdSale'), form({ id: '3', num: '8' })],
  ]);
  const expired = { ...data, sz_t: now, power: 0, list: [row(7, 1, now - 7200)] };
  await runRanchBirdTree(ctx, parse(expired), { ...on, autoSaleFly: false });
  assert.deepEqual(calls, []);
  const vip = { level: 2, helpers: 2, idleReduction: 0 };
  await runRanchBirdTree({ ...ctx, vip }, parse(expired, vip), { ...on, autoSaleFly: false });
  assert.deepEqual(calls.map(([action]) => action), [key('BirdBuyPiece'), key('BirdLevelUp'), key('BirdWork')]);
});

test('自家与协助收果分别记录原版回执，正数神羽保留数量原文', async () => {
  const { ctx, calls } = fixture({
    [key('BirdHarvest')]: ({ id }) => id === '2'
      ? new Response('{"ecode":0,"output":9007199254740993,"power":7,"feather":"03"}')
      : { ecode: 0, output: 4, feather: -1 },
    [key('HelpBirdHarvest')]: new Response('{"ecode":"0","name":9007199254740993,"num":9007199254740995,"power":2}'),
  });
  const home = parse(tree([{ ...row(2, 2, now - 14400, 5, 3), name: ' 鸣鸟 ' },
    row(1, 2, now - 14400)], { fbird: { id: 3, name: '回包别名', lv: 1, rank: 1 }, ftime: now - 14400 }));
  assert.deepEqual(home.birds.map(bird => bird.name), [' 鸣鸟 ', '', '飞鸟 3']);
  const messages = [];
  await runRanchBirdTree({ ...ctx, note: (_, message) => messages.push(message) }, home, defaults);
  assert.deepEqual(calls.map(([action]) => action), [key('BirdHarvest'), key('BirdHarvest'), key('HelpBirdHarvest')]);
  assert.deepEqual(messages, ['在栖息大树收获 [A] 鸣鸟 (5级) 果实 2+9007199254740993 精力值+7 飞鸟神羽+03',
    '在栖息大树收获 [C](1级) 果实 1+4 精力值+0', '在栖息大树收获好友协助 9007199254740993×9007199254740995 精力点+2']);
  assert.equal(home.birds.at(-1).status, 3);
  assert.equal(home.birds.at(-1).readyAt, now);
});

test('大树首页从原始 JSON 读取数值鸟名，文本鸟名保留前导零', async () => {
  const body = '{"ecode":"0","reg":1,"list":[{"id":1,"lv":1,"rank":1,"status":1,"name":9007199254740993},' +
    '{"id":2,"lv":1,"rank":1,"status":1,"name":"003"}]}';
  const { cgi } = fixture({ index: new Response(body) });
  const home = readRanchBirdTree(await cgi.getPastureBirds(uid), now, species);
  assert.deepEqual(home.birds.map(bird => bird.name), ['9007199254740993', '003']);
});

test('飞鸟果实按背包顺序出售同号行，按原目录价和有符号乘积记录收益', async () => {
  const raw = '{"ecode":"0","rep":[{"id":9007199254740993,"num":9007199254740995},{"id":2,"num":"+$2"},' +
    '{"id":3,"num":2.5},{"id":4,"num":4294967297},{"id":1,"num":4294967295},' +
    '{"id":5,"num":0},{"id":6,"num":-1},{"id":5,"num":1},{"id":6,"num":3},{"id":99,"num":4}]}';
  const { ctx, calls } = fixture({ [key('BirdBag')]: new Response(raw) });
  const sales = [];
  await runRanchBirdTree({ ...ctx, note: (_, message) => sales.push(message) }, parse(tree()), { ...defaults, autoSaleFly: true });
  assert.deepEqual(calls.filter(([action]) => action === key('BirdSale')).map(([, fields]) => [fields.id, fields.num]),
    [['1','3'], ['2','2'], ['3','2'], ['4','1'], ['1','-1'], ['5','1'], ['6','3'], ['99','4']]);
  assert.deepEqual(sales, ['卖出果实 1×3  金钻+30', '卖出果实 2×2  经验+40', '卖出果实 3×2  金币+60',
    '卖出果实 4×1  精力+40', '卖出果实 1×-1  金钻+-10', '卖出×1  +0', '卖出×3  +0', '卖出×4  +0']);
});

test('导入栖息大树设置后，求助与果实出售可分别启停', async () => {
  const friends = [{ uid: '80000000000000002', qq: 910001 }];
  for (const [document, help, sale] of [
    [{ AutoCallFlyHelp: 0, AutoSaleFly: null }, false, false],
    [{ AutoCallFlyHelp: 'false', AutoSaleFly: '' }, true, false],
    [{ AutoCallFlyHelp: false, AutoSaleFly: 1 }, false, true],
    [{ AutoCallFlyHelp: true, AutoSaleFly: '0' }, true, true],
  ]) {
    const { ranchOptions } = decodeDesktopPlantingSettings(deflateSync(JSON.stringify(document)));
    const { ctx, calls } = fixture({ [key('BirdBag')]: { ecode: 0, rep: [{ id: 2, num: 3 }] },
      [key('BirdHelpList')]: { BirdList: { '910001': { rank: 3, lv: 2 } } } });
    await runRanchBirdTree({ ...ctx, friends }, parse(tree()),
      { ...defaults, autoCallFlyHelp: !help, autoSaleFly: !sale, ...ranchOptions });
    for (const [action, enabled] of [['BirdHelpList', help], ['HelpBirdWork', help], ['BirdBag', sale], ['BirdSale', sale]]) {
      assert.equal(calls.filter(([name]) => name === key(action)).length, Number(enabled), action);
    }
  }
});

test('好友求助用 QQ、UID 清单选择最高品阶和等级，已协助飞鸟到期只走自家 fget', async () => {
  const roster = [{ uid: '80000000000000002', qq: 910001 }, { uid: '80000000000000003', qq: 910002 }];
  const candidates = { BirdList: { '910001': { rank: 3, lv: 9 }, '910002': '{"rank":4,"lv":2}', '999999': { rank: 4, lv: 10 } } };
  const { ctx, calls } = fixture({ [key('BirdHelpList')]: candidates });
  assert.equal(pickBirdHelper({ ok: true, data: { BirdList: JSON.stringify(candidates.BirdList) } }, roster), '910002');
  await runRanchBirdTree({ ...ctx, friends: roster }, parse(tree()), { ...defaults, autoCallFlyHelp: true });
  assert.deepEqual(calls.splice(0), [
    [key('BirdHelpList'), form({ friend_uids: roster.map((friend) => friend.uid).join(','), friend_uins: '910001,910002', op: '5' })],
    [key('HelpBirdWork'), form({ fuin: '910002' })],
  ]);
  const helping = tree([], { fbird: { id: 3, lv: 5, rank: 3 }, ftime: now - 14400 });
  await runRanchBirdTree({ ...ctx, friends: roster }, parse(helping), { ...defaults, autoCallFlyHelp: true });
  assert.deepEqual(calls, [[key('HelpBirdHarvest'), form()]]);
});

test('助阵槽以返回的 id 判断，同分候选按原版无符号哈希顺序选择', async () => {
  const roster = [{ uid: '80000000000000002', qq: 910001 }, { uid: '80000000000000003', qq: 910002 },
    { uid: '80000000000000004', qq: 999999 }];
  const ties = { BirdList: { '910001': { rank: 1, lv: 2 }, '999999': { rank: 1, lv: 2 }, '910002': { rank: 1, lv: 2 } } };
  assert.equal(pickBirdHelper({ ok: true, data: ties }, roster), '910002');
  assert.equal(pickBirdHelper({ ok: true, data: { BirdList: { 910001: { rank: 0, lv: 2 } } } }, roster), '910001');
  const { ctx, calls } = fixture({ [key('BirdHelpList')]: ties });
  const options = { ...defaults, autoCallFlyHelp: true };
  const working = { ...ctx, friends: roster };
  const incomplete = parse(tree([], { fbird: { id: 3 } }));
  assert.deepEqual(incomplete.birds.map(({ slot, id, lv, rank, readyAt }) => [slot, id, lv, rank, readyAt]),
    [[1, 3, 0, 0, 14400]]);
  await runRanchBirdTree(working, incomplete, options);
  assert.deepEqual(calls.splice(0).map(([action]) => action), [key('HelpBirdHarvest')]);
  await runRanchBirdTree(working, parse(tree([], { fbird: undefined })), options);
  await runRanchBirdTree(working, parse(tree([], { flimit: 1 })), options);
  assert.deepEqual(calls, []);
  await runRanchBirdTree({ ...working, vip: { level: 2, helpers: 2, idleReduction: 0 } }, parse(tree([], { flimit: 1 })), options);
  assert.deepEqual(calls.map(([action]) => action), [key('BirdHelpList'), key('HelpBirdWork')]);
  assert.equal(calls.at(-1)[1].fuin, '910002');
});

test('飞鸟求助按数值匹配好友，按候选品阶等级的低位选取并发送十进制 QQ', async () => {
  const friends = [{ uid: '80000000000000002', qq: 910001 }, { uid: '80000000000000003', qq: 910002 }];
  const candidate = '{"rank":9007199254740995,"lv":"+$9"}';
  for (const serialized of [false, true]) {
    const list = '{"910001":{"rank":3,"lv":8},"+$DE2B2":' + (serialized ? JSON.stringify(candidate) : candidate) + '}';
    const payload = '{"BirdList":' + (serialized ? JSON.stringify(list) : list) + '}';
    const { ctx, calls } = fixture({ [key('BirdHelpList')]: new Response(payload) });
    const notes = [];
    await runRanchBirdTree({ ...ctx, friends, note: (_, message) => notes.push(message) },
      parse(tree([], { flimit: undefined, fbird: { id: '0x0' } })), { ...defaults, autoCallFlyHelp: true });
    assert.deepEqual(calls.map(([action]) => action), [key('BirdHelpList'), key('HelpBirdWork')]);
    assert.equal(calls[1][1].fuin, '910002');
    assert.deepEqual(notes, ['请求最高级飞鸟协助成功']);
  }
});

test('飞鸟求助保留全名册顺序和长 QQ，选中高分好友时提交精确十进制号码', async () => {
  const friends = [
    { uid: '101', qq: 0, exactQq: '9007199254740992' },
    { uid: '102', qq: 0 },
    { uid: '103', qq: 0, exactQq: '9007199254740993' },
  ];
  const BirdList = { '9007199254740992': { rank: 1, lv: 1 }, '09007199254740993': { rank: 2, lv: 1 } };
  const { ctx, calls } = fixture({ [key('BirdHelpList')]: { BirdList } });
  await runRanchBirdTree({ ...ctx, friends }, parse(tree()), { ...defaults, autoCallFlyHelp: true });
  assert.deepEqual(calls, [
    [key('BirdHelpList'), form({ friend_uids: '101,102,103', friend_uins: '9007199254740992,0,9007199254740993', op: '5' })],
    [key('HelpBirdWork'), form({ fuin: '9007199254740993' })],
  ]);
});

test('助阵收取覆盖本轮旧回读标记，后续派遣确认可重新置位', async () => {
  const data = tree([row(1, 2, now - 14400), row(2, 1, now - 7200)], {
    power: 20, fbird: { id: 3, lv: 1, rank: 1 }, ftime: now - 14400,
  });
  const harvest = [key('BirdHarvest'), key('HelpBirdHarvest'), key('TreeLevelUp')];
  const scenarios = [
    { assisted: { ecode: -7, direction: '精力不足' }, dispatch: false, reads: 0, actions: harvest },
    { assisted: { ecode: 0 }, dispatch: false, reads: 1, actions: harvest },
    { assisted: { ecode: -7, direction: '精力不足' }, dispatch: true, reads: 1, actions: [...harvest, key('BirdWork')] },
  ];
  for (const { assisted, dispatch, reads, actions } of scenarios) {
    const { ctx, calls, notes } = fixture({ [key('HelpBirdHarvest')]: assisted });
    const home = parse(data);
    const levelsPublished = [];
    let refreshed = 0;
    await runRanchBirdTree({ ...ctx, publish: (state) => levelsPublished.push(state.level), refresh: async () => { refreshed++; } }, home,
      { ...defaults, birdDispatchRewards: dispatch ? ['经验'] : [] });
    assert.deepEqual(calls.map(([action]) => action), actions);
    assert.equal(refreshed, reads);
    assert.deepEqual(levelsPublished, [2]);
    assert.ok(notes.includes('收取飞鸟'));
  }
});

test('重复首页按原版重新派遣，超过八次后仍由实际回包结束同轮', async () => {
  const unchanged = tree([row(2, 1, now - 7200)]);
  let dispatches = 0;
  const { cgi, calls, session } = fixture({
    [key('GetTreeHome')]: unchanged,
    [key('BirdWork')]: () => ++dispatches <= 10 ? { ecode: 0 } : { ecode: -7, direction: '觅食槽位已满' },
  });
  const worker = new AccountWorker(1, session, cgi, { bird: species, birdTreeLevel: levels }, { push() {} }, FARM_DEFAULTS,
    { ...defaults, birdDispatchRewards: ['经验'] }, { ...GLOBAL_DEFAULTS, enablePacing: false });
  worker.status.state = 'working';
  worker.status.onlineSince = Date.now();
  worker.manualWork.ranch = true;
  worker.advanceWorkSchedule();
  await worker.refreshRanchBirdTree();
  assert.equal(await worker.runCurrentRanchBirdTree(), true);
  assert.deepEqual(calls.map(([action, { id }]) => [action, id]),
    Array.from({ length: 11 }, () => [['index', undefined], ['work', '2']]).flat());
});

test('确认派遣先记入四小时倒计时，拒绝或缺字段的首页保留缓存', async () => {
  for (const failure of [{ ecode: -7 }, { ecode: 0 }]) {
    let home = tree([row(2, 1, now - 7200), row(3, 1, now - 7200)]);
    let clock = now;
    const { cgi, calls, session } = fixture({
      [key('GetTreeHome')]: () => home,
      [key('BirdWork')]: () => { clock += 5; home = failure; return { ecode: 0 }; },
    });
    session.ranchNow = () => clock * 1000;
    const worker = new AccountWorker(1, session, cgi, { bird: species, birdTreeLevel: levels }, { push() {} }, FARM_DEFAULTS,
      { ...defaults, birdDispatchRewards: ['经验'] }, { ...GLOBAL_DEFAULTS, enablePacing: false });
    worker.status.state = 'working';
    worker.status.onlineSince = Date.now();
    worker.manualWork.ranch = true;
    worker.advanceWorkSchedule();
    await worker.refreshRanchBirdTree();
    await worker.runCurrentRanchBirdTree();
    assert.deepEqual(calls.map(([action]) => action), ['index', 'work', 'index']);
    assert.equal(worker.lastRanchBirdTree.occupiedForagingSlots, 0);
    assert.deepEqual(worker.snapshot().ranch.birds.map(({ id, status, readyAt }) => [id, status, readyAt]),
      [[2, '栖息中', (now + 5 + 14400) * 1000], [3, '栖息中', now * 1000]]);
    home = tree([row(2, 2, now), row(3, 1, now - 7200)]);
    await worker.refreshRanchBirdTree();
    assert.equal(worker.lastRanchBirdTree.occupiedForagingSlots, 1);
    assert.equal(worker.snapshot().ranch.birds[0].status, '觅食中');
    assert.equal(worker.snapshot().ranch.birds[0].readyAt, (now + 14400) * 1000);
  }
});

test('同轮重读重新核对好友助阵和飞鸟果实袋', async () => {
  const friend = { uid: '80000000000000002', qq: 910001 };
  let attempts = 0;
  const { ctx, calls } = fixture({
    [key('BirdHelpList')]: { BirdList: { [friend.qq]: { rank: 1, lv: 1 } } },
    [key('HelpBirdWork')]: () => ++attempts === 1 ? { ecode: 0 } : { ecode: -7 },
    [key('BirdBag')]: { ecode: 0, rep: [{ id: 2, num: 3 }] },
  });
  const getHome = () => parse(tree());
  let reads = 0;
  await runRanchBirdTree({ ...ctx, friends: [friend], refresh: async () => { reads++; return getHome(); } }, getHome(),
    { ...defaults, autoCallFlyHelp: true, autoSaleFly: true });
  const pass = [key('BirdHelpList'), key('HelpBirdWork'), key('BirdBag'), key('BirdSale')];
  assert.deepEqual(calls.map(([action]) => action), [...pass, ...pass]);
  assert.equal(reads, 1);
});

test('首次开通按重新读取的 reg 决定下一次登记', async () => {
  let attempts = 0;
  const { cgi, calls, session } = fixture({
    [key('GetTreeHome')]: () => tree([], { reg: attempts >= 2 ? 1 : 0 }),
    [key('GetTreeGift')]: () => ({ ecode: ++attempts === 1 ? -7 : 0 }),
  });
  const worker = new AccountWorker(1, session, cgi, { bird: species, birdTreeLevel: levels }, { push() {} }, FARM_DEFAULTS,
    defaults, { ...GLOBAL_DEFAULTS, enablePacing: false });
  await worker.refreshRanchBirdTree();
  assert.deepEqual(calls.map(([action]) => action), ['index', 'xs', 'index', 'xs', 'index']);
  assert.equal(worker.snapshot().ranch.birdTree.registered, true);
});

test('大树登记检查完整整数是否为零，非零回读直接采用该首页', async () => {
  for (const raw of ['-1', '4294967296', '9223372036854775807']) {
    const homes = ['false', '"0x0"', raw];
    const { cgi, calls, session } = fixture({
      [key('GetTreeHome')]: () => {
        assert.ok(homes.length);
        return new Response('{"ecode":0,"reg":' + homes.shift() + ',"tree_lv":3}');
      },
      [key('GetTreeGift')]: { ecode: -7 },
    });
    const worker = new AccountWorker(1, session, cgi, { bird: species, birdTreeLevel: levels }, { push() {} },
      FARM_DEFAULTS, defaults, { ...GLOBAL_DEFAULTS, enablePacing: false });
    await worker.refreshRanchBirdTree();
    assert.deepEqual(calls.map(([action]) => action), ['index', 'xs', 'index', 'xs', 'index']);
    assert.equal(worker.snapshot().ranch.birdTree.level, 3);
    assert.equal(worker.snapshot().ranch.birdTree.registered, true);
  }
});

test('大树分开读取升级门槛与槽数，升级后按新等级槽数派遣', async () => {
  const { trees } = parseBirdTreeConfig(`<flybirdTreeJSON><![CDATA[[
    {"lv":"1","lvlup_power":"$14"},{"lv":2,"slot":"$2"},{"lv":"02","slot":0}
  ]]]></flybirdTreeJSON>`);
  const { ctx, calls } = fixture({ work: { ecode: -1 } });
  await runRanchBirdTree({ ...ctx, treeLevel: lv => trees.get(lv) },
    parse(tree([row(2, 1, now - 7200)], { power: 20 })), { ...defaults, birdDispatchRewards: ['经验'] });
  assert.deepEqual(calls.map(([action]) => action), ['treelv', 'work']);
  assert.deepEqual(trees.get(2), { slots: 2, upgradePower: 0 });
});

test('二十级栖息大树按原目录零门槛判断，确认后同轮使用新等级容量', async () => {
  const data = new GameData();
  await data.refresh();
  assert.deepEqual(data.birdTreeLevel(20), { slots: 20, upgradePower: 0 });
  for (const [power, code, expected] of [[0, '0', ['treelv']], [0, '00', ['treelv', 'work']], [-1, '0', ['work']]]) {
    const raw = '{"ecode":0,"reg":1,"list":[{"id":2,"lv":1,"rank":1,"status":1,"work_t":1}],"tree_lv":9007199254741012,' +
      '"power":' + power + ',"piece":9007199254740995,"feather":9007199254740997}';
    const { ctx, calls, cgi } = fixture({ index: new Response(raw), treelv: { ecode: code }, work: { ecode: -1 } });
    const home = readRanchBirdTree(await cgi.getPastureBirds(uid), now, species);
    assert.deepEqual([home.level, home.pieces, home.feathers], [20, 3, 5]);
    const messages = [];
    await runRanchBirdTree({ ...ctx, treeLevel: lv => data.birdTreeLevel(lv), note: (_, message) => messages.push(message) },
      home, { ...defaults, birdDispatchRewards: ['经验'] });
    assert.deepEqual(calls.slice(1).map(([action]) => action), expected);
    const upgraded = power === 0 && code === '0';
    assert.equal(home.level, upgraded ? 21 : 20);
    assert.deepEqual(messages, upgraded ? ['升级栖息大树成功'] : []);
  }
});

test('大树单独升级更新工作器快照，不额外刷新首页', async () => {
  const { cgi, calls, session } = fixture({ [key('GetTreeHome')]: tree([], { power: 20 }) });
  const worker = new AccountWorker(1, session, cgi, { bird: species, birdTreeLevel: levels }, { push() {} }, FARM_DEFAULTS,
    defaults, { ...GLOBAL_DEFAULTS, enablePacing: false });
  await worker.refreshRanchBirdTree();
  worker.status.state = 'working';
  worker.status.onlineSince = Date.now();
  worker.manualWork.ranch = true;
  worker.advanceWorkSchedule();
  await worker.runCurrentRanchBirdTree();
  assert.deepEqual(calls.map(([action]) => action), ['index', key('TreeLevelUp')]);
  assert.equal(worker.snapshot().ranch.birdTree.level, 2);
});

test('自家及协助飞鸟从零或缺省时间计算到期秒，按栏位顺序收取再派遣', async () => {
  const home = parse(tree([row(1, 1, undefined), row(2, 2, 0), row(3, 2, undefined), row(4, 2, '-1')],
    { fbird: { id: 5, rank: 1, lv: 1 } }));
  assert.deepEqual(home.birds.map(bird => bird.readyAt), [7200, 14400, 14400, 14399, 14400]);
  assert.equal(home.occupiedForagingSlots, 0);
  const { ctx, calls } = fixture();
  await runRanchBirdTree(ctx, home, { ...defaults, birdDispatchRewards: ['金钻'] });
  assert.deepEqual(calls.map(([action, form]) => [action, form.id]), [
    ['harvest', '2'], ['harvest', '3'], ['harvest', '4'], ['fget', undefined], ['work', '1'],
  ]);
});

test('普通列表状态 3 保留零日期，独立计时器与首页收取各用自己的到期条件', async () => {
  const home = parse(tree([row(1, 3, now + 1000)], {
    fbird: { id: 2, lv: 1, rank: 1 }, ftime: now,
  }));
  assert.equal(home.birds[0].readyDay, 0);
  assert.equal(home.birds[0].readyAt, undefined);
  assert.equal(home.birds[1].readyAt, now + 14400);
  assert.equal(birdTreeNeedsRefresh(home, now, defaults, 1), false);
  const { ctx, calls } = fixture();
  await runRanchBirdTree(ctx, home, defaults);
  assert.deepEqual(calls.map(([action]) => action), [key('HelpBirdHarvest')]);
});

test('大树代管按完整有符号标志与截止秒判断，到期等号恢复自家派遣', async () => {
  for (const [base, fraction, managed] of [[1800000000, 0.499, true], [1800000000, 0.5, false],
    [1800000001, 0.5, true], [1800000001, 0.501, false]]) {
    const reply = { ok: true, data: tree([], { sz_s: 1, sz_t: base + 1 }) };
    assert.equal(readRanchBirdTree(reply, base + fraction, species).managed, managed);
  }
  for (const [flag, until, managed] of [
    ['9223372036854775807', String(now + 1), true], ['9223372036854775808', String(now + 1), false],
    ['true', JSON.stringify('+$' + now.toString(16)), false], ['"0x1"', '9223372036854775807', true],
  ]) {
    const raw = JSON.stringify(tree([row(1, 1, now - 7200)])).slice(0, -1) + ',"sz_s":' + flag + ',"sz_t":' + until + '}';
    const { cgi, ctx, calls } = fixture({ index: new Response(raw), work: { ecode: -1 } });
    const home = parse((await cgi.getPastureBirds(uid)).data);
    assert.equal(home.managed, managed);
    await runRanchBirdTree(ctx, home, { ...defaults, birdDispatchRewards: ['金钻'] });
    assert.deepEqual(calls.map(([action]) => action), managed ? ['index'] : ['index', 'work']);
  }
});

test('代管自家飞鸟到点读首页，继续代管时跳过自家收取和派遣', async () => {
  let clock = now;
  let home = tree([row(1, 2, now - 14399), row(2, 1, now - 7200)], { sz_s: 1, sz_t: now + 2 });
  const { cgi, calls, session } = fixture({
    [key('GetTreeHome')]: () => home,
    [key('BirdHarvest')]: () => { home = { ...home, list: [] }; return { ecode: 0 }; },
  });
  session.ranchNow = () => clock * 1000;
  const options = { ...defaults, birdDispatchRewards: ['经验'] };
  assert.equal(birdTreeNeedsRefresh(parse(home), now, options, 1), false);
  const worker = new AccountWorker(1, session, cgi, { bird: species, birdTreeLevel: levels }, { push() {} }, FARM_DEFAULTS,
    options, { ...GLOBAL_DEFAULTS, enablePacing: false });
  await worker.refreshRanchBirdTree();
  worker.status.state = 'working';
  worker.manualWork.ranch = true;
  worker.workPhase.ranch = { state: 'working', revision: 1 };
  clock++;
  await worker.checkRanchBirdClock(5000);
  assert.deepEqual(calls.splice(0).map(([action]) => action), ['index', 'index']);

  clock++;
  await worker.checkRanchBirdClock(10000);
  assert.deepEqual(calls.map(([action]) => action), ['index', 'harvest', 'work', 'index']);
});

test('首次开通、手动升级报价、到期刷新与金钻快照通过账号工作器', async () => {
  let home = tree([row(2, 1, now - 10)], { reg: 0 });
  const { cgi, calls, session } = fixture({
    [key('GetMyPasture')]: { serverTime: { time: now }, task: { taskId: 10 }, user: {}, animal: [], goldDiamond: 74 },
    [key('GetTreeHome')]: () => home,
    [key('GetTreeGift')]: () => { home = { ...home, reg: 1 }; return { ecode: 0 }; },
    [key('BirdLevelUp')]: () => { home = { ...home, list: [row(2, 1, now - 10, 2)], piece: 0, feather: 3 }; return { ecode: 0 }; },
    [key('BirdHarvest')]: () => { home = { ...home, list: [row(2, 1, now, 2)] }; return { ecode: 0 }; },
    [key('MCGetSprite')]: { ecode: 0, regStamp: 1, spriteData: [] },
    [key('MCFreeSPHome')]: { ecode: 0, free: true },
  });
  const ranch = { ...defaults, autoBuyToyJb: false, autoBuyToyJz: false, noMcFullBag: true };
  const worker = new AccountWorker(1, session, cgi, { bird: species, birdTreeLevel: levels }, { push() {} }, FARM_DEFAULTS, ranch,
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  await worker.initializeRanchLogin();
  assert.deepEqual(calls.filter(([action]) => ['index', 'xs'].includes(action)), [
    ['index', form({ ownerId: uid })], ['xs', form()], ['index', form({ ownerId: uid })],
  ]);
  assert.equal(worker.snapshot().ranch.goldDiamond, 74);
  assert.deepEqual(worker.snapshot().ranch.birds[0].upgrade, { pieces: 6, feathers: 2, missing: 4, gold: 40, affordable: true });
  calls.length = 0;
  const upgraded = await worker.executePopupAction('升级飞鸟', 'ranch', { targetId: 2, birdSlot: 1, menu: 'BirdMenu' });
  assert.equal(upgraded.ok, true);
  assert.deepEqual(calls, [
    ['buypiece', form({ num: '4' })], ['lvup', form({ id: '2' })], ['index', form({ ownerId: uid })],
  ]);
  assert.equal(worker.snapshot().ranch.goldDiamond, 74);
  assert.equal(worker.snapshot().ranch.birds[0].lv, 2);
  home = { ...home, list: [row(2, 2, now - 14400, 2)] };
  await worker.refreshRanchBirdTree();
  calls.length = 0;
  worker.status.state = 'working';
  worker.manualWork.ranch = true;
  worker.workPhase.ranch = { state: 'working', revision: 1 };
  await Promise.all([worker.checkRanchBirdClock(5000), worker.checkRanchBirdClock(5001)]);
  assert.deepEqual(calls.map(([action]) => action), ['index', 'harvest', 'index']);
});

test('自家和协助鸟同号时升级菜单只接受选中的自家栏位', async () => {
  const home = tree([row(2, 1, now)], { piece: 6, feather: 2, fbird: { id: 2, rank: 1, lv: 1 }, ftime: now });
  const { cgi, calls, session } = fixture({ index: home });
  const worker = new AccountWorker(1, session, cgi, { bird: species, birdTreeLevel: levels }, { push() {} },
    FARM_DEFAULTS, defaults, { ...GLOBAL_DEFAULTS, enablePacing: false });
  await worker.refreshRanchBirdTree();
  calls.length = 0;
  const upgrade = birdSlot => worker.executePopupAction('升级飞鸟', 'ranch', { menu: 'BirdMenu', targetId: 2, birdSlot });
  for (const invalid of [undefined, null, '不是栏位', 0, 3]) assert.equal((await upgrade(invalid)).ok, false);
  assert.deepEqual(await upgrade(2), { ok: false, message: '无法升级好友协助的飞鸟' });
  assert.deepEqual(calls, []);
  assert.equal((await upgrade(1)).ok, true);
  assert.deepEqual(calls.map(([action]) => action), ['lvup', 'index']);
  home.fbird = { id: 0 };
  await worker.refreshRanchBirdTree();
  calls.length = 0;
  assert.equal((await upgrade(undefined)).ok, true);
  assert.deepEqual(calls.map(([action]) => action), ['lvup', 'index']);
});

test('买碎片成功但升级拒绝时保留原版库存，升级确认才扣材料并回读', async () => {
  let succeeded = false;
  let data = tree([row(2, 1, now - 10)]);
  const { cgi, calls, session } = fixture({
    [key('GetTreeHome')]: () => data,
    [key('BirdLevelUp')]: () => {
      if (!succeeded) return { ecode: -7 };
      data = { ecode: -7 };
      return { ecode: 0 };
    },
  });
  const worker = new AccountWorker(1, session, cgi, { bird: species, birdTreeLevel: levels }, { push() {} }, FARM_DEFAULTS,
    defaults, { ...GLOBAL_DEFAULTS, enablePacing: false });
  worker.status.ranch.goldDiamond = 74;
  const upgrade = (birdSlot = 1) => worker.executePopupAction('升级飞鸟', 'ranch', { targetId: 2, birdSlot, menu: 'BirdMenu' });
  assert.equal((await upgrade()).ok, false);
  assert.deepEqual(calls, []);
  await worker.refreshRanchBirdTree();
  assert.deepEqual(calls.splice(0), [['index', form({ ownerId: uid })]]);
  assert.equal((await upgrade(2)).ok, false);
  assert.deepEqual(calls, []);
  assert.equal((await upgrade()).ok, false);
  assert.deepEqual(calls.splice(0), [['buypiece', form({ num: '4' })], ['lvup', form({ id: '2' })]]);
  assert.equal(worker.snapshot().ranch.birdTree.pieces, 2);
  assert.equal(worker.snapshot().ranch.birdTree.feathers, 5);
  succeeded = true;
  assert.equal((await upgrade()).ok, true);
  assert.deepEqual(calls.map(([action]) => action), ['buypiece', 'lvup', 'index']);
  assert.equal(worker.snapshot().ranch.birdTree.pieces, 0);
  assert.equal(worker.snapshot().ranch.birdTree.feathers, 3);
  assert.equal(worker.snapshot().ranch.birds[0].lv, 1);
  assert.equal(worker.snapshot().ranch.goldDiamond, 74);
});

test('手动升级后同轮处理到期飞鸟，停工或授权变化时结束回读', async () => {
  for (const scenario of ['idle', 'working', 'stopped', 'expired']) {
    let reads = 0;
    let level = 1;
    let harvested = false;
    const { cgi, calls, session } = fixture({
      [key('GetTreeHome')]: () => {
        if (++reads === 2 && scenario === 'stopped') worker.manualWork.ranch = false;
        if (reads === 2 && scenario === 'expired') worker.ranchAuthRevision++;
        return tree([row(2, 1, now, level), ...(harvested ? [] : [row(1, 2, now - 14400)])]);
      },
      [key('BirdLevelUp')]: () => { level++; return { ecode: 0 }; },
      [key('BirdHarvest')]: () => { harvested = true; return { ecode: 0 }; },
    });
    const worker = new AccountWorker(1, session, cgi, { bird: species, birdTreeLevel: levels }, { push() {} }, FARM_DEFAULTS,
      defaults, { ...GLOBAL_DEFAULTS, enablePacing: false });
    worker.status.ranch.goldDiamond = 74;
    await worker.refreshRanchBirdTree();
    calls.length = 0;
    if (scenario === 'working' || scenario === 'stopped') {
      worker.status.state = 'working';
      worker.manualWork.ranch = true;
      worker.workPhase.ranch = { state: 'working', revision: 1 };
    }
    const result = await worker.executePopupAction('升级飞鸟', 'ranch', { targetId: 2, birdSlot: 1, menu: 'BirdMenu' });
    assert.equal(result.ok, true, scenario);
    assert.deepEqual(calls.slice(0, 3).map(([action]) => action), ['buypiece', 'lvup', 'index'], scenario);
    if (scenario === 'idle' || scenario === 'working') {
      assert.deepEqual(calls.slice(3), [['harvest', form({ id: '1' })], ['index', form({ ownerId: uid })]], scenario);
      assert.deepEqual(worker.snapshot().ranch.birds.map(({ id, lv }) => [id, lv]), [[2, 2]], scenario);
    } else assert.equal(calls.length, 3, scenario);
  }
});

test('四个飞鸟动作的不足原文会暂停到期检查，当前批次仍处理下一只飞鸟', async () => {
  const friend = { uid: '80000000000000002', qq: 910001 };
  const actions = [
    ['BirdHarvest', tree([row(1, 2, now - 14400)]), defaults],
    ['BirdWork', tree([row(2, 1, now - 7200), row(3, 1, now - 7200)]), { ...defaults, birdDispatchRewards: ['经验', '金币'] }],
    ['HelpBirdHarvest', tree([], { fbird: { id: 3, lv: 1, rank: 1 }, ftime: now - 14400 }), defaults],
    ['HelpBirdWork', tree(), { ...defaults, autoCallFlyHelp: true }],
  ];
  for (const [action, home, options] of actions) {
    const { ctx, calls } = fixture({
      [key(action)]: { ecode: -7, tip: '飞鸟资源不足' },
      [key('BirdHelpList')]: { BirdList: { [friend.qq]: { rank: 1, lv: 1 } } },
    });
    let blocks = 0;
    let rereads = 0;
    await runRanchBirdTree({ ...ctx, friends: [friend], blockClock: () => { blocks++; }, refresh: async () => { rereads++; } }, parse(home), options);
    assert.equal(blocks, action === 'BirdWork' ? 2 : 1, action);
    assert.equal(rereads, 0, action);
    if (action === 'BirdWork') assert.deepEqual(calls.map(([, fields]) => fields.id), ['3', '2']);
  }
  const { ctx } = fixture({ [key('BirdHarvest')]: { ecode: 0, tip: '上一轮库存不足' } });
  await runRanchBirdTree({ ...ctx, blockClock: () => assert.fail('成功回包不得暂停计时') }, parse(actions[0][1]), defaults);
});

test('成功大树首页恢复被阻塞的飞鸟到期检查，失败首页和排队定时请求无法恢复', async () => {
  let clock = now;
  let home = tree([row(1, 2, now - 14399)]);
  const friend = { uid: '80000000000000002', qq: 910001 };
  const { calls, cgi, session } = fixture({
    [key('GetTreeHome')]: () => home,
    [key('BirdHelpList')]: { BirdList: { [friend.qq]: { rank: 1, lv: 1 } } },
    [key('HelpBirdWork')]: { ecode: -7, direction: '精力不足' },
    [key('BirdHarvest')]: () => { home = tree([], { flimit: 1 }); return { ecode: 0 }; },
  });
  session.ranchNow = () => clock * 1000;
  const worker = new AccountWorker(1, session, cgi, { bird: species, birdTreeLevel: levels }, { push() {} }, FARM_DEFAULTS,
    { ...defaults, autoCallFlyHelp: true }, { ...GLOBAL_DEFAULTS, enablePacing: false });
  worker.cachedFriends = [friend];
  await worker.refreshRanchBirdTree();
  worker.status.state = 'working';
  worker.manualWork.ranch = true;
  worker.workPhase.ranch = { state: 'working', revision: 1 };

  const automatic = worker.runCurrentRanchBirdTree();
  clock++;
  const queued = worker.checkRanchBirdClock(5000);
  // Keep the original work round's bird below its deadline while the queued clock is waiting.
  clock--;
  await Promise.all([automatic, queued]);
  assert.deepEqual(calls.splice(0).map(([action]) => action), ['index', key('BirdHelpList'), 'fput']);
  clock++;
  await worker.checkRanchBirdClock(10000);
  assert.deepEqual(calls, []);

  const due = home;
  home = { ecode: -7 };
  await worker.refreshRanchBirdTree();
  assert.equal(worker.ranchBirdClockBlocked, true);
  home = { ...due, flimit: 1 };
  await worker.refreshRanchBirdTree();
  assert.equal(worker.ranchBirdClockBlocked, false);
  await worker.checkRanchBirdClock(15000);
  assert.deepEqual(calls.map(([action]) => action), ['index', 'index', 'index', 'harvest', 'index']);
});

test('同一大树快照保留占槽数，后续候选由服务器判定是否有空位', async () => {
  const awaiting = [row(1, 1, now - 7200), row(2, 1, now - 7200), row(3, 2, now - 14399)];
  const { ctx, calls, notes, session } = fixture({
    [key('BirdWork')]: ({ id }) => id === '1' ? { ecode: 0 } : { ecode: -7, direction: '觅食槽位已满' },
  });
  const options = { ...defaults, birdDispatchRewards: ['金钻', '经验'] };
  const later = { ...ctx, now: () => now + 1 };
  const full = parse(tree(awaiting));
  assert.equal(full.occupiedForagingSlots, 1);
  await runRanchBirdTree(later, full, options);
  assert.deepEqual(calls.splice(0).map(([action]) => action), ['harvest']);

  const cleared = readRanchBirdTree({ ok: true, data: tree(awaiting.slice(0, 2)) }, session.ranchNow() / 1000, species);
  await runRanchBirdTree(later, cleared, options);
  assert.deepEqual(calls.map(([action, fields]) => [action, fields.id]), [['work', '1'], ['work', '2']]);
  assert.deepEqual(notes, ['收取飞鸟', '派遣飞鸟']);
});

test('第一次牧场资金恢复串行派发牧场和农场出售，第二次才暂停牧场', async () => {
  const farmRoute = (action) => {
    const url = new URL(NC_ACTIONS[action].url);
    return url.pathname + url.search;
  };
  let storedProducts = 8;
  const { cgi, calls, session } = fixture({
    [key('GetTreeHome')]: tree([row(1, 1, now - 7200)]),
    [key('BirdWork')]: { ecode: -7, direction: '金币不足' },
    [key('MCGetStorage')]: () => [{ type: 2, cId: 15, amount: storedProducts, lv: 3 }],
    [key('SaleAnimal')]: ({ num }) => { storedProducts -= Number(num); return { money: 30 }; },
    [farmRoute('GetStorage')]: ({ buyway }) => ({ crop: buyway ? [] : [{ cId: 6, amount: 12 }] }),
    [farmRoute('NCHBHome')]: { ecode: 0, seedList: [] },
    [farmRoute('SaleAll')]: { code: 1 },
  }, 100, { onRanchNativeReply: (action, reply) => worker.observeRanchNativeReply(action, reply) });
  const data = { bird: species, birdTreeLevel: levels,
    animal: id => id === 15 ? { name: '测试动物', productName: '测试副产品' } : undefined,
    crop: () => ({ name: '茄子', level: 5, seedCouponPrice: 0 }), cropShopTags: () => ({}) };
  const worker = new AccountWorker(1, session, cgi, data, { push() {} },
    { ...FARM_DEFAULTS, autoSaleCrops: true, autoSaleFruitIds: '6', autoSaleCropsKeep: 0 },
    { ...defaults, birdDispatchRewards: ['金钻'], mcAutoSale: true, mcSaleProductIds: '15', mcAutoSaleKeep: 5 },
    { ...GLOBAL_DEFAULTS, enablePacing: false });
  worker.status.state = 'working';
  worker.status.onlineSince = Date.now();
  worker.manualWork = { farm: true, ranch: true };
  worker.advanceWorkSchedule();
  await worker.storageData('product');
  calls.length = 0;
  await worker.refreshRanchBirdTree();
  await withAutomaticWork((domain) => domain === 'ranch', () => worker.runCurrentRanchBirdTree());
  await worker.ranchRecoverySaleRequest;
  await worker.farmRecoverySaleRequest;
  assert.equal(worker.snapshot().workDomains.ranch.state, 'working');
  assert.deepEqual(calls.map(([action]) => action), [
    'index', 'work', key('SaleAnimal'), key('MCGetStorage'),
    farmRoute('GetStorage'), farmRoute('GetStorage'), farmRoute('NCHBHome'), farmRoute('SaleAll'),
    farmRoute('GetStorage'), farmRoute('GetStorage'),
  ]);
  calls.length = 0;
  await worker.runCurrentRanchBirdTree();
  assert.equal(worker.snapshot().workDomains.ranch.state, 'striking');
  assert.equal(worker.snapshot().workDomains.farm.state, 'working');
  assert.deepEqual(calls.map(([action]) => action), ['work']);
  worker.stop();
});

test('派遣先识别金币原文并只暂停牧场，手动刷新、定时刷新和仓库出售可以恢复', async () => {
  const { cgi, calls, session } = fixture({
    [key('GetTreeHome')]: tree([row(1, 1, now - 7200), row(2, 1, now - 7200)]),
    [key('BirdWork')]: { ecode: 0, direction: '金币' },
    [key('SaleAllCub')]: { ecode: -7 },
    [key('SaleAllAnimal')]: { ecode: 0, money: 15 },
    [key('MCGetStorage')]: [],
  });
  const worker = new AccountWorker(1, session, cgi, { bird: species, birdTreeLevel: levels }, { push() {} }, FARM_DEFAULTS,
    { ...defaults, birdDispatchRewards: ['金钻', '经验'] }, { ...GLOBAL_DEFAULTS, enablePacing: false });
  await worker.queueRanchRecoverySales();
  await worker.refreshRanchBirdTree();
  worker.status.state = 'working';
  worker.status.onlineSince = Date.now();
  worker.manualWork = { farm: true, ranch: true };
  worker.advanceWorkSchedule();
  const restarted = [];
  worker.smallLoop = async (domains) => { restarted.push(domains); };
  const assertPaused = async () => {
    const previousWork = worker.workGate();
    assert.equal(await worker.runCurrentRanchBirdTree(), false);
    assert.equal(worker.snapshot().workDomains.farm.state, 'working');
    assert.equal(worker.snapshot().workDomains.ranch.state, 'striking');
    assert.match(worker.snapshot().workDomains.ranch.reason, /派遣飞鸟失败/);
    assert.equal(worker.ranchBirdClockBlocked, false);
    await worker.checkRanchBirdClock(5000);
    return previousWork;
  };
  const oldWork = await assertPaused();
  assert.deepEqual(calls.splice(0).map(([action]) => action), ['index', 'work', 'work']);
  await worker.executePopupAction('刷新数据', 'ranch', {});
  assert.equal(worker.canWork('ranch'), true);
  assert.equal(oldWork('ranch'), false);
  assert.equal(oldWork('farm'), true);

  await assertPaused();
  await worker.refreshRanch();
  assert.equal(worker.canWork('ranch'), true);

  await assertPaused();
  assert.equal(await worker.sellMcCubs([], true), '牧场发包错误');
  assert.equal(worker.canWork('ranch'), true);
  assert.deepEqual(calls.slice(-2).map(([action]) => action), [key('SaleAllCub'), key('MCGetBag')]);

  await assertPaused();
  assert.match(await worker.sellStorageCategory('product'), /已确认全部卖出/);
  assert.equal(worker.canWork('ranch'), true);
  assert.deepEqual(calls.slice(-2).map(([action]) => action), [key('SaleAllAnimal'), key('MCGetStorage')]);
  assert.deepEqual(restarted, [['ranch'], ['ranch'], ['ranch'], ['ranch']]);
});

test('金币停工后本轮按顺序继续派遣，并按后续确认回读大树', async () => {
  let home = tree([row(1, 1, now - 7200), row(2, 1, now - 7200)]);
  const { cgi, calls, session } = fixture({
    [key('GetTreeHome')]: () => home,
    [key('BirdWork')]: ({ id }) => {
      if (id === '1') return { ecode: 0, direction: '金币' };
      home = tree([row(2, 2, now)]);
      return { ecode: 0 };
    },
  });
  const worker = new AccountWorker(1, session, cgi, { bird: species, birdTreeLevel: levels }, { push() {} }, FARM_DEFAULTS,
    { ...defaults, birdDispatchRewards: ['金钻', '经验'] }, { ...GLOBAL_DEFAULTS, enablePacing: false });
  await worker.queueRanchRecoverySales();
  worker.status.state = 'working';
  worker.status.onlineSince = Date.now();
  worker.manualWork = { farm: true, ranch: true };
  worker.advanceWorkSchedule();
  await worker.refreshRanchBirdTree();
  const allowed = worker.workGate();
  assert.equal(await withAutomaticWork(allowed, () => worker.runCurrentRanchBirdTree()), false);
  assert.deepEqual(calls.map(([action, { id }]) => [action, id]), [
    ['index', undefined], ['work', '1'], ['work', '2'], ['index', undefined],
  ]);
  assert.equal(worker.snapshot().workDomains.ranch.state, 'striking');
  assert.equal(worker.snapshot().workDomains.farm.state, 'working');
  assert.deepEqual(worker.snapshot().ranch.birds.map(({ id, status }) => [id, status]), [[2, '觅食中']]);
  await worker.checkRanchBirdClock(5000);
  assert.equal(calls.length, 4);
});

test('手动停工会取消等待中的同批派遣，其他任务不能使用该批的许可', async t => {
  const { cgi, calls, session } = fixture({
    [key('GetTreeHome')]: tree([row(1, 1, now - 7200), row(2, 1, now - 7200)]),
    [key('BirdWork')]: { ecode: -7, direction: '金币不足' },
  });
  const worker = new AccountWorker(1, session, cgi, { bird: species, birdTreeLevel: levels }, { push() {} }, FARM_DEFAULTS,
    { ...defaults, birdDispatchRewards: ['金钻', '经验'] }, { ...GLOBAL_DEFAULTS, enablePacing: false });
  await worker.queueRanchRecoverySales();
  worker.status.state = 'working';
  worker.status.onlineSince = Date.now();
  worker.manualWork = { farm: true, ranch: true };
  worker.advanceWorkSchedule();
  await worker.refreshRanchBirdTree();
  t.mock.timers.enable({ apis: ['Date', 'setTimeout'], now: Date.now() });
  cgi.setPacing(true);
  const beforePause = worker.workGate();
  let attempts = 0;
  const { promise: queued, resolve: notifyQueued } = Promise.withResolvers();
  const { promise: waitForStop, resolve: resumePace } = Promise.withResolvers();
  cgi.takeDesktopWire = async () => {
    if (++attempts === 2) {
      notifyQueued();
      await waitForStop;
    }
    return () => {};
  };
  const pending = worker.runCurrentRanchBirdTree();
  const stopped = assert.rejects(pending, AutomaticWorkSuspended);
  await setImmediate();
  t.mock.timers.tick(5000);
  await queued;
  try {
    assert.equal(worker.snapshot().workDomains.ranch.state, 'striking');
    await assert.rejects(withAutomaticWork(beforePause, () => cgi.getPastureEnter()), AutomaticWorkSuspended);
    worker.stop('ranch');
  } finally {
    resumePace();
  }
  await stopped;
  assert.deepEqual(calls.map(([action]) => action), ['index', 'work']);
  assert.equal(worker.snapshot().workDomains.ranch.state, 'idle');
  assert.equal(worker.snapshot().workDomains.farm.state, 'working');
});

test('飞鸟产物、品阶、大树容量和冷却缩短读取本地原版 XML', async () => {
  const data = new GameData();
  await data.refresh();
  assert.equal(data.bird(1).name, '金丝雀');
  assert.equal(data.bird(1).reward, 1);
  assert.equal(data.bird(1).salePrice, 4);
  assert.deepEqual(data.bird(1).ranks.get(3).get(1), { pieces: 110, feathers: 0, dispatchCost: 24000 });
  assert.deepEqual(data.birdTreeLevel(2), { slots: 2, upgradePower: 4500 });
  assert.deepEqual(data.birdTreeVip(4), { level: 4, helpers: 3, idleReduction: 1800 });
});
