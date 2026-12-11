import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchInventoryText, ranchTextIsZero } from './ranchInventoryFields.js';
import { desktopRanchDay, ranchServerTimestampDay } from './ranchProducts.js';

type Row = Record<string, unknown>;

interface TreasureContext {
  cgi: Pick<CgiClient, 'callMC'>;
  now: () => number;
  active: () => boolean;
  check: (reply: CgiReply) => boolean;
  note: (action: string, detail: string) => void;
}

interface Plot {
  id: number;
  row: number;
  column: number;
  type: number;
  status: number;
  readyDay: number;
  exposed: number;
  reachable: boolean;
}

const width = 100;
const chestDelay: Readonly<Record<number, number>> = { 5: 61, 6: 151, 7: 601 };
const chestNames: Readonly<Record<number, string>> = { 5: '初级宝箱', 6: '中级宝箱', 7: '高级宝箱' };
const adjacent = [[-1, 0], [0, -1], [1, 0], [0, 1]] as const;

function row(value: unknown): Row | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Row;
}

function success(reply: CgiReply): Row | undefined {
  const data = row(reply.data);
  if (reply.ok && data && ranchTextIsZero(data.ecode)) return data;
}

function pickaxes(data: Row): number {
  return (ranchInventoryInt32(data.vt1033) + ranchInventoryInt32(data.vt1029)) | 0;
}

class TreasureMap {
  private readonly plots = new Map<number, Plot>();

  private at(row: number, column: number): Plot | undefined {
    if (row >= 0 && column >= 0 && column < width) return this.plots.get(row * width + column + 1);
  }

  /** 0x6b83a8 merges the returned plots into the current map. */
  merge(items: unknown[], level: number): void {
    for (const item of items) {
      const data = row(item);
      const rawId = ranchInventoryInt64(data?.id);
      const type = ranchInventoryInt32(data?.type);
      if (rawId < 1n || rawId > 0x7fff_ffffn || type < 1) continue;
      const id = Number(rawId);
      const status = ranchInventoryInt32(data?.status);
      const stamp = ranchInventoryInt64(data?.stamp);
      const delay = chestDelay[type];
      const previous = this.plots.get(id);
      let readyDay = previous?.readyDay ?? 0;
      if (stamp === 0n) readyDay = 0;
      else if (delay !== undefined) readyDay = ranchServerTimestampDay(Number(stamp)) + delay / 86400;
      this.plots.set(id, {
        id, row: Math.floor((id - 1) / width), column: (id - 1) % width, type, status,
        readyDay, reachable: previous?.reachable ?? false, exposed: 0,
      });
    }

    for (const plot of this.plots.values()) {
      plot.exposed = 0;
      if (plot.status === 0) {
        for (const [dy, dx] of adjacent) {
          for (const distance of [1, 2]) {
            const y = plot.row + dy * distance;
            const x = plot.column + dx * distance;
            if (y >= 0 && x >= 0 && !this.at(y, x)) plot.exposed++;
          }
        }
      } else if (plot.status === 1 || plot.status === 2) {
        for (const [dy, dx] of adjacent) {
          const next = this.at(plot.row + dy, plot.column + dx);
          if (next) next.reachable = next.status === 0 && (chestDelay[next.type] !== undefined || next.type <= level);
        }
      }
    }
  }

  /** 0x6b8d20 visits the grid backwards. An already opening chest ends the scan. */
  select(): Plot | undefined {
    let fallback: Plot | undefined;
    let target: Plot | undefined;
    let foundChest = false;
    let largestChest = 0;
    let distance = Infinity;
    for (const plot of [...this.plots.values()].sort((a, b) => b.id - a.id)) {
      if (!foundChest && plot.status === 0 && plot.reachable && plot.exposed >= (fallback?.exposed ?? 0)) fallback = plot;
      if (chestDelay[plot.type] === undefined) continue;
      if (plot.status === 1) return plot;
      if (plot.status !== 0 || plot.readyDay !== 0) continue;
      foundChest = true;
      if (plot.reachable) {
        if (plot.type > largestChest) {
          largestChest = plot.type;
          target = plot;
          distance = 0;
        }
      } else if (distance > 0) {
        const next = this.searchFrontier(plot, target, distance);
        target = next.target;
        distance = next.distance;
      }
    }
    return target ?? fallback;
  }

