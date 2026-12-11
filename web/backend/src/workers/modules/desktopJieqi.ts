import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { experienceDay, experienceInteger as integer } from '../experience.js';
import { timeYardBlocked, timeYardReply, timeYardWriteUnknown } from './timeYard.js';
import { runDesktopJieqiUpgrades, type DesktopJieqiUpgradeMode, type DesktopJieqiUpgradeOptions } from './desktopJieqiUpgrades.js';

type Row = Record<string, unknown>;

// QQHelper 0x7414ca–0x741572 checks these in descending order.
export const desktopJieqiRewardScores = [200, 600, 1000, 1500, 2500, 5000, 8000] as const;

interface ClaimOptions {
  cgi: Pick<CgiClient, 'callNC' | 'callNCOnce'>;
  now: () => number;
  onlyWednesday: boolean;
  seed: boolean;
  rewards: boolean;
  readHome?: () => Promise<CgiReply>;
  maintenance?: Pick<DesktopJieqiUpgradeOptions, 'farm' | 'allowWrites'>;
  active?: () => boolean;
  onAction: (label: string) => void;
}

export interface DesktopJieqiClaimsResult {
  home?: Row;
  claimedSeed: boolean;
  claimedRewards: number;
  actions: number;
  summary: string;
  stopped?: CgiReply;
}

export class DesktopJieqiClaims {
  private queue = Promise.resolve();
  private seedDay = '';
  private rewardPeriod?: string;
  private readonly claimedTiers = new Set<number>();

  resetClaims(): void {
    this.seedDay = '';
    this.rewardPeriod = undefined;
    this.claimedTiers.clear();
  }

  run(options: ClaimOptions): Promise<DesktopJieqiClaimsResult> {
    return this.serialize(() => this.claim(options));
  }

  runUpgrades(options: DesktopJieqiUpgradeOptions, mode: DesktopJieqiUpgradeMode) {
    return this.serialize(() => runDesktopJieqiUpgrades(options, mode));
  }

  private serialize<T>(task: () => Promise<T>): Promise<T> {
    const pending = this.queue.then(task);
    this.queue = pending.then(() => undefined, () => undefined);
    return pending;
  }

  private async claim(options: ClaimOptions): Promise<DesktopJieqiClaimsResult> {
    const { cgi, onAction } = options;
    const result: DesktopJieqiClaimsResult = { actions: 0, claimedSeed: false, claimedRewards: 0, summary: '节气首页未确认' };
    if (options.active?.() === false) return result;
    const homeReply = await (options.readHome?.() ?? cgi.callNC('NCHBHome', {}));
    result.actions++;
    if (options.active?.() === false) return result;
    const home = timeYardReply(homeReply);
    if (!home) return { ...result, stopped: timeYardBlocked(homeReply) ? homeReply : undefined };
    result.home = home;
    const notes: string[] = [];
    if (options.maintenance) {
      const upgrades = await runDesktopJieqiUpgrades({ ...options.maintenance, cgi, onAction, active: options.active }, 'both');
      result.actions += upgrades.actions;
      if (options.active?.() === false) return result;
      if (upgrades.stopped) return { ...result, stopped: upgrades.stopped, summary: upgrades.summary };
      if (upgrades.bought || upgrades.upgraded) notes.push(upgrades.summary);
    }
    const now = options.now();
    const day = experienceDay(now);
    const isWednesday = new Date(`${day}T00:00:00Z`).getUTCDay() === 3;
    const score = integer(home.score);
    const flags = integer(home.score_gift_ex);
    const begin = integer(home.beginTime);
    const end = integer(home.endTime);
    const period = begin !== undefined && end !== undefined && end > begin ? `${begin}/${end}` : undefined;
    if (!period || period !== this.rewardPeriod) this.claimedTiers.clear();
    this.rewardPeriod = period;

    if (options.rewards && (!options.onlyWednesday || isWednesday) && score !== undefined && flags !== undefined && flags >= 0) {
      for (let index = desktopJieqiRewardScores.length - 1; index >= 0; index--) {
        const tier = index + 1;
        const target = desktopJieqiRewardScores[index];
        if (score < target || this.claimedTiers.has(tier) || Math.floor(flags / 10 ** index) % 10 !== 0) continue;
        if (options.active?.() === false) return result;
        const reply = await cgi.callNCOnce('NCHBSunGift', { id: tier });
        result.actions++;
        if (options.active?.() === false) return result;
        if (timeYardBlocked(reply) || timeYardWriteUnknown(reply)) {
          return { ...result, stopped: reply, summary: '向日葵积分奖励结果未确认' };
        }
        if (!timeYardReply(reply)) continue;
        this.claimedTiers.add(tier);
        result.claimedRewards++;
        onAction(`领取向日葵 ${target} 分奖励`);
      }
    }
    if (options.seed && integer(home.l_seed_ex) === 0 && this.seedDay !== day && options.active?.() !== false) {
      const reply = await cgi.callNCOnce('NCHBGetSeeds', {});
      result.actions++;
      if (options.active?.() === false) return result;
      if (timeYardBlocked(reply) || timeYardWriteUnknown(reply)) {
        return { ...result, stopped: reply, summary: '每日节气种子结果未确认' };
      }
      if (timeYardReply(reply)) {
        this.seedDay = day;
        result.claimedSeed = true;
        onAction('领取每日节气种子');
        if (options.active?.() !== false) {
          const bag = await cgi.callNC('NCBag', {});
          result.actions++;
          if (timeYardBlocked(bag)) return { ...result, stopped: bag, summary: bag.message };
        }
      }
    }
    if (result.claimedRewards) notes.push(`确认向日葵奖励 ${result.claimedRewards} 档`);
    if (result.claimedSeed) notes.push('已领取每日节气种子');
    if (options.rewards && options.onlyWednesday && !isWednesday) notes.push('按设置仅在周三领取向日葵奖励');
    result.summary = notes.join(' · ') || (options.seed && !options.rewards ? '今日已领取或暂不可领' : '没有新增确认的节气奖励');
    return result;
  }
}
