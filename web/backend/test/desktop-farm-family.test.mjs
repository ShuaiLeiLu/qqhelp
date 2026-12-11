import assert from 'node:assert/strict';
import test from 'node:test';
import { CgiClient } from '../src/qq/cgi.ts';
import { desktopFarmFamilyPhase, runDesktopFarmFamily } from '../src/workers/modules/desktopFarmFamily.ts';

const beforeTree = Date.parse('2026-12-07T02:59:59Z') / 1000;
const afterTree = beforeTree + 1;
const response = (data) => ({ ok: data?.ecode != null && Number(data.ecode) === 0, data, raw: JSON.stringify(data), message: '' });
const success = (fields = {}) => ({ ecode: 0, ...fields });
const memberHome = success({ family: { lv: 2, shop_lv: 3, curr_num: 52 },
  my: { level: 2, sign_ts: beforeTree - 86400, contribution: 60 } });

test('家族推荐到入族后日常经 CGI 客户端派发全部十八个动作', async () => {
  const qq = '900001';
  const uId = '80000000000000009';
  const member = '80000000000000011';
  const steps = [
    ['act=indexteam'], ['act=index', {}, { recommend: [
      { family_id: 80, lv: 1801439850948190n, memNum: 9007199254740995n },
      { family_id: 9007199254741073n, lv: 1801439850948190n, memNum: 9007199254740994n },
    ] }],
    ['act=myapply', {}, { myrecord: [{ id: 9007199254741063n, status: '$2', apply_ts: afterTree - 90000 }] }],
    ['act=applycancel', { id: '71' }], ['act=applyconfirm', { id: '71' }], ['act=apply', { id: '81' }],
    ['act=indexteam'], ['act=index', {}, { ...memberHome, family_lv: 0,
      family: { ...memberHome.family, shop_lv: 9007199254740995n }, my: { ...memberHome.my, contribution: 9007199254740993n } }],
    ['act=manager&manager_type=look', {}, { member: [{ uin: member, level: 5, status: 0, day_contribution_ts: 1 }] }],
    ['act=manager&manager_type=modify', { member, id: '6' }],
    ['act=familyapply', {}, { record: [{ QQ: 900501, farm_lv: '$31' }, { QQ: 9007199254740993n, farm_lv: '$32' }] }],
    ['act=check', { user: '9007199254740993', id: '1' }],
    ['act=sign&id=1'], ['act=task&task_type=query', {}, { task: [
      { bit: 0, needNum: 9007199254740993n, compeleted_num: 9007199254740992n },
      { bit: 0, needNum: 9007199254740993n, compeleted_num: 9007199254740993n },
    ] }],
    ['act=task&task_type=exchange', { draw_id: '2' }],
    ['act=shop&shop_type=query', {}, { daily_shop_draw: 7, conf: [2, 1, 1], gifts: [
      { type: 37, id: 274 }, { type: 4294967333, id: 274 }, { type: 37, id: 9007199254741266n },
    ] }],
    ['act=shop&shop_type=exchange', { draw_id: '3' }],
    ['act=shaketree&shake_type=query', {}, { shake_num: 9007199254740992n, max_hongbaoNum: 9007199254740993n, shake_ts: 1 }],
    ['act=shaketree&shake_type=exchange'],
    ['act=shopindex', {}, { xianbi: 10, pool_price: [5], ts: [0], pool_gift: [{ id: 2304, name: '科技点' }] }],
    ['act=shopbuy', { id: '1' }],
  ];
  const observed = [];
  const cgi = new CgiClient({ qq, uId, now: Date.now, gtk: () => '', async fetch(raw, init) {
    const url = new URL(raw);
    const form = new URLSearchParams(init.body);
    const query = steps[observed.length];
    observed.push([url.pathname, url.search.slice(1), form.get('uinY'), form.get('uIdx'),
      Object.fromEntries([...form].filter(([key]) => ['user', 'member', 'id', 'draw_id'].includes(key)))]);
    return new Response(JSON.stringify(success(query?.[2]), (_, value) =>
      typeof value === 'bigint' ? JSON.rawJSON(value.toString()) : value));
  } });
  await runDesktopFarmFamily({ cgi, qq, now: () => afterTree, active: () => true, onAction() {},
    options: { autoJoinFamily: true, autoOutFamily: true, autoAcceptFamily: true, autoFamilySignJs: true,
      jzExchange: true, jzExchangeItem: '红色营养液', familyXianBiExchange: ['科技点'] } });
  assert.deepEqual(observed, steps.map(([query, fields = {}]) => [
    '/cgi-bin/cgi_farm_family' + (['act=shopindex', 'act=shopbuy'].includes(query) ? '_battle' : ''),
    query, qq, uId, fields,
  ]));
});

