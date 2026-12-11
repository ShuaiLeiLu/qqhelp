// @ts-nocheck
// 原包 shopApi.jsc 的函数文本与模块初始化常量。每个账号独立创建状态。
export function shopApiModule(modules) {
    const { bizUtils } = modules.utils;
    const { logger, utils, player } = modules.shark;
    let shopApi = { async charmIndex() {
            const ck = { isok: false, direction: '' };
            const act = await bizUtils.actpost(2, '魅力之星-首页', '{!nc}act_vipland_shop', {
                act: 'index',
                r: Math.floor(Math.random() * 1e9),
            }, 1);
            if (act && act.ecode == 0 && Array.isArray(act.pkg)) {
                ck.isok = true;
                const items = act.pkg.map((p) => ({
                    slot: p.no, id: p.id, name: p.name, num: p.num, type: p.type, appid: p.appid,
                    price: p.p, limit: p.limit,
                }));
                return { ck, data: { name: '魅力之星', ok: true, balance: act.s, refreshBase: act.ref_t, items } };
            }
            if (act && 'direction' in act)
                ck.direction = act.direction;
            return { ck, data: null };
        },
        async familyShop() {
            return await this._familyQuery(false);
        },
        async mbfamilyShop() {
            return await this._familyQuery(true);
        },
        async _familyQuery(isMobile) {
            const ck = { isok: false, direction: '' };
            const postData = isMobile ? { login_type: 2 } : {};
            const act = await bizUtils.actpost(2, (isMobile ? '手农家族' : '家族贡献') + '-首页', '{!nc}cgi_farm_family?act=shop&shop_type=query', postData, 1);
            if (act && act.ecode == 0 && Array.isArray(act.gifts)) {
                ck.isok = true;
                const items = act.gifts.map((g, i) => {
                    const it = {
                        slot: i + 1, id: g.id, name: g.name, num: g.num, op: g.op, type: g.type, appid: g.appid,
                    };
                    if (Array.isArray(act.conf))
                        it.price = act.conf[i];
                    return it;
                });
                return {
                    ck,
                    data: {
                        name: isMobile ? '手农家族' : '家族贡献', ok: true,
                        dailyDraw: act.daily_shop_draw, refreshTime: act.refresh_time, isMobile, items,
                    },
                };
            }
            if (act && 'direction' in act)
                ck.direction = act.direction;
            return { ck, data: null };
        },
        async surpriseShop() {
            const ck = { isok: false, direction: '' };
            const act = await bizUtils.actpost(2, '惊喜商城-首页', '{!nc}query?act=2192001', {}, 1);
            if (act && Array.isArray(act.pool_gift) && (act.ecode == 0 || act.ecode === undefined)) {
                ck.isok = true;
                const items = act.pool_gift.map((g, i) => {
                    const it = (g && typeof g === 'object') ? Object.assign({}, g) : { value: g };
                    it.slot = i + 1;
                    if (Array.isArray(act.pool_price))
                        it.price = act.pool_price[i];
                    // 原始对象可能携带大字段, 只保留常用展示字段
                    return { slot: it.slot, id: it.id, name: it.name, num: it.num, type: it.type, price: it.price, value: it.value };
                });
                return {
                    ck,
                    data: {
                        name: '惊喜商城', ok: true,
                        jingzuan: act.jingzuan, buyNum: act.l_buy_num, vipBuyNum: act.l_vip_buy_num, isClear: act.is_clear, items,
                    },
                };
            }
            if (act && 'direction' in act)
                ck.direction = act.direction;
            return { ck, data: null };
        },
        async fishShop() {
            const ck = { isok: false, direction: '' };
            const act = await bizUtils.actpost(2, '捕鱼补偿-首页', '{!nc}cgi_farm_buling?act=shopIndex', {}, 1);
            if (act && act.ecode == 0 && Array.isArray(act.list)) {
                ck.isok = true;
                const items = [];
                for (let i = 0; i < act.list.length; i++) {
                    const g = act.list[i];
                    let name = await utils.getFarmItemName(g.itemtype, g.itemid);
                    if (!name || name === '未知物品') {
                        logger.warn(`[商店统计] 捕鱼商店出现无法解析的物品! itemid=${g.itemid} itemtype=${g.itemtype} itemnum=${g.itemnum} 请对照游戏界面`);
                        name = `未知物品(${g.itemid}-${g.itemtype})`;
                    }
                    items.push({
                        slot: i + 1, id: g.itemid, num: g.itemnum, type: g.itemtype,
                        price: g.exnum, buylimit: g.buylimit, extype: g.extype, name,
                    });
                }
                return {
                    ck,
                    data: { name: '捕鱼补偿', ok: true, balance: act.beike, refreshStamp: act.exRefreshStamp, refreshTimes: act.exRefreshTimes, items },
                };
            }
            if (act && 'direction' in act)
                ck.direction = act.direction;
            return { ck, data: null };
        },
        async seedEssence() {
            const ck = { isok: false, direction: '' };
            const act = await bizUtils.actpost(2, '种子精华-首页', '{!nc}cgi_farm_essence', { act: 'index' }, 1);
            if (act && act.ecode == 0 && Array.isArray(act.crop_list)) {
                ck.isok = true;
                const items = [];
                for (let i = 0; i < act.crop_list.length; i++) {
                    const c = act.crop_list[i];
                    let name = '未知种子';
                    try {
                        const cfgs = await utils.getCropConfigs({ id: c.cid });
                        if (Array.isArray(cfgs) && cfgs[0] && cfgs[0].name)
                            name = cfgs[0].name;
                    }
                    catch (e) { /* 配置取不到时保留未知种子 */ }
                    items.push({ slot: i + 1, id: c.cid, name, price: c.price });
                }
                return { ck, data: { name: '种子精华', ok: true, items } };
            }
            if (act && 'direction' in act)
                ck.direction = act.direction;
            return { ck, data: null };
        },
        async pastureGrid() {
            const ck = { isok: false, direction: '' };
            const act = await bizUtils.actpost(2, '牧场九宫格-状态', '{!mc}cgi_pasture_login_click', {}, 1);
            if (act && act.ecode == 0) {
                ck.isok = true;
                const rewardList = this._parsePastureSignin(act.singin_data || '');
                const items = rewardList.map((r, i) => ({
                    slot: i + 1, id: r.id, name: r.name, num: r.num, type: r.type, actId: r.actId, desc: r.desc,
                }));
                return {
                    ck,
                    data: {
                        name: '牧场九宫格', ok: true,
                        days: act.days, signNum: act.sign_num, number: act.number,
                        draw1: act.draw1, draw2: act.draw2, draw3: act.draw3, bonus: act.bonus, isPlaying: act.is_playing, items,
                    },
                };
            }
            if (act && 'direction' in act)
                ck.direction = act.direction;
            return { ck, data: null };
        },
        async pfamilyTask() {
            const ck = { isok: false, direction: '' };
            // 先取家族信息(个人贡献 + 家族等级, 用于计算家族目标人数)
            const idx = await bizUtils.actpost(2, '牧场家族任务-家族信息', '{!mc}cgi_pasture_family', { act: 'index' }, 1);
            let contribution = 0;
            let memberMax = 0;
            let inFamily = false;
            if (idx && idx.family && 'family_id' in idx.family) {
                inFamily = true;
                contribution = Number(idx.my && idx.my.contribution) || 0;
                const famLv = Number(idx.family.lv) || 1;
                const repLv = Number(idx.family.rep_lv) || 0;
                const fwConf = { 1: 5, 2: 5, 3: 5, 4: 5, 5: 10 };
                let effect = 0;
                for (let i = 1; i <= repLv; i++)
                    effect += fwConf[i] || 0;
                memberMax = 30 + (famLv - 1) * 5 + effect;
            }
            const act = await bizUtils.actpost(2, '牧场家族任务-任务列表', '{!mc}cgi_pasture_family', {
                act: 'task', task_type: 'query',
            }, 1);
            if (act && act.ecode == 0 && Array.isArray(act.task)) {
                ck.isok = true;
                const rateByLv = { 1: 0.2, 2: 0.4, 3: 0.6 };
                const items = act.task.map((t, i) => {
                    const lv = Number(t.taskLv) || 0;
                    const completed = Number(t.compeleted_num) || 0;
                    const need = Number(t.needNum) || 0;
                    const familyNum = Number(act[`process${i + 1}`]) || 0;
                    const familyTarget = rateByLv[lv] !== undefined ? Math.trunc(memberMax * rateByLv[lv]) : 0;
                    const bit = Number(t.bit) || 0;
                    let status;
                    if (bit === 1)
                        status = '已领取';
                    else if (completed >= need)
                        status = '可领取';
                    else
                        status = '进行中';
                    return {
                        slot: i + 1,
                        id: t.taskid !== undefined ? t.taskid : i + 1,
                        name: t.taskName || `任务${i + 1}`,
                        taskLv: lv, num: completed, needNum: need,
                        progress: `${completed}/${need}`, // 历史去重的「变价」位: 个人进度
                        familyNum, familyTarget,
                        familyProgress: familyTarget ? `${familyNum}/${familyTarget}` : '',
                        bit, status,
                    };
                });
                return {
                    ck,
                    data: { name: '牧场家族任务', ok: true, inFamily, balance: contribution, memberMax, items },
                };
            }
            if (!inFamily)
                ck.direction = '未加入牧场家族';
            else if (act && 'direction' in act)
                ck.direction = act.direction;
            else
                ck.direction = '查询失败';
            return { ck, data: null };
        },
        async wishStar() {
            const ck = { isok: false, direction: '' };
            const act = await bizUtils.actpost(2, '许愿星-首页', '{!nc}cgi_farm_wish_index', {
                ownerId: player.uid,
            }, 1);
            // 只认 ecode==0; gift_list 是可选字段(未开通/活动期外不返回), 缺失时按空池处理
            if (act && act.ecode == 0) {
                ck.isok = true;
                const giftList = Array.isArray(act.gift_list) ? act.gift_list : [];
                const items = [];
                for (let i = 0; i < giftList.length; i++) {
                    const g = giftList[i] || {};
                    // 先用实测兜底表(type_itemid), 查不到再走宿主 CommonApi
                    let name = this._wishItemName(g.type, g.itemid);
                    if (!name) {
                        try {
                            name = await utils.getFarmItemName(g.type, g.itemid);
                        }
                        catch (e) {
                            name = '';
                        }
                    }
                    if (!name || name === '未知物品') {
                        logger.warn(`[商店统计] 许愿星礼物池出现无法解析的物品! type=${g.type} itemid=${g.itemid} num=${g.num} 池号=${g.id} 请对照游戏界面`);
                        name = `未知物品(${g.type}/${g.itemid})`;
                    }
                    items.push({ slot: i + 1, poolId: g.id, id: g.itemid, type: g.type, num: g.num, name });
                }
                // open/status/reg: 任一明确为0视为未开通
                const opened = !(act.open === 0 || act.reg === 0);
                return {
                    ck,
                    data: {
                        name: '许愿星', ok: true, opened,
                        balance: act.vstar, starLv: act.star_lv, treeLv: act.lv,
                        costStar: act.cost_star, starCount: Array.isArray(act.starlist) ? act.starlist.length : 0, items,
                    },
                };
            }
            if (act && 'direction' in act)
                ck.direction = act.direction;
            else if (act && '__status__' in act)
                ck.direction = `服务器HTTP ${act.__status__}`;
            else if (!act)
                ck.direction = '查询失败(无响应)';
            else
                ck.direction = `查询失败(ecode=${act.ecode},open=${act.open},reg=${act.reg})`;
            return { ck, data: null };
        },
        _wishItemName(type, itemid) {
            const MAP = {
                '6_0': '金币',
                '24_1': '普通鱼食',
                '24_2': '高级鱼食',
                '24_5': '普通点券鱼食',
                '30_0': '经验',
                '37_1575': '深海红晶石',
                '37_1576': '深海蓝晶石',
                '37_1577': '深海绿晶石',
                '37_1578': '深海黄晶石',
                '37_1580': '扳手',
                '37_2173': '三色精华',
                '37_2174': '七彩精华',
                '39_1': '点券',
                '88_0': '珍珠',
            };
            return MAP[`${type}_${itemid}`] || '';
        },
        _parsePastureSignin(xml) {
            const result = [];
            const attrOf = (text) => {
                const attrs = {};
                const attrReg = /(\w+)\s*=\s*"([^"]*)"/g;
                let m;
                while ((m = attrReg.exec(text)) !== null)
                    attrs[m[1]] = m[2];
                return attrs;
            };
            const actReg = /<act\b([^>]*)>([\s\S]*?)<\/act>/g;
            let actMatch;
            while ((actMatch = actReg.exec(xml)) !== null) {
                const actAttrs = attrOf(actMatch[1]);
                const itemReg = /<item\b([^>]*?)\/?>/g;
                let itemMatch;
                while ((itemMatch = itemReg.exec(actMatch[2])) !== null) {
                    const itemAttrs = attrOf(itemMatch[1]);
                    result.push({
                        actId: actAttrs.id || '',
                        desc: (actAttrs.desc || '').trim(),
                        type: itemAttrs.type,
                        id: itemAttrs.id,
                        num: Number(itemAttrs.num || 0),
                        name: itemAttrs.name || '',
                    });
                }
            }
            return result;
        } };
    return { shopApi };
}
