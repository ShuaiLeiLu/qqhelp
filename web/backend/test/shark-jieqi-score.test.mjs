import assert from 'node:assert/strict';
import test from 'node:test';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { runJieqiScore } from '../src/shark/jieqiScore.ts';

const monday = new Date(2030, 0, 7, 13);
const ids = [6101, 6102, 6103, 6104];
const series = (counts) => ids.map((id, index) => ({ id, count: counts[index] }));
const order = (needId, needNum, { special = 0, sun = 12, score = 2, abandon = false } = {}) => ({
  needId, needNum, special, abandon, rewards: [{ num: sun }, { num: score }],
});

function fixture({ rule, seed, local = monday, vip = false, rows = [], read, write, onSnapshot }) {
  const calls = [];
  const delays = [];
  const notices = [];
  return { calls, delays, notices, run: () => runJieqiScore({
    rule, localTime: () => local, isVip: () => vip, onSnapshot,
    async read(act, fields) { calls.push({ read: act, ...fields }); return act === 9 ? seed : read?.(act, fields); },
    async write(act, fields) { calls.push({ write: act, ...fields }); return write?.(act, fields); },
    async readCrops() { calls.push({ read: 'crops' }); return rows; },
    async delay(ms) { delays.push(ms); },
    onAction(message) { notices.push(message); },
  }) };
}

test('方案 B 以后命中的周为准，按周一规则弃单和交单，交单按回包同槽需求扣减', async () => {
  const tasks = [
    order(6103, 1, { abandon: true }), order(6101, 1, { special: 1 }), order(6101, 1, { sun: 10 }),
    order(6104, 2), order(6101, 20, { special: 2 }), order(6101, 21), order(6103, 6),
  ];
  let finished = 0;
  let score = 100;
  let reads = 0;
  const snapshot = () => ({ tasks: structuredClone(tasks), finishcount: finished, specialcount: 5, score });
  const { run, calls, delays, notices } = fixture({
    rule: { jq_plan: 'b', jq_week_scores: [0, 0, 0, 0], jq_task_limit: 0, jq_plan_b: {
      jq_week_scores: [200, 300, 500, 1000], jq_task_limit: 30,
      jq_special_set: ['', '', '', '1-7=1-3|1=2，3'], jq_normal_set: ['', '', '', '1-7=光：12,分:2'],
      jq_giveup_time: ['', '', '', '1=14'], jq_order_limit: ['', '', '', '1=2'],
    } },
    seed: { seedList: series([1, 2, 3, 4]), score },
    rows: [{ cId: 6101, amount: 40 }, { cId: 6103, amount: 10 }],
    read(act) { if (act === 1 && ++reads > 2) return snapshot(); },
    write(act, { task }) {
      if (act === 2) { finished++; score += 100; }
      tasks[task - 1] = order(6102, 1, { abandon: true });
      return snapshot();
    },
  });
  assert.match(await run(), /方案 B · 第 4 周 · 积分 300\/1000/);
  assert.deepEqual(calls, [{ read: 9 }, { read: 1, type: '1' }, { read: 1, type: '1' }, { read: 1, type: '1' }, { read: 'crops' },
    { write: 3, task: 2 }, { write: 3, task: 3 }, { write: 2, task: 5 }, { write: 2, task: 6 }]);
  assert.deepEqual(delays, Array(6).fill(2000));
  assert.equal(notices.length, 4);
});

