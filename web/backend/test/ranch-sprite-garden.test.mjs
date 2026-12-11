import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { MC_ACTIONS } from '../src/qq/actionRegistry.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { GameData } from '../src/qq/gamedata.ts';
import { RanchEngine } from '../src/workers/ranchEngine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const uid = '80000000000000001';
const midday = Date.UTC(2031, 4, 5, 4, 0, 0) / 1000;
const actions = ['GetMyPasture', 'MCGetSprite', 'MCSpriteBag', 'MCSpritePlay', 'MCSpritePK', 'MCSpriteRank', 'MCGetPKGift', 'MCFreeSPHome', 'MCSpriteUseTool',
  'MCHitCanHome', 'MCHitCan', 'GetMCXunBaoHome', 'GetMCFriend', 'GetMCHelp', 'MCTool'];
const byUrl = new Map(actions.map((action) => [MC_ACTIONS[action].url, action]));
const sprite = (id, mood, fields = {}) => ({ opt_id: id, spriteId: id % 100, mood, playTime: 0, ...fields });
const toy = (id, num, type = 37) => ({ type, id, num });
const stage = (...rules) => ({ rule: rules.map(([ruleId, ruleRate]) => ({ ruleId, ruleRate })) });
const common = (now = midday) => ({ farmTime: String(now), appid: '358', uIdx: uid });
const nextReply = (value) => Array.isArray(value) ? value.shift() : value;

function fixture(qq = '910003') {
  const calls = [];
  const logs = [];
  const state = { now: midday, bag: [], play: [], pk: [], rules: [], home: {}, gift: { ecode: 0, s: '星级礼物' },
    potion: { ecode: 0, addExp: 320 }, start: { ecode: 0 }, finish: { ecode: 0 }, registeredHome: undefined };
  const session = {
    uId: uid, qq, loggedIn: true, now: () => state.now * 1000, ranchNow: () => state.now * 1000,
    authMode: () => 'oauth', gtk: () => '', syncServerUnixSec() {},
    markExpired() { this.loggedIn = false; this.authExpired = true; },
    async fetch(url, init) {
      const action = url === MC_ACTIONS.GetMyHigh.url ? 'GetMyHigh'
        : url === MC_ACTIONS.GetTreeHome.url ? 'GetTreeHome' : byUrl.get(url);
      const form = Object.fromEntries(new URLSearchParams(init.body));
      calls.push([action ?? url, form]);
      let data = { ecode: 0 };
      if (action === 'GetMyPasture') data = { serverTime: { time: state.now }, task: { taskId: 10 }, animal: [] };
      if (action === 'GetMCFriend') data = [];
      if (action === 'GetMCHelp') data = { userFlag: {} };
      if (action === 'MCSpriteRank') data = nextReply(state.rank) ?? { ecode: 0, rankList: [] };
      if (action === 'MCGetSprite') {
        data = nextReply(form.step === '1' ? state.start : form.step === '2' ? state.finish : state.home);
        if (form.step === '2' && state.registeredHome) state.home = state.registeredHome;
        if (!form.step) await state.beforeHomeReply?.();
      }
      if (action === 'MCSpriteBag') data = nextReply(state.bagReply) ?? { ecode: 0, virtualtool: state.bag };
      if (action === 'MCSpritePlay') data = state.play.shift() ?? { ecode: 0, add_exp: 10 };
      if (action === 'MCSpritePK') data = form.team ? state.pk.shift() ?? { ecode: 0 }
        : nextReply(state.rulesReply) ?? { ecode: 0, dailyRule: state.rules };
      if (action === 'MCGetPKGift') data = nextReply(state.gift);
      if (action === 'MCFreeSPHome') data = { ecode: 0, free: true };
      if (action === 'MCSpriteUseTool') {
        const stock = state.bag.find(({ id, type }) => id === 394 + Number(form.tid) && type === 37);
        data = typeof state.potion === 'function' ? await state.potion() : state.potion;
        if (data?.ecode === 0 && stock) stock.num -= Number(form.num);
      }
      return data instanceof Response ? data : new Response(typeof data === 'string' ? data : JSON.stringify(data));
    },
  };
  const cgi = new CgiClient(session, '');
  cgi.setPacing(false);
  const ranch = { ...RANCH_DEFAULTS, closeLoginSign: true, noMcFullBag: true, autoXunBao: false, helpScan: false, spritePlayGame: true,
    autoBuyToyJb: false, autoBuyToyJz: false };
  const global = { ...GLOBAL_DEFAULTS, safeMode: true, enablePacing: false, loginRanch: true };
  const gamedata = { spriteRuleDiscipline: (id) => id >= 1001 && id <= 1012 ? 1 + Math.floor((id - 1001) / 4) : undefined };
  const engine = new RanchEngine();
  const worker = new AccountWorker(1, session, cgi, gamedata, { push: (_, __, message) => logs.push(message) }, FARM_DEFAULTS, ranch, global);
  const run = (home, useCachedStock = false) => {
    const revision = worker.ranchAuthRevision;
    return engine.runCycle({
      uId: uid, qq: session.qq, cgi, ranch, global, gamedata, whiteList: new Set(), nowSec: () => state.now,
      rawEnter: null, rawHighAnimals: null, rawBirds: [], rawSpriteGarden: home, friends: [],
      rawSpriteStock: useCachedStock ? worker.lastRawSpriteStock : undefined,
      rememberSpritePlayStock: useCachedStock
        ? (previous, updated) => worker.rememberRanchSpritePlayStock(revision, previous, updated)
        : undefined,
      refreshSpriteGarden: () => worker.refreshRanchSpriteGardenForWork(),
      log: (_, message) => logs.push(message), noteAction() {}, onAuthExpired() {}, onStrike() {},
    });
  };
  return { calls, logs, state, run, worker };
}

