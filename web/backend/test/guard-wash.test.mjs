import assert from 'node:assert/strict';
import { test } from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS } from '../src/config.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { readMagicGuardSnapshots, washGuard } from '../src/workers/modules/guardWash.ts';

const index = 41;
const heroId = 7;
const hero = (rest = [5, 10, 12], level = 30) => ({
  heroIndex: index, heroId, heroLevel: level, nickName: '样本守卫',
  attack: 100, defend: 200, physical: 300, leftPhysical: 250,
  attackCanAdd: rest[0], defendCanAdd: rest[1], physicalCanAdd: rest[2],
});
const crop = (id, count) => ({ crop_id: id, crop_num: count });
const delta = (attack, defend, physical) => ({
  ok: true, data: { ecode: '0', addAttack: attack, addDefend: defend, addPhysical: physical },
});
const write = (id) => ['NCMPAddFood', { index, id, num: 50 }];

function fixture({ heroes = [hero()], crops = [[crop(11, 100)]], writes = [], homes = [], cachedShow = [index] } = {}) {
  const calls = [];
  const snapshots = [];
  const auth = [];
  const waits = [];
  const ctx = {
    active: () => true,
    cropType: (id) => [9, 10, 11].includes(id) ? 3 : 1,
    cachedShow: () => cachedShow,
    async readHome() {
      calls.push(['NCMPHome']);
      return homes.shift() ?? { ok: true, data: { show: [index] } };
    },
    cgi: {
      async callNC(action, params) {
        calls.push([action, params]);
        assert.equal(action, 'NCMPHero');
        assert.ok(heroes.length > 0, '意外重复查询守卫');
        const next = heroes.shift();
        return { ok: true, data: { ecode: 0, hero: Array.isArray(next) ? next : [next] } };
      },
      async getMagicCrops() {
        calls.push(['NCMPCrop']);
        assert.ok(crops.length > 0, '意外重复查询库存');
        return { ok: true, data: { ecode: 0, crop: crops.shift() } };
      },
      async callNCOnce(action, params) {
        calls.push([action, params]);
        assert.ok(writes.length > 0, '意外重复消耗果实');
        return writes.shift();
      },
    },
    updateHeroes: (rows) => snapshots.push(rows),
    onAuthExpired: (reason) => auth.push(reason),
    log() {},
    async wait(ms) { waits.push(ms); },
  };
  return { ctx, calls, snapshots, auth, waits, run: (mode, target = heroId) => washGuard(ctx, index, target, mode) };
}

const read = [['NCMPHero', {}], ['NCMPCrop']];
const readback = [['NCMPHome'], ...read];

test('守卫名单只从 heroId 与 heroLevel 读取种类和等级', () => {
  const aliases = { heroIndex: index, id: 8, level: 12 };
  const rows = [aliases, { ...aliases, heroId: null, heroLevel: null }, { ...aliases, ...hero() }];
  const guards = readMagicGuardSnapshots({ hero: rows }, [index], id => id === 7 ? '大圣' : '');
  assert.deepEqual(guards.map(h => [h.heroId, h.level, h.name]), [
    [0, 0, ' (Lv.0)'], [0, 0, ' (Lv.0)'], [7, 30, '大圣 (Lv.30)'],
  ]);
});

test('出战槽按完整编号匹配，守卫记录和属性保留有符号低 32 位', () => {
  const rows = [hero(), { ...hero(), heroIndex: '9007199254741033', heroId: '$100000008', attack: '4294967297' }];
  const guards = readMagicGuardSnapshots({ hero: rows }, ['$20000000000029', 41]);
  assert.deepEqual(guards.map(h => [h.index, h.heroId, h.attack]), [[41, 8, 1], [41, 7, 100]]);
});

test('守卫剩余体力独立读取，洗练体力增量只计入上限', async () => {
  const { leftPhysical, ...missing } = hero();
  const rows = [missing, { ...missing, leftPhysical: null }, hero()];
  assert.deepEqual(readMagicGuardSnapshots({ hero: rows }, [index]).map(h => h.leftPhysical), [0, 0, leftPhysical]);
  const sample = fixture({
    heroes: [hero(), { ...hero([0, 7, 10]), physical: 302, leftPhysical: 240 }],
    crops: [[crop(11, 100)], [crop(11, 50)]], writes: [delta(5, 3, 2)],
  });
  assert.equal((await sample.run('any')).ok, true);
  assert.deepEqual(sample.snapshots.map(([h]) => [h.leftPhysical, h.physical, h.physicalCanAdd]),
    [[250, 300, 12], [250, 302, 10], [240, 302, 10]]);
});

