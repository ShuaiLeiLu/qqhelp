import { readFileSync } from 'node:fs';
import { resolve } from 'node:path';
import { getAccountById, getDb, loadOptions, saveOptions } from './db.js';
import { decodeDesktopDataFile } from './desktopDataFile.js';
import { discoverDesktopPlantingSettings } from './desktopPlantingImport.js';
import { EMPTY_EXPERIENCE_LIMITS, experienceDay, mergeDesktopExperienceLimits } from './workers/experience.js';
import { FARM_DAILY_TOTALS, setFarmDailyCounter } from './workers/modules/farmDaily.js';
import { EMPTY_FRIEND_TRIBUTE_COUNT } from './workers/modules/friendCrops.js';
import { ranchIntegerReviver, ranchInventoryInt64 } from './workers/modules/ranchInventoryFields.js';
import { RANCH_DAILY_TOTALS, setRanchDailyCounter } from './workers/modules/ranchDaily.js';
import { EMPTY_RANCH_HELP_LIMITS } from './workers/modules/ranchHelp.js';
const dailyFormat = {
    farm: { prefix: 'NCToday', label: '农场' },
    ranch: { prefix: 'MCToday', label: '牧场' },
};
const delphiEpoch = Date.UTC(1899, 11, 30);
const dayMs = 86_400_000;
const farmCounterNames = ['Exp', 'HExp', 'Money', 'HMoney', 'DQ', 'HDQ'];
const farmDailyReviver = ranchIntegerReviver('ShangGongCnt', 'NC.ShangGongCnt', ...farmCounterNames, ...farmCounterNames.map(name => `NCToday.${name}`));
const ranchDailyReviver = ranchIntegerReviver('HExp', 'Exp', 'HMoney', 'Money', /^MCToday\.(HExp|Exp|HMoney|Money)$/);
function record(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
/** 0x7588b4 and 0x75b3b0 compare the calendar part of the two Delphi date values. */
export function decodeDesktopDaily(contents, domain) {
    const document = record(decodeDesktopDataFile(contents, domain === 'farm' ? farmDailyReviver : ranchDailyReviver));
    if (!document)
        throw new Error('原版临时数据正文必须是 JSON 对象。');
    const { prefix, label } = dailyFormat[domain];
    const today = record(document[prefix]);
    const field = (name) => {
        if (today && Object.hasOwn(today, name))
            return today[name];
        return document[`${prefix}.${name}`] ?? undefined;
    };
    const time = field('Time');
    if (time === undefined || time === 0)
        return;
    if (typeof time !== 'number' || !Number.isFinite(time) || time < 1 || time >= 2_958_466) {
        throw new Error(`原版${label}统计的游戏日期无效。`);
    }
    const day = new Date(delphiEpoch + Math.floor(time) * dayMs).toISOString().slice(0, 10);
    const limits = {};
    if (domain === 'farm') {
        for (const [key, kind] of [['FreshExp', 'ordinaryFarm'], ['FreshTimeExp', 'timeFarm']]) {
            const value = field(key);
            if (value !== undefined)
                limits[kind] = Boolean(value);
        }
    }
    else {
        const value = field('FreshExp');
        if (value !== undefined)
            limits.ranch = Boolean(value);
    }
    const state = { day, ...(Object.keys(limits).length ? { limits } : {}) };
    if (domain === 'ranch') {
        const totals = { ...RANCH_DAILY_TOTALS };
        for (const [key, source] of [['harvestExp', 'HExp'], ['helpExp', 'Exp'], ['harvestMoney', 'HMoney'], ['otherMoney', 'Money']]) {
            setRanchDailyCounter(totals, key, ranchInventoryInt64(field(source)));
        }
        return { ...state, domain, totals };
    }
    const totals = { ...FARM_DAILY_TOTALS };
    for (const [key, source] of Object.entries({ harvestExp: 'HExp', helpExp: 'Exp', harvestMoney: 'HMoney',
        otherMoney: 'Money', harvestCoupon: 'HDQ', otherCoupon: 'DQ' })) {
        setFarmDailyCounter(totals, key, ranchInventoryInt64(field(source)));
    }
    const nc = record(document.NC);
    const rawCount = nc && Object.hasOwn(nc, 'ShangGongCnt') ? nc.ShangGongCnt : document['NC.ShangGongCnt'];
    const count = ranchInventoryInt64(rawCount);
    const tributeCount = Number.isSafeInteger(Number(count)) ? Number(count) : String(count);
    return {
        ...state, domain, totals,
        ...(rawCount !== undefined ? { tributeCount } : {}),
    };
}
/** 0x6be4ec joins the desktop data directory, the current QQ and temp.dat. */
export function discoverDesktopDaily(root, qq, domain) {
    if (!/^[1-9]\d*$/.test(qq))
        throw new Error('原版统计目录要求使用数字 QQ 号。');
    const path = resolve(root, qq, 'temp.dat');
    let unreadable = false;
    for (const source of [path, `${path}.tmp`]) {
        try {
            const daily = decodeDesktopDaily(readFileSync(source), domain);
            if (!daily)
                return;
            if (daily.domain === 'ranch') {
                try {
                    const helpLimits = discoverDesktopPlantingSettings(root, qq)?.settings.ranchHelpLimits;
                    if (helpLimits)
                        return { source, daily: { ...daily, helpLimits } };
                }
                catch {
                    // The current totals remain readable when the separate settings file is unavailable.
                }
            }
            return { source, daily };
        }
        catch (error) {
            const { code } = error;
            unreadable ||= code !== 'ENOENT' && code !== 'ENOTDIR';
        }
    }
    if (unreadable)
        throw new Error('无法读取原版 temp.dat 或 temp.dat.tmp。需要原版保存的 zlib JSON 临时数据。');
}
export function importDesktopDaily(accountId, daily, now = Date.now() / 1000) {
    if (daily.day !== experienceDay(now)) {
        throw new Error(`原版${dailyFormat[daily.domain].label}统计属于 ${daily.day}，当前只导入北京时间当天的快照。`);
    }
    const database = getDb();
    database.exec('BEGIN IMMEDIATE');
    try {
        const account = getAccountById(accountId);
        if (!account?.uid)
            throw new Error('目标 QQ 账号需要先在网页登录并取得农场 UID。');
        const section = `${daily.domain}Daily`;
        const current = loadOptions(accountId, section, { uid: '', day: '' });
        const retained = current.uid === account.uid && current.day >= daily.day;
        if (!retained)
            saveOptions(accountId, section, { ...daily.totals, day: daily.day, uid: account.uid });
        const saved = loadOptions(accountId, 'nativeExperienceLimits', EMPTY_EXPERIENCE_LIMITS);
        const limits = daily.limits ? mergeDesktopExperienceLimits(saved, account.uid, daily.day, daily.limits) : saved;
        const limitsImported = limits !== saved;
        if (limitsImported)
            saveOptions(accountId, 'nativeExperienceLimits', limits);
        let tributeCountImported = false;
        if (daily.domain === 'farm' && daily.tributeCount !== undefined) {
            const savedTribute = loadOptions(accountId, 'friendTribute', EMPTY_FRIEND_TRIBUTE_COUNT);
            if (savedTribute.uid !== account.uid || savedTribute.day < daily.day) {
                saveOptions(accountId, 'friendTribute', { uid: account.uid, day: daily.day, count: daily.tributeCount });
                tributeCountImported = true;
            }
        }
        let helpLimitsImported = false;
        if (daily.domain === 'ranch' && daily.helpLimits) {
            const savedHelp = loadOptions(accountId, 'ranchHelpLimits', EMPTY_RANCH_HELP_LIMITS);
            if (savedHelp.uid !== account.uid || savedHelp.day < daily.day) {
                saveOptions(accountId, 'ranchHelpLimits', { ...daily.helpLimits, day: daily.day, uid: account.uid });
                helpLimitsImported = true;
            }
        }
        database.exec('COMMIT');
        return { statsImported: !retained, limitsImported, helpLimitsImported, tributeCountImported };
    }
    catch (error) {
        database.exec('ROLLBACK');
        throw error;
    }
}
