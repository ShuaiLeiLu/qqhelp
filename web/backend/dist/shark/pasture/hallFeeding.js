export function hallFeeding({ player, timestamp, delay, utils, bizUtils, pluginStatus, slog, idList, getJsonCfg }) {
    const P = "饲养大厅";
    const MC = "{!mc}";
    let hallConfig = null;
    let vipConfigCache = null;
    function st() { return pluginStatus.pasture.hall; }
    async function runHallFeedingAuto() {
        const rule = player.rule;
        if (!rule.enable_hall)
            return;
        const s = st();
        if (s.running)
            return;
        const intervalSec = (Number(rule.hf_interval) || 15) * 60;
        if (s.lastTime && timestamp() - s.lastTime < intervalSec)
            return;
        s.running = true;
        try {
            await passHall(s);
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
    async function passHall(s) {
        const rule = player.rule;
        const acted = [];
        // 动物配置（失败不致命，只影响文案）
        if (!hallConfig) {
            try {
                const items = await utils.getJsonConfigElement('MCiniQZoneConfig', 'seniorAnimal', 'items');
                hallConfig = {};
                for (const item of items || [])
                    hallConfig[item.id] = item;
            }
            catch (e) {
                slog(s, `${P}动物配置读取失败，文案将显示ID[${e && e.message}]`);
                hallConfig = {};
            }
        }
        const cfgOf = (aid) => hallConfig[aid] || { name: `动物${aid}`, fer_name: `食物${aid}`, cub_name: `产品${aid}`, fer_coin_sale: 0, fer_sale: 0, cd_times: 60 };
        // 大厅信息（含 feedListJson 喂养位 / toolJson 食物库存 / cubJson 产品库存 / cuihuaji 魔力棒 / helptimes 今日抚摸）
        const hall = await actpost(0, `${P}-大厅信息`, `${MC}cgi_pasture_high_animal_index`, { regist: 1, uin: player.uin, uId: player.uid });
        if (!hall || hall.ecode != 0) {
            slog(s, `${P}大厅信息获取失败[${(hall && hall.direction) || '未知错误'}]`, true);
            return;
        }
        // 1. 售出产品（换金钻）
        if (rule.hf_sale) {
            for (const item of hall.cubJson || []) {
                if (!(Number(item.num) > 0))
                    continue;
                const cfg = cfgOf(item.aid);
                const ret = await actpost(0, `${P}-售出${cfg.cub_name}x${item.num}`, `${MC}cgi_pasture_high_animal_sale`, { id: item.aid, num: item.num });
                if (ret && ret.ecode == 0) {
                    slog(s, `${P}售出${cfg.cub_name}x${item.num}，+金钻x${ret.add || 0}`);
                    acted.push('售产品');
                }
                else {
                    slog(s, `${P}售出${cfg.cub_name}失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`, true);
                }
                await delay(1);
            }
        }
        // 2. 喂养位处理（hf_feed_ids/hf_magic_ids 指定动物，空=全部）
        const feedIds = idList(rule.hf_feed_ids);
        const magicIds = idList(rule.hf_magic_ids);
        for (let i = 0; i < (hall.feedListJson || []).length; i++) {
            const slot = hall.feedListJson[i];
            if (slot.aid == 0)
                continue;
            const cfg = cfgOf(slot.aid);
            const index = i + 1;
            if (slot.status == 0) {
                // 空闲 → 投喂
                if (!rule.hf_feed)
                    continue;
                if (feedIds.length && !feedIds.includes(Number(slot.aid)))
                    continue;
                let foodNum = (hall.toolJson[slot.aid - 1] || {}).num || 0;
                if (foodNum <= 0 && Number(rule.hf_food_buy) > 0) {
                    // type: 5=金币 其它=点券（服务端语义）
                    const buyType = Number(rule.hf_food_buy) === 1 ? 5 : 1;
                    const ret = await actpost(0, `${P}-购买${cfg.fer_name}`, `${MC}cgi_pasture_high_animal_buy`, { id: slot.aid, type: buyType, num: 1 });
                    if (ret && ret.ecode == 0) {
                        foodNum = 1;
                        acted.push('买饲料');
                    }
                    else {
                        slog(s, `${P}购买${cfg.fer_name}失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`, true);
                    }
                    await delay(1);
                }
                if (foodNum > 0) {
                    const ret = await actpost(0, `${P}-投喂${cfg.name}`, `${MC}cgi_pasture_high_animal_feed`, { aid: slot.aid, index });
                    if (ret && ret.ecode == 0) {
                        slog(s, `${P}投喂${cfg.name}成功`);
                        acted.push('投喂');
                    }
                    else {
                        slog(s, `${P}投喂${cfg.name}失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`, true);
                    }
                    await delay(1);
                }
            }
            else {
                // 生产中：到期收获，未到期可魔力棒加速
                const remaining = Math.max(0, Number(slot.stamp) + 5 - timestamp());
                if (remaining === 0) {
                    if (rule.hf_harvest) {
                        const ret = await actpost(0, `${P}-收获${cfg.name}`, `${MC}cgi_pasture_high_animal_harvest`, { aid: slot.aid, index });
                        if (ret && ret.ecode == 0) {
                            slog(s, `${P}收获${cfg.name}，+${cfg.cub_name}x${ret.add || 0} 经验x${ret.exp || 0}`);
                            acted.push('收获');
                        }
                        else {
                            slog(s, `${P}收获${cfg.name}失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`, true);
                        }
                        await delay(1);
                    }
                }
                else if (rule.hf_magic && (hall.cuihuaji || 0) > 0) {
                    if (magicIds.length && !magicIds.includes(Number(slot.aid)))
                        continue;
                    const need = Math.ceil(remaining / (cfg.cd_times || 60));
                    if (need > 0 && hall.cuihuaji >= need) {
                        const ret = await actpost(0, `${P}-${cfg.name}用魔力棒x${need}`, `${MC}cgi_pasture_high_animal_use`, { aid: slot.aid, num: need, index });
                        if (ret && ret.ecode == 0) {
                            hall.cuihuaji -= need;
                            slog(s, `${P}${cfg.name}使用魔力棒x${need}成功`);
                            acted.push('魔力棒');
                        }
                        else {
                            slog(s, `${P}魔力棒使用失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`);
                        }
                        await delay(1);
                    }
                }
            }
        }
        // 3. 抚摸好友动物（上限按牧场VIP表 gameVIPJson.help_highAnimal，无VIP默认5次）
        if (rule.hf_help) {
            const helpLimit = await getHelpLimit();
            if (Number(hall.helptimes) < helpLimit) {
                const helped = await helpFriends(s, player.uin);
                if (helped > 0)
                    acted.push(`抚摸x${helped}`);
            }
        }
        s.summary = acted.length ? `本轮：${[...new Set(acted)].join('，')}` : '本轮无动作';
    }
    async function getHelpLimit() {
        let limit = 5;
        try {
            const mc = await actpost(0, `${P}-牧场VIP信息`, `${MC}cgi_enter`, { wd: 3, newitem: 2 });
            const vip = Number(mc && mc.vip) || 0;
            const vips = Number(mc && mc.vip_s) || 0;
            if (vip > 0 && vips > 0) {
                if (!vipConfigCache) {
                    const cfg = await getJsonCfg('MCiniQZoneConfig', 'gameVIPJson');
                    vipConfigCache = Array.isArray(cfg) ? cfg : [];
                }
                const vipData = vipConfigCache[vip];
                if (vipData && Number(vipData.help_highAnimal) > 0)
                    limit = Number(vipData.help_highAnimal);
            }
        }
        catch (e) { /* 查不到按默认5次 */ }
        return limit;
    }
    async function helpFriends(s, selfUin) {
        const friends = await actpost(0, `${P}-好友列表`, `${MC}cgi_farm_getFriendList`, { act: 'mc', mod: 'friend', user: true });
        if (!Array.isArray(friends) || !friends.length)
            return 0;
        const uids = friends.map((f) => f.uId).join('|');
        const filter = await actpost(0, `${P}-可抚摸筛选`, `${MC}cgi_get_Exp`, { expflag: 0, optflag: 4, uidlist: uids });
        if (!filter || filter.ecode != 0 || !filter.highanimal)
            return 0;
        const canHelp = Object.keys(filter.highanimal).filter((uin) => filter.highanimal[uin] == 1);
        canHelp.sort(() => Math.random() - 0.5);
        let count = 0;
        for (const uin of canHelp) {
            const friend = friends.find((f) => String(f.uin) === String(uin));
            if (!friend)
                continue;
            const hall = await actpost(0, `${P}-好友${friend.nickname}大厅`, `${MC}cgi_pasture_high_animal_index`, { regist: 0, uin: friend.uin, uId: friend.uId });
            if (!hall || hall.ecode != 0)
                continue;
            await delay(1);
            for (let j = 0; j < (hall.feedListJson || []).length; j++) {
                const slot = hall.feedListJson[j];
                // 已帮过 / 非生产中 / 刚开始生产的跳过
                if (!Array.isArray(slot.help) || slot.help.includes(selfUin))
                    continue;
                if (slot.status != 1 || Number(slot.stamp) - timestamp() <= 0)
                    continue;
                const ret = await actpost(0, `${P}-抚摸好友${friend.nickname}的动物`, `${MC}cgi_pasture_high_animal_help`, { aid: slot.aid, index: j + 1, uin: friend.uin, uId: friend.uId });
                if (ret && ret.ecode == 0) {
                    count += 1;
                    slog(s, `${P}抚摸好友${friend.nickname}成功(+牧草x100)`);
                }
                await delay(1);
                if (count >= 20)
                    return count;
            }
        }
        return count;
    }
    function actpost(sec, action, posturl, postdata) {
        return bizUtils.actpost(sec, action, posturl, postdata);
    }
    return { runHallFeedingAuto };
}
