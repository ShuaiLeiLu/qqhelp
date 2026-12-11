import { SALE_DESC, RANK_DESC, FLYBIRD_WORK_TIME, FLYBIRD_REST_TIME } from './tables.js';
export function perchingTree({ player, timestamp, delay, bizUtils, pluginStatus, slog, getJsonCfg }) {
    const P = "栖息大树";
    const MC = "{!mc}";
    const COST_FRIEND_HELP = 10;
    let birdDataMap = null;
    let treeConfigList = null;
    let vipConfigList = null;
    let configTried = false;
    async function ensureConfigs() {
        if (configTried)
            return;
        configTried = true;
        try {
            const birdCfg = await getJsonCfg('MCiniQZoneConfig', 'flybird');
            if (Array.isArray(birdCfg) && birdCfg.length) {
                birdDataMap = {};
                for (const b of birdCfg)
                    birdDataMap[b.id] = b;
            }
        }
        catch (e) { /* 降级 */ }
        try {
            const treeCfg = await getJsonCfg('MCiniQZoneConfig', 'flybirdtree');
            if (Array.isArray(treeCfg) && treeCfg.length)
                treeConfigList = treeCfg;
        }
        catch (e) { /* 降级 */ }
        try {
            const vipCfg = await getJsonCfg('MCiniQZoneConfig', 'gameVIPJson');
            if (Array.isArray(vipCfg) && vipCfg.length)
                vipConfigList = vipCfg;
        }
        catch (e) { /* 降级 */ }
    }
    function vipData(vip) {
        return (vipConfigList && vipConfigList[vip]) || null;
    }
    function getBirdStatus(bird, now, workTime) {
        let restTime = FLYBIRD_REST_TIME;
        const vd = vipData(Number(bird.mc_vip) || 0);
        if (bird.mc_vip > 0 && bird.mc_vips > 0 && vd && Number(vd.flybird_idle) > 0) {
            restTime -= Number(vd.flybird_idle);
        }
        if (bird.status == 1) {
            const left = Number(bird.work_t) + restTime - now;
            return { tip: left <= 0 ? 1 : 2, st: left > 0 ? left : 0 }; // 1空闲 2休息中
        }
        const left = Number(bird.work_t) + workTime - now;
        return { tip: left <= 0 ? 4 : 3, st: left > 0 ? left : 0 }; // 3工作中 4可收获
    }
    function st() { return pluginStatus.pasture.bird; }
    async function runPerchingTreeAuto() {
        const rule = player.rule;
        if (!rule.enable_bird)
            return;
        const s = st();
        if (s.running)
            return;
        const intervalSec = (Number(rule.bd_interval) || 20) * 60;
        if (s.lastTime && timestamp() - s.lastTime < intervalSec)
            return;
        s.running = true;
        try {
            await passBird(s);
            s.ok = true;
            s.direction = '';
        }
        catch (e) {
            s.ok = false;
            s.direction = (e && e.message) || String(e);
            slog(s, `${P}本轮执行异常[${s.direction}]`, true);
        }
        s.lastTime = timestamp();
        s.running = false;
    }
    async function passBird(s) {
        const rule = player.rule;
        const acted = [];
        const workTime = Number(rule.bd_work_time) || FLYBIRD_WORK_TIME;
        const now = timestamp();
        await ensureConfigs();
        // 1. 树信息（合并牧场金币，派遣扣金币前预判用）
        const mc = await actpost(0, `${P}-牧场信息`, `${MC}cgi_enter`, { wd: 3, newitem: 2 });
        if (!mc || !mc.user) {
            slog(s, `${P}牧场信息获取失败[${(mc && mc.direction) || '未知错误'}]`, true);
            return;
        }
        const tree = await actpost(0, `${P}-树信息`, `${MC}cgi_bird_index`, { act: 'index', ownerId: player.uid });
        if (!tree || tree.ecode != 0) {
            slog(s, `${P}树信息获取失败[${(tree && tree.direction) || '未知错误'}]`, true);
            return;
        }
        tree.money = mc.user.money;
        tree.mc_vip = mc.vip;
        tree.mc_vips = mc.vip_s;
        tree.feather = tree.feather ?? 0;
        tree.piece = tree.piece ?? 0;
        const birds = Array.isArray(tree.list) ? tree.list : [];
        // 合并飞鸟品种信息（名称/售价类型/单价/产出）
        for (const bird of birds) {
            const data = birdDataMap && birdDataMap[bird.id];
            bird.mc_vip = tree.mc_vip;
            bird.mc_vips = tree.mc_vips;
            if (data) {
                bird.name = data.name || data.oname || `#${bird.id}`;
                bird.oname = data.oname;
                bird.sale_type = data.sale_type;
                bird.sale_type_tip = SALE_DESC[data.sale_type] || '';
                bird.viplevel = data.viplevel || 0;
                const group = data[RANK_DESC[bird.rank]];
                const cell = group && group[Number(bird.lv) - 1];
                if (cell) {
                    bird.cost = cell.cost;
                    bird.output_tip = `${data.oname}x${cell.output}，精力点x${cell.power}`;
                    bird.cell = cell;
                }
            }
            else if (!bird.name) {
                bird.name = `#${bird.id}`;
            }
        }
        // 2. 收获可收飞鸟 + 统计空闲位（树上空位数 = tree_lv - 在岗鸟数）
        let harvested = 0;
        let busy = 0;
        for (const bird of birds) {
            const stt = getBirdStatus(bird, now, workTime);
            if (stt.tip === 4) {
                const ret = await actpost(0, `${P}-收获${bird.name}`, `${MC}cgi_bird_index`, { act: 'harvest', id: bird.id });
                if (ret && ret.ecode == 0) {
                    harvested += 1;
                    bird.status = 1;
                    bird.work_t = now;
                    const rewards = [];
                    if (ret.exp)
                        rewards.push(`经验x${ret.exp}`);
                    if (ret.feather)
                        rewards.push(`神羽x${ret.feather}`);
                    if (ret.output)
                        rewards.push(`${bird.oname || '果实'}x${ret.output}`);
                    if (ret.power)
                        rewards.push(`精力点x${ret.power}`);
                    slog(s, `${P}收获${bird.name}[${bird.sale_type_tip}]，获得[${rewards.join(' ')}]`);
                }
                else {
                    slog(s, `${P}收获${bird.name}失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`);
                    busy += 1;
                }
                await delay(1);
            }
            else if (stt.tip === 3) {
                busy += 1;
            }
        }
        if (harvested)
            acted.push(`收获x${harvested}`);
        // 3. 派遣空闲飞鸟（指定飞鸟 bd_dispatch_ids 优先；否则按类型 bd_dispatch；金币需够）
        const specifiedIds = (Array.isArray(rule.bd_dispatch_ids) ? rule.bd_dispatch_ids : []).map(Number);
        const dispatchTypes = (rule.bd_dispatch || []).map(Number);
        if (specifiedIds.length || dispatchTypes.length) {
            let freeSlots = Number(tree.tree_lv) - busy;
            for (const bird of birds) {
                if (freeSlots <= 0)
                    break;
                const stt = getBirdStatus(bird, now, workTime);
                if (stt.tip !== 1)
                    continue;
                const shouldDispatch = specifiedIds.length
                    ? specifiedIds.includes(Number(bird.id))
                    : dispatchTypes.includes(Number(bird.sale_type));
                if (!shouldDispatch)
                    continue;
                if (bird.viplevel > 0 && (Number(tree.mc_vip) < bird.viplevel || Number(tree.mc_vips) === 0))
                    continue; // VIP 鸟未达门槛
                if (bird.cost !== undefined && Number(tree.money) < Number(bird.cost))
                    continue; // 金币不足
                const ret = await actpost(0, `${P}-派遣${bird.name}`, `${MC}cgi_bird_index`, { act: 'work', id: bird.id });
                if (ret && ret.ecode == 0) {
                    freeSlots -= 1;
                    bird.status = 2;
                    bird.work_t = now;
                    if (bird.cost !== undefined)
                        tree.money -= Number(bird.cost);
                    slog(s, `${P}派遣${bird.name}[${bird.sale_type_tip}]成功(-金币x${bird.cost || '?'})`);
                    acted.push('派遣');
                }
                else {
                    slog(s, `${P}派遣${bird.name}失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`);
                    break; // 金币不足等连续失败直接结束派遣
                }
                await delay(1);
            }
        }
        // 4. 升级飞鸟（按品种表 lvup_feather/lvup_piece 校准资源后再升，单轮最多10次）
        if (rule.bd_uplv && birdDataMap) {
            const upMax = Number(rule.bd_uplv_max) || 410;
            let upgraded = 0;
            for (const bird of birds) {
                if (upgraded >= 10)
                    break;
                const rlv = Number(String(bird.rank) + String(bird.lv).padStart(2, '0'));
                if (rlv >= upMax)
                    continue;
                const data = birdDataMap[bird.id];
                const group = data && data[RANK_DESC[bird.rank]];
                const cell = group && group[Number(bird.lv) - 1];
                if (!cell)
                    continue;
                if (Number(tree.feather) < Number(cell.lvup_feather) || Number(tree.piece) < Number(cell.lvup_piece))
                    continue;
                const newRank = Number(bird.lv) == group.length ? Number(bird.rank) + 1 : Number(bird.rank);
                const newLv = Number(bird.lv) == group.length ? 1 : Number(bird.lv) + 1;
                const ret = await actpost(0, `${P}-升级${bird.name}[${RANK_DESC[bird.rank]}${bird.lv}→${RANK_DESC[newRank]}${newLv}]`, `${MC}cgi_bird_index`, { act: 'lvup', id: bird.id });
                if (ret && ret.ecode == 0) {
                    upgraded += 1;
                    tree.feather -= Number(cell.lvup_feather);
                    tree.piece -= Number(cell.lvup_piece);
                    bird.rank = newRank;
                    bird.lv = newLv;
                    const newGroup = data[RANK_DESC[newRank]];
                    const newCell = newGroup && newGroup[newLv - 1];
                    slog(s, `${P}升级${bird.name}成功[${RANK_DESC[bird.rank]}${bird.lv}]，产出${newCell ? newCell.output : '?'}`);
                }
                else {
                    slog(s, `${P}升级${bird.name}失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`);
                    break; // 资源不足即停
                }
                await delay(1);
            }
            if (upgraded)
                acted.push(`升鸟x${upgraded}`);
        }
        // 5. 升级大树（flybirdtree.lvlup_power 校准精力点；配置缺失时退回试探式，单轮最多5级）
        if (rule.bd_tree_uplv) {
            let up = 0;
            while (up < 5) {
                const td = treeConfigList && treeConfigList[Number(tree.tree_lv)];
                if (treeConfigList && (!td || Number(tree.tree_lv) >= treeConfigList.length))
                    break; // 已满级
                if (treeConfigList && td && Number(tree.power) < Number(td.lvlup_power))
                    break; // 精力不足
                const ret = await actpost(0, `${P}-升级大树`, `${MC}cgi_bird_index`, { act: 'treelv' });
                if (ret && ret.ecode == 0) {
                    up += 1;
                    if (td)
                        tree.power -= Number(td.lvlup_power);
                    tree.tree_lv += 1;
                }
                else {
                    break;
                }
                await delay(1);
            }
            if (up)
                acted.push(`升树x${up}`);
        }
        // 6. 请求好友飞鸟帮助（消耗金钻；上限按 gameVIPJson.help_flybird；bd_help_types 过滤品种）
        const maxHelpCount = (() => {
            let limit = 1;
            const vd = vipData(Number(tree.mc_vip) || 0);
            if (Number(tree.mc_vip) > 0 && Number(tree.mc_vips) > 0 && vd && Number(vd.help_flybird) > 0) {
                limit = Number(vd.help_flybird);
            }
            return limit;
        })();
        const helpTypes = (Array.isArray(rule.bd_help_types) ? rule.bd_help_types : []).map(Number);
        if (rule.bd_help && Number(tree.flimit) < maxHelpCount && Number(tree.fuin) === 0) {
            const friends = await actpost(0, `${P}-好友列表`, `${MC}cgi_farm_getFriendList`, { act: 'mc', mod: 'friend', user: true });
            if (Array.isArray(friends) && friends.length) {
                const uins = friends.map((f) => f.uin).join(',');
                const uids = friends.map((f) => f.uId).join(',');
                const remote = await actpost(0, `${P}-好友飞鸟查询`, `${MC}cgi_farm_getstatus_filter`, { op: 5, friend_uins: uins, friend_uids: uids });
                if (remote && remote.ecode == 0 && remote.BirdList) {
                    let list = Object.keys(remote.BirdList).map((uin) => ({ uin, ...remote.BirdList[uin] }));
                    if (helpTypes.length) {
                        list = list.filter((b) => {
                            const data = birdDataMap && birdDataMap[b.id];
                            return data && helpTypes.includes(Number(data.sale_type));
                        });
                    }
                    list.sort((a, b) => (a.rank === b.rank ? b.lv - a.lv : b.rank - a.rank));
                    if (list.length) {
                        const best = list[0];
                        const bestData = birdDataMap && birdDataMap[best.id];
                        const ret = await actpost(0, `${P}-请求飞鸟帮助`, `${MC}cgi_bird_index`, { act: 'fput', fuin: best.uin });
                        if (ret && ret.ecode == 0) {
                            slog(s, `${P}请求飞鸟帮助成功[${bestData ? `${bestData.name}(${RANK_DESC[best.rank]}${best.lv})` : '#id' + best.id}，-金钻x${COST_FRIEND_HELP}]`);
                            acted.push('好友飞鸟');
                        }
                        else {
                            slog(s, `${P}请求飞鸟帮助失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`);
                        }
                        await delay(1);
                    }
                }
            }
        }
        else if (tree.fuin != 0) {
            // 好友飞鸟工作中：到点收获
            const left = Number(tree.ftime) + workTime - now;
            if (left <= 0) {
                const ret = await actpost(0, `${P}-收好友飞鸟`, `${MC}cgi_bird_index`, { act: 'fget' });
                if (ret && ret.ecode == 0) {
                    const rewards = [];
                    if (ret.power)
                        rewards.push(`精力点x${ret.power}`);
                    if (ret.name && ret.num)
                        rewards.push(`${ret.name}x${ret.num}`);
                    for (const item of (Array.isArray(ret.pkg) ? ret.pkg : []))
                        rewards.push(`${item.name}x${item.num}`);
                    slog(s, `${P}收获好友飞鸟，获得[${rewards.join(' ') || '空'}]`);
                    acted.push('收好友鸟');
                }
                await delay(1);
            }
        }
        // 7. 售出仓库果实
        if (rule.bd_sale_fruit) {
            const rep = await actpost(0, `${P}-仓库`, `${MC}cgi_bird_index`, { act: 'rep' });
            if (rep && rep.ecode == 0 && Array.isArray(rep.rep)) {
                for (const item of rep.rep) {
                    if (!(Number(item.num) > 0))
                        continue;
                    const data = birdDataMap && birdDataMap[item.id];
                    const name = data ? (data.oname || data.name) : `果实#${item.id}`;
                    const ret = await actpost(0, `${P}-售${name}x${item.num}`, `${MC}cgi_bird_index`, { act: 'sale', id: item.id, num: item.num });
                    if (ret && ret.ecode == 0) {
                        const reward = data
                            ? `${SALE_DESC[data.sale_type] || '?'}${data.sale_type == 4 ? '点' : ''}x${(Number(data.sale_price) || 0) * Number(item.num)}`
                            : '成功';
                        slog(s, `${P}售出${name}x${item.num}，获得[${reward}]`);
                        acted.push('售果实');
                    }
                    else {
                        slog(s, `${P}售出${name}失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`);
                    }
                    await delay(1);
                }
            }
        }
        s.summary = acted.length ? `本轮：${[...new Set(acted)].join('，')}` : `本轮无动作（树lv${tree.tree_lv}，鸟${birds.length}只）`;
    }
    function actpost(sec, action, posturl, postdata) {
        return bizUtils.actpost(sec, action, posturl, postdata);
    }
    async function getOwnedBirds() {
        await ensureConfigs();
        const tree = await actpost(0, `${P}-飞鸟列表`, `${MC}cgi_bird_index`, { act: 'index', ownerId: player.uid });
        if (!tree || tree.ecode != 0 || !Array.isArray(tree.list))
            return [];
        return tree.list.map((bird) => {
            const data = birdDataMap && birdDataMap[bird.id];
            return {
                id: bird.id,
                name: (data && (data.name || data.oname)) || `#${bird.id}`,
                rank: bird.rank,
                lv: bird.lv,
                sale_type: data ? data.sale_type : undefined,
                sale_type_tip: data ? (SALE_DESC[data.sale_type] || '') : '',
            };
        });
    }
    async function birdOverview() {
        const workTime = Number(player.rule.bd_work_time) || FLYBIRD_WORK_TIME;
        await ensureConfigs();
        const mc = await actpost(0, `${P}-概览牧场信息`, `${MC}cgi_enter`, { wd: 3, newitem: 2 });
        if (!mc || !mc.user)
            throw new Error('牧场信息获取失败');
        const tree = await actpost(0, `${P}-概览树信息`, `${MC}cgi_bird_index`, { act: 'index', ownerId: player.uid });
        if (!tree || tree.ecode != 0)
            throw new Error((tree && tree.direction) || '树信息获取失败');
        tree.mc_vip = mc.vip;
        tree.mc_vips = mc.vip_s;
        const birds = Array.isArray(tree.list) ? tree.list : [];
        const tableData = birds.map((bird) => {
            const data = birdDataMap && birdDataMap[bird.id];
            bird.mc_vip = tree.mc_vip;
            bird.mc_vips = tree.mc_vips;
            const stt = getBirdStatus(bird, timestamp(), workTime);
            const tipText = { 1: '空闲', 2: '休息中', 3: '工作中', 4: '可收获' }[stt.tip] || '未知';
            const group = data && data[RANK_DESC[bird.rank]];
            const cell = group && group[Number(bird.lv) - 1];
            return {
                name: (data && (data.name || data.oname)) || `#${bird.id}`,
                rank: `${RANK_DESC[bird.rank] || bird.rank}${bird.lv}`,
                lv: cell ? `${cell.output}` : '',
                tip: tipText,
                time: stt.st,
            };
        });
        const td = treeConfigList && treeConfigList[Number(tree.tree_lv)];
        return {
            tree: {
                lv: tree.tree_lv,
                power: td ? `${tree.power}/${td.lvlup_power}` : `${tree.power}`,
                birdCount: birds.length,
            },
            tableData,
        };
    }
    return { runPerchingTreeAuto, birdOverview, getOwnedBirds };
}
