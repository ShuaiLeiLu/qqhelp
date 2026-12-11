/**
 * 23/25 魔法池[婷婷]@2.2.0 — 1:1 逆向原生增量补全模块（彻底剥离第三方授权域名）
 *
 * 补全相对 22/25 魔法池L 的全部增量玩法（全部严格走官方 *.qq.com CGI）：
 * 1. 探索秘境（tsmjHandle.js）：
 *    - {!nc}query { act: 2418001 }（flist 编码解析 headSum/tail + 关卡进度 f1）
 *    - {!nc}exchange { act: 2418005, cmd: 'up'|'down', teamid: 101..103, heroindex, pos }（3队×13人自动按战力编队）
 *    - {!nc}exchange { act: 2418009 }（锁定探索秘境队伍）
 *    - {!nc}exchange { act: 2418003, id: 1|2 }（地图一/地图二每日奖励）
 *    - {!nc}exchange { act: 2418002, id: 1|2 }（地图一/地图二抽奖）
 *    - {!nc}exchange { act: 2418006, id }（解锁关卡）& { act: 2418007, id }（挑战关卡）
 * 2. 周礼包与言灵七日礼 / 星宫与玄元排行奖（otherHandle.js 增量）：
 *    - 2141001/2141002 周礼包，2313001/2313002/2313003 言灵七日礼，2299001/2299002 气韵福袋
 *    - 2010058/2010098 星宫奖励，2309001–2309004 玄元计数和各档奖励
 * 3. 多玩法言灵绑定与家族战药剂补全（jzzHandle / service）：
 *    - {!nc}magicexchange { act: 2010120, content: yanlingId, showid }（探索秘境/竞技场/通天塔/试炼塔/家族战/诛仙阵言灵同步）
 *    - {!nc}cgi_farm_family_battle { act: 'applysbottle', ... }（家族战自动使用药剂）
 */
