import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import { parseMagicPoolRewardConfig } from '../src/qq/gamedata.ts';
import { organizeSharkLingbao, readSharkLingbaoPanel, runSharkLingbao } from '../src/workers/modules/lingbao.ts';
import { runSharkPlugin } from '../src/shark/engine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { AutomaticWorkSuspended } from '../src/qq/cgi.ts';
import { withMagicEquipment } from '../src/workers/modules/magicPoolGemVault.ts';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';

const bytes = readFileSync(new URL('../../../_shark/灵宝自动处理[王叔]@1.6.1/plugin.jsc', import.meta.url));
assert.equal(createHash('sha256').update(bytes).digest('hex'), '5cea1beae8c7ea87cb0a82a48d281303d50302940f99fa2310545e86b780cc82');
const source = bytes.map(x => x ^ 123).toString();
const config = readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8').replace(/^\uFEFF/, '');
const catalog = parseMagicPoolRewardConfig(config);
const activity = JSON.parse(config).ActivityConfig.ActivityList.find(x => x.tx_expireTime);

function declaration(n) {
  const index = source.indexOf('function ' + n + '(');
  assert.ok(index >= 0, n);
  const start = source.slice(index - 6, index) === 'async ' ? index - 6 : index;
  return source.slice(start, source.indexOf('\n}', index) + 2);
}

