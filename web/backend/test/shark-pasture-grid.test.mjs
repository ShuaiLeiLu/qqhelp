import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const id = 'PastureJiuGongGe';
function originalFunction(dir, module, name, hash) {
  const file = readFileSync(new URL('../../../_shark/' + dir + '/' + module + '.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(file).digest('hex'), hash);
  const text = file.map(b => b ^ 123).toString(), start = text.indexOf('async function ' + name + '(');
  assert.ok(start >= 0);
  return text.slice(start, text.indexOf('\n}', start) + 2);
}
const entries = [
  ['活动[戒]@2.7.1/src', 'd4a52013e51d128e1a8e6fa2c5a08a42962fcb3153871beb955b8cb84cb992c9',
    'utils', '95f3c7be7fb548e8048becfb56c45bfed384118db477b4271eae191ed92b3171'],
  ['农•活动[番茄]@0.0.1/src/activities', 'f759cdbbac9cd3c81da63ca0e39f11b23c03edc7beda1e24e513e7f30458ab28',
    '_runtime', 'e67ceed2b8cc1ef978ce6e44b51eb65771906d37da0e490622c17990dd0d98fb'],
].map(([dir, hash, module, helperHash]) => originalFunction(dir, module, 'isYellowDiamond', helperHash) +
  '\n' + originalFunction(dir, id, 'activityLogic', hash) + '\nactivityLogic()');
for (const label of ['黄钻','普通用户','仅第二签','累计奖励拒绝','首签拒绝','次签限额','主页失败',
  '资格查询无用户','资格查询业务错误但含有效用户','资格状态为字符串','资格状态失效']) {
  test('九宫格共享服务器、独立缓存和跨日 ' + label, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    function server() {
      const calls = [];
      let count, bonus, actions = 0;
      return { calls, actions: () => actions, reset() { count = Number(label === '仅第二签'); bonus = 1; },
        request(channel, path, data) {
          calls.push([channel, path, { ...data }]);
          if (channel === 'nc') {
            if (label === '资格查询无用户') return { ecode: -3 };
            return { ecode: label === '资格查询业务错误但含有效用户' ? -3 : 0,
              user: { yellowlevel: label === '普通用户' ? 0 : 2,
                yellowstatus: label === '资格状态为字符串' ? '2' : label === '资格状态失效' ? 1 : 2 } };
          }
          if (path.endsWith('login_click')) return { ecode: label === '主页失败' ? -1 : 0, days: '3', bonus, sign_num: String(count) };
          if (data.flag === '1') {
            if (label === '累计奖励拒绝') return { ecode: -2 };
            bonus = 0;
          } else {
            if (label === '首签拒绝' && count === 0) return { ecode: -7 };
            if (label === '次签限额' && count === 1) return { ecode: '-50080' };
            count++;
          }
          actions++;
          return { ecode: 0 };
        } };
    }
    const original = server(), actual = server();
    const cgi = { callShark(channel,path,data) { return { data: actual.request(channel,path,data) }; } };
    let now = 1900000000;
    for (let day = 0; day < 2; day++, now += 86400) {
      actual.reset(); original.reset();
      const caches = [new Map(), new Map()];
      for (const edition of [0,1,0,1]) {
        const before = original.actions();
        const status = await runInNewContext(entries[edition], {
          player: { rule: { pasture_jiugongge_signin: true } }, logger: { log() {} },
          cache: caches[edition], ErrCode: { FAILED: 'error', SUCCESSED: 'ok' },
          request({ url, data, retryCount }) {
            assert.equal(retryCount, 3);
            return original.request('nc', url.slice(5), data);
          },
          delayRequest({ url, data, retryCount }) {
            assert.equal(retryCount, url.endsWith('login_click') ? 3 : undefined);
            return original.request('mc',url.slice(5),data);
          },
        });
        const result = await runSharkActivity({ qq: label, farmNowSeconds: () => now,
          cgi,
        }, id, {}, String(edition));
        assert.deepEqual(actual.calls, original.calls);
        assert.equal(result.actions, original.actions() - before);
        assert.equal(['online','claimed'].includes(result.status) ? 'ok' : result.status, status);
      }
    }
  });
}
