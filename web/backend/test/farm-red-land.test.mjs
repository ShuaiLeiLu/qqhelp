import assert from 'node:assert/strict';
import test from 'node:test';
import { FARM_DEFAULTS } from '../src/config.ts';
import { CgiClient } from '../src/qq/cgi.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const offer = { level: 28, money: 500, place: 17 };
async function run({ size = 18, level = 28, money = 500, exp, bitmap2 = 0, terms = offer, raw = '', crystal,
  expand = false, available = 1, confirmation = { code: 1 }, logs = [], trackRefresh = false,
  vipSlots = 0, vipColor = 0, expiresAt = 0, bitmap = 0, cgi } = {}) {
  const calls = [];
  const repeating = crystal === 'OpenBlueLand' || crystal === 'OpenBlackGoldLand';
  const plots = Array.from({ length: size }, (_, i) => ({ a: 1, b: 1, bitmap,
    bitmap2: Array.isArray(bitmap2) ? bitmap2[i % bitmap2.length] : bitmap2 }));
  const context = {
    farm: { ...FARM_DEFAULTS, openLand: expand, openRedLand: !expand && !crystal, myHelp: false,
      openBlueLand: crystal === 'OpenBlueLand', openBlackGoldLand: crystal === 'OpenBlackGoldLand',
      openBlackLand: crystal === 'OpenBlackLand', openGlodLand: crystal === 'OpenGoldLand',
      openPurpleLand: crystal === 'OpenPurpleLand' },
    rawFarmIndex: { user: { money, exp, coupon: 75, last_t: expiresAt }, farmlandStatus: plots,
      newland: Array.from({ length: vipSlots }, () => ({ bitmap: vipColor, bitmap2: 99 })) },
    farmLevel: level, nowSec: () => 100, log: (_domain, message) => logs.push(message), noteAction() {},
    gamedata: { crop: id => id === 45 ? { id, name: '测试作物' } : undefined },
    refreshFarmAfterLandChange: repeating || trackRefresh ? async () => {
      calls.push('GetMyFarm');
      return { farmlandStatus: plots };
    } : undefined,
    cgi: cgi ?? {
      async callNC(action, params) {
        calls.push(action);
        if (crystal) assert.deepEqual(params, { op: 0 });
        if (repeating && available-- <= 0) return { ok: true, data: { ecode: 1 }, raw };
        return { ok: true, data: terms, raw };
      },
      async callNCOnce(action, params) {
        calls.push(action);
        assert.deepEqual(params, expand ? {} : crystal ? { op: 1 } : { confirm: 1 });
        return { ok: true, data: confirmation, raw: '' };
      },
    },
  };
  await new FarmEngine().runLandDevelopment(context, () => true);
  return calls;
}

test('六色土地从农场升级入口提交原版报价与确认表单', async () => {
  for (const [crystal, bitmap2, suffix] of [
    [undefined, 0, ''], ['OpenBlackLand', 1, '_black'], ['OpenGoldLand', 2, '_gold_land'],
    ['OpenPurpleLand', 4, '_zi'], ['OpenBlueLand', 8, '_lan'], ['OpenBlackGoldLand', 16, '_newblack'],
  ]) {
    const requests = [];
    const cgi = new CgiClient({
      now: () => 100_000, gtk: () => '',
      async fetch(url, init) {
        const { host, pathname } = new URL(url);
        const form = new URLSearchParams(init.body);
        requests.push([host, pathname, form.get('op'), form.get('confirm'), form.get('place')]);
        const reply = requests.length === 1 ? { ...offer, code: 1, cd: 0, coupon: 75, ecode: 0 }
          : requests.length === 2 ? { code: 1, ecode: 0 } : { ecode: 1 };
        return Response.json(reply);
      },
    });
    await run({ crystal, bitmap2, level: 40, cgi });
    const path = '/cgi-bin/cgi_farm_upgrade' + suffix;
    const quote = ['farm.qzone.qq.com', path, crystal ? '0' : null, null, null];
    const confirm = ['farm.qzone.qq.com', path, crystal ? '1' : null, crystal ? null : '1', null];
    assert.deepEqual(requests, bitmap2 >= 8 ? [quote, confirm, quote] : [quote, confirm]);
  }
});

