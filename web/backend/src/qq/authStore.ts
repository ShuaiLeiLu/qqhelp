/**
 * 1:1 复刻鲨鱼 Next 的账号目录与 Token 加密存储（crates/shark-infra）：
 *   data/
 *     accounts/
 *       <qq>/
 *         authdata.txt   ← OpenSSL/CryptoJS "Salted__" AES-256-CBC (MD5 EVP_BytesToKey, passphrase="dhsfphj1984014u2")
 *                          明文 JSON: {"appid":"101880988","openid":"...","token":"..."}
 *         account.json   ← {"account","uid","nickname","headsrc","platform","version","wxpusherid","pushkeys","logsave"}
 *         auto.run       ← "Y" | "N"
 *     .trash/
 *       <qq>-<ts>/       ← 删号回收目录（非破坏式隔离）
 *
 * 所有文件写盘均走「同目录临时文件 + 原子 rename」，并拒绝符号链接与非法 QQ 目录名。
 */
import { createCipheriv, createDecipheriv, createHash, randomBytes } from 'node:crypto';
import {
  existsSync,
  lstatSync,
  mkdirSync,
  readdirSync,
  readFileSync,
  renameSync,
  rmSync,
  writeFileSync,
} from 'node:fs';
import { join } from 'node:path';

/** 与鲨鱼 Next shark-infra 完全一致的 authdata.txt 加密口令 */
const SHARK_AUTH_PASSPHRASE = 'dhsfphj1984014u2';
const SALTED_MAGIC = Buffer.from('Salted__', 'ascii');
const MAX_AUTH_FILE_BYTES = 32 * 1024;
const MAX_ACCOUNT_JSON_BYTES = 512 * 1024;
const QQ_RE = /^\d{5,15}$/;

export interface SharkAuthData {
  appid: string;
  openid: string;
  token: string;
}

export interface SharkAccountJson {
  account: string;
  uid: string;
  nickname: string;
  headsrc: string;
  platform: string;
  version: string;
  wxpusherid: string;
  pushkeys: string;
  logsave: boolean;
}

export interface DiskAccountEntry {
  qq: string;
  account: SharkAccountJson;
  auth: SharkAuthData | null;
  autoRun: boolean;
}

export function isValidQq(qq: string): boolean {
  return QQ_RE.test(qq);
}

/** 校验三元组字段合法且不含头注入字符（参考鲨鱼 Next 16 KiB / 控制字符限制） */
export function validateAuthData(raw: unknown): SharkAuthData {
  if (!raw || typeof raw !== 'object') throw new Error('AUTHORIZATION_CORRUPT: 授权数据不是对象');
  const rec = raw as Record<string, unknown>;
  const appid = typeof rec.appid === 'string' ? rec.appid.trim() : '';
  const openid = typeof rec.openid === 'string' ? rec.openid.trim() : '';
  const token = typeof rec.token === 'string' ? rec.token.trim() : '';
  if (!appid || !openid || !token) {
    throw new Error('AUTHORIZATION_CORRUPT: 授权数据缺少 appid/openid/token');
  }
  const combinedLen = appid.length + openid.length + token.length;
  if (combinedLen > 16 * 1024) {
    throw new Error('AUTHORIZATION_CORRUPT: QQ 授权凭据超过 16 KiB');
  }
  for (const [k, v] of [['appid', appid], ['openid', openid], ['token', token]] as const) {
    if (/[\r\n\0;,\s]/.test(v)) {
      throw new Error(`AUTHORIZATION_CORRUPT: ${k} 包含非法字符`);
    }
  }
  return { appid, openid, token };
}

/** OpenSSL EVP_BytesToKey (MD5, count=1) —— 与 CryptoJS.AES / 鲨鱼 Next Rust 后端二进制互通 */
function evpBytesToKey(passphrase: string, salt: Buffer, keyLen = 32, ivLen = 16): { key: Buffer; iv: Buffer } {
  const pass = Buffer.from(passphrase, 'utf8');
  const chunks: Buffer[] = [];
  let prev = Buffer.alloc(0);
  let total = 0;
  while (total < keyLen + ivLen) {
    prev = createHash('md5').update(prev).update(pass).update(salt).digest();
    chunks.push(prev);
    total += prev.length;
  }
  const derived = Buffer.concat(chunks);
  return {
    key: derived.subarray(0, keyLen),
    iv: derived.subarray(keyLen, keyLen + ivLen),
  };
}

/** 加密为鲨鱼 Next authdata.txt 格式（Base64("Salted__" + 8B salt + AES-256-CBC-PKCS7(json))） */
export function encryptSharkAuth(auth: SharkAuthData): string {
  const clean = validateAuthData(auth);
  const plaintext = Buffer.from(JSON.stringify(clean), 'utf8');
  const salt = randomBytes(8);
  const { key, iv } = evpBytesToKey(SHARK_AUTH_PASSPHRASE, salt);
  const cipher = createCipheriv('aes-256-cbc', key, iv);
  const encrypted = Buffer.concat([cipher.update(plaintext), cipher.final()]);
  return Buffer.concat([SALTED_MAGIC, salt, encrypted]).toString('base64');
}

