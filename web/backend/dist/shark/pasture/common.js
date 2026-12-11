export function common({ timestamp, utils, logger }) {
    const attrCache = new Map();
    function newModuleState() {
        return {
            running: false, // 是否执行中（防重入）
            lastTime: 0, // 上次执行完成本地秒
            ok: null, // 上次执行结果 true成功 false失败 null未跑过
            summary: '尚未执行', // 内容信息（面板展示的一句话摘要）
            logs: [], // 运行日志（最近100条，[HH:MM:SS] 前缀）
            direction: '', // 失败原因
            nextTime: 0, // 早于间隔门控的下一次执行时间（0=不提前；落地/成熟预约用）
        };
    }
    function slog(state, msg, isError = false) {
        const t = new Date(timestamp() * 1000);
        const z = (n) => String(n).padStart(2, '0');
        state.logs.push(`[${z(t.getHours())}:${z(t.getMinutes())}:${z(t.getSeconds())}] ${msg}`);
        if (state.logs.length > 100)
            state.logs.shift();
        if (isError)
            logger.error(msg);
        else
            logger.log(msg);
    }
    function idList(str) {
        return String(str || '')
            .split(/[^0-9]+/)
            .filter((s) => s !== '')
            .map(Number);
    }
    async function getAnimalAttr(cId) {
        const key = String(cId);
        if (attrCache.has(key))
            return attrCache.get(key);
        const el = await utils.getXmlConfigElement('config_mc_animal_info', 'main', 'animals', { id: key });
        if (el)
            attrCache.set(key, el);
        return el;
    }
    async function getAnimalName(cId) {
        try {
            const el = await getAnimalAttr(cId);
            if (el && el.attributes && el.attributes.name)
                return el.attributes.name;
        }
        catch (e) { /* 配置读取失败用兜底名 */ }
        return `动物(${cId})`;
    }
    async function getJsonCfg(...args) {
        const raw = await utils.getJsonConfigElement(...args);
        if (typeof raw === 'string') {
            try {
                return JSON.parse(raw);
            }
            catch (e) {
                return null;
            }
        }
        return raw;
    }
    function gateWait(st, intervalMin) {
        const intervalSec = (Number(intervalMin) || 10) * 60;
        if (st.nextTime && timestamp() < st.nextTime)
            return st.nextTime - timestamp();
        if (st.lastTime && timestamp() - st.lastTime < intervalSec)
            return intervalSec - (timestamp() - st.lastTime);
        return 0;
    }
    return { newModuleState, slog, idList, getAnimalAttr, getAnimalName, getJsonCfg, gateWait };
}
