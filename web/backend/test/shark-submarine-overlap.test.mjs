import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { runSharkSubmarine } from '../src/workers/modules/submarineAuto.ts';
import { createFarmPlugin } from '../src/shark/farmPlugin/runtime.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const file = readFileSync(new URL('../../../_shark/农•功能[番茄]@0.0.1/src/farm/qt.jsc', import.meta.url));
assert.equal(createHash('sha256').update(file).digest('hex'), '79d3db90f025728b19fe455b905cc894b5a80ec37402e70a0144921fbc58a4fc');
const source = file.map(byte => byte ^ 123).toString();
const start = source.indexOf('async function passQt(');
assert.ok(start >= 0);
const passQt = '(' + source.slice(start, source.indexOf('\n}', start) + 2) + ')({})';

for (const first of ['番茄', '柠檬']) {
  for (const differentShips of [false, true]) {
    test(`潜艇共享账户：${first}先执行，${differentShips ? '两艘独立派遣' : '同船派遣'}`, async t => {
      t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
      const now = 400000;
      const ships = [1, 2].map(index => ({ index, status: 0, high: 9, stamp: 0 }));
      let oil = 80;
      const snapshots = [];
      const departures = [];
      function request(path, data) {
        if (path === 'query') {
          assert.equal(data.act, 2110001);
          snapshots.push(oil);
          return { ecode: 0, oil, level: 1, unlockArea: 1, vSubmarine: structuredClone(ships) };
        }
        assert.equal(path, 'exchange');
        assert.equal(data.act, 2110009);
        assert.equal(data.cmd, 'go');
        assert.equal(data.areaid, 1);
        const ship = ships[data.index - 1];
        assert.equal(ship.status, 0);
        assert.ok(oil >= 40);
        departures.push(ship.index);
        oil -= 40;
        Object.assign(ship, { status: 1, stamp: now + 1000 });
        return { ecode: 0 };
      }
      const tomato = () => runInNewContext(passQt, {
        player: { rule: { sendEnable: true, submarines: [{ index: 1, areaid: 1 }] } },
        timestamp: () => now, P: '', slog() {}, qtItemName: String, QT_SHIPS: [],
        QT_AREAS: [{ id: 1, areaOil: 40, minHigh: 5, maxHigh: 9, itemIds: [] }],
        bizUtils: { actpost: (_type, _name, url, data) => request(url.slice(5), data) },
      });
      const lemon = () => runSharkSubmarine({
        qq: 'overlap', farm: {}, farmNowSeconds: () => now, noteAction() {}, log() {},
        cgi: { callShark: (_channel, path, data) => ({ data: request(path, data) }) },
      }, { shipIdArr: [differentShips ? 2 : 1], areaIdArr: [1] });
      for (const run of first === '番茄' ? [tomato, lemon] : [lemon, tomato]) await run();
      assert.deepEqual(snapshots, [80, 40]);
      const expected = differentShips ? (first === '番茄' ? [1, 2] : [2, 1]) : [1];
      assert.deepEqual(departures, expected);
      assert.equal(oil, 80 - 40 * expected.length);
    });
  }
}

for (const first of ['番茄', '柠檬']) {
  test(`双插件并发，${first}先派遣时为另一艘船保留独立动作`, async t => {
    t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
    const now = 400000;
    const worker = Object.create(AccountWorker.prototype);
    worker.deepSeaQueue = Promise.resolve();
    const arrived = Promise.withResolvers(), release = Promise.withResolvers();
    const stock = [], departures = [];
    const ships = [1, 2].map(index => ({ index, status: 0, level: 1, high: 9, stamp: 0, skill: [0, 0, 0] }));
    let oil = 80;
    const cgi = { async callShark(domain, path, data) {
      assert.equal(domain, 'nc');
      if (path === 'query') {
        assert.equal(data.act, 2110001);
        stock.push(oil);
        return { data: { ecode: 0, oil, level: 1, unlockArea: 1, vSubmarine: structuredClone(ships) } };
      }
      assert.equal(path, 'exchange');
      assert.deepEqual(data, { act: 2110009, cmd: 'go', index: data.index, areaid: 1 });
      const ship = ships[data.index - 1];
      assert.equal(ship.status, 0);
      if (!departures.length) {
        arrived.resolve();
        await release.promise;
      }
      departures.push(ship.index);
      oil -= 40;
      Object.assign(ship, { status: 1, stamp: now + 1000 });
      return { data: { ecode: 0, stamp: ship.stamp } };
    } };
    const tomato = createFarmPlugin({ cgi, now: () => now, identity: () => ({ qq: 'owner', uid: '1', vipLevel: 0 }),
      log() {}, readCache: () => ({}), saveCache() {}, crops: () => [], itemName: String, otherConfig: () => ({}),
      lock: (key, run) => { assert.equal(key, 'qt'); return worker.withDeepSea(run); }, delay: async () => {} });
    const sendTomato = () => tomato.run({ enable_qt: true, sendEnable: true, submarines: [{ index: 1, areaid: 1 }] },
      () => true, true, 'qt');
    const sendLemon = () => worker.withDeepSea(() => runSharkSubmarine({ cgi, qq: 'owner', farm: {},
      farmNowSeconds: () => now, log() {}, noteAction() {} }, { shipIdArr: [2], areaIdArr: [1] }));
    const runs = first === '番茄' ? [sendTomato, sendLemon] : [sendLemon, sendTomato];
    const done = Promise.all(runs.map(run => run()));
    await Promise.race([arrived.promise, done.then(() => assert.fail('未发起派遣'))]);
    try { assert.deepEqual(stock, [80]); } finally { release.resolve(); }
    for (const result of await done) assert.ok(result.ok, result.summary);
    assert.deepEqual(stock, [80, 40]);
    assert.deepEqual(departures, first === '番茄' ? [1, 2] : [2, 1]);
    assert.equal(oil, 0);
  });
}
