import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { CgiClient } from '../src/qq/cgi.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { resolveStoredSharkRule } from '../src/shark/engine.ts';
import { executeNativeModuleAction } from '../src/workers/nativeSubsystems.ts';
import { controlGemType, ungemHeroEquips, EQUIP_GEM_TYPE, GEM_ID_INFO, GEM_ID_MAP, gemName, setGemEmbedConfig, gemPanelSnapshot, gemPanelTypes, nextGemRoundAt, resetSharkGemSession, runGemSynthRound } from '../src/workers/modules/gemSynth.ts';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';

const bytes = readFileSync(new URL('../../../_shark/宝石合成[佚名]@1.1.0/main.jsc', import.meta.url));
assert.equal(createHash('sha256').update(bytes).digest('hex'), '481ec19d1aa55f18fa536c963873b361b1409f030e1fed977ed19f2d4d49fede');
const source = bytes.map(byte => byte ^ 123).toString();
function original(name) {
  const start = source.indexOf('async function ' + name + '(');
  assert.ok(start >= 0);
  return source.slice(start, source.indexOf('\n}', start) + 2);
}
test('镶嵌和拆卸沿用原包守卫参数，表单区分显式 null、缺字段和数字 17',async()=>{
  const start=source.indexOf('(heroIndex) => requestWithRetry({');
  const end=source.indexOf('\n})',start);
  assert.ok(start>=0 && end>start);
  const originalQuery=runInNewContext('('+source.slice(start,end+3)+')',{
    requestWithRetry:r=>r,buildBaseData:()=>({}),
  });
  const forms=[],requests=[];
  const session={qq:'910123',uId:'80000000000000123',hasCredentials:()=>true,now:Date.now,gtk:()=>'',
    fetch:async(url,init)=>{forms.push(new URLSearchParams(init.body));return Response.json({code:1,equip:[]});}};
  const cgi=new CgiClient(session);
  const send=cgi.callShark.bind(cgi);
  cgi.callShark=(channel,path,params)=>{
    requests.push({url:'{!'+channel+'}'+path,heroindex:params.heroindex});
    return send(channel,path,params);
  };
  let version = '';
  const ctx={qq:session.qq,uId:session.uId,cgi,farm:{},log(){},noteAction(){},readGuardPlayerVersion:()=>version};
  for(const action of ['gem_embed_all','gem_ungem_all']){
    for(const [input,id] of [['',null],['-1',null],['无效',null],['17',17]]){
      version = id === null ? '' : '2.28';
      const expected=originalQuery(id);
      assert.equal((await executeNativeModuleAction('mp_gem_yanling',action,ctx,{heroIndex:input})).ok,true);
      assert.deepEqual(requests.pop(),{url:expected.url,heroindex:expected.data.heroindex});
      const form = forms.pop();
      assert.deepEqual(form.getAll('version'), [version]);
      assert.deepEqual(form.getAll('heroindex'), [String(id)]);
      assert.equal(requests.length,0);
      assert.equal(forms.length,0);
    }
  }
  await send('nc', 'magicquery?act=2010039', { keep: 1 });
  const absent = forms.pop();
  assert.equal(absent.get('keep'), '1');
  assert.equal(absent.has('heroindex'), false);
  await send('nc', 'magicquery?act=2010058', { heroindex: null });
  assert.equal(forms.pop().has('heroindex'), false);
});
for (const [name, batch, responses] of [
  ['单次成功', false, [{ code: 1 }]],
  ['字符串成功码', false, [{ code: '1' }]],
  ['忙后成功', false, [{ ecode: -10000 }, { code: 1 }]],
  ['字符串忙码', false, [{ ecode: '-10000' }]],
  ['业务拒绝附原因', false, [{ code: 0, ecode: -3, direction:'材料不足' }]],
  ['无法解析的文本回包', false, ['文本回包']],
  ['耗尽三次重试', false, Array(4).fill({ ecode: -10000 })],
  ['批量成功', true, [{ code: 1 }]],
  ['批量字符串成功码', true, [{ code: '1' }]],
  ['批量返回忙', true, [{ ecode: -10000 }]],
]) {
  test('宝石面板原函数回放 ' + name, async t => {
    const id = 2793;
    const local = [], expected = [], delays = [], actualDelays = [];
    const messages = [], expectedMessages = [];
    t.mock.method(globalThis, 'setTimeout', (cb, ms) => { actualDelays.push(ms); queueMicrotask(cb); });
    const name = batch ? 'synthBatch' : 'synthOnce';
    const ok = await runInNewContext('(' + original(name) + ')(id)', {
      id, Model: { log(message) { expectedMessages.push(message); } }, applyBag() {}, decBag() {}, incBag() {},
      gemName: gem => ({2793:'绿翡翠1级',2794:'绿翡翠2级'})[gem],
      ID_INFO: { [id]: { type: '绿翡翠', lv: 1 } }, GEM_ID_MAP: { 绿翡翠: { 2: 2794 } },
      SYNTH_RETRY: 3, ECODE_BUSY: -10000, SYNTH_RETRY_DELAY: 3, MAX_LV: 9, SYNTH_COST: 3,
      delay(seconds) { delays.push(seconds * 1000); },
      synthReq(op, gem) { expected.push([op, gem]); return responses[expected.length - 1]; },
    });
    const result = await executeNativeModuleAction('mp_gem_yanling', batch ? 'gem_batch' : 'gem_single', {
      qq: 'fixture', uId: 'fixture', farm: {}, log(_channel,message) { messages.push(message); }, noteAction() {},
      cgi: { callShark(domain, path, data) {
        assert.equal(domain, 'nc');
        assert.equal(path, 'magicexchange?act=2010072');
        local.push([data.op, data.id]);
        return { data: responses[local.length - 1] };
      } },
    }, { id });
    assert.deepEqual(local, expected);
    assert.deepEqual(messages, expectedMessages);
    assert.deepEqual(actualDelays, delays);
    assert.equal(result.ok, ok);
    assert.equal(result.actions, Number(ok));
  });
}

