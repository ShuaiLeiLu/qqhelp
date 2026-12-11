import { CROP_NAMES } from '../../cropNames.js';
import { experienceInteger } from '../experience.js';
import { desktopJieqiRewardScores } from './desktopJieqi.js';
import { desktopJieqiShopMatches, desktopJieqiSkillDetails, desktopJieqiSkillMatches, desktopJieqiSkillMax, desktopJieqiSunOffers } from './desktopJieqiUpgrades.js';
import { parseLandPlantRules } from './farmLandPlant.js';
import { dugTimeLandIds, finalTimeHarvestIds, sellTimeFarmRice, timeFarmReplyOutcome } from './timeYard.js';
import { timeLandGrowthEnabled } from './timeLandGrowth.js';
import { runDesktopTimeFarmTasks } from './desktopTimeFarmTasks.js';
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const jieqiLogsByAccount = new Map();
function pushJieqiLog(qq, text) {
    const list = jieqiLogsByAccount.get(qq) ?? [];
    list.unshift({ ts: Date.now(), text });
    if (list.length > 20)
        list.length = 20;
    jieqiLogsByAccount.set(qq, list);
}
const rec = (v) => v && typeof v === 'object' ? v : {};
const num = (v, def = 0) => {
    const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
    return Number.isFinite(n) ? n : def;
};
const arr = (v) => Array.isArray(v) ? v.filter((x) => Boolean(x && typeof x === 'object')) : [];
/** 1. 时光农地全流程：收获/铲枯/按规则播种/施肥秒熟/开垦升级/水稻出售/任务领奖/领节气种子 */
export async function runTimeFarmRound(ctx) {
    const f = ctx.farm;
    const uIdx = ctx.uId || ctx.qq;
    let actions = 0;
    const notes = [];
    if (timeLandGrowthEnabled(f)) {
        const growth = await ctx.runTimeLandGrowth();
        if (growth.stopped)
            return { ok: false, authExpired: growth.stopped.authExpired, actions: growth.actions, summary: growth.stopped.message };
        if (growth.actions) {
            actions += growth.actions;
            notes.push(`时光农地变更×${growth.actions}`);
        }
        if (growth.refreshPending)
            return { ok: true, actions, summary: '时光农地等待首页确认' };
    }
    // 领取本期节气种子 (act=10)
    const rJqGet = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 10, uinY: ctx.qq, uIdx });
    actions++;
    if (rJqGet.authExpired) {
        ctx.onAuthExpired(rJqGet.message);
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    if (num(rec(rJqGet.data).ecode, 1) === 0)
        notes.push('领节气种✓');
    // 获取本期节气列表 (act=9)
    const rJq9 = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 9, uinY: ctx.qq, uIdx });
    actions++;
    const jqIds = arr(rec(rJq9.data).seedList).map((s) => num(s.id)).filter((n) => n > 0);
    // 拉取时光农地状态
    const rTs = await ctx.cgi.getTimeSpace();
    actions++;
    if (timeFarmReplyOutcome(rTs) !== 'confirmed')
        return { ok: false, authExpired: rTs.authExpired, actions, summary: rTs.message || '时光农场首页未确认' };
    const dts = rec(rTs.data);
    const timeData = rec(dts.res ?? dts);
    const lands = arr(timeData.farmlandstatus ?? timeData.farmlandStatus ?? dts.farmlandStatus ?? dts.land ?? dts.lands);
    const canWrite = ctx.timeFarmActive ?? (() => true);
    const stopped = await runDesktopTimeFarmTasks({
        cgi: ctx.cgi, catalog: ctx.fruitWarehouseCatalog, tasks: arr(timeData.tasks ?? dts.tasks),
        lands: lands.map((l, i) => ({ id: num(l.landid ?? l.id, i + 1), cropId: num(l.a ?? l.cropid ?? l.cId),
            bitmap: num(l.bitmap), stage: num(l.b ?? l.status ?? l.cropStatus) })),
        fertilize: true, claimRewards: f.timeAutoClaimTask, readSeasonHome: async () => rJq9, canWrite,
        onAction: (label, message) => { actions++; ctx.noteAction(label); ctx.log('farm', message ?? label); },
    });
    if (stopped || !canWrite())
        return { ok: false, authExpired: stopped?.authExpired, actions, summary: stopped?.message ?? '时光农场任务已停止' };
    const rules = parseLandPlantRules(f.timePlantingRules);
    const targetMap = new Map();
    for (const rule of rules) {
        const cid = rule.target.startsWith('#')
            ? jqIds[parseInt(rule.target.slice(1), 10) - 1] || 6085
            : parseInt(rule.target, 10) || 6085;
        for (const lid of rule.lands)
            targetMap.set(lid, cid);
    }
    // 动态缺口选种模式（order_gap 时优先按当前节气订单所需作物种植）
    let dynamicCropIds = [];
    if (f.timePlantSourceMode === 'order_gap') {
        const rOrdGap = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 1, type: 1, uinY: ctx.qq, uIdx });
        actions++;
        const gapTasks = arr(rec(rOrdGap.data).tasks ?? rec(rOrdGap.data).task ?? rec(rOrdGap.data).orders);
        dynamicCropIds = gapTasks.map((t) => num(t.needId ?? t.cId ?? t.cropId)).filter((n) => n > 0);
    }
    const mature = lands.filter(l => num(l.a ?? l.cropid ?? l.cId) > 0 && num(l.b ?? l.status ?? l.cropStatus) === 6);
    let harvestedFinalSeason = false;
    if (mature.length) {
        const harvest = await ctx.cgi.timeBatchHarvest();
        actions++;
        const outcome = timeFarmReplyOutcome(harvest);
        if (outcome === 'unknown')
            return { ok: false, authExpired: harvest.authExpired, actions, summary: harvest.message || '时光收获回包未确认' };
        if (outcome === 'confirmed')
            notes.push(`批量收获（成熟 ${mature.length} 块）`);
        if (ctx.fruitWarehouseCatalog) {
            harvestedFinalSeason = finalTimeHarvestIds(harvest, ctx.fruitWarehouseCatalog, mature.map(l => ({
                id: num(l.landid ?? l.id), cropId: num(l.a ?? l.cropid ?? l.cId), season: experienceInteger(l.j),
            }))).size > 0;
            const rice = await sellTimeFarmRice(ctx.cgi, f, rec(timeData.userinfo).timemoney ?? timeData.timemoney, ctx.fruitWarehouseCatalog);
            if (rice.sold > 0) {
                actions++;
                notes.push(`售水稻×${rice.sold}`);
            }
            if (rice.stopped)
                return { ok: false, authExpired: rice.stopped.authExpired, actions, summary: rice.stopped.message };
        }
    }
    let cleared = new Set();
    if (harvestedFinalSeason || lands.some(l => num(l.a ?? l.cropid ?? l.cId) > 0 && num(l.b ?? l.status ?? l.cropStatus) === 7)) {
        const dig = await ctx.cgi.timeBatchDig();
        actions++;
        if (timeFarmReplyOutcome(dig) === 'unknown')
            return { ok: false, authExpired: dig.authExpired, actions, summary: dig.message || '时光翻地回包未确认' };
        cleared = dugTimeLandIds(dig);
    }
    let planted = 0;
    let fertilized = 0;
    const fertToolId = num(f.timeFertilizeToolId, 7);
    for (let i = 0; i < lands.length; i++) {
        if (!canWrite())
            return { ok: false, actions, summary: '时光农场任务已停止' };
        const l = lands[i];
        const landid = num(l.landid ?? l.id, i + 1);
        const cropid = num(l.a ?? l.cropid ?? l.cId);
        const status = num(l.b ?? l.status ?? l.cropStatus);
        if (cropid === 0 || cleared.has(landid)) {
            const cid = f.timePlantSourceMode === 'order_gap' && dynamicCropIds.length > 0
                ? dynamicCropIds[i % dynamicCropIds.length]
                : f.timePlantSourceMode === 'jieqi' && jqIds.length > 0
                    ? jqIds[i % jqIds.length]
                    : targetMap.get(landid) || jqIds[0] || 6085;
            const rP = await ctx.cgi.timePlant(landid, cid);
            actions++;
            const outcome = timeFarmReplyOutcome(rP);
            if (!canWrite() || outcome === 'unknown')
                return { ok: false, authExpired: rP.authExpired, actions, summary: rP.message || '播种结果未确认' };
            if (outcome === 'confirmed')
                planted++;
            await sleep(160);
        }
        else if (f.timeAutoRipen && fertToolId > 0 && status >= 1 && status < 6) {
            if (f.timeFertilizeStage === 'last' && status < 5)
                continue;
            const rF = await ctx.cgi.timeFertilize(landid, fertToolId);
            actions++;
            const outcome = timeFarmReplyOutcome(rF);
            if (!canWrite() || outcome === 'unknown')
                return { ok: false, authExpired: rF.authExpired, actions, summary: rF.message || '施肥结果未确认' };
            if (outcome === 'confirmed')
                fertilized++;
            await sleep(160);
        }
    }
    if (cleared.size)
        notes.push(`铲×${cleared.size}`);
    if (planted)
        notes.push(`种×${planted}`);
    if (fertilized)
        notes.push(`秒熟×${fertilized}`);
    ctx.noteAction('时光农场巡检');
    const summary = notes.length ? notes.join(' · ') : `时光地 ${lands.length} 块已同步`;
    ctx.log('farm', `[时光农场] ${summary}`);
    return { ok: true, actions, summary };
}
export async function runJieqiControl(ctx) {
    const result = await ctx.runJieqiOrders();
    if (result.stopped?.authExpired)
        ctx.onAuthExpired(result.stopped.message);
    const summary = result.stopped?.message ?? `交单 ${result.submitted} · 弃单 ${result.abandoned}`;
    pushJieqiLog(ctx.qq, summary);
    return { ok: !result.stopped, authExpired: result.stopped?.authExpired, actions: result.actions, summary };
}
/** 5. 节气系统实时快照（本期 4 种节气种子 / 节气订单 / 节气技能 / 阳光商店 / 向日葵积分） */
export async function fetchJieqiSnapshot(ctx) {
    const f = ctx.farm;
    const rInfo = await ctx.cgi.callNC('NCHBHome', {});
    if (rInfo.authExpired) {
        return { ok: false, message: '授权已过期', metrics: [], rows: [] };
    }
    const dInfo = rec(rInfo.data);
    const rShop = await ctx.cgi.callNC('NCHBShopHome', { type: 2 });
    const dShop = rec(rShop.data);
    const rSkill = await ctx.cgi.callNC('NCHBSkillHome', {});
    const dSkill = rec(rSkill.data);
    const rOrd = await ctx.cgi.callNC('NCHBOrderHome', { type: 1 });
    const dOrd = rec(rOrd.data);
    const score = num(dInfo.score ?? dOrd.weekScore ?? dOrd.score);
    const sun = num(dShop.sun ?? dInfo.sun ?? dInfo.sunshine);
    const yinyangDian = experienceInteger(dSkill.yinyangDian);
    const seedList = arr(dInfo.seedList);
    const tasks = Array.isArray(dOrd.tasks) ? dOrd.tasks.slice(0, 9) : arr(dOrd.task ?? dOrd.orders ?? dOrd.list);
    const skillList = arr(dSkill.skillList);
    const shopItems = desktopJieqiSunOffers(dShop.itemList);
    const metrics = [
        { label: '向日葵积分', value: String(score), tone: 'green' },
        { label: '阳光值', value: String(sun), tone: 'orange' },
        { label: '节气点', value: yinyangDian === undefined ? '待同步' : String(yinyangDian), tone: 'accent' },
        { label: '节气订单', value: `${tasks.length} 槽 · 今日已交 ${num(dOrd.finishcount)} 单` },
    ];
    const rows = [];
    // 1) 本期节气种子
    for (let i = 0; i < seedList.length; i++) {
        const s = seedList[i];
        const sid = num(s.id);
        const cnt = num(s.count ?? s.num);
        const cropName = CROP_NAMES[String(sid)] || `节气种子#${sid}`;
        rows.push({
            id: `jq-seed-${sid || i}`,
            name: `本期节气 #${i + 1} · ${cropName}`,
            col1: `ID ${sid}`,
            col2: `本周进度/数量 ${cnt} · 可在种植规则用 #${i + 1} 引用`,
            status: cnt >= 4 ? '本周主打' : '已同步',
            action: { label: '领每日种子', actionId: 'daily_seed' },
        });
    }
    // 2) 当前节气订单
    for (let i = 0; i < tasks.length; i++) {
        if (!tasks[i] || typeof tasks[i] !== 'object')
            continue;
        const t = rec(tasks[i]);
        const needId = num(t.needId ?? t.cId ?? t.cropId);
        const needNum = num(t.needNum ?? t.num);
        const isSp = num(t.special ?? t.isSpecial) > 0;
        const cropName = needId > 0 ? (CROP_NAMES[String(needId)] || `作物#${needId}`) : '未知作物';
        const pts = num(t.score ?? t.point ?? t.addScore ?? t.rewardScore);
        rows.push({
            id: `jq-order-${i + 1}`,
            name: `节气订单 #${i + 1}${isSp ? '（特殊）' : '（普通）'}`,
            col1: `${cropName} × ${needNum}`,
            col2: pts > 0 ? `奖励积分 +${pts}` : `阳光系数 ${num(t.sunRatio)}`,
            status: num(t.status) === 5 ? '冷却中' : num(t.status) === 1 ? '可处理' : '已同步',
            action: { label: '巡检订单', actionId: 'orders' },
        });
    }
    // 3) 节气技能
    for (const sk of skillList) {
        const skId = experienceInteger(sk.id);
        const lv = experienceInteger(sk.lv);
        if (skId === undefined || skId < 1 || skId > 24 || lv === undefined || lv < 0)
            continue;
        const detail = desktopJieqiSkillDetails(skId, sk.effectValue);
        const cost = experienceInteger(sk.needExp);
        const selected = desktopJieqiSkillMatches(f.hbWishSkillItem, skId);
        rows.push({
            id: `jq-skill-${skId}`,
            name: `${detail.name}祝福 · ${detail.group}`,
            col1: `Lv.${lv} / ${desktopJieqiSkillMax}`,
            col2: [detail.effect === undefined ? '' : `当前加成 ${detail.effect}`, cost === undefined ? '' : `升级需要 ${cost} 节气点`].filter(Boolean).join(' · '),
            status: lv >= desktopJieqiSkillMax ? '已满级' : selected ? '已选' : '已同步',
        });
    }
    // 4) 核心常驻行（积分奖励 / 阳光商店 / 偷节气种子）
    rows.push({
        id: 'jq-score-reward',
        name: '向日葵积分档位奖励',
        col1: `当前 ${score} 分`,
        col2: `奖励档位 ${desktopJieqiRewardScores.join('/')}`,
        status: f.jieqiScoreReward ? '自动领取中' : '已同步',
        action: { label: '领取分奖', actionId: 'score_reward' },
    });
    rows.push({
        id: 'jq-sun-shop',
        name: '节气阳光兑换商店',
        col1: shopItems.length > 0 ? `阳光 ${sun} · ${shopItems.length} 项商品` : `当前阳光 ${sun}`,
        col2: `兑换目标 ${f.hbAutoShopBuyItem}`,
        status: f.jieqiToolExchange || f.hbAutoShopBuy ? '自动兑换中' : '已同步',
        action: { label: '巡检兑换', actionId: 'sun_exchange' },
    });
    for (const item of shopItems) {
        rows.push({
            id: `jq-sun-item-${item.id}`,
            name: item.amount && item.amount > 1 ? `${item.name} × ${item.amount}` : item.name,
            col1: `${item.price} 阳光`,
            col2: `已兑 ${item.bought} / ${item.limit}`,
            status: item.bought >= item.limit ? '已达限额' : desktopJieqiShopMatches(f.hbAutoShopBuyItem, item) ? '已选' : '已同步',
        });
    }
    rows.push({
        id: 'jq-steal',
        name: '好友成熟节气种子偷取',
        col1: f.jqStealEnable ? `${f.jqStealOtherHour}点起补偷` : '未开启',
        col2: f.jqStealFriends ? `优先好友：${f.jqStealFriends}` : '扫描可操作好友成熟节气作物（每日上限 10 颗）',
        status: f.jqStealEnable ? '自动偷取中' : '待开启',
        action: { label: '立即偷种', actionId: 'steal' },
    });
    // 5) 最近节气控分与领种执行明细日志
    const recentLogs = jieqiLogsByAccount.get(ctx.qq) ?? [];
    for (let i = 0; i < Math.min(recentLogs.length, 8); i++) {
        const entry = recentLogs[i];
        const tStr = new Date(entry.ts).toLocaleTimeString('zh-CN', { hour12: false });
        rows.push({
            id: `jq-log-${i}-${entry.ts}`,
            name: `节气订单记录 #${i + 1}`,
            col1: tStr,
            col2: entry.text,
            status: '已记录',
        });
    }
    return {
        ok: num(dInfo.ecode, -1) === 0 || tasks.length > 0 || seedList.length > 0,
        message: num(dInfo.ecode, -1) !== 0 ? String(dInfo.direction || '节气数据同步中') : undefined,
        metrics,
        rows,
    };
}
