import { statSync } from 'node:fs';
import { join, resolve } from 'node:path';
import { parseArgs } from 'node:util';
import { getAccount, openDb } from './db.js';
import { importDesktopLands, readDesktopLands } from './desktopLandsImport.js';
import { farmFriendId } from './workers/modules/farmFriends.js';
const usage = 'npm run import:desktop-lands -- --account <QQ号> --mdb <Data.mdb路径> --data-dir <网页数据目录>';
try {
    const { values } = parseArgs({ options: {
            account: { type: 'string' }, mdb: { type: 'string' }, 'data-dir': { type: 'string' }, help: { type: 'boolean', short: 'h' },
        } });
    if (values.help)
        console.log(usage);
    else {
        const directory = values['data-dir'] ?? process.env.QQHELPER_DATA;
        if (!directory || !values.account || !values.mdb)
            throw new Error(usage);
        if (!statSync(join(directory, 'qqhelper.db')).isFile())
            throw new Error('网页数据目录里没有 qqhelper.db。');
        const database = openDb(directory);
        try {
            const account = getAccount(values.account);
            const actor = farmFriendId(account?.uid);
            if (!account || !actor)
                throw new Error('目标 QQ 账号需要先在网页登录并取得农场 UID。');
            const result = importDesktopLands(account.id, actor, readDesktopLands(resolve(values.mdb)));
            console.log(`已导入 ${result.importedLands} 份土地快照、${result.importedPonds} 份鱼塘快照，保留 ${result.retainedSnapshots} 份较新或同一时点的本地快照，跳过 ${result.ignoredRows} 行。`);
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
