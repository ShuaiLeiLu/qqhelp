import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {readFileSync} from 'node:fs';
import test from 'node:test';
import {runInNewContext} from 'node:vm';
import {readFunctions} from '../scripts/shark-bytecode-functions.mjs';
import {SharkFishRunner} from '../src/shark/fish.ts';
import {SharkTransportRunner} from '../src/shark/transport.ts';
import {sharedFarmRequests} from '../src/shark/farmPlugin/requests.ts';
import {originalCache} from './support/shark-01-cache-host.mjs';

const start=1700000000;
const uid='101';
function original(module,hash,name,context){
  const bytes=readFileSync(new URL('../../../_shark/农•功能[番茄]@0.0.1/src/farm/'+module+'.jsc',import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'),hash);
  const rows=readFunctions(bytes).rows;
  const fn=runInNewContext('('+rows.find(row=>row.name===name).source+')',context);
  return ()=>fn({});
}

// Each side gets a separate ledger. Arguments, replies, balances and positive waits
// are recorded at each step; the fake transport never contacts a game endpoint.
function replayHost(rule,stock,respond){
  let now=start;
  const trace=[];
  const clock=()=>now;
  const wait=async seconds=>{if(seconds)trace.push({wait:seconds});};
  const request=(channel,path,data)=>{
    const reply=respond(path,data,stock);
    trace.push(structuredClone({channel,path,data,reply,stock}));
    return structuredClone(reply);
  };
  const local={cgi:{callShark:async(channel,path,data={})=>({ok:true,data:request(channel,path,data),message:'模拟回包'})},
    now:clock,owner:()=>uid,log(){},noteAction(){}};
  const context={P:'回放',player:{uid,rule},timestamp:clock,slog(){},cache:originalCache(clock),
    bizUtils:{async actpost(sec,_label,url,data){
      const [,channel,path]=/^\{!(nc|ncf)\}(.+)$/.exec(url);
      const reply=request(channel,path,data);
      await wait(sec);
      return reply;
    }}};
  return {trace,stock,local,context,request,advance:()=>{now+=60;},
    run:(runner,module)=>sharedFarmRequests.run({module,active:()=>true,delay:wait},()=>runner.run(rule,true))};
}

test('固定单每轮重读库存，首单被业务拒绝后仍可交第二单',async()=>{
  const rule={enable_transport:true,om_fixedlimit:true,om_type:[102,104],om_currency:[39]};
  function setup(){
    return replayHost(rule,{fruit:4,paid:[]},(path,data,stock)=>{
      switch(path){
        case 'cgi_farm_order_index': return {ecode:0,level:1,info:[2,4].map(level=>({level,timestamp:start-5,
          condition:[{type:5,itemid:50,num:2}],reward:[{type:39,num:1}]}))};
        case 'cgi_farm_getusercrop': return [{cId:50,amount:stock.fruit}];
        case 'cgi_farm_work_productList': return {ecode:0,product:[]};
        case 'cgi_farm_order_commit':
          if(stock.paid.includes(data.level))return {ecode:-1,direction:'订单已交'};
          assert.ok(stock.fruit>=2);
          stock.fruit-=2; stock.paid.push(data.level);
          return {ecode:0};
        default: assert.fail(path);
      }
    });
  }
  const a=setup(),b=setup();
  const pass=original('transport','fa651c7daa9a2d8b1bb3368bc75c32a97661e920acd3a08e0002ddedd03b1ce3','passTransport',
    {...a.context,getRatings:()=>({ratingsLevel:1}),extraAdd:()=>0,getNextDayMS:()=>1700064000000,
      cropNameMap:()=>({}),loadOtherConfigArray:()=>[],cropList:()=>a.request('nc','cgi_farm_getusercrop',{f:'1'})});
  const runner=new SharkTransportRunner({...b.local,loadCount:()=>assert.fail('01读取桌面计数'),saveCount:()=>assert.fail('01写入桌面计数')});
  for(const actions of [1,1,0]){
    await pass();
    assert.equal((await b.run(runner,'transport')).actions,actions);
    assert.deepEqual(b.trace,a.trace);
    a.advance();b.advance();
  }
  assert.deepEqual(b.trace.filter(e=>e.path==='cgi_farm_order_commit').map(e=>e.data.level),[2,2,4]);
  assert.deepEqual(b.stock,{fruit:0,paid:[2,4]});
});

test('01 运输机免费卡仅以数字零结算，当前订单拒绝后仍检查后续订单', async () => {
  const rule = { enable_transport: true, om_freecd: true, om_freecd_last: false };
  function setup(firstCode) {
    let requests = 0;
    return replayHost(rule, { cards: 3, spent: [] }, (path, data, stock) => {
      switch (path) {
        case 'cgi_farm_order_index':
          return { ecode: 0, freeCDTimes: stock.cards, info: [1, 3].map(level => ({
            level, timestamp: start + 7200, condition: [], reward: [{ type: 39, num: 1 }],
          })) };
        case 'cgi_farm_getusercrop': return [];
        case 'cgi_farm_work_productList': return { ecode: 0, product: [] };
        case 'cgi_farm_order_freecd': {
          const ecode = requests++ === 0 ? firstCode : 0;
          assert.equal(data.num, 1);
          if (Number(ecode) === 0) {
            assert.ok(stock.cards > 0);
            stock.cards--;
            stock.spent.push(data.level);
          }
          return { ecode, direction: ecode < 0 ? '本单当前不可抵扣' : '' };
        }
        default: assert.fail(path);
      }
    });
  }
  const levels = host => host.trace.filter(entry => entry.path === 'cgi_farm_order_freecd').map(entry => entry.data.level);
  for (const [code, actions, requests, spent] of [
    [0, 3, [1, 1, 3], [1, 1, 3]],
    ['0', 2, [1, 3, 3], [1, 3, 3]],
    [-23, 2, [1, 3, 3], [3, 3]],
  ]) {
    const oracle = setup(code), local = setup(code);
    const pass = original('transport', 'fa651c7daa9a2d8b1bb3368bc75c32a97661e920acd3a08e0002ddedd03b1ce3', 'passTransport', {
      ...oracle.context, getRatings: () => ({ ratingsLevel: 1 }), cropNameMap: () => ({}), loadOtherConfigArray: () => [],
      cropList: () => oracle.request('nc', 'cgi_farm_getusercrop', { f: '1' }),
    });
    const runner = new SharkTransportRunner({ ...local.local,
      loadCount: () => assert.fail('01读取桌面计数'), saveCount: () => assert.fail('01写入桌面计数'),
    });
    await pass();
    const result = await local.run(runner, 'transport');
    assert.ok(result.ok, result.summary);
    assert.equal(result.actions, actions);
    assert.deepEqual(local.trace, oracle.trace);
    assert.deepEqual(levels(local), requests);
    assert.deepEqual(local.stock, { cards: 3 - spent.length, spent });
  }

  const desktop = setup('0');
  const runner = new SharkTransportRunner({ ...desktop.local, loadCount: () => ({ day: '', count: 0 }), saveCount() {} });
  assert.equal((await runner.run(rule, true)).actions, 3);
  assert.deepEqual(levels(desktop), [1, 1, 3]);
});

function fishHost(rule,amount,rejectSecond){
  let attempts=0;
  return replayHost(rule,{food:amount},(path,data,stock)=>{
    switch(path){
      case 'cgi_farm_index':return {user:{vip:0,exp:100}};
      case 'cgi_fish_index':return {lv:1,pearl:0,fish:[{i:0,fid:2,p:start-1,g:1}]};
      case 'cgi_fish_piece':return {ecode:0,list:[],free_times:5};
      case 'cgi_farm_getuserseed':return [{type:24,fId:1,amount:stock.food}];
      case 'cgi_pearl_mussles':return {level:1,pearl:0,canProduct:1};
      case 'cgi_farm_get_virtualtools':return {ecode:0,virtualtool:[]};
      case 'cgi_fish_fertilize':
        if(++attempts===2 && rejectSecond)return {ecode:-1,direction:'当前无法使用'};
        assert.ok(stock.food>0);stock.food--;
        return {code:1};
      default:assert.fail(path);
    }
  });
}
function fishRunner(b){
  return new SharkFishRunner({...b.local,gamedata:{fish:()=>({capacity:1,growthSeconds:[3600]}),
    fishPoolLevels:()=>[{level:1,capacity:6}],musselLevel:()=>undefined}});
}
test('同阶段再次喂食：依次成功、拒绝、成功，次轮鱼食耗尽不提交',async()=>{
  const rule={enable_fish:true,fishFood:1}, a=fishHost(rule,2,true), b=fishHost(rule,2,true);
  const config={waterPool:[{id:2,cycle:'3600',pool_size:1}],fishPoolConfig:[{level:1,maxSize:6}],pearlMussel:[{lv:1,rl:10}]};
  const pass=original('fish','3fc89736b9cf30ff429a62f7b79285c44678b2c7f211a9d489bb3288fa45aa58','passFish',
    {...a.context,loadOtherConfigArray:key=>config[key],expToGrade:()=>1,isFarmVip:()=>false,FISH_FOOD_HOURS:{1:2}});
  const runner=fishRunner(b);
  for(const actions of [1,0,1,0]){
    await pass();
    assert.equal((await b.run(runner,'fish')).actions,actions);
    assert.deepEqual(b.trace,a.trace);
    a.advance();b.advance();
  }
  assert.deepEqual(b.trace.filter(e=>e.path==='cgi_fish_fertilize').map(e=>e.stock.food),[1,1,0]);
});
test('同一鱼塘执行器：桌面与01交错，两边只使用各自的阶段标记',async()=>{
  const rule={enable_fish:true,fishFood:1}, b=fishHost(rule,5,false),runner=fishRunner(b);
  for(const [plugin,expected] of [[true,1],[false,1],[true,1],[false,0]]){
    const result=plugin?await b.run(runner,'fish'):await runner.run(rule,true);
    assert.equal(result.actions,expected);
    b.advance();
  }
  assert.equal(b.stock.food,2);
});
