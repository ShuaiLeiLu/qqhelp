import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const root = new URL('../../../', import.meta.url);
const catalog = parseMagicPoolRewardConfig(readFileSync(new URL('xml/UCConfig.json', root), 'utf8'));
const { start, end } = catalog.crystalMonthlyCard;
const sources = [
  ['活动[戒]@2.7.1/src', 'bf6dc248acf487405b7602e35aa0226ad7d18ab11981eb34f8b744b34704291f'],
  ['农•活动[番茄]@0.0.1/src/activities', '5bc4f6b7a944abfa1e50338f0ecec8a763c72bcba812f65070f30d1a977b03c4'],
].map(([dir, digest]) => {
  const file = readFileSync(new URL('_shark/' + dir + '/Farm30JingZuanYueKa.jsc', root));
  assert.equal(createHash('sha256').update(file).digest('hex'), digest);
  const code = file.map(byte => byte ^ 123).toString();
  const at = code.indexOf('async function activityLogic(');
  assert.ok(at >= 0);
  return '(' + code.slice(at, code.indexOf('\n}', at) + 2) + ')()';
});

for (const [label, clock, fields, giftCode] of [
  ['开放前一秒', start - 1, {}, 0], ['开放当秒，前一天已领', start, { l_limit_ts: start - 1 }, 0],
  ['最后一秒', end, {}, 0], ['过期', end + 1, {}, 0], ['无月卡', start, { vt2053: '0' }, 0],
  ['当天已领', start + 3600, { l_limit_ts: start }, 0], ['第31次', start, { l_limit: '30' }, 0],
  ['累计达到31次', start, { l_limit: '31' }, 0], ['查询失败', start, { ecode: -3 }, 0],
  ['领取失败', start, {}, -4],
]) {
  test('晶钻月卡双包回放 ' + label, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    function fixture() {
      const calls = [];
      const home = { ecode: 0, vt2053: 1, l_limit: 0, l_limit_ts: 0, ...fields };
      return { calls, request(path, params) {
        calls.push([path, { ...params }]);
        if (path === 'query') return { ...home };
        assert.equal(path, 'exchange');
        if (!giftCode) {
          home.l_limit_ts = clock;
          home.l_limit = Number(home.l_limit) + 1;
        }
        return { ecode: giftCode, add: 50 };
      } };
    }
    const actual = fixture(), expected = fixture();
    for (const source of sources) {
      const before = actual.calls.length;
      const result = await runSharkActivity({
        magicPoolRewards: catalog, farmNowSeconds: () => clock,
        cgi: { callShark(channel, path, params) {
          assert.equal(channel, 'nc');
          return { data: actual.request(path, params) };
        } },
      }, 'Farm30JingZuanYueKa');
      const status = await runInNewContext(source, {
        activityName: '农场晶钻月卡', activityId: 'ActivityJingZuanYueKaEntranceController', activityType: 'farm',
        player: { rule: { farm_jingzuanyueka: true }, platform: 14, version: 1 },
        timestamp: () => clock, logger: { log() {} },
        time: { isToday(ts) { return new Date(ts * 1000).toLocaleDateString('en-US', { timeZone: 'Asia/Shanghai' }) ===
          new Date(clock * 1000).toLocaleDateString('en-US', { timeZone: 'Asia/Shanghai' }); } },
        ErrCode: { SUCCESSED: 'ok', FAILED: 'error', NOT_POGRESS: 'inactive' },
        utils: { isActivityInPogress: () => clock >= start && clock <= end, getFarmActivityInfo: () => ({}) },
        delayRequest({ url, data, retryCount }) {
          assert.equal(retryCount, url.endsWith('query') ? 3 : undefined);
          return expected.request(url.slice(5), data);
        },
      });
      assert.deepEqual(actual.calls, expected.calls);
      assert.equal(result.actions, giftCode === 0 ? expected.calls.slice(before).filter(([path]) => path === 'exchange').length : 0);
      assert.equal(['online', 'claimed'].includes(result.status) ? 'ok' : result.status, status);
    }
  });
}
