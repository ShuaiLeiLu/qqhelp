import type { FarmOptions } from '../../config.js';
import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { experienceInteger } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchTextIsZero } from './ranchInventoryFields.js';

type WishHome = Record<string, unknown>;

/** 0x6f6634 writes these three fields to the actor for both self and friend blessings. */
export function wishBlessingGrowth(reply: CgiReply) {
  const data = reply.data as WishHome | null;
  if (!reply.ok || reply.authExpired || reply.banUntil || reply.freqCooldownUntil || !data || !ranchTextIsZero(data.ecode)) return;
  return {
    lv: ranchInventoryInt32(data.self_lv),
    grow: ranchInventoryInt64(data.self_grow).toString(),
    next_lv: ranchInventoryInt64(data.self_next_lv).toString(),
  };
}

export function wishBlessingMessage(nick: string, reply: CgiReply): string | undefined {
  const growth = wishBlessingGrowth(reply);
  if (!growth) return;
  const data = reply.data as WishHome;
  const gift = ranchInventoryInt32(data.gift_type);
  const reward = gift === 6 ? '金币' : gift === 30 ? '经验' : '';
  const amount = reward ? ` ${reward}+${ranchInventoryInt64(data.gift_num)}` : '';
  return `给 【${nick}】 的农场许愿树祝福${amount} 自家许愿树(${growth.lv}级)成长值${growth.grow}/${growth.next_lv}`;
}

type WishOptions = Pick<FarmOptions, 'wishGift' | 'wishPool' | 'noMakeWish' | 'noToSelfWish' | 'noAllStars'>;

const wishGiftTypes: Partial<Record<FarmOptions['wishGift'], number>> = {
  fertilizerFirst: 3, fishFoodFirst: 23, seedFirst: 1, expFirst: 30, crystalFirst: 37, exp: 30,
};
const starExpTargets = [50, 150, 300, 500, 750, 1000, 1250, 2000, 3000, 4200, 5500, 7000, 9000, 11500, 15000];
// 0x6cdb5c adds eight hours to the Delphi date returned by 0x4ad8b4.
const delphiLocalDateZeroUnix = -(25569n * 86400n + 28800n);

interface WishTreeContext {
  cgi: Pick<CgiClient, 'getWishIndex' | 'wishHarvest' | 'blessFarmWish' | 'callNCOnce'>;
  uId: string;
  qq: string;
  nick: string;
  options: WishOptions;
  snapshot: WishHome | null;
  check: (reply: CgiReply) => boolean;
  onHome?: (data: WishHome) => void;
  onHomeRejected?: () => void;
  log: (message: string) => void;
  noteAction: (name: string) => void;
}

export interface WishTreeClock {
  star?: string;
  blessing?: string;
}

interface WishClockContext extends WishTreeContext {
  clock: WishTreeClock;
  farmUser: unknown;
  now: () => number;
  eventActive: (now: number) => boolean;
}

function nonnegative(value: unknown): number | undefined {
  const integer = experienceInteger(value);
  return integer !== undefined && integer >= 0 ? integer : undefined;
}

/** 0x6f62b6 invalidates the cached wish status while leaving the star clock data intact. */
export function wishHomeRejected(reply: CgiReply): boolean {
  if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil) return false;
  const data = reply.data as WishHome | null;
  return !!data && typeof data === 'object' && !ranchTextIsZero(data.ecode) && ranchInventoryInt64(data.ecode) !== -100n;
}

export function wishHomeData(reply: CgiReply): WishHome | undefined {
  const data = reply.data as WishHome | null;
  if (reply.ok && !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil && data && ranchTextIsZero(data.ecode)) return data;
}

type ReadWish = () => Promise<WishHome | undefined>;

async function readWishHome(ctx: WishTreeContext): Promise<WishHome | undefined> {
  const reply = await ctx.cgi.getWishIndex(ctx.uId);
  if (!ctx.check(reply)) return;
  if (wishHomeRejected(reply)) ctx.onHomeRejected?.();
  const home = wishHomeData(reply);
  if (home && nonnegative(home.status) !== undefined) {
    ctx.onHome?.(home);
    return home;
  }
}

