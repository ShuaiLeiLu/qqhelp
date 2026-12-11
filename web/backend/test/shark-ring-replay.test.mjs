import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import JSON5 from 'json5';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { SharkActivitySchedule } from '../src/shark/activitySchedule.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { ringRoster, RING_PLUGIN } from '../src/shark/ringRoster.ts';
import { ringControls, ringVersions } from '../../frontend/src/data/ringActivityControls.ts';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { ringRequest } from '../src/shark/ringRequest.ts';

const pkg = new URL('../../../_shark/' + RING_PLUGIN + '/', import.meta.url);
const plugin = sharkPluginById(RING_PLUGIN);
const mana = 'FarmMoFaChi', stars = 'Farm30XingJuBianLiang', dusk = 'FarmMuGuang', parts = 'FarmPartConversion';
const hashes = { [mana]: '72f6326a0e81482c28e4591f098f406a8cb49baec394b113d77fca9475354e84',
  [dusk]: 'dba09c747364b51e30d54a5009049ebd8e5343b56273a91718525b5737735fe3',
  [parts]: 'b0e413af18b84048950eaf8a2a9e4cae678c2eabf55d3c8658e43b845f07cdb2',
  [stars]: '9b24e4ad517decc5c0f99dfd6351d1b5670eab737e9ee2e92cae531169592c8e' };
function decoded(path, hash) {
  const bytes = readFileSync(new URL(path, pkg));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
  return bytes.map(x => x ^ 123).toString();
}
function body(text, name) {
  const i = text.indexOf('async function ' + name + '(');
  assert.ok(i >= 0, name);
  return text.slice(i, text.indexOf('\n}', i) + 2);
}
const at = value => Date.parse('2030-01-03T' + value + '+08:00') / 1000;
const window = { start: at('00:00:00'), end: at('23:59:59') };
const info = { left_item: [{ id: 6, index: '1', num: 10, jifen: 50, tips: '铜镐' }, { id: 8, index: 2, num: 2, jifen: 50, tips: '铁镐' }], right_item: [{ limit: 3, jifen: 50, tips: '生命瓶' }],
  reward: [{ num: 2 }], shopitems: 'a_b_c_2_25_一档' };
const catalog = { muguang: window, partConversion: { ...window, left: info.left_item, right: info.right_item },
  xingju: { ...window, cumulative: [2], shop: [{ id: 1, limit: 2, price: 25, name: '一档' }] } };
