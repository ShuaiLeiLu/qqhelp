import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import test from 'node:test';
import { CgiClient } from '../src/qq/cgi.ts';
import { parseTimeGardenConfig } from '../src/qq/gamedata.ts';
import { DesktopTimeYard, farmTimeYardVisitors, parseTimeYardTreasureInventory, sharkTimeYardTreasures,
  sharkTimeYardVisitors } from '../src/workers/modules/timeYard.ts';

const now = 1_800_000_000;
const emptyHome = { ecode: 0, npclist: [], roomlist: [], tasklist: [], booklist: [] };
const treasure = (itemid, itemnum, unusenum, star = 5) => ({ itemid, itemnum, unusenum, star });

function fixture({ home, response, catalog = {}, desktop = false, options = {} } = {}) {
  const calls = [];
  const log = [];
  const cgi = new CgiClient({ gtk: () => '', now: () => now * 1000, async fetch(url, init) {
    const uri = new URL(url);
    const body = new URLSearchParams(init.body);
    assert.equal(uri.hostname, 'nc.qzone.qq.com');
    const action = body.get('act') ?? uri.searchParams.get('act') ?? uri.pathname.split('/').at(-1);
    const call = { path: uri.pathname, action, bodyAct: body.get('act'), item: body.get('itemid'),
      id: body.get('id'), recipe: body.get('exidx'), quantities: body.get('nums'), num: body.get('num'),
      itemnum: body.get('itemnum'), type: body.get('type'), npc: body.get('npcid'), room: body.get('roomid'), stall: body.get('xtid'),
      fuin: body.get('fuin'), needid: body.get('needid'), upid: body.get('upid'), crop: body.get('cropid'), gift: body.get('giftid'),
      needtype: body.get('needtype'), filter: body.get('f') };
    calls.push(call);
    const fallback = action === 'index' ? home ?? emptyHome : { ecode: 0 };
    return Response.json(response?.(call) ?? fallback);
  } });
  cgi.setPacing(false);
  const yard = new DesktopTimeYard();
  return { calls, log, yard, run: (override = {}) => yard.run({
    cgi, catalog, now, desktop,
    treasureOptions: sharkTimeYardTreasures({ yard_auto_claim_treasure_reward: false, yard_auto_claim_badge: false, ...options }),
    onAction: (label) => log.push(label),
    ...override,
  }) };
}

test('原版 UC 配置保留秘宝目标顺序和 2、5、20 份的三档材料编号', () => {
  const source = readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8');
  const { treasureHeroes, product } = parseTimeGardenConfig(source);
  assert.equal(product[20016], undefined);
  assert.deepEqual(treasureHeroes, [
    { name: '骏马铜像', recipes: [{ ids: [21165], count: 2 }, { ids: [21164, 21163], count: 5 }, { ids: [21162, 21161], count: 20 }] },
    { name: '鱼群雕塑', recipes: [{ ids: [21172], count: 2 }, { ids: [21171, 21170], count: 5 }, { ids: [21169, 21168], count: 20 }] },
  ]);
});

test('独立供奉逐件扣减作物，用原表单读取库存并按独立开关供奉蕙肴兰藉', async () => {
  const input = {
    home: { ...emptyHome, crop_301: '8', crop_6263: 13 },
    catalog: { product: { 20001: { name: '珍品', needCrop: 301, needCropNum: 4 } } },
  };
  const without = fixture({ ...input, options: { yard_auto_gongfeng: true } });
  assert.equal(await without.run(), undefined);
  assert.deepEqual(without.calls.map(({ action, bodyAct, item }) => [action, bodyAct, item]), [
    ['index', 'index', null], ['excrop', 'excrop', '20001'], ['excrop', 'excrop', '20001'],
  ]);
  const withOrchid = fixture({ ...input, options: { yard_auto_gongfeng: true, yard_auto_gongfeng_lj: true } });
  assert.equal(await withOrchid.run(), undefined);
  assert.deepEqual(withOrchid.calls.filter(({ action }) => action === 'excrop').map(({ item }) => item), ['20001', '20001', '20016']);
});

test('先按 15 份门槛出售再兑换，扣除已出售材料，双材料按原顺序分配', async () => {
  const { calls, log, run } = fixture({
    home: { ...emptyHome, booklist: [treasure(501, 15, 3), treasure(502, 14, 2), treasure(503, 14, 5), treasure(504, 15, 0), treasure(505, 16, 1, 3)] },
    catalog: { treasureHeroes: [
      { name: '第一秘宝', recipes: [{ ids: [501], count: 2 }, { ids: [502, 503], count: 5 }] },
      { name: '已达限额', recipes: [{ ids: [503], count: 2 }] },
    ] },
    options: { yard_auto_sell_treasure: true, yard_auto_exchange_treasure: true },
    response: ({ action, item, recipe }) => {
      if (action === '2275001') return { ecode: 0, exlimit1: 9, exlimit2: 10 };
      if (action === '2275003' && recipe === '1') return { ecode: -200 };
      if (action === 'convertitem' && item === '501') return {ecode:0,booklist:[
        treasure(501,15,0),treasure(502,14,2),treasure(503,14,5),treasure(504,15,0),treasure(505,16,1,3),
      ]};
    },
  });
  assert.equal(await run(), undefined);
  assert.deepEqual(calls.map(({ path, action, item, id, recipe, quantities }) => [path, action, item ?? id, recipe, quantities]), [
    ['/cgi-bin/cgi_farm_time_yard', 'index', null, null, null], ['/cgi-bin/query', '2275001', null, null, null],
    ['/cgi-bin/cgi_farm_time_yard', 'convertitem', '501', null, null], ['/cgi-bin/cgi_farm_time_yard', 'convertitem', '505', null, null],
    ['/cgi-bin/exchange', '2275003', '1', '1', 'NaN'],
    ['/cgi-bin/exchange', '2275003', '1', '2', '2,3'],
  ]);
  assert.equal(log.at(-1), '庭院奇珍兑换[#502x2+#503x3 → 第一秘宝]成功(10/10)');
});

test('原包出售会包含配方材料，后续兑换读取出售回包保留或替换的库存', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['yardSellTreasure','yardExchangeTreasure'].map(name => functions.find(f=>f.name===name).source).join('\n');
  const booklist = [treasure(501,15,3),treasure(502,15,1),treasure(503,14,2)];
  const recipe = {ids:[501,503],count:4};
  for (const updated of [undefined,[]]) {
    const first = updated ? {ecode:0,booklist:updated} : {ecode:0};
    const original = [];
    const yard = {timeyard:{booklist},mbxzinfo:{exlimit1:0},
      mbxzHero:[{name:'秘宝',needlist:[{neednum:4,tool:recipe.ids.map(id=>({id,name:String(id)}))}]}]};
    await runInNewContext(source + '\n(async()=>{await yardSellTreasure();await yardExchangeTreasure();})()', {
      yard,YARD_QUALITY:{},addTimeLog(){},delay(){},ncApi:{
        timeYardConvertItem(id) { original.push(['convertitem',String(id)]); return id === 501 ? first : {ecode:-1}; },
        mbxzExchange(_hero,_recipe,nums) { original.push(['2275003',nums]); return {ecode:0}; },
      },
    });
    const local = fixture({home:{...emptyHome,booklist},catalog:{treasureHeroes:[{name:'秘宝',recipes:[recipe]}]},
      options:{yard_auto_sell_treasure:true,yard_auto_exchange_treasure:true},response:({action,item}) => {
        if (action==='2275001') return {ecode:0,exlimit1:0};
        if (action==='convertitem') return item === '501' ? first : {ecode:-1};
      }});
    await local.run();
    assert.deepEqual(local.calls.filter(c=>['convertitem','2275003'].includes(c.action)).map(c=>[c.action,c.item ?? c.quantities]),original);
  }
});

test('原包初始化单材料配方后产生非数值用量', async () => {
  const config = JSON.parse(readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8'));
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['initYardConfig', 'yardExchangeTreasure'].map(name => functions.find(f => f.name === name).source).join('\n');
  const yard = { role: [], zptype: {}, zpindex: {}, timeyard: { booklist: [treasure(21165, 14, 2)] }, mbxzinfo: { exlimit1: 0 } };
  const attempts = [];
  const ready = await runInNewContext(source + '\n(async () => { const ready = await initYardConfig(); await yardExchangeTreasure(); return ready; })()', {
    yard, utils: { getJsonConfigElement(_name, group, list, match, field) {
      const entry = config[group][list].find(row => Object.entries(match).every(([key, value]) => row[key] === value));
      return field ? entry[field] : entry;
    } }, ncApi: { mbxzExchange(hero, recipe, quantities) {
      attempts.push([hero, recipe, quantities]);
      return { ecode: -1 };
    } },
  });
  assert.equal(ready, true);
  assert.deepEqual(Array.from(yard.mbxzHero[0].needlist[0].tool, item => item.id), [21165]);
  assert.deepEqual(attempts, [[1, 1, 'NaN']]);
  const local = fixture({
    home: {...emptyHome, booklist: yard.timeyard.booklist},
    catalog: parseTimeGardenConfig(JSON.stringify(config)),
    options: {yard_auto_exchange_treasure:true},
    response: ({action}) => action === '2275001' ? {ecode:0, exlimit1:0}
      : action === '2275003' ? {ecode:-1} : undefined,
  });
  await local.run();
  assert.deepEqual(local.calls.filter(call => call.action === '2275003')
    .map(call => [Number(call.id), Number(call.recipe), call.quantities]), attempts);
});

test('双材料兑换共用库存，拒绝后换配方，成功回包不替换下一秘宝使用的列表', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const source = readFunctions(bytes).rows.find(f => f.name === 'yardExchangeTreasure').source;
  const booklist = [treasure(501, 14, 3), treasure(502, 14, 2)];
  const ids = [501, 502];
  const names = { 501: '材料甲', 502: '材料乙' };
  const heroes = ['甲', '乙'].map(name => ({ name, recipes: [1, 5, 4].map(count => ({ ids, count })) }));
  const reply = recipe => recipe === 1 ? { ecode: -1 } : { ecode: 0, booklist: [] };
  const yard = { timeyard: { booklist }, mbxzinfo: { exlimit1: 0, exlimit2: 9 }, mbxzHero: heroes.map(hero => ({
    name: hero.name, needlist: hero.recipes.map(({ count }) => ({ neednum: count, tool: ids.map(id => ({ id, name: names[id] })) })),
  })) };
  const attempts = [], logs = [], waits = [];
  await runInNewContext(source + '\nyardExchangeTreasure()', {
    yard, addTimeLog: message => logs.push(message), delay: seconds => waits.push(seconds),
    ncApi: { mbxzExchange(id, recipe, quantities) { attempts.push([id, recipe, quantities]); return reply(recipe); } },
  });
  assert.deepEqual(waits, [2, 2]);
  const local = fixture({ home: { ...emptyHome, booklist }, catalog: { treasureHeroes: heroes, treasureMaterialNames: names },
    options: { yard_auto_exchange_treasure: true }, response: ({ action, recipe }) => {
      if (action === '2275001') return { ecode: 0, ...yard.mbxzinfo };
      if (action === '2275003') return reply(Number(recipe));
    } });
  const start = performance.now();
  await local.run();
  assert.ok(performance.now() - start >= 3950);
  assert.deepEqual(local.calls.filter(call => call.action === '2275003').map(call => [Number(call.id), Number(call.recipe), call.quantities]), attempts);
  assert.deepEqual(local.log, logs);
});

test('庭院第一档拒绝后同轮换用第二档，另一秘宝已到日限时无提交', async () => {
  const configText = readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8');
  const catalog = parseTimeGardenConfig(configText);
  const config = JSON.parse(configText);
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['initYardConfig', 'yardExchangeTreasure'].map(name=>functions.find(f=>f.name===name).source).join('\n');
  const booklist = [treasure(21165,14,2),treasure(21164,14,3),treasure(21163,14,2),treasure(21172,14,2)];
  const limits = {exlimit1:9,exlimit2:10};
  const originalCalls=[], originalLogs=[], waits=[];
  const yard={role:[],zptype:{},zpindex:{},timeyard:{booklist},mbxzinfo:limits};
  await runInNewContext(source+'\n(async()=>{await initYardConfig();await yardExchangeTreasure()})()',{
    yard,utils:{getJsonConfigElement(_name,group,list,match,field){
      const entry=config[group][list].find(row=>Object.entries(match).every(([key,value])=>row[key]===value));
      return field ? entry[field] : entry;
    }},ncApi:{mbxzExchange(id,recipe,quantities){
      originalCalls.push([id,recipe,quantities]);return {ecode:recipe===1?-1:0};
    }},addTimeLog:line=>originalLogs.push(line),delay:seconds=>waits.push(seconds),
  });
  const local=fixture({home:{...emptyHome,booklist},catalog,options:{yard_auto_exchange_treasure:true},
    response:({action,recipe})=>{
      if(action==='2275001') return {ecode:0,...limits};
      if(action==='2275003') return {ecode:recipe==='1'?-1:0};
    }});
  await local.run();
  assert.deepEqual(originalCalls,[[1,1,'NaN'],[1,2,'3,2']]);
  assert.deepEqual(local.calls.filter(c=>c.action==='2275003').map(c=>[Number(c.id),Number(c.recipe),c.quantities]),
    originalCalls);
  assert.deepEqual(waits,[2]);
  assert.equal(originalLogs.length,1);
  assert.match(originalLogs[0],/成功\(10\/10\)$/);
  assert.deepEqual(local.log,originalLogs);
});

