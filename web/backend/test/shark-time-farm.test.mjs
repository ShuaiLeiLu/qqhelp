import assert from 'node:assert/strict';
import { mkdtempSync, readFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { setImmediate } from 'node:timers/promises';
import JSON5 from 'json5';
import { runInNewContext } from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { openDb } from '../src/db.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { SHARK_PLUGINS, sharkPluginById, sharkStats } from '../src/shark/catalog.ts';
import { resolveSharkConfig, runSharkPlugin } from '../src/shark/engine.ts';
import { EMPTY_SHARK_TIME_FARM_STATE, SHARK_TIME_FARM_TICK_MS, SharkTimeFarmRunner } from '../src/shark/timeFarm.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { DesktopTimeYard, sharkTimeYardTreasures } from '../src/workers/modules/timeYard.ts';

const at = (day, hour) => new Date(2030, 0, day, hour).getTime() / 1000;
const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data }, raw: '', message: 'ok' });
const timeHome = { farmlandstatus: [{ landid: 1, bitmap: 1, a: 6100, b: 2 }, { landid: 2, bitmap: 2, a: 6101, b: 2 }],
  userinfo: { level: 12, timemoney: 70, timeenergy: 100 } };

function fixture({ response, yard, clock = () => at(1, 13), delay = async () => {}, initial = EMPTY_SHARK_TIME_FARM_STATE, growth = () => undefined } = {}) {
  let state = structuredClone(initial);
  const calls = [];
  const notices = [];
  const homes = [];
  const runner = () => new SharkTimeFarmRunner({
    cgi: { async callShark(channel, path, body) {
      const call = { channel, path, ...body };
      calls.push(call);
      return await response?.(call) ?? (call.act === 'index' ? ok({ res: timeHome })
        : call.act === 1 && path === 'cgi_farm_seedhb' ? ok({ tasks: [] }) : ok());
    } },
    now: clock, delay,
    isFarmVip: () => false,
    cropGrowth: growth,
    owner: () => ({ qq: '91', uid: '80000000000000123' }),
    readState: () => structuredClone(state), saveState: (saved) => { state = structuredClone(saved); },
    onHome: (home) => homes.push(home), onAction: (notice) => notices.push(notice),
    async runYard(rule, force) {
      calls.push({ path: 'yard', force, choice: rule.yard_auto_claim_badge });
      if (yard) return yard(rule, force);
      return { ok: true, actions: 1, summary: '庭院完成' };
    },
  });
  return { runner, calls, notices, homes, read: () => state };
}

test('插件目录复现全部清单默认值，农时光的字符串和隐藏配置完整保留', () => {
  const manifests = new URL('../../../_shark/', import.meta.url);
  const keyCounts = { farm: 0, ranch: 0 };
  assert.equal(SHARK_PLUGINS.length, 25);
  for (const plugin of SHARK_PLUGINS) {
    const path = new URL(encodeURIComponent(plugin.dir) + '/shark.json5', manifests);
    const manifest = JSON5.parse(readFileSync(path, 'utf8'));
    const defaults = manifest['default-rule'] ?? {};
    assert.deepEqual(plugin.defaultRule, defaults, plugin.dir);
    assert.equal(plugin.restart, manifest.restart ?? '', plugin.dir);
    assert.equal(plugin.order, manifest.order ?? null, plugin.dir);
    const keys = plugin.modules.flatMap((module) => module.features.flatMap((feature) => feature.keys));
    keyCounts[plugin.domain] += keys.length;
    for (const [name, value] of Object.entries(defaults)) {
      const entries = keys.filter(({ key }) => key.replace(/^shark\.rule\./, '') === name);
      assert.ok(entries.length, `${plugin.dir} ${name}`);
      for (const entry of entries) assert.deepEqual(entry.def, value, `${plugin.dir} ${entry.key}`);
    }
  }
  const time = sharkPluginById('农•时光[番茄]@0.0.1');
  assert.equal(time.defaultRule.jq_plan_b.jq_normal_set[0], '1-7=光:12,分:2');
  assert.equal(time.defaultRule.time_auto_dig, false);
  assert.equal(time.defaultRule.time_scheme, '3');
  const stats = sharkStats();
  assert.deepEqual({ farm: stats.farm.keys, ranch: stats.ranch.keys }, keyCounts);
});

test('插件执行入口对新账号默认关停，已有缺字段的规则按原版兼容，显式值优先', async () => {
  const { id } = sharkPluginById('农•时光[番茄]@0.0.1');
  const worker = fixture();
  const run = (rule) => runSharkPlugin(id, rule, {
    uId: '80000000000000123', qq: '91', runTimeFarm: (options) => worker.runner().run(options),
    onAuthExpired: assert.fail, log() {}, noteAction() {},
  });
  const fresh = resolveSharkConfig()[id];
  assert.equal(fresh.enabled, false);
  assert.equal(fresh.rule.enable_time, false);
  assert.equal(resolveSharkConfig({ [id]: { enabled: false, rule: {} } })[id].rule.enable_time, false);
  assert.match((await run(fresh.rule)).summary, /时光模块已关闭/);
  assert.deepEqual(worker.calls, []);

  const legacy = resolveSharkConfig({ [id]: { enabled: true, rule: { auto_buy_time_seed: false, time_auto_dig: true } } })[id];
  assert.equal(legacy.rule.enable_time, true);
  assert.equal(legacy.rule.time_auto_dig, true);
  assert.equal(legacy.rule.getJieQiSeed, true);
  assert.equal((await run(legacy.rule)).ok, true);
  assert.equal(worker.calls[0].act, 'getUserSeed');
  assert.ok(worker.calls.every(({ act }) => act !== 2280001));

  worker.calls.length = 0;
  const disabled = resolveSharkConfig({ [id]: { enabled: true, rule: { enable_time: false } } })[id];
  assert.match((await run(disabled.rule)).summary, /时光模块已关闭/);
  assert.deepEqual(worker.calls, []);
});

test('直接入口按原版顺序读背包、补货、领取或补买节气种、售稻、问答、扩地、庭院和任务奖励', async () => {
  let seasonalClaimed = false;
  const { runner, calls, notices, homes } = fixture({ response: ({ act, path }) => {
    if (act === 2280001) return ok({ shop: [{ id: 7, itemid: 6085, limitmax: 3, curnum: 1, costnum: 20 }] });
    if (act === 2280002) return ok({ pkg: [{ id: 6085, num: 2 }] });
    if (act === 9) return ok({ l_seed_ex: seasonalClaimed ? 1 : 0 });
    if (act === 10) { seasonalClaimed = true; return ok(); }
    if (act === 11) return ok({ seedList: [{ id: 6001, itemId: 73, buyTimes: 1, buyTimesLimit: 3, price: 4 },
      { id: 6002, itemId: 74, buyTimes: 0, buyTimesLimit: 3, price: 3 }] });
    if (path === 'cgi_farm_qzuan_query') return ok({ balance: 11 });
    if (path === 'cgi_farm_getusercrop') return ok({ crop: [{ cId: 6085, amount: 9, isLock: 0 }] });
    if (act === 2268001) return ok({ qinfo: { option1: '甲', option2: '乙' } });
    if (act === 2268002) return ok({ result: 0 });
    if (act === 'newlandcond') return ok({ res: { level: 12, timemoney: 15, timeenergy: 6 } });
    if (act === 'landupcond') return ok({ landupconds: [{ target: 2, needlv: 12, needtimemoney: 10, needenergy: 7 },
      { target: 4, needlv: 12, needtimemoney: 10, needenergy: 7 }] });
    if (act === 'querytask') return ok({ res: { tasks: [{ id: 41, status: 2 }, { id: 42, status: 1 }, { id: 41, status: 2 }] } });
  } });
  const result = await runner().run({ auto_buy_time_seed: true, getJieQiSeed: true, purchaseJieQi: true,
    purchaseJieQiNums: [4, 2], version: 'fixture', auto_sell_rice: true, auto_answer_npc: true,
    auto_reclaim_land: true, auto_upgrade_land: true, auto_claim_task: true, yard_auto_claim_badge: false }, true);
  assert.equal(result.ok, true);
  assert.deepEqual(calls.map(({ path, act }) => act ?? path), [
    'getUserSeed', 'index', 2280001, 2280002, 9, 10, 9, 11, 'cgi_farm_qzuan_query', 12, 'cgi_farm_getusercrop', 'sell',
    2268001, 2268002, 'newlandcond', 'newland', 'landupcond', 'landup', 'landup', 'index', 'yard', 'index', 'index', 'querytask', 'gettaskaward', 'gettaskaward',
  ]);
  assert.deepEqual(calls[0], { channel: 'ncf', path: 'cgi_farm_getuserseed', act: 'getUserSeed', mod: 'repertory' });
  assert.deepEqual(calls[3], { channel: 'nc', path: 'exchange', act: 2280002, shopid: 1, buyid: 7, buycount: 2 });
  assert.deepEqual(calls.find(({ act }) => act === 12), { channel: 'nc', path: 'cgi_farm_seedhb', act: 12,
    uinY: '91', uIdx: '80000000000000123', version: 'fixture', platform: 14, id: 73, num: 2 });
  assert.deepEqual(calls.find(({ act }) => act === 'sell'), { channel: 'nc', path: 'cgi_farm_time_space', act: 'sell', cropid: 6085, num: 9, type: 1 });
  assert.deepEqual(calls.filter(({ act }) => act === 'landup').map(({ target }) => target), [2, 4]);
  assert.equal(calls.at(-1).taskid, 41);
  assert.equal(homes.length, 4);
  assert.equal(result.actions, notices.length + 1);
});

