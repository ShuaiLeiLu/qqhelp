import { strict as assert } from 'node:assert';
import { mkdtempSync, readFileSync, rmSync } from 'node:fs';
import { join } from 'node:path';
import { tmpdir } from 'node:os';
import { openDb, loadOptions, saveOptions, upsertAccount } from '../src/db.ts';
import { createHash } from 'node:crypto';
import { runInNewContext } from 'node:vm';
import JSON5 from 'json5';
import test from 'node:test';
import { RanchFamilySchedule } from '../src/shark/ranchFamily/host.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { runSharkPlugin } from '../src/shark/engine.ts';
import { SharkActivitySchedule } from '../src/shark/activitySchedule.ts';

process.env.TZ = 'Asia/Shanghai';
const dir = '牧场家族任务与商店[朝暮夕阳]@6.5';
const file = name => readFileSync(new URL('../../../_shark/' + dir + '/' + name, import.meta.url));
const bytes = file('main.jsc');
assert.equal(createHash('sha256').update(bytes).digest('hex'), '7b6b4021c9badfdfb0d310734794d38ccaa09b34d3e1a445e257590a1511b6e4');
const source = bytes.map(b => b ^ 123).toString('utf8');
const original = [...source.matchAll(/(?:async )?function [A-Za-z]\w*\([^)]*\) \{[^]*?\r?\n\}/g)].map(m => m[0]).join('\n');
const tables = JSON.parse(readFileSync(new URL('../src/shark/ranchFamily/tables.json', import.meta.url)));
const fields = JSON.parse(readFileSync(new URL('../src/shark/ranchFamily/fields.json', import.meta.url)));
const defaults = JSON.parse(file('shark.json5'))['default-rule'];
const time = Date.parse('2026-12-31T20:05:00+08:00');
const span = {start: time / 1000 - 86000, end: time / 1000 + 7200};
const goods = tables.jlqyConfig.goods;
const firstGood = type => goods.find(g => g.type === type).value;
const sprite = {opt_id: 11, spriteId: 1, quality: 9010, spriteLV: 1, qzlv: 1, mood: 100, playTime: 0, tcList: [{tcId: 1001, tcValue: 1}]};
const task = (name, done = 0) => ({taskLv: 1, taskName: name, bit: 0, compeleted_num: done, needNum: 1});
function replies() {
  let battles = 1;
  return (path, p) => {
    const ok = {ecode: 0, s: ''};
    if (path === 'cgi_farm_get_virtualtools') return {...ok, virtualtool: [
      {id: 103, name: '简单福袋', num: 23}, ...[395,398,400,2271].map(id => ({id, num: 15, name: '道具'}))]};
    if (path === 'cgi_get_package') return [{tName:'工坊有机罐头',amount:1,tId:3}, {}];
    if (path === 'cgi_enter') return {animal:[{status:1,cId:1,serial:2},{status:8,cId:1,serial:1}]};
    if (path === 'cgi_feedcan') return {...ok,animal:[]};
    if (path === 'cgi_pasture_family') {
      if (p.act === 'index') return {family:{family_id:1,shop_lv:1,rep_lv:1,lv:1},my:{contribution:40,sign_ts:0}};
      if (p.task_type === 'query') return {...ok,task:[task('奖励',1),...['精灵升级','精灵训练','精灵玩耍','任意罐头'].map(n=>task(n))]};
      if (p.shop_type === 'query') return {...ok,daily_shop_draw:0,gifts:[{name:'石',num:1},{name:'石头',num:1},{name:'石',num:2}],conf:[8,1,12]};
    }
    if (path === 'cgi_pasture_sprite_garden' && p.act === 'index') return {...ok,level:1,pkTime:4,pkTime2:4,pkTime3:4,pkStamp:0,spriteData:[sprite],goldfields:[{id:1,lv:1,bt:0,et:0}],l_draw:1,l_star:18};
    if (p.act === 'rep') return {...ok,repSpriteData:[{...sprite,opt_id:12}]};
    if (path === 'cgi_pasture_performe' && p.act === 'index') return {...ok,spriteData:[{...sprite,opt_id:13}]};
    if (p.act === 'play') return {...ok,mood:400,ret_items:[],suipian:1};
    if (p.act === 'func') return {...ok,baglist:[{id:10001,num:2}],spritelist:[sprite]};
    if (p.act === 'goldfield') return {...ok,goldfields:[{id:1,lv:p.opt===4?999:1,bt:100,et:86500}]};
    if (p.act === 'moddata') return {...ok,rep:[{id:21,num:1}]};
    if (p.act === 'dailyMission') return {...ok,activityNum:18,activityLimit:0,missionList:[{id:8,count:1,state:0}]};
    if (p.act === 'sponorShip') return {...ok,sponorShipData:[{time:100, moneyList:[{tcId:400,tcValue:2}]}],pkg:[{tcId:400,tcValue:2}]};
    if (['a17index','a22index'].includes(p.act)) return {...ok,free:0,toolnum:11};
    if (p.act === 'taskindex') return {...ok,score:150,draw:0,tid1:7,tnum1:0,tid2:4,tnum2:0,tid3:2,tnum3:2,tid4:8,tnum4:1};
    if (p.act === 'a16index') return {...ok,l_day:1,l_daydraw:0,l_taskdraw:0,l_type47:5,l_type109:0,l_shop4:0};
    if (p.act === 'a15index') return {...ok,l_task:0,l_task1:0,score:1,...Object.fromEntries(tables.jllhconf.task.map(x=>['l_type'+x.split(',')[1],1]))};
    if (p.act === 'a20index') return {...ok,total:10,tool:1,tool1:10000,tool2:10000,totallimit:0,tl1:0,tl2:0,b1:0,b2:1,
      ...Object.fromEntries(tables.jlqyConfig.task.index.map(id => ['t'+id,1])),
      ...Object.fromEntries(goods.map(g=>['s'+g.value,g.limit-1]))};
    if (p.act === 'a20draw') return {...ok,tool:0};
    if (p.act === 'arena_index') return {...ok,pktimes:battles,season:1,score:800,liketimes:1,match:[{id:321,pkts:0,score:20}]};
    if (p.act === 'arena_pk') { battles--; return ok; }
    if (p.act === 'arena_opt') return {...ok,rank:[{QQ:'321',nick:'甲'}],history:[{season:1,gift_t:0}]};
    if (p.act === 'arena_reward') return {...ok,pktimes:1,pktimes_l:0,maxscore:800,maxscore_l:0};
    if (p.act === 'newpk') return {...ok,dailyRule:[1]};
    return ok;
  };
}
async function replay(rule, options={}) {
  const {ms=time, schedule=new RanchFamilySchedule(), override, originalRun=false}=options;
  const calls=[], waits=[], logs=[],channels=[];
  const now = options.now ?? (() => ms);
  const delay = seconds => { waits.push(seconds); return options.delay?.(seconds); };
  const mock=replies();
  const send=(path,p,channel) => {
    options.beforeSend?.(path, p);
    channels.push(channel);
    assert.ok(calls.length<350,'未收敛的请求循环');
    calls.push([path,JSON.parse(JSON.stringify(p))]);
    return structuredClone(override?.(path,p,calls) ?? mock(path,p));
  };
  if (originalRun) {
    const sandbox={...tables,...options.activities, mysprite:[],mytool:{},btrewardinfo:null,battlesprite:null,battleinfo:null,seasonrecord:null,jlqyinfo:null,sleep:[],
      MC_ShsgModule:{start_time:'2026-12-30',expire_time:'2026-12-31'},jlqy_expire_time:'2026-12-31',
      animaldata:{},vtooldata:{},time:{getTime:()=>Math.floor(now()/1000),getString:now},
      player:{rule:{...defaults,...rule},uin:'42',platform:14,version:1},cache:options.cache ?? new Map(),
      logger:{log:s=>logs.push(s),error:s=>logs.push(s)},utils:{isActivityInPogress:()=>true},
      request:({url,data})=>send(url.replace(/^\{!\w+\}/,''),data,url.slice(2,4)),delay};
    if (options.bounded) {
      // Drain the async function inside the VM. Its clock, replies and delays are synchronous
      // fixtures, so the timeout also bounds an iteration that makes no further request.
      const outcome = {};
      sandbox.outcome = outcome;
      sandbox.cutoff = options.cutoff;
      try {
        runInNewContext(original+`\nfamilyMissionAndStore().then(
          () => { outcome.exit = 'returned' },
          error => { if (error === cutoff) outcome.exit = 'request cap'; else outcome.error = error }
        )`,sandbox,
          {microtaskMode:'afterEvaluate', timeout:500});
      } catch (error) {
        if (error.code !== 'ERR_SCRIPT_EXECUTION_TIMEOUT') throw error;
        outcome.exit = 'VM timeout';
      }
      if (outcome.error) throw outcome.error;
      assert.ok(outcome.exit, '原包回放未产生退出原因');
      return {channels,calls,waits,logs,exit:outcome.exit};
    }
    try {
      await runInNewContext(original+'\nfamilyMissionAndStore()',sandbox);
    } catch (error) {
      if (!options.expectOriginalError) throw error;
      return {channels,calls,waits,logs,error};
    }
    for (const next of options.followups ?? []) {
      sandbox.player.rule = {...defaults,...next};
      await runInNewContext('familyMissionAndStore()',sandbox);
    }
    return {channels,calls,waits,logs,sleepSeconds:sandbox.sleep[0]};
  }
  const env={now,qq:'42',animals:{},tools:{},activities:options.activities,harvest:span,party:span,ventures:span,
    loadCache:options.loadCache,saveCache:options.saveCache,delay,log:s=>logs.push(s),
    cgi:{callShark:async (channel,path,p)=>({ok:true,data:send(path,p,channel)})}};
  const result=await runSharkPlugin(dir,rule,{runRanchFamily:r=>schedule.run(r,env),onAuthExpired:()=>{}});
  for (const next of options.followups ?? []) {
    await runSharkPlugin(dir,next,{runRanchFamily:r=>schedule.run(r,env),onAuthExpired:()=>{}});
  }
  return {channels,calls,waits,logs,result};
}
const groups=[
 ['家族签到任务商店、临时操作和福袋',{family_sign:2,task_get:1,shop_exc:'石,石',linshi:1,openfudai:1},['sign','weekgift_get','modmultifunc']],
 ['赞助箱及活跃奖励',{sponsorbox_get:2,dailygift_get:1,lingzhugift_get:1},['wareHouse',2179002,'mod_vip']],
 ['精灵商店、宝库、奇幻抽奖',{jingling_shop:[523],baokuchou:[1,2,3],qihuanchou:[1,2,3]},['modshop','a17draw','a22draw']],
 ['金钻树收取升级加速',{goldtree:[1,2,3]},['goldfield','moddata']],
 ['放生预览及售出对应灵果',{jingling_release:[9010,0]},['sell']],
 ['家族四类任务及指定精灵',{uplv_do:1,train_do:1,play_do:1,feed_do:1,hysprite_list:'11.11'},['upgrade','play']],
 ['全部精灵玩耍',{all_play_do:1},['play']],
 ['时光、能力提升和表演场选人',{shiguang_do:1,shiguang_exc:'4',upbility_do:1,bycsprite_list:'13'},['bilityUp','a16buy','a16draw','a16task']],
 ['精灵联欢任务积分与排名',{lianhuan_do:1},['a15drawtask','a15drawcum','a15rank']],
 ['月末福利、精灵培训',{month_taskdraw:1,month_taskexc:[2],culture_do:1},['taskdraw','taskex','upqz']],
 ['奇遇任务抽奖及两间商店',{jlqy_do:1,jlqy_chou:[1,3],jlqy_qyexc:[firstGood(1)],jlqy_hyexc:[firstGood(2)],jlqy_gift:1,qytask_do:1,uplv_do:1,train_do:1},['a20draw','a20cal','a20ex','a20drawtask']],
 ['每日三场手选队伍',{pk_do:1,pk_jl1:'11',pk_jl2:'12',pk_jl3:'13'},['newpk','pkgift']],
 ['竞技三队、挑战奖励、赛季回顾和点赞',{battle_do:1,bt_jl1:'11',bt_jl2:'12',bt_jl3:'13',battle_reward:1,battle_like:1},['arena_pk','arena_reward']],
];
for (const [title,rule,must] of groups) test(title,async()=>{
  const actual=await replay(rule),expected=await replay(rule,{originalRun:true});
  assert.deepEqual(actual.calls,expected.calls);
  assert.deepEqual(actual.channels,expected.channels);
  assert.deepEqual(actual.waits,expected.waits);
  for(const act of must) assert.ok(actual.calls.some(([,p])=>p.act===act),act+' '+actual.logs.slice(-5).join(' '));
  if(rule.feed_do) assert.ok(actual.calls.some(([path])=>path==='cgi_feedcan'));
  if(rule.shop_exc) {
    assert.deepEqual(actual.calls.filter(([,p])=>p.shop_type==='exchange').map(([,p])=>p.draw_id),[3,3,3]);
    assert.deepEqual(actual.calls.filter(([path])=>path.endsWith('fudai')).map(([,p])=>p.num),[10,10,3]);
  }
});
test('44 项规则、九个空数组、九个说明按钮和空面板',()=>{
  const vue=file('rule.vue').toString();
  assert.deepEqual(fields.map(f=>f.key),[...vue.matchAll(/v-model="shark.rule.(\w+)"/g)].map(m=>m[1]));
  assert.equal(fields.length,44);assert.equal(fields.filter(f=>f.help).length,9);
  assert.equal(Object.keys(defaults).length,9);
  assert.match(file('panel.vue').toString(),/<template>\s*<\/template>/);
});
test('默认12点、周四覆盖、停用前缀、非法输入及重复编队',async()=>{
  for (const [rule,ms,run] of [
    [{},'11:59',false],[{},'12:00',true],[{work_hour:'12|四=8'},'08:00',true],
    [{work_hour:'！12|四=8'},'08:00',false],[{work_hour:'23'},'20:00',false],[{bt_jl1:'1',bt_jl2:'1'},'20:00',false],
  ]) {
    const {calls}=await replay(rule,{ms:Date.parse('2026-12-31T'+ms+':00+08:00')});
    assert.equal(calls.length>0,run,JSON.stringify(rule));
  }
});
test('旧执行时间保留数字与文本类型，未到时段沿用原包首个等待值', async t => {
  const ms = Date.parse('2026-12-31T08:59:59+08:00');
  t.mock.method(Date,'now',()=>ms);
  for (const [value, sleep, throws] of [[0,3600,false],['0',3600,false],[12,600,true],['12',3600,false]]) {
    const rule = {work_hour:value};
    const expected = await replay(rule,{ms,originalRun:true,expectOriginalError:true});
    const actual = await replay(rule,{ms});
    assert.equal(Boolean(expected.error),throws);
    if (!throws) assert.equal(expected.sleepSeconds,sleep);
    assert.deepEqual(actual.calls,expected.calls);
    assert.deepEqual(actual.calls,[]);
    assert.equal(actual.result.nextWakeAt,ms + sleep * 1000);
  }
});