/** 解密鲨鱼 Next authdata.txt（兼容旧版明文 JSON 回退） */
export function decryptSharkAuth(encoded: string): SharkAuthData {
  const trimmed = encoded.trim();
  if (!trimmed) throw new Error('InvalidEnvelope: 空授权数据');
  if (trimmed.length > MAX_AUTH_FILE_BYTES) throw new Error('InvalidEnvelope: 授权数据过大');

  // 兼容明文 JSON（便于平滑迁移旧数据）
  if (trimmed.startsWith('{')) {
    return validateAuthData(JSON.parse(trimmed));
  }

  let raw: Buffer;
  try {
    if (!/^[A-Za-z0-9+/=\r\n]+$/.test(trimmed)) throw new Error('InvalidBase64');
    raw = Buffer.from(trimmed, 'base64');
  } catch {
    throw new Error('InvalidBase64: authdata.txt 不是有效的 Base64');
  }
  // 至少包含 "Salted__" (8) + salt (8) + 1 个 AES 块 (16)
  if (raw.length < 32 || !raw.subarray(0, 8).equals(SALTED_MAGIC)) {
    throw new Error('InvalidEnvelope: authdata.txt 缺少 Salted__ 头部');
  }
  const salt = raw.subarray(8, 16);
  const ciphertext = raw.subarray(16);
  if (ciphertext.length % 16 !== 0) {
    throw new Error('InvalidEnvelope: 密文长度不是 16 字节倍数');
  }

  const { key, iv } = evpBytesToKey(SHARK_AUTH_PASSPHRASE, salt);
  let decrypted: Buffer;
  try {
    const decipher = createDecipheriv('aes-256-cbc', key, iv);
    decrypted = Buffer.concat([decipher.update(ciphertext), decipher.final()]);
  } catch {
    throw new Error('Decrypt: authdata.txt AES 解密失败');
  }

  let text: string;
  try {
    text = new TextDecoder('utf-8', { fatal: true }).decode(decrypted);
  } catch {
    throw new Error('InvalidUtf8: authdata.txt 解密结果不是有效 UTF-8');
  }

  return validateAuthData(JSON.parse(text));
}

function assertNotSymlink(path: string): void {
  if (existsSync(path) && lstatSync(path).isSymbolicLink()) {
    throw new Error(`账号路径不能是符号链接: ${path}`);
  }
}

/** 原子写入：同目录临时文件 + rename（参考鲨鱼 Next .shark-auth-*.tmp / .shark-write-*.tmp） */
function atomicWriteFile(targetPath: string, content: string, tmpPrefix: string): void {
  const dir = join(targetPath, '..');
  mkdirSync(dir, { recursive: true });
  assertNotSymlink(dir);
  assertNotSymlink(targetPath);
  const tmpPath = join(dir, `${tmpPrefix}-${process.pid}-${Date.now()}-${randomBytes(4).toString('hex')}.tmp`);
  try {
    writeFileSync(tmpPath, content, { encoding: 'utf8', mode: 0o600 });
    renameSync(tmpPath, targetPath);
  } catch (err) {
    try { rmSync(tmpPath, { force: true }); } catch { /* ignore */ }
    throw err;
  }
}

export function accountDirPath(dataDir: string, qq: string): string {
  if (!isValidQq(qq)) throw new Error(`账号名称无效: ${qq}`);
  const accountsRoot = join(dataDir, 'accounts');
  mkdirSync(accountsRoot, { recursive: true });
  assertNotSymlink(accountsRoot);
  return join(accountsRoot, qq);
}

/** 原子写入 accounts/<qq>/account.json 与 accounts/<qq>/authdata.txt */
export function writeAccountAuthFiles(
  dataDir: string,
  qq: string,
  auth: SharkAuthData,
  meta: Partial<SharkAccountJson> = {},
): { account: SharkAccountJson; encryptedAuth: string } {
  const accDir = accountDirPath(dataDir, qq);
  mkdirSync(accDir, { recursive: true });
  assertNotSymlink(accDir);

  const existing = readAccountJson(dataDir, qq);
  const account: SharkAccountJson = {
    account: qq,
    uid: meta.uid ?? existing?.uid ?? '',
    nickname: meta.nickname ?? existing?.nickname ?? qq,
    headsrc: meta.headsrc ?? existing?.headsrc ?? '',
    platform: meta.platform ?? existing?.platform ?? 'qq',
    version: meta.version ?? existing?.version ?? '',
    wxpusherid: meta.wxpusherid ?? existing?.wxpusherid ?? '',
    pushkeys: meta.pushkeys ?? existing?.pushkeys ?? '',
    logsave: meta.logsave ?? existing?.logsave ?? false,
  };

  const encryptedAuth = encryptSharkAuth(auth);
  atomicWriteFile(join(accDir, 'authdata.txt'), encryptedAuth, '.shark-auth');
  atomicWriteFile(join(accDir, 'account.json'), JSON.stringify(account, null, 2), '.shark-write');
  return { account, encryptedAuth };
}

