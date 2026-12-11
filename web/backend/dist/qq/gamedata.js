/**
 * 官方 XML 游戏数据 —— 对应原软件 NativeXml 解析：
 *   appimg.qq.com/happyfarm/data/{crop_data,load_main,data_zh_CN,activityConfig,addon,others}.xml
 *   appimg.qq.com/mc/data/{animal,mcini_qzone}.xml
 * 带内存缓存 + 定时刷新（原文: "刷新合成种子列表成功 点券-200" 等为手动刷新；此处定时即可）。
 * 作物中文名：原软件运行时下载 xml/NCdata_zh_CN.xml（内嵌 JSON id→name→cropGrow/nextText），
 * 已提取为 cropNames.ts（3885 条）。
 */
import { familyActivities } from '../shark/ranchFamily/activities.js';
import { makeActivityRows } from '../shark/activityConfig.js';
import { CROP_NAMES } from '../cropNames.js';
import { indexLoadedRanchSpecies } from './ranchSpeciesCatalog.js';
import { ranchIntegerReviver, ranchInventoryInt32, ranchInventoryInt64, ranchInventoryText, ranchJsonLongInteger, ranchRosterName } from '../workers/modules/ranchInventoryFields.js';
import { httpGetText } from '../httpx.js';
import { existsSync, readFileSync } from 'node:fs';
import { join, dirname } from 'node:path';
import { fileURLToPath } from 'node:url';
/** 原软件运行时下载的官方 XML（xml/crop.xml、xml/NCdata_zh_CN.xml、xml/animal.xml、xml/other.xml）—— 主数据源，免网络抖动 */
function localXml() {
    const here = dirname(fileURLToPath(import.meta.url));
    const cands = [
        process.env.QQHELPER_XML,
        join(process.cwd(), 'xml'),
        join(process.cwd(), '..', 'xml'),
        join(process.cwd(), '..', '..', 'xml'),
        join(here, '..', '..', '..', 'xml'),
        join(here, '..', '..', '..', '..', 'xml'),
        join(here, '..', '..', 'xml'),
    ].filter((x) => !!x);
    for (const c of cands) {
        const cp = join(c, 'crop.xml');
        if (existsSync(cp)) {
            const np = join(c, 'NCdata_zh_CN.xml');
            const ap = join(c, 'animal.xml');
            const op = join(c, 'other.xml');
            const mp = join(c, 'mcini_qzone.xml');
            const fishing = join(c, 'mc_bingxuediaoyu_v732.xml');
            const uc = join(c, 'UCConfig.json');
            return {
                crops: readFileSync(cp, 'utf-8'),
                mcActivity: existsSync(join(c, 'MCActivity.json')) ? readFileSync(join(c, 'MCActivity.json'), 'utf8') : undefined,
                activityDetails: existsSync(join(c, 'shark_activity_details_v732.json')) ? readFileSync(join(c, 'shark_activity_details_v732.json'), 'utf8') : undefined,
                ncData: existsSync(np) ? readFileSync(np, 'utf-8') : null,
                animals: existsSync(ap) ? readFileSync(ap, 'utf-8') : null,
                other: existsSync(op) ? readFileSync(op, 'utf-8') : null,
                snowFishing: existsSync(fishing) ? readFileSync(fishing, 'utf8') : null,
                mcData: existsSync(mp) ? readFileSync(mp, 'utf-8') : null,
                ucConfig: existsSync(uc) ? readFileSync(uc, 'utf-8') : null,
            };
        }
    }
    return { crops: null, ncData: null, animals: null, other: null, mcData: null, snowFishing: null, ucConfig: null };
}
export function parseMagicPoolActivityWindow(startTime, endTime) {
    const parse = (value, end) => {
        if (typeof value !== 'string')
            return NaN;
        const parts = /^(\d{4})-(\d{1,2})-(\d{1,2}) (\d{1,2}):(\d{2})(?::(\d{2}))?$/.exec(value.trim());
        if (!parts)
            return NaN;
        const [, year, month, day, hours, minutes, seconds = end ? '59' : '00'] = parts;
        const date = `${year}-${month.padStart(2, '0')}-${day.padStart(2, '0')}`;
        return Date.parse(`${date}T${hours.padStart(2, '0')}:${minutes}:${seconds}+08:00`) / 1000;
    };
    const start = parse(startTime, false);
    const end = parse(endTime, true);
    if (Number.isFinite(start) && Number.isFinite(end) && start <= end)
        return { start, end };
}
export function parseMagicPoolRewardConfig(source) {
    const config = JSON.parse(source.replace(/^\uFEFF/, ''));
    const activities = config.ActivityConfig?.ActivityList ?? [];
    const yanlingTasks = activities.find((entry) => entry.activitymodule === 'ActiveModule')?.tasks ?? {};
    const treasure = activities.find((entry) => entry.activitymodule === 'ActivityTreasureModule');
    const treasureWindow = parseMagicPoolActivityWindow(treasure?.start_time, treasure?.expire_time);
    const summon = activities.find((entry) => entry.activitymodule === 'XianHuangModule');
    const catalog = { yanlingTasks, activityWindows: {}, activityData: { farm: activities, ranch: [] } };
    for (const activity of activities) {
        const window = parseMagicPoolActivityWindow(activity.start_time, activity.expire_time);
        if (!window)
            continue;
        for (const key of [activity.entranceController, activity.activitymodule, activity.moduleABName]) {
            if (typeof key === 'string' && key)
                catalog.activityWindows[key] ??= window;
        }
    }
    const muguang = activities.find(entry => entry.entranceController === 'ActivityMuGuangEntranceController');
    if (muguang)
        catalog.muguang = parseMagicPoolActivityWindow(muguang.start_time, muguang.expire_time);
    const converter = activities.find(entry => entry.entranceController === 'ActivityPartConversionEntranceController');
    const converterWindow = parseMagicPoolActivityWindow(converter?.start_time, converter?.expire_time);
    if (converterWindow && Array.isArray(converter?.left_item) && Array.isArray(converter.right_item)
        && converter.left_item.every(item => item && [item.id, item.num, item.jifen, item.index].every(v => (configInteger(v) ?? 0) > 0))
        && converter.right_item.every(item => item && [item.limit, item.jifen].every(v => (configInteger(v) ?? 0) > 0))) {
        catalog.partConversion = { ...converterWindow,
            left: converter.left_item.map(item => ({ id: Number(item.id), num: Number(item.num), jifen: Number(item.jifen), index: item.index, tips: item.tips })),
            right: converter.right_item.map(item => ({ limit: Number(item.limit), jifen: Number(item.jifen), tips: item.tips })) };
    }
    for (const [key, controller] of [
        ['wintersweet', 'ActivityWintersweetOfNewYearEntranceController'],
        ['skyLantern', 'ActivityFangTianDengEntranceController'],
        ['harvestGift', 'ActivityFengShouEntranceController'],
        ['fireworks', 'ActivityFangYanHuaEntranceController'],
    ]) {
        const entry = activities.find(item => item.entranceController === controller);
        const window = parseMagicPoolActivityWindow(entry?.start_time, entry?.expire_time);
        if (window && entry?.gift_limit && typeof entry.gift_limit === 'object' && entry.exchange_limit) {
            catalog[key] = { ...window, gifts: entry.gift_limit, exchange: entry.exchange_limit };
        }
    }
    for (const [id, controller] of [
        ['Farm30BuChangGift', 'ActivityBuChangEntranceController'],
        ['Farm30BuChangGift2', 'ActivityGiftForAllEntranceController'],
    ]) {
        const activity = activities.find(entry => entry.entranceController === controller);
        const window = parseMagicPoolActivityWindow(activity?.start_time, activity?.expire_time);
        if (!activity || !window)
            continue;
        const ids = Object.keys(activity).filter(key => key.startsWith('g') && activity[key])
            .map(key => Number(key.slice(1))).filter(value => value >= 1);
        (catalog.compensationGifts ??= {})[id] = { ...window, ids };
    }
    const replacement = activities.find(entry => entry.entranceController === 'ActivityBuLingEntranceController');
    const replacementWindow = parseMagicPoolActivityWindow(replacement?.start_time, replacement?.expire_time);
    if (replacementWindow && Array.isArray(replacement?.items)) {
        catalog.replacementGifts = { ...replacementWindow, items: replacement.items.map(item => ({
                name: String(item.name ?? ''), desc: String(item.desc ?? ''),
            })) };
    }
    for (const key of ['activityweekgift', 'activitydzlh', 'activityjrlbact', 'activityqeflg', 'activityminebattlepass', 'activityqiyuanjuan', 'activitybsxr', 'activitybabytigger', 'activitynewyearletter', 'activitygemgamble']) {
        const entry = activities.find(item => item.moduleABName === key);
        const window = parseMagicPoolActivityWindow(entry?.start_time, entry?.expire_time);
        if (window)
            (catalog.mobileGiftWindows ??= {})[key] = window;
    }
    const levelGift = activities.find(entry => entry.entranceController === 'ActivityLevelGiftEntranceController');
    if (levelGift)
        catalog.farmLevelGift = parseMagicPoolActivityWindow(levelGift.start_time, levelGift.expire_time);
    const monthlyGift = activities.find(entry => entry.entranceController === 'ActivityYueDuLiBaoEntranceController');
    for (const [key, controller] of [
        ['guardTraining', 'ActivityShouWeiPeiYangEntranceController'],
        ['divineForge', 'ActivityShenBingXianShiEntranceController'],
    ]) {
        const entry = activities.find(item => item.entranceController === controller);
        if (entry)
            catalog[key] = parseMagicPoolActivityWindow(entry.start_time, entry.expire_time);
    }
    const crystalCard = activities.find(entry => entry.entranceController === 'ActivityJingZuanYueKaEntranceController');
    for (const [key, controller] of [
        ['guardAdvance2', 'ActivityYuXiLianYeEntranceController'],
        ['guardAdvance3', 'ActivityQMHJEntranceController'],
    ]) {
        const entry = activities.find(item => item.entranceController === controller);
        const window = parseMagicPoolActivityWindow(entry?.start_time, entry?.expire_time);
        if (!entry || !window)
            continue;
        if (key === 'guardAdvance2') {
            const shop = Object.entries(entry.gift_info_exchange ?? {}).map(([gift, name]) => {
                const id = Number(gift.slice(1));
                return { id, name, cost: Number(entry.exchange_limit?.['l' + id]) };
            });
            catalog[key] = { ...window, shop };
        }
        else if (entry.items) {
            // 原包先原地排序，再按排序后的位置生成请求 id。
            const shop = entry.items.split(',').map(item => item.split('_'))
                .sort((a, b) => Number(b[3]) - Number(a[3]))
                .map((fields, index) => ({ id: index + 1, name: fields[5], cost: Number(fields[3]) }));
            catalog[key] = { ...window, shop };
        }
    }
    if (crystalCard)
        catalog.crystalMonthlyCard = parseMagicPoolActivityWindow(crystalCard.start_time, crystalCard.expire_time);
    if (monthlyGift)
        catalog.farmMonthlyGift = parseMagicPoolActivityWindow(monthlyGift.start_time, monthlyGift.expire_time);
    const vipGift = activities.find(entry => entry.entranceController === 'ActivityVipGiftEntranceController');
    if (vipGift)
        catalog.farmVipGift = parseMagicPoolActivityWindow(vipGift.start_time, vipGift.expire_time);
    const fourteenDay = activities.find(entry => entry.activitymodule === 'ActivityFourteenDaySignModule');
    const sevenDay = activities.find(entry => entry.entranceController === 'ActivitySevenDaySignEntranceController');
    if (sevenDay)
        catalog.sevenDaySignin = parseMagicPoolActivityWindow(sevenDay.start_time, sevenDay.expire_time);
    if (fourteenDay)
        catalog.fourteenDaySignin = parseMagicPoolActivityWindow(fourteenDay.start_time, fourteenDay.expire_time);
    const backGift = activities.find(entry => entry.entranceController === 'ActivityBackGiftModel');
    const mineFurnace = activities.find(entry => entry.entranceController === 'MineActivityJindingJingqiBigBangEntraceController');
    if (backGift)
        catalog.backGift = parseMagicPoolActivityWindow(backGift.start_time, backGift.expire_time);
    if (mineFurnace)
        catalog.mineFurnaceEvent = parseMagicPoolActivityWindow(mineFurnace.start_time, mineFurnace.expire_time);
    const lingbao = activities.find(entry => entry.activitymodule === 'GameActivityCenterModule' && entry.tx_expireTime);
    if (lingbao && Array.isArray(lingbao.Rewardnum)) {
        const expiry = parseMagicPoolActivityWindow(lingbao.tx_expireTime, lingbao.tx_expireTime)?.start;
        const end = expiry === undefined ? undefined : Math.floor(expiry / 60) * 60;
        const counts = lingbao.Rewardnum.map(Number);
        if (end !== undefined && counts.every(count => Number.isSafeInteger(count) && count > 0)) {
            catalog.lingbao = { special: { start: end - 8 * 86400 + 130, end }, rewardCounts: counts };
        }
    }
    const groups = config.ManaPoolHeroAttribution?.HeroAttribution;
    if (Array.isArray(groups)) {
        const names = ['沧海桑田', '人间正道', '庄生晓梦', '盖宇星辰', '煌煌威灵', '九黎兵主', '山海异闻', '上古凶兽', '西游降魔'];
        const attribution = {};
        for (const [index, name] of names.entries()) {
            const group = groups.find(item => item?.Describe === name);
            if (!Array.isArray(group?.HeroList))
                continue;
            for (const value of group.HeroList) {
                const id = configInteger(value);
                if (id !== undefined && id > 0)
                    attribution[id] ??= index + 1;
            }
        }
        catalog.heroAttribution = attribution;
    }
    const dragon = activities.find(entry => entry.activitymodule === 'YuYueLongMenModule');
    const dragonWindow = parseMagicPoolActivityWindow(dragon?.start_time, dragon?.expire_time);
    if (dragonWindow && dragon?.gift_height) {
        const heights = Object.entries(dragon.gift_height).flatMap(([key, value]) => {
            const id = /^h[1-9]\d*$/.test(key) ? configInteger(key.slice(1)) : undefined;
            const height = configInteger(value);
            return id !== undefined && height !== undefined && height > 0 ? [{ id, height }] : [];
        }).sort((a, b) => a.id - b.id);
        catalog.dragonGate = { ...dragonWindow, heights };
    }
    const xingju = activities.find((entry) => entry.activitymodule === 'SenLinQiYuModule');
    const xingjuWindow = parseMagicPoolActivityWindow(xingju?.start_time, xingju?.expire_time);
    if (xingjuWindow && xingju) {
        const cumulative = Array.isArray(xingju.reward) ? xingju.reward.map(item => configInteger(item?.num) ?? -1) : [];
        const rows = typeof xingju.shopitems === 'string' ? xingju.shopitems.split(',') : [];
        const shop = rows.flatMap((key, index) => {
            const [, , , limitField, priceField, name] = key.split('_');
            const price = configInteger(priceField);
            const limit = configInteger(limitField);
            return name && price !== undefined && price > 0 && limit !== undefined && limit > 0
                ? [{ id: index + 1, key, name: name.replace(/\s+/g, ' ').trim(), price, limit }] : [];
        });
        catalog.xingju = { ...xingjuWindow, cumulative, shop };
    }
    const board = activities.find((entry) => entry.activitymodule === 'NCDaFuWengModule');
    const boardWindow = parseMagicPoolActivityWindow(board?.start_time, board?.expire_time);
    const crystalCost = configInteger(board?.price);
    const auraCost = configInteger(board?.price2);
    if (boardWindow && crystalCost !== undefined && crystalCost > 0 && auraCost !== undefined && auraCost > 0) {
        const prizeRows = Array.isArray(board?.FourReward) ? board.FourReward : [];
        const prizes = prizeRows.flatMap((row, index) => {
            const name = typeof row === 'string' ? row.split('_').at(-1)?.replace(/\s+/g, ' ').trim() : undefined;
            return name ? [{ id: index + 1, name }] : [];
        });
        catalog.farmBoard = { ...boardWindow, crystalCost, auraCost, prizes };
    }
    const sale = activities.find((entry) => entry.activitymodule === 'DongJiDaCuModule');
    const saleWindow = parseMagicPoolActivityWindow(sale?.start_time, sale?.expire_time);
    const saleItem = typeof sale?.items === 'string' ? sale.items.split(',').findIndex(row => row.split('_')[4] === '10') : -1;
    if (saleWindow && saleItem >= 0)
        catalog.saleOffer = { ...saleWindow, id: saleItem + 1 };
    const gemVault = activities.find((entry) => entry.activitymodule === 'ActivityGemModule');
    const vaultWindow = parseMagicPoolActivityWindow(gemVault?.start_time, gemVault?.expire_time);
    if (gemVault && vaultWindow && Array.isArray(gemVault.taskTimes) && gemVault.taskTimes.length === 6
        && Array.isArray(gemVault.taskDesc) && Array.isArray(gemVault.cost) && Array.isArray(gemVault.reward)) {
        catalog.gemVault = { ...vaultWindow, taskTimes: gemVault.taskTimes, taskNames: gemVault.taskDesc,
            costs: gemVault.cost, points: gemVault.reward.map(gift => gift?.num ?? -1) };
    }
    const gold = activities.find((entry) => entry.activitymodule === 'ShowWeiModule');
    const goldWindow = parseMagicPoolActivityWindow(gold?.start_time, gold?.expire_time);
    if (gold && goldWindow) {
        const aura = gold.items2?.split(',') ?? [];
        const bullion = gold.items3?.split(',') ?? [];
        const vip = gold.limitVip?.split(',') ?? [];
        const standard = gold.limitNoVip?.split(',') ?? [];
        const parseGifts = (rows, offset) => rows.flatMap((row, index) => {
            const [, , , priceField, , name] = row.split('_');
            const price = configInteger(priceField);
            const vipLimit = configInteger(vip[offset + index]);
            const standardLimit = configInteger(standard[offset + index]);
            if (price === undefined || price <= 0 || !name || vipLimit === undefined || standardLimit === undefined)
                return [];
            return [{ id: index + 1, name, price, vipLimit, standardLimit }];
        });
        catalog.gold = { ...goldWindow, aura: parseGifts(aura, 0), bullion: parseGifts(bullion, aura.length) };
    }
    const summonWindow = parseMagicPoolActivityWindow(summon?.start_time, summon?.expire_time);
    if (summon && summonWindow) {
        const gifts = [];
        for (let id = 1; id <= 6; id++) {
            const name = summon.gift_info_exchange?.[`g${id}`];
            const price = configInteger(summon.exchange_limit?.[`l${id}`]);
            const limit = id <= 2 ? configInteger(summon.exchange_limit?.[`l${id + 6}`]) : undefined;
            if (!name || price === undefined || price <= 0 || (id <= 2 && (limit === undefined || limit < 0)))
                continue;
            gifts.push({ id, name, price, limit, priority: configInteger(summon[`l${id}`]) });
        }
        catalog.summon = { ...summonWindow, gifts };
    }
    if (treasureWindow && Array.isArray(treasure?.cost) && typeof treasure.resetCount === 'number'
        && Number.isSafeInteger(treasure.resetCount) && treasure.resetCount >= 0) {
        catalog.treasure = { ...treasureWindow, costs: treasure.cost, resetCount: treasure.resetCount };
    }
    const rank = config.ManaPoolXuanYuanRank;
    if (!rank || typeof rank.time1 !== 'string' || typeof rank.time2 !== 'string' || !rank.timeStemp
        || !Number.isSafeInteger(rank.timeStemp) || !Array.isArray(rank.daily_gift) || !Array.isArray(rank.score_gift))
        return catalog;
    return { ...catalog, xuanyuan: {
            time1: rank.time1, time2: rank.time2, timeStemp: rank.timeStemp, daily: rank.daily_gift, weekly: rank.score_gift,
        } };
}
function configInteger(value) {
    if (typeof value !== 'number' && (typeof value !== 'string' || !/^\d+$/.test(value)))
        return undefined;
    const integer = Number(value);
    if (Number.isSafeInteger(integer))
        return integer;
}
export function parseTimeCropIds(source) {
    const config = JSON.parse(source.replace(/^\uFEFF/, ''));
    const ids = config.SystemConfig?.SystemList?.find(item => item.name === '仓库' || item.module === 'warehouse')?.timeCropIds;
    return Array.isArray(ids) ? ids.map(Number).filter(id => Number.isSafeInteger(id) && id > 0) : undefined;
}
export function parseTimeGardenConfig(source) {
    const config = JSON.parse(source.replace(/^\uFEFF/, ''));
    const garden = config.SystemConfig?.SystemList?.find((system) => system.module === 'timefarm')?.timeGarden;
    if (!garden)
        return {};
    const products = { ...garden.product };
    // 0x6cf27f–0x6cf450 pairs each NPC's returned product with its crop cost by list position.
    for (const npc of garden.NPC ?? []) {
        const cropCosts = npc.givegift?.split(',') ?? [];
        for (const [index, gift] of (npc.backgift?.split(',') ?? []).entries()) {
            const productId = gift.split('_')[1];
            const [, crop, amount] = (cropCosts[index] ?? '').split('_');
            const needCrop = Number(crop);
            const needCropNum = Number(amount);
            const product = products[productId];
            if (product && Number.isSafeInteger(needCrop) && needCrop > 0 && Number.isSafeInteger(needCropNum) && needCropNum > 0) {
                products[productId] = { ...product, needCrop, needCropNum, god: Number(npc.id ?? index) || index };
            }
        }
    }
    const treasureActivity = config.ActivityConfig?.ActivityList?.find((activity) => activity.activitymodule === 'ActivityMiBaoXunZhenModule');
    const treasureMaterialNames = {};
    const treasureHeroes = (treasureActivity?.Hero ?? []).flatMap(({ heroid, needItem }) => {
        const name = heroid?.split('_')[5];
        const materials = (needItem ?? []).slice(0, 5).map((item) => Number(item.split('_')[1]));
        if (!name || materials.length < 5 || materials.some((id) => !Number.isSafeInteger(id) || id <= 0))
            return [];
        for (const item of (needItem ?? []).slice(0, 5)) {
            const fields = item.split('_');
            treasureMaterialNames[Number(fields[1])] = fields[5];
        }
        return [{ name, recipes: [
                    { count: 2, ids: materials.slice(0, 1) },
                    { count: 5, ids: materials.slice(1, 3) },
                    { count: 20, ids: materials.slice(3, 5) },
                ] }];
    });
    return { ...garden, product: garden.product ? products : undefined, treasureHeroes, treasureMaterialNames };
}
/** The desktop exchanges each position with every later entry of a higher level. */
export function desktopDescendingLevels(rows) {
    const ordered = [...rows];
    for (let index = 0; index < ordered.length - 1; index++) {
        for (let next = index + 1; next < ordered.length; next++) {
            if ((ordered[index].level ?? 0) < (ordered[next].level ?? 0))
                [ordered[index], ordered[next]] = [ordered[next], ordered[index]];
        }
    }
    return ordered;
}
/** 极简 XML 字段抽取（避免引入解析器依赖；结构同 crop_data.xml 的 <crop …/> 行） */
function attr(tag, name) {
    const m = tag.match(new RegExp(`\\b${name}\\s*=\\s*"([^"]*)"`));
    return m ? m[1] : '';
}
// Legacy XML module names differ from the Unity host. These activities either
// only need a period or have their reward tables in activity_info_v_732.xml.
const pastureActivityIds = {
    BhhjActAct: 'mc_act_baohuhaiyangentrance',
    MCWeekActiveGift: 'mc_act_weekactivegift',
    JingLingXunBaoActivity: 'mc_act_jinglingxunbao',
    KouQinActivityMC: 'mc_act_kouqin',
    XinNianKuangHuanLiActivity: 'mc_act_kuanghuanli',
    QeflgActActivity: 'mc_act_quanefanli',
    ShenMiTaoGuanMC: 'mc_act_shenmitaoguan',
    vipXingYunLi: 'mc_act_vipxingyunentrance',
    StarluckballAct: 'mc_act_starluckball',
    ZhouNianQingMC: 'mc_act_zhounianqing',
    SpriteVIPMC: 'mc_act_yulinglingzhu',
    qiaoGuanActivity: 'mc_act_qiaoguanzientrance',
    ChristmasLuckAct: 'mc_act_christmasluckentrance',
    ZhouNianGift: 'mc_act_zhouniangift',
    FengShouShiGuangActivity: 'mc_act_shsgentrance',
    LianJunTiaoZhanJingLingBanActivity: 'mc_act_spritelianhuan',
    ZhuangBeiChouJiangSpriteActivity: 'mc_act_spriteventures',
};
function ranchActivityRows(xml, json) {
    if (json) {
        const source = JSON.parse(json.replace(/^\uFEFF/, ''));
        const list = Array.isArray(source) ? source : source.activity_list;
        if (Array.isArray(list))
            return list.filter(row => row && typeof row === 'object');
    }
    const ranch = new Map();
    for (const tag of xml.replace(/<!--[\s\S]*?-->/g, '').match(/<activity\s[^>]*>/g) ?? []) {
        const id = attr(tag, 'id');
        if (id && !ranch.has(id))
            ranch.set(id, { id, activity_module: id, module_abname: pastureActivityIds[id], name: attr(tag, 'mouseTip') || attr(tag, 'mouse_tip') || id,
                start_time: attr(tag, 'start_time'), expire_time: attr(tag, 'expire_time') });
    }
    return [...ranch.values()];
}
export function pastureActivityWindow(main, id) {
    const tags = main.replace(/<!--[\s\S]*?-->/g, '').match(/<activity\s[^>]*>/g) ?? [];
    const entry = tags.find(tag => attr(tag, 'id') === id);
    if (entry)
        return parseMagicPoolActivityWindow(attr(entry, 'start_time'), attr(entry, 'expire_time'));
}
export function parseSnowFishing(main, details) {
    if (!details)
        return;
    const config = main.replace(/<!--[\s\S]*?-->/g, '');
    const info = config.match(/<activityInfo\s[^>]*>/)?.[0];
    if (!info || !attr(info, 'url').endsWith('/activity_info_v_732.xml'))
        return;
    const window = pastureActivityWindow(config, 'SnowfishingAct');
    const sections = details.replace(/<!--[\s\S]*?-->/g, '').matchAll(/(<Activity_Main_Info\s[^>]*>)([\s\S]*?)<\/Activity_Main_Info>/g);
    const section = Array.from(sections).find(match => attr(match[1], 'name') === 'bingxuediaoyu');
    if (!window || !section)
        return;
    const rules = new Map();
    for (const tag of section[2].match(/<(?:limit_info|other_info)\s[^>]*>/g) ?? []) {
        rules.set(attr(tag, 'name'), attr(tag, 'value'));
    }
    const gifts = [];
    for (let id = 1; id <= 5; id++) {
        const price = rules.get('limit' + id)?.split('|').map(Number);
        const threshold = Number(rules.get('limit' + (id + 5)));
        if (price?.length !== 2 || !price.every(Number.isFinite) || !Number.isFinite(threshold))
            return;
        const cap = rules.get('num' + id);
        gifts.push({ id, first: price[0], second: price[1], threshold, cap: cap === undefined ? undefined : Number(cap) });
    }
    return { ...window, gifts };
}
export class GameData {
    zone;
    farmPluginXml = '';
    farmPluginConfig(key) {
        return /^[a-zA-Z0-9_]+$/.test(key) ? extractCdataJson(this.farmPluginXml, key) : null;
    }
    familyActivities;
    familyWindows = {};
    familyToolNames = {};
    crops = [];
    animals = [];
    cropMap = new Map();
    cropSeriesNames = new Map();
    cropOrderIds = new Set();
    stallOrderFruits = new Map();
    stallLimits = new Map();
    stallExperienceTargets = new Map();
    cropWorkIds = new Set();
    animalMap = new Map();
    animalSeriesNames = new Map();
    goldBookChapters = [];
    highAnimalIndex = new Map();
    ranchVipHallIndex = new Map();
    birds = new Map();
    birdTrees = new Map();
    birdVip = new Map();
    spriteDisciplines = new Map();
    fishMap = new Map();
    fishPools = [];
    musselLevels = new Map();
    gardenTools = [];
    couponTiers = [];
    recipeMap = new Map();
    workshopUpgradeCosts = new Map();
    stoneMap = new Map();
    deepSeaOreCatalog = [];
    wishStarEvent;
    transportRefreshEvent;
    hiveLevels = new Map();
    beeUpgradeCosts = new Map();
    magicGuardFruits = new Map();
    magicHeroNames = new Map();
    magicCrops = new Map();
    manaPoolLandCounts = new Map();
    timeGarden = {};
    magicPoolRewards = { yanlingTasks: {} };
    timeCropIds;
    activityRaw = '';
    lastFetch = 0;
    constructor(zone = '') {
        this.zone = zone;
    }
    readActivityRows(force) {
        if (!force && this.panelActivityRows)
            return this.panelActivityRows;
        let records = force ? undefined : this.magicPoolRewards.activityData;
        if (!records) {
            const loc = localXml();
            const farm = loc.ucConfig ? JSON.parse(loc.ucConfig.replace(/^\uFEFF/, '')).ActivityConfig?.ActivityList : [];
            records = { farm: Array.isArray(farm) ? farm : [], ranch: ranchActivityRows(loc.mcData ?? '', loc.mcActivity) };
        }
        const rows = makeActivityRows(records.farm, records.ranch);
        this.panelActivityRows = rows;
        return rows;
    }
    panelActivityRows;
    rebuildIndexes() {
        this.cropMap.clear();
        for (const c of this.crops)
            this.cropMap.set(c.id, c);
        this.animalMap = indexLoadedRanchSpecies(this.animals).historyRow;
    }
    async refresh() {
        this.panelActivityRows = undefined;
        // 主源：原软件下载的本地 XML（确定性）
        const loc = localXml();
        if (loc.other)
            this.farmPluginXml = loc.other;
        if (loc.ucConfig) {
            try {
                this.timeGarden = parseTimeGardenConfig(loc.ucConfig);
                this.timeCropIds = parseTimeCropIds(loc.ucConfig);
                this.magicPoolRewards = parseMagicPoolRewardConfig(loc.ucConfig);
            }
            catch { /* retain the last usable local catalog */ }
        }
        this.familyActivities = undefined;
        this.familyWindows.harvest = this.familyWindows.party = this.familyWindows.ventures = undefined;
        if (loc.crops)
            this.crops = parseCrops(loc.crops, loc.ncData);
        if (loc.ncData)
            this.cropSeriesNames = parseCropSeries(loc.ncData);
        if (loc.animals)
            this.animals = parseAnimals(loc.animals);
        if (loc.other) {
            const groups = extractCdataJson(loc.other, 'virtual')?.virtual;
            if (Array.isArray(groups) && Array.isArray(groups[0])) {
                this.familyToolNames = Object.fromEntries(groups[0].filter(row => row?.id && row.name).map(row => [row.id, row.name]));
            }
        }
        if (loc.mcData) {
            const windows = this.magicPoolRewards.activityWindows ??= {};
            const records = this.magicPoolRewards.activityData ??= { farm: [], ranch: [] };
            records.ranch = ranchActivityRows(loc.mcData, loc.mcActivity);
            for (const row of records.ranch) {
                const window = parseMagicPoolActivityWindow(row.start_time, row.expire_time);
                for (const key of [row.id, row.activity_module, row.module_abname]) {
                    if (window && typeof key === 'string' && key)
                        windows[key] ??= window;
                }
            }
            if (loc.activityDetails && loc.mcData.includes('/activity_info_v_732.xml')) {
                this.magicPoolRewards.activityDetails = JSON.parse(loc.activityDetails);
            }
            const familyDetails = loc.activityDetails && loc.mcData.includes('/activity_info_v_732.xml')
                ? this.magicPoolRewards.activityDetails : undefined;
            this.familyActivities = familyActivities(familyDetails, records.ranch);
            this.familyWindows.harvest = windows.MC_ShsgModule ?? windows.FengShouShiGuangActivity;
            this.familyWindows.party = windows.MC_SpritelianhuanModule ?? windows.LianJunTiaoZhanJingLingBanActivity;
            this.familyWindows.ventures = windows.MC_SpriteVenturesModule ?? windows.ZhuangBeiChouJiangSpriteActivity;
            this.magicPoolRewards.snowFishing = parseSnowFishing(loc.mcData, loc.snowFishing);
            this.magicPoolRewards.pasturePublicGift = pastureActivityWindow(loc.mcData, 'mc_act_tempgiftentrance');
            this.animalSeriesNames = parseAnimalSeries(loc.mcData);
            this.goldBookChapters = parseRanchGoldBookChapters(loc.mcData);
            this.spriteDisciplines = parseSpriteDisciplines(loc.mcData);
            this.highAnimalIndex = parseHighAnimals(loc.mcData);
            this.ranchVipHallIndex = parseRanchVipHallLimits(loc.mcData);
            const tree = parseBirdTreeConfig(loc.mcData);
            this.birds = tree.birds;
            this.birdTrees = tree.trees;
            this.birdVip = tree.vip;
        }
        if (loc.other) {
            const otherMeta = parseOtherXml(loc.other);
            this.fishMap = otherMeta.fishes;
            this.fishPools = otherMeta.fishPools;
            this.musselLevels = otherMeta.musselLevels;
            this.gardenTools = otherMeta.gardenTools;
            this.couponTiers = otherMeta.couponTiers;
            this.recipeMap = otherMeta.recipes;
            this.workshopUpgradeCosts = otherMeta.workshopUpgradeCosts;
            this.stoneMap = otherMeta.stones;
            this.deepSeaOreCatalog = otherMeta.deepSeaOres;
            this.wishStarEvent = otherMeta.wishStarEvent;
            this.transportRefreshEvent = otherMeta.transportRefreshEvent;
            this.hiveLevels = otherMeta.hiveLevels;
            this.beeUpgradeCosts = otherMeta.beeUpgradeCosts;
            this.magicGuardFruits = otherMeta.magicGuardFruits;
            this.magicHeroNames = otherMeta.magicHeroNames;
            this.magicCrops = otherMeta.magicCrops;
            this.manaPoolLandCounts = otherMeta.manaPoolLandCounts;
            this.cropOrderIds = otherMeta.cropOrderIds;
            this.cropWorkIds = otherMeta.cropWorkIds;
            this.stallOrderFruits = otherMeta.stallOrderFruits;
            this.stallLimits = otherMeta.stallLimits;
            this.stallExperienceTargets = otherMeta.stallExperienceTargets;
        }
        this.rebuildIndexes();
        // 升级源：远程（仅在本地缺失时或远程返回有效数据时补充）
        if (!this.crops.length || !this.animals.length) {
            for (let attempt = 0; attempt < 3; attempt++) {
                const [cropRes, animalRes] = await Promise.allSettled([
                    httpGetText(`http://appimg.qq.com/happyfarm/data/crop_data.xml`),
                    httpGetText(`http://appimg.qq.com/mc/data/animal.xml`),
                ]);
                if (cropRes.status === 'fulfilled') {
                    const p = parseCrops(cropRes.value, loc.ncData);
                    if (p.length)
                        this.crops = p;
                }
                if (animalRes.status === 'fulfilled') {
                    const p = parseAnimals(animalRes.value);
                    if (p.length)
                        this.animals = p;
                }
                this.rebuildIndexes();
                if (this.crops.length && this.animals.length)
                    break;
                await new Promise(r => setTimeout(r, 2000));
            }
        }
        this.lastFetch = Date.now();
    }
    crop(id) { return this.cropMap.get(id) ?? this.crops.find(c => c.id === id); }
    cropSeriesName(id) { return this.cropSeriesNames.get(id); }
    cropBookSeries() { return this.cropSeriesNames; }
    cropShopTags(id) { return { order: this.cropOrderIds.has(id), work: this.cropWorkIds.has(id) }; }
    orderFruits(level) {
        return this.stallOrderFruits.get(level)?.filter(id => this.crop(id) !== undefined) ?? [];
    }
    stallPurchaseLimits(level) { return this.stallLimits.get(level); }
    stallExperienceTarget(level) { return this.stallExperienceTargets.get(level); }
    animal(id) { return this.animalMap.get(id) ?? this.animals.find(a => a.id === id); }
    animalSeriesName(id) { return this.animalSeriesNames.get(id); }
    animalBookSeries() { return this.animalSeriesNames; }
    ranchGoldBookChapters() { return this.goldBookChapters; }
    highAnimal(id) { return this.highAnimalIndex.get(id); }
    ranchVipHallLimits(level) {
        const limits = this.ranchVipHallIndex.get(level);
        return limits && { helps: limits.helps, speedups: limits.speedups };
    }
    ranchVipGrassCapacity(level) { return this.ranchVipHallIndex.get(level)?.grassCapacity; }
    bird(id) { return this.birds.get(id); }
    birdTreeLevel(level) { return this.birdTrees.get(level); }
    birdTreeVip(level) { return this.birdVip.get(level); }
    spriteRuleDiscipline(id) { return this.spriteDisciplines.get(id); }
    fish(id) { return this.fishMap.get(id); }
    fishes() { return Array.from(this.fishMap.values()); }
    fishPoolLevels() { return this.fishPools; }
    musselLevel(level) { return this.musselLevels.get(level); }
    farmCouponExchangeTiers() { return this.couponTiers; }
    recipe(id) { return this.recipeMap.get(id); }
    workRecipes() { return Array.from(this.recipeMap.values()); }
    hiveLevel(level) { return this.hiveLevels.get(level); }
    beeUpgradeCost(level) { return this.beeUpgradeCosts.get(level); }
    beeMaxLevel() { return this.beeUpgradeCosts.size; }
    magicGuardFruitCatalog() { return this.magicGuardFruits; }
    magicHeroName(id) { return this.magicHeroNames.get(id) ?? ''; }
    magicCrop(id) { return this.magicCrops.get(id); }
    magicPoolLandCount(level) { return this.manaPoolLandCounts.get(level); }
    stone(id) { return this.stoneMap.get(id); }
    deepSeaOres() { return this.deepSeaOreCatalog; }
    wishStarEventActive(nowSec) {
        const event = this.wishStarEvent;
        return Boolean(event && nowSec > event.startSec && nowSec < event.endSec);
    }
    transportRefreshEventActive(nowSec) {
        const event = this.transportRefreshEvent;
        return Boolean(event && nowSec > event.startSec && nowSec < event.endSec);
    }
}
function extractEmbeddedCropsJson(xml) {
    const map = new Map();
    if (!xml)
        return map;
    const start = xml.indexOf('{"crops":');
    if (start === -1)
        return map;
    const end = xml.indexOf(']]>', start);
    const slice = end > start ? xml.slice(start, end) : xml.slice(start);
    try {
        const parsed = JSON.parse(slice);
        for (const item of parsed.crops ?? []) {
            const id = Number(item.id);
            if (!Number.isFinite(id) || id <= 0)
                continue;
            // 0x6c1c84 saves the fifth entry separately from the full growth-stage array.
            const growth = String(item.cropGrow ?? '').split(',').map(Number);
            const mature = growth[4];
            const matureSeconds = Number.isSafeInteger(mature) && mature > 0 && mature < 1_000_000_000 ? mature : 0;
            const harvestNum = Number(item.harvestNum);
            const repeatSeconds = matureSeconds > growth[2] && Number.isSafeInteger(growth[2]) ? matureSeconds - growth[2] : 0;
            const stageTexts = String(item.nextText ?? '')
                .split(',')
                .map(s => s.trim())
                .filter(Boolean);
            map.set(id, {
                name: typeof item.name === 'string' && item.name ? item.name : undefined,
                lv: Number.isFinite(Number(item.lv)) ? Number(item.lv) : undefined,
                harvestNum: Number.isFinite(Number(item.harvestNum)) ? Number(item.harvestNum) : undefined,
                seriesId: Number(item.sr) || undefined,
                seedLand: Number(item.isRed) || 0,
                yellowVipSeed: Number(item.isVIP) === 1,
                pastureFood: Number(item.isFood) === 1,
                seedLocked: Number(item.isLock) === 1,
                organicSeed: Number(item.isYouji) === 1,
                matureSeconds: matureSeconds || undefined,
                growthStageSeconds: growth.length > 1 && growth.every((seconds, index) => Number.isSafeInteger(seconds)
                    && seconds >= 0 && (index === 0 || seconds >= growth[index - 1])) ? growth : undefined,
                lastGrowthStage: matureSeconds > 0 && Number.isSafeInteger(growth[3]) ? (matureSeconds > growth[3] ? 5 : 4) : undefined,
                totalGrowSeconds: matureSeconds > 0
                    ? matureSeconds + (Number.isSafeInteger(harvestNum) && harvestNum > 1 ? (harvestNum - 1) * repeatSeconds : 0)
                    : undefined,
                stageTexts: stageTexts.length ? stageTexts : undefined,
            });
        }
    }
    catch { /* ignore malformed CDATA */ }
    return map;
}
export function parseCrops(xml, ncDataXml = null) {
    const metaA = extractEmbeddedCropsJson(xml);
    const metaB = extractEmbeddedCropsJson(ncDataXml);
    const byId = new Map();
    // 0x6ce7bc and 0x6ce85b append the two JSON catalogs in this order.
    const nativeOrder = new Map([...new Set([...metaA.keys(), ...metaB.keys()])].map((id, index) => [id, index]));
    const re = /<crop\b([^>]*)\/?>/g;
    for (const m of [...xml.matchAll(re), ...(ncDataXml ?? '').matchAll(re)]) {
        const t = m[1];
        const id = parseInt(attr(t, 'id') || attr(t, 'cropid'), 10);
        if (!id)
            continue;
        const ext = { ...metaA.get(id), ...metaB.get(id) };
        const matureSeconds = ext?.matureSeconds ?? 0;
        byId.set(id, {
            id,
            name: ext?.name ?? CROP_NAMES[String(id)] ?? attr(t, 'name'),
            level: ext?.lv,
            nativeCatalogIndex: nativeOrder.get(id),
            harvestNum: ext?.harvestNum,
            seriesId: ext?.seriesId,
            matureSeconds: matureSeconds || undefined,
            totalGrowSeconds: ext.totalGrowSeconds,
            growthStageSeconds: ext.growthStageSeconds,
            stageTexts: ext?.stageTexts,
            lastGrowthStage: ext.lastGrowthStage,
            growMinutes: matureSeconds ? Math.round(matureSeconds / 60) : (parseInt(attr(t, 'grow') || attr(t, 'time'), 10) || 0),
            harvestExp: parseInt(attr(t, 'hangup') || attr(t, 'exp'), 10) || 0,
            harvestMoney: parseInt(attr(t, 'money') || attr(t, 'coin'), 10) || 0,
            clearExp: parseInt(attr(t, 'clearExp'), 10) || 0,
            clearMoney: parseInt(attr(t, 'clearMoney'), 10) || 0,
            seedPrice: parseInt(attr(t, 'price'), 10) || 0,
            sellPrice: parseInt(attr(t, 'sale') || attr(t, 'sell'), 10) || 0,
            output: parseInt(attr(t, 'output'), 10) || 0,
            hybridStar: parseInt(attr(t, 'star'), 10) || undefined,
            hybridNextId: parseInt(attr(t, 'parent_id'), 10) || undefined,
            seedCouponPrice: parseInt(attr(t, 'coupon_price'), 10) || undefined,
            shopVisible: attr(t, 'show') === '1',
            seedLand: ext.seedLand,
            assessmentScore: parseInt(attr(t, 'score'), 10) || 30,
            yellowVipSeed: Boolean(metaA.get(id)?.yellowVipSeed || metaB.get(id)?.yellowVipSeed),
            farmVipSeed: attr(t, 'g_opt') === '1',
            pastureFood: Boolean(metaA.get(id)?.pastureFood || metaB.get(id)?.pastureFood),
            seedLocked: Boolean(metaA.get(id)?.seedLocked || metaB.get(id)?.seedLocked),
            organicSeed: Boolean(metaA.get(id)?.organicSeed || metaB.get(id)?.organicSeed),
        });
    }
    for (const [id, ext] of [...metaA.entries(), ...metaB.entries()]) {
        if (byId.has(id))
            continue;
        const matureSeconds = ext.matureSeconds ?? 0;
        byId.set(id, {
            id,
            name: ext.name ?? CROP_NAMES[String(id)] ?? `作物#${id}`,
            level: ext.lv,
            nativeCatalogIndex: nativeOrder.get(id),
            harvestNum: ext.harvestNum,
            seriesId: ext.seriesId,
            matureSeconds: matureSeconds || undefined,
            totalGrowSeconds: ext.totalGrowSeconds,
            growthStageSeconds: ext.growthStageSeconds,
            seedLocked: ext.seedLocked,
            organicSeed: ext.organicSeed,
            pastureFood: ext.pastureFood,
            stageTexts: ext.stageTexts,
            lastGrowthStage: ext.lastGrowthStage,
            seedLand: ext.seedLand,
            growMinutes: matureSeconds ? Math.round(matureSeconds / 60) : 0,
            harvestExp: 0,
            harvestMoney: 0,
            clearExp: 0,
            clearMoney: 0,
            seedPrice: 0,
            sellPrice: 0,
        });
    }
    return Array.from(byId.values());
}
export function parseAnimals(xml, names = 'desktop') {
    const out = [];
    const re = /<animal\b([^>]*?)(?:\/>|>([\s\S]*?)<\/animal>)/g;
    let m;
    while ((m = re.exec(xml))) {
        const t = m[1];
        const inner = m[2] ?? '';
        const id = parseInt(attr(t, 'id') || attr(t, 'animalid'), 10);
        if (!id)
            continue;
        const nextTextMatch = inner.match(/<nextText\b[^>]*value="([^"]*)"/);
        const nextTimeMatch = inner.match(/<nextTime\b[^>]*value="([^"]*)"/);
        const stageTexts = nextTextMatch
            ? nextTextMatch[1].split(',').map(s => s.trim()).filter(Boolean)
            : undefined;
        const nextTimes = nextTimeMatch
            ? nextTimeMatch[1].split(',').map(s => parseInt(s.trim(), 10)).filter(n => Number.isFinite(n))
            : undefined;
        const totalSec = nextTimes?.reduce((a, b) => a + b, 0) ?? 0;
        const houseAttr = attr(t, 'house');
        const goldDiamond = houseAttr.includes('金钻');
        const name = attr(t, 'name');
        out.push({
            id,
            name: names === 'desktop' && goldDiamond ? `(金钻)${name}` : name,
            productName: attr(t, 'product') || undefined,
            productUnit: attr(t, 'u') || undefined,
            house: houseAttr.includes('棚') || houseAttr === 'pe' ? 'pe' : 'wo',
            houseLabel: houseAttr,
            goldDiamond,
            level: parseInt(attr(t, 'cLevel') || attr(t, 'level'), 10) || 0,
            stageTexts,
            nextTimes,
            buyPrice: parseInt(attr(t, 'price') || attr(t, 'buy'), 10) || 0,
            produceMinutes: totalSec ? Math.round(totalSec / 60) : (parseInt(attr(t, 'grow') || attr(t, 'time'), 10) || 0),
            produceExp: parseInt(attr(t, 'exp'), 10) || 0,
            produceMoney: parseInt(attr(t, 'money') || attr(t, 'coin'), 10) || 0,
            shopHouse: houseAttr === '窝' ? 'wo' : houseAttr === '棚' ? 'pe' : undefined,
            purchaseType: parseInt(attr(t, 'cType'), 10) || undefined,
            purchaseDeadline: parseInt(attr(t, 'deadline'), 10) || undefined,
            couponPrice: parseInt(attr(t, 'qdprice'), 10) || undefined,
            seriesId: parseInt(attr(t, 'series_id'), 10) || undefined,
            researchable: attr(t, 'researchable') === '1',
            researchHouseLevel: parseInt(attr(t, 'houseLv'), 10) || 0,
            coinExpOnly: (parseInt(attr(t, 'iscoinexp'), 10) || 0) !== 0,
        });
    }
    return out;
}
/** 0x699600 reads highAnimalsJSON, including cd_times seconds removed by one tool. */
export function parseHighAnimals(xml) {
    const config = extractCdataJson(xml, 'highAnimalsJSON', ranchIntegerReviver('id', 'cd_times', 'sale', 'fer_coin_sale', 'fer_sale'));
    const animals = new Map();
    if (!Array.isArray(config))
        return animals;
    for (const row of config) {
        if (!row || typeof row !== 'object')
            continue;
        const id = ranchInventoryInt32(row.id);
        // 0x699a88 returns the first catalog entry with the matching dword ID.
        if (id <= 0 || animals.has(id))
            continue;
        animals.set(id, {
            name: String(row.name ?? ''), feedName: String(row.fer_name ?? ''), cubName: String(row.cub_name ?? ''),
            secondsPerTool: ranchInventoryInt32(row.cd_times), maxStars: Array.isArray(row.star) ? Math.max(0, row.star.length - 1) : 0,
            feedCoins: ranchInventoryInt32(row.fer_coin_sale), feedCoupons: ranchInventoryInt32(row.fer_sale),
            cubPrice: ranchInventoryInt32(row.sale),
        });
    }
    return animals;
}
/** 0x6bb1e8 uses the XML chapter order, then C, B, A and S within each chapter. */
export function parseRanchGoldBookChapters(xml) {
    const config = extractCdataJson(xml, 'hbookCfgJSON');
    if (!Array.isArray(config))
        return [];
    return config.flatMap((row) => {
        if (!row || typeof row !== 'object')
            return [];
        const { tj_name: name, type, zj_index: volume, cj_index: chapter } = row;
        if (typeof name !== 'string' || (type !== 1 && type !== 2) || typeof volume !== 'number' || typeof chapter !== 'number' ||
            !Number.isSafeInteger(volume) || volume < 1 || !Number.isSafeInteger(chapter) || chapter < 1)
            return [];
        const animals = [];
        for (const [grade, level] of [['c', 4], ['b', 3], ['a', 2], ['s', 1]]) {
            const entries = row[`${grade}_animal_sec`];
            if (!Array.isArray(entries))
                return [];
            for (const entry of entries) {
                const { animal_id: id, green_mn: green, blue_mn: blue, red_mn: red } = entry ?? {};
                if (!Number.isSafeInteger(id) || id <= 0 || [green, blue, red].some((count) => !Number.isSafeInteger(count) || count < 0))
                    return [];
                animals.push({ id, level, green, blue, red });
            }
        }
        return [{ name, type, volume, chapter, animals }];
    });
}
function ranchCatalogLevel(value) {
    const key = ranchInventoryText(value);
    const level = Number(key);
    if (Number.isSafeInteger(level) && String(level) === key)
        return level;
}
export function parseRanchVipHallLimits(xml) {
    const config = extractCdataJson(xml, 'gameVIPJson', ranchIntegerReviver('lv', 'help_highAnimal', 'speed_highAnimal', 'mucao'));
    const limits = new Map();
    if (!Array.isArray(config))
        return limits;
    for (const row of config) {
        if (!row || typeof row !== 'object')
            continue;
        const lv = ranchCatalogLevel(row.lv);
        if (lv === undefined || lv <= 0)
            continue;
        limits.set(lv, {
            helps: ranchInventoryInt32(row.help_highAnimal), speedups: ranchInventoryInt32(row.speed_highAnimal),
            grassCapacity: ranchInventoryInt32(row.mucao),
        });
    }
    return limits;
}
/** 0x6AF940 and 0x6B26FC index these configuration records by species, rank and current level. */
export function parseBirdTreeConfig(xml) {
    const birds = new Map();
    const trees = new Map();
    const vip = new Map();
    const species = extractCdataJson(xml, 'flybirdJSON', ranchIntegerReviver('id', 'level', 'lvup_piece', 'lvup_feather', 'cost', 'sale_type', 'sale_price'));
    const treeLevels = extractCdataJson(xml, 'flybirdTreeJSON', ranchIntegerReviver('lv', 'slot', 'lvlup_power'));
    const vipLevels = extractCdataJson(xml, 'gameVIPJson', ranchIntegerReviver('lv', 'help_flybird', 'flybird_idle'));
    if (Array.isArray(species)) {
        for (const row of species) {
            const id = ranchCatalogLevel(row?.id);
            if (id === undefined || id < 1)
                continue;
            const ranks = new Map(birds.get(id)?.ranks);
            for (const [i, name] of ['C', 'B', 'A', 'S'].entries()) {
                if (!Array.isArray(row[name]))
                    continue;
                const levels = new Map(ranks.get(i + 1));
                for (const entry of row[name]) {
                    const level = ranchCatalogLevel(entry?.level);
                    if (level === undefined)
                        continue;
                    const cost = ranchInventoryInt64(entry.cost);
                    levels.set(level, { pieces: ranchInventoryInt32(entry.lvup_piece), feathers: ranchInventoryInt32(entry.lvup_feather),
                        dispatchCost: Number.isSafeInteger(Number(cost)) ? Number(cost) : cost.toString() });
                }
                ranks.set(i + 1, levels);
            }
            birds.set(id, { name: ranchInventoryText(row.name), produceName: ranchInventoryText(row.oname),
                reward: ranchInventoryInt32(row.sale_type), salePrice: ranchInventoryInt32(row.sale_price), ranks });
        }
    }
    if (Array.isArray(treeLevels))
        for (const row of treeLevels) {
            const level = ranchCatalogLevel(row?.lv);
            if (level === undefined)
                continue;
            trees.set(level, { slots: Number(ranchInventoryInt64(row.slot)), upgradePower: Number(ranchInventoryInt64(row.lvlup_power)) });
        }
    if (Array.isArray(vipLevels))
        for (const row of vipLevels) {
            const level = ranchCatalogLevel(row?.lv);
            if (level === undefined || level <= 0)
                continue;
            const allowance = ranchInventoryInt64(row.help_flybird);
            vip.set(level, { level, helpers: allowance > 1n ? Number(BigInt.asIntN(32, allowance)) : 1,
                idleReduction: Number(ranchInventoryInt64(row.flybird_idle)) });
        }
    return { birds, trees, vip };
}
function parseAnimalSeries(xml) {
    const names = new Map();
    const activities = xml.match(/<activity_list\b[^>]*>([\s\S]*?)<\/activity_list>/)?.[1] ?? '';
    const collecting = activities.match(/<activity\s[^>]*\bid\s*=\s*"collecting"[^>]*>([\s\S]*?)<\/activity>/)?.[1] ?? '';
    const series = collecting.match(/<animal_serieslist\b[^>]*>([\s\S]*?)<\/animal_serieslist>/)?.[1] ?? '';
    for (const [, tag] of series.matchAll(/<animal_series\b([^>]*)>/g)) {
        const id = Number(attr(tag, 'id'));
        const name = attr(tag, 'name');
        if (Number.isSafeInteger(id) && id > 0 && name)
            names.set(id, name);
    }
    return names;
}
function parseSpriteDisciplines(xml) {
    const disciplines = new Map();
    for (const [, tag] of xml.matchAll(/<spriteConf\b([^>]*)>/g)) {
        const id = Number(attr(tag, 'id'));
        const discipline = Number(attr(tag, 'yiji'));
        if (id > 0 && [1, 2, 3].includes(discipline))
            disciplines.set(id, discipline);
    }
    return disciplines;
}
function extractCdataJson(xml, tag, reviver) {
    const re = new RegExp(`<${tag}\\b[^>]*>\\s*<!\\[CDATA\\[([\\s\\S]*?)\\]\\]>\\s*</${tag}>`);
    const m = xml.match(re);
    if (!m)
        return null;
    try {
        return JSON.parse(m[1], reviver);
    }
    catch {
        return null;
    }
}
function parseCropSeries(xml) {
    const entries = extractCdataJson(xml, 'crop_serials')?.crop_serials;
    const names = new Map();
    if (!Array.isArray(entries))
        return names;
    for (const entry of entries.flat()) {
        if (!entry || typeof entry !== 'object')
            continue;
        const { id, name } = entry;
        if (Number(id) > 0 && typeof name === 'string' && name)
            names.set(Number(id), name);
    }
    return names;
}
function parseHappyWeekendEvent(xml, id) {
    const entries = extractCdataJson(xml, 'happyweekendAct')?.happyweekendAct;
    if (!Array.isArray(entries))
        return undefined;
    const event = entries.find((entry) => entry && typeof entry === 'object' && Number(entry.id) === id);
    if (!event || typeof event.start !== 'string' || typeof event.end !== 'string')
        return undefined;
    const unixSeconds = (value) => {
        const parts = /^(\d{4})-(\d{1,2})-(\d{1,2}) (\d{2}:\d{2}:\d{2})$/.exec(value);
        if (!parts)
            return NaN;
        const [, year, month, day, time] = parts;
        return Date.parse(`${year}-${month.padStart(2, '0')}-${day.padStart(2, '0')}T${time}+08:00`) / 1000;
    };
    const startSec = unixSeconds(event.start);
    const endSec = unixSeconds(event.end);
    return startSec < endSec ? { startSec, endSec } : undefined;
}
export function parseOtherXml(xml) {
    const fishes = new Map();
    const fishPools = [];
    const musselLevels = new Map();
    const plantConfig = extractCdataJson(xml, 'vip_plants')?.vip_plants;
    const gardenTools = Array.isArray(plantConfig?.tools) ? plantConfig.tools.flatMap(tool => Number.isSafeInteger(tool?.itemid) && tool.itemid > 0 && Number.isFinite(tool.price) && tool.price > 0
        ? [{ itemid: tool.itemid, name: String(tool.name ?? tool.itemid), type: Number(tool.type), price: tool.price }] : []) : [];
    const couponRows = extractCdataJson(xml, 'coupon_money_change', (key, value, context) => {
        if (key === 'desc')
            return ranchRosterName(value, context?.source);
        if (key === 'money')
            return ranchJsonLongInteger(value, context) ?? value;
        return value;
    })?.coupon_money_change;
    // 0x678f08 preserves XML order, and 0x70b704 sends the selected position plus one.
    const couponTiers = Array.isArray(couponRows) ? couponRows.map((row, index) => ({
        id: index + 1, description: row?.desc ?? '', money: ranchInventoryInt32(row?.money),
    })) : [];
    const recipes = new Map();
    const workshopUpgradeCosts = new Map();
    const squares = extractCdataJson(xml, 'square', ranchIntegerReviver('level', 'coupon'))?.square;
    if (Array.isArray(squares)) {
        for (const row of squares) {
            if (!row || typeof row !== 'object')
                continue;
            const level = ranchInventoryInt32(row.level);
            if (!workshopUpgradeCosts.has(level))
                workshopUpgradeCosts.set(level, ranchInventoryInt32(row.coupon));
        }
    }
    const hiveLevels = new Map();
    const beeUpgradeCosts = new Map();
    const magicGuardFruits = new Map();
    const magicHeroNames = new Map();
    const heroes = extractCdataJson(xml, 'hero')?.hero;
    if (Array.isArray(heroes)) {
        for (const hero of heroes) {
            const id = Number(hero?.id);
            if (Number.isSafeInteger(id) && id > 0 && typeof hero?.name === 'string')
                magicHeroNames.set(id, hero.name);
        }
    }
    const magicCrops = new Map();
    const manaPoolLandCounts = new Map();
    const manaPools = extractCdataJson(xml, 'manaPoolConfig')?.manaPoolConfig;
    if (Array.isArray(manaPools)) {
        for (const row of manaPools) {
            const id = Number(row?.id);
            const landCount = Number(row?.landNum);
            if (Number.isSafeInteger(id) && id > 0 && Number.isSafeInteger(landCount) && landCount >= 0 && landCount <= 36) {
                manaPoolLandCounts.set(id, landCount);
            }
        }
    }
    const magicRows = extractCdataJson(xml, 'magicSeed')?.magicSeed;
    if (Array.isArray(magicRows)) {
        for (const entry of magicRows) {
            if (!entry || typeof entry !== 'object')
                continue;
            const [id, type, gain, growSeconds] = [entry.cropid, entry.croptype, entry.addNum, entry.growing].map(Number);
            if (!Number.isSafeInteger(id) || id <= 0)
                continue;
            if (Number.isSafeInteger(growSeconds) && growSeconds > 0) {
                magicCrops.set(id, { name: typeof entry.name === 'string' ? entry.name : '', growSeconds,
                    type, gain, couponPrice: Number(entry.saleCouponPrice) });
            }
            if ((type === 1 || type === 2) && Number.isSafeInteger(gain) && gain > 0) {
                magicGuardFruits.set(id, { type, gain });
            }
        }
    }
    const hiveRows = extractCdataJson(xml, 'hive')?.hive;
    if (Array.isArray(hiveRows)) {
        for (const entry of hiveRows) {
            if (!entry || typeof entry !== 'object')
                continue;
            const [level, workSeconds, restSeconds, couponCost] = [entry.level, entry.worktime, entry.resttime, entry.coupon].map(Number);
            if ([level, workSeconds, restSeconds, couponCost].every(Number.isSafeInteger)
                && level > 0 && workSeconds > 0 && restSeconds >= 0 && couponCost >= 0) {
                hiveLevels.set(level, { workSeconds, restSeconds, couponCost });
            }
        }
    }
    const beeRows = extractCdataJson(xml, 'beeConfig')?.beeConfig;
    if (Array.isArray(beeRows)) {
        for (const entry of beeRows) {
            if (!entry || typeof entry !== 'object')
                continue;
            const level = Number(entry.level);
            const cost = Number(entry.honey);
            if (Number.isSafeInteger(level) && level > 0 && Number.isSafeInteger(cost) && cost >= 0)
                beeUpgradeCosts.set(level, cost);
        }
    }
    const stones = new Map();
    const deepSeaOres = [];
    const cropOrderIds = new Set();
    const cropWorkIds = new Set();
    const stallOrderFruits = new Map();
    const stallLimits = new Map();
    const stallExperienceTargets = new Map();
    const wp = extractCdataJson(xml, 'waterPool');
    const fishList = Array.isArray(wp?.fish_info) ? wp.fish_info : [];
    for (const item of fishList) {
        if (!item || typeof item !== 'object')
            continue;
        const rec = item;
        const id = Number(rec.id);
        if (!Number.isFinite(id) || id <= 0)
            continue;
        const buyPrice = Number(rec.price) || 0;
        const sellPrice = Number(rec.sale) || 0;
        const couponPrice = Number(rec.coupon_price) || 0;
        const name = String(rec.crop_name ?? rec.name ?? `成鱼#${id}`).trim();
        const unlockCoins = typeof rec.lock_money === 'number' || typeof rec.lock_money === 'string' ? Number(rec.lock_money) : NaN;
        const growth = String(rec.cycle ?? '').split(',').slice(0, 3).map(part => part.trim() ? Number(part) : NaN);
        const hours = growth[2] / 3600;
        // The desktop catalog multiplies and subtracts in signed 32-bit registers before division.
        const gross = Math.imul(Number(rec.output) || 0, sellPrice);
        const net = (gross - (couponPrice > 0 ? couponPrice : buyPrice)) | 0;
        fishes.set(id, {
            id,
            name: couponPrice > 0 ? `(点券)${name}` : name,
            level: Number(rec.lock_level) || 0,
            buyPrice,
            sellPrice,
            shopVisible: Number(rec.show) === 1,
            poolLevel: Number(rec.pool_lv) || 0,
            score: Number(rec.score) || 10,
            capacity: Number(rec.pool_size) || 0,
            couponPrice,
            unlockCoins: Number.isSafeInteger(unlockCoins) && unlockCoins >= 0 ? unlockCoins : undefined,
            unlockCrystals: typeof rec.lock_crystal === 'string' && /^\d+,\d+(?:\|\d+,\d+)*$/.test(rec.lock_crystal) ? rec.lock_crystal : undefined,
            farmVip: Number(rec.g_opt) === 1,
            moneyPerHour: hours > 0 ? net / hours : null,
            expPerHour: hours > 0 ? (Number(rec.exp) || 0) / hours : null,
            grossPerHour: hours > 0 ? gross / hours : undefined,
            stockVisible: Number(rec.show) > 0,
            composePieces: Number(rec.compose) || 0,
            rare: Number(rec.xiYou) === 1,
            growthSeconds: growth.every(Number.isFinite) ? growth : [],
            maturitySeconds: Number.isFinite(growth[2]) && growth[2] >= 0 ? growth[2] : undefined,
            bookSeries: Number.isSafeInteger(Number(rec.poolbook)) && Number(rec.poolbook) >= 0 ? Number(rec.poolbook) : undefined,
        });
    }
    const fishPoolRows = extractCdataJson(xml, 'fishPoolConfig')?.fishPoolConfig;
    if (Array.isArray(fishPoolRows)) {
        for (const row of fishPoolRows) {
            const level = Number(row?.level);
            const capacity = Number(row?.maxSize);
            if (!Number.isSafeInteger(level) || level <= 0 || !Number.isSafeInteger(capacity) || capacity <= 0)
                continue;
            const requiredFry = [];
            if (Array.isArray(row.levelup)) {
                for (const requirement of row.levelup) {
                    const id = Number(requirement?.itemid);
                    const quantity = Number(requirement?.itemnum);
                    if (fishes.has(id) && Number.isSafeInteger(quantity) && quantity > 0)
                        requiredFry.push({ id, quantity });
                }
            }
            fishPools.push({ level, capacity, requiredFry });
        }
    }
    const mussels = extractCdataJson(xml, 'pearlMussel')?.pearlMussel;
    if (Array.isArray(mussels)) {
        for (const row of mussels) {
            const level = Number(row?.lv);
            const requiredExperience = Number(row?.needExp);
            const upgradePearls = Number(row?.upCostZZ);
            if (Number.isSafeInteger(level) && level > 0 && Number.isSafeInteger(requiredExperience) && requiredExperience >= 0 &&
                Number.isSafeInteger(upgradePearls) && upgradePearls >= 0) {
                musselLevels.set(level, { requiredExperience, upgradePearls });
            }
        }
    }
    const fm = extractCdataJson(xml, 'formula', ranchIntegerReviver('id', 'itemid', 'num', 'buy_coupon', 'unlock_level', 'worktime'));
    const fmList = Array.isArray(fm?.formula) ? fm.formula : [];
    for (const item of fmList) {
        if (!item || typeof item !== 'object')
            continue;
        const rec = item;
        const id = ranchInventoryInt32(rec.id);
        if (id <= 0)
            continue;
        const materials = Array.isArray(rec.materials) ? rec.materials : [];
        const fruit = materials.flatMap((entry) => {
            if (!entry || typeof entry !== 'object')
                return [];
            const item = entry;
            const id = ranchInventoryInt32(item.itemid);
            const count = ranchInventoryInt32(item.num);
            if (id > 0)
                cropWorkIds.add(id);
            if (id <= 0 || count <= 0)
                return [];
            return [{ id, count }];
        });
        recipes.set(id, {
            id,
            level: ranchInventoryInt32(rec.unlock_level),
            desc: String(rec.desc ?? '').trim(),
            materialText: String(rec.desc ?? '').trim(),
            name: String(rec.name ?? `秘方#${id}`).trim(),
            sellPrice: 0,
            buyCoupon: ranchInventoryInt32(rec.buy_coupon),
            workSeconds: ranchInventoryInt32(rec.worktime),
            materials: fruit.length > 0 && fruit.length === materials.length ? fruit : undefined,
        });
    }
    const orderEntries = extractCdataJson(xml, 'orderCfg', ranchIntegerReviver('id', 'type', 'itemid'))?.orderCfg;
    if (Array.isArray(orderEntries)) {
        for (const [index, entry] of orderEntries.entries()) {
            if (!entry || typeof entry !== 'object')
                continue;
            const orderId = ranchInventoryInt32(entry.id);
            // 0x6db3b0 associates each product with the last matching non-fixed order tier.
            if (orderId !== 2 && orderId !== 4 && Array.isArray(entry.condition_product)) {
                for (const item of entry.condition_product) {
                    if (ranchInventoryInt32(item?.type) !== 81)
                        continue;
                    const recipe = recipes.get(ranchInventoryInt32(item?.itemid));
                    if (recipe)
                        recipe.orderLevel = orderId;
                }
            }
            const conditions = entry.condition_crop;
            if (!Array.isArray(conditions))
                continue;
            const fruits = [];
            for (const condition of conditions) {
                const item = condition;
                const id = ranchInventoryInt32(item?.itemid);
                if (ranchInventoryInt32(item?.type) === 5 && id > 0) {
                    cropOrderIds.add(id);
                    fruits.push(id);
                }
            }
            stallOrderFruits.set(index + 1, fruits);
        }
    }
    const stallEntries = extractCdataJson(xml, 'xiaotanLevelCfg')?.xiaotanLevelCfg;
    if (Array.isArray(stallEntries)) {
        for (const entry of stallEntries) {
            if (!entry || typeof entry !== 'object')
                continue;
            const level = Number(entry.level);
            const friend = Number(entry.friendTimes);
            const stranger = Number(entry.strangerTimes);
            const experienceTarget = Number(entry.coupon);
            if (!Number.isSafeInteger(level) || level <= 0)
                continue;
            if (Number.isSafeInteger(friend) && friend >= 0 && Number.isSafeInteger(stranger) && stranger >= 0) {
                stallLimits.set(level, { friend, stranger });
            }
            if (Number.isSafeInteger(experienceTarget) && experienceTarget > 0)
                stallExperienceTargets.set(level, experienceTarget);
        }
    }
    const sp = extractCdataJson(xml, 'squareProduct', ranchIntegerReviver('id', 'sale_coupon'));
    const spList = Array.isArray(sp?.squareProduct) ? sp.squareProduct : [];
    for (const item of spList) {
        if (!item || typeof item !== 'object')
            continue;
        const rec = item;
        const id = ranchInventoryInt32(rec.id);
        if (id <= 0)
            continue;
        const formula = recipes.get(id);
        recipes.set(id, {
            ...formula,
            productOnly: !formula || formula.productOnly === true,
            id,
            name: String(formula?.name || rec.name || `成品#${id}`).trim(),
            level: formula?.level ?? 0,
            sellPrice: ranchInventoryInt32(rec.sale_coupon),
            desc: String(rec.desc ?? formula?.desc ?? '').replace(/\r?\n/g, ' ').trim(),
        });
    }
    const areaByItem = new Map();
    const me = extractCdataJson(xml, 'marineExplore');
    const meList = Array.isArray(me?.marineExplore) ? me.marineExplore : [];
    for (const item of meList) {
        if (!item || typeof item !== 'object')
            continue;
        const rec = item;
        const areaName = String(rec.name ?? '').trim();
        if (!areaName)
            continue;
        for (let k = 1; k <= 6; k++) {
            const oid = Number(rec[`output${k}`]);
            if (Number.isFinite(oid) && oid > 0) {
                const arr = areaByItem.get(oid) ?? [];
                if (!arr.includes(areaName))
                    arr.push(areaName);
                areaByItem.set(oid, arr);
            }
        }
    }
    const vt = extractCdataJson(xml, 'virtual');
    const vtRaw = Array.isArray(vt?.virtual) ? vt.virtual : [];
    const flatVt = [];
    for (const entry of vtRaw) {
        if (Array.isArray(entry)) {
            for (const sub of entry) {
                if (sub && typeof sub === 'object')
                    flatVt.push(sub);
            }
        }
        else if (entry && typeof entry === 'object') {
            flatVt.push(entry);
        }
    }
    for (const rec of flatVt) {
        const id = Number(rec.id);
        if (!Number.isFinite(id) || id <= 0)
            continue;
        const desc = String(rec.desc ?? '').trim();
        const depthMatch = desc.match(/所需深度[：:]\s*([^\s；;]+)/);
        const areaMatch = desc.match(/产出途径[：:]\s*([^\r\n；;]+)/);
        const areas = areaByItem.get(id);
        // 0x6d9244–0x6d9427 takes ore IDs 1501 through 1550 in virtual-catalog order.
        if (id >= 1501 && id <= 1550 && depthMatch && areaMatch) {
            const minDepth = Number(depthMatch[1]);
            const oreAreas = [...areaMatch[1].matchAll(/海域\s*(\d+)/g)].map((match) => Number(match[1]));
            if (Number.isSafeInteger(minDepth) && minDepth > 0 && oreAreas.length > 0)
                deepSeaOres.push({ id, minDepth, areas: oreAreas });
        }
        stones.set(id, {
            id,
            name: String(rec.name ?? `矿石#${id}`).trim(),
            depth: depthMatch ? depthMatch[1] : '—',
            area: areas?.length ? areas.join(' / ') : (areaMatch ? areaMatch[1] : '深海探险'),
            desc,
        });
    }
    return { fishes, fishPools, musselLevels, gardenTools, couponTiers, recipes, workshopUpgradeCosts, stones, deepSeaOres, cropOrderIds, cropWorkIds, stallOrderFruits, stallLimits, stallExperienceTargets, hiveLevels, beeUpgradeCosts, magicGuardFruits, magicHeroNames, magicCrops, manaPoolLandCounts,
        wishStarEvent: parseHappyWeekendEvent(xml, 3), transportRefreshEvent: parseHappyWeekendEvent(xml, 4) };
}
/** Original pasture table names used by the Shark package. */
export function loadSharkPastureTables() {
    const { mcData, animals } = localXml();
    const rows = (name) => {
        const data = extractCdataJson(mcData ?? '', name);
        return Array.isArray(data) ? data : [];
    };
    const byLevel = (name) => {
        const indexed = [];
        for (const row of rows(name))
            indexed[Number(row.lv)] = row;
        return indexed;
    };
    return {
        animals: new Map(parseAnimals(animals ?? '', 'xml').map(row => [String(row.id), row])),
        seniorAnimal: rows('highAnimalsJSON'), flybird: rows('flybirdJSON'),
        flybirdtree: byLevel('flybirdTreeJSON'),
        // The Shark config exposes gameVIPJson in file order for positional lookup.
        gameVIPJson: rows('gameVIPJson'),
        handbook: rows('hbookCfgJSON'),
    };
}
