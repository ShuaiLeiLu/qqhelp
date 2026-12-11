import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';

const id = 'AppFarm30QiRiQiYuanLi';
const catalog = parseMagicPoolRewardConfig(readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url),'utf8'));
const { start, end } = catalog.mobileGiftWindows.activityqiyuanjuan;
const sources = [
  ['活动[戒]@2.7.1/src','86a8d46f64a997f505130ded69b58d5693af9c1ba6e842d3b0b3f1a2dccc296d'],
  ['农•活动[番茄]@0.0.1/src/activities','eb088f783f02743f346cf8f73a140a916cc2ff54b5290673bd2fbf6867ff66a9'],
].map(([dir,hash]) => {
  const bytes = readFileSync(new URL('../../../_shark/' + dir + '/' + id + '.jsc',import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
  const text = bytes.map(b => b ^ 123).toString(), at = text.indexOf('async function activityLogic(');
  assert.ok(at >= 0);
  return '(' + text.slice(at, text.indexOf('\n}', at) + 2) + ')()';
});
for (const [label, now, day, initial, homeCode, claimCode] of [
  ['开放前',start - 1,1,0,0,0], ['首日',start,1,0,0,0], ['末日',end,'7','63',0,0],
  ['当天已领',end,7,64,0,0], ['结束后',end + 1,1,0,0,0], ['领取时已领',start,1,0,0,'-102'],
  ['主页拒绝',start,1,0,-102,0], ['领取失败',start,1,0,0,-3],
]) {
  test('七日祈愿礼双包回放 ' + label, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    function server() {
      let flag = initial;
      const calls = [];
      return { calls, request(path, fields) {
        calls.push([path, { ...fields }]);
        if (fields.act === 'day7Login_index') return { ecode: homeCode, flag, days: day };
        if (!claimCode) flag |= 1 << (day - 1);
        return { ecode: claimCode, flag, days: day, s: '礼包' };
      } };
    }
    const expected = server(), actual = server();
    for (const source of sources) {
      const messages = [];
      const status = await runInNewContext(source, {
        player: { platform: 14, version: 1, rule: { app_farm_qiriqiyuanli: true } }, activityType: 'farm',
        activityId: 'activityqiyuanjuan', activityName: id, logger: { log: message => messages.push(message) },
        utils: { isActivityInPogress: () => now >= start && now <= end },
        ErrCode: { SUCCESSED: 'ok', NOT_POGRESS: 'inactive', FAILED: 'error' },
        delayRequest({ url, data, retryCount }) {
          assert.equal(retryCount, data.act === 'day7Login_index' ? 3 : undefined);
          return expected.request(url.slice(5),data);
        },
      });
      const run = await runSharkActivity({ farmNowSeconds: () => now, magicPoolRewards: catalog,
        cgi: { callShark(domain,path,data) { assert.equal(domain,'nc'); return { data: actual.request(path,data) }; } },
      }, id);
      assert.deepEqual(actual.calls, expected.calls);
      assert.equal(run.actions, messages.length);
      assert.equal(['online','claimed'].includes(run.status) ? 'ok' : run.status, status);
    }
  });
}
