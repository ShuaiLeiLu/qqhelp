import { loadSharkPastureTables } from '../../qq/gamedata.js';
import { warehouseCosts } from './warehouse.js';
let loaded;
const data = () => loaded ??= loadSharkPastureTables();
export const pastureConfig = {
    getJsonConfigElement(_group, key) {
        return data()[key];
    },
    getXmlConfigElement(group, _root, _list, filter) {
        if (group === 'config_mc_stage_info') {
            const cost = warehouseCosts[filter.id];
            return cost && { attributes: { costId: cost[0], costNum: cost[1] } };
        }
        const animals = data().animals;
        const row = filter.id ? animals.get(String(filter.id))
            : Array.from(animals.values()).find(animal => animal.name === filter.name);
        if (!row)
            return null;
        return {
            attributes: { id: row.id, name: row.name, cLevel: row.level, house: (row.goldDiamond ? '金钻' : '') + (row.house === 'pe' ? '棚' : '窝') },
            elements: [{ name: 'nextText', attributes: { value: (row.stageTexts ?? []).join(',') } }],
        };
    },
};
