import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { SharkActivitySchedule } from '../src/shark/activitySchedule.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { runSharkPlugin } from '../src/shark/engine.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const editions = {
  tomato: ['农•活动[番茄]@0.0.1', 'src/activities'],
  ring: ['活动[戒]@2.7.1', 'src'],
};
const spend = 'AppFarmXiaoFeiXIngZuanLi', rebate = 'AppFarmYueDuChongZhiFanLi', spring = 'FarmSpring';
const jar = 'PastureQiaoGuanZi', farmer = 'PastureQinLaoMuChangZhu', sign = 'PastureQuanEFanLi';
const specs = {
  [spend]: ['activityxfshl', 'app_farm_xfshl'],
  [rebate]: ['activityrechargerebate', 'app_farm_ydczfl'],
  [spring]: ['ActivitySpringFestivalGiftEntranceController', 'farm_spring'],
  [jar]: ['mc_act_qiaoguanzientrance', 'pasture_qiaoguanzi'],
  [farmer]: ['mc_act_qlmcz', 'pasture_qinlaomuchangzhu'],
  [sign]: ['mc_act_quanefanli', 'pasture_quanefanli'],
};
const order = { tomato: [spend, rebate, spring, jar, farmer, sign], ring: [jar, farmer, sign, spring, spend, rebate] };
const now = Date.parse('2030-01-03T21:00:00+08:00') / 1000;
const farm = [
  { entranceController: specs[spend][0], gift1: { zuan: 50 } },
  { entranceController: specs[rebate][0], monthly: [{ num: 50 }, { num: 7000 }] },
];
const catalog = { activityData: {farm, ranch: []}, activityWindows: Object.fromEntries(
  Object.values(specs).map(([key]) => [key, { start: now - 1, end: now + 1 }])) };
const sources = new Map();
for (const [plugin, directory] of Object.values(editions)) {
  for (const id of Object.keys(specs)) {
    const bytes = readFileSync(new URL('../../../_shark/' + plugin + '/' + directory + '/' + id + '.jsc', import.meta.url));
    const source = readFunctions(bytes).rows.find(row => row.name === 'activityLogic').source;
    sources.set(plugin + id, '(' + source + ')()');
  }
}

// The two implementations get separate copies of this account. Both plugin editions
// within a copy see the same ledger. A duplicate request never earns another credit.
function server(scenario) {
  const ledger = new Set(), calls = [];
  let refused = false, step = 0;
  function claim(activity, tier, duplicateCode = -10) {
    const key = activity + '/' + tier;
    if (scenario === '第二版补领' && activity === spring && tier === 1 && !refused) {
      refused = true;
      return { ecode: -33 };
    }
    if (ledger.has(key)) return { ecode: duplicateCode };
    ledger.add(key);
    return { ecode: 0, pkg: [], itemTip: '模拟奖励' };
  }
  function request(channel, path, data) {
    const has = (id, tier) => Number(ledger.has(id + '/' + tier));
    const flags = () => has(rebate, 1) + 2 * has(rebate, 2);
    let reply;
    const act = data.act;
    switch (act) {
      case 'index':
        assert.equal(path, 'act_ios_paygift');
        reply = { ecode: 0, s: 7000, limit: has(spend, 1) }; break;
      case 'get': reply = claim(spend, data.id); break;
      case 'monthcharge_index': reply = { ecode: 0, score: 7000, flag: flags() }; break;
      case 'monthcharge_get': reply = { ...claim(rebate, data.id), flag: flags() }; break;
      case '2293001': reply = { ecode: 0, award1: has(spring, 1), award2: has(spring, 2) }; break;
      case '2293002': reply = claim(spring, data.id); break;
      case '2219001': reply = { ecode: 0, vt2562: Number(!has(jar, 1) || (scenario === '主页滞后' && step === 1)) }; break;
      case '2219002': reply = claim(jar, 1, -102); break;
      case '2191001': reply = { ecode: 0 }; break;
      case '2191003': reply = claim(farmer, 1); break;
      case 'qeflg_signin': reply = claim(sign, 1, -112); break;
      default: assert.fail('意外请求 ' + act);
    }
    calls.push([channel, path, { ...data }, { ...reply }]);
    return reply;
  }
  return { ledger, calls, request, setStep(n) { step = n; } };
}

