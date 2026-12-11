import type { McActionName } from '../../qq/actionRegistry.js';
import type { CgiReply } from '../../qq/cgi.js';
import { DailyExperienceLimits, experienceDay, experienceReply } from '../experience.js';
import { hasOperationReply, OperationFrequency } from './operationFrequency.js';
import { ranchCubExperienceBody } from './ranchCubBag.js';
import { ranchTextIsZero } from './ranchInventoryFields.js';

const UNCOUNTED_OPERATIONS = new Set<McActionName>([
  'MCSpriteUseTool', 'ClearDejecta', 'KillMosquito', 'SaleAnimal', 'LockAnimal', 'SaleCub', 'AddFriendFood',
]);

export class RanchOperationFrequency extends OperationFrequency {
  constructor(private readonly experienceLimits = new DailyExperienceLimits()) { super(); }

  /** 0x69ab68 dispatches 0x7eb after a business reply, with exceptions for specific actions. */
  observe(action: McActionName, reply: CgiReply, gameTime: number): void {
    if (!(reply.ranchWriteReturned ?? hasOperationReply(reply))) return;
    const day = experienceDay(gameTime);
    const training = action === 'RaiseCub' || action === 'MCAnimalDonate';
    if (!UNCOUNTED_OPERATIONS.has(action) && (!training || this.experienceLimits.isFull('ranch', day))) this.count++;
    if (action === 'BuyAnimal' || action === 'RaiseCub') {
      const result = reply.ranchCubExperienceId === undefined ? experienceReply(reply) : ranchCubExperienceBody(reply);
      if (result) this.experienceLimits.set('ranch', day, ranchTextIsZero(result.addExp));
    }
  }
}
