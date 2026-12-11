import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { runInNewContext } from 'node:vm';
import test from 'node:test';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { hasActivityProgram } from '../src/shark/activityHost.ts';
import { ringRoster, ringSpecificIds, RING_PLUGIN } from '../src/shark/ringRoster.ts';
import { sharkPluginById } from '../src/shark/catalog.ts';
import { runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';

const plugin = sharkPluginById(RING_PLUGIN);
const pkg = new URL('../../../_shark/' + RING_PLUGIN + '/src/', import.meta.url);
const day = Date.parse('2030-01-03T20:00:00+08:00') / 1000;
const ids = ringRoster.filter(r => hasActivityProgram(r.module) && !ringSpecificIds.includes(r.module));
assert.equal(ids.length, 47);

for (const { module, id, key, name } of ids) test('戒版原函数与账号入口 · ' + module, async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const { rows, atoms, firstAtom } = readFunctions(readFileSync(new URL(module + '.jsc', pkg)));
  const code = Buffer.from(rows.find(row => row.moduleRoot).code);
  const literal = [];
  for (let pc = 0; pc < code.length - 3; pc++) {
    if (code[pc] === 4 && code[pc + 5] === 0x5f) literal.push(atoms[code.readUInt32LE(pc + 1) - firstAtom]);
  }
  const body = rows.find(row => row.name === 'activityLogic').source;
  const functions = [...new Set(rows.map(r => r.source).filter(s => /^(?:async )?function /.test(s)))];
  const source = functions.filter(f => !functions.some(g => g !== f && g.includes(f))).join('\n');
  const master = plugin.defaultRule[key];
  const rule = { ...plugin.defaultRule, [key]: master && typeof master === 'object' ? { ...master, enable: true } : true };
  for (const open of [false, true]) {
    const period = { start: day - 86400, end: open ? day + 3600 : day - 86400 };
    const actual = [], expected = [];
    const config = { entranceController: id, module_abname: id, config: [{ actId: '100' }],
      configNew: [{ actId: '200', start_time: '2030-01-01', expire_time: '2030-01-07' }] };
    const request = ({ url, data }) => { expected.push([url, { ...data }]); return { ecode: -1 }; };
    const statuses = { FAILED: 'error', SUCCESSED: 'online', NOT_ENABLE: 'disabled', NOT_POGRESS: 'inactive' };
    const original = await runInNewContext(source + '\nactivityLogic()', {
      activityId: id, activityType: literal[1], activityName: name, timestamp: () => day,
      player: { rule, farm_vip_expired: day + 1, pasture_vip_expired: day + 1, pasture_vip_level: 1, uid: '7', uin: '7', version: '', platform: 14 },
      cache: { get() {}, set() {} }, ErrCode: statuses, logger: { log() {}, warn() {}, error() {} },
      time: { getHours: () => 20, isToday: () => false, getString: () => '2030-01-03 20:00:00' }, isExchangeTime: () => true,
      request, delayRequest: request, delay() {}, utils: { isActivityInPogress: () => open,
        isActivityLastDay: () => open, getActivityInfo: () => config, getFarmActivityInfo: () => config, getActivityLeftDay: () => 0 },
    });
    const local = await runSharkActivity({ qq: '7', uId: '7', farmNowSeconds: () => day,
      farmVipExpiresAt: () => day + 1, ranchActivityVip: () => ({ expiresAt: day + 1, vip: 1 }),
      magicPoolRewards: { activityWindows: { [id]: period }, activityData: { farm: [config], ranch: [config] } },
      cgi: { callShark(channel, path, data) { actual.push(['{!' + channel + '}' + path, { ...data }]); return { data: { ecode: -1 } }; } },
    }, module, rule, plugin.id);
    assert.equal(local.status, original, open ? '末日晚场查询失败' : '活动期关闭');
    assert.deepEqual(actual, expected, name);
    if (open && body.includes('delayRequest(')) assert.ok(expected.length, name + ' 应有请求');
  }
});