/** 0x6f5f31–0x6f6089 searches new lists before the top-level call falls back to its last entry. */
async function chooseWishGift(initial: WishHome, preference: FarmOptions['wishGift'], read: ReadWish) {
  const list = initial.gift_list;
  if (!Array.isArray(list)) return { home: initial };
  if (preference === 'random') {
    const entry = list[Math.floor(Math.random() * list.length)];
    return { home: initial, id: entry == null ? undefined : ranchInventoryInt64(entry.id) };
  }
  const preferredType = wishGiftTypes[preference];
  if (preferredType === undefined) return { home: initial };
  const preferred = (items: unknown) => {
    if (!Array.isArray(items)) return;
    const row = items.find(entry => ranchInventoryInt64(entry?.type) === BigInt(preferredType));
    if (row) return ranchInventoryInt64(row.id);
  };
  const first = preferred(list);
  if (first !== undefined) return { home: initial, id: first };

  let home = initial;
  for (let attempt = 1; attempt < 10; attempt++) {
    const latest = await read();
    if (!latest || ranchInventoryInt32(latest.status) !== 0) return { home: latest };
    home = latest;
    const id = preferred(home.gift_list);
    if (id === undefined) continue;
    // The experience and crystal branches check the recursion counter even when a refreshed entry matches.
    if (preferredType === 30 || preferredType === 37) break;
    return { home, id };
  }
  const fallback = list.at(-1);
  return { home, id: fallback == null ? undefined : ranchInventoryInt64(fallback.id) };
}

function starResources(home: WishHome) {
  return {
    level: ranchInventoryInt32(home.star_lv),
    exp: ranchInventoryInt64(home.star_exp),
    stars: ranchInventoryInt32(home.vstar),
    used: ranchInventoryInt64(home.star_limit),
    cost: ranchInventoryInt32(home.cost_star),
  };
}

function observedStarSpend(before: ReturnType<typeof starResources>, after: ReturnType<typeof starResources>, draw: boolean) {
  return after.stars < before.stars || (draw && after.used > before.used)
    || after.level > before.level || after.exp > before.exp;
}

type SettleWishHome = (home: WishHome) => Promise<{ home: WishHome; reentered?: boolean } | undefined>;

/** Draws and advances reenter the homepage. Settle the innermost status before resuming an outer advance. */
async function processWishHome(ctx: WishTreeContext, initial: WishHome, read: ReadWish, settle: SettleWishHome): Promise<void> {
  const mode = ctx.options.wishPool;
  const wishFirst = mode === 'restFirst' || mode === 'selfFirst';
  const spendStars = wishFirst || mode === 'advanceOnly' || mode === 'allWish';
  let home = initial;
  let processMode = spendStars;
  let checkedStatus = false;
  let awaitingSpend: { resources: ReturnType<typeof starResources>; draw: boolean } | undefined;
  const pendingAdvances: bigint[] = [];
  const actor = { uIdx: ctx.uId, uinY: ctx.qq };
  while (true) {
    const resources = starResources(home);
    const { level, exp, stars, used, cost } = resources;
    const gap = BigInt.asIntN(64, BigInt(starExpTargets[level] ?? 15000) - exp);
    const modeEligible = processMode && stars > 0 && BigInt.asIntN(64, 3n - used) > 0n;
    const draw = modeEligible && level >= 2 && (wishFirst || mode === 'allWish') && stars >= cost;
    const advance = modeEligible && gap > 0n && (mode === 'advanceOnly' || level < 2);
    if (!draw && !advance && !checkedStatus) {
      const settled = await settle(home);
      if (!settled) return;
      home = settled.home;
      checkedStatus = !settled.reentered;
      if (settled.reentered) {
        if (awaitingSpend && observedStarSpend(awaitingSpend.resources, starResources(home), awaitingSpend.draw)) {
          awaitingSpend = undefined;
        }
        processMode = spendStars && !awaitingSpend;
      }
      continue;
    }
    if (awaitingSpend) return;
    // The 0x6f5bc3 continuation runs once per confirmed draw, deepest homepage first.
    const wanted = draw ? 0n : advance ? gap : pendingAdvances.pop() ?? 0n;
    const count = Math.min(99, stars, Number(wanted));
    if (!draw && count <= 0) return;
    // Action 220 serializes an uninitialized Int64 in the native caller. Use the existing web id.
    const reply = draw ? await ctx.cgi.callNCOnce('NCWishPool', { ...actor, id: 1 })
      : await ctx.cgi.callNCOnce('NCOpenWishPool', { ...actor, num: count });
    if (!ctx.check(reply)) return;
    const result = reply.data as WishHome | null;
    if (!reply.ok || !ranchTextIsZero(result?.ecode)) {
      if (!result || typeof result !== 'object' || ranchInventoryInt64(result.ecode) === -10000n) return;
      processMode = false;
      continue;
    }
    if (draw) {
      if (wishFirst && gap > 0n) pendingAdvances.push(gap);
      ctx.log(`在许愿树收获成功 许愿星-${cost}`);
    } else {
      ctx.log(`祝福进阶许愿树成功 许愿星-${count}`);
    }
    const latest = await read();
    if (!latest) return;
    // The new homepage can confirm wish status before its star counters reflect the write.
    awaitingSpend = observedStarSpend(resources, starResources(latest), draw) ? undefined : { resources, draw };
    home = latest;
    processMode = spendStars && !awaitingSpend;
    checkedStatus = false;
  }
}

