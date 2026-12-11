import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { readFunctions } from '../scripts/shark-bytecode-functions.mjs';
import { createFarmPlugin } from '../src/shark/farmPlugin/runtime.ts';
import { originalCache } from './support/shark-01-cache-host.mjs';
import { HelperImmortals } from '../src/shark/farmHelperImmortals.ts';
import { runSharkPlugin } from '../src/shark/engine.ts';

const one = '农•功能[番茄]@0.0.1',
  five = '农场助手[毛巴马]@0.7.5';
const midnight = Date.parse('2026-12-09T00:00:00+08:00') / 1000;
const start = midnight + 12 * 3600;
function records(pkg, file, hash) {
  const bytes = readFileSync(new URL('../../../_shark/' + pkg + '/src/' + file + '.jsc', import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), hash);
  return readFunctions(bytes).rows.filter((r) => r.source);
}
const oneSource = records(one, 'farm/xiaoxian', '48fa0daf1da5e50e51c5bde5edd77a2eb3606df59bd958932c85e5676368f67f')
  .filter((r) => /^(async )?function /.test(r.source))
  .map((r) => r.source)
  .join('\n');
const actpost = records(one, 'utils', '33ccc307f2c295e1a6490616aca93570f94c001d7b1912a45895d5053ef54f4c').find(
  (r) => r.source.startsWith('async actpost('),
).source;
const rawFive = records(five, 'xiaoxian/logic', 'f1fdd048b501e185b352a8dbe37f4a836a54bcee1543c90d42f9a78eac773e31')
  .filter((r) => /^(async )?function /.test(r.source))
  .map((r) => r.source)
  .join('\n');
// Join the spawned job and bound only its outer cycle. All ten recommendations and callbacks run.
const spawn = 'addFriendsWithImmortals(); break;',
  loop = 'async function addFriendsWithImmortals() {\n  while (true)';
const normalized = rawFive.replaceAll('\r\n', '\n');
assert.equal(normalized.split(spawn).length, 2);
assert.equal(normalized.split(loop).length, 2);
const fiveSource = normalized
  .replace(spawn, 'await addFriendsWithImmortals(); break;')
  .replace(loop, loop.replace('while (true)', 'if (true)'));
const names = { 1: '小仙女', 2: '土地公', 3: '财神爷', 4: '仙皇' };
const guardian = { 92001: 1, 92002: 2, 92003: 3, 92004: 4 };
const identity = { qq: '10001', uid: '101', vipLevel: 0 };
const rows = [
  // Actual friends A and B, unilateral friend C, expired friend D.
  ['11', '211', 92001],
  ['12', '212', 92004],
  ['13', '213', 92001],
  ['14', '214', 92001],
  // Recommended strangers E and F, expired stranger G.
  ['21', '221', 92001],
  ['22', '222', 92004],
  ['23', '223', 92001],
].map(([uin, uId, id]) => ({ uin, uId, id }));
const person = (uin) => rows.find((r) => r.uin === uin);
function settings(split, remove) {
  return {
    '01': {
      enable_xiaoxian: true,
      getMoney: true,
      gongFdelect: [1],
      xiaoxian_addfris: [1],
      xiaoxian_interval: 30,
    },
    '05': {
      farm_enable: false,
      garden_enable: false,
      xiaoxian_enable: true,
      xiaoxian_modules: [1, 2],
      xiaoxian_dedicate: split ? [4] : [1],
      xiaoxian_add_friends: split ? [4] : [1],
      xiaoxian_delete_friend: remove,
      xiaoxian_interval: 1800,
    },
  };
}

