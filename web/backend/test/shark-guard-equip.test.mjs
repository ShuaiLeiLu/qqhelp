import { sharkHostRestartAt } from '../src/shark/hostRestart.ts';
import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { CgiClient } from '../src/qq/cgi.ts';
import { QqSession } from '../src/qq/session.ts';
import { writeAccountAuthFiles } from '../src/qq/authStore.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { createHash } from 'node:crypto';
import { runInNewContext } from 'node:vm';
import { executeNativeModuleAction, fetchNativeModuleSnapshot } from '../src/workers/nativeSubsystems.ts';
import { guardEquipNames } from '../src/workers/modules/guardEquipNames.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { logGuardStartup, parseGuardExcludeQualities, reloadGuardWhenIdle, resetGuardSnapshot } from '../src/workers/modules/guardEquip.ts';
import { gemPanelSnapshot } from '../src/workers/modules/gemSynth.ts';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';

const dir = new URL('../../../_shark/守卫装备管理[佚名]@1.0.0/', import.meta.url);
const bytes = readFileSync(new URL('main.jsc', dir));
assert.equal(createHash('sha256').update(bytes).digest('hex'), '5579120cc3792ab7286a65416dceef57ab008c325f77334a35d9cd6cbdd3cc29');
const decoded = bytes.map(b => b ^ 123);
test('07 正式目录、SPZ 和解包清单的默认值一致', () => {
  const manifest = JSON.parse(readFileSync(new URL('shark.json5',dir),'utf8'));
  const catalog = sharkPluginById('守卫装备管理[佚名]@1.0.0');
  const archive = readFileSync(new URL('../../../shark-plugins/守卫装备管理[佚名]@1.0.0.spz',import.meta.url));
  assert.equal(createHash('sha256').update(archive).digest('hex'),catalog.sha256);
  assert.deepEqual(catalog.defaultRule,manifest['default-rule']);
  assert.deepEqual(catalog.defaultRule,{enable:false,pluginVersion:'1.0.0',excludeQualities:[]});
  assert.deepEqual([catalog.restart,catalog.order,catalog.version],[manifest.restart,manifest.order,manifest.version]);
});
function fn(offset) {
  const source = decoded.subarray(offset).toString().replaceAll('\r', '');
  return source.slice(0, source.indexOf('\n}') + 2);
}
const declarations = [6476,7192,8604,9373,10202,10581,11206,12294,12957,14241,15475,15874,16717,17764,19911,32440].map(fn).join('\n');
test('07 专属启动记录按原顺序显示旧规则的重复项与未命名品质', async () => {
  const f = fixture('ok'), originalLogs = [];
  const rule = {excludeQualities:'2，2 普通 1.5'};
  await runInNewContext(declarations+'\nrunMain()', { Model:{log:m=>originalLogs.push(m)}, player:{rule},
    QUALITY_NAMES:{1:'普通',2:'精良',3:'史诗'} });
  logGuardStartup(f.ctx,rule);
  assert.deepEqual(f.logs,originalLogs);
  assert.deepEqual(f.trace,[]);
});
const handlers = { guard_equip: 23983, guard_unequip_one: 25127, guard_unequip_hero: 26907, guard_unequip_all: 28726, guard_equip_one: 30691 };
function fixture(mode) {
  const trace = [], delays = [], logs = [];
  const heroes = [{ heroIndex: 2, heroId: 2, heroLevel: 7 }, { heroIndex: 3, nickName: '昵称' }];
  const equip = [11,12,13].map((equipIndex,i) => ({ equipIndex, heroIndex: [2,3,0][i], equipType: i + 1, quality: 2, name: '装备' + equipIndex }));
  let writes = 0, reads = 0;
  function call(url, data) {
    trace.push([url, {...data}]);
    if (data.act === '2010058') return { code: 1, hero: structuredClone(heroes) };
    if (data.act === '2010039') {
      if (mode === 'limited' && reads++ <= 2) return { ecode: '-9982' };
      if (mode === 'badVerify' && writes) return { ecode: -8 };
      return { code: 1, equip: structuredClone(equip) };
    }
    assert.equal(data.act, '2010040');
    writes++;
    if (mode === 'fail' || (mode === 'retry' && writes < 3)) return { code: 0 };
    if (mode === 'partial' && data.equipindex === 11) return { code: 1, ecode: -9, msg: '装备仍受保护' };
    if (mode === 'throws' && writes === 1) throw Error('transport');
    if (mode !== 'unchanged') equip.find(e => e.equipIndex === data.equipindex).heroIndex = data.op === 1 ? 0 : data.heroindex;
    return mode === 'partial' ? { code: 0, ecode: '0' } : { code: 1 };
  }
  const ctx = { uId: 'fixture', qq: 'owner', log(ch, s) { logs.push(s); }, farm: {},
    noteAction() {}, onAuthExpired() {}, cgi: { callShark(ch,path,data) { return { data: call('{!' + ch + '}' + path,data) }; } } };
  return { trace, delays, ctx, call, logs, equip };
}
function packaged(f, action, params, timing = {}) {
  f.model ??= { heroList: [], equipList: [], log(s) { f.logs.push(s); } };
  return runInNewContext(declarations + '\n(' + fn(handlers[action]) + ')(params)', {
    params, player: { version: '', rule: {} }, Model: f.model,
    request: ({url,data}) => f.call(url,data), withTimeout: p => p, raceTaskTimeout: p => p,
    delay: s => { f.delays.push(s * 1000); }, HERO_NAMES: guardEquipNames, QUALITY_NAMES: {}, SLOT_NAMES: {},
    SAFE_MODE: false, REQ_TIMEOUT: 10, TASK_TIMEOUT: 120, MAX_RETRY: 3, RETRY_DELAY: 2, BATCH_DELAY: 2, UNEQUIP_OP: 1,
    ...timing,
  });
}
test('07 换装与 08 守卫宝石快照共用库存，读到空装备时保留旧计数', async t=>{
  t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
  const image=readFileSync(new URL('../../../_shark/宝石合成[佚名]@1.1.0/main.jsc',import.meta.url));
  assert.equal(createHash('sha256').update(image).digest('hex'),'481ec19d1aa55f18fa536c963873b361b1409f030e1fed977ed19f2d4d49fede');
  const rows=readFunctions(image).rows;
  const helpers=['embedHero','getHeroEquips','updateEquipGemSnapshot','equipPriority']
    .map(name=>rows.find(r=>r.name===name).source).join('\n');
  const match=rows.find(r=>r.source?.startsWith('(eq, heroIndex) =>')).source;
  const ignore=rows.find(r=>r.source?.startsWith('(eq, fromPanel) =>')).source;
  async function replay(reference,primeCache) {
    const f=fixture('ok'), model={equipGems:{},log(){}}, snapshots=[], reads=[];
    const gems=[[2786,2787],[2793],[2800]];
    f.equip.forEach((item,i)=>{item.gem=gems[i].slice();});
    const query=hero=>{
      reads.push(hero);
      return {code:1,equip:structuredClone(f.equip.filter(item=>item.heroIndex===hero))};
    };
    const send=f.ctx.cgi.callShark;
    f.ctx.cgi.callShark=(channel,path,data)=>path==='magicquery?act=2010039' && data.heroindex!=null && data.act==null
      ? {ok:true,data:query(data.heroindex)} : send(channel,path,data);
    reloadGuardWhenIdle(f.ctx.cgi,()=>{});
    async function inspect(hero) {
      if (reference) {
        const result=await runInNewContext(helpers+'\nconst matchHero='+match+'; const isIgnored='+ignore+
          '; embedHero(hero,1,false,true)',{hero,Model:model,heroEquipQueryReq:query,
          QUALITY_ORDER:{},NAME_ORDER:[],ID_INFO:{2786:{},2787:{},2793:{},2800:{}}});
        assert.equal(result,0);
      } else {
        const result=await executeNativeModuleAction('mp_gem_yanling','gem_embed_all',f.ctx,{heroIndex:hero});
        assert.ok(result.ok,result.message);
        assert.equal(result.actions,0);
      }
      snapshot();
    }
    function snapshot() {
      const counts=reference?model.equipGems:gemPanelSnapshot(f.ctx.cgi).equipGems;
      snapshots.push({...counts});
    }
    async function move(action,equipIndex,heroIndex) {
      const params={equipIndex,heroIndex};
      if (reference) assert.ok(!await packaged(f,action,params));
      else assert.ok((await executeNativeModuleAction('mp_equip',action,f.ctx,params)).ok);
      snapshot();
    }
    if (primeCache) await inspect(2);
    await move('guard_unequip_one',11,2);
    await inspect(2);
    await move('guard_equip_one',11,3);
    await inspect(3);
    await move('guard_equip_one',13,2);
    await inspect(2);
    return {snapshots,reads,trace:f.trace,stock:f.equip.map(e=>[e.equipIndex,e.heroIndex,e.gem])};
  }
  for (const primeCache of [true,false]) {
    const reference=await replay(true,primeCache);
    assert.deepEqual(await replay(false,primeCache),reference);
    assert.deepEqual(reference.reads,primeCache?[2,2,3,2]:[2,3,2]);
    assert.deepEqual(reference.snapshots,primeCache
      ? [{2:2},{2:2},{2:2},{2:2},{2:2,3:3},{2:2,3:3},{2:1,3:3}]
      : [{},{},{},{3:3},{3:3},{2:1,3:3}]);
    assert.deepEqual(reference.stock,[[11,3,[2786,2787]],[12,3,[2793]],[13,2,[2800]]]);
  }
});

