import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';
import { SharkActivitySchedule } from '../src/shark/activitySchedule.ts';

const id = 'AppFarm30Passport';
const catalog = parseMagicPoolRewardConfig(readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url),'utf8'));
const window = catalog.mobileGiftWindows.activityminebattlepass;
const entries = [
  ['活动[戒]@2.7.1/src','6e3e1ceeb98817675e0f5816310dd8843cc704312279dc952c1e0c4902f7e9a1'],
  ['农•活动[番茄]@0.0.1/src/activities','2b4900a68459643d2b673228a8bb0bc5974dfd59f36dcbd7001294fe4f57ccd8'],
].map(([dir, digest]) => {
  const bytes = readFileSync(new URL('../../../_shark/' + dir + '/' + id + '.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), digest);
  const text = bytes.map(x => x ^ 123).toString();
  return ['activityLogic','getAppFarmPassportGift','getAppFarmPassportFinalGift'].map(name => {
    const at = text.indexOf('async function ' + name + '(');
    assert.ok(at >= 0);
    return text.slice(at, text.indexOf('\n}', at) + 2);
  }).join('\n') + '\nactivityLogic()';
});
for (const [scene, keys, xp, mask] of [
  ['未开放',['normal'],1,0], ['零经验',['normal'],0,0], ['整600',['normal'],600,1],
  ['十进制领奖标记',['master'],6000,101], ['未达最终门槛',['normal_final'],5400,0],
  ['最终礼包',['normal_final','master_final'],5401,0], ['单开高级最终',['master_final'],6000,0],
  ['未购买进阶',['master'],6000,0], ['业务失败',['normal'],1,0], ['领取失败',['normal'],1,0],
]) {
  test('矿山通行证双包 ' + scene, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    const rule = Object.fromEntries(keys.map(key => ['app_farm_passport_' + key, true]));
    const now = scene === '未开放' ? window.end + 1 : window.start;
    function server() {
      const calls = [], home = { ecode: scene === '业务失败' ? -10 : 0, l_old_jy: xp, l_new_jy: 0,
        l_draw_normal: mask, l_draw_master: mask, v_master: Number(scene !== '未购买进阶'), l_draw_day: 0, l_draw_final: 0 };
      return { calls, request(path, fields) {
        calls.push([path, { ...fields }]);
        if (fields.act === 'index') return { ...home };
        if (scene === '领取失败') return { ecode: -2 };
        if (fields.act === 'ex') home[fields.type === 1 ? 'l_draw_normal' : 'l_draw_master'] += 10 ** (fields.id - 1);
        else home[fields.act === 'exd' ? 'l_draw_day' : 'l_draw_final'] = 1;
        return { ecode: 0, pkg: [], s: '礼包' };
      } };
    }
    const expected = server(), actual = server();
    for (const [i, source] of entries.entries()) {
      const calls = [];
      await new SharkActivitySchedule(i ? 'tomato' : 'ring').run(rule, () => Date.parse('2030-01-03T20:00:00+08:00') / 1000,
        async name => { calls.push(name); return { actions: 0, status: 'online' }; });
      assert.deepEqual(calls, [id]);
      for (let run = 0; run < 3; run++) {
        const status = await runInNewContext(source, {
          player: { rule, platform: 13, version: '06.11' }, activityType: 'farm', activityId: 'activityminebattlepass', activityName: id,
          utils: { isActivityInPogress: () => now <= window.end, convertPkgToStr() {} }, logger: { log() {} },
          ErrCode: { SUCCESSED: 0, NOT_POGRESS: 'inactive', FAILED: 'error' }, delayRequest({ url, data, retryCount }) {
            assert.equal(retryCount, data.act === 'index' ? 3 : undefined);
            return expected.request(url.slice(5),data);
          },
        });
        const result = await runSharkActivity({ readActivityPlayerClient: () => ({ platform: 13, version: '06.11' }), qq: scene, farmNowSeconds: () => now, magicPoolRewards: catalog,
          cgi: { callShark(channel,path,fields) { assert.equal(channel,'nc'); return { data: actual.request(path,fields) }; } },
        }, id, rule, i ? '农•活动[番茄]@0.0.1' : '活动[戒]@2.7.1');
        assert.deepEqual(actual.calls, expected.calls);
        assert.equal(['claimed','online'].includes(result.status) ? 0 : result.status, status);
      }
    }
  });
}
