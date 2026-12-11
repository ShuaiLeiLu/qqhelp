import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { experienceInteger as integer, experienceReply } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchTextIsZero } from './ranchInventoryFields.js';

const pending = new WeakMap<object, Promise<void>>();

export async function withMusselWork<T>(cgi: object, run: () => Promise<T>): Promise<T> {
  const next = (pending.get(cgi) ?? Promise.resolve()).then(run);
  const tail = next.then(() => {}, () => {});
  pending.set(cgi, tail);
  try {
    return await next;
  } finally {
    if (pending.get(cgi) === tail) pending.delete(cgi);
  }
}

export function musselReply(reply: CgiReply): Record<string, unknown> | undefined {
  const data = experienceReply(reply);
  return data && integer(data.ecode) === 0 ? data : undefined;
}

export function desktopMusselReply(reply: CgiReply): Record<string, unknown> | undefined {
  const data = reply.data as Record<string, unknown> | null;
  if (reply.ok && !reply.authExpired && !reply.freqCooldownUntil && !reply.banUntil && data && ranchTextIsZero(data.ecode)) return data;
}

export function musselTools(data: Record<string, unknown> | undefined): number[] | undefined {
  const items = data?.virtualtool;
  if (!Array.isArray(items)) return;
  return items.flatMap((item) => {
    const id = integer(item?.id);
    const quantity = integer(item?.num);
    return id !== undefined && quantity !== undefined && quantity > 0 ? [id] : [];
  });
}

export interface MusselInventory {
  food?: { id: number; quantity: number };
  medicine?: { id: number; quantity: number };
}

interface DesktopMusselRound {
  cgi: Pick<CgiClient, 'callNCOnce'>;
  uid: string;
  farmIndex: Record<string, unknown> | null;
  now: () => number;
  inventory?: MusselInventory;
  onHome?: (data: Record<string, unknown>) => void;
  onFoodPurchaseFailed?: () => Promise<void>;
  onAction: (label: string) => void;
}

export function musselCouponBalance(farmIndex: DesktopMusselRound['farmIndex']): number {
  const user = farmIndex?.user as Record<string, unknown> | undefined;
  return Number(ranchInventoryInt64(user?.coupon));
}

export function canMaintainMussel(farmIndex: DesktopMusselRound['farmIndex']): boolean {
  return musselCouponBalance(farmIndex) >= 300;
}

export function musselFeedingDeadline(data: Record<string, unknown>): number | undefined {
  if (!data.isSick) return Number(ranchInventoryInt64(data.productEndTime));
}

/** QQHelper 1.547 0x7225c4 and 0x722980–0x723938. */
export async function runDesktopMussel(input: DesktopMusselRound): Promise<CgiReply | undefined> {
  if (!canMaintainMussel(input.farmIndex)) return;

  const { cgi, onHome, onAction } = input;
  return withMusselWork(cgi, async () => {
    const home = await cgi.callNCOnce('NCMussleHome', { ownerId: input.uid });
    const data = desktopMusselReply(home);
    if (!data) return home;
    onHome?.(data);

    let pearl = data.pearl;
    if (ranchInventoryInt64(pearl) > 0n) {
      const harvest = await cgi.callNCOnce('NCMussleHarvest', {});
      if (harvest.authExpired || harvest.freqCooldownUntil || harvest.banUntil) return harvest;
      const harvested = desktopMusselReply(harvest);
      if (harvested) {
        pearl = 0;
        onHome?.({ ...data, pearl });
        onAction(`在 珍珠蚌 收获珍珠+${ranchInventoryInt64(harvested.pearl)}`);
      }
    }

    const sick = ranchInventoryInt64(data.isSick) !== 0n;
    if (!sick && BigInt(Math.floor(input.now())) <= ranchInventoryInt64(data.productEndTime)) return;

    const stock: MusselInventory = input.inventory ?? {};
    const kind = sick ? 'medicine' : 'food';
    if ((stock[kind]?.quantity ?? 0) < 1) {
      const inventory = await cgi.callNCOnce('NCMussleTool', {});
      if (inventory.authExpired || inventory.freqCooldownUntil || inventory.banUntil
        || !inventory.data || typeof inventory.data !== 'object') return inventory;
      const rows = desktopMusselReply(inventory)?.virtualtool;
      const row = Array.isArray(rows) && rows.find(item => {
        const id = ranchInventoryInt32(item?.id);
        return id >= (sick ? 289 : 285) && id <= (sick ? 291 : 288) && ranchInventoryInt64(item?.num) > 0n;
      });
      stock[kind] = row ? { id: ranchInventoryInt32(row.id), quantity: ranchInventoryInt32(row.num) } : undefined;
    }
    if (sick) {
      if (!stock.medicine || stock.medicine.quantity < 1) return;
      const { id } = stock.medicine;
      const treat = await cgi.callNCOnce('NCMussleSick', { id });
      const treated = desktopMusselReply(treat);
      // 0x723074 changes the food counter (+0x5f0), including on medicine use.
      if (stock.food) stock.food.quantity = treated ? stock.food.quantity - 1 : 0;
      if (!treated) return treat;
      onHome?.({ ...data, pearl, productCalcTime: treated.productCalcTime, nextSickTime: treated.nextSickTime });
      onAction('治疗珍珠蚌');
      return;
    }

    if (!stock.food || stock.food.quantity < 1) {
      const buy = await cgi.callNCOnce('NCMussleBuy', { id: 285, num: 1 });
      if (!desktopMusselReply(buy)) {
        if (!buy.authExpired && !buy.banUntil && !buy.freqCooldownUntil) await input.onFoodPurchaseFailed?.();
        return buy;
      }
      stock.food = { id: 285, quantity: (stock.food?.quantity ?? 0) + 1 };
      onAction('购买 珍珠蚌普通食物×1 点券-300');
    }
    const { id } = stock.food;
    const feed = await cgi.callNCOnce('NCMussleFeed', { id });
    const fed = desktopMusselReply(feed);
    stock.food.quantity = fed ? stock.food.quantity - 1 : 0;
    if (!fed) return feed;
    onHome?.({ ...data, pearl, productCalcTime: fed.productCalcTime, productEndTime: fed.productEndTime });
    onAction('喂养珍珠蚌');
  });
}