function dueStarPickup(ctx: WishClockContext, wish: WishHome) {
  if (!Array.isArray(wish.starlist) || wish.starlist.length === 10) return;
  const picked = new Set(wish.starlist.map(ranchInventoryInt32));
  let id = 10;
  while (id > 0 && picked.has(id)) id--;
  if (!id) return;

  const now = ctx.now();
  const eventPickup = ranchTextIsZero(wish.allStarsTimes) && ctx.eventActive(now);
  if (eventPickup && wish.starlist.length >= 10) return;
  const useWand = eventPickup || (wish.starlist.length < 10 && ctx.options.noAllStars && ranchInventoryInt32(wish.tool) > 0);
  const vipUntil = nonnegative((ctx.farmUser as Record<string, unknown> | null)?.last_t);
  const cooldown = vipUntil !== undefined && now < vipUntil ? 21600n : 28800n;
  const lastFree = ranchInventoryInt64(wish.freeStarTime);
  const deadline = BigInt.asIntN(64, lastFree + cooldown);
  if (!useWand && (deadline <= delphiLocalDateZeroUnix || BigInt(Math.floor(now)) <= deadline)) return;
  const key = JSON.stringify([lastFree.toString(), [...picked].sort(), useWand]);
  if (key !== ctx.clock.star) return { id, useWand, key };
}

async function collectWishStars(ctx: WishClockContext, { id, useWand, key }: NonNullable<ReturnType<typeof dueStarPickup>>) {
  const actor = { uIdx: ctx.uId, uinY: ctx.qq };
  const result = await ctx.cgi.callNCOnce('NCTreeStar', useWand ? { ...actor, type: 1 } : { ...actor, type: 0, id });
  ctx.clock.star = key;
  if (!ctx.check(result)) return false;
  if (!result.data || typeof result.data !== 'object') return true;
  if (result.ok && ranchTextIsZero((result.data as WishHome).ecode)) {
    ctx.log('在许愿树收获摘星成功');
    return true;
  }
  if (!useWand || ranchInventoryInt64((result.data as WishHome).ecode) === -10000n || result.freqCooldownUntil || result.banUntil
    || /频繁|频率|系统繁忙/.test(`${result.message} ${result.raw}`)) return true;

  const fallback = await ctx.cgi.callNCOnce('NCTreeStar', { ...actor, type: 0, id });
  if (!ctx.check(fallback) || !fallback.data || typeof fallback.data !== 'object') return false;
  if (fallback.ok && ranchTextIsZero((fallback.data as WishHome).ecode)) ctx.log('在许愿树收获摘星成功');
  return true;
}

function dueSelfBlessing(ctx: WishClockContext, wish: WishHome) {
  const status = ranchInventoryInt32(wish.status);
  const remaining = (10 - ranchInventoryInt32(wish.self)) | 0;
  const ready = ranchInventoryInt64(wish.self_lasttime);
  if (ctx.options.noToSelfWish || (status !== 2 && status !== 3) || remaining <= 0
    || ready <= 0n || BigInt(Math.floor(ctx.now())) <= ready) return;
  const key = `${ready}:${remaining}`;
  if (key !== ctx.clock.blessing) return key;
}

async function harvestWish(ctx: WishTreeContext): Promise<boolean> {
  const reply = await ctx.cgi.wishHarvest(ctx.uId);
  if (!ctx.check(reply) || !reply.ok || reply.authExpired || !ranchTextIsZero((reply.data as WishHome | null)?.ecode)) return false;
  ctx.noteAction('许愿树收获');
  ctx.log('在许愿树收获愿望成功');
  return true;
}

async function blessSelfWish(ctx: WishTreeContext, attempted?: () => void): Promise<{ confirmed: boolean } | undefined> {
  const reply = await ctx.cgi.blessFarmWish(ctx.uId, ctx.qq);
  attempted?.();
  if (!ctx.check(reply)) return;
  const message = wishBlessingMessage(ctx.nick, reply);
  if (!message) return;
  ctx.log(message);
  // 0x6f6634 immediately enters the harvest action when the blessing reports self_status=4.
  if (ranchInventoryInt64((reply.data as WishHome).self_status) === 4n) return { confirmed: await harvestWish(ctx) };
}