test('同编号同种类时依显示行洗练，回读缺行即停止', async () => {
  const first = hero([0, 0, 0]);
  const sample = fixture({
    heroes: [[first, hero()], [first]],
    writes: [delta(5, 3, 1)],
  });
  const result = await washGuard(sample.ctx, index, heroId, 'any', 1);
  assert.match(result.message, /已确认 1 轮.*选中的守卫已变化/);
  assert.deepEqual(sample.calls, [...read, write(11), ['NCMPHome'], ['NCMPHero', {}]]);
  assert.deepEqual(sample.snapshots[1].map(h => h.attack), [100, 105]);
});

test('同实例编号选择第二种守卫时仅更新该行', async () => {
  const first = { ...hero([0, 0, 0]), heroId: 8 };
  const sample = fixture({
    heroes: [[first, hero()], [first, hero([0, 7, 11])]],
    crops: [[crop(11, 100)], [crop(11, 50)]],
    writes: [delta(5, 3, 1)],
  });
  assert.equal((await sample.run('any')).ok, true);
  assert.deepEqual(sample.calls, [...read, write(11), ...readback]);
  assert.deepEqual(sample.snapshots[1].map(h => [h.heroId, h.attack]), [[8, 100], [7, 105]]);
});

test('守卫列表按出战槽位取守卫，洗练入口拒绝名单之外的目标', async () => {
  const another = { ...hero(), heroIndex: 22, heroId: 8 };
  const hidden = { ...hero(), heroIndex: 30, heroId: 9 };
  const all = [another, hidden, hero()];
  const show = [index, 0, '22', 999];
  assert.deepEqual(readMagicGuardSnapshots({ hero: all }, show).map(({ index }) => index), [index, 22]);
  assert.deepEqual(readMagicGuardSnapshots({ hero: all }, []), []);
  const repeated = { ...another, heroId: 3, nickName: '自定义昵称', heroLevel: 4 };
  const visible = readMagicGuardSnapshots({ hero: [another, repeated, hidden] }, [22], id => id === 3 ? '大圣' : '目录守卫');
  assert.deepEqual(visible.map(row => row.heroId), [8, 3]);
  assert.equal(visible[1].name, '大圣 (Lv.4)');

  const rejected = fixture({ heroes: [all], cachedShow: [22] });
  assert.match((await rejected.run('all')).message, /选中的守卫已变化/);
  assert.deepEqual(rejected.calls, [['NCMPHero', {}]]);
  assert.deepEqual(rejected.snapshots[0].map(({ index }) => index), [22]);

  const cold = fixture({ heroes: [all], cachedShow: null, homes: [{ ok: true, data: { ecode: '0', show: [] } }] });
  assert.match((await cold.run('all')).message, /选中的守卫已变化/);
  assert.deepEqual(cold.calls, [['NCMPHome'], ['NCMPHero', {}]]);
});

test('零增量回读后守卫离开出战名单时结束洗练', async () => {
  const fixtureState = fixture({
    heroes: [hero(), hero()], writes: [delta(0, 0, 0)],
    homes: [{ ok: true, data: { ecode: 0, show: [0, 22] } }],
  });
  assert.match((await fixtureState.run('any')).message, /已确认 1 轮.*选中的守卫已变化/);
  assert.deepEqual(fixtureState.calls, [...read, write(11), ['NCMPHome'], ['NCMPHero', {}]]);
  assert.deepEqual(fixtureState.snapshots.at(-1), []);

  const noRoster = fixture({ cachedShow: null, homes: [{ ok: true, data: { ecode: 0 } }] });
  assert.match((await noRoster.run('any')).message, /缺少出战守卫列表/);
  assert.deepEqual(noRoster.calls, [['NCMPHome']]);
});