for (const [label, offset, rule] of [
  ['before opening', -1, { xzlb_cj: [1, 3, 4] }], ['opening', 0, {}],
  ['both free draws and cumulative rewards', 1, { xzlb_cj: [1, 4], txlb_cj: [1, 4] }],
  ['three equipment reads', 2, { setorder: 2, setindex_list: [] }],
  ['special paid snapshot', 3, { xzlb_lingcui_choice: 2, txlb_cj: [2, 3] }],
  ['closing second', 8 * 86400 - 130, { txlb_cj: [1, 4], tx_szlb_pool: 2 }],
  ['first closed second', 8 * 86400 - 129, { xzlb_cj: [1, 2, 3], txlb_cj: [1], xzlb_lingcui_choice: 2 }],
  ['常驻查询失败仍整理', 1, { xzlb_cj: [1], txlb_cj: [1] }],
  ['常驻免费暂时失败，累抽仍领奖并回读库存', -1, { xzlb_cj: [1, 4] }],
  ['特选选池失败仍执行后续免费分支', 1, { txlb_cj: [1] }],
  ['累抽首个失败停止向下领取', 1, { xzlb_cj: [4], txlb_cj: [4] }],
  ['免费次数已用且余额不足', 1, { xzlb_cj: [1, 2, 3], txlb_cj: [1, 2, 3] }],
  ['closed', 8 * 86400, { txlb_cj: [1] }],
  ['旧多选含未识别项', 1, { xzlb_cj: ['1'], txlb_cj: [9], tx_szlb_pool: '2' }],
  ['零值用途不消耗任一池', 1, { xzlb_cj: [2,3], txlb_cj: [2,3], xzlb_lingcui_choice: 0 }],
  ['免费与余额字段含尾缀', 1, { xzlb_cj: [1,2,3,4], txlb_cj: [1] }],
  ['业务码含尾缀', 1, { xzlb_cj: [1,4], txlb_cj: [1] }],
  ['字符串零与空串业务码', 1, { xzlb_cj: [1,4], txlb_cj: [1] }],
]) {
  test('灵宝插件执行序列与原包一致 ' + label, async t => {
    const now = catalog.lingbao.special.start + offset;
    const exhaustedFree = label === '常驻免费暂时失败，累抽仍领奖并回读库存';
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    let paidBalance = 12;
    const reply = (data) => {
      if (exhaustedFree && data.act === 2291001) {
        return { ecode: 0, dailyTool: 0, vt2991: 0, total: catalog.lingbao.rewardCounts[0] };
      }
      if (exhaustedFree && data.act === 2291002) return { __status__: 503, direction: '服务器繁忙' };
      if (label === '免费与余额字段含尾缀' && [2291001,2288001].includes(data.act)) {
        return { ecode: 0, dailyTool: '0次', l_dailyTool: '0次', vt2991: '10个', total: '151次' };
      }
      if (label === '业务码含尾缀' && data.act === 2291001) return { ecode: '0err', dailyTool: 0 };
      if (label === '字符串零与空串业务码' && [2291001,2288001].includes(data.act)) {
        return { ecode: data.act === 2291001 ? '0' : '', dailyTool: '', l_dailyTool: '00', total: '151' };
      }
      if (label === '常驻查询失败仍整理' && data.act === 2291001) return { ecode: -1 };
      if (label === '特选选池失败仍执行后续免费分支' && data.act === 2288007) return { ecode: -1 };
      if (label === '累抽首个失败停止向下领取' && [2291004, 2288004].includes(data.act) && data.id === 2) return { ecode: -1 };
      if (label === '免费次数已用且余额不足' && [2291001, 2288001].includes(data.act)) {
        return { ecode: 0, dailyTool: 1, l_dailyTool: 1, vt2991: 0, total: 0 };
      }
      switch (data.act) {
        case 2010058: return { ecode: 0, hero: [], lingbaos: [] };
        case 2291001: return { ecode: 0, dailyTool: 0, vt2991: 210, total: 151 };
        case 2291002:
        case 2288002: return { ecode: 0, lingbaoids: [2] };
        case 2291004:
        case 2288004: return { ecode: 0, pkg: [{name:'灵宝晶片',num:3}] };
        case 2288003:
          if (paidBalance < data.num) return { ecode: -1 };
          paidBalance -= data.num;
          return { ecode: 0 };
        case 2288001: return { ecode: 0, l_dailyTool: 0, vt2991: label === 'special paid snapshot' ? 12 : 0, total: 151 };
        default: return { ecode: 0 };
      }
    };
    const actual = [], expected = [], actualLogs = [], expectedLogs = [], actualRefresh = [], expectedRefresh = [];
    const ctx = { farm: { lingbaoAutoLottery: true, lingbaoAutoEquip: true }, magicPoolRewards: catalog,
      farmNowSeconds: () => now, log(_channel, line) { actualLogs.push(line); }, noteAction() {}, cgi: { callShark(channel, path, data) {
        actual.push([path, data]); return { ok: true, data: reply(data) };
      } } };
    await runSharkPlugin('灵宝自动处理[王叔]@1.6.1', rule, {
      runLingbao: merged => runSharkLingbao(ctx, merged, () => actualRefresh.push(actual.length)),
    });
    paidBalance = 12;
    const recordLog = line => expectedLogs.push(line);
    const logger = { log: recordLog, error: recordLog };
    const host = { player: { rule }, params: {}, lbdata: {2:{name:'青云甘露瓶'}}, txjc: {}, shark: { logger }, logger,
      delay() {}, utils: { getFarmActivityInfo: () => activity, convertPkgToStr: items => items.map(item => item.name+'x'+item.num).join('、') },
      time: { getTime: (...args) => args.length ? Date.UTC(args[0], args[1] - 1, ...args.slice(2)) / 1000 - 28800 : now },
      request: ({ url, data }) => { expected.push([url.replace('{!nc}', ''), { ...data }]); return reply(data); } };
    Object.defineProperty(host, 'panelNeedRefresh', { set(value) { if (value) expectedRefresh.push(expected.length); } });
    const names = ['initParams', 'start1', 'start2', 'isTxSzlb', 'getszlb', 'gettxszlb', 'settxszlb',
      'txszlbchou', 'szlbchou', 'szlbexc', 'txszlbexc', 'getmanaPool', 'dayManage', 'actpost'];
    const declarations = names.map(declaration);
    await runInNewContext(declarations.join('\n') + '\nparams=initParams(); (async()=>{await start1();await start2()})()', host);
    assert.deepEqual(actual, expected);
    const lotteryLog = /^(获取成功[\[,]|获取失败|选取|(?:特选)?神铸(?:成功|失败)|领取(?:失败|(?:特选)?神铸))/;
    assert.deepEqual(actualLogs.filter(line=>lotteryLog.test(line)), expectedLogs.filter(line=>lotteryLog.test(line)));
    if (exhaustedFree) {
      assert.deepEqual(actual.map(([, data])=>data.act), [2291001,2291002,2291002,2291002,2291002,2291004,2010058]);
      assert.deepEqual(actualRefresh, expectedRefresh);
      assert.deepEqual(actualRefresh, [6]);
      assert.equal(actualLogs.filter(line=>line==='神铸失败').length, 1);
    }
  });
}

test('累抽领奖保留原配置门槛的文本类型，明确拒绝后仍读魔法池', async t => {
  t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
  const now = catalog.lingbao.special.start + 1;
  const rule = {xzlb_cj: [4], txlb_cj: [4]};
  const oldActivity = {...activity, Rewardnum: ['50', '0100', '150']};
  const oldCatalog = {...catalog, lingbao: {...catalog.lingbao, rewardCounts: [50, 100, 150]},
    activityData: {...catalog.activityData, farm: [oldActivity]}};
  const program = ['initParams', 'start1', 'start2', 'isTxSzlb', 'getszlb', 'gettxszlb', 'settxszlb',
    'szlbexc', 'txszlbexc', 'getmanaPool', 'actpost'].map(declaration).join('\n');

  for (const specialTotal of ['150', 150]) {
    function ledger() {
      const calls = [], logs = [], claimed = [];
      return {calls, logs, claimed, request(path, form) {
        calls.push([path, structuredClone(form)]);
        const {act, id} = form;
        if (act === 2291001) return {ecode: 0, total: '150', vt2991: 0, vt12001: 0, dailyTool: 1};
        if (act === 2288001) return {ecode: 0, total: specialTotal, vt2991: 0, vt12001: 0, l_dailyTool: 1};
        if (act === 2288007) return {ecode: 0};
        if (act === 2010058) return {ecode: -1, direction: '本次魔法池读取被拒绝'};
        assert.ok(act === 2291004 || act === 2288004);
        if (act === 2288004 && id === 1) return {ecode: -1, direction: '该档奖励已领取'};
        claimed.push([act, id]);
        return {ecode: 0, pkg: [{name: '灵宝晶片', num: id}]};
      }};
    }
    const original = ledger();
    const logger = {log: line => original.logs.push(line), error: line => original.logs.push(line)};
    await runInNewContext(program + '\nparams=initParams(); (async()=>{await start1();await start2()})()', {
      player: {rule}, logger, shark: {logger}, txjc: {}, delay() {},
      time: {getTime: (...args) => args.length ? Date.UTC(args[0], args[1] - 1, ...args.slice(2)) / 1000 - 28800 : now},
      utils: {getFarmActivityInfo: () => oldActivity, convertPkgToStr: items => items.map(item => item.name + 'x' + item.num).join('、')},
      request: ({url, data}) => original.request(url.slice(5), data),
    });
    const local = ledger();
    await runSharkLingbao({farm: {}, magicPoolRewards: oldCatalog, farmNowSeconds: () => now,
      log: (_source, line) => local.logs.push(line), noteAction() {},
      cgi: {callShark(channel, path, form) {
        assert.equal(channel, 'nc');
        return {ok: true, data: local.request(path, form)};
      }}}, rule);
    assert.deepEqual(local.calls, original.calls);
    assert.deepEqual(local.claimed, [[2291004, 3], [2291004, 2], [2288004, 3], [2288004, 2]]);
    assert.deepEqual(local.claimed, original.claimed);
    assert.ok(local.calls.every(([, p]) => ![2291002, 2291003, 2288002, 2288003].includes(p.act)));
    assert.equal(local.calls.filter(([, p]) => p.act === 2288004 && p.id === 1).length, Number(typeof specialTotal === 'number'));
    assert.equal(local.calls.at(-1)[1].act, 2010058);
    const rewardLog = line => line.startsWith('领取');
    assert.deepEqual(local.logs.filter(rewardLog), original.logs.filter(rewardLog));
    assert.ok(local.logs.some(line => line.includes('累计0100奖励完成')));
  }
});

function item(index, id, heroIndex, values = {}) {
  return { lingbaoIndex: index, lingbaoId: id, heroIndex, lingbaoLevel: 1, lingbaoStar: 1,
    quality: 1, lock: 0, randAttr: [{ attrType: 1, attrValue: 1 }], ...values };
}

for (const special of [false, true]) {
  for (const awardedId of [1, 8]) {
    test(`两轮余额、免费次数、掉落与刷新时刻：${special ? '特选' : '常驻'}，掉落 ${awardedId}`, async t => {
      const now = catalog.lingbao.special.start + (special ? 1 : -1);
      const rule = special ? { txlb_cj: [1, 2, 3, 4], xzlb_lingcui_choice: 2 } : { xzlb_cj: [1, 2, 3, 4] };
      const base = special ? 2288000 : 2291000;
      const target = catalog.lingbao.rewardCounts[0];
      function game() {
        const state = { balance: 12, freeUsed: 0, total: target - 1, claimed: false, drops: [] };
        const events = [];
        let ms = 0;
        return { state, events, wait: delay => { ms += delay; }, changed: () => events.push([ms, 'refresh']),
          request(path, data) {
            events.push([ms, path, { ...data }]);
            if (data.act === 2010058) return { ecode: 0, hero: [], lingbaos: [] };
            if (data.act === base + 1) return { ecode: 0, total: state.total, vt2991: state.balance,
              dailyTool: state.freeUsed, l_dailyTool: state.freeUsed };
            if (data.act === base + 7) return { ecode: 0 };
            if (data.act === base + 4) {
              if (data.id !== 1 || state.claimed) return { ecode: -1 };
              state.claimed = true;
              return { ecode: 0, pkg: [{ id: 19, num: 1 }] };
            }
            if (data.act === base + 2) {
              assert.equal(state.freeUsed, 0);
              state.freeUsed = 1;
            } else {
              assert.equal(data.act, base + 3);
              if (state.balance < data.num) return { ecode: -1 };
              state.balance -= data.num;
            }
            const ids = Array(data.num ?? 1).fill(awardedId);
            state.total += ids.length;
            state.drops.push(...ids);
            return { ecode: 0, lingbaoids: ids };
          } };
      }
      const local = game(), original = game();
      t.mock.method(globalThis, 'setTimeout', (cb, ms) => { local.wait(ms); queueMicrotask(cb); });
      const runLocal = () => runSharkLingbao({ farm: {}, magicPoolRewards: catalog, farmNowSeconds: () => now,
        cgi: { callShark: (_, path, data) => ({ ok: true, data: local.request(path, data) }) },
        log() {}, noteAction() {} }, rule, local.changed);
      const logger = { log() {}, error() {} };
      const host = { player: { rule }, logger, shark: { logger }, lbdata: {1: { name: '青云净心扇' }}, txjc: {},
        utils: { getFarmActivityInfo: () => activity, convertPkgToStr: () => '' },
        time: { getTime: (...args) => args.length ? Date.UTC(args[0], args[1] - 1, ...args.slice(2)) / 1000 - 28800 : now },
        request: ({ url, data }) => original.request(url.replace('{!nc}', ''), data),
        delay: seconds => original.wait(seconds * 1000) };
      Object.defineProperty(host, 'panelNeedRefresh', {set(value) { if (value) original.changed(); }});
      const names = ['initParams','start1','start2','isTxSzlb','getszlb','gettxszlb','settxszlb','szlbchou',
        'txszlbchou','szlbexc','txszlbexc','getmanaPool','dayManage','actpost'];
      const runOriginal = () => runInNewContext(names.map(declaration).join('\n')
        + '\nparams=initParams(); (async()=>{await start1();await start2()})()', host);
      if (awardedId === 8) {
        await assert.rejects(runLocal(), /未知的神铸灵宝编号/);
        await assert.rejects(runOriginal(), /name/);
        assert.equal(local.state.freeUsed, 1);
        assert.equal(local.state.balance, 12);
      } else {
        for (let round = 0; round < 2; round++) {
          await runLocal();
          await runOriginal();
          assert.equal(local.state.claimed, round === 1);
          assert.equal(local.state.balance, 0);
          assert.equal(local.state.drops.length, 13);
        }
      }
      assert.deepEqual(local.state, original.state);
      assert.deepEqual(local.events, original.events);
    });
  }
}
function mockInventory(items, reject, threshold = 30, levels = [threshold - 1, threshold]) {
  const inventory = structuredClone(items);
  const calls = [];
  const request = (path, data) => {
    calls.push([path, { ...data }]);
    if (data.act === 2010058) return { ecode: 0, lingbaos: structuredClone(inventory),
      hero: levels.map((heroLevel, position) => ({ heroIndex: position + 1, heroLevel, heroId: 4, physical: 1, attack: 1, defend: 1 })) };
    if (reject?.(data)) return { ecode: -1, direction: '操作未成功' };
    assert.ok(data.act === 2010092 || data.act === 2010093);
    inventory.find(lb => lb.lingbaoIndex === data.index).heroIndex = data.heroindex ?? 0;
    return { ecode: 0 };
  };
  return { calls, request, inventory };
}

const selected = { setorder: 2, setindex_list: [2, 1] };
const worn = item(5, 1, 2, { lingbaoStar: 2, lingbaoLevel: 3, lock: 1 });
const spare = item(8, 13, 0);
for (const [scenario, rule, items, reject, levels, targetHero] of [
  ['关闭', {}, [worn, spare]], ['指定顺序级联', selected, [worn, spare]],
  ['等级30', { setorder: 30 }, [worn, spare]], ['无效序号', { setorder: 2, setindex_list: [2, 0] }, [worn, spare]],
  ...['forbid_1star', 'forbid_1level', 'forbid_locked', 'forbid_same_quality']
    .map(key => [key, { ...selected, [key]: true }, [worn, spare]]),
  ['先卸失败', selected, [worn, spare], data => data.act === 2010093],
  ['先穿失败', selected, [worn, spare], data => data.index === 8 && data.heroindex === 2],
  ['首选被拒绝后同一守卫穿戴次选', selected, [item(8, 13, 0, { lingbaoLevel: 2 }), item(9, 13, 0)],
    data => data.index === 8 && data.heroindex === 2],
  ['穿新抛错仍处理后续守卫', selected, [spare], data => { if (data.heroindex === 2) throw Error('穿戴请求异常'); }],
  ['卸旧抛错后继续本轮', selected, [worn, spare], data => { if (data.act === 2010093) throw Error('卸下请求异常'); }],
  ['缺少锁标记不能视作已解锁', { ...selected, forbid_locked: true }, [{ ...worn, lock: undefined }, spare]],
  ['小数属性决定同品质替换', selected, [item(1,1,2), item(2,1,0,{ randAttr: [{attrType:1,attrValue:'1.9'}] })]],
  ['相同等级不同字段类型按原排序', selected, [item(8,1,0),item(9,1,0,{ lingbaoLevel:'1', lingbaoStar:2 })]],
  ['第35级守卫门槛', { setorder:35 }, [spare]],
  ['第40级守卫门槛', { setorder:40 }, [spare]],
  ['第45级守卫门槛', { setorder:45 }, [spare]],
  ['第50级守卫门槛', { setorder:50 }, [spare]],
  ['文本门槛及文本守卫等级', {setorder:'30'}, [spare], undefined, ['9','30'], 1],
  ['数字门槛及文本守卫等级', {setorder:30}, [spare], undefined, ['9','30'], 2],
  ['文本门槛及数字守卫等级', {setorder:'30'}, [spare], undefined, [9,30], 2],
  ['空属性穿戴失败', selected, [item(8, 1, 0, { randAttr: [] })]],
  ['本地扩展的第八部位不推断位置', selected, [item(11, 8, 0), item(12, 20, 0), item(13, 32, 0)]],
  ['同品质比较战力和属性总和', selected, [item(1, 1, 2), item(2, 1, 0, { randAttr: [{ attrType: 2, attrValue: 2 }] }),
    item(3, 1, 0, { lingbaoLevel: 4, randAttr: [{ attrType: 4, attrValue: 8 }] })]],
]) {
  test('一键整理对照原包 ' + scenario, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    const threshold = rule.setorder > 2 ? rule.setorder : 30;
    const actual = mockInventory(items, reject, threshold, levels), expected = mockInventory(items, reject, threshold, levels);
    const actualFailures = [], expectedFailures = [];
    const recordFailure = (list, message) => {
      if (/^(穿戴|卸下)失败: /.test(message)) list.push(message);
    };
    const ctx = { farm: { lingbaoAutoEquip: true }, log(_, message) { recordFailure(actualFailures, message); }, noteAction() {},
      cgi: { callShark(channel, path, data) { assert.equal(channel, 'nc'); return { ok: true, data: actual.request(path, data) }; } } };
    await organizeSharkLingbao(ctx, rule);
    const logger = { log() {}, error(message) { recordFailure(expectedFailures, message); } };
    const host = { player: { rule }, logger, shark: { logger }, herodata: {}, lb_type: {}, lb_ql: {},
      lbdata: { 1: { quality: 1, place: 1 }, 13: { quality: 2, place: 1 } }, delay() {},
      request: ({ url, data }) => expected.request(url.replace('{!nc}', ''), data) };
    const predicate = source.indexOf('(oldlb, newlb) => {');
    const functions = ['initParams', 'actpost', 'start2', 'getmanaPool', 'dayManage', 'handleHeroLingbao',
      'getNewLingbaoForPlace', 'compareLingbaos', 'replaceLingbao', 'uplingbao', 'downlingbao'].map(declaration);
    const manual = source.match(/doit\["一键整理"\] = (async function \(\) \{[\s\S]*?\n  \})/)[1];
    await runInNewContext(functions.join('\n') + '\nconst shouldReplace=' + source.slice(predicate, source.indexOf('\n}', predicate) + 2)
      + '; params=initParams(); timeLock=0; (' + manual + ')()', host);
    assert.deepEqual(actual.calls, expected.calls);
    assert.deepEqual(actual.inventory, expected.inventory);
    assert.deepEqual(actualFailures, expectedFailures);
    if (scenario.includes('守卫门槛')) assert.equal(actual.inventory[0].heroIndex, 2);
    if (targetHero) assert.equal(actual.inventory[0].heroIndex, targetHero);
    if (scenario === '首选被拒绝后同一守卫穿戴次选') {
      assert.deepEqual(actualFailures, ['穿戴失败: 操作未成功']);
      assert.deepEqual(actual.calls.filter(([path]) => path === 'magicexchange').map(([, data]) => data), [
        { act: 2010092, heroindex: 2, index: 8 },
        { act: 2010092, heroindex: 2, index: 9 },
        { act: 2010092, heroindex: 1, index: 8 },
      ]);
      assert.deepEqual(actual.inventory.map(row => row.heroIndex), [1, 2]);
    }
  });
}