test('瞬态错误五次请求，异常等待600秒，授权过期立即停',async()=>{
  const busy=await replay({}, {override:()=>({__status__:503})});
  assert.equal(busy.calls.length,5);assert.deepEqual(busy.waits,[1,2,1,7,1,12,1,17,1,22]);
  const dies=await replay({}, {override(){throw Error('断线')}});
  assert.equal(dies.result.ok,false);assert.ok(Math.abs(dies.result.nextWakeAt-Date.now()-600000)<1000);
  const env={cgi:{callShark:()=>({authExpired:true,message:'授权失效'})},now:()=>time,log(){},delay:async()=>{}};
  const r=await new RanchFamilySchedule().run({linshi:1},env);
  assert.equal(r.authExpired,true);assert.equal(r.actions,1);
});
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { resolveStoredSharkRule } from '../src/shark/engine.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';


test('两个入口以相反顺序执行，同一免费机会只用一次',async t=>{
  t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
  for(const familyFirst of [true,false]) {
    const taken=new Set(),draws=[];
    const server=(_,p)=>{
      const prefix=p.act?.slice?.(0,3);
      if(!['a17','a22'].includes(prefix))return;
      if(p.act.endsWith('index'))return {ecode:0,free:Number(taken.has(prefix)),toolnum:0};
      draws.push(p.act);taken.add(prefix);return {ecode:0,s:'奖励'};
    };
    const family=()=>replay({baokuchou:[1],qihuanchou:[1]},{override:server});
    const activities=()=>runSharkActivity({cgi:{callShark:(_,path,p)=>({data:server(path,p)})}},'PastureJingLingBaoKu');
    for(const run of familyFirst?[family,activities]:[activities,family]) await run();
    assert.deepEqual(draws.sort(),['a17draw','a22draw']);
  }
});
test('返利礼包二单独授权，奇遇十抽失败或余额不变均停',async()=>{
  for(const paid of [false,true]){
    const {calls}=await replay({jlqy_do:1,jlqy_chou:[2],jlqy_paid_gift:paid},{
      override:(path,p)=>p.act==='a20index'?{...replies()(path,p),tool:10,b2:0}:
        p.act==='a20draw'? (paid?{ecode:0,tool:10}:{ecode:-1}):undefined});
    assert.equal(calls.filter(([,p])=>p.act==='a20draw').length,1);
    assert.equal(calls.some(([,p])=>p.act==='a20buy'&&p.id===2),paid);
  }
});
test('时段边界按照上海日历，奇遇19点与月末20点分别生效',async()=>{
  for(const [hh,exchange,month] of [['18:59',false,false],['19:00',true,false],['19:59',true,false],['20:00',true,true]]){
    const {calls}=await replay({jlqy_do:1,jlqy_qyexc:[firstGood(1)],month_taskexc:[2]},
      {ms:Date.parse('2026-12-31T'+hh+':00+08:00')});
    assert.equal(calls.some(([,p])=>p.act==='a20ex'),exchange);
    assert.equal(calls.some(([,p])=>p.act==='taskex'),month);
  }
});
test('奇遇旧规则按保存的商品编号兑，目录缺项时停止当前轮',async()=>{
  const missing = Math.max(...goods.map(item => item.value)) + 1;
  for (const [field, otherType] of [['jlqy_qyexc',2],['jlqy_hyexc',1]]) {
    const id = firstGood(otherType);
    for (const selected of [[id],[missing,id]]) {
      const rule = {jlqy_do:1,[field]:selected};
      const expected = await replay(rule,{originalRun:true,expectOriginalError:true});
      const actual = await replay(rule);
      const absent = selected[0] === missing;
      assert.equal(Boolean(expected.error),absent);
      assert.equal(actual.result.ok,!absent);
      if (absent) assert.match(actual.logs.at(-1),/^牧场出现故障,暂停10分钟后重试：.*找不到已选商品/);
      assert.deepEqual(actual.calls,expected.calls);
      assert.deepEqual(actual.calls.filter(([,p])=>p.act==='a20ex').map(([,p])=>p.id),absent ? [] : [id]);
    }
  }
});

test('月度商店保留旧配置的重复选项，单项拒绝后按余分处理后续选项', async () => {
  const rule = {month_taskexc:[2,5,2]};
  async function run(originalRun) {
    let score = 500;
    const ledger = [];
    const {calls} = await replay(rule,{originalRun,override(path,p) {
      if (p.act === 'taskindex') return {...replies()(path,p),score};
      if (p.act !== 'taskex') return;
      const price = tables.ydflrwexc[p.id - 1].price;
      const accepted = ledger.length > 0 && score >= price;
      if (accepted) score -= price;
      ledger.push([p.id,accepted,score]);
      return accepted ? {ecode:0} : {ecode:-1,direction:'本次未兑换'};
    }});
    return {calls,ledger};
  }
  const expected = await run(true);
  assert.deepEqual(expected.ledger,[[2,false,500],[5,true,200],[2,true,50]]);
  assert.deepEqual(await run(false),expected);
});

test('月度福利新领积分从下轮首页开始参与兑换', async () => {
  const rule = {month_taskdraw:1, month_taskexc:[2]};
  async function twoRounds(originalRun) {
    let score = 140, claimed = false;
    const ledger = [];
    await replay(rule,{originalRun,followups:[rule],override(path,p) {
      if (p.act === 'taskindex') {
        ledger.push(['index',score]);
        return {...replies()(path,p),score,draw:claimed ? 1111 : 1110,tid1:1,tnum1:2};
      }
      if (p.act === 'taskdraw') {
        assert.equal(p.id,1);
        assert.equal(claimed,false);
        claimed = true;
        score += 20;
        ledger.push(['draw',score]);
        return {ecode:0,score};
      }
      if (p.act === 'taskex') {
        assert.equal(p.id,2);
        assert.ok(score >= 150);
        score -= 150;
        ledger.push(['exchange',score]);
        return {ecode:0,score};
      }
    }});
    return ledger;
  }
  const expected = await twoRounds(true);
  assert.deepEqual(expected,[['index',140],['draw',160],['index',160],['exchange',10]]);
  assert.deepEqual(await twoRounds(false),expected);
});

test('未入家族跳过签到、商店和任务；已签、已领与未达条件跳过写入',async()=>{
  const rule={family_sign:1,task_get:1,shop_exc:'石'};
  const notMember=await replay(rule,{override:()=>({ecode:0})});
  assert.equal(notMember.calls.length,1);
  const already=await replay(rule,{override:(path,p)=>{
    if(path==='cgi_pasture_family'&&p.act==='index')return {family:{family_id:1,shop_lv:1,rep_lv:0,lv:1},my:{sign_ts:time/1000,contribution:1}};
    if(p.task_type==='query')return {ecode:0,task:[{...task('已领',1),bit:1},task('尚未完成')]};
  }});
  assert.ok(!already.calls.some(([,p])=>p.act==='sign'||p.shop_type==='exchange'||p.task_type==='exchange'));
});
test('旧版前缀、布尔值、编号文本与越界商店编号',()=>{
  const data=resolveStoredSharkRule(sharkPluginById(dir),{rule:{'shark.rule.family_sign':'2','shark.rule.jingling_shop':['523','999',523], 'shark.rule.linshi':false}});
  assert.equal(data.family_sign,2);assert.deepEqual(data.jingling_shop,['523',523]);assert.equal(data.linshi,0);
});

test('旧文本多选按原包保留类型，数字选项才匹配数字抽取、金钻树和放生条件', async () => {
  const selections = {baokuchou:[1],qihuanchou:[1],jlqy_chou:[1],goldtree:[1],jingling_release:[9010]};
  const textSelections = Object.fromEntries(Object.entries(selections).map(([key, values]) => [key, values.map(String)]));
  const changes = calls => calls.filter(([,p]) => ['a17draw','a22draw','a20draw','goldfield'].includes(p.act) ||
    (p.act === 'play' && p.tips === 1 && p.id === 2)).map(([,p]) => p.act);
  for (const [choice, acts] of [[textSelections, []], [selections, ['play','goldfield','a20draw','a17draw','a22draw']]]) {
    const rule = {jlqy_do:1,...choice};
    const expected = await replay(rule,{originalRun:true});
    const actual = await replay(rule);
    assert.deepEqual(changes(expected.calls),acts);
    assert.ok(expected.calls.some(([,p]) => p.act === 'a17index'));
    assert.ok(expected.calls.some(([,p]) => p.act === 'a22index'));
    assert.deepEqual(actual.calls,expected.calls);
  }
});

test('精灵商店用原始商品键，同轮拒绝后仍处理后续重复项', async () => {
  const rule = {jingling_shop:['0523','523',535,523]};
  async function run(originalRun) {
    let gold = 100;
    const ledger = [];
    await replay(rule,{originalRun,override(path,p) {
      if (path !== 'cgi_pasture_kingdoms' || p.act !== 'modshop') return;
      const accepted = p.index === 523 && gold >= tables.jlshopdata[523].price;
      if (accepted) gold -= tables.jlshopdata[523].price;
      ledger.push([p.index, accepted, gold]);
      return accepted ? {ecode:0} : {ecode:-1,direction:'本次未完成兑换'};
    }});
    return ledger;
  }
  const expected = await run(true);
  assert.deepEqual(expected,[['523',false,100],[535,false,100],[523,true,50],[523,true,0],[523,false,0]]);
  assert.deepEqual(await run(false),expected);
});

test('缓存按账号注入，重建执行器保留联欢失败标记，跨日清除',async()=>{
  let stamp=time, saved, writes=[];
  const mock=replies();
  const env={now:()=>stamp,qq:'42',animals:{},tools:{}, log(){},delay:async()=>{},party:{start:0,end:3e9},
    loadCache:()=>saved??{day:'',values:{}}, saveCache:(day,values)=>{saved={day,values}},
    cgi:{callShark:(_,path,p)=>{
      if(p.act==='a15drawcum'){writes.push(p.id);return {data:{ecode:-1,direction:'已经领取'}}}
      return {data:structuredClone(mock(path,p))};
    }}};
  for(const day of [0,0,1]){
    stamp=time+day*86400_000;
    const schedule = new RanchFamilySchedule();
    await schedule.run({lianhuan_do:1},env);
    stamp+=11000;
    schedule.tickCache();
  }
  assert.deepEqual(writes,[1,2,3,4,1,2,3,4]);
});
test('同账号重入与冷却期间没有第二次请求',async()=>{
  const schedule=new RanchFamilySchedule();let release;
  const env={now:()=>time,log(){},cgi:{callShark:()=>new Promise(resolve=>{release=resolve})}};
  const first=schedule.run({},env);
  const second=await schedule.run({},env);
  assert.equal(second.ran,false);assert.equal(second.actions,0);
  const until=Date.now()+180000;release({freqCooldownUntil:until,message:'冷却'});
  const result=await first;assert.equal(result.actions,1);assert.equal(result.nextWakeAt,until);
});
import { executeNativeModuleAction, fetchNativeModuleSnapshot } from '../src/workers/nativeSubsystems.ts';

