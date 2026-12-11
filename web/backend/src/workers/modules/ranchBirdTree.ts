import type { RanchOptions } from '../../config.js';
import { birdHelpListReviver, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import type { BirdSpecies, BirdTreeLevel, BirdTreeVip } from '../../qq/gamedata.js';
import { experienceInteger as integer } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchInventoryText, ranchTextIsZero } from './ranchInventoryFields.js';
import { desktopRanchDay, ranchDesktopUnixSecond, ranchServerTimestampDay } from './ranchProducts.js';
import type { RanchFriend } from './ranchFriends.js';

const dispatchOrder = ['金钻', '金币', '经验', '精力', '点券', '奇遇币'];
const rewards: Record<number, string> = { 1: '金钻', 2: '经验', 3: '金币', 4: '精力', 5: '点券', 6: '奇遇币' };
const foragingSeconds = 4 * 60 * 60;
const birdRanks = ['', 'C', 'B', 'A', 'S'];

export interface RanchBird {
  id: number;
  slot: number;
  name: string;
  rank: number;
  lv: number;
  status: number;
  reward?: string;
  readyAt?: number;
  readyDay?: number;
}

export interface RanchTreeHome {
  registered: boolean;
  managed: boolean;
  level?: number;
  pieces?: number;
  power?: number;
  feathers?: number;
  helperUsed?: number;
  helperSlotEmpty: boolean;
  occupiedForagingSlots: number;
  emptySlots: number[];
  birds: RanchBird[];
}

function record(value: unknown): Record<string, unknown> | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Record<string, unknown>;
}

export function birdReplyOk(reply: CgiReply): boolean {
  if (!reply.ok || reply.authExpired || reply.banUntil || reply.freqCooldownUntil) return false;
  return ranchTextIsZero(record(reply.data)?.ecode);
}

/** 0x6AF940 joins list, fbird and the rank metadata, then computes the state-specific deadline. */
export function readRanchBirdTree(
  reply: CgiReply, now: number, species: (id: number) => BirdSpecies | undefined, vip?: BirdTreeVip,
): RanchTreeHome | undefined {
  const home = birdReplyOk(reply) ? record(reply.data) : undefined;
  if (!home || home.reg === undefined) return;
  const registered = ranchInventoryInt64(home.reg) !== 0n;
  const birds: RanchBird[] = [];
  const emptySlots: number[] = [];
  const add = (row: Record<string, unknown>, slot: number, status: number, time: number, assisted = false) => {
    const id = ranchInventoryInt32(row.id) & 0xff;
    const lv = ranchInventoryInt32(row.lv);
    const rank = ranchInventoryInt32(row.rank);
    if (!id) {
      emptySlots.push(slot);
      return;
    }
    const meta = species(id);
    let readyAt: number | undefined;
    let readyDay: number | undefined;
    if (status === 1) {
      const reduction = vip?.idleReduction ?? 0;
      readyAt = time + 7200 - reduction;
      // IncHour stores the two-hour deadline before the separate VIP IncSecond adjustment.
      readyDay = ranchServerTimestampDay(time) + 2 / 24 - reduction / 86400;
    } else if (status === 2 || assisted) {
      readyAt = time + foragingSeconds;
      readyDay = ranchServerTimestampDay(time) + foragingSeconds / 86400;
    } else if (status === 3) {
      // The ordinary list does not populate the date for this status. Only fbird reads ftime.
      readyDay = 0;
    }
    birds.push({
      id, slot, rank, lv, status, reward: meta ? rewards[meta.reward] : undefined, readyAt, readyDay,
      name: assisted ? meta?.name ?? '' : ranchInventoryText(row.name),
    });
  };
  if (Array.isArray(home.list)) for (const [ordinal, entry] of home.list.entries()) {
    const row = record(entry);
    if (row) add(row, ordinal + 1, ranchInventoryInt32(row.status), Number(ranchInventoryInt64(row.work_t)));
  }
  const helper = record(home.fbird);
  if (helper && ranchInventoryInt64(helper.id) > 0n) {
    add(helper, (Array.isArray(home.list) ? home.list.length : 0) + 1, 3, Number(ranchInventoryInt64(home.ftime)), true);
  }
  return {
    registered, managed: ranchInventoryInt64(home.sz_s) > 0n && ranchInventoryInt64(home.sz_t) > ranchDesktopUnixSecond(now),
    level: ranchInventoryInt32(home.tree_lv), pieces: ranchInventoryInt32(home.piece),
    power: ranchInventoryInt32(home.power), feathers: ranchInventoryInt32(home.feather),
    helperUsed: Number(ranchInventoryInt64(home.flimit)), helperSlotEmpty: !!helper && ranchInventoryInt64(helper.id) === 0n,
    occupiedForagingSlots: birds.filter((bird) => bird.status === 2 && !isReady(bird, now)).length, birds, emptySlots,
  };
}

