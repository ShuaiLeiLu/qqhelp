import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { runInNewContext } from 'node:vm';
import { FARM_DEFAULTS } from '../src/config.ts';
import { runSharkPlugin } from '../src/shark/engine.ts';
import { runFamilyTechUpgrade } from '../src/workers/modules/familyTech.ts';
import { embedHeroGems, runGemSynthRound } from '../src/workers/modules/gemSynth.ts';
import { syncGuardEquips } from '../src/workers/modules/guardEquip.ts';
import { runStorageFruitLock } from '../src/workers/modules/storageLock.ts';

for (const staleInventory of [false, true]) {
  test('gem synthesis follows material availability, stale reply=' + staleInventory, async t => {
    t.mock.method(globalThis, 'setTimeout', fn => queueMicrotask(fn));
    const available = staleInventory ? 3 : 903;
    let writes = 0;
    const result = await runGemSynthRound({
      uId: 'gem-stock-' + staleInventory,
      farm: { ...FARM_DEFAULTS, mpGemTypes: ['红玛瑙'], mpGemTargetLevel: 2, mpGemEmbedOn: false },
      log() {}, noteAction() {},
      cgi: { async callShark(channel, path, data) {
        if (path.endsWith('2010058')) return { data: { code: 1, vt2786: available } };
        assert.equal(path, 'magicexchange?act=2010072');
        assert.equal(data.id, 2786);
        writes++;
        assert.ok(writes <= (staleInventory ? 2 : 301));
        if (staleInventory && writes === 1) return { data: { code: 1, vt2786: 3, vt2787: 1 } };
        return { data: { code: 1 } };
      } },
    }, true);
    assert.equal(result.totalSynth, staleInventory ? 2 : 301);
    assert.equal(writes, result.totalSynth);
  });
}

test('clearing gem types skips synthesis and embedding', async () => {
  assert.deepEqual(FARM_DEFAULTS.mpGemTypes, []);
  assert.equal(FARM_DEFAULTS.mpGemRoundGap, 6);
  const r = await runGemSynthRound({ uId: 'empty', farm: { ...FARM_DEFAULTS, mpGemTypes: [] },
    cgi: { callShark: assert.fail } });
  assert.equal(r.totalSynth, 0);
  assert.equal(r.embedded, 0);
});

test('a manual single technology upgrade preserves the configured reserve at equality', async () => {
  const acts = [];
  const ctx = { farm: { familyTechKeepPoints: 30000 }, log() {}, cgi: {
    async callShark(_domain, _path, params) {
      acts.push(params.act);
      return { ok: true, data: { code: 1, techpoint: 30005, c_52700: 5 } };
    },
  } };
  const result = await runFamilyTechUpgrade(ctx, { singleTechId: 1 });
  assert.deepEqual(acts, ['index']);
  assert.equal(result.upgraded, 0);
  assert.match(result.summary, /科技点不足/);
});

test('gem plugin dispatches with the saved gem types and the original manifest interval', async () => {
  const r = await runSharkPlugin('宝石合成[佚名]@1.1.0', { gemTypes: ['红玛瑙'] }, {
    async runGemSynth(rule) {
      assert.deepEqual(rule.gemTypes, ['红玛瑙']);
      assert.equal(rule.roundGap, '6');
      return { ok: true, totalSynth: 2, embedded: 1, summary: '已完成' };
    },
  });
  assert.equal(r.actions, 3);
  assert.equal(r.ok, true);
});

test('embedding observes other slots filled by the server response', async t => {
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const slots = [];
  const r = await embedHeroGems({
    uId: 'embed', farm: { ...FARM_DEFAULTS, mpGemEmbedLv: 1 },
    cgi: { async callShark(_domain, path, params) {
      if (path.endsWith('2010058')) return { data: { code: 1, vt2787: 1, vt2786: 1 } };
      if (path.endsWith('2010039')) return { data: { code: 1,
        equip: [{ heroIndex: 1, equipIndex: 9, equipType: 1, gem: [0, 0] }] } };
      slots.push(params.place);
      return { data: { code: 1, equipAttr: { gem: [2787, 2786] } } };
    } }, log() {}, noteAction() {},
  }, 1);
  assert.deepEqual(slots, [1]);
  assert.equal(r.done, 1);
});

test('guard plugin waits for panel sync without startup traffic', async () => {
  const log = [];
  const result = await runSharkPlugin('守卫装备管理[佚名]@1.0.0', {}, { cgi: { callShark: assert.fail },
    log: (_channel, message) => log.push(message) });
  assert.deepEqual(log, ['守卫装备管理启动(静默模式, 按需同步)', '品质排除: 无', '待命中']);
  assert.equal(result.ok, true);
  assert.equal(result.actions, 0);
});

test('guard panel reuses its snapshot for less than one minute on a double-empty reply', async t => {
  let now = 1000, empty = false;
  t.mock.method(Date, 'now', () => now);
  const ctx = { uId: 'a', log() {}, cgi: { callShark(_channel, _path, params) {
    return { data: empty ? { code: 0 } : params.act === '2010058'
      ? { code: 1, hero: [{ heroIndex: 1 }] } : { code: 1, equip: [{ equipIndex: 7 }] } };
  } } };
  await syncGuardEquips(ctx);
  empty = true;
  now += 59999;
  assert.equal((await syncGuardEquips(ctx)).heroes.length, 1);
  now++;
  assert.equal((await syncGuardEquips(ctx)).heroes.length, 0);
});