test('黑地升级后回读主页，以新地色和余额决定金地升级', async () => {
  const plots = (bitmap2) => [{ a: 1, b: 1, bitmap2 }];
  for (const remaining of [499, 500]) {
    const calls = [];
    const context = {
      farm: { ...FARM_DEFAULTS, openLand: false, openRedLand: false, openBlackLand: true, openGlodLand: true, myHelp: false },
      rawFarmIndex: { user: { money: 500 }, farmlandStatus: plots(1) },
      farmLevel: 40, nowSec: () => 100, log() {}, noteAction() {},
      refreshFarmAfterLandChange: async () => {
        calls.push('GetMyFarm');
        return { farmlandStatus: plots(2), user: { money: remaining } };
      },
      cgi: {
        async callNC(action) {
          calls.push(action + ':0');
          return { ok: true, data: { code: 1, level: 40, money: 500, place: 0, cd: 0 } };
        },
        async callNCOnce(action) {
          calls.push(action + ':1');
          return { ok: true, data: { code: 1 } };
        },
      },
    };
    await new FarmEngine().runLandDevelopment(context, () => true);
    const expected = ['OpenBlackLand:0', 'OpenBlackLand:1', 'GetMyFarm', 'OpenGoldLand:0'];
    if (remaining === 500) expected.push('OpenGoldLand:1', 'GetMyFarm');
    assert.deepEqual(calls, expected);
  }
});

test('扩地回读按最新经验跨过 40 级门槛，再判断同轮黑地报价', async () => {
  for (const [exp, reportedLevel, expected] of [
    [163999, 39, []], [164000, 39, ['OpenBlackLand']],
    ['0', 40, []], [undefined, 40, ['OpenBlackLand']],
  ]) {
    const calls = [];
    const plots = [{ a: 1, b: 1, bitmap2: 1 }];
    const ctx = {
      farm: { ...FARM_DEFAULTS, openLand: true, openRedLand: false, openBlackLand: true, myHelp: false },
      rawFarmIndex: { user: { money: 500 }, farmlandStatus: plots }, farmLevel: 39, nowSec: () => 100,
      log() {}, noteAction() {},
      refreshFarmAfterLandChange: async () => {
        calls.push('GetMyFarm');
        return { farmlandStatus: plots, user: { exp, level: reportedLevel, money: 400 } };
      },
      cgi: {
        async callNC(action) {
          calls.push(action);
          return { ok: true, data: action === 'CheckNewLand' ? { code: 1, level: 1, money: 100 } : { code: 0 } };
        },
        async callNCOnce(action) { calls.push(action); return { ok: true, data: { code: 1 } }; },
      },
    };
    await new FarmEngine().runLandDevelopment(ctx, () => true);
    assert.deepEqual(calls, ['CheckNewLand', 'OpenLand', 'GetMyFarm', ...expected]);
  }
});

test('普通扩地在 24 块时改查经验，30 块时跳过报价', async () => {
  const request = { expand: true, terms: { code: 1, level: 28, money: 500 } };
  for (const change of [{ size: 23, exp: 0 }, { size: 24, level: 1, exp: 28 }, { size: 29, exp: 29 }]) {
    assert.deepEqual(await run({ ...request, ...change }), ['CheckNewLand', 'OpenLand']);
  }
  for (const change of [{ size: 23, level: 27, exp: 100 }, { size: 24, exp: 27 }, { size: 24 },
    { money: 499 }, { terms: { ...request.terms, code: 0 } }]) {
    assert.deepEqual(await run({ ...request, ...change }), ['CheckNewLand']);
  }
  assert.deepEqual(await run({ ...request, size: 30 }), []);
});

