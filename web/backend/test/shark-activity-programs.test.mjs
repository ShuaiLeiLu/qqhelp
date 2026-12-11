import assert from 'node:assert/strict';
import test from 'node:test';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { moduleConstants, readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { tomatoRoster, TOMATO_PLUGIN } from '../src/shark/tomatoRoster.ts';
import { ringRoster, RING_PLUGIN } from '../src/shark/ringRoster.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { resolveStoredSharkRule } from '../src/shark/engine.ts';
import { SharkActivitySchedule } from '../src/shark/activitySchedule.ts';
import * as programs from '../src/shark/activityPrograms.js';

const xml = filename => JSON.parse(readFileSync(new URL('../../../xml/' + filename, import.meta.url), 'utf8').replace(/^\uFEFF/, ''));
const uc = xml('UCConfig.json').ActivityConfig.ActivityList;
const details = xml('shark_activity_details_v732.json');
const now = Date.parse('2030-01-03T21:00:00+08:00') / 1000;
const codes = { NOT_ENABLE: 'disabled', NOT_POGRESS: 'inactive', SUCCESSED: 'online', FAILED: 'error' };
const nested = new Set(['fsrm', 'yylm', 'sjms']);
const lastOnly = new Set(['MineCaiBi', 'MineKaoGuShiDai', 'MineTangGuo', 'PastureSSJingLing']);
// Reach the specified action with sufficient inventory. Stop at the transport
// boundary to compare the complete request prefix independently of its reply.
const eligible = {
  ActivityFuShengRuoMeng: ['2211002', {vt202:1}, { fsrm: {enable:true, auto_search:true} }],
  ActivitySheJianMeiShi: ['get', {}, {sjms:{enable:true, free:true}}],
  ActivityYuYueLongMen: ['2231002', {phy:1}, {yylm:{enable:true, auto_jump:true}}],
  AppFarm30XingKongQiYuan: ['xkqy_buy', {b1:0}],
  AppFarmXiaoFeiXIngZuanLi: ['get', {s:10000, limit:0}],
  AppFarmYueDuChongZhiFanLi: ['monthcharge_get', {score:10000, flag:0}],
  Farm30HuanLeFuDai: ['2083004'], Farm30HuoYueLiBao: ['2010007', {hero:[{heroIndex:1,leftPhysical:0,physical:5}], crop:[{crop_id:4,crop_num:1}]}],
  Farm30ShenHaiZhuanZhuanLe: ['1121003'], Farm30TanSuoTaoHuaYuan: ['2098004'], Farm30TongNianJiYi: ['2036005'],
  Farm30XianHuangDianJiang: ['2054002',{vt7000:1},{farm_xianhuangdianjiang_bet:true}],
  Farm30XinCunHongBao: ['2228003'], Farm30XinXiangShiCheng: ['2294002',{vt3007:1}],
  Farm30ZhaoCaiMao: ['2109002',{jingzuan:500}], FarmFriend: ['fcbdaygift'], FarmMuGuang: ['2404002',{taskList:[{flag:0,taskid:2}],l_gift:0}],
  FarmPartConversion: ['ckdhb_ex',{score:100000}], FarmSpring: ['2293002',{award1:0}], FarmWuHuaMiXin: ['2401006'],
  FarmYanLingChouKa: ['2314002',{free:1}], FarmYanLingSign: ['2416003',{sign:1,signFlag:0}],
  MineActivitymineunearth: ['ckdhb_share',{bj:0}],
  MineCaiBi: ['ex',{ex1:40,ex2:40,ex3:40}], MineKaoGuShiDai: ['ex',{ex1:100,ex2:100,ex3:100}], MineTangGuo: ['ex',{ex1:100,ex2:100,ex3:100}],
  PastureBaoHuHuanJing: ['2094002',{l_draw_ts:0}], PastureChristmasLuckGift: ['2080005'],
  PastureHuanLeBiaoYanJi: ['2195002',{vt2506:30,vt2507:5,vt2508:0,l_limit_4:0}],
  PastureHuoYueLiBao: ['2222002',{week:1,l_score_1:15,l_draw_1:0}], PastureJingLingMiBao: ['1167002',{vt2234:1}],
  PastureJingLingQiYu: ['a20draw',{tool:1},{jing_ling_qi_yu_raffle:true}], PastureJuBaoPeng: ['2310002',{count:0,coupon:20}],
  PastureKouQinDeMoLi: ['2045002',{vt1834:1,vt1835:0}], PastureKuangHuanLi: ['2151002',{l_limit_ts:0}],
  PastureLiangPiaoYueKa: ['9876002',{vt2814:1,l_limit_ts:0,l_limit:0}], PastureLianHuan: ['a15drawtask',{l_type1:1}],
  PastureShenMiDeTaoGuan: ['2138004'], PastureShouHuoShiGuang: ['a16draw',{l_day:1}], PastureSpringFestival: ['a25task',{t1:1}],
  PastureSSJingLing: ['9876003',{vt_1:5,vt_2:5,l_limit_libao3:0}], PastureSuperRaceWeek: ['a28task',{t_1:1}],
  PastureTianZiWeiLie: ['dfwmc_play',{dice:1}], PastureVipGift: ['2157002',{isvip:1,vipgift:0}], PastureXinCunHongBao: ['2230003'],
  PastureXingYunXiaoHaiXing: ['2089002',{vt1915:1}], PastureXingZuoXingYunZhu: ['2068004'], PastureYouYuanXunBao: ['2164004',{l_limitdiff:0}],
};
assert.deepEqual(Object.keys(eligible).sort(), Object.keys(programs).sort());

function packaged(plugin, subdir, id) {
  const bytes = readFileSync(new URL('../../../_shark/' + plugin + '/' + subdir + '/' + id + '.jsc', import.meta.url));
  const artifact = readFunctions(bytes);
  let values = moduleConstants(artifact);
  if (plugin === RING_PLUGIN && id === 'PastureYouYuanXunBao') values = [...values.slice(1, 4), values[0]];
  const names = ['activityName', 'activityType', 'activityId', ...({
    FarmPartConversion: ['CONVERTER_DEFS'], FarmWuHuaMiXin: ['activityData', 'activityInfo', 'drawList', 'gift'],
    FarmYanLingChouKa: ['flagList'], PastureChristmasLuckGift: ['successThresholds'], PastureYouYuanXunBao: ['exchangeNeedItem'],
  }[id] ?? ['activityMainInfo'])];
  const bindings = Object.fromEntries(values.map((v, i) => [names[i], v]));
  const funcs = [...new Set(artifact.rows.map(row => row.source).filter(source => /^(async )?function /.test(source)))];
  return { bindings, source: funcs.filter(f => !funcs.some(g => f !== g && g.includes(f))).join('\n') + '\nactivityLogic()' };
}

for (const [plugin, subdir] of [[TOMATO_PLUGIN, 'src/activities'], [RING_PLUGIN, 'src']]) {
  test(plugin + ' 春节、言灵签到与收获时光按原包确认领奖', async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    for (const [module, read, write, rule, inventory] of [
      ['FarmSpring','2293001','2293002',{farm_spring:true},{award1:0,award2:1}],
      ['PastureShouHuoShiGuang','a16index','a16draw',{pasture_shouhuo_shiguang:true},{l_day:1,l_daydraw:0,l_taskdraw:0}],
      ['FarmYanLingSign','2416001','2416003',{farm_yanling:true},{sign:1,signFlag:0,mvip:0,mvip2:0}],
    ]) {
      const ref = packaged(plugin,subdir,module);
      const {activityId,activityMainInfo} = ref.bindings;
      const activityConfig = {elements:[{attributes:{value:'1,1,1,1,1,1,1,1,1,1'}}]};
      const scenarios = [{ecode:'0'},{ecode:0}];
      if (module === 'FarmYanLingSign') scenarios.push({ecode:0,direction:'已经领取过了'});
      for (const replyFields of scenarios) {
        const expected = [], actual = [], originalLogs = [], localLogs = [];
        function reply(trace, data) {
          trace.push(data.act);
          if (data.act === read) return {ecode:0,...inventory};
          assert.equal(data.act,write);
          return {...replyFields,pkg:[]};
        }
        const original = await runInNewContext(ref.source, {...ref.bindings,ErrCode:codes,
          player:{rule},logger:{log:message=>originalLogs.push(message)},
          utils:{isActivityInPogress:()=>true,getXmlConfigElement:()=>activityConfig,convertPkgToStr:()=>''},
          delayRequest:({data})=>reply(expected,data),
        });
        const result = await runSharkActivity({farmNowSeconds:()=>now,
          magicPoolRewards:{activityWindows:{[activityId]:{start:now-1,end:now+1}},activityDetails:{[activityMainInfo]:activityConfig}},
          cgi:{callShark(_channel,_path,data){return {data:reply(actual,data)};}},
          log:(_channel,message)=>localLogs.push(message),
        },module,rule,plugin);
        assert.deepEqual(expected,[read,write]);
        assert.deepEqual(actual,expected);
        assert.deepEqual(localLogs,originalLogs);
        const accepted = replyFields.ecode === 0 && !replyFields.direction;
        assert.equal(result.actions,Number(accepted));
        assert.equal(result.status,accepted ? 'claimed' : original);
      }
    }
  });
}