async function run({ fixtures, settings, now = afterTree, active = () => true }) {
  const calls = [];
  const actions = [];
  const notices = [];
  const get = async (action, args) => {
    calls.push([action, args]);
    const fixture = fixtures[action];
    return response(typeof fixture === 'function' ? fixture(args) : fixture ?? success());
  };
  const stopped = await runDesktopFarmFamily({
    cgi: { readFarmFamilyTeam: () => get('indexteam', {}), callNC: get, callNCOnce: get },
    options: { familyXianBiExchange: [], ...settings },
    qq: '900001', now: typeof now === 'function' ? now : () => now, active, onAction: (label) => actions.push(label),
    onNotice: message => notices.push(message),
  });
  return { calls, stopped, actions, notices };
}

test('家族申请先处理过期和已拒记录，再向实际未满的推荐家族申请', async () => {
  const { calls, actions, notices } = await run({ settings: { autoJoinFamily: true, autoFamilySignJs: true }, fixtures: {
    NCJZHome: success({ recommend: [
      { family_id: 80, lv: 0, memNum: 45 }, { family_id: 83, name: '青山', lv: 0, memNum: 44 },
      { family_id: 87, lv: 3, memNum: 59 }, { family_id: 91, lv: 1, memNum: 42 },
    ] }),
    NCJZMyJoin: success({ myrecord: [
      { id: 71, family_name: '秋林', status: 1, apply_ts: afterTree - 25 * 3600 },
      { id: 72, family_name: '春田', status: 2, apply_ts: afterTree - 24 * 3600 },
    ] }),
    NCJZJoin: ({ id }) => id === '87' ? { ecode: -1, direction: '已经达到最大申请数量' } : success({ direction: '已经达到最大申请数量' }),
  } });
  assert.deepEqual(calls, [
    ['indexteam', {}], ['NCJZHome', {}], ['NCJZMyJoin', {}], ['NCJZCancelJoin', { id: '71' }],
    ['NCJZNOJoin', { id: '72' }], ['NCJZJoin', { id: '83' }], ['NCJZJoin', { id: '87' }],
  ]);
  assert.deepEqual(actions, ['取消申请加入【秋林】家族 理由：申请超过24小时未通过',
    '申请加入【春田】家族被拒绝', '申请加入【青山】家族成功，等待审批']);
  assert.deepEqual(notices, ['已经申请了5个家族，等待审批']);
});

test('申请列表明确拒绝后按初始零条检查推荐家族，未确认回包停止', async () => {
  for (const [response, expected] of [
    [{ ecode: -3 }, [['NCJZJoin', { id: '83' }]]],
    [{ ecode: -10000 }, []], [{}, []], [success(), []],
  ]) {
    const { calls } = await run({ settings: { autoJoinFamily: true }, fixtures: {
      NCJZHome: success({ recommend: [{ family_id: 83, lv: 1, memNum: 49 }] }),
      NCJZMyJoin: response,
      NCJZJoin: { ecode: -1, direction: '已经达到最大申请数量' },
    } });
    assert.deepEqual(calls, [['indexteam', {}], ['NCJZHome', {}], ['NCJZMyJoin', {}], ...expected]);
  }
});

