// Each clock advances independently; the worker owns scheduling and account state.
export async function runSeasonal({ claimDailySeed, player, time, cache, logger, actpost, actpostQuiet, cropData, ensureCropData, jieqiModel, delay, sun_score, skill_group, skill_map, mainCropsName, SkillMaxLv }, mode) {
    const FRIEND_SCAN_MODE_PRIORITY = 'priority', FRIEND_SCAN_MODE_OPERABLE = 'operable', FRIEND_SCAN_MODE_ALL = 'all';
    if (mode === 'show')
        return seasonalPanelRows(jieqiModel, cropData, time.getTime, skill_map);
    if (mode === 'steal')
        return runJieqiStealRound();
    return jieqiMainLoop();
    async function jieqiMainLoop() {
        for (;;) {
            const sleep = [1860];
            const today = fmtdt(time.getTime()).date;
            const week = time.getDayOfWeek() || 7;
            const hour = time.getHours();
            jieqiModel.totalCount = 12;
            if (player.farm_vip_level >= 1 && player.farm_vip_expired > time.getTime()) {
                jieqiModel.totalCount = 15;
            }
            jieqiModel.loaddata = false;
            if (!(await getJieqiOrder(2)).isok)
                break;
            if (!(await getJieqiShopTool(2)).isok)
                break;
            if (!(await getJieqiSkill(2)).isok)
                break;
            if (!(await getJieqiInfo(2)).isok)
                break;
            await getJieqiRepCrop(2);
            jieqiModel.loaddata = true;
            // 确定本周种子索引
            let weekseed_idx = 0;
            let sc_max = 0;
            const jieqi_seed = {};
            for (let i = 0; i < jieqiModel.jieqiinfo.seedList.length; i++) {
                const sit = jieqiModel.jieqiinfo.seedList[i];
                jieqi_seed[sit.id] = i;
                if (sit.count >= sc_max) {
                    sc_max = sit.count;
                    weekseed_idx = i;
                }
            }
            const weekcfg = player.rule.weekset['week' + (weekseed_idx + 1)];
            if (!weekcfg) {
                logger.warn('未找到第' + (weekseed_idx + 1) + '周配置');
                return 600;
            }
            // 解析周配置
            const special_order_cfg = {};
            const normal_order_cfg = {};
            const order_submit_limit_cfg = {};
            const order_abandon_when_cfg = {};
            // 解析 special_order_cfg
            if (weekcfg.special_order != '') {
                for (const item of weekcfg.special_order.split('|')) {
                    if (/^[1-7\-]+([ ,.;，；][1-7\-]+)*=[1-3\-]+([ ,.;，；][1-3\-]+)*$/.test(item)) {
                        const [left, right] = item.split('=');
                        const weeks = toParse(left);
                        const values = toParse(right);
                        if (weeks.length == 0 || values.length == 0) {
                            logger.warn('第' + (weekseed_idx + 1) + '周特殊订单提交设置有误[' + weekcfg.special_order + ']');
                            return;
                        }
                        for (const wk of weeks)
                            special_order_cfg[wk] = values;
                    }
                    else {
                        logger.warn('第' + (weekseed_idx + 1) + '周特殊订单提交设置有误[' + weekcfg.special_order + ']');
                        return;
                    }
                }
            }
            // 解析 normal_order_cfg（格式：周=光:9,分:1,量:1000）
            if (weekcfg.normal_order != '') {
                for (const item of weekcfg.normal_order.split('|')) {
                    const match = item.match(/^[1-7\-]+([ ,.;，；][1-7\-]+)*=(分[:：]\d([ ,.;，；]光[:：](9|1[0-4]))?([ ,.;，；]量[:：]\d+)?|光[:：](9|1[0-4])([ ,.;，；]分[:：]\d)?([ ,.;，；]量[:：]\d+)?|量[:：]\d+([ ,.;，；]光[:：](9|1[0-4]))?([ ,.;，；]分[:：]\d)?)$/);
                    if (match) {
                        const [left, right] = item.split('=');
                        const weeks = toParse(left);
                        const parts = right.split(/[ ,.;，；]/).map(p => { const [k, v] = p.split(/[:：]/); return [k, Number(v)]; });
                        if (weeks.length == 0) {
                            logger.warn('第' + (weekseed_idx + 1) + '周普通订单提交设置有误[' + weekcfg.normal_order + ']');
                            return;
                        }
                        for (const wk of weeks)
                            normal_order_cfg[wk] = parts;
                    }
                    else {
                        logger.warn('第' + (weekseed_idx + 1) + '周普通订单提交设置有误[' + weekcfg.normal_order + ']');
                        return;
                    }
                }
            }
            // 解析 order_submit_limit_cfg
            if (weekcfg.order_submit_limit != '') {
                for (const item of weekcfg.order_submit_limit.split('|')) {
                    if (/^[1-7\-]+([ ,.;，；][1-7\-]+)*=([1-9]\d?|100)$/.test(item)) {
                        const [left, right] = item.split('=');
                        const weeks = toParse(left);
                        if (weeks.length == 0) {
                            logger.warn('第' + (weekseed_idx + 1) + '周总订单提交数量设置有误[' + weekcfg.order_submit_limit + ']');
                            return;
                        }
                        for (const wk of weeks)
                            order_submit_limit_cfg[wk] = Number(right);
                    }
                    else {
                        logger.warn('第' + (weekseed_idx + 1) + '周总订单提交数量设置有误[' + weekcfg.order_submit_limit + ']');
                        return;
                    }
                }
            }
            // 解析 order_abandon_when_cfg
            if (weekcfg.order_abandon_when != '') {
                for (const item of weekcfg.order_abandon_when.split('|')) {
                    if (/^[1-7\-]+([ ,.;，；][1-7\-]+)*=(1?\d|2[0-3])$/.test(item)) {
                        const [left, right] = item.split('=');
                        const weeks = toParse(left);
                        if (weeks.length == 0) {
                            logger.warn('第' + (weekseed_idx + 1) + '周防卡单设置有误[' + weekcfg.order_abandon_when + ']');
                            return;
                        }
                        for (const wk of weeks)
                            order_abandon_when_cfg[wk] = Number(right);
                    }
                    else {
                        logger.warn('第' + (weekseed_idx + 1) + '周防卡单设置有误[' + weekcfg.order_abandon_when + ']');
                        return;
                    }
                }
            }
            // Phase A: 领取每日种子
            if (player.rule.seed_daily && jieqiModel.jieqiinfo.l_seed_ex == 0) {
                await claimDailySeed(() => getJieqiDailySeed(2));
            }
            // ========== 订单处理 ==========
            // 预加载作物名称数据
            const orderNeedIds = (jieqiModel.orderinfo.tasks || []).map(o => o.needId).filter(Boolean);
            if (orderNeedIds.length > 0)
                await ensureCropData(orderNeedIds);
            // 检查是否所有特殊订单已完成（决定是否放松普通订单条件）
            let special_submit_all = false;
            if (jieqiModel.orderinfo.specialcount >= jieqiModel.totalCount) {
                let active_special = 0;
                for (const order of (jieqiModel.orderinfo.tasks || [])) {
                    if (order.abandon == 0 && order.special > 0)
                        active_special++;
                }
                if (active_special === 0)
                    special_submit_all = true;
            }
            // 仅当设置了积分上限才处理订单（参考逻辑：score_limit > 0 为总开关）
            if (weekcfg.score_limit > 0) {
                for (const order of (jieqiModel.orderinfo.tasks || [])) {
                    if (order.abandon == 1) {
                        // 已放弃的订单：计算冷却剩余时间
                        const st = Math.max(0, order.abandontime + 910 - time.getTime());
                        sleep.push(st);
                        continue;
                    }
                    let isabandon = true; // 默认放弃
                    // --- 特殊订单 ---
                    if (order.special > 0) {
                        const spec_cfg = special_order_cfg[week];
                        if (spec_cfg && spec_cfg.includes(order.special)) {
                            isabandon = false;
                        }
                    }
                    // --- 普通订单 ---
                    else {
                        const norm_cfg = normal_order_cfg[week];
                        if (norm_cfg) {
                            // 解析配置为 [光值, 分阈值, 量阈值]，-1 表示未设置
                            const cfg_arr = [-1, -1, -1];
                            for (const [key, val] of norm_cfg) {
                                if (key == '光')
                                    cfg_arr[0] = val;
                                if (key == '分')
                                    cfg_arr[1] = val;
                                if (key == '量')
                                    cfg_arr[2] = val;
                            }
                            // 订单数据：[阳光系数, 需求数量末位, 需求数量]
                            const ord_arr = [order.sunRatio, Number(String(order.needNum).slice(-1)), order.needNum];
                            // 仅当所有特殊单已完成时，才按条件保留普通单（参考实现：7 种 AND 组合）
                            if (special_submit_all) {
                                // 光 ≥ 阈值
                                if (cfg_arr[0] > 0 && cfg_arr[1] == -1 && cfg_arr[2] == -1 && ord_arr[0] >= cfg_arr[0])
                                    isabandon = false;
                                // 分 ≤ 阈值
                                if (cfg_arr[0] == -1 && cfg_arr[1] >= 0 && cfg_arr[2] == -1 && ord_arr[1] <= cfg_arr[1])
                                    isabandon = false;
                                // 量 ≥ 阈值
                                if (cfg_arr[0] == -1 && cfg_arr[1] == -1 && cfg_arr[2] >= 0 && ord_arr[2] >= cfg_arr[2])
                                    isabandon = false;
                                // 光 AND 分
                                if (cfg_arr[0] > 0 && cfg_arr[1] >= 0 && cfg_arr[2] == -1 && ord_arr[0] >= cfg_arr[0] && ord_arr[1] <= cfg_arr[1])
                                    isabandon = false;
                                // 光 AND 量
                                if (cfg_arr[0] > 0 && cfg_arr[1] == -1 && cfg_arr[2] >= 0 && ord_arr[0] >= cfg_arr[0] && ord_arr[2] >= cfg_arr[2])
                                    isabandon = false;
                                // 分 AND 量
                                if (cfg_arr[0] == -1 && cfg_arr[1] >= 0 && cfg_arr[2] >= 0 && ord_arr[1] <= cfg_arr[1] && ord_arr[2] >= cfg_arr[2])
                                    isabandon = false;
                                // 光 AND 分 AND 量
                                if (cfg_arr[0] > 0 && cfg_arr[1] >= 0 && cfg_arr[2] >= 0 && ord_arr[0] >= cfg_arr[0] && ord_arr[1] <= cfg_arr[1] && ord_arr[2] >= cfg_arr[2])
                                    isabandon = false;
                            }
                        }
                    }
                    if (isabandon) {
                        // 放弃订单
                        const abandoncheck = await abandonOrder(2, order);
                        if (abandoncheck.isok) {
                            // 同步 orderinfo 中的变动字段
                            if (abandoncheck.back) {
                                for (const item in abandoncheck.back) {
                                    if (item in jieqiModel.orderinfo) {
                                        jieqiModel.orderinfo[item] = abandoncheck.back[item];
                                    }
                                }
                            }
                            sleep.push(0);
                        }
                    }
                    else {
                        // 保留订单 → 检查能否提交
                        let cansubmit = true;
                        if (jieqiModel.jieqiinfo.score >= weekcfg.score_limit) {
                            cansubmit = false;
                        }
                        if (week in order_submit_limit_cfg && jieqiModel.orderinfo.finishcount >= order_submit_limit_cfg[week]) {
                            cansubmit = false;
                        }
                        if (cansubmit) {
                            const inv = jieqiModel.rep_crop[order.needId] || 0;
                            if (inv >= order.needNum) {
                                const submitcheck = await submitOrder(2, order);
                                if (submitcheck.isok) {
                                    // 同步库存
                                    jieqiModel.rep_crop[order.needId] = inv - order.needNum;
                                    // 同步阳光值、积分、节气点
                                    for (const pit of [...(submitcheck.back?.pkg || []), ...(submitcheck.back?.dropList || [])]) {
                                        if (pit.name == '阳光值')
                                            jieqiModel.shop_tool.sun = (jieqiModel.shop_tool.sun || 0) + pit.num;
                                        if (pit.name == '积分')
                                            jieqiModel.jieqiinfo.score = (jieqiModel.jieqiinfo.score || 0) + pit.num;
                                        if (pit.name == '节气点')
                                            jieqiModel.orderinfo.yinyangDian = (jieqiModel.orderinfo.yinyangDian || 0) + pit.num;
                                    }
                                    // 同步服务端返回的统计字段
                                    if (submitcheck.back.finishcount !== undefined)
                                        jieqiModel.orderinfo.finishcount = submitcheck.back.finishcount;
                                    if (submitcheck.back.specialcount !== undefined)
                                        jieqiModel.orderinfo.specialcount = submitcheck.back.specialcount;
                                    if (Array.isArray(submitcheck.back.tasks)) {
                                        submitcheck.back.tasks.forEach((t, i) => t.tid = i + 1);
                                        jieqiModel.orderinfo.tasks = submitcheck.back.tasks;
                                    }
                                    sleep.push(0);
                                }
                            }
                            else {
                                // 库存不足 → 检查防卡单（到设定时间后放弃）
                                if (week in order_abandon_when_cfg && hour >= order_abandon_when_cfg[week]) {
                                    const abandoncheck = await abandonOrder(2, order);
                                    if (abandoncheck.isok) {
                                        if (abandoncheck.back) {
                                            for (const item in abandoncheck.back) {
                                                if (item in jieqiModel.orderinfo) {
                                                    jieqiModel.orderinfo[item] = abandoncheck.back[item];
                                                }
                                            }
                                        }
                                        sleep.push(0);
                                    }
                                }
                            }
                        }
                    }
                }
            }
            // ========== 积分奖励 ==========
            if (player.rule.score_reward) {
                const score = jieqiModel.jieqiinfo.score || 0;
                // 使用 score_gift_ex 位图判断哪些奖励已领取
                const finbit = ('0000000000000000' + (jieqiModel.jieqiinfo.score_gift_ex ?? '')).split('').slice(-sun_score.length).reverse();
                for (let i = 0; i < sun_score.length; i++) {
                    if (finbit[i] == '0' && score >= sun_score[i]) {
                        await getScoreReward(2, i + 1);
                        await delay(2);
                    }
                }
            }
            // ========== 商店兑换 ==========
            const tool_exchange_raw = player.rule.tool_exchange || '';
            const tool_exchange = typeof tool_exchange_raw === 'string'
                ? tool_exchange_raw.split(/[ ,.;，；]/).map(Number).filter(id => id > 0)
                : tool_exchange_raw;
            const tool_exchange_when = player.rule.tool_exchange_when || '1';
            if (tool_exchange.length > 0) {
                const isWednesday = week == 3;
                const isLastDay = jieqiModel.jieqiinfo.endTime
                    ? fmtdt(jieqiModel.jieqiinfo.endTime).date === today
                    : false;
                if ((tool_exchange_when == '1' && isWednesday && hour >= 20) ||
                    (tool_exchange_when == '2' && isLastDay && hour >= 20)) {
                    for (const toolId of tool_exchange) {
                        const tool = (jieqiModel.shop_tool.itemList || []).find(t => t.itemId == toolId);
                        if (tool != void (0)) {
                            let isend = false;
                            // 循环兑换直到阳光不足或限购买完（参考实现逻辑）
                            for (let i = tool.buyTimes; i < tool.buyTimesLimit; i++) {
                                if ((jieqiModel.shop_tool.sun || 0) < tool.price) {
                                    break;
                                }
                                const result = await exchangeTool(2, tool);
                                if (result.isok) {
                                    jieqiModel.shop_tool.sun = (jieqiModel.shop_tool.sun || 0) - tool.price;
                                    tool.buyTimes += 1;
                                }
                                else {
                                    isend = true;
                                    break;
                                }
                            }
                            if (isend) {
                                break;
                            }
                        }
                    }
                }
            }
            // ========== 技能升级 ==========
            const skill_upgrade = player.rule.skill_upgrade || [];
            for (const groupId of skill_upgrade) {
                const skillIds = skill_group[groupId];
                if (!skillIds)
                    continue;
                // 检查该组是否已全部满级
                let fulllevel = true;
                for (const skillId of skillIds) {
                    const skill = (jieqiModel.skillinfo.skillList || []).find(s => (s.skillId || s.id) == skillId);
                    if (skill && skill.lv < SkillMaxLv) {
                        fulllevel = false;
                        break;
                    }
                }
                if (fulllevel)
                    continue;
                for (const skillId of skillIds) {
                    const skill = (jieqiModel.skillinfo.skillList || []).find(s => (s.skillId || s.id) == skillId);
                    if (skill && skill.lv < SkillMaxLv) {
                        // 检查节气点是否足够
                        const needExp = skill.needExp || 0;
                        const currentDian = jieqiModel.skillinfo.yinyangDian || 0;
                        if (currentDian < needExp) {
                            const sk = skill_map[skill.id || skill.skillId];
                            const skillName = sk ? sk[2] + '技能' : '技能';
                            logger.warn(`[节气] 升级${skillName}lv${skill.lv} => lv${skill.lv + 1}需要[${needExp}]节气点，当前仅有[${currentDian}]，跳过`);
                            continue;
                        }
                        const result = await upgradeSkill(2, skill);
                        if (result.isok) {
                            // 同步 skillinfo 变动字段
                            if (result.back) {
                                // 同步 skillinfo 中的 yinyangDian 等字段
                                for (const item in result.back) {
                                    if (item in jieqiModel.skillinfo) {
                                        jieqiModel.skillinfo[item] = result.back[item];
                                    }
                                }
                                // 同步 orderinfo 中的 yinyangDian 保持一致性
                                if (result.back.yinyangDian !== undefined) {
                                    jieqiModel.orderinfo.yinyangDian = result.back.yinyangDian;
                                }
                            }
                        }
                        else {
                            // 参考实现：特定错误不再尝试该组
                            if (/已达满级|技能点不足|上限|不足|你没有节气点/.test(result.direction || '')) {
                                break;
                            }
                        }
                    }
                }
            }
            // ========== 休眠计算 ==========
            const now_t = time.getTime();
            const next_t = parseInt(now_t / 300) * 300 + 300;
            let ts_t = next_t - now_t;
            if (sleep.length == 1) {
                ts_t = sleep[0];
            }
            if (sleep.length > 1) {
                ts_t = Math.min(...sleep.filter(s => s > 0));
            }
            if (ts_t <= 0) {
                ts_t = 310;
            }
            if (ts_t > 1800) {
                ts_t = 1800;
            }
            logger.log('暂停' + ts_t + '秒后继续');
            return ts_t;
        }
        logger.error('节气系统出现故障，暂停15分钟后重试');
        throw new Error('节气信息读取失败，15 分钟后重试');
    }
    function toParse(input) {
        const arr = input.split(/[ ,.;，；]/);
        const result = [];
        for (const item of arr) {
            if (/^\d+$/.test(item)) {
                const num = Number(item);
                if (!result.includes(num))
                    result.push(num);
            }
            if (/^\d+-\d+$/.test(item)) {
                const [start, end] = item.split('-').map(Number);
                if (start >= 1 && end <= 7 && start <= end) {
                    for (let i = start; i <= end; i++) {
                        if (!result.includes(i))
                            result.push(i);
                    }
                }
            }
        }
        return result;
    }
    function resolveStealConfig(rule, weekseedIdx) {
        const weekcfg = rule.weekset?.['week' + (weekseedIdx + 1)] || {};
        const hasWeekStealWay = weekcfg.steal_way !== undefined && weekcfg.steal_way !== null && weekcfg.steal_way !== '';
        const hasWeekStealList = weekcfg.steal_list && typeof weekcfg.steal_list === 'object';
        return {
            stealWay: hasWeekStealWay ? weekcfg.steal_way : rule.steal_way,
            stealList: hasWeekStealList ? weekcfg.steal_list : (rule.steal_list || {}),
        };
    }
    function buildStealRule(config, weekseedIdx) {
        const stealRule = [0, 0, 0, 0];
        if (config.stealWay == 1) {
            for (let i = 0; i < 4; i++) {
                stealRule[i] = (i == weekseedIdx) ? 4 : 2;
            }
        }
        else if (config.stealWay == 2) {
            for (let i = 0; i < 4; i++) {
                stealRule[i] = (i == weekseedIdx) ? 7 : 1;
            }
        }
        else if (config.stealWay == 3) {
            stealRule[weekseedIdx] = 10;
        }
        else if (config.stealWay == 4) {
            for (let i = 1; i <= 4; i++) {
                const kw = 'seed' + i;
                const sit = config.stealList?.[kw];
                if (sit !== undefined && sit !== null && sit !== '') {
                    if (!/^\d+$/.test(sit)) {
                        return { error: '指定偷取节气种子数量设置有误-' + mainCropsName[i - 1] + '[' + sit + ']' };
                    }
                    stealRule[i - 1] = Number(sit);
                }
            }
            const snum = stealRule.reduce((a, b) => a + b, 0);
            if (snum <= 0 || snum > 10) {
                return { error: '指定偷取节气种子数量设置有误[总数不能为0或大于10]' };
            }
        }
        return stealRule;
    }
    function createEmptyStealCache(today) {
        return { date: today, steal: { total: 0, seed: [0, 0, 0, 0], ext_stolen: 0 } };
    }
    function saveJieqiStealCache(cacheData) {
        cache.set('jieqi_cache', JSON.stringify(cacheData), 'tomorrow');
    }
    function normalizeStealCache(cacheData, today) {
        if (!cacheData || typeof cacheData !== 'object')
            return createEmptyStealCache(today);
        if (cacheData.date !== today)
            return createEmptyStealCache(today);
        if (!cacheData.steal || typeof cacheData.steal !== 'object')
            cacheData.steal = {};
        if (!Array.isArray(cacheData.steal.seed))
            cacheData.steal.seed = [0, 0, 0, 0];
        cacheData.steal.seed = cacheData.steal.seed.slice(0, 4).map(n => Number(n) || 0);
        while (cacheData.steal.seed.length < 4)
            cacheData.steal.seed.push(0);
        cacheData.steal.total = Math.min(10, Math.max(0, Number(cacheData.steal.total) || 0));
        cacheData.steal.ext_stolen = Math.max(0, Number(cacheData.steal.ext_stolen) || 0);
        const knownTotal = cacheData.steal.seed.reduce((a, b) => a + b, 0);
        if (cacheData.steal.total >= 10 && knownTotal + cacheData.steal.ext_stolen < 10) {
            cacheData.steal.ext_stolen = 10 - knownTotal;
        }
        return cacheData;
    }
    function readJieqiStealCache(today) {
        let cacheData = createEmptyStealCache(today);
        try {
            const cached = cache.get('jieqi_cache');
            if (cached != void (0)) {
                cacheData = JSON.parse(cached);
            }
        }
        catch (e) { }
        cacheData = normalizeStealCache(cacheData, today);
        if (cacheData.date !== today)
            saveJieqiStealCache(cacheData);
        return cacheData;
    }
    function formatStealFullLog(cacheData, reason) {
        let extTip = "";
        if (cacheData.steal.ext_stolen > 0) {
            extTip = ", 未知:" + cacheData.steal.ext_stolen;
        }
        const reasonInfo = reason ? " [" + reason + "]" : "";
        return "[节气偷取] 今日偷取已满 → 后稷赐福:" + cacheData.steal.seed[0] +
            ", 神农赐福:" + cacheData.steal.seed[1] + ", 羲和赐福:" + cacheData.steal.seed[2] +
            ", 雨师赐福:" + cacheData.steal.seed[3] + extTip + " | 总计:10/10" + reasonInfo;
    }
    function logStealProgress(cacheData, stealRule, reason) {
        const parts = [];
        for (let i = 0; i < 4; i++) {
            if (stealRule[i] > 0) {
                parts.push(mainCropsName[i] + ':' + cacheData.steal.seed[i] + '/' + stealRule[i]);
            }
            else {
                parts.push(mainCropsName[i] + ':' + cacheData.steal.seed[i]);
            }
        }
        const totalInfo = '总计:' + cacheData.steal.total + '/10';
        const reasonInfo = reason ? ' [' + reason + ']' : '';
        logger.log('[节气偷取] ' + parts.join(', ') + ' | ' + totalInfo + reasonInfo);
    }
    function getWeekSeedIndex(seedList) {
        let weekseedIdx = 0;
        let scMax = 0;
        for (let i = 0; i < seedList.length; i++) {
            const sit = seedList[i];
            if (sit.count >= scMax) {
                scMax = sit.count;
                weekseedIdx = i;
            }
        }
        return weekseedIdx;
    }
    async function getJieqiStealInfo(sec) {
        const act = await actpost(sec, '获取节气偷取信息', '{!nc}cgi_farm_seedhb', { act: 9 });
        if (act?.ecode == 0) {
            logger.log('获取成功');
            return { isok: true, back: act };
        }
        logger.error('获取失败' + (act?.direction ? '[' + act.direction + ']' : ''));
        return { isok: false, back: act };
    }
    async function getJieqiOrder(sec) {
        const act = await actpost(sec, '获取节气订单信息', '{!nc}cgi_farm_seedhb', { act: 1, type: 1 });
        if (act?.ecode == 0) {
            jieqiModel.orderinfo = act;
            // API 返回的 tasks 不含 tid，使用 1-based 索引作为任务标识
            if (Array.isArray(jieqiModel.orderinfo.tasks)) {
                jieqiModel.orderinfo.tasks.forEach((t, i) => t.tid = i + 1);
            }
            logger.log('获取成功');
            return { isok: true };
        }
        logger.error('获取失败' + (act?.direction ? '[' + act.direction + ']' : ''));
        return { isok: false };
    }
    async function getJieqiShopTool(sec) {
        const act = await actpost(sec, '获取阳光商店道具信息', '{!nc}cgi_farm_seedhb', { act: 4, type: 2 });
        if (act?.ecode == 0) {
            jieqiModel.shop_tool = act;
            logger.log('获取成功');
            return { isok: true };
        }
        logger.error('获取失败' + (act?.direction ? '[' + act.direction + ']' : ''));
        return { isok: false };
    }
    async function getJieqiSkill(sec) {
        const act = await actpost(sec, '获取节气技能信息', '{!nc}cgi_farm_seedhb', { act: 6 });
        if (act?.ecode == 0) {
            jieqiModel.skillinfo = act;
            // 标准化：若 API 返回 skill1/skill2 格式，转为 skillList 数组
            if (!Array.isArray(jieqiModel.skillinfo.skillList)) {
                jieqiModel.skillinfo.skillList = Object.keys(jieqiModel.skillinfo)
                    .filter(k => /^skill\d+$/.test(k))
                    .map(k => jieqiModel.skillinfo[k]);
            }
            logger.log('获取成功');
            return { isok: true };
        }
        logger.error('获取失败' + (act?.direction ? '[' + act.direction + ']' : ''));
        return { isok: false };
    }
    async function getJieqiInfo(sec) {
        jieqiModel.jieqiinfo = {};
        jieqiModel.rep_crop = {};
        const act = await actpost(sec, '获取节气系统信息', '{!nc}cgi_farm_seedhb', { act: 9 });
        if (act?.ecode == 0) {
            jieqiModel.jieqiinfo = act;
            for (const sit of act.seedList || []) {
                jieqiModel.rep_crop[sit.id] = 0;
            }
            logger.log('获取成功[阳光值=' + jieqiModel.shop_tool.sun + ',向日葵积分=' + act.score + ',节气点=' + jieqiModel.orderinfo.yinyangDian + ']');
            return { isok: true };
        }
        logger.error('获取失败' + (act?.direction ? '[' + act.direction + ']' : ''));
        return { isok: false };
    }
    async function getJieqiRepCrop(sec) {
        const act = await actpost(sec, '获取仓库果实信息', '{!nc}cgi_farm_getusercrop', { f: 1 });
        if (Array.isArray(act?.crop)) {
            for (const cid in jieqiModel.rep_crop) {
                const cit = act.crop.find(a => a.cId == cid);
                if (cit != void (0))
                    jieqiModel.rep_crop[cid] = cit.amount;
            }
            logger.log('获取成功');
            return { isok: true };
        }
        logger.error('获取失败' + (act?.direction ? '[' + act.direction + ']' : ''));
        return { isok: false };
    }
    async function getJieqiDailySeed(sec) {
        const act = await actpost(sec, '领取每日节气种子', '{!nc}cgi_farm_seedhb', { act: 10 });
        if (act?.ecode == 0) {
            const pkg = (act.pkg || []).map(item => cropData[item.id]?.name + 'x' + item.num);
            logger.log('领取成功[' + pkg.join(',') + ']');
            return { isok: true };
        }
        logger.error('领取失败' + (act?.direction ? '[' + act.direction + ']' : ''));
        return { isok: false };
    }
    async function submitOrder(sec, order) {
        const order_tip = cropData[order.needId]?.name + '(' + order.needId + ')x' + order.needNum + '|' + (order.special == 0 ? '普' : '特(' + order.special + ')') + '|' + order.sunRatio + '|' + (order.rewards || []).map(a => a.name + 'x' + a.num).join(',');
        const act = await actpost(sec, '提交订单' + order.tid + '[' + order_tip + ']', '{!nc}cgi_farm_seedhb', { act: 2, task: order.tid });
        if (act?.ecode == 0) {
            const pkg = [...(act?.pkg || []), ...(act?.dropList || [])].map(a => a.name + 'x' + a.num);
            logger.log('提交成功[' + pkg.join(',') + ']');
            return { isok: true, back: act };
        }
        logger.error('提交失败' + (act?.direction ? '[' + act.direction + ']' : ''));
        return { isok: false, direction: act?.direction || '' };
    }
    async function abandonOrder(sec, order) {
        const order_tip = cropData[order.needId]?.name + '(' + order.needId + ')x' + order.needNum + '|' + (order.special == 0 ? '普' : '特(' + order.special + ')') + '|' + order.sunRatio + '|' + (order.rewards || []).map(a => a.name + 'x' + a.num).join(',');
        const act = await actpost(sec, '放弃订单' + order.tid + '[' + order_tip + ']', '{!nc}cgi_farm_seedhb', { act: 3, task: order.tid });
        if (act?.ecode == 0) {
            logger.log('放弃成功');
            // 同步服务端返回的 orderinfo 更新字段
            if (act) {
                for (const item in act) {
                    if (item in jieqiModel.orderinfo) {
                        jieqiModel.orderinfo[item] = act[item];
                    }
                }
            }
            return { isok: true, back: act };
        }
        logger.error('放弃失败' + (act?.direction ? '[' + act.direction + ']' : ''));
        return { isok: false, direction: act?.direction || '' };
    }
    async function getCropOutput(sec, friend, land) {
        const act = await actpostQuiet(sec, '查看好友' + friend.nickname + '(' + friend.uin + ')土地' + (land.landid + 1) + '产出', '{!nc}cgi_farm_plant', { mod: 'farmlandstatus', act: 'getOutput', place: land.landid, ownerId: friend.uId, v_client: 1 });
        if ('status' in act)
            return { isok: true, back: act };
        return { isok: false, direction: act?.direction || '' };
    }
    async function stealSeed(sec, friend, land) {
        const act = await actpostQuiet(sec, '在好友' + friend.nickname + '(' + friend.uin + ')土地' + (land.landid + 1) + '偷取' + cropData[land.a]?.name + '(' + land.a + ')种子', '{!nc}cgi_farm_steal_v2', { act: 'scrounge', mod: 'farmlandstatus', place: land.landid, ownerId: friend.uId, v_client: 1 }, { successEcodes: [0, -100] });
        if (Array.isArray(act) && act[0] && typeof act[0] === 'object' && 'harvest' in act[0] && 'farmlandIndex' in act[0] && 'isTerm24Seed' in act[0] && 'seedId' in act[0])
            return { isok: true };
        return { isok: false, direction: act?.direction || '' };
    }
    async function getScoreReward(sec, id) {
        const act = await actpost(sec, '领取向日葵积分' + sun_score[id - 1] + '达成奖励', '{!nc}cgi_farm_seedhb', { act: 18, id: id });
        if (act?.ecode == 0) {
            const pkg = (act?.pkg || []).map(item => item.name + 'x' + item.num);
            logger.log('领取成功[' + pkg.join(',') + ']');
            return { isok: true };
        }
        logger.error('领取失败' + (act?.direction ? '[' + act.direction + ']' : ''));
        return { isok: false };
    }
    async function exchangeTool(sec, tool) {
        const act = await actpost(sec, '兑换' + tool.name + 'x' + tool.num + '(' + (tool.buyTimes + 1) + '/' + tool.buyTimesLimit + ')', '{!nc}cgi_farm_seedhb', { act: 5, id: tool.itemId, type: 2 });
        if (act?.ecode == 0) {
            logger.log('兑换成功[阳光值-' + tool.price + ']');
            return { isok: true };
        }
        logger.error('兑换失败' + (act?.direction ? '[' + act.direction + ']' : ''));
        return { isok: false };
    }
    async function upgradeSkill(sec, skill) {
        const sk = skill_map[skill.id];
        let tip = sk[3] ? sk[1].replace('Num', skill.nextEffectValue) : sk[1].replace('Num', skill.nextEffectValue / 100);
        const act = await actpost(sec, '升级' + sk[2] + '技能lv' + skill.lv + ' => lv' + (skill.lv + 1) + '(' + tip + ')', '{!nc}cgi_farm_seedhb', { act: 7, skillid: skill.id });
        if (act?.ecode == 0) {
            logger.log('升级成功');
            return { isok: true, back: act };
        }
        logger.error('升级失败' + (act?.direction ? '[' + act.direction + ']' : ''));
        return { isok: false };
    }
    async function doStealLoop(cacheData, stealRule, isFallback, today, seedList) {
        if (isFallback) {
            logger.log('[节气偷取] 兜底模式开启，不再限制种子类型，目标将每日10颗偷满');
        }
        const stealStats = { friends: 0, readyLands: 0, success: 0, failReasons: {} };
        const friendFarms = await scanFriendFarms({
            sec: 2,
            modes: ['priority', 'operable', 'all'],
            priorityFriendRaw: player.rule.steal_friend || '',
        });
        if (friendFarms.length === 0) {
            logger.log('[节气偷取] 没有好友，无法偷取');
            return;
        }
        // 构建 节气种子 ID → 索引 映射
        const jieqi_seed = {};
        for (let i = 0; i < seedList.length; i++) {
            jieqi_seed[seedList[i].id] = i;
        }
        for (const { friend, lands } of friendFarms) {
            let isend = false;
            let s_t = Math.floor(Math.random() * 6) + 3;
            stealStats.friends += 1;
            for (let i = 0; i < lands.length; i++) {
                const land = lands[i];
                land.landid = i;
                if (!(land.a in jieqi_seed))
                    continue;
                const idx = jieqi_seed[land.a];
                const step = idState(land);
                if (step != 5 && land.b != 6)
                    continue; // 未成熟，跳过
                // 非兜底模式：检查该品种是否已达目标
                if (!isFallback) {
                    const neednum = stealRule[idx] - cacheData.steal.seed[idx];
                    if (neednum <= 0)
                        continue;
                }
                // 执行偷取
                stealStats.readyLands += 1;
                await getCropOutput(1, friend, land);
                // 预加载作物名称，避免日志显示 undefined
                await ensureCropData([land.a]);
                const stealcheck = await stealSeed(2, friend, land);
                if (stealcheck.isok) {
                    stealStats.success += 1;
                    cacheData.steal.seed[idx] += 1;
                    cacheData.steal.total += 1;
                    const t_date = fmtdt(time.getTime()).date;
                    if (today === t_date) {
                        cacheData.date = today;
                        saveJieqiStealCache(cacheData);
                    }
                    if (cacheData.steal.total >= 10) {
                        isend = true;
                        break;
                    }
                }
                else {
                    const errMsg = stealcheck.direction || '';
                    if (errMsg) {
                        stealStats.failReasons[errMsg] = (stealStats.failReasons[errMsg] || 0) + 1;
                    }
                    if (/上限|已达|不能再偷/.test(errMsg)) {
                        cacheData.steal.total = 10;
                        const knownTotal = cacheData.steal.seed.reduce((a, b) => a + b, 0);
                        cacheData.steal.ext_stolen = Math.max(0, 10 - knownTotal);
                        if (today === fmtdt(time.getTime()).date) {
                            cacheData.date = today;
                            saveJieqiStealCache(cacheData);
                        }
                        isend = true;
                        break;
                    }
                    // 其他错误（如已被偷等），继续尝试下一个作物
                }
            }
            if (isend) {
                break;
            }
            else {
                await delay(s_t);
            }
        }
        const failReasonTexts = Object.keys(stealStats.failReasons).map(reason => reason + 'x' + stealStats.failReasons[reason]);
        if (failReasonTexts.length > 0) {
            logger.warn('[节气偷取] 偷取失败汇总：' + failReasonTexts.join('；'));
        }
        logger.log('[节气偷取] 本轮扫描汇总：好友' + stealStats.friends + '人，成熟节气作物' + stealStats.readyLands + '块，成功偷取' + stealStats.success + '颗');
        // 最终进度日志
        if (cacheData.steal.total >= 10) {
            logger.log(formatStealFullLog(cacheData));
        }
        else {
            const mode = isFallback ? "兜底" : "按策略";
            logger.log("[节气偷取] 本轮" + mode + "偷取结束 → 后稷赐福:" + cacheData.steal.seed[0] +
                "/" + (stealRule[0] || "∞") + ", 神农赐福:" + cacheData.steal.seed[1] + "/" + (stealRule[1] || "∞") +
                ", 羲和赐福:" + cacheData.steal.seed[2] + "/" + (stealRule[2] || "∞") +
                ", 雨师赐福:" + cacheData.steal.seed[3] + "/" + (stealRule[3] || "∞") +
                " | 总计:" + cacheData.steal.total + "/10");
        }
    }
    async function runJieqiStealRound() {
        const today = fmtdt(time.getTime()).date;
        const hour = time.getHours();
        const cacheData = readJieqiStealCache(today);
        if (!player.rule.steal_seed) {
            return { skipped: true, reason: 'disabled' };
        }
        if (cacheData.steal.total >= 10) {
            logger.log(formatStealFullLog(cacheData, '跳过'));
            return { skipped: true, reason: 'limit' };
        }
        if (hour >= 23) {
            logger.log('[节气偷取] 当前时间已过23点，跳过偷取（留时间给订单处理）');
            return { skipped: true, reason: 'late' };
        }
        const infoCheck = await getJieqiStealInfo(2);
        if (!infoCheck.isok)
            return { skipped: true, reason: 'load_failed' };
        const seedList = infoCheck.back?.seedList || [];
        if (seedList.length === 0) {
            logger.warn('[节气偷取] 未获取到节气种子列表，跳过偷取');
            return { skipped: true, reason: 'empty_seed_list' };
        }
        const weekseedIdx = getWeekSeedIndex(seedList);
        const stealConfig = resolveStealConfig(player.rule, weekseedIdx);
        const stealRuleResult = buildStealRule(stealConfig, weekseedIdx);
        if (!Array.isArray(stealRuleResult)) {
            logger.warn(stealRuleResult.error);
            return { skipped: true, reason: 'invalid_rule' };
        }
        const stealRule = stealRuleResult;
        const fallbackHour = player.rule.steal_fallback_hour || 22;
        const isFallback = hour >= fallbackHour;
        if (!isFallback) {
            let allMet = true;
            for (let i = 0; i < 4; i++) {
                if (stealRule[i] > 0 && cacheData.steal.seed[i] < stealRule[i]) {
                    allMet = false;
                    break;
                }
            }
            if (allMet) {
                logStealProgress(cacheData, stealRule, '各品种已达目标，跳过');
                return { skipped: true, reason: 'target_met' };
            }
        }
        else {
            logger.log('[节气偷取] 进入兜底模式（当前时间>=' + fallbackHour + '点），不限品种全力偷取');
        }
        await doStealLoop(cacheData, stealRule, isFallback, today, seedList);
        return { skipped: false };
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
    function parseFriendUins(input) {
        if (!input)
            return [];
        return String(input)
            .replace(/^\D*|\D*$/g, '')
            .split(/\D+/)
            .filter(Boolean)
            .map(Number)
            .filter((item, index, arr) => arr.indexOf(item) === index);
    }
    function pushFriend(list, seen, friend) {
        if (!friend || seen.has(Number(friend.uin)))
            return;
        seen.add(Number(friend.uin));
        list.push(friend);
    }
    function buildFriendScanList({ friendData, friendStatus, friendUins, modes, priorityFriendRaw }) {
        const scanModes = Array.isArray(modes) ? modes : [];
        const list = [];
        const seen = new Set();
        if (scanModes.includes(FRIEND_SCAN_MODE_PRIORITY)) {
            for (const uin of parseFriendUins(priorityFriendRaw)) {
                pushFriend(list, seen, friendData[uin]);
            }
        }
        if (scanModes.includes(FRIEND_SCAN_MODE_OPERABLE)) {
            for (const uin of friendStatus || []) {
                pushFriend(list, seen, friendData[uin]);
            }
        }
        if (scanModes.includes(FRIEND_SCAN_MODE_ALL)) {
            for (const uin of friendUins || []) {
                pushFriend(list, seen, friendData[uin]);
            }
        }
        return list;
    }
    async function getFriendList(sec, options = {}) {
        const friendData = {};
        const friendUids = [];
        const friendUins = [];
        const act = await actpost(sec, '获取农场好友信息', '{!nc}cgi_farm_getFriendList', { mod: 'friend' }, options);
        if (Array.isArray(act)) {
            for (const item of act) {
                friendData[item.uin] = item;
                friendUids.push(item.uId);
                friendUins.push(item.uin);
            }
            return { isok: true, friendData, friendUids, friendUins };
        }
        return { isok: false, friendData, friendUids, friendUins, direction: act?.direction || '' };
    }
    async function getFriendStatus(sec, uins, uids, options = {}) {
        const friendStatus = [];
        const act = await actpost(sec, '获取可操作好友信息', '{!nc}cgi_farm_getstatus_filter', { cmd: 3, friend_uids: uids, friend_uins: uins }, options);
        if (act && 'status' in act) {
            if (!('' in act.status)) {
                for (const item in act.status)
                    friendStatus.push(Number(item));
            }
            return { isok: true, friendStatus };
        }
        return { isok: false, friendStatus, direction: act?.direction || '' };
    }
    async function getFriendFarm(sec, friend) {
        const act = await actpostQuiet(sec, '获取好友' + friend.nickname + '(' + friend.uin + ')的农场信息', '{!nc}cgi_farm_index', { act: 'run', mod: 'user', ownerId: friend.uId });
        if (act && 'farmlandStatus' in act)
            return { isok: true, lands: act.farmlandStatus };
        return { isok: false, lands: [], direction: act?.direction || '' };
    }
    async function scanFriendFarms({ sec = 2, modes, priorityFriendRaw = '' }) {
        const friendCheck = await getFriendList(sec);
        if (!friendCheck.isok || friendCheck.friendUins.length === 0)
            return [];
        const statusCheck = await getFriendStatus(sec, friendCheck.friendUins, friendCheck.friendUids);
        const scanList = buildFriendScanList({
            friendData: friendCheck.friendData,
            friendStatus: statusCheck.friendStatus,
            friendUins: friendCheck.friendUins,
            modes,
            priorityFriendRaw,
        });
        const result = [];
        for (const friend of scanList) {
            if (Number(friend.uin) === Number(player.uin))
                continue;
            const farm = await getFriendFarm(sec, friend);
            if (!farm.isok)
                continue;
            result.push({ friend, lands: farm.lands });
        }
        return result;
    }
}
export function seasonalPanelRows(jieqiModel, cropData, now, skill_map) {
    if (!jieqiModel.loaddata)
        return null;
    const show = {
        sun: jieqiModel.shop_tool.sun || 0,
        jieqidian: jieqiModel.orderinfo.yinyangDian || 0,
        score: jieqiModel.jieqiinfo.score || 0,
        totalspecial: jieqiModel.totalCount,
        finishcount: jieqiModel.orderinfo.finishcount || 0,
        specialcount: jieqiModel.orderinfo.specialcount || 0,
        orderData: [],
        toolData: [],
        skillData: [],
    };
    // 订单数据
    for (let i = 0; i < (jieqiModel.orderinfo.tasks || []).length; i++) {
        const order = jieqiModel.orderinfo.tasks[i];
        let st = 0;
        if (order.abandon == 1) {
            st = Math.max(0, order.abandontime + 900 - now());
        }
        const status_tip = (order.special == 0 ? '普' : '特(' + order.special + ')') + (st > 0 ? '(' + fmtsec(st) + ')' : '');
        show.orderData.push({
            id: i + 1,
            crop: cropData[order.needId]?.name + '(' + order.needId + ')x' + order.needNum,
            status: status_tip,
            ratio: order.sunRatio,
            inventory: jieqiModel.rep_crop[order.needId] || 0,
            reward: (order.rewards || []).map(a => a.name + 'x' + a.num).join(','),
        });
    }
    // 商店数据
    for (let i = 0; i < (jieqiModel.shop_tool.itemList || []).length; i++) {
        const tool = jieqiModel.shop_tool.itemList[i];
        show.toolData.push({ id: i + 1, name: tool.name + 'x' + tool.num, price: tool.price, excnum: tool.buyTimes + '/' + tool.buyTimesLimit });
    }
    // 技能数据（与参考实现一致：按 Object.keys(skillX) 顺序排列、仅显示等级数字）
    for (let i = 0; i < (jieqiModel.skillinfo.skillList || []).length; i++) {
        const skill = jieqiModel.skillinfo.skillList[i];
        const sk_data = skill_map[skill.skillId || skill.id] || [0, '', '', false];
        const tip = sk_data[3] ? sk_data[1].replace('Num', skill.effectValue) : sk_data[1].replace('Num', (skill.effectValue || 0) / 100);
        show.skillData.push({
            id: i + 1,
            name: sk_data[2],
            level: skill.lv || 0,
            buff: tip,
        });
    }
    return show;
}
function fmtsec(t) {
    const hh = Math.floor(t / 3600);
    const mm = Math.floor((t % 3600) / 60);
    const ss = t % 60;
    return addzero(hh) + ':' + addzero(mm) + ':' + addzero(ss);
}
function addzero(t) {
    return Number(t) < 10 ? '0' + Number(t) : t.toString();
}
