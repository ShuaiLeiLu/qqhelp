import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const id = 'PastureVipDayGift';
const originals = [
  ['活动[戒]@2.7.1/src', '335d3c0d9fa1854074ce64043437c133f6304a08b2a781bb57c75c23925d77d6'],
  ['农•活动[番茄]@0.0.1/src/activities', '55f74fd71f7993ae2cddc5fc6c810678b193c4ce66b71bd64917b46b38049e1b'],
].map(([dir, hash]) => {
  const file = readFileSync(new URL('../../../_shark/' + dir + '/' + id + '.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(file).digest('hex'), hash);
  const source = file.map(byte => byte ^ 123).toString();
  const start = source.indexOf('async function activityLogic(');
  assert.ok(start >= 0);
  return '(' + source.slice(start, source.indexOf('\n}', start) + 2) + ')()';
});

for (const [label, vip, daily, failure] of [
  ['非会员', 0, 0], ['会员两份', '1', 0], ['普通已领', 1, 1], ['字符串普通标志', 0, '0'],
  ['查询失败', 1, 0, 'index'], ['普通被拒继续', 1, 0, 'daygift'], ['特权被拒也缓存', 1, 1, 'get'],
]) {
  test('牧场 VIP 日礼双包回放 ' + label, async t => {
    t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
    const response = act => act === 'index'
      ? { ecode: failure === 'index' ? -1 : 0, vip_s: vip, daygift_num: daily }
      : { ecode: failure === act ? -2 : '0' };
    for (const [edition, source] of originals.entries()) {
      const midnight = Date.parse('2030-04-01T00:00:00+08:00') / 1000;
      let cacheUntil = 0;
      for (const now of [midnight - 2, midnight - 1, midnight]) {
        const expected = [];
        const status = await runInNewContext(source, {
          activityName: id, player: { rule: { pasture_vipdaygift: true } }, logger: { log() {} },
          ErrCode: { FAILED: 'error', SUCCESSED: 'online' }, utils: { convertPkgToStr() {} },
          cache: {
            get(key) { assert.equal(key, 'pasture_vipGiftMCActivity_today'); return now < cacheUntil; },
            set(key, value, ttl) {
              assert.deepEqual([key, value, ttl], ['pasture_vipGiftMCActivity_today', true, 'tomorrow']);
              cacheUntil = now < midnight ? midnight : midnight + 86400;
            },
          },
          delayRequest({ url, data }) {
            expected.push([url.slice(2, 4), url.slice(5), { ...data }]);
            return response(data.act);
          },
        });
        const actual = [];
        const result = await runSharkActivity({
          qq: label + edition, farmNowSeconds: () => now, cgi: {
            callShark(channel, path, data) {
              actual.push([channel, path, data]);
              return { data: response(data.act) };
            },
          },
        }, id);
        assert.deepEqual(actual, expected);
        assert.equal(result.status === 'claimed' ? 'online' : result.status, status);
        assert.equal(result.actions, expected.filter(([, , { act }]) => act !== 'index' && act !== failure).length);
      }
    }
  });
}
