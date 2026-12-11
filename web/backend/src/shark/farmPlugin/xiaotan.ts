// @ts-nocheck
// 原包 xiaotan.jsc 的函数文本与模块初始化常量。每个账号独立创建状态。
import { FarmGameDate as Date } from './gameDate.js';
export function xiaotanModule(modules) {
    const { player } = modules.shark;
    const { bizUtils } = modules.utils;
    const { ncApi } = modules.ncApi;
    const { cropList } = modules.cropRepo;
    const { pluginStatus } = modules.model;
    const { timestamp, fmtsec, slog, loadOtherConfigArray, cropNameMap, YSJ_JGF_IDS } = modules.common;
    function shelfStageCfg(quality) {
        if (quality === 0)
            return { initCnt: 40, shelfMaxLv: 15 };
        if (quality === 1)
            return { reqCoupon: 20000, reqQd: 200, initCnt: 40, shelfMaxLv: 30 };
        return null;
    }
    function shelfLvlInfo(lv) {
        const cfg = {
            level: lv,
            reqCoupon: 0,
            maxCnt: 40,
            upCD: 8 * 3600,
            upCD_add: 0,
            advtCD: 8 * 3600,
        };
        if (lv > 0) {
            cfg.reqCoupon = lv * 150;
            const cntAdd = (Math.trunc((lv - 1) / 3) + 1) * 5;
            cfg.maxCnt += (cfg.maxCnt * cntAdd) / 100;
            if (lv >= 2)
                cfg.upCD_add = (Math.trunc((lv - 2) / 3) + 1) * 1;
            cfg.upCD -= (cfg.upCD * cfg.upCD_add) / 100;
            const advtAdd = Math.trunc(lv / 3) * 1;
            cfg.advtCD -= (cfg.advtCD * advtAdd) / 100;
        }
        return cfg;
    }
    function salePrices(item) {
        const trunc1 = (v) => Math.trunc(v * 10) / 10;
        const maxC = (item.price * 50) / 2000;
        const minC = maxC * 0.6;
        const maxG = maxC * 200;
        const minG = maxG * 0.6;
        return {
            MinSaleGold: trunc1(minG),
            MaxSaleGold: trunc1(maxG),
            MinSaleCoupon: trunc1(minC),
            MaxSaleCoupon: trunc1(maxC),
        };
    }
    async function runXiaotanAuto() {
        const rule = player.rule;
        if (!rule.enable_xiaotan)
            return;
        const st = pluginStatus.other.xiaotan;
        if (st.running)
            return;
        const intervalMin = Number(rule.tsm_interval) || 10;
        if (st.lastTime && timestamp() - st.lastTime < intervalMin * 60)
            return;
        st.running = true;
        try {
            await passXiaotan(st);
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
    async function getXiaotan(st, uin, from) {
        const who = uin == player.uin ? '本人' : `摊主${uin}`;
        const act = await bizUtils.actpost(0, `${P}-查询${who}`, '{!nc}cgi_farm_xiaotan_index', { uin, from });
        if (act && act.ecode == 0)
            return act;
        slog(st, `${P}查询${who}小摊失败[${(act && act.direction) || '未知错误'}]`, true);
        return null;
    }
    async function passXiaotan(st) {
        const rule = player.rule;
        const names = await cropNameMap();
        // 农场货币
        let money = 0;
        let coupon = 0;
        const nc = await ncApi.farmIndex();
        if (nc && nc.user) {
            money = Number(nc.user.money) || 0;
            coupon = Number(nc.user.coupon) || 0;
        }
        // 好友列表（uin → {uin, uId, nickname}）
        const myfriend = {};
        try {
            const frs = await ncApi.friendList();
            for (const f of Array.isArray(frs) ? frs : []) {
                if (f.uin != player.uin)
                    myfriend[f.uin] = { uin: f.uin, uId: f.uId, nickname: f.userName || f.nickname || '' };
            }
        }
        catch (e) {
            slog(st, `${P}好友列表获取失败[${(e && e.message) || e}]`, true);
        }
        // 仓库果实（全量，含 price）
        const crops = await cropList();
        // 加工坊/运输机材料ID组（运行时推导：加工坊=配方材料并集，运输机=全集-加工坊）
        const jgfSet = new Set();
        try {
            for (const it of await loadOtherConfigArray('formula')) {
                for (const m of it.materials || [])
                    jgfSet.add(Number(m.itemid));
            }
        }
        catch (e) { /* 配置缺失时退化为全集 */ }
        const ysjSet = new Set(YSJ_JGF_IDS.map(Number).filter((id) => !jgfSet.has(id)));
        // 展开勾选的上架/购买果实（999990=加工坊材料 999991=运输机材料）
        const expandIds = (arr) => {
            const out = [];
            for (const item of arr || []) {
                if (item == 999990) {
                    for (const id of jgfSet)
                        if (!out.includes(id))
                            out.push(id);
                }
                else if (item == 999991) {
                    for (const id of ysjSet)
                        if (!out.includes(id))
                            out.push(id);
                }
                else if (!out.includes(Number(item)))
                    out.push(Number(item));
            }
            return out;
        };
        const salecrop_id = expandIds(rule.tsm_up_crop);
        let buycrop_id = expandIds(rule.tsm_buy_crop);
        if (buycrop_id.length === 0)
            buycrop_id = [...ysjSet, ...jgfSet]; // 默认自动购买运输机和加工坊材料
        const saleprice_limit = Number(rule.tsm_up_price) || 2; // 1最小 2最大
        const saleprice_type = Number(rule.tsm_up_type) || 1; // 1金币 2点券
        // 本人小摊信息
        const xtinfo = await getXiaotan(st, player.uin, 0);
        if (!xtinfo || !Array.isArray(xtinfo.shelf))
            return;
        const acts = { upgrade: 0, unlock: 0, upshelf: 0, quality: 0, advertise: 0, harvest: 0, listed: 0, npc: 0, bought: 0 };
        // 小摊等级配置
        let levelCfgList = [];
        try {
            levelCfgList = await loadOtherConfigArray('xiaotanLevelCfg');
        }
        catch (e) {
            slog(st, `${P}小摊等级配置读取失败[${(e && e.message) || e}]`, true);
        }
        const levelCfgOf = (lv) => levelCfgList.find((a) => a.level == lv);
        // 自动升级小摊
        if (rule.tsm_upgrade) {
            for (let i = xtinfo.level; i < levelCfgList.length; i++) {
                const cfg = levelCfgOf(i);
                if (!cfg)
                    break;
                if ((Number(xtinfo.exp) || 0) >= cfg.coupon) {
                    const ret = await bizUtils.actpost(0, `${P}-升级小摊${i}=>${i + 1}`, '{!nc}cgi_farm_xiaotan_upgrade', {});
                    if (ret && ret.ecode == 0) {
                        xtinfo.level += 1;
                        xtinfo.exp -= cfg.coupon;
                        acts.upgrade += 1;
                        slog(st, `${P}升级成功 LV:${i}=>${i + 1}`);
                    }
                    else {
                        slog(st, `${P}升级失败[${(ret && ret.direction) || '未知错误'}]`, true);
                        break;
                    }
                }
                else
                    break;
            }
        }
        // 自动解锁货架
        if (rule.tsm_shelf_unlock) {
            let shelfnum = xtinfo.shelf.filter((a) => a.level >= 0).length;
            for (const it of UNLOCK_CFG) {
                if (shelfnum <= it.index && xtinfo.level >= it.level && coupon >= it.coupon) {
                    const ret = await bizUtils.actpost(0, `${P}-解锁货架${it.index}`, '{!nc}cgi_farm_xiaotan_openshelf', { shelf: it.index });
                    if (ret && ret.ecode == 0) {
                        shelfnum += 1;
                        coupon -= it.coupon;
                        acts.unlock += 1;
                        slog(st, `${P}解锁货架${it.index}成功，消耗点券${it.coupon}`);
                    }
                    else {
                        slog(st, `${P}解锁货架失败[${(ret && ret.direction) || '未知错误'}]`, true);
                        break;
                    }
                }
            }
        }
        // 自动升级货架
        if (rule.tsm_shelf_level) {
            for (let i = 0; i < xtinfo.shelf.length; i++) {
                const sit = xtinfo.shelf[i];
                if (sit.level >= 0 && sit.status == 0) {
                    const stageCfg = shelfStageCfg(sit.quality);
                    if (stageCfg && sit.level < stageCfg.shelfMaxLv) {
                        for (let j = sit.level; j < stageCfg.shelfMaxLv; j++) {
                            const lvCfg = shelfLvlInfo(j + 1);
                            if (coupon >= lvCfg.reqCoupon) {
                                const ret = await bizUtils.actpost(0, `${P}-升级货架${i + 1}至${j + 1}级`, '{!nc}cgi_farm_xiaotan_upshelf', { shelf: i, uppin: 0 });
                                if (ret && ret.ecode == 0) {
                                    sit.level += 1;
                                    coupon -= lvCfg.reqCoupon;
                                    acts.upshelf += 1;
                                }
                                else {
                                    slog(st, `${P}升级货架${i + 1}失败[${(ret && ret.direction) || '未知错误'}]`, true);
                                    break;
                                }
                            }
                            else
                                break;
                        }
                    }
                }
            }
        }
        // 货架满级后自动提升品质
        if (rule.tsm_shelf_stage) {
            for (let i = 0; i < xtinfo.shelf.length; i++) {
                const sit = xtinfo.shelf[i];
                if (sit.level >= 0 && sit.status == 0) {
                    for (let j = sit.quality; j < 1; j++) {
                        const curCfg = shelfStageCfg(j);
                        const nextCfg = shelfStageCfg(j + 1);
                        if (!curCfg || !nextCfg)
                            break;
                        if (sit.level == curCfg.shelfMaxLv && coupon >= nextCfg.reqCoupon) {
                            const ret = await bizUtils.actpost(0, `${P}-提升货架${i + 1}品质`, '{!nc}cgi_farm_xiaotan_upshelf', { shelf: i, uppin: 1 });
                            if (ret && ret.ecode == 0) {
                                sit.quality += 1;
                                coupon -= nextCfg.reqCoupon;
                                acts.quality += 1;
                                slog(st, `${P}货架${i + 1}品质提升成功，消耗点券${nextCfg.reqCoupon}`);
                            }
                            else {
                                slog(st, `${P}提升品质失败[${(ret && ret.direction) || '未知错误'}]`, true);
                                break;
                            }
                        }
                    }
                }
            }
        }
        const npc_itemid = (xtinfo.npc || []).map((a) => a.id);
        // 逐货架：广告 / 收取 / 上架
        for (let i = 0; i < xtinfo.shelf.length; i++) {
            const sit = xtinfo.shelf[i];
            const lvCfg = shelfLvlInfo(sit.level);
            // 自动打广告（广告结束2小时冷却后再打）
            if (sit.status == 1) {
                const adRemain = sit.advsTime + 2 * 3600 - timestamp();
                if (adRemain <= 0) {
                    const cdRemain = sit.advsTime + 2 * 3600 + lvCfg.advtCD - timestamp();
                    if (cdRemain <= 0) {
                        if (rule.tsm_advertise) {
                            const ret = await bizUtils.actpost(0, `${P}-打广告货架${i + 1}`, '{!nc}cgi_farm_xiaotan_onadvs', { shelf: i });
                            if (ret && ret.ecode == 0)
                                acts.advertise += 1;
                            else
                                slog(st, `${P}打广告失败[${(ret && ret.direction) || '未知错误'}]`, true);
                        }
                    }
                }
            }
            // 自动收取卖出的金币/点券
            if (sit.status == 2) {
                const ret = await bizUtils.actpost(0, `${P}-收取货架${i + 1}所得`, '{!nc}cgi_farm_xiaotan_harvest', { shelf: i });
                if (ret && ret.ecode == 0) {
                    acts.harvest += 1;
                    const mType = sit.saleInfo && sit.saleInfo.saleMoneyType;
                    const total = sit.saleInfo ? Math.trunc(sit.saleInfo.salePerPrice * sit.saleInfo.saleItemNum) : 0;
                    slog(st, `${P}货架${i + 1}收取成功，${mType == 0 ? `金币+${total}` : `点券+${total}`}`);
                    sit.status = 0;
                }
                else {
                    slog(st, `${P}货架${i + 1}收取失败[${(ret && ret.direction) || '未知错误'}]`, true);
                }
            }
            // 自动上架（上架冷却结束才执行）
            if (sit.status == 0) {
                const cdRemain = sit.showTime + lvCfg.upCD - timestamp();
                if (cdRemain <= 0 && salecrop_id.length > 0) {
                    let upCnt = 0;
                    for (const item of crops) {
                        if (!npc_itemid.includes(item.cId) && salecrop_id.includes(item.cId) && item.amount >= 10) {
                            upCnt += 1;
                            const sp = salePrices(item);
                            const saleNum = Math.min(item.amount, Math.floor(lvCfg.maxCnt));
                            const salePrice = saleprice_type == 1
                                ? (saleprice_limit == 1 ? sp.MinSaleGold : sp.MaxSaleGold)
                                : (saleprice_limit == 1 ? sp.MinSaleCoupon : sp.MaxSaleCoupon);
                            const ret = await bizUtils.actpost(0, `${P}-上架[${names[item.cId] || item.cId}x${saleNum}]`, '{!nc}cgi_farm_xiaotan_showgoods', {
                                shelf: i, type: saleprice_type - 1, itemid: item.cId, num: saleNum, price: salePrice,
                            });
                            if (ret && ret.ecode == 0) {
                                acts.listed += 1;
                                item.amount -= saleNum;
                                slog(st, `${P}货架${i + 1}上架${names[item.cId] || item.cId}x${saleNum}@${salePrice}${saleprice_type == 1 ? '金币' : '点券'}`);
                                break; // 每货架每轮只上架一组
                            }
                            else {
                                slog(st, `${P}上架失败[${(ret && ret.direction) || '未知错误'}]`, true);
                                break;
                            }
                        }
                        if (upCnt >= 3)
                            break;
                    }
                }
            }
        }
        // 提交NPC果实 + 领取奖励
        if (Array.isArray(xtinfo.npc) && xtinfo.npc.length > 0) {
            if (rule.tsm_npc > 0) {
                let isenough = true;
                for (const nit of xtinfo.npc) {
                    const neednum = nit.max - nit.num;
                    if (neednum > 0) {
                        const cit = crops.find((a) => a.cId == nit.id);
                        const myNum = cit && cit.amount > 0 ? cit.amount : 0;
                        if (myNum < neednum)
                            isenough = false;
                    }
                }
                // tsm_npc_way=1 时不足也逐个提交1颗试探
                for (let i = 0; i < xtinfo.npc.length; i++) {
                    const nit = xtinfo.npc[i];
                    const neednum = nit.max - nit.num;
                    if (neednum > 0) {
                        const cit = crops.find((a) => a.cId == nit.id);
                        if (cit && cit.amount > 0) {
                            const submitNum = isenough ? neednum : (rule.tsm_npc_way && nit.num == 0 ? 1 : 0);
                            if (submitNum > 0) {
                                const ret = await bizUtils.actpost(0, `${P}-提交NPC[${names[nit.id] || nit.id}x${submitNum}]`, '{!nc}cgi_farm_xiaotan_salenpc', {
                                    index: i, itemid: cit.cId, num: submitNum, type: rule.tsm_npc - 1,
                                });
                                if (ret && ret.ecode == 0) {
                                    nit.num += submitNum;
                                    cit.amount -= submitNum;
                                    acts.npc += submitNum;
                                    slog(st, `${P}提交NPC${names[nit.id] || nit.id}x${submitNum}成功`);
                                }
                                else {
                                    slog(st, `${P}提交NPC失败[${(ret && ret.direction) || '未知错误'}]`, true);
                                }
                            }
                        }
                    }
                }
            }
            // NPC全满且今日未领 → 领奖励
            let npcDone = 0;
            for (const nit of xtinfo.npc) {
                if (nit.num >= nit.max)
                    npcDone += 1;
            }
            if (npcDone == xtinfo.npc.length && (xtinfo.gifttime == 0 || dayStr(xtinfo.gifttime) < dayStr(timestamp()))) {
                const ret = await bizUtils.actpost(0, `${P}-领取NPC奖励`, '{!nc}cgi_farm_xiaotan_draw', {});
                if (ret && ret.ecode == 0)
                    slog(st, `${P}领取NPC奖励成功`);
                else
                    slog(st, `${P}领取NPC奖励失败[${(ret && ret.direction) || '未知错误'}]`, true);
            }
        }
        // 自动购买好友/陌生人小摊果实
        if (Array.isArray(rule.tsm_buy) && rule.tsm_buy.length > 0) {
            const curCfg = levelCfgOf(xtinfo.level);
            if (curCfg) {
                const buyLimit = /^([1-5]\d|60)$/.test(rule.tsm_buy_num) ? Number(rule.tsm_buy_num) : 0;
                const payTypes = Array.isArray(rule.tsm_buy_type) && rule.tsm_buy_type.length > 0 ? rule.tsm_buy_type : [1, 2];
                // 购买条件（好友/陌生人通用）：在售、目标果实、数量达下限、币种允许、余额足够
                const canBuy = (sinfo) => sinfo
                    && buycrop_id.includes(sinfo.saleItemid)
                    && (!buyLimit || sinfo.saleItemNum >= buyLimit)
                    && payTypes.includes(sinfo.saleMoneyType + 1)
                    && (sinfo.saleMoneyType == 0 ? money : coupon) >= sinfo.salePerPrice * sinfo.saleItemNum;
                const buyOne = async (sit, i, nick, uin, from) => {
                    const sinfo = sit.saleInfo;
                    const cost = Math.trunc(sinfo.salePerPrice * sinfo.saleItemNum);
                    const tip = `${names[sinfo.saleItemid] || sinfo.saleItemid}x${sinfo.saleItemNum}(${cost}${sinfo.saleMoneyType == 0 ? '金币' : '点券'})`;
                    const ret = await bizUtils.actpost(0, `${P}-购买${nick || uin}的${tip}`, '{!nc}cgi_farm_xiaotan_buygoods', { shelf: i, uin });
                    if (ret && ret.ecode == 0) {
                        acts.bought += 1;
                        if (sinfo.saleMoneyType == 0)
                            money -= cost;
                        else
                            coupon -= cost;
                        const cit = crops.find((a) => a.cId == sinfo.saleItemid);
                        if (cit)
                            cit.amount += sinfo.saleItemNum;
                        slog(st, `${P}购买成功：${nick || uin}的${tip}`);
                        return true;
                    }
                    slog(st, `${P}购买失败[${(ret && ret.direction) || '未知错误'}]`, true);
                    return false;
                };
                // ① 好友摊
                if (rule.tsm_buy.includes(1)) {
                    let buyCnt = curCfg.friendTimes - xtinfo.buyFriendTimes;
                    if (buyCnt > 0) {
                        const fUins = [];
                        const fUids = [];
                        for (const uin in myfriend) {
                            fUins.push(myfriend[uin].uin);
                            fUids.push(myfriend[uin].uId);
                        }
                        // 指定好友过滤（tsm_buy_friend）
                        let allowed = [];
                        const fsel = String(rule.tsm_buy_friend || '').replace(/[ .,;，；]+$/, '');
                        if (/^\d+([ .,;，；]+\d+)*$/.test(fsel)) {
                            allowed = fsel.split(/[ .,;，；]+/).map(Number).filter((q) => q in myfriend);
                        }
                        if (allowed.length === 0)
                            allowed = Object.keys(myfriend).map(Number);
                        // 开摊好友名单
                        const stRet = await bizUtils.actpost(0, `${P}-查询好友开摊状态`, '{!nc}cgi_farm_getstatus_filter', {
                            cmd: 3, op: 4, new: 1, friend_uins: fUins.join(','), friend_uids: fUids.join(','),
                        });
                        const openFriends = [];
                        if (stRet && stRet.ecode == 0 && stRet.xiaotanList) {
                            for (const uin in stRet.xiaotanList) {
                                if (uin != player.uin && stRet.xiaotanList[uin].flag == 1 && allowed.includes(Number(uin))) {
                                    openFriends.push(myfriend[uin]);
                                }
                            }
                        }
                        else {
                            slog(st, `${P}好友开摊状态查询失败[${(stRet && stRet.direction) || '未知错误'}]`, true);
                        }
                        for (const fr of openFriends) {
                            if (buyCnt <= 0)
                                break;
                            const fInfo = await getXiaotan(st, fr.uin, 0);
                            if (!fInfo)
                                break;
                            for (let i = 0; i < (fInfo.shelf || []).length; i++) {
                                const sit = fInfo.shelf[i];
                                if (sit.status == 1 && canBuy(sit.saleInfo)) {
                                    if (await buyOne(sit, i, fr.nickname || '好友', fr.uin, 0)) {
                                        buyCnt -= 1;
                                        if (buyCnt <= 0)
                                            break;
                                    }
                                    else
                                        break;
                                }
                            }
                        }
                    }
                }
                // ② 陌生人摊（小报广告 + 12点后搜索）
                if (rule.tsm_buy.includes(2)) {
                    let buyCnt = curCfg.strangerTimes - xtinfo.buyStrangerTimes;
                    if (buyCnt > 0) {
                        // 小报广告摊
                        const advRet = await bizUtils.actpost(0, `${P}-查询小报广告`, '{!nc}cgi_farm_xiaotan_getadvs', {});
                        const advs = advRet && advRet.ecode == 0 && Array.isArray(advRet.advslist) ? advRet.advslist : [];
                        const uins = advs.map((a) => a.uin);
                        const nickMap = await queryNicks(st, uins);
                        for (const item of advs) {
                            if (buyCnt <= 0)
                                break;
                            const sInfo = await getXiaotan(st, item.uin, 1);
                            if (!sInfo)
                                break;
                            for (let i = 0; i < (sInfo.shelf || []).length; i++) {
                                const sit = sInfo.shelf[i];
                                if (sit.status == 1 && canBuy(sit.saleInfo)) {
                                    if (await buyOne(sit, i, nickMap[item.uin] || '陌生人', item.uin, 1)) {
                                        buyCnt -= 1;
                                        if (buyCnt <= 0)
                                            break;
                                    }
                                    else
                                        break;
                                }
                            }
                        }
                        // 12点后主动搜索陌生人（剩余搜索次数 150-findTimes）
                        const hour = new Date(timestamp() * 1000).getHours();
                        const findCnt = 150 - (Number(xtinfo.findTimes) || 0);
                        if (hour >= 12 && buyCnt > 0 && findCnt > 0) {
                            for (let i = findCnt; i >= 1; i--) {
                                if (buyCnt <= 0)
                                    break;
                                const fRet = await bizUtils.actpost(0, `${P}-搜索陌生人(${i})`, '{!nc}cgi_farm_xiaotan_find', {});
                                if (!(fRet && fRet.ecode == 0 && fRet.uin))
                                    break;
                                const nickMap2 = await queryNicks(st, [fRet.uin]);
                                const sInfo = await getXiaotan(st, fRet.uin, 1);
                                if (!sInfo)
                                    break;
                                for (let j = 0; j < (sInfo.shelf || []).length; j++) {
                                    const sit = sInfo.shelf[j];
                                    if (sit.status == 1 && canBuy(sit.saleInfo)) {
                                        if (await buyOne(sit, j, nickMap2[fRet.uin] || '陌生人', fRet.uin, 1)) {
                                            buyCnt -= 1;
                                            break;
                                        }
                                        else
                                            break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        const parts = [];
        if (acts.upgrade)
            parts.push(`升摊${acts.upgrade}`);
        if (acts.unlock)
            parts.push(`解锁${acts.unlock}`);
        if (acts.upshelf)
            parts.push(`升架${acts.upshelf}`);
        if (acts.quality)
            parts.push(`提质${acts.quality}`);
        if (acts.advertise)
            parts.push(`广告${acts.advertise}`);
        if (acts.harvest)
            parts.push(`收取${acts.harvest}`);
        if (acts.listed)
            parts.push(`上架${acts.listed}`);
        if (acts.npc)
            parts.push(`NPC提交x${acts.npc}`);
        if (acts.bought)
            parts.push(`购买${acts.bought}`);
        st.summary = `等级${xtinfo.level} 货架${xtinfo.shelf.length}${parts.length ? '：' + parts.join('，') : '：本轮无动作'}`;
    }
    async function queryNicks(st, uins) {
        const map = {};
        if (!Array.isArray(uins) || uins.length === 0)
            return map;
        try {
            const ret = await bizUtils.actpost(0, `${P}-查询昵称`, '{!nc}query', { act: 2010029, uinlist: uins.join(',') });
            if (ret && ret.ecode == 0 && Array.isArray(ret.name)) {
                for (const it of ret.name)
                    map[it.uin] = it.nick;
            }
        }
        catch (e) { /* 昵称获取失败不阻塞 */ }
        return map;
    }
    let P = "小摊";
    let UNLOCK_CFG = [
        {
            "level": 2,
            "index": 3,
            "coupon": 20000
        },
        {
            "level": 4,
            "index": 4,
            "coupon": 25000
        },
        {
            "level": 6,
            "index": 5,
            "coupon": 30000
        },
        {
            "level": 8,
            "index": 6,
            "coupon": 35000
        },
        {
            "level": 10,
            "index": 7,
            "coupon": 40000
        }
    ];
    let dayStr = (ts) => new Date((Number(ts) || 0) * 1000).toDateString();
    return { runXiaotanAuto };
}
