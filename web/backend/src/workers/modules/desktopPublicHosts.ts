import { readFileSync, statSync } from 'node:fs';
import { execFile } from 'node:child_process';
import { promisify } from 'node:util';
import { join } from 'node:path';
import { loadOptions, saveOptions } from '../../db.js';

// The two primary/backup pairs in the executable tables at 0x787570 and 0x78734c.
export const DESKTOP_PUBLIC_HOSTS = [
  'ad.qqfarmer.com.cn',
  'bakad.qqfarmer.com.cn',
  'ad.qqssq.com',
  'bakad.qqssq.com',
] as const;

export type DesktopPublicHost = typeof DESKTOP_PUBLIC_HOSTS[number];

type SiteProbe = (host: DesktopPublicHost) => Promise<number>;
const run = promisify(execFile);
const failedProbe = 0x7fffffff;
const pingCommand = [
  "$ErrorActionPreference = 'Stop'",
  '$address = [Net.Dns]::GetHostAddresses($env:QQHELPER_PROBE_HOST) | Where-Object AddressFamily -eq InterNetwork | Select-Object -First 1',
  'if (!$address) { exit 1 }',
  '$ping = New-Object Net.NetworkInformation.Ping',
  'try { $reply = $ping.Send($address, 1000, [byte[]]@(35), (New-Object Net.NetworkInformation.PingOptions(255, $false)))',
  "if ($reply.Status -eq 'Success') { $reply.RoundtripTime } else { exit 1 } } finally { $ping.Dispose() }",
].join('\n');

async function windowsSiteProbe(host: DesktopPublicHost): Promise<number> {
  const { stdout } = await run('powershell.exe', ['-NoProfile', '-NonInteractive', '-Command', pingCommand], {
    windowsHide: true, timeout: 5000, env: { ...process.env, QQHELPER_PROBE_HOST: host },
  });
  return /^\d+$/.test(stdout.trim()) ? Number(stdout.trim()) : failedProbe;
}

export function savedPublicHost(root?: string, now = new Date()): DesktopPublicHost | undefined {
  if (!root) return;
  let bytes: Buffer;
  try {
    const path = join(root, 'user.dat.cnt');
    if (statSync(path).mtime.toDateString() !== now.toDateString()) return;
    bytes = readFileSync(path);
  } catch { return; }
  const text = bytes[0] === 0xff && bytes[1] === 0xfe ? bytes.toString('utf16le', 2) : bytes.toString('utf8');
  let inSection = false;
  for (const line of text.split(/\r?\n/)) {
    const entry = line.trim();
    if (entry.startsWith('[')) inSection = entry.toLowerCase() === '[svrls]';
    else if (inSection) {
      const raw = /^s\s*=\s*(.*)$/i.exec(entry)?.[1];
      if (raw !== undefined) {
        const value = raw.replace(/^(["'])(.*)\1$/, '$2');
        return DESKTOP_PUBLIC_HOSTS.find(host => Buffer.from(host).toString('base64') === value);
      }
    }
  }
}

export class DesktopPublicSite {
  private selected?: DesktopPublicHost;
  private readonly candidates: readonly DesktopPublicHost[];

  private readonly ranking = new Map<number, Promise<boolean>>();

  constructor(private readonly preferred?: DesktopPublicHost, private readonly remember?: (host: DesktopPublicHost) => void,
    private readonly probe?: SiteProbe) {
    if (preferred === undefined) this.candidates = DESKTOP_PUBLIC_HOSTS;
    else {
      const sibling = DESKTOP_PUBLIC_HOSTS[DESKTOP_PUBLIC_HOSTS.indexOf(preferred) ^ 1];
      this.candidates = [preferred, sibling, ...DESKTOP_PUBLIC_HOSTS.filter(host => host !== preferred && host !== sibling)];
    }
  }

  private async backupFaster(index: number): Promise<boolean> {
    if (!this.probe || (index === 0 && this.preferred)) return false;
    const primary = await this.probe(this.candidates[index]).catch(() => failedProbe);
    if (primary <= 50) return false;
    const backup = await this.probe(this.candidates[index + 1]).catch(() => failedProbe);
    return backup < primary;
  }

  private rankPair(index: number): Promise<boolean> {
    let ranking = this.ranking.get(index);
    if (!ranking) {
      ranking = this.backupFaster(index);
      this.ranking.set(index, ranking);
    }
    return ranking;
  }

  async startProbe(): Promise<void> {
    await this.rankPair(0);
  }

  get current(): DesktopPublicHost {
    return this.selected ?? this.candidates[0];
  }

  isSelected(host: DesktopPublicHost): boolean {
    return host === this.selected;
  }

  async read<T>(fetchValue: (host: DesktopPublicHost) => Promise<T | undefined>): Promise<T | undefined> {
    for (let index = 0; index < this.candidates.length; index++) {
      const backupFirst = !this.selected && await this.rankPair(index - index % 2);
      const host = this.selected ?? this.candidates[backupFirst ? (index ^ 1) : index];
      let value: T | undefined;
      try { value = await fetchValue(host); } catch { /* A failed read cannot select a site. */ }
      // Another reader may have selected a different site while this request was in flight.
      if (this.selected && this.selected !== host) {
        try { return await fetchValue(this.selected); } catch { return; }
      }
      if (value !== undefined && !this.selected) {
        this.remember?.(host);
        this.selected = host;
      }
      if (this.selected) return value;
    }
  }
}

export let desktopPublicSite = new DesktopPublicSite();

/** Called once the web database is open. Original desktop imports stay read-only. */
export function restorePublicSite(root?: string, now = () => new Date()): DesktopPublicSite {
  const today = now();
  const saved = loadOptions(0, 'publicSite', { host: '', selectedAt: 0 });
  const cached = saved.selectedAt > 0 && new Date(saved.selectedAt).toDateString() === today.toDateString()
    ? DESKTOP_PUBLIC_HOSTS.find(host => host === saved.host) : undefined;
  const preferred = cached ?? savedPublicHost(root, today);
  return desktopPublicSite = new DesktopPublicSite(preferred, host => saveOptions(0, 'publicSite', { host, selectedAt: now().getTime() }),
    process.platform === 'win32' ? windowsSiteProbe : undefined);
}
