/**
 * node:http 封装（跟随重定向）—— undici 在本宿主有残留代理/redirect 差异，统一走 http 模块。
 */
import { request as httpRequest, Agent as HttpAgent } from 'node:http';
import { request as httpsRequest, Agent as HttpsAgent } from 'node:https';

/** 自带 Agent —— 绕开 globalAgent 在模块初始化时吃掉的宿主代理 env */
const HTTP_AGENT = new HttpAgent({ keepAlive: true, maxSockets: 8 });
const HTTPS_AGENT = new HttpsAgent({ keepAlive: true, maxSockets: 8 });

export interface HttpRes {
  status: number;
  headerList: Array<[string, string]>;
  body: Buffer;
  ok: boolean;
  headers: { get(n: string): string | null };
  text(): Promise<string>;
  arrayBuffer(): Promise<Uint8Array>;
}

class Res implements HttpRes {
  constructor(public status: number, public headerList: Array<[string, string]>, public body: Buffer) {}
  get ok(): boolean { return this.status >= 200 && this.status < 300; }
  headers = {
    get: (n: string): string | null => {
      const hit = this.headerList.find(([k]) => k.toLowerCase() === n.toLowerCase());
      return hit ? hit[1] : null;
    },
  };
  async text(): Promise<string> { return this.body.toString('utf-8'); }
  async arrayBuffer(): Promise<Uint8Array> { return new Uint8Array(this.body); }
}

const REDIRECTS = new Set([301, 302, 303, 307, 308]);

function once(url: string, method: string, headers: Record<string, string>, ms: number): Promise<HttpRes> {
  return new Promise((resolve, reject) => {
    const send = url.startsWith('https:') ? httpsRequest : httpRequest;
    const req = send(url, { method, headers, agent: url.startsWith('https:') ? HTTPS_AGENT : HTTP_AGENT }, (res) => {
      const chunks: Buffer[] = [];
      res.on('data', (c: Buffer) => chunks.push(c));
      res.on('end', () => resolve(new Res(
        res.statusCode ?? 0,
        Object.entries(res.headers).flatMap(([k, v]) =>
          Array.isArray(v) ? v.map(x => [k, x] as [string, string]) : [[k, v] as [string, string]]),
        Buffer.concat(chunks),
      )));
    });
    req.setTimeout(ms, () => { req.destroy(new Error('timeout')); });
    req.on('timeout', () => { req.destroy(new Error('timeout')); });
    req.on('error', reject);
  });
}

/** GET/POST + 跟随重定向（303→GET；其余保持方法） */
export async function httpReq(url: string, method = 'GET', headers: Record<string, string> = {}, ms = 20000): Promise<HttpRes> {
  let cur = url;
  let m = method;
  for (let i = 0; i < 6; i++) {
    const res = await once(cur, m, headers, ms);
    if (REDIRECTS.has(res.status)) {
      const loc = res.headers.get('location');
      if (!loc) return res;
      cur = new URL(loc, cur).toString();
      if (res.status === 303) m = 'GET';
      continue;
    }
    return res;
  }
  throw new Error('too many redirects');
}

export function httpGetText(url: string, ms = 20000): Promise<string> {
  return httpReq(url, 'GET', {}, ms).then(r => r.text());
}

export function httpGetBuffer(url: string, ms = 20000): Promise<Buffer> {
  return httpReq(url, 'GET', {}, ms).then(r => r.body);
}