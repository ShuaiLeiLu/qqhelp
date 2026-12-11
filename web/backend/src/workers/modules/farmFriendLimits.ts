import type { CgiReply } from '../../qq/cgi.js';
import { experienceInteger } from '../experience.js';
import { farmFriendReplyContains, hasFriendSeasonLimit } from './friendCrops.js';

function observed(reply: CgiReply): boolean {
  return reply.data !== null && reply.data !== undefined && !reply.authExpired && !reply.notFriend
    && !reply.banUntil && !reply.freqCooldownUntil;
}

function row(data: unknown): Record<string, unknown> | undefined {
  return data && typeof data === 'object' && !Array.isArray(data) ? data as Record<string, unknown> : undefined;
}

/** In-memory quota detection in the original farm object. */
export class FarmFriendLimits {
  private day = '';
  private readonly helpingWithoutExperience = new Set<string>();
  private helpingFull = false;
  private cropLimitReplies = 0;
  private fishLimitReplies = 0;
  private seasonalLimitReplies = 0;

  get helpFull(): boolean { return this.helpingFull; }
  get restrictCareBatch(): boolean { return this.helpingWithoutExperience.size > 3; }
  get cropFull(): boolean { return this.cropLimitReplies >= 3; }
  get fishFull(): boolean { return this.fishLimitReplies >= 3; }
  get seasonReplies(): number { return this.seasonalLimitReplies; }

  useDay(day: string): void {
    if (day === this.day) return;
    this.day = day;
    this.reset();
  }

  reset(resetSeason = true): void {
    this.helpingWithoutExperience.clear();
    this.helpingFull = false;
    this.cropLimitReplies = 0;
    this.fishLimitReplies = 0;
    if (resetSeason) this.seasonalLimitReplies = 0;
  }

  /** 0x6d790a keys successful help with zero total exp by the target UID. */
  observeHelp(uid: string, reply: CgiReply): string | undefined {
    if (!uid || !reply.ok || !observed(reply)) return;
    const rows = (Array.isArray(reply.data) ? reply.data : [reply.data]).map(row)
      .filter((entry) => experienceInteger(entry?.code) === 1);
    if (!rows.length) return;
    const experience = rows.reduce((sum, entry) => sum + (experienceInteger(entry?.exp) ?? 0), 0);
    if (experience !== 0) this.helpingWithoutExperience.clear();
    else this.helpingWithoutExperience.add(uid);
    if (this.helpingWithoutExperience.size >= 4 && !this.helpingFull) {
      this.helpingFull = true;
      return '今日帮忙已达上限';
    }
  }

  /** 0x6ec8fa keeps the seasonal branch separate from the ordinary crop quota. */
  observeCropSteal(reply: CgiReply): string | undefined {
    if (!observed(reply)) return;
    if (hasFriendSeasonLimit(reply)) {
      if (this.seasonalLimitReplies < 3 && ++this.seasonalLimitReplies === 3) return '今日节气种子偷取已到上限';
      return;
    }
    const limited = experienceInteger(row(reply.data)?.ecode) === -100
      && !farmFriendReplyContains(reply, '节气种子') && farmFriendReplyContains(reply, '上限');
    const wasFull = this.cropFull;
    this.cropLimitReplies = limited ? Math.min(3, this.cropLimitReplies + 1) : 0;
    if (!wasFull && this.cropFull) return '今天偷菜的次数已达到上限，现在只监控自己农场收获';
  }

  /** 0x6ec9e9 samples the quota marker before 0x6ef5b9 gates further fish work. */
  observeFishSteal(reply: CgiReply): string | undefined {
    if (!observed(reply)) return;
    const wasFull = this.fishFull;
    this.fishLimitReplies = farmFriendReplyContains(reply, '上限') ? Math.min(3, this.fishLimitReplies + 1) : 0;
    if (!wasFull && this.fishFull) return '今天偷鱼的次数已达到上限，现在只监控自己鱼塘收获';
  }
}
