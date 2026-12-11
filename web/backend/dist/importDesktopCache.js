import { statSync } from 'node:fs';
import { basename, join, resolve } from 'node:path';
import { parseArgs } from 'node:util';
import { RANCH_DEFAULTS } from './config.js';
import { getAccount, loadOptions, openDb } from './db.js';
import { importDesktopAnimals, readDesktopAnimals } from './desktopAnimalsImport.js';
import { importDesktopLands, readDesktopLands } from './desktopLandsImport.js';
import { discoverDesktopPlantingSettings, importDesktopPlantingSettings, readDesktopPlantingSettings } from './desktopPlantingImport.js';
import { discoverDesktopDaily, importDesktopDaily } from './desktopDailyImport.js';
import { farmFriendId } from './workers/modules/farmFriends.js';
const usage = [
    'npm run import:desktop-lands 或 npm run import:desktop-animals，参数为 -- --account <QQ号> --mdb <Data.mdb路径> --data-dir <网页数据目录>',
    'npm run import:desktop-planting -- --account <QQ号> --settings <setting.dat路径> --data-dir <网页数据目录>',
    'npm run import:desktop-planting -- --account <QQ号> --desktop-root <原版数据目录> --data-dir <网页数据目录>',
    'npm run import:desktop-ranch-today -- --account <QQ号> --desktop-root <原版数据目录> --data-dir <网页数据目录>',
    'npm run import:desktop-farm-today -- --account <QQ号> --desktop-root <原版数据目录> --data-dir <网页数据目录>',
].join('\n');
try {
    const { values } = parseArgs({ options: {
            account: { type: 'string' }, mdb: { type: 'string' }, settings: { type: 'string' },
            'desktop-root': { type: 'string' }, 'data-dir': { type: 'string' }, animals: { type: 'boolean' },
            'ranch-today': { type: 'boolean' }, 'farm-today': { type: 'boolean' },
            help: { type: 'boolean', short: 'h' },
        } });
    if (values.help)
        console.log(usage);
    else {
        const directory = values['data-dir'] ?? process.env.QQHELPER_DATA;
        const root = values['desktop-root'];
        const domain = values['farm-today'] ? 'farm' : values['ranch-today'] ? 'ranch' : undefined;
        const sources = [values.mdb, values.settings, root].filter(Boolean);
        if (!directory || !values.account || sources.length !== 1 || (values.animals && !values.mdb)
            || (domain && !root) || (values['farm-today'] && values['ranch-today'])) {
            throw new Error(usage);
        }
        if (!statSync(join(directory, 'qqhelper.db')).isFile())
            throw new Error('网页数据目录里没有 qqhelper.db。');
        const database = openDb(directory);
        try {
            const account = getAccount(values.account);
            if (domain && root) {
                const label = domain === 'farm' ? '农场' : '牧场';
                if (!account)
                    throw new Error('网页中找不到目标 QQ 账号。');
                const discovered = discoverDesktopDaily(root, account.qq, domain);
                if (!discovered)
                    throw new Error(`原版数据目录下找不到该 QQ 的${label}统计。`);
                const result = importDesktopDaily(account.id, discovered.daily);
                if (result.statsImported) {
                    const count = domain === 'farm' ? '六' : '四';
                    console.log(`已从 ${basename(discovered.source)} 导入 ${discovered.daily.day} 的${count}项${label}统计。`);
                }
                else {
                    console.log(`已保留该账号在网页中保存的${label}统计。`);
                }
                if (result.limitsImported)
                    console.log(`已恢复${label}的当日经验上限检测状态。`);
                if (result.helpLimitsImported)
                    console.log('已恢复牧场当日打蚊和收便便的限额检测状态。');
                if (result.tributeCountImported)
                    console.log('已恢复农场当日的上贡次数。');
            }
            else if (values.settings || root) {
                if (!account)
                    throw new Error('网页中找不到目标 QQ 账号。');
                const discovered = values.settings ? readDesktopPlantingSettings(resolve(values.settings))
                    : root ? discoverDesktopPlantingSettings(root, account.qq) : undefined;
                if (!discovered)
                    throw new Error('原版数据目录下找不到该 QQ 的 setting.dat 或其备份。');
                const { source, settings } = discovered;
                const result = importDesktopPlantingSettings(account.id, settings);
                if (settings.bossKey !== undefined)
                    console.log('已导入老板键设置。');
                console.log(`已导入 ${result.farmPlots} 块普通及 VIP 地、${result.timePlots} 块时光地和 ${result.lockLists} 份种子锁名单、${result.cubLockLists} 份幼崽锁名单，跳过 ${result.skippedPlots} 块无法识别的地块。`);
                console.log(`已导入农场 ${result.farmOptions} 项、牧场 ${result.ranchOptions} 项共用或独立的作业设置。`);
                if (settings.wishList !== undefined)
                    console.log(`已导入 ${settings.wishList.length} 条原版好友祝福名单。`);
                if (settings.whiteList !== undefined)
                    console.log(`已导入 ${result.whiteListEntries} 条原版好友白名单。`);
                if (/\.bak$/i.test(source))
                    console.log('本次读取原版备份文件。');
            }
            else if (values.mdb) {
                const actor = farmFriendId(account?.uid);
                if (!account || !actor)
                    throw new Error('目标 QQ 账号需要先在网页登录并取得农场 UID。');
                const source = resolve(values.mdb);
                if (values.animals) {
                    const { autoFeed } = loadOptions(account.id, 'ranch', RANCH_DEFAULTS);
                    const result = importDesktopAnimals(account.id, actor, readDesktopAnimals(source), autoFeed);
                    console.log(`已导入 ${result.imported} 份牧场好友快照，保留 ${result.retainedSnapshots} 份较新或同一时点的本地快照，跳过 ${result.ignoredRows} 行。`);
                }
                else {
                    const result = importDesktopLands(account.id, actor, readDesktopLands(source));
                    console.log(`已导入 ${result.importedLands} 份土地快照、${result.importedPonds} 份鱼塘快照，保留 ${result.retainedSnapshots} 份较新或同一时点的本地快照，跳过 ${result.ignoredRows} 行。`);
                }
            }
        }
        finally {
            database.close();
        }
    }
}
catch (error) {
    console.error(error instanceof Error ? error.message : String(error));
    process.exitCode = 1;
}
