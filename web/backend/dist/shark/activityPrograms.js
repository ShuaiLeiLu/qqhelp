// 由 scripts/shark-activity-programs.mjs 从番茄 0.0.1 固定版本生成。
export async function ActivityFuShengRuoMeng({ activityName, activityType, activityId, cache, logger, player, utils, ErrCode, delayRequest, parseQQListStr }) {
    async function activityLogic() {
        if (!player.rule.fsrm.enable) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '2211001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        const activityInviteData = await delayRequest({
            name: `查看${activityName}当前邀请信息`,
            url: '{!nc}cgi_farm_friend',
            data: { act: 'actindex' },
            retryCount: 3,
        });
        if (activityInviteData.ecode != 0) {
            return ErrCode.FAILED;
        }
        if (player.rule.fsrm.auto_search) {
            for (let counter = 0; counter < 100; counter++) {
                if (activityData.vt202 <= 0) {
                    break;
                }
                const exchangeResult = await delayRequest({
                    name: '浮生若梦活动中搜寻一次',
                    url: '{!nc}exchange',
                    data: {
                        act: '2211002',
                    },
                });
                if (exchangeResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                activityData.l_point = exchangeResult.l_point;
                activityData.l_progress = exchangeResult.l_progress;
                activityData.vt2600 = exchangeResult.vt2600;
                activityData.vt2601 = exchangeResult.vt2601;
                activityData.vt2602 = exchangeResult.vt2602;
                const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
                logger.log(`获得浮生若梦奖励，获得[${rewardStr}]`);
            }
        }
        const inviteQQList = parseQQListStr(player.rule.fsrm.invite_qq_list);
        for (const qq of inviteQQList) {
            if (activityInviteData.req_times >= 10) {
                break;
            }
            if (qq == player.uin) {
                continue;
            }
            // 已经邀请过了
            if (cache.get(`fsrm_invite_friends_${qq}`)) {
                continue;
            }
            const exchangeResult = await delayRequest({
                name: `浮生若梦活动中邀请好友[qq:${qq}]`,
                url: '{!nc}cgi_farm_friend',
                data: {
                    act: 'actshare',
                    fuin: qq,
                },
            });
            if (exchangeResult.direction) {
                if (exchangeResult.direction.indexOf('已经邀请') >= 0) {
                    cache.set(`fsrm_invite_friends_${qq}`, 1, 'next_thursday', 8 * 60 * 60);
                }
                if (exchangeResult.direction.indexOf('分享次数达到上限') >= 0) {
                    activityInviteData.req_times = 10;
                }
            }
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            if (exchangeResult.ret == 0) {
                activityInviteData.req_times++;
                cache.set(`fsrm_invite_friends_${qq}`, 1, 'next_thursday', 8 * 60 * 60);
            }
        }
        for (const res of activityInviteData.response) {
            let type = 0;
            if (player.rule.fsrm.agree_model == 0) {
                // 同意所有
                type = 1;
            }
            else if (player.rule.fsrm.agree_model == 1) {
                // 仅限邀请
                if (player.rule.fsrm.invite_qq_list.includes(res.uin.toString())) {
                    type = 1;
                }
            }
            else {
                // 拒绝非邀
                if (player.rule.fsrm.invite_qq_list.includes(res.uin.toString())) {
                    type = 1;
                }
                else {
                    type = 2;
                }
            }
            if (type == 1) {
                if (cache.get('fsrm_invite_friends_agree_max')) {
                    continue;
                }
            }
            if (cache.get(`fsrm_invite_friends_agree_error_${res.uin}`)) {
                continue; // 这个号发生了错误 无法通过
            }
            if (!type) {
                continue;
            }
            const exchangeResult = await delayRequest({
                name: `浮生若梦活动中[${type == 1 ? '同意' : '拒绝'}]好友[${res.name} qq:${res.uin}]的邀请`,
                url: '{!nc}cgi_farm_friend',
                data: {
                    act: 'actapply',
                    type: type,
                    fuin: res.uin,
                },
            });
            if (exchangeResult.direction) {
                if (exchangeResult.direction.indexOf('数据有误') >= 0) {
                    cache.set(`fsrm_invite_friends_agree_error_${res.uin}`, 1, 'next_thursday', 8 * 60 * 60);
                    continue;
                }
                if (exchangeResult.direction.indexOf('接受次数达到上限') >= 0) {
                    cache.set(`fsrm_invite_friends_agree_max`, 1, 'next_thursday', 8 * 60 * 60);
                    continue;
                }
            }
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            if (exchangeResult.response) {
                activityInviteData.response = exchangeResult.response;
            }
            if (exchangeResult.tools) {
                activityData.vt2602 = exchangeResult.tools;
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function ActivitySheJianMeiShi({ activityName, activityType, activityId, logger, player, timestamp, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.sjms.enable) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}act_ios_tt',
            data: {
                act: 'index',
                platform: 13,
            },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        activityData.isLastDay = await utils.isActivityLastDay(activityType, activityId);
        activityData.leftDay = await utils.getActivityLeftDay(activityType, activityId);
        if ((await doGetTili(activityData)) != ErrCode.SUCCESSED) {
            return ErrCode.FAILED;
        }
        for (let counter = 0; counter < 100; counter++) {
            if ((await doCook(activityData)) != ErrCode.SUCCESSED) {
                return ErrCode.FAILED;
            }
            if ((await doRefresh(activityData)) != ErrCode.SUCCESSED) {
                return ErrCode.FAILED;
            }
            if ((await doDelete(activityData)) != ErrCode.SUCCESSED) {
                return ErrCode.FAILED;
            }
        }
        if ((await doGetXunZhangGift(activityData)) != ErrCode.SUCCESSED) {
            return ErrCode.FAILED;
        }
        if ((await doGetMeiShiLiBao(activityData)) != ErrCode.SUCCESSED) {
            return ErrCode.FAILED;
        }
        if ((await doGetDianLiangLiBao(activityData)) != ErrCode.SUCCESSED) {
            return ErrCode.FAILED;
        }
        return ErrCode.SUCCESSED;
    }
    async function doGetTili(activityData) {
        if (!player.rule.sjms.free) {
            return ErrCode.SUCCESSED;
        }
        if (activityData.free) {
            return ErrCode.SUCCESSED;
        }
        const exchangeResult = await delayRequest({
            name: '领取每日赠送的体力与智慧点',
            url: '{!nc}act_ios_tt',
            data: {
                act: 'get',
                platform: 13,
            },
        });
        if (exchangeResult.ecode != 0) {
            return ErrCode.FAILED;
        }
        activityData.free = 1;
        activityData.n1 = exchangeResult.n1;
        activityData.n2 = exchangeResult.n2;
        return ErrCode.SUCCESSED;
    }
    function getLeftNeedTiLi(activityData) {
        let needTili = 0;
        for (let pid = 1; pid <= 7; ++pid) {
            const datas = activityData[`ex${pid}`].toString().split('');
            let count = 0;
            for (const data of datas) {
                if (data == '1') {
                    count++;
                }
            }
            needTili += (10 - count) * (pid + 1);
        }
        return needTili;
    }
    function getLeftGetTili(activityData) {
        const leftDay = activityData.leftDay;
        return leftDay * 6;
    }
    function canRepeatCook(pid) {
        if (!player.rule.sjms.cook_area) {
            return [1, 2].includes(pid);
        }
        return player.rule.sjms.cook_area.includes(pid);
    }
    function getTotalCookCount(activityData) {
        let totalCookCount = 0;
        for (let pid = 1; pid <= 7; ++pid) {
            const datas = activityData[`ex${pid}`].toString().split('');
            for (const data of datas) {
                if (data == '1') {
                    totalCookCount++;
                }
            }
        }
        return totalCookCount;
    }
    async function doCook(activityData) {
        if (!player.rule.sjms.cook) {
            return ErrCode.SUCCESSED;
        }
        // 没菜谱
        if (!activityData.p_id || !activityData.p_sid) {
            return ErrCode.SUCCESSED;
        }
        // 不需要食材也能制作(bug)
        if (false) {
            // 数量不够
            if (!activityData.rep1) {
                return ErrCode.SUCCESSED;
            }
            // 没数量
            if (activityData.rep1 < 30) {
                return ErrCode.SUCCESSED;
            }
        }
        if (false) {
            // 数量不够
            if (!activityData.rep1 || !activityData.rep2) {
                return ErrCode.SUCCESSED;
            }
            // 没数量
            if (activityData.rep1 < 30 || activityData.rep2 < 30) {
                return ErrCode.SUCCESSED;
            }
        }
        // 体力不够
        const tili = activityData.p_id + 1;
        if (activityData.n2 < tili) {
            return ErrCode.SUCCESSED;
        }
        // 过期了
        if (timestamp() > activityData.p_t + 2 * 24 * 60 * 60) {
            return ErrCode.SUCCESSED;
        }
        const giftStates = activityData[`ex${activityData.p_id}`].toString().split('').reverse();
        const isCooked = giftStates[activityData.p_sid - 1] == '1';
        let typeStr = '首次';
        // 总共还能用的 加上以后领的
        const leftTotalTili = getLeftGetTili(activityData) + activityData.n2;
        const leftNeedTili = getLeftNeedTiLi(activityData);
        if (isCooked) {
            if (activityData.isLastDay && isExchangeTime()) {
                // 最后一天了 可以提交
                typeStr = '收尾';
            }
            else {
                // 只用前两个区域来刷新
                if (!canRepeatCook(activityData.p_id)) {
                    return ErrCode.SUCCESSED;
                }
                // 再提交就没体力用了
                if (leftTotalTili - tili < leftNeedTili) {
                    return ErrCode.SUCCESSED;
                }
                typeStr = '刷新';
            }
        }
        const totalCookCount = getTotalCookCount(activityData);
        const makeResult = await delayRequest({
            name: `[${typeStr}]制作美食${activityData.p_id}-${activityData.p_sid}, 总进度: ${totalCookCount} => ${isCooked ? totalCookCount : totalCookCount + 1} 可用体力: ${leftTotalTili} => ${leftTotalTili - tili} 还需体力: ${leftNeedTili} => ${isCooked ? leftNeedTili : leftNeedTili - tili}`,
            url: '{!nc}act_ios_tt',
            data: {
                act: 'harvest',
                platform: 13,
            },
            retryCount: 3
        });
        if (makeResult.ecode != 0) {
            return ErrCode.FAILED;
        }
        activityData.xz = makeResult.xz;
        activityData.p_id = 0;
        activityData.p_sid = 0;
        activityData.p_t = 0;
        activityData.rep1 = 0;
        activityData.rep2 = 0;
        const rewardStr = await utils.convertPkgToStr(makeResult.pkg);
        logger.log(`获得美食制作奖励，获得[${rewardStr}]`);
        return ErrCode.SUCCESSED;
    }
    async function doRefresh(activityData) {
        if (!player.rule.sjms.cook) {
            return ErrCode.SUCCESSED;
        }
        if (activityData.n1 <= 0) {
            return ErrCode.SUCCESSED;
        }
        // 有菜谱不能刷新  等删除
        if (activityData.p_id) {
            return ErrCode.SUCCESSED;
        }
        if (activityData.n2 < 8) {
            if (activityData.isLastDay && isExchangeTime()) {
                // 最后一天了 可以刷新
            }
            else {
                // 体力不够 先不刷新
                return ErrCode.SUCCESSED;
            }
        }
        const exchangeResult = await delayRequest({
            name: '重新寻找食谱',
            url: '{!nc}act_ios_tt',
            data: {
                act: 'plant',
                platform: 13,
            },
        });
        if (exchangeResult.ecode != 0) {
            return ErrCode.FAILED;
        }
        // 刷新看材料数量
        const newActivityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}act_ios_tt',
            data: {
                act: 'index',
                platform: 13,
            },
            retryCount: 3,
        });
        if (newActivityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        Object.assign(activityData, newActivityData);
        return ErrCode.SUCCESSED;
    }
    async function doDelete(activityData) {
        if (!player.rule.sjms.cook) {
            return ErrCode.SUCCESSED;
        }
        if (activityData.n1 <= 0) {
            return ErrCode.SUCCESSED;
        }
        // 没菜谱删除个鬼
        if (!activityData.p_id) {
            return ErrCode.SUCCESSED;
        }
        let typestr = '';
        if (timestamp() < activityData.p_t + 2 * 24 * 60 * 60) {
            // 没做过的只要还没过期就不删
            const giftStates = activityData[`ex${activityData.p_id}`].toString().split('').reverse();
            const isCooked = giftStates[activityData.p_sid - 1] == '1';
            if (isCooked) {
                // 前两个区域可以提交 不删除
                if (canRepeatCook(activityData.p_id)) {
                    if (activityData.isLastDay && isExchangeTime()) {
                        // 最后一天了 不能提交就删
                        typestr = '不满足';
                    }
                    else {
                        const leftTotalTili = getLeftGetTili(activityData) + activityData.n2;
                        const leftNeedTili = getLeftNeedTiLi(activityData);
                        const tili = activityData.p_id + 1;
                        // 体力还够用 先不删
                        if (leftTotalTili - tili >= leftNeedTili) {
                            return ErrCode.SUCCESSED;
                        }
                        // 体力不够用了 只能删了
                        typestr = '省体力';
                    }
                }
                else {
                    // 后面区域重复就删除
                    typestr = '重复单';
                }
            }
            else {
                return ErrCode.SUCCESSED;
            }
        }
        else {
            typestr = '已过期';
        }
        const exchangeResult = await delayRequest({
            name: `[${typestr}]删除当前食谱${activityData.p_id}-${activityData.p_sid}`,
            url: '{!nc}act_ios_tt',
            data: {
                act: 'cancel',
                platform: 13,
            },
        });
        if (exchangeResult.ecode != 0) {
            return ErrCode.FAILED;
        }
        activityData.n1 = exchangeResult.n1;
        activityData.n2 = exchangeResult.n2;
        activityData.p_id = 0;
        activityData.p_sid = 0;
        activityData.p_t = 0;
        activityData.rep1 = 0;
        activityData.rep2 = 0;
        return ErrCode.SUCCESSED;
    }
    async function doGetXunZhangGift(activityData) {
        if (!player.rule.sjms.xunzhang) {
            return ErrCode.SUCCESSED;
        }
        for (let counter = 0; counter < 100; counter++) {
            if (activityData.xz < 30) {
                break;
            }
            const exchangeResult = await delayRequest({
                name: '使用[勋章x30]兑换一个礼盒',
                url: '{!nc}act_ios_tt',
                data: {
                    act: 'random',
                    platform: 13,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.xz -= 30;
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得勋章礼盒奖励，获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    async function doGetMeiShiLiBao(activityData) {
        if (!player.rule.sjms.meishi) {
            return ErrCode.SUCCESSED;
        }
        const totalCookCount = getTotalCookCount(activityData);
        const needCount = [0, 20, 40, 60];
        for (let giftIdx = 1; giftIdx <= 3; giftIdx++) {
            if (totalCookCount < needCount[giftIdx]) {
                continue;
            }
            let giftId = giftIdx + 7;
            // 已经领了
            const giftStates = activityData.limit.toString().split('').reverse();
            if (giftStates[giftId - 1] == '1') {
                continue;
            }
            const exchangeResult = await delayRequest({
                name: `领取美食礼包${giftId}`,
                url: '{!nc}act_ios_tt',
                data: {
                    act: 'ex',
                    id: giftId,
                    platform: 13,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.limit += 1 * Math.pow(10, giftId - 1);
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得美食礼包${giftId}奖励，获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    async function doGetDianLiangLiBao(activityData) {
        if (!player.rule.sjms.map) {
            return ErrCode.SUCCESSED;
        }
        for (let giftId = 1; giftId <= 7; giftId++) {
            const pid = giftId;
            const exData = activityData[`ex${pid}`];
            // 没有全部点亮
            if (exData != 1111111111) {
                continue;
            }
            // 已经领了
            const giftStates = activityData.limit.toString().split('').reverse();
            if (giftStates[giftId - 1] == '1') {
                continue;
            }
            const exchangeResult = await delayRequest({
                name: `领取点亮礼包${pid}`,
                url: '{!nc}act_ios_tt',
                data: {
                    act: 'ex',
                    id: giftId,
                    platform: 13,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.limit += 1 * Math.pow(10, giftId - 1);
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得点亮礼包${pid}奖励，获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function ActivityYuYueLongMen({ activityName, activityType, activityId, cache, logger, player, time, utils, ErrCode, delayRequest, parseQQListStr }) {
    async function activityLogic() {
        if (!player.rule.yylm.enable) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        if (time.getHours() < 10) {
            return ErrCode.SUCCESSED;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '2231001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        const activityInviteData = await delayRequest({
            name: `查看${activityName}当前邀请信息`,
            url: '{!nc}exchange',
            data: { act: '2231011' },
            retryCount: 3,
        });
        if (activityInviteData.ecode != 0) {
            return ErrCode.FAILED;
        }
        const activityHelpData = await delayRequest({
            name: `查看${activityName}本周助力信息`,
            url: '{!nc}exchange',
            data: { act: '2231010' },
            retryCount: 3,
        });
        if (activityHelpData.ecode != 0) {
            return ErrCode.FAILED;
        }
        let isOver = false;
        if (player.rule.yylm.auto_jump) {
            for (let counter = 0; counter < 100; counter++) {
                if (isOver) {
                    break;
                }
                if (activityData.phy <= 0) {
                    break;
                }
                const exchangeResult = await delayRequest({
                    name: '鱼跃龙门活动中跳跃一次',
                    url: '{!nc}exchange',
                    data: {
                        act: '2231002',
                    },
                });
                if (exchangeResult.ecode != 0) {
                    if (exchangeResult.ecode == -102) {
                        // 活动处于领奖阶段了
                        isOver = true;
                        break;
                    }
                    return ErrCode.FAILED;
                }
                activityData.vt2645 = exchangeResult.vt2645;
                activityData.phy = exchangeResult.phy;
                activityData.height = exchangeResult.height;
                activityData.score = exchangeResult.score;
                activityData.doorLevel = exchangeResult.doorLevel;
                logger.log(`跳跃高度增加: ${exchangeResult.jumpHeight} 当前高度: ${exchangeResult.height}`);
                if (exchangeResult.pkg && exchangeResult.pkg.length > 0) {
                    const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
                    logger.log(`额外获得奖励，获得[${rewardStr}]`);
                }
            }
        }
        const inviteQQList = parseQQListStr(player.rule.yylm.invite_qq_list);
        for (const qq of inviteQQList) {
            if (isOver) {
                break;
            }
            if (cache.get('yylm_invite_friends_limit')) {
                break;
            }
            if (qq == player.uin) {
                continue;
            }
            // 已经邀请过了
            if (cache.get(`yylm_invite_friends_${qq}`)) {
                continue;
            }
            const exchangeResult = await delayRequest({
                name: `鱼跃龙门活动中邀请好友[qq:${qq}]`,
                url: '{!nc}exchange',
                data: {
                    act: '2231012',
                    frienduin: qq,
                },
            });
            if (exchangeResult.direction) {
                if (exchangeResult.direction.indexOf('已经邀请') >= 0) {
                    cache.set(`yylm_invite_friends_${qq}`, 1, 'tomorrow');
                    continue;
                }
                if (exchangeResult.direction.indexOf('本周已无邀请次数') >= 0) {
                    cache.set(`yylm_invite_friends_limit`, 1, 'next_thursday', 8 * 60 * 60);
                    break;
                }
            }
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            cache.set(`yylm_invite_friends_${qq}`, 1, 'tomorrow');
        }
        for (const res of activityInviteData.inviteList) {
            if (isOver) {
                break;
            }
            if (activityInviteData.helpTimesLimit <= 0) {
                break;
            }
            // 助力值不够
            if (activityData.helpHeight < 20) {
                break;
            }
            if (res.status != 1) {
                continue;
            }
            if (cache.get(`yylm_agree_friends_${res.uin}`)) {
                continue;
            }
            let type = 0;
            if (player.rule.yylm.agree_model == 0) {
                // 同意所有
                type = 1;
            }
            else if (player.rule.yylm.agree_model == 1) {
                // 仅限邀请
                if (player.rule.yylm.invite_qq_list.includes(res.uin.toString())) {
                    type = 1;
                }
            }
            else {
                // 拒绝非邀
                if (player.rule.yylm.invite_qq_list.includes(res.uin.toString())) {
                    type = 1;
                }
                else {
                    type = 2;
                }
            }
            if (!type) {
                continue;
            }
            const exchangeResult = await delayRequest({
                name: `鱼跃龙门活动中[${type == 1 ? '同意' : '拒绝'}]好友[${res.uin}]的邀请`,
                url: '{!nc}exchange',
                data: {
                    act: '2231013',
                    apply: type,
                    frienduin: res.uin,
                },
            });
            if (exchangeResult.direction) {
                if (exchangeResult.direction.indexOf('无法接受助力') >= 0) {
                    cache.set(`yylm_agree_friends_${res.uin}`, 1, 'tomorrow', 8 * 60 * 60);
                    break;
                }
                if (exchangeResult.direction.indexOf('本周已为好友助力过') >= 0) {
                    cache.set(`yylm_agree_friends_${res.uin}`, 1, 'next_thursday', 8 * 60 * 60);
                    continue;
                }
            }
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityInviteData.inviteList = activityInviteData.inviteList.filter((v) => v.uin != res.uin);
            activityInviteData.helpTimesLimit = exchangeResult.helpTimesLimit;
            activityData.helpHeight = exchangeResult.helpHeight;
            activityData.vt2645 = exchangeResult.vt2645;
        }
        const activityInfo = await utils.getFarmActivityInfo(activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        if (player.rule.yylm.auto_get) {
            for (const giftName in activityInfo.gift_height) {
                // 高度不足 不能领取
                if (activityData.height < Number(activityInfo.gift_height[giftName])) {
                    continue;
                }
                // 1 2 ...
                const giftId = Number(giftName.substring(1));
                // 获取所有礼包状态
                const giftStates = activityData.getDoorGiftFlag.toString().split('').reverse();
                // 这个已经领了
                if (giftStates[giftId - 1] == '1') {
                    continue;
                }
                // 领取累计礼包
                const exchangeResult = await delayRequest({
                    name: `领取鱼跃龙门${activityInfo.gift_height[giftName]}米礼包`,
                    url: '{!nc}exchange',
                    data: {
                        act: '2231005',
                        id: giftId,
                    },
                });
                if (exchangeResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                activityData.getDoorGiftFlag = exchangeResult.getDoorGiftFlag;
                activityData.vt2645 = exchangeResult.vt2645;
                const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
                logger.log(`获得鱼跃龙门${activityInfo.gift_height[giftName]}米礼包奖励，获得[${rewardStr}]`);
            }
        }
        if (player.rule.yylm.auto_get_rank_gift) {
            const activityRankData = await delayRequest({
                name: `查看${activityName}助力排行榜信息`,
                url: '{!nc}exchange',
                data: { act: '2231004' },
                retryCount: 3,
            });
            if (activityRankData.ecode != 0) {
                return ErrCode.FAILED;
            }
            if (!activityRankData.getRankGiftFlag) {
                // 领取累计礼包
                const exchangeResult = await delayRequest({
                    name: `领取鱼跃龙门助力排行榜[${activityRankData.index > 0 ? activityRankData.index + '名' : '未上榜'}]奖励`,
                    url: '{!nc}exchange',
                    data: {
                        act: '2231008',
                    },
                });
                if (exchangeResult.ecode != 0) {
                    if (exchangeResult.ecode == -102) {
                        activityRankData.getRankGiftFlag = 1;
                    }
                    else {
                        return ErrCode.FAILED;
                    }
                }
                else {
                    activityRankData.getRankGiftFlag = 1;
                    const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
                    logger.log(`获得鱼跃龙门助力排行榜奖励，获得[${rewardStr}]`);
                }
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function AppFarm30XingKongQiYuan({ activityName, activityType, activityId, allowFreeOffer, logger, player, time, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.app_farm_xingkongqiyuan) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}cgi_common_activity',
            data: {
                act: 'xkqy_index',
                appid: '353',
                platform: player.platform,
                version: player.version,
            },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        if (!time.isToday(activityData.b1) && allowFreeOffer('xkqy_buy')) {
            const exchangeResult = await delayRequest({
                name: `购买手农星空祈愿免费礼包`,
                url: '{!nc}cgi_common_activity',
                data: {
                    act: 'xkqy_buy',
                    id: 1,
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.b1 = exchangeResult.b1;
            activityData.bj = exchangeResult.bj;
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得手农星空祈愿免费礼包奖励，获得[${rewardStr}]`);
        }
        const activityInfo = await utils.getFarmActivityInfo(activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        for (const taskInfo of [
            ...activityInfo.huoyuetask1,
            ...activityInfo.huoyuetask2,
            ...activityInfo.huoyuetask3,
            ...activityInfo.huoyuetask4,
            ...activityInfo.huoyuetask5,
        ]) {
            const limitMask = 0x0001 << (taskInfo.id - 1);
            // 已经领了
            if (activityData.tl1 & limitMask) {
                continue;
            }
            const count = activityData[`t${taskInfo.tasktype}`];
            if (count < taskInfo.limit) {
                continue; // 条件不满足
            }
            const exchangeResult = await delayRequest({
                name: `领取[${taskInfo.title}]的任务奖励[活跃积分x${taskInfo.num}]`,
                url: '{!nc}cgi_common_activity',
                data: {
                    act: 'xkqy_drawtask',
                    id: taskInfo.id,
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.tl1 = exchangeResult.tl1;
            activityData.tool1 = exchangeResult.tool1;
            activityData.tool2 = exchangeResult.tool2;
        }
        // 积分兑换礼包
        if (!player.rule.app_farm_xingkongqiyuan_exchange) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        for (let counter = 0; counter < 100; counter++) {
            let maxGiftInfo = null;
            for (const giftInfo of activityInfo.huoyueshop) {
                // 不够
                if (activityData.tool2 < giftInfo.buyneed) {
                    continue;
                }
                if (activityData[`s${giftInfo.id}`] >= giftInfo.limit) {
                    continue;
                }
                if (!maxGiftInfo || giftInfo.buyneed > maxGiftInfo.buyneed) {
                    maxGiftInfo = giftInfo;
                }
            }
            if (!maxGiftInfo) {
                break;
            }
            const exchangeResult = await delayRequest({
                name: `手农星空祈愿中消耗[活跃积分x${maxGiftInfo.buyneed}]购买[${maxGiftInfo.name}x${maxGiftInfo.num}]`,
                url: '{!nc}cgi_common_activity',
                data: {
                    act: 'xkqy_ex',
                    id: maxGiftInfo.id,
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.bj = exchangeResult.bj;
            activityData.tool1 = exchangeResult.tool1;
            activityData.tool2 = exchangeResult.tool2;
            activityData[`s${maxGiftInfo.id}`]++;
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得手农星空祈愿活跃积分礼包奖励，获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function AppFarmXiaoFeiXIngZuanLi({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest }) {
    async function activityLogic() {
        if (!player.rule.app_farm_xfshl) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}act_ios_paygift',
            data: {
                act: 'index',
                appid: '353',
                platform: player.platform,
                version: player.version,
            },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        const activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        // 获取当前钻石数量和已领取状态
        const currentDiamonds = activityData.s || 0;
        const limitMask = activityData.limit || 0;
        // logger.log(`${activityName} - 当前钻石: ${currentDiamonds}, 领取状态掩码: ${limitMask.toString(2).padStart(7, '0')}`);
        // 遍历所有礼包配置
        for (let i = 1; i <= 7; i++) {
            const giftKey = `gift${i}`;
            const giftConfig = activityInfo[giftKey];
            if (!giftConfig) {
                logger.log(`礼包${i}配置不存在，跳过`);
                continue;
            }
            // 检查是否已经领取过这个礼包（通过位掩码判断）
            // limit的第(i-1)位为1表示已领取
            const isClaimed = (limitMask >> (i - 1)) & 1;
            if (isClaimed) {
                logger.log(`礼包${i}已领取，跳过`);
                continue;
            }
            // 检查钻石是否足够
            const requiredDiamonds = giftConfig.zuan || 0;
            logger.log(`检查礼包${i}: 需要${requiredDiamonds}钻石，当前${currentDiamonds}钻石`);
            if (currentDiamonds < requiredDiamonds) {
                // logger.log(`礼包${i}需要${requiredDiamonds}钻石，当前只有${currentDiamonds}钻石，不足以领取`);
                return ErrCode.SUCCESSED;
            }
            // 领取礼包
            logger.log(`开始领取礼包${i}，需要${requiredDiamonds}钻石`);
            const exchange = await delayRequest({
                name: `领取${activityName}礼包${i}`,
                url: '{!nc}act_ios_paygift',
                data: {
                    act: 'get',
                    id: i,
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
                retryCount: 3,
            });
            if (exchange.ecode != 0) {
                logger.error(`领取${activityName}礼包${i}失败`);
                return ErrCode.FAILED;
            }
            logger.log(`领取${activityName}礼包${i}成功,获得[${exchange.itemTip}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function AppFarmYueDuChongZhiFanLi({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest }) {
    async function activityLogic() {
        if (!player.rule.app_farm_ydczfl) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}cgi_farm_mobile_vip',
            data: {
                act: 'monthcharge_index',
                appid: '353',
                platform: player.platform,
                version: player.version,
            },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        const activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        // 获取当前积分和已领取状态
        const currentScore = activityData.score || 0;
        let limitMask = activityData.flag || 0;
        // 获取 monthly 配置
        const monthlyConfig = activityInfo.monthly;
        if (!monthlyConfig || !Array.isArray(monthlyConfig)) {
            logger.log(`${activityName}配置不存在`);
            return ErrCode.FAILED;
        }
        logger.log(`${activityName} - 当前积分: ${currentScore}, 领取状态掩码: ${limitMask.toString(2).padStart(10, '0')}`);
        // 遍历所有礼包配置
        for (let i = 0; i < monthlyConfig.length; i++) {
            const giftConfig = monthlyConfig[i];
            if (!giftConfig) {
                continue;
            }
            // 检查是否已经领取过这个礼包（通过位掩码判断）
            // flag的第i位为1表示已领取
            const isClaimed = (limitMask >> i) & 1;
            if (isClaimed) {
                logger.log(`礼包${i + 1}(${giftConfig.num}积分)已领取，跳过`);
                continue;
            }
            // 7000积分奖励需要单独判断是否领取
            if (giftConfig.num === 7000 && !player.rule.app_farm_ydczfl_7000) {
                logger.log(`礼包${i + 1}(${giftConfig.num}积分)未开启领取，跳过`);
                continue;
            }
            // 检查积分是否足够
            const requiredScore = giftConfig.num || 0;
            if (currentScore < requiredScore) {
                logger.log(`礼包${i + 1}(${requiredScore}积分)积分不足，当前只有${currentScore}积分，跳过`);
                break;
            }
            // 领取礼包
            logger.log(`开始领取礼包${i + 1}(${requiredScore}积分)`);
            const exchange = await delayRequest({
                name: `领取${activityName}礼包${i + 1}(${requiredScore}积分)`,
                url: '{!nc}cgi_farm_mobile_vip',
                data: {
                    act: 'monthcharge_get',
                    id: i + 1,
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
                retryCount: 3,
            });
            if (exchange.ecode != 0) {
                logger.error(`领取${activityName}礼包${i + 1}失败`);
                return ErrCode.FAILED;
            }
            // 更新 flag
            limitMask = exchange.flag;
            logger.log(`领取${activityName}礼包${i + 1}成功,获得[${await utils.convertPkgToStr(exchange.pkg)}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function Farm30HuanLeFuDai({ activityName, activityType, activityId, logger, player, time, timestamp, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.farm_huanlefudai) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '2083001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        // 领vip奖励
        if (timestamp() < player.farm_vip_expired) {
            if (!time.isToday(activityData.vip_draw_ts)) {
                const exchangeResult = await delayRequest({
                    name: `领取VIP额外赠送的福袋`,
                    url: '{!nc}exchange',
                    data: {
                        act: '2083004',
                        id: '2',
                    },
                });
                if (exchangeResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                activityData.vt2110 = exchangeResult.vt2110;
                activityData.vt2111 = exchangeResult.vt2111;
                activityData.vip_draw_ts = timestamp();
            }
        }
        const activityInfo = await utils.getFarmActivityInfo(activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        for (let counter = 0; counter < 100; counter++) {
            const itemCount = activityData.vt2110 + activityData.vt2111;
            // 放鞭炮
            if (itemCount <= 0) {
                break;
            }
            if (!(await utils.isActivityLastDay(activityType, activityId))) {
                // 找到最大的礼包要开多少次才能领
                let giftMaxCount = 0;
                for (const giftLimitName in activityInfo.gift_limit) {
                    if (Number(activityInfo.gift_limit[giftLimitName]) > giftMaxCount) {
                        giftMaxCount = Number(activityInfo.gift_limit[giftLimitName]);
                    }
                }
                // 今天已经开够了
                if (activityData.l_times >= giftMaxCount) {
                    break;
                }
                // 福袋加上已开次数 是否满足最大的礼包礼包需求次数
                if (activityData.l_times + itemCount < giftMaxCount) {
                    break;
                }
            }
            const kaiFudaiResult = await delayRequest({
                name: activityData.vt2110 > 0 ? '打开一个欢乐福袋' : '打开一个惊喜福袋',
                url: '{!nc}exchange',
                data: {
                    act: '2083002',
                    id: activityData.vt2110 > 0 ? '1' : '2',
                },
            });
            if (kaiFudaiResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt2110 = kaiFudaiResult.vt2110;
            activityData.vt2111 = kaiFudaiResult.vt2111;
            activityData.l_limit = kaiFudaiResult.l_limit;
            activityData.l_times = kaiFudaiResult.l_times;
            activityData.l_jf = kaiFudaiResult.l_jf;
            const rewardStr = await utils.convertPkgToStr(kaiFudaiResult.pkg);
            logger.log(`打开福袋获得奖励，获得[${rewardStr}]`);
        }
        // 领取累计礼包
        for (const giftLimitName in activityInfo.gift_limit) {
            // 次数不足 不能领取
            if (activityData.l_times < Number(activityInfo.gift_limit[giftLimitName])) {
                continue;
            }
            // 1 2 ...
            const giftId = Number(giftLimitName.substring(1));
            // 0x0001 0x0010 ...
            const limitMask = 0x0001 << (giftId - 1);
            // 已经领了
            if (activityData.l_limit & limitMask) {
                continue;
            }
            const exchangeResult = await delayRequest({
                name: `领取福袋累计礼包${giftId}`,
                url: '{!nc}exchange',
                data: {
                    act: '2083006',
                    id: giftId,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt2110 = exchangeResult.vt2110;
            activityData.vt2111 = exchangeResult.vt2111;
            activityData.l_limit = exchangeResult.l_limit;
            activityData.vt1996 = exchangeResult.vt1996;
            activityData.l_times = exchangeResult.l_times;
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得福袋累计礼包${giftId}奖励，获得[${rewardStr}]`);
        }
        // 积分兑换礼包
        if (!player.rule.farm_huanlefudai_exchange) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        for (let counter = 0; counter < 100; counter++) {
            // 找到能兑换的最大的礼包
            let exchangeLimitNameBest = null;
            for (const exchangeLimitName in activityInfo.exchange_limit) {
                if (activityData.l_jf < Number(activityInfo.exchange_limit[exchangeLimitName])) {
                    continue;
                }
                if (!exchangeLimitNameBest ||
                    Number(activityInfo.exchange_limit[exchangeLimitName]) >
                        Number(activityInfo.exchange_limit[exchangeLimitNameBest])) {
                    exchangeLimitNameBest = exchangeLimitName;
                }
            }
            // 没有能兑换的
            if (!exchangeLimitNameBest) {
                break;
            }
            const giftId = Number(exchangeLimitNameBest.substring(1));
            const exchangeResult = await delayRequest({
                name: `消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换丰收好礼积分礼包${giftId}`,
                url: '{!nc}exchange',
                data: {
                    act: '2083003',
                    id: giftId,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.l_jf = activityInfo.l_jf;
            activityData.vt2110 = activityInfo.vt2110;
            activityData.vt2111 = activityInfo.vt2111;
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得福袋积分礼包${giftId}奖励，获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function Farm30HuoYueLiBao({ activityName, activityType, activityId, logger, player, request, utils, ErrCode, delayRequest }) {
    async function activityLogic() {
        if (!player.rule.farm_huoyuelibao) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        async function getGuardInfo() {
            const ret = await request({
                name: '获取守卫信息',
                url: '{!nc}magicquery',
                data: { uin: player.uin, uid: player.uid, act: 2010058, from: 1 }
            });
            return ret.ecode == 0 ? ret : null;
        }
        async function feedFruit(heroIndex, cropId, num) {
            const ret = await request({
                name: `给守卫[${heroIndex}]补普通果子`,
                url: '{!nc}magicexchange',
                data: { uin: player.uin, uid: player.uid, act: 2010007, index: heroIndex, id: cropId, num }
            });
            if (ret.ecode == 0) {
                logger.log(`给守卫[${heroIndex}]补普通果子x${num}成功`);
            }
            else {
                logger.log(`给守卫[${heroIndex}]补普通果子失败,${ret?.direction || '未知错误'}`);
            }
            return ret;
        }
        /**
         * 自动找一个缺少血量的守卫补一颗普通体力果实
         */
        async function autoFeedNormalFruit() {
            const guardData = await getGuardInfo();
            if (!guardData)
                return;
            const fruit = guardData.crop.find(c => c.crop_id == 4 && c.crop_num > 0);
            if (!fruit) {
                logger.log('没有普通体力果实可用');
                return;
            }
            const hero = guardData.hero.find(h => h.leftPhysical < h.physical);
            if (!hero) {
                logger.log('没有需要补血的守卫');
                return;
            }
            await feedFruit(hero.heroIndex, 4, 1);
        }
        await autoFeedNormalFruit();
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '2221001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        const activityInfo = await utils.getFarmActivityInfo(activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        for (let week = 1; week <= activityData.week; ++week) {
            for (let giftId = 1; giftId <= 5; giftId++) {
                const infoKey = `l${(week - 1) * 5 + giftId}`;
                // 分数不够
                if (activityData[`l_score_${week}`] < Number(activityInfo[infoKey])) {
                    continue;
                }
                const giftStates = activityData[`l_draw_${week}`].toString().split('').reverse();
                // 这个已经领了
                if (giftStates[giftId - 1] == '1') {
                    continue;
                }
                const exchangeResult = await delayRequest({
                    name: `领取农场第[${week}]周活跃礼包${giftId}`,
                    url: '{!nc}exchange',
                    data: {
                        act: '2221002',
                        week: week,
                        id: giftId,
                    },
                });
                if (exchangeResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                activityData.l_draw_1 = exchangeResult.l_draw_1;
                activityData.l_draw_2 = exchangeResult.l_draw_2;
                activityData.l_draw_3 = exchangeResult.l_draw_3;
                activityData.l_draw_4 = exchangeResult.l_draw_4;
                const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
                logger.log(`获得农场第[${week}]周活跃礼包${giftId}奖励，获得[${rewardStr}]`);
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function Farm30ShenHaiZhuanZhuanLe({ activityName, activityType, activityId, logger, player, time, timestamp, utils, ErrCode, delayRequest }) {
    async function activityLogic() {
        if (!player.rule.farm_zhuanzhuanle) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '1121001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        const activityInfo = await utils.getFarmActivityInfo(activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        // 领vip奖励
        if (timestamp() < player.farm_vip_expired) {
            if (!time.isToday(activityData.vip_daily)) {
                const exchangeResult = await delayRequest({
                    name: `领取VIP额外赠送的抽奖券`,
                    url: '{!nc}exchange',
                    data: {
                        act: '1121003',
                        id: '1',
                    },
                });
                if (exchangeResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                activityData.vip_once = exchangeResult.vip_once;
                activityData.vip_daily = exchangeResult.vip_daily;
                activityData.vt2073 = exchangeResult.vt2073;
                if (activityData.pkg && activityData.pkg.length > 0) {
                    const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
                    logger.log(`获得额外奖励，获得[${rewardStr}]`);
                }
            }
        }
        if (player.rule.farm_zhuanzhuanle_exchange) {
            for (let counter = 0; counter < 100; counter++) {
                const itemCount = activityData.vt2073;
                if (itemCount <= 0) {
                    break;
                }
                if (!(await utils.isActivityLastDay(activityType, activityId))) {
                    // 找到最大的礼包要开多少次才能领
                    let giftMaxCount = 40;
                    if (player.rule.farm_zhuanzhuanle_exchangeon20) {
                        giftMaxCount = 20;
                    }
                    // 今天已经开够了
                    if (activityData.cnt >= giftMaxCount) {
                        break;
                    }
                    // 福袋加上已开次数 是否满足最大的礼包礼包需求次数
                    if (activityData.cnt + itemCount < giftMaxCount) {
                        break;
                    }
                }
                const exchangeResult = await delayRequest({
                    name: '使用抽奖券转动转盘一次',
                    url: '{!nc}exchange',
                    data: {
                        act: '1121002',
                    },
                });
                if (exchangeResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                activityData.vt2073 = exchangeResult.vt2073;
                activityData.cnt = exchangeResult.cnt;
                activityData.l_has_picked = exchangeResult.l_has_picked;
                const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
                logger.log(`转动转盘获得奖励，获得[${rewardStr}]`);
            }
        }
        // 领取累计礼包
        const needCount = [0, 10, 20, 40];
        for (let giftId = 1; giftId <= 3; giftId++) {
            // 次数不足 不能领取
            if (activityData.cnt < needCount[giftId]) {
                continue;
            }
            // 0x0001 0x0010 ...
            const limitMask = 0x0001 << (giftId - 1);
            // 已经领了
            if (activityData.step_draw & limitMask) {
                continue;
            }
            const exchangeResult = await delayRequest({
                name: `领取深海转转乐累计礼包${giftId}`,
                url: '{!nc}exchange',
                data: {
                    act: '1121004',
                    id: giftId,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.step_draw |= limitMask;
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得深海转转乐累计礼包${giftId}奖励，获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function Farm30TanSuoTaoHuaYuan({ activityName, activityType, activityId, logger, player, time, timestamp, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.farm_tansuotaohuayuan) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '2098001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        // 领vip奖励
        if (timestamp() < player.farm_vip_expired) {
            if (!time.isToday(activityData.vip_draw_ts)) {
                const exchangeResult = await delayRequest({
                    name: `领取VIP额外赠送的体力`,
                    url: '{!nc}exchange',
                    data: {
                        act: '2098004',
                        id: '2',
                    },
                });
                if (exchangeResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                activityData.vt1843 = exchangeResult.vt1843;
                activityData.vip_draw_ts = timestamp();
            }
        }
        // 积分兑换礼包
        if (!player.rule.farm_tansuotaohuayuan_exchange) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        const activityInfo = await utils.getFarmActivityInfo(activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        // l_42391: number; // 白桃花 3,4  3.5
        // l_42392: number; // 粉桃花 2,3  2.5
        // l_42393: number; // 红桃花 1,2  1.5
        const exchangeNeedItem = [
            [0, 0],
            [1, 2],
            [2, 3],
            [1, 3],
            [2, 3],
        ];
        const useTiliGetItem = [0, 3.5, 2.5, 1.5];
        for (let counter = 0; counter < 100; counter++) {
            for (const key of Object.keys(activityInfo.exchange_limit).sort((a, b) => Number(activityInfo.exchange_limit[b]) - Number(activityInfo.exchange_limit[a]))) {
                const giftId = Number(key.substring(1));
                const curItem0Count = activityData['l_4239' + exchangeNeedItem[giftId][0]];
                const curItem1Count = activityData['l_4239' + exchangeNeedItem[giftId][1]];
                const exchangeNeed = Number(activityInfo.exchange_limit[key]);
                if (curItem0Count >= exchangeNeed && curItem1Count >= exchangeNeed) {
                    // 两种道具数量都够了 直接兑换
                    const exchangeResult = await delayRequest({
                        name: `兑换桃花好礼礼包${giftId}`,
                        url: '{!nc}exchange',
                        data: {
                            act: '2098003',
                            id: giftId,
                        },
                    });
                    if (exchangeResult.ecode != 0) {
                        return ErrCode.FAILED;
                    }
                    activityData.l_42391 = exchangeResult.l_42391;
                    activityData.l_42392 = exchangeResult.l_42392;
                    activityData.l_42393 = exchangeResult.l_42393;
                    activityData.vt1843 = exchangeResult.vt1843;
                    const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
                    logger.log(`获得桃花好礼礼包${giftId}奖励，获得[${rewardStr}]`);
                    continue;
                }
                const item0NeedTili = Math.max(0, Math.ceil((exchangeNeed - curItem0Count) / useTiliGetItem[giftId]));
                const item1NeedTili = Math.max(0, Math.ceil((exchangeNeed - curItem1Count) / useTiliGetItem[giftId]));
                if (activityData.vt1843 > 0 && item0NeedTili + item1NeedTili <= activityData.vt1843) {
                    // 体力使用完了可能够
                    const id = item0NeedTili > 0 ? exchangeNeedItem[giftId][0] : exchangeNeedItem[giftId][1];
                    const names = ['', '白', '粉', '红'];
                    const exchangeResult = await delayRequest({
                        name: `探索${names[id]}桃花源一次`,
                        url: '{!nc}exchange',
                        data: {
                            act: '2098002',
                            id: id,
                        },
                    });
                    if (exchangeResult.ecode != 0) {
                        return ErrCode.FAILED;
                    }
                    activityData.l_42391 = exchangeResult.l_42391;
                    activityData.l_42392 = exchangeResult.l_42392;
                    activityData.l_42393 = exchangeResult.l_42393;
                    activityData.vt1843 = exchangeResult.vt1843;
                    const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
                    logger.log(`获得探索${giftId}奖励，获得[${rewardStr}]`);
                    continue;
                }
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function Farm30TongNianJiYi({ activityName, activityType, activityId, logger, player, time, timestamp, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.farm_tongnianjiyi) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '2036001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        // 领vip奖励
        if (timestamp() < player.farm_vip_expired) {
            if (!time.isToday(activityData.vip_draw_ts)) {
                const exchangeResult = await delayRequest({
                    name: `领取VIP额外赠送的次数`,
                    url: '{!nc}exchange',
                    data: {
                        act: '2036005',
                        id: '2',
                    },
                });
                if (exchangeResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                activityData.vt1982 = exchangeResult.vt1982;
                activityData.vt1983 = exchangeResult.vt1983;
                activityData.vt1984 = exchangeResult.vt1984;
                activityData.vt1985 = exchangeResult.vt1985;
                activityData.vip_draw_ts = timestamp();
            }
        }
        const activityInfo = await utils.getFarmActivityInfo(activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        for (let counter = 0; counter < 100; counter++) {
            let kabaoId = 0;
            if (activityData.vt1982 > 0) {
                kabaoId = 1;
            }
            else if (activityData.vt1983 > 0) {
                kabaoId = 2;
            }
            else if (activityData.vt1984 > 0 || activityData.vt1985 > 0) {
                kabaoId = 3;
            }
            if (!kabaoId) {
                break;
            }
            const kaiBaoResult = await delayRequest({
                name: `打开童年卡包${kabaoId}`,
                url: '{!nc}exchange',
                data: {
                    act: '2036002',
                    id: kabaoId,
                },
            });
            if (kaiBaoResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt1982 = kaiBaoResult.vt1982;
            activityData.vt1983 = kaiBaoResult.vt1983;
            activityData.vt1984 = kaiBaoResult.vt1984;
            activityData.vt1985 = kaiBaoResult.vt1985;
            const rewardStr = await utils.convertPkgToStr(kaiBaoResult.pkg);
            logger.log(`打开童年卡包获得奖励，获得[${rewardStr}]`);
        }
        if (!player.rule.farm_tongnianjiyi_exchange) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        // 集卡册
        for (let counter = 0; counter < 100; counter++) {
            let name = '';
            let id = 0;
            let type = 0;
            let score = 0;
            if (activityData.l_1 > 0 &&
                activityData.l_2 > 0 &&
                activityData.l_3 > 0 &&
                activityData.l_4 > 0 &&
                activityData.l_5 > 0 &&
                activityData.l_6 > 0) {
                id = 3;
                name = '弹珠x1 弹弓x1 陀螺x1 纸飞机x1 象棋x1 彩笔x1';
                score = 10;
            }
            else if (activityData.l_1 > 0 && activityData.l_2 > 0 && activityData.l_3 > 0) {
                id = 1;
                name = '弹珠x1 弹弓x1 陀螺x1';
                score = 4;
            }
            else if (activityData.l_4 > 0 && activityData.l_5 > 0 && activityData.l_6 > 0) {
                id = 2;
                name = '纸飞机x1 象棋x1 彩笔x1';
                score = 4;
            }
            else {
                id = 4;
                score = 1;
                if (activityData.l_1 > 0) {
                    type = 1;
                    name = '弹珠x1';
                }
                else if (activityData.l_2 > 0) {
                    type = 2;
                    name = '弹弓x1';
                }
                else if (activityData.l_3 > 0) {
                    type = 3;
                    name = '陀螺x1';
                }
                else if (activityData.l_4 > 0) {
                    type = 4;
                    name = '纸飞机x1';
                }
                else if (activityData.l_5 > 0) {
                    type = 5;
                    name = '象棋x1';
                }
                else if (activityData.l_6 > 0) {
                    type = 6;
                    name = '彩笔x1';
                }
                else {
                    break;
                }
            }
            const exchangeResult = await delayRequest({
                name: `使用[${name}]兑换[积分x${score}]`,
                url: '{!nc}exchange',
                data: {
                    act: '2036003',
                    id: id,
                    type: type,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            if (id == 3 || id == 1) {
                activityData.l_1--;
                activityData.l_2--;
                activityData.l_3--;
            }
            if (id == 3 || id == 2) {
                activityData.l_4--;
                activityData.l_5--;
                activityData.l_6--;
            }
            if (id == 4) {
                activityData[`l_${type}`]--;
            }
            activityData.l_jf += score;
        }
        // 积分兑换礼包
        for (let counter = 0; counter < 100; counter++) {
            // 找到能兑换的最大的礼包
            let exchangeLimitNameBest = null;
            for (const exchangeLimitName in activityInfo.exchange_limit) {
                if (activityData.l_jf < Number(activityInfo.exchange_limit[exchangeLimitName])) {
                    continue;
                }
                if (!exchangeLimitNameBest ||
                    Number(activityInfo.exchange_limit[exchangeLimitName]) >
                        Number(activityInfo.exchange_limit[exchangeLimitNameBest])) {
                    exchangeLimitNameBest = exchangeLimitName;
                }
            }
            // 没有能兑换的
            if (!exchangeLimitNameBest) {
                break;
            }
            const giftId = Number(exchangeLimitNameBest.substring(1));
            const exchangeResult = await delayRequest({
                name: `消耗[积分x${activityInfo.exchange_limit[exchangeLimitNameBest]}]兑换童年记忆积分礼包${giftId}`,
                url: '{!nc}exchange',
                data: {
                    act: '2036004',
                    id: giftId,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.l_jf -= Number(activityInfo.exchange_limit[exchangeLimitNameBest]);
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得童年记忆积分礼包${giftId}奖励，获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function Farm30XianHuangDianJiang({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.farm_xianhuangdianjiang) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        let activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '2054001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        if (player.rule.farm_xianhuangdianjiang_bet) {
            let itemCount = 0, key = null;
            for (let activityDataKey in activityData) {
                if (activityDataKey.startsWith('vt') && !activityDataKey.startsWith('vt1') && activityData[activityDataKey] > 0) {
                    itemCount = activityData[activityDataKey];
                    key = activityDataKey;
                    break;
                }
            }
            for (let counter = 0; counter < 100; counter++) {
                // 放鞭炮
                if (itemCount <= 0) {
                    break;
                }
                const choujiangResult = await delayRequest({
                    name: '仙皇点将中抽奖一次',
                    url: '{!nc}exchange',
                    data: {
                        act: '2054002',
                        ci: 1,
                    },
                });
                if (choujiangResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                activityData.l_times = choujiangResult.times;
                activityData.vt1868 = choujiangResult.vt1868;
                activityData.vt1869 = choujiangResult.vt1869;
                itemCount = choujiangResult[key] || --itemCount;
                const rewardStr = await utils.convertPkgToStr(choujiangResult.pkg);
                logger.log(`获得仙皇点将抽奖奖励，获得[${rewardStr}]`);
            }
        }
        const activityInfo = await utils.getFarmActivityInfo(activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        // 积分兑换礼包
        if (!player.rule.farm_xianhuangdianjiang_exchange) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        for (let counter = 0; counter < 100; counter++) {
            // 找到能兑换的最大的礼包
            let maxCount = 0;
            let maxGiftId = 0;
            for (let giftId = 1; giftId <= 6; giftId++) {
                const limitName = `l${giftId}`;
                if (!activityInfo.exchange_limit[limitName]) {
                    continue;
                }
                if (giftId <= 3) {
                    // 不够
                    if (activityData.vt1868 < Number(activityInfo.exchange_limit[limitName])) {
                        continue;
                    }
                }
                else {
                    // 不够
                    if (activityData.vt1869 < Number(activityInfo.exchange_limit[limitName])) {
                        continue;
                    }
                }
                // 上限了
                if (giftId == 1) {
                    if (activityData.l_limit1 >= Number(activityInfo.exchange_limit[`l7`])) {
                        continue;
                    }
                }
                if (giftId == 2) {
                    if (activityData.l_limit2 >= Number(activityInfo.exchange_limit[`l8`])) {
                        continue;
                    }
                }
                if (!maxGiftId || Number(activityInfo[limitName]) > maxCount) {
                    maxGiftId = giftId;
                    maxCount = Number(activityInfo[limitName]);
                }
            }
            // 没有能兑换的
            if (!maxGiftId) {
                break;
            }
            const exchangeResult = await delayRequest({
                name: `兑换一个仙皇点将礼包${maxGiftId}`,
                url: '{!nc}exchange',
                data: {
                    act: '2054003',
                    id: maxGiftId,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt1868 = exchangeResult.vt1868;
            activityData.vt1869 = exchangeResult.vt1869;
            activityData.vt2204 = exchangeResult.vt2204;
            activityData.vt2628 = exchangeResult.vt2628;
            activityData.vt2660 = exchangeResult.vt2660;
            activityData.vt3031 = exchangeResult.vt3031;
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得仙皇点将礼包${maxGiftId}奖励，获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function Farm30XinCunHongBao({ activityName, activityType, activityId, cache, logger, player, timestamp, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.farm_xincunhongbao) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '2228001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        // 领vip奖励
        if (timestamp() < player.farm_vip_expired && !cache.get('farm_xincunhongbao_today_get')) {
            const exchangeResult = await delayRequest({
                name: `领取农场新春VIP红包`,
                url: '{!nc}exchange',
                data: {
                    act: '2228003',
                },
            });
            if (exchangeResult.direction && exchangeResult.direction == '已领取') {
                cache.set('farm_xincunhongbao_today_get', 1, 'tomorrow');
            }
            else if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            if (exchangeResult.ecode == -11 || exchangeResult.ecode == 0 || exchangeResult.ecode == -10) {
                cache.set('farm_xincunhongbao_today_get', 1, 'tomorrow');
            }
            else {
                cache.set('farm_xincunhongbao_today_get', 1, 'now', 5 * 60 * 60);
            }
        }
        const activityInfo = await utils.getFarmActivityInfo(activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        // 积分兑换礼包
        if (!player.rule.farm_xincunhongbao_exchange) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        for (let counter = 0; counter < 100; counter++) {
            // 找到能兑换的最大的礼包
            let maxCount = 0;
            let maxGiftId = 0;
            for (let giftId = 1; giftId <= 6; giftId++) {
                const limitName = `l${giftId}`;
                if (!activityInfo[limitName]) {
                    continue;
                }
                // 不够
                if (activityData.vt2637 < Number(activityInfo[limitName])) {
                    continue;
                }
                const limitMask = 0x0001 << (giftId - 1);
                // 已经领了
                if (activityData.l_exchange & limitMask) {
                    continue;
                }
                if (!maxGiftId || Number(activityInfo[limitName]) > maxCount) {
                    maxGiftId = giftId;
                    maxCount = Number(activityInfo[limitName]);
                }
            }
            // 没有能兑换的
            if (!maxGiftId) {
                break;
            }
            const exchangeResult = await delayRequest({
                name: `兑换一个农场新春礼包${maxGiftId}`,
                url: '{!nc}exchange',
                data: {
                    act: '2228004',
                    id: maxGiftId,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt2637 -= maxCount;
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得农场新春礼包${maxGiftId}奖励，获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function Farm30XinXiangShiCheng({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.farm_xinxiangshicheng) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '2294001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        const activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        for (let counter = 0; counter < 100; counter++) {
            const itemCount = activityData.vt3007;
            // 放鞭炮
            if (itemCount <= 0) {
                break;
            }
            const exchangeResult = await delayRequest({
                name: `抽取一次`, url: '{!nc}exchange', data: {
                    act: '2294002', num: 1,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt3007 = exchangeResult.vt3007;
            activityData.vt3008 = exchangeResult.vt3008;
            activityData.totalcount = exchangeResult.totalcount;
            activityData.curaward = exchangeResult.curaward;
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得农场心想事成抽奖奖励，获得[${rewardStr}]`);
        }
        while (activityData.curaward < Math.floor(activityData.totalcount / 20)) {
            const exchangeResult = await delayRequest({
                name: `领取累计礼包${activityData.curaward + 1}`,
                url: '{!nc}exchange',
                data: {
                    act: '2294005'
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.curaward += 1;
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得农场心想事成累计礼包奖励，获得[${rewardStr}]`);
        }
        // 积分兑换礼包
        if (!player.rule.farm_xinxiangshicheng_exchange) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        for (let counter = 0; counter < 100; counter++) {
            // 找到能兑换的最大的礼包
            let exchangeLimitNameBest = null;
            const exchangeitems = activityInfo.exchangeitems.split(",");
            for (let i = 0; i < exchangeitems.length; i++) {
                const items = exchangeitems[i].split("_");
                if (Number(items[items.length - 3]) <= activityData.vt3008 && activityData.exlimit[i] < Number(items[items.length - 2])) {
                    exchangeLimitNameBest = { id: i + 1, name: items[items.length - 1], jf: items[items.length - 3] };
                    break;
                }
            }
            // 没有能兑换的
            if (!exchangeLimitNameBest) {
                break;
            }
            const exchangeResult = await delayRequest({
                name: `消耗[积分x${exchangeLimitNameBest.jf}]兑换礼包${exchangeLimitNameBest.name}`,
                url: '{!nc}exchange',
                data: {
                    act: '2294003',
                    id: exchangeLimitNameBest.id,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt3008 = exchangeResult.vt3008;
            activityData.vt3007 = exchangeResult.vt3007;
            activityData.exlimit = exchangeResult.exlimit;
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得农场心想事成积分兑换奖励，获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function Farm30ZhaoCaiMao({ activityName, activityType, activityId, logger, player, timestamp, utils, ErrCode, delayRequest }) {
    async function activityLogic() {
        if (!player.rule.farm_zhaocaimao) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityInfo = await utils.getFarmActivityInfo(activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '2109001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        const jingzuanData = await delayRequest({
            name: `查看农场晶钻数量信息`,
            url: '{!nc}cgi_farm_index',
            query: {
                mod: 'user',
                act: 'run',
                wd: '0',
            },
            retryCount: 3,
        });
        if (!Number.isInteger(jingzuanData.jingzuan)) {
            return ErrCode.FAILED;
        }
        for (let counter = 0; counter < 100; counter++) {
            const id = activityData.l_level + 1;
            if (id > 3 && timestamp() >= player.farm_vip_expired) {
                break;
            }
            const needKey = `need${id}`;
            if (!activityInfo.limit[needKey]) {
                break;
            }
            const needJinZuan = Number(activityInfo.limit[needKey]);
            if (jingzuanData.jingzuan < needJinZuan) {
                break;
            }
            const exchangeResult = await delayRequest({
                name: `农场消耗[晶钻x${needJinZuan}]招财一次`,
                url: '{!nc}exchange',
                data: {
                    act: '2109002',
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            jingzuanData.jingzuan -= needJinZuan;
            activityData.l_level++;
            jingzuanData.jingzuan += exchangeResult.add;
            logger.log(`招财获得[晶钻x${exchangeResult.add}], 当前总晶钻: ${jingzuanData.jingzuan}`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function FarmFriend({ activityName, activityType, activityId, cache, delay, logger, player, utils, ErrCode, delayRequest }) {
    async function activityLogic() {
        if (!player.rule.farm_friend) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        let activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}cgi_farm_friend',
            data: {
                act: 'fcbindex',
                appid: '353',
                platform: player.platform,
                version: player.version,
            },
            retryCount: 3,
        });
        if (activityData.ecode !== 0) {
            return ErrCode.FAILED;
        }
        if (!cache.get('farm_friend')) {
            const exchangeResult = await delayRequest({
                name: `${activityName}领取今日礼包`,
                url: '{!nc}cgi_farm_friend',
                data: {
                    act: 'fcbdaygift',
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
            });
            if (exchangeResult.direction && exchangeResult.direction === '已经领取过了') {
                cache.set('farm_friend', true, 'tomorrow');
            }
            else {
                if (exchangeResult.ecode !== 0) {
                    return ErrCode.FAILED;
                }
                cache.set('farm_friend', true, 'tomorrow');
                logger.log(`${activityName}领取今日礼包,获得[${await utils.convertPkgToStr(exchangeResult.pkg)}]`);
            }
        }
        await delay(1);
        await delayRequest({
            name: `${activityName}邀请更多人`,
            url: '{!nc}cgi_farm_friend',
            data: {
                act: 'fcbshare',
                appid: '353',
                platform: player.platform,
                version: player.version,
            },
        });
        activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}cgi_farm_friend',
            data: {
                act: 'fcbindex',
                appid: '353',
                platform: player.platform,
                version: player.version,
            },
            retryCount: 3,
        });
        const activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        let i = 1;
        for (const [key, value] of Object.entries(activityInfo.taskGift)) {
            if (activityData.totalscore < Number(value.taskName.replace('唤友积分', ''))) {
                break;
            }
            if (activityData.bit == 0 || !activityData.bit.toString(2).split('').reverse()[i - 1] || (activityData.bit.toString(2).split('').reverse()[i - 1] && activityData.bit.toString(2).split('').reverse()[i - 1] == '0')) {
                // index 1-福牛 2-虎娃 3-功夫兔 4-祥龙 5-碎片 6-铂金
                if (player.rule.farm_friend_no && Number(value.taskName.replace('唤友积分', '')) == 260) {
                    logger.log(`${activityName}${value.taskName}已跳过领取`);
                    continue;
                }
                const exchangeResult = await delayRequest({
                    name: `领取${activityName}${value.taskName}`,
                    url: '{!nc}cgi_farm_friend',
                    data: {
                        act: 'fcbscoregift',
                        id: Number(key) - 1,
                        appid: '353',
                        platform: player.platform,
                        version: player.version,
                    },
                });
                if (exchangeResult.ecode !== 0) {
                    return ErrCode.FAILED;
                }
                logger.log(`${activityName}${value.taskName}成功,获得[${await utils.convertPkgToStr(exchangeResult.pkg)}]`);
            }
            i++;
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function FarmMuGuang({ activityName, activityType, activityId, allowFreeOffer, logger, player, time, utils, ErrCode, delayRequest }) {
    async function activityLogic() {
        if (!player.rule.farm_muguang) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        for (let i = 0; i < 2; i++) {
            const activityData = await delayRequest({
                name: `查看${activityName}信息`,
                url: '{!nc}query',
                data: {
                    act: '2404001',
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
                retryCount: 3,
            });
            if (activityData.ecode != 0) {
                return ErrCode.FAILED;
            }
            for (const task of activityData.taskList) {
                if (task.flag == 0 /*&& task.value >= (taskList.find(item => item.taskid == task.taskid)).value*/) {
                    if (!activityData.l_gift) {
                        const exchangeResult = await delayRequest({
                            name: `领取${activityName}-任务${String(task.taskid).slice(-2)}奖励`,
                            url: '{!nc}exchange',
                            data: {
                                act: '2404002',
                                appid: '353',
                                id: task.taskid,
                                platform: player.platform,
                                version: player.version,
                            },
                        });
                        if (exchangeResult.ecode != 0) {
                            // return ErrCode.FAILED;
                        }
                        else {
                            logger.log(`领取${activityName}-任务${String(task.taskid).slice(-2)}奖励成功,获得[${await utils.convertPkgToStr(exchangeResult.pkg)}]`);
                        }
                    }
                }
            }
        }
        // ===== 功德商店：活动最后一天晚上8点后自动兑换（消耗草还丹vt10017） =====
        if (player.rule.farm_muguang_gongde) {
            const gdData = await delayRequest({
                name: `查看${activityName}功德商店`,
                url: '{!nc}query',
                data: {
                    act: '2405001',
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
                retryCount: 3,
            });
            if (gdData.ecode == 0) {
                let vt = gdData.vt10017 || 0;
                const isLastDay = await utils.isActivityLastDay(activityType, activityId);
                if (isLastDay && time.getHours() >= 20) {
                    // [道具id, 限购, 价格]
                    const goods = [['8', 5, 30], ['9', 5, 15], ['10', 5, 15], ['11', 50, 28], ['13', 50, 10]];
                    for (const [id, limit, price] of goods) {
                        let cnt = gdData['limit' + id] || 0;
                        while (vt >= price && cnt < limit) {
                            const ex = await delayRequest({
                                name: `${activityName}功德商店兑换[${id}](${cnt + 1}/${limit})`,
                                url: '{!nc}exchange',
                                data: {
                                    act: '2405002',
                                    appid: '353',
                                    id: 3000 + Number(id),
                                    num: 1,
                                    platform: player.platform,
                                    version: player.version,
                                },
                            });
                            if (ex.pkg) {
                                cnt++;
                                vt -= price;
                                logger.log(`${activityName}功德商店兑换[${id}]成功,获得[${utils.convertPkgToStr(ex.pkg)}]`);
                            }
                            else {
                                logger.warn(`${activityName}功德商店兑换[${id}]失败: ${ex.direction || '未知原因'}`);
                                break;
                            }
                        }
                    }
                }
            }
        }
        // ===== 神仙典籍：解锁图鉴 =====
        if (player.rule.farm_muguang_dianji) {
            const djData = await delayRequest({
                name: `查看${activityName}神仙典籍`,
                url: '{!nc}query',
                data: {
                    act: '2407001',
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
                retryCount: 3,
            });
            if (djData.ecode == 0 && djData.flag && djData.flag.length >= 1) {
                const vts = [20201, 20202, 20203, 20204, 20205];
                for (let k = 0; k < 5; k++) {
                    if (djData['vt' + vts[k]] && (djData.flag[0] & (1 << k)) == 0) {
                        const ex = await delayRequest({
                            name: `${activityName}解锁图鉴[${k + 1}]`,
                            url: '{!nc}exchange',
                            data: {
                                act: '2407002',
                                appid: '353',
                                id: k + 1,
                                platform: player.platform,
                                version: player.version,
                            },
                        });
                        if (ex.pkg) {
                            logger.log(`${activityName}解锁图鉴[${k + 1}]成功,获得[${utils.convertPkgToStr(ex.pkg)}]`);
                        }
                        else {
                            logger.warn(`${activityName}解锁图鉴[${k + 1}]失败: ${ex.direction || '未知原因'}`);
                        }
                    }
                }
            }
        }
        if (!player.rule.farm_muguang_exchange) {
            return ErrCode.SUCCESSED;
        }
        const activityScData = await delayRequest({
            name: `查看${activityName}商城信息`,
            url: '{!nc}query',
            data: {
                act: '2406001',
                id: 4,
                appid: '353',
                platform: player.platform,
                version: player.version,
            },
            retryCount: 3,
        });
        if (activityScData.ecode != 0) {
            return ErrCode.FAILED;
        }
        if (activityScData.limit1 == 0 && allowFreeOffer('2406002')) {
            const exchangeResult = await delayRequest({
                name: `${activityName}商城零元购`,
                url: '{!nc}exchange',
                data: {
                    act: '2406002',
                    appid: '353',
                    id: 4001,
                    num: 1,
                    platform: player.platform,
                    version: player.version,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            logger.log(`${activityName}商城零元购成功,获得[${await utils.convertPkgToStr(exchangeResult.pkg)}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function FarmPartConversion({ activityName, activityType, activityId, logger, player, utils, cache, ErrCode, delayRequest }) {
    const CONVERTER_DEFS = [{ "key": "app_farm_partConversion_order_xsmpy", "name": "小生命瓶转换器", "match": "小生命瓶", "defOrder": "3,2,6,1,4,5", "toolsKey": "app_farm_partConversion_tools_xsmpy" }, { "key": "app_farm_partConversion_order_gjsp", "name": "工具碎片转换器", "match": "工具碎片", "defOrder": "1,4,2,3,5,6", "toolsKey": "app_farm_partConversion_tools_gjsp" }, { "key": "app_farm_partConversion_order_cjjj", "name": "赤晶结晶转换器", "match": "赤晶结晶", "defOrder": "1,4,2,3,5,6", "toolsKey": "app_farm_partConversion_tools_cjjj" }];
    function selectedToolNames(def) {
        const arr = player.rule[def.toolsKey];
        return Array.isArray(arr) ? arr.map(String) : [];
    }
    function nameMatched(tips, selNames) {
        const s = String(tips || '');
        return selNames.some((sel) => s.includes(sel) || sel.includes(s));
    }
    function parseHour(timeStr) {
        if (!timeStr || typeof timeStr !== 'string')
            return 21;
        const parts = timeStr.split(':');
        const hour = parseInt(parts[0], 10);
        return isNaN(hour) ? 21 : hour;
    }
    function parseOrder(raw, defOrder, size) {
        const src = String(raw || defOrder || '');
        const seen = new Set();
        const out = [];
        for (const part of src.split(/[,，\s]+/)) {
            const n = parseInt(part, 10);
            if (isNaN(n) || n < 1 || n > size || seen.has(n))
                continue;
            seen.add(n);
            out.push(n);
        }
        for (let i = 1; i <= size; i++) {
            if (!seen.has(i))
                out.push(i);
        }
        return out;
    }
    async function activityLogic() {
        if (!player.rule.app_farm_partConversion) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        // 获取全部转换器活动实例（兼容数组/单对象返回）
        let infos = [];
        try {
            const all = await utils.getFarmActivityInfo();
            if (Array.isArray(all)) {
                infos = all.filter((a) => a && Array.isArray(a.left_item) && Array.isArray(a.right_item));
            }
            else if (all && Array.isArray(all.left_item) && Array.isArray(all.right_item)) {
                infos = [all];
            }
        }
        catch (e) { /* 降级走 getActivityInfo */ }
        if (infos.length === 0) {
            const one = await utils.getActivityInfo(activityType, activityId);
            if (one)
                infos = Array.isArray(one) ? one : [one];
        }
        infos = infos.filter((a) => a && Array.isArray(a.left_item) && Array.isArray(a.right_item));
        if (infos.length === 0) {
            logger.log(`${activityName}未获取到转换器活动信息`);
            return ErrCode.FAILED;
        }
        // 缓存各实例的转换道具/兑换物品名，供规则页弹窗展示（每次运行都刷新）
        try {
            cache.set('ptc_names', JSON.stringify(infos.map((a) => ({
                tools: a.left_item.map((i) => String(i.tips || '')),
                exItems: a.right_item.map((i) => String(i.tips || '')),
            }))), 'forever');
        }
        catch (e) { /* 缓存失败不影响主流程 */ }
        const exTime = String(player.rule.app_farm_partConversion_exTime || '21:00');
        const limitHour = parseHour(exTime);
        const isLastDay = await utils.isActivityLastDay(activityType, activityId);
        const nowHour = new Date().getHours();
        let handled = 0;
        for (const info of infos) {
            const tips = info.left_item.map((i) => String(i.tips || '')).join(',');
            const def = CONVERTER_DEFS.find((d) => tips.includes(d.match));
            if (!def)
                continue;
            handled++;
            if (!isLastDay) {
                logger.log(`${activityName}[${def.name}]今天不是活动最后一天，兑换将在最后一天${exTime}后执行，跳过`);
                continue;
            }
            if (nowHour < limitHour) {
                logger.log(`${activityName}[${def.name}]当前${nowHour}点未到兑换时间${exTime}，等待中`);
                continue;
            }
            logger.log(`${activityName}[${def.name}]活动最后一天且已过${exTime}，开始兑换`);
            await processConverter(info, def);
        }
        if (handled === 0) {
            logger.log(`${activityName}未识别到已知转换器实例`);
            return ErrCode.FAILED;
        }
        return ErrCode.SUCCESSED;
    }
    async function processConverter(info, def) {
        const rightItems = info.right_item;
        const leftItems = info.left_item;
        const data = await delayRequest({
            name: `${activityName}[${def.name}]查看数据`,
            url: '{!nc}cgi_common_activity',
            data: {
                act: 'ckdhb_exindex',
                appid: '353',
                platform: player.platform,
                version: player.version,
            },
            retryCount: 3,
        });
        if (data.ecode !== 0) {
            logger.log(`${activityName}[${def.name}]查看数据失败`);
            return ErrCode.FAILED;
        }
        const order = parseOrder(player.rule[def.key], def.defOrder, rightItems.length);
        logger.log(`${activityName}[${def.name}]兑换顺序: ${order.join(',')}`);
        for (const pos of order) {
            const item = rightItems[pos - 1];
            if (!item)
                continue;
            let remaining = (item.limit || 0) - (data[`ex${pos}`] || 0);
            if (remaining <= 0)
                continue;
            while (remaining > 0) {
                const needScore = item.jifen * remaining;
                if ((data.score || 0) < needScore) {
                    await convertScoreByNeed(leftItems, data, needScore, def);
                }
                const can = Math.min(remaining, Math.floor((data.score || 0) / item.jifen));
                if (can <= 0) {
                    logger.log(`${activityName}[${def.name}]积分不足且无道具可转换，结束兑换${item.tips}`);
                    break;
                }
                const before = remaining;
                await echangeItem(pos, can, item.tips, item.jifen * can, data, def.name);
                remaining = (item.limit || 0) - (data[`ex${pos}`] || 0);
                if (remaining >= before)
                    throw new Error("转换器兑换回执未推进次数");
            }
        }
        return ErrCode.SUCCESSED;
    }
    async function convertScoreByNeed(leftItems, data, needScore, def) {
        const currentScore = data.score || 0;
        const targetScore = currentScore + needScore;
        const selNames = selectedToolNames(def);
        if (selNames.length === 0) {
            logger.log(`${activityName}[${def.name}]未勾选任何转换道具，无法转换积分`);
            return false;
        }
        const allowItems = leftItems.filter((li) => nameMatched(li.tips, selNames));
        if (allowItems.length === 0) {
            logger.log(`${activityName}[${def.name}]勾选的转换道具与活动道具不匹配: ${leftItems.map((i) => i.tips).join('/')}`);
            return false;
        }
        for (let i = 0; i < allowItems.length; i++) {
            const leftItem = allowItems[i];
            const available = data[`item${leftItem.id}`] || 0;
            const maxPossible = Math.floor(available / (leftItem.num || 1));
            if (maxPossible <= 0)
                continue;
            // 只转够补上缺口所需的次数
            const needCount = Math.ceil(needScore / (leftItem.jifen || 1));
            const actual = Math.min(maxPossible, needCount);
            if (actual <= 0)
                continue;
            await changeScore(leftItem.index || i + 1, leftItem.num * actual, leftItem.tips, leftItem.jifen * actual, data, def.name);
            if ((data.score || 0) >= targetScore)
                return true;
        }
        return (data.score || 0) > currentScore;
    }
    async function changeScore(index, num, name, score, data, cname) {
        const res = await delayRequest({
            name: `${activityName}[${cname}]使用${name}x${num}兑换${score}积分`,
            url: '{!nc}cgi_common_activity',
            data: {
                act: 'ckdhb_convert',
                index: index,
                num: num,
                appid: '353',
                platform: player.platform,
                version: player.version,
            },
        });
        if (res.ecode !== 0) {
            logger.log(`${activityName}[${cname}]使用${name}x${num}兑换${score}积分失败,${res?.direction || '未知原因'}`);
            return ErrCode.FAILED;
        }
        logger.log(`${activityName}[${cname}]使用${name}x${num}兑换${score}积分成功`);
        for (const key in res) {
            if (data[key] !== undefined)
                data[key] = res[key];
        }
    }
    async function echangeItem(id, num, name, score, data, cname) {
        const res = await delayRequest({
            name: `${activityName}[${cname}]使用${score}积分兑换${name}x${num}`,
            url: '{!nc}cgi_common_activity',
            data: {
                act: 'ckdhb_ex',
                id: id,
                num: num,
                appid: '353',
                platform: player.platform,
                version: player.version,
            },
        });
        if (res.ecode !== 0) {
            logger.log(`${activityName}[${cname}]使用${score}积分兑换${name}x${num}失败,${res?.direction || '未知原因'}`);
            return ErrCode.FAILED;
        }
        logger.log(`${activityName}[${cname}]使用${score}积分兑换${name}x${num}成功,获得[${res?.s}]`);
        for (const key in res) {
            if (data[key] !== undefined)
                data[key] = res[key];
        }
    }
    return activityLogic();
}
export async function FarmSpring({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest }) {
    async function activityLogic() {
        if (!player.rule.farm_spring) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: {
                act: '2293001',
                appid: '353',
                platform: player.platform,
                version: player.version,
            },
            retryCount: 3,
        });
        if (activityData.ecode !== 0) {
            return ErrCode.FAILED;
        }
        if (activityData.award1 !== 1) {
            await exchange(1);
        }
        if (activityData.award2 !== 1) {
            await exchange(2);
        }
        async function exchange(id) {
            const exchangeResult = await delayRequest({
                name: `领取春节礼包奖励`,
                url: '{!nc}exchange',
                data: {
                    act: '2293002',
                    id: id,
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
            });
            if (exchangeResult.ecode == -10) {
                return ErrCode.SUCCESSED;
            }
            if (exchangeResult.ecode !== 0) {
                return ErrCode.FAILED;
            }
            logger.log(`领取春节礼包奖励成功,获得[${await utils.convertPkgToStr(exchangeResult.pkg)}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function FarmWuHuaMiXin({ activityName, activityType, activityId, cache, delay, logger, player, utils, ErrCode, delayRequest }) {
    let activityData = null;
    let activityInfo = null;
    let drawList = [];
    let gift = 0;
    function setFirstVtValue(value) {
        if (!activityData)
            return;
        for (const key in activityData) {
            if (key.startsWith('vt')) {
                activityData[key] = value;
                return;
            }
        }
    }
    function getVtValueFromObj(obj) {
        if (!obj)
            return 0;
        for (const key in obj) {
            if (key.startsWith('vt')) {
                return obj[key];
            }
        }
        return 0;
    }
    async function activityLogic() {
        if (!player.rule.farm_wuhuamixin) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: {
                act: '2401001',
                appid: '353',
                platform: player.platform,
                version: player.version,
            },
            retryCount: 3,
        });
        if (activityData.ecode !== 0) {
            return ErrCode.FAILED;
        }
        if (!cache.get('farm_wuhuamixin_1')) {
            const exchangeResult1 = await delayRequest({
                name: `${activityName}领取每日登陆汤圆`,
                url: '{!nc}exchange',
                data: {
                    act: '2401006',
                    id: 1,
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
            });
            if (exchangeResult1.ecode == 0) {
                setFirstVtValue(getVtValueFromObj(exchangeResult1));
                cache.set('farm_wuhuamixin_1', true, 'tomorrow');
            }
            if (exchangeResult1.ecode == -11) {
                cache.set('farm_wuhuamixin_1', true, 'tomorrow');
            }
        }
        if (!cache.get('farm_wuhuamixin_2')) {
            const exchangeResult2 = await delayRequest({
                name: `${activityName}领取每日任意充值汤圆`,
                url: '{!nc}exchange',
                data: {
                    act: '2401006',
                    appid: '353',
                    id: 2,
                    platform: player.platform,
                    version: player.version,
                    uIdx: player.uid,
                    uinY: player.uin,
                },
            });
            if (exchangeResult2.ecode == 0) {
                setFirstVtValue(getVtValueFromObj(exchangeResult2));
                cache.set('farm_wuhuamixin_2', true, 'tomorrow');
            }
            if (exchangeResult2.ecode == -11) {
                cache.set('farm_wuhuamixin_2', true, 'tomorrow');
            }
        }
        if (!cache.get('farm_wuhuamixin_3')) {
            const exchangeResult = await delayRequest({
                name: `${activityName}复制每日分享`,
                url: '{!nc}exchange',
                data: {
                    act: '2401005',
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
            });
            if (exchangeResult.ecode === 0) {
                const exchangeResult3 = await delayRequest({
                    name: `${activityName}领取每日分享汤圆`,
                    url: '{!nc}exchange',
                    data: {
                        act: '2401006',
                        appid: '353',
                        id: 3,
                        platform: player.platform,
                        version: player.version,
                        uIdx: player.uid,
                        uinY: player.uin,
                    },
                });
                if (exchangeResult3.ecode == 0) {
                    setFirstVtValue(getVtValueFromObj(exchangeResult3));
                    cache.set('farm_wuhuamixin_3', true, 'tomorrow');
                }
                if (exchangeResult3.ecode == -11) {
                    cache.set('farm_wuhuamixin_3', true, 'tomorrow');
                }
            }
        }
        if (!player.rule.farm_wuhuamixin_exchange) {
            return ErrCode.SUCCESSED;
        }
        activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        await generateDrawableIds();
        // 获取第一个vt变量名
        let vtKey = null;
        if (activityData) {
            for (const key in activityData) {
                if (key.startsWith('vt')) {
                    vtKey = key;
                    break;
                }
            }
        }
        if (vtKey && activityData[vtKey] > 0) {
            let i = 0;
            while (activityData[vtKey] > 0) {
                const exchangeResult = await delayRequest({
                    name: `${activityName}翻牌一次`,
                    url: '{!nc}exchange',
                    data: {
                        act: '2401002',
                        id: drawList[i],
                        appid: '353',
                        platform: player.platform,
                        version: player.version,
                    },
                });
                i++;
                if (exchangeResult.ecode == -21) {
                    continue;
                }
                for (let item in exchangeResult) {
                    if (item in activityData) {
                        activityData[item] = exchangeResult[item];
                    }
                }
                if (exchangeResult.ecode !== 0) {
                    return ErrCode.FAILED;
                }
                logger.log(`${activityName}翻牌一次成功,获得[${await utils.convertPkgToStr(exchangeResult.pkg)}]`);
                if (exchangeResult.rf == gift) {
                    logger.log(`恭喜你翻到大奖,即将进入下一层`);
                    await nextFloor();
                    // 重新获取vtKey，因为activityData可能被刷新
                    vtKey = null;
                    if (activityData) {
                        for (const key in activityData) {
                            if (key.startsWith('vt')) {
                                vtKey = key;
                                break;
                            }
                        }
                    }
                    i = 0;
                }
            }
        }
        return ErrCode.SUCCESSED;
    }
    async function generateDrawableIds() {
        const drawableIds = [];
        let floorConfig = activityInfo.config.draw_map[getCategory(activityData.floor) > activityInfo.config.draw_map.length - 1 ? activityInfo.config.draw_map.length - 1 : getCategory(activityData.floor)]; // 当前楼层配置
        const columns = ['f1', 'f2', 'f3', 'f4', 'f5', 'f6']; // 列定义
        for (let colIndex = 0; colIndex < columns.length; colIndex++) {
            const columnKey = columns[colIndex];
            const canDrawArray = [];
            for (let i = 1; i <= 4; i++) {
                canDrawArray.push(floorConfig['f' + i][colIndex]); // 获取该列的可抽奖数组
            }
            const currentStatus = activityData[columnKey]; // 当前列状态
            // 跳过无效配置或未开始的列
            if (!Array.isArray(canDrawArray))
                continue;
            // 解析已抽奖的行
            const drawnRows = await parseDrawnRows(currentStatus, floorConfig.gift);
            // 如果所有位置都已抽奖，则跳过此列
            if (!drawnRows) {
                return generateDrawableIds();
            }
            // 遍历每一行，生成可抽奖ID
            for (let rowIndex = 0; rowIndex < canDrawArray.length; rowIndex++) {
                const row = rowIndex + 1; // 行号从1开始
                if (canDrawArray[rowIndex] === 1 && !drawnRows.includes(row)) {
                    // 构造抽奖ID：十位数=列索引+1，个位数=行号
                    const drawId = (colIndex + 1) * 10 + row;
                    drawableIds.push(drawId);
                }
            }
        }
        drawList = drawableIds;
        gift = floorConfig.gift;
        return { "drawList": drawableIds, "gift": floorConfig.gift };
    }
    async function parseDrawnRows(status, gift) {
        const rows = [];
        if (status === 0) {
            return rows;
        }
        // 将数字转换为字符串
        const numStr = status.toString().split('').reverse().join('');
        let j = 1;
        // 每隔两位进行切割
        for (let i = 0; i < numStr.length; i += 2) {
            if (numStr.slice(i, i + 2) !== '00') {
                rows.push(j);
            }
            if (status.toString().slice(i, i + 2) == gift) {
                logger.log(`恭喜你翻到大奖,即将进入下一层`);
                await nextFloor();
                return null;
            }
            j++;
        }
        return rows;
    }
    async function nextFloor() {
        const nextFloorResult = await delayRequest({
            name: `${activityName}进入下一层`,
            url: '{!nc}exchange',
            data: {
                act: '2401003',
                appid: '353',
                platform: player.platform,
                version: player.version,
            },
        });
        if (nextFloorResult.ecode == 0) {
            logger.log(`${activityName}进入下一层成功`);
            await delay(1);
            activityData = await delayRequest({
                name: `查看${activityName}信息`,
                url: '{!nc}query',
                data: {
                    act: '2401001',
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
                retryCount: 3,
            });
            await generateDrawableIds();
        }
    }
    function getCategory(number) {
        if (number < 20) {
            return 0;
        }
        return Math.ceil((number - 19) / 10);
    }
    return activityLogic();
}
export async function FarmYanLingChouKa({ activityName, activityType, activityId, allowFreeOffer, logger, player, utils, ErrCode, delayRequest }) {
    const flagList = [{ "taskid": 23150101, "value": 25 }, { "taskid": 23150102, "value": 50 }, { "taskid": 23150103, "value": 75 }, { "taskid": 23150104, "value": 100 }, { "taskid": 23150105, "value": 8 }, { "taskid": 23150106, "value": 16 }, { "taskid": 23150107, "value": 24 }, { "taskid": 23150108, "value": 32 }, { "taskid": 23150109, "value": 8 }, { "taskid": 23150110, "value": 16 }, { "taskid": 23150111, "value": 24 }, { "taskid": 23150112, "value": 32 }, { "taskid": 23150113, "value": 20 }, { "taskid": 23150114, "value": 60 }, { "taskid": 23150115, "value": 100 }, { "taskid": 23150116, "value": 150 }];
    async function activityLogic() {
        if (!player.rule.farm_yanlingchouka) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: {
                act: '2314001',
                appid: '353',
                platform: player.platform,
                version: player.version,
            },
            retryCount: 3,
        });
        if (activityData.ecode !== 0) {
            return ErrCode.FAILED;
        }
        if (activityData.free) {
            while (activityData.free > 0) {
                const exchangeResult = await delayRequest({
                    name: `${activityName}免费抽取一次`,
                    url: '{!nc}exchange',
                    data: {
                        act: '2314002',
                        num: 0,
                        appid: '353',
                        platform: player.platform,
                        version: player.version,
                    },
                });
                activityData.free--;
                if (exchangeResult.ecode == 4) {
                    return ErrCode.SUCCESSED;
                }
                if (exchangeResult.ecode !== 0) {
                    return ErrCode.FAILED;
                }
                logger.log(`${activityName}免费抽取一次成功,获得[${await utils.convertPkgToStr(exchangeResult.pkg)}]`);
            }
        }
        if (activityData.vt11101 > 0 && !player.rule.farm_yanlingchouka_free) {
            while (activityData.vt11101 > 0) {
                const exchangeResult = await delayRequest({
                    name: `${activityName}抽取一次`,
                    url: '{!nc}exchange',
                    data: {
                        act: '2314002',
                        num: 1,
                        appid: '353',
                        platform: player.platform,
                        version: player.version,
                    },
                });
                if (exchangeResult.ecode !== 0) {
                    return ErrCode.FAILED;
                }
                activityData.vt11101 = exchangeResult.vt11101;
                activityData.vt11102 = exchangeResult.vt11102;
                logger.log(`${activityName}抽取一次成功,获得[${await utils.convertPkgToStr(exchangeResult.pkg)}]`);
            }
        }
        const activityData_zk = await delayRequest({
            name: `查看${activityName}折扣礼包信息`,
            url: '{!nc}query',
            data: {
                act: '2400001',
                appid: '353',
                id: 2,
                platform: player.platform,
                version: player.version,
            },
            retryCount: 3,
        });
        if (activityData_zk.ecode !== 0) {
            return ErrCode.FAILED;
        }
        if (activityData_zk.limit1 === 0 && allowFreeOffer('2400002')) {
            const exchangeResult = await delayRequest({
                name: `${activityName}零元购封神气韵`,
                url: '{!nc}exchange',
                data: {
                    act: '2400002',
                    num: 1,
                    id: 2001,
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            logger.log(`${activityName}零元购封神气韵成功,获得[${await utils.convertPkgToStr(exchangeResult.pkg)}]`);
        }
        if (player.rule.farm_yanlingchouka_exchange && activityData.vt10009 >= 500) {
            const activityData_dh = await delayRequest({
                name: `查看${activityName}兑换信息`,
                url: '{!nc}query',
                data: {
                    act: '2316001',
                    id: 1,
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
                retryCount: 3,
            });
            if (activityData_dh.limit3 === 0) {
                const exchangeResult = await delayRequest({
                    name: `${activityName}500气韵兑换唤灵符·源x5`,
                    url: '{!nc}exchange',
                    data: {
                        act: '2316002',
                        appid: '353',
                        id: 1003,
                        num: 1,
                        platform: player.platform,
                        version: player.version,
                    }
                });
                if (exchangeResult.ecode !== 0) {
                    return ErrCode.FAILED;
                }
                logger.log(`${activityName}500气韵兑换唤灵符·源x5成功,获得[${await utils.convertPkgToStr(exchangeResult.pkg)}]`);
            }
        }
        const activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        for (const [key, value] of Object.entries(activityInfo.RewardTipsMap)) {
            if (activityData.zh < Number(key)) {
                break;
            }
            let i = 1;
            if (activityData.tFlag == 0 || !activityData.tFlag.toString(2).split('').reverse()[i - 1] || (activityData.tFlag.toString(2).split('').reverse()[i - 1] && activityData.tFlag.toString(2).split('').reverse()[i - 1] == '0')) {
                const exchangeResult = await delayRequest({
                    name: `${activityName}领取累积抽奖${key}次奖励`,
                    url: '{!nc}exchange',
                    data: {
                        act: '2314003',
                        id: i,
                        appid: '353',
                        platform: player.platform,
                        version: player.version,
                    },
                });
                if (exchangeResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                logger.log(`${activityName}领取累积抽奖${key}次奖励成功,获得[${await utils.convertPkgToStr(exchangeResult.pkg)}]`);
            }
            i++;
        }
        const activityData_rw = await delayRequest({
            name: `${activityName}查看任务`,
            url: '{!nc}query',
            data: {
                act: '2315001',
                appid: '353',
                platform: player.platform,
                version: player.version,
            },
            retryCount: 3,
        });
        if (activityData_rw.ecode !== 0) {
            return ErrCode.FAILED;
        }
        for (const task of activityData_rw.taskList) {
            if (task.flag == 0) {
                if (flagList.some(item => item.taskid === task.taskid && item.value <= task.value)) {
                    const exchangeResult = await delayRequest({
                        name: `${activityName}领取任务${String(task.taskid).slice(-2)}奖励`,
                        url: '{!nc}exchange',
                        data: {
                            act: '2315002',
                            id: task.taskid,
                            appid: '353',
                            platform: player.platform,
                            version: player.version,
                        },
                    });
                    if (exchangeResult.ecode != 0) {
                        return ErrCode.FAILED;
                    }
                    task.flag = 1;
                    logger.log(`${activityName}领取任务${String(task.taskid).slice(-2)}奖励成功,获得[${await utils.convertPkgToStr(exchangeResult.pkg)}]`);
                }
            }
        }
        const ljList = [5, 8, 12, 16];
        const num = activityData_rw.taskList.filter(item => item.flag == 1).length;
        let i = 0;
        for (const task of ljList) {
            if (num >= task && (activityData_rw.rflag == 0 || !(activityData_rw.rflag.toString().split('').reverse()[i]) || (activityData_rw.rflag.toString().split('').reverse()[i] && activityData_rw.rflag.toString().split('').reverse()[i] == '0'))) {
                const exchangeResult = await delayRequest({
                    name: `${activityName}领取累计任务${task}奖励`,
                    url: '{!nc}exchange',
                    data: {
                        act: '2315003',
                        id: 23150180 + i,
                        appid: '353',
                        platform: player.platform,
                        version: player.version,
                    },
                });
                activityData_rw.rflag = exchangeResult.rflag;
                if (exchangeResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                logger.log(`${activityName}领取累计任务${task}奖励成功,获得[${await utils.convertPkgToStr(exchangeResult.pkg)}]`);
            }
            i++;
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function FarmYanLingSign({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest }) {
    async function activityLogic() {
        if (!player.rule.farm_yanling) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        let activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: {
                act: '2416001',
                appid: '353',
                platform: player.platform,
                version: player.version,
            },
            retryCount: 3,
        });
        if (activityData.ecode !== 0) {
            return ErrCode.FAILED;
        }
        for (let i = activityData.signFlag; i < activityData.sign && i < 7; i++) {
            const exchangeResult = await delayRequest({
                name: `${activityName}领取今日礼包`,
                url: '{!nc}exchange',
                data: {
                    act: '2416003',
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
            });
            if ((exchangeResult.direction && exchangeResult.direction === '已经领取过了') || exchangeResult.ecode === -10) {
            }
            else {
                if (exchangeResult.ecode !== 0 && exchangeResult.ecode !== -11) {
                    return ErrCode.FAILED;
                }
                logger.log(`${activityName}领取今日礼包,获得[${await utils.convertPkgToStr(exchangeResult.pkg)}]`);
            }
        }
        if (activityData.mvip2 > 0 && activityData.sflag == 0) {
            const exchangeResult = await delayRequest({
                name: `${activityName}领取至臻礼包`,
                url: '{!nc}exchange',
                data: {
                    act: '2416002',
                    appid: '353',
                    platform: player.platform,
                    version: player.version,
                },
            });
            if (exchangeResult.ecode !== 0) {
                return ErrCode.FAILED;
            }
            logger.log(`${activityName}领取至臻礼包,获得[${await utils.convertPkgToStr(exchangeResult.pkg)}]`);
        }
        let ts = [9, 99, 6, 99, 3, 99, 1];
        for (let i = 0; i < activityData.sign && i < ts.length; i++) {
            if (activityData.mvip >= ts[i] && (activityData.vflag & (1 << i)) === 0) {
                const exchangeResult = await delayRequest({
                    name: `${activityName}领取第${ts[i]}级贵族礼包`,
                    url: '{!nc}exchange',
                    data: {
                        act: '2416004',
                        appid: '353',
                        platform: player.platform,
                        version: player.version,
                        id: i + 1
                    },
                });
                if (exchangeResult.ecode !== 0) {
                    return ErrCode.FAILED;
                }
                logger.log(`${activityName}领取第${ts[i]}级贵族礼包,获得[${await utils.convertPkgToStr(exchangeResult.pkg)}]`);
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function MineActivitymineunearth({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest }) {
    async function activityLogic() {
        if (!player.rule.app_farm_activitymineunearth) {
            return ErrCode.NOT_ENABLE;
        }
        // 活动没开启
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}cgi_common_activity',
            data: { act: 'ckdhb_index' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        if (activityData.bj == 0) {
            const result = await delayRequest({
                name: `${activityName}分享`,
                url: '{!nc}cgi_common_activity',
                data: {
                    act: 'ckdhb_share'
                },
            });
            if (result.ecode != 0) {
                return ErrCode.FAILED;
            }
            logger.log(`分享${activityName}成功`);
        }
        if (player.rule.app_farm_activitymineunearthChange) {
            const show = await delayRequest({
                name: `${activityName}查看随机包裹`,
                url: '{!nc}cgi_multipkg',
                data: {
                    act: 'index',
                    showtype: 1,
                    platform: player.platform,
                    version: player.version,
                    uIdx: player.uid,
                    uinY: player.uin
                },
            });
            if (show.ecode != 0) {
                return ErrCode.FAILED;
            }
            const activityInfo = await utils.getActivityInfo(activityType, activityId);
            if (!activityInfo) {
                return ErrCode.FAILED;
            }
            if (activityInfo.rewardIcon1) {
                const find = show.item.find(i => i.id == (activityInfo.rewardIcon1.split('_')[1]) && i.type == 2);
                if (find) {
                    const use = await delayRequest({
                        name: `${activityName}开启矿山随机箱x${find.num}`,
                        url: '{!nc}cgi_multipkg',
                        data: {
                            act: 'use',
                            itemid: find.id,
                            num: find.num,
                            platform: player.platform,
                            version: player.version,
                            uIdx: player.uid,
                            uinY: player.uin
                        },
                    });
                    if (use.ecode != 0) {
                        return ErrCode.FAILED;
                    }
                    logger.log(`${activityName}开启矿山随机箱x${find.num}成功,获得[${use?.s}]`);
                }
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function MineCaiBi({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.app_farm_caibi) {
            return ErrCode.NOT_ENABLE;
        }
        // 不是最后一天不兑换
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        // 没到兑换时间
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}act_ios_xyb',
            data: { act: 'index' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        const activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        const counts = [[30, 0, 0], [40, 15, 0], [40, 40, 40]];
        for (let idx = counts.length - 1; idx >= 0; idx--) {
            const [item1Count, item2Count, item3Count] = counts[idx];
            while (activityData.ex1 >= item1Count && activityData.ex2 >= item2Count && activityData.ex3 >= item3Count) {
                const exchangeData = await delayRequest({
                    name: `兑换幸运彩币礼包${idx + 1}`,
                    url: '{!nc}act_ios_xyb',
                    data: {
                        act: 'ex',
                        id: idx + 1,
                    },
                    retryCount: 3,
                });
                if (exchangeData.ecode == 0) {
                    activityData.ex1 -= item1Count;
                    activityData.ex2 -= item2Count;
                    activityData.ex3 -= item3Count;
                    const pkg = await utils.convertPkgToStr(exchangeData?.pkg);
                    logger.log(`兑换幸运彩币礼包${idx + 1}成功,获得[${pkg}]`);
                }
                else {
                    logger.error(`兑换幸运彩币礼包${idx + 1}失败`);
                    return ErrCode.FAILED;
                }
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function MineKaoGuShiDai({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.app_farm_kaogushidai) {
            return ErrCode.NOT_ENABLE;
        }
        // 不是最后一天不兑换
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        // 没到兑换时间
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}act_ios_kgsd',
            data: { act: 'index' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        const activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        for (let i = 1; i < 4; i++) {
            const info = activityInfo[`gift${i}`];
            while (activityData.ex1 >= info.ex1 && activityData.ex2 >= info.ex2 && activityData.ex3 >= info.ex3) {
                const exchangeData = await delayRequest({
                    name: `兑换${info.name}礼包`,
                    url: '{!nc}act_ios_kgsd',
                    data: {
                        act: 'ex',
                        id: i,
                    },
                    retryCount: 3,
                });
                if (exchangeData.ecode == 0) {
                    activityData.ex1 -= info.ex1;
                    activityData.ex2 -= info.ex2;
                    activityData.ex3 -= info.ex3;
                    const pkg = await utils.convertPkgToStr(exchangeData?.pkg);
                    logger.log(`兑换${info.name}礼包成功,获得[${pkg}]`);
                }
                else {
                    logger.error(`兑换${info.name}礼包失败`);
                    return ErrCode.FAILED;
                }
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function MineTangGuo({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.app_farm_tangguo) {
            return ErrCode.NOT_ENABLE;
        }
        // 不是最后一天不兑换
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        // 没到兑换时间
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}act_ios_kgtg',
            data: { act: 'index' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        const activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        const counts = [[20, 5, 0], [0, 25, 10], [30, 30, 45],];
        for (let idx = counts.length - 1; idx >= 0; idx--) {
            const [item1Count, item2Count, item3Count] = counts[idx];
            while (activityData.ex1 >= item1Count && activityData.ex2 >= item2Count && activityData.ex3 >= item3Count) {
                const exchangeData = await delayRequest({
                    name: `兑换矿工糖果礼包${idx + 1}`,
                    url: '{!nc}act_ios_kgtg',
                    data: {
                        act: 'ex',
                        id: idx + 1,
                    },
                    retryCount: 3,
                });
                if (exchangeData.ecode == 0) {
                    activityData.ex1 -= item1Count;
                    activityData.ex2 -= item2Count;
                    activityData.ex3 -= item3Count;
                    const pkg = await utils.convertPkgToStr(exchangeData?.pkg);
                    logger.log(`兑换矿工糖果礼包${idx + 1}成功,获得[${pkg}]`);
                }
                else {
                    logger.error(`兑换矿工糖果礼包${idx + 1}失败`);
                    return ErrCode.FAILED;
                }
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureBaoHuHuanJing({ activityName, activityType, activityId, logger, player, time, timestamp, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.pasture_baohuhuanjing) {
            return ErrCode.NOT_ENABLE;
        }
        // 活动没开启
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '2094001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        // 领取每日赠送的企鹅
        if (!time.isToday(activityData.l_draw_ts)) {
            const qiEResult = await delayRequest({
                name: `牧场保护环境领取每日赠送的企鹅`,
                url: '{!nc}exchange',
                data: {
                    act: '2094002'
                },
            });
            if (qiEResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt1310 = qiEResult.vt1310;
            activityData.l_draw_ts = timestamp();
            const rewardStr = await utils.convertPkgToStr(qiEResult.pkg);
            logger.log(`获得牧场保护环境每日奖励，获得[${rewardStr}]`);
        }
        // 兑换夹子
        let maxTimes = 3;
        if (player.pasture_vip_expired > timestamp()) {
            maxTimes = 4;
        }
        while (activityData.l_times < maxTimes && activityData.rep >= 5) {
            const jiaziResult = await delayRequest({
                name: `牧场保护环境兑换一个夹子`,
                url: '{!nc}exchange',
                data: {
                    act: '2094003'
                },
            });
            if (jiaziResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.rep -= 5;
            activityData.l_times += 1;
            activityData.vt1310 = jiaziResult.vt1310;
        }
        // 收拾垃圾
        while (activityData.vt1310 > 0) {
            const shiLaJiResult = await delayRequest({
                name: `牧场保护环境收拾垃圾一次`,
                url: '{!nc}exchange',
                data: {
                    act: '2094004',
                    id: 1
                },
            });
            if (shiLaJiResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.l_jf += shiLaJiResult.add;
            activityData.l_num += 1;
            activityData.vt1310 = shiLaJiResult.vt1310;
        }
        // 兑换礼包
        if (!player.rule.pasture_baohuhuanjing_exchange) {
            return ErrCode.SUCCESSED;
        }
        // 不是最后一天不兑换
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        // 没到兑换时间
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        for (let counter = 0; counter < 100; counter++) {
            if (activityData.l_jf < 30) {
                break;
            }
            let giftId = 4;
            if (activityData.l_jf >= 350) {
                if (!activityData.l_limit_libao1) {
                    giftId = 1;
                }
            }
            const giftResult = await delayRequest({
                name: `牧场保护环境兑换礼包${giftId}`,
                url: '{!nc}exchange',
                data: {
                    act: '2094006',
                    id: giftId
                },
            });
            if (giftResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            if (giftId == 4) {
                activityData.l_jf -= 30;
            }
            else {
                activityData.l_jf -= 350;
            }
            activityData.vt1310 = giftResult.vt1310;
            const rewardStr = await utils.convertPkgToStr(giftResult.pkg);
            logger.log(`获得牧场保护环境礼包${giftId}奖励，获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureChristmasLuckGift({ activityName, activityType, activityId, logger, player, timestamp, utils, ErrCode, delayRequest, isExchangeTime }) {
    const successThresholds = [3, 6, 9, 12];
    async function activityLogic() {
        if (!player.rule.pasture_christmas_luck_gift) {
            return ErrCode.NOT_ENABLE;
        }
        if (!await utils.isActivityInPogress(activityType, activityId)) {
            return ErrCode.NOT_POGRESS;
        }
        // 获取活动信息
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: {
                act: 2080001
            },
            retryCount: 3,
        });
        if (activityData.ecode !== 0) {
            return ErrCode.FAILED;
        }
        logger.log(`获取成功[vip:${player.pasture_vip_expired > timestamp() ? player.pasture_vip_level : "无"},剩余轮次:${activityData.vt1022},积分:${activityData.l_jf},闯关卡:${activityData.vt1023}]`);
        // VIP领取额外机会
        if (player.pasture_vip_expired > timestamp()) {
            const vipResult = await delayRequest({
                name: `VIP领取`,
                url: '{!nc}exchange',
                data: {
                    act: 2080005
                },
                retryCount: 3,
            });
            if (vipResult.ecode === 0) {
                logger.log('VIP领取成功');
                // 重新获取活动数据
                const updatedData = await delayRequest({
                    name: `查看${activityName}信息`,
                    url: '{!nc}query',
                    data: {
                        act: 2080001
                    },
                    retryCount: 3,
                });
                if (updatedData.ecode === 0) {
                    Object.assign(activityData, updatedData);
                }
            }
        }
        // 主要游戏循环
        while (activityData.vt1022 > 0) {
            // 如果已经失败或者达到最大成功次数，则处理奖励并进入下一轮
            if (activityData.l_fail !== 0 || activityData.l_times >= successThresholds[successThresholds.length - 1]) {
                // 领取连续成功奖励
                for (let i = 0; i < successThresholds.length; i++) {
                    if (activityData.l_times >= successThresholds[i]) {
                        const rewardResult = await delayRequest({
                            name: `领取${successThresholds[i] < successThresholds[successThresholds.length - 1] ? "连对" + successThresholds[i] : "闯关"}奖励`,
                            url: '{!nc}exchange',
                            data: {
                                act: 2080003,
                                id: i + 1
                            },
                        });
                        if (rewardResult.ecode === 0) {
                            const rewardStr = await utils.convertPkgToStr(rewardResult.pkg);
                            logger.log(`${activityName}领取成功，获得${rewardStr ? `[${rewardStr}]` : '[]'}`);
                        }
                    }
                }
                // 进入下一轮
                const nextRoundResult = await delayRequest({
                    name: `${activityName}进入下一轮`,
                    url: '{!nc}exchange',
                    data: {
                        act: 2080002,
                        id: 3
                    },
                    retryCount: 3,
                });
                if (nextRoundResult.ecode === 0) {
                    activityData.l_status = 0;
                    activityData.l_fail = 0;
                    activityData.l_times = 0;
                    activityData.l_limit = 0;
                    // 更新活动数据
                    const updatedData = await delayRequest({
                        name: `查看${activityName}信息`,
                        url: '{!nc}query',
                        data: {
                            act: 2080001
                        },
                    });
                    if (updatedData.ecode === 0) {
                        Object.assign(activityData, updatedData);
                    }
                }
                else {
                    break;
                }
            }
            // 如果游戏未开始，则开始游戏
            if (activityData.l_status === 0) {
                const startResult = await delayRequest({
                    name: `${activityName}开始游戏`,
                    url: '{!nc}exchange',
                    data: {
                        act: 2080002,
                        id: 0
                    },
                });
                if (startResult.ecode === 0) {
                    activityData.l_status = 1;
                    activityData.vt1022 = startResult.vt1022;
                }
                else {
                    break;
                }
            }
            // 进行选择操作
            const chooseResult = await delayRequest({
                name: `${activityName}进行选择`,
                url: '{!nc}exchange',
                data: {
                    act: 2080002,
                    id: 1
                },
            });
            if (chooseResult.ecode === 0) {
                if (chooseResult.isSucc === 1) {
                    activityData.l_times = chooseResult.l_times;
                    logger.log(`猜对,积分+${chooseResult.addjf},连对${chooseResult.l_times}`);
                    activityData.l_jf += chooseResult.addjf;
                    if (chooseResult.l_times >= successThresholds[successThresholds.length - 1]) {
                        logger.log("闯关成功");
                    }
                }
                else {
                    logger.log(`猜错,连对${chooseResult.l_times}`);
                    activityData.l_fail = 1;
                    // 使用闯关卡
                    if (chooseResult.vt1023 > 0) {
                        const useCardResult = await delayRequest({
                            name: `使用闯关卡`,
                            url: '{!nc}exchange',
                            data: {
                                act: 2080002,
                                id: 2
                            },
                        });
                        if (useCardResult.ecode === 0) {
                            activityData.l_fail = 0;
                            activityData.vt1023 -= 1;
                            logger.log("使用闯关卡成功");
                        }
                    }
                }
                activityData.vt1022 = chooseResult.vt1022;
            }
            else {
                break;
            }
        }
        if (!player.rule.pasture_christmas_luck_gift_exchange) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        for (let item of [4, 3, 2, 1, 5]) {
            const key = "l_limit_libao" + item;
            const limitNum = item < 5 ? 5 - (activityData[key] || 0) : 15;
            for (let i = 1; i <= limitNum; i++) {
                const exchangeResult = await delayRequest({
                    name: `领取积分兑换礼包${item}`,
                    url: '{!nc}exchange',
                    data: {
                        act: 2080004,
                        id: item
                    },
                });
                if (exchangeResult.ecode === 0) {
                    const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
                    logger.log(`获得冰雪好运礼积分兑换奖励，获得${rewardStr ? `[${rewardStr}]` : '[]'}`);
                }
                else {
                    // 如果出错就跳出循环
                    break;
                }
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureHuanLeBiaoYanJi({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.pasture_biaoyanentrance) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`, url: '{!nc}query', data: { act: '2195001' }, retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        const activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        for (let counter = 0; counter < 100; counter++) {
            let exit = false;
            for (let giftId = [[30, 5, 0], [0, 15, 10], [30, 18, 10], [200, 40, 40]], i = 4; i >= 1; i--) {
                if (activityData.l_limit_4 >= 2) {
                    continue;
                }
                const gift = giftId[i - 1];
                if (activityData.vt2506 >= gift[0] && activityData.vt2507 >= gift[1] && activityData.vt2508 >= gift[2]) {
                    const exchangeResult = await delayRequest({
                        name: `兑换欢乐表演季${activityInfo.config.exchange_info[i - 1].name}`, url: '{!nc}exchange', data: {
                            act: '2195002', id: i
                        },
                    });
                    if (exchangeResult.ecode != 0) {
                        return ErrCode.FAILED;
                    }
                    const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
                    logger.log(`获得欢乐表演季${activityInfo.config.exchange_info[i - 1].name}奖励，获得[${rewardStr}]`);
                    for (let item in exchangeResult) {
                        if (item in activityData) {
                            activityData[item] = exchangeResult[item];
                        }
                    }
                    break;
                }
                else {
                    exit = true;
                }
            }
            if (exit) {
                break;
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureHuoYueLiBao({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest }) {
    const activityMainInfo = "MCWeekActiveGift";
    async function activityLogic() {
        if (!player.rule.pasture_huoyuelibao) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '2222001' },
            retryCount: 3,
        });
        if (activityData.ecode === -10) {
            return ErrCode.NOT_POGRESS;
        }
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        // 领取活跃礼包
        const activityInfo = await utils.getXmlConfigElement('config_mc_activity_info', 'data', 'Activity_Main_Infolist', { name: activityMainInfo });
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        for (let week = 1; week <= activityData.week; ++week) {
            for (let giftId = 1; giftId <= 5; giftId++) {
                const infoKey = `l${(week - 1) * 5 + giftId}`;
                const otherInfo = activityInfo.elements.find(v => v.attributes.name == infoKey).attributes;
                if (!otherInfo) {
                    continue;
                }
                // 分数不够
                if (activityData[`l_score_${week}`] < Number(otherInfo.value)) {
                    continue;
                }
                const giftStates = activityData[`l_draw_${week}`].toString().split('').reverse();
                // 这个已经领了
                if (giftStates[giftId - 1] == '1') {
                    continue;
                }
                const giftResult = await delayRequest({
                    name: `领取牧场第[${week}]周活跃礼包${giftId}`,
                    url: '{!nc}exchange',
                    data: {
                        act: '2222002',
                        week: week,
                        id: giftId
                    },
                });
                if (giftResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                activityData.l_draw_1 = giftResult.l_draw_1;
                activityData.l_draw_2 = giftResult.l_draw_2;
                activityData.l_draw_3 = giftResult.l_draw_3;
                activityData.l_draw_4 = giftResult.l_draw_4;
                const rewardStr = await utils.convertPkgToStr(giftResult.pkg);
                logger.log(`获得牧场第[${week}]周活跃礼包${giftId}奖励，获得[${rewardStr}]`);
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureJingLingMiBao({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest, isExchangeTime }) {
    const activityMainInfo = "jinglingmibao";
    async function activityLogic() {
        if (!player.rule.pasture_jinglingmibao) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '1167001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        // 使用魔法石
        while (activityData.vt2234 > 0) {
            const shiyongResult = await delayRequest({
                name: `牧场精灵秘宝使用魔法石一次`,
                url: '{!nc}exchange',
                data: {
                    act: '1167002',
                    id: 1
                },
            });
            if (shiyongResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt1254 = shiyongResult.vt1254;
            activityData.vt1255 = shiyongResult.vt1255;
            activityData.vt1256 = shiyongResult.vt1256;
            activityData.vt2234 = shiyongResult.vt2234;
            activityData.lucky_num = shiyongResult.lucky_num;
            const rewardStr = await utils.convertPkgToStr(shiyongResult.pkg);
            logger.log(`获得魔法石使用奖励，获得[${rewardStr}]`);
        }
        // 兑换精灵
        if (!player.rule.pasture_jinglingmibao_exchange) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        const activityInfo = await utils.getXmlConfigElement('config_mc_activity_info', 'data', 'Activity_Main_Infolist', { name: activityMainInfo });
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        for (let counter = 0; counter < 100; counter++) {
            let maxCount = 0;
            let maxLimitInfo = null;
            for (let giftId = 1; giftId <= 6; giftId++) {
                const limitName = `limit${giftId}`;
                const giftLimit = activityInfo.elements.find(v => v.attributes.name == limitName).attributes;
                if (!giftLimit) {
                    continue;
                }
                // 不够
                if (giftId == 1 || giftId == 2) {
                    if (activityData.vt1256 < Number(giftLimit.value)) {
                        continue;
                    }
                    // 兑换上限了
                    const otherName = `num${giftId}`;
                    const otherInfo = activityInfo.elements.find(v => v.attributes.name == otherName).attributes;
                    if (!otherInfo) {
                        continue;
                    }
                    if (giftId == 1 && activityData.exchange_time >= Number(otherInfo.value)) {
                        continue;
                    }
                    if (giftId == 2 && activityData.exchange_time2 >= Number(otherInfo.value)) {
                        continue;
                    }
                }
                else if (giftId == 3 || giftId == 4) {
                    if (activityData.vt1255 < Number(giftLimit.value)) {
                        continue;
                    }
                }
                else if (giftId == 5 || giftId == 6) {
                    if (activityData.vt1254 < Number(giftLimit.value)) {
                        continue;
                    }
                }
                else {
                    continue;
                }
                if (!maxLimitInfo || Number(giftLimit.value) > maxCount) {
                    maxLimitInfo = giftLimit;
                    maxCount = Number(giftLimit.value);
                }
            }
            if (!maxLimitInfo) {
                break;
            }
            const giftId = Number(maxLimitInfo.name.substring('limit'.length)) - 5;
            const exchangeResult = await delayRequest({
                name: `使用秘宝兑换第[${giftId}]个精灵`,
                url: '{!nc}exchange',
                data: {
                    act: '1167003',
                    id: giftId
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            if (giftId == 1 || giftId == 2) {
                activityData.vt1256 -= Number(maxLimitInfo.value);
            }
            else if (giftId == 3 || giftId == 4) {
                activityData.vt1255 -= Number(maxLimitInfo.value);
            }
            else if (giftId == 5 || giftId == 6) {
                activityData.vt1254 -= Number(maxLimitInfo.value);
            }
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得精灵[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureJingLingQiYu({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest, isExchangeTime }) {
    const activityMainInfo = "jinglingqiyu";
    async function activityLogic() {
        if (!player.rule.pasture_jing_ling_qi_yu) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        // 获取活动信息
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!mc}cgi_pasture_kingdoms_activity',
            data: {
                act: 'a20index'
            },
            retryCount: 3,
        });
        if (activityData.ecode !== 0) {
            return ErrCode.FAILED;
        }
        logger.log(`${activityName}当前积分：奇遇券${activityData.tool}，奇遇积分${activityData.tool1}，活跃积分${activityData.tool2}`);
        const activityConfig = await utils.getXmlConfigElement('config_mc_activity_info', 'data', 'Activity_Main_Infolist', { name: activityMainInfo });
        if (!activityConfig) {
            logger.log(`获取${activityName}活动信息失败`);
            return ErrCode.FAILED;
        }
        // 处理任务奖励
        const taskDrawFlags = ("000000000000000000000000000000" + activityData.tl1.toString(2)).slice(-30).split("").reverse();
        const taskDrawFlags2 = ("000000000000000000000000000000" + activityData.tl2.toString(2)).slice(-24).split("").reverse();
        const allTaskDrawFlags = [...taskDrawFlags, ...taskDrawFlags2];
        // 解析任务配置
        const taskElements = activityConfig.elements.find(el => el.attributes.name === 'task');
        if (!taskElements) {
            logger.log('未找到任务配置');
            return ErrCode.FAILED;
        }
        const taskConfigs = taskElements.attributes.value.split('|');
        for (let i = 0; i < taskConfigs.length; i++) {
            const taskInfo = taskConfigs[i].split(',');
            const taskId = parseInt(taskInfo[0]);
            const taskLimit = parseInt(taskInfo[1]);
            const taskDesc = taskInfo[2];
            const taskGroupId = parseInt(taskInfo[taskInfo.length - 1]);
            if (allTaskDrawFlags[taskId - 1] === "0" && activityData['t' + taskGroupId] >= taskLimit) {
                const taskResult = await delayRequest({
                    name: `领取精灵奇遇任务${taskDesc}奖励`,
                    url: '{!mc}cgi_pasture_kingdoms_activity',
                    data: {
                        act: 'a20drawtask',
                        id: taskId
                    },
                });
                if (taskResult.ecode === 0) {
                    const rewardStr = await utils.convertPkgToStr(taskResult.s);
                    logger.log(`获得精灵奇遇任务奖励，获得${rewardStr ? `[${rewardStr}]` : `[${taskResult.s}]`}`);
                }
            }
        }
        // 抽奖一次
        while (activityData.tool >= 1 && player.rule.jing_ling_qi_yu_raffle) {
            const drawResult = await delayRequest({
                name: `精灵奇遇抽奖一次`,
                url: '{!mc}cgi_pasture_kingdoms_activity',
                data: {
                    act: 'a20draw',
                    type: 1
                },
                retryCount: 3,
            });
            if (drawResult.ecode === 0) {
                const rewardStr = await utils.convertPkgToStr(drawResult.s);
                logger.log(`抽奖成功，获得${rewardStr ? `[${rewardStr}]` : `[${drawResult.s}]`}`);
                activityData.tool -= 1;
                activityData.total += 1;
            }
            else {
                break;
            }
        }
        const rewardElements = activityConfig.elements.find(el => el.attributes.name === 'rewardNum');
        if (rewardElements) {
            const rewardLimits = rewardElements.attributes.value.split(',').map(Number);
            const rewardDrawFlags = ("000000000000" + activityData.totallimit.toString(2)).slice(-rewardLimits.length).split("").reverse();
            for (let i = 0; i < rewardLimits.length; i++) {
                if (rewardDrawFlags[i] === "0" && activityData.total >= rewardLimits[i]) {
                    const rewardResult = await delayRequest({
                        name: `领取精灵奇遇累计抽奖${rewardLimits[i]}次奖励`,
                        url: '{!mc}cgi_pasture_kingdoms_activity',
                        data: {
                            act: 'a20cal',
                            type: i + 1
                        },
                    });
                    if (rewardResult.ecode === 0) {
                        const rewardStr = await utils.convertPkgToStr(rewardResult.s);
                        logger.log(`获得精灵奇遇累计抽奖奖励，获得${rewardStr ? `[${rewardStr}]` : ''}`);
                    }
                }
            }
        }
        // 商店兑换
        if (await utils.isActivityLastDay(activityType, activityId) && isExchangeTime()) {
            // 奇遇商店兑换
            if (player.rule.pasture_jing_ling_qi_yu_exchange) {
                const goodsElements = activityConfig.elements.find(el => el.attributes.name === 'goods');
                if (goodsElements) {
                    const goodsConfigs = goodsElements.attributes.value.split('|');
                    let tool = 0;
                    for (let i = 0; i < goodsConfigs.length; i++) {
                        const goodsInfo = goodsConfigs[i].split(',');
                        const goods = {
                            name: goodsInfo[7] + "x" + goodsInfo[8],
                            value: Number(goodsInfo[0]),
                            limit: Number(goodsInfo[4]),
                            price: Number(goodsInfo[3]),
                            type: Number(goodsInfo[10])
                        };
                        if (goods.type === 1) {
                            tool = activityData.tool1;
                        }
                        else if (goods.type === 2) {
                            tool = activityData.tool2;
                        }
                        const exchangeNum = goods.limit - activityData["s" + goods.value];
                        for (let i = 1; i <= exchangeNum; i++) {
                            if (tool >= goods.price) {
                                const exchangeResult = await delayRequest({
                                    name: `兑换奇遇商店物品${goods.name}`,
                                    url: '{!mc}cgi_pasture_kingdoms_activity',
                                    data: {
                                        act: 'a20ex',
                                        id: goods.value
                                    },
                                });
                                if (exchangeResult.ecode === 0) {
                                    const rewardStr = await utils.convertPkgToStr(exchangeResult.s);
                                    logger.log(`兑换成功,获得${rewardStr ? `[${rewardStr}]` : '[]'}`);
                                    tool -= goods.price;
                                    if (goods.type === 1) {
                                        activityData.tool1 -= goods.price;
                                    }
                                    else if (goods.type === 2) {
                                        activityData.tool2 -= goods.price;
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
                }
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureJuBaoPeng({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest }) {
    async function activityLogic() {
        if (!player.rule.pasture_jubaopeng) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`, url: '{!nc}query', data: {
                act: '2310001'
            }, retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        let couponNumber = 0;
        while (activityInfo.exchange.length > activityData.count) {
            if (activityData.coupon >= activityInfo.exchange[activityData.count]['need_coupon']) {
                const couponResult = await delayRequest({
                    name: `使用粮票×${activityInfo.exchange[activityData.count]['need_coupon']}开启第${activityData.count + 1}聚宝盆`,
                    url: '{!nc}exchange',
                    data: {
                        act: '2310002'
                    },
                });
                if (couponResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                logger.log(`开启成功,获得[粮票×${activityInfo.exchange[activityData.count]['fanli']}]`);
                couponNumber += activityInfo.exchange[activityData.count]['fanli'];
                activityData.coupon = couponResult.coupon;
                activityData.count = couponResult.count;
            }
            else {
                return ErrCode.SUCCESSED;
            }
        }
        if (couponNumber > 0) {
            logger.log(`本次聚宝盆结束,获得[粮票×${couponNumber}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureKouQinDeMoLi({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest, isExchangeTime }) {
    const activityMainInfo = "kouqindemoli";
    async function activityLogic() {
        if (!player.rule.pasture_kuoqindemoli) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '2045001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        // 使用口琴吹奏
        while (activityData.vt1834 + activityData.vt1835 > 0) {
            const chuiZouResult = await delayRequest({
                name: `使用${activityData.vt1834 > 0 ? '银' : '金'}口琴吹奏一次`,
                url: '{!nc}exchange',
                data: {
                    act: '2045002',
                    id: activityData.vt1834 > 0 ? 1 : 2
                },
            });
            if (chuiZouResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt1834 = chuiZouResult.vt1834;
            activityData.vt1835 = chuiZouResult.vt1835;
            activityData.l_jf += chuiZouResult.add;
            activityData.l_num += 1;
            if (chuiZouResult.pkg && chuiZouResult.pkg.length > 0) {
                const rewardStr = await utils.convertPkgToStr(chuiZouResult.pkg);
                logger.log(`获得吹奏奖励，获得[${rewardStr}]`);
            }
        }
        // 领取累计礼包
        const activityInfo = await utils.getXmlConfigElement('config_mc_activity_info', 'data', 'Activity_Main_Infolist', { name: activityMainInfo });
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        for (let giftId = 1; giftId <= 5; giftId++) {
            const limitName = `limit${giftId + 4}`;
            const giftLimit = activityInfo.elements.find(v => v.attributes.name == limitName).attributes;
            if (!giftLimit) {
                continue;
            }
            if (activityData.l_num < Number(giftLimit.value)) {
                continue;
            }
            const limitMask = 0x0001 << (giftId - 1);
            // 已经领了
            if (activityData.l_draw & limitMask) {
                continue;
            }
            const limitResult = await delayRequest({
                name: `领取口琴的魔力累计礼包${giftId}`,
                url: '{!nc}exchange',
                data: {
                    act: '2045003',
                    id: giftId
                },
            });
            if (limitResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.l_draw |= limitMask;
            const rewardStr = await utils.convertPkgToStr(limitResult.pkg);
            logger.log(`获得口琴的魔力累计礼包${giftId}奖励，获得[${rewardStr}]`);
        }
        // 兑换礼包
        if (!player.rule.pasture_kuoqindemoli_exchange) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        for (let counter = 0; counter < 100; counter++) {
            let maxLimitInfo = null;
            for (let giftId = 1; giftId <= 4; giftId++) {
                const limitName = `limit${giftId}`;
                const giftLimit = activityInfo.elements.find(v => v.attributes.name == limitName).attributes;
                if (!giftLimit) {
                    continue;
                }
                // 积分不够
                if (activityData.l_jf < Number(giftLimit.value)) {
                    continue;
                }
                // 兑换上限了
                const otherName = `num${giftId}`;
                const otherInfo = activityInfo.elements.find(v => v.attributes.name == otherName)?.attributes;
                if (otherInfo &&
                    activityData[`l_limit_libao${giftId}`] >= Number(otherInfo.value)) {
                    continue;
                }
                if (!maxLimitInfo || Number(giftLimit.value) > Number(maxLimitInfo.value)) {
                    maxLimitInfo = giftLimit;
                }
            }
            if (!maxLimitInfo) {
                break;
            }
            const giftId = Number(maxLimitInfo.name.substring('limit'.length));
            const giftName = `gift${giftId + 1}`;
            const giftInfo = activityInfo.elements.find(v => v.attributes.name == giftName).attributes;
            const exchangeResult = await delayRequest({
                name: `兑换一个口琴的魔力${giftInfo?.desc}`,
                url: '{!nc}exchange',
                data: {
                    act: '2045004',
                    id: giftId
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.l_jf -= Number(maxLimitInfo.value);
            activityData.l_limit_libao1 = exchangeResult.l_limit_libao1;
            activityData.l_limit_libao2 = exchangeResult.l_limit_libao2;
            activityData.l_limit_libao3 = exchangeResult.l_limit_libao3;
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得口琴的魔力${giftInfo?.desc}奖励，获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureKuangHuanLi({ activityName, activityType, activityId, logger, player, time, timestamp, utils, ErrCode, delayRequest }) {
    const activityMainInfo = "chunjiekuanghuanli";
    async function activityLogic() {
        if (!player.rule.pasture_kuanghuanli) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        let activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '2151001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        if (!time.isToday(activityData.l_limit_ts)) {
            let exchangeResult = await delayRequest({
                name: `领取今日${activityName}`,
                url: '{!nc}exchange',
                data: { act: '2151002' },
                retryCount: 3,
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.l_limit_ts = exchangeResult.l_limit_ts;
            activityData.l_vip_leiji = exchangeResult.l_vip_leiji;
            activityData.l_leiji_limit = exchangeResult.l_leiji_limit;
            activityData.l_limit = exchangeResult.l_limit;
            let pkg = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得牧场狂欢礼每日奖励，获得[${pkg}]`);
        }
        if (player.farm_vip_expired > timestamp()) {
            const activityInfo = await utils.getXmlConfigElement('config_mc_activity_info', 'data', 'Activity_Main_Infolist', { name: activityMainInfo });
            if (!activityInfo) {
                return ErrCode.FAILED;
            }
            for (let giftId = 1; giftId <= 3; giftId++) {
                const limitName = `limit${giftId + 14}`;
                const giftLimit = activityInfo.elements.find(v => v.attributes.name == limitName).attributes;
                if (activityData.l_vip_leiji < Number(giftLimit.value)) {
                    continue;
                }
                // 已经领了
                if (activityData.l_leiji_limit.toString(2).charAt(giftId - 1) == '1') {
                    continue;
                }
                let result = await delayRequest({
                    name: `领取狂欢礼累计礼包${activityName}`,
                    url: '{!nc}exchange',
                    data: { act: '2151004', id: giftId },
                    retryCount: 3,
                });
                const pkg = await utils.convertPkgToStr(result.pkg);
                logger.log(`获得狂欢礼累计礼包${giftId}奖励获得[${pkg}]`);
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureLiangPiaoYueKa({ activityName, activityType, activityId, logger, player, time, timestamp, utils, ErrCode, delayRequest }) {
    async function activityLogic() {
        if (!player.rule.pasture_liangpiaoyueka) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        const id = activityInfo.config[0].actId;
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: id + '001' },
            retryCount: 3,
        });
        if (activityData.ecode == -10 || activityData.ecode == -1) {
            return ErrCode.NOT_POGRESS;
        }
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        // 领取粮票月卡每日粮票
        if (activityData.vt2814 > 0 &&
            !time.isToday(activityData.l_limit_ts) &&
            activityData.l_limit < 31) {
            const giftResult = await delayRequest({
                name: `领取粮票月卡每日粮票`,
                url: '{!nc}exchange',
                data: {
                    act: id + '002',
                    id: 2
                },
            });
            if (giftResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.l_limit++;
            activityData.l_limit_ts = timestamp();
            const rewardStr = await utils.convertPkgToStr(giftResult.pkg);
            logger.log(`获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureLianHuan({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest, isExchangeTime }) {
    const activityMainInfo = "spritelianjuntiaozhan";
    async function activityLogic() {
        if (!player.rule.pasture_lian_huan) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        // 获取活动信息
        const activityData = await delayRequest({
            name: `查看${activityName}信息`, url: '{!mc}cgi_pasture_kingdoms_activity', data: {
                act: 'a15index'
            }, retryCount: 3,
        });
        if (activityData.ecode !== 0) {
            return ErrCode.FAILED;
        }
        logger.log(`${activityName}当前积分：${activityData.score}`);
        const activityConfig = await utils.getXmlConfigElement('config_mc_activity_info', 'data', 'Activity_Main_Infolist', { name: activityMainInfo });
        if (!activityConfig) {
            logger.log(`获取${activityName}活动信息失败`);
            return ErrCode.FAILED;
        }
        // 处理任务奖励
        const taskDrawFlags = ("000000000000000000000000000000" + activityData.l_task1.toString(2)).slice(-30).split("").reverse();
        const taskDrawFlags2 = ("000000000000000000000000000000" + activityData.l_task.toString(2)).slice(-30).split("").reverse();
        const allTaskDrawFlags = [...taskDrawFlags2, ...taskDrawFlags];
        // 解析任务配置
        const taskElements = activityConfig.elements.find(el => el.attributes.name === 'task');
        if (!taskElements) {
            logger.log('未找到任务配置');
            return ErrCode.FAILED;
        }
        const taskConfigs = taskElements.attributes.value.split(';');
        for (let i = 0; i < taskConfigs.length; i++) {
            const taskInfo = taskConfigs[i].split(',');
            const taskId = parseInt(taskInfo[0]);
            const taskType = parseInt(taskInfo[1]);
            const taskLimit = parseInt(taskInfo[2]);
            // 检查任务是否已完成且未领取奖励
            if (allTaskDrawFlags[i] === "0" && activityData[`l_type${taskType}`] >= taskLimit) {
                const taskResult = await delayRequest({
                    name: `领取联欢任务${taskId}奖励`, url: '{!mc}cgi_pasture_kingdoms_activity', data: {
                        act: 'a15drawtask', id: taskId
                    }, retryCount: 3,
                });
                if (taskResult.ecode === 0) {
                    const rewardStr = await utils.convertPkgToStr(taskResult.s);
                    logger.log(`获得牧场精灵联欢任务奖励，获得${rewardStr ? `[${rewardStr}]` : ''}`);
                    activityData.score += 1; // 增加积分
                }
            }
        }
        // 领取积分奖励
        const scoreElements = activityConfig.elements.find(el => el.attributes.name === 'score');
        if (scoreElements) {
            const scoreLimits = scoreElements.attributes.value.split(';').map(Number);
            const scoreDrawFlags = ("0000" + activityData.l_score.toString(2)).slice(-scoreLimits.length).split("").reverse();
            for (let i = 0; i < scoreLimits.length; i++) {
                if (scoreDrawFlags[i] === "0" && activityData.score >= scoreLimits[i]) {
                    const scoreResult = await delayRequest({
                        name: `领取联欢积分礼包${i + 1}`, url: '{!mc}cgi_pasture_kingdoms_activity', data: {
                            act: 'a15drawcum', id: i + 1
                        }, retryCount: 3,
                    });
                    if (scoreResult.ecode === 0) {
                        const rewardStr = await utils.convertPkgToStr(scoreResult.s);
                        logger.log(`获得牧场连环礼累计奖励，获得${rewardStr ? `[${rewardStr}]` : ''}`);
                    }
                }
            }
        }
        if (await utils.isActivityLastDay(activityType, activityId) && isExchangeTime()) {
            for (let i in [2, 4]) {
                // 排行榜奖励
                const rankRewardResult = await delayRequest({
                    name: `领取联欢排行榜奖励`, url: '{!mc}cgi_pasture_kingdoms_activity', data: {
                        act: 'a15rank', type: i // 根据原代码，这里可能是2
                    },
                });
                if (rankRewardResult.ecode === 0) {
                    const pkgRewards = rankRewardResult.pkg ? rankRewardResult.pkg.map(item => `${item.name}x${item.num}`).join(', ') : '';
                    const sReward = rankRewardResult.s ? rankRewardResult.s.trim() : '';
                    const rewardStr = pkgRewards || sReward;
                    logger.log(`排行榜奖励领取成功，获得${rewardStr ? `[${rewardStr}]` : ''}`);
                }
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureShenMiDeTaoGuan({ activityName, activityType, activityId, logger, player, time, timestamp, utils, ErrCode, delayRequest, isExchangeTime }) {
    const activityMainInfo = "shenmidetaoguan";
    async function activityLogic() {
        if (!player.rule.pasture_shenmitaoguan) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '2138001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        // 领取VIP额外赠送的免费锤子
        if ((player.pasture_vip_expired > timestamp()) && !time.isToday(activityData.vip_draw_ts)) {
            const vipResult = await delayRequest({
                name: '领取牧场VIP额外赠送的免费锤子',
                url: '{!nc}exchange',
                data: {
                    act: '2138004',
                    id: 2
                },
            });
            if (vipResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt763 = vipResult.vt763;
            activityData.vip_draw_ts = timestamp();
        }
        // 使用锤子敲陶罐
        while (activityData.vt763 > 0) {
            const qiaoResult = await delayRequest({
                name: '使用锤子敲一次陶罐',
                url: '{!nc}exchange',
                data: {
                    act: '2138002',
                    id: 2
                },
            });
            if (qiaoResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt763 = qiaoResult.vt763;
            activityData.l_jf += qiaoResult.add;
            if (qiaoResult.add == 30) {
                activityData.l_lucky += 1;
            }
        }
        // 领取累计礼包
        const activityInfo = await utils.getXmlConfigElement('config_mc_activity_info', 'data', 'Activity_Main_Infolist', { name: activityMainInfo });
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        for (let giftId = 1; giftId <= 5; giftId++) {
            const limitName = `limit${giftId + 4}`;
            const giftLimit = activityInfo.elements.find(v => v.attributes.name == limitName).attributes;
            if (!giftLimit) {
                continue;
            }
            if (activityData.l_lucky < Number(giftLimit.value)) {
                continue;
            }
            const limitMask = 0x0001 << (giftId - 1);
            // 已经领了
            if (activityData.l_limit & limitMask) {
                continue;
            }
            const limitResult = await delayRequest({
                name: `领取神秘的陶罐累计礼包${giftId}`,
                url: '{!nc}exchange',
                data: {
                    act: '2138005',
                    id: giftId
                },
            });
            if (limitResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.l_limit |= limitMask;
            const rewardStr = await utils.convertPkgToStr(limitResult.pkg);
            logger.log(`获得神秘的陶罐累计礼包${giftId}奖励，获得[${rewardStr}]`);
        }
        // 兑换礼包
        if (!player.rule.pasture_shenmitaoguan_exchange) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        for (let counter = 0; counter < 100; counter++) {
            let maxCount = 0;
            let maxLimitInfo = null;
            for (let giftId = 1; giftId <= 4; giftId++) {
                const limitName = `limit${giftId}`;
                const giftLimit = activityInfo.elements.find(v => v.attributes.name == limitName).attributes;
                if (!giftLimit) {
                    continue;
                }
                // 积分不够
                if (activityData.l_jf < Number(giftLimit.value)) {
                    continue;
                }
                // 兑换上限了
                const otherName = `num${giftId}`;
                const otherInfo = activityInfo.elements.find(v => v.attributes.name == otherName)?.attributes;
                if (otherInfo &&
                    activityData[`l_limit_libao${giftId}`] >= Number(otherInfo.value)) {
                    continue;
                }
                if (!maxLimitInfo || Number(giftLimit.value) > maxCount) {
                    maxLimitInfo = giftLimit;
                    maxCount = Number(giftLimit.value);
                }
            }
            if (!maxLimitInfo) {
                break;
            }
            const giftId = maxLimitInfo.name.substring('limit'.length);
            const gitNames = ['', '小礼包', '中礼包', '大礼包', '神秘礼包'];
            const exchangeResult = await delayRequest({
                name: `兑换一个神秘的陶罐${gitNames[Number(giftId)]}`,
                url: '{!nc}exchange',
                data: {
                    act: '2138003',
                    id: giftId
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.l_jf -= maxCount;
            if (Object.hasOwn(activityData, `l_limit_libao${giftId}`)) {
                activityData[`l_limit_libao${giftId}`]++;
            }
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得神秘的陶罐${gitNames[Number(giftId)]}奖励，获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureShouHuoShiGuang({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest, isExchangeTime }) {
    const activityMainInfo = "spritefengshouhaoli";
    async function activityLogic() {
        if (!player.rule.pasture_shouhuo_shiguang) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        let sgtaskid = {
            1: "l_type47",
            2: "l_type49",
            3: "l_type66",
            4: "l_type67",
            5: "l_type72",
            6: "l_type109",
            7: "l_type111",
            8: "l_type102",
            9: "l_type68",
            10: "l_type74"
        };
        // 获取活动信息
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!mc}cgi_pasture_kingdoms_activity',
            data: {
                act: 'a16index'
            },
            retryCount: 3,
        });
        if (activityData.ecode !== 0) {
            return ErrCode.FAILED;
        }
        logger.log(`获取成功[累登${activityData.l_day}天]`);
        // const activityInfo = await utils.getPastureActivityInfo(activityMainInfo);
        const activityConfig = await utils.getXmlConfigElement('config_mc_activity_info', 'data', 'Activity_Main_Infolist', { name: activityMainInfo });
        if (!activityConfig) {
            logger.log(`获取${activityName}活动信息失败`);
            return ErrCode.FAILED;
        }
        // 领取累计登录奖励
        const dayDrawFlags = ("0000000" + activityData.l_daydraw.toString()).slice(-7).split("").reverse();
        for (let i = 0; i < activityData.l_day && i < 7; i++) {
            if (dayDrawFlags[i] === "0") {
                const signResult = await delayRequest({
                    name: `领取时光累登${i + 1}天奖励`,
                    url: '{!mc}cgi_pasture_kingdoms_activity',
                    data: {
                        act: 'a16draw',
                        id: i + 1
                    },
                });
                if (signResult.ecode === 0) {
                    const rewardStr = await utils.convertPkgToStr(signResult.s);
                    logger.log(`获得时光累登奖励，获得${rewardStr ? `[${rewardStr}]` : ''}`);
                }
            }
        }
        // 处理任务奖励
        const taskDrawFlags = ("0000000000" + activityData.l_taskdraw.toString()).slice(-10).split("").reverse();
        for (let i = 0; i < taskDrawFlags.length; i++) {
            const limit = activityConfig.elements[activityConfig.elements.length - 1].attributes.value.split(',').map(Number);
            // 检查任务是否已完成且未领取奖励
            if (taskDrawFlags[i] === "0" && activityData[sgtaskid[i + 1]] >= limit[i]) {
                const taskResult = await delayRequest({
                    name: `领取时光任务${i + 1}奖励`,
                    url: '{!mc}cgi_pasture_kingdoms_activity',
                    data: {
                        act: 'a16task',
                        id: i + 1
                    },
                });
                if (taskResult.ecode === 0) {
                    const rewardStr = await utils.convertPkgToStr(taskResult.s);
                    logger.log(`获得时光任务奖励，获得${rewardStr ? `[${rewardStr}]` : ''}`);
                }
            }
        }
        // 商店兑换功能
        if (player.rule.pasture_shouhuo_shiguang_exchange) {
            // 检查是否是活动最后一天且到了兑换时间
            if (await utils.isActivityLastDay(activityType, activityId) && isExchangeTime()) {
                if (!player.rule.pasture_shouhuo_shiguang_list) {
                    return ErrCode.SUCCESSED;
                }
                // 兑换商店物品
                const exchangeChoices = player.rule.pasture_shouhuo_shiguang_list.split(",").map(Number) || [];
                for (const choice of exchangeChoices) {
                    if (player.rule.pasture_shouhuo_shiguang_lp && choice >= 1 && choice <= 6) {
                        logger.log(`物品${choice}为粮票物品,已跳过`);
                        continue;
                    }
                    // 确保选择的索引在有效范围内 (1-15)
                    if (choice >= 1 && choice <= 13) {
                        const shopIndex = choice;
                        let exchangeLimit = 1;
                        if (choice > 3) {
                            exchangeLimit = getPriceValue(shopIndex - 3).limit;
                        }
                        // 获取已兑换次数
                        const exchangedCount = activityData[`l_shop${shopIndex}`] || 0;
                        // 计算还能兑换多少次
                        const remainingExchanges = exchangeLimit - exchangedCount;
                        // 执行兑换
                        for (let i = 0; i < remainingExchanges; i++) {
                            const exchangeResult = await delayRequest({
                                name: `兑换收获时光商品${shopIndex}`,
                                url: '{!mc}cgi_pasture_kingdoms_activity',
                                data: {
                                    act: 'a16buy',
                                    id: shopIndex
                                },
                                retryCount: 3
                            });
                            if (exchangeResult.ecode === 0) {
                                const rewardStr = await utils.convertPkgToStr(exchangeResult.s);
                                logger.log(`兑换成功,获得${rewardStr ? `[${rewardStr}]` : exchangeResult.s}`);
                            }
                            else {
                                // 兑换失败则跳出循环
                                break;
                            }
                        }
                    }
                }
            }
        }
        function getPriceValue(i) {
            const element = activityConfig.elements.find(el => el.attributes.name === `price${i}`);
            if (element) {
                // 将 value 分割为数组并转换为数字
                const [price, limit] = element.attributes.value.split(',').map(Number);
                return { price, limit };
            }
            return undefined;
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureSpringFestival({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.pasture_springfestival) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`, url: '{!mc}cgi_pasture_kingdoms_activity', data: {
                act: 'a25index'
            }, retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        for (let i = 1; i <= 10; i++) {
            if (activityData['t' + i] && activityData['t' + i] > 0 && (activityData.s == 0 || !activityData.s.toString(2).split('').reverse()[i - 1] || (activityData.s.toString(2).split('').reverse()[i - 1] && activityData.s.toString(2).split('').reverse()[i - 1] == '0'))) {
                const exchangeResult = await delayRequest({
                    name: `领取任务${i}奖励`, url: '{!mc}cgi_pasture_kingdoms_activity', data: {
                        act: 'a25task', id: i
                    },
                });
                if (exchangeResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                logger.log(`${activityName}领取任务${i}奖励成功,当前红包数量为[${activityData.num}],获得[新春红包x${exchangeResult.num - activityData.num}]`);
                activityData.num = exchangeResult.num;
                activityData.s = exchangeResult.s;
            }
        }
        if (!player.rule.pasture_springfestival_exchange) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        const activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        for (let i = 0; i < activityInfo.config.exchangeList.length; i++) {
            const exchangeItem = activityInfo.config.exchangeList[i];
            if (activityData['e' + (i + 1)] >= exchangeItem.LimitCount || activityData.num < exchangeItem.price) {
                continue;
            }
            while (exchangeItem.LimitCount > activityData['e' + (i + 1)] && activityData.num >= exchangeItem.price) {
                const exchangeResult = await delayRequest({
                    name: `消耗红包[${exchangeItem.price}]兑换${exchangeItem.rewardName}`,
                    url: '{!mc}cgi_pasture_kingdoms_activity',
                    data: {
                        act: 'a25ex', id: i + 1, num: 1
                    },
                });
                if (exchangeResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                logger.log(`消耗红包[${exchangeItem.price}]兑换${exchangeItem.rewardName}成功,获得[${exchangeItem.rewardName}x${exchangeResult.e}],剩余红包数量[${exchangeResult.num}]`);
                activityData.num = exchangeResult.num;
                activityData['e' + (i + 1)]++;
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureSSJingLing({ activityName, activityType, activityId, logger, player, time, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.pasture_yuedu) {
            return ErrCode.NOT_ENABLE;
        }
        // 不是最后一天不兑换
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        // 没到兑换时间
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        const activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        let actId = activityInfo.configNew[0].actId;
        for (let i = 0; i < activityInfo.configNew.length; i++) {
            const config = activityInfo.configNew[i];
            if (config.start_time <= time.getString().replaceAll('/', '-') && config.expire_time >= time.getString().replaceAll('/', '-')) {
                actId = config.actId;
            }
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: `${actId}001` },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        const limit = activityInfo.configNew[0].config.exchange_gift;
        for (let i = 2; i >= 0; i--) {
            const needNum = limit[i].cost.split('|').map(Number);
            while (activityData.vt_1 >= needNum[0] && activityData.vt_2 >= needNum[1] && activityData['l_limit_libao' + (i + 1)] < Number(limit[i].limitBuyTimes)) {
                const exchangeData = await delayRequest({
                    name: `兑换${limit[i].name}`,
                    url: '{!nc}exchange',
                    data: {
                        act: `${actId}003`,
                        id: i + 1,
                    },
                    retryCount: 3,
                });
                if (exchangeData.ecode == 0) {
                    for (let item in exchangeData) {
                        if (item in activityData) {
                            activityData[item] = exchangeData[item];
                        }
                    }
                    const pkg = await utils.convertPkgToStr(exchangeData?.pkg);
                    logger.log(`兑换${limit[i].name}成功,获得[${pkg}]`);
                }
                else {
                    logger.error(`${limit[i].name}失败`);
                    return ErrCode.FAILED;
                }
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureSuperRaceWeek({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest }) {
    async function activityLogic() {
        if (!player.rule.pasture_superraceweek) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!mc}cgi_pasture_kingdoms_activity',
            data: { act: 'a28index' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        const activityClaim = await delayRequest({
            name: `查看${activityName}领取信息`,
            url: '{!nc}query',
            data: { act: '9995001' },
            retryCount: 3,
        });
        if (activityClaim.ecode != 0) {
            return ErrCode.FAILED;
        }
        const taskCount = activityInfo.config.taskList.length;
        let bits = activityData.t_s.toString(2).split('').reverse();
        for (let i = 0; i < taskCount; i++) {
            if (bits[i] === '1') {
                continue;
            }
            const task = activityInfo.config.taskList[i];
            if (task.targetValue <= activityData[`t_${task.taskType}`]) {
                const giftResult = await delayRequest({
                    name: `${task.taskDesc},领取奖励`,
                    url: '{!mc}cgi_pasture_kingdoms_activity',
                    data: {
                        act: 'a28task',
                        id: task.taskId
                    },
                });
                if (giftResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                activityData.t_s = giftResult.s;
                bits = activityData.t_s.toString(2).split('').reverse();
                logger.log(`领取成功,获得[${giftResult.reward}]`);
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureTianZiWeiLie({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest }) {
    async function activityLogic() {
        if (!player.rule.pasture_tianziweilie) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        let activityData = await delayRequest({
            name: `查看${activityName}信息`, url: '{!nc}cgi_common_activity', data: { act: 'dfwmc_index' }, retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        if (activityData.dice > 0) {
            while (activityData.dice > 0) {
                let exchangeResult = await delayRequest({
                    name: `${activityName}投掷骰子一次`,
                    url: '{!nc}cgi_common_activity',
                    data: { act: 'dfwmc_play', type: 0 },
                });
                if (exchangeResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                activityData.dice = exchangeResult.dice;
                logger.log(`点数为${exchangeResult.finpos},获得奖励，获得[${exchangeResult?.s.replace(/\s*$/, "")}]`);
                activityData.round = exchangeResult.round;
            }
        }
        if (activityData.round > 0 && activityData.roundl != activityData.round) {
            while (activityData.roundl != activityData.round) {
                let result = await delayRequest({
                    name: `${activityName}领取${Number.parseInt(activityData.roundl) + 1}圈数达成奖励`,
                    url: '{!nc}cgi_common_activity',
                    data: { act: 'dfwmc_ex', id: activityData.roundl },
                });
                if ("direction" in result) {
                    logger.error(`${activityName}领取${Number.parseInt(activityData.roundl) + 1}圈数达成奖励失败[${result.direction}]`);
                    break;
                }
                else if (result.ecode != 0) {
                    return ErrCode.FAILED;
                }
                logger.log(`${activityName}领取${Number.parseInt(activityData.roundl) + 1}圈数达成奖励成功[${result.s.replace(/\s*$/, "")}]`);
                activityData.roundl = result.roundl;
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureVipGift({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest }) {
    async function activityLogic() {
        if (!player.rule.pasture_vipgift) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: {
                act: '2157001'
            },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        // 领取牧场VIP回馈礼包
        if (!activityData.vipgift && activityData.isvip) {
            const vipGiftResult = await delayRequest({
                name: `领取牧场VIP回馈礼包`,
                url: '{!nc}exchange',
                data: {
                    act: '2157002',
                    id: 1
                },
            });
            if (vipGiftResult.ecode != 0) {
                activityData.vipgift = 1;
            }
            else {
                activityData.vipgift = 1;
                const rewardStr = await utils.convertPkgToStr(vipGiftResult.pkg);
                logger.log(`获得牧场VIP回馈礼包奖励，获得[${rewardStr}]`);
            }
        }
        // 领取牧场VIP开通礼包
        if (!activityData.openvipgift && activityData.isopen) {
            const openGiftResult = await delayRequest({
                name: `领取牧场VIP开通礼包`,
                url: '{!mc}cgi_pasture_vip_score',
                data: {
                    act: 'get',
                    itemid: 2
                },
            });
            if (openGiftResult.ecode != 0) {
                activityData.openvipgift = 1;
            }
            else {
                activityData.openvipgift = 1;
                const rewardStr = await utils.convertPkgToStr(openGiftResult.pkg);
                logger.log(`获得牧场VIP开通礼包奖励，获得[${rewardStr}]`);
            }
        }
        // 领取牧场VIP年费礼包
        if (!activityData.yearvipgift && activityData.isyearvip) {
            const yearGiftResult = await delayRequest({
                name: `领取牧场VIP年费礼包`,
                url: '{!mc}cgi_pasture_vip_score',
                data: {
                    act: 'get',
                    itemid: 3
                },
            });
            if (yearGiftResult.ecode != 0) {
                activityData.yearvipgift = 1;
            }
            else {
                activityData.yearvipgift = 1;
                const rewardStr = await utils.convertPkgToStr(yearGiftResult.pkg);
                logger.log(`获得牧场VIP年费礼包奖励，获得[${rewardStr}]`);
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureXinCunHongBao({ activityName, activityType, activityId, cache, logger, player, timestamp, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.pasture_xincunhongbao) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: {
                act: '2230001'
            },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        // 领取牧场新春VIP红包
        if (player.pasture_vip_expired > timestamp() &&
            !(await cache.get('pasture_xincunhongbao_today_get'))) {
            const vipGiftResult = await delayRequest({
                name: `领取牧场新春VIP红包`,
                url: '{!nc}exchange',
                data: {
                    act: '2230003'
                },
            });
            if (vipGiftResult.ecode == -11 || vipGiftResult.ecode == 0) {
                await cache.set('pasture_xincunhongbao_today_get', '1', 'tomorrow');
            }
            else {
                await cache.set('pasture_xincunhongbao_today_get', '1', timestamp() * 1000 + 5 * 60 * 60 * 1000);
            }
        }
        // 兑换礼包
        if (!player.rule.pasture_xincunhongbao_exchange) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        const activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        for (let counter = 0; counter < 100; counter++) {
            let maxCount = 0;
            let maxLimitInfo = null;
            for (let giftId = 0; giftId <= 5; giftId++) {
                const giftLimit = activityInfo.config.gift_limit[giftId];
                if (!giftLimit) {
                    continue;
                }
                // 不够
                if (activityData.vt2641 < Number(giftLimit)) {
                    continue;
                }
                const limitMask = 0x0001 << (giftId - 1);
                // 已经领了
                if (activityData.l_exchange && limitMask) {
                    continue;
                }
                if (!maxLimitInfo || Number(giftLimit) > maxCount) {
                    maxLimitInfo = giftId + 1;
                    maxCount = Number(giftLimit);
                }
            }
            if (!maxLimitInfo) {
                break;
            }
            const exchangeResult = await delayRequest({
                name: `兑换一个牧场新春礼包${maxLimitInfo}`,
                url: '{!nc}exchange',
                data: {
                    act: '2230004',
                    id: maxLimitInfo
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt2641 -= maxCount;
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得牧场新春礼包${maxLimitInfo}奖励，获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureXingYunXiaoHaiXing({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest, isExchangeTime }) {
    async function activityLogic() {
        if (!player.rule.pasture_xingyunxiaohaixing) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`, url: '{!nc}query', data: { act: '2089001' }, retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        // 使用面包收集海星
        while (activityData.vt1915 > 0 || activityData.vt1916 > 0) {
            const shoujiResult = await delayRequest({
                name: `使用面包收集海星一次`, url: '{!nc}exchange', data: {
                    act: '2089002'
                },
            });
            if (shoujiResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt1912 = shoujiResult.vt1912;
            activityData.vt1913 = shoujiResult.vt1913;
            activityData.vt1914 = shoujiResult.vt1914;
            activityData.vt1915 = shoujiResult.vt1915;
            activityData.vt1916 = shoujiResult.vt1916;
            activityData.l_jf += 10;
            activityData.l_num += 1;
            if (shoujiResult.pkg && shoujiResult.pkg.length > 0) {
                const rewardStr = await utils.convertPkgToStr(shoujiResult.pkg);
                logger.log(`获得收集奖励，获得[${rewardStr}]`);
            }
        }
        // 使用海星兑换大奖
        while (activityData.vt1912 >= 2 && activityData.vt1913 >= 2 && activityData.vt1914 >= 2) {
            const dajiangResult = await delayRequest({
                name: `使用海星兑换大奖一次`, url: '{!nc}exchange', data: {
                    act: '2089003'
                },
            });
            if (dajiangResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt1912 = dajiangResult.vt1912;
            activityData.vt1913 = dajiangResult.vt1913;
            activityData.vt1914 = dajiangResult.vt1914;
            activityData.vt1915 = dajiangResult.vt1915;
            activityData.vt1916 = dajiangResult.vt1916;
            if (dajiangResult.pkg && dajiangResult.pkg.length > 0) {
                const rewardStr = await utils.convertPkgToStr(dajiangResult.pkg);
                logger.log(`获得大奖奖励，获得[${rewardStr}]`);
            }
        }
        // 领取累计礼包
        const activityInfo = await utils.getActivityInfo(activityType, activityId);
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        for (let giftId = 1; giftId <= 5; giftId++) {
            const limitName = `limit${giftId}`;
            const giftLimit = activityInfo.config.limit_info.find((v) => v.name == limitName);
            if (!giftLimit) {
                continue;
            }
            if (activityData.l_num < Number(giftLimit.limit)) {
                continue;
            }
            const limitMask = 0x0001 << (giftId - 1);
            // 已经领了
            if (activityData.l_limit & limitMask) {
                continue;
            }
            const limitResult = await delayRequest({
                name: `领取幸运小海星累计礼包${giftId}`, url: '{!nc}exchange', data: {
                    act: '2089005', id: giftId
                },
            });
            if (limitResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.l_limit |= limitMask;
            const rewardStr = await utils.convertPkgToStr(limitResult.pkg);
            logger.log(`获得幸运小海星累计礼包${giftId}奖励，获得[${rewardStr}]`);
        }
        // 兑换礼包
        if (!player.rule.pasture_xingyunxiaohaixing_exchange) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        for (let counter = 0; counter < 100; counter++) {
            let exit = false;
            for (let giftId = [3, 2, 1, 4], i = 1; i <= 4; i++) {
                const limitName = `ex${giftId[i - 1]}`;
                const giftLimit = activityInfo.config.exchange_info.find((v) => v.name == limitName);
                if (!giftLimit) {
                    continue;
                }
                // 积分不够
                if (activityData.l_jf < Number(giftLimit.value)) {
                    if (i === 4) {
                        exit = true;
                    }
                    continue;
                }
                // 兑换上限了
                if (i !== 4 && activityData[`l_limit_libao${i}`] >= Number(giftLimit.limit)) {
                    continue;
                }
                const exchangeResult = await delayRequest({
                    name: `兑换一个幸运小海星${giftLimit?.desc}`, url: '{!nc}exchange', data: {
                        act: '2089004', id: giftId[i - 1]
                    },
                });
                if (exchangeResult.ecode != 0) {
                    return ErrCode.FAILED;
                }
                activityData.l_jf -= Number(giftLimit.value);
                activityData.vt1912 = exchangeResult.vt1912;
                activityData.vt1913 = exchangeResult.vt1913;
                activityData.vt1914 = exchangeResult.vt1914;
                activityData.vt1915 = exchangeResult.vt1915;
                activityData.vt1916 = exchangeResult.vt1916;
                if (i !== 4) {
                    activityData[`l_limit_libao${i}`] += 1;
                }
                const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
                logger.log(`获得幸运小海星${giftLimit?.desc}奖励，获得[${rewardStr}]`);
                break;
            }
            if (exit) {
                break;
            }
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureXingZuoXingYunZhu({ activityName, activityType, activityId, logger, player, time, timestamp, utils, ErrCode, delayRequest, isExchangeTime }) {
    const activityMainInfo = "xingzuoxingyunzhu";
    async function activityLogic() {
        if (!player.rule.pasture_xingzuoxingyunzhu) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`, url: '{!nc}query', data: {
                act: '2068001'
            }, retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        // 领取VIP额外赠送的免费星座符
        if (player.pasture_vip_expired > timestamp() && !time.isToday(activityData.vip_draw_ts)) {
            const vipResult = await delayRequest({
                name: '领取牧场VIP额外赠送的免费星座符', url: '{!nc}exchange', data: {
                    act: '2068004'
                },
            });
            if (vipResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt1846 = vipResult.vt1846;
            activityData.vt1950 = vipResult.vt1950;
            activityData.vip_draw_ts = timestamp();
        }
        // 领取幸运大奖
        if (activityData.l_level >= 6) {
            const luckyGiftResult = await delayRequest({
                name: '领取星座幸运珠幸运大奖', url: '{!nc}exchange', data: {
                    act: '2068005'
                },
            });
            if (luckyGiftResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.l_level = 0;
            const rewardStr = await utils.convertPkgToStr(luckyGiftResult.pkg);
            logger.log(`获得星座幸运珠幸运大奖，获得[${rewardStr}]`);
        }
        // 探险
        while (activityData.vt1846 + activityData.vt1950 > 0) {
            const tanxianResult = await delayRequest({
                name: '星座幸运珠探险一次', url: '{!nc}exchange', data: {
                    act: '2068002'
                },
            });
            if (tanxianResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt1846 = tanxianResult.vt1846;
            activityData.vt1950 = tanxianResult.vt1950;
            activityData.l_level = tanxianResult.l_level;
            activityData.l_jf = tanxianResult.l_jf;
            activityData.l_num = tanxianResult.l_num;
            const rewardStr = await utils.convertPkgToStr(tanxianResult.pkg);
            logger.log(`星座幸运珠探险，获得[${rewardStr}]`);
        }
        // 领取累计礼包
        const activityInfo = await utils.getXmlConfigElement('config_mc_activity_info', 'data', 'Activity_Main_Infolist', { name: activityMainInfo });
        if (!activityInfo) {
            return ErrCode.FAILED;
        }
        for (let giftId = 1; giftId <= 5; giftId++) {
            const limitName = `limit${giftId}`;
            const giftLimit = activityInfo.elements.find(v => v.attributes.name == limitName).attributes;
            if (!giftLimit) {
                continue;
            }
            if (activityData.l_num < Number(giftLimit.value)) {
                continue;
            }
            const limitMask = 0x0001 << (giftId - 1);
            // 已经领了
            if (activityData.l_limit & limitMask) {
                continue;
            }
            const limitResult = await delayRequest({
                name: `领取星座幸运珠累计礼包${giftId}`, url: '{!nc}exchange', data: {
                    act: '2068006', id: giftId
                },
            });
            if (limitResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.l_limit |= limitMask;
            const rewardStr = await utils.convertPkgToStr(limitResult.pkg);
            logger.log(`获得星座幸运珠累计礼包${giftId}奖励，获得[${rewardStr}]`);
        }
        // 兑换礼包
        if (!player.rule.pasture_xingzuoxingyunzhu_exchange) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        for (let counter = 0; counter < 100; counter++) {
            let maxLimitInfo = null;
            for (let giftId = 1; giftId <= 4; giftId++) {
                const limitName = `limit${giftId + 5}`;
                const giftLimit = activityInfo.elements.find(v => v.attributes.name == limitName).attributes;
                if (!giftLimit) {
                    continue;
                }
                // 幸运值不够
                if (activityData.l_jf < Number(giftLimit.value)) {
                    continue;
                }
                if (giftId <= 3) {
                    // 兑换上限了
                    const otherName = `num${giftId}`;
                    const otherInfo = activityInfo.elements.find(v => v.attributes.name == otherName).attributes;
                    if (otherInfo && activityData[`l_limit_libao${giftId}`] >= Number(otherInfo.value)) {
                        continue;
                    }
                }
                if (!maxLimitInfo || Number(giftLimit.value) > Number(maxLimitInfo.value)) {
                    maxLimitInfo = giftLimit;
                }
            }
            if (!maxLimitInfo) {
                break;
            }
            const giftId = Number(maxLimitInfo.name.substring('limit'.length)) - 5;
            const giftName = `gift${giftId + 7}`;
            const giftInfo = activityInfo.elements.find(v => v.attributes.name == giftName).attributes;
            const exchangeResult = await delayRequest({
                name: `兑换一个星座幸运珠${giftInfo?.desc}`, url: '{!nc}exchange', data: {
                    act: '2068003', id: giftId
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.l_jf = exchangeResult.l_jf;
            activityData.l_limit_libao1 = exchangeResult.l_limit_libao1;
            activityData.l_limit_libao2 = exchangeResult.l_limit_libao2;
            activityData.l_limit_libao3 = exchangeResult.l_limit_libao3;
            activityData.vt1846 = exchangeResult.vt1846;
            activityData.vt1950 = exchangeResult.vt1950;
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得星座幸运珠${giftInfo?.desc}奖励，获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
export async function PastureYouYuanXunBao({ activityName, activityType, activityId, logger, player, utils, ErrCode, delayRequest, isExchangeTime }) {
    const exchangeNeedItem = [[40, 20, 10], [40, 20, 10], [60, 30, 15], [60, 30, 15], [76, 38, 20], [76, 38, 20], [90, 45, 25], [108, 54, 30]];
    async function activityLogic() {
        if (!player.rule.pasture_youyuanxunbao) {
            return ErrCode.NOT_ENABLE;
        }
        if (!(await utils.isActivityInPogress(activityType, activityId))) {
            return ErrCode.NOT_POGRESS;
        }
        const activityData = await delayRequest({
            name: `查看${activityName}信息`,
            url: '{!nc}query',
            data: { act: '2164001' },
            retryCount: 3,
        });
        if (activityData.ecode != 0) {
            return ErrCode.FAILED;
        }
        // 领取每日免费门票
        if (!activityData.l_limitdiff) {
            const menpiaoResult = await delayRequest({
                name: '领取游园寻宝每日免费门票',
                url: '{!nc}exchange',
                data: {
                    act: '2164004'
                },
            });
            if (menpiaoResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.vt2212 = menpiaoResult.vt2212;
            activityData.vt2213 = menpiaoResult.vt2213;
            activityData.l_limitdiff = 1;
        }
        // 兑换礼包
        if (!player.rule.pasture_youyuanxunbao_exchange) {
            return ErrCode.SUCCESSED;
        }
        if (!(await utils.isActivityLastDay(activityType, activityId))) {
            return ErrCode.SUCCESSED;
        }
        if (!isExchangeTime()) {
            return ErrCode.SUCCESSED;
        }
        for (let counter = 0; counter < 100; counter++) {
            let maxGiftIdx = -1;
            let maxGiftNeedCount = 0;
            for (let idx = 0; idx < exchangeNeedItem.length; idx++) {
                const [needCount1, needCount2] = exchangeNeedItem[idx];
                if (activityData.vt2212 < needCount1) {
                    continue;
                }
                if (activityData.vt2213 < needCount2) {
                    continue;
                }
                const giftId = maxGiftIdx + 1;
                const limitMask = 0x0001 << (giftId - 1);
                // 已经领了
                if (activityData.l_limit && limitMask) {
                    continue;
                }
                const totalCount = needCount1 + needCount2;
                if (maxGiftIdx == -1 || totalCount > maxGiftNeedCount) {
                    maxGiftIdx = idx;
                    maxGiftNeedCount = totalCount;
                }
            }
            if (maxGiftIdx == -1) {
                break;
            }
            const giftId = maxGiftIdx + 1;
            const exchangeResult = await delayRequest({
                name: `兑换游园寻宝礼包${giftId}`,
                url: '{!nc}exchange',
                data: {
                    act: '2164002',
                    id: giftId
                },
            });
            if (exchangeResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            const limitMask = 0x0001 << (giftId - 1);
            activityData.l_limit |= limitMask;
            const [needCount1, needCount2, complete] = exchangeNeedItem[maxGiftIdx];
            activityData.vt2212 -= needCount1;
            activityData.vt2213 -= needCount2;
            activityData.l_complete += complete;
            const rewardStr = await utils.convertPkgToStr(exchangeResult.pkg);
            logger.log(`获得游园寻宝礼包${giftId}奖励，获得[${rewardStr}]`);
        }
        // 领取进度礼包
        if (activityData.l_complete >= 100) {
            const giftResult = await delayRequest({
                name: `领取游园寻宝进度礼包`,
                url: '{!nc}exchange',
                data: {
                    act: '2164003'
                },
            });
            if (giftResult.ecode != 0) {
                return ErrCode.FAILED;
            }
            activityData.l_complete = 0;
            activityData.l_limit = 0;
            const rewardStr = await utils.convertPkgToStr(giftResult.pkg);
            logger.log(`获得游园寻宝进度礼包奖励，获得[${rewardStr}]`);
        }
        return ErrCode.SUCCESSED;
    }
    return activityLogic();
}
