import { specialActivityClient } from './activityPlayerClient.js';
import { activityCache } from './activityCache.js';
import { activityRewardText } from './activityHost.js';
import { isRingPluginId, ringRoster } from './ringRoster.js';
import { tomatoRoster } from './tomatoRoster.js';
import { experienceDay } from '../workers/experience.js';
import { activityQueryAttempts } from './ringRequest.js';
// 部分牧场活动使用农场配置和 nc 请求，按各原包的 activityType 选择配置。
export const activityRewardControllers = {
    AppFarmBoJinMine: 'ActivityBoJinMineEntranceController',
    AppFarmDaFuWeng: 'activitydafuweng',
    AppFarmGoldVeinRank: 'ActivityGoldVeinRankListEntranceController',
    FarmJingZuanMiJing: 'ActivityJingZuanMiJingEntranceController',
    FarmLingShi: 'ActivityTaskGiftEntranceController',
    PastureHuaLingMiJing: 'MC_JingZuanMiJingModule',
    PastureQiaoGuanZi: 'mc_act_qiaoguanzientrance',
    PastureQinLaoMuChangZhu: 'mc_act_qlmcz',
    PastureQuanEFanLi: 'mc_act_quanefanli',
    PastureVIPXingYunLi: 'mc_act_vipxingyunentrance',
    PastureYuLinLingZhu: 'mc_act_yulinglingzhu',
    PastureZhouNianQingDian: 'mc_act_zhouniangift',
};
export function isActivityReward(id) {
    return Object.hasOwn(activityRewardControllers, id);
}
export async function runActivityReward(ctx, id, collect, days, plugin) {
    const usePluginRules = plugin !== 'native';
    const clock = () => ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
    const mobile = { appid: '353', ...specialActivityClient(ctx) };
    const cacheKey = plugin + ':' + id;
    const jar = id === 'PastureQiaoGuanZi';
    const hostCache = usePluginRules && (jar || id === 'PastureQuanEFanLi')
        ? activityCache(ctx.cgi, ctx.qq, ctx.uId, plugin, clock) : undefined;
    const hostKey = jar ? 'pasture_qiaoguanzi_today' : 'pasture_quanefanli_today';
    const cached = () => hostCache ? Boolean(hostCache.get(hostKey)) : days.get(cacheKey) === experienceDay(clock());
    const mark = () => {
        if (hostCache)
            hostCache.set(hostKey, jar ? '1' : true, 'tomorrow');
        else
            days.set(cacheKey, experienceDay(clock()));
    };
    let actions = 0;
    const rewards = [];
    const result = (status, detail, authExpired = false, cooldown = false) => ({ actions, status, claimed: actions > 0, authExpired, cooldown, detail: [...rewards, detail].filter(Boolean).join(' / ') });
    const done = () => result(actions ? 'claimed' : 'online', actions ? '' : '本轮已处理');
    if (id === 'PastureQiaoGuanZi' && cached())
        return done();
    const window = ctx.magicPoolRewards?.activityWindows?.[activityRewardControllers[id]];
    const now = clock();
    if (!window || now < window.start || now > window.end)
        return result('inactive', '本期未开放');
    if (id === 'PastureQuanEFanLi' && cached())
        return done();
    let stopped;
    const request = async (path, fields, channel = 'nc') => {
        await new Promise(resolve => setTimeout(resolve, 2000));
        const read = path === 'query' || fields.act === 'dfw_index' || (fields.act === 'mod_vip' && fields.opt === 1);
        const reply = await ctx.cgi.callShark(channel, path, fields, read ? activityQueryAttempts(plugin) : 1);
        if (reply.authExpired)
            stopped = result('error', '登录态失效', true);
        else if (reply.banUntil || reply.freqCooldownUntil)
            stopped = result('idle', '请求冷却中', false, true);
        if (stopped)
            return {};
        return (reply.data ?? {});
    };
    const error = (d) => stopped ?? result('error', String(d.direction || '活动请求失败'));
    const log = (message) => ctx.log?.(id.startsWith('Pasture') ? 'ranch' : 'farm', message);
    const record = (d, label, pluginMessage) => {
        actions++;
        const items = Array.isArray(d.pkg) ? d.pkg.map(item => String(item?.name || item?.id || '道具') + 'x' + String(item?.num ?? 1)).join('、') : '';
        const message = [label, items || d.s || d.direction].filter(Boolean).join(' · ');
        rewards.push(message);
        log(usePluginRules && pluginMessage !== undefined ? pluginMessage : message);
    };
    const query = (act, client = false) => request('query', client ? { act, ...mobile } : { act });
    const exchange = (act, fields = {}) => request('exchange', { act, ...fields });
    switch (id) {
        case 'AppFarmBoJinMine':
        case 'FarmJingZuanMiJing':
        case 'PastureHuaLingMiJing': {
            const prefix = { AppFarmBoJinMine: '2423', FarmJingZuanMiJing: '2403', PastureHuaLingMiJing: '3002' }[id];
            const home = await query(prefix + '001', true);
            if (home.ecode != 0)
                return error(home);
            if (id === 'AppFarmBoJinMine') {
                const generated = await exchange('2423003', mobile);
                if (generated.ecode != 0)
                    return error(generated);
                record(generated, '生成铂金');
            }
            if (home.maxReward - home.alreadyGot <= 0 || !collect)
                break;
            const gift = await exchange(prefix + '002', mobile);
            if (gift.ecode != 0)
                return error(gift);
            let message;
            if (id === 'PastureHuaLingMiJing')
                message = `生成灵气成功,获得[${activityRewardText(gift.pkg)}]`;
            else if (id === 'FarmJingZuanMiJing')
                message = `采集气韵成功,获得[气韵x${gift.got}],已采集气韵[${gift.alreadyGot}]`;
            else
                message = `采集铂金成功,获得[铂金x${gift.got}],已采集铂金[${gift.alreadyGot}]`;
            record(gift, '采集成功', message);
            break;
        }
        case 'AppFarmDaFuWeng': {
            const path = 'cgi_common_activity';
            const home = await request(path, { act: 'dfw_index', ...mobile });
            if (home.ecode != 0)
                return error(home);
            let dice = Number(home.dice);
            while (collect && dice > 0) {
                const roll = await request(path, { act: 'dfw_play', type: 0, ...mobile });
                if (roll.ecode !== 0)
                    return error(roll);
                record(roll, '投掷成功', `矿山大富翁投掷成功，前进[${roll.finpos - roll.oldpos}]步,获得[${activityRewardText(roll.items)}]`);
                const next = Number(roll.dice);
                if (!Number.isFinite(next) || next >= dice)
                    return result('error', '投掷回包未确认剩余骰子减少');
                dice = next;
            }
            break;
        }
        case 'AppFarmGoldVeinRank':
        case 'FarmLingShi': {
            const share = id === 'AppFarmGoldVeinRank';
            const home = await query(share ? '2410001' : '2237001', true);
            if (home.ecode != 0)
                return error(home);
            if (share && !home.wshare && plugin !== 'native')
                return result('idle', '原入口未返回状态');
            if (share ? !home.wshare : home.l_gift)
                break;
            const fields = share ? mobile : { id: 1, ...mobile };
            const gift = await exchange(share ? '2410002' : '2237002', fields);
            if (share && gift.ecode == -10)
                break;
            if (gift.ecode != 0)
                return error(gift);
            const roster = isRingPluginId(plugin) ? ringRoster : tomatoRoster;
            const name = roster.find(activity => activity.module === id)?.name;
            const reward = activityRewardText(gift.pkg);
            record(gift, '领取成功', share ? `获得${name}每周分享奖励，获得[${reward}]` : `领取${name}成功,获得[${reward}]`);
            break;
        }
        case 'PastureQiaoGuanZi': {
            const home = await query('2219001');
            if (home.ecode != 0)
                return error(home);
            if (home.vt2562) {
                const gift = await exchange('2219002', { type: '1' });
                if (gift.ecode == -102)
                    mark();
                if (gift.ecode != 0)
                    return error(gift);
                record(gift, '免费敲罐', `敲开罐子获得道具[${activityRewardText(gift.pkg)}],已敲[${gift.l_times}]次(201次必得SS)`);
            }
            mark();
            break;
        }
        case 'PastureQuanEFanLi': {
            const sign = await request('cgi_common_activity', { act: 'qeflg_signin' }, 'mc');
            if (sign.ecode == 0)
                record(sign, '签到成功', `牧场全额返利购签到成功,获得${activityRewardText(sign.pkg)}`);
            else if (sign.ecode != -112)
                return error(sign);
            else if (usePluginRules)
                log('牧场全额返利购今日已签到');
            mark();
            break;
        }
        case 'PastureQinLaoMuChangZhu': {
            const home = await query('2191001');
            if (home.ecode != 0)
                return error(home);
            const gift = await exchange('2191003', { type: '1', id: '0' });
            if (gift.ecode == -10) {
                if (usePluginRules)
                    log(String(gift.direction));
                break;
            }
            if (gift.ecode != 0)
                return error(gift);
            record(gift, '领取勤劳牧场主奖励', `获得勤劳牧场主奖励，获得[${activityRewardText(gift.pkg)}]`);
            break;
        }
        case 'PastureYuLinLingZhu': {
            const lord = (fields) => request('cgi_pasture_sprite_garden', { act: 'mod_vip', ...fields }, 'mc');
            const home = await lord({ opt: 1 });
            if (home.ecode != 0)
                return error(home);
            for (const [limit, opt] of [['daylimit', 3], ['limit', 2]]) {
                if (!(home[limit] <= home.viplv))
                    continue;
                const gift = await lord(opt === 3 ? { opt } : { opt, id: home.viplv });
                if (gift.ecode == -111)
                    break;
                if (gift.ecode != 0)
                    return error(gift);
                const rewardName = opt === 3 ? '每日礼包' : '礼包';
                record(gift, '领取领主礼包', `牧场御灵领主领取领主${home.viplv}${rewardName}成功,获得[${gift.s}]`);
            }
            break;
        }
        case 'PastureVIPXingYunLi': {
            const home = await query('2168001');
            if (home.ecode != 0)
                return error(home);
            let tickets = Number(home.vt2246);
            while (tickets > 0) {
                const draw = await exchange('2168002');
                if (draw.ecode != 0)
                    return error(draw);
                record(draw, '领取幸运礼', `获得幸运礼奖励，获得[${activityRewardText(draw.pkg)}]`);
                // The original replaces the balance with the receipt value before checking the loop again.
                if (usePluginRules && draw.vt2246 === undefined)
                    break;
                const next = Number(draw.vt2246);
                if (!Number.isFinite(next) || next >= tickets)
                    return result('error', '抽取回包未确认剩余奖券减少');
                tickets = next;
            }
            break;
        }
        case 'PastureZhouNianQingDian': {
            const home = await query('2238001');
            if (home.ecode != 0)
                return error(home);
            let currency = Number(home.vt2655);
            for (let claimed = Number(home.l_gift); claimed < 2 && currency >= 100; claimed++) {
                const gift = await exchange('2238002');
                if (gift.ecode != 0)
                    return error(gift);
                record(gift, '领取周年庆典礼包');
                currency -= 100;
            }
            break;
        }
    }
    return done();
}
