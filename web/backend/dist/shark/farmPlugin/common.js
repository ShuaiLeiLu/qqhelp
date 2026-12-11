// @ts-nocheck
// 原包 common.jsc 的函数文本与模块初始化常量。每个账号独立创建状态。
import { FarmGameDate as Date } from './gameDate.js';
export function commonModule(modules) {
    const { player, logger, utils, time } = modules.shark;
    function timestamp() {
        return time.getTime();
    }
    function fmtsec(sec) {
        sec = Math.max(0, Math.floor(Number(sec) || 0));
        const h = Math.floor(sec / 3600);
        const m = Math.floor((sec % 3600) / 60);
        const s = sec % 60;
        const parts = [];
        if (h)
            parts.push(`${h}小时`);
        if (m)
            parts.push(`${m}分`);
        if (s || parts.length === 0)
            parts.push(`${s}秒`);
        return parts.join('');
    }
    function getNextDayMS() {
        const d = new Date(timestamp() * 1000);
        d.setDate(d.getDate() + 1);
        d.setHours(0, 0, 0, 0);
        return d.getTime();
    }
    function isFarmVip() {
        return timestamp() < (player.farm_vip_expired || 0);
    }
    async function loadOtherConfig(key) {
        if (_cfgCache[key])
            return _cfgCache[key];
        if (typeof utils.getXmlConfigElement !== 'function') {
            throw new Error('宿主 utils 无 getXmlConfigElement');
        }
        const info = await utils.getXmlConfigElement('config_other', 'data', key);
        // CDATA 多为 { key: [...] } 自包装；内层 JSON 顶层 key 与段名【相同】时会被解包成数组，
        // 与段名【不同】时（如 waterPool 内层是 fish_info）保留包装对象。
        const parsed = JSON.parse(info.elements[0].cdata);
        const cfg = parsed && parsed[key] !== undefined ? parsed[key] : parsed;
        _cfgCache[key] = cfg;
        return cfg;
    }
    async function loadOtherConfigArray(key, innerKey) {
        const cfg = await loadOtherConfig(key);
        if (Array.isArray(cfg))
            return cfg;
        const arr = cfg ? cfg[innerKey || key] : null;
        return Array.isArray(arr) ? arr : [];
    }
    async function cropNameMap() {
        if (_nameMap)
            return _nameMap;
        const cfgs = await utils.getCropConfigs();
        _nameMap = {};
        for (const c of cfgs || [])
            _nameMap[c.id] = c.name;
        return _nameMap;
    }
    function newModuleState() {
        return { running: false, lastTime: 0, ok: null, summary: '尚未执行', logs: [], direction: '' };
    }
    function slog(state, msg, isError = false) {
        const t = new Date(timestamp() * 1000);
        const hh = String(t.getHours()).padStart(2, '0');
        const mm = String(t.getMinutes()).padStart(2, '0');
        const ss = String(t.getSeconds()).padStart(2, '0');
        state.logs.push(`[${hh}:${mm}:${ss}] ${msg}`);
        if (state.logs.length > 100)
            state.logs.shift();
        if (isError)
            logger.error(msg);
        else
            logger.log(msg);
    }
    function getRatings(level) {
        const rating = { ratingsLevel: 0, ratingsName: '', rewEx: 0 };
        if (level == 1 || level == 2)
            rating.ratingsLevel = 1;
        else if (level == 3 || level == 4)
            rating.ratingsLevel = 2;
        else
            rating.ratingsLevel = level - 2;
        rating.ratingsName = level == 2 || level == 4 ? '固定订单' : `${RATINGS_NAMES[rating.ratingsLevel] || 'L' + rating.ratingsLevel}订单`;
        rating.rewEx = rating.ratingsLevel * 10;
        return rating;
    }
    let YSJ_JGF_IDS = [
        1,
        3,
        4,
        5,
        7,
        10,
        11,
        13,
        14,
        15,
        16,
        17,
        19,
        21,
        22,
        23,
        27,
        29,
        33,
        34,
        35,
        37,
        38,
        39,
        42,
        47,
        48,
        49,
        51,
        53,
        54,
        55,
        56,
        57,
        58,
        60,
        61,
        68,
        70,
        72,
        74,
        75,
        76,
        77,
        78,
        79,
        80,
        83,
        84,
        85,
        86,
        87,
        89,
        90,
        95,
        97,
        98,
        210,
        211,
        212,
        228,
        251,
        253,
        266,
        268,
        302,
        304,
        305,
        308,
        413,
        747,
        966,
        969,
        1017,
        1018,
        1019,
        1038,
        1044,
        1050,
        1060,
        1471,
        1472,
        1475,
        1477
    ];
    let _cfgCache = {};
    let _nameMap = null;
    let RATINGS_NAMES = {
        "1": "村级",
        "2": "区级",
        "3": "市级",
        "4": "省级",
        "5": "国家级",
        "6": "洲际级",
        "7": "世界级"
    };
    return { timestamp, slog, getNextDayMS, isFarmVip, fmtsec, loadOtherConfig, loadOtherConfigArray, cropNameMap, YSJ_JGF_IDS };
}
