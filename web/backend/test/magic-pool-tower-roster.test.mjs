import assert from 'node:assert/strict';
import test from 'node:test';
import { CgiClient } from '../src/qq/cgi.ts';
import { FarmEngine } from '../src/workers/farmEngine.ts';
import { magicTowerRestWindow, moveDesktopMagicTowerRoster } from '../src/workers/modules/magicPoolTowerRoster.ts';

const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data } });
const guard = (heroIndex, attack, defend, leftPhysical = 100) => ({ heroIndex, attack, defend, leftPhysical });

test('上阵按防御再按攻击，跳过队伍守卫和无体力守卫，仅填允许的空槽并提交原版字段', async () => {
  const requests = [];
  const rows = [
    guard(7, 30, 60), guard(9, 25, 60), guard(54, 999, 999), guard(56, 999, 800, 0),
    guard(41, 10, 20), guard(29, 100, 45),
  ];
  const cgi = new CgiClient({
    qq: '910075', gtk: () => 1, now: () => 1_700_000_000_000,
    async fetch(url, init) {
      const { pathname, searchParams } = new URL(url);
      const act = searchParams.get('act');
      const form = new URLSearchParams(init.body);
      requests.push([pathname, act, form.get('index'), form.get('cmd'), form.get('place')]);
      return Response.json(act === '2010047' ? ok({ hero: rows }).data : ok().data);
    },
  });
  const towerHome = { show: [41, 0, 0, 0] };
  const poolHome = { show: [7, 9, 0], teamshow: [54] };
  const result = await moveDesktopMagicTowerRoster({
    cgi, towerHome, poolHome, mode: 'deploy', squad: '3个', active: () => true, onMove() {},
  });
  const exchange = '/cgi-bin/magicexchange';
  assert.deepEqual(requests, [
    ['/cgi-bin/magicquery', '2010047', null, null, null],
    [exchange, '2010008', '7', 'down', null],
    [exchange, '2010031', '7', 'up', null],
    [exchange, '2010008', '9', 'down', null],
    [exchange, '2010031', '9', 'up', null],
  ]);
  assert.deepEqual(result.towerHome.show, [41, 7, 9, 0]);
  assert.deepEqual(result.poolHome.show, [0, 0, 0]);
  assert.deepEqual(towerHome.show, [41, 0, 0, 0]);
  assert.deepEqual(poolHome.show, [7, 9, 0]);
});

test('恢复先清空塔内槽，再按原版的攻击比较与防御累计顺序补魔法池', async () => {
  const requests = [];
  const result = await moveDesktopMagicTowerRoster({
    cgi: {
      async callNC() { return ok({ hero: [guard(7, 90, 20), guard(9, 42, 30), guard(12, 41, 40, 0), guard(99, 500, 500)] }); },
      async callNCOnce(action, fields) { requests.push([action, fields]); return ok(); },
    },
    towerHome: { show: [7, 0, 9] }, poolHome: { show: [8, 0, 0], teamshow: [99] },
    mode: 'restore', squad: '1个', active: () => true, onMove() {},
  });
  assert.deepEqual(requests, [
    ['NCMPTowerUD', { index: 7, cmd: 'down' }], ['NCMPTowerUD', { index: 9, cmd: 'down' }],
    ['NCMPUD', { index: 12, cmd: 'up' }], ['NCMPUD', { index: 9, cmd: 'up' }],
  ]);
  assert.deepEqual(result.towerHome.show, [0, 0, 0]);
  assert.deepEqual(result.poolHome.show, [8, 12, 9]);
});

test('来源下阵回包不明或停工时不提交目的地上阵', async () => {
  for (const paused of [false, true]) {
    const calls = [];
    let active = true;
    const unknown = { ok: false, data: { ecode: -10000 } };
    const result = await moveDesktopMagicTowerRoster({
      cgi: {
        async callNC() { return ok({ hero: [guard(7, 90, 20)] }); },
        async callNCOnce(action, fields) { calls.push([action, fields]); active = !paused; return paused ? ok() : unknown; },
      },
      towerHome: { show: [0] }, poolHome: { show: [7], teamshow: [] },
      mode: 'deploy', squad: '全上', active: () => active, onMove: () => assert.fail('unexpected move log'),
    });
    assert.deepEqual(calls, [['NCMPUD', { index: 7, cmd: 'down' }]]);
    assert.deepEqual(result.poolHome.show, [paused ? 0 : 7]);
    assert.deepEqual(result.towerHome.show, [0]);
    assert.equal(result.stopped, paused ? undefined : unknown);
  }
});

test('新一轮塔内次数不足时恢复魔法池，禁止回阵选项保持现有塔名单', async () => {
  for (const mpNoUp of [false, true]) {
    const requests = [];
    const engine = new FarmEngine();
    const result = await engine.runMagicTower({
      farm: { autoMpTowerSquad: '全上', mpNoUp },
      magicPoolHome: { show: [0], teamshow: [] },
      cgi: {
        async getMagicTower() { return ok({ show: [7], maxTowerLayer: 9, layer: 8, vt1133: 49 }); },
        async callNC(action) { requests.push(action); return ok({ hero: [guard(7, 90, 20)] }); },
        async callNCOnce(action, fields) { requests.push([action, fields]); return ok(); },
      },
      noteAction() {}, log() {},
    }, () => true);
    assert.equal(result, true);
    assert.deepEqual(requests, mpNoUp ? [] : [
      'NCMPHero', ['NCMPTowerUD', { index: 7, cmd: 'down' }], ['NCMPUD', { index: 7, cmd: 'up' }],
    ]);
  }
});

test('通天塔避让服务器 7、13、19 点的最后十分钟', () => {
  const time = (hour, minute) => Date.UTC(2026, 0, 2, hour - 8, minute) / 1000;
  for (const hour of [7, 13, 19]) {
    assert.equal(magicTowerRestWindow(time(hour, 49)), false);
    assert.equal(magicTowerRestWindow(time(hour, 50)), true);
    assert.equal(magicTowerRestWindow(time(hour, 59)), true);
    assert.equal(magicTowerRestWindow(time(hour + 1, 0)), false);
  }
});
