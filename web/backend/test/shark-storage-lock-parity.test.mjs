import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { sharkHostRestartAt } from '../src/shark/hostRestart.ts';
import { resolveSharkConfig, runSharkPlugin } from '../src/shark/engine.ts';
import {
  FOOD_FEST_CROP_IDS, ORDER_HOUSE_CROP_IDS, ORDER_HOUSE_FISH_IDS, ORDER_HOUSE_FISH_NAMES,
  PASTURE_GRASS_CROP_IDS, PLANE_ORDER_CROP_IDS, WORKSHOP_CROP_IDS, XIAOTAN_CROP_IDS,
} from '../src/workers/modules/storageLock.ts';
import { runSharkStorageLock, storageLockPluginId } from '../src/shark/storageLock.ts';
import { STORAGE_LOCK_FIELDS } from '../../frontend/src/data/settingsSchema.ts';

const root = new URL('../../../_shark/农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0/', import.meta.url);
const bytes = readFileSync(new URL('main.jsc', root));
assert.equal(createHash('sha256').update(bytes).digest('hex'), '41a94e7028811dd9c88c50e347fdb75262887c5029b5190f62bf3c0789639257');
const source = bytes.map(b => b ^ 123).toString();
const start = source.indexOf('async function fruitLock()');
assert.ok(start >= 0);
const original = '(' + source.slice(start, source.indexOf('\n}', start) + 2) + ')()';

test('七张固定 ID 表与 20 个鱼名逐项相等', () => {
  const list = name => JSON.parse(original.split('let ' + name + ' = ')[1].split(';')[0]);
  const tables = { fruitIds1: FOOD_FEST_CROP_IDS, fruitIds4: PLANE_ORDER_CROP_IDS, fruitIds5: XIAOTAN_CROP_IDS,
    fruitIds6: WORKSHOP_CROP_IDS, fruitIds8: ORDER_HOUSE_CROP_IDS, fruitIds9: PASTURE_GRASS_CROP_IDS,
    fishIds8: ORDER_HOUSE_FISH_IDS };
  for (const [name, ids] of Object.entries(tables)) assert.deepEqual(ids, list(name));
  assert.deepEqual(ORDER_HOUSE_FISH_IDS.map(id => ORDER_HOUSE_FISH_NAMES[id]), list('fishName8'));
});

