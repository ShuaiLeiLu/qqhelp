import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import { experienceReply } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchOptionalInt32, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

export type GuardWashMode = 'any' | 'all';

export interface MagicGuardSnapshot {
  index: number;
  heroId: number;
  name: string;
  level: number;
  attack: number;
  attackCanAdd: number;
  defend: number;
  defendCanAdd: number;
  physical: number;
  leftPhysical: number;
  physicalCanAdd: number;
}

interface GuardWashContext {
  cgi: Pick<CgiClient, 'callNC' | 'callNCOnce' | 'getMagicCrops'>;
  active: () => boolean;
  cropType: (id: number) => number | undefined;
  cropName?: (id: number) => string | undefined;
  heroName?: (id: number) => string;
  cachedShow: () => unknown;
  readHome: () => Promise<CgiReply | undefined>;
  updateHeroes: (heroes: MagicGuardSnapshot[]) => void;
  onAuthExpired: (reason: string) => void;
  log: (message: string) => void;
  wait?: (milliseconds: number) => Promise<void>;
}

interface WashState {
  heroes: MagicGuardSnapshot[];
  guard: MagicGuardSnapshot;
  fruit: Map<number, bigint>;
}

type WashRead = { state: WashState } | { message: string };

interface WashAttempt {
  guard: MagicGuardSnapshot;
  fruitId: number;
  stock: bigint;
}

const FRUIT_PER_ROUND = 50;
const MIN_SELECTABLE_FRUIT = 5n;
const HERO_MAX_LEVEL = 30;
const SESSION_CHANGED = '账号会话已变化，请同步后重新选择守卫';

export function readMagicRows(data: unknown, key: 'hero' | 'crop'): Record<string, unknown>[] | null {
  if (!data || typeof data !== 'object') return null;
  const value = (data as Record<string, unknown>)[key];
  return Array.isArray(value)
    ? value.filter((row): row is Record<string, unknown> => Boolean(row && typeof row === 'object' && !Array.isArray(row)))
    : null;
}

export function readMagicCropStock(rows: readonly Record<string, unknown>[], field: 'crop_num' | 'seed_num'): Map<number, bigint> {
  const stock = new Map<number, bigint>();
  for (const crop of rows) {
    // 0x72b4f3 stores the text key used by the catalog and stock accessors.
    const key = ranchRosterName(crop.crop_id);
    const id = ranchInventoryInt32(key);
    if (id > 0 && String(id) === key) stock.set(id, ranchInventoryInt64(crop[field]));
  }
  return stock;
}

export function guardSnapshot(row: Record<string, unknown>, heroName?: (id: number) => string): MagicGuardSnapshot {
  const heroId = ranchInventoryInt32(row.heroId);
  const level = ranchInventoryInt32(row.heroLevel);
  const name = heroName?.(heroId) ?? '';
  return {
    index: ranchInventoryInt32(row.heroIndex),
    heroId,
    name: `${name} (Lv.${level})`,
    level,
    attack: ranchInventoryInt32(row.attack),
    attackCanAdd: ranchInventoryInt32(row.attackCanAdd),
    defend: ranchInventoryInt32(row.defend),
    defendCanAdd: ranchInventoryInt32(row.defendCanAdd),
    physical: ranchInventoryInt32(row.physical),
    leftPhysical: ranchInventoryInt32(row.leftPhysical),
    physicalCanAdd: ranchInventoryInt32(row.physicalCanAdd),
  };
}

/** 0x7276a6–0x7276e3 matches show slots to heroIndex before populating the displayed roster. */
export function shownMagicGuards(heroes: readonly Record<string, unknown>[], show: readonly unknown[]): Record<string, unknown>[] {
  return show.flatMap((value) => {
    const index = ranchInventoryInt64(value);
    if (index <= 0n) return [];
    return heroes.filter(row => ranchInventoryInt64(row.heroIndex) === index);
  });
}

export function readMagicGuardSnapshots(data: unknown, show: unknown, heroName?: (id: number) => string): MagicGuardSnapshot[] | null {
  const rows = readMagicRows(data, 'hero');
  return rows && Array.isArray(show) ? shownMagicGuards(rows, show).map(row => guardSnapshot(row, heroName)) : null;
}