test('批量合成的空回包与请求异常按原函数分别记录，耗尽时保留最后一次原因', async t => {
  const actualWaits = [];
  t.mock.method(globalThis,'setTimeout',(fn,ms) => { actualWaits.push(ms); queueMicrotask(fn); });
  const operation = {name:'宝石合成绿翡翠1级(op=2)'};
  for (const last of [null, new Error('断线')]) {
    const replies = [null, new Error('超时'), null, last];
    function next(queue) {
      const item = queue.shift();
      if (item instanceof Error) throw item;
      return item;
    }
    const expected = [], waits = [], referenceQueue = [...replies];
    const env = {operation, request:() => next(referenceQueue), REQ_MAX_RETRY:3, REQ_RETRY_DELAY:5,
      gemName:() => '绿翡翠1级', Model:{log:line => expected.push(line)}, applyBag(){}, delay:s => waits.push(s*1000)};
    await runInNewContext(original('requestWithRetry')+'\n'+original('synthBatch')+
      '\nconst synthReq=()=>requestWithRetry(operation); synthBatch(2793)',env);
    const logs = [], localQueue = [...replies];
    actualWaits.length = 0;
    const result = await executeNativeModuleAction('mp_gem_yanling','gem_batch',{
      qq:'fixture',uId:'fixture',farm:{},log:(_,line) => logs.push(line),noteAction(){},
      cgi:{callShark:() => ({data:next(localQueue)})},
    },{id:2793});
    assert.equal(result.ok,false);
    assert.deepEqual(localQueue,[]);
    assert.deepEqual(logs,expected);
    assert.deepEqual(actualWaits,waits);
  }
});

test('无效 ID、满级和同类型正在合成时均不发出面板请求', async () => {
  let release, started;
  const waiting = new Promise(resolve => { started = resolve; });
  const write = new Promise(resolve => { release = resolve; });
  let calls = 0;
  const ctx = { qq: 'busy', uId: 'busy', farm: { mpGemTypes: ['红玛瑙'], mpGemTargetLevel: 2 },
    cgi: { async callShark(domain, path) {
      calls++;
      if (path.includes('magicquery')) return { data: { vt2786: 3 } };
      started();
      return write;
    } }, log() {}, noteAction() {} };
  const round = runGemSynthRound(ctx, true);
  await waiting;
  try {
    for (const id of [0, 2822, 2786]) {
      const result = await executeNativeModuleAction('mp_gem_yanling', 'gem_batch', ctx, { id });
      assert.equal(result.ok, false);
      assert.equal(result.actions, 0);
    }
    assert.equal(calls, 2);
  } finally {
    release({ data: { code: 0 } });
    await round;
  }
});

for (const heroText of ['0,-2,2,2', '1 2,3，4', ' ,abc']) {
  test('宝石插件按原包名单和背包快照镶嵌 ' + heroText, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    const rule = { gemTypes: ['红玛瑙'], gemTargetLv: 1, roundGap: 6, embedOn: true, embedLv: 1,
      priorityHeroes: heroText, ignoreNames: '稀有 战士,游侠，刺客' };
    const parseAt = source.indexOf('function parseRules(');
    assert.ok(parseAt >= 0);
    const model = { log() {} }, expected = [], actual = [];
    let finished;
    const sleeping = new Promise(resolve => { finished = resolve; });
    // 运行原包的第一个后台轮次，在进入六小时休眠时截取轨迹。
    void runInNewContext(source.slice(parseAt, source.indexOf('\n}', parseAt) + 2) + ';' +
      original('runMain') + ';runMain()', {
      player: { rule }, Model: model, MAX_LV: 9, GEM_TYPES: ['红玛瑙'], ROUND_DEFAULT_GAP: 12, ROUND_MAX_GAP: 24,
      fetchBagSnapshot() { expected.push('bag'); }, synthRound() { return 0; },
      embedHero(hero) { expected.push(hero); },
      delay(seconds) {
        if (seconds === 21600) { finished(); return new Promise(() => {}); }
      },
    }).catch(error => finished(error));
    const failed = await sleeping;
    if (failed) throw failed;
    let bags = 0, slots = 0;
    const result = await runGemSynthRound({
      qq: 'fixture', uId: heroText, farm: {
        mpGemTypes: rule.gemTypes, mpGemTargetLevel: 1, mpGemEmbedOn: true, mpGemEmbedLv: 1,
        mpGemPriorityHeroes: heroText, mpGemIgnoreEquipNames: rule.ignoreNames,
      }, log() {}, noteAction() {},
      cgi: { async callShark(domain, path, params) {
        if (path.endsWith('2010058')) {
          actual.push('bag');
          return { data: ++bags === 1 ? { vt2786: 1 } : { vt2793: 1 } };
        }
        if (path.endsWith('2010039')) {
          actual.push(params.heroindex);
          return { data: { code: 1, equip: ['稀有 战士', '游侠，刺客', '战士'].map((name, i) => ({
            heroIndex: params.heroindex, equipIndex: i + 1, name, equipType: 1, gem: [0],
          })) } };
        }
        assert.equal(path, 'magicexchange?act=2010074');
        assert.deepEqual([params.eid, params.gemid], [3, 2786]);
        slots++;
        return { data: { code: 1 } };
      } },
    }, true, 'shark');
    assert.deepEqual(actual, expected);
    assert.equal(slots, model.embedConfig.priorityHeroes.length ? 1 : 0);
    assert.equal(result.embedded, slots);
  });
}

test('宝石空名单启动同步，休眠期固定，后续轮复用面板回包的部分库存', async t => {
  assert.equal(sharkPluginById('宝石合成[佚名]@1.1.0').restart, 'manual');
  const loadedAt = Date.parse('2026-12-09T23:59:59.999+08:00');
  let now = loadedAt;
  t.mock.method(Date, 'now', () => now);
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const trace = [];
  const ctx = { qq: 'fixture', uId: 'cache', farm: { mpGemTypes: [], mpGemRoundGap: 6, mpGemTargetLevel: 2 },
    log() {}, noteAction() {}, cgi: { callShark(_domain, path, fields) {
      if (path.endsWith('2010058')) {
        trace.push('bag');
        return { data: { vt2786: 3 } };
      }
      trace.push([fields.op, fields.id]);
      return { data: fields.op === 2 ? { code: 1, vt2793: 3 } : { code: 1 } };
    } } };
  const round = () => runGemSynthRound(ctx, false, 'shark');
  assert.equal((await round()).totalSynth, 0);
  assert.deepEqual(trace, ['bag']);
  ctx.farm.mpGemTypes = ['红玛瑙', '绿翡翠'];
  ctx.farm.mpGemRoundGap = 1;
  now = loadedAt + 1001;
  await round();
  assert.deepEqual(trace, ['bag']);
  assert.equal(gemPanelSnapshot(ctx.cgi).lastSync, loadedAt);
  assert.equal(nextGemRoundAt(ctx.cgi), loadedAt + 6 * 3600000);
  now = loadedAt + 3600000;
  await round();
  assert.deepEqual(trace, ['bag']);
  await executeNativeModuleAction('mp_gem_yanling', 'gem_batch', ctx, { id: 2793 });
  now += 5 * 3600000;
  assert.equal((await round()).totalSynth, 2);
  assert.deepEqual(trace, ['bag', [2, 2793], [1, 2786], [1, 2793]]);
  now += 3600000;
  assert.equal((await round()).totalSynth, 0);
  resetSharkGemSession(ctx.cgi);
  assert.equal((await round()).totalSynth, 1);
  assert.deepEqual(trace.slice(4), ['bag', [1, 2786]]);
});