for (const firstDelayEndsAt of [109999,110000]) {
  test('批量循环在 '+firstDelayEndsAt+' 毫秒重新判断下一件，和原包同轨', async t => {
    const orig = fixture('ok'), local = fixture('ok');
    let clock = 0;
    const advance = () => { clock = clock === 0 ? firstDelayEndsAt : 112000; };
    await packaged(orig,'guard_unequip_all',{}, {Date:{now:()=>clock}, delay:advance});
    clock = 0;
    t.mock.method(Date,'now',()=>clock);
    t.mock.method(globalThis,'setTimeout',cb=>{advance();queueMicrotask(cb);});
    const result = await executeNativeModuleAction('mp_equip','guard_unequip_all',local.ctx,{});
    assert.equal(result.actions,firstDelayEndsAt < 110000 ? 2 : 1);
    assert.deepEqual(local.trace,orig.trace);
  });
}
for (const [action,mode,index,hero] of [
  ['guard_equip','ok'], ['guard_equip','limited'], ['guard_unequip_one','ok',11,2],
  ['guard_unequip_one','retry',11,2], ['guard_unequip_one','throws',11,2], ['guard_unequip_one','unchanged',11,2],
  ['guard_unequip_one','fail',11,2], ['guard_unequip_one','ok',11,3], ['guard_unequip_one','ok',90,3],
  ['guard_unequip_hero','ok',0,2], ['guard_unequip_hero','empty',0,5],
  ['guard_unequip_all','ok'], ['guard_unequip_all','fail'], ['guard_unequip_all','unchanged'], ['guard_unequip_all','partial'],
  ['guard_equip_one','ok',13,3], ['guard_equip_one','ok',11,3], ['guard_equip_one','ok',11,2],
]) {
  test([action,mode,index,hero].join(' '), async t => {
    const orig = fixture(mode), local = fixture(mode);
    const doesNotOwnEquipment = action === 'guard_unequip_one' && index === 11 && hero === 3;
    if (doesNotOwnEquipment) orig.equip[0].heroIndex = local.equip[0].heroIndex = '02';
    reloadGuardWhenIdle(local.ctx.cgi, () => {});
    t.mock.method(globalThis,'setTimeout',(cb,ms) => { local.delays.push(ms); queueMicrotask(cb); });
    const params = { equipIndex: index, heroIndex: hero };
    const err = await packaged(orig,action,params);
    const result = await executeNativeModuleAction('mp_equip',action,local.ctx,params);
    assert.equal(result.ok,!err);
    assert.deepEqual(local.trace,orig.trace);
    assert.deepEqual(local.delays,orig.delays);
    assert.equal((await fetchNativeModuleSnapshot('mp_equip',local.ctx)).guard.status, orig.model.status);
    const inventory = (await fetchNativeModuleSnapshot('mp_equip',local.ctx)).guard.equips;
    assert.deepEqual(inventory.map(e => [e.equipIndex, e.heroIndex, e.quality]),
      Array.from(orig.model.equipList, e => [e.equipIndex, Number(e.heroIndex), e.quality]));
    if (action.startsWith('guard_unequip_')) {
      if (err) assert.equal(result.message,err);
      assert.deepEqual(local.logs,orig.logs);
    }
    if (doesNotOwnEquipment) assert.match(result.message,/归属:02/);
    if (mode === 'partial') {
      assert.equal(result.ok,true);
      assert.equal(result.actions,1);
      assert.match(result.message,/剩余穿戴 1 件.*11/);
      assert.deepEqual(local.trace.filter(([, p]) => p.op).map(([, p]) => p.equipindex),[11,12]);
      assert.deepEqual(inventory.map(e => e.heroIndex),[2,0,0]);
    }
    assert.equal(orig.model.running, false);
    if (orig.model.status === 'operating') {
      const next = await executeNativeModuleAction('mp_equip','guard_equip',local.ctx,{});
      assert.equal(next.ok, true, next.message);
    }
    if (mode === 'unchanged' && action === 'guard_unequip_all') {
      assert.equal(result.actions,4);
      assert.match(result.message,/剩余穿戴 2 件.*11,12/);
    }
    if (action === 'guard_equip' && mode === 'ok') {
      assert.ok(local.logs.some(s => s.includes('胖墩') && s.includes('穿戴 1 件')));
      assert.ok(local.logs.some(s => s.includes('宝石0\/3')));
    }
  });
}
test('绑定本账号的快照、忙碌互斥、重置与参数校验', async () => {
  const f = fixture('ok');
  const snapshot = ctx => fetchNativeModuleSnapshot('mp_equip',ctx).then(r => r.guard);
  assert.equal((await snapshot(f.ctx)).status,'idle');
  assert.equal(f.trace.length,0);
  const first = executeNativeModuleAction('mp_equip','guard_equip',f.ctx,{});
  const duplicate = await executeNativeModuleAction('mp_equip','guard_unequip_all',f.ctx,{});
  assert.equal(duplicate.ok,false);
  assert.equal((await first).ok,true);
  assert.equal((await snapshot(f.ctx)).heroes[0].name,'胖墩');
  assert.equal((await snapshot({...f.ctx,uId:'other'})).equips.length,0);
  resetGuardSnapshot(f.ctx.cgi);
  assert.equal((await snapshot(f.ctx)).equips.length,0);
  for (const params of [{}, { heroIndex: 0 }, { equipIndex: 1, heroIndex: '1x' }]) {
    assert.equal((await executeNativeModuleAction('mp_equip','guard_equip_one',f.ctx,params)).ok,false);
  }
  assert.equal(f.trace.length,2);
});
test('07 查询重试及穿戴结果报告保留原包的守卫名称、装备号和拒绝回包', async t => {
  for (const [action, mode, params] of [
    ['guard_equip','limited',{}],
    ['guard_equip_one','ok',{equipIndex:13,heroIndex:3}],
    ['guard_equip_one','fail',{equipIndex:13,heroIndex:3}],
    ['guard_equip_one','ok',{equipIndex:11,heroIndex:3}],
  ]) {
    const reference=fixture(mode), local=fixture(mode);
    // Display retains the service's raw owner ID even though comparisons are numeric.
    reference.equip[0].heroIndex = local.equip[0].heroIndex = '02';
    reloadGuardWhenIdle(local.ctx.cgi,()=>{});
    const attempt=t.mock.method(globalThis,'setTimeout',(fn,ms)=>{local.delays.push(ms);queueMicrotask(fn);});
    try {
      const error=await packaged(reference,action,params,{
        QUALITY_NAMES:{1:'普通',2:'精良',3:'史诗'}, SLOT_NAMES:{1:'武器',2:'护甲',3:'戒指',4:'饰品'},
      });
      const result=await executeNativeModuleAction('mp_equip',action,local.ctx,params);
      assert.equal(result.ok,error===null);
      if (error) assert.equal(result.message,error);
      assert.deepEqual(local.trace,reference.trace);
      assert.deepEqual(local.delays,reference.delays);
      assert.deepEqual(local.logs,reference.logs);
      assert.equal((await fetchNativeModuleSnapshot('mp_equip',local.ctx)).guard.status,reference.model.status);
    } finally { attempt.mock.restore(); }
  }
});
test('原插件品质选择保留手动穿戴，本地魔法池品质保护仅约束穿戴', async t => {
  const f = fixture('ok');
  t.mock.method(globalThis,'setTimeout',cb => queueMicrotask(cb));
  for (const raw of ['1，2 3',[2]]) {
    const orig = fixture('ok'), local = fixture('ok');
    const params = {equipIndex:13, heroIndex:2};
    await packaged(orig,'guard_equip_one',params,{player:{version:'',rule:{excludeQualities:raw}}});
    assert.equal((await executeNativeModuleAction('mp_equip','guard_equip_one',local.ctx,params)).ok,true);
    assert.deepEqual(local.trace,orig.trace);
  }
  f.ctx.farm.mpGuardEquipExcludeQualities = ['精良'];
  assert.equal((await executeNativeModuleAction('mp_equip','guard_equip_one',f.ctx,{equipIndex:13, heroIndex:2})).ok,false);
  assert.equal((await executeNativeModuleAction('mp_equip','guard_unequip_one',f.ctx,{equipIndex:11, heroIndex:2})).ok,true);
  assert.equal(f.trace.filter(([,d])=>d.op).length,1);
});
test('验证回包缺失不能确认卸下', async t => {
  t.mock.method(globalThis,'setTimeout',cb => queueMicrotask(cb));
  const f = fixture('badVerify');
  const r = await executeNativeModuleAction('mp_equip','guard_unequip_one',f.ctx,{equipIndex:11, heroIndex:2});
  assert.equal(r.ok,false);
  assert.equal(r.actions,0);
});
import timers from 'node:timers';

