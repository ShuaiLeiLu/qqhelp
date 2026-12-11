export function panel({ pluginStatus, timestamp, aquaOverview, birdOverview, showOverview, logger, bizUtils, player, buildIllustratedBook, getBackpack }) {
    async function getOverview({ refresh } = {}) {
        const ov = pluginStatus.overview;
        if (!refresh && ov.ok && timestamp() - ov.syncTime < 60)
            return { isok: true, ...ov };
        try {
            // 四路并发拉取（子查询各自兜底，互不阻塞）
            const [aqua, hall, bird, show] = await Promise.all([
                aquaOverview().catch(() => ({ info: {}, tableData: [] })),
                hallOverview(),
                birdOverview().catch(() => ({ tableData: [] })),
                showOverview().catch(() => ({ info: {}, tableData: [] })),
            ]);
            ov.aqua = aqua;
            ov.hall = hall;
            ov.bird = bird;
            ov.show = show;
            ov.ok = true;
            ov.syncTime = timestamp();
            ov.direction = '';
        }
        catch (e) {
            ov.ok = false;
            ov.direction = (e && e.message) || String(e);
            logger.warn('牧场概览同步失败: ' + ov.direction);
        }
        return { isok: ov.ok, ...ov };
    }
    async function getIllustrated() {
        const index = await bizUtils.actpost(0, '养殖-图鉴牧场信息', '{!mc}cgi_enter', {});
        if (!index || !index.user)
            throw new Error((index && index.direction) || '牧场信息获取失败');
        const book = await buildIllustratedBook(index);
        const backpackList = await getBackpack();
        const backpackMap = {};
        for (const item of (Array.isArray(backpackList) ? backpackList : [])) {
            if (item.type === 9)
                backpackMap[item.tId] = item.amount || 0;
        }
        const rows = [];
        for (const key in book) {
            const [type, zjIndex, tjIndex, prefix] = key.split('-');
            const typeName = type === '1' ? '窝' : type === '2' ? '棚' : '未知';
            const keyName = `${typeName}-${zjIndex}-${tjIndex}-${prefix}`;
            for (const animal of (book[key].list || [])) {
                rows.push({
                    keyName,
                    compoundId: `${key}-${animal.animal_id}`,
                    islightUp: book[key].islightUp,
                    isMaxLv: book[key].isMaxLv,
                    animal_id: animal.animal_id,
                    animal_name: animal.animal_name,
                    harvest: animal.harvest,
                    release: animal.release,
                    backpack: backpackMap[animal.animal_id] || 0,
                });
            }
        }
        return { rows };
    }
    async function hallOverview() {
        const hall = await bizUtils.actpost(0, '饲养大厅-概览', '{!mc}cgi_pasture_high_animal_index', { regist: 1, uin: player.uin, uId: player.uid });
        if (!hall || hall.ecode != 0)
            return { tableData: [] };
        const tableData = [];
        for (const slot of hall.feedListJson || []) {
            if (slot.aid == 0)
                continue;
            const remaining = Math.max(0, Number(slot.stamp) + 5 - timestamp());
            tableData.push({
                name: `动物${slot.aid}`,
                status: slot.status == 0 ? '空闲' : (remaining === 0 ? '可收获' : '生产中'),
                food: (hall.toolJson[slot.aid - 1] || {}).num || 0,
                product: (hall.cubJson[slot.aid - 1] || {}).num || 0,
                time: remaining,
            });
        }
        return { tableData };
    }
    return { getOverview, getIllustrated };
}
