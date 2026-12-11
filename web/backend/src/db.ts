/**
 * 存储层 —— 对应原软件 Data.mdb + 鲨鱼 Next accounts/<qq>/ 双轨同步：
 *   - 凭据密文与账号元数据以 data/accounts/<qq>/authdata.txt + account.json 为准（1:1 鲨鱼 Next）
 *   - SQLite 维护索引、配置、农牧状态与历史日志，并确保删号在单事务内彻底隔离清理
 */
import { DatabaseSync } from 'node:sqlite';
import type { FarmFriendObservationStore, FarmFriendSnapshot } from './workers/modules/farmFriends.js';
import { mkdirSync } from 'node:fs';
import { join } from 'node:path';
import { FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS, mergeOptions } from './config.js';
import { createDesktopAccountOptions, createDesktopFarmOptions } from './desktopOptionDefaults.js';
import { EMPTY_CUB_LOCKS } from './workers/modules/ranchCubBag.js';
import type { DesktopPlantingSettings } from './desktopPlantingImport.js';
import type { DesktopDailySnapshot } from './desktopDailyImport.js';
import { EMPTY_FRIEND_LISTS } from './friendLists.js';
import { DesktopSeedBagLocks, EMPTY_SEED_LOCKS } from './workers/modules/seedBagLocks.js';
import { DailyExperienceLimits, EMPTY_EXPERIENCE_LIMITS, mergeDesktopExperienceLimits } from './workers/experience.js';

export interface AccountRow {
  id: number;
  qq: string;
  uid: string;
  nickname: string;
  avatar: string;
  remember: number;      // RememberCheck / auto.run
  cookie: string;        // 鲨鱼 Next AES 密文 authdata.txt（禁止下发给前端）
  created_at: string;
}

export interface PublicAccount {
  id: number;
  qq: string;
  uid: string;
  nickname: string;
  avatar: string;
  remember: number;
  hasAuth: boolean;
  created_at: string;
}

/** 脱敏转换：绝不把 cookie/token 密文或明文暴露给前端 */
export function toPublicAccount(row: AccountRow): PublicAccount {
  return {
    id: row.id,
    qq: row.qq,
    uid: row.uid ?? '',
    nickname: row.nickname,
    avatar: row.avatar ?? '',
    remember: row.remember,
    hasAuth: Boolean(row.cookie && row.cookie.trim().length > 0),
    created_at: row.created_at,
  };
}

export interface LandRow {
  uId: string;
  landId: number;
  landType: string;
  seedId: number;
  seedName: string;
  plantAt: number;
  ripeAt: number;
  watered: number;
  weeded: number;
  fertilized: number;
  state: string;
}

export interface AnimalRow {
  uId: string;
  sId: number;
  name: string;
  level: number;
  house: 'wo' | 'pe';
  exp: number;
  money: number;
  state: string;
}

export interface RanchFriendObservationRow {
  uid: string;
  observedAt: number;
  animalReadAt: number | null;
  postAt: number | null;
  stealAt: number | null;
  feedQuantity: number;
  feedingGuard: number;
  revisitAt: number | null;
  revisitUntil: number | null;
  animalActivityUntil: number | null;
  farmWakeAttemptAt: number;
  selectedAnimal: number | null;
  signature: string;
}

let db: DatabaseSync | null = null;

function ensureColumn(database: DatabaseSync, table: string, col: string, ddl: string): void {
  const cols = database.prepare(`PRAGMA table_info(${table})`).all() as Array<{ name: string }>;
  if (!cols.some(c => c.name === col)) {
    database.exec(`ALTER TABLE ${table} ADD COLUMN ${col} ${ddl}`);
  }
}

