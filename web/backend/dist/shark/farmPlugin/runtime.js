import { retryFarmReply, sharedFarmRequests } from './requests.js';
import { FarmGameDate } from './gameDate.js';
import { farmCache } from './cache.js';
import { AsyncLocalStorage } from 'node:async_hooks';
import { setTimeout as wait } from 'node:timers/promises';
import { commonModule } from './common.js';
import { cropRepoModule } from './cropRepo.js';
import { exchangeModule } from './exchange.js';
import { modelModule } from './model.js';
import { ncApiModule } from './ncApi.js';
import { pkgMgrModule } from './pkgMgr.js';
import { qtModule } from './qt.js';
import { shopApiModule } from './shopApi.js';
import { shopStatModule } from './shopStat.js';
import { squareModule } from './square.js';
import { wishModule } from './wish.js';
import { xiaotanModule } from './xiaotan.js';
import { xiaowuModule } from './xiaowu.js';
import { xiaoxianModule } from './xiaoxian.js';
const namedItems = {
    "39,1": "点券",
    "6,0": "金币",
    "30,0": "经验",
    "88,0": "珍珠",
    "37,2173": "三色精华",
    "37,2174": "七彩精华",
    "37,1575": "深海红晶石",
    "37,1576": "深海蓝晶石",
    "37,1577": "深海绿晶石",
    "37,1578": "深海黄晶石",
    "37,1580": "扳手",
    "24,1": "普通鱼食",
    "24,2": "高级鱼食",
    "24,5": "普通点券鱼食",
    "114,0": "v币",
    "37,80": "花粉",
    "4,1": "狗粮",
    "37,78": "加工冷却剂",
    "37,79": "运输机刷新卡",
    "37,274": "红色营养液",
    "3,1": "普通化肥",
    "3,2": "高速化肥",
    "3,3": "极速化肥",
    "3,7": "飞速化肥",
    "3,30": "普通有机肥",
    "3,31": "高速有机肥",
    "3,32": "极速有机肥",
    "3,33": "飞速有机肥",
    "24,6": "高级点券鱼食",
    "7,1": "普通罐头",
    "7,2": "高速罐头",
    "7,3": "极速罐头",
    "7,4": "飞速罐头",
    "97,1": "普通经验种子"
};
export function farmPluginGateEnabled(rule, gate) {
    if (gate === 'pkg_auto_open')
        return rule[gate] === true;
    if (gate === 'enable_stat')
        return rule[gate] !== false;
    return Boolean(rule[gate]);
}
export function createFarmPlugin(host, reloaded = false) {
    const runs = new AsyncLocalStorage();
    const scope = () => {
        const round = runs.getStore();
        if (!round || !round.active() || round.stopped)
            throw Error(round?.stopped?.message || '本轮执行已结束');
        return round;
    };
    const delay = async (s) => {
        scope();
        if (s > 0)
            await (host.delay ? host.delay(s) : wait(s * 1000, undefined, { ref: false }));
        scope();
    };
    const date = (ts) => new FarmGameDate(ts * 1000);
    const alerts = [];
    const shark = {
        logger: { log: host.log, warn: host.log, error: (message) => {
                alerts.push(message);
                if (alerts.length > 100)
                    alerts.shift();
                host.log(message);
            } },
        delay,
        player: {
            get rule() { return scope().rule; },
            get uid() { return host.identity().uid; }, get uin() { return host.identity().qq; },
            get farm_vip_level() { return host.identity().vipLevel; },
            get farm_vip_expired() { return host.identity().vipLevel > 0 ? host.now() + 1 : 0; },
        },
        time: { getTime: host.now, getYear: (ts) => date(ts).getFullYear(), getMonth: (ts) => date(ts).getMonth() + 1,
            getDayOfMonth: (ts) => date(ts).getDate(), getHours: (ts) => date(ts).getHours(),
            getString: (ts) => date(ts).toLocaleString('zh-CN', { hour12: false, timeZone: 'Asia/Shanghai' }),
            isToday: (ts) => date(ts).toDateString() === date(host.now()).toDateString() },
        utils: {
            getCropConfigs: (filter) => filter ? host.crops().filter(c => c.id === Number(filter.id)) : host.crops(),
            getFarmItemName: (type, id) => namedItems[type + "," + id] ?? host.itemName(Number(type), Number(id)),
            getXmlConfigElement: (_file, _tag, key) => {
                const data = host.otherConfig(key);
                if (!data)
                    throw Error('缺少配置 ' + key);
                return { elements: [{ cdata: JSON.stringify(data) }] };
            },
            convertPkgToStr: (items) => items.map(i => (i.name || host.itemName(i.type, i.id) || String(i.id)) + '×' + i.num).join('、'),
        },
        cache: farmCache(host.readCache(), host.now, host.saveCache, scope),
    };
    const requests = (readOnly = false) => ({ bizUtils: { async actpost(sec, label, url, params, retries = 5) {
                const match = /^\{!(nc|mc|ncf)\}([a-zA-Z0-9_]+(?:\?[^#]*)?)$/.exec(url);
                if (!match)
                    throw Error('未知请求通道');
                const round = scope();
                const reply = await retryFarmReply(async () => {
                    scope();
                    round.actions++;
                    return host.cgi.callShark(match[1], match[2], params);
                }, delay, sec, retries);
                const blocked = reply.authExpired || reply.banUntil || reply.freqCooldownUntil;
                const unreadable = !reply.data || typeof reply.data !== 'object';
                // A package inventory failure is handled inside checkAndOpen. Other modules have their own inventory.
                const packageIndex = match[1] === 'nc' && match[2] === 'cgi_multipkg' && params.act === 'index';
                if (blocked || (!readOnly && !packageIndex && unreadable)) {
                    round.stopped = reply;
                    if (reply.authExpired && round.active())
                        host.expired?.(reply.message);
                }
                if (blocked || unreadable)
                    throw Error(reply.message || label + '回包不可读');
                scope();
                return reply.data;
            } } });
    const utils = requests();
    const model = modelModule({}), ncApi = ncApiModule({ shark, utils });
    const common = commonModule({ shark }), cropRepo = cropRepoModule({ ncApi });
    const mods = { shark, utils, model, ncApi, common, cropRepo };
    const pkg = pkgMgrModule(mods);
    // syncOne handles failures independently for each read-only store query.
    const shop = shopStatModule({ ...mods, shopApi: shopApiModule({ shark, utils: requests(true) }) });
    shop.restoreShopStat();
    const tasks = {
        pkg: pkg.runPkgAuto, stat: shop.runShopStatAuto, xiaotan: xiaotanModule(mods).runXiaotanAuto,
        square: squareModule(mods).runSquareAuto, wish: wishModule(mods).runWishAuto,
        xiaowu: xiaowuModule(mods).runXiaowuAuto, exchange: exchangeModule(mods).runExchangeAuto,
        xiaoxian: xiaoxianModule(mods).runXiaoxianAuto, qt: qtModule(mods).runQtAuto,
    };
    const states = model.pluginStatus.other;
    const switches = { pkg: 'pkg_auto_open', stat: 'enable_stat', square: 'enable_sm' };
    const pending = new Set();
    const shared = new Map();
    const manualSharedResets = new Set();
    return {
        tickCache: shark.cache.tick,
        // The worker consults this legacy name before replacing the instance.
        shopSyncing: () => shop.isSyncing() || pkg.isOpening(),
        resetPackageClock() { pkg.resetClock(); },
        resetManualClock(key) {
            if (!Object.hasOwn(states, key))
                return false;
            states[key].lastTime = 0;
            // Shared runners keep their own clock. A disabled module still receives the panel's reset.
            if (!Object.hasOwn(tasks, key) && !shared.has(key))
                manualSharedResets.add(key);
            return true;
        },
        async observe(key, active, work) {
            const st = states[key];
            const previous = shared.get(key);
            if (previous)
                return previous;
            // A reloaded plugin starts immediately. The shared runner retains account receipts.
            const resetClock = manualSharedResets.delete(key) || (reloaded && st.ok === null);
            const running = sharedFarmRequests.run({ module: key, active,
                delay: host.delay ?? (async (s) => { await wait(s * 1000, undefined, { ref: false }); }) }, () => work(resetClock));
            shared.set(key, running);
            st.running = true;
            try {
                const result = await running;
                if (!/未开启|等待下次扫描|本轮执行中/.test(result.summary)) {
                    st.ok = result.ok;
                    st.direction = result.ok ? '' : result.summary;
                    st.lastTime = host.now();
                    st.summary = result.summary;
                    st.logs.push(shark.time.getString(st.lastTime) + ' ' + result.summary);
                    if (st.logs.length > 100)
                        st.logs.shift();
                }
                return result;
            }
            finally {
                st.running = false;
                shared.delete(key);
            }
        },
        async run(rule, active, manual = false, only) {
            const round = { rule, active, actions: 0 };
            let ok = true;
            if (only && !Object.hasOwn(tasks, only))
                throw Error('未知模块');
            await runs.run(round, async () => {
                for (const [key, fn] of Object.entries(tasks)) {
                    if (only && only !== key)
                        continue;
                    if (!farmPluginGateEnabled(rule, switches[key] ?? 'enable_' + key)) {
                        if (manual && only === key && states[key] && !states[key].running)
                            states[key].lastTime = 0;
                        continue;
                    }
                    if (pending.has(key))
                        continue;
                    pending.add(key);
                    try {
                        await host.lock(key, async () => {
                            scope();
                            if (manual && states[key] && !states[key].running)
                                states[key].lastTime = 0;
                            await fn();
                            if (states[key]?.ok === false)
                                ok = false;
                        });
                    }
                    finally {
                        pending.delete(key);
                    }
                    if (round.stopped)
                        break;
                }
            }).catch(error => { if (!round.stopped)
                throw error; });
            return { ok: ok && !round.stopped, actions: round.actions, summary: round.stopped?.message || '农场功能巡检完成', stopped: round.stopped };
        },
        async panel(rule, active, action, key) {
            return runs.run({ rule, active, actions: 0 }, async () => {
                scope();
                switch (action) {
                    case 'status': return { states, alerts, pkg: pkg.getPkgState(), stat: shop.getShopStatState(), pool: shop.getShopPool() };
                    case 'history': return { ok: true, ...shop.getShopChanges(key) };
                    case 'clearHistory': return shop.clearShopChanges();
                    case 'clearPool': return shop.clearShopPool();
                    case 'sync':
                    case 'refreshOne': {
                        const error = action === 'sync' ? shop.triggerShopSync() : shop.triggerRefreshOne(key);
                        return error ? { ok: false, message: error } : { ok: true, bg: true, message: action === 'sync' ? '已开始同步' : '已开始刷新' };
                    }
                    case 'query': return pkg.queryOnly();
                    case 'open': {
                        const error = pkg.triggerOpen();
                        return error ? { ok: false, msg: error } : { ok: true, msg: '已开始查询并打开勾选的包裹' };
                    }
                    case 'crops': {
                        const names = await common.cropNameMap();
                        return common.YSJ_JGF_IDS.map(id => ({ id, name: names[id] || '未知果实' + id }));
                    }
                    case 'formulas': {
                        const formulas = await common.loadOtherConfigArray('formula', undefined);
                        return formulas.map(({ id, name, unlock_level }) => ({ id, name, unlock_level }));
                    }
                    default: throw Error('未知操作');
                }
            });
        },
    };
}
