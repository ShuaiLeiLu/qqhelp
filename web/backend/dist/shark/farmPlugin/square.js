// @ts-nocheck
// 原包 square.jsc 的函数文本与模块初始化常量。每个账号独立创建状态。
export function squareModule(modules) {
    const { player, cache } = modules.shark;
    const { bizUtils } = modules.utils;
    const { cropList } = modules.cropRepo;
    const { pluginStatus } = modules.model;
    const { timestamp, fmtsec, slog, loadOtherConfig, loadOtherConfigArray, getNextDayMS } = modules.common;
    async function runSquareAuto() {
        const rule = player.rule;
        if (!rule.enable_sm)
            return;
        const st = pluginStatus.other.square;
        if (st.running)
            return;
        const intervalMin = Number(rule.sm_interval) || 10;
        if (st.lastTime && timestamp() - st.lastTime < intervalMin * 60)
            return;
        st.running = true;
        try {
            await passSquare(st);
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
    async function passSquare(st) {
        const rule = player.rule;
        // 加工坊信息
        const jgf = await bizUtils.actpost(0, `${P}-信息查询`, '{!nc}cgi_farm_work_index', { uId: player.uid });
        if (!jgf || jgf.ecode != 0 || !jgf.workdata) {
            slog(st, `${P}信息查询失败[${(jgf && jgf.direction) || '未知错误'}]`, true);
            return;
        }
        jgf.recipeList = jgf.recipeList || [];
        // 产品库存 / 仓库果实 / 配方配置
        const prodRet = await bizUtils.actpost(0, `${P}-产品库存`, '{!nc}cgi_farm_work_productList', {});
        const repProduct = Array.isArray(prodRet && prodRet.product) ? prodRet.product : [];
        const crops = await cropList();
        const formulaConfig = await loadOtherConfigArray('formula');
        // 农场点券
        let coupon = 0;
        const nc = await ncIndexCoupon();
        coupon = nc;
        const acts = { work: 0, harvest: 0, upgraded: 0, unlocked: 0, recieved: 0, present: 0, sold: 0 };
        // 待加工产品选择
        const doProduct = await selectProducts(st, rule, jgf, repProduct, formulaConfig, crops);
        const wdata = jgf.workdata;
        const cdRemain = wdata.canNextWorkTime + 5 - timestamp();
        const workTimes = (jgf.free_work || 0) + (jgf.work || 0);
        if (cdRemain <= 0) {
            if (doProduct.length > 0 && workTimes > 0 && wdata.workRecipe == 0 && wdata.num == 0) {
                // 选第一个材料齐全的配方
                let doIt = null;
                for (const item of doProduct) {
                    const fit = formulaConfig.find((a) => a.id == item);
                    if (!fit)
                        continue;
                    let ok = true;
                    for (const mit of fit.materials || []) {
                        const cit = crops.find((a) => a.cId == mit.itemid);
                        if (!cit || cit.amount < Math.floor(mit.num)) {
                            ok = false;
                            break;
                        }
                    }
                    if (ok) {
                        doIt = fit;
                        break;
                    }
                }
                if (doIt) {
                    const ret = await bizUtils.actpost(0, `${P}-加工[${doIt.name}]`, '{!nc}cgi_farm_work_do', { recipe: doIt.id, num: 1 });
                    if (ret && ret.ecode == 0) {
                        acts.work += 1;
                        for (const mit of doIt.materials || []) {
                            const cit = crops.find((a) => a.cId == mit.itemid);
                            if (cit)
                                cit.amount -= Math.floor(mit.num);
                        }
                        wdata.workRecipe = doIt.id;
                        wdata.num = 1;
                        slog(st, `${P}开始加工[${doIt.name}]`);
                    }
                    else {
                        slog(st, `${P}加工失败[${(ret && ret.direction) || '未知错误'}]`, true);
                    }
                }
            }
        }
        else {
            // 免费加速卡（URL 推断：cgi_farm_work_freecd，失败不影响主流程）
            if (rule.sm_freecd && jgf.freeCDTimes > 0) {
                const hours = Math.floor(cdRemain / 3600);
                if (hours >= 1) {
                    const useCards = Math.min(hours, jgf.freeCDTimes);
                    slog(st, `${P}冷却剩余${fmtsec(cdRemain)}，使用免费加速卡x${useCards}`);
                    const ret = await bizUtils.actpost(0, `${P}-使用免费加速卡x${useCards}`, '{!nc}cgi_farm_work_freecd', { num: useCards });
                    if (ret && ret.ecode == 0) {
                        jgf.freeCDTimes -= useCards;
                    }
                    else {
                        slog(st, `${P}免费加速卡使用失败[${(ret && ret.direction) || '未知错误'}]`, true);
                    }
                }
            }
        }
        // 收获产品
        if (wdata.workRecipe > 0 && wdata.num > 0) {
            const fit = formulaConfig.find((a) => a.id == wdata.workRecipe);
            const tip = fit ? `${fit.name}(${wdata.workRecipe})x${wdata.num}` : `未知产品x${wdata.num}`;
            const ret = await bizUtils.actpost(0, `${P}-收获${tip}`, '{!nc}cgi_farm_work_harvest', {});
            if (ret && ret.ecode == 0) {
                acts.harvest += 1;
                slog(st, `${P}收获${tip}成功`);
                wdata.workRecipe = 0;
                wdata.num = 0;
            }
            else {
                slog(st, `${P}收获失败[${(ret && ret.direction) || '未知错误'}]`, true);
            }
        }
        // 自动升级加工坊（等级表 = config_other 段 square；探测失败则跳过并告警）
        if (rule.sm_upgrade) {
            let squareCfg = null;
            for (const key of SQUARE_CFG_KEYS) {
                try {
                    const cfg = await loadOtherConfig(key);
                    if (Array.isArray(cfg) && cfg.length && cfg[0].coupon !== undefined) {
                        squareCfg = cfg;
                        break;
                    }
                }
                catch (e) { /* 候选键不存在，继续 */ }
            }
            if (squareCfg) {
                for (let i = jgf.level; i < squareCfg.length; i++) {
                    const lvItem = squareCfg[i - 1];
                    if (!lvItem || coupon < lvItem.coupon)
                        break;
                    const ret = await bizUtils.actpost(0, `${P}-升级${i}=>${i + 1}`, '{!nc}cgi_farm_work_upgrade', {});
                    if (ret && ret.ecode == 0) {
                        coupon -= lvItem.coupon;
                        jgf.level += 1;
                        acts.upgraded += 1;
                        slog(st, `${P}升级成功 LV:${i}=>${i + 1}，消耗点券${lvItem.coupon}`);
                    }
                    else {
                        slog(st, `${P}升级失败[${(ret && ret.direction) || '未知错误'}]`, true);
                        break;
                    }
                }
            }
            else {
                slog(st, `${P}升级等级表未找到（候选键${SQUARE_CFG_KEYS.join('/')}），跳过自动升级`);
            }
        }
        // 自动解锁配方
        if (rule.sm_unlock) {
            for (const fit of formulaConfig) {
                if (fit.unlock_level <= jgf.level && !jgf.recipeList.includes(fit.id) && coupon >= fit.buy_coupon) {
                    const ret = await bizUtils.actpost(0, `${P}-解锁配方[${fit.name}]`, '{!nc}cgi_farm_work_buy', { recipeid: fit.id });
                    if (ret && ret.ecode == 0) {
                        jgf.recipeList.push(fit.id);
                        coupon -= fit.buy_coupon;
                        acts.unlocked += 1;
                        slog(st, `${P}解锁配方[${fit.name}]成功，消耗点券${fit.buy_coupon}`);
                    }
                    else {
                        slog(st, `${P}解锁配方失败[${(ret && ret.direction) || '未知错误'}]`, true);
                        break;
                    }
                }
            }
        }
        // 领取好友赠送的次数
        for (const rit of jgf.presentList || []) {
            const ret = await bizUtils.actpost(0, `${P}-领取赠送次数[${rit.uin}]`, '{!nc}cgi_farm_work_recieve', {
                cmd: rit.status == 1 ? 1 : 0, index: rit.index, uin: rit.uin,
            });
            if (ret && ret.ecode == 0)
                acts.recieved += 1;
        }
        // 赠送好友工作次数（每日10次）
        if (rule.sm_present) {
            let presentCnt = 0;
            try {
                presentCnt = Number(JSON.parse(cache.get('sm_dailydata') || '{}').jgf_present) || 0;
            }
            catch { }
            if (presentCnt < 10) {
                const uins = await pickPresentFriends(rule);
                if (uins.length > 0) {
                    const ret = await bizUtils.actpost(0, `${P}-赠送${uins.length}位好友次数`, '{!nc}cgi_farm_work_present', { uins: uins.join(',') });
                    if (ret && ret.ecode == 0) {
                        presentCnt += 1;
                        cache.set('sm_dailydata', JSON.stringify({ jgf_present: presentCnt }), getNextDayMS() - 10 * 1000);
                        acts.present += 1;
                        slog(st, `${P}赠送好友工作次数成功`);
                    }
                    else {
                        slog(st, `${P}赠送失败[${(ret && ret.direction) || '未知错误'}]`, true);
                    }
                }
            }
        }
        // 出售产品（超出保留部分换点券，单次≤99分批）
        const keep = /^\d+$/.test(rule.sm_sale) ? Number(rule.sm_sale) : -1;
        if (keep >= 0) {
            for (const item of repProduct) {
                const saleNum = item.num - keep;
                if (saleNum > 0) {
                    const fit = formulaConfig.find((a) => a.id == item.id);
                    if (!fit)
                        continue;
                    let remaining = saleNum;
                    let gained = 0;
                    while (remaining > 0) {
                        const batch = Math.min(remaining, 99);
                        const ret = await bizUtils.actpost(0, `${P}-售出[${fit.name}]x${batch}`, '{!nc}cgi_farm_work_sale', { id: item.id, num: batch });
                        if (ret && ret.ecode == 0) {
                            gained += Number(ret.sale) || 0;
                        }
                        else {
                            slog(st, `${P}售出失败[${(ret && ret.direction) || '未知错误'}]`, true);
                            break;
                        }
                        remaining -= batch;
                    }
                    if (gained > 0) {
                        acts.sold += saleNum - remaining;
                        slog(st, `${P}售出[${fit.name}]x${saleNum - remaining}，获得点券x${gained}`);
                    }
                }
            }
        }
        const parts = [];
        if (acts.work)
            parts.push(`加工${acts.work}`);
        if (acts.harvest)
            parts.push(`收获${acts.harvest}`);
        if (acts.upgraded)
            parts.push(`升级${acts.upgraded}`);
        if (acts.unlocked)
            parts.push(`解锁${acts.unlocked}`);
        if (acts.recieved)
            parts.push(`领赠${acts.recieved}`);
        if (acts.present)
            parts.push(`赠送${acts.present}`);
        if (acts.sold)
            parts.push(`售产品x${acts.sold}`);
        st.summary = `等级${jgf.level} 配方${jgf.recipeList.length}${parts.length ? '：' + parts.join('，') : '：本轮无动作'}`;
    }
    async function selectProducts(st, rule, jgf, repProduct, formulaConfig, crops) {
        const smFormula = Array.isArray(rule.sm_formula) ? rule.sm_formula : [];
        const doProduct = [];
        const stockOf = (id) => {
            const pit = repProduct.find((a) => a.id == id);
            return pit ? pit.num : 0;
        };
        if (smFormula.some((v) => v == 999993)) {
            const q = Number(rule.sm_formula_quantity) || 0;
            for (const id of jgf.recipeList) {
                if (stockOf(id) < q && !doProduct.includes(id))
                    doProduct.push(id);
            }
        }
        else if (smFormula.some((v) => v == 999990)) {
            for (const id of jgf.recipeList) {
                if (stockOf(id) < 3 && !doProduct.includes(id))
                    doProduct.push(id);
            }
        }
        else if (smFormula.some((v) => v == 999991)) {
            // 当前运输机订单缺少的产品（type=81 且已解锁配方）
            return (async () => {
                const order = await bizUtils.actpost(0, `${P}-运输机订单查询`, '{!nc}cgi_farm_order_index', { queryData: 1 });
                const out = [];
                if (order && order.ecode == 0) {
                    for (const it of order.info || []) {
                        for (const cit of it.condition || []) {
                            if (cit.type == 81 && jgf.recipeList.includes(cit.itemid) && stockOf(cit.itemid) == 0 && !out.includes(cit.itemid)) {
                                out.push(cit.itemid);
                            }
                        }
                    }
                }
                return out;
            })();
        }
        else if (smFormula.some((v) => v == 999992)) {
            // 每日点券收益最高的产品（sale_coupon × 每日加工次数）
            const arr = [];
            for (const fit of formulaConfig) {
                if (!jgf.recipeList.includes(fit.id) || !fit.worktime)
                    continue;
                const pit = repProduct.find((a) => a.id == fit.id);
                arr.push({
                    id: fit.id,
                    saleCoupon: (pit && pit.sale_coupon) || fit.sale_coupon || 0,
                    workcount: Math.trunc((24 * 3600) / fit.worktime),
                });
            }
            arr.sort((a, b) => b.saleCoupon * b.workcount - a.saleCoupon * a.workcount);
            return arr.map((a) => a.id);
        }
        else if (smFormula.some((v) => v == 999994)) {
            // 材料充足的产品按库存升序
            const arr = [];
            for (const fit of formulaConfig) {
                if (!jgf.recipeList.includes(fit.id))
                    continue;
                let ok = true;
                for (const mit of fit.materials || []) {
                    const cit = crops.find((a) => a.cId == mit.itemid);
                    if (!cit || cit.amount < Math.floor(mit.num)) {
                        ok = false;
                        break;
                    }
                }
                if (ok)
                    arr.push({ id: fit.id, stock: stockOf(fit.id) });
            }
            arr.sort((a, b) => a.stock - b.stock);
            return arr.map((a) => a.id);
        }
        else {
            for (const formula of smFormula) {
                if (formula < 999990 && jgf.recipeList.includes(formula))
                    doProduct.push(formula);
            }
        }
        return doProduct;
    }
    async function pickPresentFriends(rule) {
        const frs = await bizUtils.actpost(0, '加工坊-好友列表', '{!nc}cgi_farm_getFriendList', { mod: 'friend' });
        if (!Array.isArray(frs) || frs.length === 0)
            return [];
        const sel = String(rule.sm_friend || '').replace(/[ .,;，；]+$/, '');
        let uins = [];
        if (/^\d+([ .,;，；]+\d+)*$/.test(sel)) {
            uins = sel.split(/[ .,;，；]+/).map(Number);
        }
        const all = frs.filter((f) => f.uin != player.uid).map((f) => f.uin);
        if (uins.length <= 10) {
            // 指定不足10个时随机补足
            const pool = [...all].sort(() => Math.random() - 0.5);
            for (const u of pool) {
                if (uins.length >= 10)
                    break;
                if (!uins.includes(u))
                    uins.push(u);
            }
        }
        return uins.slice(0, 10);
    }
    async function ncIndexCoupon() {
        const ret = await bizUtils.actpost(0, `${P}-农场信息`, '{!nc}cgi_farm_index', { act: 'run', mod: 'user', v_client: 1 });
        return ret && ret.user ? Number(ret.user.coupon) || 0 : 0;
    }
    let P = "加工坊";
    let SQUARE_CFG_KEYS = [
        "square",
        "squareLevelCfg",
        "squareConfig",
        "workConfig"
    ];
    return { runSquareAuto };
}
