/**
 * QQ 账号登录与独立会话层 —— 1:1 还原鲨鱼 Next（crates/shark-application/src/qr_auth.rs）：
 *   1. 无头 QQ 互联 OAuth2 扫码登录：
 *      xlogin (appid=716027609, daid=381, pt_3rd_aid=101880988)
 *      → ptqrshow (提取 qrsig + PNG 校验)
 *      → hash33(qrsig) 计算 ptqrtoken
 *      → ptqrlogin (禁重定向 + 严格 ptuiCB 解析 + pt_openlogin_data)
 *      → 提取 (appid, openid, access_token)，缺 openid 时补查 graph.qq.com/oauth2.0/me
 *      → POST nc.qzone.qq.com/cgi-bin/cgi_farm_index (farmKey/farmKey2 签名) 验证并反查 QQ 号与昵称
 *      → 拉取 QQ 头像（失败不阻塞）
 *   2. 服务端不透明 QR 会话池（QrAuthManager）：
 *      - 64 位十六进制随机 sessionId（绝不把 qrsig/QQ Cookie 下发给前端）
 *      - 全局/单用户会话上限 + TTL 自动清理 + 归属用户隔离 + 显式 cancel 释放
 *   3. 按账号完全隔离的 QqSession：
 *      - 仅持有本账号的最小凭据 (appid, openid, token)，每次请求显式拼装 Cookie 头
 *      - 强制 *.qq.com 主机白名单 + HTTPS 校验，绝不把杂散 Set-Cookie 污染进账号持久态
 */
import { createHash, randomBytes } from 'node:crypto';
import { httpReq, isAllowedHost, type HttpRes } from '../httpx.js';
import {
  decryptSharkAuth,
  encryptSharkAuth,
  readAccountJson,
  validateAuthData,
  type SharkAuthData,
} from './authStore.js';

export interface CookieJar { [name: string]: string; }

const UA = 'Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/76.0.3809.87 Safari/537.36';
const QQ_APPID_PTLOGIN = '716027609';
const QQ_DAID = '381';
const QQ_FARM_CLIENT_ID = '101880988';
const QQ_AEGIS_UID = '8ca97f000001d6c4-cdc3240e03800520742000000000000000a48f74-9423';

const FARM_KEY_SALT_1 = 'OPdfqwn^&*w(281flebnd1##roplaq';
const FARM_KEY_SALT_2 = '(UuqQ=Ze93spP*:s1E/kkGt-:s^|Su';

const ALLOWED_QQ_HOSTS = ['*.qq.com'];
const ALLOWED_QR_COOKIE_NAMES = new Set([
  'pt_clientip',
  'pt_local_token',
  'pt_login_sig',
  'pt_serverip',
  'uikey',
  '__aegis_uid',
  'qrsig',
]);
const MAX_COOKIE_HEADER_BYTES = 16 * 1024;
const MAX_COOKIE_COUNT = 32;
const PNG_MAGIC = Buffer.from([0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a]);

/** 1:1 鲨鱼 Next hash33(qrsig) -> ptqrtoken */
export function hash33(qrsig: string): string {
  let e = 0;
  for (let i = 0; i < qrsig.length; i++) {
    e = (e + ((e << 5) | 0) + qrsig.charCodeAt(i)) & 0x7fffffff;
  }
  return String(e);
}

/** 1:1 QQHelper (0x6cdcd0 / 0x6d8f54) farmTime / farmKey / farmKey2 MD5 签名：Delete(salt, 1, farmTime mod 10) 后 MD5(farmTime + salt) */
export function buildFarmSign(farmTime: string | number = '0'): { farmTime: string; farmKey: string; farmKey2: string } {
  const num = Math.max(0, Math.floor(Number(farmTime) || 0));
  const t = String(num);
  const cut = num % 10;
  const farmKey = createHash('md5').update(t + FARM_KEY_SALT_1.slice(cut), 'utf8').digest('hex');
  const farmKey2 = createHash('md5').update(t + FARM_KEY_SALT_2.slice(cut), 'utf8').digest('hex');
  return { farmTime: t, farmKey, farmKey2 };
}

/** 1:1 QQHelper (0x6c9ad8) g_tk 哈希（DJB2-5381） */
export function computeGtk(skeyOrToken: string): number {
  let h = 5381;
  for (let i = 0; i < skeyOrToken.length; i++) {
    h += (h << 5) + skeyOrToken.charCodeAt(i);
  }
  return h & 0x7fffffff;
}

/** 1:1 鲨鱼 Next 农场请求 Cookie 拼装：appid=...; openid=...; token=... */
export function buildAuthCookieHeader(auth: SharkAuthData): string {
  const clean = validateAuthData(auth);
  const header = `appid=${clean.appid}; openid=${clean.openid}; token=${clean.token}`;
  if (Buffer.byteLength(header, 'utf8') > MAX_COOKIE_HEADER_BYTES) {
    throw new Error('QQ 授权 Cookie 超过安全限制');
  }
  return header;
}