test('10秒请求超时，丢弃随后到达的回包', async t => {
  let pending, deadline;
  const requests = [];
  t.mock.method(timers,'setTimeout',(cb,ms) => {
    assert.equal(ms,10000);deadline=cb;return {};
  });
  t.mock.method(timers,'clearTimeout',()=>{});
  const f = fixture('ok');
  f.ctx.cgi.callShark = (_ch,_path,p) => {
    requests.push(p.act);
    if (p.act === '2010039') return new Promise(resolve => { pending=resolve; });
    return {data:{code:1,hero:[]}};
  };
  const task = executeNativeModuleAction('mp_equip','guard_equip',f.ctx);
  await new Promise(resolve=>setImmediate(resolve));
  deadline();
  const r = await task;
  assert.equal(r.ok,false);assert.match(r.message,/超时/);
  pending({data:{code:1,equip:[{equipIndex:99}]}});
  assert.equal((await fetchNativeModuleSnapshot('mp_equip',f.ctx)).guard.equips.length,0);
  assert.deepEqual(requests,['2010058','2010039']);
});
for (const [action, count, expected] of [['guard_unequip_hero',20,120000],['guard_unequip_all',20,250000],['guard_unequip_all',1,120000]]) {
  test(action + ' 外层超时 ' + expected, async t => {
    const budgets = [], f = fixture('ok');
    let fail, release, exchanges=0, reads=0, clock=100000;
    t.mock.method(Date,'now',()=>clock);
    t.mock.method(globalThis,'setTimeout',cb=>queueMicrotask(cb));
    t.mock.method(timers,'setTimeout',(cb,ms) => {
      if (ms>10000) {budgets.push(ms);fail=cb;}return {};
    });
    t.mock.method(timers,'clearTimeout',()=>{});
    f.ctx.cgi.callShark = (_ch,path,p) => {
      if (path === 'magicexchange') {exchanges++;return {data:{code:1}};}
      if (p.act==='2010058') return {data:{code:1,hero:[{heroIndex:2}]}};
      const reply={data:{code:1,equip:Array.from({length:count},(_,i)=>({heroIndex:2,equipIndex:i+1}))}};
      return ++reads===2?new Promise(resolve=>{release=()=>resolve(reply);}):reply;
    };
    const task = executeNativeModuleAction('mp_equip',action,f.ctx,{heroIndex:2});
    await new Promise(resolve=>setImmediate(resolve));
    assert.deepEqual(budgets,[expected]);
    clock+=expected;
    fail();
    assert.equal((await task).ok,false);
    assert.equal((await fetchNativeModuleSnapshot('mp_equip',f.ctx)).guard.status,'error');
    const next=executeNativeModuleAction('mp_equip','guard_equip',f.ctx,{});
    await new Promise(resolve=>setImmediate(resolve));
    assert.equal(reads,2);
    assert.equal(exchanges,0);
    release();
    assert.equal((await next).ok,true);
    assert.equal(exchanges,1);
    assert.equal(reads,4); // Final sync for the old batch, then the queued panel sync.
  });
}
test('并发回读只有一路过期也优先返回授权失败并清空快照', async () => {
  const f = fixture('ok');let active=true, expired=0;
  await executeNativeModuleAction('mp_equip','guard_equip',f.ctx);
  f.ctx.magicRewardsActive=()=>active;
  f.ctx.onAuthExpired=()=>{active=false;expired++;};
  f.ctx.cgi.callShark=async (_ch,_path,p)=>{
    if(p.act==='2010058') return {authExpired:true,message:'expired'};
    await new Promise(r=>setImmediate(r));return {data:{code:1,equip:[]}};
  };
  const r=await executeNativeModuleAction('mp_equip','guard_equip',f.ctx);
  assert.equal(r.authExpired,true);assert.equal(expired,1);
  assert.equal((await fetchNativeModuleSnapshot('mp_equip',f.ctx)).guard.equips.length,0);
});

