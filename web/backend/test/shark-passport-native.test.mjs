import test from 'node:test';
import assert from 'node:assert/strict';
import { FARM_DEFAULTS, mergeOptions } from '../src/config.ts';
import { runActivitiesByDomain } from '../src/workers/modules/activitiesSuite.ts';

for (const mine of [false, true]) {
  const prefix = mine ? 'actMinePassport' : 'actFarmPassport';
  const id = mine ? 'AppFarm30Passport' : 'Farm30Passport';
  test(id + ' 旧最终礼包选项同时作用于两档，新选项可独立保存', () => {
    for (const legacy of [true, false]) {
      assert.equal(mergeOptions(FARM_DEFAULTS, { [prefix + 'Final']: legacy })[prefix + 'MasterFinal'], legacy);
      const saved = mergeOptions(FARM_DEFAULTS, { [prefix + 'Final']: legacy, [prefix + 'MasterFinal']: !legacy });
      assert.equal(saved[prefix + 'MasterFinal'], !legacy);
      assert.equal(saved[prefix + 'Final'], legacy);
    }
  });
  for (const tier of ['Normal','Master','Final','MasterFinal','off']) {
    test(id + ' 页面手动执行 ' + tier, async t => {
      t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
      const calls = [];
      const config = Object.fromEntries(['Normal','Master','Final','MasterFinal'].map(key => [prefix + key, key === tier]));
      const ctx = { qq: id + tier, farm: mergeOptions(FARM_DEFAULTS, config), log() {},
        farmNowSeconds: () => 100, magicPoolRewards: { mobileGiftWindows: { activityminebattlepass: { start: 99, end: 101 } } },
        cgi: { callShark(domain, path, fields) {
          assert.equal(domain, 'nc');
          calls.push([path, fields]);
          return { data: { ecode: 0, v_master: 1, l_old_jy: 6000, l_new_jy: 0, l_draw_normal: 0, l_draw_master: 0 } };
        } },
      };
      const run = await runActivitiesByDomain(ctx, 'farm', { activityId: id, manual: true });
      if (tier === 'off') { assert.deepEqual(calls, []); assert.equal(run.actions, 0); return; }
      const client = mine ? { appid: '353', platform: 14, version: 1 } : {};
      const final = tier.endsWith('Final');
      const act = final ? (tier === 'Final' ? (mine ? 'exd' : '2197004') : (mine ? 'exf' : '2197003')) : (mine ? 'ex' : '2197002');
      assert.deepEqual(calls, [
        [mine ? 'act_ios_passport' : 'query', { act: mine ? 'index' : '2197001', ...client }],
        [mine ? 'act_ios_passport' : 'exchange', { act, ...final ? {} : { id: 1, type: tier === 'Normal' ? 1 : 2 }, ...client }],
      ]);
      assert.equal(run.actions, 1);
    });
  }
}