for (const [name, responses, pauses] of [
  ['首次成功', [{ ecode: 0 }], [2]],
  ['繁忙后恢复', [{ direction: '繁忙' }, { ecode: 0 }], [2]],
  ['耗尽重试', [{ __status__: 503 }, { direction: '异常' }, { direction: '繁' }, { direction: '忙' }], [2, 6, 10, 14]],
  ['业务失败', [{ ecode: -1, direction: '未达条件' }], [2]],
]) {
  test('请求退避对照原包 ' + name, async t => {
    const actual = [], expected = [];
    t.mock.method(globalThis, 'setTimeout', (cb, ms) => { actual.push(ms / 1000); queueMicrotask(cb); });
    let i = 0;
    const result = await organizeSharkLingbao({ farm: {}, cgi: { callShark() { return { data: responses[i++] }; } } }, {});
    assert.equal(result.actions, responses.length);
    i = 0;
    await runInNewContext(declaration('actpost') + '\nactpost("读","","magicquery",{act:2010058})',
      { request: () => responses[i++], delay: seconds => expected.push(seconds) });
    assert.deepEqual(actual, expected);
    assert.deepEqual(actual, pauses);
  });
}

test('面板仅读库存，按实际未穿数量统计', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const inventory = mockInventory([worn, spare, item(9, 25, 0), item(10, 1, 0)]);
  const counts = await readSharkLingbaoPanel({ cgi: { callShark: (_, path, data) => ({ data: inventory.request(path, data) }) } });
  assert.deepEqual(counts, { gold: 1, purple: 1, blue: 1 });
  assert.deepEqual(inventory.calls, [['magicquery', { act: 2010058 }]]);
  const start = source.indexOf('async function (refresh) {');
  const panel = source.slice(start, source.indexOf('\n}', start) + 2);
  let displayed;
  const ops = await runInNewContext([declaration('actpost'), declaration('getmanaPool'),
    '(' + panel + ')(refresh)'].join('\n'), { lbdata: { 1: { quality: 1, place: 1 }, 13: { quality: 2, place: 1 }, 25: { quality: 3, place: 1 } },
    logger: { log() {} }, timeLock: 1, delay() {}, refresh: rows => { displayed = rows[0]; },
    request: ({ url, data }) => inventory.request(url.replace('{!nc}', ''), data) });
  assert.deepEqual(Object.keys(ops), ['一键整理']);
  assert.deepEqual({ ...displayed }, counts);
  await ops['一键整理']();
  assert.equal(inventory.calls.length, 2);
});

