import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const sources = [
  ['农•活动[番茄]@0.0.1/src/activities', 'c6e2d0fee78103661e9568a1e101574ddcdbb4af6ca36a23866060045be6b98f'],
  ['活动[戒]@2.7.1/src', '3fab463b9fb90a74ac5e6e0f8fbee7da0242e5b1f96b0d2ecbc7684e6a9435c5'],
].map(([dir, hash]) => {
  const bytes = readFileSync(new URL('../../../_shark/' + dir + '/Farm30MoTianLun.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
  const text = bytes.map(byte => byte ^ 123).toString();
  const start = text.indexOf('async function activityLogic(');
  assert.ok(start >= 0);
  return '(' + text.slice(start, text.indexOf('\n}', start) + 2) + ')()';
});

for (const [label, initial, homeCode, giftCode] of [
  ['没有次数', 0, 0, 0], ['一份次数', 1, 0, 0], ['两份次数', 2, 0, 0],
  ['字符串零', '0', 0, 0], ['查询失败', 2, -1, 0], ['转盘失败', 2, 0, -2],
]) {
  test('两版摩天轮依次运行，同一余额：' + label, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    function server() {
      const calls = [];
      let remaining = initial;
      return { calls, request(path, fields) {
        calls.push([path, { ...fields }]);
        if (path.endsWith('_index')) return { ecode: homeCode, free_num: remaining };
        if (giftCode === 0) remaining = Math.max(0, Number(remaining) - 1);
        return { ecode: giftCode, free_num: remaining, gift: [] };
      } };
    }
    const actual = server(), original = server();
    for (const source of sources) {
      const result = await runSharkActivity({ cgi: { callShark(channel, path, fields) {
        assert.equal(channel, 'nc');
        return { data: actual.request(path, fields) };
      } } }, 'Farm30MoTianLun');
      const status = await runInNewContext(source, {
        activityName: '农场摩天轮', player: { rule: { farm_motianlun: true }, version: 1 },
        ErrCode: { SUCCESSED: 'ok', FAILED: 'error' }, logger: { log() {} }, utils: { convertPkgToStr() {} },
        delayRequest({ url, data, retryCount }) {
          assert.equal(retryCount, url.endsWith('_index') ? 3 : undefined);
          return original.request(url.slice(5), data);
        },
      });
      assert.equal(result.status === 'error' ? 'error' : 'ok', status);
      assert.deepEqual(actual.calls, original.calls);
    }
  });
}
