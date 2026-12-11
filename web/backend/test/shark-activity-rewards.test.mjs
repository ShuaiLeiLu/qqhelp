import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { activityRewardControllers } from '../src/shark/activityRewards.ts';

const packages = [
  ['农•活动[番茄]@0.0.1', '/src/activities/'],
  ['活动[戒]@2.7.1', '/src/'],
];
const ok = { ecode: 0 };
const scenes = {
  AppFarmBoJinMine: [{ maxReward: 3, alreadyGot: 1 }, {}, {}],
  AppFarmDaFuWeng: [{ dice: 2 }, { dice: 1, finpos: 5, oldpos: 2, items: [{name:'矿石',num:2}] }, { dice: 0, finpos: 6, oldpos: 5 }],
  AppFarmGoldVeinRank: [{ wshare: 1 }, { pkg: [{ name: '矿石', num: 3 }] }],
  FarmJingZuanMiJing: [{ maxReward: 2, alreadyGot: 1 }, { got: 1, alreadyGot: 2 }],
  FarmLingShi: [{ l_gift: 0 }, { pkg: [{ name: '灵石', num: 2 }] }],
  PastureHuaLingMiJing: [{ maxReward: 1, alreadyGot: 0 }, {}],
  PastureQiaoGuanZi: [{ vt2562: '1' }, { l_times: 200, pkg: [{name:'饲料',num:3}] }],
  PastureQinLaoMuChangZhu: [{}, {}],
  PastureQuanEFanLi: [{}],
  PastureVIPXingYunLi: [{ vt2246: 2 }, { vt2246: 1 }, { vt2246: 0 }],
  PastureYuLinLingZhu: [{ daylimit: 1, limit: 2, viplv: 2 }, { s: '每日饲料' }, { s: '等级饲料' }],
  PastureZhouNianQingDian: [{ l_gift: 0, vt2655: 200 }, {}, {}],
};
const logReferenceActivities = {
  AppFarmDaFuWeng: '矿山大富翁',
  FarmLingShi: '农场喜迎周年',
  FarmJingZuanMiJing: '农场晶池聚韵',
  PastureHuaLingMiJing: '牧场化灵秘境',
  PastureQiaoGuanZi: '牧场敲罐子',
  PastureQinLaoMuChangZhu: '牧场风云录',
  PastureQuanEFanLi: '牧场全额返利购',
  PastureVIPXingYunLi: '牧场VIP幸运礼',
  PastureYuLinLingZhu: '牧场御灵领主',
};
const formatReward = items => (items ?? []).map(item => item.name + 'x' + item.num).join('、');
for (const [plugin, subdir] of packages) {
  for (const [id, stages] of Object.entries(scenes)) {
    const logName = id === 'AppFarmGoldVeinRank'
      ? (plugin === '活动[戒]@2.7.1' ? '矿山黄金矿脉-全服积分礼' : '矿山全服积分礼') : logReferenceActivities[id];
    const raw = readFileSync(new URL('../../../_shark/' + plugin + subdir + id + '.jsc', import.meta.url));
    const decoded = raw.map(byte => byte ^ 123).toString();
    const start = decoded.indexOf('async function activityLogic(');
    assert.ok(start >= 0);
    const entry = '(' + decoded.slice(start, decoded.indexOf('\n}', start) + 2) + ')()';
    const key = entry.match(/!player\.rule\.(\w+)/)[1];
    const controller = activityRewardControllers[id];
    for (const [label, at, fail, collect] of [
      ['开放首秒', 100, -1, true], ['开放末秒', 200, -1, true],
      ['未开放', 99, -1, true], ['过期', 201, -1, true], ['主页失败', 100, 0, true],
      ['动作失败', 100, 1, true], ['不兑换', 100, -1, false],
    ]) {
      test(plugin + ' ' + id + ' ' + label, async t => {
        t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
        const rule = { [key]: true, app_farm_dafuweng_exchange: collect, farm_jingzuanmijing_exchange: collect };
        const cache = new Map();
        const ctx = { cgi: {}, readActivityPlayerClient: () => ({platform:13, version:'03+11'}), qq: t.name, farmNowSeconds: () => at,
          magicPoolRewards: { activityWindows: { [controller]: { start: 100, end: 200 } } } };
        for (let round = 0; round < 2; round++) {
          const expectedLogs = [], localLogs = [];
          function server() {
            const calls = [];
            return { calls, send(channel, path, data, attempts = 1) {
              const n = calls.length;
              calls.push([channel, path, { ...data }, attempts]);
              assert.ok(n < stages.length, id + ' 调用超出回包数');
              return n === fail ? { ecode: -123 } : { ...ok, ...stages[n] };
            } };
          }
          const original = server(), local = server();
          const status = await runInNewContext(entry, { player: { rule, platform: 13, version: '03+11' },
            activityType: 'fixture', activityName: logName ?? id, activityId: controller,
            ErrCode: { SUCCESSED: 'online', NOT_POGRESS: 'inactive', FAILED: 'error' },
            utils: { isActivityInPogress: () => at >= 100 && at <= 200, convertPkgToStr: formatReward },
            logger: { log: line => expectedLogs.push(line), info: line => expectedLogs.push(line) }, cache,
            delayRequest({ url, data, retryCount }) {
              assert.ok(retryCount === undefined || retryCount === 3);
              const [, channel, path] = url.match(/^\{!(\w+)\}(.+)$/);
              // In these twelve modules only the first step reads a home snapshot;
              // qeflg_signin is the exception: its first step already signs in.
              const home = original.calls.length === 0 && id !== 'PastureQuanEFanLi';
              return original.send(channel, path, data, home && retryCount === 3 ? 4 : 1);
            } });
          ctx.cgi.callShark = (...args) => ({ data: local.send(...args) });
          ctx.log = (_,line) => localLogs.push(line);
          const run = await runSharkActivity(ctx, id, rule, plugin);
          assert.deepEqual(local.calls, original.calls);
          assert.equal(run.status === 'claimed' ? 'online' : run.status, status ?? 'online');
          if (logName) assert.deepEqual(localLogs, expectedLogs);
        }
      });
    }
    if (id === 'PastureVIPXingYunLi') {
      test(plugin + ' 幸运礼成功但省略余券，当轮结束且不进失败队列', async t => {
        t.mock.method(globalThis,'setTimeout',fn => queueMicrotask(fn));
        const rule = {[key]:true};
        function server() {
          const acts = [];
          return {acts,send(data) {
            acts.push(data.act);
            assert.ok(acts.length <= 2);
            return data.act === '2168001' ? {...ok,vt2246:2} : {...ok,pkg:[{name:'饲料',num:1}]};
          }};
        }
        const reference = server(), local = server();
        const status = await runInNewContext(entry, {
          player:{rule}, activityType:'pasture', activityId:controller, activityName:'牧场VIP幸运礼',
          ErrCode:{SUCCESSED:'online'}, utils:{isActivityInPogress:()=>true,convertPkgToStr:formatReward},
          logger:{log(){}}, delayRequest:({data})=>reference.send(data),
        });
        const result = await runSharkActivity({
          qq:t.name,cgi:{callShark:(_ch,_path,data)=>({data:local.send(data)})}, farmNowSeconds:()=>100,
          magicPoolRewards:{activityWindows:{[controller]:{start:100,end:200}}},
        },id,rule,plugin);
        assert.deepEqual(local.acts,reference.acts);
        assert.deepEqual(local.acts,['2168001','2168002']);
        assert.equal(status,'online');
        assert.equal(result.status,'claimed');
        assert.equal(result.actions,1);
      });
    }
  }
}