export function openDb(dataDir: string): DatabaseSync {
  if (db?.isOpen) return db;
  mkdirSync(dataDir, { recursive: true });
  db = new DatabaseSync(join(dataDir, 'qqhelper.db'));
  db.exec(`
    PRAGMA journal_mode = WAL;
    CREATE TABLE IF NOT EXISTS accounts (
      id INTEGER PRIMARY KEY AUTOINCREMENT,
      qq TEXT NOT NULL UNIQUE,
      uid TEXT NOT NULL DEFAULT '',
      nickname TEXT NOT NULL DEFAULT '',
      avatar TEXT NOT NULL DEFAULT '',
      remember INTEGER NOT NULL DEFAULT 0,
      cookie TEXT NOT NULL DEFAULT '',
      created_at TEXT NOT NULL DEFAULT (datetime('now'))
    );
    CREATE TABLE IF NOT EXISTS settings (
      account_id INTEGER NOT NULL,
      section TEXT NOT NULL,          -- farm | ranch | global | friends
      value TEXT NOT NULL,            -- JSON
      PRIMARY KEY (account_id, section)
    );
    CREATE TABLE IF NOT EXISTS lands (
      uId TEXT NOT NULL,
      landId INTEGER NOT NULL,
      landType TEXT NOT NULL DEFAULT '',
      seedId INTEGER NOT NULL DEFAULT 0,
      seedName TEXT NOT NULL DEFAULT '',
      plantAt INTEGER NOT NULL DEFAULT 0,
      ripeAt INTEGER NOT NULL DEFAULT 0,
      watered INTEGER NOT NULL DEFAULT 0,
      weeded INTEGER NOT NULL DEFAULT 0,
      fertilized INTEGER NOT NULL DEFAULT 0,
      state TEXT NOT NULL DEFAULT '',
      PRIMARY KEY (uId, landId)
    );
    CREATE TABLE IF NOT EXISTS animals (
      uId TEXT NOT NULL,
      sId INTEGER NOT NULL,
      name TEXT NOT NULL DEFAULT '',
      level INTEGER NOT NULL DEFAULT 0,
      house TEXT NOT NULL DEFAULT 'wo',
      exp INTEGER NOT NULL DEFAULT 0,
      money INTEGER NOT NULL DEFAULT 0,
      state TEXT NOT NULL DEFAULT '',
      PRIMARY KEY (uId, sId)
    );
    CREATE TABLE IF NOT EXISTS ranch_friend_observations (
      account_id INTEGER NOT NULL,
      actor_uid TEXT NOT NULL,
      friend_uid TEXT NOT NULL,
      observed_at INTEGER NOT NULL,
      animal_read_at REAL,
      post_at INTEGER,
      steal_at INTEGER,
      feed_quantity INTEGER NOT NULL DEFAULT 0,
      feeding_guard INTEGER NOT NULL DEFAULT 0,
      revisit_at INTEGER,
      revisit_until INTEGER,
      animal_activity_until INTEGER,
      farm_wake_attempt_at INTEGER NOT NULL DEFAULT 0,
      selected_animal INTEGER,
      signature TEXT NOT NULL,
      PRIMARY KEY (account_id, actor_uid, friend_uid)
    );
    CREATE TABLE IF NOT EXISTS farm_friend_observations (
      account_id INTEGER NOT NULL REFERENCES accounts(id) ON DELETE CASCADE,
      actor_uid TEXT NOT NULL,
      friend_uid TEXT NOT NULL,
      kind TEXT NOT NULL CHECK (kind IN ('land', 'pond')),
      observed_at INTEGER NOT NULL,
      contents TEXT NOT NULL,
      fed_dog INTEGER NOT NULL,
      PRIMARY KEY (account_id, actor_uid, friend_uid, kind)
    );
    CREATE TABLE IF NOT EXISTS logs (
      id INTEGER PRIMARY KEY AUTOINCREMENT,
      account_id INTEGER NOT NULL,
      channel TEXT NOT NULL,          -- farm | ranch | system
      ts TEXT NOT NULL DEFAULT (datetime('now')),
      text TEXT NOT NULL
    );
    CREATE INDEX IF NOT EXISTS idx_logs_acc ON logs(account_id, channel, id);
  `);
  // 平滑迁移旧库
  ensureColumn(db, 'accounts', 'uid', "TEXT NOT NULL DEFAULT ''");
  ensureColumn(db, 'accounts', 'avatar', "TEXT NOT NULL DEFAULT ''");
  ensureColumn(db, 'ranch_friend_observations', 'feed_quantity', 'INTEGER NOT NULL DEFAULT 0');
  ensureColumn(db, 'ranch_friend_observations', 'feeding_guard', 'INTEGER NOT NULL DEFAULT 0');
  ensureColumn(db, 'ranch_friend_observations', 'revisit_at', 'INTEGER');
  ensureColumn(db, 'ranch_friend_observations', 'revisit_until', 'INTEGER');
  ensureColumn(db, 'ranch_friend_observations', 'animal_activity_until', 'INTEGER');
  ensureColumn(db, 'ranch_friend_observations', 'farm_wake_attempt_at', 'INTEGER NOT NULL DEFAULT 0');
  ensureColumn(db, 'ranch_friend_observations', 'selected_animal', 'INTEGER');
  ensureColumn(db, 'ranch_friend_observations', 'animal_read_at', 'REAL');
  return db;
}

