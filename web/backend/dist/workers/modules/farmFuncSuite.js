/**
 * 20/25 农•功能[番茄]@0.0.1 — 1:1 逆向原生融合模块
 *
 * 完整还原（全部走官方 *.qq.com CGI）：
 * 1. 运输机（transport.js）：cgi_farm_order_index / commit / freecd / refresh
 * 2. 种子精华（seedFuse.js）：cgi_farm_essence (index/harvest/plant/sale) + {!ncf}cgi_farm_seed_list
 * 3. 蜂巢（bee.js）：cgi_farm_hive_index / harvest / work / sale / upgrade (蜂巢&蜂箱) / restend
 * 4. 路边小摊（xiaotan.js）：cgi_farm_xiaotan_index / upgrade / openshelf / upshelf(uppin=0|1) / onadvs / harvest / showgoods / salenpc / draw
 * 5. 加工坊（square.js）：cgi_farm_work_index / productList / do / freecd / harvest / upgrade / buy / recieve / present / sale
 * 6. 许愿树（wish.js）：cgi_farm_wish_index / plant / harvest / star(一键/摘星/升阶/抽奖) / help
 * 7. 订单小屋（xiaowu.js）：act_ios_dingdan (index/ex/ref, platform=14, market=16, appid=353，钻石单 bonus===1 优先，>3天自动刷)
 * 8. 鱼塘与珍珠蚌（fish.js）：cgi_fish_index / harvest / plant / buy / fertilize / pair / user_rep / sale / piece / pearl_gift / cgi_pearl_mussles
 * 9. 捕鱼商店与铜银金福袋（exchange.js）：cgi_farm_buling (shopIndex/shopEx) + cgi_farm_virtualtool_usage
 * 10. 多选包裹自动开启（pkgMgr.js）：cgi_multipkg (index showtype=1 / use itemid num)
 */
