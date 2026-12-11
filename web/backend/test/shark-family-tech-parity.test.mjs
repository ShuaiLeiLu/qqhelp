import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { runInNewContext } from 'node:vm';
import { FAMILY_TECH_LIST, getFamilyTechShowData, parseTechSpecs, resetFamilyTechSession,
  runFamilyTechPlugin, runFamilyTechUpgrade } from '../src/workers/modules/familyTech.ts';
import { sharkHostRestartAt, sharkHostRestartDelay } from '../src/shark/hostRestart.ts';
import { runSharkPlugin } from '../src/shark/engine.ts';

const dir = '家族科技升级[佚名]@1.0.0';
const member = path => readFileSync(new URL('../../../_shark/' + dir + '/' + path, import.meta.url));
function decode(path, hash) {
  const bytes = member(path);
  assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
  return bytes.map(byte => byte ^ 123);
}
const main = decode('main.jsc', '32c750737052b32e34b9b4cbd72530af281919378a5b4a1c71b6c175cf3ad825');
const utils = decode('src/utils.jsc', '8f2c775c6f18f001298d66ac8e7a66f953ccf53fe710c8480d166464d4ec9b0b');
function declaration(buf, offset) {
  const start = buf.subarray(offset).toString();
  return start.slice(0, start.indexOf('\n}') + 2);
}
const source = [355, 1388].map(i => declaration(utils, i)).concat(
  [3196, 3539, 3850, 5064, 7379, 8421, 9252, 9611, 10246, 11215, 12107, 14085, 18569, 21312, 22189, 22434]
    .map(i => declaration(main, i))).join('\n');
const defs = [...member('panel.vue').toString().split('const TECH_LIST = [')[1].split('];')[0]
  .matchAll(/name: '([^']+)', max: (\d+)/g)].map(([_, name, max], i) =>
    ({ name, max: Number(max), id: i + 1, code: i < 15 ? 52700 + i : 53790 + i - 15 }));
const TECH_MAP = Object.fromEntries(defs.map(({ name, ...rest }) => [name, rest]));
const goodIndex = { code: 1, techpoint: 40000, c_52700: 5, d_52700: 2 };
const allFull = { code: 1, techpoint: 9876, ...Object.fromEntries(defs.map(d => ['l_' + d.code, d.max])) };

test('6.2.7 宿主机器码向量：拼接分隔、时钟差、跨块和组合候选', () => {
  const stamp = 1733716800000;
  assert.equal(sharkHostRestartAt('A', 'BC', 'random', stamp), stamp + 23508624);
  const dir = '家族科技升级[佚名]@1.0.0';
  for (const [correction, expected] of [[-5000, 1733740386047], [0, 1733741771561], [5000, 1733739421924]]) {
    assert.equal(sharkHostRestartAt('qq', dir, 'random', stamp, correction), expected);
    assert.equal(sharkHostRestartDelay('qq', dir + '.spz', 'random', stamp + correction, correction), expected);
  }
  for (const [wall, correction, expected] of [[1796831999999, 0, 1796832001000],
    [1796831999999, 5000, 1796918396000], [1796832000001, -5000, 1796832006000]]) {
    assert.equal(sharkHostRestartAt('A', 'B', 'newday', wall, correction), expected);
  }
  assert.equal(sharkHostRestartDelay('AB', 'C', 'random', stamp, stamp), 22703699);
  assert.equal(sharkHostRestartDelay('A', 'BC', 'random', stamp + 1, stamp + 1), 24711475);
  assert.equal(sharkHostRestartDelay('A', 'BC', 'random', stamp, stamp - 12345), 23520969);
  assert.equal(sharkHostRestartDelay('A'.repeat(63), 'B'.repeat(65), 'random', stamp, stamp), 25089286);
  assert.equal(sharkHostRestartDelay('A', 'BC', 'random', stamp, stamp + 1), undefined);
  assert.equal(sharkHostRestartDelay('A', 'BC', 'random&newday', stamp, stamp + 1), 43200999);
  assert.equal(sharkHostRestartDelay('A', 'BC', 'random&newday', stamp, stamp + 43201000), 0);
  assert.equal(sharkHostRestartDelay('A', 'BC', 'random&newday', stamp, stamp + 43201001), undefined);
});

test('纯 newday 在装载日期的次日零点一秒重载，包括零点首秒内装载', () => {
  for (const [stamp, delay] of [
    [1796745600000, 86401000], [1796745600999, 86400001], [1796745601000, 86400000],
    [1796788800532, 43200468], [1796831999999, 1001],
  ]) {
    assert.equal(sharkHostRestartAt('A', 'B', 'newday', stamp), stamp + delay);
  }
});