test('等待家族审批时最多再读十一轮，已满五条申请时不再提交', async () => {
  const { calls } = await run({ settings: { autoJoinFamily: true }, fixtures: {
    NCJZHome: success({ recommend: [{ family_id: 80, lv: 1, memNum: 49 }] }),
    NCJZMyJoin: success({ myrecord: Array.from({ length: 5 }, (_, index) => ({ id: index + 1,
      status: 1, apply_ts: afterTree - 3600 })) }),
  } });
  assert.deepEqual(calls.map(([action]) => action), Array.from({ length: 12 }, () =>
    ['indexteam', 'NCJZHome', 'NCJZMyJoin']).flat());
});

test('首轮申请记录读完后停工，已排队的重读不再访问家族首页', async () => {
  let working = true;
  const { calls } = await run({ active: () => working, settings: { autoJoinFamily: true }, fixtures: {
    NCJZHome: success({ recommend: [] }),
    NCJZMyJoin: () => {
      setImmediate(() => { working = false; });
      return success({ myrecord: [] });
    },
  } });
  assert.deepEqual(calls.map(([action]) => action), ['indexteam', 'NCJZHome', 'NCJZMyJoin']);
});

test('家族管理使用原版权限、贡献时点、申请等级及完整账号编号', async () => {
  const thirdDay = afterTree - 3 * 86400;
  const fixtures = {
    NCJZHome: memberHome,
    NCJZMemberList: success({ member: [
      { uin: '900001', status: 0, level: 5, day_contribution_ts: thirdDay },
      { uin: '900002', status: 0, level: 5, day_contribution_ts: thirdDay + 1 },
      { uin: '900003', status: 1, level: 5, day_contribution_ts: thirdDay },
      { uin: '900004', status: 0, level: 3, day_contribution_ts: thirdDay },
      { uin: '900005', status: '00', level: 5, day_contribution_ts: thirdDay },
      { uin: '900006', status: '-0', level: 5, day_contribution_ts: thirdDay },
      { uin: '80000000000000009', status: '0', level: 5, day_contribution_ts: thirdDay },
    ] }),
    NCJZAcceptList: success({ record: [{ QQ: 910049, farm_lv: 49 }, { QQ: 910050, farm_lv: 50, nick: '青禾' },
      { QQ: '80000000000000010', farm_lv: 65 }, { QQ: 910051, farm_lv: 60 }] }),
    NCJZAccept: ({ user }) => ({ ecode: user.endsWith('010') ? -4 : 0, direction: '已到达当前人口上限' }),
  };
  const settings = { autoOutFamily: true, autoAcceptFamily: true };
  const { calls, actions } = await run({ fixtures, settings });
  assert.deepEqual(actions.filter(label => label.startsWith('审批[')), ['审批[青禾]的家族申请']);
  assert.deepEqual(calls, [
    ['indexteam', {}], ['NCJZHome', {}], ['NCJZMemberList', {}], ['NCJZMemberOut', { member: '80000000000000009', id: 6 }],
    ['NCJZAcceptList', {}], ['NCJZAccept', { user: '910050', id: 1 }], ['NCJZAccept', { user: '80000000000000010', id: 1 }],
    ['NCJZTaskList', {}], ['NCJZTreeHome', {}],
  ]);
  const ordinary = await run({ fixtures: { ...fixtures, NCJZHome: { ...memberHome, my: { level: 5 } } }, settings });
  assert.deepEqual(ordinary.calls.map(([action]) => action), ['indexteam', 'NCJZHome', 'NCJZTaskList', 'NCJZTreeHome']);
});

