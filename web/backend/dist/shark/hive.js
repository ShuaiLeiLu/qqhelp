import { farmPluginRequest, waitingForFarmScan } from './farmPlugin/requests.js';
import { AutomaticWorkSuspended } from '../qq/cgi.js';
import { experienceInteger as integer, experienceReply } from '../workers/experience.js';
import { farmShopPrivileges } from '../workers/modules/farmShop.js';
import { hiveBoxes, hiveQuantity, hiveRecord, hiveRequestStopped, hiveTiming, withHiveWork } from '../workers/modules/hive.js';
function harvestRewards(data) {
    const honey = hiveQuantity(data.addHoney) + hiveQuantity(data.add);
    const gifts = Array.isArray(data.pkg) ? data.pkg.flatMap((entry) => {
        const item = hiveRecord(entry);
        const id = hiveQuantity(item?.itemid);
        const quantity = hiveQuantity(item?.num);
        return id && quantity ? [`${id}×${quantity}`] : [];
    }) : [];
    return `收蜜成功，蜂蜜 +${honey}，蜂王浆 +${hiveQuantity(data.addTool)}，金币 +${hiveQuantity(data.addMoney)}`
        + (gifts.length ? `，神秘礼物 ${gifts.join(' ')}` : '');
}
export class SharkHiveRunner {
    context;
    running = false;
    lastTime;
    constructor(context) {
        this.context = context;
    }
    async run(rule, manual = false) {
        if (!rule.enable_bee)
            return { actions: 0, ok: true, summary: '蜂巢未开启' };
        if (this.running)
            return { actions: 0, ok: true, summary: '蜂巢本轮执行中' };
        if (!manual && waitingForFarmScan(this.lastTime, this.context.now(), rule.hive_interval, 10)) {
            return { actions: 0, ok: true, summary: '蜂巢等待下次扫描' };
        }
        this.running = true;
        try {
            return await withHiveWork(this.context.cgi, () => this.pass(rule));
        }
        catch (error) {
            if (error instanceof AutomaticWorkSuspended)
                throw error;
            return { actions: 0, ok: false, summary: error instanceof Error ? error.message : String(error) };
        }
        finally {
            this.lastTime = this.context.now();
            this.running = false;
        }
    }
    async pass(rule) {
        const { cgi, gamedata, now, log, noteAction } = this.context;
        const ownerId = this.context.owner();
        const state = { actions: 0, stopped: undefined };
        const notes = [];
        const result = (summary, ok = !state.stopped) => ({ actions: state.actions, ok, summary, stopped: state.stopped });
        const write = async (endpoint, params, label) => {
            const reply = await farmPluginRequest(cgi, 'nc', endpoint, params);
            const data = hiveRecord(reply.data);
            const code = integer(data?.ecode);
            if (hiveRequestStopped(reply) || code === undefined)
                state.stopped = reply;
            if (!state.stopped && reply.ok && code === 0) {
                notes.push(label);
                state.actions++;
                noteAction(label);
                return data;
            }
            log(`${label}失败：${data?.direction || reply.message || '结果未确认'}`);
        };
        const home = await farmPluginRequest(cgi, 'nc', 'cgi_farm_hive_index', { ownerId });
        if (hiveRequestStopped(home))
            state.stopped = home;
        const data = experienceReply(home);
        let level = hiveQuantity(data?.level);
        const config = gamedata.hiveLevel(level);
        if (state.stopped || integer(data?.ecode) !== 0 || !data || !config)
            return result(home.message || '无法读取蜂巢配置', false);
        const auth = await farmPluginRequest(cgi, 'nc', 'cgi_farm_index', { act: 'run', mod: 'user', v_client: 1 });
        if (hiveRequestStopped(auth)) {
            state.stopped = auth;
            return result(auth.message);
        }
        const user = hiveRecord(experienceReply(auth)?.user);
        const vipLevel = farmShopPrivileges(experienceReply(auth), now()).vipLevel;
        let coupon = hiveQuantity(user?.coupon);
        let honey = hiveQuantity(data.honey);
        let jelly = hiveQuantity(data.fwj);
        const boxes = hiveBoxes(data, true);
        const pollen = hiveQuantity(data.freeCD) + hiveQuantity(data.payCD);
        const timing = hiveTiming(data, config, now(), vipLevel, true);
        let phase = timing.phase;
        let restLeft = timing.deadline - now();
        if (rule.hive_auto && phase === 'harvest') {
            const harvested = await write('cgi_farm_hive_harvest', { ownerId }, '收取蜂蜜');
            if (harvested) {
                log(harvestRewards(harvested));
                phase = 'rest';
                const stamp = integer(harvested.stamp);
                restLeft = stamp === undefined ? 0 : Math.max(0, stamp + Math.max(0, config.restSeconds - (vipLevel >= 4 ? 3600 : 0)) - now());
            }
        }
        if (!state.stopped && rule.hive_auto && phase === 'rest' && rule.hive_pollen_use && restLeft >= 1800) {
            const needed = boxes.reduce((sum, box) => sum + box.count * (box.level <= 10 ? 1 : box.level <= 25 ? 2 : 3), 0);
            if (pollen >= needed) {
                if (await write('cgi_farm_hive_restend', { free: 1 }, `花粉加速 ×${needed}`))
                    phase = 'dispatch';
            }
            else if (rule.hive_money_use && hiveQuantity(user?.money) >= 20_000 * needed) {
                if (await write('cgi_farm_hive_restend', {}, `金币加速 ×${20_000 * needed}`))
                    phase = 'dispatch';
            }
        }
        if (!state.stopped && rule.hive_auto && phase === 'dispatch') {
            await write('cgi_farm_hive_work', { ownerId }, '派出蜜蜂');
        }
        const honeyMode = integer(rule.hive_honey_sell);
        if (!state.stopped && honeyMode === 1 && honey > 0) {
            if (await write('cgi_farm_hive_sale', { num: honey }, `出售蜂蜜 ×${honey}`))
                coupon += 40 * honey;
        }
        if (!state.stopped && honeyMode === 2 && (phase === 'rest' || phase === 'work')) {
            // The plugin sorts all six slots, including a level-zero unopened slot.
            for (let pass = 0; pass < 60 && !state.stopped; pass++) {
                boxes.sort((a, b) => a.level - b.level || a.evolution - b.evolution || a.id - b.id);
                const first = boxes[0];
                if (!first || first.level <= 0 || first.level >= gamedata.beeMaxLevel())
                    break;
                if (first.level === 10 || first.level === 25) {
                    const cost = first.level === 10 ? 100 : 200;
                    const goal = first.level === 10 ? 10 : 15;
                    let attempted = false;
                    while (first.evolution < goal && jelly >= cost && !state.stopped) {
                        const upgraded = await write('cgi_farm_hive_upgrade', { act: 'bee', id: first.id }, `进化蜂箱 #${first.id}`);
                        if (!upgraded)
                            break;
                        attempted = true;
                        jelly -= cost;
                        if (integer(upgraded.isJinhua) === 1) {
                            first.evolution++;
                            log(`蜂箱 #${first.id} 进化成功，进度 ${first.evolution}/${goal}，消耗蜂王浆 ${cost}`);
                        }
                        else {
                            log(`蜂箱 #${first.id} 进化未成，进度 ${first.evolution}/${goal}，已消耗蜂王浆 ${cost}`);
                        }
                    }
                    if (first.evolution >= goal) {
                        first.level++;
                        first.evolution = 0;
                    }
                    if (!attempted)
                        break;
                }
                else {
                    const cost = gamedata.beeUpgradeCost(first.level);
                    if (cost === undefined || honey < cost || !await write('cgi_farm_hive_upgrade', { act: 'bee', id: first.id }, `升级蜂箱 #${first.id}`))
                        break;
                    honey -= cost;
                    first.level++;
                }
            }
        }
        const target = integer(rule.hive_upgrade) ?? 0;
        while (!state.stopped && phase === 'work' && level < target) {
            const price = gamedata.hiveLevel(level)?.couponCost;
            if (price === undefined || coupon - 10_000 < price || !gamedata.hiveLevel(level + 1))
                break;
            if (!await write('cgi_farm_hive_upgrade', {}, `蜂巢升级到 ${level + 1} 级`))
                break;
            coupon -= price;
            level++;
        }
        return result(`蜂巢 ${level} 级${notes.length ? '：' + notes.join('，') : '，本轮无动作'}`);
    }
}
