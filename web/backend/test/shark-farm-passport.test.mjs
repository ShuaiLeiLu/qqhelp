import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { SharkActivitySchedule } from '../src/shark/activitySchedule.ts';

const id = 'Farm30Passport', now = 1900000000;
const sources = [
  ['活动[戒]@2.7.1/src','1ae02cf4840670ce24ac844c3ac75c5c7c58af83df0e15c605589c374b90bc72'],
  ['农•活动[番茄]@0.0.1/src/activities','ca833addbedc86a5452f722741eff63fd91e202e3715c3c9ce461acf380fea14'],
].map(([dir, hash]) => {
  const file = readFileSync(new URL('../../../_shark/' + dir + '/' + id + '.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(file).digest('hex'), hash);
  const text = file.map(b => b ^ 123).toString();
  return ['activityLogic','getFarmPassportGift','getFarmPassportFinalGift'].map(name => {
    const i = text.indexOf('async function ' + name + '(');
    assert.ok(i >= 0);
    return text.slice(i, text.indexOf('\n}', i) + 2);
  }).join('\n') + '\nactivityLogic()';
});

for (const [label, options, xp, mask, error] of [
  ['多奖励', ['normal','master','normal_final','master_final'], 5400, 1020, 0],
  ['单独开启高级', ['master'], 600, 0, 0], ['普通最终', ['normal_final'], 5400, 0, 0],
  ['高级最终', ['master_final'], 5400, 0, 0], ['未到最终门槛', ['normal_final'], 5399, 0, 0],
  ['字符串经验', ['master_final'], '600', 0, 0], ['活动关闭', ['normal'], 0, 0, -10],
  ['领取失败', ['normal'], 0, 0, -2],
]) {
  test('农场通行证双包回放 ' + label, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    const rule = Object.fromEntries(options.map(k => ['farm_passport_' + k, true]));
    for (const [edition, source] of sources.entries()) {
      const dispatch = [];
      await new SharkActivitySchedule(edition ? 'tomato' : 'ring').run(rule,
        () => Date.parse('2030-01-03T20:00:00+08:00') / 1000, async name => { dispatch.push(name); return { actions: 0, status: 'online' }; });
      assert.deepEqual(dispatch, [id]);
      function server() {
        const calls = [];
        const home = { ecode: error === -10 ? -10 : 0, v_master: 1, l_draw_normal: mask, l_draw_master: mask,
          l_old_jy: xp, l_new_jy: 0, l_draw_day: 0, l_draw_final: 0 };
        return { calls, request(path, fields) {
          calls.push([path,{ ...fields }]);
          if (path === 'query') return { ...home };
          if (error) return { ecode: error };
          if (fields.act === '2197002') home[fields.type === 1 ? 'l_draw_normal' : 'l_draw_master'] |= 1 << (fields.id - 1);
          else home[fields.act === '2197004' ? 'l_draw_day' : 'l_draw_final'] = 1;
          return { ecode: 0, pkg: [] };
        } };
      }
      const actual = server(), expected = server(), cache = new Map();
      const cgi = { callShark(channel, path, fields) {
        assert.equal(channel, 'nc'); return { data: actual.request(path, fields) };
      } };
      for (let i = 0; i < 9; i++) {
        const status = await runInNewContext(source, {
          player: { rule }, cache, activityName: id, logger: { log() {} }, utils: { convertPkgToStr() {} },
          ErrCode: { SUCCESSED: 0, FAILED: 'error', NOT_POGRESS: 'inactive' },
          delayRequest({ url, data, retryCount, options }) {
            if (url.endsWith('query')) { assert.equal(retryCount, 3); assert.deepEqual([...options.successEcodes], [0,-10]); }
            return expected.request(url.slice(5), data);
          },
        });
        const result = await runSharkActivity({ qq: label, farmNowSeconds: () => now, cgi }, id, rule, String(edition));
        assert.equal(['claimed','online'].includes(result.status) ? 0 : result.status, status);
        assert.deepEqual(actual.calls, expected.calls);
      }
    }
  });
}
