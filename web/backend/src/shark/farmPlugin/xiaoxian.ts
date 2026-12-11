// @ts-nocheck
// 原包 xiaoxian.jsc 的函数文本与模块初始化常量。每个账号独立创建状态。
import { FarmGameDate as Date } from './gameDate.js';
export function xiaoxianModule(modules) {
    const { player, cache, delay } = modules.shark;
    const { bizUtils } = modules.utils;
    const { pluginStatus } = modules.model;
    const { timestamp, slog, getNextDayMS } = modules.common;
    async function runXiaoxianAuto() {
        const rule = player.rule;
        if (!rule.enable_xiaoxian)
            return;
        const st = pluginStatus.other.xiaoxian;
        if (st.running)
            return;
        const intervalMin = Number(rule.xiaoxian_interval) || 30;
        if (st.lastTime && timestamp() - st.lastTime < intervalMin * 60)
            return;
        st.running = true;
        try {
            await passXiaoxian(st);
            st.ok = true;
            st.direction = '';
        }
        catch (e) {
            st.ok = false;
            st.direction = (e && e.message) || String(e);
            slog(st, `${P}本轮执行异常[${st.direction}]`, true);
        }
        st.lastTime = timestamp();
        st.running = false;
    }
    async function passXiaoxian(st) {
        const rule = player.rule;
        const acts = { money: 0, gongfeng: 0, addfriend: 0 };
        // ===== 收取供奉金币 =====
        if (rule.getMoney) {
            const ret = await bizUtils.actpost(0, `${P}-收取供奉`, '{!nc}cgi_farm_sx_get_money', {});
            if (ret && ret.ecode == 0) {
                acts.money = ret.money || 0;
                slog(st, `${P}${acts.money > 0 ? `收取供奉金币x${acts.money}` : '暂无可收取的供奉金币'}`);
            }
            else {
                slog(st, `${P}收取供奉失败[${(ret && ret.direction) || '未知错误'}]`, true);
            }
        }
        // ===== 供奉好友小仙（每日一次） =====
        if (Array.isArray(rule.gongFdelect) && rule.gongFdelect.length > 0) {
            if (cache.get('xiaoxian_gongfeng_done') === todayStr()) {
                slog(st, `${P}今日供奉已完成，明日再续`);
            }
            else {
                acts.gongfeng = await dedicateMyFriends(st, rule.gongFdelect);
                cache.set('xiaoxian_gongfeng_done', todayStr(), 24 * 3600 * 1000);
            }
        }
        // ===== 添加好友（扫推荐列表，按对方守护小仙类型筛选） =====
        if (Array.isArray(rule.xiaoxian_addfris) && rule.xiaoxian_addfris.length > 0) {
            acts.addfriend = await addFriendsByGuardian(st, rule.xiaoxian_addfris);
        }
        const parts = [];
        if (acts.money)
            parts.push(`金币x${acts.money}`);
        if (acts.gongfeng)
            parts.push(`供奉x${acts.gongfeng}`);
        if (acts.addfriend)
            parts.push(`加好友x${acts.addfriend}`);
        st.summary = parts.length ? parts.join(' ') : '本轮无动作';
    }
    async function dedicateMyFriends(st, gongFdelect) {
        // 解析供奉选项 → 小仙类型集合
        const immortalIds = [...new Set(gongFdelect.map((m) => Number(m)).filter((id) => IMMORTAL_NAMES[id]))];
        if (immortalIds.length == 0)
            return 0;
        let friends = await bizUtils.actpost(0, `${P}-好友列表`, '{!nc}cgi_farm_getFriendList', { mod: 'friend' });
        if (!Array.isArray(friends) || friends.length == 0) {
            slog(st, `${P}获取好友列表失败`, true);
            return 0;
        }
        const tasks = immortalIds.map((id) => ({ id, list: [] }));
        let count = 0;
        for (const friend of friends) {
            if (count >= 50)
                break;
            const guardian = await bizUtils.actpost(0, `${P}-查看好友${friend.uin}小仙`, '{!nc}cgi_farm_sx_dedicate_list', { ownerId: friend.uId, f: 1 });
            if (!guardian || guardian.ecode != 0)
                continue;
            const gid = GUARDIAN_ID_MAP[guardian.id] || guardian.id;
            if (gid != 0 && guardian.validTime > timestamp()) {
                const task = tasks.find((t) => t.id == gid);
                if (task) {
                    task.list.push({ uId: friend.uId, uin: friend.uin });
                    count += 1;
                }
            }
        }
        for (const t of tasks) {
            if (t.list.length > 0)
                slog(st, `${P}找到${t.list.length}位好友的${IMMORTAL_NAMES[t.id]}`);
        }
        // 逐个供奉
        let done = 0;
        for (const task of tasks) {
            for (const f of task.list) {
                let ret = null;
                for (let retry = 0; retry < 3; retry++) {
                    ret = await bizUtils.actpost(0, `${P}-供奉好友${f.uin}的${IMMORTAL_NAMES[task.id]}`, '{!nc}cgi_farm_sx_dedicate', { ownerId: f.uId });
                    if (!ret || ret.ecode != -10000)
                        break;
                    slog(st, `${P}供奉频繁，60秒后重试`);
                    await delay(60);
                }
                if (ret && ret.ecode == 0) {
                    done += 1;
                    slog(st, `${P}供奉好友${f.uin}的${IMMORTAL_NAMES[task.id]}成功${ret.type == 6 && ret.num ? `，金币x${ret.num}` : ''}`);
                }
                else if (ret && (ret.ecode == -11 || ret.ecode == -10002)) {
                    // 已供奉过/小仙不在家等业务失败，静默跳过
                }
                else if (ret) {
                    slog(st, `${P}供奉好友${f.uin}失败[${ret.direction || 'ecode=' + ret.ecode}]`);
                }
            }
        }
        if (done > 0)
            slog(st, `${P}本轮供奉完成x${done}`);
        return done;
    }
    function todayStr() {
        const d = new Date(timestamp() * 1000);
        return `${d.getFullYear()}-${d.getMonth() + 1}-${d.getDate()}`;
    }
    async function addFriendsByGuardian(st, options) {
        const recommend = await bizUtils.actpost(0, `${P}-好友推荐列表`, '{!nc}cgi_farm_friend', { act: 's', id: 6 });
        const list = Array.isArray(recommend && recommend.list) ? recommend.list : [];
        if (list.length == 0) {
            slog(st, `${P}好友推荐列表为空`);
            return 0;
        }
        const infos = await bizUtils.actpost(0, `${P}-推荐好友信息`, '{!nc}cgi_farm_getFriendList', { uinlist: list.join(',') });
        if (!Array.isArray(infos) || infos.length == 0) {
            slog(st, `${P}获取推荐好友信息失败`, true);
            return 0;
        }
        // 当日已申请过的 uin 不重复发
        let sent = [];
        try {
            sent = JSON.parse(cache.get('xiaoxian_addfris_sent') || '[]');
        }
        catch { }
        let added = 0;
        for (const info of infos) {
            if (info.uin == player.uin)
                continue;
            if (sent.includes(Number(info.uin)))
                continue;
            const guardian = await bizUtils.actpost(0, `${P}-查看陌生人${info.uin}小仙`, '{!nc}cgi_farm_sx_dedicate_list', { ownerId: info.uId, f: 2 });
            if (!guardian || guardian.ecode != 0 || guardian.id == 0 || !(guardian.validTime > timestamp()))
                continue;
            const gid = GUARDIAN_ID_MAP[guardian.id] || guardian.id;
            const want = options.some((opt) => Number(opt) === 5 || gid === Number(opt));
            if (!want)
                continue;
            const name = IMMORTAL_NAMES[gid] || `类型${gid}`;
            const ret = await bizUtils.actpost(0, `${P}-向${info.uin}发送好友申请[${name}]`, '{!nc}cgi_farm_friend', { act: 'invit', fuin: info.uin });
            if (ret && ret.ecode == 0) {
                added += 1;
                slog(st, `${P}已向${info.uin}（持有${name}）发送好友申请`);
            }
            else {
                slog(st, `${P}向${info.uin}发送好友申请失败[${(ret && ret.direction) || '未知错误'}]`, true);
            }
            sent.push(Number(info.uin));
            await delay(2);
        }
        cache.set('xiaoxian_addfris_sent', JSON.stringify(sent), getNextDayMS() - 10 * 1000);
        if (added > 0)
            slog(st, `${P}本轮加好友x${added}`);
        return added;
    }
    let P = "小仙";
    let GUARDIAN_ID_MAP = {
        "92001": 1,
        "92002": 2,
        "92003": 3,
        "92004": 4
    };
    let IMMORTAL_NAMES = {
        "1": "小仙女",
        "2": "土地公",
        "3": "财神爷",
        "4": "仙皇"
    };
    return { runXiaoxianAuto };
}