function account(stale) {
  let now = start,
    source,
    salary = 60,
    wallet = 0;
  const friends = new Set(['11', '12', '13', '14']),
    offers = new Set(),
    pending = new Set();
  const trace = [],
    writes = [];
  const state = () => ({ salary, wallet, friends: [...friends], offers: [...offers], pending: [...pending] });
  function request(path, data) {
    const fields = Object.fromEntries(Object.entries(data).map(([k, v]) => [k, String(v)]));
    function write(kind, target, outcome) {
      writes.push({ source, kind, target, outcome });
    }
    let reply;
    if (trace.length >= 1500) throw Error('模拟请求超过场景上限');
    if (path === 'cgi_farm_sx_get_money') {
      write('money', identity.qq, salary);
      reply = { ecode: 0, money: salary };
      wallet += salary;
      salary = 0;
    } else if (path === 'cgi_farm_getFriendList') {
      const ids = fields.mod === 'friend' ? [...friends] : fields.uinlist.split(',').filter(Boolean);
      reply = ids.map((id) => ({ uin: id, uId: person(id).uId }));
    } else if (path === 'cgi_farm_sx_dedicate_list') {
      const p = rows.find((r) => r.uId === fields.ownerId);
      assert.ok(p);
      reply = { ecode: 0, id: p.id, validTime: ['14', '23'].includes(p.uin) ? start : start + 86400 };
    } else if (path === 'cgi_farm_sx_dedicate') {
      const p = rows.find((r) => r.uId === fields.ownerId);
      assert.ok(friends.has(p.uin));
      const code = p.uin === '13' ? -10002 : offers.has(p.uin) ? -11 : 0;
      if (code === 0) offers.add(p.uin);
      write('offer', p.uin, code);
      reply = { ecode: code, type: 0 };
    } else if (path === 'cgi_farm_friend' && fields.act === 's') {
      assert.equal(fields.id, '6');
      reply = { ecode: 0, list: ['21', '22', '23'].filter((id) => stale || !pending.has(id)) };
    } else if (path === 'cgi_farm_friend' && fields.act === 'invit') {
      const code = pending.has(fields.fuin) ? -11 : 0;
      pending.add(fields.fuin);
      write('invite', fields.fuin, code);
      reply = { ecode: code };
    } else if (path === 'cgi_farm_friend' && fields.act === 'del') {
      assert.equal(fields.fuin, '13');
      assert.ok(friends.delete(fields.fuin));
      write('delete', fields.fuin, 0);
      reply = { ecode: 0 };
    } else assert.fail('unexpected request ' + path);
    trace.push({ source, path, fields, reply: structuredClone(reply) });
    return structuredClone(reply);
  }
  return {
    trace,
    writes,
    state,
    accrue: (n) => {
      salary += n;
    },
    now: () => now,
    at: (t) => {
      now = t;
    },
    from: (k) => {
      source = k;
    },
    request,
  };
}

function original(sim, rules) {
  const request = ({ url, data }) => {
    assert.ok(url.startsWith('{!nc}'));
    return sim.request(url.slice(5), data);
  };
  const messages = [];
  const shared = {
    request,
    timestamp: sim.now,
    delay: async () => {},
    logger: { log: (s) => messages.push(String(s)), error() {} },
  };
  const cache = originalCache(sim.now),
    st = {};
  // 01 calls the host cache. The simulated account owns the daily receipts.
  return async (key) => {
    if (key === '01') {
      await runInNewContext('const bizUtils={' + actpost + '};\n' + oneSource + '\nrunXiaoxianAuto()', {
        ...shared,
        cache,
        pluginStatus: { other: { xiaoxian: st } },
        player: { uin: identity.qq, uid: identity.uid, rule: rules[key] },
        P: '小仙',
        GUARDIAN_ID_MAP: guardian,
        IMMORTAL_NAMES: names,
        slog() {},
        getNextDayMS: () => (midnight + 86400) * 1000,
      });
      assert.equal(st.ok, true, st.direction);
    } else {
      await runInNewContext(fiveSource + '\nxiaoxianMain()', {
        ...shared,
        player: { uin: identity.qq, uid: identity.uid, rule: rules[key] },
        gfcis: 0,
        IMMORTAL_ID_MAP: Object.fromEntries(Object.keys(names).map((k) => [k, 92000 + Number(k)])),
        IMMORTAL_NAME_MAP: Object.fromEntries(Object.entries(guardian).map(([id, k]) => [id, names[k]])),
      });
      return messages.at(-1);
    }
  };
}
function local(sim, rules) {
  const cgi = {
    async callShark(channel, path, data) {
      assert.equal(channel, 'nc');
      return { ok: true, data: sim.request(path, data) };
    },
  };
  let cache = {};
  const runtime = createFarmPlugin({
    cgi,
    now: sim.now,
    identity: () => identity,
    readCache: () => cache,
    saveCache: (v) => {
      cache = structuredClone(v);
    },
    delay: async () => {},
    log() {},
    crops: () => [],
    otherConfig: () => null,
    itemName: () => undefined,
    lock: (_key, fn) => fn(),
  });
  const helper = new HelperImmortals();
  return async (key) => {
    const result = await runSharkPlugin(key === '01' ? one : five, rules[key], {
      runFarmPluginExtras: (r) => runtime.run(r, () => true),
      runFarmHelperImmortals: (r) => helper.run(r, cgi, sim.now, false, async () => {}),
    });
    assert.equal(result.ok, true, result.summary);
    return result;
  };
}

