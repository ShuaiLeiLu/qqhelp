import { createConnection, type Socket, type TcpNetConnectOpts } from 'node:net';
import { deflateSync, unzipSync } from 'node:zlib';
import { experienceInteger } from '../experience.js';
import { farmFriendId } from './farmFriends.js';

export interface FarmFriendChatProfile {
  qq: string;
  nick: string;
  farmLevel?: number;
  ranchLevel?: number;
  money?: number;
}

export type FarmFriendChatAction = 'open' | 'hide' | 'receive' | 'automatic' | 'send' | 'clear';

type ReceivedProfile = Pick<FarmFriendChatProfile, 'qq' | 'nick'> & {
  farmLevel?: string | number;
  ranchLevel?: string | number;
  money?: string | number;
};

function displayValue(value: unknown): string | number | undefined {
  return typeof value === 'string' || typeof value === 'number' ? value : undefined;
}

const announcementInterval = 300_000;
const maxPacketSize = 65_536;
const defaultNotice = '互加好友外部中转服务已默认禁连（纯本地离线模式）\n已移除非官方第三方外连\n如需添加好友，请使用官方 QQ 号直加功能';
const utf8 = new TextDecoder('utf-8', { fatal: true });
const gbk = new TextDecoder('gbk');

function isLoopbackHost(host: string | undefined): boolean {
  if (!host) return false;
  const normalized = host.trim().toLowerCase();
  if (normalized === 'localhost' || normalized === '::1' || normalized === '127.0.0.1') return true;
  return /^127\.(?:25[0-5]|2[0-4]\d|1?\d?\d)\.(?:25[0-5]|2[0-4]\d|1?\d?\d)\.(?:25[0-5]|2[0-4]\d|1?\d?\d)$/.test(normalized);
}

function isLoopbackEndpoint(target: TcpNetConnectOpts | undefined): target is TcpNetConnectOpts {
  return Boolean(target && Number.isInteger(target.port) && target.port > 0 && target.port <= 65535 && isLoopbackHost(target.host));
}

function jsonEnd(data: Buffer): number {
  let depth = 0;
  let inString = false;
  let escaped = false;
  for (const [index, byte] of data.entries()) {
    if (inString) {
      if (escaped) escaped = false;
      else if (byte === 92) escaped = true;
      else if (byte === 34) inString = false;
    } else if (byte === 34) {
      inString = true;
    } else if (byte === 123) {
      depth++;
    } else if (byte === 125 && --depth === 0) {
      return index + 1;
    }
  }
  return 0;
}

function messageRecords(data: Buffer): Array<Record<string, unknown>> {
  let text: string;
  try { text = utf8.decode(data); } catch { text = gbk.decode(data); }
  const result: Array<Record<string, unknown>> = [];
  let input = Buffer.from(text.trim(), 'utf8');
  while (input[0] === 123) {
    const size = jsonEnd(input);
    if (!size) break;
    try {
      const value = JSON.parse(input.subarray(0, size).toString('utf8'), (key, current, context?: { source: string }) =>
        ['q', 'fM', 'nLv', 'mLv'].includes(key) && typeof current === 'number' && !Number.isSafeInteger(current)
          ? context?.source ?? current : current);
      if (value && typeof value === 'object' && !Array.isArray(value)) result.push(value);
    } catch { /* keep processing other records in the packet */ }
    input = Buffer.from(input.subarray(size).toString('utf8').trimStart(), 'utf8');
  }
  return result;
}

/** 0x6975d0 serializes the public profile as JSON and passes it through zlib. */
export function farmFriendChatAnnouncement(profile: FarmFriendChatProfile): Buffer | undefined {
  const qq = farmFriendId(profile.qq);
  if (!qq) return undefined;
  const data: Record<string, string | number> = { c: 1, n: profile.nick };
  for (const [key, value] of [['nLv', profile.farmLevel], ['mLv', profile.ranchLevel], ['fM', profile.money]] as const) {
    if (value !== undefined && Number.isSafeInteger(value) && value !== 0) data[key] = value;
  }
  const json = `${JSON.stringify(data).slice(0, -1)},"q":${qq}}`;
  const ascii = json.replace(/[^\x00-\x7f]/g, (char) => `\\u${char.charCodeAt(0).toString(16).padStart(4, '0')}`);
  return deflateSync(ascii, { level: 9 });
}

export class FarmFriendChat {
  private socket?: Socket;
  private timer?: NodeJS.Timeout;
  private pending = Buffer.alloc(0);
  private visible = false;
  private receiving = false;
  private automatic = false;
  private ticks = 0;
  private notice = defaultNotice;
  private readonly rows: ReceivedProfile[] = [];
  private connection: 'offline' | 'connecting' | 'online' = 'offline';
  private nextSendAt = 0;

  constructor(
    private readonly profile: () => FarmFriendChatProfile | undefined,
    private readonly canAutoAccept: () => boolean,
    private readonly dial: (options: TcpNetConnectOpts) => Socket = createConnection,
    private readonly endpoint?: TcpNetConnectOpts,
  ) {}