test('面板保留各类型目标，停止排队任务后重新启动', async () => {
  const queued = [];
  const logs = [];
  const ctx = { log(_channel, message) { logs.push(message); },
    cgi: { callShark() { assert.fail('已停止的排队任务不应访问背包'); } } };
  const queue = fn => { queued.push(fn); return Promise.resolve(); };
  const control = (type, level, stop = false) => controlGemType(ctx, type, level, stop, queue);
  assert.equal(control('未知', 3).ok, false);
  assert.equal(control('红玛瑙', 1).ok, true);
  assert.equal(queued.length, 0);
  assert.equal(control('绿翡翠', 12).ok, true);
  assert.equal(control('绿翡翠', 1).ok, false);
  assert.equal(control('绿翡翠', 9, true).ok, true);
  assert.deepEqual(logs, ['🛑 【绿翡翠】已请求停止']);
  assert.equal(control('绿翡翠', 'bad').ok, true);
  await queued[0]();
  assert.deepEqual(gemPanelTypes(ctx.cgi).slice(0, 2).map(x => x.target), [1, 8]);
  resetSharkGemSession(ctx.cgi);
  await queued[1]();
});

test('面板自动合成仅使用当前库存，手动同步后再启动才消耗素材', async t => {
  let now = 1800000000000;
  t.mock.method(Date, 'now', () => now);
  t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
  const type = '红玛瑙';
  const model = { running: {}, panelTargets: {}, bag: {}, lastSync: 0, totalSynth: 0, log() {} };
  const originalCalls = [], localCalls = [];
  const serverBag = { vt2786: 3 };
  const env = { Model: model, GEM_ID_MAP, GEM_TYPES: [type], MAX_LV: 9, SYNTH_GAP: 1, Date,
    canSynth: id => model.bag[id] >= 3,
    synthOnce(id) { originalCalls.push(id); model.bag[id] -= 3; return true; },
    delay() {}, queryGemReq() { originalCalls.push('bag'); return serverBag; },
    applyBag(data) { model.bag[2786] = data.vt2786; return true; },
  };
  const originalRound = runInNewContext('(' + original('synthRound') + ')', env);
  let expectedDone, actualDone;
  env.synthRound = rules => (expectedDone = originalRound(rules));
  const callback = bytes.map(byte => byte ^ 123).subarray(7028).toString();
  assert.ok(callback.startsWith('(params) => {'));
  const start = runInNewContext('(' + callback.slice(0, callback.indexOf('\n}') + 2) + ')', env);
  const ctx = { qq: 'fixture', uId: 'cold', farm: {}, log() {}, noteAction() {},
    cgi: { callShark(_domain, path, params) {
      if (path.endsWith('2010058')) { localCalls.push('bag'); return { data: serverBag }; }
      localCalls.push(params.id);
      return { data: { code: 1 } };
    } },
  };
  async function compareRound() {
    start({ type, targetLv: 2 });
    await expectedDone;
    controlGemType(ctx, type, 2, false, run => (actualDone = run()));
    await actualDone;
    await new Promise(resolve => setImmediate(resolve));
    const state = gemPanelSnapshot(ctx.cgi);
    assert.deepEqual(localCalls, originalCalls);
    assert.equal(state.types[0].target, model.panelTargets[type]);
    assert.equal(state.types[0].running, model.running[type]);
    for (const key of ['roundSynth', 'totalSynth', 'lastSync', 'status']) assert.equal(state[key], model[key], key);
  }
  await compareRound();
  assert.deepEqual(localCalls, []);
  await runInNewContext('(' + original('fetchBagSnapshot') + ')()', env);
  await executeNativeModuleAction('mp_gem_yanling', 'gem_sync', ctx, {});
  await compareRound();
  now += 60000;
  await compareRound();
  assert.deepEqual(localCalls, ['bag', 2786]);
});

test('面板停止时等待当前合成回包，随后跳出该类型循环', async t => {
  t.mock.method(globalThis, 'setTimeout', f => queueMicrotask(f));
  let started, release, done;
  const inFlight = new Promise(resolve => { started = resolve; });
  const reply = new Promise(resolve => { release = resolve; });
  let writes = 0;
  const ctx = { qq: 'panel', farm: {}, log() {}, noteAction() {}, cgi: { callShark(_domain, path) {
    if (path.endsWith('2010058')) return { data: { vt2786: 12 } };
    writes++;
    started();
    return reply;
  } } };
  const queue = fn => (done = Promise.resolve().then(fn));
  await executeNativeModuleAction('mp_gem_yanling', 'gem_sync', ctx, {});
  controlGemType(ctx, '红玛瑙', 2, false, queue);
  await inFlight;
  assert.equal(gemPanelTypes(ctx.cgi)[0].running, true);
  controlGemType(ctx, '红玛瑙', 2, true, queue);
  assert.equal(gemPanelTypes(ctx.cgi)[0].running, false);
  assert.equal(gemPanelSnapshot(ctx.cgi).status, 'running');
  release({ data: { code: 1 } });
  await done;
  assert.equal(writes, 1);
  assert.equal(gemPanelSnapshot(ctx.cgi).status, 'done');
  assert.equal(gemPanelTypes(ctx.cgi)[0].running, false);
});