test('升红地前检查等级、地块数和现有土地颜色', async () => {
  for (const scenario of [{ size: 17 }, { level: 27 }, { bitmap2: 1 }]) assert.deepEqual(await run(scenario), []);
});

test('双地块的黑、金、紫晶升级报价与原版指令的地色组合一致', async () => {
  // Each matrix was read at the original client's quote/exit branches at level 40.
  // Rows select the first plot, columns the second, both in the order below.
  const colors = [0, 1, 2, 4, 8, 16, 32];
  for (const [crystal, matrix] of [
    ['OpenBlackLand', ['0100000', '1111111', '0100000', '0100000', '0100000', '0100000', '0100000']],
    ['OpenGoldLand', ['0011000', '0011000', '1111111', '1110111', '0011000', '0011000', '0011000']],
    ['OpenPurpleLand', ['0001111', '0001111', '0001111', '1111111', '1111000', '1111000', '1111000']],
  ]) {
    for (const [i, first] of colors.entries()) {
      for (const [j, second] of colors.entries()) {
        const calls = await run({ size: 2, level: 40, bitmap2: [first, second], crystal, terms: { code: 0 } });
        assert.deepEqual(calls, matrix[i][j] === '1' ? [crystal] : [], `${crystal} [${first}, ${second}]`);
      }
    }
  }
});

test('有效会员地的 bitmap 参与各色土地报价，过期时排除', async () => {
  const options = { size: 17, bitmap2: 1, vipSlots: 1, expiresAt: 101 };
  assert.deepEqual(await run(options), ['CheckNewRedLand', 'OpenRedLand']);
  assert.deepEqual(await run({ ...options, vipColor: 1 }), []);
  assert.deepEqual(await run({ ...options, expiresAt: 100 }), []);
  for (const [crystal, vipColor] of [
    ['OpenBlackLand', 1], ['OpenGoldLand', 2], ['OpenPurpleLand', 4],
    ['OpenBlueLand', 8], ['OpenBlackGoldLand', 16],
  ]) {
    const settings = { ...options, level: 40, bitmap2: 0, vipColor, crystal, terms: { code: 0, ecode: 1 } };
    assert.deepEqual(await run(settings), [crystal]);
    assert.deepEqual(await run({ ...settings, expiresAt: 100 }), []);
  }
});

test('普通地缺少地色时忽略 bitmap，只有有效会员地的 bitmap 能触发晶地报价', async () => {
  for (const [crystal, bitmap] of [['OpenBlueLand', 8], ['OpenBlackGoldLand', 16]]) {
    const options = { crystal, bitmap, bitmap2: null, level: 40, terms: { ecode: 1 } };
    assert.deepEqual(await run(options), []);
    assert.deepEqual(await run({ ...options, vipSlots: 1, vipColor: bitmap, expiresAt: 101 }), [crystal]);
  }
});

test('普通扩地用有效会员地和普通地的合计数判断等级、经验和满地', async () => {
  for (const [size, vipSlots, expiresAt, expected] of [
    [23, 1, 101, ['CheckNewLand']], [23, 1, 100, ['CheckNewLand', 'OpenLand']],
    [29, 1, 101, []], [30, 1, 101, ['CheckNewLand']], [30, 1, 100, []],
  ]) {
    assert.deepEqual(await run({ size, vipSlots, expiresAt, expand: true, level: 40, exp: 10,
      terms: { code: 1, level: 28, money: 500 } }), expected);
  }
});

test('没有已缓存的账号等级时，首次扩地从当前首页取等级，24 块起直接比较经验', async () => {
  const terms = { code: 1, level: 28, money: 500 };
  for (const [size, exp, expected] of [
    [23, 81199, ['CheckNewLand']], [23, 81200, ['CheckNewLand', 'OpenLand']],
    [24, 27, ['CheckNewLand']], [24, 28, ['CheckNewLand', 'OpenLand']], [30, 81200, []],
  ]) {
    assert.deepEqual(await run({ size, exp, level: null, terms, expand: true }), expected);
  }
});

