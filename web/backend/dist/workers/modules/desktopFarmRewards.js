import { experienceInteger as integer } from '../experience.js';
const rewardLabels = {
    wheel: '领取手机农场大转轮奖励',
    alarm: '领取农场每日QQ闹钟应用奖励',
    signin: '手机农场签到成功',
};
function object(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
function confirmed(reply) {
    const data = object(reply.data);
    if (reply.ok && (data?.ecode === 0 || data?.ecode === '0'))
        return data;
}
function reportGifts(context, source, gifts) {
    const wheel = source === 'wheel';
    const prizes = Array.isArray(gifts) ? gifts.flatMap((value) => {
        const gift = object(value);
        const type = integer(gift?.type);
        const id = integer(gift?.id) ?? 0;
        const amount = integer(source === 'signin' ? gift?.val : gift?.num);
        if (type === (wheel ? 6 : 106) && amount && amount > 0)
            return [`金币+${amount}`];
        if (type === (wheel ? 1 : 101) && id > 0 && (!wheel || amount !== undefined)) {
            return [`${context.cropName(id) ?? `种子 #${id}`}×${wheel ? amount : 1}`];
        }
        if (wheel && type === 23 && id > 0 && amount !== undefined) {
            const name = context.fishName(id);
            if (name)
                return [`${name}×${amount}`];
        }
        return [];
    }) : [];
    context.note(rewardLabels[source], prizes.join('、') || undefined);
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
        reportGifts(context, 'wheel', wheel.gift);
    const exchange = await cgi.farmAlarmGift();
    if (!check(exchange))
        return false;
    const alarm = confirmed(exchange);
    if (alarm)
        reportGifts(context, 'alarm', alarm.item);
    const reply = await cgi.farmMobileSigninInfo();
    if (!check(reply))
        return false;
    if (!reply.ok || integer(object(object(reply.data)?.login)?.count) !== 1)
        return true;
    const signin = await cgi.farmMobileSignin();
    if (!check(signin))
        return false;
    const reward = confirmed(signin);
    if (reward)
        reportGifts(context, 'signin', reward.gifts);
    return true;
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
