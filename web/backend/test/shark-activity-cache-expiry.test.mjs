import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { TOMATO_PLUGIN } from '../src/shark/tomatoRoster.ts';
import { RING_PLUGIN } from '../src/shark/ringRoster.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const sample = process.env.SHARK_627_PLAYER_SAMPLE;
const editions = [[TOMATO_PLUGIN, 'src/activities'], [RING_PLUGIN, 'src']];
const midnight = Date.parse('2030-01-04T00:00:00+08:00') / 1000;
const fiveHours = 18000;
const calendar = [0, 1, 2, fiveHours - 1, fiveHours, fiveHours + 1];
const farm = { module: 'Farm30XinCunHongBao', id: 'ActivityNewRedpacketEntranceController',
  rule: { farm_xincunhongbao: true }, query: '2228001', write: '2228003' };
const pasture = { module: 'PastureXinCunHongBao', id: 'mc_act_newredpacketentrance',
  rule: { pasture_xincunhongbao: true }, query: '2230001', write: '2230003' };
const invite = { module: 'ActivityFuShengRuoMeng', id: 'ActivityFuShengRuoMengEntranceController',
  rule: { fsrm: { enable: true, invite_qq_list: '10002' } }, query: '2211001', write: 'actshare' };

// Extract only the three cache/date methods from the pinned offline host.
function hostCacheMethods() {
  const image = readFileSync(sample);
  assert.equal(createHash('sha256').update(image).digest('hex'), '3da34062e7509f5d3889ee3c6c6f81f9c08fa5ee5943a4fb5f01b916f57ce632');
  const code = image.subarray(40694000, 40701400).map(byte => byte ^ 123).toString();
  const methods = ['getFormatDate(ts)', 'setCache(key, value, expired, offset)', 'getCache(key)'].map(signature => {
    const start = code.indexOf(signature + ' {');
    const end = code.indexOf('\r\n  }', start);
    assert.ok(start >= 0 && end > start);
    return code.slice(start, end + 5);
  });
  return runInNewContext('({' + methods.join(',') + '})', { weekDate: { next_thursday: 4 } });
}

const cases = [
  [farm, '成功及同日已领', { ecode: 0 }, calendar, [0, 2]],
  [pasture, '成功及同日已领', { ecode: 0 }, calendar, [0, 2]],
  [farm, '五小时覆盖明日', { ecode: -3, direction: '已领取' }, calendar, [0, fiveHours]],
  [pasture, '数值到期被宿主忽略', { ecode: -3 }, calendar, [0, 1, 2]],
  [farm, '明确失败后下轮重试', { ecode: -3 }, calendar, [0, 1, 2]],
  [invite, '周四清晨邀请到下周四八点', { ecode: 0 }, [0, 1, 7*86400, 7*86400+1], [0, 7*86400+1]],
];
const originalHost = sample && hostCacheMethods();