for (const [label, events] of [
  ['异常再空回包后成功', [new Error('network'), null, '{"code":1}']],
  ['空回包耗尽', [null, null, null, null]],
  ['无效 JSON 有返回即停', ['bad JSON']],
  ['JSON null 重试', ['null', '{"code":1}']],
]) {
  test('传输层与原包 requestWithRetry 对照：' + label, async t => {
    const expected = [], actual = [], delays = [];
    const id = 2786;
    const reply = i => {
      if (events[i] instanceof Error) throw events[i];
      return events[i];
    };
    const originalReply = await runInNewContext('(' + original('requestWithRetry') + ')({name:"batch"})', {
      Model: { log() {} }, REQ_MAX_RETRY: 3, REQ_RETRY_DELAY: 5,
      request() { expected.push(id); return reply(expected.length - 1); },
      delay(s) { delays.push(s * 1000); },
    });
    const waits = [];
    t.mock.method(globalThis, 'setTimeout', (cb, ms) => { waits.push(ms); queueMicrotask(cb); });
    const result = await executeNativeModuleAction('mp_gem_yanling', 'gem_batch', {
      qq: 'account', uId: 'target', farmNowSeconds: () => 1234, farm: {}, log() {}, noteAction() {},
      cgi: { callShark(domain, path, fields) {
        assert.equal(domain, 'nc'); assert.equal(path, 'magicexchange?act=2010072');
        assert.deepEqual(fields, { uinY: 'account', uIdx: 'target', farmTime: 1234, appid: '353', version: '', op: 2, id });
        actual.push(fields.id);
        return { data: reply(actual.length - 1) };
      } },
    }, { id });
    assert.deepEqual(actual, expected); assert.deepEqual(waits, delays);
    assert.equal(result.ok, originalReply?.code === 1);
  });
}

test('手动同步降级一次并合并局部库存，授权过期截断降级和重试', async () => {
  const trace = [];
  const responses = [{ data: { code: 0 } }, { data: { vt2786: 3 } }, { data: { vt2793: 2 } },
    { authExpired: true, message: 'expired', data: null }];
  const ctx = { qq: 'qq', uId: 'uid', farm: {}, log() {}, noteAction() {},
    onAuthExpired(reason) { trace.push(reason); },
    cgi: { callShark(_d, path, p) { trace.push([path.slice(-7), p.op, p.id]); return responses.shift(); } },
  };
  const sync = () => executeNativeModuleAction('mp_gem_yanling', 'gem_sync', ctx, {});
  assert.equal((await sync()).ok, true);
  assert.equal((await sync()).ok, true);
  const view = gemPanelSnapshot(ctx.cgi);
  assert.deepEqual(view.types.map(t => t.levels.length), [9, 9, 9, 9]);
  assert.deepEqual(view.types.map(t => t.levels[0].count), [3, 2, 0, 0]);
  assert.equal((await sync()).authExpired, true);
  assert.deepEqual(trace, [['2010058', undefined, undefined], ['2010072', 1, 2807],
    ['2010058', undefined, undefined], ['2010058', undefined, undefined], 'expired']);
});

test('逐孔范围、装备顺序、手动降级、装备快照和重复动作', async t => {
  const delays = [], slots = [];
  t.mock.method(globalThis, 'setTimeout', (cb, ms) => { delays.push(ms); queueMicrotask(cb); });
  const equips = [
    { equipIndex: 10, heroIndex: 17, equipType: 1, quality: 1, name: '普通狂战', gem: [0] },
    { equipIndex: 20, heroIndex: 17, equipType: 1, quality: 3, name: '史诗游侠', gem: [0, 0] },
    { equipIndex: 30, heroIndex: 18, equipType: 2, quality: 3, name: '史诗战士', gem: [2824] },
  ];
  let busy = 3;
  const ctx = { qq: 'fixture', uId: 'fixture', log() {}, noteAction() {},
    farm: { mpGemEmbedLv: 7, mpGemIgnoreEquipNames: '游侠', mpGemFallbackLowLv: false, mpGemUngemThreshold: 1 },
    cgi: { callShark(_domain, path, p) {
      if (path.endsWith('2010058')) return { data: { vt2786: 3, vt2822: 1 } };
      if (path.endsWith('2010039')) return { data: { code: 1, equip: structuredClone(equips.filter(eq => !p.heroindex || p.heroindex === eq.heroIndex)) } };
      assert.ok(path.endsWith('2010074'));
      slots.push([p.eid, p.place, p.gemid]);
      if (busy-- > 0) return { data: { ecode: -10000 } };
      const equip = equips.find(eq => eq.equipIndex === p.eid);
      equip.gem[p.place - 1] = p.gemid;
      return { data: { code: 1, equipAttr: { gem: [...equip.gem] } } };
    } },
  };
  const act = (action, heroIndex) => executeNativeModuleAction('mp_gem_yanling', action, ctx, { heroIndex });
  assert.equal((await act('gem_sync')).ok, true);
  assert.equal((await act('gem_embed_all', '17')).actions, 3);
  assert.deepEqual(slots, [...Array(4).fill([20, 1, 2822]), [20, 2, 2786], [10, 1, 2786]]);
  assert.deepEqual(delays, [3000, 3000, 3000, 1000, 1000, 1000]);
  assert.deepEqual(gemPanelSnapshot(ctx.cgi).equipGems, { 17: 3 });
  assert.equal((await act('gem_embed_all', '17')).actions, 0);
  assert.equal((await act('gem_ungem_all', '17')).actions, 3);
  assert.deepEqual(gemPanelSnapshot(ctx.cgi).equipGems, { 17: 0 });
  assert.equal((await act('gem_ungem_all', '')).actions, 1);
  assert.equal((await act('gem_ungem_all', '')).actions, 0);
  assert.deepEqual(slots.slice(-4), [[20, 1, 0], [20, 2, 0], [10, 1, 0], [30, 1, 0]]);
  assert.deepEqual(gemPanelSnapshot(ctx.cgi).types.map(t => t.levels.reduce((a, g) => a + g.count, 0)), [4,0,1,0]);
});