  private searchFrontier(chest: Plot, target: Plot | undefined, distance: number) {
    for (let dy = 0; dy <= width && dy <= distance; dy++) {
      for (let dx = 0; dx <= width && dy + dx <= distance; dx++) {
        const corners = [
          this.at(chest.row + dy, chest.column + dx), this.at(chest.row + dy, chest.column - dx),
          this.at(chest.row - dy, chest.column + dx), this.at(chest.row - dy, chest.column - dx),
        ];
        for (const plot of corners) {
          if (plot?.reachable && plot.status === 0 && plot.exposed >= (target?.exposed ?? 0)) {
            target = plot;
            distance = dy + dx;
          }
        }
      }
    }
    return { target, distance };
  }

  get(id: number) { return this.plots.get(id); }
}

export class RanchTreasure {
  private readonly map = new TreasureMap();
  private level = 0;
  private tools = 0;
  private ready = false;
  private selected: Plot | null | undefined;
  private reading?: Promise<boolean>;
  private writing?: Promise<boolean>;

  get hasMap(): boolean { return this.ready; }

  refresh(context: TreasureContext): Promise<boolean> {
    if (this.reading) return this.reading;
    const pending = (this.writing ?? Promise.resolve(true)).then((ok) => ok && this.readHome(context)).finally(() => {
      if (this.reading === pending) this.reading = undefined;
    });
    this.reading = pending;
    return pending;
  }

  async tick(context: TreasureContext): Promise<void> {
    if (this.reading || this.writing || !this.ready || !context.active()) return;
    if (this.selected === undefined) this.selected = this.map.select() ?? null;
    const target = this.selected;
    if (!target) return;
    const harvest = target.status === 1;
    if (harvest ? desktopRanchDay(context.now()) <= target.readyDay : this.tools <= 0) return;
    const pending = this.act(context, target, harvest).finally(() => {
      if (this.writing === pending) this.writing = undefined;
    });
    this.writing = pending;
    await pending;
  }

  private async readHome(context: TreasureContext): Promise<boolean> {
    if (!context.active()) return false;
    const reply = await context.cgi.callMC('GetMCXunBaoHome');
    if (!context.check(reply)) return false;
    const data = success(reply);
    if (data) {
      if (Array.isArray(data.land)) {
        // 0x6b8221 merges the grid before 0x6b824c stores the new level.
        this.map.merge(data.land, this.level);
        this.selected = undefined;
        this.ready = true;
      }
      this.level = ranchInventoryInt32(data.level);
      this.tools = pickaxes(data);
    }
    return true;
  }

  private async act(context: TreasureContext, target: Plot, harvest: boolean): Promise<boolean> {
    const reply = await context.cgi.callMC(harvest ? 'MCXunBaoHarvest' : 'MCXunBaoDig', { index: target.id });
    if (!context.check(reply)) return false;
    const data = success(reply);
    if (!data) return this.readHome(context);
    this.tools = pickaxes(data);
    target.status = harvest ? 2 : 1;
    target.reachable = false;
    if (!harvest && Array.isArray(data.land)) this.map.merge(data.land, this.level);
    const chest = chestNames[target.type];
    if (harvest) {
      const rewards = Array.isArray(data.pkg) ? data.pkg.flatMap((value) => {
        const prize = row(value);
        return prize ? [`${ranchInventoryText(prize.name)}×${ranchInventoryText(prize.num)}`] : [];
      }) : [];
      context.note(`打开${chest}`, rewards.join('、') || `坐标 ${target.id}`);
    } else if (chest) {
      context.note(`开启${chest}`, `坐标 ${target.id}`);
    } else {
      context.note('牧场寻宝挖掘', `${target.type} 级地块 ${target.id}，剩余镐头 ${this.tools}`);
    }
    if (!harvest) {
      const current = this.map.get(target.id) ?? target;
      const delay = chestDelay[current.type];
      if (delay !== undefined) {
        current.status = 1;
        current.readyDay = desktopRanchDay(context.now()) + delay / 86400;
      }
    }
    this.selected = undefined;
    return true;
  }
}
