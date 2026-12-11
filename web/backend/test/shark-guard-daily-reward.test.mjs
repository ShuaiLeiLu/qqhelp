import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const root = new URL('../../../', import.meta.url);
const catalog = parseMagicPoolRewardConfig(readFileSync(new URL('xml/UCConfig.json', root), 'utf8'));
const { start, end } = catalog.gold;
const entries = [
  ['活动[戒]@2.7.1/src', '149601514b6db17819ae7bcd486b0d0ab807b553029c730948fb1abd7f68d93e'],
  ['农•活动[番茄]@0.0.1/src/activities', '26fbe68724892649257cad73896a5f1aad59940e5687157524f5136fffe1f7e4'],
].map(([dir, hash]) => {
  const file = readFileSync(new URL('_shark/' + dir + '/Farm30ShouWeiJinJie.jsc', root));
  assert.equal(createHash('sha256').update(file).digest('hex'), hash);
  const text = file.map(b => b ^ 123).toString(), at = text.indexOf('async function activityLogic(');
  assert.ok(at >= 0);
  return '(' + text.slice(at, text.indexOf('\n}', at) + 2) + ')()';
});

for (const [label, home, claim] of [
  ['成功后其他包返回已领', 0, 0], ['主页失败', -10, 0], ['领取被拒', 0, -2], ['业务码为字符串', '0', '-10'],
]) {
  test('守卫进阶一 ' + label, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    function server() {
      const calls = [], claimed = new Set();
      return { calls, claimed, request(path, data, day) {
        calls.push([path, { ...data }]);
        if (path === 'query') return { ecode: home };
        if (claimed.has(day)) return { ecode: -10 };
        if (claim === 0) claimed.add(day);
        return { ecode: claim, pkg: [] };
      } };
    }
    const actual = server(), expected = server(), cachedDays = [];
    let day;
    const cgi = { callShark(channel, path, fields) {
      assert.equal(channel, 'nc');
      return { data: actual.request(path, fields, day) };
    } };
    for (const now of [start - 1, start, start + 1, start + 86400, end, end + 1]) {
      day = Math.floor((now + 28800) / 86400);
      for (const [edition, source] of entries.entries()) {
        const before = expected.claimed.size;
        const status = await runInNewContext(source, {
          activityType: 'farm', activityId: 'ActivityShouWeiEntranceController', activityName: '守卫进阶一',
          player: { rule: { farm_showweijinjie: true } }, logger: { log() {} },
          utils: { isActivityInPogress: () => now >= start && now <= end, getFarmActivityInfo: () => ({}), convertPkgToStr() {} },
          ErrCode: { SUCCESSED: 'ok', FAILED: 'error', NOT_POGRESS: 'inactive' },
          cache: {
            get(key) { assert.equal(key, 'shou_wei_get_reward_today'); return cachedDays[edition] === day; },
            set(key, value, ttl) {
              assert.deepEqual([key, value, ttl], ['shou_wei_get_reward_today', 1, 'tomorrow']);
              cachedDays[edition] = day;
            },
          },
          delayRequest({ url, data, retryCount }) {
            assert.equal(retryCount, url.endsWith('query') ? 3 : undefined);
            return expected.request(url.slice(5), data, day);
          },
        });
        const result = await runSharkActivity({
          qq: label, farmNowSeconds: () => now, magicPoolRewards: catalog,
          cgi,
        }, 'Farm30ShouWeiJinJie', {}, String(edition));
        assert.deepEqual(actual.calls, expected.calls);
        assert.equal(result.actions, expected.claimed.size - before);
        assert.equal(['online', 'claimed'].includes(result.status) ? 'ok' : result.status, status);
      }
    }
  });
}