test('manifest, active template, host methods, map constants', () => {
  const manifest = JSON.parse(member('shark.json5'));
  assert.deepEqual(manifest['default-rule'], { techName: '', reservePoint: 30000 });
  assert.equal(manifest.restart, 'random');
  assert.equal(manifest.order, 1);
  const active = path => member(path).toString().replace(/<!--[\s\S]*?-->/g, '');
  assert.doesNotMatch(active('panel.vue'), /<template>/);
  assert.doesNotMatch(active('rule.vue'), /<el-button/);
  assert.match(active('rule.vue'), /v-model="shark.rule.techName"/);
  assert.match(active('rule.vue'), /v-model="shark.rule.reservePoint"/);
  assert.deepEqual(FAMILY_TECH_LIST, defs);
  // BC_VERSION 19 module prologue: 60, 15, 5 and 30000 stored in adjacent captures.
  assert.ok(main.subarray(22851).includes(Buffer.from('bc3c5f0600bc0f5f0700b95f0800bd30755f0900','hex')));
  // Read each QuickJS map initializer in sequence (integer followed by define_field).
  const code = main.subarray(22851);
  let pos = code.indexOf(Buffer.from('0b0bb54c4a010000','hex')) + 1;
  function integer() {
    const op = code[pos++];
    if (op === 0xbc) return code.readInt8(pos++);
    if (op === 1) { const n = code.readInt32LE(pos); pos += 4; return n; }
    assert.ok(op >= 0xb4 && op <= 0xbb);
    return op - 0xb4;
  }
  function field() { assert.equal(code[pos], 0x4c); pos += 5; }
  for (const def of defs) {
    assert.equal(code[pos++], 11);
    assert.equal(integer(), def.id); field();
    assert.equal(integer(), def.code); field();
    assert.equal(integer(), def.max); field(); field();
  }
});

function original(rule, respond, calls, version = '1', delay = async () => {}, logger = { log() {}, error() {} }) {
  const host = { state: { status: 'idle', techpoint: 0, coupon: 0, levels: [], logs: [], lastResult: '' },
    player: { uin: 'qq', uinY: 'qq', uIdx: 'uid', version, rule }, logger,
    request: async ({ url, data }) => { calls.push([url.slice(5), { ...data }]); return respond(data); },
    delay, Date, TECH_MAP, MAX_ROUND: 60, REQUEST_TIMEOUT: 15, MAX_RETRY: 5,
    DEFAULT_RESERVE: 30000, DEBUG: false };
  return runInNewContext(source + '\n;({runTask, runMain, manualUpgrade, getShowData, parseTechSpecs})', host);
}

const messages = logs => Array.from(logs, line => line.replace(/^\[[^\]]+\] /,''));

function context(rule, handler) {
  return { qq: 'qq', uId: 'uid', cgi: { callShark: handler }, log() {}, noteAction() {},
    onAuthExpired() {}, farm: { familyTechPriority: rule.techName, familyTechKeepPoints: rule.reservePoint } };
}

function shortDelays(t) {
  const real = globalThis.setTimeout;
  t.mock.method(globalThis, 'setTimeout', (cb, ms) => ms === 15000 ? real(cb, ms) : queueMicrotask(cb));
}

test('rule parsing agrees with original for duplicates, fuzzy names, limits and parseInt', () => {
  const host = original({}, assert.fail, []);
  for (const rule of ['', '队伍=2，生命=3、队伍  队伍=3', '远征精通=20x', '=2', '无名', '诛仙队伍=3', '家族队伍=0']) {
    assert.deepEqual(parseTechSpecs(rule), JSON.parse(JSON.stringify(host.parseTechSpecs(rule))));
  }
  assert.equal(parseTechSpecs('constructor').ok, false);
});