test('北京时间中午后按心情和库存选择玩具，使用 opt_id 且剩余低心情精灵时暂缓比赛', async () => {
  const { calls, logs, state, run, worker } = fixture();
  const rows = [sprite(2001, 350), sprite(2002, 400), sprite(2003, 450), sprite(2004, 490), sprite(2005, 491)];
  state.bag = [toy(400, 2), toy(401, 2), toy(402, 2), toy(401, 77, 3)];
  state.home = { ecode: 0, spriteData: [sprite(2001, 480)] };
  state.now--;
  await run({ spriteData: rows });
  assert.deepEqual(calls, []);
  state.now++;
  await run({ spriteData: rows });
  assert.deepEqual(calls, [
    ['MCSpriteBag', common()],
    ...[3, 2, 1, 1].map((toolid, i) => ['MCSpritePlay', { ...common(), id: '1', spId: String(2001 + i), toolid: String(toolid) }]),
    ['MCSpriteRank', common()], ['MCGetSprite', common()], ['MCSpriteBag', common()],
  ]);
  assert.equal(logs.filter((message) => message.includes('玩耍')).length, 4);
  assert.equal(worker.snapshot().ranch.sprites[0].mood, 480);
});

test('比赛按当天规则和天赋技能组队，按剩余场次数提交原版队伍及赛场', async () => {
  const { calls, logs, state, run } = fixture();
  const rows = [
    sprite(2101, 500, { performace: 100, sport: 55, outlook: 170, tcList: [{ tcId: 1001, tcValue: 80 }, { tcId: 1005, tcValue: 20 }], skillList: [{ skId: 1101, skValue: 20 }] }),
    sprite(2102, 500, { performace: 180, sport: 170, outlook: 110, tcList: [{ tcId: 1002, tcValue: 70 }] }),
    sprite(2103, 500, { performace: 150, sport: 120, outlook: 210 }),
  ];
  state.rules = [stage([1002, 70], [1001, 90], [1004, 90]), stage([1005, 100]), stage([1009, 100]), stage([1002, 100])];
  state.pk = [{ ecode: 19 }, { ecode: '0', score: 311 }, { ecode: 0, score: 215 }];
  state.home = { ecode: 0, spriteData: rows, pkTime: 5, pkTime2: 5, pkTime3: 5 };
  await run({ spriteData: rows, pkTime: 3, pkTime2: 4, pkTime3: 5 });
  const dancing = { ...common(), type: '1', team: '2102|2101|2102|2103|2103|2101', stage: '4' };
  assert.deepEqual(calls, [
    ['MCSpriteBag', common()], ['MCSpritePK', common()], ['MCSpritePK', dancing], ['MCSpritePK', dancing],
    ['MCSpritePK', { ...common(), type: '1', team: '2102|2103|2101|0|0|0', stage: '2' }],
    ['MCSpriteRank', common()], ['MCGetSprite', common()], ['MCSpriteBag', common()],
  ]);
  assert.deepEqual(logs.map((message) => message.match(/分数:(\d+)/)?.[1]), ['311', '215']);
});

