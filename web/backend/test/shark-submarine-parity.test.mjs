import assert from 'node:assert/strict';
import test from 'node:test';
import { readFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { runInNewContext } from 'node:vm';
import { runSharkSubmarine, fetchSubmarineSnapshot, runSubmarineSkillOp, SHIPS, AREAS, ITEM_OBJ, SHOP_GOODS, AUTO_GOODS, ORDER_UNLOCK_COIN } from '../src/workers/modules/submarineAuto.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';

process.env.TZ = 'Asia/Shanghai';
const root = new URL('../../../_shark/潜艇自动化[柠檬]@1.0.8/', import.meta.url);
const bytes = readFileSync(new URL('plugin.jsc', root));
assert.equal(createHash('sha256').update(bytes).digest('hex'), 'a6a4ab1d5f1ea16ccf0ff46360e6728cd2a79c9b08d041d8bd0df5225bc1c416');
const decoded = bytes.map(b => b ^ 123);
function source(offset) {
  const end = decoded.indexOf('\r\n}', offset);
  assert.ok(end > offset);
  return decoded.subarray(offset, end + 3).toString();
}
const plain = value => JSON.parse(JSON.stringify(value));
const home = 2110001, shop = 2110010, buy = 2110012, orders = 2110008, fleet = 2110009;
const now = 432000;
const ship = (index, extra = {}) => ({ index, level: 1, high: 9, exp: 0, stamp: 0, status: 0, extra: 0, skill: [0,0,0], ...extra });
const base = { level: 1, coin: 500, oil: 100, unlockArea: 1, order: [], skill: [], vSubmarine: [ship(1)] };
const full = (v = {}) => ({ ...base, ...v });
const main = { act: home, uin: 'owner' };
const q = (act, cmd, params = {}) => ({ act, ...(cmd && {cmd}), ...params });
const go = (index, areaid) => q(fleet, 'go', { index, areaid });
const goRule = { shipIdArr: [1,2], autoSelectArea: 1 };
const p = sharkPluginById('潜艇自动化[柠檬]@1.0.8');

test('配置页23项、manifest默认值、15艘船、10个海域、58项商店数据与原包逐项相符', () => {
  const build = runInNewContext('(' + source(13434) + ')');
  for (const [key, actual] of Object.entries({ ships: SHIPS, areas: AREAS, itemObj: ITEM_OBJ, autoGoods: AUTO_GOODS, orderUnlockCoin: ORDER_UNLOCK_COIN, goods: SHOP_GOODS })) {
    assert.deepEqual(actual, plain(build(key)), key);
  }
  const manifest = runInNewContext('(' + readFileSync(new URL('shark.json5', root), 'utf8') + ')');
  assert.deepEqual(p.defaultRule, plain(manifest['default-rule']));
  const {fields,help,logs} = JSON.parse(readFileSync(new URL('../../../web/frontend/src/data/submarineRules.json', import.meta.url)));
  const vue = readFileSync(new URL('rule.vue',root),'utf8');
  const originalFields = JSON.parse(vue.split('const inputs = ')[1].split('];')[0] + ']');
  assert.deepEqual(fields, originalFields);
  assert.deepEqual(fields.map(f => f.key).sort(), Object.keys(p.defaultRule).sort());
  const text = runInNewContext(vue.slice(vue.indexOf('const docs ='), vue.indexOf('const selectedVersion =')) +
    '\n({help:docs.map(({t,d})=>({title:t,text:d})),logs:versionLogs.value.map(({version,date,logs})=>({version,date,notes:logs}))})',
    {ref:value=>({value})});
  assert.deepEqual({help,logs},plain(text));
});

// Both runners consume independent copies. Record calls outside the VM so a swallowed error cannot pass.
async function compare(t, rule, frames, { failed = false, diagnostic } = {}) {
  const expected = frames.map(([d]) => d);
  const calls = [], waits = [], errors = [], expectedRewards = [];
  const isRewardLog = message => message.startsWith('收获');
  let clock = now;
  function reply(path, data) {
    const idx = calls.length;
    calls.push([path, plain(data)]);
    if (idx >= frames.length) throw Error('unexpected request');
    return structuredClone({ ecode: 0, ...frames[idx][1] });
  }
  const globals = { DATA_CACHE: {}, shopTimestamp: 0, timestamp: 0, enoughMoney: 1, finish: 0,
    SUBMARINE_KEY: 'qt', warningStart() {}, warningStop() {}, shark: { rule, selfUin: 'owner',
      logger: { log(message) { if (isRewardLog(message)) expectedRewards.push(message); }, warn() {}, error: e => errors.push(String(e)) },
      delay(s) { waits.push(s); clock += s; },
      getFarmTime: () => clock, getFarmVipLevel: () => 0, getNextDayMS: () => 0, getCache() {}, setCache() {},
      reqest({ url, data }) { return reply(url.slice(5), data); }
    } };
  const round = source(56190).replace('} while (1);', '} while (false);');
  await runInNewContext([source(8109),source(13434),source(30908),source(31289),source(32256),
    'const getShopList = ' + source(31838) + ';', '(' + round + ')()'].join('\n'), globals);
  const trace = expected.map(d => [d.act === home || d.act === shop ? 'query' : 'exchange', d]);
  assert.deepEqual(calls.splice(0), trace, errors.join('\n'));
  if (diagnostic) assert.deepEqual(errors, [diagnostic]);
  else assert.equal(errors.length > 0, failed, errors.join('\n'));
  const finalWait = waits.pop();
  const expectedWaits = waits.splice(0);
  clock = now;
  t.mock.method(Date, 'now', () => clock * 1000);
  t.mock.method(globalThis,'setTimeout',(fn,ms) => { waits.push(ms / 1000); clock += ms / 1000; queueMicrotask(fn); });
  const logs = [];
  const res = await runSharkSubmarine({ qq:'owner', farm:{}, farmNowSeconds: () => clock, log(_, msg) { logs.push(msg); }, noteAction() {},
    cgi:{ callShark(channel,path,data) { assert.equal(channel,'nc'); return {data:reply(path,data)}; } } }, rule);
  assert.deepEqual(calls, trace, res.summary);
  assert.deepEqual(waits, expectedWaits);
  assert.deepEqual(logs.filter(isRewardLog), expectedRewards);
  assert.equal(res.ok, !failed, res.summary);
  assert.equal(res.actions, trace.length);
  if (diagnostic) assert.ok(logs.includes(diagnostic));
  if (Number.isFinite(finalWait)) {
    // Machine-code vector for owner, the submarine directory and T=432000000.
    assert.equal(res.nextWakeAt, Math.min(Date.now() + finalWait * 1000, now * 1000 + 24443641));
  } else if (Number.isNaN(finalWait)) {
    assert.equal(res.nextWakeAt, now * 1000 + 24443641);
  }
  return finalWait;
}

const stockOrder = {status:0, stamp:now + 120, o:[{id:1501,num:1}],addCoin:12,addExp:2};
const skill = (index,id,level) => ({ index,id,level });
const cases = [
  ...[false,'1.5',2].map(mainSwitch=>['主开关关闭 '+String(mainSwitch),{mainSwitch},[]]),
  ...['',true,'非法值','1次'].map(mainSwitch=>['主开关运行 '+String(mainSwitch),{mainSwitch},[[main,full()]]]),
  ['显式字符串艇号按原值发送零件与加点',{upgradeShipId:'1',depth:11,goodsIdArr:[1571]},[
    [main,full({vt1573:1})],[q(shop),{}],[q(2110003,null,{id:3,num:1,index:'1'}),{level:2,exp:0,extra:1}],
    [q(2110014,null,{index:'1',type:5}),{}]]],
  ['旧值字符串负一不启动自动择艇，按异常退避',{upgradeShipId:'-1',goodsIdArr:[1571]},[
    [main,full()],[q(shop),{}]],true],
  ['订单查询等待期间到期的艇留到下一轮',{oresLength:1,shipIdArr:[1]},[
    [q(orders,'index'),{order:[]}],[main,full({vSubmarine:[ship(1,{status:1,stamp:now+1})]})]]],
  ['字符串船号通过已解锁筛选，仍不能匹配数字艇号',{shipIdArr:['1'],areaIdArr:[1]},[
    [main,full({vSubmarine:[ship(1),ship(2,{status:1})]})],[q(fleet,'end',{index:2}),{stamp:now+180}]]],
  ['旧海域编号带尾缀时不派遣',{shipIdArr:[1],areaIdArr:['1号']},[[main,full()]]],
  ['字符串商品编号触发查店但不购买',{goodsIdArr:['1571']},[
    [main,full()],[q(shop),{exShop:1,exShopLimit:0}]]],
  ['自动合成和升级以完整碎片数作比较',{autoSkill:1},[
    [main,full({skill:[skill(3,3,2)],vt1552:'100枚',vt1553:'100枚',vt1554:'00100'})],
    [q(2110006,'compose',{id:4}),{}]]],
  ['商店掩码符号位已置位时按32位右移',{goodsIdArr:[1571]},[
    [main,full()],[q(shop),{exShop:2**31+2,exShopLimit:0}]]],
  ['第二段掩码包含未知货位时进入异常退避',{goodsIdArr:[1571]},[
    [main,full()],[q(shop),{exShop2:2**27,exShopLimit2:0}]],true],
  ['第一段缺售罄量时仅按第二段买货',{goodsIdArr:[1571,2471]},[
    [main,full({coin:10000})],[q(shop),{exShop:1,exShop2:2**26,exShopLimit2:0}],[q(buy,null,{id:58}),{}]]],
  ['模式三缺库存字段时按原始库存顺序比较',{...goRule,autoSelectArea:3},[
    [main,full({unlockArea:2,vt1503:8,vt1504:8,vt1505:1,vt1506:1})],[go(1,2),{stamp:now+200}]]],
  ['字符串船态不触发返航或安装',{shipIdArr:[1],areaIdArr:[1],autoInstallSkill:1},[
    [main,full({vSubmarine:[ship(1,{status:'1'})],skill:[skill(8,3,1)]})],[go(1,1),{stamp:now+200}]]],
  ['缺到期时间的艇跳过派遣',{shipIdArr:[1],areaIdArr:[1]},[
    [main,full({vSubmarine:[ship(1,{stamp:undefined})]})]]],
  ['保留金币为小数时按完整金额判断解锁',{autoUnlockShip:1,keepCoin:'100.5'},[
    [main,full({level:5,coin:200})]]],
  ['负数保留金币不额外截断',{autoUnlockShip:1,keepCoin:'-1'},[
    [main,full({level:5,coin:99})],[q(2110002),{}]]],
  ['字符串解锁模式只检查碎片',{autoUnlockArea:'2'},[
    [main,full({vt1561:10})],[q(2110013),{}]]],
  ['小数深度不能截整后升级',{upgradeShipId:1,depth:'11.5',goodsIdArr:[1571]},[
    [main,full({vt1573:1})],[q(shop),{}]], false, '探险深度填入有误, 请输入纯数字!'],
  ...['0','0次',true,undefined].map(ecode=>['交单回执停止 · '+String(ecode),{oresLength:1},[
    [q(orders,'index'),{vt1501:2,order:[stockOrder,stockOrder]}],
    [q(orders,'draw',{id:1}),{ecode,vt1501:1,direction:'未确认'}]],true]),
  ...[false,'',null].map(ecode=>['交单回执继续 · '+JSON.stringify(ecode),{oresLength:1},[
    [q(orders,'index'),{vt1501:2,order:[stockOrder,stockOrder]}],
    [q(orders,'draw',{id:1}),{ecode,vt1501:1}],[q(orders,'draw',{id:2}),{}],[main,full()]]]),
  ...[
    ['缺订单列表',{}],['空值订单列表',{order:null}],['列表含空订单',{order:[null]}],
    ['缺材料清单',{order:[{status:0}]}],['材料清单不是数组',{order:[{status:0,o:{}}]}],
    ['材料不足后还有空材料',{vt1501:0,order:[{status:0,o:[{id:1501,num:1},null]}]}],
  ].map(([name,reply])=>['订单结构异常 · '+name,{oresLength:1},[[q(orders,'index'),reply]],true]),
  ['订单结构异常保留前一笔已交订单',{oresLength:1},[
    [q(orders,'index'),{vt1501:1,order:[stockOrder,{status:0,o:null}]}],[q(orders,'draw',{id:1}),{}]],true],
  ['合法空材料清单可提交，已完成订单跳过材料读取',{oresLength:1},[
    [q(orders,'index'),{order:[{status:1},{status:0,o:[]}]}],[q(orders,'draw',{id:2}),{}],[main,full()]]],
  ...[
    ['金币经验矿石恰好达标',{}, {addCoin:10,addExp:2},1,'draw'],
    ['少一个矿石',{}, {},0,'ref'],
    ['两种数量都是字符串时按原表达式比较',{}, {o:[{id:1501,num:'2'}]},'10','ref'],
    ['只有库存为字符串时按数值比较',{}, {o:[{id:1501,num:2}]},'10','draw'],
    ['小数金币门槛', {orderMinCoin:12.5},{addCoin:12},1,'ref'],
    ['小数经验恰好达标', {orderMinExp:2.5},{addExp:'2.5'},1,'draw'],
    ['经验字段缺失',{}, {addExp:undefined},1,'draw'],
    ['矿石种数不够',{orderMinOre:2},{},1,'ref'],
    ['旧订单模式字符串2不启用奖励门槛',{oresLength:'2'},{addCoin:0},1,'draw'],
    ['旧运行模式字符串1使用已保存订单规则',{runMode:'1'},{addCoin:0},1,'ref'],
  ].map(([name,rule,order,stock,cmd])=>['订单 · '+name,{oresLength:2,orderMinCoin:10,orderMinExp:2,orderMinOre:1,...rule},[
    [q(orders,'index'),{vt1501:stock,order:[{...stockOrder,...order}]}],[q(orders,cmd,{id:1}),{}],[main,full()]]]),
  ['默认不返航，不结算', {}, [[main,full({vSubmarine:[ship(1,{status:2})]})]]],
  ['自动派遣按基础深度，空闲1号兜底', {runMode:1}, [
    [q(orders,'index'), {order:[]}], [main,full({coin:0,order:[stockOrder],vSubmarine:[ship(1,{high:5})]})],
    [q(shop),{}], [go(1,1),{stamp:now+300}]]],
  ['门槛交单、刷新和跳过已完成', {oresLength:2,orderMinCoin:10,orderMinExp:2,orderMinOre:1}, [
    [q(orders,'index'), {vt1501:1,order:[stockOrder,{...stockOrder,addCoin:1},{...stockOrder,status:1}]}],
    [q(orders,'draw',{id:1}),{vt1501:1}],[q(orders,'ref',{id:2}),{}],[main,full()]]],
  ['返航和结算逆序、派遣正序、到时唤醒',goRule,[
    [main,full({vSubmarine:[ship(1,{status:2}),ship(2),ship(3,{status:1})]})],
    [q(fleet,'end',{index:3}),{stamp:now+90}],[q(fleet,'draw',{index:1}),{pkg:[]}],
    [go(1,1),{stamp:now+220}],[go(2,1),{stamp:now+250}]]],
  ['最高可达海域',goRule,[[main,full({unlockArea:2})],[go(1,2),{stamp:now+500}]]],
  ['挖全矿石要求最大深度',{...goRule,autoSelectArea:2},[[main,full({unlockArea:2})],[go(1,1),{stamp:now+500}]]],
  ['先补库存最少的矿石',{...goRule,autoSelectArea:3},[[main,full({unlockArea:2,vt1501:0,vt1502:0,vt1503:20,vt1504:20,vt1505:30,vt1506:30})],[go(1,1),{stamp:now+500}]]],
  ['手动深度含技能、节油、指定海域',{autoSelectShip:1,minShipDepth:13,areaIdArr:[2]},[
    [main,full({oil:39,unlockArea:2,vSubmarine:[ship(1,{skill:[7,8,0]})],skill:[skill(7,3,2),skill(8,4,2)]})],[go(1,2),{stamp:now+200}]]],
  ['已选艇未到期仅安排唤醒',goRule,[[main,full({vSubmarine:[ship(1,{status:2,stamp:now+32})]})]]],
  ['探险技能编号为字符串时未达到自动选艇深度',{autoSelectShip:1,minShipDepth:13,areaIdArr:[1]},[
    [main,full({vSubmarine:[ship(1,{high:13}),ship(2,{skill:[6,0,0]})],skill:[skill(6,'3',2)]})],
    [go(1,1),{stamp:now+200}]]],
  ['节能技能编号为字符串时不抵扣油耗',{shipIdArr:[1],areaIdArr:[1]},[
    [main,full({oil:39,vSubmarine:[ship(1,{skill:[6,0,0]})],skill:[skill(6,'4',2)]})]]],
  ['升级按种类键查找已拥有的字符串技能编号',{autoSkill:1},[
    [main,full({skill:[skill(6,'3',2)],vt1553:100})],[q(2110006,'levelup',{skillindex:6}),{}]]],
  ['带前导零的种类键独立，仍能合成标准种类',{autoSkill:1},[
    [main,full({skill:[skill(6,'03',2)],vt1553:100})],[q(2110006,'compose',{id:3}),{}]]],
  ['派遣深度门槛累加两个探险技能',{autoSelectShip:1,minShipDepth:15,areaIdArr:[1]},[
    [main,full({vSubmarine:[ship(1,{skill:[9,8,0]})],skill:[skill(9,3,2),skill(8,3,1)]})],
    [go(1,1),{stamp:now+200}]]],
  ['订单截止为数字字符串时参与唤醒计算',{},[[main,full({order:[{...stockOrder,stamp:String(now+450)}]})]]],
  ['订单截止显式为空时使用原包最短休眠',{},[[main,full({order:[{...stockOrder,stamp:null}]})]]],
  ['返航回执字符串截止早于订单',{shipIdArr:[1]},[
    [main,full({vSubmarine:[ship(1,{status:1})],order:[stockOrder]})],[q(fleet,'end',{index:1}),{stamp:String(now+80)}]]],
  ['派遣回执字符串截止早于订单',goRule,[
    [main,full({order:[stockOrder]})],[go(1,1),{stamp:String(now+75)}]]],
  ['消耗晶块、卸低级技能并按3/4/2装入',{autoInstallSkill:1,autoResetShip:1},[
    [main,full({vt2471:1,skill:[skill(8,3,2),skill(2,3,1),skill(9,4,1),skill(10,2,1)],vSubmarine:[ship(1,{jg:6,skill:[2,0,0]})]})],
    [q(2110015,null,{index:1}),{}],[q(2110005,'down',{index:1,bit:1,skillindex:2}),{}],
    ...[8,9,10].map((skillindex,i)=>[q(2110005,'up',{index:1,bit:i+1,skillindex}),{}])]],
  ['合成与升级同级取较小序号',{autoSkill:1},[
    [main,full({skill:[skill(5,2,2),skill(3,2,2),skill(9,3,10)],vt1551:100})],
    [q(2110006,'compose',{id:1}),{vt1552:100}],[q(2110006,'levelup',{skillindex:3}),{}]]],
  ['文本槽位保留占用，按文本比较技能等级并发送原始序号',{autoInstallSkill:1},[
    [main,full({skill:[skill('006',3,'9'),skill('007',3,'10')],vSubmarine:[ship('01',{skill:['000',0,0]})]})],
    [q(2110005,'up',{index:'01',bit:2,skillindex:'006'}),{}]]],
  ['同级技能的文本序号按文本比较',{autoSkill:1},[
    [main,full({skill:[skill('2',2,3),skill('10',2,3)],vt1552:150})],
    [q(2110006,'levelup',{skillindex:'10'}),{}]]],
  ['文本艇号与同类型选择严格匹配',{shipIdArr:['01'],areaIdArr:[1]},[
    [main,full({vSubmarine:[ship('01')]})],[go('01',1),{stamp:now+200}]]],
  ['数字选择不能匹配回包中的文本艇号',{shipIdArr:[1],areaIdArr:[1]},[
    [main,full({vSubmarine:[ship('01')]})]]],
  ['解锁船、订单，保留金币边界',{autoUnlockShip:1,autoUnlockOrder:1,keepCoin:100},[
    [main,full({order:[stockOrder],level:5,coin:1200})],[q(2110002),{}],[q(orders,'unlock'),{}]]],
  ['所有船达最低深度且地图碎片满十',{autoUnlockArea:1},[[main,full({vt1561:10})],[q(2110013),{}]]],
  ['所有船深度不够挖全矿石',{autoUnlockArea:2},[[main,full({vt1561:10})]]],
  ['付费库存扣除保留、刷新和低油换桶',{oilSwitch:[2],keepPaidWrench:2},[
    [main,full({vt1580:4,vOil:[0,0,0,0,0]})],[q(2110007,'draw',{id:1}),{add:3}],[q(2110007,'ref'),{}],[q(2110007,'draw',{id:2}),{add:60}]]],
  ['半日商店购买后使用零件和深度加点',{goodsIdArr:[1571],upgradeShipId:1,depth:11},[
    [main,full()], [q(shop),{exShop:3,exShopLimit:2,exShop2:0,exShopLimit2:0}], [q(buy,null,{id:1}),{vt1573:1}],
    [q(2110003,null,{id:3,num:1,index:1}),{level:2,exp:0,extra:2}],
    [q(2110014,null,{index:1,type:5}),{}],[q(2110014,null,{index:1,type:5}),{}]]],
  ['自动模式优先买固定商品，再买其他商品',{runMode:1,goodsIdArr:[2471]},[
    [q(orders,'index'),{order:[]}],[main,full({vSubmarine:[],coin:3000,order:[stockOrder]})],
    [q(shop),{exShop:515,exShopLimit:0,exShop2:2**26,exShopLimit2:0}],
    ...[10,1,2,58].map(id=>[q(buy,null,{id}),{}])]],
  ['自动升级1至5号按深度、经验、编号选择',{goodsIdArr:[1571],upgradeShipId:-1},[
    [main,full({vSubmarine:[ship(1),ship(2)],vt1573:1})],[q(shop),{}],
    [q(2110003,null,{id:3,num:1,index:2}),{level:2,exp:0,extra:0}]]],
  ['同深度比较文本经验时沿用原顺序',{goodsIdArr:[1571],upgradeShipId:-1},[
    [main,full({vSubmarine:[ship(1,{exp:'9'}),ship(2,{exp:'10'})],vt1571:10})],[q(shop),{}],
    [q(2110003,null,{id:1,num:9,index:1}),{level:2,exp:0,extra:0}]]],
  ...[3,'3'].map(level => [
    '升级满级条件保留船等级类型 ' + JSON.stringify(level),{goodsIdArr:[1571],upgradeShipId:1,depth:15},[
      [main,full({vSubmarine:[ship(1,{level})],vt1574:2})],[q(shop),{}],
      ...(level === 3 ? [[q(2110003,null,{id:4,num:1,index:1}),{level:4,exp:0,extra:0}]] : []),
    ],
  ]),
  ['零件库存带单位时判定不足',{goodsIdArr:[1571],upgradeShipId:1,depth:11},[
    [main,full({vt1571:'10份'})],[q(shop),{}]]],
  ['自动升级6号起排除含技能深度118的潜艇',{goodsIdArr:[1571],upgradeShipId:-1},[
    [main,full({vSubmarine:[1,2,3,4,5,6,7].map(i=>ship(i,{high:i===6?118:113})),vt1573:1})],[q(shop),{}],
    [q(2110003,null,{id:3,num:1,index:7}),{level:2,exp:0,extra:1}],[q(2110014,null,{index:7,type:5}),{}]]],
  ['零件升级跨过20步，深度加点跨过30步',{goodsIdArr:[1571],upgradeShipId:-1},[
    [main,full({vSubmarine:[ship(1,{exp:0,extra:32})],vt1571:100000})],[q(shop),{}],
    ...Array.from({length:21},(_,i)=>[q(2110003,null,{id:1,num:Math.min(100,(i+1)**2*10),index:1}),
      {level:i+2,exp:0,extra:32,vt1571:i===20 ? 0 : 100000}]),
    ...Array.from({length:32},()=>[q(2110014,null,{index:1,type:5}),{}])]],
  ['没有选购商品跳过升级',{upgradeShipId:1,depth:11},[[main,full({vt1573:1})]]],
  ['等级经验不变且零件耗尽，仍按回执新增点数加深度',{goodsIdArr:[1571],upgradeShipId:1,depth:11},[
    [main,full({vt1573:1})],[q(shop),{}],[q(2110003,null,{id:3,num:1,index:1}),{level:1,exp:0,extra:1,vt1573:0}],
    [q(2110014,null,{index:1,type:5}),{}]]],
  ['等级经验不变但换了零件库存，下一次使用两份中级零件',{goodsIdArr:[1571],upgradeShipId:1,depth:11},[
    [main,full({vt1573:1})],[q(shop),{}],[q(2110003,null,{id:3,num:1,index:1}),{level:1,exp:0,extra:0,vt1572:2}],
    [q(2110003,null,{id:2,num:2,index:1}),{level:2,exp:0,extra:0}]]],
  ['成功回执仍有同一份零件，重试遇明确拒绝后退避',{goodsIdArr:[1571],upgradeShipId:1,depth:11},[
    [main,full({vt1573:1})],[q(shop),{}],[q(2110003,null,{id:3,num:1,index:1}),{level:1,exp:0,extra:0,vt1573:1}],
    [q(2110003,null,{id:3,num:1,index:1}),{ecode:1,direction:'零件不足'}]],true],
  ['升级成功缺剩余点数，不沿用首页旧点数',{goodsIdArr:[1571],upgradeShipId:1,depth:12},[
    [main,full({vt1573:1,vSubmarine:[ship(1,{extra:1})]})],[q(shop),{}],
    [q(2110003,null,{id:3,num:1,index:1}),{level:2,exp:0}]]],
  ...[{exp:0,extra:1},{level:1,extra:1}].map(partial => [
    '升级回执只含' + Object.keys(partial).join('与') + '，保留本次加点',
    {goodsIdArr:[1571],upgradeShipId:1,depth:11},[
      [main,full({vt1573:1})],[q(shop),{}],[q(2110003,null,{id:3,num:1,index:1}),{...partial,vt1573:1}],
      [q(2110014,null,{index:1,type:5}),{}]]]),
  ['派遣失败当轮停止',{...goRule},[[main,full({unlockArea:2})],[go(1,2),{ecode:1,direction:'繁忙'}]],true],
];
for (const [name,rule,frames,failed,diagnostic] of cases) test(name,t=>compare(t,rule,frames,{failed,diagnostic}));

test('两艘艇逐笔记录返航奖励，缺矿选区使用最后一笔领奖回包库存', async t => {
  await compare(t, {...goRule, autoSelectArea: 3}, [
    [main, full({unlockArea: 2, vSubmarine: [ship(1, {status: 2}), ship(2, {status: 2})]})],
    [q(fleet, 'draw', {index: 2}), {pkg: [{id: 1575, num: 1}], vt1501: 99, vt1502: 99, vt1503: 20,
      vt1504: 20, vt1505: 0, vt1506: 0}],
    [q(fleet, 'draw', {index: 1}), {pkg: [{id: 1501, num: 40}, {id: 1502, num: 40}], vt1501: 1, vt1502: 1,
      vt1503: 20, vt1504: 20, vt1505: 30, vt1506: 30}],
    [go(1, 1), {stamp: now + 200}],
    [go(2, 1), {stamp: now + 250}],
  ]);
});

test('返航奖励回包省略清单时按空奖励结算，之后可再次派遣', async t => {
  await compare(t, {shipIdArr: [1], areaIdArr: [1]}, [
    [main, full({vSubmarine: [ship(1, {status: 2})]})],
    [q(fleet, 'draw', {index: 1}), {}],
    [go(1, 1), {stamp: now + 200}],
  ]);
});

for (const [name, pkg] of [['空值', null], ['非数组', {}], ['有效奖励后含空项', [{id: 1501, num: 1}, null]]]) {
  test('返航奖励清单' + name + '时停止派遣，30 秒后重读', async t => {
    const wait = await compare(t, {shipIdArr: [1], areaIdArr: [1]}, [
      [main, full({vSubmarine: [ship(1, {status: 2})]})],
      [q(fleet, 'draw', {index: 1}), {pkg}],
    ], {failed: true});
    assert.equal(wait, 30);
  });
}

for (const [name,rule,frames] of [
  ['订单缺截止时间时等待宿主重载',{},[[main,full({order:[{...stockOrder,stamp:undefined},stockOrder]})]]],
  ['返航回执缺截止时间时等待宿主重载',{shipIdArr:[1]},[
    [main,full({vSubmarine:[ship(1,{status:1})],order:[stockOrder]})],[q(fleet,'end',{index:1}),{}]]],
  ['派遣回执截止不可解析时等待宿主重载',goRule,[
    [main,full({order:[stockOrder]})],[go(1,1),{stamp:'缺失'}]]],
]) test(name, async t => assert.ok(Number.isNaN(await compare(t,rule,frames))));

test('交单被拒后重读，首页空订单使已完成的两船动作转入 30 秒重查', async t => {
  const rule = {oresLength: 1, shipIdArr: [2], areaIdArr: [1]};
  const oracle = source(56190).replace('} while (1);', '} while (++completed < 3);');
  const program = [source(8109), source(13434), source(30908), source(31289), source(32256),
    'const getShopList = ' + source(31838) + ';', '(' + oracle + ')()'].join('\n');
  let clock;
  function ledger() {
    clock = now;
    let round = 0, ore = 3, oil = 80, claimed = 0;
    const rows = [2, 1].map(num => ({...stockOrder, o: [{id: 1501, num}]}));
    const boats = [ship(1, {status: 1, stamp: now}), ship(2)];
    const trace = [];
    return {trace, snapshot: () => ({ore, oil, claimed, orders: rows.map(row => row.status),
      boats: boats.map(boat => boat.status)}),
    request(endpoint, data) {
      if (data.act === orders && data.cmd === 'index') round++;
      trace.push([round, clock, endpoint, plain(data)]);
      if (data.act === orders) {
        if (data.cmd === 'index') return {ecode: 0, order: structuredClone(rows), vt1501: ore};
        assert.equal(data.cmd, 'draw');
        const row = rows[data.id - 1];
        assert.equal(row.status, 0);
        assert.ok(ore >= row.o[0].num);
        if (round === 1) return {ecode: 1, direction: '该订单暂不可提交'};
        ore -= row.o[0].num;
        row.status = 1;
        return {ecode: 0, vt1501: ore};
      }
      if (data.act === home) return {ecode: 0, ...full({oil, vt1501: ore, vSubmarine: structuredClone(boats),
        order: round === 2 ? [null] : [{stamp: clock + 100}]})};
      assert.equal(data.act, fleet);
      const boat = boats[data.index - 1];
      if (data.cmd === 'end') {
        assert.equal(boat.status, 1);
        assert.ok(boat.stamp <= clock);
        Object.assign(boat, {status: 2, stamp: clock + 5});
        return {ecode: 0, stamp: boat.stamp};
      }
      if (data.cmd === 'draw') {
        assert.equal(boat.status, 2);
        assert.ok(boat.stamp <= clock);
        Object.assign(boat, {status: 0, stamp: 0});
        claimed++;
        ore++;
        return {ecode: 0, vt1501: ore, pkg: [{id: 1501, num: 1}]};
      }
      assert.equal(data.cmd, 'go');
      assert.equal(data.areaid, 1);
      assert.equal(boat.status, 0);
      assert.ok(oil >= 40);
      oil -= 40;
      Object.assign(boat, {status: 1, stamp: clock + 300});
      return {ecode: 0, stamp: boat.stamp};
    }};
  }

  const original = ledger(), errors = [];
  await runInNewContext(program, {
    completed: 0, DATA_CACHE: {}, shopTimestamp: 0, timestamp: 0, enoughMoney: 1, finish: 0,
    warningStart() {}, warningStop() {}, shark: {rule, selfUin: 'owner', getFarmTime: () => clock,
      delay: seconds => { clock += seconds; },
      logger: {log() {}, warn() {}, error: line => errors.push(line)},
      reqest: ({url, data}) => original.request(url.slice(5), data),
    },
  });
  const wake = clock;
  assert.ok(errors.some(line => line.includes('该订单暂不可提交')));
  assert.ok(errors.some(line => line.startsWith('主循环异常:')));

  const local = ledger();
  t.mock.method(Date, 'now', () => clock * 1000);
  t.mock.method(globalThis, 'setTimeout', (fn, ms) => { clock += ms / 1000; queueMicrotask(fn); });
  const ctx = {qq: 'owner', farm: {}, farmNowSeconds: () => clock, noteAction() {}, log() {},
    cgi: {callShark(channel, endpoint, data) {
      assert.equal(channel, 'nc');
      return {data: local.request(endpoint, data)};
    }},
  };
  for (const [round, retryMs] of [[1, 10000], [2, 30000], [3, 0]]) {
    const result = await runSharkSubmarine(ctx, rule);
    assert.equal(result.ok, round === 3, result.summary);
    if (retryMs) assert.equal(result.nextWakeAt, Date.now() + retryMs);
    clock = result.nextWakeAt / 1000;
  }
  assert.deepEqual(local.trace, original.trace);
  assert.equal(clock, wake);
  assert.deepEqual(local.trace.filter(([, , , data]) => data.cmd && data.cmd !== 'index')
    .map(([round, , , data]) => [round, data.cmd, data.id ?? data.index]),
  [[1,'draw',1], [2,'draw',1], [2,'draw',2], [2,'end',1], [2,'go',2], [3,'draw',1]]);
  assert.deepEqual(local.snapshot(), original.snapshot());
  assert.deepEqual(local.snapshot(), {ore: 1, oil: 40, claimed: 1, orders: [1,1], boats: [0,1]});
});

test('只剩5经验且最小零件为10，不加失败退避，下轮从首页重读再升级', async t => {
  const rule = {goodsIdArr:[1571], upgradeShipId:1, depth:11};
  const frames = [
    [main,full({vSubmarine:[ship(1,{exp:95})],vt1571:1})],[q(shop),{}],
    [main,full({vSubmarine:[ship(1,{exp:90})],vt1571:1})],[q(shop),{}],
    [q(2110003,null,{id:1,num:1,index:1}),{level:2,exp:0,extra:0}],
  ];
  let clock = now;
  const calls = [], errors = [], waits = [];
  const reply = (path, data) => {
    const frame = frames[calls.length];
    calls.push([clock, path, plain(data)]);
    assert.deepEqual(plain(data), frame?.[0]);
    return structuredClone({ecode:0, ...frame[1]});
  };
  const delay = seconds => { waits.push(seconds); clock += seconds; };
  const round = source(56190).replace('} while (1);', '} while (++rounds < 2);');
  const globals = {rounds:0, DATA_CACHE:{}, shopTimestamp:0, timestamp:0, enoughMoney:1, finish:0,
    SUBMARINE_KEY:'qt', warningStart(){}, warningStop(){}, shark:{rule,selfUin:'owner',
      logger:{log(){},warn(){},error:msg=>errors.push(msg)}, delay, getFarmTime:()=>clock,
      getFarmVipLevel:()=>0,getNextDayMS:()=>0,getCache(){},setCache(){},
      reqest:({url,data})=>reply(url.slice(5),data)}};
  await runInNewContext([source(8109),source(13434),source(30908),source(31289),source(32256),
    'const getShopList = '+source(31838)+';', '('+round+')()'].join('\n'), globals);
  assert.equal(calls.length, frames.length);
  assert.equal(errors.length, 1);
  assert.match(errors[0], /计算使用零件数量异常/);
  const originalCalls = calls.splice(0), finalWait = waits.pop(), originalWaits = waits.splice(0);
  clock = now;
  t.mock.method(Date,'now',()=>clock*1000);
  t.mock.method(globalThis,'setTimeout',(fn,ms)=>{delay(ms/1000);queueMicrotask(fn)});
  const ctx = {qq:'owner', farm:{}, farmNowSeconds:()=>clock, log(){}, noteAction(){},
    cgi:{callShark:(_,path,data)=>({data:reply(path,data)})}};
  const first = await runSharkSubmarine(ctx,rule);
  assert.equal(first.nextWakeAt, Date.now());
  assert.equal(first.ok,false);
  assert.equal(first.actions,2);
  assert.equal(first.summary,errors[0]);
  const second = await runSharkSubmarine(ctx,rule);
  assert.equal(second.ok,true);
  assert.equal(second.actions,3);
  assert.equal(second.nextWakeAt, Date.now()+finalWait*1000);
  assert.deepEqual(calls,originalCalls);
  assert.deepEqual(waits,originalWaits);
});

// Stop at the first failing response for each distinct action/command.
const faults = new Set();
for (const [,rule,frames] of cases) {
  frames.forEach(([data], i) => {
    const key = [data.act, data.cmd].join('/');
    if (faults.has(key)) return;
    faults.add(key);
    test(`失败后停止并在10秒后重读 · ${key}`, t => compare(t, rule,
      [...frames.slice(0,i),[data,{ecode:1,direction:'模拟失败'}]], {failed:true}));
  });
}

test('商店缺钱等待，订单成功后重新尝试，下一半日恢复', async t => {
  let time = Date.parse('2031-01-01T11:58:00+08:00') / 1000;
  t.mock.method(globalThis,'setTimeout', fn => queueMicrotask(fn));
  let offer = true, income = false, coins = 0;
  const log = [];
  const ctx = {qq:'owner', farm:{}, log(){}, noteAction(){}, farmNowSeconds:()=>time, cgi:{callShark(_c,_p,d) {
    log.push(d.act);
    let reply = {};
    if (d.act === home) reply = full({coin:coins});
    if (d.act === orders && d.cmd === 'index') reply = {order:income ? [stockOrder] : [],vt1501:1};
    if (d.act === shop) reply = {exShop:offer ? 1 : 0,exShopLimit:0};
    if (d.act === buy) offer = false;
    return {data:{ecode:0,...reply}};
  }}};
  const rule = {goodsIdArr:[1571],oresLength:1};
  async function round(expected){log.length=0;assert.ok((await runSharkSubmarine(ctx,rule)).ok);assert.deepEqual(log,expected);}
  await round([orders,home,shop]);
  await round([orders,home]);
  income=true; coins=20;
  await round([orders,orders,home,shop,buy]);
  await round([orders,orders,home]);
  time+=120; income=false;
  await round([orders,home,shop]);
});

test('商店购买授权过期，停止所有后续写入；异常唤醒30秒', async t => {
  t.mock.method(globalThis,'setTimeout',fn=>queueMicrotask(fn));
  t.mock.method(Date,'now',()=>now*1000);
  let auth = 0;
  const calls = [];
  const ctx = {qq:'owner',farm:{},log(){},noteAction(){},onAuthExpired(){auth++;},cgi:{callShark(_c,_p,d){
    calls.push(d.act);
    if (d.act===buy) return {authExpired:true,message:'expired'};
    return {data:{ecode:0,...(d.act===home?full():{exShop:3,exShopLimit:0})}};
  }}};
  const result=await runSharkSubmarine(ctx,{goodsIdArr:[1571],autoUnlockOrder:1});
  assert.deepEqual(calls,[home,shop,buy]);
  assert.equal(result.authExpired,true); assert.equal(auth,1); assert.equal(result.ok,false);
  ctx.cgi.callShark=()=>{throw Error('断线');};
  const retry=await runSharkSubmarine(ctx,{});
  assert.equal(retry.ok,false); assert.equal(retry.nextWakeAt,Date.now()+30000);
});

test('补购时先遇余额不足再遇拒绝，十秒后无订单收入就跳过商店', async t => {
  const rule = {oresLength:1,goodsIdArr:[1574,1551]};
  let trace, clock, round;
  function reset() { trace=[]; clock=now; round=0; }
  function reply(data) {
    if (data.cmd === 'index') round++;
    trace.push([round,clock,plain(data)]);
    if (data.cmd === 'index') return {ecode:0,order:round % 2 === 0 ? [stockOrder] : []};
    if (data.act === home) return {ecode:0,...full({coin:round===1 ? 0 : 50,order:[{stamp:clock+60}]})};
    if (data.act === shop) return {ecode:0,exShop:2**11 + 2**12,exShopLimit:0};
    if (data.act === buy && round===2) return {ecode:1,direction:'模拟拒绝'};
    return {ecode:0};
  }
  reset();
  const oracle = source(56190).replace('} while (1);','} while (++completed < 4);');
  const scope={completed:0, DATA_CACHE:{},shopTimestamp:0,timestamp:0,enoughMoney:1,finish:0,
    warningStart(){}, warningStop(){},shark:{rule,selfUin:'owner',logger:{log(){},warn(){},error(){}},
      getFarmTime:()=>clock,delay:s=>{clock+=s;},reqest:({data})=>reply(data)}};
  await runInNewContext([source(8109),source(13434),source(30908),source(31289),source(32256),
    'const getShopList = '+source(31838)+';', '('+oracle+')()'].join('\n'),scope);
  const expected=trace, wake=clock;
  assert.deepEqual(expected.filter(([, ,data])=>data.act===shop).map(r=>r[0]),[1,2,4]);
  assert.deepEqual(expected.filter(([, ,data])=>data.act===buy).map(r=>[r[0],r[2].id]),[[2,13],[4,13]]);
  reset();
  t.mock.method(Date,'now',()=>clock*1000);
  t.mock.method(globalThis,'setTimeout',(fn,ms)=>{clock+=ms/1000;queueMicrotask(fn);});
  const ctx={qq:'owner',farm:{},farmNowSeconds:()=>clock,log(){},noteAction(){},
    cgi:{callShark:(_domain,_path,data)=>({data:reply(data)})}};
  for (let i=1;i<=4;i++) {
    const result=await runSharkSubmarine(ctx,rule);
    assert.equal(result.ok,i!==2,result.summary);
    clock=result.nextWakeAt/1000;
  }
  assert.deepEqual(trace,expected);
  assert.equal(clock,wake);
});

test('首页查询回执逐项核对库存是否可见、错误提示与日志',async () => {
  for (const ecode of [0,'0',1,true,undefined,false,'',null]) {
    const data = {...full({skill:[skill(3,2,1)],vt1552:100}),ecode,direction:'模拟查询回执'};
    const logs = [], localLogs = [];
    const original = runInNewContext('('+source(112794)+')',{
      initData:runInNewContext('('+source(13434)+')'),
      shark:{reqest:()=>data,getFarmTime:()=>now,getFarmVipLevel:()=>0,logger:{error:text=>logs.push(text)}}});
    let panel;
    await original((base,_columns,_ships,_shipColumns,extra)=>{panel={tip:base[0].tips,extra}});
    const snap = await fetchSubmarineSnapshot({qq:'owner',cgi:{callShark:()=>({data})},log:(_,text)=>localLogs.push(text)});
    assert.equal(snap.ok,Boolean(panel.extra),String(ecode));
    assert.equal(snap.message,panel.tip);
    assert.deepEqual(localLogs,logs);
    assert.equal(snap.rows.some(row=>row.id==='skill-3'),Boolean(panel.extra));
    if (!panel.extra) assert.deepEqual([snap.rows,snap.metrics],[[],[]]);
  }
});

test('安装选择表按原面板展示艇名、工作状态和槽位顺序',async () => {
  const data = {ecode:0,...full({skill:[skill(9,3,2),skill(4,1,0)],
    vSubmarine:[ship(1,{status:1,skill:[9,0,4]}),ship(2,{status:2,skill:[0,88,9]}),ship(3,{skill:[]})]})};
  const initData = runInNewContext('('+source(13434)+')');
  const panel = runInNewContext('('+source(112794)+')',{initData,
    shark:{reqest:()=>data,getFarmTime:()=>now,getFarmVipLevel:()=>0,selfUin:'owner'}});
  let original;
  await panel((a,b,c,d,extra)=>{original=plain(extra.subs)});
  const snap = await fetchSubmarineSnapshot({qq:'owner',cgi:{callShark:()=>({data})}});
  assert.deepEqual(snap.rows.filter(row=>row.id.startsWith('sub-')).map(row=>row.installLabel),
    original.map(s=>`${s.index}号[${s.name}] ${s.status} (槽: ${s.slots.join(' | ')})`));
});

test('船态与剩余航行时间逐行与原包面板对跑',async () => {
  const samples = [[1,now+59.99],[2,String(now+60)],[1,now+3600],[2,now+3661],
    [1,now],[2,now-1],[2,0],[1,undefined],[0,now+60],['1',now+60]];
  const data = {ecode:0,...full({vSubmarine:samples.map(([status,stamp],i)=>ship(i+1,{status,stamp,areaid:2}))})};
  const panel = runInNewContext('('+source(112794)+')',{
    initData:runInNewContext('('+source(13434)+')'),
    shark:{reqest:()=>data,getFarmTime:()=>now,getFarmVipLevel:()=>0,selfUin:'owner'}});
  let expected;
  await panel((_base,_columns,ships)=>{expected=plain(ships).map(s=>s.status+' · '+s.remain)});
  const result = await fetchSubmarineSnapshot({qq:'owner',farmNowSeconds:()=>now,cgi:{callShark:()=>({data})}});
  assert.deepEqual(result.rows.filter(row=>row.id.startsWith('sub-')).map(row=>row.status),expected);
});

test('面板深度以最后一个探险槽为准，未装备时读船体回执',async () => {
  const slots = [[9,8,0],[8,9,0],[9,7,0],[6,0,0],[5,0,0],[]];
  const data = {ecode:0,...full({skill:[skill(9,3,2),skill(8,3,1),skill(7,3,0),skill(6,'3',4),skill(5,4,1)],
    vSubmarine:slots.map((skill,i)=>ship(i+1,{skill,save:7}))})};
  const panel = runInNewContext('('+source(112794)+')',{
    initData:runInNewContext('('+source(13434)+')'),shark:{reqest:()=>data,getFarmTime:()=>now,getFarmVipLevel:()=>0}});
  let expected;
  await panel((_base,_cols,ships)=>{expected=plain(ships).map(row=>row.info.split('|')[0])});
  assert.deepEqual(expected,['深9+2','深9+4','深9','深9+7','深9+7','深9+7']);
  const snapshot = await fetchSubmarineSnapshot({qq:'owner',cgi:{callShark:()=>({data})}});
  assert.deepEqual(snapshot.rows.filter(row=>row.id.startsWith('sub-')).map(row=>row.col1.split(' · ')[1]),expected);
});

test('面板按原技能种类拼库存键，保留库存文本并按完整数值启用按钮',async () => {
  const data={ecode:0,...full({skill:[skill(1,'3',1),skill(2,3,2),skill(3,4,10)],
    vt15503:'050',vt1553:'100枚',vt1554:120,vt1551:'00100'})};
  const panel=runInNewContext('('+source(112794)+')',{
    initData:runInNewContext('('+source(13434)+')'),shark:{reqest:()=>data,getFarmTime:()=>now,getFarmVipLevel:()=>0}});
  let original;
  await panel((_base,_columns,_ships,_shipColumns,extra)=>{original=plain(extra);});
  const {rows}=await fetchSubmarineSnapshot({qq:'owner',cgi:{callShark:()=>({data})}});
  assert.deepEqual(rows.filter(r=>r.id.startsWith('skill-')).map(r=>[r.col2,!r.action.disabled]),
    original.skillRows.map(r=>['碎片 '+r.fragText,r.canUp]));
  assert.deepEqual(rows.filter(r=>r.id.startsWith('frag-')).map(r=>[r.col1,!r.action.disabled]),
    original.fragRows.map(r=>[String(r.count),r.can]));
});

test('面板刷新、升级/合成阈值、安装槽位及授权失败', async () => {
  let expired = false;
  const actions = [];
  const ctx = { qq:'owner', farmNowSeconds:()=>now, log(){}, onAuthExpired(){expired=true;},
    cgi:{callShark(_c,path,d) {
      actions.push(d);
      if (path === 'query') return {data:{ecode:0,...full({vt1551:99,vt1552:100,skill:[skill(2,2,2),skill(1,1,10)]})}};
      return actions.length===4 ? {authExpired:true} : {data:{ecode:0}};
    }} };
  const snap = await fetchSubmarineSnapshot(ctx);
  const get = id => snap.rows.find(r=>r.id===id);
  assert.equal(get('skill-2').action.disabled,false);
  assert.equal(get('skill-1').action.disabled,true);
  assert.equal(get('frag-1').action.disabled,true);
  assert.equal(get('frag-2').action.disabled,false);
  assert.equal((await runSubmarineSkillOp(ctx,'install',{skillindex:2,shipIndex:1,bit:4})).actions,0);
  for(const [op,args] of [['levelup',{skillindex:2}],['install',{skillindex:2,shipIndex:1,bit:3}],['compose',{sid:2}]]) await runSubmarineSkillOp(ctx,op,args);
  assert.deepEqual(actions,[main,q(2110006,'levelup',{skillindex:2}),q(2110005,'up',{skillindex:2,index:1,bit:3}),q(2110006,'compose',{id:2})]);
  assert.equal(expired,true);
});

for (const [action,payload] of [
  ['levelup',{skillindex:6,level:1,name:'探险'}],
  ['levelup',{skillindex:'006',level:'1',name:'探险'}],
  ['install',{skillindex:6,shipIndex:2,shipName:'探险家号',bit:3,name:'探险'}],
  ['install',{skillindex:'006',shipIndex:'02',bit:'03',name:'探险'}],
  ['compose',{sid:2,name:'加速碎片'}],
  ['compose',{sid:'02',name:'加速碎片'}],
]) {
  test(`原面板技能操作 ${action} ${JSON.stringify(payload)} 成功、拒绝和缺省提示`, async () => {
    for (const data of [{ecode:0},{ecode:1,direction:'库存不足'},{ecode:1},{},{ecode:'0'},{ecode:2,direction:''}]) {
      const calls = [];
      const original = runInNewContext('('+source(119228)+')', {shark:{reqest:req=>{
        calls.push([req.url,plain(req.data)]);
        return data;
      }}});
      const result = await original(action,payload);
      const local = await runSubmarineSkillOp({cgi:{callShark:(ch,path,params)=>{
        calls.push(['{!'+ch+'}'+path,params]); return {data};
      }}},action,payload);
      assert.deepEqual(calls[1],calls[0]);
      assert.equal(calls.length,2);
      assert.equal(local.ok,result.ok);
      assert.equal(local.summary,result.msg || (result.ok?'操作成功':'操作失败'));
    }
  });
}

test('自动轮次在休息、关闭或未到期时无请求，同账号队列串行回读', async t => {
  const { AccountWorker } = await import('../src/workers/scheduler.ts');
  const worker = Object.create(AccountWorker.prototype);
  let allowed = false, enabled = true, count = 0, time = 0;
  t.mock.method(Date,'now',()=>time);
  Object.assign(worker, { cgi:{}, deepSeaQueue: Promise.resolve(), sharkRestartAt:new Map(), activitySchedules:new Map(),
    submarineRevision:0, canWork:()=>allowed, sharkConfigProvider:()=>({[p.id]:{enabled,rule:{mainSwitch:time ? '旧值' : ''}}}),
    runShark: async ()=>{count++; return {ok:true,nextWakeAt:time+10000};} });
  await worker.checkSharkSubmarine(); assert.equal(count,0);
  allowed=true; enabled=false; await worker.checkSharkSubmarine(); assert.equal(count,0);
  enabled=true; worker.onSharkConfigChanged(p.id,true);
  await Promise.all([worker.checkSharkSubmarine(),worker.checkSharkSubmarine()]);
  assert.equal(count,1);
  time=9999; await worker.checkSharkSubmarine(); assert.equal(count,1);
  time=10000; await worker.checkSharkSubmarine(); assert.equal(count,2);
  worker.session={loggedIn:false};
  assert.equal((await worker.runSharkPluginNow(p.id)).actions,0);
  let finish;
  const barrier=new Promise(r=>{finish=r;});
  const events=[];
  const first=worker.withDeepSea(async()=>{events.push('派遣');await barrier;events.push('收到回包');});
  const second=worker.withDeepSea(async()=>{events.push('读取下一份快照');});
  await Promise.resolve(); assert.deepEqual(events,['派遣']);
  finish(); await Promise.all([first,second]); assert.deepEqual(events,['派遣','收到回包','读取下一份快照']);
});

test('23:59跨零点以及随机重载时重查商店', async t => {
  t.mock.method(globalThis,'setTimeout',fn=>queueMicrotask(fn));
  let at=Date.parse('2030-01-01T23:59:59+08:00')/1000, shops=0;
  const loadedAt = at * 1000;
  let wallMs = loadedAt;
  t.mock.method(Date, 'now', () => wallMs);
  const ctx={qq:'owner',farm:{},farmNowSeconds:()=>at,log(){},noteAction(){},cgi:{callShark(_c,_p,d){
    if(d.act===shop) shops++; return {data:{ecode:0,...(d.act===home?full():{})}};
  }}};
  const run=()=>runSharkSubmarine(ctx,{goodsIdArr:[1571]});
  await run(); await run(); assert.equal(shops,1);
  at++; wallMs += 1000;
  assert.equal((await run()).nextWakeAt, loadedAt + 21736967);
  assert.equal(shops,2);
  wallMs = loadedAt + 21736967 - 1;
  at = Math.floor(wallMs / 1000);
  await run(); assert.equal(shops,2);
  wallMs++; await run(); assert.equal(shops,3);
});

for (const first of ['番茄','柠檬']) {
  test(`本地双插件同时触发，${first}先入队，同艇只派一次`,async t=>{
    const {AccountWorker} = await import('../src/workers/scheduler.ts');
    const {createFarmPlugin} = await import('../src/shark/farmPlugin/runtime.ts');
    t.mock.method(globalThis,'setTimeout',fn=>queueMicrotask(fn));
    const worker=Object.create(AccountWorker.prototype);
    worker.deepSeaQueue=Promise.resolve();
    let writes=0, reads=0, release, signal;
    const barrier=new Promise(r=>{release=r;});
    const writing=new Promise(r=>{signal=r;});
    const cgi={async callShark(_c,path,d){
      if (path==='query') { reads++; return {data:{ecode:0,...full({oil:80-writes*40,
        vSubmarine:[ship(1,{status:writes,stamp:writes ? now+500 : 0})]})}}; }
      assert.deepEqual(d,go(1,1));
      signal(); await barrier; writes++;
      return {data:{ecode:0,stamp:now+500}};
    }};
    const tomato=createFarmPlugin({cgi,now:()=>now,identity:()=>({uid:'1',qq:'owner',vipLevel:0}),
      log(){},readCache:()=>({}),saveCache(){},crops:()=>[],itemName:String,otherConfig:()=>({}),
      lock:(key,run)=>{assert.equal(key,'qt');return worker.withDeepSea(run);}, delay:async()=>{}});
    const tRun=()=>tomato.run({enable_qt:true,sendEnable:true,submarines:[{index:1,areaid:1}]},()=>true,true,'qt');
    const lRun=()=>worker.withDeepSea(()=>runSharkSubmarine({cgi,qq:'owner',farm:{},farmNowSeconds:()=>now,log(){},noteAction(){}},
      {shipIdArr:[1],areaIdArr:[1]}));
    const results = Promise.all(first==='番茄' ? [tRun(),lRun()] : [lRun(),tRun()]);
    await writing; assert.equal(reads,1); release();
    for (const result of await results) assert.ok(result.ok,result.summary);
    assert.equal(reads,2); assert.equal(writes,1);
  });
}

test('跨客户端重建从账号缓存恢复桶位，到次日两点过期',async t=>{
  t.mock.method(globalThis,'setTimeout',fn=>queueMicrotask(fn));
  let at=Date.parse('2030-01-01T23:00:00+08:00')/1000, saved, ids=[];
  async function round(drums){
    return runSharkSubmarine({qq:'owner',farm:{},farmNowSeconds:()=>at,noteAction(){},log(){},
      submarineOilCache:{load:()=>saved,save:(startIndex,cacheUntil)=>{saved={startIndex,cacheUntil};}},
      cgi:{callShark(_c,_p,d){
        if(d.act===home)return {data:{ecode:0,...full({vt1579:1,vOil:drums})}};
        if(d.cmd==='draw')ids.push(d.id);
        return {data:{ecode:0,add:80}};
      }}},{oilSwitch:[1]});
  }
  await round([0,0,80,0,0]);
  assert.equal(saved.startIndex,2);
  const expires=saved.cacheUntil;
  at++; await round([0,0,0,80,0]);
  at=expires; await round([0,0,0,80,0]);
  assert.deepEqual(ids,[3,2,4]);
});

test('订单等待跨过缓存到期秒时重新选桶，明确拒绝后保留本半日检查资格', async t => {
  const expires = Date.parse('2030-01-02T02:00:00+08:00') / 1000;
  const nextDay = Date.parse('2030-01-03T00:00:00+08:00');
  const rule = {oresLength: 1, oilSwitch: [1]};
  const oracle = source(56190).replace('} while (1);', '} while (++completed < 3);');
  const program = [source(8109), source(13434), source(30908), source(31289), source(32256),
    'const getShopList = ' + source(31838) + ';', '(' + oracle + ')()'].join('\n');
  let clock;
  t.mock.method(Date, 'now', () => clock * 1000);
  t.mock.method(globalThis, 'setTimeout', (fn, ms) => { clock += ms / 1000; queueMicrotask(fn); });

  function scenario(lead) {
    clock = expires - lead;
    let round = 0;
    let cached = {startIndex: 2, cacheUntil: expires};
    const calls = [], saves = [];
    function request(endpoint, form) {
      if (form.act === orders && form.cmd === 'index') round++;
      calls.push([round, clock, endpoint, plain(form)]);
      if (form.act === orders) return {ecode: 0, order: []};
      if (form.act === home) return {ecode: 0, ...full({vt1579: 1, order: [{stamp: clock + 90}],
        vOil: round === 1 ? [0,0,0,80,0] : [0,0,0,0,0]})};
      assert.equal(form.act, 2110007);
      if (form.cmd === 'ref') return {ecode: 0};
      return round === 1 ? {ecode: 1, direction: '暂不能开桶'} : {ecode: 0, add: 80};
    }
    return {calls, saves, request, load: () => cached,
      save(startIndex, cacheUntil) {
        cached = {startIndex, cacheUntil};
        saves.push([round, clock, cached]);
      }};
  }

  for (const [lead, firstBucket] of [[2, 2], [1, 4]]) {
    const original = scenario(lead);
    await runInNewContext(program, {
      completed: 0, DATA_CACHE: {}, shopTimestamp: 0, timestamp: 0, enoughMoney: 1, finish: 0, SUBMARINE_KEY: 'qt',
      warningStart() {}, warningStop() {},
      shark: {rule, selfUin: 'owner', logger: {log() {}, warn() {}, error() {}},
        getFarmTime: () => clock, getFarmVipLevel: () => 0, getNextDayMS: () => nextDay,
        delay: seconds => { clock += seconds; },
        getCache: () => clock < original.load().cacheUntil ? {startIndex: original.load().startIndex} : undefined,
        setCache: (_key, data, expiresMs) => original.save(data.startIndex, expiresMs / 1000),
        reqest: ({url, data}) => original.request(url.slice(5), data),
      },
    });
    const nextWake = clock;
    const local = scenario(lead);
    const ctx = {qq: 'owner', farm: {}, farmNowSeconds: () => clock, noteAction() {}, log() {},
      submarineOilCache: {load: local.load, save: local.save},
      cgi: {callShark(channel, endpoint, form) {
        assert.equal(channel, 'nc');
        return {data: local.request(endpoint, form)};
      }},
    };
    for (let round = 1; round <= 3; round++) {
      const result = await runSharkSubmarine(ctx, rule);
      assert.equal(result.ok, round !== 1, result.summary);
      if (round === 1) assert.equal(result.nextWakeAt, Date.now() + 10000);
      clock = result.nextWakeAt / 1000;
    }
    assert.deepEqual(local.calls, original.calls);
    assert.deepEqual(local.saves, original.saves);
    assert.equal(clock, nextWake);
    assert.deepEqual(local.calls.filter(([, , , form]) => form.act === 2110007)
      .map(([round, , , form]) => [round, form.cmd, form.id]),
    [[1, 'ref', undefined], [1, 'draw', firstBucket], [2, 'draw', 1]]);
    assert.deepEqual(local.saves.map(([round, , cache]) => [round, cache]),
      [[2, {startIndex: 0, cacheUntil: nextDay / 1000 + 7200}]]);
  }
});

test('潜艇账号心跳在毫秒截止点重新装载，半日业务时钟独立', async t => {
  const { AccountWorker } = await import('../src/workers/scheduler.ts');
  const { openDb } = await import('../src/db.ts');
  const { mkdtempSync, rmSync } = await import('node:fs');
  const { tmpdir } = await import('node:os');
  const { join } = await import('node:path');
  const folder = mkdtempSync(join(tmpdir(), 'shark12-host-'));
  const db = openDb(folder);
  t.after(() => { db.close(); rmSync(folder, { recursive: true, force: true }); });
  const start = 1893513599000;
  let wallMs = start, homes = 0;
  t.mock.method(Date, 'now', () => wallMs);
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const cgi = { callShark(_channel, _path, fields) {
    assert.equal(fields.act, home);
    homes++;
    return { data: { ecode: 0, ...full() } };
  } };
  const session = { qq: 'owner', uId: 'game-uid', loggedIn: true };
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    accountId: 12, session, cgi, deepSeaQueue: Promise.resolve(), sharkRestartAt: new Map(),
    workGate: () => () => true, canWork: () => true, submarineRevision: 0,
    sharkConfigProvider: () => ({ [p.id]: { enabled: true, rule: { mainSwitch: 1 } } }),
    log: () => {}, nativeCtx: () => ({ qq: session.qq, uId: session.uId, cgi, farm: {},
      farmNowSeconds: () => (start + 1000) / 1000, log() {}, noteAction() {} }),
  });
  await worker.checkSharkSubmarine();
  assert.equal(homes, 1);
  assert.equal(worker.sharkRestartAt.get(p.id), start + 21736967);
  wallMs = start + 21736967 - 1;
  await worker.checkSharkSubmarine();
  assert.equal(homes, 1);
  wallMs++;
  await worker.checkSharkSubmarine();
  assert.equal(homes, 2);
  assert.ok(worker.sharkRestartAt.get(p.id) > wallMs);
});

