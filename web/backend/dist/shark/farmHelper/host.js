import { AutomaticWorkSuspended } from '../../qq/cgi.js';
import { experienceDay } from '../../workers/experience.js';
import { FIXED_SEED_GROUPS, FERTILIZER_SECONDS } from '../../workers/modules/farmHelperVipLand.js';
import { timeYardBlocked } from '../../workers/modules/timeYard.js';
import { runOrdinary } from './ordinary.js';
import { runSeasonal, seasonalPanelRows } from './seasonal.js';
import tables from './seasonalTables.json' with { type: 'json' };
export const EMPTY_HELPER_CACHE = {
    dailySeed: { until: 0, value: '' },
    farm_cache: { until: 0, value: '' },
    harvest_delay_plan: { until: 0, value: '' },
    jieqi_cache: { until: 0, value: '' },
};
export class FarmHelperWork {
    running = new Set();
    wake = { ordinary: 0, seasonal: 0, steal: 0 };
    jieqiModel = {};
    readSeasonalPanel;
    ordinaryState = {};
    get farmPanel() {
        return this.ordinaryState.ncinfo;
    }
    claimingDailySeed = false;
    get seasonalPanel() {
        return this.readSeasonalPanel?.() ?? null;
    }
    due(lane, now) {
        return !this.running.has(lane) && now >= this.wake[lane];
    }
    async step(lane, rule, ctx, manual = false) {
        const enabled = lane === 'ordinary' ? rule.farm_enable : rule.jieqi_enable && (lane !== 'steal' || rule.steal_seed);
        const idle = { ok: true, actions: 0, summary: '', authExpired: false };
        if (!enabled || this.running.has(lane) || (!manual && !this.due(lane, ctx.now())))
            return idle;
        this.running.add(lane);
        let actions = 0, last = '', failure = '', authExpired = false;
        const startDay = experienceDay(ctx.now());
        const active = () => {
            if (!ctx.active())
                throw new AutomaticWorkSuspended();
            if (experienceDay(ctx.now()) !== startDay)
                throw new Error('跨日后重新读取农场');
        };
        const delay = ctx.delay ?? ((sec) => new Promise((resolve) => setTimeout(resolve, sec * 1000)));
        const date = (t = ctx.now()) => new Date((t + 8 * 3600) * 1000);
        const time = {
            getTime: ctx.now,
            getDayOfWeek: () => date().getUTCDay(),
            getHours: () => date().getUTCHours(),
            getMinutes: () => date().getUTCMinutes(),
            getSeconds: () => date().getUTCSeconds(),
            getDateString: experienceDay,
            getTimeString: (t) => date(t).toISOString().slice(11, 19),
        };
        const cache = {
            get: (k) => {
                const item = ctx.readCache()[k];
                return item && ctx.now() < item.until ? item.value : undefined;
            },
            set: (k, value, mode, ttl) => {
                active();
                const until = mode === 'tomorrow' ? (Math.floor((ctx.now() + 28800) / 86400) + 1) * 86400 - 28800 : ctx.now() + ttl;
                ctx.saveCache({ ...ctx.readCache(), [k]: { value, until } });
            },
        };
        const logger = {
            log: (s) => {
                last = s;
                ctx.log(s);
            },
            warn: (s) => ctx.log(s),
            error: (s) => {
                failure = s;
                ctx.log(s);
            },
        };
        const cropData = {}, cropsParames = {}, shop_seed = [[], []];
        for (const c of ctx.crops) {
            cropData[c.id] = {
                id: c.id,
                name: c.name,
                lv: c.level,
                cropGrow: c.growthStageSeconds?.join(','),
                nextText: c.stageTexts?.join(','),
                isRed: c.seedLand,
                harvestNum: c.harvestNum,
            };
            cropsParames[c.id] = { price: c.seedPrice, coupon_price: c.seedCouponPrice };
            if (c.seedPrice > 0)
                shop_seed[0].push(c.id);
            if ((c.seedCouponPrice ?? 0) > 0)
                shop_seed[1].push(c.id);
        }
        let lastReclaimed;
        const actpost = async (sec, _name, url, data) => {
            const m = /^\{!(nc|ncf)\}(\w+)$/.exec(url);
            if (!m)
                throw new Error('农场请求路径无效');
            const params = Object.fromEntries(Object.entries(data).map(([k, v]) => [k, Array.isArray(v) ? v.join(',') : v]));
            for (let i = 0; i < 4; i++) {
                active();
                const reply = await ctx.cgi.callShark(m[1], m[2], params);
                actions++;
                if (timeYardBlocked(reply)) {
                    authExpired = !!reply.authExpired;
                    throw new Error(reply.message);
                }
                active();
                const value = reply.data;
                if (!value || typeof value !== 'object') {
                    // Only retry transport failures on queries. A write with a lost response may have committed.
                    const readOnly = /getuser|_index$|_query$|get_virtualtools|getFriendList|getstatus_filter/.test(m[2]) ||
                        (m[2] === 'cgi_farm_seedhb' && [1, 4, 6, 9, 17].includes(Number(data.act)));
                    if (readOnly &&
                        reply.httpStatus !== undefined &&
                        (reply.httpStatus === 0 || (reply.httpStatus >= 500 && reply.httpStatus <= 509))) {
                        await delay(sec + i * 5);
                        continue;
                    }
                    throw new Error(reply.message || '回包不明，等待回读');
                }
                const reason = String(value.direction ?? '').replace(/<[^>]*>/g, '');
                if (/频繁|繁忙|异常|超时/.test(reason) || /^(50\d|0)$/.test(String(value.__status__))) {
                    await delay(sec + i * 5);
                    continue;
                }
                if (m[2] === 'cgi_farm_reclaimpay' && Number(value.ecode) === 0) {
                    const place = Number(value.placeid);
                    if (!Number.isSafeInteger(place) || place === lastReclaimed)
                        throw new Error('开垦报价尚未更新');
                    lastReclaimed = place;
                }
                if (i === 0)
                    await delay(sec);
                return value;
            }
            return {};
        };
        try {
            const host = {
                player: {
                    rule,
                    uid: ctx.uid,
                    uin: ctx.qq,
                    platform: 14,
                    version: 1,
                    farm_vip_level: ctx.vipLevel(),
                    farm_vip_expired: ctx.vipUntil(),
                },
                time,
                cache,
                logger,
                actpost,
                actpostQuiet: actpost,
                cropData,
                ensureCropData: () => { },
                jieqiModel: this.jieqiModel,
                delay,
                ...tables,
                claimDailySeed: async (claim) => {
                    if (this.claimingDailySeed || cache.get('dailySeed') === startDay)
                        return;
                    this.claimingDailySeed = true;
                    try {
                        if ((await claim()).isok)
                            cache.set('dailySeed', startDay, 'tomorrow', 0);
                    }
                    finally {
                        this.claimingDailySeed = false;
                    }
                },
            };
            let seconds = 1800;
            if (lane === 'ordinary') {
                this.ordinaryState = { ncinfo: this.farmPanel };
                const wait = await runOrdinary({
                    ...host,
                    dailyOnly: !!ctx.dailyOnly,
                    cropsParames,
                    shop_seed,
                    seed_flag: { ...FIXED_SEED_GROUPS },
                    shiguang_seed_id: ctx.timeCropIds ?? FIXED_SEED_GROUPS['#1'],
                    state: this.ordinaryState,
                    PREHARVEST_FERTILIZER_SECONDS: FERTILIZER_SECONDS,
                    nutrients: async () => {
                        const result = await ctx.nutrients();
                        actions += result.actions;
                        if (result.stopped) {
                            authExpired = !!result.stopped.authExpired;
                            throw new Error(result.stopped.message);
                        }
                    },
                    train: async (land, home) => {
                        const result = await ctx.train(land, home);
                        if (!result)
                            return false;
                        actions += result.actions;
                        if (!result.ok) {
                            authExpired = !!result.authExpired;
                            throw new Error(result.summary);
                        }
                        return result.actions > 0;
                    },
                });
                if (wait === undefined)
                    throw new Error('农场规则格式无效');
                seconds = wait;
            }
            else {
                if (lane === 'seasonal') {
                    const now = ctx.now;
                    this.readSeasonalPanel = () => seasonalPanelRows(this.jieqiModel, cropData, now, tables.skill_map);
                }
                const result = await runSeasonal(host, lane);
                if (lane === 'seasonal') {
                    if (typeof result !== 'number')
                        throw new Error('节气规则格式无效');
                    seconds = result;
                }
            }
            this.wake[lane] = ctx.now() + Math.max(1, seconds);
            return { ok: !failure, actions, summary: failure || last || '工作轮完成', authExpired };
        }
        catch (error) {
            this.wake[lane] = ctx.now() + (lane === 'steal' ? 2700 : 900);
            if (error instanceof AutomaticWorkSuspended)
                throw error;
            return { ok: false, actions, summary: error instanceof Error ? error.message : String(error), authExpired };
        }
        finally {
            this.running.delete(lane);
        }
    }
}
