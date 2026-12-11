import { experienceInteger as integer } from '../experience.js';
import { readMagicRows } from './guardWash.js';
const accountsShopping = new Set();
const purchaseLimit = 10;
const guardPrice = 1000;
const shopInterval = 5000;
function guardRoster(reply) {
    const rows = readMagicRows(reply, 'hero');
    if (!rows || !Array.isArray(reply?.hero) || rows.length !== reply.hero.length)
        return;
    const guards = new Map();
    for (const row of rows) {
        const index = integer(row.heroIndex);
        if (index === undefined || index <= 0 || guards.has(index))
            return;
        guards.set(index, row);
    }
    return guards;
}
/** Shop, purchase and release use account-local snapshots of the shop and guard roster. */
export async function buyAndReleaseSealShopGuards(qq, request, active, wait, log) {
    if (!qq || accountsShopping.has(qq))
        return;
    accountsShopping.add(qq);
    try {
        let confirmedPurchases = 0;
        const refreshedStates = new Set();
        while (active()) {
            const shop = await request('query?act=2242001');
            const total = integer(shop?.total);
            let balance = integer(shop?.vtool_coin);
            if (total === undefined || total < 0 || total >= purchaseLimit || balance === undefined || balance < guardPrice
                || !Array.isArray(shop?.heroList))
                return;
            const candidates = shop.heroList.filter((item) => Boolean(item && typeof item === 'object' && !Array.isArray(item)));
            if (candidates.length !== shop.heroList.length)
                return;
            const eligible = candidates.filter(hero => integer(hero.zuan) === guardPrice && (integer(hero.canBuy) ?? 0) > 0 && integer(hero.buy) === 0);
            if (!eligible.length) {
                if (integer(shop.refreshNeedZuan) !== 0)
                    return;
                const current = JSON.stringify([total, balance, candidates.map(({ heroId, zuan, canBuy, buy }) => [heroId, zuan, canBuy, buy])]);
                if (refreshedStates.has(current)) {
                    log('封神商店刷新后仍为同一列表，本轮结束');
                    return;
                }
                if (!active() || !await request('exchange?act=2242003', {}, '封神商店免费刷新'))
                    return;
                refreshedStates.add(current);
                await wait(shopInterval);
                continue;
            }
            refreshedStates.clear();
            const processed = new Set();
            let boughtFromSnapshot = 0;
            for (const hero of eligible) {
                if (!active() || balance < guardPrice || total + boughtFromSnapshot >= purchaseLimit)
                    return;
                const id = integer(hero.heroId);
                const coin = integer(hero.useCoinLimit);
                if (id === undefined || id <= 0 || coin === undefined || coin <= 0 || coin > balance || processed.has(id))
                    continue;
                processed.add(id);
                const before = guardRoster(await request('magicquery', { act: 2010058 }));
                if (!before || !active())
                    return;
                const name = typeof hero.name === 'string' && hero.name ? hero.name : `#${id}`;
                if (!await request('exchange?act=2242002', { id, coin, type: 1 }, `封神商店购买守卫 ${name}`))
                    return;
                balance -= coin;
                boughtFromSnapshot++;
                confirmedPurchases++;
                if (!active())
                    return;
                const after = guardRoster(await request('magicquery', { act: 2010058 }));
                const added = after && [...after].filter(([index, row]) => !before.has(index) && integer(row.heroId) === id && integer(row.heroLevel) === 1);
                if (added?.length !== 1) {
                    log(`已购买守卫 ${name}，无法唯一确认新增的 1 级守卫，本轮结束`);
                    return;
                }
                if (!active() || !await request('magicexchange?act=2010057', { idxs: added[0][0] }, `封神商店放生守卫 ${name}`))
                    return;
                await wait(shopInterval);
                if (confirmedPurchases >= purchaseLimit)
                    return;
            }
            if (!boughtFromSnapshot)
                return;
            await wait(shopInterval);
        }
    }
    finally {
        accountsShopping.delete(qq);
    }
}
