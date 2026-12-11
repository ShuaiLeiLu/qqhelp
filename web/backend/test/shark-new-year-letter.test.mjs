import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';

const id = 'AppFarmNewYear';
const catalog = parseMagicPoolRewardConfig(readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8'));
const { start, end } = catalog.mobileGiftWindows.activitynewyearletter;
const sources = [
  ['活动[戒]@2.7.1/src', '384ef4bba432bf691e1c587deac5db16535a74c3f3b9e4be51a8012f6e93161d'],
  ['农•活动[番茄]@0.0.1/src/activities', '0d148a053323ada0237add5b9e5712b35121664fd8bfaa31c5de35bdb6b68a13'],
].map(([directory, hash]) => {
  const bytes = readFileSync(new URL('../../../_shark/' + directory + '/' + id + '.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
  const text = bytes.map(b => b ^ 123).toString();
  const at = text.indexOf('async function activityLogic(');
  assert.ok(at >= 0);
  return '(' + text.slice(at, text.indexOf('\n}', at) + 2) + ')()';
});

for (const [label, now, reward, homeCode, shareCode] of [
  ['开放前', start - 1, 0, 0, 0], ['开放首秒', start, 0, 0, 0], ['末秒', end, '0', 0, 0],
  ['结束后', end + 1, 0, 0, 0], ['已领取', start, 1, 0, 0], ['缺少奖励标志', start, undefined, 0, 0],
  ['主页 4', start, 0, 4, 0], ['主页字符串零', start, 0, '0', 0],
  ['分享字符串零', start, 0, 0, '0'], ['分享返回 4', start, 0, 0, 4],
  ['分享返回字符串 4', start, 0, 0, '4'], ['分享失败', start, 0, 0, -3],
]) {
  test('新年信双包回放 ' + label, async t => {
    t.mock.method(globalThis, 'setTimeout', callback => queueMicrotask(callback));
    function server() {
      let flag = reward;
      const calls = [];
      return { calls, request(path, fields) {
        calls.push([path, { ...fields }]);
        if (fields.act === 'nylitter_index') return { ecode: homeCode, reward: flag };
        assert.equal(fields.act, 'nylitter_reward');
        if (shareCode === 0) flag = 1;
        return { ecode: shareCode, items: [{ name: '种子', num: 2 }] };
      } };
    }
    const reference = server(), local = server();
    for (const source of sources) {
      const messages = [];
      const status = await runInNewContext(source, {
        activityType: 'farm', activityId: 'MineActivityNewYearLetterEntraceController', activityName: '新年的一封信',
        player: { rule: { app_farm_newyear: true }, platform: 14, version: 1 },
        ErrCode: { SUCCESSED: 'ok', FAILED: 'error', NOT_POGRESS: 'inactive' },
        logger: { log: msg => messages.push(msg) },
        utils: { isActivityInPogress: () => now >= start && now <= end,
          convertPkgToStr: items => items.map(item => item.name + 'x' + item.num).join(', ') },
        delayRequest({ url, data, retryCount }) {
          assert.equal(retryCount, data.act === 'nylitter_index' ? 3 : undefined);
          return reference.request(url.slice(5), data);
        },
      });
      const run = await runSharkActivity({
        farmNowSeconds: () => now, magicPoolRewards: catalog,
        cgi: { callShark(domain, path, fields) {
          assert.equal(domain, 'nc');
          return { data: local.request(path, fields) };
        } },
      }, id);
      assert.deepEqual(local.calls, reference.calls);
      assert.equal(run.actions, messages.length);
      if (messages.length) assert.ok(messages[0].includes(run.detail));
      assert.equal(['online', 'claimed'].includes(run.status) ? 'ok' : run.status, status);
    }
  });
}
