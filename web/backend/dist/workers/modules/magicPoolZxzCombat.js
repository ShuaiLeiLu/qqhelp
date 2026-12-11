import { experienceInteger as integer } from '../experience.js';
export const XIANZHEN = 'cgi_farm_family_xianzhen';
const DEFAULT_TARGETS = [2, 3, 1];
const FALLBACK_TARGETS = [2, 3, 1, 4];
const CROPS = [
    { id: 4, hp: 50, name: '普通体力果' }, { id: 5, hp: 100, name: '中级体力果' },
    { id: 6, hp: 500, name: '高级体力果' }, { id: 8, hp: 1200, name: '特级体力果' },
];
const NAMES = ['绝仙剑', '戮仙剑', '陷仙剑', '诛仙剑'];
export function zxzRecord(value) {
    return value && typeof value === 'object' && !Array.isArray(value) ? value : {};
}
function teamState(value) {
    const row = zxzRecord(value);
    const life = integer(row.life);
    const outer = integer(row.battleTimesLimit);
    const revived = integer(row.reviveTimes);
    const total = integer(row.totalLife);
    if (life === undefined || outer === undefined || revived === undefined || life < 0 || outer < 0 || revived < 0)
        return;
    return { life, outer, revived, total };
}
function formationState(value) {
    const row = zxzRecord(value);
    const level = integer(row.lv);
    const ts = integer(row.battleTs);
    if (!level || level < 0 || !Array.isArray(row.physical) || row.physical.length < 4)
        return;
    const lives = row.physical.slice(0, 4).map(sword => integer(zxzRecord(sword).life));
    if (lives.some(life => life === undefined || life < 0))
        return;
    return { level, ts, lives: lives };
}
function targetRules(text) {
    return (text ?? '').split(/[;；\n]/).flatMap(line => {
        const [range, teams, order] = line.split('|').map(item => item.trim());
        const bounds = /^(\d+)(?:-(\d+))?$/.exec(range ?? '');
        const indexes = /^[1-3](?:,[1-3])*$/.test(teams ?? '') ? teams.split(',').map(Number) : [];
        const targets = /^[1-4](?:,[1-4])*$/.test(order ?? '') ? order.split(',').map(Number) : [];
        if (!bounds || !indexes.length || !targets.length)
            return [];
        return [{ min: Number(bounds[1]), max: Number(bounds[2] ?? bounds[1]), teams: indexes, targets: [...new Set(targets)] }];
    });
}
export async function runZxzCombat(ctx) {
    const { farm, request, now } = ctx;
    let formation;
    let teams = [];
    let reviveMax;
    let ratio = 0;
    let crops = CROPS.map(crop => ({ ...crop, amount: 0 }));
    const begin = (info, pool) => {
        const user = zxzRecord(info.userData);
        formation = formationState(info.xianzhen);
        teams = Array.from({ length: ctx.teamCount }, (_, index) => teamState(user[`teamData_${index + 1}`]));
        reviveMax = integer(user.maxReviveTimes);
        ratio = Number(info.addCropRatio);
        if (!Number.isFinite(ratio) || ratio <= 0)
            ratio = 0;
        const inventory = new Map(Array.isArray(pool.crop) ? pool.crop.map(item => [integer(item?.crop_id), integer(item?.crop_num)]) : []);
        crops = CROPS.map(crop => ({ ...crop, amount: inventory.get(crop.id) ?? 0 }));
    };
    begin(ctx.info, ctx.pool);
    if (farm.mpZxzAutoAttack === false)
        return { summary: '诛仙阵自动攻击已关闭' };
    if (!formation || !teams.some(Boolean))
        return { summary: '诛仙阵阵法或队伍状态尚未读到' };
    const heal = farm.mpZxzHealMode === '1' || farm.mpZxzHealMode === '2' ? farm.mpZxzHealMode : '3';
    const minLife = Math.max(0, integer(farm.mpZxzMinLife) ?? 0) * 10_000;
    const waitHour = Math.min(23, Math.max(0, integer(farm.mpZxzWaitHour) ?? 22));
    const rules = targetRules(farm.mpZxzAttackRules);
    const working = () => ctx.active() && now() < ctx.until;
    const exhausted = () => teams.every(team => team?.life === 0 &&
        (heal === '1' || (reviveMax !== undefined && team.revived === reviveMax)));
    const dailyEnd = () => {
        const stamp = now();
        const localDay = Math.floor((stamp + 28_800) / 86_400) * 86_400 - 28_800;
        return localDay + (stamp < localDay + 6 * 3600 ? 0 : 86_400) + 6 * 3600 + 60;
    };
    if (exhausted())
        return { wake: dailyEnd(), summary: '诛仙阵今日挑战已结束', restore: true };
    if (formation.lives.every(life => life === 0)) {
        return { wake: Math.max(now() + 1, (formation.ts ?? now()) + 600), summary: '诛仙阵等待下一轮阵法' };
    }
    const restoreLife = async () => {
        if (heal === '1')
            return false;
        const noble = (await request('query', { act: 2302001 }))?.data;
        const level = integer(noble?.lv);
        if (level !== undefined)
            ratio += level > 7 ? 0.1 : level > 5 ? 0.05 : 0;
        let restored = false;
        for (const index of teams.keys()) {
            if (!working())
                break;
            let team = teams[index];
            if (!team || team.life !== 0 || !reviveMax || team.revived >= reviveMax || (team.outer === 0 && formation?.lives[3] === 0))
                continue;
            if (ctx.outfits && heal === '3' && farm.mpZxzUndressForHeal && crops.some(crop => crop.amount > 0)) {
                const changed = await ctx.outfits.undress(index);
                if (!changed) {
                    ctx.onUnconfirmed();
                    break;
                }
                if (changed === 'changed') {
                    const updated = await ctx.refresh();
                    if (!updated) {
                        ctx.onUnconfirmed();
                        break;
                    }
                    begin(updated.info, updated.pool);
                    team = teams[index];
                    if (!working() || !team || team.life !== 0 || !reviveMax || team.revived >= reviveMax
                        || (team.outer === 0 && formation?.lives[3] === 0))
                        continue;
                }
            }
            const available = crops.filter(crop => crop.amount > 0);
            if (!available.length)
                continue;
            let fruit = available[0];
            let amount = 1;
            if (heal === '3') {
                const total = team.total;
                if (!total || ratio <= 0)
                    continue;
                const sufficient = [...available].reverse().map(crop => ({
                    crop, amount: Math.floor(total / (crop.hp * ratio * 2)),
                })).find(item => item.amount > 0 && item.amount <= item.crop.amount);
                if (sufficient) {
                    fruit = sufficient.crop;
                    amount = sufficient.amount;
                }
                else {
                    fruit = available.reduce((left, right) => right.hp * right.amount > left.hp * left.amount ? right : left);
                    amount = fruit.amount;
                }
            }
            const teamindex = index + 1;
            const reply = (await request(XIANZHEN, { act: 'revive', teamindex, cropid: fruit.id, num: amount }, `诛仙阵第 ${teamindex} 队使用${fruit.name}×${amount}`))?.data;
            if (!reply)
                continue;
            const confirmed = teamState(reply[`teamData_${teamindex}`]);
            if (!confirmed || (confirmed.life === team.life && confirmed.revived === team.revived)) {
                ctx.onUnconfirmed();
                return false;
            }
            teams[index] = confirmed;
            fruit.amount -= amount;
            restored = true;
        }
        return restored;
    };
    let yanlingTeam = 0;
    const switchYanling = async (index) => {
        const list = (await request('magicquery', { act: 2010118 }))?.data?.yanlingList;
        if (!Array.isArray(list))
            return;
        const best = list.map(zxzRecord).filter(row => integer(row.YanlingId) && Array.isArray(row.ShowId))
            .sort((a, b) => (integer(b.YanlingStar) ?? 0) - (integer(a.YanlingStar) ?? 0) ||
            (integer(b.YanlingLevel) ?? 0) - (integer(a.YanlingLevel) ?? 0))[0];
        const content = integer(best?.YanlingId);
        const showid = 70 + index;
        if (content && !best.ShowId.map(integer).includes(showid) && working()) {
            const result = await request('magicexchange', { act: 2010120, content, showid }, `配置诛仙阵第 ${index} 队言灵`);
            if (result?.data)
                yanlingTeam = index;
        }
    };
    const stateKey = () => JSON.stringify([formation?.level, formation?.lives, teams]);
    const seen = new Set([stateKey()]);
    const trackProgress = () => {
        const key = stateKey();
        if (seen.has(key)) {
            ctx.onUnconfirmed();
            return false;
        }
        seen.add(key);
        return true;
    };
    const battle = async (index, target, ignoreMin = false) => {
        if (!working() || !formation)
            return false;
        if (ctx.outfits) {
            const changed = await ctx.outfits.battle(index);
            if (!changed) {
                ctx.onUnconfirmed();
                return false;
            }
            if (changed === 'changed') {
                const updated = await ctx.refresh();
                if (!updated) {
                    ctx.onUnconfirmed();
                    return false;
                }
                begin(updated.info, updated.pool);
                if (!working() || !formation || !(target === 4 ? canCenter(index) : canOuter(index, target, ignoreMin)))
                    return false;
            }
        }
        if (yanlingTeam !== index + 1)
            await switchYanling(index + 1);
        if (!working())
            return false;
        const reply = (await request(XIANZHEN, { act: 'battle', lv: formation.level, zhenfaindex: target, teamindex: index + 1 }, `诛仙阵第 ${index + 1} 队挑战${NAMES[target - 1]}`))?.data;
        if (!reply)
            return false;
        const nextFormation = formationState(reply.xianzhenData);
        const team = teamState(reply[`teamData_${index + 1}`]);
        if (!nextFormation || !team) {
            ctx.onUnconfirmed();
            return false;
        }
        formation = nextFormation;
        teams[index] = team;
        return trackProgress();
    };
    const canCenter = (index) => {
        const team = teams[index];
        return Boolean(team && team.life > 0 && formation?.lives[3] && formation.lives.slice(0, 3).some(life => life === 0)
            && !(farm.mpZxzNoAttackTeam1 && index === 0 && team.revived === reviveMax));
    };
    const canOuter = (index, target, ignoreMin) => {
        const team = teams[index];
        return Boolean(team && team.life > 0 && team.outer > 0 && (ignoreMin || team.life >= minLife) && formation?.lives[target - 1]);
    };
    fight: while (working() && formation) {
        if (await restoreLife()) {
            if (!working())
                break;
            const updated = await ctx.refresh();
            if (!updated) {
                ctx.onUnconfirmed();
                break;
            }
            begin(updated.info, updated.pool);
            if (!formation || !trackProgress())
                break;
            continue;
        }
        for (const [index, team] of teams.entries()) {
            if (team && canCenter(index) && (team.outer === 0 || team.life < minLife) && await battle(index, 4))
                continue fight;
        }
        const tryOrders = async (fallback) => {
            for (const index of teams.keys()) {
                const rule = rules.find(item => formation && item.min <= formation.level && formation.level <= item.max && item.teams.includes(index + 1));
                const order = fallback ? FALLBACK_TARGETS : (rule?.targets ?? (farm.mpZxzDefaultOrder ? DEFAULT_TARGETS : []));
                for (const target of order) {
                    if (!working())
                        return false;
                    if ((target === 4 ? canCenter(index) : canOuter(index, target, fallback)) && await battle(index, target, fallback))
                        return true;
                }
            }
            return false;
        };
        if (await tryOrders(false))
            continue;
        const hour = Math.floor((now() + 28_800) % 86_400 / 3600);
        if (farm.mpZxzWaitEnabled && hour >= waitHour && await tryOrders(true))
            continue;
        break;
    }
    return { summary: '诛仙阵战斗巡检完成' };
}