test('已知灵宝缺少属性数组，准备查询即中断', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const reply = () => ({ ecode: 0, lingbaos: [item(8, 1, 0, { randAttr: undefined })] });
  let reads = 0;
  const ctx = { farm: {}, cgi: { callShark() { reads++; return { data: reply() }; } } };
  await assert.rejects(organizeSharkLingbao(ctx, { setorder: 30 }), /length/);
  assert.equal(reads, 1);
  await assert.rejects(readSharkLingbaoPanel(ctx), /length/);
  assert.equal(reads, 2);
  await assert.rejects(runInNewContext([declaration('actpost'), declaration('getmanaPool'), 'getmanaPool()'].join('\n'),
    { lbdata: { 1: { place: 1, quality: 1 } }, request: reply, delay() {} }), /length/);
});

for (const flag of ['authExpired', 'freqCooldownUntil', 'banUntil']) {
  test('宿主拦截后结束整轮 ' + flag, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    const calls = [], expired = [];
    const ctx = { farm: {}, magicPoolRewards: catalog, farmNowSeconds: () => catalog.lingbao.special.start, log() {},
      onAuthExpired: msg => expired.push(msg), cgi: { callShark(_, path, data) {
        calls.push(data.act);
        return data.act === 2291001 ? { data: { ecode: 0, vt2991: 1 } } : { ok: false, message: flag, [flag]: 1 };
      } } };
    const result = await runSharkLingbao(ctx, { xzlb_cj: [2], txlb_cj: [1], setorder: 30 });
    assert.equal(result.ok, false);
    assert.deepEqual(calls, [2291001, 2291003]);
    assert.deepEqual(expired, flag === 'authExpired' ? [flag] : []);
  });
}

