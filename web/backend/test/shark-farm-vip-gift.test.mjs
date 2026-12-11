import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';

const id = 'Farm30VipGift';
const config = parseMagicPoolRewardConfig(readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8'));
const start = Date.parse('2026-11-16T10:00:00+08:00') / 1000;
const end = Date.parse('2026-11-26T23:59:59+08:00') / 1000;
const sources = [
  ['活动[戒]@2.7.1/src', 'fcc13a12e509b9e58a38af6cdd7d99def0f5131b5dcab872cf467c4c3e88009b'],
  ['农•活动[番茄]@0.0.1/src/activities', 'd4f6802d4e5561a99f71a3329cf4d8aed2de09f2fc3bec9cfe93761b12006b3c'],
].map(([dir, hash]) => {
  const file = readFileSync(new URL('../../../_shark/' + dir + '/' + id + '.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(file).digest('hex'), hash);
  const source = file.map(b => b ^ 123).toString();
  const at = source.indexOf('async function activityLogic(');
  assert.ok(at >= 0);
  return '(' + source.slice(at, source.indexOf('\n}', at) + 2) + ')()';
});

for (const [label, now, home, first, failure] of [
  ['未开始', start - 1, {}], ['已结束', end + 1, {}], ['会员过期', start, {}],
  ['非会员', end, { isvip: 0 }], ['查询拒绝', start, {}, {}, 'query'],
  ['首档解锁第二档', start, { isvip: 1 }, { isopen: 1 }],
  ['首档回包缺字段', end, { isvip: 1, isopen: 1 }, {}],
  ['第二档已发', start, { isvip: 1, isopen: 1 }, { isopen: 1, openvipgift: 1 }],
  ['仅第二档', start, { isvip: 1, vipgift: '0', isopen: 1 }],
  ['首档失败', start, { isvip: 1, isopen: 1 }, {}, '1'],
  ['第二档失败', start, { isvip: 1 }, { isopen: 1 }, '2'],
]) {
  test('农场 VIP 回馈礼包双包回放 ' + label, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    const expiry = label === '会员过期' ? now : now + 1;
    const response = (path, data) => path === 'query'
      ? { ecode: failure === 'query' ? -1 : 0, ...home }
      : { ecode: failure === data.id ? -1 : '0', ...(data.id === '1' ? first : {}) };
    const calls = [];
    const actual = await runSharkActivity({ magicPoolRewards: config, farmNowSeconds: () => now,
      farmVipExpiresAt: () => expiry, cgi: { callShark(channel, path, data) {
        calls.push([channel, path, data]);
        return { data: response(path, data) };
      } },
    }, id);
    for (const source of sources) {
      const expected = [];
      const status = await runInNewContext(source, {
        player: { farm_vip_expired: expiry, rule: { farm_vipgift: true } }, timestamp: () => now,
        utils: { isActivityInPogress: () => start <= now && now <= end, convertPkgToStr() {} },
        activityName: id, activityType: 'farm', activityId: 'ActivityVipGiftEntranceController',
        logger: { log() {} }, cache: { get(key) { assert.equal(key, 'farm_vip_gift_today'); return false; } },
        ErrCode: { NOT_POGRESS: 'inactive', FAILED: 'error', SUCCESSED: 'online' },
        delayRequest({ url, data }) {
          expected.push([url.slice(2, 4), url.slice(5), { ...data }]);
          return response(url.slice(5), data);
        },
      });
      assert.deepEqual(calls, expected);
      assert.equal(actual.status === 'claimed' ? 'online' : actual.status, status);
      assert.equal(actual.actions, expected.filter(([, path, data]) => path === 'exchange' && data.id !== failure).length);
    }
  });
}
