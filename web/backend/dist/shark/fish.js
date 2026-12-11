import { farmPluginRequest, sharedFarmRequests, waitingForFarmScan } from './farmPlugin/requests.js';
import { isRetryableError } from '../qq/cgi.js';
import { experienceInteger as integer, experienceReply } from '../workers/experience.js';
import { farmShopPrivileges } from '../workers/modules/farmShop.js';
import { musselReply, musselTools, withMusselWork } from '../workers/modules/mussel.js';
// Array initializers in the decoded fish.jsc module, starting at bytes 35797 and 35838.
const COIN_FISH = [2, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 17, 18, 19, 30, 31, 32, 33, 34, 35];
const COUPON_FISH = [50, 51, 102, 103, 104, 105, 106, 107, 225];
function record(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
function rows(value) {
    return Array.isArray(value) ? value.map(record).filter((row) => row !== undefined) : [];
}
function qty(value) {
    return integer(value) ?? 0;
}
function selected(value) {
    return Array.isArray(value) ? value.map(qty) : [];
}
function missingOrderFish(order) {
    if (integer(order?.ecode) !== 0)
        return;
    const slots = [0, 1, 2, 3];
    const priority = slots.filter((slot) => integer(order?.[`bonus${slot}`]) === 1);
    for (const slot of [...priority, ...slots]) {
        const missing = rows(order?.[`dd${slot}`]).find((item) => qty(item.type) === 25 && qty(item.rep) < qty(item.num) && qty(item.id) > 0);
        if (missing)
            return qty(missing.id);
    }
}
const fishConfirmed = (data) => qty(data.fid) > 0;
function fishWriteRejection(reply) {
    const data = record(reply.data);
    if (!data)
        return;
    const error = integer(data.ecode ?? data.errorCode);
    const code = integer(data.code);
    const rejected = error !== undefined && error !== 0 ? error
        : code !== undefined && code !== 1 ? code : undefined;
    if (rejected === undefined)
        return;
    const reason = data.direction ?? data.errorContent ?? data.msg;
    return typeof reason === 'string' && reason ? reason : `错误码 ${rejected}`;
}
export class SharkFishRunner {
    context;
    running = false;
    lastTime;
    feedUntil = new Map();
    constructor(context) {
        this.context = context;
    }
    async run(rule, manual = false) {
        const idle = (summary) => ({ actions: 0, ok: true, summary });
        if (!rule.enable_fish)
            return idle('鱼塘未开启');
        if (this.running)
            return idle('鱼塘本轮执行中');
        if (!manual && waitingForFarmScan(this.lastTime, this.context.now(), rule.fish_interval, 60))
            return idle('鱼塘等待下次扫描');
        this.running = true;
        try {
            return await withMusselWork(this.context.cgi, () => this.pass(rule));
        }
        finally {
            this.lastTime = this.context.now();
            this.running = false;
        }
    }
    async pass(rule) {
        const { cgi, gamedata, now, noteAction, log } = this.context;
        const ownerId = this.context.owner();
        let actions = 0;
        let stopped;
        const finish = (summary = `鱼塘执行 ${actions} 项`, ok = !stopped) => ({ actions, ok, summary, stopped });
        const request = async (channel, path, params, seconds) => {
            if (stopped)
                return;
            const reply = await farmPluginRequest(cgi, channel, path, params, seconds);
            if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil)
                stopped = reply;
            return reply;
        };
        const read = async (path, params) => {
            const reply = await request('nc', path, params);
            return reply ? experienceReply(reply) : undefined;
        };
        const write = async (path, params, label, confirm, channel = 'nc') => {
            const reply = await request(channel, path, params);
            if (!reply || stopped)
                return;
            if (isRetryableError(reply.data)) {
                stopped = reply;
                return;
            }
            const data = confirm ? experienceReply(reply) : musselReply(reply);
            if (data && (!confirm || confirm(data))) {
                actions++;
                noteAction(label);
                log(label);
                return data;
            }
            const rejection = fishWriteRejection(reply);
            if (rejection)
                log(`${label}失败：${rejection}`);
            else
                stopped = reply;
        };
        const farm = await read('cgi_farm_index', { mod: 'user', act: 'run', v_client: 1 });
        const user = record(farm?.user);
        const pool = await read('cgi_fish_index', { ownerId });
        if (!pool || integer(pool.lv) === undefined || !Array.isArray(pool.fish))
            return finish('无法读取鱼塘状态', false);
        const shop = await read('cgi_fish_piece', { act: 'index' });
        if (integer(shop?.ecode) !== 0 || !Array.isArray(shop?.list))
            return finish('无法读取鱼苗碎片商店', false);
        const bagRule = selected(rule.bagfish_first);
        const foodId = qty(rule.fishFood);
        const bag = await request('ncf', 'cgi_farm_getuserseed', { act: 'getUserSeed', mod: 'repertory' });
        const bagRows = rows(bag?.ok ? bag.data : undefined);
        const mussel = await read('cgi_pearl_mussles', { act: 'index', ownerId });
        if (!mussel || integer(mussel.level) === undefined)
            return finish('无法读取珍珠蚌状态', false);
        const toolStock = await read('cgi_farm_get_virtualtools', {});
        const tools = musselTools({ virtualtool: rows(toolStock?.virtualtool).filter((row) => qty(row.type) === 37) });
        const toolsKnown = integer(toolStock?.ecode) === 0 && Array.isArray(toolStock?.virtualtool);
        if (stopped)
            return finish();
        const vip = farmShopPrivileges(farm, now()).vipLevel;
        const farmLevel = Math.floor((Math.sqrt(1 + qty(user?.exp) / 25) - 1) / 2);
        const poolLevel = qty(pool.lv);
        let target = qty(rule.fish_feed);
        if (target === 99999) {
            target = missingOrderFish(await read('act_ios_dingdan', { act: 'index', platform: 14 })) ?? 0;
            if (target === 0) {
                const storage = await request('ncf', 'cgi_fish_user_rep', {}, 0);
                const stored = rows(storage?.ok ? storage.data : undefined);
                target = COIN_FISH[0];
                let most = 0;
                for (const id of COIN_FISH) {
                    target = id;
                    const count = qty(stored.find((row) => qty(row.fid) === id)?.num);
                    if (count <= most)
                        break;
                    most = count;
                }
            }
        }
        if (stopped)
            return finish();
        if (rule.fish_sell) {
            for (const buyway of [0, 1]) {
                const variant = buyway === 1 ? { buyway } : {};
                const storage = await request('ncf', 'cgi_fish_user_rep', variant);
                for (const item of rows(storage?.ok ? storage.data : undefined)) {
                    const id = qty(item.fid);
                    const num = qty(item.num);
                    if (id <= 0 || num <= 0 || integer(item.lock) !== 0)
                        continue;
                    await write('cgi_fish_sale', { fIds: id, num, flag: 'single', ...variant }, `出售成鱼 ${id}`, (data) => integer(data.number) !== undefined, 'ncf');
                    if (stopped)
                        return finish();
                }
                if (stopped)
                    return finish();
            }
        }
        const pairStages = selected(rule.xyfish_pair);
        const male = [];
        const female = [];
        let freeSpace = gamedata.fishPoolLevels().find((row) => row.level === poolLevel)?.capacity ?? 6;
        for (const fish of rows(pool.fish)) {
            const size = gamedata.fish(qty(fish.fid))?.capacity ?? 0;
            freeSpace -= size;
            const stage = qty(fish.g);
            const sex = qty(fish.sex);
            const slot = integer(fish.i);
            if (slot === undefined || slot < 0 || qty(fish.fid) <= 0)
                continue;
            if (pairStages.includes(stage) && sex > 0)
                (sex === 1 ? male : female).push(fish);
            else if (stage === 4 && (qty(fish.o) > 0 || qty(fish.l) > 0)) {
                if (await write('cgi_fish_harvest', { index: slot }, `收获鱼塘槽位 ${slot + 1}`, fishConfirmed))
                    freeSpace += size;
            }
            if (stopped)
                return finish();
        }
        if (bagRule.includes(1)) {
            for (const fry of bagRows) {
                const id = qty(fry.fId);
                const fish = gamedata.fish(id);
                if (qty(fry.type) !== 23 || !fish || fish.capacity <= 0 || (bagRule.includes(2) && fish.rare !== false))
                    continue;
                for (let amount = qty(fry.amount); amount > 0 && freeSpace >= fish.capacity; amount--) {
                    if (!await write('cgi_fish_plant', { fid: id }, `放养鱼苗 ${id}`, fishConfirmed))
                        break;
                    freeSpace -= fish.capacity;
                }
                if (stopped)
                    return finish();
                if (freeSpace <= 0)
                    break;
            }
        }
        let coupon = qty(user?.coupon);
        const coins = COIN_FISH.includes(target);
        const canBuy = coins || (COUPON_FISH.includes(target) && (target !== 225 || vip >= 2));
        const fish = canBuy ? gamedata.fish(target) : undefined;
        if (fish && fish.capacity > 0 && freeSpace >= fish.capacity && farmLevel >= fish.level && poolLevel >= fish.poolLevel) {
            const price = coins ? fish.buyPrice : fish.couponPrice;
            const affordable = price > 0 ? Math.floor((coins ? qty(user?.money) : coupon) / price) : 0;
            const num = Math.min(Math.floor(freeSpace / fish.capacity), affordable);
            if (num > 0) {
                const result = await write(coins ? 'cgi_fish_buy' : 'cgi_farm_buy_tools', coins ? { fid: target, num } : { tId: target, number: num, type: 23 }, `购买并放养鱼苗 ${target}`, (data) => Array.isArray(data.plantfish) && data.plantfish.length > 0, 'ncf');
                if (result)
                    coupon += qty(result.coupon);
            }
        }
        if (stopped)
            return finish();
        if (foodId > 0) {
            let amount = qty(bagRows.find((item) => qty(item.type) === 24 && qty(item.fId) === foodId)?.amount);
            if (amount > 0) {
                const fresh = await read('cgi_fish_index', { ownerId });
                // 01's numeric stage expiry never creates a receipt in the original host.
                const stageReceipts = sharedFarmRequests.getStore()?.module === 'fish' ? undefined : this.feedUntil;
                if (stageReceipts)
                    for (const [key, until] of stageReceipts) {
                        if (until <= now())
                            stageReceipts.delete(key);
                    }
                const currentFish = Array.isArray(fresh?.fish) ? fresh.fish : [];
                for (const [index, row] of currentFish.entries()) {
                    if (amount <= 0)
                        break;
                    const fish = record(row);
                    if (!fish)
                        continue;
                    const id = qty(fish.fid);
                    const planted = qty(fish.p);
                    if (planted <= 0)
                        continue;
                    const stageEnd = gamedata.fish(id)?.growthSeconds?.find((seconds) => planted + seconds > now());
                    if (stageEnd === undefined)
                        continue;
                    const key = `${index}:${id}:${stageEnd}`;
                    if (stageReceipts?.has(key))
                        continue;
                    const fed = await farmPluginRequest(cgi, 'nc', 'cgi_fish_fertilize', { index, tid: foodId });
                    if (fed.authExpired || fed.banUntil || fed.freqCooldownUntil || isRetryableError(fed.data)) {
                        return { ...finish(fed.message, false), stopped: fed };
                    }
                    const code = integer(record(fed.data)?.code);
                    if (fed.ok && code === 1) {
                        amount--;
                        stageReceipts?.set(key, planted + stageEnd);
                        actions++;
                        const label = `鱼塘槽位 ${index + 1} 使用鱼食 ${foodId}`;
                        noteAction(label);
                        log(label);
                    }
                    else {
                        const rejection = fishWriteRejection(fed);
                        if (!rejection)
                            return { ...finish(fed.message, false), stopped: fed };
                        log(`鱼塘槽位 ${index + 1} 使用鱼食 ${foodId}失败：${rejection}`);
                    }
                }
            }
        }
        if (stopped)
            return finish();
        if (pairStages.length) {
            const pair = await read('cgi_fish_pair', { act: 'index' });
            if (pair && integer(pair.ecode) === 0) {
                let maleFid = qty(rows(pair.list)[0]?.fid);
                if (maleFid === 0 && qty(pair.male_stamp) <= now() && male[0]) {
                    const inserted = await write('cgi_fish_pair', { act: 'putin', index: qty(male[0].i), type: 1 }, '公鱼入配对槽');
                    if (inserted)
                        maleFid = qty(male[0].fid);
                }
                const partner = rows(pair.pair_list)
                    .filter((row) => qty(row.id) > 0 && integer(row.gift) !== undefined)
                    .sort((a, b) => qty(a.gift) - qty(b.gift))[0];
                if (maleFid > 0 && partner)
                    await write('cgi_fish_pair', { act: 'get', id: qty(partner.id) }, '公鱼配对');
                const vip = qty(user?.vip);
                const slots = vip >= 6 ? [1, 2, 3] : vip > 0 ? [1, 2] : [1];
                for (const box of slots) {
                    const occupant = rows(pair.fish_pair).find((row) => qty(row.box) === box);
                    const stamp = qty(pair[box === 1 ? 'fmale_stamp' : `fmale_stamp${box}`]);
                    if (qty(occupant?.id) === 0 && stamp <= now() && female.length) {
                        const fish = female.shift();
                        await write('cgi_fish_pair', { act: 'putin', index: qty(fish.i), box, type: 2 }, `母鱼入配对槽 ${box}`);
                    }
                    else if (qty(occupant?.id) > 0 && integer(occupant?.stamp) === 0) {
                        await write('cgi_fish_pair', { act: 'get', box, type: 2 }, `领取母鱼配对槽 ${box}`);
                    }
                }
            }
        }
        if (stopped)
            return finish();
        const exchange = selected(rule.shop_exchange);
        if (exchange.length) {
            let rejected = false;
            for (const row of rows(shop.list)) {
                const id = qty(row.id);
                const index = integer(row.index);
                const price = integer(row.ex);
                if (integer(row.exnum) !== 0 || index === undefined || index < 0 || price === undefined || price < 0 || price > qty(pool.pearl))
                    continue;
                const constellation = id >= 192 && id <= 203;
                const fragment = qty(row.type) === 89 && id > 0 && (constellation ? exchange.includes(1) || exchange.includes(id) : exchange.includes(2));
                const liquid = qty(row.type) === 37 && ((id === 276 && exchange.includes(3)) ||
                    (id === 274 && exchange.includes(4)) || (id === 275 && exchange.includes(5)));
                if (!fragment && !liquid)
                    continue;
                if (!await write('cgi_fish_piece', { act: 'exchange', id: index }, `珍珠兑换物品 ${id}`))
                    rejected = true;
                if (stopped)
                    return finish();
            }
            if (!rejected && integer(shop.n) === 0)
                await write('cgi_fish_piece', { act: 'ref' }, '刷新鱼苗碎片商店');
        }
        let freeTimes = qty(shop.free_times);
        let freeStamp = qty(shop.free_stamp);
        for (let draw = 0; draw < 5 && freeTimes < 5 && freeStamp + 5 <= now(); draw++) {
            const result = await write('cgi_fish_pearl_gift', { type: 1, free: 1 }, '免费珍珠抽奖');
            if (!result || vip < 2 || integer(result.free_times) === undefined || integer(result.free_stamp) === undefined)
                break;
            freeTimes = qty(result.free_times);
            freeStamp = qty(result.free_stamp);
        }
        const pearls = qty(mussel.pearl);
        if (pearls > 0)
            await write('cgi_pearl_mussles', { act: 'harvest' }, `收获珍珠 ${pearls} 颗`);
        const level = qty(mussel.level);
        const upgrade = gamedata.musselLevel(level);
        const productive = qty(mussel.canProduct) === 1;
        if (!productive && level > 0 && level < 10 && upgrade && upgrade.requiredExperience > 0 &&
            qty(mussel.exp) >= upgrade.requiredExperience && qty(pool.pearl) >= upgrade.upgradePearls) {
            await write('cgi_pearl_mussles', { act: 'levelup' }, `珍珠蚌升至 ${level + 1} 级`);
        }
        const care = selected(rule.mussel_hungry);
        if (care.includes(1) && toolsKnown && tools && !stopped) {
            const sick = qty(mussel.isSick);
            if (sick === 1 || sick === 2) {
                const id = [291, 290, 289].find((food) => tools.includes(food));
                if (id)
                    await write('cgi_pearl_mussles', { act: 'sick', id }, `治疗珍珠蚌（道具 ${id}）`);
            }
            else if (!productive && pearls === 0) {
                let id = [288, 287, 286, 285].find((food) => tools.includes(food));
                if (!id && care.includes(285) && coupon >= 300) {
                    const bought = await write('cgi_pearl_mussles', { act: 'buy', id: 285, num: 1 }, '购买普通蚌食');
                    if (bought)
                        id = 285;
                }
                if (id)
                    await write('cgi_pearl_mussles', { act: 'feed', id }, `喂养珍珠蚌（道具 ${id}）`);
            }
        }
        if (rule.piece_compose) {
            for (const piece of rows(pool.piece)) {
                const id = qty(piece.fid);
                const needed = gamedata.fish(id)?.composePieces ?? 0;
                if (id <= 0 || needed <= 0)
                    continue;
                for (let count = qty(piece.num); count >= needed; count -= needed) {
                    if (!await write('cgi_fish_piece', { act: 'compose', id }, `合成鱼苗 ${id}`))
                        break;
                }
            }
        }
        return finish();
    }
}
