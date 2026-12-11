import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { mkdtempSync, readFileSync, writeFileSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { runInNewContext } from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { DreamArenaPlugin } from '../src/shark/dreamArena.ts';
import { arenaXmlReader } from '../src/shark/dreamArenaXml.ts';
import { arenaAuthorized, arenaDonationImage } from '../src/shark/dreamArenaPackage.ts';
import { runSharkPlugin } from '../src/shark/engine.ts';
import { runDreamArenaRound, setDreamArenaTeam } from '../src/workers/modules/dreamArena.ts';

const dir = '梦幻竞技场[戒]@1.3.2';
const rulePage = readFileSync(new URL('../../../_shark/' + dir + '/rule.vue', import.meta.url), 'utf8');
// 使用该版本公开日志中的已过期样本和固定历史时钟，验证器和有效期判断均走实际入口。
const encrypted = rulePage.match(/'([A-Za-z0-9+/=]{60,})'/)[1];
const noon = Date.parse('2026-03-01T12:00:00+08:00') / 1000;
const home = { ecode: 0, challenge: 2, rank: 15, month_rank: 3, uinY: 91, rank_list: [] };
function fixture(responses = []) {
  let clock = noon;
  const calls = [],
    waits = [],
    logs = [],
    expired = [];
  const host = {
    qq: '91',
    uid: '191',
    now: () => clock,
    active: () => true,
    expired: (s) => expired.push(s),
    log: (s) => logs.push(s),
    sleep: async (ms) => waits.push(ms),
    request: async (path, data) => {
      calls.push([path, data]);
      assert.ok(responses.length, '发生非预期请求 ' + data.act);
      const r = responses.shift();
      return r.reply ?? { ok: true, data: r };
    },
  };
  const plugin = new DreamArenaPlugin();
  return {
    calls,
    waits,
    logs,
    expired,
    host,
    plugin,
    at: (t) => {
      clock = t;
    },
    run: (rule) =>
      runSharkPlugin(dir, { encrypted, ...rule }, { runDreamArena: (options) => plugin.run(options, host) }),
    panel: (action, input, rule = {}) => plugin.panel(host, { encrypted, ...rule }, action, input),
  };
}

test('CSV 行顺序保留输入队伍、重复矿工、空阵容及基础模式的库存顺序', async () => {
  const miner = id => ({ id, star: 1, pk: 2, rate: 3, power: 8, v: 10, max_load: 20 });
  const equip = (idx, id) => ({ idx, id, star: 0, lv: 1, jiejinglv: 1, jiejingvalue: [] });
  const mine = { ecode: 0, miner: [miner(2), miner(7), miner(1)], equipList: [equip(9, 601), equip(1, 602)] };
  for (const type of ['0', '1']) {
    const { teamList } = await fixture([mine]).panel('calculationTime', { type, miners: '7,2,7;;1' });
    assert.deepEqual(Array.from(teamList, r => [r.team, r.id]), [
      ['队伍1', 7], ['队伍1', 2], ['队伍1', 7], ['队伍1合计', type === '0' ? '矿石数[34]' : '矿石数[28]'],
      [0, null], ['队伍2合计', '矿石数[-2]'],
      ['队伍3', 1], ['队伍3合计', type === '0' ? '矿石数[10]' : '矿石数[8]'],
      ['所有队伍3次挖矿合计', type === '0' ? '矿石数[126]' : '矿石数[102]'],
    ]);
  }
  const base = await fixture([mine]).panel('calculationTime', { type: '3', miners: '1,7' });
  assert.deepEqual(Array.from(base.teamList.slice(0, 3), r => r.id), [2, 7, 1]);
  assert.equal(base.teamList[3].team, '装备名称');
  assert.deepEqual(Array.from(base.teamList.slice(4, -1), r => r.pk), [9, 1]);
  assert.equal(base.teamList.at(-1).team, '所有队伍3次挖矿合计');

  for (const type of ['0', '1', '3']) {
    const empty = await fixture([{ ecode: 0, miner: [], equipList: [] }]).panel('calculationTime', { type, miners: '' });
    assert.deepEqual(Array.from(empty.teamList, r => r.team), [
      0, type === '3' ? '装备名称' : '队伍1合计', '所有队伍3次挖矿合计',
    ]);
  }
});

test('按鲨鱼 Next 资源映射回放官方 XML，校验蓝矮人换装与三种导出模式', async () => {
  const previous = process.env.QQHELPER_XML;
  delete process.env.QQHELPER_XML;
  try {
    for (const [file,digest] of [
      ['config_addon_m','7fe15acc7996a2e7490a5e7fbf274687bf85dedd16814aba9f15cfb9a69e75cd'],
      ['config_cooperative','4d2804b9f87c4029f5daa6867f436db6c146daf57c715d9f8215969ccf820e19'],
    ]) {
      const raw = readFileSync(new URL('../../../xml/'+file+'.xml',import.meta.url));
      assert.equal(createHash('sha256').update(raw).digest('hex'),digest);
    }
    const xml = arenaXmlReader();
    assert.equal(xml('config_addon_m','data','mineCfg','minerlist').elements.length,124);
    assert.equal(xml('config_addon_m','data','equipList').elements.length,31);
    assert.equal(xml('config_cooperative','data','distant_skilllist').elements.length,83);
    const mine = {ecode:0,miner:[{id:1,star:1,pk:2,rate:3,power:8,v:10,max_load:20,
      useEquip:[],skill_list:[{skillId:4,lv:1}]}],
      equipList:[{idx:1,id:601,star:0,lv:1,jiejinglv:1,jiejingvalue:[]}],supportlv:[]};
    const f = fixture([mine,mine,mine]);
    for (const [type,minutes] of [['0',81],['1',116]]) {
      const {teamList} = await f.panel('calculationTime',{type,miners:'1',gear:'1'});
      const [miner,team,total] = teamList;
      assert.deepEqual([miner.name,miner.skill_0,miner.max_load,miner.v],['蓝矮人','效率1级',28,10]);
      assert.equal(team.skill_0,'一级['+minutes+']分钟');
      assert.equal(total.skill_0,'一级['+3*minutes+']分钟');
    }
    const {teamList} = await f.panel('calculationTime',{type:'3'});
    assert.ok(teamList.some(r=>r.team==='神话矿工服'));
  } finally {
    if (previous===undefined) delete process.env.QQHELPER_XML; else process.env.QQHELPER_XML=previous;
  }
});

test('原校验器与支付边界，丢失、损坏、历史有效、今天已过期', async () => {
  for (const code of [null, '', 'a'.repeat(20)]) assert.equal(await arenaAuthorized(code, '91', noon), false);
  assert.equal(await arenaAuthorized(encrypted, '91', noon), true);
  assert.equal(await arenaAuthorized(encrypted, '91', Date.parse('2026-12-09') / 1000), false);
  assert.equal(arenaDonationImage().toString('hex', 0, 8), '89504e470d0a1a0a');
  const f = fixture();
  f.at(noon + 60 * 86400);
  assert.equal((await f.run({ is_rank: true })).ok, false);
  for (const action of ['up', 'down', 'loadingTeam', 'calculationTime'])
    await assert.rejects(f.panel(action, {}), /授权/);
  assert.equal(f.calls.length, 0);
  assert.equal((await runDreamArenaRound({})).ok, false);
  assert.equal((await setDreamArenaTeam({}, true, 4)).ok, false);
});

test('独立查榜、重复 QQ、排名缓存、刷新间隔、账号隔离', async () => {
  const f = fixture([
    { ecode: 0, rank_list: [{ uin: 8, rank: 2, name: 'A' }] },
    home,
    { ecode: 0, rank_list: [] },
    { ...home, rank: 9 },
  ]);
  const rule = { specify_qq: '8,8,99', is_rank: true, refreshTime: 2, rank_refreshTime: 61 };
  assert.equal((await f.run(rule)).actions, 2);
  assert.equal(f.logs.filter((s) => s === '已找到QQ[8],昵称[A]的排名为[2]').length, 2);
  assert.equal((await f.run(rule)).actions, 0);
  f.at(noon + 2);
  assert.equal((await f.run(rule)).actions, 1);
  // 独立回放默认 3600 秒；上例在 61 秒时两项同时到期。
  const g = fixture([home, { ...home, rank: 8 }]);
  await g.run({ is_rank: true });
  g.at(noon + 3599);
  assert.equal((await g.run({ is_rank: true })).actions, 0);
  g.at(noon + 3600);
  await g.run({ is_rank: true });
  assert.deepEqual(g.logs.slice(-2), ['排名发生变化,由[15]变更为[8]', '等待[3600]s后再次查看排名是否变化！']);
});

test('定点 PK 成功/失败、跳过自己/排除/超战力、同一秒重入与耗尽停止', async () => {
  const item = (uin, power, idx) => ({ uin, power, idx });
  const f = fixture([
    { ...home, rank_list: [item(91, 0, 1), item(22, 0, 2), item(33, 19, 3), item(44, 8, 4), item(55, 8, 5)] },
    { ecode: 0, isMyWin1: 1, isMyWin2: 0, isMyWin3: 0 },
    { ecode: 0, isMyWin1: 1, isMyWin2: 0, isMyWin3: 1 },
  ]);
  const rule = { is_time: true, time: '12:00:01', power: 8, excludeQQs: ['22'] };
  assert.equal((await f.run(rule)).actions, 0);
  f.at(noon + 1);
  const rs = await Promise.all([f.run(rule), f.run(rule)]);
  assert.equal(
    rs.reduce((n, r) => n + r.actions, 0),
    3,
  );
  assert.deepEqual(
    f.calls.filter(([, r]) => r.act === 'pk').map(([, r]) => r.destuin),
    ['44', '55'],
  );
  f.at(noon + 20);
  assert.equal((await f.run(rule)).actions, 0);
});

test('定点挑战沿用旧文本和数组的排除名单判断', async () => {
  const bytes = readFileSync(new URL('../../../_shark/' + dir + '/src/logic.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), '227a4666133fc3385c68128ae585ee1c80b24dcb86f8805a86b6ff8a4861b9fa');
  const source = readFunctions(bytes).rows.find(r => r.name === 'pkMain').source;
  const state = { ...home, challenge: 1, rank_list: [91, 22, 3, 44].map((uin, i) => ({ uin, idx: i + 1, power: 0 })) };
  const win = { ecode: 0, isMyWin1: 1, isMyWin2: 1, isMyWin3: 0 };
  for (const [excludeQQs, opponent] of [['22,33', 44], [['22', '33'], 3]]) {
    const rule = { is_time: true, time: '12:00:00', excludeQQs };
    const reference = [];
    await runInNewContext(source + '\npkMain()', {
      player: { rule }, logger: { log() {} }, getTeam: () => state,
      pkOpponent: (rank, uin) => { reference.push([rank, uin]); return win; },
    });
    assert.deepEqual(reference, [[opponent === 44 ? 4 : 3, opponent]]);
    const f = fixture([state, win]);
    assert.equal((await f.run(rule)).actions, 2);
    assert.deepEqual(f.calls.filter(([, p]) => p.act === 'pk').map(([, p]) => [p.idx, Number(p.destuin)]), reference);
  }
});

test('指定 QQ 刷新后按榜单名次原始类型确定逼近目标', async () => {
  const bytes = readFileSync(new URL('../../../_shark/' + dir + '/src/logic.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), '227a4666133fc3385c68128ae585ee1c80b24dcb86f8805a86b6ff8a4861b9fa');
  const source = readFunctions(bytes).rows.find(r => r.name === 'automaticRefresh').source;
  const rule = { is_one: true, startTime: '12:00:00', endTime: '13:00:00', pkQQNumber: '7,6',
    pkIndex: 0, is_pk_qq: true, scope: 4, scopePower: 100, approaching: false };
  const state = { ...home, rank: 25, challenge: 2 };
  const loss = { prePkRank: 24, uin: 80, firstFlag: 0, isWinner: 0, ts: 1 };
  const win = { ecode: 0, isMyWin1: 1, isMyWin2: 1, isMyWin3: 0 };
  for (const [ranks, near] of [[['12', '9'], 10], [[12, 9], 13]]) {
    const rank_list = [{ rank: ranks[0], uin: 7, power: 60 }, { rank: ranks[1], uin: 6, power: 50 }];
    const refresh = { ecode: 0, rank_change: 1, challenge: 1, rank_list: [{ idx: near, uin: 90, power: 10 }] };
    const reference = [];
    assert.equal(await runInNewContext(source + '\nautomaticRefresh(false, true, rank_list, 25)', {
      player: { rule, uin: '91' }, rank_list, wupkList: [], logger: { log() {} },
      cache: { get: key => key === 'rank' ? 25 : undefined },
      viewHistoricalRecords: () => [loss],
      pkOpponent: (rank, uin, mode) => { reference.push([rank, uin, mode]); return mode === 1 ? refresh : win; },
    }), true);
    assert.deepEqual(reference, [[24, 80, 1], [near, 90, 0]]);
    const f = fixture([{ ecode: 0, rank_list }, state, { ecode: 0, history_list: [loss] }, refresh, win]);
    assert.equal((await f.run(rule)).actions, 5);
    assert.deepEqual(f.calls.map(([, p]) => p.act), ['rank', 'index', 'history', 'pk', 'pk']);
    assert.deepEqual(f.calls.filter(([, p]) => p.act === 'pk').map(([, p]) => [p.idx, Number(p.destuin), p.revenge]), reference);
  }
});

test('防守只在未来时点设置队伍四；手动上下阵和加载覆盖四支队伍', async () => {
  const f = fixture([{ ecode: 0 }, { ecode: 0 }]);
  const rule = { auto_team: true, autoTime: '12:00:02', up_team: true, upTime: '12:00:03', group1: '1,25' };
  await f.run(rule);
  f.at(noon + 2);
  await f.run(rule);
  await f.run(rule);
  f.at(noon + 3);
  await f.run(rule);
  assert.deepEqual(
    f.calls.map((c) => c[1]),
    [
      { act: 'set', teamInfo: 7, type: 4, group1: '1,25' },
      { act: 'set', teamInfo: 7, type: 4 },
    ],
  );
  const g = fixture();
  await g.run({ ...rule, autoTime: '12:00:00', upTime: '11:59:59' });
  assert.equal(g.calls.length, 0);
  for (let i = 1; i <= 4; i++) {
    const p = fixture([
      {
        ...home,
        team_list: [
          {
            team_idx: i,
            group_one: [
              { idx: 1, miner: 25 },
              { idx: 2, miner: 3 },
            ],
          },
        ],
      },
      { ecode: 0 },
      { ecode: 0 },
    ]);
    const groups = await p.panel('loadingTeam', { teamIndex: i });
    assert.deepEqual(groups, { group1: '1,25,2,3', group2: '', group3: '' });
    await p.panel('up', { teamIndex: i }, groups);
    await p.panel('down', { teamIndex: i });
    assert.equal(p.calls[1][1].type, i);
    assert.equal(p.calls[2][1].group1, undefined);
  }
});

test('加载阵容保留原包对空值和缺字段的字符串处理', async () => {
  const team = { ecode: 0, team_list: [
    {team_idx:'2',group_one:[{idx:1,miner:null},{idx:2},{miner:3}],group_three:[{idx:'01',miner:0}]},
  ] };
  const handle = readFunctions(readFileSync(new URL('../../../_shark/' + dir + '/handle.jsc', import.meta.url))).rows;
  const source = handle.find(fn => fn.offset === 4073).source;
  const logs = [];
  const reference = await runInNewContext('(' + source + ')(2)', {
    encrypted:true, actpost:() => team, logger:{log:message=>logs.push(message)},
  });
  const local = fixture([team]);
  assert.deepEqual(await local.panel('loadingTeam',{teamIndex:2}), {
    group1:reference.team1, group2:reference.team2, group3:reference.team3,
  });
  assert.equal(reference.team1,'1,null,2,undefined,undefined,3');
  assert.deepEqual(local.calls.map(([,data])=>data.act),['index']);
  assert.deepEqual(local.logs,logs);
});

test('加载队伍区分合法空列表、不完整回包和明确拒绝', async () => {
  const handle = readFunctions(readFileSync(new URL('../../../_shark/' + dir + '/handle.jsc', import.meta.url))).rows;
  const source = handle.find(fn => fn.offset === 4073).source;
  for (const reply of [{ecode:0,team_list:[]},{ecode:0},{ecode:0,team_list:[{team_idx:2,group_one:{}}]},
    {ecode:1,direction:'暂时无法读取队伍'}]) {
    const logs = [];
    const original = runInNewContext('(' + source + ')(2)', {
      encrypted:true, actpost:()=>reply, logger:{log:message=>logs.push(message)},
    });
    const local = fixture([{reply:{ok:reply.ecode === 0,data:reply}}]);
    const loading = local.panel('loadingTeam',{teamIndex:2});
    if (reply.ecode !== 0) {
      assert.equal(await original,null);
      await assert.rejects(loading,/暂时无法读取队伍/);
    } else if (reply.team_list?.length === 0) {
      const result = await original;
      assert.deepEqual(await loading,{group1:result.team1,group2:result.team2,group3:result.team3});
    } else {
      await assert.rejects(original,{name:'TypeError'});
      await assert.rejects(loading,{name:'TypeError'});
    }
    assert.deepEqual(local.logs,logs);
    assert.deepEqual(local.calls.map(([,data])=>data.act),['index']);
  }
});

test('阵容设置和下阵日志使用原包的队伍内容和拒绝原因', async () => {
  const fns = readFunctions(readFileSync(new URL('../../../_shark/' + dir + '/src/logic.jsc', import.meta.url))).rows;
  const source = fns.find(fn => fn.name === 'setTeam').source;
  const rule = {group1:'1,25', group2:'', group3:'2,8'};
  for (const [up, reply] of [[true,{ecode:0}],[false,{ecode:'0'}],[true,{ecode:1,direction:'队伍配置被拒'}]]) {
    const logs = [], calls = [];
    await runInNewContext(source + '\nsetTeam(type, 4)', {
      type:Number(up), player:{rule}, logger:{log:message=>logs.push(message)},
      actpost(_delay,_action,url,data) {
        calls.push([url.slice(5),Object.fromEntries(Object.entries(data).filter(([,value])=>value !== undefined))]);
        return reply;
      },
    });
    const local = fixture([reply]);
    const write = local.panel(up?'up':'down',{teamIndex:4},rule);
    if (reply.ecode == 0) assert.deepEqual(await write,{ok:true});
    else await assert.rejects(write,/队伍配置被拒/);
    assert.deepEqual(local.calls,calls);
    assert.deepEqual(local.logs,logs);
  }
});

test('指定目标战力零、双榜校验、QQ优先、月第一仍可挑战指定QQ；结束时刻含等号', async () => {
  const item = { uin: 15, rank: 1, idx: 1, power: 1 };
  const board = { ecode: 0, rank_list: [item] };
  for (const [extra, opponent, expect] of [
    [{}, item, false],
    [{ pkPower: 1 }, item, true],
    [{ pkPower: 1 }, { ...item, uin: 88 }, false],
    [{ pkPower: 1, monthly: 1 }, item, false],
    [{ pkQQNumber: '15', pkQQPower: 1, monthly: 1 }, item, true],
    [{ pkQQNumber: '15', pkQQPower: 1, attack: 16 }, item, false],
  ]) {
    const f = fixture([
      board,
      { ...home, month_rank: extra.monthly ?? 2, rank_list: [opponent] },
      { ecode: 0, history_list: [] },
    ]);
    const rule = { is_one: true, endTime: '12:00:00', pkIndex: 1, ...extra };
    assert.equal((await f.run(rule)).ok, true);
    assert.equal(
      f.calls.some((c) => c[1].act === 'pk'),
      expect,
    );
    f.at(noon + 3601);
    assert.equal((await f.run(rule)).actions, 0);
  }
});

test('普通非定时挑战逐次对照原函数的请求顺序、目标和下轮时刻', async () => {
  const bytes = readFileSync(new URL('../../../_shark/' + dir + '/src/logic.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), '227a4666133fc3385c68128ae585ee1c80b24dcb86f8805a86b6ff8a4861b9fa');
  const logic = readFunctions(bytes).rows.find(r => r.name === 'winTheFirstPlace').source;
  const first = { idx: 1, rank: 1, uin: 20, power: 3 };
  const second = { idx: 2, rank: 2, uin: 7, power: 2 };
  const board = { ecode: 0, rank_list: [first, second] };
  const state = { ...home, rank_list: [first, second] };
  const refused = { ecode: 3, direction: '业务拒绝' };
  for (const [settings, ranking, team, outcomes, next] of [
    [{}, board, state, [], 1],
    [{pkIndex:1}, refused, state, [], 1],
    [{pkIndex:1}, board, refused, [], 11],
    [{pkQQNumber:' 007'}, board, state, [], 2],
    [{pkQQNumber:'007', pkQQPower:2}, board, state, [{ecode:0}], Infinity],
    [{pkQQNumber:'7',pkQQPower:'12'}, board, {...state,rank_list:[{...second,power:'2'}]}, [], 2],
    [{pkQQNumber:'7',pkQQPower:'12'}, board, state, [{ecode:0}], Infinity],
    [{pkQQNumber:'7', is_pk_qq:true}, board, {...state, rank:230, rank_list:[]}, [{ecode:0,history_list:[]}], 3600],
    [{pkQQNumber:'7', is_pk_qq:true}, {...board,rank_list:[]}, {...state,rank:230,rank_list:[]}, [], 1],
    [{pkQQNumber:'7'}, board, {...state,rank_list:[{...second,uin:'7'}]}, [], 600],
    [{pkQQNumber:'7', pkQQPower:2, pkIndex:1, pkPower:3, pkTime:2}, board, state,
      [{ecode:9,direction:'服务繁忙'}, {ecode:0}], 120],
  ]) {
    const rule = {is_one:true, startTime:'12:00:00', endTime:'22:00:00', pkPower:0, pkQQPower:0, ...settings};
    const responses = [ranking, team, ...outcomes];
    const local = fixture([...responses, board, {...state,challenge:0}]);
    const original = [...responses];
    const expected = [];
    let elapsed = 0;
    const request = (act, destuin = '') => {
      expected.push([act, String(destuin)]);
      assert.ok(original.length);
      return original.shift();
    };
    // Stop on the next loop condition. The tested function supplies both delays on an index error.
    let iterations = 0;
    await runInNewContext(logic + '\nwinTheFirstPlace()', {
      player:{uin:'91',rule:{...rule,encrypted}}, checkAuth:code=>arenaAuthorized(code,'91',noon),
      timestamp:()=>noon, time:{getHours:()=>12,getMinutes:()=>0,getSeconds:()=>0,
        getTimeString:()=> iterations++ ? '23:00:00' : '12:00:00'},
      logger:{log(){}}, wupkList:[], delay:seconds=>{elapsed+=seconds;},
      getRank:()=>request('rank'), getTeam:()=>request('index'),
      pkOpponent:(_,uin)=>request('pk',uin), automaticRefresh:()=>{request('history');return false;},
    });
    assert.equal(elapsed, Number.isFinite(next) ? next : 0);
    assert.equal(original.length, 0);
    assert.equal((await local.run(rule)).ok, true);
    assert.deepEqual(local.calls.map(([,p])=>[p.act,p.destuin ?? '']), expected);
    local.at(noon + (Number.isFinite(next) ? next - 1 : 3600));
    assert.equal((await local.run(rule)).actions, 0);
    if (Number.isFinite(next)) {
      local.at(noon + next);
      assert.equal((await local.run(rule)).actions, 2);
    }
  }
});

test('定时时间文本缺段、空段和次日续约对照原包调度器', async () => {
  const bytes = readFileSync(new URL('../../../_shark/' + dir + '/utils.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'),'8d68b67ad3060ff9c9552fbe952fee743aac4029d16345b5fe07c06e629f9e84');
  const scheduler = readFunctions(bytes).rows.find(r => r.name === 'createDailyScheduler').source;
  for (const time of ['12','12:','12:01','12:00:03','11','','12:02:03:4']) {
    let wait;
    runInNewContext(scheduler + '\ncreateDailyScheduler(fn,"回放",...parts)', {
      fn:()=>{}, parts:time.split(':').slice(0,3), timestamp:()=>noon, logger:{log(){},error(){}},
      time:{getHours:()=>12,getMinutes:()=>0,getSeconds:()=>0,getTimeString:()=>'12:00:00'},
      delay(seconds){ wait=seconds; return new Promise(()=>{}); },
    });
    assert.ok(Number.isFinite(wait));
    const f = fixture([{...home,challenge:0},{...home,challenge:0}]);
    const rule = {is_time:true,time};
    await f.run(rule);
    if (wait > 0) {
      f.at(noon + wait - 1);
      await f.run(rule);
      assert.equal(f.calls.length,0);
      f.at(noon + wait);
      await f.run(rule);
    }
    assert.equal(f.calls.length,1);
    f.at(noon + wait + 86400);
    assert.equal((await f.run(rule)).actions,1);
  }
});

test('定点战力的文本零与数值零、成功主页的 98 轮上限', async () => {
  const state = {...home, challenge:1, rank_list:[{idx:1,uin:7,power:1}]};
  const rule = {is_time:true,time:'12:00:00'};
  const limited = fixture(Array(98).fill(state));
  for (let offset = 0; offset <= 98; offset++) {
    limited.at(noon + offset);
    assert.equal((await limited.run({...rule,power:'0'})).actions, offset < 98 ? 1 : 0);
  }
  assert.ok(limited.calls.every(([,p])=>p.act === 'index'));
  const unlimited = fixture([state,{ecode:0}]);
  assert.equal((await unlimited.run({...rule,power:0})).actions, 2);
});

test('查榜等待繁忙重试时，防守定时仍可独立唤醒', async () => {
  const busy = {ecode:3,direction:'服务繁忙'};
  const f = fixture([busy,busy,{ecode:0},{ecode:0,rank_list:[]}]);
  let resume;
  let entered;
  const sleeping = new Promise(r => {entered=r;});
  f.host.sleep = () => new Promise(r => {resume=r; entered();});
  const rule = {specify_qq:'99',auto_team:true,autoTime:'12:00:01'};
  const rank = f.run(rule);
  await sleeping;
  f.at(noon+1);
  assert.equal((await f.run(rule)).actions,1);
  assert.equal(f.calls.at(-1)[1].act,'set');
  resume();
  assert.equal((await rank).actions,3);
  assert.deepEqual(f.calls.map(c => c[1].act),['rank','rank','set','rank']);
});

test('正常复仇只用当前账号的战败记录，同一条最多一次；邻近目标和次数门槛', async () => {
  const board = { ecode: 0, rank_list: [{ rank: 1, uin: 201 }] };
  const history = {
    ecode: 0,
    history_list: [
      { prePkRank: 8, uin: 50, isWinner: 1, firstFlag: 0, ts: 1 },
      { prePkRank: 9, uin: 51, isWinner: 0, firstFlag: 0, ts: 10 },
      { prePkRank: 8, uin: 52, isWinner: 0, firstFlag: 1, ts: 2 },
    ],
  };
  const refreshed = {
    ecode: 0,
    rank_change: 1,
    rank_list: [
      { idx: 9, uin: 74, power: 45 },
      { idx: 2, uin: 75, power: 10 },
    ],
  };
  const rule = { is_one: true, pkIndex: 1, scopePower: 20, scope: 3, approaching: true };
  const f = fixture([board, home, history, refreshed, { ecode: 0 }, board, home, history]);
  assert.equal((await f.run(rule)).actions, 5);
  assert.deepEqual(
    f.calls.filter((c) => c[1].act === 'pk').map((c) => [c[1].revenge, c[1].destuin]),
    [
      [1, '51'],
      [0, '75'],
    ],
  );
  f.at(noon + 1);
  assert.equal((await f.run(rule)).actions, 3);
  const g = fixture([board, { ...home, challenge: 1 }, history, refreshed]);
  assert.equal((await g.run(rule)).actions, 4);
  const q = fixture([board, home]);
  assert.equal((await q.run({ is_one: true, pkQQNumber: '52', is_pk_qq: true })).actions, 2);
});

test('普通刷新按失败记录顺序推进，次数归零、首个候选越过目标时停止', async () => {
  const rule = {is_one:true,pkIndex:3,scope:3,scopePower:10};
  const board = {ecode:0,rank_list:[{rank:3,uin:20}]};
  const record = ts => ({ts,uin:40+ts,prePkRank:ts,firstFlag:0,isWinner:0});
  const history = {ecode:0,history_list:[record(3),record(1),record(2)]};
  const found = {ecode:0,rank_change:1,rank_list:[{idx:3,uin:20}]};
  const unchanged = {ecode:0,rank_change:0};
  const f = fixture([board,home,history,unchanged,found]);
  assert.equal((await f.run(rule)).actions,5);
  assert.deepEqual(f.calls.slice(3).map(([,p])=>[p.destuin,p.revenge,p.fetterId]),
    [['41',1,'0_0_0'],['42',1,'0_0_0']]);
  const exhausted = fixture([board,home,history,{...unchanged,challenge:0}]);
  assert.equal((await exhausted.run(rule)).actions,4);
  const noRank = fixture([board,{...home,rank:undefined},history,found,{...home,challenge:0}]);
  assert.equal((await noRank.run(rule)).actions,5);
  assert.equal(noRank.calls.at(-1)[1].act,'index');
  const near = fixture([board,home,history,{...found,rank_list:[
    {idx:4,uin:44,power:2},{idx:2,uin:22,power:2},
  ]}]);
  assert.equal((await near.run(rule)).actions,4);
});

test('直接挑战指定 QQ 同时写入 60 秒逼近冷却', async () => {
  const rule = {is_one:true,pkQQNumber:'7',pkQQPower:4,pkIndex:1,pkTime:1/60,scope:3,scopePower:10};
  const board = {ecode:0,rank_list:[{rank:1,uin:11}]};
  const qq = {...home,rank_list:[{idx:2,uin:7,power:4}]};
  const history = {ecode:0,history_list:[{ts:1,uin:20,prePkRank:4,firstFlag:0,isWinner:0}]};
  const near = {ecode:0,rank_change:1,rank_list:[{idx:2,uin:22,power:3}]};
  for (const [seconds, actions] of [[59,4],[60,5]]) {
    const f = fixture([board, qq, {ecode:0}, board,home,history,near,{ecode:0}]);
    assert.equal((await f.run(rule)).actions,3);
    f.at(noon + seconds);
    assert.equal((await f.run(rule)).actions,actions);
    assert.equal(f.calls.at(-1)[1].destuin, seconds === 59 ? '20' : '22');
  }
});

test('凌晨整小时等待、隔日重载、定点错过与月榜跳过', async () => {
  const f = fixture([
    { ecode: 0, rank_list: [] },
    { ...home, challenge: 0 },
  ]);
  const rule = { is_one: true, startTime: '05:00:00', endTime: '07:00:00' };
  f.at(noon - 6 * 3600 - 60);
  await f.run(rule);
  f.at(noon - 6 * 3600);
  assert.equal((await f.run(rule)).actions, 0);
  f.at(noon - 5 * 3600 - 60);
  assert.equal((await f.run(rule)).actions, 2);
  const daily = fixture([home]);
  await daily.run({ is_time: true, time: '11:59:59' });
  assert.equal(daily.calls.length, 0);
  daily.at(noon + 86400 - 2);
  await daily.run({ is_time: true, time: '11:59:59' });
  daily.at(noon + 86400 - 1);
  assert.equal((await daily.run({ is_time: true, time: '11:59:59' })).actions, 1);
});

test('只读繁忙最多四次；未知写结果不重发；账号过期停止同轮', async () => {
  const busy = { ecode: 9, direction: '服务繁忙' };
  const f = fixture([busy, busy, busy, busy]);
  assert.equal((await f.run({ specify_qq: '19' })).ok, false);
  assert.equal(f.calls.length, 4);
  assert.deepEqual(f.waits, [5000, 10000, 15000]);
  const schema = fixture([{ reply: { ok: false, httpStatus: 503, data: {}, message: 'busy' } }]);
  await assert.rejects(schema.panel('up', { teamIndex: 1 }), /未确认/);
  assert.equal(schema.calls.length, 1);
  const auth = fixture([{ reply: { ok: false, authExpired: true, message: '登录失效' } }]);
  const result = await auth.run({ specify_qq: '88', is_rank: true });
  assert.equal(result.authExpired, true);
  assert.equal(auth.expired.length, 1);
  assert.equal(auth.calls.length, 1);
});

test('矿工属性、换装、技能、三类导出、连续切换系数，读本地 XML 样本', async () => {
  const location = mkdtempSync(join(tmpdir(), 'arena-xml-'));
  const old = process.env.QQHELPER_XML;
  try {
    writeFileSync(
      join(location, 'config_addon_m.xml'),
      '<data><mineCfg><minerlist><m id="1" name="样本矿工"/></minerlist></mineCfg><equipList><e equipID="601" name="装备"><starList><s attrValue="4_2"/></starList><qiangHuaList><v attrValue="5_3"/></qiangHuaList></e></equipList></data>',
    );
    writeFileSync(
      join(location, 'config_cooperative.xml'),
      '<data><distant_skilllist><s specSkillId="4" skillName="效率"><skillNumList skillLv="1" skillValue="100"/></s></distant_skilllist></data>',
    );
    process.env.QQHELPER_XML = location;
    const mine = {
      ecode: 0,
      miner: [
        {
          id: 1,
          star: 1,
          pk: 2,
          rate: 3,
          power: 8,
          v: 10,
          max_load: 20,
          useEquip: [],
          skill_list: [{ skillId: 4, lv: 1 }],
        },
      ],
      equipList: [{ idx: 1, id: 601, star: 0, lv: 1, jiejinglv: 1, jiejingvalue: [] }],
      supportlv: [],
    };
    const f = fixture([mine, mine, mine, mine]);
    for (const [type, time] of [
      ['0', 57],
      ['1', 82],
      ['0', 82],
    ]) {
      const res = await f.panel('calculationTime', { type, miners: '1', gear: '1' });
      assert.equal(res.uin, '91');
      const [miner, team, total] = res.teamList;
      assert.deepEqual([miner.name, miner.v, miner.max_load, miner.skill_0], ['样本矿工', 13, 25, '效率1级']);
      assert.equal(team.skill_0, '一级[' + time + ']分钟');
      assert.equal(total.skill_0, '一级[' + time * 3 + ']分钟');
    }
    const res = await f.panel('calculationTime', { type: '3', miners: '999' });
    assert.equal(res.teamList[0].name, '样本矿工');
    assert.ok(res.teamList.some((r) => r.team === '装备'));
    assert.ok(f.calls.every(([p, r]) => p === 'cgi_ios_mine' && r.act === 'index'));
    // 穿戴索引用 value - 1，候选装备用 idx。重复选回原装备应该抵消，而非叠加。
    const worn = structuredClone(mine);
    worn.miner[0].useEquip = [{ value: 2 }];
    const swap = fixture([worn, worn]);
    const stripped = await swap.panel('calculationTime', {type:'0', miners:'1', gear:''});
    const restored = await swap.panel('calculationTime', {type:'0', miners:'1', gear:'1'});
    assert.deepEqual([stripped.teamList[0].max_load, stripped.teamList[0].v], [15, 8]);
    assert.deepEqual([restored.teamList[0].max_load, restored.teamList[0].v], [20, 11]);

    // 位置 5、6、7 分别取三组支援等级；女王、负重与女巫效果按原包顺序处理。
    const skills = [[1020,3], [1016,500], [1032,5]];
    const miners = Array.from({length:7}, (_,index) => ({
      ...mine.miner[0], id:index + 1, skill_list:index < 4 ? [] : [{skillId:skills[index-4][0],lv:1}],
    }));
    writeFileSync(join(location,'config_addon_m.xml'),
      '<data><mineCfg><minerlist>'+miners.map(m=>`<m id="${m.id}" name="矿工${m.id}"/>`).join('')+'</minerlist></mineCfg></data>');
    writeFileSync(join(location,'config_cooperative.xml'), '<data><distant_skilllist>'+
      skills.map(([id,value])=>`<s specSkillId="${id}" skillName="技能${id}"><skillNumList skillLv="1" skillValue="${value}"/></s>`).join('')+
      '</distant_skilllist></data>');
    const seven = fixture([{...mine,miner:miners,supportlv:[{lv4:1},{lv4:3},{lv4:5}]}]);
    const sevenRows = (await seven.panel('calculationTime',{type:'0',miners:'1,2,3,4,5,6,7'})).teamList;
    assert.deepEqual(Array.from(sevenRows.slice(4,7), r=>[r.max_load,r.v,r.pk]),[[6,2,0],[18,6,0],[20,10,0]]);
    assert.deepEqual([sevenRows[7].max_load,sevenRows[7].v,sevenRows[7].skill_0,sevenRows[8].skill_0],
      [124,58,'一级[43]分钟','一级[129]分钟']);
    rmSync(join(location,'config_addon_m.xml'));
    await assert.rejects(fixture([mine]).panel('calculationTime',{type:'3'}),/config_addon_m\.xml/);
  } finally {
    if (old === undefined) delete process.env.QQHELPER_XML;
    else process.env.QQHELPER_XML = old;
    rmSync(location, { recursive: true, force: true });
  }
});