for (const version of ['06.12.07', 'v2.0+beta 7', '', undefined]) {
  test('账号手农版本透传原包查询和交换表单：' + JSON.stringify(version), async t => {
    const root = mkdtempSync(join(tmpdir(), 'guard-version-'));
    t.after(() => rmSync(root, { recursive: true, force: true }));
    const qq = '910007';
    const auth = { appid: 'fixture', openid: 'fixture', token: 'fixture' };
    writeAccountAuthFiles(root, qq, auth);
    const file = join(root, 'accounts', qq, 'account.json');
    const account = JSON.parse(readFileSync(file, 'utf8'));
    writeFileSync(file, JSON.stringify({ ...account, version }));
    // 旧目录和已配置目录都要经过正式的续签写盘路径。
    writeAccountAuthFiles(root, qq, auth, { nickname: 'fixture' });
    const expected = version ?? '';
    assert.equal(JSON.parse(readFileSync(file, 'utf8')).version, expected);
    const session = new QqSession(null, root);
    session.qq = qq;
    session.uId = '800007';
    session.loggedIn = true;
    const original = fixture('ok');
    const local = fixture('ok');
    const wire = [];
    t.mock.method(session, 'fetch', async (url, init) => {
      const path = new URL(url).pathname.split('/').at(-1);
      const form = new URLSearchParams(init.body);
      wire.push([path, form]);
      const values = Object.fromEntries(form);
      // 模拟服务器读表单后把整数字段解释为整数。
      for (const key of ['op', 'equipindex', 'heroindex', 'type']) if (form.has(key)) values[key] = Number(form.get(key));
      return Response.json(local.call('{!nc}' + path, values));
    });
    const cgi = new CgiClient(session, '');
    const worker = new AccountWorker(1, session, cgi, {}, { push() {} },
      FARM_DEFAULTS, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false });
    cgi.setPacing(false);
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    for (const action of ['guard_equip', 'guard_equip_one', 'guard_unequip_one']) {
      const params = { equipIndex: 13, heroIndex: 3, version: '面板输入不得覆盖账号值' };
      const err = await packaged(original, action, params, { player: { version: expected, rule: {} } });
      assert.equal(err, null);
      const result = await worker.runNativeModuleAction('mp_equip', action, params);
      assert.equal(result.ok, true, result.message);
    }
    assert.deepEqual(wire.map(([path, form]) => [path, form.get('act'), form.get('op'), form.getAll('version')]),
      original.trace.map(([url, data]) => [url.slice(5), data.act, data.op ? String(data.op) : null, [data.version]]));
  });
}
const guardId = '守卫装备管理_佚名_1_0_0';
const guardDir = '守卫装备管理[佚名]@1.0.0';
const loadedAt = 1733716800000;
const firstDue = loadedAt + 23486445;
const settled = () => new Promise(resolve => setImmediate(resolve));

