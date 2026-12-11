import assert from 'node:assert/strict';
import test from 'node:test';
import { CgiClient } from '../src/qq/cgi.ts';
import { prepareDesktopMagicTower } from '../src/workers/modules/magicPoolTower.ts';

const ok = (data = {}) => ({ ok: true, data: { ecode: 0, ...data } });
const page = (slots, maxTowerLayer, layer = 5) => ({
  show: Array.from({ length: slots }, (_, index) => index === 0 ? 41 : 0),
  layer, maxTowerLayer, vt1133: 50,
});

test('通天塔解锁按 show 长度与历史最高层 10、25、40、60 提交原版空表单', async () => {
  for (const [index, threshold] of [10, 25, 40, 60].entries()) {
    const slots = index + 1;
    const requests = [];
    let unlocked = false;
    let maxTowerLayer = threshold - 1;
    const cgi = new CgiClient({
      qq: '910062', gtk: () => 1, now: () => 1_700_000_000_000,
      async fetch(url, init) {
        const { pathname, searchParams } = new URL(url);
        const act = searchParams.get('act');
        if (act === '2010030') {
          requests.push([pathname, act]);
          return Response.json(ok(page(unlocked ? slots + 1 : slots, maxTowerLayer)).data);
        }
        const form = new URLSearchParams(init.body);
        requests.push([pathname, act, form.get('id'), form.get('index'), form.get('place')]);
        unlocked = true;
        return Response.json({ ecode: 0 });
      },
    });
    const confirmed = [];
    const input = {
      cgi, readHome: () => cgi.getMagicTower(), active: () => true,
      onUnlock: (slot) => confirmed.push(slot), onRetreat: async () => assert.fail('unexpected retreat'),
    };
    assert.equal((await prepareDesktopMagicTower(input)).home.show.length, slots);
    assert.deepEqual(requests, [['/cgi-bin/magicquery', '2010030']]);
    maxTowerLayer = threshold;
    assert.equal((await prepareDesktopMagicTower(input)).home.show.length, slots + 1);
    assert.deepEqual(requests.slice(1), [
      ['/cgi-bin/magicquery', '2010030'],
      ['/cgi-bin/magicexchange', '2010032', null, null, null],
      ['/cgi-bin/magicquery', '2010030'],
    ]);
    assert.deepEqual(confirmed, [slots + 1]);
  }
});

test('锁槽优先，按设定层下降五层，每次先按原出战名单补体力再回读', async () => {
  const requests = [];
  let home = page(2, 25, 18);
  const cgi = new CgiClient({
    qq: '910062', gtk: () => 1, now: () => 1_700_000_000_000,
    async fetch(url, init) {
      const { pathname, searchParams } = new URL(url);
      const act = searchParams.get('act');
      if (act === '2010030') {
        assert.equal(pathname, '/cgi-bin/magicquery');
        requests.push(['read', home.layer]);
        return Response.json(ok(home).data);
      }
      assert.equal(pathname, '/cgi-bin/magicexchange');
      assert.ok(['2010032', '2010035'].includes(act));
      const form = new URLSearchParams(init.body);
      requests.push([act, form.get('id'), form.get('index'), form.get('place')]);
      home = act === '2010032' ? page(3, 25, home.layer) : page(3, 25, home.layer - 5);
      return Response.json({ ecode: 0 });
    },
  });
  const readHome = () => cgi.getMagicTower();
  const result = await prepareDesktopMagicTower({
    cgi, readHome, active: () => true, retreatFloor: 13, onUnlock() {},
    async onRetreat(layer, before) { requests.push(['feed', layer, before.show]); },
  });
  assert.equal(result.home.layer, 8);
  assert.deepEqual(requests, [
    ['read', 18], ['2010032', null, null, null], ['read', 18],
    ['2010035', null, null, null], ['feed', 18, [41, 0, 0]], ['read', 13],
    ['2010035', null, null, null], ['feed', 13, [41, 0, 0]], ['read', 8],
  ]);
});

test('解锁或撤退的结果不明时只回读，首页未进展时结束本批，五层不触发指定层撤退', async () => {
  for (const [home, expected] of [[page(4, 60), 'NCMPTowerUnlock'], [page(1, 9, 6), 'NCMPTowerDown']]) {
    const requests = [];
    const result = await prepareDesktopMagicTower({
      cgi: { async callNCOnce(action) { requests.push(action); return { ok: false, data: { ecode: -10000 } }; } },
      async readHome() { requests.push('read'); return ok(home); },
      active: () => true, retreatFloor: 1,
      onUnlock() { assert.fail('unexpected confirmation'); },
      async onRetreat() { assert.fail('unexpected confirmation'); },
    });
    assert.deepEqual(result, {});
    assert.deepEqual(requests, ['read', expected, 'read']);
  }
  const fifthFloor = await prepareDesktopMagicTower({
    cgi: { async callNCOnce() { assert.fail('unexpected retreat'); } },
    async readHome() { return ok(page(1, 9, 5)); },
    active: () => true, retreatFloor: 1, onUnlock() {}, async onRetreat() {},
  });
  assert.equal(fifthFloor.home.layer, 5);
});

test('塔首页在等待期间停工时没有解锁写入', async () => {
  let active = true;
  const result = await prepareDesktopMagicTower({
    cgi: { async callNCOnce() { assert.fail('unexpected unlock'); } },
    async readHome() { active = false; return ok(page(1, 10)); },
    active: () => active, onUnlock() {}, async onRetreat() {},
  });
  assert.deepEqual(result, {});
});