const unknown = () => new Promise(() => {});
const cases = [
  ['空计划遍历全部满级', '', () => allFull],
  ['依序达标和零点券', '远征队伍=1、诛仙生命=1', (p, n) =>
    p.act === 'index' ? { code: 1, techpoint: 40000, l_52700: n > 1 ? 1 : 0, l_53795: n > 4 ? 1 : 0 } : { code: 1, lv: 1 }],
  ['重复规则与等额点券', '远征队伍=2,远征队伍=1', (p, n) =>
    p.act === 'index' ? { ...goodIndex, l_52700: n > 2 ? 1 : 0 } : { code: 1, coupon: 2, lv: 1 }],
  ['保留等值全局停止', '队伍,防御', () => ({ ...goodIndex, techpoint: 30005 })],
  ['余额不足全局停止', '队伍,防御', p => p.act ? goodIndex : { code: 1, coupon: 1 }],
  ['查券失败由服务端校验', '队伍', p => p.act === 'index' ? goodIndex : { code: 0, direction: '点券数量不足' }],
  ['升级失败停止', '队伍', p => p.act === 'index' ? { code: 1, techpoint: 40000 } : { code: 0, direction: '科技点数不足' }],
  ['主页失败仅末次刷新', '', () => ({ code: 0, direction: '查询拒绝' })],
  ['严格成功码', '', () => ({ code: '1', techpoint: 60000 })],
  ['逐项轮数上限', '远征队伍,家族队伍', p => p.act === 'index' ? { code: 1, techpoint: 40000, l_52707: 2 } : { code: 1, lv: 1 }],
  ['主页仅含升级回包的大写字段', '队伍=1', () => ({code:1, techPoint:90000})],
  ['回读保留前导零和原始类型', '队伍=2', () => ({code:1, techpoint:'00057', l_52700:'02'})],
  ['缺失余额与显式 null 分开', '队伍', (_p,n) => n === 1 ? {code:1} : {code:1,techpoint:null}],
  ['非数值成本由升级回包裁决', '队伍=1', p => p.act === 'index'
    ? {code:1,techpoint:39999,c_52700:'未知'} : {code:0,direction:'科技点数不足'}],
  ['规则无效零请求', '远征队伍=8', assert.fail],
  ['升级成功但缺等级与消耗字段','队伍=1',(p,n)=>p.act==='index'
    ? {code:1,techpoint:40000,l_52700:n>1?1:0}:{code:1}],
  ['主页失败原文只取前200字符','队伍',()=>({code:0,detail:'拒绝'.repeat(150)} )],
  ['末次刷新被拒仍保留升级结果','队伍=1',(p,n)=>{
    if(n===4)throw Error('回读中断');
    return p.act==='index'?{code:1,techpoint:40000,l_52700:n>1?1:0}:{code:1,lv:1};
  }],
];
for (const [name, techName, response] of cases) test('原包函数与本地插件请求及最终快照：' + name, async t => {
  shortDelays(t);
  t.mock.method(Date, 'now', () => 1700000000000);
  const rule = { techName, reservePoint: 30000 };
  const expected = [], actual = [];
  const host = original(rule, data => response(data, expected.length), expected);
  await host.manualUpgrade({});
  const ctx = context(rule, async (channel, path, params) => {
    assert.equal(channel, 'nc');
    actual.push([path, params]);
    return { ok: true, data: response(params, actual.length) };
  });
  const result = await runSharkPlugin(dir, rule, { runFamilyTech: r => runFamilyTechPlugin(ctx,
    { techNameOverride: r.techName, reserveOverride: r.reservePoint }, true) });
  assert.deepEqual(actual, expected);
  const data = getFamilyTechShowData(ctx.cgi), orig = await host.getShowData();
  assert.equal(data.status, orig.status);
  assert.equal(data.coupon, orig.coupon);
  assert.equal(data.techpoint, orig.techpoint);
  assert.equal(data.lastResult, orig.lastResult);
  assert.deepEqual(messages(data.logs),messages(orig.logs));
  assert.deepEqual(data.levels, structuredClone(orig.levels));
  assert.equal(result.actions, orig.logs.filter(line => line.includes('✅')).length);
});

test('插件按数字 code 接受主页、查券和升级，下一项普通拒绝后只刷新主页', async t => {
  shortDelays(t);
  t.mock.method(Date, 'now', () => 1700000000000);
  const rule = {techName: '远征队伍=1、家族队伍=1、诛仙队伍=1', reservePoint: 0};
  function server() {
    let firstLevel = 0;
    let points = 12;
    let coupon = 2;
    return p => {
      if (p.act === 'index') return {code: 1, errorCode: -1, techpoint: String(points), l_52700: firstLevel,
        c_52700: 5, d_52700: 2, c_52707: 1};
      if (p.act === undefined) return {code: 1, errorCode: -1, coupon};
      assert.equal(p.act, 'techup');
      if (p.id === '8') return {code: 0, direction: '当前无法升级'};
      assert.equal(p.id, '1');
      assert.equal(firstLevel, 0);
      points -= 5;
      coupon -= 2;
      return {code: 1, errorCode: -1, lv: ++firstLevel, consume: 5, techPoint: points};
    };
  }
  const expected = [];
  const host = original(rule, server(), expected);
  await host.manualUpgrade({});
  const actual = [];
  const respond = server();
  const ctx = context(rule, async (channel, path, params) => {
    assert.equal(channel, 'nc');
    actual.push([path, params]);
    const data = respond(params);
    return {ok: !(Number(data.errorCode) < 0), data};
  });
  const result = await runFamilyTechPlugin(ctx, {}, true);
  assert.deepEqual(actual, expected);
  assert.deepEqual(actual.map(([, p]) => p.id ? `${p.act}:${p.id}` : p.act ?? 'coupon'),
    ['index', 'coupon', 'techup:1', 'index', 'index', 'techup:8', 'index']);
  assert.equal(result.upgraded, 1);
  const state = getFamilyTechShowData(ctx.cgi);
  const orig = structuredClone(await host.getShowData());
  assert.deepEqual({...state, logs: messages(state.logs)}, {...orig, logs: messages(orig.logs)});
  assert.equal(state.status, 'done');
  assert.equal(state.techpoint, '7');
  assert.equal(state.lastResult, '远征队伍 升到1级');
});