function callUrl(ctx, url, params = {}) {
    const m = url.match(/^\{!(ncf|nc|mc)\}(.+)$/);
    const realm = (m ? m[1] : 'nc');
    const path = m ? m[2] : url;
    const clean = {};
    for (const [k, v] of Object.entries(params)) {
        if (v === undefined)
            continue;
        clean[k] = typeof v === 'boolean' ? (v ? 1 : 0) : v;
    }
    return ctx.cgi.callShark(realm, path, clean);
}
function num(v, def = 0) {
    const n = Number(v);
    return Number.isFinite(n) ? n : def;
}
function arr(v) {
    return Array.isArray(v) ? v : [];
}
function parseIntList(raw) {
    return String(raw || '')
        .split(/[\s,，;；/|]+/)
        .map((s) => Number(s.trim()))
        .filter((n) => Number.isFinite(n) && n > 0);
}
/** 1. 运输机订单提交 / 免费刷新 / 免费加速卡 */
export async function runTransportOrderRound(ctx) {
    const result = await ctx.runTransport({
        enable_transport: ctx.farm.funcTransportEnable, om_refresh_material: ctx.farm.funcTransportAutoRefresh,
        om_freecd: ctx.farm.funcTransportFreeCd, om_freecd_last: false,
    });
    if (result.stopped?.authExpired)
        ctx.onAuthExpired(result.stopped.message);
    return { actions: result.actions, summary: result.summary, authExpired: result.stopped?.authExpired };
}
/** 2. 种子精华提炼 / 收取 / 超额售出 */
export async function runSeedEssenceRound(ctx) {
    const result = await ctx.runSeedEssence({
        enable_sfm: ctx.farm.funcSeedEssenceEnable, sfm_seed_select: ctx.farm.funcSeedEssenceIds.replace(/[、/|]+/g, ','),
        sfm_seed_exceeded: ctx.farm.funcSeedEssenceKeep, sfm_essence_sale: ctx.farm.funcSeedEssenceSaleKeep,
    });
    if (result.stopped?.authExpired)
        ctx.onAuthExpired(result.stopped.message);
    return { actions: result.actions, summary: result.summary, authExpired: result.stopped?.authExpired };
}
/** 3. 蜂巢（收取/派出/喂花粉加速/售蜂蜜/升级蜂巢与蜂箱） */
export async function runHiveRound(ctx) {
    const mode = ctx.farm.funcBeeHoneyMode;
    const result = await ctx.runHive({
        enable_bee: ctx.farm.funcBeeEnable, hive_auto: true, hive_money_use: ctx.farm.autoFeedHive,
        hive_pollen_use: true, hive_honey_sell: mode === 'sell' ? 1 : mode === 'upgrade_bee' ? 2 : 0,
        hive_upgrade: ctx.farm.autoHiveUpgrade ? ctx.farm.autoHiveUpgradeLevel : 0,
    });
    if (result.stopped?.authExpired)
        ctx.onAuthExpired(result.stopped.message);
    return { actions: result.actions, summary: result.summary, authExpired: result.stopped?.authExpired };
}
/** 4. 路边小摊（升级/解锁货架/升品质/打广告/收货款/NPC需求领奖） */
export async function runXiaotanRound(ctx) {
    if (!ctx.farm.funcXiaotanEnable)
        return { actions: 0, summary: '路边小摊未开启' };
    let actions = 0;
    const notes = [];
    const idx = await callUrl(ctx, '{!nc}cgi_farm_xiaotan_index', { uin: ctx.qq, from: 0 });
    if (idx.authExpired)
        return { actions: 0, summary: '登录态失效', authExpired: true };
    const d = (idx.data ?? {});
    if (num(d.ecode, -1) !== 0)
        return { actions: 0, summary: d.direction || '查路边小摊失败' };
    const shelves = arr(d.shelf ?? d.shelves ?? d.list);
    let harvested = 0;
    let advCount = 0;
    for (let i = 0; i < shelves.length; i++) {
        const sh = shelves[i];
        if (num(sh.status) === 2 || num(sh.sold) === 1) {
            const hr = await callUrl(ctx, '{!nc}cgi_farm_xiaotan_harvest', { shelf: i });
            if (num(hr.data?.ecode, -1) === 0) {
                harvested++;
                actions++;
            }
        }
        if (ctx.farm.funcXiaotanAutoAdv && num(sh.cid) > 0 && num(sh.adv) === 0 && advCount === 0) {
            const ar = await callUrl(ctx, '{!nc}cgi_farm_xiaotan_onadvs', { shelf: i });
            if (num(ar.data?.ecode, -1) === 0) {
                advCount++;
                actions++;
            }
        }
        if (ctx.farm.funcXiaotanAutoUpgrade && num(sh.open) === 0 && num(sh.canOpen) === 1) {
            const or = await callUrl(ctx, '{!nc}cgi_farm_xiaotan_openshelf', { shelf: num(sh.index, i) });
            if (num(or.data?.ecode, -1) === 0) {
                actions++;
                notes.push(`开货架#${i + 1}`);
            }
        }
    }
    if (ctx.farm.funcXiaotanAutoUpgrade && num(d.canUpgrade) === 1) {
        const ur = await callUrl(ctx, '{!nc}cgi_farm_xiaotan_upgrade', {});
        if (num(ur.data?.ecode, -1) === 0) {
            actions++;
            notes.push('升级小摊');
        }
    }
    // 领取 NPC 奖励
    const dr = await callUrl(ctx, '{!nc}cgi_farm_xiaotan_draw', {});
    if (num(dr.data?.ecode, -1) === 0) {
        actions++;
        notes.push('领NPC奖');
    }
    if (harvested)
        notes.push(`收货架x${harvested}`);
    if (advCount)
        notes.push('打广告');
    return { actions, summary: notes.length ? notes.join(' / ') : `小摊Lv.${num(d.lv ?? d.level)}待机` };
}
/** 5. 加工坊（收获/加工/免费加速/升级/领好友赠送/送好友次数/超额出售） */
export async function runWorkshopExtRound(ctx) {
    if (!ctx.farm.funcWorkshopEnable)
        return { actions: 0, summary: '加工坊扩展未开启' };
    let actions = 0;
    const notes = [];
    const idx = await callUrl(ctx, '{!nc}cgi_farm_work_index', { uId: ctx.uId || ctx.qq });
    if (idx.authExpired)
        return { actions: 0, summary: '登录态失效', authExpired: true };
    const d = (idx.data ?? {});
    if (num(d.ecode, -1) !== 0)
        return { actions: 0, summary: d.direction || '查加工坊失败' };
    // 收获已完成加工产品
    if (num(d.harvestNum) > 0 || num(d.done) > 0 || arr(d.doneList).length > 0) {
        const hr = await callUrl(ctx, '{!nc}cgi_farm_work_harvest', {});
        if (num(hr.data?.ecode, -1) === 0) {
            actions++;
            notes.push('收成品');
        }
    }
    // 领取好友赠送工作次数
    for (const r of arr(d.recieveList ?? d.receiveList)) {
        const rr = await callUrl(ctx, '{!nc}cgi_farm_work_recieve', { uin: r.uin });
        if (num(rr.data?.ecode, -1) === 0) {
            actions++;
            notes.push(`领赠次(${r.uin})`);
        }
    }
    // 免费加速卡
    if (ctx.farm.funcWorkshopFreeCd && num(d.working) > 0) {
        const fc = await callUrl(ctx, '{!nc}cgi_farm_work_freecd', { num: 1 });
        if (num(fc.data?.ecode, -1) === 0) {
            actions++;
            notes.push('加速卡');
        }
    }
    // 指定配方加工
    const recipeIds = parseIntList(ctx.farm.funcWorkshopRecipeIds);
    if (recipeIds.length > 0) {
        for (const rid of recipeIds) {
            const dr = await callUrl(ctx, '{!nc}cgi_farm_work_do', { recipe: rid, num: 1 });
            if (num(dr.data?.ecode, -1) === 0) {
                actions++;
                notes.push(`加工#${rid}`);
                break;
            }
        }
    }
    // 升级加工坊
    if (ctx.farm.funcWorkshopAutoUpgrade && num(d.canUpgrade) === 1) {
        const ur = await callUrl(ctx, '{!nc}cgi_farm_work_upgrade', {});
        if (num(ur.data?.ecode, -1) === 0) {
            actions++;
            notes.push('升加工坊');
        }
    }
    // 超额产品出售换点券
    const saleKeep = num(ctx.farm.funcWorkshopSaleKeep, -1);
    if (saleKeep >= 0) {
        const pl = await callUrl(ctx, '{!nc}cgi_farm_work_productList', {});
        let sold = 0;
        for (const item of arr(pl.data?.list ?? pl.data?.products)) {
            const extra = num(item.num) - saleKeep;
            if (extra > 0) {
                const sr = await callUrl(ctx, '{!nc}cgi_farm_work_sale', { id: item.id, num: extra });
                if (num(sr.data?.ecode, -1) === 0) {
                    sold += extra;
                    actions++;
                }
            }
        }
        if (sold > 0)
            notes.push(`售成品x${sold}`);
    }
    return { actions, summary: notes.length ? notes.join(' / ') : `加工坊Lv.${num(d.lv ?? d.level)}待机` };
}
/** 6. 许愿树（收获/魔法棒一键摘星/逐颗摘星/许愿星升阶或抽奖/帮好友祝福） */
export async function runWishTreeRound(ctx) {
    if (!ctx.farm.funcWishEnable)
        return { actions: 0, summary: '许愿树扩展未开启' };
    let actions = 0;
    const notes = [];
    const ownerId = ctx.uId || ctx.qq;
    const idx = await callUrl(ctx, '{!nc}cgi_farm_wish_index', { ownerId });
    if (idx.authExpired)
        return { actions: 0, summary: '登录态失效', authExpired: true };
    const d = (idx.data ?? {});
    if (num(d.ecode, -1) !== 0)
        return { actions: 0, summary: d.direction || '查许愿树失败' };
    // 收获
    if (num(d.canHarvest) === 1 || num(d.status) === 2) {
        const hr = await callUrl(ctx, '{!nc}cgi_farm_wish_harvest', {});
        if (num(hr.data?.ecode, -1) === 0) {
            actions++;
            notes.push('收许愿礼');
        }
    }
    // 魔法棒一键摘星 或 常规摘星
    if (ctx.farm.funcWishMagicWand && num(d.starNum) < 10) {
        const mr = await callUrl(ctx, '{!nc}cgi_farm_wish_star', { type: 1 });
        if (num(mr.data?.ecode, -1) === 0) {
            actions++;
            notes.push('魔法棒摘星');
        }
    }
    else {
        for (let i = 1; i <= 10; i++) {
            if (num(d[`star${i}`]) === 1) {
                const sr = await callUrl(ctx, '{!nc}cgi_farm_wish_star', { type: 0, id: i });
                if (num(sr.data?.ecode, -1) === 0) {
                    actions++;
                    notes.push(`摘星#${i}`);
                }
            }
        }
    }
    // 许愿星：1=自动升阶(<15) / 2=许愿池抽奖
    if (ctx.farm.funcWishVstarMode === 'upgrade' && num(d.starLv) < 15) {
        const ur = await callUrl(ctx, '{!nc}cgi_farm_wish_star', { act: 'upgrade', num: 1 });
        if (num(ur.data?.ecode, -1) === 0) {
            actions++;
            notes.push('许愿星升阶');
        }
    }
    else if (ctx.farm.funcWishVstarMode === 'draw') {
        for (let i = 0; i < 3; i++) {
            const dr = await callUrl(ctx, '{!nc}cgi_farm_wish_star', { act: 'random' });
            if (num(dr.data?.ecode, -1) !== 0)
                break;
            actions++;
            notes.push('许愿池抽奖');
        }
    }
    // 帮好友祝福（每日最多 12 次）
    if (ctx.farm.funcWishHelpFriend) {
        const fl = await callUrl(ctx, '{!nc}cgi_farm_getFriendList', { mod: 'friend' });
        let helped = 0;
        for (const f of arr(fl.data).slice(0, 12)) {
            const hr = await callUrl(ctx, '{!nc}cgi_farm_wish_help', { ownerId: f.uId });
            if (num(hr.data?.ecode, -1) === 0) {
                helped++;
                actions++;
            }
        }
        if (helped > 0)
            notes.push(`祝福好友x${helped}`);
    }
    return { actions, summary: notes.length ? notes.join(' / ') : '许愿树待机' };
}
/** 7. 订单小屋（钻石单 bonus===1 优先，>3天无钻石单自动刷新，1:1 还原 xiaowu.js） */
export async function runOrderHouseRound(ctx) {
    if (!ctx.farm.funcOrderHouseEnable)
        return { actions: 0, summary: '订单小屋未开启' };
    let actions = 0;
    const now = Math.floor(Date.now() / 1000);
    const infoRes = await callUrl(ctx, '{!nc}act_ios_dingdan', { act: 'index', platform: 14 });
    if (infoRes.authExpired)
        return { actions: 0, summary: '登录态失效', authExpired: true };
    const info = (infoRes.data ?? {});
    if (num(info.ecode, -1) !== 0)
        return { actions: 0, summary: info.direction || '查订单小屋失败' };
    const diamondOnly = ctx.farm.funcOrderHouseDiamondOnly;
    const materialEnough = (i) => {
        const d = info[`dd${i}`];
        return Array.isArray(d) && d.length >= 2 && num(d[0].rep) >= num(d[0].num) && num(d[1].rep) >= num(d[1].num);
    };
    let limit = num(info.limit);
    let submitted = 0;
    let hasDiamond = false;
    // 1) 钻石订单优先
    for (let i = 0; i < 4; i++) {
        if (num(info[`bonus${i}`]) === 1) {
            hasDiamond = true;
            if (limit < 8 && materialEnough(i)) {
                const r = await callUrl(ctx, '{!nc}act_ios_dingdan', {
                    act: 'ex', id: i + 1, platform: 14, market: 16, appid: 353,
                });
                if (num(r.data?.ecode, -1) === 0) {
                    submitted++;
                    limit++;
                    actions++;
                }
            }
        }
    }
    // 2) 非钻石订单
    if (!diamondOnly) {
        for (let i = 0; i < 4; i++) {
            if (num(info[`bonus${i}`]) === 1)
                continue;
            if (limit < 8 && materialEnough(i)) {
                const r = await callUrl(ctx, '{!nc}act_ios_dingdan', {
                    act: 'ex', id: i + 1, platform: 14, market: 16, appid: 353,
                });
                if (num(r.data?.ecode, -1) === 0) {
                    submitted++;
                    limit++;
                    actions++;
                }
            }
        }
    }
    // 3) 无钻石订单且超过 3 天自动刷新
    let refreshed = false;
    if (!hasDiamond && ctx.farm.funcOrderHouseAutoRefresh && now - num(info.ref_t) > 24 * 3 * 3600) {
        const rr = await callUrl(ctx, '{!nc}act_ios_dingdan', {
            act: 'ref', platform: 14, market: 16, appid: 353,
        });
        if (num(rr.data?.ecode, -1) === 0) {
            refreshed = true;
            actions++;
        }
    }
    return {
        actions,
        summary: `小屋Lv.${num(info.lv)} 今日${limit}/8${submitted ? ` 交${submitted}单` : ''}${refreshed ? ' 已刷新' : ''}`,
    };
}
/** 8. 鱼塘、珍珠蚌、碎片合成、捕鱼商店、福袋与多选包裹开启 */
export async function runFishAndPkgRound(ctx) {
    let actions = 0;
    let authExpired = false;
    const notes = [];
    if (ctx.farm.funcFishEnable) {
        const fish = await ctx.runFish({
            enable_fish: true,
            fishFood: ctx.farm.funcFishFoodId,
            piece_compose: ctx.farm.funcFishPieceCompose,
        });
        actions += fish.actions;
        notes.push(fish.summary);
        if (fish.stopped?.authExpired || fish.stopped?.banUntil || fish.stopped?.freqCooldownUntil) {
            return { actions, summary: fish.summary, authExpired: fish.stopped.authExpired };
        }
    }
    // B) 捕鱼商店兑换（贝壳） & 铜/银/金福袋开启
    if (ctx.farm.funcBulingExchangeIds.trim()) {
        const targets = ctx.farm.funcBulingExchangeIds
            .split(/[\s;；/|]+/)
            .map((s) => s.trim())
            .filter(Boolean);
        const shop = await callUrl(ctx, '{!nc}cgi_farm_buling', { act: 'shopIndex' });
        const items = arr(shop.data?.list ?? shop.data?.shop);
        for (let i = 0; i < items.length; i++) {
            const key = `${items[i].itemtype},${items[i].itemId ?? items[i].id}`;
            if (targets.includes(key) || targets.includes(String(i + 1))) {
                const ex = await callUrl(ctx, '{!nc}cgi_farm_buling', { act: 'shopEx', id: i + 1 });
                if (num(ex.data?.ecode, -1) === 0) {
                    actions++;
                    notes.push(`捕鱼换#${i + 1}`);
                }
            }
        }
    }
    if (ctx.farm.funcOpenLuckyBags) {
        const vt = await callUrl(ctx, '{!nc}cgi_farm_get_virtualtools', {});
        const bags = [
            { id: 245, name: '铜福袋' },
            { id: 246, name: '银福袋' },
            { id: 247, name: '金福袋' },
        ];
        for (const item of arr(vt.data?.virtualtool ?? vt.data?.list ?? vt.data)) {
            const bag = bags.find((b) => b.id === num(item.id));
            if (bag && num(item.num) > 0) {
                const ur = await callUrl(ctx, '{!nc}cgi_farm_virtualtool_usage', { id: bag.id, num: 1 });
                if (num(ur.data?.ecode, -1) === 0) {
                    actions++;
                    notes.push(`开${bag.name}`);
                }
            }
        }
    }
    // C) 多选包裹自动开启（cgi_multipkg: 105 神兽包 / 171 应龙包 / 31 铂金红包等）
    if (ctx.farm.funcPkgAutoOpen) {
        const pkgIds = parseIntList(ctx.farm.funcPkgIds);
        if (pkgIds.length > 0) {
            const mp = await callUrl(ctx, '{!nc}cgi_multipkg', { act: 'index', showtype: 1 });
            if (mp.authExpired || mp.banUntil || mp.freqCooldownUntil)
                return { actions, summary: mp.message, authExpired: mp.authExpired };
            const list = arr(mp.data?.item ?? mp.data?.list ?? mp.data?.pkgs ?? mp.data);
            let opened = 0;
            for (const item of list) {
                const id = num(item.id ?? item.itemid);
                const count = num(item.num);
                if (pkgIds.includes(id) && count > 0) {
                    const ur = await callUrl(ctx, '{!nc}cgi_multipkg', { act: 'use', itemid: id, num: count });
                    if (num(ur.data?.ecode, -1) === 0) {
                        opened += count;
                        actions++;
                    }
                }
            }
            if (opened > 0)
                notes.push(`开包裹x${opened}`);
        }
    }
    return {
        actions,
        summary: notes.length ? notes.join(' / ') : '鱼塘与包裹扩展巡检完成',
        authExpired,
    };
}
/** 9. 农场功能与包裹实时快照（包裹库存 / 福袋 / 捕鱼补领商店 / 订单小屋 / 小仙 / 自定义地块种植） */
export async function fetchFarmExtSnapshot(ctx) {
    const [rPkg, rVt, rBuling] = await Promise.all([
        callUrl(ctx, '{!nc}cgi_multipkg', { act: 'index', showtype: 1 }),
        callUrl(ctx, '{!nc}cgi_farm_get_virtualtools', {}),
        callUrl(ctx, '{!nc}cgi_farm_buling', { act: 'shopIndex' }),
    ]);
    if ([rPkg, rVt, rBuling].some((x) => x.authExpired)) {
        return { ok: false, message: '授权已过期', metrics: [], rows: [] };
    }
    const pkgList = arr(rPkg.data?.item ?? rPkg.data?.list ?? rPkg.data?.pkgs ?? rPkg.data).filter((x) => num(x.num) > 0);
    const vtList = arr(rVt.data?.virtualtool ?? rVt.data?.list ?? rVt.data);
    const bagMap = {
        245: { name: '铜福袋', num: 0 },
        246: { name: '银福袋', num: 0 },
        247: { name: '金福袋', num: 0 },
    };
    for (const it of vtList) {
        const id = num(it.id);
        if (bagMap[id])
            bagMap[id].num = num(it.num);
    }
    const totalBags = bagMap[245].num + bagMap[246].num + bagMap[247].num;
    const shopList = arr(rBuling.data?.list ?? rBuling.data?.shop);
    const rows = [
        {
            id: 'fe-lucky-bags',
            name: '铜 / 银 / 金福袋自动开启',
            col1: `铜 ${bagMap[245].num} · 银 ${bagMap[246].num} · 金 ${bagMap[247].num}`,
            col2: '自动开启仓库虚拟道具福袋（ID 245/246/247）',
            status: ctx.farm.funcOpenLuckyBags ? '自动开启中' : '手动触发',
            action: { label: '立即开福袋', actionId: 'fish_pkg' },
        },
        {
            id: 'fe-multipkg',
            name: '多选包裹批量开启（神兽包 / 应龙包 / 铂金红包）',
            col1: `背包可选包裹 ${pkgList.length} 种`,
            col2: ctx.farm.funcPkgIds ? `自动开启 ID：${ctx.farm.funcPkgIds}` : '在右上角齿轮勾选/填写包裹 ID（如 105,171,31）',
            status: ctx.farm.funcPkgAutoOpen ? '自动开启中' : '手动触发',
            action: { label: '开包裹', actionId: 'fish_pkg' },
        },
        {
            id: 'fe-buling',
            name: '补领商店 / 捕鱼贝壳 / 多渠道兑换',
            col1: `商店项目 ${shopList.length} 项`,
            col2: ctx.farm.funcBulingExchangeIds ? `目标：${ctx.farm.funcBulingExchangeIds}` : '支持按商品编号或 type,id 自动兑换',
            status: ctx.farm.funcBulingExchangeIds.trim() ? '自动兑换中' : '已同步',
            action: { label: '执行兑换', actionId: 'fish_pkg' },
        },
        {
            id: 'fe-order-house',
            name: '订单小屋自动提交与刷新',
            col1: ctx.farm.funcOrderHouseEnable ? '自动托管中' : '待开启',
            col2: '自动提交满足库存的订单小屋任务并刷新不划算订单',
            status: ctx.farm.funcOrderHouseEnable ? '运行中' : '手动触发',
            action: { label: '跑订单小屋', actionId: 'order_house' },
        },
        {
            id: 'fe-xiaoxian',
            name: '小仙 / 营养液 / 好友助力扩展',
            col1: ctx.farm.xiaoxianEnable ? '自动托管中' : '待开启',
            col2: '农场助手全套扩展（小仙日常、营养液与好友互动增强）',
            status: ctx.farm.xiaoxianEnable ? '运行中' : '手动触发',
            action: { label: '执行小仙', actionId: 'xiaoxian' },
        },
        {
            id: 'fe-land-plant',
            name: '按地块编号自定义种植规则',
            col1: ctx.farm.landPlantRulesEnable ? '已启用规则' : '使用常规播种',
            col2: ctx.farm.landPlantRules ? `规则：${ctx.farm.landPlantRules.slice(0, 48)}` : '支持按地块区间配置指定作物或 #1~#4 节气种',
            status: ctx.farm.landPlantRulesEnable ? '自动生效' : '默认模式',
            action: { label: '按规则补种', actionId: 'land_plant' },
        },
    ];
    for (const p of pkgList.slice(0, 25)) {
        const pid = num(p.id ?? p.itemid);
        rows.push({
            id: `fe-pkg-${pid}`,
            name: `包裹 #${pid} · ${p.name || '多选礼包'}`,
            col1: `库存 ${num(p.num)} 个`,
            col2: '可通过右上角齿轮加入自动开启包裹 ID 列表',
            status: '背包中',
            action: { label: '开启', actionId: 'fish_pkg' },
        });
    }
    return {
        ok: true,
        metrics: [
            { label: '多选包裹种类', value: `${pkgList.length} 种`, tone: 'accent' },
            { label: '铜/银/金福袋', value: `${totalBags} 个`, tone: 'orange' },
            { label: '补领商店商品', value: `${shopList.length} 项`, tone: 'green' },
            { label: '自定义地块规则', value: ctx.farm.landPlantRulesEnable ? '已启用' : '默认播种' },
        ],
        rows,
    };
}