test('番茄暮光功德与图鉴按奖励包确认，普通任务按业务码确认', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const module = 'FarmMuGuang';
  const ref = packaged(TOMATO_PLUGIN,'src/activities',module);
  const {activityId} = ref.bindings;
  const window = {start:now-1,end:now+1};
  const rule = {farm_muguang:true,farm_muguang_gongde:true,farm_muguang_dianji:true};
  for (const [task, merit, book, count] of [
    [{ecode:-1,pkg:[]},{pkg:[{name:'测试奖励',num:1}]},{ecode:0},1],
    [{ecode:-1,pkg:[]},{ecode:0},{ecode:0,pkg:[]},1],
    [{ecode:0},{ecode:0},{ecode:0},1],
    [{ecode:-1},{ecode:0},{ecode:0},0],
  ]) {
    const expected = [], actual = [], originalLogs = [], localLogs = [];
    function reply(trace, seen) {
      return ({act,id}) => {
        trace.push([act,id]);
        switch (act) {
          case '2404001': return {ecode:0,taskList:seen++ ? [] : [{flag:0,taskid:1}]};
          case '2404002': return task;
          case '2405001': return {ecode:0,vt10017:30,limit8:4,limit9:5,limit10:5,limit11:50,limit13:50};
          case '2405002': return merit;
          case '2407001': return {ecode:0,flag:[0],vt20201:1};
          case '2407002': return book;
          default: assert.fail('unexpected ' + act);
        }
      };
    }
    const originalReply = reply(expected,0), localReply = reply(actual,0);
    const original = await runInNewContext(ref.source, {...ref.bindings,ErrCode:codes,player:{rule},time:{getHours:()=>21},
      logger:{log:m=>originalLogs.push(m),warn:m=>originalLogs.push(m)},
      utils:{isActivityInPogress:()=>true,isActivityLastDay:()=>true,convertPkgToStr:pkg=>(pkg ?? []).map(v=>`${v.name}x${v.num}`).join('、')},
      delayRequest:({data})=>originalReply(data),
    });
    const result = await runSharkActivity({farmNowSeconds:()=>now,magicPoolRewards:{activityWindows:{[activityId]:window}},
      log:(_channel,message)=>localLogs.push(message),cgi:{callShark(_channel,_path,data){return {data:localReply(data)};}},
    },module,rule,TOMATO_PLUGIN);
    assert.deepEqual(expected.map(([act])=>act),['2404001','2404002','2404001','2405001','2405002','2407001','2407002']);
    assert.deepEqual(actual,expected);
    assert.deepEqual(localLogs,originalLogs);
    assert.equal(result.actions,count);
    assert.equal(result.status,count ? 'claimed' : original);
  }
});

