// Named function records from Farm Helper 0.7.5. One invocation advances one farm round.
export async function runOrdinary({ claimDailySeed, dailyOnly, player, time, cache, logger, actpost, cropData, cropsParames, ensureCropData, shop_seed, shiguang_seed_id, seed_flag, state, nutrients, train, PREHARVEST_FERTILIZER_SECONDS }) {
    return ordinaryRound();
    async function ordinaryRound() {
        for (;;) {
            let sleep = [1860];
            const now = time.getTime();
            const week = time.getDayOfWeek() || 7;
            const today = fmtdt(now).date;
            if (!(await getzuan(1)).isok) {
                break;
            }
            if (!(await getjieqi(1)).isok) {
                break;
            }
            await getAdvancedSeeds(1);
            const seedBag = await get_rep_seed(1);
            if (dailyOnly && !seedBag.isok)
                throw new Error('种子与肥料库存读取失败');
            await get_rep_crop(1);
            await get_rep_couponcrop(1);
            await get_rep_tool(1);
            if (!(await getNC(1)).isok) {
                break;
            }
            const knownCropIds = [
                ...state.ncinfo.farmlandStatus.map(land => land.a),
                ...(state.jieqiinfo.seedList || []).map(item => item.id),
            ];
            if (player.rule.seed_lock) {
                knownCropIds.push(...state.rep_seed.map(item => item.cId));
            }
            if (player.rule.fruit_lock || player.rule.fruit_sale) {
                knownCropIds.push(...state.rep_crop.map(item => item.cId));
                knownCropIds.push(...state.rep_couponcrop.map(item => item.cId));
            }
            await ensureCropData(knownCropIds);
            if ('seedList' in state.jieqiinfo) {
                state.jieqiinfo.seedList.reverse();
                state.jieqi_seed_id = [];
                for (const item of state.jieqiinfo.seedList) {
                    if (item.count >= 4) {
                        state.jieqi_seed_id.unshift(item.id);
                    }
                    else {
                        state.jieqi_seed_id.push(item.id);
                    }
                }
            }
            seed_flag['#1'] = shiguang_seed_id;
            seed_flag['#2'] = state.jieqi_seed_id;
            state.nolight_seed_id = buildNoLightSeedIds(state.rep_seed);
            seed_flag['#8'] = state.nolight_seed_id;
            const plant_rule = {};
            for (const pit of player.rule.farm_plant) {
                if (/^(\d+([ ,.;，；]\d+)*|\d+-\d+)=#?\d+([ ,.;，；]#?\d+)*$/.test(pit)) {
                    const arr = pit.split('=');
                    const brr = arr[1].split(/[ ,.;，；]/).map(a => /^\d+$/.test(a) ? Number(a) : a);
                    if (arr[0].includes('-')) {
                        const crr = arr[0].split('-').map(Number);
                        crr.sort((a, b) => a - b);
                        const lastPlot = Math.min(crr[1], state.ncinfo.farmlandStatus.length);
                        for (let i = Math.max(1, crr[0]); i <= lastPlot; i++) {
                            plant_rule[i] = brr;
                        }
                    }
                    else {
                        const crr = arr[0].split(/[ ,.;，；]/).map(Number);
                        for (const i of crr) {
                            plant_rule[i] = brr;
                        }
                    }
                }
                else {
                    logger.warn('种植设置有误[' + pit + ']');
                    return;
                }
            }
            const fertilize_rule = parseStageFertilizeRules(player.rule.farm_fertilize || [], state.rep_fertilizer, '施肥');
            if (fertilize_rule == null) {
                return;
            }
            const preharvest_rule = parsePreharvestFertilizeRules(player.rule.farm_preharvest_fertilize || [], state.rep_fertilizer);
            if (preharvest_rule == null) {
                return;
            }
            const vip_fertilize_rule = parseStageFertilizeRules(player.rule.vip_fertilize || [], state.rep_fertilizer, 'VIP土地施肥');
            if (vip_fertilize_rule == null) {
                return;
            }
            const vip_preharvest_rule = parsePreharvestFertilizeRules(player.rule.vip_preharvest_fertilize || [], state.rep_fertilizer);
            if (vip_preharvest_rule == null) {
                return;
            }
            let farm_cache = {
                money_coupon_change: "",
                coupon_buy_fertilizer: "",
                use_glove: 0,
                fertilize_status: {},
                preharvest_fertilize_status: {},
                vip_fertilize_status: {},
                vip_preharvest_fertilize_status: {},
            };
            const cache_data = cache.get("farm_cache");
            if (cache_data != void (0)) {
                farm_cache = JSON.parse(cache_data);
            }
            if (!farm_cache.preharvest_fertilize_status) {
                farm_cache.preharvest_fertilize_status = {};
            }
            if (!farm_cache.vip_fertilize_status) {
                farm_cache.vip_fertilize_status = {};
            }
            if (!farm_cache.vip_preharvest_fertilize_status) {
                farm_cache.vip_preharvest_fertilize_status = {};
            }
            if (player.rule.farm_judge_score) {
                if ((await getjudgescore(1)).isok) {
                    if (state.judgeinfo.draw == 0 || (state.judgeinfo.draw > 0 && fmtdt(state.judgeinfo.draw).date < today)) {
                        await drawjudgescore(1);
                    }
                }
            }
            if (player.rule.farm_yingyangye_task || player.rule.farm_yingyangye_freebuy)
                await nutrients();
            if (player.rule.money_coupon_change != '') {
                const arr = player.rule.money_coupon_change.split(',').map(Number);
                if ((farm_cache.money_coupon_change == '' || farm_cache.money_coupon_change < today) && state.ncinfo.wealth.money >= arr[1]) {
                    const exchangecheck = await to_exchangecoupon(1, arr);
                    if (exchangecheck.isok) {
                        state.ncinfo.wealth.money -= arr[1];
                        state.ncinfo.wealth.coupon += arr[2];
                        farm_cache.money_coupon_change = today;
                        cache.set('farm_cache', JSON.stringify(farm_cache), 'now', 4070880000 - time.getTime());
                    }
                    else {
                        if (/已|兑|过/.test(exchangecheck.direction)) {
                            farm_cache.money_coupon_change = today;
                            cache.set('farm_cache', JSON.stringify(farm_cache), 'now', 4070880000 - time.getTime());
                        }
                    }
                }
            }
            const vip = dailyOnly ? state.ncinfo.wealth.vip ?? player.farm_vip_level : player.farm_vip_level;
            const expires = dailyOnly ? state.ncinfo.wealth.vip_lasttime ?? player.farm_vip_expired : player.farm_vip_expired;
            if (player.rule.vip_buy_fertilizer && vip >= 1 && expires > time.getTime()) {
                const fit = state.rep_fertilizer['1'];
                const need_total = 99999 - fit.amount;
                if (need_total > 0) {
                    const buy_count = Math.floor(need_total / 999);
                    for (let i = 1; i <= buy_count; i++) {
                        if ((await buy_fertilizer_vip(1, 1, 999)).isok) {
                            fit.amount += 999;
                        }
                        else {
                            break;
                        }
                    }
                    const buy_extra_num = need_total % 999;
                    if (buy_extra_num > 0) {
                        if ((await buy_fertilizer_vip(1, 1, buy_extra_num)).isok) {
                            fit.amount += buy_extra_num;
                        }
                    }
                }
            }
            if (player.rule.coupon_buy_fertilizer > 0) {
                const fit = state.rep_fertilizer['2'];
                if (fit.amount < player.rule.coupon_buy_fertilizer) {
                    if (farm_cache.coupon_buy_fertilizer == '' || farm_cache.coupon_buy_fertilizer < today) {
                        const getcheck = await get_coupon_shop(1);
                        if (getcheck.isok) {
                            let cit = getcheck.back.find(a => a.tName == '高速化肥礼包');
                            if (cit != void (0) && state.ncinfo.wealth.coupon >= cit.coupon_price) {
                                const buycheck = await buy_fertilizer_coupon(1, cit);
                                if (buycheck.isok) {
                                    state.ncinfo.wealth.coupon -= cit.coupon_price;
                                    fit.amount += 30;
                                    farm_cache.coupon_buy_fertilizer = today;
                                    cache.set('farm_cache', JSON.stringify(farm_cache), 'now', 4070880000 - time.getTime());
                                }
                                else {
                                    if (/上限|已/.test(buycheck.direction)) {
                                        farm_cache.coupon_buy_fertilizer = today;
                                        cache.set('farm_cache', JSON.stringify(farm_cache), 'now', 4070880000 - time.getTime());
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (player.rule.seed_lock) {
                const myinput = player.rule.seed_lock.replace(/[ .,;，；]+$/, '');
                if (/^#?\d+([ .,;，；]#?\d+)*$/.test(myinput)) {
                    const ids = processIds(myinput);
                    for (const item of state.rep_seed) {
                        if (item.isLock != 1 && ids.includes(item.cId)) {
                            if ((await tolockcrop(1, item, 1, 1)).isok) {
                                item.isLock = 1;
                            }
                        }
                    }
                }
                else {
                    logger.log('设置种子锁定有误[' + player.rule.seed_lock + ']');
                }
            }
            if (player.rule.fruit_lock) {
                const myinput = player.rule.fruit_lock.replace(/[ .,;，；]+$/, '');
                if (/^#?\d+([ .,;，；]#?\d+)*$/.test(myinput)) {
                    const ids = processIds(myinput);
                    for (const item of state.rep_crop) {
                        if (item.isLock != 1 && ids.includes(item.cId)) {
                            if ((await tolockcrop(1, item, 2, 1)).isok) {
                                item.isLock = 1;
                            }
                        }
                    }
                    for (const item of state.rep_couponcrop) {
                        if (item.isLock != 1 && ids.includes(item.cId)) {
                            if ((await tolockcrop(1, item, 2, 1)).isok) {
                                item.isLock = 1;
                            }
                        }
                    }
                }
                else {
                    logger.log('设置果实锁定有误[' + player.rule.seed_lock + ']');
                }
            }
            if (player.rule.fruit_sale) {
                const myinput = player.rule.fruit_sale.replace(/[ .,;，；]+$/, '');
                if (/^#?\d+([ .,;，；]#?\d+)*$/.test(myinput)) {
                    const ids = processIds(myinput);
                    for (const item of state.rep_crop) {
                        if (ids.includes(item.cId)) {
                            if (item.isLock == 1) {
                                if ((await tolockcrop(1, item, 2, 0)).isok) {
                                    item.isLock = 0;
                                }
                            }
                            if (item.isLock != 1) {
                                if (shiguang_seed_id.includes(item.cId)) {
                                    await tosaletimecrop(1, item);
                                }
                                else {
                                    await tosalecrop(1, item, 0);
                                }
                            }
                        }
                    }
                    for (const item of state.rep_couponcrop) {
                        if (ids.includes(item.cId)) {
                            if (item.isLock == 1) {
                                if ((await tolockcrop(1, item, 2, 0)).isok) {
                                    item.isLock = 0;
                                }
                            }
                            if (item.isLock != 1) {
                                await tosalecrop(1, item, 1);
                            }
                        }
                    }
                }
                else {
                    logger.log('设置果实售出有误[' + player.rule.seed_lock + ']');
                }
            }
            let needuseglove = false;
            if (!player.rule.harvest_refuse && player.rule.glove_use_plan.includes(week) && (player.rule.farm_use_bronzeglove || player.rule.farm_use_goldglove)) {
                let glove = null;
                for (const item of state.rep_tool) {
                    if (player.rule.farm_use_goldglove && item.id == 85 && item.num > 0) {
                        glove = item;
                    }
                    if (player.rule.farm_use_bronzeglove && item.id == 148 && item.num > 0) {
                        glove = item;
                    }
                }
                if (glove != null) {
                    needuseglove = true;
                    const jq_sl = { plant: 0, ripe: 0 };
                    for (const land of state.ncinfo.farmlandStatus) {
                        if (land.a > 0 && state.jieqi_seed_id.includes(land.a)) {
                            const step = idState(land);
                            if (step != 7) {
                                jq_sl.plant += 1;
                            }
                            if (step == 5) {
                                jq_sl.ripe += 1;
                            }
                        }
                    }
                    if (jq_sl.plant > 0 && jq_sl.plant == jq_sl.ripe && state.ncinfo.gold_glove_time_buff == 0) {
                        const usecheck = await to_useglove(1, glove.id);
                        if (usecheck.isok) {
                            glove.num -= 1;
                            state.ncinfo.gold_glove_time_buff = usecheck.back.stamp;
                            farm_cache.use_glove = time.getTime();
                            cache.set('farm_cache', JSON.stringify(farm_cache), 'now', 4070880000 - time.getTime());
                        }
                    }
                }
            }
            const nolight_plant = {};
            for (const land of state.ncinfo.farmlandStatus) {
                if (state.nolight_seed_id.includes(land.a)) {
                    nolight_plant[land.a] = '';
                }
            }
            if (player.rule.farm_exp_mode === 'last_land') {
                const last = state.ncinfo.farmlandStatus.at(-1);
                if (last && await train(last, state.ncinfo))
                    return 1;
            }
            // 读取延迟收获计划缓存
            let harvestDelayPlan = {};
            const hdpCache = cache.get("harvest_delay_plan");
            if (hdpCache != void (0)) {
                try {
                    harvestDelayPlan = JSON.parse(hdpCache);
                }
                catch (e) {
                    harvestDelayPlan = {};
                }
            }
            for (const land of state.ncinfo.farmlandStatus) {
                let isharvest = false;
                let isscarify = false;
                const step = idState(land);
                const land_index = land.landid + 1;
                // 清理已不可收获土地的延迟收获计划
                if (land_index in harvestDelayPlan && (land.a == 0 || step == 7)) {
                    delete harvestDelayPlan[land_index];
                    cache.set('harvest_delay_plan', JSON.stringify(harvestDelayPlan), 'now', 86400000);
                }
                const season = land.j + 1;
                const prefix = land_index + ":" + season + ":";
                const cachedPreharvest = farm_cache.preharvest_fertilize_status[land_index] || "";
                if (land.a == 0 || land.b == 7 || (cachedPreharvest && !cachedPreharvest.startsWith(prefix))) {
                    farm_cache.preharvest_fertilize_status[land_index] = "";
                }
                if (player.rule.keep_health && land.a > 0 && step < 5) {
                    if (land.g > 0) {
                        for (let i = 1; i <= land.g; i++) {
                            if (!(await to_clearpest(1, land)).isok) {
                                break;
                            }
                        }
                    }
                    if (land.f > 0) {
                        for (let i = 1; i <= land.f; i++) {
                            if (!(await to_clearweed(1, land)).isok) {
                                break;
                            }
                        }
                    }
                    if (land.h == 0) {
                        await to_watering(1, land);
                    }
                }
                if (!player.rule.harvest_refuse) {
                    if (land.a > 0 && (step == 5 || step == 6 || land.b == 6)) {
                        let canharvest = true;
                        if (state.jieqi_seed_id.includes(land.a) && needuseglove && state.ncinfo.gold_glove_time_buff == 0) {
                            canharvest = false;
                        }
                        // 非阻塞延迟收获：将计划写入缓存，不阻塞主循环
                        if (canharvest && player.rule.harvest_delay > 0
                            && !player.rule.farm_use_bronzeglove && !player.rule.farm_use_goldglove) {
                            const now = time.getTime();
                            const planTime = harvestDelayPlan[land_index];
                            if (planTime) {
                                if (now >= planTime) {
                                    // 计划时间到，执行收获
                                    logger.log('[农场] 延迟收获土地' + land_index + '，开始收获');
                                    delete harvestDelayPlan[land_index];
                                    cache.set('harvest_delay_plan', JSON.stringify(harvestDelayPlan), 'now', 86400000);
                                }
                                else {
                                    // 计划时间未到，跳过
                                    const remain = planTime - now;
                                    logger.log('[农场] 跳过土地' + land_index + '[延迟收获中，剩余' + remain + '秒]');
                                    sleep.push(remain);
                                    canharvest = false;
                                }
                            }
                            else {
                                // 首次遇到，创建延迟收获计划
                                harvestDelayPlan[land_index] = now + player.rule.harvest_delay;
                                cache.set('harvest_delay_plan', JSON.stringify(harvestDelayPlan), 'now', 86400000);
                                logger.log('[农场] 已安排土地' + land_index + '延迟收获，' + player.rule.harvest_delay + '秒后收获');
                                sleep.push(player.rule.harvest_delay);
                                canharvest = false;
                            }
                        }
                        if (canharvest) {
                            const outcheck = await get_output(1, land);
                            const harvestcheck = await to_harvest(1, land, outcheck);
                            if (harvestcheck.isok) {
                                land.j = harvestcheck.back.status.harvestTimes;
                                land.b = harvestcheck.back.status.cropStatus;
                                land.q = harvestcheck.back.status.plantTime;
                                const harvestNum = Number(cropData[land.a]?.harvestNum || 0);
                                if (harvestNum > 0 && land.j >= harvestNum) {
                                    isharvest = true;
                                }
                                sleep.push(0);
                            }
                            else {
                                if (/数据失败|没东西/.test(harvestcheck.direction)) {
                                    sleep.push(0);
                                }
                            }
                        }
                    }
                }
                if (!player.rule.scarify_refuse) {
                    if (isharvest || (land.a > 0 && (step == 7 || land.b == 7))) {
                        const scarifycheck = await to_scarify(1, land);
                        if (scarifycheck.isok) {
                            isscarify = true;
                            land.a = 0;
                            land.b = 0;
                            land.j = 0;
                            land.q = 0;
                            sleep.push(0);
                        }
                    }
                }
                if (player.rule.farm_exp_mode === 'after_scarify' && isscarify && await train(land, state.ncinfo))
                    return 1;
                if (isscarify || land.a == 0) {
                    let p_crop = null;
                    if (land_index in plant_rule) {
                        for (const pid of plant_rule[land_index]) {
                            if (/^#\d+$/.test(pid)) {
                                if (pid in seed_flag) {
                                    const cid_dic = {};
                                    for (const sid of seed_flag[pid]) {
                                        cid_dic[sid] = '';
                                    }
                                    for (const cit of state.rep_seed) {
                                        if (pid == '#8' && (cit.cId in nolight_plant)) {
                                            continue;
                                        }
                                        if ((cit.cId in cid_dic) && cit.amount > 0) {
                                            p_crop = cit;
                                            if (pid == '#8') {
                                                nolight_plant[cit.cId] = '';
                                            }
                                            break;
                                        }
                                    }
                                }
                            }
                            else {
                                const cit = state.rep_seed.find(a => a.cId == pid && a.amount > 0);
                                if (cit != void (0)) {
                                    p_crop = cit;
                                }
                            }
                            if (p_crop != null) {
                                break;
                            }
                        }
                    }
                    if (p_crop == null && player.rule.farm_buy_seed) {
                        const id_list = [];
                        if (land_index in plant_rule) {
                            for (const pid of plant_rule[land_index]) {
                                if (/^#\d+$/.test(pid)) {
                                    if ((pid in seed_flag) && /^#[345]$/.test(pid)) {
                                        const cid_dic = {};
                                        for (const sid of seed_flag[pid]) {
                                            cid_dic[sid] = { cId: sid, amount: 0 };
                                        }
                                        for (const cit of state.rep_crop) {
                                            if ((cit.cId in cid_dic) && cit.amount > 0) {
                                                cid_dic[cit.cId].amount = cit.amount;
                                            }
                                        }
                                        const crop_arr = [];
                                        for (const sid in cid_dic) {
                                            crop_arr.push(cid_dic[sid]);
                                        }
                                        crop_arr.sort((a, b) => a.amount - b.amount);
                                        for (const sit of crop_arr) {
                                            if (!id_list.includes(sit.cId)) {
                                                id_list.push(sit.cId);
                                            }
                                        }
                                    }
                                }
                                else {
                                    if (!id_list.includes(pid)) {
                                        id_list.push(pid);
                                    }
                                }
                            }
                        }
                        await ensureCropData(id_list);
                        for (const sid of id_list) {
                            if (shop_seed[0].includes(sid) && cropData[sid]?.lv != void (0) && state.ncinfo.wealth.nc_level >= cropData[sid].lv && state.ncinfo.wealth.money >= cropsParames[sid].price) {
                                const buycheck = await buy_seed_money(1, sid);
                                if (buycheck.isok) {
                                    const it = { cId: sid, amount: 0, type: 1 };
                                    const cit = state.rep_seed.find(a => a.cId == sid);
                                    if (cit != void (0)) {
                                        cit.amount += 1;
                                        p_crop = cit;
                                    }
                                    else {
                                        it.amount += 1;
                                        state.rep_seed.push(it);
                                        p_crop = state.rep_seed[state.rep_seed.length - 1];
                                    }
                                    state.ncinfo.wealth.money -= Math.abs(buycheck.back.total);
                                    break;
                                }
                            }
                            if (shop_seed[1].includes(sid) && cropData[sid]?.lv != void (0) && state.ncinfo.wealth.nc_level >= cropData[sid].lv && state.ncinfo.wealth.coupon >= cropsParames[sid].coupon_price) {
                                const buycheck = await buy_seed_coupon(1, sid);
                                if (buycheck.isok) {
                                    const it = { cId: sid, amount: 0, type: 1 };
                                    const cit = state.rep_seed.find(a => a.cId == sid);
                                    if (cit != void (0)) {
                                        cit.amount += 1;
                                        p_crop = cit;
                                    }
                                    else {
                                        it.amount += 1;
                                        state.rep_seed.push(it);
                                        p_crop = state.rep_seed[state.rep_seed.length - 1];
                                    }
                                    state.ncinfo.wealth.coupon -= Math.abs(buycheck.back.coupon);
                                    break;
                                }
                            }
                        }
                    }
                    if (p_crop != null) {
                        const plantcheck = await to_plant(1, land, p_crop.cId);
                        if (plantcheck.isok) {
                            p_crop.amount -= 1;
                            land.a = p_crop.cId;
                            land.b = 1;
                            land.j = 0;
                            land.q = plantcheck.back.planttime;
                            sleep.push(0);
                        }
                    }
                }
                let stageRuleHit = false;
                if (player.rule.farm_fertilize.length > 0) {
                    const rt = remainTime(land);
                    const stageAction = getStageFertilizeAction({
                        ruleMap: fertilize_rule,
                        landIndex: land_index,
                        land,
                        step,
                        remain: rt.remain || 0,
                        repFertilizer: state.rep_fertilizer,
                        farmCache: farm_cache,
                    });
                    stageRuleHit = stageAction.matched;
                    if (stageAction.action) {
                        const fertilizecheck = await to_fertilize(1, land, stageAction.action.fertilizerId);
                        if (fertilizecheck.isok) {
                            land.q = fertilizecheck.back.status.plantTime;
                            state.rep_fertilizer[stageAction.action.fertilizerId].amount -= 1;
                            farm_cache.fertilize_status[land_index] = stageAction.action.cacheKey;
                            sleep.push(0);
                        }
                        else {
                            if (/施过肥/.test(fertilizecheck.direction)) {
                                farm_cache.fertilize_status[land_index] = stageAction.action.cacheKey;
                            }
                        }
                    }
                    else if (!stageAction.matched) {
                        farm_cache.fertilize_status[land_index] = '';
                    }
                    cache.set('farm_cache', JSON.stringify(farm_cache), 'now', 4070880000 - time.getTime());
                }
                if (!stageRuleHit && (player.rule.farm_preharvest_fertilize || []).length > 0) {
                    const rt = remainTime(land);
                    const action = getPreharvestFertilizeAction({
                        ruleMap: preharvest_rule,
                        landIndex: land_index,
                        land,
                        step,
                        remain: rt.remain || 0,
                        repFertilizer: state.rep_fertilizer,
                        farmCache: farm_cache,
                    });
                    if (action) {
                        const fertilizecheck = await to_fertilize(1, land, action.fertilizerId);
                        if (fertilizecheck.isok) {
                            land.q = fertilizecheck.back.status.plantTime;
                            state.rep_fertilizer[action.fertilizerId].amount -= 1;
                            farm_cache.preharvest_fertilize_status[land_index] = action.cacheKey;
                            sleep.push(0);
                        }
                        else if (/施过肥/.test(fertilizecheck.direction)) {
                            farm_cache.preharvest_fertilize_status[land_index] = action.cacheKey;
                        }
                        cache.set('farm_cache', JSON.stringify(farm_cache), 'now', 4070880000 - time.getTime());
                    }
                }
                if (land.a > 0) {
                    const rt = remainTime(land);
                    if (rt.remain > 0) {
                        sleep.push(rt.remain);
                    }
                }
            }
            const land_type_count = { '0': 0, '1': 0, '2': 0, '4': 0, '8': 0, '16': 0, '32': 0 };
            for (const item of state.ncinfo.farmlandStatus) {
                land_type_count[item.bitmap2] += 1;
            }
            const farm_vtool = {
                gold_glove: { id: 85, name: '黄金手套', num: 0 },
                bronze_glove: { id: 148, name: '青铜手套', num: 0 },
                red_ye: { id: 274, name: '红营养液', num: 0 },
                yellow_ye: { id: 275, name: '黄营养液', num: 0 },
                white_ye: { id: 276, name: '白营养液', num: 0 },
                red_jing: { id: 1575, name: '深海红晶石', num: 0 },
                blue_jing: { id: 1576, name: '深海蓝晶石', num: 0 },
                green_jing: { id: 1577, name: '深海绿晶石', num: 0 },
                yellow_jing: { id: 1578, name: '深海黄晶石', num: 0 },
                three_color: { id: 2173, name: '三色精华', num: 0 },
                seven_color: { id: 2174, name: '七彩精华', num: 0 },
            };
            for (const key in farm_vtool) {
                const vit = state.rep_tool.find(a => a.id == farm_vtool[key].id);
                if (vit != void (0)) {
                    farm_vtool[key].num = vit.num;
                }
            }
            if (player.rule.reclaim_upgrade_land.includes(99)) {
                while (1) {
                    const reclaimcheck = await getreclaimPay(2);
                    if (reclaimcheck.isok) {
                        let canreclaim = false;
                        if (state.ncinfo.wealth.money >= reclaimcheck.back.money) {
                            if (reclaimcheck.back.placeid < 24) {
                                if (state.ncinfo.wealth.nc_level >= reclaimcheck.back.level) {
                                    canreclaim = true;
                                }
                            }
                            else {
                                if (reclaimcheck.back.level - state.ncinfo.user.newexp <= 0) {
                                    canreclaim = true;
                                }
                            }
                        }
                        if (canreclaim) {
                            if ((await toreclaimPay(2, reclaimcheck.back.placeid)).isok) {
                                sleep.push(0);
                                state.ncinfo.wealth.money -= reclaimcheck.back.money;
                                land_type_count['0'] += 1;
                            }
                            else {
                                break;
                            }
                        }
                        else {
                            break;
                        }
                    }
                    else {
                        break;
                    }
                }
            }
            if (player.rule.reclaim_upgrade_land.includes(1) && state.ncinfo.farmlandStatus.length >= 18) {
                while (1) {
                    if (land_type_count['0'] == 0) {
                        break;
                    }
                    let upgradecheck = await get_red_upgrade(2);
                    if (upgradecheck.isok) {
                        if (state.ncinfo.wealth.nc_level >= upgradecheck.back.level && state.ncinfo.wealth.money >= upgradecheck.back.money) {
                            if ((await to_upgrade_red(2, upgradecheck.back.place, upgradecheck.back.money)).isok) {
                                sleep.push(0);
                                state.ncinfo.wealth.money -= upgradecheck.back.money;
                                land_type_count['0'] -= 1;
                                land_type_count['1'] += 1;
                            }
                            else {
                                break;
                            }
                        }
                        else {
                            break;
                        }
                    }
                    else {
                        break;
                    }
                }
            }
            if (player.rule.reclaim_upgrade_land.includes(2)) {
                while (1) {
                    if (land_type_count['1'] == 0) {
                        break;
                    }
                    let upgradecheck = await get_black_upgrade(2);
                    if (upgradecheck.isok) {
                        if (state.ncinfo.wealth.nc_level >= upgradecheck.back.level && state.ncinfo.wealth.money >= upgradecheck.back.money) {
                            if ((await to_upgrade_black(2, upgradecheck.back.place, upgradecheck.back.money)).isok) {
                                sleep.push(0);
                                state.ncinfo.wealth.money -= upgradecheck.back.money;
                                land_type_count['1'] -= 1;
                                land_type_count['2'] += 1;
                            }
                            else {
                                break;
                            }
                        }
                        else {
                            break;
                        }
                    }
                    else {
                        break;
                    }
                }
            }
            if (player.rule.reclaim_upgrade_land.includes(4)) {
                while (1) {
                    if (land_type_count['2'] == 0) {
                        break;
                    }
                    let upgradecheck = await get_gold_upgrade(2);
                    if (upgradecheck.isok) {
                        if (state.ncinfo.wealth.nc_level >= upgradecheck.back.level && state.ncinfo.wealth.money >= upgradecheck.back.money) {
                            if ((await to_upgrade_gold(2, upgradecheck.back.place, upgradecheck.back.money)).isok) {
                                sleep.push(0);
                                state.ncinfo.wealth.money -= upgradecheck.back.money;
                                land_type_count['2'] -= 1;
                                land_type_count['4'] += 1;
                            }
                            else {
                                break;
                            }
                        }
                        else {
                            break;
                        }
                    }
                    else {
                        break;
                    }
                }
            }
            if (player.rule.reclaim_upgrade_land.includes(8)) {
                while (1) {
                    if (land_type_count['4'] == 0) {
                        break;
                    }
                    let upgradecheck = await get_purplejing_upgrade(2);
                    if (upgradecheck.isok) {
                        if (state.ncinfo.wealth.coupon >= upgradecheck.back.coupon) {
                            if ((await to_upgrade_purplejing(2, upgradecheck.back.place, upgradecheck.back.coupon)).isok) {
                                sleep.push(0);
                                state.ncinfo.wealth.coupon -= upgradecheck.back.coupon;
                                land_type_count['4'] -= 1;
                                land_type_count['8'] += 1;
                            }
                            else {
                                break;
                            }
                        }
                        else {
                            break;
                        }
                    }
                    else {
                        break;
                    }
                }
            }
            if (player.rule.reclaim_upgrade_land.includes(16)) {
                while (1) {
                    if (land_type_count['8'] == 0) {
                        break;
                    }
                    let upgradecheck = await get_bluejing_upgrade(2);
                    if (upgradecheck.isok) {
                        if (state.ncinfo.wealth.coupon >= upgradecheck.back.coupon &&
                            farm_vtool.red_ye.num >= upgradecheck.back.red &&
                            farm_vtool.yellow_ye.num >= upgradecheck.back.huang &&
                            farm_vtool.white_ye.num >= upgradecheck.back.bai) {
                            if ((await to_upgrade_bluejing(2, upgradecheck.back.place, upgradecheck.back.coupon)).isok) {
                                sleep.push(0);
                                state.ncinfo.wealth.coupon -= upgradecheck.back.coupon;
                                farm_vtool.red_ye.num -= upgradecheck.back.red;
                                farm_vtool.yellow_ye.num -= upgradecheck.back.huang;
                                farm_vtool.white_ye.num -= upgradecheck.back.bai;
                                land_type_count['8'] -= 1;
                                land_type_count['16'] += 1;
                            }
                            else {
                                break;
                            }
                        }
                        else {
                            break;
                        }
                    }
                    else {
                        break;
                    }
                }
            }
            if (player.rule.reclaim_upgrade_land.includes(32)) {
                while (1) {
                    if (land_type_count['16'] == 0) {
                        break;
                    }
                    let upgradecheck = await get_blackjing_upgrade(2);
                    if (upgradecheck.isok) {
                        if ((!dailyOnly || state.ncinfo.wealth.coupon >= upgradecheck.back.coupon) &&
                            farm_vtool.three_color.num >= upgradecheck.back.sanse &&
                            farm_vtool.seven_color.num >= upgradecheck.back.qicai &&
                            farm_vtool.red_jing.num >= upgradecheck.back.red &&
                            farm_vtool.blue_jing.num >= upgradecheck.back.lan &&
                            farm_vtool.green_jing.num >= upgradecheck.back.lv &&
                            farm_vtool.yellow_jing.num >= upgradecheck.back.huang) {
                            if ((await to_upgrade_blackjing(2, upgradecheck.back.place, upgradecheck.back.coupon)).isok) {
                                sleep.push(0);
                                if (dailyOnly)
                                    state.ncinfo.wealth.coupon -= upgradecheck.back.coupon;
                                farm_vtool.three_color.num -= upgradecheck.back.sanse;
                                farm_vtool.seven_color.num -= upgradecheck.back.qicai;
                                farm_vtool.red_jing.num -= upgradecheck.back.red;
                                farm_vtool.blue_jing.num -= upgradecheck.back.lan;
                                farm_vtool.green_jing.num -= upgradecheck.back.lv;
                                farm_vtool.yellow_jing.num -= upgradecheck.back.huang;
                                land_type_count['16'] -= 1;
                                land_type_count['32'] += 1;
                            }
                            else {
                                break;
                            }
                        }
                        else {
                            break;
                        }
                    }
                    else {
                        break;
                    }
                }
            }
            const scheduleAt = dailyOnly ? now : time.getTime();
            const untilNextHour = 3660 - (Math.floor(scheduleAt) % 3600);
            return Math.max(1, Math.min(untilNextHour, ...sleep));
        }
        throw new Error('农场初始化失败，15 分钟后重试');
    }
    function remainTime(land) {
        if (land.a == 0)
            return { remain: 0, text: '', progress: 1 };
        const crop = cropData[land.a];
        if (!crop)
            return {};
        const cropGrow = crop.cropGrow || '';
        const nextText = crop.nextText || '';
        if (!cropGrow || !nextText)
            return {};
        const stages = cropGrow.split(',').map(Number);
        const texts = nextText.split(',');
        const totalTime = Number(stages[stages.length - 2]);
        const elapsed = time.getTime() - land.q;
        let progress = elapsed / totalTime;
        if (progress > 1)
            progress = 1;
        for (let i = 0; i < stages.length; i++) {
            let stageTime = stages[i];
            const isRed = crop.isRed || 0;
            if (land.bitmap2 == 2 && isRed < 2 || land.bitmap2 == 4 && isRed < 3 ||
                land.bitmap2 == 8 && isRed < 4 || land.bitmap2 == 16 && isRed < 5 ||
                land.bitmap2 == 32 && isRed < 6) {
                let factor = 0.8;
                if (land.bitmap2 == 8)
                    factor = 0.75;
                else if (land.bitmap2 == 16 || land.bitmap2 == 32)
                    factor = 0.72;
                stageTime = Math.floor(stageTime * factor);
                if (i >= stages.length - 2) {
                    const mod = stageTime % 600;
                    if (stageTime > mod)
                        stageTime -= mod;
                }
            }
            if (elapsed < stageTime) {
                let remain = stageTime - elapsed;
                if (i == stages.length - 1)
                    remain = 0;
                return { remain, text: texts[i + 1] || '', progress };
            }
        }
        return { remain: 0, text: '', progress: 1 };
    }
    function numberRule(input) {
        if (input.includes('-')) {
            const [start, end] = input.split('-').map(Number).sort((a, b) => a - b);
            return value => value >= start && value <= end;
        }
        const numbers = new Set(input.split(/[ ,.;，；]/).map(Number).filter(n => n > 0));
        return numbers.size ? value => numbers.has(value) : null;
    }
    function buildPreharvestFertilizeCacheKey(landIndex, season, raw) {
        return landIndex + ':' + season + ':' + raw;
    }
    function parsePreharvestFertilizeRules(ruleList, repFertilizer) {
        const ruleMap = [];
        for (const raw of ruleList || []) {
            if (!/^(\d+([ ,.;，；]\d+)*|\d+-\d+)[:：](\d+([ ,.;，；]\d+)*|\d+-\d+)[:：=]\d+$/.test(raw)) {
                logger.warn('收获前施肥设置有误[' + raw + ']');
                return null;
            }
            const arr = raw.split(/[:：=]/);
            const lands = numberRule(arr[0]);
            const seasons = numberRule(arr[1]);
            const fertilizerId = Number(arr[2]);
            const effectSeconds = PREHARVEST_FERTILIZER_SECONDS[fertilizerId] || 0;
            if (!(fertilizerId in repFertilizer) || !seasons || effectSeconds <= 0) {
                logger.warn('收获前施肥设置有误[' + raw + ']');
                return null;
            }
            if (lands)
                ruleMap.push({ raw, lands, seasons, fertilizerId, effectSeconds });
        }
        return ruleMap;
    }
    function parseStageFertilizeRules(ruleList, repFertilizer, label = '施肥') {
        const ruleMap = [];
        for (const raw of ruleList || []) {
            if (!/^(\d+([ ,.;，；]\d+)*|\d+-\d+)[:：](\d+([ ,.;，；]\d+)*|\d+-\d+)[:：](\d+([ ,.;，；]\d+)*|\d+-\d+)[:：=]\d+$/.test(raw)) {
                logger.warn(label + '设置有误[' + raw + ']');
                return null;
            }
            const arr = raw.split(/[:：=]/);
            const lands = numberRule(arr[0]);
            const seasons = numberRule(arr[1]);
            const stages = numberRule(arr[2]);
            const fertilizerId = Number(arr[3]);
            if (!(fertilizerId in repFertilizer) || !lands || !seasons || !stages) {
                logger.warn(label + '设置有误[' + raw + ']');
                return null;
            }
            ruleMap.push({ lands, seasons, stages, fertilizerId });
        }
        return ruleMap;
    }
    function getPreharvestFertilizeAction({ ruleMap, landIndex, land, step, remain, repFertilizer, farmCache }) {
        if (land.a == 0 || step >= 5 || remain <= 0)
            return null;
        const season = land.j + 1;
        const preharvestStatus = farmCache?.preharvest_fertilize_status || {};
        for (const rule of ruleMap) {
            if (!rule.lands(landIndex) || !rule.seasons(season))
                continue;
            if (remain > rule.effectSeconds)
                continue;
            if ((repFertilizer[rule.fertilizerId]?.amount || 0) <= 0)
                continue;
            const cacheKey = buildPreharvestFertilizeCacheKey(landIndex, season, rule.raw);
            if (preharvestStatus[landIndex] === cacheKey)
                continue;
            return { fertilizerId: rule.fertilizerId, cacheKey };
        }
        return null;
    }
    function buildStageFertilizeCacheKey(landIndex, land, step) {
        return landIndex + ':' + (step < 7 ? land.j + 1 : land.j) + ':' + (step < 7 ? step + 1 : step);
    }
    function isFinalStageFertilizeStep(step) {
        return step + 1 === 5;
    }
    function getStageFertilizeAction({ ruleMap, landIndex, land, step, remain, repFertilizer, farmCache }) {
        const cacheKey = buildStageFertilizeCacheKey(landIndex, land, step);
        const [, season, stage] = cacheKey.split(':').map(Number);
        const rule = ruleMap.findLast(r => r.lands(landIndex) && r.seasons(season) && r.stages(stage));
        if (!rule)
            return { matched: false, action: null };
        const fertilizerId = rule.fertilizerId;
        const fertilizerAmount = repFertilizer[fertilizerId]?.amount || 0;
        const fertilizeStatus = farmCache?.fertilize_status || {};
        if (land.a <= 0 || fertilizerAmount <= 0 || fertilizeStatus[landIndex] === cacheKey) {
            return { matched: true, action: null };
        }
        if (isFinalStageFertilizeStep(step)) {
            const effectSeconds = PREHARVEST_FERTILIZER_SECONDS[fertilizerId] || 0;
            if (remain <= 0 || effectSeconds <= 0 || remain > effectSeconds) {
                return { matched: true, action: null };
            }
        }
        return { matched: true, action: { fertilizerId, cacheKey } };
    }
    function extractAdvancedSeedIds(act) {
        const ids = [];
        for (const item of act?.advanceSeedList || []) {
            const id = Number(item?.id);
            if (id > 0 && !ids.includes(id))
                ids.push(id);
        }
        return ids;
    }
    function updateAdvancedSeedFlag(act) {
        seed_flag['#6'] = extractAdvancedSeedIds(act);
        return seed_flag['#6'];
    }
    function buildNoLightSeedIds(repSeed, advancedSeedIds = seed_flag['#6']) {
        const excludedIds = [
            ...shiguang_seed_id,
            ...state.jieqi_seed_id,
            ...(advancedSeedIds || []),
        ];
        const ids = [];
        for (const item of repSeed || []) {
            if (item.amount > 0 && item.harvestNumber == 0 && !excludedIds.includes(item.cId)) {
                ids.push(item.cId);
            }
        }
        return ids;
    }
    async function getzuan(sec) {
        state.zuaninfo = {};
        const act = await actpost(sec, '获取农场晶钻星钻信息', '{!nc}cgi_farm_qzuan_query', { act: 'all' });
        if (act?.ecode == 0) {
            state.zuaninfo = slimZuanInfo(act);
            logger.log('获取成功');
            return { isok: true };
        }
        const direction = act?.direction || '获取失败';
        logger.error(direction);
        return { isok: false, direction };
    }
    async function getAdvancedSeeds(sec) {
        const act = await actpost(sec, '获取本期高级种子信息', '{!nc}cgi_farm_seedhb', { act: 17 });
        if (act?.ecode == 0) {
            const ids = updateAdvancedSeedFlag(act);
            await ensureCropData(ids);
            logger.log('获取成功');
            return { isok: true };
        }
        seed_flag['#6'] = [];
        const direction = act?.direction || '获取失败';
        logger.warn('获取本期高级种子信息失败[' + direction + ']');
        return { isok: false, direction };
    }
    async function getjieqi(sec) {
        state.jieqiinfo = {};
        const act = await actpost(sec, '获取节气系统信息', '{!nc}cgi_farm_seedhb', { act: 9 });
        if (act?.ecode == 0) {
            state.jieqiinfo = slimJieqiInfo(act);
            logger.log('获取成功');
            if (!dailyOnly && act.l_seed_ex == 0) {
                await claimDailySeed(() => getjieqiseed(1));
            }
            return { isok: true };
        }
        const direction = act?.direction || '获取失败';
        logger.error(direction);
        return { isok: false, direction };
    }
    async function getjieqiseed(sec) {
        const act = await actpost(sec, '领取每日节气种子', '{!nc}cgi_farm_seedhb', { act: 10 });
        if (act?.ecode == 0) {
            await ensureCropData((act.pkg || []).map(item => item.id));
            const pkg = [];
            for (const item of act.pkg || []) {
                pkg.push(cropData[item.id]?.name + 'x' + item.num);
            }
            logger.log('领取成功[' + pkg.join(',') + ']');
            return { isok: true };
        }
        const direction = act?.direction || '领取失败';
        logger.error(direction);
        return { isok: false, direction };
    }
    async function get_rep_seed(sec) {
        state.rep_seed = [];
        state.rep_fertilizer = {
            1: { name: '普通化肥1h', amount: 0 },
            2: { name: '高速化肥2.5h', amount: 0 },
            3: { name: '极速化肥5.5h', amount: 0 },
            7: { name: '飞速化肥8h', amount: 0 },
            30: { name: '普通有机化肥1h', amount: 0 },
            31: { name: '高速有机化肥2.5h', amount: 0 },
            32: { name: '极速有机化肥5.5h', amount: 0 },
            33: { name: '飞速有机化肥8h', amount: 0 },
            36: { name: '高速点券化肥2.5h', amount: 0 },
            37: { name: '极速点券化肥5.5h', amount: 0 },
            38: { name: '飞速点券化肥8h', amount: 0 },
        };
        const act = await actpost(sec, '获取农场背包种子和化肥信息', '{!ncf}cgi_farm_getuserseed', { mod: 'repertory', act: 'getUserSeed' });
        if (Array.isArray(act)) {
            for (const item of act) {
                if ('cId' in item) {
                    state.rep_seed.push(slimSeedItem(item));
                }
                if (('tId' in item) && item.type == 3 && (item.tId in state.rep_fertilizer)) {
                    state.rep_fertilizer[item.tId].amount = item.amount;
                }
            }
            logger.log('获取成功');
            return { isok: true };
        }
        const direction = act?.direction || '获取失败';
        logger.error(direction);
        return { isok: false, direction };
    }
    async function get_rep_crop(sec) {
        state.rep_crop = [];
        const act = await actpost(sec, '获取农场仓库果实信息', '{!nc}cgi_farm_getusercrop', { f: 1 });
        if ('crop' in act) {
            state.rep_crop = (act.crop || []).map(slimCropItem);
            logger.log('获取成功');
            return { isok: true };
        }
        const direction = act?.direction || '获取失败';
        logger.error(direction);
        return { isok: false, direction };
    }
    async function get_rep_couponcrop(sec) {
        state.rep_couponcrop = [];
        const act = await actpost(sec, '获取农场仓库点券果实信息', '{!nc}cgi_farm_getusercrop', { f: 1, buyway: 1 });
        if ('crop' in act) {
            state.rep_couponcrop = (act.crop || []).map(slimCropItem);
            logger.log('获取成功');
            return { isok: true };
        }
        const direction = act?.direction || '获取失败';
        logger.error(direction);
        return { isok: false, direction };
    }
    async function get_rep_tool(sec) {
        state.rep_tool = [];
        const act = await actpost(sec, '获取农场背包道具信息', '{!nc}cgi_farm_get_virtualtools', {});
        if ('virtualtool' in act) {
            state.rep_tool = (act.virtualtool || []).map(slimToolItem);
            logger.log('获取成功');
            return { isok: true };
        }
        const direction = act?.direction || '获取失败';
        logger.error(direction);
        return { isok: false, direction };
    }
    async function getNC(sec) {
        state.ncinfo = {};
        const act = await actpost(sec, '获取农场信息', '{!nc}cgi_farm_index', { mod: 'user', act: 'run', v_client: 1 });
        if (('user' in act) && ('uinLogin' in act.user) && act.user.uinLogin == player.uin) {
            state.ncinfo = slimFarmIndex(act);
            state.ncinfo.wealth = {
                money: act.user.money,
                jingzuan: (player.platform == 14 ? state.zuaninfo.and_jz : state.zuaninfo.ios_jz) || 0,
                xingzuan: (player.platform == 14 ? state.zuaninfo.and_xz : state.zuaninfo.ios_xz) || 0,
                coupon: act.user.coupon,
                nc_level: expToGrade(act.user.exp),
                exp_bar: expToBar(act.user.exp),
                vip: act.user.vip,
                vip_s: act.user.vip_s,
                vip_lasttime: act.user.last_t,
                yellowlevel: act.user.yellowlevel,
                yellowstatus: act.user.yellowstatus,
            };
            const vt148 = state.rep_tool.find(a => a.id == 148);
            const vt85 = state.rep_tool.find(a => a.id == 85);
            logger.log('获取成功[等级=' + state.ncinfo.wealth.nc_level + '(' + state.ncinfo.wealth.exp_bar +
                '),金币=' + state.ncinfo.wealth.money + ',点券=' + state.ncinfo.wealth.coupon +
                ',晶钻=[安卓/PC:' + state.zuaninfo.and_jz + ',苹果:' + state.zuaninfo.ios_jz +
                '],星钻=[安卓/PC:' + state.zuaninfo.and_xz + ',苹果:' + state.zuaninfo.ios_xz +
                '],手套=[青铜:' + (vt148?.num || 0) + ',黄金:' + (vt85?.num || 0) + ']]');
            return { isok: true };
        }
        const direction = act?.direction || '获取失败';
        logger.error(direction);
        return { isok: false, direction };
    }
    async function getjudgescore(sec) {
        state.judgeinfo = {};
        const act = await actpost(sec, '获取农场评级信息', '{!nc}cgi_farm_judge_score_index', {});
        if (act?.ecode == 0) {
            state.judgeinfo = slimJudgeInfo(act);
            logger.log('获取成功');
            return { isok: true };
        }
        const direction = act?.direction || '获取失败';
        logger.error(direction);
        return { isok: false, direction };
    }
    async function drawjudgescore(sec) {
        const act = await actpost(sec, '领取农场评级奖励', '{!nc}cgi_farm_judge_score_draw', {});
        if (act?.ecode == 0) {
            logger.log('领取成功');
            return { isok: true };
        }
        const direction = act?.direction || '领取失败';
        logger.error(direction);
        return { isok: false, direction };
    }
    async function to_exchangecoupon(sec, eit) {
        const act = await actpost(sec, getBigNum(eit[1]) + '金币兑换' + eit[2] + '点券', '{!nc}cgi_farm_money_coupon_change', { chgid: eit[0] });
        if (act?.ecode == 0) {
            logger.log('兑换成功[金币-' + act?.cost_money + ',点券+' + act?.add_coupon + ']');
            return { isok: true };
        }
        const direction = act?.direction || '兑换失败';
        logger.error('兑换失败[' + direction + ']');
        return { isok: false, direction };
    }
    async function to_useglove(sec, tid) {
        const act = await actpost(sec, '使用一次' + (tid == 85 ? '金' : '青铜') + '手套', '{!nc}cgi_farm_virtualtool_exchange', { id: tid });
        if (act?.ecode == 0) {
            logger.log('使用成功');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '使用失败';
        logger.error('使用失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function buy_seed_money(sec, cid) {
        await ensureCropData([cid]);
        const act = await actpost(sec, '购买种子-' + cropData[cid]?.name + 'x1', '{!ncf}cgi_farm_buyseed', { mod: 'repertory', act: 'buySeed', cId: cid, number: 1 });
        if (act?.ecode == 0) {
            logger.log('购买成功[金币-' + Math.abs(act.total) + ']');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '购买失败';
        logger.error('购买失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function buy_seed_coupon(sec, cid) {
        await ensureCropData([cid]);
        const act = await actpost(sec, '购买种子-' + cropData[cid]?.name + 'x1', '{!ncf}cgi_farm_buy_tools', { type: 1, tId: cid, number: 1 });
        if (act?.ecode == 0) {
            logger.log('购买成功[点券-' + Math.abs(act.coupon) + ']');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '购买失败';
        logger.error('购买失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function to_clearpest(sec, land) {
        const act = await actpost(sec, '给土地' + (land.landid + 1) + '除虫', '{!nc}cgi_farm_opt', { mod: 'farmlandstatus', act: 'spraying', place: land.landid, ownerId: player.uid, v_client: 1 });
        if (act?.code == 1 || ('exp' in act)) {
            logger.log('除虫成功[经验+' + act?.exp + ']');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '除虫失败';
        logger.error('除虫失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function to_clearweed(sec, land) {
        const act = await actpost(sec, '给土地' + (land.landid + 1) + '除草', '{!nc}cgi_farm_opt', { mod: 'farmlandstatus', act: 'clearWeed', place: land.landid, ownerId: player.uid, v_client: 1 });
        if (act?.code == 1 || ('exp' in act)) {
            logger.log('除草成功[经验+' + act?.exp + ']');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '除草失败';
        logger.error('除草失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function to_watering(sec, land) {
        const act = await actpost(sec, '给土地' + (land.landid + 1) + '浇水', '{!nc}cgi_farm_opt', { mod: 'farmlandstatus', act: 'water', place: land.landid, ownerId: player.uid, v_client: 1 });
        if (act?.code == 1 || ('exp' in act)) {
            logger.log('浇水成功[经验+' + act?.exp + ']');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '浇水失败';
        logger.error('浇水失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function get_output(sec, land) {
        const act = await actpost(sec, '查看土地' + (land.landid + 1) + '产出', '{!nc}cgi_farm_plant', { mod: 'farmlandstatus', act: 'getOutput', place: land.landid, ownerId: player.uid, v_client: 1 });
        if ('status' in act) {
            return { isok: true, back: act };
        }
        const direction = act?.direction || '查看失败';
        logger.error('查看失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function to_harvest(sec, land, outcheck) {
        const act = await actpost(sec, '收获土地' + (land.landid + 1), '{!nc}cgi_farm_plant', { mod: 'farmlandstatus', act: 'harvest', place: land.landid, ownerId: player.uid, v_client: 1 });
        if (act?.code == 1 || ('status' in act)) {
            const jieqibuff = act.term24SkillData;
            const add_tip = [];
            if (jieqibuff?.addExp == 0 || !jieqibuff) {
                add_tip.push('经验+' + (act?.exp || 0));
            }
            else {
                add_tip.push('经验+' + (act?.exp || 0) + '(+' + jieqibuff.addExp + ')');
            }
            if (jieqibuff?.addCropNum == 0 || !jieqibuff) {
                add_tip.push(cropData[land.a]?.name + '=[产:' + (outcheck?.back?.status?.output || 0) + ',收:' + (act?.harvest || 0) + ']');
            }
            else {
                add_tip.push(cropData[land.a]?.name + '=[产:' + (outcheck?.back?.status?.output || 0) + ',收:' + (act?.harvest || 0) + '(+' + jieqibuff.addCropNum + ')]');
            }
            logger.log('收获成功[' + add_tip.join(',') + ']');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '收获失败';
        logger.error('收获失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function to_fertilize(sec, land, fid) {
        const act = await actpost(sec, '施肥土地' + (land.landid + 1) + '-' + state.rep_fertilizer[fid]?.name + ' => ' + cropData[land.a]?.name, '{!nc}cgi_farm_plant', { mod: 'farmlandstatus', act: 'fertilize', place: land.landid, tId: fid, ownerId: player.uid, v_client: 1 });
        if (act?.code == 1 || ('status' in act)) {
            logger.log('施肥成功');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '施肥失败';
        logger.error('施肥失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function to_scarify(sec, land) {
        const act = await actpost(sec, '铲除土地' + (land.landid + 1), '{!nc}cgi_farm_plant', { mod: 'farmlandstatus', act: 'scarify', place: land.landid, ownerId: player.uid, v_client: 1 });
        if (act?.code == 1 || ('term24SkillData' in act)) {
            const jieqibuff = act.term24SkillData;
            await ensureCropData([jieqibuff?.addSeedId, act.randsend?.id]);
            const add_tip = ['经验+' + (act?.exp || 0)];
            if (jieqibuff?.addJieqidian > 0) {
                add_tip.push('节气点+' + jieqibuff.addJieqidian);
            }
            if (jieqibuff?.addSeedId > 0 && jieqibuff?.addSeedNum > 0) {
                add_tip.push('种子+' + cropData[jieqibuff.addSeedId]?.name + 'x' + jieqibuff.addSeedNum);
            }
            if ('randsend' in act) {
                add_tip.push('种子+' + cropData[act.randsend?.id]?.name + 'x' + act.randsend?.num);
            }
            logger.log('铲除成功[' + add_tip.join(',') + ']');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '铲除失败';
        logger.error('铲除失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function to_plant(sec, land, cid) {
        await ensureCropData([cid]);
        const act = await actpost(sec, '播种土地' + (land.landid + 1) + '-' + cropData[cid]?.name, '{!nc}cgi_farm_plant', { mod: 'farmlandstatus', act: 'planting', place: land.landid, cId: cid, ownerId: player.uid, v_client: 1 });
        if (act?.code == 1 || ('planttime' in act)) {
            logger.log('播种成功[经验+' + (act?.exp || 0) + ']');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '播种失败';
        logger.error('播种失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function tolockcrop(sec, it, type, way) {
        const acttip = way == 1 ? '锁定' : '解锁';
        const croptype = type == 1 ? '种子' : '果实';
        const actdata = type == 1 ? { crop: it.cId + ':' + way, locktype: 1 } : { crop: it.cId + ':' + way };
        const act = await actpost(sec, acttip + croptype + '-' + cropData[it.cId]?.name + '(' + it.cId + ')x' + it.amount, '{!ncf}cgi_farm_set_lock', actdata);
        if (act?.ecode == 0) {
            logger.log(acttip + '成功');
            return { isok: true };
        }
        const direction = act?.direction || acttip + '失败';
        logger.error(acttip + '失败[' + direction + ']');
        return { isok: false, direction };
    }
    async function tosalecrop(sec, it, way) {
        const actdata = way == 0 ? { mod: 'repertory', act: 'sale', cId: it.cId, number: it.amount, onlineTime: 0, hw: 1 } : { mod: 'repertory', act: 'sale', cId: it.cId, number: it.amount, buyway: 1, onlineTime: 0, hw: 1 };
        const act = await actpost(sec, '售出果实-' + cropData[it.cId]?.name + '(' + it.cId + ')x' + it.amount, '{!nc}cgi_farm_sale', actdata);
        if (('money' in act) || ('coupon' in act) || /成功卖出/.test(act?.direction || '')) {
            if ('money' in act) {
                logger.log('售出成功[金币+' + act.money + ']');
                state.ncinfo.wealth.money += act.money;
            }
            if ('coupon' in act) {
                logger.log('售出成功[点券+' + act.coupon + ']');
                state.ncinfo.wealth.coupon += act.coupon;
            }
            return { isok: true };
        }
        const direction = act?.direction || '售出失败';
        logger.error('售出失败[' + direction + ']');
        return { isok: false, direction };
    }
    async function tosaletimecrop(sec, it) {
        const act = await actpost(sec, '售出果实-' + cropData[it.cId]?.name + '(' + it.cId + ')x' + it.amount, '{!nc}cgi_farm_time_space', { act: 'sell', cropid: it.cId, num: it.amount, type: 1 });
        if (act?.ecode == 0) {
            logger.log('售出成功[银子+' + (it.amount * it.price) + ']');
            return { isok: true };
        }
        const direction = act?.direction || '售出失败';
        logger.error('售出失败[' + direction + ']');
        return { isok: false, direction };
    }
    async function buy_fertilizer_vip(sec, id, num) {
        const act = await actpost(sec, 'vip免费购买普通化肥x' + num, '{!ncf}cgi_farm_tool_vip', { itemId: id, itemNum: num, buytype: 1 });
        if (act?.ecode == 0) {
            logger.log('购买成功');
            return { isok: true };
        }
        const direction = act?.direction || '购买失败';
        logger.error('购买失败[' + direction + ']');
        return { isok: false, direction };
    }
    async function get_coupon_shop(sec) {
        const act = await actpost(sec, '获取点券商店道具信息', '{!ncf}cgi_farm_gettools', { mod: 'usertool', act: 'getTools', buyway: 1 });
        if (Array.isArray(act)) {
            return { isok: true, back: act };
        }
        const direction = act?.direction || '获取失败';
        logger.error('获取失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function buy_fertilizer_coupon(sec, it) {
        const act = await actpost(sec, '1000点券购买高速化肥x30', '{!ncf}cgi_farm_buy_tools', { type: it.type, tId: it.tId, number: 1 });
        if (act?.ecode == 0) {
            logger.log('购买成功[点券-' + Math.abs(act.coupon) + ']');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '购买失败';
        logger.error('购买失败[' + direction + ']');
        return { isok: false, direction };
    }
    async function getreclaimPay(sec) {
        const act = await actpost(sec, '获取土地开垦信息', '{!ncf}cgi_farm_reclaimpay', { mod: 'user', act: 'reclaimPay' });
        if (act?.ecode == 0) {
            logger.log('获取成功');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '获取失败';
        logger.error('获取失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function toreclaimPay(sec, place) {
        const act = await actpost(sec, '开垦土地' + (place + 1), '{!ncf}cgi_farm_reclaim', { mod: 'user', act: 'reclaim' });
        if (act?.ecode == 0) {
            logger.log('开垦成功');
            return { isok: true };
        }
        const direction = act?.direction || '开垦失败';
        logger.error('开垦失败[' + direction + ']');
        return { isok: false, direction };
    }
    async function get_red_upgrade(sec) {
        const act = await actpost(sec, '获取红土地升级信息', '{!ncf}cgi_farm_upgrade', {});
        if (act?.ecode == 0) {
            logger.log('获取成功');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '获取失败';
        logger.error('获取失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function to_upgrade_red(sec, place, money) {
        const act = await actpost(sec, '升级红土地' + (place + 1), '{!ncf}cgi_farm_upgrade', { land: 'red', money: money, place: place, confirm: 1, platform: player.platform, version: player.version });
        if (act?.ecode == 0) {
            logger.log('升级成功');
            return { isok: true };
        }
        const direction = act?.direction || '升级失败';
        logger.error('升级失败[' + direction + ']');
        return { isok: false, direction };
    }
    async function get_black_upgrade(sec) {
        const act = await actpost(sec, '获取黑土地升级信息', '{!ncf}cgi_farm_upgrade_black', {});
        if (act?.ecode == 0) {
            logger.log('获取成功');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '获取失败';
        logger.error('获取失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function to_upgrade_black(sec, place, money) {
        const act = await actpost(sec, '升级黑土地' + (place + 1), '{!ncf}cgi_farm_upgrade_black', { land: 'black', money: money, place: place, op: 1, platform: player.platform, version: player.version });
        if (act?.ecode == 0) {
            logger.log('升级成功');
            return { isok: true };
        }
        const direction = act?.direction || '升级失败';
        logger.error('升级失败[' + direction + ']');
        return { isok: false, direction };
    }
    async function get_gold_upgrade(sec) {
        const act = await actpost(sec, '获取金土地升级信息', '{!ncf}cgi_farm_upgrade_gold_land', {});
        if (act?.ecode == 0) {
            logger.log('获取成功');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '获取失败';
        logger.error('获取失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function to_upgrade_gold(sec, place, money) {
        const act = await actpost(sec, '升级金土地' + (place + 1), '{!ncf}cgi_farm_upgrade_gold_land', { land: 'gold', money: money, place: place, op: 1, platform: player.platform, version: player.version });
        if (act?.ecode == 0) {
            logger.log('升级成功');
            return { isok: true };
        }
        const direction = act?.direction || '升级失败';
        logger.error('升级失败[' + direction + ']');
        return { isok: false, direction };
    }
    async function get_purplejing_upgrade(sec) {
        const act = await actpost(sec, '获取紫晶土地升级信息', '{!ncf}cgi_farm_upgrade_zi', {});
        if (act?.ecode == 0) {
            logger.log('获取成功');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '获取失败';
        logger.error('获取失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function to_upgrade_purplejing(sec, place, coupon) {
        const act = await actpost(sec, '升级紫晶土地' + (place + 1), '{!ncf}cgi_farm_upgrade_zi', { land: 'zj', coupon: coupon, place: place, op: 1, platform: player.platform, version: player.version });
        if (act?.ecode == 0) {
            logger.log('升级成功');
            return { isok: true };
        }
        const direction = act?.direction || '升级失败';
        logger.error('升级失败[' + direction + ']');
        return { isok: false, direction };
    }
    async function get_bluejing_upgrade(sec) {
        const act = await actpost(sec, '获取蓝晶土地升级信息', '{!ncf}cgi_farm_upgrade_lan', {});
        if (act?.ecode == 0) {
            logger.log('获取成功');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '获取失败';
        logger.error('获取失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function to_upgrade_bluejing(sec, place, coupon) {
        const act = await actpost(sec, '升级蓝晶土地' + (place + 1), '{!ncf}cgi_farm_upgrade_lan', { land: 'blue', coupon: coupon, place: place, op: 1, platform: player.platform, version: player.version });
        if (act?.ecode == 0) {
            logger.log('升级成功');
            return { isok: true };
        }
        const direction = act?.direction || '升级失败';
        logger.error('升级失败[' + direction + ']');
        return { isok: false, direction };
    }
    async function get_blackjing_upgrade(sec) {
        const act = await actpost(sec, '获取黑晶土地升级信息', '{!ncf}cgi_farm_upgrade_newblack', {});
        if (act?.ecode == 0) {
            logger.log('获取成功');
            return { isok: true, back: act };
        }
        const direction = act?.direction || '获取失败';
        logger.error('获取失败[' + direction + ']');
        return { isok: false, back: {}, direction };
    }
    async function to_upgrade_blackjing(sec, place, coupon) {
        const act = await actpost(sec, '升级黑晶土地' + (place + 1), '{!ncf}cgi_farm_upgrade_newblack', { land: 'newblack', coupon: coupon, place: place, op: 1, platform: player.platform, version: player.version });
        if (act?.ecode == 0) {
            logger.log('升级成功');
            return { isok: true };
        }
        const direction = act?.direction || '升级失败';
        logger.error('升级失败[' + direction + ']');
        return { isok: false, direction };
    }
    function processIds(input) {
        const ids = [];
        const arr = input.replace(/[ .,;，；]+$/, '').split(/[ .,;，；]+/);
        for (let i = 0; i < arr.length; i++) {
            if (/^#\d+$/.test(arr[i])) {
                if (arr[i] in seed_flag) {
                    for (let j = 0; j < seed_flag[arr[i]].length; j++) {
                        const id = Number(seed_flag[arr[i]][j]);
                        if (!ids.includes(id))
                            ids.push(id);
                    }
                }
            }
            else {
                const id = Number(arr[i]);
                if (id > 0 && !ids.includes(id))
                    ids.push(id);
            }
        }
        return ids;
    }
    function expToGrade(e) {
        return Math.trunc(Math.sqrt((e + 25) / 100) - 0.5);
    }
    function gradeToExp(e) {
        return 100 * e * (e + 1);
    }
    function expToBar(e) {
        const level = expToGrade(e);
        const cExp = gradeToExp(level);
        const nExp = gradeToExp(level + 1);
        return (e - cExp) + '/' + (nExp - cExp);
    }
    function getBigNum(t) {
        let bn = Math.trunc(t).toString();
        const utip = [[17, '京'], [13, '兆'], [9, '亿'], [5, '万']];
        for (let i = 0; i < utip.length; i++) {
            if (bn.length >= utip[i][0]) {
                let reg = new RegExp('.{' + (utip[i][0] - 2) + '}$');
                bn = bn.replace(reg, '').replace(/(?=.$)/, '.').replace(/\.0$/, '') + utip[i][1];
                break;
            }
        }
        return bn;
    }
    function fmtdt(t) {
        const d_str = time.getDateString(t).replace(/\//g, '-');
        const t_str = time.getTimeString(t);
        return { datetime: d_str + ' ' + t_str, date: d_str, time: t_str };
    }
    function idState(land) {
        if (land.a == 0)
            return 0;
        if (land.b == 7)
            return 7;
        const crop = cropData[land.a];
        if (!crop)
            return 0;
        const cropGrow = crop.cropGrow || '';
        if (!cropGrow)
            return 0;
        const stages = cropGrow.split(',').map(Number);
        const elapsed = time.getTime() - land.q;
        for (let i = stages.length - 1; i >= 0; i--) {
            let stageTime = stages[i];
            const isRed = crop.isRed || 0;
            if (land.bitmap2 == 2 && isRed < 2 || land.bitmap2 == 4 && isRed < 3 ||
                land.bitmap2 == 8 && isRed < 4 || land.bitmap2 == 16 && isRed < 5 ||
                land.bitmap2 == 32 && isRed < 6) {
                let factor = 0.8;
                if (land.bitmap2 == 8)
                    factor = 0.75;
                else if (land.bitmap2 == 16 || land.bitmap2 == 32)
                    factor = 0.72;
                stageTime = Math.floor(stageTime * factor);
                if (i >= stages.length - 2) {
                    const mod = stageTime % 600;
                    if (stageTime > mod)
                        stageTime -= mod;
                }
            }
            if (elapsed >= stageTime) {
                const s = i + 1;
                if (land.j > 0 && s < 3)
                    return 3;
                return s;
            }
        }
        return 0;
    }
    function slimSeedItem(item) {
        return {
            cId: item.cId,
            amount: item.amount || 0,
            type: item.type,
            harvestNumber: item.harvestNumber || 0,
            isLock: item.isLock || 0,
        };
    }
    function slimCropItem(item) {
        return {
            cId: item.cId,
            amount: item.amount || 0,
            isLock: item.isLock || 0,
        };
    }
    function slimToolItem(item) {
        return {
            id: item.id,
            num: item.num || 0,
        };
    }
    function slimZuanInfo(act) {
        return {
            and_jz: act.and_jz || 0,
            ios_jz: act.ios_jz || 0,
            and_xz: act.and_xz || 0,
            ios_xz: act.ios_xz || 0,
        };
    }
    function slimJieqiInfo(act) {
        return {
            l_seed_ex: act.l_seed_ex || 0,
            seedList: (act.seedList || []).map(item => ({
                id: item.id,
                count: item.count || 0,
            })),
        };
    }
    function slimJudgeInfo(act) {
        return {
            draw: act.draw || 0,
        };
    }
    function slimLand(land, landid) {
        return {
            a: land.a || 0,
            b: land.b || 0,
            q: land.q || 0,
            j: land.j || 0,
            bitmap2: land.bitmap2 || 0,
            g: land.g || 0,
            f: land.f || 0,
            h: land.h || 0,
            landid,
        };
    }
    function slimFarmIndex(act) {
        return {
            user: {
                money: act.user.money,
                coupon: act.user.coupon,
                exp: act.user.exp,
                vip: act.user.vip,
                vip_s: act.user.vip_s,
                last_t: act.user.last_t,
                yellowlevel: act.user.yellowlevel,
                yellowstatus: act.user.yellowstatus,
                newexp: act.user.newexp,
            },
            farmlandStatus: (act.farmlandStatus || []).map((land, index) => slimLand(land, index)),
            gold_glove_time_buff: act.gold_glove_time_buff || 0,
        };
    }
}
