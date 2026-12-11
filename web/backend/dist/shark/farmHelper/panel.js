import { timeYardBlocked } from '../../workers/modules/timeYard.js';
import { formatPanel } from './panelRows.js';
async function waitForGardenRead(read) {
    let timer;
    try {
        await Promise.race([read, new Promise(resolve => { timer = setTimeout(resolve, 10_000); })]);
    }
    finally {
        clearTimeout(timer);
    }
}
export class FarmHelperPanel {
    shop;
    shopAt = -Infinity;
    rank = [];
    rankRefreshMs = -Infinity;
    busy = false;
    async run(view, input, ctx) {
        const fail = (summary, authExpired = false) => ({ ok: false, summary, authExpired, rows: undefined });
        const done = (rows, summary = '') => ({ ok: true, summary, authExpired: false, rows });
        if (this.busy)
            return fail('上一次面板操作正在执行');
        this.busy = true;
        let blocked = false, expired = false, rejected = false;
        const call = async (path, data, numericEcode = false) => {
            const reply = await ctx.call(path, data);
            const code = reply.data?.ecode;
            const accepted = code === 0 || (!numericEcode && code === '0');
            if (timeYardBlocked(reply) || !reply.ok || !accepted) {
                expired = !!reply.authExpired;
                blocked = timeYardBlocked(reply);
                rejected = !blocked && code != null && Number.isFinite(Number(code)) &&
                    (Number(code) !== 0 || (numericEcode && typeof code === 'string' && code.trim() !== ''));
                const fallback = numericEcode && data.act === 'get' && rejected ? '兑换失败!' : reply.message || '查询失败';
                throw new Error(String(reply.data?.direction || fallback));
            }
            return reply.data;
        };
        const refreshShop = async () => {
            if (this.shop && ctx.now() - this.shopAt < 30)
                return this.shop;
            const shop = await call('act_vipland_shop', { act: 'index' }, true);
            if (!Array.isArray(shop.pkg) ||
                shop.ref_t == null ||
                shop.s == null ||
                !Number.isSafeInteger(Number(shop.ref_t)) ||
                Number(shop.ref_t) < 0 ||
                !Number.isSafeInteger(Number(shop.s)) ||
                Number(shop.s) < 0)
                throw new Error('星星商店回包不完整');
            this.shop = { ...shop };
            this.shopAt = ctx.now();
            return shop;
        };
        try {
            if (view === 'search') {
                const words = String(input ?? '')
                    .replace(/[ .,;，；]+$/, '')
                    .split(/[ .,;，；]+/);
                const matches = new Map();
                for (const word of words) {
                    const exactId = /^\d+$/.test(word) ? Number(word) : undefined;
                    for (const crop of ctx.crops) {
                        if ((exactId !== undefined ? crop.id === exactId : crop.name.includes(word)) && !matches.has(crop.id))
                            matches.set(crop.id, { id: crop.id, name: crop.name });
                    }
                }
                return done([...matches.values()]);
            }
            if (view === 'refreshShop' || view === 'exchange') {
                const shop = this.shop ??= { pkg: [], s: 0, ref_t: 0 };
                if (view === 'refreshShop') {
                    if (ctx.now() < Number(shop.ref_t) + 172800)
                        return fail('尚未到两天一次的免费刷新时间');
                    shop.ref_t = ctx.now();
                    this.shopAt = -Infinity;
                    try {
                        await call('act_vipland_shop', { act: 'ref', id: 0 });
                    }
                    catch (error) {
                        if (rejected)
                            return done(null, '已提交刷新，重新读取商店');
                        throw error;
                    }
                }
                else {
                    const no = Number(input), item = shop.pkg.find((r) => Number(r.no) === no);
                    if (!Number.isSafeInteger(no) || !item || Number(item.limit) > 10000)
                        return fail('商品不存在或已兑换');
                    if (item.p == null ||
                        !Number.isFinite(Number(item.p)) ||
                        Number(item.p) < 0 ||
                        Number(item.p) > Number(shop.s))
                        return fail('星星不足或价格无效');
                    this.shopAt = -Infinity;
                    await call('act_vipland_shop', { act: 'get', id: no }, true);
                    shop.s = Number(shop.s) - Number(item.p);
                }
                return done(null, view === 'exchange' ? '兑换成功' : '免费刷新成功');
            }
            if (view === 'jieqi')
                return done(ctx.seasonal);
            if (!['farm', 'garden', 'vip', 'xiaoxian', 'refreshXiaoxian'].includes(view))
                return fail('未知面板操作');
            let deity = {}, garden = {}, newland = [];
            let refreshMessage = '';
            if (view === 'refreshXiaoxian') {
                try {
                    await call('cgi_farm_sx_ref', {});
                }
                catch (error) {
                    if (!rejected)
                        throw error;
                    refreshMessage = error instanceof Error ? error.message : String(error);
                    rejected = false;
                }
                view = 'xiaoxian';
            }
            if (view === 'xiaoxian')
                deity = await call('cgi_farm_sx_list', {});
            if (view === 'vip') {
                const query = await call('query', { act: '2033006' });
                if (!Array.isArray(query.newland))
                    return fail('VIP 地块未就绪');
                newland = query.newland;
                if (newland.some((l) => !l.cropId))
                    garden = await call('cgi_vip_land', { act: 'index' });
            }
            if (view === 'garden') {
                const loaded = ctx.gardenSnapshot();
                if (!loaded)
                    return { ...done(null), pending: true };
                try {
                    await waitForGardenRead(refreshShop());
                }
                catch (error) {
                    if (!rejected)
                        throw error;
                    // refreshStar leaves the previous snapshot and timestamp intact on a business rejection.
                    rejected = false;
                }
                // 0.7.5 compares the seconds clock to the millisecond value saved by refreshRank.
                if (ctx.now() - this.rankRefreshMs >= 600) {
                    try {
                        await waitForGardenRead(call('cgi_vip_land', { act: 'wrank' }, true).then(rank => {
                            if (Array.isArray(rank.rank)) {
                                this.rank = rank.rank;
                                this.rankRefreshMs = Date.now();
                            }
                        }));
                    }
                    catch (error) {
                        if (!rejected)
                            throw error;
                    }
                }
                const current = ctx.gardenSnapshot() ?? loaded;
                newland = current.plots;
                garden = current.home;
            }
            const cropData = Object.fromEntries(ctx.crops.map((c) => [
                c.id,
                {
                    name: c.name,
                    cropGrow: c.growthStageSeconds?.join(','),
                    nextText: c.stageTexts?.join(','),
                    harvestNum: c.harvestNum,
                    isRed: c.seedLand,
                },
            ]));
            const home = ctx.farm;
            const ncinfo = home && Array.isArray(home.farmlandStatus)
                ? { ...home, farmlandStatus: home.farmlandStatus.map((l, i) => ({ ...l, landid: i })) }
                : null;
            return done(await formatPanel(view, {
                state: { ncinfo },
                cache: ctx.cache,
                now: ctx.now,
                qq: ctx.qq,
                rule: ctx.rule,
                cropData,
                newland,
                garden: {
                    ...garden,
                    land: garden.land ?? [],
                    replist: garden.replist ?? [],
                    garden: garden.garden ?? [],
                    toollist: garden.toollist ?? [],
                },
                shop: this.shop,
                rank: this.rank,
                vipPlantTools: ctx.tools,
                deity,
            }), refreshMessage);
        }
        catch (error) {
            return { ...fail(error instanceof Error ? error.message : String(error), expired), blocked };
        }
        finally {
            this.busy = false;
        }
    }
}
