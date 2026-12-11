export const JINGZUAN_EXCHANGE_TYPES = {
    1: '招财猫',
    2: '蝴蝶',
    3: '金蟾',
    4: '富贵竹',
    5: '蘑菇',
    6: '招财树',
    7: '金钱龟',
    8: '貔貅',
};
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const rec = (v) => v && typeof v === 'object' ? v : {};
const num = (v, def = 0) => {
    const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
    return Number.isFinite(n) ? n : def;
};
const arr = (v) => Array.isArray(v) ? v.filter((x) => Boolean(x && typeof x === 'object')) : [];
function parseIntList(raw) {
    return String(raw || '')
        .split(/[,，;；\s/|]+/)
        .map((s) => parseInt(s.trim(), 10))
        .filter((n) => Number.isFinite(n) && n > 0);
}
/** 1. 养殖增强（图鉴翻牌/金钻兑换/福袋 350..353/黄金卡 249 与罐头秒熟/道具 248..251） */
export async function runRanchAquaEnhanced(ctx) {
    const r = ctx.ranch;
    const uIdx = ctx.uId || ctx.qq;
    let actions = 0;
    const notes = [];
    // 1.1 金钻兑换 (type 1..8)
    for (const t of parseIntList(r.mcJingzuanExchangeTypes)) {
        if (t < 1 || t > 8)
            continue;
        const res = await ctx.cgi.callShark('mc', 'cgi_new_handbox', { act: 'exchange', type: t });
        actions++;
        if (res.authExpired) {
            ctx.onAuthExpired(res.message);
            return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        }
        if (num(rec(res.data).ecode, 1) === 0 || num(rec(res.data).code) === 1) {
            notes.push(`金钻换${JINGZUAN_EXCHANGE_TYPES[t]}✓`);
        }
        await sleep(200);
    }
    // 1.2 图鉴翻牌与查询
    if (r.mcAutoBookExchange) {
        await ctx.cgi.callShark('mc', 'cgi_new_handbox', { act: 'index', uin: ctx.qq, uid: uIdx });
        const rPai = await ctx.cgi.callShark('mc', 'cgi_new_handbox', { act: 'pai_open', type: 1 });
        actions += 2;
        if (rPai.authExpired)
            return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        if (num(rec(rPai.data).ecode, 1) === 0)
            notes.push('图鉴翻牌✓');
    }
    // 1.3 牧场虚拟道具：开启福袋 (350~353) / 使用黄金动物卡 (249) 与指定道具 (248/250/251)
    const rVt = await ctx.cgi.callShark('nc', 'cgi_farm_get_virtualtools', { appid: 358 });
    actions++;
    if (rVt.authExpired)
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    const tools = arr(rec(rVt.data).list ?? rec(rVt.data).tools ?? rVt.data);
    if (r.mcAutoLuckyBag) {
        const wantedBags = parseIntList(r.mcLuckyBagIds);
        const bagSet = new Set(wantedBags.length ? wantedBags : [350, 351, 352, 353]);
        let opened = 0;
        for (const t of tools) {
            const id = num(t.id ?? t.tId);
            const cnt = num(t.num ?? t.amount);
            if (cnt > 0 && bagSet.has(id) && id >= 350 && id <= 353) {
                const rFd = await ctx.cgi.callShark('mc', 'cgi_pasture_altas_fudai', { num: cnt, type: id - 350 });
                actions++;
                if (rFd.authExpired)
                    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
                if (num(rec(rFd.data).ecode, 1) === 0)
                    opened += cnt;
            }
        }
        if (opened > 0)
            notes.push(`开福袋×${opened}`);
    }
    // 使用黄金动物卡 (249) + 秒熟
    let goldCardUsed = false;
    if (r.mcAutoGoldCard) {
        const gc = tools.find((t) => num(t.id ?? t.tId) === 249);
        const cnt = num(gc?.num ?? gc?.amount);
        if (cnt > Math.max(0, num(r.mcGoldCardMin))) {
            const rUse = await ctx.cgi.callShark('nc', 'cgi_farm_virtualtool_exchange', { num: 1, id: 249, appid: 358 });
            actions++;
            if (rUse.authExpired)
                return { ok: false, authExpired: true, actions, summary: '授权已过期' };
            if (num(rec(rUse.data).ecode, 1) === 0) {
                goldCardUsed = true;
                notes.push('用黄金卡×1');
            }
        }
    }
    // 使用额外道具 (如 248 双倍经验 / 250 中级幼崽 / 251 高级幼崽)
    for (const pid of parseIntList(r.mcAutoUsePropIds)) {
        const tool = tools.find((t) => num(t.id ?? t.tId) === pid);
        const cnt = num(tool?.num ?? tool?.amount);
        if (cnt > 0) {
            const rUse = await ctx.cgi.callShark('nc', 'cgi_farm_virtualtool_exchange', { num: 1, id: pid, appid: 358 });
            actions++;
            if (num(rec(rUse.data).ecode, 1) === 0)
                notes.push(`用道具#${pid}`);
        }
    }
    // 黄金卡期间罐头贪心秒熟
    if (r.mcGoldCardMature && goldCardUsed) {
        const [rEnter, rPkg] = await Promise.all([
            ctx.cgi.callShark('mc', 'cgi_enter', {}),
            ctx.cgi.callShark('mc', 'cgi_get_package', {}),
        ]);
        actions += 2;
        const animals = arr(rec(rEnter.data).animal);
        const cans = arr(rec(rPkg.data).tool ?? rec(rPkg.data).list)
            .filter((t) => /罐头/.test(String(t.tName ?? t.name ?? '')) && num(t.num ?? t.amount) > 0);
        if (cans.length > 0) {
            const canId = num(cans[0].tId ?? cans[0].id);
            let fed = 0;
            for (const a of animals.slice(0, 12)) {
                const serial = num(a.serial);
                if (!serial)
                    continue;
                const rFed = await ctx.cgi.callShark('mc', 'cgi_feedcan', { tid: canId, serial, num: 1 });
                actions++;
                if (num(rec(rFed.data).ecode, 1) === 0)
                    fed++;
                await sleep(180);
            }
            if (fed > 0)
                notes.push(`秒熟喂罐×${fed}`);
        }
    }
    ctx.noteAction('牧场养殖增强');
    const summary = notes.length ? notes.join(' · ') : '养殖增强已巡检';
    ctx.log('ranch', `[牧场·养殖增强] ${summary}`);
    return { ok: true, actions, summary };
}
/** 2. 饲养大厅好友抚摸 + 栖息大树收好友飞鸟/求助 + 偷好友产物(含帮抓生产) */
export async function runRanchFriendInteractions(ctx) {
    const r = ctx.ranch;
    let actions = 0;
    const notes = [];
    const rFl = await ctx.cgi.callShark('mc', 'cgi_farm_getFriendList', { act: 'mc', mod: 'friend', user: 'true' });
    actions++;
    if (rFl.authExpired) {
        ctx.onAuthExpired(rFl.message);
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    const friends = arr(rFl.data);
    const sample = friends.slice(0, 40);
    const uidList = sample.map((f) => num(f.uId ?? f.uid)).filter((n) => n > 0);
    // 2.1 饲养大厅好友抚摸 (cgi_get_Exp optflag=4)
    if (r.mcHallFriendHelp && uidList.length > 0) {
        const rExp = await ctx.cgi.callShark('mc', 'cgi_get_Exp', {
            expflag: 0,
            optflag: 4,
            uidlist: uidList.join(','),
        });
        actions++;
        if (rExp.authExpired)
            return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        const petMap = rec(rExp.data);
        let petted = 0;
        for (const f of sample) {
            if (petted >= 5)
                break;
            const fUid = num(f.uId ?? f.uid);
            const fUin = num(f.uin);
            if (!fUid || !num(petMap[String(fUid)]))
                continue;
            const rHall = await ctx.cgi.callShark('mc', 'cgi_pasture_high_animal_index', {
                regist: 0,
                uin: fUin,
                uId: fUid,
            });
            actions++;
            const slots = arr(rec(rHall.data).animal ?? rec(rHall.data).list);
            for (let j = 0; j < slots.length && petted < 5; j++) {
                const aid = num(slots[j].aid ?? slots[j].id);
                if (!aid)
                    continue;
                const rHelp = await ctx.cgi.callShark('mc', 'cgi_pasture_high_animal_help', {
                    aid,
                    index: j + 1,
                    uin: fUin,
                    uId: fUid,
                });
                actions++;
                if (num(rec(rHelp.data).ecode, 1) === 0)
                    petted++;
                await sleep(200);
            }
        }
        if (petted > 0)
            notes.push(`抚摸大厅×${petted}`);
    }
    // 2.2 栖息大树收好友飞鸟 & 筛选求助飞鸟
    if (r.autoCallFlyHelp) {
        const rFget = await ctx.cgi.callShark('mc', 'cgi_bird_index', { act: 'fget' });
        actions++;
        if (num(rec(rFget.data).ecode, 1) === 0)
            notes.push('收助飞鸟✓');
        if (sample.length > 0) {
            const rStat = await ctx.cgi.callShark('mc', 'cgi_farm_getstatus_filter', {
                op: 5,
                friend_uins: sample.map((f) => num(f.uin)).filter(Boolean).join(','),
                friend_uids: uidList.join(','),
            });
            actions++;
            const cand = arr(rec(rStat.data).list ?? rStat.data).sort((a, b) => num(b.lv) - num(a.lv))[0];
            if (cand && num(cand.uin) > 0) {
                const rPut = await ctx.cgi.callShark('mc', 'cgi_bird_index', { act: 'fput', fuin: num(cand.uin) });
                actions++;
                if (num(rec(rPut.data).ecode, 1) === 0)
                    notes.push('请求飞鸟帮助✓');
            }
        }
    }
    // 2.3 偷好友产物 (cgi_get_Exp optflag=1 + cgi_steal_product + 帮抓 cgi_post_product)
    if (r.mcStealHelpProduce && uidList.length > 0) {
        const rExp = await ctx.cgi.callShark('mc', 'cgi_get_Exp', {
            expflag: 0,
            optflag: 1,
            uidlist: uidList.join(','),
        });
        actions++;
        if (rExp.authExpired)
            return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        const stealMap = rec(rExp.data);
        let stolen = 0;
        let helped = 0;
        for (const f of sample.slice(0, 20)) {
            const fUid = num(f.uId ?? f.uid);
            if (!fUid)
                continue;
            if (num(stealMap[String(fUid)]) > 0) {
                const rSt = await ctx.cgi.callShark('mc', 'cgi_steal_product', {
                    type: -1,
                    uId: fUid,
                    nick: ctx.qq,
                    version: 1,
                });
                actions++;
                if (rSt.authExpired)
                    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
                if (num(rec(rSt.data).ecode, 1) === 0)
                    stolen++;
                await sleep(220);
            }
            else if (helped < 5) {
                const rPost = await ctx.cgi.callShark('mc', 'cgi_post_product', { uId: fUid });
                actions++;
                if (num(rec(rPost.data).ecode, 1) === 0)
                    helped++;
                await sleep(180);
            }
        }
        if (stolen || helped)
            notes.push(`偷产物×${stolen}/帮抓×${helped}`);
    }
    ctx.noteAction('牧场好友互动增强');
    const summary = notes.length ? notes.join(' · ') : '好友互动增强巡检完成';
    ctx.log('ranch', `[牧场·好友增强] ${summary}`);
    return { ok: true, actions, summary };
}
/** 原生快照（供前端展示牧场综合增强实时状态） */
export async function fetchRanchEnhancedSnapshot(ctx) {
    const [rEnter, rHall, rTree] = await Promise.all([
        ctx.cgi.callShark('mc', 'cgi_enter', {}),
        ctx.cgi.callShark('mc', 'cgi_pasture_high_animal_index', { regist: 1, uin: ctx.qq, uId: ctx.uId || ctx.qq }),
        ctx.cgi.callShark('mc', 'cgi_bird_index', { act: 'index', ownerId: ctx.uId || ctx.qq }),
    ]);
    if ([rEnter, rHall, rTree].some((x) => x.authExpired)) {
        ctx.onAuthExpired('授权已过期');
        return { ok: false, authExpired: true, message: '授权已过期', metrics: [], rows: [] };
    }
    const animals = arr(rec(rEnter.data).animal);
    const hallList = arr(rec(rHall.data).animal ?? rec(rHall.data).list);
    const birds = arr(rec(rTree.data).bird ?? rec(rTree.data).list);
    return {
        ok: rEnter.ok || rHall.ok,
        metrics: [
            { label: '在养动物', value: `${animals.length} 只` },
            { label: '饲养大厅', value: `${hallList.length} 只`, tone: 'orange' },
            { label: '栖息飞鸟', value: `${birds.length} 只`, tone: 'green' },
            { label: '帮抓回偷', value: ctx.ranch.mcStealHelpProduce ? '已开启' : '关闭', tone: 'accent' },
        ],
        rows: [
            {
                id: 're-aqua',
                name: '养殖增强（图鉴翻牌/金钻兑换/福袋350~353/黄金卡秒熟）',
                col1: `在养 ${animals.length} 只`,
                col2: 'cgi_new_handbox + cgi_pasture_altas_fudai + cgi_feedcan',
                status: rEnter.ok ? '就绪' : rEnter.message,
                action: { label: '执行养殖增强', actionId: 'aqua' },
            },
            {
                id: 're-friend',
                name: '好友互动（大厅抚摸/飞鸟求助/快筛偷产物与帮抓生产）',
                col1: `大厅 ${hallList.length} · 飞鸟 ${birds.length}`,
                col2: 'cgi_get_Exp(optflag=1/4) + cgi_steal_product + cgi_post_product',
                status: rHall.ok ? '就绪' : rHall.message,
                action: { label: '执行好友增强', actionId: 'friends' },
            },
        ],
    };
}
