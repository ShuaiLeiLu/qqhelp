import { experienceInteger as integer } from '../experience.js';
const TOYS = [{ id: 400, toolid: 1, mood: 450 }, { id: 401, toolid: 2, mood: 400 }, { id: 402, toolid: 3, mood: 350 }];
const CONTESTS = [{ attr: 'performace', time: 'pkTime' }, { attr: 'sport', time: 'pkTime2' }, { attr: 'outlook', time: 'pkTime3' }];
function object(value) {
    return value && typeof value === 'object' && !Array.isArray(value) ? value : undefined;
}
function records(value) {
    return Array.isArray(value) ? value.map(object).filter((row) => row !== undefined) : [];
}
export function ranchSpriteSuccess(reply) {
    const body = object(reply.data);
    return reply.ok && (body?.ecode === 0 || body?.ecode === '0') ? body : undefined;
}
/** 0x6bc4e8 counts the bits in l_draw. Each claimed group covers one nine-star reward. */
export function ranchSpriteLeagueGiftIds(home) {
    const stars = integer(home.l_star) ?? 0;
    let drawn = 0;
    for (let mask = (integer(home.l_draw) ?? 0) >>> 0; mask; mask = (mask & (mask - 1)) >>> 0)
        drawn++;
    return [1, 2, 3, 4, 5].filter((id) => id > drawn && stars >= 9 * id);
}
/** 0x6b60e8 reads the type-37 virtual items for the garden. */
export function readRanchSpriteInventory(bag) {
    const stock = new Map();
    for (const row of records(ranchSpriteSuccess(bag)?.virtualtool)) {
        const id = integer(row.id);
        if (id !== undefined && id >= 395 && id <= 402 && integer(row.type) === 37)
            stock.set(id, Math.max(0, integer(row.num) ?? 0));
    }
    return stock;
}
/** 0x6b7587–0x6b75b7 gives the largest potion tier with sufficient stock priority. */
export function ranchSpritePotionTier(stock, quantity) {
    return [3, 2, 1].find((tier) => (stock.get(394 + tier) ?? 0) >= quantity);
}
function toyForMood(stock, mood) {
    let choice;
    for (const toy of TOYS) {
        if ((stock.get(toy.id) ?? 0) > 0 && (!choice || mood <= toy.mood))
            choice = toy;
    }
    return choice;
}
function traitBonus(sprite, rule) {
    let total = 0;
    for (const [list, id, value] of [[sprite.tcList, 'tcId', 'tcValue'], [sprite.skillList, 'skId', 'skValue']]) {
        for (const item of records(list)) {
            if ((integer(item[id]) ?? -1) % 100 === rule % 100)
                total += integer(item[value]) ?? 0;
        }
    }
    return total;
}
function roundScore(hundredths) {
    const value = hundredths / 100;
    const lower = Math.floor(value);
    return value - lower === 0.5 && lower % 2 === 0 ? lower : Math.round(value);
}
/** 0x6b70f8 and 0x6b684e select scoring rules and a six-position team for each contest. */
export function ranchSpriteContestTeams(sprites, dailyRule, disciplineFor) {
    const candidates = [[], [], []];
    if (!Array.isArray(dailyRule))
        return [undefined, undefined, undefined];
    for (const [index, stage] of dailyRule.entries()) {
        let ruleId = 0;
        let rate = 0;
        for (const row of records(object(stage)?.rule)) {
            const nextRate = integer(row.ruleRate) ?? 0;
            if (nextRate <= rate)
                continue;
            ruleId = integer(row.ruleId) ?? 0;
            rate = nextRate;
        }
        const discipline = disciplineFor(ruleId);
        if (discipline !== 1 && discipline !== 2 && discipline !== 3)
            continue;
        for (const sprite of sprites) {
            const id = integer(sprite.opt_id);
            if (!id || id <= 0)
                continue;
            const attr = integer(sprite[CONTESTS[discipline - 1].attr]) ?? 0;
            const score = roundScore((attr + traitBonus(sprite, ruleId)) * rate);
            const group = candidates[discipline - 1];
            const aheadOf = group.findIndex((candidate) => candidate.score === 0 || candidate.score < score);
            const position = aheadOf < 0 ? group.length : aheadOf;
            if (position < 6) {
                group.splice(position, 0, { id, score, stage: index + 1 });
                if (group.length > 6)
                    group.pop();
            }
        }
    }
    return candidates.map((slots) => {
        if (!slots.length)
            return undefined;
        const team = Array.from({ length: 6 }, (_, i) => slots[i]?.id ?? 0).join('|');
        return { team, stage: slots[0].stage };
    });
}
export class RanchSpriteGarden {
    contestLimitedAt;
    reset() {
        this.contestLimitedAt = undefined;
    }
    async run(ctx, home) {
        const hour = new Date((ctx.nowSec() + 8 * 3600) * 1000).getUTCHours();
        const sprites = records(home.spriteData);
        if (hour < 12 || !sprites.length)
            return true;
        const refresh = async () => {
            if (!ctx.check(await ctx.cgi.callMC('MCSpriteRank')))
                return false;
            return ctx.check(await ctx.refreshHome());
        };
        let stock;
        if (ctx.stock) {
            stock = new Map(ctx.stock);
        }
        else {
            const bag = await ctx.cgi.callMC('MCSpriteBag');
            if (!ctx.check(bag))
                return false;
            stock = readRanchSpriteInventory(bag);
        }
        let attempted = false;
        for (const sprite of sprites) {
            const id = integer(sprite.opt_id);
            const mood = integer(sprite.mood);
            if (!id || id <= 0 || mood === undefined || mood > 490)
                continue;
            const toy = toyForMood(stock, mood);
            if (!toy)
                break;
            const reply = await ctx.cgi.mcSpritePlay(id, toy.toolid);
            if (!ctx.check(reply))
                return false;
            attempted = true;
            const code = integer(object(reply.data)?.ecode);
            if (code === undefined || code === -103)
                return refresh();
            const result = ranchSpriteSuccess(reply);
            if (result) {
                stock.set(toy.id, (stock.get(toy.id) ?? 0) - 1);
                const name = String(sprite.name ?? `精灵#${integer(sprite.spriteId) ?? id}`);
                ctx.record('精灵玩耍', `与「${name}」玩耍，精灵经验 +${integer(result.add_exp) ?? 0}，金币 +${integer(result.add_coin) ?? 0}，牧场经验 +${integer(result.add_mcExp) ?? 0}`);
            }
        }
        const needsPlay = sprites.some((sprite) => (integer(sprite.mood) ?? Infinity) <= 450 && toyForMood(stock, 450));
        const counts = CONTESTS.map(({ time }) => Math.max(0, integer(home[time]) ?? 0));
        const limited = this.contestLimitedAt !== undefined && Math.abs(ctx.nowSec() - this.contestLimitedAt) < 300;
        if (needsPlay || limited || counts.every((count) => count >= 5))
            return attempted ? refresh() : true;
        const rules = await ctx.cgi.callMC('MCSpritePK');
        if (!ctx.check(rules))
            return false;
        const teams = ranchSpriteContestTeams(sprites, ranchSpriteSuccess(rules)?.dailyRule, ctx.disciplineFor);
        for (const [index, team] of teams.entries()) {
            if (!team)
                continue;
            for (let attempt = counts[index]; attempt < 5; attempt++) {
                const reply = await ctx.cgi.mcSpritePk(team.team, team.stage);
                if (!ctx.check(reply))
                    return false;
                attempted = true;
                const code = integer(object(reply.data)?.ecode);
                if (code === undefined || code === -102)
                    return refresh();
                if (code === -10000) {
                    this.contestLimitedAt = ctx.nowSec();
                    return refresh();
                }
                const result = ranchSpriteSuccess(reply);
                if (result) {
                    const coins = integer(result.pk_addCoin) ?? 0;
                    const diamonds = integer(result.pk_addGold) ?? 0;
                    const experience = integer(result.pk_addHouseExp) ?? 0;
                    const toys = integer(result.pk_addToy) ?? 0;
                    ctx.record('精灵比赛', `精灵比赛得分 ${integer(result.score) ?? 0}，金币 +${coins}，金钻 +${diamonds}，花园经验 +${experience}，玩具 +${toys}`);
                }
            }
        }
        return attempted ? refresh() : true;
    }
}