for (const [spec, title, initial, offsets, expectedWrites] of cases) {
  test(spec.module + ' · ' + title, async t => {
    t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
    const start = spec === invite ? Date.parse('2030-01-03T07:59:59+08:00') / 1000 : midnight - 2;
    let clock = start;
    function server() {
      const credits = new Set(), calls = [];
      return { credits, calls, request(url, data) {
        const act = data.act;
        let reply;
        if (act === spec.query) reply = { ecode: 0 };
        else if (act === 'actindex') reply = { ecode: 0, req_times: 0, response: [] };
        else {
          assert.equal(act, spec.write);
          const day = Math.floor((clock + 28800) / 86400);
          if (spec === invite) reply = { ecode: 0, ret: 0 };
          else if (clock === start && initial.ecode !== 0) reply = initial;
          else if (credits.has(day)) reply = { ecode: -11, direction: '已领取' };
          else { credits.add(day); reply = { ecode: 0 }; }
        }
        calls.push([url, { ...data }, { ...reply }]);
        return { ...reply };
      } };
    }
    const local = server(), reference = server();
    const contexts = editions.map(([dir, folder]) => {
      const file = new URL('../../../_shark/' + dir + '/' + folder + '/' + spec.module + '.jsc', import.meta.url);
      const source = readFunctions(readFileSync(file)).rows.find(row => row.name === 'activityLogic').source;
      return { dir, source, host: { ...originalHost, cacheObj: {} } };
    });
    const ctx = { qq: '10000', uId: '10001', farmNowSeconds: () => clock,
      farmVipExpiresAt: () => start + 9*86400, ranchActivityVip: () => ({ expiresAt: start + 9*86400, vip: 1 }),
      magicPoolRewards: { activityWindows: { [spec.id]: { start, end: start + 9*86400 } },
        activityData: { farm: [{ entranceController: spec.id }], ranch: [] } },
      cgi: { callShark(domain, path, data) { return { data: local.request('{!' + domain + '}' + path, data) }; } } };
    for (const offset of offsets) {
      clock = start + offset;
      for (const { dir, source, host } of contexts) {
        const before = local.calls.length, count = local.credits.size;
        const result = await runSharkActivity(ctx, spec.module, spec.rule, dir);
        const writes = local.calls.slice(before).filter(([, data]) => data.act === spec.write);
        assert.equal(writes.length, Number(expectedWrites.includes(offset)), dir + ' offset=' + offset);
        assert.equal(result.actions, spec === invite ? writes.length : local.credits.size - count);
        if (originalHost) {
          host.timestamp = clock;
          const status = await runInNewContext('(' + source + ')()', {
            player: { rule: spec.rule, uin: ctx.qq, farm_vip_expired: ctx.farmVipExpiresAt(), pasture_vip_expired: ctx.ranchActivityVip().expiresAt },
            cache: { get: host.getCache.bind(host), set: host.setCache.bind(host) },
            activityType: spec === pasture ? 'pasture' : 'farm', activityId: spec.id, activityName: spec.module,
            timestamp: () => clock, ErrCode: { SUCCESSED: 'online', FAILED: 'error' },
            utils: { isActivityInPogress: () => true, getFarmActivityInfo: () => ({}) },
            parseQQListStr: str => str.split(',').map(Number),
            delayRequest: ({url, data}) => reference.request(url, data),
          });
          assert.equal(result.status === 'claimed' ? 'online' : result.status, status);
          assert.deepEqual(local.calls, reference.calls);
          assert.deepEqual(local.credits, reference.credits);
        }
      }
    }
  });
}

test('6.2.7 宿主在首次改动后第十一秒输出缓存，初始化可恢复已输出的快照', { skip: !sample }, () => {
  const image = readFileSync(sample);
  const code = image.subarray(40713006, 40716900).map(byte => byte ^ 123).toString();
  function load(name) {
    const start = code.indexOf('function ' + name + '(');
    const end = code.indexOf('\r\n}', start);
    assert.ok(start >= 0 && end > start);
    return '(' + code.slice(start, end + 3) + ')';
  }
  function instance(cache, ts) {
    const shark = { ...originalHost, deepFreeze: value => value, timers: new Map(),
      tickLogs: [], tickSharkRequests: [], tickCallResponses: [] };
    const context = { shark, player: {}, global: {} };
    runInNewContext(load('onInit'), context)(JSON.stringify({ ts, ms: ts * 1000, cache, rule: {} }));
    const tick = runInNewContext(load('onTick'), context);
    return { shark, at: time => tick({ ts: time, ms: time * 1000, shark_responses: [], call_requests: [] }) };
  }
  const first = instance({}, midnight);
  first.shark.setCache('farm', 1, 'tomorrow');
  assert.equal(first.at(midnight + 9).cache, undefined);
  first.shark.setCache('invited', 2, 'now', 60);
  assert.equal(first.at(midnight + 10).cache, undefined);
  const saved = first.at(midnight + 11).cache;
  assert.equal(first.at(midnight + 12).cache, undefined);
  const second = instance(saved, midnight + 12);
  assert.equal(second.shark.getCache('farm'), 1);
  assert.equal(second.shark.getCache('invited'), 2);
  second.at(midnight + 69);
  assert.equal(second.shark.getCache('invited'), undefined);
  assert.equal(second.shark.getCache('farm'), 1);
});