test('升级回执的剩余点数只用于日志，下一项以新主页余额判断保留线', async t => {
  shortDelays(t);
  t.mock.method(Date, 'now', () => 1700000000000);
  const rule = { techName: '远征队伍=1、家族队伍=1', reservePoint: 3 };
  async function replay(local) {
    const calls = [];
    const verificationStarted = Promise.withResolvers();
    const releaseVerification = Promise.withResolvers();
    let indexReads = 0;
    async function respond(params) {
      if (params.act === undefined) return { code: 1, coupon: 2 };
      if (params.act === 'techup') return { code: 1, lv: 1, consume: 5, techPoint: 10 };
      assert.equal(params.act, 'index');
      indexReads++;
      if (indexReads === 2) {
        verificationStarted.resolve();
        await releaseVerification.promise;
      }
      return { code: 1, techpoint: ['00015', '00010', '00008', '00008'][indexReads - 1],
        l_52700: indexReads === 1 ? 0 : 1, c_52700: 5, d_52700: 2, c_52707: 5, d_52707: 1 };
    }
    const host = original(rule, respond, calls);
    const ctx = context(rule, async (_channel, path, params) => {
      calls.push([path, params]);
      return { ok: true, data: await respond(params) };
    });
    const readState = () => local ? getFamilyTechShowData(ctx.cgi) : host.getShowData();
    const task = local ? runFamilyTechPlugin(ctx, {}, true) : host.manualUpgrade({});
    await Promise.race([verificationStarted.promise, task.then(() => assert.fail('任务未读取升级后的首页'))]);
    const pending = structuredClone(await readState());
    releaseVerification.resolve();
    const result = await task;
    if (local) assert.equal(result.upgraded, 1);
    const final = structuredClone(await readState());
    return { calls, pending: { ...pending, logs: messages(pending.logs) }, final: { ...final, logs: messages(final.logs) } };
  }
  const expected = await replay(false);
  assert.deepEqual(await replay(true), expected);
  assert.deepEqual(expected.calls.map(([, p]) => p.id ? `${p.act}:${p.id}` : p.act ?? 'coupon'),
    ['index', 'coupon', 'techup:1', 'index', 'index', 'index']);
  assert.equal(expected.pending.status, 'running');
  assert.equal(expected.pending.techpoint, 15);
  assert.equal(expected.pending.levels[0].lv, 0);
  assert.equal(expected.pending.lastResult, '远征队伍 升到1级');
  assert.ok(expected.pending.logs.includes('✅ 远征队伍 升到1级 | 消耗5 | 剩10'));
  assert.equal(expected.final.status, 'done');
  assert.equal(expected.final.techpoint, '00008');
  assert.equal(expected.final.coupon, 2);
  assert.equal(expected.final.levels[0].lv, 1);
  assert.ok(expected.final.logs.includes('🛑 科技点不足: 拥有8 ≤ 保留3+需5, 停止'));
});

test('HTTP 失败或授权过期时，成功码也不会确认升级', async t => {
  shortDelays(t);
  for (const terminal of [{httpStatus: 503}, {authExpired: true}]) {
    const calls = [];
    const ctx = context({techName: '远征队伍=1、家族队伍=1', reservePoint: 0}, async (_channel, _path, p) => {
      calls.push(p.act);
      if (p.act === 'index') return {ok: true, data: {code: 1, techpoint: 12, c_52700: 5}};
      return {ok: false, data: {code: 1, lv: 1}, message: '请求终止', ...terminal};
    });
    const result = await runFamilyTechPlugin(ctx, {}, true);
    assert.equal(result.upgraded, 0);
    assert.deepEqual(calls, terminal.authExpired ? ['index', 'techup'] : ['index', 'techup', 'index']);
  }
});

test('15 秒边界：读状态/写升级超时全局停止，查券超时只降级为服务端校验', async t => {
  let deadline;
  t.mock.method(globalThis, 'setTimeout', (cb, ms) => { if (ms === 15000) deadline = cb; else queueMicrotask(cb); });
  for (const act of ['index', 'coupon', 'techup']) {
    let hung = false;
    const actions = [];
    const ctx = context({ techName: '队伍' }, async (_channel, _path, data) => {
      const op = data.act || 'coupon';
      actions.push(op);
      if (op === act && !hung) { hung = true; queueMicrotask(deadline); return unknown(); }
      return { ok: true, data: op === 'techup' ? { code: 0 } : { ...goodIndex, coupon: 3 } };
    });
    await runFamilyTechUpgrade(ctx);
    assert.deepEqual(actions, act === 'index' ? ['index', 'index'] : ['index', 'coupon', 'techup', 'index']);
    assert.match(getFamilyTechShowData(ctx.cgi).logs.join('\n'), /超时\(15s\)/);
  }
});

