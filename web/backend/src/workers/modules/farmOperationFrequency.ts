import type { NcActionName } from '../../qq/actionRegistry.js';
import type { CgiReply } from '../../qq/cgi.js';
import { DailyExperienceLimits, experienceDay, experienceInteger, experienceReply } from '../experience.js';
import { hasOperationReply, OperationFrequency } from './operationFrequency.js';
import { timeTrainingPlantResult } from './timeFarmTraining.js';
import { farmPlantingExperienceFull } from './farmLandMenu.js';

// 0x6ecbe2 dispatches 0x7eb for the default action IDs and conditionally for 2/3/7/82.
const UNCOUNTED_OPERATIONS = new Set<NcActionName>([
  'SetOutPut', 'GetStorage', 'GetYTool', 'LockCrop', 'SaleSeed', 'SaleCrop', 'NCFullBag',
  'NCTimeExCrop', 'NCTimeDig', 'NCTimeDigAll', 'NCTimeOpenLand', 'NCTimeUpgradeCheck', 'NCAddFri',
  'NCQTLevelUpQT', 'NCMPHome', 'NCMPAddFood', 'NCMPPKHome', 'NCMPPKExchangeHome', 'NCMPCrop',
  'NCMPHero', 'NCMPMissionHome', 'NCMPTowerDig', 'NCXTHome',
]);

export class FarmOperationFrequency extends OperationFrequency {
  private readonly limitedTimeCrops = new Set<number>();

  constructor(private readonly experienceLimits = new DailyExperienceLimits()) { super(); }

  clearTimeCropCatalog(): void {
    this.limitedTimeCrops.clear();
  }

  hasLimitedTimeCrop(id: number): boolean {
    return this.limitedTimeCrops.has(id);
  }

  observe(action: NcActionName, reply: CgiReply, params: Readonly<Record<string, string | number>>,
    gameTime: number, hasCrop: (id: number) => boolean): void {
    if (!hasOperationReply(reply)) return;
    const day = experienceDay(gameTime);
    const normalPlanting = action === 'Planting' || action === 'Scarify' || action === 'PlantingVIP';
    const timePlanting = action === 'NCTimePlant';
    const cropId = experienceInteger(params.cropid) ?? 0;
    if (!UNCOUNTED_OPERATIONS.has(action) && (!normalPlanting || this.experienceLimits.isFull('ordinaryFarm', day))
      && (!timePlanting || (this.experienceLimits.isFull('timeFarm', day) && !this.limitedTimeCrops.has(cropId)))) this.count++;

    if (action === 'Planting' || action === 'PlantingVIP') {
      const full = farmPlantingExperienceFull(reply, action === 'PlantingVIP');
      if (full !== undefined) this.experienceLimits.set('ordinaryFarm', day, full);
      return;
    }
    if (timePlanting) {
      const result = timeTrainingPlantResult(reply);
      if (typeof result === 'number' || result === 'occupied') {
        // 0x6d304c reads tmpexp. 0x746af1 sets the same flag on the occupied reply.
        this.experienceLimits.set('timeFarm', day, result === 0 || result === 'occupied');
      }
      return;
    }
    const result = experienceReply(reply);
    if (!result) return;
    if (action === 'NCCheckTimeSeed' && experienceInteger(result.ecode) === 0 && Array.isArray(result.shop)) {
      // 0x7465ac marks known catalog crops from itemtype=1 shop rows.
      for (const item of result.shop) {
        if (!item || typeof item !== 'object' || experienceInteger(item.itemtype) !== 1) continue;
        const id = experienceInteger(item.itemid);
        if (id && hasCrop(id)) this.limitedTimeCrops.add(id);
      }
    }
  }
}