test('扩地与升级按原函数区分无条件表及省略单项资源，按首页银币连续比较', async () => {
  const bytes=readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const src=readFunctions(bytes).rows.filter(row=>['autoReclaimLand','autoUpgradeLand'].includes(row.name)).map(row=>row.source).join('\n');
  const rule={auto_reclaim_land:true,auto_upgrade_land:true};
  const lands=[{landid:4,bitmap:2},{landid:2,bitmap:1}];
  for(const [cash,reclaim,quotes] of [
    [10,{},[{target:2,needtimemoney:6},{target:4,needtimemoney:5}]],
    [11,{timeenergy:1},[{target:2,needtimemoney:6},{target:4,needtimemoney:5}]],
    [0,undefined,[{target:2,needlv:1},{target:4}]],
  ]) {
    const user={timemoney:cash};
    const original=[], actual=[];
    await runInNewContext(src+'\n(async()=>{await autoReclaimLand(user);await autoUpgradeLand(lands,user);})()',{
      player:{rule},user:{...user},lands,addTimeLog(){},delay:s=>original.push(1000*s),
      ncApi:{timeSpaceNewlandCond:()=>({res:reclaim}),timeSpaceLandupCond:()=>({landupconds:quotes}),
        timeSpaceNewland(){original.push('newland');return {ecode:0};},
        timeSpaceLandup(target){original.push(target);return {ecode:0};}},
    });
    const env=fixture({delay:async ms=>{actual.push(ms);},response:({act,target})=>{
      if(act==='index') return ok({res:{userinfo:user,farmlandstatus:lands}});
      if(act==='newlandcond') return ok({res:reclaim});
      if(act==='landupcond') return ok({landupconds:quotes});
      if(act==='newland'||act==='landup') actual.push(target??act);
    }});
    await env.runner().run(rule);
    assert.deepEqual(actual,original);
  }
});

test('显式关闭时光在所有读写之前返回，启用后的并发入口共享执行结果', async () => {
  let release;
  const gate = new Promise((resolve) => { release = resolve; });
  const { runner, calls } = fixture({ response: ({ act }) => act === 'getUserSeed' ? gate : undefined });
  const worker = runner();
  assert.deepEqual(await worker.run({ enable_time: false, auto_buy_time_seed: true }), { ok: true, actions: 0, summary: '时光模块已关闭' });
  assert.deepEqual(calls, []);
  const first = worker.run({});
  const second = worker.run({});
  assert.equal(calls.length, 1);
  release(ok());
  const results = await Promise.all([first, second]);
  assert.equal(results[0], results[1]);
  assert.deepEqual(calls.map(({ path, act }) => act ?? path), ['getUserSeed', 'index', 'yard', 'index', 9, 'index']);
});

test('每日补货部分成交按实收记账，该行成功即不因缺额重开每日轮次', async () => {
  let purchased = 0;
  const { runner, calls, read } = fixture({ response: ({ act, buycount }) => {
    if (act === 2280001) return ok({ shop: [{ id: 11, itemid: 6010, curnum: purchased, limitmax: 3, costnum: 10 }] });
    if (act === 2280002) {
      const actual = purchased === 0 ? 1 : buycount;
      purchased += actual;
      return ok({ pkg: [{ id: 6010, num: actual }] });
    }
  } });
  await runner().run({ auto_buy_time_seed: true });
  assert.equal(read().shopDay, '2030-01-01');
  await runner().run({ auto_buy_time_seed: true });
  assert.equal(read().shopDay, '2030-01-01');
  await runner().run({ auto_buy_time_seed: true });
  assert.deepEqual(calls.filter(({ act }) => act === 2280002).map(({ buyid, buycount }) => [buyid, buycount]), [[11, 3]]);
  assert.equal(purchased,1);
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const src = readFunctions(bytes).rows.find(row => row.name === 'stockUpTimeSeeds').source;
  const seedList = [];
  const original = await runInNewContext(src+'\nstockUpTimeSeeds(70,999)', {seedList, timeStoreSeedIds:null, addTimeLog(){},
    ncApi:{timeStoreQuery:()=>({shop:[{id:11,itemid:6010,curnum:0,limitmax:3,costnum:10}]}),
      buyTimeSeed:()=>({ecode:0,pkg:[{id:6010,num:1}]})}});
  assert.deepEqual([original.allOk, original.bought, seedList[0].amount],[true,purchased,purchased]);
});

test('按账号记住已试问答选项和每日售稻，写入未确认时停止当轮', async () => {
  let now = at(1, 11);
  const { runner, calls, read } = fixture({ clock: () => now, response: ({ path, act, opt }) => {
    if (path === 'cgi_farm_getusercrop') return ok({ crop: [{ cId: 6085, amount: 51 }] });
    if (act === 'sell') return { ok: true, data: {}, message: '未确认出售' };
    if (act === 2268001) return ok({ qinfo: { option1: '甲', option2: '乙' } });
    if (act === 2268002) return ok({ result: opt === 2 ? 1 : 0 });
  } });
  const rule = { auto_sell_rice: true, auto_answer_npc: true };
  assert.equal((await runner().run(rule)).ok, false);
  assert.equal(read().riceDay, '2030-01-01');
  assert.equal(calls.at(-1).act, 'sell');
  await runner().run(rule);
  assert.ok(calls.every((call) => call.act !== 2268001));
  now = at(1, 12);
  await runner().run(rule);
  await runner().run(rule);
  now = at(2, 12);
  await runner().run({ auto_answer_npc: true });
  assert.deepEqual(calls.filter(({ act }) => act === 2268002).map(({ opt }) => opt), [1, 2]);
  assert.equal(calls.filter(({ act }) => act === 'sell').length, 1);
  assert.deepEqual(read().quiz.tried, [1, 2]);
  assert.equal(read().quiz.correct, true);
});

test('任务轮尾的600秒、回拨、重复任务和逐笔成功等待与原函数一致', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const source = readFunctions(bytes).rows.find(row => row.name === 'autoClaimTaskReward').source;
  const page = {res:{tasks:[{id:1,status:'2'}, {id:2,status:2}, {id:1,status:2}, {id:3,status:1}]}};
  const outcome = id => id === 2 ? {ecode:-1,direction:'未完成'} : {ecode:0,pkg:[{name:'券',num:2}]};
  let now = at(1,13), first = true;
  const start = now;
  const expected = [], observed = [];
  const oracle = runInNewContext(source+'\nautoClaimTaskReward', {player:{rule:{auto_claim_task:true}},
    lastTaskClaimAt:0, time:{getTime:()=>now}, addTimeLog(){}, timeTaskName:String,
    delay:s=>expected.push(1000*s), ncApi:{
      timeSpaceQueryTask(){expected.push('query');return page;},
      timeSpaceTaskAward(id){expected.push(id);return outcome(id);},
    }});
  const env = fixture({clock:()=>now,delay:async ms=>{observed.push(ms);},response:({act,taskid})=>{
    if (first && act==='getUserSeed') {first=false;now+=120;}
    if (act==='querytask') {observed.push('query');return ok(page);}
    if (act==='gettaskaward') {observed.push(taskid);return ok(outcome(taskid));}
  }});
  const runner = env.runner();
  for (const offset of [0,719,720,10]) {
    now = start + offset;
    await runner.run({auto_claim_task:true});
    await oracle();
  }
  assert.deepEqual(observed,expected);
  assert.equal(observed.filter(x=>x==='query').length,2);
  assert.deepEqual(env.calls.filter(c=>c.path==='yard').map(c=>c.force),[true,true,true,true]);
  assert.ok(env.notices.every(text=>text.includes('券x2')));
});