/** 安全解析 Set-Cookie，仅提取白名单字段并校验大小/字符边界（参考鲨鱼 Next qr_auth.rs） */
function extractWhitelistedCookies(res: HttpRes, existing: CookieJar, allowNames: Set<string>): CookieJar {
  const jar: CookieJar = { ...existing };
  const rawList = res.headers.getAll('set-cookie');
  if (rawList.length > MAX_COOKIE_COUNT) {
    throw new Error('QQ 响应返回了过多 Cookie');
  }
  for (const raw of rawList) {
    if (Buffer.byteLength(raw, 'utf8') > MAX_COOKIE_HEADER_BYTES) {
      throw new Error('QQ 响应 Cookie 超过 16 KiB');
    }
    if (/[\r\n\0]/.test(raw)) {
      throw new Error('QQ 响应 Cookie 包含不安全字符');
    }
    const first = raw.split(';', 1)[0] ?? '';
    const eq = first.indexOf('=');
    if (eq <= 0) continue;
    const name = first.slice(0, eq).trim();
    const val = first.slice(eq + 1).trim();
    if (!allowNames.has(name)) continue;
    if (val === '') delete jar[name];
    else jar[name] = val;
  }
  return jar;
}

function serializeCookieJar(jar: CookieJar, names?: string[]): string {
  const entries = names
    ? names.filter(k => jar[k] !== undefined).map(k => `${k}=${jar[k]}`)
    : Object.entries(jar).map(([k, v]) => `${k}=${v}`);
  const s = entries.join('; ');
  if (Buffer.byteLength(s, 'utf8') > MAX_COOKIE_HEADER_BYTES) {
    throw new Error('扫码授权 Cookie 请求头过大');
  }
  return s;
}

/** 严格解析 ptuiCB('code','sub','url','0','msg','nick')（参考鲨鱼 Next 边界检查） */
export function parsePtuiCB(raw: string): string[] {
  const text = raw.trim();
  if (!text) throw new Error('QQ 扫码状态回调为空');
  if (text.length > 16 * 1024) throw new Error('QQ 扫码状态回调过大');
  const start = text.indexOf('ptuiCB(');
  if (start === -1) throw new Error(`QQ 扫码状态回调格式无效（长度=${text.length}）`);
  const end = text.lastIndexOf(')');
  if (end <= start + 7) throw new Error('QQ 扫码状态回调不完整');
  const tail = text.slice(end + 1).replace(/[;\s]+$/g, '');
  if (tail.length > 0) throw new Error('QQ 扫码状态回调包含尾部数据');

  const inner = text.slice(start + 7, end);
  const args: string[] = [];
  let i = 0;
  while (i < inner.length) {
    while (i < inner.length && /\s/.test(inner[i])) i++;
    if (i >= inner.length) break;
    const quote = inner[i];
    if (quote !== "'" && quote !== '"') {
      throw new Error('QQ 扫码状态回调包含非字符串参数');
    }
    i++;
    let val = '';
    let closed = false;
    while (i < inner.length) {
      const ch = inner[i++];
      if (ch === '\\' && i < inner.length) {
        val += inner[i++];
      } else if (ch === quote) {
        closed = true;
        break;
      } else {
        val += ch;
      }
    }
    if (!closed) throw new Error('QQ 扫码状态回调包含未闭合字符串');
    if (val.length > 4096) throw new Error('QQ 扫码状态回调参数过大');
    args.push(val);
    if (args.length > 16) throw new Error('QQ 扫码状态回调参数过多');
    while (i < inner.length && /\s/.test(inner[i])) i++;
    if (i < inner.length) {
      if (inner[i] !== ',') throw new Error('QQ 扫码状态回调格式无效');
      i++;
    }
  }
  if (args.length < 5) throw new Error('QQ 扫码状态回调不完整');
  return args;
}

