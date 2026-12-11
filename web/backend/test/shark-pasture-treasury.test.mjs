import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const id = 'PastureJingLingBaoKu';
const sources = [
  ['活动[戒]@2.7.1/src','d18d433012b781f9bdbbb6ebe5f08c9973c754468d950ac2d99cd5157d549d88'],
  ['农•活动[番茄]@0.0.1/src/activities','75d9759d91b73850b91eb5d948eca22ecd4a9fa98ceaa6ef53a9e101cf4a99a6'],
].map(([dir, hash]) => {
  const bytes = readFileSync(new URL('../../../_shark/' + dir + '/' + id + '.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
  const text = bytes.map(b => b ^ 123).toString(), start = text.indexOf('async function activityLogic(');
  assert.ok(start >= 0);
  return '(' + text.slice(start, text.indexOf('\n}', start) + 2) + ')()';
});
for (const [label, shop, treasury, rejected] of [
  ['两次免费',0,0,''], ['仅商店',0,1,''], ['仅宝库','0',0,''], ['都已领取',1,1,''],
  ['商店查询失败',0,0,'a22index'], ['商店抽取失败',0,0,'a22draw'],
  ['宝库查询失败',0,0,'a17index'], ['宝库抽取失败',0,0,'a17draw'],
]) {
  test('精灵宝库双包同场 ' + label, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    function server() {
      const taken = { a22: shop, a17: treasury }, calls = [];
      return { calls, request(path, fields) {
        calls.push([path, { ...fields }]);
        if (fields.act === rejected) return { ecode: -3 };
        const place = fields.act.slice(0, 3);
        if (fields.act.endsWith('index')) return { ecode: 0, free: taken[place] };
        taken[place] = 1;
        return { ecode: 0, s: place + '奖励' };
      } };
    }
    const actual = server(), expected = server();
    for (const source of sources) {
      const messages = [];
      const status = await runInNewContext(source, { player: { rule: { pasture_jinglingbaoku: true } }, activityName: id,
        ErrCode: { FAILED: 'error', SUCCESSED: 'ok' }, logger: { log: message => messages.push(message) },
        delayRequest({ url, data, retryCount }) {
          assert.equal(retryCount, data.act.endsWith('index') ? 3 : undefined);
          return expected.request(url.slice(5), data);
        },
      });
      const result = await runSharkActivity({ cgi: { callShark(channel, path, fields) {
        assert.equal(channel, 'mc');
        return { data: actual.request(path, fields) };
      } } }, id);
      assert.deepEqual(actual.calls, expected.calls);
      assert.equal(result.actions, messages.length);
      for (const message of messages) assert.ok(result.detail.includes(message));
      assert.equal(['online','claimed'].includes(result.status) ? 'ok' : result.status, status);
    }
  });
}
