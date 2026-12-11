export const MINER_SLOT_ORDER = [0, 1, 2, 3, 4, 5, 6, 7];
export const MINER_SLOT_NAMES = [
    '矿工帽', '矿工服', '矿工包', '矿工靴', '矿工搞', '矿工披风', '矿工水壶', '矿工手套',
];
export const MINER_QUALITY_NAMES = {
    2: '优质',
    3: '精良',
    4: '史诗',
    5: '传说',
    6: '神话',
};
const QUALITY_LABEL_TO_ID = {
    优质: 2,
    精良: 3,
    史诗: 4,
    传说: 5,
    神话: 6,
};
const MAX_LV = 10;
const MAX_STAR = 5;
const MAX_STAGE = 3;
export function getMinerEquipName(id) {
    const tier = MINER_QUALITY_NAMES[Math.floor(id / 100)];
    const slot = MINER_SLOT_NAMES[id % 10];
    if (tier && slot)
        return `${tier}${slot}`;
    return `未知装备(${id})`;
}
export function fmtMinerEquip(e) {
    if (!e)
        return '（空）';
    const name = getMinerEquipName(e.id);
    const over = [];
    if (e.lv >= MAX_LV)
        over.push('满级');
    if (e.star >= MAX_STAR)
        over.push('满星');
    if (e.jiejinglv >= MAX_STAGE)
        over.push('满阶');
    const tag = over.length ? `[${over.join(',')}]` : '';
    const qName = MINER_QUALITY_NAMES[e.quality] || `品质${e.quality}`;
    return `编号:${e.id} ${name}(${qName}) ${e.jiejinglv}阶 ${e.star}星 +${e.lv}级 [idx:${e.idx}]${tag}`;
}
export function parseExcludeQualities(raw) {
    if (!raw)
        return [];
    const arr = Array.isArray(raw) ? raw : String(raw).split(/[,，\s]+/);
    const out = [];
    for (const item of arr) {
        const s = String(item).trim();
        if (!s)
            continue;
        const byName = QUALITY_LABEL_TO_ID[s];
        const n = byName ?? Number(s);
        if (Number.isFinite(n) && n >= 2 && n <= 6 && !out.includes(n))
            out.push(n);
    }
    return out;
}
export function parseIgnoreIdx(raw) {
    const s = String(raw ?? '').trim();
    if (!s)
        return [];
    return s.split(/[,，\s]+/).map(Number).filter((v) => !Number.isNaN(v));
}
export function formatMinerPlanIds(plans) {
    return plans
        .map((p) => MINER_SLOT_ORDER.map((s) => (p.parts[s] ? p.parts[s].idx : -1)).join(','))
        .join(';');
}
export function buildMinerEquipSets(rawEquips, opts) {
    const equipList = rawEquips.map((r) => ({
        id: Number(r.id ?? r.equipID ?? 0),
        idx: Number(r.idx ?? 0),
        type: Number(r.type ?? -1),
        quality: Number(r.quality ?? 0),
        jiejinglv: Number(r.jiejinglv ?? 0),
        star: Number(r.star ?? 0),
        lv: Number(r.lv ?? 0),
    }));
    const ignore = new Set(opts.ignoreIdx);
    const excludeQ = new Set(opts.excludeQualities);
    const pool = equipList.filter((e) => !ignore.has(e.idx) && !excludeQ.has(e.quality));
    const slots = {};
    for (const s of MINER_SLOT_ORDER)
        slots[s] = [];
    for (const e of pool) {
        if (slots[e.type] !== undefined)
            slots[e.type].push(e);
    }
    for (const s of MINER_SLOT_ORDER) {
        slots[s].sort((a, b) => {
            if (a.jiejinglv !== b.jiejinglv)
                return b.jiejinglv - a.jiejinglv;
            if (a.star !== b.star)
                return b.star - a.star;
            if (a.lv !== b.lv)
                return b.lv - a.lv;
            if (a.quality !== b.quality)
                return b.quality - a.quality;
            return 0;
        });
    }
    const limit = Number.isFinite(opts.setCount) && opts.setCount > 0 ? Math.min(999, Math.floor(opts.setCount)) : 0;
    const maxSets = limit === 0 ? Math.max(1, ...MINER_SLOT_ORDER.map((s) => slots[s].length)) : limit;
    const plans = [];
    const used = new Set();
    for (let n = 1; n <= maxSets; n++) {
        const parts = {};
        let complete = true;
        let hasAny = false;
        for (const s of MINER_SLOT_ORDER) {
            const picked = n - 1 < slots[s].length ? slots[s][n - 1] : null;
            parts[s] = picked;
            if (picked) {
                picked.inSet = `第${n}套`;
                used.add(picked.idx);
                hasAny = true;
            }
            else {
                complete = false;
            }
        }
        if (!hasAny)
            break;
        plans.push({ setNo: n, complete, parts });
    }
    const unusedCount = pool.filter((e) => !used.has(e.idx)).length;
    return { plans, poolCount: pool.length, unusedCount };
}
export async function syncAndBuildMinerEquipSets(ctx) {
    const res = await ctx.cgi.callShark('nc', 'cgi_ios_mine', { act: 'index', version: '1' });
    if (res.authExpired) {
        ctx.onAuthExpired(res.message);
        return {
            ok: false,
            authExpired: true,
            equipCount: 0,
            minerCount: 0,
            plans: [],
            planIdString: '',
            unusedCount: 0,
            summary: '账号授权已过期',
        };
    }
    const d = res.data && typeof res.data === 'object' ? res.data : null;
    if (!d || Number(d.code) !== 1) {
        const msg = `矿工装备同步失败 code=${d ? String(d.code ?? '') : '无返回'}`;
        ctx.log('farm', `[矿工装备组套] ${msg}`);
        return { ok: false, equipCount: 0, minerCount: 0, plans: [], planIdString: '', unusedCount: 0, summary: msg };
    }
    const rawEquips = Array.isArray(d.equipList)
        ? d.equipList.filter((x) => Boolean(x && typeof x === 'object'))
        : [];
    const rawMiners = Array.isArray(d.miner) ? d.miner : [];
    const { plans, unusedCount } = buildMinerEquipSets(rawEquips, {
        setCount: Number(ctx.farm.mineEquipSuitCount || 0),
        ignoreIdx: parseIgnoreIdx(ctx.farm.mineEquipIgnoreIdx),
        excludeQualities: parseExcludeQualities(ctx.farm.mineEquipExcludeQualities),
    });
    const planIdString = formatMinerPlanIds(plans);
    const completeCnt = plans.filter((p) => p.complete).length;
    const summary = `装备 ${rawEquips.length} 件 → 组出 ${plans.length} 套（完整 ${completeCnt} 套，未入套 ${unusedCount} 件）| idx串: ${planIdString || '空'}`;
    ctx.noteAction('矿工装备组套');
    ctx.log('farm', `[矿工装备组套] ${summary}`);
    return {
        ok: true,
        equipCount: rawEquips.length,
        minerCount: rawMiners.length,
        plans,
        planIdString,
        unusedCount,
        summary,
    };
}
