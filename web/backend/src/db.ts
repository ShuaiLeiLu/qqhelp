/**
 * 存储层 —— 对应原软件 Data.mdb + 鲨鱼 Next accounts/<qq>/ 双轨同步：
 *   - 凭据密文与账号元数据以 data/accounts/<qq>/authdata.txt + account.json 为准（1:1 鲨鱼 Next）
 *   - SQLite 维护索引、配置、农牧状态与历史日志，并确保删号在单事务内彻底隔离清理
 */
import { DatabaseSync } from 'node:sqlite';
import { mkdirSync } from 'node:fs';
import { join } from 'node:path';
import { FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS, mergeOptions } from './config.js';
import type { FarmOptions, RanchOptions, GlobalOptions } from './config.js';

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

let db: DatabaseSync | null = null;

function ensureColumn(database: DatabaseSync, table: string, col: string, ddl: string): void {
  const cols = database.prepare(`PRAGMA table_info(${table})`).all() as Array<{ name: string }>;
  if (!cols.some(c => c.name === col)) {
    database.exec(`ALTER TABLE ${table} ADD COLUMN ${col} ${ddl}`);
  }
}

export function openDb(dataDir: string): DatabaseSync {
  if (db) return db;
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
): AccountRow {
  const d = getDb();
  d.prepare(`INSERT INTO accounts (qq, uid, nickname, avatar, remember, cookie) VALUES (?,?,?,?,?,?)
              ON CONFLICT(qq) DO UPDATE SET
                uid = CASE WHEN excluded.uid <> '' THEN excluded.uid ELSE accounts.uid END,
                nickname = CASE WHEN excluded.nickname <> '' THEN excluded.nickname ELSE accounts.nickname END,
                avatar = CASE WHEN excluded.avatar <> '' THEN excluded.avatar ELSE accounts.avatar END,
                remember = excluded.remember,
                cookie = CASE WHEN excluded.cookie <> '' THEN excluded.cookie ELSE accounts.cookie END`)
    .run(qq, uid, nickname, avatar, remember, cookie);
  return getAccount(qq)!;
}

export function clearAccountCookie(id: number): void {
  getDb().prepare("UPDATE accounts SET cookie = '' WHERE id = ?").run(id);
}

/** 单事务彻底清理该账号的 settings / logs / lands / animals / accounts，不留孤儿数据 */
export function deleteAccount(id: number): AccountRow | undefined {
  const d = getDb();
  const acc = getAccountById(id);
  if (!acc) return undefined;
  d.exec('BEGIN');
  try {
    d.prepare('DELETE FROM settings WHERE account_id = ?').run(id);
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
  let stored: unknown = null;
  try { stored = row ? JSON.parse(row.value) : null; } catch { stored = null; }
  return mergeOptions(defaults, stored as Partial<T> | null);
}

export function saveOptions(accountId: number, section: string, value: object): void {
  getDb().prepare(`INSERT INTO settings (account_id, section, value) VALUES (?,?,?)
                   ON CONFLICT(account_id, section) DO UPDATE SET value = excluded.value`)
    .run(accountId, section, JSON.stringify(value));
}

export function loadAllOptions(accountId: number) {
  return {
    farm: loadOptions<FarmOptions>(accountId, 'farm', FARM_DEFAULTS),
    ranch: loadOptions<RanchOptions>(accountId, 'ranch', RANCH_DEFAULTS),
    global: loadOptions<GlobalOptions>(accountId, 'global', GLOBAL_DEFAULTS),
  };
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
