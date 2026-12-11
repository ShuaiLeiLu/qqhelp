export const CROP_NAME_MAP = {
    1: '普通经验果实',
    2: '中级经验果实',
    3: '高级经验果实',
    4: '普通体力果实',
    5: '中级体力果实',
    6: '高级体力果实',
    7: '特级经验果实',
    8: '特级体力果实',
    9: '普通洗练果实',
    10: '中级洗练果实',
    11: '高级洗练果实',
    12: '速度果实',
    14: '天命果实',
    15: '玄元果实',
    16: '高级玄元果实',
};
export const SEED_TYPE_INFO = {
    exp_normal: { key: 'exp_normal', id: 1, name: '普通经验果实', buyId: 1, canBuy: true },
    exp_mid: { key: 'exp_mid', id: 2, name: '中级经验果实', buyId: 2, canBuy: false },
    exp_high: { key: 'exp_high', id: 3, name: '高级经验果实', buyId: 3, canBuy: false },
    exp_super: { key: 'exp_super', id: 7, name: '特级经验果实', buyId: 7, canBuy: false },
    stamina_normal: { key: 'stamina_normal', id: 4, name: '普通体力果实', buyId: 4, canBuy: true },
    stamina_mid: { key: 'stamina_mid', id: 5, name: '中级体力果实', buyId: 5, canBuy: false },
    stamina_high: { key: 'stamina_high', id: 6, name: '高级体力果实', buyId: 6, canBuy: false },
    stamina_super: { key: 'stamina_super', id: 8, name: '特级体力果实', buyId: 8, canBuy: false },
    refine_normal: { key: 'refine_normal', id: 9, name: '普通洗练果实', buyId: 9, canBuy: true },
    refine_mid: { key: 'refine_mid', id: 10, name: '中级洗练果实', buyId: 10, canBuy: false },
    refine_high: { key: 'refine_high', id: 11, name: '高级洗练果实', buyId: 11, canBuy: false },
    speed: { key: 'speed', id: 12, name: '速度果实', buyId: 12, canBuy: false },
    destiny: { key: 'destiny', id: 14, name: '天命果实', buyId: 14, canBuy: false },
    xuanyuan: { key: 'xuanyuan', id: 15, name: '玄元果实' },
    adv_xuanyuan: { key: 'adv_xuanyuan', id: 16, name: '高级玄元果实' },
};
export const PRIORITY_SEED_KEYS = [
    'exp_mid',
    'exp_high',
    'exp_super',
    'stamina_mid',
    'stamina_high',
    'stamina_super',
    'refine_mid',
    'refine_high',
    'speed',
    'destiny',
];
export const CROP_TYPE_MAP = {
    exp_all: [1, 2, 3, 7],
    stamina_all: [4, 5, 6, 8],
    refine_all: [9, 10, 11],
    exp_normal: [1],
    exp_mid: [2],
    exp_high: [3],
    exp_super: [7],
    stamina_normal: [4],
    stamina_mid: [5],
    stamina_high: [6],
    stamina_super: [8],
    refine_normal: [9],
    refine_mid: [10],
    refine_high: [11],
    speed: [12],
    destiny: [14],
    xuanyuan: [15],
    adv_xuanyuan: [16],
};
export const LAND_LEVEL_BOOST = {
    0: { name: '普通土地', boostMinutes: 0 },
    1: { name: '红土地', boostMinutes: 30 },
    2: { name: '紫土地', boostMinutes: 60 },
    3: { name: '金土地', boostMinutes: 120 },
    4: { name: '5级玄土', boostMinutes: 180 },
    5: { name: '6级玄土', boostMinutes: 240 },
};
export const LAND_SCORE_BONUS = { 0: 0, 1: 1, 2: 2, 3: 3, 4: 4, 5: 5 };
export const HIGH_LAND_THRESHOLD = 4;
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const rec = (v) => v && typeof v === 'object' ? v : {};
const num = (v) => {
    const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
    return Number.isFinite(n) ? n : 0;
};
const stateByAccount = new Map();
function getAcctState(key) {
    let s = stateByAccount.get(key);
    if (!s) {
        s = {
            greenTeaCount: 0,
            greenTeaUpdatedAt: 0,
            week: 1,
            period: 1,
            dailyAdvDate: '',
            dailyAdvCount: 0,
            periodSkip: {},
            weekSkip: {},
        };
        stateByAccount.set(key, s);
    }
    const today = getTodayStr();
    if (s.dailyAdvDate !== today) {
        s.dailyAdvDate = today;
        s.dailyAdvCount = 0;
    }
    return s;
}
function getTodayStr() {
    const d = new Date();
    return `${d.getFullYear()}-${String(d.getMonth() + 1).padStart(2, '0')}-${String(d.getDate()).padStart(2, '0')}`;
}
function getDayInWeek() {
    return (new Date().getDay() - 4 + 7) % 7;
}
function getRemainingDays() {
    return (4 - new Date().getDay() + 7) % 7 || 7;
}
export function dayScore(n, bonus) {
    const full = 5 + bonus;
    const s60 = Math.floor(full * 0.6);
    const s20 = Math.floor(full * 0.2);
    const n1 = Math.min(n, 21);
    const n2 = Math.min(Math.max(n - 21, 0), 20);
    const n3 = Math.min(Math.max(n - 41, 0), 20);
    return n1 * full + n2 * s60 + n3 * s20;
}
export function calcAutoDailyCommon(remainScore, remainDays, bonus, buffer) {
    if (remainScore <= 0 || remainDays <= 0)
        return 0;
    const needScore = remainScore * buffer;
    for (let n = 1; n <= 61; n++) {
        if (remainDays * dayScore(n, bonus) >= needScore)
            return n;
    }
    return 61;
}
export function calculateGrowthDuration(landLevel, cropId) {
    const isHigh = cropId > 6;
    const base = isHigh ? 28800 : 21600;
    const boostMin = LAND_LEVEL_BOOST[Math.floor(landLevel)]?.boostMinutes || 0;
    return Math.max(base - boostMin * 60, 60);
}
function getMatureTimestamp(plantTime, landLevel, cropId) {
    return plantTime > 0 ? plantTime + calculateGrowthDuration(landLevel, cropId) : Date.now() / 1000;
}
function parseCsvList(raw) {
    return String(raw || '')
        .split(/[,，;；\s]+/)
        .map((s) => s.trim())
        .filter(Boolean);
}
function parseWeekPlan(raw) {
    const parts = String(raw || '')
        .split(/[,，]+/)
        .map((s) => s.trim())
        .filter((s) => s.length > 0);
    if (parts.length !== 7)
        return null;
    const nums = parts.map((p) => parseInt(p, 10));
    if (nums.some((n) => !Number.isFinite(n) || n < 0))
        return null;
    return nums;
}
function parseScoreTargets(raw) {
    const parts = String(raw || '')
        .split(/[,，]+/)
        .map((s) => s.trim())
        .filter((s) => s.length > 0);
    if (parts.length !== 4)
        return [1000, 1000, 1000, 1000];
    return parts.map((p) => {
        const n = parseInt(p, 10);
        return Number.isFinite(n) && n >= 0 ? n : 1000;
    });
}
function isDisabled(ctx, key) {
    const list = ctx.farm.mpPlantDisabledSeeds || [];
    return list.includes(key);
}
function isMatureSpecified(ctx, key) {
    const list = ctx.farm.mpPlantMatureSpecifyCrop || [];
    if (list.length === 0)
        return false;
    const cropId = SEED_TYPE_INFO[key]?.id;
    if (!cropId)
        return false;
    for (const t of list) {
        if (!t)
            continue;
        if (t === key)
            return true;
        if (CROP_TYPE_MAP[t]?.includes(cropId))
            return true;
    }
    return false;
}
function chooseLand(landData, topOnly) {
    if (!landData.length)
        return { error: '没有土地' };
    const pool = topOnly
        ? (() => {
            const maxLv = Math.max(...landData.map((l) => l.level));
            return landData.filter((l) => l.level === maxLv);
        })()
        : (() => {
            const high = landData.filter((l) => l.level >= HIGH_LAND_THRESHOLD);
            return high.length > 0 ? high : landData;
        })();
    const empty = pool.filter((l) => !l.crop_id || l.crop_id === 0);
    if (empty.length > 0)
        return { landId: empty[0].landid, needMature: false };
    const sorted = [...pool].sort((a, b) => getMatureTimestamp(a.plantTime, a.level, a.crop_id) - getMatureTimestamp(b.plantTime, b.level, b.crop_id));
    const earliest = sorted[0];
    const earliestTs = getMatureTimestamp(earliest.plantTime, earliest.level, earliest.crop_id);
    const today23 = new Date();
    today23.setHours(23, 0, 0, 0);
    if (earliestTs < today23.getTime() / 1000) {
        return { needWait: true, waitSec: Math.max(60, Math.ceil(earliestTs - Date.now() / 1000)), landId: earliest.landid };
    }
    return { landId: earliest.landid, needMature: true };
}
/** 查询玄元当前周/日积分与绿液数量 */
export async function queryMagicPlantOverview(ctx) {
    const uIdx = ctx.uId || ctx.qq;
    const [rPool, rXy, rGt] = await Promise.all([
        ctx.cgi.callShark('nc', 'magicquery', { act: '2010058' }),
        ctx.cgi.callShark('nc', 'magicquery?act=2309001', {}),
        ctx.cgi.callShark('nc', 'magicquery', {
            act: '2010118',
            uinY: ctx.qq,
            uIdx,
            farmTime: Math.floor(Date.now() / 1000),
            appid: 353,
            version: '0.1.430.0',
        }),
    ]);
    if (rPool.authExpired || rXy.authExpired || rGt.authExpired) {
        ctx.onAuthExpired(rPool.authExpired ? rPool.message : rXy.authExpired ? rXy.message : rGt.message);
        return { ok: false, authExpired: true, weekscore: 0, daycount: 0, dayscore: 0, greenTea: 0, emptyLands: 0, totalLands: 0, xyStock: 0, advXyStock: 0 };
    }
    const dp = rec(rPool.data);
    const dxy = rec(rXy.data);
    const dgt = rec(rGt.data);
    const lands = Array.isArray(dp.land) ? dp.land.map((x) => rec(x)) : [];
    const crops = Array.isArray(dp.crop) ? dp.crop.map((x) => rec(x)) : [];
    const xyStock = num(crops.find((c) => num(c.crop_id) === 15)?.seed_num);
    const advXyStock = num(crops.find((c) => num(c.crop_id) === 16)?.seed_num);
    const gt = num(dgt.vt2537);
    const acct = getAcctState(uIdx);
    if (num(dgt.ecode) === 0 && typeof dgt.vt2537 === 'number') {
        acct.greenTeaCount = gt;
        acct.greenTeaUpdatedAt = Date.now();
    }
    return {
        ok: num(dp.ecode) === 0 || rPool.ok,
        weekscore: num(dxy.weekscore),
        daycount: num(dxy.daycount),
        dayscore: num(dxy.dayscore),
        greenTea: gt,
        emptyLands: lands.filter((l) => num(l.landid) > 0 && num(l.crop_id) === 0).length,
        totalLands: lands.length,
        xyStock,
        advXyStock,
    };
}
/** 领取玄元日常(5/10/15)与周积分(500/800/1200/1400/1600)全部达标奖励 */
export async function claimXuanyuanRewards(ctx) {
    let actions = 0;
    const rInfo = await ctx.cgi.callShark('nc', 'magicquery?act=2309001', {});
    actions++;
    if (rInfo.authExpired) {
        ctx.onAuthExpired(rInfo.message);
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    const d = rec(rInfo.data);
    const daycount = num(d.daycount);
    const weekscore = num(d.weekscore);
    const dayStr = String(d.dayaward ?? '');
    const scoreStr = String(d.scoreaward ?? '');
    let dailyClaimed = 0;
    const dailyThresholds = [5, 10, 15];
    for (let i = 0; i < dailyThresholds.length; i++) {
        const id = i + 1;
        const already = dayStr.includes('1'.repeat(id));
        if (daycount >= dailyThresholds[i] && !already) {
            const r = await ctx.cgi.callShark('nc', 'magicexchange?act=2309004', { id });
            actions++;
            if (r.authExpired) {
                ctx.onAuthExpired(r.message);
                return { ok: false, authExpired: true, actions, summary: '授权已过期' };
            }
            if (num(rec(r.data).ecode) === 0)
                dailyClaimed++;
            await sleep(300);
        }
    }
    let scoreClaimed = 0;
    const scoreLevels = [500, 800, 1200, 1400, 1600];
    for (let i = 0; i < scoreLevels.length; i++) {
        const id = i + 1;
        const already = scoreStr.includes('1'.repeat(id));
        if (weekscore >= scoreLevels[i] && !already) {
            const r = await ctx.cgi.callShark('nc', 'magicexchange?act=2309002', { id });
            actions++;
            if (r.authExpired) {
                ctx.onAuthExpired(r.message);
                return { ok: false, authExpired: true, actions, summary: '授权已过期' };
            }
            if (num(rec(r.data).ecode) === 0)
                scoreClaimed++;
            await sleep(300);
        }
    }
    const summary = `周分${weekscore}/今日${daycount}颗 · 领日常+${dailyClaimed}/积分+${scoreClaimed}`;
    ctx.log('farm', `[魔法池玄元奖励] ${summary}`);
    ctx.noteAction('玄元奖励');
    return { ok: true, actions, summary };
}
/** 完整执行一轮魔法池种植（1:1 还原 魔法池种植[柠檬]@1.0.3 mainLoop） */
export async function runMagicPoolPlantRound(ctx) {
    const uIdx = ctx.uId || ctx.qq;
    const acct = getAcctState(uIdx);
    let actions = 0;
    const notes = [];
    let landList = [];
    let cropList = [];
    let rankData = {
        weekscore: 0,
        daycount: 0,
        dayscore: 0,
        dayaward: '',
        scoreaward: '',
        userrank: 0,
        lastrank: 0,
    };
    const refreshLands = async () => {
        const r = await ctx.cgi.callShark('nc', 'magicquery', { act: '2010058' });
        actions++;
        if (r.authExpired) {
            ctx.onAuthExpired(r.message);
            return false;
        }
        const d = rec(r.data);
        landList = (Array.isArray(d.land) ? d.land : [])
            .filter((x) => Boolean(x && typeof x === 'object'))
            .map((l) => ({
            landid: num(l.landid),
            level: num(l.level),
            crop_id: num(l.crop_id),
            plantTime: num(l.plantTime),
        }));
        cropList = (Array.isArray(d.crop) ? d.crop : [])
            .filter((x) => Boolean(x && typeof x === 'object'))
            .map((c) => ({
            crop_id: num(c.crop_id),
            seed_num: num(c.seed_num),
            crop_num: num(c.crop_num),
        }));
        return true;
    };
    const fetchXuanyuan = async () => {
        const r = await ctx.cgi.callShark('nc', 'magicquery?act=2309001', {});
        actions++;
        if (r.authExpired) {
            ctx.onAuthExpired(r.message);
            return false;
        }
        const d = rec(r.data);
        rankData = {
            weekscore: num(d.weekscore),
            daycount: num(d.daycount),
            dayscore: num(d.dayscore),
            dayaward: String(d.dayaward ?? ''),
            scoreaward: String(d.scoreaward ?? ''),
            userrank: num(d.userrank),
            lastrank: num(d.lastrank),
        };
        return true;
    };
    const fetchGreenTea = async (force = false) => {
        if (!force && Date.now() - acct.greenTeaUpdatedAt < 60_000)
            return acct.greenTeaCount;
        const r = await ctx.cgi.callShark('nc', 'magicquery', {
            act: '2010118',
            uinY: ctx.qq,
            uIdx,
            farmTime: Math.floor(Date.now() / 1000),
            appid: 353,
            version: '0.1.430.0',
        });
        actions++;
        if (r.authExpired) {
            ctx.onAuthExpired(r.message);
            return -1;
        }
        const d = rec(r.data);
        if (num(d.ecode) === 0 && typeof d.vt2537 === 'number') {
            acct.greenTeaCount = num(d.vt2537);
            acct.greenTeaUpdatedAt = Date.now();
        }
        return acct.greenTeaCount;
    };
    const clearLandLocal = (landId) => {
        const l = landList.find((x) => x.landid === landId);
        if (l) {
            l.crop_id = 0;
            l.plantTime = 0;
        }
    };
    const plantSingle = async (seed, landId) => {
        const r = await ctx.cgi.callShark('nc', 'magicexchange', {
            act: '2010002',
            type: 1,
            crop_id: seed.id,
            landid: landId,
            appid: 353,
        });
        actions++;
        if (r.authExpired) {
            ctx.onAuthExpired(r.message);
            return false;
        }
        if (num(rec(r.data).ecode) === 0) {
            await refreshLands();
            return true;
        }
        return false;
    };
    const buySeed = async (seed) => {
        if (!seed.canBuy || !seed.buyId)
            return false;
        const r = await ctx.cgi.callShark('nc', 'magicexchange', {
            act: '2010012',
            num: 36,
            id: seed.buyId,
        });
        actions++;
        if (r.authExpired) {
            ctx.onAuthExpired(r.message);
            return false;
        }
        if (num(rec(r.data).ecode) === 0) {
            await refreshLands();
            notes.push(`购${seed.name}×36`);
            return true;
        }
        return false;
    };
    const plantAndInstant = async (seed, isXuanyuan) => {
        if (isDisabled(ctx, seed.key))
            return { ok: false };
        const perSeed = Math.max(1, num(ctx.farm.mpPlantGreenTeaPerSeed) || 1);
        const reqGt = ctx.farm.mpPlantXuanyuanRequireGreenTea !== false;
        if (reqGt) {
            let gt = acct.greenTeaCount;
            if (gt < perSeed)
                gt = await fetchGreenTea(true);
            if (gt < perSeed)
                return { ok: false };
        }
        const choice = chooseLand(landList, isXuanyuan);
        if (choice.error || !choice.landId)
            return { ok: false };
        if (choice.needWait)
            return { ok: false, wait: true };
        const landId = choice.landId;
        const landtype = isXuanyuan ? 1 : 2;
        if (choice.needMature) {
            if (reqGt && acct.greenTeaCount < perSeed) {
                const gt = await fetchGreenTea(true);
                if (gt < perSeed)
                    return { ok: false };
            }
            const mRes = await ctx.cgi.callShark('nc', 'magicexchange?act=2010009', {
                landtype,
                type: 2,
                landid: landId,
            });
            actions++;
            if (mRes.authExpired || num(rec(mRes.data).ecode) !== 0)
                return { ok: false };
            await ctx.cgi.callShark('nc', 'magicexchange', { act: '2010003', landid: landId });
            actions++;
            if (reqGt)
                acct.greenTeaCount = Math.max(0, acct.greenTeaCount - perSeed);
            clearLandLocal(landId);
        }
        const pOk = await plantSingle(seed, landId);
        if (!pOk)
            return { ok: false };
        const m2 = await ctx.cgi.callShark('nc', 'magicexchange?act=2010009', {
            landtype,
            type: 2,
            landid: landId,
        });
        actions++;
        if (m2.authExpired || num(rec(m2.data).ecode) !== 0)
            return { ok: false };
        await ctx.cgi.callShark('nc', 'magicexchange', { act: '2010003', landid: landId });
        actions++;
        clearLandLocal(landId);
        if (reqGt)
            acct.greenTeaCount = Math.max(0, acct.greenTeaCount - perSeed);
        if (seed.key === 'adv_xuanyuan')
            acct.dailyAdvCount++;
        if (isXuanyuan)
            await fetchXuanyuan();
        return { ok: true };
    };
    // 1. 收获成熟作物（支持延迟秒数，上限 10s 防止单次动作卡顿）
    const delaySec = Math.min(10, Math.max(0, num(ctx.farm.mpPlantHarvestDelay)));
    if (delaySec > 0)
        await sleep(delaySec * 1000);
    const rHarv = await ctx.cgi.callShark('nc', 'magicexchange', { act: '2010003' });
    actions++;
    if (rHarv.authExpired) {
        ctx.onAuthExpired(rHarv.message);
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    const harvItems = Array.isArray(rec(rHarv.data).harvest) ? rec(rHarv.data).harvest : [];
    if (num(rec(rHarv.data).ecode) === 0 && harvItems.length > 0) {
        notes.push(`收获${harvItems.length}项`);
        ctx.log('farm', `[魔法池种植] 收获成功: [${harvItems.map((h) => `${CROP_NAME_MAP[num(h.crop_id)] || num(h.crop_id)}x${num(h.add)}`).join(',')}]`);
    }
    // 2. 拉取土地、玄元信息、周信息、绿液
    if (!(await refreshLands()))
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (!(await fetchXuanyuan()))
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    const rWeek = await ctx.cgi.callShark('nc', 'query?act=2250001', {});
    actions++;
    if (rWeek.authExpired) {
        ctx.onAuthExpired(rWeek.message);
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    const w = num(rec(rWeek.data).week);
    if (num(rec(rWeek.data).ecode) === 0 && w > 0) {
        if (acct.week > 1 && w === 1)
            acct.period += 1;
        acct.week = w;
    }
    if ((await fetchGreenTea(true)) < 0)
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    // 3. 玄元种植（mode: 0=关闭, 1=自动模式, 2=手动排期模式）
    const xyMode = num(ctx.farm.mpPlantXuanyuanMode);
    if (xyMode === 1) {
        const target = num(ctx.farm.mpPlantScoreTarget);
        const remainScore = target - rankData.weekscore;
        if (target > 0 && remainScore > 0) {
            const remainDays = getRemainingDays();
            const maxLv = landList.length ? Math.max(...landList.map((l) => l.level)) : 0;
            const bonus = LAND_SCORE_BONUS[maxLv] ?? 0;
            const buffer = Number(ctx.farm.mpPlantTargetBuffer) || 1.1;
            const perDay = calcAutoDailyCommon(remainScore, remainDays, bonus, buffer);
            const commonStock = cropList.find((c) => c.crop_id === 15)?.seed_num || 0;
            const advStock = ctx.farm.mpPlantUseAdvSeed ? cropList.find((c) => c.crop_id === 16)?.seed_num || 0 : 0;
            let commonNeed = Math.min(perDay, commonStock);
            if (ctx.farm.mpPlantXuanyuanRequireGreenTea !== false) {
                const per = Math.max(1, num(ctx.farm.mpPlantGreenTeaPerSeed) || 1);
                commonNeed = Math.min(commonNeed, Math.floor(acct.greenTeaCount / per));
            }
            const commonToday = Math.max(0, rankData.daycount - acct.dailyAdvCount);
            const needCommon = Math.max(0, commonNeed - commonToday);
            let planted = 0;
            for (let i = 0; i < needCommon; i++) {
                const res = await plantAndInstant(SEED_TYPE_INFO.xuanyuan, true);
                if (!res.ok)
                    break;
                planted++;
                await sleep(500);
            }
            if (planted > 0)
                notes.push(`自动玄元×${planted}`);
            const finalCommon = Math.max(0, rankData.daycount - acct.dailyAdvCount);
            if (ctx.farm.mpPlantUseAdvSeed && advStock > 0 && finalCommon >= 21) {
                const weekExpected = rankData.weekscore + remainDays * dayScore(commonNeed, bonus);
                if (weekExpected < target) {
                    const advPerDay = Math.ceil((target - weekExpected) / remainDays / (10 + bonus));
                    const advNeed = Math.min(Math.max(advPerDay, 0), advStock);
                    let advPlanted = 0;
                    for (let i = 0; i < advNeed; i++) {
                        const res = await plantAndInstant(SEED_TYPE_INFO.adv_xuanyuan, true);
                        if (!res.ok)
                            break;
                        advPlanted++;
                        await sleep(500);
                    }
                    if (advPlanted > 0)
                        notes.push(`自动高玄×${advPlanted}`);
                }
            }
        }
    }
    else if (xyMode === 2) {
        const skip = num(ctx.farm.mpPlantSkipPeriods);
        const isSkip = skip > 0 && Math.floor((acct.period - 1) / (skip + 1)) % 2 === 1;
        const dayInWeek = getDayInWeek();
        const weekInPeriod = Math.min(4, Math.max(1, acct.week));
        const commonStock = cropList.find((c) => c.crop_id === 15)?.seed_num || 0;
        let blocked = isSkip;
        const pTh = num(ctx.farm.mpPlantPeriodSeedThreshold);
        if (!blocked && pTh > 0) {
            if (weekInPeriod === 1 && dayInWeek === 0 && commonStock < pTh)
                acct.periodSkip[acct.period] = true;
            if (acct.periodSkip[acct.period])
                blocked = true;
        }
        const wTh = num(ctx.farm.mpPlantWeekSeedThreshold);
        if (!blocked && wTh > 0) {
            if (dayInWeek === 0 && commonStock < wTh)
                acct.weekSkip[weekInPeriod] = true;
            if (acct.weekSkip[weekInPeriod])
                blocked = true;
        }
        if (!blocked) {
            const plans = [
                ctx.farm.mpPlantPlanWeek1,
                ctx.farm.mpPlantPlanWeek2,
                ctx.farm.mpPlantPlanWeek3,
                ctx.farm.mpPlantPlanWeek4,
            ];
            const plan = parseWeekPlan(plans[weekInPeriod - 1] || '');
            const targets = parseScoreTargets(ctx.farm.mpPlantPlanScoreTarget || '');
            const weekTarget = targets[weekInPeriod - 1] ?? 1000;
            const todayCount = plan ? plan[dayInWeek] || 0 : 0;
            if (todayCount > 0 && rankData.weekscore < weekTarget) {
                const commonToday = Math.max(0, rankData.daycount - acct.dailyAdvCount);
                const actualNeed = Math.max(0, todayCount - commonToday);
                let planted = 0;
                for (let i = 0; i < actualNeed; i++) {
                    const res = await plantAndInstant(SEED_TYPE_INFO.xuanyuan, true);
                    if (!res.ok)
                        break;
                    planted++;
                    await sleep(500);
                }
                if (planted > 0)
                    notes.push(`排期玄元×${planted}`);
                const finalCommon = Math.max(0, rankData.daycount - acct.dailyAdvCount);
                const advDays = parseCsvList(ctx.farm.mpPlantAdvSeedDays || '').map((x) => parseInt(x, 10));
                const dayAllowed = advDays.length === 0 || advDays.includes(dayInWeek);
                if (ctx.farm.mpPlantUseAdvSeed &&
                    todayCount > (num(ctx.farm.mpPlantAdvSeedThreshold) || 21) &&
                    finalCommon >= 21 &&
                    dayAllowed) {
                    const advRes = await plantAndInstant(SEED_TYPE_INFO.adv_xuanyuan, true);
                    if (advRes.ok)
                        notes.push('排期高玄×1');
                }
            }
        }
    }
    // 4. 自动领取玄元奖励
    if (ctx.farm.mpPlantAutoGetRewards) {
        const rw = await claimXuanyuanRewards(ctx);
        actions += rw.actions;
        if (rw.authExpired)
            return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    // 5. 优先级种植 & 普通三件套土地分配
    await refreshLands();
    const buildPicker = () => {
        const empty = landList.filter((l) => l.landid > 0 && l.crop_id === 0).map((l) => l.landid);
        const lvMap = new Map(landList.map((l) => [l.landid, l.level]));
        return {
            remaining: [...empty],
            pick() {
                const idx = this.remaining.findIndex((id) => (lvMap.get(id) ?? 0) < HIGH_LAND_THRESHOLD);
                if (idx >= 0)
                    return this.remaining.splice(idx, 1)[0];
                return this.remaining.shift() ?? null;
            },
        };
    };
    const priorityList = (ctx.farm.mpPlantPriority || []).filter((k) => PRIORITY_SEED_KEYS.includes(k));
    const unlimited = ctx.farm.mpPlantCountUnlimited !== false;
    let totalNormalPlanted = 0;
    for (const key of Array.from(new Set(priorityList))) {
        if (isDisabled(ctx, key))
            continue;
        const seed = SEED_TYPE_INFO[key];
        if (!seed)
            continue;
        if (isMatureSpecified(ctx, key)) {
            const maxAvail = unlimited ? 999 : 1;
            let planted = 0;
            while (planted < maxAvail) {
                const stock = cropList.find((c) => c.crop_id === seed.id)?.seed_num || 0;
                if (stock <= 0)
                    break;
                const r = await plantAndInstant(seed, false);
                if (!r.ok)
                    break;
                planted++;
                await sleep(400);
            }
            if (planted > 0)
                notes.push(`${seed.name}秒熟×${planted}`);
        }
        else {
            const picker = buildPicker();
            while (picker.remaining.length > 0) {
                const stock = cropList.find((c) => c.crop_id === seed.id)?.seed_num || 0;
                if (stock <= 0)
                    break;
                const landId = picker.pick();
                if (!landId)
                    break;
                const ok = await plantSingle(seed, landId);
                if (!ok)
                    break;
                totalNormalPlanted++;
                await sleep(300);
            }
        }
    }
    // 普通三件套土地分配
    await refreshLands();
    const allocs = [
        { key: 'exp_normal', count: num(ctx.farm.mpPlantAllocExpNormal), canBuy: Boolean(ctx.farm.mpPlantExpNormalBuy) },
        { key: 'stamina_normal', count: num(ctx.farm.mpPlantAllocStaminaNormal), canBuy: Boolean(ctx.farm.mpPlantStaminaNormalBuy) },
        { key: 'refine_normal', count: num(ctx.farm.mpPlantAllocRefineNormal), canBuy: Boolean(ctx.farm.mpPlantRefineNormalBuy) },
    ];
    const allocPicker = buildPicker();
    for (const a of allocs) {
        if (a.count <= 0 || isDisabled(ctx, a.key))
            continue;
        const seed = SEED_TYPE_INFO[a.key];
        if (!seed)
            continue;
        let planted = 0;
        let buyAttempted = false;
        while (planted < a.count) {
            const stock = cropList.find((c) => c.crop_id === seed.id)?.seed_num || 0;
            if (stock <= 0) {
                if (a.canBuy && !buyAttempted && (await buySeed(seed))) {
                    buyAttempted = true;
                    continue;
                }
                break;
            }
            if (isMatureSpecified(ctx, a.key)) {
                const r = await plantAndInstant(seed, false);
                if (!r.ok)
                    break;
                planted++;
            }
            else {
                const landId = allocPicker.pick();
                if (!landId)
                    break;
                if (!(await plantSingle(seed, landId)))
                    break;
                planted++;
                totalNormalPlanted++;
            }
            await sleep(300);
        }
    }
    if (totalNormalPlanted > 0)
        notes.push(`普通种植×${totalNormalPlanted}`);
    // 6. 按剩余比例秒熟指定普通作物
    await refreshLands();
    const ratio = num(ctx.farm.mpPlantMatureRemainRatio);
    const specList = (ctx.farm.mpPlantMatureSpecifyCrop || []).filter(Boolean);
    if (ratio > 0 && specList.length > 0) {
        const actualRatio = ratio / 100;
        const targets = new Set();
        for (const t of specList) {
            for (const cid of CROP_TYPE_MAP[t] || [])
                targets.add(cid);
        }
        let matured = 0;
        const nowSec = Date.now() / 1000;
        for (const land of landList) {
            if (!land.landid || land.crop_id === 0 || !targets.has(land.crop_id))
                continue;
            const dur = calculateGrowthDuration(land.level, land.crop_id);
            const remain = getMatureTimestamp(land.plantTime, land.level, land.crop_id) - nowSec;
            if (dur > 0 && remain > 0 && remain / dur > actualRatio) {
                const r = await ctx.cgi.callShark('nc', 'magicexchange', {
                    act: '2010009',
                    type: '2',
                    landtype: '2',
                    landid: land.landid,
                });
                actions++;
                if (r.authExpired)
                    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
                if (num(rec(r.data).ecode) === 0)
                    matured++;
            }
        }
        if (matured > 0)
            notes.push(`比例秒熟×${matured}`);
    }
    ctx.noteAction('魔法池种植');
    const summary = `绿液${acct.greenTeaCount} · 周分${rankData.weekscore} · ${notes.length ? notes.join(' · ') : '已巡检'}`;
    ctx.log('farm', `[魔法池种植] ${summary}`);
    return { ok: true, actions, summary };
}
