/**
 * 22/25 魔法池L[王叔]@1.7.6 原生融合模块。
 *
 * 子模块入口与原插件对照见 QQHelper_1547_Function_Parity.md。
 * 1. 通天塔（tttHandle）：magicquery(2010030/2010022) + magicexchange(2010034扫荡/2010035重置/2010032领奖/2010024兑换)
 * 2. 魔法池竞技场（jjcHandle）：magicquery(2010026) + magicexchange(2010025日周领奖/2010019/2010020挑战)
 * 3. 试炼塔（sltHandle）：query(2249001) + exchange(2249007领奖/2249006选Buff/2249005挑战)
 * 4. 寻宝阁（xbgHandle）：query(2259001) + exchange(2259002重置/2259003晶钻抽奖)
 * 5. 精进/仙皇点将/仙府魔阵/大荒长留山/云游灵脉/至臻之路：
 *    query/exchange(2101001..2101010, 2054001..2054003, 2255001..2255006, 2231001..2231013, 2302001..2302005)
 *    magicquery/magicexchange(2010114/2010113)
 * 6. 魔法池日常福利与活动（otherHandle / blxjHandle / dfwHandle）：
 *    magicquery/magicexchange(2010022/2010023), query/exchange(2313001..2313003, __gact 1014001/1014002),
 *    cgi_common_activity(ncslqy_*, dfwnc_*)
 * 7. 家族日常/家族战（familyHandle / jzzHandle）：
 *    cgi_farm_family(sign/shaketree/task), cgi_farm_family_battle(index/getgift)
 */
