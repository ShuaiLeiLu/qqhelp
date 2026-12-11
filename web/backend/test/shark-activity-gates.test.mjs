import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readdirSync, readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { runSharkPlugin } from '../src/shark/engine.ts';
import { SharkActivitySchedule } from '../src/shark/activitySchedule.ts';

const editions = [
  ['tomato', '农•活动[番茄]@0.0.1', 'src/activities', 'f02aed4e5171754f6feafb7abdd179a6a7af4e0f01f05f88fa11c4c11fe32b2b'],
  ['ring', '活动[戒]@2.7.1', 'src', '8d458657f0086894a4a3102f1922d1801669fa4322bd957eaea29e183f89f022'],
];
const audit = readFileSync(new URL('../../../docs/SHARK_ACTIVITY_FUNCTIONS.md', import.meta.url), 'utf8');
const activityRows = audit.split(/\r?\n/).filter(line => /^\|[^|]+（`\w+`）\|/.test(line));
assert.equal(activityRows.length, 112);

const queryWithoutWindow = new Set([
  'AppFarm30XingJue', 'Farm30BuyuBuLing', 'Farm30MonthSignin', 'Farm30MoTianLun', 'Farm30Passport',
  'Farm30VipDayGift', 'Farm30WeiDuanGift', 'Farm30YellowGift', 'Farm30ZhouYiFanPai', 'FarmMoFaChi',
  'PastureJingLingBaoKu', 'PastureJiuGongGe', 'PastureMonthSignin', 'PastureVipDayGift', 'PastureWeiDuanGift',
  'PastureYellowGift', 'PastureYueKa',
]);
const requireLastDay = new Set(['MineCaiBi', 'MineKaoGuShiDai', 'MineTangGuo', 'PastureSSJingLing']);

async function verifyClosedWindow(id, entry) {
  const trace = [];
  const stop = Symbol('first request');
  const request = method => () => { trace.push(method); throw stop; };
  const rule = new Proxy({}, { get: (_, key) => ['fsrm', 'sjms', 'yylm'].includes(key) ? { enable: true } : true });
  let status;
  try {
    status = await runInNewContext('(' + entry + ')()', {
      player: { rule, farm_vip_expired: 2 }, timestamp: () => 1, activityName: id,
      activityType: 'fixture-domain', activityId: 'fixture-id', cache: { get() {} }, delay() {},
      logger: { log() {} }, time: { getDayOfWeek: () => 1 }, isYellowDiamond: () => true,
      ErrCode: { NOT_POGRESS: 'inactive', SUCCESSED: 'success' },
      utils: {
        isActivityInPogress(domain, key) {
          assert.deepEqual([domain, key], ['fixture-domain', 'fixture-id'], id);
          trace.push('window');
          return false;
        },
        isActivityLastDay() { trace.push('last-day'); return false; },
      },
      http: { get: request('http') }, delayRequest: request('query'),
    });
  } catch (err) {
    if (err !== stop) throw err;
    status = 'request';
  }
  if (queryWithoutWindow.has(id)) assert.deepEqual([status, trace], ['request', ['query']], id);
  else if (id === 'Farm30ZhouKouLing') assert.deepEqual([status, trace], ['request', ['http']], id);
  else if (requireLastDay.has(id)) assert.deepEqual([status, trace], ['success', ['last-day']], id);
  else assert.deepEqual([status, trace], ['inactive', ['window']], id);
}

