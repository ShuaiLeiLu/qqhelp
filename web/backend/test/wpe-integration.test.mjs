import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { DatabaseSync } from 'node:sqlite';
import test from 'node:test';
import { FARM_DEFAULTS, GLOBAL_DEFAULTS, RANCH_DEFAULTS, mergeOptions, nativeOptionRangeError } from '../src/config.ts';
import { loadAllOptions, loadOptions, openDb, saveOptions } from '../src/db.ts';
import { withStorageWorkLock } from '../src/workers/nativeLocks.ts';
import { AccountWorker } from '../src/workers/scheduler.ts';
import { createPersistentActivityJournal } from '../src/workers/modules/activitiesJournal.ts';

test('openDb 启动幂等清理 shark/sharkHost/sharkActivityCache:*（含合法与损坏 JSON）并保留原生数据', () => {
  const dir = mkdtempSync(join(tmpdir(), 'qqhelp-wpe-db-'));
  const dbPath = join(dir, 'qqhelper.db');
  try {
    const seed = new DatabaseSync(dbPath);
    seed.exec(`
      CREATE TABLE accounts (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        qq TEXT UNIQUE NOT NULL,
        nickname TEXT DEFAULT '',
        auth_json TEXT DEFAULT '',
        enabled INTEGER DEFAULT 1,
        created_at INTEGER NOT NULL,
        updated_at INTEGER NOT NULL
      );
      CREATE TABLE settings (
        account_id INTEGER NOT NULL,
        section TEXT NOT NULL,
        value TEXT NOT NULL,
        PRIMARY KEY (account_id, section)
      );
    `);
    const now = Date.now();
    seed.prepare('INSERT INTO accounts (id, qq, nickname, auth_json, enabled, created_at, updated_at) VALUES (1, ?, ?, ?, 1, ?, ?)')
      .run('10001', '测试号', '', now, now);
    const ins = seed.prepare('INSERT INTO settings (account_id, section, value) VALUES (?, ?, ?)');
    ins.run(0, 'sharkHost', '{"time_delta":120}');
    ins.run(1, 'shark', '{corrupted json');
    ins.run(1, 'sharkActivityCache:foo', '{"k":1}');
    ins.run(1, 'sharkActivityCache:broken', '<<<not-json>>>');
    ins.run(1, 'farm', JSON.stringify({ yardPluginGiftMode: '2', yardPluginClaimFavor: false, activityEveningEnabled: true }));
    ins.run(1, 'activityJournal:10001', JSON.stringify({ entries: { k1: { value: 1, expiresAt: 4102444800 } } }));
    seed.close();

    const db = openDb(dir);
    const leftover = db.prepare(`
      SELECT section FROM settings
      WHERE section IN ('shark', 'sharkHost') OR section LIKE 'sharkActivityCache:%'
    `).all();
    assert.deepEqual(leftover, []);

    const all = loadAllOptions(1);
    assert.equal('sharkHost' in all, false);
    assert.equal(all.farm.yardGiftMode, '2');
    assert.equal(all.farm.yardClaimFavor, false);
    assert.equal(all.farm.activityEveningEnabled, true);
    assert.equal('yardUsePluginVisitorRules' in all.farm, false);

    const preservedRow = db.prepare('SELECT value FROM settings WHERE account_id = 1 AND section = ?').get('activityJournal:10001');
    assert.ok(preservedRow && JSON.parse(preservedRow.value).entries?.k1);

    db.close();
    const db2 = openDb(dir);
    db2.close();
  } finally {
    rmSync(dir, { recursive: true, force: true });
  }
});

