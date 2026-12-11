export function elfShow({ player, timestamp, delay, cache, utils, bizUtils, pluginStatus, slog, idList }) {
    const P = "表演场";
    const MC = "{!mc}";
    const PERFORME_MAX = 3;
    const PK_FREE_MAX = 2;
    function st() { return pluginStatus.pasture.show; }
    async function runElfShowAuto() {
        const rule = player.rule;
        if (!rule.enable_show)
            return;
        const s = st();
        if (s.running)
            return;
        const intervalSec = (Number(rule.pf_interval) || 15) * 60;
        if (s.lastTime && timestamp() - s.lastTime < intervalSec)
            return;
        s.running = true;
        try {
            await passShow(s);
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
    function stageIdle(stage) {
        return stage && Object.keys(stage).length <= 2 && stage.stage_isUnlock;
    }
    async function passShow(s) {
        const rule = player.rule;
        const acted = [];
        // 1. 仓库：扩容 / 神秘礼盒 / 出售道具
        if (Number(rule.pf_warehouse_uplv) > 0) {
            await upgradeWarehouse(s, Number(rule.pf_warehouse_uplv), acted);
        }
        // 2. 表演进度 + 表演场信息
        const progress = await actpost(0, `${P}-表演进度`, `${MC}cgi_pasture_multiperforme`, { act: 'performanceSchedule', uIdx: player.uid });
        const pcode = progress && progress.ecode;
        if (pcode !== 0 && pcode !== -101) {
            slog(s, `${P}表演进度获取失败[${(progress && progress.direction) || pcode}]`, true);
            return;
        }
        const venue = await actpost(0, `${P}-表演场信息`, `${MC}cgi_pasture_performe`, { uIdx: player.uid, fuin: player.uin });
        if (!venue || venue.ecode != 0) {
            slog(s, `${P}表演场信息获取失败[${(venue && venue.direction) || '未知错误'}]`, true);
            return;
        }
        const garden = await actpost(0, `${P}-精灵花园`, `${MC}cgi_pasture_sprite_garden`, { act: 'rep', id: 2 });
        const gardenList = (garden && garden.ecode == 0 && Array.isArray(garden.repSpriteData)) ? garden.repSpriteData : [];
        // 留家/外派/踢台配置
        const homeIds = idList(rule.pf_sprite_home);
        const awayIds = idList(rule.pf_sprite_away);
        const kickId = Number(rule.pf_kick_id) || 0;
        const keepLast = !!rule.pf_keep_last && homeIds.length > 0;
        const staged = Array.isArray(venue.spriteData) ? venue.spriteData : [];
        // 3. 收取演完的（留家保留收获模式：留家精灵演满3次不收，保证连续派遣）
        let collected = 0;
        for (const sp of (pcode === 0 ? progress.spriteData : [])) {
            const left = sp.performeTime + sp.performeTotalTime - timestamp();
            if (left > 0)
                continue;
            if (keepLast && sp.assault !== 1 && sp.stageUin === player.uin && sp.performeNum >= PERFORME_MAX && homeIds.includes(Number(sp.opt_id))) {
                continue; // 保留最后一次收获
            }
            const ret = await actpost(0, `${P}-收取成果#${sp.opt_id}`, `${MC}cgi_pasture_performe`, {
                act: 'performingFinishForTools', stageId: 1, Id: 2, spId: sp.opt_id, uIdx: player.uid, fuin: player.uin,
            });
            if (ret && ret.ecode == 0) {
                collected += 1;
                slog(s, `${P}收取#${sp.opt_id}成果${ret.itemTip ? '[' + ret.itemTip + ']' : ''}`);
            }
            else {
                slog(s, `${P}收取#${sp.opt_id}失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`);
            }
            await delay(1);
        }
        if (collected)
            acted.push(`收取x${collected}`);
        // 4. 下阵演满3次的精灵 + 踢台精灵（保留收获的留家精灵除外）
        let venueCur = venue;
        let takenDown = 0;
        for (const sp of staged) {
            const isKeptHome = keepLast && sp.assault !== 1 && homeIds.includes(Number(sp.opt_id)) && sp.SpritePerformingData
                && sp.SpritePerformingData[0] && sp.SpritePerformingData[0].performeNum >= PERFORME_MAX;
            const finished = sp.SpritePerformingData && sp.SpritePerformingData[0] && sp.SpritePerformingData[0].performeNum >= PERFORME_MAX;
            const isKick = kickId > 0 && Number(sp.opt_id) === kickId;
            if (isKeptHome)
                continue;
            if ((finished && sp.assault !== 1) || isKick) {
                const ret = await actpost(0, `${P}-下阵精灵[${sp.opt_id}]${isKick ? '(踢台)' : '(演满)'}`, `${MC}cgi_pasture_sprite`, { act: 'play', pack: 4, id: 3, spId: sp.opt_id });
                if (ret && ret.ecode == 0)
                    takenDown += 1;
                await delay(1);
            }
        }
        if (takenDown) {
            acted.push(`下阵x${takenDown}`);
            venueCur = await actpost(0, `${P}-表演场信息`, `${MC}cgi_pasture_performe`, { uIdx: player.uid, fuin: player.uin });
            if (!venueCur || venueCur.ecode != 0)
                venueCur = venue;
        }
        // 5. 补位上阵
        const freeTili = Number(venueCur.free_tili) || 0;
        const extraTili = Number(venueCur.vt2279) || 0;
        const availableEnergy = rule.pf_tili_free_only ? freeTili : freeTili + extraTili;
        const capacity = Number(venueCur.cellNum) || 0;
        const onStageIds = new Set(venueCur.spriteDataId || []);
        // 原包将本轮成功记录同时计入在场名单和 deployed。
        const canDeploy = count => onStageIds.size + count < capacity;
        let deployed = 0;
        if (availableEnergy > 0 && canDeploy(0) && gardenList.length) {
            if (homeIds.length || awayIds.length) {
                // 留家列表 → 舞台0；外派列表 → 好友家空闲舞台
                deployed += await deployFromLists(s, gardenList, homeIds, awayIds, onStageIds, canDeploy);
            }
            else {
                // 默认：按战力降序补位到本家舞台
                const candidates = gardenList
                    .filter((g) => !onStageIds.has(g.opt_id) && !(g.SpritePerformingData && g.SpritePerformingData[0] && g.SpritePerformingData[0].performeNum >= PERFORME_MAX))
                    .sort((a, b) => (b.performace || 0) - (a.performace || 0));
                for (const sp of candidates) {
                    if (!canDeploy(deployed))
                        break;
                    if (await stageUpAndPerform(s, sp, 0, null, '留家')) {
                        deployed += 1;
                        onStageIds.add(sp.opt_id);
                    }
                    await delay(1);
                }
            }
            if (deployed)
                acted.push(`上阵x${deployed}`);
        }
        // 6. PK（选免费次数内、战力差>100、舞台等级最低的目标）
        const performing = pcode === 0 && Array.isArray(progress.spriteData)
            ? progress.spriteData.filter((sp) => sp.performeTime + sp.performeTotalTime > timestamp()) : [];
        if (rule.pf_pk && performing.length) {
            const pkCount = Number(cache.get('show-pk-count') || 0);
            const pkMax = Number(rule.pf_pk_max) || PK_FREE_MAX;
            const used = Number(venue.freepkNum) || 0;
            if (pkCount < pkMax && used < PK_FREE_MAX) {
                const pkDone = await doPk(s, venue, gardenList, performing);
                if (pkDone) {
                    cache.set('show-pk-count', String(pkCount + 1), 'tomorrow');
                    acted.push('PK');
                }
            }
        }
        // 7. 仓库：神秘礼盒 / 出售道具
        const wareHouse = await actpost(0, `${P}-仓库信息`, `${MC}cgi_pasture_performe`, { act: 'wareHouse', Id: 1 });
        const moneyList = wareHouse && wareHouse.ecode == 0 && wareHouse.wareHouseData
            ? (wareHouse.wareHouseData[0] || {}).moneyList || [] : [];
        if (rule.pf_secret_box) {
            // 原包用同一条 2280 库存计算礼盒和券，两种模式均提交 id=2。
            const box = moneyList.find(item => item.tcId === 2280);
            const stock = Number(box?.tcValue);
            const batch = rule.pf_secret_six ? 6 : 1;
            let opened = 0;
            while (Number.isFinite(stock) && stock - opened >= batch) {
                await actpost(0, `${P}-开神秘礼盒x${batch}`, '{!nc}exchange', { act: 2181002, id: 2 });
                opened += batch;
                await delay(2);
            }
            if (opened) {
                slog(s, `${P}开启神秘礼盒x${opened}`);
                acted.push(`礼盒x${opened}`);
            }
        }
        const sellIds = Array.isArray(rule.pf_sell) ? rule.pf_sell.map(Number) : idList(rule.pf_sell);
        if (sellIds.length) {
            const keep = Number(rule.pf_sell_keep) || 0;
            for (const item of moneyList) {
                if (!sellIds.includes(Number(item.tcId)))
                    continue;
                const extra = Number(item.tcValue) - keep;
                if (extra <= 0)
                    continue;
                const ret = await actpost(0, `${P}-出售道具${item.tcId}x${extra}`, `${MC}cgi_pasture_performe`, { act: 'wareHouse', Id: 3, tooId: item.tcId, num: extra });
                if (ret && ret.ecode == 0) {
                    slog(s, `${P}出售道具${item.tcId}x${extra}，+荣誉${ret.hornor || 0}`);
                    acted.push('出售');
                }
                else {
                    slog(s, `${P}出售${item.tcId}失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`);
                }
                await delay(1);
            }
        }
        s.summary = acted.length ? `本轮：${[...new Set(acted)].join('，')}` : `本轮无动作（上阵${onStageIds.size}/${capacity}，在演${performing.length}）`;
    }
    async function upgradeWarehouse(s, targetLv, acted) {
        let wh = await actpost(0, `${P}-仓库信息`, `${MC}cgi_pasture_performe`, { act: 'wareHouse', Id: 1 });
        if (!wh || wh.ecode != 0 || !wh.wareHouseData)
            return;
        let lv = Number(wh.lv) || 0;
        let guard = 0;
        while (targetLv > lv && guard < 15) {
            guard++;
            const lvInfo = await utils.getXmlConfigElement('config_mc_stage_info', 'data', 'performe_warehouselist', { id: `${lv + 1}` });
            if (!lvInfo) {
                slog(s, `${P}仓库数据获取失败，停止扩容`, true);
                break;
            }
            const costIds = String(lvInfo.attributes.costId || '').split('|').map(Number);
            const costNums = String(lvInfo.attributes.costNum || '').split('|').map(Number);
            const moneyList = ((wh.wareHouseData[0] || {}).moneyList) || [];
            const resMap = new Map(moneyList.map((i) => [i.tcId, Number(i.tcValue) || 0]));
            const enough = costIds.every((tcId, idx) => (resMap.get(tcId) || 0) >= (costNums[idx] || 0));
            if (!enough) {
                slog(s, `${P}仓库扩容资源不足（lv${lv + 1}需${lvInfo.attributes.costId}x${lvInfo.attributes.costNum}）`);
                break;
            }
            const ret = await actpost(0, `${P}-仓库扩容lv${lv + 1}`, `${MC}cgi_pasture_performe`, { act: 'wareHouse', Id: 2 });
            if (ret && ret.ecode === 0) {
                lv += 1;
                slog(s, `${P}仓库升级成功，容量提升至[${ret.max || '?'}]`);
                acted.push('仓库扩容');
                wh = ret;
                await delay(2);
            }
            else {
                slog(s, `${P}仓库升级失败[${(ret && (ret.direction || ret.errorContent)) || '未知错误'}]`);
                break;
            }
        }
    }
    async function deployFromLists(s, gardenList, homeIds, awayIds, onStageIds, canDeploy) {
        let deployed = 0;
        const usable = (id) => {
            const sp = gardenList.find((g) => Number(g.opt_id) === Number(id));
            if (!sp)
                return null;
            if (onStageIds.has(sp.opt_id))
                return null;
            const perf = sp.SpritePerformingData && sp.SpritePerformingData[0];
            if (perf && (perf.performeNum >= PERFORME_MAX || perf.isPerforming == 1))
                return null;
            return sp;
        };
        // 留家：本家舞台0
        for (const id of homeIds) {
            if (!canDeploy(deployed))
                break;
            const sp = usable(id);
            if (!sp)
                continue;
            if (await stageUpAndPerform(s, sp, 0, null, '留家')) {
                deployed += 1;
                onStageIds.add(sp.opt_id);
            }
            await delay(1);
        }
        // 外派：好友家空闲舞台（别人家列表按等级升序踩点，最多查8家）
        for (const id of awayIds) {
            if (!canDeploy(deployed))
                break;
            const sp = usable(id);
            if (!sp)
                continue;
            const done = await deployAway(s, sp);
            if (done) {
                deployed += 1;
                onStageIds.add(sp.opt_id);
            }
            await delay(1);
        }
        return deployed;
    }
    async function deployAway(s, sprite) {
        const others = await actpost(0, `${P}-别人家列表`, `${MC}cgi_pasture_multiperforme`, { act: 'visitOther', condition: 0 });
        if (!others || others.ecode != 0 || !Array.isArray(others.userList))
            return false;
        const sorted = [...others.userList].sort((a, b) => (a.lv || 0) - (b.lv || 0)).slice(0, 8);
        for (const user of sorted) {
            const home = await actpost(0, `${P}-踩点${user.nickName || user.uin}`, `${MC}cgi_pasture_performe`, { fuin: user.uin });
            if (!home || home.ecode != 0 || !Array.isArray(home.stageData))
                continue;
            await delay(1);
            for (let idx = 0; idx < home.stageData.length; idx++) {
                if (!stageIdle(home.stageData[idx]))
                    continue;
                const ret = await actpost(0, `${P}-外派精灵[${sprite.opt_id}]到${user.nickName || user.uin}家`, `${MC}cgi_pasture_performe`, {
                    act: 'spriteHook', spId: sprite.opt_id, uIdx: player.uid, realId: sprite.spriteId, Id: idx, fuin: user.uin,
                });
                if (ret && ret.ecode == 0) {
                    slog(s, `${P}外派精灵[${sprite.opt_id}]在${user.nickName || user.uin}家开演`);
                    return true;
                }
                const dir = (ret && (ret.direction || ret.errorContent)) || '未知错误';
                slog(s, `${P}外派失败[${dir}]`);
                if (/参数错误/.test(dir))
                    continue;
                return false;
            }
        }
        return false;
    }
    async function stageUpAndPerform(s, sp, stageId, fuin, label) {
        const up = await actpost(0, `${P}-上阵精灵[${sp.opt_id}]`, `${MC}cgi_pasture_sprite`, { act: 'play', pack: 3, id: 3, spId: sp.opt_id });
        if (!up || up.ecode != 0) {
            slog(s, `${P}上阵[${sp.opt_id}]失败[${(up && (up.direction || up.errorContent)) || '未知错误'}]`);
            return false;
        }
        const go = await actpost(0, `${P}-${label}精灵[${sp.opt_id}]开演`, `${MC}cgi_pasture_performe`, {
            act: 'spriteHook', realId: sp.spriteId, Id: stageId, spId: sp.opt_id,
        });
        if (go && go.ecode == 0) {
            slog(s, `${P}${label}精灵[${sp.opt_id}]开演(战力${sp.performace || '?'})`);
            return true;
        }
        slog(s, `${P}精灵[${sp.opt_id}]开演失败[${(go && (go.direction || go.errorContent)) || '未知错误'}]，下阵`);
        await actpost(0, `${P}-下阵精灵[${sp.opt_id}]`, `${MC}cgi_pasture_sprite`, { act: 'play', pack: 4, id: 3, spId: sp.opt_id });
        return false;
    }
    async function doPk(s, venue, gardenList, performing) {
        const others = await actpost(0, `${P}-别人家列表`, `${MC}cgi_pasture_multiperforme`, { act: 'visitOther', condition: 0 });
        if (!others || others.ecode != 0 || !Array.isArray(others.userList))
            return false;
        const sorted = [...others.userList].sort((a, b) => (a.lv || 0) - (b.lv || 0)).slice(0, 10);
        for (const user of sorted) {
            const home = await actpost(0, `${P}-踩点${user.nickName || user.uin}`, `${MC}cgi_pasture_performe`, { fuin: user.uin });
            if (!home || home.ecode != 0 || !Array.isArray(home.stageData))
                continue;
            await delay(1);
            for (let idx = 0; idx < home.stageData.length; idx++) {
                const stage = home.stageData[idx];
                if (!stageIdle(stage) || stage.performace === undefined)
                    continue;
                // 选我方最强且未在演的精灵
                const mine = [...gardenList]
                    .filter((g) => g.opt_id && !performing.some((p) => p.opt_id === g.opt_id))
                    .sort((a, b) => (b.performace || 0) - (a.performace || 0))[0];
                if (!mine)
                    return false;
                if ((mine.performace || 0) - (Number(stage.performace) || 0) <= 100)
                    continue; // 赢面不足不PK
                const ret = await actpost(0, `${P}-PK${user.nickName || user.uin}`, `${MC}cgi_pasture_performe`, {
                    act: 'pk', pkUin: stage.stage_uin, spId: mine.opt_id, uIdx: player.uid, tool: 0,
                    realId: mine.spriteId, stageId: idx, fuin: user.uin, pkspId: stage.stage_optId,
                });
                if (ret && ret.ecode == 0) {
                    slog(s, `${P}PK${user.nickName || user.uin}${ret.pkResult === 0 ? '失败' : '胜利'}(我方${mine.performace} vs 对方${stage.performace})`);
                    return true;
                }
                const dir = (ret && (ret.direction || ret.errorContent)) || '未知错误';
                slog(s, `${P}PK失败[${dir}]`);
                if (/参数错误/.test(dir))
                    continue;
                return false;
            }
        }
        return false;
    }
    function actpost(sec, action, posturl, postdata) {
        return bizUtils.actpost(sec, action, posturl, postdata);
    }
    async function showOverview() {
        const venue = await actpost(0, `${P}-概览信息`, `${MC}cgi_pasture_performe`, { uIdx: player.uid, fuin: player.uin });
        if (!venue || venue.ecode != 0)
            throw new Error((venue && venue.direction) || '表演场信息获取失败');
        const progress = await actpost(0, `${P}-概览进度`, `${MC}cgi_pasture_multiperforme`, { act: 'performanceSchedule', uIdx: player.uid });
        const spriteData = (progress && progress.ecode === 0 && Array.isArray(progress.spriteData)) ? progress.spriteData : [];
        const info = {
            freeTili: venue.free_tili,
            vt2279: venue.vt2279,
            spriteCount: (venue.spriteDataId || []).length,
            cellNum: venue.cellNum,
            freepkNum: venue.freepkNum,
        };
        const tableData = spriteData.map((sp) => {
            const left = Math.max(0, sp.performeTime + sp.performeTotalTime - timestamp());
            return {
                opt_id: sp.opt_id,
                status: sp.assault === 1 ? 'PK中' : (sp.stageUin !== player.uin ? '外派中' : (left <= 0 ? '可收获' : '表演中')),
                performeNum: sp.performeNum,
                time: left,
            };
        });
        return { info, tableData };
    }
    return { runElfShowAuto, showOverview };
}
