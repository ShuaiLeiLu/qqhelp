import { httpReq } from '../../httpx.js';
import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { DESKTOP_PUBLIC_HOSTS, DesktopPublicSite } from './desktopPublicHosts.js';
import { ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

function decodeKey(body: Buffer): string {
  let text: string;
  try {
    text = new TextDecoder('utf-8', { fatal: true }).decode(body);
  } catch {
    text = new TextDecoder('gb18030', { fatal: true }).decode(body);
  }
  // 0x61d6b4 uses 0x40ca88 to strip the leading and trailing bytes <= space.
  return text.replace(/^[\x00-\x20]+|[\x00-\x20]+$/g, '');
}

export class FarmWeeklyGiftKeys {
  private requestInFlight?: Promise<string | undefined>;

  constructor(private readonly request = httpReq, private readonly site = new DesktopPublicSite()) {}

  read(): Promise<string | undefined> {
    return this.requestInFlight ??= this.readFromMirrors().finally(() => { this.requestInFlight = undefined; });
  }

  private async readFromMirrors(): Promise<string | undefined> {
    // 0x754eb0 reads weekkey.txt from the selected host once per invocation.
    return this.site.read(async host => {
      let reply = await this.request(`http://${host}/xml/weekkey.txt`, {
        allowedHosts: [host], followRedirects: false, timeoutMs: 3_000, maxBodyBytes: 1024,
      });
      if (this.site.isSelected(host)) {
        for (let hops = 0; [301, 302, 500].includes(reply.status); hops++) {
          const location = reply.headers?.get('location');
          if (!location?.startsWith('https://') || location.includes('loginsucc.html?para=izone')) return '';
          const target = new URL(location);
          if (hops >= 6 || target.username || target.password || !DESKTOP_PUBLIC_HOSTS.some(h => h === target.hostname)) return;
          reply = await this.request(target.href, {
            allowedHosts: [target.hostname], httpsOnly: true, followRedirects: false, timeoutMs: 3_000, maxBodyBytes: 1024,
          });
        }
        const key = reply.status === 200 ? decodeKey(reply.body) : '';
        if (!key) await new Promise<void>(resolve => setTimeout(resolve, 500));
        return key;
      }
      const key = reply.status === 200 ? decodeKey(reply.body) : '';
      if (key && !/[\x00-\x1f\x7f<>]/.test(key)) return key;
    });
  }
}

interface WeeklyGiftContext {
  cgi: Pick<CgiClient, 'callNCOnce'>;
  readKey: () => Promise<string | undefined>;
  qq: string;
  active: () => boolean;
  check: (reply: CgiReply) => boolean;
  note: (action: string, detail?: string) => void;
}

/** 0x754eb0 downloads a public key before action 75. 0x42afa4 removes the empty place value. */
export async function runFarmWeeklyGift(context: WeeklyGiftContext): Promise<boolean> {
  if (!context.active()) return false;
  const key = await context.readKey();
  if (!context.active()) return false;
  if (key === undefined) return true;

  const reply = await context.cgi.callNCOnce('NCWeeklyGift', { uIdx: 0, uinY: context.qq, ...(key && { key }) });
  if (!context.check(reply)) return false;
  const data = reply.data as { ecode?: unknown; itemTip?: unknown } | null;
  if (reply.ok && data && ranchTextIsZero(data.ecode)) {
    const prize = ranchRosterName(data.itemTip);
    context.note(`领取每周口令:[${key}] 奖励：${prize}`);
  }
  return true;
}
