// @ts-nocheck
// 原包 wish.jsc 的函数文本与模块初始化常量。每个账号独立创建状态。
export function wishModule(modules) {
    const { player, cache, delay } = modules.shark;
    const { bizUtils } = modules.utils;
    const { pluginStatus } = modules.model;
    const { timestamp, slog, getNextDayMS, isFarmVip } = modules.common;
    async function runWishAuto() {
        const rule = player.rule;
        if (!rule.enable_wish)
            return;
        const st = pluginStatus.other.wish;
        if (st.running)
            return;
        const intervalMin = Number(rule.wish_interval) || 30;
        if (st.lastTime && timestamp() - st.lastTime < intervalMin * 60)
            return;
        st.running = true;
        try {
            await passWish(st);
            st.ok = true;
            st.direction = '';
        }
        catch (e) {
            st.ok = false;
            st.direction = (e && e.message) || String(e);
            slog(st, `${P}本轮执行异常[${st.direction}]`, true);
        }
        st.lastTime = timestamp();
        st.running = false;
    }
    async function passWish(st) {
        const rule = player.rule;
        const tree = await getWishTree(st, '获取许愿树信息');
        if (!tree)
            return;
        const acts = { helped: 0, wished: 0, blessed: 0, harvested: 0, picked: 0, wand: 0, vstar: 0, drawn: 0, skipped: 0 };
        // ① 帮好友祝福（每日12次，已祝福过的好友记入日缓存防重复）
        if (rule.wish_helpfriend && tree.send < 12) {
            const frs = await bizUtils.actpost(0, `${P}-好友列表`, '{!nc}cgi_farm_getFriendList', { mod: 'friend' });
            if (Array.isArray(frs) && frs.length > 0) {
                const fUins = frs.map((a) => a.uin);
                const fUids = frs.map((a) => a.uId);
                const stRet = await bizUtils.actpost(0, `${P}-查好友祝福状态`, '{!nc}cgi_farm_getstatus_filter', {
                    cmd: 3, friend_uids: fUids.join(','), friend_uins: fUins.join(','),
                });
                if (stRet && 'status' in stRet && !('' in stRet.status)) {
                    let helpdata = [];
                    try {
                        helpdata = JSON.parse(cache.get('wishtree_helpdata') || '[]');
                    }
                    catch { }
                    const targets = Object.keys(stRet.status).sort(() => Math.random() - 0.5);
                    for (const uin of targets) {
                        if (tree.send >= 12)
                            break;
                        if (uin == player.uin)
                            continue;
                        const fit = frs.find((a) => a.uin == uin);
                        if (!fit || helpdata.includes(fit.uin))
                            continue;
                        const r = await toBless(st, fit.uId, `好友${fit.nickname || fit.uin}`);
                        if (r === true) {
                            acts.helped += 1;
                            tree.send += 1;
                        }
                        else if (r === 'skip') {
                            acts.skipped += 1;
                        }
                        helpdata.push(fit.uin);
                    }
                    cache.set('wishtree_helpdata', JSON.stringify(helpdata), getNextDayMS() - 10 * 1000);
                }
            }
        }
        // ② 刷礼物池清单（每等级收集到10个以上才可精确许愿）
        const wishdata = {};
        try {
            Object.assign(wishdata, JSON.parse(cache.get('wish_gift_data') || '{}'));
        }
        catch { }
        if (!(tree.lv in wishdata))
            wishdata[tree.lv] = [];
        if (Array.isArray(tree.gift_list) && wishdata[tree.lv].length < 10) {
            for (let i = 1; i <= 20; i++) {
                const t = await getWishTree(st, `刷取Lv${tree.lv}礼物池(${wishdata[tree.lv].length})`);
                if (t && Array.isArray(t.gift_list)) {
                    for (const item of t.gift_list) {
                        if (!wishdata[tree.lv].find((a) => a.id == item.id))
                            wishdata[tree.lv].push(item);
                    }
                }
                if (wishdata[tree.lv].length >= 10)
                    break;
            }
            slog(st, `${P}礼物池清单刷取完成，共${wishdata[tree.lv].length}项`);
        }
        cache.set('wish_gift_data', JSON.stringify(wishdata), 4070880000000);
        // ③ 许愿（许愿栏位数随星等级增长）
        const myWish = Array.isArray(rule.wish_list) ? rule.wish_list : [];
        if (myWish.length > 0 && tree.status == 0 && Array.isArray(wishdata[tree.lv]) && wishdata[tree.lv].length >= 10) {
            const wishColumnNum = tree.star_lv >= 3 ? Math.ceil(tree.star_lv / 2) : 1;
            const wishlist = [...wishdata[tree.lv]].sort(() => Math.random() - 0.5);
            const idlist = [];
            for (const w of myWish) {
                const [itemtype, itemid] = String(w).split(',');
                const wit = wishlist.find((a) => needCheckItemid(itemid) ? (itemid == a.itemid && itemtype == a.type) : itemtype == a.type);
                if (wit && !idlist.includes(wit.id))
                    idlist.push(wit.id);
                if (idlist.length >= wishColumnNum)
                    break;
            }
            // 指定物品不够时随机填充
            if (idlist.length < wishColumnNum && idlist.length > 0) {
                while (idlist.length < wishColumnNum)
                    idlist.push(idlist[0]);
            }
            else if (idlist.length === 0) {
                for (let i = 0; i < wishColumnNum; i++)
                    idlist.push(wishlist[i].id);
            }
            const names = idlist.map((id) => {
                const wit = wishdata[tree.lv].find((a) => a.id == id);
                return wit ? `${wit.name || wit.type + '_' + wit.itemid}x${wit.num}` : String(id);
            });
            const ret = await bizUtils.actpost(0, `${P}-许愿[${names.join(',')}]`, '{!nc}cgi_farm_wish_plant', { id: idlist[0], idlist: idlist.join('_') });
            if (ret && ret.ecode == 0) {
                acts.wished += 1;
                tree.status = 2;
                slog(st, `${P}许愿成功[${names.join(',')}]`);
            }
            else {
                slog(st, `${P}许愿失败[${(ret && ret.direction) || '未知错误'}]`, true);
            }
        }
        // ④ 自己祝福（每日10次，间隔 self_lasttime）
        if (tree.self < 10 && (tree.status == 2 || tree.status == 3)) {
            const ts = tree.self_lasttime - timestamp();
            if (ts <= 0) {
                if ((await toBless(st, player.uid, '自己')) === true) {
                    acts.blessed += 1;
                }
            }
        }
        // ⑤ 收获
        if (tree.status == 4) {
            const ret = await bizUtils.actpost(0, `${P}-收获许愿奖励`, '{!nc}cgi_farm_wish_harvest', {});
            if (ret && ret.ecode == 0) {
                acts.harvested += 1;
                slog(st, `${P}收获许愿奖励成功`);
            }
            else {
                slog(st, `${P}收获失败[${(ret && ret.direction) || '未知错误'}]`, true);
            }
        }
        // ⑥ 摘星（魔法棒一键 > 免费单颗；VIP 6小时/普通8小时一星）
        let pickedAll = false;
        const starlist = Array.isArray(tree.starlist) ? tree.starlist : [];
        if (starlist.length < 10) {
            if (rule.wish_magicwand && tree.tool > 0) {
                const ret = await bizUtils.actpost(0, `${P}-魔法棒一键摘星`, '{!nc}cgi_farm_wish_star', { type: 1 });
                if (ret && ret.ecode == 0) {
                    pickedAll = true;
                    acts.wand = 1;
                    slog(st, `${P}魔法棒一键摘星成功`);
                }
                else {
                    slog(st, `${P}魔法棒一键摘星失败[${(ret && ret.direction) || '未知错误'}]`, true);
                }
            }
            if (!pickedAll) {
                let freeCd = 28800;
                if (isFarmVip())
                    freeCd = 21600;
                const ts = tree.freeStarTime + freeCd - timestamp();
                if (ts <= 0) {
                    for (let i = 1; i <= 10; i++) {
                        if (!starlist.includes(i)) {
                            const ret = await bizUtils.actpost(0, `${P}-摘星${i}`, '{!nc}cgi_farm_wish_star', { type: 0, id: i });
                            if (ret && ret.ecode == 0) {
                                acts.picked += 1;
                                slog(st, `${P}摘星${i}成功`);
                            }
                            else {
                                slog(st, `${P}摘星${i}失败[${(ret && ret.direction) || '未知错误'}]`, true);
                            }
                            break;
                        }
                    }
                }
            }
        }
        // ⑦ 使用许愿星（1=自动升阶 2=许愿池抽奖）
        const vstarMode = Number(rule.wish_vstar) || 0;
        if (vstarMode === 1 && tree.star_lv < 15 && tree.vstar > 0) {
            // 星阶经验上限（1~15阶），填满自动升阶
            const STAR_EXP_MAX = { 1: 50, 2: 150, 3: 300, 4: 500, 5: 750, 6: 1250, 7: 2000, 8: 3000, 9: 4000, 10: 5500, 11: 7000, 12: 9000, 13: 11500, 14: 15000, 15: 20000 };
            const expMax = STAR_EXP_MAX[tree.star_lv] || 750;
            let need = expMax - (tree.star_exp || 0);
            if (need > tree.vstar)
                need = tree.vstar;
            if (need > 0) {
                const ret = await bizUtils.actpost(0, `${P}-许愿星升阶x${need}`, '{!nc}cgi_farm_wish_star', { act: 'upgrade', num: need });
                if (ret && ret.ecode == 0) {
                    acts.vstar = need;
                    tree.vstar -= need;
                    slog(st, `${P}许愿星升阶投入x${need}`);
                }
                else {
                    slog(st, `${P}许愿星升阶失败[${(ret && ret.direction) || '未知错误'}]`, true);
                }
            }
        }
        else if (vstarMode === 2 && tree.vstar > 0) {
            let limit = 3 - (tree.star_limit || 0);
            while (limit > 0) {
                if (!(tree.cost_star > 0) || tree.vstar < tree.cost_star)
                    break;
                const ret = await bizUtils.actpost(0, `${P}-许愿池抽奖`, '{!nc}cgi_farm_wish_star', { act: 'random' });
                if (ret && ret.ecode == 0) {
                    acts.drawn += 1;
                    acts.vstar += tree.cost_star;
                    tree.vstar -= tree.cost_star;
                    tree.star_limit = (tree.star_limit || 0) + 1;
                    slog(st, `${P}许愿池抽奖成功，消耗许愿星x${tree.cost_star}`);
                    limit -= 1;
                }
                else {
                    slog(st, `${P}许愿池抽奖失败[${(ret && ret.direction) || '未知错误'}]`, true);
                    break;
                }
                await delay(2);
            }
        }
        const parts = [];
        if (acts.helped)
            parts.push(`帮祝福${acts.helped}`);
        if (acts.skipped)
            parts.push(`跳过${acts.skipped}`);
        if (acts.wished)
            parts.push('许愿1');
        if (acts.blessed)
            parts.push('自祝福1');
        if (acts.harvested)
            parts.push('收获1');
        if (acts.picked)
            parts.push(`摘星${acts.picked}`);
        if (acts.wand)
            parts.push('魔法棒摘满');
        if (acts.vstar)
            parts.push(`许愿星x${acts.vstar}`);
        if (acts.drawn)
            parts.push(`抽奖${acts.drawn}`);
        st.summary = `树Lv${tree.lv} 星Lv${tree.lv ? tree.star_lv : 0} 许愿星${tree.vstar}${parts.length ? '：' + parts.join('，') : '：本轮无动作'}`;
    }
    async function getWishTree(st, tip) {
        const act = await bizUtils.actpost(0, `${P}-${tip}`, '{!nc}cgi_farm_wish_index', { ownerId: player.uid });
        if (act && act.ecode == 0) {
            if (!Array.isArray(act.starlist))
                act.starlist = [];
            return act;
        }
        slog(st, `${P}${tip}失败[${(act && act.direction) || '未知错误'}]`, true);
        return null;
    }
    async function toBless(st, uid, who) {
        const ret = await bizUtils.actpost(0, `${P}-祝福[${who}]`, '{!nc}cgi_farm_wish_help', { ownerId: uid });
        if (ret && ret.ecode == 0) {
            slog(st, `${P}祝福[${who}]成功`);
            return true;
        }
        const dir = (ret && ret.direction) || '未知错误';
        if (WISH_NORMAL_DIR.test(dir))
            return 'skip';
        slog(st, `${P}祝福[${who}]失败[${dir}]`, true);
        return false;
    }
    function needCheckItemid(itemid) {
        return Number(itemid) !== 0;
    }
    let P = "许愿树";
    let WISH_NORMAL_DIR = new RegExp("没有许愿|已经可以收获|已收获|已经祝福|已经帮|重复|已达上限|上限");
    return { runWishAuto };
}
