import { AutomaticWorkSuspended } from '../qq/cgi.js';
import { landSeedPools } from './landSeedPools.js';
export class LandAuthorizationExpired extends Error {
}
const plans = ['', 'back_ids', 'jgf_ids', 'sjms_ids', 'ysj_ids', 'ysj_jgf_ids', 'jieqi', 'xiaotan',
    'xiaowu_ids', 'xiaowu1_ids', 'xiaowu3_ids', 'xiaowu4_ids', 'xiaowu5_ids', 'xiaowu6_ids'];
const tiers = { 0: ['普通', 1], 1: ['红', 1], 2: ['黑', .8],
    4: ['金', .8], 8: ['紫晶', .75], 16: ['蓝晶', .72], 32: ['黑晶', .72] };
const durations = { 1: 3600, 2: 9000, 3: 19800, 7: 28800, 30: 3600, 31: 9000,
    32: 19800, 33: 28800, 36: 9000, 37: 19800, 38: 28800 };
const upgrades = { cgi_farm_upgrade: 'red', cgi_farm_upgrade_black: 'black',
    cgi_farm_upgrade_gold_land: 'gold', cgi_farm_upgrade_zi: 'zi', cgi_farm_upgrade_lan: 'lan', cgi_farm_upgrade_newblack: 'newblack' };
const day = (sec) => Math.floor((sec + 28800) / 86400);
const n = (v) => Number(v) || 0;
const labels = { harvest: '收获', scarify: '铲除', planting: '种植', fertilize: '施肥', dig: '铲除时光作物',
    clearWeed: '除草', spraying: '除虫', water: '浇水', buySeed: '购买种子', reclaim: '开垦', 10: '领取节气种子', 12: '购买节气种子' };
