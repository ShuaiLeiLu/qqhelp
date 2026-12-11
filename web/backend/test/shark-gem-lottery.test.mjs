import assert from 'node:assert/strict';
import test from 'node:test';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const id = 'MineBaoShiChouJiang';
const source = readFileSync(new URL('../../../_shark/农•活动[番茄]@0.0.1/src/activities/' + id + '.jsc', import.meta.url))
  .map(byte => byte ^ 123).toString();
const bodies = ['fetchIndex', 'fetchBaoshi', 'exchangeOne', 'activityLogic'].map(name => {
  const start = source.indexOf('async function ' + name + '(');
  assert.ok(start >= 0);
  return source.slice(start, source.indexOf('\n}', start) + 2);
}).join('\n');
const catalog = parseMagicPoolRewardConfig(readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8'));
const { start, end } = catalog.mobileGiftWindows.activitygemgamble;
const defaults = { kaikaile_enable: true, kaikaile_method: '1,1', kaikaile_open_count: 2, kaikaile_exchange_list: '1,1,6' };
const auth = { authExpired: true };
for (const [label, change, options = {}] of [
  ['未开启', { kaikaile_enable: false }], ['缺少配置', { kaikaile_open_count: '' }],
  ['提前', {}, { now: start - 1 }], ['过期', {}, { now: end + 1 }], ['首秒单抽重复兑奖', {}],
  ['末秒十连', { kaikaile_open_count: 22, kaikaile_method: '1,10' }, { now: end }],
  ['超过目标跳过兑换', {}, { draw: 3 }], ['奖券达标', { kaikaile_ticket_target: 20 }],
  ['非法序号', { kaikaile_exchange_list: '7' }], ['非末日跳过', { kaikaile_the_last_day: true }],
  ['仅够兑奖', { kaikaile_method: '1,10' }], ['保留门槛', { kaikaile_reserve_baoshi: 9000 }],
  ['连续明确失败', {}, { drawCode: -5 }], ['明确原因即停', {}, { drawCode: -5, reason: '次数不足' }],
  ['兑换错误', {}, { claimCode: -12 }],
]) {
  test('番茄开开乐 ' + label, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    const now = options.now ?? start;
    const rule = { ...defaults, ...change };
    const server = () => {
      let draw = options.draw ?? 0, tickets = 66, claimed = 3;
      const calls = [];
      function send(path, fields) {
        calls.push([path, { ...fields }]);
        if (path === 'cgi_ios_mine') return { ecode: options.mineCode ?? 0, baoshi: 8000 };
        if (fields.act === 'index') return { ecode: 0, s: tickets, draw, limit1: claimed };
        if (fields.act === 'rand') {
          if (options.emptyDraw) return {};
          if (options.drawCode) return { ecode: options.drawCode, direction: options.reason };
          draw += fields.count;
          return { ecode: 0, s: ++tickets };
        }
        assert.equal(fields.act, 'ex');
        if (options.claimCode) return { ecode: options.claimCode };
        tickets -= fields.id === '6' ? 10 : 15;
        if (fields.id === '1') claimed++;
        return { ecode: 0 };
      }
      return { calls, send };
    };
    const reference = server(), local = server();
    for (let round = 0; round < 2; round++) {
      const status = await runInNewContext(bodies + '\nactivityLogic()', {
        player: { rule, version: '06.11', platform: 13 }, logger: { log() {}, warn() {}, error() {} },
        utils: { isActivityInPogress: () => now >= start && now <= end, isActivityLastDay: () => now === end, convertPkgToStr: () => '' },
        delay() {}, activityName: id, activityId: 'activitygemgamble', activityType: 'farm',
        ErrCode: { NOT_ENABLE: 'disabled', NOT_POGRESS: 'inactive', FAILED: 'error', SUCCESSED: 'online' },
        delayRequest({ url, data, retryCount }) { assert.equal(retryCount, 3); return reference.send(url.slice(5), data); },
      });
      const actual = await runSharkActivity({ readActivityPlayerClient: () => ({ platform: 13, version: '06.11' }), magicPoolRewards: catalog, farmNowSeconds: () => now,
        cgi: { callShark(channel, path, fields) { assert.equal(channel, 'nc'); return { data: local.send(path, fields) }; } } }, id, rule, '农•活动[番茄]@0.0.1');
      assert.deepEqual(local.calls, reference.calls);
      assert.equal(actual.status === 'claimed' ? 'online' : actual.status, status);
    }
  });
}
for (const [label, rulePatch, mineReply, drawReply, expectedStatus, expectedActs] of [
  ['小数目标拒绝', { kaikaile_open_count: '1.5' }, { data: { ecode: 0, baoshi: 8000 } }, { data: { ecode: 0 } }, 'disabled', []],
  ['负目标拒绝', { kaikaile_open_count: '-1' }, { data: { ecode: 0, baoshi: 8000 } }, { data: { ecode: 0 } }, 'disabled', []],
  ['抽前余额等于保留值停止抽奖', { kaikaile_reserve_baoshi: 8000, kaikaile_exchange_list: '' }, { data: { ecode: 0, baoshi: 8000 } }, { data: { ecode: 0 } }, 'online', ['index', 'index']],
  ['余额查询拒绝不抽', { kaikaile_reserve_baoshi: 9000, kaikaile_exchange_list: '' }, { data: { ecode: -1 } }, { data: { ecode: 0 } }, 'error', ['index', 'index']],
  ['抽奖回包缺字段立即中止', { kaikaile_exchange_list: '' }, { data: { ecode: 0, baoshi: 8000 } }, { data: {} }, 'error', ['index', 'index', 'rand']],
]) test('原生宝石抽奖安全护栏 ' + label, async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const acts = [];
  const res = await runSharkActivity({
    magicPoolRewards: catalog,
    farmNowSeconds: () => start,
    cgi: { callShark(_channel, path, fields) {
      acts.push(fields.act);
      if (path === 'cgi_ios_mine') return mineReply;
      if (fields.act === 'rand') return drawReply;
      return { data: { ecode: 0, s: 66, draw: 0, limit1: 3 } };
    } },
  }, id, { ...defaults, ...rulePatch });
  assert.equal(res.status, expectedStatus);
  assert.deepEqual(acts, expectedActs);
});

for (const [label, balance, draw, expected] of [
  ['余额未确认', { data: { ecode: -2 } }, {}, ['index', 'index']],
  ['保留值跨线', { data: { ecode: 0, baoshi: 150 } }, {}, ['index', 'index']],
  ['登录过期', auth, {}, ['index']],
  ['抽奖回执丢失', { data: { ecode: 0, baoshi: 1000 } }, {}, ['index', 'index', 'rand']],
]) test('资源与会话边界 ' + label, async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const calls = [];
  await runSharkActivity({ magicPoolRewards: catalog, farmNowSeconds: () => start,
    cgi: { callShark(channel, path, fields) {
      calls.push(fields.act);
      return path === 'cgi_ios_mine' ? balance : fields.act === 'rand' ? draw : { data: { ecode: 0 } };
    } } }, id, { ...defaults, kaikaile_exchange_list: '' });
  assert.deepEqual(calls, expected);
});