const manaRule = { farm_mofachi: true };
const skyRule = { farm_xingjubianliang: true, farm_xingjubianliang_exchange: true };
const partRule = { app_farm_partConversion: ['0'], app_farm_partConversionExchange: ['0'] };
const duskRule = { farm_muguang: true, farm_muguang_exchange: true };
const tasks = { ecode: 0, mission_complete_times_list: [1], mission_ex_times_list: [0], sub_mission_complete_times: [10], score: 2, score_ex_flag: 0 };
const sky = { ecode: 0, tool: 2, tool1: 500, total: 99, score: 50, b1: 0, b2: 0, s1: 0, totallimit: 0 };
const task = { ecode: 0, taskList: [{ taskid: 5, flag: 0 }, { taskid: 6, flag: 1 }] };
const ok = { ecode: 0, s: '奖励', pkg: [] }, fail = { ecode: -1 };
const skyCalls = [{ ...ok, b1: 1 }, { ...ok, tool: 1, score: 50 }, { ...ok, tool: 0, score: 50 }];
const cases = [
  ['工具开放前一秒零请求', parts, partRule, [], '09:59:59', { opens: '10:00:00' }],
  ['工具开放首秒主页拒绝进入失败队列', parts, partRule, [fail], '10:00:00', { opens: '10:00:00' }],
  ['工具闭场末秒仍可查询，已满额则结束', parts, partRule, [{ ecode: 0, ex1: 3 }], '20:00:00', { closes: '20:00:00' }],
  ['工具闭场后一秒零请求', parts, partRule, [], '20:00:01', { closes: '20:00:00' }],
  ['工具窗口开放但配置缺失，查完主页后返回失败', parts, partRule, [ok], '12:00:00', { noInfo: true }],
  ['工具原始配置允许零兑换上限', parts, partRule, [{ ecode: 0, ex1: 0 }], '12:00:00', { rawLimit: 0 }],
  ['工具原始配置与次数同为字符串时按原包比较', parts, partRule, [{ ecode: 0, ex1: '2', score: 150 }], '12:00:00', { rawLimit: '12' }],
  ['工具业务拒绝后在同一轮按原数量再次兑换', parts, partRule,
    [{ ecode: 0, score: 150, ex1: 0 }, fail, { ...ok, score: 0, ex1: 3 }]],
  ['工具回包积分变化而次数不变，用新余额计算下一次兑换', parts, partRule,
    [{ ecode: 0, score: 150, ex1: 0 }, { ...ok, score: 50, ex1: 0 }, { ...ok, score: 0, ex1: 1 }]],
  ['工具首次兑换只确认部分数量，按剩余额度继续', parts, partRule,
    [{ ecode: 0, score: 150, ex1: 0 }, { ...ok, score: 100, ex1: 1 }, { ...ok, score: 0, ex1: 3 }]],
  ['魔法池字符串任务档位保留原请求 ID', mana, manaRule,
    [{ ...tasks, mission_complete_times_list: ['1'] }, ok]],
  ['魔法池两个字符串按原包次序比较', mana, manaRule,
    [{ ...tasks, mission_complete_times_list: ['2'], mission_ex_times_list: ['10'] }, ok]],
  ['魔法池字符串子进度和门槛比较', mana, manaRule,
    [{ ...tasks, sub_mission_complete_times: ['10'] }, ok]],
  ['工具转换次数有字尾时使用已读整数', parts, { ...partRule, app_farm_partConversionExchange: ['0:1次'] },
    [{ ecode: 0, score: 0, item6: 30, ex1: 0 }, { ...ok, score: 50, item6: 0 }, { ...ok, score: 0, ex1: 1 }]],
  ['工具无效次数跳过该材料', parts, { ...partRule, app_farm_partConversionExchange: ['0:无'] },
    [{ ecode: 0, score: 0, item6: 30, ex1: 0 }]],
  ['工具转换被拒后尝试下一种材料', parts, { ...partRule, app_farm_partConversionExchange: ['0:1', '1'] },
    [{ ecode: 0, score: 0, item6: 30, item8: 12, ex1: 0 }, fail, { ...ok, score: 150, item8: 6 }, { ...ok, score: 0, ex1: 3 }]],
  ['工具两种材料均沿用原始缺口，确认批量兑换后保留剩余积分', parts,
    { ...partRule, app_farm_partConversionExchange: ['0:1', '1'] },
    [{ ecode: 0, score: 0, item6: 30, item8: 12, ex1: 0 }, { ...ok, score: 50, item6: 20 },
      { ...ok, score: 200, item8: 6 }, { ...ok, score: 50, ex1: 3 }]],
  ['工具批量取消后再全选，两栏为真时仍读取主页', parts,
    { app_farm_partConversion: true, app_farm_partConversionExchange: true }, [{ ecode: 0 }]],
  ['工具旧奖励配置无长度时仍读取主页但不进入兑换', parts,
    { app_farm_partConversion: {}, app_farm_partConversionExchange: ['0'] }, [{ ecode: 0 }]],
  ['魔法池空任务表仍处理阶段，附属列表未下发', mana, manaRule,
    [{ ecode: 0, mission_complete_times_list: [], score: 8, score_ex_flag: 1 }, ok]],
  ['魔法池无待领任务时不读取子任务进度', mana, manaRule,
    [{ ecode: 0, mission_complete_times_list: [1], mission_ex_times_list: [1], score: 0 }]],
  ['魔法池任务字符串零返回失败且不计成功动作', mana, manaRule, [tasks, { ecode: '0' }]],
  ['魔法池阶段成功以数值零为准，已领文案仅在任务分支生效', mana, manaRule,
    [{ ...tasks, mission_complete_times_list: [], score: 4 }, { ...ok, direction: '已经领取过了' }]],
  ['魔法池第二组任务索引与子任务阈值恰好达标', mana, manaRule,
    [{ ...tasks, mission_complete_times_list: [0, 1], mission_ex_times_list: [0, 0], sub_mission_complete_times: [0, 3] }, ok, ok, ok]],
  ['暮光首日白天也领取免费礼，第二遍重新读取任务状态', dusk, duskRule,
    [{ ...task, l_gift: '0' }, { ...task, taskList: [{ flag: '0', taskid: 7, value: 0 }] },
      { ecode: '0' }, { ecode: '0', limit1: '0' }, { ecode: '0' }], '09:00:00', { daysLeft: 2 }],
  ['暮光同遍单个任务失败仍处理下项，已购商城零写入', dusk, duskRule,
    [{ ...task, taskList: [{ flag: 0, taskid: 4 }, { flag: 0, taskid: 8 }] }, fail, ok,
      { ...task, taskList: [] }, { ecode: 0, limit1: 1 }]],
  ['暮光商城查询拒绝不发免费礼', dusk, duskRule, [{ ...task, l_gift: 1 }, { ...task, l_gift: 1 }, fail]],
  ['暮光开放前一秒零请求', dusk, duskRule, [], '09:59:59', { opens: '10:00:00' }],
  ['暮光开放首秒开始执行', dusk, { farm_muguang: true }, [task, ok, task, ok], '10:00:00', { opens: '10:00:00' }],
  ['星聚非末日20点保留积分', stars, skyRule, [{ ...sky, b1: 1, tool: 0 }], '20:00:00', { daysLeft: 1 }],
  ['星聚结束后一秒零请求', stars, skyRule, [], '20:00:00', { closes: '19:59:59' }],
  ['星聚末日积分充足但兑换次数达上限', stars, skyRule, [{ ...sky, b1: 1, tool: 0, s1: 2 }]],
  ['星聚免费包失败后不继续单抽和兑换', stars, skyRule, [sky, fail]],
  ['星聚积分兑换先成功再失败保留首笔', stars, skyRule,
    [{ ...sky, b1: 1, tool: 0 }, { ...ok, s1: 1, score: 25 }, fail]],
  ['三阶段连续领取及积分跨档', mana, manaRule, [tasks, { ...ok,pkg:[{name:'茶',num:2},{id:501,num:1}] }, ok, ok, { ...ok,pkg:[{name:'花糕',num:3}] }]],
  ['同一已领取错误重复三次', mana, manaRule, [tasks, { ecode: -10 }, { ...fail, direction: '已经领取过了' }, { ecode: -10 }]],
  ['首个普通错误停止', mana, manaRule, [tasks, fail]],
  ['阶段奖励按位跳过', mana, manaRule, [{ ...tasks, score: 12, score_ex_flag: 5, mission_complete_times_list: [] }, ok]],
  ['阶段写入失败', mana, manaRule, [{ ...tasks, score: 12, mission_complete_times_list: [] }, fail]],
  ['暮光两次查询且单个任务失败继续', dusk, duskRule, [task, fail, task, ok, { ecode: 0, limit1: 0 }, ok]],
  ['暮光已领跳过商城', dusk, { farm_muguang: true }, [{ ...task, l_gift: 1 }, { ...task, l_gift: 1 }]],
  ['暮光二次主页失败停止', dusk, duskRule, [task, ok, fail]],
  ['暮光成功日志保留任务号末两位和奖励顺序', dusk, duskRule, [
    {ecode:0,taskList:[{flag:0,taskid:'00307'},{flag:0,taskid:9}]},fail,
    {ecode:0,pkg:[{name:'茶',num:2},{id:501,num:1}]},
    {ecode:0,taskList:[{flag:0,taskid:307}]},ok,{ecode:0,limit1:0},{ecode:'0',pkg:[{name:'花糕',num:3}]}]],
  ['暮光空任务数组再查一次并继续检查商城', dusk, duskRule,
    [{ ecode:0,taskList:[] },{ ecode:0,taskList:[] },{ ecode:0,limit1:1 }]],
  ['暮光免费领取失败', dusk, duskRule, [{ ...task, l_gift: 1 }, { ...task, l_gift: 1 }, { ecode: 0, limit1: 0 }, fail]],
  ['工具按缺口转换批量兑换', parts, partRule, [{ ecode: 0, score: 50, item6: 40, ex1: 0 },
    { ...ok, score: 150, item6: 20 }, { ...ok, score: 0, ex1: 3 }]],
  ['工具只有转换选择时仅查询', parts, { app_farm_partConversionExchange: ['0'] }, [{ ecode: 0 }]],
  ['工具未选跳过主页', parts, {}, []],
  ['工具无效奖励跳过，材料拒绝后报告原因和不足', parts, { ...partRule, app_farm_partConversion:['9','0'] },
    [{ecode:0,score:0,ex1:0,item6:30},{ecode:-1,direction:'材料余额不足'}]],
  ['工具有限次数及剩余不足', parts, { ...partRule, app_farm_partConversionExchange: ['0:1'] },
    [{ ecode: 0, score: 0, item6: 10, ex1: 0 }, { ...ok, score: 50, item6: 0 }, { ...ok, score: 0, ex1: 1 }]],
  ['星聚晚场依次单抽并兑换两次', stars, skyRule, [sky, ...skyCalls, { ...ok, s1: 1, score: 25 }, { ...ok, s1: 2, score: 0 }]],
  ['星聚19点59分59秒仅单抽', stars, skyRule, [sky, ...skyCalls], '19:59:59'],
  ['星聚独立开启500气韵抵扣', stars, { ...skyRule, farm_xingjubianliang_exchange_500: true },
    [{ ...sky, b1: 1, tool: 0, score: 0 }, { ...ok, b2: 1 }]],
  ['星聚普通抽取失败', stars, skyRule, [sky, skyCalls[0], fail]],
  ['星聚499气韵时提交抵扣，以业务拒绝结束', stars, { ...skyRule, farm_xingjubianliang_exchange_500:true },
    [{ ...sky, b1:1, tool1:499, tool:0, score:0 }, fail]],
  ['星聚抽取上限后按余票领累计', stars, { farm_xingjubianliang: true },
    [{ ...sky, b1: 1, tool: 102 }, ...Array.from({ length: 100 }, (_, i) => ({ ...ok, score: 50, tool: 101 - i })), ok]],
];
for (const [label, id, rule, replies, time = '20:00:00', timing = {}] of cases) test(label, async t => {
  t.mock.method(globalThis, 'setTimeout', callback => queueMicrotask(callback));
  const raw = decoded('src/' + id + '.jsc', hashes[id]);
  const names = id === parts ? ['echangeItem', 'changeScore', 'convertScoreByNeed', 'activityLogic'] : ['activityLogic'];
  const source = names.map(n => body(raw, n)).join('\n') + '\nactivityLogic()';
  const traces = [[], []];
  const receive = (trace, path, data) => {
    const index = trace.length;
    assert.ok(index < replies.length, '多余请求 ' + JSON.stringify(data));
    trace.push([path, { ...data }]);
    return structuredClone(replies[index]);
  };
  const start = at(timing.opens ?? '00:00:00');
  const end = at(timing.closes ?? '23:59:59') + (timing.daysLeft ?? 0) * 86400;
  const controller = 'ActivityPartConversionEntranceController';
  const config = timing.noInfo ? undefined : timing.rawLimit !== undefined ? { ...info, right_item: [{ limit: timing.rawLimit, jifen: 50 }] } : info;
  const rewards = { ...catalog, muguang: { start, end }, xingju: { ...catalog.xingju, start, end },
    activityWindows: { [controller]: { start, end } },
    partConversion: timing.noInfo || timing.rawLimit === 0 ? undefined : { ...catalog.partConversion, start, end },
    activityData: { farm: config ? [{ entranceController: controller, ...config }] : [], ranch: [] } };
  let loggedRewards = 0;
  const expectedLogs=[],actualLogs=[];
  const activityName=ringRoster.find(row=>row.module===id).name;
  const original = await runInNewContext(source, { activityId: id, activityName, activityType: 'farm', activityData: {},
    player: { rule, platform: 13, version: 'ring 2.7' }, utils: { isActivityInPogress: () => at(time) >= start && at(time) <= end, getActivityInfo: () => config,
      isActivityLastDay: () => !timing.daysLeft, convertPkgToStr: pkg => (pkg ?? []).map(p=>(p.name ?? p.id)+'x'+p.num).join('、') }, logger: { log(message) {
        if(id!==stars) expectedLogs.push(message);
        if (id !== parts || message.includes('积分成功') || message.includes('成功,获得')) loggedRewards++;
      } }, isExchangeTime: () => time >= '20:00:00',
    ErrCode: { SUCCESSED: 'ok', FAILED: 'error', NOT_POGRESS: 'inactive' }, delayRequest({ url, data, retryCount }) {
      const read = ['2245001', '2404001', '2406001', 'ckdhb_exindex', 'ncslqy_index'].includes(data.act);
      assert.equal(retryCount, read ? 3 : undefined);
      return receive(traces[0], url, data);
    } });
  const result = await runSharkActivity({ qq: 'fixture', readActivityPlayerClient: () => ({platform:13, version:'ring 2.7'}), magicPoolRewards: rewards, farm: {}, log(channel,message) {if(id!==stars){assert.equal(channel,'farm');actualLogs.push(message);}},
    farmNowSeconds: () => at(time), cgi: { callShark(channel, path, fields) {
      return { ok: true, data: receive(traces[1], '{!' + channel + '}' + path, fields) };
    } } }, id, rule, plugin.id);
  assert.equal(['claimed', 'online'].includes(result.status) ? 'ok' : result.status, original);
  assert.equal(result.actions, loggedRewards);
  assert.equal(traces[0].length, replies.length);
  assert.deepEqual(traces[1], traces[0]);
  if(id!==stars) assert.deepEqual(actualLogs,expectedLogs);
});

