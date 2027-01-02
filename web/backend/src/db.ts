/**
 * 存储层 —— 对应原软件 Data.mdb + 鲨鱼 Next accounts/<qq>/ 双轨同步：
 *   - SQLite 持有账号归属和凭据密文，磁盘目录保留兼容镜像
 *   - 配置、农牧状态与历史日志以账号为边界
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
  owner_user_id: number | null;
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
    PRAGMA foreign_keys = ON;
    PRAGMA busy_timeout = 5000;
    PRAGMA journal_mode = WAL;
    CREATE TABLE IF NOT EXISTS users (
      id INTEGER PRIMARY KEY AUTOINCREMENT,
      username TEXT NOT NULL,
      username_key TEXT NOT NULL UNIQUE,
      role TEXT NOT NULL CHECK (role IN ('admin', 'user')),
      password_hash TEXT NOT NULL,
      disabled_at INTEGER,
      created_at INTEGER NOT NULL,
      last_login_at INTEGER
    );
    CREATE TABLE IF NOT EXISTS web_sessions (
      token_hash BLOB PRIMARY KEY NOT NULL CHECK (length(token_hash) = 32),
      user_id INTEGER NOT NULL REFERENCES users(id) ON DELETE CASCADE,
      expires_at INTEGER NOT NULL,
      remember INTEGER NOT NULL CHECK (remember IN (0, 1))
    );
    CREATE INDEX IF NOT EXISTS web_sessions_user ON web_sessions(user_id);
    CREATE INDEX IF NOT EXISTS web_sessions_expiry ON web_sessions(expires_at);
    CREATE TABLE IF NOT EXISTS auth_settings (
      id INTEGER PRIMARY KEY CHECK (id = 1),
      allow_registration INTEGER NOT NULL DEFAULT 1 CHECK (allow_registration IN (0, 1))
    );
    INSERT INTO auth_settings(id) VALUES (1) ON CONFLICT(id) DO NOTHING;
    CREATE TABLE IF NOT EXISTS auth_throttles (
      scope TEXT NOT NULL,
      bucket_key TEXT NOT NULL,
      failures INTEGER NOT NULL,
      window_end INTEGER NOT NULL,
      PRIMARY KEY (scope, bucket_key)
    );
    CREATE INDEX IF NOT EXISTS auth_throttles_expiry ON auth_throttles(window_end);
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
    CREATE INDEX IF NOT EXISTS idx_logs_account_order ON logs(account_id, id);
  `);
  // 平滑迁移旧库
  ensureColumn(db, 'accounts', 'uid', "TEXT NOT NULL DEFAULT ''");
  ensureColumn(db, 'accounts', 'avatar', "TEXT NOT NULL DEFAULT ''");
  ensureColumn(db, 'accounts', 'owner_user_id', 'INTEGER REFERENCES users(id) ON DELETE RESTRICT');
  db.exec(`
    CREATE INDEX IF NOT EXISTS accounts_by_owner ON accounts(owner_user_id, id);
    CREATE TRIGGER IF NOT EXISTS accounts_require_owner BEFORE INSERT ON accounts
      WHEN NEW.owner_user_id IS NULL AND EXISTS (SELECT 1 FROM users)
      BEGIN SELECT RAISE(ABORT, 'QQ account owner required'); END;
    CREATE TRIGGER IF NOT EXISTS accounts_preserve_owner BEFORE UPDATE OF owner_user_id ON accounts
      WHEN (OLD.owner_user_id IS NOT NULL AND OLD.owner_user_id IS NOT NEW.owner_user_id)
        OR (NEW.owner_user_id IS NULL AND EXISTS (SELECT 1 FROM users))
      BEGIN SELECT RAISE(ABORT, 'QQ account owner is immutable'); END;
  `);
  ensureColumn(db, 'ranch_friend_observations', 'feed_quantity', 'INTEGER NOT NULL DEFAULT 0');
  ensureColumn(db, 'ranch_friend_observations', 'feeding_guard', 'INTEGER NOT NULL DEFAULT 0');
  ensureColumn(db, 'ranch_friend_observations', 'revisit_at', 'INTEGER');
  ensureColumn(db, 'ranch_friend_observations', 'revisit_until', 'INTEGER');
  ensureColumn(db, 'ranch_friend_observations', 'animal_activity_until', 'INTEGER');
  ensureColumn(db, 'ranch_friend_observations', 'farm_wake_attempt_at', 'INTEGER NOT NULL DEFAULT 0');
  ensureColumn(db, 'ranch_friend_observations', 'selected_animal', 'INTEGER');
  ensureColumn(db, 'ranch_friend_observations', 'animal_read_at', 'REAL');
  // 幂等清理旧插件配置节与活动缓存（按冻结约束不做一次性自动迁移）
  db.exec(`DELETE FROM settings WHERE section IN ('shark', 'sharkHost') OR section LIKE 'sharkActivityCache:%';`);
  return db;
}

export function getDb(): DatabaseSync {
  if (!db) throw new Error('db not opened');
  return db;
}

export function inImmediateTransaction<T>(run: () => T): T {
  const database = getDb();
  database.exec('BEGIN IMMEDIATE');
  try {
    const result = run();
    database.exec('COMMIT');
    return result;
  } catch (error) {
    database.exec('ROLLBACK');
    throw error;
  }
}

export function listAccounts(): AccountRow[] {
  return getDb().prepare('SELECT * FROM accounts ORDER BY id').all() as unknown as AccountRow[];
}

export function listOwnedAccounts(ownerId: number): AccountRow[] {
  return getDb().prepare('SELECT * FROM accounts WHERE owner_user_id = ? ORDER BY id').all(ownerId) as unknown as AccountRow[];
}

export function listEnabledAccounts(): AccountRow[] {
  return getDb().prepare(`SELECT a.* FROM accounts a JOIN users u ON u.id = a.owner_user_id
    WHERE u.disabled_at IS NULL ORDER BY a.id`).all() as unknown as AccountRow[];
}

export function getOwnedAccount(id: number, ownerId: number): AccountRow | undefined {
  return getDb().prepare('SELECT * FROM accounts WHERE id = ? AND owner_user_id = ?').get(id, ownerId) as AccountRow | undefined;
}

export function getAccount(qq: string): AccountRow | undefined {
  return getDb().prepare('SELECT * FROM accounts WHERE qq = ?').get(qq) as AccountRow | undefined;
}

export function getAccountById(id: number): AccountRow | undefined {
  return getDb().prepare('SELECT * FROM accounts WHERE id = ?').get(id) as AccountRow | undefined;
}

export function upsertAccount(...args: Parameters<typeof upsertAccountInTransaction>): AccountRow {
  return inImmediateTransaction(() => upsertAccountInTransaction(...args));
}

export class AccountAlreadyBound extends Error {}

/** Caller holds an immediate transaction, including any Web session recheck. */
export function upsertAccountInTransaction(
  qq: string,
  nickname = '',
  remember = 0,
  cookie = '',
  uid = '',
  avatar = '',
  desktopPlanting?: DesktopPlantingSettings,
  desktopDaily: readonly DesktopDailySnapshot[] = [],
  ownerId: number | null = null,
): AccountRow {
  const d = getDb();
  const isNew = !getAccount(qq);
  const account = d.prepare(`INSERT INTO accounts (qq, uid, nickname, avatar, remember, cookie, owner_user_id) VALUES (?,?,?,?,?,?,?)
            ON CONFLICT(qq) DO UPDATE SET
              uid = CASE WHEN excluded.uid <> '' THEN excluded.uid ELSE accounts.uid END,
              nickname = CASE WHEN excluded.nickname <> '' THEN excluded.nickname ELSE accounts.nickname END,
              avatar = CASE WHEN excluded.avatar <> '' THEN excluded.avatar ELSE accounts.avatar END,
              remember = excluded.remember,
              cookie = CASE WHEN excluded.cookie <> '' THEN excluded.cookie ELSE accounts.cookie END
            WHERE accounts.owner_user_id IS excluded.owner_user_id
            RETURNING *`).get(qq, uid, nickname, avatar, remember, cookie, ownerId) as AccountRow | undefined;
  if (!account) throw new AccountAlreadyBound('该 QQ 账号已绑定。');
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
  return account;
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
      if (d.prepare('SELECT 1 FROM accounts WHERE id <> ? AND (qq = ? OR uid = ?)').get(id, k, k)) continue;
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

export function loadAllOptions(accountId: number) {
  const farm = loadOptions(accountId, 'farm', FARM_DEFAULTS);
  const ranch = loadOptions(accountId, 'ranch', RANCH_DEFAULTS);
  // Older web accounts could enable the desktop's shared preference from either form.
  farm.closeIsMin = ranch.closeIsMin = farm.closeIsMin || ranch.closeIsMin;
  return {
    farm,
    ranch,
    global: loadOptions(accountId, 'global', GLOBAL_DEFAULTS),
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
  if (afterId <= 0) {
    return getDb().prepare(`WITH recent AS (
      SELECT id, account_id, channel, ts, text
      FROM logs
      WHERE account_id = ? AND (? IS NULL OR channel = ?)
      ORDER BY id DESC LIMIT ?
    ) SELECT row_number() OVER (ORDER BY id) AS id, account_id, channel, ts, text
      FROM recent ORDER BY id`).all(accountId, channel, channel, limit);
  }
  return getDb().prepare(`WITH account_logs AS (
    SELECT row_number() OVER (ORDER BY id) AS id, account_id, channel, ts, text
    FROM logs WHERE account_id = ?
  ) SELECT * FROM account_logs WHERE id > ? AND (? IS NULL OR channel = ?)
    ORDER BY id LIMIT ?`).all(accountId, afterId, channel, channel, limit);
}

/** 按账号保留最近 maxPerAccount 条运行日志，避免 SQLite 无限膨胀。 */
export function pruneOldLogs(maxPerAccount = 5000): number {
  const keep = Math.max(100, Math.floor(maxPerAccount));
  const d = getDb();
  const accounts = d.prepare('SELECT DISTINCT account_id FROM logs').all() as Array<{ account_id: number }>;
  let deleted = 0;
  const cutoffStmt = d.prepare('SELECT id FROM logs WHERE account_id = ? ORDER BY id DESC LIMIT 1 OFFSET ?');
  const deleteStmt = d.prepare('DELETE FROM logs WHERE account_id = ? AND id <= ?');
  for (const { account_id } of accounts) {
    const cutoff = cutoffStmt.get(account_id, keep) as { id: number } | undefined;
    if (!cutoff) continue;
    deleted += Number(deleteStmt.run(account_id, cutoff.id).changes);
  }
  if (deleted > 0) {
    try { d.exec('PRAGMA wal_checkpoint(PASSIVE)'); } catch { /* ignore */ }
  }
  return deleted;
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