for(const failure of ['reject','timeout']){
  test('查询、查券和升级的逐行日志与原包相同 '+failure,async t=>{
    shortDelays(t);
    t.mock.method(Date,'now',()=>1700000000000);
    const rule={techName:'远征队伍=1',reservePoint:0};
    for(const stage of ['index','coupon','techup']){
      function responder(){
        let attempted=false,upgraded=false;
        return async params=>{
          const act=params.act??'coupon';
          if(act===stage && !attempted){
            attempted=true;
            if(failure==='reject')throw Error('离线连接中断');
            return unknown();
          }
          if(act==='index')return {...goodIndex,l_52700:upgraded?1:0};
          if(act==='techup')upgraded=true;
          return {code:1,coupon:2,lv:1,consume:5,techPoint:39995};
        };
      }
      const expected=[],actual=[];
      const host=original(rule,responder(),expected);
      await host.manualUpgrade({});
      const respond=responder();
      const ctx=context(rule,async (_channel,path,params)=>{
        actual.push([path,params]);return {ok:true,data:await respond(params)};
      });
      await runFamilyTechPlugin(ctx,{techNameOverride:rule.techName,reserveOverride:0},true);
      assert.deepEqual(actual,expected);
      assert.deepEqual(messages(getFamilyTechShowData(ctx.cgi).logs),messages((await host.getShowData()).logs));
    }
  });
}

test('授权失效和冷却逐站停止，查券失败不能吞掉授权结果', async t => {
  shortDelays(t);
  for (const stop of ['index', 'coupon', 'techup', 'final']) {
    for (const flag of ['authExpired', 'banUntil', 'freqCooldownUntil']) {
      const actions = [];
      let expired = 0;
      const ctx = context({ techName: '队伍=1' }, async (_channel, _path, p) => {
        const op = p.act || 'coupon';
        actions.push(op);
        if (op === stop || (stop === 'final' && actions.length === 5))
          return { ok: false, [flag]: true, message: flag };
        return { ok: true, data: { ...goodIndex, coupon: 3, l_52700: actions.length >= 4 ? 1 : 0 } };
      });
      ctx.onAuthExpired = () => expired++;
      const r = await runFamilyTechUpgrade(ctx);
      assert.equal(r.ok, false);
      assert.equal(expired, Number(flag === 'authExpired'));
      assert.equal(actions.length, { index: 1, coupon: 2, techup: 3, final: 5 }[stop]);
    }
  }
});

test('重入拒绝、账号隔离与 500 条缓存，不因读取快照发送请求', async t => {
  shortDelays(t);
  let release;
  const ctx = context({ techName: '' }, () => new Promise(resolve => { release = () => resolve({ ok: true, data: allFull }); }));
  const first = runFamilyTechUpgrade(ctx, { singleTechId: 1 });
  const idle = context({}, assert.fail);
  for (let i = 0; i < 502; i++) {
    assert.equal((await runFamilyTechUpgrade(ctx)).summary, '任务正在运行中');
  }
  assert.equal(getFamilyTechShowData(ctx.cgi).logs.length, 500);
  assert.equal(getFamilyTechShowData(ctx.cgi).status, 'running');
  assert.equal(getFamilyTechShowData(idle.cgi).status, 'idle');
  release();
  await first;
  assert.equal(getFamilyTechShowData(ctx.cgi).status, 'done');
  resetFamilyTechSession(ctx.cgi);
  assert.equal(getFamilyTechShowData(ctx.cgi).status, 'idle');
});

test('只有启动外层异常按 600 秒退避，最多五次。普通停止和规则错误交给 random', async t => {
  let clock = 0;
  t.mock.method(Date, 'now', () => clock);
  const ctx = context({}, assert.fail);
  ctx.log = () => { throw Error('启动故障'); };
  for (let i = 1; i <= 5; i++) {
    const r = await runFamilyTechPlugin(ctx, {}, false);
    assert.equal(r.nextWakeAt, i === 5 ? 22448256 : clock + 600000);
    if (i < 5) clock += 600000;
  }
  assert.equal(getFamilyTechShowData(ctx.cgi).status, 'error');
  assert.deepEqual(messages(getFamilyTechShowData(ctx.cgi).logs),[
    '❌ 达到最大重试次数, 停止自动任务',
    ...[5,4,3,2,1].map(attempt=>'❌ 启动出错: 启动故障, 600s后重试('+attempt+'/5)'),
  ]);
  ctx.log = () => {};
  const r = await runFamilyTechPlugin(ctx, { techNameOverride: '无名' }, false);
  assert.equal(r.nextWakeAt, clock + 24213240);
});

