import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { createFarmPlugin } from '../src/shark/farmPlugin/runtime.ts';
import { runSharkSubmarine } from '../src/workers/modules/submarineAuto.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';

const now = 400000;
const cost = 40;
const arrival = now + 1000;
function artifact(path, digest) {
  const bytes = readFileSync(new URL('../../../_shark/' + path, import.meta.url));
  assert.equal(createHash('sha256').update(bytes).digest('hex'), digest);
  return bytes.map(byte => byte ^ 123);
}
const tomato = artifact('农•功能[番茄]@0.0.1/src/farm/qt.jsc',
  '79d3db90f025728b19fe455b905cc894b5a80ec37402e70a0144921fbc58a4fc').toString();
const lemon = artifact('潜艇自动化[柠檬]@1.0.8/plugin.jsc',
  'a6a4ab1d5f1ea16ccf0ff46360e6728cd2a79c9b08d041d8bd0df5225bc1c416');
function functionText(source, start, endMarker) {
  assert.ok(start >= 0);
  const end = source.indexOf(endMarker, start);
  assert.ok(end > start);
  return source.slice(start, end + endMarker.length).toString();
}
const tomatoRound = functionText(tomato, tomato.indexOf('async function passQt('), '\n}');
const lemonFunction = offset => functionText(lemon, offset, '\r\n}');
const loop = lemonFunction(56190);
assert.ok(loop.endsWith('} while (1);\r\n}'));
const lemonRound = [8109, 13434, 30908, 31289, 32256].map(lemonFunction).join('\n')
  + '\n(' + loop.replace('} while (1);\r\n}', '} while (false);\r\n}') + ')()';

function originalRunners(request, rule, clock) {
  return {
    tomato: () => runInNewContext('(' + tomatoRound + ')({})', {
      player: { rule: rule.tomato }, timestamp: clock, P: '', slog() {}, QT_SHIPS: [], qtItemName: String,
      QT_AREAS: [{ id: 1, areaOil: cost, minHigh: 5, maxHigh: 9, itemIds: [] }],
      bizUtils: { actpost: (_sec, _label, url, data) => request(url.slice(5), data) },
    }),
    lemon: () => runInNewContext(lemonRound, {
      DATA_CACHE: {}, timestamp: 0, warningStop() {}, warningStart() { assert.fail('原包主循环发生异常'); },
      shark: { rule: rule.lemon, selfUin: 'owner', getFarmTime: clock, delay() {},
        logger: { log() {}, warn() {}, error() {} }, reqest: ({url, data}) => request(url.slice(5), data) },
    }),
  };
}

function localRunners(request, rule, clock) {
  const worker = Object.create(AccountWorker.prototype);
  worker.deepSeaQueue = Promise.resolve();
  const cgi = { callShark(channel, path, data) {
    assert.equal(channel, 'nc');
    return { data: request(path, data) };
  }};
  const plugin = createFarmPlugin({ cgi, now: clock, identity: () => ({qq:'owner',uid:'1',vipLevel:0}),
    log() {}, readCache: () => ({}), saveCache() {}, crops: () => [], otherConfig: () => ({}), itemName: String,
    lock: (key, run) => { assert.equal(key, 'qt'); return worker.withDeepSea(run); }, delay: async () => {} });
  return {
    tomato: () => plugin.run(rule.tomato, () => true, true, 'qt'),
    lemon: () => worker.withDeepSea(() => runSharkSubmarine({
      cgi, qq: 'owner', farm: {}, farmNowSeconds: clock, noteAction() {}, log() {},
    }, rule.lemon)),
  };
}