test('ActivityOptions 冻结默认值、范围校验与 activityJournal 持久化读写', () => {
  assert.equal(FARM_DEFAULTS.activityScheduleHours, '6,16');
  assert.equal(FARM_DEFAULTS.activityEveningEnabled, false);
  assert.equal(FARM_DEFAULTS.activityRetryMinutes, 60);
  assert.equal(FARM_DEFAULTS.actPartConvMode, 'preset');
  assert.deepEqual(FARM_DEFAULTS.actPartConvPrizeIds, []);
  assert.deepEqual(FARM_DEFAULTS.actPartConvMaterialIds, []);
  assert.equal(nativeOptionRangeError('farm', { activityRetryMinutes: 5 }, FARM_DEFAULTS), undefined);
  assert.equal(nativeOptionRangeError('farm', { activityRetryMinutes: 60 }, FARM_DEFAULTS), undefined);
  assert.ok(nativeOptionRangeError('farm', { activityRetryMinutes: 15 }, FARM_DEFAULTS));
  assert.ok(nativeOptionRangeError('farm', { actPartConvMode: 'invalid' }, FARM_DEFAULTS));

  const merged = mergeOptions(FARM_DEFAULTS, {
    yardPluginGiftMode: '2',
    yardPluginClaimFavor: false,
    landStrategy: { refuseHarvestIds: [40] },
  });
  assert.equal(merged.yardGiftMode, '2');
  assert.equal(merged.yardClaimFavor, false);
  assert.deepEqual(merged.landStrategy.refuseHarvestIds, [40]);
  assert.deepEqual(merged.landStrategy.refuseDigIds, []);

  const dir = mkdtempSync(join(tmpdir(), 'qqhelp-wpe-journal-'));
  try {
    const db = openDb(dir);
    const nowSec = 1_800_000_000;
    const store = {
      load: (aid, sec) => {
        const row = db.prepare('SELECT value FROM settings WHERE account_id = ? AND section = ?').get(aid, sec);
        return row ? JSON.parse(row.value) : null;
      },
      save: (aid, sec, val) => saveOptions(aid, sec, val),
    };
    const j1 = createPersistentActivityJournal(9, '10009', 'u10009', () => nowSec, store);
    j1.write('daily_probe', 'confirmed', nowSec + 3600, 'ok');
    j1.flush(nowSec, true);

    const j2 = createPersistentActivityJournal(9, '10009', 'u10009', () => nowSec + 60, store);
    assert.equal(j2.read('daily_probe')?.meta, 'ok');
    db.close();
  } finally {
    rmSync(dir, { recursive: true, force: true });
  }
});

test('INV-5 withStorageWorkLock 串行化同账号同分区仓库锁与自动出售', async () => {
  const order = [];
  let releaseFirst;
  const gate = new Promise((resolve) => { releaseFirst = resolve; });

  const first = withStorageWorkLock(42, 'crop', async () => {
    order.push('lock:start');
    await gate;
    order.push('lock:end');
    return 'locked';
  });
  const second = withStorageWorkLock(42, 'crop', async () => {
    order.push('sale:start');
    order.push('sale:end');
    return 'sold';
  });
  const otherTab = withStorageWorkLock(42, 'fish', async () => {
    order.push('fish:parallel');
    return 'fish';
  });

  assert.equal(await otherTab, 'fish');
  assert.deepEqual(order, ['lock:start', 'fish:parallel']);
  releaseFirst();
  assert.deepEqual(await Promise.all([first, second]), ['locked', 'sold']);
  assert.deepEqual(order, ['lock:start', 'fish:parallel', 'lock:end', 'sale:start', 'sale:end']);
});

test('精灵昨日榜位与结算奖励 64 位精度回显且授权切换即清空', async () => {
  const session = {
    qq: '9000011', uId: '8000011', nickname: '精灵榜位验收', loggedIn: true, authExpired: false,
    authMode: () => 'oauth', now: Date.now, hasCredentials: () => true,
    markExpired() { this.loggedIn = false; this.authExpired = true; },
  };
  const bigRank = '9007199254740995';
  const bigExp = '9007199254740997';
  const bigGold = '9007199254740999';
  const bigPop = '9007199254741001';
  const cgi = {
    setPacing() {},
    resetCropWarehouse() {},
    async callMC(action) {
      if (action === 'MCSpriteRank') return { ok: true, data: { ecode: 0, rankNo: 7 } };
      if (action === 'MCSpriteBag') return { ok: true, data: { ecode: 0, tools: [] } };
      return { ok: true, data: { ecode: 0 } };
    },
    async getPastureSprites() {
      return {
        ok: true,
        data: {
          ecode: 0,
          regStamp: 1_700_000_000,
          rankNo: bigRank,
          GiftMcexp: bigExp,
          GiftGold: bigGold,
          GiftRenqi: bigPop,
          spriteData: [],
        },
      };
    },
  };
  const worker = new AccountWorker(11, session, cgi, {}, { push() {} },
    FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS);
  await worker.loadRanchSpriteGarden();
  assert.equal(worker.snapshot().ranch.spriteYesterdayRank, bigRank);
  assert.deepEqual(worker.snapshot().ranch.spriteRankReward, {
    exp: bigExp,
    gold: bigGold,
    popularity: bigPop,
  });

  worker.clearRanchSession();
  assert.equal(worker.snapshot().ranch.spriteYesterdayRank, undefined);
  assert.equal(worker.snapshot().ranch.spriteRankReward, undefined);
});