test('玩耍和比赛按原版重试与文本确认，日志保留完整正收益和比赛计数', async () => {
  const { calls, logs, state, run } = fixture();
  const home = { spriteData: [sprite(2301, 350, { name: '玉灵', performace: 110 })], pkTime: 4, pkTime2: 5, pkTime3: 5 };
  state.home = { ecode: 0, ...home };
  state.bag = [toy(400, 1)];
  const uncertain = () => [new Response('{"ecode":0}', { status: 206 }), '{', { ecode: '-0x2710' }];
  state.play = [...uncertain(), '{"ecode":0.5,"errorType":"timeOut",' +
    '"add_exp":9007199254740993,"add_coin":-1,"add_mcExp":4294967296}'];
  state.rulesReply = [...uncertain(), { ecode: 0.5, errorType: 'timeOut', dailyRule: [stage([1002, 100])] }];
  state.pk = [...uncertain(), '{"ecode":0.5,"errorType":"timeOut","score":9007199254740995,' +
    '"pk_addCoin":4294967297,"pk_addGold":8,"pk_addHouseExp":7,"pk_addToy":3}'];
  await run(home);
  assert.deepEqual(calls.map(([action, fields]) => action === 'MCSpritePK' && fields.team ? '比赛提交' : action), [
    'MCSpriteBag', ...Array(4).fill('MCSpritePlay'), ...Array(4).fill('MCSpritePK'), ...Array(4).fill('比赛提交'),
    'MCSpriteRank', 'MCGetSprite', 'MCSpriteBag',
  ]);
  assert.deepEqual(logs, [
    '与[玉灵]玩耍 经验+9007199254740993  牧场经验+4294967296 (小:0 中:0 大:0)',
    '比赛成功 分数:9007199254740995 金币+4294967297 金钻+8 花园经验+7 玩具+3',
  ]);
});

test('三类比赛均满场时照常查询规则和回读花园，跳过比赛提交', async () => {
  const { calls, state, run } = fixture();
  const home = { spriteData: [sprite(2301, 500, { performace: 110 })], pkTime: 4294967301, pkTime2: 5, pkTime3: 5 };
  state.home = { ecode: 0, ...home };
  state.rules = [stage([1002, 100])];
  await run(home);
  assert.deepEqual(calls, [['MCSpriteBag', common()], ['MCSpritePK', common()],
    ['MCSpriteRank', common()], ['MCGetSprite', common()], ['MCSpriteBag', common()]]);
});

test('玩耍回包 -103 后用新背包从下一栏继续，保留本轮原栏数', async () => {
  const { calls, state, logs, run } = fixture();
  const home = { spriteData: [sprite(2301, 350), sprite(2302, 400)] };
  state.home = { ecode: 0, spriteData: [sprite(3301, 500), sprite(3302, 350, { name: '青羽' }), sprite(3303, 340)] };
  state.bagReply = [{ ecode: 0, virtualtool: [toy(400, 1)] }, { ecode: 0, virtualtool: [toy(402, 2)] }];
  state.play = [{ ecode: '-0x67' }, { ecode: 0, add_exp: 6 }];
  await run(home);
  assert.deepEqual(calls.map(([action]) => action), ['MCSpriteBag', 'MCSpritePlay', 'MCSpriteRank', 'MCGetSprite', 'MCSpriteBag',
    'MCSpritePlay', 'MCSpriteRank', 'MCGetSprite', 'MCSpriteBag']);
  assert.deepEqual(calls.filter(([action]) => action === 'MCSpritePlay').map(([, form]) => [form.spId, form.toolid]),
    [['2301', '1'], ['3302', '3']]);
  assert.deepEqual(logs, ['与[青羽]玩耍 经验+6 (小:0 中:0 大:1)']);
});