test('family tech plugin uses the saved plan and default reserve', async () => {
  const r = await runSharkPlugin('家族科技升级[佚名]@1.0.0', { techName: '远征队伍=2' }, {
    async runFamilyTech(rule) {
      assert.equal(rule.techName, '远征队伍=2');
      assert.equal(rule.reservePoint, 30000);
      return { ok: true, upgraded: 1, summary: '远征队伍升到 2 级' };
    },
  });
  assert.equal(r.actions, 1);
  assert.equal(r.ok, true);
});

test('warehouse plugin passes its saved categories to the classifier', async () => {
  const r = await runSharkPlugin('农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0', { isLock7: 4 }, {
    runStorageLock: async rule => {
      assert.equal(rule.isLock7, 4);
      return { ok: false, authExpired: true, summary: '过期', actions: 2 };
    },
  });
  assert.equal(r.ok, false);
  assert.equal(r.actions, 2);
  assert.equal(r.authExpired, true);
});

test('warehouse counts only confirmed crop and fish lock replies', async () => {
  const calls = [];
  const data = {
    cgi_farm_seedhb: { ecode: 0, seedList: [] },
    cgi_farm_getusercrop: { crop: [{ cId: 2, cName: '白萝卜', isLock: 2 }] },
    cgi_fish_user_rep: [{ fid: 2, lock: 0 }],
    cgi_farm_set_lock: {},
    cgi_fish_rep_lock: { code: 0 },
  };
  const result = await runStorageFruitLock({
    farm: { ...FARM_DEFAULTS, storageLockFoodFest: '1', storageLockOrderHouse: '1' },
    cgi: { async callShark(_domain, path) { calls.push(path); return { ok: true, data: data[path] }; } },
    log() {}, noteAction() {},
  }, { manual: true });
  assert.ok(calls.includes('cgi_farm_set_lock'));
  assert.ok(calls.includes('cgi_fish_rep_lock'));
  assert.equal(result.locked, 0);
});

test('warehouse actions match the packaged fruitLock function on overlapping categories', async t => {
  const file = new URL('../../../_shark/农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0/main.jsc', import.meta.url);
  const bytes = readFileSync(file);
  assert.equal(createHash('sha256').update(bytes).digest('hex'),
    '41a94e7028811dd9c88c50e347fdb75262887c5029b5190f62bf3c0789639257');
  const decoded = bytes.map(b => b ^ 0x7b).toString('utf8');
  const start = decoded.indexOf('async function fruitLock()');
  assert.ok(start >= 0);
  const fn = decoded.slice(start, decoded.indexOf('\n}', start) + 2);
  const data = {
    cgi_farm_seedhb: { ecode: 0, seedList: [{ id: 999 }] },
    cgi_farm_getusercrop: { crop: [999, 747, 4, 2, 40, 10001].map(cId =>
      ({ cId, cName: '作物' + cId, level: 1, price: 10, isLock: cId === 10001 ? 1 : 2 })) },
    cgi_fish_user_rep: [{ fid: 2, lock: 0 }, { fid: 999, lock: 1 }],
    cgi_farm_set_lock: { ecode: 0 }, cgi_fish_rep_lock: { code: 1 },
  };
  const trace = calls => (url, args) => {
    const path = url.replace(/^\{!\w+\}/, '');
    assert.ok(Object.hasOwn(data, path), path);
    calls.push([url, Object.fromEntries(Object.entries(args).map(([k, v]) => [k, String(v)]))]);
    return structuredClone(data[path]);
  };
  const expected = [], actual = [];
  const request = trace(expected);
  const rule = { isLock1: 1, isLock2: 1, isLock3: 2, isLock4: 1, isLock5: 2,
    isLock6: 1, isLock7: 2, isLock8: 1, isLock9: 1 };
  await runInNewContext('(' + fn + ')()', {
    player: { rule, uin: '1234' }, time: { getDayOfWeek: () => 1, getHours: () => 12 },
    delay() {}, logger: { log() {} }, request: ({ url, data }) => request(url, data),
  });
  t.mock.method(globalThis, 'setTimeout', cb => queueMicrotask(cb));
  const local = trace(actual);
  await runStorageFruitLock({
    qq: '1234', farmNowSeconds: () => Date.parse('2026-12-07T12:00:00+08:00') / 1000, farm: { ...FARM_DEFAULTS, storageLockFoodFest: '1', storageLockJieqiCurr: '1',
      storageLockJieqiPast: '2', storageLockPlaneOrder: '1', storageLockXiaotan: '2',
      storageLockWorkshop: '1', storageLockOtherUnlock: '2', storageLockOrderHouse: '1', storageLockGrass: '1' },
    cgi: { callShark: (channel, path, params) => ({ ok: true, data: local('{!' + channel + '}' + path, params) }) },
    log() {}, noteAction() {},
  }, { manual: true, sharkRules: true });
  assert.deepEqual(actual, expected);
});

test('番茄农牧功能在子项全关时不读取主页、种子、大厅或大树', async () => {
  for (const dir of ['农•功能[番茄]@0.0.1','牧•功能[番茄]@0.0.1']) {
    const result = await runSharkPlugin(dir, {}, { cgi: { callShark: assert.fail } });
    assert.equal(result.actions, 0);
  }
});
