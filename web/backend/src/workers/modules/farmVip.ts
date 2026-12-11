import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import { experienceInteger as integer } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchOptionalInt64, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

type Row = Record<string, unknown>;

const vipLandCapacity = [0, 2, 3, 5, 6, 7, 8];

export function isLegacyVipLand(land: Row | undefined, separateVipSlots: boolean): boolean {
  return !separateVipSlots && (land?.vip === true || land?.isVip === true
    || (integer(land?.vip) ?? 0) > 0 || (integer(land?.isVip) ?? 0) > 0);
}

/** Preserve physical positions in full 30+8 snapshots; compact legacy lists enumerate VIP rows in order. */
function legacyVipPlots(lands: readonly unknown[]) {
  const numbered = lands.slice(30, 38).some((value) => isLegacyVipLand(row(value), false));
  const plots: Array<Row | undefined> = [];
  for (const [place, value] of (numbered ? lands.slice(30, 38) : lands.slice(0, 30)).entries()) {
    const land = row(value);
    if (!land || !isLegacyVipLand(land, false)) continue;
    const index = numbered ? place : plots.length;
    if (index >= 8) continue;
    plots[index] = { ...land, cropId: land.a, cropStatus: land.b, bitmap: land.bitmap2, harvestTimes: land.j,
      plantTime: land.plantTime ?? land.q };
  }
  return plots;
}

interface FarmVipContext {
  cgi: Pick<CgiClient, 'callNCOnce' | 'farmNewVipGift' | 'farmUpgradeVipLand'>;
  home: () => unknown;
  now: () => number;
  qq: string;
  upgradeEnabled: () => boolean;
  check: (reply: CgiReply) => boolean;
  note: (action: string, detail?: string) => void;
}

function row(value: unknown): Row | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Row;
}

/** 0x724158 checks the member expiration independently of the tier. */
export function activeFarmVipMember(home: Row | null | undefined, now: number): Row | undefined {
  const user = row(home?.user);
  const expiresAt = ranchInventoryInt64(user?.last_t);
  if (expiresAt > 0n && expiresAt > now) return user;
}

/** 0x6f7c84–0x6f7ce0 reads every newland entry and retains the original array position. */
function activeVipLands(home: Row, now: number): Array<Row | undefined> | undefined {
  if (activeFarmVipMember(home, now) && Array.isArray(home.newland)) return home.newland.map(row);
}

export function workingVipLands(home: Row, now: number): Array<Row | undefined> | undefined {
  if (Array.isArray(home.newland)) return activeVipLands(home, now);
  if (!Array.isArray(home.farmlandStatus)) return;
  const expiresAt = ranchOptionalInt64(row(home.user)?.last_t);
  if (expiresAt !== undefined && expiresAt > 0n && expiresAt <= now) return;
  const lands = legacyVipPlots(home.farmlandStatus);
  if (lands.length) return lands;
}

function success(reply: CgiReply): Row | undefined {
  const data = row(reply.data);
  if (reply.ok && !isRetryableError(data) && (reply.httpStatus === undefined || reply.httpStatus === 200)
    && ranchTextIsZero(data?.ecode)) return data;
}

function giftDetails(data: Row): string {
  if (!Array.isArray(data.pkg)) return '';
  const rewards = data.pkg.flatMap((value) => {
    const gift = row(value);
    if (!gift) return [];
    return [`${ranchRosterName(gift.name)}×${ranchRosterName(gift.num)} `];
  });
  return rewards.join('');
}

/** 0x724190 claims both new daily gifts and then visits the old tier gifts when needed. */
async function claimVipGifts(context: FarmVipContext): Promise<boolean> {
  let details = '';
  for (const id of [1, 2] as const) {
    const reply = await context.cgi.farmNewVipGift(id);
    if (!context.check(reply)) return false;
    const data = success(reply);
    if (data) {
      details += giftDetails(data);
      context.note(`领取VIP每日礼包成功：${details}`);
    }
  }

  const user = row(row(context.home())?.user);
  const tier = ranchInventoryInt32(user?.vip);
  const claimed = String(ranchInventoryInt32(user?.lv_gift));
  if (claimed.length === tier && /^1+$/.test(claimed)) return true;
  for (let id = 1; id <= tier; id++) {
    const reply = await context.cgi.callNCOnce('NewVIP', { id, uIdx: 0, uinY: context.qq, uinX: '' });
    if (!context.check(reply)) return false;
    // CgiClient sets rttMs for server replies, including rejected requests, but not for fetch exceptions.
    if (reply.rttMs !== undefined && !reply.raw.includes('已经领取')) {
      context.note(`领取VIP${id}礼包成功`);
    }
  }
  return true;
}

async function maintainVipLand(context: FarmVipContext): Promise<boolean> {
  const home = row(context.home());
  if (!home || !Array.isArray(home.newland)) return true;
  const tier = ranchInventoryInt32(row(home.user)?.vip);
  const missing = (vipLandCapacity[tier] ?? 0) - home.newland.length;
  const { cgi, check, note } = context;
  for (let index = 0; index < missing; index++) {
    const reply = await cgi.callNCOnce('OpenVIPLand', { id: 0, uIdx: 0, uinY: context.qq });
    if (!check(reply)) return false;
    if (success(reply)) note('扩建VIP土地成功');
    if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil) return false;
  }

  // 0x72c294 rechecks expiry and reads OpenVIPLand once before scanning the current slots.
  const currentHome = row(context.home());
  const lands = currentHome && activeVipLands(currentHome, context.now());
  if (!lands || !context.upgradeEnabled()) return true;
  for (const [index, land] of lands.entries()) {
    if (!land) continue;
    const level = ranchInventoryInt32(land.level);
    if (level < 0) continue;
    for (let next = level + 1; next <= 3; next++) {
      const reply = await cgi.farmUpgradeVipLand(index + 1);
      if (!check(reply)) return false;
      const data = success(reply);
      if (!data) return true;
      const levelText = ranchRosterName(data.level);
      // 0x72c442 adds one to the request id again when formatting the desktop log.
      note(`升级[V${index + 2}]号地到 ${levelText} 级`);
      // A missing level reads as zero in the desktop getter. Keep the original attempt bound.
      if (ranchInventoryInt64(data.level) >= 3n) break;
    }
  }
  return true;
}

export async function runFarmVipDaily(context: FarmVipContext): Promise<boolean> {
  if (!activeFarmVipMember(row(context.home()), context.now())) return true;
  if (!await claimVipGifts(context)) return false;
  return maintainVipLand(context);
}
