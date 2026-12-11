import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const root = new URL('../../../', import.meta.url);
const catalog = parseMagicPoolRewardConfig(readFileSync(new URL('xml/UCConfig.json', root), 'utf8'));
const { start, end } = catalog.mobileGiftWindows.activityqeflg;
const entries = [
  ['活动[戒]@2.7.1/src', '3ed04d734d046a9a07af0c0b98692ea072d663cc8c57e98b2668aa2c2e049c3d'],
  ['农•活动[番茄]@0.0.1/src/activities', '4df929d2b444057d9eeb8643922ec8322eaf39bf89325674d400d759327a9987'],
].map(([dir, digest]) => {
  const file = readFileSync(new URL('_shark/' + dir + '/AppFarm30FanLiGou.jsc', root));
  assert.equal(createHash('sha256').update(file).digest('hex'), digest);
  const text = file.map(byte => byte ^ 123).toString();
  const at = text.indexOf('async function activityLogic(');
  assert.ok(at >= 0);
  return '(' + text.slice(at, text.indexOf('\n}', at) + 2) + ')()';
});

for (const [name, homeCode, signCode] of [
  ['成功', 0, 0], ['已签', 0, '-12'], ['签到失败', 0, -3], ['查询失败', -12, 0],
]) {
  test('返利购双包当日重入与跨日 ' + name, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    const expiry = [0, 0];
    const actual = [], expected = [];
    const response = fields => ({ ecode: fields.act === 'index' ? homeCode : signCode, pkg: [] });
    const cgi = { callShark(channel, path, fields) {
      assert.equal(channel, 'nc');
      actual.push([path, fields]);
      return { data: response(fields) };
    } };
    for (const now of [start - 1, start, start + 1, start + 86400, end, end + 1]) {
      for (const [edition, source] of entries.entries()) {
        const status = await runInNewContext(source, {
          activityType: 'farm', activityId: 'activityqeflg', activityName: '矿山返利购',
          player: { rule: { app_farm_fanligou: true }, platform: 14, version: 1 },
          ErrCode: { SUCCESSED: 'ok', FAILED: 'error', NOT_POGRESS: 'inactive' },
          utils: { isActivityInPogress: () => now >= start && now <= end, convertPkgToStr() {} },
          logger: { log() {} },
          cache: {
            get(key) { assert.equal(key, 'app_farm_fanligou_today'); return now < expiry[edition]; },
            set(key, value, ttl) {
              assert.deepEqual([key, value, ttl], ['app_farm_fanligou_today', 1, 'tomorrow']);
              expiry[edition] = (Math.floor((now + 28800) / 86400) + 1) * 86400 - 28800;
            },
          },
          delayRequest({ url, data, retryCount }) {
            assert.equal(retryCount, data.act === 'index' ? 3 : undefined);
            expected.push([url.slice(5), { ...data }]);
            return response(data);
          },
        });
        const before = actual.length;
        const result = await runSharkActivity({
          qq: name, magicPoolRewards: catalog, farmNowSeconds: () => now,
          cgi,
        }, 'AppFarm30FanLiGou', {}, String(edition));
        assert.deepEqual(actual, expected);
        assert.equal(result.actions, name === '成功' && actual.length > before ? 1 : 0);
        assert.equal(['online', 'claimed'].includes(result.status) ? 'ok' : result.status, status);
      }
    }
  });
}
