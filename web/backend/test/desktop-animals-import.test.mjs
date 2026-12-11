import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdtempSync, readFileSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { importDesktopAnimals, readDesktopAnimals } from '../src/desktopAnimalsImport.ts';
import { RanchEngine } from '../src/workers/ranchEngine.ts';
import { RANCH_DEFAULTS } from '../src/config.ts';
import { claimRanchFarmWake, consumeRanchFriendObservation, loadRanchFriendObservations, openDb, ranchAnimalImportRevision, saveRanchFriendObservation, upsertAccount } from '../src/db.ts';
import { DESKTOP_RANCH_CACHE_PREFIX, desktopRanchDay, ranchFriendActiveAt, ranchFriendListTiming, ranchFriendRevisitDue, readCachedRanchFriend } from '../src/workers/modules/ranchProducts.ts';

test('Jet 日期零、空值和不足一秒的时刻分别读回，命令行重复导入保留两栏快照', { skip: process.platform !== 'win32' }, t => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-animals-jet-'));
  t.after(() => rmSync(directory, { recursive: true, force: true }));
  const path = join(directory, 'Animals.mdb');
  const powershell = join(process.env.WINDIR, process.arch === 'ia32' ? 'System32' : 'SysWOW64',
    'WindowsPowerShell', 'v1.0', 'powershell.exe');
  execFileSync(powershell, ['-NoProfile', '-NonInteractive', '-Command', `
    $ErrorActionPreference = 'Stop'
    $catalog = New-Object -ComObject ADOX.Catalog
    $catalog.Create("Provider=Microsoft.Jet.OLEDB.4.0;Data Source=$env:ANIMALS_TEST_PATH")
    $db = $catalog.ActiveConnection
    [void]$db.Execute('CREATE TABLE Animals (uId TEXT(32), sId LONG, AnimalID LONG, NowStatus LONG, NextStatus LONG, HouseType BIT, HarvestTime DATETIME, UpdateTime DATETIME)')
    [void]$db.Execute("INSERT INTO Animals VALUES ('101',10000001,31,4,3,0,0,0)")
    [void]$db.Execute("INSERT INTO Animals VALUES ('102',10000001,31,4,3,0,NULL,1.000005)")
    [void]$db.Execute("INSERT INTO Animals VALUES ('103',10000001,31,4,3,0,0.5,NULL)")
    [void]$db.Execute("INSERT INTO Animals VALUES ('80000000000000001',10145980,21,1,3,0,46001.125,46000.25)")
    [void]$db.Execute("INSERT INTO Animals VALUES ('80000000000000001',10245980,21,1,3,0,46002.75,46000.5)")
    $db.Close()
  `], { env: { ...process.env, ANIMALS_TEST_PATH: path }, windowsHide: true });
  const before = readFileSync(path);
  assert.deepEqual(readDesktopAnimals(path).map(row => [row.HarvestTime, row.UpdateTime]), [
    ['1899-12-30T00:00:00.000', '1899-12-30T00:00:00.000'],
    [null, '1899-12-31T00:00:00.432'], ['1899-12-30T12:00:00.000', null],
    ['2025-12-10T03:00:00.000', '2025-12-09T06:00:00.000'],
    ['2025-12-11T18:00:00.000', '2025-12-09T12:00:00.000'],
  ]);
  const actor = '80000000000000002';
  const directoryDb = openDb(directory);
  const account = upsertAccount('910001', '牧场迁移', 0, '', actor);
  const runImport = () => execFileSync(process.execPath, ['--import', 'tsx', 'src/importDesktopCache.ts',
    '--animals', '--account', account.qq, '--mdb', path, '--data-dir', directory],
    { cwd: new URL('../', import.meta.url), encoding: 'utf8', windowsHide: true });
  const engine = new RanchEngine();
  const target = '80000000000000001';
  const context = { uId: actor, friends: [{ uid: target }], nowSec: () => Math.floor(Date.now() / 1000),
    friendCache: { importRevision: () => ranchAnimalImportRevision(account.id, actor),
      load: () => loadRanchFriendObservations(account.id, actor) } };
  try {
    engine.prepareFriendRoster(context);
    assert.equal(engine.friendListTiming(actor, target, false), undefined);
    assert.match(runImport(), /已导入 [1-9]\d* 份牧场好友快照/);
    engine.prepareFriendRoster(context);
    assert.equal(context.friendCache.importRevision(), 1);
    assert.ok(engine.friendListTiming(actor, target, false));
  } finally {
    directoryDb.close();
  }
  const readSnapshot = () => {
    const db = openDb(directory);
    try {
      return loadRanchFriendObservations(account.id, actor).find(row => row.uid === '80000000000000001');
    } finally { db.close(); }
  };
  const first = readSnapshot();
  assert.ok(first);
  const slots = JSON.parse(first.signature.slice(DESKTOP_RANCH_CACHE_PREFIX.length));
  const seconds = (date) => Date.parse(date + '+08:00') / 1000;
  assert.deepEqual(slots.map(row => [row.serial, row.at, row.observedAt]), [
    [1, seconds('2025-12-10T03:00:00'), seconds('2025-12-09T06:00:00')],
    [2, seconds('2025-12-11T18:00:00'), seconds('2025-12-09T12:00:00')],
  ]);
  assert.match(runImport(), /已导入 0 份牧场好友快照/);
  assert.deepEqual(readSnapshot(), first);
  assert.deepEqual(readFileSync(path), before);
});

