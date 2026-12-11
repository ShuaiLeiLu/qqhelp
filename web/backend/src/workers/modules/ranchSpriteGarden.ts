import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { experienceInteger as integer } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

const TOYS = [{ id: 400, toolid: 1, mood: 450 }, { id: 401, toolid: 2, mood: 400 }, { id: 402, toolid: 3, mood: 350 }] as const;
const CONTESTS = [{ attr: 'performace', time: 'pkTime' }, { attr: 'sport', time: 'pkTime2' }, { attr: 'outlook', time: 'pkTime3' }] as const;

function object(value: unknown): Record<string, unknown> | undefined {
  return value && typeof value === 'object' && !Array.isArray(value) ? value as Record<string, unknown> : undefined;
}

function records(value: unknown): Record<string, unknown>[] {
  return Array.isArray(value) ? value.map(object).filter((row) => row !== undefined) : [];
}

function spriteSlots(home: Record<string, unknown>): Array<Record<string, unknown> | undefined> {
  return Array.isArray(home.spriteData) ? home.spriteData.map(object) : [];
}

function contestCounts(home: Record<string, unknown>): number[] {
  return CONTESTS.map(({ time }) => Math.max(0, ranchInventoryInt32(home[time])));
}

export function ranchSpriteTextSuccess(reply: CgiReply): Record<string, unknown> | undefined {
  const body = object(reply.data);
  return reply.ok && body && ranchTextIsZero(body.ecode) ? body : undefined;
}

/** 0x6b4506–0x6b4581 uses the first matching QQ's one-based position. */
export function ranchSpriteRank(reply: CgiReply, qq: string): number | undefined {
  const rank = ranchSpriteTextSuccess(reply);
  if (!rank) return;
  return Array.isArray(rank.rankList)
    ? rank.rankList.findIndex((entry) => ranchRosterName(object(entry)?.QQ) === qq) + 1
    : 0;
}

/** 0x6bc4e8 counts the bits in l_draw. Each claimed group covers one nine-star reward. */
export function ranchSpriteLeagueGiftIds(home: Record<string, unknown>): number[] {
  const stars = ranchInventoryInt64(home.l_star);
  let drawn = 0;
  for (let mask = ranchInventoryInt32(home.l_draw) >>> 0; mask; mask = (mask & (mask - 1)) >>> 0) drawn++;
  return [1, 2, 3, 4, 5].filter((id) => id > drawn && stars >= BigInt(9 * id));
}

/** 0x6b60e8 reads the type-37 virtual items for the garden. */
export function readRanchSpriteInventory(bag: CgiReply): Map<number, number> {
  const stock = new Map<number, number>();
  for (const row of records(ranchSpriteTextSuccess(bag)?.virtualtool)) {
    if (ranchInventoryInt64(row.type) !== 37n) continue;
    const id = ranchInventoryInt32(row.id);
    if (id >= 395 && id <= 402) stock.set(id, ranchInventoryInt32(row.num));
  }
  return stock;
}

/** 0x6b7587–0x6b75b7 gives the largest potion tier with sufficient stock priority. */
export function ranchSpritePotionTier(stock: ReadonlyMap<number, number>, quantity: number): number | undefined {
  return [3, 2, 1].find((tier) => (stock.get(394 + tier) ?? 0) >= quantity);
}

function toyForMood(stock: ReadonlyMap<number, number>, mood: number) {
  let choice: typeof TOYS[number] | undefined;
  for (const toy of TOYS) {
    if ((stock.get(toy.id) ?? 0) > 0 && (!choice || mood <= toy.mood)) choice = toy;
  }
  return choice;
}

function traitBonus(sprite: Record<string, unknown>, rule: number): number {
  let total = 0;
  for (const [list, id, value] of [[sprite.tcList, 'tcId', 'tcValue'], [sprite.skillList, 'skId', 'skValue']] as const) {
    for (const item of records(list)) {
      if ((integer(item[id]) ?? -1) % 100 === rule % 100) total += integer(item[value]) ?? 0;
    }
  }
  return total;
}

