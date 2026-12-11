import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { mkdtempSync, readFileSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test, { after } from 'node:test';
import { runInNewContext } from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { openDb, upsertAccount } from '../src/db.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { sharkHostRestartAt } from '../src/shark/hostRestart.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const pack04 = '农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0';
const pack05 = '农场助手[毛巴马]@0.7.5';
const stockPlugin = sharkPluginById(pack04), helper = sharkPluginById(pack05);
const packages = new URL('../../../_shark/', import.meta.url);
function verified(path, hash) {
  const bytes = readFileSync(new URL(path, packages));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
  return bytes;
}
const bytes04 = verified(pack04 + '/main.jsc', '41a94e7028811dd9c88c50e347fdb75262887c5029b5190f62bf3c0789639257');
const decoded04 = bytes04.map(b => b ^ 123).toString();
const start = decoded04.indexOf('async function fruitLock()');
assert.ok(start >= 0);
const source04 = '(' + decoded04.slice(start, decoded04.indexOf('\n}', start) + 2) + ')()';
const source05 = [
  ['logic', '7299f7cc034167724b23232b16c4175873964c7824a32c53443c632f7cd1b066'],
  ['slim-state', '7299ab98a4f47ecbda11b5c2c50d528ab538e30ba3f6cd7ac71018522e6d293d'],
  ['utils', 'daa63fe6a4076f5685c03bef029e327b584eb9368dd1e12e216d2bb2187b9997'],
].flatMap(([file, hash]) => readFunctions(verified(pack05 + '/src/' + file + '.jsc', hash)).rows
  .map(r => r.source).filter(s => /^(?:async )?function [\w$]+\(/.test(s))).join('\n') + '\nrunMainLoopOnce()';

const now = Date.parse('2026-12-09T20:00:00+08:00');
const directory = mkdtempSync(join(tmpdir(), 'qqhelper-04-overlap-'));
const db = openDb(directory);
after(() => { db.close(); rmSync(directory, { recursive: true, force: true }); });

// Each run owns its server state. Only the second ordinary-warehouse read can lag.
// A successful write has already changed the authoritative row when it returns.
function inventory(initial, delayed, loseFirstLockReply = false) {
  const row = { cId: 40, cName: '牧草', amount: 3, isLock: initial, level: 1, price: 10 };
  let reads = 0;
  const events = [], calls = [];
  function request(channel, path, p) {
    calls.push([channel, path, structuredClone(p)]);
    switch (path) {
      case 'cgi_farm_getusercrop': {
        if (p.buyway) { events.push('点券仓空'); return { crop: [] }; }
        const observed = ++reads === 2 && delayed ? initial : row.isLock;
        events.push('读' + observed);
        return { crop: row.amount ? [{ ...row, isLock: observed }] : [] };
      }
      case 'cgi_farm_set_lock': {
        assert.equal(channel, 'ncf');
        const [id, target] = p.crop.split(':').map(Number);
        assert.equal(id, row.cId);
        assert.ok([0, 1, 2].includes(target));
        row.isLock = target;
        events.push('写' + target);
        if (loseFirstLockReply) {
          loseFirstLockReply = false;
          events.push('缺回执');
          return null;
        }
        return { ecode: 0 };
      }
      case 'cgi_farm_sale':
        assert.equal(p.cId, row.cId);
        assert.equal(p.number, row.amount);
        if (row.isLock === 1) { events.push('拒售'); return { ecode: -1, direction: '已锁定' }; }
        row.amount -= p.number;
        events.push('售出3');
        return { money: 30 };
      case 'cgi_farm_seedhb': return { ecode: 0, seedList: [], l_seed_ex: 1 };
      case 'cgi_fish_user_rep': case 'cgi_farm_getuserseed': return [];
      case 'cgi_farm_qzuan_query': return { ecode: 0 };
      case 'cgi_farm_get_virtualtools': return { virtualtool: [] };
      case 'cgi_farm_index': return { user: { uinLogin: 101, exp: 1000, money: 20000, coupon: 3000 }, farmlandStatus: [] };
      case 'query': assert.equal(String(p.act), '2033006'); return { ecode: 0, newland: [] };
      default: assert.fail(path);
    }
  }
  return { request, calls, events, final: () => [row.amount, row.amount ? row.isLock : null] };
}

async function packaged(id, rule, model) {
  const request = (url, data) => {
    const [, channel, path] = /^\{!(\w+)\}(.+)$/.exec(url);
    return model.request(channel, path, data);
  };
  const player = { uin: '101', uid: '1', rule };
  const time = { getTime: () => now / 1000, getHours: () => 20, getDayOfWeek: () => 3,
    getMinutes: () => 0, getSeconds: () => 0, getDateString: () => '2026-12-09', getTimeString: () => '20:00:00' };
  const logger = { log() {}, warn() {}, error() {} };
  if (id === '04') return runInNewContext(source04, { player, time, logger, delay() {}, request: ({ url, data }) => request(url, data) });
  return runInNewContext(source05, { player, time, logger, mainLoopRunOnce: false, cache: new Map(), state: {},
    ensureCropData() {}, cropData: {}, cropsParames: {}, seed_flag: {}, shiguang_seed_id: [],
    VIP_API: { QUERY: '{!nc}query' }, actpost: (_sec, _name, url, data) => request(url, data) });
}

for (const [order, initial, mode04, sale, fresh, stale] of [
  ['04→05', 2, 1, false, [['读2','写1','读1','点券仓空'], [3,1]], [['读2','写1','读2','点券仓空','写1'], [3,1]]],
  ['05→04', 2, 1, false, [['读2','点券仓空','写1','读1'], [3,1]], [['读2','点券仓空','写1','读2','写1'], [3,1]]],
  ['05→04', 2, 2, false, [['读2','点券仓空','写1','读1','写2'], [3,2]], [['读2','点券仓空','写1','读2'], [3,1]]],
  ['05→04', 0, 2, false, [['读0','点券仓空','写1','读1','写2'], [3,2]], [['读0','点券仓空','写1','读0','写2'], [3,2]]],
  ['04→05', 1, 2, false, [['读1','写2','读2','点券仓空','写1'], [3,1]], [['读1','写2','读1','点券仓空'], [3,2]]],
  ['04→05', 2, 1, true, [['读2','写1','读1','点券仓空','写0','售出3'], [0,null]], [['读2','写1','读2','点券仓空','拒售'], [3,1]]],
]) {
  for (const delayed of [false, true]) test([order, '初态=' + initial, '04=' + mode04, sale ? '05售前解锁' : '05锁', delayed ? '旧读' : '新读'].join(' '), async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    const ids = order.split('→');
    const rule = { '04': { isLock9: mode04 }, '05': { ...helper.defaultRule, farm_enable: true, jieqi_enable: false,
      garden_enable: false, xiaoxian_enable: false, friend_farm_enable: false, fruit_lock: sale ? '' : '40', fruit_sale: sale ? '40' : '' } };
    const oracle = inventory(initial, delayed), local = inventory(initial, delayed);
    for (const id of ids) await packaged(id, rule[id], oracle);
    const qq = '101';
    const account = upsertAccount(qq);
    db.prepare('DELETE FROM settings WHERE account_id = ?').run(account.id);
    const config = { [stockPlugin.id]: { enabled: true, rule: rule['04'] }, [helper.id]: { enabled: true, rule: rule['05'] } };
    const session = { qq, uId: '1', loggedIn: true, nickname: '', authMode: () => 'oauth', now: () => now };
    const cgi = new CgiClient(session);
    cgi.callShark = async (channel, path, params) => ({ ok: true, data: local.request(channel, path, params) });
    const worker = new AccountWorker(account.id, session, cgi, { crops: [], timeCropIds: [] }, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS, undefined, undefined, () => config);
    const results = await Promise.all(ids.map(id => worker.runSharkPluginNow(id === '04' ? stockPlugin.id : helper.id)));
    assert.deepEqual([oracle.events, oracle.final()], delayed ? stale : fresh);
    assert.deepEqual([local.events, local.final()], [oracle.events, oracle.final()]);
    const seedReads = calls => calls.filter(([, path]) => path === 'cgi_farm_getuserseed').length;
    assert.equal(seedReads(oracle.calls), 1);
    const saleRefused = sale && delayed;
    // The account worker also runs the independent VIP land module after a sale refusal.
    assert.equal(seedReads(local.calls), 2);
    assert.equal(results[ids.indexOf('05')].ok, !saleRefused);
    assert.equal(results[ids.indexOf('04')].ok, true);
    const relevant = calls => calls.filter(([, path]) => ['cgi_farm_getusercrop','cgi_farm_set_lock','cgi_farm_sale'].includes(path));
    assert.deepEqual(relevant(local.calls), relevant(oracle.calls));
    assert.ok(results.every(result => !result.authExpired));
  });
}

test('04 启动后等待独立重载，缺回执后 05 仍按新仓库判断同一果实', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  t.mock.method(Date, 'now', () => now);
  const entry = readFunctions(bytes04).rows.find(record => record.moduleRoot);
  assert.equal(entry.offset, 56903);
  // The root calls fruitLock once without a loop, catch, or await instruction.
  assert.equal(Buffer.from(entry.code).toString('hex'), '08ea07bf005f0500295e0500ee0e062e');
  const storageRule = { isLock9: 1 };
  const helperRule = { ...helper.defaultRule, farm_enable: true, jieqi_enable: false, garden_enable: false,
    xiaoxian_enable: false, friend_farm_enable: false, fruit_lock: '40', fruit_sale: '' };
  const oracle = inventory(2, false, true);
  await assert.rejects(packaged('04', storageRule, oracle), { name: 'TypeError' });
  await packaged('05', helperRule, oracle);
  assert.deepEqual(oracle.events, ['读2','写1','缺回执','读1','点券仓空']);
  assert.deepEqual(oracle.final(), [3,1]);

  const config = { [stockPlugin.id]: { enabled: true, rule: storageRule }, [helper.id]: { enabled: true, rule: helperRule } };
  const account = upsertAccount('101');
  db.prepare('DELETE FROM settings WHERE account_id = ?').run(account.id);
  const session = { qq:'101', uId:'1', loggedIn:true, nickname:'', authMode:()=> 'oauth', now:()=>now };
  const cgi = new CgiClient(session);
  const local = inventory(2, false, true);
  cgi.callShark = async (channel,path,params) => ({ ok:true, data:local.request(channel,path,params) });
  const worker = new AccountWorker(account.id,session,cgi,{crops:[],timeCropIds:[]},{push() {}},FARM_DEFAULTS,
    RANCH_DEFAULTS,GLOBAL_DEFAULTS,undefined,undefined,()=>config);
  worker.workGate = () => () => true;
  const [automatic, following] = await Promise.all([
    worker.runShark(stockPlugin.id, storageRule), worker.runSharkPluginNow(helper.id),
  ]);
  assert.equal(automatic.ok, false);
  assert.equal(following.ok, true);
  assert.deepEqual([local.events,local.final()], [oracle.events,oracle.final()]);
  const restart = sharkHostRestartAt(session.qq,stockPlugin.dir,'random&newday',now);
  assert.equal(worker.sharkRestartAt.get(stockPlugin.id), restart);
  assert.ok(restart > now);

  const manual = await worker.runSharkPluginNow(stockPlugin.id);
  assert.equal(manual.ok, true);
  assert.equal(manual.actions, 3);
  assert.equal(worker.sharkRestartAt.get(stockPlugin.id), restart);
  assert.deepEqual(local.events.slice(-1), ['读1']);
});