  snapshot() {
    return {
      profile: this.profile(), rows: [...this.rows], notice: this.notice, connection: this.connection,
      receiving: this.receiving, automatic: this.automatic && this.canAutoAccept(), nextSendAt: this.nextSendAt,
    };
  }

  act(action: FarmFriendChatAction, enabled?: boolean): string | undefined {
    switch (action) {
      case 'open':
        this.visible = true;
        this.ticks = 0;
        this.automatic = this.canAutoAccept();
        if (!this.timer) {
          this.receiving = true;
          this.timer = setInterval(() => {
            if (this.rows.length >= 1000) this.rows.length = 0;
            this.ticks++;
            this.connect();
            if (this.automatic && this.canAutoAccept() && (this.visible || this.ticks % 2 === 0)) this.send();
          }, announcementInterval);
          this.timer.unref();
        }
        this.connect();
        break;
      case 'hide':
        this.visible = false;
        break;
      case 'receive':
        this.receiving = enabled === true;
        if (this.receiving) this.connect();
        else this.disconnect();
        break;
      case 'automatic':
        if (enabled && !this.canAutoAccept()) return '请先启用自动通过加好友请求';
        this.automatic = enabled === true;
        break;
      case 'send':
        if (Date.now() < this.nextSendAt) return '请等待 5 秒后再发送';
        return this.send();
      case 'clear':
        this.rows.length = 0;
        break;
    }
  }

  reset(): void {
    if (this.timer) clearInterval(this.timer);
    this.timer = undefined;
    this.visible = false;
    this.receiving = false;
    this.automatic = false;
    this.notice = defaultNotice;
    this.rows.length = 0;
    this.nextSendAt = 0;
    this.disconnect();
  }

  private connect(): void {
    if (!this.receiving || this.socket || !this.profile()) return;
    if (!isLoopbackEndpoint(this.endpoint)) {
      this.connection = 'offline';
      this.notice = defaultNotice;
      return;
    }
    const socket = this.dial(this.endpoint);
    this.socket = socket;
    this.connection = 'connecting';
    socket.unref();
    socket.setTimeout(8_000);
    socket.on('connect', () => {
      if (this.socket !== socket) return;
      this.connection = 'online';
      socket.setTimeout(0);
    });
    socket.on('data', (data) => {
      if (this.socket === socket && this.receiving) this.receive(data);
    });
    socket.on('error', () => socket.destroy());
    socket.on('timeout', () => socket.destroy());
    socket.on('close', () => {
      if (this.socket === socket) this.disconnect();
    });
  }

  private disconnect(): void {
    const socket = this.socket;
    this.socket = undefined;
    this.connection = 'offline';
    this.pending = Buffer.alloc(0);
    socket?.destroy();
  }

  private send(): string | undefined {
    if (!isLoopbackEndpoint(this.endpoint)) return '互加好友平台已默认禁连（离线模式）';
    if (this.connection !== 'online' || !this.socket) return '互加好友平台未连接';
    const now = Date.now();
    const profile = this.profile();
    const message = profile && farmFriendChatAnnouncement(profile);
    if (!message) return '账号信息尚未就绪';
    this.nextSendAt = now + 5_000;
    this.socket.write(message);
  }

  private receive(data: Buffer): void {
    this.pending = Buffer.concat([this.pending, data]);
    while (this.pending.length > 0) {
      if ([9, 10, 13, 32].includes(this.pending[0])) {
        this.pending = this.pending.subarray(1);
        continue;
      }
      let content: Buffer;
      let consumed: number;
      if (this.pending[0] === 123) {
        consumed = jsonEnd(this.pending);
        if (consumed === 0) break;
        content = this.pending.subarray(0, consumed);
      } else {
        try {
          const frame = unzipSync(this.pending, { info: true, maxOutputLength: maxPacketSize }) as unknown as {
            buffer: Buffer; engine: { bytesWritten: number };
          };
          content = frame.buffer;
          consumed = frame.engine.bytesWritten;
          if (consumed === 0) break;
        } catch (error) {
          if ((error as NodeJS.ErrnoException).code === 'Z_BUF_ERROR') break;
          this.pending = Buffer.alloc(0);
          return;
        }
      }
      this.pending = this.pending.subarray(consumed);
      for (const message of messageRecords(content)) this.receiveMessage(message);
    }
    if (this.pending.length > maxPacketSize) this.pending = Buffer.alloc(0);
  }

  private receiveMessage(message: Record<string, unknown>): void {
    const command = experienceInteger(message.c);
    if (command === 0 && typeof message.nt === 'string' && message.nt) this.notice = message.nt;
    if (command !== 1) return;
    const qq = farmFriendId(message.q);
    if (!qq) return;
    this.rows.push({
      qq, nick: typeof message.n === 'string' ? message.n : '',
      farmLevel: displayValue(message.nLv), ranchLevel: displayValue(message.mLv), money: displayValue(message.fM),
    });
  }
}
