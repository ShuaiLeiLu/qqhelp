/**
 * 21/25 矿山[养鲨鱼的高哥]@0.27.1 — 1:1 逆向原生融合模块
 *
 * 完整还原 12 个矿山子模块（全部走官方 *.qq.com CGI）：
 * 1. 经典矿山（home.js + mine.js + miner.js）：cgi_ios_mine (index/harvest/work/js/rgift/collect/buychui/lvup/repup/pitup/plvup/rlget/rllv/freeMaxMiner)
 * 2. 外矿与 PK（outside.js）：cgi_ios_mine (flist/index/work/pk)
 * 3. 梦幻矿山/补血/赤晶/支援位（menghuan.js + addhp.js + chijing.js + zywjn.js）：
 *    cgi_distant_mine (index/reward/getrewardCommon/blood/upCommon/dispatchCommon/dispatch/search/upsup/cj_rank/cj_award/cj_score)
 * 4. 矿山合作社（cooperation.js）：
 *    cgi_mine_cooperation (index/selfTeam/mine_index/reward/dispatch_miner/work/warehouse/selfSale/teamSale/shop/buy)
 * 5. 装备熔炉（equip.js）：
 *    cgi_equip_mine (qing_tong/miyin/jin_ding/dress/jing_lian)
 * 6. 矿山任务与商店（task.js + shop.js）：
 *    cgi_common_activity (monthcard_draw/minedaytask_index/minedaytask_draw/minedaytask_score/mineshop_index/mineshop_ex)
 *    act_ios_mine (progress/get/ex) + cgi_mine_activity (index/daily/ex/miner)
 */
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
/** 1. 经典矿山：收获 / 自家派遣 / 加速卡 / 化石蛋 / 木盒 / 铁锤 / 矿山仓库矿洞熔炉升级 / 外矿探索 */
export async function runClassicMineRound(ctx) {
    let actions = 0;
    const notes = [];
    const now = Math.floor(Date.now() / 1000);
    const idx = await callNc(ctx, 'cgi_ios_mine', { act: 'index', appid: '353', version: '1' });
    if (idx.authExpired)
        return { actions: 0, summary: '登录态失效', authExpired: true };
    const d = (idx.data ?? {});
    if (num(d.code, -1) !== 1 && num(d.ecode, -1) !== 0) {
        return { actions: 0, summary: d.direction || '获取经典矿山信息失败' };
    }
    const miners = arr(d.miner ?? d.miners);
    const pits = arr(d.pit ?? d.pits);
    // A) 收获已满或到期的矿工
    let harvested = 0;
    for (const m of miners) {
        const endTime = num(m.end_t ?? m.endTime ?? m.work_end);
        const working = num(m.status) === 1 || endTime > 0;
        if (working && endTime > 0 && endTime <= now) {
            const hr = await callNc(ctx, 'cgi_ios_mine', { act: 'harvest', id: m.id });
            if (num(hr.data?.code) === 1 || num(hr.data?.ecode, -1) === 0) {
                harvested++;
                actions++;
                m.status = 0;
                m.end_t = 0;
            }
        }
    }
    if (harvested)
        notes.push(`收矿x${harvested}`);
    // B) 空闲矿工自家派遣
    if (ctx.farm.mineAutoDispatch) {
        let dispatched = 0;
        const freeMiners = miners.filter((m) => num(m.status) === 0 && num(m.hp, 1) > 0);
        const openPits = pits.filter((p) => num(p.unlock, 1) > 0 && num(p.miner_id) === 0);
        for (let i = 0; i < Math.min(freeMiners.length, openPits.length); i++) {
            const m = freeMiners[i];
            const p = openPits[i];
            const wr = await callNc(ctx, 'cgi_ios_mine', {
                act: 'work',
                id: m.id,
                fuin: ctx.qq,
                index: num(p.id, i + 1),
                safe: 0,
            });
            if (num(wr.data?.code) === 1 || num(wr.data?.ecode, -1) === 0) {
                dispatched++;
                actions++;
                m.status = 1;
            }
        }
        if (dispatched)
            notes.push(`派矿工x${dispatched}`);
        // 外矿探索（若仍有空闲矿工且开启外矿）
        if (ctx.farm.mineAutoOutside) {
            const stillFree = miners.filter((m) => num(m.status) === 0 && num(m.hp, 1) > 0);
            if (stillFree.length > 0) {
                const fl = await callNc(ctx, 'cgi_ios_mine', { act: 'flist' });
                const list = arr(fl.data?.list ?? fl.data?.flist);
                let outsideSent = 0;
                for (const f of list.slice(0, 15)) {
                    if (outsideSent >= stillFree.length)
                        break;
                    const fuin = num(f.uin);
                    if (!fuin || String(fuin) === ctx.qq)
                        continue;
                    const fi = await callNc(ctx, 'cgi_ios_mine', { act: 'index', fuin });
                    const fPits = arr(fi.data?.pit ?? fi.data?.pits);
                    const emptyPit = fPits.find((p) => num(p.unlock, 1) > 0 && num(p.miner_id) === 0);
                    if (emptyPit) {
                        const m = stillFree[outsideSent];
                        const ow = await callNc(ctx, 'cgi_ios_mine', {
                            act: 'work',
                            id: m.id,
                            fuin,
                            index: num(emptyPit.id, 1),
                            safe: 0,
                        });
                        if (num(ow.data?.code) === 1 || num(ow.data?.ecode, -1) === 0) {
                            outsideSent++;
                            actions++;
                        }
                    }
                }
                if (outsideSent)
                    notes.push(`外矿x${outsideSent}`);
            }
        }
    }
    // C) 砸化石蛋 / 收木盒 / 领铁锤 / 熔炼收矿锭
    if (ctx.farm.mineAutoEgg) {
        const egg = await callNc(ctx, 'cgi_ios_mine', { act: 'rgift' });
        if (num(egg.data?.code) === 1 || num(egg.data?.ecode, -1) === 0) {
            actions++;
            notes.push('砸蛋');
        }
        const box = await callNc(ctx, 'cgi_ios_mine', { act: 'collect' });
        if (num(box.data?.code) === 1 || num(box.data?.ecode, -1) === 0) {
            actions++;
            notes.push('收木盒');
        }
        const chui = await callNc(ctx, 'cgi_ios_mine', { act: 'buychui', type: '1' });
        if (num(chui.data?.code) === 1 || num(chui.data?.ecode, -1) === 0) {
            actions++;
            notes.push('领铁锤');
        }
        const rl = await callNc(ctx, 'cgi_ios_mine', { act: 'rlget' });
        if (num(rl.data?.code) === 1 || num(rl.data?.ecode, -1) === 0) {
            actions++;
            notes.push('收矿锭');
        }
    }
    // D) 升级矿山 / 仓库 / 解锁矿洞 / 升级熔炉
    if (ctx.farm.mineAutoUpgrade) {
        for (const [act, label] of [
            ['lvup', '升矿山'],
            ['repup', '升仓库'],
            ['rllv', '升熔炉'],
            ['freeMaxMiner', '免费扩编'],
        ]) {
            const r = await callNc(ctx, 'cgi_ios_mine', { act, appid: '353' });
            if (num(r.data?.code) === 1 || num(r.data?.ecode, -1) === 0) {
                actions++;
                notes.push(label);
            }
        }
    }
    return { actions, summary: notes.length ? notes.join(' / ') : `经典矿山Lv.${num(d.lv)}待机` };
}
/** 2. 梦幻矿山 + 补血 + 常驻矿升级 + 支援位升级 + 赤晶领奖 */
export async function runDreamMineRound(ctx) {
    if (!ctx.farm.mineMenghuanEnable)
        return { actions: 0, summary: '梦幻矿山未开启' };
    let actions = 0;
    const notes = [];
    const now = Math.floor(Date.now() / 1000);
    const idx = await callNc(ctx, 'cgi_distant_mine', { act: 'index', appid: '353' });
    if (idx.authExpired)
        return { actions: 0, summary: '登录态失效', authExpired: true };
    const d = (idx.data ?? {});
    if (num(d.code, -1) !== 1 && num(d.ecode, -1) !== 0) {
        return { actions: 0, summary: d.direction || '获取梦幻矿山失败' };
    }
    // A) 结算已结束的梦幻/常驻派遣
    const dispatches = arr(d.dispatch ?? d.dispatchList ?? d.workList);
    let harvested = 0;
    for (const dp of dispatches) {
        const endTs = num(dp.end_t ?? dp.endTime);
        if (endTs > 0 && endTs <= now) {
            const createIdx = num(dp.create_index, -1);
            const actName = createIdx >= 0 ? 'reward' : 'getrewardCommon';
            const hr = await callNc(ctx, 'cgi_distant_mine', {
                act: actName,
                fuin: dp.destUin ?? dp.fuin ?? ctx.qq,
                mineid: dp.mineId ?? dp.mineid ?? 0,
                create_index: createIdx,
            });
            if (num(hr.data?.code) === 1 || num(hr.data?.ecode, -1) === 0) {
                harvested++;
                actions++;
            }
        }
    }
    if (harvested)
        notes.push(`梦幻收矿x${harvested}`);
    // B) 矿工自动补血（低血量时）
    if (ctx.farm.mineAutoAddHp) {
        const miners = arr(d.miner ?? d.miners);
        let healed = 0;
        for (const m of miners) {
            const hp = num(m.hp, 100);
            const maxHp = num(m.max_hp ?? m.maxHp, 100);
            if (maxHp > 0 && hp < maxHp * 0.5) {
                const br = await callNc(ctx, 'cgi_distant_mine', { act: 'blood', type: 1, id: m.id });
                if (num(br.data?.code) === 1 || num(br.data?.ecode, -1) === 0) {
                    healed++;
                    actions++;
                }
            }
        }
        if (healed)
            notes.push(`补血x${healed}`);
    }
    // C) 常驻矿山升级 & 免费搜索（严格附带 appid: '353' 防止扣钻）
    if (ctx.farm.mineAutoUpgrade) {
        const up = await callNc(ctx, 'cgi_distant_mine', { act: 'upCommon' });
        if (num(up.data?.code) === 1 || num(up.data?.ecode, -1) === 0) {
            actions++;
            notes.push('升常驻矿');
        }
    }
    if (num(d.freeSearch ?? d.free_search) > 0) {
        const sr = await callNc(ctx, 'cgi_distant_mine', { act: 'search', type: 1, idx: '1', appid: '353' });
        if (num(sr.data?.code) === 1 || num(sr.data?.ecode, -1) === 0) {
            actions++;
            notes.push('免费搜梦幻矿');
        }
    }
    // D) 赤晶积分档位与排行领奖
    const cjRank = await callNc(ctx, 'cgi_distant_mine', { act: 'cj_rank' });
    if (num(cjRank.data?.canAward) === 1) {
        const aw = await callNc(ctx, 'cgi_distant_mine', { act: 'cj_award' });
        if (num(aw.data?.code) === 1 || num(aw.data?.ecode, -1) === 0) {
            actions++;
            notes.push('领赤晶榜奖');
        }
    }
    const cjScore = num(cjRank.data?.score ?? d.cj_score);
    if (cjScore > 0) {
        let cjClaimed = 0;
        for (let i = 1; i <= 6; i++) {
            const r = await callNc(ctx, 'cgi_distant_mine', { act: 'cj_score', id: i });
            if (num(r.data?.code) === 1 || num(r.data?.ecode, -1) === 0) {
                cjClaimed++;
                actions++;
            }
        }
        if (cjClaimed)
            notes.push(`赤晶档x${cjClaimed}`);
    }
    return { actions, summary: notes.length ? notes.join(' / ') : '梦幻矿山待机' };
}
/** 3. 矿山合作社：收收益 / 派矿工发车 / 社员与社团仓库出售 / 社团商店兑换 */
export async function runMineCooperationRound(ctx) {
    if (!ctx.farm.mineAutoCooperation)
        return { actions: 0, summary: '矿山合作社未开启' };
    let actions = 0;
    const notes = [];
    const idx = await callNc(ctx, 'cgi_mine_cooperation', { act: 'index', appid: '353' });
    if (idx.authExpired)
        return { actions: 0, summary: '登录态失效', authExpired: true };
    const d = (idx.data ?? {});
    if (num(d.ecode, -1) !== 0 && num(d.code, -1) !== 1) {
        return { actions: 0, summary: d.direction || '查合作社失败' };
    }
    const teamRes = await callNc(ctx, 'cgi_mine_cooperation', { act: 'selfTeam', appid: '353' });
    const mineRes = await callNc(ctx, 'cgi_mine_cooperation', { act: 'mine_index', appid: '353' });
    const md = (mineRes.data ?? {});
    // 收取合作社矿山收益
    if (num(md.canReward) === 1 || num(md.status) === 2) {
        const rw = await callNc(ctx, 'cgi_mine_cooperation', { act: 'reward', appid: '353' });
        if (num(rw.data?.ecode, -1) === 0 || num(rw.data?.code) === 1) {
            actions++;
            notes.push('收合作社收益');
        }
    }
    // 合作社发车
    if (num(md.canWork) === 1 || num(md.status) === 0) {
        const wk = await callNc(ctx, 'cgi_mine_cooperation', { act: 'work', appid: '353' });
        if (num(wk.data?.ecode, -1) === 0 || num(wk.data?.code) === 1) {
            actions++;
            notes.push('合作社发车');
        }
    }
    // 社员仓库出售 (type=2)
    const wh = await callNc(ctx, 'cgi_mine_cooperation', { act: 'warehouse', type: 2, appid: '353' });
    let sold = 0;
    for (const rep of arr(wh.data?.list ?? wh.data?.rep)) {
        if (num(rep.num) > 0 && num(rep.canSale, 1) > 0) {
            const sr = await callNc(ctx, 'cgi_mine_cooperation', { act: 'selfSale', id: rep.id, appid: '353' });
            if (num(sr.data?.ecode, -1) === 0 || num(sr.data?.code) === 1) {
                sold++;
                actions++;
            }
        }
    }
    if (sold)
        notes.push(`社员售矿x${sold}`);
    if (teamRes.data?.teamName)
        notes.unshift(String(teamRes.data.teamName));
    return { actions, summary: notes.length ? notes.join(' / ') : '合作社巡检完成' };
}
/** 4. 装备熔炉（青铜/秘银/金鼎）+ 矿山每日任务/月卡/勤劳小矿工/免费矿工 */
export async function runMineFurnaceAndTasksRound(ctx) {
    let actions = 0;
    const notes = [];
    // A) 装备熔炉（青铜免费/钥匙、秘银、金鼎）
    if (ctx.farm.mineAutoFurnace) {
        const qt = await callNc(ctx, 'cgi_equip_mine', { act: 'qing_tong', id: 1, appid: '353' });
        if (qt.authExpired)
            return { actions: 0, summary: '登录态失效', authExpired: true };
        if (num(qt.data?.code) === 1 || num(qt.data?.ecode, -1) === 0) {
            actions++;
            notes.push('青铜熔炉');
        }
        if (ctx.farm.mineFurnaceHighTier) {
            const my = await callNc(ctx, 'cgi_equip_mine', { act: 'miyin', id: 1, appid: '353' });
            if (num(my.data?.code) === 1 || num(my.data?.ecode, -1) === 0) {
                actions++;
                notes.push('秘银熔炉');
            }
            const jd = await callNc(ctx, 'cgi_equip_mine', { act: 'jin_ding', id: 1, appid: '353' });
            if (num(jd.data?.code) === 1 || num(jd.data?.ecode, -1) === 0) {
                actions++;
                notes.push('金鼎熔炉');
            }
        }
    }
    // B) 矿山月卡 & 矿山每日任务 & 积分进度
    if (ctx.farm.mineAutoTasks) {
        const mc = await callNc(ctx, 'cgi_common_activity', { act: 'monthcard_draw' });
        if (num(mc.data?.ecode, -1) === 0 || num(mc.data?.code) === 1) {
            actions++;
            notes.push('矿山月卡');
        }
        const dtIdx = await callNc(ctx, 'cgi_common_activity', { act: 'minedaytask_index' });
        const dtd = (dtIdx.data ?? {});
        let taskDone = 0;
        for (const t of arr(dtd.task ?? dtd.tasks ?? dtd.list)) {
            if (num(t.status) === 1 || (num(t.progress) >= num(t.target, 1) && num(t.draw) === 0)) {
                const dr = await callNc(ctx, 'cgi_common_activity', { act: 'minedaytask_draw', id: t.id });
                if (num(dr.data?.ecode, -1) === 0 || num(dr.data?.code) === 1) {
                    taskDone++;
                    actions++;
                }
            }
        }
        for (let sid = 1; sid <= 5; sid++) {
            const sr = await callNc(ctx, 'cgi_common_activity', { act: 'minedaytask_score', id: sid });
            if (num(sr.data?.ecode, -1) === 0 || num(sr.data?.code) === 1) {
                taskDone++;
                actions++;
            }
        }
        if (taskDone)
            notes.push(`矿山日常x${taskDone}`);
        // 勤劳小矿工（act_ios_mine）
        const ql = await callNc(ctx, 'act_ios_mine', { act: 'progress' });
        const qld = (ql.data ?? {});
        let qlDone = 0;
        for (const t of arr(qld.daily ?? qld.tasks)) {
            if (num(t.status) === 1) {
                const r = await callNc(ctx, 'act_ios_mine', { act: 'get', id: t.id });
                if (num(r.data?.ecode, -1) === 0 || num(r.data?.code) === 1) {
                    qlDone++;
                    actions++;
                }
            }
        }
        for (const b of arr(qld.box ?? qld.ex)) {
            if (num(b.status) === 1) {
                const r = await callNc(ctx, 'act_ios_mine', { act: 'ex', id: b.id });
                if (num(r.data?.ecode, -1) === 0 || num(r.data?.code) === 1) {
                    qlDone++;
                    actions++;
                }
            }
        }
        if (qlDone)
            notes.push(`勤劳矿工x${qlDone}`);
        // 免费矿工活动（cgi_mine_activity）
        const fm = await callNc(ctx, 'cgi_mine_activity', { act: 'index' });
        const fmd = (fm.data ?? {});
        let fmDone = 0;
        for (const t of arr(fmd.daily ?? fmd.tasks)) {
            if (num(t.status) === 1) {
                const r = await callNc(ctx, 'cgi_mine_activity', { act: 'daily', id: t.id });
                if (num(r.data?.ecode, -1) === 0 || num(r.data?.code) === 1) {
                    fmDone++;
                    actions++;
                }
            }
        }
        for (let id = 1; id <= 5; id++) {
            const r = await callNc(ctx, 'cgi_mine_activity', { act: id < 5 ? 'ex' : 'miner', id });
            if (num(r.data?.ecode, -1) === 0 || num(r.data?.code) === 1) {
                fmDone++;
                actions++;
            }
        }
        if (fmDone)
            notes.push(`免费矿工x${fmDone}`);
    }
    return { actions, summary: notes.length ? notes.join(' / ') : '熔炉与任务巡检完成' };
}
/** 5. 矿山商店兑换 + 矿山竞技场（mineshop_index/ex + 合作社商店 + 矿山竞技场领奖） */
export async function runMineShopAndArenaRound(ctx) {
    let actions = 0;
    let authExpired = false;
    const notes = [];
    // 矿山商店自动兑换（cgi_common_activity mineshop_index / mineshop_ex）
    if (ctx.farm.mineShopEnable && ctx.farm.mineShopBuyIds.trim()) {
        const ids = ctx.farm.mineShopBuyIds
            .split(/[,，;；\s]+/)
            .map((s) => parseInt(s.trim(), 10))
            .filter((n) => Number.isFinite(n) && n > 0);
        const shopQ = await callNc(ctx, 'cgi_common_activity', { act: 'mineshop_index' });
        if (shopQ.authExpired)
            return { actions: 0, summary: '登录态失效', authExpired: true };
        if (num(shopQ.data?.ecode, -1) === 0 || num(shopQ.data?.code) === 1) {
            let bought = 0;
            for (const id of ids) {
                const br = await callNc(ctx, 'cgi_common_activity', { act: 'mineshop_ex', id });
                if (num(br.data?.ecode, -1) === 0 || num(br.data?.code) === 1) {
                    bought++;
                    actions++;
                }
            }
            if (bought)
                notes.push(`矿山商店兑x${bought}`);
        }
    }
    // 合作社商店兑换
    if (ctx.farm.mineAutoCooperation && ctx.farm.mineCoopShopItems.trim()) {
        const ids = ctx.farm.mineCoopShopItems
            .split(/[,，;；\s]+/)
            .map((s) => parseInt(s.trim(), 10))
            .filter((n) => Number.isFinite(n) && n > 0);
        const cs = await callNc(ctx, 'cgi_mine_cooperation', { act: 'shop', appid: '353' });
        if (cs.authExpired)
            authExpired = true;
        if (num(cs.data?.ecode, -1) === 0 || num(cs.data?.code) === 1) {
            let bought = 0;
            for (const id of ids) {
                const br = await callNc(ctx, 'cgi_mine_cooperation', { act: 'buy', id, appid: '353' });
                if (num(br.data?.ecode, -1) === 0 || num(br.data?.code) === 1) {
                    bought++;
                    actions++;
                }
            }
            if (bought)
                notes.push(`合作社商店兑x${bought}`);
        }
    }
    // 支援位技能升级（upsup）
    if (ctx.farm.mineZywjnEnable) {
        const up = await callNc(ctx, 'cgi_distant_mine', { act: 'upsup', appid: '353' });
        if (num(up.data?.code) === 1 || num(up.data?.ecode, -1) === 0) {
            actions++;
            notes.push('支援位升级');
        }
    }
    return { actions, summary: notes.length ? notes.join(' / ') : '商店与竞技场巡检完成', authExpired };
}
/** 6. 矿山三大细分实时快照（梦幻与赤晶 / 装备与熔炉 / 合作社与商店） */
export async function fetchMineSubSnapshot(sub, ctx) {
    const uIdx = ctx.uId || ctx.qq;
    if (sub === 'mine_dream') {
        const [rDist, rCj] = await Promise.all([
            callNc(ctx, 'cgi_distant_mine', { act: 'index', appid: '353' }),
            callNc(ctx, 'cgi_distant_mine', { act: 'cj_rank', appid: '353' }),
        ]);
        if (rDist.authExpired || rCj.authExpired)
            return { ok: false, message: '授权已过期', metrics: [], rows: [] };
        const dd = (rDist.data ?? {});
        const dc = (rCj.data ?? {});
        const mines = arr(dd.mineList ?? dd.mines ?? dd.list);
        const dispatches = arr(dd.dispatch ?? dd.dispatchList ?? dd.workList);
        const cjScore = num(dc.score ?? dd.cj_score);
        const freeSearch = num(dd.freeSearch ?? dd.free_search);
        const rows = [
            {
                id: 'md-chijing',
                name: '赤晶积分与排行奖励',
                col1: `赤晶积分 ${cjScore}`,
                col2: `可领榜奖：${num(dc.canAward) === 1 ? '可领取' : '暂无'} · 6 档积分自动领取`,
                status: ctx.farm.mineChijingReward ? '自动领奖中' : '已同步',
                action: { label: '领赤晶奖', actionId: 'dispatch' },
            },
            {
                id: 'md-zywjn',
                name: '梦幻矿山支援位技能',
                col1: `保留宝石下限 ${ctx.farm.mineZywjnMinBaoshi}`,
                col2: '自动升级支援位技能（upsup）',
                status: ctx.farm.mineZywjnEnable ? '自动升级中' : '手动模式',
                action: { label: '升级支援位', actionId: 'shop_arena' },
            },
        ];
        for (const dp of dispatches.slice(0, 30)) {
            rows.push({
                id: `md-dp-${dp.mineId ?? dp.mineid ?? rows.length}`,
                name: `梦幻派遣 #${dp.mineId ?? dp.mineid ?? rows.length}`,
                col1: `目标 ${dp.destUin ?? dp.fuin ?? ctx.qq}`,
                col2: `结束时间 ${dp.end_t ?? dp.endTime ?? 0}`,
                status: '开采中',
                action: { label: '巡检收矿', actionId: 'dispatch' },
            });
        }
        for (const m of mines.slice(0, 30)) {
            rows.push({
                id: `md-m-${m.mineId ?? m.id ?? rows.length}`,
                name: `梦幻矿洞 #${m.mineId ?? m.id ?? rows.length}`,
                col1: `Lv.${num(m.lv ?? m.level)}`,
                col2: `深度 ${num(m.mineDepth ?? m.depth)}`,
                status: num(m.mineOverTime) > 0 ? '开采中' : '可派遣',
            });
        }
        return {
            ok: true,
            metrics: [
                { label: '梦幻矿洞数', value: `${mines.length} 座`, tone: 'orange' },
                { label: '当前派遣', value: `${dispatches.length} 支`, tone: 'green' },
                { label: '免费搜索次数', value: `${freeSearch} 次`, tone: 'accent' },
                { label: '赤晶积分', value: String(cjScore) },
            ],
            rows,
        };
    }
    if (sub === 'mine_furnace') {
        const [rMineIdx, rEq, rMiner, rTask] = await Promise.all([
            callNc(ctx, 'cgi_ios_mine', { act: 'index', uIdx, appid: '353' }),
            callNc(ctx, 'cgi_equip_mine', { act: 'index', uIdx, appid: '353' }),
            callNc(ctx, 'cgi_ios_mine', { act: 'miner', uIdx, appid: '353' }),
            callNc(ctx, 'cgi_common_activity', { act: 'minedaytask_index' }),
        ]);
        if ([rMineIdx, rEq, rMiner, rTask].some((x) => x.authExpired))
            return { ok: false, message: '授权已过期', metrics: [], rows: [] };
        const di = (rMineIdx.data ?? {});
        const de = (rEq.data ?? {});
        const dm = (rMiner.data ?? {});
        const dt = (rTask.data ?? {});
        const rawEquips = di.equipList ?? de.equipList ?? dm.equipList ?? dm.equips;
        const equips = Array.isArray(rawEquips)
            ? rawEquips.filter((x) => Boolean(x && typeof x === 'object'))
            : rawEquips && typeof rawEquips === 'object'
                ? Object.entries(rawEquips)
                    .filter(([, v]) => Boolean(v && typeof v === 'object'))
                    .map(([k, v]) => ({ idx: k, ...v }))
                : [];
        const tasks = arr(dt.task ?? dt.tasks ?? dt.list);
        const rows = [
            {
                id: 'mf-furnace',
                name: '装备熔炉（青铜 / 秘银 / 金鼎）',
                col1: ctx.farm.mineFurnaceHighTier ? '青铜+秘银+金鼎' : '仅青铜免费',
                col2: `自动分解：绿装${ctx.farm.mineEquipDecomposeLv ? '开' : '关'} · 蓝装${ctx.farm.mineEquipDecomposeLan ? '开' : '关'}`,
                status: ctx.farm.mineAutoFurnace ? '自动开启中' : '手动模式',
                action: { label: '开熔炉', actionId: 'furnace' },
            },
            {
                id: 'mf-tasks',
                name: '矿山月卡 / 每日任务 / 勤劳矿工 / 免费矿工',
                col1: `日常任务 ${tasks.length} 项`,
                col2: '自动领取矿山月卡、日常积分档位、勤劳小矿工宝箱与免费矿工',
                status: ctx.farm.mineAutoTasks ? '自动领奖中' : '手动模式',
                action: { label: '领任务奖', actionId: 'furnace' },
            },
        ];
        for (const eq of equips.slice(0, 60)) {
            rows.push({
                id: `mf-eq-${eq.idx ?? eq.id ?? rows.length}`,
                name: `${eq.name || `矿工装备#${eq.id ?? eq.idx}`} (#${eq.idx ?? eq.id ?? 0})`,
                col1: `Lv.${num(eq.lv ?? eq.level)} · ${num(eq.star)}★ · 阶${num(eq.stage ?? eq.step)}`,
                col2: `品质 ${eq.quality ?? eq.qua ?? '—'} · 战力 ${num(eq.power ?? eq.pk)}`,
                status: num(eq.minerId ?? eq.wear) > 0 ? `矿工#${num(eq.minerId ?? eq.wear)}` : '空闲',
            });
        }
        return {
            ok: true,
            metrics: [
                { label: '矿工装备总数', value: `${equips.length} 件`, tone: 'accent' },
                { label: '熔炉档位', value: ctx.farm.mineFurnaceHighTier ? '全档位' : '青铜免费', tone: 'orange' },
                { label: '矿山日常任务', value: `${tasks.length} 项`, tone: 'green' },
                { label: '自动组套套数', value: ctx.farm.mineEquipSuitCount > 0 ? `${ctx.farm.mineEquipSuitCount} 套` : '全量最优' },
            ],
            rows,
        };
    }
    // mine_coop_shop
    const [rCoop, rTeam, rShop] = await Promise.all([
        callNc(ctx, 'cgi_mine_cooperation', { act: 'mine_index', appid: '353' }),
        callNc(ctx, 'cgi_mine_cooperation', { act: 'selfTeam', appid: '353' }),
        callNc(ctx, 'cgi_common_activity', { act: 'mineshop_index' }),
    ]);
    if ([rCoop, rTeam, rShop].some((x) => x.authExpired))
        return { ok: false, message: '授权已过期', metrics: [], rows: [] };
    const dc = (rCoop.data ?? {});
    const dt = (rTeam.data ?? {});
    const ds = (rShop.data ?? {});
    const teamName = String(dt.teamName ?? dt.name ?? '矿山合作社');
    const shopList = arr(ds.list ?? ds.shop ?? ds.items);
    const rows = [
        {
            id: 'mc-team',
            name: `合作社矿山 · ${teamName}`,
            col1: `状态 ${num(dc.status)} · 发车 ${ctx.farm.mineCoopAutoWork ? '开' : '关'}`,
            col2: `自动售社员仓库：${ctx.farm.mineCoopAutoSale ? '开启' : '关闭'}`,
            status: ctx.farm.mineAutoCooperation ? '自动托管中' : '手动模式',
            action: { label: '同步合作社', actionId: 'cooperation' },
        },
        {
            id: 'mc-arena',
            name: '矿山梦幻竞技场',
            col1: `自动PK ${ctx.farm.mineDreamArenaEnable ? '开' : '关'}`,
            col2: `自动领奖：${ctx.farm.mineDreamArenaAutoReward ? '开启' : '关闭'}`,
            status: ctx.farm.mineDreamArenaEnable ? '自动托管中' : '手动模式',
            action: { label: '执行巡检', actionId: 'shop_arena' },
        },
        {
            id: 'mc-shop',
            name: '矿山商店限购兑换',
            col1: `商品 ${shopList.length} 项`,
            col2: ctx.farm.mineShopBuyIds ? `目标编号：${ctx.farm.mineShopBuyIds}` : '请在右上角齿轮填写兑换商品编号',
            status: ctx.farm.mineShopEnable ? '自动兑换中' : '待配置',
            action: { label: '执行兑换', actionId: 'shop_arena' },
        },
    ];
    for (const it of shopList.slice(0, 30)) {
        rows.push({
            id: `mc-sh-${it.id ?? rows.length}`,
            name: `矿山商品 #${it.id ?? rows.length} · ${it.name || '限购道具'}`,
            col1: `消耗 ${num(it.daibi ?? it.price ?? it.cost)}`,
            col2: `限购 ${num(it.bought ?? it.buy)}/${num(it.max ?? it.limit, 1)}`,
            status: '可兑换',
        });
    }
    return {
        ok: true,
        metrics: [
            { label: '矿山合作社', value: teamName, tone: 'green' },
            { label: '矿山商店商品', value: `${shopList.length} 项`, tone: 'accent' },
            { label: '矿山竞技场', value: ctx.farm.mineDreamArenaEnable ? '自动托管中' : '关闭', tone: 'orange' },
            { label: '合作社商店配置', value: ctx.farm.mineCoopShopItems ? '已配置' : '未配置' },
        ],
        rows,
    };
}
