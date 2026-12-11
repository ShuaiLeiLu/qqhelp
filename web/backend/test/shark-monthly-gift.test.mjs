import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const id = 'Farm30YueDuLiBao';
const config = parseMagicPoolRewardConfig(readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8'));
const epoch = date => Date.parse(date + '+08:00') / 1000;
const start = epoch('2024-01-01T09:00:00'), end = epoch('2024-01-15T23:59:59');
const originals = [
  ['活动[戒]@2.7.1/src', '474d42d2052f8e264d1f473f3760ea04092ac4419e7896778a7650bb879e6163'],
  ['农•活动[番茄]@0.0.1/src/activities', '7762c9fc0b21bf69f25d2ed3d0ece42ec1c9c1ac0db66909a1f8a5844ed973d3'],
].map(([dir, hash]) => {
  const file = readFileSync(new URL('../../../_shark/' + dir + '/' + id + '.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(file).digest('hex'), hash);
  const source = file.map(byte => byte ^ 123).toString();
  const at = source.indexOf('async function activityLogic(');
  assert.ok(at >= 0);
  return '(' + source.slice(at, source.indexOf('\n}', at) + 2) + ')()';
});
for (const [name, now, flag, homeCode, claimCode] of [
  ['未开', start - 1, 0, 0, 0], ['开始', start, 0, '0', 0], ['最后一秒', end, 0, 0, '0'],
  ['结束', end + 1, 0, 0, 0], ['已领', end, 1, 0, 0], ['字符串标志', end, '0', 0, 0],
  ['查询失败', start, 0, -1, 0], ['领取失败', start, 0, 0, -1],
]) {
  test('农场月度礼包双包回放 ' + name, async t => {
    t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
    const reply = path => path === 'query' ? { ecode: homeCode, l_gift: flag } : { ecode: claimCode, pkg: [] };
    const calls = [];
    const actual = await runSharkActivity({
      magicPoolRewards: config, farmNowSeconds: () => now,
      cgi: { callShark(channel, path, data) { calls.push([channel, path, data]); return { data: reply(path) }; } },
    }, id);
    for (const source of originals) {
      const expected = [];
      const status = await runInNewContext(source, {
        player: { rule: { farm_yuedulibao: true } }, activityName: id, activityType: 'farm', activityId: id,
        utils: { isActivityInPogress: () => now >= start && now <= end, convertPkgToStr() {} }, logger: { log() {} },
        ErrCode: { NOT_POGRESS: 'inactive', FAILED: 'error', SUCCESSED: 'online' },
        delayRequest({ url, data }) {
          expected.push([url.slice(2, 4), url.slice(5), { ...data }]);
          return reply(url.slice(5));
        },
      });
      assert.deepEqual(calls, expected);
      assert.equal(actual.status === 'claimed' ? 'online' : actual.status, status);
      assert.equal(actual.actions, Number(expected.length === 2 && Number(claimCode) === 0));
    }
  });
}