test('完整原控分循环对跑换单、消失的槽位、成功空首页及三次明确拒绝', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const names = ['runJieqiScore','jqActiveSrc','jqTodayConf','jqQuery','jqRefresh','jqParseTasks','jqCrops',
    'jqSubmit','jqParseDayMap','jqParseTypeSet','jqParseNormalSig'];
  const source = readFunctions(bytes).rows.filter(row => names.includes(row.name)).map(row => row.source).join('\n');
  const rule = {jq_score_enable:true,jq_week_scores:[100],jq_task_limit:5,jq_special:2};
  const seed = {seedList:series([4,2,2,2])};
  for (const initial of [{tasks:[order(6101,8,{special:2})]}, {}, undefined]) {
    for (const next of [{tasks:[order(6102,3,{special:2})]}, {tasks:[]}]) {
      const jq = {}, trace = [], waits = [];
      const rows = [{cId:6101,amount:10}];
      await runInNewContext(source + '\nrunJieqiScore()', {jq, jqRunning:false, player:{rule},
        jqSnapshot(){}, jqVipOrderMax:()=>12, jqClaimRewards(){}, jqExchangeLoop(){}, addTimeLog(){},
        delay:s=>waits.push(1000*s), ncApi:{ getUserCrop:()=>rows, seedhb(act) {
          trace.push(act);
          const page = act===9 ? seed : act===1 ? initial : next;
          return page ? {ecode:0,...page} : {ecode:-1};
        }}});
      let snapshot;
      const actual = fixture({rule,seed,rows,read:()=>initial,write:()=>next,onSnapshot:s=>{snapshot=s;}});
      await actual.run();
      assert.deepEqual(actual.calls.map(c=>c.read??c.write).filter(Number.isInteger),trace);
      assert.deepEqual(actual.delays,waits);
      if (initial) assert.deepEqual(snapshot.crops.map(c=>c.amount),Array.from(jq.nowcrops));
    }
  }
});

test('方案 C 普通订单先让特殊单，VIP 上限、溢值和库存分界分别判断', async () => {
  const use = async ({ vip = false, need = 21, have = 21, others = 0, specialCount = 12, giveUpTime } = {}) => {
    const { run, calls } = fixture({ vip, rule: { jq_plan: 'c', jq_plan_c: {
      jq_week_scores: [8000], jq_task_limit: 30, jq_exceed: 2, jq_threshold: 100,
      jq_giveup_time: giveUpTime,
    } }, seed: { seedList: series([9, 1, 2, 3]), score: 0 }, rows: [{ cId: 6101, amount: have }, { cId: 6102, amount: others }],
    read: () => ({ tasks: [order(6101, need)], specialcount: specialCount, finishcount: 1 }),
    write: () => ({ tasks: [], score: 2, finishcount: 2 }),
    });
    await run();
    return calls.filter((call) => call.write !== undefined);
  };
  assert.deepEqual(await use(), [{ write: 2, task: 1 }]);
  assert.deepEqual(await use({ vip: true }), [{ write: 3, task: 1 }]);
  assert.deepEqual(await use({ vip: true, specialCount: 15 }), [{ write: 2, task: 1 }]);
  assert.deepEqual(await use({ need: 25, have: 40 }), [{ write: 3, task: 1 }]);
  assert.deepEqual(await use({ have: 20, others: 100 }), [{ write: 3, task: 1 }]);
  assert.deepEqual(await use({ have: 20, others: 99 }), []);
  assert.deepEqual(await use({ have: 20, others: 99, giveUpTime: ['1=13'] }), [{ write: 3, task: 1 }]);
});

test('四个领奖时段与缺配置对跑原包：门槛、已领位、拒领续查、奖励说明和等待时间', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['jqQuery','jqClaimRewards'].map(name => functions.find(row => row.name === name).source).join('\n');
  for (const [schedule, day, hour, minute] of [
    ['10/10', 8, 0, 0], ['3/0', 9, 0, 0], ['3/20', 9, 19, 59], ['3/20', 9, 20, 0],
    ['3/20', 10, 20, 0], ['8/0', 9, 20, 0], [undefined, 9, 20, 0],
  ]) {
    const local = new Date(2030,0,day,hour,minute);
    const rule = {jq_reward_time:schedule};
    const seed = {seedList:[], score:5000, score_gift_ex:'0101'};
    const reward = id => id === '4' ? undefined : id === '2' ? {itemTip:'种子×2'} : {};
    const ids = [], logs = [], delays = [];
    await runInNewContext(source + '\n(async()=>{await jqQuery(); await jqClaimRewards();})()', {
      player:{rule},jq:{},JQ_SCORE_TIERS:[200,600,1000,1500,2500,5000,8000],
      Date:class extends Date { constructor() { super(local.getTime()); } },
      addTimeLog:text => logs.push(text), delay:seconds => delays.push(seconds*1000),
      ncApi:{seedhb(act,fields) {
        if (act === 9) return {ecode:0,...seed};
        assert.equal(act,18); ids.push(fields.id);
        const result = reward(fields.id);
        return result ? {ecode:0,...result} : {ecode:-1};
      }},
    });
    const copy = fixture({rule,seed,local,read:() => ({tasks:[]}),write:(act,fields) => reward(fields.id)});
    await copy.run();
    assert.deepEqual(copy.calls.filter(c => c.write === 18).map(c => c.id),ids);
    assert.deepEqual(copy.notices,logs);
    assert.deepEqual(copy.delays,delays);
  }
});