test('玩耍回读期间切换授权会结束旧轮次', async () => {
  const { calls, state, run, worker } = fixture();
  const home = { spriteData: [sprite(2301, 350), sprite(2302, 400)] };
  state.bag = [toy(400, 2)];
  state.play = [{ ecode: -103 }];
  state.home = { ecode: 0, spriteData: [sprite(3301, 350), sprite(3302, 400)] };
  state.beforeHomeReply = () => worker.clearRanchSession();
  assert.equal(await run(home), false);
  assert.deepEqual(calls.map(([action]) => action), ['MCSpriteBag', 'MCSpritePlay', 'MCSpriteRank', 'MCGetSprite']);
  assert.deepEqual(worker.snapshot().ranch.sprites, []);
});

test('玩耍成功后轮末首页被拒，下一轮仍使用扣除玩具后的缓存', async () => {
  const { calls, state, run, worker } = fixture();
  const home = { spriteData: [sprite(2301, 350)] };
  state.home = { ecode: 0, ...home };
  state.bag = [toy(400, 1)];
  await worker.refreshRanchSpriteGarden();

  calls.length = 0;
  state.home = { ecode: 16 };
  await run(home, true);
  assert.equal(worker.lastRawSpriteStock.get(400), 0);
  await run(home, true);
  assert.deepEqual(calls.map(([action]) => action), ['MCSpritePlay', 'MCSpritePK', 'MCSpriteRank', 'MCGetSprite',
    'MCSpritePK', 'MCSpriteRank', 'MCGetSprite']);
});

test('比赛回包 -102 后采用最新计数，当前队伍保持原表单，后续队伍取新栏位', async () => {
  const { calls, state, run } = fixture();
  const home = { spriteData: [sprite(2301, 500, { performace: 110, sport: 30 }), sprite(2302, 500, { performace: 60, sport: 100 })],
    pkTime: 4, pkTime2: 5, pkTime3: 5 };
  state.home = { ecode: 0, spriteData: [sprite(3301, 500, { sport: 200 }), sprite(3302, 500, { sport: 10 })],
    pkTime: 3, pkTime2: 4, pkTime3: 5 };
  state.rules = [stage([1002, 100]), stage([1005, 100])];
  state.pk = [{ ecode: '-0x66' }, { ecode: 0 }, { ecode: 0 }, { ecode: 0 }];
  await run(home);
  const read = ['MCSpriteRank', 'MCGetSprite', 'MCSpriteBag'];
  assert.deepEqual(calls.map(([action]) => action), ['MCSpriteBag', 'MCSpritePK', 'MCSpritePK', ...read,
    'MCSpritePK', 'MCSpritePK', 'MCSpritePK', ...read]);
  assert.deepEqual(calls.filter(([action, form]) => action === 'MCSpritePK' && form.team).map(([, form]) => [form.team, form.stage]),
    [['2301|2302|0|0|0|0', '1'], ['2301|2302|0|0|0|0', '1'], ['2301|2302|0|0|0|0', '1'], ['3302|3301|0|0|0|0', '2']]);
});

test('重复读回同一个落后计数时结束该组比赛', async () => {
  const { calls, state, run } = fixture();
  const home = { spriteData: [sprite(2301, 500, { performace: 110 })], pkTime: 4, pkTime2: 5, pkTime3: 5 };
  state.home = { ecode: 0, ...home };
  state.rules = [stage([1002, 100])];
  state.pk = [{ ecode: -102 }, { ecode: -102 }, { ecode: 0 }];
  await run(home);
  assert.equal(calls.filter(([action, form]) => action === 'MCSpritePK' && form.team).length, 2);
  assert.equal(calls.filter(([action]) => action === 'MCGetSprite').length, 3);
  assert.equal(state.pk.length, 1);
});

test('比赛限额只挡下一轮，当前轮继续剩余场次并保持五分钟', async () => {
  const { calls, state, run } = fixture();
  const home = { spriteData: [sprite(2301, 500, { performace: 110, sport: 70 })], pkTime: 3, pkTime2: 4, pkTime3: 5 };
  state.home = { ecode: 0, ...home };
  state.rules = [stage([1002, 100]), stage([1005, 100])];
  state.pk = [...Array.from({ length: 4 }, () => ({ ecode: -10000 })), { ecode: 0 }, { ecode: 0 }];
  await run(home);
  assert.deepEqual(calls.filter(([action]) => action === 'MCSpritePK').map(([, form]) => form.stage),
    [undefined, '1', '1', '1', '1', '1', '2']);
  assert.deepEqual(calls.slice(-3).map(([action]) => action), ['MCSpriteRank', 'MCGetSprite', 'MCSpriteBag']);
  state.now += 299;
  calls.length = 0;
  await run(home);
  assert.deepEqual(calls.map(([action]) => action), ['MCSpriteBag']);
  state.now++;
  calls.length = 0;
  await run(home);
  assert.deepEqual(calls.filter(([action]) => action === 'MCSpritePK').map(([, form]) => form.stage), [undefined, '1', '1', '2']);
});