test('装备查询失败与无匹配装备分别回报失败和零动作', async () => {
  const ctx = { qq: 'q', farm: {}, log() {}, cgi: { callShark() { return { data: { code: 0 } }; } } };
  const unload = () => executeNativeModuleAction('mp_gem_yanling', 'gem_ungem_all', ctx);
  assert.equal((await unload()).ok, false);
  ctx.cgi.callShark = () => ({ data: { code: 1, equip: [] } });
  const empty = await unload();
  assert.equal(empty.ok, true);
  assert.equal(empty.actions, 0);
});

test('逐孔操作按原始部位和宝石键匹配，明确拒绝后继续后续孔位', async t => {
  const rows=readFunctions(bytes).rows;
  const core=['equipPriority','pickBestGem','updateEquipGemSnapshot','embedHero','ungemHeroEquips','applyBag','decBag','incBag'];
  const program=core.map(name=>rows.find(row=>row.name===name).source).join('\n');
  const appliedWaits=[];
  t.mock.method(globalThis,'setTimeout',(fn,ms)=>{appliedWaits.push(ms);queueMicrotask(fn);});

  async function replay(reference) {
    const stock=[
      {equipIndex:'010',heroIndex:'17',equipType:'01',quality:3,name:'史诗战士',gem:[0,'02786','2786']},
      {equipIndex:'020',heroIndex:'17',equipType:'1',quality:1,name:'普通武器',gem:[0,0]},
    ];
    const writes=[], logs=[], applied=[], counts=[], expectedWaits=[];
    const bag={2786:2,2787:1};
    const query=()=>structuredClone(stock);
    function write(eid,place,gemid) {
      writes.push([eid,place,gemid]);
      if (gemid && place===1) return {code:0,ecode:-2,direction:'该孔暂不可镶嵌'};
      if (!gemid && eid==='010') return {code:0,ecode:-3,direction:'该孔暂不可卸载'};
      const item=stock.find(eq=>eq.equipIndex===eid);
      item.gem[place-1]=gemid;
      return {code:1,equipAttr:{gem:item.gem.slice()}};
    }
    if (reference) {
      const model={bag,equipGems:{},log:line=>logs.push(line)};
      const env={Model:model,MAX_LV:9,GEM_ID_MAP,EQUIP_GEM_TYPE,ID_INFO:GEM_ID_INFO,gemName,
        NAME_ORDER:['狂战','战士','刺客','游侠'],QUALITY_ORDER:{'3':0,'2':1,'1':2},OP_GAP:1,
        matchHero:(eq,hero)=>Number(eq.heroIndex)===hero,isIgnored:()=>false,
        canUse:(id,count)=>Number(bag[id] || 0)>=count,getHeroEquips:query,gemOpReq:write,
        delay:seconds=>expectedWaits.push(seconds*1000)};
      for (const call of ['embedHero(17,1,false,true)','ungemHeroEquips(17,false,true)']) {
        applied.push(await runInNewContext(program+'\n'+call,env));
        counts.push(model.equipGems[17]);
      }
    } else {
      appliedWaits.length=0;
      const ctx={farm:{},log:(_,line)=>logs.push(line),noteAction(){},cgi:{callShark(_channel,path,p) {
        if (path.endsWith('2010058')) return {data:{vt2786:2,vt2787:1}};
        if (path.endsWith('2010039')) return {data:{code:1,equip:query()}};
        return {data:write(p.eid,p.place,p.gemid)};
      }}};
      await executeNativeModuleAction('mp_gem_yanling','gem_sync',ctx);
      for (const action of ['gem_embed_all','gem_ungem_all']) {
        const result=await executeNativeModuleAction('mp_gem_yanling',action,ctx,{heroIndex:17});
        assert.equal(result.ok,true);
        applied.push(result.actions);
        counts.push(gemPanelSnapshot(ctx.cgi).equipGems[17]);
      }
      expectedWaits.push(...appliedWaits);
    }
    return {writes,applied,counts,final:stock.map(eq=>eq.gem),waits:expectedWaits,
      refusals:logs.filter(line=>line.includes('失败(ecode='))};
  }
  const expected=await replay(true);
  assert.deepEqual(expected.writes,[['020',1,2787],['020',2,2787],['010',3,0],['020',2,0]]);
  assert.deepEqual(expected.applied,[1,1]);
  assert.deepEqual(expected.counts,[2,1]);
  assert.deepEqual(expected.waits,[1000,1000,1000,1000]);
  assert.deepEqual(await replay(false),expected);
});

test('一次成功回包改写多个孔时，后续操作使用新孔位和局部包裹', async t => {
  t.mock.method(globalThis, 'setTimeout', callback => queueMicrotask(callback));
  const rows = readFunctions(bytes).rows;
  const program = ['equipPriority', 'pickBestGem', 'updateEquipGemSnapshot', 'embedHero', 'ungemHeroEquips',
    'applyBag', 'decBag', 'incBag'].map(name => rows.find(row => row.name === name).source).join('\n');
  async function replay(reference) {
    const gear = [
      { equipIndex: 20, heroIndex: 17, equipType: 1, quality: 3, name: '史诗武器', gem: [0, 0, 0] },
      { equipIndex: 30, heroIndex: 17, equipType: 1, quality: 1, name: '普通武器', gem: [0] },
    ];
    const bag = { 2786: 1, 2787: 1 };
    const writes = [];
    const query = () => structuredClone(gear);
    function write(eid, place, gemid) {
      writes.push([eid, place, gemid]);
      const item = gear.find(eq => eq.equipIndex === eid);
      if (eid === 20 && place === 1) {
        item.gem = gemid ? [gemid, 2786, 0] : [0, 0, 0];
        return { code: 1, equipAttr: { gem: item.gem.slice() }, vt2786: gemid ? 0 : 1, vt2787: gemid ? 2 : 1 };
      }
      item.gem[place - 1] = gemid;
      return gemid ? { code: 1, vt2787: 1 } : { code: 1 };
    }
    const stages = [];
    if (reference) {
      const model = { bag, equipGems: {}, log() {} };
      const env = { Model: model, MAX_LV: 9, GEM_ID_MAP, EQUIP_GEM_TYPE, ID_INFO: GEM_ID_INFO, gemName,
        NAME_ORDER: ['狂战', '战士', '刺客', '游侠'], QUALITY_ORDER: { '3': 0, '2': 1, '1': 2 }, OP_GAP: 1,
        matchHero: (eq, hero) => eq.heroIndex === hero, isIgnored: () => false,
        canUse: (id, count) => (bag[id] || 0) >= count, getHeroEquips: query, gemOpReq: write, delay() {} };
      for (const action of ['embedHero(17,1,false,true)', 'ungemHeroEquips(17,false,true)']) {
        const done = await runInNewContext(program + '\n' + action, env);
        stages.push({ done, equipped: model.equipGems[17], bag: [bag[2786], bag[2787]] });
      }
    } else {
      const ctx = { farm: {}, log() {}, noteAction() {}, cgi: { callShark(_channel, path, p) {
        if (path.endsWith('2010058')) return { data: { vt2786: 1, vt2787: 1 } };
        if (path.endsWith('2010039')) return { data: { code: 1, equip: query() } };
        return { data: write(p.eid, p.place, p.gemid) };
      } } };
      await executeNativeModuleAction('mp_gem_yanling', 'gem_sync', ctx);
      for (const action of ['gem_embed_all', 'gem_ungem_all']) {
        const result = await executeNativeModuleAction('mp_gem_yanling', action, ctx, { heroIndex: 17 });
        assert.equal(result.ok, true);
        const snapshot = gemPanelSnapshot(ctx.cgi);
        stages.push({ done: result.actions, equipped: snapshot.equipGems[17],
          bag: snapshot.types[0].levels.slice(0, 2).map(level => level.count) });
      }
    }
    return { writes, stages, holes: gear.map(eq => eq.gem) };
  }
  const expected = await replay(true);
  assert.deepEqual(expected.writes, [[20, 1, 2787], [30, 1, 2787], [20, 1, 0], [30, 1, 0]]);
  assert.deepEqual(expected.stages, [{ done: 2, equipped: 3, bag: [0, 0] }, { done: 2, equipped: 0, bag: [1, 3] }]);
  assert.deepEqual(expected.holes, [[0, 0, 0], [0]]);
  assert.deepEqual(await replay(false), expected);
});