export function getDb(): DatabaseSync {
  if (!db) throw new Error('db not opened');
  return db;
}

export function listAccounts(): AccountRow[] {
  return getDb().prepare('SELECT * FROM accounts ORDER BY id').all() as unknown as AccountRow[];
}

export function getAccount(qq: string): AccountRow | undefined {
  return getDb().prepare('SELECT * FROM accounts WHERE qq = ?').get(qq) as AccountRow | undefined;
}

export function getAccountById(id: number): AccountRow | undefined {
  return getDb().prepare('SELECT * FROM accounts WHERE id = ?').get(id) as AccountRow | undefined;
}

export function upsertAccount(
  qq: string,
  nickname = '',
  remember = 0,
  cookie = '',
  uid = '',
  avatar = '',
  desktopPlanting?: DesktopPlantingSettings,
  desktopDaily: readonly DesktopDailySnapshot[] = [],
): AccountRow {
  const d = getDb();
  d.exec('BEGIN IMMEDIATE');
  try {
    const isNew = !getAccount(qq);
    const account = d.prepare(`INSERT INTO accounts (qq, uid, nickname, avatar, remember, cookie) VALUES (?,?,?,?,?,?)
              ON CONFLICT(qq) DO UPDATE SET
                uid = CASE WHEN excluded.uid <> '' THEN excluded.uid ELSE accounts.uid END,
                nickname = CASE WHEN excluded.nickname <> '' THEN excluded.nickname ELSE accounts.nickname END,
                avatar = CASE WHEN excluded.avatar <> '' THEN excluded.avatar ELSE accounts.avatar END,
                remember = excluded.remember,
                cookie = CASE WHEN excluded.cookie <> '' THEN excluded.cookie ELSE accounts.cookie END
              RETURNING *`).get(qq, uid, nickname, avatar, remember, cookie) as AccountRow | undefined;
    if (!account) throw new Error('账号写入后未返回记录。');
    if (isNew) {
      const { farm, ranch } = createDesktopAccountOptions();
      if (desktopPlanting) {
        if (desktopPlanting.bossKey !== undefined) saveOptions(account.id, 'global', { bossKey: desktopPlanting.bossKey });
        Object.assign(farm, desktopPlanting.farmOptions);
        Object.assign(ranch, desktopPlanting.ranchOptions);
        farm.farmPlotRules = desktopPlanting.farmPlotRules;
        farm.timeLandRules = desktopPlanting.timeLandRules;
        if (Object.keys(desktopPlanting.locks).length) {
          const locks = new DesktopSeedBagLocks({ ...EMPTY_SEED_LOCKS, ...desktopPlanting.locks });
          saveOptions(account.id, 'seedBagLocks', locks.document());
        }
        if (desktopPlanting.cubLocks) {
          saveOptions(account.id, 'cubBagLocks', { ...EMPTY_CUB_LOCKS, ...desktopPlanting.cubLocks });
        }
        if (desktopPlanting.whiteList !== undefined || desktopPlanting.wishList !== undefined) {
          saveOptions(account.id, 'friends', { ...EMPTY_FRIEND_LISTS, white: desktopPlanting.whiteList ?? [], bless: desktopPlanting.wishList ?? [] });
        }
      }
      saveOptions(account.id, 'farm', farm);
      saveOptions(account.id, 'ranch', ranch);
      if (account.uid) {
        let savedLimits = EMPTY_EXPERIENCE_LIMITS;
        for (const snapshot of desktopDaily) {
          const { domain, day, totals, limits } = snapshot;
          saveOptions(account.id, `${domain}Daily`, { ...totals, day, uid: account.uid });
          if (limits) savedLimits = mergeDesktopExperienceLimits(savedLimits, account.uid, day, limits);
          if (snapshot.domain === 'farm' && snapshot.tributeCount !== undefined) {
            saveOptions(account.id, 'friendTribute', { uid: account.uid, day, count: snapshot.tributeCount });
          }
          if (snapshot.domain === 'ranch' && snapshot.helpLimits) {
            saveOptions(account.id, 'ranchHelpLimits', { ...snapshot.helpLimits, day, uid: account.uid });
          }
        }
        if (savedLimits !== EMPTY_EXPERIENCE_LIMITS) saveOptions(account.id, 'nativeExperienceLimits', savedLimits);
      }
    }
    d.exec('COMMIT');
    return account;
  } catch (error) {
    d.exec('ROLLBACK');
    throw error;
  }
}