const pluginId = '灵宝自动处理_王叔_1_6_1';
function testWorker(cgi = {}) {
  const ctx = { farm: {}, magicRewardsActive: () => true, cgi };
  return Object.assign(Object.create(AccountWorker.prototype), {
    cgi, nativeCtx: () => ctx, canWork: () => true, session: { loggedIn: true, qq: 'lingbao-owner' }, log() {},
    lingbaoRuleEpoch: 0, lingbaoRevision: 0, lingbaoInFlight: 0, lingbaoPanelLocked: false, sharkRestartAt: new Map(),
    sharkConfigProvider: () => ({ [pluginId]: { enabled: true, rule: {} } }),
  });
}

const loadTime = 1733716800000;
// Two consecutive candidates independently replayed in the pinned 6.2.7 PE.
const hostDue = 1733740985000, nextHostDue = 1733765769909;
function lifecycle(t, rule, reply, farmTime = catalog.lingbao.special.start - 1) {
  const clock = { now: loadTime };
  t.mock.method(Date, 'now', () => clock.now);
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const saved = { enabled: true, rule }, calls = [], results = [];
  const worker = testWorker({ async callShark(channel, path, data) {
    assert.equal(channel, 'nc');
    calls.push([path, { ...data }]);
    return { ok: true, data: await reply(path, data) };
  } });
  const ctx = worker.nativeCtx();
  worker.activitySchedules = new Map();
  worker.nativeCtx = () => ({ ...ctx, magicPoolRewards: catalog, farmNowSeconds: () => farmTime,
    log() {}, noteAction() {} });
  worker.workGate = () => () => true;
  worker.sharkConfigProvider = () => ({ [pluginId]: saved });
  worker.onSharkRunResult = (_, result) => results.push(result);
  return { worker, saved, clock, calls, results };
}