test('工作器领取旧到期任务时遇到导入更新，按新时点回访而不丢任务', async () => {
  const db = openDb(mkdtempSync(join(tmpdir(), 'qqhelper-animals-timer-import-')));
  try {
    const actor = '80000000000000001', uid = '80000000000000002';
    const account = upsertAccount('910025', '牧场回访', 0, '', actor);
    const t = Date.parse('2026-12-08T18:00:00+08:00') / 1000;
    let now = t;
    const requests = [];
    const row = { uId: uid, sId: 10246000, AnimalID: 41, NowStatus: 1, NextStatus: 3,
      HouseType: true, HarvestTime: '2026-12-08T18:00:02', UpdateTime: '2026-12-08T18:00:00' };
    const migrate = () => importDesktopAnimals(account.id, actor, [row], false, now);
    assert.equal(migrate().imported, 1);
    const engine = new RanchEngine();
    const ctx = { uId: actor, friends: [{ uid, qq: 910026, nick: '好友', ranchLevel: 5 }], nowSec: () => now,
      whiteList: new Set(), ranch: { ...RANCH_DEFAULTS, friendPost: true, autoFeed: false, lowLevel: false },
      global: { safeMode: false }, log() {}, cgi: { getFriendPasture: async () => {
        requests.push(now); return { ok: false, data: null };
      } }, friendCache: {
        load: () => loadRanchFriendObservations(account.id, actor),
        consume: (old, revisit) => consumeRanchFriendObservation(account.id, actor, old, revisit),
      } };
    await engine.runDueFriendPastures(ctx);
    row.UpdateTime = '2026-12-08T18:00:01';
    row.HarvestTime = '2026-12-08T18:01:00';
    assert.equal(migrate().imported, 1);
    now += 2;
    await engine.runDueFriendPastures(ctx);
    assert.deepEqual(requests, []);
    assert.equal(engine.friendListTiming(actor, uid, false).at, t + 60);
    now = t + 59;
    await engine.runDueFriendPastures(ctx);
    now++;
    await engine.runDueFriendPastures(ctx);
    assert.deepEqual(requests, [t + 60]);

    // Advance the next deadline while this worker holds an unarmed, later one.
    ctx.friendCache.importRevision = () => ranchAnimalImportRevision(account.id, actor);
    row.UpdateTime = '2026-12-08T18:01:00';
    row.HarvestTime = '2026-12-08T19:00:00';
    assert.equal(migrate().imported, 1);
    await engine.runDueFriendPastures(ctx);
    assert.equal(engine.friendListTiming(actor, uid, false).at, t + 3600);
    const revision = ctx.friendCache.importRevision();
    row.UpdateTime = '2026-12-08T18:01:01';
    row.HarvestTime = '2026-12-08T18:01:05';
    assert.equal(migrate().imported, 1);
    assert.equal(migrate().retainedSnapshots, 1);
    assert.equal(ctx.friendCache.importRevision(), revision + 1);
    now = t + 61;
    await engine.runDueFriendPastures(ctx);
    assert.equal(engine.friendListTiming(actor, uid, false).at, t + 65);
    assert.deepEqual(requests, [t + 60]);
    now = t + 65;
    await engine.runDueFriendPastures(ctx);
    await engine.runDueFriendPastures(ctx);
    assert.deepEqual(requests, [t + 60, t + 65]);
  } finally {
    db.close();
  }
});