/** 从 auth://tauth.qq.com/... 或 https://... 的 query + fragment 中提取 OAuth 凭据 */
function extractOAuthFromCallbackUrl(rawUrl: string): { appid: string; openid: string; token: string } {
  const trimmed = rawUrl.trim();
  let parsed: URL;
  try {
    parsed = new URL(trimmed);
  } catch {
    throw new Error('QQ 授权凭据 URL 无效');
  }
  if (parsed.protocol !== 'https:' && parsed.protocol !== 'auth:') {
    throw new Error(`QQ 授权凭据 URL 使用了非预期协议: ${parsed.protocol}`);
  }

  // 合并 query 与 fragment 参数（参考鲨鱼 Next https://fragment.invalid/? 技巧）
  const params = new URLSearchParams(parsed.search);
  const fragRaw = parsed.hash.replace(/^#/, '');
  if (fragRaw) {
    const fragParams = new URLSearchParams(fragRaw.startsWith('?') ? fragRaw.slice(1) : fragRaw);
    fragParams.forEach((v, k) => { if (!params.has(k)) params.set(k, v); });
  }

  const pick = (keys: string[]) => {
    for (const k of keys) {
      const v = params.get(k);
      if (v && v.trim()) return v.trim();
    }
    return '';
  };

  const appid = pick(['client_id', 'appid']) || QQ_FARM_CLIENT_ID;
  const token = pick(['access_token', 'accessToken', 'token', 'oauth_token', 'auth_token']);
  const openid = pick(['openid', 'open_id', 'openId']);
  return { appid, openid, token };
}

/** 若回调未携带 openid，调用 graph.qq.com/oauth2.0/me 补查 */
async function lookupOpenIdByToken(accessToken: string): Promise<{ appid: string; openid: string }> {
  const url = `https://graph.qq.com/oauth2.0/me?access_token=${encodeURIComponent(accessToken)}`;
  const res = await httpReq(url, {
    method: 'GET',
    headers: {
      'User-Agent': UA,
      'Accept': '*/*',
      'Accept-Encoding': 'gzip, deflate, br',
      'Accept-Language': 'zh-CN,zh;q=0.9',
    },
    followRedirects: false,
    allowedHosts: ['graph.qq.com'],
    httpsOnly: true,
    timeoutMs: 15_000,
  });
  if (!res.ok) throw new Error(`QQ 授权身份查询失败 (HTTP ${res.status})`);
  const body = await res.text();
  const match = body.match(/\{[\s\S]*\}/);
  if (!match) throw new Error('QQ 授权身份查询返回了无效 JSON');
  const json = JSON.parse(match[0]) as Record<string, unknown>;
  const openid = String(json.openid ?? json.open_id ?? json.openId ?? '').trim();
  const appid = String(json.client_id ?? json.appid ?? QQ_FARM_CLIENT_ID).trim();
  if (!openid) throw new Error('QQ 授权身份查询缺少 openid');
  return { appid, openid };
}

export class SharkAuthExpiredError extends Error {
  readonly ecode = -10004;
  constructor(message = '账号授权已过期，请重新扫码授权') {
    super(message);
    this.name = 'SharkAuthExpiredError';
  }
}

/** 1:1 鲨鱼 Next (host_executor.rs / refresh_game_data)：仅当响应 JSON 的 ecode === -10004 时判定授权已过期 */
export function isSharkAuthExpired(data: unknown): boolean {
  if (!data || typeof data !== 'object' || Array.isArray(data)) return false;
  return (data as Record<string, unknown>).ecode === -10004;
}

export interface VerifiedFarmAccount {
  qq: string;
  uId: string;
  nickname: string;
  headsrc: string;
  raw?: unknown;
}

/** 拉取 QQ 头像并转为 data URL（最多重试 2 次，失败返回空字符串不阻塞登录） */
async function fetchAvatarDataUrl(qq: string): Promise<string> {
  if (!/^\d{5,15}$/.test(qq)) return '';
  const url = `https://qlogo3.store.qq.com/qzone/${qq}/${qq}/100`;
  for (let attempt = 0; attempt < 2; attempt++) {
    try {
      const res = await httpReq(url, {
        method: 'GET',
        headers: { 'User-Agent': UA, Accept: 'image/*,*/*;q=0.8' },
        followRedirects: true,
        allowedHosts: ['qlogo3.store.qq.com', '*.store.qq.com', '*.qq.com'],
        httpsOnly: true,
        timeoutMs: 8_000,
        maxBodyBytes: 512 * 1024,
      });
      if (res.ok && res.body.length > 0) {
        const ct = (res.headers.get('content-type') || 'image/jpeg').split(';')[0].trim();
        return `data:${ct};base64,${res.body.toString('base64')}`;
      }
    } catch { /* retry */ }
  }
  return '';
}

/** 1:1 鲨鱼 Next：调用 cgi_farm_index 验证凭据并反查真实 QQ 号、uId、昵称与头像 */
export async function verifyFarmAuth(auth: SharkAuthData, includeAvatar = true): Promise<VerifiedFarmAccount> {
  const cookie = buildAuthCookieHeader(auth);
  const sign = buildFarmSign('0');
  const body = new URLSearchParams({
    uinY: '',
    uIdx: '',
    farmTime: sign.farmTime,
    farmKey: sign.farmKey,
    farmKey2: sign.farmKey2,
  }).toString();

  const res = await httpReq('https://nc.qzone.qq.com/cgi-bin/cgi_farm_index?mod=user&act=run&wd=0', {
    method: 'POST',
    headers: {
      'User-Agent': UA,
      'Content-Type': 'application/x-www-form-urlencoded',
      'Accept': '*/*',
      'Accept-Encoding': 'gzip, deflate, br',
      'Accept-Language': 'zh-CN,zh;q=0.9',
      'Referer': 'https://nc.qzone.qq.com/',
      'Cookie': cookie,
    },
    body,
    followRedirects: false,
    allowedHosts: ['nc.qzone.qq.com'],
    httpsOnly: true,
    timeoutMs: 15_000,
  });

  if (!res.ok) {
    throw new Error(`查询授权账号QQ失败: HTTP ${res.status}`);
  }
  const text = await res.text();
  let json: Record<string, unknown>;
  try {
    json = JSON.parse(text) as Record<string, unknown>;
  } catch {
    throw new Error('QQ 农场账号查询返回了无效 JSON');
  }
  if (isSharkAuthExpired(json)) {
    const errText = typeof json.errorContent === 'string' && json.errorContent.trim()
      ? json.errorContent.trim()
      : '请重新登录';
    throw new SharkAuthExpiredError(`账号授权已过期: ${errText} (ecode=-10004)`);
  }
  const user = (json.user ?? json) as Record<string, unknown>;
  if (!user || typeof user !== 'object') {
    throw new Error('查询授权账号QQ失败: 响应缺少账号数据');
  }
  const errMsg = typeof json.errorContent === 'string'
    ? json.errorContent
    : typeof json.__errmsg__ === 'string'
      ? json.__errmsg__
      : '';
  const uinRaw = user.uinLogin ?? user.uin ?? '';
  const qq = String(uinRaw).replace(/\D+/g, '');
  if (!/^\d{5,15}$/.test(qq)) {
    throw new Error(errMsg ? `查询授权账号QQ失败: ${errMsg}` : '查询授权账号QQ失败: QQ号数据无效');
  }
  const uId = String(user.uId ?? qq);
  const nickname = String(user.nick ?? user.userName ?? qq);
  const headsrc = includeAvatar ? await fetchAvatarDataUrl(qq) : '';
  return { qq, uId, nickname, headsrc, raw: json };
}

/* ==================== 服务端不透明 QR 会话池（1:1 鲨鱼 Next） ==================== */

interface QrSessionState {
  sessionId: string;
  owner: QrOwner;
  cookies: CookieJar;
  qrsig: string;
  ptqrtoken: string;
  createdAt: number;
  expiresAt: number;
}

export interface QrOwner {
  userId: number;
  sessionKey: string;
}

function sameQrOwner(a: QrOwner, b: QrOwner) {
  return a.userId === b.userId && a.sessionKey === b.sessionKey;
}

export interface QrStartResponse {
  sessionId: string;
  qrImage: string;
  expiresAt: number;
  message: string;
}

export interface QrPollResponse {
  /** 1=成功, 0=等待/已扫待确认, -1=失效/失败（与鲨鱼 Next qrCodeState 语义一致） */
  qrCodeState: -1 | 0 | 1;
  state: 'waiting' | 'scanned' | 'expired' | 'success' | 'error';
  message: string;
  auth?: SharkAuthData;
  verified?: VerifiedFarmAccount;
}

const QR_TTL_MS = 3 * 60_000;
const QR_MAX_GLOBAL = 20;
const QR_MAX_PER_OWNER = 5;
const SESSION_ID_RE = /^[0-9a-f]{64}$/i;

export class QrAuthManager {
  private sessions = new Map<string, QrSessionState>();
  private starting = new Set<QrOwner>();

  private sweepExpired(): void {
    const now = Date.now();
    for (const [id, s] of this.sessions) {
      if (s.expiresAt <= now) this.sessions.delete(id);
    }
  }

  /** Step 1 + Step 2：xlogin 初始化 + ptqrshow 拉取二维码 PNG */
  async start(owner: QrOwner, randomValue?: string, active = () => true): Promise<QrStartResponse> {
    this.sweepExpired();
    if (this.sessions.size + this.starting.size >= QR_MAX_GLOBAL) {
      throw new Error('当前扫码授权会话过多，请稍后重试');
    }
    let ownerCount = 0;
    for (const s of this.sessions.values()) {
      if (s.owner.userId === owner.userId) ownerCount++;
    }
    for (const pending of this.starting) if (pending.userId === owner.userId) ownerCount++;
    if (ownerCount >= QR_MAX_PER_OWNER) {
      throw new Error('当前用户的扫码授权会话过多，请关闭多余扫码窗口后重试');
    }

    const ticket = { ...owner };
    this.starting.add(ticket);
    try {
      return await this.requestQr(ticket, randomValue, active);
    } finally {
      this.starting.delete(ticket);
    }
  }

  private async requestQr(owner: QrOwner, randomValue: string | undefined, active: () => boolean): Promise<QrStartResponse> {
    const randT = randomValue && /^[A-Za-z0-9._-]{1,128}$/.test(randomValue)
      ? randomValue
      : String(Math.random());

    // Step 1: xlogin 获取初始会话 Cookie（1:1 参数）
    const xloginUrl = new URL('https://xui.ptlogin2.qq.com/cgi-bin/xlogin');
    const xParams: Array<[string, string]> = [
      ['pt_enable_pwd', '1'],
      ['appid', QQ_APPID_PTLOGIN],
      ['pt_3rd_aid', QQ_FARM_CLIENT_ID],
      ['daid', QQ_DAID],
      ['pt_skey_valid', '1'],
      ['style', '35'],
      ['force_qr', '1'],
      ['autorefresh', '1'],
      ['s_url', 'http://connect.qq.com'],
      ['refer_cgi', 'm_authorize'],
      ['ucheck', '1'],
      ['fall_to_wv', '1'],
      ['redirect_uri', 'auth://tauth.qq.com/'],
      ['client_id', QQ_FARM_CLIENT_ID],
      ['pf', 'openmobile_android'],
      ['response_type', 'token'],
      ['scope', 'add_share'],
      ['qr_login', '1'],
      ['loginty', '6'],
    ];
    for (const [k, v] of xParams) xloginUrl.searchParams.append(k, v);

    const xRes = await httpReq(xloginUrl.toString(), {
      method: 'GET',
      headers: {
        'User-Agent': UA,
        'Accept': '*/*',
        'Accept-Encoding': 'gzip, deflate, br',
        'Accept-Language': 'zh-CN,zh;q=0.9',
      },
      followRedirects: false,
      allowedHosts: ['xui.ptlogin2.qq.com'],
      httpsOnly: true,
      timeoutMs: 15_000,
    });
    if (!xRes.ok) throw new Error(`QQ 登录会话初始化失败 (HTTP ${xRes.status})`);

    let cookies = extractWhitelistedCookies(xRes, {}, ALLOWED_QR_COOKIE_NAMES);

    // Step 2: ptqrshow 下载二维码 PNG（1:1 参数）
    const qrUrl = new URL('https://ssl.ptlogin2.qq.com/ptqrshow');
    const qParams: Array<[string, string]> = [
      ['s', '8'],
      ['e', '0'],
      ['appid', QQ_APPID_PTLOGIN],
      ['type', '0'],
      ['t', randT],
      ['u1', 'http://connect.qq.com'],
      ['daid', QQ_DAID],
      ['pt_3rd_aid', QQ_FARM_CLIENT_ID],
    ];
    for (const [k, v] of qParams) qrUrl.searchParams.append(k, v);

    const qrReqHeaders: Record<string, string> = {
      'User-Agent': UA,
      'Accept': '*/*',
      'Accept-Encoding': 'gzip, deflate, br',
      'Accept-Language': 'zh-CN,zh;q=0.9',
      'Referer': 'https://xui.ptlogin2.qq.com/',
    };
    const initCk = serializeCookieJar(cookies, ['pt_local_token', 'pt_login_sig', 'uikey', 'pt_clientip', 'pt_serverip', '__aegis_uid']);
    if (initCk) qrReqHeaders['Cookie'] = initCk;

    const qrRes = await httpReq(qrUrl.toString(), {
      method: 'GET',
      headers: qrReqHeaders,
      followRedirects: false,
      allowedHosts: ['ssl.ptlogin2.qq.com'],
      httpsOnly: true,
      timeoutMs: 15_000,
      maxBodyBytes: 512 * 1024,
    });
    if (!qrRes.ok) throw new Error(`QQ 二维码获取失败 (HTTP ${qrRes.status})`);
    if (qrRes.body.length < 8 || !qrRes.body.subarray(0, 8).equals(PNG_MAGIC)) {
      throw new Error('QQ 二维码接口未返回 PNG 图片');
    }

    cookies = extractWhitelistedCookies(qrRes, cookies, ALLOWED_QR_COOKIE_NAMES);
    const qrsig = cookies['qrsig'];
    if (!qrsig) throw new Error('QQ 授权响应未包含 qrsig');

    if (!active()) throw new Error('网站会话已结束。');
    const sessionId = randomBytes(32).toString('hex');
    const now = Date.now();
    const state: QrSessionState = {
      sessionId,
      owner,
      cookies,
      qrsig,
      ptqrtoken: hash33(qrsig),
      createdAt: now,
      expiresAt: now + QR_TTL_MS,
    };
    this.sessions.set(sessionId, state);

    return {
      sessionId,
      qrImage: `data:image/png;base64,${qrRes.body.toString('base64')}`,
      expiresAt: state.expiresAt,
      message: '请使用手机QQ扫描下方二维码',
    };
  }

  /** Step 3 + 4 + 5 + 6：轮询 ptqrlogin → 解析 OAuth 三元组 → cgi_farm_index 验证反查 QQ */
  async poll(sessionId: string, owner: QrOwner): Promise<QrPollResponse> {
    this.sweepExpired();
    if (!SESSION_ID_RE.test(sessionId)) {
      return { qrCodeState: -1, state: 'expired', message: '扫码授权 sessionId 无效' };
    }
    const sess = this.sessions.get(sessionId);
    if (!sess || !sameQrOwner(sess.owner, owner)) {
      return { qrCodeState: -1, state: 'expired', message: '二维码授权会话不存在或已过期' };
    }

    const now = Date.now();
    const tid = String(Math.floor(now / 1000));
    const openLoginData =
      `which=&refer_cgi=m_authorize&response_type=token&client_id=${QQ_FARM_CLIENT_ID}` +
      `&state=&display=&openapi=1011&switch=0&src=1&sdkv=&sdkp=&tid=${tid}` +
      `&pf=openmobile_android&need_pay=0&browser=0&browser_error=&serial=&token_key=` +
      `&redirect_uri=auth%3A%2F%2Ftauth.qq.com%2F&sign=&time=&status_version=&status_os=` +
      `&status_machine=&page_type=1&has_auth=1&update_auth=0&auth_time=${now}` +
      `&loginfrom=&h5sig=&loginty=6&`;

    const pollUrl = new URL('https://ssl.ptlogin2.qq.com/ptqrlogin');
    const pParams: Array<[string, string]> = [
      ['u1', 'http://connect.qq.com'],
      ['from_ui', '1'],
      ['type', '1'],
      ['ptlang', '2052'],
      ['ptqrtoken', sess.ptqrtoken],
      ['daid', QQ_DAID],
      ['aid', QQ_APPID_PTLOGIN],
      ['pt_3rd_aid', QQ_FARM_CLIENT_ID],
      ['pt_openlogin_data', openLoginData],
      ['device', '2'],
      ['ptopt', '1'],
      ['pt_uistyle', '35'],
      ['jsver', 'v1.46.0'],
      ['aegis_uid', QQ_AEGIS_UID],
      ['r', String(Math.random())],
    ];
    for (const [k, v] of pParams) pollUrl.searchParams.append(k, v);

    const cookieHeader = serializeCookieJar(sess.cookies);
    const res = await httpReq(pollUrl.toString(), {
      method: 'GET',
      headers: {
        'User-Agent': UA,
        'Accept': '*/*',
        'Accept-Encoding': 'gzip, deflate, br',
        'Accept-Language': 'zh-CN,zh;q=0.9',
        'Referer': 'https://xui.ptlogin2.qq.com/',
        'Cookie': cookieHeader,
      },
      followRedirects: false,
      allowedHosts: ['ssl.ptlogin2.qq.com'],
      httpsOnly: true,
      timeoutMs: 15_000,
    });

    if (res.status >= 300 && res.status < 400) {
      return { qrCodeState: -1, state: 'error', message: `QQ 状态响应返回了不允许的跳转 (HTTP ${res.status})` };
    }
    if (!res.ok) {
      return { qrCodeState: 0, state: 'waiting', message: `检查扫码状态暂不可用 (HTTP ${res.status})，稍后自动重试` };
    }

    const args = parsePtuiCB(await res.text());
    const code = args[0] ?? '';
    const callbackUrl = args[2] ?? '';
    const reason = args[4] ?? '';

    if (code === '66') {
      return { qrCodeState: 0, state: 'waiting', message: '请使用手机QQ扫描下方二维码' };
    }
    if (code === '67') {
      return { qrCodeState: 0, state: 'scanned', message: '已扫码，请在手机QQ上确认授权' };
    }
    if (code === '65' || code === '68') {
      this.sessions.delete(sessionId);
      return { qrCodeState: -1, state: 'expired', message: reason || '二维码已失效，请重新获取' };
    }
    if (code !== '0') {
      this.sessions.delete(sessionId);
      return { qrCodeState: -1, state: 'expired', message: reason || `QQ二维码授权失败（状态码 ${code}）` };
    }

    // code === '0': 扫码已确认，提取并校验 OAuth 三元组
    if (!callbackUrl) {
      this.sessions.delete(sessionId);
      return { qrCodeState: -1, state: 'error', message: 'QQ 扫码成功响应缺少授权凭据' };
    }

    let finalUrl = callbackUrl;
    let extracted = extractOAuthFromCallbackUrl(finalUrl);

    // 若 ptuiCB 返回的是 https://*.qq.com/check_sig 中转跳转，安全跟进到最终 auth:// 或含 token 的 URL
    if (!extracted.token && finalUrl.startsWith('https://')) {
      let cur = finalUrl;
      const tmpCookies = extractWhitelistedCookies(res, sess.cookies, new Set([
        ...ALLOWED_QR_COOKIE_NAMES, 'pt_skey', 'skey', 'p_skey', 'uin', 'p_uin', 'pt4_token', 'pt2gguin',
      ]));
      for (let hop = 0; hop < 5; hop++) {
        const hopRes = await httpReq(cur, {
          method: 'GET',
          headers: {
            'User-Agent': UA,
            'Accept': '*/*',
            'Referer': 'https://xui.ptlogin2.qq.com/',
            'Cookie': serializeCookieJar(tmpCookies),
          },
          followRedirects: false,
          allowedHosts: ALLOWED_QQ_HOSTS,
          httpsOnly: true,
          timeoutMs: 15_000,
        });
        const loc = hopRes.headers.get('location');
        if (!loc) break;
        finalUrl = loc.startsWith('auth://') ? loc : new URL(loc, cur).toString();
        extracted = extractOAuthFromCallbackUrl(finalUrl);
        if (extracted.token || finalUrl.startsWith('auth://')) break;
        cur = finalUrl;
      }
    }

    if (!extracted.token) {
      return { qrCodeState: -1, state: 'error', message: 'QQ 授权响应缺少 access_token' };
    }

    let { appid, openid, token } = extracted;
    if (!openid) {
      const me = await lookupOpenIdByToken(token);
      openid = me.openid;
      if (!appid) appid = me.appid;
    }

    const auth = validateAuthData({ appid: appid || QQ_FARM_CLIENT_ID, openid, token });
    const verified = await verifyFarmAuth(auth, true);

    return {
      qrCodeState: 1,
      state: 'success',
      message: '扫码授权成功',
      auth,
      verified,
    };
  }

  cancel(sessionId: string, owner: QrOwner): boolean {
    this.sweepExpired();
    if (!SESSION_ID_RE.test(sessionId)) return false;
    const sess = this.sessions.get(sessionId);
    if (!sess || !sameQrOwner(sess.owner, owner)) return false;
    return this.sessions.delete(sessionId);
  }

  revokeSession(sessionKey: string): void {
    for (const [id, entry] of this.sessions) if (entry.owner.sessionKey === sessionKey) this.sessions.delete(id);
  }

  revokeUser(userId: number): void {
    for (const [id, entry] of this.sessions) if (entry.owner.userId === userId) this.sessions.delete(id);
  }
}

/* ==================== 单账号隔离会话（QqSession） ==================== */

export interface LoginResult {
  ok: boolean;
  qq: string;
  nickname: string;
  message: string;
  needCaptcha?: boolean;
}

export class QqSession {
  /** 账号隔离的最小 OAuth 凭据（与鲨鱼 Next authdata.txt 1:1 对应） */
  auth: SharkAuthData | null = null;
  /** 兼容旧版未迁移的 legacy cookie */
  legacyJar: CookieJar = {};
  qq = '';
  uId = '';
  nickname = '';
  headsrc = '';
  loggedIn = false;
  authExpired = false;
  /** 服务器时间偏移（ms）—— 对应"自动校验服务器时间" */
  serverTimeOffset = 0;
  private farmTimeOffset?: number;
  private ranchTimeOffset?: number;
  private ownerSuspended = false;

  get farmClientVersion(): string {
    return this.accountDataDir ? readAccountJson(this.accountDataDir, this.qq)?.version ?? '' : '';
  }

  get activityPlayerClient(): { platform: number; version: string } {
    const account = this.qq && this.accountDataDir ? readAccountJson(this.accountDataDir, this.qq) : null;
    // Older local files store the channel as text, including the placeholder "qq".
    const raw = account?.platform ?? '';
    const channel = /^-?\d+$/.test(raw) ? Number(raw) : NaN;
    const platform = Number.isInteger(channel) && channel >= -2147483648 && channel <= 2147483647 ? channel : 14;
    return { platform, version: account?.version ?? '' };
  }

  constructor(storedAuthOrJar: SharkAuthData | CookieJar | string | null = null, private readonly accountDataDir?: string) {
    if (storedAuthOrJar) this.loadStored(storedAuthOrJar);
  }

  /** 从 SQLite cookie 字段或 authdata.txt 内容加载凭据（自动兼容鲨鱼密文 / 明文 JSON / 旧 jar） */
  loadStored(stored: SharkAuthData | CookieJar | string): void {
    if (typeof stored === 'string') {
      const t = stored.trim();
      if (!t) return;
      try {
        this.auth = decryptSharkAuth(t);
        this.loggedIn = true;
        this.authExpired = false;
        return;
      } catch {
        try {
          const parsed = JSON.parse(t) as Record<string, unknown>;
          if (typeof parsed.appid === 'string' && typeof parsed.openid === 'string' && typeof parsed.token === 'string') {
            this.auth = validateAuthData(parsed);
            this.loggedIn = true;
            this.authExpired = false;
          } else if (parsed && typeof parsed === 'object') {
            const jar: CookieJar = {};
            for (const [k, v] of Object.entries(parsed)) {
              if (typeof v === 'string' && v) jar[k] = v;
            }
            this.legacyJar = jar;
            this.loggedIn = Object.keys(jar).length > 0;
          }
        } catch { /* ignore */ }
      }
      return;
    }

    if ('appid' in stored && 'openid' in stored && 'token' in stored) {
      this.auth = validateAuthData(stored);
      this.loggedIn = true;
      this.authExpired = false;
    } else {
      this.legacyJar = { ...(stored as CookieJar) };
      this.loggedIn = Object.keys(this.legacyJar).length > 0;
    }
  }

  /** 热更新本账号授权凭据（不影响其他账号与运行中状态） */
  applyAuth(auth: SharkAuthData, meta?: { qq?: string; uId?: string; nickname?: string; headsrc?: string }): void {
    this.auth = validateAuthData(auth);
    this.legacyJar = {};
    this.loggedIn = true;
    this.authExpired = false;
    if (meta?.qq) this.qq = meta.qq;
    if (meta?.uId) this.uId = meta.uId;
    if (meta?.nickname) this.nickname = meta.nickname;
    if (meta?.headsrc) this.headsrc = meta.headsrc;
  }

  /** 标记本账号授权失效并清空内存态 */
  markExpired(): void {
    this.loggedIn = false;
    this.authExpired = true;
  }

  /** 主动退出登录：清空本账号全部内存凭据 */
  clearAuth(): void {
    this.auth = null;
    this.legacyJar = {};
    this.loggedIn = false;
    this.authExpired = false;
  }

  suspendOwner(): void {
    this.ownerSuspended = true;
    this.clearAuth();
  }

  hasCredentials(): boolean {
    return this.auth !== null || Object.keys(this.legacyJar).length > 0;
  }

  authMode(): 'oauth' | 'legacy' | 'none' {
    if (this.auth) return 'oauth';
    if (Object.keys(this.legacyJar).length > 0) return 'legacy';
    return 'none';
  }

  /** 导出鲨鱼 Next 兼容密文（可直接写入 authdata.txt 与 DB） */
  exportEncryptedAuth(): string {
    if (this.auth) return encryptSharkAuth(this.auth);
    if (Object.keys(this.legacyJar).length > 0) return JSON.stringify(this.legacyJar);
    return '';
  }

  /** 仅为本账号显式拼装 Cookie 请求头（不读写全局态） */
  cookieHeader(): string {
    if (this.auth) return buildAuthCookieHeader(this.auth);
    return Object.entries(this.legacyJar).map(([k, v]) => `${k}=${v}`).join('; ');
  }

  /** 仅允许向 *.qq.com 白名单域名携带本账号 Cookie 发起请求 */
  async fetch(url: string, init: { method?: string; headers?: Record<string, string>; body?: string | Buffer; followRedirects?: boolean } = {}): Promise<HttpRes> {
    if (this.ownerSuspended) throw new Error('此 QQ 账号的属主已暂停。');
    const parsed = new URL(url);
    const headers: Record<string, string> = { ...(init.headers ?? {}) };
    if (!Object.keys(headers).some(k => k.toLowerCase() === 'user-agent')) {
      headers['User-Agent'] = UA;
    }
    const ck = this.cookieHeader();
    const hasCookieHeader = Object.keys(headers).some(k => k.toLowerCase() === 'cookie');
    if (ck && !hasCookieHeader) {
      if (!isAllowedHost(parsed.hostname, ALLOWED_QQ_HOSTS) || parsed.protocol !== 'https:') {
        throw new Error(`拒绝向非 QQ HTTPS 域名发送账号凭据: ${parsed.origin}`);
      }
      headers['Cookie'] = ck;
    }
    const result = await httpReq(url, {
      method: init.method ?? 'GET',
      headers,
      body: init.body,
      followRedirects: init.followRedirects ?? false,
      allowedHosts: ALLOWED_QQ_HOSTS,
      httpsOnly: true,
      timeoutMs: 20_000,
    });
    if (this.ownerSuspended) throw new Error('此 QQ 账号的属主已暂停。');
    return result;
  }

  now(): number { return Date.now() + this.serverTimeOffset; }

  farmNow(): number { return Date.now() + (this.farmTimeOffset ?? this.serverTimeOffset); }
  ranchNow(): number { return Date.now() + (this.ranchTimeOffset ?? this.serverTimeOffset); }

  /** 1:1 QQHelper (0x6ebda4 / 0x69a0c4)：按 CGI 回包 serverTime.time（秒）同步时钟偏移 */
  syncServerUnixSec(sec: number, domain?: 'farm' | 'ranch'): void {
    if (Number.isFinite(sec) && (domain === 'ranch' || sec > 1_000_000_000)) {
      this.serverTimeOffset = sec * 1000 - Date.now();
      if (domain === 'farm') this.farmTimeOffset = this.serverTimeOffset;
      if (domain === 'ranch') this.ranchTimeOffset = this.serverTimeOffset;
    }
  }

  /** 仅旧版 Cookie 模式计算 g_tk；OAuth 模式（鲨鱼 Next）不附加 g_tk */
  gtk(): string {
    const key = this.legacyJar.p_skey || this.legacyJar.skey || '';
    return key ? String(computeGtk(key)) : '';
  }

  /**
   * 1:1 鲨鱼 Next：调用农场接口刷新校验凭据
   * - 仅当响应 ecode === -10004 (SharkAuthExpiredError) 时判定授权过期并 markExpired()
   * - 网络波动/临时错误不误判过期，继续保留本地授权凭据
   */
  async verify(active = () => true, mutate = true): Promise<{ ok: boolean; expired: boolean; verified?: VerifiedFarmAccount; error?: string }> {
    const auth = this.auth;
    if (!auth || this.ownerSuspended || !active()) return { ok: false, expired: false, error: '未加载授权凭据' };
    const current = () => !this.ownerSuspended && this.auth === auth && active();
    try {
      const v = await verifyFarmAuth(auth, false);
      if (!current()) return { ok: false, expired: false, error: '授权已变更' };
      if (this.qq && v.qq !== this.qq) return { ok: false, expired: true, error: '授权与该 QQ 账号不匹配' };
      if (mutate) {
        this.qq = v.qq;
        this.uId = v.uId;
        if (v.nickname) this.nickname = v.nickname;
        this.loggedIn = true;
        this.authExpired = false;
      }
      return { ok: true, expired: false, verified: v };
    } catch (err) {
      if (err instanceof SharkAuthExpiredError && current()) {
        if (mutate) this.markExpired();
        return { ok: false, expired: true, error: err.message };
      }
      return { ok: false, expired: false, error: err instanceof Error ? err.message : String(err) };
    }
  }

  /** 服务器时间校对（取 QQ 页面 Date 头，不带凭据） */
  async syncServerTime(): Promise<void> {
    if (this.ownerSuspended) return;
    try {
      const res = await httpReq('https://nc.qzone.qq.com/', {
        method: 'HEAD',
        headers: { 'User-Agent': UA },
        followRedirects: false,
        allowedHosts: ALLOWED_QQ_HOSTS,
        httpsOnly: true,
        timeoutMs: 10_000,
      });
      const d = res.headers.get('date');
      if (d && !this.ownerSuspended) this.serverTimeOffset = new Date(d).getTime() - Date.now();
    } catch { /* 保留旧偏移 */ }
  }
}
