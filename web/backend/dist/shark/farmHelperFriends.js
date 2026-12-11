import { farmFriendId } from '../workers/modules/farmFriends.js';
import { timeYardBlocked } from '../workers/modules/timeYard.js';
function row(value) {
    return value && typeof value === 'object' && !Array.isArray(value) ? value : {};
}
export async function runHelperFriends(cgi, qq, rule, delay = (ms) => new Promise((resolve) => setTimeout(resolve, ms))) {
    const modes = Array.isArray(rule.friend_farm_scan_modes) ? rule.friend_farm_scan_modes : [];
    if (!rule.friend_farm_enable || !modes.length)
        return { ok: true, actions: 0, summary: '跳过好友扫描' };
    let scanned = 0, handled = 0, exp = 0;
    const counts = { spraying: 0, clearWeed: 0, water: 0 };
    const labels = { spraying: '除虫', clearWeed: '除草', water: '浇水' };
    const failures = new Map();
    const actions = () => counts.spraying + counts.clearWeed + counts.water;
    let stopped;
    // src/request.jsc actpost: silence affects the action name, not pacing.
    async function request(path, params, seconds) {
        for (let attempt = 0; attempt < 4; attempt++) {
            const reply = await cgi.callShark('nc', path, params);
            if (timeYardBlocked(reply)) {
                stopped = reply;
                throw new Error(reply.message);
            }
            const data = row(reply.data);
            const transient = /频繁|繁忙|异常|超时/.test(String(data.direction ?? '').replace(/<[^>]*>/g, '')) ||
                /^(50\d|0)$/.test(String(data.__status__ ?? (path === 'cgi_farm_opt' ? undefined : reply.httpStatus)));
            if (!transient) {
                if (!attempt)
                    await delay(seconds * 1000);
                return reply.data;
            }
            await delay((seconds + attempt * 5) * 1000);
        }
        return {};
    }
    try {
        const roster = await request('cgi_farm_getFriendList', { mod: 'friend' }, 2);
        const friends = new Map();
        const rosterUins = [], rosterUids = [];
        for (const item of Array.isArray(roster) ? roster : []) {
            const uin = farmFriendId(row(item).uin), uid = farmFriendId(row(item).uId);
            if (uin && uid) {
                friends.set(uin, uid);
                rosterUins.push(uin);
                rosterUids.push(uid);
            }
        }
        const status = friends.size ? row(row(await request('cgi_farm_getstatus_filter', {
            cmd: 3,
            friend_uids: rosterUids.join(','),
            friend_uins: rosterUins.join(','),
        }, 2)).status) : {};
        const operableUins = modes.includes('operable') && !Object.hasOwn(status, '')
            ? Object.keys(status)
                .map(uin => farmFriendId(uin) ?? farmFriendId(Number(uin)))
                .filter((uin) => uin !== undefined)
            : [];
        const selected = new Set([
            ...(modes.includes('priority')
                ? (String(rule.friend_farm_friends ?? '').match(/\d+/g) ?? []).map(id => id.replace(/^0+(?=\d)/, ''))
                : []),
            ...operableUins,
            ...(modes.includes('all') ? friends.keys() : []),
        ]);
        const ownUin = farmFriendId(qq) ?? farmFriendId(Number(qq)) ?? qq;
        const farms = [];
        for (const uin of selected) {
            const uid = friends.get(uin);
            if (uin === ownUin || !uid)
                continue;
            const home = row(await request('cgi_farm_index', { act: 'run', mod: 'user', ownerId: uid }, 2));
            const returnedOwner = row(home.user).uId;
            if (returnedOwner !== undefined && String(returnedOwner) !== uid)
                continue;
            if (Array.isArray(home.farmlandStatus))
                farms.push({ uid, lands: home.farmlandStatus });
        }
        for (const { uid, lands } of farms) {
            scanned++;
            for (const [i, item] of lands.entries()) {
                const land = row(item), place = Number(land.landid ?? i);
                // The original still checks maintenance flags when the crop ID is omitted.
                if (Number(land.a) <= 0 || !Number.isSafeInteger(place) || place < 0)
                    continue;
                const before = actions();
                const jobs = {
                    spraying: Number(land.g),
                    clearWeed: Number(land.f),
                    water: Number(land.h == 0),
                };
                for (const act of ['spraying', 'clearWeed', 'water']) {
                    if (!Number.isSafeInteger(jobs[act]))
                        continue;
                    for (let n = 0; n < jobs[act]; n++) {
                        const result = row(await request('cgi_farm_opt', { mod: 'farmlandstatus', act, place, ownerId: uid, v_client: 1 }, 1));
                        if (Number(result.code) !== 1 && !Object.hasOwn(result, 'exp')) {
                            const reason = String(result.direction || labels[act] + '失败');
                            failures.set(reason, (failures.get(reason) ?? 0) + 1);
                            break;
                        }
                        counts[act]++;
                        exp += Number(result.exp) || 0;
                    }
                }
                if (actions() > before)
                    handled++;
            }
        }
    }
    catch (error) {
        if (!stopped)
            throw error;
        return { ok: false, actions: actions(), authExpired: stopped.authExpired, summary: stopped.message };
    }
    const reasons = [...failures].map(([name, count]) => name + 'x' + count);
    return {
        ok: true,
        actions: actions(),
        summary: `[好友农场] 本轮扫描汇总：好友${scanned}人，处理土地${handled}块，除虫${counts.spraying}次，除草${counts.clearWeed}次，浇水${counts.water}次，增加经验${exp}点` +
            (reasons.length ? '；失败原因：' + reasons.join(', ') : ''),
    };
}
