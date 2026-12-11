import { ranchInventoryInt32, ranchInventoryInt64, ranchInventoryText, ranchTextIsZero } from './ranchInventoryFields.js';
import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { desktopDescendingLevels, type AnimalInfo } from '../../qq/gamedata.js';
import { experienceInteger as integer } from '../experience.js';
import { ranchInventoryWriteCanContinue, ranchSaleError, ranchSaleReceipt } from './ranchStorage.js';

export type CubLockKind = 'raise' | 'sell';
export type CubLockLookup = (kind: CubLockKind, id: number) => boolean;
export interface CubLockDocument {
  AnimalsLock: Array<{ aId: number }>;
  AnimalsSaleLock: Array<{ aId: number }>;
}

export const EMPTY_CUB_LOCKS: CubLockDocument = { AnimalsLock: [], AnimalsSaleLock: [] };

export function cubLockIds(rows: CubLockDocument[keyof CubLockDocument]): Set<number> {
  return new Set(Array.isArray(rows) ? rows.flatMap((row) => {
    const id = integer(row?.aId);
    return id !== undefined && id > 0 && id <= 0x7fffffff ? [id] : [];
  }) : []);
}

export function ranchBagRows(reply: CgiReply): Record<string, unknown>[] | undefined {
  if (!reply.ok || reply.authExpired || reply.banUntil || reply.freqCooldownUntil || !Array.isArray(reply.data)) return;
  return reply.data.filter((row): row is Record<string, unknown> => row && typeof row === 'object' && !Array.isArray(row));
}

/** The native cub handler reads addExp even when the returned body has an ordinary negative code. */
export function ranchCubExperienceBody(reply: CgiReply): Record<string, unknown> | undefined {
  if (typeof reply.ranchCubExperienceId !== 'number') return;
  return reply.data && typeof reply.data === 'object' && !Array.isArray(reply.data)
    ? reply.data as Record<string, unknown> : {};
}

/** MCGetBag compares type and amount as Int64 before storing the cub's two signed dwords. */
export function ranchCubStock(row: Record<string, unknown>) {
  if (ranchInventoryInt64(row.type) !== 9n) return;
  const amount = ranchInventoryInt64(row.amount);
  if (amount <= 0n) return;
  const id = ranchInventoryInt32(row.tId);
  if (id > 0) return { id, num: Number(BigInt.asIntN(32, amount)) };
}

/** 0x6a3384 reads tId, amount, tDesc, lv, lock and price for type 9. */
export function readRanchCubs(rows: readonly Record<string, unknown>[], animal: (id: number) => AnimalInfo | undefined) {
  return desktopDescendingLevels(rows.flatMap((row) => {
    const stock = ranchCubStock(row);
    if (!stock) return [];
    const { id, num } = stock;
    const meta = animal(id);
    return [{
      id, num,
      name: meta?.name || String(row.cName ?? row.name ?? row.tName ?? `幼崽#${id}`),
      house: meta?.house ?? 'wo',
      houseLabel: meta?.houseLabel ?? (meta?.house === 'pe' ? '棚' : '窝'),
      level: ranchInventoryInt32(row.lv),
      price: Number(BigInt.asIntN(32, ranchInventoryInt64(row.price) / 2n)),
      desc: ranchInventoryText(row.tDesc),
      serverSaleLocked: Boolean(row.lock),
    }];
  }));
}

/** 0x6a811c loads the names and descriptions from the type 7 tool catalog. */
export function readRanchCannedFoodCatalog(reply: CgiReply, tools = new Map<number, { name: string; desc: string; effect: number }>()) {
  const rows = ranchBagRows(reply);
  if (!rows) return;
  for (const row of rows) {
    const id = ranchInventoryInt32(row.id);
    if (ranchInventoryInt32(row.type) === 7 && !tools.has(id)) {
      tools.set(id, { name: ranchInventoryText(row.name), effect: ranchInventoryInt32(row.effect), desc: ranchInventoryText(row.description) });
    }
  }
  return tools;
}

function readRanchCanInventory(rows: readonly Record<string, unknown>[], catalog?: NonNullable<ReturnType<typeof readRanchCannedFoodCatalog>>) {
  return rows.flatMap((row) => {
    if (ranchInventoryInt64(row.type) !== 7n) return [];
    const amount = ranchInventoryInt64(row.amount);
    const id = ranchInventoryInt32(row.tId);
    const desc = ranchInventoryText(row.tDesc);
    if (amount <= 0n || desc.includes('仅能')) return [];
    const num = Number(BigInt.asIntN(32, amount));
    const tool = catalog?.get(id);
    return [{ id, num, effect: tool?.effect }];
  });
}

/** 0x6a39b7–0x6a3a68 keeps the first stocked can with the smallest positive effect. */
export function ranchTrainingCans(bag: CgiReply, source: CgiReply | NonNullable<ReturnType<typeof readRanchCannedFoodCatalog>>) {
  const catalog = source instanceof Map ? source : readRanchCannedFoodCatalog(source);
  const rows = ranchBagRows(bag);
  const tools = readRanchCanInventory(rows ?? [], catalog);
  const stock = tools.filter((tool): tool is { id: number; num: number; effect: number } => tool.effect !== undefined);
  let selected: typeof stock[number] | undefined;
  for (const can of stock) {
    if (can.effect > 0 && (!selected || can.effect < selected.effect)) selected = can;
  }
  return { stock, selected, tools };
}

export async function sellRanchCubs(cgi: CgiClient, rows: readonly { id: number; num: number; serverSaleLocked: boolean }[] | undefined,
  requested: readonly { id: number; num: number }[], options: {
    locked?: CubLockLookup; active?: () => boolean; logSale?: (message: string) => void; nativeSale?: boolean;
  },
): Promise<{ confirmed: number; coins: number; skipped: number; unconfirmed: number; stopped?: CgiReply; refused?: string }> {
  const stock = rows && new Map(rows.map((row) => [row.id, row]));
  // Window selections and the native automatic sale loop both carry quantities per row.
  const selection = stock ? Array.from(new Map(requested.map(row => [row.id, row])).values()) : requested;
  const result = { confirmed: 0, coins: 0, skipped: 0, unconfirmed: 0, stopped: undefined as CgiReply | undefined, refused: undefined as string | undefined };
  const { locked, active, logSale, nativeSale } = options;
  for (const { id, num } of selection) {
    if (active?.() === false) break;
    const row = stock?.get(id);
    if (locked?.('sell', id) || (stock && (!row || row.num <= 0 || num <= 0 || row.serverSaleLocked))) { result.skipped++; continue; }
    const fields = { id, num: row ? Math.min(num, row.num) : num, type: 1 };
    const reply = await (nativeSale ? cgi.callMC('SaleCub', fields) : cgi.callMCOnce('SaleCub', fields));
    if (active?.() === false) break;
    const receipt = ranchSaleReceipt(reply);
    if (!receipt) {
      if (nativeSale && ranchInventoryWriteCanContinue(reply)) {
        result.unconfirmed++;
        continue;
      }
      result.stopped = reply;
      break;
    }
    if (!ranchTextIsZero(receipt.ecode)) { result.refused = ranchSaleError(reply) || '服务器拒绝出售'; continue; }
    result.confirmed++;
    const coins = ranchInventoryInt32(receipt.money);
    result.coins += coins;
    logSale?.(`回收幼崽 ${ranchInventoryText(receipt.name)}×${ranchInventoryText(receipt.num)} 金币+${coins}`);
  }
  return result;
}
