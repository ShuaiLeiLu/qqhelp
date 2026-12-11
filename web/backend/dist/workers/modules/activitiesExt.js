/**
 * 活动[戒]@2.7.1 魔法池周期任务与专项互动活动
 *
 * 魔法池周期任务按以下接口处理。
 * 魔法池周期任务活动（FarmMoFaChi.js）：
 *    - {!nc}query { act: '2245001', appid: '353' }
 *    - 精确阈值表 gift_limit (l1..l52) + 任务领奖 {!nc}exchange { act: '2245002', id: completeTimes + i * 10, appid: '353' }
 *    - 累进阶段 [4, 8, 12] 位掩码 (score_ex_flag & (1 << i)) === 0 领奖 {!nc}exchange { act: '2245003', id: i + 1, appid: '353' }
 */
export const GIFT_LIMIT_2245 = {
    l1: 1, l2: 5, l3: 10,
    l11: 1, l12: 3, l13: 5,
    l21: 1, l22: 3,
    l31: 5, l32: 10, l33: 30,
    l41: 5, l42: 10, l43: 30,
    l51: 1, l52: 2,
};
function num(v, def = 0) {
    const n = Number(v);
    return Number.isFinite(n) ? n : def;
}
function arr(v) {
    return Array.isArray(v) ? v : [];
}
/** 执行活动[戒]的魔法池周期任务。 */
export async function runActivitiesExtRound(ctx) {
    let actions = 0;
    let authExpired = false;
    const notes = [];
    // 魔法池周期任务活动（2245001 / 2245002 / 2245003）
    const mfIdx = await ctx.cgi.callShark('nc', 'query', {
        act: 2245001,
        appid: 353,
    });
    if (mfIdx.authExpired) {
        authExpired = true;
        return { actions, summary: '登录态失效', authExpired };
    }
    const mfd = (mfIdx.data ?? {});
    if (num(mfd.ecode, -1) === 0) {
        const completeList = arr(mfd.mission_complete_times_list).map((v) => num(v));
        const exList = arr(mfd.mission_ex_times_list).map((v) => num(v));
        const subList = arr(mfd.sub_mission_complete_times).map((v) => num(v));
        let score = num(mfd.score);
        let taskClaimed = 0;
        for (let i = 0; i < completeList.length; i++) {
            for (let j = 0; j < 3; j++) {
                if (completeList[i] > (exList[i] ?? 0)) {
                    const exId = completeList[i] + i * 10;
                    const ex = await ctx.cgi.callShark('nc', 'exchange', {
                        act: 2245002,
                        id: exId,
                        appid: 353,
                    });
                    const ecode = num(ex.data?.ecode, -1);
                    if (ecode === 0) {
                        score++;
                        exList[i] = (exList[i] ?? 0) + 1;
                        const nextKey = `l${completeList[i] + i * 10 + 1}`;
                        if (GIFT_LIMIT_2245[nextKey] && GIFT_LIMIT_2245[nextKey] <= (subList[i] ?? 0)) {
                            completeList[i]++;
                        }
                        taskClaimed++;
                        actions++;
                    }
                    else if (ecode === -10 || String(ex.data?.direction || '') === '已经领取过了') {
                        exList[i] = completeList[i];
                    }
                    else {
                        break;
                    }
                }
            }
        }
        // 累进阶段 [4, 8, 12] 领奖（2245003）
        const thresholds = [4, 8, 12];
        const flag = num(mfd.score_ex_flag);
        let stepClaimed = 0;
        for (let i = 0; i < thresholds.length; i++) {
            if (score >= thresholds[i] && (flag & (1 << i)) === 0) {
                const sr = await ctx.cgi.callShark('nc', 'exchange', {
                    act: 2245003,
                    id: i + 1,
                    appid: 353,
                });
                if (num(sr.data?.ecode, -1) === 0) {
                    stepClaimed++;
                    actions++;
                }
            }
        }
        if (taskClaimed || stepClaimed) {
            notes.push(`魔法池任务2245(任务x${taskClaimed}/阶段x${stepClaimed})`);
        }
    }
    return {
        actions,
        summary: notes.length ? notes.join(' / ') : '活动增量巡检完成',
        authExpired,
    };
}
function parseNums(raw) {
    return String(raw || '')
        .split(/[^0-9]+/)
        .map((x) => parseInt(x, 10))
        .filter((n) => Number.isFinite(n) && n > 0);
}
/** 执行 9 个重度多步骤互动活动完整协议状态机（严格忠实 农•活动[番茄] + 活动[戒] 逆向 CGI） */
export async function runSpecialInteractiveActivity(ctx, key, manual = false) {
    const f = ctx.farm;
    let actions = 0;
    const notes = [];
    const checkStop = (r) => {
        if (r.authExpired)
            return { actions, claimed: actions > 0, authExpired: true, summary: '登录态失效' };
        if (r.freqCooldownUntil)
            return { actions, claimed: actions > 0, cooldown: true, summary: '频率保护冷却中，稍后自动续跑' };
        return null;
    };
    if (key === 'fsrm') {
        if (!manual && !f.actFsrmEnable)
            return { actions: 0, claimed: false, summary: '浮生若梦未开启' };
        const q = await ctx.cgi.callShark('nc', 'query', { act: 2211001 });
        const st = checkStop(q);
        if (st)
            return st;
        const d = (q.data ?? {});
        if (num(d.ecode, -1) !== 0)
            return { actions: 0, claimed: false, inactive: true, summary: String(d.direction || '本期未开放') };
        const invQ = await ctx.cgi.callShark('nc', 'cgi_farm_friend', { act: 'actindex' });
        const invD = (invQ.data ?? {});
        if (f.actFsrmAutoSearch && num(d.vt202) > 0) {
            let searched = 0;
            for (let i = 0; i < Math.min(num(d.vt202), 30); i++) {
                const sr = await ctx.cgi.callShark('nc', 'exchange', { act: 2211002 });
                if (num(sr.data?.ecode, -1) !== 0)
                    break;
                searched++;
                actions++;
            }
            if (searched)
                notes.push(`搜寻x${searched}`);
        }
        const qqs = parseNums(f.actFsrmInviteQqList);
        let invited = 0;
        let reqTimes = num(invD.req_times);
        for (const qq of qqs) {
            if (reqTimes >= 10 || String(qq) === ctx.qq)
                break;
            const ir = await ctx.cgi.callShark('nc', 'cgi_farm_friend', { act: 'actshare', fuin: qq });
            if (num(ir.data?.ecode, -1) === 0 && num(ir.data?.ret, 0) === 0) {
                invited++;
                reqTimes++;
                actions++;
            }
        }
        if (invited)
            notes.push(`邀请x${invited}`);
        let handled = 0;
        const agreeModel = Number(f.actFsrmAgreeModel || 0);
        for (const res of arr(invD.response)) {
            const uin = num(res.uin);
            if (!uin)
                continue;
            const inList = qqs.includes(uin);
            const type = agreeModel === 0 ? 1 : agreeModel === 1 ? (inList ? 1 : 0) : (inList ? 1 : 0);
            if (agreeModel === 1 && !inList)
                continue;
            const ar = await ctx.cgi.callShark('nc', 'cgi_farm_friend', { act: 'actapply', type, fuin: uin });
            if (num(ar.data?.ecode, -1) === 0) {
                handled++;
                actions++;
            }
        }
        if (handled)
            notes.push(`审批x${handled}`);
        return { actions, claimed: actions > 0, summary: notes.length ? notes.join(' / ') : `在线(搜寻券${num(d.vt202)})` };
    }
    if (key === 'sjms') {
        if (!manual && !f.actSjmsEnable)
            return { actions: 0, claimed: false, summary: '舌尖美食未开启' };
        const q = await ctx.cgi.callShark('nc', 'act_ios_tt', { act: 'index', platform: 13 });
        const st = checkStop(q);
        if (st)
            return st;
        const d = (q.data ?? {});
        if (num(d.ecode, -1) !== 0)
            return { actions: 0, claimed: false, inactive: true, summary: String(d.direction || '本期未开放') };
        if (f.actSjmsFree) {
            const gr = await ctx.cgi.callShark('nc', 'act_ios_tt', { act: 'get', platform: 13 });
            if (num(gr.data?.ecode, -1) === 0) {
                actions++;
                notes.push('领体力智慧点');
            }
        }
        if (f.actSjmsCook) {
            const areas = parseNums(f.actSjmsCookArea);
            let cooked = 0;
            for (let i = 0; i < 15; i++) {
                const curArea = num(d.p_id);
                if (curArea === 0) {
                    const pl = await ctx.cgi.callShark('nc', 'act_ios_tt', { act: 'plant', platform: 13 });
                    if (num(pl.data?.ecode, -1) !== 0)
                        break;
                    Object.assign(d, pl.data || {});
                }
                if (areas.length > 0 && !areas.includes(num(d.p_id))) {
                    const cc = await ctx.cgi.callShark('nc', 'act_ios_tt', { act: 'cancel', platform: 13 });
                    if (num(cc.data?.ecode, -1) !== 0)
                        break;
                    d.p_id = 0;
                    continue;
                }
                const ck = await ctx.cgi.callShark('nc', 'act_ios_tt', { act: 'cook', platform: 13 });
                if (num(ck.data?.ecode, -1) !== 0)
                    break;
                cooked++;
                actions++;
                d.p_id = 0;
            }
            if (cooked)
                notes.push(`制作美食x${cooked}`);
        }
        if (f.actSjmsMap || f.actSjmsMeishi) {
            let exCnt = 0;
            for (let gid = 1; gid <= 14; gid++) {
                const er = await ctx.cgi.callShark('nc', 'act_ios_tt', { act: 'ex', id: gid, platform: 13 });
                if (num(er.data?.ecode, -1) === 0) {
                    exCnt++;
                    actions++;
                }
            }
            if (exCnt)
                notes.push(`礼包x${exCnt}`);
        }
        if (f.actSjmsXunzhang) {
            let randCnt = 0;
            for (let i = 0; i < 5; i++) {
                const rr = await ctx.cgi.callShark('nc', 'act_ios_tt', { act: 'random', platform: 13 });
                if (num(rr.data?.ecode, -1) !== 0)
                    break;
                randCnt++;
                actions++;
            }
            if (randCnt)
                notes.push(`勋章盒x${randCnt}`);
        }
        return { actions, claimed: actions > 0, summary: notes.length ? notes.join(' / ') : '在线巡检完成' };
    }
    if (key === 'part_conv') {
        if (!manual && !f.actPartConvEnable)
            return { actions: 0, claimed: false, summary: '矿山工具转换器未开启' };
        const q = await ctx.cgi.callShark('nc', 'cgi_common_activity', { act: 'ckdhb_exindex', appid: 353 });
        const st = checkStop(q);
        if (st)
            return st;
        const d = (q.data ?? {});
        if (num(d.ecode, -1) !== 0)
            return { actions: 0, claimed: false, inactive: true, summary: String(d.direction || '本期未开放') };
        const orders = [
            ...parseNums(f.actPartConvOrderXsmpy),
            ...parseNums(f.actPartConvOrderGjsp),
            ...parseNums(f.actPartConvOrderCjjj),
        ];
        const uniqueOrders = Array.from(new Set(orders));
        let exCnt = 0;
        for (const id of uniqueOrders.slice(0, 6)) {
            const er = await ctx.cgi.callShark('nc', 'cgi_common_activity', { act: 'ckdhb_ex', id, num: 1, appid: 353 });
            if (num(er.data?.ecode, -1) === 0) {
                exCnt++;
                actions++;
            }
        }
        if (exCnt)
            notes.push(`转换兑换x${exCnt}`);
        return { actions, claimed: actions > 0, summary: notes.length ? notes.join(' / ') : '工具转换器在线待机' };
    }
    if (key === 'wuhuamixin') {
        const q = await ctx.cgi.callShark('nc', 'query', { act: 2401001, appid: 353 });
        const st = checkStop(q);
        if (st)
            return st;
        const d = (q.data ?? {});
        if (num(d.ecode, -1) !== 0)
            return { actions: 0, claimed: false, inactive: true, summary: String(d.direction || '本期未开放') };
        await ctx.cgi.callShark('nc', 'exchange', { act: 2401005, appid: 353 });
        const sh = await ctx.cgi.callShark('nc', 'exchange', { act: 2401006, id: 3, appid: 353 });
        if (num(sh.data?.ecode, -1) === 0) {
            actions++;
            notes.push('分享汤圆');
        }
        if (f.activityAutoLottery || manual) {
            let flips = 0;
            for (let pos = 1; pos <= 9; pos++) {
                const fr = await ctx.cgi.callShark('nc', 'exchange', { act: 2401002, id: pos, appid: 353 });
                if (num(fr.data?.ecode, -1) !== 0)
                    break;
                flips++;
                actions++;
                if (f.actWuhuamixinExchange && num(fr.data?.bigPrize ?? fr.data?.next) > 0) {
                    const nx = await ctx.cgi.callShark('nc', 'exchange', { act: 2401003, appid: 353 });
                    if (num(nx.data?.ecode, -1) === 0) {
                        actions++;
                        notes.push('进下一层');
                    }
                    break;
                }
            }
            if (flips)
                notes.push(`翻牌x${flips}`);
        }
        return { actions, claimed: actions > 0, summary: notes.length ? notes.join(' / ') : '在线巡检完成' };
    }
    if (key === 'yanling_chouka') {
        const q = await ctx.cgi.callShark('nc', 'query', { act: 2314001, appid: 353 });
        const st = checkStop(q);
        if (st)
            return st;
        const d = (q.data ?? {});
        if (num(d.ecode, -1) !== 0)
            return { actions: 0, claimed: false, inactive: true, summary: String(d.direction || '本期未开放') };
        const fd = await ctx.cgi.callShark('nc', 'exchange', { act: 2314002, num: 0, appid: 353 });
        if (num(fd.data?.ecode, -1) === 0) {
            actions++;
            notes.push('免费抽');
        }
        if (!f.actYanlingFreeOnly && (f.activityAutoLottery || manual)) {
            const td = await ctx.cgi.callShark('nc', 'exchange', { act: 2314002, num: 1, appid: 353 });
            if (num(td.data?.ecode, -1) === 0) {
                actions++;
                notes.push('抽卡');
            }
        }
        const zq = await ctx.cgi.callShark('nc', 'query', { act: 2400001, id: 2, appid: 353 });
        if (num(zq.data?.ecode, -1) === 0) {
            const zr = await ctx.cgi.callShark('nc', 'exchange', { act: 2400002, id: 2001, num: 1, appid: 353 });
            if (num(zr.data?.ecode, -1) === 0) {
                actions++;
                notes.push('零元气韵');
            }
        }
        for (let i = 1; i <= 6; i++) {
            const cr = await ctx.cgi.callShark('nc', 'exchange', { act: 2314003, id: i, appid: 353 });
            if (num(cr.data?.ecode, -1) === 0) {
                actions++;
                notes.push(`累抽#${i}`);
            }
        }
        const tq = await ctx.cgi.callShark('nc', 'query', { act: 2315001, appid: 353 });
        for (const tk of arr(tq.data?.tasks ?? tq.data?.task)) {
            if (num(tk.taskid) > 0 && num(tk.status) === 1) {
                const tr = await ctx.cgi.callShark('nc', 'exchange', { act: 2315002, id: tk.taskid, appid: 353 });
                if (num(tr.data?.ecode, -1) === 0) {
                    actions++;
                    notes.push('任务奖');
                }
            }
        }
        if (f.actYanlingExchange && (f.activityAutoExchange || manual)) {
            const eq = await ctx.cgi.callShark('nc', 'query', { act: 2316001, id: 1, appid: 353 });
            if (num(eq.data?.ecode, -1) === 0) {
                const er = await ctx.cgi.callShark('nc', 'exchange', { act: 2316002, id: 1003, num: 1, appid: 353 });
                if (num(er.data?.ecode, -1) === 0) {
                    actions++;
                    notes.push('500气韵换唤灵符');
                }
            }
        }
        return { actions, claimed: actions > 0, summary: notes.length ? notes.join(' / ') : '在线巡检完成' };
    }
    if (key === 'muguang') {
        const q = await ctx.cgi.callShark('nc', 'query', { act: 2404001, appid: 353 });
        const st = checkStop(q);
        if (st)
            return st;
        const d = (q.data ?? {});
        if (num(d.ecode, -1) !== 0)
            return { actions: 0, claimed: false, inactive: true, summary: String(d.direction || '本期未开放') };
        const sq = await ctx.cgi.callShark('nc', 'query', { act: 2406001, id: 4, appid: 353 });
        if (num(sq.data?.ecode, -1) === 0) {
            const zr = await ctx.cgi.callShark('nc', 'exchange', { act: 2406002, id: 4001, num: 1, appid: 353 });
            if (num(zr.data?.ecode, -1) === 0) {
                actions++;
                notes.push('零元购');
            }
        }
        if (f.actMuguangDianji) {
            const dq = await ctx.cgi.callShark('nc', 'query', { act: 2407001, appid: 353 });
            if (num(dq.data?.ecode, -1) === 0) {
                let unlocked = 0;
                for (let k = 1; k <= 12; k++) {
                    const ur = await ctx.cgi.callShark('nc', 'exchange', { act: 2407002, id: k, appid: 353 });
                    if (num(ur.data?.ecode, -1) === 0) {
                        unlocked++;
                        actions++;
                    }
                }
                if (unlocked)
                    notes.push(`典籍解锁x${unlocked}`);
            }
        }
        if (f.actMuguangExchange && f.actMuguangGongde && (f.activityAutoExchange || manual)) {
            const gq = await ctx.cgi.callShark('nc', 'query', { act: 2405001, appid: 353 });
            if (num(gq.data?.ecode, -1) === 0) {
                let gCnt = 0;
                for (let id = 1; id <= 6; id++) {
                    const gr = await ctx.cgi.callShark('nc', 'exchange', { act: 2405002, id, num: 1, appid: 353 });
                    if (num(gr.data?.ecode, -1) === 0) {
                        gCnt++;
                        actions++;
                    }
                }
                if (gCnt)
                    notes.push(`功德兑换x${gCnt}`);
            }
        }
        return { actions, claimed: actions > 0, summary: notes.length ? notes.join(' / ') : '在线巡检完成' };
    }
    // shouhuo_shiguang
    const q = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms_activity', { act: 'a16index' });
    const st = checkStop(q);
    if (st)
        return st;
    const d = (q.data ?? {});
    if (num(d.ecode, -1) !== 0)
        return { actions: 0, claimed: false, inactive: true, summary: String(d.direction || '本期未开放') };
    const dayFlags = ('0000000' + String(d.l_daydraw ?? 0)).slice(-7).split('').reverse();
    let dayCnt = 0;
    for (let i = 0; i < Math.min(num(d.l_day), 7); i++) {
        if (dayFlags[i] === '0') {
            const dr = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms_activity', { act: 'a16draw', id: i + 1 });
            if (num(dr.data?.ecode, -1) === 0) {
                dayCnt++;
                actions++;
            }
        }
    }
    if (dayCnt)
        notes.push(`累登x${dayCnt}`);
    const taskFlags = ('0000000000' + String(d.l_taskdraw ?? 0)).slice(-10).split('').reverse();
    let taskCnt = 0;
    for (let i = 0; i < 10; i++) {
        if (taskFlags[i] === '0') {
            const tr = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms_activity', { act: 'a16task', id: i + 1 });
            if (num(tr.data?.ecode, -1) === 0) {
                taskCnt++;
                actions++;
            }
        }
    }
    if (taskCnt)
        notes.push(`任务x${taskCnt}`);
    if (f.actShouhuoExchange && (f.activityAutoExchange || manual)) {
        const customList = parseNums(f.actShouhuoList);
        const shopIds = customList.length > 0 ? customList : (f.actShouhuoNoLp ? [1, 2, 3, 4, 5, 7, 8] : [1, 2, 3, 4, 5, 6, 7, 8]);
        let bought = 0;
        for (const id of shopIds) {
            const br = await ctx.cgi.callShark('mc', 'cgi_pasture_kingdoms_activity', { act: 'a16buy', id });
            if (num(br.data?.ecode, -1) === 0) {
                bought++;
                actions++;
            }
        }
        if (bought)
            notes.push(`兑换x${bought}`);
    }
    return { actions, claimed: actions > 0, summary: notes.length ? notes.join(' / ') : `在线(累登${num(d.l_day)}天)` };
}