test('后台异常后的 600 秒唤醒会重新同步', async t => {
  let now = 1800000000000, reads = 0;
  t.mock.method(Date, 'now', () => now);
  const ctx = { qq: 'fault', uId: 'fault', log() {}, farm: { mpGemTypes: [], mpGemRoundGap: 1 },
    cgi: { callShark() { reads++; return { data: { vt2786: 0 } }; } } };
  const round = () => runGemSynthRound(ctx, false, 'shark');
  Object.defineProperty(ctx.farm, 'mpGemTypes', { configurable: true, get() { throw new Error('rule read'); } });
  assert.equal((await round()).ok, false);
  assert.equal(nextGemRoundAt(ctx.cgi), now + 600000);
  assert.equal(gemPanelSnapshot(ctx.cgi).status, 'error');
  Object.defineProperty(ctx.farm, 'mpGemTypes', { value: [] });
  now += 599999; await round(); assert.equal(reads, 1);
  now += 1; await round(); assert.equal(reads, 2);
  assert.equal(nextGemRoundAt(ctx.cgi), now + 3600000);
});


test('原包单类型循环对照：先合最高可用层，产物继续参与，满目标停止', async t => {
  const expected = [], actual = [], waits = [];
  const stock = { 2786: 9, 2787: 3, 2788: 2 };
  const model = { running: {}, totalSynth: 0, log() {} };
  const expectedCount = await runInNewContext('(' + original('synthRound') + ')({红玛瑙:4})', {
    Model: model, GEM_ID_MAP, SYNTH_GAP: 1,
    canSynth(id) { return stock[id] >= 3; }, synthOnce(id) {
      expected.push(id);
      stock[id] -= 3; stock[id + 1] = (stock[id + 1] || 0) + 1;
      return true;
    }, delay() {},
  });
  t.mock.method(globalThis, 'setTimeout', (cb, ms) => { waits.push(ms); queueMicrotask(cb); });
  const ctx = { qq: 'fixture', uId: 'priority', farm: { mpGemTypes: ['无效', '红玛瑙', '红玛瑙'], mpGemTargetLevel: 4 },
    log() {}, noteAction() {}, cgi: { callShark(_d, path, p) {
      if (path.endsWith('2010058')) return { data: { vt2786: 9, vt2787: 3, vt2788: 2 } };
      actual.push(p.id);
      return { data: { code: 1 } };
    } } };
  const result = await runGemSynthRound(ctx, true, 'shark');
  assert.deepEqual(actual, expected);
  assert.equal(result.totalSynth, expectedCount);
  assert.equal(gemPanelSnapshot(ctx.cgi).totalSynth, model.totalSynth);
  assert.deepEqual(waits, Array(expectedCount).fill(1000));
});

test('后台等级下限和忽略词在保存配置后生效，只镶各装备的专属类型', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const slots = [];
  const ctx = { qq: 'q', uId: 'u', log() {}, noteAction() {},
    farm: { mpGemTypes: ['绿翡翠'], mpGemTargetLevel: 1, mpGemPriorityHeroes: '17', mpGemIgnoreEquipNames: '游侠' },
    cgi: { callShark(_domain, path, fields) {
      if (path.endsWith('2010058')) return { data: { vt2786: 4, vt2793: 4, vt2800: 4, vt2807: 4 } };
      if (path.endsWith('2010039')) return { data: { code: 1, equip: [1,2,3,4,1].map((equipType, index) => ({
        equipType, name: index === 4 ? '游侠' : '普通', equipIndex: index + 1, heroIndex: 17, gem: [0, 0],
      })) } };
      slots.push([fields.eid, fields.gemid]);
      return { data: { code: 1 } };
    } } };
  assert.equal((await runGemSynthRound(ctx, true, 'shark')).embedded, 0);
  setGemEmbedConfig(ctx.cgi, { fallbackToLowLv: true, ignoreNames: '游侠', priorityHeroes: '17' });
  assert.equal((await runGemSynthRound(ctx, true, 'shark')).embedded, 4);
  assert.deepEqual(slots, [[1,2786],[2,2800],[3,2793],[4,2807]]);
});

