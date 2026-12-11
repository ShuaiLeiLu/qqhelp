import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import { experienceDay, experienceReply } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchOptionalInt64, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

interface RewardContext {
  cgi: Pick<CgiClient, 'callNC' | 'callNCOnce'>;
  active: () => boolean;
  onReward: (label: string, message: string) => void;
}

interface MagicClaim {
  action: 'NCMPMissionGift' | 'NCMPMissionBox' | 'NCMPPickUp' | 'NCMPVIPDayGift';
  params: Record<string, number>;
  label: string;
}

interface RewardResult {
  claimed: boolean;
  unresolved?: boolean;
  stopped?: CgiReply;
}

function interrupted(reply: CgiReply): boolean {
  return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
}

async function claimRewards(ctx: RewardContext, claims: Iterable<MagicClaim>): Promise<RewardResult> {
  let claimed = false;
  let unconfirmed: CgiReply | undefined;
  const unresolvedClaims = new Set<string>();
  for (const { action, params, label } of claims) {
    if (!ctx.active()) break;
    const claim = `${action}:${params.id ?? params.key ?? ''}:${params.ty ?? ''}`;
    if (unresolvedClaims.has(claim)) continue;
    const reply = await ctx.cgi.callNCOnce(action, params);
    if (interrupted(reply)) {
      return { claimed, unresolved: true, stopped: reply };
    }
    const code = (reply.data as Record<string, unknown> | null)?.ecode;
    const accepted = ranchTextIsZero(code);
    const result = accepted ? experienceReply(reply) : undefined;
    if (isRetryableError(reply.data) || ranchOptionalInt64(code) === undefined || (accepted && !result)) {
      unconfirmed ??= reply;
      unresolvedClaims.add(claim);
      continue;
    }
    if (!result) continue;
    claimed = true;
    if (!ctx.active()) break;
    const pickup = action === 'NCMPPickUp';
    const prefix = pickup ? '魔法池拾取奖励 ' : action === 'NCMPVIPDayGift' ? '领取魔法池贵族每日礼包：' : '魔法池每日任务领取奖励：';
    const gifts = Array.isArray(result.pkg) ? result.pkg.map(row => {
      const count = pickup ? ranchInventoryInt64(row?.num) : ranchRosterName(row?.num);
      return `${ranchRosterName(row?.name)}×${count} `;
    }).join('') : '';
    ctx.onReward(label, prefix + gifts);
  }
  return unconfirmed ? { claimed, unresolved: true, stopped: unconfirmed } : { claimed };
}

function* missionClaims(home: Record<string, unknown>): Generator<MagicClaim> {
  const completed = home.mission_complete_times_list;
  const received = home.mission_ex_times_list;
  if (Array.isArray(completed) && Array.isArray(received)) {
    for (let index = 0; index < completed.length; index++) {
      const count = ranchOptionalInt64(completed[index] === null ? 0 : completed[index]);
      const claimed = ranchOptionalInt64(received[index] === null ? 0 : received[index]);
      if (count === undefined || claimed === undefined || claimed < 0n || claimed >= count) continue;
      // 0x745779 compares the entire counters, then 0x7457ae and 0x7457d2 keep the low dwords for the loop.
      const after = Number(BigInt.asIntN(32, claimed));
      const through = Number(BigInt.asIntN(32, count));
      if (after < 0) continue;
      for (let next = after + 1; next <= through; next++) {
        const id = (Math.imul(index, 10) + next) | 0;
        if (id <= 0) break;
        yield { action: 'NCMPMissionGift', params: { id }, label: `魔法池任务奖励 #${id}` };
      }
    }
  }
  const score = ranchInventoryInt64(home.score);
  const boxes = ranchInventoryInt32(home.score_ex_flag);
  for (const id of [1, 2, 3]) {
    // 0x745dda takes the signed remainder before dividing by the tier's place value.
    const place = 10 ** (id - 1);
    const digit = Math.floor((boxes % (10 * place)) / place);
    if (score >= BigInt(id * 4) && digit <= 0) {
      yield { action: 'NCMPMissionBox', params: { id }, label: `魔法池积分宝箱 #${id}` };
    }
  }
}

/** 0x745644 awards the completed-but-unclaimed entries, then the three score tiers. */
export async function claimDesktopMagicMissions(ctx: RewardContext): Promise<RewardResult> {
  if (!ctx.active()) return { claimed: false };
  const page = await ctx.cgi.callNC('NCMPMissionHome', {});
  if (interrupted(page)) return { claimed: false, stopped: page };
  const data = experienceReply(page);
  return data && ranchTextIsZero(data.ecode) ? claimRewards(ctx, missionClaims(data)) : { claimed: false };
}

/** 0x72b844 reads victory history first and the remaining daily tools second. */
export async function claimDesktopMagicHistory(ctx: RewardContext, now: () => number): Promise<RewardResult> {
  if (!ctx.active()) return { claimed: false };
  const page = await ctx.cgi.callNC('NCMPHistory', {});
  if (interrupted(page)) return { claimed: false, stopped: page };
  const data = experienceReply(page);
  if (!data || !ranchTextIsZero(data.ecode)) return { claimed: false };
  return claimRewards(ctx, historyClaims(data, now));
}

function* historyClaims(data: Record<string, unknown>, now: () => number): Generator<MagicClaim> {
  const history = Array.isArray(data.history) ? data.history : [];
  const days = Array.isArray(data.mDay) ? data.mDay : [];
  for (const entry of history) {
    const key = ranchInventoryInt32(entry?.stamp);
    if (key > 0 && ranchInventoryInt64(entry?.limit) === 0n && ranchInventoryInt64(entry?.isVictory) === 1n) {
      yield { action: 'NCMPPickUp', params: { key, ty: 2 }, label: '魔法池拾取奖励' };
    }
  }
  for (const entry of days) {
    const key = ranchInventoryInt32(entry?.stamp);
    if (key <= 0 || ranchInventoryInt64(entry?.leftTool) <= 0n) continue;
    const seconds = now();
    const beforeEvening = new Date((seconds + 28_800) * 1000).getUTCHours() < 20;
    if (beforeEvening && experienceDay(key) === experienceDay(seconds)) continue;
    yield { action: 'NCMPPickUp', params: { key, ty: 1 }, label: '魔法池拾取奖励' };
  }
}

/** 0x72d4e0 is called by the farm login and daily reset paths. */
export async function claimDesktopMagicVip(ctx: RewardContext): Promise<RewardResult> {
  if (!ctx.active()) return { claimed: false };
  const page = await ctx.cgi.callNC('NCMPVIPHome', {});
  if (interrupted(page)) return { claimed: false, stopped: page };
  const data = experienceReply(page);
  if (!data || !ranchTextIsZero(data.ecode) || ranchInventoryInt64(data.drawday) !== 0n) return { claimed: false };
  return claimRewards(ctx, [{ action: 'NCMPVIPDayGift', params: {}, label: '魔法池会员日礼' }]);
}