test('任一项达到零即停止，按最大已知洗练果 ID 提交每轮 50 个', async () => {
  const testState = fixture({
    heroes: [hero(), hero([0, 7, 11])],
    crops: [[crop(8, 999), crop(9, 500), crop(11, 100)], [crop(11, 50)]],
    writes: [delta(5, 3, 1)],
  });
  assert.deepEqual(await testState.run('any'), { ok: true, message: '洗练完成，共 1 轮' });
  assert.deepEqual(testState.calls, [...read, write(11), ...readback]);
  assert.deepEqual(testState.waits, [1000]);
  assert.equal(testState.snapshots[1][0].attack, 105);
  assert.equal(testState.snapshots[1][0].attackCanAdd, 0);
  assert.equal(testState.snapshots.at(-1)[0].defendCanAdd, 7);
});

test('洗练按目录类型取最高编号，成功回包省略的属性按零增加', async () => {
  const testState = fixture({
    heroes: [hero(), hero([0, 10, 12])],
    crops: [[crop(30, 50), crop(31, 4), crop(99, 500), crop(11, 100)], [crop(11, 100)]],
    writes: [{ ok: true, data: { ecode: '0', addAttack: 5, addPhysical: null } }],
  });
  testState.ctx.cropType = (id) => [11, 30, 31].includes(id) ? 3 : 2;
  assert.deepEqual(await testState.run('any'), { ok: true, message: '洗练完成，共 1 轮' });
  assert.deepEqual(testState.calls, [...read, write(30), ...readback]);
  assert.equal(testState.snapshots[1][0].attack, 105);
  assert.equal(testState.snapshots[1][0].defend, 200);
  assert.equal(testState.snapshots[1][0].physical, 300);
});

test('洗到全部为零会跨过已零属性，改用仍达到原版库存阈值的果实', async () => {
  const testState = fixture({
    heroes: [hero(), hero([0, 0, 0]), hero([0, 0, 0])],
    crops: [[crop(12, 5000), crop(11, 50), crop(10, 5), crop(9, 100)], [crop(9, 100)], [crop(9, 100)]],
    writes: [delta(5, 1, 1), delta(0, 9, 11)],
  });
  assert.deepEqual(await testState.run('all'), { ok: true, message: '洗练完成，共 2 轮' });
  assert.deepEqual(testState.calls, [...read, write(11), write(10), ...readback, ...readback]);
  assert.deepEqual(testState.waits, [1000, 1000]);
});

test('原版等级限制、状态缺项和选中守卫变更均不会消耗果实', async () => {
  const lowAll = fixture({ heroes: [hero([5, 10, 12], 29)] });
  assert.match((await lowAll.run('all')).message, /30 级/);
  assert.deepEqual(lowAll.calls, read);
  const lowAny = fixture({ heroes: [hero([0, 10, 12], 29)] });
  assert.match((await lowAny.run('any')).message, /已有一项为 0/);
  assert.deepEqual(lowAny.calls, read);
  const lowAnyEligible = fixture({
    heroes: [hero([5, 10, 12], 29), hero([0, 7, 11], 29)],
    crops: [[crop(11, 100)], [crop(11, 50)]],
    writes: [delta(5, 3, 1)],
  });
  assert.equal((await lowAnyEligible.run('any')).ok, true);
  assert.deepEqual(lowAnyEligible.calls, [...read, write(11), ...readback]);
  const missing = fixture({ heroes: [{ ...hero(), defendCanAdd: undefined }] });
  assert.match((await missing.run('all')).message, /缺少等级或洗练属性/);
  assert.deepEqual(missing.snapshots, []);
  assert.deepEqual(missing.calls, [['NCMPHero', {}]]);
  const changed = fixture();
  assert.match((await changed.run('any', 8)).message, /守卫已变化/);
  assert.deepEqual(changed.calls, [['NCMPHero', {}]]);
});

test('确认的零增量回读后按新快照重判，属性和库存相同仍进入下一轮', async () => {
  const unchanged = fixture({
    heroes: [hero(), hero(), hero([0, 7, 11])],
    crops: [[crop(11, 100)], [crop(11, 100)], [crop(11, 50)]],
    writes: [{ ok: true, data: { ecode: 0 } }, delta(5, 3, 1)],
  });
  assert.deepEqual(await unchanged.run('any'), { ok: true, message: '洗练完成，共 2 轮' });
  assert.deepEqual(unchanged.calls, [...read, write(11), ...readback, write(11), ...readback]);

  const depleted = fixture({
    heroes: [hero(), hero(), hero()],
    crops: [[crop(11, 50)], [crop(11, 4)], [crop(11, 4)]],
    writes: [delta(0, 0, 0)],
  });
  assert.match((await depleted.run('all')).message, /已确认 1 轮.*没有足够的洗练果/);
  assert.deepEqual(depleted.calls, [...read, write(11), ...readback, ...readback]);
});

