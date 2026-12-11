import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';

const id = 'AppFarm30XinNianKuangGong';
const catalog = parseMagicPoolRewardConfig(readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8'));
const { start, end } = catalog.mobileGiftWindows.activitybabytigger;
const editions = [
  ['活动[戒]@2.7.1/src', '1b184d5249c8d2b61913d0d70c32d24103e3e8c6379ebf3c9f1c834a1500eea4'],
  ['农•活动[番茄]@0.0.1/src/activities', 'a03898c15db75a62d186cb032a3acefbcc7f816a4fe545b3e4e207ceb605b727'],
].map(([dir, hash]) => {
  const bytes = readFileSync(new URL('../../../_shark/' + dir + '/' + id + '.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
  const text = bytes.map(x => x ^ 123).toString();
  const begin = text.indexOf('async function activityLogic(');
  assert.ok(begin >= 0);
  return { dir, entry: '(' + text.slice(begin, text.indexOf('\n}', begin) + 2) + ')()' };
});

for (const [name, options] of [
  ['开放前', { at: start - 1 }], ['结束后', { at: end + 1 }], ['结束秒', { at: end }],
  ['只点亮', { milestone: false, seasonal: false }], ['首次点亮达到七格', { lights: '111111' }],
  ['字符串长度与点亮数分别判定', { lights: '0'.repeat(28), count: 2 }],
  ['点亮已满', { lights: '1'.repeat(28) }], ['次数超过二', { count: 3 }],
  ['点亮被拒后继续', { rejectLight: -1 }], ['累计奖励被拒', { rejectId: 1, code: -14 }],
  ['春节奖励暂不可领', { rejectId: 6, code: '-14' }], ['春节第二份失败', { rejectId: 7, code: -3 }],
  ['字符串领取记录', { exchanged: '100' }], ['活动主页失败', { rejectHome: -14 }],
  ['仅春节礼包', { milestone: false }], ['仅累计礼包', { seasonal: false }],
]) {
  test('新年矿工双包回放 ' + name, async t => {
    t.mock.method(globalThis, 'setTimeout', callback => queueMicrotask(callback));
    const rule = { app_farm_xinniankuanggong: true, app_farm_xinniankuanggong_get: options.milestone ?? true,
      app_farm_xinniankuanggong_time_get: options.seasonal ?? true };
    function server() {
      const calls = [];
      let lights = options.lights ?? '1'.repeat(13), count = options.count ?? 1;
      let exchanged = options.exchanged ?? 0;
      return { calls, request(path, params) {
        calls.push([path, { ...params }]);
        const { act, id } = params;
        if (act === 'index') return { ecode: options.rejectHome ?? 0, l_light: lights, l_light_num: count, l_exchange: exchanged };
        if (act === 'light') {
          if (options.rejectLight) return { ecode: options.rejectLight };
          lights += '1';
          count++;
          return { ecode: 0, l_light: lights, l_light_num: count, pkg: [] };
        }
        assert.equal(act, 'exchange');
        if (id === options.rejectId) return { ecode: options.code };
        if (String(exchanged).at(-id) === '1') return { ecode: -3 };
        exchanged = Number(exchanged) + 10 ** (id - 1);
        return { ecode: 0, pkg: [] };
      } };
    }
    const orig = server(), local = server();
    const caches = new Map();
    const cgi = { callShark(domain, path, fields) {
      assert.equal(domain, 'nc');
      return { data: local.request(path, fields) };
    } };
    const initial = options.at ?? start;
    for (const now of [initial, initial, initial + 86400]) {
      for (const { dir, entry } of editions) {
        const logs = [];
        const date = Math.floor((now + 28800) / 86400);
        const status = await runInNewContext(entry, {
          player: { rule, platform: 13, version: '06.11' }, activityName: id, activityType: 'farm', activityId: 'activitybabytigger',
          utils: { isActivityInPogress: () => now >= start && now <= end, convertPkgToStr: () => '' },
          logger: { log: message => logs.push(message) }, ErrCode: { SUCCESSED: 'ok', FAILED: 'error', NOT_POGRESS: 'inactive' },
          cache: {
            get: key => caches.get(dir + key) === date,
            set(key, value, expiry) {
              assert.equal(expiry, 'tomorrow');
              assert.equal(value, 1);
              caches.set(dir + key, date);
            },
          },
          delayRequest({ url, data, retryCount }) {
            assert.equal(retryCount, data.act === 'index' ? 3 : undefined);
            return orig.request(url.slice(5), data);
          },
        });
        const result = await runSharkActivity({
          qq: name, readActivityPlayerClient: () => ({ platform: 13, version: '06.11' }), magicPoolRewards: catalog, farmNowSeconds: () => now,
          cgi,
        }, id, rule, dir.split('/')[0]);
        assert.deepEqual(local.calls, orig.calls);
        assert.equal(result.actions, logs.length);
        assert.equal(['online', 'claimed'].includes(result.status) ? 'ok' : result.status, status);
      }
    }
  });
}
