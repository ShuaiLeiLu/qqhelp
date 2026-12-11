import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { runInNewContext } from 'node:vm';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const root = new URL('../../../', import.meta.url);
const xml = readFileSync(new URL('xml/UCConfig.json', root), 'utf8').replace(/^\uFEFF/, '');
const catalog = parseMagicPoolRewardConfig(xml);
const records = JSON.parse(xml).ActivityConfig.ActivityList;
const dirs = ['活动[戒]@2.7.1/src', '农•活动[番茄]@0.0.1/src/activities'];
for (const [level, controller, ...hashes] of [
  [2, 'ActivityYuXiLianYeEntranceController', '3495691182166be64e7245f2e737c978974d4137ddd0f0eb82859de07c67200d', 'b7f78be1d79ced8c3f4f6861e39622f5a937cac10214e93e7ff76c66b1a43e75'],
  [3, 'ActivityQMHJEntranceController', '137e526e2d0e020b7fd2fc3263cc563ee9521571b8b16a19cc0c44d96695d34f', '7873746f43ae681d30b21202541d3ec5792ddce766470088762374e1cc84cc0f'],
]) {
  const id = 'Farm30ShouWeiJinJie' + level;
  const rule = 'farm_showweijinjie' + level, third = level === 3;
  const record = records.find(item => item.entranceController === controller);
  const period = catalog['guardAdvance' + level];
  const sources = dirs.map((dir, idx) => {
    const bytes = readFileSync(new URL('_shark/' + dir + '/' + id + '.jsc', root));
    assert.equal(createHash('sha256').update(bytes).digest('hex'), hashes[idx]);
    const text = bytes.map(x => x ^ 123).toString(), start = text.indexOf('async function activityLogic(');
    assert.ok(start >= 0);
    return '(' + text.slice(start, text.indexOf('\n}', start) + 2) + ')()';
  });
  for (const scene of ['过期','首日','末日20点前','末日20点','关闭兑换','VIP已领','VIP失败','体力上限','兑换失败','积分为字符串']) {
    test(id + ' 双包回放 ' + scene, async t => {
      t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
      const boundary = Math.floor((period.end + 28800) / 86400) * 86400 + 43200;
      const now = scene === '过期' ? period.end + 1 : scene === '首日' ? period.start : boundary - Number(scene === '末日20点前');
      const enabled = scene !== '关闭兑换';
      function server() {
        const calls = [];
        let remaining = 2, balance = 1800, actions = 0;
        return { calls, actions: () => actions, request(path, fields) {
          calls.push([path, { ...fields }]);
          const stamina = third ? 'vt2844' : 'vt2082';
          if (path === 'query') return { ecode: 0, [stamina]: remaining,
            [third ? 'score' : 'l_jf']: scene === '积分为字符串' ? '20' : balance,
            [third ? 'vipts' : 'vip_draw_ts']: scene === 'VIP已领' ? now : 0 };
          if (fields.act === (third ? '2256007' : '2041004')) {
            if (scene === 'VIP失败') return { ecode: -3 };
            actions++;
            return { ecode: 0, [stamina]: ++remaining };
          }
          if (fields.act === (third ? '2256004' : '2041002')) {
            actions++;
            return { ecode: 0, [stamina]: scene === '体力上限' ? remaining : --remaining, score: 1, add: 1, pkg: [] };
          }
          if (scene === '兑换失败') return { ecode: -4 };
          actions++;
          balance = Math.max(0, balance - 600);
          return { ecode: 0, score: balance, pkg: [] };
        } };
      }
      const actual = server();
      const result = await runSharkActivity({ magicPoolRewards: catalog, farmNowSeconds: () => now, farmVipExpiresAt: () => now + 1,
        cgi: { callShark(channel, path, fields) { assert.equal(channel, 'nc'); return { data: actual.request(path, fields) }; } },
      }, id, { [rule + '_exchange']: enabled });
      for (const source of sources) {
        const expected = server();
        const status = await runInNewContext(source, {
          activityType: 'farm', activityId: controller, activityName: id,
          player: { rule: { [rule]: true, [rule + '_exchange']: enabled }, farm_vip_expired: now + 1 },
          timestamp: () => now, time: { isToday: ts => ts === now }, logger: { log() {} },
          isExchangeTime: () => now >= boundary,
          utils: { isActivityInPogress: () => now <= period.end, getFarmActivityInfo: () => record,
            isActivityLastDay: () => now >= boundary - 72000, convertPkgToStr() {} },
          ErrCode: { SUCCESSED: 'ok', NOT_POGRESS: 'inactive', FAILED: 'error' },
          delayRequest({ url, data, retryCount }) {
            assert.equal(retryCount, url.endsWith('query') ? 3 : undefined);
            return expected.request(url.slice(5), data);
          },
        });
        assert.deepEqual(actual.calls, expected.calls);
        assert.equal(result.actions, expected.actions());
        assert.equal(['online','claimed'].includes(result.status) ? 'ok' : result.status, status);
      }
    });
  }
}
