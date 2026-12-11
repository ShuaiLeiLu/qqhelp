import { FarmHelperWork } from '../src/shark/farmHelper/host.ts';
import assert from 'node:assert/strict';
import { test } from 'node:test';
import { runSharkPlugin } from '../src/shark/engine.ts';
import { NutrientTasks } from '../src/workers/modules/nutrientTasks.ts';

const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data }, raw: '', message: '完成' });
const progress = (taskid, compeleted_num) => ({ taskid, compeleted_num });
const query = ['nc', 'query', { act: 1067001 }];
const free = ['nc', 'exchange', { act: 1067003 }];
const claim = (type, id) => ['nc', 'exchange', { act: 1067002, id, type }];

function fixture(data, write = () => ok()) {
  const calls = [];
  const cgi = {
    callNC: async (...args) => { calls.push(args); return ok(data); },
    callNCOnce: async (...args) => { calls.push(args); return write(...args); },
    callShark: async (...args) => {
      calls.push(args);
      return args[1] === 'query' ? ok(data) : write(...args);
    },
  };
  const runner = new NutrientTasks();
  const run = (overrides = {}) => runner.run({
    cgi, tasks: true, free: true, active: () => true,
    now: () => Date.parse('2026-11-30T16:05:00Z') / 1000,
    onAction: () => {}, ...overrides,
  });
  return { cgi, calls, run };
}

test('桌面按实际任务读位图与进度，空表单先领每日免费营养液', async () => {
  const { calls, run } = fixture({
    ex_times: '0',
    draw_limit: ((1n << 63n) | (1n << 14n) | 1n).toString(),
    red_task_status: [progress(1, 1), progress(2, 1), progress(2, 2), progress(3, 0), progress(64, 1)],
    huang_task_status: [progress(1, 9), progress(2, 5), progress(3, 5), progress(5, 1), progress(6, 29), progress(9, 99)],
  });
  assert.deepEqual(await run(), { actions: 5, received: 3, bought: true });
  assert.deepEqual(calls, [
    ['NCNewLandHome', {}], ['NCNewLandBuy', {}],
    ['NCNewLandTask', { type: 1, id: 2 }],
    ['NCNewLandTask', { type: 2, id: 3 }],
    ['NCNewLandTask', { type: 2, id: 5 }],
  ]);
});

test('鲨鱼用原版黄位顺序和红色编号范围，任务结束后才领取免费营养液', async () => {
  const { calls, run } = fixture({
    ex_times: 0, draw_limit: String(1 << 16),
    red_task_status: [progress(9, 1), progress(10, 1)],
    huang_task_status: [progress(1, 10), progress(2, 5), progress(6, 30), progress(8, 15)],
  });
  assert.deepEqual(await run({ source: 'shark' }), { actions: 6, received: 4, bought: true });
  assert.deepEqual(calls, [query, claim(1, 9), claim(2, 1), claim(2, 6), claim(2, 8), free]);
  // Confirmation applies across both runners, while yellow task 2 follows the desktop bit layout.
  assert.deepEqual(await run(), { actions: 3, received: 2, bought: false });
  assert.deepEqual(calls.slice(6), [
    ['NCNewLandHome', {}], ['NCNewLandTask', { type: 1, id: 10 }], ['NCNewLandTask', { type: 2, id: 2 }],
  ]);
});

test('原版桌面免费领取隔五分钟才重试，独立于任务和鲨鱼开关', async () => {
  const rejected = { ok: false, data: { ecode: -2 }, raw: '', message: '暂时无法领取' };
  const { calls, run } = fixture({ ex_times: '0' }, () => rejected);
  await run({ tasks: false, free: false });
  await run({ active: () => false });
  assert.deepEqual(calls, []);
  const desktop = (ticks) => run({ tasks: false, monotonic: () => ticks });
  assert.equal((await desktop(0)).actions, 2);
  assert.equal((await desktop(299_999)).actions, 1);
  assert.equal((await desktop(300_000)).actions, 2);
  assert.equal((await run({ source: 'shark', tasks: false })).actions, 2);
  assert.equal((await run({ source: 'shark', tasks: false })).actions, 2);
});

test('同账号入口排队，已知领取跨入口去重，未知响应停止本轮', async () => {
  const unknown = { ok: false, data: null, raw: '', message: '提交响应丢失' };
  const { calls, run } = fixture({
    draw_limit: 0, red_task_status: [progress(1, 1), progress(2, 1), progress(3, 1)],
  }, (action, data, sharkData) => (sharkData ?? data).id === 2 ? unknown : ok());
  const [desktop, shark] = await Promise.all([run(), run({ source: 'shark' })]);
  assert.deepEqual(desktop, { actions: 3, received: 1, bought: false, stopped: unknown });
  assert.deepEqual(shark, { actions: 2, received: 0, bought: false, stopped: unknown });
  assert.deepEqual(calls, [
    ['NCNewLandHome', {}], ['NCNewLandTask', { type: 1, id: 1 }], ['NCNewLandTask', { type: 1, id: 2 }],
    query, claim(1, 2),
  ]);
  const nextDay = await run({ now: () => Date.parse('2026-12-01T16:00:00Z') / 1000 });
  assert.equal(nextDay.received, 1);
});

test('鲨鱼农场助手规则接入营养液执行器，背包授权失效时停下', async () => {
  const calls = [], options = [];
  let expired = false;
  const work = new FarmHelperWork();
  const host = {
    qq:'101',uid:'1',now:()=>1796846400,active:()=>true,vipLevel:()=>0,vipUntil:()=>0,crops:[],
    readCache:()=>({}),saveCache(){},log(){},delay:async()=>{},train:async()=>undefined,
    cgi:{ async callShark(_,path) {
      calls.push(path);
      if(path === 'cgi_farm_getuserseed') return expired ? {authExpired:true,message:'授权失效'} : {ok:true,data:[]};
      if(path === 'cgi_farm_index') return ok({user:{uinLogin:101},farmlandStatus:[]});
      if(path === 'cgi_farm_getusercrop') return ok({crop:[]});
      if(path === 'cgi_farm_get_virtualtools') return ok({virtualtool:[]});
      return ok({ l_seed_ex:1 });
    }},
  };
  const run = rule => runSharkPlugin('农场助手[毛巴马]@0.7.5', {garden_enable:false,...rule}, {
    runFarmHelperWork:(lane,r) => work.step(lane,r,{...host,nutrients:async()=>{
      options.push([r.farm_yingyangye_task,r.farm_yingyangye_freebuy]); return {actions:2};
    }},true), onAuthExpired(){},runFarmHelperVip:async()=>({ok:true,actions:0,summary:''}),
  });
  assert.equal((await run({farm_enable:false,farm_yingyangye_task:true})).actions,0);
  assert.deepEqual(calls,[]);
  assert.equal((await run({farm_yingyangye_task:true})).actions,10);
  assert.deepEqual(options,[[true,false]]);
  expired = true;
  assert.equal((await run({farm_yingyangye_freebuy:true})).authExpired,true);
  assert.equal(calls.at(-1),'cgi_farm_getuserseed');
  assert.deepEqual(options,[[true,false]]);
});