test('普通花园刷新按已领位数和累计星数选择比赛里程碑奖励', async () => {
  const { calls, logs, state, worker } = fixture();
  state.home = { ecode: '0', spriteData: [], l_star: 35, l_draw: 5 };
  await Promise.all([worker.refreshRanchSpriteGarden(), worker.refreshRanchSpriteGarden()]);
  assert.deepEqual(calls, [['MCSpriteRank', common()], ['MCGetSprite', common()], ['MCSpriteBag', common()], ['MCGetPKGift', { ...common(), id: '3' }]]);
  assert.ok(logs.includes('精灵每日比赛领取奖励：星级礼物'));
});

test('花园先查询排行，按 QQ 原文取首个名次并按授权隔离', async () => {
  const { calls, state, worker } = fixture('9007199254740993');
  state.home = { ecode: 17 };
  state.rank = ['{', { ecode: '-0x2710' }, { errorType: 'timeOut' },
    '{"ecode":0.5,"errorType":"timeOut","rankList":[' +
    '{"QQ":"09007199254740993","rank":10},{"QQ":9007199254740993,"rank":80},' +
    '{"QQ":"9007199254740993","rank":90}]}'];
  await worker.refreshRanchSpriteGarden();
  assert.deepEqual(calls.map(([action]) => action), [...Array(4).fill('MCSpriteRank'), 'MCGetSprite']);
  assert.equal(worker.snapshot().ranch.spriteRank, 2);

  state.rank = { ecode: '00', rankList: [{ QQ: '9007199254740993' }] };
  await worker.refreshRanchSpriteGarden();
  assert.equal(worker.snapshot().ranch.spriteRank, 2);
  state.rank = { ecode: 0, rankList: [] };
  await worker.refreshRanchSpriteGarden();
  assert.equal(worker.snapshot().ranch.spriteRank, 0);
  worker.clearRanchSession();
  assert.equal(worker.snapshot().ranch.spriteRank, undefined);
});

test('花园首页记昨日排名奖励，按完整星数和已领标记低位分别领取剩余星奖', async () => {
  const { calls, logs, state, worker } = fixture();
  state.home = '{"ecode":0.5,"regStamp":"00","spriteData":[],' +
    '"rankNo":"0x4","GiftMcexp":9007199254740993,"GiftGold":4294967296,"GiftRenqi":"0x3",' +
    '"l_star":9007199254740993,"l_draw":9007199254740995}';
  const rejected = { ecode: '00', s: '不应记录成功' };
  state.gift = ['{', { ecode: '-0x2710' }, { errorType: 'timeOut' },
    '{"ecode":0.5,"errorType":"timeOut","s":9007199254740993}', rejected, { ecode: 0 }];
  await worker.refreshRanchSpriteGarden();
  assert.deepEqual(calls.map(([action, fields]) => [action, fields.id]), [
    ['MCSpriteRank', undefined], ['MCGetSprite', undefined], ['MCSpriteBag', undefined], ...Array.from({ length: 4 }, () => ['MCGetPKGift', '3']),
    ['MCGetPKGift', '4'], ['MCGetPKGift', '5'],
  ]);
  assert.deepEqual(logs.filter((line) => line.startsWith('昨日获得第') || line.startsWith('精灵每日比赛领取奖励：')
    || line === JSON.stringify(rejected)), [
    '昨日获得第4名 经验+9007199254740993 金钻+4294967296 人气+3',
    '精灵每日比赛领取奖励：9007199254740993', JSON.stringify(rejected), '精灵每日比赛领取奖励：',
  ]);
});