test('普通扩地条件不足时按地块数显示等级或经验，报价被拒时不报资源不足', async () => {
  const terms = { code: 1, level: '28', money: '500' };
  for (const [size, level, exp, money, code, expected] of [
    [23, 27, 100, 500, 1, '扩地条件不足：要求：28级 金币：500'],
    [24, 40, 27, 500, 1, '扩地条件不足：要求：28经验 金币：500'],
    [24, 40, 28, 499, 1, '扩地条件不足：要求：28经验 金币：500'],
    [23, 27, 100, 499, 0, undefined],
  ]) {
    const logs = [];
    assert.deepEqual(await run({ expand: true, size, level, exp, money, terms: { ...terms, code }, logs, trackRefresh: true }),
      ['CheckNewLand']);
    assert.deepEqual(logs, expected ? [expected] : []);
  }
});

test('第 24 与第 25 块扩地分别读取报价和确认的结果码，按原报价记账并回读', async () => {
  for (const [size, code, expected] of [[23, -1, true], [24, -1, false], [24, 1, true]]) {
    const logs = [];
    const calls = await run({ expand: true, size, exp: 28, terms: { code: 1, level: 28, money: 500 },
      confirmation: { code, money: 1 }, trackRefresh: true, logs });
    assert.deepEqual(calls, ['CheckNewLand', 'OpenLand', 'GetMyFarm']);
    assert.deepEqual(logs, expected ? ['扩建土地成功 金币-500'] : []);
  }
});

test('第 25 块扩地按完整报价检查余额，确认时只保留报价的有符号低 32 位', async () => {
  const cost = 2 ** 32 + 500;
  const settings = { expand: true, size: 24, exp: 28, terms: { code: 1, level: 28, money: cost },
    confirmation: { code: 1, money: 7 }, trackRefresh: true };
  assert.deepEqual(await run({ ...settings, money: cost - 1 }), ['CheckNewLand']);
  const logs = [];
  assert.deepEqual(await run({ ...settings, money: cost, logs }), ['CheckNewLand', 'OpenLand', 'GetMyFarm']);
  assert.deepEqual(logs, ['扩建土地成功 金币-500']);
});

for (const [crystal, target] of [['OpenBlueLand', 16], ['OpenBlackGoldLand', 32]]) {
  test(crystal + ' 按等级、混合地色和查询回包决定是否确认', async () => {
    const eligible = { crystal, level: 40, bitmap2: target / 2, terms: { ecode: '0' } };
    for (const change of [{ level: 39 }, { bitmap2: target }, { bitmap2: 0 }]) {
      assert.deepEqual(await run({ ...eligible, ...change }), []);
    }
    for (const terms of [{ ecode: 1 }, {}]) assert.deepEqual(await run({ ...eligible, terms }), [crystal]);
    for (const bitmap2 of [target / 2, [0, target]]) {
      assert.deepEqual(await run({ ...eligible, bitmap2 }), [crystal, crystal, crystal, 'GetMyFarm']);
    }
    assert.deepEqual(await run({ ...eligible, available: 2 }),
      [crystal, crystal, crystal, crystal, crystal, 'GetMyFarm', 'GetMyFarm']);
  });
}

test('第二次晶地确认期间保存新设置后结束报价，两次已提交的升级仍各回读首页', async () => {
  for (const [act, color] of [['OpenBlueLand', 8], ['OpenBlackGoldLand', 16]]) {
    let writes = 0;
    const calls = [];
    const plots = Array.from({ length: 2 }, () => ({ a: 1, b: 1, bitmap2: color }));
    const ctx = {
      farm: { ...FARM_DEFAULTS, openLand: false, openRedLand: false, openBlueLand: act === 'OpenBlueLand',
        openBlackGoldLand: true, myHelp: false },
      farmLevel: 40, rawFarmIndex: { farmlandStatus: plots }, gamedata: { crop() {} }, nowSec: () => 100, log() {}, noteAction() {},
      canManageOwnLands: () => writes < 2,
      refreshFarmAfterLandChange: async () => { calls.push('首页'); return { farmlandStatus: plots }; },
      cgi: {
        async callNC(name, { op }) { calls.push([name, op]); return { ok: true, data: { ecode: 0 } }; },
        async callNCOnce(name, { op }) { calls.push([name, op]); writes++; return { ok: true, data: { code: 1 } }; },
      },
    };
    await new FarmEngine().runLandDevelopment(ctx, () => true);
    assert.deepEqual(calls, [[act, 0], [act, 1], [act, 0], [act, 1], '首页', '首页']);
  }
});

