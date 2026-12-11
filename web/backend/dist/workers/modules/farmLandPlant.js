/** 解析逐地种植规则字符串（支持 `1-6=8|7-10=#1` 或 `1,2,3:6085`） */
export function parseLandPlantRules(raw) {
    const out = [];
    const segs = String(raw || '')
        .split(/[|;；\n]+/)
        .map((s) => s.trim())
        .filter(Boolean);
    for (const seg of segs) {
        const m = seg.match(/^([0-9,\-\s]+)\s*[=:]\s*(#?\d+)$/);
        if (!m)
            continue;
        const lands = [];
        for (const tok of m[1].split(/[,\s]+/).filter(Boolean)) {
            const range = tok.match(/^(\d+)-(\d+)$/);
            if (range) {
                const a = parseInt(range[1], 10);
                const b = parseInt(range[2], 10);
                for (let i = Math.min(a, b); i <= Math.max(a, b); i++)
                    lands.push(i);
            }
            else {
                const n = parseInt(tok, 10);
                if (n > 0)
                    lands.push(n);
            }
        }
        if (lands.length > 0)
            out.push({ lands: Array.from(new Set(lands)), target: m[2] });
    }
    return out;
}
export async function runFarmLandPlantRound(ctx) {
    const f = ctx.farm;
    const everyDay = [0, 1, 2, 3, 4, 5, 6];
    const glove = f.gloveHarvestType === 'bronze' ? [148] : f.gloveHarvestType === 'gold' ? [85] : [];
    // The pre-plugin local editor also accepted comma lists, colons and reversed ranges.
    const rules = [];
    for (const part of String(f.plantingRules ?? '').split(/[|;；\n]+/)) {
        const m = /^([\d,\s-]+)\s*[=:]\s*(#?\d+)$/.exec(part.trim());
        if (!m)
            continue;
        for (const group of m[1].trim().split(/[,\s]+/)) {
            const range = /^(\d+)(?:-(\d+))?$/.exec(group);
            if (!range)
                continue;
            const a = Number(range[1]), b = Number(range[2] ?? a);
            rules.push(Math.min(a, b) + '-' + Math.max(a, b) + '=' + m[2]);
        }
    }
    return ctx.runLegacyLandPlant({
        planting: true, planting_rules: rules.join('|'),
        priorityPlanting: f.farmLandPurchaseJieqi ? 'jieqi' : f.priorityMissingFruit ? 'ysj_ids' : '',
        priorityMissingFruit: f.priorityMissingFruit, purchaseJieQi: f.farmLandPurchaseJieqi,
        purchaseJieQiLimit: f.farmLandPurchaseJieqiLimit, autoBuySeeds: f.autoBuySeeds,
        operateLand: f.myHelp, fertilizeMode: f.fertilizeMode, fertilizeInterval: f.fertilizeInterval,
        fertilizeToolId: f.farmLandFertilizeToolId, toolId: f.farmLandFertilizeToolId,
        gloveHarvest: glove, gloveHarvestDate: everyDay, gloveHarvestJie: f.gloveHarvestJieqiOnly,
        instantCooked: f.instantCookedJieqi, instantCookedTwo: f.instantCookedSecondSeason, instantCookedTwoDate: everyDay,
        upgradeTheLand: f.openLand ? ['cgi_farm_reclaimpay'] : [],
    });
}
