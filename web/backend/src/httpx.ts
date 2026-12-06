/**
 * node:http/https 封装 —— 绕开宿主残留代理，支持：
 *   - POST body 写入与 req.end()
 *   - 多条 Set-Cookie 完整收集（headers.getAll）
 *   - gzip / deflate / br 自动解压
 *   - 可控重定向（followRedirects: false，登录轮询/回调防越权跳转）
 *   - 主机白名单 + HTTPS 校验 + 响应体大小上限（参考鲨鱼 Next host_network.rs）
 */
import { request as httpRequest, Agent as HttpAgent } from 'node:http';
import { request as httpsRequest, Agent as HttpsAgent } from 'node:https';
import { brotliDecompressSync, gunzipSync, inflateSync } from 'node:zlib';

/** 自带 Agent —— 绕开 globalAgent 在模块初始化时吃掉的宿主代理 env */
const HTTP_AGENT = new HttpAgent({ keepAlive: true, maxSockets: 16 });
const HTTPS_AGENT = new HttpsAgent({ keepAlive: true, maxSockets: 16 });

const DEFAULT_MAX_BODY_BYTES = 4 * 1024 * 1024; // 4 MiB

export interface HttpReqOptions {
  method?: string;
  headers?: Record<string, string>;
  body?: string | Buffer;
  timeoutMs?: number;
  followRedirects?: boolean;
  maxRedirects?: number;
  maxBodyBytes?: number;
  allowedHosts?: string[];
  httpsOnly?: boolean;
}

export interface HttpRes {
  status: number;
  headerList: Array<[string, string]>;
  body: Buffer;
  ok: boolean;
  headers: {
    get(n: string): string | null;
    getAll(n: string): string[];
  };
  text(): Promise<string>;
  arrayBuffer(): Promise<Uint8Array>;
}

class Res implements HttpRes {
  constructor(public status: number, public headerList: Array<[string, string]>, public body: Buffer) {}
  get ok(): boolean { return this.status >= 200 && this.status < 300; }
  headers = {
    get: (n: string): string | null => {
      const target = n.toLowerCase();
      const hit = this.headerList.find(([k]) => k.toLowerCase() === target);
      return hit ? hit[1] : null;
    },
    getAll: (n: string): string[] => {
      const target = n.toLowerCase();
      return this.headerList.filter(([k]) => k.toLowerCase() === target).map(([, v]) => v);
    },
  };
  async text(): Promise<string> { return this.body.toString('utf-8'); }
  async arrayBuffer(): Promise<Uint8Array> { return new Uint8Array(this.body); }
}

const REDIRECTS = new Set([301, 302, 303, 307, 308]);

export function isAllowedHost(hostname: string, allowList: string[]): boolean {
  const host = hostname.toLowerCase();
  return allowList.some((rule) => {
    const r = rule.toLowerCase();
    if (r.startsWith('*.')) {
      const suffix = r.slice(1); // '.qq.com'
      const bare = r.slice(2);   // 'qq.com'
      return host === bare || host.endsWith(suffix);
    }
    return host === r;
  });
}

function validateUrl(rawUrl: string, opts: HttpReqOptions): URL {
  const u = new URL(rawUrl);
  if (opts.httpsOnly && u.protocol !== 'https:') {
    throw new Error(`不允许非 HTTPS 请求: ${u.protocol}//${u.hostname}`);
  }
  if (u.protocol !== 'https:' && u.protocol !== 'http:') {
    throw new Error(`不支持的协议: ${u.protocol}`);
  }
  if (opts.allowedHosts && opts.allowedHosts.length > 0 && !isAllowedHost(u.hostname, opts.allowedHosts)) {
    throw new Error(`目标主机不在允许列表中: ${u.hostname}`);
  }
  return u;
}

function decodeBody(raw: Buffer, encoding: string | null): Buffer {
  if (!encoding || raw.length === 0) return raw;
  const enc = encoding.toLowerCase().trim();
  try {
    if (enc === 'gzip' || enc === 'x-gzip') return gunzipSync(raw);
    if (enc === 'deflate') return inflateSync(raw);
    if (enc === 'br') return brotliDecompressSync(raw);
  } catch {
    return raw;
  }
  return raw;
}

