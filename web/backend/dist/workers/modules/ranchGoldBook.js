import { experienceInteger as integer } from '../experience.js';
import { ranchBagRows, ranchCubStock } from './ranchCubBag.js';
function record(value) {
    if (value && typeof value === 'object' && !Array.isArray(value))
        return value;
}
function receipt(reply) {
    const code = integer(record(reply.data)?.ecode);
    if (code === undefined)
        return 'unknown';
    if (code !== 0)
        return 'rejected';
    return reply.ok ? 'accepted' : 'unknown';
}
function rewardBits(data, type, volume, chapter) {
    if (!Array.isArray(data))
        return;
    const row = data.map(record).find((item) => integer(item?.type) === type &&
        integer(item?.zj_index) === volume && integer(item?.tj_index) === chapter);
    return row ? integer(row.bits) : 0;
}
function heldCubs(reply) {
    const rows = ranchBagRows(reply);
    return rows && new Set(rows.flatMap(row => {
        const stock = ranchCubStock(row);
        return stock && stock.num > 0 ? [stock.id] : [];
    }));
}
const requiredLitAnimals = { 4: 0, 3: 4, 2: 7, 1: 9 };
/** 0x6bb070 visits the configured chapters with the current bag and ordinary harvest history. */
export async function runRanchGoldBook(ctx) {
    if (!ctx.chapters.length || !ctx.qq)
        return true;
    const { cgi } = ctx;
    const home = await cgi.callMC('MCHBookHome', { act: 'index', uin: ctx.qq });
    if (!ctx.check(home))
        return false;
    const data = record(home.data);
    if (!data || receipt(home) !== 'accepted')
        return true;
    let green = integer(data.green_mn);
    const blue = integer(data.blue_mn);
    const red = integer(data.red_mn);
    if (green === undefined || blue === undefined || red === undefined || green < 0 || blue < 0 || red < 0)
        return true;
    const bag = await cgi.getPasturePackage();
    if (!ctx.check(bag))
        return false;
    let cubs = heldCubs(bag);
    let incompleteType;
    let incompleteVolume = Infinity;
    let incompleteChapter = Infinity;
    for (const { name, type, volume, chapter, animals } of ctx.chapters) {
        // 0x6bb2b5 and 0x6bbbad track the earlier unfinished volume and chapter.
        if (volume > incompleteVolume)
            continue;
        const entries = animals.flatMap((animal) => {
            const progress = ctx.progress(animal.id);
            return progress ? [{ ...animal, ...progress }] : [];
        });
        const skipCommon = type === incompleteType;
        if (!skipCommon) {
            incompleteVolume = Infinity;
            incompleteChapter = Infinity;
        }
        const chapterParams = { type, zj_index: volume, tj_index: chapter };
        let lit = 0;
        let stars = 0;
        for (const animal of entries) {
            if (skipCommon && animal.level === 4)
                continue;
            if (animal.lit) {
                lit++;
                stars += animal.stars;
                continue;
            }
            if (!cubs || cubs.has(animal.id) || ctx.activeAnimals.has(animal.id) ||
                (animal.level !== 4 && lit !== requiredLitAnimals[animal.level]))
                continue;
            if (green < animal.green) {
                const count = animal.green - green;
                const purchase = await cgi.callMCOnce('MCHBookBuy', { act: 'gold_buy', num: count });
                if (!ctx.check(purchase))
                    return false;
                const status = receipt(purchase);
                if (status === 'unknown')
                    return true;
                if (status === 'accepted') {
                    green += count;
                    ctx.record('金钻图鉴购买绿币', `金钻图鉴购买绿币 ×${count}，消耗 ${count * 200} 金钻`);
                }
            }
            if (green < animal.green || blue < animal.blue || red < animal.red)
                continue;
            const exchange = await cgi.callMCOnce('MCHBookExchange', { act: 'dui', ...chapterParams, level: animal.level, id: animal.id });
            if (!ctx.check(exchange))
                return false;
            const status = receipt(exchange);
            if (status === 'unknown')
                return true;
            if (status === 'rejected') {
                const dian = await cgi.callMCOnce('MCHBookDian', { act: 'dian', ...chapterParams, tj_index: chapter - 1 });
                if (!ctx.check(dian))
                    return false;
                const dianStatus = receipt(dian);
                if (dianStatus === 'accepted')
                    ctx.record('点亮金钻图鉴', `金钻图鉴「${name}」点亮`);
                if (dianStatus === 'unknown')
                    return true;
                continue;
            }
            green -= animal.green;
            ctx.record('金钻图鉴兑换幼崽', `金钻图鉴「${name}」兑换幼崽 #${animal.id}`);
            if ((integer(record(exchange.data)?.free_cnt) ?? 0) > 0) {
                const card = await cgi.callMCOnce('MCHBookOpenPai', { act: 'pai_open', type: 1 });
                if (!ctx.check(card))
                    return false;
                const cardStatus = receipt(card);
                if (cardStatus === 'unknown')
                    return true;
                if (cardStatus === 'accepted')
                    ctx.record('金钻图鉴翻牌', '金钻图鉴免费翻牌');
            }
            const updated = await cgi.getPasturePackage();
            if (!ctx.check(updated))
                return false;
            cubs = heldCubs(updated);
            cubs?.add(animal.id);
        }
        if (chapter > incompleteChapter)
            continue;
        const rewards = [
            { giftType: 2, amount: lit, thresholds: [3, 5, 10], mask: rewardBits(data.tj_pack_bits, type, volume, chapter) },
            { giftType: 1, amount: stars, thresholds: [10, 20, 30], mask: rewardBits(data.tj_star_bits, type, volume, chapter) },
        ];
        for (const { giftType, amount, thresholds, mask } of rewards) {
            if (mask === undefined)
                continue;
            for (const [index, threshold] of thresholds.entries()) {
                if (amount < threshold || (mask & (1 << index)))
                    continue;
                const pack = await cgi.callMCOnce('MCHBookOpenBox', { act: 'get_tj_pack', ...chapterParams, gift_type: giftType, id: index + 1 });
                if (!ctx.check(pack))
                    return false;
                const status = receipt(pack);
                if (status === 'unknown')
                    return true;
                if (status !== 'accepted')
                    continue;
                ctx.record('领取金钻图鉴奖励', `金钻图鉴「${name}」领取 ${threshold} ${giftType === 2 ? '种' : '星'}奖励`);
                if (giftType === 2 && threshold === 10) {
                    const dian = await cgi.callMCOnce('MCHBookDian', { act: 'dian', ...chapterParams });
                    if (!ctx.check(dian))
                        return false;
                    const dianStatus = receipt(dian);
                    if (dianStatus === 'accepted')
                        ctx.record('点亮金钻图鉴', `金钻图鉴「${name}」点亮`);
                    if (dianStatus === 'unknown')
                        return true;
                }
            }
        }
        if (lit < 10) {
            incompleteType = type;
            incompleteVolume = volume;
            incompleteChapter = chapter;
        }
    }
    return true;
}