test('常规插件轮次相距60秒仍各读一次庭院首页，关闭最后一项后停查', async () => {
  const worker=new DesktopTimeYard();
  let now=at(1,13);
  const homes=[];
  const env=fixture({clock:()=>now,yard:async (rule,force)=>{
    const stopped=await worker.run({now,force,desktop:false,catalog:{},treasureOptions:sharkTimeYardTreasures(rule),
      cgi:{async callShark(channel,path,body){
        assert.deepEqual([channel,path,body.act],['nc','cgi_farm_time_yard','index']);
        homes.push(now);return ok({booklist:[]});
      }},onAction:assert.fail});
    return {ok:!stopped,actions:0,summary:''};
  }});
  const runner=env.runner();
  const rule={yard_auto_claim_badge:false,yard_auto_claim_treasure_reward:false,yard_auto_sell_treasure:true};
  await runner.run(rule);
  now+=60;
  await runner.run(rule);
  await runner.run({...rule,yard_auto_sell_treasure:false});
  assert.deepEqual(homes,[now-60,now]);
});

test('庭院与控分普通异常均不截断农地，任务读异常仍采用正常下次唤醒', async () => {
  const now = at(1,13);
  const env = fixture({clock:()=>now,yard(){throw new Error('庭院样本');},response:({act})=>{
    if (act===9) throw new Error('控分样本');
    if (act==='querytask') throw new Error('任务样本');
    if (act==='index') return ok({res:{farmlandstatus:[{landid:1,a:6085,b:6}]}});
  }});
  const runner=env.runner();
  const result=await runner.run({jq_score_enable:true,auto_claim_task:true,time_interval:15});
  assert.equal(result.ok,false); // 第二次 act 9 是农地引擎自身的节气查询，整轮失败
  assert.equal(result.nextWakeAt,now+300);
  assert.equal(env.calls.filter(c=>c.act==='harvest').length,1);
  assert.match(result.summary,/庭院样本.*控分样本/);

  const tasks=fixture({clock:()=>now,response:({act})=>{
    if(act==='querytask') throw new Error('任务样本');
  }});
  const recovered=await tasks.runner().run({auto_claim_task:true,time_interval:15});
  assert.equal(recovered.ok,true);
  assert.match(recovered.summary,/任务样本/);
  assert.equal(recovered.nextWakeAt,now+900);
});

test('农地各阶段异常后的动作顺序、五项引擎计数与唤醒对跑原整轮函数', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const source = readFunctions(bytes).rows.find(row => row.name === 'runTimeEngine').source;
  const now = at(1,13);
  const lands = [6,6,6,7,7,0,0,1,1].map((b,i) => ({landid:i+1,b,a:b ? 6001 : 0,s:1,q:now-50}));
  const bag = [{cId:6085,amount:10},{tId:1,amount:5}];
  const home = {res:{farmlandstatus:lands}};
  const noop = () => {};
  const action = (trace, verb, id) => {
    trace.push([verb,id]);
    if ([1,'4,5',6,8].includes(id)) throw new Error(verb + '样本');
    return id !== 2;
  };
  for (const autoRipen of [false,true]) {
    const rule = {time_fertilizeMode:'time',time_fertilizeToolId:1,time_default_seed:6085,
      time_auto_ripen:autoRipen,time_ripen_tool:30,auto_claim_task:true};
    const engine = {}, expected = [], actual = [];
    await runInNewContext(source + '\nrunTimeEngine()', {
      player:{rule}, pluginStatus:{time:{engine}}, logger:{log:noop,error:noop}, time:{getTime:()=>now,getString:String},
      addTimeLog:noop, bumpTime:key=>{engine.counts[key]++;}, timeFertReduceByLand:new Map(), jieqiBuyChecked:true,
      dailyClaimJieQi:noop, autoSellRice:noop, autoAnswerNpc:noop, autoReclaimLand:noop, autoUpgradeLand:noop,
      runTimeYard:noop, runJieqiScore:noop, cacheGet:key=>key==='jieQiInfo'?{}:undefined,
      backpack:()=>bag, ncApi:{timeSpaceIndex:()=>home}, roundPlannedReset:noop,
      timeHarvest:id=>action(expected,'harvest',id), timeDigBatch:items=>action(expected,'dig',items.map(i=>i.landid).join(',')),
      timeSeedID:()=>({id:6085}), timePlant:id=>action(expected,'plant',id),
      timeFertilizeGrow:land=>action(expected,'fertilize',land.landid), secondsRipeTime:noop,
      autoClaimTaskReward:()=>expected.push(['querytask',undefined]),
      computeTimeNextWakeAt:()=>{if(autoRipen) return now+300;throw new Error('唤醒样本');},
    });
    const env=fixture({clock:()=>now, growth:id=>{
      if(id===6085) throw new Error('唤醒样本');
      return [1000,3000,2e9];
    },response:({act,landid})=>{
      if(act==='getUserSeed') return ok({res:bag});
      if(act==='index') return ok(home);
      if(['harvest','dig','plant','fertilize','querytask'].includes(act)) {
        return ok(action(actual,act,landid)?{}:{ecode:-1,direction:'已收获'});
      }
    }});
    const runner=env.runner();
    const result=await runner.run(rule);
    assert.deepEqual(actual,expected);
    assert.equal(result.ok,engine.ok);
    assert.equal(result.nextWakeAt,engine.nextWakeAt);
    assert.deepEqual(runner.snapshot().counts,{...engine.counts});
    assert.equal(engine.counts.errors,4);
    assert.equal(engine.counts.ripened,autoRipen?1:0);
    assert.ok(runner.snapshot().logs.some(entry=>entry.text.includes('已收获')));
  }
});

test('NPC 选项不连续时依最高序号选择，空题当日结束，拒答保留下轮机会', async () => {
  for (const [qinfo, picks] of [[{},[]],[{option3:'丙'},[1,1]]]) {
    let attempts = 0;
    const env = fixture({response:({act})=>{
      if (act===2268001) return ok({qinfo});
      if (act===2268002) return ok(++attempts===1 ? {ecode:-1} : {result:1});
    }});
    const runner = env.runner();
    for(let n=0;n<3;n++) await runner.run({auto_answer_npc:true});
    assert.deepEqual(env.calls.filter(c=>c.act===2268002).map(c=>c.opt),picks);
    assert.equal(env.calls.filter(c=>c.act===2268001).length, picks.length || 1);
    assert.equal(env.read().quizDay,'2030-01-01');
  }
});

test('节气领取后按重新查询的标记确认，背包读取遇授权失效时不进入后续阶段', async () => {
  const { runner, calls } = fixture({ response: ({ act }) => act === 'getUserSeed'
    ? { ok: false, authExpired: true, message: '过期' } : undefined });
  assert.equal((await runner().run({ getJieQiSeed: true })).authExpired, true);
  assert.deepEqual(calls.map(({ act }) => act), ['getUserSeed']);

  const unconfirmed = fixture({ response: ({ act }) => act === 9 ? ok({ l_seed_ex: 0 }) : undefined });
  await unconfirmed.runner().run({ getJieQiSeed: true });
  assert.deepEqual(unconfirmed.calls.filter(({ path }) => path === 'cgi_farm_seedhb').map(({ act }) => act), [9, 10, 9]);
  assert.deepEqual(unconfirmed.notices, []);
});

test('节气领取只接受数字零，当期信息留到次日再查', async () => {
  let now=at(1,13);
  const start=now;
  const env=fixture({clock:()=>now,response:({act})=>act===9
    ? ok({beginTime:start-86400,endTime:start+30,seedList:[],l_seed_ex:'0'}) : undefined});
  const runner=env.runner();
  for (const t of [start,start+31,at(2,0)]) {now=t;await runner.run({getJieQiSeed:true});}
  assert.deepEqual(env.calls.filter(c=>c.path==='cgi_farm_seedhb').map(c=>c.act),[9,9]);
});

