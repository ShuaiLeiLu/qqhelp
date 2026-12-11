import assert from 'node:assert/strict';
import { mkdtempSync, readFileSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { setTimeout as wait } from 'node:timers/promises';
import JSON5 from 'json5';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { loadOptions, openDb, upsertAccount } from '../src/db.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';

const plugin = sharkPluginById('农•功能[番茄]@0.0.1');
const manifest = JSON5.parse(readFileSync(new URL('../../../_shark/'+plugin.dir+'/shark.json5', import.meta.url),'utf8'));
assert.equal(manifest.restart, 'newday');
const boundary = Date.parse('2026-12-10T00:00:01+08:00');
const tomorrow = boundary + 86400000;

function fixture(t, rule, reply = () => ({ ecode:0 })) {
  const dir = mkdtempSync(join(tmpdir(),'shark-01-newday-'));
  const db = openDb(dir);
  const account = upsertAccount('900000017','重载回放');
  // Plugin delays use unref timers in the app; keep this standalone test alive.
  const keepAlive = setInterval(()=>{},60000);
  t.after(()=>{ clearInterval(keepAlive); db.close(); rmSync(dir,{recursive:true,force:true}); });
  const clock = { wall:boundary-2000, business:boundary-2000 };
  t.mock.method(Date,'now',()=>clock.wall);
  const session = { qq:account.qq, uId:'10', loggedIn:true, now:()=>clock.business,
    farmNow:()=>clock.business, authMode:()=>'oauth' };
  const calls=[];
  const cgi = { setPacing(){}, async callShark(domain,path,params) {
    calls.push({domain,path,params});
    return {ok:true,data:await reply(path,params),message:'ok'};
  } };
  const saved = {enabled:true,rule};
  const worker = new AccountWorker(account.id,session,cgi,{hiveLevel:()=>undefined}, {push(){}},
    {...FARM_DEFAULTS}, {...RANCH_DEFAULTS}, {...GLOBAL_DEFAULTS}, undefined, undefined, ()=>({[plugin.id]:saved}));
  let allowed=true;
  worker.workGate=()=>()=>allowed;
  return {worker,clock,calls,saved,account,session,allow:value=>{allowed=value;},
    scan:()=>worker.scanSharkFarmFunctions(),panel:()=>worker.farmPluginAction('status')};
}

test('01 空规则照常装载：工作及授权门控、截止前 1ms、等值与同毫秒重入', async t=>{
  const f=fixture(t,{});
  f.saved.enabled=false; await f.scan(); assert.equal(f.worker.farmPluginRestartAt,undefined);
  f.saved.enabled=true; f.allow(false); await f.scan(); assert.equal(f.worker.farmPluginRestartAt,undefined);
  f.allow(true); f.session.loggedIn=false; await f.scan(); assert.equal(f.worker.farmPluginRestartAt,undefined);
  // scheduleLoops invokes this immediately on start and then every 20 seconds.
  f.session.loggedIn=true; f.worker.farmPluginTick();
  const first=f.worker.farmPlugin; assert.ok(first); assert.equal(f.worker.farmPluginRestartAt,boundary);
  f.clock.business+=3600000; // The business date has already changed.
  f.clock.wall=boundary-1; await f.scan(); await f.panel(); assert.equal(f.worker.farmPlugin,first);
  f.worker.farmPluginRetryAt=f.clock.business/1000+600;
  f.clock.wall=boundary; await f.scan();
  const second=f.worker.farmPlugin; assert.notEqual(second,first); assert.equal(f.worker.farmPluginRetryAt,0);
  assert.equal(f.worker.farmPluginRestartAt,tomorrow);
  await Promise.all([f.scan(),f.panel(),f.worker.runSharkPluginNow(plugin.id)]);
  assert.equal(f.worker.farmPlugin,second); assert.deepEqual(f.calls,[]);
});

test('01 凌晨首秒装载以及工作休息后恢复，只在允许时重建一次', async t=>{
  const f=fixture(t,{});
  f.clock.wall=boundary-1; await f.scan();
  const first=f.worker.farmPlugin;
  assert.equal(f.worker.farmPluginRestartAt,tomorrow);
  f.clock.wall=boundary; await f.scan(); assert.equal(f.worker.farmPlugin,first);
  f.clock.wall=tomorrow; f.allow(false); await f.scan(); assert.equal(f.worker.farmPlugin,first);
  f.clock.wall+=3*86400000; f.allow(true); await f.scan();
  const after=f.worker.farmPlugin; assert.notEqual(after,first);
  assert.equal(f.worker.farmPluginRestartAt,f.clock.wall+86400000);
  await f.scan(); assert.equal(f.worker.farmPlugin,after);
});

test('01 巡检保留包裹严格开启和商店仅显式关闭的规则', async t=>{
  const f=fixture(t,{
    pkg_auto_open:true, enable_stat:false, stat_charm:true, stat_charm_hour:0,
    stat_surprise:false,stat_family:false,stat_fish:false,stat_mbfamily:false,stat_seed:false,
    stat_pasture:false,stat_pfamtask:false,stat_wishstar:false,
  }, path=>path==='cgi_multipkg' ? {ecode:0,item:[]} : {ecode:0,pkg:[]});
  await f.scan();
  assert.deepEqual(f.calls.map(c=>c.path),['cgi_multipkg']);

  f.saved.rule.pkg_auto_open='true';
  await f.scan();
  assert.equal(f.calls.length,1);
  f.saved.rule.pkg_auto_open=true;
  await f.scan();
  assert.deepEqual(f.calls.map(c=>c.path),['cgi_multipkg','cgi_multipkg']);

  f.saved.rule.pkg_auto_open=false;
  f.saved.rule.enable_stat=0;
  f.clock.business=boundary;
  await f.scan();
  assert.deepEqual(f.calls.map(c=>c.path),['cgi_multipkg','cgi_multipkg','act_vipland_shop']);
});

test('01 宿主重载恢复四条共享扫描与独立包裹查询，业务时钟保持冻结', async t=>{
  const f=fixture(t,{enable_transport:true,enable_bee:true,enable_sfm:true,enable_fish:true,pkg_auto_open:true},
    path=>path==='cgi_multipkg'?{ecode:0,item:[]}:{ecode:-1,direction:'未开放'});
  const markers=['cgi_farm_order_index','cgi_farm_hive_index','cgi_farm_essence','cgi_fish_index','cgi_multipkg'];
  const counts=()=>markers.map(key=>f.calls.filter(c=>c.path===key).length);
  await f.scan(); assert.deepEqual(counts(),[1,1,1,1,1]);
  f.clock.wall=boundary-1; await f.scan(); assert.deepEqual(counts(),[1,1,1,1,1]);
  f.clock.wall=boundary; await Promise.all([f.scan(),f.scan()]); await f.scan();
  assert.deepEqual(counts(),[2,2,2,2,2]);
  f.clock.business+=10*60000; await f.scan(); // Only transport and hive are due.
  assert.deepEqual(counts(),[3,3,2,2,2]);
});

for (const [module, runner, enabled, interval, originalName, file, defaultMinutes] of [
  ['transport', 'sharkTransport', 'enable_transport', 'om_interval', 'Transport', 'transport', 10],
  ['sfm', 'sharkSeedEssence', 'enable_sfm', 'sfm_interval', 'SeedFuse', 'seedFuse', 30],
  ['bee', 'sharkHive', 'enable_bee', 'hive_interval', 'Bee', 'bee', 10],
  ['fish', 'sharkFish', 'enable_fish', 'fish_interval', 'Fish', 'fish', 60],
]) test('01 共享扫描按原函数的轮末时钟和规则值运行：' + module, async t => {
  const rule = { [enabled]: true, [interval]: '0.5' };
  const f = fixture(t, rule);
  const artifact = readFunctions(readFileSync(new URL('../../../_shark/' + plugin.dir + '/src/farm/' + file + '.jsc', import.meta.url)));
  const fn = artifact.rows.find(r => r.name === 'run' + originalName + 'Auto').source;
  const start = f.clock.business;
  let originalClock = start;
  const originalCalls = [], localCalls = [];
  const original = runInNewContext('(' + fn + ')', {
    player: { rule }, pluginStatus: { other: { [module]: { lastTime: 0 } } },
    timestamp: () => Math.floor(originalClock / 1000),
    ['pass' + originalName]() { originalCalls.push(originalClock); originalClock += 5000; },
  });
  f.worker[runner].pass = async () => {
    localCalls.push(f.clock.business);
    f.clock.business += 5000;
    return { ok: true, actions: 0, summary: '处理完成' };
  };
  const defaultDue = 46 + defaultMinutes * 60;
  for (const [seconds, value] of [[0, '0.5'], [34, '0.5'], [35, '0.5'], [41, -1], [47, 0],
    [defaultDue - 1, '无效'], [defaultDue, '无效']]) {
    f.clock.business = originalClock = start + seconds * 1000;
    rule[interval] = value;
    await original();
    await f.scan();
    assert.deepEqual(localCalls, originalCalls);
  }
  assert.deepEqual(localCalls.map(ms => (ms - start) / 1000), [0, 35, 41, defaultDue]);
});

test('01 在途兑换先结算，新实例同日再请求；业务端只发一份点券', async t=>{
  const entered=Promise.withResolvers(), release=Promise.withResolvers();
  let credited=0;
  const f=fixture(t,{enable_exchange:true,exchangeCoupon:1,enable_xiaoxian:true,getMoney:true},async path=>{
    if(path==='cgi_farm_money_coupon_change'){
      entered.resolve(); await release.promise;
      if(credited) return {ecode:-1,direction:'今日已兑换'};
      credited+=3;
    }
    return {ecode:0,money:1};
  });
  const run=f.worker.runSharkPluginNow(plugin.id);
  await Promise.race([entered.promise,run.then(()=>assert.fail('未发起兑换'))]);
  const first=f.worker.farmPlugin;
  try {
    f.clock.wall=boundary;
    await f.scan(); await f.panel();
    assert.equal(f.worker.farmPlugin,first);
    assert.deepEqual(f.calls.map(c=>c.path),['cgi_farm_money_coupon_change']);
  } finally {release.resolve();}
  assert.equal((await run).ok,true);
  const cache=loadOptions(f.account.id,'farmPlugin01',{data:{}});
  assert.equal(cache.data.exchange_coupon_done,undefined);
  await f.scan(); await f.scan();
  assert.notEqual(f.worker.farmPlugin,first);
  assert.deepEqual(f.calls.map(c=>c.path),['cgi_farm_money_coupon_change','cgi_farm_sx_get_money','cgi_farm_money_coupon_change','cgi_farm_sx_get_money']);
  assert.equal(credited,3);
  assert.equal((await f.panel()).states.xiaoxian.logs.length,1);
});

test('01 手动兑换先回 started，后台兑换结算后才允许重载', async t => {
  const entered = Promise.withResolvers(), release = Promise.withResolvers();
  const f = fixture(t,{enable_exchange:true,exchangeCoupon:1}, async path => {
    assert.equal(path,'cgi_farm_money_coupon_change');
    entered.resolve();
    await release.promise;
    return {ecode:0,money:1};
  });
  assert.deepEqual(await f.worker.farmPluginAction('start','bad-key'),{ok:false,msg:'未知模块'});
  assert.deepEqual(await f.worker.farmPluginAction('start','exchange'),{ok:true,started:true});
  const first = f.worker.farmPlugin;
  try {
    await entered.promise;
    f.clock.wall = boundary;
    assert.equal((await f.panel()).states.exchange.running,true);
    assert.equal(f.worker.farmPlugin,first);
  } finally { release.resolve(); }
  for (let i=0; i<100 && f.worker.farmPluginCalls; i++) await wait(50);
  assert.equal(f.worker.farmPluginCalls,0);
  await f.panel();
  assert.notEqual(f.worker.farmPlugin,first);
  assert.equal(f.calls.length,1);
});

test('01 手动点击关闭的运输模块后，重新启用会立即按新库存交单', async t => {
  const rule = { enable_transport: true, om_type: [1], om_currency: [39], om_interval: 60 };
  let fruit = 4;
  const arrival = Math.floor((boundary - 2000) / 1000) - 5;
  const f = fixture(t, rule, (path, params) => {
    if (path === 'cgi_farm_order_index') return { ecode: 0, info: [{
      level: 1, timestamp: arrival, condition: [{ type: 5, itemid: 50, num: 2 }], reward: [{ type: 39, num: 1 }],
    }] };
    if (path === 'cgi_farm_getusercrop') return { ecode: 0, crop: [{ cId: 50, amount: fruit }] };
    if (path === 'cgi_farm_work_productList') return { ecode: 0, product: [] };
    assert.equal(path, 'cgi_farm_order_commit');
    assert.deepEqual(params, { level: 1 });
    assert.ok(fruit >= 2);
    fruit -= 2;
    return { ecode: 0 };
  });
  const originalFile = name => readFunctions(readFileSync(new URL('../../../_shark/' + plugin.dir + '/src/' + name, import.meta.url)));
  const originalScan = originalFile('farm/transport.jsc').rows.find(row => row.name === 'runTransportAuto').source;
  const originalStart = originalFile('handle.jsc').rows.find(row => row.offset === 2109).source;
  const originalState = { running: false, lastTime: 0 };
  let originalPasses = 0;
  const reference = runInNewContext(originalScan + '\nconst OTHER_RUNNERS = { transport: runTransportAuto };\n' +
    '({scan: runTransportAuto, start: (' + originalStart + ')})', {
    player: { rule }, pluginStatus: { other: { transport: originalState } },
    timestamp: () => Math.floor(f.clock.business / 1000), passTransport() { originalPasses++; },
    logger: { error: assert.fail },
  });
  const localScans = () => f.calls.filter(call => call.path === 'cgi_farm_order_index').length;
  const scan = async () => {
    await reference.scan();
    await f.scan();
    assert.equal(localScans(), originalPasses);
  };
  await scan();
  assert.equal(fruit, 2);
  f.clock.business += 1000;
  await scan();
  assert.equal(localScans(), 1);

  rule.enable_transport = false;
  assert.equal((await reference.start({ module: 'transport' })).started, true);
  assert.equal((await f.worker.farmPluginAction('start', 'transport')).started, true);
  assert.equal((await f.panel()).states.transport.lastTime, originalState.lastTime);
  assert.equal(localScans(), 1);

  rule.enable_transport = true;
  await scan();
  assert.equal(localScans(), 2);
  assert.equal(fruit, 0);
  await scan();
  assert.equal(localScans(), 2);
});

for (const elapsed of [10,11]) test('01 后台商店结算后第'+elapsed+'秒心跳，重载只恢复已输出快照', async t=>{
  const entered=Promise.withResolvers(), release=Promise.withResolvers();
  const f=fixture(t,{stat_charm:true,stat_charm_hour:23},async path=>{
    assert.equal(path,'act_vipland_shop');
    entered.resolve(); await release.promise;
    return {ecode:0,pkg:[{name:'物品甲',p:7}]};
  });
  f.clock.business-=60000; // Both new instances observe the same 23:00 business slot.
  await f.worker.farmPluginAction('sync');
  await entered.promise;
  const first=f.worker.farmPlugin;
  try {
    f.clock.wall=boundary;
    await f.scan();
    assert.equal((await f.panel()).stat.running,true);
    assert.equal(f.worker.farmPlugin,first);
  } finally { release.resolve(); }
  // The original shop call waits two seconds on first-attempt success.
  for(let i=0;i<100 && first.shopSyncing();i++) await wait(50);
  assert.equal(first.shopSyncing(),false);
  let tick;
  t.mock.method(globalThis,'setInterval',(callback,ms)=>{
    assert.equal(ms,1000); tick=callback; return {unref(){}};
  });
  f.worker.startDesktopFarmCalendar();
  f.clock.business+=elapsed*1000;
  tick();
  const saved=loadOptions(f.account.id,'farmPlugin01',{data:{}});
  assert.equal(Boolean(saved.data.shopstat_pool),elapsed===11);
  const status=await f.panel();
  assert.notEqual(f.worker.farmPlugin,first);
  assert.equal(status.stat.syncCount,elapsed===11?1:0);
  assert.equal(status.pool.pools.charm[0]?.seen,elapsed===11?1:undefined);
  f.saved.rule.enable_stat=true;
  await f.scan();
  assert.equal(f.calls.length,elapsed===11?1:2);
});

test('01 手动整包入口到期只重建一次，手动各轮仍向业务端尝试兑换', async t=>{
  const f=fixture(t,{enable_exchange:true,exchangeCoupon:1});
  const run=()=>f.worker.runSharkPluginNow(plugin.id);
  assert.equal((await run()).ok,true);
  const first=f.worker.farmPlugin;
  f.clock.wall=boundary-1; await run(); assert.equal(f.worker.farmPlugin,first);
  f.clock.wall=boundary; await run();
  const second=f.worker.farmPlugin; assert.notEqual(second,first);
  await run(); assert.equal(f.worker.farmPlugin,second);
  assert.deepEqual(f.calls.map(c=>c.path),Array(4).fill('cgi_farm_money_coupon_change'));
});