test('旧 Animals 数据更新后重开工作器，同一秒已执行的好友唤醒不重新登记', () => {
  const dir = mkdtempSync(join(tmpdir(), 'qqhelper-animals-wake-'));
  let db = openDb(dir);
  try {
    const actor = '80000000000000001', uid = '80000000000000002';
    const account = upsertAccount('910024', '牧场唤醒', 0, '', actor);
    const now = Date.parse('2026-12-08T18:00:00+08:00') / 1000;
    const load = () => loadRanchFriendObservations(account.id, actor);
    const row = { uId: uid, sId: 10246000, AnimalID: 41, NowStatus: 1, NextStatus: 3,
      HouseType: true, HarvestTime: '2026-12-08T12:00:00', UpdateTime: '2026-12-08T10:00:00' };
    const migrate = () => importDesktopAnimals(account.id, actor, [row], false, now);
    assert.equal(migrate().imported, 1);
    assert.equal(claimRanchFarmWake(account.id, actor, uid, load()[0], now), true);
    const [beforeImport] = load();
    row.UpdateTime = '2026-12-08T11:00:00';
    assert.equal(migrate().imported, 1);
    db.close();
    db = openDb(dir);
    const [restored] = load();
    assert.equal(restored.farmWakeAttemptAt, now);
    assert.equal(restored.observedAt, Date.parse('2026-12-08T11:00:00+08:00') / 1000);
    assert.equal(claimRanchFarmWake(account.id, actor, uid, beforeImport, now + 1), false);
    const engine = new RanchEngine();
    for (const [second, expected] of [[now, []], [now + 1, [uid]]]) {
      let eligible;
      engine.applyFarmFriendTiming({ uId: actor, nowSec: () => second, friends: [{ uid }],
        ranch: { autoFeed: false }, friendCache: { load } }, candidates => {
        eligible = [...candidates];
        return { wake: [], inactive: [] };
      });
      assert.deepEqual(eligible, expected);
    }
  } finally {
    db.close();
  }
});