test('家族日常使用一基槽号、贡献商品编码、摇钱树时点与仙币余额', async () => {
  const fixtures = {
    NCJZHome: memberHome,
    NCJZTaskList: success({ task: [{ bit: 1, needNum: 1, compeleted_num: 1 }, { bit: 0, needNum: 2, compeleted_num: 1 },
      { bit: '0', needNum: 3, compeleted_num: 3, taskid: 777 }] }),
    NCJZShopList: success({ daily_shop_draw: 7, conf: [1, 50, 70, 60], gifts: [
      { type: 37, id: 275 }, { type: 37, id: 274, name: '红色营养液', num: '3' },
      { type: 37, id: 276 }, { type: 37, id: 276, name: '白色营养液', num: 1 },
    ] }),
    NCJZShopGift: ({ draw_id }) => draw_id === 4 ? { ecode: -1 } : success(),
    NCJZTreeHome: success({ shake_num: 1, max_hongbaoNum: 2, shake_ts: afterTree - 86400 }),
    NCJZXBHome: success({ xianbi: 12, pool_price: [5, 6, 7, 8], ts: [1, 0, 0, 0], pool_gift: [
      { id: 2304, name: '科技点' }, { id: 2145, name: '星星石', num: '3' }, { id: 2412, name: '黑魔晶' }, { id: 7, name: '特级经验种子' },
    ] }),
  };
  const settings = { autoFamilySignJs: true, jzExchange: true, jzExchangeItem: '红色&白色营养液',
    familyXianBiExchange: ['科技点', '星星石', '黑魔晶'] };
  assert.equal(desktopFarmFamilyPhase(beforeTree), '2026-12-07-00');
  assert.equal(desktopFarmFamilyPhase(afterTree), '2026-12-07-11');
  const { calls, actions } = await run({ settings, fixtures });
  assert.deepEqual(actions.filter(label => label.startsWith('在家族商店兑换')), ['在家族商店兑换红色营养液×3 贡献-50']);
  assert.equal(actions[0], '家族签到成功：签到进度+1 个人贡献+10');
  assert.deepEqual(actions.filter(label => label.startsWith('家族仙币商店兑换')), ['家族仙币商店兑换：星星石[2145]×3 仙币-6 剩余仙币：6']);
  assert.deepEqual(calls, [
    ['indexteam', {}], ['NCJZHome', {}], ['NCJZSign', {}], ['NCJZTaskList', {}], ['NCJZTaskGift', { draw_id: 3 }],
    ['NCJZShopList', {}], ['NCJZShopGift', { draw_id: 2 }], ['NCJZShopGift', { draw_id: 4 }],
    ['NCJZTreeHome', {}], ['NCJZTreeGift', {}], ['NCJZXBHome', {}], ['NCJZXBExchange', { id: 2 }],
  ]);
  const early = await run({ settings: { ...settings, closeLoginSign: true }, fixtures, now: beforeTree });
  assert.equal(early.calls.some(([name]) => name === 'NCJZTreeHome' || name === 'NCJZSign'), false);
  const uncertain = await run({ settings, fixtures: { ...fixtures, NCJZTaskGift: null,
    NCJZSign: () => ({ unexpected: true }) } });
  assert.deepEqual(uncertain.calls.map(([name]) => name), ['indexteam', 'NCJZHome', 'NCJZSign']);
  assert.ok(uncertain.stopped);
  assert.deepEqual(uncertain.actions, []);
});

test('成员列表回包跨过午夜后按签到时的日期判断，仍受农场和家族两个开关控制', async () => {
  const midnight = Date.parse('2026-12-07T16:00:00Z') / 1000;
  for (const [family, closed, expected] of [[true, false, true], [false, false, false], [true, true, false]]) {
    let clock = midnight - 1;
    const { calls } = await run({
      settings: { autoOutFamily: true, autoFamilySignJs: family, closeLoginSign: closed },
      now: () => clock,
      fixtures: {
        NCJZHome: { ...memberHome, my: { ...memberHome.my, sign_ts: clock } },
        NCJZMemberList: () => { clock = midnight; return success({ member: [] }); },
      },
    });
    assert.equal(calls.some(([action]) => action === 'NCJZSign'), expected);
    assert.ok(calls.some(([action]) => action === 'NCJZTaskList'));
  }
});

test('签到读取嵌套的个人时间，缺失时按零处理', async () => {
  for (const [my, expected] of [[{}, true], [{ sign_ts: null }, true], [{ sign_ts: beforeTree }, false]]) {
    const { calls } = await run({ now: beforeTree, settings: { autoFamilySignJs: true }, fixtures: {
      NCJZHome: { ...memberHome, my, my_sign_ts: beforeTree, 'my.sign_ts': beforeTree },
    } });
    assert.equal(calls.some(([action]) => action === 'NCJZSign'), expected);
  }
});

