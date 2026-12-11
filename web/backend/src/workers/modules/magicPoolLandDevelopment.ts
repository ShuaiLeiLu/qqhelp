import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import type { GameData } from '../../qq/gamedata.js';
import { ranchInventoryInt32, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

const openingPrices = [
  0, 5000, 8000, 12000, 16000, 20000, 25000, 30000, 35000,
  41000, 47000, 53000, 60000, 67000, 74000, 81000, 88000, 95000,
  103000, 112000, 122000, 133000, 145000, 158000, 172000, 187000, 203000,
  220000, 238000, 257000, 277000, 298000, 320000, 343000, 367000, 392000,
];

const thirdTierBottles = [
  1000, 1100, 1200, 1300, 1400, 1500, 1700, 1900, 2100,
  2300, 2500, 2700, 3000, 3300, 3600, 3900, 4200, 4500,
];

interface DevelopmentContext {
  cgi: Pick<CgiClient, 'callNCOnce'>;
  active: () => boolean;
  onAction: (label: string, detail: string) => void;
}

interface OpeningContext extends DevelopmentContext {
  catalog: Pick<GameData, 'magicPoolLandCount'>;
  coupon: () => bigint;
  attempted: Set<number>;
}

function interrupted(reply: CgiReply): boolean {
  return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
}

function confirmed(reply: CgiReply): Record<string, unknown> | undefined {
  if (!reply.ok || interrupted(reply) || isRetryableError(reply.data)) return;
  const data = reply.data as Record<string, unknown> | null;
  if (data && ranchTextIsZero(data.ecode)) return data;
}

/** 0x72627b–0x726532 use the total upgrade slots of each 18-plot group. */
function canUpgrade(home: Record<string, unknown>, levelKey: 'landlevel2' | 'landlevel'): boolean {
  const level = ranchInventoryInt32(home[levelKey]);
  const bottles = ranchInventoryInt32(home.vt2464);
  if (level < 0 || level >= 54) return false;
  if (level < 18) return bottles >= 100 + 10 * level;

  const threeColor = ranchInventoryInt32(home.vt2173);
  if (level < 36) {
    const step = level - 18;
    return bottles >= 300 + 30 * step && threeColor >= 50 * (step + 1);
  }
  const step = level - 36;
  const sevenColor = ranchInventoryInt32(home.vt2174);
  return bottles >= thirdTierBottles[step] && threeColor >= 100 * (step + 1)
    && sevenColor >= 50 * (step + 1);
}

export async function upgradeDesktopMagicLands(ctx: DevelopmentContext, first: CgiReply): Promise<CgiReply> {
  const home = confirmed(first);
  if (!home) return first;
  for (const [type, key] of [[2, 'landlevel2'], [1, 'landlevel']] as const) {
    if (!ctx.active()) break;
    if (!canUpgrade(home, key)) continue;
    const reply = await ctx.cgi.callNCOnce('NCPMUpgradeLand', { type });
    if (interrupted(reply) || !ctx.active()) return reply;
    if (confirmed(reply)) ctx.onAction('升级魔法土地', '魔法土地升级成功');
  }
  return first;
}

/** 0x7298c0 starts at the land array length plus one, then 0x726a34 checks the exact slot price. */
export async function openDesktopMagicLands(ctx: OpeningContext, first: CgiReply): Promise<{ opened: boolean; stopped?: CgiReply }> {
  const home = confirmed(first);
  const level = ranchInventoryInt32(home?.level);
  if (!Array.isArray(home?.land) || level < 1) return { opened: false };
  const capacity = level >= 15 ? 36 : ctx.catalog.magicPoolLandCount(level);
  let opened = false;
  for (let id = home.land.length + 1; id <= Math.min(capacity ?? 0, openingPrices.length) && ctx.active(); id++) {
    if (ctx.attempted.has(id)) continue;
    const price = openingPrices[id - 1];
    if (BigInt(price) > ctx.coupon()) continue;
    const reply = await ctx.cgi.callNCOnce('NCMPOpenLand', { id, type: 1 });
    if (!ctx.active()) return { opened };
    if (interrupted(reply)) return { opened, stopped: reply };
    if (!confirmed(reply)) {
      const data = reply.data as Record<string, unknown> | null;
      const code = ranchRosterName(data?.ecode);
      if (!code || code === '0' || isRetryableError(data)) ctx.attempted.add(id);
      continue;
    }
    ctx.attempted.add(id);
    opened = true;
    ctx.onAction('开垦魔法土地', `魔法池开[${id}]号地成功 点券-${price}`);
  }
  return { opened };
}