test('目标为零时按星期小时领取实际未领积分档，并按优先级和剩余阳光兑换', async () => {
  const rule = { jq_plan: 'a', jq_week_scores: [0, 0, 0, 0], jq_reward_time: '3/20', jq_exchange_time: '3/20', jq_exchange: [12, 13] };
  const seed = { seedList: series([1, 2, 3, 4]), score: 5000, score_gift_ex: 101 };
  const stock = [{ cId: 6101, amount: 100 }];
  const read = (act) => act === 1 ? { tasks: [order(6101, 1)] } : { sun: 11, itemList: [
    { itemId: 13, price: 4, buyTimes: 6 }, { itemId: 12, price: 2, buyTimes: 8 },
  ] };
  let balance = 11;
  const options = { rule, seed, rows: stock, read, write: (act, fields) => {
    if (act !== 5) return {};
    balance -= fields.id === 12 ? 2 : 4;
    return {sun:balance};
  } };
  const early = fixture({ ...options, local: new Date(2030, 0, 9, 19, 59) });
  await early.run();
  assert.deepEqual(early.calls, [{ read: 9 }, { read: 1, type: '1' }, { read: 'crops' }]);
  const ready = fixture({ ...options, local: new Date(2030, 0, 9, 20) });
  await ready.run();
  assert.deepEqual(ready.calls, [{ read: 9 }, { read: 1, type: '1' }, { read: 'crops' },
    ...['2', '4', '5', '6'].map((id) => ({ write: 18, id })), { read: 4, type: '2' },
    ...[12, 13, 13].map((id) => ({ write: 5, type: '2', id }))]);
});

test('有周目标但日限量为零时提前结束，其他情况下阳光兑换拒绝后只回读一次', async () => {
  const seed = { seedList: series([9, 1, 2, 3]), score: 5000 };
  const disabled = fixture({ rule: { jq_week_scores: [8000], jq_task_limit: 0, jq_reward_time: '10/0', jq_exchange: [13] }, seed });
  assert.match(await disabled.run(), /今日订单上限为 0/);
  assert.deepEqual(disabled.calls, [{ read: 9 }]);

  const blocked = fixture({ rule: { jq_exchange: [13] }, seed,
    read: (act) => act === 1 ? { tasks: [] } : { sun: 20, itemList: [{ itemId: 13, price: 5, buyTimes: 1 }] },
    write: () => undefined,
  });
  await blocked.run();
  assert.deepEqual(blocked.calls.slice(-3), [{ read: 4, type: '2' }, { write: 5, type: '2', id: 13 }, { read: 4, type: '2' }]);
});

test('兑换被拒后按原函数回读全部商品，保留重号、顺序及编号类型', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['jqShop','jqExchange','jqExchangeLoop'].map(name => functions.find(row => row.name === name).source).join('\n');
  const rule = {jq_exchange:[12,13], jq_exchange_time:'10/0'};
  for (const refreshed of [true,false]) {
    const inventories = [
      {sun:30,itemList:[{itemId:'12',price:1,buyTimes:0},{itemId:13,price:5,buyTimes:2}]},
      refreshed ? {sun:19,itemList:[{itemId:2,price:7,buyTimes:1},{itemId:13,price:5,buyTimes:9},{itemId:13,price:6,buyTimes:4}]} : undefined,
    ];
    const jq = {}, calls = [];
    let reads = 0;
    await runInNewContext(source + '\njqExchangeLoop()', {
      player:{rule}, jq, ncApi:{seedhb(act,fields) {
        calls.push([act,fields.id]);
        if (act === 5) return {ecode:-1};
        const page = inventories[reads++];
        return page && {ecode:0,...page};
      }},
    });
    let index = 0, snapshot;
    const local = fixture({rule,seed:{seedList:[]},onSnapshot:value => {snapshot = value;},
      read: act => act === 4 ? inventories[index++] : {tasks:[]}, write: () => undefined});
    await local.run();
    assert.deepEqual(local.calls.filter(c => c.read === 4 || c.write === 5).map(c => [c.read ?? c.write,c.id]),calls);
    assert.equal(snapshot.sun,jq.sun);
    assert.deepEqual(snapshot.shop,Array.from(jq.shopIds,(id,i) => ({id,price:jq.shopPrice[i],bought:jq.shopBuyTimes[i]})));
  }
});