test('晶地报价持续有效时，确认次数最多等于本次首页显示的待升级地块', async () => {
  for (const [crystal, lower] of [['OpenBlueLand', 8], ['OpenBlackGoldLand', 16]]) {
    assert.deepEqual(await run({ crystal, level: 40, size: 2, bitmap2: [lower, lower * 2], available: 4, terms: { ecode: 0 } }),
      [crystal, crystal, crystal, 'GetMyFarm']);
    assert.deepEqual(await run({ crystal, level: 40, size: 2, bitmap2: lower, available: 4, terms: { ecode: 0 }, confirmation: {} }),
      [crystal, crystal, crystal, 'GetMyFarm']);
  }
});

test('晶地确认后关掉开关，已提交的两次首页回读仍执行', async () => {
  const calls = [];
  let writes = 0;
  let reads = 0;
  const plots = Array.from({ length: 3 }, () => ({ bitmap2: 8 }));
  const home = { user: { uId: '301', level: 40 }, farmlandStatus: plots };
  const session = { loggedIn: true, uId: '301', qq: '302', now: () => 100_000, gtk: () => '' };
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    farm: { ...FARM_DEFAULTS, openBlueLand: true, openBlackGoldLand: false }, session,
    ranchAuthRevision: 1, lastRawFarm: home, farmHomeRequestId: 0, farmEngine: new FarmEngine(), gamedata: {},
    configuredLandPlantRule() {}, configuredHelperRule() {}, noteAction() {}, log() {},
    rememberOwnFarmHome(snapshot) { this.lastRawFarm = snapshot; return true; },
  });
  worker.cgi = new CgiClient({ ...session, async fetch(url, init) {
    const path = new URL(url).pathname;
    const op = new URLSearchParams(init.body).get('op');
    calls.push([path, op]);
    if (path === '/cgi-bin/cgi_farm_index') {
      return Response.json(++reads === 1 ? { code: -1 } : home);
    }
    if (op === '1' && ++writes === 2) worker.farm = { ...worker.farm, openBlueLand: false };
    return Response.json({ ecode: 0, code: 1 });
  } });
  worker.cgi.setPacing(false);
  await worker.runDesktopFarmLandDevelopment('advanced', () => true);
  assert.deepEqual(calls, [
    ['/cgi-bin/cgi_farm_upgrade_lan', '0'], ['/cgi-bin/cgi_farm_upgrade_lan', '1'],
    ['/cgi-bin/cgi_farm_upgrade_lan', '0'], ['/cgi-bin/cgi_farm_upgrade_lan', '1'],
    ['/cgi-bin/cgi_farm_index', null], ['/cgi-bin/cgi_farm_index', null],
  ]);
});