test('工具转换需要补积分时保留原包的旧材料选项异常，零材料写入', async t => {
  t.mock.method(globalThis, 'setTimeout', callback => queueMicrotask(callback));
  const raw = decoded('src/' + parts + '.jsc', hashes[parts]);
  const source = ['echangeItem','changeScore','convertScoreByNeed','activityLogic'].map(name => body(raw,name)).join('\n') + '\nactivityLogic()';
  const home = {ecode:0,score:0,item6:40,ex1:0};
  for (const materials of [true,[null,'0']]) {
    const rule = {...partRule,app_farm_partConversionExchange:materials};
    const expected = [], actual = [];
    await assert.rejects(runInNewContext(source, {player:{rule},activityName:parts,activityType:'farm',activityId:parts,
      utils:{isActivityInPogress:()=>true,getActivityInfo:()=>info},logger:{log(){}},
      delayRequest({data}) { expected.push(data.act); return {...home}; },
    }), {name:'TypeError'});
    await assert.rejects(runSharkActivity({qq:'fixture',farmNowSeconds:()=>at('20:00:00'),magicPoolRewards:catalog,
      cgi:{callShark(_channel,_path,fields){actual.push(fields.act);return {ok:true,data:{...home}};}},
    }, parts,rule,plugin.id), {name:'TypeError'});
    assert.deepEqual(expected,['ckdhb_exindex']);
    assert.deepEqual(actual,expected);
  }
});