for (const [edition, plugin, subdir, digest] of editions) {
  test(plugin + ' 核对 110 个关闭分支及已接入活动的独立开关与注册顺序', async () => {
    const folder = new URL('../../../_shark/' + plugin + '/' + subdir + '/', import.meta.url);
    const files = readdirSync(folder).filter(name => name.endsWith('.jsc')).sort()
      .map(name => [name, readFileSync(new URL(name, folder))]);
    const hash = createHash('sha256');
    for (const [name, bytes] of files) hash.update(name + '\0').update(createHash('sha256').update(bytes).digest());
    assert.equal(hash.digest('hex'), digest);
    const rules = {};
    const firstRule = new Map();
    const seen = new Set();
    for (const [name, bytes] of files) {
      const text = bytes.map(x => x ^ 123).toString();
      const start = text.indexOf('async function activityLogic(');
      if (start < 0) continue;
      const end = text.indexOf('\n}', start);
      assert.ok(end > start);
      const entry = text.slice(start, end + 2);
      const id = name.slice(0, -4);
      await verifyClosedWindow(id, entry);
      const off = new Proxy({}, { get: (_, key) => {
        if (!firstRule.has(id)) firstRule.set(id, key);
        rules[key] = false;
        return false;
      } });
      const result = await runInNewContext('(' + entry + ')()', {
        player: { rule: off }, logger: { log() {} }, activityName: name,
        ErrCode: { NOT_ENABLE: 'disabled', SUCCESSED: 'success' },
      }, { timeout: 2000 });
      // 两包的配件转换在未选择操作时均返回本轮成功。
      const expected = name === 'FarmPartConversion.jsc' ? 'success' : 'disabled';
      assert.equal(result, expected, name);
      seen.add(name);
    }
    assert.equal(seen.size, 110);
    const schedule = new SharkActivitySchedule(edition);
    const result = await runSharkPlugin(plugin, { ...rules, enable_activity: true }, {
      runActivities: options => schedule.run(options, () => Date.parse('2030-01-03T20:00:00+08:00') / 1000,
        async id => { assert.fail(id); }),
    });
    assert.equal(result.ok, true);
    assert.equal(result.ran, true);
    assert.equal(result.actions, 0);
    const expected = [];
    for (const row of activityRows) {
      const [, id] = row.match(/（`(\w+)`）/);
      const ranks = row.split('|').at(-2);
      const rank = Number.parseInt(ranks.split(' / ')[edition === 'tomato' ? 0 : 1], 10);
      if (!Number.isInteger(rank)) continue;
      assert.ok(firstRule.has(id), id);
      expected.push({ id, rank, rule: firstRule.get(id) });
    }
    expected.sort((a, b) => a.rank - b.rank);
    assert.equal(expected.length, edition === 'tomato' ? 110 : 108);
    async function dispatch(overrides) {
      const calls = [];
      const round = new SharkActivitySchedule(edition);
      await runSharkPlugin(plugin, { ...rules, ...overrides, enable_activity: true }, {
        runActivities: options => round.run(options, () => Date.parse('2030-01-03T16:00:00+08:00') / 1000,
          async id => { calls.push(id); return { actions: 0, status: 'online' }; }),
      });
      return calls;
    }
    const conversionKeys = ['app_farm_partConversion', 'app_farm_partConversionExchange'];
    const selected = key => ['fsrm', 'sjms', 'yylm'].includes(key) ? { enable: true }
      : edition === 'ring' && conversionKeys.includes(key) ? [1] : true;
    assert.deepEqual(await dispatch(Object.fromEntries(Object.keys(rules).map(key => [key, selected(key)]))),
      expected.map(item => item.id), '所有开关开启时的原包顺序');
    for (const key of new Set(expected.map(item => item.rule))) {
      assert.deepEqual(await dispatch({ [key]: selected(key) }), expected.filter(item => item.rule === key).map(item => item.id), key);
    }
    if (edition === 'ring') {
      assert.deepEqual(await dispatch({ app_farm_partConversion:true, app_farm_partConversionExchange:true }), ['FarmPartConversion']);
      assert.deepEqual(await dispatch({ app_farm_partConversion: [], app_farm_partConversionExchange: [1] }), ['FarmPartConversion']);
      assert.deepEqual(await dispatch({ app_farm_partConversion: [], app_farm_partConversionExchange: [] }), []);
    }
  });
}

