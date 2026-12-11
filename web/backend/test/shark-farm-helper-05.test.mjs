import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { runHelperFriends } from '../src/shark/farmHelperFriends.ts';
import { FarmHelperPanel } from '../src/shark/farmHelper/panel.ts';
import { runSharkPlugin } from '../src/shark/engine.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { createFarmPlugin } from '../src/shark/farmPlugin/runtime.ts';
import { originalCache } from './support/shark-01-cache-host.mjs';

const plugin = '农场助手[毛巴马]@0.7.5';
test('05 农场面板只展示本插件已读取的普通地', async () => {
  const {AccountWorker} = await import('../src/workers/scheduler.ts');
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session:{loggedIn:true}, gamedata:{}, helperWork:{}, lastRawFarm:{farmlandStatus:[{a:88}]},
    configuredHelperRule:()=>({}), helperPanel:{run:(_view,_input,ctx)=>({ok:true,rows:ctx.farm})},
  });
  assert.equal((await worker.farmHelperPanelAction('farm')).rows,null);
  worker.helperWork.farmPanel={farmlandStatus:[{a:12}]};
  assert.deepEqual((await worker.farmHelperPanelAction('farm')).rows,worker.helperWork.farmPanel);
});
for (const stop of ['business','authExpired','banUntil','cooldownUntil']) {
  test('05 手动多模块的后续派遣：'+stop, async () => {
    const cgi = {}, calls = [];
    const result = await runSharkPlugin(plugin, {farm_enable:false, jieqi_enable:true, steal_seed:false,
      garden_enable:false, xiaoxian_enable:false, friend_farm_enable:true}, {
      cgi, onAuthExpired:() => calls.push('expired'),
      runFarmHelperWork:async lane => {
        calls.push(lane);
        if (stop === 'banUntil' || stop === 'cooldownUntil') cgi[stop] = Date.now()+60000;
        return {ok:false, summary:'拒绝', actions:0, authExpired:stop==='authExpired'};
      },
      runFarmHelperFriends:async () => {
        calls.push('friends');
        return {ok:true, actions:1, summary:'完成'};
      },
    });
    assert.deepEqual(calls, stop==='business' ? ['seasonal','friends'] : stop==='authExpired' ? ['seasonal','expired'] : ['seasonal']);
    assert.equal(result.ok,false);
    assert.equal(result.actions,Number(stop==='business'));
  });
}
test('种子搜索按原包分隔符、编号及名称匹配，保留首个命中的排列', async () => {
  const source = originalFunctions('src/config.jsc',
    '350EDDB75A7D1530157579B245C996F0582BAD49E86D22C716E257C299D992BA', 'searchCropOptions');
  const crops = [{id:42,name:'牧草苗'}, {id:40,name:'牧草'}, {id:7,name:'小麦'}];
  const panel = new FarmHelperPanel();
  for (const input of ['007；牧草,42.40;', '牧草,牧草苗', '无此作物', '，小麦', '   ', '\t牧草\t']) {
    const original = await runInNewContext(source+'\nsearchCropOptions(input)', {input,
      utils:{getCropConfigs:(filter, partial) => partial
        ? crops.filter(c => c.name.includes(filter.name)) : crops.filter(c => c.id === filter.id)}});
    const local = await panel.run('search', input, {crops, call:assert.fail});
    assert.equal(local.ok,true);
    assert.deepEqual(local.rows,JSON.parse(JSON.stringify(original)),input);
  }
});
test('花园打开前等待工作模型，商店和排名各等待十秒，迟到回应更新下次显示', async t => {
  const start=1800000000000;
  t.mock.timers.enable({apis:['setTimeout','Date'],now:start});
  const settle=()=>new Promise(resolve=>setImmediate(resolve));
  const bytes=readFileSync(new URL('src/garden/handle.jsc',base));
  const show=readFunctions(bytes).rows.find(r=>r.source?.includes('!model.inited')).source;
  const reference=[], actual=[], shop=Promise.withResolvers(), rank=Promise.withResolvers();
  const model={inited:false,lv:3,star:0,vcoin:8,getEffectiveVcoinCount:()=>8,sumHarvest:4,
    harvestRank:[],newland:[{lanid:7,cropId:10}],land:[],garden:[],replist:[],toollist:[],shopDatas:[]};
  const session={
    model, player:{uin:'101'},time:{getString:String},getRankEndTime:()=>0,
    refreshStar:async()=>{reference.push(['shop',Date.now()-start]);await shop.promise;model.star=11;},
    refreshRank:async()=>{reference.push(['rank',Date.now()-start]);await rank.promise;model.harvestRank=[{uin:'101',score:19}];},
    delay:seconds=>new Promise(resolve=>setTimeout(resolve,seconds*1000)),
  };
  const panel=new FarmHelperPanel();
  const env={now:()=>Date.now()/1000,qq:'101',rule:{},crops:[],tools:[],
    gardenSnapshot:()=>model.inited ? {plots:model.newland,home:{lv:3,vcoin:8,sum_harvest:4}} : undefined,
    async call(path,p) {
      if(path==='act_vipland_shop' && p.act==='index'){
        actual.push(['shop',Date.now()-start]);await shop.promise;
        return {ok:true,data:{ecode:0,pkg:[],ref_t:0,s:11}};
      }
      assert.equal(p.act,'wrank');
      actual.push(['rank',Date.now()-start]);await rank.promise;
      return {ok:true,data:{ecode:0,rank:[{uin:'101',score:19}]}};
    },
  };
  const original=()=>runInNewContext('('+show+')()',session);
  const local=async()=>(await panel.run('garden',undefined,env)).rows;
  assert.equal(await original(),null);
  assert.equal(await local(),null);
  assert.deepEqual(actual,[]);
  model.inited=true;
  const pending=Promise.all([original(),local()]);
  t.mock.timers.tick(9999);await settle();
  assert.deepEqual(actual,[['shop',0]]);
  t.mock.timers.tick(1);await settle();
  assert.deepEqual(actual,[['shop',0],['rank',10000]]);
  t.mock.timers.tick(10000);
  const [ref,view]=await pending;
  assert.deepEqual(actual,reference);
  const visible=r=>JSON.parse(JSON.stringify([r.landDatas,r.baseDatas.slice(0,4)]));
  assert.deepEqual(visible(view),visible(ref));
  rank.resolve();shop.resolve();await settle();
  assert.deepEqual(visible(await local()),visible(await original()));
  assert.equal(actual.length,2);
});

test('星星商店在第30秒重读，业务拒绝与文本零保留旧星数和商品', async () => {
  const source = originalFunctions('src/garden/handle.jsc',
    '7B1BEFDBCD96E26FC85AA924B83DEBD02FD3F6AFF82AA536DACBC9AD9F47F5D2', 'refreshStar');
  const start = 1800000000, model = { starRefreshTime:0, star:0 };
  const original = [], local = [], panel = new FarmHelperPanel();
  let now = start;
  function shop(trace) {
    const seconds = now - start;
    trace.push(seconds);
    if (seconds === 30) return { ecode: -1 };
    return { ecode: seconds === 61 ? '0' : 0, s: 10 + seconds, ref_t: start,
      pkg: [{ no: seconds + 1, name: '种子', num: 1, p: 3, limit: 0 }] };
  }
  const env = { gardenSnapshot:()=>({plots:[],home:{}}), now:()=>now, qq:'101', rule:{}, crops:[], tools:[], cache:{get(){}},
    async call(path,p) {
      if(path==='act_vipland_shop') {
        assert.equal(p.act,'index');
        return {ok:true,data:shop(local)};
      }
      if(path==='query')return {ok:true,data:{ecode:0,newland:[]}};
      return {ok:true,data:{ecode:0,land:[],garden:[],replist:[],toollist:[],rank:[]}};
    } };
  for(const seconds of [0,29,30,31,32,61,62,63]) {
    now=start+seconds;
    await runInNewContext(source+'\nrefreshStar()', {model,timestamp:()=>now,
      request:({data})=>{assert.equal(data.act,'index');return shop(original);} });
    const view=await panel.run('garden',undefined,env);
    assert.ok(view.ok,view.summary);
    assert.equal(view.rows.baseDatas.find(r=>r.name2==='星星').value2,model.star);
    assert.equal(view.rows.shopDatas[0].no, model.shopDatas[0].no);
    assert.deepEqual(local,original);
  }
  assert.deepEqual(local,[0,30,31,61,62]);
});
test('花园收获榜的业务拒绝和文本零重查，成功后的跨日缓存与原回调一致', async t => {
  const source = originalFunctions('src/garden/handle.jsc',
    '7B1BEFDBCD96E26FC85AA924B83DEBD02FD3F6AFF82AA536DACBC9AD9F47F5D2', 'refreshRank');
  const start = 1800000000;
  let now = start;
  t.mock.method(Date,'now',()=>now * 1000);
  const panel = new FarmHelperPanel(), model = { harvestRankRefreshTime:0, harvestRank:[] };
  const original = [], local = [];
  function ranking(trace) {
    trace.push(now);
    if (now === start) return { ecode: -1 };
    return { ecode: now === start + 1 ? '0' : 0, rank: [{ uin: '101', score: now - start }] };
  }
  const env = { gardenSnapshot:()=>({plots:[],home:{}}), now:()=>now, qq:'101', rule:{}, crops:[], tools:[], cache:{get(){}},
    async call(path,p) {
      if(p.act==='wrank')return {ok:true,data:ranking(local)};
      if(path==='query')return {ok:true,data:{ecode:0,newland:[]}};
      if(path==='act_vipland_shop')return {ok:true,data:{ecode:0,ref_t:start,s:0,pkg:[]}};
      assert.equal(p.act,'index');
      return {ok:true,data:{ecode:0,land:[],garden:[],replist:[],toollist:[]}};
    } };
  for(const step of [0, 1, 2, 601, 86401]) {
    now=start+step;
    await runInNewContext(source+"\nrefreshRank('收获榜')",{model,Date,timestamp:()=>now,
      request:({data})=>{assert.equal(data.act,'wrank');return ranking(original);} });
    const view=await panel.run('garden',undefined,env);
    assert.ok(view.ok,view.summary);
    const row=view.rows.baseDatas.find(r=>r.name1==='我的排名');
    assert.equal(row.value1,model.harvestRank.length?'1':'未上榜');
    if(model.harvestRank.length)assert.equal(row.value2,model.harvestRank[0].score);
    assert.deepEqual(local,original);
  }
  assert.deepEqual(local,[start,start+1,start+2]);
});
const base = new URL('../../../_shark/' + plugin + '/', import.meta.url);
test('花园手动交易按原回调检查星数、限购临界值和两天刷新时间', async () => {
  const bytes = readFileSync(new URL('src/garden/handle.jsc',base));
  assert.equal(createHash('sha256').update(bytes).digest('hex'),'7b1befdbcd96e26fc85aa924b83debd02fd3f6aff82aa536dacbc9ad9f47f5d2');
  const rows = readFunctions(bytes).rows;
  const exchange = rows.find(r=>r.offset===10026).source;
  const refresh = rows.find(r=>r.offset===9175).source;
  const now = 1800000000;
  const purchaseCodes = [-1, '0', 0, 0];
  for (const limit of [9999,10000,10001]) {
    const panel = new FarmHelperPanel(), pkg = [{no:9,name:'种子',num:1,limit,p:10}];
    const expected = [], actual = [];
    let clock = now-1, exchanges = 0;
    const model = {shopDatas:pkg, star:20, shopRefreshTime:now-172800};
    const context = { model,timestamp:()=>clock,time:{getString:String},logger:{log(){}},
      request:({data})=>{
        expected.push(data.act);
        return { ecode: data.act === 'get' ? purchaseCodes[exchanges++] : 0 };
      } };
    const env = {gardenSnapshot:()=>({plots:[],home:{}}),qq:'101',now:()=>clock,rule:defaults,crops:[],tools:[],
      async call(path,p) {
        if(path==='query') return {ok:true,data:{ecode:0,newland:[]}};
        if(path==='cgi_vip_land') return {ok:true,data:{ecode:0,rank:[],land:[]}};
        actual.push(p.act);
        if(p.act==='index') return {ok:true,data:{ecode:0,pkg,s:20,ref_t:now-172800}};
        return {ok:true,data:{ ecode: p.act === 'get' ? purchaseCodes[actual.filter(act => act === 'get').length - 1] : 0 }};
      } };
    const view = await panel.run('garden',undefined,env);
    assert.equal(view.rows.shopDatas[0].status,Number(limit>=10000));
    assert.deepEqual(actual.splice(0),['index']);
    for(let i=0;i<5;i++) {
      const reason = await runInNewContext('('+exchange+')(9)',context);
      const outcome = await panel.run('exchange',9,env);
      assert.equal(outcome.ok,!reason);
      if (reason === '兑换失败!') assert.equal(outcome.summary, reason);
      assert.deepEqual(actual,expected);
    }
    for(clock of [now-1,now,now+1]) {
      const reason = await runInNewContext('('+refresh+')()',context);
      assert.equal((await panel.run('refreshShop',undefined,env)).ok,!reason);
      assert.deepEqual(actual,expected);
    }
  }
});