export function desktopWishClockDue(ctx: WishClockContext): boolean {
  const home = ctx.snapshot;
  return Boolean(home && ranchTextIsZero(home.ecode) && (dueStarPickup(ctx, home) || dueSelfBlessing(ctx, home)));
}

export async function runDesktopWishClock(input: WishClockContext): Promise<void> {
  let blocked = false;
  let wishStatusInvalid = false;
  const ctx = {
    ...input,
    check: (reply: CgiReply) => {
      if (!input.check(reply)) blocked = true;
      return !blocked;
    },
    onHome: (home: WishHome) => { wishStatusInvalid = false; input.onHome?.(home); },
    onHomeRejected: () => { wishStatusInvalid = true; input.onHomeRejected?.(); },
  };
  if (!desktopWishClockDue(ctx) || !ctx.snapshot) return;
  let home = ctx.snapshot;
  const reenter = async (harvestAttempted = false) => {
    let current = await readWishHome(ctx);
    if (!current) return;
    const keep = await runDesktopWishTree({
      ...ctx, snapshot: current,
      onHome: (data) => { current = data; ctx.onHome?.(data); },
    }, harvestAttempted);
    if (keep) return current;
  };
  const star = dueStarPickup(ctx, home);
  if (star) {
    const shouldReadHome = await collectWishStars(ctx, star);
    const latest = shouldReadHome ? await reenter() : undefined;
    if (blocked || wishStatusInvalid) return;
    home = latest ?? home;
  }
  const blessing = dueSelfBlessing(ctx, home);
  if (blessing) {
    const harvest = await blessSelfWish(ctx, () => { ctx.clock.blessing = blessing; });
    if (!blocked) await reenter(harvest !== undefined);
  }
}

export async function runDesktopWishTree(input: WishTreeContext, harvestAttempted = false): Promise<boolean> {
  if (!input.snapshot || !ranchTextIsZero(input.snapshot.ecode) || nonnegative(input.snapshot.status) === undefined) return true;
  let blocked = false;
  const ctx = { ...input, check: (reply: CgiReply) => {
    if (!input.check(reply)) blocked = true;
    return !blocked;
  } };
  const read = () => readWishHome(ctx);
  let triedHarvest = harvestAttempted;
  let triedPlant = false;
  await processWishHome(ctx, input.snapshot, read, async (snapshot) => {
    let home = snapshot;
    const status = ranchInventoryInt32(home.status);
    const count = ranchInventoryInt64(home.w_num);
    const required = ranchInventoryInt64(home.max_wish);
    if (!triedHarvest && (status === 3 || status === 4) && count > 0n && count >= required) {
      triedHarvest = true;
      if (!await harvestWish(ctx)) return;
      const latest = await read();
      if (latest) return { home: latest, reentered: true };
      return;
    }
    if (status === 0 && !triedPlant && !ctx.options.noMakeWish) {
      const selected = await chooseWishGift(home, ctx.options.wishGift, read);
      if (!selected.home) return;
      home = selected.home;
      if (ranchInventoryInt32(home.status) !== 0) return { home, reentered: true };
      const level = nonnegative(home.star_lv);
      const giftId = selected.id;
      if (giftId !== undefined && level !== undefined && level <= 15) {
        triedPlant = true;
        const id = Number(BigInt.asIntN(32, giftId));
        const idlist = Array(Math.max(0, Math.ceil(level / 2))).fill(giftId.toString()).join('_');
        const plant = await ctx.cgi.callNCOnce('NCPlantWish', {
          uIdx: ctx.uId, uinY: ctx.qq, ownerId: ctx.uId, uinX: ctx.qq, id, ...(idlist ? { idlist } : {}),
        });
        if (!ctx.check(plant)) return;
        if (!plant.ok || !ranchTextIsZero((plant.data as WishHome | null)?.ecode)) {
          const code = experienceInteger((plant.data as WishHome | null)?.ecode);
          if (!code || code === -10000) return;
        } else {
          home = { ...home, status: 2 };
          ctx.onHome?.(home);
          ctx.log('在许愿树许愿成功');
          if (!ctx.options.noToSelfWish) {
            const harvest = await blessSelfWish(ctx);
            if (harvest) {
              triedHarvest = true;
              // 0x6f6f49 reenters the full wish home only after a confirmed harvest.
              if (!harvest.confirmed) return;
              const latest = await read();
              if (latest) return { home: latest, reentered: true };
              return;
            }
          }
        }
      }
    }
    if (!blocked) return { home };
  });
  return !blocked;
}
