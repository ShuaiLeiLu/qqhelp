export function stealAnimal({ player, timestamp, delay, cache, bizUtils, pluginStatus, slog, getAnimalName }) {
    const P = "偷产物";
    const MC = "{!mc}";
    const PRODUCT_LAND_SECONDS = 16;
    const LAND_BUFFER = 5;
    const SOON_BREAK = 600;
    const WALK_CACHE_TTL = 3600;
    const EMPTY_TTL = 1800;
    const FAIL_TTL = 600;
    const PENDING_TTL = 86400;
    const NICK_TTL = 86400;
    const MAX_ENTER_PER_ROUND = 15;
    const DAILY_LIMIT_KEY = "steal-daily-limit";
    const NICK_KEY = "steal-self-nick";
    const PENDING_PREFIX = "steal-pending-";
    function st() { return pluginStatus.pasture.steal; }
    async function runStealAnimalAuto() {
        const rule = player.rule;
        if (!rule.enable_steal)
            return;
        const s = st();
        if (s.running)
            return;
        // 原包在预约到点后还会检查本轮的固定间隔。
        const intervalSec = (Number(rule.st_interval) || 30) * 60;
        let wait = 0;
        if (s.nextTime && timestamp() < s.nextTime)
            wait = s.nextTime - timestamp();
        else if (s.lastTime && timestamp() - s.lastTime < intervalSec)
            wait = intervalSec - (timestamp() - s.lastTime);
        if (wait > 0)
            return;
        s.nextTime = 0;
        s.running = true;
        try {
            await runOneRound(s);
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
    async function runOneRound(s) {
        const rule = player.rule;
        if (cache.get(DAILY_LIMIT_KEY)) {
            s.summary = '今日偷取已达上限（明日自动恢复）';
            return;
        }
        const friends = await getFriendList();
        if (!friends || !friends.length) {
            s.summary = '好友列表为空';
            return;
        }
        const acted = [];
        // 阶段1：处理待落地预约（到点直偷）
        const pendingLeft = await processPending(s, friends, acted);
        // 阶段2：批量预筛有产物的好友 → 随机顺序直偷
        await stealReadyFriends(s, friends, acted);
        if (cache.get(DAILY_LIMIT_KEY)) {
            s.summary = `今日偷取已达上限${acted.length ? '，本轮先' + acted.join('，') : ''}`;
            return;
        }
        // 阶段3：串门观察（登记待落地 / 当场偷已落地的），返回最早落地秒数
        const observeIn = await observeFriends(s, friends, rule, acted);
        // 下一次执行预约：取"待落地最早到点"与"观察建议"的较小值
        const candidates = [pendingLeft, observeIn].filter((v) => v > 0);
        if (candidates.length) {
            s.nextTime = timestamp() + Math.min(...candidates);
        }
        s.summary = acted.length ? `本轮：${[...new Set(acted)].join('，')}` : '本轮无动作（巡逻观察）';
    }
    async function processPending(s, friends, acted) {
        const now = timestamp();
        let soonest = 0;
        for (const friend of friends) {
            const key = PENDING_PREFIX + friend.uId;
            const due = Number(cache.get(key) || 0);
            if (!due)
                continue;
            if (due > now) {
                soonest = soonest === 0 ? due - now : Math.min(soonest, due - now);
                continue;
            }
            if (cache.get(`steal-cooldown-${friend.uId}`))
                continue;
            const state = await stealFromFriend(s, friend, acted);
            if (state !== 'fail')
                cache.set(key, 0, 'now', 1);
            applyCooldown(friend, state);
            await delay(1);
        }
        return soonest;
    }
    async function stealReadyFriends(s, friends, acted) {
        const uidlist = friends.map((f) => f.uId).join('|');
        const filter = await actpost(1, `${P}-快速筛选有产物的好友`, `${MC}cgi_get_Exp`, { expflag: 0, optflag: 1, uidlist });
        if (!filter || filter.ecode != 0) {
            slog(s, `${P}快速筛选好友失败[${(filter && filter.direction) || '未知错误'}]`, true);
            return;
        }
        const statusMap = filter.status || {};
        const flagMap = filter.userFlag || {};
        const ready = friends.filter((friend) => {
            const status = statusMap[friend.uId] ?? statusMap[friend.uin];
            const flag = flagMap[friend.uId] ?? flagMap[friend.uin];
            if (status && Number(status['6']) > 0)
                return true;
            return typeof flag === 'object' ? Number(flag['6']) > 0 : Number(flag) > 0;
        });
        if (!ready.length)
            return;
        slog(s, `${P}筛出${ready.length}位好友有产物可偷`);
        ready.sort(() => Math.random() - 0.5);
        for (const friend of ready) {
            if (cache.get(DAILY_LIMIT_KEY))
                break;
            if (cache.get(`steal-cooldown-${friend.uId}`))
                continue;
            applyCooldown(friend, await stealFromFriend(s, friend, acted));
            await delay(1);
        }
    }
    async function observeFriends(s, friends, rule, acted) {
        const candidates = [];
        const shuffled = [...friends].sort(() => Math.random() - 0.5);
        let entered = 0;
        for (const friend of shuffled) {
            if (cache.get(DAILY_LIMIT_KEY))
                break;
            if (entered >= MAX_ENTER_PER_ROUND) {
                candidates.push(120); // 本轮名额用完，2分钟后继续轮转
                break;
            }
            const viewKey = `steal-view-${friend.uId}`;
            if (cache.get(viewKey))
                continue;
            const view = await enterFriendFarm(s, friend);
            entered++;
            await delay(1);
            if (!view)
                continue;
            cache.set(viewKey, true, 'now', WALK_CACHE_TTL);
            let animals = Array.isArray(view.animal) ? view.animal : [];
            let urgent = false;
            // status==3 等待抓去生产：帮抓后落地时间可预知（约16秒）
            if (rule.st_help_produce && animals.some((a) => a.status == 3 && a.statusNext == 6)) {
                const posted = await helpPostProduct(s, friend);
                if (posted && Array.isArray(posted.animal)) {
                    animals = posted.animal;
                    await delay(1);
                }
            }
            let landed = false;
            for (const animal of animals) {
                const gt = Number(animal.growTimeNext) || 0;
                if (animal.status == 4) {
                    // 正走向生产位：登记待落地，到点直偷
                    const wait = gt > 0 ? gt + LAND_BUFFER : PRODUCT_LAND_SECONDS + LAND_BUFFER;
                    cache.set(PENDING_PREFIX + friend.uId, timestamp() + wait, 'now', PENDING_TTL);
                    candidates.push(wait);
                    if (wait <= SOON_BREAK)
                        urgent = true;
                }
                else if (animal.status == 5) {
                    // 产物已落地：当场偷
                    landed = true;
                }
                else if (animal.status == 1 && gt > 0) {
                    // 成长中：进入下一阶段的时间点再来观察
                    candidates.push(gt);
                }
                // status==3 且未帮抓：时机不可预测，靠轮询兜底
            }
            if (landed) {
                applyCooldown(friend, await stealFromFriend(s, friend, acted));
                urgent = true;
                await delay(1);
            }
            // 近期有产物落地：停止串门，到点先偷（串门约3秒/家，避免错过时机）
            if (urgent)
                break;
        }
        return candidates.length ? Math.min(...candidates) : 0;
    }
    async function stealFromFriend(s, friend, acted) {
        const result = await actpost(1, `${P}-偷取${friend.nickname}(${friend.uId})`, `${MC}cgi_steal_product`, {
            type: -1, uId: friend.uId, nick: await getSelfNick(), version: 1,
        });
        if (!result || result.direction) {
            slog(s, `${P}偷取${friend.nickname}失败[${(result && result.direction) || '网络异常'}]`);
            return 'fail';
        }
        // 成功响应为数组：[[动物cId, 数量], ...]
        if (Array.isArray(result)) {
            if (result.length === 0)
                return 'empty';
            const rewards = [];
            for (const [cId, num] of result) {
                rewards.push(`${await getAnimalName(cId)}产物x${num}`);
            }
            slog(s, `${P}偷取${friend.nickname}成功，获得[${rewards.join(' ')}]`);
            acted.push(`偷${friend.nickname}`);
            return 'success';
        }
        if (result.errorCode != null || result.errorType === 'logic') {
            const content = result.errorContent || '';
            if (result.errorCode == -11006)
                return 'protected';
            if (/上限|已达|达到|明天|已满|过多/.test(content)) {
                cache.set(DAILY_LIMIT_KEY, true, 'tomorrow');
                slog(s, `${P}今日偷取已达上限[${content}]`);
                return 'limited';
            }
            slog(s, `${P}偷取${friend.nickname}未成功[${content || result.errorCode}]`);
            return 'fail';
        }
        slog(s, `${P}偷取${friend.nickname}响应异常[${JSON.stringify(result).slice(0, 120)}]`);
        return 'fail';
    }
    function applyCooldown(friend, state) {
        if (state === 'empty' || state === 'protected') {
            cache.set(`steal-cooldown-${friend.uId}`, state, 'now', EMPTY_TTL);
        }
        else if (state === 'fail') {
            cache.set(`steal-cooldown-${friend.uId}`, state, 'now', FAIL_TTL);
        }
        // success 不冷却：服务端可偷数归零后预筛自然不会再选中
    }
    async function enterFriendFarm(s, friend) {
        const result = await actpost(1, `${P}-串门${friend.nickname}(${friend.uId})`, `${MC}cgi_enter`, { newitem: 2, flag: 1, uId: friend.uId });
        if (result && Array.isArray(result.animal))
            return result;
        slog(s, `${P}串门${friend.nickname}失败[${(result && result.direction) || '未知错误'}]`);
        return null;
    }
    async function helpPostProduct(s, friend) {
        const result = await actpost(1, `${P}-帮${friend.nickname}抓动物生产`, `${MC}cgi_post_product`, { uId: friend.uId });
        if (result && result.ecode == 0 && Array.isArray(result.animal)) {
            slog(s, `${P}已帮${friend.nickname}抓动物去生产，约${PRODUCT_LAND_SECONDS}秒后落地`);
            return result;
        }
        return null;
    }
    async function getFriendList() {
        const result = await actpost(0, `${P}-好友列表`, `${MC}cgi_farm_getFriendList`, { act: 'mc', mod: 'friend', user: true });
        return Array.isArray(result) ? result : null;
    }
    async function getSelfNick(friends) {
        const cached = cache.get(NICK_KEY);
        if (cached)
            return cached;
        let nick = '';
        for (const f of friends || []) {
            if (String(f.uin) === String(player.uin)) {
                nick = f.nickname || f.userName || '';
                break;
            }
        }
        if (!nick) {
            const result = await actpost(0, `${P}-自身昵称`, `${MC}cgi_enter`, { wd: 3, newitem: 2 });
            nick = (result && result.nick) || '';
        }
        if (nick)
            cache.set(NICK_KEY, nick, 'now', NICK_TTL);
        return nick;
    }
    function actpost(sec, action, posturl, postdata) {
        return bizUtils.actpost(sec, action, posturl, postdata);
    }
    return { runStealAnimalAuto };
}
