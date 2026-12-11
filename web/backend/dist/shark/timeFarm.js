import { AutomaticWorkSuspended } from '../qq/cgi.js';
import { experienceInteger as integer } from '../workers/experience.js';
import { timeYardBlocked, timeYardReply, timeYardWriteUnknown } from '../workers/modules/timeYard.js';
import { classicTimeSeedIds, timeSeedIds } from './timeFarmSeeds.js';
import { SharkTimeFarmFertilizer, timeFarmWakeAt } from './timeFarmFertilizer.js';
import { runJieqiScore } from './jieqiScore.js';
export const EMPTY_SHARK_TIME_FARM_STATE = {
    shopDay: '', riceDay: '', quizDay: '', quiz: { expiresAt: 0, tried: [], correct: false },
    lastSeason: { expiresAt: 0, ids: [] },
};
const timeSpace = 'cgi_farm_time_space';
const timeSpaceWrites = new Set(['newland', 'landup', 'harvest', 'dig', 'plant', 'fertilize', 'sell', 'gettaskaward']);
const seedActivity = 'cgi_farm_seedhb';
const npcQuizLifetime = 7 * 86_400;
export const SHARK_TIME_FARM_TICK_MS = 20_000;
function object(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
function rows(value) {
    if (Array.isArray(value))
        return value.filter((row) => object(row) !== undefined);
}
function timePlots(home) {
    const plots = new Map();
    for (const item of rows(home.farmlandstatus) ?? []) {
        const id = positive(item.landid);
        if (id !== undefined)
            plots.set(id, item);
    }
    return plots;
}
function timeLandRequestId(plot, id) {
    return typeof plot.landid === 'string' ? plot.landid : id;
}
function backpackRows(reply) {
    if (!reply.ok)
        return [];
    const data = object(reply.data);
    const code = integer(data?.ecode);
    if (code !== undefined && code !== 0)
        return [];
    return rows(Array.isArray(reply.data) ? reply.data : data?.res ?? data?.data ?? data?.repertory ?? data?.seedList) ?? [];
}
function seedInventory(backpack) {
    const stock = new Map();
    for (const seed of backpack) {
        const id = positive(seed.cId ?? seed.id);
        if (id !== undefined && !stock.has(id))
            stock.set(id, nonnegative(seed.amount ?? seed.num) ?? 0);
    }
    return stock;
}
function nonnegative(value) {
    const number = integer(value);
    if (number !== undefined && number >= 0)
        return number;
}
function positive(value) {
    const number = integer(value);
    if (number !== undefined && number > 0)
        return number;
}
function dayKey(date) {
    return `${date.getFullYear()}-${String(date.getMonth() + 1).padStart(2, '0')}-${String(date.getDate()).padStart(2, '0')}`;
}
class TimeFarmStopped {
    reply;
    constructor(reply) {
        this.reply = reply;
    }
}
function confirmedWrite(reply) {
    if (timeYardWriteUnknown(reply))
        throw new TimeFarmStopped(reply);
    return timeYardReply(reply);
}
/** plantEngine 59490: use the shop entry id and reserve a single balance across all purchases. */
async function stockUpTimeSeeds(send, shop, money, need, credit, onAction) {
    let complete = true;
    let left = need;
    for (const item of shop) {
        if (left <= 0)
            break;
        const maximum = positive(item.limitmax);
        if (maximum === undefined)
            continue;
        const remaining = maximum - (nonnegative(item.curnum) ?? 0);
        if (remaining <= 0)
            continue;
        const buyid = positive(item.id);
        const price = nonnegative(item.costnum);
        if (!buyid || price === undefined) {
            complete = false;
            continue;
        }
        const buycount = Math.min(remaining, left, price === 0 ? remaining : Math.floor(money / price));
        if (buycount <= 0) {
            complete = false;
            continue;
        }
        const reply = await send('exchange', { act: 2280002, shopid: 1, buyid, buycount });
        const result = confirmedWrite(reply);
        if (result) {
            const quantity = (rows(result.pkg) ?? []).reduce((sum, item) => sum + (nonnegative(item.num) ?? 0), 0);
            const bought = quantity || buycount;
            money -= bought * price;
            left -= bought;
            credit(item.itemid, bought);
            onAction(`时光商店购买 ${String(item.name ?? `#${buyid}`)} ×${bought}`);
        }
        else {
            const data = object(reply.data);
            if (integer(data?.ecode) !== -2 && !String(data?.direction ?? '').includes('上限'))
                complete = false;
        }
    }
    return { complete, bought: need - left };
}
async function sellTimeRice(send, markDay, onAction) {
    const reply = await send('cgi_farm_getusercrop', { f: 1 });
    const obj = timeYardReply(reply);
    const inventory = rows(Array.isArray(reply.data) && reply.ok ? reply.data : obj?.crop ?? object(obj?.data)?.crop);
    if (!inventory)
        return;
    const rice = inventory.find((item) => positive(item.cId) === 6085 && positive(item.amount ?? item.num)
        && item.isLock !== true && integer(item.isLock) !== 1);
    markDay();
    if (!rice)
        return;
    const num = positive(rice.amount ?? rice.num);
    const sold = confirmedWrite(await send(timeSpace, { act: 'sell', cropid: 6085, num, type: 1 }));
    if (sold)
        onAction(`自动出售水稻 ×${nonnegative(sold.num) ?? num}`);
}
/** plantEngine 78036 derives the next tier from the bitmaps that are present. */
async function growTimeLand(send, home, rule, onAction, delay) {
    const user = object(home.userinfo);
    const level = Number(user?.level || 0);
    const initialEnergy = Number(user?.timeenergy || 0);
    let money = Number(user?.timemoney || 0);
    let reclaimed = false;
    const tryGrowth = async (quote, target) => {
        if (!quote)
            return;
        const reopen = target === undefined;
        const needLevel = Number((reopen ? quote.level : quote.needlv) || 0);
        const price = Number((reopen ? quote.timemoney : quote.needtimemoney) || 0);
        const needEnergy = Number((reopen ? quote.timeenergy : quote.needenergy) || 0);
        if (!(level >= needLevel && money >= price && initialEnergy >= needEnergy))
            return;
        const outcome = confirmedWrite(await send(timeSpace, target === undefined ? { act: 'newland' } : { act: 'landup', target }));
        if (!outcome)
            return;
        onAction(target === undefined ? '时光农场开垦新土地' : `时光土地升级至 ${Math.log2(target) + 1} 级`);
        if (reopen)
            reclaimed = true;
        else {
            money -= price;
            await delay(2000);
        }
    };
    if (rule.auto_reclaim_land) {
        await tryGrowth(object(timeYardReply(await send(timeSpace, { act: 'newlandcond' }))?.res));
    }
    if (rule.auto_upgrade_land) {
        const check = timeYardReply(await send(timeSpace, { act: 'landupcond' }));
        const quotes = rows(check?.landupconds ?? object(check?.res)?.landupconds) ?? [];
        const bitmaps = new Set((rows(home.farmlandstatus) ?? []).map((plot) => positive(plot.bitmap)));
        for (const bitmap of [...bitmaps].sort((a, b) => (a ?? 0) - (b ?? 0))) {
            if (bitmap === undefined)
                continue;
            const target = 2 ** (Math.round(Math.log2(bitmap)) + 1);
            await tryGrowth(quotes.find((quote) => positive(quote.target) === target), target);
        }
    }
    return reclaimed;
}
export class SharkTimeFarmRunner {
    context;
    fertilizer = new SharkTimeFarmFertilizer();
    pending;
    wakeAt;
    wakeRevision = 0;
    seasonalPurchaseKey;
    season;
    storeSeedIds;
    orderSlots;
    orderHouseLevel;
    stallSeedIds;
    lastTaskReadAt;
    lastHomeAt;
    homeRevision = 0;
    lastScore;
    counts;
    lastRound;
    logs = [];
    snapshot() {
        return { running: !!this.pending, homeAt: this.lastHomeAt, homeRevision: this.homeRevision, nextWakeAt: this.wakeAt,
            counts: this.counts && { ...this.counts }, round: this.lastRound, score: this.lastScore, logs: this.logs.slice() };
    }
    record(text) {
        this.logs.unshift({ at: this.context.now(), text });
        if (this.logs.length > 100)
            this.logs.pop();
    }
    recordStageError(stage, error) {
        if (error instanceof AutomaticWorkSuspended || error instanceof TimeFarmStopped)
            throw error;
        const message = `${stage}异常[${error instanceof Error ? error.message : String(error)}]`;
        this.record(message);
        return message;
    }
    delay;
    constructor(context) {
        this.context = context;
        this.delay = context.delay ?? ((ms) => new Promise(resolve => setTimeout(resolve, ms)));
    }
    get due() {
        return !this.pending && (this.wakeAt === undefined || this.context.now() >= this.wakeAt);
    }
    invalidateWake() {
        this.wakeAt = undefined;
        this.wakeRevision++;
    }
    reset() {
        this.invalidateWake();
        this.fertilizer.reset();
        this.seasonalPurchaseKey = undefined;
        this.season = undefined;
        this.storeSeedIds = undefined;
        this.orderSlots = undefined;
        this.orderHouseLevel = undefined;
        this.stallSeedIds = undefined;
        this.lastTaskReadAt = undefined;
        this.lastHomeAt = undefined;
        this.lastScore = undefined;
        this.lastRound = undefined;
        this.counts = undefined;
        this.logs.length = 0;
    }
    async run(rule, _force = false, homeSync = 'onChange') {
        if (rule.enable_time === false)
            return { ok: true, actions: 0, summary: '时光模块已关闭' };
        if (this.pending)
            return this.pending;
        const revision = this.wakeRevision;
        const counts = { planted: 0, harvested: 0, ripened: 0, dug: 0, errors: 0 };
        this.counts = counts;
        const pending = this.runRound(rule, homeSync, counts);
        this.pending = pending;
        try {
            const result = await pending;
            if (revision === this.wakeRevision) {
                this.wakeAt = result.nextWakeAt;
                this.lastRound = { at: this.context.now(), ok: result.ok, actions: result.actions, summary: result.summary };
                this.record(result.summary);
                this.record(`时光扫描完成：种植${counts.planted} 收获${counts.harvested} 秒熟${counts.ripened} 铲除${counts.dug} 异常${counts.errors}`);
            }
            return result;
        }
        catch (error) {
            if (revision === this.wakeRevision && !(error instanceof AutomaticWorkSuspended))
                this.wakeAt = this.context.now() + 300;
            throw error;
        }
        finally {
            this.pending = undefined;
        }
    }
    send = async (path, fields, channel = 'nc') => {
        if ((path === timeSpace && timeSpaceWrites.has(String(fields.act)))
            || (path === 'exchange' && (fields.act === 2280002 || fields.act === 2268002))) {
            this.lastHomeAt = undefined;
            this.context.onHomeInvalidated?.();
        }
        const reply = await this.context.cgi.callShark(channel, path, fields);
        if (timeYardBlocked(reply))
            throw new TimeFarmStopped(reply);
        return reply;
    };
    readHome = async (publish = true, previousPlots) => {
        if (publish)
            this.lastHomeAt = undefined;
        const reply = await this.send(timeSpace, { act: 'index' });
        const data = timeYardReply(reply);
        const home = object(data?.res) ?? data;
        if (!data || !home || !Array.isArray(home.farmlandstatus)) {
            // The engine reuses the previous plots on a parsed reply without a new list.
            // Its spending inputs still come from the current response.
            if (Array.isArray(previousPlots) && (data || integer(object(reply.data)?.ecode) !== undefined))
                return { ...object(data?.res), farmlandstatus: previousPlots };
            throw new TimeFarmStopped({ ...reply, message: '时光农地首页未确认' });
        }
        if (publish) {
            this.context.onHome(data);
            this.lastHomeAt = this.context.now();
            this.homeRevision++;
        }
        return home;
    };
    async score(rule, onAction) {
        const { qq, uid } = this.context.owner();
        const identity = { uinY: qq, uIdx: uid };
        return runJieqiScore({
            previous: this.lastScore,
            onSnapshot: snapshot => { this.lastScore = snapshot; },
            rule, localTime: () => new Date(this.context.now() * 1000), isVip: this.context.isFarmVip, onAction,
            read: async (act, fields) => timeYardReply(await this.send(seedActivity, { act, ...identity, ...fields })),
            write: async (act, fields) => confirmedWrite(await this.send(seedActivity, { act, ...identity, ...fields })),
            readCrops: async () => {
                const reply = await this.send('cgi_farm_getusercrop', { f: 1 });
                if (Array.isArray(reply.data))
                    return reply.ok ? rows(reply.data) : undefined;
                const data = object(reply.data);
                const ecode = integer(data?.ecode);
                // jqCrops keeps zero stock on a parsed reply without a crop list.
                if (data && (reply.ok || (ecode !== undefined && ecode !== 0)))
                    return rows(data.crop) ?? [];
            },
            delay: this.delay,
        });
    }
    async digTargets(targets, needsDig, onAction, rejected, publishBatchRead = true) {
        const { send, readHome } = this;
        let remaining = targets;
        let batchOk = false;
        let dug = 0;
        if (targets.length > 1) {
            const reply = await send(timeSpace, { act: 'dig', landid: targets.join(',') });
            batchOk = !!timeYardReply(reply);
            const afterBatch = timePlots(await readHome(publishBatchRead, publishBatchRead && !timeYardWriteUnknown(reply) ? [] : undefined));
            const selected = new Set(targets.map(Number));
            remaining = [];
            let cleared = 0;
            for (const [id, item] of afterBatch) {
                if (!selected.has(id))
                    continue;
                if (needsDig(item))
                    remaining.push(timeLandRequestId(item, id));
                else if (integer(item.a) === 0)
                    cleared++;
            }
            if (cleared)
                onAction(`批量铲除时光土地 ${cleared} 块`);
            if (timeYardWriteUnknown(reply) && cleared !== targets.length)
                throw new TimeFarmStopped(reply);
        }
        for (const landid of remaining) {
            const reply = await send(timeSpace, { act: 'dig', landid });
            if (confirmedWrite(reply)) {
                dug++;
                onAction(`铲除时光土地 ${landid}`);
            }
            else
                rejected?.(landid, reply);
        }
        return batchOk && dug === 0 ? targets.length : dug;
    }
    async panel(action, rule, landid) {
        let actions = 0;
        const failures = [];
        const rejected = (id, reply) => {
            const reason = object(reply.data)?.direction;
            const message = action === 'harvest'
                ? `时光土地[${id}]收获失败:${reason || '未知错误'}`
                : `地块 ${id}：${reason || reply.message || '操作被拒绝'}`;
            failures.push(message);
            this.record(message);
        };
        const note = (label) => { actions++; this.record(label); this.context.onAction(label); };
        try {
            if (action === 'score') {
                const summary = rule.jq_score_enable ? await this.score(rule, note) : '节气控分已关闭';
                return { ok: true, actions, summary };
            }
            if (action === 'sync' && this.lastHomeAt !== undefined
                && this.context.now() - this.lastHomeAt <= (Number(rule.time_interval) || 60) * 60 + 60) {
                return { ok: true, actions, summary: '时光地块数据仍有效' };
            }
            if (action === 'sync' || action === 'refresh') {
                await this.readHome();
                return { ok: true, actions, summary: '已刷新时光地块' };
            }
            try {
                // The button reads its targets first. Only the subsequent panel sync publishes them.
                const selection = timeYardReply(await this.send(timeSpace, { act: 'index' }));
                const home = object(selection?.res) ?? selection;
                if (!Array.isArray(home?.farmlandstatus))
                    failures.push('时光农地首页未确认');
                const plots = timePlots(home ?? {});
                const targets = [...plots].filter(([id]) => landid === undefined || id === landid);
                const hasCrop = (item) => !!positive(item.a) || integer(item.b) === 7;
                if (action === 'dig') {
                    await this.digTargets(targets.map(([id, plot]) => timeLandRequestId(plot, id)), hasCrop, note, rejected, false);
                }
                else {
                    for (const [id, plot] of targets) {
                        if (!positive(plot.a))
                            continue;
                        const requestId = timeLandRequestId(plot, id);
                        if (action === 'harvest' && integer(plot.b) === 6) {
                            const reply = await this.send(timeSpace, { act: 'harvest', landid: requestId });
                            if (confirmedWrite(reply))
                                note(`时光土地[${requestId}]收获成功`);
                            else
                                rejected(requestId, reply);
                        }
                        if (action === 'ripen' && plot.b !== 6 && plot.b !== 7) {
                            await this.fertilizer.manualRipen(plot, id, rule.time_ripen_tool, {
                                now: this.context.now, growth: this.context.cropGrowth,
                                readBag: async () => backpackRows(await this.send('cgi_farm_getuserseed', { act: 'getUserSeed', mod: 'repertory' }, 'ncf')),
                                fertilize: async (_landid, toolid) => {
                                    const reply = await this.send(timeSpace, { act: 'fertilize', landid: requestId, toolid });
                                    if (!confirmedWrite(reply)) {
                                        rejected(requestId, reply);
                                        return false;
                                    }
                                    note(`时光土地 ${requestId} 施肥 #${toolid}`);
                                    return true;
                                },
                            });
                        }
                    }
                }
            }
            catch (error) {
                if (error instanceof AutomaticWorkSuspended || error instanceof TimeFarmStopped)
                    throw error;
                const verb = { harvest: '收获', dig: '铲除', ripen: '秒熟' }[action];
                const message = `${verb}时光作物异常[${object(error)?.message || error}]`;
                failures.push(message);
                this.record(message);
            }
            await this.readHome();
            return { ok: failures.length === 0, actions, summary: [`确认 ${actions} 项动作`, ...failures].join(' · ') };
        }
        catch (error) {
            if (!(error instanceof TimeFarmStopped))
                throw error;
            return { ok: false, authExpired: error.reply.authExpired, actions, summary: error.reply.message };
        }
    }
    async runRound(rule, homeSync, counts) {
        const { runYard, readState, saveState, owner } = this.context;
        const now = this.context.now();
        const local = new Date(now * 1000);
        const day = dayKey(local);
        const state = readState();
        const setState = (patch) => { Object.assign(state, patch); saveState(state); };
        const notes = [];
        let actions = 0;
        const onAction = (message) => { actions++; notes.push(message); this.record(message); this.context.onAction(message); };
        const { send, readHome } = this;
        let result;
        let nextWakeAt;
        let blocked = false;
        try {
            const readBackpack = async () => backpackRows(await send('cgi_farm_getuserseed', { act: 'getUserSeed', mod: 'repertory' }, 'ncf'));
            const backpack = await readBackpack();
            const stock = seedInventory(backpack);
            const credit = (id, quantity) => {
                const cropid = positive(id);
                const amount = positive(quantity);
                if (cropid && amount)
                    stock.set(cropid, (stock.get(cropid) ?? 0) + amount);
            };
            const readShop = async () => rows(timeYardReply(await send('query', { act: 2280001, shopid: 1 }))?.shop);
            const readStockShop = () => readShop().catch(error => {
                this.recordStageError('时光商店查询', error);
                return undefined;
            });
            const rememberShop = (shop) => {
                this.storeSeedIds = new Set(shop.map(item => positive(item.itemid)).filter(id => id !== undefined));
            };
            const buyStock = async (money, need, defaultSeed) => {
                const shop = defaultSeed === undefined ? await readStockShop() : await readShop();
                if (!shop)
                    return false;
                const entries = defaultSeed === undefined ? shop : shop.filter(item => positive(item.itemid) === defaultSeed).slice(0, 1);
                const result = await stockUpTimeSeeds(send, entries, money, need, credit, onAction);
                if (defaultSeed === undefined && result.bought > 0)
                    rememberShop(shop);
                return result.complete;
            };
            const isTimeSeed = async (id) => {
                if (timeSeedIds.has(id))
                    return true;
                if (!this.storeSeedIds) {
                    const shop = await readStockShop();
                    if (shop)
                        rememberShop(shop);
                }
                return this.storeSeedIds?.has(id) ?? false;
            };
            let home = await readHome(true, []);
            const user = object(home.userinfo);
            const money = nonnegative(user?.timemoney);
            if (rule.auto_buy_time_seed && state.shopDay !== day && money !== undefined) {
                if (await buyStock(money, 999))
                    setState({ shopDay: day });
            }
            const { qq, uid } = owner();
            const identity = { uinY: qq, uIdx: uid };
            const readSeason = async () => {
                if (this.season && this.season.expiresAt > this.context.now())
                    return this.season.data;
                const data = timeYardReply(await send(seedActivity, { act: 9, ...identity }));
                if (!data)
                    return;
                const end = positive(data.endTime);
                const begin = positive(data.beginTime);
                const checkedAt = this.context.now();
                const checkedDate = new Date(checkedAt * 1000);
                const tomorrow = new Date(checkedDate.getFullYear(), checkedDate.getMonth(), checkedDate.getDate() + 1).getTime() / 1000;
                this.season = { data, expiresAt: tomorrow };
                const seeds = rows(data.seedList);
                if (seeds && begin !== undefined && end !== undefined && end > begin && end > checkedAt && end - checkedAt <= 86_400) {
                    const ids = [...new Set(seeds.map((seed) => positive(seed.id)).filter((id) => id !== undefined))];
                    if (ids.length)
                        setState({ lastSeason: { expiresAt: end + (end - begin), ids } });
                }
                return data;
            };
            const claimSeasonSeeds = async (seasonal) => {
                if (!rule.getJieQiSeed || seasonal?.l_seed_ex !== 0 || seasonal.ecode !== 0)
                    return seasonal;
                this.season = undefined;
                const claimed = confirmedWrite(await send(seedActivity, { act: 10, ...identity }));
                for (const item of rows(claimed?.pkg) ?? [])
                    credit(item.id, item.num);
                const recheck = await readSeason();
                if (claimed && positive(recheck?.l_seed_ex))
                    onAction('领取节气种子');
                return recheck;
            };
            if (rule.getJieQiSeed)
                await claimSeasonSeeds(await readSeason());
            const buySeasonSeeds = (filter) => this.buySeasonalSeeds(send, rule, identity, onAction, credit, filter);
            if (rule.purchaseJieQi)
                await buySeasonSeeds();
            else
                this.seasonalPurchaseKey = undefined;
            if (rule.auto_sell_rice && state.riceDay !== day)
                await sellTimeRice(send, () => setState({ riceDay: day }), onAction);
            const quizTime = this.context.now();
            const quizDate = new Date(quizTime * 1000);
            const quizDay = dayKey(quizDate);
            if (rule.auto_answer_npc && quizDate.getHours() >= 12 && state.quizDay !== quizDay) {
                await this.answerQuiz(send, quizTime, quizDay, state, setState, onAction);
            }
            if (await growTimeLand(send, home, rule, onAction, this.delay))
                home = await readHome(true, home.farmlandstatus);
            // A scheduled plugin round visits the yard even when the desktop scan is not due.
            const yard = await runYard(rule, true).catch(error => {
                notes.push(this.recordStageError('时光庭院执行', error));
                return { ok: true, actions: 0, summary: '' };
            });
            blocked = !yard.ok;
            actions += yard.actions;
            if (yard.actions > 0 || !yard.ok)
                notes.push(yard.summary);
            if (yard.ok) {
                if (rule.jq_score_enable) {
                    notes.push(await this.score(rule, onAction).catch(error => this.recordStageError('节气控分执行', error)));
                }
                const vacantHome = await this.clearTimeLand(send, home, readHome, async () => {
                    const season = await readSeason();
                    const current = rows(season?.seedList);
                    const end = positive(season?.endTime);
                    if (!rule.time_auto_dig || !current?.length || (end !== undefined && end <= now)
                        || !state.lastSeason || state.lastSeason.expiresAt <= now)
                        return new Set();
                    const currentIds = new Set(current.map((seed) => positive(seed.id)).filter((id) => id !== undefined));
                    if (!currentIds.size || !Array.isArray(state.lastSeason.ids))
                        return new Set();
                    return new Set(state.lastSeason.ids.filter((id) => !currentIds.has(id)));
                }, onAction, counts);
                const previousSeason = state.lastSeason?.expiresAt > now && Array.isArray(state.lastSeason.ids) ? state.lastSeason.ids : [];
                const planted = await this.plantTimeLand({ send, buyStock, isTimeSeed, readSeason, claimSeasonSeeds, buySeasonSeeds, rule, home: vacantHome,
                    stock, refreshEmptyBag: async () => {
                        if (!backpack.length && !stock.size)
                            for (const [id, amount] of seedInventory(await readBackpack()))
                                stock.set(id, amount);
                    }, previousSeason, uid, onAction, counts });
                const plots = timePlots(vacantHome);
                const fertilized = await this.fertilizer.run({
                    rule, plots, now: this.context.now, growth: this.context.cropGrowth, readBag: readBackpack,
                    onLandError: (id, error) => { this.recordStageError(`时光土地[${id}]施肥/秒熟`, error); counts.errors++; },
                    onRipened: () => { counts.ripened++; },
                    fertilize: async (landid, toolid) => {
                        if (!confirmedWrite(await send(timeSpace, { act: 'fertilize', landid, toolid })))
                            return false;
                        onAction(`时光土地 ${landid} 施肥 #${toolid}`);
                        return true;
                    },
                });
                if (homeSync === 'onChange' && (planted.size || fertilized.changed))
                    await readHome();
                if (rule.auto_claim_task)
                    await this.claimFinishedTasks(send, this.context.now(), onAction)
                        .catch(error => { notes.push(this.recordStageError('时光任务领取', error)); });
                try {
                    nextWakeAt = timeFarmWakeAt({ rule, now: this.context.now(), plots, planted, reducedByLand: fertilized.reducedByLand,
                        growth: this.context.cropGrowth });
                }
                catch (error) {
                    notes.push(this.recordStageError('唤醒点计算', error));
                }
            }
            result = { ok: yard.ok, authExpired: yard.authExpired, actions, summary: notes.join(' · ') || '时光农地与庭院已巡检' };
        }
        catch (error) {
            if (error instanceof TimeFarmStopped) {
                blocked = timeYardBlocked(error.reply);
                result = { ok: false, authExpired: error.reply.authExpired, actions, summary: [...notes, error.reply.message].join(' · ') };
            }
            else {
                result = { ok: false, actions, summary: [...notes, this.recordStageError('时光引擎', error)].join(' · ') };
                counts.errors++;
            }
        }
        result.nextWakeAt = nextWakeAt ?? this.context.now() + 300;
        if (homeSync === 'heartbeat' && !blocked && !result.authExpired) {
            try {
                await readHome();
            }
            catch (error) {
                if (!(error instanceof TimeFarmStopped))
                    throw error;
                if (error.reply.authExpired)
                    return { ...result, ok: false, authExpired: true, summary: error.reply.message };
            }
        }
        return result;
    }
    /** plantEngine 49852 and 178051: harvest before selecting the fresh list of dig targets. */
    async clearTimeLand(send, home, readHome, expiredSeeds, onAction, counts) {
        for (const [landid, crop] of timePlots(home)) {
            if (integer(crop.b) !== 6 || !positive(crop.a))
                continue;
            try {
                const reply = await send(timeSpace, { act: 'harvest', landid: timeLandRequestId(crop, landid) });
                if (confirmedWrite(reply)) {
                    counts.harvested++;
                    onAction(`收获时光土地 ${landid}`);
                }
                else
                    this.record(`时光土地[${landid}]收获失败: ${object(reply.data)?.direction || '未知错误'}`);
            }
            catch (error) {
                this.recordStageError(`时光土地[${landid}]收获`, error);
                counts.errors++;
            }
        }
        const afterHarvestHome = await readHome(true, home.farmlandstatus);
        const afterHarvest = timePlots(afterHarvestHome);
        const expired = await expiredSeeds();
        const needsDig = (item) => integer(item.b) === 7 || expired.has(integer(item.a) ?? 0);
        const targets = [...afterHarvest].filter(([, item]) => needsDig(item)).map(([id, item]) => timeLandRequestId(item, id));
        try {
            counts.dug += await this.digTargets(targets, needsDig, onAction, (id, reply) => this.record(`时光土地[${id}]铲除失败: ${object(reply.data)?.direction || '未知错误'}`));
        }
        catch (error) {
            this.recordStageError('时光铲除', error);
            counts.errors++;
        }
        return readHome(true, afterHarvestHome.farmlandstatus);
    }
    /** plantEngine 51889, 65817 and 180143: refill, then allocate and plant each vacant plot. */
    async plantTimeLand(round) {
        const { send, buyStock, isTimeSeed, readSeason, claimSeasonSeeds, buySeasonSeeds, rule, home, stock, previousSeason, uid, onAction } = round;
        const planted = new Map();
        const empty = [...timePlots(home)].filter(([, land]) => (Number(land.a) || 0) <= 0);
        if (!empty.length)
            return planted;
        const amount = (id) => stock.get(id) ?? 0;
        const defaultSeed = positive(rule.time_default_seed);
        const money = nonnegative(object(home.userinfo)?.timemoney) ?? 0;
        if (rule.auto_buy_time_seed) {
            if (defaultSeed !== undefined) {
                await round.refreshEmptyBag();
                if (amount(defaultSeed) < empty.length)
                    await buyStock(money, empty.length - amount(defaultSeed), defaultSeed);
            }
            let shortage = empty.length;
            for (const [id, count] of stock) {
                if (count > 0 && await isTimeSeed(id))
                    shortage -= count;
            }
            if (shortage > 0)
                await buyStock(money, shortage);
        }
        if (rule.enable_time_plant === false)
            return planted;
        const planned = new Map();
        const remaining = (id) => amount(id) - (planned.get(id) ?? 0);
        const reserve = (id) => { planned.set(id, (planned.get(id) ?? 0) + 1); return id; };
        const pickScheme = async (value) => {
            const scheme = Number(String(value).replace('#', ''));
            if (scheme === 1 || scheme === 3) {
                for (const id of stock.keys()) {
                    if (remaining(id) > 0 && await isTimeSeed(id))
                        return reserve(id);
                }
            }
            if (scheme === 2 || scheme === 3) {
                const season = await claimSeasonSeeds(await readSeason());
                if (!season)
                    return;
                const ids = (rows(season?.seedList) ?? []).map((item) => positive(item.id));
                const stocked = (id) => id !== undefined && remaining(id) > 0;
                let id = ids.find(stocked);
                if (id === undefined && rule.purchaseJieQi) {
                    await buySeasonSeeds(stocked);
                    id = ids.find(stocked);
                }
                return id === undefined ? undefined : reserve(id);
            }
            if (scheme === 4) {
                const season = await readSeason();
                const seasonal = new Set([...previousSeason, ...(rows(season?.seedList) ?? []).map((item) => positive(item.id))]);
                return [...stock].find(([id, count]) => count > 0 && !seasonal.has(id))?.[0];
            }
            const candidates = classicTimeSeedIds[scheme] ?? await this.readClassicTimeSeeds(send, scheme, uid);
            return rule.autoBuySeeds ? candidates[0] : candidates.find((id) => amount(id) > 0);
        };
        const plotRules = String(rule.time_planting_rules || '').split('|');
        const choose = async (landid) => {
            for (const entry of plotRules) {
                const [range, value] = entry.split('=');
                if (!range || !value)
                    continue;
                const [start, end = start] = range.split('-').map(Number);
                if (landid < start || landid > end || !Number.isFinite(start) || !Number.isFinite(end))
                    continue;
                const seed = value.trim();
                if (seed.startsWith('#'))
                    return pickScheme(seed);
                const id = positive(seed);
                if (id !== undefined && amount(id) > 0)
                    return id;
            }
            if (rule.time_scheme) {
                const id = await pickScheme(rule.time_scheme);
                if (id)
                    return id;
            }
            if (defaultSeed !== undefined && amount(defaultSeed) > 0)
                return defaultSeed;
            if (!rule.time_planting_rules && !rule.time_scheme)
                return await pickScheme(1) ?? defaultSeed;
        };
        for (const [landid, land] of empty) {
            try {
                const cropid = await choose(landid);
                if (!cropid)
                    continue;
                const reply = await send(timeSpace, { act: 'plant', landid, cropid });
                if (confirmedWrite(reply)) {
                    round.counts.planted++;
                    stock.set(cropid, Math.max(0, amount(cropid) - 1));
                    onAction(`时光土地 ${landid} 播种 #${cropid}`);
                    planted.set(landid, { a: cropid, q: this.context.now(), s: land.s });
                }
                else {
                    stock.set(cropid, 0);
                    this.record(`时光土地[${landid}]种植失败: ${object(reply.data)?.direction || '未知错误'}`);
                }
            }
            catch (error) {
                this.recordStageError(`时光土地[${landid}]种植`, error);
                round.counts.errors++;
            }
        }
        return planted;
    }
    async readClassicTimeSeeds(send, scheme, uid) {
        if (scheme === 9) {
            if (!this.stallSeedIds) {
                const stall = timeYardReply(await send('cgi_farm_xiaotan_index', { uId: uid, uIdx: uid, from: 0 }));
                this.stallSeedIds = (rows(stall?.npc) ?? []).map((item) => positive(item.id)).filter((id) => id !== undefined);
            }
            return this.stallSeedIds;
        }
        if (scheme < 10 || scheme > 15 || !Number.isInteger(scheme))
            return [];
        const fixedLevels = [1, 3, 4, 5, 6];
        if (scheme === 10 && this.orderHouseLevel === undefined) {
            const house = timeYardReply(await send('act_ios_dingdan', { act: 'index', platform: 14 }));
            this.orderHouseLevel = positive(house?.lv);
        }
        else if (scheme !== 10 && !this.orderSlots) {
            const orders = timeYardReply(await send('cgi_farm_order_index', { queryData: 1 }));
            this.orderSlots = rows(orders?.info);
        }
        const level = scheme === 10 ? this.orderHouseLevel ?? 6 : fixedLevels[scheme - 11];
        const ids = new Set();
        for (const slot of this.orderSlots ?? []) {
            if (integer(slot.level) !== level)
                continue;
            for (const condition of rows(slot.condition) ?? []) {
                const id = positive(condition.itemid);
                if (id !== undefined && integer(condition.type) === 5)
                    ids.add(id);
            }
        }
        return [...ids];
    }
    async buySeasonalSeeds(send, rule, identity, onAction, credit, filter) {
        const targets = Array.isArray(rule.purchaseJieQiNums) ? rule.purchaseJieQiNums.slice(0, 4).map((n) => Math.min(30, nonnegative(n) ?? 0)) : [];
        if (!targets.some(Boolean)) {
            this.seasonalPurchaseKey = undefined;
            return;
        }
        const version = typeof rule.version === 'string' ? rule.version : '';
        const key = JSON.stringify([targets, version]);
        if (!filter) {
            if (this.seasonalPurchaseKey === key)
                return;
            this.seasonalPurchaseKey = key;
        }
        const shop = rows(timeYardReply(await send('cgi_farm_seedhb', { act: 11, ...identity }))?.seedList);
        if (!shop)
            return;
        const clientVersion = version ? { version } : {};
        const balance = timeYardReply(await send('cgi_farm_qzuan_query', { ...identity, ...clientVersion }));
        let diamonds = nonnegative(balance?.balance);
        if (diamonds === undefined)
            return;
        for (const [index, item] of shop.entries()) {
            const id = positive(item.itemId);
            const cropid = positive(item.id);
            if (filter && (cropid === undefined || !filter(cropid)))
                continue;
            const price = nonnegative(item.price);
            const bought = nonnegative(item.buyTimes);
            if (bought === undefined)
                continue;
            const num = Math.min(targets[index] ?? 0, positive(item.buyTimesLimit) ?? 30) - bought;
            if (!id || price === undefined || num <= 0 || price * num > diamonds)
                continue;
            if (confirmedWrite(await send('cgi_farm_seedhb', { act: 12, ...identity, ...clientVersion, platform: 14, id, num }))) {
                diamonds -= price * num;
                credit(cropid, num);
                onAction(`购买节气种子 #${positive(item.id) ?? id} ×${num}`);
            }
        }
    }
    async claimFinishedTasks(send, now, onAction) {
        if (this.lastTaskReadAt !== undefined && now - this.lastTaskReadAt < 600)
            return;
        this.lastTaskReadAt = now;
        const index = timeYardReply(await send(timeSpace, { act: 'querytask' }));
        const tasks = rows(object(index?.res)?.tasks) ?? [];
        for (const task of tasks) {
            const taskid = positive(task.id);
            if (integer(task.status) !== 2 || !taskid)
                continue;
            const reply = await send(timeSpace, { act: 'gettaskaward', taskid });
            const award = confirmedWrite(reply);
            if (!award) {
                this.record(`时光任务 #${taskid} 领奖失败：${object(reply.data)?.direction || '未知错误'}`);
                continue;
            }
            const rewards = (rows(award.pkg) ?? []).map(item => `${item.name || item.id}x${item.num}`).join(' ');
            onAction(`领取时光任务奖励 #${taskid}${rewards ? '，获得[' + rewards + ']' : ''}`);
            await this.delay(2000);
        }
    }
    async answerQuiz(send, now, day, state, setState, onAction) {
        const question = timeYardReply(await send('query', { act: 2268001 }));
        const options = object(question?.qinfo);
        if (!question || !options)
            return;
        const saved = state.quiz && state.quiz.expiresAt > now ? state.quiz : { expiresAt: now + npcQuizLifetime, tried: [], correct: false };
        const tried = new Set(saved.tried);
        if (question.fin === true || integer(question.fin) === 1) {
            const answer = positive(question.opt);
            if (answer && answer <= 4)
                tried.add(answer);
            setState({ quizDay: day, quiz: { expiresAt: now + npcQuizLifetime, tried: [...tried], correct: saved.correct || integer(question.result) === 1 } });
            return;
        }
        if (saved.correct) {
            setState({ quizDay: day });
            return;
        }
        const positions = [1, 2, 3, 4];
        const lastOption = positions.filter(n => options[`option${n}`] != null).at(-1) ?? 0;
        const opt = positions.find(n => n <= lastOption && !tried.has(n));
        if (!opt) {
            setState({ quizDay: day });
            return;
        }
        const answer = confirmedWrite(await send('exchange', { act: 2268002, opt }));
        if (!answer)
            return;
        tried.add(opt);
        const correct = integer(answer.result) === 1;
        setState({ quizDay: day, quiz: { expiresAt: now + npcQuizLifetime, tried: [...tried], correct } });
        onAction(`时光 NPC 问答${correct ? '答对' : '已提交'}（选项 ${opt}）`);
    }
}