test('工作器手动入口：未登录、保存的规则、null 回退、单次覆盖和显式大额保留', async t => {
  shortDelays(t);
  const { AccountWorker } = await import('../src/workers/scheduler.ts');
  const plugin = '家族科技升级_佚名_1_0_0';
  const saved = { techName: '诛仙生命=1', reservePoint: 20 };
  const actions = [];
  let point = 25;
  const ctx = context({}, async (_ch, _ep, p) => {
    actions.push(p.act);
    return { ok: true, data: { code: 1, techpoint: point, c_53795: 5, l_53795: actions.includes('techup') ? 1 : 0, lv: 1 } };
  });
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { loggedIn: false, qq: 'qq', uId: 'uid' }, cgi: ctx.cgi,
    sharkConfigProvider: () => ({ [plugin]: { enabled: true, rule: saved } }),
    workGate: () => () => true, nativeCtx: () => ctx,
  });
  assert.equal((await worker.runSharkPluginNow(plugin)).ok, false);
  assert.equal(actions.length, 0);
  worker.session.loggedIn = true;
  assert.equal((await worker.runSharkPluginNow(plugin, { reservePoint: '2' })).actions, 0);
  assert.deepEqual(actions, ['index', 'index']);
  actions.length = 0;
  assert.equal((await worker.runSharkPluginNow(plugin, { techName: null, reservePoint: null })).actions, 0);
  assert.deepEqual(actions, ['index', 'index']);
  actions.length = 0;
  assert.equal((await worker.runSharkPluginNow(plugin, { reservePoint: 0 })).actions, 1);
  assert.deepEqual(actions, ['index', 'techup', 'index', 'index']);
  assert.equal(worker.getFamilyTechShowData().lastResult, '诛仙生命 升到1级');
  assert.ok(worker.getFamilyTechShowData().logs.some(line=>line.endsWith('🖐️ 手动触发升级: techName=(空), reservePoint=0')));
  actions.length = 0;
  point = 150000000;
  assert.equal((await worker.runSharkPluginNow(plugin, { techName:'诛仙生命', reservePoint: 200000000 })).actions, 0);
  assert.ok(worker.getFamilyTechShowData().logs.some(line=>line.endsWith('🖐️ 手动触发升级: techName=诛仙生命, reservePoint=200000000')));
  assert.deepEqual(actions, ['index', 'index']);
  assert.deepEqual(saved, { techName: '诛仙生命=1', reservePoint: 20 });
  const loadedAt = 1733716800000;
  let wallMs = loadedAt;
  t.mock.method(Date, 'now', () => wallMs);
  const originalCall = ctx.cgi.callShark;
  ctx.cgi.callShark = (...args) => { wallMs += 250; return originalCall(...args); };
  worker.sharkRestartAt = new Map();
  await worker.runShark(plugin, { ...saved, reservePoint: 200000000 });
  assert.equal(worker.sharkRestartAt.get(plugin), loadedAt + 24971561);
  await worker.runSharkPluginNow(plugin, { reservePoint: 200000000 });
  assert.equal(worker.sharkRestartAt.get(plugin), loadedAt + 24971561);
});

test('手动覆盖固定本轮科技顺序，另存规则用于下一次自动装载', async t => {
  shortDelays(t);
  t.mock.method(Date, 'now', () => 1700000000000);
  const { AccountWorker } = await import('../src/workers/scheduler.ts');
  const plugin = '家族科技升级_佚名_1_0_0';
  const firstSaved = { techName: '诛仙生命=1', reservePoint: 0 };
  const nextSaved = { techName: '家族生命=1', reservePoint: 0 };
  const draft = { techName: '远征队伍=1,家族队伍=1,远征队伍=2', reservePoint: 0 };

  async function replay(reference) {
    let saved = firstSaved;
    const trace = [];
    const levels = new Map();
    const firstWrite = Promise.withResolvers();
    const releaseWrite = Promise.withResolvers();
    let writes = 0;
    let points = 50;
    const codes = { 1: 52700, 8: 52707, 14: 52713, 21: 53795 };
    async function respond(p) {
      if (p.act === 'index') return { code: 1, techpoint: points,
        ...Object.fromEntries(Object.values(codes).map(code => ['l_' + code, levels.get(code) ?? 0])),
        ...Object.fromEntries(Object.values(codes).map(code => ['c_' + code, 5])) };
      assert.equal(p.act, 'techup');
      if (++writes === 1) {
        firstWrite.resolve();
        await releaseWrite.promise;
      }
      const code = codes[p.id];
      assert.ok(code, 'unexpected technology id');
      const lv = (levels.get(code) ?? 0) + 1;
      levels.set(code, lv);
      points -= 5;
      return { code: 1, lv, consume: 5, techPoint: points };
    }
    const ctx = context({}, async (channel, path, params) => {
      assert.equal(channel, 'nc');
      trace.push([path, params]);
      return { ok: true, data: await respond(params) };
    });
    const worker = Object.assign(Object.create(AccountWorker.prototype), {
      session: { loggedIn: true, qq: 'qq', uId: 'uid', farmClientVersion: '1' }, cgi: ctx.cgi,
      sharkConfigProvider: () => ({ [plugin]: { enabled: true, rule: saved } }),
      workGate: () => () => true, nativeCtx: () => ctx, sharkRestartAt: new Map(),
    });
    const initialHost = original(saved, respond, trace);
    const initial = reference ? initialHost.manualUpgrade(draft) : worker.runSharkPluginNow(plugin, draft);
    await Promise.race([firstWrite.promise, initial.then(() => assert.fail('首笔升级未受理'))]);
    saved = nextSaved;
    releaseWrite.resolve();
    await initial;
    const completed = trace.length;
    if (reference) await original(saved, respond, trace).runMain();
    else await worker.runShark(plugin, saved);
    return { trace, completed, points, saved };
  }

  const expected = await replay(true);
  const ids = calls => calls.filter(([, p]) => p.act === 'techup').map(([, p]) => p.id);
  assert.deepEqual(ids(expected.trace.slice(0, expected.completed)), ['1', '1', '8']);
  assert.deepEqual(ids(expected.trace.slice(expected.completed)), ['14']);
  assert.equal(expected.points, 30);
  assert.deepEqual(await replay(false), expected);
});