test('可执行的菜单在已达标或没有合格果实时也回读首页，且不提交洗练', async () => {
  const reached = fixture({ heroes: [hero([0, 1, 2]), hero([0, 1, 2])], crops: [[], []] });
  assert.deepEqual(await reached.run('any'), { ok: true, message: '已达到所选洗练条件' });
  assert.deepEqual(reached.calls, [...read, ...readback]);

  const empty = fixture({ heroes: [hero(), hero()], crops: [[], []] });
  assert.match((await empty.run('all')).message, /没有足够的洗练果/);
  assert.deepEqual(empty.calls, [...read, ...readback]);
});

test('业务拒绝、写入结果未确认、读回失败或授权过期时不会重发已尝试的洗练', async () => {
  const unresolved = [
    [{ ok: true, data: { ecode: 0, addAttack: '异常' } }, /未取得有效响应/],
    [{ ok: true, data: { ecode: 0, errorType: 'timeOut', addAttack: 5 } }, /未取得有效响应/],
    [{ ok: false, data: { ecode: -2, direction: '洗练果数量不足' } }, /洗练果数量不足/],
  ];
  for (const [reply, expected] of unresolved) {
    const attempt = fixture({
      heroes: [hero(), hero()],
      crops: [[crop(11, 100)], [crop(11, 50)]],
      writes: [reply],
    });
    assert.match((await attempt.run('any')).message, expected);
    assert.deepEqual(attempt.calls, [...read, write(11), ...readback]);
    assert.ok(attempt.snapshots.every(([row]) => row.attack === 100));
  }
  const readFailed = fixture({
    writes: [delta(5, 3, 1)],
    homes: [{ ok: false, message: '查询超时' }],
  });
  assert.match((await readFailed.run('any')).message, /已确认 1 轮.*查询超时/);
  assert.deepEqual(readFailed.calls, [...read, write(11), ['NCMPHome']]);
  const mismatched = fixture({
    heroes: [hero(), hero()],
    crops: [[crop(11, 100)], [crop(11, 50)]],
    writes: [delta(5, 3, 1)],
  });
  assert.match((await mismatched.run('any')).message, /仍为本轮提交前的守卫属性.*尚未达到/);
  assert.deepEqual(mismatched.calls, [...read, write(11), ...readback]);
  const expired = fixture({ writes: [{ ok: false, authExpired: true, message: '授权过期' }] });
  assert.equal((await expired.run('any')).ok, false);
  assert.deepEqual(expired.calls, [...read, write(11)]);
  assert.deepEqual(expired.auth, ['授权过期']);
});