function lifecycleFixture(t, qq = '910007') {
  let now = loadedAt;
  t.mock.method(Date, 'now', () => now);
  const f = fixture('ok');
  const session = { qq, uId: '800007', loggedIn: true, now: Date.now, farmNow: Date.now, authMode: () => 'oauth' };
  const stored = { enabled: true, rule: { excludeQualities: [2] } };
  const reports = [];
  f.ctx.cgi.setPacing = () => {};
  const worker = new AccountWorker(7, session, f.ctx.cgi, {}, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS,
    undefined, undefined, () => ({ [guardId]: stored }), (_, result) => reports.push(result));
  worker.workGate = () => domain => domain === 'farm';
  return { ...f, worker, stored, reports, setTime: value => { now = value; },
    snapshot: async () => (await worker.getNativeModule('mp_equip')).guard,
    act: (action, payload) => worker.runNativeModuleAction('mp_equip', action, payload),
    deadline: () => worker.sharkRestartAt.get(guardId) };
}

test('07 装载、到点与手动读取沿用账号键和 SPZ 文件名，静默重建快照', async t => {
  const f = lifecycleFixture(t);
  const original = { status: 'error', log() {} };
  await runInNewContext(declarations + '\nrunMain()', { Model: original, player: { rule: f.stored.rule },
    request: assert.fail, QUALITY_NAMES: { 2: '精良' } });
  f.worker.checkGuardRestart();
  await settled();
  assert.equal(f.deadline(), firstDue);
  assert.equal(f.reports.length, 1);
  assert.equal(f.reports[0].actions, 0);
  assert.equal((await f.snapshot()).status, original.status);
  assert.deepEqual((await f.snapshot()).excludeQualities, [2]);
  assert.deepEqual(f.trace, []);
  await f.act('guard_equip');
  const calls = f.trace.length;
  f.setTime(firstDue - 1);
  await f.worker.runSharkPluginNow(guardId);
  assert.equal(f.deadline(), firstDue);
  assert.equal((await f.snapshot()).heroes.length, 2);
  f.setTime(firstDue);
  const clean = await f.snapshot();
  assert.deepEqual([clean.status, clean.heroes.length, clean.equips.length], ['idle', 0, 0]);
  await settled();
  assert.equal(f.reports.length, 3); // 启动、显式执行、到期后的装载。
  assert.equal(f.trace.length, calls);
  const next = f.deadline();
  assert.equal(next, sharkHostRestartAt('910007', guardDir, 'random', firstDue));
  f.worker.checkGuardRestart();
  assert.equal(f.deadline(), next);
  await f.act('guard_equip');
  assert.equal((await f.snapshot()).equips.length, 3);
  assert.equal(f.trace.length, calls + 2);
});

for (const [action, item, op] of [['guard_equip_one',13,2], ['guard_unequip_one',11,1]]) {
  test('07 到点时等实际交换和归属回读完成：' + action, async t => {
    const f = lifecycleFixture(t);
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    await f.worker.runSharkPluginNow(guardId);
    assert.equal(f.deadline(), firstDue);
    f.setTime(firstDue - 1);
    let release;
    const originalCall = f.ctx.cgi.callShark;
    f.ctx.cgi.callShark = async (...args) => {
      if (args[1] === 'magicexchange') await new Promise(resolve => { release = resolve; });
      return originalCall(...args);
    };
    const actionPromise = f.act(action, { equipIndex: item, heroIndex: 2 });
    await settled();
    f.setTime(firstDue);
    f.worker.checkGuardRestart();
    assert.equal((await f.snapshot()).status, 'operating');
    assert.equal((await f.act('guard_equip')).ok, false);
    assert.equal(f.deadline(), firstDue);
    f.setTime(firstDue + 1000);
    release();
    assert.equal((await actionPromise).ok, true);
    assert.deepEqual(f.trace.map(([,data]) => data.act), ['2010058','2010039','2010040','2010058','2010039']);
    assert.equal(f.trace[2][1].op, op);
    assert.equal((await f.snapshot()).equips.length, 0);
    assert.equal(f.deadline(), sharkHostRestartAt('910007', guardDir, 'random', firstDue + 1000));
    await f.act('guard_equip');
    assert.equal((await f.snapshot()).equips.find(e => e.equipIndex === item).heroIndex, op === 2 ? 2 : 0);
    assert.equal(f.trace.filter(([,data]) => data.op).length, 1);
  });
}

