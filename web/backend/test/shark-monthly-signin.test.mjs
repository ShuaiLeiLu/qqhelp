import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { createHash } from 'node:crypto';
import { runInNewContext } from 'node:vm';
import test from 'node:test';
import { getActivitiesSnapshot, runActivitiesByDomain, runSharkActivity } from '../src/workers/modules/activitiesSuite.ts';
import { parseMagicPoolRewardConfig, parseSnowFishing } from '../src/qq/gamedata.ts';

const packages = [
  ['农•活动[番茄]@0.0.1/src/activities', '110d77dbae91225a26cf35ce1e18e6fbf9f87cf50e8d3094c4db5feb8e59c13b', 'b56fcfa8056c75265cd3e2c8135e8de4ce1a87605e125187afce24ea66544678', '3aec14e297376bbad9e7f8a580fdba77ea1c6456dea4de5fcf36502a2e32fcae'],
  ['活动[戒]@2.7.1/src', '49cd984052bb799ba2e80469eca15355375174df3d4b0aea3474980a8518e508', 'd86cdc32e24c44101ab0569f453814482cd06c9a364ffa8f8b69e9e284e25344', 'f80db724eab1e0d2957a918ab3df23f4bfa39b749797264c5a09aa4533bfb848'],
];

function packagedLogic(pkg, name, digest, host) {
  const file = new URL('../../../_shark/' + pkg[0] + '/' + name + '.jsc', import.meta.url);
  const bytes = readFileSync(file);
  assert.equal(createHash('sha256').update(bytes).digest('hex'), digest);
  const source = bytes.map(n => n ^ 123).toString();
  const start = source.indexOf('async function activityLogic()');
  const end = source.indexOf('\n}', start);
  assert.ok(start >= 0 && end > start);
  return runInNewContext('(' + source.slice(start, end + 2) + ')', host);
}