export function clearAccountCookie(id: number): void {
  getDb().prepare("UPDATE accounts SET cookie = '' WHERE id = ?").run(id);
}

/** 单事务清理账号设置、日志及农牧缓存。 */
export function deleteAccount(id: number): AccountRow | undefined {
  const d = getDb();
  const acc = getAccountById(id);
  if (!acc) return undefined;
  d.exec('BEGIN');
  try {
    d.prepare('DELETE FROM settings WHERE account_id = ?').run(id);
    d.prepare('DELETE FROM farm_friend_observations WHERE account_id = ?').run(id);
    d.prepare('DELETE FROM ranch_friend_observations WHERE account_id = ?').run(id);
    d.prepare('DELETE FROM logs WHERE account_id = ?').run(id);
    const keys = Array.from(new Set([acc.qq, acc.uid].filter(Boolean)));
    for (const k of keys) {
      d.prepare('DELETE FROM lands WHERE uId = ?').run(k);
      d.prepare('DELETE FROM animals WHERE uId = ?').run(k);
    }
    d.prepare('DELETE FROM accounts WHERE id = ?').run(id);
    d.exec('COMMIT');
  } catch (err) {
    try { d.exec('ROLLBACK'); } catch { /* ignore */ }
    throw err;
  }
  return acc;
}

export function loadOptions<T extends object>(accountId: number, section: string, defaults: T): T {
  const row = getDb().prepare('SELECT value FROM settings WHERE account_id = ? AND section = ?')
    .get(accountId, section) as { value: string } | undefined;
  // An absent farm section follows the same initialization as a new account.
  if (!row && section === 'farm' && defaults === FARM_DEFAULTS) {
    const farm = createDesktopFarmOptions();
    return { ...defaults, ...farm };
  }
  let stored: unknown = null;
  try { stored = row ? JSON.parse(row.value) : null; } catch { stored = null; }
  return mergeOptions(defaults, stored as Partial<T> | null);
}

export function saveOptions(accountId: number, section: string, value: object): void {
  getDb().prepare(`INSERT INTO settings (account_id, section, value) VALUES (?,?,?)
                   ON CONFLICT(account_id, section) DO UPDATE SET value = excluded.value`)
    .run(accountId, section, JSON.stringify(value));
}

export function accountExperienceLimits(accountId: number, owner: () => string): DailyExperienceLimits {
  return new DailyExperienceLimits({
    owner,
    load: () => loadOptions(accountId, 'nativeExperienceLimits', EMPTY_EXPERIENCE_LIMITS),
    save: state => { if (getAccountById(accountId)) saveOptions(accountId, 'nativeExperienceLimits', state); },
    transaction: write => {
      const db = getDb();
      db.exec('BEGIN IMMEDIATE');
      try {
        write();
        db.exec('COMMIT');
      } catch (error) {
        db.exec('ROLLBACK');
        throw error;
      }
    },
  });
}