for (const mode of ['自动', '手动', '手动覆盖']) {
  test('04 读取完两个仓库后才取规则：' + mode, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    const override = mode === '手动覆盖' ? { isLock9: 0 } : undefined;
    function fixture() {
      const rules = { isLock1: 0, isLock9: 1 };
      const crops = [
        { cId: 2, cName: '白萝卜', amount: 4, isLock: 2, level: 0, price: 10 },
        { cId: 40, cName: '牧草', amount: 3, isLock: 1, level: 0, price: 10 },
      ];
      const trace = [];
      const request = (channel, path, fields) => {
        trace.push([channel, path, { ...fields }]);
        if (path === 'cgi_farm_seedhb') return { ecode: 0, seedList: [] };
        if (path === 'cgi_farm_getusercrop') return { crop: structuredClone(crops) };
        if (path === 'cgi_fish_user_rep') {
          Object.assign(rules, { isLock1: 1, isLock9: 2 });
          return [];
        }
        assert.equal(path, 'cgi_farm_set_lock');
        const [id, target] = fields.crop.split(':').map(Number);
        const crop = crops.find(row => row.cId === id);
        assert.ok(crop);
        crop.isLock = target;
        // A save during an already-started category applies to the next round.
        if (id === 2) Object.assign(rules, { isLock1: 0, isLock9: 0 });
        return { ecode: 0 };
      };
      return { rules, crops, trace, request };
    }
    const oracle = fixture();
    await runInNewContext(source04, {
      player: { uin: '102', get rule() { return { ...oracle.rules, ...override }; } },
      time: { getDayOfWeek: () => 3, getHours: () => 20 },
      logger: { log() {} }, delay() {},
      request: ({ url, data }) => {
        const [, channel, path] = /^\{!(\w+)\}(.+)$/.exec(url);
        return oracle.request(channel, path, data);
      },
    });
    const local = fixture();
    const config = { [stockPlugin.id]: { enabled: true, rule: local.rules } };
    const account = upsertAccount('102');
    const session = { qq: '102', uId: '2', loggedIn: true, nickname: '', authMode: () => 'oauth', now: () => now };
    const cgi = new CgiClient(session);
    cgi.callShark = async (channel, path, fields) => ({ ok: true, data: local.request(channel, path, fields) });
    const worker = new AccountWorker(account.id, session, cgi, { crops: [], timeCropIds: [] }, { push() {} },
      FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS, undefined, undefined, () => config);
    worker.workGate = () => () => true;
    const result = mode === '自动'
      ? await worker.runShark(stockPlugin.id, { ...local.rules })
      : await worker.runSharkPluginNow(stockPlugin.id, override);
    assert.equal(result.ok, true, result.summary);
    assert.deepEqual(local.trace, oracle.trace);
    assert.deepEqual(local.trace.filter(([, path]) => path === 'cgi_farm_set_lock').map(([, , data]) => data.crop),
      override ? ['2:1'] : ['2:1', '40:2']);
    assert.deepEqual(local.crops, oracle.crops);
    assert.deepEqual(local.crops.map(({ amount, isLock }) => [amount, isLock]), [[4, 1], [3, override ? 1 : 2]]);
  });
}
