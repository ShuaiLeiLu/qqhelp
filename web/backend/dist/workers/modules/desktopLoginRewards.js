import { experienceInteger as integer } from '../experience.js';
function object(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
function confirmed(reply, domain = 'farm') {
    const data = object(reply.data);
    const code = data?.ecode;
    if (reply.ok && (domain === 'ranch' ? integer(code) === 0 : code === 0 || code === '0'))
        return data;
}
function reportGifts(context, gifts, source) {
    const wheel = source.kind === 'wheel';
    const domain = wheel ? 'farm' : source.domain;
    const area = domain === 'farm' ? '农场' : '牧场';
    const label = wheel ? '领取手机农场大转轮奖励' : source.kind === 'alarm' ? `领取${area}每日QQ闹钟应用奖励` : `手机${area}签到成功`;
    const prizes = Array.isArray(gifts) ? gifts.flatMap((value) => {
        const gift = object(value);
        const type = integer(gift?.type);
        const id = integer(gift?.id) ?? 0;
        const amount = integer(source.kind === 'signin' ? gift?.val : gift?.num);
        if (type === (wheel ? 6 : 106) && amount && amount > 0)
            return [`金币+${amount}`];
        if (type === (wheel ? 1 : 101) && id > 0 && (!wheel || amount !== undefined)) {
            const fallback = domain === 'ranch' ? `幼崽 #${id}` : `种子 #${id}`;
            return [`${context.itemName(id) ?? fallback}×${wheel ? amount : 1}`];
        }
        if (wheel && type === 23 && id > 0 && amount !== undefined) {
            const name = source.fishName(id);
            if (name)
                return [`${name}×${amount}`];
        }
        return [];
    }) : [];
    context.note(label, prizes.join('、') || undefined);
}
async function runAlarmGift(context, domain) {
    const reply = await context.cgi.mobileAlarmGift(domain);
    if (!context.check(reply))
        return false;
    const data = confirmed(reply, domain);
    if (data)
        reportGifts(context, data.item, { kind: 'alarm', domain });
    return true;
}
async function runMobileSignin(context, domain) {
    const { cgi, check } = context;
    const reply = await cgi.mobileSigninInfo(domain);
    if (!check(reply))
        return 'stopped';
    if (!reply.ok || integer(object(object(reply.data)?.login)?.count) !== 1)
        return 'unavailable';
    const signin = await cgi.mobileSignin(domain);
    if (!check(signin))
        return 'stopped';
    const data = confirmed(signin, domain);
    if (data)
        reportGifts(context, data.gifts, { kind: 'signin', domain });
    return 'attempted';
}
/** 0x70e1c0 runs all three mobile reward paths in order. */
export async function runFarmMobileRewards(context) {
    const { cgi, check } = context;
    const params = { uIdx: 0, uinY: context.qq, market: 1, appid: 353, version: '3.0.0', platform: 14 };
    if (!check(await cgi.callNC('NCNewAndroidHome', params)))
        return false;
    const draw = await cgi.callNCOnce('NCNewAndroid', params);
    if (!check(draw))
        return false;
    const wheel = confirmed(draw);
    if (wheel)
        reportGifts(context, wheel.gift, { kind: 'wheel', fishName: context.fishName });
    return await runAlarmGift(context, 'farm') && await runMobileSignin(context, 'farm') !== 'stopped';
}
/** 0x6ae714 gates both pasture gifts on login.count=1. */
export async function runRanchMobileRewards(context) {
    const signin = await runMobileSignin(context, 'ranch');
    if (signin !== 'attempted')
        return signin === 'unavailable';
    return runAlarmGift(context, 'ranch');
}
export const FARM_ATLAS_ACTIVITY_PACKS = [307, 308, 309];
/** 0x70a300 uses the first item quantity to distinguish coins from farm experience. */
export async function claimFarmAtlasActivityPack({ cgi, check, note }, packid) {
    const reply = await cgi.farmAtlasActivityPack(packid);
    if (!check(reply))
        return false;
    const items = confirmed(reply)?.item;
    const amount = Array.isArray(items) ? integer(object(items[0])?.num) : undefined;
    if (amount === undefined || amount < -0x80000000 || amount > 0x7fffffff)
        return undefined;
    const coins = amount === 1000;
    note('领取图鉴奖励', `${coins ? '金币' : '经验'}+${amount}`);
    return { field: coins ? 'money' : 'exp', amount };
}
/** 0x709f88 prints the six server fields and calls 0x709dc0 after code=1. */
export async function runFarmAssessment({ cgi, qq, check, note }) {
    const params = { uIdx: 0, uinY: qq };
    const home = await cgi.callNC('NCScore', params);
    if (!check(home))
        return false;
    const data = object(home.data);
    if (!home.ok || !data || integer(data.code) !== 1)
        return true;
    const [land, crop, fish, item, dog, score] = ['land', 'crop', 'fish', 'item', 'dog', 'score'].map((field) => {
        const value = data[field];
        return typeof value === 'string' || typeof value === 'number' ? value : '';
    });
    note('等级评估信息', `[土地 ${land}]+[作物 ${crop}]+[鱼 ${fish}]+[装饰 ${item}%]+[狗 ${dog}%]=[总分 ${score}]`);
    const draw = await cgi.callNCOnce('NCScoreDraw', params);
    if (!check(draw))
        return false;
    if (confirmed(draw))
        note('自动领取等级评估奖励');
    return true;
}
