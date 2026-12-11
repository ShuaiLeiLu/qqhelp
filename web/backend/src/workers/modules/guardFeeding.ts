import type { FarmOptions } from '../../config.js';
import { desktopJsonKeyHash } from '../../qq/desktopJsonKey.js';
import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import type { MagicGuardFruit } from '../../qq/gamedata.js';
import { guardSnapshot, readMagicCropStock, readMagicRows, shownMagicGuards, type MagicGuardSnapshot } from './guardWash.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

interface GuardFeedingContext {
  cgi: Pick<CgiClient, 'callNC' | 'callNCOnce' | 'getMagicCrops'>;
  supplies?: { hero: CgiReply; crops: CgiReply };
  options: Pick<FarmOptions, 'mpAddFood' | 'mpUseTool' | 'mpToolTarget'>;
  home: Record<string, unknown>;
  tower?: boolean;
  catalog: ReadonlyMap<number, MagicGuardFruit>;
  active: () => boolean;
  onHeroes: (heroes: MagicGuardSnapshot[]) => void;
  heroName?: (id: number) => string;
  cropName?: (id: number) => string | undefined;
  onRead?: (heroes: MagicGuardSnapshot[]) => void;
  seen?: Set<string>;
  log: (message: string) => void;
  wait?: (milliseconds: number) => Promise<void>;
}

function interrupted(reply: CgiReply): boolean {
  return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil || isRetryableError(reply.data));
}

function missingStamina(guard: Record<string, unknown>): number {
  const capacity = ranchInventoryInt32(guard.physical);
  const stamina = ranchInventoryInt32(guard.leftPhysical);
  return stamina < capacity ? (capacity - stamina) | 0 : 0;
}

