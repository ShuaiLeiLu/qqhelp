import { RANCH_FEED_COINS_THEN_COUPONS } from './config.js';
import { ranchOptionalInt64 } from './workers/modules/ranchInventoryFields.js';
const rewards = { JZ: '金钻', JB: '金币', JY: '经验', JL: '精力', DQ: '点券', QYB: '奇遇币' };
function storedInt64(integer) {
    const n = Number(integer);
    return Number.isSafeInteger(n) ? n : integer.toString();
}
function desktopNumber(value, min, max, acceptText = false) {
    const n = acceptText && typeof value === 'string' && /^\d+$/.test(value) ? Number(value) : value;
    if (typeof n === 'number' && Number.isInteger(n) && n >= min && n <= max)
        return n;
}
function desktopAnimalId(value) {
    const id = ranchOptionalInt64(value);
    if (id !== undefined && id >= 0n && id <= 0x7fffffffn)
        return Number(id);
}
function stockMode(doc, house) {
    if (doc[`${house}Bag`])
        return 'bag';
    const first = Boolean(doc[`${house}BagFirst`]);
    if (doc[`TopLevel${house}Animal`])
        return first ? 'bagFirstTopLevel' : 'topLevel';
    if (doc[`TopMoney${house}Animal`])
        return first ? 'bagFirstTopMoney' : 'topMoney';
    if (doc[`TopExp${house}Animal`])
        return first ? 'bagFirstTopExp' : 'topExp';
    if (first)
        return 'bagFirst';
}
/** 0x68b637 / 0x68b80a serialize Delphi name=value entries using the default comma delimiter. */
export function desktopSaleIds(value) {
    // A present scalar has no name=value entries. An absent field leaves the saved list alone.
    if (value === null || typeof value === 'boolean' || typeof value === 'number')
        return '';
    if (typeof value !== 'string')
        return;
    const seen = new Set();
    const selected = [];
    // 0x42b0d4 stops at NUL. Commas and ASCII control/space delimit unquoted fields.
    const text = value.split('\0', 1)[0];
    for (const field of text.matchAll(/"((?:[^"]|"")*)(?:"|$)|[^,\x00-\x20]+/g)) {
        const token = field[1] === undefined ? field[0] : field[1].replaceAll('""', '"');
        const separator = token.indexOf('=');
        if (separator < 1)
            continue;
        const id = token.slice(0, separator);
        if (!/^[1-9]\d*$/.test(id) || Number(id) > 0x7fffffff || seen.has(id))
            continue;
        // Values[IntToStr(cId)] selects the first matching name, even if its value is not "1".
        seen.add(id);
        if (token.slice(separator + 1) === '1')
            selected.push(id);
    }
    return selected.join(',');
}
export function readDesktopRanchSettings(doc) {
    const result = {};
    // These controls use the native Boolean getter, including nonempty strings.
    for (const [key, field] of [['JZBuyTools', 'jzBuyTools'], ['AutoFeedHigh', 'autoFeedHigh'],
        ['AutoSaleHigh', 'autoSaleHigh'], ['AutoHighTool', 'autoHighTool'],
        ['AutoCallFlyHelp', 'autoCallFlyHelp'], ['AutoSaleFly', 'autoSaleFly'],
        ['SpritePlayGame', 'spritePlayGame'], ['AutoBuyToyJZ', 'autoBuyToyJz'], ['AutoBuyToyJB', 'autoBuyToyJb'],
        ['MCBookAnimal', 'mcBookAnimal'], ['MCHBookAnimal', 'mchBookAnimal'], ['LightAllAnimals', 'lightAllAnimals'],
        ['AutoGoldAnimal', 'autoGoldAnimal'], ['WoAnimal', 'woAutoStock'], ['PeAnimal', 'peAutoStock'],
        ['WoBagFirst', 'woBagFirst'], ['PeBagFirst', 'peBagFirst'],
        ['WoResearch', 'woResearch'], ['PeResearch', 'peResearch'], ['UpWoKY', 'upWoKy'], ['UpPeKY', 'upPeKy'],
        ['AutoBuyFood', 'autoBuyFood'], ['AutoBuyFeed', 'autoBuy'],
        ['NOMCFullBag', 'noMcFullBag'], ['AutoXunBao', 'autoXunBao'], ['MCUseTool', 'useTool'],
        ['NOHarvest', 'noHarvest'], ['AutoMCFreshExp', 'autoFreshExp'], ['AutoMCFreshExpOnly', 'autoFreshExpOnly'],
        ['MCLoginSign', 'closeLoginSign'], ['MyMCHelp', 'myHelp'], ['MyPost', 'myPost'],
        ['MCFriendHelp', 'friendHelp'], ['FriendPost', 'friendPost'], ['FullPost', 'fullPost'], ['AutoFeed', 'autoFeed'],
        ['MCNoScrounge', 'noScrounge'], ['MCWhiteNoScrounge', 'mcWhiteNoScrounge'],
        ['MCWhiteNoHelp', 'mcWhiteNoHelp'], ['MCWhiteGift', 'mcWhiteGift'],
        ['MCLowLevel', 'lowLevel'], ['MCHelpScan', 'helpScan'], ['UpWo', 'upWo'], ['UpPe', 'upPe'],
        ['MCWorkRest', 'restDelay'], ['MCCheckTime', 'checkServerTime'],
        ['MCScanFriendRest', 'scanFriendRest'], ['MCScroungeDelay', 'scroungeDelay'],
        ['RefreshMyPasture', 'refreshMyPasture'], ['isHunter', 'isHunter']]) {
        if (Object.hasOwn(doc, key))
            result[field] = Boolean(doc[key]);
    }
    for (const house of ['Wo', 'Pe']) {
        const key = house === 'Wo' ? 'wo' : 'pe';
        const mode = stockMode(doc, house);
        if (mode)
            result[`${key}Select`] = mode;
        const id = desktopAnimalId(doc[`${house}AnimalID`]);
        if (id !== undefined)
            result[`${key}AnimalId`] = id;
        const target = desktopAnimalId(doc[`${house}ResearchID`]);
        if (target !== undefined)
            result[`${key}ResearchTarget`] = String(target);
    }
    const coins = doc.CoinsBuyFeed;
    const coupons = doc.DQBuyFeed;
    if (coins !== undefined || coupons !== undefined) {
        result.highFeedBuyMode = coins ? (coupons ? RANCH_FEED_COINS_THEN_COUPONS : '金币购买饲料') : (coupons ? '点券购买饲料' : '不购买');
    }
    for (const [prefix, field] of [['Bird', 'birdDispatchRewards'], ['LevelUp', 'birdLevelUpRewards']]) {
        const flags = Object.entries(rewards).map(([suffix, reward]) => ({ reward, value: doc[prefix + suffix] }));
        if (flags.some(flag => flag.value !== undefined)) {
            result[field] = flags.filter(flag => Boolean(flag.value)).map(flag => flag.reward);
        }
    }
    for (const [list, field, toggle, enabled, keepKey, keepField] of [
        ['MC.Sale', 'mcSaleProductIds', 'MCAutoSale', 'mcAutoSale', 'MCKeepLow', 'mcAutoSaleKeep'],
        ['MC.CubSale', 'mcCubSaleIds', 'MCCubAutoSale', 'mcAutoCubSale', 'MCCubKeepLow', 'mcAutoCubSaleKeep'],
    ]) {
        const ids = desktopSaleIds(doc[list]);
        const raw = doc[keepKey];
        const integer = raw === null || raw === '' ? 0n : ranchOptionalInt64(raw);
        const keep = typeof raw === 'string' && /^0\d{1,4}$/.test(raw) ? raw
            : integer !== undefined ? storedInt64(integer) : undefined;
        if (ids !== undefined)
            result[field] = ids;
        if (keep !== undefined)
            result[keepField] = keep;
        if (Object.hasOwn(doc, toggle)) {
            const sell = Boolean(doc[toggle]);
            const validList = !Object.hasOwn(doc, list) || ids !== undefined;
            const validKeep = !Object.hasOwn(doc, keepKey) || keep !== undefined;
            if (!sell || (validList && validKeep))
                result[enabled] = sell;
        }
    }
    if (Object.hasOwn(doc, 'AutoBuyFoodLow')) {
        const threshold = ranchOptionalInt64(doc.AutoBuyFoodLow) ?? 0n;
        result.autoBuyFoodLow = storedInt64(threshold);
    }
    for (const [key, field, digits] of [['MCWorkTime', 'workMinutes', 3], ['MCRestTime', 'restDelayMinutes', 3],
        ['MCCheckServerTimeNum', 'checkServerTimeMinutes', 3]]) {
        const value = doc[key];
        // Preserve fractional minutes until the setting form is saved. The running
        // clock reads Int64 while the work/rest edits load the numeric text getter.
        if (typeof value === 'number' && value >= 0.0001 && value <= 999 && !Number.isInteger(value)) {
            result[field] = value;
            continue;
        }
        if (typeof value === 'string' && value.length > digits)
            continue;
        const minutes = desktopNumber(value, 0, 10 ** digits - 1, true);
        if (minutes !== undefined)
            result[field] = minutes;
    }
    return result;
}