test('小仙守护查询失败直接重读，供奉成功后才等待五秒', async () => {
  const original = originalFunctions('src/xiaoxian/logic.jsc',
    'F1FDD048B501E185B352A8DBE37F4A836A54BCEE1543C90D42F9A78EAC773E31','dedicateToFriends offerToImmortal');
  const rule = {xiaoxian_enable:true,xiaoxian_modules:[1],xiaoxian_dedicate:[1]};
  const makeHost = () => {
    const trace = [];
    let checks = 0;
    return {trace, delay:seconds=>trace.push(seconds), request:({url})=>{
      trace.push(url);
      if(url.endsWith('getFriendList')) return [{uin:101,uId:1}];
      if(url.endsWith('dedicate_list')) return ++checks<3 ? {ecode:-1} : {ecode:0,id:92001,validTime:1001};
      return {ecode:0,type:0};
    }};
  };
  const expected = makeHost(), actual = makeHost();
  await runInNewContext(original+'\ndedicateToFriends()', {...expected, timestamp:()=>1000,
    player:{rule}, logger:{log(){}}, IMMORTAL_ID_MAP:{1:92001}, IMMORTAL_NAME_MAP:{92001:'小仙女'}});
  const result = await new HelperImmortals().run(rule,{callShark:async (_,p,data)=>({
    ok:true,data:actual.request({url:'{!nc}'+p,data})})},()=>1000,true,ms=>actual.delay(ms/1000));
  assert.equal(result.actions,1);
  assert.deepEqual(actual.trace,expected.trace);
  assert.deepEqual(actual.trace.filter(e=>typeof e==='number'),[5]);
});

test('面板刷新小仙遇业务拒绝仍回读，停权立即结束', async () => {
  for(const blocked of [false,true]) {
    const calls = [], panel = new FarmHelperPanel();
    const result = await panel.run('refreshXiaoxian',92004,{now:()=>1000,crops:[],cache:{},call:async(path,data)=>{
      calls.push([path,data]);
      if(path==='cgi_farm_sx_ref') return {ok:false,authExpired:blocked,data:{ecode:-1,direction:'无法刷新'}};
      return {ok:true,data:{ecode:0,id:0,item:[]}};
    }});
    assert.equal(result.ok,!blocked);
    assert.equal(result.summary,'无法刷新');
    assert.deepEqual(calls, blocked ? [['cgi_farm_sx_ref',{}]] : [['cgi_farm_sx_ref',{}],['cgi_farm_sx_list',{}]]);
    if(!blocked) assert.equal(result.rows.info.name,'无');
  }
});
const rule = {
  friend_farm_enable: true,
  friend_farm_scan_modes: ['all', 'operable', 'priority'],
  friend_farm_friends: '00103,102,103',
};
function originalFunctions(file, digest, names) {
  const bytes = readFileSync(new URL(file, base));
  assert.equal(createHash('sha256').update(bytes).digest('hex').toUpperCase(), digest);
  const decoded = bytes.map((byte) => byte ^ 123);
  return names
    .split(' ')
    .map((name) => {
      const start = decoded.indexOf('function ' + name + '(');
      assert.ok(start >= 0, name);
      const asyncStart = decoded.subarray(start - 6, start).toString() === 'async ' ? start - 6 : start;
      const end = decoded.indexOf('\n}', start);
      assert.ok(end > start);
      return decoded.subarray(asyncStart, end + 2).toString();
    })
    .join('\n');
}
const logic = originalFunctions(
  'src/friend-farm/logic.jsc',
  '8B3CA6D346C4CE679C5BE9F865E6CB6CC49FF76C1FC9C15F2F0E421F7C51FF25',
  'addFail formatFailReasons addExp friendFarmOpt clearPest clearWeed water runFriendFarmRound',
);
const scanner = originalFunctions(
  'src/friend-farm/scanner.jsc',
  'EAA87DBBE6C560E67B4596970A6796F09A321B1E488F162867EA07A85B31256A',
  'parseFriendUins pushFriend buildFriendScanList getFriendList getFriendStatus getFriendFarm scanFriendFarms',
);
const transport = originalFunctions(
  'src/request.jsc',
  'C6BED47CE230346CECABAA34B02AA250A25B88B0ED0D52A6E2B1554E1DA1B177',
  'buildActpostRequest actpost actpostQuiet',
);

function host(friendLands = [{ a: 9, landid: 7, g: 2, f: 3, h: 0 }], status = { 102: {}, 104: {} }) {
  const trace = [],
    delays = [];
  let attempts = 0,
    weeds = 0;
  const roster = Array.from({ length: 34 }, (_, i) => ({ uin: 101 + i, uId: 1 + i, nickname: '友' + i }));
  roster.push({...roster[2]});
  return {
    trace,
    delays,
    delay: (sec) => {
      delays.push(sec);
    },
    request({ url, data }) {
      trace.push([url, Object.fromEntries(Object.entries(data).map(([k, v]) => [k, String(v)]))]);
      switch (url) {
        case '{!nc}cgi_farm_getFriendList':
          return structuredClone(roster);
        case '{!nc}cgi_farm_getstatus_filter':
          return { status };
        case '{!nc}cgi_farm_index':
          return { farmlandStatus: Number(data.ownerId) === 3 ? structuredClone(friendLands) : [] };
        case '{!nc}cgi_farm_opt':
          if (data.act === 'spraying' && ++attempts <= 2) return { direction: '<b>繁忙</b>' };
          if (data.act === 'clearWeed' && ++weeds === 2) return { code: 0, direction: '已经除草' };
          return { code: 1, exp: 2 };
        default:
          assert.fail(url);
      }
    },
  };
}

test('71 项清单默认值与 0.7.5 原件逐键一致', () => {
  const defaults = JSON.parse(readFileSync(new URL('shark.json5', base)))['default-rule'];
  assert.equal(Object.keys(defaults).length, 71);
  assert.deepEqual(sharkPluginById(plugin).defaultRule, defaults);
});
test('三模式合并、全量超过30人、先读后写、地号、重复动作及退避与原函数同轨', async () => {
  const expected = host(),
    actual = host();
  const messages = [];
  const original = await runInNewContext([logic, scanner, transport, 'runFriendFarmRound()'].join('\n'), {
    ...expected,
    player: { rule, uin: 101 },
    logger: { log(s) { messages.push(s); } },
    FRIEND_SCAN_MODE_PRIORITY: 'priority',
    FRIEND_SCAN_MODE_OPERABLE: 'operable',
    FRIEND_SCAN_MODE_ALL: 'all',
  });
  const local = await runHelperFriends(
    {
      callShark: async (channel, path, data) => ({
        ok: true,
        data: actual.request({ url: '{!' + channel + '}' + path, data }),
      }),
    },
    '101',
    rule,
    (ms) => actual.delay(ms / 1000),
  );
  assert.deepEqual(actual.trace, expected.trace);
  assert.deepEqual(actual.delays, expected.delays);
  assert.equal(original.stats.friends, 33);
  assert.equal(local.actions, original.stats.pest + original.stats.weed + original.stats.water);
  assert.equal(local.ok,true);
  assert.equal(local.summary,messages.at(-1));
  assert.match(local.summary,/增加经验8点.*已经除草x1/);
});

test('可操作好友按数字 QQ 匹配名册，跳过本人并保留空键哨兵', async () => {
  const operable = { ...rule, friend_farm_scan_modes: ['operable'] };
  const own = '00101';
  const lands = [{ a: 9, landid: 7, g: 0, f: 0, h: 0 }];
  for (const suppressed of [false, true]) {
    const status = { 104: {}, '00101': {}, '00103': {} };
    if (suppressed) status[''] = {};
    const expected = host(lands, status), actual = host(lands, status);
    const messages = [];
    await runInNewContext([logic, scanner, transport, 'runFriendFarmRound()'].join('\n'), {
      ...expected, player: { rule: operable, uin: own }, logger: { log: line => messages.push(line) },
      FRIEND_SCAN_MODE_PRIORITY: 'priority', FRIEND_SCAN_MODE_OPERABLE: 'operable', FRIEND_SCAN_MODE_ALL: 'all',
    });
    const local = await runHelperFriends({
      callShark: async (channel, path, data) => ({ ok: true, data: actual.request({ url: '{!' + channel + '}' + path, data }) }),
    }, own, operable, ms => actual.delay(ms / 1000));
    assert.deepEqual(actual.trace, expected.trace);
    assert.deepEqual(actual.delays, expected.delays);
    assert.equal(local.actions, suppressed ? 0 : 1);
    assert.equal(local.summary, messages.at(-1));
    assert.deepEqual(actual.trace.filter(([path]) => path.endsWith('cgi_farm_index')).map(([, p]) => p.ownerId),
      suppressed ? [] : ['4', '3']);
  }
});

test('好友维护以病虫草和缺水标记判断省略作物编号的地块，明确空地仍跳过', async () => {
  const lands = [
    { landid: 7, g: 1, f: 1, h: '00' },
    { landid: 8, a: '0', g: 1, f: 1, h: 0 },
    { landid: 9, a: null, g: 1, f: 1, h: 0 },
    { a: 9, h: false },
    { landid: 10, a: 9, h: null },
  ];
  const expected = host(lands), actual = host(lands);
  const originalLogs = [];
  const priority = { ...rule, friend_farm_scan_modes: ['priority'], friend_farm_friends: '103' };
  await runInNewContext([logic, scanner, transport, 'runFriendFarmRound()'].join('\n'), {
    ...expected, player: { rule: priority, uin: 101 }, logger: { log: line => originalLogs.push(line) },
    FRIEND_SCAN_MODE_PRIORITY: 'priority', FRIEND_SCAN_MODE_OPERABLE: 'operable', FRIEND_SCAN_MODE_ALL: 'all',
  });
  const local = await runHelperFriends({
    callShark: async (channel, path, data) => ({ ok: true, data: actual.request({ url: '{!' + channel + '}' + path, data }) }),
  }, '101', priority, ms => actual.delay(ms / 1000));
  assert.deepEqual(actual.trace, expected.trace);
  assert.deepEqual(actual.delays, expected.delays);
  assert.equal(local.summary, originalLogs.at(-1));
  assert.equal(local.actions, 4);
  assert.deepEqual(actual.trace.filter(([path]) => path.endsWith('cgi_farm_opt')).map(([, p]) => [p.place, p.act]), [
    ['7', 'spraying'], ['7', 'spraying'], ['7', 'spraying'], ['7', 'clearWeed'], ['7', 'water'], ['3', 'water'],
  ]);
});

test('农场关闭时好友仍独立分派；停权和频控终止该轮', async () => {
  for (const stop of [{ authExpired: true }, { freqCooldownUntil: 99 }, { banUntil: 99 }]) {
    let calls = 0,
      expiry = 0;
    const result = await runSharkPlugin(
      plugin,
      { ...rule, farm_enable: false, garden_enable: false },
      {
        cgi: { callShark: assert.fail },
        onAuthExpired: () => expiry++,
        runFarmHelperFriends: (options) =>
          runHelperFriends(
            {
              callShark: async () => {
                calls++;
                return calls === 1 ? { ok: true, data: [{ uin: 102, uId: 2 }] } : { ...stop, message: '停止' };
              },
            },
            '101',
            options,
            () => {},
          ),
      },
    );
    assert.equal(calls, 2);
    assert.equal(expiry, Number(!!stop.authExpired));
    assert.equal(result.ok, false);
  }
});
import { HelperGarden } from '../src/shark/farmHelperGarden.ts';
import { parseOtherXml } from '../src/qq/gamedata.ts';