test('原生按钮限定作用域，官方任务和贡献字段可显示',async t=>{
  t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
  const mock=replies(), calls=[];
  const ctx={qq:'42',ranch:{mcFamilySpriteShopIds:'523',mcFamilyDailyMission:true},cgi:{callShark:(_,path,p)=>{
    calls.push([path,p]);return {ok:true,data:structuredClone(mock(path,p))};
  }},log(){},noteAction(){},onAuthExpired:assert.fail};
  await executeNativeModuleAction('ranch_family','open_fudai',ctx);
  assert.deepEqual(calls.map(([path,p])=>p.num??path),['cgi_farm_get_virtualtools',10,10,3]);
  calls.length=0;
  await executeNativeModuleAction('ranch_family','sponsor_and_daily',ctx);
  assert.deepEqual(calls.map(([,p])=>p.act),['sponorShip','sponorShip','dailyMission','dailyMission',2179002]);
  const snap=await fetchNativeModuleSnapshot('ranch_family',ctx);
  assert.ok(snap.rows.some(row=>row.name==='奖励'&&row.status==='可领取'));
  assert.ok(snap.rows.some(row=>row.name==='商店 · 石'&&row.col1==='需 12 贡献'));
});

test('并发免费抽取共享同一个账号请求队列',async t=>{
  t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
  const base=replies(), used=new Set(),draws=[];
  let unblock,starting;
  const gate=new Promise(resolve=>{unblock=resolve});
  const entered=new Promise(resolve=>{starting=resolve});
  const cgi={callShark:async (_,path,p)=>{
    const prefix=p.act?.slice?.(0,3);
    if(['a17','a22'].includes(prefix)) {
      if(p.act.endsWith('index')){
        const free=Number(used.has(prefix));
        starting();await gate;
        return {ok:true,data:{ecode:0,free,toolnum:0}};
      }
      draws.push(prefix);used.add(prefix);return {ok:true,data:{ecode:0,s:'奖励'}};
    }
    return {ok:true,data:structuredClone(base(path,p))};
  }};
  const family=new RanchFamilySchedule().run({baokuchou:[1],qihuanchou:[1]},{
    cgi,now:()=>time,log(){},delay:async()=>{},qq:'42',animals:{},tools:{}});
  await entered;
  const activity=runSharkActivity({cgi},'PastureJingLingBaoKu');
  unblock();await Promise.all([activity,family]);
  assert.deepEqual(draws,['a17','a22']);
});

for (const order of ['TFJ','TJF','FTJ','FJT','JTF','JFT']) {
  test('番茄、家族、戒版同账号领取两份独立免费机会，顺序 ' + order, async t => {
    t.mock.method(globalThis, 'setTimeout', callback => queueMicrotask(callback));
    const taken = new Set(), writes = [], reads = [];
    const other = replies();
    let owner;
    const cgi = { async callShark(channel, path, params) {
      const act = params.act;
      if (path !== 'cgi_pasture_kingdoms_activity' || !/^a(17|22)/.test(act)) {
        return { ok: true, data: other(path, params) };
      }
      assert.equal(channel, 'mc');
      const pool = act.slice(0, 3);
      if (act === pool + 'index') {
        reads.push([owner, pool]);
        return { ok: true, data: { ecode: 0, free: Number(taken.has(pool)), toolnum: 0 } };
      }
      assert.equal(act, pool + 'draw');
      writes.push([owner, pool]);
      taken.add(pool);
      return { ok: true, data: { ecode: 0, s: '奖励' } };
    } };
    for (owner of order) {
      let result;
      if (owner === 'F') {
        const schedule = new RanchFamilySchedule();
        result = await runSharkPlugin(dir, { baokuchou: [1], qihuanchou: [1] }, {
          runRanchFamily: rule => schedule.run(rule, { cgi, now: () => time, qq: '42', animals: {}, tools: {},
            log() {}, delay: async () => {} }),
        });
      } else {
        const plugin = owner === 'T' ? '农•活动[番茄]@0.0.1' : '活动[戒]@2.7.1';
        const rule = Object.fromEntries(Object.keys(sharkPluginById(plugin).defaultRule).map(key => [key, false]));
        const schedule = new SharkActivitySchedule(owner === 'T' ? 'tomato' : 'ring');
        result = await runSharkPlugin(plugin, { ...rule, enable_activity: true, pasture_jinglingbaoku: true }, {
          runActivities: options => schedule.run(options, () => time / 1000, id =>
            runSharkActivity({ cgi, qq: '42' }, id, options, plugin)),
        });
      }
      assert.ok(result.ok, result.summary);
    }
    const pools = order[0] === 'F' ? ['a17', 'a22'] : ['a22', 'a17'];
    assert.deepEqual(writes, pools.map(pool => [order[0], pool]));
    for (const pool of taken) assert.deepEqual(reads.filter(r => r[1] === pool).map(r => r[0]), [...order]);
  });
}

test('原包配置表和本地精灵、商品、奖励阈值相符',async()=>{
  const config=file('config_mc_ini_info.jsc');
  assert.equal(createHash('sha256').update(config).digest('hex'),'be5d333e42f0f0719c4e85e38e5579615c3bec74f691bd3ab09c6c28af868300');
  const text=config.map(b=>b^123).toString();
  const records={};
  for(const fn of text.matchAll(/async function (\w+)\(\) \{[^]*?\r?\n\}/g)) {
    records[fn[1]]=JSON.parse(await runInNewContext('('+fn[0]+')()'));
  }
  assert.deepEqual(tables.goldtreeConfig,records.goldtreeJSON);
  assert.deepEqual(tables.rankConfrontJSON,records.newConfrontRankJSON);
  assert.deepEqual(tables.dayConfrontJSON,records.dayConfrontJSON);
  assert.deepEqual(tables.duanConfrontJSON,records.duanConfrontJSON);
  assert.deepEqual(tables.speedtoolConfig,records.KingDomItemJSON);
  assert.deepEqual(Object.values(tables.spritedata).sort((a,b)=>a.id-b.id),records.eachspriteConfig.elfin.map(({id,name,spriteMainAttr})=>({id,name,spriteMainAttr})).sort((a,b)=>a.id-b.id));
  for(const row of records.jinglingshopJSON.filter(row=>row.index>=523&&row.index<=536)) assert.deepEqual(tables.jlshopdata[row.index],row);
  for(const {attributes:a} of records.spriteConflist){
    if(a.spriteMaxLevel||a.maxSpriteExp)assert.deepEqual(tables.confdata[a.id],a);
    if(a.tcName&&a.tcType)assert.deepEqual(tables.tcdata[a.id],a);
  }
});
import { familyActivities, familyFields } from '../src/shark/ranchFamily/activities.ts';
test('复用同版本活动目录与宿主动态配置，价格变化关闭礼包支出',()=>{
  const details=JSON.parse(readFileSync(new URL('../../../xml/shark_activity_details_v732.json',import.meta.url)));
  const fromXml=familyActivities(details);
  assert.deepEqual(fromXml.sgshopconf,tables.sgshopconf);
  assert.deepEqual(fromXml.sgtaskconf,tables.sgtaskconf);
  assert.deepEqual(fromXml.jlqyConfig.goods,tables.jlqyConfig.goods);
  assert.deepEqual(fromXml.jlqyConfig.reward,tables.jlqyConfig.reward);
  assert.equal(fromXml.freeGift,true);assert.equal(fromXml.giftTwoAt500,true);
  const newer=familyActivities(details,[{activity_module:'MC_SpriteVenturesModule',config:{
    goods:{value:'30,0,0,20,3,0,0,本期商品,2,0,1'},gift:{value:'2,礼包,3,600,1,物品,0'},
  }}]);
  assert.deepEqual(familyFields(newer).find(f=>f.key==='jlqy_qyexc').options,[{label:'本期商品x2',value:30}]);
  assert.equal(newer.giftTwoAt500,false);
  assert.deepEqual(familyFields(undefined).find(f=>f.key==='jlqy_qyexc').options,[]);
});

test('原包福袋失败后尝试余数，普通签到与周四停用项保持一致',async()=>{
  const take={family_sign:1,work_hour:'!7|四=22',openfudai:1};
  const override=(path,p)=> path.endsWith('fudai')&&p.num===10 ? {ecode:-2,direction:'不可开'}:undefined;
  const {calls}=await replay(take,{override});
  assert.deepEqual(calls,(await replay(take,{override,originalRun:true})).calls);
  assert.deepEqual(calls.filter(([path])=>path.endsWith('fudai')).map(([,p])=>p.num),[10,23]);
  assert.ok(calls.some(([,p])=>p.act==='sign'&&p.id===1));
});

test('无活动配置跳过联动，阶段截止、冷却和跨日时间以毫秒报告',async()=>{
  const scheduler=new RanchFamilySchedule(),calls=[];
  let stamp=Date.parse('2026-12-31T23:59:50+08:00');
  const mock=replies(),env={qq:'42',cgi:{callShark:async (_,path,p)=>{calls.push(p);return {data:structuredClone(mock(path,p))}}},
    activities:null,harvest:span,party:span,ventures:span,now:()=>stamp,delay:async()=>{},log(){},tools:{},animals:{}};
  const r=await scheduler.run({jlqy_do:1,lianhuan_do:1,shiguang_do:1},env);
  assert.ok(!calls.some(p=>/^a(15|16|20)/.test(p.act)));
  // familyMissionAndStore chooses next hour + 60 seconds. Host reload is scheduled separately.
  assert.ok(Math.abs(r.nextWakeAt-Date.now()-70000)<1000);
  // An exception in the middle of a cycle still requests the packaged ten-minute retry.
  stamp=time;
  const failed=await scheduler.run({}, {...env,cgi:{callShark(){throw Error('查询中断')}}});
  assert.ok(Math.abs(failed.nextWakeAt-Date.now()-600000)<1000);
});
test('家族首页等待跨零点，原轮继续普通签到和独立任务',async()=>{
  const traces = [];
  for (const originalRun of [true,false]) {
    let ms=Date.parse('2026-12-09T23:59:59+08:00');
    const r=await replay({family_sign:1},{originalRun,now:()=>ms,delay:s=>{ms+=s*1000}});
    traces.push(r.calls);
    assert.ok(r.calls.some(([,p])=>p.act==='sign' && p.id===1));
    assert.ok(r.calls.some(([,p])=>p.task_type==='query'));
  }
  assert.deepEqual(...traces);
});
// A fourth matching request is intercepted before it receives a reply or enters the
// accepted-call trace. Allow the two arena setup reads separately from loop iterations.
async function stalledPair(rule, override, boundary, accepted = 3, expectedExit = 'request cap') {
  const runs = [];
  for (const originalRun of [true, false]) {
    const cutoff = new Error('离线观察上限');
    let seen = 0;
    const run = await replay(rule, {
      originalRun, bounded:true, cutoff, override,
      beforeSend(path, params) {
        if (boundary(path, params) && ++seen > accepted) throw cutoff;
      },
    });
    if (originalRun) assert.equal(run.exit, expectedExit);
    else {
      assert.ok(run.logs.some(line => /^暂停\d+秒后继续$/.test(line)), '本地应自然走到本轮末尾');
      assert.ok(seen <= accepted, '本地不应触及测试上限');
    }
    assert.ok(!run.calls.some(([,p]) => p.act === 'a20buy'), '本组未授权购买');
    runs.push(run.calls);
  }
  return runs;
}

for (const [label, choices, response, localTypes, initialTickets = 10] of [
  ['单抽券数不变', [1], {ecode:0, tool:10}, [1]],
  ['十抽券数不变', [2], {ecode:0, tool:10}, [2]],
  ['先单后十且券数不变', [1,2], {ecode:0, tool:10}, [1,2]],
  ['券数仅改变文本格式', [1,2], {ecode:0, tool:'010'}, [1,2], '10'],
  ['十抽业务拒绝', [2], {ecode:-1, direction:'券不足'}, [2]],
]) {
  test('有界停滞：' + label, async () => {
    const base = replies();
    const pair = await stalledPair({jlqy_do:1, jlqy_chou:choices}, (path,p) => {
      if (p.act === 'a20index') return {...base(path,p), tool:initialTickets, b1:time/1000, b2:1};
      if (p.act === 'a20draw') return response;
    }, (_,p) => p.act === 'a20draw');
    const types = pair.map(calls => calls.filter(([,p]) => p.act === 'a20draw').map(([,p]) => p.type));
    assert.deepEqual(types, [[choices[0], choices[0], choices[0]], localTypes]);
    for (const calls of pair) assert.equal(calls.filter(([,p]) => p.act === 'a20index').length, 1);
  });
}