for (const module of ['MineTangGuo', 'MineKaoGuShiDai', 'MineCaiBi']) test(module + ' 戒版活动标识、末日晚场与连续兑换', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const { id, key, name } = ringRoster.find(r => r.module === module);
  const config = { moduleABName: id, gift1: { name: '一', ex1: 20, ex2: 10, ex3: 10 },
    gift2: { name: '二', ex1: 100, ex2: 100, ex3: 100 }, gift3: { name: '三', ex1: 100, ex2: 100, ex3: 100 } };
  const { rows } = readFunctions(readFileSync(new URL(module + '.jsc', pkg)));
  const body = rows.find(row => row.name === 'activityLogic').source;
  for (const [now, failAt] of [[day - 86400, 0], [day - 1, 0], [day, 0], [day, 3]]) {
    const actual = [], expected = [], rule = { [key]: true };
    const reply = (trace, path, data) => {
      trace.push([path, { ...data }]);
      return data.act === 'index' ? { ecode: 0, ex1: 100, ex2: 100, ex3: 100 }
        : { ecode: trace.length === failAt ? -1 : 0, pkg: [] };
    };
    const original = await runInNewContext('(' + body + ')()', { activityName: name, activityType: 'farm', activityId: id,
      player: { rule }, logger: { log() {}, error() {} }, isExchangeTime: () => now === day,
      utils: { getActivityInfo: () => config, isActivityLastDay: (_domain, key) => key === id && now > day - 86400, convertPkgToStr: () => '' },
      ErrCode: { FAILED: 'error', SUCCESSED: 'online' }, delayRequest: ({ url, data }) => reply(expected, url, data) });
    const local = await runSharkActivity({ farmNowSeconds: () => now, qq: '7', uId: '7',
      magicPoolRewards: { activityWindows: { [id]: { start: day - 2 * 86400, end: day + 3600 } }, activityData: { farm: [config], ranch: [] } },
      cgi: { callShark(ch, path, data) { return { data: reply(actual, '{!' + ch + '}' + path, data) }; } },
    }, module, rule, plugin.id);
    assert.deepEqual(actual, expected);
    assert.equal(local.status === 'claimed' ? 'online' : local.status, original);
    if (now === day) assert.ok(actual.length >= 3);
    else assert.equal(actual.length, 0);
  }
});

test('招财猫的余额查询带 URL 参数，晶钻不足时不招财', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const { id, key, module } = ringRoster.find(r => r.module === 'Farm30ZhaoCaiMao');
  const calls = [];
  const result = await runSharkActivity({ farmNowSeconds: () => day,
    magicPoolRewards: { activityWindows: { [id]: { start: day - 1, end: day + 1 } },
      activityData: { farm: [{ entranceController: id, limit: { need1: 80 } }], ranch: [] } },
    cgi: { callShark(ch, path, fields) {
      calls.push([ch, path, fields]);
      return { data: calls.length === 1 ? { ecode: 0, l_level: 0 } : { ecode: 0, jingzuan: 0 } };
    } },
  }, module, { [key]: true }, plugin.id);
  assert.equal(result.actions, 0);
  assert.equal(result.status, 'online');
  assert.deepEqual(calls, [['nc', 'query', { act: '2109001' }], ['nc', 'cgi_farm_index?mod=user&act=run&wd=0', {}]]);
});

test('账号戒版礼包特卖只查询，星空礼包价格未知或非零时停止', async t => {
  t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
  for (const [module, price, expected] of [
    ['AppFarm30LiBaoTeMai', undefined, 'online'], ['AppFarm30XingKongQiYuan', undefined, 'error'],
    ['AppFarm30XingKongQiYuan', 10, 'error'],
  ]) {
    const { key, id } = ringRoster.find(r => r.module === module);
    const calls = [];
    const ctx = { qq: '7', uId: '7', farmNowSeconds: () => day, magicPoolRewards: {
      activityWindows: { [id]: { start: day - 1, end: day + 1 } },
      activityData: { farm: [{ moduleABName: id, chaozhilibao: [{ id: 1, buyneed: price }] }], ranch: [] },
    }, cgi: { callShark(_channel, _path, data) { calls.push(data.act); return { data: { ecode: 0, num: 0, b1: 0 } }; } } };
    const r = await runSharkActivity(ctx, module, { [key]: true }, plugin.id);
    assert.equal(r.status, expected); assert.equal(r.actions, 0);
    assert.deepEqual(calls, [module === 'AppFarm30LiBaoTeMai' ? 'index' : 'xkqy_index']);
  }
});
const mobile = { appid: '353', platform: 14, version: '06.12.07' };
const offlineCases = [
  {
    module: 'AppFarm30LiBaoTeMai', label: '礼包特卖原函数领取后次轮只查，本地两轮保留待确认',
    initial: { num: 0 }, final: { num: 1 }, localQueryOnly: true,
    home: ['{!nc}act_ios_50', { act: 'index', ...mobile }],
    writes: [['{!nc}act_ios_50', { act: 'buy', id: 1, appid: '353', platform: '13', version: '3.3.3' }, { num: 1 }]],
  },
  {
    module: 'FarmYanLingSign', label: '言灵签到至臻与贵族分档，按已领位图跳过第三天',
    initial: { sign: 7, signFlag: 7, mvip2: 1, sflag: 0, mvip: 9, vflag: 4 },
    final: { sflag: 1, vflag: 85 }, home: ['{!nc}query', { act: '2416001', ...mobile }],
    writes: [
      ['{!nc}exchange', { act: '2416002', ...mobile }, { sflag: 1 }],
      ...[[1, 5], [5, 21], [7, 85]].map(([id, vflag]) =>
        ['{!nc}exchange', { act: '2416004', ...mobile, id }, { vflag }]),
    ],
  },
  {
    module: 'PastureVipGift', label: '牧场开通与年费礼包各领一次，已领回馈礼不重领',
    initial: { isvip: 1, vipgift: 1, isopen: 1, openvipgift: 0, isyearvip: 1, yearvipgift: 0 },
    final: { openvipgift: 1, yearvipgift: 1 }, home: ['{!nc}query', { act: '2157001' }],
    writes: [
      ['{!mc}cgi_pasture_vip_score', { act: 'get', itemid: 2 }, { openvipgift: 1 }],
      ['{!mc}cgi_pasture_vip_score', { act: 'get', itemid: 3 }, { yearvipgift: 1 }],
    ],
  },
  {
    module: 'PastureSpringFestival', label: '牧场春节末日任务补足红包，按配置顺序兑换至余额不足',
    initial: { t2: 1, num: 5, s: 0, e1: 0, e2: 0 }, final: { s: 2, num: 1, e1: 2, e2: 1 },
    rule: { pasture_springfestival_exchange: true },
    config: { exchangeList: [{ LimitCount: 2, price: 3, rewardName: '甲' }, { LimitCount: 3, price: 2, rewardName: '乙' }] },
    home: ['{!mc}cgi_pasture_kingdoms_activity', { act: 'a25index' }],
    writes: [
      ['{!mc}cgi_pasture_kingdoms_activity', { act: 'a25task', id: 2 }, { s: 2, num: 9 }],
      ['{!mc}cgi_pasture_kingdoms_activity', { act: 'a25ex', id: 1, num: 1 }, { e1: 1, num: 6 }],
      ['{!mc}cgi_pasture_kingdoms_activity', { act: 'a25ex', id: 1, num: 1 }, { e1: 2, num: 3 }],
      ['{!mc}cgi_pasture_kingdoms_activity', { act: 'a25ex', id: 2, num: 1 }, { e2: 1, num: 1 }],
    ],
  },
];

