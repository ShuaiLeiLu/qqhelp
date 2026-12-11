import assert from 'node:assert/strict';
import { mkdtempSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { importDesktopLands } from '../src/desktopLandsImport.ts';
import { farmFriendObservationStore, openDb, upsertAccount } from '../src/db.ts';
import { farmFriendLandTiming, friendCropMaturesBy } from '../src/workers/modules/farmFriends.ts';
import { desktopFriendFishMaturesAt } from '../src/workers/modules/fishHarvest.ts';

test('Jet 地块与鱼槽按完整好友 UID 恢复各自的原版成熟时间，保护较新的网页快照', () => {
  const directory = mkdtempSync(join(tmpdir(), 'qqhelper-desktop-lands-test-'));
  let database = openDb(directory);
  try {
    const actor = '80000000000000001';
    const friend = '80000000000000002';
    const other = '80000000000000003';
    const account = upsertAccount('910001', '迁移测试', 0, '', actor);
    const second = upsertAccount('910002', '隔离账号', 0, '', actor);
    const store = farmFriendObservationStore(account.id);
    const secondStore = farmFriendObservationStore(second.id);
    const timestamp = Date.parse('2026-12-08T10:00:00Z') / 1000;
    const land = { uId: friend, LandID: 2, CropID: 40, NowHarvestNum: 2, IsRed: 1, Status: 4, OutPut: 14,
      NowNum: 12, KeepNum: 3, StolenList: '80000000000000004', HarvestTime: '2026-12-08T18:00:30.000', UpdateTime: '2026-12-08T18:00:00.000' };
    const pond = { ...land, uId: `${friend}fish`, LandID: 7, CropID: 5, Status: null, NowHarvestNum: null, IsRed: null,
      OutPut: 5, NowNum: 7, StolenList: '', HarvestTime: '2026-12-08T18:00:40.000' };
    const protectedSnapshot = { lands: [], observedAt: timestamp + 1, fedDog: true };
    store.save(actor, other, protectedSnapshot);
    secondStore.save(actor, friend, protectedSnapshot);
    const imported = importDesktopLands(account.id, actor, [land, pond, { ...land, uId: other },
      { ...land, CropID: 9, UpdateTime: '2026-12-08T17:59:59.000' }, { ...land, uId: actor }, { ...land, LandID: 31 }]);
    assert.deepEqual(imported, { importedLands: 1, importedPonds: 1, retainedSnapshots: 1, ignoredRows: 3 });
    database.close();
    database = openDb(directory);

    const importedLand = store.load(actor).find(({ uid, snapshot }) => uid === friend && 'lands' in snapshot).snapshot;
    const importedPond = store.load(actor).find(({ uid, snapshot }) => uid === friend && 'fish' in snapshot).snapshot;
    assert.deepEqual(importedLand, { lands: [{ a: 40, b: 4, j: 1, bitmap2: 1, k: 14, m: 12, l: 3, n: land.StolenList }],
      observedAt: timestamp, fedDog: false, nativeHarvestTimes: [timestamp + 30] });
    assert.deepEqual(importedPond, { fish: [{ i: 7, fid: 5, o: 5, l: 7, s: '' }], observedAt: timestamp,
      nativeHarvestTimes: [timestamp + 40] });
    assert.deepEqual(store.load(actor).find(({ uid }) => uid === other).snapshot, protectedSnapshot);
    assert.deepEqual(secondStore.load(actor), [{ uid: friend, snapshot: protectedSnapshot }]);
    assert.deepEqual(store.load(other), []);

    const crop = () => ({ matureSeconds: 600 });
    assert.equal(farmFriendLandTiming(importedLand, { uid: friend, actor, crop, canSteal: () => true }).maturity, timestamp + 30);
    assert.equal(friendCropMaturesBy(importedLand.lands, actor, crop, timestamp, timestamp + 29, undefined, importedLand.nativeHarvestTimes), false);
    assert.equal(friendCropMaturesBy(importedLand.lands, actor, crop, timestamp, timestamp + 30, undefined, importedLand.nativeHarvestTimes), true);
    assert.equal(desktopFriendFishMaturesAt(importedPond.fish, actor, true, () => ({ couponPrice: 1, growthSeconds: [0, 0, 60] }),
      timestamp, timestamp, importedPond.nativeHarvestTimes), timestamp + 40);

    assert.deepEqual(importDesktopLands(account.id, actor, [land, pond]), { importedLands: 0, importedPonds: 0, retainedSnapshots: 2, ignoredRows: 0 });
    const live = { lands: [], fedDog: true, observedAt: timestamp + 35 };
    store.save(actor, friend, live);
    assert.deepEqual(store.load(actor).find(({ uid, snapshot }) => uid === friend && 'lands' in snapshot).snapshot, live);
  } finally {
    database.close();
  }
});