const reserveCases = [
  [0, 0], [-21, 30000], [null, 30000], ['00045', 45], [7.5, 7], [100000001, 99999999],
].flatMap(([reservePoint, effective]) => [0, 1].map(extra => ({
  name: '保存的保留点 ' + JSON.stringify(reservePoint) + '，扣除成本后余 ' + (effective + extra),
  reservePoint, version: '1', points: effective + 5 + extra, canUpgrade: extra === 1,
})));
for(const { name, version, reservePoint, points, canUpgrade } of [
  ...['4.2.1',''].map(version => ({ name: '账号版本贯穿科技查询、查券、升级和末次回读 '+JSON.stringify(version),
    version, reservePoint: 0, points: 6, canUpgrade: true })),
  ...reserveCases,
  { name:'超长十进制保留值仅解析一次并取上限', version:'1', reservePoint:'99999999999999999999999',
    points:99999999 + 5, canUpgrade:false },
]) {
  test(name,async t=>{
    shortDelays(t);
    t.mock.method(Date,'now',()=>1700000000000);
    const {AccountWorker}=await import('../src/workers/scheduler.ts');
    const plugin='家族科技升级_佚名_1_0_0';
    const rule={techName:'远征队伍=1',reservePoint,version:'无关的规则字段'};
    function reply(params,trace){
      if(params.act==='index')return {code:1,techpoint:points,c_52700:5,d_52700:2,
        l_52700:trace.some(([,p])=>p.act==='techup')?1:0};
      return {code:1,coupon:2,lv:1};
    }
    for(const manual of [true,false]){
      const expected=[];
      const host=original(rule,p=>reply(p,expected),expected,version);
      if(manual) await host.manualUpgrade({});
      else await host.runMain();
      assert.deepEqual(expected.map(([,p])=>p.act??'coupon'),canUpgrade
        ? ['index','coupon','techup','index','index'] : ['index','index']);
      const actual=[];
      const ctx=context({},async (_channel,path,p)=>{
        actual.push([path,p]);
        return {ok:true,data:reply(p,actual)};
      });
      const worker=Object.assign(Object.create(AccountWorker.prototype),{
        session:{loggedIn:true,qq:'qq',uId:'uid',farmClientVersion:version},cgi:ctx.cgi,
        sharkConfigProvider:()=>({[plugin]:{enabled:true,rule}}),
        workGate:()=>()=>true,nativeCtx:()=>ctx,sharkRestartAt:new Map(),
      });
      if(manual) await worker.runSharkPluginNow(plugin);
      else await worker.runShark(plugin,rule);
      assert.deepEqual(actual,expected);
    }
  });
}

test('原生整批与逐行按钮：计数只含确认升级，非法行号不会展开全部计划', async t => {
  shortDelays(t);
  const { executeNativeModuleAction } = await import('../src/workers/nativeSubsystems.ts');
  const requests = [];
  const ctx = context({ techName: '远征队伍=1', reservePoint: 0 }, async (_ch, _ep, p) => {
    requests.push(p.act);
    return { ok: true, data: { code: 1, techpoint: 1, lv: 1, l_52700: requests.includes('techup') ? 1 : 0 } };
  });
  assert.equal((await executeNativeModuleAction('family', 'tech_up', ctx, { id: 0 })).ok, false);
  assert.deepEqual(requests, []);
  assert.equal((await executeNativeModuleAction('family', 'tech_up', ctx, { id: 1 })).actions, 1);
  assert.deepEqual(requests, ['index', 'techup']);
  requests.length = 0;
  assert.equal((await executeNativeModuleAction('family', 'tech_up', ctx)).actions, 1);
  assert.deepEqual(requests, ['index', 'techup', 'index', 'index']);
});