function remaining(guard: MagicGuardSnapshot): [number, number, number] {
  return [guard.attackCanAdd, guard.defendCanAdd, guard.physicalCanAdd];
}

function sameWashAttributes(left: MagicGuardSnapshot, right: MagicGuardSnapshot): boolean {
  return left.attack === right.attack && left.defend === right.defend && left.physical === right.physical
    && left.attackCanAdd === right.attackCanAdd && left.defendCanAdd === right.defendCanAdd
    && left.physicalCanAdd === right.physicalCanAdd;
}

function reached(guard: MagicGuardSnapshot, mode: GuardWashMode): boolean {
  const [attack, defend, physical] = remaining(guard);
  return mode === 'any' ? attack === 0 || defend === 0 || physical === 0 : ((attack + defend + physical) | 0) <= 0;
}

function replyDetail(reply: CgiReply | null): string {
  const data = reply?.data as Record<string, unknown> | undefined;
  const message = [data?.direction, data?.errorContent, reply?.message].find(
    (value) => typeof value === 'string' && value.trim() && value !== 'ok',
  );
  return String(message || '未取得有效响应');
}

function replyError(reply: CgiReply | null, label: string, ctx: GuardWashContext): string {
  if (reply?.authExpired) ctx.onAuthExpired(reply.message);
  return `${label}失败：${replyDetail(reply)}`;
}

function interrupted(reply: CgiReply): boolean {
  return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
}

async function readWashState(
  ctx: GuardWashContext,
  index: number,
  expectedHeroId: number | undefined,
  refreshHome: boolean,
  heroRow?: number,
): Promise<WashRead> {
  if (!ctx.active()) return { message: SESSION_CHANGED };
  let show = ctx.cachedShow();
  if (refreshHome || !Array.isArray(show)) {
    // 0x726050 先读魔法池首页，再由 0x727498、0x72b380 读守卫与果实库存。
    const home = await ctx.readHome().catch(() => undefined);
    if (!ctx.active()) return { message: SESSION_CHANGED };
    if (!home || interrupted(home) || isRetryableError(home.data)) return { message: replyError(home ?? null, '读取魔法池首页', ctx) };
    const opened = experienceReply(home);
    if (!opened) return { message: replyError(home, '读取魔法池首页', ctx) };
    show = opened.show;
  }
  if (!Array.isArray(show)) return { message: '读取魔法池首页失败：响应缺少出战守卫列表' };
  const heroReply = await ctx.cgi.callNC('NCMPHero', {}).catch(() => null);
  if (!ctx.active()) return { message: SESSION_CHANGED };
  if (!successfulWashReply(heroReply)) return { message: replyError(heroReply, '读取守卫', ctx) };
  const roster = readMagicRows(heroReply.data, 'hero');
  if (!roster) return { message: '读取守卫失败：响应缺少有效守卫列表' };
  const records = shownMagicGuards(roster, show);
  const heroes = records.map(row => guardSnapshot(row, ctx.heroName));
  const matched = heroRow ?? heroes.findIndex(hero => hero.index === index
    && (expectedHeroId === undefined || hero.heroId === expectedHeroId));
  const guard = heroes[matched];
  if (!guard || guard.index !== index || guard.heroId <= 0
      || (expectedHeroId !== undefined && guard.heroId !== expectedHeroId)) {
    ctx.updateHeroes(heroes);
    return { message: '选中的守卫已变化，请同步后重新选择' };
  }
  const record = records[matched];
  const required = [
    record.heroId, record.heroLevel, record.attack, record.defend, record.physical,
    record.attackCanAdd, record.defendCanAdd, record.physicalCanAdd,
  ];
  if (guard.level <= 0 || required.some((value) => ranchOptionalInt32(value) === undefined)) {
    return { message: '读取守卫失败：响应缺少等级或洗练属性' };
  }
  ctx.updateHeroes(heroes);
  const cropReply = await ctx.cgi.getMagicCrops().catch(() => null);
  if (!ctx.active()) return { message: SESSION_CHANGED };
  if (!successfulWashReply(cropReply)) return { message: replyError(cropReply, '读取洗练果库存', ctx) };
  const crops = readMagicRows(cropReply.data, 'crop');
  if (!crops) return { message: '读取洗练果库存失败：响应缺少有效果实列表' };
  const fruit = readMagicCropStock(crops, 'crop_num');
  for (const id of fruit.keys()) if (ctx.cropType(id) !== 3) fruit.delete(id);
  return { state: { heroes, guard, fruit } };
}