test('目录九条真实规则与旧键读取，清单初始6和执行兜底12各自保留', async t => {
  const plugin = sharkPluginById('宝石合成[佚名]@1.1.0');
  assert.equal(plugin.modules[0].features[0].keys.length, 9);
  const rule = resolveStoredSharkRule(plugin, { rule: { 'shark.rule.embedLv': 4, embedOn: true, 'shark.rule.embedOn': false } });
  assert.equal(rule.roundGap, '6'); assert.equal(rule.embedLv, 4); assert.equal(rule.embedOn, true);
  const now = 1800000000000;
  t.mock.method(Date, 'now', () => now);
  for (const [gap, hours] of [[0,12], ['invalid',12], [48,24], ['6',6], ['1.5',1.5]]) {
    const ctx = { qq: 'q', uId: 'gap', farm: { mpGemRoundGap: gap }, log() {},
      cgi: { callShark() { return { data: { vt2786: 0 } }; } } };
    await runGemSynthRound(ctx, false, 'shark');
    assert.equal(nextGemRoundAt(ctx.cgi), now + hours * 3600000);
  }
});


test('模块入口常量固定了空回包 5 秒、两类忙码 3 秒及单步 1 秒', () => {
  const decoded = bytes.map(byte => byte ^ 123);
  const init = Buffer.from([
    0xbc, 9, 0x5f, 6, 0, 0xb7, 0x5f, 7, 0, 0xb5, 0x5f, 8, 0,
    0xbc, 12, 0x5f, 9, 0, 0xbc, 24, 0x5f, 10, 0, 0xb9, 0x5f, 11, 0,
    ...[12,13,14,15,16].flatMap(slot => [0xb7, 0x5f, slot, 0]), 0xb5, 0x5f, 17, 0,
  ]);
  assert.ok(decoded.subarray(36372, 36600).includes(init));
});

test('逐孔写入的空回复和忙码分别计时，普通失败继续下一孔，授权过期立即结束', async t => {
  const delays = [], calls = [], expired = [];
  t.mock.method(globalThis, 'setTimeout', (cb, ms) => { delays.push(ms); queueMicrotask(cb); });
  const replies = [{ data: null }, { data: { ecode: -10000 } }, { data: { code: 0 } },
    { data: { code: 1 } }, { authExpired: true, message: 'expired', data: null }];
  const ctx = { qq: 'q', uId: 'u', farm: {}, log() {}, noteAction() {}, onAuthExpired(m) { expired.push(m); },
    cgi: { callShark(_domain, path, p) {
      if (path.endsWith('2010039')) return { data: { code: 1, equip: [{ equipIndex: 12, gem: [2786,2787,2788,2789] }] } };
      calls.push(p.place);
      return replies.shift();
    } } };
  const r = await executeNativeModuleAction('mp_gem_yanling', 'gem_ungem_all', ctx);
  assert.deepEqual(calls, [1,1,1,2,3]); assert.deepEqual(delays, [5000,3000,1000,1000]);
  assert.equal(r.authExpired, true); assert.equal(r.actions, 1); assert.deepEqual(expired, ['expired']);
});

test('同账号后台时钟忙时不重复排队，停用或暂停均不启动', async () => {
  const { AccountWorker } = await import('../src/workers/scheduler.ts');
  const plugin = '宝石合成_佚名_1_1_0';
  let enabled = false, allowed = false, count = 0, reports = 0, release;
  const pending = new Promise(resolve => { release = resolve; });
  const host = { cgi: {}, gemRoundBusy: false, gemRuleRevision: 0, ranchAuthRevision: 1,
    canWork: () => allowed, sharkConfigProvider: () => ({ [plugin]: { enabled, rule: {} } }),
    async runShark(id) { assert.equal(id, plugin); count++; await pending; return { ok: true }; },
    onSharkRunResult() { reports++; } };
  const tick = () => AccountWorker.prototype.checkSharkGems.call(host);
  await tick(); enabled = true; await tick(); assert.equal(count, 0);
  allowed = true;
  const working = tick(); await tick(); assert.equal(count, 1);
  host.gemRuleRevision++; release(); await working;
  assert.equal(reports, 0);
  await tick(); assert.equal(count, 2); assert.equal(reports, 1);
});

test('字符串库存按原包的扣料、产物累加和局部回包顺序变化', async () => {
  const id = 2786, target = 2787;
  const bagReply = { vt2786: '6', vt2787: '2' };
  const replies = [{ code: 1 }, { code: 1, vt2787: '4' }, { code: 0, vt2786: 7 }];
  const model = { bag: {}, log() {} };
  const env = { Model: model, ID_INFO: { [id]: { type: '红玛瑙', lv: 1 }, [target]: { type: '红玛瑙', lv: 2 } },
    GEM_ID_MAP, SYNTH_RETRY: 3, SYNTH_COST: 3, MAX_LV: 9, ECODE_BUSY: -10000, gemName: String };
  for (const name of ['applyBag', 'incBag', 'decBag']) {
    const start = source.indexOf('function ' + name + '(');
    assert.ok(start >= 0);
    env[name] = runInNewContext('(' + source.slice(start, source.indexOf('\n}', start) + 2) + ')', env);
  }
  let reply;
  env.synthReq = () => reply;
  const synth = runInNewContext('(' + original('synthOnce') + ')', env);
  const ctx = { cgi: { callShark: (_domain, path) => ({ data: path.endsWith('2010058') ? bagReply : reply }) },
    farm: {}, log() {}, noteAction() {} };
  const act = action => executeNativeModuleAction('mp_gem_yanling', action, ctx, { id });
  env.applyBag(bagReply);
  await act('gem_sync');
  const counts = () => gemPanelSnapshot(ctx.cgi).types[0].levels.slice(0, 2).map(g => g.count);
  assert.deepEqual(counts(), ['6', '2']);
  for (reply of replies) {
    assert.equal((await act('gem_single')).ok, await synth(id));
    assert.deepEqual(counts(), [model.bag[id], model.bag[target]]);
  }
});

