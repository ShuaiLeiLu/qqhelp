import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { experienceInteger } from '../experience.js';
import { buyTrainingGrass, trainingGrassStock } from './farmLandMenu.js';
import { timeFarmReplyOutcome, timeYardBlocked } from './timeYard.js';
import { ranchInventoryInt32 } from './ranchInventoryFields.js';

type Row = Record<string, unknown>;
const GRASS_ID = 40;

function record(value: unknown): Row | undefined {
  return value && typeof value === 'object' && !Array.isArray(value) ? value as Row : undefined;
}

export function timeTrainingPlantResult(reply: CgiReply): number | 'occupied' | 'outOfSeeds' | undefined {
  const outcome = timeFarmReplyOutcome(reply);
  if (outcome === 'unknown') return;
  if (outcome === 'confirmed') {
    return ranchInventoryInt32(record(record(reply.data)?.res)?.tmpexp);
  }
  const direction = record(reply.data)?.direction;
  if (direction === '土地上有作物') return 'occupied';
  if (direction === '种子不够') return 'outOfSeeds';
}

interface TimeFarmTrainingContext {
  cgi: Pick<CgiClient, 'callNCOnce' | 'getUserSeed' | 'getTimeSpace' | 'timePlant'>;
  landId: number;
  active: () => boolean;
  seedLocked: () => boolean;
  clearAfterTraining: () => boolean;
  onFull: () => void;
  onHome?: (home: Row) => void;
  onAction: (label: string) => void;
}

/** The callback at 0x770de8 keeps the same land ID until the time-farm experience flag is set. */
export async function runDesktopTimeTraining({
  cgi, landId, active, seedLocked, clearAfterTraining, onFull, onHome, onAction,
}: TimeFarmTrainingContext): Promise<CgiReply | undefined> {
  const dig = () => cgi.callNCOnce('NCTimeDig', { landid: landId });
  const readLand = async () => {
    const reply = await cgi.getTimeSpace();
    const home = timeFarmReplyOutcome(reply) === 'confirmed' ? record(reply.data) : undefined;
    const data = record(home?.res) ?? home;
    if (!home || !Array.isArray(data?.farmlandstatus)) return { reply };
    if (active()) onHome?.(home);
    const land = data.farmlandstatus.map(record).find((row) => experienceInteger(row?.landid) === landId);
    return { reply, land };
  };
  const finish = async (stopped?: CgiReply) => {
    if (!active() || (stopped && timeYardBlocked(stopped))) return stopped;
    const refreshed = await readLand();
    return timeYardBlocked(refreshed.reply) ? refreshed.reply : stopped ?? (refreshed.land ? undefined : refreshed.reply);
  };
  const seedCount = (reply: CgiReply) => reply.ok && !timeYardBlocked(reply) && Array.isArray(reply.data)
    ? trainingGrassStock(reply.data, true) : undefined;

  let seeds: ReturnType<typeof trainingGrassStock> | undefined;
  let recheckedShortfall = false;
  while (active() && !seeds?.locked && !seedLocked()) {
    const flipped = await dig();
    if (!active() || timeYardBlocked(flipped)) return flipped;
    // 0x770e51 proceeds to the seed check after the single-land dig returns.
    if (timeFarmReplyOutcome(flipped) === 'unknown') return finish(flipped);

    if (seeds === undefined) {
      const bag = await cgi.getUserSeed();
      seeds = seedCount(bag);
      if (seeds === undefined) return finish(bag);
    }
    if (!active() || seedLocked()) break;
    const needsPurchase = seeds.quantity === 0;
    if (needsPurchase) {
      const stopped = await buyTrainingGrass(cgi, () => active() && !seedLocked(), () => true,
        quantity => onAction(`时光农场买入牧草种子 ×${quantity}`));
      if (stopped || !active() || seedLocked()) return finish(stopped);
      const bag = await cgi.getUserSeed();
      seeds = seedCount(bag);
      if (!seeds?.quantity) return finish(bag);
    }
    if (!active() || seeds.locked || seedLocked()) break;
    if (!needsPurchase) seeds.consume();
    const planted = await cgi.timePlant(landId, GRASS_ID);
    if (!active() || timeYardBlocked(planted)) return planted;
    const result = timeTrainingPlantResult(planted);
    if (result === 'outOfSeeds' && !recheckedShortfall) {
      recheckedShortfall = true;
      // 0x746ab8 refreshes the bag before the next training callback.
      const bag = await cgi.getUserSeed();
      seeds = seedCount(bag);
      if (seeds === undefined) return finish(bag);
      continue;
    }
    if (typeof result === 'number') onAction(`时光农场第 ${landId} 号地播种牧草，经验 +${result}`);
    if (result === 0 || result === 'occupied') {
      onFull();
      onAction('今日时光农场种植经验已刷满');
      if (clearAfterTraining() && active()) {
        const cleared = await dig();
        if (timeFarmReplyOutcome(cleared) !== 'confirmed') return finish(cleared);
      }
      return finish();
    }
    if (typeof result !== 'number') return finish(planted);
    recheckedShortfall = false;
  }
  return finish();
}