function successfulWashReply(reply: CgiReply | null): reply is CgiReply & { data: Record<string, unknown> } {
  return !!(reply?.ok && !interrupted(reply) && reply.data && typeof reply.data === 'object'
    && !isRetryableError(reply.data) && ranchTextIsZero((reply.data as Record<string, unknown>).ecode));
}

function validWashDelta(value: unknown): boolean {
  if (value === undefined || value === null) return true;
  if (typeof value === 'number') return Number.isFinite(value);
  if (typeof value === 'string') return /^[+-]?(?:\d+|\$[0-9a-f]+|0x[0-9a-f]+)$/i.test(value.trim());
  return false;
}

function describeUnconfirmed(attempt: WashAttempt, state: WashState, mode: GuardWashMode): string {
  const stock = state.fruit.get(attempt.fruitId);
  const fruit = `洗练果 #${attempt.fruitId}`;
  const inventory = stock === undefined ? `回读库存中未列出${fruit}`
    : stock === attempt.stock ? `回读${fruit} 库存仍为 ${stock}`
    : `回读${fruit} 库存由 ${attempt.stock} 变为 ${stock}`;
  const attributes = reached(state.guard, mode)
    ? '回读已达到所选洗练条件'
    : sameWashAttributes(attempt.guard, state.guard)
      ? '回读守卫属性未变化'
      : '回读守卫属性已变化，尚未达到所选条件';
  return `${attributes}，${inventory}`;
}