test('合成产物按原始编号查表，明确拒绝更新库存并继续下一类型', async t => {
  const rules = {红玛瑙: 3, 蓝水晶: 3, 绿翡翠: 3};
  const initial = {vt2786: 3, vt2787: 2, vt2800: 3, vt2801: 2, vt2793: 0};
  const replies = {
    2786: {code: 1, targetid: '02787'},
    2800: {code: 1, targetid: '2801', vt2800: 1},
    2801: {code: 0, ecode: -3, direction: '材料不足', vt2801: 2, vt2793: 3},
    2793: {code: 1},
  };
  const expected = [], actual = [], expectedLogs = [], actualLogs = [], expectedWaits = [], actualWaits = [];
  const model = {bag: {}, running: {}, totalSynth: 0, log: line => expectedLogs.push(line)};
  const names = ['applyBag', 'decBag', 'incBag', 'synthOnce', 'synthRound'];
  const records = readFunctions(bytes).rows;
  const program = names.map(name => records.find(row => row.name === name).source).join('\n');
  const count = await runInNewContext(program + '\napplyBag(initial); synthRound(rules)', {
    rules, initial, Model: model, GEM_ID_MAP, ID_INFO: GEM_ID_INFO, gemName,
    MAX_LV: 9, SYNTH_COST: 3, SYNTH_GAP: 1, SYNTH_RETRY: 3, ECODE_BUSY: -10000,
    canSynth: id => (model.bag[id] || 0) >= 3,
    synthReq(op, id) {
      expected.push([op, id]);
      return replies[id];
    },
    delay: seconds => expectedWaits.push(seconds * 1000),
  });

  t.mock.method(globalThis, 'setTimeout', (callback, ms) => { actualWaits.push(ms); queueMicrotask(callback); });
  const ctx = {qq: 'fixture', uId: 'fixture', farm: {mpGemTypes: Object.keys(rules), mpGemTargetLevel: 3},
    noteAction() {}, log: (_channel, line) => actualLogs.push(line),
    cgi: {callShark(channel, endpoint, form) {
      assert.equal(channel, 'nc');
      if (endpoint.endsWith('2010058')) return {data: initial};
      assert.equal(endpoint, 'magicexchange?act=2010072');
      actual.push([form.op, form.id]);
      assert.ok(Object.hasOwn(replies, form.id));
      return {data: replies[form.id]};
    }},
  };
  const result = await runGemSynthRound(ctx, true, 'shark');
  assert.equal(result.totalSynth, count);
  assert.equal(result.totalSynth, 3);
  assert.deepEqual(actual, expected);
  assert.deepEqual(actual, [[1, 2786], [1, 2800], [1, 2801], [1, 2793]]);
  assert.deepEqual(actualWaits, expectedWaits);
  assert.deepEqual(actualLogs, ['✅ 背包快照已同步(查询接口)', ...expectedLogs]);
  const snapshot = gemPanelSnapshot(ctx.cgi);
  assert.equal(snapshot.status, model.status);
  assert.equal(snapshot.roundSynth, model.roundSynth);
  for (const {levels} of snapshot.types) {
    for (const {id, count} of levels) assert.equal(count, model.bag[id] || 0, String(id));
  }
});

test('首次同步期间保存的规则决定本轮材料与下次唤醒', async t => {
  const now = Date.now();
  t.mock.method(Date, 'now', () => now);
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const writes = [];
  const ctx = { farm: { mpGemTypes: [], mpGemRoundGap: 6 }, log() {}, noteAction() {},
    cgi: { callShark(_domain, path, fields) {
      if (path.endsWith('2010058')) {
        setGemEmbedConfig(ctx.cgi, { gemTypes: ['未知', '绿翡翠'], gemTargetLv: 2, roundGap: 1.5, embedOn: false });
        return { data: { vt2786: 3, vt2793: 9, vt2794: 3 } };
      }
      writes.push(fields.id);
      return { data: { code: 1 } };
    } } };
  assert.equal((await runGemSynthRound(ctx, false, 'shark')).totalSynth, 3);
  assert.deepEqual(writes, [2793, 2793, 2793]);
  assert.equal(nextGemRoundAt(ctx.cgi), now + 5400000);
});

test('装备查询期间保存新规则，本次保留原守卫范围并采用新的忽略词与回退', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const trace = [];
  const ctx = { farm: { mpGemTypes: ['红玛瑙'], mpGemTargetLevel: 1, mpGemPriorityHeroes: '17', mpGemEmbedLv: 7 },
    log() {}, noteAction() {}, cgi: { callShark(_domain, path, fields) {
      if (path.endsWith('2010058')) return { data: { vt2786: 2 } };
      if (path.endsWith('2010039')) {
        trace.push(fields.heroindex);
        setGemEmbedConfig(ctx.cgi, { priorityHeroes: '88', ignoreNames: '游侠', fallbackToLowLv: true });
        return { data: { code: 1, equip: ['战士', '游侠'].map((name, i) =>
          ({ name, equipType: 1, equipIndex: '00' + i, heroIndex: 17, gem: [0] })) } };
      }
      trace.push([fields.eid, fields.place, fields.gemid]);
      return { data: { code: 1 } };
    } } };
  assert.equal((await runGemSynthRound(ctx, true, 'shark')).embedded, 1);
  assert.deepEqual(trace, [17, ['000', 1, 2786]]);
  assert.deepEqual(gemPanelSnapshot(ctx.cgi).equipGems, { 17: 1 });
});

test('严格卸载读取插件阈值和忽略名单，手动卸载覆盖两项限制', async t => {
  t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
  const writes = [];
  const items = ['战士', '游侠'].map((name, index) =>
    ({ name, equipIndex: String(index).padStart(3, '0'), heroIndex: 17, gem: [2786, 2787] }));
  const ctx = { farm: { mpGemUngemThreshold: 1 }, cgi: { callShark(_channel, path, p) {
    if (path.endsWith('2010039')) return { data: { code: 1, equip: structuredClone(items) } };
    writes.push([p.eid, p.place, p.gemid]);
    items[Number(p.eid)].gem[p.place - 1] = 0;
    return { data: { code: 1 } };
  } }, log() {}, noteAction() {} };
  setGemEmbedConfig(ctx.cgi, { ungemThreshold: 2, ignoreNames: '游侠' });
  assert.equal((await ungemHeroEquips(ctx, 17, true, false)).done, 1);
  assert.deepEqual(writes, [['000', 1, 0]]);
  const result = await executeNativeModuleAction('mp_gem_yanling', 'gem_ungem_all', ctx, { heroIndex: 17 });
  assert.equal(result.actions, 3);
  assert.deepEqual(writes.slice(1), [['000', 2, 0], ['001', 1, 0], ['001', 2, 0]]);
  assert.equal(gemPanelSnapshot(ctx.cgi).equipGems[17], 0);
});