test('07 批量面板已超时，重载仍等最后一次归属回读，期间空读不补发交换', async t => {
  const f = lifecycleFixture(t);
  let timeout, release, equipmentReads = 0;
  t.mock.method(timers, 'setTimeout', (cb,ms) => { if (ms === 120000) timeout = cb; return {}; });
  t.mock.method(timers, 'clearTimeout', () => {});
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  await f.worker.runSharkPluginNow(guardId);
  const originalCall = f.ctx.cgi.callShark;
  f.ctx.cgi.callShark = async (...args) => {
    if (args[2].act === '2010039' && ++equipmentReads === 4) await new Promise(resolve => { release = resolve; });
    return originalCall(...args);
  };
  f.setTime(firstDue - 120000);
  const batch = f.act('guard_unequip_hero', { heroIndex: 2 });
  await settled();
  f.setTime(firstDue);
  timeout();
  assert.match((await batch).message, /超时/);
  f.worker.checkGuardRestart();
  assert.equal((await f.snapshot()).status, 'error');
  assert.equal((await f.act('guard_equip')).ok, false);
  const before = f.trace.length;
  release();
  await settled();
  assert.equal(f.trace.length, before + 1);
  assert.equal(f.trace.at(-1)[1].act, '2010039');
  assert.equal(f.trace.filter(([,data]) => data.op).length, 1);
  assert.equal((await f.snapshot()).status, 'idle');
  assert.deepEqual((await f.snapshot()).equips, []);
});

test('07 禁用时原生手动不启宿主时钟，重启用按当前 UID 重建', async t => {
  const f = lifecycleFixture(t, '');
  f.stored.enabled = false;
  await f.act('guard_equip');
  assert.equal(f.deadline(), undefined);
  f.setTime(firstDue);
  assert.equal((await f.snapshot()).equips.length, 3);
  f.stored.enabled = true;
  f.worker.onSharkConfigChanged(guardId, true);
  f.setTime(loadedAt);
  assert.equal((await f.snapshot()).status, 'idle');
  assert.equal(f.deadline(), loadedAt + 24352225);
  f.stored.rule.excludeQualities = [1,3];
  f.worker.onSharkConfigChanged(guardId, false);
  assert.equal(f.deadline(), loadedAt + 24352225);
  assert.equal(f.trace.length, 2);
});

test('07 等待重载期间停用插件，旧交换收尾不会重新登记宿主', async t => {
  const f = lifecycleFixture(t);
  await f.worker.runSharkPluginNow(guardId);
  const reports = f.reports.length;
  let release;
  const original = f.ctx.cgi.callShark;
  f.ctx.cgi.callShark = async (...args) => {
    if (args[1] === 'magicexchange') await new Promise(resolve => { release = resolve; });
    return original(...args);
  };
  const pending = f.act('guard_equip_one', { equipIndex: 13, heroIndex: 2 });
  await settled();
  f.setTime(firstDue);
  f.worker.checkGuardRestart();
  f.stored.enabled = false;
  f.worker.onSharkConfigChanged(guardId, true);
  release();
  assert.equal((await pending).ok, false);
  assert.equal(f.deadline(), undefined);
  assert.equal((await f.snapshot()).equips.length, 0);
  assert.equal(f.reports.length, reports);
  assert.deepEqual(f.trace.map(([, data]) => data.act), ['2010058','2010039','2010040']);
});

test('07 注册的秒级心跳服从农场工作许可，休眠跨过多期只装载一次', async t => {
  const f = lifecycleFixture(t);
  const seconds = [];
  t.mock.method(globalThis, 'setTimeout', () => 0);
  t.mock.method(globalThis, 'setInterval', (cb, ms) => { if (ms === 1000) seconds.push(cb); return 0; });
  // 注册真实定时器入口，仅隔离无关插件的工作。
  const isolated = new Proxy(f.worker, { get(target, key) {
    if (key === 'checkGuardRestart') return target.checkGuardRestart.bind(target);
    return typeof target[key] === 'function' ? () => {} : target[key];
  } });
  AccountWorker.prototype.scheduleLoops.call(isolated);
  let allowed = false;
  f.worker.workGate = () => () => allowed;
  const tick = async () => { seconds.forEach(run => run()); await settled(); };
  await tick();
  assert.equal(f.deadline(), undefined);
  allowed = true;
  await tick();
  assert.equal(f.deadline(), firstDue);
  allowed = false;
  const resumed = loadedAt + 2 * 86400000;
  f.setTime(resumed);
  await tick();
  assert.equal(f.reports.length, 1);
  allowed = true;
  await tick();
  await tick();
  assert.equal(f.deadline(), sharkHostRestartAt('910007', guardDir, 'random', resumed));
  assert.equal(f.reports.length, 2);
  assert.deepEqual(f.trace, []);
});
test('07 已装载实例使用原包的编号、品质条件及缺失回读分支', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  for (const [action, mode, equipIndex, heroIndex] of [
    ['guard_equip_one', 'ok', 13, 2], ['guard_equip_one', 'ok', 13, '0'],
    ['guard_unequip_hero', 'ok', 0, 0], ['guard_unequip_one', 'badVerify', 11, 2],
  ]) {
    const orig = fixture(mode), local = fixture(mode);
    reloadGuardWhenIdle(local.ctx.cgi, () => {});
    local.ctx.farm.mpGuardEquipExcludeQualities = ['精良'];
    const rule = {excludeQualities: '2，2'};
    const params = { equipIndex, heroIndex };
    const error = await packaged(orig, action, params, { player: { version: '', rule } });
    const result = await executeNativeModuleAction('mp_equip', action, local.ctx, params);
    assert.equal(result.ok, !error);
    assert.deepEqual(local.trace, orig.trace);
    assert.equal((await fetchNativeModuleSnapshot('mp_equip',local.ctx)).guard.status, orig.model.status);
  }
});