test('规则初值、表单顺序、每项选值和帮助按钮取自 5.0', () => {
  const rule = readFileSync(new URL('rule.vue', root), 'utf8');
  const panel = readFileSync(new URL('panel.vue', root), 'utf8');
  const manifest = JSON.parse(readFileSync(new URL('shark.json5', root)));
  assert.equal(manifest.restart, 'random&newday');
  assert.deepEqual(manifest['default-rule'], {});
  const state = resolveSharkConfig(null)[storageLockPluginId];
  assert.equal(state.enabled, false);
  assert.deepEqual(state.rule, {});
  assert.match(panel, /<template>\s*<\/template>/);
  assert.deepEqual([...rule.matchAll(/v-model="shark.rule.(isLock\d)"/g)].map(match => match[1]),
    STORAGE_LOCK_FIELDS.map(field => field.ruleKey));
  for (const field of STORAGE_LOCK_FIELDS) {
    const options = rule.split('const ' + field.ruleKey + 'Options = [')[1].split(']')[0];
    assert.deepEqual([...options.matchAll(/value: (\d),\s*label: '([^']+)'/g)].map(([, value, label]) => ({ value, label })), field.options);
  }
  assert.deepEqual([...rule.matchAll(/<el-button[^>]*>(.*?)<\/el-button>/g)].map(match => match[1]), ['?']);
});

const allIds = Array.from({ length: 1480 }, (_, i) => 1480 - i);
function stock(lock) {
  const crop = cId => ({ cId, cName: '作物' + cId, isLock: lock, level: 1, price: 10 });
  return {
    cgi_farm_seedhb: { ecode: 0, seedList: [{ id: 3000 }, { id: '3001' }, { id: 4000 }] },
    cgi_farm_getusercrop: { crop: [
      ...allIds.map(crop), crop(3000), crop('3001'), crop('3002'),
      { ...crop(3010), cName: '往期-作物', level: '0', price: '1000' },
      { ...crop(3011), cName: '普通-作物', level: undefined, price: 1000 },
      { ...crop(3012), isLock: 0 }, { ...crop(3), cName: '' }, crop('42'),
    ] },
    cgi_fish_user_rep: [{ fid: '5', lock: 1 }, ...Array.from({ length: 40 }, (_, i) => ({ fid: 40 - i, lock: lock === 1 ? 1 : 0 })),
      { fid: 9, lock: 4 }, { fid: 5, lock: null }],
    cgi_farm_set_lock: { ecode: 0 }, cgi_fish_rep_lock: { code: 1 },
  };
}

async function replay(t, rule, data, day = 1, hour = 12) {
  const expected = [], actual = [];
  const activity = [];
  const makeData = () => typeof data === 'function' ? data() : data;
  const snapshots = new Map([[expected, makeData()], [actual, makeData()]]);
  const host = trace => (channel, path, params) => {
    const fixture = snapshots.get(trace);
    assert.ok(Object.hasOwn(fixture, path), path);
    trace.push(['request', channel, path, { ...params }]);
    return structuredClone(typeof fixture[path] === 'function' ? fixture[path](params) : fixture[path]);
  };
  const request = host(expected);
  await runInNewContext(original, {
    player: { rule, uin: '1234' }, time: { getDayOfWeek: () => day, getHours: () => hour },
    delay: seconds => expected.push(['delay', seconds * 1000]),
    logger: { log: msg => expected.push(['log', typeof msg === 'object' ? JSON.stringify(msg) : msg]) },
    request: ({ url, data }) => { const [, channel, path] = /^\{!(\w+)\}(.+)$/.exec(url); return request(channel, path, data); },
  });
  t.mock.method(globalThis, 'setTimeout', (cb, ms) => { actual.push(['delay', ms]); queueMicrotask(cb); });
  const local = host(actual);
  const result = await runSharkPlugin(storageLockPluginId, rule, {
    runStorageLock: saved => runSharkStorageLock({
      farmNowSeconds: () => Date.UTC(2026, 11, 6 + day, hour - 8, hour === 13 ? 59 : 0) / 1000,
      qq: '1234', farm: { ...FARM_DEFAULTS, autoLockCropIds: '8888', autoLockFishIds: '7777' },
      log(_channel, message) { actual.push(['log', message]); },
      noteAction(label) { activity.push(label); }, onAuthExpired: assert.fail,
      cgi: { callShark(channel, path, params) {
        const data = local(channel, path, params);
        const ecode = Number(data?.ecode ?? data?.errorCode ?? 0);
        return { ok: !(Number.isFinite(ecode) && ecode < 0), message: '业务拒绝', data };
      } },
    }, saved),
  });
  assert.deepEqual(actual, expected);
  const wrote = expected.some(([kind, value])=>kind==='log' && /(?:锁定|解锁)成功$/.test(value));
  assert.deepEqual(activity,wrote ? ['仓库锁解'] : []);
  if (typeof data === 'function') assert.deepEqual(snapshots.get(actual).state, snapshots.get(expected).state);
  assert.equal(result.actions, expected.filter(event => event[0] === 'request').length);
  return result;
}

for (const field of STORAGE_LOCK_FIELDS) {
  for (const option of field.options) {
    for (const value of [Number(option.value), option.value]) {
      test(field.ruleKey + ' ' + option.label + ' ' + typeof value, async t => {
        await replay(t, { [field.ruleKey]: value }, stock(option.value === '1' ? 2 : 1));
      });
    }
  }
}

for (const [day, hour] of [[4, 13], [4, 14], [3, 0], [5, 0]]) {
  test('时段 ' + day + '/' + hour + ' 默认规则隔离原生自选 ID', async t => {
    const result = await replay(t, {}, stock(2), day, hour);
    assert.equal(result.actions, day === 4 && hour < 14 ? 0 : 3);
  });
}

test('失败继续、分类交集重复、读表乱序与末条覆盖', async t => {
  const data = stock(2);
  data.cgi_farm_set_lock = { ecode: -5, direction: '状态已变更', detail: { state: 1, changed: [2,3] } };
  data.cgi_fish_rep_lock = { code: 0, reason: '成鱼库存已变更' };
  await replay(t, { isLock1: 1, isLock2: 1, isLock4: 1, isLock5: 2, isLock6: 1, isLock8: 1 }, data);
});

for(const [name,seasonCode,cropCode,fishCode] of [
  ['补零字符串','00','00','01'],['数字',0,0,1],['拒绝','-1','-2','0'],['空值',null,null,null],
]) {
  test('原包读取节气与确认锁定的状态码 '+name,async t=>{
    const data={
      cgi_farm_seedhb:{ecode:seasonCode,seedList:[{id:3000}]},
      cgi_farm_getusercrop:{crop:[{cId:3000,cName:'节气',isLock:2},{cId:20,cName:'订单',isLock:2}]},
      cgi_fish_user_rep:[{fid:2,lock:0}],
      cgi_farm_set_lock:{ecode:cropCode},cgi_fish_rep_lock:{code:fishCode},
    };
    const result=await replay(t,{isLock2:1,isLock8:1},data);
    assert.equal(result.actions,seasonCode==0?6:5);
  });
}

test('节气分类保留原始 ID，其他作物按对象键合并和排序', async t => {
  const rows=['03000','04001',4000,'4000',3000,'3000'];
  const data={...stock(2),cgi_farm_seedhb:{ecode:0,seedList:[{id:3000}]},
    cgi_farm_getusercrop:{crop:rows.map((cId,i)=>({cId,cName:'库存'+i,isLock:cId===3000?2:1}))},
    cgi_fish_user_rep:[]};
  const result=await replay(t,{isLock2:1,isLock7:2},data);
  assert.equal(result.actions,7);
});

test('果实与成鱼分别按各自状态码确认，异型编号不会冒用固定名单', async t => {
  const fixture=()=>{
    const state=[];
    return {state,
      cgi_farm_seedhb:{ecode:0,seedList:[]},
      cgi_farm_getusercrop:{ecode:-7,crop:[
        {cId:20,cName:'订单初始果实',isLock:'2'}, {cId:'20',cName:'字符串编号果实',isLock:1},
        {cId:21,cName:'订单后续果实',isLock:false}, {cId:'020',cName:'独立果实',isLock:1},
      ]},
      cgi_fish_user_rep:[{fid:2,lock:'0'},{fid:5,lock:false},{fid:'6',lock:0}],
      cgi_farm_set_lock({crop}) {
        state.push(crop);
        if (crop==='20:1') return {ecode:-5,code:1,direction:'果实拒绝锁定'};
        return {ecode:'00',code:0};
      },
      cgi_fish_rep_lock({fId,flag}) {
        state.push(flag+':'+fId);
        return fId==='2' ? {code:'01',ecode:-9} : {code:0,ecode:0,direction:'成鱼拒绝锁定'};
      },
    };
  };
  const snapshots=[];
  const round=await replay(t,{isLock8:1,isLock7:2},()=>{
    const data=fixture();
    snapshots.push(data.state);
    return data;
  });
  assert.deepEqual(snapshots[0],['20:1','21:1','lock:2','lock:5','020:2']);
  assert.equal(round.actions,8);
  assert.equal(round.ok,true);
  assert.match(round.summary,/锁定 2 项 · 解锁 1 项/);
});

test('空库存、节气接口业务失败', async t => {
  const data = stock(2);
  data.cgi_farm_seedhb = { ecode: -1 };
  data.cgi_farm_getusercrop = {};
  data.cgi_fish_user_rep = [];
  await replay(t, { isLock2: 1, isLock8: 2, isLock7: 3 }, data);
});

test('按下标读取节气种子表，保留与其他果实相反的锁定规则', async t => {
  const data = {
    ...stock(2), cgi_farm_seedhb:{ecode:0,seedList:{0:{id:3001},1:{id:3001},length:'2'}},
    cgi_farm_getusercrop:{crop:[{cId:3001,cName:'本期',isLock:2},{cId:3002,cName:'普通',isLock:1}]},
    cgi_fish_user_rep:[],
  };
  const result = await replay(t,{isLock2:1,isLock7:2},data);
  assert.equal(result.actions,5);
  assert.match(result.summary,/锁定 1 项 · 解锁 1 项/);
});

for (const [label, season] of [
  ['回包为空',null], ['数组空行',{ecode:0,seedList:[{id:3001},null]}],
  ['缺下标',{ecode:0,seedList:{0:{id:3001},length:2}}],
]) test('读取节气种子时中断，仓库尚未读取：'+label, async () => {
  const expected=[], actual=[];
  await assert.rejects(runInNewContext(original,{
    player:{rule:{isLock2:1},uin:'1234'}, time:{getDayOfWeek:()=>1,getHours:()=>12},
    logger:{log:s=>expected.push(s)}, delay:assert.fail,
    request:({url})=>{expected.push(url);return season;},
  }),err=>err.name==='TypeError');
  const result=await runSharkStorageLock({
    qq:'1234',farmNowSeconds:()=>345600,log:(_,s)=>actual.push(s),noteAction:assert.fail,
    cgi:{callShark:(channel,path)=>{actual.push('{!'+channel+'}'+path);return {ok:true,data:season};}},
  },{isLock2:1});
  assert.deepEqual(actual,expected);
  assert.equal(result.ok,false);
  assert.equal(result.actions,1);
});

test('本期字符串键按节气表预留位置，原样提交非数字编号和零编号', async t => {
  const ids = ['A', '003', '002', 0];
  const data = {
    ...stock(2), cgi_farm_seedhb: { ecode: 0, seedList: ids.map(id => ({ id })) },
    cgi_farm_getusercrop: { crop: ids.toReversed().map(cId => ({ cId, cName: String(cId), isLock: 2 })) },
    cgi_fish_user_rep: [],
  };
  assert.equal((await replay(t, { isLock2: 1 }, data)).actions, 7);
});

for (const mode of ['01', ' 1 ', true, '02']) {
  test('旧规则保留实际比较类型、请求后缀与失败日志 ' + JSON.stringify(mode), async t => {
    const data = {
      ...stock(2), cgi_farm_seedhb: {},
      cgi_farm_getusercrop: { crop: [
        { cId: 20, cName: '订单作物', isLock: String(Number(mode)) },
        { cId: 21, cName: '同值', isLock: Number(mode) },
        { cId: 22, cName: '可写', isLock: 0 },
      ] }, cgi_fish_user_rep: [{ fid: 2, lock: Number(mode) === 1 ? 0 : 1 }],
      cgi_farm_set_lock: { ecode: -2 }, cgi_fish_rep_lock: { code: -1 },
    };
    await replay(t, { isLock8: mode }, data);
  });
}

test('订单果实拒绝后继续处理鱼，下轮重读后再锁果实，第三轮无写入', async t => {
  const states = Array.from({ length: 2 }, () => ({
    fruit: { count: 3, lock: 2 }, fish: { count: 5, lock: 0 }, attempts: 0,
  }));
  let fixtureIndex = 0;
  const fixture = () => {
    const state = states[fixtureIndex++ % 2];
    return {
      state, cgi_farm_seedhb: {},
      cgi_farm_getusercrop: { crop: [{ cId: 20, cName: '订单果实', isLock: state.fruit.lock }] },
      cgi_fish_user_rep: [{ fid: 2, lock: state.fish.lock }],
      cgi_farm_set_lock({ crop }) {
        assert.equal(crop, '20:1');
        if (++state.attempts === 1) return { ecode: -5 };
        state.fruit.lock = 1;
        return { ecode: 0 };
      },
      cgi_fish_rep_lock({ flag, fId }) {
        assert.equal(flag, 'lock');
        assert.equal(fId, '2');
        state.fish.lock = 1;
        return { code: 1 };
      },
    };
  };
  for (const [actions, confirmed, fruitLock] of [[5, 1, 2], [4, 1, 1], [3, 0, 1]]) {
    const result = await replay(t, { isLock8: 1 }, fixture);
    assert.equal(result.actions, actions);
    assert.ok(result.summary.includes('锁定 ' + confirmed + ' 项 · 解锁 0 项'));
    for (const state of states) {
      assert.deepEqual(state.fruit, { count: 3, lock: fruitLock });
      assert.deepEqual(state.fish, { count: 5, lock: 1 });
    }
  }
});

for (const broken of ['crop','fish']) test('仓库列表无法遍历时停止：' + broken, async t => {
  const paths = ['cgi_farm_seedhb','cgi_farm_getusercrop','cgi_fish_user_rep'];
  const invalid = {0:{}, length:1};
  const replies = {
    cgi_farm_seedhb:{ecode:0,seedList:[]},
    cgi_farm_getusercrop:{crop:broken === 'crop' ? invalid : [{cId:20,cName:'订单',isLock:2}]},
    cgi_fish_user_rep:broken === 'fish' ? invalid : [{fid:2,lock:0}],
  };
  const expected = [], actual = [];
  const rule = {isLock8:1};
  await assert.rejects(runInNewContext(original,{
    player:{rule,uin:'1234'}, time:{getDayOfWeek:()=>1,getHours:()=>12},
    logger:{log:s=>expected.push(s)}, delay:seconds=>expected.push(seconds*1000),
    request:({url})=>{ const path=url.slice(url.indexOf('}')+1); expected.push(path); return replies[path]; },
  }), /iterable/);
  t.mock.method(globalThis,'setTimeout',(cb,ms)=>{ actual.push(ms); queueMicrotask(cb); });
  const result = await runSharkStorageLock({
    qq:'1234',farmNowSeconds:()=>345600,log:(_,s)=>actual.push(s),noteAction:assert.fail,
    cgi:{callShark:(_,path)=>{actual.push(path); return {ok:true,data:replies[path]};}},
  },rule);
  assert.deepEqual(actual,expected);
  assert.deepEqual(actual.filter(value=>paths.includes(value)),paths.slice(0,broken==='crop'?2:3));
  assert.equal(result.ok,false);
  assert.equal(result.locked+result.unlocked,0);
});

for (const mode of [1,2]) test('同类四笔锁态写入全部被拒绝仍完成该轮，模式 ' + mode, async t => {
  const data = {cgi_farm_seedhb:{ecode:0,seedList:[]},
    cgi_farm_getusercrop:{crop:[20,21].map(cId=>({cId,cName:'果实'+cId,isLock:mode===1?2:1}))},
    cgi_fish_user_rep:[2,4].map(fid=>({fid,lock:mode===1?0:1})),
    cgi_farm_set_lock:{ecode:-5},cgi_fish_rep_lock:{code:0}};
  const result=await replay(t,{isLock8:mode},data);
  assert.equal(result.ok,true);
  assert.equal(result.actions,7);
  assert.match(result.summary,/锁定 0 项 · 解锁 0 项/);
});

for (const mode of [1,2]) test('明确拒绝不计为成功，成鱼空回执保留前序结果，模式 ' + mode, async t => {
  const rule = {isLock8:mode};
  const replies = {
    cgi_farm_seedhb:{ecode:0,seedList:[]},
    cgi_farm_getusercrop:{crop:[20,21].map(cId=>({cId,cName:'果实'+cId,isLock:mode===1?2:1}))},
    cgi_fish_user_rep:[2,4].map(fid=>({fid,lock:mode===1?0:1})),
  };
  function request(trace,path,data) {
    trace.push([path,{...data}]);
    if (path==='cgi_farm_set_lock') return {ecode:data.crop.startsWith('20:') ? 0 : -5};
    if (path==='cgi_fish_rep_lock') return null;
    return replies[path];
  }
  const expected=[], actual=[], activity=[];
  await assert.rejects(runInNewContext(original,{
    player:{rule,uin:'1234'},time:{getDayOfWeek:()=>1,getHours:()=>12},
    logger:{log:s=>expected.push(typeof s==='object'?JSON.stringify(s):s)},delay:s=>expected.push(s*1000),
    request:({url,data})=>request(expected,url.slice(url.indexOf('}')+1),data),
  }),err=>err.name==='TypeError');
  t.mock.method(globalThis,'setTimeout',(cb,ms)=>{actual.push(ms);queueMicrotask(cb);});
  const result=await runSharkStorageLock({
    qq:'1234',farmNowSeconds:()=>345600,log:(_,s)=>actual.push(s),noteAction:label=>activity.push(label),
    cgi:{callShark:(_,path,data)=>({ok:true,data:request(actual,path,data)})},
  },rule);
  assert.deepEqual(actual,expected);
  assert.equal(result.ok,false);
  assert.equal(result.actions,6);
  assert.deepEqual(activity,['仓库锁解']);
  assert.deepEqual([result.locked,result.unlocked],mode===1?[1,0]:[0,1]);
  assert.match(result.summary,/未收到业务回执/);
});

for (const boundary of ['authExpired', 'freqCooldownUntil', 'banUntil']) {
  test(boundary + ' 在三读和两写的任一步均终止', async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    const data = { ...stock(2), cgi_farm_getusercrop: { crop: [{ cId: 20, cName: '订单', isLock: 2 }] },
      cgi_fish_user_rep: [{ fid: 2, lock: 0 }] };
    for (let stopAt = 1; stopAt <= 5; stopAt++) {
      let calls = 0, expired = 0;
      const result = await runSharkStorageLock({ qq: '1234', farm: FARM_DEFAULTS, farmNowSeconds: () => 345600,
        log() {}, noteAction() {}, onAuthExpired() { expired++; },
        cgi: { callShark(_channel, path) {
          return ++calls === stopAt ? { ok: false, [boundary]: true, message: '停止' } : { ok: true, data: data[path] };
        } },
      }, { isLock8: 1 });
      assert.equal(result.ok, false);
      assert.equal(calls, stopAt);
      assert.equal(result.actions, calls);
      assert.equal(expired, Number(boundary === 'authExpired'));
    }
  });
}