/** 0x7299fd handles stamina first, followed by the experience-fruit loop at 0x729b5d. */
export async function feedDesktopMagicGuards(ctx: GuardFeedingContext): Promise<CgiReply | undefined> {
  if (!Array.isArray(ctx.home.show) || !ctx.active()) return;
  const heroReply = ctx.supplies?.hero ?? await ctx.cgi.callNC('NCMPHero', {});
  if (!heroReply.ok || interrupted(heroReply) || !ranchTextIsZero((heroReply.data as Record<string, unknown> | null)?.ecode)) return heroReply;
  const heroes = readMagicRows(heroReply.data, 'hero');
  if (!heroes || !ctx.active()) return;
  // 0x735650 uses the first matching tower record. Repeated tower slots share that record.
  const visible = ctx.tower ? ctx.home.show.flatMap(value => {
    const index = ranchInventoryInt32(value);
    const hero = index && heroes.find(row => ranchInventoryInt32(row.heroIndex) === index);
    return hero ? [hero] : [];
  }) : shownMagicGuards(heroes, ctx.home.show).map(row => ({ ...row }));
  const snapshots = () => visible.map(row => guardSnapshot(row, ctx.heroName));
  ctx.onRead?.(snapshots());
  const guards = visible.filter(guard => ranchInventoryInt32(guard.heroIndex) > 0);
  if (!guards.length) return;
  const stockReply = ctx.supplies?.crops ?? await ctx.cgi.getMagicCrops();
  if (!ctx.active()) return;
  if (!stockReply.ok || interrupted(stockReply) || !ranchTextIsZero((stockReply.data as Record<string, unknown> | null)?.ecode)) return stockReply;
  const stockById = readMagicCropStock(readMagicRows(stockReply.data, 'crop') ?? [], 'crop_num');
  const fruit = Array.from(stockById).flatMap(([id, stock]) => {
    const config = ctx.catalog.get(id);
    const key = String(id);
    return stock > 0n && config ? [{ ...config, id, stock, key, hash: desktopJsonKeyHash(key) }] : [];
  }).sort((a, b) => b.hash - a.hash || Number(a.key > b.key) - Number(a.key < b.key));
  if (ctx.seen) {
    const snapshot = JSON.stringify([
      guards.map((guard) => [guard.heroIndex, guard.heroId, guard.heroLevel, guard.heroExp, guard.leftPhysical, guard.physical, guard.spriteLevel]),
      fruit.map(({ id, stock }) => [id, stock.toString()]),
    ]);
    if (ctx.seen.has(snapshot)) return;
    ctx.seen.add(snapshot);
  }
  const choose = (type: MagicGuardFruit['type'], maxGain: number) => {
    let best: (typeof fruit)[number] | undefined;
    for (const item of fruit) {
      if (item.type === type && item.stock > 0n && item.gain <= maxGain && item.gain >= (best?.gain ?? 1)
        && (type !== 1 || item.id < 14)) best = item;
    }
    return best;
  };
  const wait = ctx.wait ?? ((ms: number) => new Promise<void>((resolve) => setTimeout(resolve, ms)));
  const feed = async (guard: Record<string, unknown>, item: (typeof fruit)[number], quantity: number) => {
    const index = ranchInventoryInt32(guard.heroIndex);
    await wait(1000);
    if (!ctx.active()) return { cancelled: true } as const;
    const reply = await ctx.cgi.callNCOnce('NCMPAddFood', { index, id: item.id, num: quantity });
    if (!ctx.active()) return { cancelled: true } as const;
    const data = reply.data as Record<string, unknown> | null;
    if (interrupted(reply)) return { stopped: reply } as const;
    if (!ranchTextIsZero(data?.ecode)) {
      return ranchRosterName(data?.ecode) ? { rejected: true } as const : { stopped: reply } as const;
    }
    if (!reply.ok) return { stopped: reply } as const;
    item.stock -= BigInt(quantity);
    const fruitName = (ctx.cropName?.(item.id) ?? '').replaceAll('种子', '果实');
    const heroName = ctx.heroName?.(ranchInventoryInt32(guard.heroId)) ?? '';
    const receipt = `给守卫[${heroName}]使用${fruitName}×${quantity}`;
    if (item.type === 2) {
      const stamina = ranchInventoryInt32(data?.leftPhysical);
      guard.leftPhysical = stamina;
      ctx.log(`${receipt} 体力+${item.gain} 体力:${stamina}/${ranchInventoryInt32(guard.physical)}`);
    } else {
      const level = ranchInventoryInt32(data?.level);
      guard.heroLevel = level;
      guard.heroExp = ranchInventoryInt32(data?.heroExp);
      ctx.log(`${receipt} 经验+${item.gain} 等级:${level}`);
    }
    ctx.onHeroes(snapshots());
    return {};
  };

  if (ctx.options.mpAddFood) {
    for (const guard of guards) {
      while (ctx.active()) {
        const gap = missingStamina(guard);
        const item = choose(2, gap);
        if (!item) break;
        const needed = Math.floor(gap / item.gain);
        const result = await feed(guard, item, item.stock < needed ? Number(item.stock) : needed);
        if (result.cancelled || result.stopped) return result.stopped;
        if (result.rejected) break;
      }
    }
  }

  const direction = ctx.options.mpToolTarget.includes('最高') ? -1 : 1;
  // 0x729598 tests the level cap, then breaks level ties using current experience.
  while (ctx.options.mpUseTool && ctx.active()) {
    const item = choose(1, Infinity);
    if (!item) break;
    const eligible = guards.flatMap((guard) => {
      const level = ranchInventoryInt32(guard.heroLevel);
      const experience = ranchInventoryInt32(guard.heroExp);
      const sprites = Array.isArray(guard.spriteLevel)
        ? guard.spriteLevel.filter(value => ranchInventoryInt64(value) !== -1n).length : 0;
      return level < 30 + sprites * 5
        ? [{ guard, level, experience }] : [];
    });
    eligible.sort((a, b) => direction * (a.level - b.level || a.experience - b.experience));
    if (!eligible.length) break;
    const result = await feed(eligible[0].guard, item, 1);
    if (result.cancelled || result.stopped || result.rejected) return result.stopped;
  }
}