test('玩耍和比赛耗尽不可读回包时，继续下一栏或下一场，轮末回读', async () => {
  const { calls, state, run } = fixture();
  const home = { spriteData: [sprite(2401, 350, { performace: 110 }), sprite(2402, 400)], pkTime: 2, pkTime2: 5, pkTime3: 5 };
  state.home = { ecode: 0, ...home };
  state.rules = [stage([1001, 100])];
  state.bag = [toy(400, 1)];
  state.play = [...Array(4).fill('{'), { ecode: 0 }];
  state.pk = [...Array(4).fill('{'), { ecode: 0 }, { ecode: 0 }];
  await run(home);
  assert.deepEqual(calls.filter(([action]) => action === 'MCSpritePlay').map(([, form]) => form.spId),
    ['2401', '2401', '2401', '2401', '2402']);
  assert.deepEqual(calls.map(([action]) => action), ['MCSpriteBag', ...Array(5).fill('MCSpritePlay'),
    ...Array(7).fill('MCSpritePK'), 'MCSpriteRank', 'MCGetSprite', 'MCSpriteBag']);
});

test('比赛一级属性映射由原版精灵 XML 的 yiji 装载', async () => {
  const data = new GameData();
  await data.refresh();
  assert.deepEqual([1001, 1005, 1009, 1104, 55555].map((id) => data.spriteRuleDiscipline(id)), [1, 2, 3, 1, undefined]);
});

test('登录分两步开通花园，登记内层跳过读首页，由下一次常规刷新读取精灵', async () => {
  const { calls, state, worker } = fixture();
  state.home = { ecode: '0', regStamp: '0', spriteData: [] };
  state.start = { ecode: 21 };
  state.registeredHome = { ecode: 0, regStamp: 1, spriteData: [sprite(2501, 450)] };
  state.bag = [toy(395, 22), toy(396, 4), toy(397, 6)];
  assert.equal(worker.canWork('ranch'), false);
  await worker.initializeRanchLogin();
  assert.deepEqual(calls.map(([action]) => action),
    ['MCTool', 'GetMyPasture', 'GetMyHigh', 'GetTreeHome', 'MCSpriteRank', 'MCGetSprite', 'MCGetSprite', 'MCGetSprite',
      'GetMCXunBaoHome', 'https://hydra.qzone.qq.com/cgi-bin/gift/gift_info', 'MCHitCanHome', 'MCHitCan', 'MCFreeSPHome', 'MCSpriteBag',
      'GetMCFriend', 'GetMCHelp']);
  assert.deepEqual(calls[4][1], common());
  assert.deepEqual(calls[5][1], common());
  assert.deepEqual(calls[6][1], { ...common(), step: '1' });
  const { id, ...finish } = calls[7][1];
  assert.ok(['1', '3', '4'].includes(id));
  assert.deepEqual(finish, { ...common(), step: '2' });
  assert.deepEqual(worker.snapshot().ranch.sprites, []);
  assert.deepEqual(worker.snapshot().ranch.spritePotions, { small: 22, medium: 4, large: 6 });
  calls.length = 0;
  await worker.refreshRanchSpriteGarden();
  assert.deepEqual(calls, [['MCSpriteRank', common()], ['MCGetSprite', common()], ['MCSpriteBag', common()]]);
  assert.equal(worker.snapshot().ranch.sprites[0].optId, 2501);
});

test('首页未确认时跳过开通，登记第一步遇授权失效时停止当前流程', async () => {
  const { calls, state, worker } = fixture();
  state.home = { ecode: 1, regStamp: 0 };
  await worker.refreshRanchSpriteGarden();
  assert.deepEqual(calls, [['MCSpriteRank', common()], ['MCGetSprite', common()]]);
  state.home = { ecode: 0, regStamp: 0 };
  state.start = { ecode: -10004 };
  calls.length = 0;
  await worker.initializeRanchLogin();
  assert.deepEqual(calls.map(([action, form]) => [action, form.step]),
    [['MCTool', undefined], ['GetMyPasture', undefined], ['GetMyHigh', undefined], ['GetTreeHome', undefined],
      ['MCSpriteRank', undefined], ['MCGetSprite', undefined], ['MCGetSprite', '1']]);
  assert.equal(worker.snapshot().authExpired, true);
});