const defaults = sharkPluginById(plugin).defaultRule;
const gardenTools = parseOtherXml(
  readFileSync(new URL('../../../xml/other.xml', import.meta.url), 'utf8'),
).gardenTools;
function gardenFixture(vine, options = {}) {
  const actions = [];
  const now = 1000000;
  const engine = new HelperGarden();
  const home = {
    ecode: 0,
    lv: 1,
    vcoin: 20000,
    seedlist: [],
    toollist: [],
    garden: [],
    replist: [],
    land: vine ? [vine] : [],
    ...options.home,
  };
  const ctx = {
    now: () => now,
    tools: gardenTools,
    delay: async () => {},
    log() {},
    allowWarehouseSale: options.allowWarehouseSale,
    vipUntil: () => options.expiry ?? now + 50000,
    call: async (path, data) => {
      if (path === 'query') return { ok: true, data: { ecode: 0, newland: [{ lanid: 2, cropId: 0 }] } };
      if (data.act === 'index') return { ok: true, data: home };
      actions.push(data);
      return { ok: true, data: { ecode: 0 } };
    },
  };
  return { actions, run: (overrides) => engine.step({ ...defaults, ...overrides }, ctx, true) };
}
test('迷人藤首查至首页的间隔与原回调一致，等待中停用会撤销后续读取', async () => {
  const original = originalFunctions('src/garden/logic.jsc',
    '0C8AB762E52E3110F0E40F03AE7071DAAD102BBC0AEA0E261F73C11C40BA9F3E', 'requestVipLandInfo');
  const expected = [];
  runInNewContext(original + '\nrequestVipLandInfo()', {
    player: { rule: { garden_enable: true, garden_lands: [] } }, model: {}, logger: { log() {} },
    requestEx: (request, callback) => { expected.push(request.data.act); callback({ ecode: 0, newland: [] }); },
    delayEx: (seconds, next) => { expected.push(seconds); next(); },
    requestVipLandInfo2: () => expected.push('index'),
  });
  for (const stop of [false, true]) {
    const trace = [], release = Promise.withResolvers(), entered = Promise.withResolvers();
    let active = true;
    const ctx = {
      now: () => 1000, tools: [], vipUntil: () => 0, log() {}, active: () => active,
      async delay(seconds) { trace.push(seconds); entered.resolve(); await release.promise; },
      async call(path, fields) {
        trace.push(fields.act);
        return { ok: true, data: { ecode: 0, newland: [], land: [], seedlist: [], toollist: [], garden: [], replist: [] } };
      },
    };
    const running = new HelperGarden().step({garden_enable:true}, ctx);
    await entered.promise;
    assert.deepEqual(trace, expected.slice(0, 2));
    active = !stop;
    release.resolve();
    assert.equal((await running).ok, !stop);
    assert.deepEqual(trace, stop ? expected.slice(0, 2) : expected);
  }
});
test('花园 VIP、勾选范围、种子库存、成熟与陈旧回读', async () => {
  for (const [expiry, lands] of [
    [999999, [2]],
    [1000100, [1]],
  ]) {
    const fixture = gardenFixture(undefined, { expiry });
    await fixture.run({ garden_lands: lands });
    assert.deepEqual(fixture.actions, []);
  }
  const fixture = gardenFixture(undefined);
  await fixture.run({});
  assert.equal((await fixture.run({})).ok, false);
  assert.deepEqual(fixture.actions, [{ act: 'buy', cid: '1', num: '1' }]);
  const seed = gardenFixture(undefined, { home: { seedlist: [{ id: 1, num: 1 }] } });
  await seed.run({});
  assert.deepEqual(seed.actions, [{ act: 'plant', index: '2', cid: '1' }]);
  const harvest = gardenFixture({ index: 2, id: 1, harvest_t: 999999 });
  await harvest.run({ garden_lands: [] });
  assert.deepEqual(harvest.actions, [{ act: 'harvest', index: '2' }]);
});