test('收获后回读残茬，按实际地块提交逗号串，逐块补铲并发布最终空地', async () => {
  const lands = [
    { landid: '016', a: 6001, b: '6' }, { landid: 19, a: 6003, b: 6 },
    { landid: '022', a: 6002, b: 7 }, { landid: 24, a: 6004, b: 4 }, { landid: 26, a: 0, b: 6 },
  ];
  const { runner, calls, homes, notices } = fixture({ response: ({ act, landid }) => {
    if (act === 'index') return ok({ res: { farmlandstatus: structuredClone(lands) } });
    if (act === 'harvest' && landid === '016') { lands[0].b = 7; return ok(); }
    if (act === 'harvest' && landid === 19) return { ...ok(), data: { ecode: -7 } };
    if (act === 'dig' && landid === '016,022') {
      Object.assign(lands[0], { a: 0, b: 0 });
      lands[2].landid = '22';
      return ok();
    }
    if (act === 'dig' && landid === '22') { Object.assign(lands[2], { a: 0, b: 0 }); return ok(); }
  } });
  const result = await runner().run({ time_auto_dig: false, enable_time_plant: false });
  assert.equal(result.ok, true);
  assert.deepEqual(calls.map(({ path, act }) => act ?? path), ['getUserSeed', 'index', 'yard', 'harvest', 'harvest',
    'index', 9, 'dig', 'index', 'dig', 'index']);
  assert.deepEqual(calls.filter(({ act }) => act === 'harvest' || act === 'dig'), [
    { channel: 'nc', path: 'cgi_farm_time_space', act: 'harvest', landid: '016' },
    { channel: 'nc', path: 'cgi_farm_time_space', act: 'harvest', landid: 19 },
    { channel: 'nc', path: 'cgi_farm_time_space', act: 'dig', landid: '016,022' },
    { channel: 'nc', path: 'cgi_farm_time_space', act: 'dig', landid: '22' },
  ]);
  assert.equal(homes[1].res.farmlandstatus[0].b, 7);
  assert.deepEqual(homes.at(-1).res.farmlandstatus.map(({ a }) => a), [0, 6003, 0, 6004, 0]);
  assert.deepEqual(notices, ['收获时光土地 16', '批量铲除时光土地 1 块', '铲除时光土地 22']);
});

test('节气切换只铲除开关启用且被真实新旧列表证实已经过期的作物', async () => {
  let now = at(1, 13);
  const expires = at(2, 13);
  const lands = [{ landid: 11, a: 6101, b: 3 }, { landid: 20, a: 6102, b: 3 }, { landid: 30, a: 6099, b: 3 }];
  let seasonReadable = true;
  const { runner, calls, read } = fixture({ clock: () => now, response: ({ act }) => {
    if (act === 'index') return ok({ res: { farmlandstatus: lands } });
    if (act === 9 && !seasonReadable) return ok({ seedList: [{}] });
    if (act === 9 && now < expires) return ok({ beginTime: at(1, 0), endTime: expires, seedList: [{ id: 6101 }, { id: 6102 }] });
    if (act === 9) return ok({ beginTime: expires, endTime: at(7, 0), seedList: [{ id: 6102 }, { id: 6103 }] });
  } });
  await runner().run({});
  assert.deepEqual(read().lastSeason, { expiresAt: expires + (expires - at(1, 0)), ids: [6101, 6102] });
  now = at(3, 1);
  await runner().run({});
  seasonReadable = false;
  await runner().run({ time_auto_dig: true });
  seasonReadable = true;
  assert.deepEqual(calls.filter(({ act }) => act === 'dig'), []);
  await runner().run({ time_auto_dig: true });
  now = at(5, 0);
  await runner().run({ time_auto_dig: true });
  assert.deepEqual(calls.filter(({ act }) => act === 'dig').map(({ landid }) => landid), [11]);
});

test('收后读地缺列表沿用前序地块，批铲确认后缺列表不逐块补铲，写入不明则停止', async () => {
  const dead = [{ landid: 2, a: 6001, b: 7 }, { landid: 9, a: 6002, b: 7 }];
  let reads = 0;
  const missing = fixture({ response: ({ act }) => {
    if (act === 'index') return ++reads === 1 ? ok({ res: { farmlandstatus: dead } }) : ok({ res: {} });
  } });
  const recovered = missing.runner();
  assert.equal((await recovered.run({})).ok, true);
  assert.deepEqual(missing.calls.filter(c => c.act === 'dig').map(c => c.landid), ['2,9']);
  assert.equal(recovered.snapshot().counts.dug,2);
  assert.equal(missing.homes.length,1);

  const unconfirmed = fixture({ response: ({ act }) => {
    if (act === 'index') return ok({ res: { farmlandstatus: dead } });
    if (act === 'dig') return { ok: false, message: '批量请求结果不明' };
  } });
  assert.equal((await unconfirmed.runner().run({})).ok, false);
  assert.deepEqual(unconfirmed.calls.filter(({ act }) => act === 'dig').map(({ landid }) => landid), ['2,9']);
  assert.equal(unconfirmed.calls.at(-1).act, 'index');
});

test('同一轮收获并铲除已有土地后，按指定地段及方案预留补种并回读', async () => {
  const lands = [{ landid: 5, a: 6000, b: 6 }, { landid: 6, a: 0 }, { landid: 7, a: 0 }, { landid: 19, a: '0' }, { landid: 21, a: 0 }];
  const { runner, calls, homes } = fixture({ response: ({ act, landid, cropid }) => {
    if (act === 'getUserSeed') return ok({ repertory: [{ id: '6085', num: '2' }, { id: 30, num: 1 }, { id: 6105, num: 1 }] });
    if (act === 'index') return ok({ res: { farmlandstatus: structuredClone(lands) } });
    if (act === 9) return ok({ seedList: [{ id: 6105 }] });
    if (act === 'harvest') lands.find((land) => land.landid === landid).b = 7;
    if (act === 'dig') lands.find((land) => land.landid === landid).a = 0;
    if (act === 'plant') Object.assign(lands.find((land) => land.landid === landid), { a: cropid, b: 1 });
  } });
  const outcome = await runner().run({ time_planting_rules: '5-6=#1|7=30|19=#2|21=99999', time_scheme: '3', time_default_seed: 6085 });
  assert.equal(outcome.ok, true);
  assert.deepEqual(calls.filter(({ act }) => ['harvest', 'dig', 'plant'].includes(act)), [
    { channel: 'nc', path: 'cgi_farm_time_space', act: 'harvest', landid: 5 },
    { channel: 'nc', path: 'cgi_farm_time_space', act: 'dig', landid: 5 },
    ...[[5, 6085], [7, 30], [19, 6105], [21, 6085]].map(([landid, cropid]) =>
      ({ channel: 'nc', path: 'cgi_farm_time_space', act: 'plant', landid, cropid })),
  ]);
  assert.deepEqual(homes.at(-1).res.farmlandstatus.map(({ a }) => a), [6085, 0, 30, 6105, 6085]);
  assert.equal(calls.at(-1).act, 'index');
});

test('每日额度已确认后，两次空地补货各用同一首页银币，两段原函数对跑成交表单', async () => {
  let fallbackBought = 0;
  const initial = { ...EMPTY_SHARK_TIME_FARM_STATE, shopDay: '2030-01-01' };
  const { runner, calls } = fixture({ initial, response: ({ act, buyid, buycount }) => {
    if (act === 'index') return ok({ res: { farmlandstatus: [1, 2, 3].map((landid) => ({ landid, a: 0 })), userinfo: { timemoney: 23 } } });
    if (act === 2280001) return ok({ shop: [{ id: 17, itemid: 6200, curnum: fallbackBought, limitmax: 1, costnum: 10 },
      { id: 23, itemid: 6201, curnum: 0, limitmax: 9, costnum: 8 }] });
    if (act === 2280002) {
      if (buyid === 17) fallbackBought += buycount;
      return ok({ pkg: [{ num: buycount }] });
    }
  } });
  assert.equal((await runner().run({ auto_buy_time_seed: true, time_default_seed: 6200, time_scheme: '1' })).ok, true);
  const bytes=readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const source=readFunctions(bytes).rows.filter(r=>['buyDefaultTimeSeed','stockUpTimeSeeds'].includes(r.name)).map(r=>r.source).join('\n');
  const expected=[];
  let firstBought=0;
  await runInNewContext(source+'\n(async()=>{await buyDefaultTimeSeed(3,23);await stockUpTimeSeeds(23,3-seedList.reduce((n,s)=>n+s.amount,0));})()',{
    player:{rule:{time_default_seed:6200}},seedList:[],backpack:()=>[],timeStoreSeedIds:null,addTimeLog(){},
    ncApi:{timeStoreQuery:()=>({shop:[{id:17,itemid:6200,curnum:firstBought,limitmax:1,costnum:10},
      {id:23,itemid:6201,curnum:0,limitmax:9,costnum:8}]}),
      buyTimeSeed(id,num){expected.push([id,num]);if(id===17) firstBought+=num;return {ecode:0,pkg:[{num}]};}},
  });
  assert.deepEqual(expected,[[17,1],[23,2]]);
  assert.deepEqual(calls.filter(({ act }) => act === 2280002).map(({ buyid, buycount }) => [buyid, buycount]),expected);
  assert.equal(calls.filter(c=>c.act==='getUserSeed').length,2);
  assert.deepEqual(calls.filter(({ act }) => act === 'plant').map(({ landid, cropid }) => [landid, cropid]), [[1, 6200], [2, 6201]]);
});