test('原包模块初始化与 main 单次启动调用', async () => {
  const main = readFunctions(readFileSync(new URL('../../../_shark/灵宝自动处理[王叔]@1.6.1/main.jsc', import.meta.url)));
  assert.deepEqual(main.atoms, ['main.js', './adpter.js', './plugin.js', 'onPluginStart']);
  assert.equal(Buffer.from(main.rows.find(r => r.moduleRoot).code).toString('hex'),
    '08ea022938e3000000ea0938e3000000ee8b0e062e');
  const plugin = readFunctions(bytes);
  const root = Buffer.from(plugin.rows.find(r => r.moduleRoot).code).toString('hex');
  // timeLock=0, szlb_conf={}, params=initParams(), pool/hero snapshots undefined.
  assert.ok(root.includes('b45f0e000b5f0f005e1000ee5f1100'));
  assert.ok(root.includes('065f1200065f1300') && root.includes('065f1500065f1600'));
  assert.ok(root.includes('095f2a00')); // panelNeedRefresh=false
  assert.ok(!plugin.rows.some(r => /\bcache\s*[.[]/.test(r.source)));
  const loop = plugin.rows.find(r => r.offset === 6415).source;
  for (const interval of [1, 1440]) {
    const events = [];
    // Park at the original business sleep without letting the loop start a second round.
    let sleeping;
    const parked = new Promise(resolve => { sleeping = resolve; });
    const host = { params: { time_interval: interval }, logger: {log() {}}, panelNeedRefresh: false,
      start1: () => events.push('start1'), start2: () => events.push('start2'),
      delay(seconds) { events.push(seconds); sleeping(); return new Promise(() => {}); } };
    void runInNewContext('(' + loop + ')()', host);
    await parked;
    assert.deepEqual(events, ['start1', 'start2', interval * 60]);
    assert.equal(host.panelNeedRefresh, true);
  }
});

test('业务到期、宿主前一毫秒、两者同点和连续重载', async t => {
  const free = new Set();
  const {worker, saved, clock, calls, results} = lifecycle(t, {time_interval: 1, xzlb_cj: [1], txlb_cj: [1]}, (_, data) => {
    if (data.act === 2291001) return { ecode: 0, dailyTool: Number(free.has(2291002)) };
    if (data.act === 2288001) return { ecode: 0, l_dailyTool: Number(free.has(2288002)) };
    if ([2291002,2288002].includes(data.act)) free.add(data.act);
    return {ecode: 0};
  }, catalog.lingbao.special.start);
  const actions = () => calls.splice(0).map(([, data]) => data.act);
  const beat = () => worker.checkSharkLingbao();
  await beat();
  assert.deepEqual(actions(), [2291001,2291002,2288001,2288007,2288002,2010058]);
  assert.equal(worker.lingbaoHost.restartAt, hostDue);
  const firstGeneration = worker.lingbaoRuleEpoch;
  saved.rule = { time_interval: 1440 };
  worker.onSharkConfigChanged(pluginId);
  clock.now += 59999;
  await beat(); assert.deepEqual(actions(), []);
  clock.now++;
  await beat();
  assert.deepEqual(actions(), [2291001,2288001,2288007,2010058]);
  assert.equal(worker.lingbaoHost.restartAt, hostDue);
  assert.equal(worker.lingbaoRuleEpoch, firstGeneration);
  // Model an already scheduled business wake at the very same millisecond as reload.
  worker.sharkRestartAt.set(pluginId, hostDue);
  clock.now = hostDue - 1;
  await beat(); assert.deepEqual(actions(), []);
  clock.now++;
  await Promise.all([beat(), beat()]);
  assert.deepEqual(actions(), [2288001,2010058]);
  assert.equal(worker.lingbaoRuleEpoch, firstGeneration + 1);
  assert.equal(worker.sharkRestartAt.get(pluginId), hostDue + 86400000);
  assert.equal(worker.lingbaoHost.restartAt, nextHostDue);
  clock.now = nextHostDue;
  await beat();
  assert.deepEqual(actions(), [2288001,2010058]);
  assert.deepEqual(results.map(r => r.actions), [6,4,2,2]);
});

test('跨截止点的手动穿戴只提交一次，旧业务和手动锁不能延后宿主重载', async t => {
  let held, entered, failQuery = false;
  const atWrite = new Promise(resolve => { entered = resolve; });
  const inventory = mockInventory([spare]);
  const {worker, clock, calls, results} = lifecycle(t, {time_interval: 1440, setorder: 30}, async (path, data) => {
    if (failQuery && data.act === 2010058) return {ecode: -1};
    if (data.act === 2010092) {
      entered();
      await new Promise(resolve => { held = resolve; });
      failQuery = true; // force the next round's read to leave the manual lock set
    }
    return inventory.request(path, data);
  });
  // Keep the initial startup free of candidates, then add the spare before the manual click.
  inventory.inventory.length = 0;
  await worker.checkSharkLingbao();
  assert.equal(results[0].actions, 4);
  inventory.inventory.push(structuredClone(spare));
  const oldCtx = worker.lingbaoContext(true);
  clock.now = hostDue - 1;
  const manual = worker.organizeLingbao();
  await atWrite;
  clock.now = hostDue;
  await worker.checkSharkLingbao();
  assert.equal((await worker.organizeLingbao()).actions, 0);
  assert.equal(worker.lingbaoHost.restartAt, hostDue);
  assert.equal(calls.length, 7); // initial four reads + manual two reads and pending equip
  held();
  assert.equal((await manual).actions, 4);
  assert.equal(worker.lingbaoPanelLocked, true);
  failQuery = false;
  clock.now += 5000;
  await worker.checkSharkLingbao();
  assert.equal(worker.lingbaoPanelLocked, false);
  const revision = worker.lingbaoRevision;
  oldCtx.markPanelChanged(); oldCtx.setPanelLock(true);
  assert.equal(worker.lingbaoRevision, revision);
  assert.equal(worker.lingbaoPanelLocked, false);
  assert.deepEqual(results.map(r => r.actions), [4,4]);
  assert.equal(calls.length, 12);
  assert.equal(calls.filter(([, d]) => d.act === 2010092).length, 1);
  assert.equal(calls.filter(([, d]) => d.act === 2010093).length, 0);
  assert.equal(inventory.inventory[0].heroIndex, 2);
  assert.equal(worker.sharkRestartAt.get(pluginId), clock.now + 86400000);
});

test('宿主到期覆盖业务退避，旧面板迟到结果不能恢复旧库存', async t => {
  let fail = false, hold = false, finishRead;
  const {worker, clock, calls, results} = lifecycle(t, {time_interval: 360}, async () => {
    if (hold) {
      hold = false;
      await new Promise(resolve => { finishRead = resolve; });
    }
    if (fail) throw Error('fixture exception');
    return {ecode: 0, lingbaos: [spare]};
  });
  await worker.checkSharkLingbao();
  clock.now = hostDue - 100;
  fail = true;
  await worker.checkSharkLingbao();
  assert.equal(worker.sharkRestartAt.get(pluginId), clock.now + 900000);
  assert.equal(worker.lingbaoHost.restartAt, hostDue);
  fail = false;
  hold = true;
  const oldPanel = worker.lingbaoPanel();
  assert.equal(typeof finishRead, 'function');
  clock.now = hostDue;
  const reload = worker.checkSharkLingbao();
  const reset = await worker.lingbaoPanel(undefined, true);
  assert.equal(reset.pending, false);
  await reload;
  assert.equal((await worker.lingbaoPanel(undefined, true)).pending, true);
  finishRead();
  const late = await oldPanel;
  assert.equal(late.counts, undefined);
  assert.equal(late.generation, reset.generation);
  assert.deepEqual(results.map(r => r.actions), [1,1]);
  assert.deepEqual(calls.map(([, d]) => d.act), Array(4).fill(2010058));
  assert.equal(worker.sharkRestartAt.get(pluginId), hostDue + 360 * 60000);
});

test('原包间隔和宿主异常分支与本地调度对照', async t => {
  let now = 100000, rounds = 0;
  t.mock.method(Date, 'now', () => now);
  const worker = testWorker();
  worker.runShark = (id, rule) => runSharkPlugin(id, { ...rule, time_interval: 7.5 }, { runLingbao() {
    rounds++;
    if (rounds === 2) throw Error('fixture');
    return { ok: true, actions: 0, summary: '完成' };
  } });
  // 原包正常分支等待配置间隔。下一轮抛错后，记录异常分支等待时间并结束模拟宿主。
  const loopStart = source.indexOf('async function () {\n  for (; ;)');
  assert.ok(loopStart >= 0);
  const loop = source.slice(loopStart, source.indexOf('\n}', loopStart) + 2);
  const waits = [];
  await assert.rejects(runInNewContext('(' + loop + ')()', { params: { time_interval: 7.5 },
    logger: { log() {}, error() {} }, start1() { if (waits.length) throw Error('fixture'); }, start2() {},
    delay: seconds => { waits.push(seconds); if (waits.length === 2) throw Error('end'); },
  }), /end/);
  assert.deepEqual(waits, [450, 900]);
  for (const [index, seconds] of waits.entries()) {
    await worker.checkSharkLingbao();
    const due = now + seconds * 1000;
    assert.equal(worker.sharkRestartAt.get(pluginId), due);
    now = due - 1;
    await worker.checkSharkLingbao();
    assert.equal(rounds, index + 1);
    now++;
  }
  await worker.checkSharkLingbao();
  assert.equal(rounds, 3);
  worker.sharkRestartAt.clear();
  worker.runShark = () => { throw new AutomaticWorkSuspended(); };
  await worker.checkSharkLingbao();
  assert.equal(worker.sharkRestartAt.size, 0);
});

test('旧灵宝间隔保留原循环换算，非法文本仅由独立宿主重载唤醒', async t => {
  let now = 100000;
  t.mock.method(Date, 'now', () => now);
  const start = source.indexOf('async function () {\n  for (; ;)');
  assert.ok(start >= 0);
  const loop = source.slice(start, source.indexOf('\n}', start) + 2);
  for (const interval of ['0.25', 0, -2, 3601, 'bad']) {
    let originalSeconds;
    const stop = Error('captured delay');
    await assert.rejects(runInNewContext('(' + loop + ')()', {
      params: { time_interval: interval }, logger: { log() {}, error() { throw stop; } },
      start1() {}, start2() {}, delay(seconds) { originalSeconds = seconds; throw stop; },
    }), /captured delay/);
    assert.equal(originalSeconds, Number(interval) * 60);
    const worker = testWorker();
    let rounds = 0;
    worker.runShark = id => runSharkPlugin(id, { time_interval: interval }, { runLingbao() {
      rounds++;
      return { ok: true, actions: 0, summary: '完成' };
    } });
    await worker.checkSharkLingbao();
    const deadline = Number.isNaN(originalSeconds) ? Infinity : now + Math.max(1, originalSeconds * 1000);
    assert.equal(worker.sharkRestartAt.get(pluginId), deadline);
    const due = Math.min(deadline, worker.lingbaoHost.restartAt);
    now = due - 1;
    await worker.checkSharkLingbao();
    assert.equal(rounds, 1);
    now++;
    await worker.checkSharkLingbao();
    assert.equal(rounds, 2);
  }
});

test('面板轮询、两个并发整理、失败解锁与登录边界', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  let calls = 0, resume;
  const cgi = { callShark() {
    calls++;
    if (calls === 2) return new Promise(resolve => { resume = resolve; });
    return { ok: true, data: { ecode: 0 } };
  } };
  const worker = testWorker(cgi);
  const first = await worker.lingbaoPanel();
  assert.deepEqual(await worker.lingbaoPanel(first.revision), { revision: first.revision, generation: 0 });
  assert.equal(calls, 1);
  const inFlight = worker.organizeLingbao();
  await new Promise(resolve => setImmediate(resolve));
  assert.equal((await worker.organizeLingbao()).actions, 1);
  assert.equal(calls, 3);
  resume({ data: { ecode: -1 } });
  assert.equal((await inFlight).ok, false);
  assert.equal((await worker.organizeLingbao()).ok, true);
  assert.deepEqual(await worker.lingbaoPanel(first.revision), { revision: first.revision, generation: 0 });
  worker.session.loggedIn = false;
  assert.equal((await worker.organizeLingbao()).actions, 0);
  await assert.rejects(worker.lingbaoPanel(), /未登录/);
  assert.equal(calls, 4);
});

