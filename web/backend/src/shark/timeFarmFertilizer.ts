import { experienceInteger as integer } from '../workers/experience.js';

type Row = Record<string, unknown>;

interface FertilizerRound {
  rule: Row;
  plots: ReadonlyMap<number, Row>;
  now: () => number;
  growth: (cropid: number) => readonly number[] | undefined;
  readBag: () => Promise<readonly Row[]>;
  onLandError: (landid: number, error: unknown) => void;
  onRipened: () => void;
  fertilize: (landid: number, toolid: number) => Promise<boolean>;
}

// Decoded plantEngine.jsc literals at 185486 and 187220.
const toolSeconds = new Map([
  [1, 3600], [2, 9000], [3, 19800], [7, 28800],
  [30, 3600], [31, 9000], [32, 19800], [33, 28800],
  [36, 9000], [37, 19800], [38, 28800],
]);
const landFactors = new Map([[0, 1], [1, 1], [2, 0.9], [4, 0.8], [8, 0.8]]);

function positive(value: unknown): number | undefined {
  const parsed = integer(value);
  if (parsed !== undefined && parsed > 0) return parsed;
}

function minuteSeconds(value: unknown, fallback: number): number {
  const minutes = Number(value);
  return (Number.isFinite(minutes) && minutes !== 0 ? minutes : fallback) * 60;
}

function toolId(item: Row): number | undefined { return integer(item.tId ?? item.tid); }
function toolAmount(item: Row): number { return integer(item.amount ?? item.num) ?? 0; }

/** `computeTimeStage` chooses with raw durations and aligns the last two only after selection. */
function computeStage(stages: readonly number[], factor: number, age: number) {
  const found = stages.findIndex((seconds) => seconds * factor >= age);
  if (found < 0) return { index: 0, remaining: stages[stages.length - 1] - age, cacheable: false };
  const end = stages[found] * factor;
  const rounded = Math.round(end);
  const remainder = rounded % 600;
  const deadline = found < stages.length - 2 ? Math.floor(end) : rounded > remainder ? rounded - remainder : rounded;
  return { index: found, remaining: deadline - age, cacheable: found !== stages.length - 1 };
}

/** `computeTimeNextWakeAt` uses the pre-plant snapshot and the confirmed writes in the same round. */
export function timeFarmWakeAt({ rule, now, plots, planted, reducedByLand, growth }: {
  rule: Row; now: number; plots: ReadonlyMap<number, Row>; planted: ReadonlyMap<number, Row>;
  reducedByLand: ReadonlyMap<number, number>; growth: FertilizerRound['growth'];
}): number {
  const interval = minuteSeconds(rule.time_interval, 60);
  if (rule.time_auto_ripen && positive(rule.time_ripen_tool)) return now + Math.max(60, Math.min(interval, 300));

  let wake = Infinity;
  const consider = (wait: number) => { if (wait > 0 && wait < wake) wake = wait; };
  const considerPlot = ([landid, plot]: [number, Row]) => {
    const cropid = positive(plot.a);
    if (!cropid) return;
    const phase = integer(plot.b);
    if (phase === 6 || phase === 7) { consider(300); return; }
    const plantedAt = positive(plot.q);
    const stages = plantedAt === undefined ? undefined : growth(cropid);
    if (plantedAt === undefined || !stages?.length) return;
    const factor = landFactors.get(integer(plot.s) ?? -1) ?? 1;
    const { remaining } = computeStage(stages, factor, now - plantedAt);
    consider(remaining - (reducedByLand.get(landid) ?? 0));
  };
  for (const entry of planted) considerPlot(entry);
  for (const entry of plots) considerPlot(entry);
  if (rule.time_fertilizeMode === 'time' && positive(rule.time_fertilizeToolId)) {
    consider(minuteSeconds(rule.time_fertilizeInterval, 30));
  }
  return now + Math.max(60, Number.isFinite(wake) ? Math.min(wake, 3600) : interval);
}

export class SharkTimeFarmFertilizer {
  private readonly cooldowns = new Map<string, number>();

  reset(): void { this.cooldowns.clear(); }

