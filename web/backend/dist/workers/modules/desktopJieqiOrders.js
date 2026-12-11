import { experienceInteger as integer, experienceReply } from '../experience.js';
import { timeYardBlocked } from './timeYard.js';
const specialTypes = {
    '点券和节气订单': [2, 3], '点券和金币订单': [1, 2], '金币和节气订单': [1, 3],
    '金币订单': [1], '点券订单': [2], '节气订单': [3], '所有订单': [1, 2, 3],
};
const storageForms = [{}, { buyway: 1 }];
function row(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
function confirmedOrderBoard(reply) {
    const data = row(reply.data);
    if (reply.ok && !timeYardBlocked(reply) && (data?.ecode === 0 || data?.ecode === '0'))
        return data;
}
function ordersFrom(data) {
    const finished = integer(data.finishcount);
    const specialCount = integer(data.specialcount);
    if (!Array.isArray(data.tasks) || finished === undefined || specialCount === undefined || finished < 0 || specialCount < 0)
        return;
    const orders = data.tasks.slice(0, 9).map((value, index) => {
        const item = row(value);
        // 0x742da5–0x742ed9 credits the previous slot's type-37 积分 entries.
        const rewards = Array.isArray(item?.rewards) ? item.rewards : [];
        const rewardText = rewards.flatMap(raw => {
            const reward = row(raw);
            return typeof reward?.name === 'string' && reward.num != null ? [`${reward.name}×${reward.num}`] : [];
        }).join(' ');
        const rewardTotal = (name) => rewards.reduce((sum, reward) => {
            const item = row(reward);
            return integer(item?.type) === 37 && item?.name === name ? sum + (integer(item.num) ?? 0) : sum;
        }, 0);
        return { slot: index + 1, status: integer(item?.status), special: integer(item?.special), crop: integer(item?.needId),
            amount: integer(item?.needNum), sunRatio: integer(item?.sunRatio), abandonTime: integer(item?.abandontime),
            score: rewardTotal('积分'), sun: rewardTotal('阳光值'), rewardText };
    });
    return { orders, finished, specialCount };
}
function stockFrom(data) {
    return data.flatMap((value) => {
        const crop = row(value);
        const id = integer(crop?.cId);
        const amount = integer(crop?.amount);
        return id !== undefined && amount !== undefined && amount > 0 ? [{ id, amount }] : [];
    });
}
function validOrdersEnabled(farm) {
    return farm.autoHbOrderCommit || farm.autoHbCommitLastDay || farm.hbOrderLastOne || farm.hbOrderSunRadio;
}
export class DesktopJieqiOrders {
    queue = Promise.resolve();
    pending = 0;
    nextCheck = 0;
    season = '';
    scoreHome;
    currentScore = 0;
    sunBalance;
    setSunBalance(value) { this.sunBalance = integer(value); }
    invalidate() { this.nextCheck = 0; }
    due(now) { return this.pending === 0 && this.nextCheck > 0 && now > this.nextCheck; }
    run(options) {
        this.pending++;
        const pending = this.queue.then(() => this.work(options)).finally(() => { this.pending--; });
        this.queue = pending.then(() => undefined, () => undefined);
        return pending;
    }
    async work(options) {
        const { farm, cgi, active = () => true } = options;
        const result = { actions: 0, submitted: 0, abandoned: 0 };
        if (!active())
            return result;
        if (!options.force && options.allowWrites !== false && !validOrdersEnabled(farm)) {
            this.invalidate();
            return result;
        }
        const home = await options.home();
        const begin = integer(home?.beginTime);
        const end = integer(home?.endTime);
        const homeScore = integer(home?.score);
        if (!Array.isArray(home?.seedList) || begin === undefined || end === undefined || end <= begin || homeScore === undefined || !active()) {
            if (this.nextCheck && options.now() > this.nextCheck)
                this.invalidate();
            return result;
        }
        const season = `${begin}/${end}`;
        if (this.season !== season) {
            this.season = season;
            this.invalidate();
        }
        if (this.scoreHome !== home) {
            this.scoreHome = home;
            this.currentScore = homeScore;
        }
        let score = this.currentScore;
        if (!options.force && this.nextCheck && options.now() <= this.nextCheck)
            return result;
        this.invalidate();
        const seeds = home.seedList.map((item) => integer(row(item)?.id));
        const cap = options.vip ? 15 : 12;
        let reply = await cgi.callNC('NCHBOrderHome', { type: 1 });
        result.actions++;
        let stock;
        const seen = new Set();
        while (active()) {
            const data = confirmedOrderBoard(reply);
            if (!data)
                return { ...result, stopped: reply };
            const snapshot = ordersFrom(data);
            if (!snapshot)
                return result;
            const { orders, specialCount, finished } = snapshot;
            const cooldowns = orders.filter(({ status, abandonTime }) => status === 5 && abandonTime !== undefined && abandonTime > 0)
                .map(({ abandonTime }) => abandonTime);
            const now = options.now();
            this.nextCheck = cooldowns.length ? Math.min(...cooldowns) + 901 : now + 43_200;
            if (options.allowWrites === false)
                return result;
            const lastDay = farm.autoHbCommitLastDay && Math.abs(end - now) < 86_400;
            const overWeekLimit = farm.hbWeekScoreLimit && score >= farm.hbWeekScoreLimitMax;
            const overFirstWeek = farm.hbFirstWeekScoreLimit && now <= begin + 7 * 86_400 && score >= 2500;
            if (!lastDay && ((farm.hbTodayOrderLimit && finished >= farm.hbTodayOrderLimitMax)
                || overFirstWeek || (overWeekLimit && !farm.hbSpOrderMust)))
                break;
            const candidates = orders.filter(({ status }) => status === 1);
            if (!candidates.length)
                break;
            if (!stock) {
                stock = [];
                for (const args of storageForms) {
                    if (!active())
                        return result;
                    const inventory = await cgi.callNC('GetStorage', args);
                    result.actions++;
                    if (timeYardBlocked(inventory))
                        return { ...result, stopped: inventory };
                    const crops = experienceReply(inventory)?.crop;
                    if (!Array.isArray(crops)) {
                        this.invalidate();
                        return result;
                    }
                    stock.push(...stockFrom(crops));
                }
            }
            const firstStock = (id) => stock.find((item) => item.id === id && item.amount > 0);
            const highStock = seeds.some((id) => (firstStock(id)?.amount ?? 0) >= 90);
            const activeSpecials = candidates.filter(({ special }) => special !== undefined && special !== 0).length;
            const randomSlot = activeSpecials === 9 && highStock && finished < cap ? Math.floor((options.random ?? Math.random)() * 8) + 1 : 0;
            const keep = specialTypes[farm.hbOrderKeep] ?? specialTypes['点券和节气订单'];
            const candidate = candidates.flatMap((order) => {
                const { crop, amount, special, sunRatio, slot, score } = order;
                if (crop === undefined || amount === undefined || amount <= 0 || special === undefined)
                    return [];
                const inventory = firstStock(crop);
                const enough = (inventory?.amount ?? 0) >= amount;
                let action;
                if (special === 0) {
                    if (lastDay)
                        action = enough && (!farm.autoHbOrderCommit || specialCount >= cap) ? 'NCHBOrderCommit' : 'NCHBOrderRefresh';
                    else if (specialCount < cap)
                        action = 'NCHBOrderRefresh';
                    else if (!overWeekLimit && (farm.hbOrderLastOne || farm.hbOrderSunRadio)) {
                        const amountOk = !farm.hbOrderLastOne || amount % 10 <= farm.hbOrderLastOneMax;
                        const sunOk = !farm.hbOrderSunRadio || (sunRatio !== undefined && sunRatio >= farm.hbOrderSunRadioMin);
                        if (!amountOk || !sunOk)
                            action = 'NCHBOrderRefresh';
                        else if (enough && (activeSpecials === 0 || farm.hbOrderExcept))
                            action = 'NCHBOrderCommit';
                        else if (highStock)
                            action = 'NCHBOrderRefresh';
                    }
                }
                else if (special >= 1 && special <= 3) {
                    if (!farm.autoHbOrderCommit) {
                        if (lastDay)
                            action = enough ? 'NCHBOrderCommit' : 'NCHBOrderRefresh';
                    }
                    else if (!keep.includes(special))
                        action = 'NCHBOrderRefresh';
                    else if (enough)
                        action = 'NCHBOrderCommit';
                    else if (lastDay || randomSlot === slot)
                        action = 'NCHBOrderRefresh';
                }
                return action ? [{ action, slot, crop, amount, inventory, score, sun: order.sun, rewardText: order.rewardText }] : [];
            })[0];
            if (!candidate || !active())
                return result;
            const signature = JSON.stringify([finished, specialCount, orders, candidate.action, candidate.slot]);
            if (seen.has(signature))
                return result;
            seen.add(signature);
            reply = await cgi.callNCOnce(candidate.action, { task: candidate.slot });
            result.actions++;
            if (!active())
                return result;
            const code = row(reply.data)?.ecode;
            if (!confirmedOrderBoard(reply)) {
                // 0x743124 refreshes warehouse after the server rejects stale stock.
                if (!timeYardBlocked(reply) && (code === -99 || code === '-99') && candidate.action === 'NCHBOrderCommit' && active()) {
                    for (const args of storageForms) {
                        const inventory = await cgi.callNC('GetStorage', args);
                        result.actions++;
                        if (timeYardBlocked(inventory))
                            return { ...result, stopped: inventory };
                        if (!active())
                            break;
                    }
                }
                return { ...result, stopped: reply };
            }
            if (candidate.action === 'NCHBOrderCommit') {
                if (candidate.inventory)
                    candidate.inventory.amount -= candidate.amount;
                score += candidate.score;
                this.currentScore = score;
                if (this.sunBalance !== undefined)
                    this.sunBalance += candidate.sun;
                result.submitted++;
                const crop = options.cropName?.(candidate.crop) ?? `#${candidate.crop}`;
                const finished = integer(row(reply.data)?.finishcount);
                const count = finished === undefined ? '' : `    今日订单(含特殊):${finished}`;
                const sun = this.sunBalance === undefined ? '' : `  阳光:${this.sunBalance}`;
                options.onAction(`提交节气 [${candidate.slot}] 号订单:${crop}-${candidate.amount}  获得：${candidate.rewardText}${count}  积分：${score}${sun}`);
            }
            else {
                result.abandoned++;
                options.onAction(`放弃节气订单第 ${candidate.slot} 槽`);
            }
        }
        return result;
    }
}