test('07 查询沿用旧快照后继续按旧归属交换', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const orig = fixture('ok'), local = fixture('ok');
  reloadGuardWhenIdle(local.ctx.cgi, () => {});
  for (const f of [orig,local]) {
    const respond = f.call;
    let reads = 0;
    f.call = (url,p) => {
      const reply = respond(url,p);
      if (!p.op && ++reads > 2 && reads <= 4) return {code:1,hero:[],equip:[]};
      return reply;
    };
    f.ctx.cgi.callShark = (ch,path,p) => ({data:f.call('{!' + ch + '}' + path,p)});
  }
  for (const action of ['guard_equip','guard_unequip_one']) {
    const params = {heroIndex:2, equipIndex:11};
    assert.equal(await packaged(orig,action,params),null);
    assert.equal((await executeNativeModuleAction('mp_equip',action,local.ctx,params)).ok,true);
  }
  assert.deepEqual(local.trace,orig.trace);
  assert.equal(local.trace.filter(([,p])=>p.op).length,1);
});

test('07 重复装备按最新读取的首条归属，同号空装守卫报告用最后昵称', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  async function replay(reference) {
    const f = fixture('ok');
    const heroes = [
      { heroIndex: '04', nickName: '旧昵称' }, { heroIndex: 4, nickName: '最新昵称' },
      { heroIndex: 2, nickName: '老守卫' }, { heroIndex: 3, nickName: '目标守卫' },
    ];
    const worn = { equipIndex: '011', heroIndex: '02', equipType: 1, quality: 1, name: '占用记录' };
    const free = { equipIndex: 11, heroIndex: 0, equipType: 3, quality: 1, name: '空闲记录' };
    let inventory = [worn, free];
    f.call = (url, params) => {
      f.trace.push([url, { ...params }]);
      if (params.act === '2010058') return { code: 1, hero: structuredClone(heroes) };
      if (params.act === '2010039') return { code: 1, equip: structuredClone(inventory) };
      assert.equal(params.act, '2010040');
      inventory = [{ ...free, heroIndex: params.heroindex }];
      return { ecode: 0 };
    };
    f.ctx.cgi.callShark = (channel, path, params) => ({ data: f.call('{!' + channel + '}' + path, params) });
    if (!reference) reloadGuardWhenIdle(f.ctx.cgi, () => {});
    const globals = { SLOT_NAMES: { 1: '武器', 3: '戒指' }, QUALITY_NAMES: { 1: '普通' } };
    const actionResult = async (action, params) => {
      if (reference) return await packaged(f, action, params, globals);
      const result = await executeNativeModuleAction('mp_equip', action, f.ctx, params);
      return result.ok ? null : result.message;
    };
    const params = { equipIndex: 11, heroIndex: 3 };
    assert.equal(await actionResult('guard_equip', {}), null);
    const occupied = await actionResult('guard_equip_one', params);
    inventory = [free, worn];
    assert.equal(await actionResult('guard_equip_one', params), null);
    const alreadyEquipped = await actionResult('guard_equip_one', params);
    const state = reference ? f.model : (await fetchNativeModuleSnapshot('mp_equip', f.ctx)).guard;
    const finalEquipment = Array.from(reference ? state.equipList : state.equips, item => [item.equipIndex, item.heroIndex]);
    return { trace: f.trace, logs: f.logs, occupied, alreadyEquipped, status: state.status, finalEquipment };
  }

  const expected = await replay(true);
  assert.equal(expected.occupied, '装备 11 当前在守卫02身上, 请先卸下');
  assert.equal(expected.alreadyEquipped, '该装备已在此守卫身上');
  assert.equal(expected.status, 'operating');
  assert.deepEqual(expected.finalEquipment, [[11, 3]]);
  assert.ok(expected.logs.includes('【最新昵称】heroIndex:04 未穿任何装备'));
  assert.ok(expected.logs.includes('【最新昵称】heroIndex:4 未穿任何装备'));
  assert.deepEqual(expected.trace.filter(([, p]) => p.op).map(([, p]) => [p.op, p.equipindex, p.heroindex, p.type]),
    [[2, 11, 3, 3]]);
  assert.deepEqual(await replay(false), expected);
});

test('07 返回或抛出含未生效的错误均直接停止单件重试', async t => {
  t.mock.method(globalThis, 'setTimeout', assert.fail);
  for (const transportError of [false,true]) {
    const orig = fixture('ok'), local = fixture('ok');
    for (const f of [orig,local]) {
      const respond = f.call;
      f.call = (url,data) => {
        if (!data.op) return respond(url,data);
        f.trace.push([url,{...data}]);
        if (transportError) throw Error('服务端未生效');
        return {code:0,msg:'',err:'本次交换未生效'};
      };
      f.ctx.cgi.callShark = (ch,path,p) => ({data:f.call('{!'+ch+'}'+path,p)});
    }
    reloadGuardWhenIdle(local.ctx.cgi, () => {});
    const params = {heroIndex:2,equipIndex:11};
    assert.match(await packaged(orig,'guard_unequip_one',params),/未生效/);
    const result = await executeNativeModuleAction('mp_equip','guard_unequip_one',local.ctx,params);
    assert.equal(result.ok,false);
    assert.match(result.message,/未生效/);
    assert.deepEqual(local.trace,orig.trace);
    assert.equal(local.trace.filter(([,p])=>p.op).length,1);
    assert.deepEqual(orig.delays,[]);
  }
});

