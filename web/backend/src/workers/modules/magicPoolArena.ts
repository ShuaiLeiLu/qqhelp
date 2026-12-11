import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import { readMagicRows, shownMagicGuards } from './guardWash.js';
import { magicPoolCrystalOffers } from './magicPoolCrystalShop.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchRosterName } from './ranchInventoryFields.js';

export interface MagicPoolArenaStatus {
  crystals?: number;
  challenges?: number;
  refreshes?: number;
}

interface ArenaContext {
  cgi: Pick<CgiClient, 'callNC' | 'callNCOnce'>;
  pool: Record<string, unknown>;
  heroReply?: CgiReply;
  now: () => number;
  autoMatch: boolean;
  exchangeItems: readonly string[];
  heroName: (id: number) => string;
  active: () => boolean;
  onStatus: (data: MagicPoolArenaStatus) => void;
  onAction: (label: string, detail?: string) => void;
  onLog: (message: string) => void;
}

function slots(value: unknown): number[] | undefined {
  if (Array.isArray(value)) return value.map(ranchInventoryInt32);
}

function accountBlocked(reply?: CgiReply): boolean {
  return Boolean(reply?.authExpired || reply?.banUntil || reply?.freqCooldownUntil);
}

function interrupted(reply: CgiReply): boolean {
  return accountBlocked(reply) || isRetryableError(reply.data);
}

function arenaData(reply: CgiReply): Record<string, unknown> | undefined {
  if (reply.data && typeof reply.data === 'object' && !Array.isArray(reply.data)) return reply.data as Record<string, unknown>;
}

function ecode(reply: CgiReply): string | undefined {
  return ranchRosterName(arenaData(reply)?.ecode) || undefined;
}

function arenaSuccess(reply: CgiReply): Record<string, unknown> | undefined {
  if (reply.ok && ecode(reply) === '0') return arenaData(reply);
}

function rewardItems(value: unknown): string {
  return Array.isArray(value) ? value.map(row => `${ranchRosterName(row?.name)}×${ranchRosterName(row?.num)} `).join('') : '';
}

function gameDate(seconds: unknown): Date | undefined {
  const stamp = Number(ranchInventoryInt64(seconds));
  const date = new Date(stamp * 1000 + 28_800_000);
  return Number.isFinite(date.getTime()) ? date : undefined;
}

/** 0x72d6d0 reads the classic arena once for a working magic-pool homepage. */
export async function runDesktopMagicArena(ctx: ArenaContext): Promise<CgiReply | undefined> {
  if (!ctx.active()) return;
  const homeReply = await ctx.cgi.callNC('NCMPPKHome', {});
  if (interrupted(homeReply)) return homeReply;
  const home = arenaSuccess(homeReply);
  if (!home || !ctx.active()) return;
  let status: Required<MagicPoolArenaStatus> = {
    crystals: ranchInventoryInt32(home.vt853),
    challenges: ranchInventoryInt32(home.dayLeftPkNums),
    refreshes: ranchInventoryInt32(home.dayLeftRefreshNums),
  };
  ctx.onStatus(status);
  const updateStatus = (changes: MagicPoolArenaStatus) => {
    status = { ...status, ...changes };
    ctx.onStatus(status);
  };
  const rewards = await runArenaCalendarRewards(ctx, home, status.challenges);
  if (accountBlocked(rewards) || !ctx.active()) return rewards;
  const battle = await runArenaActivities({ ...ctx, onStatus: updateStatus }, home, status);
  if (accountBlocked(battle)) return battle;
  if (!ctx.active() || status.crystals < 100) return rewards ?? battle;
  const shop = await runCrystalShop({ ...ctx, onStatus: updateStatus });
  return accountBlocked(shop) ? shop : rewards ?? battle ?? shop;
}

/** 0x72d6d0 rechecks the farm calendar between the daily and monthly operations. */
async function runArenaCalendarRewards(ctx: ArenaContext, home: Record<string, unknown>, challenges: number): Promise<CgiReply | undefined> {
  const date = gameDate(ctx.now());
  const daily = gameDate(home.dayGiftStamp);
  if (!date || !daily || daily.toISOString().slice(0, 10) === date.toISOString().slice(0, 10)) return;

  const claim = async (action: 'NCMPPKDayGift' | 'NCMPPKMonthGift', label: string): Promise<CgiReply | undefined> => {
    if (!ctx.active()) return;
    const reply = await ctx.cgi.callNCOnce(action, {});
    if (interrupted(reply) || ecode(reply) === undefined) return reply;
    const result = arenaSuccess(reply);
    if (result && ctx.active()) ctx.onAction(`${label}：${rewardItems(result.pkg)}`);
  };

  const dailyReply = challenges <= 0 ? await claim('NCMPPKDayGift', '魔法竞技场每日奖励') : undefined;
  if (accountBlocked(dailyReply) || !ctx.active()) return dailyReply;
  const monthly = gameDate(home.monthGiftStamp);
  const current = gameDate(ctx.now());
  if (current && monthly && monthly.getUTCMonth() !== current.getUTCMonth()) {
    const monthlyReply = await claim('NCMPPKMonthGift', '魔法竞技场上月奖励');
    return accountBlocked(monthlyReply) ? monthlyReply : dailyReply ?? monthlyReply;
  }
  return dailyReply;
}