test('暮光成功主页缺少可迭代任务列表时走原入口异常分支', async () => {
  const source=body(decoded('src/'+dusk+'.jsc',hashes[dusk]),'activityLogic')+'\nactivityLogic()';
  for(const home of [{ecode:0},{ecode:0,taskList:null},{ecode:0,taskList:{}},{ecode:0,l_gift:1,taskList:[null]}]){
    const expected=[],actual=[];
    await assert.rejects(runInNewContext(source,{player:{rule:duskRule},activityType:'farm',activityId:dusk,
      activityName:dusk,utils:{isActivityInPogress:()=>true},delayRequest:({data})=>{expected.push(data.act);return home;}}),
      {name:'TypeError'});
    await assert.rejects(runSharkActivity({qq:'fixture',farmNowSeconds:()=>at('20:00:00'),magicPoolRewards:catalog,
      cgi:{callShark(_channel,_path,fields){actual.push(fields.act);return {ok:true,data:home};}}},
      dusk,duskRule,plugin.id),{name:'TypeError'});
    assert.deepEqual(expected,['2404001']);
    assert.deepEqual(actual,expected);
  }
});

test('晚场部分领取后五分钟只重跑失败活动，以新首页决定下一笔领取', async t => {
  t.mock.method(globalThis, 'setTimeout', callback => queueMicrotask(callback));
  const main = decoded('main.jsc', '6122032f1119c0c40dd249707e60359fca536c1a89b99a4a298bee85ac62a800');
  const ids = [stars, dusk, mana];
  const rule = { ...skyRule, ...duskRule, ...manaRule, earlyWarningTips: true };
  const start = at('20:00:00');
  function fixture() {
    let seconds = start;
    const calls = [];
    const replies = new Map([
      [stars, [{ ...sky, b1: 1, tool: 0 }, { ...ok, s1: 1, score: 25 }, fail,
        { ...sky, b1: 1, tool: 0, s1: 1, score: 25 }, { ...ok, s1: 2, score: 0 }]],
      [dusk, [task, fail, { ...task, l_gift: 1 }, { ...ok, limit1: 1 }]],
      [mana, [{ ...tasks, score: 3, sub_mission_complete_times: [1] }, ok, fail,
        { ...tasks, score: 4, mission_ex_times_list: [1] }, ok]],
    ]);
    return { calls, replies, clock: () => seconds, advance: n => { seconds += n; },
      send(id, path, fields) {
        const queue = replies.get(id);
        assert.ok(queue.length, '多余请求 ' + id);
        calls.push([seconds - start, id, path, { ...fields }]);
        return structuredClone(queue.shift());
      } };
  }
  const expected = fixture(), actual = fixture();
  const activities = ids.map(id => ({
    activityName: id, activityLogic: runInNewContext('(' + body(decoded('src/' + id + '.jsc', hashes[id]), 'activityLogic') + ')', {
      activityName: id, activityId: id, activityType: 'farm', player: { rule, platform: 13, version: 'ring 2.7' },
      ErrCode: { SUCCESSED: 'online', FAILED: 'error' }, isExchangeTime: () => true, logger: { log() {} },
      utils: { isActivityInPogress: () => true, isActivityLastDay: () => true, getActivityInfo: () => info, convertPkgToStr: () => '' },
      delayRequest: ({ url, data }) => expected.send(id, url, data),
    }),
  }));
  const pauses = [], warnings = [];
  const source = body(main, 'executeActivity') + '\n' + body(main, 'executeActivityUntilNotFailed') + '\nexecuteActivityUntilNotFailed()';
  await runInNewContext(source, { allActivitys: activities, activityExecuteResult: new Map(), player: { rule },
    isExchangeTime: () => true, logger: { log() {} }, ErrCode: { FAILED: 'error' },
    warning: { enabled: () => warnings.at(-1) ?? false, start: () => warnings.push(true), stop: () => warnings.push(false) },
    delay(seconds) { assert.equal(pauses.length, 0); pauses.push(seconds); expected.advance(seconds); } });
  assert.deepEqual(pauses, [300]);
  const schedule = new SharkActivitySchedule('ring', 'ring-owner');
  const run = () => schedule.run(rule, actual.clock, id => runSharkActivity({
    qq: 'retry-fixture', readActivityPlayerClient: () => ({platform:13, version:'ring 2.7'}), farm: {}, log() {}, magicPoolRewards: catalog, farmNowSeconds: actual.clock,
    cgi: { callShark(channel, path, fields) {
      return { ok: true, data: actual.send(id, '{!' + channel + '}' + path, fields) };
    } },
  }, id, rule, plugin.id));
  const first = await run();
  assert.deepEqual([first.ok, first.actions, schedule.getShowData().warning], [false, 2, warnings[0]]);
  actual.advance(299);
  assert.equal((await run()).ran, false);
  actual.advance(1);
  const retry = await run();
  assert.deepEqual([retry.ok, retry.actions, schedule.getShowData().warning], [true, 2, warnings[1]]);
  assert.deepEqual(actual.calls, expected.calls);
  assert.ok([...actual.replies.values(), ...expected.replies.values()].every(q => !q.length));
});

