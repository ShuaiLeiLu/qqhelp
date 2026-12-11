import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';

const id = 'AppFarm30KuangGongHeCheng';
const catalog = parseMagicPoolRewardConfig(readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8'));
const { start, end } = catalog.mobileGiftWindows.activitybsxr;
const sources = [
  ['活动[戒]@2.7.1/src', 'fb8f6008b82bdf64893bf981d2c7dac3628fd3e22326168e435d3f45425301a1'],
  ['农•活动[番茄]@0.0.1/src/activities', 'f40816d0ca253745ee8c0cd9b8a58593abb65a062e7d571506d9451128c883d1'],
].map(([directory, hash]) => {
  const bytes = readFileSync(new URL('../../../_shark/' + directory + '/' + id + '.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
  const decoded = bytes.map(b => b ^ 123).toString();
  const at = decoded.indexOf('async function activityLogic(');
  assert.ok(at >= 0);
  return '(' + decoded.slice(at, decoded.indexOf('\n}', at) + 2) + ')()';
});

for (const [name, now, today, initial, signed, codes] of [
  ['开放前', start - 1, false, 0, 1, {}],
  ['结束后', end + 1, false, 6, 7, {}],
  ['首次签到', start, false, 0, 1, {}],
  ['签到升至七天', end, false, 6, '7', {}],
  ['签到后采用服务端较小计数', start, false, 7, 1, {}],
  ['同日已签', end, true, 6, 7, {}],
  ['同日补领累计礼', start, true, 7, 7, {}],
  ['累计礼已领', start, false, 6, 7, { getlogingift: '-12' }],
  ['主页失败', start, false, 6, 7, { index: -12 }],
  ['签到失败', start, false, 7, 7, { sign: -12 }],
  ['累计礼失败', start, false, 6, 7, { getlogingift: -3 }],
]) {
  test('矿工合成双包回放 ' + name, async t => {
    t.mock.method(globalThis, 'setTimeout', callback => queueMicrotask(callback));
    function server() {
      const calls = [];
      let last = today ? now : now - 86400;
      let days = initial;
      let gotGift = false;
      return { calls, request(path, fields) {
        calls.push([path, { ...fields }]);
        const { act } = fields;
        if (codes[act]) return { ecode: codes[act] };
        if (act === 'sign') {
          last = now;
          days = signed;
        }
        if (act === 'getlogingift') {
          if (gotGift) return { ecode: -12 };
          gotGift = true;
        }
        return { ecode: 0, l_login_ts: last, l_login: days, pkg: [] };
      } };
    }
    const reference = server(), local = server();
    for (const source of sources) {
      const logs = [];
      const status = await runInNewContext(source, {
        activityType: 'farm', activityId: 'activitybsxr', activityName: id,
        player: { rule: { app_farm_kuanggonghecheng: true }, platform: 14, version: 1 },
        ErrCode: { SUCCESSED: 'ok', FAILED: 'error', NOT_POGRESS: 'inactive' },
        time: { isToday: ts => ts === now },
        logger: { log: message => logs.push(message) },
        utils: { convertPkgToStr: () => '', isActivityInPogress: () => now >= start && now <= end },
        delayRequest({ url, data, retryCount }) {
          assert.equal(retryCount, data.act === 'index' ? 3 : undefined);
          return reference.request(url.slice(5), data);
        },
      });
      const result = await runSharkActivity({
        farmNowSeconds: () => now, magicPoolRewards: catalog,
        cgi: { callShark(domain, path, fields) {
          assert.equal(domain, 'nc');
          return { data: local.request(path, fields) };
        } },
      }, id);
      assert.deepEqual(local.calls, reference.calls);
      assert.equal(result.actions, logs.length);
      assert.equal(['claimed', 'online'].includes(result.status) ? 'ok' : result.status, status);
    }
  });
}