import { isRetryableError } from '../../qq/cgi.js';
import { experienceInteger as integer, experienceReply } from '../experience.js';
function callNc(ctx, path, params = {}) {
    const clean = {};
    for (const [k, v] of Object.entries(params)) {
        if (v === undefined)
            continue;
        clean[k] = typeof v === 'boolean' ? (v ? 1 : 0) : v;
    }
    return ctx.cgi.callShark('nc', path, clean);
}
function num(v, def = 0) {
    const n = Number(v);
    return Number.isFinite(n) ? n : def;
}
function arr(v) {
    return Array.isArray(v) ? v : [];
}
/** 1:1 还原 tsmjHandle.js 中的 flist 字段解析算法 */
function parseTsmjFlistItem(raw) {
    const digits = String(raw ?? '').replace(/\D/g, '');
    const lastTwo = digits.slice(-2).padStart(2, '0');
    const tail = [Number(lastTwo[0]) || 0, Number(lastTwo[1]) || 0];
    const head = digits.slice(0, -2) || '0';
    const headSum = head.split('').reduce((acc, ch) => acc + (Number(ch) || 0), 0);
    return { tail, headSum };
}
/** 1. 探索秘境完整流程（2418001..2418009） */
export async function runExploreSecretRealmRound(ctx) {
    if (!ctx.farm.mpTsmjEnable)
        return { actions: 0, summary: '探索秘境未开启' };
    let actions = 0;
    const notes = [];
    const q = await callNc(ctx, 'query', { act: 2418001 });
    if (q.authExpired)
        return { actions: 0, summary: '登录态失效', authExpired: true };
    const d = (q.data ?? {});
    if (num(d.ecode, -1) !== 0) {
        return { actions: 0, summary: d.direction || '探索秘境不在开放时间或查询失败' };
    }
    // 未锁队时按战力自动上阵 3 队×13 人并锁队
    if (num(d.lock ?? d.isLock) === 0) {
        const mp = await callNc(ctx, 'magicquery', { act: 2010058, from: 1, appid: 353 });
        const heroes = arr(mp.data?.hero ?? mp.data?.herolist)
            .map((h) => ({
            heroIndex: num(h.heroIndex ?? h.index),
            power: (num(h.attack) + num(h.defend)) * 4 + num(h.physical),
        }))
            .filter((h) => h.heroIndex > 0)
            .sort((a, b) => b.power - a.power);
        let placed = 0;
        for (let t = 0; t < 3; t++) {
            const teamId = 101 + t;
            const slice = heroes.slice(t * 13, (t + 1) * 13);
            for (let pos = 0; pos < slice.length; pos++) {
                const up = await callNc(ctx, 'exchange', {
                    act: 2418005,
                    cmd: 'up',
                    teamid: teamId,
                    heroindex: slice[pos].heroIndex,
                    pos: pos + 1,
                });
                if (num(up.data?.ecode, -1) === 0) {
                    placed++;
                    actions++;
                }
            }
        }
        if (placed > 0)
            notes.push(`编队上阵x${placed}`);
        const lk = await callNc(ctx, 'exchange', { act: 2418009 });
        if (num(lk.data?.ecode, -1) === 0) {
            actions++;
            notes.push('已锁队');
        }
    }
    // 同步探索秘境言灵（act: 2010120）
    if (ctx.farm.mpTsmjYanling && /^\d+$/.test(ctx.farm.mpTsmjYanling.trim())) {
        await callNc(ctx, 'magicexchange', { act: 2010120, content: Number(ctx.farm.mpTsmjYanling.trim()), showid: 7 });
    }
    // 解析 flist[0] / flist[1] 领取地图一/二每日奖励 (act: 2418003) 与抽奖 (act: 2418002)
    const flist = arr(d.flist);
    const m1 = parseTsmjFlistItem(flist[0]);
    const m2 = parseTsmjFlistItem(flist[1]);
    const f1 = num(d.f1);
    if (ctx.farm.mpTsmjAutoReward || ctx.farm.mpTsmjAutoDailyReward1 || ctx.farm.mpTsmjAutoDailyReward2 || ctx.farm.mpTsmjAutoDailyGift1 || ctx.farm.mpTsmjAutoDailyGift2) {
        if ((ctx.farm.mpTsmjAutoReward || ctx.farm.mpTsmjAutoDailyReward1) && m1.headSum > 5 && Math.floor(m1.headSum / 5) > m1.tail[0]) {
            const r = await callNc(ctx, 'exchange', { act: 2418003, id: 1 });
            if (num(r.data?.ecode, -1) === 0) {
                actions++;
                notes.push('图一日奖');
            }
        }
        if ((ctx.farm.mpTsmjAutoReward || ctx.farm.mpTsmjAutoDailyReward2) && m2.headSum > 5 && Math.floor(m2.headSum / 5) > m2.tail[0]) {
            const r = await callNc(ctx, 'exchange', { act: 2418003, id: 2 });
            if (num(r.data?.ecode, -1) === 0) {
                actions++;
                notes.push('图二日奖');
            }
        }
        if ((ctx.farm.mpTsmjAutoReward || ctx.farm.mpTsmjAutoDailyGift1) && f1 >= 5 && m1.tail[1] === 0) {
            const r = await callNc(ctx, 'exchange', { act: 2418002, id: 1 });
            if (num(r.data?.ecode, -1) === 0) {
                actions++;
                notes.push('图一抽奖');
            }
        }
        if ((ctx.farm.mpTsmjAutoReward || ctx.farm.mpTsmjAutoDailyGift2) && f1 >= 10 && m2.tail[1] === 0) {
            const r = await callNc(ctx, 'exchange', { act: 2418002, id: 2 });
            if (num(r.data?.ecode, -1) === 0) {
                actions++;
                notes.push('图二抽奖');
            }
        }
    }
    // 解锁并挑战当前关卡（共 10 关，f1 < 10 时执行）
    if (f1 < 10) {
        let curStage = num(d.curStage ?? d.stage ?? d.unlockId);
        if (curStage === 0) {
            const ul = await callNc(ctx, 'exchange', { act: 2418006, id: f1 + 1 });
            if (num(ul.data?.ecode, -1) === 0) {
                curStage = f1 + 1;
                actions++;
                notes.push(`解锁关#${curStage}`);
            }
        }
        if (curStage > 0) {
            const bt = await callNc(ctx, 'exchange', { act: 2418007, id: curStage });
            if (num(bt.data?.ecode, -1) === 0) {
                actions++;
                notes.push(`挑战关#${curStage}`);
            }
        }
    }
    else {
        notes.push('已通关10/10');
    }
    return { actions, summary: notes.length ? notes.join(' / ') : `探索秘境(${f1}/10)待机` };
}
function rewardRows(value) {
    return Array.isArray(value) ? value.filter((row) => row !== null && typeof row === 'object' && !Array.isArray(row)) : [];
}
function yanlingClaimIds(value, maxId) {
    const statuses = new Map();
    for (const row of rewardRows(value)) {
        const id = integer(row.id);
        if (id !== undefined && id >= 1 && id <= maxId && !statuses.has(id))
            statuses.set(id, integer(row.status));
    }
    return [...statuses].filter(([, status]) => status === 2).map(([id]) => id).sort((a, b) => a - b);
}
export async function claimYanlingSevenDay(tasks, request) {
    let yanling = await request('query', 2313001);
    let receivedMission = false;
    for (const id of yanlingClaimIds(yanling?.missionList, (integer(yanling?.day) ?? 0) * 4)) {
        if (!tasks[`task${Math.ceil(id / 4)}`]?.[(id - 1) % 4])
            continue;
        const claimed = await request('exchange', 2313002, `言灵七日礼任务 #${id}`, id);
        receivedMission ||= Boolean(claimed);
    }
    if (receivedMission)
        yanling = await request('query', 2313001);
    for (const id of yanlingClaimIds(yanling?.topMissionList, integer(yanling?.day) ?? 0)) {
        await request('exchange', 2313003, `言灵七日礼第 ${id} 天奖励`, id);
    }
}
function xuanyuanActive(period, now) {
    const match = /(\d+)月(\d+)日-(\d+)月(\d+)日/.exec(period);
    if (!match)
        return false;
    const [startMonth, startDay, endMonth, endDay] = match.slice(1).map(Number);
    if (startMonth < 1 || startMonth > 12 || endMonth < 1 || endMonth > 12 || startDay < 1 || startDay > 31
        || endDay < 1 || endDay > 31)
        return false;
    const china = new Date((now + 28_800) * 1000);
    const crossesYear = endMonth < startMonth;
    const year = china.getUTCFullYear() - Number(crossesYear && china.getUTCMonth() + 1 <= endMonth);
    const from = Date.UTC(year, startMonth - 1, startDay) / 1000 - 28_800;
    const through = Date.UTC(year + Number(crossesYear), endMonth - 1, endDay + 1) / 1000 - 28_800;
    return now >= from && now < through;
}
/** Reward order and gates from otherHandle.jsc, using the account's farm clock and the original UC config. */
export async function runMagicPoolFullExtras(ctx) {
    if (!ctx.farm.mpAutoWeekGifts && !ctx.farm.mpAutoJzzPotion) {
        return { actions: 0, summary: '魔法池完整版扩展未开启' };
    }
    let actions = 0;
    let authExpired = false;
    let stopped = false;
    let uncertain = false;
    const notes = [];
    const active = () => !stopped && (ctx.magicRewardsActive?.() ?? true);
    const now = ctx.farmNowSeconds ?? (() => Math.floor(Date.now() / 1000));
    const request = async (path, act, label, id) => {
        if (!active())
            return;
        const reply = await callNc(ctx, path, { act, id });
        authExpired ||= Boolean(reply.authExpired);
        stopped ||= authExpired || Boolean(reply.banUntil || reply.freqCooldownUntil);
        if (!active())
            return;
        const code = integer(reply.data?.ecode);
        if (code === undefined || isRetryableError(reply.data)) {
            if (label)
                stopped = uncertain = true;
            return;
        }
        if (code !== 0)
            return;
        const data = experienceReply(reply);
        if (label) {
            if (!data) {
                stopped = uncertain = true;
                return;
            }
            actions++;
            notes.push(label);
            const gifts = rewardRows(data.pkg).flatMap((item) => {
                const name = typeof item.name === 'string' && item.name ? item.name : integer(item.itemid ?? item.id);
                const count = integer(item.num);
                return name !== undefined && count && count > 0 ? [`${name}×${count}`] : [];
            }).join('、');
            ctx.log('farm', gifts ? `${label}：${gifts}` : label);
        }
        return data;
    };
    if (ctx.farm.mpAutoWeekGifts) {
        await claimYanlingSevenDay(ctx.magicPoolRewards?.yanlingTasks ?? {}, request);
        const palace = await request('magicquery', 2010058);
        const stars = integer(palace?.totalStar);
        const starClaims = integer(palace?.xgaward);
        if (stars !== undefined && starClaims !== undefined && starClaims >= 0 && Math.floor(stars / 5) > starClaims) {
            await request('magicexchange', 2010098, '星宫奖励');
        }
        const bag = await request('query', 2299001);
        if (integer(bag?.status) === 0 && (integer(bag?.expiretime) ?? 0) > 0) {
            await request('exchange', 2299002, '气韵福袋');
        }
        const rankHome = await request('magicquery', 2309001);
        const rankConfig = ctx.magicPoolRewards?.xuanyuan;
        const time = now();
        if (rankHome && rankConfig && xuanyuanActive(time > rankConfig.timeStemp ? rankConfig.time2 : rankConfig.time1, time)) {
            for (const tier of [
                { thresholds: rankConfig.daily, score: integer(rankHome.daycount), flags: integer(rankHome.dayaward), act: 2309004, name: '玄元日奖' },
                { thresholds: rankConfig.weekly, score: integer(rankHome.weekscore), flags: integer(rankHome.weekaward), act: 2309002, name: '玄元周奖' },
            ]) {
                if (tier.score === undefined || tier.flags === undefined || tier.flags < 0)
                    continue;
                for (const [index, threshold] of tier.thresholds.entries()) {
                    if (threshold > 0 && tier.score >= threshold && Math.floor(tier.flags / 10 ** index) % 10 === 0) {
                        await request('magicexchange', tier.act, `${tier.name} #${index + 1}`, index + 1);
                    }
                }
            }
            if (integer(rankHome.rankaward) === 0 && (integer(rankHome.lastrank) ?? -1) >= 0) {
                await request('magicexchange', 2309003, '玄元上月排行奖励');
            }
        }
        if ((ctx.farm.mpAutoWeek1Gift || ctx.farm.mpAutoWeek2Gift) && new Date((now() + 28_800) * 1000).getUTCDay() === 1) {
            const weekHome = await request('query', 2141001);
            const week = integer(weekHome?.week);
            if (week === 1 && ctx.farm.mpAutoWeek1Gift || week === 2 && ctx.farm.mpAutoWeek2Gift) {
                const costs = arr(weekHome?.cost_list);
                const gifts = arr(weekHome?.gifts);
                const cost = integer(costs[3]);
                const balance = integer(weekHome?.yuanbao);
                const flags = integer(weekHome?.l_draw) ?? 0;
                const name = gifts[week === 1 ? 3 : Math.floor(gifts.length / 2) + 3]?.[0]?.package?.[0]?.name;
                if (cost !== undefined && cost >= 0 && balance !== undefined && balance >= cost && !(flags & 8)
                    && typeof name === 'string' && /天命|科技/.test(name)) {
                    await request('exchange', 2141002, `第 ${week} 周礼包 #4`, 4);
                }
            }
        }
    }
    // 4) 家族战自动药剂（applysbottle）
    if (ctx.farm.mpAutoJzzPotion && active()) {
        const fb = await callNc(ctx, 'cgi_farm_family_battle', { act: 'index' });
        if (fb.authExpired)
            authExpired = true;
        const fbd = (fb.data ?? {});
        if (num(fbd.ecode, -1) === 0 && num(fbd.yjCnt) > 0) {
            const use = await callNc(ctx, 'cgi_farm_family_battle', { act: 'applysbottle' });
            if (num(use.data?.ecode, -1) === 0 || num(use.data?.code) === 1) {
                actions++;
                notes.push('家族战药剂');
            }
        }
    }
    if (uncertain)
        notes.push('领奖结果未确认');
    return { actions, summary: notes.length ? notes.join(' / ') : authExpired ? '登录态失效' : '完整版增量巡检完成', authExpired };
}
/** 3. 实时拉取魔法池基础资源 + 通天塔 / 试炼塔 / 远征 / 家族战 / 诛仙阵 / 探索秘境实时快照 */
export async function fetchMagicBattlesLiveSnapshot(ctx) {
    const [rPool, rTtt, rSlt, rJzz, rZxz, rTsmj] = await Promise.all([
        callNc(ctx, 'magicquery', { act: 2010058 }),
        callNc(ctx, 'magicquery', { act: 2010030 }),
        callNc(ctx, 'query', { act: 2249001, from: 1 }),
        callNc(ctx, 'cgi_farm_family_battle', { act: 'index' }),
        callNc(ctx, 'cgi_farm_family_xianzhen', { act: 'index' }),
        callNc(ctx, 'query', { act: 2418001 }),
    ]);
    if ([rPool, rTtt, rSlt, rJzz, rZxz, rTsmj].some((x) => x.authExpired)) {
        return { ok: false, message: '授权已过期', metrics: [], rows: [] };
    }
    const dp = (rPool.data ?? {});
    const dt = (rTtt.data ?? {});
    const ds = (rSlt.data ?? {});
    const dj = (rJzz.data ?? {});
    const dz = (rZxz.data ?? {});
    const dm = (rTsmj.data ?? {});
    const curLayer = num(dt.curLayer ?? dt.layer ?? dp.curLayer);
    const maxLayer = num(dt.maxLayer ?? dt.topLayer ?? dp.maxLayer);
    const sltFloor = num(ds.hardlevel ?? ds.curFloor ?? ds.floor);
    const sltLeft = num(ds.leftTimes ?? ds.times);
    const tsmjF1 = num(dm.f1);
    const tsmjLock = num(dm.lock ?? dm.isLock) > 0;
    const starStone = num(dp.starStone ?? dp.xxs ?? dp.stone);
    const crystal = num(dp.crystal ?? dp.js ?? dp.magicCrystal);
    const jzzScore = num(dj.myScore ?? dj.score ?? dj.familyScore);
    const jzzBottle = num(dj.yjCnt ?? dj.bottle);
    const zxzScore = num(dz.score ?? dz.myScore ?? dz.point);
    const metrics = [
        { label: '通天塔当前 / 最高', value: `${curLayer} / ${maxLayer} 层`, tone: 'accent' },
        { label: '试炼塔进度', value: num(ds.ecode, -1) === 0 ? `第 ${sltFloor} 阶 · 剩 ${sltLeft} 次` : '未开放/待同步', tone: 'green' },
        { label: '探索秘境', value: num(dm.ecode, -1) === 0 ? `${tsmjF1}/10 关 · ${tsmjLock ? '已锁队' : '未锁队'}` : '非开放期', tone: 'orange' },
        { label: '家族战 / 诛仙积分', value: `${jzzScore} · 药剂 ${jzzBottle} · 诛仙 ${zxzScore}` },
    ];
    const rows = [
        {
            id: 'mp-res-core',
            name: '魔法池核心资源概览',
            col1: `星星石 ${starStone.toLocaleString()} · 晶石 ${crystal.toLocaleString()}`,
            col2: `守卫 ${arr(dp.hero ?? dp.heros ?? dp.heroList).length} 名 · 土地 ${arr(dp.farmland ?? dp.lands ?? dp.land).length} 块`,
            status: num(dp.ecode, -1) === 0 ? '实时同步' : '同步中',
            action: { label: '领周常礼', actionId: 'week_gifts' },
        },
        {
            id: 'mp-b-ttt',
            name: '通天塔自动爬塔 / 扫荡',
            col1: `当前 ${curLayer} 层 / 最高 ${maxLayer} 层`,
            col2: `言灵 #${ctx.farm.mpTtYanling || '101'} · 上阵 ${ctx.farm.autoMpTowerSquad || '全上'} · ${ctx.farm.onlyBoss ? '打完BOSS立即上楼' : '逐层推进'}`,
            status: ctx.farm.mpAutoTower || ctx.farm.autoMpTower ? '自动托管中' : '手动模式',
            action: { label: '执行爬塔', actionId: 'towers_arena' },
        },
        {
            id: 'mp-b-slt',
            name: '试炼塔（自动选 Buff / 挑战 / 领奖）',
            col1: num(ds.ecode, -1) === 0 ? `难度 ${sltFloor} · 剩 ${sltLeft} 次` : '当前未开放',
            col2: `言灵 #${ctx.farm.mpSltYanling || '101'} · 跳过非开放时段：${ctx.farm.mpSltSkipTime ? '是' : '否'}`,
            status: ctx.farm.mpAutoTrialTower ? '自动托管中' : '手动模式',
            action: { label: '执行试炼塔', actionId: 'towers_arena' },
        },
        {
            id: 'mp-b-yz',
            name: '家族远征（自动组队与攻打）',
            col1: `目标关卡 Lv.${ctx.farm.mpYzLevel || 36}`,
            col2: `自动组队：${ctx.farm.mpYzAutoTeam ? '开启' : '关闭'}`,
            status: ctx.farm.mpAutoFamilyBattles ? '自动托管中' : '手动模式',
            action: { label: '执行远征', actionId: 'family_battles' },
        },
        {
            id: 'mp-b-jzz',
            name: '家族战（阵容 / 言灵 / 药剂）',
            col1: num(dj.ecode, -1) === 0 ? `积分 ${jzzScore} · 药剂 ${jzzBottle}` : '休战 / 未开启',
            col2: `言灵 #${ctx.farm.mpJzzYanling || '101'} · 药剂自动使用：${ctx.farm.mpAutoJzzPotion ? '开启' : '关闭'}`,
            status: ctx.farm.mpAutoFamilyBattles ? '自动托管中' : '手动模式',
            action: { label: '执行家族战', actionId: 'family_battles' },
        },
        {
            id: 'mp-b-zxz',
            name: '诛仙阵',
            col1: num(dz.ecode, -1) === 0 ? `阵营/个人积分 ${zxzScore}` : '休战 / 未开启',
            col2: `${ctx.farm.mpZxzTeamMode === '2' ? '指定守卫' : '按战力编队'} · ${num(dz.userData?.isTeamLocked) === 1 ? '已锁队' : '未锁队'} · 自动领奖${ctx.farm.mpZxzAutoReward ? '开启' : '关闭'}`,
            status: ctx.farm.mpZxzEnable ? '自动巡检中' : '巡检关闭',
            action: { label: '执行诛仙阵巡检', actionId: 'zxz_run' },
        },
        {
            id: 'mp-b-tsmj',
            name: '探索秘境（3队编队 / 锁队 / 双图日奖抽奖）',
            col1: num(dm.ecode, -1) === 0 ? `进度 ${tsmjF1}/10 关 · ${tsmjLock ? '已锁队' : '未锁队'}` : String(dm.direction || '不在开放期'),
            col2: `路线 #${ctx.farm.mpTsmjChoice || '1'} · 言灵 #${ctx.farm.mpTsmjYanling || '101'}`,
            status: ctx.farm.mpTsmjEnable ? '自动托管中' : '待开启',
            action: { label: '探索秘境', actionId: 'tsmj' },
        },
        {
            id: 'mp-b-daily',
            name: '魔法池周期日常（寻宝阁 / 精进 / 星海 / 仙府 / 灵脉 / 至臻 / 碧落 / 大富翁）',
            col1: '8 项周期日常模块',
            col2: '自动巡检并领取当期可用次数、探索与进度礼包',
            status: ctx.farm.mpAutoDailyModules ? '自动托管中' : '手动模式',
            action: { label: '执行日常', actionId: 'magic_daily' },
        },
        {
            id: 'mp-b-week',
            name: '魔法池周常福利（周礼1 / 周礼2 / 言灵七日礼 / 星宫玄元榜奖）',
            col1: `周礼1 ${ctx.farm.mpAutoWeek1Gift ? '开' : '关'} · 周礼2 ${ctx.farm.mpAutoWeek2Gift ? '开' : '关'}`,
            col2: '自动领取周常免费礼包、言灵七日礼及上月排行榜奖励',
            status: ctx.farm.mpAutoWeekGifts ? '自动托管中' : '手动模式',
            action: { label: '领周常礼', actionId: 'week_gifts' },
        },
    ];
    return { ok: true, metrics, rows };
}