for (const [left,right,expected,desktop] of [
  ['12','3','5,0','2,3'], ['3','12','0,5','3,2'],
  [12,'3','2,3','2,3'], ['02','12','02,3','2,3'],
]) test('庭院双材料按原包库存类型分配 '+JSON.stringify([left,right]), async () => {
  const bytes=readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const source=readFunctions(bytes).rows.find(row=>row.name==='yardExchangeTreasure').source;
  const ids=[21164,21163], count=5, names=['材料甲','材料乙'];
  const booklist=ids.map((id,i)=>treasure(id,14,i===0?left:right));
  function ledger() {
    const stock=[Number(left),Number(right)], calls=[];
    return {stock,calls,exchange(quantities) {
      const take=quantities.split(',').map(Number);
      assert.equal(take[0]+take[1],count);
      take.forEach((n,i)=>{assert.ok(Number.isSafeInteger(n) && n>=0 && n<=stock[i]);stock[i]-=n;});
      calls.push(quantities);
      return {ecode:0};
    }};
  }
  const reference=ledger(), logs=[];
  await runInNewContext(source+'\nyardExchangeTreasure()',{
    yard:{timeyard:{booklist},mbxzinfo:{exlimit1:0},mbxzHero:[{name:'铜像',needlist:[
      {neednum:count,tool:ids.map((id,i)=>({id,name:names[i]}))}]}]},
    ncApi:{mbxzExchange:(_id,_recipe,quantities)=>reference.exchange(quantities)},
    delay(){},addTimeLog:line=>logs.push(line),
  });
  assert.deepEqual(reference.calls,[expected]);
  for (const plugin of [true,false]) {
    const local=ledger();
    const yard=fixture({home:{...emptyHome,booklist},catalog:{
      treasureHeroes:[{name:'铜像',recipes:[{ids,count}]}],treasureMaterialNames:Object.fromEntries(ids.map((id,i)=>[id,names[i]])),
    },response:({action,quantities})=>{
      if(action==='2275001') return {ecode:0,exlimit1:0};
      if(action==='2275003') return local.exchange(quantities);
    }});
    const options=sharkTimeYardTreasures({yard_auto_exchange_treasure:true,yard_auto_claim_treasure_reward:false,yard_auto_claim_badge:false});
    if (!plugin) delete options.source;
    await yard.run({treasureOptions:options});
    assert.deepEqual(local.calls,[plugin?expected:desktop]);
    if (plugin) {
      assert.deepEqual(local.stock,reference.stock);
      assert.deepEqual(yard.log,logs);
    }
  }
});

test('桌面入口的单材料配方发送有效数量，活动库存可作为查询成功证据', async () => {
  const { calls, run } = fixture({
    home: { ...emptyHome, booklist: [treasure(21165, 14, 2)] },
    catalog: { treasureHeroes: [{ name: '骏马铜像', recipes: [{ ids: [21165], count: 2 }] }] },
    options: { yard_auto_exchange_treasure: true },
    response: ({ action }) => action === '2275001' ? { ecode: -10, vt22001: 0, exlimit1: '0' } : undefined,
  });
  const options = sharkTimeYardTreasures({yard_auto_exchange_treasure:true, yard_auto_claim_treasure_reward:false, yard_auto_claim_badge:false});
  delete options.source;
  assert.equal(await run({treasureOptions:options}), undefined);
  assert.deepEqual(calls.filter(({ action }) => action === '2275003').map(({ id, recipe, quantities }) => [id, recipe, quantities]), [['1', '1', '2']]);
});

test('双材料是否尝试兑换按原包回包类型计算', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const source = readFunctions(bytes).rows.find(fn => fn.name === 'yardExchangeTreasure').source;
  const ids = [501, 502];
  const limits = {exlimit1:0};
  for (const [first, second] of [['1','2'], [1,2]]) {
    const booklist = [treasure(501,14,first), treasure(502,14,second)];
    const calls = [];
    await runInNewContext(source+'\nyardExchangeTreasure()', {
      yard:{timeyard:{booklist}, mbxzinfo:limits, mbxzHero:[
        {name:'秘宝',needlist:[{neednum:5,tool:ids.map(id=>({id}))}]},
      ]},
      ncApi:{mbxzExchange(_id,_recipe,nums){calls.push(nums);return {ecode:-1};}},
    });
    assert.deepEqual(calls,typeof first === 'string' ? ['1,4'] : []);
    const local = fixture({
      home:{...emptyHome,booklist},
      catalog:{treasureHeroes:[{name:'秘宝',recipes:[{ids,count:5}]}]},
      options:{yard_auto_exchange_treasure:true},
      response:({action})=>{
        if (action==='2275001') return {ecode:0,...limits};
        if (action==='2275003') return {ecode:-1};
      },
    });
    await local.run();
    assert.deepEqual(local.calls.filter(call=>call.action==='2275003').map(call=>call.quantities),calls);
  }
});

test('同一庭院共享写入节拍，供奉结果不明时不再提交，也不继续出售', async () => {
  const { calls, run } = fixture({
    home: { ...emptyHome, crop_301: 12, booklist: [treasure(501, 15, 3)] },
    catalog: { product: { 20001: { needCrop: 301, needCropNum: 4 } } },
    options: { yard_auto_gongfeng: true, yard_auto_sell_treasure: true },
    response: ({ action }) => action === 'excrop' ? {} : undefined,
  });
  assert.ok(await run());
  assert.equal(await run({ now: now + 1, desktop: false }), undefined);
  assert.deepEqual(calls.map(({ action }) => action), ['index', 'excrop']);
});

test('插件供奉遇明确拒绝时继续下一配方，出售和兑换接纳原包的零值写法', async () => {
  const booklist = [treasure(501, 15, 1), treasure(601, 10, '2'), treasure(602, 10, '3')];
  const { calls, run, log } = fixture({
    home: { ...emptyHome, crop_301: 8, booklist },
    catalog: {
      product: {
        20001: { name: '甲', needCrop: 301, needCropNum: 4 },
        20002: { name: '乙', needCrop: 301, needCropNum: 8 },
      },
      treasureHeroes: [{ name: '秘宝', recipes: [{ ids: [601, 602], count: 5 }] }],
    },
    options: { yard_auto_gongfeng: true, yard_auto_sell_treasure: true, yard_auto_exchange_treasure: true },
    response: ({ action, item }) => {
      if (action === '2275001') return { ecode: 0, exlimit1: '0.0' };
      if (action === 'excrop') return item === '20001' ? { ecode: -1 } : { ecode: ' 0.0 ', crop_301: 0 };
      if (action === 'convertitem') return { ecode: false, booklist: booklist.slice(1) };
      if (action === '2275003') return { ecode: '0x0' };
    },
  });
  assert.equal(await run(), undefined);
  assert.deepEqual(calls.map(({ action, item, quantities }) => [action, item ?? quantities]), [
    ['index', null], ['2275001', null], ['excrop', '20001'], ['excrop', '20002'], ['convertitem', '501'], ['2275003', '2,3'],
  ]);
  assert.equal(log.length, 3);
  assert.match(log[0], /→ 乙/);
  assert.match(log[2], /→ 秘宝.*1\/10/);
});

test('桌面任务和插件共用庭院时先回读实际奇珍库存再出售', async () => {
  const { calls, run } = fixture({
    home: { ...emptyHome, booklist: [treasure(501, 15, 3)] },
    desktop: true,
    options: { yard_auto_sell_treasure: true },
    response: ({ action, bodyAct }) => action === 'index' && bodyAct ? emptyHome : undefined,
  });
  assert.equal(await run(), undefined);
  assert.deepEqual(calls.map(({ action, bodyAct }) => [action, bodyAct]), [['index', null], ['drawsilver', null], ['index', 'index']]);
});

test('探宝先领取未领的累计奖励，遵守轮前上限，十连后再按最新司南余额单抽', async () => {
  let compasses = 12;
  let draws = 600;
  const { calls, log, run } = fixture({
    home: { ...emptyHome, booklist: [treasure(501, 15, 1)] },
    options: { yard_treasure_single: true, yard_treasure_ten: true, yard_treasure_max: '605',
      yard_auto_claim_treasure_reward: true, yard_auto_sell_treasure: true },
    response: ({ action, num, id }) => {
      if (action === '2275001') return { ecode: 0, vt22001: compasses, drawcount: draws, rewardst: '0010' };
      if (action === '2275004' && id === '1') return { ecode: -200 };
      if (action === '2275004' && id === '3') return { ecode: 0, pkg: [{ name: '司南', num: 2 }, { id: 501, num: 1 }] };
      if (action === '2275002') {
        compasses -= Number(num);
        draws += Number(num);
        return { ecode: 0, vt22001: String(compasses), drawcount: draws, pkg: num === '10' ? [{ name: '神威锦帘', num: 1 }] : [] };
      }
    },
  });
  assert.equal(await run(), undefined);
  assert.deepEqual(calls.map(({ action, id, num }) => [action, id ?? num]), [
    ['index', null], ['2275001', null], ['2275004', '1'], ['2275004', '3'],
    ['2275002', '10'], ['2275002', '1'], ['2275002', '1'], ['convertitem', null],
  ]);
  assert.deepEqual(log.slice(0, 4), ['探宝累计600次奖励领取成功，获得[司南x2 501x1]', '探宝x10成功，获得[神威锦帘x1]', '探宝x1成功', '探宝x1成功']);
  assert.equal(draws, 612);
});

test('插件累计奖励和探宝沿用原包的零值比较，照常接续十连与单抽', async () => {
  const { calls, log, run } = fixture({
    options: { yard_auto_claim_treasure_reward: true, yard_treasure_single: true, yard_treasure_ten: true },
    response: ({ action, id, num }) => {
      if (action === '2275001') return { ecode: 0, vt22001: 11, drawcount: 300, rewardst: '0000' };
      if (action === '2275004') return { ecode: id === '1' ? false : ' 0 ' };
      if (action === '2275002') return { ecode: num === '10' ? '00' : false, vt22001: num === '10' ? 1 : 0 };
    },
  });
  assert.equal(await run(), undefined);
  assert.deepEqual(calls.filter(({ action }) => action === '2275004' || action === '2275002')
    .map(({ action, id, num }) => [action, id ?? num]),
  [['2275004', '1'], ['2275004', '2'], ['2275002', '10'], ['2275002', '1']]);
  assert.deepEqual(log, ['探宝累计100次奖励领取成功', '探宝累计300次奖励领取成功', '探宝x10成功', '探宝x1成功']);
});

test('原包累计奖励按初始标记顺序领取，仅数组奖励包写入明细', async () => {
  const bytes=readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const source=readFunctions(bytes).rows.find(f=>f.name==='yardTreasureHunt').source;
  const info={ecode:0,vt22001:0,drawcount:'1000',rewardst:'0000'};
  const rule={yard_auto_claim_treasure_reward:true,yard_treasure_max:1000};
  const replies=[
    {ecode:0,rewardst:'1111',pkg:{one:{name:'司南',num:8}}},
    {ecode:-1},{ecode:0,pkg:[{name:'司南',num:2},{id:501,num:1}]},{ecode:0,pkg:[]},
  ];
  const events=[],tiers=[],waits=[];
  await runInNewContext(source+'\nyardTreasureHunt()',{
    yard:{mbxzinfo:{...info}},player:{rule},yardGetMbxz:()=>true,
    ncApi:{mbxzDrawGift(i){tiers.push(i);return replies[i-1];}},
    addTimeLog:m=>events.push(m),delay:n=>waits.push(n),
  });
  assert.deepEqual(tiers,[1,2,3,4]);
  assert.deepEqual(waits,[2,2,2]);
  assert.deepEqual(events,['秘宝寻珍[司南:0,累计:1000次]','探宝累计100次奖励领取成功',
    '探宝累计600次奖励领取成功，获得[司南x2 501x1]','探宝累计1000次奖励领取成功','探宝次数已达上限[1000]']);
  const local=fixture({options:rule,response:({action,id})=>
    action==='2275001'?info:action==='2275004'?replies[Number(id)-1]:undefined});
  const actual=[];
  await local.run({onInfo:m=>actual.push(m),onAction:m=>actual.push(m)});
  assert.deepEqual(local.calls.filter(c=>c.action==='2275004').map(c=>Number(c.id)),tiers);
  assert.deepEqual(actual,events);
});

test('累计次数达到上限时仍领取对应奖励，但不抽取消耗司南', async () => {
  const info = [];
  const { calls, log, run } = fixture({
    options: { yard_treasure_ten: true, yard_treasure_single: true, yard_treasure_max: 1000,
      yard_auto_claim_treasure_reward: true },
    response: ({ action }) => action === '2275001' ? { ecode: -10, vt22001: 50, drawcount: '1000', rewardst: 111 } : undefined,
  });
  assert.equal(await run({ onInfo: message => info.push(message) }), undefined);
  assert.deepEqual(info, ['秘宝寻珍[司南:50,累计:1000次]', '探宝次数已达上限[1000]']);
  assert.deepEqual(log, ['探宝累计1000次奖励领取成功']);
  assert.deepEqual(calls.map(({ action, id }) => [action, id]), [['index', null], ['2275001', null], ['2275004', '4']]);
});

test('插件探宝沿用原包对旧配置和司南余额的数值转换', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const source = readFunctions(bytes).rows.find(f => f.name === 'yardTreasureHunt').source;
  for (const [limit, initialBalance, expected] of [['12.5', '12.0', [10, 1, 1]], ['1.2e1', '12', []]]) {
    const rule = { yard_treasure_max: limit, yard_treasure_single: true, yard_treasure_ten: true };
    const info = { ecode: 0, vt22001: initialBalance, drawcount: 12 };
    const replies = [
      { ecode: 0, vt22001: ' 2 ', drawcount: 22 },
      { ecode: 0, vt22001: '1e0', drawcount: 23 },
      { ecode: 0, vt22001: 0, drawcount: 24 },
    ];
    const originalDraws = [], originalEvents = [];
    await runInNewContext(source + '\nyardTreasureHunt()', {
      yard: { mbxzinfo: { ...info } }, player: { rule }, yardGetMbxz: () => true,
      addTimeLog: label => originalEvents.push(label), delay() {},
      ncApi: { mbxzDraw(num) { return replies[originalDraws.push(num) - 1]; } },
    });
    assert.deepEqual(originalDraws, expected);
    let next = 0;
    const local = fixture({ options: rule, response: ({ action }) => action === '2275001' ? info
      : action === '2275002' ? replies[next++] : undefined });
    const localEvents = [];
    await local.run({ onAction: label => localEvents.push(label), onInfo: label => localEvents.push(label) });
    assert.deepEqual(local.calls.filter(call => call.action === '2275002').map(call => Number(call.num)), originalDraws);
    assert.deepEqual(localEvents, originalEvents);
  }
});

