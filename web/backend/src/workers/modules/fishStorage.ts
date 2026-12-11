import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import type { GameData } from '../../qq/gamedata.js';
import { experienceInteger as integer } from '../experience.js';
import { readFishBag } from './fishStock.js';
import { ranchInventoryInt32 } from './ranchInventoryFields.js';
import { selectStorageRows, storageSelectionKey, storageWriteStatus, type StorageSelectionItem } from './storageSelection.js';

interface FishStorageRow extends StorageSelectionItem {
  name: string;
  price: number;
  level: number;
  state: string;
}

type FishStorageClient = Pick<CgiClient, 'fishUserRep'>;

const jobs = new WeakMap<FishStorageClient, Promise<unknown>>();

export function withFishStorage<T>(cgi: FishStorageClient, run: () => Promise<T>): Promise<T> {
  const next = (jobs.get(cgi) ?? Promise.resolve()).then(run);
  jobs.set(cgi, next.then(() => {}, () => {}));
  return next;
}

export function readFishStorageRows(reply: CgiReply, game: Pick<GameData, 'fish'>, buyway?: 1): FishStorageRow[] | undefined {
  const counts = new Map<number, number>();
  return readFishBag(reply)?.flatMap((raw) => {
    const id = ranchInventoryInt32(raw.fid ?? raw.id);
    const amount = ranchInventoryInt32(raw.num ?? raw.amount);
    if (id <= 0) return [];
    const occurrence = counts.get(id) ?? 0;
    counts.set(id, occurrence + 1);
    const meta = game.fish(id);
    const lock = raw.lock ?? raw.isLock;
    return [{
      id,
      ...(occurrence && { occurrence }),
      name: String(meta?.name ?? raw.name ?? `成鱼#${id}`),
      num: amount,
      price: meta?.sellPrice ?? integer(raw.price) ?? 0,
      level: meta?.level ?? integer(raw.level) ?? 0,
      state: lock ? '已锁定' : '可出售',
      ...(buyway ? { buyway } : {}),
    }];
  });
}

/** 0x704804 reads and appends the two warehouse partitions. */
export async function readFishStorage(cgi: FishStorageClient, game: Pick<GameData, 'fish'>, bypassCooldown: boolean,
  active: () => boolean = () => true,
): Promise<{
  regular?: FishStorageRow[]; purchased?: FishStorageRow[]; failure?: CgiReply;
}> {
  const ordinaryReply = await cgi.fishUserRep(bypassCooldown);
  if (!active()) return {};
  const regular = readFishStorageRows(ordinaryReply, game);
  if (!regular) return { failure: ordinaryReply };
  const purchasedReply = await cgi.fishUserRep(bypassCooldown, 1);
  if (!active()) return {};
  const purchased = readFishStorageRows(purchasedReply, game, 1);
  return { regular, purchased, failure: purchased ? undefined : purchasedReply };
}

/** 0x688244 and 0x70f9c0 share the point-coupon path and batch the remaining species. */
export async function sellFishStorage(cgi: CgiClient, game: Pick<GameData, 'fish'>, stock: readonly FishStorageRow[],
  requested?: readonly StorageSelectionItem[], active: () => boolean = () => true,
): Promise<{ confirmed: number; skipped: number; stopped?: CgiReply }> {
  const selection = requested ? selectStorageRows(stock, requested) : stock;
  const amounts = new Map(requested?.map((item) => [storageSelectionKey(item), item.num]));
  const ordinary: number[] = [];
  let confirmed = 0;
  let skipped = requested ? new Set(requested.map(storageSelectionKey)).size - selection.length : 0;
  for (const row of selection) {
    const quantity = requested ? Math.min(row.num, amounts.get(storageSelectionKey(row)) ?? 0) : row.num;
    // A selected empty warehouse row follows the same native dispatch as the automatic sweep.
    if (row.state === '已锁定' || quantity < 0 || (quantity === 0 && row.num > 0)) { skipped++; continue; }
    const meta = game.fish(row.id);
    if (!(meta ? meta.couponPrice > 0 : row.buyway === 1)) { ordinary.push(row.id); continue; }
    let remaining = quantity;
    do {
      if (!active()) return { confirmed, skipped };
      // 0x70bb62 recursively dispatches the remainder before its 20,000-fish request.
      const amount = remaining > 20_000 ? remaining % 20_000 || 20_000 : remaining;
      const reply = await cgi.sellFarmCouponFish(row.id, amount);
      if (!active()) return { confirmed, skipped };
      const status = storageWriteStatus(reply);
      if (status === 'stop') return { confirmed, skipped, stopped: reply };
      if (status === 'rejected') break;
      remaining -= amount;
      if (remaining === 0) confirmed++;
    } while (remaining > 0);
  }
  if (ordinary.length && active()) {
    const reply = await cgi.sellFarmFishIds(ordinary);
    if (!active()) return { confirmed, skipped };
    const status = storageWriteStatus(reply);
    if (status === 'stop') return { confirmed, skipped, stopped: reply };
    if (status === 'confirmed') confirmed += ordinary.length;
  }
  return { confirmed, skipped };
}