import { setTimeout as delay } from 'node:timers/promises';
import { isRetryableError } from '../../qq/cgi.js';
import { experienceDay, experienceInteger as integer, experienceReply } from '../experience.js';
import { claimYanlingSevenDay } from './magicPoolFull.js';
import { buyAndReleaseSealShopGuards } from './magicPoolSealShop.js';
import { runMagicGoldActivity } from './magicPoolGold.js';
import { runMagicGemVault, withMagicEquipment } from './magicPoolGemVault.js';
import { runMagicFarmBoard } from './magicPoolFarmBoard.js';
import { runMagicXingju } from './magicPoolXingju.js';
import { runMagicDragonGate } from './magicPoolDragonGate.js';
function callNc(ctx, path, params = {}) {
    const clean = {};
    for (const [k, v] of Object.entries(params)) {
        if (v === undefined)
            continue;
        clean[k] = typeof v === 'boolean' ? (v ? 1 : 0) : v;
    }
    return ctx.cgi.callShark('nc', path, clean);
}
function num(v, def = 0) {
    const n = Number(v);
    return Number.isFinite(n) ? n : def;
}
function arr(v) {
    return Array.isArray(v) ? v : [];
}
/** 1. 通天塔 + 魔法池竞技场 + 试炼塔 */
export async function runMagicPoolTowersAndArena(ctx) {
    let actions = 0;
    let authExpired = false;
    const notes = [];
    // A) 通天塔（2010030 / 2010034 / 2010035 / 2010032）
    if (ctx.farm.mpAutoTower) {
        const q = await callNc(ctx, 'magicquery', { act: 2010030 });
        if (q.authExpired)
            return { actions: 0, summary: '登录态失效', authExpired: true };
        const d = (q.data ?? {});
        if (num(d.ecode, -1) === 0) {
            if (num(d.canSweep ?? d.sweep, 1) > 0) {
                const sw = await callNc(ctx, 'magicexchange', { act: 2010034 });
                if (num(sw.data?.ecode, -1) === 0) {
                    actions++;
                    notes.push('通天塔扫荡');
                }
            }
            if (num(d.freeReset ?? d.reset) > 0) {
                const rs = await callNc(ctx, 'magicexchange', { act: 2010035 });
                if (num(rs.data?.ecode, -1) === 0) {
                    actions++;
                    notes.push('通天塔重置');
                    const sw2 = await callNc(ctx, 'magicexchange', { act: 2010034 });
                    if (num(sw2.data?.ecode, -1) === 0)
                        actions++;
                }
            }
            const rw = await callNc(ctx, 'magicexchange', { act: 2010032 });
            if (num(rw.data?.ecode, -1) === 0) {
                actions++;
                notes.push('通天塔领奖');
            }
        }
    }
    // B) 魔法池竞技场（2010026 / 2010025 id=1,2 / 2010020 挑战）
    if (ctx.farm.mpAutoArena) {
        const q = await callNc(ctx, 'magicquery', { act: 2010026 });
        if (q.authExpired)
            authExpired = true;
        const d = (q.data ?? {});
        if (num(d.ecode, -1) === 0) {
            for (const id of [1, 2]) {
                const rw = await callNc(ctx, 'magicexchange', { act: 2010025, id });
                if (num(rw.data?.ecode, -1) === 0) {
                    actions++;
                    notes.push(id === 1 ? '竞技场日奖' : '竞技场周奖');
                }
            }
            const rivals = arr(d.list ?? d.rivals ?? d.players).sort((a, b) => num(a.power) - num(b.power));
            const left = num(d.leftTimes ?? d.times);
            if (left > 0 && rivals.length > 0) {
                let pkDone = 0;
                for (let i = 0; i < Math.min(left, 5); i++) {
                    const target = rivals[i % rivals.length];
                    const pk = await callNc(ctx, 'magicexchange', {
                        act: 2010020,
                        id: target.id ?? target.idx ?? 1,
                        uIdx: target.uIdx ?? target.uin ?? 0,
                        from: 1,
                    });
                    if (num(pk.data?.ecode, -1) !== 0)
                        break;
                    pkDone++;
                    actions++;
                }
                if (pkDone)
                    notes.push(`竞技场PKx${pkDone}`);
            }
        }
    }
    // C) 试炼塔（2249001 / 2249006 / 2249005 / 2249007）
    if (ctx.farm.mpAutoTrialTower) {
        const q = await callNc(ctx, 'query', { act: 2249001, from: 1 });
        if (q.authExpired)
            authExpired = true;
        const d = (q.data ?? {});
        if (num(d.ecode, -1) === 0) {
            if (arr(d.threebuff).length > 0) {
                const bf = await callNc(ctx, 'exchange', { act: 2249006, threebuffindex: 0, from: 1 });
                if (num(bf.data?.ecode, -1) === 0) {
                    actions++;
                    notes.push('试炼塔选Buff');
                }
            }
            const hardlevel = num(d.hardlevel, 1);
            if (num(d.leftTimes ?? d.times, 0) > 0) {
                const pk = await callNc(ctx, 'exchange', { act: 2249005, hardlevel });
                if (num(pk.data?.ecode, -1) === 0) {
                    actions++;
                    notes.push('试炼塔挑战');
                }
            }
            const rw = await callNc(ctx, 'exchange', { act: 2249007 });
            if (num(rw.data?.ecode, -1) === 0) {
                actions++;
                notes.push('试炼塔领奖');
            }
        }
    }
    return { actions, summary: notes.length ? notes.join(' / ') : '塔与竞技场巡检完成', authExpired };
}
const accountsBuyingSaleOffer = new Set();
function magicDailyRequests(ctx, first) {
    let actions = first?.actions ?? 0;
    let authExpired = false;
    let stopped = false;
    let unresolved = false;
    const notes = first?.actions && first.summary ? [first.summary] : [];
    const active = () => !stopped && (ctx.magicRewardsActive?.() ?? true);
    const request = async (path, params = {}, label) => {
        if (!active())
            return;
        const reply = await callNc(ctx, path, params);
        authExpired ||= Boolean(reply.authExpired);
        stopped ||= authExpired || Boolean(reply.banUntil || reply.freqCooldownUntil);
        if (!active())
            return;
        const code = integer(reply.data?.ecode);
        const data = experienceReply(reply);
        if (path === 'cgi_farm_index')
            return data;
        if (code === undefined || isRetryableError(reply.data) || (code === 0 && !data)) {
            if (label)
                stopped = unresolved = true;
            return;
        }
        if (code !== 0 || !data)
            return;
        if (label) {
            actions++;
            notes.push(label);
            const gifts = arr(data.pkg).flatMap((item) => {
                const name = typeof item?.name === 'string' && item.name ? item.name : integer(item?.itemid ?? item?.id);
                const count = integer(item?.num);
                return name !== undefined && count && count > 0 ? [`${name}×${count}`] : [];
            }).join('、');
            ctx.log('farm', gifts ? `${label}：${gifts}` : label);
        }
        return data;
    };
    const readWallet = async () => {
        const farm = await request('cgi_farm_index', { mod: 'user', act: 'run', v_client: 1 });
        const account = farm?.user?.uinLogin;
        if (ctx.qq && String(account) === ctx.qq)
            return integer(farm?.jingzuan);
    };
    const result = (summary) => {
        const messages = unresolved ? [...notes, '有操作结果待确认，已结束本轮日常'] : notes;
        return { actions, summary: messages.length ? messages.join(' / ') : summary, authExpired, unresolved };
    };
    return { active, request, readWallet, result, unresolved: () => unresolved };
}
export async function runMagicPoolTreasureRound(ctx, pending) {
    const { active, request, readWallet, result, unresolved } = magicDailyRequests(ctx);
    const now = ctx.farmNowSeconds ?? (() => Math.floor(Date.now() / 1000));
    const regular = Math.min(9999, Math.max(1, integer(ctx.farm.mpXbgMinutes) ?? 120)) * 60;
    const finish = (summary, nextAt, waiting) => ({ ...result(summary), nextAt, pending: waiting });
    const stamp = now();
    const treasure = ctx.magicPoolRewards?.treasure;
    if (!ctx.farm.mpAutoDailyModules || !ctx.farm.mpXbgEnable || !treasure || stamp < treasure.start || stamp > treasure.end || !active()) {
        return finish('寻宝阁未在活动时段运行', stamp + regular, pending);
    }
    const home = await request('query?act=2259001');
    const draws = integer(home?.curLotteryCount);
    const resets = integer(home?.curResetCount);
    if (draws === undefined || draws < 0)
        return finish('寻宝阁首页未确认', now() + 60, pending);
    if (pending && pending.draws === draws && (pending.resets === undefined || resets === undefined || pending.resets === resets)) {
        return finish('寻宝阁等待上次操作状态更新', now() + 60, pending);
    }
    const tomorrow = Math.floor((now() + 28_800) / 86_400 + 1) * 86_400 - 28_800 + 1;
    if (draws < ctx.farm.mpXbgDraws) {
        const cost = integer(treasure.costs[draws]);
        if (cost === undefined || cost < 0)
            return finish('寻宝阁当前档位无有效价格', tomorrow);
        const balance = await readWallet();
        if (balance === undefined)
            return finish('寻宝阁晶钻余额未确认', now() + 60);
        if (balance < cost)
            return finish('寻宝阁晶钻不足', tomorrow);
        if (!active())
            return finish('寻宝阁巡检已停止', now() + 2);
        const drawn = await request('exchange?act=2259003', {}, '寻宝阁抽奖');
        if (unresolved() || !active())
            return finish('寻宝阁抽奖待确认', now() + 2, { draws, resets });
        if (!drawn)
            await readWallet();
        return finish('寻宝阁抽奖未确认', now() + 2);
    }
    if (resets === undefined || resets < 0)
        return finish('寻宝阁重置次数未确认', now() + 60);
    if (resets >= Math.min(ctx.farm.mpXbgResets, treasure.resetCount))
        return finish('寻宝阁已达重置上限', tomorrow);
    if (!active())
        return finish('寻宝阁巡检已停止', now() + 2);
    await request('exchange?act=2259002', {}, '寻宝阁重置');
    return finish('寻宝阁重置未确认', now() + 2, unresolved() || !active() ? { draws, resets } : undefined);
}
/** 2. 寻宝阁、仙皇点将、贵族礼包及魔法池日常。 */
export async function runMagicPoolDailyModules(ctx, includeYanling = true, wait = delay) {
    if (!ctx.farm.mpAutoDailyModules)
        return { actions: 0, summary: '魔法池日常子模块未开启' };
    const treasure = ctx.farm.mpXbgEnable
        ? await (ctx.runMagicTreasure ? ctx.runMagicTreasure() : runMagicPoolTreasureRound(ctx)) : undefined;
    if (treasure?.authExpired || treasure?.unresolved)
        return treasure;
    const gold = ctx.farm.mpGoldEnable ? await (ctx.runMagicGold ? ctx.runMagicGold() : runMagicGoldActivity(ctx)) : undefined;
    const vault = !gold?.authExpired && !gold?.unresolved && ctx.farm.mpGemVaultEnable
        ? await (ctx.runMagicGemVault ? ctx.runMagicGemVault() : withMagicEquipment(ctx.cgi, () => runMagicGemVault(ctx))) : undefined;
    const board = !gold?.authExpired && !gold?.unresolved && !vault?.authExpired && !vault?.unresolved && ctx.farm.mpFarmBoardEnable
        ? await (ctx.runMagicFarmBoard ? ctx.runMagicFarmBoard() : runMagicFarmBoard(ctx)) : undefined;
    const rounds = [treasure, gold, vault, board];
    if (ctx.farm.mpXingjuEnable && !rounds.some(entry => entry?.authExpired || entry?.unresolved)) {
        rounds.push(await (ctx.runMagicXingju ? ctx.runMagicXingju() : runMagicXingju(ctx)));
    }
    if (ctx.farm.mpDragonEnable && !rounds.some(entry => entry?.authExpired || entry?.unresolved)) {
        rounds.push(await (ctx.runMagicDragonGate ? ctx.runMagicDragonGate() : runMagicDragonGate(ctx)));
    }
    const prior = {
        actions: rounds.reduce((total, entry) => total + (entry?.actions ?? 0), 0),
        summary: rounds.filter(entry => entry && (entry.actions || entry.unresolved || entry.authExpired)).map(entry => entry?.summary).join(' / '),
        authExpired: rounds.some(entry => entry?.authExpired),
        unresolved: rounds.some(entry => entry?.unresolved),
    };
    if (prior.authExpired || prior.unresolved)
        return prior;
    const { active, request, readWallet, result } = magicDailyRequests(ctx, prior);
    const now = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
    const within = (window) => window && now >= window.start && now <= window.end;
    const summon = ctx.magicPoolRewards?.summon;
    const chinaHour = new Date((now + 28_800) * 1000).getUTCHours();
    const redeemSummon = ctx.farm.mpXhdjExchange && (ctx.farm.mpXhdjExchangeItems?.length ?? 0) > 0 && summon
        && (ctx.farm.mpXhdjExchangeTime === '1' || (chinaHour >= 12 && experienceDay(now) === experienceDay(summon.end)));
    if (ctx.farm.mpXhdjEnable && summon && within(summon) && (ctx.farm.mpXhdjFive || ctx.farm.mpXhdjSingle || redeemSummon)) {
        const home = await request('query', { act: 2054001 });
        if (home) {
            // getshdj selects the largest vt suffix above 2000 with a positive count.
            const tickets = Object.keys(home).filter((key) => /^vt\d+$/.test(key) && Number(key.slice(2)) > 2000)
                .sort((a, b) => Number(b.slice(2)) - Number(a.slice(2)))
                .map((key) => integer(home[key])).find((count) => count !== undefined && count > 0);
            let left = tickets ?? 0;
            const batches = [ctx.farm.mpXhdjFive ? 5 : 0, ctx.farm.mpXhdjSingle ? 1 : 0];
            for (const count of batches) {
                if (!count)
                    continue;
                while (left >= count) {
                    const drawn = await request('exchange', { act: 2054002, ci: count }, `仙皇点将抽奖 ${count} 次`);
                    if (!drawn) {
                        left = 0;
                        break;
                    }
                    left -= count;
                    for (const key of ['vt1868', 'vt1869']) {
                        if (Object.hasOwn(home, key) && Object.hasOwn(drawn, key))
                            home[key] = drawn[key];
                    }
                }
            }
            if (redeemSummon) {
                for (const selected of ctx.farm.mpXhdjExchangeItems) {
                    const gift = summon.gifts.find(({ id }) => `g${id}` === selected);
                    if (!gift)
                        continue;
                    const walletKey = gift.id <= 3 ? 'vt1868' : 'vt1869';
                    const limitKey = `l_limit${gift.id}`;
                    let balance = integer(home[walletKey]) ?? 0;
                    let used = integer(home[limitKey]) ?? Infinity;
                    while (balance >= gift.price && (gift.limit === undefined || used < gift.limit)) {
                        if (!await request('exchange', { act: 2054003, id: gift.id }, `仙皇点将兑换 ${gift.name}`))
                            break;
                        balance -= gift.price;
                        home[walletKey] = balance;
                        if (gift.limit !== undefined)
                            home[limitKey] = ++used;
                    }
                }
            }
        }
    }
    const canRefresh = ctx.farm.mpDailyCrystalRefresh && chinaHour >= 16;
    if (ctx.farm.mpDailyNobleGift || canRefresh) {
        const noble = await request('query', { act: 2302001 });
        if (ctx.farm.mpDailyNobleGift && integer(noble?.drawday) === 0) {
            await request('exchange', { act: 2302002, id: 1 }, '贵族每日礼包');
        }
        if (canRefresh && (integer(noble?.lv) ?? 0) >= 3) {
            const shop = await request('magicquery', { act: 2010022 });
            if ((integer(shop?.free) ?? 0) > 0)
                await request('magicexchange', { act: 2010023 }, '免费刷新晶石商店');
        }
    }
    if (includeYanling && ctx.farm.mpDailyYanlingGift) {
        await claimYanlingSevenDay(ctx.magicPoolRewards?.yanlingTasks ?? {}, (path, act, label, id) => request(path, { act, id }, label));
    }
    if (ctx.farm.mpDailyRechargeGift) {
        const recharge = await request('query', { __gact: 1014001 });
        const spent = integer(recharge?.cost_qb);
        if (spent !== undefined && spent > 0) {
            for (const gift of arr(recharge?.package_status)) {
                const condition = gift?.package_condition;
                const threshold = integer(condition?.costqb);
                const id = integer(gift?.tid);
                if (id !== undefined && id > 0 && threshold !== undefined && threshold >= 0 && spent >= threshold && integer(gift?.get_time) === 0) {
                    await request('exchange', { __gact: 1014002, pack_id: id }, `充晶钻好礼 #${id}`);
                }
            }
        }
    }
    const sale = ctx.magicPoolRewards?.saleOffer;
    const saleOptionActive = () => ctx.magicSaleOfferActive?.() ?? true;
    if (ctx.farm.mpDailySaleOffer && sale && within(sale) && ctx.qq && saleOptionActive() && !accountsBuyingSaleOffer.has(ctx.qq)) {
        accountsBuyingSaleOffer.add(ctx.qq);
        try {
            const page = await request('query', { act: 2106001 });
            const last = integer(page?.l_limit_ts);
            const midnight = Math.floor((now + 28_800) / 86_400) * 86_400 - 28_800;
            if (last !== undefined && last >= 0 && last < midnight && saleOptionActive() && (await readWallet() ?? 0) >= 10 && saleOptionActive()) {
                await request('exchange', { act: 2106003, vid: 0, id: sale.id, num: 1 }, '购买 10 晶钻每日限购物品');
            }
        }
        finally {
            accountsBuyingSaleOffer.delete(ctx.qq);
        }
    }
    if (ctx.farm.mpDailySealShop) {
        await buyAndReleaseSealShopGuards(ctx.qq, request, () => active() && (ctx.magicSealShopActive?.() ?? true), wait, (message) => ctx.log('farm', message));
    }
    return result('魔法池日常子模块巡检完成');
}
/** 3. 家族日常（签到/摇钱树/任务）+ 家族战领奖（familyHandle / jzzHandle） */
export async function runMagicPoolFamilyBattles(ctx) {
    let actions = 0;
    let authExpired = false;
    const notes = [];
    // 家族签到
    const sign = await callNc(ctx, 'cgi_farm_family', { act: 'sign', id: 1 });
    if (sign.authExpired)
        return { actions: 0, summary: '登录态失效', authExpired: true };
    if (num(sign.data?.code) === 1 || num(sign.data?.ecode, -1) === 0) {
        actions++;
        notes.push('家族签到');
    }
    // 家族摇钱树
    const treeQ = await callNc(ctx, 'cgi_farm_family', { act: 'shaketree', shake_type: 'query' });
    if (num(treeQ.data?.code) === 1 || num(treeQ.data?.ecode, -1) === 0) {
        const treeEx = await callNc(ctx, 'cgi_farm_family', { act: 'shaketree', shake_type: 'exchange' });
        if (num(treeEx.data?.code) === 1 || num(treeEx.data?.ecode, -1) === 0) {
            actions++;
            notes.push('摇钱树');
        }
    }
    // 家族每日任务领奖
    const taskQ = await callNc(ctx, 'cgi_farm_family', { act: 'task', task_type: 'query' });
    let taskDone = 0;
    for (const item of arr(taskQ.data?.task ?? taskQ.data?.list)) {
        if (num(item.status) === 1 || num(item.canDraw) === 1) {
            const dr = await callNc(ctx, 'cgi_farm_family', { act: 'task', task_type: 'exchange', draw_id: item.id });
            if (num(dr.data?.code) === 1 || num(dr.data?.ecode, -1) === 0) {
                taskDone++;
                actions++;
            }
        }
    }
    if (taskDone)
        notes.push(`家族任务x${taskDone}`);
    // 家族战领奖
    const fb = await callNc(ctx, 'cgi_farm_family_battle', { act: 'index' });
    if (fb.authExpired)
        authExpired = true;
    if (num(fb.data?.code) === 1 || num(fb.data?.ecode, -1) === 0) {
        const fg = await callNc(ctx, 'cgi_farm_family_battle', { act: 'getgift' });
        if (num(fg.data?.code) === 1 || num(fg.data?.ecode, -1) === 0) {
            actions++;
            notes.push('家族战领奖');
        }
    }
    return { actions, summary: notes.length ? notes.join(' / ') : '家族日常与战事巡检完成', authExpired };
}