function once(url: URL, opts: HttpReqOptions): Promise<HttpRes> {
  const method = (opts.method ?? 'GET').toUpperCase();
  const ms = opts.timeoutMs ?? 20_000;
  const maxBytes = opts.maxBodyBytes ?? DEFAULT_MAX_BODY_BYTES;
  const headers: Record<string, string> = { ...(opts.headers ?? {}) };
  const bodyBuf = opts.body == null ? null : Buffer.isBuffer(opts.body) ? opts.body : Buffer.from(opts.body, 'utf-8');
  if (bodyBuf && !Object.keys(headers).some(k => k.toLowerCase() === 'content-length')) {
    headers['Content-Length'] = String(bodyBuf.byteLength);
  }

  return new Promise((resolve, reject) => {
    const isHttps = url.protocol === 'https:';
    const send = isHttps ? httpsRequest : httpRequest;
    const req = send(url, {
      method,
      headers,
      agent: isHttps ? HTTPS_AGENT : HTTP_AGENT,
      rejectUnauthorized: true,
    }, (res) => {
      const chunks: Buffer[] = [];
      let total = 0;
      let aborted = false;
      res.on('data', (c: Buffer) => {
        total += c.byteLength;
        if (total > maxBytes) {
          aborted = true;
          req.destroy(new Error(`响应体超过上限 (${maxBytes} bytes)`));
          return;
        }
        chunks.push(c);
      });
      res.on('end', () => {
        if (aborted) return;
        const headerList: Array<[string, string]> = Object.entries(res.headers).flatMap(([k, v]) => {
          if (v === undefined) return [];
          return Array.isArray(v) ? v.map(x => [k, x] as [string, string]) : [[k, v] as [string, string]];
        });
        const encHeader = typeof res.headers['content-encoding'] === 'string' ? res.headers['content-encoding'] : null;
        const rawBuf = Buffer.concat(chunks);
        const body = decodeBody(rawBuf, encHeader);
        resolve(new Res(res.statusCode ?? 0, headerList, body));
      });
      res.on('error', reject);
    });
    req.setTimeout(ms, () => { req.destroy(new Error('请求超时')); });
    req.on('error', reject);
    if (bodyBuf) req.write(bodyBuf);
    req.end();
  });
}

/** 发起 HTTP(S) 请求；兼容旧签名 httpReq(url, method, headers, ms) 与新选项对象 */
export async function httpReq(
  url: string,
  methodOrOpts: string | HttpReqOptions = 'GET',
  headers: Record<string, string> = {},
  ms = 20_000,
): Promise<HttpRes> {
  const opts: HttpReqOptions = typeof methodOrOpts === 'string'
    ? { method: methodOrOpts, headers, timeoutMs: ms, followRedirects: true }
    : methodOrOpts;

  const follow = opts.followRedirects ?? true;
  const maxRedir = opts.maxRedirects ?? 6;
  let curUrl = validateUrl(url, opts);
  let curOpts: HttpReqOptions = { ...opts };

  for (let i = 0; i <= maxRedir; i++) {
    const res = await once(curUrl, curOpts);
    if (follow && REDIRECTS.has(res.status)) {
      const loc = res.headers.get('location');
      if (!loc) return res;
      const nextUrl = validateUrl(new URL(loc, curUrl).toString(), curOpts);
      // 跨主机重定向时剥离 Cookie，避免凭据外泄
      if (nextUrl.hostname.toLowerCase() !== curUrl.hostname.toLowerCase() && curOpts.headers) {
        const cleaned: Record<string, string> = {};
        for (const [k, v] of Object.entries(curOpts.headers)) {
          if (k.toLowerCase() !== 'cookie') cleaned[k] = v;
        }
        curOpts = { ...curOpts, headers: cleaned };
      }
      if (res.status === 303) {
        curOpts = { ...curOpts, method: 'GET', body: undefined };
      }
      curUrl = nextUrl;
      continue;
    }
    return res;
  }
  throw new Error('重定向次数过多');
}

export function httpGetText(url: string, ms = 20_000): Promise<string> {
  return httpReq(url, { method: 'GET', timeoutMs: ms }).then(r => r.text());
}

export function httpGetBuffer(url: string, ms = 20_000): Promise<Buffer> {
  return httpReq(url, { method: 'GET', timeoutMs: ms }).then(r => r.body);
}
