import { friendInWhiteList } from '../friendLists.js';
import { desktopRosterRestSeconds } from './modules/desktopFriendPacing.js';
import { confirmedExperienceWrite, experienceDay, experienceInteger } from './experience.js';
import { ranchFriendEnterLevel, ranchReplyPausesFriendRead, ranchRosterId, ranchSmallHandNeedsVisit, readRanchFriendHome, readRanchSmallHand } from './modules/ranchFriends.js';
import { nativeSmallHandFriends } from './modules/farmFriends.js';
import { FriendSmallHandJobs } from './modules/friendSmallHandJobs.js';
import { EMPTY_RANCH_BAD_INFO, ranchHelpSlots, readRanchBadInfo, readRanchHelpResult } from './modules/ranchHelp.js';
import { RanchSpriteGarden } from './modules/ranchSpriteGarden.js';
import { orderRanchCubs, ranchCubBalances, ranchPurchasedCubs, ranchShopAccount, ranchShopAnimalRows } from './modules/ranchShop.js';
import { ranchInventoryInt32, ranchInventoryInt64 } from './modules/ranchInventoryFields.js';
import { ranchActiveVipLevel, ranchGoldHouseCapacity, ranchOrdinaryVacancies, ranchStockCubs, stockRanchGoldHouse, stockRanchHouse, topRanchOffer } from './modules/ranchStock.js';
import { planRanchAtlasStock } from './modules/ranchAtlasStock.js';
import { runRanchHighFriends, runRanchHighHall } from './modules/ranchHighHall.js';
import { pickRanchResearchAnimal, ranchUpgradedHouseLevels, ranchHouseCanUpgrade, ranchResearchCode, ranchResearchHouses, ranchResearchLevel, ranchResearchSlots, ranchUpgradeLog, } from './modules/ranchResearch.js';
import { ranchAnimalPhase, ranchAnimalSerial, ranchFriendActiveAt, canPostRanchAnimal, canStealPastureProducts, clearRanchFriendHunger, friendPastureFeedQuantity, desktopFriendDetailRows, desktopRanchDay, desktopRanchFriendPostCandidate, friendReadTime, pastureStealBlocked, ranchHunterName, ranchHunterStrikeTime, ranchServerTimestampDay, ranchFriendActivityUntil, ranchFriendDormancy, ranchFriendDue, ranchFriendListTiming, ranchFriendRevisit, ranchFriendRevisitDue, ranchHasProducts, ranchFriendGrassResult, ranchHomeGrass, ranchGrassAmount, ranchGrassFeedResult, ranchGrassInBag, ranchGrassPurchaseMessage, ranchHarvestedSpecies, ranchObservedProducts, ranchOwnAnimals, ranchPastureReadAt, ranchPostPrediction, DESKTOP_RANCH_CACHE_PREFIX, ranchFriendSignature, ranchProductRecoveryMessage, readCachedRanchFriend, readPasturePost, readPastureSteal, refreshCachedRanchFriendGrass, shouldRetryPastureSteal, } from './modules/ranchProducts.js';
import { ranchProductSaleIds, ranchSaleQuantities, readRanchStorage, sellRanchStorage, withRanchStorage } from './modules/ranchStorage.js';
import { RANCH_TRAINING_CUB } from './modules/ranchTraining.js';
import { ranchBagRows, ranchCubStock, readRanchCubs, sellRanchCubs } from './modules/ranchCubBag.js';
function hasFriendRead(row) {
    if (!row)
        return false;
    if (!row.signature.startsWith(DESKTOP_RANCH_CACHE_PREFIX))
        return row.observedAt !== 0;
    return desktopRanchDay(row.observedAt) !== 0 || desktopRanchDay(friendReadTime(row)) !== 0;
}
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const num = (v) => {
    const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
    return Number.isFinite(n) ? n : 0;
};
function replyMsg(r) {
    if (r.data && typeof r.data === 'object') {
        const rec = r.data;
        const msg = rec.direction ?? rec.errorContent ?? rec.__errmsg__ ?? rec.msg;
        if (typeof msg === 'string' && msg.trim()) {
            return msg.replace(/<[^>]+>/g, '').replace(/\s+/g, ' ').trim();
        }
        if (num(rec.code) === 1 || num(rec.ecode) === 0)
            return '成功';
    }
    return r.ok ? '成功' : r.message;
}
function isReplyOk(r) {
    if (!r.ok || r.authExpired)
        return false;
    if (r.data && typeof r.data === 'object') {
        const rec = r.data;
        if ('ecode' in rec && num(rec.ecode) !== 0)
            return false;
        if ('code' in rec && num(rec.code) === 0)
            return false;
    }
    return true;
}
export class RanchEngine {
    spriteGarden = new RanchSpriteGarden();
    lastFriendScanAt = 0;
    friendStartupRequest;
    friendStartupDone = false;
    initialFriendHand;
    initialFriendSweepDone = false;
    friendActor = '';
    friendObservations = new Map();
    friendGuards = new Map();
    friendBadInfo = new Map();
    friendNestLevels = new Map();
    friendHunterName(uid) {
        return this.friendGuards.get(uid)?.name ?? '';
    }
    friendCleanupCounts(uid) {
        return this.friendBadInfo.get(uid);
    }
    loadedDesktopFriendRows(uid) {
        const observed = this.friendObservations.get(uid);
        return observed && desktopFriendDetailRows(this.currentFriendRows(observed).signature, false, true);
    }
    fedFriendRows = new Map();
    pendingFarmWakes = new Set();
    dormantFriendPastures = new Set();
    armedFriendClocks = new Set();
    friendDisplayRereads = new Set();
    friendCacheLoaded = false;
    friendImportRevision;
    friendBatch;
    smallHandJobs = new FriendSmallHandJobs();
    friendStealBlockedAt = new Map();
    friendStealWaitActive(uid, ctx) {
        const blockedAt = this.friendStealBlockedAt.get(uid);
        if (blockedAt === undefined)
            return false;
        const now = (ctx.friendClockSeconds ?? ctx.nowSec)();
        return Math.trunc(Math.abs(desktopRanchDay(now) - desktopRanchDay(blockedAt)) * 1440) <= 5;
    }
    notFriendUids = new Set();
    friendReads = new Map();
    friendDetailHomes = new Map();
    friendReadActor = '';
    friendReadDay = '';
    friendHelpDay = '';
    friendHelpWithoutReward = { 1: new Set(), 2: new Set() };
    exhaustedFriendHelp = new Set();
    helpLimitsLoaded = false;
    ownHelpSnapshot;
    ownBadInfo = EMPTY_RANCH_BAD_INFO;
    ownBadInfoByHome = new WeakMap();
    ownProductSnapshot;
    ownHomeReadAt = new WeakMap();
    ownProductsSince;
    grassBlockedSnapshot;
    bagGrass = 0;
    observedGrassReplies = new WeakSet();
    applyFriendGrassReply(reply, uid, nick) {
        const result = ranchFriendGrassResult(reply, nick, this.bagGrass);
        // A confirmed feed returns the quantity added, not the current trough balance.
        if (result?.success)
            this.invalidateFriendDetail(uid);
        const observed = this.friendObservations.get(uid);
        if (result && observed) {
            const cleared = clearRanchFriendHunger(observed.signature);
            if (cleared)
                this.fedFriendRows.set(uid, { source: observed.signature, ...cleared });
        }
        return result;
    }
    currentFriendRows(row) {
        const fed = this.fedFriendRows.get(row.uid);
        return fed?.source === row.signature
            ? { ...row, signature: fed.signature, feedQuantity: Math.min(fed.feedQuantity, row.feedQuantity) } : row;
    }
    friendNestKnown(uid) {
        return (this.friendNestLevels.get(uid) ?? 0) !== 0;
    }
    invalidateFriendDetail(uid) {
        // 0x75ff59 displays the loaded record at a nonzero nest level, including after an unsuccessful Enter.
        if (!this.friendNestKnown(uid))
            this.friendDetailHomes.delete(uid);
    }
    currentFriendDetailHome(uid) {
        const detail = this.friendDetailHomes.get(uid);
        if (!detail)
            return;
        const observed = this.friendObservations.get(uid);
        if (!observed)
            return detail.home;
        const { signature } = this.currentFriendRows(observed);
        if (signature === detail.signature)
            return detail.home;
        const rows = readCachedRanchFriend(signature);
        return { ...detail.home, animal: rows?.animals };
    }
    rememberBagGrass(reply, rows) {
        // The worker observes the reply before the waiting refill resumes. Apply each reply only once.
        if (!this.observedGrassReplies.has(reply)) {
            this.bagGrass = ranchGrassInBag(rows) ?? this.bagGrass;
            this.observedGrassReplies.add(reply);
        }
        return this.bagGrass;
    }
    resetPastureSession() {
        this.friendActor = '';
        this.friendBatch = undefined;
        this.friendStartupRequest = undefined;
        this.friendStartupDone = false;
        this.initialFriendHand = undefined;
        this.initialFriendSweepDone = false;
        this.friendReadActor = '';
        this.friendReadDay = '';
        this.friendReads.clear();
        this.friendDetailHomes.clear();
        this.friendObservations.clear();
        this.friendGuards.clear();
        this.friendBadInfo.clear();
        this.friendNestLevels.clear();
        this.fedFriendRows.clear();
        this.pendingFarmWakes.clear();
        this.dormantFriendPastures.clear();
        this.armedFriendClocks.clear();
        this.friendDisplayRereads.clear();
        this.friendCacheLoaded = false;
        this.ownHelpSnapshot = undefined;
        this.ownBadInfo = EMPTY_RANCH_BAD_INFO;
        this.ownBadInfoByHome = new WeakMap();
        this.ownProductSnapshot = undefined;
        this.ownHomeReadAt = new WeakMap();
        this.ownProductsSince = undefined;
        this.grassBlockedSnapshot = undefined;
        this.bagGrass = 0;
        this.observedGrassReplies = new WeakSet();
        this.spriteGarden.reset();
    }
    rememberOwnHome(pasture, now) {
        this.ownHomeReadAt.set(pasture, now);
        this.rememberOwnBadInfo(pasture);
        this.rememberOwnPastureProducts(pasture, now);
    }
    rememberOwnBadInfo(pasture) {
        const known = this.ownBadInfoByHome.get(pasture);
        if (known)
            return known;
        const counts = readRanchBadInfo(pasture.badinfo, this.ownBadInfo);
        this.ownBadInfoByHome.set(pasture, counts);
        this.ownBadInfo = counts;
        return counts;
    }
    rememberOwnPastureProducts(pasture, now) {
        if (pasture === this.ownProductSnapshot || !Array.isArray(pasture.animal))
            return;
        this.ownProductSnapshot = pasture;
        const animals = ranchOwnAnimals(pasture);
        if (!animals.some(ranchHasProducts))
            this.ownProductsSince = undefined;
        else if (ranchObservedProducts(pasture, animals))
            this.ownProductsSince ??= now;
    }
    ownGrassBlocked(pasture) {
        return Boolean(pasture && (this.grassBlockedSnapshot === pasture || (ranchGrassAmount(ranchHomeGrass(pasture)) ?? 5) < 5));
    }
    /** 0x6a66b8 reads the bag and may make one new add attempt after purchase. */
    async refillOwnGrass(ctx, pasture, check) {
        const { cgi, ranch, uId } = ctx;
        let submitted = false;
        let purchaseUnconfirmed = false;
        for (let attempt = 0; attempt < 2; attempt++) {
            if (ctx.active?.() === false)
                return 'stop';
            const hay = ranchGrassAmount(ranchHomeGrass(pasture));
            // Hay is signed Int32, so conversion of even a wide Int64 threshold preserves the ordering.
            if (hay === undefined || hay > Number(ranch.autoBuyFoodLow))
                break;
            const bag = await cgi.getPasturePackage();
            if (!check(bag, false))
                return 'auth';
            if (bag.banUntil || bag.freqCooldownUntil || ctx.active?.() === false)
                return 'stop';
            const rows = ranchBagRows(bag);
            if (!rows)
                break;
            const stock = this.rememberBagGrass(bag, rows);
            const vip = ranchActiveVipLevel(pasture, ctx.nowSec());
            const capacity = vip > 0 ? (ctx.gamedata.ranchVipGrassCapacity?.(vip) ?? 0) : 1000;
            const missing = (capacity - hay) | 0;
            const amount = ranch.autoBuy ? missing : Math.min(missing, stock);
            if (amount <= 0 || (purchaseUnconfirmed && stock < amount))
                break;
            if (this.ownGrassBlocked(pasture))
                this.grassBlockedSnapshot = pasture;
            const reply = await cgi.mcFeedFood(amount, uId);
            submitted = true;
            if (!check(reply, false))
                return 'auth';
            if (reply.banUntil || reply.freqCooldownUntil || ctx.active?.() === false)
                return 'stop';
            const result = ranchGrassFeedResult(reply);
            if (result?.total !== undefined) {
                pasture.animalFood = result.total;
                ctx.onOwnGrassTotal?.(pasture, result.total);
            }
            if (result?.added !== undefined && result.added > 0) {
                ctx.noteAction('添加牧草');
                ctx.log('ranch', `添加牧草+${result.addedText}`);
                break;
            }
            if (!result?.rejected)
                break;
            ctx.log('ranch', `添加牧草失败：${result.errorText}`);
            if (!ranch.autoBuy) {
                this.grassBlockedSnapshot = pasture;
                break;
            }
            const user = pasture.user;
            const money = ranchInventoryInt64(user?.money ?? pasture['user.money'] ?? pasture.money);
            if (money > 0n && money < BigInt(Math.imul(60, amount))) {
                ctx.onStrike('当前金钱不足以购买牧草');
                return 'stop';
            }
            if (stock >= amount)
                continue;
            for (let purchaseAmount = amount;; purchaseAmount = 1000) {
                const buy = await cgi.mcBuyFood(purchaseAmount, uId);
                if (!check(buy, false))
                    return 'auth';
                if (buy.banUntil || buy.freqCooldownUntil || ctx.active?.() === false)
                    return 'stop';
                const message = ranchGrassPurchaseMessage(buy);
                purchaseUnconfirmed = message === undefined;
                if (!purchaseUnconfirmed)
                    ctx.noteAction('购买牧草');
                if (message)
                    ctx.log('ranch', message);
                if (buy.raw.includes('金币不够')) {
                    ctx.onStrike('购买牧草失败，金币不足');
                    return 'stop';
                }
                if (purchaseAmount <= 1000 || !buy.raw.includes('请求参数错误'))
                    break;
            }
        }
        return submitted ? 'submitted' : 'idle';
    }
    recordPasturePost(ctx, reply, name, own = false) {
        const result = readPasturePost(reply);
        if (!result)
            return;
        const pasture = name ? `在 【${name}】 的牧场` : own ? '自家牧场' : '好友牧场';
        ctx.noteAction(own ? '牧场赶产' : `帮${name}赶产`);
        if (!result.animals)
            ctx.log('ranch', `${pasture} 一键抓取`);
        const reward = own ? 5 : 2;
        let remaining = result.experience;
        for (const id of result.animals ?? []) {
            remaining = (remaining - reward) | 0;
            const name = ctx.gamedata.animal(id)?.name ?? `动物#${id}`;
            ctx.log('ranch', `${pasture} 赶 [${name}] 生产${remaining >= 0 ? ` 经验+${reward}` : ''}`);
        }
        return result;
    }
    /** 0x6e4087 tracks distinct friends that gave no reward for the current help type. */
    recordFriendHelp(ctx, type, uid, positiveCount, reward) {
        const target = ranchRosterId(uid);
        if (!target || target === ranchRosterId(ctx.uId))
            return;
        // Midnight may pass while the cleanup request is in flight.
        this.prepareHelpSession(ctx);
        const candidates = this.friendHelpWithoutReward[type];
        if (reward !== 0 || !positiveCount)
            candidates.clear();
        else
            candidates.add(target);
        if (candidates.size >= 4 && !this.exhaustedFriendHelp.has(type)) {
            this.exhaustedFriendHelp.add(type);
            this.saveHelpLimits(ctx);
            ctx.log('ranch', type === 1 ? '今日打蚊子已达上限' : '今日收集便便已达上限');
        }
    }
    saveHelpLimits(ctx) {
        ctx.saveHelpLimits?.({
            uid: ctx.uId, day: this.friendHelpDay,
            mosquitoFull: this.exhaustedFriendHelp.has(1), poopFull: this.exhaustedFriendHelp.has(2),
        });
    }
    /** 0x7627b0 and 0x6b9c6c reopen help and training detection without clearing today's totals. */
    resetHelpDetection(ctx, clearNotFriends = false) {
        this.prepareHelpSession(ctx);
        this.exhaustedFriendHelp.clear();
        this.friendHelpWithoutReward[1].clear();
        if (clearNotFriends) {
            this.notFriendUids.clear();
            this.reopenFriendReads();
        }
        this.saveHelpLimits(ctx);
    }
    async runPastureHelp(ctx, counts, check, friend) {
        const { mosquito, poop } = counts;
        const uid = friend?.uid ?? ctx.uId;
        const pasture = friend ? `【${friend.nick}】的牧场` : '我的牧场';
        let actions = 0;
        for (const [type, count] of [[1, mosquito], [2, poop]]) {
            if (!count)
                continue;
            this.prepareHelpSession(ctx);
            if (this.exhaustedFriendHelp.has(type))
                continue;
            for (const [pos, quantity] of ranchHelpSlots(type, count)) {
                const reply = await ctx.cgi.mcHelpPasture(type, uid, ctx.uId, pos, quantity);
                if (!check(reply))
                    return { actions, stopped: 'auth' };
                if (reply.banUntil || reply.freqCooldownUntil)
                    return { actions, stopped: 'cooldown' };
                if (friend && ranchReplyPausesFriendRead(reply))
                    this.pauseFriendReads(ctx, friend, '清理');
                const result = readRanchHelpResult(type, reply);
                if (result) {
                    if (friend)
                        this.recordFriendHelp(ctx, type, uid, result.positiveCount, result.reward);
                    if (result.positiveCount || result.reward > 0) {
                        actions++;
                        const label = type === 1 ? '打蚊子' : '收便便';
                        ctx.noteAction(friend ? `帮${friend.nick}${label}` : label);
                    }
                    if ((type === 1 ? result.reward : result.money) > 0) {
                        ctx.log('ranch', type === 1
                            ? `${pasture}打蚊子 ${result.count} 只，经验 +${result.reward}`
                            : `${pasture}收便便 ${result.reward} 份，金币 +${result.money}`);
                    }
                }
                if (!friend)
                    await sleep(140);
            }
        }
        // 0x69b779–0x69b780 clears both counters after a completed cleanup pass.
        if (friend) {
            if (this.friendBadInfo.get(uid) === counts)
                this.friendBadInfo.set(uid, EMPTY_RANCH_BAD_INFO);
        }
        else if (this.ownBadInfo === counts)
            this.ownBadInfo = EMPTY_RANCH_BAD_INFO;
        return { actions };
    }
    async runOwnStock(ctx, pasture, cubs, check, vacancies, dispatch) {
        const account = ranchShopAccount(pasture);
        const yellow = () => ctx.purchaseYellow?.() ?? (account.yellow === true);
        const balances = ranchCubBalances(pasture);
        let gold = balances.gold ?? 0n;
        let catalog;
        let stopped;
        let changed = false;
        let atlasAttempted = false;
        const checkReply = (reply, allowStrike = true) => {
            if (!check(reply, allowStrike))
                stopped = 'auth';
            else if (reply.banUntil || reply.freqCooldownUntil)
                stopped = 'cooldown';
            return !stopped;
        };
        const loadCatalog = async () => {
            const gamedata = ctx.gamedata;
            if (!gamedata.animals?.length)
                return;
            catalog ??= ctx.cgi.getAnimals().then((reply) => checkReply(reply) && reply.ok
                ? ranchShopAnimalRows(gamedata, reply.data, Number.MAX_SAFE_INTEGER, true, ctx.animalsOnSale?.() ?? ctx.nowSec(), undefined, true) : undefined);
            return catalog;
        };
        const currentLevel = () => ctx.currentLevel?.() ?? account.level;
        const eligiblePurchase = (offer) => {
            const level = currentLevel();
            return level !== undefined && offer.level <= level && (!offer.yellow || yellow()) && offer.goldPrice <= gold;
        };
        const loadOffers = async () => {
            if (currentLevel() === undefined)
                return;
            return (await loadCatalog())?.filter(eligiblePurchase);
        };
        const raise = async (cub, label) => {
            if (stopped)
                return false;
            const r = await ctx.cgi.mcRaiseCub(cub.id, 1, ctx.uId);
            if (!checkReply(r) || !confirmedExperienceWrite(r))
                return false;
            changed = true;
            ctx.noteAction(`放养${label}:${cub.name}`);
            ctx.log('ranch', `${label}内放养 [${cub.name}] ×1：${replyMsg(r)}`);
            return true;
        };
        const buy = async (offer, count, label) => {
            if (stopped || ctx.active?.() === false || (offer.yellow && !yellow()))
                return false;
            const { requested, reply: r } = await orderRanchCubs(ctx.cgi, offer, count, () => ctx.active?.() !== false, {
                balance: () => ({ coins: ctx.purchaseCoins ? ctx.purchaseCoins() : balances.coins,
                    gold: balances.gold === undefined ? undefined : gold }),
                recover: reason => ctx.onStrike(reason),
            });
            if (ctx.active?.() === false || !checkReply(r, false))
                return false;
            const number = ranchPurchasedCubs(r, requested);
            if (!number)
                return false;
            changed = true;
            gold -= BigInt(offer.goldPrice) * BigInt(number);
            ctx.noteAction(`购入${label}:${offer.name}`);
            ctx.log('ranch', `${label}补栏购入 [${offer.name}] ×${number}`);
            return true;
        };
        await withRanchStorage(ctx.cgi, async () => {
            const rc = ctx.ranch;
            if (rc.mcBookAnimal && ctx.ranchAtlasProgress && ctx.gamedata.animals?.length && (vacancies.wo > 0 || vacancies.pe > 0)) {
                const offers = new Map((await loadCatalog() ?? []).map((offer) => [offer.id, offer]));
                if (stopped)
                    return;
                const bag = new Map(cubs.map((cub) => [cub.id, cub]));
                const active = new Set(ranchOwnAnimals(pasture).map((row) => ranchInventoryInt32(row.cId)));
                const hasUsableCub = (id) => (bag.get(id)?.num ?? 0) > 0
                    && (!ctx.cubLocked?.('raise', id) || offers.has(id));
                const candidates = planRanchAtlasStock({
                    animals: ctx.gamedata.animals, series: ctx.gamedata.animalBookSeries?.() ?? new Map(),
                    seriesDeficit: ctx.ranchAtlasSeriesDeficit,
                    progress: ctx.ranchAtlasProgress, free: dispatch.atlasFree, threeStars: rc.lightAllAnimals,
                    canStock: ({ id }) => {
                        if (active.has(id) || dispatch.atlasTouched.has(id))
                            return false;
                        if (hasUsableCub(id))
                            return true;
                        const offer = offers.get(id);
                        return !!offer && !offer.goldDiamond && offer.couponPrice <= 0 && eligiblePurchase(offer);
                    },
                });
                for (const house of ['wo', 'pe']) {
                    if (stopped)
                        break;
                    let free = vacancies[house];
                    const label = house === 'wo' ? '图鉴窝' : '图鉴棚';
                    for (const id of candidates[house]) {
                        if (free <= 0)
                            break;
                        const cub = bag.get(id);
                        if (!cub || !hasUsableCub(id))
                            continue;
                        atlasAttempted = true;
                        dispatch.markAttempted(house);
                        dispatch.atlasTouched.add(id);
                        if (!await raise(cub, label)) {
                            free = 0;
                            break;
                        }
                        cub.num--;
                        free--;
                    }
                    for (const id of candidates[house]) {
                        if (free <= 0 || stopped)
                            break;
                        const offer = offers.get(id);
                        if (!offer || (offer.yellow && !yellow()))
                            continue;
                        atlasAttempted = true;
                        dispatch.markAttempted(house);
                        dispatch.atlasTouched.add(id);
                        if (!await buy(offer, 1, label))
                            break;
                        free--;
                    }
                }
                if (atlasAttempted || stopped)
                    return;
            }
            const houses = [
                { house: 'wo', lane: 'goldWo', label: '金钻窝', free: vacancies.goldWo },
                { house: 'pe', lane: 'goldPe', label: '金钻棚', free: vacancies.goldPe },
                { house: 'wo', lane: 'wo', label: '窝', mode: rc.woSelect, id: rc.woAnimalId, free: vacancies.wo },
                { house: 'pe', lane: 'pe', label: '棚', mode: rc.peSelect, id: rc.peAnimalId, free: vacancies.pe },
            ];
            for (const entry of houses) {
                if (stopped)
                    break;
                const { house, label, free } = entry;
                if (free <= 0)
                    continue;
                dispatch.markAttempted(entry.lane);
                const ordinary = 'mode' in entry;
                const stock = {
                    house, free, cubs, loadOffers, locked: ctx.cubLocked,
                    raise: (cub) => raise(cub, label),
                    buy: async (offer, count) => { await buy(offer, count, label); },
                };
                if (ordinary)
                    await stockRanchHouse({ ...stock, mode: entry.mode, selectedId: entry.id });
                else
                    await stockRanchGoldHouse(stock);
            }
        });
        return stopped ?? (atlasAttempted ? 'atlas' : changed ? 'changed' : undefined);
    }
    resetCooldowns({ friendScan = true } = {}) {
        if (friendScan)
            this.lastFriendScanAt = 0;
    }
    async runOwnResearch(ctx, pasture, check, shortage) {
        const rc = ctx.ranch;
        const started = new Set();
        const collected = new Set();
        const clock = ctx.friendClockSeconds ?? ctx.nowSec;
        // 0x6A8AE4 exits on the first finished slot, then Enter at 0x6A5761 refreshes before continuing.
        refresh: for (;;) {
            for (const house of ranchResearchHouses) {
                const level = ranchResearchLevel(pasture, house);
                if (level === undefined || level <= 8)
                    continue;
                const enabled = house.key === 'wo' ? rc.woResearch : rc.peResearch;
                const target = house.key === 'wo' ? rc.woResearchTarget : rc.peResearchTarget;
                for (const slot of ranchResearchSlots(pasture, house)) {
                    const { ordinal: index, animalId, endTime } = slot;
                    if (index >= level - 8)
                        break;
                    const key = `${house.target}:${index}`;
                    if (animalId !== 0 && ranchServerTimestampDay(endTime) <= desktopRanchDay(clock())) {
                        const pending = `${key}:${animalId}:${endTime}`;
                        if (collected.has(pending))
                            return null;
                        collected.add(pending);
                        const reply = await ctx.cgi.callMCOnce('MCReSearch', { aid: 0, target: house.target, action: 1, index });
                        if (!check(reply, false))
                            return 'auth';
                        if (reply.banUntil || reply.freqCooldownUntil)
                            return null;
                        if (reply.ok && ranchResearchCode(reply) === 0n) {
                            ctx.noteAction(`收获${house.label}科研`);
                            ctx.log('ranch', `收获所有${house.label}内科研动物`);
                        }
                        const fresh = await ctx.refreshOwnPastureAfterHarvest?.();
                        if (!fresh)
                            return null;
                        pasture = fresh;
                        continue refresh;
                    }
                    if (animalId !== 0 || !enabled || ctx.researchPaused?.() || started.has(key))
                        continue;
                    const animal = pickRanchResearchAnimal(target, house, level, ctx.gamedata.animals ?? [], (id) => ctx.gamedata.animal(id), ctx.ranchResearchHasThreeStars);
                    if (!animal)
                        continue;
                    started.add(key);
                    const reply = await ctx.cgi.callMCOnce('MCReSearch', { aid: animal.id, target: house.target, action: 0, index });
                    if (!check(reply, false))
                        return 'auth';
                    if (reply.banUntil || reply.freqCooldownUntil)
                        return null;
                    const ecode = ranchResearchCode(reply);
                    if (ecode === -11007n) {
                        ctx.log('ranch', `科研 [${animal.name}] 失败：金币不够`);
                        shortage();
                        continue;
                    }
                    if (reply.ok && ecode === 0n) {
                        ctx.noteAction(`开始${house.label}科研`);
                        ctx.log('ranch', `开始科研 [${animal.name}]`);
                    }
                }
            }
            return pasture;
        }
    }
    /** 0x6A6FA4 runs on login, the early-day dispatch and confirmation of pasture settings. */
    async runHouseUpgrades(ctx, pasture, check) {
        const rc = ctx.ranch;
        const levels = ranchResearchHouses.map((house) => ranchResearchLevel(pasture, house));
        if (levels.every((level) => level === 13))
            return true;
        let attemptedUpgrade = false;
        for (const house of ranchResearchHouses) {
            const level = levels[house.target];
            const upgrade = house.key === 'wo' ? rc.upWo : rc.upPe;
            const upgradeResearch = house.key === 'wo' ? rc.upWoKy : rc.upPeKy;
            if (level === undefined || (!upgradeResearch && !(upgrade && level < 8)))
                continue;
            const quote = await ctx.cgi.callMC('CheckWoPe', { type: house.type, act: 'query', level });
            if (!check(quote))
                return false;
            const account = ctx.currentAccount();
            if (!ranchHouseCanUpgrade(quote, account.level, account.money))
                continue;
            attemptedUpgrade = true;
            const reply = await ctx.cgi.mcUpgradeHouse(house.type, ctx.uId);
            if (!check(reply))
                return false;
            const upgraded = ranchUpgradedHouseLevels(reply);
            if (upgraded) {
                levels[0] = upgraded.wo;
                levels[1] = upgraded.pe;
                ctx.noteAction(`升级${house.label}`);
                ctx.log('ranch', ranchUpgradeLog(reply, house));
            }
        }
        if (attemptedUpgrade)
            await ctx.refreshOwnPastureAfterHarvest?.();
        return true;
    }
    async runHighHall(ctx, check) {
        const home = ctx.rawHighAnimals;
        if (!home)
            return true;
        const hallContext = {
            cgi: ctx.cgi, now: ctx.friendClockSeconds ?? ctx.nowSec, animal: (aid) => ctx.gamedata.highAnimal?.(aid),
            check: (reply) => check(reply) && !reply.banUntil && !reply.freqCooldownUntil,
            checkPurchase: (reply) => check(reply, false) && !reply.banUntil && !reply.freqCooldownUntil,
            note: (action, message) => { ctx.noteAction(action); ctx.log('ranch', message); },
            refresh: ctx.refreshOwnRanchHigh, currentOwnHall: ctx.currentOwnRanchHigh, vipLimits: ctx.ranchHighVipLimits,
        };
        let paused = false;
        const run = async (pauseForFeed) => {
            const current = ctx.currentOwnRanchHigh ? ctx.currentOwnRanchHigh() : home;
            if (!current)
                return false;
            return runRanchHighHall({ ...hallContext, pauseForFeed: () => {
                    paused = true;
                    pauseForFeed?.();
                } }, current, ctx.ranch);
        };
        if (!await (ctx.withHighHallWork ? ctx.withHighHallWork(run) : run()) || paused)
            return false;
        return runRanchHighFriends(hallContext, home, ctx.friends, ({ qq, uid }) => !ctx.ranch.mcWhiteNoHelp || !friendInWhiteList(ctx.whiteList, qq, uid));
    }
    /** 独立快速自动出售（牧场副产品 & 幼崽），配置保存或每轮优先执行 */
    async runAutoSale(ctx) {
        const rc = ctx.ranch;
        if (!rc.mcAutoSale && !rc.mcAutoCubSale)
            return true;
        const check = (r) => {
            if (r.authExpired) {
                ctx.onAuthExpired(r.message);
                return false;
            }
            return true;
        };
        if (rc.mcAutoSale) {
            // 0x6ad7f5–0x6ad858 requires MC.Sale[cId] = 1 and sells only the amount above MCKeepLow.
            if (!await withRanchStorage(ctx.cgi, async () => {
                if (ctx.active && !ctx.active())
                    return false;
                const allowed = ranchProductSaleIds(rc.mcSaleProductIds);
                if (!allowed.size)
                    return true;
                // 0x6ad765 starts with the product rows already held by the pasture.
                let rows = ctx.productSnapshot?.();
                if (!rows) {
                    const reply = await ctx.cgi.getPastureRepertory(true);
                    if (ctx.active?.() === false || !check(reply))
                        return false;
                    if (!reply.ok || reply.banUntil || reply.freqCooldownUntil || !Array.isArray(reply.data))
                        return true;
                    rows = ctx.productSnapshot ? ctx.productSnapshot() : readRanchStorage(reply, (id) => ctx.gamedata.animal(id));
                    if (!rows)
                        return true;
                }
                const keep = rc.mcAutoSaleKeep;
                const requested = ranchSaleQuantities(rows, allowed, keep);
                if (!requested.length)
                    return true;
                const sale = await sellRanchStorage(ctx.cgi, ctx.uId, rows, requested, {
                    active: ctx.active, onLocked: ctx.onProductSaleLocked, nativeSale: true,
                    productName: id => rows.find(row => row.id === id)?.name,
                    logSale: message => ctx.log('ranch', message),
                });
                if (ctx.active && !ctx.active())
                    return false;
                if (sale.confirmed)
                    ctx.log('ranch', `自动出售副产品：已确认 ${sale.confirmed} 项，保留 ${keep} 个`);
                if (sale.stopped) {
                    check(sale.stopped);
                    return false;
                }
                return check(await ctx.cgi.getPastureRepertory(true));
            }))
                return false;
        }
        if (rc.mcAutoCubSale) {
            // 0x6adbeb looks up the species in MC.CubSale before submitting the excess above MCCubKeepLow.
            const allowed = ranchProductSaleIds(rc.mcCubSaleIds);
            if (allowed.size && !await withRanchStorage(ctx.cgi, async () => {
                if (ctx.active?.() === false)
                    return false;
                // 0x6adb4e reads the current pasture inventory after entering the sale task.
                let bag = ctx.cubBagSnapshot?.();
                if (!bag) {
                    const reply = await ctx.cgi.getPasturePackage();
                    if (ctx.active?.() === false || !check(reply))
                        return false;
                    if (!reply.ok || reply.banUntil || reply.freqCooldownUntil || !Array.isArray(reply.data))
                        return true;
                    bag = ctx.cubBagSnapshot ? ctx.cubBagSnapshot() : ranchBagRows(reply);
                    if (!bag)
                        return true;
                }
                const rows = readRanchCubs(bag, (id) => ctx.gamedata.animal(id));
                const keep = rc.mcAutoCubSaleKeep;
                const requested = ranchSaleQuantities(rows, allowed, keep);
                if (!requested.length)
                    return true;
                const sale = await sellRanchCubs(ctx.cgi, undefined, requested, {
                    locked: ctx.cubLocked, active: ctx.active, nativeSale: true, logSale: message => ctx.log('ranch', message),
                });
                if (ctx.active?.() === false)
                    return false;
                if (sale.confirmed)
                    ctx.log('ranch', `自动出售幼崽：已确认 ${sale.confirmed} 项，保留 ${keep} 只`);
                if (sale.stopped) {
                    check(sale.stopped);
                    return false;
                }
                return check(await ctx.cgi.getPasturePackage());
            }))
                return false;
        }
        return true;
    }
    prepareFriendActor(uid) {
        if (this.friendActor === uid)
            return;
        if (this.friendActor) {
            this.ownBadInfo = EMPTY_RANCH_BAD_INFO;
            this.ownBadInfoByHome = new WeakMap();
        }
        this.friendActor = uid;
        this.friendStartupRequest = undefined;
        this.friendStartupDone = false;
        this.initialFriendHand = undefined;
        this.initialFriendSweepDone = false;
        this.lastFriendScanAt = 0;
        this.friendHelpDay = '';
        this.ownHelpSnapshot = undefined;
        this.friendHelpWithoutReward[2].clear();
        this.friendObservations.clear();
        this.friendDetailHomes.clear();
        this.friendGuards.clear();
        this.friendBadInfo.clear();
        this.friendNestLevels.clear();
        this.fedFriendRows.clear();
        this.pendingFarmWakes.clear();
        this.dormantFriendPastures.clear();
        this.armedFriendClocks.clear();
        this.friendDisplayRereads.clear();
        this.friendCacheLoaded = false;
        this.friendStealBlockedAt.clear();
    }
    prepareHelpSession(ctx) {
        this.syncFriendReads(ctx);
        this.prepareFriendActor(ctx.uId);
        const friendDay = experienceDay(ctx.nowSec());
        if (this.friendHelpDay !== friendDay) {
            this.friendHelpDay = friendDay;
            // 0x75b4a3 resets both limits but clears only the mosquito UID table.
            this.friendHelpWithoutReward[1].clear();
            this.exhaustedFriendHelp.clear();
            this.notFriendUids.clear();
            this.helpLimitsLoaded = false;
        }
        // The command-line importer can install today's limits after the first check.
        if (!this.helpLimitsLoaded) {
            const saved = ctx.loadHelpLimits?.();
            if (saved?.uid === ctx.uId && saved.day === friendDay) {
                if (saved.mosquitoFull === true)
                    this.exhaustedFriendHelp.add(1);
                if (saved.poopFull === true)
                    this.exhaustedFriendHelp.add(2);
                this.helpLimitsLoaded = true;
            }
        }
    }
    reopenFriendReads() {
        for (const read of this.friendReads.values())
            read.paused = false;
    }
    pauseFriendReads(ctx, friend, action) {
        this.syncFriendReads(ctx);
        const read = this.friendReads.get(friend.uid) ?? { failures: 0, paused: false, pending: false };
        if (!read.paused)
            ctx.log('ranch', `【${friend.nick}】牧场${action}提示好友列表异常，已暂停读取该好友`);
        read.paused = true;
        this.friendReads.set(friend.uid, read);
    }
    syncFriendReads(ctx) {
        const day = experienceDay(ctx.nowSec());
        if (ctx.uId !== this.friendReadActor) {
            this.friendReadActor = ctx.uId;
            this.friendReads.clear();
        }
        else if (day !== this.friendReadDay)
            this.reopenFriendReads();
        this.friendReadDay = day;
    }
    /** 0x69c7f4 skips a pending or paused target. */
    async readFriendPasture(ctx, uid, nick) {
        if (ctx.active?.() === false || uid === ctx.uId)
            return;
        this.syncFriendReads(ctx);
        const read = this.friendReads.get(uid) ?? { failures: 0, paused: false, pending: false };
        if (read.paused || read.pending)
            return;
        this.invalidateFriendDetail(uid);
        this.friendReads.set(uid, read);
        read.pending = true;
        try {
            const reply = await ctx.cgi.getFriendPasture(uid, ctx.uId);
            if (this.friendReads.get(uid) !== read || ctx.active?.() === false || reply.authExpired)
                return reply;
            this.syncFriendReads(ctx);
            const decoded = reply.ranchFriendParsed ?? (typeof reply.data === 'string' ? reply.data !== reply.raw
                : reply.data != null || reply.raw?.trim() === 'null');
            if (reply.httpStatus === undefined && decoded) {
                const { errorType, errorContent, serverTime } = (reply.data ?? {});
                const limited = errorType === 'limit' || (typeof errorContent === 'string' && errorContent.includes('繁忙'));
                read.failures = limited ? read.failures + 1 : 0;
                if (read.failures >= 4) {
                    read.paused = true;
                    ctx.log('ranch', `读取【${nick}】牧场失败，已暂停读取该好友`);
                }
                if (reply.ok && !reply.notFriend && !reply.banUntil && !reply.freqCooldownUntil && serverTime !== undefined
                    && ranchInventoryInt64(serverTime?.time) === 0n)
                    return;
            }
            return reply;
        }
        finally {
            read.pending = false;
            if (read.failures === 0 && !read.paused && this.friendReads.get(uid) === read)
                this.friendReads.delete(uid);
        }
    }
    async runCycle(ctx, { ownOnly = false, includeFriendScan = true } = {}) {
        if (!ctx.uId)
            return true;
        const rc = ctx.ranch;
        this.prepareHelpSession(ctx);
        const check = (r, allowStrike = true) => {
            if (r.authExpired) {
                ctx.onAuthExpired(r.message);
                return false;
            }
            const recovery = ranchProductRecoveryMessage(r);
            if (recovery) {
                if (r.ranchProductRecovery === 'collected')
                    ctx.noteAction(recovery);
                ctx.log('ranch', `${replyMsg(r)}，${recovery}`);
            }
            if (allowStrike && /金币不够|金币不足|金钻不足|点券不足/.test(r.raw)) {
                ctx.onStrike('罢工(可能金币、点券或金钻不足)');
            }
            return true;
        };
        // 我的牧场（蚊子/便便、牧草补充、罐头、捐赠刷经验、赶产、收获、自动放养、升级窝棚、科研）
        const matureSnapshots = new Set();
        const productSnapshots = new Set();
        const grassSnapshots = new Set();
        const stockSnapshots = new Set();
        const atlasTouched = new Set();
        let nextStockBag;
        let afterProductRefresh = false;
        for (let pasture = ctx.rawEnter; pasture;) {
            this.rememberOwnBadInfo(pasture);
            const goldCapacity = ranchGoldHouseCapacity(pasture, this.ownHomeReadAt.get(pasture) ?? ctx.nowSec());
            const animals = ranchOwnAnimals(pasture);
            const mature = animals.filter((animal) => ranchAnimalPhase(animal.status) === 5);
            const matureState = mature.map((animal) => `${ranchAnimalSerial(animal)}:${ranchInventoryInt32(animal.cId)}:${ranchInventoryInt64(animal.buyTime)}`).sort().join(',');
            if (matureState && matureSnapshots.has(matureState))
                return true;
            const productState = animals.filter(ranchHasProducts)
                .map((animal) => `${ranchAnimalSerial(animal)}:${ranchInventoryInt32(animal.cId)}:${ranchInventoryInt64(animal.buyTime)}:${ranchInventoryInt32(animal.totalCome)}`).sort().join(',');
            if (afterProductRefresh && !matureState && productSnapshots.has(productState))
                break;
            const grass = ranchGrassAmount(ranchHomeGrass(pasture));
            let grassSubmitted = false;
            if (rc.autoBuyFood && grass !== undefined && grass <= Number(rc.autoBuyFoodLow) && !grassSnapshots.has(grass)) {
                grassSnapshots.add(grass);
                const refill = await this.refillOwnGrass(ctx, pasture, check);
                if (refill === 'auth')
                    return false;
                if (refill === 'stop')
                    return true;
                grassSubmitted = refill === 'submitted';
            }
            this.rememberOwnPastureProducts(pasture, ctx.nowSec());
            const attemptedProducts = Boolean(productState) && !productSnapshots.has(productState) && this.ownProductsSince !== undefined
                && (!rc.noHarvest || ctx.nowSec() >= this.ownProductsSince + rc.noHarvestMinutes * 60);
            if (attemptedProducts) {
                productSnapshots.add(productState);
                const r = await ctx.cgi.mcHarvestProducts(ctx.uId);
                if (!check(r))
                    return false;
                if (r.banUntil || r.freqCooldownUntil)
                    return true;
                const exp = Array.isArray(r.data) ? ranchInventoryInt32(r.data[0]) : 0;
                if (r.ok && Array.isArray(r.data) && (exp > 0 || (Array.isArray(r.data[2]) && r.data[2].length > 0))) {
                    ctx.noteAction('收获牧场副产品');
                }
            }
            if (mature.length) {
                matureSnapshots.add(matureState);
                const r = await ctx.cgi.mcHarvestAnimals(ctx.uId);
                if (!check(r))
                    return false;
                if (r.banUntil || r.freqCooldownUntil)
                    return true;
                const harvested = ranchHarvestedSpecies(r, animals);
                if (harvested.some(id => id !== undefined))
                    ctx.noteAction('收获成熟动物');
                if (ctx.refreshRanchAtlas && !await ctx.refreshRanchAtlas())
                    return false;
            }
            const ownPost = rc.myPost ? animals.find(canPostRanchAnimal) : undefined;
            if (ownPost) {
                const r = await ctx.cgi.mcPostPasture(ctx.uId);
                if (!check(r))
                    return false;
                if (r.banUntil || r.freqCooldownUntil)
                    return true;
                const user = pasture.user;
                this.recordPasturePost(ctx, r, String(user?.userName ?? user?.nick ?? pasture.nick ?? ''), true);
                const now = ctx.nowSec();
                // 0x6a230a uses the selected slot and dispatch outcome independently of its experience reward.
                Object.assign(ownPost, ranchPostPrediction(ownPost, now - (ranchPastureReadAt(pasture) ?? now)));
                await sleep(150);
            }
            if (mature.length) {
                // 0x6a2351 and 0x6a5761 re-enter the own-pasture work after the new snapshot.
                afterProductRefresh = false;
                nextStockBag = undefined;
                pasture = await ctx.refreshOwnPastureAfterHarvest?.() ?? null;
                if (!pasture)
                    return true;
                continue;
            }
            for (const animal of animals) {
                const meta = ctx.gamedata.animal(ranchInventoryInt32(animal.cId));
                if (meta?.goldDiamond)
                    goldCapacity[meta.house]--;
            }
            const metadata = (id) => ctx.gamedata.animal(id);
            const { wo: freeWo, pe: freePe } = ranchOrdinaryVacancies(pasture, animals, metadata);
            const useGoldHouses = rc.autoGoldAnimal && Array.isArray(pasture.animal);
            const goldWo = useGoldHouses ? Math.max(0, goldCapacity.wo) : 0;
            const goldPe = useGoldHouses ? Math.max(0, goldCapacity.pe) : 0;
            const training = freeWo > 0 && rc.autoFreshExpOnly && (ctx.currentLevel?.() ?? ranchShopAccount(pasture).level ?? 0) >= 3
                ? ctx.trainingStockState?.() : undefined;
            const chicken = RANCH_TRAINING_CUB.wo;
            let reserveWo = training === 'available' && (rc.woSelect === 'bag' && rc.woAnimalId === chicken.id
                || !animals.some((row) => ranchInventoryInt32(row.cId) === chicken.id));
            if (training === 'available' && !reserveWo && (rc.woSelect === 'topExp' || rc.woSelect === 'bagFirstTopExp') && ctx.gamedata.animals?.length) {
                const catalog = await ctx.cgi.getAnimals();
                if (!check(catalog))
                    return false;
                if (catalog.banUntil || catalog.freqCooldownUntil)
                    return true;
                const account = ranchShopAccount(pasture);
                const gold = experienceInteger(pasture.goldDiamond) ?? 0;
                const offers = ranchShopAnimalRows(ctx.gamedata, catalog.data, ctx.currentLevel?.() ?? account.level ?? 0, ctx.purchaseYellow?.() ?? (account.yellow === true), ctx.animalsOnSale?.() ?? ctx.nowSec(), undefined, true)?.filter((offer) => offer.house === 'wo' && !offer.goldDiamond
                    && offer.goldPrice <= gold);
                reserveWo = topRanchOffer(offers ?? [], 'topExp')?.id === chicken.id;
            }
            // 0x6a2443 holds one Wo vacancy while ordinary stock fills the other slots.
            const stockFreeWo = Math.max(0, freeWo - Number(reserveWo || (training === 'reserved' && freeWo === 1)));
            let stockChanged = false;
            if ((rc.woAutoStock && stockFreeWo > 0) || (rc.peAutoStock && freePe > 0) || goldWo > 0 || goldPe > 0) {
                const bag = nextStockBag ?? await ctx.cgi.getPasturePackage();
                nextStockBag = undefined;
                if (!check(bag))
                    return false;
                if (bag.banUntil || bag.freqCooldownUntil)
                    return true;
                const cubs = ranchBagRows(bag);
                if (cubs) {
                    const stock = ranchStockCubs(cubs, metadata);
                    const snapshots = new Map();
                    const checkVacancy = (lane, house, gold, free) => {
                        if (free <= 0)
                            return 0;
                        const local = stock.filter((cub) => cub.house === house && cub.goldDiamond === gold);
                        const snapshot = JSON.stringify([house, gold, free, local.map(({ id, num }) => [id, num])]);
                        if (stockSnapshots.has(snapshot))
                            return 0;
                        snapshots.set(lane, snapshot);
                        return free;
                    };
                    const vacancies = {
                        wo: rc.woAutoStock ? checkVacancy('wo', 'wo', false, stockFreeWo) : 0,
                        pe: rc.peAutoStock ? checkVacancy('pe', 'pe', false, freePe) : 0,
                        goldWo: checkVacancy('goldWo', 'wo', true, goldWo),
                        goldPe: checkVacancy('goldPe', 'pe', true, goldPe),
                    };
                    if (Object.values(vacancies).some((count) => count > 0)) {
                        const stocked = await this.runOwnStock(ctx, pasture, stock, check, vacancies, {
                            atlasFree: { wo: stockFreeWo, pe: freePe },
                            atlasTouched,
                            markAttempted: (lane) => {
                                const snapshot = snapshots.get(lane);
                                if (snapshot)
                                    stockSnapshots.add(snapshot);
                            },
                        });
                        if (stocked === 'auth')
                            return false;
                        if (stocked === 'cooldown')
                            return true;
                        stockChanged = stocked === 'atlas' || stocked === 'changed';
                    }
                }
            }
            if (training === 'available' && freeWo === 1 && !stockChanged && ctx.trainingStockState?.() === 'available') {
                // 0x6a2df8 places one chicken from the bag or orders one before queuing the automatic task.
                if (!reserveWo)
                    ctx.onTrainingStockReady?.(true);
                else if (!ctx.cubLocked?.('raise', chicken.id)) {
                    let ordered = false;
                    const staged = await withRanchStorage(ctx.cgi, async () => {
                        const bag = nextStockBag ?? await ctx.cgi.getPasturePackage();
                        if (!check(bag) || bag.banUntil || bag.freqCooldownUntil)
                            return bag;
                        const cubs = ranchBagRows(bag);
                        if (!cubs || ctx.trainingStockState?.() !== 'available' || ctx.cubLocked?.('raise', chicken.id))
                            return;
                        if (cubs.some(row => {
                            const cub = ranchCubStock(row);
                            return cub?.id === chicken.id && cub.num > 0;
                        })) {
                            return ctx.cgi.mcRaiseCub(chicken.id, 1, ctx.uId);
                        }
                        ordered = true;
                        const order = await orderRanchCubs(ctx.cgi, chicken, 1, () => ctx.active?.() !== false, {
                            balance: () => ranchCubBalances(pasture), recover: reason => ctx.onStrike(reason),
                        });
                        return order.reply;
                    });
                    if (staged) {
                        if (!check(staged, !ordered))
                            return false;
                        stockChanged = !!confirmedExperienceWrite(staged);
                        ctx.onTrainingStockReady?.(stockChanged);
                        if (staged.banUntil || staged.freqCooldownUntil)
                            return true;
                    }
                }
            }
            if (pasture.researchext) {
                const researchHome = pasture;
                const research = (shortage) => this.runOwnResearch(ctx, researchHome, check, shortage);
                const researched = ctx.withResearchWork ? await ctx.withResearchWork(research)
                    : await research(() => ctx.onStrike('科研金币不足'));
                if (researched === 'auth')
                    return false;
                if (!researched || ctx.researchPaused?.())
                    return true;
                pasture = researched;
            }
            if (rc.myHelp && this.ownHelpSnapshot !== pasture && !(rc.mcWhiteNoHelp && friendInWhiteList(ctx.whiteList, ctx.qq, ctx.uId))) {
                this.ownHelpSnapshot = pasture;
                const { stopped } = await this.runPastureHelp(ctx, this.rememberOwnBadInfo(pasture), check);
                if (stopped === 'auth')
                    return false;
                if (stopped === 'cooldown')
                    return true;
            }
            if (attemptedProducts || stockChanged) {
                const bag = await ctx.cgi.getPasturePackage();
                if (!check(bag))
                    return false;
                if (bag.banUntil || bag.freqCooldownUntil)
                    return true;
                nextStockBag = stockChanged ? bag : undefined;
            }
            if ((attemptedProducts || stockChanged || grassSubmitted) && ctx.refreshOwnPastureAfterHarvest) {
                afterProductRefresh = attemptedProducts && !stockChanged;
                pasture = await ctx.refreshOwnPastureAfterHarvest();
                if (!pasture)
                    return true;
                continue;
            }
            break;
        }
        if (ownOnly)
            return true;
        if (!await this.runHighHall(ctx, check))
            return false;
        if (rc.spritePlayGame && ctx.rawSpriteGarden) {
            const keep = await this.spriteGarden.run({
                cgi: ctx.cgi, nowSec: ctx.nowSec, stock: ctx.rawSpriteStock,
                disciplineFor: (id) => ctx.gamedata.spriteRuleDiscipline(id),
                check: (reply) => check(reply) && !reply.banUntil && !reply.freqCooldownUntil,
                refreshHome: ctx.refreshSpriteGarden ?? (() => ctx.cgi.getPastureSprites()),
                record: (action, message) => { ctx.noteAction(action); ctx.log('ranch', message); },
            }, ctx.rawSpriteGarden);
            if (!keep)
                return false;
        }
        return !includeFriendScan || this.runPeriodicFriendSmallHand(ctx);
    }
    friendWorkOptions(ctx, friend) {
        const rc = ctx.ranch;
        const white = friendInWhiteList(ctx.whiteList, friend.qq, friend.uid);
        const helpAllowed = !(white && rc.mcWhiteNoHelp);
        const helping = helpAllowed && rc.friendHelp;
        const postEnabled = rc.friendPost && (!this.exhaustedFriendHelp.has(1) || rc.fullPost);
        return {
            helping, friendPost: helpAllowed && postEnabled, cachedPost: !helpAllowed && postEnabled, feeding: postEnabled && rc.autoFeed,
            dejecta: helping && !this.exhaustedFriendHelp.has(2),
            mosquitoes: helping && !this.exhaustedFriendHelp.has(1),
            stealing: !rc.noScrounge && !(white && rc.mcWhiteNoScrounge),
        };
    }
    farmWakeDue(observed, now, autoFeed) {
        if (!observed)
            return true;
        if (observed.farmWakeAttemptAt >= Math.floor(now))
            return false;
        const active = ranchFriendActiveAt(observed, now, autoFeed);
        if (active)
            return false;
        const read = hasFriendRead(observed);
        const readDay = read ? desktopRanchDay(friendReadTime(observed)) : 0;
        // 0x6f3323 calls HoursBetween on the two stored Delphi dates, including future Jet dates.
        const hours = Math.trunc(Math.abs(desktopRanchDay(now) - readDay) * 24);
        return hours >= 2 && (!read || active === false);
    }
    /** 0x6add38 counts the friends that pass 0x69f108's activity check. */
    activeFriendCount(ctx) {
        if (!ctx.uId || !ctx.friends.length || ctx.active?.() === false)
            return 0;
        this.prepareHelpSession(ctx);
        this.restoreFriendObservations(ctx);
        const now = (ctx.friendClockSeconds ?? ctx.nowSec)();
        let active = 0;
        for (const { uid } of ctx.friends) {
            const observed = this.friendObservations.get(uid);
            if (!observed)
                continue;
            if (ranchFriendActiveAt(observed, now, ctx.ranch.autoFeed))
                active++;
        }
        return active;
    }
    /** 0x6f32a1 and 0x6f3477 update the same UID in the ranch roster. */
    applyFarmFriendTiming(ctx, farmTiming) {
        if (!ctx.uId || this.friendBatch || !ctx.friends.length || ctx.active?.() === false)
            return;
        this.prepareHelpSession(ctx);
        this.restoreFriendObservations(ctx);
        const now = (ctx.friendClockSeconds ?? ctx.nowSec)();
        const dormantUids = new Set();
        for (const { uid } of ctx.friends) {
            if (uid !== ctx.uId && !this.pendingFarmWakes.has(uid) && !this.notFriendUids.has(uid) && !this.friendReads.get(uid)?.paused
                && this.farmWakeDue(this.friendObservations.get(uid), now, ctx.ranch.autoFeed))
                dormantUids.add(uid);
        }
        const { wake, inactive } = farmTiming(dormantUids);
        for (const uid of wake) {
            if (dormantUids.has(uid))
                this.pendingFarmWakes.add(uid);
        }
        if (!inactive.length)
            return;
        const current = new Set(ctx.friends.map(({ uid }) => uid));
        for (const uid of inactive) {
            if (uid === ctx.uId || !current.has(uid) || this.notFriendUids.has(uid))
                continue;
            this.dormantFriendPastures.add(uid);
            const observed = this.friendObservations.get(uid);
            if (!observed)
                continue;
            const signature = this.currentFriendRows(observed).signature;
            const snapshot = readCachedRanchFriend(signature);
            if (snapshot?.animals.length)
                this.reselectCachedFriendAnimal(ctx, observed, snapshot.animals, snapshot.hay, signature, now);
        }
    }
    friendClockWork(ctx, friend, startup) {
        const observed = this.friendObservations.get(friend.uid);
        const read = this.friendReads.get(friend.uid);
        if (this.notFriendUids.has(friend.uid) || read?.paused || read?.pending)
            return;
        const now = (ctx.friendClockSeconds ?? ctx.nowSec)();
        const belowStartupLevel = ctx.ranch.lowLevel && friend.ranchLevel < ctx.ranch.lowLevelValue;
        const firstRead = (ctx.farmRosterReady || (startup && !belowStartupLevel)) && !hasFriendRead(observed) && !this.dormantFriendPastures.has(friend.uid)
            && (observed?.farmWakeAttemptAt ?? 0) < ctx.nowSec();
        if (belowStartupLevel)
            return firstRead ? 'firstRead' : undefined;
        if (this.pendingFarmWakes.has(friend.uid)) {
            if (this.farmWakeDue(observed, now, ctx.ranch.autoFeed))
                return 'wake';
            this.pendingFarmWakes.delete(friend.uid);
        }
        if (firstRead)
            return 'firstRead';
        if (!observed)
            return;
        const options = this.friendWorkOptions(ctx, friend);
        const quantity = this.currentFriendRows(observed).feedQuantity;
        const canFeed = options.feeding && quantity > 0 && !this.ownGrassBlocked(ctx.rawEnter);
        if (this.armedFriendClocks.has(friend.uid)) {
            if (this.friendStealWaitActive(friend.uid, ctx) || (ctx.ranch.isHunter && observed.feedingGuard))
                return;
            if (canFeed)
                return now > observed.observedAt ? 'feed' : undefined;
            if (options.cachedPost && quantity === 0 && observed.postAt !== null && now >= observed.postAt) {
                return observed.signature.startsWith(DESKTOP_RANCH_CACHE_PREFIX) ? 'visit' : 'post';
            }
            if ((options.friendPost && observed.postAt !== null && now >= observed.postAt)
                || (options.stealing && observed.stealAt !== null && now >= observed.stealAt)) {
                this.friendDisplayRereads.add(friend.uid);
                return 'visit';
            }
        }
        // 0x69eecc–0x69efb0 arms the next timer pass for an imminent stage or eligible cached feed.
        const stageAt = Math.min(observed.postAt ?? Infinity, observed.stealAt ?? Infinity);
        if (canFeed || stageAt < now + 20)
            this.armedFriendClocks.add(friend.uid);
        else
            this.armedFriendClocks.delete(friend.uid);
        if (ranchFriendRevisitDue(observed, now, ctx.ranch.autoFeed))
            return 'visit';
    }
    restoreFriendObservations(ctx) {
        if (!ctx.friendCache || ctx.friends.length === 0)
            return;
        const revision = ctx.friendCache.importRevision?.();
        if (this.friendCacheLoaded && revision === this.friendImportRevision)
            return;
        const now = (ctx.friendClockSeconds ?? ctx.nowSec)();
        for (const row of ctx.friendCache.load()) {
            if (row.signature.startsWith(DESKTOP_RANCH_CACHE_PREFIX)) {
                if (this.friendCacheLoaded || !this.friendObservations.has(row.uid))
                    this.applyStoredFriendObservation(row.uid, row);
            }
            else if (!this.friendObservations.has(row.uid) && row.observedAt <= now
                && (row.observedAt > 0 || row.farmWakeAttemptAt > 0))
                this.friendObservations.set(row.uid, row);
        }
        this.friendCacheLoaded = true;
        this.friendImportRevision = revision;
    }
    prepareFriendRoster(ctx) {
        if (!ctx.uId || !ctx.friends.length)
            return;
        this.prepareFriendActor(ctx.uId);
        this.restoreFriendObservations(ctx);
    }
    friendListTiming(actor, uid, autoFeed) {
        if (!actor || this.friendActor !== actor || this.notFriendUids.has(uid))
            return;
        const observed = this.friendObservations.get(uid);
        if (observed)
            return ranchFriendListTiming(this.currentFriendRows(observed), autoFeed, this.dormantFriendPastures.has(uid));
    }
    saveFriendObservation(ctx, row) {
        this.invalidateFriendDetail(row.uid);
        ctx.friendCache?.save(row);
        this.friendObservations.set(row.uid, row);
    }
    reloadFriendObservation(ctx, uid) {
        const current = ctx.friendCache?.load().find(row => row.uid === uid);
        this.applyStoredFriendObservation(uid, current);
    }
    applyStoredFriendObservation(uid, current) {
        const previous = this.friendObservations.get(uid);
        if (current)
            this.friendObservations.set(uid, current);
        else
            this.friendObservations.delete(uid);
        if (current && current.signature === previous?.signature && current.observedAt === previous.observedAt
            && current.animalReadAt === previous.animalReadAt)
            return;
        if (current)
            this.invalidateFriendDetail(uid);
        else {
            this.friendDetailHomes.delete(uid);
            this.friendNestLevels.delete(uid);
        }
        this.armedFriendClocks.delete(uid);
        this.friendDisplayRereads.delete(uid);
        this.fedFriendRows.delete(uid);
    }
    updateFriendDormancy(uid, animal, now) {
        const dormant = ranchFriendDormancy(animal, now);
        if (dormant === true)
            this.dormantFriendPastures.add(uid);
        else if (dormant === false)
            this.dormantFriendPastures.delete(uid);
    }
    reselectCachedFriendAnimal(ctx, observed, animals, hay, signature, now) {
        const readAt = observed.animalReadAt ?? observed.observedAt;
        const due = ranchFriendDue(animals, readAt, ctx.ranch.autoFeed, hay, now);
        this.updateFriendDormancy(observed.uid, due.selectedAnimal === null ? undefined : animals[due.selectedAnimal], now);
        this.saveFriendObservation(ctx, {
            ...observed, signature, selectedAnimal: due.selectedAnimal,
            postAt: Number.isFinite(due.postAt) ? due.postAt : null,
            stealAt: Number.isFinite(due.stealAt) ? due.stealAt : null, feedQuantity: due.feedQuantity,
            ...ranchFriendRevisit(observed.uid, readAt, due.candidate),
            animalActivityUntil: ranchFriendActivityUntil(due.candidate),
        });
    }
    rememberFriendPasture(ctx, uid, home, source, revisiting = false, afterFeed) {
        const observedAt = (ctx.friendClockSeconds ?? ctx.nowSec)();
        const level = ranchFriendEnterLevel(home);
        this.friendBadInfo.set(uid, readRanchBadInfo(home.badinfo, this.friendBadInfo.get(uid)));
        if (level !== undefined) {
            this.friendDisplayRereads.delete(uid);
            const nestLevel = ranchResearchLevel(home, ranchResearchHouses[0]);
            if (nestLevel !== undefined)
                this.friendNestLevels.set(uid, nestLevel);
            const friend = ctx.friends.find(row => row.uid === uid);
            if (friend)
                friend.ranchLevel = level;
        }
        const previous = this.friendObservations.get(uid);
        if (Object.hasOwn(home, 'guard'))
            this.friendGuards.set(uid, { name: ranchHunterName(home), strikeTime: ranchHunterStrikeTime(home) });
        const guard = this.friendGuards.get(uid);
        const feedingGuard = guard ? Number(guard.strikeTime > 0 && guard.name.length > 0) : previous?.feedingGuard ?? 0;
        if (!Array.isArray(home.animal)) {
            if (level !== undefined || Array.isArray(home.badinfo) || home.user || experienceInteger(home.code) === 1) {
                // Enter writes the friend's last read before parsing the herd. Retained live rows keep their own date.
                const animalReadAt = previous?.signature && !previous.signature.startsWith(DESKTOP_RANCH_CACHE_PREFIX)
                    ? previous.animalReadAt ?? previous.observedAt : null;
                const grass = level !== undefined && previous
                    ? refreshCachedRanchFriendGrass(this.currentFriendRows(previous), ranchHomeGrass(home), ctx.ranch.autoFeed) : undefined;
                if (grass)
                    this.fedFriendRows.delete(uid);
                const observation = {
                    uid, signature: '', postAt: null, stealAt: null, feedQuantity: 0,
                    revisitAt: null, revisitUntil: null, animalActivityUntil: null, farmWakeAttemptAt: 0, selectedAnimal: null,
                    ...previous, ...grass, observedAt, animalReadAt: animalReadAt === observedAt ? null : animalReadAt, feedingGuard,
                };
                this.saveFriendObservation(ctx, observation);
                if (level !== undefined) {
                    const retained = readCachedRanchFriend(observation.signature);
                    this.friendDetailHomes.set(uid, {
                        home: retained ? { ...home, animal: retained.animals } : home,
                        signature: observation.signature,
                    });
                }
            }
            return [];
        }
        this.fedFriendRows.delete(uid);
        const animals = ranchOwnAnimals(home);
        const hay = ranchHomeGrass(home);
        const estimate = ranchFriendDue(animals, observedAt, ctx.ranch.autoFeed, hay);
        this.updateFriendDormancy(uid, estimate.selectedAnimal === null ? undefined : animals[estimate.selectedAnimal], observedAt);
        const signature = ranchFriendSignature(animals, hay);
        const unchanged = previous?.signature === signature;
        const eligible = (source?.kind !== 'timed' && source?.kind !== 'startup') || !unchanged;
        const pending = unchanged ? afterFeed : undefined;
        const due = revisiting && unchanged ? previous : {
            postAt: eligible && Number.isFinite(estimate.postAt) ? estimate.postAt
                : pending?.postAt != null && pending.postAt > observedAt ? pending.postAt : null,
            stealAt: eligible && Number.isFinite(estimate.stealAt) ? estimate.stealAt
                : pending?.stealAt != null && pending.stealAt > observedAt ? pending.stealAt : null,
            feedQuantity: eligible ? estimate.feedQuantity : 0,
            selectedAnimal: pending?.selectedAnimal ?? estimate.selectedAnimal,
        };
        this.saveFriendObservation(ctx, {
            uid, observedAt, animalReadAt: null, signature, postAt: due.postAt, stealAt: due.stealAt,
            feedQuantity: due.feedQuantity, selectedAnimal: due.selectedAnimal, feedingGuard,
            ...ranchFriendRevisit(uid, observedAt, estimate.candidate), animalActivityUntil: ranchFriendActivityUntil(estimate.candidate),
            farmWakeAttemptAt: previous?.farmWakeAttemptAt ?? 0,
        });
        // Successful Enter clears the native display reread flag even at nest level zero.
        if (level !== undefined)
            this.friendDetailHomes.set(uid, { home, signature });
        return animals;
    }
    async inspectFriendPasture(ctx, uid, nick, opening = false) {
        this.prepareHelpSession(ctx);
        this.restoreFriendObservations(ctx);
        const cached = opening ? this.currentFriendDetailHome(uid) : undefined;
        const reread = this.friendDisplayRereads.has(uid);
        const nestKnown = this.friendNestKnown(uid);
        if (cached && Array.isArray(cached.animal) && (!reread || nestKnown) && ctx.active?.() !== false) {
            return { ok: true, raw: '', data: cached, message: 'ok' };
        }
        if (opening && ctx.active?.() !== false && ctx.friends.some(friend => friend.uid === uid)
            && !this.notFriendUids.has(uid)) {
            const observation = this.friendObservations.get(uid) ?? ctx.friendCache?.load().find(row => row.uid === uid);
            const desktopRows = observation && desktopFriendDetailRows(this.currentFriendRows(observation).signature, reread, nestKnown);
            if (desktopRows) {
                if (!nestKnown)
                    this.friendDisplayRereads.delete(uid);
                return { ok: true, raw: '', data: cached || { user: { nick } }, message: 'ok', desktopRows };
            }
        }
        const reply = await this.readFriendPasture(ctx, uid, nick);
        if (reply?.notFriend && ctx.active?.() !== false && this.friendActor === ctx.uId)
            this.forgetFriend(ctx, uid);
        const home = readRanchFriendHome(reply);
        if (reply && home && ctx.active?.() !== false && this.friendActor === ctx.uId) {
            this.rememberFriendPasture(ctx, uid, home);
            if (!Array.isArray(home.animal) && ranchPastureReadAt(home) !== undefined) {
                const detail = this.currentFriendDetailHome(uid);
                if (Array.isArray(detail?.animal))
                    return { ...reply, data: detail };
                const desktopRows = this.loadedDesktopFriendRows(uid);
                if (desktopRows)
                    return { ...reply, desktopRows };
            }
        }
        return reply;
    }
    forgetFriend(ctx, uid) {
        this.notFriendUids.add(uid);
        this.friendReads.delete(uid);
        this.friendDetailHomes.delete(uid);
        this.pendingFarmWakes.delete(uid);
        this.dormantFriendPastures.delete(uid);
        this.armedFriendClocks.delete(uid);
        this.friendDisplayRereads.delete(uid);
        this.friendObservations.delete(uid);
        this.friendGuards.delete(uid);
        this.friendBadInfo.delete(uid);
        this.friendNestLevels.delete(uid);
        this.fedFriendRows.delete(uid);
        this.friendStealBlockedAt.delete(uid);
        ctx.friendCache?.remove(uid);
    }
    async withFriendBatch(run, wait = false) {
        while (this.friendBatch) {
            if (!wait)
                return true;
            await this.friendBatch.catch(() => false);
        }
        const batch = run();
        this.friendBatch = batch;
        try {
            return await batch;
        }
        finally {
            if (this.friendBatch === batch)
                this.friendBatch = undefined;
        }
    }
    async refreshAfterManualFeed(ctx, friend, automate) {
        let home;
        await this.withFriendBatch(async () => {
            if (ctx.active?.() === false || !ctx.uId || friend.uid === ctx.uId)
                return true;
            this.prepareHelpSession(ctx);
            this.restoreFriendObservations(ctx);
            const check = (reply) => {
                if (ctx.active?.() === false)
                    return false;
                if (reply.authExpired)
                    ctx.onAuthExpired(reply.message);
                return !reply.authExpired;
            };
            return this.runFriendPastures(ctx, [friend], check, {
                kind: 'manual', automate, remember: (pasture) => { home = pasture; },
            });
        }, true);
        return home;
    }
    async runDueFriendPastures(ctx) {
        if (this.friendBatch || this.friendStartupRequest || !ctx.uId || ctx.active?.() === false || ctx.global.safeMode)
            return true;
        this.prepareHelpSession(ctx);
        this.restoreFriendObservations(ctx);
        const hand = this.initialFriendHand;
        if (hand) {
            return this.withFriendBatch(async () => {
                const visitors = nativeSmallHandFriends(this.ranchSmallHandVisitors(ctx), hand);
                const keep = await this.runFriendPastures(ctx, visitors, checkRanchFriendReply, { kind: 'periodic', hand });
                if (keep && this.initialFriendHand === hand && ctx.active?.() !== false)
                    this.initialFriendHand = undefined;
                return keep;
            });
        }
        if (ctx.ranch.oneKeyPreset === '安全')
            return true;
        // The pasture login traversal (0x6a5e20) uses its own roster. The later first-read timer checks farm readiness.
        const startupPending = !this.initialFriendSweepDone && (this.friendStartupDone || ctx.farmRosterReady === true);
        if (!startupPending && !ctx.farmRosterReady && this.friendObservations.size === 0)
            return true;
        const work = new Map();
        const due = ctx.friends.filter((friend) => {
            if (friend.uid === ctx.uId)
                return false;
            const action = this.friendClockWork(ctx, friend, startupPending);
            if (!action)
                return false;
            work.set(friend.uid, action);
            return true;
        });
        // 0x6a60b9 applies the level threshold during login. The independent first-read flag can bypass it later.
        const startup = startupPending
            ? due.filter(({ uid, ranchLevel }) => work.get(uid) === 'firstRead' && (!ctx.ranch.lowLevel || ranchLevel >= ctx.ranch.lowLevelValue))
            : [];
        if (startup.length > 0) {
            // 0x6a5fc8 tests the counter before checking this row's level and first-read flag.
            const roster = ctx.friends.filter(({ uid }) => uid !== ctx.uId);
            const startupWork = new Map(startup.map(({ uid }) => [uid, 'firstRead']));
            return this.withFriendBatch(async () => {
                const keep = await this.runFriendPastures(ctx, roster, checkRanchFriendReply, { kind: 'startup', work: startupWork });
                if (keep && ctx.active?.() !== false && this.friendActor === ctx.uId)
                    this.initialFriendSweepDone = true;
                return keep;
            });
        }
        if (startupPending)
            this.initialFriendSweepDone = true;
        if (due.length === 0)
            return true;
        function checkRanchFriendReply(reply) {
            if (ctx.active?.() === false)
                return false;
            if (reply.authExpired)
                ctx.onAuthExpired(reply.message);
            return !reply.authExpired;
        }
        return this.withFriendBatch(() => this.runFriendPastures(ctx, due, checkRanchFriendReply, { kind: 'timed', work }));
    }
    friendStartupReady(uid) {
        return this.friendActor === uid && this.friendStartupDone;
    }
    async initializeFriendSmallHand(ctx) {
        if (!ctx.uId || ctx.active?.() === false)
            return;
        this.prepareFriendActor(ctx.uId);
        if (this.friendStartupDone)
            return;
        if (this.friendStartupRequest)
            return this.friendStartupRequest;
        const friends = ctx.friends.filter(({ uid }) => uid !== ctx.uId);
        // 0x7675b3 reads the small hand once before the first traversal, separately from the periodic setting.
        const request = this.readRanchFriendSmallHand(ctx.cgi, friends).then((reply) => {
            if (this.friendStartupRequest !== request || this.friendActor !== ctx.uId || ctx.active?.() === false)
                return;
            this.friendStartupDone = true;
            this.lastFriendScanAt = Date.now();
            this.initialFriendHand = readRanchSmallHand(reply);
            return reply;
        }).finally(() => {
            if (this.friendStartupRequest === request)
                this.friendStartupRequest = undefined;
        });
        return this.friendStartupRequest = request;
    }
    readRanchFriendSmallHand(cgi, friends) {
        const uidlist = friends.map(({ uid }) => uid).join(',');
        return cgi.callMC('GetMCHelp', { ...(uidlist ? { uidlist } : {}), optflag: 1, expflag: 0 });
    }
    ranchSmallHandVisitors(ctx) {
        return ctx.friends.filter((fr) => fr.uid !== ctx.uId && !this.notFriendUids.has(fr.uid) && !this.friendReads.get(fr.uid)?.paused
            && (!ctx.ranch.lowLevel || fr.ranchLevel >= ctx.ranch.lowLevelValue));
    }
    async visitCheckedSmallHand(ctx, hand) {
        return this.withFriendBatch(async () => {
            if (!ctx.uId || ctx.active?.() === false || ctx.global.safeMode)
                return true;
            this.prepareHelpSession(ctx);
            this.restoreFriendObservations(ctx);
            const batch = nativeSmallHandFriends(this.ranchSmallHandVisitors(ctx), hand);
            return this.runFriendPastures(ctx, batch, (reply) => {
                if (ctx.active?.() === false)
                    return false;
                if (reply.authExpired)
                    ctx.onAuthExpired(reply.message);
                return !reply.authExpired;
            }, { kind: 'periodic', hand });
        }, true);
    }
    /** 0x76a2f2 advances the periodic clock before testing rest, quotas and task admission. */
    async runPeriodicFriendSmallHand(ctx) {
        if (!ctx.uId || this.friendStartupRequest || ctx.friends.length === 0)
            return true;
        this.prepareHelpSession(ctx);
        const rc = ctx.ranch;
        const scanIntervalMs = Math.max(5, rc.helpScanMinutes || 60) * 60_000;
        const now = Date.now();
        if (now - this.lastFriendScanAt < scanIntervalMs)
            return true;
        this.lastFriendScanAt = now;
        if (!rc.helpScan || ctx.global.safeMode || ctx.active?.() === false
            || (rc.oneKeyPreset !== '安全' && this.exhaustedFriendHelp.size > 0))
            return true;
        const roster = ctx.friends.filter(({ uid }) => uid !== ctx.uId);
        if (roster.length === 0)
            return true;
        const finish = this.smallHandJobs.begin('automatic');
        if (!finish)
            return true;
        const check = (reply) => {
            if (ctx.active?.() === false)
                return false;
            if (reply.authExpired)
                ctx.onAuthExpired(reply.message);
            return !reply.authExpired;
        };
        try {
            const status = await this.readRanchFriendSmallHand(ctx.cgi, roster);
            if (ctx.active?.() === false)
                return true;
            if (!check(status))
                return false;
            if (status.banUntil || status.freqCooldownUntil)
                return true;
            const hand = readRanchSmallHand(status);
            return await this.withFriendBatch(async () => {
                if (ctx.active?.() === false)
                    return true;
                this.restoreFriendObservations(ctx);
                const current = new Set(ctx.friends.map(({ uid }) => uid));
                for (const uid of this.friendStealBlockedAt.keys()) {
                    if (!current.has(uid))
                        this.friendStealBlockedAt.delete(uid);
                }
                for (const uid of this.notFriendUids) {
                    if (!current.has(uid))
                        this.notFriendUids.delete(uid);
                }
                for (const uid of this.armedFriendClocks) {
                    if (!current.has(uid))
                        this.armedFriendClocks.delete(uid);
                }
                if (!hand)
                    return true;
                const batch = nativeSmallHandFriends(this.ranchSmallHandVisitors(ctx), hand);
                return this.runFriendPastures(ctx, batch, check, { kind: 'periodic', hand });
            }, true);
        }
        finally {
            finish();
        }
    }
    async runFriendPastures(ctx, batch, check, visitSource) {
        const now = (ctx.friendClockSeconds ?? ctx.nowSec)();
        const activity = { helped: 0, posted: 0, stolen: 0 };
        let scanned = 0;
        let startupCount = 0;
        for (const fr of batch) {
            if (ctx.active?.() === false)
                return true;
            const rest = visitSource.kind === 'startup' ? desktopRosterRestSeconds(ctx.ranch, startupCount) : 0;
            if (rest) {
                startupCount++;
                ctx.log('ranch', `首次翻阅好友牧场，休息 ${rest} 秒`);
                await sleep(rest * 1000);
                if (ctx.active?.() === false)
                    return true;
            }
            if (this.friendReads.get(fr.uid)?.paused)
                continue;
            const { dejecta, mosquitoes, friendPost, stealing } = this.friendWorkOptions(ctx, fr);
            const previous = this.friendObservations.get(fr.uid);
            const timedWork = 'work' in visitSource ? visitSource.work.get(fr.uid) : undefined;
            if (timedWork === 'feed' && !ctx.ranch.autoFeed)
                continue;
            if (visitSource.kind === 'startup' && (hasFriendRead(previous) || this.notFriendUids.has(fr.uid)))
                continue;
            const visit = visitSource.kind === 'manual' || Boolean(timedWork) || (visitSource.kind === 'periodic'
                && ranchSmallHandNeedsVisit(visitSource.hand, fr.uid, previous ? friendReadTime(previous) : 0, now, { dejecta, mosquitoes, stealing, friendPost }, hasFriendRead(previous)));
            if (!visit)
                continue;
            if (visitSource.kind === 'startup' || visitSource.kind === 'periodic' || (timedWork && scanned > 0))
                await sleep(1000);
            if (ctx.active?.() === false)
                return true;
            if (this.friendReads.get(fr.uid)?.paused)
                continue;
            if (visitSource.kind === 'startup' && (hasFriendRead(this.friendObservations.get(fr.uid)) || this.notFriendUids.has(fr.uid)))
                continue;
            if (timedWork === 'wake' || timedWork === 'firstRead') {
                const now = ctx.nowSec();
                const claimed = ctx.friendCache?.claimFarmWake?.(fr.uid, previous, now) !== false;
                this.pendingFarmWakes.delete(fr.uid);
                if (!claimed) {
                    this.reloadFriendObservation(ctx, fr.uid);
                    continue;
                }
                this.friendObservations.set(fr.uid, {
                    uid: fr.uid, observedAt: 0, animalReadAt: null, signature: '', feedingGuard: 0, animalActivityUntil: null, selectedAnimal: null, ...previous,
                    farmWakeAttemptAt: now, postAt: null, stealAt: null, feedQuantity: 0, revisitAt: null, revisitUntil: null,
                });
            }
            else if (timedWork && previous) {
                const claimAt = (ctx.friendClockSeconds ?? ctx.nowSec)();
                const consumeRevisit = ranchFriendRevisitDue(previous, claimAt, ctx.ranch.autoFeed);
                const claimed = ctx.friendCache?.consume(previous, consumeRevisit) !== false;
                if (!claimed) {
                    this.reloadFriendObservation(ctx, fr.uid);
                    continue;
                }
                this.friendObservations.set(fr.uid, {
                    ...previous, postAt: null, stealAt: null, feedQuantity: 0,
                    revisitAt: consumeRevisit ? null : previous.revisitAt,
                    revisitUntil: consumeRevisit ? null : previous.revisitUntil,
                });
            }
            scanned++;
            if (visitSource.kind === 'startup')
                startupCount++;
            const afterFeed = timedWork === 'feed' ? previous : undefined;
            let stopped;
            if (timedWork === 'post' && previous) {
                stopped = await this.postCachedFriendPasture(ctx, fr, check, previous, activity);
            }
            else {
                const quantity = afterFeed && this.currentFriendRows(afterFeed).feedQuantity;
                if (quantity)
                    stopped = await this.feedCachedFriendPasture(ctx, fr, check, quantity, activity);
                if (!stopped)
                    stopped = await this.visitFriendPasture(ctx, fr, check, visitSource, activity, afterFeed);
            }
            if (stopped === 'auth')
                return false;
            if (stopped === 'cooldown' || ctx.active?.() === false)
                return true;
        }
        if (scanned > 0 && visitSource.kind !== 'manual') {
            const { helped, posted, stolen } = activity;
            ctx.log('ranch', `好友牧场巡检完成（检查 ${scanned} 人，帮忙 ${helped} 次，赶产 ${posted} 次，偷取 ${stolen} 次）`);
        }
        return true;
    }
    /** 0x69ecca–0x69ed20 posts directly for a whitelisted friend and reselects the cached animal. */
    async postCachedFriendPasture(ctx, friend, check, observed, activity) {
        const snapshot = readCachedRanchFriend(this.currentFriendRows(observed).signature);
        if (!snapshot)
            return;
        const { animals, hay } = snapshot;
        const readAt = observed.animalReadAt ?? observed.observedAt;
        const index = observed.selectedAnimal ?? ranchFriendDue(animals, readAt, ctx.ranch.autoFeed, hay).selectedAnimal;
        if (index === null)
            return;
        const selected = animals[index];
        if (!selected)
            return;
        const reply = await ctx.cgi.mcPostPasture(ctx.uId, friend.uid);
        if (!check(reply))
            return 'auth';
        if (reply.banUntil || reply.freqCooldownUntil)
            return 'cooldown';
        if (reply.notFriend) {
            this.forgetFriend(ctx, friend.uid);
            return 'notFriend';
        }
        if (ranchReplyPausesFriendRead(reply))
            this.pauseFriendReads(ctx, friend, '赶产');
        if (this.recordPasturePost(ctx, reply, friend.nick))
            activity.posted++;
        const now = (ctx.friendClockSeconds ?? ctx.nowSec)();
        animals[index] = ranchPostPrediction(selected, now - readAt);
        this.reselectCachedFriendAnimal(ctx, observed, animals, hay, ranchFriendSignature(animals, hay), now);
    }
    /** 0x69ec14 submits feed from the cached animal row and marks the friend for Enter. */
    async feedCachedFriendPasture(ctx, fr, check, quantity, activity) {
        const reply = await ctx.cgi.mcFeedFriendPasture(quantity, fr.uid, ctx.uId);
        if (!check(reply))
            return 'auth';
        if (reply.banUntil || reply.freqCooldownUntil)
            return 'cooldown';
        if (reply.notFriend) {
            this.forgetFriend(ctx, fr.uid);
            return 'notFriend';
        }
        const result = this.applyFriendGrassReply(reply, fr.uid, fr.nick);
        if (!result)
            return;
        if (result.success) {
            activity.helped++;
            ctx.noteAction(`帮${fr.nick}加牧草`);
        }
        else if (result.disable && ctx.ranch.autoFeed) {
            ctx.saveFriendFeedDisabled?.();
            ctx.ranch.autoFeed = false;
        }
        ctx.log('ranch', result.message);
    }
    async visitFriendPasture(ctx, fr, check, visitSource, activity, afterFeed) {
        let revisiting = false;
        while (ctx.active?.() !== false) {
            this.pendingFarmWakes.delete(fr.uid);
            const fEnter = await this.readFriendPasture(ctx, fr.uid, fr.nick);
            if (!fEnter || ctx.active?.() === false)
                return;
            if (!check(fEnter))
                return 'auth';
            if (fEnter.banUntil || fEnter.freqCooldownUntil)
                return 'cooldown';
            if (fEnter.notFriend) {
                this.forgetFriend(ctx, fr.uid);
                return 'notFriend';
            }
            const fd = readRanchFriendHome(fEnter);
            if (!fd)
                return;
            const receivedAnimals = this.rememberFriendPasture(ctx, fr.uid, fd, visitSource, revisiting, afterFeed);
            const cleanup = this.friendBadInfo.get(fr.uid) ?? EMPTY_RANCH_BAD_INFO;
            if (visitSource.kind === 'manual') {
                visitSource.remember(this.currentFriendDetailHome(fr.uid) ?? fd);
                if (!visitSource.automate)
                    return;
            }
            // 0x69df91 handles a missing herd or array value inside the loader. Enter then processes its retained rows.
            const observed = this.friendObservations.get(fr.uid);
            const retained = observed && !Array.isArray(fd.animal) && ranchPastureReadAt(fd) !== undefined
                ? this.currentFriendRows(observed) : undefined;
            const animals = retained ? readCachedRanchFriend(retained.signature)?.animals ?? [] : receivedAnimals;
            const rc = ctx.ranch;
            const { helping, friendPost, stealing } = this.friendWorkOptions(ctx, fr);
            const attemptedSteal = stealing && !this.friendStealWaitActive(fr.uid, ctx)
                && canStealPastureProducts(fd, animals, rc.isHunter, (id) => ctx.gamedata.animal(id), this.friendGuards.get(fr.uid)?.strikeTime);
            if (attemptedSteal) {
                this.invalidateFriendDetail(fr.uid);
                let reply = await ctx.cgi.mcStealPasture(fr.uid, ctx.uId);
                if (!check(reply))
                    return 'auth';
                if (!reply.banUntil && !reply.freqCooldownUntil && !reply.notFriend && shouldRetryPastureSteal(reply)) {
                    reply = await ctx.cgi.mcStealPasture(fr.uid, ctx.uId);
                    if (!check(reply))
                        return 'auth';
                }
                if (reply.banUntil || reply.freqCooldownUntil)
                    return 'cooldown';
                if (reply.notFriend) {
                    this.forgetFriend(ctx, fr.uid);
                    return 'notFriend';
                }
                if (pastureStealBlocked(reply))
                    this.friendStealBlockedAt.set(fr.uid, (ctx.friendClockSeconds ?? ctx.nowSec)());
                let productIndex = 0;
                const products = readPastureSteal(reply, message => {
                    ctx.log('ranch', message.replaceAll('你在', () => `在 【${fr.nick}】 的牧场`));
                }, (id, count) => {
                    const meta = ctx.gamedata.animal(id);
                    const amount = reply.ranchStealAmounts?.[productIndex++];
                    const value = amount === undefined ? '' : ` ${meta?.goldDiamond ? '金钻' : '金币'}+${amount}`;
                    ctx.log('ranch', `在 【${fr.nick}】 的牧场抓取 [${meta?.productName ?? ''}] ×${count}${meta?.productUnit ?? ''}${value}`);
                });
                if (products.some(product => product.count > 0)) {
                    activity.stolen++;
                    ctx.noteAction(`牧场偷取:${fr.nick}`);
                }
            }
            const canPost = friendPost && this.friendObservations.get(fr.uid) === observed;
            const desktopPost = canPost && retained ? desktopRanchFriendPostCandidate(retained.signature, retained.observedAt) : undefined;
            const postIndex = desktopPost?.index ?? (canPost ? animals.findIndex(canPostRanchAnimal) : -1);
            if (postIndex >= 0) {
                this.invalidateFriendDetail(fr.uid);
                const reply = await ctx.cgi.mcPostPasture(ctx.uId, fr.uid);
                if (!check(reply))
                    return 'auth';
                if (reply.banUntil || reply.freqCooldownUntil)
                    return 'cooldown';
                if (reply.notFriend) {
                    this.forgetFriend(ctx, fr.uid);
                    return 'notFriend';
                }
                if (ranchReplyPausesFriendRead(reply))
                    this.pauseFriendReads(ctx, fr, '赶产');
                if (this.recordPasturePost(ctx, reply, fr.nick))
                    activity.posted++;
                if (observed && this.friendObservations.get(fr.uid) === observed) {
                    // 0x69ba33–0x69ba66 makes the dispatched animal the next candidate independently of the reward reply.
                    const postedAt = (ctx.friendClockSeconds ?? ctx.nowSec)();
                    const readAt = desktopPost?.readAt ?? observed.animalReadAt ?? observed.observedAt;
                    const boughtAt = desktopPost ? desktopPost.boughtAt : Number(ranchInventoryInt64(animals[postIndex].buyTime));
                    const at = postedAt + 15;
                    const candidate = { at, boughtAt };
                    if (!desktopPost)
                        animals[postIndex] = ranchPostPrediction(animals[postIndex], postedAt - readAt);
                    const hay = ranchHomeGrass(fd);
                    const signature = desktopPost ? desktopPost.signatureAfterPost(at) : ranchFriendSignature(animals, hay);
                    const feedQuantity = desktopPost ? refreshCachedRanchFriendGrass({ ...observed, signature, selectedAnimal: postIndex }, hay, ctx.ranch.autoFeed)?.feedQuantity ?? 0 : friendPastureFeedQuantity(animals, hay, false);
                    this.saveFriendObservation(ctx, {
                        ...observed, signature, selectedAnimal: postIndex, postAt: null, stealAt: at, feedQuantity,
                        ...ranchFriendRevisit(fr.uid, readAt, candidate, !!desktopPost), animalActivityUntil: ranchFriendActivityUntil(candidate, !!desktopPost),
                    });
                }
            }
            if (helping && this.friendBadInfo.get(fr.uid) === cleanup) {
                const result = await this.runPastureHelp(ctx, cleanup, check, fr);
                if (result.actions || result.stopped)
                    this.invalidateFriendDetail(fr.uid);
                activity.helped += result.actions;
                if (result.stopped)
                    return result.stopped;
            }
            // 0x69b988 sets the flag on dispatch. 0x69cb20 re-enters the same friend after 1000 ms.
            if (!attemptedSteal || this.friendReads.get(fr.uid)?.paused)
                return;
            await sleep(1000);
            revisiting = true;
        }
    }
}
