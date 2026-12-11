import type { FarmOptions } from '../../config.js';
import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import type { GameData } from '../../qq/gamedata.js';
import { experienceInteger as integer } from '../experience.js';
import { confirmedStallWrite, reconcileStallNpc, stallWriteData } from './xiaotanSales.js';
import { ranchTextIsZero } from './ranchInventoryFields.js';

function stallHomeData(reply: CgiReply): Record<string, unknown> | undefined {
  const data = stallWriteData(reply);
  if (data && ranchTextIsZero(data.ecode) && Array.isArray(data.shelf)) return data;
}

function declined(reply: CgiReply): boolean {
  const data = stallWriteData(reply);
  return !!data && !ranchTextIsZero(data.ecode);
}

interface StallUpgradeContext {
  cgi: Pick<CgiClient, 'callNCOnce' | 'cachedCropWarehouse' | 'getUserCrop' | 'getXiaotanIndex'>;
  gamedata: Pick<GameData, 'stallExperienceTarget'>;
  options: FarmOptions;
  qq: string;
  farmCoupon: () => bigint | undefined;
  now: () => number;
  check: (reply: CgiReply) => boolean;
  log: (message: string) => void;
  mayMaintain?: () => boolean;
  onHome?: (data: Record<string, unknown>) => void;
  npcPending?: Set<number>;
}

export async function prepareStall(ctx: StallUpgradeContext): Promise<Record<string, unknown> | undefined | false> {
  const { cgi, options, gamedata, check } = ctx;
  const readHome = async () => {
    const reply = await cgi.getXiaotanIndex(ctx.qq);
    if (!check(reply)) return false as const;
    const data = stallHomeData(reply);
    if (data) ctx.onHome?.(data);
    return data;
  };
  let home = await readHome();
  if (!home) return home;

  // 0x71a465 reads stall exp. The current entry supplies its threshold and the next entry must exist.
  const level = integer(home.level);
  const exp = integer(home.exp);
  if (level !== undefined && level > 0 && exp !== undefined) {
    const threshold = gamedata.stallExperienceTarget(level);
    if (threshold !== undefined && exp >= threshold && gamedata.stallExperienceTarget(level + 1) !== undefined) {
      const rank = await cgi.callNCOnce('NCXTLevelUp', {});
      if (!check(rank)) return false;
      if (confirmedStallWrite(rank)) ctx.log(`路边小摊已从 ${level} 级升至 ${level + 1} 级`);
      if (!declined(rank)) {
        home = await readHome();
        if (!home) return home;
      }
    }
  }

  if (ctx.mayMaintain?.() === false) return home;
  let npcWrite = false;
  if (!await reconcileStallNpc({ ...ctx, home, noteWrite: () => { npcWrite = true; } }, ctx.npcPending)) return false;
  if (npcWrite) {
    home = await readHome();
    if (!home) return home;
  }
  if (ctx.mayMaintain?.() === false) return home;

  // 0x71b033 only considers empty shelves. 0x71d180 reads both options by shelf index.
  const shelves = home.shelf as Array<Record<string, unknown> | null>;
  const upgrades = shelves.flatMap((row, shelf) => {
    const shelfLevel = integer(row?.level);
    const quality = integer(row?.quality);
    const rule = options.xtShelfSales?.[String(shelf + 1)];
    if (integer(row?.status) !== 0 || shelfLevel === undefined || shelfLevel < 0 || shelfLevel >= 30 || !(rule?.upgrade ?? options.xtLevelUpShelf)) return [];
    if (shelfLevel === 15 && (quality === undefined || quality < 0 || (quality === 0 && !(rule?.upgradeQuality ?? options.xtLevelUpQuality)))) return [];
    return [{ shelf, uppin: shelfLevel === 15 && quality === 0 ? 1 : 0, cost: (shelfLevel + 1) * 150 }];
  });
  if (upgrades.length === 0) return home;

  // 0x71d24c compares the price with the account coupon fields at +0x40/+0x44.
  const coupon = ctx.farmCoupon();
  if (coupon === undefined || coupon < 0n) return home;
  let balance = coupon;
  let refresh = false;
  for (const { shelf, uppin, cost } of upgrades) {
    if (ctx.mayMaintain?.() === false) break;
    if (BigInt(cost) > balance) continue;
    const upgraded = await cgi.callNCOnce('NCXTLevelUpShelf', { shelf, uppin });
    if (!check(upgraded)) return false;
    if (confirmedStallWrite(upgraded)) {
      balance -= BigInt(cost);
      refresh = true;
      ctx.log(`小摊货架 #${shelf + 1} ${uppin === 1 ? '品质' : '等级'}升级成功，点券-${cost}`);
    } else if (!declined(upgraded)) {
      // The balance and shelf level may have changed. Read the stall before performing other actions.
      refresh = true;
      break;
    }
  }
  return refresh ? readHome() : home;
}