for (const next of ['继续','停用','重载']) test('05 花园账号调度：收获后100毫秒及立即续跑 · '+next, async t => {
  const {AccountWorker} = await import('../src/workers/scheduler.ts');
  const start = 1000000555;
  t.mock.timers.enable({apis:['Date','setTimeout'],now:start});
  const settle = () => new Promise(resolve => setImmediate(resolve));
  const worker = Object.create(AccountWorker.prototype);
  const rule = {...defaults,garden_enable:true,garden_lands:[2],garden_auto_show:false,garden_auto_upgrade:false};
  let mature = true, enabled = true;
  const trace = [];
  Object.assign(worker,{
    session:{loggedIn:true,now:Date.now}, helperGarden:new HelperGarden(), configuredHelperRule:()=>enabled ? rule : null,
    workGate:()=>()=>true, farmEngine:{withVipLands:fn=>fn()}, gamedata:{gardenTools,crops:[]},
    helperPanel:new FarmHelperPanel(), helperWork:{},
    lastRawFarm:{user:{last_t:2000000}}, log(){},
    cgi:{async callShark(_channel,path,fields) {
      trace.push([fields.act,Date.now()-start]);
      let data={ecode:0};
      if (path==='query') data.newland=[{lanid:2,cropId:0}];
      if (fields.act==='index') Object.assign(data,{lv:1,vcoin:20000,land:mature?[{index:2,id:1,harvest_t:999999}]:[],
        seedlist:[],toollist:[],garden:[],replist:[]});
      if (fields.act==='harvest') mature=false;
      if (path==='act_vipland_shop') data={ecode:0,pkg:[],ref_t:0,s:8};
      if (fields.act==='wrank') data={ecode:0,rank:[]};
      return {ok:true,data};
    }},
  });
  const firstPanel=await worker.farmHelperPanelAction('garden');
  assert.deepEqual([firstPanel.pending,firstPanel.rows,trace],[true,null,[]]);
  const initial=worker.checkHelperGarden();
  await settle(); t.mock.timers.tick(2000); await initial;
  assert.deepEqual(trace,[['2033006',0],['index',2000],['harvest',2000]]);
  t.mock.timers.tick(99); await worker.checkHelperGarden();
  assert.equal(trace.length,3);
  if(next==='停用') enabled=false;
  if(next==='重载') worker.helperGarden=new HelperGarden();
  t.mock.timers.tick(1); await settle();
  if(next==='继续'){
    assert.deepEqual(trace.slice(3),[['index',2100],['buy',2100]]);
    t.mock.timers.tick(0); await settle();
    assert.deepEqual(trace.at(-1),['plant',2100]);
    const offset=trace.length;
    const snapshot=await worker.farmHelperPanelAction('garden');
    assert.equal(snapshot.ok,true,snapshot.summary);
    assert.equal(snapshot.rows.baseDatas[0].value2,8);
    assert.deepEqual(trace.slice(offset),[['index',2100],['wrank',2100]]);
  } else assert.equal(trace.length,3);
});
test('迷人藤自动轮售藤、购种、播种、补药和用药按确认回执连续推进', async () => {
  const now = 1000000, plots = [{lanid:2,cropId:0}];
  const rule = {...defaults,garden_auto_show:false,garden_auto_upgrade:false,garden_auto_calculate:false,
    garden_lands:[2],garden_old_lands:[],garden_use_land_tool:true,garden_land_tool_id:1,
    garden_use_speed_tool:false,garden_use_leaf_tool:false,garden_use_cd_tool:false,
    garden_sale_max_ml:500,garden_save_amount:0};
  const home = {ecode:0,lv:1,vcoin:0,land:[],seedlist:[],toollist:[],garden:[],
    replist:[{no:3,ml:20,price:2000,show:0}]};
  const vine = {index:2,id:1,plant_t:now,harvest_t:now+3600,ml:12};
  const expected = [], actual = [];
  function reply(fields) {
    if(fields.act==='2033006') return {ecode:0,newland:plots};
    if(fields.act==='index') return structuredClone(home);
    if(fields.act==='plant' || fields.act==='rs') return {ecode:0,land:[{...vine,rs:Number(fields.act==='rs')}]};
    return {ecode:0};
  }
  const original = originalFunctions('src/garden/logic.jsc',
    '0C8AB762E52E3110F0E40F03AE7071DAAD102BBC0AEA0E261F73C11C40BA9F3E',
    'requestVipLandInfo requestVipLandInfo2 analyzeExecute autoShow autoHarvest autoPlant plantSeed autoUseTool useTool autoUpgrade saleOne');
  const modelBytes = readFileSync(new URL('src/garden/model.jsc',base));
  assert.equal(createHash('sha256').update(modelBytes).digest('hex'),'add0f94f3f3382b5fd13032139b3babec82c4d84954825592a08df089ab45685');
  const methods = readFunctions(modelBytes).rows.filter(r=>/^get\w+\(\) \{/.test(r.source)).map(r=>r.source);
  const model = {};
  runInNewContext('Object.assign(model,{'+methods.join(',')+'});\n'+original+'\nrequestVipLandInfo()',{
    model, player:{rule,farm_vip_expired:now+1000}, timestamp:()=>now, vipPlantTools:gardenTools,
    logger:{log(){},error:assert.fail}, requestEx(req,cb){ expected.push(structuredClone(req.data));cb(reply(req.data)); },
    delayEx(sec,cb){expected.push(sec);if(sec===2)cb();},
  });
  const ctx = {now:()=>now,vipUntil:()=>now+1000,tools:gardenTools,log(){},delay:async sec=>actual.push(sec),
    call:async(path,p)=>{actual.push(p);return {ok:true,data:reply(p)};}};
  const runner = new HelperGarden();
  for(let i=0;i<=expected.length;i++) {
    const r = await runner.step(rule,ctx);
    assert.ok(r.ok,r.summary);
    if(!r.actions) break;
  }
  assert.deepEqual(actual,expected.slice(0,-1));
  assert.equal(expected.at(-1),10);
  assert.equal(runner.due(now+9),false);
  assert.equal(runner.due(now+10),true);
  assert.deepEqual(actual.filter(p=>typeof p==='object').map(p=>p.act),
    ['2033006','index','sale','buy','plant','buytool','rs']);
  assert.equal(model.vcoin,1500-gardenTools.find(t=>t.itemid===1).price);
  assert.deepEqual([model.seedlist[0].num,model.toollist[0].num,model.land[0].rs],[0,0,1]);
});
for (const [label, target, num, data, rule] of [
  ['土地药水', 1, 1, {}, { garden_land_tool_id: 1 }],
  ['加速药水', 15, 1, { rs: 1, plant_t: 999999 }, { garden_use_speed_tool: true }],
  ['冷却药水', 17, 1, { rs: 1, sum_tool: 60, cd: 1100001 }, { garden_use_cd_tool: true, garden_max_count: 0 }],
  ['花叶药水', 24, 7, { rs: 1, sum_tool: 3, cd: 10 }, { garden_use_leaf_tool: true }],
  [
    '延时药水',
    14,
    1,
    { rs: 1, harvest_t: 1000200, ml: 499 },
    { garden_old_lands: [2], garden_use_leaf_tool: false },
  ],
])
  test('花园按库存与时段选择' + label, async () => {
    const vine = { index: 2, id: 1, plant_t: 1, harvest_t: 1100000, ml: 20, ...data };
    const fixture = gardenFixture(vine);
    await fixture.run(rule);
    assert.deepEqual(fixture.actions, [{ act: 'buytool', tid: String(target), num: String(num) }]);
    const stocked = gardenFixture(vine, { home: { toollist: [{ id: target, num }] } });
    await stocked.run(rule);
    assert.deepEqual(stocked.actions, [{ act: 'rs', index: '2', tid: String(target) }]);
  });
test('花园展示、保留数量和有效 V 币门槛', async () => {
  const home = {
    garden: [{ index: 1, id: 10 }],
    replist: [
      { no: 10, show: 1, ml: 8 },
      { no: 11, show: 0, ml: 20, price: 520 },
    ],
  };
  const display = gardenFixture(undefined, { home });
  await display.run({ garden_auto_show: true });
  assert.deepEqual(display.actions, [{ act: 'show', id: '10', gid: '1' }]);
  const sale = gardenFixture(undefined, { home: { ...home, vcoin: 0 } });
  await sale.run({ garden_save_amount: 1 });
  assert.deepEqual(sale.actions, []);
  await sale.run({ garden_save_amount: 0 });
  assert.deepEqual(sale.actions, [{ act: 'sale', id: '11' }]);
  const desktop = gardenFixture(undefined, {allowWarehouseSale:false, home:{...home,vcoin:0}});
  await desktop.run({garden_auto_sale:true});
  assert.deepEqual(desktop.actions,[]);
  const upgrade = gardenFixture(undefined, { home: { vcoin: 1000 } });
  await upgrade.run({ garden_lands: [], garden_save_vcoin_amount: 499 });
  assert.deepEqual(upgrade.actions, [{ act: 'lvup' }]);
});
import { FarmHelperWork, EMPTY_HELPER_CACHE } from '../src/shark/farmHelper/host.ts';
import { HelperImmortals } from '../src/shark/farmHelperImmortals.ts';

function workingFarm(handler = () => undefined) {
  let cache = {};
  const calls = [],
    now = Date.parse('2026-12-09T20:00:00+08:00') / 1000;
  const ctx = {
    qq: '101',
    uid: '1',
    now: () => now,
    active: () => true,
    vipLevel: () => 1,
    vipUntil: () => now + 1800,
    crops: [],
    readCache: () => cache,
    saveCache: (v) => {
      cache = v;
    },
    nutrients: async () => ({ actions: 0 }),
    train: async () => undefined,
    log() {},
    delay: async () => {},
    cgi: {
      async callShark(channel, path, p) {
        calls.push([channel, path, p]);
        let value = handler(path, p);
        if (value === undefined) {
          if (path === 'cgi_farm_getuserseed') value = [];
          else if (path === 'cgi_farm_getusercrop') value = { crop: [] };
          else if (path === 'cgi_farm_get_virtualtools') value = { virtualtool: [] };
          else if (path === 'cgi_farm_index')
            value = { user: { uinLogin: 101, money: 20000, coupon: 3000, exp: 1000 }, farmlandStatus: [] };
          else if (path === 'cgi_farm_seedhb')
            value = {
              ecode: 0,
              seedList: [{ id: 99, count: 8 }],
              l_seed_ex: 1,
              tasks: [],
              skillList: [],
              itemList: [],
            };
          else if (path === 'cgi_farm_qzuan_query') value = { ecode: 0 };
          else assert.fail(path);
        }
        return { ok: true, data: value };
      },
    },
  };
  const runner = new FarmHelperWork();
  return {
    ctx,
    calls,
    runner,
    run: (overrides = {}, lane = 'ordinary') => runner.step(lane, { ...defaults, ...overrides }, ctx, true),
  };
}
const tomato = '农•功能[番茄]@0.0.1';
function packaged(pkg, path, name) {
  const bytes = readFileSync(new URL('../../../_shark/' + pkg + '/' + path + '.jsc', import.meta.url));
  return readFunctions(bytes).rows.find(row => row.name === name).source;
}

function tomatoExchange(ctx, vipLevel = 0) {
  // The worker persists farmPlugin01 separately from farmHelperCache.<uid>.
  let cache = {};
  return createFarmPlugin({
    ...ctx,
    identity: () => ({qq:ctx.qq, uid:ctx.uid, vipLevel}),
    readCache: () => cache,
    saveCache: value => { cache = value; },
    otherConfig: () => null,
    crops: () => [],
    itemName: () => undefined,
    lock: (_key, action) => action(),
  });
}

test('01 与 05 土地评级按各自日期判断领取，共用同一份奖励', async () => {
  const exchange = packaged(tomato, 'src/farm/exchange', 'passExchange');
  const helper = name => packaged(plugin, 'src/logic', name);
  const loop = helper('mainLoop');
  const start = loop.indexOf('if (player.rule.farm_judge_score)');
  const end = loop.indexOf('if (player.rule.farm_yingyangye_task', start);
  assert.ok(start >= 0 && end > start);
  const rating = [packaged(plugin, 'src/slim-state', 'slimJudgeInfo'), packaged(plugin, 'src/utils', 'fmtdt'),
    helper('getjudgescore'), helper('drawjudgescore'), '(async () => {' + loop.slice(start, end) + '})()'].join('\n');
  const day = ts => new Date((ts + 28800) * 1000).toISOString().slice(0, 10);
  for (const order of [[1,5], [5,1]]) {
    for (const scenario of ['及时回读', '旧快照', '首次拒绝', '已领', '未来日期']) {
      async function replay(original) {
        const trace = [];
        let paid = 0, actor, attempts = 0;
        const h = workingFarm(request);
        const now = h.ctx.now();
        let draw = scenario === '未来日期' ? now + 86400 : scenario === '已领' ? now : now - 86400;
        function request(path) {
          if (path === 'cgi_farm_judge_score_index') {
            const seen = scenario === '旧快照' ? now - 86400 : draw;
            trace.push([actor,'读取',seen]);
            return { ecode:0, draw:seen };
          }
          if (path === 'cgi_farm_judge_score_draw') {
            attempts++;
            const refused = draw >= now || (scenario === '首次拒绝' && attempts === 1);
            trace.push([actor,'领取',refused ? -1 : 0]);
            if (!refused) { draw = now; paid++; }
            return { ecode:refused ? -1 : 0 };
          }
        }
        const runtime = tomatoExchange(h.ctx);
        const rule = { enable_exchange:true, landRating:true, farm_judge_score:true };
        const actpost = (_sec, _label, url) => request(url.slice('{!nc}'.length));
        const time = { isToday:ts => day(ts) === day(now), getDateString:day, getTimeString:() => '' };
        for (actor of order) {
          if (original) {
            const context = { player:{rule}, time, today:day(now), actpost, state:{}, logger:{log(){}, error(){}},
              P:'兑换', COUPON_PACKS:[], bizUtils:{actpost}, slog(){} };
            await runInNewContext(actor === 1 ? exchange + '\npassExchange({})' : rating, context);
          } else {
            const result = actor === 1 ? await runtime.run(rule, () => true) : await h.run({farm_judge_score:true});
            if (!result.ok) {
              assert.deepEqual(trace.at(-1), [actor,'领取',-1]);
              assert.match(result.summary, /领取失败/);
            }
          }
        }
        return {trace, paid, attempts};
      }
      const reference = await replay(true);
      assert.deepEqual(await replay(false), reference, order + ' ' + scenario);
      assert.equal(reference.paid, ['已领','未来日期'].includes(scenario) ? 0 : 1);
      assert.equal(reference.attempts, {及时回读:1, 旧快照:2, 首次拒绝:2, 已领:0, 未来日期:1}[scenario]);
    }
  }
});

test('01/05 同账号兑券逐包核对拒绝日戳、余额和次轮扣款', async () => {
  const exchange = packaged(tomato, 'src/farm/exchange', 'passExchange');
  const main = packaged(plugin, 'src/logic', 'mainLoop');
  const start = main.indexOf('if (player.rule.money_coupon_change');
  const end = main.indexOf('if (player.rule.vip_buy_fertilizer', start);
  assert.ok(start >= 0 && end > start);
  const helper = packaged(plugin, 'src/logic', 'to_exchangecoupon') +
    '\n(async () => {' + main.slice(start, end) + '})()';
  const rule = { enable_exchange:true, exchangeCoupon:1, money_coupon_change:'1,20000,3' };
  for (const order of [[1,5], [5,1]]) {
    for (const scenario of ['及时余额', '旧余额', '首轮暂拒', '首轮已兑', '余额不足']) {
      async function replay(original) {
        let money = scenario === '余额不足' ? 19999 : 20000;
        let coupons = 0, actor, round;
        let alreadyRedeemed = scenario === '首轮已兑';
        const trace = [];
        const visibleMoney = () => scenario === '旧余额' ? 20000 : money;
        function request(path, fields) {
          if (path === 'cgi_farm_index') return {user:{uinLogin:101, money:visibleMoney(), coupon:coupons, exp:1000}, farmlandStatus:[]};
          if (path !== 'cgi_farm_money_coupon_change') return;
          let direction = '';
          if (round === 1 && scenario === '首轮暂拒') direction = '请稍后';
          else if (alreadyRedeemed) direction = '今日已兑换';
          else if (money < 20000) direction = '金币不足';
          const reply = direction ? {ecode:-1,direction} : {ecode:0,cost_money:20000,add_coupon:3};
          if (!direction) {
            money -= 20000;
            coupons += 3;
            alreadyRedeemed = true;
          }
          trace.push([round,actor,fields.chgid,{...reply},money,coupons]);
          return reply;
        }
        const h = workingFarm(request);
        let now = h.ctx.now();
        h.ctx.now = () => now;
        const caches = {1:originalCache(h.ctx.now),5:originalCache(h.ctx.now)};
        const runtime = tomatoExchange(h.ctx);
        const actpost = (_sec,_label,url,fields) => request(url.slice('{!nc}'.length),fields);
        for (round = 1; round <= 2; round++, now += 3601) {
          for (actor of order) {
            if (original) {
              const cache = caches[actor];
              const farm_cache = JSON.parse(cache.get('farm_cache') || '{"money_coupon_change":""}');
              const context = {player:{rule}, state:{ncinfo:{wealth:{money:visibleMoney(),coupon:coupons}}},
                farm_cache, cache, today:'2026-12-09', todayStr:() => '2026-12-9', time:{getTime:() => now},
                actpost, bizUtils:{actpost}, P:'兑换', COUPON_PACKS:[], getBigNum:String, slog(){}, logger:{log(){},error(){}}};
              await runInNewContext(actor === 1 ? exchange + '\npassExchange({})' : helper, context);
            } else if (actor === 1) await runtime.run(rule, () => true);
            else await h.run({money_coupon_change:rule.money_coupon_change});
          }
        }
        return {trace,money,coupons};
      }
      const expected = await replay(true);
      assert.deepEqual(await replay(false), expected, order + ' ' + scenario);
      assert.equal(expected.coupons, ['余额不足','首轮已兑'].includes(scenario) ? 0 : 3);
      assert.equal(expected.money, scenario === '余额不足' ? 19999 : scenario === '首轮已兑' ? 20000 : 0);
      assert.equal(expected.trace.filter(([,actor]) => actor === 1).length,2);
      if (scenario === '余额不足') assert.equal(expected.trace.filter(([,actor]) => actor === 5).length,0);
      assert.deepEqual(expected.trace.filter(([round]) => round === 2).map(([,actor]) => actor),
        scenario === '首轮暂拒' && order[0] === 5 ? [5,1] : [1]);
    }
  }
});

test('01/05 共用普通化肥库存，保留两包的分批数量、字段与失败后余数', async () => {
  const src = name => packaged(tomato, 'src/farm/exchange', name);
  const exchange = [src('backpackFertilizerCount'), src('passExchange'), 'passExchange({})'].join('\n');
  const main = packaged(plugin, 'src/logic', 'mainLoop');
  const start = main.indexOf('if (player.rule.vip_buy_fertilizer');
  const end = main.indexOf('if (player.rule.coupon_buy_fertilizer', start);
  assert.ok(start >= 0 && end > start);
  const helper = packaged(plugin, 'src/logic', 'buy_fertilizer_vip') +
    '\n(async () => {' + main.slice(start,end) + '})()';
  for (const order of [[1,5],[5,1]]) {
    for (const [missing, stale, rejectFirst] of [[0,false,false],[1000,false,false],[1000,true,false],
      [1999,false,false],[1999,false,true],[1999,true,true]]) {
      async function replay(original) {
        const writes = [];
        let stock = 99999 - missing, actor;
        const seen = () => stale ? 99999 - missing : stock;
        const bag = () => [{tId:1,type:3,amount:seen()}];
        function request(path, fields) {
          if (path === 'cgi_farm_getuserseed') return bag();
          if (path !== 'cgi_farm_tool_vip') return;
          const num = Number(fields.itemNum);
          const refused = (rejectFirst && !writes.length) || stock + num > 99999;
          if (!refused) stock += num;
          writes.push([actor,{...fields},refused ? -1 : 0]);
          return {ecode:refused ? -1 : 0,direction:refused ? '库存上限' : ''};
        }
        const h = workingFarm(request);
        const runtime = tomatoExchange(h.ctx, 1);
        const rule = {enable_exchange:true,exchangeFertilizer:true,vip_buy_fertilizer:true};
        const actpost = (_sec,_label,url,fields) => request(url.slice('{!ncf}'.length),fields);
        for (actor of order) {
          if (original) {
            const context = {player:{rule,farm_vip_level:1,farm_vip_expired:h.ctx.now()+1800}, time:{getTime:h.ctx.now},
              timestamp:h.ctx.now, state:{rep_fertilizer:{1:{amount:seen()}}}, actpost, bizUtils:{actpost},
              ncApi:{getUserSeed:bag}, P:'兑换', COUPON_PACKS:[], slog(){}, delay(){}, logger:{log(){}, error(){}}};
            await runInNewContext(actor === 1 ? exchange : helper, context);
          } else if (actor === 1) await runtime.run(rule, () => true);
          else await h.run({vip_buy_fertilizer:true});
        }
        return {writes, stock};
      }
      const reference = await replay(true);
      assert.deepEqual(await replay(false), reference, [order,missing,stale,rejectFirst].join('/'));
      if (missing === 1000 && !stale) {
        assert.deepEqual(reference.writes.map(([actor,data]) => [actor,data.itemNum]),
          order[0] === 1 ? [[1,1000]] : [[5,999],[5,1]]);
      }
      assert.ok(reference.stock <= 99999);
    }
  }
});

test('普通地读取八个快照，按游戏日兑券，当日二轮不重复', async () => {
  const h = workingFarm((path) =>
    path === 'cgi_farm_money_coupon_change' ? { ecode: 0, add_coupon: 3 } : undefined,
  );
  for (let i = 0; i < 2; i++) {
    const r = await h.run({ money_coupon_change: '1,20000,3' });
    assert.ok(r.ok, r.summary);
  }
  assert.deepEqual(
    h.calls.slice(0, 8).map((c) => c[1]),
    [
      'cgi_farm_qzuan_query',
      'cgi_farm_seedhb',
      'cgi_farm_seedhb',
      'cgi_farm_getuserseed',
      'cgi_farm_getusercrop',
      'cgi_farm_getusercrop',
      'cgi_farm_get_virtualtools',
      'cgi_farm_index',
    ],
  );
  assert.equal(h.calls.filter((c) => c[1] === 'cgi_farm_money_coupon_change').length, 1);
});
test('库存分别锁定种子果实，售前解锁并带点券仓标志', async () => {
  const h = workingFarm((path, p) => {
    if (path === 'cgi_farm_getuserseed') return [{ cId: 7, amount: 2, isLock: 0 }];
    if (path === 'cgi_farm_getusercrop') return { crop: [{ cId: p.buyway ? 9 : 8, amount: 3, isLock: 0 }] };
    if (path === 'cgi_farm_set_lock') return { ecode: 0 };
    if (path === 'cgi_farm_sale') return { money: 100 };
  });
  const r = await h.run({ seed_lock: '7', fruit_lock: '8,9', fruit_sale: '8,9' });
  assert.ok(r.ok, r.summary);
  assert.deepEqual(
    h.calls.filter((c) => c[1] === 'cgi_farm_set_lock').map((c) => c[2]),
    [{ crop: '7:1', locktype: 1 }, { crop: '8:1' }, { crop: '9:1' }, { crop: '8:0' }, { crop: '9:0' }],
  );
  assert.deepEqual(
    h.calls.filter((c) => c[1] === 'cgi_farm_sale').map((c) => [c[2].cId, c[2].number, c[2].buyway]),
    [
      [8, 3, undefined],
      [9, 3, 1],
    ],
  );
});
test('星期三20点阳光兑换至限额，节气积分按已领位跳过，23点跳过偷取', async () => {
  const h = workingFarm((path, p) => {
    if (path !== 'cgi_farm_seedhb') return;
    if (p.act === 4)
      return {
        ecode: 0,
        sun: 300,
        itemList: [{ itemId: 1, name: '节气点', num: 100, price: 80, buyTimes: 1, buyTimesLimit: 3 }],
      };
    if (p.act === 9)
      return { ecode: 0, score: 600, score_gift_ex: '01', seedList: [{ id: 99, count: 4 }], l_seed_ex: 1 };
    if (p.act === 18 || p.act === 5) return { ecode: 0, pkg: [] };
  });
  const r = await h.run({ jieqi_enable: true, score_reward: true, tool_exchange: [1] }, 'seasonal');
  assert.ok(r.ok, r.summary);
  const writes = h.calls.filter((c) => [5, 18].includes(c[2].act)).map((c) => c[2]);
  assert.deepEqual(writes, [
    { act: 18, id: 2 },
    { act: 5, id: 1, type: 2 },
    { act: 5, id: 1, type: 2 },
  ]);
  assert.equal(h.runner.seasonalPanel.score, 600);
  h.ctx.now = () => Date.parse('2026-12-09T23:00:00+08:00') / 1000;
  h.calls.length = 0;
  assert.ok((await h.run({ jieqi_enable: true, steal_seed: true }, 'steal')).ok);
  assert.deepEqual(h.calls, []);
});
test('小仙顺序、60秒重试、删除显式开关、只收一次俸禄', async () => {
  for (const remove of [false, true]) {
    const runner = new HelperImmortals(),
      trace = [],
      delays = [];
    let offers = 0;
    const cgi = {
      async callShark(_, path, params) {
        trace.push([path, params]);
        const data =
          path === 'cgi_farm_getFriendList'
            ? [
                { uin: 11, uId: 1 },
                { uin: 22, uId: 2 },
              ]
            : path === 'cgi_farm_sx_dedicate_list'
              ? { ecode: 0, id: 92000 + Number(params.ownerId), validTime: 1001 }
              : path === 'cgi_farm_sx_dedicate'
                ? { ecode: [-10000, 0, -10002][offers++] }
                : { ecode: 0, money: 5 };
        return { ok: true, data };
      },
    };
    const r = {
      xiaoxian_enable: true,
      xiaoxian_modules: [1, 2],
      xiaoxian_dedicate: [2, 1],
      xiaoxian_delete_friend: remove,
    };
    await runner.run(
      r,
      cgi,
      () => 1000,
      false,
      async (ms) => {
        delays.push(ms);
      },
    );
    await runner.run(
      r,
      cgi,
      () => 9999,
      false,
      async () => {},
    );
    assert.deepEqual(
      trace.filter((c) => c[0] === 'cgi_farm_sx_dedicate').map((c) => c[1].ownerId),
      ['2', '2', '1'],
    );
    assert.deepEqual(delays, [60000, 5000, 5000]);
    assert.equal(trace.filter((c) => c[1].act === 'del').length, Number(remove));
    assert.equal(trace.at(-1)[0], 'cgi_farm_sx_get_money');
    assert.equal(trace.filter((c) => c[0] === 'cgi_farm_sx_get_money').length, 1);
  }
});
test('评级按北京时间判日；VIP 资格、999 分批余数与点券肥库存、余额、每日缓存', async () => {
  for (const member of [false, true]) {
    let draw = 0;
    const h = workingFarm((path, p) => {
      if (path === 'cgi_farm_judge_score_index') return { ecode: 0, draw };
      if (path === 'cgi_farm_judge_score_draw') {
        draw = h.ctx.now();
        return { ecode: 0 };
      }
      if (path === 'cgi_farm_getuserseed')
        return [
          { tId: 1, type: 3, amount: 98999 },
          { tId: 2, type: 3, amount: 1 },
        ];
      if (path === 'cgi_farm_tool_vip') return { ecode: 0 };
      if (path === 'cgi_farm_gettools') return [{ tName: '高速化肥礼包', type: 3, tId: 22, coupon_price: 3000 }];
      if (path === 'cgi_farm_buy_tools') return { ecode: 0, coupon: -3000 };
    });
    h.ctx.vipUntil = () => h.ctx.now() + (member ? 1 : 0);
    const options = { vip_buy_fertilizer: true, coupon_buy_fertilizer: 2, farm_judge_score: true };
    const r = await h.run(options);
    assert.ok(r.ok, r.summary);
    assert.deepEqual(
      h.calls.filter((c) => c[1] === 'cgi_farm_tool_vip').map((c) => c[2].itemNum),
      member ? [999, 1] : [],
    );
    await h.run({ ...options, vip_buy_fertilizer: false });
    assert.equal(h.calls.filter((c) => c[1] === 'cgi_farm_judge_score_draw').length, 1);
    assert.equal(h.calls.filter((c) => c[1] === 'cgi_farm_buy_tools').length, 1);
  }
});
for (const [flag, prior, endpoint, price] of [
  [1, 0, 'cgi_farm_upgrade', 'money'],
  [2, 1, 'cgi_farm_upgrade_black', 'money'],
  [4, 2, 'cgi_farm_upgrade_gold_land', 'money'],
  [8, 4, 'cgi_farm_upgrade_zi', 'coupon'],
  [16, 8, 'cgi_farm_upgrade_lan', 'coupon'],
  [32, 16, 'cgi_farm_upgrade_newblack', 'coupon'],
])
  test('土地等级 ' + flag + ' 消耗与前置土地', async () => {
    const h = workingFarm((path, p) => {
      if (path === 'cgi_farm_index')
        return {
          user: { uinLogin: 101, exp: 10000, money: 90, coupon: 90 },
          farmlandStatus: [{ a: 0, bitmap2: prior }, ...Array.from({ length: 17 }, () => ({ a: 0, bitmap2: 32 }))],
        };
      if (path === 'cgi_farm_get_virtualtools')
        return { virtualtool: [274, 275, 276, 2173, 2174, 1575, 1576, 1577, 1578].map((id) => ({ id, num: 1 })) };
      if (path === endpoint)
        return {
          ecode: 0,
          place: 0,
          level: 1,
          money: 90,
          coupon: 90,
          red: 1,
          huang: 1,
          bai: 1,
          sanse: 1,
          qicai: 1,
          lan: 1,
          lv: 1,
        };
    });
    const r = await h.run({ reclaim_upgrade_land: [flag] });
    assert.ok(r.ok, r.summary);
    const calls = h.calls.filter((c) => c[1] === endpoint);
    assert.equal(calls.length, 2);
    assert.equal(calls[1][2].place, 0);
    assert.equal(calls[1][2][price], 90);
    assert.equal(calls[1][2][flag === 1 ? 'confirm' : 'op'], 1);
  });
test('扩地逐报价，等级或余额不足即停', async () => {
  let claims = 0;
  const h = workingFarm((path) => {
    if (path === 'cgi_farm_reclaimpay')
      return { ecode: 0, placeid: claims + 1, level: 0, money: claims ? 20000 : 100 };
    if (path === 'cgi_farm_reclaim') {
      claims++;
      return { ecode: 0 };
    }
  });
  const r = await h.run({ reclaim_upgrade_land: [99] });
  assert.ok(r.ok, r.summary);
  assert.equal(claims, 1);
});
test('普通地先按健康状态重复动作，按区域、种子优先级与库存播种；阶段及收前施肥缓存', async () => {
  for (const pre of [false, true]) {
    const h = workingFarm((path, p) => {
      if (path === 'cgi_farm_getuserseed')
        return [
          { cId: 40, amount: 3 },
          { tId: 1, type: 3, amount: 8 },
        ];
      if (path === 'cgi_farm_index')
        return {
          user: { uinLogin: 101, money: 500 },
          farmlandStatus: [{ a: 0 }, { a: 40, b: 1, q: h.ctx.now() - 1, j: 0, g: 2, f: 1, h: 0 }],
        };
      if (path === 'cgi_farm_opt') return { code: 1, exp: 1 };
      if (path === 'cgi_farm_plant')
        return { code: 1, planttime: h.ctx.now(), status: { plantTime: h.ctx.now() } };
    });
    h.ctx.crops = [
      {
        id: 40,
        name: '牧草',
        level: 1,
        harvestNum: 1,
        seedPrice: 2,
        growthStageSeconds: [100, 200, 300, 400, 500, 500],
        stageTexts: ['1', '2', '3', '4', '5'],
      },
    ];
    const options = {
      farm_plant: ['1=999,40'],
      keep_health: true,
        farm_preharvest_fertilize: ['120-2:1=1'],
        farm_fertilize: pre ? [] : ['2:1-100:101-1=1'],
    };
    const r = await h.run(options);
    assert.ok(r.ok, r.summary);
    assert.deepEqual(
      h.calls.filter((c) => c[1] === 'cgi_farm_plant').map((c) => c[2].act),
      ['planting', 'fertilize'],
    );
    assert.deepEqual(
      h.calls.filter((c) => c[1] === 'cgi_farm_opt').map((c) => c[2].act),
      ['spraying', 'spraying', 'clearWeed', 'water'],
    );
    await h.run(options);
    assert.equal(h.calls.filter((c) => c[2].act === 'fertilize').length, 1);
  }
});
test('普通地成熟延时与拒铲，手套依库存、周日程和成熟条件', async () => {
  const h = workingFarm((path, p) => {
    if (path === 'cgi_farm_index')
      return { user: { uinLogin: 101 }, farmlandStatus: [{ a: 99, b: 6, j: 0, q: start - 550 }] };
    if (path === 'cgi_farm_get_virtualtools')
      return {
        virtualtool: [
          { id: 85, num: 1 },
          { id: 148, num: 1 },
        ],
      };
    if (path === 'cgi_farm_virtualtool_exchange') return { ecode: 0, stamp: start + 99 };
    if (path === 'cgi_farm_plant') return { code: 1, status: { harvestTimes: 1, cropStatus: 7, plantTime: 0 } };
  });
  const start = h.ctx.now();
  h.ctx.crops = [
    {
      id: 99,
      name: '节气',
      harvestNum: 1,
      growthStageSeconds: [100, 200, 300, 400, 500, 900],
      stageTexts: ['1', '2', '3', '4', '5'],
    },
  ];
  const opts = { harvest_delay: 15, scarify_refuse: true };
  await h.run(opts);
  h.ctx.now = () => start + 14;
  await h.run(opts);
  assert.equal(h.calls.filter((c) => c[2].act === 'harvest').length, 0);
  h.ctx.now = () => start + 15;
  await h.run(opts);
  assert.equal(h.calls.filter((c) => c[2].act === 'harvest').length, 1);
  for (const [plan, refuse, expected] of [
    [[], false, 0],
    [[3], true, 0],
    [[3], false, 1],
  ]) {
    h.calls.length = 0;
    await h.run({
      ...opts,
      farm_use_goldglove: true,
      farm_use_bronzeglove: true,
      glove_use_plan: plan,
      harvest_refuse: refuse,
    });
    const gloves = h.calls.filter((c) => c[1] === 'cgi_farm_virtualtool_exchange');
    assert.equal(gloves.length, expected);
    if (expected) assert.equal(gloves[0][2].id, 148);
    assert.equal(h.calls.filter((c) => c[2].act === 'scarify').length, 0);
  }
});
test('节气按周订单提交、库存不足按时放弃、上限拦截；按组升级技能', async () => {
  for (const [stock, limit, expected] of [
    [10, 5, 2],
    [0, 5, 3],
    [10, 1, 0],
  ]) {
    const h = workingFarm((path, p) => {
      if (path === 'cgi_farm_getusercrop') return { crop: [{ cId: 99, amount: stock }] };
      if (path !== 'cgi_farm_seedhb') return;
      if (p.act === 9)
        return {
          ecode: 0,
          seedList: [
            { id: 10, count: 0 },
            { id: 99, count: 9 },
          ],
          l_seed_ex: 0,
          score: 4,
        };
      if (p.act === 1)
        return {
          ecode: 0,
          finishcount: 1,
          specialcount: 0,
          tasks: [{ needId: 99, needNum: 10, special: 2, sunRatio: 10, rewards: [] }],
        };
      if (p.act === 6)
        return {
          ecode: 0,
          yinyangDian: 100,
          skillList: [{ id: 3, lv: 1, needExp: 100, effectValue: 100, nextEffectValue: 200 }],
        };
      if ([2, 3, 7, 10].includes(p.act)) return { ecode: 0, pkg: [], yinyangDian: 0 };
    });
    const r = await h.run(
      {
        jieqi_enable: true,
        seed_daily: true,
        skill_upgrade: [1],
        weekset: {
          ...defaults.weekset,
          week2: {
            ...defaults.weekset.week2,
            score_limit: 100,
            special_order: '3=2',
            order_abandon_when: '3=20',
            order_submit_limit: '3=' + limit,
          },
        },
      },
      'seasonal',
    );
    assert.ok(r.ok, r.summary);
    assert.deepEqual(
      h.calls.filter((c) => [2, 3].includes(c[2].act)).map((c) => c[2].act),
      expected ? [expected] : [],
    );
    assert.ok(h.calls.some((c) => c[2].act === 7 && c[2].skillid === 3));
    assert.ok(h.calls.some((c) => c[2].act === 10));
  }
});
test('小仙推荐每组10轮、间隔边界和过期小仙排除，空模块不收俸禄', async () => {
  const runner = new HelperImmortals();
  let clock = 1000,
    invites = 0;
  const req = {
    async callShark(_, path, p) {
      if (path === 'cgi_farm_friend' && p.act === 's') return { data: { ecode: 0, list: [11, 22] } };
      if (path === 'cgi_farm_getFriendList')
        return {
          data: [
            { uin: 11, uId: 1 },
            { uin: 22, uId: 2 },
          ],
        };
      if (path === 'cgi_farm_sx_dedicate_list')
        return { data: { ecode: 0, id: 92004, validTime: clock + (p.ownerId === '2' ? 1 : 0) } };
      assert.deepEqual([path, p], ['cgi_farm_friend', { act: 'invit', fuin: '22' }]);
      invites++;
      return { data: { ecode: 0 } };
    },
  };
  const run = () =>
    runner.run(
      { xiaoxian_enable: true, xiaoxian_modules: [], xiaoxian_add_friends: [4], xiaoxian_interval: 60 },
      req,
      () => clock,
      false,
      async () => {},
    );
  await run();
  clock += 59;
  await run();
  assert.equal(invites, 10);
  clock++;
  await run();
  assert.equal(invites, 20);
});
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { resolveStoredSharkRule } from '../src/shark/engine.ts';
async function runPackagedFarm(oracle, opts) {
  const functions = [];
  for (const path of ['src/logic', 'src/slim-state', 'src/utils']) {
    const raw = readFileSync(new URL(path + '.jsc', base));
    if (path === 'src/logic')
      assert.equal(
        createHash('sha256').update(raw).digest('hex'),
        '7299f7cc034167724b23232b16c4175873964c7824a32c53443c632f7cd1b066',
      );
    functions.push(
      ...readFunctions(raw)
        .rows.filter((r) => /^(?:async )?function [\w$]+\(/.test(r.source))
        .map((r) => r.source),
    );
  }
  const cache = new Map();
  const logs = [];
  await runInNewContext(functions.join('\n') + '\nrunMainLoopOnce()', {
    mainLoopRunOnce: false,
    player: { uin: 101, uid: '1', rule: opts, platform:14, version:1,
      farm_vip_level:oracle.ctx.vipLevel(), farm_vip_expired:oracle.ctx.vipUntil() },
    cache,
    state: {},
    logger: { log: message => logs.push(message), warn() {}, error() {} },
    time: {
      getTime: oracle.ctx.now,
      getDayOfWeek: () => 3,
      getMinutes: () => new Date(oracle.ctx.now() * 1000).getUTCMinutes(),
      getSeconds: () => new Date(oracle.ctx.now() * 1000).getUTCSeconds(),
      getDateString: () => '2026-12-09',
      getTimeString: () => '20:00:00',
    },
    ensureCropData() {},
    cropData: {},
    cropsParames: {},
    seed_flag: {},
    shiguang_seed_id: [],
    VIP_API: { QUERY: '{!nc}query' },
    async actpost(sec, name, url, p) {
      if (url === '{!nc}query' && p.act === '2033006') return { ecode: 0, newland: [] };
      const [, ch, path] = /^\{!(\w+)\}(.+)$/.exec(url);
      return (await oracle.ctx.cgi.callShark(ch, path, p)).data;
    },
  });
  return logs;
}
test('单轮普通地在同一原包函数与本地入口产生相同的工作请求', async () => {
  const handler = (path, p) => {
    if (path === 'cgi_farm_getuserseed') return [{ cId: 40, amount: 2 }];
    if (path === 'cgi_farm_getusercrop') return { crop: p.buyway ? [] : [{ cId: 8, amount: 2, isLock: 0 }] };
    if (path === 'cgi_farm_index')
      return { user: { uinLogin: 101, money: 20000, coupon: 3000, exp: 1000 }, farmlandStatus: [{ a: 0 }] };
    if (path === 'cgi_farm_set_lock' || path === 'cgi_farm_money_coupon_change') return { ecode: 0 };
    if (path === 'cgi_farm_plant' && p.act === 'planting') return { code: 1, planttime: 1796846400 };
  };
  const opts = {
    ...defaults,
    seed_lock: '40',
    fruit_lock: '8',
    farm_plant: ['2-60=7','0-52=40'],
    farm_fertilize: ['0-101:2:1=1'],
    money_coupon_change: '1,20000,3',
  };
  const local = workingFarm(handler),
    oracle = workingFarm(handler);
  const r = await local.run(opts);
  assert.ok(r.ok, r.summary);
  await runPackagedFarm(oracle, opts);
  assert.deepEqual(JSON.parse(JSON.stringify(oracle.calls)), local.calls);
  assert.equal(local.runner.farmPanel.farmlandStatus[0].a,40);
  assert.equal(local.runner.farmPanel.farmlandStatus[0].q,1796846400);
});

test('普通地种肥仓库业务拒绝后继续读快照并领取评级，空回包仍终止本轮', async () => {
  const refusal = { ecode: -2, direction: '种肥仓库未开放' };
  const opts = { ...defaults, farm_judge_score: true };
  const work = bag => workingFarm(path => {
    if (path === 'cgi_farm_getuserseed') return bag;
    if (path === 'cgi_farm_judge_score_index') return { ecode: 0, draw: 0 };
    if (path === 'cgi_farm_judge_score_draw') return { ecode: 0 };
  });
  const local = work(refusal), oracle = work(refusal);
  const result = await local.run(opts);
  await runPackagedFarm(oracle, opts);
  assert.equal(result.ok, false);
  assert.equal(result.summary, refusal.direction);
  assert.deepEqual(JSON.parse(JSON.stringify(oracle.calls)), local.calls);
  assert.deepEqual(local.calls.slice(3).map(([, path]) => path), [
    'cgi_farm_getuserseed', 'cgi_farm_getusercrop', 'cgi_farm_getusercrop', 'cgi_farm_get_virtualtools',
    'cgi_farm_index', 'cgi_farm_judge_score_index', 'cgi_farm_judge_score_draw',
  ]);

  const unreadable = work(null);
  const stopped = await unreadable.run(opts);
  assert.equal(stopped.ok, false);
  assert.equal(stopped.summary, '回包不明，等待回读');
  assert.deepEqual(unreadable.calls, local.calls.slice(0, 4));

  const desktop = work(refusal);
  desktop.ctx.dailyOnly = true;
  assert.equal((await desktop.run(opts)).summary, '种子与肥料库存读取失败');
  assert.deepEqual(desktop.calls, local.calls.slice(0, 4));
});

test('普通地按本轮结束时刻计算下一整点后一分钟', async () => {
  const start = Date.parse('2026-12-09T20:58:00+08:00') / 1000;
  for (const [elapsed, wait] of [[90, 90], [121, 1860]]) {
    const make = () => {
      let now = start;
      const worker = workingFarm(path => {
        if (path === 'cgi_farm_index') now = start + elapsed;
      });
      worker.ctx.now = () => now;
      return worker;
    };
    const local = make(), oracle = make();
    const result = await local.run();
    assert.ok(result.ok, result.summary);
    assert.equal((await runPackagedFarm(oracle, defaults)).at(-1), `暂停${wait}秒后继续`);
    assert.equal(local.runner.due('ordinary', start + elapsed + wait - 1), false);
    assert.equal(local.runner.due('ordinary', start + elapsed + wait), true);

    const desktop = make();
    desktop.ctx.dailyOnly = true;
    assert.ok((await desktop.run()).ok);
    assert.equal(desktop.runner.due('ordinary', start + elapsed + 179), false);
    assert.equal(desktop.runner.due('ordinary', start + elapsed + 180), true);
  }
});

test('节气订单放弃倒计时按打开面板时刻计算，下一轮读失败时清空', async () => {
  const start = 1800000000;
  const task = {abandon:1,abandontime:start,special:0,needId:99,needNum:4};
  let now = start, failOrder = false;
  const h = workingFarm((path,p) => {
    if(path==='cgi_farm_seedhb' && p.act===1) return failOrder ? {ecode:-1} : {ecode:0,tasks:[{...task}]};
  });
  h.ctx.now = () => now;
  assert.ok((await h.run({jieqi_enable:true},'seasonal')).ok);
  const calls = h.calls.length;
  const oracle = originalFunctions('src/jieqi/logic.jsc','CE09B1A3AB0ACA2D17DC26AAB04BF044010B0C7485F75C8278B4081F7813E21F','getJieqiShowData');
  for(now of [start,start+899,start+900,start+901]) {
    const rows = await runInNewContext(oracle+'\ngetJieqiShowData()',{
      jieqiModel:{loaddata:true,orderinfo:{tasks:[task]},shop_tool:{},jieqiinfo:{},skillinfo:{},rep_crop:{}},
      cropData:{},time:{getTime:()=>now},fmtsec:s=>new Date(s*1000).toISOString().slice(11,19),
    });
    assert.equal(h.runner.seasonalPanel.orderData[0].status,rows.orderData[0].status);
    assert.equal(h.calls.length,calls);
  }
  failOrder = true;
  assert.equal((await h.run({jieqi_enable:true},'seasonal')).ok,false);
  assert.equal(h.runner.seasonalPanel,null);
});

test('花园撤下旧藤遇 -12 等一秒，空槽放置失败仍按二十秒重查', async () => {
  const oracle = originalFunctions('src/garden/logic.jsc',
    '0C8AB762E52E3110F0E40F03AE7071DAAD102BBC0AEA0E261F73C11C40BA9F3E','autoShow');
  for(const slot of [0,7]) {
    const home = {ecode:0,lv:1,vcoin:0,land:[],seedlist:[],toollist:[],
      garden:[{index:1,id:slot}],replist:[{no:7,ml:20,show:1},{no:8,ml:30,show:0}]};
    const expected = [], local = [];
    const rule = {...defaults,garden_auto_show:true};
    const refusal = {ecode:-1,ret:-12,direction:'暂不可展示'};
    let seconds;
    runInNewContext(oracle+'\nautoShow()', {model:{...home,canShow:true},player:{rule},logger:{warn(){}},
      delayEx:s=>{seconds=s},analyzeExecute(){},requestVipLandInfo(){},
      requestEx:(req,callback)=>{expected.push(structuredClone(req.data));callback(refusal)}});
    const runner = new HelperGarden();
    const result = await runner.step(rule,{now:()=>1000,vipUntil:()=>2000,tools:[],log(){},delay:async()=>{},
      call:async(path,data)=>{
        if(path==='query')return {ok:true,data:{ecode:0,newland:[]}};
        if(data.act==='index')return {ok:true,data:home};
        local.push(data);return {ok:false,data:refusal};
      }});
    assert.equal(result.ok,false);
    assert.deepEqual(local,expected);
    assert.equal(seconds,slot ? 1 : 20);
    assert.equal(runner.due(999+seconds),false);
    assert.equal(runner.due(1000+seconds),true);
  }
});
test('花园展示遇孤立仓库编号时按原包选择撤下位置并直接补位', async () => {
  const oracle = originalFunctions('src/garden/logic.jsc',
    '0C8AB762E52E3110F0E40F03AE7071DAAD102BBC0AEA0E261F73C11C40BA9F3E','autoShow');
  const rule = {...defaults,garden_auto_show:true};
  for (const [first, second] of [[7,999],[999,7],['7',7]]) {
    const home = {ecode:0,lv:1,vcoin:0,land:[],seedlist:[],toollist:[],
      garden:[{index:1,id:first},{index:2,id:second}],replist:[{no:7,ml:20,show:1},{no:8,ml:30,show:0}]};
    const model = {...structuredClone(home),canShow:true};
    const expected = [], writes = [], reads = [];
    runInNewContext(oracle+'\nfunction analyzeExecute() { autoShow(); }\nautoShow();', {
      model,player:{rule},requestEx:(request,done)=>{expected.push(structuredClone(request.data));done({ecode:0});},
    });
    assert.deepEqual(expected,[{act:'show',id:String(first),gid:'1'},{act:'show',id:'8',gid:'1'}]);

    const garden = new HelperGarden();
    const ctx = {now:()=>1000,vipUntil:()=>2000,tools:[],delay:async()=>{},log(){},
      call:async(path,data)=>{
        if(path==='query'){reads.push(path);return {ok:true,data:{ecode:0,newland:[]}};}
        if(data.act==='index'){reads.push(data.act);return {ok:true,data:home};}
        writes.push(data);
        return {ok:true,data:{ecode:0}};
      }};
    await garden.step(rule,ctx);
    await garden.step(rule,ctx);
    assert.deepEqual(writes,expected);
    assert.deepEqual(reads,['query','index']);
    assert.deepEqual(garden.panelSnapshot.home.garden,model.garden);
    assert.deepEqual(garden.panelSnapshot.home.replist,model.replist);
  }
});

test('四种偷种策略、兜底前后、每日上限及同日重入', async () => {
  for (const [way, hour, expected] of [
    [1, 21, 4],
    [2, 21, 7],
    [3, 21, 10],
    [4, 21, 1],
    [4, 22, 10],
  ]) {
    const h = workingFarm((path, p) => {
      if (path === 'cgi_farm_getFriendList') return [{ uin: 300, uId: 30 }];
      if (path === 'cgi_farm_getstatus_filter') return { status: { 300: 1 } };
      if (path === 'cgi_farm_index')
        return { farmlandStatus: Array.from({ length: 12 }, () => ({ a: 99, b: 6, j: 0 })) };
      if (path === 'cgi_farm_plant') return { status: { output: 4 } };
      if (path === 'cgi_farm_steal_v2')
        return [{ harvest: 1, farmlandIndex: p.place, isTerm24Seed: 1, seedId: 99 }];
    });
    h.ctx.now = () => Date.parse('2026-12-09T' + hour + ':00:00+08:00') / 1000;
    const opts = {
      jieqi_enable: true,
      steal_seed: true,
      weekset: {
        ...defaults.weekset,
        week1: {
          ...defaults.weekset.week1,
          steal_way: way,
          steal_list: { seed1: 1, seed2: 0, seed3: 0, seed4: 0 },
        },
      },
    };
    assert.ok((await h.run(opts, 'steal')).ok);
    assert.equal(h.calls.filter((c) => c[1] === 'cgi_farm_steal_v2').length, expected);
    assert.ok((await h.run(opts, 'steal')).ok);
    assert.equal(h.calls.filter((c) => c[1] === 'cgi_farm_steal_v2').length, expected);
  }
});
test('旧存档补齐四周，保留独立周规则和旧全局模式', () => {
  const p = sharkPluginById(plugin);
  const r = resolveStoredSharkRule(p, {
    enabled: true,
    rule: { steal_way: 3, weekset: { week1: { score_limit: 123 } }, friend_farm_scan_modes: null },
  });
  assert.equal(r.weekset.week1.steal_way, 3);
  assert.equal(r.weekset.week1.score_limit, 123);
  assert.deepEqual(r.weekset.week4, defaults.weekset.week4);
  assert.deepEqual(r.friend_farm_scan_modes, []);
});
test('账户工作轮、SQLite 持久化、同轮并发和停用', async (t) => {
  const { AccountWorker } = await import('../src/workers/scheduler.ts'),
    { CgiClient } = await import('../src/qq/cgi.ts');
  const { openDb, loadOptions } = await import('../src/db.ts');
  const { FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS } = await import('../src/config.ts');
  const { mkdtempSync } = await import('node:fs'),
    { tmpdir } = await import('node:os'),
    { join } = await import('node:path');
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-plugin05-')));
  t.after(() => db.close());
  const f = workingFarm((path) => (path === 'cgi_farm_money_coupon_change' ? { ecode: 0 } : undefined));
  const p = sharkPluginById(plugin),
    cfg = {
      [p.id]: { enabled: true, rule: { ...defaults, garden_enable: false, money_coupon_change: '1,20000,3' } },
    };
  const session = {
    qq: '101',
    uId: '1',
    loggedIn: true,
    now: () => f.ctx.now() * 1000,
    gtk: () => '',
    hasCredentials: () => true,
    authMode: () => 'oauth',
  };
  const cgi = new CgiClient(session);
  let started, unlock;
  const inside = new Promise((r) => (started = r)),
    hold = new Promise((r) => (unlock = r));
  cgi.callShark = async (ch, path, data) => {
    if (path === 'cgi_farm_qzuan_query') {
      started();
      await hold;
    }
    if (path === 'query' && String(data.act) === '2033006') return { ok: true, data: { ecode: 0, newland: [] } };
    return f.ctx.cgi.callShark(ch, path, data);
  };
  const worker = new AccountWorker(
    305,
    session,
    cgi,
    { crop() {}, crops: [], gardenTools: [] },
    { push() {} },
    FARM_DEFAULTS,
    RANCH_DEFAULTS,
    GLOBAL_DEFAULTS,
    undefined,
    undefined,
    () => cfg,
  );
  worker.workGate = () => () => true;
  worker.canWork = () => true;
  t.mock.method(globalThis, 'setTimeout', (fn) => queueMicrotask(fn));
  const manual = worker.runSharkPluginNow(p.id);
  await inside;
  await worker.checkHelperLane('ordinary');
  unlock();
  const res = await manual;
  assert.ok(res.ok, res.summary);
  const cache = loadOptions(305, 'farmHelperCache.1', EMPTY_HELPER_CACHE);
  assert.equal(JSON.parse(cache.farm_cache.value).money_coupon_change, '2026-12-09');
  await worker.runSharkPluginNow(p.id);
  assert.equal(f.calls.filter((c) => c[1] === 'cgi_farm_money_coupon_change').length, 1);
  const count = f.calls.length;
  await worker.checkHelperLane('ordinary');
  assert.equal(f.calls.length, count);
  let hostTime = 1733716800000;
  t.mock.method(Date, 'now', () => hostTime);
  worker.checkHelperRestart();
  assert.equal(worker.helperRestartAt, hostTime + 25044314);
  const beforeRestart = worker.helperWork;
  hostTime = worker.helperRestartAt - 1;
  worker.checkHelperRestart();
  assert.equal(worker.helperWork, beforeRestart);
  hostTime++;
  worker.helperQueued.add('ordinary');
  worker.checkHelperRestart();
  assert.equal(worker.helperWork, beforeRestart);
  worker.helperQueued.clear();
  worker.checkHelperRestart();
  assert.notEqual(worker.helperWork, beforeRestart);
  worker.farmNowSec = f.ctx.now;
  await worker.runSharkPluginNow(p.id);
  assert.equal(f.calls.filter((c) => c[1] === 'cgi_farm_money_coupon_change').length, 1);
  const afterRestart = f.calls.length;
  cfg[p.id].enabled = false;
  worker.onSharkConfigChanged(p.id, true);
  await worker.checkHelperLane('ordinary');
  assert.equal(f.calls.length, afterRestart);
});
test('两个工作轮并发领取每日种子，同日确认后不重领，跨日恢复', async () => {
  let count = 0,
    enter,
    release;
  const started = new Promise((r) => (enter = r)),
    hold = new Promise((r) => (release = r));
  const h = workingFarm((path, p) => {
    if (path === 'cgi_farm_seedhb' && p.act === 9)
      return { ecode: 0, l_seed_ex: 0, score: 0, seedList: [{ id: 99, count: 4 }] };
    if (path === 'cgi_farm_seedhb' && p.act === 10) {
      count++;
      return { ecode: 0, pkg: [{ id: 99, num: 1 }] };
    }
  });
  const call = h.ctx.cgi.callShark;
  h.ctx.cgi.callShark = async (ch, path, p) => {
    if (path === 'cgi_farm_seedhb' && p.act === 10 && count === 0) {
      enter();
      await hold;
    }
    return call(ch, path, p);
  };
  const ordinary = h.run();
  await started;
  const seasonal = await h.run({ jieqi_enable: true, seed_daily: true }, 'seasonal');
  assert.ok(seasonal.ok, seasonal.summary);
  release();
  assert.ok((await ordinary).ok);
  await h.run({ jieqi_enable: true, seed_daily: true }, 'seasonal');
  assert.equal(count, 1);
  const now = h.ctx.now();
  h.ctx.now = () => now + 86400;
  await h.run({ jieqi_enable: true, seed_daily: true }, 'seasonal');
  assert.equal(count, 2);
});
test('买种按等级及余额决定金币或点券、没有报价时保留空地', async () => {
  for (const [money, coupon, expected] of [
    [15, 20, 'cgi_farm_buyseed'],
    [14, 20, 'cgi_farm_buy_tools'],
    [0, 19, undefined],
  ]) {
    const h = workingFarm((path, p) => {
      if (path === 'cgi_farm_index')
        return { user: { uinLogin: 101, exp: 10000, money, coupon }, farmlandStatus: [{ a: 0 }] };
      if (path === 'cgi_farm_buyseed' || path === 'cgi_farm_buy_tools')
        return { ecode: 0, total: -15, coupon: -20 };
      if (path === 'cgi_farm_plant') return { code: 1, planttime: h.ctx.now() };
    });
    h.ctx.crops = [{ id: 40, name: '牧草', level: 1, seedPrice: 15, seedCouponPrice: 20 }];
    const r = await h.run({ farm_buy_seed: true, farm_plant: ['1=40'] });
    assert.ok(r.ok, r.summary);
    assert.deepEqual(
      h.calls.filter((c) => ['cgi_farm_buyseed', 'cgi_farm_buy_tools'].includes(c[1])).map((c) => c[1]),
      expected ? [expected] : [],
    );
    assert.equal(
      h.calls.some((c) => c[2].act === 'planting'),
      !!expected,
    );
  }
});
test('花园价格、过期资格和陈旧库存限制重复消费；失败后20秒、查询失败40秒', async () => {
  const runner = new HelperGarden();
  let now = 1000,
    phase = 0;
  const trace = [];
  const ctx = {
    now: () => now,
    vipUntil: () => 2000,
    tools: gardenTools,
    delay: async () => {},
    log() {},
    call: async (path, p) => {
      trace.push(p.act);
      if (path === 'query')
        return phase === 0
          ? { ok: false, message: '失败' }
          : { ok: true, data: { ecode: 0, newland: [{ lanid: 1, cropId: 0 }] } };
      if (p.act === 'index')
        return {
          ok: true,
          data: { ecode: 0, vcoin: 800, lv: 10, seedlist: [], toollist: [], replist: [], garden: [], land: [] },
        };
      return { ok: false, message: '未确认' };
    },
  };
  assert.equal((await runner.step(defaults, ctx)).ok, false);
  now += 39;
  await runner.step(defaults, ctx);
  assert.deepEqual(trace, ['2033006']);
  phase++;
  now++;
  assert.equal((await runner.step(defaults, ctx)).ok, false);
  now += 19;
  await runner.step(defaults, ctx);
  assert.equal(trace.filter((x) => x === 'index').length, 1);
  now++;
  await runner.step(defaults, ctx);
  assert.equal(trace.filter((x) => x === 'index').length, 2);
  assert.equal(trace.filter((x) => x === 'buy').length, 1);
});
test('普通订单七种条件组合、需求末位与有效 VIP 特殊单额度', async () => {
  for (const condition of [
    '分:2',
    '光:10',
    '量:12',
    '分:2,光:10',
    '光:10,量:12',
    '分:2,量:12',
    '分:2,光:10,量:12',
    '分:1',
  ]) {
    for (const finished of [14, 15]) {
      const h = workingFarm((path, p) => {
        if (path === 'cgi_farm_getusercrop') return { crop: [{ cId: 99, amount: 12 }] };
        if (path === 'cgi_farm_seedhb' && p.act === 1)
          return {
            ecode: 0,
            specialcount: finished,
            finishcount: 0,
            tasks: [{ special: 0, abandon: 0, needNum: 12, needId: 99, sunRatio: 10 }],
          };
        if (path === 'cgi_farm_seedhb' && [2, 3].includes(p.act)) return { ecode: 0, score: 20 };
      });
      const r = await h.run(
        {
          jieqi_enable: true,
          weekset: {
            ...defaults.weekset,
            week1: { ...defaults.weekset.week1, score_limit: 1000, normal_order: '3=' + condition },
          },
        },
        'seasonal',
      );
      assert.ok(r.ok, r.summary);
      const act = finished === 15 && condition !== '分:1' ? 2 : 3;
      assert.deepEqual(
        h.calls.filter((c) => [2, 3].includes(c[2].act)).map((c) => c[2]),
        [{ act, task: 1 }],
      );
    }
  }
});
test('活动末日兑换须在当日20时后，按余额、库存限量停止', async () => {
  for (const [when, end, k] of [
    ['19:59', '2026-12-10', 0],
    ['20:00', '2026-12-11', 0],
    ['20:00', '2026-12-10', 1],
  ]) {
    const h = workingFarm((path, p) => {
      if (path === 'cgi_farm_seedhb' && p.act === 9)
        return {
          ecode: 0,
          seedList: [{ id: 99, count: 4 }],
          endTime: Date.parse(end + 'T23:59:59+08:00') / 1000,
          l_seed_ex: 1,
        };
      if (path === 'cgi_farm_seedhb' && p.act === 4)
        return { ecode: 0, sun: 100, itemList: [{ itemId: 1, price: 80, buyTimes: 0, buyTimesLimit: 9 }] };
      if (path === 'cgi_farm_seedhb' && p.act === 5) return { ecode: 0 };
    });
    h.ctx.now = () => Date.parse('2026-12-10T' + when + ':00+08:00') / 1000;
    const r = await h.run({ jieqi_enable: true, tool_exchange_when: '2', tool_exchange: [1] }, 'seasonal');
    assert.ok(r.ok, r.summary);
    assert.equal(h.calls.filter((c) => c[2].act === 5).length, k);
  }
});
test('黑晶六种材料、点券报价与会员冲突快照逐请求对跑原包', async () => {
  for (const [missing, reject, hostVip] of [[0,false,1],[0,true,1],[1578,false,0]]) {
    const handler = (path, p) => {
      if (path === 'cgi_farm_index') return {
        user: {uinLogin:101, vip:1-hostVip, last_t:2000000000, money:0, coupon:0, exp:100},
        farmlandStatus: [{a:0, bitmap2:16}, {a:0, bitmap2:16}],
      };
      if (path === 'cgi_farm_getuserseed') return [{type:3,tId:1,amount:99998}];
      if (path === 'cgi_farm_tool_vip') return {ecode:0};
      if (path === 'cgi_farm_get_virtualtools') return {
        virtualtool: [2173,2174,1575,1576,1577,1578].filter(id=>id!==missing).map(id=>({id,num:1})),
      };
      if (path === 'cgi_farm_upgrade_newblack') return p.op ? {ecode:reject ? -1 : 0} :
        {ecode:0,place:0,coupon:9,sanse:1,qicai:1,red:1,lan:1,lv:1,huang:1};
    };
    const opts = {...defaults, reclaim_upgrade_land:[32], vip_buy_fertilizer:true};
    const local = workingFarm(handler), oracle = workingFarm(handler);
    local.ctx.vipLevel = oracle.ctx.vipLevel = () => hostVip;
    await local.run(opts);
    await runPackagedFarm(oracle, opts);
    assert.deepEqual(local.calls, JSON.parse(JSON.stringify(oracle.calls)));
    assert.equal(local.calls.filter(c=>c[1]==='cgi_farm_tool_vip').length,hostVip);
    assert.equal(local.calls.filter(c=>c[2].op===1).length, missing ? 0 : 1);
    assert.equal(local.calls.filter(c=>c[1]==='cgi_farm_upgrade_newblack' && !c[2].op).length,
      missing || reject ? 1 : 2);
  }
});

test('迷人藤售藤：原调用方和本地在开关两态下产生相同仓库写入轨迹', async () => {
  const logicSource = originalFunctions('src/garden/logic.jsc',
    '0C8AB762E52E3110F0E40F03AE7071DAAD102BBC0AEA0E261F73C11C40BA9F3E',
    'analyzeExecute autoShow autoHarvest autoPlant plantSeed autoUseTool useTool autoUpgrade saleOne');
  const bytes = readFileSync(new URL('src/garden/model.jsc', base));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), 'add0f94f3f3382b5fd13032139b3babec82c4d84954825592a08df089ab45685');
  const methods = readFunctions(bytes).rows.filter(r => /^get\w+\(\) \{/.test(r.source)).map(r => r.source);
  assert.equal(methods.length, 5);
  const replay = 'Object.assign(model, {' + methods.join(',\n') + '});\n' + logicSource + '\nanalyzeExecute();';
  const now = 1000000;
  const sale = id => ({act:'sale', id:String(id)});
  const buy = {act:'buy', cid:'1', num:'1'};
  const tool = {act:'buytool', tid:'24', num:'2'};
  const upgrade = {act:'lvup'};
  const vine = {index:2,id:1,ml:30,rs:1,sum_tool:8,cd:0,plant_t:1,harvest_t:now+3600};
  const stock = [
    {no:1,show:1,ml:450,price:900}, {no:2,show:0,ml:500,price:900},
    {no:3,show:0,ml:40,price:250}, {no:4,show:0,ml:40,price:260},
  ];
  for (const [name, fields, settings, expected] of [
    ['缺种，连售两株，同魅力取首项', {}, {}, [sale(3),sale(4),buy]],
    ['正好够买种', {vcoin:500}, {}, [buy]],
    ['背包有种子', {seedlist:[{id:1,num:1}]}, {}, [{act:'plant',index:'2',cid:'1'}]],
    ['保留量等于未展示总数', {}, {garden_save_amount:3}, []],
    ['高魅力也计入保留数，售一株后停止', {}, {garden_save_amount:2}, [sale(3)]],
    ['阈值等于魅力时不卖', {}, {garden_sale_max_ml:40}, []],
    ['种植地未勾选', {}, {garden_lands:[]}, []],
    ['先补齐两瓶叶药，差一枚 V 币', {land:[vine],vcoin:399}, {garden_use_leaf_tool:true}, [sale(3),tool]],
    ['药款正好足额', {land:[vine],vcoin:400}, {garden_use_leaf_tool:true}, [tool]],
    ['只有地上藤，买不起全部药水时缩量购买', {land:[vine],vcoin:200,replist:[]}, {garden_use_leaf_tool:true}, [{...tool,num:'1'}]],
    ['有效 V 币恰好够升级且保留底线', {}, {garden_lands:[],garden_auto_upgrade:true,garden_save_vcoin_amount:9}, [sale(3),sale(4),upgrade]],
    ['有效 V 币少于底线', {}, {garden_lands:[],garden_auto_upgrade:true,garden_save_vcoin_amount:10}, []],
    ['地上估值足够，但现款加仓库不足', {land:[vine],replist:[stock[2]]}, {garden_lands:[],garden_auto_upgrade:true}, []],
    ['入选藤序号为零', {replist:[{...stock[2],no:0}]}, {}, []],
  ]) {
    for (const toggle of [false,true]) {
      const rule = {...defaults, garden_auto_sale:toggle, garden_auto_upgrade:false, garden_save_vcoin_amount:0,
        garden_use_leaf_tool:false, ...settings};
      const plots = [{lanid:2,cropId:0}];
      const home = {ecode:0,lv:1,vcoin:0,seedlist:[],toollist:[],garden:[],replist:stock,land:[],...fields};
      const original = [], local = [];
      runInNewContext(replay, {
        model:structuredClone({...home,newland:plots}), player:{rule}, timestamp:()=>now, vipPlantTools:gardenTools,
        logger:{log(){},error(){}}, delayEx(){},
        requestEx(req, callback) {
          assert.equal(req.url,'{!nc}cgi_vip_land');
          original.push(structuredClone(req.data));
          if(req.data.act==='sale') callback({ecode:0});
        },
      });
      const runner = new HelperGarden(), snapshot = structuredClone(home);
      const ctx = {now:()=>now, vipUntil:()=>now+1000, tools:gardenTools, log(){}, delay:async()=>{},
        async call(path,data) {
          if(path==='query') return {ok:true,data:{ecode:0,newland:plots}};
          assert.equal(path,'cgi_vip_land');
          if(data.act==='index') return {ok:true,data:structuredClone(snapshot)};
          local.push(data);
          if(data.act==='sale') {
            const index=snapshot.replist.findIndex(r=>String(r.no)===data.id);
            assert.notEqual(index,-1);
            snapshot.vcoin+=snapshot.replist.splice(index,1)[0].price;
          }
          return {ok:true,data:{ecode:0}};
        },
      };
      for(let i=0;i<=home.replist.length;i++) {
        const before=local.length;
        const result=await runner.step(rule,ctx,true);
        assert.ok(result.ok,result.summary);
        if(local.length===before || local.at(-1).act!=='sale') break;
      }
      assert.deepEqual(original,expected,name);
      assert.deepEqual(local,original,name+' / garden_auto_sale='+toggle);
    }
  }
});