test('经典时光方案使用原版固定目录、实时小摊和按等级缓存的订单条件', async () => {
  const seeds = [6100, 47, 79, 1, 2, 3, 77, 403, 41, 42, 43, 44, 45];
  const { runner, calls } = fixture({ response: ({ act, path }) => {
    if (act === 'getUserSeed') return ok({ res: seeds.map((cId) => ({ cId, amount: 1 })) });
    if (act === 'index' && path === 'cgi_farm_time_space') return ok({ res: { farmlandstatus: [{ landid: 2, a: 0 }] } });
    if (act === 9) return ok({ seedList: [{ id: 6100 }] });
    if (path === 'cgi_farm_xiaotan_index') return ok({ npc: [{ id: 403 }] });
    if (path === 'act_ios_dingdan') return ok({ lv: 5 });
    if (path === 'cgi_farm_order_index') return ok({ info: [1, 3, 4, 5, 6].map((level, index) => ({
      level, condition: [{ type: 4, itemid: 77 }, { type: 5, itemid: 41 + index }],
    })) });
  } });
  const instance = runner();
  await instance.run({ time_scheme: 10 });
  assert.ok(calls.every(({ act }) => act !== 'plant'));
  for (const time_scheme of [4, 5, 6, 7, 8, 9, 11, 10, 12, 13, 14, 15]) await instance.run({ time_scheme });
  assert.deepEqual(calls.filter(({ act }) => act === 'plant').map(({ cropid }) => cropid), [47, 2, 3, 1, 1, 403, 41, 44, 42, 43, 44, 45]);
  assert.deepEqual(calls.filter(({ path }) => ['cgi_farm_xiaotan_index', 'cgi_farm_order_index', 'act_ios_dingdan'].includes(path)), [
    { channel: 'nc', path: 'act_ios_dingdan', act: 'index', platform: 14 },
    { channel: 'nc', path: 'cgi_farm_xiaotan_index', uId: '80000000000000123', uIdx: '80000000000000123', from: 0 },
    { channel: 'nc', path: 'cgi_farm_order_index', queryData: 1 },
  ]);
});

test('节气领取库存当轮可播，明确拒绝时换种，写入结果不明时停止剩余地块', async () => {
  let claimed = false;
  const { runner, calls } = fixture({ response: ({ act, cropid }) => {
    if (act === 'index') return ok({ res: { farmlandstatus: [2, 3, 5].map((landid) => ({ landid, a: 0 })) } });
    if (act === 9) return ok({ seedList: [{ id: 7001 }, { id: 7002 }, { id: 7003 }], l_seed_ex: Number(claimed) });
    if (act === 10) { claimed = true; return ok({ pkg: [7001, 7002, 7003].map((id) => ({ id, num: 1 })) }); }
    if (act === 'plant' && cropid === 7001) return { ...ok(), data: { ecode: -7 } };
    if (act === 'plant' && cropid === 7002) return { ok: false, message: '播种写入未确认' };
  } });
  const result = await runner().run({ time_scheme: 2, getJieQiSeed: true, auto_claim_task: true });
  assert.equal(result.ok, false);
  assert.match(result.summary, /播种写入未确认/);
  assert.deepEqual(calls.filter(({ act }) => act === 'plant').map(({ landid, cropid }) => [landid, cropid]), [[2, 7001], [3, 7002]]);
  assert.ok(calls.every(({ act }) => act !== 'querytask'));
});

test('导入的三个版本方案编号按原规则页迁移，现代编号保留', () => {
  const { id } = sharkPluginById('农•时光[番茄]@0.0.1');
  const migrate = (rule) => resolveSharkConfig({ [id]: { enabled: true, rule } })[id].rule;
  assert.equal(migrate({ time_scheme: '15' }).time_scheme, '15');
  assert.equal(migrate({ time_scheme: '1', time_scheme_v2: true }).time_scheme, '3');
  assert.equal(migrate({ time_scheme: '3', time_scheme_v2: true, time_scheme_v3: true }).time_scheme, '4');
  assert.equal(migrate({ time_scheme: '3', time_scheme_v2: true, time_scheme_v3: true, time_scheme_v4: true }).time_scheme, '3');
  const vue = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/rule.vue',import.meta.url),'utf8');
  const start = vue.indexOf('if (!r.time_scheme_v2)');
  const stop = vue.indexOf('if (r.time_fertilizeMode',start);
  assert.ok(start >= 0 && stop > start);
  for (const scheme of ['',null,'invalid',0,1,2,3,14,15,16,2.5]) {
    for (let mask=0;mask<8;mask++) {
      const input = {time_scheme:scheme,time_scheme_v2:!!(mask&1),time_scheme_v3:!!(mask&2),time_scheme_v4:!!(mask&4)};
      const original = {...input};
      runInNewContext(vue.slice(start,stop),{r:original});
      const local = migrate(input);
      for (const key of Object.keys(original)) assert.deepEqual(local[key],original[key],key+'/'+scheme+'/'+mask);
    }
  }
});

test('阶段施肥按地级和季节选肥，同一阶段节流，新增播种地留待下一轮', async () => {
  let now = at(1, 13);
  const lands = [{ landid: 2, a: 6001, b: 2, j: 1, s: 2, q: now - 1000 }, { landid: 5, a: 0, b: 0 }];
  const { runner, calls, homes } = fixture({ clock: () => now, growth: () => [600, 8000, 18000, 25000, 30000, 2e9],
    response: ({ act, landid, cropid, toolid }) => {
      if (act === 'getUserSeed') return ok({ data: [{ id: 6085, num: 1 }, { tId: '1', num: '8' }, { tid: 3, amount: 8 }] });
      if (act === 'index') return ok({ res: { farmlandstatus: structuredClone(lands) } });
      if (act === 'plant' && landid === 5) Object.assign(lands[1], { a: cropid, b: 1, j: 0, s: 1, q: now });
      if (act === 'fertilize' && landid === 2 && toolid === 1) lands[0].q -= 3600;
    },
  });
  const worker = runner();
  const rule = { time_toolId: 3, time_toolId_1_1: 1, time_scheme: '1', auto_claim_task: true };
  assert.equal((await worker.run(rule)).ok, true);
  const plantAt = calls.findIndex(({ act }) => act === 'plant');
  const feedAt = calls.findIndex(({ act }) => act === 'fertilize');
  assert.ok(plantAt >= 0 && feedAt > plantAt);
  assert.deepEqual(calls[feedAt], { channel: 'nc', path: 'cgi_farm_time_space', act: 'fertilize', landid: 2, toolid: 1 });
  assert.equal(calls[feedAt + 1].act, 'index');
  assert.equal(calls[feedAt + 2].act, 'querytask');
  assert.equal(homes.at(-1).res.farmlandstatus[1].a, 6085);
  now += 60;
  await worker.run(rule);
  assert.deepEqual(calls.filter(({ act }) => act === 'fertilize').map(({ landid, toolid }) => [landid, toolid]), [[2, 1], [5, 3]]);
  now += 2541;
  await worker.run(rule);
  assert.deepEqual(calls.filter(({ act, landid }) => act === 'fertilize' && landid === 2).map(({ toolid }) => toolid), [1, 3]);
});

test('间隔施肥缺货后仍节流，种子模式分隔符和 600 秒阶段边界与原版一致', async () => {
  let now = at(1, 13);
  let hasBag = false;
  const interval = fixture({ clock: () => now, response: ({ act }) => {
    if (act === 'index') return ok({ res: { farmlandstatus: [{ landid: 8, a: 7001, b: 4 }] } });
    if (act === 'getUserSeed') return ok({ res: hasBag ? [{ tId: 2, amount: 1 }] : [] });
  } });
  const worker = interval.runner();
  const intervalRule = { time_fertilizeMode: 'time', time_fertilizeInterval: 15, time_fertilizeToolId: 2 };
  await worker.run(intervalRule);
  hasBag = true;
  now += 899;
  await worker.run(intervalRule);
  assert.ok(interval.calls.every(({ act }) => act !== 'fertilize'));
  now += 1;
  await worker.run(intervalRule);
  assert.deepEqual(interval.calls.filter(({ act }) => act === 'fertilize').map(({ landid, toolid }) => [landid, toolid]), [[8, 2]]);

  const q = now - 2399;
  const filtered = fixture({ clock: () => now, growth: () => [100, 200, 300, 1300, 3100, 2e9], response: ({ act }) => {
    if (act === 'index') return ok({ res: { farmlandstatus: [{ landid: 8, a: 7001, b: 5, s: 2, j: 0, q },
      { landid: 9, a: 7004, b: 5, s: 2, j: 0, q }] } });
    if (act === 'getUserSeed') return ok({ seedList: [{ tId: 1, amount: 1 }] });
    if (act === 'fertilize') return { ...ok(), data: { ecode: -6 } };
  } });
  const candidate = filtered.runner();
  const filterRule = { time_fertilizeMode: 'seed', time_fertilize_seed_ids: '7001，7002 7003', time_toolId_0_4: 1 };
  await candidate.run(filterRule);
  await candidate.run(filterRule);
  assert.deepEqual(filtered.calls.filter(({ act }) => act === 'fertilize').map(({ landid }) => landid), [8]);
  now++;
  await candidate.run(filterRule);
  assert.deepEqual(filtered.calls.filter(({ act }) => act === 'fertilize').map(({ landid }) => landid), [8, 8]);
});

