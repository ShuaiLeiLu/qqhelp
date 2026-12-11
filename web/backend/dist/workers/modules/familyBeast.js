export const BEAST_SPRITE = { 1: '朱雀', 2: '青龙', 3: '白虎', 4: '玄武' };
export const BEAST_BODY = { 1: '魂', 2: '牙', 3: '羽', 4: '血' };
export const BEAST_VT_BASE = { 1: 2292, 2: 2288, 3: 2296, 4: 2300 };
const COST_PER_DONATE = 10;
const DEFAULT_LIMIT = 10;
const MAX_TOTAL_LIMIT = 100;
const DONATE_DELAY_MS = 3000;
const RETRY_DELAY_MS = 5000;
const MAX_RETRY = 3;
const DEFAULT_START_THRESHOLD = 100;
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const lastRoundAt = new Map();
export function parseQuadConf(raw) {
    const result = { 1: 0, 2: 0, 3: 0, 4: 0 };
    const conf = String(raw || '').trim();
    if (!conf)
        return result;
    const parts = conf.split('-');
    for (let i = 0; i < parts.length && i < 4; i++) {
        const n = parseInt(parts[i], 10);
        if (!Number.isNaN(n) && n >= 0 && n <= 999)
            result[i + 1] = n;
    }
    return result;
}
export function fmtBeastCounts(counts, showUnlimited = false) {
    const fmt = (b) => `${BEAST_BODY[b]}${showUnlimited && counts[b] === 0 ? '不限' : counts[b]}`;
    return `${fmt(1)} ${fmt(2)} ${fmt(3)} ${fmt(4)}`;
}
export async function queryAllBeastMaterials(ctx) {
    const res = await ctx.cgi.callShark('nc', 'query', { act: '2010047' });
    if (res.authExpired) {
        ctx.onAuthExpired(res.message);
        return { ok: false, authExpired: true, materials: null, message: res.message };
    }
    if (!res.ok || !res.data || typeof res.data !== 'object') {
        return { ok: false, materials: null, message: res.message || '查询神兽材料失败' };
    }
    const d = res.data;
    const all = {};
    for (let sprite = 1; sprite <= 4; sprite++) {
        all[sprite] = {};
        for (let body = 1; body <= 4; body++) {
            const key = `vt${BEAST_VT_BASE[sprite] + body - 1}`;
            all[sprite][body] = Number(d[key] || 0);
        }
    }
    return { ok: true, materials: all };
}
function calcTotalBudget(allMaterials, keepTotal) {
    let usable = 0;
    const detail = [];
    for (let s = 1; s <= 4; s++) {
        for (let b = 1; b <= 4; b++) {
            const tens = Math.floor(allMaterials[s][b] / 10) * 10;
            usable += tens;
            if (tens > 0)
                detail.push(`${BEAST_SPRITE[s]}${BEAST_BODY[b]}${allMaterials[s][b]}→${tens}`);
        }
    }
    return { usable, budget: usable - keepTotal, detail };
}
export async function runFamilyBeastDonate(ctx, manual = false) {
    const f = ctx.farm;
    const roundGapHr = Number(f.familyBeastRoundGap) > 0 ? Number(f.familyBeastRoundGap) : 12;
    const prevAt = lastRoundAt.get(ctx.uId) ?? 0;
    if (!manual && prevAt > 0 && Date.now() - prevAt < roundGapHr * 3600 * 1000) {
        return {
            ok: true,
            totalCount: 0,
            totalExp: 0,
            totalCoin: 0,
            totalZhenling: 0,
            summary: `距离上次神兽供奉未满 ${roundGapHr} 小时，跳过本轮`,
        };
    }
    let limit = Number(f.familyBeastDonateLimit);
    if (Number.isNaN(limit))
        limit = -1;
    const zlStop = Boolean(f.familyBeastZhenlingStop);
    if (limit === 0) {
        ctx.log('farm', '[神兽供奉] 供奉次数配置为0, 本轮不供奉');
        return { ok: true, totalCount: 0, totalExp: 0, totalCoin: 0, totalZhenling: 0, summary: '供奉次数配置为0，本轮不供奉' };
    }
    const effectiveLimit = limit < 0 || limit > MAX_TOTAL_LIMIT ? MAX_TOTAL_LIMIT : limit;
    let keepTotal = Math.floor(Number(f.familyBeastKeepCount) || 0);
    if (keepTotal < 0)
        keepTotal = 0;
    const useTotalKeep = keepTotal > 0;
    let startThreshold = Math.floor(Number(f.familyBeastStartThreshold));
    if (Number.isNaN(startThreshold) || startThreshold < 0)
        startThreshold = DEFAULT_START_THRESHOLD;
    let totalExp = 0;
    let totalCoin = 0;
    let totalZl = 0;
    let totalCount = 0;
    const q = await queryAllBeastMaterials(ctx);
    if (q.authExpired) {
        return { ok: false, authExpired: true, totalCount: 0, totalExp: 0, totalCoin: 0, totalZhenling: 0, summary: '授权已过期' };
    }
    const allMaterials = q.materials;
    if (allMaterials) {
        for (let s = 1; s <= 4; s++) {
            ctx.log('farm', `[神兽供奉] ${BEAST_SPRITE[s]}当前材料: ${fmtBeastCounts(allMaterials[s])}`);
        }
    }
    else {
        ctx.log('farm', `[神兽供奉] 查询材料数量失败: ${q.message ?? ''}, 将跳过保留检查`);
    }
    let totalBudget = Number.POSITIVE_INFINITY;
    if (allMaterials) {
        let totalTens = 0;
        for (let s = 1; s <= 4; s++) {
            for (let b = 1; b <= 4; b++) {
                totalTens += Math.floor(allMaterials[s][b] / 10) * 10;
            }
        }
        const checkValue = totalTens - keepTotal;
        ctx.log('farm', `[神兽供奉] 启动门槛检查: 总材料(取十位)${totalTens} - 总保留${keepTotal} = ${checkValue}, 门槛${startThreshold}`);
        if (checkValue < startThreshold) {
            lastRoundAt.set(ctx.uId, Date.now());
            const msg = `未达供奉启动门槛(${checkValue} < ${startThreshold})，本轮不供奉`;
            ctx.log('farm', `[神兽供奉] ${msg}`);
            return { ok: true, totalCount: 0, totalExp: 0, totalCoin: 0, totalZhenling: 0, summary: msg };
        }
        if (useTotalKeep) {
            const bInfo = calcTotalBudget(allMaterials, keepTotal);
            totalBudget = bInfo.budget;
            ctx.log('farm', `[神兽供奉] 可用材料(取十位): ${bInfo.usable}, 总保留: ${keepTotal}, 预算: ${totalBudget}`);
            if (totalBudget <= 0) {
                lastRoundAt.set(ctx.uId, Date.now());
                const msg = `可用材料(取十位)不足总保留数 ${keepTotal}，本轮不供奉`;
                ctx.log('farm', `[神兽供奉] ${msg}`);
                return { ok: true, totalCount: 0, totalExp: 0, totalCoin: 0, totalZhenling: 0, summary: msg };
            }
        }
    }
    const spriteCountsConf = {
        1: f.familyBeastZhuqueCounts,
        2: f.familyBeastQinglongCounts,
        3: f.familyBeastBaihuCounts,
        4: f.familyBeastXuanwuCounts,
    };
    const spriteKeepConf = {
        1: f.familyBeastZhuqueKeep,
        2: f.familyBeastQinglongKeep,
        3: f.familyBeastBaihuKeep,
        4: f.familyBeastXuanwuKeep,
    };
    let usedBudget = 0;
    for (let sprite = 1; sprite <= 4; sprite++) {
        const bodyCounts = parseQuadConf(spriteCountsConf[sprite]);
        const keepCounts = parseQuadConf(spriteKeepConf[sprite]);
        const materialCounts = allMaterials ? allMaterials[sprite] : null;
        for (let body = 1; body <= 4; body++) {
            const bodyLimit = bodyCounts[body] > 0 ? bodyCounts[body] : DEFAULT_LIMIT;
            const keepNum = keepCounts[body];
            let bodyDone = 0;
            let retryCount = 0;
            while (true) {
                if (totalCount >= effectiveLimit) {
                    lastRoundAt.set(ctx.uId, Date.now());
                    const msg = `已达总供奉次数上限 ${effectiveLimit}：共${totalCount}次, 经验+${totalExp}, 仙币+${totalCoin}, 真灵+${totalZl}`;
                    ctx.log('farm', `[神兽供奉] ${msg}`);
                    return { ok: true, totalCount, totalExp, totalCoin, totalZhenling: totalZl, summary: msg };
                }
                if (usedBudget + COST_PER_DONATE > totalBudget) {
                    lastRoundAt.set(ctx.uId, Date.now());
                    const msg = `已达总保留材料预算(${usedBudget}/${totalBudget})：共${totalCount}次, 经验+${totalExp}, 仙币+${totalCoin}, 真灵+${totalZl}`;
                    ctx.log('farm', `[神兽供奉] ${msg}`);
                    return { ok: true, totalCount, totalExp, totalCoin, totalZhenling: totalZl, summary: msg };
                }
                if (zlStop && totalZl > 0) {
                    lastRoundAt.set(ctx.uId, Date.now());
                    const msg = `已供奉获得真灵(+${totalZl})并按设置停止：共${totalCount}次, 经验+${totalExp}, 仙币+${totalCoin}`;
                    ctx.log('farm', `[神兽供奉] ${msg}`);
                    return { ok: true, totalCount, totalExp, totalCoin, totalZhenling: totalZl, summary: msg };
                }
                if (bodyDone >= bodyLimit)
                    break;
                if (materialCounts) {
                    const needTotal = keepNum + (bodyDone + 1) * COST_PER_DONATE;
                    if (materialCounts[body] < needTotal)
                        break;
                }
                const actRes = await ctx.cgi.callShark('nc', 'cgi_farm_family', {
                    act: 'spritedonate',
                    sprite: String(sprite),
                    body: String(body),
                    version: '1',
                });
                if (actRes.authExpired) {
                    ctx.onAuthExpired(actRes.message);
                    return { ok: false, authExpired: true, totalCount, totalExp, totalCoin, totalZhenling: totalZl, summary: '授权已过期' };
                }
                const actData = actRes.data && typeof actRes.data === 'object' ? actRes.data : null;
                if (actData && Number(actData.code) === 1) {
                    totalCount++;
                    bodyDone++;
                    retryCount = 0;
                    if (materialCounts)
                        materialCounts[body] -= COST_PER_DONATE;
                    usedBudget += COST_PER_DONATE;
                    const pkg = Array.isArray(actData.pkg) ? actData.pkg : [];
                    for (const p of pkg) {
                        if (!p || typeof p !== 'object')
                            continue;
                        const pr = p;
                        if (pr.name === '经验')
                            totalExp += Number(pr.num || 0);
                        if (pr.name === '仙币')
                            totalCoin += Number(pr.num || 0);
                        if (pr.name === '真灵')
                            totalZl += Number(pr.num || 0);
                    }
                    ctx.noteAction(`神兽供奉·${BEAST_SPRITE[sprite]}${BEAST_BODY[body]}`);
                    ctx.log('farm', `[神兽供奉] ${BEAST_SPRITE[sprite]}·${BEAST_BODY[body]} 第${bodyDone}/${bodyLimit}次(总${totalCount}/${effectiveLimit}) | 经验+${totalExp}, 仙币+${totalCoin}, 真灵+${totalZl}`);
                    if (zlStop && totalZl > 0) {
                        lastRoundAt.set(ctx.uId, Date.now());
                        const msg = `获得真灵(+${totalZl})并停止：共${totalCount}次, 经验+${totalExp}, 仙币+${totalCoin}`;
                        ctx.log('farm', `[神兽供奉] ${msg}`);
                        return { ok: true, totalCount, totalExp, totalCoin, totalZhenling: totalZl, summary: msg };
                    }
                    await sleep(DONATE_DELAY_MS);
                }
                else {
                    retryCount++;
                    const dir = String(actData?.direction ?? actRes.message ?? '');
                    if (retryCount >= MAX_RETRY) {
                        ctx.log('farm', `[神兽供奉] ${BEAST_SPRITE[sprite]}·${BEAST_BODY[body]} 连续失败${MAX_RETRY}次(${dir})，跳过该部位`);
                        break;
                    }
                    await sleep(RETRY_DELAY_MS);
                }
            }
        }
    }
    lastRoundAt.set(ctx.uId, Date.now());
    const summary = `本轮完成：共${totalCount}次，经验+${totalExp}，仙币+${totalCoin}，真灵+${totalZl}`;
    ctx.log('farm', `[神兽供奉] ${summary}`);
    return { ok: true, totalCount, totalExp, totalCoin, totalZhenling: totalZl, summary };
}