for (const order of [
  ['01', '05'],
  ['05', '01'],
]) {
  for (const [label, split, stale, remove] of [
    ['同一目标，及时移除已申请推荐', false, false, true],
    ['同一目标，反复推荐，允许删除', false, true, true],
    ['同一目标，反复推荐，关闭删除', false, true, false],
    ['不同目标，反复推荐', true, true, true],
  ])
    test(order.join('→') + ' 小仙 ' + label, async () => {
      const runs = [];
      let originalSummary;
      for (const launch of [original, local]) {
        const sim = account(stale),
          run = launch(sim, settings(split, remove)),
          snapshots = [];
        for (const key of order) {
          sim.from(key);
          const reported = await run(key);
          if (key === '05') {
            if (launch === original) originalSummary = reported;
            else assert.ok(reported.summary.includes(originalSummary), reported.summary);
          }
          snapshots.push(sim.state());
        }
        const matches = (kind) => sim.writes.filter((w) => w.kind === kind);
        assert.deepEqual(
          matches('money').map((w) => [w.source, w.outcome]),
          [
            [order[0], 60],
            [order[1], 0],
          ],
        );
        const firstA = order[0] === '01' || !split;
        const attempts = matches('offer');
        for (const key of order) {
          const actual = attempts.filter((w) => w.source === key).map((w) => [w.target, w.outcome]);
          const good = key === '05' && split ? '12' : '11';
          const expected = [[good, key === order[1] && !split ? -11 : 0]];
          if (good === '11' && !(key === '01' && order[0] === '05' && remove && !split))
            expected.push(['13', -10002]);
          assert.deepEqual(actual, expected);
        }
        assert.deepEqual(
          matches('delete').map((w) => [w.source, w.target]),
          remove && !split ? [['05', '13']] : [],
        );
        const invites = matches('invite');
        for (const key of order) {
          const target = key === '05' && split ? '22' : '21';
          const count = stale ? (key === '05' ? 10 : 1) : key === order[0] || split ? 1 : 0;
          const successful = key === order[0] || split;
          assert.deepEqual(
            invites.filter((w) => w.source === key).map((w) => [w.target, w.outcome]),
            Array.from({ length: count }, (_, i) => [target, i === 0 && successful ? 0 : -11]),
          );
        }
        assert.deepEqual(snapshots[0].offers, [firstA ? '11' : '12']);
        assert.deepEqual(sim.state(), {
          wallet: 60,
          salary: 0,
          friends: remove && !split ? ['11', '12', '14'] : ['11', '12', '13', '14'],
          offers: split ? (firstA ? ['11', '12'] : ['12', '11']) : ['11'],
          pending: split ? (firstA ? ['21', '22'] : ['22', '21']) : ['21'],
        });
        // Revisit 01 at its normal interval. The server rejects duplicate offers and invitations.
        const mark = sim.writes.length;
        sim.accrue(7);
        sim.from('01');
        sim.at(start + 1799);
        const before = sim.trace.length;
        await run('01');
        assert.equal(sim.trace.length, before);
        sim.at(start + 1800);
        await run('01');
        assert.deepEqual(sim.writes.slice(mark), [
          { source: '01', kind: 'money', target: identity.qq, outcome: 7 },
          { source: '01', kind: 'offer', target: '11', outcome: -11 },
          ...(sim.state().friends.includes('13') ? [{source:'01',kind:'offer',target:'13',outcome:-10002}] : []),
          ...(stale ? [{source:'01',kind:'invite',target:'21',outcome:-11}] : []),
        ]);
        assert.equal(sim.state().wallet, 67);
        runs.push({ trace: sim.trace, writes: sim.writes, snapshots, final: sim.state() });
      }
      assert.deepEqual(runs[1], runs[0]);
    });
}

