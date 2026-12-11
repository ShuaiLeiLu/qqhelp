import { SaxesParser } from 'saxes';
import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { experienceInteger as integer } from '../experience.js';
import { ranchInt32Text, ranchInventoryInt32, ranchInventoryInt64, ranchInventoryText, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

interface SigninContext {
  cgi: Pick<CgiClient, 'callNC' | 'callNCOnce' | 'callMC' | 'callMCOnce'>;
  check: (reply: CgiReply) => boolean;
  note: (action: string, detail?: string) => void;
}

export interface RanchSigninCatalog {
  rewards?: Map<number, string>;
}

function responseFields(reply: CgiReply): Record<string, unknown> | undefined {
  if (!reply.ok || !reply.data || typeof reply.data !== 'object' || Array.isArray(reply.data)) return;
  return reply.data as Record<string, unknown>;
}

function confirmed(reply: CgiReply, field: 'code' | 'ecode', success: number): Record<string, unknown> | undefined {
  const data = responseFields(reply);
  if (!data) return;
  const value = data[field];
  if (integer(value) === success || (success === 1 && value === true)) return data;
}

// 0x7096f6 / 0x6ba4a0 share these inclusive ranges and default case.
function monthReward(days: unknown): number {
  const count = integer(days) ?? 0;
  const tier = [3, 6, 11, 17, 24].findIndex((lastDay) => count <= lastDay);
  return count < 2 || tier === -1 ? 6 : tier + 1;
}

export async function runMonthlySignin(context: SigninContext, domain: 'farm' | 'ranch'): Promise<boolean> {
  if (domain === 'ranch') return runRanchMonthlySignin(context);
  const { cgi, check, note } = context;
  const drawn = new Set<number>();
  const draw = async (data: Record<string, unknown>): Promise<boolean> => {
    if ((integer(data.can_draw) ?? 0) <= 0) return true;
    const id = monthReward(data.month_days);
    if (drawn.has(id)) return true;
    drawn.add(id);
    const reward = await cgi.callNCOnce('SignDraw', { id });
    if (!check(reward)) return false;
    if (confirmed(reward, 'code', 1)) note('农场月签领奖', `第 ${id} 档`);
    return true;
  };

  const reply = await cgi.callNC('SignHome');
  if (!check(reply)) return false;
  const home = confirmed(reply, 'code', 1);
  if (!home) return true;
  if (integer(home.today_signin) === 0) {
    const signin = await cgi.callNCOnce('SignDay', {});
    if (!check(signin)) return false;
    const current = confirmed(signin, 'code', 1);
    if (current) {
      note('农场每日签到', `本月累计 ${integer(current.month_days) ?? 0} 天`);
      if (!await draw(current)) return false;
    }
  }
  return draw(home);
}

function ranchSigninReceipt(reply: CgiReply): Record<string, unknown> | undefined {
  if (reply.ranchWriteReturned === false || reply.notFriend || (reply.httpStatus ?? 200) !== 200 || reply.message === '请重新登录') return;
  if (reply.data && typeof reply.data === 'object' && !Array.isArray(reply.data)) return reply.data as Record<string, unknown>;
  if (reply.ranchWriteReturned || reply.ranchRewardReadReturned || reply.ok) return {};
}

function ranchMonthlyState(reply: CgiReply): Record<string, unknown> | undefined {
  const data = ranchSigninReceipt(reply);
  if (data?.code) return data;
}

async function runRanchMonthlySignin({ cgi, check, note }: SigninContext): Promise<boolean> {
  const draw = async (data: Record<string, unknown>): Promise<boolean> => {
    if (ranchInventoryInt64(data.can_draw) <= 0n) return true;
    const id = monthReward(ranchInventoryInt32(data.month_days));
    const reward = await cgi.callMC('SignDrawMC', { id });
    if (!check(reward)) return false;
    if (ranchMonthlyState(reward)) note('牧场月签领奖', `第 ${id} 档`);
    return true;
  };

  const reply = await cgi.callMC('SignHomeMC');
  if (!check(reply)) return false;
  const home = ranchMonthlyState(reply);
  if (!home) return true;
  if (ranchTextIsZero(home.today_signin)) {
    const signin = await cgi.callMC('SignDayMC', {});
    if (!check(signin)) return false;
    const current = ranchMonthlyState(signin);
    if (current) {
      note('牧场每日签到', `本月累计 ${ranchRosterName(current.month_days)} 天`);
      if (!await draw(current)) return false;
    }
  }
  // 0x6ba4a0 uses the original home reply again after the separate sign-in handler.
  return draw(home);
}

/** Return gift at 0x766901 / 0x73278d. */
export async function claimFarmReturnGift(context: SigninContext): Promise<boolean> {
  const { cgi, check, note } = context;
  const reply = await cgi.callNC('BeforeSign', { v: 1 });
  if (!check(reply)) return false;
  const welcome = confirmed(reply, 'code', 1);
  if (welcome && (integer(welcome.timespan) ?? 0) > 0) {
    const gift = await cgi.callNCOnce('NCComeBack', {});
    if (!check(gift)) return false;
    if (confirmed(gift, 'ecode', 0)) note('领取农场回归礼包', `离线 ${integer(welcome.timespan)} 天`);
  }
  return true;
}

/** 0x6a772a reads the XML sent in singin_data. The first gift and item describe each reward ID. */
function readClassicSigninRewards(xml: unknown): Map<number, string> | undefined {
  if (typeof xml !== 'string' || !xml.trim()) return;
  const rewards = new Map<number, string>();
  const parser = new SaxesParser();
  let depth = 0;
  let reward: { id: number; foundGift: boolean; inGift: boolean; foundItem: boolean } | undefined;
  parser.on('opentag', ({ name, attributes }) => {
    depth++;
    if (depth === 2) {
      const id = integer(attributes.id?.trim());
      reward = id !== undefined && id > 0 && id <= 0x7fffffff ? { id, foundGift: false, inGift: false, foundItem: false } : undefined;
    } else if (reward && depth === 3 && name === 'gift' && !reward.foundGift) {
      reward.foundGift = true;
      reward.inGift = true;
    } else if (reward?.inGift && depth === 4 && name === 'item' && !reward.foundItem) {
      reward.foundItem = true;
      const label = attributes.name?.trim();
      const count = integer(attributes.num?.trim());
      if (label && count !== undefined && count >= 0 && !rewards.has(reward.id)) rewards.set(reward.id, `${label}×${count}`);
    }
  });
  parser.on('closetag', () => {
    if (depth === 3 && reward) reward.inGift = false;
    depth--;
  });
  try {
    parser.write(xml).close();
    return rewards;
  } catch {
    return;
  }
}

/** 0x6a7644 submits the optional bonus, then the daily and additional draws. */
async function ranchClassicSignin({ cgi, check, note }: SigninContext, catalog: RanchSigninCatalog): Promise<boolean> {
  const home = await cgi.callMC('MCBeforeSign', { v: 1 });
  if (!check(home)) return false;
  const data = ranchSigninReceipt(home);
  if (!data) return true;
  const loaded = readClassicSigninRewards(data.singin_data);
  if (loaded) {
    const rewards = catalog.rewards ??= new Map();
    for (const [id, label] of loaded) {
      if (!rewards.has(id)) rewards.set(id, label);
    }
  }
  const rewards = catalog.rewards;
  const dailyForm = { flag: 2, pid: 0, yellow: 1, v: 1 };
  const homeConfirmed = ranchInventoryInt64(data.code) === 1n;
  const daysText = homeConfirmed ? ranchRosterName(data.days) : '';
  const streak = daysText && `连续 ${daysText} 天`;
  const rewardName = (receipt: Record<string, unknown>) => rewards?.get(Number(ranchInventoryInt64(receipt.id)));
  if (homeConfirmed && ranchInventoryInt64(data.bonus) > 0n) {
    const days = ranchInt32Text(daysText) ?? 0;
    const bonus = await cgi.callMC('MCSign', days === 0 ? dailyForm : { flag: 1, days, v: 1 });
    if (!check(bonus)) return false;
    const granted = ranchSigninReceipt(bonus);
    if (!granted) return true;
    if (ranchInventoryInt64(granted.code) === 1n) {
      if (!rewards) return true;
      const reward = rewardName(granted);
      if (reward) note('领取牧场连续签到奖励', [streak, reward].filter(Boolean).join('，'));
    }
  }

  let additional = false;
  while (true) {
    const reply = await cgi.callMC('MCSign', dailyForm);
    if (!check(reply)) return false;
    const state = ranchSigninReceipt(reply);
    if (!state) return true;
    if (ranchInventoryInt64(state.code) === 1n) {
      if (!rewards) return true;
      const reward = rewardName(state);
      if (reward) note(additional ? '领取牧场黄钻签到奖励' : '领取牧场旧版签到奖励', [reward, streak].filter(Boolean).join('，'));
    } else if (!additional) return true;
    if (ranchInventoryInt64(state.canNum) <= 0n) return true;
    additional = true;
  }
}

export async function runRanchSignin(context: SigninContext, closed: boolean | (() => boolean), classicRewards: RanchSigninCatalog = {}): Promise<boolean> {
  const { cgi, check, note } = context;
  const isClosed = typeof closed === 'function' ? closed : () => closed;
  if (!isClosed() && !await ranchClassicSignin(context, classicRewards)) return false;
  if (!isClosed() && !await runMonthlySignin(context, 'ranch')) return false;
  // 0x6bc744 is independent of MCLoginSign. The home state does not gate the hit.
  if (!check(await cgi.callMC('MCHitCanHome'))) return false;
  const hit = await cgi.callMC('MCHitCan', { type: 1 });
  if (!check(hit)) return false;
  const data = responseFields(hit);
  if (data && ranchTextIsZero(data.ecode)) {
    const rewards = Array.isArray(data.pkg) ? data.pkg.flatMap((item) => {
      return item && typeof item === 'object' ? [`${ranchInventoryText(item.name)}×${ranchInventoryText(item.num)}`] : [];
    }) : [];
    note('牧场敲罐子', rewards.length ? rewards.join('、') : undefined);
  }
  return true;
}