function roundScore(hundredths: number): number {
  const value = hundredths / 100;
  const lower = Math.floor(value);
  return value - lower === 0.5 && lower % 2 === 0 ? lower : Math.round(value);
}

/** 0x6b70f8 and 0x6b684e select scoring rules and a six-position team for each contest. */
function ranchSpriteContestTeams(
  sprites: readonly (Record<string, unknown> | undefined)[], dailyRule: unknown, disciplineFor: (id: number) => number | undefined,
): Array<Array<{ slot: number; score: number; stage: number }>> {
  const candidates: Array<Array<{ slot: number; score: number; stage: number }>> = [[], [], []];
  if (!Array.isArray(dailyRule)) return candidates;
  for (const [index, stage] of dailyRule.entries()) {
    let ruleId = 0;
    let rate = 0;
    for (const row of records(object(stage)?.rule)) {
      const nextRate = integer(row.ruleRate) ?? 0;
      if (nextRate <= rate) continue;
      ruleId = integer(row.ruleId) ?? 0;
      rate = nextRate;
    }
    const discipline = disciplineFor(ruleId);
    if (discipline !== 1 && discipline !== 2 && discipline !== 3) continue;
    for (const [slot, sprite] of sprites.entries()) {
      if (!sprite) continue;
      const attr = integer(sprite[CONTESTS[discipline - 1].attr]) ?? 0;
      const score = roundScore((attr + traitBonus(sprite, ruleId)) * rate);
      const group = candidates[discipline - 1];
      const aheadOf = group.findIndex((candidate) => candidate.score === 0 || candidate.score < score);
      const position = aheadOf < 0 ? group.length : aheadOf;
      if (position < 6) {
        group.splice(position, 0, { slot, score, stage: index + 1 });
        if (group.length > 6) group.pop();
      }
    }
  }
  return candidates;
}

export interface RanchSpriteGardenRefresh {
  reply: CgiReply;
  home?: Record<string, unknown>;
  stock?: ReadonlyMap<number, number>;
}

interface RanchSpriteGardenContext {
  cgi: CgiClient;
  nowSec: () => number;
  disciplineFor: (id: number) => number | undefined;
  stock?: ReadonlyMap<number, number>;
  rememberStock?: (previous: ReadonlyMap<number, number>, updated: ReadonlyMap<number, number>) => ReadonlyMap<number, number> | undefined;
  check: (reply: CgiReply) => boolean;
  refreshHome: () => Promise<RanchSpriteGardenRefresh | undefined>;
  record: (action: string, message: string) => void;
}

export class RanchSpriteGarden {
  private contestLimitedAt?: number;

  reset(): void {
    this.contestLimitedAt = undefined;
  }