for (const scenario of offlineCases) test(scenario.label, async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const { module, id, key, name } = ids.find(row => row.module === scenario.module);
  const rule = { ...plugin.defaultRule, [key]: true, ...scenario.rule };
  const info = { module_abname: id, config: scenario.config };
  const { rows } = readFunctions(readFileSync(new URL(module + '.jsc', pkg)));
  const entry = rows.find(row => row.name === 'activityLogic').source;
  for (const original of [true, false]) {
    const state = { ...scenario.initial };
    const writes = !original && scenario.localQueryOnly ? [] : scenario.writes;
    for (const round of [1, 2]) {
      const changes = round === 1 ? writes : [];
      const queue = [scenario.home, ...changes];
      function send(url, data, attempts) {
        assert.ok(queue.length, module + ' 多余请求 ' + data.act);
        const [path, fields, change] = queue.shift();
        assert.equal(url, path);
        assert.deepEqual({ ...data }, fields);
        assert.equal(attempts, change ? 1 : 4);
        if (!change) return { ecode: 0, ...state };
        Object.assign(state, change);
        return { ecode: 0, pkg: [], ...change };
      }
      if (original) {
        const result = await runInNewContext('(' + entry + ')()', {
          activityName: name, activityId: id, activityType: module.startsWith('Pasture') ? 'pasture' : 'farm',
          player: { rule, platform: mobile.platform, version: mobile.version }, logger: { log() {} },
          ErrCode: { SUCCESSED: 'online', FAILED: 'error' }, isExchangeTime: () => true,
          utils: { isActivityInPogress: () => true, isActivityLastDay: () => true, getActivityInfo: () => info, convertPkgToStr: () => '' },
          delayRequest: ({ url, data, retryCount = 0 }) => send(url, data, retryCount + 1),
        });
        assert.equal(result, 'online');
      } else {
        const result = await runSharkActivity({ farmNowSeconds: () => day,
          readActivityPlayerClient: () => ({ platform: mobile.platform, version: mobile.version }),
          magicPoolRewards: { activityWindows: { [id]: { start: day - 1, end: day + 60 } }, activityData: { farm: [], ranch: [info] } },
          cgi: { callShark: (channel, path, fields, attempts) => ({ data: send('{!' + channel + '}' + path, fields, attempts) }) },
        }, module, rule, plugin.id);
        assert.equal(result.actions, changes.length);
        assert.equal(result.status, changes.length ? 'claimed' : 'online');
        if (scenario.localQueryOnly) assert.match(result.detail, /游戏内确认/);
      }
      assert.equal(queue.length, 0, module + ' 未发完预期请求');
      assert.deepEqual(state, writes.length ? { ...scenario.initial, ...scenario.final } : scenario.initial);
    }
  }
});