test('实时好友首页保留旧动物行时，重复导入不能倒退读取时刻或清掉猎人', async () => {
  const dir = mkdtempSync(join(tmpdir(), 'qqhelper-animals-partial-enter-'));
  const db = openDb(dir);
  try {
    const actor = '80000000000000001', uid = '80000000000000002';
    const account = upsertAccount('910023', '部分首页', 0, '', actor);
    const t = Date.parse('2026-12-08T18:00:00+08:00') / 1000;
    const fetchRows = () => loadRanchFriendObservations(account.id, actor);
    const row = { uId: uid, sId: 10246000, AnimalID: 41, NowStatus: 1, NextStatus: 3,
      HouseType: true, HarvestTime: '2026-12-08T18:10:00', UpdateTime: '2026-12-08T18:00:00' };
    const migrate = changed => importDesktopAnimals(account.id, actor, [changed], false, t);
    assert.equal(migrate(row).imported, 1);
    const [initial] = fetchRows();
    const engine = new RanchEngine();
    const inspect = (seconds, guard, grassFields = {}) => engine.inspectFriendPasture({
      uId: actor, friends: [{ uid, nick: '好友' }], nowSec: () => t + seconds,
      ranch: { autoFeed: false },
      cgi: { getFriendPasture: async () => ({ ok: true, data: { serverTime: { time: t + seconds },
        user: { exp: 600 }, guard, ...grassFields } }) },
      friendCache: { load: fetchRows, save: value => saveRanchFriendObservation(account.id, actor, value) },
    }, uid, '好友');
    await inspect(0, { name: '猎人', striketime: 1 }, { animalFood: 6 });
    assert.equal(migrate({ ...row, UpdateTime: '2026-12-08T18:00:00.750' }).retainedSnapshots, 1);
    assert.equal(fetchRows()[0].feedingGuard, 1);
    assert.equal(fetchRows()[0].feedQuantity, 0);
    await inspect(20, null);
    const [live] = fetchRows();
    assert.equal(live.signature, initial.signature);
    assert.equal(live.observedAt, t + 20);
    assert.equal(live.feedingGuard, 0);
    assert.equal(live.feedQuantity, 5);
    for (const seconds of ['10.000', '20.750']) {
      assert.equal(migrate({ ...row, UpdateTime: '2026-12-08T18:00:' + seconds }).retainedSnapshots, 1);
      assert.deepEqual(fetchRows()[0], live);
    }
    assert.equal(migrate({ ...row, UpdateTime: '2026-12-08T18:00:21.000' }).imported, 1);
    const later = { ...row, UpdateTime: '2026-12-08T18:00:30.000' };
    const secondRow = { ...later, sId: later.sId + 100000 };
    await inspect(25, { name: '猎人', striketime: 1 });
    const migrateBoth = first => importDesktopAnimals(account.id, actor, [first, secondRow], false, t);
    assert.equal(migrateBoth(later).imported, 1);
    assert.equal(fetchRows()[0].feedingGuard, 1);
    const changed = { ...later, UpdateTime: '2026-12-08T18:00:31.000', AnimalID: 45 };
    assert.equal(migrateBoth(changed).imported, 1);
    assert.equal(fetchRows()[0].feedingGuard, 1);
    assert.equal(migrateBoth(changed).retainedSnapshots, 1);
  } finally {
    db.close();
  }
});

