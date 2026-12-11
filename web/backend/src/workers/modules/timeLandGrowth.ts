import type { FarmOptions } from '../../config.js';
import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { ranchOptionalInt32, ranchOptionalInt64 } from './ranchInventoryFields.js';
import { timeFarmReplyOutcome, timeYardBlocked } from './timeYard.js';

type Settings = Pick<FarmOptions, 'openTimeLand' | 'open1Land' | 'open2Land' | 'open3Land' | 'open4Land'>;
type Row = Record<string, unknown>;

export function timeLandGrowthEnabled(options: Settings): boolean {
  return options.openTimeLand || options.open1Land || options.open2Land || options.open3Land || options.open4Land;
}

interface TimeLandGrowthCycle {
  cgi: CgiClient;
  options: Settings;
  home?: Row;
  canWrite?: () => boolean;
  onHome?: (home: Row) => void;
  onSettled?: (home: TimeLandGrowthHome) => Promise<boolean>;
  onAction: (message: string) => void;
}

export interface TimeLandGrowthResult {
  actions: number;
  refreshPending: boolean;
  stopped?: CgiReply;
  home?: TimeLandGrowthHome;
}

interface TimeLandGrowthHome {
  data: Row;
  lands: Row[];
  tasks?: unknown[];
  level: number;
  energy: number;
  money: bigint;
}

function record(value: unknown): Row | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Row;
}

function growthReply(reply: CgiReply): Row | undefined {
  return timeFarmReplyOutcome(reply) === 'confirmed' ? record(reply.data) : undefined;
}

function growthHome(data?: Row): TimeLandGrowthHome | undefined {
  const home = record(data?.res) ?? data;
  const user = record(home?.userinfo);
  const level = ranchOptionalInt32(user?.level);
  const energy = ranchOptionalInt32(user?.timeenergy);
  const money = ranchOptionalInt64(user?.timemoney);
  if (!data || level === undefined || energy === undefined || money === undefined || !Array.isArray(home?.farmlandstatus)) return;
  const lands = home.farmlandstatus.map(record);
  if (lands.some(land => !land)) return;
  const tasks = home.tasks ?? data.tasks;
  return { data, lands: lands as Row[], tasks: Array.isArray(tasks) ? tasks : undefined, level, energy, money };
}

export class DesktopTimeLandGrowth {
  private pending?: Promise<TimeLandGrowthResult>;

  async run(cycle: TimeLandGrowthCycle): Promise<TimeLandGrowthResult> {
    if (this.pending) return this.pending;
    const pending = this.runCycle(cycle);
    this.pending = pending;
    try {
      return await pending;
    } finally {
      this.pending = undefined;
    }
  }

  private async runCycle({ cgi, options, home: snapshot, canWrite, onHome, onSettled, onAction }: TimeLandGrowthCycle): Promise<TimeLandGrowthResult> {
    const result: TimeLandGrowthResult = { actions: 0, refreshPending: false };
    const read = async () => {
      const current = await cgi.getTimeSpace();
      if (timeYardBlocked(current)) result.stopped = current;
      return growthHome(growthReply(current));
    };
    const write = (reply: CgiReply, message: string): boolean => {
      const outcome = timeFarmReplyOutcome(reply);
      if (outcome === 'unknown') {
        result.stopped = reply;
        result.refreshPending = true;
        return false;
      }
      if (outcome !== 'confirmed') return false;
      result.actions++;
      result.refreshPending = true;
      onAction(message);
      return true;
    };

    const expand = async (home: TimeLandGrowthHome, settledLandCount: number, alreadyWritten: boolean): Promise<boolean> => {
      // 0x74a78f–0x74a8bd checks the 30-land limit and leaves 900 silver after reclaiming.
      if (!options.openTimeLand || settledLandCount >= 30) return false;
      const quote = await cgi.farmTimeNewLandCond();
      if (timeYardBlocked(quote)) {
        result.stopped = quote;
        return false;
      }
      const requirements = record(growthReply(quote)?.res);
      const price = ranchOptionalInt32(requirements?.timemoney);
      const needLevel = ranchOptionalInt32(requirements?.level);
      const needEnergy = ranchOptionalInt32(requirements?.timeenergy);
      if (!alreadyWritten && home.lands.length < 30 && price !== undefined && needLevel !== undefined && needEnergy !== undefined
        && BigInt.asIntN(64, home.money - BigInt(price)) >= 900n && home.level >= needLevel && home.energy >= needEnergy && canWrite?.() !== false) {
        return write(await cgi.callNCOnce('NCTimeOpenLand', { appid: 353 }), '时光农场扩地成功');
      }
      return false;
    };

    const upgrade = async ({ level, money, energy }: TimeLandGrowthHome, alreadyWritten: boolean) => {
      const enabled = new Map([[1n, options.open1Land], [2n, options.open2Land], [4n, options.open3Land], [8n, options.open4Land]]);
      const check = await cgi.callNC('NCTimeUpgradeCheck', {});
      if (timeYardBlocked(check)) {
        result.stopped = check;
        return;
      }
      const checked = growthReply(check);
      const quotes = checked?.landupconds ?? record(checked?.res)?.landupconds;
      if (alreadyWritten || !Array.isArray(quotes)) return;
      for (const row of quotes) {
        const quote = record(row);
        const target = ranchOptionalInt64(quote?.target);
        const price = ranchOptionalInt64(quote?.needtimemoney);
        const needLevel = ranchOptionalInt64(quote?.needlv);
        const needEnergy = ranchOptionalInt64(quote?.needenergy);
        if (target === undefined || !enabled.get(target) || price === undefined || needLevel === undefined || needEnergy === undefined
          || money < price || level < needLevel || energy < needEnergy) continue;

        // 0x753f78–0x754408 tests each quote against the same homepage resources.
        if (canWrite?.() === false) break;
        const upgraded = await cgi.callNCOnce('NCTimeUpgrade', { target: Number(target) });
        write(upgraded, `时光农场升级至 ${Math.log2(Number(target)) + 1} 级土地`);
        if (result.stopped) break;
      }
    };

    let home = snapshot ? growthHome(snapshot) : await read();
    let settledLandCount = home?.lands.length ?? 0;
    let outerReads = 0;
    const writtenHomes = new Set<string>();
    while (!result.stopped && canWrite?.() !== false) {
      if (home) {
        const key = JSON.stringify([home.level, home.energy, home.money.toString(), home.lands.map(row => [
          ranchOptionalInt64(row.landid)?.toString(), ranchOptionalInt32(row.bitmap),
        ])]);
        const alreadyWritten = writtenHomes.has(key);
        const actions = result.actions;
        const opened = await expand(home, settledLandCount, alreadyWritten);
        if (!opened && !result.stopped && canWrite?.() !== false) await upgrade(home, alreadyWritten);
        if (result.stopped || canWrite?.() === false) break;
        if (result.actions !== actions) {
          writtenHomes.add(key);
          // Expansion reenters inside 0x74a6d0, then its caller reenters at 0x746217.
          if (opened) outerReads++;
          home = await read();
          continue;
        }
        // 0x74626a parses and replaces the cached lands only on this branch.
        settledLandCount = home.lands.length;
        if (result.actions > 0) {
          result.home = home;
          onHome?.(home.data);
        }
        result.refreshPending = false;
        if (await onSettled?.(home) === false) break;
      }
      if (!outerReads || canWrite?.() === false) break;
      outerReads--;
      home = await read();
    }
    return result;
  }
}