const rewards = parseMagicPoolRewardConfig(readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8'));
const furnace = 'AppFarmJingDing';
const backGift = 'FarmBackGift';
const furnaceHashes = ['55ec7999d6919c681ee02f142dc95a57cd0d5783ca4c289de744de5d7cfe1cf8', 'f101149af76f75e05cfe74a1a0ddb97add83f025ca91a2b85f6db76bf1e3cf32'];
const backGiftHashes = ['dbf8b298300da837eec3763f6b2b7352ba05a8d698dfbca33bd9eea45fdb1a9c'];
for (const [id, scenario, points, silver, bronze] of [
  [furnace, 'closed'], [furnace, 'cap', 3000, 10, 12], [furnace, 'cross cap', 2999, 10, 0],
  [furnace, 'exhaust both', 0, 11, 12], [furnace, 'bronze only', 2997, 0, 2],
  [furnace, 'empty', 0, 0, 0], [furnace, 'failure', 0, 9, 4], [furnace, 'bad home'],
  [backGift, 'closed'], [backGift, 'claimed'], [backGift, 'available'], [backGift, 'missing pkg'], [backGift, 'bad home'],
]) {
  test(id + ' matches packaged calls and result on ' + scenario, async t => {
    t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
    const isFurnace = id === furnace;
    const window = isFurnace ? rewards.mineFurnaceEvent : rewards.backGift;
    assert.ok(window);
    const open = scenario !== 'closed';
    const now = open ? window.start : window.end + 1;
    const response = (path) => {
      if (scenario === 'bad home') return { ecode: -1 };
      if (path === 'cgi_ios_mine') return { ecode: 0, d_lingqi: points, equipRep: [{ id: 5, num: silver }, { id: 4, num: bronze }] };
      if (path === 'cgi_equip_mine') return { ecode: scenario === 'failure' ? -1 : 0 };
      if (path === 'query') return { ecode: 0, rewardst: scenario === 'claimed' ? '1' : 0 };
      if (path === 'exchange') return scenario === 'missing pkg' ? {} : { pkg: [] };
      assert.fail(path);
    };
    const actual = [];
    const ctx = { qq: id + scenario, farm: { actMineJingding: true }, magicPoolRewards: rewards, log() {}, farmNowSeconds: () => now,
      cgi: { callShark(channel, path, data) { actual.push([channel, path, data]); return { ok: true, data: response(path) }; } } };
    await runActivitiesByDomain(ctx, 'farm', { activityId: id });
    const status = getActivitiesSnapshot(ctx).items.find(item => item.id === id).status;
    for (const [index, hash] of (isFurnace ? furnaceHashes : backGiftHashes).entries()) {
      const expected = [];
      const request = ({ url, data }) => {
        const path = url.replace('{!nc}', '');
        expected.push(['nc', path, Object.fromEntries(Object.entries(data))]);
        return response(path);
      };
      const logic = packagedLogic(packages[index], id, hash, {
        player: { rule: { app_farm_jingding: true, farm_backgift: true }, platform: 14, version: 1 },
        activityId: id, activityType: 'farm', activityName: id,
        ErrCode: { FAILED: 'error', NOT_POGRESS: 'inactive', SUCCESSED: 'success' },
        utils: { isActivityInPogress: () => open, convertPkgToStr: () => '' },
        logger: { log() {}, warn() {} }, request, delayRequest: request,
      });
      assert.equal(await logic(), ['online', 'claimed'].includes(status) ? 'success' : status);
      assert.deepEqual(actual, expected);
    }
  });
}

for (const farm of [true, false]) {
  for (const scenario of ['signed', 'unsigned', 'duplicate', 'closed', 'failure', 'next day']) {
    test((farm ? 'farm' : 'pasture') + ' monthly sign-in matches both packages on ' + scenario, async t => {
      t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
      const domain = farm ? 'farm' : 'ranch';
      const activityId = farm ? 'Farm30MonthSignin' : 'PastureMonthSignin';
      const response = (url, data) => {
        if (url.endsWith('_home')) return { ecode: scenario === 'closed' ? -10 : 0,
          today_signin: ['signed', 'failure', 'next day'].includes(scenario) ? 1 : 0,
          signin_can_draw_id: 2, month_days: 7 };
        if (url.endsWith('_day')) return { ecode: scenario === 'duplicate' ? -102 : 0, signin_can_draw_id: 3, month_days: 12 };
        if (url.endsWith('_draw')) return { ecode: scenario === 'failure' && Number(data.id) === 3 ? -3 : 0, pkg: [] };
        assert.fail(url);
      };
      const actual = [];
      let seconds = Date.UTC(2030, 0, 1) / 1000;
      const ctx = { qq: domain + scenario, farm: {}, farmNowSeconds: () => seconds, log() {},
        cgi: { async callShark(channel, url, data) {
          actual.push([channel, url, data]);
          return { ok: true, data: response(url, data) };
        } } };
      for (let round = 0; round < 2; round++) {
        await runActivitiesByDomain(ctx, domain, { activityId });
        if (scenario === 'next day') seconds += 86400;
      }
      for (const pkg of packages) {
        const expected = [];
        const cache = new Map();
        const logic = packagedLogic(pkg, activityId, pkg[farm ? 1 : 2], {
          cache, player: { rule: { farm_month_signin: true, pasture_month_signin: true } },
          ErrCode: { SUCCESSED: 0, FAILED: 1, NOT_POGRESS: 2 }, activityName: activityId,
          utils: { convertPkgToStr: () => '' }, logger: { log() {} },
          delayRequest: ({ url, data = {} }) => {
            const key = url.replace('{!nc}', '');
            expected.push(['nc', key, Object.fromEntries(Object.entries(data))]);
            return response(key, data);
          },
        });
        await logic();
        if (scenario === 'next day') cache.clear();
        await logic();
        assert.deepEqual(actual, expected, pkg[0]);
      }
    });
  }
}

test('Monday card event matches both packages across midnight and never posts a flip', async t => {
  t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
  const activityId = 'Farm30ZhouYiFanPai';
  const sunday = Date.parse('2030-01-06T23:59:59+08:00') / 1000;
  for (const limit of [0, 1, 2]) {
    const actual = [];
    let seconds = sunday;
    const ctx = { qq: 'monday' + limit, farm: {}, farmNowSeconds: () => seconds, log() {},
      cgi: { callShark(_channel, url, data) {
        actual.push([url, data]); return { ok: true, data: { ecode: 0, limit } };
      } } };
    await runActivitiesByDomain(ctx, 'farm', { activityId });
    seconds++;
    await runActivitiesByDomain(ctx, 'farm', { activityId });
    for (const pkg of packages) {
      const expected = [];
      let weekday = 0;
      const logic = packagedLogic(pkg, activityId, pkg[3], {
        player: { version: 1, rule: { farm_zhouyifanpai: true } }, time: { getDayOfWeek: () => weekday },
        ErrCode: { NOT_POGRESS: 2, SUCCESSED: 0 }, activityName: activityId,
        delayRequest: ({ url, data }) => {
          expected.push([url.replace('{!nc}', ''), Object.fromEntries(Object.entries(data))]);
          return { ecode: 0, limit };
        },
      });
      await logic();
      weekday++;
      await logic();
      assert.deepEqual(actual, expected);
      assert.equal(actual.length, 1);
    }
  }
});
const dailyHashes = {
  AppFarm14QianDao: ['d460e86a90fb6c05ed803b9a1c596020aa0cbb54b9da85a69e5a47f953eaa0a8','5d4ce84a5480f1100395159e5de9abc2b5a13c0eb4f740e159f633729b32f192'],
  Farm30YellowGift: ['d31cf7927dbc8a4506ab39167507557eca8fbfbc22144f1f7190ac40a3ab45f0','041387a2dc1bf55e51384491fc8245c4d8ccecb5038ec2c4b2482ab22d357bad'],
};
for (const [id, scenarios] of Object.entries({
  AppFarm14QianDao: ['closed', 'last bit', 'today bit', 'available', 'already', 'bad home', 'bad draw', 'string bitmap'],
  Farm30YellowGift: ['available', 'already', 'ineligible', 'bad draw'],
})) {
  for (const scenario of scenarios) test(id + ' 与两包原函数回放 ' + scenario, async t => {
    t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
    const yellow = id === 'Farm30YellowGift';
    const now = rewards.fourteenDaySignin[scenario === 'closed' ? 'end' : 'start'] + (scenario === 'closed' ? 1 : 0);
    const response = path => {
      if (yellow) return { ecode: ({ already: -30001, ineligible: -11018, 'bad draw': -8 })[scenario] ?? 0 };
      if (path === 'exchange') return { ecode: scenario === 'bad draw' ? -1 : scenario === 'already' ? 4 : 0, pkg: [] };
      return { ecode: scenario === 'bad home' ? '0' : 0, day: 3,
        reward: ({ 'last bit': 8192, 'today bit': 4, 'string bitmap': '101' })[scenario] ?? 0 };
    };
    const actual = [], states = [];
    const ctx = { qq: id + scenario, farm: {}, magicPoolRewards: rewards, farmNowSeconds: () => now,
      log() {}, cgi: { callShark(channel, path, data) {
        actual.push([channel, path, data]); return { data: response(path) };
      } } };
    for (let round = 0; round < 2; round++) {
      await runActivitiesByDomain(ctx, 'farm', { activityId: id });
      states.push(getActivitiesSnapshot(ctx).items.find(item => item.id === id).status);
    }
    for (const [index, pkg] of packages.entries()) {
      const expected = [];
      const logic = packagedLogic(pkg, id, dailyHashes[id][index], {
        activityType: 'farm', activityId: id, activityName: id, cache: new Map(), logger: { log() {} },
        player: { rule: { farm_yellow_gift: true, app_farm_fourteenqiandao: true }, platform: 14, version: 1 },
        ErrCode: { SUCCESSED: 'ok', FAILED: 'error', NOT_POGRESS: 'inactive' },
        utils: { isActivityInPogress: () => scenario !== 'closed', convertPkgToStr: () => '' },
        delayRequest: ({ url, data }) => {
          const [, channel, path] = /^\{!(\w+)\}(.+)$/.exec(url);
          expected.push([channel, path, { ...data }]); return response(path);
        },
      });
      for (const status of states) assert.equal(await logic(), ['claimed','online'].includes(status) ? 'ok' : status);
      assert.deepEqual(actual, expected);
    }
  });
}
const festivalEvents = [
  ['Farm30LaMeiXiang', 'wintersweet', 'farm_lameixiang', ['886124acb538359df09b1ef9d0dbe764b39a9ce93aa61e234da72471fa690cd3','ac1a3af24808ed058f4f9c0d96ee7bc817fec79ada525bd376ae9fdfe5a5848a']],
  ['Farm30FangTianDeng', 'skyLantern', 'farm_fangtiandeng', ['dead532de817bea6c9811943ea3906a7de01cefc82ff2c45f8482e5760e7c7bf','b8fb532edc69ced26c5e92e682480cd8f9d922ded82ca9c7bac21012e21b2a56']],
  ['Farm30FangYanHua', 'fireworks', 'farm_fangyanhua', ['c7e5361cf27e56abe460dfe62a5a15782fa69d366978ea45bca06fabd5c40217','43efc225027b29e1d3e75e77c6941875f531e8451e48fef33d819e6e0cec065a']],
];
for (const [activityId, configKey, ruleKey, hashes] of festivalEvents) {
  for (const mode of ['closed', 'save', 'reach threshold', 'vip', 'before 20', 'after 20', 'exchange off', 'failed draw', 'failed gift', 'failed exchange', 'last day at maximum', 'string counter', 'all fireworks']) {
    test(activityId + ' 两包请求与返回状态 ' + mode, async t => {
      t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
      const config = rewards[configKey];
      const fireworks = configKey === 'fireworks';
      const prefix = fireworks ? '202800' : '202600';
      const maximum = Math.max(...Object.values(config.gifts).map(Number));
      const finalDay = !['closed','save','reach threshold','vip'].includes(mode);
      const now = mode === 'closed' ? config.end + 1 : finalDay ? config.end - (mode === 'before 20' ? 5 * 3600 : 60) : config.start;
      const exchange = mode !== 'exchange off';
      const player = { farm_vip_expired: mode === 'vip' ? now + 1 : 0, rule: { [ruleKey]: true, [ruleKey + '_exchange']: exchange } };
      function replies() {
        let remaining = mode === 'all fireworks' ? 4 : 2;
        const initialTimes = ['save', 'all fireworks'].includes(mode) ? maximum - 4
          : mode === 'last day at maximum' ? maximum : mode === 'string counter' ? '2' : maximum - 2;
        const stock = () => fireworks ? Object.fromEntries([1993,1994,1995,1996].map((n,i) => ['vt'+n, Number(4-i <= remaining)])) : { vt1957: remaining };
        return ({ act }) => {
          if (act === prefix + '1') return { ecode: 0, l_jf: mode === 'string counter' ? '9' : 95, ...stock(), l_times: initialTimes, l_draw: 1 };
          if (act === prefix + '5') return { ecode: 0, ...stock() };
          if (act === prefix + '2') { remaining--; return { ecode: mode === 'failed draw' ? -1 : 0, ...stock(), add: 1 }; }
          if (act === prefix + '3') return { ecode: mode === 'failed gift' ? -1 : 0 };
          if (act === prefix + '4') return { ecode: mode === 'failed exchange' ? -1 : 0 };
          assert.fail(act);
        };
      }
      const actual = [], reply = replies();
      const ctx = { qq: activityId+mode, magicPoolRewards: rewards, farm: { activityAutoExchange: exchange }, log() {},
        farmVipExpiresAt: () => player.farm_vip_expired, farmNowSeconds: () => now, cgi: { callShark(channel, path, data) {
          actual.push([channel, path, data]); return { data: reply(data) };
        } } };
      const run = await runSharkActivity(ctx, activityId, player.rule);
      const status = run.status;
      const nativeTrace = [], nativeResponse = replies();
      const native = { ...ctx, cgi: { callShark(channel, path, data) {
        nativeTrace.push([channel, path, data]); return { data: nativeResponse(data) };
      } } };
      await runActivitiesByDomain(native, 'farm', { activityId });
      assert.equal(getActivitiesSnapshot(native).items.find(item => item.id === activityId).status, status);
      assert.deepEqual(nativeTrace, actual);
      for (const [i, pkg] of packages.entries()) {
        const expected = [], response = replies();
        const logic = packagedLogic(pkg, activityId, hashes[i], {
          player, activityName: activityId, activityType: 'farm', activityId: activityId,
          timestamp: () => now, time: { isToday: () => false }, logger: { log() {} },
          ErrCode: { SUCCESSED: 'ok', FAILED: 'error', NOT_POGRESS: 'inactive' },
          utils: { convertPkgToStr() {}, isActivityInPogress: () => mode !== 'closed', isActivityLastDay: () => finalDay,
            getFarmActivityInfo: () => ({ gift_limit: config.gifts, exchange_limit: config.exchange }) },
          isExchangeTime: () => finalDay && mode !== 'before 20',
          delayRequest: ({ url, data }) => { expected.push(['nc', url.slice(5), { ...data }]); return response(data); },
        });
        assert.equal(await logic(), ['claimed','online'].includes(status) ? 'ok' : status);
        assert.deepEqual(actual, expected);
      }
    });
  }
}

const harvestId = 'Farm30FengShouHaoLi';
const harvestHashes = ['eb057e259e374180d695ecc550b99ae19ea308828ca0448eb184111379da660f', '77b9788a8202c4d845fcd5da2023f9a3eb0ff1e5d27daf9a0a78e2fdfc4fd5b6'];
for (const mode of ['inactive', 'vip', 'vip rejected', 'harvest rejected', 'round robin', 'submit rejected',
  'before 20', 'at 20', 'exchange disabled', 'exchange rejected', '100 harvests', '100 submissions']) {
  test('丰收好礼双包回放 ' + mode, async t => {
    t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
    const config = rewards.harvestGift;
    const now = mode === 'inactive' ? config.start - 1 : mode === 'before 20' ? config.end - 14400 : config.end - 14399;
    const vip = mode.startsWith('vip');
    const rule = { farm_fengshouhaoli: true, farm_fengshouhaoli_exchange: mode !== 'exchange disabled' };
    function replies() {
      let attempts = 0;
      const crops = { l_52730: mode === '100 submissions' ? 1020 : 23, l_52731: 10, l_52732: 11 };
      return ({ act, id }) => {
        if (act === '2103001') return { ecode: 0, l_jf: 130, vt1871: mode === '100 harvests' ? 101 : vip || mode === '100 submissions' ? 0 : 1, ...crops };
        if (act === '2103005') return { ecode: mode === 'vip rejected' ? -1 : 0, vt1871: 1 };
        if (act === '2103002') return { ecode: mode === 'harvest rejected' ? -2 : 0,
          vt1871: mode === '100 harvests' ? 101 - ++attempts : 0, ...crops, l_52732: 22 };
        if (act === '2103003') return { ecode: mode === 'submit rejected' && id === 2 ? -3 : 0 };
        if (act === '2103004') return { ecode: mode === 'exchange rejected' ? -4 : 0 };
        assert.fail(act);
      };
    }
    const trace = [], reply = replies();
    const ctx = { qq: 'harvest-' + mode, magicPoolRewards: rewards, farmVipExpiresAt: () => vip ? now + 1 : 0,
      farmNowSeconds: () => now, cgi: { callShark(channel, path, data) {
        trace.push([channel, path, data]); return { data: reply(data) };
      } } };
    const result = await runSharkActivity(ctx, harvestId, rule);
    for (const [i, pkg] of packages.entries()) {
      const expected = [], response = replies();
      let actions = 0;
      const logic = packagedLogic(pkg, harvestId, harvestHashes[i], {
        player: { rule, farm_vip_expired: ctx.farmVipExpiresAt() }, activityName: harvestId, activityType: 'farm',
        activityId: 'ActivityFengShouEntranceController', timestamp: () => now, time: { isToday: () => false },
        logger: { log() {} }, ErrCode: { SUCCESSED: 'ok', FAILED: 'error', NOT_POGRESS: 'inactive' },
        utils: { isActivityInPogress: () => mode !== 'inactive', isActivityLastDay: () => true,
          getFarmActivityInfo: () => ({ exchange_limit: config.exchange }), convertPkgToStr() {} },
        isExchangeTime: () => mode !== 'before 20', delayRequest({ url, data }) {
          const path = url.slice(5);
          expected.push(['nc', path, { ...data }]);
          const body = response(data);
          if (path === 'exchange' && !body.ecode) actions++;
          return body;
        },
      });
      assert.equal(await logic(), ['claimed','online'].includes(result.status) ? 'ok' : result.status);
      assert.deepEqual(trace, expected);
      assert.equal(result.actions, actions);
    }
  });
}

const sevenHashes = ['05d32413fc5d85844e0178b9e59153dc7878d47844730232c607f57b18b20c3e', '9905e457b6dc0a4431b8ef84d1530f34218fd01d59ac063307ad1c2def9e9e48'];
for (const [scenario, queryCode, claimCode] of [
  ['成功', 0, 0], ['已领取', 0, '4'], ['领取失败', 0, -1], ['严格检查领取码', 0, '0'], ['严格检查主页码', '0', 0],
]) {
  test('七日签到双包连续回放 ' + scenario, async t => {
    t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
    const id = 'Farm7QianDao';
    const start = Date.parse('2026-01-29T00:00:00+08:00') / 1000;
    const end = Date.parse('2026-02-11T23:59:59+08:00') / 1000;
    for (const [i, pkg] of packages.entries()) {
      const expires = new Map();
      for (const [now, day] of [[start-1, 1], [start, 1], [start+1, '1'], [start+2, 2], [start+86400, 1], [end+1, 1]]) {
        const actual = [], expected = [];
        const reply = path => path === 'query' ? { ecode: queryCode, day } : { ecode: claimCode, pkg: [] };
        const logic = packagedLogic(pkg, id, sevenHashes[i], {
          player: { rule: { farm_sevenqiandao: true }, platform: 14, version: 1 }, activityName: id, activityType: 'farm',
          activityId: 'ActivitySevenDaySignEntranceController', logger: { log() {} },
          utils: { isActivityInPogress: () => start <= now && now <= end, convertPkgToStr() {} },
          ErrCode: { SUCCESSED: 'ok', FAILED: 'error', NOT_POGRESS: 'inactive' },
          cache: {
            get(key) { return now < (expires.get(key) ?? 0); },
            set(key, value, ttl) {
              assert.deepEqual([value, ttl], [true, 'tomorrow']);
              expires.set(key, start + (Math.floor((now-start)/86400)+1)*86400);
            },
          },
          delayRequest({ url, data }) { const path = url.slice(5); expected.push(['nc', path, { ...data }]); return reply(path); },
        });
        const status = await logic();
        const result = await runSharkActivity({ qq: 'seven-'+i+scenario, farmNowSeconds: () => now, magicPoolRewards: rewards,
          cgi: { callShark(channel, path, data) { actual.push([channel, path, data]); return { data: reply(path) }; } },
        }, id);
        assert.deepEqual(actual, expected);
        assert.equal(['claimed', 'online'].includes(result.status) ? 'ok' : result.status, status);
        assert.equal(result.actions, Number(claimCode === 0 && expected.some(([,path]) => path === 'exchange')));
      }
    }
  });
}

test('互动活动快照按原包名称区分放天灯和赏梅，独立开关支持兑换', () => {
  const lantern = 'Farm30FangTianDeng';
  const snapshot = getActivitiesSnapshot({ qq: 'festival-panel', farm: { activityDisabledIds: [lantern], activityAutoExchange: false } });
  for (const [id, name, act] of [
    [lantern, '农场放天灯', '2026001'], ['Farm30LaMeiXiang', '农场元旦腊梅香', '2026001'],
    ['Farm30FangYanHua', '农场放烟花', '2028001'], ['Farm30FengShouHaoLi', '农场丰收好礼', '2103001'],
  ]) {
    const row = snapshot.items.find(item => item.id === id);
    assert.equal(row.name, name);
    assert.equal(row.protocol, '{!nc}query?act=' + act);
    assert.equal(row.requiresExchange, true);
    assert.equal(row.enabled, id !== lantern);
  }
});

test('原包欢乐福袋按静态配置回读积分，第二次兑换的档位独立回放', async () => {
  const id = 'Farm30HuanLeFuDai';
  const hashes = ['379c9672fa15a2f018f1803a8bab80858565317d1485d9192c721490f8caa55c','762da69df34889afb6d4beb9c6ad426cac09d3ed2f3da76a8d7cccdf5bcac893'];
  const config = JSON.parse(readFileSync(new URL('../../../xml/UCConfig.json', import.meta.url), 'utf8'))
    .ActivityConfig.ActivityList.find(x => x.entranceController === 'ActivityFuDaoEntranceController');
  assert.equal(config.l_jf, undefined);
  for (const [i, pkg] of packages.entries()) {
    const requests = [];
    const logic = packagedLogic(pkg, id, hashes[i], {
      player: { rule: { farm_huanlefudai: true, farm_huanlefudai_exchange: true }, farm_vip_expired: 0 },
      activityId: config.entranceController, activityType: 'farm', activityName: id, timestamp: () => 1,
      utils: { isActivityInPogress: () => true, getFarmActivityInfo: () => config, isActivityLastDay: () => true, convertPkgToStr() {} },
      logger: { log() {} }, isExchangeTime: () => true, ErrCode: { FAILED: 'error', SUCCESSED: 'ok' },
      delayRequest({url, data}) {
        if (url === '{!nc}query') return { ecode: 0, vt2110: 0, vt2111: 0, l_limit: 0, l_times: 0, l_jf: 18 };
        requests.push({ ...data });
        return { ecode: requests.length === 1 ? 0 : -1, l_jf: 0 };
      },
    });
    assert.equal(await logic(), 'error');
    assert.deepEqual(requests, [{ act: '2083003', id: 1 }, { act: '2083003', id: 4 }]);
  }
});

const snowId = 'PastureBingXueDiaoYu';
const snowHashes = ['8605a3f1689604be8b3e1fafbf3835ef3b900792a4a2cdac3ef9b55515d5330b','57e7f5a8b3cef212f1b96a23ebce4143daedc8bef1fb870de41f40e06a808dc1'];
const snowConfig = parseSnowFishing(readFileSync(new URL('../../../xml/mcini_qzone.xml', import.meta.url), 'utf8'),
  readFileSync(new URL('../../../xml/mc_bingxuediaoyu_v732.xml', import.meta.url), 'utf8'));
for (const mode of ['closed','catch','threshold','before 20','at 20','cap','no exchange','catch failed','gift failed','trade failed']) {
  test('冰雪钓鱼双包回放 ' + mode, async t => {
    t.mock.method(globalThis, 'setTimeout', f => queueMicrotask(f));
    const end = Date.parse('2024-07-09T23:59:59+08:00') / 1000;
    const now = mode === 'closed' ? end+1 : mode === 'catch' ? end-86400 : end-(mode === 'before 20' ? 14400 : 14399);
    const rule = { pasture_bingxuediaoyu: true, pasture_bingxuediaoyu_exchange: mode !== 'no exchange' };
    const costs = [8, 15, 26, 35, 5], thresholds = [8, 12, 24, 32, 50];
    const info = { giftLimits: [...costs.map((n,i) => ({ name: 'limit'+(i+1), value: n+'|'+n })),
      ...thresholds.map((n,i) => ({ name: 'limit'+(i+6), value: String(n) }))],
      otherInfos: [1,2,3,4].map(i => ({ name: 'num'+i, value: '5' })), giftInfos: [] };
    function replies() {
      let bait = 2, fish = 78;
      return ({act, id}) => {
        if (act === '2186001') return { ecode: 0, vt1961: bait, vt2437: fish, vt2438: fish,
          l_diaoyu: mode === 'threshold' ? 48 : 7, l_diaoyu_limit: mode === 'threshold' ? 15 : 0,
          l_ym_limit_libao4: mode === 'cap' ? 5 : 4 };
        if (act === '2186002') return { ecode: mode === 'catch failed' ? -1 : 0, vt1961: --bait, vt2437: fish, vt2438: fish };
        if (act === '2186004') return { ecode: mode === 'gift failed' ? -2 : 0 };
        assert.equal(act, '2186003');
        fish -= costs[Number(id)-1];
        return { ecode: mode === 'trade failed' ? -3 : 0, vt1961: 0, vt2437: fish, vt2438: fish };
      };
    }
    const actual = [], reply = replies();
    const result = await runSharkActivity({ farmNowSeconds: () => now, magicPoolRewards: { snowFishing: snowConfig },
      cgi: { callShark(channel, path, data) { actual.push([channel,path,data]); return {data: reply(data)}; } } }, snowId, rule);
    for (const [i,pkg] of packages.entries()) {
      const expected = [], response = replies();
      let actions = 0;
      const logic = packagedLogic(pkg, snowId, snowHashes[i], {
        player: { rule }, activityId: 'SnowfishingAct', activityType: 'pasture', activityName: snowId, logger: {log() {}},
        ErrCode: { NOT_POGRESS: 'inactive', FAILED: 'error', SUCCESSED: 'ok' }, isExchangeTime: () => mode !== 'before 20',
        utils: { isActivityInPogress: () => mode !== 'closed', isActivityLastDay: () => mode !== 'catch',
          getActivityInfo: () => info, convertPkgToStr() {} },
        delayRequest({url,data}) {
          expected.push([url.slice(2,4),url.slice(5),{...data}]); const body = response(data);
          if (url.endsWith('exchange') && !body.ecode) actions++; return body;
        },
      });
      assert.equal(await logic(), ['claimed','online'].includes(result.status) ? 'ok' : result.status);
      assert.deepEqual(actual, expected);
      assert.equal(result.actions, actions);
    }
  });
}

test('冰雪钓鱼读取当前活动版本，忽略旧注释和其他活动的同名档位', () => {
  const ref = '<activityInfo url="https://appimg.qq.com/mc/data/activity_info_v_732.xml"/>';
  const window = '<activity id="SnowfishingAct" start_time="2024-07-03 09:30:00" expire_time="2024-07-09 23:59:59"/>';
  const entry = readFileSync(new URL('../../../xml/mc_bingxuediaoyu_v732.xml', import.meta.url), 'utf8');
  const other = '<Activity_Main_Info name="different"><limit_info name="limit1" value="99|99"/></Activity_Main_Info>';
  assert.deepEqual(parseSnowFishing(ref + window, other + entry + other), snowConfig);
  assert.equal(parseSnowFishing('<!--'+ref+'-->'+ref.replace('732','733')+window, entry), undefined);
  assert.equal(parseSnowFishing(ref+'<!--'+window+'-->', entry), undefined);
  assert.equal(parseSnowFishing(ref+window, '<!--'+entry+'-->'+other), undefined);
});

test('冰雪钓鱼在活动页显示可兑换；关闭兑换后仍按原生入口钓鱼', async t => {
  t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
  const calls = [];
  const ctx = { qq: 'snow-native', farm: { activityAutoExchange: false }, log() {},
    magicPoolRewards: {snowFishing: snowConfig}, farmNowSeconds: () => snowConfig.end,
    cgi: { callShark(channel, path, data) {
      calls.push([channel, path, data.act]);
      return {data: {ecode: 0, vt1961: path === 'query' ? 1 : 0, l_diaoyu: 0, l_diaoyu_limit: 0, vt2437: 80, vt2438: 80}};
    } },
  };
  const row = getActivitiesSnapshot(ctx).items.find(item => item.id === snowId);
  assert.equal(row.name, '牧场冰雪钓鱼');
  assert.equal(row.requiresExchange, true);
  await runActivitiesByDomain(ctx, 'ranch', {activityId: snowId});
  assert.deepEqual(calls, [['nc','query','2186001'], ['nc','exchange','2186002']]);
});

for (const farm of [true, false]) {
  test((farm ? '农场' : '牧场') + '两包月签到同时读取旧主页，分别处理回包并恢复各自日标记', async t => {
    const { openDb, upsertAccount } = await import('../src/db.ts');
    const { attachActivityCache, flushActivityCache } = await import('../src/shark/activityCache.ts');
    const { mkdtempSync, rmSync } = await import('node:fs');
    const { tmpdir } = await import('node:os');
    const { join } = await import('node:path');
    const dir = mkdtempSync(join(tmpdir(), 'shark-dual-signin-'));
    const db = openDb(dir);
    t.after(() => { db.close(); rmSync(dir, { recursive: true, force: true }); });
    const owner = upsertAccount('9030011', '月签到');
    t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
    const id = farm ? 'Farm30MonthSignin' : 'PastureMonthSignin';
    const midnight = Date.parse('2030-01-04T00:00:00+08:00') / 1000;
    let now = midnight - 1;
    const rule = { farm_month_signin: true, pasture_month_signin: true };
    function account() {
      const trace = [], credits = new Set();
      return { trace, credits, send(path, data) {
        trace.push([path, { ...data }]);
        if (path.endsWith('_home')) return { ecode: 0, today_signin: 0, month_days: 1, signin_can_draw_id: 7 };
        assert.ok(path.endsWith('_day'));
        const date = Math.floor((now + 28800) / 86400);
        if (credits.has(date)) return { ecode: -102 };
        credits.add(date);
        return { ecode: 0, month_days: 1, signin_can_draw_id: 7 };
      } };
    }
    const expected = account(), actual = account();
    function context() {
      const cgi = { callShark(_domain, path, data) { return { data: actual.send(path, data) }; } };
      attachActivityCache(cgi, owner.id);
      return { qq: owner.qq, uId: '10001', farm: {}, farmNowSeconds: () => now, cgi };
    }
    let ctx = context();
    const original = packages.map(pkg => {
      const expires = new Map();
      return packagedLogic(pkg, id, pkg[farm ? 1 : 2], { player: { rule }, activityName: id,
        ErrCode: { SUCCESSED: 'online', FAILED: 'error' }, utils: { convertPkgToStr: () => '' }, logger: { log() {} },
        cache: { get: key => now < (expires.get(key) ?? 0), set(key, value, until) {
          assert.equal(until, 'tomorrow');
          expires.set(key, (Math.floor((now + 28800) / 86400) + 1) * 86400 - 28800);
        } }, delayRequest: ({url, data}) => expected.send(url.slice(5), data) });
    });
    function startLocal() {
      return packages.map(([path]) => runSharkActivity(ctx, id, rule, path.split('/')[0]));
    }
    // Both editions start on the old date and receive their sign-in results on the new date.
    const jobs = startLocal();
    const originals = original.map(run => run());
    now = midnight;
    const statuses = await Promise.all(originals);
    const results = await Promise.all(jobs);
    assert.deepEqual(results.map(item => item.status === 'claimed' ? 'online' : item.status), statuses);
    assert.deepEqual(actual.trace, expected.trace);
    assert.equal(actual.trace.filter(([path]) => path.endsWith('_day')).length, 2);
    assert.equal(results.reduce((n, item) => n + item.actions, 0), 1);
    assert.deepEqual(actual.credits, expected.credits);
    now += 11;
    flushActivityCache(ctx.cgi, now);
    ctx = context();
    actual.trace.length = expected.trace.length = 0;
    await Promise.all(original.map(run => run()));
    await Promise.all(startLocal());
    assert.deepEqual(actual.trace, expected.trace);
    assert.equal(actual.trace.length, farm ? 2 : 0);
    now += 86400;
    actual.trace.length = expected.trace.length = 0;
    await Promise.all(original.map(run => run()));
    await Promise.all(startLocal());
    assert.deepEqual(actual.trace, expected.trace);
    assert.equal(actual.trace.filter(([path]) => path.endsWith('_day')).length, 2);
    assert.deepEqual(actual.credits, expected.credits);
    assert.equal(actual.credits.size, 2);
  });
}
