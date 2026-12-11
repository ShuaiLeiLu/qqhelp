import { DailyExperienceLimits, experienceDay, experienceInteger, experienceReply } from '../experience.js';
import { hasOperationReply, OperationFrequency } from './operationFrequency.js';
import { timeTrainingPlantResult } from './timeFarmTraining.js';
import { ranchTextIsZero } from './ranchInventoryFields.js';
import { confirmedPlotRows } from './farmLandMenu.js';
// 0x6ecbe2 dispatches 0x7eb for the default action IDs and conditionally for 2/3/7/82.
const UNCOUNTED_OPERATIONS = new Set([
    'SetOutPut', 'GetStorage', 'GetYTool', 'LockCrop', 'SaleSeed', 'SaleCrop', 'NCFullBag',
    'NCTimeExCrop', 'NCTimeDig', 'NCTimeDigAll', 'NCTimeOpenLand', 'NCTimeUpgradeCheck', 'NCAddFri',
    'NCQTLevelUpQT', 'NCMPHome', 'NCMPAddFood', 'NCMPPKHome', 'NCMPPKExchangeHome', 'NCMPCrop',
    'NCMPHero', 'NCMPMissionHome', 'NCMPTowerDig', 'NCXTHome',
]);
export class FarmOperationFrequency extends OperationFrequency {
    experienceLimits;
    limitedTimeCrops = new Set();
    constructor(experienceLimits = new DailyExperienceLimits()) {
        super();
        this.experienceLimits = experienceLimits;
    }
    clearTimeCropCatalog() {
        this.limitedTimeCrops.clear();
    }
    hasLimitedTimeCrop(id) {
        return this.limitedTimeCrops.has(id);
    }
    observe(action, reply, params, gameTime, hasCrop) {
        if (!hasOperationReply(reply))
            return;
        const day = experienceDay(gameTime);
        const normalPlanting = action === 'Planting' || action === 'Scarify' || action === 'PlantingVIP';
        const timePlanting = action === 'NCTimePlant';
        const cropId = experienceInteger(params.cropid) ?? 0;
        if (!UNCOUNTED_OPERATIONS.has(action) && (!normalPlanting || this.experienceLimits.isFull('ordinaryFarm', day))
            && (!timePlanting || (this.experienceLimits.isFull('timeFarm', day) && !this.limitedTimeCrops.has(cropId))))
            this.count++;
        if (action === 'Planting')
            this.observePlanting(reply.data, day);
        if (timePlanting) {
            const result = timeTrainingPlantResult(reply);
            if (typeof result === 'number' || result === 'occupied') {
                // 0x6d304c reads tmpexp. 0x746af1 sets the same flag on the occupied reply.
                this.experienceLimits.set('timeFarm', day, result === 0 || result === 'occupied');
            }
            return;
        }
        if (action === 'PlantingVIP') {
            const data = reply.data;
            if (reply.ok && data && ranchTextIsZero(data.ecode))
                this.experienceLimits.set('ordinaryFarm', day, ranchTextIsZero(data.exp));
            return;
        }
        const result = experienceReply(reply);
        if (!result)
            return;
        if (action === 'NCCheckTimeSeed' && experienceInteger(result.ecode) === 0 && Array.isArray(result.shop)) {
            // 0x7465ac marks known catalog crops from itemtype=1 shop rows.
            for (const item of result.shop) {
                if (!item || typeof item !== 'object' || experienceInteger(item.itemtype) !== 1)
                    continue;
                const id = experienceInteger(item.itemid);
                if (id && hasCrop(id))
                    this.limitedTimeCrops.add(id);
            }
        }
    }
    observePlanting(data, day) {
        const last = confirmedPlotRows(data).at(-1);
        if (last)
            this.experienceLimits.set('ordinaryFarm', day, ranchTextIsZero(last.exp));
    }
}