test('逐档领取标记和抽取上限与原函数对跑，单档异常只影响对应档位', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const source = readFunctions(bytes).rows.find(f => f.name === 'yardTreasureHunt').source;
  const options = { yard_auto_claim_treasure_reward: true, yard_treasure_max: 1000, yard_treasure_single: true };
  const statuses = Array.from({ length: 16 }, (_, i) => i.toString(2).padStart(4, '0'));
  const cases = [...statuses, '0?10', 'x', 101, undefined, 'ignored0001'].map(rewardst => ({ rewardst, drawcount: '1000' }));
  for (const drawcount of [99, 100, 299, 300, 599, 600, 999, undefined]) cases.push({ rewardst: '0000', drawcount });
  for (const values of cases) {
    const info = { ecode: 0, vt22001: 1, ...values };
    const expected = [], originalLog = [];
    await runInNewContext(source + '\nyardTreasureHunt()', {
      player: { rule: options }, yard: { mbxzinfo: info }, yardGetMbxz: () => true,
      addTimeLog: label => originalLog.push(label), ncApi: {
        mbxzDrawGift(id) { expected.push(['2275004', String(id)]); return { ecode: -200 }; },
        mbxzDraw(num) { expected.push(['2275002', String(num)]); return { ecode: -200 }; },
      },
    });
    const local = fixture({ options, response: ({ action }) => action === '2275001' ? info :
      ['2275002', '2275004'].includes(action) ? { ecode: -200 } : undefined });
    const localInfo = [];
    await local.run({ onInfo: label => localInfo.push(label) });
    assert.deepEqual(local.calls.filter(c => c.action === '2275002' || c.action === '2275004').map(c => [c.action, c.id ?? c.num]), expected, JSON.stringify(values));
    assert.deepEqual(localInfo, originalLog, JSON.stringify(values));
    assert.deepEqual(local.log, []);
  }
});

test('自动庭院快照与原包首页处理及快照函数对跑，保留房间顺序和反序住客', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['getYardIndex', 'yardSnapshot'].map(name => functions.find(row => row.name === name).source).join('\n');
  const home = { ...emptyHome, fanrong: '108', uplimit: 0, exlimit: '4', npclist: [{ npc_id: 8, giftcount: 1, npc_power: 3 }, { npc_id: 2, name: '访客', hobby: 3 }],
    roomlist: [{ roomid: 3, roomstatus: '2', vistorid: '8', vistorname: '住客', vistorhobby: 2 },
      { roomid: 2, roomstatus: 1, vistorid: 8, vistorhobby: 1 }, { roomid: 1, roomstatus: 0 }] };
  const badge = { ecode: 0, curfrmax: '120' };
  const activity = { ecode: 0, vt22001: '7', drawcount: 300 };
  const snapshot = {};
  await runInNewContext(source + '\n(async () => { await getYardIndex(); yardSnapshot(true); })()', {
    yard: { hzinfo: badge, mbxzinfo: activity, product: {} }, pluginStatus: { time: { yard: snapshot } }, time: { getTime: () => now },
    ncApi: { timeYardIndex: () => structuredClone(home) }, addTimeLog() {}, YARD_HOBBY: { 1: '酒', 2: '美食', 3: '茶' },
  });
  const local = fixture({ home, options: { yard_auto_sell_treasure: true },
    response: ({action}) => action === 'drawsilver' ? badge : action === '2275001' ? activity : undefined });
  const received = [];
  await local.run({ onPluginHome: result => received.push(result) });
  assert.deepEqual(local.calls.map(c => [c.action, c.type]), [['index', null], ['drawsilver', '1'], ['2275001', null]]);
  assert.equal(received.length, 2);
  for (const { visitors, metrics } of received) {
    assert.deepEqual(visitors, JSON.parse(JSON.stringify({ rooms: snapshot.rooms, npcs: snapshot.npcs })));
    assert.deepEqual([metrics.prosperity, metrics.prosperityMax, metrics.compasses, metrics.draws,
      `${metrics.listings}/20`, `${metrics.trades}/20`],
      [snapshot.fanrong, snapshot.frmax, snapshot.sinan, snapshot.drawcount, snapshot.xiaotanUp, snapshot.xiaotanEx]);
  }
});

test('庭院面板任务、小摊与全目录库存按实际 UC 配置对跑原快照', async () => {
  const config = readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8');
  const database = JSON.parse(config);
  const catalog = parseTimeGardenConfig(config);
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['initYardConfig', 'yardSnapshot'].map(name => functions.find(row => row.name === name).source).join('\n');
  const home = { ...emptyHome, vt_20005: '7', vt_20003: 0, booklist: [treasure(50000, 3, 2)],
    tasklist: Array.from({ length: 12 }, (_, i) => ({ taskid: 20 - i, tasktype: i, desc: i || '', name: i ? '任务' : '',
      totalnum: i === 0 ? null : i === 1 ? 0 : 5, taskcurnum: '3' })),
    xiaotanlist: [{ xtid: '3', exstatus: 1, itemid: 99999, needid: 20005 },
      { xtid: 1, itemid: 20003, needid: 0 }, { xtid: 2, exstatus: 0 }] };
  const snapshot = {};
  const ready = await runInNewContext(source + '\n(async () => { const ready = await initYardConfig(); yardSnapshot(true); return ready; })()', {
    yard: { timeyard: home, hzinfo: {}, mbxzinfo: {}, zptype: {}, zpindex: {}, role: [] },
    pluginStatus: { time: { yard: snapshot } }, time: { getTime: () => now }, utils: {
      getJsonConfigElement(_name, group, list, match, field) {
        const entry = database[group][list].find(row => Object.entries(match).every(([key, value]) => row[key] === value));
        return field ? entry[field] : entry;
      },
    }, YARD_QUALITY: {3:'蓝色',4:'紫色',5:'金色',6:'暗金'}, YARD_HOBBY: {1:'酒',2:'美食',3:'茶'},
    YARD_TASK_TYPE_NAME: ['住店','探宝','进度','进度','进度','稻米','闲聊','小摊','兑换','供奉','其他'],
  });
  assert.equal(ready, true);
  let lists;
  const local = fixture({ home, catalog, options: { yard_auto_sell_treasure: true } });
  await local.run({ onPluginHome: result => { lists = result.lists; } });
  const { tasks, stands, treasures } = snapshot;
  assert.equal(treasures.length, Object.keys(catalog.product).length);
  assert.deepEqual(lists, JSON.parse(JSON.stringify({ tasks, stands, treasures })));
});

test('庭院出售后收尾快照采用回包银子与库存，未确认写入保留开场快照', async () => {
  for (const confirmed of [true, false]) {
    const home = { ...emptyHome, vt_silver: 0, vt_20005: 1, booklist: [treasure(501, 15, 2)] };
    const snapshots = [];
    const local = fixture({ home, catalog: { product: { 20005: { name: '佳酿' } } },
      options: { yard_auto_sell_treasure: true }, response: ({ action }) => {
        if (action === 'convertitem') return confirmed ? { ecode: 0, vt_silver: 5, vt_20005: 3 } : {};
      } });
    await local.run({ onPluginHome: snapshot => snapshots.push([snapshot.silver, snapshot.lists.treasures[0].num]) });
    assert.deepEqual(snapshots, confirmed ? [[0, 1], [5, 3]] : [[0, 1]]);
    assert.deepEqual(local.calls.map(c => c.action), ['index', 'drawsilver', '2275001', 'convertitem']);
  }
});

test('庭院首页失败只更新庭院状态和日志，跳过剩余操作', async () => {
  const info = [], snapshots = [];
  const local = fixture({ options: { yard_treasure_single: true }, response: ({ action }) =>
    action === 'index' ? { ecode: -200 } : undefined });
  await local.run({ onInfo: message => info.push(message), onPluginHome: home => snapshots.push(home) });
  assert.deepEqual(local.calls.map(call => call.action), ['index']);
  assert.deepEqual(snapshots, [undefined]);
  assert.deepEqual(info, ['时光庭院信息获取失败，本轮跳过']);
  assert.deepEqual(local.log, []);
});

test('秘宝查询失败时记录提示，确认动作数为零', async () => {
  const info = [];
  const { calls, log, run } = fixture({
    options: { yard_treasure_single: true },
    response: ({ action }) => action === '2275001' ? { ecode: -200 } : undefined,
  });
  await run({ onInfo: message => info.push(message) });
  assert.deepEqual(info, ['秘宝寻珍信息获取失败，本轮跳过']);
  assert.deepEqual(log, []);
  assert.deepEqual(calls.map(call => call.action), ['index', '2275001']);
});

test('秘宝当轮查询失败仍出售剩余奇珍，次轮重查，基础日志逐行对照原包', async () => {
  const bytes=readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions=readFunctions(bytes).rows;
  const source=['runTimeYard','yardGetMbxz','yardTreasureHunt','yardSellTreasure']
    .map(name=>functions.find(fn=>fn.name===name).source).join('\n');
  const rule={yard_auto_sell_treasure:true,yard_treasure_single:true};
  const firstHome={...emptyHome,fanrong:12,vt_silver:7,roomlist:[{roomid:2,vistorid:31,vistorname:'甲',vistorhobby:2}],
    booklist:[{...treasure(501,15,1),name:'锦帘',quality:5}]};
  function service(){
    const calls=[];let round=0,reads=0;
    return {calls,respond(action){
      calls.push(action);
      if(action==='index')return structuredClone(++round===1?firstHome:emptyHome);
      if(action==='drawsilver')return round===1?{ecode:0,curfrmax:30}:{ecode:-200};
      if(action==='2275001')return ++reads===2?{ecode:-200}:{ecode:0,vt22001:0,drawcount:10};
      if(action==='convertitem')return {ecode:0,booklist:[]};
      throw Error('意外动作 '+action);
    }};
  }
  const reference=service(),expected=[];
  const yard={hzinfo:{},mbxzinfo:{}};
  await runInNewContext(source+'\n(async()=>{await runTimeYard();await runTimeYard()})()',{
    yard,player:{rule},YARD_HOBBY:{2:'美食'},YARD_QUALITY:{5:'金色'},initYardConfig:()=>true,
    getYardIndex(){yard.timeyard=reference.respond('index');return true;},yardSnapshot(){},delay(){},
    addTimeLog:s=>expected.push(s),ncApi:{timeYardDrawSilver:()=>reference.respond('drawsilver'),
      mbxzQuery:()=>reference.respond('2275001'),timeYardConvertItem:()=>reference.respond('convertitem')},
  });
  assert.deepEqual(reference.calls,['index','drawsilver','2275001','2275001','convertitem','index','drawsilver','2275001','2275001']);
  assert.equal(expected[1],'秘宝寻珍信息获取失败，本轮跳过');
  const replay=service(),actual=[];
  const local=fixture({options:rule,response:({action})=>replay.respond(action)});
  const maxima=[];
  const callbacks={onPluginHome:s=>maxima.push(s.metrics.prosperityMax),onInfo:s=>actual.push(s),onAction:s=>actual.push(s)};
  await local.run(callbacks);
  await local.run({...callbacks,now:now+600});
  assert.deepEqual(replay.calls,reference.calls);
  assert.deepEqual(actual,expected);
  assert.deepEqual(maxima,[30,30,30,30]);
  local.yard.resetPluginBadge();
  await local.run({...callbacks,now:now+1200});
  assert.deepEqual(maxima.slice(-2),[undefined,undefined]);
  assert.match(actual.at(-2),/庭院：繁荣度\?\/\?/);
});

test('十连明确拒绝后仍可单抽，回包未确认时结束本轮且不会出售奇珍', async () => {
  const { calls, run } = fixture({
    home: { ...emptyHome, booklist: [treasure(501, 15, 1)] },
    options: { yard_treasure_single: true, yard_treasure_ten: true, yard_auto_sell_treasure: true },
    response: ({ action, num }) => {
      if (action === '2275001') return { ecode: 0, vt22001: 11, drawcount: 1 };
      if (action === '2275002') return num === '10' ? { ecode: -200 } : {};
    },
  });
  assert.ok(await run());
  assert.deepEqual(calls.map(({ action, num }) => [action, num]), [
    ['index', null], ['2275001', null], ['2275002', '10'], ['2275002', '1'],
  ]);
});

test('已确认付出司南但缺少可用余额时结束探宝，插件沿用本轮庭院库存', async () => {
  let indexReads = 0;
  const { calls, log, run } = fixture({
    options: { yard_treasure_single: true, yard_auto_sell_treasure: true },
    response: ({ action }) => {
      if (action === 'index' && ++indexReads === 2) return { ...emptyHome, booklist: [treasure(501, 15, 1)] };
      if (action === '2275001') return { ecode: 0, vt22001: 3, drawcount: 10 };
    },
  });
  assert.equal(await run(), undefined);
  assert.deepEqual(calls.map(({ action }) => action), ['index', '2275001', '2275002']);
  assert.deepEqual(log, ['探宝x1成功']);
});

test('探宝与兑换同轮开启，活动额度和庭院库存分别跟随各自的查询', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['runTimeYard', 'yardGetMbxz', 'yardTreasureHunt', 'yardExchangeTreasure']
    .map(name => functions.find(row => row.name === name).source).join('\n');
  const booklist = [treasure(501, 14, 2), treasure(502, 14, 3)];
  const options = { yard_treasure_single: true, yard_auto_exchange_treasure: true };
  for (const secondLimit of [9, 10, undefined]) {
    const first = { ecode: 0, vt22001: 0, exlimit1: secondLimit === 9 ? 10 : 9 };
    const second = secondLimit === undefined ? { ecode: -200 } : { ecode: 0, exlimit1: secondLimit, vt22001: 1 };
    const draw = { ecode: 0, vt22001: 0, booklist: [] };
    const original = [], queries = [first, second];
    const yard = { timeyard: { booklist }, hzinfo: {}, mbxzinfo: {}, mbxzHero: [
      { needlist: [{ neednum: 5, tool: [{ id: 501 }, { id: 502 }] }] },
    ] };
    await runInNewContext(source + '\nrunTimeYard()', {
      player: { rule: options }, yard, initYardConfig: () => true,
      getYardIndex() { original.push(['index']); return true; },
      addTimeLog() {}, yardSnapshot() {}, delay() {}, ncApi: {
        timeYardDrawSilver: () => ({ ecode: 0 }),
        mbxzQuery() { original.push(['query']); return { ...queries.shift() }; },
        mbxzDraw(num) { original.push(['draw', num]); return draw; },
        mbxzExchange(id, recipe, nums) { original.push(['exchange', id, recipe, nums]); return { ecode: -200 }; },
      },
    });
    const replies = [first, second];
    const local = fixture({ options, home: { ...emptyHome, booklist }, catalog: {
      treasureHeroes: [{ name: '秘宝', recipes: [{ ids: [501, 502], count: 5 }] }],
    }, response: ({ action }) => {
      if (action === '2275001') return replies.shift();
      if (action === '2275002') return draw;
      if (action === '2275003') return { ecode: -200 };
    } });
    await local.run();
    const trace = local.calls.map(c => {
      if (c.action === '2275001') return ['query'];
      if (c.action === '2275002') return ['draw', Number(c.num)];
      if (c.action === '2275003') return ['exchange', Number(c.id), Number(c.recipe), c.quantities];
      return [c.action];
    });
    assert.deepEqual(trace, original, String(secondLimit));
  }
});