test('清理按逐个成员的当前时钟判断三天，首页已满员时本轮跳过审批', async () => {
  let clock = afterTree;
  const member = (uin, offset) => ({ uin, level: 5, status: 0, day_contribution_ts: afterTree - 3 * 86400 + offset });
  const { calls } = await run({
    settings: { autoOutFamily: true, autoAcceptFamily: true }, now: () => clock,
    fixtures: {
      NCJZHome: { ...memberHome, family: { ...memberHome.family, curr_num: 55 } },
      NCJZMemberList: success({ member: [member('900002', 0), member('900003', 1), member('900004', 3)] }),
      NCJZMemberOut: () => { clock++; return success(); },
    },
  });
  assert.deepEqual(calls.filter(([name]) => name === 'NCJZMemberOut').map(([, args]) => args.member), ['900002', '900003']);
  assert.equal(calls.some(([name]) => name === 'NCJZAcceptList'), false);
});

test('逐条处理申请时达到二十五整小时才撤回，同条已拒申请随后确认', async () => {
  let clock = afterTree;
  let listed = false;
  const { calls } = await run({ now: () => clock, settings: { autoJoinFamily: true }, fixtures: {
    NCJZHome: () => listed ? success({ family: { lv: 0 } }) : success({ recommend: [] }),
    NCJZMyJoin: () => {
      listed = true;
      return success({ myrecord: [
        { id: 71, status: 1, apply_ts: afterTree - 25 * 3600 },
        { id: 72, status: 2, apply_ts: afterTree - 25 * 3600 + 1 },
        { id: 73, status: 1, apply_ts: afterTree - 25 * 3600 + 3 },
        { id: 4294967295, status: 4294967298 },
      ] });
    },
    NCJZCancelJoin: () => { clock++; return success(); },
  } });
  assert.deepEqual(calls.filter(([action]) => action === 'NCJZCancelJoin' || action === 'NCJZNOJoin'), [
    ['NCJZCancelJoin', { id: '71' }], ['NCJZCancelJoin', { id: '72' }], ['NCJZNOJoin', { id: '72' }],
    ['NCJZCancelJoin', { id: '-1' }],
  ]);
});

test('家族贡献兑换以商店首页次数判断各级上限，按配置逐槽检查贡献', async () => {
  const settings = { jzExchange: true, jzExchangeItem: '黄色&白色营养液' };
  for (const [level, cap] of [[0, 3], [1, 3], [2, 5], [3, 8], [4, 12], [5, 16], [6, 20], [7, 3]]) {
    for (const count of [cap - 1, cap]) {
      const { calls } = await run({ settings, now: beforeTree, fixtures: {
        NCJZHome: { ...memberHome, family: { ...memberHome.family, shop_lv: level },
          my: { ...memberHome.my, contribution: 50 } },
        NCJZShopList: success({ daily_shop_draw: count, conf: [1, 50, 51, 50],
          gifts: [274, 275, 276, 276].map(id => ({ type: 37, id })) }),
      } });
      assert.deepEqual(calls.filter(([name]) => name === 'NCJZShopGift').map(([, args]) => args.draw_id),
        count === cap ? [] : [2, 4], 'shop level ' + level + ', count ' + count);
    }
  }
});

test('摇钱树分别检查十一点入口、剩余次数和是否同一游戏日', async () => {
  const midnight = Date.parse('2026-12-06T16:00:00Z') / 1000;
  for (const [now, used, stamp, expected] of [
    [beforeTree, 0, midnight - 1, []],
    [afterTree, 2, midnight - 1, ['NCJZTreeHome']],
    [afterTree, 1, midnight, ['NCJZTreeHome']],
    [afterTree, 1, midnight - 1, ['NCJZTreeHome', 'NCJZTreeGift']],
    [afterTree, 1, midnight + 86400, ['NCJZTreeHome', 'NCJZTreeGift']],
    [afterTree, undefined, undefined, ['NCJZTreeHome', 'NCJZTreeGift']],
    [afterTree, '$2', undefined, ['NCJZTreeHome']],
    [afterTree, 1, midnight + 86399, ['NCJZTreeHome']],
  ]) {
    const { calls } = await run({ now, settings: { autoJoinFamily: true }, fixtures: {
      NCJZHome: memberHome, NCJZTreeHome: success({ shake_num: used, max_hongbaoNum: 2, shake_ts: stamp }),
    } });
    assert.deepEqual(calls.map(([name]) => name).filter(name => name.startsWith('NCJZTree')), expected);
  }
});