test('秒熟使用指定有机肥并按每个阶段计量，写入不明时不继续发包', async () => {
  const now = at(1, 13);
  let amount = 6;
  const setup = (uncertain) => fixture({ growth: () => [6000, 16500, 30000, 2e9], response: ({ act }) => {
    if (act === 'index') return ok({ res: { farmlandstatus: [{ landid: 8, a: 7001, b: 3, s: 4, q: now - 100 }] } });
    if (act === 'getUserSeed') return ok({ repertory: [{ tId: 30, amount }, { tId: 32, amount: 99 }] });
    if (act === 'fertilize') {
      if (uncertain && amount === 5) return { ok: false, message: '施肥结果未确认' };
      amount--;
    }
  } });
  const rule = { time_auto_ripen: true, time_ripen_tool: 30, auto_claim_task: true };
  const completed = setup(false);
  assert.equal((await completed.runner().run(rule)).ok, true);
  assert.deepEqual(completed.calls.filter(({ act }) => act === 'fertilize').map(({ landid, toolid }) => [landid, toolid]), Array(5).fill([8, 30]));
  assert.equal(amount, 1);

  amount = 6;
  const stopped = setup(true);
  const result = await stopped.runner().run(rule);
  assert.equal(result.ok, false);
  assert.match(result.summary, /施肥结果未确认/);
  assert.equal(stopped.calls.filter(({ act }) => act === 'fertilize').length, 2);
  assert.equal(stopped.calls.at(-1).act, 'fertilize');
});

test('唤醒取最早的剩余阶段、施肥间隔或残留重试，并应用原版上下限', async () => {
  const now = at(1, 13);
  const run = async (rule, lands, stages = [4100, 9000, 15000, 2e9]) => {
    const { runner } = fixture({ growth: () => stages, response: ({ act }) => {
      if (act === 'index') return ok({ res: { farmlandstatus: lands } });
      if (act === 'getUserSeed') return ok({ repertory: [{ tId: 1, amount: 1 }] });
      if (act === 'harvest' || act === 'dig') return { ...ok(), data: { ecode: -6 } };
    } });
    return (await runner().run(rule)).nextWakeAt - now;
  };
  const growing = { landid: 2, a: 6001, b: 2, j: 0, s: 1, q: now - 100 };
  assert.equal(await run({}, [growing]), 3600);
  assert.equal(await run({ time_toolId: 1 }, [growing]), 400);
  assert.equal(await run({ time_toolId: 1, time_fertilizeMode: 'time', time_fertilizeToolId: 1, time_fertilizeInterval: 3 }, [growing]), 180);
  assert.equal(await run({}, [growing, { landid: 4, a: 6001, b: 7 }]), 300);
  assert.equal(await run({}, [growing], [130, 300, 400, 2e9]), 60);
  assert.equal(await run({ time_interval: 120 }, []), 7200);
  assert.equal(await run({ time_interval: '1.5' }, []), 90);
  assert.equal(await run({ time_interval: 120, time_auto_ripen: true, time_ripen_tool: 30 }, [growing]), 300);
  assert.equal(await run({ time_interval: 2, time_auto_ripen: true, time_ripen_tool: 30 }, []), 120);
});

test('本轮播种以确认时刻计算唤醒，后台在算出截止时间后强制回读', async () => {
  let now = at(1, 13);
  const start = now;
  let plantedAt;
  let reads = 0;
  const { runner, calls, homes } = fixture({ clock: () => now, growth: () => [600, 1400, 2300, 2e9], response: ({ act }) => {
    if (act === 'getUserSeed') return ok({ repertory: [{ cId: 6085, amount: 1 }] });
    if (act === 'index') {
      if (++reads === 4) now += 25;
      return ok({ res: { farmlandstatus: [{ landid: 5, a: plantedAt ? 6085 : 0, q: plantedAt, s: 2 }] } });
    }
    if (act === 'plant') plantedAt = now += 10;
  } });
  const worker = runner();
  assert.equal(worker.due, true);
  const result = await worker.run({ time_scheme: 1, auto_claim_task: true }, false, 'heartbeat');
  assert.equal(result.nextWakeAt, start + 10 + 540);
  assert.deepEqual(calls.slice(-3).map(({ act }) => act), ['plant', 'querytask', 'index']);
  assert.equal(homes.at(-1).res.farmlandstatus[0].a, 6085);
  now = result.nextWakeAt - 1;
  assert.equal(worker.due, false);
  now++;
  assert.equal(worker.due, true);
});

test('已知失败五分钟重试，配置变更使仍在飞行中的旧轮无法写回唤醒点', async () => {
  const start = at(1, 13);
  const broken = fixture({ response: ({ act }) => act === 'index' ? { ok: false, message: '首页失败' } : undefined });
  const failed = broken.runner();
  const badResult = await failed.run({}, false, 'heartbeat');
  assert.equal(badResult.ok, false);
  assert.equal(badResult.nextWakeAt, start + 300);
  assert.equal(failed.due, false);
  assert.deepEqual(broken.calls.map(({ act }) => act), ['getUserSeed', 'index', 'index']);

  let release;
  const bag = new Promise((resolve) => { release = resolve; });
  const worker = fixture({ response: ({ act }) => act === 'getUserSeed' ? bag : undefined }).runner();
  const running = worker.run({ time_interval: 5 });
  assert.equal(worker.due, false);
  worker.invalidateWake();
  assert.equal(worker.due, false);
  release(ok());
  assert.equal((await running).nextWakeAt, start + 300);
  assert.equal(worker.due, true);
});

test('插件在庭院之后按原表单控分，订单响应不明立即结束该工作轮', async () => {
  const { runner, calls } = fixture({ response: ({ path, act }) => {
    if (act === 9) return ok({ score: 20, seedList: [{ id: 6010, count: 5 }, { id: 6011, count: 1 }] });
    if (act === 1) return ok({ tasks: [{ needId: 6010, needNum: 2, abandon: 1 }, { needId: 6010, needNum: 2, special: 2 }], finishcount: 0 });
    if (path === 'cgi_farm_getusercrop') return ok({ crop: [{ cId: 6010, amount: 3 }] });
    if (act === 2) return { ok: false, message: '交单响应未确认' };
  } });
  const result = await runner().run({ jq_score_enable: true, jq_week_scores: [600], jq_task_limit: 20, jq_special: 2,
    jq_exchange: [13], jq_reward_time: '10/0' });
  assert.equal(result.ok, false);
  assert.match(result.summary, /交单响应未确认/);
  assert.equal(result.nextWakeAt, at(1, 13) + 300);
  assert.deepEqual(calls.map(({ act, path }) => act ?? path), ['getUserSeed', 'index', 'yard', 9, 1, 'cgi_farm_getusercrop', 2]);
  assert.deepEqual(calls.at(-1), { channel: 'nc', path: 'cgi_farm_seedhb', act: 2, task: 2,
    uinY: '91', uIdx: '80000000000000123' });
});

