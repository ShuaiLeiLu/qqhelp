import { createConnection } from 'node:net';
import { deflateSync, unzipSync } from 'node:zlib';
import { experienceInteger } from '../experience.js';
import { farmFriendId } from './farmFriends.js';
function displayValue(value) {
    return typeof value === 'string' || typeof value === 'number' ? value : undefined;
}
const endpoint = { host: 'chat.qqhelper.net', port: 8888 };
const announcementInterval = 300_000;
const maxPacketSize = 65_536;
const defaultNotice = '如果看到这段文字\n说明你可能无法与互加好友平台连接\n或者服务器正在维护';
const utf8 = new TextDecoder('utf-8', { fatal: true });
const gbk = new TextDecoder('gbk');
function jsonEnd(data) {
    let depth = 0;
    let inString = false;
    let escaped = false;
    for (const [index, byte] of data.entries()) {
        if (inString) {
            if (escaped)
                escaped = false;
            else if (byte === 92)
                escaped = true;
            else if (byte === 34)
                inString = false;
        }
        else if (byte === 34) {
            inString = true;
        }
        else if (byte === 123) {
            depth++;
        }
        else if (byte === 125 && --depth === 0) {
            return index + 1;
        }
    }
    return 0;
}
function messageRecords(data) {
    let text;
    try {
        text = utf8.decode(data);
    }
    catch {
        text = gbk.decode(data);
    }
    const result = [];
    let input = Buffer.from(text.trim(), 'utf8');
    while (input[0] === 123) {
        const size = jsonEnd(input);
        if (!size)
            break;
        try {
            const value = JSON.parse(input.subarray(0, size).toString('utf8'), (key, current, context) => ['q', 'fM', 'nLv', 'mLv'].includes(key) && typeof current === 'number' && !Number.isSafeInteger(current)
                ? context?.source ?? current : current);
            if (value && typeof value === 'object' && !Array.isArray(value))
                result.push(value);
        }
        catch { /* keep processing other records in the packet */ }
        input = Buffer.from(input.subarray(size).toString('utf8').trimStart(), 'utf8');
    }
    return result;
}
/** 0x6975d0 serializes the public profile as JSON and passes it through zlib. */
export function farmFriendChatAnnouncement(profile) {
    const qq = farmFriendId(profile.qq);
    if (!qq)
        return undefined;
    const data = { c: 1, n: profile.nick };
    for (const [key, value] of [['nLv', profile.farmLevel], ['mLv', profile.ranchLevel], ['fM', profile.money]]) {
        if (value !== undefined && Number.isSafeInteger(value) && value !== 0)
            data[key] = value;
    }
    const json = `${JSON.stringify(data).slice(0, -1)},"q":${qq}}`;
    const ascii = json.replace(/[^\x00-\x7f]/g, (char) => `\\u${char.charCodeAt(0).toString(16).padStart(4, '0')}`);
    return deflateSync(ascii, { level: 9 });
}
export class FarmFriendChat {
    profile;
    canAutoAccept;
    dial;
    socket;
    timer;
    pending = Buffer.alloc(0);
    visible = false;
    receiving = false;
    automatic = false;
    ticks = 0;
    notice = defaultNotice;
    rows = [];
    connection = 'offline';
    nextSendAt = 0;
    constructor(profile, canAutoAccept, dial = createConnection) {
        this.profile = profile;
        this.canAutoAccept = canAutoAccept;
        this.dial = dial;
    }
    snapshot() {
        return {
            profile: this.profile(), rows: [...this.rows], notice: this.notice, connection: this.connection,
            receiving: this.receiving, automatic: this.automatic && this.canAutoAccept(), nextSendAt: this.nextSendAt,
        };
    }
    act(action, enabled) {
        switch (action) {
            case 'open':
                this.visible = true;
                this.ticks = 0;
                this.automatic = this.canAutoAccept();
                if (!this.timer) {
                    this.receiving = true;
                    this.timer = setInterval(() => {
                        if (this.rows.length >= 1000)
                            this.rows.length = 0;
                        this.ticks++;
                        this.connect();
                        if (this.automatic && this.canAutoAccept() && (this.visible || this.ticks % 2 === 0))
                            this.send();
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
                if (this.receiving)
                    this.connect();
                else
                    this.disconnect();
                break;
            case 'automatic':
                if (enabled && !this.canAutoAccept())
                    return '请先启用自动通过加好友请求';
                this.automatic = enabled === true;
                break;
            case 'send':
                if (Date.now() < this.nextSendAt)
                    return '请等待 5 秒后再发送';
                return this.send();
            case 'clear':
                this.rows.length = 0;
                break;
        }
    }
    reset() {
        if (this.timer)
            clearInterval(this.timer);
        this.timer = undefined;
        this.visible = false;
        this.receiving = false;
        this.automatic = false;
        this.notice = defaultNotice;
        this.rows.length = 0;
        this.nextSendAt = 0;
        this.disconnect();
    }
    connect() {
        if (!this.receiving || this.socket || !this.profile())
            return;
        const socket = this.dial(endpoint);
        this.socket = socket;
        this.connection = 'connecting';
        socket.unref();
        socket.setTimeout(8_000);
        socket.on('connect', () => {
            if (this.socket !== socket)
                return;
            this.connection = 'online';
            socket.setTimeout(0);
        });
        socket.on('data', (data) => {
            if (this.socket === socket && this.receiving)
                this.receive(data);
        });
        socket.on('error', () => socket.destroy());
        socket.on('timeout', () => socket.destroy());
        socket.on('close', () => {
            if (this.socket === socket)
                this.disconnect();
        });
    }
    disconnect() {
        const socket = this.socket;
        this.socket = undefined;
        this.connection = 'offline';
        this.pending = Buffer.alloc(0);
        socket?.destroy();
    }
    send() {
        if (this.connection !== 'online' || !this.socket)
            return '互加好友平台未连接';
        const now = Date.now();
        const profile = this.profile();
        const message = profile && farmFriendChatAnnouncement(profile);
        if (!message)
            return '账号信息尚未就绪';
        this.nextSendAt = now + 5_000;
        this.socket.write(message);
    }
    receive(data) {
        this.pending = Buffer.concat([this.pending, data]);
        while (this.pending.length > 0) {
            if ([9, 10, 13, 32].includes(this.pending[0])) {
                this.pending = this.pending.subarray(1);
                continue;
            }
            let content;
            let consumed;
            if (this.pending[0] === 123) {
                consumed = jsonEnd(this.pending);
                if (consumed === 0)
                    break;
                content = this.pending.subarray(0, consumed);
            }
            else {
                try {
                    const frame = unzipSync(this.pending, { info: true, maxOutputLength: maxPacketSize });
                    content = frame.buffer;
                    consumed = frame.engine.bytesWritten;
                    if (consumed === 0)
                        break;
                }
                catch (error) {
                    if (error.code === 'Z_BUF_ERROR')
                        break;
                    this.pending = Buffer.alloc(0);
                    return;
                }
            }
            this.pending = this.pending.subarray(consumed);
            for (const message of messageRecords(content))
                this.receiveMessage(message);
        }
        if (this.pending.length > maxPacketSize)
            this.pending = Buffer.alloc(0);
    }
    receiveMessage(message) {
        const command = experienceInteger(message.c);
        if (command === 0 && typeof message.nt === 'string' && message.nt)
            this.notice = message.nt;
        if (command !== 1)
            return;
        const qq = farmFriendId(message.q);
        if (!qq)
            return;
        this.rows.push({
            qq, nick: typeof message.n === 'string' ? message.n : '',
            farmLevel: displayValue(message.nLv), ranchLevel: displayValue(message.mLv), money: displayValue(message.fM),
        });
    }
}
