import { isRetryableError } from '../../qq/cgi.js';
import { experienceDay, experienceInteger as integer, experienceReply } from '../experience.js';
import type { NativeModuleContext } from '../nativeSubsystems.js';
import type { MagicPoolLResult } from './magicPoolL.js';

export const EMPTY_FARM_BOARD_JOURNAL = { owner: '', event: 0, kind: '', dice: -1, rounds: -1, marker: -1 };
export type FarmBoardJournal = typeof EMPTY_FARM_BOARD_JOURNAL;
export type FarmBoardJournalStore = { load: () => FarmBoardJournal; save: (state: FarmBoardJournal) => void };
export type FarmBoardRound = MagicPoolLResult & { nextAt: number };

/** 魔法池 L 的农场大富翁，用活动首页作为投掷和购买资格的单一依据。 */
export async function runMagicFarmBoard(ctx: NativeModuleContext): Promise<FarmBoardRound> {
  const now = ctx.farmNowSeconds ?? (() => Math.floor(Date.now() / 1000));
  const interval = Math.min(9999, Math.max(1, integer(ctx.farm.mpFarmBoardMinutes) ?? 60)) * 60;
  const config = ctx.magicPoolRewards?.farmBoard;
  const farm = ctx.farm;
  let actions = 0;
  let authExpired = false;
  let stopped = false;
  let unresolved = false;
  const notes: string[] = [];
  const result = (nextAt = now() + interval) => ({
    actions, authExpired, unresolved, nextAt,
    summary: [...notes, ...(unresolved ? ['有操作结果待确认'] : [])].join(' / ') || '农场大富翁巡检完成',
  });
  const stamp = now();
  if (!farm.mpAutoDailyModules || !farm.mpFarmBoardEnable || (!farm.mpFarmBoardSingle && !farm.mpFarmBoardFive)
    || !ctx.qq || !ctx.uId || !config || stamp < config.start || stamp > config.end) return result();
  const active = () => !stopped && now() <= config.end && (ctx.magicRewardsActive?.() ?? true);
  const request = async (fields: Record<string, string | number>, label?: string, path = 'cgi_common_activity') => {
    if (!active()) return;
    const reply = await ctx.cgi.callShark('nc', path, fields);
    authExpired ||= Boolean(reply.authExpired);
    stopped ||= authExpired || Boolean(reply.banUntil || reply.freqCooldownUntil);
    if (!active()) return;
    const data = experienceReply(reply);
    if (path === 'cgi_farm_index') return data;
    const code = integer((reply.data as Record<string, unknown> | null)?.ecode);
    if (code === undefined || isRetryableError(reply.data) || (code === 0 && !data)) {
      if (label) stopped = unresolved = true;
      return;
    }
    if (code !== 0 || !data) return;
    if (label) {
      actions++;
      notes.push(label);
      const detail = typeof data.s === 'string' ? data.s.trim() : '';
      ctx.log('farm', detail ? `${label}：${detail}` : label);
    }
    return data;
  };

  const home = await request({ act: 'dfwnc_index' });
  const today = now();
  const tomorrow = (Math.floor((today + 28_800) / 86_400) + 1) * 86_400 - 28_800 + 1;
  const dice = integer(home?.dice);
  if (!home || dice === undefined || dice < 0) return result(tomorrow);
  const rounds = integer(home.round);
  const auraBought = integer(home.qybuy);
  const rewardId = integer(home.drawid);

  const owner = `${ctx.qq}/${ctx.uId}`;
  const journal = ctx.magicFarmBoardJournal?.load();
  const clear = () => ctx.magicFarmBoardJournal?.save({ ...EMPTY_FARM_BOARD_JOURNAL, owner, event: config.start });
  if (journal?.owner === owner && journal.event === config.start && journal.kind) {
    const changed = journal.kind === 'aura' ? auraBought !== undefined && auraBought !== journal.marker
      : journal.kind === 'reward' ? rewardId !== undefined && rewardId !== journal.marker
        : dice !== journal.dice || (rounds !== undefined && journal.rounds >= 0 && rounds !== journal.rounds);
    if (!changed) {
      notes.push('农场大富翁等候上次操作状态更新');
      return result(now() + 60);
    }
    clear();
  }

  const identity = { version: 1, platform: 14, uinY: ctx.qq, uIdx: ctx.uId };
  const mutate = async (kind: 'aura' | 'reward' | 'crystal' | 'roll', fields: Record<string, string | number>,
    label: string, beforeDice = dice, marker = -1) => {
    if (!active()) return;
    ctx.magicFarmBoardJournal?.save({ owner, event: config.start, kind, dice: beforeDice, rounds: rounds ?? -1, marker });
    const data = await request({ ...fields, ...identity }, label);
    if (active() && (!data || kind === 'roll')) clear();
    return data;
  };

  if (farm.mpFarmBoardAuraBuy && auraBought === 0 && (integer(home.qy) ?? 0) >= config.auraCost) {
    if (await mutate('aura', { act: 'dfwnc_buy', id: 2 }, '农场大富翁气韵购买十枚骰子', dice, auraBought) || !active()) {
      return result(now() + 2);
    }
  }
  const chosen = integer(farm.mpFarmBoardReward);
  if (rounds === 4 && rewardId === 0 && chosen !== undefined && config.prizes.some(({ id }) => id === chosen)) {
    if (await mutate('reward', { act: 'dfwnc_ex', id: chosen }, `农场大富翁兑换四圈奖励 #${chosen}`, dice, rewardId) || !active()) {
      return result(now() + 2);
    }
  }
  if (dice === 0) {
    if (farm.mpFarmBoardCrystalBuy && rounds !== undefined && rounds >= 0 && rounds < 4 && experienceDay(now()) === experienceDay(config.end)) {
      const wallet = await request({ mod: 'user', act: 'run', v_client: 1 }, undefined, 'cgi_farm_index');
      const account = (wallet?.user as Record<string, unknown> | undefined)?.uinLogin;
      if (String(account) === ctx.qq && (integer(wallet?.jingzuan) ?? 0) >= config.crystalCost) {
        await mutate('crystal', { act: 'dfwnc_buy', type: 1, num: 1 }, '农场大富翁晶钻补购一枚骰子');
        return result(now() + 2);
      }
    }
    return result(tomorrow);
  }
  if (!farm.mpFarmBoardSingle && dice < 5) return result(tomorrow);
  let left = dice;
  while (left > 0 && active()) {
    const five = farm.mpFarmBoardFive && left >= 5;
    if (!five && !farm.mpFarmBoardSingle) break;
    if (!await mutate('roll', { act: 'dfwnc_play', type: five ? 1 : 0 }, `农场大富翁投掷${five ? '五' : '一'}次`, left)) break;
    left -= five ? 5 : 1;
  }
  return result(now() + 2);
}