test('确认兑换后对跑缺余额、null、零及数字字符串的余额与请求数', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['jqShop','jqExchange','jqExchangeLoop'].map(name => functions.find(row => row.name === name).source).join('\n');
  const rule = {jq_exchange:[13],jq_exchange_time:'10/0'};
  for (const [reply,buyTimes] of [[{},6],[{sun:null},6],[{sun:0},6],[{sun:'4'},6],[{sun:'5'},6],
    [{sun:'5'},'0'],[{sun:'5'},'2']]) {
    const initial = {sun:5,itemList:[{itemId:13,price:5,buyTimes}]};
    const jq = {}, original = [];
    await runInNewContext(source + '\njqExchangeLoop()', {
      player:{rule},jq,JQ_SHOP_NAMES:[],addTimeLog(){},delay:async () => {},
      ncApi:{seedhb(act,fields) {
        if (act === 4) return {ecode:0,...initial};
        original.push(fields.id);
        return {ecode:0,...reply};
      }},
    });
    let snapshot;
    const local = fixture({rule,seed:{seedList:[]},read:act => act === 4 ? initial : {tasks:[]},
      write:() => reply,onSnapshot:value => {snapshot=value;}});
    await local.run();
    assert.deepEqual(local.calls.filter(c => c.write === 5).map(c => c.id),original);
    assert.deepEqual([snapshot.sun,snapshot.shop[0].bought],[jq.sun,jq.shopBuyTimes[0]]);
  }
});

test('写入确认但缺少新订单列表时，已提交记账后当轮停止重复订单操作', async () => {
  const { run, calls, notices } = fixture({ rule: { jq_week_scores: [8000], jq_task_limit: 5, jq_special: 2 },
    seed: { seedList: series([9, 1, 2, 3]), score: 0 }, rows: [{ cId: 6101, amount: 100 }],
    read: () => ({ tasks: [order(6101, 1, { special: 2 })], finishcount: 0, specialcount: 1 }), write: () => ({ score: 2 }),
  });
  assert.match(await run(), /订单回包缺少完整列表/);
  assert.deepEqual(calls.filter(({ write }) => write), [{ write: 2, task: 1 }]);
  assert.equal(notices.length, 1);
});

test('方案 A 的 8 种特殊订单选项依原包枚举对三种奖励逐项交单或弃单', async () => {
  const choices = [[], [1], [2], [3], [1, 2], [1, 3], [2, 3], [1, 2, 3]];
  for (const [choice, types] of choices.entries()) {
    for (const type of [1, 2, 3]) {
      const { run, calls } = fixture({ rule: { jq_week_scores: [100], jq_task_limit: 10, jq_special: choice },
        seed: { seedList: series([4, 2, 2, 2]), score: 0 }, rows: [{ cId: 6101, amount: 9 }],
        read: () => ({ tasks: [order(6101, 1, { special: type })] }),
        write: () => ({ tasks: [] }) });
      await run();
      assert.deepEqual(calls.filter(call => call.write), [{ write: types.includes(type) ? 2 : 3, task: 1 }], choice + '/' + type);
    }
  }
});

test('周方案按实际奖励类型匹配，全局选项兼容数字字符串，弃单标志遵循回包真值', async () => {
  const seed={seedList:series([4,2,2,2])};
  for (const [special,abandon,weekly,expected] of [
    ['2',0,true,3],[2,0,true,2],['2',0,false,2],[2,'0',false,undefined],
    [4,0,true,3],[4,0,false,undefined],
  ]) {
    const env=fixture({rule:{jq_week_scores:[100],jq_task_limit:10,jq_special:2,jq_special_set:weekly?['1-7=2']:[]},
      seed,rows:[{cId:6101,amount:10}],read:()=>({tasks:[order(6101,1,{special,abandon})]}),write:()=>({tasks:[]})});
    await env.run();
    assert.deepEqual(env.calls.filter(c=>c.write).map(c=>c.write),expected?[expected]:[]);
  }
});