test('庭院库存合并目录、vt 库存和物华天宝进度，区分零值与缺失值', () => {
  const home = { vt_20003: '4', booklist: [
    { itemid: '20003', itemnum: '13', unusenum: 4, quality: 3 },
    { itemid: 21172, itemnum: 0, unusenum: '0', quality: 6, name: '巨型蚌壳' },
  ] };
  const catalog = { product: {
    20003: { name: '地瓜烧', qulity: 3, type: 1 },
    20006: { name: '莜面花糕', quality: 3, type: 2 },
  } };
  assert.deepEqual(parseTimeYardTreasureInventory(home, catalog), [
    { id: 20003, name: '地瓜烧', type: '酒', quality: '蓝色', stock: 4, activated: 13, available: 4 },
    { id: 20006, name: '莜面花糕', type: '美食', quality: '蓝色', stock: 0, activated: undefined, available: undefined },
    { id: 21172, name: '巨型蚌壳', type: undefined, quality: '暗金', stock: undefined, activated: 0, available: 0 },
  ]);
});

test('桌面物华天宝按勾选品质提交，采用进度缺口和库存较小值，再按回读后库存出售', async () => {
  const book = [
    { ...treasure(501, 13, 4), quality: 5 }, { ...treasure(502, 5, 3), quality: 6 },
    { ...treasure(503, 14, 1), quality: 4 }, { ...treasure(504, 12, 0), quality: 5 },
    { ...treasure(505, 15, 0), quality: 5 },
  ];
  let submitted = false;
  const { calls, log, run } = fixture({
    home: { ...emptyHome, booklist: book },
    options: { yard_submit_treasures: ['5', 6, '5', '无效', 7], yard_auto_sell_treasure: true },
    response: ({ action, item }) => {
      if (action === 'usebookitem' && item === '501') {
        submitted = true;
        return { ecode: 0 };
      }
      if (action === 'usebookitem' && item === '502') return { ecode: -200 };
      if (action === 'index' && submitted) {
        return { ...emptyHome, booklist: [{ ...book[0], itemnum: 15, unusenum: 2 }, ...book.slice(1)] };
      }
    },
  });
  const settings = sharkTimeYardTreasures({yard_submit_treasures:[5,6],yard_auto_sell_treasure:true,
    yard_auto_claim_badge:false,yard_auto_claim_treasure_reward:false});
  assert.equal(await run({treasureOptions:{...settings,source:undefined}}), undefined);
  assert.deepEqual(calls.map(({ action, item, itemnum }) => [action, item, itemnum]), [
    ['index', null, null], ['usebookitem', '501', '2'], ['index', null, null],
    ['usebookitem', '502', '3'], ['convertitem', '501', null],
  ]);
  assert.deepEqual(log, ['时光庭院物华天宝提交 #501 ×2', '时光庭院出售 #501 ×2']);
});

test('物华天宝十六种勾选组合与原包提交顺序一致，字符串品质与数字品质分开判断', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const source = readFunctions(bytes).rows.find(row => row.name === 'yardSubmitTreasures').source;
  const booklist = [3,4,5,6,'5'].map((quality,i) => ({...treasure(501+i,12,i+1),quality}));
  for (let mask = 0; mask < 16; mask++) {
    const options = {yard_submit_treasures:[3,4,5,6].filter((_,i) => mask & (1 << i)).map(String)};
    const original = [];
    await runInNewContext(source + '\nyardSubmitTreasures()', {player:{rule:options},yard:{timeyard:{booklist}},
      ncApi:{timeYardUseBookItem(id,num) {original.push([String(id),String(num)]); return {ecode:-1};}}});
    const local = fixture({options,home:{...emptyHome,booklist},response:({action}) => action === 'usebookitem' ? {ecode:-1} : undefined});
    await local.run();
    assert.deepEqual(local.calls.filter(c => c.action === 'usebookitem').map(c => [c.item,c.itemnum]),original);
  }
});

test('插件提交沿用本轮行，回包替换的列表用于后续出售', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['yardSubmitTreasures', 'yardSellTreasure'].map(name => functions.find(row => row.name === name).source).join('\n');
  const options = {yard_submit_treasures:[5],yard_auto_sell_treasure:true};
  const booklist = [501,502].map(itemid => ({...treasure(itemid,13,4),quality:5,name:'神威锦帘'}));
  for (const replacement of [undefined, [], [{...treasure(503,15,2),quality:'3',name:'新奇珍'}]]) {
    const first = replacement ? {ecode:0,booklist:replacement} : {ecode:0};
    const original = [], logs = [], yard = {timeyard:{booklist}};
    await runInNewContext(source + '\n(async () => {await yardSubmitTreasures(); await yardSellTreasure();})()', {
      player:{rule:options},yard,YARD_QUALITY:{3:'蓝色',5:'金色'}, ncApi:{
        timeYardUseBookItem(id,num) {original.push(['usebookitem',String(id),String(num)]); return id===501 ? first : {ecode:-1};},
        timeYardConvertItem(id) {original.push(['convertitem',String(id),null]); return {ecode:0};},
      },addTimeLog(message){logs.push(message);},delay(){}});
    const local = fixture({options,home:{...emptyHome,booklist},response:({action,item}) =>
      action === 'usebookitem' ? item === '501' ? first : {ecode:-1} : undefined});
    await local.run();
    assert.deepEqual(local.calls.map(c=>[c.action,c.item,c.itemnum]),[['index',null,null],...original]);
    assert.deepEqual(local.log, logs);
  }
});

test('物华天宝表单未确认时不重复提交，也不继续出售或处理其他奇珍', async () => {
  const { calls, log, run } = fixture({
    home: { ...emptyHome, booklist: [{ ...treasure(501, 14, 2), quality: 5 },
      { ...treasure(502, 13, 3), quality: 5 }, { ...treasure(503, 15, 3), quality: 5 }] },
    options: { yard_submit_treasures: [5], yard_auto_sell_treasure: true },
    response: ({ action }) => action === 'usebookitem' ? {} : undefined,
  });
  assert.ok(await run());
  assert.equal(await run({ now: now + 1 }), undefined);
  assert.deepEqual(calls.map(({ action, item }) => [action, item]), [['index', null], ['usebookitem', '501']]);
  assert.deepEqual(log, []);
});

test('插件按未领取标记发繁荣度徽章表单，同日成功后两条自动入口不会重复发包', async () => {
  const options = { yard_auto_claim_badge: true };
  const { calls, log, run } = fixture({
    home: { ...emptyHome, fsilver: '0', oncegift: 1 }, options,
    response: ({ action }) => action === 'drawsilver' ? { ecode: 0, add_silver: 25 } : undefined,
  });
  assert.equal(await run(), undefined);
  await run({ desktop: true, force: true });
  await run({ now: now + 86_400 });
  assert.deepEqual(calls.map(({ action, bodyAct, type }) => [action, bodyAct, type]), [
    ['index', 'index', null], ['drawsilver', 'drawsilver', '2'], ['index', null, null],
    ['index', 'index', null], ['drawsilver', 'drawsilver', '2'],
  ]);
  assert.deepEqual(log, ['领取时光小院免费银子 25', '领取时光小院免费银子 25']);
  const missing = fixture({ options });
  await missing.run();
  assert.deepEqual(missing.calls.map(({ action }) => action), ['index']);
});

test('插件按关键词放弃任务，再结账并收取完成的小摊，格式与原表单一致', async () => {
  const { calls, run } = fixture({ home: { ...emptyHome,
    tasklist: [{ npcid: 12, tasktype: 4, desc: '上架两件' }, { npcid: 14, tasktype: 8, desc: '摊位兑换' },
      { npcid: 19, tasktype: 0, desc: '住店3日并上架' }],
    roomlist: [{ roomid: 3, roomstatus: 2, giftnum: 15 }],
    xiaotanlist: [{ xtid: 3, itemid: 20005, exstatus: 1 }, { xtid: 4, itemid: 0, exstatus: 1 }],
  } });
  const visitorOptions = sharkTimeYardVisitors({ yard_auto_visitor_tasks: true, yard_abandon_tasks: '上架；兑换' });
  await run({ visitorOptions });
  assert.deepEqual(calls.map(({ bodyAct, npc, room, stall, type }) => [bodyAct, npc ?? room ?? stall, type]), [
    ['index', null, null], ['giveup', '14', null], ['giveup', '12', null], ['roommoney', '3', null], ['xiaotan', '3', '4'],
  ]);
  await run({ visitorOptions, now: now + 20 });
  assert.equal(calls.length, 5);
});

test('关键词放弃回包不替换首页列表，拒绝后继续检查下一张单', async () => {
  const bytes=readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions=readFunctions(bytes).rows;
  const source=['getYardIndex','yardVisitorTasks','yardBuildTaskList','yardForbiddenNpcs','yardAbandonKeywords','yardGiveup','yardSnapshot']
    .map(name=>functions.find(fn=>fn.name===name).source).join('\n');
  const home={...emptyHome,npclist:[{npc_id:22,name:'甲'}],tasklist:[
    {npcid:21,tasktype:4,npctype:2,name:'乙',desc:'兑换一件'},
    {npcid:22,tasktype:8,npctype:2,name:'甲',desc:'兑换三件'},
    {npcid:23,tasktype:0,npctype:1,name:'丙',desc:'住店3日并兑换'},
  ]};
  const rule={yard_auto_visitor_tasks:true,yard_abandon_tasks:'兑换',yard_gift_giving_rule:0,yard_auto_claim_favor:false};
  const reply=id=>id===22?{ecode:-1}:{ecode:0,npclist:[],tasklist:[]};
  const yard={role:[],hzinfo:{},mbxzinfo:{}},calls=[],logs=[],waits=[],expectedTasks=[];
  const snapshot={};
  await runInNewContext(source+'\n(async()=>{await getYardIndex();yardSnapshot(true);capture();await yardVisitorTasks();yardSnapshot(true);capture()})()',{
    time:{getTime:()=>now},pluginStatus:{time:{yard:snapshot}},YARD_TASK_TYPE_NAME:{0:'住店',4:'进度',8:'兑换'},
    capture:()=>expectedTasks.push(structuredClone(snapshot.tasks)),
    player:{rule},yard,delay:n=>waits.push(n),addTimeLog:s=>logs.push(s),
    ncApi:{timeYardIndex:()=>structuredClone(home),timeYardGiveup(id){calls.push(id);return reply(id);}},
  });
  assert.deepEqual(calls,[22,21]);
  assert.deepEqual(logs,['时光庭院信息获取成功','庭院放弃任务[乙]兑换一件']);
  assert.deepEqual(waits,[2,2]);
  const local=fixture({home,response:({action,npc})=>action==='giveup'?reply(Number(npc)):undefined});
  const snapshots=[];
  await local.run({visitorOptions:sharkTimeYardVisitors(rule),onPluginHome:s=>snapshots.push(s)});
  assert.deepEqual(local.calls.filter(c=>c.action==='giveup').map(c=>Number(c.npc)),calls);
  assert.deepEqual(local.log,logs.slice(1));
  assert.deepEqual(snapshots.at(-1).visitors.npcs.map(n=>n.name),yard.timeyard.npclist.map(n=>n.name));
  assert.deepEqual(expectedTasks.map(list=>list.map(t=>t.name)),[['乙','甲','丙'],['丙','甲','乙']]);
  assert.deepEqual(snapshots.map(s=>s.lists.tasks),expectedTasks);
});

test('小摊收取沿开场列表扫描，回包替换的摊位留给下轮', async () => {
  const home = {...emptyHome, xiaotanlist:[
    {xtid:'03', itemid:501, exstatus:1}, {xtid:4, itemid:502, exstatus:2},
  ]};
  const replacement = [{xtid:5,itemid:503,exstatus:1}];
  const result = id => String(id) === '03' ? {ecode:0, xiaotanlist:replacement} : {ecode:-1};
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['yardVisitorTasks','yardHarvXiaotan'].map(name => functions.find(fn => fn.name === name).source).join('\n');
  const expected = [], logs = [];
  await runInNewContext(source+'\nyardVisitorTasks()', {
    yard:{timeyard:structuredClone(home)}, yardAbandonKeywords:()=>[], yardBuildTaskList:()=>[],
    ncApi:{timeYardXiaotan({xtid}){expected.push(String(xtid));return result(xtid);}},
    addTimeLog:line=>logs.push(line), delay(){},
  });
  const local = fixture({home,response:call=>call.type === '4' ? result(call.stall) : undefined});
  await local.run({visitorOptions:sharkTimeYardVisitors({yard_gift_giving_rule:0,yard_auto_claim_favor:false})});
  assert.deepEqual(expected,['03','4']);
  assert.deepEqual(local.calls.filter(call=>call.type === '4').map(call=>call.stall),expected);
  assert.deepEqual(local.log,logs);
});

test('小摊收取回包未知时结束访客阶段，当轮不发送第二笔', async () => {
  const { calls, run } = fixture({ home: { ...emptyHome, xiaotanlist: [
    { xtid: 3, itemid: 20005, exstatus: 1 }, { xtid: 4, itemid: 20006, exstatus: 1 },
  ] }, response: ({ action }) => action === 'xiaotan' ? {} : undefined });
  const stopped = await run({ visitorOptions: sharkTimeYardVisitors({}) });
  assert.ok(stopped);
  assert.deepEqual(calls.map(({ bodyAct, stall }) => [bodyAct, stall]), [['index', null], ['xiaotan', '3']]);
});