test('两笔蓝晶确认后的最后一份首页决定是否接着查黑晶报价', async () => {
  for (const [firstExpiry, finalExpiry] of [[99, 101], [101, 99]]) {
    const calls = [];
    let blueQuotes = 0;
    const expiries = [firstExpiry, finalExpiry];
    const plots = Array.from({ length: 2 }, () => ({ a: 1, b: 1, bitmap2: 8 }));
    const ctx = {
      farm: { ...FARM_DEFAULTS, openLand: false, openRedLand: false, openBlueLand: true, openBlackGoldLand: true, myHelp: false },
      farmLevel: 40, rawFarmIndex: { farmlandStatus: plots }, gamedata: { crop() {} }, nowSec: () => 100, log() {}, noteAction() {},
      refreshFarmAfterLandChange: async () => {
        calls.push('首页');
        return { farmlandStatus: plots, newland: [{ bitmap: 16 }], user: { last_t: expiries.shift() } };
      },
      cgi: {
        async callNC(action, { op }) {
          calls.push([action, op]);
          return { ok: true, data: { ecode: action === 'OpenBlueLand' && ++blueQuotes <= 2 ? 0 : 1 } };
        },
        async callNCOnce(action, { op }) { calls.push([action, op]); return { ok: true, data: { code: 1 } }; },
      },
    };
    await new FarmEngine().runLandDevelopment(ctx, () => true);
    const expected = [0, 1, 0, 1, 0].map(op => ['OpenBlueLand', op]);
    expected.push('首页', '首页');
    if (finalExpiry > 100) expected.push(['OpenBlackGoldLand', 0]);
    assert.deepEqual(calls, expected);
  }
});

test('蓝晶按报价记材料，黑晶按确认回包和作物目录记材料；两者均先重查再回读', async () => {
  for (const [crystal, bitmap2, terms, confirmation, expected] of [
    ['OpenBlueLand', 8, { ecode: 0, code: 1, coupon: -5, bai: 2, huang: 3, red: 4 }, { code: -1 },
      '升级蓝晶地成功 点券-5 白色营养液-2 黄色营养液-3 红色营养液-4'],
    ['OpenBlueLand', 8, { ecode: 0, code: -1 }, { code: 1 }, undefined],
    ['OpenBlackGoldLand', 16, { ecode: 0, code: -1 }, { code: 1, cropid: 45, qicai: 2, sanse: 3, red: 4, lan: 5 },
      '升级黑晶地成功 获得测试作物×1 七彩精华-2 三色精华-3 红晶石-4 蓝晶石-5'],
    ['OpenBlackGoldLand', 16, { ecode: 0 }, { code: 1, cropid: 99 }, undefined],
    ['OpenBlackGoldLand', 16, { ecode: 0 }, {}, undefined],
  ]) {
    const logs = [];
    assert.deepEqual(await run({ level: 40, crystal, bitmap2, terms, confirmation, logs }),
      [crystal, crystal, crystal, 'GetMyFarm']);
    assert.deepEqual(logs, expected ? [expected] : []);
  }
});

test('红土地按报价写日志，确认后沿用报价余额判断下一种土地', async () => {
  for (const [code, confirmation, redCost, blackCost, canConfirmBlack, expectedLogs] of [
    [1, { code: -1 }, 500, 500, false, ['升级红土地成功 金币-500']],
    [0, { code: 1 }, 500, 500, false, []],
    [0, { code: 1 }, -1, 501, true, []],
  ]) {
    const logs = [];
    const calls = [];
    const plots = Array.from({ length: 18 }, (_, i) => ({ bitmap2: i % 2, a: 1, b: 1 }));
    const ctx = {
      farm: { ...FARM_DEFAULTS, openLand: false, openRedLand: true, openBlackLand: true, myHelp: false },
      rawFarmIndex: { user: { money: 500 }, farmlandStatus: plots }, farmLevel: 40, nowSec: () => 100,
      log: (_domain, message) => logs.push(message), noteAction() {},
      refreshFarmAfterLandChange: async () => {
        calls.push('GetMyFarm');
        return { farmlandStatus: plots };
      },
      cgi: {
        async callNC(action) {
          calls.push(action);
          const data = action === 'CheckNewRedLand' ? { ...offer, money: redCost, code } : { ...offer, money: blackCost, cd: 0, code: 1 };
          return { ok: true, raw: JSON.stringify(data), data };
        },
        async callNCOnce(action) {
          calls.push(action);
          return { ok: true, raw: JSON.stringify(confirmation), data: confirmation };
        },
      },
    };
    await new FarmEngine().runLandDevelopment(ctx, () => true);
    assert.deepEqual(calls, ['CheckNewRedLand', 'OpenRedLand', 'OpenBlackLand', ...(canConfirmBlack ? ['OpenBlackLand', 'GetMyFarm'] : [])]);
    assert.deepEqual(logs, [...expectedLogs, canConfirmBlack ? '升级黑土地成功 金币-501' : '升级下一块黑土地。要求：28级 金币：500']);
  }
  const logs = [];
  assert.deepEqual(await run({ raw: '金币不足', logs }), ['CheckNewRedLand']);
  assert.deepEqual(logs, ['升级红土地失败。要求：28级 金币：500']);
});