test('HTTP 503 与配置缺失', async t => {
  const pauses = [];
  t.mock.method(globalThis, 'setTimeout', (cb, ms) => { pauses.push(ms); queueMicrotask(cb); });
  let calls = 0;
  const result = await organizeSharkLingbao({ farm: {}, cgi: { callShark() {
    calls++;
    return calls === 1 ? { ok: false, httpStatus: 503, data: 'unavailable' } : { ok: true, data: { ecode: 0 } };
  } } }, {});
  assert.equal(result.ok, true);
  assert.equal(result.actions, 2);
  assert.deepEqual(pauses, [2000]);
  t.mock.method(Date, 'now', () => 10000);
  const missing = await runSharkPlugin(pluginId, { time_interval: 1 }, {
    runLingbao: rule => runSharkLingbao({ farm: {}, cgi: { callShark: assert.fail } }, rule),
  });
  assert.equal(missing.nextWakeAt, Date.now() + 900000);
  assert.equal(missing.ok, false);
});

test('库存查询开始时消费刷新标记，失败和慢回包均不吞掉下一次更新', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  let calls = 0, resume;
  const worker = testWorker({ callShark() {
    calls++;
    if (calls === 1) return new Promise(resolve => { resume = resolve; });
    return { ok: true, data: { ecode: 0 } };
  } });
  const check = () => worker.lingbaoPanel(undefined, true);
  assert.deepEqual(await check(), { revision: 0, generation: 0, pending: true });
  const read = worker.lingbaoPanel();
  assert.deepEqual(await check(), { revision: 0, generation: 0, pending: false });
  worker.lingbaoRevision++;
  assert.deepEqual(await check(), { revision: 1, generation: 0, pending: true });
  resume({ ok: false, data: { ecode: -1, direction: 'fixture' } });
  const failed = await read;
  assert.equal(failed.counts, undefined);
  assert.equal(failed.revision, 0);
  assert.deepEqual(await check(), { revision: 1, generation: 0, pending: true });
  assert.equal(calls, 1);
  assert.deepEqual((await worker.lingbaoPanel()).counts, { gold: 0, purple: 0, blue: 0 });
  assert.deepEqual(await check(), { revision: 1, generation: 0, pending: false });
  assert.equal(calls, 2);
});

for (const [scenario, failOn, throws, invalidHero] of [
  ['正常完成', 0], ['整理前读失败', 1], ['第一轮读失败', 2], ['第二轮读失败', 3],
  ['第三轮读失败', 4], ['轮内请求抛错', 2, true], ['无效名单', 0, false, true],
]) {
  test('同钟对跑整理按钮与锁恢复：' + scenario, async t => {
    let now = 0;
    const timers = [];
    t.mock.method(globalThis, 'setTimeout', (fn, ms) => timers.push({ fn, at: now + ms }));
    const settle = () => new Promise(resolve => setImmediate(resolve));
    async function tick() {
      now = Math.min(...timers.map(timer => timer.at));
      const due = timers.filter(timer => timer.at === now);
      for (const timer of due) {
        timers.splice(timers.indexOf(timer), 1);
        timer.fn();
      }
      await settle();
    }
    async function finish(pair) {
      await settle();
      while (timers.length) await tick();
      return Promise.all(pair);
    }
    const rule = { setorder: 2, setindex_list: invalidHero ? [9] : [] };
    function fixture() {
      const calls = [];
      return { calls, read(path, data) {
        calls.push([now, path, { ...data }]);
        if (calls.length === failOn) {
          if (throws) throw Error('fixture read failed');
          return { ecode: -1 };
        }
        return { ecode: 0, hero: [], lingbaos: [] };
      } };
    }
    const original = fixture(), local = fixture();
    const logger = { log() {}, error() {} };
    const host = { logger, shark: { logger }, player: { rule }, timeLock: 0,
      delay: seconds => new Promise(resolve => setTimeout(resolve, seconds * 1000)),
      request: ({ url, data }) => original.read(url.replace('{!nc}', ''), data) };
    const manual = source.match(/doit\["一键整理"\] = (async function \(\) \{[\s\S]*?\n  \})/)[1];
    runInNewContext(['actpost','getmanaPool','dayManage','start2','initParams'].map(declaration).join('\n')
      + '\nparams=initParams(); manual=' + manual, host);
    const worker = testWorker({ callShark: (_, path, data) => ({ data: local.read(path, data) }) });
    worker.lingbaoPanelLocked = false;
    worker.sharkConfigProvider = () => ({ [pluginId]: { enabled: true, rule } });
    const ctx = worker.nativeCtx();
    worker.nativeCtx = () => ({ ...ctx, log() {}, noteAction() {}, magicPoolRewards: catalog,
      farmNowSeconds: () => catalog.lingbao.special.start - 1 });
    const click = () => [host.manual(), worker.organizeLingbao()];
    const initial = click();
    await settle();
    await tick(); // Both preflight reads have now completed.
    if (host.timeLock && timers.length) {
      const before = original.calls.length;
      const [, denied] = await Promise.all(click());
      assert.equal(denied.actions, 0);
      assert.equal(original.calls.length, before);
      assert.equal(local.calls.length, before);
    }
    await finish(initial);
    const retained = !throws && failOn >= 2;
    assert.equal(Boolean(host.timeLock), retained);
    assert.equal(worker.lingbaoPanelLocked, retained);
    assert.equal(worker.lingbaoInFlight, 0);
    assert.deepEqual(local.calls, original.calls);
    // A new panel uses the same account worker and the original plugin's same timeLock.
    const before = original.calls.length;
    await finish(click());
    assert.equal(original.calls.length === before, retained);
    assert.deepEqual(local.calls, original.calls);
    if (retained) {
      await finish([host.start2(), worker.withLingbao(false, () => runSharkLingbao(worker.lingbaoContext(false), rule))]);
      assert.equal(host.timeLock, 0);
      assert.equal(worker.lingbaoPanelLocked, false);
      const recovered = local.calls.length;
      await finish(click());
      assert.equal(local.calls.length, recovered + 4);
      assert.deepEqual(local.calls, original.calls);
    }
  });
}