test('普通任务交付依次记录原始编号、奖励标记与完成提示', async () => {
  const bytes=readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions=readFunctions(bytes).rows;
  const source=['yardAccept','yardSimpleTask','yardProcessTask','yardBuildTaskList','yardForbiddenNpcs']
    .map(name=>functions.find(f=>f.name===name).source).join('\n');
  const home={...emptyHome,roomlist:[{roomid:9,roomstatus:1,vistorid:20}],tasklist:[2,3,4,10].map((tasktype,i)=>({
    npcid:20+i,taskid:'00'+i,tasktype,name:'访客'+i,desc:'任务说明',taskcurnum:1,totalnum:1,
    roomid:99,_roomid:[undefined,0,'03',2][i],
  }))};
  const reply=n=>[{ecode:0,pkg:[]},{ecode:-1},{ecode:0,pkg:{id:1}},{ecode:0,pkg:[{id:1}]}][n-20];
  const expected=[],calls=[];
  await runInNewContext(source+'\n(async()=>{for(const t of yardBuildTaskList())await yardProcessTask(t)})()',{
    yard:{timeyard:structuredClone(home),role:[]},player:{rule:{}},delay(){},addTimeLog:s=>expected.push(s),
    ncApi:{timeYardAccept(n,room){calls.push([n,room ? String(room) : null]);return reply(n);}},
  });
  assert.deepEqual(calls,[[23,'2'],[22,'03'],[21,null],[20,null]]);
  assert.deepEqual(expected,['庭院任务提交完成[003,10,访客3]，获得奖励','庭院其他任务完成',
    '庭院任务提交完成[002,4,访客2]','庭院进度任务完成','庭院任务提交完成[000,2,访客0]','庭院进度任务完成']);
  const local=fixture({home,response:({action,npc})=>action==='accept'?reply(Number(npc)):undefined});
  const actual=[];
  await local.run({visitorOptions:sharkTimeYardVisitors({yard_gift_giving_rule:0,yard_auto_claim_favor:false}),
    onAction:s=>actual.push(s),onInfo:s=>actual.push(s)});
  assert.deepEqual(local.calls.filter(c=>c.action==='accept').map(c=>[Number(c.npc),c.room]),calls);
  assert.deepEqual(actual,expected);
});

test('庭院进度任务按原始任务类型分派，两个文本进度按文本比较', async () => {
  const fixtureTasks = [
    {npcid:21,tasktype:2,taskcurnum:'9',totalnum:'10'},
    {npcid:22,tasktype:2,taskcurnum:9,totalnum:'10'},
    {npcid:23,tasktype:'2',taskcurnum:10,totalnum:10},
  ];
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['yardAccept','yardSimpleTask','yardProcessTask'].map(name => functions.find(fn => fn.name === name).source).join('\n');
  const expected = [];
  await runInNewContext(source+'\n(async()=>{for (const t of tasks) await yardProcessTask(t)})()', {
    tasks:fixtureTasks, ncApi:{timeYardAccept(id){expected.push(id);return {ecode:-1};}},
  });
  assert.deepEqual(expected,[21]);
  const local = fixture({home:{...emptyHome,tasklist:fixtureTasks},response:({action}) => action==='accept' ? {ecode:-1} : undefined});
  await local.run({visitorOptions:sharkTimeYardVisitors({yard_gift_giving_rule:0,yard_auto_claim_favor:false})});
  assert.deepEqual(local.calls.filter(call => call.action==='accept').map(call => Number(call.npc)),expected);
});

test('已知住客每轮只取第一张入住单，目录外的入住单逐张处理', async () => {
  const bytes=readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions=readFunctions(bytes).rows;
  const source=['yardBuildTaskList','yardForbiddenNpcs','yardCheckInTask','yardAccept']
    .map(name=>functions.find(fn=>fn.name===name).source).join('\n');
  const rule={yard_auto_visitor_tasks:true,yard_fixed_room_check_in:false,yard_gift_giving_rule:0,yard_auto_claim_favor:false};
  const tasklist=[[11,4,1],[77,3,2],[12,2,3],[11,1,4],[77,1,5]].map(([npcid,npctype,taskid])=>({
    npcid,npctype,taskid,tasktype:0,name:'任务'+taskid,
  }));
  const home={...emptyHome,roomlist:[1,2,3,4,5].map(roomid=>({roomid,roomstatus:0})),tasklist};
  const original=[],selected=[];
  await runInNewContext(source+'\n(async()=>{for(const task of yardBuildTaskList()){selected.push(task.taskid);await yardCheckInTask(task)}})()',{
    player:{rule},yard:{timeyard:structuredClone(home),role:[{value:11},{value:12}]},selected,delay(){},addTimeLog(){},
    ncApi:{timeYardAccept(id,room){original.push([id,room]);return {ecode:id===11?-1:0};}},
  });
  assert.deepEqual(selected,[3,4,5,2]);
  assert.deepEqual(original,[[12,1],[11,2],[77,2],[77,3]]);
  const local=fixture({home,catalog:{role:{id11:{},id12:{}}},response:({action,npc})=>
    action==='accept'?{ecode:npc==='11'?-1:0}:undefined});
  await local.run({visitorOptions:sharkTimeYardVisitors(rule)});
  assert.deepEqual(local.calls.filter(c=>c.action==='accept').map(c=>[Number(c.npc),Number(c.room)]),original);
  assert.deepEqual(local.log.filter(s=>s.startsWith('庭院任务提交完成')).map(s=>s.match(/\[(\d+)/)[1]),['3','5','2']);
});

test('固定入住按目录房间，已知 NPC 无对应空房时保留任务，关闭后选第一个空房', async () => {
  const catalog = {
    roomName: ['甲房', '乙房'],
    role: { id11: { name: '张三' }, id12: { name: '李四' }, id13: { name: '王五' } },
    UpStarEffect: { 1: { NPC: '张三', roomName: '乙房' }, 2: { NPC: '王五', roomName: '甲房' } },
  };
  const home = { ...emptyHome, roomlist: [{ roomid: 1, roomstatus: 0 }, { roomid: 2, roomstatus: 0 }], tasklist: [
    { npcid: 11, tasktype: 0, desc: '张三入住' }, { npcid: 12, tasktype: 0, desc: '李四入住' },
    { npcid: 13, tasktype: 0, desc: '王五入住' }, { npcid: 21, tasktype: 0, desc: '普通住客入住' },
  ] };
  const fixed = fixture({ home, catalog });
  await fixed.run({ visitorOptions: sharkTimeYardVisitors({ yard_forbidden_npcs: '13，其他；13' }) });
  assert.deepEqual(fixed.calls.filter(({ action }) => action === 'accept').map(({ bodyAct, npc, room }) => [bodyAct, npc, room]),
    [['accept', '11', '2'], ['accept', '21', '1']]);
  const loose = fixture({ home: { ...home, tasklist: [home.tasklist[0]] }, catalog });
  await loose.run({ visitorOptions: sharkTimeYardVisitors({ yard_fixed_room_check_in: false }) });
  assert.deepEqual(loose.calls.filter(({ action }) => action === 'accept').map(({ npc, room }) => [npc, room]), [['11', '1']]);
});

test('固定房间有待结账住客时先结账，当次不同时提交入住', async () => {
  const { calls, run } = fixture({
    home: { ...emptyHome, roomlist: [{ roomid: 1, roomstatus: 0 }, { roomid: 2, roomstatus: 2 }],
      tasklist: [{ npcid: 11, tasktype: 0, desc: '新访客' }] },
    catalog: { roomName: ['甲房', '乙房'], role: { id11: { name: '张三' } }, UpStarEffect: { 1: { NPC: '张三', roomName: '乙房' } } },
  });
  assert.equal(await run({ visitorOptions: sharkTimeYardVisitors({}) }), undefined);
  assert.deepEqual(calls.map(({ bodyAct, room }) => [bodyAct, room]), [['index', null], ['roommoney', '2']]);
});

test('好友小摊按开场库存顺序查找，交换后等下一轮首页显示完成才交付', async () => {
  const task = { npcid: 21, taskid: 33, tasktype: 8, taskcurnum: 0, totalnum: 1, desc: '兑换珍品' };
  const friend = '80000000000000019';
  const { calls, run } = fixture({
    catalog: { product: { 501: {}, 502: {} } }, home: { ...emptyHome, tasklist: [task], vt_501: 2, exlimit: 19 },
    response: ({ action, type }) => {
      if (action === 'searchxt') return { ecode: 0, friends: [{ uin: friend }] };
      if (type === '5') return { ecode: 0, xiaotanlist: [
        { xtid: 1, itemid: 502, needid: 501, exstatus: 1, itemnum: 1 },
        { xtid: 2, itemid: 502, needid: 501, exstatus: 0, itemnum: 2 },
        { xtid: 3, itemid: 502, needid: 501, exstatus: 0, itemnum: 1 },
      ] };
      if (type === '3') return { ecode: 0, itemid: 502, itemnum: 1, needid: 501, neednum: 1, exlimit: 20 };
    },
  });
  assert.equal(await run({ visitorOptions: sharkTimeYardVisitors({}) }), undefined);
  assert.deepEqual(calls.map(({ action, bodyAct, type, fuin, stall, needid, upid, npc }) =>
    [action, bodyAct, type, fuin, stall ?? needid ?? npc, upid]), [
    ['index', 'index', null, null, null, null], ['searchxt', 'searchxt', null, null, '501', '0'],
    ['xiaotan', 'xiaotan', '5', friend, null, null], ['xiaotan', 'xiaotan', '3', friend, '3', null],
  ]);
  task.taskcurnum = 1;
  const mark = calls.length;
  await run({force:true,visitorOptions:sharkTimeYardVisitors({})});
  assert.deepEqual(calls.slice(mark).map(({action,npc}) => [action,npc]), [['index',null],['accept','21']]);
});

test('好友列表含同一好友两次及零库存商品时，按原函数顺序查询', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const source = readFunctions(bytes).rows.find(fn => fn.name === 'yardPerformExchange').source;
  const expected = [];
  const friends = [{uin:'31'},{uin:'31'}];
  await runInNewContext(source+'\nyardPerformExchange([501,502],1)', {
    ncApi:{
      timeYardSearchXt(_,id){expected.push(['searchxt',String(id)]);return {ecode:0,friends};},
      timeYardXiaotan({fuin}){expected.push(['xiaotan',fuin]);return {ecode:0,xiaotanlist:[]};},
    },
  });
  const local = fixture({
    home:{...emptyHome,tasklist:[{npcid:21,tasktype:8,taskcurnum:0,totalnum:1}],vt_501:1},
    catalog:{product:{501:{},502:{}}},
    response:call => call.action==='searchxt' ? {ecode:0,friends} : call.type==='5' ? {ecode:0,xiaotanlist:[]} : undefined,
  });
  await local.run({visitorOptions:sharkTimeYardVisitors({yard_gift_giving_rule:0,yard_auto_claim_favor:false})});
  assert.deepEqual(local.calls.slice(1).map(call=>[call.action,call.needid ?? call.fuin]),expected);
});

test('兑换缺货时先用现有作物供奉，任务未显示完成时保留，已用额度不够时跳过', async () => {
  const task = { npcid: 21, taskid: 33, tasktype: 8, taskcurnum: 0, totalnum: 1, desc: '去好友小摊' };
  const catalog = { product: { 501: { needCrop: 81, needCropNum: 2 }, 502: {} } };
  const home = { ...emptyHome, tasklist: [task], crop_81: 2, exlimit: 0, oncegift: 1 };
  const response = ({ action, type }) => {
    if (action === 'searchxt') return { ecode: 0, friends: [{ uin: '42' }] };
    if (type === '5') return { ecode: 0, xiaotanlist: [{ xtid: 3, itemid: 502, needid: 501, itemnum: 1, exstatus: 0 }] };
    if (type === '3') return { ecode: 0, itemid: 502, itemnum: 1, needid: 501, neednum: 0, exlimit: 1 };
    if (action === 'taskindex') return { ecode: 0, tasklist: [{ ...task, taskid: 44, taskcurnum: 1 }] };
  };
  const visitors = { visitorOptions: sharkTimeYardVisitors({}), autoClaimBadge: false };
  const candidate = fixture({ home, catalog, response, desktop: true });
  await candidate.run({ ...visitors, visitorOptions: farmTimeYardVisitors({ yardAutoVisitorTasks: true }) });
  assert.deepEqual(candidate.calls.map(({ action }) => action), ['index', 'excrop', 'searchxt', 'xiaotan', 'xiaotan', 'taskindex']);
  const quota = fixture({ home: { ...home, exlimit: 20 }, catalog, response });
  await quota.run(visitors);
  assert.deepEqual(quota.calls.map(({ action }) => action), ['index']);
});

test('好友换货结果不明确时结束当轮，不换下一摊或提交任务', async () => {
  const task = { npcid: 21, tasktype: 8, taskcurnum: 0, totalnum: 2 };
  const { calls, run } = fixture({
    catalog: { product: { 501: {}, 502: {} } }, home: { ...emptyHome, tasklist: [task], vt_501: 2, exlimit: 0 },
    response: ({ action, type }) => {
      if (action === 'searchxt') return { ecode: 0, friends: [{ uin: '42' }] };
      if (type === '5') return { ecode: 0, xiaotanlist: [7, 8].map((xtid) => ({ xtid, itemid: 502, itemnum: 1, needid: 501, exstatus: 0 })) };
      if (type === '3') return {};
    },
  });
  assert.ok(await run({ visitorOptions: sharkTimeYardVisitors({}) }));
  assert.deepEqual(calls.map(({ action, type, stall }) => [action, type, stall]), [
    ['index', null, null], ['searchxt', null, null], ['xiaotan', '5', null], ['xiaotan', '3', '7'],
  ]);
});

