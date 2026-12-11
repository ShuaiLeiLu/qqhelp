import { ranchInventoryInt32, ranchInventoryInt64, ranchOptionalInt64, ranchTextIsZero } from './modules/ranchInventoryFields.js';
import { friendInWhiteList } from '../friendLists.js';
import { desktopRosterRestSeconds } from './modules/desktopFriendPacing.js';
import { AutomaticWorkSuspended, isRetryableError, withAutomaticWork } from '../qq/cgi.js';
import { CROP_NAMES } from '../cropNames.js';
import { confirmedExperienceWrite, DailyExperienceLimits, experienceDay, experienceInteger, experienceReply, farmHomeLevel } from './experience.js';
import { ordinaryCropMaturesAt, readFarmWithOutput } from './modules/farmOutput.js';
import { isLegacyVipLand, workingVipLands } from './modules/farmVip.js';
import { farmGrassSeedCount, ordinaryFarmPlotResult, vipLandReceipt } from './modules/farmLandMenu.js';
import { farmPlantingPlots, runDesktopFarmPlanting } from './modules/desktopFarmPlanting.js';
import { alreadyStoleFriendCrop, farmFriendActivityTime, farmFriendCleanupAge, farmFriendCleanupThreshold, farmFriendElapsedDays, farmFriendLandSnapshot, farmFriendLandTiming, farmFriendListTiming, farmSmallHandFriend, farmSmallHandStatus, farmSmallHandWork, freshFriendLand, friendCropMaturesBy, nativeSmallHandFriends, parseFarmFriendInvites, parseFarmFriendRoster, } from './modules/farmFriends.js';
import { canOfferFriendTribute, canStealFriendCrop, friendHasFedDog, friendSeasonCropAllowed, friendTributeCoins, readFriendCropSteal, readFriendSeasonSeeds, } from './modules/friendCrops.js';
import { FarmFriendLimits } from './modules/farmFriendLimits.js';
import { farmShopPoolLevel, farmShopPrivileges } from './modules/farmShop.js';
import { FriendSmallHandJobs } from './modules/friendSmallHandJobs.js';
import { friendWishAcceptingBlessings, wishScanTargets } from './modules/friendWishes.js';
import { workshopQuantities, selectWorkshopRecipe, WorkshopStockReader, workshopHomeData, workshopAccessAfterHome, workshopCoolantCount, workshopCouponBalance, workshopOrderRequirements, workshopOwned, workshopRecipeOrderLevelAllowed, workshopRemainingTimes, workshopStockTarget, } from './modules/workshop.js';
import { readTransportFruits, transportHomeData, runTransportOrders, selectedTransportOrderLevels, TransportOrderDemandCache } from './modules/transportOrders.js';
import { runNativeSeedEssence } from './modules/seedEssence.js';
import { prepareDesktopMagicTower } from './modules/magicPoolTower.js';
import { magicTowerRestWindow, moveDesktopMagicTowerRoster } from './modules/magicPoolTowerRoster.js';
import { exploreDesktopMagicTower } from './modules/magicPoolTowerExploration.js';
import { runDesktopMussel } from './modules/mussel.js';
import { confirmedFriendFish, desktopFriendFishMaturesAt, desktopFriendFishSelection, desktopFriendFishSlots } from './modules/fishHarvest.js';
import { runDesktopFishPair } from './modules/fishPair.js';
import { DesktopFishExtras } from './modules/fishPieces.js';
import { runDesktopFishStock } from './modules/fishStock.js';
import { runDesktopFarmAutoSale } from './modules/farmAutoSale.js';
import { harvestDesktopFishBatch, openDesktopFishPool, refreshDesktopFishPool } from './modules/fishPool.js';
import { StallPurchases } from './modules/xiaotan.js';
import { StallSales } from './modules/xiaotanSales.js';
import { DesktopTimeYard, dugTimeLandIds, finalTimeHarvestIds, farmTimeYardVisitors, sellTimeFarmRice, timeFarmReplyOutcome, timeYardReply } from './modules/timeYard.js';
import { DesktopTimeQuiz } from './modules/timeQuiz.js';
import { DesktopTimeLandGrowth } from './modules/timeLandGrowth.js';
import { DesktopJieqiClaims } from './modules/desktopJieqi.js';
import { DesktopJieqiOrders } from './modules/desktopJieqiOrders.js';
import { growingCropIds, runDesktopTimeFertilizer, runDesktopTimePlanting } from './modules/timePlanting.js';
import { runDesktopTimeFarmTasks } from './modules/desktopTimeFarmTasks.js';
import { runDesktopTimeTraining } from './modules/timeFarmTraining.js';
const landUpgrades = [
    ['openLand', 'OpenLand', '开垦新土地', {}],
    ['openRedLand', 'OpenRedLand', '升级红土地', { confirm: 1 }],
    ['openBlackLand', 'OpenBlackLand', '升级黑土地', { op: 1 }],
    ['openGlodLand', 'OpenGoldLand', '升级金土地', { op: 1 }],
    ['openPurpleLand', 'OpenPurpleLand', '升级紫晶土地', { op: 1 }],
    ['openBlueLand', 'OpenBlueLand', '升级蓝晶土地', { op: 1 }],
    ['openBlackGoldLand', 'OpenBlackGoldLand', '升级黑晶土地', { op: 1 }],
];
function scopedLandUpgrades(scope) {
    if (scope === 'basic')
        return landUpgrades.slice(0, 2);
    if (scope === 'advanced')
        return landUpgrades.slice(2);
    return landUpgrades;
}
export function hasFarmLandDevelopment(farm, scope) {
    return scopedLandUpgrades(scope).some(([option]) => farm[option]);
}
const sleep = (ms) => new Promise((r) => setTimeout(r, ms));
const randBetween = (lo, hi) => lo + Math.floor(Math.random() * Math.max(1, hi - lo + 1));
const num = (v) => {
    const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
    return Number.isFinite(n) ? n : 0;
};
// The desktop logger checks the full sign before formatting the low dword as a signed integer.
const landUpgradeLogPrice = (price) => BigInt.asIntN(32, price < 0n ? -price : price);
/** Original care passes run in order and share the zero-experience friend list. */
function* farmCareBatches(lands, limits, separateVipSlots) {
    for (const [field, action, name] of [
        ['f', 'farmClearWeed', '除草'], ['g', 'farmSpraying', '除虫'], ['h', 'farmWater', '浇水'],
    ]) {
        const places = [];
        for (const [slot, land] of lands.entries()) {
            if (!land || typeof land !== 'object' || Array.isArray(land) || isLegacyVipLand(land, separateVipSlots))
                continue;
            const count = field === 'h' ? Number(land.h !== true && num(land.h) === 0) : num(land[field]);
            for (let i = 0; i < count; i++) {
                places.push(slot);
                if (limits.restrictCareBatch) {
                    if (field !== 'h')
                        yield { action, name, places: String(slot) };
                    return;
                }
            }
        }
        if (places.length)
            yield { action, name, places: places.join(',') };
    }
}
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
function checkFarmWorkReply(ctx, reply) {
    if (reply.authExpired) {
        ctx.onAuthExpired(reply.message);
        return false;
    }
    if (!reply.ok && /金币不足|点券不足|余额不足/.test(reply.raw))
        ctx.onStrike('罢工(可能金币或点券不足)');
    return true;
}
export class FarmEngine {
    experienceLimits;
    friendObservations;
    timeYard = new DesktopTimeYard();
    timeQuiz = new DesktopTimeQuiz();
    timeLandGrowth = new DesktopTimeLandGrowth();
    jieqiClaims = new DesktopJieqiClaims();
    jieqiOrders = new DesktopJieqiOrders();
    timeTaskSnapshot;
    claimedTimeTaskSnapshot;
    timeTraining;
    timeTrainingSnapshot;
    workshopStock = new WorkshopStockReader();
    orderDemand = new TransportOrderDemandCache();
    stallTradePause = { until: 0 };
    stallPurchases = new StallPurchases(this.stallTradePause);
    stallSales = new StallSales(this.stallTradePause);
    stallQueue = Promise.resolve();
    vipLandQueue = Promise.resolve();
    ordinaryLandQueue = Promise.resolve();
    timeLandQueue = Promise.resolve();
    transportOrderQueue = Promise.resolve();
    transportOrderVersion = 0;
    busyVipSlots = new Set();
    waitingForPlantingSeason = false;
    cachedPlantingSeason;
    seasonReadSequence = 0;
    seasonAppliedSequence = 0;
    withStall(action) {
        const pending = this.stallQueue.then(action);
        this.stallQueue = pending.then(() => { }, () => { });
        return pending;
    }
    withVipLands(action) {
        const pending = this.vipLandQueue.then(action);
        this.vipLandQueue = pending.then(() => { }, () => { });
        return pending;
    }
    withOrdinaryLands(action) {
        const pending = this.ordinaryLandQueue.then(action);
        this.ordinaryLandQueue = pending.then(() => { }, () => { });
        return pending;
    }
    withTimeLands(action) {
        const pending = this.timeLandQueue.then(action);
        this.timeLandQueue = pending.then(() => { }, () => { });
        return pending;
    }
    get trainingTimeLands() { return this.timeTraining !== undefined; }
    withTransportOrders(action) {
        const pending = this.transportOrderQueue.then(() => action(this.transportOrderVersion++));
        this.transportOrderQueue = pending.then(() => { }, () => { });
        return pending;
    }
    resetStallSession() {
        this.stallTradePause = { until: 0 };
        this.stallPurchases = new StallPurchases(this.stallTradePause);
        this.stallSales = new StallSales(this.stallTradePause);
    }
    lastFriendScanAt = 0;
    friendCleanupSubmitted = new Set();
    friendInviteRequest;
    friendWishLimitDay;
    lastSubsystemsAt = 0;
    workshopUpgradeFundsBlocked = false;
    notFriendUids = new Set();
    friendActor = '';
    weedPlacementExhausted = false;
    friendRosterLoaded = false;
    friendStartupRequest;
    initialFriendHandPending = false;
    initialFriendSweepPending = false;
    startupRosterRefreshPending = false;
    initialFriendHand;
    friendRosterRequest;
    farmFriends = [];
    farmFriendLastActivity = new Map();
    reportedRanchDormancy = new Set();
    friendLands = new Map();
    friendPonds = new Map();
    timedLandVisits = new Map();
    lastPondVisits = new Map();
    armedFriendLands = new Map();
    armedFriendPonds = new Map();
    friendBatch;
    smallHandJobs = new FriendSmallHandJobs();
    friendSeasonDay = '';
    friendSeasonSeeds;
    friendLimits = new FarmFriendLimits();
    friendTributeCount;
    grassReplenishmentBlocked;
    fishExtras = new DesktopFishExtras();
    musselInventory = {};
    hiveClock = {};
    constructor(experienceLimits = new DailyExperienceLimits(), friendObservations) {
        this.experienceLimits = experienceLimits;
        this.friendObservations = friendObservations;
    }
    markPlantingExperienceFull(day) {
        this.experienceLimits.set('ordinaryFarm', day, true);
    }
    plantingExperienceFull(day) {
        return this.experienceLimits.isFull('ordinaryFarm', day);
    }
    resetPlantingWork() {
        this.grassReplenishmentBlocked = undefined;
        this.timeTrainingSnapshot = undefined;
        this.cachedPlantingSeason = undefined;
        this.seasonAppliedSequence = ++this.seasonReadSequence;
    }
    async readDesktopSeasonHome(cgi, actor, current) {
        const sequence = ++this.seasonReadSequence;
        const reply = await cgi.callNC('NCHBHome', {});
        if (!actor || !current() || sequence <= this.seasonAppliedSequence
            || reply.authExpired || reply.banUntil || reply.freqCooldownUntil)
            return reply;
        const season = readFriendSeasonSeeds(reply);
        if (season) {
            // 0x7411eb clears this week's ID before the request. Only 0x7413b1 can restore it.
            this.cachedPlantingSeason = { actor, roster: { ids: season.ids, orderedIds: season.orderedIds } };
            this.seasonAppliedSequence = sequence;
        }
        return reply;
    }
    resetLimitDetection() {
        this.grassReplenishmentBlocked = undefined;
        this.friendLimits.reset();
    }
    /** The QQ-specific early task keeps the seasonal theft count until the game day changes. */
    resetDailyFriendLimits(day) {
        this.friendLimits.useDay(day);
        this.friendLimits.reset(false);
    }
    observeManualFriendAction(actor, uid, kind, reply, gameTime) {
        if (!actor || !uid || actor === uid)
            return;
        if (reply.notFriend) {
            this.prepareFriendSession(actor);
            this.forgetFriendSnapshot(uid);
            return;
        }
        if (kind === 'wishHelp') {
            const data = reply.data;
            if (ranchInventoryInt64(data?.ecode) === -400n)
                this.observeFriendWishCount(actor, 12, gameTime);
            return;
        }
        if (kind === 'doBadWeed') {
            this.prepareFriendSession(actor);
            this.observeWeedPlacement(reply);
            return;
        }
        if (!['steal', 'weed', 'pest', 'water'].includes(kind))
            return;
        this.prepareFriendSession(actor);
        this.friendLimits.useDay(experienceDay(gameTime));
        return kind === 'steal' ? this.friendLimits.observeCropSteal(reply) : this.friendLimits.observeHelp(uid, reply);
    }
    /** 配置变更时立刻重置冷却，确保新开启的开关在下一拍马上生效 */
    resetCooldowns({ friendScan = true } = {}) {
        this.stallSales.wakeStock();
        this.lastSubsystemsAt = 0;
        if (friendScan)
            this.lastFriendScanAt = 0;
    }
    resetFriendSession() {
        this.workshopUpgradeFundsBlocked = false;
        this.friendActor = '';
        this.friendCleanupSubmitted.clear();
        this.weedPlacementExhausted = false;
        this.friendRosterLoaded = false;
        this.friendStartupRequest = undefined;
        this.initialFriendHandPending = false;
        this.initialFriendSweepPending = false;
        this.startupRosterRefreshPending = false;
        this.initialFriendHand = undefined;
        this.friendRosterRequest = undefined;
        this.friendLimits.reset();
        this.friendSeasonSeeds = undefined;
    }
    friendRosterReady(actor) {
        return this.friendActor === actor && this.friendRosterLoaded && !this.friendStartupRequest && !this.initialFriendHandPending;
    }
    observeOwnWeedAllowance(actor, remaining) {
        if (!actor)
            return;
        this.prepareFriendSession(actor);
        this.weedPlacementExhausted = (experienceInteger(remaining) ?? 0) === 0;
    }
    observeWeedPlacement(reply) {
        if (!reply.ok || reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil)
            return false;
        const rows = (Array.isArray(reply.data) ? reply.data : [reply.data])
            .filter(row => experienceInteger(row?.code) === 1);
        if (rows.some(row => (experienceInteger(row.canbad) ?? 0) < 1))
            this.weedPlacementExhausted = true;
        return rows.length > 0;
    }
    currentFarmFriends(actor) {
        return this.friendRosterReady(actor) ? this.farmFriends : [];
    }
    prepareFriendSession(actor) {
        if (this.friendActor === actor)
            return;
        this.resetFriendSession();
        this.friendActor = actor;
        this.farmFriends = [];
        this.farmFriendLastActivity.clear();
        this.reportedRanchDormancy.clear();
        this.friendLands.clear();
        this.friendPonds.clear();
        this.timedLandVisits.clear();
        this.lastPondVisits.clear();
        this.armedFriendLands.clear();
        this.armedFriendPonds.clear();
        for (const { uid, snapshot } of this.friendObservations?.load(actor) ?? []) {
            if ('lands' in snapshot)
                this.friendLands.set(uid, snapshot);
            else
                this.friendPonds.set(uid, snapshot);
        }
        this.notFriendUids.clear();
        this.lastFriendScanAt = 0;
        this.friendInviteRequest = undefined;
        this.friendWishLimitDay = undefined;
        this.friendSeasonDay = '';
        this.friendTributeCount = undefined;
    }
    rememberFriendSnapshot(uid, snapshot) {
        if ('lands' in snapshot) {
            if ((this.friendLands.get(uid)?.observedAt ?? 0) > snapshot.observedAt)
                return;
            this.friendLands.set(uid, snapshot);
        }
        else {
            if ((this.friendPonds.get(uid)?.observedAt ?? 0) > snapshot.observedAt)
                return;
            this.friendPonds.set(uid, snapshot);
        }
        this.friendObservations?.save(this.friendActor, uid, snapshot);
    }
    forgetFriendSnapshot(uid) {
        this.notFriendUids.add(uid);
        this.friendLands.delete(uid);
        this.friendPonds.delete(uid);
        this.timedLandVisits.delete(uid);
        this.lastPondVisits.delete(uid);
        this.armedFriendLands.delete(uid);
        this.armedFriendPonds.delete(uid);
        this.friendObservations?.remove(this.friendActor, uid);
    }
    observeFriendLand(actor, uid, reply, observedAt) {
        if (!actor || !uid || actor === uid)
            return;
        if (reply.notFriend) {
            this.prepareFriendSession(actor);
            this.forgetFriendSnapshot(uid);
            return;
        }
        const snapshot = farmFriendLandSnapshot(reply, uid, observedAt);
        if (snapshot) {
            this.prepareFriendSession(actor);
            this.notFriendUids.delete(uid);
            this.rememberFriendSnapshot(uid, snapshot);
        }
    }
    readFriendRoster(cgi) {
        if (this.friendRosterRequest)
            return this.friendRosterRequest;
        const request = cgi.getFarmFriendList().finally(() => {
            if (this.friendRosterRequest === request)
                this.friendRosterRequest = undefined;
        });
        return this.friendRosterRequest = request;
    }
    async loadStartupFriendRoster(actor, qq, cgi, active) {
        if (!actor || !active())
            return;
        this.prepareFriendSession(actor);
        if (this.friendRosterLoaded)
            return;
        if (this.friendStartupRequest)
            return this.friendStartupRequest;
        const current = () => active() && this.friendActor === actor && this.friendStartupRequest === request;
        const request = (async () => {
            const roster = await this.readFriendRoster(cgi);
            if (!current())
                return;
            if (!roster.ok || roster.authExpired || roster.banUntil || roster.freqCooldownUntil || !Array.isArray(roster.data))
                return roster;
            const friends = parseFarmFriendRoster(roster.data, actor, qq);
            this.rememberFarmFriendRoster(friends);
            this.initialFriendHandPending = true;
            this.initialFriendSweepPending = true;
            return roster;
        })().finally(() => {
            if (this.friendStartupRequest === request)
                this.friendStartupRequest = undefined;
        });
        return this.friendStartupRequest = request;
    }
    async initializeFriendRoster(actor, qq, cgi, active) {
        const roster = await this.loadStartupFriendRoster(actor, qq, cgi, active);
        if (!active() || this.friendActor !== actor || !this.initialFriendHandPending)
            return roster;
        if (this.friendStartupRequest)
            return this.friendStartupRequest;
        const current = () => active() && this.friendActor === actor && this.friendStartupRequest === request;
        const friends = this.farmFriends;
        const request = (async () => {
            // 0x766ae1 reads the small hand after blessing and before the first roster traversal.
            const hand = await this.readFarmSmallHand(cgi, actor, friends);
            if (!current())
                return;
            if (hand.authExpired || hand.banUntil || hand.freqCooldownUntil)
                return hand;
            this.initialFriendHandPending = false;
            this.lastFriendScanAt = Date.now();
            this.initialFriendHand = this.rememberFarmSmallHand(hand, friends);
            return roster ?? hand;
        })().finally(() => {
            if (this.friendStartupRequest === request)
                this.friendStartupRequest = undefined;
        });
        return this.friendStartupRequest = request;
    }
    readFarmSmallHand(cgi, actor, friends) {
        return cgi.farmStatusFilter(actor, friends.map(({ uid }) => uid).join(','), friends.map(({ qq }) => qq).join(','));
    }
    async refreshFarmFriendRoster(actor, qq, cgi, active) {
        if (!actor || !active())
            return;
        this.prepareFriendSession(actor);
        const reply = await this.readFriendRoster(cgi);
        if (!active() || this.friendActor !== actor)
            return;
        if (reply.ok && !reply.authExpired && !reply.banUntil && !reply.freqCooldownUntil && Array.isArray(reply.data)) {
            this.rememberFarmFriendRoster(parseFarmFriendRoster(reply.data, actor, qq, this.farmFriends));
        }
        return reply;
    }
    rememberFarmSmallHand(reply, friends) {
        const hand = farmSmallHandStatus(reply);
        for (const { uid } of friends) {
            const activity = farmFriendActivityTime(farmSmallHandFriend(hand, uid));
            if (activity !== undefined)
                this.farmFriendLastActivity.set(uid, activity);
        }
        return hand;
    }
    rememberFarmFriendRoster(friends) {
        this.farmFriends = friends;
        this.friendRosterLoaded = true;
        const current = new Set(friends.map(({ uid }) => uid));
        for (const uid of this.farmFriendLastActivity.keys()) {
            if (!current.has(uid))
                this.farmFriendLastActivity.delete(uid);
        }
        for (const uid of this.reportedRanchDormancy) {
            if (!current.has(uid))
                this.reportedRanchDormancy.delete(uid);
        }
        for (const uid of this.friendLands.keys()) {
            if (!current.has(uid))
                this.friendLands.delete(uid);
        }
        for (const uid of this.friendPonds.keys()) {
            if (!current.has(uid))
                this.friendPonds.delete(uid);
        }
        for (const visits of [this.timedLandVisits, this.lastPondVisits, this.armedFriendLands, this.armedFriendPonds]) {
            for (const uid of visits.keys()) {
                if (!current.has(uid))
                    visits.delete(uid);
            }
        }
        for (const uid of this.notFriendUids) {
            if (!current.has(uid))
                this.notFriendUids.delete(uid);
        }
    }
    /** 0x6f3184 checks a due crop. 0x6f448c decides which signal to send to the matching pasture. */
    ranchFriendTiming(actor, now, pastureUids, farm, gamedata) {
        const wake = [];
        const inactive = [];
        if (this.friendActor !== actor)
            return { wake, inactive };
        const cropOptions = { ...farm, noScrounge: false };
        for (const { uid } of this.farmFriends) {
            const mayWake = pastureUids.has(uid);
            if (this.notFriendUids.has(uid) || (!mayWake && this.reportedRanchDormancy.has(uid)))
                continue;
            const matureAt = this.selectedFriendCropMaturity(uid, actor, cropOptions, gamedata);
            if (matureAt == null || matureAt > now)
                continue;
            if (this.friendIsActive(uid, actor, now, matureAt, gamedata)) {
                if (mayWake)
                    wake.push(uid);
            }
            else if (!this.reportedRanchDormancy.has(uid)) {
                // 0x6f3457 records the report on the farm object, even if the pasture UID lookup fails.
                this.reportedRanchDormancy.add(uid);
                inactive.push(uid);
            }
        }
        return { wake, inactive };
    }
    /** 0x70921c counts friends accepted by 0x6f448c, even if no crop is due. */
    activeFriendCount(actor, now, farm, gamedata) {
        if (this.friendActor !== actor)
            return 0;
        const cropOptions = { ...farm, noScrounge: false };
        let count = 0;
        for (const { uid } of this.farmFriends) {
            if (!this.notFriendUids.has(uid) && this.friendIsActive(uid, actor, now, this.selectedFriendCropMaturity(uid, actor, cropOptions, gamedata), gamedata))
                count++;
        }
        return count;
    }
    selectedFriendCropMaturity(uid, actor, farm, gamedata) {
        return this.selectedFriendCrop(uid, actor, farm, gamedata)?.maturity ?? undefined;
    }
    friendListTimings(actor, farm, gamedata) {
        if (!actor)
            return {};
        this.prepareFriendSession(actor);
        return Object.fromEntries([...this.friendLands.keys()].flatMap(uid => {
            if (this.notFriendUids.has(uid))
                return [];
            const timing = farmFriendListTiming(this.selectedFriendCrop(uid, actor, farm, gamedata), actor);
            return timing ? [[uid, timing]] : [];
        }));
    }
    selectedFriendCrop(uid, actor, farm, gamedata) {
        const land = this.friendLands.get(uid);
        if (!land)
            return undefined;
        return farmFriendLandTiming(land, {
            uid, actor, crop: id => gamedata.crop(id),
            canSteal: (plot, seed) => friendSeasonCropAllowed(seed.id, plot.isHb, this.friendSeasonSeeds, this.friendLimits.seasonReplies, farm)
                && canStealFriendCrop(plot, seed, farm, land.fedDog, () => {
                    const tags = gamedata.cropShopTags(seed.id);
                    return tags.order || tags.work;
                }),
        });
    }
    friendIsActive(uid, actor, now, cropAt, gamedata) {
        const recent = (at) => at > 0 && Math.floor(Math.abs(now - at) / 86_400) <= 30;
        if (recent(cropAt ?? 0) || recent(this.farmFriendLastActivity.get(uid) ?? 0))
            return true;
        const pond = this.friendPonds.get(uid);
        const fish = pond && desktopFriendFishSelection(pond.fish, actor, id => gamedata.fish(id), pond.observedAt, pond.nativeHarvestTimes);
        return !!fish && recent(fish.maturity);
    }
    async cleanInactiveFriends(ctx, threshold, check) {
        const active = () => this.friendActor === ctx.uId && ctx.isCurrentFarmSession?.() !== false
            && ctx.canCleanFriends?.() !== false;
        const crop = (id) => ctx.gamedata.crop(id);
        // The linked-land calculation uses the crop predicate even when stealing is off.
        const cropOptions = { ...ctx.farm, noScrounge: false };
        const now = ctx.farmNowSec ?? ctx.nowSec;
        const removed = new Set();
        let stopped = false;
        for (const friend of this.farmFriends) {
            if (!active())
                return true;
            if (this.notFriendUids.has(friend.uid) || this.friendCleanupSubmitted.has(friend.uid))
                continue;
            const checkedAt = now();
            const snapshot = this.friendLands.get(friend.uid);
            if (!freshFriendLand(snapshot, checkedAt))
                continue;
            const last = this.farmFriendLastActivity.get(friend.uid);
            if (last === undefined)
                continue;
            const activityDays = farmFriendElapsedDays(last, checkedAt);
            if (activityDays <= threshold)
                continue;
            const days = farmFriendCleanupAge(snapshot, {
                uid: friend.uid, actor: ctx.uId, now: checkedAt, activityDays, crop,
                canSteal: (land, seed) => friendSeasonCropAllowed(seed.id, land.isHb, this.friendSeasonSeeds, this.friendLimits.seasonReplies, cropOptions)
                    && canStealFriendCrop(land, seed, cropOptions, snapshot.fedDog, () => {
                        const tags = ctx.gamedata.cropShopTags(seed.id);
                        return tags.order || tags.work;
                    }),
            });
            if (days === undefined || days <= threshold || days >= 4000)
                continue;
            ctx.log('farm', `[${friend.nick}] 已经 ${days} 天没有收种农场了`);
            this.friendCleanupSubmitted.add(friend.uid);
            const reply = await ctx.cgi.callNCOnce('NCDelFri', { fuin: friend.qq });
            if (!active())
                return true;
            if (!check(reply))
                return false;
            if (reply.banUntil || reply.freqCooldownUntil) {
                stopped = true;
                break;
            }
            // 0x740cd0 marks the row after the call and 0x740ddc removes marked entries before invitations.
            removed.add(friend.uid);
            if (!reply.ok || !ranchTextIsZero(reply.data?.ecode))
                continue;
            this.forgetFriendSnapshot(friend.uid);
            ctx.noteAction('清理不活跃农场好友');
            ctx.log('farm', `已删除农场好友【${friend.nick}】（${days} 天未收种菜）`);
        }
        if (removed.size)
            this.rememberFarmFriendRoster(this.farmFriends.filter(({ uid }) => !removed.has(uid)));
        return !stopped;
    }
    async runFarmFriendInvites(ctx) {
        if (!ctx.uId || ctx.isCurrentFarmSession?.() === false)
            return true;
        this.prepareFriendSession(ctx.uId);
        if (this.friendInviteRequest)
            return this.friendInviteRequest;
        const current = () => this.friendActor === ctx.uId && ctx.isCurrentFarmSession?.() !== false;
        const check = (reply) => current() && checkFarmWorkReply(ctx, reply);
        const active = () => current() && ctx.farm.autoAcceptFriends && ctx.canAcceptFriends?.() !== false;
        const pending = (async () => {
            if (active() && this.farmFriends.length < 1500 && !await this.acceptFarmFriendInvites(ctx, check, active))
                return false;
            if (!current())
                return true;
            ctx.log('farm', '刷新好友列表信息');
            const updated = await this.refreshFarmFriendRoster(ctx.uId, ctx.qq, ctx.cgi, current);
            return !updated || !current() || check(updated);
        })();
        this.friendInviteRequest = pending;
        try {
            return await pending;
        }
        finally {
            if (this.friendInviteRequest === pending)
                this.friendInviteRequest = undefined;
        }
    }
    async acceptFarmFriendInvites(ctx, check, active) {
        const list = await ctx.cgi.callNC('NCInvitList', {});
        if (!check(list) || list.banUntil || list.freqCooldownUntil)
            return false;
        for (const { fuin, t } of parseFarmFriendInvites(list) ?? []) {
            if (!active())
                return true;
            const reply = await ctx.cgi.farmAcceptFriend(fuin, t);
            if (!check(reply) || reply.banUntil || reply.freqCooldownUntil)
                return false;
            if (!active())
                return true;
            const result = reply.data;
            if (!result || typeof result !== 'object' || Array.isArray(result))
                continue;
            if (ranchTextIsZero(result.ecode)) {
                ctx.noteAction('通过农场好友申请');
                ctx.log('farm', `同意好友添加请求：QQ:${fuin}`);
            }
            else {
                // 0x740521 branches on the JSON text value, including an empty or missing ecode.
                const fallback = await ctx.cgi.farmAcceptFriend(fuin, t, 2);
                if (!check(fallback) || fallback.banUntil || fallback.freqCooldownUntil)
                    return false;
            }
        }
        return true;
    }
    /** 0x6f581e restores the daily friend blessing limit from the own wish home. */
    observeFriendWishCount(actor, value, now) {
        if (!actor || ranchInventoryInt64(value) < 12n)
            return;
        this.prepareFriendSession(actor);
        this.friendWishLimitDay = experienceDay(now);
    }
    async blessFriend(ctx, friend, active) {
        const day = experienceDay((ctx.farmNowSec ?? ctx.nowSec)());
        if (!active() || this.friendWishLimitDay === day)
            return true;
        const reply = await ctx.cgi.blessFarmWish(friend.uid, friend.qq);
        if (!active())
            return true;
        if (reply.authExpired) {
            ctx.onAuthExpired(reply.message);
            return false;
        }
        const data = reply.data && typeof reply.data === 'object' ? reply.data : {};
        if (ranchInventoryInt64(data.ecode) === -400n) {
            this.observeFriendWishCount(ctx.uId, 12, (ctx.farmNowSec ?? ctx.nowSec)());
        }
        if (reply.ok && ranchTextIsZero(data.ecode)) {
            ctx.noteAction('祝福好友许愿树');
            const gift = ranchInventoryInt32(data.gift_type);
            const reward = gift === 6 ? '金币' : gift === 30 ? '经验' : '';
            const amount = reward ? ` ${reward}+${ranchInventoryInt64(data.gift_num)}` : '';
            ctx.log('farm', `给 【${friend.nick}】 的农场许愿树祝福${amount} 自家许愿树(${ranchInventoryInt32(data.self_lv)}级)成长值${ranchInventoryInt64(data.self_grow)}/${ranchInventoryInt64(data.self_next_lv)}`);
            if (ranchInventoryInt64(data.self_status) === 4n) {
                // 0x6f6e64 receives the same owner object as the blessing.
                const harvest = await ctx.cgi.wishHarvest(friend.uid, friend.qq);
                if (!active())
                    return false;
                if (harvest.authExpired) {
                    ctx.onAuthExpired(harvest.message);
                    return false;
                }
                if (harvest.banUntil || harvest.freqCooldownUntil)
                    return false;
                if (harvest.ok && ranchTextIsZero(harvest.data?.ecode)) {
                    ctx.noteAction('许愿树收获');
                    ctx.log('farm', '在许愿树收获愿望成功');
                    const home = await ctx.cgi.getFriendWishIndex(friend.uid, friend.qq);
                    if (!active())
                        return false;
                    if (home.authExpired)
                        ctx.onAuthExpired(home.message);
                    return !home.authExpired && !home.banUntil && !home.freqCooldownUntil;
                }
            }
        }
        return true;
    }
    /** 0x70a9a0 walks the configured list directly on login and after the day changes. */
    async blessDesktopWishList(ctx, list, active) {
        if (!active() || !list.length)
            return true;
        this.prepareFriendSession(ctx.uId);
        const day = experienceDay((ctx.farmNowSec ?? ctx.nowSec)());
        if (this.friendWishLimitDay === day)
            return true;
        // 0x6fdd18 retains the last row matching either identifier in the account's roster.
        const byId = new Map();
        for (const friend of this.farmFriends) {
            byId.set(friend.uid, friend);
            byId.set(friend.qq, friend);
        }
        for (const entry of list) {
            if (!active() || this.friendWishLimitDay === experienceDay((ctx.farmNowSec ?? ctx.nowSec)()))
                break;
            const id = ranchInventoryInt64(typeof entry === 'string' && entry.startsWith('uid:') ? entry.slice(4) : entry);
            const friend = byId.get(id.toString());
            if (!friend)
                continue;
            if (!await this.blessFriend(ctx, friend, active))
                return false;
        }
        return true;
    }
    tributeCount(ctx) {
        const day = experienceDay((ctx.farmNowSec ?? ctx.nowSec)());
        if (this.friendTributeCount?.uid === ctx.uId && this.friendTributeCount.day === day)
            return this.friendTributeCount;
        const saved = ctx.loadTributeCount?.();
        const count = saved?.uid === ctx.uId && saved.day === day ? saved.count : 0;
        this.friendTributeCount = { uid: ctx.uId, day, count };
        return this.friendTributeCount;
    }
    canBlessFarmFriend(ctx) {
        return !ctx.farm.noWish && !ctx.global.safeMode
            && this.friendWishLimitDay !== experienceDay((ctx.farmNowSec ?? ctx.nowSec)());
    }
    /** 0x6eea2a reads the wish after the friend farm home. */
    async blessFriendAfterFarmHome(ctx, friend, active) {
        if (!this.canBlessFarmFriend(ctx))
            return true;
        if (!active())
            return false;
        const wish = await ctx.cgi.getFriendWishIndex(friend.uid, friend.qq);
        if (!active())
            return false;
        if (wish.authExpired) {
            ctx.onAuthExpired(wish.message);
            return false;
        }
        if (wish.banUntil || wish.freqCooldownUntil)
            return false;
        return !this.canBlessFarmFriend(ctx) || !friendWishAcceptingBlessings(wish) || this.blessFriend(ctx, friend, active);
    }
    runAutoSale(ctx) {
        return runDesktopFarmAutoSale(ctx);
    }
    async runOwnFarmland(ctx, fl, confirmedPlantings, readSeasonHome, check) {
        const f = ctx.farm;
        const farmHome = ctx.rawFarmIndex ?? { farmlandStatus: fl };
        if (ctx.pluginOwnsOrdinaryLands?.())
            fl = [];
        const hasNativeVipSlots = Array.isArray(farmHome.newland);
        const legacyVip = (land) => isLegacyVipLand(land, hasNativeVipSlots);
        const emptyPlaces = [];
        // 0x709284 collects mature ordinary plots, then harvests mature VIP plots in one separate call.
        const ordinaryHarvest = [];
        const harvestNow = ctx.nowSec();
        const currentVip = () => workingVipLands(farmHome, (ctx.farmNowSec ?? ctx.nowSec)());
        const mayWriteVip = () => (ctx.canManageVipLands?.() ?? true) && !!currentVip();
        const vip = currentVip();
        const farmPlots = farmPlantingPlots(fl.map(land => legacyVip(land) ? undefined : land), vip ?? [], f);
        const plantPlots = (home, plots, empty, bag) => runDesktopFarmPlanting({
            cgi: ctx.cgi, now: (ctx.farmNowSec ?? ctx.nowSec)(), farmLevel: ctx.farmLevel,
            bag, plots, empty,
            timeCrops: ctx.rawTimeLands.flatMap((land) => land && typeof land === 'object'
                ? [{ cropId: num(land.a), stage: num(land.b), season: num(land.j) }] : []),
            demand: { catalog: ctx.gamedata, options: f, farm: home, ownerId: ctx.uId, workshopStock: this.workshopStock, workshopAccess: ctx.workshopAccess },
            seedLocked: ctx.seedLocked, readSeasonHome,
            cachedSeason: this.cachedPlantingSeason?.actor === ctx.uId ? this.cachedPlantingSeason.roster : undefined,
            withPlot: (plot, action) => plot.vip
                ? this.withVipLands(async () => mayWriteVip() && !this.busyVipSlots.has(plot.slot) ? action() : undefined) : action(),
            plant: async (plot, crop) => {
                const place = plot.slot - 1;
                if (plot.vip)
                    return ctx.cgi.farmPlantVipLand(plot.slot, crop.id);
                return ctx.cgi.farmPlanting(place, crop.id, ctx.uId);
            },
            onPlanted: (plot, crop) => {
                if (home === ctx.rawFarmIndex)
                    confirmedPlantings.push(crop.id);
                const label = `${plot.vip ? 'V' : ''}${plot.slot}号地播种`;
                ctx.noteAction(label);
                ctx.log('farm', `${label} [${crop.name}]`);
            },
            onVipBusy: (slot) => { if (ctx.isCurrentFarmSession?.() ?? true)
                this.busyVipSlots.add(slot); },
            waitingForSeason: this.waitingForPlantingSeason,
            onSeasonWaiting: (waiting) => { if (ctx.isCurrentFarmSession?.() ?? true)
                this.waitingForPlantingSeason = waiting; },
            onSeedShortage: (reason) => ctx.onPlantingStop?.(reason, home),
        });
        const restoreAfterTraining = async (home, place) => {
            if (!Array.isArray(home.farmlandStatus))
                return false;
            const rows = home.farmlandStatus;
            const separateVipSlots = Array.isArray(home.newland);
            const row = rows[place];
            if (!row || isLegacyVipLand(row, separateVipSlots) || experienceInteger(row.a) !== 0)
                return false;
            const plots = farmPlantingPlots(rows.map(land => isLegacyVipLand(land, separateVipSlots) ? undefined : land), workingVipLands(home, (ctx.farmNowSec ?? ctx.nowSec)()) ?? [], f);
            const plot = plots.find(entry => !entry.vip && entry.slot === place + 1);
            if (!plot?.plan.enabled)
                return true;
            const bagReply = await ctx.cgi.getUserSeed();
            if (!check(bagReply) || bagReply.banUntil || bagReply.freqCooldownUntil || !bagReply.ok || !Array.isArray(bagReply.data))
                return false;
            const stopped = await plantPlots(home, plots, [plot], bagReply.data);
            if (!stopped)
                return true;
            if (!('stopReason' in stopped))
                check(stopped);
            return false;
        };
        const helper = ctx.farmHelperExperience;
        const helperLast = helper?.mode === 'last_land' ? farmPlots.filter(plot => !plot.vip).at(-1) : undefined;
        const reservedHelperPlace = helperLast && helper?.queue(helperLast.slot - 1) ? helperLast.slot - 1 : undefined;
        const clearedVipSlots = new Set();
        const clearedForTraining = new Set();
        const helperHarvestStage = new Map();
        const hasMatureVip = vip?.some((land) => num(land?.cropId) > 0 && num(land?.cropStatus) === 6) ?? false;
        let refreshAtlas = fl.some((land) => land && num(land.b) === 7 && !legacyVip(land));
        for (const [place, land] of fl.entries()) {
            if (place === reservedHelperPlace)
                continue;
            if (!land || typeof land !== 'object' || num(land.b) !== 6)
                continue;
            const cropId = num(land.a);
            if (cropId <= 0)
                continue;
            if (legacyVip(land))
                continue;
            if (f.noHarvest) {
                const matureAt = ordinaryCropMaturesAt(land, ctx.gamedata.crop(cropId));
                if (matureAt === undefined || harvestNow < matureAt + f.noHarvestMinutes * 60)
                    continue;
            }
            ordinaryHarvest.push(place);
        }
        if (ordinaryHarvest.length) {
            const r = await ctx.cgi.farmHarvest(ordinaryHarvest.join(','), ctx.uId);
            if (!check(r))
                return false;
            if (r.ok && (ctx.onFarmAtlasReady || helper?.mode === 'after_scarify')) {
                const results = (Array.isArray(r.data) ? r.data : [r.data]);
                for (const entry of results) {
                    if (experienceInteger(entry?.code) !== 1 || !experienceReply({ ...r, data: entry }))
                        continue;
                    const place = experienceInteger(entry?.farmlandIndex) ?? (ordinaryHarvest.length === 1 ? ordinaryHarvest[0] : -1);
                    if (!ordinaryHarvest.includes(place))
                        continue;
                    const land = fl[place];
                    const count = ctx.gamedata.crop(num(land?.a))?.harvestNum;
                    refreshAtlas ||= count !== undefined && count > 0 && experienceInteger(land?.j) === count;
                    if (helper?.mode !== 'after_scarify')
                        continue;
                    const status = entry?.status;
                    const stage = experienceInteger(status?.cropStatus);
                    const harvestTimes = experienceInteger(status?.harvestTimes);
                    if (stage === 7 || (count && harvestTimes !== undefined && harvestTimes >= count)) {
                        helperHarvestStage.set(place, stage ?? 7);
                    }
                }
            }
            ctx.noteAction('收获普通地');
            ctx.log('farm', `收获第 ${ordinaryHarvest.map((place) => place + 1).join('、')} 号地：${replyMsg(r)}`);
            await sleep(160);
        }
        if (hasMatureVip) {
            const mayContinue = await this.withVipLands(async () => {
                if (!mayWriteVip())
                    return true;
                const r = await ctx.cgi.farmHarvestVipLands();
                if (!check(r) || r.banUntil || r.freqCooldownUntil)
                    return false;
                if (experienceInteger(experienceReply(r)?.ecode) === 0) {
                    refreshAtlas = true;
                    ctx.noteAction('收获VIP地');
                }
                ctx.log('farm', `收获VIP地：${replyMsg(r)}`);
                return true;
            });
            if (!mayContinue)
                return false;
        }
        if (refreshAtlas && ctx.onFarmAtlasReady && !await ctx.onFarmAtlasReady())
            return false;
        let helperTrainingPending = false;
        if (f.myHelp) {
            const batches = farmCareBatches(fl, this.friendLimits, hasNativeVipSlots);
            for (const { action, name, places } of batches) {
                const r = await ctx.cgi[action](places, ctx.uId, ctx.uId);
                if (!check(r))
                    return false;
                if (r.banUntil || r.freqCooldownUntil)
                    return true;
                ctx.noteAction(name);
                ctx.log('farm', `农场${name}：${replyMsg(r)}`);
                await sleep(140);
            }
        }
        for (let i = 0; i < fl.length; i++) {
            if (i === reservedHelperPlace)
                continue;
            const l = fl[i];
            if (!l || typeof l !== 'object')
                continue;
            const place = i;
            const cropId = num(l.a);
            const stage = num(l.b);
            if (legacyVip(l))
                continue;
            const harvestStage = helperHarvestStage.get(place);
            if (cropId > 0 && (stage === 7 || harvestStage !== undefined)) {
                const cname = ctx.gamedata.crop(cropId)?.name || CROP_NAMES[String(cropId)] || `作物#${cropId}`;
                // 当前地块训练并恢复播种后，再处理后续枯地。
                if (helperTrainingPending)
                    continue;
                const verifyClear = (f.autoFreshExpOnly && !!ctx.onTrainingPlotReady) || helper?.mode === 'after_scarify';
                const r = verifyClear ? await ctx.cgi.callNCOnce('Scarify', { place, ownerId: ctx.uId, uIdx: ctx.uId, cropStatus: harvestStage ?? 7 })
                    : await ctx.cgi.farmScarify(place, ctx.uId, 7);
                if (!check(r))
                    return false;
                if (r.banUntil || r.freqCooldownUntil)
                    return true;
                const cleared = !!ordinaryFarmPlotResult(r, place, 'Scarify');
                if (cleared)
                    ctx.noteAction(`翻地${place + 1}号地`);
                if (!cleared)
                    ctx.log('farm', `翻地第 ${place + 1} 号地 [${cname}]：${replyMsg(r)}`);
                const confirmedClear = verifyClear && cleared;
                const helperDispatched = confirmedClear && helper?.mode === 'after_scarify'
                    && helper.queue(place, (home) => restoreAfterTraining(home, place));
                helperTrainingPending ||= helperDispatched;
                if (!helperDispatched && cleared)
                    emptyPlaces.push(place);
                if (confirmedClear)
                    clearedForTraining.add(place);
                await sleep(160);
            }
            if (cropId <= 0 || stage === 0) {
                emptyPlaces.push(place);
            }
        }
        // 0x709532 clears each withered VIP plot after the ordinary clearing pass.
        const witheredVipSlots = vip ? vip.flatMap((land, index) => num(land?.cropId) > 0 && num(land?.cropStatus) === 7 ? [index + 1] : []) : [];
        if (witheredVipSlots.length) {
            const mayContinue = await this.withVipLands(async () => {
                for (const slot of witheredVipSlots) {
                    if (!mayWriteVip())
                        break;
                    if (this.busyVipSlots.has(slot))
                        continue;
                    const r = await ctx.cgi.farmScarifyVipLand(slot);
                    if (!check(r) || r.banUntil || r.freqCooldownUntil)
                        return false;
                    if (vipLandReceipt(r)) {
                        clearedVipSlots.add(slot);
                        ctx.noteAction(`翻地V${slot}`);
                    }
                    else
                        ctx.log('farm', `V${slot} 翻地：${replyMsg(r)}`);
                }
                return true;
            });
            if (!mayContinue)
                return false;
        }
        // 2c. 读取背包（供播种、点券补肥、补鱼食共用）
        const empty = farmPlots.filter((plot) => plot.vip
            ? mayWriteVip() && !this.busyVipSlots.has(plot.slot) && (!plot.cropId || !plot.stage || clearedVipSlots.has(plot.slot))
            : emptyPlaces.includes(plot.slot - 1));
        // 0x6fb6c9 and 0x6fbca6 give the physical last plot its own one-seed grass replenishment.
        const lastPlot = farmPlots.at(-1);
        const grassPlot = f.autoFreshExp && lastPlot && empty.includes(lastPlot) ? lastPlot : undefined;
        let trainingPlot;
        // 0x6fb84b and 0x6fbddc dispatch training before reading the plot's AutoPlant setting.
        if (f.autoFreshExpOnly && ctx.onTrainingPlotReady) {
            const candidate = empty.find((plot) => plot !== grassPlot
                && (plot.vip || !plot.cropId || !plot.stage || clearedForTraining.has(plot.slot - 1)));
            if (candidate && ctx.onTrainingPlotReady(candidate))
                trainingPlot = candidate;
        }
        const emptyFarmPlots = empty.filter((plot) => plot.plan.enabled && plot !== grassPlot && plot !== trainingPlot);
        const trainingDay = () => experienceDay((ctx.farmNowSec ?? ctx.nowSec)());
        const day = trainingDay();
        const blockedGrass = this.grassReplenishmentBlocked;
        const replenishGrass = grassPlot && !(blockedGrass?.day === day && blockedGrass.vip === grassPlot.vip && blockedGrass.slot === grassPlot.slot);
        if (!grassPlot)
            this.grassReplenishmentBlocked = undefined;
        const needBagCheck = emptyFarmPlots.length > 0 || replenishGrass;
        let bagList = [];
        let bagRead = false;
        if (needBagCheck) {
            const bagRes = await ctx.cgi.getUserSeed();
            if (!check(bagRes))
                return false;
            if (bagRes.ok && Array.isArray(bagRes.data)) {
                bagRead = true;
                bagList = bagRes.data.filter((x) => Boolean(x && typeof x === 'object'));
            }
        }
        // 2d. 普通地与 VIP 地共用已解析的逐块设置和种子库存。
        if (bagRead) {
            const stopped = await plantPlots(ctx.rawFarmIndex, farmPlots, emptyFarmPlots, bagList);
            if (stopped && 'stopReason' in stopped)
                return false;
            if (stopped && !check(stopped))
                return false;
            if (stopped?.banUntil || stopped?.freqCooldownUntil)
                return true;
        }
        if (grassPlot && replenishGrass && bagRead && !ctx.seedLocked?.('plant', 40)) {
            const place = grassPlot.slot - 1;
            const active = () => trainingDay() === day && !ctx.seedLocked?.('plant', 40) && (!grassPlot.vip || mayWriteVip());
            const replenish = async () => {
                if (!active())
                    return true;
                let seeds = bagList;
                if (confirmedPlantings.includes(40)) {
                    const fresh = await ctx.cgi.getUserSeed();
                    if (!check(fresh) || fresh.banUntil || fresh.freqCooldownUntil)
                        return false;
                    if (!fresh.ok || !Array.isArray(fresh.data))
                        return true;
                    seeds = fresh.data;
                }
                const grass = farmGrassSeedCount(seeds, true);
                if (grass === undefined || !active())
                    return true;
                this.grassReplenishmentBlocked = { day, slot: grassPlot.slot, vip: grassPlot.vip };
                if (grass === 0) {
                    const bought = await ctx.cgi.callNCOnce('BuySeed', { cId: 40, number: 1 });
                    if (!check(bought) || bought.banUntil || bought.freqCooldownUntil)
                        return false;
                    if (!confirmedExperienceWrite(bought))
                        return true;
                }
                if (!active())
                    return true;
                const planted = grassPlot.vip ? await ctx.cgi.farmPlantVipLand(grassPlot.slot, 40)
                    : await ctx.cgi.callNCOnce('Planting', { place, cId: 40, ownerId: ctx.uId, uIdx: ctx.uId, __gact: 1007002 });
                if (!check(planted) || planted.banUntil || planted.freqCooldownUntil)
                    return false;
                const vipReceipt = planted.data;
                const result = grassPlot.vip
                    ? (planted.ok && ranchTextIsZero(vipReceipt?.ecode) ? vipReceipt : undefined)
                    : ordinaryFarmPlotResult(planted, place);
                if (result) {
                    confirmedPlantings.push(40);
                    ctx.noteAction(`${grassPlot.vip ? 'V' : ''}${grassPlot.slot}号地补种牧草`);
                    if (ranchTextIsZero(result.exp))
                        this.markPlantingExperienceFull(day);
                }
                return true;
            };
            if (!await (grassPlot.vip ? this.withVipLands(replenish) : replenish()))
                return false;
        }
    }
    /** Call within the account's ordinary land queue. */
    async runLandDevelopment(ctx, check, scope = 'all') {
        const { farm: f, rawFarmIndex: home } = ctx;
        if (!home || !Array.isArray(home.farmlandStatus))
            return;
        const plotColors = (home, lands) => {
            const separateVipSlots = Array.isArray(home.newland);
            const vipLands = workingVipLands(home, (ctx.farmNowSec ?? ctx.nowSec)());
            return [
                ...lands.flatMap(land => isLegacyVipLand(land, separateVipSlots) ? [] : [num(land?.bitmap2)]),
                ...(vipLands ?? []).map(land => num(land?.bitmap)),
            ];
        };
        let colors = plotColors(home, home.farmlandStatus);
        let level = ctx.farmLevel ?? farmHomeLevel(home) ?? 0;
        const user = home.user;
        const wallet = {
            money: ranchOptionalInt64(user?.money ?? home.money),
            coupon: ranchOptionalInt64(user?.coupon ?? home.coupon),
        };
        const refreshLand = async () => {
            if (!ctx.refreshFarmAfterLandChange)
                return true;
            const home = await ctx.refreshFarmAfterLandChange(check);
            if (!Array.isArray(home?.farmlandStatus))
                return false;
            colors = plotColors(home, home.farmlandStatus);
            const account = home.user;
            level = farmHomeLevel(home) ?? level;
            wallet.money = ranchOptionalInt64(account?.money ?? home.money) ?? wallet.money;
            wallet.coupon = ranchOptionalInt64(account?.coupon ?? home.coupon) ?? wallet.coupon;
            return true;
        };
        for (const [option, act, label, params] of scopedLandUpgrades(scope)) {
            if (ctx.canManageOwnLands?.() === false || ctx.pluginOwnsOrdinaryLands?.())
                break;
            if (!f[option])
                continue;
            const currency = act === 'OpenPurpleLand' ? 'coupon' : 'money';
            if (act === 'OpenLand') {
                // 0x6f0198 sizes the owner's array from farmlandStatus plus active VIP newland.
                const plotCount = colors.length;
                if (plotCount === 30)
                    continue;
                const quote = await ctx.cgi.callNC('CheckNewLand', {});
                if (!check(quote) || quote.banUntil || quote.freqCooldownUntil)
                    return false;
                const terms = quote.data;
                const required = ranchOptionalInt64(terms?.level);
                const cost = ranchOptionalInt64(terms?.money);
                // 0x700c7f: starting at 24 plots, the quoted "level" means farm experience.
                const usesLevel = plotCount < 24;
                const progress = usesLevel ? ranchInventoryInt64(level) : ranchOptionalInt64(user?.exp ?? home.exp);
                if (ranchInventoryInt64(terms?.code) !== 1n || required === undefined || progress === undefined
                    || cost === undefined || wallet.money === undefined
                    || ctx.canManageOwnLands?.() === false)
                    continue;
                if (progress < required || wallet.money < cost) {
                    ctx.log('farm', `扩地条件不足：要求：${terms?.level}${usesLevel ? '级' : '经验'} 金币：${terms?.money}`);
                    continue;
                }
                const confirmation = await ctx.cgi.callNCOnce(act, params);
                if (!check(confirmation) || confirmation.banUntil || confirmation.freqCooldownUntil)
                    return false;
                // Starting at plot 25, the logger reads the confirmation code with the original quoted price.
                const result = usesLevel ? terms : confirmation.data;
                // 0x700d05 retains EAX; 0x700d1f sign-extends it before writing money to the confirmation.
                const recordedCost = usesLevel ? cost : BigInt.asIntN(32, cost);
                wallet.money = BigInt.asIntN(64, wallet.money - recordedCost);
                if (ranchInventoryInt64(result?.code) === 1n) {
                    ctx.noteAction(label);
                    ctx.log('farm', `扩建土地成功 金币-${landUpgradeLogPrice(recordedCost)}`);
                }
                if (!await refreshLand())
                    break;
                continue;
            }
            const tierQuote = act === 'OpenBlackLand' || act === 'OpenGoldLand' || act === 'OpenPurpleLand';
            if (tierQuote) {
                if (level < 40)
                    continue;
                // 原版金地、紫晶地将已经达标的地块计入第二轮计数。
                if (act === 'OpenBlackLand' && !colors.includes(1))
                    continue;
                if (act === 'OpenGoldLand' && (colors.every(color => color === 4) || !colors.some(color => color === 2 || color === 4)))
                    continue;
                if (act === 'OpenPurpleLand' && (colors.every(color => color >= 8) || !colors.some(color => color >= 4)))
                    continue;
                const quote = await ctx.cgi.callNC(act, { op: 0 });
                if (!check(quote) || quote.banUntil || quote.freqCooldownUntil)
                    return false;
                const terms = quote.data;
                if (!terms || ranchInventoryInt64(terms.code) !== 1n)
                    continue;
                const cost = ranchOptionalInt64(terms[currency]);
                const place = ranchOptionalInt64(terms.place);
                const required = ranchOptionalInt64(terms.level);
                const cd = ranchInventoryInt64(terms.cd);
                const balance = wallet[currency];
                const landName = act === 'OpenPurpleLand' ? '紫晶地' : label.slice(2);
                if (cd !== 0n && cd !== 86400n) {
                    ctx.log('farm', `24小时内已经开过${landName}，第二次开${landName}将花费翻倍金币，为您自动取消`);
                    continue;
                }
                if (ctx.canManageOwnLands?.() === false)
                    continue;
                if (cost === undefined || balance === undefined || cost > balance
                    || place === undefined || place >= 30n
                    || (currency === 'money' && (required === undefined || required > level))) {
                    ctx.log('farm', currency === 'money'
                        ? `升级下一块${landName}。要求：${terms.level ?? ''}级 金币：${terms.money ?? ''}`
                        : `升级下一块紫晶地需要点券：${terms.coupon ?? ''}`);
                    continue;
                }
                const confirmation = await ctx.cgi.callNCOnce(act, params);
                if (!check(confirmation) || confirmation.banUntil || confirmation.freqCooldownUntil)
                    return false;
                // All three desktop handlers keep the quote object through confirmation and reload the home.
                wallet[currency] = BigInt.asIntN(64, balance - cost);
                ctx.noteAction(label);
                ctx.log('farm', `升级${landName}成功 ${currency === 'money' ? '金币' : '点券'}-${landUpgradeLogPrice(cost)}`);
                if (!await refreshLand())
                    break;
                continue;
            }
            const crystal = act === 'OpenBlueLand' || act === 'OpenBlackGoldLand';
            if (crystal) {
                const target = act === 'OpenBlueLand' ? 16 : 32;
                if (level < 40 || colors.every((color) => color >= target)
                    || !colors.some((color) => color >= target || color === target / 2))
                    continue;
                // The desktop recursively queries the next upgrade before each caller reloads the farm.
                let pendingReads = 0;
                while (ctx.canManageOwnLands?.() !== false) {
                    const quote = await ctx.cgi.callNC(act, { op: 0 });
                    if (!check(quote) || quote.banUntil || quote.freqCooldownUntil)
                        return false;
                    const terms = quote.data;
                    if (!terms || !ranchTextIsZero(terms.ecode) || ctx.canManageOwnLands?.() === false)
                        break;
                    const write = await ctx.cgi.callNCOnce(act, params);
                    if (!check(write) || write.banUntil || write.freqCooldownUntil)
                        return false;
                    // 0x7212c4 keeps the quote for logging and accounting. 0x7215e8 parses the confirmation.
                    const blue = act === 'OpenBlueLand';
                    const result = blue ? terms : write.data;
                    if (blue && wallet.coupon !== undefined)
                        wallet.coupon = BigInt.asIntN(64, wallet.coupon - ranchInventoryInt64(terms.coupon));
                    if (result && ranchInventoryInt64(result.code) === 1n) {
                        let message = '';
                        if (blue) {
                            message = `升级蓝晶地成功 点券-${landUpgradeLogPrice(ranchInventoryInt64(result.coupon))} 白色营养液-${ranchInventoryInt32(result.bai)} 黄色营养液-${ranchInventoryInt32(result.huang)} 红色营养液-${ranchInventoryInt32(result.red)}`;
                        }
                        else {
                            const crop = ctx.gamedata.crop(ranchInventoryInt32(result.cropid));
                            if (crop)
                                message = `升级黑晶地成功 获得${crop.name}×1 七彩精华-${ranchInventoryInt32(result.qicai)} 三色精华-${ranchInventoryInt32(result.sanse)} 红晶石-${ranchInventoryInt32(result.red)} 蓝晶石-${ranchInventoryInt32(result.lan)}`;
                        }
                        if (message) {
                            ctx.noteAction(label);
                            ctx.log('farm', message);
                        }
                    }
                    pendingReads++;
                    if (!(blue ? ctx.farm.openBlueLand : ctx.farm.openBlackGoldLand) || ctx.pluginOwnsOrdinaryLands?.())
                        break;
                }
                for (let read = 0; read < pendingReads; read++) {
                    if (!await refreshLand())
                        return;
                }
                continue;
            }
            if (act === 'OpenRedLand') {
                if (level < 28 || colors.length < 18 || colors.every(color => color > 0))
                    continue;
                const quote = await ctx.cgi.callNC('CheckNewRedLand', {});
                if (!check(quote) || quote.banUntil || quote.freqCooldownUntil)
                    return false;
                const terms = quote.data;
                if (quote.raw.includes('不足')) {
                    ctx.log('farm', `升级红土地失败。要求：${terms?.level ?? ''}级 金币：${terms?.money ?? ''}`);
                    continue;
                }
                const required = ranchOptionalInt64(terms?.level);
                const cost = ranchOptionalInt64(terms?.money);
                const place = ranchOptionalInt64(terms?.place);
                const balance = wallet.money;
                if (required === undefined || required > level || cost === undefined
                    || balance === undefined || cost > balance || place === undefined || place >= 30n
                    || ctx.canManageOwnLands?.() === false)
                    continue;
                const confirmation = await ctx.cgi.callNCOnce(act, params);
                if (!check(confirmation) || confirmation.banUntil || confirmation.freqCooldownUntil)
                    return false;
                // 0x7012a4 passes the parsed quote to the logger and subtracts its price.
                wallet.money = BigInt.asIntN(64, balance - cost);
                if (ranchInventoryInt64(terms?.code) === 1n) {
                    ctx.noteAction(label);
                    ctx.log('farm', `升级红土地成功 金币-${landUpgradeLogPrice(cost)}`);
                }
                continue;
            }
        }
    }
    async runMagicTower(ctx, check) {
        const f = ctx.farm;
        const active = () => ctx.canRunMagicTower?.() ?? true;
        const readTowerHome = () => ctx.readMagicTowerHome?.() ?? ctx.cgi.getMagicTower();
        const feed = (home) => !f.mpTowerNoFeed && active() ? ctx.feedMagicTowerGuards?.(home) : undefined;
        let passes = 0;
        let progressed = false;
        const prepare = (retreatFloor, initialReply) => prepareDesktopMagicTower({
            cgi: ctx.cgi,
            readHome: readTowerHome,
            initialReply,
            retreatFloor,
            active,
            onPass: () => { passes++; },
            onUnlock: (slots) => {
                progressed = true;
                ctx.noteAction('通天塔解锁出战槽');
                ctx.log('farm', `通天塔解锁第 ${slots} 个出战槽`);
            },
            onRetreat: async (layer, home) => {
                progressed = true;
                ctx.noteAction('通天塔下降五层');
                ctx.log('farm', `通天塔从第 ${layer} 层下降五层`);
                return feed(home);
            },
        });
        let prepared = await prepare(f.autoDown5 ? f.autoDown5Floor : undefined);
        let home = prepared.home;
        let poolHome = ctx.magicPoolHome;
        const adjustRoster = async (mode) => {
            if (!home || !poolHome || !active() || (mode === 'restore' && f.mpNoUp))
                return;
            const roster = await moveDesktopMagicTowerRoster({
                cgi: ctx.cgi, towerHome: home, poolHome, mode, squad: f.autoMpTowerSquad, active,
                onMove: (side, command, index) => {
                    const where = side === 'tower' ? '通天塔' : '魔法池';
                    const action = command === 'up' ? '上阵' : '下阵';
                    ctx.noteAction(`${where}守卫${action}`);
                    ctx.log('farm', `${where}守卫 #${index} ${action}`);
                },
            });
            home = roster.towerHome;
            poolHome = roster.poolHome;
            return roster.stopped;
        };
        const firstGuard = () => Array.isArray(home?.show) ? experienceInteger(home.show[0]) ?? 0 : 0;
        while (active()) {
            if (prepared.stopped && !check(prepared.stopped))
                return false;
            home = prepared.home;
            if (!home)
                return true;
            const attempts = experienceInteger(home.vt1133);
            const continuing = passes > 1 && firstGuard() > 0;
            if (attempts !== undefined && ((!continuing && attempts < 50) || magicTowerRestWindow(ctx.farmNowSec?.() ?? ctx.nowSec()))) {
                const restored = await adjustRoster('restore');
                return !restored || check(restored);
            }
            if (attempts !== undefined && (passes === 1 || firstGuard() === 0)) {
                const stopped = await adjustRoster('deploy');
                if (stopped)
                    return check(stopped);
            }
            if (!home || !active() || (attempts !== undefined && firstGuard() <= 0))
                return true;
            const layer = experienceInteger(home.layer);
            const stopped = await feed(home);
            if (stopped && !check(stopped))
                return false;
            const exploration = await exploreDesktopMagicTower({
                cgi: ctx.cgi, home, onlyBoss: f.onlyBoss, active,
                battleLossLimit: f.autoDown5Blood ? f.autoDown5BloodPct : undefined,
                onBattleWon: async () => home && feed(home),
                onDig: (index) => {
                    progressed = true;
                    ctx.noteAction('通天塔探索');
                    ctx.log('farm', `通天塔探索第 ${index} 格`);
                },
                onAdvance: () => {
                    ctx.noteAction('通天塔升层');
                    ctx.log('farm', '通天塔进入下一层');
                },
            });
            if (exploration.stopped && !check(exploration.stopped))
                return false;
            if (!active())
                return true;
            if (exploration.withdrawal && layer !== undefined) {
                const cause = exploration.withdrawal.cause === 'defeat' ? '战斗失败' : `我方战斗损血 ${exploration.withdrawal.damage} 点`;
                if (layer < 6) {
                    ctx.onMagicTowerOptions?.({ autoMpTower: false });
                    ctx.log('farm', `通天塔第 ${layer} 层${cause}，停止自动刷塔`);
                    const restored = await adjustRoster('restore');
                    if (restored && !check(restored))
                        return false;
                    if (active() && firstGuard() > 0)
                        ctx.onReturnToMagicPool?.(progressed);
                    return true;
                }
                ctx.onMagicTowerOptions?.({ autoDown5: true, autoDown5Floor: layer });
                ctx.log('farm', `通天塔第 ${layer} 层${cause}，开启指定层撤退`);
                prepared = await prepare(layer);
                continue;
            }
            if (exploration.readHome || exploration.withdrawal) {
                const reply = await readTowerHome();
                if (!check(reply))
                    return false;
                const fresh = experienceReply(reply);
                if (!fresh || !active())
                    return true;
                home = fresh;
                const nextLayer = experienceInteger(fresh.layer);
                if (exploration.attemptedAdvance && layer !== undefined && nextLayer !== undefined && nextLayer > layer) {
                    progressed = true;
                    prepared = await prepare(f.autoDown5 ? f.autoDown5Floor : undefined, reply);
                    continue;
                }
            }
            if (exploration.exhausted || experienceInteger(home.vt1133) === 0) {
                const restored = await adjustRoster('restore');
                if (restored && !check(restored))
                    return false;
            }
            if (active() && firstGuard() > 0)
                ctx.onReturnToMagicPool?.(progressed && !exploration.stopped && !exploration.readHome);
            return true;
        }
        return true;
    }
    useFriendDay(day) {
        this.friendLimits.useDay(day);
        if (this.friendSeasonDay !== day) {
            this.friendSeasonDay = day;
            this.friendSeasonSeeds = undefined;
        }
    }
    mayStealFriendCrop(farm) {
        return !this.friendLimits.cropFull && (!farm.noScrounge || (!farm.hbNoScroungeSeed && this.friendLimits.seasonReplies < 3));
    }
    async withFarmFriendBatch(run, wait = false) {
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
            this.friendBatch = undefined;
        }
    }
    friendLandDue(ctx, uid, land, now, maySteal) {
        const crop = (id) => ctx.gamedata.crop(id);
        const canSteal = (plot, info) => canStealFriendCrop(plot, info, ctx.farm, land.fedDog, () => {
            const tags = ctx.gamedata.cropShopTags(info.id);
            return tags.order || tags.work;
        });
        if (maySteal && this.armedFriendLands.get(uid) === land
            && friendCropMaturesBy(land.lands, ctx.uId, crop, land.observedAt, now, canSteal, land.nativeHarvestTimes))
            return true;
        const timing = farmFriendLandTiming(land, { uid, actor: ctx.uId, crop, canSteal });
        if (!timing || timing.maturity === null)
            return false;
        const remaining = timing.maturity - now;
        if (remaining > 0) {
            if (remaining < 10)
                this.armedFriendLands.set(uid, land);
            else
                this.armedFriendLands.delete(uid);
            return false;
        }
        const key = BigInt(uid);
        const minuteOffset = Number(key % 60n);
        if (!this.friendIsActive(uid, ctx.uId, now, timing.maturity, ctx.gamedata)) {
            this.armedFriendLands.delete(uid);
            const hour = new Date((now + 8 * 3600) * 1000).getUTCHours();
            const hours = key % 2n === 0n ? 24 : 48;
            return hour === Number(key % 24n) + 1 && Math.abs(now - land.observedAt) >= (hours * 60 + minuteOffset) * 60;
        }
        if (timing.hasAvailableCrop && land.observedAt < timing.maturity)
            this.armedFriendLands.set(uid, land);
        if (timing.retryAt !== null)
            return now >= timing.retryAt;
        return Math.abs(now - land.observedAt) >= ((Number(key % 24n) + 1) * 60 + minuteOffset) * 60;
    }
    friendPondDue(ctx, uid, pond, now, maySteal) {
        const catalog = (id) => ctx.gamedata.fish(id);
        if (maySteal && this.armedFriendPonds.get(uid) === pond
            && desktopFriendFishMaturesAt(pond.fish, ctx.uId, ctx.farm.onlyDqFish, catalog, pond.observedAt, pond.observedAt, pond.nativeHarvestTimes) <= now)
            return true;
        const selected = desktopFriendFishSelection(pond.fish, ctx.uId, catalog, pond.observedAt, pond.nativeHarvestTimes);
        if (!selected)
            return false;
        const remaining = selected.maturity - now;
        if (remaining > -31 * 86_400 && (remaining > 0 ? remaining < 10 : pond.observedAt < selected.maturity || !selected.unavailable)) {
            this.armedFriendPonds.set(uid, pond);
        }
        else {
            this.armedFriendPonds.delete(uid);
        }
        if (remaining > 0 || remaining <= -31 * 86_400)
            return false;
        const lastRead = Math.max(pond.observedAt, this.lastPondVisits.get(uid) ?? 0);
        return Math.abs(now - lastRead) >= (60 + Number(BigInt(uid) % 60n)) * 60;
    }
    /** 0x6fe3b3 / 0x6f3526 test array length after the land parser resizes it. */
    friendLandVisitDue(ctx, uid, now = (ctx.farmNowSec ?? ctx.nowSec)()) {
        const land = this.friendLands.get(uid);
        if (this.timedLandVisits.get(uid) === now || (land?.lands.length === 0 && land.observedAt === now))
            return false;
        if (!land?.lands.length)
            return true;
        const farm = ctx.farm;
        return (farm.oneKeyPreset !== '安全' || this.armedFriendLands.get(uid) === land)
            && this.friendLandDue(ctx, uid, land, now, !farm.noScrounge && this.mayStealFriendCrop(farm));
    }
    /** 0x6fe433 tests the fish count, its mark and the activity fallback after land returns. */
    startupPondDue(ctx, uid) {
        const now = (ctx.farmNowSec ?? ctx.nowSec)();
        if (this.friendLimits.fishFull || this.lastPondVisits.get(uid) === now)
            return false;
        const pond = this.friendPonds.get(uid);
        if (pond)
            return (ctx.farm.oneKeyPreset !== '安全' || this.armedFriendPonds.get(uid) === pond)
                && this.friendPondDue(ctx, uid, pond, now, !ctx.farm.noFish);
        const cropAt = this.selectedFriendCropMaturity(uid, ctx.uId, { ...ctx.farm, noScrounge: false }, ctx.gamedata);
        return this.friendIsActive(uid, ctx.uId, now, cropAt, ctx.gamedata);
    }
    /** 0x7155e8 visits all marked crop friends, then at most one marked pond. */
    async runDueFarmFriends(ctx) {
        const f = ctx.farm;
        if (this.friendBatch || !this.friendRosterReady(ctx.uId) || ctx.isCurrentFarmSession?.() === false
            || ctx.global.safeMode)
            return true;
        const now = (ctx.farmNowSec ?? ctx.nowSec)();
        this.useFriendDay(experienceDay(now));
        let season;
        const readSeason = () => season ??= ctx.cgi.callNC('NCHBHome', {});
        const check = (reply) => ctx.isCurrentFarmSession?.() !== false && checkFarmWorkReply(ctx, reply);
        if (this.initialFriendSweepPending) {
            return this.withFarmFriendBatch(() => this.visitStartupFarmFriends(ctx, readSeason, check));
        }
        if (f.oneKeyPreset === '安全')
            return true;
        let whiteList;
        const mayReadPond = !this.friendLimits.fishFull;
        const batch = [];
        let pondVisit;
        for (const fr of this.farmFriends) {
            if (this.notFriendUids.has(fr.uid) || (f.lowLevel && fr.farmLevel < f.lowLevelValue))
                continue;
            const visitLand = this.friendLandVisitDue(ctx, fr.uid, now);
            const pond = this.friendPonds.get(fr.uid);
            const visitFish = mayReadPond && pond !== undefined && this.lastPondVisits.get(fr.uid) !== now
                && this.friendPondDue(ctx, fr.uid, pond, now, !f.noFish);
            if (!visitLand && !visitFish)
                continue;
            const isWhite = friendInWhiteList(whiteList ??= ctx.whiteList, fr.qq, fr.uid);
            if (isWhite && f.ncWhiteNoScrounge)
                continue;
            if (visitLand)
                batch.push({ fr, isWhite, visitLand: true, visitFish: false });
            if (visitFish && !pondVisit)
                pondVisit = { fr, isWhite, visitLand: false, visitFish: true };
        }
        if (pondVisit)
            batch.push(pondVisit);
        if (batch.length === 0)
            return true;
        return this.withFarmFriendBatch(() => this.visitFarmFriends(ctx, batch, readSeason, check, 'timed'));
    }
    async visitStartupFarmFriends(ctx, readSeason, check) {
        const active = () => this.friendRosterReady(ctx.uId) && ctx.isCurrentFarmSession?.() !== false
            && ctx.canWorkFriends?.() !== false && !ctx.global.safeMode;
        if (!this.initialFriendSweepPending || !active())
            return true;
        const hand = this.initialFriendHand;
        if (hand) {
            const marked = this.selectFarmSmallHandVisits(ctx, hand, this.farmFriends);
            if (marked.length && !await this.visitFarmFriends(ctx, marked, readSeason, check, 'smallHand'))
                return false;
            if (!active())
                return false;
            this.initialFriendHand = undefined;
        }
        // 0x6fe1cf runs before the level and cache checks, including for a row that will be skipped.
        const whiteList = ctx.whiteList;
        const startup = this.farmFriends.map(fr => ({ fr, isWhite: friendInWhiteList(whiteList, fr.qq, fr.uid),
            visitLand: true, visitFish: true }));
        const keep = await this.visitFarmFriends(ctx, startup, readSeason, check, 'startup');
        if (keep && active()) {
            this.initialFriendSweepPending = false;
            this.startupRosterRefreshPending = true;
        }
        return keep;
    }
    async completeFarmFriendStartup(ctx) {
        if (!ctx.uId || !this.friendRosterReady(ctx.uId) || ctx.isCurrentFarmSession?.() === false)
            return true;
        this.useFriendDay(experienceDay((ctx.farmNowSec ?? ctx.nowSec)()));
        let season;
        const readSeason = () => season ??= ctx.cgi.callNC('NCHBHome', {});
        const check = (reply) => ctx.isCurrentFarmSession?.() !== false && checkFarmWorkReply(ctx, reply);
        if (ctx.global.safeMode)
            this.startupRosterRefreshPending = true;
        else if (!await this.withFarmFriendBatch(() => this.visitStartupFarmFriends(ctx, readSeason, check), true))
            return false;
        return this.runFarmFriendMaintenance(ctx, () => this.readFriendRoster(ctx.cgi), check);
    }
    async visitCheckedSmallHand(ctx, roster, reply) {
        return this.withFarmFriendBatch(async () => {
            const active = () => ctx.isCurrentFarmSession?.() !== false && ctx.canWorkFriends?.() !== false && !ctx.global.safeMode;
            if (!ctx.uId || !active())
                return true;
            this.prepareFriendSession(ctx.uId);
            this.useFriendDay(experienceDay((ctx.farmNowSec ?? ctx.nowSec)()));
            const hand = this.rememberFarmSmallHand(reply, roster);
            if (!hand)
                return true;
            const batch = this.selectFarmSmallHandVisits(ctx, hand, roster);
            let season;
            return this.visitFarmFriends(ctx, batch, () => season ??= ctx.cgi.callNC('NCHBHome', {}), (response) => active() && checkFarmWorkReply(ctx, response), 'smallHand');
        }, true);
    }
    /** 0x769bf1 advances the timer even when rest, the help quota or the option suppresses the job. */
    async runPeriodicFriendSmallHand(ctx, readRoster = () => this.readFriendRoster(ctx.cgi)) {
        if (!ctx.uId || this.friendStartupRequest || this.initialFriendHandPending)
            return true;
        this.prepareFriendSession(ctx.uId);
        this.useFriendDay(experienceDay((ctx.farmNowSec ?? ctx.nowSec)()));
        const now = Date.now();
        if (now - this.lastFriendScanAt < Math.max(5, ctx.farm.helpScanMinutes || 60) * 60_000)
            return true;
        this.lastFriendScanAt = now;
        const active = () => this.friendActor === ctx.uId && ctx.isCurrentFarmSession?.() !== false
            && ctx.canWorkFriends?.() !== false && !ctx.global.safeMode;
        if (!active() || !ctx.farm.helpScan || (ctx.farm.oneKeyPreset !== '安全' && this.friendLimits.helpFull))
            return true;
        const finish = this.smallHandJobs.begin('automatic');
        if (!finish)
            return true;
        try {
            if (!this.friendRosterLoaded) {
                const roster = await readRoster();
                if (!active() || this.friendStartupRequest)
                    return true;
                if (!checkFarmWorkReply(ctx, roster))
                    return false;
                if (!roster.ok || roster.banUntil || roster.freqCooldownUntil || !Array.isArray(roster.data))
                    return true;
                this.rememberFarmFriendRoster(parseFarmFriendRoster(roster.data, ctx.uId, ctx.qq));
            }
            const reply = await this.readFarmSmallHand(ctx.cgi, ctx.uId, this.farmFriends);
            if (!active())
                return true;
            if (!checkFarmWorkReply(ctx, reply))
                return false;
            if (reply.banUntil || reply.freqCooldownUntil)
                return true;
            return await this.visitCheckedSmallHand(ctx, this.farmFriends, reply);
        }
        finally {
            finish();
        }
    }
    selectFarmSmallHandVisits(ctx, hand, friends) {
        const f = ctx.farm;
        const mayHelp = f.friendHelp && !this.friendLimits.helpFull;
        const maySteal = this.mayStealFriendCrop(f);
        const mayFish = !f.noFish && !this.friendLimits.fishFull;
        const whiteList = ctx.whiteList;
        const wishes = this.canBlessFarmFriend(ctx) ? wishScanTargets(hand, friends) : undefined;
        return nativeSmallHandFriends(friends, hand).flatMap((fr) => {
            if (this.notFriendUids.has(fr.uid) || (f.lowLevel && fr.farmLevel < f.lowLevelValue))
                return [];
            const isWhite = friendInWhiteList(whiteList, fr.qq, fr.uid);
            const stealingBlocked = isWhite && f.ncWhiteNoScrounge;
            const helping = mayHelp && !(isWhite && f.ncWhiteNoHelp);
            const otherLand = f.autoBad && !(isWhite && f.ncWhiteNoBad);
            const land = this.friendLands.get(fr.uid);
            const pond = this.friendPonds.get(fr.uid);
            const work = farmSmallHandWork(farmSmallHandFriend(hand, fr.uid), {
                helping, tribute: f.shangGong, landReadAt: land?.observedAt, fishReadAt: pond?.observedAt,
                landEnabled: helping || (maySteal && !stealingBlocked) || otherLand || f.shangGong,
                fishEnabled: mayFish && !stealingBlocked, emptyLand: !land?.lands.length,
            });
            const readLandForWish = wishes?.has(fr.uid) === true;
            const visits = work.map(kind => ({ fr, isWhite, visitLand: kind === 'land', visitFish: kind === 'fish',
                readLandForWish: kind === 'land' && readLandForWish }));
            if (readLandForWish && !work.includes('land'))
                visits.push({ fr, isWhite, visitLand: false, visitFish: false, readLandForWish });
            return visits;
        });
    }
    async visitFarmFriends(ctx, batch, readSeasonHome, check, source) {
        const f = ctx.farm;
        const currentFriendSession = () => this.friendActor === ctx.uId && ctx.isCurrentFarmSession?.() !== false
            && ctx.canWorkFriends?.() !== false;
        const currentFriendDay = () => experienceDay((ctx.farmNowSec ?? ctx.nowSec)());
        const cropById = (id) => ctx.gamedata.crop(id);
        const fishById = (id) => ctx.gamedata.fish(id);
        const maySteal = () => this.mayStealFriendCrop(f);
        const mayHelp = () => f.friendHelp && !this.friendLimits.helpFull;
        const mayFish = () => !f.noFish && !this.friendLimits.fishFull;
        let helped = 0;
        let stolen = 0;
        let scanned = 0;
        let startupCount = 0;
        for (const { fr, isWhite, visitLand, visitFish, readLandForWish } of batch) {
            if (!currentFriendSession())
                return false;
            // With a zero divisor, the desktop per-row exception handler advances before visiting this friend.
            if (source === 'startup' && f.scanFriendRest && f.scanFriendEvery === 0)
                continue;
            const rest = source === 'startup' ? desktopRosterRestSeconds(f, startupCount) : 0;
            if (rest) {
                startupCount++;
                ctx.log('farm', `首次翻阅好友农场，休息 ${rest} 秒`);
                await sleep(rest * 1000);
                if (!currentFriendSession())
                    return false;
            }
            if (this.notFriendUids.has(fr.uid) || (source === 'startup' && f.lowLevel && fr.farmLevel < f.lowLevelValue))
                continue;
            const helpFriend = () => mayHelp() && !(isWhite && f.ncWhiteNoHelp);
            const stealFriend = () => maySteal() && !(isWhite && f.ncWhiteNoScrounge);
            const badFriend = f.autoBad && !(isWhite && f.ncWhiteNoBad);
            const mayReadLand = () => (readLandForWish && this.canBlessFarmFriend(ctx))
                || (visitLand && (source === 'startup' ? this.friendLandVisitDue(ctx, fr.uid)
                    : source === 'timed' || helpFriend() || stealFriend() || badFriend || f.shangGong));
            let readLand = mayReadLand();
            const readPond = () => visitFish && (source === 'startup' ? this.startupPondDue(ctx, fr.uid)
                : source === 'timed' ? !this.friendLimits.fishFull : mayFish());
            if (readLand && source !== 'timed') {
                await sleep(1000);
                if (!currentFriendSession())
                    return false;
                if (this.notFriendUids.has(fr.uid))
                    continue;
                readLand = mayReadLand();
            }
            const pondOnly = !readLand && readPond();
            if (!readLand && !pondOnly)
                continue;
            scanned++;
            const owner = fr.uid;
            if (source !== 'smallHand' && readLand)
                this.timedLandVisits.set(owner, (ctx.farmNowSec ?? ctx.nowSec)());
            if (source === 'startup' && readLand)
                startupCount++;
            const readFriend = () => ctx.cgi.farmGetFriendIndex(owner, fr.qq);
            const fIdx = readLand ? await readFarmWithOutput(ctx.cgi, readFriend, {
                actor: ctx.uId,
                owner,
                nowSec: ctx.farmNowSec ?? ctx.nowSec,
                crop: cropById,
            }) : undefined;
            if (!currentFriendSession())
                return false;
            if (fIdx && !check(fIdx))
                return false;
            if (fIdx?.banUntil || fIdx?.freqCooldownUntil)
                return true;
            if (fIdx?.notFriend) {
                this.forgetFriendSnapshot(owner);
                ctx.log('farm', `【${fr.nick}】已非好友，自动跳过`);
                continue;
            }
            if (fIdx?.ok && fIdx.data && typeof fIdx.data === 'object') {
                const fd = fIdx.data;
                const lands = Array.isArray(fd.farmlandStatus) ? fd.farmlandStatus : [];
                const snapshot = farmFriendLandSnapshot(fIdx, owner, (ctx.farmNowSec ?? ctx.nowSec)());
                if (snapshot)
                    this.rememberFriendSnapshot(owner, snapshot);
                const ripeSlots = !stealFriend() ? [] : lands.flatMap((land, place) => {
                    if (!land || typeof land !== 'object' || num(land.b) !== 6 || alreadyStoleFriendCrop(land, ctx.uId))
                        return [];
                    const id = num(land.a);
                    const leavings = num(land.m);
                    return id > 0 && !(leavings > 0 && num(land.l) >= leavings) ? [{ id, land, place }] : [];
                });
                if (ripeSlots.length > 0 && !this.friendSeasonSeeds) {
                    const season = await readSeasonHome();
                    if (!check(season))
                        return false;
                    if (season.banUntil || season.freqCooldownUntil)
                        return true;
                    this.friendSeasonSeeds = readFriendSeasonSeeds(season);
                }
                const fedDog = friendHasFedDog(fd.dog);
                const stealSlots = ripeSlots.flatMap(({ id, land, place }) => {
                    if (!friendSeasonCropAllowed(id, land.isHb, this.friendSeasonSeeds, this.friendLimits.seasonReplies, f))
                        return [];
                    const crop = cropById(id);
                    const allowed = f.noScrounge || canStealFriendCrop(land, crop, f, fedDog, () => {
                        const tags = ctx.gamedata.cropShopTags(id);
                        return tags.order || tags.work;
                    });
                    return allowed ? [{ place, cropName: crop?.name || CROP_NAMES[String(id)] || `作物#${id}` }] : [];
                });
                if (helpFriend()) {
                    const batches = farmCareBatches(lands, this.friendLimits, Array.isArray(fd.newland));
                    for (const { action, name, places } of batches) {
                        if (!helpFriend())
                            break;
                        const r = await ctx.cgi[action](places, owner, ctx.uId);
                        if (!check(r))
                            return false;
                        if (r.banUntil || r.freqCooldownUntil)
                            return true;
                        this.friendLimits.useDay(currentFriendDay());
                        const warning = this.friendLimits.observeHelp(owner, r);
                        if (warning)
                            ctx.log('farm', warning);
                        if (isReplyOk(r)) {
                            helped++;
                            ctx.noteAction(`帮${fr.nick}${name}`);
                        }
                    }
                }
                if (badFriend && !this.weedPlacementExhausted) {
                    const separateVipSlots = Array.isArray(fd.newland);
                    const place = lands.findIndex(land => {
                        if (!land || num(land.a) <= 0 || isLegacyVipLand(land, separateVipSlots))
                            return false;
                        const stage = num(land.b);
                        return stage !== 0 && stage !== 6 && stage !== 7;
                    });
                    if (place >= 0) {
                        const bad = await ctx.cgi.farmDoBad(place, owner, ctx.uId, 'weed');
                        if (!check(bad))
                            return false;
                        if (bad.banUntil || bad.freqCooldownUntil)
                            return true;
                        if (this.observeWeedPlacement(bad))
                            ctx.noteAction(`给${fr.nick}放草`);
                    }
                }
                const target = { ownerId: owner, uIdx: ctx.uId, uinX: fr.qq };
                if (stealSlots.length > 0 && stealFriend() && f.scroungeDelay) {
                    await sleep(randBetween(100, Math.max(100, f.scroungeDelayHigh - 1)));
                }
                if (stealSlots.length > 0 && stealFriend()) {
                    const places = stealSlots.map(({ place }) => place);
                    const reply = await ctx.cgi.farmStealBatch(places, owner, ctx.uId, fr.qq);
                    if (ctx.isCurrentFarmSession?.() === false)
                        return false;
                    if (!check(reply))
                        return false;
                    if (reply.banUntil || reply.freqCooldownUntil)
                        return true;
                    if (reply.notFriend) {
                        this.forgetFriendSnapshot(owner);
                        ctx.log('farm', `【${fr.nick}】已非好友，自动跳过`);
                        continue;
                    }
                    this.friendLimits.useDay(currentFriendDay());
                    const warning = this.friendLimits.observeCropSteal(reply);
                    if (warning)
                        ctx.log('farm', warning);
                    if (reply.ok && Array.isArray(reply.data) && reply.data.length === 0) {
                        const home = await ctx.cgi.getFarmIndex();
                        if (!currentFriendSession())
                            return false;
                        if (!check(home))
                            return false;
                        if (home.banUntil || home.freqCooldownUntil)
                            return true;
                    }
                    const results = readFriendCropSteal(reply, places);
                    if (snapshot && this.friendLands.get(owner) === snapshot && results.size > 0) {
                        const updated = lands.map((land, place) => {
                            const result = results.get(place);
                            return result ? { ...land, ...result.land } : land;
                        });
                        this.rememberFriendSnapshot(owner, { ...snapshot, lands: updated });
                    }
                    for (const { place, cropName } of stealSlots) {
                        const result = results.get(place);
                        if (!result?.confirmed)
                            continue;
                        stolen++;
                        ctx.noteAction(`偷取${fr.nick}`);
                        ctx.log('farm', `在【${fr.nick}】农场偷取 [${cropName}]：${result.message || '成功'}`);
                    }
                }
                if (f.shangGong && canOfferFriendTribute(fd.items, f.onlyXianHuang, f.onlyTuDiGong)) {
                    const sgChk = await ctx.cgi.callNC('NCCheckSG', { ...target, f: 2 });
                    if (!check(sgChk))
                        return false;
                    if (sgChk.banUntil || sgChk.freqCooldownUntil)
                        return true;
                    if (sgChk.ok && !sgChk.raw.includes(ctx.uId) && ranchInventoryInt64(this.tributeCount(ctx).count) < 50n) {
                        const reply = await ctx.cgi.callNCOnce('NCDoSG', target);
                        if (!check(reply))
                            return false;
                        if (reply.banUntil || reply.freqCooldownUntil)
                            return true;
                        const coins = friendTributeCoins(reply);
                        if (coins > 0n) {
                            const used = this.tributeCount(ctx);
                            used.count = Number(BigInt.asIntN(32, ranchInventoryInt64(used.count) + 1n));
                            ctx.saveTributeCount?.(used);
                            ctx.noteAction('上贡');
                            ctx.log('farm', `向【${fr.nick}】上贡花费 ${coins} 金币，今日第 ${used.count} 次`);
                        }
                    }
                }
                const serverTime = fd.serverTime;
                if (snapshot && (experienceInteger(serverTime?.time) ?? 0) > 0
                    && !await this.blessFriendAfterFarmHome(ctx, fr, currentFriendSession))
                    return false;
            }
            if (pondOnly || (readLand && readPond())) {
                if (!currentFriendSession())
                    return false;
                // 0x6ef3d8 dispatches MyFish (0xf9) independently of the friend land page.
                let pond;
                try {
                    pond = await ctx.cgi.getFriendFishIndex(owner, ctx.uId, fr.qq);
                }
                finally {
                    if (currentFriendSession())
                        this.lastPondVisits.set(owner, (ctx.farmNowSec ?? ctx.nowSec)());
                }
                if (!currentFriendSession())
                    return false;
                if (!check(pond))
                    return false;
                if (pond.notFriend) {
                    this.forgetFriendSnapshot(owner);
                    ctx.log('farm', `【${fr.nick}】已非好友，自动跳过`);
                    continue;
                }
                if (pond.banUntil || pond.freqCooldownUntil)
                    return true;
                const data = experienceReply(pond);
                if (pond.ok && (experienceInteger(data?.open) ?? 0) > 0 && Array.isArray(data?.fish)) {
                    const snapshot = { fish: data.fish, observedAt: (ctx.farmNowSec ?? ctx.nowSec)() };
                    this.rememberFriendSnapshot(owner, snapshot);
                    const slots = desktopFriendFishSlots(data.fish, ctx.uId, f.onlyDqFish, fishById);
                    if (slots.length > 0 && mayFish() && !(isWhite && f.ncWhiteNoScrounge)) {
                        const reply = await ctx.cgi.callNCOnce('FishSteal', {
                            ownerId: owner, uIdx: ctx.uId, uinX: fr.qq, place: '', index: slots.join(','), flag: 2,
                        });
                        if (!currentFriendSession())
                            return false;
                        if (!check(reply))
                            return false;
                        if (reply.notFriend) {
                            this.forgetFriendSnapshot(owner);
                            ctx.log('farm', `【${fr.nick}】已非好友，自动跳过`);
                            continue;
                        }
                        if (reply.banUntil || reply.freqCooldownUntil)
                            return true;
                        this.friendLimits.useDay(currentFriendDay());
                        const warning = this.friendLimits.observeFishSteal(reply);
                        if (warning)
                            ctx.log('farm', warning);
                        if (reply.ok && ((Array.isArray(reply.data) && reply.data.length === 0) || reply.raw.includes('您已经收过了'))) {
                            this.rememberFriendSnapshot(owner, { fish: [], observedAt: (ctx.farmNowSec ?? ctx.nowSec)() });
                        }
                        const confirmed = confirmedFriendFish(reply, slots);
                        if (confirmed.size > 0) {
                            if (this.friendPonds.get(owner) === snapshot) {
                                const updated = snapshot.fish.flatMap((value) => {
                                    const row = value;
                                    const index = experienceInteger(row?.i);
                                    const amounts = index === undefined ? undefined : confirmed.get(index);
                                    if (!amounts)
                                        return [value];
                                    if (amounts.amount === undefined || amounts.remaining === undefined)
                                        return [];
                                    return [{ ...row, o: amounts.amount, l: amounts.remaining }];
                                });
                                this.rememberFriendSnapshot(owner, { ...snapshot, fish: updated });
                            }
                            stolen += confirmed.size;
                            ctx.noteAction(`偷取${fr.nick}的鱼`);
                            ctx.log('farm', `在【${fr.nick}】鱼塘偷取 ${confirmed.size} 个槽位`);
                        }
                    }
                }
                else if (experienceInteger(data?.open) === 0) {
                    this.rememberFriendSnapshot(owner, { fish: [], observedAt: (ctx.farmNowSec ?? ctx.nowSec)() });
                }
            }
            if (source === 'timed' && readLand)
                await sleep(1000);
        }
        if (scanned > 0)
            ctx.log('farm', `好友农场巡检完成（检查 ${scanned} 人，帮忙 ${helped} 次，偷取 ${stolen} 次）`);
        return true;
    }
    async runTimeLandWork(ctx, fl, confirmedPlantings, readSeasonHome, check) {
        const f = ctx.farm;
        // 3. 时光农场（扩地 / 升级 / 收获 / 翻地 / 刷经验 / 策略播种 / 施肥）
        // A background training write invalidates its input snapshot until a new home arrives.
        const timeWorkReady = !this.timeTraining && this.timeTrainingSnapshot !== ctx.rawTimeLands;
        const runDaily = async (timeRows, timeTasks, silver) => {
            const canWrite = () => ctx.canGrowTimeLands?.() !== false;
            if (this.timeTraining || !canWrite())
                return;
            const timeLands = timeRows.flatMap((row) => {
                if (!row || typeof row !== 'object')
                    return [];
                const id = experienceInteger(row.landid);
                const cropId = experienceInteger(row.a);
                const stage = experienceInteger(row.b);
                if (!id || id < 0 || cropId === undefined || stage === undefined)
                    return [];
                return [{ id, cropId, stage, bitmap: num(row.bitmap), season: experienceInteger(row.j), plantedAt: experienceInteger(row.q) }];
            });
            const onTimeAction = (label, message = label) => { ctx.noteAction(label); ctx.log('farm', message); };
            let seedShop;
            const readSeedShop = () => seedShop ??= ctx.cgi.callNC('NCCheckTimeSeed', { shopid: 1 });
            if (timeTasks) {
                const fertilize = this.timeTaskSnapshot !== timeTasks;
                const claimRewards = f.timeAutoClaimTask && this.claimedTimeTaskSnapshot !== timeTasks;
                if (fertilize || claimRewards) {
                    this.timeTaskSnapshot = timeTasks;
                    if (claimRewards)
                        this.claimedTimeTaskSnapshot = timeTasks;
                    const task = await runDesktopTimeFarmTasks({
                        cgi: ctx.cgi, catalog: ctx.gamedata, lands: timeLands, tasks: timeTasks, fertilize, claimRewards,
                        readSeasonHome, canWrite, onAction: onTimeAction,
                    });
                    if (task && !check(task))
                        return false;
                    if (task?.banUntil || task?.freqCooldownUntil)
                        return true;
                }
            }
            if (!timeLands.length || !canWrite())
                return;
            const mature = timeLands.filter((land) => land.cropId > 0 && land.stage === 6);
            const empty = new Set(timeLands.filter((land) => land.cropId === 0 || land.stage === 0).map((land) => land.id));
            const gameTime = ctx.farmNowSec ?? ctx.nowSec;
            const day = experienceDay(gameTime());
            const seedLocked = () => !!ctx.seedLocked?.('plant', 40);
            const trainingActive = () => f.autoFreshTimeExpOnly && ctx.canGrowTimeLands?.() !== false
                && ctx.canTrainTimeLand?.() !== false && experienceDay(gameTime()) === day;
            let timeSilver = silver;
            let unresolvedTimeWrite = false;
            if (mature.length > 0) {
                const r = await ctx.cgi.timeBatchHarvest();
                if (!check(r))
                    return false;
                if (r.banUntil || r.freqCooldownUntil)
                    return true;
                const outcome = timeFarmReplyOutcome(r);
                unresolvedTimeWrite = outcome === 'unknown';
                if (outcome === 'confirmed') {
                    const final = finalTimeHarvestIds(r, ctx.gamedata, mature);
                    for (const land of mature)
                        if (final.has(land.id))
                            land.stage = 7;
                    ctx.noteAction('时光批量收获');
                    ctx.log('farm', `时光农场批量收获(${mature.length}块)：${replyMsg(r)}`);
                }
                if (!unresolvedTimeWrite) {
                    const rice = await sellTimeFarmRice(ctx.cgi, f, timeSilver, ctx.gamedata);
                    if (rice.sold > 0) {
                        ctx.noteAction('出售时光水稻');
                        ctx.log('farm', `出售时光水稻 ${rice.sold}`);
                        if (f.autoTimeLimitedSeed && f.timeAutoBuySeed && !rice.stopped) {
                            const fresh = await ctx.cgi.getTimeSpace();
                            if (!check(fresh))
                                return false;
                            if (fresh.banUntil || fresh.freqCooldownUntil)
                                return true;
                            const home = timeYardReply(fresh);
                            const data = (home?.res ?? home);
                            const user = data?.userinfo;
                            timeSilver = experienceInteger(user?.timemoney);
                        }
                    }
                    if (rice.stopped && !check(rice.stopped))
                        return false;
                    if (rice.stopped?.banUntil || rice.stopped?.freqCooldownUntil)
                        return true;
                    unresolvedTimeWrite = Boolean(rice.stopped);
                }
                await sleep(160);
            }
            if (!unresolvedTimeWrite && timeLands.some(land => land.cropId > 0 && land.stage === 7)) {
                const r = await ctx.cgi.timeBatchDig();
                if (!check(r))
                    return false;
                if (r.banUntil || r.freqCooldownUntil)
                    return true;
                const outcome = timeFarmReplyOutcome(r);
                unresolvedTimeWrite = outcome === 'unknown';
                if (outcome === 'confirmed') {
                    const cleared = dugTimeLandIds(r);
                    ctx.noteAction('时光批量翻地');
                    ctx.log('farm', `时光农场翻地（回包确认 ${cleared.size} 块）：${replyMsg(r)}`);
                    for (const id of cleared)
                        empty.add(id);
                }
                await sleep(160);
            }
            if (!unresolvedTimeWrite) {
                let trainingLand;
                const crops = await runDesktopTimePlanting({
                    hasLimitedTimeCrop: ctx.hasLimitedTimeCrop,
                    cgi: ctx.cgi, catalog: ctx.gamedata, options: f, now: (ctx.farmNowSec ?? ctx.nowSec)(),
                    silver: timeSilver, lands: timeLands, empty: timeLands.filter((land) => empty.has(land.id)), readSeasonHome, readSeedShop,
                    cachedSeason: this.cachedPlantingSeason?.actor === ctx.uId ? this.cachedPlantingSeason.roster : undefined,
                    onHome: ctx.onTimeFarmHome, onAction: onTimeAction, seedLocked: ctx.seedLocked,
                    active: canWrite, waitingForSeason: this.waitingForPlantingSeason,
                    onSeasonWaiting: (waiting) => { if (canWrite())
                        this.waitingForPlantingSeason = waiting; },
                    onSeedShortage: ctx.onTimePlantingShortage,
                    reserveTrainingLand: (land) => {
                        if (trainingLand || !trainingActive() || seedLocked() || this.experienceLimits.isFull('timeFarm', day))
                            return false;
                        trainingLand = land;
                        return true;
                    },
                    demandAccount: { catalog: ctx.gamedata, options: f, farm: ctx.rawFarmIndex, ownerId: ctx.uId,
                        workshopStock: this.workshopStock, workshopAccess: ctx.workshopAccess, orderDemand: this.orderDemand },
                    ordinaryPlantings: [...confirmedPlantings, ...growingCropIds(farmPlantingPlots(fl.map(land => isLegacyVipLand(land, Array.isArray(ctx.rawFarmIndex?.newland)) ? undefined : land), workingVipLands(ctx.rawFarmIndex ?? { farmlandStatus: fl }, gameTime()) ?? [], f), ctx.gamedata)],
                });
                if (crops?.authExpired) {
                    ctx.onAuthExpired(crops.message);
                    return false;
                }
                if (crops?.banUntil || crops?.freqCooldownUntil)
                    return true;
                if (!canWrite())
                    return false;
                if (!crops && f.timeAutoTool) {
                    const fertilizer = await runDesktopTimeFertilizer({
                        cgi: ctx.cgi, catalog: ctx.gamedata, lands: timeLands, now: (ctx.farmNowSec ?? ctx.nowSec)(),
                        readSeasonHome, readSeedShop, hasLimitedTimeCrop: ctx.hasLimitedTimeCrop, onHome: ctx.onTimeFarmHome, onAction: onTimeAction,
                    });
                    if (fertilizer && !check(fertilizer))
                        return false;
                    if (fertilizer?.banUntil || fertilizer?.freqCooldownUntil)
                        return true;
                }
                if (trainingLand && trainingActive() && !seedLocked() && !this.experienceLimits.isFull('timeFarm', day)) {
                    const landId = trainingLand.id;
                    this.timeTrainingSnapshot = ctx.rawTimeLands;
                    const pending = withAutomaticWork((domain) => domain === 'farm' && trainingActive() && !seedLocked(), () => runDesktopTimeTraining({
                        cgi: ctx.cgi, landId, active: trainingActive, seedLocked, clearAfterTraining: () => f.autoFreshTimeExpOnly,
                        onFull: () => this.experienceLimits.set('timeFarm', day, true),
                        onHome: ctx.onTimeFarmHome, onAction: onTimeAction,
                    })).then((stopped) => {
                        if (!stopped || ctx.isCurrentFarmSession?.() === false || !check(stopped))
                            return;
                        if (trainingActive()) {
                            const reason = replyMsg(stopped);
                            ctx.log('farm', `时光农场第 ${landId} 号地训练中断，${reason && reason !== 'ok' ? reason : '结果未确认'}`);
                        }
                    }).catch((error) => {
                        if (!(error instanceof AutomaticWorkSuspended) && trainingActive())
                            ctx.log('farm', `时光农场刷经验失败，${error}`);
                    }).finally(() => {
                        if (this.timeTraining === pending)
                            this.timeTraining = undefined;
                    });
                    this.timeTraining = pending;
                }
            }
        };
        let usedHome = false;
        let landOutcome;
        const landGrowth = timeWorkReady && (ctx.timeFarmAvailable || ctx.rawTimeLands.length > 0) ? await this.timeLandGrowth.run({
            cgi: ctx.cgi, options: f, home: ctx.rawTimeHome, canWrite: ctx.canGrowTimeLands, onHome: ctx.onTimeFarmHome,
            onSettled: async (home) => {
                usedHome = true;
                landOutcome = await runDaily(home.lands, home.tasks, home.money);
                return landOutcome === undefined && !this.timeTraining;
            },
            onAction: (label) => { ctx.noteAction(label); ctx.log('farm', label); },
        }) : undefined;
        if (landOutcome !== undefined)
            return landOutcome;
        if (landGrowth?.stopped && !check(landGrowth.stopped))
            return false;
        if (landGrowth?.stopped?.banUntil || landGrowth?.stopped?.freqCooldownUntil)
            return true;
        if (timeWorkReady && !usedHome && !landGrowth?.refreshPending) {
            const fallback = await runDaily(ctx.rawTimeLands, ctx.rawTimeTasks, ctx.rawTimeMoney);
            if (fallback !== undefined)
                return fallback;
        }
        const timeRows = landGrowth?.home?.lands ?? ctx.rawTimeLands;
        if (f.timeAutoAnswerNpc) {
            const quiz = await this.timeQuiz.run({
                cgi: ctx.cgi, now: (ctx.farmNowSec ?? ctx.nowSec)(),
                onAction: (label) => { ctx.noteAction('时光 NPC 问答'); ctx.log('farm', label); },
                active: () => f.timeAutoAnswerNpc && ctx.canRunTimeQuiz?.() !== false && ctx.isCurrentFarmSession?.() !== false,
            });
            if (quiz && !check(quiz))
                return false;
            if (quiz?.banUntil || quiz?.freqCooldownUntil)
                return true;
        }
        return timeRows;
    }
    async runOwnFishWork(ctx, farmClock) {
        const f = ctx.farm;
        const check = (reply) => checkFarmWorkReply(ctx, reply);
        const reportFishAction = (label) => {
            if (label)
                ctx.noteAction(label);
            ctx.log('farm', label);
        };
        const fishActive = () => ctx.isCurrentFarmSession?.() !== false;
        const onFishHome = (data) => { if (fishActive())
            ctx.onFishHome?.(data); };
        let fishPoolLevel = ctx.fishPoolLevel ?? 0;
        let fishRows = ctx.rawFishList;
        let fishHome = ctx.currentFishHome?.();
        let fishPoolReady = true;
        if (ctx.fishPoolNeedsOpen) {
            const opened = await openDesktopFishPool({
                cgi: ctx.cgi, uid: ctx.uId, onHome: onFishHome, onAction: reportFishAction,
            }, fishActive);
            if (!fishActive())
                return false;
            if (opened.stopped && !check(opened.stopped))
                return false;
            fishPoolReady = opened.ok;
            fishHome = opened.pool;
            fishPoolLevel = opened.ok ? num(opened.pool?.lv ?? opened.pool?.level) : 0;
            fishRows = opened.ok && Array.isArray(opened.pool?.fish) ? opened.pool.fish : [];
        }
        let refreshedBag;
        const currentBag = () => ctx.currentFishBag?.() ?? refreshedBag;
        const fishContext = {
            cgi: ctx.cgi, game: ctx.gamedata, uid: ctx.uId, now: farmClock, onAction: reportFishAction,
            currentBag, foodName: ctx.fishFoodName, onLevel: ctx.onFishLevel, onPearl: ctx.onFishPearl,
        };
        const currentPond = () => ctx.currentFishHome?.() ?? fishHome;
        const currentFish = () => {
            const rows = currentPond()?.fish;
            return Array.isArray(rows) ? rows : fishRows;
        };
        const checkedStates = new Set();
        while (fishActive()) {
            // A stale home must not resubmit harvest or purchase. A fresh bag can let a purchase proceed to stocking.
            const fry = currentBag()?.filter(row => ranchInventoryInt64(row?.type) === 23n)
                .map(row => [ranchInventoryInt32(row.fId), ranchInventoryInt32(row.amount)]);
            const state = JSON.stringify([fishPoolLevel, currentFish().map(row => [
                    ranchInventoryInt32(row?.i), ranchInventoryInt32(row?.fid), ranchInventoryInt32(row?.sex),
                    ranchInventoryInt32(row?.o), ranchInventoryInt64(row?.p).toString(),
                ]), fry]);
            if (checkedStates.has(state))
                return;
            checkedStates.add(state);
            if (fishPoolLevel > 0 && f.levelUpPool) {
                const upgraded = await this.fishExtras.runUpgrade({ ...fishContext, upgrade: true }, fishPoolLevel);
                const { stopped } = upgraded;
                if (stopped && !check(stopped))
                    return false;
                if (stopped?.banUntil || stopped?.freqCooldownUntil)
                    return true;
                fishPoolLevel = upgraded.level;
            }
            let fishWorkAttempted = false;
            let fishPurchaseAttempted = false;
            const noteFishWrite = () => { fishWorkAttempted = true; };
            if (fishPoolLevel > 0 && f.autoBuyFish) {
                let purchaseBlocked = false;
                const stopped = await runDesktopFishStock({
                    cgi: ctx.cgi, game: ctx.gamedata, options: f, fish: currentFish(), poolLevel: fishPoolLevel, uid: ctx.uId,
                    farm: ctx.rawFarmIndex, now: farmClock(), onAction: reportFishAction,
                    currentPond, currentBag, active: fishActive, noteWrite: noteFishWrite,
                    notePurchase: () => { fishPurchaseAttempted = true; },
                    onPurchaseBlocked: (reason, retry) => {
                        purchaseBlocked = true;
                        return ctx.onFishStockBlocked ? ctx.onFishStockBlocked(reason, retry) : retry?.();
                    },
                });
                if (stopped?.authExpired && !check(stopped))
                    return false;
                if (purchaseBlocked)
                    return false;
                if (stopped?.banUntil || stopped?.freqCooldownUntil)
                    return true;
            }
            if (fishPoolReady) {
                const reply = await harvestDesktopFishBatch({
                    ...fishContext, active: fishActive, onHome: onFishHome,
                    currentFish: currentPond() ? currentFish : undefined, noteWrite: noteFishWrite,
                }, currentFish(), f.noHarvestFish);
                if (reply && !check(reply))
                    return false;
                if (reply?.banUntil || reply?.freqCooldownUntil)
                    return true;
            }
            if (fishPoolLevel > 0) {
                const pool = currentPond();
                const stopped = await this.fishExtras.runShop({
                    ...fishContext, pool: pool && { ...pool, lv: fishPoolLevel },
                    exchange: f.autoExchangeMussel ? f.autoExchangeMusselItem : undefined,
                });
                if (stopped && !check(stopped))
                    return false;
                if (stopped?.banUntil || stopped?.freqCooldownUntil)
                    return true;
            }
            if (fishPurchaseAttempted && fishActive()) {
                // 0x703fbe refreshes the bag after the shop when the pond work attempted to buy fry.
                const bag = await ctx.cgi.callNC('NCBag', {});
                if (!fishActive() || !check(bag))
                    return false;
                if (bag.banUntil || bag.freqCooldownUntil)
                    return true;
                // Direct callers may not have the scheduler's NCBag observer.
                if (bag.ok && Array.isArray(bag.data))
                    refreshedBag = bag.data;
            }
            // 0x702f7e checks whether the stock and harvest pass submitted anything before trying to pair fish.
            if (fishPoolReady && f.mustDouble && !fishWorkAttempted) {
                const pairing = await runDesktopFishPair({
                    cgi: ctx.cgi, fish: currentFish(), rare: (id) => ctx.gamedata.fish(id)?.rare,
                    now: farmClock, random: Math.random, active: fishActive, onAction: reportFishAction,
                    fishName: (id) => ctx.gamedata.fish(id)?.name,
                });
                if (pairing.stopped && !check(pairing.stopped))
                    return false;
                if (pairing.stopped?.banUntil || pairing.stopped?.freqCooldownUntil)
                    return true;
                fishWorkAttempted = pairing.refreshPond;
            }
            if (fishPoolReady) {
                const stopped = await this.fishExtras.runCompose({ ...fishContext, pool: currentPond() });
                if (stopped && !check(stopped))
                    return false;
                if (stopped?.banUntil || stopped?.freqCooldownUntil)
                    return true;
            }
            if (fishPoolReady && f.autoMussels) {
                const stopped = await runDesktopMussel({
                    cgi: ctx.cgi, uid: ctx.uId, farmIndex: ctx.rawFarmIndex, now: farmClock, inventory: this.musselInventory,
                    onHome: ctx.onMusselHome, onFoodPurchaseFailed: ctx.onMusselFoodPurchaseFailed, onAction: reportFishAction,
                });
                if (stopped && !check(stopped))
                    return false;
                if (stopped?.banUntil || stopped?.freqCooldownUntil)
                    return true;
            }
            if (!fishWorkAttempted)
                return;
            // 0x7030f8 invokes the same fish home again after releasing its lock.
            const refresh = await refreshDesktopFishPool({ ...fishContext, onHome: onFishHome }, fishActive);
            if (!fishActive())
                return false;
            if (!refresh)
                return;
            if (!check(refresh.reply))
                return false;
            if (refresh.reply.banUntil || refresh.reply.freqCooldownUntil)
                return true;
            const { pool } = refresh;
            if (!Array.isArray(pool?.fish) || num(pool.open ?? 1) === 0 || num(pool.reg ?? 1) === 0)
                return;
            fishHome = pool;
            fishRows = pool.fish;
            fishPoolLevel = farmShopPoolLevel(pool) ?? fishPoolLevel;
        }
        return false;
    }
    async runCycle(ctx, { includeFriendScan = true } = {}) {
        if (!ctx.uId)
            return true;
        const f = ctx.farm;
        const check = (reply) => checkFarmWorkReply(ctx, reply);
        const farmClock = ctx.farmNowSec ?? ctx.nowSec;
        this.prepareFriendSession(ctx.uId);
        const currentFriendSession = () => this.friendActor === ctx.uId && ctx.isCurrentFarmSession?.() !== false
            && ctx.canWorkFriends?.() !== false;
        this.useFriendDay(experienceDay((ctx.farmNowSec ?? ctx.nowSec)()));
        let rosterRead;
        const readRoster = () => rosterRead ??= this.readFriendRoster(ctx.cgi);
        let seasonHomeRead;
        const readSeasonHome = () => seasonHomeRead ??= this.readDesktopSeasonHome(ctx.cgi, ctx.uId, currentFriendSession);
        if (includeFriendScan && !await this.runPeriodicFriendSmallHand(ctx, readRoster))
            return false;
        // 2. 我的农场普通土地（收获 / 翻地 / 除草除虫浇水 / 播种）
        const fl = ctx.rawFarmIndex && Array.isArray(ctx.rawFarmIndex.farmlandStatus)
            ? ctx.rawFarmIndex.farmlandStatus
            : [];
        const confirmedPlantings = [];
        if (ctx.canManageOwnLands?.() !== false) {
            const landOutcome = await this.withOrdinaryLands(() => ctx.canManageOwnLands?.() === false
                ? Promise.resolve(undefined) : this.runOwnFarmland(ctx, fl, confirmedPlantings, readSeasonHome, check));
            if (landOutcome !== undefined)
                return landOutcome;
        }
        const timeRows = await this.withTimeLands(async () => {
            if (ctx.canGrowTimeLands?.() === false)
                return ctx.rawTimeLands;
            const fresh = await ctx.readTimeLandState?.();
            if (ctx.canGrowTimeLands?.() === false)
                return ctx.rawTimeLands;
            return this.runTimeLandWork(fresh ? { ...ctx, ...fresh } : ctx, fl, confirmedPlantings, readSeasonHome, check);
        });
        if (typeof timeRows === 'boolean')
            return timeRows;
        const fishOutcome = await this.runOwnFishWork(ctx, farmClock);
        if (fishOutcome !== undefined)
            return fishOutcome;
        if (ctx.timeFarmAvailable || timeRows.length > 0) {
            const yardStopped = await this.timeYard.run({
                cgi: ctx.cgi, catalog: ctx.gamedata.timeGarden ?? {}, now: (ctx.farmNowSec ?? ctx.nowSec)(),
                timeFarmSnapshot: timeRows,
                giftOptions: f,
                autoClaimBadge: f.yardAutoClaimBadge,
                visitorOptions: ctx.timeYardVisitors ?? farmTimeYardVisitors(f),
                onAction: (label) => { ctx.noteAction(label); ctx.log('farm', label); },
            });
            if (yardStopped && !check(yardStopped))
                return false;
            if (yardStopped?.banUntil || yardStopped?.freqCooldownUntil)
                return true;
        }
        // 5. 2.0 常规 + 深海 + 魔法池 + 节气 + 自动出售（每 10 分钟执行一轮）
        if (Date.now() - this.lastSubsystemsAt >= 10 * 60_000) {
            this.lastSubsystemsAt = Date.now();
            // 5c. 加工坊（领次数 / 等级上限升级 / 收获 / 按策略自动加工 / 冷却剂 / 自动出售）
            const stockTarget = () => workshopStockTarget(f.workStockTarget);
            const stockCap = stockTarget();
            const autoSale = ctx.workshopAutoSale ?? {
                requestTarget: (retrying) => retrying || f.autoSaleRecipe ? stockTarget() : undefined,
                stockTarget,
            };
            const readWorkshopStock = async () => {
                const read = await this.workshopStock.read(ctx.cgi, false, autoSale);
                for (const receipt of read.receipts)
                    ctx.log('farm', receipt);
                if (f.autoSaleRecipe)
                    for (const error of read.errors)
                        ctx.log('farm', error);
                return read;
            };
            const transportOrderVersion = this.transportOrderVersion;
            let harvestedStock;
            let workshopOrderHome;
            let workHome = await ctx.cgi.getWorkIndex(ctx.uId);
            if (!check(workHome))
                return false;
            const claimWorkshopGifts = async (home) => {
                const workObj = workshopHomeData(home);
                if (!workObj)
                    return 0;
                let workTimes = workshopRemainingTimes(workObj) ?? 0;
                // QQHelper 0x70ffb8 → 0x710928：按 presentList 的 index/uin 领取，cmd=1 同时回赠。
                if (Array.isArray(workObj.presentList)) {
                    for (const item of workObj.presentList) {
                        if (!item || typeof item !== 'object')
                            continue;
                        const index = String(ranchInventoryInt32(item.index));
                        const uin = String(ranchInventoryInt64(item.uin));
                        const received = await ctx.cgi.callNCOnce('NCWorkGetTimes', { index, cmd: 1, uin });
                        if (!currentFriendSession() || !check(received) || received.banUntil || received.freqCooldownUntil)
                            return undefined;
                        if (received.ok && ranchTextIsZero(received.data?.ecode)) {
                            workTimes = (workTimes + 1) | 0;
                            ctx.noteAction('领取并回赠加工次数');
                            const sender = this.farmFriends.find((friend) => friend.qq === uin)?.nick
                                || ctx.friends?.find((friend) => String(friend.qq) === uin)?.nick;
                            ctx.log('farm', `接收 [${sender || '农场好友'}] 送的加工次数并回赠`);
                        }
                    }
                }
                return workTimes;
            };
            let workTimes = await claimWorkshopGifts(workHome);
            if (workTimes === undefined)
                return false;
            const orderLevels = selectedTransportOrderLevels(f);
            let couponBalance = workshopCouponBalance(ctx.rawFarmIndex);
            const homeData = workshopHomeData(workHome);
            let upgradeLevel = ranchInventoryInt32(homeData?.level);
            const targetLevel = Math.min(20, f.autoWorkUpgradeLevel);
            if (f.autoWorkUpgrade && couponBalance !== undefined && !this.workshopUpgradeFundsBlocked &&
                homeData && upgradeLevel < targetLevel) {
                const orders = this.orderDemand.home && experienceReply(this.orderDemand.home)?.info;
                const loadedLevels = Array.isArray(orders) ? orders.length : 0;
                const eligible = !f.workStrategy.includes('库存') || ctx.gamedata.workRecipes().some(recipe => recipe.level === upgradeLevel + 1 && recipe.orderLevel !== undefined &&
                    recipe.orderLevel <= loadedLevels && orderLevels.has(recipe.orderLevel));
                while (eligible && upgradeLevel < targetLevel && couponBalance !== undefined) {
                    const cost = ctx.gamedata.workshopUpgradeCosts.get(upgradeLevel);
                    if (cost === undefined || cost > couponBalance)
                        break;
                    const upgraded = await ctx.cgi.callNC('NCWorkUpgrade', {});
                    if (ctx.isCurrentFarmSession?.() === false)
                        return false;
                    const code = upgraded.data?.ecode;
                    if (!upgraded.authExpired && !upgraded.banUntil && !upgraded.freqCooldownUntil &&
                        !ranchTextIsZero(code) && upgraded.raw.includes('足够的点券')) {
                        this.workshopUpgradeFundsBlocked = true;
                        ctx.log('farm', '升级加工坊失败（可能点券不足），请卖出仓库作物后再刷新');
                        break;
                    }
                    if (!check(upgraded))
                        return false;
                    if (!upgraded.ok || !ranchTextIsZero(code))
                        break;
                    couponBalance -= cost;
                    upgradeLevel++;
                    workHome = { ...workHome, data: { ...homeData, level: upgradeLevel } };
                    ctx.log('farm', `加工坊升至 ${upgradeLevel} 级，点券 -${cost}`);
                }
            }
            const running = workHome.data?.workdata;
            const endsAt = Number(ranchInventoryInt64(running?.worktime));
            const recipeId = ranchInventoryInt32(running?.workRecipe);
            const activeRecipe = recipeId !== 0 ? ctx.gamedata.recipe(recipeId) : undefined;
            if (workshopHomeData(workHome) && activeRecipe && !activeRecipe.productOnly && endsAt > 0 && endsAt <= farmClock()) {
                const harvested = await ctx.cgi.workHarvest(ctx.uId);
                if (!check(harvested))
                    return false;
                const code = harvested.data?.ecode;
                const confirmed = harvested.ok && ranchTextIsZero(code);
                if (confirmed) {
                    ctx.noteAction('加工坊收获');
                    const count = ranchInventoryInt32(running?.num);
                    const extra = ranchInventoryInt64(harvested.data?.add);
                    const total = extra > 0n ? BigInt.asIntN(64, BigInt(count) + extra) : count;
                    const value = typeof total === 'bigint' ? BigInt.asIntN(64, total * BigInt(activeRecipe.sellPrice)) : Math.imul(count, activeRecipe.sellPrice);
                    ctx.log('farm', `在加工坊收获 [${activeRecipe.name}]×${total} 点券+${value}${extra > 0n ? ` 额外收获+${extra}` : ''}`);
                    const now = farmClock();
                    const seconds = (activeRecipe.workSeconds ?? 0) * ranchInventoryInt32(running?.num);
                    const vipDiscount = farmShopPrivileges(ctx.rawFarmIndex, now).vipLevel >= 5 ? 3600 : 0;
                    workHome = { ...workHome, data: { ...workHome.data,
                            workdata: { workRecipe: 0, canNextWorkTime: now + seconds - vipDiscount } } };
                    harvestedStock = await readWorkshopStock();
                    if (harvestedStock.authExpired) {
                        ctx.onAuthExpired(harvestedStock.authExpired);
                        return false;
                    }
                }
                else if (ranchInventoryInt64(code) === -103n) {
                    workHome = await ctx.cgi.getWorkIndex(ctx.uId);
                    if (!check(workHome))
                        return false;
                    workTimes = await claimWorkshopGifts(workHome);
                    if (workTimes === undefined)
                        return false;
                }
            }
            const workObj = (workHome.data && typeof workHome.data === 'object' ? workHome.data : {});
            const workAvailable = Boolean(workshopHomeData(workHome));
            const stock = harvestedStock ?? await readWorkshopStock();
            if (stock.authExpired) {
                ctx.onAuthExpired(stock.authExpired);
                return false;
            }
            const products = workshopQuantities(stock.rows);
            const stockAvailable = stock.rows !== undefined && !stock.uncertain;
            const curWorkLv = ranchInventoryInt32(workObj.level);
            let access = workshopAccessAfterHome(workHome, ctx.workshopAccess);
            const orderUser = ctx.rawFarmIndex?.user;
            const orderAccount = {
                gamedata: ctx.gamedata, farmLevel: num(orderUser?.level ?? orderUser?.ugrade),
                workshopLevel: access.level, workshopLocked: access.locked,
            };
            if (workAvailable && workTimes > 0 && curWorkLv > 0) {
                const workData = (workObj.workdata && typeof workObj.workdata === 'object' ? workObj.workdata : {});
                let nextWorkTime = Number(ranchInventoryInt64(workData.canNextWorkTime));
                const canPlan = nextWorkTime > farmClock() ? f.workUseCdTool : f.autoWorkRecipe;
                const stockStrategy = f.workStrategy.includes('库存');
                const owned = workshopOwned(workObj);
                const currentId = ranchInventoryInt32(workData.workRecipe);
                const currentRecipe = currentId === 0 ? undefined : ctx.gamedata.recipe(currentId);
                if (canPlan && owned && (!currentRecipe || currentRecipe.productOnly) && (!stockStrategy || stockAvailable)) {
                    const { stock: materials, stopped } = await readTransportFruits(ctx.cgi, ctx.gamedata);
                    if (stopped)
                        return check(stopped);
                    if (materials) {
                        let orderNeeds;
                        let loadedOrders = 0;
                        if (stockStrategy) {
                            workshopOrderHome = await this.orderDemand.read(ctx.cgi);
                            if (!check(workshopOrderHome))
                                return false;
                            const orderData = transportHomeData(workshopOrderHome);
                            if (Array.isArray(orderData?.info)) {
                                orderNeeds = workshopOrderRequirements(orderData.info, f, orderAccount, products);
                                loadedOrders = orderData.info.length;
                            }
                        }
                        const planJob = (learned, level, rounds) => selectWorkshopRecipe({
                            recipes: ctx.gamedata.workRecipes(), owned: learned, materials, products, couponBalance,
                            level, count: Math.min(rounds, 2, Math.max(1, f.autoWorkRecipeCount || 1)),
                            strategy: f.workStrategy, stockTarget: stockCap, selectedRecipeId: ranchInventoryInt32(f.workSelectedRecipeId), orderNeeds,
                            canStockRecipe: (recipe) => workshopRecipeOrderLevelAllowed(recipe, loadedOrders, f.forZjOrder),
                        });
                        let job = planJob(owned, curWorkLv, workTimes);
                        const remaining = nextWorkTime - farmClock();
                        if (job && f.workUseCdTool && remaining > 0) {
                            const free = Math.max(0, ranchInventoryInt32(workObj.freeCDTimes));
                            const paid = f.noPayWorkTool ? Math.max(0, ranchInventoryInt32(workObj.cdtool)) : 0;
                            const count = workshopCoolantCount(remaining, free, paid);
                            if (count > 0) {
                                const cooled = await ctx.cgi.callNC('NCWorkFreeCD', { num: count });
                                if (ctx.isCurrentFarmSession?.() === false || !check(cooled) || cooled.banUntil || cooled.freqCooldownUntil)
                                    return false;
                                const result = cooled.data?.ecode;
                                if (cooled.ok && ranchTextIsZero(result)) {
                                    nextWorkTime -= count * 3600;
                                    ctx.log('farm', `使用 [冷却剂]×${count}`);
                                }
                                else {
                                    job = undefined;
                                    if (!cooled.httpStatus && cooled.raw && !isRetryableError(cooled.data)) {
                                        const refreshed = await ctx.cgi.getWorkIndex(ctx.uId);
                                        if (ctx.isCurrentFarmSession?.() === false || !check(refreshed) || refreshed.banUntil || refreshed.freqCooldownUntil)
                                            return false;
                                        const rounds = await claimWorkshopGifts(refreshed);
                                        if (rounds === undefined || ctx.isCurrentFarmSession?.() === false)
                                            return false;
                                        access = workshopAccessAfterHome(refreshed, access);
                                        orderAccount.workshopLevel = access.level;
                                        orderAccount.workshopLocked = access.locked;
                                        const fresh = workshopHomeData(refreshed);
                                        const learned = fresh && workshopOwned(fresh);
                                        if (fresh && learned && rounds > 0 && f.autoWorkRecipe) {
                                            const running = fresh.workdata;
                                            const currentId = ranchInventoryInt32(running?.workRecipe);
                                            const current = currentId === 0 ? undefined : ctx.gamedata.recipe(currentId);
                                            nextWorkTime = Number(ranchInventoryInt64(running?.canNextWorkTime));
                                            if ((!current || current.productOnly) && nextWorkTime <= farmClock()) {
                                                job = planJob(learned, ranchInventoryInt32(fresh.level), rounds);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        if (job && f.autoWorkRecipe && nextWorkTime <= farmClock()) {
                            let ready = true;
                            if (job.buy) {
                                const bought = await ctx.cgi.callNC('NCWorkBuy', { recipeid: job.recipe.id });
                                if (ctx.isCurrentFarmSession?.() === false || !check(bought) || bought.banUntil || bought.freqCooldownUntil)
                                    return false;
                                const receipt = bought.data;
                                const purchased = bought.ok && ranchTextIsZero(receipt?.ecode);
                                ready = purchased || (!bought.httpStatus && !bought.notFriend && receipt?.ecode != null && !isRetryableError(receipt));
                                if (purchased) {
                                    ctx.noteAction('购买加工坊秘方');
                                    ctx.log('farm', `在加工坊购买秘方 [${job.recipe.name}] 点券-${job.recipe.buyCoupon}`);
                                }
                                else if (ready && String(receipt?.direction ?? '').includes('没有足够的')) {
                                    let active = true;
                                    await ctx.refreshWorkshopWallet?.(reply => (active = ctx.isCurrentFarmSession?.() !== false && check(reply)
                                        && !reply.banUntil && !reply.freqCooldownUntil));
                                    if (!active || ctx.isCurrentFarmSession?.() === false)
                                        return false;
                                }
                            }
                            if (ready) {
                                const wr = await ctx.cgi.callNC('NCWorkPlant', { recipe: job.recipe.id, num: job.count });
                                if (ctx.isCurrentFarmSession?.() === false || !check(wr))
                                    return false;
                                const code = wr.data?.ecode;
                                if (wr.ok && ranchTextIsZero(code)) {
                                    const minutes = Math.trunc(Math.imul(job.recipe.workSeconds ?? 0, job.count) / 60);
                                    ctx.log('farm', `在加工坊加工 [${job.recipe.name}]×${job.count} 冷却时间：${minutes} 分钟`);
                                }
                                else if (ranchInventoryInt64(code) === -102n) {
                                    const { stopped } = await readTransportFruits(ctx.cgi);
                                    if (stopped)
                                        return check(stopped);
                                }
                                else if (ranchInventoryInt64(code) === -103n || ranchInventoryInt64(code) === -104n) {
                                    const refreshed = await ctx.cgi.getWorkIndex(ctx.uId);
                                    if (ctx.isCurrentFarmSession?.() === false || !check(refreshed))
                                        return false;
                                    if (await claimWorkshopGifts(refreshed) === undefined)
                                        return false;
                                    access = workshopAccessAfterHome(refreshed, access);
                                    orderAccount.workshopLevel = access.level;
                                    orderAccount.workshopLocked = access.locked;
                                }
                            }
                        }
                    }
                }
            }
            // 5d. 运输机
            if (orderLevels.size > 0) {
                const stopped = await this.withTransportOrders(async (version) => {
                    const current = version === transportOrderVersion;
                    const latestStock = current ? stock : await readWorkshopStock();
                    if (latestStock.stopped)
                        return latestStock.stopped;
                    return runTransportOrders({
                        cgi: ctx.cgi, options: f, account: orderAccount, home: current ? workshopOrderHome : undefined, orderDemand: this.orderDemand,
                        products: latestStock.rows && !latestStock.uncertain ? workshopQuantities(latestStock.rows) : undefined,
                        now: ctx.farmNowSec ?? ctx.nowSec, refreshProducts: readWorkshopStock, onOrders: ctx.onTransportOrders,
                        refreshEventActive: (seconds) => ctx.gamedata.transportRefreshEventActive(seconds),
                        onAction: (action, level, count) => {
                            const label = action === 'commit' ? `提交订单 #${level}`
                                : action === 'cancel' ? `刷新订单 #${level}` : `订单 #${level} 使用刷新卡 ×${count}`;
                            ctx.noteAction(label);
                            ctx.log('farm', label);
                        },
                    });
                });
                if (stopped && !check(stopped))
                    return false;
            }
            // 5e. 种子精华
            const essenceStopped = await runNativeSeedEssence({
                cgi: ctx.cgi, gamedata: ctx.gamedata, options: f, snapshot: ctx.rawEssence, now: ctx.farmNowSec ?? ctx.nowSec,
                active: ctx.isCurrentFarmSession, onHome: ctx.onEssenceHome,
                onHistory: ctx.onEssenceHistory, seedLocked: ctx.seedLocked,
                onAction: (label) => { ctx.noteAction(label); ctx.log('farm', label); },
            });
            if (essenceStopped && !check(essenceStopped))
                return false;
        }
        return this.runFarmFriendMaintenance(ctx, readRoster, check);
    }
    async runFarmFriendMaintenance(ctx, readRoster, check) {
        const currentFriendSession = () => this.friendActor === ctx.uId && ctx.isCurrentFarmSession?.() !== false
            && ctx.canWorkFriends?.() !== false;
        if (this.friendStartupRequest) {
            const startup = await this.friendStartupRequest.catch(() => undefined);
            if (!currentFriendSession() || (startup && !check(startup)))
                return false;
            if (startup?.banUntil || startup?.freqCooldownUntil)
                return true;
        }
        // 0x766b01 finishes before the startup cleanup and invitation calls at 0x766d2e/0x766d3a.
        if (this.initialFriendHandPending || (this.initialFriendSweepPending && !ctx.global.safeMode))
            return true;
        if (this.startupRosterRefreshPending) {
            return this.withFarmFriendBatch(async () => {
                if (!currentFriendSession())
                    return false;
                if (!this.startupRosterRefreshPending)
                    return true;
                const threshold = farmFriendCleanupThreshold(ctx.farm.autoDelFriendsActive);
                if (!ctx.global.safeMode && threshold !== undefined && !await this.cleanInactiveFriends(ctx, threshold, check))
                    return false;
                if (!currentFriendSession())
                    return false;
                const keep = await this.runFarmFriendInvites(ctx);
                if (keep && currentFriendSession())
                    this.startupRosterRefreshPending = false;
                return keep;
            }, true);
        }
        if (!this.friendRosterLoaded && (this.friendLands.size > 0 || this.friendPonds.size > 0) && !ctx.global.safeMode) {
            return this.withFarmFriendBatch(async () => {
                if (!currentFriendSession())
                    return false;
                const roster = await readRoster();
                if (!currentFriendSession() || !check(roster))
                    return false;
                if (roster.ok && !roster.banUntil && !roster.freqCooldownUntil && Array.isArray(roster.data)) {
                    this.rememberFarmFriendRoster(parseFarmFriendRoster(roster.data, ctx.uId, ctx.qq));
                }
                return true;
            }, true);
        }
        return true;
    }
}