async function runArenaActivities(ctx: ArenaContext, home: Record<string, unknown>,
  { challenges, refreshes }: Required<MagicPoolArenaStatus>): Promise<CgiReply | undefined> {
  const date = gameDate(ctx.now());
  // 0x72d69c uses Delphi's Monday-based DayOfTheWeek, where 4 is Thursday.
  if (!date || (date.getUTCDay() === 4 && date.getUTCHours() < 12) || !ctx.active()) return;
  const arenaRoster = slots(home.show);
  if (!arenaRoster) return;

  const poolRoster = ctx.pool.show;
  const team = slots(ctx.pool.teamshow);
  if (arenaRoster.includes(0) && Array.isArray(poolRoster) && poolRoster.some(id => ranchInventoryInt64(id) > 0n) && team) {
    const guards = ctx.heroReply ?? await ctx.cgi.callNC('NCMPHero', {});
    if (interrupted(guards)) return guards;
    const rows = readMagicRows(arenaSuccess(guards), 'hero');
    const occupied = new Set([...arenaRoster, ...team]);
    const candidates = shownMagicGuards(rows ?? [], poolRoster).flatMap(row => {
      const id = ranchInventoryInt32(row.heroIndex);
      const attack = ranchInventoryInt32(row.attack);
      return attack > 0 ? [{ id, attack, heroId: ranchInventoryInt32(row.heroId) }] : [];
    }).sort((a, b) => b.attack - a.attack);
    for (const index of arenaRoster) {
      if (index !== 0) continue;
      const guard = candidates.find(candidate => !occupied.has(candidate.id));
      if (!guard || guard.id === -1 || !ctx.active()) break;
      const reply = await ctx.cgi.callNCOnce('NCMPPKPutOnHeros', { index: guard.id, cmd: 'up' });
      if (interrupted(reply) || ecode(reply) === undefined) return reply;
      if (ecode(reply) !== '0') continue;
      if (!arenaSuccess(reply)) return reply;
      occupied.add(guard.id);
      if (ctx.active()) ctx.onAction(`魔法竞技场上阵：${ctx.heroName(guard.heroId)}`);
    }
  }

  const opponent = ranchInventoryInt64(home.finduin);
  if (!ctx.active() || !ctx.autoMatch || challenges <= 0) return;
  let remainingRefreshes = refreshes;
  // 0x72e80c requests id=2 only after a definite id=1 rejection and with free refreshes remaining.
  const match = async (): Promise<{ found: boolean; stopped?: CgiReply }> => {
    for (const id of [1, 2]) {
      if (!ctx.active() || (id === 2 && remainingRefreshes <= 0)) break;
      const reply = await ctx.cgi.callNCOnce('NCMPPKMatchPK', { id });
      if (interrupted(reply) || ecode(reply) === undefined) return { found: false, stopped: reply };
      if (ecode(reply) !== '0') continue;
      const result = arenaSuccess(reply);
      if (!result || !ctx.active()) return { found: false, stopped: reply };
      if (id === 2) {
        remainingRefreshes--;
        ctx.onStatus({ refreshes: remainingRefreshes });
      }
      const found = ranchInventoryInt64(result.zhanli) > 0n;
      if (found) ctx.onAction('魔法竞技场匹配成功');
      else if (id === 2) ctx.onLog('魔法竞技场匹配失败');
      return { found };
    }
    return { found: false };
  };
  if (opponent === 0n) {
    const matched = await match();
    if (!matched.found || !ctx.active()) return matched.stopped;
  }
  const battle = await ctx.cgi.callNCOnce('NCMPPKDoPK', {});
  if (interrupted(battle) || ecode(battle) === undefined) return battle;
  if (!ctx.active()) return;
  if (ecode(battle) !== '0') return (await match()).stopped;
  const result = arenaSuccess(battle);
  if (!result) return;
  const remaining = challenges - 1;
  ctx.onStatus({ challenges: remaining, refreshes: remainingRefreshes });
  const win = Boolean(result.isSucc);
  ctx.onAction(`魔法竞技场挑战：${win ? '成功' : '失败'} 剩余挑战次数：${remaining}`);
}

/** 0x73135c uses the current shop wallet, then 0x7303f8 replaces it after each exchange. */
async function runCrystalShop(ctx: ArenaContext): Promise<CgiReply | undefined> {
  const page = await ctx.cgi.callNC('NCMPPKExchangeHome', {});
  if (interrupted(page)) return page;
  const shop = arenaSuccess(page);
  if (!shop || !ctx.active()) return;
  let balance = ranchInventoryInt32(shop.vt853);
  ctx.onStatus({ crystals: balance });
  for (const offer of magicPoolCrystalOffers(shop, ctx.exchangeItems)) {
    if (!ctx.active()) return;
    if (balance < offer.price) continue;
    const reply = await ctx.cgi.callNCOnce('NCMPPKExchange', { id: offer.id });
    if (interrupted(reply) || ecode(reply) === undefined) return reply;
    if (ecode(reply) !== '0') continue;
    const result = arenaSuccess(reply);
    if (!result) return reply;
    if (!ctx.active()) return;
    const received = rewardItems(result.pkg);
    const spent = BigInt.asIntN(64, BigInt(balance) - ranchInventoryInt64(result.vt853));
    ctx.onAction(`魔法竞技场晶石兑换：${received} 挑战晶石-${spent} 剩余晶石：${ranchRosterName(result.vt853)}`);
    balance = ranchInventoryInt32(result.vt853);
    ctx.onStatus({ crystals: balance });
  }
}
