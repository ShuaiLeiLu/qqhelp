import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { pastureActivityWindow } from '../src/qq/gamedata.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const id = 'PastureBuChangGift', activityId = 'mc_act_tempgiftentrance';
const entry = '<activity id="' + activityId + '" start_time="2026-02-05 09:30:00" expire_time="2026-02-11 23:59:59"/>';
const period = pastureActivityWindow(entry, activityId);
const sources = [
  ['活动[戒]@2.7.1/src','7fc2364559c46824a0de9c50b1f172ac3ababf85a83b9a28aeb182ea5e246948'],
  ['农•活动[番茄]@0.0.1/src/activities','a9e78d98af0fb8043c1eec956704581632a88855339269b01b1e2a078ed86a67'],
].map(([dir, hash]) => {
  const bytes = readFileSync(new URL('../../../_shark/' + dir + '/' + id + '.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
  const text = bytes.map(b => b ^ 123).toString(), start = text.indexOf('async function activityLogic(');
  assert.ok(start >= 0);
  return '(' + text.slice(start, text.indexOf('\n}', start) + 2) + ')()';
});

test('牧场时段只读取有效的同名活动', () => {
  assert.equal(pastureActivityWindow('<!--' + entry + '-->' + entry.replace(activityId, 'BuChangActivity'), activityId), undefined);
  assert.equal(period.start, Date.parse('2026-02-05T09:30:00+08:00') / 1000);
});
for (const [name, now, limit, homeCode, claimCode] of [
  ['尚未开放', period.start - 1, 0, 0, 0], ['首秒', period.start, 0, 0, 0],
  ['最后一秒', period.end, null, 0, 0], ['已结束', period.end + 1, 0, 0, 0],
  ['已领', period.start, 1, 0, 0], ['字符串零', period.start, '0', 0, 0],
  ['主页失败', period.start, 0, -2, 0], ['领取失败', period.start, 0, 0, -3],
]) {
  test('牧场全民礼包双包同场 ' + name, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    function server() {
      const calls = [];
      let taken = limit;
      return { calls, respond(path, fields) {
        calls.push([path, { ...fields }]);
        if (path === 'query') return { ecode: homeCode, l_limit: taken };
        if (!claimCode) taken = 1;
        return { ecode: claimCode, pkg: [] };
      } };
    }
    const expected = server(), actual = server();
    for (const src of sources) {
      const before = expected.calls.length;
      const status = await runInNewContext(src, {
        activityId, activityType: 'pasture', activityName: id, player: { rule: { pasture_buchanggift: true } },
        ErrCode: { SUCCESSED: 'ok', NOT_POGRESS: 'inactive', FAILED: 'error' }, logger: { log() {} },
        utils: { isActivityInPogress: () => now >= period.start && now <= period.end, convertPkgToStr() {} },
        delayRequest({ url, data, retryCount }) {
          assert.equal(retryCount, url.endsWith('query') ? 3 : undefined);
          return expected.respond(url.slice(5), data);
        },
      });
      const result = await runSharkActivity({ farmNowSeconds: () => now, magicPoolRewards: { pasturePublicGift: period },
        cgi: { callShark(channel, path, fields) { assert.equal(channel, 'nc'); return { data: actual.respond(path, fields) }; } },
      }, id);
      assert.deepEqual(actual.calls, expected.calls);
      assert.equal(result.actions, Number(!claimCode && expected.calls.length === before + 2));
      assert.equal(['online','claimed'].includes(result.status) ? 'ok' : result.status, status);
    }
  });
}
