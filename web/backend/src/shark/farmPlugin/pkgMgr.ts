// @ts-nocheck
// 原包 pkgMgr.jsc 的函数文本与模块初始化常量。每个账号独立创建状态。
export function pkgMgrModule(modules) {
    const { player, logger, delay, time, utils } = modules.shark;
    const { ncApi } = modules.ncApi;
    function pushLog(message) {
        state.logs.unshift(`[${time.getString(time.getTime())}] ${message}`);
        if (state.logs.length > 50)
            state.logs.length = 50;
        logger.log(`[包裹管理] ${message}`);
    }
    async function queryPkgs() {
        const data = await ncApi.multipkgIndex();
        if (data?.ecode !== 0 || !Array.isArray(data.item))
            return null;
        return data.item.map((e) => ({ id: Number(e.id) || 0, num: Number(e.num ?? 0) || 0, name: pkgName(Number(e.id)) }));
    }
    async function openPkg(id, num) {
        const data = await ncApi.multipkgUse(id, num);
        if (data?.ecode !== 0) {
            pushLog(`打开[${pkgName(id)}]失败: ${data?.direction || `ecode=${data?.ecode}`}`);
            return null;
        }
        if (Array.isArray(data.pkg) && data.pkg.length > 0) {
            return await utils.convertPkgToStr(data.pkg);
        }
        return typeof data.s === 'string' && data.s.length > 0 ? data.s : '';
    }
    async function checkAndOpen(trigger) {
        if (state.running)
            return;
        state.running = true;
        try {
            const list = await queryPkgs();
            if (list === null) {
                pushLog(`[${trigger}]查询包裹数量失败`);
                return;
            }
            state.items = list;
            state.lastQueryAt = time.getTime();
            const ids = (player.rule.pkg_ids || []).map(Number).filter((v) => v > 0);
            const targets = list.filter((item) => ids.includes(item.id) && item.num > 0);
            if (targets.length === 0) {
                pushLog(`[${trigger}]查询完成，勾选的包裹数量均为0，无需打开`);
                return;
            }
            let opened = 0;
            for (const target of targets) {
                const reward = await openPkg(target.id, target.num);
                if (reward === null)
                    continue;
                opened += target.num;
                pushLog(`[${trigger}]打开包裹[${target.name}]x${target.num}${reward ? `，获得[${reward}]` : ''}`);
                state.lastOpenAt = time.getTime();
                await delay(1);
            }
            state.totalOpened += opened;
            state.lastResult = `本次开启${opened}个包裹`;
            pushLog(`[${trigger}]本轮完成：开启${opened}个包裹`);
        }
        catch (e) {
            pushLog(`运行异常: ${(e && e.message) || e}`);
        }
        finally {
            state.running = false;
        }
    }
    async function queryOnly() {
        if (state.running)
            return { ok: false, msg: '正在运行中，请稍后再试' };
        const list = await queryPkgs();
        if (list === null)
            return { ok: false, msg: '查询包裹数量失败' };
        state.items = list;
        state.lastQueryAt = time.getTime();
        const total = list.reduce((s, i) => s + i.num, 0);
        return { ok: true, msg: `共${list.length}种包裹，合计${total}个` };
    }
    function triggerOpen() {
        if (state.running)
            return '正在运行中，请稍后再试';
        checkAndOpen('手动');
        return undefined;
    }
    function intervalMinutes() {
        const r = player.rule;
        let h = Number(r.pkg_interval_hour);
        if (!(Number.isFinite(h) && h > 0)) {
            const m = Number(r.pkg_interval);
            h = Number.isFinite(m) && m > 0 ? m / 60 : 24;
        }
        return Math.max(1, Math.round(h)) * 60;
    }
    function getPkgState() {
        const autoOpen = player.rule.pkg_auto_open === true;
        return {
            running: state.running,
            items: [...state.items],
            logs: state.logs.slice(0, 10),
            lastQuery: state.lastQueryAt > 0 ? time.getString(state.lastQueryAt) : '-',
            lastOpen: state.lastOpenAt > 0 ? time.getString(state.lastOpenAt) : '-',
            totalOpened: state.totalOpened,
            lastResult: state.lastResult,
            autoOpen,
            intervalHour: intervalMinutes() / 60,
        };
    }
    async function runPkgAuto() {
        const rule = player.rule;
        if (rule.pkg_auto_open !== true) {
            state.lastAutoRun = 0;
            return;
        }
        const now = time.getTime();
        if (state.lastAutoRun && now - state.lastAutoRun < intervalMinutes() * 60)
            return;
        state.lastAutoRun = now;
        if (state.running)
            return;
        await checkAndOpen('自动');
    }
    let PKG_NAMES = {
        "31": "铂金红包",
        "105": "神兽材料随机包",
        "171": "应龙包裹"
    };
    let pkgName = (id) => PKG_NAMES[id] || `包裹${id}`;
    let state = {
        "running": false,
        "items": [],
        "logs": [],
        "lastQueryAt": 0,
        "lastOpenAt": 0,
        "totalOpened": 0,
        "lastResult": "",
        "lastAutoRun": 0
    };
    return { runPkgAuto, getPkgState, queryOnly, triggerOpen, isOpening: () => state.running, resetClock: () => { state.lastAutoRun = 0; } };
}
