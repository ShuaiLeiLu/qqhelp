import { experienceInteger as integer } from '../experience.js';
// 0x7303f8 maps the original option groups to slot IDs and their fixed crystal prices.
const catalog = [
    ['BJ', '暴击碎片', [[1, 50], [2, 100], [3, 150], [4, 250]]],
    ['SB', '闪避碎片', [[5, 50], [6, 100], [7, 150], [8, 250]]],
    ['XX', '吸血碎片', [[9, 50], [10, 100], [11, 150], [12, 250]]],
    ['FY', '防御碎片', [[13, 50], [14, 100], [15, 150], [16, 250]]],
    ['GBJ', '高级暴击碎片', [[17, 200], [18, 400]]],
    ['GSB', '高级闪避碎片', [[19, 200], [20, 400]]],
    ['GXX', '高级吸血碎片', [[21, 200], [22, 400]]],
    ['GFY', '高级防御碎片', [[23, 200], [24, 400]]],
    ['White', '白色营养液', [[25, 100], [26, 200], [27, 400], [28, 1000]]],
    ['Red', '红色营养液', [[29, 50], [30, 100], [31, 200], [32, 500]]],
    ['Yellow', '黄色营养液', [[33, 200], [34, 400], [35, 800]]],
    ['ZTL', '中级体力果', [[36, 400], [37, 1000]]],
    ['GTL', '高级体力果', [[38, 800], [39, 2000]]],
    ['ZJY', '中级经验果', [[40, 400], [41, 1000]]],
    ['GJY', '高级经验果', [[42, 800], [43, 2000]]],
    ['ZXL', '中级洗练果', [[44, 500], [45, 1500]]],
    ['3Colors', '三色精华', [[47, 1200], [48, 1800]]],
    ['7Colors', '七彩精华', [[50, 1200]]],
    ['XXS', '星星石', [[51, 2000], [55, 6000], [59, 10000]]],
    ['PTWCD', '普通忘尘丹', [[54, 4000]]],
    ['JLZSCJ', '精良战士长剑', [[56, 48000]]],
    ['JLZSHJ', '精良战士护甲', [[57, 40000]]],
    ['GJWCD', '高级忘尘丹', [[58, 16000]]],
    ['JLZSJZ', '精良战士戒指', [[60, 40000]]],
    ['JLZSSP', '精良战士饰品', [[61, 48000]]],
    ['TJWCD', '特级忘尘丹', [[62, 60000]]],
];
const offersById = new Map(catalog.flatMap(([key, name, entries]) => entries.map(([id, price]) => [id, { id, key: `MPExchange_${key}`, name, price }])));
function mask(value) {
    const number = integer(value);
    return number !== undefined && number >= -0x80000000 && number <= 0xffffffff ? number : undefined;
}
/** 0x73135c scans both bank words low bit first. Slot 32 occurs at the seam. */
export function magicPoolCrystalOffers(shop, selection) {
    const selected = new Set(Array.isArray(selection) ? selection.map(value => {
        const token = typeof value === 'string' ? value.trim() : value;
        return integer(token) ?? token;
    }) : []);
    return [
        [1, mask(shop.exShop), mask(shop.exShopLimit)],
        [32, mask(shop.exShop2), mask(shop.exShopLimit2)],
    ].flatMap(([first, available, limited]) => {
        if (available === undefined || limited === undefined)
            return [];
        const eligible = available & ~limited;
        const offers = [];
        for (let bit = 0; bit < 32; bit++) {
            if (((eligible >>> bit) & 1) === 0)
                continue;
            const offer = offersById.get(first + bit);
            if (offer && (selected.has(offer.id) || selected.has(offer.name) || selected.has(offer.key)))
                offers.push(offer);
        }
        return offers;
    });
}
