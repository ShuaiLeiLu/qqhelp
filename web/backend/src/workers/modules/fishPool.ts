import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import type { GameData } from '../../qq/gamedata.js';
import { experienceInteger as integer, experienceReply } from '../experience.js';
import { confirmedFishHarvest, desktopFishHarvestSlots, fishHarvestReceipts } from './fishHarvest.js';
import { ranchTextIsZero } from './ranchInventoryFields.js';
import { readFishStorage, withFishStorage } from './fishStorage.js';
import { withMusselWork } from './mussel.js';

interface OwnPondAction {
  cgi: Pick<CgiClient, 'callNCOnce'>;
  uid: string;
  onHome: (data: Record<string, unknown>) => void;
  onAction?: (label: string) => void;
}

interface PondResult {
  ok: boolean;
  message: string;
  pool?: Record<string, unknown>;
  stopped?: CgiReply;
}

function paused(reply: CgiReply): boolean {
  return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
}

function poolData(reply: CgiReply): Record<string, unknown> | undefined {
  const data = experienceReply(reply);
  if (data && (integer(data.open) !== undefined || integer(data.reg) !== undefined || integer(data.lv ?? data.level) !== undefined || Array.isArray(data.fish))) {
    return data;
  }
}

async function readPool(input: OwnPondAction, active: () => boolean = () => true) {
  const reply = await input.cgi.callNCOnce('MyFish', { ownerId: input.uid });
  const pool = poolData(reply);
  if (pool && active()) input.onHome(pool);
  return { reply, pool };
}

export async function refreshDesktopFishPool(input: OwnPondAction, active: () => boolean) {
  return withMusselWork(input.cgi, async () => {
    if (!active()) return;
    return readPool(input, active);
  });
}

function message(reply: CgiReply, fallback: string): string {
  const data = reply.data as Record<string, unknown> | undefined;
  const detail = data?.direction ?? data?.msg ?? data?.errorContent;
  if (typeof detail === 'string' && detail.trim()) return detail.trim();
  return reply.message && reply.message !== 'ok' ? reply.message : fallback;
}

/** MyFish checks open first at 0x702e45, then reg at 0x702e97. */
export async function openDesktopFishPool(input: OwnPondAction, active: () => boolean = () => true): Promise<PondResult> {
  const { cgi, onAction } = input;
  return withMusselWork(cgi, async () => {
    const changedSession = { ok: false, message: '农场授权已变更' };
    if (!active()) return changedSession;
    let current = await readPool(input, active);
    if (!active()) return changedSession;
    if (!current.pool) return { ok: false, message: message(current.reply, '无法读取鱼塘开通状态'), stopped: current.reply };
    let changed = false;

    if (ranchTextIsZero(current.pool.open)) {
      const registration = await cgi.callNCOnce('FishOpen', {});
      if (!active()) return changedSession;
      if (paused(registration)) return { ok: false, message: registration.message, stopped: registration, pool: current.pool };
      current = await readPool(input, active);
      if (!active()) return changedSession;
      if (!current.pool || (integer(current.pool.open) ?? 0) <= 0) {
        const stopped = paused(current.reply) ? current.reply : registration;
        return { ok: false, message: message(stopped, '鱼塘注册尚未确认'), stopped, pool: current.pool };
      }
      changed = true;
      onAction?.('注册鱼塘');
    }

    if (ranchTextIsZero(current.pool.reg)) {
      const welcome = await cgi.callNCOnce('NCOpenPool', {});
      if (!active()) return changedSession;
      if (paused(welcome)) return { ok: false, message: welcome.message, stopped: welcome, pool: current.pool };
      // 0x717504 does not use the business code. Keep the first-upgrade call after a parsed reply.
      if (!welcome.data || typeof welcome.data !== 'object') {
        return { ok: false, message: message(welcome, '鱼池初始化回包尚未确认'), stopped: welcome, pool: current.pool };
      }
      const upgraded = await cgi.callNCOnce('NCLevelUpPool', {});
      if (!active()) return changedSession;
      if (paused(upgraded)) return { ok: false, message: upgraded.message, stopped: upgraded, pool: current.pool };
      current = await readPool(input, active);
      if (!active()) return changedSession;
      const registered = integer(current.pool?.reg);
      const level = integer(current.pool?.lv ?? current.pool?.level);
      if (!current.pool || (registered ?? 0) <= 0 || (level ?? 0) <= 0) {
        const stopped = paused(current.reply) ? current.reply : upgraded;
        return { ok: false, message: message(stopped, '鱼池首次升级尚未确认'), stopped, pool: current.pool };
      }
      changed = true;
      const confirmed = upgraded.ok && ranchTextIsZero((upgraded.data as Record<string, unknown> | null)?.ecode);
      onAction?.(confirmed ? `鱼池首次升级至 Lv.${level}` : `已回读鱼池 Lv.${level}`);
    }

    const level = integer(current.pool.lv ?? current.pool.level);
    if (integer(current.pool.open) === 0 || integer(current.pool.reg) === 0 || level === undefined || level <= 0) {
      return { ok: false, message: '鱼塘开通状态尚未确认', pool: current.pool };
    }
    return { ok: true, message: changed ? `鱼塘已开通，鱼池 Lv.${level}` : `鱼塘已开通，当前 Lv.${level}`, pool: current.pool };
  });
}

