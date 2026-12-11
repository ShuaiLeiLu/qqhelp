// @ts-nocheck
// 原包 shopStat.jsc 的函数文本与模块初始化常量。每个账号独立创建状态。
export function shopStatModule(modules) {
    const { player, logger, delay, time, cache } = modules.shark;
    const { shopApi } = modules.shopApi;
    function updatePool(key, items, date) {
        if (!Array.isArray(items))
            return;
        const m = _pool[key] || (_pool[key] = Object.create(null));
        for (const it of items) {
            const name = it && it.name;
            if (!name)
                continue;
            const value = it.price !== undefined && it.price !== null ? it.price : (it.progress !== undefined ? it.progress : '');
            const rec = m[name];
            if (!rec) {
                m[name] = { name, value, num: it.num !== undefined ? it.num : '', min: '', max: '', seen: 1, first: date, last: date };
            }
            else {
                rec.value = value;
                rec.num = it.num !== undefined ? it.num : rec.num;
                if (typeof value === 'number' && Number.isFinite(value)) {
                    rec.min = rec.min === '' ? value : Math.min(rec.min, value);
                    rec.max = rec.max === '' ? value : Math.max(rec.max, value);
                }
                rec.seen += 1;
                rec.last = date;
            }
        }
        // 限量防膨胀: 超上限丢最久未出现的
        const keys = Object.keys(m);
        if (keys.length > POOL_LIMIT) {
            keys.sort((a, b) => (m[a].last < m[b].last ? -1 : 1));
            for (const k of keys.slice(0, keys.length - POOL_LIMIT))
                delete m[k];
        }
        cache.set('shopstat_pool', _pool, 'forever');
    }
    function alertErr(msg) {
        if (player.rule.stat_error_alert === true)
            logger.error(msg);
        else
            logger.warn(msg);
    }
    function formatDate(ts) {
        const y = time.getYear(ts);
        const m = time.getMonth(ts);
        const d = time.getDayOfMonth(ts);
        return `${y}-${m < 10 ? '0' + m : m}-${d < 10 ? '0' + d : d}`;
    }
    function getShopHours() {
        const rule = player.rule;
        const storeHours = {};
        for (const k of SHOP_KEYS)
            storeHours[k] = [];
        // 通用读取: 开关(仅显式false停用, 旧规则缺字段视为开) + 时间点(0~23, 非法用默认)
        const read = (key, hourKeys) => {
            if (rule[`stat_${key}`] === false)
                return;
            for (const hk of hourKeys) {
                let h = Math.floor(Number(rule[hk]));
                if (!(Number.isFinite(h) && h >= 0 && h <= 23)) {
                    const def = DEFAULT_HOURS[key];
                    h = Array.isArray(def) ? def[hourKeys.indexOf(hk)] : def;
                }
                if (storeHours[key].indexOf(h) < 0)
                    storeHours[key].push(h);
            }
        };
        read('charm', ['stat_charm_hour']);
        read('surprise', ['stat_surprise_hour']);
        read('family', ['stat_family_hour_1', 'stat_family_hour_2']);
        read('fish', ['stat_fish_hour']);
        read('mbfamily', ['stat_mbfamily_hour']);
        read('seed', ['stat_seed_hour']);
        read('pasture', ['stat_pasture_hour']);
        read('pfamtask', ['stat_pfamtask_hour']);
        read('wishstar', ['stat_wishstar_hour']);
        const all = [];
        for (const k of SHOP_KEYS) {
            for (const h of storeHours[k]) {
                if (all.indexOf(h) < 0)
                    all.push(h);
            }
        }
        return { hours: all, storeHours };
    }
    function shopSlotNow(ts, hours) {
        const arr = Array.isArray(hours) ? hours : (hours && Array.isArray(hours.hours) ? hours.hours : null);
        if (!arr || arr.length === 0)
            return null;
        const h = time.getHours(ts);
        if (arr.indexOf(h) < 0)
            return null;
        const dateKey = formatDate(ts);
        return { dateKey, hour: h, slotKey: `${dateKey}-h${h}` };
    }
    function slotKeyOfNow(ts) {
        return `${formatDate(ts)}-h${time.getHours(ts)}`;
    }
    function shopsForHour(storeHours, hour, force) {
        const arr = [];
        for (const k of SHOP_KEYS) {
            const hs = storeHours[k] || [];
            if (force ? hs.length > 0 : hs.indexOf(hour) >= 0)
                arr.push(k);
        }
        return arr;
    }
    async function syncOne(key, data, slotKey, requery) {
        const st = state.stores[key];
        const now = time.getTime();
        st.queried = true;
        // 1) 本时段已成功 → 复用(手动单模块刷新 requery 强制重查)
        if (!requery && _lastOkSlot[key] === slotKey && _lastStoreData[key]) {
            applyLast(key, data, '');
            return;
        }
        // 2) 频繁冷却中 → 不请求
        if (now < _cooldownUntil[key]) {
            if (_lastStoreData[key]) {
                applyLast(key, data, '频繁冷却中，使用上次数据');
            }
            else {
                st.ok = false;
                st.count = 0;
                st.error = '操作频繁，稍后自动重试';
                st.note = st.error;
                data.stores[key] = { name: st.name, ok: false, error: st.error };
            }
            return;
        }
        st.ok = false;
        st.count = 0;
        st.error = '';
        st.note = '';
        try {
            const r = await shopApi[API_MAP[key]]();
            if (r.ck.isok && r.data) {
                _lastStoreData[key] = r.data;
                _lastOkSlot[key] = slotKey;
                data.stores[key] = r.data;
                st.ok = true;
                st.count = Array.isArray(r.data.items) ? r.data.items.length : 0;
                updatePool(key, r.data.items, data.date); // 并入累计物品池
            }
            else {
                const err = r.ck.direction || '查询失败';
                if (/频繁/.test(err)) {
                    _cooldownUntil[key] = time.getTime() + BUSY_COOLDOWN;
                    alertErr(`[商店统计] ${st.name}查询频繁，已冷却，稍后自动补查`);
                    if (_lastStoreData[key]) {
                        applyLast(key, data, '频繁冷却中，使用上次数据');
                        return;
                    }
                    st.note = '操作频繁，稍后自动重试';
                }
                else {
                    alertErr(`[商店统计] ${st.name}同步失败: ${err}`);
                }
                st.error = err;
                data.stores[key] = { name: st.name, ok: false, error: err };
            }
        }
        catch (e) {
            const err = e && e.message ? e.message : String(e);
            if (/频繁/.test(err))
                _cooldownUntil[key] = time.getTime() + BUSY_COOLDOWN;
            st.error = err;
            st.note = /频繁/.test(err) ? '操作频繁，稍后自动重试' : '';
            data.stores[key] = { name: st.name, ok: false, error: err };
            alertErr(`[商店统计] ${st.name}同步异常: ${err}`);
        }
    }
    function applyLast(key, data, note) {
        const st = state.stores[key];
        const d = _lastStoreData[key];
        data.stores[key] = d;
        st.ok = true;
        st.count = Array.isArray(d.items) ? d.items.length : 0;
        st.error = '';
        st.note = note;
    }
    async function runShopSync(slotKey, force, storeHours, requeryKeys) {
        if (_syncing)
            return state.latestData;
        const now = time.getTime();
        if (!force && now - _lastSync < AUTO_THROTTLE)
            return state.latestData;
        if (force && now - _lastSync < FORCE_THROTTLE)
            return state.latestData;
        _syncing = true;
        _lastSync = now;
        try {
            const dashAt = slotKey.lastIndexOf('-');
            const dateKey = slotKey.slice(0, dashAt);
            const slot = slotKey.slice(dashAt + 1);
            const hour = time.getHours(now);
            logger.log(`[商店统计] 开始同步: ${slotKey}`);
            // stores 先继承上次数据: 单模块刷新时其他模块仍有数据可看
            const prevStores = (state.latestData && state.latestData.stores) || {};
            const data = {
                date: dateKey, slot, hour, slotKey,
                syncTime: time.getString(now),
                syncTimestamp: now,
                stores: Object.assign({}, prevStores),
            };
            const toSync = shopsForHour(storeHours, hour, force);
            if (!toSync.length) {
                logger.log('[商店统计] 本轮无已勾选的模块需要查询');
                return null;
            }
            // 依次查询已勾选的模块, 单个失败不影响其他
            let first = true;
            for (const k of toSync) {
                if (!first)
                    await delay(3);
                first = false;
                const requery = Array.isArray(requeryKeys) && requeryKeys.indexOf(k) >= 0;
                await syncOne(k, data, slotKey, requery);
            }
            // 仅判定本轮查询的模块
            let anyOk = false;
            for (const k of toSync) {
                if (state.stores[k].ok) {
                    anyOk = true;
                    break;
                }
            }
            if (!anyOk) {
                alertErr('[商店统计] 本轮查询的模块均失败，等待下轮重试');
                return null;
            }
            const finishTs = time.getTime();
            data.syncTime = time.getString(finishTs);
            data.syncTimestamp = finishTs;
            state.latestData = data;
            state.syncSlot = slotKey;
            state.syncTime = time.getString(finishTs);
            state.lastUpdate = time.getString(finishTs);
            // 持久化(重启不丢, 面板可随时取); 时段槽快照与日期列表限量防膨胀
            cache.set('shopstat_latest', data, 'forever');
            cache.set('shopstat_' + slotKey, data, 'forever');
            let dates = cache.get('shopstat_dates');
            if (!Array.isArray(dates))
                dates = [];
            if (dates.indexOf(slotKey) < 0)
                dates.push(slotKey);
            if (dates.length > DATES_LIMIT) {
                const drop = dates.slice(0, dates.length - DATES_LIMIT);
                dates = dates.slice(dates.length - DATES_LIMIT);
                for (const d of drop)
                    cache.delete('shopstat_' + d);
            }
            cache.set('shopstat_dates', dates, 'forever');
            state.syncCount = dates.length;
            // 历史去重(对比上一时段基线, 记录新增/变价事件)
            dedupHistory(data);
            const parts = toSync.map((k) => {
                const s = state.stores[k];
                return s.name + (s.ok ? `(${s.count}项)` : '(失败)');
            });
            logger.log(`[商店统计] 数据同步完成: ${parts.join('、')}`);
            // 本轮有模块未成功 → 冷却结束后自动补查一次(只查缺失的)
            const missing = toSync.filter((k) => _lastOkSlot[k] !== slotKey);
            if (missing.length)
                scheduleRetry(slotKey, missing, finishTs);
            return data;
        }
        catch (e) {
            alertErr(`[商店统计] 数据异常: ${e && e.message ? e.message : String(e)}`);
            return null;
        }
        finally {
            _syncing = false;
        }
    }
    function dedupHistory(data) {
        const seenKey = 'shopstat_seen_' + data.slotKey;
        const baseline = {};
        try {
            let idx = -1;
            let prevSlot = data.slotKey;
            const dates = cache.get('shopstat_dates');
            if (Array.isArray(dates) && dates.length) {
                idx = dates.indexOf(data.slotKey);
                if (idx > 0)
                    prevSlot = dates[idx - 1];
            }
            if (idx <= 0) {
                // 没有历史基线, 用本次当基线, 不产出变化事件(避免第一次把所有物品记一遍)
                for (const k of SHOP_KEYS)
                    baseline[k] = storePriceMap(data.stores[k]);
            }
            else {
                const prevSeen = cache.get('shopstat_seen_' + prevSlot) || {};
                for (const k of SHOP_KEYS)
                    baseline[k] = typeof prevSeen[k] === 'object' ? prevSeen[k] : {};
            }
        }
        catch (e) {
            for (const k of SHOP_KEYS)
                baseline[k] = {};
        }
        const changes = [];
        const currSeen = {};
        for (const k of SHOP_KEYS) {
            const priceMap = storePriceMap(data.stores[k]);
            currSeen[k] = priceMap;
            const prev = baseline[k] || {};
            for (const name in priceMap) {
                const price = priceMap[name];
                if (!Object.prototype.hasOwnProperty.call(prev, name)) {
                    changes.push({ store: k, storeName: SHOP_NAMES[k], name, price, prevPrice: null, change: 'new', slotKey: data.slotKey, date: data.date });
                }
                else if (prev[name] !== price) {
                    changes.push({ store: k, storeName: SHOP_NAMES[k], name, price, prevPrice: prev[name], change: 'change', slotKey: data.slotKey, date: data.date });
                }
            }
        }
        cache.set(seenKey, currSeen, 'forever');
        if (changes.length === 0)
            return;
        let all = cache.get('shopstat_changes');
        if (!Array.isArray(all))
            all = [];
        all = all.concat(changes);
        if (all.length > HISTORY_LIMIT)
            all = all.slice(all.length - HISTORY_LIMIT);
        cache.set('shopstat_changes', all, 'forever');
        logger.log(`[商店统计] 历史去重: 新增${changes.filter((c) => c.change === 'new').length}项, 变价${changes.filter((c) => c.change === 'change').length}项`);
    }
    function storePriceMap(storeData) {
        const m = Object.create(null);
        if (!storeData || !Array.isArray(storeData.items))
            return m;
        for (const it of storeData.items) {
            const name = it && it.name;
            if (!name)
                continue;
            if (it.price !== undefined)
                m[name] = it.price;
            else if (it.progress !== undefined)
                m[name] = it.progress;
            else
                m[name] = '';
        }
        return m;
    }
    function scheduleRetry(slotKey, missing, fromTs) {
        if (_retrySlot === slotKey)
            return;
        let wait = 0;
        for (const k of missing) {
            const w = _cooldownUntil[k] > fromTs ? _cooldownUntil[k] - fromTs : 30;
            if (w > wait)
                wait = w;
        }
        if (wait > 615)
            wait = 615;
        _retrySlot = slotKey;
        const dashAt = slotKey.lastIndexOf('-h');
        let retryHour = Math.floor(Number(slotKey.slice(dashAt + 2)));
        if (!(Number.isFinite(retryHour) && retryHour >= 0 && retryHour <= 23))
            retryHour = time.getHours(time.getTime());
        const retryHours = {};
        for (const k of SHOP_KEYS)
            retryHours[k] = [];
        for (const k of missing)
            retryHours[k] = [retryHour];
        (async () => {
            await delay(wait);
            _retrySlot = '';
            await runShopSync(slotKey, true, retryHours);
        })().catch(() => { });
    }
    function restoreShopStat() {
        try {
            const saved = cache.get('shopstat_latest');
            if (saved && typeof saved === 'object')
                state.latestData = saved;
            const dates = cache.get('shopstat_dates');
            if (Array.isArray(dates))
                state.syncCount = dates.length;
            if (state.latestData) {
                state.syncSlot = state.latestData.slotKey || '';
                state.syncTime = state.latestData.syncTime || '';
                state.lastUpdate = state.syncTime;
            }
            const savedPool = cache.get('shopstat_pool');
            if (savedPool && typeof savedPool === 'object') {
                for (const k of SHOP_KEYS)
                    _pool[k] = (savedPool[k] && typeof savedPool[k] === 'object') ? Object.assign(Object.create(null), savedPool[k]) : Object.create(null);
            }
        }
        catch (e) { /* 恢复失败可忽略, 从头开始统计 */ }
    }
    function getShopStatState() {
        const cfg = getShopHours();
        return {
            lastUpdate: state.lastUpdate,
            syncSlot: state.syncSlot,
            syncTime: state.syncTime,
            syncCount: state.syncCount,
            syncHours: cfg.hours,
            storeHours: cfg.storeHours,
            stores: state.stores,
            data: state.latestData,
            running: _syncing,
        };
    }
    async function runShopStatAuto() {
        const rule = player.rule;
        if (rule.enable_stat === false)
            return;
        const cfg = getShopHours();
        const slot = shopSlotNow(time.getTime(), cfg);
        if (!slot || state.syncSlot === slot.slotKey)
            return;
        await runShopSync(slot.slotKey, false, cfg.storeHours);
    }
    function triggerShopSync() {
        if (_syncing)
            return '正在同步中，请稍后再试';
        const cfg = getShopHours();
        const slotKey = slotKeyOfNow(time.getTime());
        runShopSync(slotKey, true, cfg.storeHours).catch(() => { });
        return undefined;
    }
    function triggerRefreshOne(key) {
        if (typeof key !== 'string' || SHOP_KEYS.indexOf(key) < 0)
            return '未知模块';
        if (_syncing)
            return '正在同步中，请稍后再试';
        const slotKey = slotKeyOfNow(time.getTime());
        const h = time.getHours(time.getTime());
        const single = {};
        for (const k of SHOP_KEYS)
            single[k] = [];
        single[key] = [h];
        runShopSync(slotKey, true, single, [key]).catch(() => { });
        return undefined;
    }
    function getShopChanges(count) {
        const all = cache.get('shopstat_changes');
        if (!Array.isArray(all))
            return { list: [], total: 0 };
        const reversed = all.slice().reverse();
        const n = Math.max(1, Math.min(500, Math.floor(Number(count) || 50)));
        return { list: reversed.slice(0, n), total: reversed.length };
    }
    function clearShopChanges() {
        cache.delete('shopstat_changes');
        return { ok: true };
    }
    function getShopPool() {
        const pools = {};
        let total = 0;
        for (const k of SHOP_KEYS) {
            const arr = Object.values(_pool[k] || {});
            arr.sort((a, b) => (b.seen - a.seen) || (a.name < b.name ? -1 : 1));
            pools[k] = arr;
            total += arr.length;
        }
        return { pools, total, lastUpdate: state.lastUpdate, syncCount: state.syncCount };
    }
    function clearShopPool() {
        for (const k of SHOP_KEYS)
            _pool[k] = Object.create(null);
        cache.delete('shopstat_pool');
        return { ok: true };
    }
    let SHOP_KEYS = [
        "charm",
        "family",
        "mbfamily",
        "surprise",
        "fish",
        "seed",
        "pasture",
        "pfamtask",
        "wishstar"
    ];
    let SHOP_NAMES = {
        "charm": "魅力之星",
        "family": "家族贡献",
        "mbfamily": "手农家族",
        "surprise": "惊喜商城",
        "fish": "捕鱼补偿",
        "seed": "种子精华",
        "pasture": "牧场九宫格",
        "pfamtask": "牧场家族任务",
        "wishstar": "许愿星"
    };
    let API_MAP = {
        "charm": "charmIndex",
        "family": "familyShop",
        "mbfamily": "mbfamilyShop",
        "surprise": "surpriseShop",
        "fish": "fishShop",
        "seed": "seedEssence",
        "pasture": "pastureGrid",
        "pfamtask": "pfamilyTask",
        "wishstar": "wishStar"
    };
    let DEFAULT_HOURS = {
        "charm": 1,
        "surprise": 2,
        "family": [
            3,
            13
        ],
        "fish": 4,
        "mbfamily": 5,
        "seed": 6,
        "pasture": 7,
        "pfamtask": 8,
        "wishstar": 9
    };
    let AUTO_THROTTLE = 60;
    let FORCE_THROTTLE = 10;
    let BUSY_COOLDOWN = 600;
    let HISTORY_LIMIT = 500;
    let DATES_LIMIT = 120;
    let POOL_LIMIT = 500;
    let state = {
        "lastUpdate": "",
        "syncSlot": "",
        "syncTime": "",
        "syncCount": 0,
        "stores": {},
        "latestData": null
    };
    let _syncing = false;
    let _lastSync = 0;
    let _cooldownUntil = {};
    let _lastStoreData = {};
    let _lastOkSlot = {};
    let _retrySlot = "";
    let _pool = {};
    for (const key of SHOP_KEYS) {
        _cooldownUntil[key] = 0;
        _lastStoreData[key] = null;
        _lastOkSlot[key] = '';
        _pool[key] = Object.create(null);
        state.stores[key] = { ok: false, queried: false, name: SHOP_NAMES[key], count: 0, error: '', note: '' };
    }
    return { runShopStatAuto, restoreShopStat, getShopStatState, getShopChanges, clearShopChanges, clearShopPool, getShopPool, triggerShopSync, triggerRefreshOne, isSyncing: () => _syncing };
}
