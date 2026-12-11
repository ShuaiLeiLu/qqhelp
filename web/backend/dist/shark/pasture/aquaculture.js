import { CAPACITY_LIST, ANIMAL_FOOD_LIST, BOOK_LEVEL_MAP, ANIMAL_SEC_LIST, CANNED_FOOD_LIST, JINGZUAN_LIST, WO_BUILD_OBJ, PENG_BUILD_OBJ } from './tables.js';
export function aquaculture({ player, timestamp, delay, cache, bizUtils, pluginStatus, slog, idList, getAnimalAttr, getAnimalName, getJsonCfg, gateWait }) {
    const P = "养殖";
    const MC = "{!mc}";
    const HAPPY_PENGUIN_ID = 2439;
    const GOLD_SHED_ID = 2001;
    const GOLD_HOUSE_ID = 2002;
    const GOLD_CARD_ID = 249;
    const BOOK_CACHE_KEY = "mgn-aquaculture-illustratedBook";
    function st() { return pluginStatus.pasture.aqua; }
    async function runAquacultureAuto() {
        const rule = player.rule;
        if (!rule.enable_aqua)
            return;
        const s = st();
        if (s.running)
            return;
        const wait = gateWait(s, rule.aq_interval);
        if (wait > 0)
            return;
        s.nextTime = 0;
        s.running = true;
        try {
            await passAqua(s);
            s.ok = true;
            s.direction = '';
        }
        catch (e) {
            s.ok = false;
            s.direction = (e && e.message) || String(e);
            slog(s, `${P}本轮执行异常[${s.direction}]`, true);
        }
        s.lastTime = timestamp();
        s.running = false;
    }
    async function passAqua(s) {
        const rule = player.rule;
        const acted = [];
        const nextCandidates = []; // 各步骤给出的"下次该来的秒数"，取最小值做 nextTime 预约
        // 1. 牧场全量信息
        const index = await actpost(0, `${P}-牧场信息`, `${MC}cgi_enter`, {});
        if (!index || !index.user) {
            slog(s, `${P}牧场信息获取失败[${index && index.direction || '未知错误'}]`, true);
            return;
        }
        // 2. 窝/棚建筑升级（每轮各最多升1级，需牧场等级与金币达标）
        if (rule.aq_upgrade_house || rule.aq_upgrade_shed) {
            await upgradeBuildings(s, index, acted);
        }
        // 3. 补牧草（低于阈值时补到 max(阈值, 牧场VIP持有上限)，先扣背包牧草包再按需购买）
        const vipLv = expiredAfter(player.pasture_vip_expired) ? (Number(player.pasture_vip_level) || 0) : 0;
        const foodCap = ANIMAL_FOOD_LIST[vipLv] || ANIMAL_FOOD_LIST[0];
        const foodMin = Number(rule.aq_food_min) || 0;
        const curFood = Number(index.animalFood) || 0;
        if (foodMin > 0 && curFood < foodMin) {
            await feedFood(s, Math.max(foodMin, foodCap) - curFood, rule.aq_food_buy);
            acted.push('补牧草');
        }
        // 4. 拍蚊子 / 扫便便（无消耗）
        if (rule.aq_clean && Array.isArray(index.badinfo)) {
            for (const bad of index.badinfo) {
                if (!bad || !(Number(bad.num) > 0))
                    continue;
                const ret = await actpost(0, `${P}-清理${bad.type == 1 ? '蚊子' : '便便'}x${bad.num}`, `${MC}cgi_help_pasture`, {
                    type: bad.type, num: bad.num, pos: (Number(bad.type) + 1),
                });
                slog(s, `${P}清理${bad.type == 1 ? '蚊子' : '便便'}x${bad.num}${ret && ret.ecode == 0 ? '成功' : '失败'}`, ret && ret.ecode != 0);
                await delay(1);
            }
        }
        // 5. 科研（窝/棚：收获完成的 → 按选择循环开新科研）
        if ((idList(String(rule.aq_house_research || [])).length || idList(String(rule.aq_shed_research || [])).length)) {
            const researchNext = await passResearch(s, index, acted);
            if (researchNext > 0)
                nextCandidates.push(researchNext);
        }
        // 6. 背包（罐头/动物/牧草包都在这里）
        const backpackList = await getBackpack();
        const animals = Array.isArray(index.animal) ? index.animal : [];
        // 7. 容量与金位上限（容量表 + 图鉴章节/VIP 加成）
        const maxHouse = CAPACITY_LIST[0][index.items && index.items['2'] ? index.items['2'].lv : 0] || 10;
        const maxShed = CAPACITY_LIST[1][index.items && index.items['3'] ? index.items['3'].lv : 0] || 10;
        let maxGoldHouse = 0, maxGoldShed = 0;
        if (Number(index.wo_zj) > 1 || (Number(index.wo_zj) == 1 && Number(index.wo_tj) == 6))
            maxGoldHouse += 1;
        if (Number(index.peng_zj) > 1 || (Number(index.peng_zj) == 1 && Number(index.peng_tj) == 6))
            maxGoldShed += 1;
        if (expiredAfter(player.pasture_vip_expired)) {
            if ((Number(player.pasture_vip_level) || 0) >= 1)
                maxGoldHouse += 1;
            if ((Number(player.pasture_vip_level) || 0) >= 3)
                maxGoldShed += 1;
        }
        const maxes = { maxHouse, maxShed, maxGoldHouse, maxGoldShed };
        // 8. 动物遍历：分类计数 / 罐头加速 / 记录最早成熟时间
        const houseStat = { house: 0, shed: 0, goldHouse: 0, goldShed: 0 };
        let soonestGrow = 0;
        let anyTotalCome = false;
        for (const a of animals) {
            if (Number(a.buyTime) <= 0)
                continue; // 空位
            const attrs = (await getAnimalAttr(a.cId))?.attributes || {};
            if (attrs.house === '棚')
                houseStat.shed += 1;
            else if (attrs.house === '窝')
                houseStat.house += 1;
            else if (attrs.house === '金钻棚')
                houseStat.goldShed += 1;
            else if (attrs.house === '金钻窝')
                houseStat.goldHouse += 1;
            if (Number(a.totalCome) > 0)
                anyTotalCome = true;
            const left = Number(a.growTimeNext) || 0;
            if (left > 0 && (soonestGrow === 0 || left < soonestGrow))
                soonestGrow = left;
            // 罐头加速（每阶段一次；aq_canned_threshold>0 时额外要求剩余≤阈值）
            if (rule.aq_canned && !(a.status == 6 && a.statusNext == 6) && left > 100 && !anyTotalCome) {
                const canKey = `mgn-can-${a.serial}-${a.cId}`;
                const threshold = Number(rule.aq_canned_threshold) || 0;
                if (!cache.get(canKey) && (threshold <= 0 || left <= threshold)) {
                    const cut = await feedCannedOnce(s, a, backpackList);
                    cache.set(canKey, true, 'now', Math.max(1, left - cut));
                    if (cut > 0)
                        acted.push('罐头加速');
                }
            }
        }
        // 9. 生产 / 收获幼崽 / 一键全收（有待生产的先生产，有已落地的直接收幼崽）
        let needCubHarvest = false;
        let needAllAccept = false;
        let needProduce = false;
        for (const a of animals) {
            if (a.status == 3 && a.statusNext == 6)
                needProduce = true;
            if (a.status == 6 && a.statusNext == 6)
                needAllAccept = true;
        }
        if (needProduce) {
            const ret = await actpost(0, `${P}-一键生产`, `${MC}cgi_post_product`, { serial: '-1' });
            if (ret && ret.ecode == 1) {
                slog(s, `${P}抓动物去生产成功(+经验${ret.addExp || 0})`);
                acted.push('生产');
                await delay(16); // 产物约16秒落地
            }
            needCubHarvest = true;
        }
        else if (anyTotalCome) {
            needCubHarvest = true;
        }
        if (needCubHarvest) {
            const ret = await actpost(0, `${P}-收获幼崽`, `${MC}cgi_harvest_product`, { type: '-1', harvesttype: '1' });
            if (ret && Array.isArray(ret[2])) {
                const drops = [];
                for (const [cId, num] of ret[2])
                    drops.push(`${await getAnimalName(cId)}x${num}`);
                slog(s, `${P}收获幼崽完成(+经验${ret[0] || 0}${drops.length ? '，' + drops.join(' ') : ''})`);
                acted.push('收获');
            }
            await delay(1);
        }
        if (needAllAccept) {
            const ret = await actpost(0, `${P}-一键全收`, `${MC}cgi_harvest_product`, {});
            if (ret && Array.isArray(ret)) {
                const drops = [];
                for (const [cId, num] of (ret[4] || [])) {
                    drops.push(`${await getAnimalName(cId)}x${num}`);
                    const attrs = (await getAnimalAttr(cId))?.attributes || {};
                    if (attrs.house === '窝')
                        houseStat.house = Math.max(0, houseStat.house - Number(num));
                    else if (attrs.house === '棚')
                        houseStat.shed = Math.max(0, houseStat.shed - Number(num));
                }
                slog(s, `${P}全收完成(+经验${ret[0] || 0}${drops.length ? '，收获 ' + drops.join(' ') : ''})`);
                acted.push('收获');
            }
            else {
                slog(s, `${P}全收失败[${(ret && ret.direction) || '未知错误'}]`, true);
            }
            await delay(1);
        }
        if (soonestGrow > 0)
            nextCandidates.push(soonestGrow + 30); // 最早成熟后 30s 回来收（无成长中动物则不预约）
        // 10. 放养补位（按优先级：欢心企鹅 → 图鉴兑换 → 普通动物）
        const needHouse = maxHouse - houseStat.house;
        const needShed = maxShed - houseStat.shed;
        if (needHouse > 0 || needShed > 0) {
            const space = { houseNum: houseStat.house, shedNum: houseStat.shed };
            const steps = {
                1: () => releasePenguin(s, backpackList, space, maxes, acted),
                2: () => releaseBookAnimals(s, index, backpackList, space, maxes, acted),
                3: () => releaseNormal(s, backpackList, space, maxes, acted),
            };
            const prio = Array.isArray(rule.aq_animal_priority) && rule.aq_animal_priority.length === 3
                ? rule.aq_animal_priority.map(Number) : [1, 2, 3];
            for (const step of prio) {
                if (steps[step])
                    await steps[step]();
            }
        }
        // 11. 金钻动物补位（买足差额再投放）
        if (rule.aq_gold_animal && (houseStat.goldHouse < maxGoldHouse || houseStat.goldShed < maxGoldShed)) {
            if (houseStat.goldShed < maxGoldShed)
                await buyAndRelease(s, GOLD_SHED_ID, maxGoldShed - houseStat.goldShed, backpackList, acted);
            if (houseStat.goldHouse < maxGoldHouse)
                await buyAndRelease(s, GOLD_HOUSE_ID, maxGoldHouse - houseStat.goldHouse, backpackList, acted);
        }
        // 12. 金钻兑换（cgi_new_handbox act:exchange）
        const jzTypes = (rule.aq_jingzuan || []).map(Number);
        if (jzTypes.length) {
            for (const type of jzTypes) {
                const name = (JINGZUAN_LIST.find((i) => i.type === type) || {}).name || `type${type}`;
                const ret = await actpost(0, `${P}-金钻兑换${name}`, `${MC}cgi_new_handbox`, { act: 'exchange', type: Number(type) });
                if (ret && ret.ecode == 0) {
                    slog(s, `${P}金钻兑换${name}成功`);
                    acted.push('金钻兑换');
                }
                else {
                    slog(s, `${P}金钻兑换${name}结束[${(ret && (ret.direction || ret.errorContent)) || '不可兑'}]`);
                    break;
                }
                await delay(2);
            }
        }
        // 13. 福袋（{!nc}cgi_farm_get_virtualtools → cgi_pasture_altas_fudai type=id-350）
        const bagIds = idList(rule.aq_lucky_bag);
        if (bagIds.length && soonestGrow >= 100) {
            const tools = await actpost(0, `${P}-道具列表`, '{!nc}cgi_farm_get_virtualtools', { appid: 358 });
            for (const tool of (tools && tools.virtualtool) || []) {
                if (!bagIds.includes(Number(tool.id)) || !(Number(tool.num) > 0))
                    continue;
                const ret = await actpost(0, `${P}-开${tool.name}x${tool.num}`, `${MC}cgi_pasture_altas_fudai`, { num: tool.num, type: Number(tool.id) - 350 });
                if (ret && ret.ecode == 0) {
                    const counts = {};
                    for (const r of (Array.isArray(ret.reward_id) ? ret.reward_id : [])) {
                        const k = String(r.id);
                        counts[k] = (counts[k] || 0) + 1;
                    }
                    const drops = [];
                    for (const k in counts)
                        drops.push(`${await getAnimalName(k)}x${counts[k]}`);
                    slog(s, `${P}开启${tool.name}x${tool.num}，获得[${drops.join(' ') || '空'}]`);
                    acted.push('开福袋');
                }
                else {
                    slog(s, `${P}开${tool.name}失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`, true);
                }
                await delay(2);
            }
        }
        // 14. 使用道具 + 黄金卡（含黄金卡生效期的罐头贪心秒熟）
        const goldenNext = await passPropsAndGoldenCard(s, index, backpackList, acted);
        if (goldenNext > 0)
            nextCandidates.push(goldenNext);
        // 15. 图鉴奖励领取（点亮/星级礼包）
        if (rule.aq_claim_book && soonestGrow >= 100) {
            try {
                await claimBookRewards(s, index, acted);
            }
            catch (e) {
                slog(s, `${P}图鉴奖励领取异常[${(e && e.message) || e}]`, true);
            }
        }
        // 16. nextTime 预约：最早成熟 / 科研完成 / 黄金卡复查 的最小值
        const due = nextCandidates.filter((v) => v > 0);
        if (due.length) {
            const intervalSec = (Number(rule.aq_interval) || 10) * 60;
            const earliest = Math.min(...due);
            if (earliest < intervalSec)
                s.nextTime = timestamp() + Math.max(20, earliest);
        }
        s.summary = acted.length
            ? `本轮：${[...new Set(acted)].join('，')}`
            : `本轮无动作（牧草${index.animalFood}，动物${houseStat.house + houseStat.shed + houseStat.goldHouse + houseStat.goldShed}只）`;
    }
    async function upgradeBuildings(s, index, acted) {
        const rule = player.rule;
        const userLv = Number(index.user && index.user.lv) || 0;
        const money = Number(index.user && index.user.money) || 0;
        const upOnce = async (type, objList, itemKey, enabled, houseName) => {
            if (!enabled)
                return;
            const curLv = Number(index.items && index.items[itemKey] ? index.items[itemKey].lv : 0) || 0;
            const next = objList.find((a) => Number(a.Blv) === curLv + 1);
            if (!next)
                return; // 已满级
            if (Number(next.NeedMcLv) > userLv)
                return; // 牧场等级不足
            if (Number(next.Money) * 10000 > money)
                return; // 金币不足
            const res = await actpost(0, `${P}-升级${houseName}建筑`, `${MC}cgi_up_animalhouse`, { newitem: '1', pays: '3', type });
            if (res && res.ecode === 0) {
                slog(s, `${P}自动升级${houseName}建筑 lv${curLv}→${curLv + 1}`);
                acted.push(`升${houseName}`);
            }
            else {
                slog(s, `${P}升级${houseName}建筑失败[${(res && (res.direction || res.ecode)) || '未知错误'}]`);
            }
            await delay(1);
        };
        await upOnce(1, WO_BUILD_OBJ, '2', rule.aq_upgrade_house, '窝');
        await upOnce(2, PENG_BUILD_OBJ, '3', rule.aq_upgrade_shed, '棚');
    }
    async function feedFood(s, lack, allowBuy) {
        let addNum = Math.ceil(lack);
        if (addNum <= 0)
            return;
        const backpackList = await getBackpack();
        const bag = backpackList.find((i) => Number(i.tId) === 40 && Number(i.amount) > 0);
        if (bag) {
            const use = Math.min(Number(bag.amount), addNum);
            await actpost(0, `${P}-使用牧草包x${use}`, `${MC}cgi_feed_food`, { foodnum: use, type: 0 });
            addNum -= use;
            slog(s, `${P}使用牧草包x${use}`);
        }
        if (addNum > 0 && allowBuy) {
            const buy = await actpost(0, `${P}-购买牧草x${addNum}`, `${MC}cgi_buy_food`, { foodnum: addNum, tId: 1 });
            if (buy && buy.ecode != 0) {
                slog(s, `${P}购买牧草失败[${buy.direction || '未知错误'}]`, true);
                return;
            }
        }
        while (addNum > 0) {
            const once = Math.min(999, addNum);
            const ret = await actpost(0, `${P}-添加牧草x${once}`, `${MC}cgi_feed_food`, { foodnum: once, type: 0 });
            if (ret && ret.ecode != 0) {
                slog(s, `${P}添加牧草失败[${ret.direction || '未知错误'}]`, true);
                break;
            }
            addNum -= once;
            await delay(2);
        }
        if (addNum <= 0)
            slog(s, `${P}补牧草完成`);
    }
    async function feedCannedOnce(s, animal, backpackList) {
        const rule = player.rule;
        const left = Number(animal.growTimeNext) || 0;
        // 范围过滤：只图鉴动物 / 指定动物
        if (rule.aq_canned_book_only) {
            const handbook = await getHandbook();
            if (handbook && handbook.indexOf(`"animal_id":${animal.cId}`) === -1)
                return 0;
        }
        const specified = idList(rule.aq_canned_ids);
        if (specified.length && !specified.includes(Number(animal.cId)))
            return 0;
        // 选罐头：指定 tId 或自动挑（能覆盖剩余时间的最小罐头，否则存量最大的罐头）
        const stock = CANNED_FOOD_LIST
            .map((f) => {
            const item = backpackList.find((b) => Number(b.tId) === f.tId);
            return { ...f, amount: item ? Number(item.amount) : 0 };
        })
            .filter((f) => f.amount > 0);
        if (!stock.length)
            return 0;
        let can = null;
        const pickTid = Number(rule.aq_canned_id) || 0;
        if (pickTid > 0) {
            can = stock.find((f) => f.tId === pickTid) || null;
        }
        else {
            const fit = stock.filter((f) => f.time <= left).sort((a, b) => b.time - a.time);
            can = fit[0] || stock.sort((a, b) => b.time - a.time)[0];
        }
        if (!can)
            return 0;
        const ret = await actpost(0, `${P}为序号${animal.serial}动物使用${can.tName}`, `${MC}cgi_feedcan`, {
            tid: can.tId, serial: animal.serial, num: 1,
        });
        if (ret && ret.ecode == 0) {
            can.amount -= 1;
            const item = backpackList.find((b) => Number(b.tId) === can.tId);
            if (item)
                item.amount = Number(item.amount) - 1;
            slog(s, `${P}序号${animal.serial}使用${can.tName}成功，减少${ret.increase || '?'}秒`);
            return Number(ret.increase) || can.time;
        }
        // -50013=本阶段单次罐头名额已用：不重试
        slog(s, `${P}序号${animal.serial}罐头失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`);
        return 0;
    }
    async function passResearch(s, index, acted) {
        const rule = player.rule;
        const houseIds = Array.isArray(rule.aq_house_research) ? rule.aq_house_research.map(Number) : [];
        const shedIds = Array.isArray(rule.aq_shed_research) ? rule.aq_shed_research.map(Number) : [];
        const ext = index.researchext || {};
        const shedlv = Number(index.items && index.items['3'] ? index.items['3'].lv : 0);
        const denlv = Number(index.items && index.items['2'] ? index.items['2'].lv : 0);
        let soonest = 0;
        const runOne = async (slots, ids, target, label) => {
            if (!Array.isArray(slots) || !slots.length || !ids.length)
                return;
            for (let i = 0; i < slots.length; i++) {
                const slot = slots[i] || {};
                if (Number(slot.animalid) > 0 && Number(slot.endtime) > 0) {
                    if (Number(slot.endtime) <= timestamp()) {
                        await harvestResearch(shedlv, denlv, target, label);
                    }
                    else {
                        const wait = Number(slot.endtime) - timestamp();
                        if (soonest === 0 || wait < soonest)
                            soonest = wait;
                        continue;
                    }
                }
                // 位置循环使用第 i % 数量 个动物
                await startResearch(s, ids[i % ids.length], target, i, label, acted);
                await delay(1);
            }
        };
        await runOne(ext.den, houseIds, 0, '窝');
        await runOne(ext.shed, shedIds, 1, '棚');
        return soonest;
    }
    async function harvestResearch(shedlv, denlv, target, label) {
        const ret = await actpost(0, `${P}-收获${label}科研`, `${MC}cgi_pasture_research`, {
            action: 1, aid: 0, index: 0, target, shedlv, denlv,
        });
        if (ret && ret.ecode == 0) {
            for (const a of (Array.isArray(ret.animals) ? ret.animals : [])) {
                await getAnimalName(a.id);
            }
            // 原包 0.0.1 在解析掉落后读取未绑定的日志参数 s，外层据此结束本轮养殖。
            throw new ReferenceError('s is not defined');
        }
        return ret;
    }
    async function startResearch(s, aid, target, pos, label, acted) {
        const ret = await actpost(0, `${P}-${label}位${pos + 1}开科研`, `${MC}cgi_pasture_research`, {
            action: 0, aid, index: pos, target,
        });
        if (ret && ret.ecode == 0) {
            slog(s, `${P}${label}位${pos + 1}科研${await getAnimalName(aid)}成功`);
            acted.push('科研');
        }
        else {
            slog(s, `${P}${label}科研失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`);
        }
        return ret;
    }
    async function releasePenguin(s, backpackList, space, maxes, acted) {
        const rule = player.rule;
        if (!rule.aq_happy_penguin)
            return;
        const penguin = backpackList.find((i) => Number(i.tId) === HAPPY_PENGUIN_ID && Number(i.amount) > 0);
        const need = maxes.maxHouse - space.houseNum;
        if (!penguin || need <= 0)
            return;
        const num = Math.min(Number(penguin.amount), need);
        if (await releaseOneKind(s, HAPPY_PENGUIN_ID, num)) {
            space.houseNum += num;
            penguin.amount -= num;
            acted.push('欢心企鹅');
        }
    }
    async function releaseNormal(s, backpackList, space, maxes, acted) {
        const rule = player.rule;
        if (!rule.aq_release)
            return;
        const mode = Number(rule.aq_animals) || 0;
        // 模式2=指定动物（不足自动购买）
        if (mode === 2) {
            if (maxes.maxShed - space.shedNum > 0 && Number(rule.aq_shed_id) > 0) {
                const need = maxes.maxShed - space.shedNum;
                const have = Number((backpackList.find((i) => Number(i.tId) === Number(rule.aq_shed_id)) || {}).amount) || 0;
                if (have < need)
                    await buyAnimal(s, Number(rule.aq_shed_id), need - have, backpackList);
                if (await releaseOneKind(s, Number(rule.aq_shed_id), need))
                    space.shedNum += need;
            }
            if (maxes.maxHouse - space.houseNum > 0 && Number(rule.aq_house_id) > 0) {
                const need = maxes.maxHouse - space.houseNum;
                const have = Number((backpackList.find((i) => Number(i.tId) === Number(rule.aq_house_id)) || {}).amount) || 0;
                if (have < need)
                    await buyAnimal(s, Number(rule.aq_house_id), need - have, backpackList);
                if (await releaseOneKind(s, Number(rule.aq_house_id), need))
                    space.houseNum += need;
            }
            acted.push('放养');
            return;
        }
        // 其余模式：背包动物排序后投放（0=背包顺序 1=库存多 3=库存少 4=等级高 5=等级低）
        const priority = idList(rule.aq_release_ids);
        const list = backpackList.filter((i) => i.type === 9 && Number(i.amount) > 0);
        if (!list.length)
            return;
        if (mode === 1)
            list.sort((a, b) => Number(b.amount) - Number(a.amount));
        else if (mode === 3)
            list.sort((a, b) => Number(a.amount) - Number(b.amount));
        else if (mode === 4)
            list.sort((a, b) => Number(b.lv || 0) - Number(a.lv || 0));
        else if (mode === 5)
            list.sort((a, b) => Number(a.lv || 0) - Number(b.lv || 0));
        else if (priority.length) {
            list.sort((a, b) => {
                const ia = priority.indexOf(Number(a.tId));
                const ib = priority.indexOf(Number(b.tId));
                return (ia === -1 ? 999 : ia) - (ib === -1 ? 999 : ib);
            });
        }
        let released = 0;
        for (const item of list) {
            if (space.houseNum >= maxes.maxHouse && space.shedNum >= maxes.maxShed)
                break;
            if (Number(item.amount) <= 0)
                continue;
            const attrs = (await getAnimalAttr(item.tId))?.attributes || {};
            let need = 0;
            if (attrs.house === '窝' && space.houseNum < maxes.maxHouse)
                need = Math.min(Number(item.amount), maxes.maxHouse - space.houseNum);
            else if (attrs.house === '棚' && space.shedNum < maxes.maxShed)
                need = Math.min(Number(item.amount), maxes.maxShed - space.shedNum);
            if (need <= 0)
                continue;
            if (await releaseOneKind(s, Number(item.tId), need)) {
                space.houseNum += attrs.house === '窝' ? need : 0;
                space.shedNum += attrs.house === '棚' ? need : 0;
                item.amount -= need;
                released += need;
            }
            await delay(2);
        }
        if (released > 0)
            acted.push(`放养x${released}`);
        else
            slog(s, `${P}想放养但背包没有匹配的动物`);
    }
    async function releaseBookAnimals(s, index, backpackList, space, maxes, acted) {
        const rule = player.rule;
        const houseOpt = String(rule.aq_book_house || '');
        const shedOpt = String(rule.aq_book_shed || '');
        if (!houseOpt && !shedOpt)
            return;
        const book = await buildIllustratedBook(index);
        if (!book) {
            slog(s, `${P}图鉴数据构建失败，本轮跳过图鉴放养`, true);
            return;
        }
        if (houseOpt)
            await autoExchangeBook(s, book, 1, houseOpt, backpackList, space, maxes, acted);
        if (shedOpt)
            await autoExchangeBook(s, book, 2, shedOpt, backpackList, space, maxes, acted);
    }
    async function autoExchangeBook(s, book, type, ruleOption, backpackList, space, maxes, acted) {
        const rule = player.rule;
        const isHouse = type === 1;
        let needNum = isHouse ? maxes.maxHouse - space.houseNum : maxes.maxShed - space.shedNum;
        // 模式7：背包里已点亮的图鉴动物直接放
        if (ruleOption === '7') {
            if (needNum <= 0)
                return;
            const handbook = await getHandbook();
            const list = backpackList.filter((i) => i.type === 9 && Number(i.amount) > 0);
            for (const item of list) {
                if (needNum <= 0)
                    break;
                const attrs = (await getAnimalAttr(item.tId))?.attributes || {};
                if (attrs.house !== (isHouse ? '窝' : '棚'))
                    continue;
                if (handbook && handbook.indexOf(`"animal_id":${item.tId}`) === -1)
                    continue;
                const num = Math.min(needNum, Number(item.amount));
                if (await releaseOneKind(s, Number(item.tId), num)) {
                    needNum -= num;
                    if (isHouse)
                        space.houseNum += num;
                    else
                        space.shedNum += num;
                    item.amount -= num;
                    acted.push('图鉴放养');
                }
                await delay(1);
            }
            return;
        }
        // 材料（cgi_new_handbox act:index）
        const handbox = await actpost(0, `${P}-图鉴材料`, `${MC}cgi_new_handbox`, { act: 'index', uin: player.uin, uid: player.uid });
        let mats = {
            blue_mn: Number(handbox.blue_mn) || 0, blue_zs: Number(handbox.blue_zs) || 0,
            green_mn: Number(handbox.green_mn) || 0, red_mn: Number(handbox.red_mn) || 0, red_zs: Number(handbox.red_zs) || 0,
        };
        slog(s, `${P}图鉴材料：蓝玛瑙${mats.blue_mn} 蓝钻石${mats.blue_zs} 绿玛瑙${mats.green_mn} 红玛瑙${mats.red_mn} 红钻石${mats.red_zs}`);
        // 分组（章节-小节）并排序
        const groupedKeys = {};
        for (const key in book) {
            const [keyType, zjIndex, cjIndex] = key.split('-');
            if (parseInt(keyType) !== type)
                continue;
            const gk = `${zjIndex}-${cjIndex}`;
            (groupedKeys[gk] = groupedKeys[gk] || []).push(key);
        }
        const sortedGroups = Object.keys(groupedKeys).sort((a, b) => {
            const [az, ac] = a.split('-').map(Number);
            const [bz, bc] = b.split('-').map(Number);
            return az !== bz ? az - bz : ac - bc;
        });
        const needTotal = () => (isHouse ? maxes.maxHouse - space.houseNum : maxes.maxShed - space.shedNum);
        for (const gk of sortedGroups) {
            if (needTotal() <= 0) {
                slog(s, `${P}没有更多可用${isHouse ? '窝' : '棚'}位，停止图鉴兑换`);
                return;
            }
            // 三星指定章节模式（3-6）只处理目标章节
            if (['3', '4', '5', '6'].includes(ruleOption)) {
                const chapterMap = { 3: 1, 4: 2, 5: 3, 6: 4 };
                if (parseInt(gk.split('-')[0]) !== chapterMap[ruleOption])
                    continue;
            }
            let keys = groupedKeys[gk];
            if (!['3', '4', '5', '6'].includes(ruleOption)) {
                // 点亮/全三星模式按 c→b→a→s
                const levelOrder = { c: 0, b: 1, a: 2, s: 3 };
                keys = [...keys].sort((a, b) => levelOrder[a.split('-')[3]] - levelOrder[b.split('-')[3]]);
            }
            let exitGroup = false;
            for (const key of keys) {
                const keyData = book[key];
                const [keyType, zjIndex, cjIndex, level] = key.split('-');
                for (const animal of keyData.list) {
                    const { animal_id, harvest, release } = animal;
                    const needMats = {
                        blue_mn: Number(animal.blue_mn) || 0, blue_zs: Number(animal.blue_zs) || 0,
                        green_mn: Number(animal.green_mn) || 0, red_mn: Number(animal.red_mn) || 0, red_zs: Number(animal.red_zs) || 0,
                    };
                    // 绿色玛瑙不足自动兑换（金钻）
                    if (mats.green_mn < needMats.green_mn && rule.aq_green_mn) {
                        const deficit = needMats.green_mn - mats.green_mn;
                        const res = await actpost(0, `${P}-兑换绿色玛瑙x${deficit}`, `${MC}cgi_new_handbox`, { act: 'gold_buy', num: deficit });
                        if (res && res.ecode == 0) {
                            mats.green_mn += deficit;
                            slog(s, `${P}自动兑换绿色玛瑙x${deficit}成功`);
                        }
                    }
                    const matsOk = mats.blue_mn >= needMats.blue_mn && mats.blue_zs >= needMats.blue_zs
                        && mats.green_mn >= needMats.green_mn && mats.red_mn >= needMats.red_mn && mats.red_zs >= needMats.red_zs;
                    // 点亮模式：遇到未点亮且材料不足的图鉴直接退出
                    if (ruleOption === '1' && !keyData.islightUp && !matsOk) {
                        slog(s, `${P}点亮模式遇到材料不足的图鉴，停止兑换`);
                        return;
                    }
                    if (!matsOk) {
                        exitGroup = true;
                        break;
                    }
                    if (ruleOption === '1' && !keyData.islightUp)
                        exitGroup = true;
                    // 判断是否需要获取该动物
                    const backpackCount = Number((backpackList.find((i) => i.type === 9 && Number(i.tId) === Number(animal_id)) || {}).amount) || 0;
                    let needAnimal = false;
                    let needCnt = 1;
                    if (ruleOption === '1') {
                        needAnimal = harvest + release === 0;
                    }
                    else {
                        needAnimal = harvest + release < 10;
                        needCnt = Math.max(1, Math.min(10 - harvest - release, needTotal()));
                    }
                    if (!needAnimal)
                        continue;
                    let released = 0;
                    // 1. 先放背包里的
                    if (backpackCount > 0) {
                        const rel = Math.min(needCnt, needTotal(), backpackCount);
                        if (rel > 0 && await releaseOneKind(s, Number(animal_id), rel)) {
                            released = rel;
                            needCnt -= rel;
                            const item = backpackList.find((i) => i.type === 9 && Number(i.tId) === Number(animal_id));
                            if (item)
                                item.amount -= rel;
                        }
                    }
                    // 2. 不够则兑换
                    let exchanged = 0;
                    for (let i = 0; i < needCnt; i++) {
                        const ok = await exchangeBookAnimal(zjIndex, cjIndex, animal_id, type, BOOK_LEVEL_MAP[level] || 4, s);
                        if (!ok) {
                            exitGroup = true;
                            break;
                        }
                        exchanged++;
                        mats.blue_mn -= needMats.blue_mn;
                        mats.blue_zs -= needMats.blue_zs;
                        mats.green_mn -= needMats.green_mn;
                        mats.red_mn -= needMats.red_mn;
                        mats.red_zs -= needMats.red_zs;
                    }
                    if (exchanged > 0) {
                        const item = backpackList.find((i) => i.type === 9 && Number(i.tId) === Number(animal_id));
                        if (item)
                            item.amount += exchanged;
                        else
                            backpackList.push({ tId: Number(animal_id), amount: exchanged, type: 9 });
                        const rel = Math.min(exchanged, needTotal());
                        if (rel > 0 && await releaseOneKind(s, Number(animal_id), rel))
                            released += rel;
                    }
                    if (released > 0) {
                        if (isHouse)
                            space.houseNum += released;
                        else
                            space.shedNum += released;
                        acted.push('图鉴兑换');
                    }
                    await delay(1);
                    if (needTotal() <= 0) {
                        slog(s, `${P}没有更多可用${isHouse ? '窝' : '棚'}位，停止图鉴兑换`);
                        return;
                    }
                }
                await delay(1);
                if (exitGroup)
                    break;
            }
            // 点亮/全三星模式：当前组未全部点亮则不处理后续组
            if (['1', '2'].includes(ruleOption)) {
                let allLightUp = keys.every((k) => book[k] && book[k].islightUp);
                if (!allLightUp)
                    break;
            }
        }
    }
    async function buildIllustratedBook(index) {
        const cached = cache.get(BOOK_CACHE_KEY);
        const historyData = await actpost(0, `${P}-收获史`, `${MC}cgi_get_rep_history`, {});
        const historyMap = {};
        if (Array.isArray(historyData)) {
            for (const item of historyData)
                historyMap[item.cId] = item.harvest;
        }
        const releaseMap = {};
        for (const a of (Array.isArray(index.animal) ? index.animal : [])) {
            releaseMap[a.cId] = (releaseMap[a.cId] || 0) + 1;
        }
        if (cached) {
            const book = JSON.parse(JSON.stringify(cached));
            for (const key in book) {
                for (const animal of book[key].list) {
                    animal.harvest = historyMap[animal.animal_id + 10000] || 0;
                    animal.release = releaseMap[animal.animal_id] || 0;
                }
                book[key].islightUp = book[key].list.every((i) => i.harvest > 0);
                book[key].isMaxLv = book[key].list.every((i) => i.harvest >= 10);
            }
            cache.set(BOOK_CACHE_KEY, book, 'forever');
            return book;
        }
        const handbook = (await getHandbook()) || [];
        // 0.0.1 遍历序列化结果的每个字符，字符上没有章节字段。
        const secOrder = { c_animal_sec: 0, b_animal_sec: 1, a_animal_sec: 2, s_animal_sec: 3 };
        const sorted = (typeof handbook === 'string' ? [] : [...handbook]).sort((a, b) => {
            if (a.type !== b.type)
                return a.type - b.type;
            if (a.zj_index !== b.zj_index)
                return a.zj_index - b.zj_index;
            return a.cj_index - b.cj_index;
        });
        const result = {};
        for (const chapter of sorted) {
            const secTypes = [...ANIMAL_SEC_LIST].sort((a, b) => secOrder[a] - secOrder[b]);
            for (const secType of secTypes) {
                if (!Array.isArray(chapter[secType]) || !chapter[secType].length)
                    continue;
                const prefix = secType.charAt(0);
                const key = `${chapter.type}-${chapter.zj_index}-${chapter.cj_index}-${prefix}`;
                result[key] = { islightUp: false, isMaxLv: false, list: [] };
                for (const animal of chapter[secType]) {
                    result[key].list.push({
                        animal_id: animal.animal_id,
                        animal_name: await getAnimalName(animal.animal_id),
                        blue_mn: animal.blue_mn, blue_zs: animal.blue_zs,
                        green_mn: animal.green_mn, red_mn: animal.red_mn, red_zs: animal.red_zs,
                        harvest: historyMap[animal.animal_id + 10000] || 0,
                        release: releaseMap[animal.animal_id] || 0,
                    });
                }
                result[key].islightUp = result[key].list.every((i) => i.harvest > 0);
                result[key].isMaxLv = result[key].list.every((i) => i.harvest >= 10);
            }
        }
        cache.set(BOOK_CACHE_KEY, result, 'forever');
        return result;
    }
    async function getHandbook() {
        try {
            const raw = await getJsonCfg('MCiniQZoneConfig', 'handbook');
            return Array.isArray(raw) ? JSON.stringify(raw) : raw;
        }
        catch (e) {
            return null;
        }
    }
    async function exchangeBookAnimal(zj_index, tj_index, cId, type, level, s) {
        let zjIndex = Number(zj_index);
        let tjIndex = Number(tj_index);
        if (tjIndex === 1) {
            tjIndex = 6;
            zjIndex--;
        }
        else
            tjIndex--;
        await request({
            name: '', url: `${MC}cgi_new_handbox`,
            data: { act: 'dian', zj_index: zjIndex, tj_index: tjIndex, type, uIdx: player.uid, version: player.version, appid: 358 },
        });
        const cName = await getAnimalName(cId);
        const exchange = await actpost(0, `${P}-图鉴兑换${cName}`, `${MC}cgi_new_handbox`, {
            act: 'dui', zj_index, tj_index, id: cId, type, level, uIdx: player.uid, version: player.version, appid: 358,
        });
        if (exchange && exchange.ecode == 0) {
            slog(s, `${P}图鉴兑换${cName}成功`);
            let freeCnt = Number(exchange.free_cnt) || 0;
            while (freeCnt > 0) {
                const open = await actpost(0, `${P}-图鉴翻牌`, `${MC}cgi_new_handbox`, { act: 'pai_open', type: 1 });
                if (open && open.ecode == 0)
                    slog(s, `${P}图鉴翻牌获得[${JSON.stringify(open.pkg || open.name || '')}]`);
                freeCnt--;
                await delay(1);
            }
            return true;
        }
        slog(s, `${P}图鉴兑换${cName}失败[${(exchange && (exchange.direction || exchange.errorContent)) || '未知错误'}]`);
        return false;
    }
    async function claimBookRewards(s, index, acted) {
        const book = await buildIllustratedBook(index);
        if (!book)
            return;
        const handbox = await actpost(0, `${P}-图鉴奖励状态`, `${MC}cgi_new_handbox`, { act: 'index', uin: player.uin, uid: player.uid });
        const grouped = {};
        for (const key in book) {
            const [type, zjIndex, tjIndex] = key.split('-');
            const gk = `${type}-${zjIndex}-${tjIndex}`;
            if (!grouped[gk])
                grouped[gk] = { type: parseInt(type), zjIndex: parseInt(zjIndex), tjIndex: parseInt(tjIndex), animals: [] };
            grouped[gk].animals.push(...book[key].list);
        }
        for (const gk in grouped) {
            const group = grouped[gk];
            const count = group.animals.filter((a) => a.harvest >= 1).length;
            let stars = 0;
            for (const a of group.animals) {
                if (a.harvest >= 10)
                    stars += 3;
                else if (a.harvest >= 8)
                    stars += 2;
                else if (a.harvest >= 5)
                    stars += 1;
            }
            // 点亮礼包：3/5/10 只，bits=2^(j+1)-1
            for (const [j, need] of [3, 5, 10].entries()) {
                if (count >= need && notClaimedYet(handbox, group, Math.pow(2, j + 1) - 1, 'tj_pack_bits')) {
                    await claimReward(group, j + 1, group.type, 2, s, acted);
                }
            }
            for (const [j, need] of [10, 20, 30].entries()) {
                if (stars >= need && notClaimedYet(handbox, group, Math.pow(2, j + 1) - 1, 'tj_star_bits')) {
                    await claimReward(group, j + 1, group.type, 1, s, acted);
                }
            }
        }
    }
    function notClaimedYet(handbox, group, bits, fieldName) {
        const list = handbox && handbox[fieldName];
        if (Array.isArray(list) && list.length) {
            return !list.find((i) => i.zj_index == group.zjIndex && i.tj_index == group.tjIndex && i.type == group.type && i.bits >= bits);
        }
        return true;
    }
    async function claimReward(group, id, type, giftType, s, acted) {
        const label = `${giftType === 1 ? '窝' : '棚'}图鉴章节${group.zjIndex}小节${group.tjIndex}${giftType === 2 ? '星级' : '点亮'}[${id}]奖励`;
        const ret = await actpost(0, `${P}-领取${label}`, `${MC}cgi_new_handbox`, {
            act: 'get_tj_pack', zj_index: group.zjIndex, gift_type: giftType, tj_index: group.tjIndex, id, type,
        });
        if (ret && ret.ecode == 0) {
            slog(s, `${P}领取${label}成功`);
            acted.push('图鉴奖励');
        }
        else {
            slog(s, `${P}领取${label}失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`);
        }
    }
    async function passPropsAndGoldenCard(s, index, backpackList, acted) {
        const rule = player.rule;
        const propIds = (Array.isArray(rule.aq_props) ? rule.aq_props : []).map(Number);
        const goldenEnabled = !!rule.aq_gold_card;
        const matureEnabled = !!rule.aq_gold_card_mature;
        if (!propIds.length && !goldenEnabled && !matureEnabled)
            return 0;
        // 黄金卡真实过期时间（index.c249）
        let goldenExpiry = Number(index.c249) || 0;
        const toolsRet = await actpost(0, `${P}-道具列表`, '{!nc}cgi_farm_get_virtualtools', { appid: 358 });
        const tools = (toolsRet && toolsRet.ecode == 0 && Array.isArray(toolsRet.virtualtool)) ? toolsRet.virtualtool : [];
        for (const tool of tools) {
            const tid = Number(tool.id);
            if (!(Number(tool.num) > 0))
                continue;
            if (propIds.includes(tid) && !(goldenEnabled && tid === GOLD_CARD_ID)) {
                const ret = await actpost(0, `${P}-使用${tool.name}x${tool.num}`, '{!nc}cgi_farm_virtualtool_exchange', { num: tool.num, id: tid, appid: 358 });
                if (ret && ret.ecode == 0) {
                    slog(s, `${P}使用${tool.name}x${tool.num}成功`);
                    acted.push('用道具');
                }
                await delay(2);
            }
            else if (goldenEnabled && tid === GOLD_CARD_ID) {
                if (goldenExpiry > timestamp()) {
                    slog(s, `${P}黄金卡生效中，跳过使用`);
                    continue;
                }
                const minCount = Number(rule.aq_gold_card_min) || 0;
                if (Number(tool.num) > minCount) {
                    const ret = await actpost(0, `${P}-使用${tool.name}x1`, '{!nc}cgi_farm_virtualtool_exchange', { num: 1, id: tid, appid: 358 });
                    if (ret && ret.ecode == 0) {
                        goldenExpiry = timestamp() + 600; // 10分钟
                        slog(s, `${P}使用黄金卡，预计${new Date(goldenExpiry * 1000).toLocaleTimeString()}失效`);
                        acted.push('黄金卡');
                    }
                    await delay(2);
                }
            }
        }
        // 黄金卡生效期间罐头贪心秒熟（全量模式）
        if (matureEnabled && goldenExpiry > timestamp()) {
            slog(s, `${P}黄金卡生效中，开始罐头秒熟${rule.aq_gold_card_book_only ? '(只图鉴动物)' : ''}`);
            const result = await instantMatureRun(undefined, { onlyIllustrated: !!rule.aq_gold_card_book_only });
            if (result && result.success) {
                slog(s, `${P}秒熟完成：${result.message}`);
                acted.push('秒熟');
            }
            else if (result) {
                slog(s, `${P}秒熟中断：${result.message}`);
            }
            return 30; // 秒熟完 30s 后复查（黄金卡可能还有效）
        }
        return 0;
    }
    async function instantMatureRun(serial, options = {}) {
        const index = await actpost(0, `${P}-牧场信息`, `${MC}cgi_enter`, {});
        if (!index || !Array.isArray(index.animal))
            return { success: false, message: '获取动物列表失败' };
        if (!serial) {
            let immature = index.animal.filter((a) => !(a.status == 6 && a.statusNext == 6) && Number(a.buyTime) > 0);
            if (options.onlyIllustrated) {
                const handbook = await getHandbook();
                immature = immature.filter((a) => handbook && handbook.indexOf(`"animal_id":${a.cId}`) !== -1);
            }
            if (!immature.length)
                return { success: true, message: options.onlyIllustrated ? '没有需要秒熟的图鉴动物' : '所有动物已成熟' };
            let okCount = 0;
            for (const animal of immature) {
                const name = await getAnimalName(animal.cId);
                const r = await instantMatureSingle(animal.serial, name);
                if (r.success)
                    okCount++;
                await delay(2);
            }
            return { success: true, message: `${okCount}/${immature.length}只秒熟成功` };
        }
        const animal = index.animal.find((a) => a.serial == serial);
        if (!animal)
            return { success: false, message: `未找到序号${serial}的动物` };
        return instantMatureSingle(serial, await getAnimalName(animal.cId));
    }
    async function instantMatureSingle(serial, animalName) {
        let totalCans = 0;
        for (let stage = 0; stage < 20; stage++) {
            const cur = await actpost(0, `${P}-秒熟查询`, `${MC}cgi_enter`, {});
            const a = cur && Array.isArray(cur.animal) ? cur.animal.find((x) => x.serial == serial) : null;
            if (!a)
                return { success: false, message: '动物不存在' };
            if (a.status == 6 && a.statusNext == 6)
                break;
            if (a.status == 3 && a.statusNext == 6) {
                const production = await actpost(0, `${P}-一键生产`, `${MC}cgi_post_product`, { serial: '-1' });
                if (production && production.ecode == 1) {
                    await delay(16);
                    await actpost(0, `${P}-收获幼崽`, `${MC}cgi_harvest_product`, { type: '-1', harvesttype: '1' });
                }
                continue;
            }
            const growTimeNext = Number(a.growTimeNext) || 0;
            if (growTimeNext <= 10) {
                await delay(5);
                continue;
            }
            const backpackList = await getBackpack();
            const available = CANNED_FOOD_LIST
                .map((f) => {
                const item = backpackList.find((b) => Number(b.tId) === f.tId);
                return { ...f, amount: item ? Number(item.amount) : 0 };
            })
                .filter((f) => f.amount > 0);
            if (!available.length)
                return { success: false, message: '没有可用罐头' };
            // 贪心：单次罐头(1-4)要求 time<=剩余 且浪费最小；多次罐头按 ceil(剩余/time) 计算浪费
            let best = null, bestWaste = Infinity, bestNum = 0;
            for (const food of available) {
                const isSingleUse = food.tId >= 1 && food.tId <= 4;
                if (isSingleUse) {
                    if (food.time <= growTimeNext && growTimeNext - food.time < bestWaste) {
                        bestWaste = growTimeNext - food.time;
                        best = food;
                        bestNum = 1;
                    }
                }
                else {
                    const num = Math.min(Math.ceil(growTimeNext / food.time), food.amount);
                    const waste = Math.max(0, num * food.time - growTimeNext);
                    if (waste < bestWaste) {
                        bestWaste = waste;
                        best = food;
                        bestNum = num;
                    }
                }
            }
            if (!best)
                return { success: false, message: '无法找到合适的罐头' };
            const ret = await actpost(0, `${P}-秒熟喂${best.tName}x${bestNum}`, `${MC}cgi_feedcan`, { tid: best.tId, serial, num: bestNum });
            if (ret && ret.ecode == 0) {
                totalCans += bestNum;
                const item = backpackList.find((b) => Number(b.tId) === best.tId);
                if (item)
                    item.amount -= bestNum;
                await delay(2);
            }
            else {
                const isSingleUse = best.tId >= 1 && best.tId <= 4;
                if (isSingleUse) {
                    await delay(2);
                    continue;
                }
                return { success: false, message: '使用罐头失败' };
            }
        }
        return { success: true, message: `${animalName}秒熟完成(罐头x${totalCans})` };
    }
    async function releaseOneKind(s, tId, num) {
        const name = await getAnimalName(tId);
        let ok = 0;
        for (let i = 0; i < num; i++) {
            const ret = await actpost(0, `${P}-投放${name}`, `${MC}cgi_raise_cub`, { type: tId, num: 1 });
            if (ret && ret.ecode == 0) {
                ok++;
                slog(s, `${P}投放${name}成功(+经验${ret.addExp || 0})`);
            }
            else {
                slog(s, `${P}投放${name}失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`);
                break;
            }
            await delay(2);
        }
        return ok > 0;
    }
    async function buyAnimal(s, cId, number, backpackList) {
        const buy = await actpost(0, `${P}-购买动物${cId}x${number}`, `${MC}cgi_buy_animal`, { cType: 2, number, cId });
        if (buy && buy.ecode == 0) {
            slog(s, `${P}购买${buy.name || await getAnimalName(cId)}x${buy.num || number}成功(-金钱x${buy.money || '?'})`);
            const item = backpackList.find((i) => Number(i.tId) === Number(cId));
            if (item)
                item.amount = Number(item.amount) + Number(buy.num || number);
            else
                backpackList.push({ tId: Number(cId), amount: Number(buy.num || number), type: 9 });
            return true;
        }
        slog(s, `${P}购买动物${cId}失败[${(buy && (buy.direction || buy.errorContent)) || '未知错误'}]`, true);
        return false;
    }
    async function buyAndRelease(s, tId, need, backpackList, acted) {
        const have = Number((backpackList.find((i) => Number(i.tId) === tId) || {}).amount) || 0;
        if (have < need)
            await buyAnimal(s, tId, need - have, backpackList);
        if (await releaseOneKind(s, tId, need))
            acted.push('金动物');
    }
    async function getBackpack() {
        const ret = await actpost(0, `${P}-背包`, `${MC}cgi_get_package`, {});
        return Array.isArray(ret) ? ret : [];
    }
    async function getScientificAnimals() {
        const ret = await actpost(0, `${P}-科研动物表`, `${MC}cgi_get_animals`, { op: 1 });
        return Array.isArray(ret) ? ret : [];
    }
    function actpost(sec, action, posturl, postdata) {
        return bizUtils.actpost(sec, action, posturl, postdata);
    }
    function request(call) {
        return bizUtils.rawRequest(call);
    }
    function expiredAfter(ts) {
        return Number(ts) > timestamp();
    }
    async function aquaOverview() {
        const index = await actpost(0, `${P}-概览`, `${MC}cgi_enter`, {});
        if (!index || !index.user)
            throw new Error(index && index.direction || '牧场信息获取失败');
        const maxHouse = CAPACITY_LIST[0][index.items && index.items['2'] ? index.items['2'].lv : 0] || 10;
        const maxShed = CAPACITY_LIST[1][index.items && index.items['3'] ? index.items['3'].lv : 0] || 10;
        let maxGoldHouse = 0, maxGoldShed = 0;
        if (Number(index.wo_zj) > 1 || (Number(index.wo_zj) == 1 && Number(index.wo_tj) == 6))
            maxGoldHouse += 1;
        if (Number(index.peng_zj) > 1 || (Number(index.peng_zj) == 1 && Number(index.peng_tj) == 6))
            maxGoldShed += 1;
        if (expiredAfter(player.pasture_vip_expired)) {
            if ((Number(player.pasture_vip_level) || 0) >= 1)
                maxGoldHouse += 1;
            if ((Number(player.pasture_vip_level) || 0) >= 3)
                maxGoldShed += 1;
        }
        const info = {
            nick: index.nick,
            money: index.user.money,
            coupon: index.coupon,
            goldDiamond: index.goldDiamond,
            animalFood: `${index.animalFood}/${ANIMAL_FOOD_LIST[Number(player.pasture_vip_level) || 0] || 1000}`,
            houseLv: index.items && index.items['2'] ? index.items['2'].lv : 0,
            shedLv: index.items && index.items['3'] ? index.items['3'].lv : 0,
            goldHouse: `${maxGoldHouse}`, goldShed: `${maxGoldShed}`,
        };
        const tableData = [];
        for (const item of (Array.isArray(index.animal) ? index.animal : [])) {
            if (Number(item.buyTime) <= 0) {
                tableData.push({ serial: tableData.length + 1, name: '空位', newName: '—', nextName: '—', time: -1 });
                continue;
            }
            const el = await getAnimalAttr(item.cId);
            const attrs = (el && el.attributes) || {};
            const nextTextList = ((el && el.elements && el.elements.find((i) => i.name === 'nextText').attributes.value) || '').split(',');
            tableData.push({
                serial: item.serial,
                name: attrs.name || `动物(${item.cId})`,
                house: attrs.house || '',
                newName: nextTextList[Number(item.status) - 1] || `状态${item.status}`,
                nextName: nextTextList[Number(item.statusNext) - 1] || `下一${item.statusNext}`,
                time: Number(item.growTimeNext) || 0,
            });
        }
        return { info, tableData };
    }
    return { runAquacultureAuto, aquaOverview, buildIllustratedBook, exchangeBookAnimal, instantMatureRun, getScientificAnimals, getBackpack };
}
