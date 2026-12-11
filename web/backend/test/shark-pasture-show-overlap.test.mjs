import test from 'node:test';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {readFileSync} from 'node:fs';
import {runInNewContext} from 'node:vm';
import {runSharkPlugin} from '../src/shark/engine.ts';
import {sharkPluginById} from '../src/shark/catalog.ts';
import {createPasture} from '../src/shark/pasture/runtime.js';
import {RanchFamilySchedule} from '../src/shark/ranchFamily/host.ts';

const pasture = '牧•功能[番茄]@0.0.1';
const family = '牧场家族任务与商店[朝暮夕阳]@6.5';
const qq = '42', uid = '111', itemId = 2254;
const initialTime = Date.parse('2026-12-10T20:00:00+08:00');
process.env.TZ = 'Asia/Shanghai';
const tables = JSON.parse(readFileSync(new URL('../src/shark/ranchFamily/tables.json',import.meta.url)));
function functionsFrom(file, hash, names) {
  const bytes = readFileSync(new URL('../../../_shark/'+file,import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'),hash);
  const decoded = bytes.map(b=>b^123).toString('utf8');
  const records = [...decoded.matchAll(/(?:async )?function ([A-Za-z]\w*)\([^)]*\) \{[^\x00]*?\r?\n\}/g)];
  for (const name of names) assert.equal(records.filter(m=>m[1]===name).length,1,name);
  return records.map(m=>m[0]).join('\n');
}
const showSource = functionsFrom(pasture+'/src/pasture/elfShow.jsc',
  '8ed8f1ed1ab905c18ecd00175daea718e250408bfc33d0429b9899f302caf166',['passShow']);
const familySource = functionsFrom(family+'/main.jsc',
  '7b6b4021c9badfdfb0d310734794d38ccaa09b34d3e1a445e257590a1511b6e4',
  ['familyMissionAndStore','getsponsorbox','sellsponsorbox','getdailytask','actpost']);

// All rewards and unit prices below are fixture values. Each read gets a fresh snapshot.
function account(boxMission) {
  const balance = {stock:4, boxes:1, sponsor:2, finished:1, performanceRewards:0, boxRewards:0,
    activity:boxMission?17:18, missionRewards:0, milestoneRewards:0, honor:0};
  const forms=[], sales=[];
  function reply(owner, channel, path, p) {
    forms.push({owner,channel,path,form:structuredClone(p)});
    const key = path+'/'+(p.act??'');
    switch (key) {
      case 'cgi_pasture_family/index': return {ecode:0,family:{family_id:1,lv:1,rep_lv:1,shop_lv:1},my:{contribution:1,sign_ts:0}};
      case 'cgi_pasture_family/task': return {ecode:0,task:[]};
      case 'cgi_farm_get_virtualtools/': return {ecode:0,virtualtool:[]};
      case 'cgi_pasture_sprite_garden/index': return {ecode:0,level:1,spriteData:[]};
      case 'cgi_pasture_sprite_garden/rep': return {ecode:0,repSpriteData:[]};
      case 'cgi_pasture_performe/':
      case 'cgi_pasture_performe/index':
        assert.equal(p.fuin,qq);
        return {ecode:0,spriteData:[],spriteDataId:[],free_tili:0,cellNum:1};
      case 'cgi_pasture_multiperforme/performanceSchedule':
        assert.equal(p.uIdx,uid);
        return {ecode:0,spriteData:balance.finished?[{opt_id:7,stageUin:qq,performeTime:1,performeTotalTime:10}]:[]};
      case 'cgi_pasture_performe/performingFinishForTools':
        assert.deepEqual(p,{act:'performingFinishForTools',stageId:1,Id:2,spId:7,uIdx:uid,fuin:qq});
        assert.equal(balance.finished,1);
        balance.finished--; balance.performanceRewards++;
        return {ecode:0,itemTip:'模拟表演奖励x1'};
      case 'cgi_pasture_multiperforme/sponorShip':
        if (p.Id===1) return {ecode:0,sponorShipData:balance.sponsor?[{stageId:1,time:1,uin:'99',nickName:'客人',moneyList:[{tcId:itemId,tcValue:balance.sponsor}]}]:[]};
        assert.equal(p.Id,3); assert.equal(balance.sponsor,2);
        balance.stock+=balance.sponsor; balance.sponsor=0;
        return {ecode:0,pkg:[{tcId:itemId,tcValue:1},{tcId:itemId,tcValue:1}]};
      case 'cgi_pasture_performe/wareHouse':
        if (p.Id===1) return {ecode:0,wareHouseData:[{moneyList:[{tcId:itemId,tcValue:balance.stock},{tcId:2280,tcValue:balance.boxes}]}]};
        assert.equal(p.Id,3); assert.equal(Number(p.tooId),itemId);
        assert.ok(Number.isInteger(p.num) && p.num>0 && p.num<=balance.stock);
        sales.push([owner,balance.stock,p.num,balance.stock-p.num]);
        balance.stock-=p.num; balance.honor+=3*p.num;
        return {ecode:0,hornor:3*p.num};
      case 'cgi_pasture_multiperforme/dailyMission':
        if (!Object.hasOwn(p,'missionId')) {
          const missionList=Array.from({length:5},(_,i)=>({id:81+i,count:0,state:0}));
          Object.assign(missionList[boxMission?4:0],{count:boxMission?balance.boxRewards:1,state:balance.missionRewards});
          return {ecode:0,activityNum:balance.activity,activityLimit:balance.milestoneRewards,missionList};
        }
        assert.equal(p.missionId,boxMission?85:81); assert.equal(balance.missionRewards,0);
        if (boxMission) assert.equal(balance.boxRewards,1);
        balance.missionRewards++; balance.activity+=boxMission?3:2;
        return {ecode:0,pkg:[{name:'模拟任务奖励',num:1}]};
      case 'exchange/2181002':
        assert.equal(channel,'nc'); assert.equal(p.id,2); assert.equal(balance.boxes,1);
        balance.boxes--; balance.boxRewards++; return {ecode:0};
      case 'exchange/2179002':
        assert.equal(channel,'nc'); assert.equal(p.id,1); assert.equal(balance.activity,20); assert.equal(balance.milestoneRewards,0);
        balance.milestoneRewards++; return {ecode:0,pkg:[{name:'模拟活跃奖励',num:1}]};
      default: assert.fail('未建模的请求 '+key);
    }
  }
  return {balance,forms,sales, send(owner,channel,path,data){
    return reply(owner,channel,path,structuredClone(data));
  }};
}
async function replay(order, mode, original, boxMission=false) {
  const model=account(boxMission), checkpoints=[];
  let ms=initialTime;
  const clock=()=>ms, timestamp=()=>ms/1000;
  const call=owner=>async(channel,path,data)=>({ok:true,data:model.send(owner,channel,path,data)});
  const sendOriginal=(owner,url,data)=>{const [,channel,path]=/^\{!(mc|nc)\}(.+)$/.exec(url);return model.send(owner,channel,path,data);};
  const rules14={...sharkPluginById(pasture).defaultRule,enable_show:true,pf_secret_box:true,pf_sell:String(itemId),pf_sell_keep:2};
  const rules15={...sharkPluginById(family).defaultRule,sponsorbox_get:mode,dailygift_get:1};
  const delay=async()=>{}, log=()=>{};
  const show = createPasture({uid,uin:qq,timestamp,wallNow:clock,delay,log,call:call(14)});
  const schedule = new RanchFamilySchedule();
  const originalShow=runInNewContext(showSource+'\npassShow',{
    player:{uid,uin:qq,rule:rules14},P:'表演场',MC:'{!mc}',PERFORME_MAX:3,idList:v=>String(v||'').split(/\D+/).filter(Boolean).map(Number),
    timestamp,delay,slog:log,bizUtils:{actpost:(_s,_label,url,data)=>sendOriginal(14,url,data)}});
  const originalFamily=runInNewContext(familySource+'\nfamilyMissionAndStore',{
    ...tables,player:{uin:qq,platform:14,version:1,rule:rules15},time:{getString:clock,getTime:timestamp},
    mysprite:[],mytool:{},sleep:[],cache:new Map(),animaldata:{},vtooldata:{},MC_ShsgModule:{},jlqy_expire_time:'',
    logger:{log,error:assert.fail},utils:{isActivityInPogress:()=>false},delay,request:({url,data})=>sendOriginal(15,url,data)});
  for (let cycle=0;cycle<2;cycle++) {
    for (const owner of order) {
      if (original) {
        if (owner===14) await originalShow({}); else await originalFamily();
      } else {
        const result=owner===14
          ? await runSharkPlugin(pasture,rules14,{runPasture:r=>show(r,()=>true)})
          : await runSharkPlugin(family,rules15,{runRanchFamily:r=>schedule.run(r,{now:clock,qq,animals:{},tools:{},delay,log,cgi:{callShark:call(15)}})});
        assert.equal(result.ok,true,result.summary);
      }
      checkpoints.push(structuredClone(model.balance));
    }
    ms+=3600_000;
  }
  return {forms:model.forms,sales:model.sales,checkpoints};
}

for (const order of [[14,15],[15,14]]) {
  test('P30 · 礼盒回包推进每日任务 '+order.join('→'),async()=>{
    const original=await replay(order,2,true,true);
    const local=await replay(order,2,false,true);
    assert.deepEqual(local,original);
    const afterPair=local.checkpoints[1];
    const claimed=order[0]===14?1:0;
    assert.deepEqual([afterPair.boxRewards,afterPair.missionRewards,afterPair.milestoneRewards],[1,claimed,claimed]);
    assert.deepEqual([local.checkpoints[3].activity,local.checkpoints[3].missionRewards,local.checkpoints[3].milestoneRewards],[20,1,1]);
    assert.equal(local.forms.filter(f=>f.form.missionId===85).length,1);
  });
}
for (const mode of [1,2]) for (const order of [[14,15],[15,14]]) {
  test('P30 · 同账号表演场 '+order.join('→')+' 赞助箱模式 '+mode, async()=>{
    const original=await replay(order,mode,true), local=await replay(order,mode,false);
    assert.deepEqual(local,original);
    const showFirst=order[0]===14;
    const expectedSales=mode===2
      ? (showFirst?[[14,4,2,2],[15,4,2,2]]:[[15,6,2,4],[14,4,2,2]])
      : (showFirst?[[14,4,2,2],[14,4,2,2]]:[[14,6,4,2]]);
    assert.deepEqual(local.sales,expectedSales);
    assert.deepEqual(local.checkpoints[3],{stock:2,boxes:0,sponsor:0,finished:0,performanceRewards:1,boxRewards:1,
      activity:20,missionRewards:1,milestoneRewards:1,honor:12});
    assert.equal(local.checkpoints[1].stock,mode===1 && showFirst?4:2);
    const first=local.checkpoints[0];
    assert.deepEqual([first.performanceRewards,first.boxRewards,first.missionRewards,first.milestoneRewards],
      showFirst?[1,1,0,0]:[0,0,1,1]);
    const submissions=local.forms.filter(f=>f.form.act==='wareHouse' && f.form.Id===3);
    for(const {owner,channel,path,form} of submissions) {
      assert.equal(channel,'mc');
      assert.equal(path,'cgi_pasture_performe');
      assert.equal(form.tooId,owner===14?itemId:String(itemId));
    }
    if (mode===2) {
      assert.equal(submissions.length,2);
      const encoded=submissions.map(({form})=>new URLSearchParams(form).toString());
      assert.equal(encoded[0],encoded[1]);
    }
  });
}
