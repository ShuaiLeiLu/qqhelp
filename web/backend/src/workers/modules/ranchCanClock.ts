import { withAutomaticWork, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import type { GameData } from '../../qq/gamedata.js';
import { ranchInventoryInt32, ranchInventoryInt64 } from './ranchInventoryFields.js';
import { ranchBagRows, ranchTrainingCans, readRanchCannedFoodCatalog } from './ranchCubBag.js';
import { desktopRanchDay, ranchAnimalSerial, ranchCanTargetDay, ranchOwnAnimals, ranchPastureReadAt, rememberRanchFeedTime } from './ranchProducts.js';

type Pasture = Record<string, unknown>;
type ToolCatalog = ReturnType<typeof readRanchCannedFoodCatalog>;
type BagSnapshot = { rows: Record<string, unknown>[]; catalog: ToolCatalog; tools: ReturnType<typeof ranchTrainingCans>['tools'] };

/** 0x4ad568 truncates the absolute difference after converting days to seconds. */
function withinCanWindow(targetDay: number, now: number, effect: number) {
  return Math.trunc(Math.abs(targetDay - desktopRanchDay(now)) * 86400) <= effect;
}

/** The maintenance timer at 0x769d48 compares animal times against the selected tool in memory. */
export class RanchCanClock {
  private readonly handled = new WeakSet<Pasture>();
  private catalog: ToolCatalog;
  private readonly catalogReceipts = new WeakMap<CgiReply, NonNullable<ToolCatalog>>();
  get toolCatalog() { return this.catalog; }
  private inventory?: BagSnapshot;
  private readonly bagReceipts = new WeakMap<CgiReply, BagSnapshot>();
  get latestBag() { return this.inventory; }
  private cans?: ReturnType<typeof ranchTrainingCans>;
  private lastAttempt?: Pasture;
  private awaitingHome?: Pasture;

  private invalidateInventory() {
    this.cans = undefined;
  }

  observe(action: 'MCGetBag' | 'MCTool', reply: CgiReply) {
    if (action === 'MCTool') {
      this.catalogFromReply(reply);
      return;
    }
    const rows = ranchBagRows(reply);
    if (!rows) return;
    // MCGetBag binds each inventory row to the catalog available at that instant.
    this.cans = ranchTrainingCans(reply, this.catalog ?? new Map());
    this.inventory = { rows, catalog: this.catalog, tools: this.cans.tools };
    this.bagReceipts.set(reply, this.inventory);
    return this.inventory;
  }

  catalogFromReply(reply: CgiReply) {
    const observed = this.catalogReceipts.get(reply);
    if (observed) return observed;
    const catalog = readRanchCannedFoodCatalog(reply, new Map(this.catalog));
    if (!catalog) return;
    this.catalogReceipts.set(reply, catalog);
    this.catalog = catalog;
    return catalog;
  }

  bagFromReply(reply: CgiReply) {
    const observed = this.bagReceipts.get(reply);
    if (observed) return observed;
    // Clients without a reply observer deliver the inventory here instead.
    return this.observe('MCGetBag', reply);
  }

  private *targets(home: Pasture, data: GameData, skip?: (animal: Pasture) => boolean, animals = ranchOwnAnimals(home)) {
    const observed = ranchPastureReadAt(home);
    for (const animal of animals) {
      const species = data.animal(ranchInventoryInt32(animal.cId));
      // The catalog-name read precedes the per-slot handler in the native timer.
      if (!species) {
        yield null; // An interrupted scan bypasses the timer's post-loop refresh.
        return;
      }
      if (species.name.includes('金钻') || this.handled.has(animal) || skip?.(animal)) continue;
      const at = ranchCanTargetDay(animal, observed);
      if (at !== undefined && at > 0) yield { animal, at };
    }
  }

  due(home: Pasture | null, now: number, data: GameData, skip?: (animal: Pasture) => boolean) {
    const effect = this.cans?.selected?.effect;
    if (!home || home === this.awaitingHome || (!this.cans && this.lastAttempt === home) || (this.cans && effect === undefined)) return false;
    for (const target of this.targets(home, data, skip)) {
      if (!target) return false;
      if (effect === undefined || withinCanWindow(target.at, now, effect)) return true;
    }
    return false;
  }

  async inspect(home: Pasture, data: GameData, cgi: CgiClient, uid: string, now: () => number,
    active: () => boolean, check: (reply: CgiReply) => boolean, log: (message: string) => void,
    skip?: (animal: Pasture) => boolean,
  ): Promise<'idle' | 'refresh' | 'stop'> {
    if (!uid || !active() || !this.due(home, now(), data, skip)) return 'idle';
    this.lastAttempt = home;
    if (!this.catalog) {
      const tools = await cgi.callMC('MCTool', {});
      if (!active() || !check(tools)) return 'stop';
      this.observe('MCTool', tools);
      if (!this.catalog) return 'idle';
    }
    if (!this.cans) {
      const bag = await cgi.getPasturePackage();
      if (!active() || !check(bag)) return 'stop';
      this.bagFromReply(bag);
    }
    let refresh = false;
    const animals = ranchOwnAnimals(home);
    for (const target of this.targets(home, data, skip, animals)) {
      if (!target) return active() ? 'idle' : 'stop';
      const { animal, at } = target;
      const cans = this.cans;
      if (!active() || !cans?.selected) break;
      if (!withinCanWindow(at, now(), cans.selected.effect)) continue;
      if (cans.selected.num <= 0) cans.selected = cans.stock.find(can => can.num > 0);
      const can = cans.selected;
      if (!can) break;
      const serial = ranchAnimalSerial(animal);
      // 0x69f1d8 resolves the byte serial to the first occupied row before the request.
      const recipient = animals.find(row => ranchAnimalSerial(row) === serial) ?? animal;
      // Keep an interrupted write from replaying against the same animal record after resuming work.
      this.handled.add(animal);
      let reply: CgiReply;
      try {
        reply = await withAutomaticWork(active, () => cgi.callMC('MCUseTool', { tid: can.id, serial, uIdx: uid }));
      } catch (error) {
        this.invalidateInventory();
        throw error;
      }
      if (!active() || !check(reply)) {
        this.invalidateInventory();
        return 'stop';
      }
      const receipt = reply.data;
      const code = receipt !== null && typeof receipt === 'object'
        ? ranchInventoryInt64((receipt as Pasture).ecode) : undefined;
      if (code === undefined || reply.notFriend
        || (reply.httpStatus ?? 200) >= 400 || (!reply.ok && code === 0n)) {
        refresh = true;
        break;
      }
      this.handled.delete(animal);
      if (code === -50013n) {
        this.handled.add(recipient);
        continue;
      }
      refresh = true;
      if (code === 0n) {
        // 0x6a86ad and 0x6a86f2 read the current bag selection again after the reply.
        const selected = this.cans?.selected;
        if (!selected) break;
        selected.num = (selected.num - 1) | 0;
        this.handled.add(recipient);
        rememberRanchFeedTime(recipient, now());
        log(`对自己牧场第 [${serial}] 号动物喂罐头[${this.catalog.get(selected.id)?.name ?? ''}]`);
      }
    }
    if (!active()) return 'stop';
    if (!refresh) return 'idle';
    this.awaitingHome = home;
    // Rebuild stock from the post-write bag before scanning a new home.
    this.invalidateInventory();
    const bag = await cgi.getPasturePackage();
    if (!active() || !check(bag)) return 'stop';
    this.bagFromReply(bag);
    return 'refresh';
  }
}