test('花园登记比较首页与登记标志文本，两步分别使用原版重试限制', async () => {
  const { calls, state, worker } = fixture();
  state.home = { ecode: '00', regStamp: 0 };
  await worker.refreshRanchSpriteGarden();
  assert.deepEqual(calls, [['MCSpriteRank', common()], ['MCGetSprite', common()]]);

  calls.length = 0;
  state.home = ['{', { ecode: '-0x2710' }, new Response('{"ecode":0}', { status: 206 }),
    { ecode: 0.5, regStamp: 0.25, errorType: 'timeOut' }];
  state.start = ['{', '{', '{', '{'];
  state.finish = [{ ecode: '-0x2710' }, { ecode: 0 }];
  await worker.refreshRanchSpriteGarden();
  assert.deepEqual(calls.map(([action, form]) => [action, form.step]), [
    ['MCSpriteRank', undefined],
    ...Array.from({ length: 4 }, () => ['MCGetSprite', undefined]),
    ...Array.from({ length: 4 }, () => ['MCGetSprite', '1']), ['MCGetSprite', '2'], ['MCGetSprite', '2'],
  ]);
  assert.equal(calls[9][1].id, calls[10][1].id);
  assert.ok(['1', '3', '4'].includes(calls[9][1].id));
});

test('药水菜单按实例选用最高足量类型，旧中档标签对应原版实际用量 200', async () => {
  const { calls, state, worker } = fixture();
  state.home = { ecode: 0, spriteData: [sprite(2501, 550, { spriteId: 7 }), sprite(2502, 550, { spriteId: 7 })] };
  for (const [caption, requested, tier, bag, local] of [
    [10, 10, 3, [toy(395, 20), toy(396, 20), toy(397, 10)], { small: 20, medium: 20, large: 9 }],
    [100, 200, 2, [toy(395, 300), toy(396, 200), toy(397, 199), toy(397, 4000, 99)], { small: 300, medium: 199, large: 199 }],
    [500, 500, 1, [toy(395, 500), toy(396, 499), toy(397, 499)], { small: 499, medium: 499, large: 499 }],
  ]) {
    state.bag = bag;
    await worker.refreshRanchSpriteGarden();
    calls.length = 0;
    const outcome = await worker.executePopupAction(`使用精灵药水×${caption}`, 'ranch', { targetId: 2502, menu: 'SpriteMenu' });
    assert.match(outcome.message, /经验 \+320/);
    assert.equal(outcome.ok, true);
    assert.deepEqual(calls, [['MCSpriteUseTool', { ...common(), id: '1', tid: String(tier), num: String(requested), spId: '2502' }]]);
    assert.deepEqual(worker.snapshot().ranch.spritePotions, local);
  }
  await worker.refreshRanchSpriteGarden();
  assert.deepEqual(worker.snapshot().ranch.spritePotions, { small: 0, medium: 499, large: 499 });
});

test('并发点击依次复核库存，药水不足、实例不存在和拒绝回包各走不同结果', async () => {
  const { calls, state, worker } = fixture();
  state.home = { ecode: 0, spriteData: [sprite(2501, 540)] };
  state.bag = [toy(395, 100), toy(396, 100), toy(397, 200)];
  await worker.refreshRanchSpriteGarden();
  const use = (targetId) => worker.executePopupAction('使用精灵药水×200', 'ranch', { targetId });
  calls.length = 0;
  const concurrent = await Promise.all([use(2501), use(2501)]);
  assert.deepEqual(concurrent.map((result) => result.ok), [true, false]);
  assert.match(concurrent[1].message, /药水数量不足 200 个/);
  assert.equal(calls.filter(([action]) => action === 'MCSpriteUseTool').length, 1);
  calls.length = 0;
  assert.match((await use(9999)).message, /精灵已不在当前花园/);
  assert.equal(calls.filter(([action]) => action === 'MCSpriteUseTool').length, 0);
  state.bag = [toy(395, 200)];
  await worker.refreshRanchSpriteGarden();
  state.potion = { ecode: 16, direction: '<b>使用条件不足</b>' };
  calls.length = 0;
  assert.deepEqual(await use(2501), { ok: false, message: '使用条件不足' });
  assert.deepEqual(calls.map(([action]) => action), ['MCSpriteUseTool']);
  state.potion = {};
  assert.equal((await use(2501)).ok, false);
  assert.deepEqual(calls.map(([action]) => action), ['MCSpriteUseTool', 'MCSpriteUseTool']);
  assert.deepEqual(worker.snapshot().ranch.spritePotions, { small: 200, medium: 0, large: 0 });
});

