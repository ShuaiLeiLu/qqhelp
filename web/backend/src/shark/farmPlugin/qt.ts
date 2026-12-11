// @ts-nocheck
// 原包 qt.jsc 的函数文本与模块初始化常量。每个账号独立创建状态。
import { FarmGameDate as Date } from './gameDate.js';
export function qtModule(modules) {
    const { player } = modules.shark;
    const { bizUtils } = modules.utils;
    const { pluginStatus } = modules.model;
    const { timestamp, slog } = modules.common;
    async function runQtAuto() {
        const rule = player.rule;
        if (!rule.enable_qt)
            return;
        const st = pluginStatus.other.qt;
        if (st.running)
            return;
        const intervalMin = Number(rule.qt_interval) || 30;
        if (st.lastTime && timestamp() - st.lastTime < intervalMin * 60)
            return;
        st.running = true;
        try {
            await passQt(st);
            st.ok = true;
            st.direction = '';
        }
        catch (e) {
            st.ok = false;
            st.direction = (e && e.message) || String(e);
            slog(st, `${P}本轮执行异常[${st.direction}]`, true);
        }
        st.lastTime = timestamp();
        st.running = false;
    }
    function nextBoundary() {
        const d = new Date(timestamp() * 1000);
        d.setHours(d.getHours() >= 12 ? 24 : 12, 0, 0, 0);
        return Math.floor(d.getTime() / 1000);
    }
    async function passQt(st) {
        const rule = player.rule;
        const acts = { order: 0, shop: 0, oil: 0, back: 0, go: 0, up: 0 };
        // ===== 全量信息 =====
        const res = await bizUtils.actpost(0, `${P}-全量信息`, '{!nc}query', { act: 2110001 });
        if (!res || res.ecode) {
            slog(st, `${P}获取深海探险信息失败[${(res && res.direction) || '未知错误'}]`, true);
            return;
        }
        const oil = res.oil || 0;
        const level = res.level || 1;
        const coin = res.coin || 0;
        const unlockArea = res.unlockArea || 1;
        let submarines = res.vSubmarine || [];
        const skills = res.skill || [];
        const vt = (id) => res['vt' + id] || 0;
        slog(st, `${P}等级${level} 金币${coin} 油${oil} 潜艇${submarines.length}艘 海域1~${unlockArea} 免费扳手${vt(1579)} 付费扳手${vt(1580)}`);
        // ===== ① 探险订单 =====
        if (rule.orderEnable && Array.isArray(res.order)) {
            for (let id = 1; id <= res.order.length; id++) {
                const od = res.order[id - 1];
                if (od.status)
                    continue;
                const items = od.o || [];
                const itemsText = items.map((i) => `${qtItemName(i.id)}x${i.num}`).join(' ');
                const enough = items.every((i) => vt(i.id) >= i.num);
                // 库存前N种矿物限制（仅对需1种矿物的订单生效）
                let topOk = true;
                if (rule.orderOreTopN > 0 && items.length === 1) {
                    const topIds = Object.keys(res)
                        .filter((k) => k.startsWith('vt'))
                        .sort((a, b) => res[b] - res[a])
                        .slice(0, rule.orderOreTopN)
                        .map((k) => Number(k.replace('vt', '')));
                    topOk = topIds.includes(items[0].id);
                }
                const canSubmit = (rule.orderMoneyLimit || 0) <= (od.addCoin || 0) &&
                    (rule.orderExpLimit || 0) <= (od.addExp || 0) &&
                    (rule.orderItemLimit || 0) <= items.length &&
                    enough && topOk;
                const cmd = canSubmit ? 'draw' : 'ref';
                const ret = await bizUtils.actpost(1, `${P}-${canSubmit ? '提交' : '刷新'}${id}号订单(${itemsText})`, '{!nc}exchange', { act: 2110008, cmd, id });
                if (ret && !ret.ecode) {
                    if (canSubmit) {
                        acts.order += 1;
                        slog(st, `${P}提交${id}号订单成功：${itemsText}，金币x${od.addCoin} 经验x${od.addExp}`);
                    }
                }
                else {
                    slog(st, `${P}${canSubmit ? '提交' : '刷新'}${id}号订单失败[${(ret && ret.direction) || '未知错误'}]`, true);
                    break;
                }
            }
        }
        // ===== ② 商店（12小时一次） =====
        if (rule.shopEnable && Array.isArray(rule.shopItemIds) && rule.shopItemIds.length > 0) {
            if (!(st._shopNext && timestamp() < st._shopNext)) {
                const shopRes = await bizUtils.actpost(0, `${P}-商店信息`, '{!nc}query', { act: 2110010 });
                if (shopRes && !shopRes.ecode) {
                    st._shopNext = nextBoundary();
                    const onSale = [];
                    for (let i = 1; shopRes.exShop > 0; i++) {
                        if (shopRes.exShop % 2 === 1)
                            onSale.push(QT_SHOP_LIST[i - 1]);
                        shopRes.exShop >>= 1;
                    }
                    for (let i = 32; shopRes.exShop2 > 0; i++) {
                        if (shopRes.exShop2 % 2 === 1)
                            onSale.push(QT_SHOP_LIST[i - 1]);
                        shopRes.exShop2 >>= 1;
                    }
                    let remainCoin = coin;
                    for (const good of onSale) {
                        if (!rule.shopItemIds.includes(good.itemId))
                            continue;
                        if (remainCoin < good.price) {
                            slog(st, `${P}金币不足跳过${good.name}（需${good.price}）`);
                            continue;
                        }
                        const ret = await bizUtils.actpost(1, `${P}-购买${good.name}`, '{!nc}exchange', { act: 2110012, id: good.id });
                        if (ret && !ret.ecode) {
                            remainCoin -= good.price;
                            acts.shop += 1;
                            slog(st, `${P}购买${good.name}成功，金币-${good.price}`);
                        }
                        else {
                            slog(st, `${P}购买${good.name}失败[${(ret && ret.direction) || '未知错误'}]`, true);
                            break;
                        }
                    }
                }
            }
        }
        // ===== ③ 升级指定潜艇 =====
        const upCfg = rule.upgradeSubmarine || {};
        if (rule.upgradeEnable && upCfg.index > 0 && submarines.length >= upCfg.index) {
            const ship = QT_SHIPS.find((m) => m.id === upCfg.index) || { name: upCfg.index + '号潜艇' };
            let sub = submarines[upCfg.index - 1];
            let level = sub.level || 1;
            let exp = sub.exp || 0;
            let target = Math.min(upCfg.targetLevel || 0, ship.max_lv || 100);
            for (let guard = 0; guard < 60 && level < target; guard++) {
                const need = level * level * 100;
                const remain = Math.max(0, need - exp);
                // 优先消耗高价值零件（只在剩余经验够一件时才用，避免浪费）
                const part = QT_PARTS.find((p) => vt(p.itemId) > 0 && p.cost <= remain);
                if (!part)
                    break;
                const num = Math.min(100, vt(part.itemId), Math.floor(remain / part.cost) + 1);
                if (num <= 0)
                    break;
                const ret = await bizUtils.actpost(1, `${P}-${ship.name}使用${part.name}x${num}升级`, '{!nc}exchange', { act: 2110003, id: part.idx, num, index: upCfg.index });
                if (!ret || ret.ecode) {
                    slog(st, `${P}${ship.name}升级失败[${(ret && ret.direction) || '未知错误'}]`, true);
                    break;
                }
                acts.up += 1;
                level = ret.level != null ? ret.level : level;
                exp = ret.exp != null ? ret.exp : exp + part.cost * num;
                slog(st, `${P}${ship.name}升级：Lv${level} 经验${exp}/${level * level * 100}`);
            }
            // 加点
            if (upCfg.type && QT_TYPES[upCfg.type]) {
                let extra = sub.extra || 0;
                for (let guard = 0; guard < 30 && extra > 0; guard++) {
                    const ret = await bizUtils.actpost(1, `${P}-${ship.name}加点${QT_TYPES[upCfg.type].name}`, '{!nc}exchange', { act: 2110014, index: upCfg.index, type: upCfg.type });
                    if (!ret || ret.ecode)
                        break;
                    extra -= 1;
                    acts.up += 1;
                }
            }
        }
        // ===== ④ 开油桶 =====
        if (rule.freeWrench || rule.wrench) {
            let wrench = (rule.freeWrench ? vt(1579) : 0) + Math.max(rule.wrench ? vt(1580) - (rule.wrenchLimit || 0) : 0, 0);
            if (wrench > 0) {
                const vipLv = player.farm_vip_level || 0;
                const maxOil = 150 + level * 10 + vipLv * 5;
                const avgOil = Math.floor(maxOil / 3.5);
                let drums = res.vOil || [0, 0, 0, 0, 0];
                // 起始桶位：优先接着上轮低油桶开
                let startIndex = st._oilStart || 0;
                if (!startIndex) {
                    const idx = drums.findIndex((v) => v >= avgOil);
                    startIndex = idx !== -1 ? idx + 1 : 1;
                }
                for (let guard = 0; guard < 60 && wrench > 0; guard++) {
                    if (drums.some((v) => v)) {
                        const ret = await bizUtils.actpost(1, `${P}-刷新油桶`, '{!nc}exchange', { act: 2110007, cmd: 'ref' });
                        if (!ret || ret.ecode) {
                            slog(st, `${P}刷新油桶失败`, true);
                            break;
                        }
                        drums = [0, 0, 0, 0, 0];
                    }
                    const ret = await bizUtils.actpost(1, `${P}-开${startIndex}号油桶`, '{!nc}exchange', { act: 2110007, cmd: 'draw', id: startIndex });
                    if (!ret || ret.ecode) {
                        slog(st, `${P}打开${startIndex}号油桶失败`, true);
                        break;
                    }
                    const add = ret.add || 0;
                    wrench -= 1;
                    acts.oil += add;
                    drums[startIndex - 1] = add;
                    slog(st, `${P}打开${startIndex}号桶，获得燃油x${add}升`);
                    if (avgOil > add)
                        startIndex = (startIndex % 5) + 1;
                }
                st._oilStart = 0; // 下轮从查找均值桶位开始
            }
        }
        // ===== ⑤ 外派 =====
        if (rule.sendEnable) {
            const now = timestamp();
            let minOil = 0;
            const timeList = [];
            // 返航与领奖
            for (let i = 0; i < submarines.length; i++) {
                const sub = submarines[i];
                const ship = QT_SHIPS.find((m) => m.id === sub.index) || { name: sub.index + '号潜艇' };
                if (sub.stamp > now) {
                    timeList.push(sub.stamp - now);
                    continue;
                }
                if (sub.status === 1) {
                    const ret = await bizUtils.actpost(1, `${P}-${ship.name}返航`, '{!nc}exchange', { act: 2110009, cmd: 'end', index: sub.index });
                    if (!ret || ret.ecode) {
                        slog(st, `${P}${ship.name}返航失败`, true);
                        break;
                    }
                    acts.back += 1;
                    if ((player.farm_vip_level || 0) >= 3) {
                        submarines[i].status = 2;
                        i--;
                        continue;
                    } // VIP3免等待直接领奖
                }
                else if (sub.status === 2) {
                    const ret = await bizUtils.actpost(1, `${P}-${ship.name}领奖`, '{!nc}exchange', { act: 2110009, cmd: 'draw', index: sub.index });
                    if (!ret || ret.ecode) {
                        slog(st, `${P}${ship.name}领奖失败`, true);
                        break;
                    }
                    acts.back += 1;
                    if (Array.isArray(ret.pkg)) {
                        const text = ret.pkg.map((p) => (typeof p === 'number' ? qtItemName(p) : `${qtItemName(p.id)}x${p.num}`)).join(' ');
                        slog(st, `${P}${ship.name}领取奖励：${text}`);
                    }
                    submarines[i].status = 0;
                    submarines[i].areaid = 0;
                    submarines[i].stamp = 0;
                }
                // 计算技能加成（id3加速→深度+2/级，id4节能→省油4*级-2）
                let totalH2 = 0;
                let totalSave = 0;
                for (const sIdx of sub.skill || []) {
                    const sk = skills.find((s) => s.index === sIdx) || {};
                    if (sk.id === 3)
                        totalH2 += 2 * (sk.level || 0);
                    if (sk.id === 4)
                        totalSave += 4 * (sk.level || 0) - 2;
                }
                submarines[i].high = (sub.high || 0) + totalH2;
                submarines[i].save = (sub.save || 0) + totalSave;
                submarines[i].name = ship.name;
            }
            // 可外派判断
            const saveMax = Math.max(0, ...submarines.map((s) => s.save || 0));
            let usableOil = oil;
            submarines.forEach((s) => { usableOil += s.save || 0; });
            if (saveMax + oil >= minOil && Array.isArray(rule.submarines) && rule.submarines.length > 0) {
                // 海域排序（可去海域按库存矿物量匹配度降序）
                const sortAreas = QT_AREAS
                    .filter((a) => a.id === 1 || (a.id === 10 && unlockArea >= 10) || (a.id <= unlockArea && a.id % 2 === unlockArea % 2))
                    .map((a) => ({
                    ...a,
                    ares: a.itemIds.map((iid) => vt(iid)).sort((x, y) => y - x),
                }))
                    .sort((a1, a2) => {
                    for (let i = 0; i < 4; i++) {
                        if (a1.ares[i] > a2.ares[i])
                            return 1;
                        if (a1.ares[i] < a2.ares[i])
                            return -1;
                    }
                    return a2.id - a1.id;
                });
                // 按配置位外派
                for (const cfg of [...rule.submarines].sort((a, b) => b.index - a.index)) {
                    let sub;
                    if (cfg.index === 0) {
                        sub = submarines.filter((s) => s.status === 0).sort((s1, s2) => (s2.high || 0) - (s1.high || 0) || s1.index - s2.index)[0];
                    }
                    else {
                        sub = submarines.sort((s1, s2) => s1.index - s2.index)[cfg.index - 1];
                    }
                    if (!sub) {
                        slog(st, `${P}潜艇${cfg.index}未解锁或不足`);
                        continue;
                    }
                    if (sub.status !== 0)
                        continue;
                    if (cfg.areaid > unlockArea) {
                        slog(st, `${P}${cfg.areaid}号海域未解锁`);
                        continue;
                    }
                    const candidates = cfg.areaid === 0 ? sortAreas : QT_AREAS.filter((a) => a.id === cfg.areaid);
                    for (const area of candidates) {
                        const cost = area.areaOil - (sub.save || 0);
                        if (area.areaOil > usableOil) {
                            slog(st, `${P}燃油不足：${sub.name}外派${area.name}需${cost}升(-${sub.save || 0}省油)`);
                            continue;
                        }
                        if ((sub.high || 0) < area.minHigh) {
                            slog(st, `${P}${sub.name}深度${sub.high}不满足${area.name}最低深度${area.minHigh}`);
                            continue;
                        }
                        if (cfg.areaid === 0 && (sub.high || 0) < area.maxHigh) {
                            slog(st, `${P}${sub.name}深度${sub.high}不足${area.name}自动派出要求${area.maxHigh}`);
                            continue;
                        }
                        const itemsText = area.itemIds.map(qtItemName).join(' ');
                        const ret = await bizUtils.actpost(1, `${P}-外派${sub.name}→${area.name}`, '{!nc}exchange', { act: 2110009, cmd: 'go', index: sub.index, areaid: area.id });
                        if (ret && !ret.ecode) {
                            usableOil -= cost;
                            acts.go += 1;
                            slog(st, `${P}消耗燃油${cost}升，${sub.name}外派${area.name}！可获：${itemsText}`);
                        }
                        else {
                            slog(st, `${P}${sub.name}外派${area.name}失败[${(ret && ret.direction) || '未知错误'}]`, true);
                        }
                        break;
                    }
                }
            }
        }
        const parts = [];
        if (acts.order)
            parts.push(`订单x${acts.order}`);
        if (acts.shop)
            parts.push(`商店x${acts.shop}`);
        if (acts.up)
            parts.push(`升级/加点x${acts.up}`);
        if (acts.oil)
            parts.push(`燃油+${acts.oil}`);
        if (acts.back)
            parts.push(`返航领奖x${acts.back}`);
        if (acts.go)
            parts.push(`外派x${acts.go}`);
        st.summary = `Lv${level} 油${oil} 金币${coin}${parts.length ? ' | ' + parts.join(' ') : ''}`;
        if (parts.length)
            slog(st, `${P}本轮：${parts.join('，')}`);
    }
    let P = "潜艇";
    let QT_SHIPS = [
        {
            "id": 1,
            "name": "初心者号",
            "max_lv": 30,
            "maxHigh": 63
        },
        {
            "id": 2,
            "name": "探险家号",
            "max_lv": 35,
            "maxHigh": 73
        },
        {
            "id": 3,
            "name": "勇气号",
            "max_lv": 40,
            "maxHigh": 83
        },
        {
            "id": 4,
            "name": "阳光号",
            "max_lv": 45,
            "maxHigh": 93
        },
        {
            "id": 5,
            "name": "挑战者号",
            "max_lv": 50,
            "maxHigh": 103
        },
        {
            "id": 6,
            "name": "梦想号",
            "max_lv": 55,
            "maxHigh": 113
        },
        {
            "id": 7,
            "name": "寻宝者号",
            "max_lv": 60,
            "maxHigh": 123
        },
        {
            "id": 8,
            "name": "追光者号",
            "max_lv": 65,
            "maxHigh": 133
        },
        {
            "id": 9,
            "name": "海恋号",
            "max_lv": 70,
            "maxHigh": 143
        },
        {
            "id": 10,
            "name": "终结者号",
            "max_lv": 75,
            "maxHigh": 153
        },
        {
            "id": 11,
            "name": "外星人号",
            "max_lv": 80,
            "maxHigh": 163
        },
        {
            "id": 12,
            "name": "大鲨鱼号",
            "max_lv": 85,
            "maxHigh": 173
        },
        {
            "id": 13,
            "name": "魔法球号",
            "max_lv": 90,
            "maxHigh": 183
        },
        {
            "id": 14,
            "name": "三栖豪车",
            "max_lv": 95,
            "maxHigh": 193
        },
        {
            "id": 15,
            "name": "土豪金号",
            "max_lv": 100,
            "maxHigh": 203
        }
    ];
    let QT_AREAS = [
        {
            "id": 1,
            "name": "1号海域",
            "areaOil": 40,
            "minHigh": 5,
            "maxHigh": 9,
            "itemIds": [
                1501,
                1502,
                1503,
                1504,
                1561,
                1575
            ]
        },
        {
            "id": 2,
            "name": "2号海域",
            "areaOil": 45,
            "minHigh": 7,
            "maxHigh": 14,
            "itemIds": [
                1503,
                1504,
                1505,
                1506,
                1562,
                1575
            ]
        },
        {
            "id": 3,
            "name": "3号海域",
            "areaOil": 50,
            "minHigh": 11,
            "maxHigh": 20,
            "itemIds": [
                1505,
                1506,
                1507,
                1508,
                1563,
                1575
            ]
        },
        {
            "id": 4,
            "name": "4号海域",
            "areaOil": 55,
            "minHigh": 17,
            "maxHigh": 28,
            "itemIds": [
                1507,
                1508,
                1509,
                1510,
                1564,
                1576
            ]
        },
        {
            "id": 5,
            "name": "5号海域",
            "areaOil": 60,
            "minHigh": 24,
            "maxHigh": 38,
            "itemIds": [
                1509,
                1510,
                1511,
                1512,
                1565,
                1576
            ]
        },
        {
            "id": 6,
            "name": "6号海域",
            "areaOil": 65,
            "minHigh": 33,
            "maxHigh": 50,
            "itemIds": [
                1511,
                1512,
                1513,
                1514,
                1566,
                1576
            ]
        },
        {
            "id": 7,
            "name": "7号海域",
            "areaOil": 70,
            "minHigh": 44,
            "maxHigh": 64,
            "itemIds": [
                1513,
                1514,
                1515,
                1516,
                1567,
                1577
            ]
        },
        {
            "id": 8,
            "name": "8号海域",
            "areaOil": 75,
            "minHigh": 57,
            "maxHigh": 80,
            "itemIds": [
                1515,
                1516,
                1517,
                1518,
                1568,
                1577
            ]
        },
        {
            "id": 9,
            "name": "9号海域",
            "areaOil": 80,
            "minHigh": 72,
            "maxHigh": 98,
            "itemIds": [
                1517,
                1518,
                1519,
                1520,
                1569,
                1578
            ]
        },
        {
            "id": 10,
            "name": "10号海域",
            "areaOil": 85,
            "minHigh": 89,
            "maxHigh": 118,
            "itemIds": [
                1519,
                1520,
                1521,
                1522,
                1578
            ]
        }
    ];
    let QT_ITEM_NAMES = {
        "274": "红色营养液",
        "275": "黄色营养液",
        "276": "白色营养液",
        "1501": "大理石",
        "1502": "硼砂",
        "1503": "蓝铜矿",
        "1504": "黄铜矿",
        "1505": "赤铁矿",
        "1506": "自然硫",
        "1507": "自然铂",
        "1508": "玉髓",
        "1509": "绿帘石",
        "1510": "石英",
        "1511": "锆石",
        "1512": "黑曜石",
        "1513": "琥珀",
        "1514": "萤石",
        "1515": "硬玉",
        "1516": "绿松石",
        "1517": "金绿宝石",
        "1518": "红宝石",
        "1519": "天蓝石",
        "1520": "蓝宝石",
        "1521": "透辉石",
        "1522": "异极矿",
        "1551": "抵御碎片",
        "1552": "加速碎片",
        "1553": "探索碎片",
        "1554": "节能碎片",
        "1555": "掠夺碎片",
        "1561": "地图2碎片",
        "1562": "地图3碎片",
        "1563": "地图4碎片",
        "1564": "地图5碎片",
        "1565": "地图6碎片",
        "1566": "地图7碎片",
        "1567": "地图8碎片",
        "1568": "地图9碎片",
        "1569": "地图10碎片",
        "1571": "初级零件",
        "1572": "中级零件",
        "1573": "高级零件",
        "1574": "超级零件",
        "1575": "深海红晶石",
        "1576": "深海蓝晶石",
        "1577": "深海绿晶石",
        "1578": "深海黄晶石",
        "2173": "三色精华",
        "2174": "七彩精华",
        "2471": "改装晶块",
        "4271": "鹅掌菜",
        "4272": "粗枝软骨藻",
        "4273": "小石花菜",
        "4274": "石莼",
        "4275": "海蛇草",
        "4276": "叉枝藻",
        "4277": "拟厚膜藻",
        "4278": "海人草"
    };
    let QT_SHOP_LIST = [
        {
            "id": 1,
            "itemId": 1571,
            "name": "初级零件×1",
            "price": 10
        },
        {
            "id": 2,
            "itemId": 1571,
            "name": "初级零件×2",
            "price": 20
        },
        {
            "id": 3,
            "itemId": 1571,
            "name": "初级零件×5",
            "price": 50
        },
        {
            "id": 4,
            "itemId": 1572,
            "name": "中级零件×1",
            "price": 50
        },
        {
            "id": 5,
            "itemId": 1572,
            "name": "中级零件×2",
            "price": 100
        },
        {
            "id": 6,
            "itemId": 1572,
            "name": "中级零件×5",
            "price": 250
        },
        {
            "id": 7,
            "itemId": 1573,
            "name": "高级零件×1",
            "price": 100
        },
        {
            "id": 8,
            "itemId": 1573,
            "name": "高级零件×2",
            "price": 200
        },
        {
            "id": 9,
            "itemId": 1573,
            "name": "高级零件×5",
            "price": 500
        },
        {
            "id": 10,
            "itemId": 1574,
            "name": "超级零件×1",
            "price": 500
        },
        {
            "id": 11,
            "itemId": 1574,
            "name": "超级零件×2",
            "price": 1000
        },
        {
            "id": 12,
            "itemId": 1574,
            "name": "超级零件×5",
            "price": 2500
        },
        {
            "id": 13,
            "itemId": 1551,
            "name": "抵御碎片×1",
            "price": 50
        },
        {
            "id": 14,
            "itemId": 1552,
            "name": "加速碎片×1",
            "price": 50
        },
        {
            "id": 15,
            "itemId": 1553,
            "name": "探索碎片×1",
            "price": 50
        },
        {
            "id": 16,
            "itemId": 1554,
            "name": "节能碎片×1",
            "price": 50
        },
        {
            "id": 17,
            "itemId": 1555,
            "name": "掠夺碎片×1",
            "price": 50
        },
        {
            "id": 18,
            "itemId": 1551,
            "name": "抵御碎片×2",
            "price": 100
        },
        {
            "id": 19,
            "itemId": 1552,
            "name": "加速碎片×2",
            "price": 100
        },
        {
            "id": 20,
            "itemId": 1553,
            "name": "探索碎片×2",
            "price": 100
        },
        {
            "id": 21,
            "itemId": 1554,
            "name": "节能碎片×2",
            "price": 100
        },
        {
            "id": 22,
            "itemId": 1555,
            "name": "掠夺碎片×2",
            "price": 100
        },
        {
            "id": 23,
            "itemId": 1575,
            "name": "深海红晶石×1",
            "price": 100
        },
        {
            "id": 24,
            "itemId": 1576,
            "name": "深海蓝晶石×1",
            "price": 150
        },
        {
            "id": 25,
            "itemId": 1577,
            "name": "深海绿晶石×1",
            "price": 200
        },
        {
            "id": 26,
            "itemId": 1578,
            "name": "深海黄晶石×1",
            "price": 250
        },
        {
            "id": 27,
            "itemId": 276,
            "name": "白色营养液×1",
            "price": 20
        },
        {
            "id": 28,
            "itemId": 274,
            "name": "红色营养液×1",
            "price": 20
        },
        {
            "id": 29,
            "itemId": 275,
            "name": "黄色营养液×1",
            "price": 20
        },
        {
            "id": 30,
            "itemId": 276,
            "name": "白色营养液×2",
            "price": 40
        },
        {
            "id": 31,
            "itemId": 274,
            "name": "红色营养液×2",
            "price": 40
        },
        {
            "id": 32,
            "itemId": 275,
            "name": "黄色营养液×2",
            "price": 40
        },
        {
            "id": 33,
            "itemId": 276,
            "name": "白色营养液×5",
            "price": 100
        },
        {
            "id": 34,
            "itemId": 274,
            "name": "红色营养液×5",
            "price": 100
        },
        {
            "id": 35,
            "itemId": 275,
            "name": "黄色营养液×5",
            "price": 100
        },
        {
            "id": 36,
            "itemId": 4276,
            "name": "叉枝藻",
            "price": 1000
        },
        {
            "id": 37,
            "itemId": 4272,
            "name": "粗枝软骨藻",
            "price": 1000
        },
        {
            "id": 38,
            "itemId": 4271,
            "name": "鹅掌菜",
            "price": 1000
        },
        {
            "id": 39,
            "itemId": 4278,
            "name": "海人草",
            "price": 1000
        },
        {
            "id": 40,
            "itemId": 4275,
            "name": "海蛇草",
            "price": 1000
        },
        {
            "id": 41,
            "itemId": 4277,
            "name": "拟厚膜藻",
            "price": 1000
        },
        {
            "id": 42,
            "itemId": 4274,
            "name": "石莼",
            "price": 1000
        },
        {
            "id": 43,
            "itemId": 4273,
            "name": "小石花菜",
            "price": 1000
        },
        {
            "id": 44,
            "itemId": 1575,
            "name": "深海红晶石×2",
            "price": 200
        },
        {
            "id": 45,
            "itemId": 1576,
            "name": "深海蓝晶石×2",
            "price": 300
        },
        {
            "id": 46,
            "itemId": 1577,
            "name": "深海绿晶石×2",
            "price": 400
        },
        {
            "id": 47,
            "itemId": 1578,
            "name": "深海黄晶石×2",
            "price": 500
        },
        {
            "id": 48,
            "itemId": 1575,
            "name": "深海红晶石×5",
            "price": 500
        },
        {
            "id": 49,
            "itemId": 1576,
            "name": "深海蓝晶石×5",
            "price": 750
        },
        {
            "id": 50,
            "itemId": 1577,
            "name": "深海绿晶石×5",
            "price": 1000
        },
        {
            "id": 51,
            "itemId": 1578,
            "name": "深海黄晶石×5",
            "price": 1250
        },
        {
            "id": 52,
            "itemId": 2173,
            "name": "三色精华×1",
            "price": 100
        },
        {
            "id": 53,
            "itemId": 2173,
            "name": "三色精华×2",
            "price": 200
        },
        {
            "id": 54,
            "itemId": 2173,
            "name": "三色精华×5",
            "price": 500
        },
        {
            "id": 55,
            "itemId": 2174,
            "name": "七彩精华×1",
            "price": 200
        },
        {
            "id": 56,
            "itemId": 2174,
            "name": "七彩精华×2",
            "price": 400
        },
        {
            "id": 57,
            "itemId": 2174,
            "name": "七彩精华×5",
            "price": 1000
        },
        {
            "id": 58,
            "itemId": 2471,
            "name": "改装晶块",
            "price": 2000
        }
    ];
    let QT_PARTS = [
        {
            "itemId": 1574,
            "idx": 4,
            "name": "超级零件",
            "cost": 500
        },
        {
            "itemId": 1573,
            "idx": 3,
            "name": "高级零件",
            "cost": 100
        },
        {
            "itemId": 1572,
            "idx": 2,
            "name": "中级零件",
            "cost": 50
        },
        {
            "itemId": 1571,
            "idx": 1,
            "name": "初级零件",
            "cost": 10
        }
    ];
    let QT_TYPES = {
        "1": {
            "name": "坚固",
            "field": "jg"
        },
        "2": {
            "name": "武装",
            "field": "wz"
        },
        "3": {
            "name": "闪避",
            "field": "shb"
        },
        "4": {
            "name": "幸运",
            "field": "xy"
        },
        "5": {
            "name": "深度",
            "field": "high"
        }
    };
    let qtItemName = (id) => QT_ITEM_NAMES[id] || `道具${id}`;
    return { runQtAuto };
}