test('02 控分果实仓库明确拒绝或无列表时按零库存应用定点弃单', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const functions = readFunctions(bytes).rows;
  const names = ['runJieqiScore', 'jqActiveSrc', 'jqTodayConf', 'jqQuery', 'jqRefresh', 'jqParseTasks', 'jqCrops',
    'jqSubmit', 'jqAbandon', 'jqSigMatch', 'jqParseDayMap', 'jqParseTypeSet', 'jqParseNormalSig'];
  const source = names.map(name => functions.find(row => row.name === name).source).join('\n');
  const now = at(1, 13);
  const rule = { jq_score_enable: true, jq_week_scores: [600], jq_task_limit: 5,
    jq_normal_set: ['1-7=光:12,分:2'], jq_giveup_time: ['1-7=13'] };
  const seeds = { ecode: 0, seedList: [{ id: 6101, count: 5 }, { id: 6102, count: 1 }] };
  const tasks = [{ needId: 6101, needNum: 1, special: 0, rewards: [{ num: 12 }, { num: 2 }] }];
  const replyFor = (act) => {
    if (act === 9) return seeds;
    if (act === 1) return { ecode: 0, tasks };
    if (act === 2 || act === 3) return { ecode: 0, tasks: [], finishcount: act === 2 ? 1 : 0, score: act === 2 ? 2 : 0 };
  };
  const cases = [
    [{ ...ok({ ecode: -23, direction: '仓库暂不开放' }), ok: false }, [[3, 1]]],
    [ok(), [[3, 1]]],
    [ok({ crop: [{ cId: 6101, amount: 1 }] }), [[2, 1]]],
    [{ ok: false, data: null, message: '仓库回包不明', raw: '' }, []],
  ];
  for (const [cropReply, writes] of cases) {
    const trace = [];
    if (cropReply.data) {
      await runInNewContext(source + '\nrunJieqiScore()', {
        jq: {}, jqRunning: false, player: { rule },
        Date: class extends Date { constructor() { super(now * 1000); } },
        jqSnapshot() {}, jqVipOrderMax: () => 12, jqClaimRewards() {}, jqExchangeLoop() {}, addTimeLog() {}, delay() {},
        ncApi: { getUserCrop: () => cropReply.data, seedhb(act, fields) {
          if (act === 2 || act === 3) trace.push([act, fields.task]);
          return replyFor(act);
        } },
      });
      assert.deepEqual(trace, writes);
    }
    const { runner, calls } = fixture({ clock: () => now, response: ({ path, act }) => {
      if (path === 'cgi_farm_getusercrop') return cropReply;
      if (path === 'cgi_farm_seedhb') return ok(replyFor(act));
    } });
    const result = await runner().run(rule);
    assert.ok(result.ok, result.summary);
    assert.deepEqual(calls.filter(({ act }) => act === 2 || act === 3).map(({ act, task }) => [act, task]), writes);
    if (!cropReply.data) assert.match(result.summary, /果实库存未确认/);
  }
});

test('融合入口共用同一份时光农地状态，已确认和未知的插件播种均避免桌面重复播种', async () => {
  const now = at(1, 13);
  const database = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-time-fusion-')));
  const { id } = sharkPluginById('农•时光[番茄]@0.0.1');
  try {
    for (const unknown of [false, true]) {
      const sent = [];
      const entered = Promise.withResolvers();
      const release = Promise.withResolvers();
      const lands = [30, 31].map(landid => ({ landid, a: 0, b: 0, bitmap: 0 }));
      const home = () => ({ ecode: 0, res: { farmlandstatus: structuredClone(lands),
        userinfo: { level: 12, timemoney: 0, timeenergy: 0 } } });
      let plantedByPlugin = false;
      let failedRead = false;
      const session = {
        qq: '910901', uId: '80000000000000901', loggedIn: true, now: () => now * 1000, gtk: () => '', authMode: () => 'oauth',
        async fetch(address, init) {
          const url = new URL(address);
          const fields = new URLSearchParams(init.body);
          const action = url.searchParams.get('act') ?? fields.get('act');
          if (url.pathname.endsWith('cgi_farm_getuserseed')) return Response.json([6100, 6, 7].map(cId => ({ cId, type: 1, amount: 1 })));
          if (action === '2280001') return Response.json({ ecode: 0, shop: [] });
          if (url.pathname.endsWith('cgi_farm_time_space') && action === 'index') {
            sent.push(['index']);
            if (unknown && plantedByPlugin && !failedRead) {
              failedRead = true;
              return Response.json({ ecode: -42 });
            }
            return Response.json(home());
          }
          if (url.pathname.endsWith('cgi_farm_time_space') && action === 'plant') {
            const landid = Number(fields.get('landid'));
            const cropid = Number(fields.get('cropid'));
            sent.push(['plant', landid, cropid]);
            if (cropid === 6100) {
              entered.resolve();
              await release.promise;
              plantedByPlugin = true;
            }
            Object.assign(lands.find(plot => plot.landid === landid), { a: cropid, b: 1 });
            return unknown && cropid === 6100 ? new Response('') : Response.json({ ecode: 0 });
          }
          return Response.json({ ecode: -42 });
        },
      };
      const worker = new AccountWorker(200, session, new CgiClient(session), {
        crop: (id) => ({ id, name: String(id), level: 1 }), timeGarden: {},
      }, { push() {} }, {
        ...FARM_DEFAULTS, autoPlantTimeSeed: false, timeAutoAnswerNpc: false, autoTimeLimitedSeed: false,
        timeAutoTool: false, autoAcceptFriends: false,
        timeLandRules: {
          30: { enabled: true, primary: '列表打钩种子', primarySeedId: 6 },
          31: { enabled: true, primary: '列表打钩种子', primarySeedId: 7 },
        },
      }, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false, safeMode: true });
      worker.workGate = () => (domain) => domain === 'farm';
      worker.runYardMaintenance = async () => ({ ok: true, actions: 0, summary: '庭院完成' });
      worker.hydrateTimeFarmHome(home(), now);
      const plugin = worker.runShark(id, { enable_time: true, time_planting_rules: '30=6100', time_scheme: '', time_default_seed: 0,
        getJieQiSeed: false, auto_sell_rice: false, auto_answer_npc: false, auto_claim_task: false, jq_score_enable: false }, true);
      await entered.promise;
      const desktop = worker.runDomainCycle('farm');
      await setImmediate();
      release.resolve();
      assert.equal((await plugin).ok, !unknown);
      await desktop;
      if (unknown) {
        assert.equal(failedRead, true);
        assert.deepEqual(sent.filter(([action]) => action === 'plant'), [['plant', 30, 6100]]);
        await worker.runDomainCycle('farm');
      }
      assert.deepEqual(sent.filter(([action]) => action === 'plant'), [['plant', 30, 6100], ['plant', 31, 7]]);
      assert.ok(sent.slice(sent.findIndex(([action]) => action === 'plant') + 1).some(([action]) => action === 'index'));
    }
  } finally { database.close(); }
});

test('账号真实定时器按 20 秒检查，保存规则中断旧工作轮，停工后不再请求', async (t) => {
  const first = at(1, 13);
  const database = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-time-clock-')));
  const { id } = sharkPluginById('农•时光[番茄]@0.0.1');
  const saved = { [id]: { enabled: true, rule: { enable_time: true, time_interval: 1, getJieQiSeed: false, jq_score_enable: false,
    auto_claim_task: false, auto_reclaim_land: false, auto_upgrade_land: false, auto_buy_time_seed: false,
    auto_sell_rice: false, auto_answer_npc: false } } };
  const requests = [];
  const results = [];
  let pauseBag;
  let release;
  const session = {
    qq: '901', uId: '301', nickname: '', loggedIn: true, authExpired: false,
    now: Date.now, gtk: () => '', authMode: () => 'oauth', hasCredentials: () => true,
    async fetch(url, init) {
      const form = new URLSearchParams(init.body);
      const act = form.get('act');
      requests.push(act);
      if (act === 'getUserSeed' && pauseBag) await pauseBag;
      const data = act === 'index' ? { ecode: 0, res: { farmlandstatus: [] } } : { ecode: 0 };
      return new Response(JSON.stringify(data));
    },
  };
  t.mock.timers.enable({ apis: ['Date', 'setInterval', 'setTimeout'], now: first * 1000 });
  session.now = () => Date.now();
  const worker = new AccountWorker(200, session, new CgiClient(session), { crop: () => undefined }, { push() {} },
    FARM_DEFAULTS, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, loginFarm: true, loginRanch: false, enablePacing: false },
    undefined, undefined, () => saved, (_id, result) => results.push(result));
  worker.smallLoop = async () => {};
  worker.runYardMaintenance = async () => ({ ok: true, actions: 0, summary: '庭院完成' });
  const pulse = async (ms) => { t.mock.timers.tick(ms); await setImmediate(); };
  const bags = () => requests.filter((act) => act === 'getUserSeed').length;
  try {
    worker.start('farm');
    await setImmediate();
    assert.equal(bags(), 1);
    assert.equal(results[0].nextWakeAt, first + 60);
    assert.equal(requests.filter((act) => act === 'index').length, 4);
    await pulse(SHARK_TIME_FARM_TICK_MS);
    await pulse(SHARK_TIME_FARM_TICK_MS);
    assert.equal(bags(), 1);

    pauseBag = new Promise((resolve) => { release = resolve; });
    await pulse(SHARK_TIME_FARM_TICK_MS);
    assert.equal(bags(), 2);
    saved[id].rule.enable_time = false;
    worker.onSharkConfigChanged(id);
    const prior = requests.length;
    release();
    pauseBag = undefined;
    await setImmediate();
    assert.equal(requests.length, prior);
    assert.equal(results.length, 1);
    await pulse(SHARK_TIME_FARM_TICK_MS);
    assert.equal(bags(), 2);

    saved[id].rule.enable_time = true;
    worker.onSharkConfigChanged(id);
    await pulse(SHARK_TIME_FARM_TICK_MS);
    assert.equal(bags(), 3);
    worker.stop();
    await pulse(3 * SHARK_TIME_FARM_TICK_MS);
    assert.equal(bags(), 3);
  } finally {
    worker.stop();
    database.close();
  }
});