test('6.2.7 跨日候选：最后一毫秒到次日 00:00:01，跨日后重新选随机候选', () => {
  const dir = '农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0';
  const midnight = Date.parse('2026-12-11T00:00:00+08:00');
  assert.equal(sharkHostRestartAt('1234', dir, 'random&newday', midnight - 1), midnight + 1000);
  assert.equal(sharkHostRestartAt('1234', dir, 'random&newday', midnight),
    sharkHostRestartAt('1234', dir, 'random', midnight));
});

test('账号执行入口读取保存规则，在登录与时段检查后才提交仓库表单', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const calls = [];
  let now = Date.parse('2026-12-10T13:59:59+08:00');
  const session = {
    loggedIn: false, qq: '1234', uId: '301', nickname: '', authMode: () => 'oauth', gtk: () => 0, now: () => now,
    fetch: async (url, init) => {
      const path = new URL(url).pathname.split('/').at(-1);
      calls.push([path, new URLSearchParams(init.body)]);
      const data = {
        cgi_farm_seedhb: { ecode: 0, seedList: [{ id: 3000 }] },
        cgi_farm_getusercrop: { crop: [{ cId: 40, cName: '牧草', isLock: 2 }, { cId: 3000, cName: '节气', isLock: 2 }] },
        cgi_fish_user_rep: [], cgi_farm_set_lock: { ecode: 0 },
      };
      assert.ok(Object.hasOwn(data, path));
      return Response.json(data[path]);
    },
  };
  const worker = new AccountWorker(4, session, new CgiClient(session), {}, { push() {} }, FARM_DEFAULTS,
    RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false }, undefined, undefined,
    () => ({ [storageLockPluginId]: { enabled: true, rule: { isLock9: 1 } } }));
  assert.equal((await worker.runSharkPluginNow(storageLockPluginId)).ok, false);
  session.loggedIn = true;
  assert.equal((await worker.runSharkPluginNow(storageLockPluginId)).actions, 0);
  assert.equal(calls.length, 0);
  now += 1000;
  const result = await worker.runSharkPluginNow(storageLockPluginId);
  assert.equal(result.ok, true);
  assert.equal(result.actions, 4);
  assert.deepEqual(calls.map(([path]) => path), ['cgi_farm_seedhb', 'cgi_farm_getusercrop', 'cgi_fish_user_rep', 'cgi_farm_set_lock']);
  assert.equal(calls[3][1].get('crop'), '40:1');
  assert.equal(calls[3][1].get('uin'), '1234');
  assert.equal(worker.sharkRestartAt.has(storageLockPluginId), false);
  worker.workGate = () => () => true;
  t.mock.method(Date, 'now', () => now);
  now = Date.parse('2026-12-10T13:59:59+08:00');
  await worker.runShark(storageLockPluginId, { isLock9: 1 });
  assert.equal(worker.sharkRestartAt.get(storageLockPluginId), now + 25140450);
  now = Date.parse('2026-12-10T23:59:59+08:00');
  await worker.runShark(storageLockPluginId, { isLock9: 1 });
  assert.equal(worker.sharkRestartAt.get(storageLockPluginId), now + 2000);
});
