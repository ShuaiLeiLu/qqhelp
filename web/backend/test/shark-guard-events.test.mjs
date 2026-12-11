import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { runInNewContext } from 'node:vm';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const root = new URL('../../../', import.meta.url);
const config = parseMagicPoolRewardConfig(readFileSync(new URL('xml/UCConfig.json', root), 'utf8'));
const dirs = ['活动[戒]@2.7.1/src', '农•活动[番茄]@0.0.1/src/activities'];
for (const [id, controller, key, rule, ...hashes] of [
  ['Farm30ShouWeiPeiYang', 'ActivityShouWeiPeiYangEntranceController', 'guardTraining', 'farm_shouweipeiyang',
    '7da76244f6552eb6d6fa0547c915f7f92afd34b28e9e94d26e2601dc11c4ca9f','79c0c76b890f57f8ad5e767ee4f6208b9e760d2857555436b53452cbe6837730'],
  ['Farm30ShenBingXianShi', 'ActivityShenBingXianShiEntranceController', 'divineForge', 'farm_shenbingxianshi',
    'd2e3d5a93ec02147591cfdae0011c77958d1fbe9f3b9f024aea4925430b1d752','ef3190b8dfcd74ca14d738f0aec8ef519b5411d3d8eb8570d961ba4476566919'],
]) {
  const sources = dirs.map((dir, index) => {
    const bytes = readFileSync(new URL('_shark/' + dir + '/' + id + '.jsc', root));
    assert.equal(createHash('sha256').update(bytes).digest('hex'), hashes[index]);
    const text = bytes.map(b => b ^ 123).toString(), start = text.indexOf('async function activityLogic(');
    assert.ok(start >= 0);
    return '(' + text.slice(start, text.indexOf('\n}', start) + 2) + ')()';
  });
  for (const scene of ['未开放','空','正常','字符串','已有奖励','查询失败','第二次操作失败','进度奖励失败','达到上限']) {
    test(id + ' 双包回放 ' + scene, async t => {
      t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
      function fixture() {
        const calls = [];
        let actions = 0;
        return { calls, count: () => actions, request(path, fields) {
          calls.push([path, { ...fields }]);
          if (path === 'query') {
            const data = { ecode: scene === '查询失败' ? -1 : 0, score: scene === '空' ? 0 : 9,
              scoreExFlag: scene === '已有奖励' ? 111 : 0, vt2170: scene === '空' ? 0 : 3, l_limit_2: 1 };
            for (let i = 1; i <= 5; i++) {
              data['missionCompleteFlag_' + i] = scene === '空' ? 0 : 10000000011;
              data['ex_flag_' + i] = scene === '字符串' ? '0' : scene === '已有奖励' ? 10000000011 : 0;
            }
            return data;
          }
          if ((scene === '第二次操作失败' && actions === 1) || (scene === '进度奖励失败' && fields.act.endsWith('003'))) return { ecode: -3 };
          actions++;
          return { ecode: 0, vt2170: scene === '达到上限' ? 5 : 3 - actions, vt10003: 5, vt10004: 5, vt10005: 4, vt10006: 9, pkg: [] };
        } };
      }
      const now = config[key].start - Number(scene === '未开放');
      const actual = fixture();
      const result = await runSharkActivity({ magicPoolRewards: config, farmNowSeconds: () => now,
        cgi: { callShark(channel, path, data) { assert.equal(channel, 'nc'); return { data: actual.request(path, data) }; } },
      }, id);
      for (const source of sources) {
        const expected = fixture();
        const status = await runInNewContext(source, {
          player: { rule: { [rule]: true } }, activityName: id, activityType: 'farm', activityId: controller,
          logger: { log() {} }, ErrCode: { SUCCESSED: 'ok', FAILED: 'error', NOT_POGRESS: 'inactive' },
          utils: { isActivityInPogress: () => now >= config[key].start, getFarmActivityInfo: () => ({}),
            convertPkgToStr() {}, getVirtualConfigs: () => [] },
          delayRequest({ url, data, retryCount }) {
            assert.equal(retryCount, url.endsWith('query') ? 3 : undefined);
            return expected.request(url.slice(5), data);
          },
        });
        assert.deepEqual(actual.calls, expected.calls);
        assert.equal(result.actions, expected.count());
        assert.equal(['online', 'claimed'].includes(result.status) ? 'ok' : result.status, status);
      }
    });
  }
}
