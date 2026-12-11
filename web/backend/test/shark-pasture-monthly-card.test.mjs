import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const id = 'PastureYueKa';
const entries = [
  ['活动[戒]@2.7.1/src', 'eda6dee563c21dc1f9bc4b770b2ab5d9c008f60df39e9b7894827a9257b31233'],
  ['农•活动[番茄]@0.0.1/src/activities', '43a75d3f02d269910e1777ceae7cfcf73c2a824b2830d5eb9189eb3bb12d1942'],
].map(([dir, hash]) => {
  const file = readFileSync(new URL('../../../_shark/' + dir + '/' + id + '.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(file).digest('hex'), hash);
  const text = file.map(b => b ^ 123).toString(), start = text.indexOf('async function activityLogic(');
  assert.ok(start >= 0);
  return '(' + text.slice(start, text.indexOf('\n}', start) + 2) + ')()';
});
for (const [scene, flags, reject] of [
  ['双卡可领', {}, -1], ['仅普通', { l_hdays: 0 }, -1], ['仅高级', { l_llimit: 1 }, -1],
  ['过期', { l_hdays: 0, l_ldays: -1 }, -1], ['字符串零', { l_llimit: '0', l_hlimit: '0' }, -1],
  ['标记缺失', { l_llimit: null, l_hlimit: undefined }, -1], ['查询失败', {}, 0],
  ['普通领取失败', {}, 1], ['高级领取失败', {}, 2],
]) {
  test('表演体力月卡双包同场 ' + scene, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    function server() {
      const calls = [], claimed = [];
      const home = { l_ldays: 1, l_hdays: 3, l_llimit: 0, l_hlimit: 0, ...flags };
      return { calls, claimed, request(path, fields) {
        calls.push([path, { ...fields }]);
        if (path === 'query') return { ...home, ecode: reject === 0 ? -1 : 0 };
        if (fields.type === reject) return { ecode: -2 };
        claimed.push(fields.type);
        home[fields.type === 1 ? 'l_llimit' : 'l_hlimit'] = 1;
        // 领取回包中的标记不能覆盖主页快照。
        return { ecode: 0, l_hlimit: 1, pkg: [] };
      } };
    }
    const expected = server(), actual = server();
    for (const source of entries) {
      const before = expected.claimed.length;
      const status = await runInNewContext(source, {
        player: { rule: { pasture_biaoyanyueka: true } }, activityName: id, logger: { log() {} },
        utils: { convertPkgToStr() {} }, ErrCode: { SUCCESSED: 'ok', FAILED: 'error' },
        delayRequest({ url, data, retryCount }) {
          assert.equal(retryCount, url.endsWith('query') ? 3 : undefined);
          return expected.request(url.slice(5), data);
        },
      });
      const result = await runSharkActivity({ cgi: { callShark(channel, path, fields) {
        assert.equal(channel, 'nc');
        return { data: actual.request(path, fields) };
      } } }, id);
      assert.deepEqual(actual.calls, expected.calls);
      assert.equal(result.actions, expected.claimed.length - before);
      assert.equal(['online', 'claimed'].includes(result.status) ? 'ok' : result.status, status);
    }
  });
}