export function farmFriendObservationStore(accountId: number): FarmFriendObservationStore {
  return {
    load(actor) {
      const rows = getDb().prepare(`SELECT friend_uid AS uid, kind, observed_at AS observedAt, contents, fed_dog AS fedDog
                                    FROM farm_friend_observations WHERE account_id = ? AND actor_uid = ?`)
        .all(accountId, actor) as Array<{ uid: string; kind: 'land' | 'pond'; observedAt: number; contents: string; fedDog: number }>;
      return rows.flatMap(({ uid, kind, observedAt, contents, fedDog }) => {
        try {
          const decoded: unknown = JSON.parse(contents);
          const stored = decoded && typeof decoded === 'object' && !Array.isArray(decoded)
            ? decoded as { rows?: unknown; nativeHarvestTimes?: unknown }
            : { rows: decoded };
          const { rows: entries, nativeHarvestTimes: times } = stored;
          if (!Array.isArray(entries) || !Number.isSafeInteger(observedAt) || observedAt <= 0) return [];
          const nativeTimes = Array.isArray(times) && times.length === entries.length
            && times.every(time => time === null || (Number.isSafeInteger(time) && time > 0))
            ? { nativeHarvestTimes: times as (number | null)[] } : {};
          const snapshot: FarmFriendSnapshot = kind === 'land'
            ? { lands: entries, observedAt, fedDog: Boolean(fedDog), ...nativeTimes }
            : { fish: entries, observedAt, ...nativeTimes };
          return [{ uid, snapshot }];
        } catch {
          return [];
        }
      });
    },
    save(actor, uid, snapshot) {
      const land = 'lands' in snapshot;
      const rows = land ? snapshot.lands : snapshot.fish;
      const contents = snapshot.nativeHarvestTimes ? { rows, nativeHarvestTimes: snapshot.nativeHarvestTimes } : rows;
      getDb().prepare(`INSERT INTO farm_friend_observations
                         (account_id, actor_uid, friend_uid, kind, observed_at, contents, fed_dog)
                       SELECT id, ?, ?, ?, ?, ?, ? FROM accounts WHERE id = ?
                       ON CONFLICT(account_id, actor_uid, friend_uid, kind) DO UPDATE SET
                         observed_at = excluded.observed_at, contents = excluded.contents, fed_dog = excluded.fed_dog
                       WHERE excluded.observed_at >= farm_friend_observations.observed_at`)
        .run(actor, uid, land ? 'land' : 'pond', snapshot.observedAt,
          JSON.stringify(contents), Number(land && snapshot.fedDog), accountId);
    },
    remove(actor, uid) {
      getDb().prepare('DELETE FROM farm_friend_observations WHERE account_id = ? AND actor_uid = ? AND friend_uid = ?')
        .run(accountId, actor, uid);
    },
  };
}

export function loadRanchFriendObservations(accountId: number, actor: string): RanchFriendObservationRow[] {
  return getDb().prepare(`SELECT friend_uid AS uid, observed_at AS observedAt, animal_read_at AS animalReadAt, post_at AS postAt,
                                  steal_at AS stealAt, feed_quantity AS feedQuantity, feeding_guard AS feedingGuard,
                                  revisit_at AS revisitAt, revisit_until AS revisitUntil,
                                  animal_activity_until AS animalActivityUntil, farm_wake_attempt_at AS farmWakeAttemptAt,
                                  selected_animal AS selectedAnimal, signature
                          FROM ranch_friend_observations WHERE account_id = ? AND actor_uid = ?`)
    .all(accountId, actor) as unknown as RanchFriendObservationRow[];
}

export function ranchAnimalImportRevision(accountId: number, actor: string): number {
  return loadOptions(accountId, 'ranchAnimalImport:' + actor, { revision: 0 }).revision;
}