type TreeOptions = Pick<RanchOptions, 'autoCallFlyHelp' | 'autoSaleFly' | 'birdDispatchRewards' | 'birdLevelUpRewards'>;

export interface BirdTreeContext {
  cgi: CgiClient;
  species: (id: number) => BirdSpecies | undefined;
  treeLevel: (level: number) => BirdTreeLevel | undefined;
  vip?: BirdTreeVip;
  now: () => number;
  gold: () => number | undefined;
  friends: ReadonlyArray<Pick<RanchFriend, 'uid' | 'qq' | 'exactQq'>>;
  check: (reply: CgiReply) => boolean;
  blockClock: () => void;
  stopForCoins: () => void;
  note: (action: string, message: string) => void;
  publish: (home: RanchTreeHome) => void;
  refresh: () => Promise<RanchTreeHome | undefined>;
}

function isReady(bird: RanchBird, now: number): boolean {
  if (bird.readyDay !== undefined) return bird.readyDay <= desktopRanchDay(now);
  return bird.readyAt !== undefined && bird.readyAt <= now;
}

function vipAllows(bird: RanchBird, vip?: BirdTreeVip): boolean {
  return bird.id !== 7 || (vip?.level ?? 0) >= 2;
}

export function birdTreeNeedsRefresh(
  home: RanchTreeHome, now: number, options: TreeOptions, capacity: number | undefined, vip?: BirdTreeVip,
): boolean {
  if (!home.registered) return false;
  // Unlike the Enter handler, the maintenance timer requires a positive stored date.
  const due = (bird: RanchBird) => (bird.readyDay ?? (bird.readyAt === undefined ? 0 : desktopRanchDay(bird.readyAt))) > 0
    && isReady(bird, now);
  if (home.birds.some((bird) => (bird.status === 2 || bird.status === 3) && due(bird))) return true;
  return !home.managed && capacity !== undefined && home.occupiedForagingSlots < capacity
    && home.birds.some((bird) => bird.status === 1 && !!bird.reward && options.birdDispatchRewards.includes(bird.reward)
      && due(bird) && vipAllows(bird, vip));
}

export function birdUpgradeQuote(
  home: RanchTreeHome, bird: RanchBird, species: BirdSpecies | undefined, balance: number | undefined,
) {
  if (bird.status === 3) return;
  const cost = species?.ranks.get(bird.rank)?.get(bird.lv);
  const pieces = cost?.pieces ?? 0;
  const feathers = cost?.feathers ?? 0;
  const difference = (pieces - (home.pieces ?? 0)) | 0;
  // BirdMenuPopup prints the signed difference even when the player has spare pieces.
  const gold = Math.imul(difference, 10);
  const affordable = home.pieces !== undefined && home.feathers !== undefined && home.feathers >= feathers
    && (balance ?? 0) >= gold;
  return { pieces, feathers, missing: Math.max(0, difference), gold, affordable };
}

export async function upgradeRanchBird(ctx: BirdTreeContext, home: RanchTreeHome, bird: RanchBird, manual = false): Promise<'success' | 'failed' | 'ineligible' | 'stop'> {
  const quote = birdUpgradeQuote(home, bird, ctx.species(bird.id), ctx.gold());
  if (!quote?.affordable || (!manual && ((quote.pieces + quote.feathers) | 0) <= 0)) return 'ineligible';
  if (quote.missing > 0) {
    const paid = await ctx.cgi.callMCOnce('BirdBuyPiece', { num: quote.missing });
    if (!ctx.check(paid)) return 'stop';
    if (!birdReplyOk(paid)) return 'failed';
    ctx.note('购买羽毛碎片', `购买[羽毛碎片]×${quote.missing} 金钻-${quote.gold}`);
  }
  const reply = await ctx.cgi.callMCOnce('BirdLevelUp', { id: bird.id });
  if (!ctx.check(reply)) return 'stop';
  if (!birdReplyOk(reply)) return 'failed';
  home.pieces = Math.max(0, (home.pieces ?? 0) - quote.pieces);
  home.feathers = (home.feathers ?? 0) - quote.feathers;
  ctx.note('升级飞鸟', `升级飞鸟 [${birdRanks[bird.rank] ?? ''}]${bird.name}(${bird.lv}级) 成功`);
  return 'success';
}

