import { setTimeout as delay } from 'node:timers/promises';
import { desktopDescendingLevels } from '../../qq/gamedata.js';
import { experienceDay, experienceInteger as integer } from '../experience.js';
import { farmFriendId } from './farmFriends.js';
import { readFarmFruitRows, sellTimeFruitBatches } from './farmFruitStorage.js';
import { ranchOptionalInt64, ranchTextIsZero } from './ranchInventoryFields.js';
const yardBookTarget = 15;
const yardTreasureQualities = ['蓝色', '紫色', '金色', '暗金'];
const yardQualityNames = new Map(yardTreasureQualities.map((name, index) => [String(index + 3), name]));
const yardTreasureTypes = ['酒', '美食', '茶'];
function record(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
function rows(value) {
    if (Array.isArray(value))
        return value.flatMap((item) => {
            const row = record(item);
            return row ? [row] : [];
        });
    const source = record(value);
    if (source)
        return Object.entries(source).flatMap(([key, item]) => {
            const row = record(item);
            return row ? [{ ...row, _key: key }] : [];
        });
}
function positive(value) {
    const n = integer(value);
    if (n !== undefined && n > 0)
        return n;
}
function text(value) {
    return typeof value === 'string' && value.trim() ? value : undefined;
}
export function timeYardBlocked(reply) {
    return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
}
export function timeYardReply(reply) {
    if (!reply.ok || timeYardBlocked(reply))
        return undefined;
    const data = record(reply.data);
    if (integer(data?.ecode) === 0)
        return data;
}
function claimedCount(value) {
    const bits = integer(value);
    if (bits === undefined || bits < 0)
        return undefined;
    let remaining = BigInt(bits);
    let count = 0;
    while (remaining !== 0n) {
        remaining &= remaining - 1n;
        count++;
    }
    return count;
}
export function nextTimeYardFavor(favor, flag, catalog) {
    const level = integer(favor);
    const claimed = claimedCount(flag);
    const threshold = claimed === undefined ? undefined : integer(catalog.roleHanGandu?.[claimed]);
    if (level !== undefined && claimed !== undefined && threshold !== undefined && level >= threshold)
        return claimed + 1;
}
function likedYardProducts(value) {
    const ids = typeof value === 'string' ? value.split(',').map((entry) => entry.split('_')[1])
        : Array.isArray(value) ? value.map((entry) => record(entry)?.id) : [];
    return ids.flatMap((value) => {
        const id = positive(value);
        return id === undefined ? [] : [id];
    });
}
function parseYardGuest(row, catalog) {
    const npcId = positive(row.npc_id ?? row.npcid ?? row._key);
    if (!npcId)
        return;
    const role = catalog.role?.[`id${npcId}`];
    const hobbyId = positive(row.hobby);
    return {
        npcId, name: text(row.name) ?? role?.name ?? `NPC #${npcId}`, favor: row.favor_lv, flag: row.favor_flag,
        hobby: hobbyId === undefined ? undefined : yardTreasureTypes[hobbyId - 1], hobbyId, roomId: integer(row.roomid),
        giftListId: row.npc_id,
        giftCount: Math.max(0, integer(row.giftcount) ?? 0), giftLimit: positive(row.npc_power) ?? 0,
        likes: likedYardProducts(role?.likeItems ?? row.likeItems),
    };
}
export function parseTimeYard(home, catalog = {}) {
    const npcs = (rows(home.npclist) ?? []).flatMap(row => {
        const guest = parseYardGuest(row, catalog);
        return guest ? [guest] : [];
    });
    const npcById = new Map(npcs.map((npc) => [npc.npcId, npc]));
    const rooms = (rows(home.roomlist ?? home.room ?? home.rooms) ?? []).flatMap((row) => {
        const roomId = positive(row.roomid ?? row.id ?? row._key);
        if (!roomId)
            return [];
        const roomStatus = integer(row.roomstatus ?? row.status);
        const npcId = positive(row.vistorid ?? row.npcid ?? row.npc_id) ?? 0;
        const npc = npcById.get(npcId);
        return [{
                roomId, roomStatus, npcId,
                name: text(row.name) ?? catalog.roomName?.[roomId - 1] ?? `房间 #${roomId}`,
                npcName: text(row.vistorname ?? row.npcname) ?? npc?.name ?? (npcId ? `NPC #${npcId}` : '空闲'),
                money: integer(row.giftnum ?? row.money ?? row.silver) ?? 0,
                status: roomStatus === 2 ? '可收收益' : roomStatus === 1 ? '住店中' : roomStatus === 0 ? '空闲' : '未知',
                canCollect: roomStatus === 2, canTalk: roomStatus === 1 && npcId > 0,
                giftId: npc && nextTimeYardFavor(npc.favor, npc.flag, catalog),
                hobby: integer(row.vistorhobby) ?? 0, endAt: positive(row.endts),
            }];
    });
    return {
        rooms, npcs, canDraw: integer(home.oncegift) === 0,
        prosperity: integer(home.fanrong),
        stallListings: integer(home.uplimit), stallTrades: integer(home.exlimit),
        silver: integer(home.vt_silver) ?? integer(home.silver ?? home.money ?? home.coin) ?? 0,
        level: integer(home.level ?? home.lv ?? home.yard_lv) ?? 0,
    };
}
/** getYardIndex reverses the NPC list and assigns hobbies from the first matching room before yardSnapshot. */
export function pluginYardVisitorsSnapshot(home, fromHomepage = true, initialRooms = rows(home.roomlist) ?? []) {
    const list = rows(home.roomlist) ?? [];
    const hobby = (value) => yardTreasureTypes[Number(value) - 1] ?? '-';
    const rooms = list.map(room => ({
        roomid: room.roomid, status: Number(room.roomstatus) === 1 ? '住店' : Number(room.roomstatus) === 2 ? '待结账' : '空闲',
        name: String(room.vistorname || '-'), hobby: hobby(room.vistorhobby),
    }));
    const visitors = rows(home.npclist) ?? [];
    if (fromHomepage && Array.isArray(home.npclist))
        visitors.reverse();
    const npcs = visitors.map(npc => {
        const room = list.find(entry => entry.vistorid == npc.npc_id);
        return { name: (npc.name || npc.npc_id),
            where: room ? `房${room.roomid}${Number(room.roomstatus) === 2 ? '·待结账' : ''}` : '闲逛',
            hobby: hobby(fromHomepage ? initialRooms.find(entry => entry.vistorid == npc.npc_id)?.vistorhobby : npc.hobby), gift: `${Number(npc.giftcount) || 0}/${Number(npc.npc_power) || 0}` };
    });
    return { rooms, npcs };
}
const yardTaskTypeNames = ['住店', '探宝', '进度', '进度', '进度', '稻米', '闲聊', '小摊', '兑换', '供奉', '其他'];
function yardBackgiftIds(catalog) {
    return new Set(catalog.NPC?.flatMap(npc => String(npc.backgift || '').split(',').map(gift => gift.split('_')[1])));
}
function pluginYardQuality(item, isBackgift) {
    // initYardConfig corrects the spelling only for products referenced by an NPC backgift.
    return Object.hasOwn(item, 'quality') || !isBackgift ? item.quality : item.qulity;
}
export function pluginYardMetrics(home, badge, activity) {
    return {
        prosperity: Number(home.fanrong) || 0, listings: Number(home.uplimit) || 0, trades: Number(home.exlimit) || 0,
        prosperityMax: badge && (Number(badge.curfrmax) || 0),
        compasses: activity && (Number(activity.vt22001) || 0), draws: activity && (Number(activity.drawcount) || 0),
    };
}
export function pluginYardLists(home, catalog) {
    const tasks = (rows(home.tasklist) ?? []).map(task => ({
        name: (task.name || task.taskid),
        type: yardTaskTypeNames[Number(task.tasktype)] ?? '其他',
        progress: task.totalnum == null ? '' : `${Number(task.taskcurnum) || 0}/${task.totalnum}`,
        desc: String(task.desc || ''),
    }));
    const productName = (id) => Number(id) > 0 ? catalog.product?.[Number(id)]?.name ?? '-' : '-';
    const stands = (rows(home.xiaotanlist) ?? []).map(row => ({
        stand: row.xtid, up: productName(row.itemid), want: productName(row.needid),
        status: Number(row.exstatus) > 0 ? '可收取' : Number(row.itemid) > 0 ? '求购中' : '空摊',
    }));
    const backgifts = yardBackgiftIds(catalog);
    const treasures = Object.entries(catalog.product ?? {}).map(([id, item]) => ({
        name: item.name, type: yardTreasureTypes[Number(item.type) - 1] ?? '-',
        quality: yardQualityNames.get(String(pluginYardQuality(item, backgifts.has(id)))) ?? '?',
        num: Number(home[`vt_${id}`]) || 0,
    }));
    return { tasks, stands, treasures };
}
export function parseTimeYardStalls(home, catalog) {
    return (rows(home.xiaotanlist) ?? []).flatMap((row) => {
        const id = positive(row.xtid);
        if (id === undefined)
            return [];
        const itemId = positive(row.itemid);
        const wantedId = positive(row.needid);
        const completed = positive(row.exstatus) !== undefined;
        const status = completed ? '可收取' : itemId ? '求购中' : '空摊';
        return [{ id, itemId, status, canCollect: completed && itemId !== undefined,
                item: itemId === undefined ? undefined : catalog.product?.[itemId]?.name ?? `珍品 #${itemId}`,
                wanted: wantedId === undefined ? undefined : catalog.product?.[wantedId]?.name ?? `珍品 #${wantedId}`,
            }];
    });
}
export function parseTimeYardTreasureInventory(home, catalog) {
    const book = new Map();
    for (const row of rows(home.booklist) ?? []) {
        const id = positive(row.itemid);
        if (id !== undefined)
            book.set(id, row);
    }
    const productIds = Object.keys(catalog.product ?? {}).map(Number).filter((id) => Number.isSafeInteger(id) && id > 0);
    const ids = new Set([...productIds, ...book.keys()]);
    return [...ids].sort((a, b) => a - b).map((id) => {
        const product = catalog.product?.[id];
        const entry = book.get(id);
        const quality = integer(entry?.quality ?? product?.quality ?? product?.qulity) ?? 0;
        const type = integer(product?.type ?? entry?.type) ?? 0;
        return {
            id, name: text(entry?.name) ?? product?.name ?? `珍品 #${id}`,
            type: yardTreasureTypes[type - 1], quality: yardTreasureQualities[quality - 3],
            stock: integer(home[`vt_${id}`]) ?? (product ? 0 : undefined),
            activated: integer(entry?.itemnum), available: integer(entry?.unusenum),
        };
    });
}
export function parseTimeYardTasks(data, pluginDispatch = false) {
    return rows(data.tasklist ?? data.tasks ?? data.task)?.flatMap((row, index) => {
        const npcId = positive(row.npcid);
        if (!npcId)
            return [];
        const taskType = integer(row.tasktype);
        const sourceTaskId = positive(row.taskid ?? row.id);
        const current = integer(row.taskcurnum);
        const total = integer(row.totalnum);
        const [item, count] = (taskType === 1 ? text(row.totalnum) ?? '' : '').split(/[_,]/);
        const itemId = positive(item);
        const itemCount = positive(count);
        const complete = current !== undefined && total !== undefined && current > 0 && current >= total;
        const reward = (text(row.rewardstr ?? row.reward) ?? '').split(',').map((item) => item.split('_').at(-1)?.trim()).filter(Boolean).join(' · ');
        return [{
                npcId, roomId: positive(row.roomid), taskId: sourceTaskId ?? index + 1,
                ...(sourceTaskId === undefined ? {} : { sourceTaskId }),
                taskType, npcType: integer(row.npctype), current, total, complete,
                ...(itemId && itemCount ? { itemRequirement: { itemId, count: itemCount } } : {}),
                title: text(row.desc ?? row.title ?? row.name) ?? `小院任务 #${index + 1}`,
                description: text(row.desc), guestName: row.name, reportedTaskId: row.taskid, reward,
                ...(pluginDispatch ? {
                    dispatchType: row.tasktype,
                    submissionRoom: typeof row._roomid === 'string' || typeof row._roomid === 'number' ? row._roomid : undefined,
                    simpleTaskReady: typeof row.taskcurnum === 'string' && typeof row.totalnum === 'string'
                        ? row.taskcurnum >= row.totalnum : Number(row.taskcurnum) >= Number(row.totalnum),
                } : {}),
                status: complete ? '可交付' : '进行中',
            }];
    });
}
function pluginYardGiftMode(value) {
    const mode = integer(value);
    return mode === 1 || mode === 2 ? mode : 0;
}
function yardKeywords(value) {
    return typeof value === 'string' ? value.trim().split(/[,，;；|]+/).filter(Boolean) : [];
}
function yardForbiddenNpcs(value) {
    if (typeof value !== 'string')
        return [];
    return [...new Set(value.trim().split(/[,，;；\s|]+/).map(positive).filter((id) => id !== undefined))];
}
export function farmTimeYardVisitors(options) {
    return { mode: options.yardUsePluginVisitorRules ? 'shark' : 'desktop', enabled: options.yardAutoVisitorTasks,
        abandon: yardKeywords(options.yardAbandonTasks),
        fixedRoom: options.yardFixedRoomCheckIn !== false, forbiddenNpcs: yardForbiddenNpcs(options.yardForbiddenNpcs),
        keepTreasures: yardKeywords(options.yardKeepTreasures), giftMode: pluginYardGiftMode(options.yardPluginGiftMode ?? 1),
        claimFavor: options.yardPluginClaimFavor ?? true };
}
export function sharkTimeYardVisitors(rule, fallback) {
    return { mode: 'shark', enabled: Boolean(rule.yard_auto_visitor_tasks ?? true), abandon: yardKeywords(String(rule.yard_abandon_tasks || '')),
        fixedRoom: Boolean(rule.yard_fixed_room_check_in ?? true), forbiddenNpcs: String(rule.yard_forbidden_npcs || '').trim()
            .split(/[,，;；\s|]+/).map(Number).filter(id => id > 0),
        keepTreasures: yardKeywords(String(rule.yard_keep_treasures || '')),
        giftMode: pluginYardGiftMode(rule.yard_gift_giving_rule ?? fallback?.yardPluginGiftMode ?? 1),
        claimFavor: Boolean(rule.yard_auto_claim_favor ?? fallback?.yardPluginClaimFavor ?? true) };
}
function matchesYardKeywords(text, keywords) {
    return text !== undefined && keywords.some((keyword) => text.includes(keyword));
}
function submittedYardQualities(value) {
    if (!Array.isArray(value))
        return new Set();
    return new Set(value.flatMap((entry) => {
        const quality = integer(entry);
        return quality !== undefined && yardTreasureQualities[quality - 3] ? [quality] : [];
    }));
}
export function farmTimeYardTreasures(options) {
    return { offering: options.yardAutoGongfeng, orchid: options.yardAutoGongfengLj,
        sale: options.yardAutoSellTreasure, exchange: options.yardAutoExchangeTreasure,
        single: options.yardTreasureSingle, ten: options.yardTreasureTen, drawLimit: integer(options.yardTreasureMax) ?? 0,
        claimRewards: options.yardAutoClaimTreasureReward, claimBadge: options.yardAutoClaimBadge,
        submitQualities: submittedYardQualities(options.yardSubmitTreasureQualities) };
}
export function sharkTimeYardTreasures(rule) {
    return { source: 'shark', offering: Boolean(rule.yard_auto_gongfeng), orchid: Boolean(rule.yard_auto_gongfeng_lj),
        sale: Boolean(rule.yard_auto_sell_treasure), exchange: Boolean(rule.yard_auto_exchange_treasure),
        single: Boolean(rule.yard_treasure_single), ten: Boolean(rule.yard_treasure_ten), drawLimit: Number(rule.yard_treasure_max) || 0,
        claimRewards: Boolean(rule.yard_auto_claim_treasure_reward ?? true), claimBadge: Boolean(rule.yard_auto_claim_badge ?? true),
        submitQualities: submittedYardQualities(rule.yard_submit_treasures) };
}
export function timeYardTreasuresEnabled(options) {
    return options.offering || options.sale || options.exchange || options.single || options.ten || options.claimRewards || options.claimBadge
        || options.submitQualities.size > 0;
}
const completeTaskTypes = new Set([1, 2, 4, 5, 6, 7, 9, 10]);
const cancelIncompleteTypes = new Set([2, 4, 9]);
const visitPowerThreshold = 10;
function yardAcceptedTaskLog(task, result) {
    const reward = Array.isArray(result.pkg) && result.pkg.length ? '，获得奖励' : '';
    return `庭院任务提交完成[${task.reportedTaskId},${task.taskType},${task.guestName}]${reward}`;
}
const pendingYardTask = { complete: false };
/** 0x74d978 reads absolute gift and crop stocks from the yard and exchange replies. */
function updateTimeYardStock(stock, data) {
    for (const [key, value] of Object.entries(data)) {
        const amount = integer(value);
        if (/^(vt|crop)_\d+$/.test(key) && amount !== undefined && amount >= 0)
            stock.set(key, amount);
    }
}
function updateExistingYardFields(home, stock, reply) {
    const changes = Object.fromEntries(Object.entries(reply).filter(([key]) => Object.hasOwn(home, key)));
    Object.assign(home, changes);
    updateTimeYardStock(stock, changes);
}
function yardStock(stock, kind, id) {
    return stock.get(`${kind}_${id}`) ?? 0;
}
function yardProductCount(stock, product) {
    const { needCrop, needCropNum } = product;
    const exchangeable = needCrop && needCropNum ? Math.floor(yardStock(stock, 'crop', needCrop) / needCropNum) : 0;
    return yardStock(stock, 'vt', product.id) + exchangeable;
}
function yardProducts(catalog) {
    return Object.entries(catalog.product ?? {}).flatMap(([key, item]) => {
        const id = positive(key);
        return id === undefined ? [] : [{ ...item, id }];
    });
}
function bestYardProduct(products, quality, stock) {
    let best;
    let count = 0;
    for (const product of products) {
        if (product.qulity !== quality)
            continue;
        const capacity = yardProductCount(stock, product);
        if (capacity > count) {
            count = capacity;
            best = product;
        }
    }
    return best;
}
export function timeYardWriteUnknown(reply) {
    const code = integer(record(reply.data)?.ecode);
    return code === undefined || code === -10000 || (code === 0 && !reply.ok);
}
export function timeFarmReplyOutcome(reply) {
    const data = record(reply.data);
    if (timeYardBlocked(reply) || !data || String(data.errorType).toLowerCase() === 'timeout')
        return 'unknown';
    if (ranchTextIsZero(data.ecode))
        return reply.ok ? 'confirmed' : 'unknown';
    const code = ranchOptionalInt64(data.ecode);
    return code === undefined || code === -10000n ? 'unknown' : 'rejected';
}
/** 0x6d333f marks the cached land withered when its current season is the last. */
export function finalTimeHarvestIds(reply, catalog, mature) {
    const final = new Set();
    const lands = record(record(reply.data)?.res)?.farmlandstatus;
    if (timeFarmReplyOutcome(reply) !== 'confirmed' || !Array.isArray(lands))
        return final;
    for (const row of lands) {
        const crop = catalog.crop(integer(row?.a) ?? 0);
        if (!crop)
            break;
        const land = mature.find(item => item.id === integer(row?.landid));
        if (land && crop.id === land.cropId && (land.season ?? 0) + 1 === crop.harvestNum)
            final.add(land.id);
    }
    return final;
}
/** 0x6d3239 clears only the land IDs acknowledged in the batch response. */
export function dugTimeLandIds(reply) {
    const ids = new Set();
    if (timeFarmReplyOutcome(reply) !== 'confirmed')
        return ids;
    const lands = record(record(reply.data)?.res)?.farmlandstatus;
    if (Array.isArray(lands)) {
        for (const land of lands) {
            const id = integer(land?.landid);
            if (id !== undefined && id > 0)
                ids.add(id);
        }
    }
    return ids;
}
/** 0x748e4c–0x748e9d only sells surplus rice after time-farm harvest with a low silver balance. */
export async function sellTimeFarmRice(cgi, options, silver, catalog) {
    const riceId = 6085;
    const ordinary = await cgi.getUserCrop();
    if (timeYardBlocked(ordinary))
        return { sold: 0, stopped: ordinary };
    const purchased = await cgi.getUserCrop(false, 1);
    if (timeYardBlocked(purchased))
        return { sold: 0, stopped: purchased };
    const balance = ranchOptionalInt64(silver);
    if (!options.timeAutoSellRice || !options.autoTimeLimitedSeed || balance === undefined || balance >= 120000n)
        return { sold: 0 };
    const a = ordinary.ok && readFarmFruitRows(ordinary.data, catalog);
    const b = purchased.ok && readFarmFruitRows(purchased.data, catalog, 1);
    if (!a || !b)
        return { sold: 0 };
    const crop = desktopDescendingLevels([...a, ...b]).find(row => row.id === riceId && row.num > 0);
    if (!crop || crop.state === '已锁定')
        return { sold: 0 };
    const available = crop.num;
    let sold = 0;
    const batch = await sellTimeFruitBatches(cgi, riceId, available, () => true, (data, count) => {
        sold += Math.min(count, positive(data.num) ?? count);
    });
    return { sold, ...(batch.stopped && { stopped: batch.stopped }) };
}
async function exchangeOneYardGift(cgi, stock, itemId, recipe) {
    const reply = await cgi.farmTimeExCrop(itemId);
    const exchanged = timeYardReply(reply);
    if (exchanged)
        countYardOffering(stock, exchanged, itemId, recipe);
    return reply;
}
function countYardOffering(stock, exchanged, itemId, recipe) {
    stock.set(`vt_${itemId}`, yardStock(stock, 'vt', itemId) + 1);
    if (recipe?.needCrop && recipe.needCropNum) {
        const key = `crop_${recipe.needCrop}`;
        const balance = stock.get(key);
        if (balance !== undefined)
            stock.set(key, Math.max(0, balance - recipe.needCropNum));
    }
    updateTimeYardStock(stock, exchanged);
}
const orchidOffering = { name: '蕙肴兰藉', needCrop: 6263, needCropNum: 12, type: 2, quality: 5, qulity: 5, god: 1 };
const offeringGodNames = ['酒神', '食神', '茶神'];
/** yardCalczp snapshots each recipe before any offerings are submitted. */
async function offerPluginYardProducts({ cgi, onAction }, home, stock, products, missing, allowPartial = false) {
    const plan = new Map();
    let capacity = 0;
    for (const product of products) {
        const crop = positive(product.needCrop), units = positive(product.needCropNum);
        if (!crop || !units)
            continue;
        const count = Math.floor(yardStock(stock, 'crop', crop) / units);
        capacity += count;
        plan.set(product.id, { product, count });
    }
    let offered = 0;
    if (!allowPartial && missing !== undefined && capacity < missing)
        return { offered };
    for (const [id, { product, count }] of [...plan].sort(([a], [b]) => a - b)) {
        for (let i = 0; i < count; i++) {
            if (missing !== undefined && offered >= missing)
                return { offered };
            const reply = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'excrop', itemid: id });
            if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
                return { offered, stopped: reply };
            const result = timeYardReply(reply);
            if (!result)
                break;
            updateExistingYardFields(home, stock, result);
            offered++;
            onAction(`庭院供奉：${offeringGodNames[product.god ?? -1] || '神'}[${product.needCrop}x${product.needCropNum} → ${product.name}]成功`);
            await delay(yardOfferingDelayMs);
        }
    }
    return { offered };
}
/** plantEngine 88584–89060 uses the current crop balances to offer one item per request. */
async function runIndependentYardOfferings(context, home, stock) {
    const { cgi, catalog, onAction } = context;
    const plan = yardProducts(catalog).flatMap((product) => {
        const needCrop = positive(product.needCrop);
        const needCropNum = positive(product.needCropNum);
        if (!needCrop || !needCropNum)
            return [];
        return [{ product, needCrop, needCropNum, planned: Math.floor(yardStock(stock, 'crop', needCrop) / needCropNum) }];
    });
    for (const { product, needCrop, needCropNum, planned } of plan) {
        const { id } = product;
        for (let index = 0; index < planned && yardStock(stock, 'crop', needCrop) >= needCropNum; index++) {
            const reply = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'excrop', itemid: id });
            if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
                return reply;
            const confirmed = timeYardReply(reply);
            if (!confirmed)
                break;
            countYardOffering(stock, confirmed, id, product);
            Object.assign(home, confirmed);
            onAction(`时光庭院供奉 ${product.name ?? `#${id}`}`);
        }
    }
}
function consumeYardBookItems(home, used, confirmed) {
    if (!rows(confirmed.booklist)) {
        home.booklist = (rows(home.booklist) ?? []).map((entry) => {
            const id = positive(entry.itemid);
            const count = id === undefined ? 0 : used.get(id) ?? 0;
            if (!count)
                return entry;
            return { ...entry, unusenum: Math.max(0, (integer(entry.unusenum) ?? count) - count) };
        });
    }
    Object.assign(home, confirmed);
}
export async function readYardTreasure(cgi) {
    const query = await cgi.callShark('nc', 'query', { act: 2275001 });
    if (timeYardBlocked(query))
        return { stopped: query };
    const data = record(query.data);
    // yardGetMbxz also accepts a response carrying the activity inventory.
    return { info: timeYardReply(query) ?? (data?.vt22001 != null ? data : undefined) };
}
const treasureRewardThresholds = [100, 300, 600, 1000];
const yardPluginActionDelayMs = 2000;
const yardOfferingDelayMs = 1000;
function yardTaskDeficit(task) {
    if (task.current === undefined || task.total === undefined || task.current < 0 || task.total < 0)
        return undefined;
    return Math.max(0, task.total - task.current);
}
function yardOfferingCapacity(stock, products) {
    const remaining = new Map();
    let capacity = 0;
    for (const { needCrop, needCropNum } of products) {
        if (!needCrop || !needCropNum)
            continue;
        const balance = remaining.get(needCrop) ?? yardStock(stock, 'crop', needCrop);
        const count = Math.floor(balance / needCropNum);
        capacity += count;
        remaining.set(needCrop, balance - count * needCropNum);
    }
    return capacity;
}
async function offerYardTaskItems({ cgi, onAction }, home, stock, products, needed) {
    let count = 0;
    for (const product of products) {
        const { needCrop, needCropNum, id } = product;
        if (!needCrop || !needCropNum)
            continue;
        while (count < needed && yardStock(stock, 'crop', needCrop) >= needCropNum) {
            const offered = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'excrop', itemid: id });
            if (timeYardBlocked(offered) || timeYardWriteUnknown(offered))
                return { count, stopped: offered };
            const result = timeYardReply(offered);
            if (!result)
                break;
            countYardOffering(stock, result, id, product);
            Object.assign(home, result);
            count++;
            onAction(`时光小院任务供奉 ${product.name ?? `#${id}`}`);
            await delay(yardOfferingDelayMs);
        }
        if (count === needed)
            break;
    }
    return { count };
}
async function confirmPluginYardTaskProgress(cgi, task) {
    const progress = await cgi.farmTimeYardTaskHome();
    if (timeYardBlocked(progress))
        return { ...pendingYardTask, stopped: progress };
    const data = timeYardReply(progress);
    const latest = data && parseTimeYardTasks(data)?.find((entry) => entry.taskType === task.taskType && entry.npcId === task.npcId
        && (task.sourceTaskId === undefined || entry.sourceTaskId === task.sourceTaskId) && entry.total === task.total);
    return { complete: latest !== undefined && yardTaskDeficit(latest) === 0 };
}
function fixedYardRoom(catalog, npcId) {
    const name = catalog.role?.[`id${npcId}`]?.name;
    return name ? Object.values(catalog.UpStarEffect ?? {}).find((entry) => entry.NPC === name)?.roomName : undefined;
}
function updateYardNpc(home, result, npcId, patch) {
    Object.assign(home, result);
    const npcs = rows(home.npclist);
    if (!npcs)
        return;
    for (const entry of npcs) {
        if (positive(entry.npc_id ?? entry.npcid ?? entry._key) === npcId)
            Object.assign(entry, patch);
    }
    if (!Array.isArray(home.npclist))
        home.npclist = npcs;
}
function updateYardStall(home, result, xtid, patch) {
    Object.assign(home, result);
    if (rows(result.xiaotanlist))
        return;
    home.xiaotanlist = (rows(home.xiaotanlist) ?? []).map((row) => positive(row.xtid) === xtid ? { ...row, ...patch } : row);
}
function yardStallPairs(catalog, keep) {
    const products = yardProducts(catalog);
    const byHobby = new Map();
    for (const product of products) {
        const hobby = positive(product.type);
        if (hobby === undefined)
            continue;
        const group = byHobby.get(hobby) ?? [];
        group.push(product);
        byHobby.set(hobby, group);
    }
    const pairs = new Map();
    for (const product of products) {
        if (product.type === undefined || matchesYardKeywords(product.name, keep))
            continue;
        const position = byHobby.get(product.type)?.indexOf(product) ?? -1;
        if (position < 0)
            continue;
        const targets = [...byHobby.entries()].flatMap(([hobby, group]) => hobby !== product.type && group[position] ? [group[position]] : []).sort((a, b) => a.id - b.id);
        if (targets.length > 0)
            pairs.set(product.id, { product, targets });
    }
    return pairs;
}
/** plantEngine 93877: the plugin uses the item id and quantity in totalnum, then checks actual vt stock. */
async function pluginYardTreasureTask(context, home, stock, task) {
    const { itemRequirement } = task;
    if (!itemRequirement)
        return pendingYardTask;
    const { itemId, count } = itemRequirement;
    const product = context.catalog.product?.[itemId];
    if (!product)
        return pendingYardTask;
    const deficit = count - yardStock(stock, 'vt', itemId);
    if (deficit > 0 && product.needCrop && product.needCropNum && product.needCropNum > 0) {
        const available = Math.floor(yardStock(stock, 'crop', product.needCrop) / product.needCropNum);
        const wanted = Math.min(deficit, available);
        if (wanted > 0) {
            const { stopped } = await offerPluginYardProducts(context, home, stock, [{ ...product, id: itemId }], wanted);
            if (stopped)
                return { ...pendingYardTask, stopped };
        }
    }
    return { complete: yardStock(stock, 'vt', itemId) >= count };
}
/** plantEngine 95860 sells exactly the deficit from the unlocked warehouse inventory. */
async function pluginYardRiceTask({ cgi, onAction, onInfo }, task) {
    const deficit = yardTaskDeficit(task);
    if (deficit === undefined)
        return pendingYardTask;
    if (deficit === 0)
        return { complete: true };
    const inventory = await cgi.callShark('nc', 'cgi_farm_getusercrop', { f: 1 });
    if (timeYardBlocked(inventory))
        return { ...pendingYardTask, stopped: inventory };
    const lines = inventory.ok && Array.isArray(inventory.data) ? inventory.data : timeYardReply(inventory)?.crop;
    const rice = (rows(lines) ?? []).find((row) => positive(row.cId) === 6085);
    if (!rice)
        return pendingYardTask;
    if (Number(rice.isLock) === 1) {
        onInfo?.('庭院出售稻米任务：仓库水稻已锁定，跳过出售');
        return pendingYardTask;
    }
    if (!(Number(rice.amount || 0) >= deficit))
        return pendingYardTask;
    const sale = await cgi.callShark('nc', 'cgi_farm_time_space', { act: 'sell', cropid: 6085, num: deficit, type: 1 });
    if (timeYardBlocked(sale) || timeYardWriteUnknown(sale))
        return { ...pendingYardTask, stopped: sale };
    const confirmed = timeYardReply(sale);
    if (!confirmed)
        return pendingYardTask;
    onAction(`庭院任务出售水稻x${deficit}成功`);
    await delay(yardPluginActionDelayMs);
    return { complete: true };
}
async function pluginYardChatTask({ cgi, onAction }, home) {
    const guest = rows(home.roomlist)?.find(room => Number(room.roomstatus) === 1);
    const id = guest?.vistorid;
    if (!guest || (typeof id !== 'number' && typeof id !== 'string') || !positive(id))
        return pendingYardTask;
    const chat = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'talk', npcid: id });
    if (timeYardBlocked(chat) || timeYardWriteUnknown(chat))
        return { ...pendingYardTask, stopped: chat };
    if (!timeYardReply(chat))
        return pendingYardTask;
    onAction(`庭院闲聊：和${guest.vistorname}(${id},房${guest.roomid})`);
    return { complete: true };
}
async function pluginYardOfferingTask(context, home, stock, task) {
    const deficit = yardTaskDeficit(task);
    if (deficit === undefined)
        return pendingYardTask;
    if (deficit === 0)
        return { complete: true };
    const products = yardProducts(context.catalog);
    const { offered, stopped } = await offerPluginYardProducts(context, home, stock, products, deficit);
    return { complete: offered === deficit, stopped };
}
async function performPluginYardExchanges({ cgi, onAction, catalog }, home, stock, products, remaining) {
    for (const product of products) {
        const search = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'searchxt', upid: 0, needid: product.id });
        if (timeYardBlocked(search))
            return { complete: false, stopped: search };
        const friends = timeYardReply(search)?.friends;
        if (!Array.isArray(friends))
            continue;
        for (const entry of friends) {
            const fuin = farmFriendId(record(entry)?.uin);
            if (!fuin)
                continue;
            const view = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'xiaotan', fuin, type: 5 });
            if (timeYardBlocked(view))
                return { complete: false, stopped: view };
            const offers = timeYardReply(view)?.xiaotanlist;
            if (!Array.isArray(offers))
                continue;
            for (const row of offers) {
                const offer = record(row);
                if (!offer || offer.exstatus == null || Number(offer.exstatus) !== 0 || Number(offer.needid) !== product.id
                    || Number(offer.itemnum) !== 1)
                    continue;
                const id = offer.xtid;
                if ((typeof id !== 'string' && typeof id !== 'number') || !positive(id))
                    continue;
                const swap = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'xiaotan', type: 3, xtid: id, fuin });
                if (timeYardBlocked(swap) || timeYardWriteUnknown(swap))
                    return { complete: false, stopped: swap };
                const result = timeYardReply(swap);
                if (!result)
                    continue;
                home.exlimit = result.exlimit;
                for (const [item, count] of [[result.itemid, result.itemnum], [result.needid, result.neednum]]) {
                    if (!positive(item))
                        continue;
                    const key = 'vt_' + String(item);
                    home[key] = count;
                    stock.set(key, integer(count) ?? 0);
                }
                onAction(`庭院摆摊兑换[${catalog.product?.[Number(offer.itemid)]?.name} → ${product.name}]成功`);
                await delay(yardPluginActionDelayMs);
                if (--remaining === 0)
                    return pendingYardTask;
                if (yardStock(stock, 'vt', product.id) <= 0)
                    break;
            }
        }
    }
    return pendingYardTask;
}
/** plantEngine 106979 searches by the item we give, then verifies each friend's offer. */
async function exchangeFriendYardStalls({ cgi, catalog, onAction }, home, stock, task, source) {
    const remaining = pendingYardTask;
    if (task.current === undefined || task.total === undefined || task.current < 0 || task.total < 1)
        return remaining;
    let need = task.total - task.current;
    if (need <= 0)
        return { complete: true };
    let used = integer(home.exlimit) ?? 0;
    if (used < 0 || used > 20 - task.total)
        return remaining;
    const products = yardProducts(catalog).sort((a, b) => yardStock(stock, 'vt', b.id) - yardStock(stock, 'vt', a.id));
    const available = products.reduce((sum, product) => sum + yardStock(stock, 'vt', product.id), 0);
    const missing = need - available;
    if (missing > 0) {
        if (source === 'shark') {
            const { stopped } = await offerPluginYardProducts({ cgi, onAction }, home, stock, products, missing);
            // yardXiaotanExchangeTask tests the pre-offering stock before starting exchanges.
            return stopped ? { ...remaining, stopped } : remaining;
        }
        if (yardOfferingCapacity(stock, products) < missing)
            return remaining;
        const offered = await offerYardTaskItems({ cgi, onAction }, home, stock, products, missing);
        if (offered.stopped)
            return { ...remaining, stopped: offered.stopped };
        if (offered.count < missing)
            return remaining;
    }
    if (source === 'shark')
        return performPluginYardExchanges({ cgi, catalog, onAction }, home, stock, products, need);
    productScan: for (const { id } of products) {
        if (yardStock(stock, 'vt', id) === 0)
            continue;
        const search = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'searchxt', upid: 0, needid: id });
        if (timeYardBlocked(search))
            return { ...remaining, stopped: search };
        const friends = new Set((rows(timeYardReply(search)?.friends) ?? []).map((friend) => farmFriendId(friend.uin)));
        for (const fuin of friends) {
            if (!fuin)
                continue;
            if (yardStock(stock, 'vt', id) === 0)
                break;
            const view = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'xiaotan', type: 5, fuin });
            if (timeYardBlocked(view))
                return { ...remaining, stopped: view };
            const seen = new Set();
            for (const stall of rows(timeYardReply(view)?.xiaotanlist) ?? []) {
                if (need === 0 || used >= 20 || yardStock(stock, 'vt', id) === 0)
                    break;
                const xtid = positive(stall.xtid);
                if (!xtid || seen.has(xtid) || integer(stall.exstatus) !== 0 || positive(stall.needid) !== id
                    || positive(stall.itemnum) !== 1 || !positive(stall.itemid))
                    continue;
                seen.add(xtid);
                const swap = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'xiaotan', type: 3, xtid, fuin });
                if (timeYardBlocked(swap) || timeYardWriteUnknown(swap))
                    return { ...remaining, stopped: swap };
                const result = timeYardReply(swap);
                if (!result)
                    continue;
                need--;
                used = Math.max(used + 1, integer(result.exlimit) ?? 0);
                home.exlimit = used;
                const got = positive(result.itemid);
                const gotCount = integer(result.itemnum);
                const left = integer(result.neednum);
                onAction(`时光小院好友小摊兑换 #${xtid} · ${fuin}`);
                await delay(yardPluginActionDelayMs);
                if (got === undefined || gotCount === undefined || gotCount < 0 || positive(result.needid) !== id || left === undefined || left < 0) {
                    // Keep later writes gated on a new inventory read when the exchange returns only ecode.
                    const latest = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'index' });
                    if (timeYardBlocked(latest))
                        return { ...remaining, stopped: latest };
                    const fresh = timeYardReply(latest);
                    if (!fresh || integer(fresh[`vt_${id}`]) === undefined)
                        break productScan;
                    Object.assign(home, fresh);
                    updateTimeYardStock(stock, fresh);
                    used = Math.max(used, integer(fresh.exlimit) ?? 0);
                }
                else {
                    stock.set(`vt_${got}`, gotCount);
                    stock.set(`vt_${id}`, left);
                    home[`vt_${got}`] = gotCount;
                    home[`vt_${id}`] = left;
                }
            }
            if (need === 0 || used >= 20)
                break;
        }
        if (need === 0 || used >= 20)
            break;
    }
    if (need === task.total - task.current)
        return remaining;
    return confirmPluginYardTaskProgress(cgi, task);
}
function yardRewardSuffix(pkg) {
    if (!Array.isArray(pkg))
        return '';
    const rewards = rows(pkg)?.map(item => `${item.name || item.id}x${item.num}`).join(' ');
    return rewards ? `，获得[${rewards}]` : '';
}
/** plantEngine 120090–123400 claims existing milestones and checks the draw limit once before spending compasses. */
async function runYardTreasureHunt({ cgi, onAction, onInfo }, options, info) {
    let changed = false;
    const plugin = options.source === 'shark';
    const drawCount = plugin ? Number(info.drawcount) || 0 : integer(info.drawcount);
    if (plugin)
        onInfo?.(`秘宝寻珍[司南:${info.vt22001},累计:${info.drawcount}次]`);
    const rewardStatus = String(info.rewardst ?? 0).padStart(treasureRewardThresholds.length, '0').slice(-treasureRewardThresholds.length);
    if (options.claimRewards && drawCount !== undefined && (plugin || /^[01]+$/.test(rewardStatus))) {
        for (const [index, threshold] of treasureRewardThresholds.entries()) {
            if (drawCount < threshold || rewardStatus.at(-index - 1) !== '0')
                continue;
            const reply = await cgi.callShark('nc', 'exchange', { act: 2275004, id: index + 1 });
            if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
                return { changed, stopped: reply };
            const result = timeYardReply(reply);
            if (!result)
                continue;
            changed = true;
            onAction(options.source === 'shark' ? `探宝累计${threshold}次奖励领取成功${yardRewardSuffix(result.pkg)}` : `领取秘宝探宝累计 ${threshold} 次奖励`);
            await delay(yardPluginActionDelayMs);
        }
    }
    if (options.drawLimit > 0 && (drawCount === undefined || drawCount >= options.drawLimit)) {
        if (options.source === 'shark' && drawCount !== undefined)
            onInfo?.(`探宝次数已达上限[${options.drawLimit}]`);
        return { changed };
    }
    let compasses = plugin ? Number(info.vt22001) || 0 : integer(info.vt22001) ?? 0;
    const batches = [10, 1].filter((size) => size === 10 ? options.ten : options.single);
    for (const size of batches) {
        while (compasses >= size) {
            const reply = await cgi.callShark('nc', 'exchange', { act: 2275002, num: size });
            if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
                return { changed, stopped: reply };
            const result = timeYardReply(reply);
            if (!result)
                break;
            changed = true;
            onAction(options.source === 'shark' ? `探宝x${size}成功${yardRewardSuffix(result.pkg)}` : `秘宝探宝 ×${size}`);
            await delay(yardPluginActionDelayMs);
            const remaining = plugin ? Number(result.vt22001) : integer(result.vt22001);
            if (remaining === undefined || !Number.isFinite(remaining) || remaining < 0 || remaining >= compasses)
                return { changed };
            for (const key of Object.keys(info)) {
                if (Object.hasOwn(result, key))
                    info[key] = result[key];
            }
            compasses = remaining;
        }
    }
    return { changed };
}
/** plantEngine 123038 submits only the unused pieces needed to reach 15 activated pieces. */
async function runYardBookSubmissions({ cgi, onAction, treasureOptions }, home, qualities) {
    const original = treasureOptions?.source === 'shark';
    const initial = rows(home.booklist) ?? [];
    const seen = new Set();
    for (const initialItem of initial) {
        const id = positive(initialItem.itemid);
        if (id === undefined)
            continue;
        if (!original && seen.has(id))
            continue;
        seen.add(id);
        const item = original ? initialItem : rows(home.booklist)?.find((entry) => positive(entry.itemid) === id);
        const activated = integer(item?.itemnum);
        const unused = positive(item?.unusenum);
        const quality = original ? item?.quality : integer(item?.quality);
        if (typeof quality !== 'number' || !qualities.has(quality) || activated === undefined || activated < 0
            || activated >= yardBookTarget || unused === undefined)
            continue;
        const itemnum = Math.min(yardBookTarget - activated, unused);
        const reply = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'usebookitem', itemid: id, itemnum });
        if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
            return reply;
        const result = timeYardReply(reply);
        if (!result)
            continue;
        if (original) {
            for (const key of Object.keys(result))
                if (Object.hasOwn(home, key))
                    home[key] = result[key];
            onAction(`庭院物华天宝提交[${initialItem.name}(${yardQualityNames.get(String(quality))})x${itemnum}]成功`);
        }
        else {
            Object.assign(home, result);
            onAction(`时光庭院物华天宝提交 ${text(item?.name) ?? `#${id}`} ×${itemnum}`);
        }
        await delay(yardPluginActionDelayMs);
        if (!original && !rows(result.booklist)) {
            const refreshed = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'index' });
            if (timeYardBlocked(refreshed))
                return refreshed;
            const current = timeYardReply(refreshed);
            if (!current || !rows(current.booklist)) {
                delete home.booklist;
                return;
            }
            Object.assign(home, current);
        }
    }
}
/** plantEngine 124115 and 125685 sell the current surplus before evaluating exchange recipes. */
async function runYardTreasureTrades(context, home, options, limits) {
    const { cgi, catalog, onAction } = context;
    if (options.sale) {
        const pluginSale = options.source === 'shark';
        const seen = new Set();
        for (const initialItem of rows(home.booklist) ?? []) {
            const id = positive(initialItem.itemid);
            if (id === undefined)
                continue;
            if (!pluginSale && seen.has(id))
                continue;
            seen.add(id);
            const item = pluginSale ? initialItem : rows(home.booklist)?.find((entry) => positive(entry.itemid) === id);
            const count = positive(item?.unusenum);
            if (!count || (integer(item?.itemnum) ?? 0) < yardBookTarget)
                continue;
            const reply = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'convertitem', itemid: id });
            if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
                return reply;
            const result = timeYardReply(reply);
            if (!result)
                continue;
            if (pluginSale) {
                for (const key of Object.keys(result))
                    if (Object.hasOwn(home, key))
                        home[key] = result[key];
                const quality = yardQualityNames.get(String(initialItem.quality));
                onAction(`庭院出售奇珍[-${initialItem.name}(${quality})x${initialItem.unusenum}]成功`);
                await delay(yardPluginActionDelayMs);
            }
            else {
                consumeYardBookItems(home, new Map([[id, count]]), result);
                onAction(`时光庭院出售 ${text(item?.name) ?? `#${id}`} ×${count}`);
            }
        }
    }
    if (!options.exchange || !limits)
        return;
    for (const [index, hero] of (catalog.treasureHeroes ?? []).entries()) {
        const id = index + 1;
        const usedToday = integer(limits[`exlimit${id}`]);
        if (usedToday === undefined || usedToday < 0 || usedToday >= 10)
            continue;
        for (const [recipeIndex, { ids, count }] of hero.recipes.entries()) {
            const book = rows(home.booklist) ?? [];
            const available = ids.map((itemId) => {
                const item = book.find((entry) => positive(entry.itemid) === itemId);
                if ((integer(item?.star) ?? 0) < 5)
                    return 0;
                const raw = item?.unusenum;
                const quantity = positive(raw);
                if (quantity === undefined)
                    return 0;
                return options.source === 'shark' && typeof raw === 'string' ? raw : quantity;
            });
            const pluginExchange = options.source === 'shark';
            const [left, right] = available;
            // The package always adds two slots, using the raw inventory field types.
            const total = pluginExchange && ids.length <= 2
                ? (typeof left === 'string' || typeof right === 'string' ? Number(String(left) + String(right)) : left + right)
                : available.reduce((sum, quantity) => sum + Number(quantity), 0);
            if (total < count)
                continue;
            const use = ids.length === 1 && pluginExchange ? [Number.NaN] : [count];
            if (ids.length === 2) {
                const smaller = available[0] <= available[1] ? 0 : 1;
                const first = available[smaller];
                use[smaller] = Number(first) < count ? first : count;
                use[1 - smaller] = count - Number(use[smaller]);
            }
            const reply = await cgi.callShark('nc', 'exchange', { act: 2275003, id, exidx: recipeIndex + 1, nums: use.join(',') });
            if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
                return reply;
            const result = timeYardReply(reply);
            if (!result)
                continue;
            if (options.source === 'shark') {
                const materials = ids.map((id, k) => `${catalog.treasureMaterialNames?.[id] ?? `#${id}`}x${use[k]}`);
                onAction(`庭院奇珍兑换[${materials.join('+')} → ${hero.name}]成功(${usedToday + 1}/10)`);
                await delay(yardPluginActionDelayMs);
            }
            else {
                consumeYardBookItems(home, new Map(ids.map((material, position) => [material, Number(use[position])])), result);
                onAction(`时光庭院兑换秘宝 ${hero.name}（${usedToday + 1}/10）`);
            }
            break;
        }
    }
}
/** plantEngine 110140–116315 uses the local clock, hobby first, then role preferences for the same guest. */
async function runPluginYardGifts(context, home, stock, initialList, initialRooms) {
    const { catalog, visitorOptions } = context;
    if (!visitorOptions?.giftMode)
        return;
    const hour = new Date(context.now * 1000).getHours();
    if (hour < 9)
        return;
    const fromHomepage = home.npclist === initialList && Array.isArray(initialList);
    const originalList = home.npclist;
    const visitors = rows(originalList) ?? [];
    if (fromHomepage)
        visitors.reverse();
    const currentVisitors = () => home.npclist === originalList ? visitors : rows(home.npclist) ?? [];
    const excludedNames = [...visitorOptions.abandon, ...visitorOptions.keepTreasures];
    const backgifts = yardBackgiftIds(catalog);
    const products = yardProducts(catalog).filter(({ name }) => !matchesYardKeywords(name, excludedNames))
        .map(product => ({ ...product, quality: pluginYardQuality(product, backgifts.has(String(product.id))) }));
    for (const guest of visitors) {
        const room = fromHomepage ? initialRooms.find(entry => entry.vistorid == guest.npc_id) : undefined;
        const row = fromHomepage ? {
            ...guest, roomid: room ? room.roomid : 0, hobby: room ? room.vistorhobby : 0,
        } : guest;
        if (row.roomid == 0 && (hour < 13 || visitorOptions.giftMode === 1))
            continue;
        const npc = parseYardGuest(row, catalog);
        if (!npc)
            continue;
        if (typeof npc.giftListId === 'number' && visitorOptions.forbiddenNpcs.includes(npc.giftListId))
            continue;
        const atLimit = typeof guest.giftcount === 'string' && typeof guest.npc_power === 'string'
            ? guest.giftcount >= guest.npc_power : npc.giftCount >= npc.giftLimit;
        if (atLimit)
            continue;
        const hobby = await sendPluginYardGifts(context, home, stock, npc, guest, currentVisitors, products.filter(({ type }) => type !== undefined && type === npc.hobbyId), '心愿');
        if (hobby.stopped)
            return hobby.stopped;
        const count = guest.giftcount, limit = guest.npc_power;
        const hasRoom = typeof count === 'string' && typeof limit === 'string'
            ? count < limit : Number(count) < Number(limit);
        if (!hasRoom) {
            if (hobby.sent > 0)
                return;
            continue;
        }
        const byId = new Map(products.map((product) => [product.id, product]));
        const liked = catalog.role?.[`id${npc.npcId}`] ? npc.likes.flatMap((id) => {
            const product = byId.get(id);
            return product ? [product] : [];
        }) : [];
        const preferred = await sendPluginYardGifts(context, home, stock, { ...npc, giftCount: Number(count), giftLimit: Number(limit) }, guest, currentVisitors, liked, '喜好');
        if (preferred.stopped)
            return preferred.stopped;
        if (hobby.sent + preferred.sent > 0)
            return;
    }
}
async function sendPluginYardGifts({ cgi, onAction }, home, stock, npc, guest, currentVisitors, candidates, label) {
    const quota = npc.giftLimit - npc.giftCount;
    if (quota <= 0 || candidates.length === 0)
        return { sent: 0 };
    const initialStock = candidates.reduce((total, { id }) => total + yardStock(stock, 'vt', id), 0);
    const missing = quota - initialStock;
    if (missing > 0) {
        const { stopped } = await offerPluginYardProducts({ cgi, onAction }, home, stock, candidates, missing);
        if (stopped)
            return { sent: 0, stopped };
    }
    // Each original gift pass checks stock from before its own offerings.
    if (initialStock === 0)
        return { sent: 0 };
    candidates.sort((a, b) => Number(b.quality) - Number(a.quality));
    let sent = 0;
    for (const product of candidates) {
        const available = yardStock(stock, 'vt', product.id);
        for (let i = 0; i < available && sent < quota; i++) {
            const reply = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'gift', npcid: npc.npcId, itemid: product.id });
            if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
                return { sent, stopped: reply };
            const result = timeYardReply(reply);
            if (!result)
                break;
            sent++;
            const recipient = currentVisitors().find(row => positive(row.npc_id ?? row.npcid ?? row._key) === npc.npcId);
            if (recipient) {
                for (const key of Object.keys(recipient)) {
                    if (Object.hasOwn(result, key))
                        recipient[key] = result[key];
                }
                const previous = recipient.giftcount || 0;
                recipient.giftcount = typeof previous === 'string' ? previous + '1' : Number(previous) + 1;
                if (!Array.isArray(home.npclist))
                    updateYardNpc(home, {}, npc.npcId, recipient);
            }
            updateExistingYardFields(home, stock, result);
            onAction(`庭院赠送${guest.name}${label}礼[${product.name}x1](${guest.giftcount}/${guest.npc_power})成功`);
            await delay(yardPluginActionDelayMs);
        }
        if (sent >= quota)
            break;
    }
    return { sent };
}
function favorFlagMask(flag) {
    return BigInt(Math.max(0, integer(flag) ?? 0));
}
function yardFavorTiers(favor, flag, catalog) {
    const level = Number(favor) || 0;
    // yardFavorRewards prepends sixteen zeroes and accepts only a literal zero at each position.
    const flags = '0000000000000000' + Number(flag || 0).toString(2);
    return (catalog.roleHanGandu ?? []).flatMap((threshold, index) => level >= threshold && flags.at(-1 - index) === '0' ? [index + 1] : []);
}
export class DesktopTimeYard {
    queue = Promise.resolve();
    nextReadAt = 0;
    lastSource;
    lastScanDay = '';
    lastVisitorOptionsKey = '';
    nextTreasureReadAt = 0;
    treasureDay = '';
    nextVisitorReadAt = 0;
    visitorDay = '';
    lastPluginVisitorOptionsKey = '';
    pluginBadge = {};
    pluginFavorClaims = new Map();
    silverDay = '';
    seenDepartureDay = false;
    reset() {
        this.nextReadAt = 0;
        this.lastSource = undefined;
        this.lastScanDay = '';
        this.lastVisitorOptionsKey = '';
        this.nextTreasureReadAt = 0;
        this.treasureDay = '';
        this.nextVisitorReadAt = 0;
        this.visitorDay = '';
        this.lastPluginVisitorOptionsKey = '';
        this.resetPluginBadge();
        this.pluginFavorClaims.clear();
        this.silverDay = '';
        this.seenDepartureDay = false;
    }
    withYard(operation) {
        const pending = this.queue.then(operation);
        this.queue = pending.then(() => { }, () => { });
        return pending;
    }
    resetPluginBadge() {
        this.pluginBadge = {};
    }
    canClaimFreeSilver(home, now) {
        const flag = integer(home.fsilver);
        return this.silverDay !== experienceDay(now) && (flag === undefined || flag === 0);
    }
    /** Caller holds the same yard queue used by manual actions and both automatic entries. */
    async claimFreeSilver(cgi, home, now, plugin = false) {
        if (!this.canClaimFreeSilver(home, now) || (plugin && integer(home.fsilver) !== 0))
            return;
        const reply = plugin
            ? await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'drawsilver', type: 2 })
            : await cgi.farmTimeFreeSilver();
        if (timeYardBlocked(reply))
            return reply;
        if (timeYardReply(reply) || (!plugin && !timeYardWriteUnknown(reply)))
            this.silverDay = experienceDay(now);
        return reply;
    }
    pluginFavorTiers(npcId, favor, flag, catalog) {
        const claimed = this.pluginFavorClaims.get(npcId) ?? 0n;
        return yardFavorTiers(favor, flag, catalog).filter(giftId => (claimed & (1n << BigInt(giftId - 1))) === 0n);
    }
    /** Caller has verified the requested tier against the NPC's current flag and holds the yard queue. */
    async claimPluginFavor(cgi, npcId, giftId) {
        const reply = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'drawfavor', giftid: giftId, npcid: npcId });
        const confirmed = timeYardReply(reply);
        if (confirmed) {
            const key = Number(npcId);
            const claimed = (this.pluginFavorClaims.get(key) ?? 0n) | favorFlagMask(confirmed.favor_flag);
            this.pluginFavorClaims.set(key, claimed | (1n << BigInt(giftId - 1)));
        }
        return reply;
    }
    async runPluginYardFavor({ cgi, catalog, onAction }, home, stock, initialList) {
        const visitors = rows(home.npclist) ?? [];
        // getYardIndex reverses the homepage list; a later action's replacement retains its own order.
        if (Array.isArray(initialList) && home.npclist === initialList)
            visitors.reverse();
        for (const npc of visitors) {
            const rawId = npc.npc_id ?? npc.npcid ?? npc._key;
            const npcId = positive(rawId);
            if (!npcId)
                continue;
            for (const giftId of yardFavorTiers(npc.favor_lv, npc.favor_flag, catalog)) {
                const reply = await this.claimPluginFavor(cgi, typeof rawId === 'string' ? rawId : npcId, giftId);
                if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
                    return reply;
                const confirmed = timeYardReply(reply);
                if (!confirmed)
                    continue;
                // yardFavorRewards only replaces fields that already exist on this round's homepage.
                updateExistingYardFields(home, stock, confirmed);
                const rewards = yardRewardSuffix(confirmed.pkg);
                onAction(`庭院${npc.name}好感度${catalog.roleHanGandu?.[giftId - 1]}奖励领取成功${rewards}`);
                await delay(yardPluginActionDelayMs);
            }
        }
    }
    async run(context) {
        return this.withYard(async () => {
            const day = experienceDay(context.now);
            const visitorOptionsKey = JSON.stringify(context.visitorOptions ?? null);
            const desktopDue = context.desktop !== false && (context.force || context.timeFarmSnapshot !== this.lastSource
                || day !== this.lastScanDay || visitorOptionsKey !== this.lastVisitorOptionsKey || context.now >= this.nextReadAt);
            const treasure = context.treasureOptions;
            const treasureDue = treasure && timeYardTreasuresEnabled(treasure)
                && (context.force || day !== this.treasureDay || context.now >= this.nextTreasureReadAt);
            const pluginVisitorMode = context.desktop === false || context.visitorOptions?.mode === 'shark';
            const desktopVisits = desktopDue && !pluginVisitorMode && context.visitorOptions?.enabled !== false;
            const pluginRules = pluginVisitorMode ? context.visitorOptions : undefined;
            const pluginRound = pluginRules && (pluginRules.enabled || pluginRules.giftMode > 0 || pluginRules.claimFavor)
                && (context.force || day !== this.visitorDay || context.now >= this.nextVisitorReadAt
                    || visitorOptionsKey !== this.lastPluginVisitorOptionsKey);
            if (!desktopDue && !treasureDue && !pluginRound)
                return;
            const { cgi } = context;
            const pluginBadge = this.pluginBadge;
            const reply = desktopDue ? await cgi.farmTimeYardHome() : await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'index' });
            if (timeYardBlocked(reply))
                return reply;
            const home = timeYardReply(reply);
            if (desktopDue) {
                this.lastSource = context.timeFarmSnapshot;
                this.lastScanDay = day;
                this.lastVisitorOptionsKey = visitorOptionsKey;
                this.nextReadAt = context.now + (home ? 600 : 60);
            }
            if (treasureDue) {
                this.treasureDay = day;
                this.nextTreasureReadAt = context.now + (home ? 600 : 60);
            }
            if (desktopVisits || pluginRound) {
                this.visitorDay = day;
                this.nextVisitorReadAt = context.now + (home ? 600 : 60);
                this.lastPluginVisitorOptionsKey = pluginRound ? visitorOptionsKey : '';
            }
            const pluginHome = (treasureDue && treasure.source === 'shark') || (pluginRound && pluginRules.mode === 'shark');
            if (!home) {
                if (pluginHome) {
                    context.onInfo?.('时光庭院信息获取失败，本轮跳过');
                    context.onPluginHome?.();
                }
                return;
            }
            const initialVisitors = home.npclist;
            // getYardIndex binds the original visitors to their room and hobby before task settlement.
            const initialRooms = (rows(home.roomlist) ?? []).map(room => ({ ...room }));
            let limits;
            let badgeInfo;
            const snapshotDue = pluginHome && !!context.onPluginHome;
            if (snapshotDue) {
                const badge = await cgi.farmTimeBadgeInfo();
                if (timeYardBlocked(badge))
                    return badge;
                pluginBadge.info = timeYardReply(badge) ?? pluginBadge.info;
                badgeInfo = pluginBadge.info;
            }
            if (snapshotDue || (treasureDue && treasure.exchange && context.catalog.treasureHeroes?.length)) {
                const query = await readYardTreasure(cgi);
                if (query.stopped)
                    return query.stopped;
                limits = query.info;
            }
            if (snapshotDue && context.onInfo) {
                const occupied = (rows(home.roomlist) ?? []).filter(room => Number(room.vistorid) > 0).map(room => {
                    const hobby = room.vistorhobby ? ',' + (yardTreasureTypes[Number(room.vistorhobby) - 1] ?? '') : '';
                    return `房${room.roomid}:${room.vistorname}(${room.vistorid}${hobby})`;
                }).join(' ');
                context.onInfo(`庭院：繁荣度${home.fanrong ?? '?'}/${badgeInfo?.curfrmax ?? '?'} 银子${home.vt_silver ?? '?'} 小摊[上${home.uplimit ?? 0}/20换${home.exlimit ?? 0}/20] ${occupied || '无住客'} 任务${rows(home.tasklist)?.length ?? 0}条`);
            }
            const publishPluginHome = () => {
                if (!pluginHome || !context.onPluginHome)
                    return;
                const { level, silver } = parseTimeYard(home, context.catalog);
                context.onPluginHome({ level, silver, visitors: pluginYardVisitorsSnapshot(home, home.npclist === initialVisitors, initialRooms), lists: pluginYardLists(home, context.catalog),
                    metrics: pluginYardMetrics(home, badgeInfo, limits) });
            };
            publishPluginHome();
            const stock = new Map();
            updateTimeYardStock(stock, home);
            let round = context;
            if (treasureDue && treasure.offering) {
                if (treasure.orchid) {
                    round = { ...context, catalog: { ...context.catalog, product: { ...context.catalog.product, 20016: orchidOffering } } };
                }
                const stopped = treasure.source === 'shark'
                    ? (await offerPluginYardProducts(round, home, stock, yardProducts(round.catalog))).stopped
                    : await runIndependentYardOfferings(round, home, stock);
                if (stopped)
                    return stopped;
            }
            if (desktopDue) {
                const settleDesktopRooms = !pluginVisitorMode || context.visitorOptions?.enabled === false;
                const stopped = await this.runDesktopRound(round, home, stock, desktopVisits, settleDesktopRooms, !pluginVisitorMode);
                if (stopped)
                    return stopped;
            }
            if (pluginRound && pluginRules.enabled) {
                const stopped = await this.runPluginVisitorSettlement(round, home, stock);
                if (stopped)
                    return stopped;
            }
            if (pluginRound && pluginRules.giftMode) {
                const stopped = await runPluginYardGifts(round, home, stock, initialVisitors, initialRooms);
                if (stopped)
                    return stopped;
            }
            if (pluginRound && pluginRules.claimFavor) {
                const stopped = await this.runPluginYardFavor(round, home, stock, initialVisitors);
                if (stopped)
                    return stopped;
            }
            const desktopBadge = desktopDue && context.autoClaimBadge !== false;
            if (desktopBadge || (treasureDue && treasure.claimBadge)) {
                const badge = await this.claimFreeSilver(cgi, home, context.now, !desktopBadge);
                if (badge) {
                    if (timeYardBlocked(badge) || timeYardWriteUnknown(badge))
                        return badge;
                    const amount = positive(timeYardReply(badge)?.add_silver);
                    if (amount)
                        context.onAction(`领取时光小院免费银子 ${amount}`);
                }
            }
            if (!treasureDue) {
                publishPluginHome();
                return;
            }
            let huntChanged = false;
            if (treasure.claimRewards || treasure.single || treasure.ten) {
                const query = await readYardTreasure(cgi);
                if (query.stopped)
                    return query.stopped;
                if (query.info) {
                    limits = query.info;
                    const hunt = await runYardTreasureHunt(round, treasure, query.info);
                    if (hunt.stopped)
                        return hunt.stopped;
                    huntChanged = hunt.changed;
                }
                else if (treasure.source === 'shark')
                    context.onInfo?.('秘宝寻珍信息获取失败，本轮跳过');
            }
            const refreshInventory = desktopDue || (huntChanged && treasure.source !== 'shark');
            if (refreshInventory && (treasure.sale || treasure.exchange || treasure.submitQualities.size > 0)) {
                const refreshed = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'index' });
                if (timeYardBlocked(refreshed))
                    return refreshed;
                const current = timeYardReply(refreshed);
                if (!current || !rows(current.booklist))
                    return;
                Object.assign(home, current);
            }
            if (treasure.submitQualities.size > 0) {
                const stopped = await runYardBookSubmissions(round, home, treasure.submitQualities);
                if (stopped)
                    return stopped;
            }
            const stopped = await runYardTreasureTrades(round, home, treasure, limits);
            if (!stopped)
                publishPluginHome();
            return stopped;
        });
    }
    async runDesktopRound(context, home, stock, runVisitorTasks, settleRooms, useDesktopGifts) {
        const { cgi, catalog, onAction } = context;
        const yard = parseTimeYard(home, catalog);
        for (const npc of useDesktopGifts ? yard.npcs : []) {
            let giftId = nextTimeYardFavor(npc.favor, npc.flag, catalog);
            while (giftId !== undefined) {
                const favor = await cgi.farmTimeNPCFavorGift(npc.npcId, giftId);
                if (timeYardBlocked(favor))
                    return favor;
                const result = timeYardReply(favor);
                if (!result)
                    break;
                onAction(`领取${npc.name}的时光好感礼 #${giftId}`);
                const nextGift = nextTimeYardFavor(npc.favor, result.favor_flag, catalog);
                if (nextGift === undefined || nextGift <= giftId)
                    break;
                giftId = nextGift;
            }
        }
        let roomChanged = false;
        for (const room of settleRooms ? yard.rooms : []) {
            if (!room.canCollect)
                continue;
            const rent = await cgi.farmTimeRoomMoney(room.roomId);
            if (timeYardBlocked(rent))
                return rent;
            if (!timeYardReply(rent))
                continue;
            roomChanged = true;
            onAction(`收取时光小院${room.name}收益${room.money > 0 ? ` · 银子 ${room.money}` : ''}`);
            room.roomStatus = 0;
        }
        if (yard.canDraw) {
            const draw = await cgi.farmTimeOnceDraw();
            if (timeYardBlocked(draw))
                return draw;
            if (timeYardReply(draw))
                onAction('领取时光小院每日一抽');
        }
        let admitted = false;
        if (runVisitorTasks) {
            let tasks = roomChanged ? undefined : parseTimeYardTasks(home);
            if (tasks === undefined) {
                const current = await cgi.farmTimeYardTaskHome();
                if (timeYardBlocked(current))
                    return current;
                const data = timeYardReply(current);
                if (data)
                    tasks = parseTimeYardTasks(data);
            }
            const stopped = await this.runTasks(context, tasks ?? [], home, yard, stock, roomChanged, () => { admitted = true; });
            if (stopped)
                return stopped;
            const collection = await this.collectStalls(context, home, stock);
            if (collection)
                return collection;
        }
        if (useDesktopGifts && context.giftOptions?.autoTimeFriend) {
            let giftHome = home;
            let giftYard = yard;
            if (admitted) {
                const refreshed = await cgi.farmTimeYardHome();
                if (timeYardBlocked(refreshed))
                    return refreshed;
                const data = timeYardReply(refreshed);
                if (data) {
                    giftHome = data;
                    giftYard = parseTimeYard(data, catalog);
                    updateTimeYardStock(stock, data);
                    Object.assign(home, data);
                }
            }
            const giftingStopped = await this.runGifts(context, giftHome, giftYard, stock);
            if (giftingStopped)
                return giftingStopped;
        }
    }
    async collectStalls({ cgi, catalog, onAction }, home, stock) {
        const completed = parseTimeYardStalls(home, catalog).filter((stall) => stall.canCollect);
        for (const { id, itemId } of completed) {
            const current = parseTimeYardStalls(home, catalog).find((stall) => stall.id === id);
            if (!current?.canCollect || current.itemId !== itemId)
                continue;
            const reply = await cgi.farmTimeStallCollect(id);
            if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
                return reply;
            const result = timeYardReply(reply);
            if (!result)
                continue;
            updateYardStall(home, result, id, { itemid: 0, itemnum: 0, needid: 0, exstatus: 0 });
            updateTimeYardStock(stock, result);
            onAction(`收取时光小院小摊 #${id}`);
        }
    }
    async collectPluginStalls({ cgi, onAction }, home, stock) {
        // A replacement list in the reply becomes visible on the next scan.
        for (const stall of rows(home.xiaotanlist) ?? []) {
            if (!(Number(stall.exstatus) > 0 && Number(stall.itemid) > 0))
                continue;
            const id = stall.xtid;
            if ((typeof id !== 'number' && typeof id !== 'string') || !positive(id))
                continue;
            const reply = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'xiaotan', type: 4, xtid: id });
            if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
                return reply;
            const result = timeYardReply(reply);
            if (!result)
                continue;
            updateExistingYardFields(home, stock, result);
            onAction(`庭院小摊收取[${id}]成功`);
            await delay(yardPluginActionDelayMs);
        }
    }
    async runPluginListingTask(context, home, stock, task) {
        const { cgi, catalog, onAction } = context;
        const collection = await this.collectPluginStalls(context, home, stock);
        if (collection)
            return { ...pendingYardTask, stopped: collection };
        const deficit = yardTaskDeficit(task);
        if (deficit === undefined || task.total === undefined)
            return pendingYardTask;
        if (deficit === 0)
            return { complete: true };
        if ((Number(home.uplimit) || 0) > 20 - task.total)
            return pendingYardTask;
        const pairs = yardStallPairs(catalog, context.visitorOptions?.keepTreasures ?? []);
        const upload = async (xtid, product, target) => {
            const reply = await cgi.callShark('nc', 'cgi_farm_time_yard', {
                act: 'xiaotan', type: 1, xtid, needtype: Number(target.type), itemid: product.id, itemnum: 1,
            });
            const result = timeYardReply(reply);
            if (result) {
                updateExistingYardFields(home, stock, result);
                onAction('庭院小摊上架[' + product.name + ' → ' + target.name + ']');
                await delay(yardPluginActionDelayMs);
            }
            return reply;
        };
        const offer = rows(home.xiaotanlist)?.find(row => integer(row.exstatus) === 0 && positive(row.itemid));
        const wanted = catalog.product?.[Number(offer?.needid)];
        let listed = 0;
        if (offer && wanted) {
            const id = positive(offer.xtid);
            if (!id)
                return pendingYardTask;
            const pair = pairs.get(Number(offer.itemid));
            const target = pair?.targets.find(entry => entry.type === wanted.type);
            for (let attempt = 0; attempt < deficit; attempt++) {
                const removal = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'xiaotan', type: 2, xtid: id });
                if (timeYardBlocked(removal) || timeYardWriteUnknown(removal))
                    return { complete: false, stopped: removal };
                const result = timeYardReply(removal);
                if (!result)
                    continue;
                updateExistingYardFields(home, stock, result);
                await delay(yardPluginActionDelayMs);
                if (!pair || !target)
                    continue;
                const reply = await upload(id, pair.product, target);
                if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
                    return { complete: false, stopped: reply };
                if (timeYardReply(reply))
                    listed++;
            }
            return { complete: listed === deficit };
        }
        const products = yardProducts(catalog).sort((a, b) => yardStock(stock, 'vt', b.id) - yardStock(stock, 'vt', a.id));
        const inventory = products.reduce((total, product) => total + yardStock(stock, 'vt', product.id), 0);
        if (inventory < deficit) {
            const { stopped } = await offerPluginYardProducts(context, home, stock, products, deficit - inventory, true);
            if (stopped)
                return { complete: false, stopped };
        }
        for (const product of products) {
            const target = pairs.get(product.id)?.targets[0];
            if (!target)
                continue;
            const count = yardStock(stock, 'vt', product.id);
            for (let i = 0; i < count && listed < deficit; i++) {
                const reply = await upload(listed + 1, product, target);
                if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
                    return { complete: false, stopped: reply };
                if (timeYardReply(reply))
                    listed++;
            }
            if (listed === deficit)
                break;
        }
        // yardProduceAndUpload leaves the caller's task progress unchanged.
        return pendingYardTask;
    }
    async runPluginVisitorSettlement(context, home, stock) {
        const { cgi, catalog, onAction, visitorOptions } = context;
        const roleIds = new Set(Object.keys(catalog.role ?? {}).reverse().map(key => Number(key.replace(/^id/i, ''))));
        const ordered = (parseTimeYardTasks(home, true) ?? []).sort((a, b) => Number(b.taskType) - Number(a.taskType));
        const tasks = ordered.filter(task => task.taskType !== 0);
        ordered.sort((a, b) => Number(a.npcType) - Number(b.npcType));
        // yardBuildTaskList sorts the homepage array itself, including rows without a usable NPC id.
        if (Array.isArray(home.tasklist)) {
            home.tasklist.sort((a, b) => Number(b?.tasktype) - Number(a?.tasktype));
            home.tasklist.sort((a, b) => Number(a?.npctype) - Number(b?.npctype));
        }
        for (const id of roleIds) {
            if (visitorOptions?.forbiddenNpcs.includes(id))
                continue;
            const first = ordered.find(task => task.taskType === 0 && task.npcId === id);
            if (first)
                tasks.push(first);
        }
        tasks.push(...ordered.filter(task => task.taskType === 0 && !roleIds.has(task.npcId)));
        const abandon = visitorOptions?.abandon ?? [];
        for (const task of tasks) {
            if (matchesYardKeywords(task.description, abandon)) {
                if (task.description?.includes('住店3日'))
                    continue;
                const reply = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'giveup', npcid: task.npcId });
                if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
                    return reply;
                if (timeYardReply(reply)) {
                    onAction(`庭院放弃任务[${task.guestName}]${task.description || ''}`);
                    // Both yardGiveup and its keyword caller pause after a successful write.
                    await delay(2 * yardPluginActionDelayMs);
                }
            }
            else if (task.dispatchType === 0) {
                const stopped = await this.checkInPluginGuest(context, home, stock, task);
                if (stopped)
                    return stopped;
            }
            else {
                const outcome = await this.runPluginYardTask(context, home, stock, task);
                if (outcome.stopped)
                    return outcome.stopped;
                if (!outcome.complete)
                    continue;
                const reply = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'accept', npcid: task.npcId,
                    ...(task.submissionRoom ? { roomid: task.submissionRoom } : {}) });
                if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
                    return reply;
                const result = timeYardReply(reply);
                if (result) {
                    updateExistingYardFields(home, stock, result);
                    onAction(yardAcceptedTaskLog(task, result));
                    await delay(yardPluginActionDelayMs);
                    if (task.taskType === 10)
                        context.onInfo?.('庭院其他任务完成');
                    else if ([2, 3, 4].includes(task.taskType ?? -1))
                        context.onInfo?.('庭院进度任务完成');
                    else if (task.taskType === 9)
                        context.onInfo?.('庭院供奉任务完成');
                    else if (task.taskType === 7)
                        context.onInfo?.('庭院小摊上架任务完成');
                    else if (task.taskType === 8)
                        context.onInfo?.('庭院摆摊兑换任务完成');
                    else if (task.taskType === 6)
                        context.onInfo?.('庭院闲聊任务完成');
                    else if (task.taskType === 5)
                        context.onInfo?.('庭院出售稻米任务完成');
                    else if (task.taskType === 1 && task.itemRequirement) {
                        const { itemId, count } = task.itemRequirement;
                        context.onInfo?.(`庭院珍品任务完成[${catalog.product?.[itemId]?.name}x${count}]`);
                    }
                }
            }
        }
        const rooms = rows(home.roomlist ?? home.room ?? home.rooms) ?? [];
        for (const room of rooms) {
            if ((room.roomstatus ?? room.status) != 2)
                continue;
            const settlement = await this.settlePluginRoom(context, home, room, rooms);
            if (settlement.stopped)
                return settlement.stopped;
        }
        return this.collectPluginStalls(context, home, stock);
    }
    runPluginYardTask(context, home, stock, task) {
        switch (task.dispatchType) {
            case 1: return pluginYardTreasureTask(context, home, stock, task);
            case 2:
            case 3:
            case 4:
            case 10: return { complete: task.simpleTaskReady === true };
            case 5: return pluginYardRiceTask(context, task);
            case 6: return pluginYardChatTask(context, home);
            case 7: return this.runPluginListingTask(context, home, stock, task);
            case 8: return exchangeFriendYardStalls(context, home, stock, task, 'shark');
            case 9: return pluginYardOfferingTask(context, home, stock, task);
            default: return pendingYardTask;
        }
    }
    async settlePluginRoom({ cgi, onAction }, home, room, rooms) {
        const roomId = room.roomid ?? room.id ?? room._key;
        if ((typeof roomId !== 'number' && typeof roomId !== 'string') || !(Number(roomId) > 0))
            return { settled: false };
        const reply = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'roommoney', roomid: roomId });
        if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
            return { settled: false, stopped: reply };
        const result = timeYardReply(reply);
        if (!result)
            return { settled: false };
        home.vt_silver = result.vt_silver;
        Object.assign(room, { roomstatus: 0, vistorid: 0, vistorhobby: 0, giftnum: 0 });
        if (!Array.isArray(home.roomlist))
            home.roomlist = rooms;
        onAction(`庭院房${roomId}退房结账成功`);
        await delay(yardPluginActionDelayMs);
        return { settled: true };
    }
    async checkInPluginGuest(context, home, stock, task) {
        const { cgi, catalog, onAction, visitorOptions } = context;
        const rooms = rows(home.roomlist ?? home.room ?? home.rooms) ?? [];
        for (const room of rooms) {
            if ((room.roomstatus ?? room.status) != 2)
                continue;
            const settlement = await this.settlePluginRoom(context, home, room, rooms);
            if (settlement.stopped || settlement.settled)
                return settlement.stopped;
        }
        const vacancies = (rows(home.roomlist) ?? []).filter(room => Number(room.roomstatus) === 0 && room.roomstatus != null);
        const knownGuest = catalog.role?.[`id${task.npcId}`];
        const fixedRoomId = (catalog.roomName?.indexOf(fixedYardRoom(catalog, task.npcId) ?? '') ?? -1) + 1;
        const room = visitorOptions?.fixedRoom && knownGuest
            ? vacancies.find((entry) => entry.roomid === fixedRoomId) : vacancies[0];
        const roomId = room?.roomid;
        if ((typeof roomId !== 'string' && typeof roomId !== 'number') || !(Number(roomId) > 0))
            return;
        const reply = await cgi.callShark('nc', 'cgi_farm_time_yard', { act: 'accept', npcid: task.npcId, roomid: roomId });
        if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
            return reply;
        const result = timeYardReply(reply);
        if (!result)
            return;
        const name = task.guestName;
        updateExistingYardFields(home, stock, result);
        onAction(yardAcceptedTaskLog(task, result));
        await delay(yardPluginActionDelayMs);
        const currentRooms = rows(home.roomlist) ?? [];
        const checkedIn = currentRooms.find((entry) => entry.roomid == roomId);
        if (checkedIn) {
            Object.assign(checkedIn, { roomstatus: 1, vistorid: task.npcId, vistorname: name });
            if (!Array.isArray(home.roomlist))
                home.roomlist = currentRooms;
        }
        context.onInfo?.(`庭院访客${name}入住房${roomId}`);
    }
    async runGifts(context, home, yard, stock) {
        const { catalog, now, giftOptions, visitorOptions } = context;
        const visits = integer(home.npc3_l);
        if (!giftOptions || (!giftOptions.timeStopGift && (visits ?? 0) < 5))
            return;
        const roomRows = rows(home.roomlist ?? home.room ?? home.rooms);
        if (!roomRows || roomRows.length !== yard.rooms.length || yard.rooms.some((room) => room.roomStatus !== 1))
            return;
        const keep = visitorOptions?.keepTreasures ?? [];
        const products = yardProducts(catalog).filter((product) => !matchesYardKeywords(product.name, keep));
        if (products.length === 0)
            return;
        const guests = new Map(yard.npcs.map((npc) => [npc.npcId, npc]));
        const day = experienceDay(now);
        for (const room of yard.rooms) {
            const npc = guests.get(room.npcId);
            if (!npc || visitorOptions?.forbiddenNpcs.includes(npc.npcId))
                continue;
            if (room.endAt !== undefined && experienceDay(room.endAt) === day)
                this.seenDepartureDay = true;
            if (npc.giftLimit < visitPowerThreshold)
                continue;
            const lowFavor = (integer(npc.favor) ?? 0) < 100;
            const passes = [
                { quality: 4, hobby: room.hobby }, { quality: 3, hobby: room.hobby },
                { quality: 3, liked: true }, { quality: 3 },
            ];
            if (lowFavor && room.hobby > 0)
                passes.unshift({ quality: 5, hobby: room.hobby, liked: true });
            const stopped = await this.giftGuest(context, npc, passes, products, stock);
            if (stopped)
                return stopped;
        }
        if (giftOptions.timeOnlyInRoom || this.seenDepartureDay)
            return;
        for (const npc of yard.npcs) {
            if (visitorOptions?.forbiddenNpcs.includes(npc.npcId))
                continue;
            if (npc.giftLimit < visitPowerThreshold)
                continue;
            const passes = (integer(npc.favor) ?? 0) < 100
                ? [{ quality: 4, liked: true }, { quality: 3, liked: true }, { quality: 4 }]
                : [{ quality: 3, liked: true }, { quality: 3 }, { quality: 4 }];
            const stopped = await this.giftGuest(context, npc, passes, products, stock);
            if (stopped)
                return stopped;
        }
    }
    async giftGuest({ cgi, onAction }, npc, passes, products, stock) {
        for (const pass of passes) {
            if (npc.giftCount >= npc.giftLimit)
                return;
            const hobby = pass.hobby ?? 0;
            const candidates = products.filter((product) => product.qulity === pass.quality && (!hobby || product.type === hobby)
                && (!pass.liked || npc.likes.includes(product.id)));
            const chooseByStock = !hobby && !pass.liked;
            while (candidates.length > 0 && npc.giftCount < npc.giftLimit) {
                if (chooseByStock)
                    candidates.sort((a, b) => yardProductCount(stock, b) - yardProductCount(stock, a) || a.id - b.id);
                const product = candidates.shift();
                if (chooseByStock && yardProductCount(stock, product) === 0)
                    break;
                const key = `vt_${product.id}`;
                while (npc.giftCount < npc.giftLimit) {
                    if (yardStock(stock, 'vt', product.id) === 0) {
                        const { needCrop, needCropNum } = product;
                        if (needCrop === undefined || needCropNum === undefined)
                            break;
                        const cropKey = `crop_${needCrop}`;
                        const balance = stock.get(cropKey);
                        if (balance !== undefined && balance < needCropNum)
                            break;
                        const exchange = await exchangeOneYardGift(cgi, stock, product.id, product);
                        if (timeYardBlocked(exchange) || timeYardWriteUnknown(exchange))
                            return exchange;
                        if (!timeYardReply(exchange))
                            break;
                        if (yardStock(stock, 'vt', product.id) === 0)
                            break;
                    }
                    const gift = await cgi.farmTimeNPCGift(npc.npcId, product.id);
                    if (timeYardBlocked(gift) || timeYardWriteUnknown(gift))
                        return gift;
                    const confirmed = timeYardReply(gift);
                    if (!confirmed)
                        break;
                    npc.giftCount++;
                    stock.set(key, yardStock(stock, 'vt', product.id) - 1);
                    updateTimeYardStock(stock, confirmed);
                    onAction(`时光小院赠礼 · ${npc.name} · ${product.name ?? `礼物 #${product.id}`}`);
                }
            }
        }
    }
    // 0x74f52f uses one empty stall and repeats the one-item listing and removal for the outstanding count.
    async runListingTask({ cgi, catalog }, home, stock, count) {
        const stall = rows(home.xiaotanlist)?.find((row) => integer(row.itemid) === 0);
        const xtid = positive(stall?.xtid);
        if (!xtid || count <= 0)
            return { complete: false };
        const products = yardProducts(catalog);
        const stockedGift = [...stock].find(([key, amount]) => key.startsWith('vt_') && amount > 0);
        const stockedId = positive(stockedGift?.[0].slice(3));
        const item = stockedId ? products.find(({ id }) => id === stockedId) : bestYardProduct(products, 3, stock);
        const type = positive(item?.type);
        if (!item || !type)
            return { complete: false };
        if (yardStock(stock, 'vt', item.id) === 0) {
            const exchange = await exchangeOneYardGift(cgi, stock, item.id, item);
            if (timeYardBlocked(exchange) || timeYardWriteUnknown(exchange))
                return { complete: false, stopped: exchange };
            if (!timeYardReply(exchange) || yardStock(stock, 'vt', item.id) === 0)
                return { complete: false };
        }
        const key = `vt_${item.id}`;
        for (let listed = 0; listed < count; listed++) {
            const up = await cgi.farmTimeStallList(xtid, item.id, type % 3 + 1);
            if (timeYardBlocked(up) || timeYardWriteUnknown(up))
                return { complete: false, stopped: up };
            const listedReply = timeYardReply(up);
            if (!listedReply)
                return { complete: false };
            stock.set(key, Math.max(0, yardStock(stock, 'vt', item.id) - 1));
            updateTimeYardStock(stock, listedReply);
            const down = await cgi.farmTimeStallRemove(xtid);
            if (timeYardBlocked(down) || timeYardWriteUnknown(down))
                return { complete: false, stopped: down };
            const removed = timeYardReply(down);
            if (!removed)
                return { complete: false };
            stock.set(key, yardStock(stock, 'vt', item.id) + 1);
            updateTimeYardStock(stock, removed);
            if (yardStock(stock, 'vt', item.id) === 0 && listed + 1 < count)
                return { complete: false };
        }
        return { complete: true };
    }
    async runTasks({ cgi, catalog, giftOptions, onAction, visitorOptions }, tasks, home, yard, stock, roomChanged, onAdmitted) {
        const occupied = yard.rooms.filter(({ canTalk }) => canTalk);
        const npcNames = new Map(yard.npcs.map(({ npcId, name }) => [npcId, name]));
        const vacancies = new Map(yard.rooms.filter(({ roomStatus }) => roomStatus === 0).map((room) => [room.roomId, room]));
        const preferences = Object.values(catalog.UpStarEffect ?? {});
        let knownGuests = occupied.filter(({ npcId }) => npcNames.has(npcId)).length;
        const cancel = async (task) => {
            const reply = await cgi.farmTimeTaskCancel(task.npcId);
            if (timeYardReply(reply))
                onAction(`更换时光小院任务 · ${task.title}`);
            return reply;
        };
        const keywords = visitorOptions?.abandon ?? [];
        if (roomChanged) {
            for (const task of tasks) {
                if (task.taskType === 0 && visitorOptions?.forbiddenNpcs.includes(task.npcId))
                    continue;
                if (matchesYardKeywords(task.description, keywords))
                    continue;
                if (task.taskType !== 0 || task.npcType === undefined || task.npcType === 1)
                    continue;
                const result = await cancel(task);
                if (timeYardBlocked(result))
                    return result;
            }
        }
        for (const [index, task] of tasks.entries()) {
            if (task.taskType === 0 && visitorOptions?.forbiddenNpcs.includes(task.npcId))
                continue;
            if (matchesYardKeywords(task.description, keywords)) {
                if (!task.description?.includes('住店3日')) {
                    const reply = await cgi.farmTimeTaskCancel(task.npcId);
                    if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
                        return reply;
                    if (timeYardReply(reply))
                        onAction(`放弃时光小院任务 · ${task.title}`);
                }
                continue;
            }
            if (task.taskType === undefined)
                continue;
            if (task.taskType === 0) {
                if (vacancies.size === 0 || task.npcType === undefined)
                    continue;
                let roomId;
                if (task.npcType === 1) {
                    if (visitorOptions?.fixedRoom === false)
                        roomId = vacancies.keys().next().value;
                    else {
                        const name = npcNames.get(task.npcId);
                        const preferred = fixedYardRoom(catalog, task.npcId) ?? (name && preferences.find((entry) => entry.NPC === name)?.roomName);
                        roomId = [...vacancies.values()].find((room) => room.name === preferred)?.roomId;
                        if (visitorOptions && catalog.role?.[`id${task.npcId}`] && roomId === undefined)
                            continue;
                    }
                    if (knownGuests > 0 && roomId === undefined)
                        continue;
                }
                else {
                    if (roomChanged)
                        continue;
                    if (knownGuests === 0 || tasks.slice(index + 1).some(({ npcType }) => npcType === 1)) {
                        const result = await cancel(task);
                        if (timeYardBlocked(result))
                            return result;
                        continue;
                    }
                    roomId = vacancies.keys().next().value;
                }
                const result = await cgi.farmTimeTaskCommit(task.npcId, roomId);
                if (timeYardBlocked(result))
                    return result;
                const accepted = timeYardReply(result);
                if (accepted) {
                    const confirmed = roomId ?? positive(accepted.roomid);
                    if (confirmed)
                        vacancies.delete(confirmed);
                    else
                        vacancies.clear();
                    if (knownGuests === 0 && task.npcType === 1)
                        this.seenDepartureDay = false;
                    if (npcNames.has(task.npcId))
                        knownGuests++;
                    onAdmitted();
                    onAction(`安排时光小院住客 · ${npcNames.get(task.npcId) ?? task.title}`);
                }
                continue;
            }
            if (task.taskType === 8 && visitorOptions) {
                const result = await exchangeFriendYardStalls({ cgi, catalog, onAction }, home, stock, task, 'desktop');
                if (result.stopped)
                    return result.stopped;
                if (!result.complete)
                    continue;
                const reply = await cgi.farmTimeTaskCommit(task.npcId);
                if (timeYardBlocked(reply) || timeYardWriteUnknown(reply))
                    return reply;
                if (timeYardReply(reply))
                    onAction(`交付时光小院任务 · ${task.title}`);
                continue;
            }
            let complete = task.complete;
            if (!complete && task.taskType === 1) {
                const requirement = task.itemRequirement;
                if (!giftOptions?.timeStopGift && requirement) {
                    const { itemId, count } = requirement;
                    let remaining = count - yardStock(stock, 'vt', itemId);
                    while (remaining > 0) {
                        const before = yardStock(stock, 'vt', itemId);
                        const exchange = await exchangeOneYardGift(cgi, stock, itemId, catalog.product?.[String(itemId)]);
                        if (timeYardBlocked(exchange) || timeYardWriteUnknown(exchange))
                            return exchange;
                        const after = yardStock(stock, 'vt', itemId);
                        if (!timeYardReply(exchange) || after <= before)
                            break;
                        remaining = count - after;
                    }
                    complete = remaining <= 0;
                }
                if (!complete) {
                    const result = await cancel(task);
                    if (timeYardBlocked(result) || timeYardWriteUnknown(result))
                        return result;
                    continue;
                }
            }
            if (!complete && task.taskType === 5) {
                const riceId = 6085;
                const rice = yardStock(stock, 'crop', riceId);
                const deficit = (task.total ?? 0) - (task.current ?? 0);
                if (rice > 0 && rice <= deficit) {
                    const batch = await sellTimeFruitBatches(cgi, riceId, deficit, () => yardStock(stock, 'crop', riceId) > 0, (result, amount) => {
                        const actual = positive(result.num) ?? amount;
                        stock.set(`crop_${riceId}`, Math.max(0, yardStock(stock, 'crop', riceId) - actual));
                        updateTimeYardStock(stock, result);
                    });
                    if (batch.stopped)
                        return batch.stopped;
                    complete = batch.firstConfirmed;
                }
                if (!complete) {
                    const result = await cancel(task);
                    if (timeYardBlocked(result) || timeYardWriteUnknown(result))
                        return result;
                    continue;
                }
            }
            if (!complete && task.taskType === 6) {
                for (const { npcId, roomId } of occupied) {
                    const talk = await cgi.farmTimeTalk(npcId, roomId);
                    if (timeYardBlocked(talk))
                        return talk;
                    if (timeYardReply(talk)) {
                        complete = true;
                        break;
                    }
                }
            }
            if (!complete && task.taskType === 7) {
                const listing = await this.runListingTask({ cgi, catalog }, home, stock, (task.total ?? 0) - (task.current ?? 0));
                if (listing.stopped)
                    return listing.stopped;
                complete = listing.complete;
                if (!complete) {
                    const result = await cancel(task);
                    if (timeYardBlocked(result) || timeYardWriteUnknown(result))
                        return result;
                    continue;
                }
            }
            if (!complete && task.taskType === 10) {
                const eligible = giftOptions?.autoTimeFriend && yard.npcs.some((npc) => npc.giftCount < npc.giftLimit
                    && !visitorOptions?.forbiddenNpcs.includes(npc.npcId)
                    && (npc.giftLimit >= visitPowerThreshold || (integer(npc.favor) ?? 0) < 100)
                    && (!giftOptions.timeOnlyInRoom || occupied.some(({ npcId }) => npcId === npc.npcId)));
                if (!eligible) {
                    const result = await cancel(task);
                    if (timeYardBlocked(result) || timeYardWriteUnknown(result))
                        return result;
                }
                continue;
            }
            if (complete && completeTaskTypes.has(task.taskType)) {
                const result = await cgi.farmTimeTaskCommit(task.npcId);
                if (timeYardBlocked(result))
                    return result;
                const confirmed = timeYardReply(result);
                if (confirmed) {
                    if (task.taskType === 1 && task.itemRequirement) {
                        const { itemId } = task.itemRequirement;
                        stock.set(`vt_${itemId}`, Math.max(0, yardStock(stock, 'vt', itemId) - 1));
                    }
                    updateTimeYardStock(stock, confirmed);
                    onAction(`交付时光小院任务 · ${task.title}`);
                }
                else if (task.taskType === 1) {
                    if (timeYardWriteUnknown(result))
                        return result;
                    const canceled = await cancel(task);
                    if (timeYardBlocked(canceled) || timeYardWriteUnknown(canceled))
                        return canceled;
                }
            }
            else if (task.taskType === 3 || task.taskType === 8 || (!complete && cancelIncompleteTypes.has(task.taskType))) {
                const result = await cancel(task);
                if (timeYardBlocked(result))
                    return result;
            }
        }
    }
}