test('仙币商店接受负数和零货架标记，拒绝回包后沿用已预扣预算', async () => {
  const { calls, actions } = await run({ settings: { familyXianBiExchange: ['科技点'] }, fixtures: {
    NCJZHome: memberHome,
    NCJZXBHome: success({ xianbi: 10, pool_price: [10, 10, 6, 5, 4], ts: [1, null, '-1', 0, 0],
      pool_gift: Array(5).fill({ id: 2304, name: '科技点', num: 1 }) }),
    NCJZXBExchange: ({ id }) => id === 3 ? { ecode: -3 } : success(),
  } });
  assert.deepEqual(calls.filter(([name]) => name === 'NCJZXBExchange').map(([, args]) => args.id), [3, 5]);
  assert.deepEqual(actions, ['家族仙币商店兑换：科技点[2304]×1 仙币-4 剩余仙币：0']);
});

test('仙币兑换逐个检查命中的职业和部位，并沿用货架编号及余额', async () => {
  const names = ['精良战士剑与戒指', '精良战士史诗狂战戒指', '精良战士斧', '精良战士戒指'];
  const fixtures = {
    NCJZHome: memberHome,
    NCJZXBHome: success({ xianbi: 2, pool_price: [1, 1, 1, 1], ts: [0, 0, 0, 0],
      pool_gift: names.map(name => ({ id: 2304, name })) }),
  };
  for (const [parts, slots] of [
    [['精良战士长剑', '精良战士戒指'], [1, 3]],
    [['精良战士戒指', '史诗狂战戒指'], [2, 3]],
    [['精良战士长剑'], [3]],
  ]) {
    const { calls } = await run({ fixtures, settings: { familyXianBiExchange: ['科技点', ...parts] } });
    assert.deepEqual(calls.filter(([action]) => action === 'NCJZXBExchange').map(([, args]) => args.id), slots);
  }
});

test('摇钱树首页和处理回包分别比较成功码，成功时只记录原版固定提示', async () => {
  for (const [homeCode, resultCode, sent, logged] of [
    ['00', 0, false, false], [0, '-0', true, false], ['0', -1, true, false], [0, '0', true, true],
  ]) {
    const { calls, actions } = await run({ settings: { autoJoinFamily: true }, fixtures: {
      NCJZHome: memberHome,
      NCJZTreeHome: { ecode: homeCode, shake_num: 0, max_hongbaoNum: 1, shake_ts: afterTree - 86400 },
      NCJZTreeGift: { ecode: resultCode, pkg: [{ name: '金币', num: 8 }] },
    } });
    assert.equal(calls.some(([name]) => name === 'NCJZTreeGift'), sent);
    assert.deepEqual(actions, logged ? ['自动处理家族[摇钱树]'] : []);
  }
});

test('家族任务按原槽号领奖，仅认可数值零或文本 0，明确拒绝后继续下一槽', async () => {
  const task = (bit, completed = 3) => ({ bit, needNum: 3, compeleted_num: completed, taskid: 91 });
  const { calls, actions } = await run({ settings: { autoJoinFamily: true }, now: beforeTree, fixtures: {
    NCJZHome: memberHome,
    NCJZTaskList: success({ task: [task('00'), task('0'), task('-0'), task(0, 2), task(1), task(0, 4)] }),
    NCJZTaskGift: ({ draw_id }) => draw_id === 2 ? { ecode: -1 } : success(),
  } });
  assert.deepEqual(calls.filter(([name]) => name === 'NCJZTaskGift'), [
    ['NCJZTaskGift', { draw_id: 2 }], ['NCJZTaskGift', { draw_id: 6 }],
  ]);
  assert.deepEqual(actions, ['完成家族【任务6】并领取奖励']);
});