/** 0x5edbdc hashes the UTF-16 key used by the desktop JSON tree. */
function birdListKeyHash(key: string): number {
  let hash = 0;
  for (let index = 0; index < key.length; index++) {
    hash = (Math.imul(hash, 129) + key.charCodeAt(index) + 0x9e370001) >>> 0;
  }
  return hash;
}

/** 0x6b0684 keeps the first highest score in the desktop JSON tree traversal. */
export function pickBirdHelper(reply: CgiReply, friends: ReadonlyArray<Pick<RanchFriend, 'qq' | 'exactQq'>>): string | undefined {
  const roster = new Set(friends.map(({ qq, exactQq }) => exactQq ?? String(qq)));
  let list = record(reply.data)?.BirdList;
  if (typeof list === 'string') {
    try { list = JSON.parse(list, birdHelpListReviver); } catch { return; }
  }
  let selected: string | undefined;
  let highest = 0;
  let selectedHash = 0;
  for (const [qq, value] of Object.entries(record(list) ?? {})) {
    if (!roster.has(ranchInventoryInt64(qq).toString())) continue;
    let bird: unknown = value;
    if (typeof bird === 'string') {
      try { bird = JSON.parse(bird, birdHelpListReviver); } catch { continue; }
    }
    const entry = record(bird);
    const rank = ranchInventoryInt32(entry?.rank);
    const level = ranchInventoryInt32(entry?.lv);
    const score = (Math.imul(rank, 100) + level) | 0;
    if (score <= 0 || score < highest) continue;
    const hash = birdListKeyHash(qq);
    // 0x5eda88 starts with the highest unsigned hash, with ascending keys on a collision.
    if (score > highest || hash > selectedHash || (hash === selectedHash && selected !== undefined && qq < selected)) {
      selected = qq;
      highest = score;
      selectedHash = hash;
    }
  }
  return selected === undefined ? undefined : ranchInventoryInt64(selected).toString();
}

function blockBirdClockOnShortage(ctx: BirdTreeContext, reply: CgiReply): void {
  if (reply.raw?.includes('不足')) ctx.blockClock();
}

async function requestBirdHelp(ctx: BirdTreeContext): Promise<'success' | 'none' | 'stop'> {
  const roster = ctx.friends;
  if (!roster.length) return 'none';
  const candidates = await ctx.cgi.callMC('BirdHelpList', {
    friend_uids: roster.map(({ uid }) => uid).join(','), friend_uins: roster.map(({ qq, exactQq }) => exactQq ?? qq).join(','), op: 5,
  });
  if (!ctx.check(candidates)) return 'stop';
  const qq = candidates.ok ? pickBirdHelper(candidates, roster) : undefined;
  if (!qq) return 'none';
  const reply = await ctx.cgi.callMCOnce('HelpBirdWork', { fuin: qq });
  if (!ctx.check(reply)) return 'stop';
  if (!birdReplyOk(reply)) {
    blockBirdClockOnShortage(ctx, reply);
    return 'none';
  }
  ctx.note('求助飞鸟', '请求最高级飞鸟协助成功');
  return 'success';
}

async function sellBirdProduce(ctx: BirdTreeContext): Promise<boolean> {
  const bag = await ctx.cgi.callMC('BirdBag');
  if (!ctx.check(bag)) return false;
  const rows = record(bag.data)?.rep;
  if (!birdReplyOk(bag) || !Array.isArray(rows)) return true;
  for (const value of rows) {
    const row = record(value);
    const quantity = ranchInventoryInt64(row?.num);
    if (quantity <= 0n) continue;
    const id = ranchInventoryInt32(row?.id);
    const num = Number(BigInt.asIntN(32, quantity));
    const reply = await ctx.cgi.callMCOnce('BirdSale', { id, num });
    if (!ctx.check(reply)) return false;
    if (birdReplyOk(reply)) {
      const bird = ctx.species(id);
      // Only types 1–4 populate the two names and price before the shared log formatter.
      const priced = bird && bird.reward >= 1 && bird.reward <= 4 ? bird : undefined;
      ctx.note('出售飞鸟果实', `卖出${priced?.produceName ?? ''}×${num}  ${priced ? rewards[priced.reward] : ''}+${Math.imul(num, priced?.salePrice ?? 0)}`);
    }
  }
  return true;
}