test('扩地和颜色升级按有符号报价与余额比较', async () => {
  for (const size of [23, 24]) {
    assert.deepEqual(await run({ size, expand: true, exp: 28, money: 0,
      terms: { code: 1, level: 28, money: '-1' } }), ['CheckNewLand', 'OpenLand']);
  }
  assert.deepEqual(await run({ money: 0, terms: { ...offer, money: '-1' } }), ['CheckNewRedLand', 'OpenRedLand']);
  for (const [crystal, bitmap2] of [['OpenBlackLand', 1], ['OpenGoldLand', 2], ['OpenPurpleLand', 4]]) {
    const terms = { code: 1, level: 40, money: '-1', coupon: '-1', cd: 0, place: 0 };
    assert.deepEqual(await run({ level: 40, money: 0, crystal, bitmap2, terms }), [crystal, crystal]);
  }
});

test('先查红地报价，等级和余额刚好足够才确认，地号 30 越界', async () => {
  for (const scenario of [{ money: 499 }, { terms: { ...offer, level: 29 } }, { terms: { ...offer, place: 30 } },
    { raw: '金币不足' }, { terms: {} }]) assert.deepEqual(await run(scenario), ['CheckNewRedLand']);
  assert.deepEqual(await run(), ['CheckNewRedLand', 'OpenRedLand']);
  for (const place of [-1, 0, 29]) {
    assert.deepEqual(await run({ terms: { ...offer, place } }), ['CheckNewRedLand', 'OpenRedLand']);
  }
});

for (const [crystal, bitmap2] of [['OpenBlackLand', 1], ['OpenGoldLand', 2], ['OpenPurpleLand', 4]]) {
  test(crystal + ' 报价须满足冷却、地号和对应币种的余额条件', async () => {
    const terms = { code: 1, level: 40, money: 500, coupon: 75, cd: 86400, place: 29 };
    const scenario = { crystal, bitmap2, level: 40, terms };
    const landName = { OpenBlackLand: '黑土地', OpenGoldLand: '金土地', OpenPurpleLand: '紫晶地' }[crystal];
    const logs = [];
    assert.deepEqual(await run({ ...scenario, logs, trackRefresh: true, confirmation: { code: -1 } }),
      [crystal, crystal, 'GetMyFarm']);
    assert.deepEqual(logs, [`升级${landName}成功 ${crystal === 'OpenPurpleLand' ? '点券-75' : '金币-500'}`]);
    logs.length = 0;
    assert.deepEqual(await run({ ...scenario, logs, terms: { ...terms, cd: 1 } }), [crystal]);
    assert.deepEqual(logs, [`24小时内已经开过${landName}，第二次开${landName}将花费翻倍金币，为您自动取消`]);
    for (const cd of [0, 86400]) assert.deepEqual(await run({ ...scenario, terms: { ...terms, cd } }), [crystal, crystal]);
    for (const place of [-1, 0]) assert.deepEqual(await run({ ...scenario, terms: { ...terms, place } }), [crystal, crystal]);
    for (const change of [{ cd: 1 }, { place: 30 }, { code: 0 },
      crystal === 'OpenPurpleLand' ? { coupon: 76 } : { money: 501 }]) {
      assert.deepEqual(await run({ ...scenario, terms: { ...terms, ...change } }), [crystal]);
    }
    assert.deepEqual(await run({ ...scenario, level: 39 }), []);
    assert.deepEqual(await run({ ...scenario, bitmap2: 0 }), []);
  });
}