test('双预读倒序返回、正常卸穿、重叠 dayManage 与账号隔离', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const settle = () => new Promise(resolve => setImmediate(resolve));
  const rule = { setorder: 30 };
  function server() {
    const bag = mockInventory([worn, spare]);
    const pending = [], trace = [];
    return { bag, trace, request(path, data) {
      trace.push([path, { ...data }]);
      return new Promise(resolve => pending.push(failure => resolve(failure ?? bag.request(path, data))));
    }, release(index, failure) { assert.equal(typeof pending[index], 'function'); pending[index](failure); } };
  }
  const original = server(), local = server();
  const logger = { log() {}, error() {} };
  const host = { player: { rule }, logger, shark: { logger }, herodata: {}, lb_type: {}, lb_ql: {},
    lbdata: {1:{quality:1,place:1},13:{quality:2,place:1}}, delay() {},
    request: ({url, data}) => original.request(url.replace('{!nc}', ''), data) };
  const predicate = source.indexOf('(oldlb, newlb) => {');
  const functions = ['initParams','actpost','getmanaPool','dayManage','handleHeroLingbao',
    'getNewLingbaoForPlace','compareLingbaos','replaceLingbao','uplingbao','downlingbao'].map(declaration);
  const manual = source.match(/doit\["一键整理"\] = (async function \(\) \{[\s\S]*?\n  \})/)[1];
  runInNewContext(functions.join('\n') + '\nconst shouldReplace=' + source.slice(predicate, source.indexOf('\n}', predicate) + 2)
    + '; params=initParams(); timeLock=0; manual=' + manual, host);
  const worker = testWorker({callShark: async (_, path, data) => ({data: await local.request(path, data)})});
  const ctx = worker.nativeCtx();
  worker.nativeCtx = () => ({ ...ctx, log() {}, noteAction() {} });
  worker.sharkConfigProvider = () => ({[pluginId]: { enabled:true, rule }});
  const click = () => Promise.all([host.manual(), worker.organizeLingbao()]);
  async function check(lock, length) {
    await settle();
    assert.equal(Boolean(host.timeLock), lock);
    assert.equal(worker.lingbaoPanelLocked, lock);
    assert.deepEqual(local.trace, original.trace);
    assert.equal(local.trace.length, length);
  }
  function release(index, failure) {
    original.release(index, failure);
    local.release(index, failure);
  }
  const first = click(), second = click();
  await check(false, 2); // both buttons have submitted their pre-reads
  release(1);
  await check(true, 3);
  release(2);
  await check(true, 4); // normal unequip is pending
  let otherEquipmentRan = false;
  const otherEquipment = withMagicEquipment(worker.cgi, async () => { otherEquipmentRan = true; });
  assert.equal((await click())[1].actions, 0);
  release(3);
  await check(true, 5); // normal equip is pending
  assert.equal((await click())[1].actions, 0);
  const other = testWorker({callShark: () => ({ data:{ecode:0} })});
  other.session.qq = 'another-owner';
  assert.equal((await other.organizeLingbao()).actions, 1);
  release(4);
  await check(true, 6); // second invocation is waiting for its next pool read
  release(0);
  await check(true, 7); // pre-admitted first invocation enters despite timeLock=1
  for (const index of [6,7]) {
    release(index);
    await check(true, index + 2);
  }
  release(8);
  assert.equal((await first)[1].actions, 4);
  await check(false, 9); // one completion clears the bit while the other is pending
  assert.equal(worker.lingbaoInFlight, 1);
  assert.equal(otherEquipmentRan, false);
  const third = click();
  await check(false, 10);
  release(5, {ecode:-1});
  assert.equal((await second)[1].actions, 5);
  await check(false, 10); // business failure returns without setting the bit again
  await otherEquipment;
  assert.equal(otherEquipmentRan, true); // third pre-read does not own equipment
  release(9, {ecode:-1});
  await third;
  await check(false, 10);
  assert.equal(worker.lingbaoInFlight, 0);
  assert.deepEqual(local.trace.filter(([, d]) => d.act !== 2010058).map(([, d]) => d),
    [{act:2010093,index:5},{act:2010092,heroindex:2,index:8}]);
  assert.deepEqual(local.bag.inventory, original.bag.inventory);
  assert.deepEqual(local.bag.inventory.map(row => row.heroIndex), [0,2]);
});

test('神铸和按钮预读允许重入，宿主截止点等待最后一次在途操作', async t => {
  let holdLottery = false, holdPool = false;
  const enteredLottery = Promise.withResolvers(), finishLottery = Promise.withResolvers();
  const preReads = [];
  const { worker, clock, calls, results } = lifecycle(t, { time_interval: 1, xzlb_cj: [1] }, async (_, data) => {
    if (data.act === 2291001 && holdLottery) {
      enteredLottery.resolve();
      await finishLottery.promise;
    }
    if (data.act === 2010058 && holdPool) {
      const gate = Promise.withResolvers();
      preReads.push(gate);
      await gate.promise;
    }
    return { ecode: 0, dailyTool: 1 };
  });
  await worker.checkSharkLingbao();
  const generation = worker.lingbaoRuleEpoch;
  holdPool = holdLottery = true;
  const first = worker.organizeLingbao();
  clock.now += 60000;
  const round = worker.checkSharkLingbao();
  await enteredLottery.promise;
  const second = worker.organizeLingbao();
  await new Promise(resolve => setImmediate(resolve));
  assert.equal(preReads.length, 2);
  assert.equal(worker.lingbaoInFlight, 3);
  assert.equal(worker.lingbaoPanelLocked, false);
  await worker.checkSharkLingbao();
  assert.equal(calls.length, 5); // only one automatic round entered
  holdPool = holdLottery = false;
  finishLottery.resolve();
  await round;
  clock.now = hostDue;
  await worker.checkSharkLingbao();
  assert.equal(worker.lingbaoRuleEpoch, generation);
  preReads[1].resolve();
  await second;
  await worker.checkSharkLingbao();
  assert.equal(worker.lingbaoInFlight, 1);
  assert.equal(worker.lingbaoRuleEpoch, generation);
  preReads[0].resolve();
  await first;
  await worker.checkSharkLingbao();
  assert.equal(worker.lingbaoRuleEpoch, generation + 1);
  assert.deepEqual(results.map(r => r.actions), [2,2,2]);
  assert.deepEqual(calls.map(([, d]) => d.act), [2291001,2010058,2010058,2291001,2010058,2010058,2291001,2010058]);
});