test('有界停滞：文本券数跨位数下降时继续所选抽法', async () => {
  for (const [type, start, cost] of [[1, 10, 1], [2, 100, 10]]) {
    const traces = [];
    for (const originalRun of [true, false]) {
      const base = replies();
      let tickets = start;
      const run = await replay({jlqy_do: 1, jlqy_chou: [type]}, {originalRun, bounded: true, override(path,p) {
        if (p.act === 'a20index') return {...base(path,p), tool: String(tickets), b1: time / 1000, b2: 1};
        if (p.act === 'a20draw') {
          assert.equal(p.type, type);
          assert.ok(tickets >= cost);
          tickets -= cost;
          return {ecode: 0, tool: String(tickets)};
        }
      }});
      if (originalRun) assert.equal(run.exit, 'returned');
      else assert.ok(run.logs.some(line => /^暂停\d+秒后继续$/.test(line)));
      const forms = run.calls.map(([, p]) => p);
      assert.equal(forms.filter(p => p.act === 'a20draw').length, start / cost);
      assert.ok(!forms.some(p => p.act === 'a20buy'));
      assert.equal(tickets, 0);
      traces.push(run.calls);
    }
    assert.deepEqual(traces[0], traces[1]);
  }
});

for (const [label, match, originalHits, localHits, localReads] of [
  ['同一可挑战对手', [{id:321,pkts:0,score:20}], 3, 1, 4],
  ['同一已战对手', [{id:321,pkts:1,score:20}], 0, 0, 4],
  ['无对手', [], 0, 0, 3],
]) {
  test('有界停滞：' + label, async () => {
    const pair = await stalledPair({battle_do:1}, (_,p) => {
      if (p.act === 'arena_index') return {ecode:0, pktimes:1, season:1, score:800, liketimes:0, match};
    }, (_,p) => p.act === 'arena_index', 5);
    const counts = pair.map(calls => {
      const forms = calls.filter(([path]) => path === 'cgi_pasture_sprite_battle').map(([,p]) => p);
      const count = (act,opt) => forms.filter(p => p.act === act && (opt === undefined || p.opt === opt)).length;
      const reads = count('arena_index');
      assert.equal(count('arena_opt',5), reads);
      assert.equal(count('arena_opt',7), reads);
      assert.equal(count('arena_match'), 0);
      assert.deepEqual(forms.filter(p=>p.act==='arena_opt' && p.opt===1).map(p=>p.tindex), [0,1,2,0,1,2]);
      const hits = forms.filter(p=>p.act==='arena_pk');
      assert.ok(hits.every(p=>p.fuin===321 && p.teamindex==='0,1,2'));
      return [reads,hits.length];
    });
    assert.deepEqual(counts, [[5,originalHits],[localReads,localHits]]);
  });
}

for (const kind of ['普通升级','持续加速','已到期的树']) {
  test('有界停滞：金钻树' + kind, async () => {
    const seconds = time / 1000;
    const tree = {id:1,lv:1,bt:kind === '普通升级' ? 0 : seconds-1,
      et:kind === '普通升级' ? 0 : kind === '持续加速' ? seconds+86400 : seconds-1};
    const base = replies();
    const isTarget = (_,p) => kind === '普通升级' ? p.act==='goldfield' && p.opt===2 : p.act==='moddata';
    const pair = await stalledPair({goldtree:kind === '持续加速' ? [1,3] : [1,2]}, (path,p) => {
      if (path==='cgi_pasture_sprite_garden' && p.act==='index') return {...base(path,p),goldfields:[tree]};
      if (p.act==='goldfield') return {ecode:0,goldfields:[tree]};
    }, isTarget, 3, kind==='已到期的树' ? 'VM timeout' : 'request cap');
    const counts = pair.map(calls => {
      const forms = calls.map(([,p])=>p);
      const treeOps = forms.filter(p=>p.act==='goldfield');
      assert.equal(treeOps.filter(p=>p.opt===6).length, 1, '独立的一键收取');
      assert.ok(treeOps.filter(p=>p.opt!==6).every(p=>p.id===1));
      assert.ok(treeOps.filter(p=>p.opt===4).every(p=>Number(p.accid)===21 && p.accnum===1));
      return [treeOps.filter(p=>p.opt===2).length, forms.filter(p=>p.act==='moddata').length,
        treeOps.filter(p=>p.opt===4).length];
    });
    if (kind === '普通升级') assert.deepEqual(counts, [[3,0,0],[1,0,0]]);
    if (kind === '持续加速') assert.deepEqual(counts, [[0,3,3],[0,1,1]]);
    if (kind === '已到期的树') {
      assert.deepEqual(counts, [[0,0,0],[0,0,0]]);
      assert.deepEqual(pair[0].at(-1), ['cgi_pasture_sprite', {act:'goldfield',opt:6}]);
      assert.ok(pair[1].some(([,p])=>p.act==='task' && p.task_type==='query'));
    }
  });
}

test('有界停滞：券数减少、对手切换、两棵树分别升级的对照', async () => {
  const rule = {jlqy_do:1, jlqy_chou:[2], battle_do:1, goldtree:[2]};
  const traces = [];
  for (const originalRun of [true, false]) {
    const base = replies();
    let tickets = 20;
    let contests = 2;
    const run = await replay(rule, {originalRun, bounded:true, override(path,p) {
      if (p.act === 'a20index') return {...base(path,p), tool:tickets, b1:time/1000, b2:1};
      if (p.act === 'a20draw') { tickets -= 10; return {ecode:0,tool:tickets}; }
      if (p.act === 'arena_index') return {...base(path,p), pktimes:contests,
        match:[{id:contests===2 ? 321 : 322,pkts:0,score:20}]};
      if (p.act === 'arena_pk') { contests--; return {ecode:0}; }
      if (path === 'cgi_pasture_sprite_garden' && p.act === 'index') {
        return {...base(path,p),goldfields:[1,2].map(id=>({id,lv:1,bt:0,et:0}))};
      }
      if (p.act === 'goldfield') return {ecode:0,goldfields:[{id:p.id,lv:1,bt:time/1000,et:time/1000+60}]};
    }});
    if (originalRun) assert.equal(run.exit, 'returned');
    else assert.ok(run.logs.some(line=>/^暂停\d+秒后继续$/.test(line)));
    const forms = run.calls.map(([,p])=>p);
    assert.deepEqual(forms.filter(p=>p.act==='a20draw').map(p=>p.type), [2,2]);
    assert.deepEqual(forms.filter(p=>p.act==='arena_pk').map(p=>p.fuin), [321,322]);
    assert.deepEqual(forms.filter(p=>p.act==='goldfield' && p.opt===2).map(p=>p.id), [1,2]);
    assert.ok(!forms.some(p=>p.act==='a20buy'));
    traces.push(run.calls);
  }
  assert.deepEqual(traces[0], traces[1]);
});

// Keep the real worker heartbeat, plugin dispatcher and familyRound. Only clocks,
// configuration, game replies and the physical waits are replaced.
function newdayWorker(t, rule, pastureMs, reply, accountId) {
  if (accountId === undefined) {
    const folder = mkdtempSync(join(tmpdir(),'family15-worker-'));
    const db = openDb(folder);
    t.after(()=>{db.close();rmSync(folder,{recursive:true,force:true})});
    accountId = upsertAccount('15001','离线家族').id;
  }
  const plugin = sharkPluginById(dir);
  assert.equal(JSON.parse(file('shark.json5')).restart, 'newday');
  assert.equal(plugin.restart, 'newday');
  const clocks = { wall: Date.parse('2026-12-09T23:59:50+08:00'), pasture: pastureMs };
  t.mock.method(Date, 'now', () => clocks.wall);
  t.mock.method(globalThis, 'setTimeout', callback => queueMicrotask(callback));
  const state = { enabled:true, rule };
  const reports = [], calls = [];
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    accountId,
    session:{qq:'family15', loggedIn:true, ranchNow:()=>clocks.pasture},
    gamedata:{animals:[], familyToolNames:{400:'初始道具'}},
    ranchFamilyRevision:0, ranchAuthRevision:0, ranchFamilySchedule:new RanchFamilySchedule(),
    sharkRestartAt:new Map(), sharkConfigProvider:()=>({[plugin.id]:state}),
    workGate:()=>()=>true, canWork:()=>true, log(){},
    onSharkRunResult:(_,r)=>reports.push(r),
    cgi:{callShark:async (channel,path,p)=>{
      calls.push([channel,path,{...p}]);
      return {ok:true,data:await reply(path,p)};
    }},
  });
  return {clocks, state, reports, calls, worker, id:plugin.id};
}

test('15 newday：普通心跳按宿主毫秒一次重建，业务截止和配置快照独立', async t => {
  const {worker,clocks,reports,calls,id} = newdayWorker(t,{},Date.parse('2026-12-10T06:30:00+08:00'),assert.fail);
  const due = Date.parse('2026-12-10T00:00:01+08:00');
  await worker.checkRanchFamily();
  const first = worker.ranchFamilySchedule;
  const host = worker.ranchFamilyHost;
  assert.equal(host.restartAt,due);
  assert.equal(reports.length,1);
  assert.equal(reports[0].nextWakeAt,clocks.wall+3600000);
  worker.gamedata.familyToolNames[400] = '刷新后的道具';
  // An earlier business wake runs the existing instance without moving the host candidate.
  worker.sharkRestartAt.set(id,clocks.wall+1000);
  clocks.wall += 1000;
  await worker.checkRanchFamily();
  assert.equal(worker.ranchFamilyHost,host);
  assert.equal(worker.ranchFamilySchedule,first);
  assert.equal(host.data.tools[400],'初始道具');
  assert.equal(reports.length,2);
  clocks.wall = due-1;
  await worker.checkRanchFamily();
  assert.equal(worker.ranchFamilySchedule,first);
  assert.equal(reports.length,2);
  clocks.wall = due;
  await Promise.all([worker.checkRanchFamily(),worker.checkRanchFamily()]);
  assert.notEqual(worker.ranchFamilySchedule,first);
  assert.equal(worker.ranchFamilyHost.data.tools[400],'刷新后的道具');
  assert.equal(worker.ranchFamilyHost.restartAt,due+86400000);
  const second = worker.ranchFamilySchedule;
  await worker.checkRanchFamily();
  assert.equal(worker.ranchFamilySchedule,second);
  assert.equal(reports.length,3);
  assert.equal(reports[2].actions,0); // pasture 06:30, default starts at noon
  assert.equal(calls.length,0);
});

test('15 newday：已发普通签到先结算，重载读回签到戳并继续独立任务', async t => {
  const pasture = Date.parse('2026-12-10T14:00:00+08:00');
  let signed = 0, release, posted;
  const signPosted = new Promise(resolve=>{ posted=resolve; });
  const signReply = new Promise(resolve=>{ release=resolve; });
  const {worker,clocks,calls,reports,id} = newdayWorker(t,{family_sign:1,task_get:1},pasture,async (_,p)=>{
    if (p.act==='index') return {family:{family_id:9,shop_lv:1,rep_lv:1,lv:1},my:{sign_ts:signed,contribution:0}};
    if (p.act==='sign') {
      assert.equal(p.id,1);
      posted();
      await signReply;
      signed=pasture/1000;
      return {ecode:0};
    }
    assert.equal(p.act,'task');
    assert.equal(p.task_type,'query');
    return {ecode:-1,direction:'测试轮次结束'};
  });
  const due = Date.parse('2026-12-10T00:00:01+08:00');
  clocks.wall=due-11000;
  const oldRound=worker.checkRanchFamily();
  await signPosted;
  const first=worker.ranchFamilySchedule;
  clocks.wall=due;
  await worker.checkRanchFamily();
  assert.equal(worker.ranchFamilySchedule,first);
  assert.equal(calls.length,2);
  release();
  await oldRound;
  assert.equal(reports[0].actions,3);
  assert.ok(worker.sharkRestartAt.get(id)>due);
  clocks.wall+=250;
  await worker.checkRanchFamily();
  const second=worker.ranchFamilySchedule;
  assert.notEqual(second,first);
  await worker.checkRanchFamily();
  assert.equal(worker.ranchFamilySchedule,second);
  assert.deepEqual(calls.map(([,path,p])=>[path,p.act]),['index','sign','task','index','task'].map(act=>['cgi_pasture_family',act]));
  assert.deepEqual(reports.map(r=>r.actions),[3,2]);
  assert.equal(worker.ranchFamilyHost.restartAt,due+86400000);
});

test('15 newday：原包整点候选与默认时段独立于宿主截止点', async t => {
  const wall = Date.parse('2026-12-09T23:59:50+08:00');
  t.mock.method(Date, 'now', () => wall);
  for (const [pasture, seconds] of [
    ['2026-12-09T23:59:50+08:00',70], // 00:01:00, well after the host deadline
    ['2026-12-10T00:00:00.999+08:00',3600], // early return uses sleep[0]
    ['2026-12-10T14:00:30+08:00',3600], // next-hour + 60s exceeds the hourly cap
    ['2026-12-10T14:59:59+08:00',61],
  ]) {
    const ms = Date.parse(pasture);
    const packed = await replay({}, {originalRun:true,ms});
    const local = await replay({}, {ms});
    assert.deepEqual(local.calls,packed.calls);
    assert.equal(packed.sleepSeconds,seconds);
    assert.equal(local.result.nextWakeAt, wall + seconds*1000);
  }
});