/** 0x6B26FC processes upgrades and due birds before dispatching by reward priority. */
export async function runRanchBirdTree(ctx: BirdTreeContext, initial: RanchTreeHome, options: TreeOptions): Promise<boolean> {
  let home = initial;
  let stoppedForCoins = false;
  // 0x6b02e2 reenters the home handler, which rebuilds the list even if the previous data was identical.
  while (home.registered) {
    let helped = false;
    let refreshAfterActions = false;
    if (options.autoCallFlyHelp && home.helperSlotEmpty
      && home.helperUsed !== undefined && home.helperUsed < (ctx.vip?.helpers ?? 1)) {
      const result = await requestBirdHelp(ctx);
      if (result === 'stop') return false;
      helped = result === 'success';
    }
    for (const bird of home.birds) {
      if (!bird.reward || !options.birdLevelUpRewards.includes(bird.reward) || !vipAllows(bird, ctx.vip)) continue;
      const result = await upgradeRanchBird(ctx, home, bird);
      if (result === 'stop') return false;
      if (result === 'success') refreshAfterActions = true;
    }
    for (const bird of home.birds) {
      if ((bird.status !== 3 && (bird.status !== 2 || home.managed)) || !isReady(bird, ctx.now())) continue;
      const reply = bird.status === 3 ? await ctx.cgi.callMCOnce('HelpBirdHarvest', {}) : await ctx.cgi.mcBirdHarvest(bird.id);
      if (!ctx.check(reply)) return false;
      const collected = birdReplyOk(reply);
      // 0x6b2a7c replaces the earlier upgrade and own harvest results with the assisted harvest result.
      if (bird.status === 3 || collected) refreshAfterActions = collected;
      if (collected) {
        const receipt = record(reply.data);
        const power = ranchInventoryInt64(receipt?.power);
        if (bird.status === 3) {
          ctx.note('收取飞鸟', `在栖息大树收获好友协助 ${ranchInventoryText(receipt?.name)}×${ranchInventoryInt64(receipt?.num)} 精力点+${power}`);
        } else {
          const rank = birdRanks[bird.rank] ?? '';
          const produce = ctx.species(bird.id)?.produceName ?? '';
          const feather = ranchInventoryInt64(receipt?.feather) > 0n ? ` 飞鸟神羽+${ranchInventoryText(receipt?.feather)}` : '';
          ctx.note('收取飞鸟', `在栖息大树收获 [${rank}]${bird.name}(${bird.lv}级) ${produce}+${ranchInventoryInt64(receipt?.output)} 精力值+${power}${feather}`);
        }
      } else blockBirdClockOnShortage(ctx, reply);
    }
    let level = home.level;
    if (!home.managed && level !== undefined) {
      const threshold = ctx.treeLevel(level)?.upgradePower;
      if (threshold !== undefined && home.power !== undefined && home.power >= threshold) {
        const reply = await ctx.cgi.callMCOnce('TreeLevelUp', {});
        if (!ctx.check(reply)) return false;
        if (birdReplyOk(reply)) {
          level = (level + 1) | 0;
          home.level = level;
          ctx.note('升级栖息大树', '升级栖息大树成功');
        }
      }
    }
    if (options.autoSaleFly && !await sellBirdProduce(ctx)) return false;
    if (!home.managed && level !== undefined && home.occupiedForagingSlots < (ctx.treeLevel(level)?.slots ?? 0)) {
      for (const reward of dispatchOrder) {
        if (!options.birdDispatchRewards.includes(reward)) continue;
        for (const bird of home.birds) {
          if (bird.status !== 1 || bird.reward !== reward || !isReady(bird, ctx.now()) || !vipAllows(bird, ctx.vip)) continue;
          const reply = await ctx.cgi.mcBirdWork(bird.id);
          if (!ctx.check(reply)) return false;
          if (reply.raw?.includes('金币')) {
            if (!stoppedForCoins) ctx.stopForCoins();
            stoppedForCoins = true;
            continue;
          }
          if (birdReplyOk(reply)) {
            // 0x6b17a5 updates this bird's deadline. The next home supplies the status and slot count.
            const dispatched = ctx.now();
            bird.readyAt = dispatched + foragingSeconds;
            bird.readyDay = desktopRanchDay(dispatched) + foragingSeconds / 86400;
            refreshAfterActions = true;
            const cost = ctx.species(bird.id)?.ranks.get(bird.rank)?.get(bird.lv)?.dispatchCost;
            ctx.note('派遣飞鸟', `派遣飞鸟 [${birdRanks[bird.rank] ?? ''}]${bird.name}(${bird.lv}级) 去觅食 金币-${cost ?? ''}`);
          } else blockBirdClockOnShortage(ctx, reply);
        }
      }
    }
    ctx.publish(home);
    if (!helped && !refreshAfterActions) break;
    const fresh = await ctx.refresh();
    if (!fresh) break;
    home = fresh;
  }
  return !stoppedForCoins;
}