test('启用插件规则的融合轮按原顺序处理简单进度、供奉、首位住客闲聊、仓库售稻及珍品补料', async () => {
  const { calls, run } = fixture({
    desktop: true,
    home: { ...emptyHome, oncegift: 1, fsilver: 1, crop_701: 2, crop_702: 4, vt_502: 1,
      roomlist: [{ roomid: 3, roomstatus: 1, vistorid: 31 }, { roomid: 1, roomstatus: 1, vistorid: 32 }],
      tasklist: [
        { npcid: 11, tasktype: 1, totalnum: '502,2' }, { npcid: 15, tasktype: 5, taskcurnum: 1, totalnum: 4 },
        { npcid: 16, tasktype: 6, taskcurnum: 0, totalnum: 1 }, { npcid: 19, tasktype: 9, taskcurnum: 0, totalnum: 1 },
        { npcid: 20, tasktype: 10, taskcurnum: 0, totalnum: 0 }, { npcid: 14, tasktype: 4, taskcurnum: 0, totalnum: 1 },
      ] },
    catalog: { product: { 501: { needCrop: 701, needCropNum: 2 }, 502: { needCrop: 702, needCropNum: 2 } } },
    response: ({ action, item }) => {
      if (action === 'cgi_farm_getusercrop') return { ecode: 0, crop: [{ cId: 6085, amount: 20, isLock: 0 }] };
      if (action === 'excrop' && item === '502') return { ecode: 0, vt_502: 2 };
    },
  });
  await run({ visitorOptions: sharkTimeYardVisitors({}), autoClaimBadge: false });
  assert.deepEqual(calls.map(({ action, bodyAct, npc, room, item, crop, num, filter }) =>
    [action, bodyAct, npc ?? item ?? crop ?? filter, room ?? num]), [
    ['index', null, null, null], ['accept', 'accept', '20', null], ['excrop', 'excrop', '501', null],
    ['accept', 'accept', '19', null], ['talk', 'talk', '31', null], ['accept', 'accept', '16', null],
    ['cgi_farm_getusercrop', null, '1', null], ['sell', 'sell', '6085', '3'], ['accept', 'accept', '15', null],
    ['excrop', 'excrop', '502', null], ['accept', 'accept', '11', null],
  ]);
});

test('插件保留库存不够的供奉、锁定水稻和闲聊被拒绝的任务', async () => {
  const { calls, run } = fixture({
    home: { ...emptyHome, crop_701: 2, roomlist: [{ roomid: 2, roomstatus: 1, vistorid: 31 }, { roomid: 3, roomstatus: 1, vistorid: 32 }],
      tasklist: [
        { npcid: 15, tasktype: 5, taskcurnum: 0, totalnum: 3 }, { npcid: 16, tasktype: 6, taskcurnum: 0, totalnum: 1 },
        { npcid: 19, tasktype: 9, taskcurnum: 0, totalnum: 3 },
      ] },
    catalog: { product: { 501: { needCrop: 701, needCropNum: 2 }, 502: { needCrop: 701, needCropNum: 2 } } },
    response: ({ action }) => {
      if (action === 'talk') return { ecode: -200 };
      if (action === 'cgi_farm_getusercrop') return { ecode: 0, crop: [{ cId: '6085', amount: 20, isLock: '1' }] };
    },
  });
  await run({ visitorOptions: sharkTimeYardVisitors({}) });
  assert.deepEqual(calls.map(({ action, npc }) => [action, npc]), [['index', null], ['talk', '31'], ['cgi_farm_getusercrop', null]]);
});

test('插件小摊任务先收已成交摊，撤下再按原需求类别上架，成功后直接提交', async () => {
  const task = { npcid: 21, taskid: 314, tasktype: 7, taskcurnum: 0, totalnum: 1 };
  const { calls, run } = fixture({
    home: { ...emptyHome, tasklist: [task], uplimit: 19, xiaotanlist: [
      { xtid: 4, itemid: 501, needid: 502, itemnum: 1, exstatus: 1 },
      { xtid: 5, itemid: 501, needid: 502, itemnum: 1, exstatus: 0 },
    ] },
    catalog: { product: { 501: { name: '酒', type: 1 }, 502: { name: '花糕', type: 2 } } },
    response: ({ action, type }) => action === 'xiaotan' && type === '4' ? {ecode:0, xiaotanlist:[
      {xtid:4,itemid:0,exstatus:0}, {xtid:5,itemid:501,needid:502,itemnum:1,exstatus:0},
    ]} : undefined,
  });
  await run({ visitorOptions: sharkTimeYardVisitors({}) });
  assert.deepEqual(calls.map(({ action, type, stall, item, itemnum, needtype }) => [action, type, stall, item, itemnum, needtype]), [
    ['index', null, null, null, null, null], ['xiaotan', '4', '4', null, null, null], ['xiaotan', '2', '5', null, null, null],
    ['xiaotan', '1', '5', '501', '1', '2'], ['accept', null, null, null, null, null],
  ]);
});

test('已有待换商品处于保留名单时先撤摊，未重新上架则不提交', async () => {
  const task = { npcid: 21, taskid: 314, tasktype: 7, taskcurnum: 0, totalnum: 1 };
  const { calls, run } = fixture({
    home: { ...emptyHome, tasklist: [task], xiaotanlist: [
      { xtid: 2, itemid: 0, exstatus: 0 }, { xtid: 7, itemid: 501, needid: 502, itemnum: 1, exstatus: 0 },
    ], vt_501: 4, vt_502: 1 },
    catalog: { product: { 501: { name: '要保留的酒', type: 1 }, 502: { name: '可上架的花糕', type: 2 } } },
  });
  await run({ visitorOptions: sharkTimeYardVisitors({ yard_keep_treasures: '保留的酒' }) });
  assert.deepEqual(calls.map(({ action, type, stall, item, needtype }) => [action, type, stall, item, needtype]), [
    ['index', null, null, null, null], ['xiaotan', '2', '7', null, null],
  ]);
});

const localHour = (hour, minute = 0) => new Date(2030, 0, 1, hour, minute).getTime() / 1000;

// Older unit cases start from the visitor state seen by yardGiftGiving.
// Build the corresponding homepage reply for the local public entry point.
function giftHome(home) {
  return {...home,npclist:[...home.npclist].reverse(),roomlist:home.npclist.map(npc=>({
    roomid:npc.roomid,vistorid:npc.npc_id,vistorhobby:npc.hobby,
  }))};
}

test('从庭院原始首页到赠礼：倒序、首间房回填和清除旧爱好', async () => {
  const bytes=readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions=readFunctions(bytes).rows;
  const source=['getYardIndex','yardForbiddenNpcs','yardGiftGiving','yardGiftByHobby','yardGiftByRole',
    'yardGiftFilter','yardAbandonKeywords','yardKeepNames','yardPerformGifting'].map(n=>functions.find(f=>f.name===n).source).join('\n');
  const product={501:{name:'酒',type:1,quality:5},502:{name:'茶',type:3,quality:5}};
  const rule={yard_auto_visitor_tasks:false,yard_auto_claim_favor:false,yard_gift_giving_rule:2};
  const rooms=[{roomid:1,vistorid:31,vistorhobby:1},{roomid:2,vistorid:'32',vistorhobby:'3'},
    {roomid:3,vistorid:32,vistorhobby:1}];
  for(const [roomlist,expected] of [[rooms,[[32,502]]],[rooms.slice(0,1),[[31,501]]],[[],[]]]){
    const home={...emptyHome,roomlist,vt_501:1,vt_502:1,npclist:[31,32,33].map(npc_id=>({
      npc_id,name:'访客'+npc_id,roomid:99,hobby:1,giftcount:0,npc_power:1,
    }))};
    const original=[];
    await runInNewContext(source+'\n(async()=>{await getYardIndex();await yardGiftGiving()})()',{
      Date:class extends Date{constructor(){super(localHour(14)*1000);}},player:{rule},yard:{product,role:[]},
      addTimeLog(){},delay(){},ncApi:{timeYardIndex:()=>structuredClone(home),
        timeYardGift(npc,item){original.push([npc,item]);return {ecode:0};}},
    });
    assert.deepEqual(original,expected);
    const local=fixture({home,catalog:{product}});
    await local.run({now:localHour(14),visitorOptions:sharkTimeYardVisitors(rule)});
    assert.deepEqual(local.calls.filter(c=>c.action==='gift').map(c=>[Number(c.npc),Number(c.item)]),original);
  }
});

test('入住回包替换房间后再登记住客，日志使用任务中的姓名', async () => {
  const bytes=readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions=readFunctions(bytes).rows;
  const source=['getYardIndex','yardCheckInTask','yardAccept','yardSnapshot'].map(n=>functions.find(f=>f.name===n).source).join('\n');
  const task={npcid:31,taskid:17,tasktype:0,name:'访客甲',desc:'办理入住'};
  for(const [roomId, replyRoomId, registered] of [[1,1,true],[1,undefined,false],['01','1',false],['01',1,true],['01','01',true]]){
    const home={...emptyHome,roomlist:[{roomid:roomId,roomstatus:0},{roomid:2,roomstatus:0}],tasklist:[task]};
    const reply={ecode:0,pkg:[{id:8,num:1}],roomlist:[
      {roomid:2,roomstatus:1,vistorname:'乙'},...(replyRoomId === undefined ? [] : [{roomid:replyRoomId,roomstatus:0,vistorname:'旧姓名'}])]};
    const expected=[],snapshot={};
    await runInNewContext(source+'\n(async()=>{await getYardIndex();await yardCheckInTask(task);yardSnapshot(true)})()',{
      yard:{hzinfo:{},mbxzinfo:{}},player:{rule:{}},task:{...task},delay(){},addTimeLog:m=>expected.push(m),
      time:{getTime:()=>now},pluginStatus:{time:{yard:snapshot}},YARD_TASK_TYPE_NAME:{0:'住店'},YARD_HOBBY:{},
      ncApi:{timeYardIndex:()=>structuredClone(home),timeYardAccept:()=>structuredClone(reply)},
    });
    const actual=[],snapshots=[];
    const local=fixture({home,catalog:{role:{id31:{name:'目录名'}}},response:({action})=>action==='accept'?reply:undefined});
    await local.run({visitorOptions:sharkTimeYardVisitors({yard_gift_giving_rule:0,yard_auto_claim_favor:false,yard_fixed_room_check_in:false}),
      onAction:s=>actual.push(s),onInfo:s=>actual.push(s),onPluginHome:s=>snapshots.push(s)});
    assert.deepEqual(local.calls.filter(c=>c.action==='accept').map(c=>c.room),[String(roomId)]);
    assert.deepEqual(actual.slice(-2),expected.slice(-2));
    assert.deepEqual(snapshots.at(-1).visitors.rooms,structuredClone(snapshot.rooms));
    assert.equal(snapshot.rooms[1]?.name, registered ? '访客甲' : replyRoomId === undefined ? undefined : '旧姓名');
  }
});

test('退房成功只回写银子和本房状态，保留访客姓名及其他房间', async () => {
  const bytes=readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions=readFunctions(bytes).rows;
  const source=['getYardIndex','yardVisitorTasks','yardSnapshot','yardAbandonKeywords']
    .map(name=>functions.find(f=>f.name===name).source).join('\n');
  const home={...emptyHome,vt_silver:8,roomlist:[
    {roomid:'1',roomstatus:1,vistorid:32,vistorname:'乙',vistorhobby:1},
    {roomid:'01',roomstatus:2,vistorid:31,vistorname:'甲',giftnum:12,vistorhobby:3}],
    npclist:[31,32].map(npc_id=>({npc_id,name:String(npc_id)}))};
  const reply={ecode:0,vt_silver:20,roomlist:[],npclist:[]};
  const snapshot={},logs=[],rooms=[];
  await runInNewContext(source+'\n(async()=>{await getYardIndex();await yardVisitorTasks();yardSnapshot(true)})()',{
    player:{rule:{}},yard:{hzinfo:{},mbxzinfo:{}},time:{getTime:()=>now},pluginStatus:{time:{yard:snapshot}},
    YARD_HOBBY:{1:'酒',3:'茶'},yardBuildTaskList:()=>[],addTimeLog:s=>logs.push(s),delay(){},
    ncApi:{timeYardIndex:()=>structuredClone(home),timeYardRoomMoney:id=>{rooms.push(id);return structuredClone(reply);}},
  });
  const local=fixture({home,response:({action})=>action==='roommoney'?reply:undefined});
  const snapshots=[];
  await local.run({visitorOptions:sharkTimeYardVisitors({yard_gift_giving_rule:0,yard_auto_claim_favor:false}),
    onPluginHome:s=>snapshots.push(s)});
  assert.deepEqual(rooms,['01']);
  assert.deepEqual(local.calls.filter(c=>c.action==='roommoney').map(c=>c.room),rooms);
  assert.deepEqual(local.log,[logs.at(-1)]);
  const final=snapshots.at(-1);
  assert.equal(final.silver,snapshot.silver);
  assert.deepEqual(final.visitors,structuredClone({rooms:snapshot.rooms,npcs:snapshot.npcs}));
  assert.deepEqual(final.visitors.rooms.map(r=>[r.name,r.status]),[['乙','住店'],['甲','空闲']]);
});

test('同轮入住或退房后按首页已绑定的住客身份赠礼', async () => {
  const bytes=readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions=readFunctions(bytes).rows;
  const source=['getYardIndex','yardCheckInTask','yardAccept','yardGiftGiving','yardGiftByHobby','yardGiftByRole',
    'yardGiftFilter','yardForbiddenNpcs','yardKeepNames','yardAbandonKeywords','yardPerformGifting']
    .map(name=>functions.find(f=>f.name===name).source).join('\n');
  const product={501:{name:'茶',type:3,quality:5}};
  const rule={yard_auto_visitor_tasks:true,yard_auto_claim_favor:false,yard_gift_giving_rule:1,yard_fixed_room_check_in:false};
  const task={npcid:31,taskid:2,tasktype:0,name:'甲'};
  for(const departing of [true,false]){
    const room={roomid:1,roomstatus:departing?2:0,vistorid:departing?31:0,vistorhobby:departing?3:0};
    const home={...emptyHome,roomlist:[room],vt_501:1,npclist:[{npc_id:31,name:'甲',giftcount:0,npc_power:1}],tasklist:[task]};
    const reference=[];
    await runInNewContext(source+'\n(async()=>{await getYardIndex();await yardCheckInTask(task);await yardGiftGiving()})()',{
      Date:class extends Date{constructor(){super(localHour(10)*1000);}},player:{rule},yard:{product,role:[{value:31,like:[501]}]},
      task:{...task},addTimeLog(){},delay(){},ncApi:{timeYardIndex:()=>structuredClone(home),
        timeYardRoomMoney(room){reference.push(['roommoney',room]);return {ecode:0,vt_silver:10};},
        timeYardAccept(id,room){reference.push(['accept',id,room]);return {ecode:0};},
        timeYardGift(id,item){reference.push(['gift',id,item]);return {ecode:0};}},
    });
    assert.deepEqual(reference,departing?[['roommoney',1],['gift',31,501]]:[['accept',31,1]]);
    const local=fixture({home,catalog:{product,role:{id31:{likeItems:'37_501_0_0_0_茶_5'}}}});
    await local.run({now:localHour(10),visitorOptions:sharkTimeYardVisitors(rule)});
    assert.deepEqual(local.calls.slice(1).map(c=>[c.action,...[c.npc,c.room,c.item].filter(v=>v!==null).map(Number)]),reference);
  }
});