test('原包清单、192 个可编辑绑定和 42 个版本记录', () => {
  const manifest = JSON5.parse(readFileSync(new URL('shark.json5', pkg), 'utf8'));
  assert.deepEqual(manifest['default-rule'], plugin.defaultRule);
  const vue = readFileSync(new URL('rule.vue', pkg), 'utf8').replace(/<!--[\s\S]*?-->/g, '');
  assert.deepEqual(ringControls.map(c => c.path), [...vue.matchAll(/v-model="shark.rule\.([^"]+)"/g)].map(m => m[1]));
  const bindings = [...vue.matchAll(/<el-[^<>]*?v-model="shark.rule\.[^"]+"[^<>]*>/g)].map(m => m[0]);
  assert.deepEqual(ringControls.map(c => c.gate), bindings.map(tag => tag.match(/:disabled="!shark.rule\.([^"]+)"/)?.[1]));
  assert.deepEqual(ringVersions, JSON5.parse(vue.match(/const versionLogs = ref\(([\s\S]*?)\);/)[1]));
  const donation = vue.slice(vue.indexOf('<el-tab-pane label="赞赏"')).match(/data:image\/png;base64,([\w+/=]+)/)[1];
  assert.deepEqual(readFileSync(new URL('../../frontend/public/shark-ring-support.png', import.meta.url)), Buffer.from(donation, 'base64'));
  const main = readFileSync(new URL('main.jsc', pkg));
  const parsed = readFunctions(main);
  const offset = parsed.rows.find(row => row.moduleRoot).offset;
  const code = main.map(byte => byte ^ 123).subarray(offset);
  const registered = [];
  for (let pc = 28; pc < 28 + 108 * 15; pc += 15) {
    assert.equal(code[pc], 0x65);
    assert.deepEqual([...code.subarray(pc + 3, pc + 7)], [0x24, 1, 0, 0x0e]);
    registered.push(parsed.imports[code.readUInt16LE(pc + 1)].dependency.slice(6, -3));
  }
  assert.deepEqual(ringRoster.map(r => r.module), registered);
  const rows = readFileSync(new URL('../../../docs/SHARK_ACTIVITY_FUNCTIONS.md', import.meta.url), 'utf8').split(/\r?\n/);
  const expected = rows.flatMap(line => {
    const id = line.match(/^\|[^|]+（`(\w+)`）\|/)?.[1];
    const rank = Number.parseInt(line.split('|').at(-2)?.split(' / ')[1]);
    return id && rank ? [{ rank, id }] : [];
  }).sort((a, b) => a.rank - b.rank);
  assert.equal(expected.length, 108);
  assert.deepEqual(ringRoster.map(r => r.module), expected.map(r => r.id));
});

test('原包五分钟失败子集、预警启停与晚间重载', async t => {
  const main = decoded('main.jsc', '6122032f1119c0c40dd249707e60359fca536c1a89b99a4a298bee85ac62a800');
  const rule = { earlyWarningTips: true, farm_zhoukouling: true, farm_mofachi: true };
  const ids = ['Farm30ZhouKouLing', mana];
  const expected = [], actual = [], warnings = [];
  let on = false, originalAttempts = 0;
  const activities = ids.map(id => ({ activityName: id, async activityLogic() {
    expected.push(id); return id === mana && originalAttempts++ === 0 ? 'error' : 'ok';
  } }));
  await runInNewContext(body(main, 'executeActivity') + '\n' + body(main, 'executeActivityUntilNotFailed')
    + '\nexecuteActivityUntilNotFailed()', { isExchangeTime: () => true, allActivitys: activities, logger: { log() {} },
    warning: { enabled: () => on, start: () => { on = true; warnings.push(true); }, stop: () => { on = false; warnings.push(false); } },
    player: { rule }, ErrCode: { FAILED: 'error' }, activityExecuteResult: new Map(), delay: seconds => assert.equal(seconds, 300) });
  const schedule = new SharkActivitySchedule('ring', 'ring-owner');
  let now = at('20:00:00'), attempts = 0;
  let wallMs = now * 1000;
  t.mock.method(Date, 'now', () => wallMs);
  const run = () => schedule.run(rule, () => now, async id => {
    actual.push(id);
    return { status: id === mana && attempts++ === 0 ? 'error' : 'online', actions: 0 };
  });
  const signals = [];
  await run(); signals.push(schedule.getShowData().warning);
  now += 299; assert.equal((await run()).ran, false);
  now++; await run(); signals.push(schedule.getShowData().warning);
  assert.deepEqual(actual, expected);
  assert.deepEqual(signals, warnings);
  wallMs = at('20:00:00') * 1000 + 23208153 - 1;
  now = Math.floor(wallMs / 1000);
  assert.equal((await run()).ran, false);
  wallMs++; await run(); assert.deepEqual(actual.slice(expected.length), ids);
});

test('授权失效、冷却及兑换缺少资源回执时停止本轮', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  for (const stop of [{ authExpired: true }, { freqCooldownUntil: 10 }]) {
    let count = 0;
    const ctx = { cgi: { callShark: () => ++count === 1 ? { data: tasks } : stop } };
    const r = await runSharkActivity(ctx, mana, manaRule, plugin.id);
    assert.ok(r.authExpired || r.cooldown); assert.equal(count, 2); assert.equal(r.actions, 0);
  }
  for (const [writes, actions, cooldown] of [
    [[{ data: ok }], 1, false],
    [[{ data: { ecode: -10000 } }], 0, false],
    [[{ data: null }], 0, false],
    [[{ data: fail }, { data: fail }, { freqCooldownUntil: 10 }], 0, true],
  ]) {
    const replies = [{ data: { ecode: 0, score: 150, ex1: 0 } }, ...writes];
    const ctx = { magicPoolRewards: catalog, farmNowSeconds: () => at('12:00:00'),
      cgi: { callShark() { assert.ok(replies.length, '意外重发'); return replies.shift(); } } };
    const r = await runSharkActivity(ctx, parts, partRule, plugin.id);
    assert.deepEqual([r.status, r.actions, r.cooldown, replies.length], ['error', actions, cooldown, 0]);
  }
});

test('108 项默认规则逐项对照原入口与 getShowData', async () => {
  const schedule = new SharkActivitySchedule('ring');
  const rule = plugin.defaultRule;
  const main = readFunctions(readFileSync(new URL('main.jsc', pkg))).rows;
  const show = main.find(r => r.source.includes('const activityDatas = []')).source;
  const allActivitys = ringRoster.map(({module}) => {
    const {rows, atoms, firstAtom} = readFunctions(readFileSync(new URL('src/' + module + '.jsc', pkg)));
    const code = Buffer.from(rows.find(r => r.moduleRoot).code);
    const assignments = [];
    for (let pc = 0; pc < code.length - 3; pc++) {
      if (code[pc] === 4 && code[pc + 5] === 0x5f) assignments.push(atoms[code.readUInt32LE(pc + 1) - firstAtom]);
      if (code[pc] === 0xc0 && code[pc + 1] === 0x5f) assignments.push('');
    }
    return { module, activityName: assignments[0], activityId: assignments[2] };
  });
  const activityExecuteResult = new Map(), errCodeTxts = { disabled: '开关未开启', ok: '执行完毕' };
  const original = runInNewContext('(' + show + ')', { allActivitys, activityExecuteResult, errCodeTxts });
  const equal = async () => assert.equal(JSON.stringify(schedule.getShowData().activityDatas), JSON.stringify((await original()).activityDatas));
  await equal();
  for (const activity of allActivitys) {
    const source = readFunctions(readFileSync(new URL('src/' + activity.module + '.jsc', pkg))).rows.find(r => r.name === 'activityLogic').source;
    const status = await runInNewContext('(' + source + ')()', { player: { rule }, activityName: activity.activityName,
      logger: { log() {} }, ErrCode: { NOT_ENABLE: 'disabled', SUCCESSED: 'ok' } });
    activityExecuteResult.set(activity, status);
  }
  await schedule.run(rule, () => at('20:00:00'), async id => assert.fail(id));
  await equal();
});

test('戒版 retryCount=3 读请求包含首发共四次，写入只提交一次', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  for (const read of [true, false]) {
    const attempts = [];
    const reply = await ringRequest({ cgi: { callShark(_channel, _path, _fields, limit) {
      attempts.push(limit);
      return { authExpired: true };
    } } }, read ? 'query' : 'exchange', {}, read);
    assert.deepEqual(attempts, [read ? 4 : 1]);
    assert.equal(reply.authExpired, true);
  }
});

test('普通只读查询与 6.2.7 宿主回放使用相同的超时序列，第四次成功或耗尽', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const { CgiClient } = await import('../src/qq/cgi.ts');
  for (const codes of [[0], [-10000, 0], [-10000, -10000, -10000, 0], Array(4).fill(-10000)]) {
    const sent = [];
    const cgi = new CgiClient({
      qq: '700', uId: '701', gtk: () => 0, now: () => at('20:00:00') * 1000,
      async fetch(url, init) {
        const params = new URLSearchParams(init.body);
        sent.push([new URL(url).pathname.split('/').at(-1), params.get('act')]);
        return Response.json({ ecode: codes[sent.length - 1], mission_complete_times_list: [], score: 0 });
      },
    });
    const result = await runSharkActivity({ cgi }, mana, manaRule, plugin.id);
    assert.deepEqual(sent, codes.map(() => ['query', '2245001']));
    assert.equal(result.status, codes.at(-1) === 0 ? 'online' : 'error');
    assert.equal(result.actions, 0);
  }
});