test('星钻购买只使用有已购记录的前四种；保存后按服务器已购数重新核对', async () => {
  let bought = 0;
  const env = fixture({ response: ({ act, path, num }) => {
    if (act === 11) return ok({ seedList: [{ id: 6100, itemId: 50, price: 3 },
      { id: 6101, itemId: 51, price: 3, buyTimes: bought }, {}, {}, { id: 6104, itemId: 54, price: 3, buyTimes: 0 }] });
    if (path === 'cgi_farm_qzuan_query') return ok({ balance: 100 });
    if (act === 12) { assert.equal(num, 2); bought += num; return ok(); }
  } });
  const worker = env.runner();
  const rule = { purchaseJieQi: true, purchaseJieQiNums: [2, 2, 0, 0, 9] };
  await worker.run(rule);
  await worker.run(rule);
  worker.reset();
  await worker.run(rule);
  assert.deepEqual(env.calls.filter(c => c.act === 12).map(c => c.id), [51]);
  assert.equal(env.calls.filter(c => c.act === 11).length, 2);
});

test('心跳遇限频时停止本轮及末尾回读，普通读失败仍允许只读同步', async () => {
  const env = fixture({ response: ({ act }) => act === 'index'
    ? { ok: false, message: '频繁', freqCooldownUntil: at(1, 14) } : undefined });
  const result = await env.runner().run({}, false, 'heartbeat');
  assert.equal(result.ok, false);
  assert.deepEqual(env.calls.map(c => c.act), ['getUserSeed', 'index']);
});

const hostMidnight = Date.parse('2030-01-02T00:00:01.000+08:00');

function newdayWorker(t, { enabled = true, section = true, sell = false, response } = {}) {
  t.mock.timers.enable({ apis: ['Date', 'setInterval', 'setTimeout'], now: hostMidnight - SHARK_TIME_FARM_TICK_MS });
  const database = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-time-newday-')));
  const { id } = sharkPluginById('农•时光[番茄]@0.0.1');
  const saved = { [id]: { enabled, rule: { enable_time: section, time_interval: 5, keji_ids: ['1'], getJieQiSeed: false,
    jq_score_enable: false, auto_claim_task: false, auto_reclaim_land: false, auto_upgrade_land: false,
    auto_buy_time_seed: false, auto_sell_rice: sell, auto_answer_npc: false } } };
  let gameMs = new Date(2030, 0, 7, 23, 59, 59).getTime();
  const session = { loggedIn: true, qq: '902', uId: '302', nickname: '', authExpired: false, now: () => gameMs,
    gtk: () => '', authMode: () => 'oauth', hasCredentials: () => true,
    fetch: async () => new Response('{"ecode":-1}') };
  const cgi = new CgiClient(session);
  const calls = [];
  cgi.callShark = async (_channel, path, fields) => {
    const action = fields.act ?? path;
    calls.push(action);
    return await response?.(action) ?? (action === 'index' ? ok({ res: { farmlandstatus: [] } }) : ok());
  };
  const results = [];
  const worker = new AccountWorker(201, session, cgi, { crop: () => undefined }, { push() {} },
    FARM_DEFAULTS, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, loginFarm: true, loginRanch: false, enablePacing: false },
    undefined, undefined, () => saved, (_id, result) => results.push(result));
  worker.smallLoop = async () => {};
  worker.runYardMaintenance = async () => ({ ok: true, actions: 0, summary: '庭院完成' });
  worker.bigLoop = async () => {};
  t.after(() => { worker.stop(); database.close(); });
  return { id, worker, saved, calls, results, database, advanceBusiness: ms => { gameMs += ms; },
    tick: async ms => { t.mock.timers.tick(ms); await setImmediate(); } };
}

test('02 普通启动登记固定 UTC+8 截止，业务跨日和截止前 1ms 不重载，到点只重建一次', async t => {
  const { worker, id, calls, results, tick, advanceBusiness } = newdayWorker(t);
  worker.start('farm');
  await setImmediate();
  const revision = worker.sharkTimeFarmRevision;
  const count = action => calls.filter(item => item === action).length;
  assert.equal(worker.sharkRestartAt.get(id), hostMidnight);
  assert.deepEqual([results.length, count('getUserSeed'), count(6)], [1, 1, 1]);
  worker.timePanelYard = { revision: 3, level: 2, silver: 42 };
  advanceBusiness(2000);
  await tick(SHARK_TIME_FARM_TICK_MS - 1);
  await worker.checkSharkTimeFarm();
  assert.equal(worker.sharkTimeFarmRevision, revision);
  assert.equal(worker.getTimePluginState().yard.silver, 42);
  assert.deepEqual([results.length, count('getUserSeed'), count(6)], [1, 1, 1]);
  await tick(1); // callback registered by start('farm')
  assert.equal(worker.sharkTimeFarmRevision, revision + 1);
  assert.equal(worker.getTimePluginState().yard, undefined);
  assert.equal(worker.sharkRestartAt.get(id), Date.parse('2030-01-03T00:00:01+08:00'));
  await Promise.all([worker.checkSharkTimeFarm(), worker.checkSharkTimeFarm()]);
  assert.deepEqual([results.length, count('getUserSeed'), count(6)], [2, 2, 2]);
  assert.equal(worker.sharkTimeFarmRevision, revision + 1);
  // Business schedules keep running between host deadlines.
  advanceBusiness(300000);
  await worker.checkSharkTimeFarm();
  assert.deepEqual([results.length, count('getUserSeed'), count(6)], [3, 3, 2]);
});

test('02 跨日保留已发售稻回包，旧轮结束后重建，账号账本阻止同业务日再卖', async t => {
  let release;
  const settled = new Promise(resolve => { release = resolve; });
  const { worker, id, calls, results, tick, database } = newdayWorker(t, { sell: true, response(action) {
    if (action === 'cgi_farm_getusercrop') return ok({ crop: [{ cId: 6085, amount: 9 }] });
    if (action === 'sell') return settled;
  } });
  worker.start('farm');
  await setImmediate();
  const revision = worker.sharkTimeFarmRevision;
  assert.ok(calls.includes('sell'));
  await tick(SHARK_TIME_FARM_TICK_MS);
  await worker.checkSharkTimeFarm();
  assert.equal(worker.sharkRestartAt.get(id), hostMidnight);
  assert.equal(worker.sharkTimeFarmRevision, revision);
  assert.equal(results.length, 0);
  release(ok());
  await setImmediate();
  assert.match(results[0].summary, /出售水稻/);
  const ledger = () => database.prepare("SELECT value FROM settings WHERE account_id=201 AND section='sharkTimeFarm'").get().value;
  const confirmed = ledger();
  assert.ok(JSON.parse(confirmed).riceDay);
  await worker.checkSharkTimeFarm();
  assert.equal(worker.sharkTimeFarmRevision, revision + 1);
  assert.equal(ledger(), confirmed);
  assert.equal(calls.filter(act => act === 'sell').length, 1);
  assert.equal(results.length, 2);
});

test('02 启用插件但关闭时光业务仍维护宿主截止，停用插件后不再登记', async t => {
  const { worker, saved, id, calls, tick } = newdayWorker(t, { section: false });
  worker.start('farm');
  await setImmediate();
  assert.equal(worker.sharkRestartAt.get(id), hostMidnight);
  const revision = worker.sharkTimeFarmRevision;
  await tick(SHARK_TIME_FARM_TICK_MS);
  assert.equal(worker.sharkTimeFarmRevision, revision + 1);
  assert.equal(worker.sharkRestartAt.get(id), hostMidnight + 86400000);
  saved[id].enabled = false;
  worker.onSharkConfigChanged(id, true);
  await worker.checkSharkTimeFarm();
  assert.equal(worker.sharkRestartAt.has(id), false);
  assert.deepEqual(calls, []);
});