test('15 newday：业务错误退避期间错过宿主候选，恢复工作后只补一次装载', async t => {
  const f = newdayWorker(t,{},Date.parse('2026-12-09T12:30:00+08:00'),()=>{
    throw new Error('模拟读取失败');
  });
  const {worker,clocks,reports,calls,id} = f;
  const due = Date.parse('2026-12-10T00:00:01+08:00');
  await worker.checkRanchFamily();
  assert.equal(worker.sharkRestartAt.get(id),clocks.wall+600000);
  const originalInstance = worker.ranchFamilySchedule;
  clocks.wall = due-1;
  await worker.checkRanchFamily();
  worker.canWork=()=>false;
  clocks.wall=due;
  await worker.checkRanchFamily();
  assert.equal(calls.length,1);
  assert.equal(worker.ranchFamilySchedule,originalInstance);
  assert.equal(worker.ranchFamilyHost.restartAt,due);
  clocks.wall=due+2*86400000+1300;
  worker.canWork=()=>true;
  await Promise.all([worker.checkRanchFamily(),worker.checkRanchFamily()]);
  assert.notEqual(worker.ranchFamilySchedule,originalInstance);
  assert.equal(worker.ranchFamilyHost.restartAt,due+3*86400000);
  await worker.checkRanchFamily();
  assert.deepEqual(reports.map(r=>r.actions),[1,1]);
  assert.equal(calls.length,2);
  assert.equal(worker.sharkRestartAt.get(id),clocks.wall+600000);
});

test('15 newday：固定模块入口调用 mainLoop，启动后按规则等待或按异常退避', async () => {
  const root = 230587;
  const decoded = bytes.map(b => b ^ 123);
  // The closure for mainLoop is stored and fetched from the same module reference (54).
  assert.equal(decoded.readUInt16LE(root+9),54);
  assert.equal(decoded.subarray(root+3866,root+3873).toString('hex'),'5e3600ee0e062e');
  for (const [fail, expected] of [[false,3600],[true,600]]) {
    const messages = [], waits = [];
    const firstWait = new Promise((resolve,reject) => {
      const sandbox = { player:{rule:{}}, logger:{log:s=>messages.push(s),error:s=>messages.push(s)},
        time:{getString(){
          if (fail) throw new Error('模拟启动轮异常');
          return Date.parse('2026-12-10T00:00:01+08:00');
        }},
        delay(seconds) { waits.push(seconds); resolve(); return new Promise(()=>{}); },
      };
      runInNewContext(original+'\nmainLoop()',sandbox).catch(reject);
    });
    await firstWait;
    assert.deepEqual(waits,[expected]);
    assert.match(messages.at(-1),fail ? /暂停10分钟后重试/ : /未到设定时间/);
  }
});

test('空任务表仍可领取累登、兑换时光商品、领取联欢排名奖及奇遇抽奖', async () => {
  const activities = familyActivities(undefined, [
    {activity_module:'MC_ShsgModule', shopData:[{tips:'回放商品',price:1,limit:2}]},
    {activity_module:'MC_SpritelianhuanModule'},
    {activity_module:'MC_SpriteVenturesModule'},
  ]);
  const rule = {shiguang_do:1, shiguang_exc:'1', lianhuan_do:1, jlqy_do:1, jlqy_chou:[1]};
  const override = (path,p) => {
    if (p.act === 'a16index') return {ecode:0,l_day:1,l_daydraw:0,l_taskdraw:0,l_shop1:1};
    if (p.act === 'a20index') return {...replies()(path,p),b1:time/1000,b2:1};
  };
  const actual = await replay(rule,{activities,override});
  const expected = await replay(rule,{activities,override,originalRun:true});
  assert.deepEqual(actual.calls,expected.calls);
  assert.deepEqual(actual.waits,expected.waits);
  assert.deepEqual(actual.calls.map(([,p])=>p.act).filter(a=>/^a(15|16|20)/.test(a)),
    ['a16index','a16draw','a16buy','a15index','a15rank','a20index','a20draw']);
});

test('排位首页跨轮保留；失败的首页查询或重新装载清除旧点赞对象', async () => {
  const rule = {battle_do:1};
  const followups = [{battle_like:1}, rule, {battle_like:1}];
  const run = originalRun => {
    let reads = 0;
    return replay(rule,{originalRun,followups,override(path,p) {
      if (p.act === 'arena_index') return ++reads === 1
        ? {...replies()(path,p),pktimes:0} : {ecode:-1,direction:'读取失败'};
    }});
  };
  const actual = await run(false), expected = await run(true);
  assert.deepEqual(actual.calls,expected.calls);
  assert.deepEqual(actual.waits,expected.waits);
  const arena = actual.calls.map(([,p])=>p).filter(p=>p.act?.startsWith('arena'));
  assert.deepEqual(arena.map(p=>p.opt ?? p.act), ['arena_index',5,7,8,'arena_index']);
  assert.equal(arena[3].fuin,'321');
  for (const originalRun of [true,false]) {
    const fresh = await replay({battle_like:1},{originalRun});
    assert.ok(!fresh.calls.some(([,p])=>p.opt === 8));
  }
});

test('首次读取牧场时钟异常后等待600秒，下轮可重入', async t => {
  t.mock.method(Date,'now',()=>time);
  const schedule = new RanchFamilySchedule();
  const env = {now(){throw Error('牧场时钟不可用')}, log(){}, qq:'42'};
  const failed = await schedule.run({},env);
  assert.equal(failed.actions,0);
  assert.equal(failed.ok,false);
  assert.equal(failed.nextWakeAt,time+600000);
  env.now = () => Date.parse('2026-12-31T06:00:00+08:00');
  assert.equal((await schedule.run({},env)).ok,true);
});

test('荣耀殿堂按前三名轮转，名单不足时只提交已有位置再退避', async t => {
  t.mock.method(Date,'now',()=>time);
  for (const [size,likes] of [[0,[]],[1,['1']],[2,['1','2']],[3,['1','2','3','1']],[4,['1','2','3','1']]]) {
    const rule = {battle_do:1,battle_like:1};
    const override = (path,p) => {
      if (p.act === 'arena_index') return {...replies()(path,p),pktimes:0,liketimes:4};
      if (p.act === 'arena_opt' && p.opt === 7) return {ecode:0,rank:Array.from({length:size},(_,i)=>({QQ:String(i+1),nick:'模拟'}))};
    };
    const actual = await replay(rule,{override});
    const expected = await replay(rule,{originalRun:true,override,expectOriginalError:true});
    assert.deepEqual(actual.calls,expected.calls);
    assert.deepEqual(actual.waits,expected.waits);
    assert.deepEqual(actual.calls.filter(([,p])=>p.opt === 8).map(([,p])=>p.fuin),likes);
    const incomplete = size === 1 || size === 2;
    assert.equal(Boolean(expected.error),incomplete);
    assert.equal(actual.result.ok,!incomplete);
    if (incomplete) assert.equal(actual.result.nextWakeAt,time+600000);
  }
});

test('收获时光编号超过末项一位时进商店才退避，超过两位时首个请求前结束', async t => {
  t.mock.method(Date,'now',()=>time);
  const count = tables.sgshopconf.length;
  for (const extra of [1,2]) {
    const rule = {family_sign:1,shiguang_exc:String(count+extra)};
    const actual = await replay(rule);
    const expected = await replay(rule,{originalRun:true,expectOriginalError:true});
    assert.deepEqual(actual.calls,expected.calls);
    assert.deepEqual(actual.waits,expected.waits);
    assert.equal(Boolean(expected.error),extra === 1);
    assert.equal(actual.result.nextWakeAt,time+(extra === 1 ? 600 : 3600)*1000);
    if (extra === 1) {
      assert.ok(actual.calls.some(([,p])=>p.act === 'sign'));
      assert.equal(actual.calls.at(-1)[1].act,'a16index');
    } else assert.equal(actual.calls.length,0);
  }
});

test('家族商店跨轮读取模拟余额和日限额，同名高价拒绝后尝试低价', async () => {
  for (const [level,limit] of [[1,3],[2,5],[3,8],[4,12],[5,16],[6,20]]) {
    const rule = {shop_exc:'石'};
    const run = async originalRun => {
      let contribution = 100, drawn = limit-2, items = 0;
      const attempts = [];
      const trace = await replay(rule,{originalRun,followups:[rule],override(path,p) {
        if (path !== 'cgi_pasture_family') return;
        if (p.act === 'index') return {family:{family_id:1,shop_lv:level,rep_lv:1,lv:1},my:{contribution,sign_ts:0}};
        if (p.shop_type === 'query') return {ecode:0,daily_shop_draw:drawn,
          gifts:[{name:'石',num:1},{name:'石头',num:1},{name:'石',num:2}],conf:[8,1,12]};
        if (p.shop_type === 'exchange') {
          attempts.push(p.draw_id);
          if (p.draw_id === 3) return {ecode:-1,direction:'商品售罄'};
          contribution -= 8; drawn++; items++;
          return {ecode:0};
        }
      }});
      assert.deepEqual({attempts,contribution,drawn,items},{attempts:[3,1,1],contribution:84,drawn:limit,items:2});
      return trace;
    };
    const actual = await run(false), expected = await run(true);
    assert.deepEqual(actual.calls,expected.calls);
    assert.deepEqual(actual.waits,expected.waits);
  }
});

test('15 普通签到和任务奖励入账后，商店仍按开场贡献决定当轮兑换量', async () => {
  const rule = { family_sign: 1, task_get: 1, shop_exc: '石' };
  async function play(originalRun) {
    let contribution = 8, signTs = 0, taskClaimed = false, draws = 0;
    const ledger = [];
    const trace = await replay(rule, { originalRun, followups: [rule], override(path, p) {
      if (path !== 'cgi_pasture_family') return;
      if (p.act === 'index') {
        ledger.push(['首页', contribution]);
        return { family: { family_id: 1, shop_lv: 1, rep_lv: 1, lv: 1 }, my: { contribution, sign_ts: signTs } };
      }
      if (p.act === 'sign') {
        assert.equal(p.id, 1);
        signTs = time / 1000;
        contribution += 4;
        ledger.push(['签到', contribution]);
        return { ecode: 0, contribution };
      }
      if (p.task_type === 'query') return { ecode: 0, task: [
        { ...task('已完成的任务', 1), bit: Number(taskClaimed) }, { ...task('已领过', 1), bit: 1 },
        task('服务端暂拒', 1), task('未完成'),
      ] };
      if (p.task_type === 'exchange') {
        if (p.draw_id === 3) {
          ledger.push(['领任务被拒', p.draw_id, contribution]);
          return { ecode: -23, direction: '此任务暂不可领' };
        }
        assert.equal(p.draw_id, 1);
        assert.equal(taskClaimed, false);
        taskClaimed = true;
        contribution += 10;
        ledger.push(['领任务', p.draw_id, contribution]);
        return { ecode: 0, contribution };
      }
      if (p.shop_type === 'query') return { ecode: 0, gifts: [{ name: '石', num: 1 }], conf: [8], daily_shop_draw: draws };
      if (p.shop_type === 'exchange') {
        assert.equal(p.draw_id, 1);
        assert.ok(contribution >= 8);
        contribution -= 8;
        ledger.push(['兑换', ++draws, contribution]);
        return { ecode: 0, contribution };
      }
    } });
    return { ledger, calls: trace.calls, waits: trace.waits };
  }
  const expected = await play(true);
  assert.deepEqual(expected.ledger, [
    ['首页', 8], ['签到', 12], ['领任务', 1, 22], ['领任务被拒', 3, 22], ['兑换', 1, 14],
    ['首页', 14], ['领任务被拒', 3, 14], ['兑换', 2, 6],
  ]);
  assert.deepEqual(await play(false), expected);
});

