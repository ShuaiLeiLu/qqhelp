import { AsyncLocalStorage } from 'node:async_hooks';
import { common } from './common.js';
import { aquaculture } from './aquaculture.js';
import { hallFeeding } from './hallFeeding.js';
import { perchingTree } from './perchingTree.js';
import { elfShow } from './elfShow.js';
import { stealAnimal } from './stealAnimal.js';
import { panel } from './panel.js';
import { sharkPluginById } from '../catalog.js';
import { sharkHostRestartAt } from '../hostRestart.js';
import { pastureConfig } from './config.js';
const pasturePlugin = sharkPluginById('牧•功能[番茄]@0.0.1');
const pastureDefaults = pasturePlugin.defaultRule;
const modules = ['aqua', 'hall', 'bird', 'show', 'steal'];
const gameDay = seconds => Math.floor((seconds + 8 * 3600) / 86400);
const enabled = value => value === true || value === 1 || value === 'true';
export function hasEnabledPastureModule(rule) {
    return modules.some(key => enabled(rule['enable_' + key]));
}
// onInit takes the last emitted snapshot. The worker's storage callbacks are bound to
// the account and pasture UID. Keep its existing [key, {until, value}] disk format.
function pastureCache({ timestamp, readCache = () => [], writeCache, log }) {
    const entries = new Map(readCache());
    let saveAfter, timer, active;
    function stopTimer() {
        clearInterval(timer);
        timer = undefined;
    }
    function tick() {
        if (!active()) {
            stopTimer();
            return;
        }
        if (timestamp() <= saveAfter)
            return;
        try {
            writeCache([...entries]);
            saveAfter = undefined;
            stopTimer();
        }
        catch (error) {
            // Keep the dirty snapshot for the next active call, including after storage reopens.
            stopTimer();
            log('牧场缓存快照保存失败：' + error.message);
        }
    }
    function schedule() {
        if (writeCache && saveAfter !== undefined && !timer) {
            timer = setInterval(tick, 1000);
            timer.unref?.();
        }
    }
    return {
        resume(check) { active = check; schedule(); },
        stopTimer,
        get(key) {
            const entry = entries.get(key);
            return entry?.until > timestamp() ? entry.value : undefined;
        },
        set(key, value, period, offset = 0) {
            const now = timestamp();
            let until = now;
            if (period === 'forever') {
                const beijing = new Date((now + 28800) * 1000);
                beijing.setUTCFullYear(beijing.getUTCFullYear() + 10);
                until = Math.floor(beijing.getTime() / 1000) - 28800;
            }
            else if (period === 'tomorrow') {
                until = (gameDay(now) + 1) * 86400 - 28800;
            }
            entries.set(key, { until: until + offset, value });
            saveAfter ??= now + 10;
            schedule();
        },
    };
}
/** Host reload uses wall milliseconds. Cache expiry and snapshot ticks use pasture seconds. */
export function createPasture(host) {
    const { wallNow = Date.now } = host;
    let instance, restartAt, store;
    let pending = 0;
    function track(run) {
        pending++;
        return run().finally(() => { pending--; });
    }
    function prepare() {
        const now = wallNow();
        if (instance && now < restartAt)
            return true;
        if (pending)
            return false;
        const loaded = pastureCache(host);
        store?.stopTimer();
        store = loaded;
        instance = loadPasture(host, store, track);
        restartAt = sharkHostRestartAt(host.uin || host.uid, pasturePlugin.dir, 'newday', now);
        return true;
    }
    async function execute(rule, active, action = '', args = {}, manual = false, onExpired = (_message) => { }) {
        if (!active())
            return { ok: false, ran: false, actions: 0, authExpired: false, summary: '牧场任务已停止' };
        if (!prepare() && action !== 'getPastureData') {
            return { ok: !manual && !action, ran: false, actions: 0, authExpired: false, summary: '等待牧场在途任务结束后重载' };
        }
        store.resume(active);
        return track(() => instance(rule, active, action, args, manual, onExpired));
    }
    return Object.assign(execute, { prepare });
}
function loadPasture({ uid, uin, call, timestamp, log, readPlayerVersion, utils = pastureConfig, delay = seconds => new Promise(resolve => setTimeout(resolve, seconds * 1000)) }, store, track) {
    const current = new AsyncLocalStorage();
    let authorizationLost = false;
    const cache = {
        get: store.get,
        set(key, value, period, seconds) {
            if (!current.getStore().active())
                throw Error('牧场任务已停止');
            store.set(key, value, period, seconds);
        },
    };
    const player = { uid, uin, version: readPlayerVersion?.() ?? 1, pasture_vip_level: 0, pasture_vip_expired: 0,
        get rule() { return current.getStore().rule; } };
    async function request({ url, data }) {
        const round = current.getStore();
        if (authorizationLost)
            throw Error('账号授权已过期');
        if (round.stop || !round.active())
            throw Error(round.stop || '牧场任务已停止');
        const [, channel, endpoint] = /^\{!(mc|nc)\}([\w?=&-]+)$/.exec(url) || [];
        if (!endpoint)
            throw Error('无法识别牧场接口');
        round.actions++;
        const reply = await call(channel, endpoint, data);
        const body = reply.data;
        if (reply.authExpired || reply.banUntil || reply.freqCooldownUntil || body?.pay_url || body?.payUrl
            || Number(body?.need_pay) > 0 || /需要支付|确认支付|请先充值/.test(String(body?.direction || body?.errorContent || ''))) {
            round.stop = reply.authExpired || reply.banUntil || reply.freqCooldownUntil ? reply.message : '需要支付确认，已停止';
            round.authExpired ||= Boolean(reply.authExpired);
            authorizationLost ||= round.authExpired;
            throw Error(round.stop);
        }
        if (authorizationLost || round.stop || !round.active())
            throw Error(round.stop || '牧场任务已停止');
        if (reply.httpStatus >= 500 && reply.httpStatus <= 509)
            return { __status__: reply.httpStatus };
        if (reply.httpStatus >= 400)
            throw Error(reply.message || '牧场请求失败');
        if (!body || typeof body !== 'object')
            throw Error(reply.message || '服务器未返回牧场数据');
        if (endpoint === 'cgi_enter' && body.user && !data?.uId) {
            if (body.vip !== undefined)
                player.pasture_vip_level = Number(body.vip) || 0;
            if (body.last_t !== undefined)
                player.pasture_vip_expired = Number(body.last_t) || 0;
            else if (Number(body.vip_s) === 0)
                player.pasture_vip_expired = 0;
        }
        return body;
    }
    const bizUtils = {
        rawRequest: request,
        async actpost(seconds, _name, url, data) {
            for (let i = 0; i <= 4; i++) {
                const body = await request({ url, data });
                if (!/频繁|繁忙|异常/.test(body.direction || '') && !/^50\d$/.test(String(body.__status__))) {
                    if (i === 0 && seconds)
                        await delay(seconds);
                    return body;
                }
                await delay(2 + i * 5);
            }
            return {};
        },
    };
    const logger = { log, warn: log, error(message) { current.getStore().error = message; log(message); } };
    const helpers = common({ timestamp, utils, logger });
    const pasture = Object.fromEntries(modules.map(key => [key, helpers.newModuleState()]));
    const pluginStatus = { pasture, overview: { ok: false, syncTime: 0 } };
    const host = { player, timestamp, delay, cache, utils, bizUtils, pluginStatus, logger, ...helpers };
    const aqua = aquaculture(host), bird = perchingTree(host), show = elfShow(host);
    const runners = { aqua: aqua.runAquacultureAuto, hall: hallFeeding(host).runHallFeedingAuto,
        bird: bird.runPerchingTreeAuto, show: show.runElfShowAuto, steal: stealAnimal(host).runStealAnimalAuto };
    const views = panel({ ...host, ...aqua, ...bird, ...show });
    async function runModule(key, manual) {
        const state = pasture[key], rule = player.rule;
        if (!Object.hasOwn(runners, key))
            throw Error('未知模块');
        if (!rule['enable_' + key] || state.running) {
            if (manual)
                throw Error(state.running ? '该模块正在执行中' : '子项开关已关闭');
            return false;
        }
        if (manual) {
            state.lastTime = 0;
            state.nextTime = 0;
        }
        const before = state.lastTime;
        await runners[key]();
        return manual || before !== state.lastTime;
    }
    async function invoke(action, args) {
        switch (action) {
            case 'getPastureData': return pasture;
            case 'getOverview': return views.getOverview({ refresh: Boolean(args.refresh) });
            case 'getIllustrated': return views.getIllustrated();
            case 'getOwnedBirdList': return bird.getOwnedBirds().catch(() => []);
            case 'getAScientificAnimal': {
                const list = await aqua.getScientificAnimals().catch(() => []);
                const rows = [];
                for (const item of list) {
                    const info = await utils.getXmlConfigElement('config_mc_animal_info', 'main', 'animals', { id: String(item.cId) });
                    rows.push({ ...item, id: item.cId, name: item.cName || info?.attributes?.name || `动物${item.cId}`,
                        house: info?.attributes?.house });
                }
                return rows;
            }
            case 'getPlayerRule': return player.rule;
            case 'findAnimal': return utils.getXmlConfigElement('config_mc_animal_info', 'main', 'animals', { name: String(args.name) });
            case 'runPastureModule': {
                const key = args.module;
                if (!Object.hasOwn(runners, key))
                    throw Error('未知模块');
                const state = pasture[key];
                if (state.running)
                    throw Error('该模块正在执行中');
                state.lastTime = 0;
                state.nextTime = 0;
                return startTask(runners[key], error => {
                    state.ok = false;
                    state.direction = String(error?.message || error);
                    helpers.slog(state, '手动执行异常：' + state.direction, true);
                });
            }
            case 'instantMature': {
                const state = pasture.aqua;
                const serial = args.serial == null ? undefined : Number(args.serial);
                if (serial !== undefined && !(Number.isSafeInteger(serial) && serial > 0))
                    throw Error('动物序号无效');
                return startTask(async () => {
                    const result = await aqua.instantMatureRun(serial, {});
                    helpers.slog(state, '秒熟任务：' + (result?.message || '无结果'));
                }, error => helpers.slog(state, '秒熟异常[' + error.message + ']', true));
            }
            case 'exchangeIllustrated': {
                if (!args.compoundId || !args.number)
                    return { ok: false, msg: '参数缺失' };
                if (!['c', 'b', 'a', 's'].includes(String(args.compoundId).split('-')[3])) {
                    return { ok: false, msg: '图鉴等级解析失败' };
                }
                const match = /^([12])-(\d+)-(\d+)-([cbas])-(\d+)$/.exec(args.compoundId);
                if (!match || !Number.isInteger(args.number) || args.number < 1 || args.number > 10)
                    return { ok: false, msg: '图鉴或数量无效' };
                const [, type, chapter, section, rank, id] = match;
                const state = pasture.aqua;
                return startTask(async () => {
                    for (let i = 0; i < args.number; i++) {
                        if (!await aqua.exchangeBookAnimal(chapter, section, id, type, { c: 4, b: 3, a: 2, s: 1 }[rank], state)) {
                            helpers.slog(state, '图鉴兑换中断（第' + (i + 1) + '/' + args.number + '只失败）', true);
                            break;
                        }
                    }
                    helpers.slog(state, '图鉴兑换任务结束');
                }, error => helpers.slog(state, '图鉴兑换异常[' + error.message + ']', true));
            }
            default: throw Error('未知牧场操作');
        }
    }
    function startTask(run, onError) {
        const round = current.getStore();
        round.started = true;
        void track(() => run().catch(onError).finally(() => {
            if (round.authExpired && round.active())
                round.onExpired(round.stop);
        }));
        return { ok: true, started: true };
    }
    return async function execute(inputRule, active, action = '', args = {}, manual = false, onExpired = (_message) => { }) {
        const rule = { ...pastureDefaults, ...inputRule };
        // Old settings can contain strings from HTML controls. Only an explicit enabled value opts in.
        for (const [key, value] of Object.entries(pastureDefaults)) {
            if (typeof value === 'boolean')
                rule[key] = enabled(rule[key]);
        }
        if (![1, 2].includes(Number(rule.hf_food_buy)))
            rule.hf_food_buy = 0;
        const round = { rule, active, onExpired, actions: 0, error: '', stop: '', authExpired: false };
        return current.run(round, async () => {
            let data, ran = false;
            const summaries = [];
            try {
                if (!active())
                    throw Error('牧场任务已停止');
                if (action) {
                    data = await invoke(action, args);
                    if (action === 'exchangeIllustrated' && data?.ok === false) {
                        return { ok: false, ran: false, actions: 0, authExpired: false, summary: data.msg, data };
                    }
                    ran = true;
                    if (round.started)
                        return { ok: true, ran, actions: 0, authExpired: false, summary: '已开始执行', data };
                }
                else {
                    await Promise.all(Object.keys(runners).map(async (key) => {
                        if (manual && !rule['enable_' + key])
                            return;
                        if (await runModule(key, manual)) {
                            ran = true;
                            summaries.push(pasture[key].summary);
                        }
                    }).map(p => p.catch(e => { round.error = e.message; })));
                }
            }
            catch (error) {
                round.error = error.message;
            }
            const summary = round.stop || round.error || (!active() ? '牧场任务已停止' : '')
                || (typeof data === 'string' ? data : summaries.join('；')) || (ran ? '完成' : '无到期模块');
            return { ok: !round.stop && !round.error && active(), ran, actions: round.actions, authExpired: round.authExpired, summary, data };
        });
    };
}