test('用药第四份回包按文本确认并仅扣一瓶，日志保留实得经验和三档库存', async () => {
  const { calls, logs, state, worker } = fixture();
  state.home = { ecode: 0, spriteData: [sprite(2501, 540, { name: '玉灵' })] };
  state.bag = [toy(395, 15), toy(396, 220), toy(397, 2)];
  await worker.refreshRanchSpriteGarden();
  const replies = [new Response('{"ecode":0}', { status: 503 }), '{', { ecode: '-0x2710' },
    '{"ecode":0.5,"errorType":"timeOut","addExp":9007199254740993}'];
  state.potion = () => replies.shift();
  calls.length = 0;
  const used = await worker.executePopupAction('使用精灵药水×200', 'ranch', { targetId: 2501 });
  assert.deepEqual(calls, Array.from({ length: 4 }, () => ['MCSpriteUseTool', {
    ...common(), id: '1', tid: '2', num: '200', spId: '2501',
  }]));
  assert.equal(used.ok, true);
  assert.match(used.message, /经验 \+9007199254740993/);
  assert.deepEqual(worker.snapshot().ranch.spritePotions, { small: 15, medium: 219, large: 2 });
  assert.ok(logs.includes('给[玉灵]使用精灵药水×200 经验+9007199254740993 (小:15 中:219 大:2)'));
});

test('首页拒绝保留精灵与已扣库存，背包拒绝清零，日常查包恢复实际数量', async () => {
  const { calls, state, worker } = fixture();
  const original = { ecode: 0, spriteData: [sprite(2501, 540, { spriteLV: 5 })] };
  state.home = original;
  state.bag = [toy(396, 220)];
  await worker.initializeRanchLogin();
  const use = () => worker.executePopupAction('使用精灵药水×200', 'ranch', { targetId: 2501 });
  assert.equal((await use()).ok, true);
  state.home = { ecode: 16 };
  calls.length = 0;
  await worker.refreshRanchSpriteGarden();
  assert.deepEqual(calls, [['MCSpriteRank', common()], ['MCGetSprite', common()]]);
  assert.deepEqual(worker.snapshot().ranch.spritePotions, { small: 0, medium: 219, large: 0 });
  assert.equal(worker.snapshot().ranch.sprites[0].lv, 5);

  state.home = { ecode: 0, spriteData: [sprite(2501, 540, { spriteLV: 6 })] };
  state.bagReply = { ecode: 16 };
  await worker.refreshRanchSpriteGarden();
  assert.deepEqual(worker.snapshot().ranch.spritePotions, { small: 0, medium: 0, large: 0 });
  assert.equal(worker.snapshot().ranch.sprites[0].lv, 6);
  assert.equal((await use()).ok, false);
  state.bagReply = undefined;
  calls.length = 0;
  await worker.runRanchSpriteDaily();
  assert.deepEqual(calls, [['MCSpriteBag', common()]]);
  assert.deepEqual(worker.snapshot().ranch.spritePotions, { small: 0, medium: 20, large: 0 });
});

test('旧授权的延迟用药确认不会修改新会话库存或精灵', async () => {
  const { state, worker } = fixture();
  state.home = { ecode: 0, spriteData: [sprite(2501, 540)] };
  state.bag = [toy(396, 220)];
  await worker.refreshRanchSpriteGarden();
  const started = Promise.withResolvers();
  const finish = Promise.withResolvers();
  state.potion = () => { started.resolve(); return finish.promise; };
  const use = worker.executePopupAction('使用精灵药水×200', 'ranch', { targetId: 2501 });
  await started.promise;
  worker.clearRanchSession();
  assert.equal(worker.snapshot().ranch.spritePotions, undefined);
  state.home = { ecode: 0, spriteData: [sprite(2502, 560)] };
  state.bag = [toy(396, 333)];
  const fresh = worker.refreshRanchSpriteGarden();
  finish.resolve({ ecode: 0, addExp: 320 });
  assert.equal((await use).ok, false);
  await fresh;
  assert.deepEqual(worker.snapshot().ranch.spritePotions, { small: 0, medium: 333, large: 0 });
  assert.equal(worker.snapshot().ranch.sprites[0].optId, 2502);
});
