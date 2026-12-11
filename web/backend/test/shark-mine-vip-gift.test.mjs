import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const id = 'AppFarm30XingJue';
const entries = [
  ['活动[戒]@2.7.1/src','23db6b00286bef9a8e345418c5f3f223714c011f38296be302ea5143726acd6a'],
  ['农•活动[番茄]@0.0.1/src/activities','ba48bffcc5e3961db1a5cd8f47eb27341a7058e7706769e709470359bb02e357'],
].map(([dir, hash]) => {
  const bytes = readFileSync(new URL('../../../_shark/' + dir + '/' + id + '.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
  const text = bytes.map(b => b ^ 123).toString(), at = text.indexOf('async function activityLogic(');
  assert.ok(at >= 0);
  return '(' + text.slice(at, text.indexOf('\n}', at) + 2) + ')()';
});
const midnight = Date.parse('2030-01-04T00:00:00+08:00') / 1000;
for (const [name, level, initial, homeCode, claimCode] of [
  ['跨日', '1', midnight - 1, 0, 0], ['当日已领', 2, midnight, 0, 0],
  ['无等级', 0, 0, 0, 0], ['未记录领取', 3, undefined, 0, 0],
  ['主页失败', 1, 0, -2, 0], ['领取失败', 1, 0, 0, -3],
]) {
  test('矿山星爵双包回放 ' + name, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    function server() {
      let taken = initial;
      const calls = [];
      return { calls, request(path, fields) {
        calls.push([path, { ...fields }]);
        if (fields.act === 'minevip_index') return { ecode: homeCode, lv: level, dayts: taken };
        if (!claimCode) taken = midnight;
        return { ecode: claimCode, pkg: [] };
      } };
    }
    const actual = server(), original = server();
    for (const source of entries) {
      const before = original.calls.length;
      const status = await runInNewContext(source, {
        player: { rule: { app_farm_xingjue: true }, platform: 14, version: 1 }, activityName: id,
        ErrCode: { SUCCESSED: 'ok', FAILED: 'error' }, timestamp: () => midnight,
        time: { isToday: ts => ts >= midnight && ts < midnight + 86400 }, logger: { log() {} }, utils: { convertPkgToStr() {} },
        delayRequest({ url, data, retryCount }) {
          assert.equal(retryCount, data.act === 'minevip_index' ? 3 : undefined);
          return original.request(url.slice(5), data);
        },
      });
      const result = await runSharkActivity({ farmNowSeconds: () => midnight, cgi: { callShark(domain, path, fields) {
        assert.equal(domain, 'nc');
        return { data: actual.request(path, fields) };
      } } }, id);
      assert.equal(['online','claimed'].includes(result.status) ? 'ok' : result.status, status);
      assert.deepEqual(actual.calls, original.calls);
      assert.equal(result.actions, Number(!claimCode && original.calls.length === before + 2));
    }
  });
}
