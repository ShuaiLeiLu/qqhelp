import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { moduleConstants, readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { TOMATO_PLUGIN, tomatoRoster } from '../src/shark/tomatoRoster.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { parseMagicPoolActivityWindow } from '../src/qq/gamedata.ts';

const config = JSON.parse(readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8')
  .replace(/^\uFEFF/, '')).ActivityConfig.ActivityList;
const offers = [
  {module:'AppFarm30LiBaoTeMai', buy:'buy', product:1},
  {module:'AppFarm30XingKongQiYuan', buy:'xkqy_buy', product:1},
  {module:'FarmYanLingChouKa', buy:'2400002', product:2001},
  {module:'FarmMuGuang', buy:'2406002', product:4001},
];
const client = {platform:14, version:'03.replay'};
const end = Date.parse('2030-01-07T23:59:59+08:00') / 1000;
const success = {ecode:0, pkg:[{name:'模拟奖励',num:1}]};
const refused = {ecode:-33, direction:'模拟业务拒绝'};

function loadOffer(offer, plugin = TOMATO_PLUGIN) {
  const row = tomatoRoster.find(r => r.module === offer.module);
  const folder = plugin === TOMATO_PLUGIN ? 'src/activities' : 'src';
  const path = new URL('../../../_shark/' + plugin + '/' + folder + '/' + row.module + '.jsc', import.meta.url);
  const artifact = readFunctions(readFileSync(path));
  const [activityName,activityType,activityId,flagList] = moduleConstants(artifact);
  assert.equal(activityId,row.id);
  const source = artifact.rows.find(r => r.name === 'activityLogic').source;
  const info = config.find(r => [r.entranceController,r.moduleABName,r.activitymodule].includes(row.id));
  assert.ok(info);
  return {...offer,row,info,source,bindings:{activityName,activityType,activityId,flagList}};
}

// Each runner gets its own server. Amounts and quotas come from that server,
// independently of the request's client fields. Reject before any state change.
function makeLedger(offer, opts, info, now) {
  let price=opts.price;
  if (offer.buy==='buy') price=info.Tablist.find(g=>g.index===offer.product).price;
  if (offer.buy==='xkqy_buy') price=info.chaozhilibao.find(g=>g.id===offer.product).buyneed;
  assert.ok(Number.isSafeInteger(price) && price>=0 && price<=100);
  const state = {wallet:100, bought:Number(Boolean(opts.bought)), packs:0, points:20, aura:500, herbs:30,
    task:0, exchange:0, draw:0, milestone:0, cumulative:0, book:0};
  const calls = [];
  let committed = 0;
  let pendingRejection = opts.rejectOnceAct;
  function once(key) {
    assert.equal(state[key],0,'duplicate '+key);
    state[key]++;
  }
  function transact(path, data) {
    const act = data.act;
    assert.ok(calls.length < 80,'unexpected loop');
    const expectedPath = offer.buy === 'buy' ? 'act_ios_50' : offer.buy === 'xkqy_buy' ? 'cgi_common_activity'
      : act.endsWith('001') ? 'query' : 'exchange';
    assert.equal(path,expectedPath);
    calls.push(act);
    if (pendingRejection === act) {
      pendingRejection = undefined;
      return refused;
    }
    if (act === offer.buy) {
      assert.equal(data.id,offer.product);
      if (offer.product > 1) assert.equal(data.num,1);
      assert.equal(state.bought,0);
      assert.ok(state.wallet >= price);
      if (opts.reject) return refused;
      state.wallet -= price;
      state.bought++;
      state.packs++;
      committed++;
      return {...success,b1:now,bj:1};
    }
    switch (act) {
      case 'index': return {ecode:0,num:state.bought};
      case 'xkqy_index': {
        const limits = Object.fromEntries(info.huoyueshop.map(g => ['s'+g.id,g.limit]));
        const counts = Object.fromEntries([1,2,3,4,5].flatMap(i => info['huoyuetask'+i].map(t => ['t'+t.tasktype,0])));
        return {ecode:0,...limits,...counts,s21:98+state.exchange,t1:1,tl1:state.task,
          b1:state.bought ? now : now-86400,tool2:state.points};
      }
      case 'xkqy_drawtask':
        assert.equal(data.id,1);
        once('task');
        state.points += Number(info.huoyuetask1.find(t => t.id===1).num);
        committed++;
        return {...success,tl1:1,tool2:state.points};
      case 'xkqy_ex':
        assert.equal(data.id,21);
        once('exchange');
        state.points -= info.huoyueshop.find(g => g.id===21).buyneed;
        assert.ok(state.points>=0);
        committed++;
        return {...success,tool2:state.points};
      case '2314001': return {ecode:0,free:1-state.draw,vt11101:0,vt10009:state.aura,zh:10,tFlag:state.milestone};
      case '2314002': assert.equal(data.num,0); once('draw'); break;
      case '2400001': assert.equal(data.id,2); return {ecode:0,limit1:state.bought};
      case '2316001': assert.equal(data.id,1); return {ecode:0,limit3:state.exchange};
      case '2316002':
        assert.deepEqual([data.id,data.num],[1003,1]);
        once('exchange');
        assert.ok(state.aura>=500); state.aura-=500;
        break;
      case '2314003': assert.equal(data.id,1); once('milestone'); break;
      case '2315001': return {ecode:0,rflag:state.cumulative,taskList:[
        {flag:state.task,taskid:23150101,value:25},
        ...[2,3,4,5].map(i => ({flag:1,taskid:23150100+i,value:100})),
      ]};
      case '2315002': assert.equal(data.id,23150101); once('task'); break;
      case '2315003': assert.equal(data.id,23150180); once('cumulative'); break;
      case '2404001': return {ecode:0,l_gift:0,taskList:[{taskid:1,flag:state.task}]};
      case '2404002': assert.equal(data.id,1); once('task'); break;
      case '2405001': return {ecode:0,vt10017:state.herbs,limit8:4+state.exchange};
      case '2405002':
        assert.deepEqual([data.id,data.num],[3008,1]);
        once('exchange');
        assert.ok(state.herbs>=30); state.herbs-=30;
        break;
      case '2407001': return {ecode:0,vt20201:1,flag:[state.book]};
      case '2407002': assert.equal(data.id,1); once('book'); break;
      case '2406001': assert.equal(data.id,4); return {ecode:0,limit1:state.bought};
      default: assert.fail('unexpected '+act);
    }
    committed++;
    return {...success,rflag:state.cumulative};
  }
  return {state,calls,transact,commits:()=>committed};
}

function replay(offer, opts, original, plugin = TOMATO_PLUGIN) {
  const window = offer.buy === 'buy' ? parseMagicPoolActivityWindow(offer.info.start_time, offer.info.expire_time)
    : {start:end-86400,end};
  const now = opts.before20 ? window.end-14400 : window.end-14399; // 19:59:59 or 20:00:00
  const info = structuredClone(offer.info);
  if (offer.buy==='buy') {
    const product=info.Tablist.find(g=>g.index===1);
    assert.equal(product.price,0);
    Object.assign(product,{price:opts.price,isFree:Number(opts.price===0)});
  }
  if (offer.buy==='xkqy_buy') {
    const product=info.chaozhilibao.find(g=>g.id===1);
    assert.equal(product.buyneed,0);
    product.buyneed=opts.price;
  }
  const rule = {[offer.row.key]:true,app_farm_xingkongqiyuan_exchange:!opts.exchangeOff,
    farm_yanlingchouka_exchange:!opts.exchangeOff,farm_muguang_exchange:!opts.exchangeOff,
    farm_muguang_gongde:true,farm_muguang_dianji:true};
  const ledger=makeLedger(offer,opts,info,now);
  const hour=opts.before20 ? 19 : 20;
  const ctx={qq:'fixture',uId:'fixture',farmNowSeconds:()=>now,readActivityPlayerClient:()=>client,
    magicPoolRewards:{activityWindows:{[offer.row.id]:window},activityData:{farm:[info]}},
    cgi:{callShark(channel,path,fields,attempts){
      assert.equal(channel,'nc');
      if (offer.buy === 'buy' && fields.act === 'buy') {
        assert.deepEqual(fields,{act:'buy',id:1,...client,appid:'353'});
        assert.equal(attempts,1);
      }
      return {data:ledger.transact(path,fields)};
    }}};
  async function round() {
    const start=ledger.calls.length, commits=ledger.commits();
    let status;
    if (original) {
      status=await runInNewContext('('+offer.source+')()', {...offer.bindings,player:{rule,...client},
        ErrCode:{FAILED:'error',SUCCESSED:'online'},logger:{log(){},error(){},warn(){}},
        time:{isToday:v=>v===now,getHours:()=>hour},isExchangeTime:()=>hour>=20,
        utils:{isActivityInPogress:()=>true,isActivityLastDay:()=>true,getFarmActivityInfo:()=>info,
          getActivityInfo:()=>info,convertPkgToStr:()=>''},
        delayRequest:({url,data})=>{assert.ok(url.startsWith('{!nc}'));return ledger.transact(url.slice(5),data);}});
    } else {
      const result=await runSharkActivity(ctx,offer.module,rule,plugin);
      assert.equal(result.actions,ledger.commits()-commits);
      status=result.status==='claimed' ? 'online' : result.status;
    }
    return {calls:ledger.calls.slice(start),state:{...ledger.state},status};
  }
  return round;
}

// Assert the whole trace and ledger independently on both sides. In particular,
// a rejected purchase can end a round after earlier rewards have committed.
function expected(offer, opts, original, second) {
  const eligible=!(opts.exchangeOff && offer.buy==='2406002');
  const allowed=original || (['buy','xkqy_buy'].includes(offer.buy) && opts.price===0);
  const attempts=eligible && allowed && !opts.bought;
  const purchased=attempts && !opts.reject;
  const failed=attempts && opts.reject;
  const purchase=attempts && (!second || failed) ? [offer.buy] : [];
  const calls=[];
  const state={wallet:100-(purchased?opts.price:0),bought:Number(Boolean(opts.bought || purchased)),packs:Number(purchased),
    points:20,aura:500,herbs:30,task:0,exchange:0,draw:0,milestone:0,cumulative:0,book:0};
  switch (offer.buy) {
    case 'buy': calls.push('index',...purchase); break;
    case 'xkqy_buy':
      calls.push('xkqy_index',...purchase);
      if (!failed) {
        state.task=1;
        state.exchange=Number(!opts.before20 && !opts.exchangeOff);
        state.points=120-40*state.exchange;
        if (!second) calls.push('xkqy_drawtask',...(state.exchange ? ['xkqy_ex'] : []));
      }
      break;
    case '2400002':
      state.draw=1;
      calls.push('2314001',...(second ? [] : ['2314002']),'2400001',...purchase);
      if (!failed) {
        state.exchange=Number(!opts.exchangeOff);
        state.aura=500-500*state.exchange;
        state.milestone=state.task=state.cumulative=1;
        if (!second && state.exchange) calls.push('2316001','2316002');
        if (!second) calls.push('2314003');
        calls.push('2315001');
        if (!second) calls.push('2315002','2315003');
      }
      break;
    case '2406002':
      state.task=state.book=1;
      state.exchange=Number(!opts.before20);
      state.herbs=30-30*state.exchange;
      calls.push('2404001',...(second ? [] : ['2404002']),'2404001','2405001');
      if (!second && state.exchange) calls.push('2405002');
      calls.push('2407001',...(second ? [] : ['2407002']));
      if (eligible) calls.push('2406001',...purchase);
      break;
  }
  return {calls,state,status:failed?'error':'online'};
}

for (const offer of offers.map(item => loadOffer(item))) {
  const cases=[
    ['零价成交',{price:0}],['正价成交',{price:30}],
    ['零价拒绝',{price:0,reject:true}],['正价拒绝',{price:30,reject:true}],
    ['本期已购',{price:30,bought:true}],
  ];
  if (offer.buy!=='buy') cases.push(['关闭兑换子开关',{price:0,exchangeOff:true}]);
  if (['xkqy_buy','2406002'].includes(offer.buy)) cases.push(['末日20点前一秒',{price:0,before20:true}]);
  for (const [label,opts] of cases) test(offer.bindings.activityName+' '+label+' 双轮商城流水',async t=>{
    t.mock.method(globalThis,'setTimeout',fn=>queueMicrotask(fn));
    for (const original of [true,false]) {
      const round=replay(offer,opts,original);
      for (const second of [false,true]) assert.deepEqual(await round(),expected(offer,opts,original,second),
        [original?'原函数':'本地入口',second?'第二轮':'首轮'].join(' '));
    }
    if (offer.buy === 'buy') {
      const plugin = '活动[戒]@2.7.1';
      const ringOffer = loadOffer(offer,plugin);
      for (const original of [true,false]) {
        const ring = replay(ringOffer,opts,original,plugin);
        for (const second of [false,true]) assert.deepEqual(await ring(),expected(ringOffer,opts,original,second));
      }
    }
  });

  if (offer.buy==='xkqy_buy' || offer.buy==='2400002') {
    const star=offer.buy==='xkqy_buy';
    test(offer.bindings.activityName+' 购后任务首次拒绝、次轮补领',async t=>{
      t.mock.method(globalThis,'setTimeout',fn=>queueMicrotask(fn));
      const opts={price:0,rejectOnceAct:star?'xkqy_drawtask':'2315002'};
      for (const original of [true,false]) {
        const round=replay(offer,opts,original);
        const first=await round(), completed=expected(offer,opts,original,false);
        const stop=completed.calls.indexOf(opts.rejectOnceAct);
        assert.ok(stop>=0);
        assert.deepEqual(first.calls,completed.calls.slice(0,stop+1));
        assert.equal(first.status,'error');
        const partial={...completed.state,task:0,cumulative:0};
        if (star) Object.assign(partial,{points:20,exchange:0});
        assert.deepEqual(first.state,partial);
        const retry=await round();
        assert.deepEqual(retry.calls,star ? ['xkqy_index','xkqy_drawtask','xkqy_ex'] :
          ['2314001','2400001','2315001','2315002','2315003']);
        assert.deepEqual(retry.state,completed.state);
        assert.equal(retry.status,'online');
      }
    });
  }
}

for (const plugin of [TOMATO_PLUGIN,'活动[戒]@2.7.1']) {
  test(plugin+' 礼包特卖仅认本期唯一明确免费档，查询后闭场也不提交',async t=>{
    const offer=loadOffer(offers[0]);
    const window=parseMagicPoolActivityWindow(offer.info.start_time,offer.info.expire_time);
    let now;
    t.mock.method(globalThis,'setTimeout',fn=>queueMicrotask(fn));
    for (const scene of ['旧场','价格缺失','免费标记缺失','档位冲突','第二档免费','查询后闭场']) {
      now=window.start;
      const info=structuredClone(offer.info);
      const first=info.Tablist.find(tab=>tab.index===1);
      if (scene==='旧场') info.expire_time='2026-11-30 23:59';
      if (scene==='价格缺失') delete first.price;
      if (scene==='免费标记缺失') delete first.isFree;
      if (scene==='档位冲突') info.Tablist.push({...first,index:'1',price:30});
      if (scene==='第二档免费') {first.price=30; Object.assign(info.Tablist[1],{price:0,isFree:1});}
      const calls=[];
      const result=await runSharkActivity({qq:'fixture',farmNowSeconds:()=>now,
        magicPoolRewards:{activityWindows:{[offer.row.id]:window},activityData:{farm:[info]}},
        cgi:{callShark(_,path,data){calls.push([path,data.act]);if(scene==='查询后闭场') now=window.end+1;
          return {data:{ecode:0,num:0}};}},
      },offer.module,{[offer.row.key]:true},plugin);
      assert.deepEqual(calls,[['act_ios_50','index']],scene);
      assert.equal(result.actions,0,scene);
    }
  });

  for (const [offerType, table, key, price] of [[offers[0],'Tablist','index','price'],[offers[1],'chaozhilibao','id','buyneed']]) {
    test(plugin+' '+offerType.module+' 确认文本零价、同档冲突及次轮免重复领取', async t => {
      t.mock.method(globalThis,'setTimeout',fn=>queueMicrotask(fn));
      const offer = loadOffer(offerType, plugin);
      const window = parseMagicPoolActivityWindow(offer.info.start_time,offer.info.expire_time);
      const isStar = table === 'chaozhilibao';
      for (const scenario of ['文本零价','同档价格冲突','布尔假','空串','空值']) {
        const info = structuredClone(offer.info);
        const gift = info[table].find(row=>row[key]===1);
        gift[key] = '1';
        gift[price] = '0';
        if (!isStar) gift.isFree = '1';
        if (scenario === '同档价格冲突') info[table].push({...gift,[key]:1,[price]:30});
        if (scenario === '布尔假') gift[price] = false;
        if (scenario === '空串') gift[price] = '';
        if (scenario === '空值') gift[price] = null;
        const calls = [];
        let bought = 0, task = false;
        const ctx = {qq:'fixture',farmNowSeconds:()=>window.start,readActivityPlayerClient:()=>client,
          magicPoolRewards:{activityWindows:{[offer.row.id]:window},activityData:{farm:[info]}},
          cgi:{callShark(_channel,_path,data) {
            calls.push(data.act);
            if (data.act === 'index') return {data:{ecode:0,num:bought}};
            if (data.act === 'xkqy_index') return {data:{ecode:0,b1:bought ? window.start : 0,tl1:task ? -1 : -2,t1:1}};
            assert.equal(data.id,1);
            if (data.act === 'xkqy_drawtask') {
              task = true;
              return {data:{ecode:0,tl1:-1}};
            }
            assert.equal(data.act,offer.buy);
            assert.equal(bought,0);
            bought++;
            return {data:{...success,b1:window.start}};
          }},
        };
        const rule = {[offer.row.key]:true};
        const first = await runSharkActivity(ctx,offer.module,rule,plugin);
        const second = await runSharkActivity(ctx,offer.module,rule,plugin);
        const eligible = scenario === '文本零价';
        const read = isStar ? 'xkqy_index' : 'index';
        assert.deepEqual(calls,[read,...(eligible ? [offer.buy] : []),...(isStar ? ['xkqy_drawtask'] : []),read],scenario);
        assert.equal(first.actions,Number(eligible)+Number(isStar),scenario);
        assert.equal(second.actions,0,scenario);
        assert.equal(bought,Number(eligible),scenario);
      }
    });
  }
}

for (const first of [TOMATO_PLUGIN,'活动[戒]@2.7.1']) test('同账号零价礼包双开，先结算 '+first, async t=>{
  t.mock.method(globalThis,'setTimeout',fn=>queueMicrotask(fn));
  const offer=loadOffer(offers[0]);
  const window=parseMagicPoolActivityWindow(offer.info.start_time,offer.info.expire_time);
  const second=first===TOMATO_PLUGIN?'活动[戒]@2.7.1':TOMATO_PLUGIN;
  const captured=Promise.withResolvers(), release=Promise.withResolvers(), trace=[];
  let packs=0;
  const run=plugin=>runSharkActivity({qq:'shared',farmNowSeconds:()=>window.start,
    magicPoolRewards:{activityWindows:{[offer.row.id]:window},activityData:{farm:[offer.info]}},
    readActivityPlayerClient:()=>client,cgi:{async callShark(_,path,fields) {
      assert.equal(path,'act_ios_50');
      trace.push([plugin,fields.act]);
      if(fields.act==='index') {
        const snapshot={ecode:0,num:packs};
        if(plugin===second && trace.length===1){captured.resolve();await release.promise;}
        return {data:snapshot};
      }
      assert.equal(fields.act,'buy');
      if(packs) return {data:refused};
      packs++;
      return {data:success};
    }},
  },offer.module,{[offer.row.key]:true},plugin);
  const older=run(second);
  await captured.promise;
  try { assert.equal((await run(first)).actions,1); } finally { release.resolve(); }
  assert.equal((await older).status,'error');
  for(const plugin of [first,second]) assert.equal((await run(plugin)).actions,0);
  assert.deepEqual(trace,[[second,'index'],[first,'index'],[first,'buy'],[second,'buy'],[first,'index'],[second,'index']]);
  assert.equal(packs,1);
});