  async run(ctx: RanchSpriteGardenContext, home: Record<string, unknown>): Promise<boolean> {
    const hour = new Date((ctx.nowSec() + 8 * 3600) * 1000).getUTCHours();
    let sprites = spriteSlots(home);
    if (hour < 12 || !sprites.length) return true;

    let counts = contestCounts(home);
    let stock: ReadonlyMap<number, number>;
    if (ctx.stock) {
      stock = ctx.stock;
    } else {
      const bag = await ctx.cgi.callMC('MCSpriteBag');
      if (!ctx.check(bag)) return false;
      stock = readRanchSpriteInventory(bag);
    }

    const refresh = async (): Promise<boolean> => {
      const updated = await ctx.refreshHome();
      if (!updated || !ctx.check(updated.reply)) return false;
      if (updated.home) {
        sprites = spriteSlots(updated.home);
        counts = contestCounts(updated.home);
      }
      if (updated.stock) stock = updated.stock;
      return true;
    };
    const toyTotal = () => ((stock.get(400) ?? 0) + (stock.get(401) ?? 0) + (stock.get(402) ?? 0)) | 0;
    let attemptedPlay = false;
    // 0x6b6789 advances the original slot index after a nested home refresh.
    for (let slot = 0, length = sprites.length; slot < length && toyTotal() > 0; slot++) {
      const sprite = sprites[slot];
      if (!sprite) continue;
      const id = ranchInventoryInt32(sprite.opt_id);
      const mood = ranchInventoryInt32(sprite.mood);
      if (mood > 490) continue;
      const toy = toyForMood(stock, mood);
      if (!toy) break;
      const reply = await ctx.cgi.mcSpritePlay(id, toy.toolid);
      if (!ctx.check(reply)) return false;
      attemptedPlay = true;
      const result = ranchSpriteTextSuccess(reply);
      if (result) {
        const updated = new Map(stock);
        updated.set(toy.id, (stock.get(toy.id) ?? 0) - 1);
        stock = ctx.rememberStock?.(stock, updated) ?? updated;
        const name = String(sprite.name ?? `精灵#${integer(sprite.spriteId) ?? id}`);
        const rewards = ([['经验', result.add_exp], ['金币', result.add_coin], ['牧场经验', result.add_mcExp]] as const)
          .flatMap(([label, value]) => {
            const amount = ranchInventoryInt64(value);
            return amount > 0n ? [`${label}+${amount}`] : [];
          });
        ctx.record('精灵玩耍', `与[${name}]玩耍 ${rewards.join('  ')} (小:${stock.get(400) ?? 0} 中:${stock.get(401) ?? 0} 大:${stock.get(402) ?? 0})`);
      } else if (ranchInventoryInt64(object(reply.data)?.ecode) === -103n && !await refresh()) return false;
    }

    const needsPlay = toyTotal() > 0 && sprites.some((sprite) => sprite && ranchInventoryInt32(sprite.mood) <= 450);
    const limited = this.contestLimitedAt !== undefined && Math.abs(ctx.nowSec() - this.contestLimitedAt) < 300;
    if (needsPlay || limited) return attemptedPlay ? refresh() : true;

    const rules = await ctx.cgi.callMC('MCSpritePK');
    if (!ctx.check(rules)) return false;
    const teams = ranchSpriteContestTeams(sprites, ranchSpriteTextSuccess(rules)?.dailyRule, ctx.disciplineFor);
    for (const [index, slots] of teams.entries()) {
      if (!slots.length) continue;
      const lineup = Array.from({ length: 6 }, (_, i) => {
        const candidate = slots[i];
        return candidate ? ranchInventoryInt32(sprites[candidate.slot]?.opt_id) : 0;
      });
      if (lineup.every((id) => id === 0)) continue;
      const team = lineup.join('|');
      const stage = slots[0].stage;
      const rewoundCounts = new Set<number>();
      while (counts[index] < 5) {
        const sentCount = ++counts[index];
        const reply = await ctx.cgi.mcSpritePk(team, stage);
        if (!ctx.check(reply)) return false;
        const result = ranchSpriteTextSuccess(reply);
        if (result) {
          const score = ranchInventoryInt64(result.score);
          const coins = ranchInventoryInt64(result.pk_addCoin);
          const diamonds = ranchInventoryInt64(result.pk_addGold);
          const experience = ranchInventoryInt64(result.pk_addHouseExp);
          const toys = ranchInventoryInt64(result.pk_addToy);
          ctx.record('精灵比赛', `比赛成功 分数:${score} 金币+${coins} 金钻+${diamonds} 花园经验+${experience} 玩具+${toys}`);
        } else {
          const code = ranchInventoryInt64(object(reply.data)?.ecode);
          if (code === -102n) {
            if (!await refresh()) return false;
            // A repeated stale count can otherwise keep this same lineup in the loop indefinitely.
            if (counts[index] < sentCount) {
              if (rewoundCounts.has(counts[index])) break;
              rewoundCounts.add(counts[index]);
            }
          }
          if (code === -10000n) {
            this.contestLimitedAt = ctx.nowSec();
          }
        }
      }
    }
    // 0x6b6ca1 and 0x76a02d request a home refresh even if all contest counters are full.
    return refresh();
  }
}
