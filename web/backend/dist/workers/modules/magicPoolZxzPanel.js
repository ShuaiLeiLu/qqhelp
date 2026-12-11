import { experienceInteger as integer, experienceReply } from '../experience.js';
import { XIANZHEN, zxzRecord as record } from './magicPoolZxzCombat.js';
import { printZxzTeamOutfit } from './magicPoolZxzOutfits.js';
const HISTORY = ['序号', '昵称', '攻击阵法', '阵法等级', '造成伤害', '获得积分', '是否破阵', '攻击时间'];
const COLUMNS = {
    teams: ['队伍', '当前血量', '血量百分比', '补血次数', '外围剩余次数'],
    personal: HISTORY,
    members: HISTORY,
    'family-ranking': ['排名', '昵称', 'QQ', '分数'],
    'player-ranking': ['排名', '昵称', 'QQ', '积分'],
    families: ['排名', '等级', '家族名称', '积分'],
};
export function isZxzPanelView(value) {
    return typeof value === 'string' && Object.hasOwn(COLUMNS, value);
}
const SWORDS = ['绝仙剑', '戮仙剑', '陷仙剑', '诛仙剑'];
// zxzHandle 的 jfdata，按阵法等级及四剑顺序换算战报积分。
const DAMAGE_PER_POINT = [
    [192166, 288250, 144000, 24000], [100555, 150083, 78000, 18000], [60476, 90035, 47714, 12476],
    [41923, 62326, 33384, 9282], [37539, 55726, 30190, 8920], [33279, 49362, 26903, 8193],
    [32480, 48145, 26372, 8232], [30906, 45793, 25157, 7964], [29132, 43154, 23753, 7589],
    [28727, 42530, 23450, 7553], [26576, 38779, 21417, 11990], [25409, 37072, 20490, 11511],
    [24260, 35393, 19573, 11025], [23159, 33785, 18693, 10551], [22630, 33011, 18273, 10336],
    [22040, 32149, 17802, 10087], [21423, 31247, 17308, 9820], [20799, 30336, 16807, 9547],
    [20180, 29434, 16311, 9274], [19858, 28963, 16053, 9136], [19687, 27192, 15076, 12449],
    [19253, 26592, 14745, 12184], [18816, 25988, 14412, 11915], [18382, 25389, 14081, 11647],
    [18302, 25278, 14021, 11605], [18178, 25106, 13928, 11533], [18020, 24887, 13808, 11438],
    [17837, 24634, 13668, 11327], [17634, 24354, 13514, 11202], [17657, 24385, 13532, 11222],
    [19906, 21667, 12025, 17359], [19812, 21564, 11969, 17282], [19691, 21433, 11897, 17182],
    [19550, 21279, 11811, 17063], [19870, 21627, 12006, 17348], [20124, 21903, 12160, 17574],
    [20320, 22117, 12279, 17750], [20467, 22277, 12368, 17883], [20572, 22391, 12432, 17978],
    [21006, 22863, 12694, 18361], [23457, 25531, 14177, 20513], [23665, 25757, 14303, 20697],
    [23827, 25933, 14401, 20842], [23950, 26067, 14475, 20951], [24037, 26162, 14529, 21030],
    [24645, 26823, 14896, 21565], [25179, 27404, 15219, 22035], [25646, 27913, 15502, 22446],
    [26054, 28357, 15749, 22805], [27339, 29755, 16526, 23933],
];
const nicknameCache = new WeakMap();
const uinOf = (value) => {
    const text = typeof value === 'string' ? value : String(integer(value) ?? '');
    return /^[1-9]\d*$/.test(text) ? text : '';
};
const cell = (value) => String(value ?? '—');
const rowsOf = (value) => Array.isArray(value) ? value.map(record) : undefined;
const valueForSort = (value) => integer(value) ?? -Infinity;
function panelReader(ctx) {
    let authExpired = false;
    let stopped = false;
    const active = () => !stopped && (ctx.magicRewardsActive?.() ?? true);
    const owner = `${ctx.qq}/${ctx.uId}`;
    const previous = nicknameCache.get(ctx.cgi);
    const entry = previous?.owner === owner ? previous : { owner, names: new Map() };
    const read = async (path, fields) => {
        if (!active())
            return;
        const reply = await ctx.cgi.callShark('nc', path, { ...fields, uinY: ctx.qq, uIdx: ctx.uId, version: 1 });
        authExpired ||= Boolean(reply.authExpired);
        stopped ||= authExpired || Boolean(reply.banUntil || reply.freqCooldownUntil);
        if (!active())
            return;
        const data = experienceReply(reply);
        if (integer(data?.ecode) === 0)
            return data;
    };
    const names = async (ids) => {
        const todo = [...new Set(ids)].filter(id => id && !entry.names.has(id));
        for (let index = 0; index < todo.length && active(); index += 200) {
            const batch = todo.slice(index, index + 200);
            const data = await read('query', { act: 2010029, type: 1, hide: 0, uinlist: batch.join(',') });
            const requested = new Set(batch);
            for (const row of rowsOf(data?.name) ?? []) {
                const id = uinOf(row.uin);
                if (requested.has(id) && typeof row.nick === 'string')
                    entry.names.set(id, row.nick);
            }
        }
        if (active())
            nicknameCache.set(ctx.cgi, entry);
        return entry.names;
    };
    const members = async () => rowsOf((await read('cgi_farm_family', { act: 'manager', manager_type: 'look' }))?.member)
        ?.map(row => uinOf(row.uin)).filter(Boolean);
    return { read, names, members, active, authExpired: () => authExpired };
}
export async function readZxzTeamConfig(ctx, team, outfit, onlyEquip) {
    const reader = panelReader(ctx);
    const finish = (value, detail = '还没有可加载的守卫') => ({
        ok: Boolean(value), value, authExpired: reader.authExpired(),
        message: reader.authExpired() ? '账号授权已过期，请重新扫码授权' : value ? '已加载当前队伍' : detail,
    });
    const index = await reader.read(XIANZHEN, { act: 'index' });
    if (!index)
        return finish(undefined, '未能读取当前诛仙阵队伍');
    const roster = record(record(index.userData)[`teamData_${team}`]).heroList;
    if (!Array.isArray(roster) || !roster.length)
        return finish();
    const heroes = roster.map(integer).filter((id) => id !== undefined && id > 0);
    if (heroes.length !== roster.length)
        return finish();
    if (!outfit)
        return finish(heroes.join(','));
    const pool = await reader.read('magicquery', { act: 2010058 });
    const gear = pool && await reader.read('magicquery', { act: 2010039 });
    return finish(printZxzTeamOutfit(pool, gear, heroes, onlyEquip), '队伍的装备或灵宝不足，无法生成换装方案');
}
export async function readZxzPanel(ctx, view) {
    const reader = panelReader(ctx);
    const finish = (rows = [], message) => ({
        ok: !message && reader.active(), rows, columns: COLUMNS[view], authExpired: reader.authExpired(),
        message: reader.authExpired() ? '账号授权已过期，请重新扫码授权' : message,
    });
    if (!ctx.farm.mpZxzEnable)
        return finish([], '诛仙阵巡检未启用');
    const index = await reader.read(XIANZHEN, { act: 'index' });
    if (!index || String(index.direction ?? '').includes('活动时间未到'))
        return finish([], '诛仙阵尚未开放或状态未读到');
    if (view === 'teams') {
        const user = record(index.userData);
        return finish([1, 2, 3].flatMap(team => {
            const row = record(user[`teamData_${team}`]);
            const life = integer(row.life);
            const total = integer(row.totalLife);
            if (life === undefined)
                return [];
            return [{ team, cells: [cell(team), cell(life), total && total > 0 ? `${(life / total * 100).toFixed(2)}%` : '—',
                        `${cell(row.reviveTimes)}/${cell(user.maxReviveTimes)}`, cell(row.battleTimesLimit)] }];
        }));
    }
    if (view === 'personal' || view === 'members') {
        const ids = view === 'personal' ? [ctx.qq] : await reader.members();
        const names = await reader.names(ids ?? []);
        const logs = rowsOf((await reader.read(XIANZHEN, { act: 'getfamilybattlehistory' }))?.logs);
        if (!logs)
            return finish([], '挑战记录未读到');
        const matches = logs.filter(row => view === 'members' || uinOf(row.uin) === ctx.qq)
            .sort((a, b) => valueForSort(b.ts) - valueForSort(a.ts));
        return finish(matches.map((row, order) => {
            const uin = uinOf(row.uin);
            const level = integer(row.lv);
            const sword = integer(row.zhenfaIndex);
            const damage = integer(row.physical);
            const divisor = DAMAGE_PER_POINT[(level ?? 0) - 1]?.[(sword ?? 0) - 1];
            const date = new Date(((integer(row.ts) ?? NaN) + 28_800) * 1000);
            return { cells: [cell(order + 1), names.get(uin) || uin || '—', SWORDS[(sword ?? 0) - 1] ?? '—', cell(level), cell(damage),
                    divisor && damage !== undefined ? cell(Math.round(damage / divisor)) : '?',
                    ['未破阵', '已破阵'][integer(row.isVictory) ?? -1] ?? '—',
                    Number.isFinite(date.getTime()) ? date.toISOString().slice(0, 19).replace('T', ' ') : '—'] };
        }));
    }
    if (view === 'family-ranking') {
        const ids = await reader.members();
        if (!ids)
            return finish([], '家族成员名单未读到');
        const names = await reader.names(ids);
        const members = new Set(ids.filter(id => names.has(id)));
        const ranks = rowsOf((await reader.read(XIANZHEN, { act: 'getrank', type: 'userinfamily' }))?.familyUserRankList);
        if (!ranks)
            return finish([], '族内排行未读到');
        return finish(ranks.filter(row => members.has(uinOf(row.uin))).sort((a, b) => valueForSort(b.score) - valueForSort(a.score))
            .map((row, order) => {
            const uin = uinOf(row.uin);
            return { cells: [cell(order + 1), names.get(uin) ?? uin, uin, cell(row.score)] };
        }));
    }
    if (view === 'player-ranking') {
        const ranks = rowsOf((await reader.read(XIANZHEN, { act: 'getrank', type: 'user' }))?.userRankList);
        if (!ranks)
            return finish([], '个人榜未读到');
        const top = ranks.sort((a, b) => valueForSort(b.physical) - valueForSort(a.physical)).slice(0, 200);
        const names = await reader.names(top.map(row => uinOf(row.uin)));
        return finish(top.map((row, order) => {
            const uin = uinOf(row.uin);
            return { cells: [cell(order + 1), names.get(uin) || uin || '—', uin, cell(row.physical)] };
        }));
    }
    const ranks = rowsOf((await reader.read(XIANZHEN, { act: 'getrank', type: 'family' }))?.familyRankList);
    if (!ranks)
        return finish([], '家族榜未读到');
    return finish(ranks.sort((a, b) => valueForSort(b.score) - valueForSort(a.score)).slice(0, 200)
        .map((row, order) => {
        const physical = integer(row.physical);
        return { cells: [cell(order + 1), cell(row.lv), cell(row.name).slice(0, 10),
                physical === undefined ? '—' : `${Math.floor(physical / 1000) / 10}万`] };
    }));
}