export function readAccountJson(dataDir: string, qq: string): SharkAccountJson | null {
  try {
    const directory = accountDirPath(dataDir, qq);
    assertNotSymlink(directory);
    const file = join(directory, 'account.json');
    if (!existsSync(file)) return null;
    assertNotSymlink(file);
    const stat = lstatSync(file);
    if (!stat.isFile() || stat.size > MAX_ACCOUNT_JSON_BYTES) return null;
    const raw = JSON.parse(readFileSync(file, 'utf8')) as Partial<SharkAccountJson>;
    return {
      account: String(raw.account || qq),
      uid: String(raw.uid ?? ''),
      nickname: String(raw.nickname ?? ''),
      headsrc: String(raw.headsrc ?? ''),
      platform: String(raw.platform ?? 'qq'),
      version: typeof raw.version === 'string' ? raw.version : '',
      wxpusherid: String(raw.wxpusherid ?? ''),
      pushkeys: String(raw.pushkeys ?? ''),
      logsave: Boolean(raw.logsave),
    };
  } catch {
    return null;
  }
}

export function readAccountAuthFile(dataDir: string, qq: string): SharkAuthData | null {
  try {
    const directory = accountDirPath(dataDir, qq);
    assertNotSymlink(directory);
    const file = join(directory, 'authdata.txt');
    if (!existsSync(file)) return null;
    assertNotSymlink(file);
    const stat = lstatSync(file);
    if (!stat.isFile() || stat.size > MAX_AUTH_FILE_BYTES) return null;
    return decryptSharkAuth(readFileSync(file, 'utf8'));
  } catch {
    return null;
  }
}

export function clearAccountAuthFile(dataDir: string, qq: string): void {
  if (!isValidQq(qq)) return;
  try {
    const directory = accountDirPath(dataDir, qq);
    assertNotSymlink(directory);
    const file = join(directory, 'authdata.txt');
    if (existsSync(file)) rmSync(file, { force: true });
  } catch { /* ignore */ }
}

export function readAutoRunFlag(dataDir: string, qq: string): boolean {
  try {
    const directory = accountDirPath(dataDir, qq);
    assertNotSymlink(directory);
    const file = join(directory, 'auto.run');
    if (!existsSync(file)) return false;
    assertNotSymlink(file);
    return readFileSync(file, 'utf8').trim().toUpperCase() === 'Y';
  } catch {
    return false;
  }
}

export function writeAutoRunFlag(dataDir: string, qq: string, enabled: boolean): void {
  if (!isValidQq(qq)) return;
  const accDir = accountDirPath(dataDir, qq);
  mkdirSync(accDir, { recursive: true });
  assertNotSymlink(accDir);
  atomicWriteFile(join(accDir, 'auto.run'), enabled ? 'Y' : 'N', '.auto.run');
}

/** 删号时移入 data/.trash/<qq>-<ts>（参考鲨鱼 Next 账号回收目录） */
export function trashAccountDir(dataDir: string, qq: string): void {
  const accDir = accountDirPath(dataDir, qq);
  if (!existsSync(accDir)) return;
  assertNotSymlink(accDir);
  const trashRoot = join(dataDir, '.trash');
  mkdirSync(trashRoot, { recursive: true });
  assertNotSymlink(trashRoot);
  const dest = join(trashRoot, `${qq}-${Date.now()}-${randomBytes(3).toString('hex')}`);
  renameSync(accDir, dest);
}

/** 启动扫描 data/accounts/<qq>/，自动发现包括从鲨鱼 Next 复制过来的账号与 authdata.txt */
export function scanDiskAccounts(dataDir: string): DiskAccountEntry[] {
  const accountsRoot = join(dataDir, 'accounts');
  if (!existsSync(accountsRoot)) return [];
  assertNotSymlink(accountsRoot);
  const entries: DiskAccountEntry[] = [];
  for (const name of readdirSync(accountsRoot)) {
    if (!isValidQq(name)) continue;
    const accDir = join(accountsRoot, name);
    try {
      const st = lstatSync(accDir);
      if (st.isSymbolicLink() || !st.isDirectory()) continue;
    } catch {
      continue;
    }
    const metadata = readAccountJson(dataDir, name);
    const auth = readAccountAuthFile(dataDir, name);
    if (!metadata && !auth) continue;
    const account = metadata ?? {
      account: name,
      uid: '',
      nickname: name,
      headsrc: '',
      platform: 'qq',
      version: '',
      wxpusherid: '',
      pushkeys: '',
      logsave: false,
    };
    const autoRun = readAutoRunFlag(dataDir, name);
    entries.push({ qq: name, account, auth, autoRun });
  }
  return entries;
}