test('洗练回包超时后用守卫与库存回读报告实际所见，达到目标也不增加确认轮数', async () => {
  const timeout = { ok: false, data: { ecode: -10000, errorType: 'timeOut' }, message: '请求超时' };
  const reached = fixture({
    heroes: [hero(), { ...hero([0, 10, 12]), attack: 105 }],
    crops: [[crop(11, 100)], [crop(11, 50)]],
    writes: [timeout],
  });
  assert.deepEqual(await reached.run('any'), {
    ok: true, message: '洗练回包待确认（请求超时）。回读已达到所选洗练条件，回读洗练果 #11 库存由 100 变为 50',
  });
  assert.deepEqual(reached.calls, [...read, write(11), ...readback]);
  assert.equal(reached.snapshots.at(-1)[0].attack, 105);

  const partial = fixture({
    heroes: [hero(), { ...hero([3, 10, 12]), attack: 102 }],
    crops: [[crop(11, 100)], [crop(11, 100)]],
    writes: [timeout],
  });
  assert.deepEqual(await partial.run('all'), {
    ok: false, message: '洗练回包待确认（请求超时）。回读守卫属性已变化，尚未达到所选条件，回读洗练果 #11 库存仍为 100',
  });
  assert.deepEqual(partial.calls, [...read, write(11), ...readback]);

  const depleted = fixture({
    heroes: [hero(), hero()], crops: [[crop(11, 50)], []], writes: [timeout],
  });
  assert.match((await depleted.run('any')).message, /回读守卫属性未变化.*回读库存中未列出洗练果 #11/);
  assert.deepEqual(depleted.calls, [...read, write(11), ...readback]);
});

test('确认的洗练已达目标但同编号库存仍旧时，区分确认轮数与回读库存', async () => {
  const state = fixture({
    heroes: [hero(), { ...hero([0, 8, 12]), attack: 105, defend: 202 }],
    crops: [[crop(11, 100)], [crop(11, 100)]], writes: [delta(5, 2, 0)],
  });
  assert.deepEqual(await state.run('any'), {
    ok: true, message: '洗练完成，共 1 轮。回读洗练果 #11 库存仍为 100',
  });
  assert.deepEqual(state.calls, [...read, write(11), ...readback]);
});

test('洗练等待或回包途中切换会话，旧批次不能提交或修改新会话的守卫状态', async () => {
  for (const beforeWrite of [true, false]) {
    const state = fixture({ writes: [{ ok: false, authExpired: true, message: '旧授权已过期' }] });
    let active = true;
    state.ctx.active = () => active;
    const originalWait = state.ctx.wait;
    state.ctx.wait = async (ms) => {
      await originalWait(ms);
      if (beforeWrite) active = false;
    };
    const originalCall = state.ctx.cgi.callNCOnce;
    state.ctx.cgi.callNCOnce = async (...args) => {
      const reply = await originalCall(...args);
      active = false;
      return reply;
    };
    assert.match((await state.run('any')).message, /会话已变化/);
    assert.deepEqual(state.calls, beforeWrite ? read : [...read, write(11)]);
    assert.equal(state.snapshots.length, 1);
    assert.deepEqual(state.auth, []);
  }
});

test('同账号只允许执行一个守卫洗练菜单动作', async () => {
  const { promise, resolve } = Promise.withResolvers();
  const testState = fixture({ heroes: [hero([0, 1, 2]), hero([0, 1, 2])], crops: [[], []] });
  const callNC = testState.ctx.cgi.callNC;
  testState.ctx.cgi.callNC = async (...args) => { await promise; return callNC(...args); };
  const worker = Object.assign(Object.create(AccountWorker.prototype), {
    userAction() {},
    log() {},
    session: { loggedIn: true, qq: '987650001' },
    farm: { autoMagicPool: false },
    workGate: () => () => false,
    cgi: testState.ctx.cgi,
    gamedata: { magicCrop: (id) => ({ type: testState.ctx.cropType(id) }) },
    magicPoolHome: { show: [index] },
    readMagicPoolHome: async () => ({ readId: 1, reply: await testState.ctx.readHome() }),
    hydrateMagicPoolHome() {},
    status: { farm: { magicPool: { heroes: [] } } },
  });
  const payload = { targetId: index, heroId, menu: 'MagicPoolMenu' };
  const first = worker.executePopupAction('洗练到任意一项为0', 'farm', payload);
  assert.deepEqual(await worker.executePopupAction('把所有项都洗到0', 'farm', payload), {
    ok: false, message: '本账号正在洗练守卫',
  });
  resolve();
  assert.equal((await first).ok, true);
  assert.deepEqual(testState.calls, [...read, ...readback]);
  assert.equal(worker.guardOperation, undefined);
  worker.session.loggedIn = false;
  assert.match((await worker.executePopupAction('把所有项都洗到0', 'farm', payload)).message, /账号未登录/);
  assert.deepEqual(testState.calls, [...read, ...readback]);
});

test('全部洗练按有符号 32 位余量合计决定是否提交', async () => {
  const current = hero([2147483647, 1, 0]);
  const sample = fixture({ heroes: [current, current], crops: [[crop(11, 100)], [crop(11, 100)]] });
  assert.equal((await sample.run('all')).ok, true);
  assert.deepEqual(sample.calls, [...read, ...readback]);
});

test('重号守卫只在选中行按 32 位更新属性和余量', async () => {
  const first = hero();
  const selected = { ...hero([1, -2147483648, 3]), attack: 2147483647 };
  const after = { ...hero([0, 2147483647, 2]), attack: -2147483648, defend: 201, physical: 301 };
  const sample = fixture({
    heroes: [[first, selected], [first, after]], crops: [[crop(11, 100)], [crop(11, 50)]],
    writes: [delta(1, 1, 1)],
  });
  assert.equal((await washGuard(sample.ctx, index, heroId, 'any', 1)).ok, true);
  assert.deepEqual(sample.calls, [...read, write(11), ...readback]);
  assert.deepEqual(sample.snapshots[1].map(h => [h.attack, h.defendCanAdd]), [[100, 10], [-2147483648, 2147483647]]);
});

test('同号洗练果按后行数量覆盖，缺数量或 null 清零后改用下一个合格编号', async () => {
  for (const last of [{ crop_id: 11 }, crop(11, null), crop(11, 4), crop(11, 5)]) {
    const selected = last.crop_num === 5 ? 11 : 10;
    const stock = [crop(9, 200), crop(11, 100), crop(10, 50), last];
    const sample = fixture({
      heroes: [hero(), hero([0, 9, 11])], crops: [stock, []], writes: [delta(5, 1, 1)],
    });
    assert.equal((await sample.run('any')).ok, true);
    assert.deepEqual(sample.calls, [...read, write(selected), ...readback]);
  }
});

test('洗练按完整整数辨别零增量，库存文本键与确认日志沿用原版', async () => {
  const before = [crop(11, '9007199254740993'), crop('011', 0), crop(10, 200)];
  const sample = fixture({
    heroes: [hero(), hero([0, 8, 10])], crops: [before, [crop(11, '9007199254740893')]],
    writes: [{ ok: true, data: { ecode: 0.5, addAttack: '4294967296', addDefend: 1, addPhysical: 1 } }, delta(5, 1, 1)],
  });
  const logs = [];
  sample.ctx.heroName = () => '大圣';
  sample.ctx.cropName = () => '洗练种子';
  sample.ctx.log = line => logs.push(line);
  assert.equal((await sample.run('any')).ok, true);
  assert.deepEqual(sample.calls, [...read, write(11), write(11), ...readback]);
  assert.equal(sample.snapshots[1][0].attack, 100);
  assert.equal(logs[0], '给守卫[大圣]使用洗练果实×50 攻击力+4294967296(5) 防御力+1(9) 体力+1(11)');
});

test('名单与库存的成功码按原文核对，异常回包不会触发洗练', async () => {
  for (const method of ['callNC', 'getMagicCrops']) {
    for (const ecode of ['00', '-0', undefined]) {
      const sample = fixture();
      const readRows = sample.ctx.cgi[method];
      sample.ctx.cgi[method] = async (...args) => {
        const reply = await readRows(...args);
        return { ...reply, data: { ...reply.data, ecode } };
      };
      assert.equal((await sample.run('any')).ok, false);
      assert.deepEqual(sample.calls, method === 'callNC' ? [read[0]] : read);
    }
  }
});

test('农场整页同步仅采用已确认的魔法池守卫及库存名称', async () => {
  const unknown = { ok: false, data: null, message: 'offline' };
  const session = { qq: '90101', uId: '80101', loggedIn: true, authMode: () => 'oauth', now: () => 1700000000000 };
  let ecode = '0';
  let rows = [hero()];
  const cgi = new Proxy({
    setPacing() {},
    async getMagicLand() { return { ok: true, data: { ecode: 0, show: [index], land: [{ landid: 1, crop_id: 11 }] } }; },
    async getMagicCrops() { return { ok: true, data: { ecode, crop: ecode === 0 ? [] : [{ crop_id: 11, name: ecode === '00' ? '错误名称' : '库存名称' }] } }; },
    async callNC(action) { return action === 'NCMPHero' ? { ok: true, data: { ecode, hero: rows } } : unknown; },
  }, { get: (target, key) => target[key] ?? (async () => unknown) });
  const game = { magicCrop: () => ({ name: '目录名称' }), magicHeroName: () => '守卫' };
  const worker = new AccountWorker(1, session, cgi, game, { push() {} }, FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
  for (const [code, roster, expectedCount, expectedName] of [
    ['0', [hero()], 1, '库存名称'], ['00', [], 1, '库存名称'], [0, [], 0, '目录名称'],
  ]) {
    ecode = code;
    rows = roster;
    assert.equal(await worker.refreshFarmData(), true);
    const pool = worker.snapshot().farm.magicPool;
    assert.equal(pool.heroes.length, expectedCount);
    assert.equal(pool.lands[0].cropName, expectedName);
  }
});