test('相同虚拟时钟逐笔比对请求、资源回读和第十五次检查', async t => {
  t.mock.timers.enable({ apis: ['Date', 'setTimeout'], now: 1700000000000 });
  const settle = () => new Promise(resolve => setImmediate(resolve));
  async function replay(local, latency, lateReject) {
    const start = Date.now();
    const elapsed = () => Date.now() - start;
    const trace = [];
    let points = 10, coupons = 2, level = 0;
    const rule = { techName: '队伍=1', reservePoint: 0 };
    async function respond(p) {
      const op = p.act ?? 'coupon';
      trace.push([elapsed(), op]);
      const wait = op === 'techup' ? latency : 250;
      await new Promise(resolve => setTimeout(resolve, wait));
      if (op === 'index') return { code: 1, techpoint: String(points), c_52700: 5, d_52700: 2, l_52700: String(level) };
      if (op === 'coupon') return { code: 1, coupon: coupons };
      if (lateReject) throw Error('延迟拒绝');
      points -= 5;
      coupons -= 2;
      return { code: 1, consume: 5, techPoint: points, lv: ++level };
    }
    const delay = seconds => new Promise(resolve => setTimeout(resolve, seconds * 1000));
    const host = original(rule, respond, [], '1', delay);
    const ctx = context(rule, async (_ch, _path, p) => ({ ok: true, data: await respond(p) }));
    const done = local ? runFamilyTechPlugin(ctx, {}, true) : host.manualUpgrade({});
    let finished;
    done.then(() => { finished = elapsed(); });
    // Advance in quarter-seconds, draining promise continuations between timer ticks.
    for (let i = 0; i < 100 && finished === undefined; i++) {
      await settle();
      t.mock.timers.tick(250);
      await settle();
    }
    assert.ok(finished !== undefined);
    await done;
    const state = local ? getFamilyTechShowData(ctx.cgi) : await host.getShowData();
    return { trace, finished, state: { ...structuredClone(state), logs: messages(state.logs) }, points, coupons, level };
  }
  for (const [latency, lateReject] of [[1250,false], [14750,false], [15250,false], [15250,true]]) {
    const expected = await replay(false, latency, lateReject);
    assert.deepEqual(await replay(true, latency, lateReject), expected);
    assert.deepEqual(expected.trace.slice(0,3), [[0,'index'],[1000,'coupon'],[2000,'techup']]);
    assert.equal(expected.trace.filter(([,op]) => op === 'techup').length, 1);
    assert.equal(expected.finished, latency === 1250 ? 9000 : latency === 14750 ? 22000 : 18000);
    assert.equal(expected.state.coupon, 2);
    assert.equal(expected.state.techpoint, lateReject ? '10' : '5');
    assert.equal(expected.state.logs.filter(line => line.startsWith('✅')).length, Number(latency < 15000));
  }
});

test('手动参数直接覆盖，包括负数、小数及字符串', async t => {
  shortDelays(t);
  const rule = { techName:'队伍=1', reservePoint:30000 };
  t.mock.method(Date, 'now', () => 1700000000000);
  for (const reservePoint of [-1, 0.5, 1.5, 1, '1', '0.5', '2']) {
    const expected = [], actual = [];
    const respond = (p, calls) => p.act === 'index'
      ? { code:1, techpoint:10, c_52700:5, l_52700:Number(calls.some(([,p]) => p.act === 'techup')) }
      : { code:1, lv:1 };
    const host = original(rule, p => respond(p,expected), expected);
    await host.manualUpgrade({reservePoint});
    const ctx = context(rule, async (_ch,path,p) => {
      actual.push([path,p]);
      return {ok:true,data:respond(p,actual)};
    });
    await runFamilyTechPlugin(ctx,{manualReserve:reservePoint},true);
    assert.deepEqual(actual,expected);
    assert.deepEqual(messages(getFamilyTechShowData(ctx.cgi).logs),messages((await host.getShowData()).logs));
  }
});

test('原包启动重试与调度入口在每次唤醒后状态一致', async t => {
  const rule = { techName: '无名', reservePoint: 30000 };
  let clock = 0;
  t.mock.method(Date, 'now', () => clock);
  for (const failures of [2, 5]) {
    const logger = () => {
      let attempts = 0;
      return { log() { if (++attempts <= failures) throw Error('启动故障'); }, error() {} };
    };
    const pending = [];
    const delay = seconds => new Promise(resolve => pending.push({ seconds, resolve }));
    const host = original(rule, assert.fail, [], '1', delay, logger());
    const ctx = context(rule, assert.fail);
    ctx.log = logger().log;
    clock = 0;
    const originalRun = host.runMain();
    const restartAt = sharkHostRestartAt(ctx.qq,dir,'random',clock);
    for (let attempt = 1; ; attempt++) {
      await new Promise(resolve => setImmediate(resolve));
      const result = await runFamilyTechPlugin(ctx, {}, false);
      const actual = getFamilyTechShowData(ctx.cgi), expected = await host.getShowData();
      assert.deepEqual({...actual, logs:messages(actual.logs)}, {...structuredClone(expected), logs:messages(expected.logs)});
      if (!pending.length) {
        assert.equal(attempt, Math.min(5, failures + 1));
        assert.equal(result.nextWakeAt, restartAt);
        break;
      }
      assert.equal(pending.length, 1);
      const wait = pending.shift();
      assert.equal(wait.seconds, 600);
      clock += wait.seconds * 1000;
      assert.equal(result.nextWakeAt, clock);
      wait.resolve();
    }
    await originalRun;
  }
});