test('15 普通签到保留旧表单编号，被拒后独立领取后一个家族任务', async () => {
  const saved = resolveStoredSharkRule(sharkPluginById(dir), {rule: {'shark.rule.family_sign': '01'}});
  assert.equal(saved.family_sign, '01');
  const legacy = {family_sign: '01', task_get: 1, shop_exc: '石'};
  const current = {...legacy, family_sign: 1};
  async function play(originalRun) {
    let round = 0, contribution = 0, signTs = 0, taskClaimed = false, draws = 0;
    const ledger = [];
    const trace = await replay(legacy, {originalRun, followups: [current, current], override(path, form) {
      if (path !== 'cgi_pasture_family') return;
      if (form.act === 'index') {
        ledger.push([++round, '首页', contribution]);
        return {family: {family_id: 1, shop_lv: 1, rep_lv: 1, lv: 1}, my: {contribution, sign_ts: signTs}};
      }
      if (form.act === 'sign') {
        if (form.id === '01') {
          ledger.push([round, '签到被拒', form.id, contribution]);
          return {ecode: -1, direction: '当前签到编号不可用'};
        }
        assert.equal(form.id, 1);
        assert.equal(signTs, 0);
        signTs = time / 1000;
        contribution += 4;
        ledger.push([round, '签到', form.id, contribution]);
        return {ecode: 0};
      }
      if (form.task_type === 'query') return {ecode: 0, task: [
        task('任务一', Number(round === 1)), {...task('任务二', 1), bit: Number(taskClaimed)},
      ]};
      if (form.task_type === 'exchange') {
        if (form.draw_id === 1) {
          ledger.push([round, '任务被拒', form.draw_id, contribution]);
          return {ecode: -1, direction: '此任务暂不可领'};
        }
        assert.equal(form.draw_id, 2);
        assert.equal(taskClaimed, false);
        taskClaimed = true;
        contribution += 8;
        ledger.push([round, '领任务', form.draw_id, contribution]);
        return {ecode: 0};
      }
      if (form.shop_type === 'query') return {ecode: 0, gifts: [{name: '石', num: 1}], conf: [8], daily_shop_draw: draws};
      if (form.shop_type === 'exchange') {
        assert.equal(form.draw_id, 1);
        assert.ok(contribution >= 8);
        draws++;
        contribution -= 8;
        ledger.push([round, '兑换', contribution]);
        return {ecode: 0};
      }
    }});
    return {ledger, calls: trace.calls, waits: trace.waits};
  }
  const expected = await play(true);
  assert.deepEqual(expected.ledger, [
    [1, '首页', 0], [1, '签到被拒', '01', 0], [1, '任务被拒', 1, 0], [1, '领任务', 2, 8],
    [2, '首页', 8], [2, '签到', 1, 12], [2, '兑换', 4], [3, '首页', 4],
  ]);
  assert.deepEqual(await play(false), expected);
});

test('15 家族商店原样处理已兑换次数的数字和文本，逐笔核对贡献', async () => {
  async function play(originalRun, countAsText) {
    const rule = { shop_exc: '石' };
    let contribution = 60, drawn = 1;
    const ledger = [];
    const trace = await replay(rule, { originalRun, followups: [rule], override(path, p) {
      if (path !== 'cgi_pasture_family') return;
      if (p.act === 'index') return { family: { family_id: 1, shop_lv: 1, rep_lv: 1, lv: 1 }, my: { contribution, sign_ts: 0 } };
      if (p.shop_type === 'query') {
        const count = countAsText ? String(drawn) : drawn;
        ledger.push(['商店', count, contribution]);
        return { ecode: 0, gifts: [{ name: '石', num: 1 }], conf: [8], daily_shop_draw: count };
      }
      if (p.shop_type === 'exchange') {
        assert.equal(p.draw_id, 1);
        assert.ok(drawn < 3);
        contribution -= 8;
        ledger.push(['兑换', ++drawn, contribution]);
        return { ecode: 0 };
      }
    } });
    return { ledger, calls: trace.calls, waits: trace.waits };
  }
  for (const countAsText of [false, true]) {
    const expected = await play(true, countAsText);
    assert.deepEqual(await play(false, countAsText), expected);
    assert.deepEqual(expected.ledger, countAsText
      ? [['商店', '1', 60], ['兑换', 2, 52], ['商店', '2', 52], ['兑换', 3, 44]]
      : [['商店', 1, 60], ['兑换', 2, 52], ['兑换', 3, 44], ['商店', 3, 44]]);
  }
});

test('不完整的放生预览、领主礼包回包及月度查询失败均结束本轮并退避', async t => {
  t.mock.method(Date,'now',()=>time);
  for (const [rule,act,response] of [
    [{jingling_release:[9010,0]},'play',{ecode:0,suipian:1}],
    [{lingzhugift_get:1},'mod_vip',{ecode:0}],
    [{month_taskdraw:1},'taskindex',{ecode:-1,direction:'活动已结束'}],
  ]) {
    const override = (_,p) => p.act === act ? response : undefined;
    const selected = {...rule, jingling_shop:[523]};
    const actual = await replay(selected,{override});
    const expected = await replay(selected,{originalRun:true,expectOriginalError:true,override});
    assert.ok(expected.error);
    assert.equal(actual.result.ok,false);
    assert.deepEqual(actual.calls,expected.calls);
    assert.deepEqual(actual.waits,expected.waits);
    assert.equal(actual.calls.at(-1)[1].act,act);
    assert.equal(actual.result.nextWakeAt,time+600000);
    assert.ok(!actual.calls.some(([,p])=>p.tips === 1 || p.act === 'sell' || p.act === 'modshop'));
  }
});
import { moduleConstants, readFunctions } from '../scripts/shark-bytecode-functions.mjs';

const harvestModule = 'PastureShouHuoShiGuang';
const harvestPath = 'cgi_pasture_kingdoms_activity';
const harvestDetails = JSON.parse(readFileSync(new URL('../../../xml/shark_activity_details_v732.json',import.meta.url)));
const harvestRows = Object.fromEntries(harvestDetails.spritefengshouhaoli.elements.map(({attributes}) => [attributes.name,attributes.value]));
const harvestEditions = {
  '03': {dir:'农•活动[番茄]@0.0.1', subdir:'src/activities', edition:'tomato', list:'7,8',
    hash:'be22faf7f87726d0c19f085070341ba292e7774d66f3ea3f8761c462e6fab378'},
  '11': {dir:'活动[戒]@2.7.1', subdir:'src', edition:'ring', list:'7,8,10',
    hash:'8326eaadc8fc956ded2ac429dbdb30096610867141a1c0d4af2dfd3ec6468ecf'},
};

function harvestAccount() {
  const state = {l_day:2,l_daydraw:1,l_taskdraw:10,
    ...Object.fromEntries(tables.sgtaskconf.map(row => [row.tasktype,0])),
    ...Object.fromEntries(tables.sgshopconf.map((_,i) => ['l_shop'+(i+1),0])),
    l_type47:5,l_type49:1,l_shop10:2};
  const inventory = {'金钻':200000};
  const reads = [], payments = [], refused = [];
  function reject(owner,act,id,direction) {
    refused.push([owner,act,id]);
    return {ecode:-1,direction};
  }
  function send(owner,path,p) {
    const {act,id} = p;
    if (act === 'modshop') {
      assert.equal(path,'cgi_pasture_kingdoms');
      assert.deepEqual({...p},{act:'modshop',opt:2,shopid:5,num:1,index:523});
      const item = tables.jlshopdata[p.index];
      assert.ok(state.l_type111 < item.buy_time && inventory['金钻'] >= item.price);
      state.l_type111++;
      inventory['金钻'] -= item.price;
      inventory[item.name] = (inventory[item.name] ?? 0) + Number(item.unit);
      return {ecode:0,s:item.name};
    }
    if (path !== harvestPath) return;
    if (act === 'a16index') {
      reads.push([owner,{...state}]);
      return {ecode:0,...state};
    }
    let reward;
    if (act === 'a16buy') {
      const [price,limit] = harvestRows['price'+id].split(',').map(Number);
      assert.ok([7,8,10].includes(id) && inventory['金钻'] >= price);
      if (state['l_shop'+id] >= limit) return reject(owner,act,id,'兑换次数已达上限');
      state['l_shop'+id]++;
      inventory['金钻'] -= price;
      reward = harvestRows['goods'+id];
    } else {
      assert.ok(act === 'a16draw' || act === 'a16task');
      const login = act === 'a16draw', key = login ? 'l_daydraw' : 'l_taskdraw';
      const taskRow = tables.sgtaskconf[id-1];
      assert.ok(login ? id <= state.l_day : state[taskRow.tasktype] >= taskRow.tasklimit);
      const place = 10 ** (id-1);
      if (Math.floor(state[key]/place)%10) return reject(owner,act,id,'奖励已领取');
      state[key] += place;
      reward = harvestRows[(login ? 'reward' : 'task')+id];
    }
    for (const part of reward.split('\\n')) {
      const [,name,quantity] = /^(.+)x(\d+)$/.exec(part);
      inventory[name] = (inventory[name] ?? 0) + Number(quantity);
    }
    payments.push([owner,act,id]);
    return {ecode:0,s:reward.replaceAll('\\n',',')};
  }
  return {state,inventory,reads,payments,refused,send};
}

async function replaySharedGifts(order, packaged, staleWeek = false) {
  const paid = { week: null, daily: null, level: null };
  const writes = [], trace = [], statuses = [];
  function respond(owner, path, data) {
    const { act, opt } = data;
    if (act === 'weekgift_index') return { ecode: 0, l: staleWeek ? 0 : Number(paid.week !== null) };
    if (act === 'mod_vip' && opt === 1) return { ecode: 0, daylimit: 0, limit: 2, viplv: 2 };
    const gift = act === 'weekgift_get' ? 'week' : act === 'mod_vip' ? (opt === 3 ? 'daily' : 'level') : null;
    if (!gift) return undefined;
    if (gift === 'level') assert.deepEqual({ ...data }, { act: 'mod_vip', opt: 2, id: 2 });
    const accepted = paid[gift] === null;
    writes.push([owner, gift, accepted]);
    if (accepted) paid[gift] = owner;
    return { ecode: accepted ? 0 : -111, s: accepted ? '一份' : '', pkg: [], direction: accepted ? '' : '已领取' };
  }
  for (const owner of order) {
    if (owner === '15') {
      const run = await replay({linshi:1, lingzhugift_get:1}, {
        originalRun: packaged, override: (path, data) => respond(owner, path, data),
      });
      run.calls.forEach(([path, data], i) => trace.push([owner, run.channels[i], path, data]));
      continue;
    }
    const edition = harvestEditions[owner];
    const rule = { app_farm_zhoulibao: true, pasture_yulinglingzhu: true };
    const player = { rule, platform: 14, version: 1 };
    const send = (channel, path, data) => {
      trace.push([owner, channel, path, { ...data }]);
      const response = respond(owner, path, data);
      assert.ok(response, path);
      return response;
    };
    for (const id of ['AppFarm30ZhouLiBao', 'PastureYuLinLingZhu']) {
      if (packaged) {
        const bytes = readFileSync(new URL('../../../_shark/' + edition.dir + '/' + edition.subdir + '/' + id + '.jsc', import.meta.url));
        const artifact = readFunctions(bytes);
        const [activityName, activityType, activityId] = moduleConstants(artifact);
        const entry = artifact.rows.find(row => row.name === 'activityLogic').source;
        const status = await runInNewContext(entry + '\nactivityLogic()', {
          activityName, activityType, activityId, player, logger: {log() {}},
          ErrCode: {SUCCESSED: 'ok', FAILED: 'error'},
          utils: {isActivityInPogress: () => true, getFarmActivityInfo: () => ({})},
          delayRequest: ({url, data}) => send(url.slice(2,4), url.slice(5), data),
        });
        statuses.push([owner, id, status]);
      } else {
        const ctx = { qq: '42', farmNowSeconds: () => time / 1000,
          readActivityPlayerClient: () => ({platform:14, version:1}),
          magicPoolRewards: {mobileGiftWindows: {activityweekgift:span}, activityWindows:{mc_act_yulinglingzhu:span}},
          cgi: {callShark: (channel, path, data) => ({ok:true, data:send(channel, path, data)})},
        };
        const run = await runSharkActivity(ctx, id, rule, edition.dir);
        statuses.push([owner, id, ['online', 'claimed'].includes(run.status) ? 'ok' : run.status]);
      }
    }
  }
  return { paid, writes, trace, statuses };
}

for (const order of [
  ['03','11','15'], ['03','15','11'], ['11','03','15'],
  ['11','15','03'], ['15','03','11'], ['15','11','03'],
]) {
  for (const stale of [false, true]) test('周礼包和领主三包共享账本 ' + order.join('→') + ' 旧主页=' + stale, async t => {
    t.mock.method(globalThis, 'setTimeout', callback => queueMicrotask(callback));
    const reference = await replaySharedGifts(order, true, stale);
    assert.deepEqual(await replaySharedGifts(order, false, stale), reference);
    assert.equal(reference.paid.week, order[0]);
    assert.equal(reference.paid.daily, order[0]);
    assert.equal(reference.paid.level, order[0] === '15' ? null : order[0]);
    assert.equal(reference.writes.filter(([, gift]) => gift === 'daily').length, 3);
    assert.equal(reference.writes.filter(([, gift]) => gift === 'week').length, stale ? 3 : order[0] === '15' ? 1 : 2);
    for (const act of ['shaketree', 'modmultifunc']) {
      assert.ok(reference.trace.some(([owner,,, data]) => owner === '15' && data.act === act));
    }
  });
}

