/**
 * QQ 会话 —— 对应原软件 TLogin 三通道：
 *   普通登录  ssl.ptlogin2.qq.com/login?u=&verifycode=&pt_vcode_v1=&pt_verifysession_v1=&p=
 *   扫码登录  ssl.ptlogin2.qq.com/ptqrlogin?u1=&ptqrtoken=&…
 *   快速登录  SpeedLoginList（授权后账号免扫码）
 * cookie/pt4token/gtk 持久化到 accounts.cookie。
 */
import { httpReq, type HttpRes } from '../httpx.js';

export interface CookieJar { [name: string]: string; }

export function parseSetCookie(headers: Headers | { get(name: string): string | null }, existing: CookieJar): CookieJar {
  const jar = { ...existing };
  const raw = (headers as Headers).get?.('set-cookie') ?? (headers as { get(n: string): string | null }).get('set-cookie');
  const parts = Array.isArray(raw) ? raw : raw ? [raw] : [];
  for (const p of parts) {
    const first = p.split(';')[0];
    const eq = first.indexOf('=');
    if (eq > 0) jar[first.slice(0, eq).trim()] = first.slice(eq + 1).trim();
  }
  return jar;
}

export function cookieHeader(jar: CookieJar): string {
  return Object.entries(jar).map(([k, v]) => `${k}=${v}`).join('; ');
}

/** 从 cookie 串提取 gtk（qzone 签名用） */
export function gtkOf(jar: CookieJar): string {
  const gtk = jar['pt2guard'] ?? jar['gtk'] ?? '';
  return gtk;
}

export interface LoginResult {
  ok: boolean;
  qq: string;
  nickname: string;
  cookie: CookieJar;
  message: string;   // 对应原文案：登录超时/帐号或密码不正确/被腾讯限制登录…
  needCaptcha?: boolean;
}

const PTLOGIN = 'https://ssl.ptlogin2.qq.com';
const UA = 'Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/76.0.3809.87 Safari/537.36';

export class QqSession {
  jar: CookieJar = {};
  qq = '';
  nickname = '';
  loggedIn = false;
  /** 服务器时间偏移（ms）—— 对应"自动校验服务器时间" */
  serverTimeOffset = 0;

  constructor(jar: CookieJar = {}) { this.jar = jar; }

  async fetch(url: string, init: RequestInit = {}): Promise<HttpRes> {
    const headers: Record<string, string> = {};
    const h = init.headers;
    if (h) {
      if (h instanceof Headers) h.forEach((v, k) => { headers[k] = v; });
      else if (Array.isArray(h)) for (const [k, v] of h) headers[k] = v;
      else Object.assign(headers, h as Record<string, string>);
    }
    if (!headers['user-agent']) headers['user-agent'] = UA;
    const ck = cookieHeader(this.jar);
    if (ck && !headers['cookie']) headers['cookie'] = ck;
    const res = await httpReq(url, (init.method as string) ?? 'GET', headers);
    this.jar = parseSetCookie(res.headers, this.jar);
    return res;
  }

  now(): number { return Date.now() + this.serverTimeOffset; }

  /** 密码+验证码登录（ptlogin2） */
  async loginPassword(qq: string, password: string, verifycode = '', ptVcodeV1 = 0, ptVerifySessionV1 = ''): Promise<LoginResult> {
    const u = `${PTLOGIN}/login?u=${encodeURIComponent(qq)}&verifycode=${encodeURIComponent(verifycode)}` +
      `&pt_vcode_v1=${ptVcodeV1}&pt_verifysession_v1=${encodeURIComponent(ptVerifySessionV1)}` +
      `&p=${encodeURIComponent(password)}` +
      `&pt_aid=549000912&u1=https%3A%2F%2Fqzs.qzone.qq.com%2Fqzone%2Fv5%2Floginsucc.html%3Fpara%3Dizone&ptopt=1`;
    const res = await this.fetch(u, { headers: { referer: 'https://xui.ptlogin2.qq.com/' } });
    const body = await res.text();
    // ptlogin2 返回 js：ptui_callback(...) / moveLoginIframe...
    if (/login_success|sptf\(|login_succ/i.test(body) || /ui=1/.test(body)) {
      this.loggedIn = true; this.qq = qq;
      return { ok: true, qq, nickname: this.nickname, cookie: this.jar, message: '登录成功' };
    }
    if (/verifycode|captcha|验证码/i.test(body)) {
      return { ok: false, qq, nickname: '', cookie: this.jar, message: '需要验证码', needCaptcha: true };
    }
    if (/帐号或密码不正确/i.test(body)) {
      return { ok: false, qq, nickname: '', cookie: this.jar, message: '帐号或密码不正确' };
    }
    return { ok: false, qq, nickname: '', cookie: this.jar, message: '登录超时，请重新登录' };
  }

  /** 扫码登录：取 QR token，轮询 ptqrlogin */
  async qrStart(): Promise<{ qrImage: string; ptqrtoken: string }> {
    const res = await this.fetch(`${PTLOGIN}/ptqrshow?appid=549000912&e=0&l=0&M=2&v=4&t=0.1&d=3&s=3&daid=5&pt_3rd_aid=0`, {
      headers: { referer: 'https://xui.ptlogin2.qq.com/' },
    });
    const buf = new Uint8Array(await res.arrayBuffer());
    const b64 = Buffer.from(buf).toString('base64');
    return { qrImage: `data:image/png;base64,${b64}`, ptqrtoken: String((res.headers.get('ptqrtoken') ?? '')) };
  }

  async qrPoll(ptqrtoken: string): Promise<LoginResult> {
    const res = await this.fetch(`${PTLOGIN}/ptqrlogin?u1=https%3A%2F%2Fqzs.qzone.qq.com%2Fqzone%2Fv5%2Floginsucc.html%3Fpara%3Dizone&ptqrtoken=${encodeURIComponent(ptqrtoken)}&ptredirect=0&h=1&t=1&g=1&from_ui=1&ptlang=2052&action=0-2-${Date.now()}`, {
      headers: { referer: 'https://xui.ptlogin2.qq.com/' },
    });
    const body = await res.text();
    if (/ptqrconfirm|login_success|ui=1/i.test(body)) {
      this.loggedIn = true;
      return { ok: true, qq: this.qq, nickname: this.nickname, cookie: this.jar, message: '扫码登录成功' };
    }
    return { ok: false, qq: this.qq, nickname: this.nickname, cookie: this.jar, message: '等待扫码…' };
  }

  /** 服务器时间校对（取 QQ 页面 Date 头） */
  async syncServerTime(): Promise<void> {
    try {
      const res = await this.fetch('https://qzone.qq.com/', { method: 'HEAD' });
      const d = res.headers.get('date');
      if (d) this.serverTimeOffset = new Date(d).getTime() - Date.now();
    } catch { /* 保留旧偏移 */ }
  }
}