export function saveRanchFriendObservation(accountId: number, actor: string, row: RanchFriendObservationRow): void {
  getDb().prepare(`INSERT INTO ranch_friend_observations
                     (account_id, actor_uid, friend_uid, observed_at, animal_read_at, post_at, steal_at,
                      feed_quantity, feeding_guard, revisit_at, revisit_until, animal_activity_until, farm_wake_attempt_at,
                      selected_animal, signature)
                   SELECT id, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ? FROM accounts WHERE id = ?
                   ON CONFLICT(account_id, actor_uid, friend_uid) DO UPDATE SET
                     observed_at = excluded.observed_at, animal_read_at = excluded.animal_read_at, post_at = excluded.post_at,
                     steal_at = excluded.steal_at, feed_quantity = excluded.feed_quantity,
                     feeding_guard = excluded.feeding_guard, revisit_at = excluded.revisit_at,
                     revisit_until = excluded.revisit_until, animal_activity_until = excluded.animal_activity_until,
                     farm_wake_attempt_at = MAX(ranch_friend_observations.farm_wake_attempt_at, excluded.farm_wake_attempt_at),
                     selected_animal = excluded.selected_animal, signature = excluded.signature
                   WHERE excluded.observed_at >= ranch_friend_observations.observed_at`)
    .run(actor, row.uid, row.observedAt, row.animalReadAt ?? null, row.postAt, row.stealAt, row.feedQuantity, row.feedingGuard,
      row.revisitAt, row.revisitUntil, row.animalActivityUntil, row.farmWakeAttemptAt, row.selectedAnimal ?? null, row.signature, accountId);
}

export function consumeRanchFriendObservation(
  accountId: number, actor: string, row: RanchFriendObservationRow, consumeRevisit: boolean,
): boolean {
  const result = getDb().prepare(`UPDATE ranch_friend_observations
                                  SET post_at = NULL, steal_at = NULL, feed_quantity = 0,
                                      revisit_at = ?, revisit_until = ?
                                  WHERE account_id = ? AND actor_uid = ? AND friend_uid = ?
                                    AND observed_at = ? AND animal_read_at IS ? AND post_at IS ? AND steal_at IS ? AND feed_quantity = ?
                                    AND feeding_guard = ? AND revisit_at IS ? AND revisit_until IS ?
                                    AND farm_wake_attempt_at = ? AND selected_animal IS ? AND signature = ?`)
    .run(consumeRevisit ? null : row.revisitAt, consumeRevisit ? null : row.revisitUntil,
      accountId, actor, row.uid, row.observedAt, row.animalReadAt ?? null, row.postAt, row.stealAt, row.feedQuantity, row.feedingGuard,
      row.revisitAt, row.revisitUntil, row.farmWakeAttemptAt, row.selectedAnimal ?? null, row.signature);
  return Number(result.changes) > 0;
}

export function claimRanchFarmWake(
  accountId: number, actor: string, uid: string, row: RanchFriendObservationRow | undefined, now: number,
): boolean {
  const db = getDb();
  if (!row) {
    return Number(db.prepare(`INSERT INTO ranch_friend_observations
                                (account_id, actor_uid, friend_uid, observed_at, farm_wake_attempt_at, signature)
                              SELECT id, ?, ?, 0, ?, '' FROM accounts WHERE id = ?
                              ON CONFLICT(account_id, actor_uid, friend_uid) DO NOTHING`).run(actor, uid, now, accountId).changes) > 0;
  }
  return Number(db.prepare(`UPDATE ranch_friend_observations
                               SET farm_wake_attempt_at = ?, post_at = NULL, steal_at = NULL, feed_quantity = 0,
                                   revisit_at = NULL, revisit_until = NULL
                             WHERE account_id = ? AND actor_uid = ? AND friend_uid = ?
                               AND observed_at = ? AND animal_read_at IS ? AND animal_activity_until IS ?
                               AND farm_wake_attempt_at = ? AND signature = ?`)
    .run(now, accountId, actor, uid, row.observedAt, row.animalReadAt ?? null, row.animalActivityUntil, row.farmWakeAttemptAt, row.signature).changes) > 0;
}