function weekMatches(dates, now) {
    const weekday = (day(now) + 4) % 7;
    if (typeof dates === 'string')
        return dates.includes(String(weekday));
    if (Array.isArray(dates))
        return dates.includes(weekday);
    throw new Error('缺少可查询的星期名单');
}
function growth(land, crop, now, time = false) {
    const tier = n(land.s);
    const factor = time ? { 0: 1, 1: 1, 2: .9, 4: .8, 8: .8 }[tier]
        : crop?.seedLand && 2 ** (crop.seedLand - 1) === tier ? 1 : tiers[tier]?.[1] ?? 1;
    const stages = (crop?.growthStageSeconds ?? []).map(value => value * factor);
    const age = now - n(land.q);
    const index = stages.findIndex(value => value >= age);
    let edge = stages[index] ?? crop?.growthStageSeconds?.at(-1) ?? 0;
    if (index >= 0 && index >= stages.length - 2) {
        edge = Math.round(edge);
        if (edge >= 600)
            edge -= edge % 600;
    }
    return { stages, age, index, remaining: Math.floor(edge) - age };
}
export const emptyLandPlantCache = { owner: '', previous: [], previousUntil: 0, timers: [], delayed: [], seasonDay: -1, season: {} };
// 6.2.7 delayCall adds seconds only for numbers. Every callback needs a later tick.
function hostDelaySeconds(value) {
    if (typeof value !== 'number')
        return 0.001;
    return Number.isNaN(value) ? Infinity : value;
}
export class LandPlantSession {
    season;
    seasonDay = -1;
    previous = [];
    previousUntil = 0;
    house;
    pendingRead;
    timers = new Map();
    delayed = new Map();
    generation = 0;
    sleepCandidates = [];
    constructor(cache) {
        if (!cache)
            return;
        this.previous = cache.previous;
        this.previousUntil = cache.previousUntil;
        this.timers = new Map(cache.timers);
        // Older snapshots used place/crop/time/season. Only the per-place TTL survives a host restart.
        for (const [key, until] of cache.delayed) {
            const place = key.split('/')[0];
            if (/^\d+$/.test(place))
                this.delayed.set(place, Math.max(until, this.delayed.get(place) ?? 0));
        }
        this.seasonDay = cache.seasonDay;
        this.season = cache.season?.ecode == 0 ? cache.season : undefined;
    }
    snapshot(owner) {
        return { owner, previous: this.previous, previousUntil: this.previousUntil, timers: [...this.timers],
            delayed: [...this.delayed], seasonDay: this.seasonDay, season: this.season };
    }
    resetPendingRead() {
        this.generation++;
        this.pendingRead = undefined;
    }
    async run(ctx, rule, command) {
        let actions = 0, wake = 1800, failed = false, expired = false;
        const notes = [];
        const result = (summary, rows) => ({ ok: !failed, actions, wake, authExpired: expired, summary, rows });
        if (!command && !rule.planting)
            return result('自动种植已关闭');
        const now = ctx.now();
        for (const [key, until] of this.timers)
            if (until <= now)
                this.timers.delete(key);
        for (const [key, until] of this.delayed)
            if (until <= now)
                this.delayed.delete(key);
        if (!command && !this.pendingRead)
            this.sleepCandidates = [1800];
        const candidates = command ? [] : this.sleepCandidates;
        const suggest = (seconds) => {
            if (command)
                wake = Math.min(wake, Number(seconds));
            else
                candidates.push(seconds);
        };
        const generation = this.generation;
        const inFlight = [];
        let callbackError;
        const owners = { uIdx: ctx.uid, uinY: ctx.qq };
        const call = async (endpoint, params, channel = 'nc', attempts = 4) => {
            for (let i = 0; i < attempts; i++) {
                if (callbackError)
                    throw callbackError;
                actions++;
                const reply = await ctx.cgi.callShark(channel, endpoint, { ...params, uin: ctx.qq, uid: ctx.uid });
                if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil) {
                    expired = Boolean(reply.authExpired);
                    if (expired)
                        throw new LandAuthorizationExpired(reply.message);
                    throw new Error(reply.message);
                }
                let data = (reply.data ?? {});
                const businessCode = data.ecode;
                if ((params.act === 'fertilize' || params.act === 'dig') && typeof businessCode === 'string' && /^-?\d+$/.test(businessCode)) {
                    data = { ...data, ecode: Number(businessCode) };
                }
                if (/频繁|繁忙|异常/.test(data.direction ?? '') || [reply.httpStatus, data.__status__].some(status => /^50\d$/.test(String(status)))) {
                    await ctx.wait(i * 5);
                    continue;
                }
                if (!reply.ok || (data.ecode !== undefined && n(data.ecode) !== 0)
                    || (data.code !== undefined && n(data.code) !== 1 && data.ecode === undefined)) {
                    failed = true;
                    notes.push(data.direction || reply.message || '请求失败');
                    return reply.httpStatus === undefined || reply.httpStatus === 200 ? data : {};
                }
                if ((endpoint === 'cgi_farm_plant' || endpoint === 'cgi_farm_opt' || endpoint === 'cgi_farm_buyseed'
                    || endpoint === 'cgi_farm_virtualtool_exchange' || ['dig', 'fertilize', 'reclaim', 10, 12].includes(params.act)
                    || params.confirm === 1) && (data.ecode === 0 || data.code === 1 || Array.isArray(data))) {
                    const label = labels[String(params.act)] ?? (params.confirm ? '升级土地' : '使用手套');
                    const place = params.landid ?? (typeof params.place === 'number' ? params.place + 1 : params.place === undefined ? undefined : '全部');
                    ctx.log('[农场土地种植] ' + label + (place === undefined ? '' : ' 地块 ' + place)
                        + (params.cId ? ' ' + (ctx.crop(n(params.cId))?.name ?? params.cId) : '')
                        + (params.tId || params.toolid ? ' 化肥 ' + (params.tId || params.toolid) : ''));
                }
                return data;
            }
            failed = true;
            notes.push(endpoint + ' 重试已用尽');
            return {};
        };
        const plant = (act, place, params = {}) => call('cgi_farm_plant', { act, mod: 'farmlandstatus', place, ...params });
        const cropConfig = (id) => {
            const c = ctx.crop(id);
            if (!c)
                throw new Error('缺少作物 ' + id + ' 的配置');
            return c;
        };
        const growingCrop = (id, needsStageText) => {
            const c = cropConfig(id);
            if (!c.growthStageSeconds?.length || (needsStageText && !c.stageTexts)) {
                throw new Error('缺少作物 ' + id + ' 的成长数据');
            }
            return c;
        };
        const harvest = async (place, id) => {
            const data = await plant('harvest', place);
            if (data.ecode == 0 || data.code == 1 || (Array.isArray(data) && data.length))
                cropConfig(id);
            this.sleepCandidates.push(2);
        };
        const bag = async () => {
            const data = await call('cgi_farm_getuserseed', { act: 'getUserSeed', mod: 'repertory' }, 'ncf');
            return Array.isArray(data) ? data : undefined;
        };
        const cachedSeason = () => this.seasonDay === day(ctx.now()) ? this.season : undefined;
        const season = async () => {
            const data = await call('cgi_farm_seedhb', { act: 9, ...owners });
            const receivedAt = ctx.now();
            if (data.ecode == 0) {
                if (data.endTime && data.endTime > receivedAt && data.endTime - receivedAt <= 86400) {
                    this.previous = data.seedList.map(s => s.id);
                    this.previousUntil = 2 * data.endTime - Number(data.beginTime);
                }
                this.seasonDay = day(receivedAt);
                this.season = data;
            }
            return data;
        };
        let stock = [];
        const instant = async (land, place, time) => {
            const refreshed = await bag();
            stock = refreshed ?? [];
            if (!stock.length)
                suggest(2);
            const { stages, age } = growth(land, growingCrop(n(land.a), false), ctx.now(), time);
            if (stages.length < 2 || !stages.every(Number.isFinite))
                return;
            let from = age;
            for (const [stage, end] of stages.slice(0, -1).entries()) {
                if (end < age)
                    continue;
                const seconds = end - (from === 0 ? stages[stage - 1] : from);
                from = end;
                if (!refreshed)
                    throw new Error('化肥背包未同步');
                if (!Number.isFinite(seconds))
                    continue;
                // The package counts the last matching row but debits the first row with the same ID.
                const amounts = new Map(stock.filter(t => t.tName?.includes('有机')).map(t => [t.tId, n(t.amount)]));
                const available = [30, 31, 32, 33].filter(id => (amounts.get(id) ?? 0) > 0);
                const tool = available.find(id => durations[id] >= seconds)
                    ?? available.find(id => amounts.get(id) * durations[id] >= seconds);
                if (!tool) {
                    notes.push('有机化肥不足');
                    continue;
                }
                const count = Math.max(1, Math.ceil(seconds / durations[tool]));
                const debited = stock.find(t => n(t.tId) === tool);
                for (let i = 0; i < count; i++) {
                    const data = time ? await call('cgi_farm_time_space', { act: 'fertilize', landid: place, toolid: tool })
                        : await plant('fertilize', place, { tId: tool });
                    if (data.ecode === 0)
                        debited.amount = n(debited.amount) - 1;
                }
            }
        };
        try {
            const time = Boolean(command?.time);
            // Each inner retry resumes with the values already read by this outer cycle.
            const pending = command ? undefined : this.pendingRead;
            if (!command)
                this.pendingRead = undefined;
            const home = pending?.home ?? (time ? await call('cgi_farm_time_space', { act: 'index' })
                : await call('cgi_farm_index', { act: 'run', mod: 'user', v_client: 1 }));
            const lands = time ? home.res?.farmlandstatus : home.farmlandStatus;
            if (command?.action === 'show') {
                const rows = (Array.isArray(lands) ? lands : []).map((l, i) => {
                    const c = l.a === 0 ? undefined : growingCrop(n(l.a), true);
                    const g = growth(l, c, ctx.now());
                    if (l.s == null || !Object.hasOwn(tiers, l.s))
                        throw new Error('未知土地等级 ' + l.s);
                    return { land: i + 1, crop: l.a ? (c?.name ?? '#' + l.a) + '(第' + (n(l.j) + 1) + '/' + (c?.harvestNum ?? '?') + '季)' : '空',
                        level: tiers[l.s][0] + '土地', planted: n(l.q),
                        stage: l.a ? c?.stageTexts?.[g.index < 0 ? c.stageTexts.length - 1 : g.index] ?? '' : '', seconds: l.a ? g.remaining : 0 };
                });
                return result('已同步土地', rows);
            }
            if (command) {
                if (!Array.isArray(lands))
                    return { ...result('土地查询失败'), ok: false, refreshPanel: !time };
                for (const [i, l] of lands.entries()) {
                    const index = time ? l.landid : i + 1;
                    if (index == null || (command.land !== undefined && command.land !== Number(index)))
                        continue;
                    if (command.action === 'dig') {
                        if (time)
                            await call('cgi_farm_time_space', { act: 'dig', landid: index });
                        else if (n(l.a) > 0)
                            await plant('scarify', i);
                    }
                    else if ((time ? n(l.a) > 0 : l.a !== 0) && l.b !== 6 && l.b !== 7)
                        await instant(l, time ? index : i, time);
                }
                return { ...result(notes.join(' · ') || '土地操作完成'), refreshPanel: true };
            }
            let jq = pending?.gloveRead?.season ?? cachedSeason();
            if (!jq || (pending && !pending.gloveRead)) {
                jq = await season();
                if (jq.ecode !== 0) {
                    this.pendingRead = { home };
                    failed = true;
                    wake = 30;
                    return result('节气未同步，30 秒后重查');
                }
            }
            if (!lands?.length) {
                failed = true;
                wake = 30;
                return result('土地未同步，30 秒后重查');
            }
            stock = pending?.gloveRead?.stock ?? await bag() ?? [];
            if (!stock.length)
                suggest(2);
            const selectedGloves = Array.isArray(rule.gloveHarvest) ? rule.gloveHarvest : [];
            const glove = selectedGloves[0];
            let useGlove = false;
            if (pending?.gloveRead || (stock.length && selectedGloves.length && rule.gloveHarvestDate && weekMatches(rule.gloveHarvestDate, ctx.now()))) {
                const props = await call('cgi_farm_get_virtualtools', owners);
                if (props.ecode !== 0) {
                    this.pendingRead = { home, gloveRead: { season: jq, stock } };
                    wake = 10;
                    failed = true;
                    return result('手套库存查询失败，10 秒后重查');
                }
                if (!Array.isArray(props.virtualtool))
                    throw new Error('手套库存回包缺少道具列表');
                useGlove = (typeof glove === 'string' || typeof glove === 'number')
                    && props.virtualtool.some(p => p.id == glove && n(p.num) > 0);
            }
            const seed = (id) => stock.find(s => s.cId == id);
            const addSeed = (id, count) => {
                const item = seed(id);
                if (item)
                    item.amount = n(item.amount) + count;
                else
                    stock.push({ cId: Number(id), amount: count });
            };
            let fruit;
            let fruitRead = false;
            const resolve = async (plan, specific) => {
                if (plan === 'back_ids') {
                    const fixedTerm = specific ? cachedSeason() ?? await season() : undefined;
                    for (const seed of stock) {
                        const term = fixedTerm ?? cachedSeason() ?? await season();
                        if (seed.type != 1 || seed.amount < 1 || term.seedList.some(item => item.id == seed.cId)
                            || seed.cName.startsWith('高级') || seed.lifecycle == 0)
                            continue;
                        return seed.cId ?? 0;
                    }
                    return 0;
                }
                if (plan === 'jieqi') {
                    const term = cachedSeason() ?? await season();
                    if (term.ecode !== 0) {
                        if (!specific)
                            suggest(2);
                        return 0;
                    }
                    if (!specific && term.l_seed_ex === 0 && rule.getJieQiSeed) {
                        const claim = await call('cgi_farm_seedhb', { act: 10, ...owners });
                        this.season = undefined;
                        await season();
                        if (claim.ecode === 0) {
                            if (!Array.isArray(claim.pkg))
                                throw new Error('节气种子领取回包缺少奖励清单');
                            for (const item of claim.pkg)
                                addSeed(n(item.id), n(item.num));
                        }
                    }
                    const stocked = term.seedList.map(s => s.id).find(id => n(seed(id)?.amount) > 0);
                    if (stocked || specific)
                        return stocked ?? 0;
                    if (rule.purchaseJieQi) {
                        const shop = await call('cgi_farm_seedhb', { ...owners, act: 11 });
                        const wallet = await call('cgi_farm_qzuan_query', { ...owners, version: ctx.readPlayerVersion() });
                        if (shop.ecode === 0 && !Array.isArray(shop.seedList))
                            throw new Error('节气商店回包缺少种子清单');
                        const list = shop.seedList ?? [];
                        const purchased = list.reduce((total, item) => total + item.buyTimes, 0);
                        if (shop.ecode === 0 && purchased < Number(rule.purchaseJieQiLimit)) {
                            for (const s of list) {
                                if (!(wallet.balance >= s.price))
                                    break;
                                cropConfig(s.id);
                                if (!(s.buyTimes < s.buyTimesLimit) || !s.itemId || !s.id)
                                    continue;
                                const buy = await call('cgi_farm_seedhb', { act: 12, id: s.itemId, num: 1, platform: 14, version: ctx.readPlayerVersion() });
                                if (buy.ecode === 0) {
                                    addSeed(s.id, 1);
                                    return s.id;
                                }
                            }
                        }
                    }
                    suggest(600);
                    return 0;
                }
                if (plan === 'xiaowu_ids') {
                    this.house ??= await call('act_ios_dingdan', { act: 'index', platform: 14 });
                    plan = 'xiaowu' + (this.house.lv || 6) + '_ids';
                    if (!Object.hasOwn(landSeedPools, plan))
                        throw new Error('未找到订单小屋种植方案 ' + plan);
                }
                const pool = landSeedPools[plan];
                if (!Array.isArray(pool)) {
                    if (plan && !specific)
                        throw new Error('未知种植方案 ' + plan);
                    return 0;
                }
                const need = new Map();
                if (!specific && ['ysj_ids', 'ysj_jgf_ids'].includes(plan) && rule.priorityMissingFruit) {
                    const order = await call('cgi_farm_order_index', { queryData: 1 });
                    for (const o of order.ecode != 0 ? [] : Array.isArray(order.info) ? [...order.info].reverse() : [order.info]) {
                        for (const c of o?.condition ?? [])
                            if (n(c.type) === 5)
                                need.set(n(c.itemid), n(c.num));
                    }
                }
                if (!fruit)
                    throw new Error('果实仓库未同步，无法按库存排序');
                const sorted = [...pool].sort((a, b) => {
                    const A = fruit?.get(a) ?? 0, B = fruit?.get(b) ?? 0;
                    if (!need.size)
                        return A - B;
                    const left = Math.max(0, n(need.get(a)) - A), right = Math.max(0, n(need.get(b)) - B);
                    return right - left || (left > 0 ? 0 : B - A);
                });
                return sorted.find(id => rule.autoBuySeeds || n(seed(id)?.amount) > 0) ?? 0;
            };
            const delay = rule.delayHarvest;
            const harvestWake = (extra) => typeof delay === 'string' ? delay + extra : Number(delay) + extra;
            for (const [i, l] of (stock.length ? lands : []).entries()) {
                if (rule.operateLand) {
                    for (const [act, count] of [['clearWeed', n(l.f)], ['spraying', n(l.g)]]) {
                        for (let j = 0; j < count; j++) {
                            const r = await call('cgi_farm_opt', { ...owners, ownerId: ctx.uid, mod: 'farmlandstatus', act, place: i });
                            if (r.code != 1)
                                break;
                            await ctx.wait(1);
                        }
                    }
                    if ((l.h || 0) === 0)
                        await call('cgi_farm_opt', { ...owners, ownerId: ctx.uid, mod: 'farmlandstatus', act: 'water', place: i });
                }
                if (l.b == 6) {
                    const key = String(i);
                    if (useGlove || (this.delayed.get(key) ?? 0) > ctx.now())
                        continue;
                    if (Number(delay) > 0) {
                        const until = ctx.now() + (typeof delay === 'number' ? delay : 0);
                        this.delayed.set(key, until);
                        const collect = async () => {
                            await harvest(i, n(l.a));
                            if (this.delayed.get(key) === until)
                                this.delayed.delete(key);
                        };
                        if (typeof delay !== 'number') {
                            // The next tick occurs inside this plot's one-second wait. The worker
                            // already holds the ordinary-land lock; queuing behind it would miss this round.
                            inFlight.push(ctx.wait(hostDelaySeconds(delay)).then(async () => {
                                if (this.generation === generation)
                                    await collect();
                            }).catch(error => {
                                callbackError = error instanceof Error ? error : new Error(String(error));
                            }));
                        }
                        else
                            ctx.defer(delay, collect);
                        await ctx.wait(1);
                        if (this.generation !== generation)
                            throw new AutomaticWorkSuspended();
                        suggest(harvestWake(10));
                    }
                    else {
                        await harvest(i, n(l.a));
                    }
                }
                else if (l.b == 7) {
                    await plant('scarify', i);
                    suggest(2);
                }
                else if (l.a === 0) {
                    if (!fruitRead) {
                        fruitRead = true;
                        const inventory = await call('cgi_farm_getusercrop', { f: '1' });
                        if (Array.isArray(inventory.crop))
                            fruit = new Map(inventory.crop.map(c => [n(c.cId), n(c.amount)]));
                    }
                    let id = 0;
                    for (const part of (rule.planting_rules ? rule.planting_rules.split('|') : [])) {
                        const [range, value] = part.split('=');
                        const [start, end] = range.split('-').map(Number);
                        if (!(i + 1 >= start && i + 1 <= (end || start)))
                            continue;
                        id = value.startsWith('#') ? await resolve(plans[parseInt(value.slice(1))], true) : value;
                        if (!rule.autoBuySeeds && n(seed(id)?.amount) <= 0)
                            id = 0;
                        break;
                    }
                    if (!id)
                        id = await resolve(String(rule.priorityPlanting ?? ''), false);
                    if (!id)
                        continue;
                    const existing = seed(id);
                    let canPlant = Number(existing?.amount) > 0;
                    if (!canPlant && rule.autoBuySeeds) {
                        cropConfig(Number(id));
                        const bought = await call('cgi_farm_buyseed', { act: 'buySeed', cId: Number(id), number: 1 }, 'ncf');
                        if (bought.ecode == 0) {
                            if (existing)
                                existing.amount = Number(existing.amount) + 1;
                            else
                                stock.push({ cId: Number(id), amount: 1 });
                            canPlant = true;
                        }
                        else {
                            suggest(2);
                        }
                    }
                    if (canPlant) {
                        cropConfig(Number(id));
                        // Keep the numeric CGI argument when its form encoding is identical to the saved ID.
                        const cId = String(Number(id)) === id ? Number(id) : id;
                        if ((await plant('planting', i, { cId })).code == 1) {
                            const planted = seed(id);
                            if (planted)
                                planted.amount = Number(planted.amount) - 1;
                        }
                        suggest(2);
                    }
                }
                else {
                    const current = () => cachedSeason().seedList.some(s => s.id == l.a);
                    if (rule.eradicate && this.previousUntil > ctx.now() && this.previous.includes(l.a) && !current()) {
                        await plant('scarify', i);
                        suggest(2);
                        continue;
                    }
                    const first = rule.instantCooked && current() && day(n(cachedSeason()?.beginTime)) === day(ctx.now()) && (this.timers.get('first' + i) ?? 0) <= ctx.now();
                    const second = !first && rule.instantCookedTwo && l.j == 1;
                    if (first || (second && weekMatches(rule.instantCookedTwoDate, ctx.now()))) {
                        await instant(l, i, false);
                        if (first) {
                            this.timers.set('first' + i, (day(ctx.now()) + 1) * 86400 - 28800);
                            suggest(5);
                        }
                        continue;
                    }
                    const g = growth(l, growingCrop(n(l.a), true), ctx.now());
                    const stage = Math.max(0, g.index);
                    const interval = rule.fertilizeMode === 'time';
                    const tool = interval ? rule.fertilizeToolId : rule['toolId_' + l.j + '_' + stage] || rule.toolId;
                    const key = interval ? 'time/' + i : [i, l.a, l.j, stage].join('/');
                    let remaining = g.remaining;
                    if (g.index === g.stages.length - 1)
                        suggest(2);
                    const cached = (this.timers.get(key) ?? 0) > ctx.now();
                    if (!interval && cached && g.index >= 0 && g.index !== g.stages.length - 1) {
                        if (remaining >= 0) {
                            this.timers.set(key, ctx.now() + remaining);
                            suggest(remaining);
                            continue;
                        }
                        this.timers.delete(key);
                    }
                    const due = !interval || !cached;
                    if (tool && (typeof tool === 'number' || typeof tool === 'string') && due) {
                        const item = stock.find(s => s.tId == tool);
                        if (item && n(item.amount) > 0) {
                            const ret = await plant('fertilize', i, { tId: tool });
                            if (ret.ecode === 0)
                                item.amount = n(item.amount) - 1;
                            if (ret.code == 1) {
                                const reduction = durations[Number(tool)];
                                if (!reduction)
                                    throw new Error('缺少化肥 ' + tool + ' 的减时配置');
                                remaining -= reduction;
                            }
                            const ttl = interval ? Number(rule.fertilizeInterval || 30) * 60 : remaining;
                            this.timers.set(key, ctx.now() + ttl);
                        }
                    }
                    suggest(remaining);
                }
            }
            if (useGlove) {
                if (!cachedSeason())
                    await season();
                const seeds = cachedSeason()?.seedList;
                const seasonal = rule.gloveHarvestJie && seeds ? lands.filter(l => seeds.some(s => s.id == l.a)) : [];
                if ((seasonal.length ? seasonal : lands).every(l => l.b === 6) && lands.some(l => l.b === 6)) {
                    const places = lands.map((_, i) => i).join(',');
                    const collect = async () => {
                        if ((this.timers.get('prop' + glove) ?? 0) <= ctx.now()) {
                            const ret = await call('cgi_farm_virtualtool_exchange', { ...owners, id: glove });
                            if (ret.ecode == 0)
                                this.timers.set('prop' + glove, ctx.now() + n(ret.stamp) - 10);
                        }
                        await plant('harvest', places);
                        this.sleepCandidates.push(2, 0);
                    };
                    const seconds = hostDelaySeconds(delay);
                    if (Number.isFinite(seconds))
                        ctx.defer(seconds, collect);
                    suggest(harvestWake(4));
                }
            }
            candidates.sort((a, b) => Number(a) - Number(b));
            let selected = candidates[0];
            if (Number(selected) > 540 && Array.isArray(rule.upgradeTheLand)) {
                let balance = Number(home.user?.money);
                for (const endpoint of rule.upgradeTheLand) {
                    if (endpoint === 'cgi_farm_reclaimpay') {
                        const quote = await call(endpoint, { ...owners, mod: 'user', act: 'reclaimPay' }, 'ncf', 2);
                        if (quote.ecode == 0 && quote.placeid && quote.money !== undefined && quote.money <= balance) {
                            const ret = await call(endpoint, { ...owners, mod: 'user', act: 'reclaim' }, 'ncf', 2);
                            if (ret.ecode == 0 && ret.placeid != quote.placeid) {
                                balance -= quote.money;
                                selected = 5;
                            }
                        }
                    }
                    else if (typeof endpoint === 'string' && Object.hasOwn(upgrades, endpoint)) {
                        const quote = await call(endpoint, owners, 'ncf', 2);
                        if (quote.ecode == 0 && quote.place !== undefined) {
                            const ret = await call(endpoint, { ...owners, land: upgrades[endpoint], place: quote.place, confirm: 1 }, 'ncf', 2);
                            if (ret.ecode == 0 && ret.place != quote.place)
                                selected = 5;
                        }
                    }
                }
            }
            wake = hostDelaySeconds(selected);
            await Promise.all(inFlight);
            if (callbackError)
                throw callbackError;
            return result(notes.join(' · ') || '已巡检 ' + lands.length + ' 块土地');
        }
        catch (error) {
            await Promise.all(inFlight);
            if (error instanceof AutomaticWorkSuspended)
                throw error;
            failed = true;
            wake = 300;
            return result(error instanceof Error ? error.message : String(error));
        }
    }
}