test('三包初始领奖开关：包已启用，保留各自的子项默认值', async t => {
  t.mock.method(globalThis, 'setTimeout', callback => queueMicrotask(callback));
  const ids = ['AppFarm30ZhouLiBao', 'PastureYuLinLingZhu'];
  const traces = [];
  for (const packaged of [true, false]) {
    const trace = [];
    for (const edition of Object.values(harvestEditions)) {
      const base = new URL('../../../_shark/' + edition.dir + '/', import.meta.url);
      const manifest = JSON5.parse(readFileSync(new URL('shark.json5', base), 'utf8'));
      function send(id, path, data) {
        trace.push([edition.edition, id, path, {...data}]);
        if (data.act === 'weekgift_index') return {ecode:0, l:0};
        if (data.opt === 1) return {ecode:0, viplv:2, daylimit:0, limit:2};
        return {ecode:0, s:'已领', pkg:[]};
      }
      if (packaged) {
        for (const id of ids) {
          const artifact = readFunctions(readFileSync(new URL(edition.subdir + '/' + id + '.jsc', base)));
          const [activityName, activityType, activityId] = moduleConstants(artifact);
          const entry = artifact.rows.find(row => row.name === 'activityLogic').source;
          await runInNewContext(entry + '\nactivityLogic()', {
            activityName, activityType, activityId, player:{rule:manifest['default-rule'],platform:14,version:1},
            ErrCode:{NOT_ENABLE:'disabled',SUCCESSED:'ok'}, logger:{log() {}},
            utils:{isActivityInPogress:()=>true,getFarmActivityInfo:()=>({})},
            delayRequest:({url,data})=>send(id,url,data),
          });
        }
      } else {
        const clock = () => time / 1000;
        const schedule = new SharkActivitySchedule(edition.edition, '42');
        const run = await runSharkPlugin(edition.dir, {enable_activity:true}, {
          runActivities: rule => schedule.run(rule, clock, id => {
            if (!ids.includes(id)) return {status:'online',actions:0};
            return runSharkActivity({qq:'42',farmNowSeconds:clock,readActivityPlayerClient:()=>({platform:14,version:1}),
              magicPoolRewards:{mobileGiftWindows:{activityweekgift:span},activityWindows:{mc_act_yulinglingzhu:span}},
              cgi:{callShark:(channel,path,data)=>({ok:true,data:send(id,'{!'+channel+'}'+path,data)})},
            },id,rule,edition.dir);
          }),
        });
        assert.ok(run.ok, run.summary);
      }
    }
    const family = await replay({}, {originalRun:packaged});
    assert.ok(!family.calls.some(([,p]) => p.act === 'weekgift_get' || p.act === 'mod_vip'));
    traces.push(trace);
  }
  assert.deepEqual(traces[1], traces[0]);
  assert.deepEqual(traces[0].map(([owner,,,p])=>[owner,p.opt ?? p.act]), [
    ['tomato','weekgift_index'], ['tomato','weekgift_get'], ['tomato',1], ['tomato',3], ['tomato',2],
  ]);
});

async function harvestRun(order, packaged, ms, holdFirstPage = false) {
  const {state,inventory,reads,payments,refused,send} = harvestAccount();
  const captured = Promise.withResolvers(), release = Promise.withResolvers();
  const trace = [];
  async function runOwner(owner) {
    if (owner === '15') {
      const result = await replay({shiguang_do:1,shiguang_exc:'7,10',jingling_shop:[523]},
        {ms,originalRun:packaged,override:(path,p) => send(owner,path,p)});
      if (!packaged) assert.ok(result.result.ok,result.result.summary);
      result.calls.forEach(([path,p],i) => trace.push([owner,result.channels[i],path,p]));
      return;
    }
    const edition = harvestEditions[owner];
    const rule = {pasture_shouhuo_shiguang:true,pasture_shouhuo_shiguang_exchange:true,
      pasture_shouhuo_shiguang_list:edition.list,pasture_shouhuo_shiguang_lp:true};
    const request = async (channel,path,p) => {
      assert.equal(channel,'mc');
      assert.equal(path,harvestPath);
      trace.push([owner,channel,path,{...p}]);
      const reply = send(owner,path,p);
      if (holdFirstPage && owner === order[0] && p.act === 'a16index') {
        captured.resolve();
        await release.promise;
      }
      return reply;
    };
    if (packaged) {
      const bytes = readFileSync(new URL('../../../_shark/'+edition.dir+'/'+edition.subdir+'/'+harvestModule+'.jsc',import.meta.url));
      assert.equal(createHash('sha256').update(bytes).digest('hex'),edition.hash);
      const artifact = readFunctions(bytes);
      const [activityName,activityType,activityId,activityMainInfo] = moduleConstants(artifact);
      const fn = artifact.rows.find(row => row.name === 'activityLogic').source;
      const status = await runInNewContext(fn+'\nactivityLogic()',{
        activityName,activityType,activityId,activityMainInfo,player:{uin:'42',rule},logger:{log(){}},
        ErrCode:{SUCCESSED:'online'}, isExchangeTime:() => new Date(ms).getHours() >= 20,
        utils:{isActivityInPogress:()=>true,isActivityLastDay:()=>true,
          getXmlConfigElement:(_a,_b,_c,{name})=>harvestDetails[name],convertPkgToStr:s=>s},
        delayRequest:({url,data}) => {
          assert.equal(url,'{!mc}'+harvestPath);
          return request('mc',harvestPath,data);
        },
      });
      assert.equal(status,'online');
    } else {
      const clock = () => ms/1000;
      const ctx = {qq:'42',farmNowSeconds:clock,magicPoolRewards:{
        activityWindows:{mc_act_shsgentrance:span},activityDetails:harvestDetails},
        cgi:{callShark:async (channel,path,p) => ({ok:true,data:await request(channel,path,p)})}};
      const off = Object.fromEntries(Object.keys(sharkPluginById(edition.dir).defaultRule).map(key=>[key,false]));
      const scheduler = new SharkActivitySchedule(edition.edition,'42');
      const result = await runSharkPlugin(edition.dir,{...off,...rule,enable_activity:true},{
        runActivities:options => scheduler.run(options,clock,id => {
          assert.equal(id,harvestModule);
          return runSharkActivity(ctx,id,options,edition.dir);
        }),
      });
      assert.ok(result.ok,result.summary);
    }
  }
  if (holdFirstPage) {
    const pending = runOwner(order[0]);
    try {
      await Promise.race([captured.promise,pending.then(()=>assert.fail('首包未读取首页'))]);
      for (const owner of order.slice(1)) await runOwner(owner);
    } finally {
      release.resolve();
      await pending;
    }
  } else {
    for (const owner of order) await runOwner(owner);
  }
  return {state,inventory,reads,payments,refused,trace};
}

for (const sequence of ['15/03','03/15','15/11','11/15','15/03/11','15/11/03','03/15/11','11/15/03','03/11/15','11/03/15','11/15/03@19:59']) {
  test('同账号收获时光 '+sequence, async t => {
    t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
    const [ids,early] = sequence.split('@'), order = ids.split('/');
    const ms = early ? Date.parse('2026-12-31T19:59:00+08:00') : time;
    const actual = await harvestRun(order,false,ms);
    const expected = await harvestRun(order,true,ms);
    assert.deepEqual(actual,expected);
    const {payments,inventory,state,reads} = actual;
    assert.deepEqual(actual.refused,[]);
    assert.deepEqual(reads.map(([owner])=>owner),order);
    const next = order[order.indexOf('15')+1];
    for (const [index,[,page]] of reads.entries()) {
      const afterFamily = index > order.indexOf('15');
      assert.equal(page.l_type111,afterFamily ? 3 : 0);
      assert.equal(page.l_daydraw,index ? 11 : 1);
      assert.equal(page.l_taskdraw,index === 0 ? 10 : index > order.indexOf('15')+1 ? 1000011 : 11);
    }
    const owners = (act,id) => payments.filter(p=>p[1]===act && p[2]===id).map(p=>p[0]);
    assert.deepEqual(owners('a16draw',2),[order[0]]);
    assert.deepEqual(owners('a16task',1),[order[0]]);
    assert.deepEqual(owners('a16task',7),next ? [next] : []);
    // Activity packages stop at the shifted XML limits. Package 15 fills the actual shop limits.
    const earlier = id => !early && order.includes(id) && order.indexOf(id)<order.indexOf('15');
    assert.deepEqual(owners('a16buy',7),!early && order[0] !== '15' ? [order[0],'15','15'] : ['15','15','15']);
    assert.deepEqual(owners('a16buy',10),earlier('11') ? ['11','15','15'] : ['15','15','15']);
    assert.deepEqual(owners('a16buy',8),early ? [] : [order.find(id=>id!=='15')]);
    assert.deepEqual([state.l_daydraw,state.l_taskdraw,state.l_type111,state.l_shop7,state.l_shop8,state.l_shop10],
      [11,next ? 1000011 : 11,3,3,early ? 0 : 1,5]);
    assert.deepEqual(inventory,{'金钻':41650+(next?2400:0)+(early?25000:0),'普通精灵玩具':7,
      '精灵升级药水（小）':100,'金币':400000,'旋风卫衣(高档)':1,'高速有机罐头':1,
      '黄金动物卡':3,'双倍经验卡':3,'中级幼崽卡':3,'挑战福袋':6,'高速罐头':6,'普通有机罐头':6,
      ...(early ? {} : {'高级训练糖果':10,'普通训练糖果':20}),...(next ? {'中级精灵玩具':1} : {})});
  });
}

test('同账号收获时光 03 首页在途，15 和 11 先结算', async t => {
  t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
  const order = ['03','15','11'];
  const actual = await harvestRun(order,false,time,true);
  assert.deepEqual(actual,await harvestRun(order,true,time,true));
  const sequential = await harvestRun(order,false,time);
  assert.deepEqual(actual.refused,[
    ['03','a16draw',2],['03','a16task',1],['03','a16buy',7],
  ]);
  assert.deepEqual(actual.payments,[
    ['15','a16draw',2],['15','a16task',1],
    ...[7,7,7,10,10,10].map(id=>['15','a16buy',id]),
    ['11','a16task',7],['11','a16buy',8],['03','a16buy',8],
  ]);
  assert.deepEqual(actual.reads.map(([owner,page])=>[owner,page.l_daydraw,page.l_type111,page.l_shop7,page.l_shop8]),
    [['03',1,0,0,0],['15',1,0,0,0],['11',11,3,3,0]]);
  assert.deepEqual(actual.state,{...sequential.state,l_shop8:2});
  assert.deepEqual(actual.inventory,{...sequential.inventory,'金钻':19050,'高级训练糖果':20,'普通训练糖果':40});
});
// Run the shipped cache wrappers, initialization and heartbeat against the same clock as the plugin.
function familyReferenceHost(image, initial, start) {
  const code = image.subarray(40694000,40716900).map(b=>b^123).toString();
  const method = (signature, end='\r\n  }') => {
    const from = code.indexOf(signature+' {'), to = code.indexOf(end,from);
    assert.ok(from >= 0 && to > from,signature);
    return code.slice(from,to+end.length);
  };
  const ctx = {global:{},player:{},weekDate:{}};
  ctx.shark = runInNewContext('({'+['getFormatDate(ts)','setCache(key, value, expired, offset)','getCache(key)']
    .map(name=>method(name)).join(',')+'})',ctx);
  Object.assign(ctx.shark,{timers:new Map(),deepFreeze:x=>x,tickLogs:[],tickSharkRequests:[],tickCallResponses:[]});
  const hostFunction = signature => runInNewContext('('+method(signature,'\r\n}')+')',ctx);
  hostFunction('function onInit(initStr)')(JSON.stringify({ts:start,ms:start*1000,cache:initial,rule:{}}));
  const tick = hostFunction('function onTick(tickData)');
  const cache = runInNewContext('({'+method('get(key)')+','+method('set(key, value, expired, offset)')+'})',ctx);
  return {cache, tick:ts=>structuredClone(tick({ts,ms:ts*1000,shark_responses:[],call_requests:[]}).cache)};
}