test('番茄原调度的转换器空数组与布尔关闭产生不同的离线积分流水', async t => {
  t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
  t.mock.timers.enable({ apis:['Date'], now:new Date(2030, 0, 3, 21) });
  const ref = packaged(TOMATO_PLUGIN, 'src/activities', 'FarmPartConversion');
  const bytes = readFileSync(new URL('../../../_shark/' + TOMATO_PLUGIN + '/src/activity.jsc', import.meta.url));
  const execute = readFunctions(bytes).rows.find(row => row.name === 'executeActivity').source;
  const info = {left_item:[{tips:'小生命瓶'}], right_item:[{tips:'测试奖励', jifen:5, limit:1}]};
  for (const selection of [false, [], ['开启自动兑换']]) {
    let score = 5, awards = 0;
    const trace = [];
    const context = {...ref.bindings, ErrCode:codes, cache:new Map(), logger:{log(){},error:assert.fail},
      Date: class extends Date { getHours() { return 21; } }, player:{rule:{app_farm_partConversion:selection}},
      utils:{isActivityInPogress:()=>true,getFarmActivityInfo:()=>[info],isActivityLastDay:()=>true},
      delayRequest:({data})=>{
        trace.push(data.act);
        if (data.act === 'ckdhb_ex') {
          assert.equal(awards,0);
          score -= 5; awards++;
        } else assert.equal(data.act,'ckdhb_exindex');
        return {ecode:0,score,ex1:awards};
      }};
    const activity = {activityLogic:()=>runInNewContext(ref.source,context)};
    const results = new Map();
    await runInNewContext(execute+'\nexecuteActivity([activity])',{activity,ErrCode:codes,state:{results,failCounts:new Map()},logger:context.logger});
    assert.equal(results.get(activity),'online');
    assert.deepEqual([trace,score,awards], selection === false ? [[],5,0] : [['ckdhb_exindex','ckdhb_ex'],0,1]);
    const expected = [...trace];
    trace.length = 0;
    score = 5;
    awards = 0;
    const plugin = sharkPluginById(TOMATO_PLUGIN);
    const settings = resolveStoredSharkRule(plugin, {enabled:true, rule:{app_farm_partConversion:selection}});
    const key = ref.bindings.activityId;
    const host = { farmNowSeconds:() => now, magicPoolRewards:{
      activityWindows:{[key]:{start:now-1,end:now+1}}, activityData:{farm:[{...info,entranceController:key}]}},
      cgi:{callShark:(_channel,_path,data) => ({data:context.delayRequest({data})})} };
    const result = await new SharkActivitySchedule('tomato').run({
      enable_activity:true, app_farm_partConversion:settings.app_farm_partConversion
    },() => now,id => runSharkActivity(host,id,settings,plugin.id));
    assert.equal(result.ok,true);
    assert.deepEqual(trace,expected);
    assert.deepEqual([score,awards], selection === false ? [5,0] : [0,1]);
  }
});