test('07 对照完整面板快照字段、原始装备值与旧品质列表', async () => {
  const orig = fixture('ok'), local = fixture('ok');
  const raw = '1，精良 2 1,8';
  const read = (_url,p) => p.act === '2010058'
    ? {code:1,hero:[{heroIndex:'3',type:2,heroLevel:'7'}]}
    : {code:1,equip:[
      {equipIndex:14,heroIndex:'8',quality:9,equipType:'2',equipLevel:'12',gem:[0,23,42]},
      {equipIndex:15,heroIndex:3,quality:'2',equipType:1,equipStarLevel:3,equipMaxStarLevel:5,julingLevel:7},
      {equipIndex:16,heroIndex:'invalid',quality:1},
      {equipIndex:17,heroIndex:-1,quality:3},
    ]};
  orig.call=read;
  local.ctx.cgi.callShark=(ch,path,p)=>({data:read(path,p)});
  local.ctx.readGuardRule=()=>({excludeQualities:raw});
  const globals={player:{version:'',rule:{excludeQualities:raw}},HERO_NAMES:guardEquipNames,
    SLOT_NAMES:{1:'武器',2:'护甲'},QUALITY_NAMES:{1:'普通',2:'精良',3:'史诗'},SAFE_MODE:false};
  await packaged(orig,'guard_equip',{},globals);
  const original=runInNewContext(declarations+'\n('+fn(23022)+'))()', {...globals,Model:orig.model});
  reloadGuardWhenIdle(local.ctx.cgi,()=>{});
  await executeNativeModuleAction('mp_equip','guard_equip',local.ctx,{});
  const snapshot=(await fetchNativeModuleSnapshot('mp_equip',local.ctx)).guard;
  for (const key of Object.keys(original)) {
    assert.deepEqual(JSON.parse(JSON.stringify(snapshot[key])),JSON.parse(JSON.stringify(original[key])),key);
  }
  assert.deepEqual(parseGuardExcludeQualities(raw),[1,2,1]);
});
test('07 并行查询第一路抛错即释放任务，迟到的另一路不能替换快照', async () => {
  const orig = fixture('ok'), local = fixture('ok');
  reloadGuardWhenIdle(local.ctx.cgi, () => {});
  const releases = [];
  function respond(_url, p) {
    if (p.act === '2010058') return Promise.reject(Error('守卫查询失败'));
    return new Promise(resolve => releases.push(()=>resolve({code:1,equip:[{equipIndex:101}]})));
  }
  orig.call = respond;
  local.ctx.cgi.callShark = async (ch,path,p)=>({data:await respond(path,p)});
  let observed, actual;
  const originalTask = packaged(orig,'guard_equip',{}).then(error=>{observed = error;});
  const localTask = executeNativeModuleAction('mp_equip','guard_equip',local.ctx,{}).then(r=>{actual = r;});
  await settled();
  try {
    assert.match(observed,/守卫查询失败/);
    assert.equal(actual?.ok,false);
    assert.equal(actual?.message,observed);
    assert.deepEqual(local.logs,orig.logs);
    assert.equal((await fetchNativeModuleSnapshot('mp_equip',local.ctx)).guard.status,orig.model.status);
  } finally {
    releases.forEach(fn=>fn());
    await Promise.all([originalTask,localTask]);
  }
  assert.deepEqual((await fetchNativeModuleSnapshot('mp_equip',local.ctx)).guard.equips,[]);
});

test('07 正式工作器按插件装载或停用选择手动穿戴条件', async t => {
  const f = lifecycleFixture(t);
  f.worker.farm = {...f.worker.farm,mpGuardEquipExcludeQualities:['精良']};
  t.mock.method(globalThis,'setTimeout', cb=>queueMicrotask(cb));
  const params = {equipIndex:13,heroIndex:2};
  assert.equal((await f.act('guard_equip_one',params)).ok,true);
  assert.equal((await f.act('guard_unequip_one',params)).ok,true);
  f.stored.enabled=false;
  f.worker.onSharkConfigChanged(guardId,true);
  assert.equal((await f.act('guard_equip_one',params)).ok,false);
  assert.deepEqual(f.trace.filter(([,p])=>p.op).map(([,p])=>p.op),[2,1]);
});
test('07 穿脱只提交归属交换，详情、宝石及背包数量随离线服务器回读', async t => {
  t.mock.method(globalThis,'setTimeout', cb=>queueMicrotask(cb));
  const f = fixture('ok');
  reloadGuardWhenIdle(f.ctx.cgi,()=>{});
  let equipped = false, exchanges = 0;
  const item = {equipIndex:13,equipId:999,name:'离线饰品',equipType:4,quality:3,
    equipLevel:8,equipStarLevel:2,equipMaxStarLevel:5,julingLevel:2,gem:[0,71,72]};
  f.ctx.cgi.callShark = (channel,path,p) => {
    assert.equal(channel,'nc');
    if (path === 'magicexchange') {
      assert.deepEqual(p,{act:'2010040',op:equipped ? 1 : 2,equipindex:13,heroindex:3,type:4,version:''});
      exchanges++;
      equipped = !equipped;
      return {data:{ecode:0}};
    }
    assert.equal(path,'magicquery');
    if (p.act === '2010058') return {data:{code:1,hero:[{heroIndex:3}]}};
    assert.equal(p.act,'2010039');
    return {data:{code:1,equip:[{...item,heroIndex:equipped?3:0,julingLevel:equipped?3:2}]}};
  };
  for (const [action,worn] of [['guard_equip',false],['guard_equip_one',true],['guard_unequip_one',false]]) {
    const result = await executeNativeModuleAction('mp_equip',action,f.ctx,{heroIndex:3,equipIndex:13});
    assert.equal(result.ok,true);
    const s = (await fetchNativeModuleSnapshot('mp_equip',f.ctx)).guard;
    assert.deepEqual([s.equipCount,s.wornCount,s.freeCount],[1,Number(worn),Number(!worn)]);
    const entry = worn ? s.wornGroups[0].equips[0] : s.freeEquips[0];
    assert.deepEqual([entry.equipId,entry.lv,entry.star,entry.maxStar,entry.juling,entry.gems],
      [999,8,2,5,worn?3:2,[0,71,72]]);
  }
  assert.equal(exchanges,2);
});