test('Animals 迁移解出原版栏位、购买日和饥饿标记，按原版阶段日期选中后只保存回访候选', () => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-desktop-animals-test-'));
  let database = openDb(directory);
  try {
    const actor = '80000000000000001';
    const friend = '80000000000000002';
    const second = '80000000000000003';
    const at = Date.parse('2026-12-08T10:00:00Z') / 1000;
    const localMidnight = Date.parse('2026-12-08T00:00:00+08:00') / 1000;
    const purchaseDay = Math.floor((localMidnight + 8 * 3600) / 86400) + 25569;
    const account = upsertAccount('910001', '牧场迁移', 0, '', actor);
    const other = upsertAccount('910002', '另一账号', 0, '', actor);
    const animal = { uId: friend, sId: 102 * 100_000 + purchaseDay, AnimalID: 100041, NowStatus: 1, NextStatus: 3,
      HouseType: true, HarvestTime: '2026-12-08T18:00:11.000', UpdateTime: '2026-12-08T18:00:00.000' };
    const simple = { ...animal, sId: 100 * 100_000, AnimalID: 90, HouseType: false, NowStatus: 4, NextStatus: 3,
      HarvestTime: '2026-12-08T18:00:22.750' };
    const fixed = { uid: second, observedAt: at + 1, animalReadAt: null, postAt: at + 7, stealAt: null, feedQuantity: 9, feedingGuard: 1,
      revisitAt: null, revisitUntil: null, animalActivityUntil: null, farmWakeAttemptAt: 0, selectedAnimal: 0, signature: '[]' };
    saveRanchFriendObservation(account.id, actor, fixed);
    saveRanchFriendObservation(other.id, actor, { ...fixed, uid: friend });
    const rows = [animal, simple, { ...animal, uId: second }, { ...animal, uId: actor },
      { ...animal, UpdateTime: '2026-12-08T17:59:59.000', AnimalID: 1 }, { ...animal, sId: 500 * 100_000 }];

    for (const shortFirst of [[{ ...animal, sId: 3 }], [animal, { ...simple, sId: 3 }]]) {
      assert.deepEqual(importDesktopAnimals(account.id, actor, shortFirst, false, at),
        { imported: 0, retainedSnapshots: 0, ignoredRows: shortFirst.length });
      assert.equal(loadRanchFriendObservations(account.id, actor).some(row => row.uid === friend), false);
    }

    assert.deepEqual(importDesktopAnimals(account.id, actor, rows, false, at), { imported: 1, retainedSnapshots: 1, ignoredRows: 1 });
    database.close();
    database = openDb(directory);
    const observation = loadRanchFriendObservations(account.id, actor).find(row => row.uid === friend);
    assert.equal(observation.postAt, null);
    assert.equal(observation.stealAt, at + 22.75);
    const timing = ranchFriendListTiming(observation, false, false);
    assert.equal(timing.at, at + 22.75);
    assert.equal(timing.stageDay, desktopRanchDay(at + 22.75));
    assert.equal(observation.selectedAnimal, 0);
    assert.equal(observation.feedQuantity, 0);
    assert.equal(observation.animalActivityUntil, at + 22.75);
    assert.equal(readCachedRanchFriend(observation.signature), undefined);
    const savedAnimals = JSON.parse(observation.signature.slice(DESKTOP_RANCH_CACHE_PREFIX.length));
    assert.deepEqual(savedAnimals.map(({ serial, animalId, boughtAt, hungry, houseType }) =>
      ({ serial, animalId, boughtAt, hungry, houseType })), [
      { serial: 0, animalId: 90, boughtAt: null, hungry: false, houseType: false },
      { serial: 2, animalId: 41, boughtAt: localMidnight, hungry: true, houseType: true },
      { serial: 2, animalId: 1, boughtAt: localMidnight, hungry: false, houseType: true },
      { serial: 144, animalId: 41, boughtAt: null, hungry: true, houseType: true },
    ]);
    assert.deepEqual({ ...loadRanchFriendObservations(account.id, actor).find(row => row.uid === second) }, fixed);
    assert.deepEqual(loadRanchFriendObservations(account.id, second), []);
    assert.deepEqual(loadRanchFriendObservations(other.id, actor).map(row => ({ ...row })), [{ ...fixed, uid: friend }]);

    const overdueFriend = '80000000000000040';
    const hungerFriend = '80000000000000048';
    const boundary = [99999, 100000, 100001, 200001].map((AnimalID, i) =>
      ({ ...animal, uId: hungerFriend, sId: animal.sId + i * 100000, AnimalID }));
    assert.equal(importDesktopAnimals(account.id, actor, boundary, false, at).imported, 1);
    const hungerSnapshot = loadRanchFriendObservations(account.id, actor).find(row => row.uid === hungerFriend);
    assert.deepEqual(JSON.parse(hungerSnapshot.signature.slice(DESKTOP_RANCH_CACHE_PREFIX.length)).map(row => [row.animalId, row.hungry]),
      [[99999, false], [100000, false], [1, true], [100001, true]]);
    const epochFriend = '82000000000000009';
    const epochRow = { ...animal, uId: epochFriend, UpdateTime: '1969-12-31T12:00:00.000', HarvestTime: '1970-01-01T08:00:00.000' };
    assert.equal(importDesktopAnimals(account.id, actor, [epochRow], false, at).imported, 1);
    const epoch = loadRanchFriendObservations(account.id, actor).find(row => row.uid === epochFriend);
    assert.equal(epoch.observedAt, -72000);
    assert.equal(desktopRanchDay(epoch.observedAt), 25568.5);
    assert.equal(epoch.postAt, 0);
    database.close();
    database = openDb(directory);
    const restarted = new RanchEngine();
    restarted.prepareFriendRoster({ uId: actor, friends: [{ uid: epochFriend }], nowSec: () => at,
      friendCache: { load: () => loadRanchFriendObservations(account.id, actor) } });
    assert.deepEqual(restarted.friendListTiming(actor, epochFriend, false), ranchFriendListTiming(epoch, false, false));
    assert.equal(importDesktopAnimals(account.id, actor, [{ ...epochRow, HarvestTime: null }], false, at).ignoredRows, 1);
    const stageFriend = '82000000000000145';
    const stageRow = { ...animal, uId: stageFriend, NowStatus: 260, NextStatus: -253 };
    assert.equal(importDesktopAnimals(account.id, actor, [stageRow], false, at).imported, 1);
    const stageSnapshot = loadRanchFriendObservations(account.id, actor).find(row => row.uid === stageFriend);
    const [stageAnimal] = JSON.parse(stageSnapshot.signature.slice(DESKTOP_RANCH_CACHE_PREFIX.length));
    assert.deepEqual([stageAnimal.status, stageAnimal.next, stageSnapshot.stealAt, stageSnapshot.postAt], [4, 3, at + 11, null]);
    const unknownId = '82000000000000146';
    const unknownRow = { ...stageRow, uId: unknownId, sId: stageRow.sId + 35, NowStatus: 255 };
    assert.equal(importDesktopAnimals(account.id, actor, [unknownRow], false, at).imported, 1);
    const unknown = loadRanchFriendObservations(account.id, actor).find(row => row.uid === unknownId);
    assert.equal(ranchFriendListTiming(unknown, false, false).at, at + 11);
    assert.equal(ranchFriendActiveAt(unknown, at + 11, false), true);
    assert.equal(ranchFriendActiveAt(unknown, at + 12, false), false);
    for (const [stamp, visibleAt] of [['1899-12-30T00:00:00.000', null], ['1899-12-30T00:00:00.250', at + 11]]) {
      importDesktopAnimals(account.id, actor, [{ ...stageRow, uId: '82000000000000147', UpdateTime: stamp }], false, at);
      const observed = loadRanchFriendObservations(account.id, actor).find(row => row.uid === '82000000000000147');
      assert.equal(ranchFriendListTiming(observed, false, false).at, visibleAt);
    }
    const wrappedFriend = '82000000000000042';
    const slotRows = [100, 355, 356].map(prefix => ({ ...animal, uId: wrappedFriend, sId: prefix * 100000 + purchaseDay }));
    assert.equal(importDesktopAnimals(account.id, actor, slotRows, false, at).imported, 1);
    const wrapped = loadRanchFriendObservations(account.id, actor).find(row => row.uid === wrappedFriend);
    const slots = JSON.parse(wrapped.signature.slice(DESKTOP_RANCH_CACHE_PREFIX.length));
    assert.deepEqual(slots.map(row => [row.sId, row.serial, row.boughtAt]),
      slotRows.map((row, i) => [row.sId, [0, 255, 0][i], localMidnight]));
    for (const day of [1, 25568, 25569, 25570]) {
      const uId = String(81000000000000000n + BigInt(day));
      const row = { ...animal, uId, sId: 10100000 + day };
      const read = () => loadRanchFriendObservations(account.id, actor).find(saved => saved.uid === uId);
      const animalsOf = saved => JSON.parse(saved.signature.slice(DESKTOP_RANCH_CACHE_PREFIX.length));
      assert.equal(importDesktopAnimals(account.id, actor, [row], false, at).imported, 1);
      const saved = read();
      const expected = (day - 25569) * 86400 - 28800;
      assert.equal(animalsOf(saved)[0].boughtAt, expected);
      if (day <= 25569) {
        const legacy = animalsOf(saved);
        legacy[0].boughtAt = null;
        saveRanchFriendObservation(account.id, actor, { ...saved, signature: DESKTOP_RANCH_CACHE_PREFIX + JSON.stringify(legacy) });
        assert.equal(importDesktopAnimals(account.id, actor, [row], false, at).imported, 1);
        assert.equal(animalsOf(read())[0].boughtAt, expected);
      }
      assert.equal(importDesktopAnimals(account.id, actor, [row], false, at).retainedSnapshots, 1);
    }
    const fractional = { ...animal, uId: overdueFriend, HarvestTime: '2026-12-08T18:00:22.750',
      UpdateTime: '2026-12-08T16:00:00.250' };
    assert.equal(importDesktopAnimals(account.id, actor, [fractional], false, at).imported, 1);
    const overdue = loadRanchFriendObservations(account.id, actor).find(row => row.uid === overdueFriend);
    assert.equal(ranchFriendRevisitDue(overdue, at + 22), false);
    assert.equal(ranchFriendRevisitDue(overdue, at + 22.75), true);
    assert.equal(ranchFriendRevisitDue(overdue, at + 23), true);

    const revisitRows = [
      ['82000000000000148', '1899-12-29T23:59:59.750', false],
      ['82000000000000149', '1899-12-30T00:00:00.000', false],
      ['82000000000000150', '1899-12-30T00:00:00.250', true],
    ];
    for (const [uId, UpdateTime, allowed] of revisitRows) {
      const selected = { ...stageRow, uId, UpdateTime, AnimalID: 41 };
      const last = { ...selected, sId: selected.sId + 100_000, UpdateTime: animal.UpdateTime,
        HarvestTime: '2026-12-08T18:01:00.000' };
      assert.equal(importDesktopAnimals(account.id, actor, [selected, last], false, at).imported, 1);
      const snapshot = loadRanchFriendObservations(account.id, actor).find(row => row.uid === uId);
      assert.equal(snapshot.selectedAnimal, 0);
      assert.equal(snapshot.observedAt, at);
      assert.equal(ranchFriendActiveAt(snapshot, at + 11, false), true);
      assert.equal(snapshot.revisitAt, allowed ? at + 11 : null);
      // Old imports may already carry a delayed revisit for a row with a nonpositive Delphi date.
      const legacy = { ...snapshot, revisitAt: at + 11, revisitUntil: at + 11 };
      assert.equal(ranchFriendRevisitDue(legacy, at + 11), allowed);
    }

    const laterRead = { ...fractional, UpdateTime: '2026-12-08T16:00:00.750', HarvestTime: '2026-12-08T18:00:26.500' };
    assert.equal(importDesktopAnimals(account.id, actor, [laterRead], false, at).imported, 1);
    database.close();
    database = openDb(directory);
    for (const stale of [fractional, laterRead]) {
      assert.equal(importDesktopAnimals(account.id, actor, [stale], false, at).retainedSnapshots, 1);
    }
    assert.equal(loadRanchFriendObservations(account.id, actor).find(row => row.uid === overdueFriend).postAt, at + 26.5);
    // A live observation only records whole seconds and wins ties against imported snapshots.
    saveRanchFriendObservation(account.id, actor, { ...fixed, uid: overdueFriend, observedAt: at - 7200 });
    assert.equal(importDesktopAnimals(account.id, actor, [laterRead], false, at).retainedSnapshots, 1);
    assert.equal(loadRanchFriendObservations(account.id, actor).find(row => row.uid === overdueFriend).signature, fixed.signature);

    const sameSlot = '80000000000000042';
    const newer = { ...animal, uId: sameSlot, AnimalID: 50, HarvestTime: '2026-12-08T18:05:00.000' };
    const older = { ...newer, sId: newer.sId - 1, AnimalID: 49, UpdateTime: '2026-12-08T17:59:00.000',
      HarvestTime: '2026-12-08T18:00:03.000' };
    assert.equal(importDesktopAnimals(account.id, actor, [newer, older], false, at).imported, 1);
    const grouped = loadRanchFriendObservations(account.id, actor).find(row => row.uid === sameSlot);
    const animals = JSON.parse(grouped.signature.slice(DESKTOP_RANCH_CACHE_PREFIX.length));
    assert.deepEqual(animals.map(row => row.serial), [2, 2]);
    assert.equal(animals[grouped.selectedAnimal].animalId, 49);
    assert.equal(grouped.postAt, at + 3);

    const revised = { ...older, UpdateTime: '2026-12-08T17:59:00.500', HarvestTime: '2026-12-08T18:06:00.000' };
    assert.equal(importDesktopAnimals(account.id, actor, [newer, revised], false, at).imported, 1);
    const revisedGroup = loadRanchFriendObservations(account.id, actor).find(row => row.uid === sameSlot);
    assert.equal(revisedGroup.postAt, at + 300);
    assert.equal(revisedGroup.selectedAnimal, 1);
    const later = { ...revised, UpdateTime: '2026-12-08T18:01:00.000' };
    for (const batch of [
      [newer, revised], [newer, older],
      [{ ...newer, AnimalID: 99 }, later],
      [{ ...newer, UpdateTime: '2026-12-08T17:58:00.000' }, later],
    ]) {
      assert.equal(importDesktopAnimals(account.id, actor, batch, false, at).retainedSnapshots, 1);
    }
    assert.deepEqual(loadRanchFriendObservations(account.id, actor).find(row => row.uid === sameSlot), revisedGroup);

    // A newer surviving row does not prove that a known but unreadable slot disappeared.
    const failedRead = { ...newer, UpdateTime: null };
    assert.deepEqual(importDesktopAnimals(account.id, actor, [failedRead, later], false, at),
      { imported: 0, retainedSnapshots: 1, ignoredRows: 1 });
    assert.deepEqual(loadRanchFriendObservations(account.id, actor).find(row => row.uid === sameSlot), revisedGroup);
    // A complete newer list can still establish a real slot removal.
    assert.deepEqual(importDesktopAnimals(account.id, actor, [later], false, at),
      { imported: 1, retainedSnapshots: 0, ignoredRows: 0 });

    // At the same nominal 15-second separation, native SecondsBetween can return 14 or 15.
    for (const [millis, suffix, selectedIndex] of [['000', '51', 1], ['250', '52', 0]]) {
      const uid = '800000000000000' + suffix;
      const first = { ...animal, uId: uid, AnimalID: 31, HarvestTime: '2026-12-08T18:00:00.' + millis };
      const last = { ...first, sId: first.sId + 100000, HarvestTime: '2026-12-08T18:00:15.' + millis };
      assert.equal(importDesktopAnimals(account.id, actor, [last, first], false, at - 1).imported, 1);
      const read = loadRanchFriendObservations(account.id, actor).find(row => row.uid === uid);
      assert.equal(read.selectedAnimal, selectedIndex);
      assert.equal(read.postAt, at + Number(millis) / 1000 + selectedIndex * 15);
    }

    assert.equal(consumeRanchFriendObservation(account.id, actor, observation, false), true);
    assert.equal(consumeRanchFriendObservation(account.id, actor, observation, false), false);
    assert.equal(importDesktopAnimals(account.id, actor, [animal, simple], true, at).retainedSnapshots, 1);
    assert.equal(loadRanchFriendObservations(account.id, actor).find(row => row.uid === friend).stealAt, null);
  } finally {
    database.close();
  }
});
