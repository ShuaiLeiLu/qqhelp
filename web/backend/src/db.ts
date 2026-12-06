/**
 * 存储层 —— 对应原软件 Data.mdb（Jet 4.0，ADO 晚期绑定）+ Options/setting/user.dat。
 * 表结构照抄 MDB 已见列：Lands(uId, LandID, …)、Animals(uId, sId, …)。
 * 网页端以 node:sqlite 替代 Jet（文档 §9.3 决策 5）。
 */
import { DatabaseSync } from 'node:sqlite';
import { mkdirSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { FARM_DEFAULTS, RANCH_DEFAULTS, GLOBAL_DEFAULTS, mergeOptions } from './config.js';
import type { FarmOptions, RanchOptions, GlobalOptions } from './config.js';

export interface AccountRow {
  id: number;
  qq: string;
  nickname: string;
  remember: number;      // RememberCheck
  cookie: string;        // 会话 cookie（ptlogin2/pt4token/gtk）
  created_at: string;
}

export interface LandRow {
  uId: string;
  landId: number;
  landType: string;      // 普通/红/黑/金/紫晶/蓝晶/黑晶/VIP
  seedId: number;
  seedName: string;
  plantAt: number;       // 服务器时间戳(ms)
  ripeAt: number;
  watered: number;
  weeded: number;
  fertilized: number;
  state: string;         // 成长期/收获期/生病中…
}

export interface AnimalRow {
  uId: string;
  sId: number;
  name: string;
  level: number;
  house: 'wo' | 'pe';    // 窝 / 棚
  exp: number;
  money: number;
  state: string;
}

let db: DatabaseSync | null = null;

export function openDb(dataDir: string): DatabaseSync {
  if (db) return db;
  mkdirSync(dataDir, { recursive: true });
  db = new DatabaseSync(join(dataDir, 'qqhelper.db'));
  db.exec(`
    PRAGMA journal_mode = WAL;
    CREATE TABLE IF NOT EXISTS accounts (
      id INTEGER PRIMARY KEY AUTOINCREMENT,
      qq TEXT NOT NULL UNIQUE,
      nickname TEXT NOT NULL DEFAULT '',
      remember INTEGER NOT NULL DEFAULT 0,
      cookie TEXT NOT NULL DEFAULT '',
      created_at TEXT NOT NULL DEFAULT (datetime('now'))
    );
    CREATE TABLE IF NOT EXISTS settings (
      account_id INTEGER NOT NULL,
      section TEXT NOT NULL,          -- farm | ranch | global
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

export function upsertAccount(qq: string, nickname = '', remember = 0, cookie = ''): AccountRow {
  const d = getDb();
  d.prepare(`INSERT INTO accounts (qq, nickname, remember, cookie) VALUES (?,?,?,?)
              ON CONFLICT(qq) DO UPDATE SET
                nickname = CASE WHEN excluded.nickname <> '' THEN excluded.nickname ELSE accounts.nickname END,
                remember = excluded.remember,
                cookie = CASE WHEN excluded.cookie <> '' THEN excluded.cookie ELSE accounts.cookie END`)
    .run(qq, nickname, remember, cookie);
  return getAccount(qq)!;
}

export function clearAccountCookie(id: number): void {
  getDb().prepare("UPDATE accounts SET cookie = '' WHERE id = ?").run(id);
}

export function deleteAccount(id: number): void {
  const d = getDb();
  d.prepare('DELETE FROM settings WHERE account_id = ?').run(id);
  d.prepare('DELETE FROM logs WHERE account_id = ?').run(id);
  d.prepare('DELETE FROM accounts WHERE id = ?').run(id);
}

export function loadOptions<T extends object>(accountId: number, section: string, defaults: T): T {
  const row = getDb().prepare('SELECT value FROM settings WHERE account_id = ? AND section = ?')
    .get(accountId, section) as { value: string } | undefined;
  let stored: unknown = null;
  try { stored = row ? JSON.parse(row.value) : null; } catch { stored = null; }  // 损坏 → 回退默认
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