export function removeRanchFriendObservation(accountId: number, actor: string, friend: string): void {
  getDb().prepare(`DELETE FROM ranch_friend_observations WHERE account_id = ? AND actor_uid = ? AND friend_uid = ?`)
    .run(accountId, actor, friend);
}

export function validSharkTimeDelta(value: unknown): value is number {
  return typeof value === 'number' && Number.isInteger(value) && Math.abs(value) <= 5000;
}

// Account IDs start at 1. The host settings row belongs to the installation.
export function readSharkHostSettings() {
  const stored = db?.isOpen ? loadOptions(0, 'sharkHost', { time_delta: 0 }) : undefined;
  return { time_delta: validSharkTimeDelta(stored?.time_delta) ? stored.time_delta : 0 };
}

export function loadAllOptions(accountId: number) {
  const farm = loadOptions(accountId, 'farm', FARM_DEFAULTS);
  const ranch = loadOptions(accountId, 'ranch', RANCH_DEFAULTS);
  // Older web accounts could enable the desktop's shared preference from either form.
  farm.closeIsMin = ranch.closeIsMin = farm.closeIsMin || ranch.closeIsMin;
  return {
    farm,
    ranch,
    global: loadOptions(accountId, 'global', GLOBAL_DEFAULTS),
    sharkHost: readSharkHostSettings(),
  };
}

export function saveWindowCloseOptions(accountId: number, farm: typeof FARM_DEFAULTS, ranch: typeof RANCH_DEFAULTS, enabled: boolean): void {
  getDb().prepare(`INSERT INTO settings (account_id, section, value) VALUES (?, 'farm', ?), (?, 'ranch', ?)
                   ON CONFLICT(account_id, section) DO UPDATE SET value = excluded.value`)
    .run(accountId, JSON.stringify({ ...farm, closeIsMin: enabled }), accountId, JSON.stringify({ ...ranch, closeIsMin: enabled }));
}

export function appendLog(accountId: number, channel: string, text: string): void {
  getDb().prepare('INSERT INTO logs (account_id, channel, text) VALUES (?,?,?)').run(accountId, channel, text);
}

export function readLogs(accountId: number, channel: string | null, afterId: number, limit = 500): unknown[] {
  const d = getDb();
  if (channel) {
    return d.prepare('SELECT * FROM logs WHERE account_id = ? AND channel = ? AND id > ? ORDER BY id LIMIT ?')
      .all(accountId, channel, afterId, limit);
  }
  return d.prepare('SELECT * FROM logs WHERE account_id = ? AND id > ? ORDER BY id LIMIT ?')
    .all(accountId, afterId, limit);
}

export function upsertLands(rows: LandRow[]): void {
  const d = getDb();
  const st = d.prepare(`INSERT INTO lands (uId, landId, landType, seedId, seedName, plantAt, ripeAt, watered, weeded, fertilized, state)
                        VALUES (?,?,?,?,?,?,?,?,?,?,?)
                        ON CONFLICT(uId, landId) DO UPDATE SET
                          landType=excluded.landType, seedId=excluded.seedId, seedName=excluded.seedName,
                          plantAt=excluded.plantAt, ripeAt=excluded.ripeAt, watered=excluded.watered,
                          weeded=excluded.weeded, fertilized=excluded.fertilized, state=excluded.state`);
  for (const r of rows) st.run(r.uId, r.landId, r.landType, r.seedId, r.seedName, r.plantAt, r.ripeAt, r.watered, r.weeded, r.fertilized, r.state);
}

export function upsertAnimals(rows: AnimalRow[]): void {
  const d = getDb();
  const st = d.prepare(`INSERT INTO animals (uId, sId, name, level, house, exp, money, state)
                        VALUES (?,?,?,?,?,?,?,?)
                        ON CONFLICT(uId, sId) DO UPDATE SET
                          name=excluded.name, level=excluded.level, house=excluded.house,
                          exp=excluded.exp, money=excluded.money, state=excluded.state`);
  for (const r of rows) st.run(r.uId, r.sId, r.name, r.level, r.house, r.exp, r.money, r.state);
}