const midnight15 = Date.parse('2026-12-31T00:00:00+08:00')/1000;
const familyCacheRule = {family_sign:1,task_get:1,shop_exc:'玄铁石',lianhuan_do:1,jingling_shop:[523],play_do:1};
const ledger15 = () => ({signed:0,awards:{},exchanges:{},score:48,stones:0,gold:1000,toys:0,purchases:{},plays:{}});
async function cacheBusinessRound(image,start,saved,ledger,rule=familyCacheRule) {
  let now = start;
  const reads = [], writes = [], snapshots = [];
  const schedule = new RanchFamilySchedule();
  const reference = image && familyReferenceHost(image,saved.values,now);
  function advance(seconds) {
    for (let i=0;i<seconds;i++) {
      now++;
      if (reference) {
        const snapshot = reference.tick(now);
        if (snapshot) snapshots.push([now,snapshot]);
      } else schedule.tickCache();
    }
  }
  const response = (path,p) => {
    const date = Math.floor((now+28800)/86400);
    if (path === 'cgi_pasture_family') {
      if (p.act === 'index') return {family:{family_id:1,shop_lv:1,rep_lv:1,lv:1},my:{contribution:ledger.score,sign_ts:ledger.signed}};
      if (p.act === 'sign') {
        assert.equal(p.id,1); assert.ok(ledger.signed < date*86400-28800);
        ledger.signed=now;
      } else if (p.task_type === 'query') {
        return {ecode:0,task:[{...task('奖励',1),bit:ledger.awards[date]??0},{...task('精灵玩耍',ledger.plays[date]??0),bit:ledger.awards[date+'-play']??0}]};
      } else if (p.task_type === 'exchange') {
        const key = p.draw_id===1 ? date : date+'-play'; assert.ok(!ledger.awards[key]); ledger.awards[key]=1;
      } else if (p.shop_type === 'query') {
        return {ecode:0,daily_shop_draw:ledger.exchanges[date]??0,gifts:[{name:'玄铁石',num:1}],conf:[8]};
      } else if (p.shop_type === 'exchange') {
        assert.equal(p.draw_id,1); assert.ok((ledger.exchanges[date]??0)<3 && ledger.score>=8);
        ledger.exchanges[date]=(ledger.exchanges[date]??0)+1; ledger.score-=8; ledger.stones++;
      } else assert.fail(JSON.stringify(p));
      return {ecode:0,s:''};
    }
    if (p.act === 'modshop') {
      assert.equal(p.index,523);
      if ((ledger.purchases[date]??0)>=3) return {ecode:-1,direction:'今日已达限购'};
      ledger.purchases[date]=(ledger.purchases[date]??0)+1; ledger.gold-=50; ledger.toys++;
      return {ecode:0,s:'普通精灵玩具'};
    }
    if (path === 'cgi_farm_get_virtualtools') return {ecode:0,virtualtool:[{id:400,num:ledger.toys,name:'普通精灵玩具'}]};
    if (p.act === 'play') {
      assert.equal(p.toolid,1); assert.ok(ledger.toys>0,JSON.stringify(ledger)); ledger.toys--;
      ledger.plays[date]=(ledger.plays[date]??0)+1; return {ecode:0,mood:110};
    }
    if (p.act === 'a15index') return {ecode:0,l_task:15*2**19,l_task1:0,score:4,
      ...Object.fromEntries(tables.jllhconf.task.map(row=>['l_type'+row.split(',')[1],0])),l_type66:80};
    if (p.act === 'a15drawcum') return {ecode:-1,direction:'积分不足'};
    if (p.act === 'a15rank') return {ecode:-1,direction:'未上榜'};
  };
  const result = await replay(rule,{originalRun:!!reference,schedule,now:()=>now*1000,delay:advance,
    override:response,loadCache:()=>structuredClone(saved),
    saveCache:(_day,entries)=>snapshots.push([now,entries]),
    cache:reference && {get(k){reads.push([k,now]);return reference.cache.get(k)},set(k,value,period){
      assert.equal(period,'tomorrow'); writes.push([k,now]); reference.cache.set(k,value,period);
    }}});
  advance(12);
  return {calls:result.calls,channels:result.channels,waits:result.waits,snapshots,ledger,writes,reads};
}

test('三个 tomorrow 键：原宿主分键跨午夜、首写快照、恢复后的签到和商店', {skip:!process.env.SHARK_627_PLAYER_SAMPLE}, async () => {
  const image = readFileSync(process.env.SHARK_627_PLAYER_SAMPLE);
  assert.equal(createHash('sha256').update(image).digest('hex'),'3da34062e7509f5d3889ee3c6c6f81f9c08fa5ee5943a4fb5f01b916f57ce632');
  // An expired row must survive the full snapshot. It is never visible to the game.
  const saved = {day:'2026-12-30',values:{other:{value:{preserved:true},expired:midnight15-86400}}};
  const calibration = await cacheBusinessRound(image,midnight15-600,saved,ledger15());
  assert.deepEqual(calibration.writes.map(([key])=>key),['jllh','shopbuy','taskcheck']);
  for (const split of [0,1]) {
    // Put midnight two seconds after the chosen cache write without shortening any plugin delay.
    const start = midnight15-600+(midnight15-2-calibration.writes[split][1]);
    const original = await cacheBusinessRound(image,start,saved,ledger15());
    const local = await cacheBusinessRound(null,start,saved,ledger15());
    const compare = (a,b) => {
      const {writes:_reference,reads:_reads,...left} = a, {writes:_local,reads:_localReads,...right} = b;
      assert.deepEqual(left,right);
    };
    compare(original,local);
    const first = original.writes[0][1];
    assert.equal(original.writes[split][1],midnight15-2);
    assert.equal(local.snapshots[0][0],first+11);
    assert.ok(!local.snapshots.some(([at])=>at <= first+10));
    assert.deepEqual(local.snapshots.map(([at,rows])=>[at-midnight15,Object.keys(rows).sort()]),[
      [split===0 ? 9 : 0,['jllh','other','shopbuy']],
      [split===0 ? 33 : 24,['jllh','other','shopbuy','taskcheck']],
    ]);
    const final = local.snapshots.at(-1)[1];
    assert.deepEqual(final.other,saved.values.other);
    assert.deepEqual(original.writes.map(([key])=>final[key].expired),
      split===0 ? [midnight15,midnight15+86400,midnight15+86400] : [midnight15,midnight15,midnight15+86400]);
    assert.equal(JSON.parse(final.taskcheck.value).wanshua,1);
    assert.equal(local.ledger.stones,3); assert.equal(local.ledger.score,24);
    assert.equal(local.ledger.gold,850); assert.equal(local.ledger.toys,2);
    // Reconstruct only from the most recent delivered snapshot at each cutoff.
    for (const [at,entries] of [[first+10,saved.values],...local.snapshots]) {
      const snapshot = {day:'2026-12-31',values:entries};
      const host = familyReferenceHost(image,entries,at);
      for (const key of ['jllh','shopbuy','taskcheck']) {
        assert.equal(host.cache.get(key),entries[key]?.expired>at ? entries[key].value : undefined);
      }
      const noon = midnight15+12*3600;
      const before = structuredClone(local.ledger);
      const reference = await cacheBusinessRound(image,noon,snapshot,structuredClone(before));
      const restored = await cacheBusinessRound(null,noon,snapshot,before);
      compare(reference,restored);
      assert.equal(restored.ledger.stones,6); assert.equal(restored.ledger.score,0);
      assert.equal(restored.calls.filter(([,p])=>p.act==='sign').length,1);
      assert.equal(restored.calls.filter(([,p])=>p.shop_type==='exchange').length,3);
      assert.equal(restored.calls.filter(([,p])=>p.task_type==='exchange' && p.draw_id===1).length,1);
      assert.equal(restored.ledger.gold,split===0 ? 800 : 700);
      assert.equal(restored.ledger.toys,split===0 ? 3 : 5);
    }
  }
});

test('三个 tomorrow 键：工作器正常执行、SQLite 旧串迁移和重开恢复', async t => {
  const folder = mkdtempSync(join(tmpdir(),'family15-cache-'));
  let db = openDb(folder);
  t.after(()=>{db.close();rmSync(folder,{recursive:true,force:true})});
  const account = upsertAccount('15001','离线家族');
  const section = 'sharkRanchFamilyDaily';
  const load = () => loadOptions(account.id,section,{day:'',values:{}});
  const start = Date.parse('2026-12-30T14:00:00+08:00');
  const legacy = {day:'2026-12-30',values:{
    taskcheck:JSON.stringify({shengji:0,xunlian:0,wanshua:14,tisheng:0,guantou:0,peixun:0}),
    shopbuy:JSON.stringify({523:0,524:1}),
    jllh:JSON.stringify({1:1,2:1,3:1,4:1,r2:0,r4:0}),
  }};
  saveOptions(account.id,section,legacy);
  t.mock.timers.enable({apis:['setInterval']});
  let signed = 0, bought = 0, played = 0;
  const mock = replies();
  function reply(path,p) {
    if (path==='cgi_pasture_family' && p.act==='index') {
      return {family:{family_id:1,shop_lv:1,rep_lv:1,lv:1},my:{contribution:0,sign_ts:signed}};
    }
    if (p.act==='sign') {signed=start/1000; return {ecode:0};}
    if (p.task_type==='query') return {ecode:0,task:[task('精灵玩耍',played)]};
    if (p.act==='modshop') {
      assert.equal(p.index,523);
      if (bought===3) return {ecode:-1,direction:'今日已达限购'};
      bought++;
    }
    if (p.act==='play') played++;
    return mock(path,p);
  }
  const rule={family_sign:1,play_do:1,jingling_shop:[523,524]};
  const first=newdayWorker(t,rule,start,reply,account.id);
  await first.worker.checkRanchFamily();
  assert.equal(first.reports[0].ok,true);
  assert.equal(played,1); assert.equal(bought,3);
  assert.equal(first.calls.filter(([, ,p])=>p.act==='sign').length,1);
  first.clocks.pasture+=10000;
  t.mock.timers.tick(10000);
  assert.deepEqual(load(),legacy);
  first.clocks.pasture+=1000;
  t.mock.timers.tick(1000);
  const emitted=load();
  assert.equal(JSON.parse(emitted.values.taskcheck.value).wanshua,15);
  assert.equal(emitted.values.shopbuy.value,legacy.values.shopbuy);
  assert.equal(emitted.values.jllh.value,legacy.values.jllh);
  for (const entry of Object.values(emitted.values)) assert.equal(entry.expired,midnight15);
  db.close(); db=openDb(folder);
  assert.deepEqual(load(),emitted);
  const restored=newdayWorker(t,rule,start+12000,reply,account.id);
  await restored.worker.checkRanchFamily();
  assert.deepEqual(restored.calls.filter(([, ,p])=>p.act==='modshop').map(([, ,p])=>p.index),[523]);
  assert.ok(!restored.calls.some(([, ,p])=>p.act==='sign' || p.act==='play'));
  assert.equal(bought,3); assert.equal(played,1);
  assert.deepEqual(load(),emitted);
});

test('三个 tomorrow 键：同值再写也输出，换实例时舍弃未输出的改动', async t => {
  t.mock.timers.enable({apis:['setInterval']});
  let now=midnight15-3600;
  let saved={day:'',values:{}};
  const output=[], mock=replies();
  const env={
    now:()=>now*1000,qq:'42',animals:{},tools:{},log(){},delay:async()=>{},
    party:{start:0,end:3e9}, loadCache:()=>saved,
    saveCache(day,values){saved={day,values};output.push(structuredClone(values));},
    cgi:{callShark:(_,path,p)=>({data:structuredClone(mock(path,p))})},
  };
  const rule={lianhuan_do:1,jingling_shop:[523]};
  const schedule=new RanchFamilySchedule();
  const pulse=seconds=>{now+=seconds;t.mock.timers.tick(seconds*1000)};
  await schedule.run(rule,env);
  pulse(11);
  assert.equal(output.length,1);
  assert.deepEqual(Object.keys(output[0]).sort(),['jllh','shopbuy','taskcheck']);
  await schedule.run(rule,env);
  pulse(10);assert.equal(output.length,1);
  pulse(1);assert.equal(output.length,2);
  assert.deepEqual(output[1],output[0]);
  // The package is loaded again before the third dirty snapshot is due.
  await schedule.run({...rule,play_do:1},env);
  pulse(10);
  const first = saved.values.taskcheck;
  assert.equal(JSON.parse(first.value).wanshua,0);
  const replacement = new RanchFamilySchedule();
  const preWindow = {...env,now:()=>midnight15*1000};
  await replacement.run(rule,preWindow);
  pulse(1);
  assert.equal(output.length,2);
});

test('三个 tomorrow 键：恢复后各键在截止前一秒和截止秒决定实际业务', {skip:!process.env.SHARK_627_PLAYER_SAMPLE}, async () => {
  const image=readFileSync(process.env.SHARK_627_PLAYER_SAMPLE);
  assert.equal(createHash('sha256').update(image).digest('hex'),'3da34062e7509f5d3889ee3c6c6f81f9c08fa5ee5943a4fb5f01b916f57ce632');
  for (const [key,value,rule,act,expectedAttempts] of [
    ['jllh',{1:1,2:1,3:1,4:1,r2:0,r4:0},{lianhuan_do:1},'a15drawcum',4],
    ['shopbuy',{523:1},{jingling_shop:[523]},'modshop',3],
    ['taskcheck',{wanshua:15},{play_do:1},'play',1],
  ]) {
    const saved={day:'2026-12-30',values:{[key]:{value:JSON.stringify(value),expired:midnight15}}};
    const initial=()=>({...ledger15(),toys:2});
    const warmStart=midnight15-600;
    const warm=await cacheBusinessRound(image,warmStart,saved,initial(),rule);
    const elapsed=warm.reads.find(([k])=>k===key)[1]-warmStart;
    for (const delta of [-1,0]) {
      const start=midnight15+delta-elapsed;
      const reference=await cacheBusinessRound(image,start,saved,initial(),rule);
      const local=await cacheBusinessRound(null,start,saved,initial(),rule);
      assert.equal(reference.reads.find(([k])=>k===key)[1],midnight15+delta);
      assert.deepEqual(local.calls,reference.calls);
      assert.deepEqual(local.snapshots,reference.snapshots);
      assert.deepEqual(local.ledger,reference.ledger);
      assert.equal(local.calls.filter(([,p])=>p.act===act).length,delta===0 ? expectedAttempts : 0,key);
    }
  }
});