test('先供奉再赠礼时使用供奉回包的访客顺序、房号与爱好', async () => {
  const bytes=readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions=readFunctions(bytes).rows;
  const source=['getYardIndex','yardCalczp','yardTogongfeng','yardAutoGongfeng','yardGiftGiving','yardGiftByHobby',
    'yardGiftByRole','yardGiftFilter','yardForbiddenNpcs','yardKeepNames','yardAbandonKeywords','yardPerformGifting']
    .map(name=>functions.find(fn=>fn.name===name).source).join('\n');
  const product={501:{name:'酒',type:1,quality:5,cropid:77,cropnum:2,needCrop:77,needCropNum:2},
    502:{name:'茶',type:3,quality:5,cropid:78,cropnum:2,needCrop:78,needCropNum:2}};
  const rule={yard_auto_gongfeng:true,yard_auto_visitor_tasks:false,yard_auto_claim_favor:false,yard_gift_giving_rule:1};
  const visitors=[31,32].map(npc_id=>({npc_id,giftcount:0,npc_power:1}));
  const home={...emptyHome,npclist:visitors,crop_77:2,vt_501:1,vt_502:1,roomlist:[{roomid:2,vistorid:32,vistorhobby:1}]};
  for(const [roomid,expected] of [[3,[31,502]],[0,[32,502]]]){
    const replacement=visitors.map(n=>({...n,roomid:n.npc_id===31?roomid:2,hobby:3}));
    const result={ecode:0,npclist:replacement,vt_501:2,crop_77:0};
    const original=[];
    await runInNewContext(source+'\n(async()=>{await getYardIndex();await yardAutoGongfeng();await yardGiftGiving()})()',{
      Date:class extends Date{constructor(){super(localHour(10)*1000);}},player:{rule},yard:{product,role:[]},
      addTimeLog(){},delay(){},YARD_GODNAME:{},ncApi:{timeYardIndex:()=>structuredClone(home),
        timeYardExcrop(id){original.push(['excrop',Number(id)]);return structuredClone(result);},
        timeYardGift(npc,item){original.push(['gift',npc,item]);return {ecode:0};}},
    });
    assert.deepEqual(original,[['excrop',501],['gift',...expected]]);
    const local=fixture({options:rule,home,catalog:{product},response:({action})=>action==='excrop'?result:undefined});
    await local.run({now:localHour(10),visitorOptions:sharkTimeYardVisitors(rule)});
    assert.deepEqual(local.calls.filter(c=>c.item).map(c=>c.npc?[c.action,Number(c.npc),Number(c.item)]:[c.action,Number(c.item)]),original);
  }
});

test('赠礼拒绝后按原包切换礼物与访客，只记录成功项', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['yardForbiddenNpcs','yardKeepNames','yardAbandonKeywords','yardGiftFilter','yardPerformGifting',
    'yardGiftByHobby','yardGiftByRole','yardGiftGiving'].map(name=>functions.find(fn=>fn.name===name).source).join('\n');
  const product = {501:{name:'桂花糕',type:1,quality:5},502:{name:'米糕',type:1,quality:3}};
  const home = {...emptyHome,vt_501:3,vt_502:2,npclist:[31,32].map(npc_id=>({
    npc_id,name:'访客'+npc_id,roomid:1,hobby:1,giftcount:0,npc_power:2,
  }))};
  const rule = {yard_gift_giving_rule:2,yard_auto_visitor_tasks:false,yard_auto_claim_favor:false};
  for (const [refuse,expected] of [
    [(npc,item)=>item===501,[[31,501],[31,502],[31,502]]],
    [(npc,item)=>npc===31 || item===501,[[31,501],[31,502],[32,501],[32,502],[32,502]]],
    [()=>true,[[31,501],[31,502],[32,501],[32,502]]],
  ]) {
    const calls=[],logs=[],waits=[];
    const reply=(npc,item)=>({ecode:refuse(npc,item)?-1:0});
    await runInNewContext(source+'\nyardGiftGiving()',{
      Date:class extends Date{constructor(){super(localHour(14)*1000);}},player:{rule},
      yard:{product,role:[],timeyard:structuredClone(home)},delay:seconds=>waits.push(seconds),
      addTimeLog:line=>logs.push(line),ncApi:{timeYardGift(npc,item){calls.push([npc,item]);return reply(npc,item);}},
    });
    assert.deepEqual(calls,expected);
    assert.deepEqual(waits,expected.filter(([npc,item])=>!refuse(npc,item)).map(()=>2));
    assert.equal(logs.length,waits.length);
    const local=fixture({home:giftHome(home),catalog:{product},response:({action,npc,item})=>action==='gift'?reply(Number(npc),Number(item)):undefined});
    await local.run({now:localHour(14),visitorOptions:sharkTimeYardVisitors(rule)});
    assert.deepEqual(local.calls.filter(c=>c.action==='gift').map(c=>[Number(c.npc),Number(c.item)]),calls);
    assert.deepEqual(local.log,logs);
  }
});

test('实装庭院目录按原包品质排序，缺品质的新春汤圆保持目录位置', async () => {
  const config = readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8');
  const garden = JSON.parse(config).SystemConfig.SystemList.find(row => row.module === 'timefarm').timeGarden;
  const catalog = parseTimeGardenConfig(config);
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['initYardConfig', 'getYardIndex', 'yardForbiddenNpcs', 'yardKeepNames', 'yardAbandonKeywords',
    'yardGiftFilter', 'yardPerformGifting', 'yardGiftByHobby', 'yardGiftByRole', 'yardGiftGiving']
    .map(name => functions.find(fn => fn.name === name).source).join('\n');
  const home = giftHome({ ...emptyHome, vt_20006: 1, vt_20007: 1, vt_20012: 1,
    npclist: [{ npc_id: 31, name: '住客', roomid: 1, hobby: 2, giftcount: 0, npc_power: 2 }] });
  const rule = { yard_auto_visitor_tasks: false, yard_auto_claim_favor: false, yard_gift_giving_rule: 2 };

  for (const rejectHighest of [false, true]) {
    const original = [], logs = [];
    const reply = item => rejectHighest && item === 20007 ? { ecode: -1 } : { ecode: 0, [`vt_${item}`]: 0 };
    const yard = { role: [], zptype: {}, zpindex: {} };
    const ready = await runInNewContext(source + '\n(async () => { await initYardConfig(); await getYardIndex(); await yardGiftGiving(); return yard.ready; })()', {
      yard, player: { rule }, Date: class extends Date { constructor() { super(localHour(14) * 1000); } },
      utils: { getJsonConfigElement: (_name, _group, _list, _match, field) => field === 'timeGarden' ? garden : { Hero: [] } },
      ncApi: { timeYardIndex: () => structuredClone(home), timeYardGift(_guest, item) { original.push(item); return reply(item); } },
      addTimeLog: line => logs.push(line), delay() {},
    });
    assert.equal(ready, true);
    assert.equal(yard.product[20007].quality, 4);
    assert.equal(yard.product[20012].quality, undefined);
    assert.deepEqual(original, rejectHighest ? [20007, 20006, 20012] : [20007, 20006]);

    const local = fixture({ home, catalog, response: ({ action, item }) => action === 'gift' ? reply(Number(item)) : undefined });
    await local.run({ now: localHour(14), visitorOptions: sharkTimeYardVisitors(rule) });
    assert.deepEqual(local.calls.filter(({ action }) => action === 'gift').map(({ item }) => Number(item)), original);
    assert.deepEqual(local.log, logs.filter(line => line.startsWith('庭院赠送')));
  }
});

test('赠礼成功逐笔对照原包日志、起始额度与访客列表替换', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const source = readFunctions(bytes).rows.find(fn => fn.name === 'yardPerformGifting').source;
  const npc = {npc_id:31,name:'庭院访客',giftcount:0,npc_power:2,hobby:1,roomid:1};
  const product = {501:{name:'梅花糕',type:1,quality:5}};
  const cases = [
    [{ecode:0,giftcount:1,name:'甲'},{ecode:0}],
    [{ecode:0,giftcount:'0'},{ecode:0}],
    [{ecode:0,giftcount:1,npclist:[{...npc,name:'新记录'}]},{ecode:0,giftcount:0}],
  ];
  for (const replies of cases) {
    const home = {...emptyHome,npclist:[npc],vt_501:2};
    const originalHome = structuredClone(home);
    let issued=0;
    const logs=[],waits=[];
    await runInNewContext(source+"\nyardPerformGifting([501],2,nit,'心愿')",{
      yard:{timeyard:originalHome,product},nit:originalHome.npclist[0],
      ncApi:{timeYardGift(){return structuredClone(replies[issued++]);}},
      addTimeLog:line=>logs.push(line),delay:seconds=>waits.push(seconds),
    });
    assert.deepEqual(waits,[2,2]);
    let submitted=0;
    const local=fixture({home:giftHome(home),catalog:{product},response:({action})=>action==='gift'?replies[submitted++]:undefined});
    await local.run({now:localHour(14),visitorOptions:sharkTimeYardVisitors({yard_auto_visitor_tasks:false,
      yard_auto_claim_favor:false,yard_gift_giving_rule:2})});
    assert.equal(submitted,issued);
    assert.deepEqual(local.log,logs);
  }
});

test('赠礼禁名单按原包解析配置，并按返回编号类型匹配', async () => {
  const bytes=readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions=readFunctions(bytes).rows;
  const source=['yardForbiddenNpcs','yardGiftGiving'].map(name=>functions.find(f=>f.name===name).source).join('\n');
  for(const [setting,first,expected] of [['30，31；33|34',31,32],['30，31；33|34','31',31],[31,31,32],[[30,31],31,32]]){
    const rule={yard_auto_visitor_tasks:false,yard_auto_claim_favor:false,yard_gift_giving_rule:2,yard_forbidden_npcs:setting};
    const home={...emptyHome,vt_501:1,npclist:[first,32].map(npc_id=>({npc_id,roomid:1,hobby:1,giftcount:0,npc_power:1}))};
    const original=[];
    await runInNewContext(source+'\nyardGiftGiving()',{
      Date:class extends Date{constructor(){super(localHour(14)*1000);}},player:{rule},yard:{timeyard:home},
      yardGiftByHobby:n=>{original.push(Number(n.npc_id));return 1;},yardGiftByRole:()=>0,
    });
    assert.deepEqual(original,[expected]);
    const local=fixture({home:giftHome(home),catalog:{product:{501:{type:1,quality:5}}}});
    await local.run({now:localHour(14),visitorOptions:sharkTimeYardVisitors(rule)});
    assert.deepEqual(local.calls.filter(c=>c.action==='gift').map(c=>Number(c.npc)),original);
  }
});

test('庭院赠礼在时段边界直接比较访客的原始房间号', async () => {
  const bytes=readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const source=readFunctions(bytes).rows.find(f=>f.name==='yardGiftGiving').source;
  for(const [at,room,mode,expected] of [
    [localHour(9)-1,undefined,1,[]],[localHour(9),undefined,1,[31]],
    [localHour(13)-1,'0',2,[]],[localHour(13),'0',2,[31]],
    [localHour(13),'0',1,[]],[localHour(9),null,1,[31]],
  ]){
    const npc={npc_id:31,hobby:1,giftcount:0,npc_power:1};
    if(room!==undefined) npc.roomid=room;
    const original=[];
    await runInNewContext(source+'\nyardGiftGiving()',{
      Date:class extends Date{constructor(){super(at*1000);}},yardForbiddenNpcs:()=>[],
      player:{rule:{yard_gift_giving_rule:mode}},yard:{timeyard:{npclist:[npc]}},
      yardGiftByHobby:n=>{original.push(n.npc_id);return 1;},yardGiftByRole:()=>0,
    });
    assert.deepEqual(original,expected);
    const local=fixture({home:giftHome({...emptyHome,vt_501:1,npclist:[npc]}),
      catalog:{product:{501:{type:1,quality:5}}}});
    await local.run({now:at,visitorOptions:sharkTimeYardVisitors({yard_auto_visitor_tasks:false,
      yard_gift_giving_rule:mode,yard_auto_claim_favor:false})});
    assert.deepEqual(local.calls.filter(c=>c.action==='gift').map(c=>Number(c.npc)),original);
  }
});

test('插件赠礼在本地 9 点开始，13 点前只送住客，成功后不扫描下一个 NPC', async () => {
  const catalog = { product: { 501: { type: 1, qulity: 5 } } };
  const home = { ...emptyHome, vt_501: 2, npclist: [
    { npc_id: 31, roomid: 0, hobby: 1, giftcount: 0, npc_power: 1 },
    { npc_id: 32, roomid: 2, hobby: 1, giftcount: 0, npc_power: 1 },
  ] };
  const giftAt = async (hour, minute, mode) => {
    const { calls, run } = fixture({ home:giftHome(home), catalog });
    await run({ now: localHour(hour, minute), visitorOptions: sharkTimeYardVisitors({
      yard_auto_visitor_tasks: false, yard_gift_giving_rule: mode, yard_auto_claim_favor: false,
    }) });
    return calls.filter(({ action }) => action === 'gift').map(({ bodyAct, npc, item }) => [bodyAct, npc, item]);
  };
  const results = await Promise.all([giftAt(8, 59, 2), giftAt(9, 0, 2), giftAt(13, 0, 2), giftAt(13, 0, 1)]);
  assert.deepEqual(results, [[], [['gift', '32', '501']], [['gift', '31', '501']], [['gift', '32', '501']]]);
});

