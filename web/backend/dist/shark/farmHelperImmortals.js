import { farmFriendId } from '../workers/modules/farmFriends.js';
import { timeYardBlocked } from '../workers/modules/timeYard.js';
const object = (value) => (value && typeof value === 'object' ? value : {});
const choices = (value) => (Array.isArray(value) ? value.map(Number) : []);
const wait = (ms) => new Promise((r) => setTimeout(r, ms));
const immortals = ['小仙女', '土地公', '财神爷', '仙皇'];
const rewardFertilizers = { 3: '极速化肥', 7: '飞速化肥', 32: '极速有机化肥' };
function dedicationReward(name, offer) {
    let reward;
    switch (offer.type == null ? undefined : Number(offer.type)) {
        case 0: return '太悲剧了！' + name + '没有感觉到您的诚意，没有道具赏赐给您。';
        case 3:
            reward = rewardFertilizers[String(offer.item)] ?? '化肥';
            break;
        case 6:
            reward = '金币';
            break;
        case 30:
            reward = '经验';
            break;
        default: return JSON.stringify(offer);
    }
    return name + '被您的诚意打动。获得[' + reward + 'x' + offer.num + ']';
}
export class HelperImmortals {
    busy = false;
    started = false;
    inviteAt = 0;
    get running() {
        return this.busy;
    }
    due(now) {
        return !this.busy && (!this.started || now >= this.inviteAt);
    }
    async run(rule, cgi, now, manual = false, delay = wait, onMessage) {
        const result = (ok, actions, summary, authExpired = false) => ({
            ok,
            actions,
            summary,
            authExpired,
        });
        if (!rule.xiaoxian_enable || this.busy || (!manual && !this.due(now())))
            return result(true, 0, '');
        this.busy = true;
        let actions = 0, stopped;
        const notes = [];
        function report(message) {
            notes.push(message);
            onMessage?.(message);
        }
        const interval = Math.max(1, Number(rule.xiaoxian_interval) || 1800);
        this.inviteAt = now() + interval;
        async function call(path, params) {
            const reply = await cgi.callShark('nc', path, params);
            if (timeYardBlocked(reply) || !reply.data) {
                stopped = reply;
                throw new Error(reply.message || '小仙操作未确认');
            }
            return reply.data;
        }
        async function readImmortal(path, params) {
            for (;;) {
                const value = object(await call(path, params));
                if (value.ecode === undefined)
                    throw new Error('小仙查询缺少状态码');
                if (Number(value.ecode) === 0)
                    return value;
            }
        }
        try {
            if (manual || !this.started) {
                // onStart runs dedication and salary once, in the configured order.
                this.started = true;
                for (const module of choices(rule.xiaoxian_modules)) {
                    if (module === 2) {
                        const income = object(await call('cgi_farm_sx_get_money', {}));
                        if (Number(income.ecode) === 0) {
                            if (Number(income.money) > 0)
                                actions++;
                            report(income.money == 0 ? '尚未收到好友的供奉哦！' : '好友功德簿收取获得[金币x' + income.money + ']');
                        }
                    }
                    else if (module === 1) {
                        let successfulOffers = 0;
                        const order = choices(rule.xiaoxian_dedicate);
                        const friends = await call('cgi_farm_getFriendList', { mod: 'friend' });
                        if (!Array.isArray(friends)) {
                            report('获取好友列表失败');
                            continue;
                        }
                        const targets = [];
                        const at = now();
                        for (const friend of friends) {
                            const qq = farmFriendId(friend?.uin), uid = farmFriendId(friend?.uId);
                            if (!qq || !uid)
                                continue;
                            const deity = await readImmortal('cgi_farm_sx_dedicate_list', { ownerId: uid, f: 1 });
                            if (Number(deity.validTime) > at)
                                targets.push({ qq, uid, type: Number(deity.id) - 92000 });
                        }
                        for (const type of order.filter((id) => id >= 1 && id <= 4)) {
                            for (const friend of targets.filter((f) => f.type === type)) {
                                let offer;
                                do {
                                    offer = object(await call('cgi_farm_sx_dedicate', { ownerId: friend.uid }));
                                    if (Number(offer.ecode) === -10000) {
                                        if (offer.direction !== undefined)
                                            report(String(offer.direction));
                                        await delay(60000);
                                    }
                                } while (Number(offer.ecode) === -10000);
                                if (Number(offer.ecode) === 0) {
                                    actions++;
                                    report(dedicationReward(immortals[type - 1], offer));
                                    successfulOffers++;
                                    report('当前已成功供奉' + successfulOffers + '次');
                                }
                                if (Number(offer.ecode) === -10002) {
                                    report('你不在他的好友列表里。');
                                    if (rule.xiaoxian_delete_friend === true) {
                                        const removed = object(await call('cgi_farm_friend', { act: 'del', fuin: friend.qq }));
                                        if (Number(removed.ecode) === 0)
                                            actions++;
                                    }
                                    else {
                                        report('未开启小仙自动删除好友，跳过删除好友【' + friend.qq + '】。');
                                    }
                                }
                                await delay(5000);
                            }
                        }
                    }
                }
            }
            const types = choices(rule.xiaoxian_add_friends).filter((id) => id >= 1 && id <= 4);
            if (types.length) {
                let checked = 0, matched = 0, invited = 0;
                for (let round = 0; round < 10; round++) {
                    const group = await readImmortal('cgi_farm_friend', { act: 's', id: 6 });
                    if (!Array.isArray(group.list))
                        throw new Error('小仙推荐列表无效');
                    const roster = await call('cgi_farm_getFriendList', { uinlist: group.list.join(',') });
                    if (!Array.isArray(roster))
                        continue;
                    checked += roster.length;
                    const at = now();
                    for (const friend of roster) {
                        const qq = farmFriendId(friend?.uin), uid = farmFriendId(friend?.uId);
                        if (!qq || !uid)
                            continue;
                        const deity = await readImmortal('cgi_farm_sx_dedicate_list', { ownerId: uid, f: 2 });
                        if (Number(deity.validTime) > at && types.includes(Number(deity.id) - 92000)) {
                            matched++;
                            const invite = object(await call('cgi_farm_friend', { act: 'invit', fuin: qq }));
                            invited++;
                            if (Number(invite.ecode) === 0)
                                actions++;
                        }
                    }
                    await delay(5000);
                }
                report(`[小仙] 添加好友扫描汇总：检查${checked}人，符合策略${matched}人，已申请${invited}人。`);
                this.inviteAt = now() + interval;
            }
            else
                this.inviteAt = Infinity;
            return result(true, actions, notes.join(' / ') || '小仙巡检完成');
        }
        catch (error) {
            this.inviteAt = now() + interval;
            if (stopped)
                return result(false, actions, stopped.message || '小仙请求停止', stopped.authExpired);
            throw error;
        }
        finally {
            this.busy = false;
        }
    }
}
