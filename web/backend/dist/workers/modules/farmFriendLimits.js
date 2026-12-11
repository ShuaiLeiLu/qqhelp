import { experienceInteger } from '../experience.js';
import { farmFriendReplyContains, hasFriendSeasonLimit } from './friendCrops.js';
function observed(reply) {
    return reply.data !== null && reply.data !== undefined && !reply.authExpired && !reply.notFriend
        && !reply.banUntil && !reply.freqCooldownUntil;
}
function row(data) {
    return data && typeof data === 'object' && !Array.isArray(data) ? data : undefined;
}
/** In-memory quota detection in the original farm object. */
export class FarmFriendLimits {
    day = '';
    helpingWithoutExperience = new Set();
    helpingFull = false;
    cropLimitReplies = 0;
    fishLimitReplies = 0;
    seasonalLimitReplies = 0;
    get helpFull() { return this.helpingFull; }
    get restrictCareBatch() { return this.helpingWithoutExperience.size > 3; }
    get cropFull() { return this.cropLimitReplies >= 3; }
    get fishFull() { return this.fishLimitReplies >= 3; }
    get seasonReplies() { return this.seasonalLimitReplies; }
    useDay(day) {
        if (day === this.day)
            return;
        this.day = day;
        this.reset();
    }
    reset(resetSeason = true) {
        this.helpingWithoutExperience.clear();
        this.helpingFull = false;
        this.cropLimitReplies = 0;
        this.fishLimitReplies = 0;
        if (resetSeason)
            this.seasonalLimitReplies = 0;
    }
    /** 0x6d790a keys successful help with zero total exp by the target UID. */
    observeHelp(uid, reply) {
        if (!uid || !reply.ok || !observed(reply))
            return;
        const rows = (Array.isArray(reply.data) ? reply.data : [reply.data]).map(row)
            .filter((entry) => experienceInteger(entry?.code) === 1);
        if (!rows.length)
            return;
        const experience = rows.reduce((sum, entry) => sum + (experienceInteger(entry?.exp) ?? 0), 0);
        if (experience !== 0)
            this.helpingWithoutExperience.clear();
        else
            this.helpingWithoutExperience.add(uid);
        if (this.helpingWithoutExperience.size >= 4 && !this.helpingFull) {
            this.helpingFull = true;
            return '今日帮忙已达上限';
        }
    }
    /** 0x6ec8fa keeps the seasonal branch separate from the ordinary crop quota. */
    observeCropSteal(reply) {
        if (!observed(reply))
            return;
        if (hasFriendSeasonLimit(reply)) {
            if (this.seasonalLimitReplies < 3 && ++this.seasonalLimitReplies === 3)
                return '今日节气种子偷取已到上限';
            return;
        }
        const limited = experienceInteger(row(reply.data)?.ecode) === -100
            && !farmFriendReplyContains(reply, '节气种子') && farmFriendReplyContains(reply, '上限');
        const wasFull = this.cropFull;
        this.cropLimitReplies = limited ? Math.min(3, this.cropLimitReplies + 1) : 0;
        if (!wasFull && this.cropFull)
            return '今天偷菜的次数已达到上限，现在只监控自己农场收获';
    }
    /** 0x6ec9e9 samples the quota marker before 0x6ef5b9 gates further fish work. */
    observeFishSteal(reply) {
        if (!observed(reply))
            return;
        const wasFull = this.fishFull;
        this.fishLimitReplies = farmFriendReplyContains(reply, '上限') ? Math.min(3, this.fishLimitReplies + 1) : 0;
        if (!wasFull && this.fishFull)
            return '今天偷鱼的次数已达到上限，现在只监控自己鱼塘收获';
    }
}