test('赠礼关键词与原包一致：分隔、空白、旧配置和两阶段库存', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['yardAbandonKeywords','yardKeepNames','yardGiftFilter','yardGiftByHobby','yardGiftByRole']
    .map(name => functions.find(fn => fn.name === name).source).join('\n');
  const product = Object.fromEntries(['葡萄酒','薄荷茶','12号糕','梅花糕'].map((name,i) =>
    [501+i,{name,type:1,quality:5-i,needCrop:77,needCropNum:2}]));
  for (const [keep,abandon,initial,expected] of [
    ['葡萄，薄荷；12','',1,[['gift',504]]],
    [' 葡萄, 薄荷 ',12,1,[['gift',502]]],
    [['葡萄','薄荷'],12,0,[['excrop',504],['gift',504]]],
  ]) {
    const rule = {yard_auto_visitor_tasks:false,yard_auto_claim_favor:false,yard_gift_giving_rule:2,
      yard_keep_treasures:keep,yard_abandon_tasks:abandon};
    const npc = {npc_id:31,roomid:1,hobby:1,giftcount:0,npc_power:1};
    const home = {...emptyHome,crop_77:2,npclist:[npc],vt_501:initial,vt_502:initial,vt_503:initial,vt_504:initial};
    const yard = {product,timeyard:structuredClone(home),role:[{value:31,like:[504]}]};
    const original = [];
    const giftLabels = [];
    await runInNewContext(source+'\n(async()=>{await yardGiftByHobby(nit);if(nit.giftcount<nit.npc_power)await yardGiftByRole(nit)})()',{
      player:{rule},yard,nit:yard.timeyard.npclist[0],
      yardProduceNeeded(ids){original.push(['excrop',ids[0]]);yard.timeyard['vt_'+ids[0]]++;},
      yardPerformGifting(ids,_quota,guest,label){original.push(['gift',ids[0]]);giftLabels.push(label);guest.giftcount++;return 1;},
    });
    assert.deepEqual(original,expected);
    const local = fixture({home:giftHome(home),catalog:{product,role:{id31:{likeItems:'37_504_0_0_0_梅花糕_5'}}},
      response:({action}) => action==='excrop'?{ecode:0,vt_504:1,crop_77:0}:undefined});
    await local.run({now:localHour(14),visitorOptions:sharkTimeYardVisitors(rule)});
    assert.deepEqual(local.calls.filter(c=>['gift','excrop'].includes(c.action)).map(c=>[c.action,Number(c.item)]),original);
    assert.deepEqual(local.log.flatMap(line=>line.match(/(?:心愿|喜好)(?=礼)/g) ?? []),giftLabels);
  }
});

test('插件赠礼依次选高品质心愿礼和角色偏好，喜好库存为零时只供奉', async () => {
  const { calls, log, run } = fixture({
    desktop: true,
    home: giftHome({ ...emptyHome, oncegift: 1, fsilver: 1, crop_77: 2, vt_501: 4, vt_502: 4, vt_503: 1, vt_505: 1,
      npclist: [{ npc_id: 30, roomid: 1, hobby: 1, npc_power: 3 },
        { npc_id: 31, roomid: 2, hobby: 1, giftcount: 0, npc_power: 3 }, { npc_id: 32, roomid: 3, hobby: 1, npc_power: 1 }] }),
    catalog: { role: { id31: { likeItems: '37_504_0_0_0_花糕_5' } }, product: {
      501: { name: '保留佳酿', type: 1, quality: 6 }, 502: { name: '避开的酒', type: 1, quality: 6 },
      503: { name: '高品佳酿', type: 1, qulity: 5 }, 504: { name: '花糕', type: 2, needCrop: 77, needCropNum: 2, qulity: 5 },
      505: { name: '低品佳酿', type: 1, qulity: 3 },
    } },
    response: ({ action, item }) => action === 'gift' && item === '503' ? { ecode: 0, vt_503: 0 } : undefined,
  });
  await run({ now: localHour(14), autoClaimBadge: false, giftOptions: { autoTimeFriend: true }, visitorOptions: sharkTimeYardVisitors({
    yard_auto_visitor_tasks: false, yard_auto_claim_favor: false, yard_gift_giving_rule: 2,
    yard_forbidden_npcs: '30', yard_keep_treasures: '保留', yard_abandon_tasks: '避开',
  }) });
  assert.deepEqual(calls.map(({ action, bodyAct, item, npc }) => [action, bodyAct, item, npc]), [
    ['index', null, null, null], ['gift', 'gift', '503', '31'], ['gift', 'gift', '505', '31'],
    ['excrop', 'excrop', '504', null],
  ]);
  assert.equal(log.at(-1), '庭院供奉：神[77x2 → 花糕]成功');
});

test('访客好感奖励按原包逐人逐档检查，拒绝后继续并按包裹记录成功日志', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions = readFunctions(bytes).rows;
  const source = ['getYardIndex','yardFavorRewards'].map(name=>functions.find(fn=>fn.name===name).source).join('\n');
  const thresholds = [5,10,20,30];
  const home = {...emptyHome,npclist:[
    {npc_id:32,name:'甲',favor_lv:30,favor_flag:'2'},
    {npc_id:31,favor_lv:10,favor_flag:1},
  ]};
  function reply(npc,tier){
    if(npc===31) return {ecode:0,pkg:[]};
    if(tier===1) return {ecode:-1};
    return {ecode:0,pkg:tier===3?[{name:'花糕',id:502,num:2},{name:'',id:503,num:1}]:{id:504,num:1}};
  }
  const calls=[],logs=[],waits=[];
  await runInNewContext(source+'\n(async()=>{await getYardIndex();await yardFavorRewards()})()',{
    yard:{roleHanGandu:thresholds},delay:seconds=>waits.push(seconds),
    addTimeLog:line=>logs.push(line),ncApi:{timeYardIndex:()=>structuredClone(home),timeYardDrawFavor(tier,npc){calls.push([npc,tier]);return reply(npc,tier);}},
  });
  assert.deepEqual(calls,[[31,2],[32,1],[32,3],[32,4]]);
  assert.equal(logs.shift(),'时光庭院信息获取成功');
  assert.deepEqual(logs,['庭院undefined好感度10奖励领取成功','庭院甲好感度20奖励领取成功，获得[花糕x2 503x1]','庭院甲好感度30奖励领取成功']);
  assert.deepEqual(waits,[2,2,2]);
  const local=fixture({home,catalog:{roleHanGandu:thresholds},response:({action,npc,gift})=>
    action==='drawfavor'?reply(Number(npc),Number(gift)):undefined});
  await local.run({visitorOptions:sharkTimeYardVisitors({yard_auto_visitor_tasks:false,yard_gift_giving_rule:0,yard_auto_claim_favor:true})});
  assert.deepEqual(local.calls.filter(c=>c.action==='drawfavor').map(c=>[Number(c.npc),Number(c.gift)]),calls);
  assert.deepEqual(local.log,logs);
});

test('好感档位与原包的等级转换和十六位补零一致', async () => {
  const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const source = readFunctions(bytes).rows.find(fn=>fn.name==='yardFavorRewards').source;
  const thresholds = Array.from({length:20},(_,i)=>i+1);
  const local = new DesktopTimeYard();
  for (const [level,flag] of [[' 3.5 ','0x2'],[20,undefined],[20,'invalid'],[20,-2],[20,'0005'],[20,65536],['',0]]) {
    const original = [];
    await runInNewContext(source+'\nyardFavorRewards()',{
      yard:{roleHanGandu:thresholds,timeyard:{npclist:[{npc_id:7,favor_lv:level,favor_flag:flag}]}},
      ncApi:{timeYardDrawFavor(tier){original.push(tier);return {ecode:-1};}},
    });
    assert.deepEqual(local.pluginFavorTiers(7,level,flag,{roleHanGandu:thresholds}),original);
    if(flag==='0x2') assert.deepEqual(original,[1,3]);
    if(flag===undefined) assert.deepEqual(original,thresholds.slice(0,17));
  }
});

test('同轮赠礼替换访客列表时好感领奖沿用新列表顺序', async () => {
  const bytes=readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc',import.meta.url));
  const functions=readFunctions(bytes).rows;
  const source=['getYardIndex','yardGiftGiving','yardGiftByHobby','yardGiftByRole','yardGiftFilter','yardForbiddenNpcs',
    'yardKeepNames','yardAbandonKeywords','yardPerformGifting','yardFavorRewards','yardSnapshot'].map(name=>functions.find(f=>f.name===name).source).join('\n');
  const visitors=[31,32].map(npc_id=>({npc_id,name:String(npc_id),giftcount:0,npc_power:1,favor_lv:1,favor_flag:0}));
  const home={...emptyHome,npclist:visitors,vt_501:1,roomlist:[{roomid:2,vistorid:32,vistorhobby:1}]};
  const rule={yard_auto_visitor_tasks:false,yard_gift_giving_rule:1,yard_auto_claim_favor:true};
  const product={501:{type:1,quality:1,name:'酒'}};
  const original=[], expectedSnapshots=[];
  const status={time:{yard:{}}};
  const replacement=visitors.map(n=>({...n,hobby:3}));
  await runInNewContext(source+'\n(async()=>{await getYardIndex();snapshot();await yardGiftGiving();await yardFavorRewards();snapshot()})(); function snapshot(){yardSnapshot(true);capture();}',{
    Date:class extends Date{constructor(){super(localHour(14)*1000);}},player:{rule},yard:{product,role:[],roleHanGandu:[1],hzinfo:{},mbxzinfo:{}},
    pluginStatus:status,time:{getTime:()=>now},YARD_HOBBY:{1:'酒',3:'茶'},YARD_QUALITY:{},
    capture:()=>expectedSnapshots.push(structuredClone(status.time.yard.npcs)),
    addTimeLog(){},delay(){},ncApi:{timeYardIndex:()=>structuredClone(home),timeYardGift(id){
      original.push(['gift',id]);return {ecode:0,npclist:structuredClone(replacement)};
    },timeYardDrawFavor(tier,id){original.push(['drawfavor',id]);return {ecode:0};}},
  });
  assert.deepEqual(original,[['gift',32],['drawfavor',31],['drawfavor',32]]);
  const local=fixture({home,catalog:{product,roleHanGandu:[1]},response:({action})=>
    action==='gift'?{ecode:0,npclist:replacement}:undefined});
  const actualSnapshots=[];
  await local.run({now:localHour(14),visitorOptions:sharkTimeYardVisitors(rule),onPluginHome:s=>actualSnapshots.push(s.visitors.npcs)});
  assert.deepEqual(expectedSnapshots.map(snapshot=>snapshot.map(n=>[n.name,n.hobby])),[
    [['32','酒'],['31','-']],[['31','茶'],['32','茶']],
  ]);
  assert.deepEqual(actualSnapshots,expectedSnapshots);
  assert.deepEqual(local.calls.filter(c=>c.npc!==null).map(c=>[c.action,Number(c.npc)]),original);
});

for (const stale of [true, false]) {
  test('好感礼的次轮按首页领取标记执行：' + (stale ? '旧标记' : '新标记'), async () => {
    const bytes = readFileSync(new URL('../../../_shark/农•时光[番茄]@0.0.1/src/plantEngine.jsc', import.meta.url));
    const functions = readFunctions(bytes).rows;
    const source = ['getYardIndex', 'yardFavorRewards'].map(name => functions.find(fn => fn.name === name).source).join('\n');
    const catalog = { roleHanGandu: [1, 10, 20, 30, 40] };
    const visitorOptions = sharkTimeYardVisitors({ yard_auto_visitor_tasks: false, yard_gift_giving_rule: 0 });
    function server() {
      const received = new Set([1, 3]);
      const trace = [];
      let stock = 0;
      return {
        trace, stock: () => stock,
        index() {
          const flag = stale ? 5 : [...received].reduce((mask, tier) => mask | (1 << (tier - 1)), 0);
          trace.push(['index', flag]);
          return { ...emptyHome, npclist: [{ npc_id: '031', name: '甲', favor_lv: 30, favor_flag: String(flag) }] };
        },
        draw(tier, npc) {
          assert.equal(npc, '031');
          const code = received.has(tier) ? -200 : 0;
          trace.push(['drawfavor', tier, code]);
          if (code !== 0) return { ecode: code, direction: '奖励已领取' };
          received.add(tier);
          stock += 2;
          return { ecode: 0, pkg: [{ name: '花糕', num: 2 }] };
        },
      };
    }
    const original = server(), originalLog = [];
    await runInNewContext(source + '\n(async()=>{for(let i=0;i<2;i++){await getYardIndex();await yardFavorRewards()}})()', {
      yard: { ...catalog }, delay() {},
      addTimeLog: message => { if (message.includes('奖励领取成功')) originalLog.push(message); },
      ncApi: { timeYardIndex: original.index, timeYardDrawFavor: original.draw },
    });
    const local = server();
    const { run, log, yard } = fixture({ catalog, response: ({ action, gift, npc }) => {
      if (action === 'index') return local.index();
      if (action === 'drawfavor') return local.draw(Number(gift), npc);
    } });
    await run({ visitorOptions });
    assert.deepEqual(yard.pluginFavorTiers(31, 30, '5', catalog), []);
    await run({ visitorOptions, force: true });
    assert.deepEqual(local.trace, original.trace);
    assert.deepEqual(local.trace, [
      ['index', 5], ['drawfavor', 2, 0], ['drawfavor', 4, 0],
      ['index', stale ? 5 : 15], ...(stale ? [['drawfavor', 2, -200], ['drawfavor', 4, -200]] : []),
    ]);
    assert.deepEqual(log, originalLog);
    assert.equal(log.length, 2);
    assert.equal(local.stock(), original.stock());
    assert.equal(local.stock(), 4);
  });
}

test('插件赠礼写入结果未知时暂停后续赠礼与好感领奖', async () => {
  const { calls, run } = fixture({
    home: giftHome({ ...emptyHome, vt_501: 2, npclist: [{ npc_id: 31, roomid: 2, hobby: 1, npc_power: 2, favor_lv: 20 }] }),
    catalog: { roleHanGandu: [10], product: { 501: { type: 1 } } },
    response: ({ action }) => action === 'gift' ? {} : undefined,
  });
  assert.ok(await run({ now: localHour(14), visitorOptions: sharkTimeYardVisitors({}) }));
  assert.deepEqual(calls.map(({ action }) => action), ['index', 'gift']);
});