export async function washGuard(
  ctx: GuardWashContext,
  index: number,
  expectedHeroId: number | undefined,
  mode: GuardWashMode,
  heroRow?: number,
): Promise<{ ok: boolean; message: string }> {
  if (!Number.isSafeInteger(index) || index <= 0) return { ok: false, message: '请先选择守卫' };
  const initial = await readWashState(ctx, index, expectedHeroId, false, heroRow);
  if ('message' in initial) return { ok: false, message: initial.message };
  let state = initial.state;
  const heroId = state.guard.heroId;
  if (state.guard.level < HERO_MAX_LEVEL && (mode === 'all' || reached(state.guard, 'any'))) {
    return {
      ok: false,
      message: mode === 'all' ? '守卫未达到 30 级，无法使用全部洗练' : '守卫已有一项为 0，未再洗练',
    };
  }

  const wait = ctx.wait ?? ((milliseconds: number) => new Promise<void>((resolve) => setTimeout(resolve, milliseconds)));
  let rounds = 0;
  let repeat: boolean;
  let problem = '';
  let attempted: WashAttempt | undefined;
  let acknowledged: WashAttempt | undefined;
  do {
    repeat = false;
    while (!reached(state.guard, mode)) {
      let fruitId = 0;
      for (const [id, count] of state.fruit) {
        if (id > fruitId && count >= MIN_SELECTABLE_FRUIT) fruitId = id;
      }
      if (fruitId === 0) {
        problem = '没有足够的洗练果';
        break;
      }
      const stock = state.fruit.get(fruitId) ?? 0n;
      const attempt = { guard: state.guard, fruitId, stock };
      const previous = remaining(state.guard);
      const minimum = Math.min(...previous);
      await wait(1000);
      if (!ctx.active()) return { ok: false, message: SESSION_CHANGED };
      const reply = await ctx.cgi.callNCOnce('NCMPAddFood', { index, id: fruitId, num: FRUIT_PER_ROUND }).catch(() => null);
      if (!ctx.active()) return { ok: false, message: SESSION_CHANGED };
      if (reply && interrupted(reply)) {
        const message = replyError(reply, '守卫洗练', ctx);
        return { ok: false, message: rounds ? `已确认 ${rounds} 轮洗练。${message}` : message };
      }
      const rawData = reply?.data && typeof reply.data === 'object' ? (reply.data as Record<string, unknown>) : undefined;
      const deltaValid = rawData
        ? [rawData.addAttack, rawData.addDefend, rawData.addPhysical].every(validWashDelta)
        : false;
      if (!successfulWashReply(reply) || !deltaValid) {
        const code = ranchRosterName(rawData?.ecode);
        if (code !== '' && code !== '0' && !isRetryableError(reply?.data)) {
          problem = replyError(reply, '守卫洗练', ctx);
        } else {
          attempted = attempt;
          problem = `洗练回包待确认（${replyDetail(reply)}）`;
        }
        break;
      }
      rounds++;
      acknowledged = attempt;
      state.fruit.set(fruitId, stock - BigInt(FRUIT_PER_ROUND));
      const fields = [reply.data.addAttack, reply.data.addDefend, reply.data.addPhysical];
      const delta = fields.map(ranchInventoryInt64);
      const [attack, defend, physical] = delta.map(value => Number(BigInt.asIntN(32, value)));
      const guard = {
        ...state.guard,
        attack: (state.guard.attack + attack) | 0,
        defend: (state.guard.defend + defend) | 0,
        physical: (state.guard.physical + physical) | 0,
        attackCanAdd: (state.guard.attackCanAdd - attack) | 0,
        defendCanAdd: (state.guard.defendCanAdd - defend) | 0,
        physicalCanAdd: (state.guard.physicalCanAdd - physical) | 0,
      };
      state.heroes = state.heroes.map(hero => hero === state.guard ? guard : hero);
      state.guard = guard;
      ctx.updateHeroes(state.heroes);
      const [attackText, defendText, physicalText] = fields.map((value, i) => `${delta[i] < 0n ? '' : '+'}${ranchRosterName(value)}`);
      const fruitName = (ctx.cropName?.(fruitId) ?? '').replaceAll('种子', '果实');
      ctx.log(`给守卫[${ctx.heroName?.(heroId) ?? ''}]使用${fruitName}×${FRUIT_PER_ROUND} 攻击力${attackText}(${guard.attackCanAdd}) 防御力${defendText}(${guard.defendCanAdd}) 体力${physicalText}(${guard.physicalCanAdd})`);

      // 0x725555 sets the menu's repeat flag when a minimum attribute gained zero.
      repeat = delta.every(change => change === 0n) || delta.some((change, i) => change === 0n && previous[i] === minimum);
      if (repeat) break;
    }

    // 0x76f12f / 0x76f271 refresh after every pass, then check only the repeat flag.
    const refreshed = await readWashState(ctx, index, heroId, true, heroRow);
    if ('message' in refreshed) {
      problem = [problem, refreshed.message].filter(Boolean).join('。');
      break;
    }
    state = refreshed.state;
    if (attempted) {
      const note = describeUnconfirmed(attempted, state, mode);
      const confirmed = rounds ? `已确认 ${rounds} 轮洗练。` : '';
      return { ok: reached(state.guard, mode), message: `${confirmed}${problem}。${note}` };
    }
  } while (repeat);
  const completed = !problem && reached(state.guard, mode);
  if (completed) {
    const stock = acknowledged && state.fruit.get(acknowledged.fruitId);
    const note = acknowledged && stock === acknowledged.stock
      ? `。回读洗练果 #${acknowledged.fruitId} 库存仍为 ${stock}` : '';
    return { ok: true, message: rounds ? `洗练完成，共 ${rounds} 轮${note}` : '已达到所选洗练条件' };
  }
  const message = problem || (acknowledged && sameWashAttributes(acknowledged.guard, state.guard)
    ? '回读仍为本轮提交前的守卫属性，尚未达到所选条件'
    : '读回的守卫状态尚未达到所选洗练条件');
  return { ok: false, message: rounds ? `已确认 ${rounds} 轮洗练。${message}` : message };
}
