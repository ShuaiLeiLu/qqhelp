import { timeYardBlocked } from '../workers/modules/timeYard.js';
const rows = (v) => (Array.isArray(v) ? v.filter((r) => r && typeof r === 'object') : []);
const ids = (v) => (Array.isArray(v) ? v.map(Number) : []);
const n = (v) => Number(v) || 0;
function chooseGardenAction(rule, plots, home, tools, now, canShow, allowWarehouseSale) {
    const lands = rows(home.land), warehouse = rows(home.replist), slots = rows(home.garden);
    const free = plots
        .filter((p) => !n(p.cropId) && n(p.lanid) > 0)
        .map((p) => ({ id: n(p.lanid), vine: lands.find((l) => n(l.index) === n(p.lanid)) }));
    const selected = free.filter((p) => ids(rule.garden_lands).includes(p.id));
    const old = ids(rule.garden_old_lands);
    const unshown = warehouse.filter((r) => !n(r.show));
    const eligible = unshown.filter((r) => n(r.ml) < n(rule.garden_sale_max_ml)).sort((a, b) => n(b.ml) - n(a.ml));
    const reserve = Math.max(0, n(rule.garden_save_amount));
    const warehouseCoins = eligible.slice(reserve).reduce((sum, r) => sum + n(r.price), 0);
    const live = free.filter((p) => p.vine && n(p.vine.id));
    const landCoins = live.reduce((sum, { id, vine }) => (old.includes(id) ? sum : sum + (n(vine.ml) - (n(vine.rs) ? 8 : 10)) * 60), 0);
    const coins = n(home.vcoin), effective = coins + warehouseCoins + landCoins;
    function sale() {
        const best = eligible[0];
        // In 0.7.5 garden_auto_sale only controls the visibility of the two warehouse settings.
        if (allowWarehouseSale && best?.no && n(best.ml) > 0 && unshown.length > reserve)
            return { data: { act: 'sale', id: String(best.no) }, label: '出售花藤' };
    }
    if (rule.garden_auto_show && canShow) {
        const findVine = (id) => warehouse.find(vine => vine.no === id);
        let slot;
        for (const candidate of slots) {
            if (!slot?.index || !candidate.id) {
                slot = candidate;
            }
            else if (slot.id) {
                const current = findVine(slot.id);
                const other = findVine(candidate.id);
                if (current && other && other.ml < current.ml)
                    slot = candidate;
            }
        }
        if (slot?.index) {
            const remove = Boolean(slot.id);
            const current = remove ? findVine(slot.id) : undefined;
            const minimum = (current ? current.ml : 0);
            let best;
            for (const vine of warehouse) {
                if (vine.show || vine.ml <= minimum)
                    continue;
                if (!best?.no || vine.ml > best.ml)
                    best = vine;
            }
            if (best?.no)
                return {
                    data: { act: 'show', id: String(remove ? slot.id : best.no), gid: String(slot.index) },
                    label: '调整展示',
                    display: { slot, vine: remove ? current : best, remove, nextId: remove ? 0 : best.no },
                };
        }
    }
    for (const { id, vine } of free) {
        if (vine && n(vine.harvest_t) > 0 && n(vine.harvest_t) < now)
            return { data: { act: 'harvest', index: String(id) }, label: '收获迷人藤' };
    }
    if (!rule.garden_auto_calculate || live.length < Math.floor(effective / 2700) + 1) {
        const empty = selected.find((p) => !n(p.vine?.id));
        if (empty) {
            if (n(rows(home.seedlist).find((r) => n(r.id) === 1)?.num) > 0)
                return { data: { act: 'plant', index: String(empty.id), cid: '1' }, label: '种植迷人藤' };
            if (coins >= 500)
                return { data: { act: 'buy', cid: '1', num: '1' }, label: '用 V 币买迷人藤种子' };
            const sell = sale();
            if (sell)
                return sell;
        }
    }
    for (const { id, vine } of selected) {
        if (!vine || !n(vine.id))
            continue;
        function use(tid, price, need = 1) {
            const stock = n(rows(home.toollist).find((r) => n(r.id) === tid)?.num);
            if (stock < need) {
                if (coins < price * (need - stock)) {
                    const sell = sale();
                    if (sell)
                        return sell;
                }
                const buy = Math.min(need - stock, Math.floor(coins / price));
                if (buy > 0)
                    return { data: { act: 'buytool', tid: String(tid), num: String(buy) }, label: '用 V 币购买药水', unitPrice: price };
            }
            if (stock > 0)
                return { data: { act: 'rs', index: String(id), tid: String(tid) }, label: '使用药水' };
        }
        if (rule.garden_use_land_tool && !n(vine.rs)) {
            const pool = tools.filter((t) => t.type === 121), target = n(rule.garden_land_tool_id);
            const tool = target === -1
                ? pool[Math.floor(Math.random() * pool.length)]
                : target === -2
                    ? pool[id % pool.length]
                    : tools.find((t) => t.itemid === target);
            if (!tool)
                continue;
            const action = use(tool.itemid, tool.price);
            if (action)
                return action;
        }
        if (n(vine.ml) >= 10000)
            continue;
        const start = n(vine.plant_t) + 3600, count = n(vine.sum_tool), max = n(rule.garden_max_count);
        if (rule.garden_use_speed_tool && now < start) {
            const action = use(15, 100);
            if (action)
                return action;
        }
        const excess = n(vine.cd) - n(vine.harvest_t);
        if (rule.garden_use_cd_tool && count === 60 && (!max || max > 60) && excess > 0 && excess < 10800) {
            const action = use(17, 300);
            if (action)
                return action;
        }
        if (rule.garden_use_leaf_tool && now > start && n(vine.cd) < now) {
            if (!old.includes(id) && max && count >= max)
                continue;
            const pool = tools.filter((t) => (t.type === 124 || t.type === 126) && t.price === 200);
            const target = n(rule.garden_leaf_tool_id);
            const tool = target === -2 ? pool[id % pool.length] : tools.find((t) => t.itemid === target);
            if (!tool)
                continue;
            const action = use(tool.itemid, tool.price, 10 - (count % 10));
            if (action)
                return action;
        }
        if (old.includes(id) &&
            n(vine.ml) < n(rule.garden_use_time_tool_until_ml) &&
            n(vine.harvest_t) - now < n(rule.garden_left_day_use_time_tool) * 86400) {
            const action = use(14, 1000);
            if (action)
                return action;
        }
    }
    const lv = n(home.lv);
    if (rule.garden_auto_upgrade && lv < n(rule.garden_upgrade_level_max)) {
        const price = lv >= 50 ? 2 * Math.ceil(10 * lv ** 2 + 68000) : Math.ceil(0.7 * lv ** 3 + 500) * (lv >= 15 ? 2 : 1);
        if (effective >= price + n(rule.garden_save_vcoin_amount) && coins + warehouseCoins >= price)
            return coins < price ? sale() : { data: { act: 'lvup' }, label: '升级花园' };
    }
}
function applyGardenReply(home, data, action) {
    const fields = action.data;
    switch (fields.act) {
        case 'sale': {
            const stock = rows(home.replist);
            const sold = stock.find(r => n(r.no) === n(fields.id));
            if (!sold)
                return false;
            home.replist = stock.filter(r => r !== sold);
            home.vcoin = n(home.vcoin) + n(sold.price);
            return true;
        }
        case 'show': {
            const display = action.display;
            if (!display)
                return false;
            if (display.vine)
                display.vine.show = display.remove ? 0 : 1;
            display.slot.id = display.nextId;
            return true;
        }
        case 'buy':
        case 'buytool':
        case 'plant':
        case 'rs': {
            const seed = fields.act === 'buy' || fields.act === 'plant';
            const buying = fields.act === 'buy' || fields.act === 'buytool';
            const inventory = home[seed ? 'seedlist' : 'toollist'];
            const id = n(seed ? fields.cid : fields.tid);
            let item = inventory.find(r => n(r.id) === id);
            if (buying) {
                const price = seed ? 500 : action.unitPrice;
                if (price === undefined)
                    return false;
                if (!item) {
                    item = { id, num: 0 };
                    inventory.push(item);
                }
                item.num = n(item.num) + n(fields.num);
                home.vcoin = n(home.vcoin) - price * n(fields.num);
            }
            else {
                if (!Array.isArray(data.land) || !item)
                    return false;
                item.num = n(item.num) - 1;
                home.land = structuredClone(data.land);
            }
            return true;
        }
        default: return false;
    }
}
export class HelperGarden {
    busy = false;
    wake = 0;
    canShow = true;
    previous = '';
    next;
    loaded;
    get panelSnapshot() { return this.loaded; }
    idleCycles = 0;
    get nextWakeSeconds() { return this.wake; }
    due(now) {
        return !this.busy && now >= this.wake;
    }
    async step(rule, ctx, manual = false) {
        const result = (ok, summary, actions = 0, authExpired = false) => ({
            ok,
            summary,
            actions,
            authExpired,
        });
        if (!rule.garden_enable || this.busy || (!manual && ctx.now() < this.wake))
            return result(true, '');
        this.busy = true;
        this.wake = ctx.now() + 40;
        try {
            let plots = manual ? undefined : this.next?.plots;
            let home = manual ? undefined : this.next?.home;
            this.next = undefined;
            if (!plots) {
                this.loaded = undefined;
                const query = await ctx.call('query', { act: '2033006' });
                const lands = query.data?.newland;
                const code = query.data?.ecode;
                if (!query.ok || timeYardBlocked(query) || (code !== 0 && code !== '0') || !Array.isArray(lands)) {
                    this.wake = ctx.now() + 40;
                    return result(false, query.message || 'VIP 土地读取失败', 0, query.authExpired);
                }
                plots = rows(lands);
                if (ctx.delay)
                    await ctx.delay(2);
                else
                    await new Promise(resolve => setTimeout(resolve, 2000));
            }
            if (ctx.active?.() === false)
                return result(false, '花园工作轮已停止');
            this.wake = ctx.now() + 20;
            if (!home) {
                const index = await ctx.call('cgi_vip_land', { act: 'index' });
                const snapshot = index.data;
                if (!index.ok || timeYardBlocked(index) || !snapshot ||
                    (snapshot.ecode !== 0 && snapshot.ecode !== '0') ||
                    !['land', 'seedlist', 'toollist', 'garden', 'replist'].every(k => Array.isArray(snapshot[k])))
                    return result(false, index.message || '花园快照不完整', 0, index.authExpired);
                home = structuredClone(snapshot);
            }
            this.loaded = { plots, home };
            if (!ctx.vipUntil() || Math.floor(ctx.now()) > ctx.vipUntil()) {
                this.wake = Infinity;
                return result(true, 'VIP 花园资格未生效');
            }
            const action = chooseGardenAction(rule, rows(plots), home, ctx.tools, Math.floor(ctx.now()), this.canShow, ctx.allowWarehouseSale !== false);
            if (rule.garden_debug)
                ctx.log(`花园 Lv.${n(home.lv)}，V币 ${n(home.vcoin)}，下一步 ${action?.label ?? '等待'}`);
            if (!action) {
                this.previous = '';
                this.idleCycles++;
                this.next = this.idleCycles % 30 === 0 ? { plots } : { plots, home };
                const pending = rows(home.land)
                    .map((l) => n(l.harvest_t))
                    .filter((t) => t >= ctx.now());
                this.wake = Math.min(ctx.now() + 10, ...pending.map((t) => t + 1));
                return result(true, '花园等待下一轮');
            }
            const signature = JSON.stringify([
                home.lv,
                home.vcoin,
                home.land,
                home.seedlist,
                home.toollist,
                home.garden,
                home.replist,
            ]);
            if (signature === this.previous)
                return result(false, '花园等待上次写入回读');
            this.previous = signature;
            const reply = await ctx.call('cgi_vip_land', action.data);
            this.wake = ctx.now() + 20;
            if (timeYardBlocked(reply))
                return result(false, reply.message, 0, reply.authExpired);
            const data = reply.data;
            if (action.display?.remove && Number(data?.ret) === -12) {
                this.canShow = false;
                this.next = { plots, home };
                this.previous = '';
                this.wake = ctx.now() + 1;
                return result(false, String(data?.direction || '暂时不能撤下花藤'));
            }
            if (!reply.ok || (data?.ecode !== 0 && data?.ecode !== '0')) {
                if (data?.ecode !== undefined || data?.ret !== undefined)
                    this.previous = '';
                return result(false, String(data?.direction || reply.message || '花园操作未确认'));
            }
            this.next = applyGardenReply(home, data, action) ? { plots, home } : { plots };
            this.wake = (Math.round(ctx.now() * 1000) + (action.data.act === 'harvest' ? 100 : 0)) / 1000;
            return result(true, action.label, 1);
        }
        finally {
            this.busy = false;
        }
    }
}
