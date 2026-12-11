import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const id = 'Farm30VipDayGift';
const scripts = [
  ['活动[戒]@2.7.1/src', '37fd5b2cab8bc0f9a72f10d52f2bc78cfd6b78a17cf5497855cfe568985a27db'],
  ['农•活动[番茄]@0.0.1/src/activities', '634852ba1611f3da4b9f9c44a58841bbb804790eee57da21e290ca1be97072de'],
].map(([dir, hash]) => {
  const file = readFileSync(new URL('../../../_shark/' + dir + '/' + id + '.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(file).digest('hex'), hash);
  const src = file.map(byte => byte ^ 123).toString();
  return ['activityLogic', 'doGetVipGift'].map(name => {
    const at = src.indexOf('async function ' + name + '(');
    assert.ok(at >= 0);
    return src.slice(at, src.indexOf('\n}', at) + 2);
  }).join('\n') + '\nactivityLogic()';
});

for (const [label, expires, gift1, gift2, leftdays, reject] of [
  ['到期当秒', 100, 0, 0, 1], ['未购增值', 101, 0, 0, 0], ['领两档', 101, 0, 0, 1],
  ['仅余第二档', 101, 1, 0, 1], ['已领两档', 101, 1, 1, 1], ['第一档失败', 101, 0, 0, 1, 1],
  ['第二档失败', 101, 0, 0, 1, 2], ['主页失败', 101, 0, 0, 1, 0], ['字符串标志', 101, '0', 0, 1],
]) {
  test('农场 VIP 日礼双包回放 ' + label, async t => {
    t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
    const reply = (path, data) => path === 'query'
      ? { ecode: reject === 0 ? -1 : 0, gift1, gift2, leftdays }
      : { ecode: reject === data.id ? -1 : 0, item: [] };
    const calls = [];
    const result = await runSharkActivity({ farmNowSeconds: () => 100, farmVipExpiresAt: () => expires,
      cgi: { callShark(channel, path, data) { calls.push([channel, path, data]); return { data: reply(path, data) }; } },
    }, id);
    for (const script of scripts) {
      const expected = [];
      const status = await runInNewContext(script, {
        player: { rule: { farm_vipdaygift: true }, farm_vip_expired: expires }, timestamp: () => 100,
        ErrCode: { NOT_POGRESS: 'inactive', FAILED: 'error', SUCCESSED: 'online' }, activityName: id,
        logger: { log() {} }, utils: { getJsonConfigElement: () => ({}), convertPkgToStr() {} },
        delayRequest({ url, data }) {
          const path = url.slice(5);
          expected.push([url.slice(2, 4), path, { ...data }]);
          return reply(path, data);
        },
      });
      assert.deepEqual(calls, expected);
      assert.equal(result.status === 'claimed' ? 'online' : result.status, status);
      assert.equal(result.actions, expected.filter(([, path, data]) => path === 'exchange' && !reply(path, data).ecode).length);
    }
  });
}