test('已有部分成功后遇到授权或频控，仅从中断处恢复', async () => {
  const rule = { farm_zhoukouling: true, farm_muguang: true, farm_mofachi: true };
  const schedule = new SharkActivitySchedule('ring'), ids = [];
  let first = true;
  const run = () => schedule.run(rule, () => at('20:00:00'), async id => {
    ids.push(id);
    if (id === dusk && first) { first = false; return { status: 'idle', cooldown: true, actions: 0 }; }
    return { status: 'online', actions: 0 };
  });
  assert.equal((await run()).ok, false);
  await run();
  assert.deepEqual(ids, ['Farm30ZhouKouLing', dusk, dusk, mana]);
});

test('账号保存规则通过工作器和 CGI 表单生效，未登录时零请求', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const { CgiClient } = await import('../src/qq/cgi.ts');
  const { AccountWorker } = await import('../src/workers/scheduler.ts');
  const { FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS } = await import('../src/config.ts');
  const forms = [];
  const session = { loggedIn: false, qq: '700', uId: '701', authMode: () => 'oauth', now: () => at('20:00:00') * 1000, gtk: () => 0,
    async fetch(url, init) {
      const params = new URLSearchParams(init.body), act = params.get('act');
      forms.push([new URL(url).pathname.split('/').at(-1), act, params.get('appid'), params.get('platform')]);
      const data = act === '2245001' ? { ecode: 0, mission_complete_times_list: [1], mission_ex_times_list: [0],
        sub_mission_complete_times: [1], score: 0, score_ex_flag: 0 } : { ecode: 0 };
      return Response.json(data);
    } };
  const worker = new AccountWorker(7, session, new CgiClient(session), {}, { push() {} },
    FARM_DEFAULTS, RANCH_DEFAULTS, { ...GLOBAL_DEFAULTS, enablePacing: false }, undefined, undefined,
    () => ({ [plugin.id]: { enabled: true, rule: manaRule } }));
  assert.equal(worker.getRingActivityPanel(), null);
  assert.equal((await worker.runSharkPluginNow(plugin.id)).ok, false);
  assert.equal(forms.length, 0);
  session.loggedIn = true;
  const result = await worker.runSharkPluginNow(plugin.id);
  assert.equal(result.actions, 1);
  assert.deepEqual(forms, [['query', '2245001', '353', '14'], ['exchange', '2245002', '353', '14']]);
  assert.equal(worker.getRingActivityPanel().activityDatas.find(row => row.id === 'ManaPoolDailyTask').status, '执行完毕');
  assert.equal((await worker.runSharkPluginNow(plugin.id)).actions, 0);
  assert.equal(forms.length, 2);
});

test('戒版工作器从运行会话取账号键，在宿主截止点重新开始场次', async t => {
  const { AccountWorker } = await import('../src/workers/scheduler.ts');
  const start = at('20:00:00') * 1000;
  let wallMs = start;
  t.mock.method(Date, 'now', () => wallMs);
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    session: { qq: 'ring-owner', uId: 'other-uid', loggedIn: true },
    activitySchedules: new Map(), workGate: () => () => true, nativeCtx: () => ({}), logs: {push() {}},
    farmNowSec: () => Math.floor(wallMs / 1000),
  });
  const rule = Object.fromEntries(Object.keys(plugin.defaultRule).map(key => [key, false]));
  const run = () => worker.runShark(plugin.id, rule);
  assert.equal((await run()).ran, true);
  wallMs = start + 23208153 - 1;
  assert.equal((await run()).ran, false);
  wallMs++;
  assert.equal((await run()).ran, true);
});
