import { isRetryableError } from '../../qq/cgi.js';
import { experienceDay, experienceInteger as integer, experienceReply } from '../experience.js';
import { runZxzCombat, XIANZHEN, zxzRecord as record } from './magicPoolZxzCombat.js';
import { withMagicEquipment } from './magicPoolGemVault.js';
import { createZxzOutfits } from './magicPoolZxzOutfits.js';
const DAY = 86_400;
const CHINA = 28_800;
export const EMPTY_ZXZ_STATE = { owner: '', closedUntil: 0, rewardSeason: '', rewardUntil: 0 };
function nextOpening(direction) {
    const date = typeof direction === 'string' ? /(\d{4})年(\d{1,2})月(\d{1,2})日/.exec(direction) : null;
    if (!date)
        return;
    const [, y, m, d] = date;
    const expected = `${y}-${m.padStart(2, '0')}-${d.padStart(2, '0')}`;
    const stamp = Date.parse(`${expected}T08:01:00+08:00`) / 1000;
    if (Number.isFinite(stamp) && experienceDay(stamp) === expected)
        return stamp;
}
export function runMagicZxz(ctx, manual = false, restoreOnly = false, outfitAction) {
    const snapshot = ctx.magicZxzOutfit?.load();
    const journal = snapshot?.owner === `${ctx.qq}/${ctx.uId}` && snapshot.rows.length ? snapshot : undefined;
    return ctx.farm.mpZxzOutfitEnable || journal || restoreOnly || outfitAction
        ? withMagicEquipment(ctx.cgi, () => runZxzRound(ctx, manual, restoreOnly, ctx.magicZxzOutfit?.load(), outfitAction))
        : runZxzRound(ctx, manual, false);
}
async function runZxzRound(ctx, manual, restoreOnly, outfitState, outfitAction) {
    const now = ctx.farmNowSeconds ?? (() => Math.floor(Date.now() / 1000));
    const interval = Math.min(999999, Math.max(2, integer(ctx.farm.mpZxzSeconds) ?? 60));
    const notes = [];
    let actions = 0;
    let authExpired = false;
    let stopped = false;
    let unresolved = false;
    let outfitComplete = !outfitAction;
    const active = () => !stopped && (ctx.magicRewardsActive?.() ?? true);
    const dailyWake = () => {
        const stamp = now();
        const morning = Math.floor((stamp + CHINA) / DAY) * DAY - CHINA + 6 * 3600 + 60;
        return stamp < morning ? morning : morning + DAY;
    };
    const finish = (nextAt = Math.min(now() + interval, dailyWake()), summary = '诛仙阵巡检完成') => ({
        nextAt, actions, authExpired, unresolved: unresolved || !outfitComplete,
        summary: [...notes, ...(unresolved ? ['操作结果待回读'] : [])].join(' / ') || summary,
    });
    if (!ctx.qq || !ctx.uId || (!manual && !ctx.farm.mpZxzEnable) || !active())
        return finish();
    const owner = `${ctx.qq}/${ctx.uId}`;
    const saved = ctx.magicZxzState?.load();
    let state = saved?.owner === owner ? saved : { ...EMPTY_ZXZ_STATE, owner };
    const save = (patch) => {
        state = { ...state, ...patch };
        ctx.magicZxzState?.save(state);
    };
    const request = async (path, fields = {}, label) => {
        if (!active())
            return;
        const reply = await ctx.cgi.callShark('nc', path, { ...fields, uinY: ctx.qq, uIdx: ctx.uId, version: 1 });
        authExpired ||= Boolean(reply.authExpired);
        stopped ||= authExpired || Boolean(reply.banUntil || reply.freqCooldownUntil);
        if (!active())
            return;
        const raw = record(reply.data);
        const code = integer(raw.ecode);
        const data = code === 0 ? experienceReply(reply) : undefined;
        if (label) {
            if (data) {
                actions++;
                notes.push(label);
                ctx.log('farm', label);
            }
            else if (code === undefined || code === 0 || isRetryableError(reply.data)) {
                unresolved = stopped = true;
            }
        }
        return { code, data, raw };
    };
    const pending = outfitState?.owner === owner && outfitState.rows.length ? outfitState : undefined;
    const outfits = (until) => ctx.magicZxzOutfit && createZxzOutfits({
        farm: ctx.farm, owner, until, loadout: ctx.magicZxzEquipment?.load(), journal: ctx.magicZxzOutfit, request, active,
    });
    const restoreOriginal = async () => {
        if (!pending)
            return finish(undefined, '没有需要恢复的诛仙阵换装');
        if (await outfits(pending.until)?.restore())
            return finish(undefined, '诛仙阵原装已恢复');
        unresolved = true;
        return finish(undefined, '诛仙阵原装仍待恢复');
    };
    if (restoreOnly || (pending && (pending.recover || pending.until <= now() || !ctx.farm.mpZxzOutfitEnable
        || pending.onlyEquip !== ctx.farm.mpZxzOnlyEquip || ctx.farm.mpZxzAutoAttack === false))) {
        return restoreOriginal();
    }
    if (state.closedUntil > now())
        return finish(state.closedUntil, '诛仙阵等待下次开放');
    if (!manual && state.rewardUntil > now())
        return finish(Infinity, '本期诛仙阵奖励已处理');
    const family = (await request('cgi_farm_family?act=index'))?.data;
    if (!family)
        return finish(now() + 10, '诛仙阵家族科技尚未读到');
    const heroLevel = integer(family.l_53791);
    const teamLevel = integer(family.l_53790);
    const home = await request(XIANZHEN, { act: 'index' });
    if (home?.code === -10) {
        const next = nextOpening(home.raw.direction);
        if (next !== undefined && next > now()) {
            save({ closedUntil: next });
            return finish(next, '诛仙阵等待下次开放');
        }
        return finish(now() + 60, '诛仙阵休战');
    }
    const info = home?.data;
    if (!info)
        return finish(undefined, '诛仙阵尚未开放');
    if (typeof info.direction === 'string' && info.direction.includes('活动时间未到'))
        return finish(Infinity, '诛仙阵尚未开放');
    const start = integer(info.startTime);
    const end = integer(info.endTime);
    if (!start || !end || start >= end)
        return finish(undefined, '诛仙阵活动时段尚未读到');
    const rewardAt = Math.floor((start + 7 * DAY + CHINA) / DAY) * DAY - CHINA + 4 * 3600;
    const user = record(info.userData);
    const until = Math.min(end, rewardAt);
    if (pending && (pending.until !== until || integer(user.isTeamLocked) === 0))
        return restoreOriginal();
    const stamp = now();
    if (stamp < start || stamp >= end)
        return finish(undefined, '诛仙阵当前不在活动时段');
    const pool = (await request('magicquery', { act: 2010058 }))?.data;
    if (!pool || !Array.isArray(pool.hero))
        return finish(undefined, '诛仙阵守卫名单尚未读到');
    const gear = (await request('magicquery', { act: 2010039 }))?.data;
    if (!active())
        return finish();
    if (outfitAction) {
        const dress = outfits(until);
        if (!dress || teamLevel === undefined || teamLevel < 0 || teamLevel > 2 || outfitAction.team > teamLevel + 1
            || !await dress.prepare(user, pool, gear, teamLevel + 1) || !await dress.start(pool, gear)) {
            unresolved = true;
            return finish(undefined, '诛仙阵换装配置不完整或当前队伍不可用');
        }
        const index = outfitAction.team - 1;
        const changed = await (outfitAction.operation === 'dress' ? dress.battle(index) : dress.undress(index));
        outfitComplete = Boolean(changed);
        return finish(undefined, changed ? '诛仙阵队伍装备已确认' : '诛仙阵队伍装备待回读');
    }
    if (now() >= rewardAt) {
        if (!ctx.farm.mpZxzAutoReward)
            return finish(Infinity, '诛仙阵自动领奖已关闭');
        const season = `${start}/${end}`;
        const giftTs = integer(user.giftTs);
        if (state.rewardSeason === season || (giftTs !== undefined && giftTs > 0)) {
            if (state.rewardSeason !== season)
                save({ rewardSeason: season, rewardUntil: end });
            return finish(Infinity, '本期诛仙阵奖励已处理');
        }
        if (giftTs !== 0)
            return finish(undefined, '诛仙阵领奖资格尚未读到');
        if (now() >= end)
            return finish(undefined, '本期诛仙阵领奖已结束');
        const gift = await request(`${XIANZHEN}?act=getgift`, {}, '领取诛仙阵封神奖励');
        if (gift?.data || gift?.code === -105) {
            save({ rewardSeason: season, rewardUntil: end });
            return finish(Infinity, '本期诛仙阵奖励已处理');
        }
        return finish(unresolved || authExpired || stopped ? undefined : Infinity);
    }
    const joined = integer(info.isJoined);
    if (joined !== 0 && joined !== 1)
        return finish(undefined, '诛仙阵报名状态尚未读到');
    if (joined === 0) {
        const sign = await request(`${XIANZHEN}?act=open`, {}, '报名诛仙阵');
        if (!sign?.data)
            return finish(now() + (unresolved ? interval : 1), '诛仙阵报名待确认');
    }
    if (!info.userData || heroLevel === undefined || heroLevel < 0 || teamLevel === undefined || teamLevel < 0 || teamLevel > 2) {
        return finish(now() + 1, '诛仙阵队伍人数或家族科技尚未读到');
    }
    if (integer(user.isTeamLocked) === 1) {
        const dress = ctx.farm.mpZxzOutfitEnable ? outfits(until) : undefined;
        const ready = dress && await dress.prepare(user, pool, gear, teamLevel + 1) && await dress.start(pool, gear);
        const combat = await runZxzCombat({
            farm: ctx.farm, info, pool, teamCount: teamLevel + 1, now, until, request, active,
            outfits: ready ? dress : undefined,
            onUnconfirmed: () => { if (active())
                unresolved = stopped = true; },
            refresh: async () => {
                const latest = (await request(XIANZHEN, { act: 'index' }))?.data;
                if (!latest || integer(latest.startTime) !== start || integer(latest.endTime) !== end
                    || integer(record(latest.userData).isTeamLocked) !== 1)
                    return;
                const roster = (await request('magicquery', { act: 2010058 }))?.data;
                if (!roster || !Array.isArray(roster.hero))
                    return;
                await request('magicquery', { act: 2010039 });
                if (active())
                    return { info: latest, pool: roster };
            },
        });
        if ((!active() || unresolved) && ready)
            dress.interrupt();
        if (combat.restore && active() && (ready || pending) && !await dress?.restore()) {
            unresolved = true;
            return finish(undefined, '诛仙阵原装仍待恢复');
        }
        return finish(combat.wake, combat.summary);
    }
    const heroCount = heroLevel + 7;
    const teams = Array.from({ length: teamLevel + 1 }, (_, index) => user[`teamData_${index + 1}`]);
    const heroList = (team) => record(team).heroList;
    if (teams.every(team => {
        const list = heroList(team);
        return Array.isArray(list) && list.length === heroCount;
    })) {
        await request(XIANZHEN, { act: 'lockteam' }, '锁定诛仙阵队伍');
        return finish(active() ? Infinity : undefined);
    }
    const groups = ctx.magicPoolRewards?.heroAttribution;
    const roster = pool.hero.flatMap(item => {
        const index = integer(item?.heroIndex);
        if (!index || index <= 0)
            return [];
        const id = integer(item?.heroId);
        const power = ((integer(item?.attack) ?? 0) + (integer(item?.defend) ?? 0)) * 4 + (integer(item?.physical) ?? 0);
        return [{ index, group: id === undefined ? 0 : groups?.[id] ?? 0, power }];
    }).sort((a, b) => b.power - a.power);
    const custom = ctx.farm.mpZxzTeamMode === '2';
    if (!custom && !Array.isArray(pool.zzshow))
        return finish(undefined, '诛仙阵尚未读到家园队伍');
    const homeGuards = new Set(Array.isArray(pool.zzshow) ? pool.zzshow.map(integer) : []);
    const available = roster.filter(hero => !homeGuards.has(hero.index));
    const configured = [ctx.farm.mpZxzTeam1, ctx.farm.mpZxzTeam2, ctx.farm.mpZxzTeam3];
    for (const [index, team] of teams.entries()) {
        if (team) {
            const list = heroList(team);
            if (!Array.isArray(list) || list.length !== heroCount)
                return finish(now() + 1, `诛仙阵第 ${index + 1} 队人数不足`);
            continue;
        }
        const teamindex = index + 1;
        const submitted = custom
            ? (configured[index] ?? '').replace(/^,|,$/g, '')
            : available.slice(index * heroCount, teamindex * heroCount).map(hero => hero.index).join(',');
        const ids = submitted.split(',');
        if (!/^[0-9,]+$/.test(submitted) || ids.length > heroCount)
            return finish(now() + 1, `诛仙阵第 ${teamindex} 队守卫列表无效`);
        if (now() >= rewardAt)
            return finish(rewardAt);
        const reply = await request(XIANZHEN, { act: 'setteam', teamindex, herolist: submitted }, `诛仙阵第 ${teamindex} 队上阵`);
        if (!active())
            return finish();
        if (!reply?.data)
            continue;
        const chosen = new Set(ids.map(integer));
        const powers = {};
        for (const hero of roster) {
            if (chosen.has(hero.index))
                powers[hero.group] = (powers[hero.group] ?? 0) + hero.power;
        }
        const od = Object.entries(powers).sort((a, b) => b[1] - a[1]).slice(0, 3).map(([group]) => group);
        while (od.length < 3)
            od.push('0');
        if (od.some(group => group !== '0')) {
            await request('magicexchange', { act: 2010097, showtype: 7, teamindex, ods: od.join(',') }, `配置诛仙阵第 ${teamindex} 队真言`);
            if (!active())
                return finish();
        }
    }
    // Original removes the active scanner and its daily wake after team setup.
    return finish(Infinity);
}