  async run(round: FertilizerRound): Promise<{ changed: boolean; reducedByLand: ReadonlyMap<number, number> }> {
    const { rule, plots, now } = round;
    const timeMode = rule.time_fertilizeMode === 'time';
    const intervalTool = positive(rule.time_fertilizeToolId);
    const seedFilter = rule.time_fertilizeMode === 'seed'
      ? new Set(String(rule.time_fertilize_seed_ids || '').split(/[,，\s]+/).map(positive)) : undefined;
    const ripenTool = rule.time_auto_ripen ? positive(rule.time_ripen_tool) : undefined;
    const defaultTool = positive(rule.time_toolId);
    const startedAt = now();
    for (const [key, deadline] of this.cooldowns) {
      if (deadline <= startedAt) this.cooldowns.delete(key);
    }

    let changed = false;
    const reducedByLand = new Map<number, number>();
    for (const [landid, plot] of plots) {
      try {
        const cropid = positive(plot.a);
        if (!cropid || plot.b === 6 || plot.b === 7) continue;
        const plantedAt = positive(plot.q);
        const factor = landFactors.get(integer(plot.s) ?? -1);
        const stages = !timeMode && (!seedFilter || seedFilter.has(cropid)) && plantedAt !== undefined
          ? round.growth(cropid) : undefined;

        if (timeMode && intervalTool !== undefined) {
          const key = `time:${landid}`;
          if (!this.isCooling(key, now())) {
            const applied = await this.fertilizeOnce(round, landid, intervalTool);
            if (applied) {
              changed = true;
              reducedByLand.set(landid, toolSeconds.get(intervalTool) ?? 0);
            }
            this.cooldowns.set(key, now() + minuteSeconds(rule.time_fertilizeInterval, 30));
          }
        } else if (plantedAt !== undefined && stages?.length) {
          const stage = computeStage(stages, factor ?? 1, now() - plantedAt);
          const season = integer(plot.j);
          const tool = positive(rule[`time_toolId_${season}_${stage.index}`]) ?? defaultTool;
          const key = `stage:${landid}:${cropid}:${season}:${stage.index}`;
          if (stage.cacheable && stage.remaining >= 0 && this.isCooling(key, now())) {
            this.cooldowns.set(key, now() + stage.remaining);
          } else if (tool !== undefined) {
            const applied = await this.fertilizeOnce(round, landid, tool);
            changed ||= applied === true;
            if (applied !== undefined) {
              const reduction = applied ? toolSeconds.get(tool) ?? 0 : 0;
              if (reduction > 0) reducedByLand.set(landid, reduction);
              this.cooldowns.set(key, now() + stage.remaining - reduction);
            }
          }
        }
        if (ripenTool !== undefined) {
          const applied = await this.manualRipen(plot, landid, ripenTool, round);
          changed ||= applied;
          round.onRipened();
        }
      } catch (error) {
        round.onLandError(landid, error);
      }
    }
    return { changed, reducedByLand };
  }

  async manualRipen(plot: Row, landid: number, configured: unknown,
    round: Pick<FertilizerRound, 'now' | 'growth' | 'readBag' | 'fertilize'>) {
    const bag = (await round.readBag()).map(item => ({ ...item }));
    const stages = round.growth(integer(plot.a) ?? 0);
    const factor = landFactors.get(integer(plot.s) ?? -1);
    const planted = positive(plot.q);
    if (!stages?.length || factor === undefined || planted === undefined) return false;
    return this.ripen(round, bag, landid, positive(configured), stages, factor, planted);
  }

  private isCooling(key: string, now: number): boolean {
    return (this.cooldowns.get(key) ?? 0) > now;
  }

  private async fertilizeOnce(round: FertilizerRound, landid: number, toolid: number): Promise<boolean | undefined> {
    const backpack = await round.readBag();
    const tool = backpack.find((row) => toolId(row) === toolid);
    if (tool && toolAmount(tool) > 0) return round.fertilize(landid, toolid);
  }

  /** `secondsRipeTime` uses unrounded durations and never includes the last catalog marker. */
  private async ripen(round: Pick<FertilizerRound, 'now' | 'fertilize'>, bag: Row[], landid: number, toolid: number | undefined, stages: readonly number[],
    factor: number, plantedAt: number): Promise<boolean> {
    const ids = toolid === undefined ? [30, 31, 32, 33] : [toolid];
    let age = round.now() - plantedAt;
    let changed = false;
    for (let index = 0; index < stages.length - 1; index++) {
      const end = stages[index] * factor;
      if (end < age) continue;
      const remaining = end - (age === 0 ? stages[index - 1] * factor : age);
      age = 0;
      if (!Number.isFinite(remaining)) continue;
      const stock = ids.map(id => {
        const matches = bag.filter(item => toolId(item) === id);
        const amount = toolid === undefined
          ? toolAmount(matches.filter(item => String(item.tName ?? '').includes('有机')).at(-1) ?? {})
          : matches.reduce((sum, item) => sum + toolAmount(item), 0);
        return { id, seconds: toolSeconds.get(id) ?? 0, amount };
      }).filter(item => item.seconds > 0 && item.amount > 0);
      const tool = stock.find(item => item.amount > 0 && item.seconds >= remaining)
        ?? stock.find(item => item.amount >= Math.max(1, Math.ceil(remaining / item.seconds)));
      if (!tool) continue;
      const count = Math.max(1, Math.ceil(remaining / tool.seconds));
      for (let used = 0; used < count; used++) {
        if (await round.fertilize(landid, tool.id)) {
          const usedStack = bag.find(item => toolId(item) === tool.id);
          if (usedStack) usedStack.amount = toolAmount(usedStack) - 1;
          changed = true;
        }
      }
    }
    return changed;
  }
}