// The primary validates each go. Only the second round's query reads the lagging replica.
async function replay(makeRunners, order, { different, initial, staleShips, staleOil }) {
  const target = { tomato: 1, lemon: different ? 2 : 1 };
  const initialShips = [1, 2].map(index => ({ index, status: 0, stamp: 0, high: 9, level: 1, skill: [] }));
  const ships = structuredClone(initialShips);
  let oil = initial, round = 0;
  const trace = [];
  function request(path, data) {
    const actor = order[round % 2];
    if (path === 'query') {
      assert.deepEqual({...data}, actor === 'tomato' ? {act:2110001} : {act:2110001, uin:'owner'});
      const replica = round === 1;
      const readOil = replica && staleOil ? initial : oil;
      const readShips = replica && staleShips ? initialShips : ships;
      trace.push([actor, 'read', readOil, readShips.map(s => s.status)]);
      return { ecode: 0, oil: readOil, unlockArea: 1, level: 1, vSubmarine: structuredClone(readShips) };
    }
    assert.equal(path, 'exchange');
    assert.deepEqual({...data}, { act:2110009, cmd:'go', index:target[actor], areaid:1 });
    const ship = ships[data.index - 1];
    const reason = ship.status ? '艇已派出' : oil < cost ? '燃油不足' : '成功';
    if (reason === '成功') {
      oil -= cost;
      Object.assign(ship, {status:1, stamp:arrival});
    }
    trace.push([actor, 'ack', data.index, reason, oil]);
    return reason === '成功' ? {ecode:0,stamp:arrival} : {ecode:1,direction:reason};
  }
  const rules = { tomato: {enable_qt:true, sendEnable:true, submarines:[{index:target.tomato,areaid:1}]},
    lemon: {shipIdArr:[target.lemon],areaIdArr:[1]} };
  const runners = makeRunners(request, rules, () => now + (round >= 2 ? 10 : 0));
  for (const actor of [...order, ...order]) {
    await runners[actor]();
    trace.push([actor, 'end', ++round]);
  }
  return trace;
}

// secondOutcome describes the second client's write and its reply (or a client-side skip).
const scenarios = [
  ['整份快照滞后，同船', false, 80, true, true, '艇已派出'],
  ['整份快照滞后，异船且油足', true, 80, true, true, '成功'],
  ['整份快照滞后，异船且油尽', true, 40, true, true, '燃油不足'],
  ['只有燃油滞后，同船', false, 80, false, true, '跳过'],
  ['只有燃油滞后，异船且油尽', true, 40, false, true, '燃油不足'],
  ['只有船态滞后，同船且油足', false, 80, true, false, '艇已派出'],
  ['只有船态滞后，异船且油尽', true, 40, true, false, '跳过'],
];
for (const order of [['tomato','lemon'], ['lemon','tomato']]) {
  for (const [name, different, initial, staleShips, staleOil, secondOutcome] of scenarios) {
    test(order.join(' → ') + ' · ' + name, async t => {
      t.mock.method(globalThis, 'setTimeout', callback => queueMicrotask(callback));
      const options = { different, initial, staleShips, staleOil };
      const firstShip = order[0] === 'lemon' && different ? 2 : 1;
      const secondShip = different ? 3 - firstShip : firstShip;
      const afterFirst = firstShip === 1 ? [1,0] : [0,1];
      const remaining = initial - cost - (secondOutcome === '成功' ? cost : 0);
      const finalShips = secondOutcome === '成功' ? [1,1] : afterFirst;
      const [a,b] = order;
      const expected = [
        [a,'read',initial,[0,0]], [a,'ack',firstShip,'成功',initial-cost], [a,'end',1],
        [b,'read',staleOil ? initial : initial-cost,staleShips ? [0,0] : afterFirst],
        ...(secondOutcome === '跳过' ? [] : [[b,'ack',secondShip,secondOutcome,remaining]]), [b,'end',2],
        [a,'read',remaining,finalShips], [a,'end',3], [b,'read',remaining,finalShips], [b,'end',4],
      ];
      const reference = await replay(originalRunners, order, options);
      assert.deepEqual(reference, expected);
      assert.deepEqual(await replay(localRunners, order, options), reference);
    });
  }
}
