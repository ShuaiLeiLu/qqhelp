import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { runInNewContext } from 'node:vm';
import test from 'node:test';
import { SharkActivitySchedule } from '../src/shark/activitySchedule.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { runSharkPlugin } from '../src/shark/engine.ts';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const config = parseMagicPoolRewardConfig(readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8'));
const editions = [['tomato','农•活动[番茄]@0.0.1'], ['ring','活动[戒]@2.7.1']];
const raceActivities = [
  { id: 'AppFarm14QianDao', rule: 'app_farm_fourteenqiandao', read: 'query', write: 'exchange',
    hashes: ['d460e86a90fb6c05ed803b9a1c596020aa0cbb54b9da85a69e5a47f953eaa0a8', '5d4ce84a5480f1100395159e5de9abc2b5a13c0eb4f740e159f633729b32f192'] },
  { id: 'AppFarmJingDing', rule: 'app_farm_jingding', read: 'cgi_ios_mine', write: 'cgi_equip_mine',
    hashes: ['55ec7999d6919c681ee02f142dc95a57cd0d5783ca4c289de744de5d7cfe1cf8', 'f101149af76f75e05cfe74a1a0ddb97add83f025ca91a2b85f6db76bf1e3cf32'] },
];

for (const activity of raceActivities) for (const first of [0, 1]) {
  test(activity.id + ' 两版在首笔写入前都已读到可用状态，先读 ' + editions[first][0], async t => {
    t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
    const now = Date.parse('2030-01-03T16:00:00+08:00') / 1000;
    const window = { start: now - 1, end: now + 3600 };
    const client = { platform: 14, version: '1' };
    const rule = { [activity.rule]: true };
    const signin = activity.id === 'AppFarm14QianDao';

    async function replay(original) {
      const trace = [];
      let applied = 0;
      const read = editions.map(() => Promise.withResolvers());
      const deliver = editions.map(() => Promise.withResolvers());
      async function request(index, path, data) {
        trace.push([index, path, Object.fromEntries(Object.entries(data).map(([k, v]) => [k, String(v)]))]);
        if (path === activity.read) {
          assert.equal(applied, 0);
          const snapshot = signin ? { ecode: 0, day: 1, reward: 0 }
            : { ecode: 0, d_lingqi: 0, equipRep: [{ id: 4, num: 1 }] };
          read[index].resolve();
          await deliver[index].promise;
          return snapshot;
        }
        assert.equal(path, activity.write);
        if (applied) return { ecode: signin ? 4 : -3 };
        applied++;
        return { ecode: 0, pkg: [] };
      }
      async function run(index) {
        const [edition, dir] = editions[index];
        if (original) {
          const subdir = edition === 'tomato' ? 'src/activities' : 'src';
          const bytes = readFileSync(new URL('../../../_shark/' + dir + '/' + subdir + '/' + activity.id + '.jsc', import.meta.url));
          assert.equal(createHash('sha256').update(bytes).digest('hex'), activity.hashes[index]);
          const text = bytes.map(x => x ^ 123).toString();
          const start = text.indexOf('async function activityLogic('), end = text.indexOf('\n}', start);
          assert.ok(start >= 0 && end > start);
          const send = ({ url, data }) => request(index, url.slice(5), data);
          return runInNewContext('(' + text.slice(start, end + 2) + ')()', {
            activityId: activity.id, activityName: activity.id, activityType: 'farm', player: { ...client, rule },
            utils: { isActivityInPogress: () => true, convertPkgToStr: () => '' },
            logger: { log() {} }, ErrCode: { SUCCESSED: 'ok', FAILED: 'error' }, delayRequest: send, request: send,
          });
        }
        const result = await runSharkActivity({ qq: t.name, farmNowSeconds: () => now, readActivityPlayerClient: () => client,
          magicPoolRewards: { fourteenDaySignin: window, mineFurnaceEvent: window },
          cgi: { async callShark(channel, path, data) {
            assert.equal(channel, 'nc');
            return { data: await request(index, path, data) };
          } },
        }, activity.id, rule, dir);
        assert.equal(result.actions, Number(index === first));
        return ['online', 'claimed'].includes(result.status) ? 'ok' : result.status;
      }
      const second = 1 - first;
      const a = run(first);
      await Promise.race([read[first].promise, a.then(() => assert.fail('首包未读主页'))]);
      const b = run(second);
      await Promise.race([read[second].promise, b.then(() => assert.fail('后包未读主页'))]);
      deliver[first].resolve();
      const statusA = await a;
      deliver[second].resolve();
      const statusB = await b;
      return { applied, trace, statuses: [statusA, statusB] };
    }

    const expected = await replay(true);
    assert.equal(expected.applied, 1);
    assert.deepEqual(expected.trace.map(row => row[1]), [activity.read, activity.read, activity.write, activity.write]);
    assert.deepEqual(expected.statuses, ['ok', signin ? 'ok' : 'error']);
    assert.deepEqual(await replay(false), expected);
  });
}
for (const first of [0, 1]) {
  for (const firstCollects of [false, true]) {
    test('晶钻和花灵独立领奖，先执行 ' + editions[first][0] + '，首次采集=' + firstCollects, async t => {
      t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
      const now = Date.parse('2030-01-03T16:00:00+08:00') / 1000;
      const window = { start: now - 1, end: now + 1 };
      const claimed = new Set(), calls = [];
      const ctx = { qq: t.name, farmNowSeconds: () => now, magicPoolRewards: { activityWindows: {
        ActivityJingZuanMiJingEntranceController: window, MC_JingZuanMiJingModule: window,
      } }, cgi: { callShark(channel, path, { act }) {
        assert.equal(channel, 'nc');
        calls.push(act);
        const pool = act.slice(0, 4);
        assert.ok(['2403', '3002'].includes(pool));
        if (path === 'query') {
          assert.equal(act, pool + '001');
          return { data: { ecode: 0, maxReward: 1, alreadyGot: Number(claimed.has(pool)) } };
        }
        assert.equal(path, 'exchange');
        assert.equal(act, pool + '002');
        assert.ok(!claimed.has(pool));
        claimed.add(pool);
        return { data: { ecode: 0, pkg: [] } };
      } } };
      for (const index of [first, 1 - first]) {
        const [edition, dir] = editions[index];
        const defaults = sharkPluginById(dir).defaultRule;
        const rule = Object.fromEntries(Object.keys(defaults).map(key => [key, false]));
        Object.assign(rule, { enable_activity: true, farm_jingzuanmijing: true, farm_hualingmijing: true,
          farm_jingzuanmijing_exchange: index !== first || firstCollects });
        const schedule = new SharkActivitySchedule(edition);
        const result = await runSharkPlugin(dir, rule, { runActivities: options => schedule.run(options, () => now,
          id => runSharkActivity(ctx, id, options, dir)) });
        assert.equal(result.ok, true);
        assert.equal(result.actions, (index === first) === firstCollects ? 2 : 0);
      }
      for (const pool of ['2403', '3002']) {
        assert.equal(calls.filter(act => act === pool + '001').length, 2);
        assert.equal(calls.filter(act => act === pool + '002').length, 1);
      }
    });
  }
}
for (const [first, rejectFirstKey] of [[0, false], [1, false], [0, true], [1, true]]) {
  test('两插件同场读取金鼎和签到状态，先执行 ' + editions[first][0] + (rejectFirstKey ? '，首次耗用失败' : ''), async t => {
    t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
    // 同一模拟账号同时开放两项活动，以实际返回的库存、签到位图驱动第二个入口。
    const now = Date.parse('2030-01-03T16:00:00+08:00') / 1000;
    const window = { start: now - 1, end: now + 7200 };
    let keys = 1, reward = 0, attempts = 0;
    const calls = [];
    const schedules = editions.map(([edition]) => new SharkActivitySchedule(edition));
    let clock = now;
    const ctx = { qq: 'overlap-' + first, farm: {}, farmNowSeconds: () => clock, log() {},
      magicPoolRewards: { ...config, fourteenDaySignin: window, mineFurnaceEvent: window },
      cgi: { callShark(channel, path, data) {
        calls.push([path, data.act]);
        if (path === 'query') return { data: { ecode: 0, reward, day: 1 } };
        if (path === 'exchange') { assert.equal(reward, 0); reward = 1; return { data: { ecode: 0, pkg: [] } }; }
        if (path === 'cgi_ios_mine') return { data: { ecode: 0, d_lingqi: 0, equipRep: [{ id: 4, num: keys }] } };
        assert.equal(path, 'cgi_equip_mine'); assert.equal(keys, 1);
        attempts++;
        if (rejectFirstKey && attempts === 1) return { data: { ecode: -3 } };
        keys--; return { data: { ecode: 0 } };
      } } };
    for (const [step, index] of (rejectFirstKey ? [first, 1-first, first] : [first, 1-first]).entries()) {
      if (step === 2) clock += first === 0 ? 3600 : 300;
      const [, dir] = editions[index];
      const schedule = schedules[index];
      const defaults = sharkPluginById(dir).defaultRule;
      const rule = Object.fromEntries(Object.keys(defaults).map(key => [key, false]));
      Object.assign(rule, { enable_activity: true, app_farm_jingding: true, app_farm_fourteenqiandao: true });
      const result = await runSharkPlugin(dir, rule, { runActivities: options => schedule.run(options, () => clock,
        id => runSharkActivity(ctx, id, options, dir)) });
      assert.equal(result.ok, !(rejectFirstKey && step === 0));
      assert.equal(result.actions, rejectFirstKey ? Number(step < 2) : index === first ? 2 : 0);
    }
    assert.deepEqual({ reward, keys }, { reward: 1, keys: 0 });
    assert.equal(calls.filter(([path]) => path === 'query').length, 2);
    assert.equal(calls.filter(([path]) => path === 'cgi_ios_mine').length, rejectFirstKey ? 3 : 2);
    assert.equal(calls.filter(([path]) => path === 'exchange').length, 1);
    assert.equal(calls.filter(([path]) => path === 'cgi_equip_mine').length, rejectFirstKey ? 2 : 1);
  });
}
