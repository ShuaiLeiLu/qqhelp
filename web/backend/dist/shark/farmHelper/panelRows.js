// Panel projections from the 0.7.5 function records; all input snapshots belong to the current account.
export async function formatPanel(view, { state, cache, now, qq, rule, cropData, newland, garden, shop, rank, vipPlantTools, deity }) {
    const player = { uin: qq, rule }, timestamp = now, ensureCropData = () => { };
    const time = { getTime: now, getString: t => new Date((t + 28800) * 1000).toISOString().slice(0, 19).replace('T', ' ') };
    const model = { ...garden, newland, shopDatas: shop?.pkg ?? [], star: shop?.s ?? 0, harvestRank: rank,
        sumHarvest: garden?.sum_harvest, getWareHouseVcoinCount() {
            let vcoin = 0;
            const replist = this.replist
                .filter((a) => !a.show && a.ml < player.rule.garden_sale_max_ml)
                .sort((a, b) => b.ml - a.ml);
            for (let i = player.rule.garden_save_amount; i < replist.length; i++) {
                vcoin += replist[i].price;
            }
            return vcoin;
        },
        getLandVcoinCount() {
            let vcoin = 0;
            for (const newland of this.newland) {
                if (newland.cropId)
                    continue;
                const land = this.land.find((land) => land.index === newland.lanid);
                if (!land || !land.id)
                    continue;
                if (player.rule.garden_old_lands.includes(newland.lanid))
                    continue;
                if (land.rs) {
                    vcoin += (land.ml - 8) * 60;
                }
                else {
                    vcoin += (land.ml - 10) * 60;
                }
            }
            return vcoin;
        },
        getEffectiveVcoinCount() {
            return this.vcoin + this.getWareHouseVcoinCount() + this.getLandVcoinCount();
        } };
    const IMMORTAL_TYPES = { 92001: { name: '小仙女', rateType: '经验' }, 92002: { name: '土地公', rateType: '产量' },
        92003: { name: '财神爷', rateType: '售价' }, 92004: { name: '仙皇', rateType: '经验售价产量' } };
    if (view === 'farm')
        return getShowData();
    if (view === 'vip')
        return getVipShowData();
    if (view === 'xiaoxian')
        return getXiaoxianShowData();
    return gardenRows();
    async function getShowData() {
        if (!state.ncinfo || !('farmlandStatus' in state.ncinfo)) {
            return null;
        }
        await ensureCropData(state.ncinfo.farmlandStatus.map(land => land.a));
        const land_type_desc = { 0: '普', 1: '红', 2: '黑', 4: '金', 8: '紫晶', 16: '蓝晶', 32: '黑晶' };
        const tableData = [];
        // Read farm cache for fertilization status
        let farmCache = {};
        const cacheData = cache.get("farm_cache");
        if (cacheData != void (0)) {
            try {
                farmCache = JSON.parse(cacheData);
            }
            catch (e) { }
        }
        const fertStatus = farmCache.fertilize_status || {};
        const preFertStatus = farmCache.preharvest_fertilize_status || {};
        for (const land of state.ncinfo.farmlandStatus) {
            const landIndex = land.landid + 1;
            const it = { id: landIndex, level: land_type_desc[land.bitmap2] || '', crop: '', season: '', status: '', fertilize: '' };
            if (land.a > 0) {
                const crop = cropData[land.a];
                const cropName = crop?.name || '未知作物';
                const nextTexts = (crop?.nextText || '').split(',');
                it.crop = cropName + '(' + land.a + ')';
                const rt = remainTime(land);
                const step = idState(land);
                let next_tip = '';
                if (('text' in rt) && rt.text != '') {
                    next_tip = '(' + fmtsec(rt['remain']) + rt['text'] + ')';
                }
                it.status = '[' + (step < 7 ? step + 1 : step) + ']' + (step == 7 ? '枯萎' : (nextTexts[step] || '')) + next_tip;
                it.season = step == 7 ? '' : (land.j + 1) + '/' + (crop?.harvestNum || '?');
                // Fertilization status
                if (fertStatus[landIndex] || preFertStatus[landIndex]) {
                    it.fertilize = '已施肥';
                }
            }
            tableData.push(it);
        }
        return tableData;
    }
    function remainTime(land) {
        if (land.a == 0)
            return { remain: 0, text: '', progress: 1 };
        const crop = cropData[land.a];
        if (!crop)
            return {};
        const cropGrow = crop.cropGrow || '';
        const nextText = crop.nextText || '';
        if (!cropGrow || !nextText)
            return {};
        const stages = cropGrow.split(',').map(Number);
        const texts = nextText.split(',');
        const totalTime = Number(stages[stages.length - 2]);
        const elapsed = time.getTime() - land.q;
        let progress = elapsed / totalTime;
        if (progress > 1)
            progress = 1;
        for (let i = 0; i < stages.length; i++) {
            let stageTime = stages[i];
            const isRed = crop.isRed || 0;
            if (land.bitmap2 == 2 && isRed < 2 || land.bitmap2 == 4 && isRed < 3 ||
                land.bitmap2 == 8 && isRed < 4 || land.bitmap2 == 16 && isRed < 5 ||
                land.bitmap2 == 32 && isRed < 6) {
                let factor = 0.8;
                if (land.bitmap2 == 8)
                    factor = 0.75;
                else if (land.bitmap2 == 16 || land.bitmap2 == 32)
                    factor = 0.72;
                stageTime = Math.floor(stageTime * factor);
                if (i >= stages.length - 2) {
                    const mod = stageTime % 600;
                    if (stageTime > mod)
                        stageTime -= mod;
                }
            }
            if (elapsed < stageTime) {
                let remain = stageTime - elapsed;
                if (i == stages.length - 1)
                    remain = 0;
                return { remain, text: texts[i + 1] || '', progress };
            }
        }
        return { remain: 0, text: '', progress: 1 };
    }
    function idState(land) {
        if (land.a == 0)
            return 0;
        if (land.b == 7)
            return 7;
        const crop = cropData[land.a];
        if (!crop)
            return 0;
        const cropGrow = crop.cropGrow || '';
        if (!cropGrow)
            return 0;
        const stages = cropGrow.split(',').map(Number);
        const elapsed = time.getTime() - land.q;
        for (let i = stages.length - 1; i >= 0; i--) {
            let stageTime = stages[i];
            const isRed = crop.isRed || 0;
            if (land.bitmap2 == 2 && isRed < 2 || land.bitmap2 == 4 && isRed < 3 ||
                land.bitmap2 == 8 && isRed < 4 || land.bitmap2 == 16 && isRed < 5 ||
                land.bitmap2 == 32 && isRed < 6) {
                let factor = 0.8;
                if (land.bitmap2 == 8)
                    factor = 0.75;
                else if (land.bitmap2 == 16 || land.bitmap2 == 32)
                    factor = 0.72;
                stageTime = Math.floor(stageTime * factor);
                if (i >= stages.length - 2) {
                    const mod = stageTime % 600;
                    if (stageTime > mod)
                        stageTime -= mod;
                }
            }
            if (elapsed >= stageTime) {
                const s = i + 1;
                if (land.j > 0 && s < 3)
                    return 3;
                return s;
            }
        }
        return 0;
    }
    function fmtsec(t) {
        const hh = Math.floor(t / 3600);
        const mm = Math.floor((t % 3600) / 60);
        const ss = t % 60;
        return addzero(hh) + ':' + addzero(mm) + ':' + addzero(ss);
    }
    function addzero(t) {
        return Number(t) < 10 ? '0' + Number(t) : t.toString();
    }
    async function getVipShowData() {
        const lands = newland;
        if (!lands)
            return [];
        const tableData = [];
        const vipCropIds = lands.map(l => l.cropId).filter(Boolean);
        if (vipCropIds.length > 0) {
            await ensureCropData(vipCropIds);
        }
        const hasFalsyCropId = lands.some(l => !l.cropId);
        let gardenLands = [];
        if (hasFalsyCropId) {
            const gardenIndex = garden;
            if (gardenIndex) {
                gardenLands = gardenIndex.land || [];
            }
        }
        for (const land of lands) {
            const item = {
                id: land.lanid,
                level: land.level || 1,
                owner: '',
                crop: '',
                cropId: land.cropId || 0,
                status: '',
                remain: '',
            };
            if (!land.cropId) {
                const gardenLand = gardenLands.find(l => l.index === land.lanid);
                if (gardenLand && gardenLand.id === 1) {
                    item.owner = '迷人藤';
                    item.crop = '迷人藤';
                    if (gardenLand.harvest_t) {
                        if (gardenLand.harvest_t <= timestamp()) {
                            item.status = '可收获';
                        }
                        else {
                            item.status = '生长中(' + fmtsec(gardenLand.harvest_t - timestamp()) + ')';
                        }
                    }
                    item.remain = '-';
                }
                else {
                    item.owner = '空闲';
                    item.status = '未种植';
                    item.crop = '-';
                }
            }
            else {
                item.owner = '普通';
                const crop = cropData[land.cropId];
                item.crop = crop ? `${crop.name} (${land.cropId})` : `种子 (${land.cropId})`;
                if (land.cropStatus === 6) {
                    item.status = '成熟';
                    item.remain = '可收获';
                }
                else if (land.cropStatus === 7) {
                    item.status = '枯萎';
                    item.remain = '待铲除';
                }
                else if (land.cropStatus >= 1 && land.cropStatus <= 5) {
                    const statusLabels = ['', '发芽', '小叶子', '大叶子', '开花', '即将成熟'];
                    item.status = statusLabels[land.cropStatus] || `生长中(${land.cropStatus})`;
                    if (crop && land.plantTime) {
                        const stages = (crop.cropGrow || '').split(',').map(Number);
                        if (stages.length > 0) {
                            const totalTime = stages[stages.length - 1];
                            const elapsed = timestamp() - land.plantTime;
                            const remain = Math.max(0, totalTime - elapsed);
                            item.remain = fmtsec(remain);
                        }
                    }
                }
            }
            tableData.push(item);
        }
        return tableData;
    }
    function gardenRows() {
        const baseDatas = [];
        baseDatas.push({
            name1: '等级', value1: model.lv,
            name2: '星星', value2: model.star,
        });
        baseDatas.push({
            name1: 'V币', value1: model.vcoin,
            name2: '有效V币', value2: model.getEffectiveVcoinCount(),
        });
        const ranks = model.harvestRank;
        const index = ranks.findIndex((v) => v.uin == player.uin);
        baseDatas.push({
            name1: '我的排名', value1: index >= 0 ? (index + 1).toString() : '未上榜',
            name2: '我的收获', value2: index >= 0 ? ranks[index].score : model.sumHarvest,
        });
        let preIndex = ranks.length - 1;
        if (index >= 0)
            preIndex = index - 1;
        baseDatas.push({
            name1: '上一排名', value1: preIndex >= 0 ? (preIndex + 1).toString() : '无',
            name2: '他的收获', value2: preIndex >= 0 ? ranks[preIndex].score : '无',
        });
        baseDatas.push({
            name1: '结束时间', value1: time.getString(getRankEndTime()),
        });
        const landDatas = [];
        for (const newland of model.newland) {
            if (newland.cropId) {
                landDatas.push({
                    index: newland.lanid, name: '其他作物', color: '无',
                    harvest: '无', tool_time: '无', sum_tool: 0, ml: 0,
                });
            }
            else {
                const land = model.land.find((land) => land.index === newland.lanid);
                if (!land || !land.id) {
                    landDatas.push({
                        index: newland.lanid, name: '未种植', color: '无',
                        harvest: '无', tool_time: '无', sum_tool: 0, ml: 0,
                    });
                }
                else {
                    let toolTime = '无';
                    if (land.cd < timestamp()) {
                        toolTime = '现在';
                    }
                    else {
                        toolTime = time.getString(land.cd);
                    }
                    landDatas.push({
                        index: newland.lanid, name: '迷人藤', color: String(land.color ?? '无'),
                        harvest: time.getString(land.harvest_t), tool_time: toolTime,
                        sum_tool: land.sum_tool, ml: land.ml,
                    });
                }
            }
        }
        const gardenDatas = [];
        for (const garden of model.garden) {
            if (!garden.id) {
                gardenDatas.push({ index: garden.index, name: '无', ml: 0, price: 0 });
            }
            else {
                const rep = model.replist.find((rep) => rep.no === garden.id);
                if (!rep)
                    continue;
                gardenDatas.push({ index: garden.index, name: '迷人藤', ml: rep.ml, price: rep.price });
            }
        }
        const repDatas = [];
        for (const rep of model.replist) {
            if (rep.show)
                continue;
            repDatas.push({ name: '迷人藤', ml: rep.ml, price: rep.price });
        }
        const toolDatas = [];
        for (const tool of model.toollist) {
            if (tool.num > 0) {
                let name = '未知';
                let price = 0;
                for (const item of vipPlantTools) {
                    if (item.itemid === tool.id) {
                        name = item.name;
                        price = item.price;
                        break;
                    }
                }
                toolDatas.push({ name, price, count: tool.num });
            }
        }
        const shopDatas = [];
        for (const shopData of model.shopDatas) {
            shopDatas.push({
                no: shopData.no,
                name: `${shopData.name}x${shopData.num}`,
                price: `星星x${shopData.p}`,
                status: shopData.limit >= 10000 ? 1 : 0,
            });
        }
        return { baseDatas, landDatas, gardenDatas, repDatas, toolDatas, shopDatas };
    }
    function getRankEndTime() {
        const startTime = new Date('2018-07-08T15:59:59.000Z').getTime() / 1000;
        const deltaTime = timestamp() - startTime;
        const rankDelta = 86400 * 14;
        const rankCount = Math.ceil(deltaTime / rankDelta);
        const endTime = startTime + rankCount * rankDelta;
        return endTime;
    }
    async function getXiaoxianShowData() {
        const xiaoxianInfo = deity;
        if (xiaoxianInfo.ecode != 0)
            return null;
        const tableData = (xiaoxianInfo.item || []).map(xx => {
            const { id, rate, lv } = xx;
            return {
                name: IMMORTAL_TYPES[id]?.name || '未知',
                rate: (IMMORTAL_TYPES[id]?.rateType || '') + (rate * 10) + '%',
                lv,
            };
        });
        const currentId = xiaoxianInfo.id;
        const st = (xiaoxianInfo.validTime || 0) - timestamp();
        return {
            tableData,
            info: {
                name: currentId ? (IMMORTAL_TYPES[currentId]?.name || '未知') : '无',
                lv: xiaoxianInfo.lv || 0,
                rate: currentId ? (IMMORTAL_TYPES[currentId]?.rateType || '') + (xiaoxianInfo.rate * 10) + '%' : '无',
                validTime: currentId ? formatValidTime(st) : '0天0小时',
            },
        };
    }
    function formatValidTime(sec) {
        const safeSec = Math.max(0, Math.floor(Number(sec) || 0));
        const days = Math.floor(safeSec / 86400);
        const hours = Math.floor((safeSec % 86400) / 3600);
        return days + '天' + hours + '小时';
    }
}