for (const first of ['tomato','ring']) {
  for (const scenario of ['都领完','各有独立档位','各领独立活动','第二版补领','主页滞后']) {
    test(first + ' 先运行 · ' + scenario, async t => {
      t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
      const reference = server(scenario), local = server(scenario);
      const ctx = { readActivityPlayerClient: () => ({platform:13, version:'06.12'}), qq:t.name, uId:'10001', farmNowSeconds:() => now, magicPoolRewards:catalog,
        cgi:{ callShark:(channel,path,data) => ({ data:local.request(channel,path,data) }) } };
      const sequence = [first, first === 'tomato' ? 'ring' : 'tomato'];
      for (const [step, edition] of sequence.entries()) {
        reference.setStep(step); local.setStep(step);
        const [plugin] = editions[edition], defaults = sharkPluginById(plugin).defaultRule;
        const rule = Object.fromEntries(Object.keys(defaults).map(k => [k,false]));
        rule.enable_activity = true;
        for (const [, key] of Object.values(specs)) rule[key] = true;
        rule.app_farm_ydczfl_7000 = scenario !== '各有独立档位' || step === 1;
        if (scenario === '各领独立活动') {
          rule.app_farm_xfshl = step === 0;
          rule.app_farm_ydczfl = step === 1;
        }
        const ids = order[edition].filter(id => rule[specs[id][1]]);
        const cache = new Map(), expected = [], actual = [];
        const before = [...reference.ledger];
        const offset = reference.calls.length;
        for (const id of ids) {
          const [key] = specs[id];
          const status = await runInNewContext(sources.get(plugin + id), {
            player:{ rule, platform:13, version:'06.12', uid:ctx.uId, uin:ctx.qq },
            activityName:id, activityId:key, activityType:id.startsWith('Pasture') ? 'pasture' : 'farm',
            ErrCode:{ SUCCESSED:'online', FAILED:'error' }, cache, logger:{ log(){}, info(){}, error(){} },
            utils:{ isActivityInPogress:() => true, convertPkgToStr:() => '', getActivityInfo:() => farm.find(r => r.entranceController === key) },
            delayRequest:({url,data}) => reference.request(url.slice(2,4),url.slice(5),data),
          });
          expected.push([id,status]);
        }
        const round = new SharkActivitySchedule(edition);
        const result = await runSharkPlugin(plugin, rule, {runActivities: settings => round.run(settings, () => now, async id => {
          const item = await runSharkActivity(ctx,id,settings,sharkPluginById(plugin).id);
          actual.push([id,item.status === 'claimed' ? 'online' : item.status]);
          return item;
        })});
        assert.deepEqual(actual,expected);
        assert.deepEqual(local.calls,reference.calls);
        assert.deepEqual([...local.ledger],[...reference.ledger]);
        const newlyCredited = [...reference.ledger].filter(k => !before.includes(k));
        assert.equal(result.actions,newlyCredited.length);
        assert.equal(result.ok,!(scenario === '主页滞后' && step === 1));
        if (step === 1) {
          const newCalls = local.calls.slice(offset);
          const writes = newCalls.filter(([, , {act}]) => ['get','monthcharge_get','2293002','2219002','2191003','qeflg_signin'].includes(act));
          const expectedWrites = ['2191003:0:-10','qeflg_signin::-112'];
          if (scenario === '各有独立档位') expectedWrites.push('monthcharge_get:2:0');
          if (scenario === '各领独立活动') expectedWrites.push('monthcharge_get:1:0','monthcharge_get:2:0');
          if (scenario === '第二版补领') expectedWrites.push('2293002:1:0');
          if (scenario === '主页滞后') expectedWrites.push('2219002::-102');
          assert.deepEqual(writes.map(([, , data, reply]) => [data.act,data.id,reply.ecode].join(':')).sort(),expectedWrites.sort());
          const secondAwards = {
            '各有独立档位': [rebate+'/2'],
            '各领独立活动': [rebate+'/1', rebate+'/2'],
            '第二版补领': [spring+'/1'],
          };
          assert.deepEqual(newlyCredited, secondAwards[scenario] ?? []);
        }
      }
      assert.deepEqual(local.ledger,new Set([spend+'/1',rebate+'/1',rebate+'/2',spring+'/1',spring+'/2',jar+'/1',farmer+'/1',sign+'/1']));
    });
  }
}
