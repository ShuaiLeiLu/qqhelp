import { specialActivityClient } from './activityPlayerClient.js';
import { isRetryableError } from '../qq/cgi.js';
import { ringRequest } from './ringRequest.js';
import { activityRewardText } from './activityHost.js';
import { GIFT_LIMIT_2245 } from '../workers/modules/activitiesExt.js';
import { runMagicXingju } from '../workers/modules/magicPoolXingju.js';
async function manaTasks(request, log) {
    const home = await request('query', { act: '2245001' });
    if (home.ecode !== 0)
        return false;
    const complete = home.mission_complete_times_list;
    const claimed = home.mission_ex_times_list;
    const progress = home.sub_mission_complete_times;
    if (!Array.isArray(complete))
        return false;
    let score = Number(home.score);
    for (const [i, raw] of complete.entries()) {
        if (!Array.isArray(claimed))
            return false;
        // JSC compares the wire values first. Only ++ coerces the counters to numbers.
        let level = raw;
        let count = claimed[i];
        for (let attempt = 0; attempt < 3 && level > count; attempt++) {
            const id = level + i * 10;
            const reply = await request('exchange', { act: '2245002', id }, true);
            if (reply.ecode === -10 || reply.direction === '已经领取过了')
                continue;
            if (reply.ecode !== 0)
                return false;
            count++;
            score++;
            const nextThreshold = GIFT_LIMIT_2245['l' + (id + 1)];
            if (nextThreshold !== undefined) {
                if (!Array.isArray(progress))
                    return false;
                if (String(nextThreshold) <= progress[i])
                    level++;
            }
            log(`农场魔法池每日任务领取任务${i + 1}第${level}次奖励,获得[${activityRewardText(reply.pkg)}]`);
        }
    }
    for (const [index, threshold] of [4, 8, 12].entries()) {
        if (score >= threshold && !(Number(home.score_ex_flag) & (1 << index))) {
            const reply = await request('exchange', { act: '2245003', id: index + 1 }, true);
            if (reply.ecode !== 0)
                return false;
            log(`农场魔法池每日任务领取完成${threshold}次任务奖励,获得[${activityRewardText(reply.pkg)}]`);
        }
    }
    return true;
}
async function muguang(request, exchange, log) {
    for (let pass = 0; pass < 2; pass++) {
        const home = await request('query', { act: '2404001' });
        if (home.ecode != 0)
            return false;
        for (const task of home.taskList) {
            if (task.flag == 0 && !home.l_gift) {
                const reply = await request('exchange', { act: '2404002', id: task.taskid }, true);
                if (reply.ecode == 0)
                    log(`领取农场暮光传记-任务${String(task.taskid).slice(-2)}奖励成功,获得[${activityRewardText(reply.pkg)}]`);
            }
        }
    }
    if (!exchange)
        return true;
    const shop = await request('query', { act: '2406001', id: 4 });
    if (shop.ecode != 0)
        return false;
    if (shop.limit1 != 0)
        return true;
    const gift = await request('exchange', { act: '2406002', id: 4001, num: 1 }, true);
    if (gift.ecode != 0)
        return false;
    log(`农场暮光传记商城零元购成功,获得[${activityRewardText(gift.pkg)}]`);
    return true;
}
async function convertParts(request, info, prizes, materials, log) {
    const path = 'cgi_common_activity';
    const home = await request(path, { act: 'ckdhb_exindex' });
    if (home.ecode !== 0 || !info)
        return false;
    const merge = (reply) => {
        for (const key of Object.keys(reply))
            if (home[key] !== undefined)
                home[key] = reply[key];
    };
    if (typeof prizes === 'boolean' || !(prizes.length > 0))
        return true;
    const selectedConversions = materials;
    log('矿山工具转换器开始按顺序兑换物品...');
    for (const selection of prizes) {
        const index = Number.parseInt(String(selection));
        const prize = info.right[index];
        if (!prize) {
            log(`矿山工具转换器物品${index + 1}不存在，跳过`);
            continue;
        }
        const used = 'ex' + (index + 1);
        while (home[used] < prize.limit) {
            const remaining = Number(prize.limit) - Number(home[used]);
            const target = remaining * prize.jifen;
            const gap = target - Number(home.score);
            if (gap > 0 && selectedConversions.length !== 0) {
                // The original converts using the initial gap for every material, even after a partial fill.
                const targetScore = typeof home.score === 'string' ? home.score + gap : target;
                for (const conversionIndex of selectedConversions) {
                    const [slot, cap = '0'] = conversionIndex.toString().split(':');
                    const item = info.left[Number.parseInt(slot)];
                    if (!item)
                        continue;
                    const available = Math.floor(Number(home['item' + item.id]) / item.num);
                    const count = Number.parseInt(cap);
                    const batches = Math.min(available, count === 0 ? Math.ceil(gap / item.jifen) : count);
                    if (!(batches > 0))
                        continue;
                    const reply = await request(path, { act: 'ckdhb_convert', index: item.index, num: item.num * batches }, true);
                    const description = `矿山工具转换器使用${item.tips}x${item.num * batches}兑换${item.jifen * batches}积分`;
                    if (reply.ecode === 0) {
                        log(description + '成功');
                        merge(reply);
                    }
                    else
                        log(description + '失败,' + (reply.direction || '未知原因'));
                    if (home.score >= targetScore)
                        break;
                }
            }
            const num = Math.min(remaining, Math.floor(Number(home.score) / prize.jifen));
            if (!(num > 0)) {
                log(`矿山工具转换器积分不足且无法转换更多道具，结束兑换${prize.tips}`);
                break;
            }
            const reply = await request(path, { act: 'ckdhb_ex', id: index + 1, num }, true);
            const description = `矿山工具转换器使用${prize.jifen * num}积分兑换${prize.tips}x${num}`;
            log(description + (reply.ecode === 0 ? `成功,获得[${reply.s}]` : '失败,' + (reply.direction || '未知原因')));
            // A transport failure or an acknowledgement without resource state must be reconciled at the next homepage.
            if (reply.ecode == null || isRetryableError(reply) ||
                (reply.ecode === 0 && reply[used] === undefined && reply.score === undefined))
                return false;
            if (reply.ecode === 0)
                merge(reply);
        }
    }
    return true;
}
export async function runRingActivity(ctx, id, rule) {
    let actions = 0, authExpired = false, cooldown = false;
    const result = (status) => ({
        status, actions, claimed: actions > 0, authExpired, cooldown, detail: id,
    });
    const prizes = (rule.app_farm_partConversion || []);
    const materials = (rule.app_farm_partConversionExchange || []);
    const log = (message) => ctx.log?.('farm', message);
    if (id === 'Farm30XingJuBianLiang') {
        if (!rule.farm_xingjubianliang)
            return result('disabled');
        const round = await runMagicXingju({ ...ctx, farm: { ...ctx.farm, activityAutoLottery: true,
                actXingjuExchange500: Boolean(rule.farm_xingjubianliang_exchange_500),
                activityAutoExchange: true, actXingjuExchange: Boolean(rule.farm_xingjubianliang_exchange) } }, 'ring');
        ({ actions, authExpired, cooldown } = round);
        return result(round.inactive ? 'inactive' : authExpired || cooldown || round.failed || round.unresolved ? 'error' : actions ? 'claimed' : 'online');
    }
    const mana = id === 'FarmMoFaChi';
    const twilight = id === 'FarmMuGuang';
    if (!mana && !twilight && id !== 'FarmPartConversion')
        throw Error('未知戒版入口 ' + id);
    if (mana && !rule.farm_mofachi || twilight && !rule.farm_muguang)
        return result('disabled');
    if (!mana && !twilight && typeof prizes !== 'boolean' && prizes.length === 0
        && typeof materials !== 'boolean' && materials.length === 0) {
        log('矿山工具转换器未选择任何兑换道具或转换物品，跳过任务');
        return result('online');
    }
    const catalog = ctx.magicPoolRewards;
    const info = catalog?.partConversion;
    const period = twilight ? ctx.magicPoolRewards?.muguang
        : info ?? ctx.magicPoolRewards?.activityWindows?.ActivityPartConversionEntranceController;
    const now = ctx.farmNowSeconds?.() ?? Date.now() / 1000;
    if (!mana && (!period || now < period.start || now > period.end))
        return result('inactive');
    const suspended = Symbol();
    const request = async (path, fields, write) => {
        const reply = await ringRequest(ctx, path, { ...fields, appid: '353', ...specialActivityClient(ctx) }, !write);
        authExpired = Boolean(reply.authExpired);
        cooldown = Boolean(reply.freqCooldownUntil || reply.banUntil);
        if (authExpired || cooldown)
            throw suspended;
        const data = (reply.data ?? {});
        const confirmed = twilight ? data.ecode == 0 : data.ecode === 0;
        const alreadyClaimed = fields.act === '2245002' && data.direction === '已经领取过了';
        if (write && confirmed && !alreadyClaimed)
            actions++;
        return data;
    };
    try {
        const raw = !mana && !twilight ? catalog?.activityData?.farm.find(row => row.entranceController === 'ActivityPartConversionEntranceController') : undefined;
        const converter = raw ? { left: raw.left_item, right: raw.right_item } : info;
        const ok = mana ? await manaTasks(request, log) : twilight ? await muguang(request, Boolean(rule.farm_muguang_exchange), log)
            : await convertParts(request, converter, prizes, materials, log);
        return result(ok ? actions ? 'claimed' : 'online' : 'error');
    }
    catch (error) {
        if (error !== suspended)
            throw error;
        return result('error');
    }
}