test('6.2.7 潜艇适配器传递 delay，宿主 NaN 定时器跨心跳保持未完成', { skip: !process.env.SHARK_627_PLAYER_SAMPLE }, async () => {
  const { readFunctions } = await import('../scripts/shark-bytecode-functions.mjs');
  const adapter = readFunctions(readFileSync(new URL('adpter.jsc', root)));
  const ref = adapter.imports.findIndex(entry => entry.dependency === 'shark' && entry.name === 'delay');
  assert.ok(ref >= 0);
  // get_var_ref <import>; define_field <delay> in the adapter's root object initializer.
  const init = Buffer.from(adapter.rows.find(row => row.moduleRoot).code);
  const binding = Buffer.alloc(8);
  binding[0] = 0x65;
  binding.writeUInt16LE(ref, 1);
  binding[3] = 0x4c;
  binding.writeUInt32LE(adapter.firstAtom + adapter.atoms.indexOf('delay'), 4);
  assert.ok(init.includes(binding));
  const image = readFileSync(process.env.SHARK_627_PLAYER_SAMPLE);
  assert.equal(createHash('sha256').update(image).digest('hex'), '3da34062e7509f5d3889ee3c6c6f81f9c08fa5ee5943a4fb5f01b916f57ce632');
  const code = image.subarray(40701000,40716900).map(b => b ^ 123).toString();
  function extract(signature, terminator) {
    const start = code.indexOf(signature);
    const end = code.indexOf(terminator, start);
    assert.ok(start >= 0 && end > start);
    return code.slice(start, end + terminator.length);
  }
  const shark = runInNewContext('({' + extract('delayCall(seconds) {','\r\n  }') + '})');
  Object.assign(shark, { timerId:0, timers:new Map(), timestampMs:1000, tickLogs:[], tickSharkRequests:[],
    tickCallResponses:[], executeCallback: callback => callback() });
  const host = { shark };
  const delay = runInNewContext('(' + extract('function delay(seconds) {','\r\n}') + ')', host);
  const tick = runInNewContext('(' + extract('function onTick(tickData) {','\r\n}') + ')', host);
  const completed = [];
  for (const seconds of [NaN, undefined, 60]) delay(seconds).then(() => completed.push(seconds));
  for (const [ms, expected] of [[1000, []], [1001, [undefined]], [60999,[undefined]], [61000,[undefined,60]],
      [1000 + 7*86400000,[undefined,60]]]) {
    tick({ ms, ts: Math.floor(ms/1000), shark_responses: [], call_requests: [] });
    await new Promise(resolve => setImmediate(resolve));
    assert.deepEqual(completed, expected);
  }
  assert.equal(shark.timers.size,1);
  assert.ok(Number.isNaN([...shark.timers.values()][0].endAt));
});