function config(id, key) {
  const farm = uc.find(r => [r.activitymodule, r.moduleABName, r.entranceController].includes(key));
  if (farm && key) return structuredClone(farm);
  if (id === 'MineKaoGuShiDai') return { entranceController: key, gift1: {ex1:30, ex2:0, ex3:0},
    gift2: {ex1:40, ex2:15, ex3:0}, gift3: {ex1:40, ex2:40, ex3:40} };
  return { activity_module: key, entranceController: key, exchange: [], gift_height: {}, limit: {}, taskGift: {},
    monthly: [], exchange_limit: {}, gift_limit: {}, left_item: [{tips:'小生命瓶'}], right_item: [],
    config: id === 'PastureLiangPiaoYueKa' ? [{actId: 9876}] : { taskList: [], limit_info: [], exchange_info: [] },
    configNew: [{actId: 9876, config: {exchange_gift: Array.from({length: 3}, () => ({cost:'5|5', limitBuyTimes:1}))}}] };
}

// A zero-inventory snapshot with previously handled time-limited gifts. The targeted
// tests separately supply nonzero tickets, dice, materials, daily gifts and VIP flags.
function response(fields, failure) {
  if (failure) return { ecode: -33, direction: '本次请求失败' };
  return { ecode: 0, s: 0, t_s: 0, tl1: 0, tl2: 0, l_daydraw: 0, l_taskdraw: 0, l_task1: 0, l_task: 0,
    l_times: 0, l_jf: 0, l_num: 0, l_lucky: 0, l_complete: 0, vt2212: 0, vt2213: 0,
    cnt: 0, l_level: 0, dice: 0, week: 0, limit1: 1, tFlag: 0, totallimit: 0, l_score: 0, l_rank: 0,
    ex1:0, ex2:0, ex3:0, ex4:0, ex5:0, ex6:0, l_vip_leiji:0, l_leiji_limit:0, score: 0, total: 0, zh: 0, taskList: [], pkg: [], response: [], inviteList: [],
    hero: [], crop: [], item: [], l_gift: 1, award1: 1, award2: 1, jingzuan: 0, count: 0, totalscore: 0, bit: 0,
    l_limit_ts: now, b1: now, l_draw_ts: now, vt202: 0, vt1982: 0, tool: 0, times: 0, vt2814: 0,
    ...(fields.act === '2231004' ? { index: 0 } : {}) };
}
for (const [plugin, subdir] of [[TOMATO_PLUGIN, 'src/activities'], [RING_PLUGIN, 'src']]) {
  for (const id of Object.keys(programs)) {
    if (plugin === RING_PLUGIN && ['FarmPartConversion', 'FarmMuGuang'].includes(id)) continue;
    const entry = (plugin === TOMATO_PLUGIN ? tomatoRoster : ringRoster).find(r => r.module === id);
    const ref = packaged(plugin, subdir, id);
    assert.equal(ref.bindings.activityId, entry.id);
    for (const scene of ['连续两轮', '请求拒绝', '可用资源', '动作确认后再运行']) test(plugin + ' ' + id + ' ' + scene, async t => {
      const confirm = scene === '动作确认后再运行', fail = scene === '请求拒绝', rich = confirm || scene === '可用资源';
      t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
      if (id === 'FarmPartConversion') t.mock.timers.enable({ apis:['Date'], now:new Date(2030, 0, 3, 21) });
      const complete = sharkPluginById(plugin).defaultRule;
      const rule = Object.fromEntries(Object.entries(complete).map(([k,v]) => [k, typeof v === 'boolean' ? false : v]));
      rule[entry.key] = nested.has(entry.key) ? { ...complete[entry.key], enable: true } : true;
      const [target, inventory, extra] = eligible[id];
      if (rich) Object.assign(rule, extra);
      const info = config(id, entry.id);
      if (rich && id === 'PastureHuanLeBiaoYanJi') info.config.exchange_info = Array.from({length:4}, (_,i) => ({name:'测试礼包'+i}));
      if (rich && id === 'PastureJuBaoPeng') info.exchange = [{need_coupon:20}];
      if (rich && id === 'PastureSuperRaceWeek') info.config.taskList = [{taskType:1, targetValue:1,taskDesc:'测试任务'}];
      const open = Boolean(entry.id);
      const end = now + (lastOnly.has(id) || ['FarmPartConversion','PastureHuanLeBiaoYanJi'].includes(id) ? 60 : 86400);
      const isLast = open && end === now + 60;
      const rr = [], lr = [];
      const debited = new Set();
      const reached = new Error('已抵达指定动作');
      function send(log, url, fields, attempts) {
        assert.ok(log.length < 400, '回包未推进活动 ' + id);
        log.push([url, { ...fields }, attempts]);
        if (rich && String(fields.act) === target) {
          if (!confirm) throw reached;
          debited.add(log);
          return { ...response(fields,false), s:'奖励', ex1:100, ex2:100, ex3:100, ex4:100, ex5:100, ex6:100,
            l_draw_1:11111, vt_1:0, vt_2:0, l_limit_libao3:1, vt1982:0, vt2073:0, vt2110:0, vt2111:0, vt1843:0, vt2234:0, vt3007:0,
            vt1834:0, vt1835:0, vt1915:0, vt1916:0, vt763:0, vt1846:0, vt1950:0, vt1022:0, phy:0, goods:[], roundl:0, round:0 };
        }
        return { ...response(fields, fail), ...(rich && !debited.has(log) && inventory) };
      }
      const original = {
        ...ref.bindings, player: { rule, uin:'900001', uid:'1001', platform:14, version:'06.12.07', farm_vip_expired:rich ? now+1 : 0, pasture_vip_expired:rich ? now+1 : 0, pasture_vip_level:rich ? 1 : 0 },
        cache: new Map(), logger: { log() {}, warn() {}, error() {} }, timestamp: () => now, delay() {},
        Date: class extends Date { static now() { return now * 1000; } getHours() { return 21; } },
        ErrCode: codes, isExchangeTime: () => true, parseQQListStr: () => [],
        time: { getHours: () => 21, getString: () => '2030-01-03 21:00:00', isToday: v => v === now },
        utils: { isActivityInPogress: () => open, isActivityLastDay: () => isLast, getActivityLeftDay: () => isLast ? 0 : 1,
          getActivityInfo: () => info, getFarmActivityInfo: k => k ? info : [info], convertPkgToStr: () => '',
          getXmlConfigElement: (_a,_b,_c,{name}) => details[name] },
        request: ({ url, data = {}, query, name, retryCount }) => {
          // Original call-site descriptions distinguish a read via exchange from a gift claim.
          const read = String(name).includes('查看');
          return send(rr, query ? url + '?' + new URLSearchParams(query) : url, data, retryCount === 3 && read ? 4 : 1);
        },
      };
      original.delayRequest = original.request;
      const ctx = { qq:'900001', uId:'1001', readActivityPlayerClient: () => ({ platform:14, version:'06.12.07' }), farmNowSeconds: () => now,
        farmVipExpiresAt: () => rich ? now+1 : 0, ranchActivityVip: () => ({vip:rich ? 1 : 0, expiresAt:rich ? now+1 : 0}),
        magicPoolRewards: { activityData: { farm: [info], ranch: [info] }, activityWindows: open ? { [entry.id]: {start: now, end} } : {}, activityDetails: details },
        cgi: { callShark(channel, path, fields, attempts = 1) { return { data: send(lr, '{!' + channel + '}' + path, fields, attempts) }; } } };
      if (rich && !confirm && open) {
        await assert.rejects(runInNewContext(ref.source, original), err => err === reached);
        await assert.rejects(runSharkActivity(ctx, id, rule, sharkPluginById(plugin).id), err => err === reached);
        assert.deepEqual(lr, rr);
        return;
      }
      for (let round = 0; round < 2; round++) {
        const expected = await runInNewContext(ref.source, original);
        const actual = await runSharkActivity(ctx, id, rule, sharkPluginById(plugin).id);
        assert.deepEqual(lr, rr);
        assert.equal(actual.status === 'claimed' ? 'online' : actual.status, expected ?? 'online');
        if (!fail) assert.ok(['online', 'claimed', 'inactive'].includes(actual.status), id + ' ' + actual.detail);
      }
      if (confirm && open) assert.equal(debited.size,2);
    });
  }
}
