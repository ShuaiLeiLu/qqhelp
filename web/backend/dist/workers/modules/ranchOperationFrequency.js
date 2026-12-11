import { DailyExperienceLimits, experienceDay, experienceReply } from '../experience.js';
import { hasOperationReply, OperationFrequency } from './operationFrequency.js';
import { ranchTextIsZero } from './ranchInventoryFields.js';
const UNCOUNTED_OPERATIONS = new Set([
    'MCSpriteUseTool', 'ClearDejecta', 'KillMosquito', 'SaleAnimal', 'LockAnimal', 'SaleCub', 'AddFriendFood',
]);
export class RanchOperationFrequency extends OperationFrequency {
    experienceLimits;
    constructor(experienceLimits = new DailyExperienceLimits()) {
        super();
        this.experienceLimits = experienceLimits;
    }
    /** 0x69ab68 dispatches 0x7eb after a business reply, with exceptions for specific actions. */
    observe(action, reply, gameTime) {
        if (!hasOperationReply(reply))
            return;
        const day = experienceDay(gameTime);
        const training = action === 'RaiseCub' || action === 'MCAnimalDonate';
        if (!UNCOUNTED_OPERATIONS.has(action) && (!training || this.experienceLimits.isFull('ranch', day)))
            this.count++;
        if (action === 'BuyAnimal' || action === 'RaiseCub') {
            const result = experienceReply(reply);
            if (result)
                this.experienceLimits.set('ranch', day, ranchTextIsZero(result.addExp));
        }
    }
}