for (const coins of [60, 0]) {
  test('05 功德簿回包 ' + coins + ' 金币的提示与动作计数', async () => {
    const rules = settings(false, false);
    rules['05'].xiaoxian_modules = [2];
    rules['05'].xiaoxian_add_friends = [];
    let originalMessage;
    for (const launch of [original, local]) {
      const sim = account(false);
      sim.accrue(coins - 60);
      sim.from('05');
      const reported = await launch(sim, rules)('05');
      if (launch === original) {
        originalMessage = reported;
        assert.match(originalMessage, coins ? /金币x60/ : /尚未收到/);
      } else {
        assert.ok(reported.summary.includes(originalMessage), reported.summary);
        assert.equal(reported.actions, coins ? 1 : 0);
      }
      assert.equal(sim.state().wallet, coins);
      assert.equal(sim.writes.length, 1);
    }
  });
}

for (const remove of [false, true]) {
  test('05 逐好友供奉奖励、重试和单向好友提示，删除开关=' + remove, async () => {
    const offers = [
      {ecode:-10000, direction:'稍后再来'}, {ecode:0, type:0},
      ...[3, '7', 32, 99].map(item => ({ecode:0, type:'3', item, num:2})),
      {ecode:0, type:'06', num:60}, {ecode:0, type:'30', num:5},
      {ecode:0, type:101, num:2}, {ecode:-11}, {ecode:-10002},
    ];
    const friends = Array.from({length:10}, (_, i) => ({uin:String(41+i), uId:String(91+i)}));
    const rule = {xiaoxian_enable:true, xiaoxian_modules:[1], xiaoxian_dedicate:[2], xiaoxian_delete_friend:remove};
    const runs = [];
    for (const version of ['original','local']) {
      const trace = [], messages = [];
      let index = 0;
      function log(value) {
        const message = typeof value === 'object' ? JSON.stringify(value) : value;
        messages.push(message);
        trace.push(['log', message]);
      }
      function request(path, fields) {
        trace.push([path, {...fields}]);
        if (path === 'cgi_farm_getFriendList') return friends;
        if (path === 'cgi_farm_sx_dedicate_list') return {ecode:0, id:92002, validTime:start+1};
        if (path === 'cgi_farm_sx_dedicate') return offers[index++];
        assert.equal(path, 'cgi_farm_friend');
        return {ecode:0};
      }
      const delay = async ms => { trace.push(['wait', ms]); };
      if (version === 'original') {
        await runInNewContext(fiveSource + '\ndedicateToFriends()', {
          player:{rule}, gfcis:0, timestamp:()=>start,
          IMMORTAL_ID_MAP:{2:92002}, IMMORTAL_NAME_MAP:{92002:'土地公'},
          request:({url,data})=>request(url.slice(5), data), delay:s=>delay(s*1000),
          logger:{log},
        });
      } else {
        const cgi = {callShark:async (_, path, fields)=>({ok:true, data:request(path, fields)})};
        const round = await new HelperImmortals().run(rule, cgi, ()=>start, false, delay, log);
        assert.equal(round.actions, 8 + Number(remove));
        assert.deepEqual(round.summary.split(' / '), messages);
      }
      assert.equal(index, offers.length);
      assert.ok(messages.includes('当前已成功供奉8次'));
      runs.push({trace, messages});
    }
    assert.deepEqual(runs[1], runs[0]);
  });
}

test('仅开启邀请：05 原包“已申请”计提交次数，本地动作数计成功回包', async () => {
  const rules = settings(false, false);
  rules['05'].xiaoxian_modules = [];
  rules['01'].getMoney = false;
  rules['01'].gongFdelect = [];
  const traces = [];
  let originalSummary;
  for (const launch of [original, local]) {
    const sim = account(true),
      run = launch(sim, rules);
    sim.from('01');
    await run('01'); // One pending request already exists for E.
    sim.from('05');
    const reported = await run('05');
    assert.deepEqual(
      sim.writes.filter((w) => w.source === '05').map((w) => [w.kind, w.target, w.outcome]),
      Array.from({ length: 10 }, () => ['invite', '21', -11]),
    );
    assert.deepEqual(sim.state().pending, ['21']);
    if (launch === original) {
      originalSummary = reported;
      assert.match(reported, /已申请10人/);
    } else {
      assert.ok(reported.summary.includes(originalSummary), reported.summary);
      assert.equal(reported.actions, 0);
    }
    traces.push(sim.trace);
  }
  assert.deepEqual(traces[0], traces[1]);
});
