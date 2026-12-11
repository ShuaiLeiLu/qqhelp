import { setImmediate as nextTurn } from 'node:timers/promises';
import { isRetryableError } from '../../qq/cgi.js';
import { experienceDay, experienceInteger as integer } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchTextIsZero } from './ranchInventoryFields.js';
const CONTRIBUTION_LIMITS = [3, 3, 5, 8, 12, 16, 20];
const CONTRIBUTION_ITEMS = {
    '红色营养液': [274], '黄色营养液': [275], '白色营养液': [276],
    '红色&白色营养液': [274, 276], '黄色&白色营养液': [275, 276],
};
const XIANBI_OPTIONS = {
    7: '特级经验种子', 8: '特级体力种子', 12: '速度种子', 14: '天命种子',
    142: '朱雀1阶', 145: '青龙1阶', 148: '白虎1阶', 151: '玄武1阶',
    849: '高级暴击碎片', 850: '高级闪避碎片', 851: '高级吸血碎片', 852: '高级格挡碎片',
    1576: '深海蓝晶石', 1577: '深海绿晶石', 1578: '深海黄晶石',
    2018: '特级暴击碎片', 2019: '特级闪避碎片', 2020: '特级吸血碎片', 2021: '特级格挡碎片',
    2145: '星星石', 2173: '三色精华', 2232: '高级强力碎片', 2233: '特级强力碎片',
    2304: '科技点', 2412: '黑魔晶', 2464: '炫彩魔瓶',
    2841: '普通忘尘丹', 2842: '高级忘尘丹', 2843: '特级忘尘丹',
};
const EQUIPMENT_PARTS = {
    精良战士: ['长剑', '盔甲', '戒指', '饰品'],
    精良狂战: ['斧', '盔甲', '戒指', '饰品'],
    史诗战士: ['长剑', '护甲', '戒指', '饰品'],
    史诗狂战: ['斧', '刃甲', '戒指', '饰品'],
};
function xianbiSelected(id, name, selected) {
    // 0x72ef34 applies the equipment name gates before its numeric dispatch.
    for (const [group, parts] of Object.entries(EQUIPMENT_PARTS)) {
        if (!name.includes(group))
            continue;
        // Each native check searches for the final character, e.g. 指 for 戒指.
        if (parts.some(part => name.includes(part.slice(-1)) && !selected.has(group + part)))
            return false;
    }
    const option = XIANBI_OPTIONS[id];
    return option !== undefined && selected.has(option) && (id > 14 || name.includes('种子'));
}
function row(value) {
    return value && typeof value === 'object' && !Array.isArray(value) ? value : undefined;
}
function list(value) {
    return Array.isArray(value) ? value : [];
}
function positiveId(value) {
    if (typeof value === 'string' && /^[1-9]\d*$/.test(value))
        return value;
    const id = integer(value);
    return id !== undefined && id > 0 ? String(id) : undefined;
}
export function desktopFarmFamilyEnabled(farm) {
    return farm.autoFamilySignJs || farm.jzExchange || farm.autoJoinFamily || farm.autoAcceptFamily
        || farm.autoOutFamily || farm.familyXianBiExchange.length > 0;
}
export function desktopFarmFamilyPhase(now) {
    const hour = new Date((now + 8 * 3600) * 1000).getUTCHours();
    return `${experienceDay(now)}-${hour >= 11 ? '11' : '00'}`;
}
function outsideCurrentGameDay(timestamp, now) {
    const utcOffset = 8 * 3600;
    const dayStart = BigInt(Math.floor((now + utcOffset) / 86400) * 86400 - utcOffset);
    const stamp = ranchInventoryInt64(timestamp);
    return stamp < dayStart || stamp >= dayStart + 86400n;
}
/** 0x737094 reads the team index and family home, then branches on the recommendation list. */
export async function runDesktopFarmFamily(ctx, scope = 'home') {
    const { cgi, options, active, onAction } = ctx;
    if (!active())
        return;
    let stopped;
    const usable = (reply) => {
        if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil)
            stopped = reply;
        return !stopped && active();
    };
    const read = async (action) => {
        if (stopped || !active())
            return;
        const reply = await cgi.callNC(action, {});
        const data = row(reply.data);
        return usable(reply) && reply.ok && ranchTextIsZero(data?.ecode) ? data : undefined;
    };
    const write = async (action, args, label) => {
        if (stopped || !active())
            return;
        const reply = await cgi.callNCOnce(action, args);
        const data = row(reply.data);
        if (!usable(reply))
            return;
        const success = ranchTextIsZero(data?.ecode);
        if (success ? !reply.ok : integer(data?.ecode) === undefined) {
            stopped = reply;
            return;
        }
        if (success)
            onAction(label);
        return data;
    };
    const claimTasks = async () => {
        const tasks = await read('NCJZTaskList');
        for (const [index, raw] of list(tasks?.task).entries()) {
            const task = row(raw);
            if (!ranchTextIsZero(task?.bit))
                continue;
            const needed = ranchInventoryInt64(task?.needNum);
            const completed = ranchInventoryInt64(task?.compeleted_num);
            if (completed < needed)
                continue;
            await write('NCJZTaskGift', { draw_id: index + 1 }, `完成家族【任务${index + 1}】并领取奖励`);
            if (stopped || !active())
                return stopped;
        }
    };
    if (scope === 'tasks') {
        await claimTasks();
        return stopped;
    }
    const readHome = async () => usable(await cgi.readFarmFamilyTeam()) ? read('NCJZHome') : undefined;
    const applyForFamily = async (recommend) => {
        if (!active())
            return false;
        const reply = await cgi.callNC('NCJZMyJoin', {});
        if (!usable(reply))
            return false;
        const data = row(reply.data);
        const success = ranchTextIsZero(data?.ecode);
        if (isRetryableError(data))
            return false;
        if (success ? (!reply.ok || !Array.isArray(data?.myrecord)) : integer(data?.ecode) === undefined)
            return false;
        // 0x7371f2 initializes the pending count before reading the application list.
        const records = success ? list(data?.myrecord) : [];
        let pending = records.length;
        for (const raw of records) {
            const entry = row(raw);
            const id = String(ranchInventoryInt32(entry?.id));
            const name = String(entry?.family_name ?? '');
            const stamp = ranchInventoryInt64(entry?.apply_ts);
            const elapsed = BigInt(Math.floor(ctx.now())) - stamp;
            if (elapsed >= 90000n || elapsed <= -90000n) {
                await write('NCJZCancelJoin', { id }, `取消申请加入【${name}】家族 理由：申请超过24小时未通过`);
            }
            if (ranchInventoryInt64(entry?.status) === 2n) {
                await write('NCJZNOJoin', { id }, `申请加入【${name}】家族被拒绝`);
                pending--;
            }
            if (stopped || !active())
                return false;
        }
        if (pending < 5) {
            for (const raw of recommend) {
                const family = row(raw);
                const level = ranchInventoryInt64(family?.lv);
                const capacity = BigInt.asIntN(64, 50n + 5n * (level - 1n));
                if (ranchInventoryInt64(family?.memNum) >= capacity)
                    continue;
                const id = String(ranchInventoryInt32(family?.family_id));
                const joined = await write('NCJZJoin', { id }, `申请加入【${String(family?.name ?? '')}】家族成功，等待审批`);
                if (stopped || !active())
                    return false;
                if (joined && !ranchTextIsZero(joined.ecode) && String(joined.direction ?? '').includes('已经达到最大申请数量')) {
                    ctx.onNotice?.('已经申请了5个家族，等待审批');
                    return false;
                }
            }
        }
        return true;
    };
    let home = await readHome();
    // 0x73732a permits eleven deferred re-reads of the recommendation state.
    const retries = ctx.retryState ?? { count: 0 };
    while (home && Object.hasOwn(home, 'recommend')) {
        if (!options.autoJoinFamily || !await applyForFamily(list(home.recommend)) || retries.count >= 11)
            return stopped;
        await nextTurn();
        if (!active())
            return stopped;
        retries.count++;
        home = await readHome();
    }
    if (!home)
        return stopped;
    const family = row(home.family);
    const my = row(home.my);
    const level = ranchInventoryInt32(family?.lv);
    const role = ranchInventoryInt32(my?.level);
    if (role < 4) {
        const members = options.autoOutFamily ? await read('NCJZMemberList') : undefined;
        for (const raw of list(members?.member)) {
            const member = row(raw);
            if (ranchInventoryInt64(member?.level) !== 5n || !ranchTextIsZero(member?.status))
                continue;
            const elapsed = BigInt(Math.floor(ctx.now())) - ranchInventoryInt64(member?.day_contribution_ts);
            if (elapsed > -259200n && elapsed < 259200n)
                continue;
            const uin = positiveId(member?.uin);
            if (!uin || uin === ctx.qq)
                continue;
            await write('NCJZMemberOut', { member: uin, id: 6 }, '踢出不活跃成员（连续三天0贡献）');
            if (stopped || !active())
                return stopped;
        }
        const count = ranchInventoryInt32(family?.curr_num);
        const capacity = (50 + 5 * (level - 1)) | 0;
        if (options.autoAcceptFamily && count !== capacity) {
            const applications = await read('NCJZAcceptList');
            for (const raw of list(applications?.record)) {
                const applicant = row(raw);
                if (ranchInventoryInt64(applicant?.farm_lv) < 50n)
                    continue;
                const qq = String(ranchInventoryInt64(applicant?.QQ));
                const accepted = await write('NCJZAccept', { user: qq, id: 1 }, `审批[${String(applicant?.nick ?? '')}]的家族申请`);
                if (stopped || !active())
                    break;
                if (accepted && !ranchTextIsZero(accepted.ecode) && String(accepted.direction ?? '').includes('已到达当前人口上限'))
                    break;
            }
        }
    }
    if (options.autoFamilySignJs && !options.closeLoginSign && outsideCurrentGameDay(my?.sign_ts, ctx.now())) {
        await write('NCJZSign', {}, '家族签到成功：签到进度+1 个人贡献+10');
    }
    await claimTasks();
    if (stopped || !active())
        return stopped;
    if (options.jzExchange && ctx.canExchangeContribution?.() !== false) {
        const shop = await read('NCJZShopList');
        const dailyDraw = ranchInventoryInt64(shop?.daily_shop_draw);
        const cap = CONTRIBUTION_LIMITS[ranchInventoryInt32(family?.shop_lv)] ?? 3;
        const contribution = ranchInventoryInt32(my?.contribution);
        const items = CONTRIBUTION_ITEMS[options.jzExchangeItem] ?? [];
        if (shop && dailyDraw < cap) {
            const gifts = list(shop?.gifts);
            for (const [index, price] of list(shop?.conf).entries()) {
                if (ctx.canExchangeContribution?.() === false)
                    break;
                const cost = ranchInventoryInt64(price);
                const gift = row(gifts[index]);
                if (cost > contribution || ranchInventoryInt64(gift?.type) !== 37n
                    || !items.includes(ranchInventoryInt32(gift?.id)))
                    continue;
                const name = String(gift?.name ?? '');
                const quantity = ranchInventoryInt32(gift?.num);
                await write('NCJZShopGift', { draw_id: index + 1 }, `在家族商店兑换${name}×${quantity} 贡献-${BigInt.asIntN(32, cost)}`);
                if (stopped || !active())
                    return stopped;
            }
        }
    }
    if (desktopFarmFamilyPhase(ctx.now()).endsWith('-11')) {
        const tree = await read('NCJZTreeHome');
        if (tree && ranchInventoryInt64(tree.shake_num) < ranchInventoryInt64(tree.max_hongbaoNum)) {
            if (outsideCurrentGameDay(tree.shake_ts, ctx.now())) {
                await write('NCJZTreeGift', {}, '自动处理家族[摇钱树]');
            }
        }
    }
    const shop = await read('NCJZXBHome');
    if (shop && options.familyXianBiExchange.length > 0) {
        const prices = list(shop?.pool_price);
        const claimed = list(shop?.ts);
        const selected = new Set(options.familyXianBiExchange);
        let balance = ranchInventoryInt32(shop?.xianbi);
        for (const [index, raw] of list(shop?.pool_gift).entries()) {
            const gift = row(raw);
            if (index >= prices.length || index >= claimed.length)
                break;
            const cost = ranchInventoryInt32(prices[index]);
            const name = String(gift?.name ?? '');
            const itemId = ranchInventoryInt32(gift?.id);
            const claimStamp = ranchInventoryInt64(claimed[index]);
            if (cost > balance || claimStamp > 0n
                || !xianbiSelected(itemId, name, selected))
                continue;
            balance = (balance - cost) | 0;
            await write('NCJZXBExchange', { id: index + 1 }, `家族仙币商店兑换：${name}[${itemId}]×${ranchInventoryInt32(gift?.num)} 仙币-${cost} 剩余仙币：${balance}`);
            if (stopped || !active())
                return stopped;
        }
    }
    return stopped;
}