/** FishMenu 的 MenuItem2Click (0x763d0c) 调用 FishHarvest with flag 1. */
export async function harvestDesktopFishSlot(input: OwnPondAction, slot: number, selectedFid?: number): Promise<PondResult> {
  if (!Number.isSafeInteger(slot) || slot < 0) return { ok: false, message: '请选择有效的鱼塘槽位' };
  return withMusselWork(input.cgi, async () => {
    const current = await readPool(input);
    if (!Array.isArray(current.pool?.fish)) return { ok: false, message: message(current.reply, '无法读取鱼塘槽位'), stopped: current.reply };
    const fish = current.pool.fish.find((row) => integer(row?.i) === slot);
    const fid = integer(fish?.fid);
    if (fid === undefined || fid <= 0 || (selectedFid !== undefined && fid !== selectedFid)) {
      return { ok: false, message: '鱼塘槽位已变化，请重新选择', pool: current.pool };
    }
    const reply = await input.cgi.callNCOnce('FishHarvest', { place: '', index: slot, flag: 1 });
    if (paused(reply)) return { ok: false, message: reply.message, stopped: reply };
    const confirmed = confirmedFishHarvest(reply, [slot]).length > 0;
    const latest = await readPool(input);
    if (!confirmed) {
      return { ok: false, message: message(reply, '捞取结果未确认，已请求刷新鱼塘'), stopped: paused(latest.reply) ? latest.reply : reply, pool: latest.pool };
    }
    input.onAction?.(`捞取鱼塘槽位 ${slot + 1}`);
    return {
      ok: true,
      message: latest.pool ? `已捞取第 ${slot + 1} 号槽位` : `已捞取第 ${slot + 1} 号槽位，鱼塘状态待刷新`,
      stopped: paused(latest.reply) ? latest.reply : undefined,
      pool: latest.pool,
    };
  });
}

export async function harvestDesktopFishBatch(
  input: OwnPondAction & {
    cgi: Pick<CgiClient, 'fishUserRep'>;
    game: Pick<GameData, 'fish'>;
    active?: () => boolean;
    currentFish?: () => readonly Record<string, unknown>[];
    noteWrite?: () => void;
  },
  snapshot: readonly Record<string, unknown>[],
  keepRare: boolean,
): Promise<CgiReply | undefined> {
  const { cgi, game, active = () => true } = input;
  const rare = (fid: number) => game.fish(fid)?.rare;
  const selected = desktopFishHarvestSlots(snapshot, keepRare, rare);
  if (!selected.length) return;
  const expected = new Map(snapshot.map((row) => [integer(row.i), integer(row.fid)]));
  return withMusselWork(cgi, async () => {
    if (!active()) return;
    let fish = input.currentFish?.();
    if (!fish) {
      const current = await readPool(input, active);
      if (!active()) return;
      if (!Array.isArray(current.pool?.fish)) return current.reply;
      fish = current.pool.fish as Record<string, unknown>[];
    }
    const wanted = new Set(selected);
    const matching = fish.filter((row) => {
      const slot = integer(row?.i);
      return slot !== undefined && wanted.has(slot) && expected.get(slot) === integer(row?.fid);
    });
    const indexes = desktopFishHarvestSlots(matching, keepRare, rare);
    if (!indexes.length) return;
    input.noteWrite?.();
    const reply = await cgi.callNCOnce('FishHarvest', { place: '', index: indexes.join(','), flag: 2 });
    if (!active()) return;
    for (const { fish, amount, value, exp } of fishHarvestReceipts(reply, id => game.fish(id))) {
      if (fish) input.onAction?.(`在渔场收获 [${fish.name}]×${amount}  ${fish.couponPrice > 0 ? '点券' : '金币'}+${value}  经验+${exp}`);
    }
    if (!paused(reply) && reply.data && typeof reply.data === 'object' && !isRetryableError(reply.data)) {
      // 0x703f2d refreshes both warehouse partitions after the batch returns.
      const refresh = await withFishStorage(cgi, async () => active() ? readFishStorage(cgi, game, false, active) : undefined);
      if (!active()) return;
      if (refresh?.failure && paused(refresh.failure)) return refresh.failure;
    }
    return reply;
  });
}
