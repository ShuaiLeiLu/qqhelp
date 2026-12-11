import { readFileSync } from 'node:fs';
import { resolve } from 'node:path';
import { getAccountById, getDb, loadOptions, saveOptions } from './db.js';
import { decodeDesktopDataFile } from './desktopDataFile.js';
import { experienceDay } from './workers/experience.js';
import { RANCH_DAILY_TOTALS } from './workers/modules/ranchDaily.js';
const delphiEpoch = Date.UTC(1899, 11, 30);
const dayMs = 86_400_000;
function record(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
/** 0x75b3b0 compares the day of MCToday.Time. 0x75b3f6–0x75b453 resets four return counters. */
export function decodeDesktopRanchDaily(contents) {
    const document = record(decodeDesktopDataFile(contents));
    if (!document)
        throw new Error('原版临时数据正文必须是 JSON 对象。');
    const today = record(document.MCToday);
    const field = (name) => document[`MCToday.${name}`] ?? today?.[name];
    const time = field('Time');
    if (time === undefined || time === 0)
        return;
    if (typeof time !== 'number' || !Number.isFinite(time) || time < 1 || time >= 2_958_466) {
        throw new Error('原版牧场统计的游戏日期无效。');
    }
    const counter = (name) => {
        const value = field(name) ?? 0;
        if (typeof value !== 'number' || !Number.isSafeInteger(value))
            throw new Error(`原版牧场统计字段 ${name} 无效。`);
        return value;
    };
    const day = new Date(delphiEpoch + Math.floor(time) * dayMs).toISOString().slice(0, 10);
    return { day, harvestExp: counter('HExp'), helpExp: counter('Exp'),
        harvestMoney: counter('HMoney'), otherMoney: counter('Money') };
}
/** 0x6be4ec joins the desktop data directory, the current QQ and temp.dat. */
export function discoverDesktopRanchDaily(root, qq) {
    if (!/^[1-9]\d*$/.test(qq))
        throw new Error('原版统计目录要求使用数字 QQ 号。');
    const path = resolve(root, qq, 'temp.dat');
    let unreadable = false;
    for (const source of [path, `${path}.tmp`]) {
        try {
            const daily = decodeDesktopRanchDaily(readFileSync(source));
            return daily ? { source, daily } : undefined;
        }
        catch (error) {
            const { code } = error;
            unreadable ||= code !== 'ENOENT' && code !== 'ENOTDIR';
        }
    }
    if (unreadable)
        throw new Error('无法读取原版 temp.dat 或 temp.dat.tmp。需要原版保存的 zlib JSON 临时数据。');
}
export function importDesktopRanchDaily(accountId, daily, now = Date.now() / 1000) {
    if (daily.day !== experienceDay(now))
        throw new Error(`原版牧场统计属于 ${daily.day}，当前只导入北京时间当天的快照。`);
    const database = getDb();
    database.exec('BEGIN IMMEDIATE');
    try {
        const account = getAccountById(accountId);
        if (!account?.uid)
            throw new Error('目标 QQ 账号需要先在网页登录并取得农场 UID。');
        const current = loadOptions(accountId, 'ranchDaily', { ...RANCH_DAILY_TOTALS, uid: '', day: '' });
        const retained = current.uid === account.uid && current.day >= daily.day;
        if (!retained)
            saveOptions(accountId, 'ranchDaily', { ...daily, uid: account.uid });
        database.exec('COMMIT');
        return !retained;
    }
    catch (error) {
        database.exec('ROLLBACK');
        throw error;
    }
}
