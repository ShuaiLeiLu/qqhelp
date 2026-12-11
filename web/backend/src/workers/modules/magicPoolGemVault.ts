import { AsyncLocalStorage } from 'node:async_hooks';
import { isRetryableError, type CgiClient } from '../../qq/cgi.js';
import { experienceDay, experienceInteger as integer, experienceReply } from '../experience.js';
import { withMagicEquipment as nativeWithMagicEquipment } from '../nativeLocks.js';
import type { NativeModuleContext } from '../nativeSubsystems.js';
import { gemName } from './gemSynth.js';
import type { MagicPoolLResult } from './magicPoolL.js';
import { zxzProtectedEquipment } from './magicPoolZxzEquipment.js';

const heldMagicEquipment = new AsyncLocalStorage<Set<object>>();

/** Re-entrant wrapper around nativeLocks.withMagicEquipment (same single WeakMap queue). */
export function withMagicEquipment<T>(cgi: object, run: () => Promise<T>): Promise<T> {
  const held = heldMagicEquipment.getStore();
  if (held?.has(cgi)) return run();
  return nativeWithMagicEquipment(cgi, () => {
    const next = new Set(held);
    next.add(cgi);
    return heldMagicEquipment.run(next, run);
  });
}

export const EMPTY_GEM_VAULT_JOURNAL = { owner: '', equip: 0, hero: 0, place: 0, gem: 0, purchaseDay: '' };
export type GemVaultJournal = typeof EMPTY_GEM_VAULT_JOURNAL;
export type GemVaultJournalStore = { load: () => GemVaultJournal; save: (state: GemVaultJournal) => void };
export type GemVaultRound = MagicPoolLResult & { nextAt: number };

const gemOrder = [2786, 2800, 2793, 2807].flatMap(first => Array.from({ length: 7 }, (_, i) => first + i));

function equipmentRows(data?: Record<string, unknown>) {
  if (!Array.isArray(data?.equip)) return;
  return data.equip.flatMap((item): Array<{ index: number; hero: number; gems: unknown[] }> => {
    if (!item || typeof item !== 'object' || !Array.isArray(item.gem)) return [];
    const index = integer(item.equipIndex);
    const hero = integer(item.heroIndex);
    return index !== undefined && index > 0 && hero !== undefined && hero >= 0 ? [{ index, hero, gems: item.gem }] : [];
  });
}

export function runMagicGemVault(ctx: NativeModuleContext): Promise<GemVaultRound> {
  return withMagicEquipment(ctx.cgi, () => runMagicGemVaultUnlocked(ctx));
}

async function runMagicGemVaultUnlocked(ctx: NativeModuleContext): Promise<GemVaultRound> {
  const now = ctx.farmNowSeconds ?? (() => Math.floor(Date.now() / 1000));
  const interval = Math.min(9999, Math.max(1, integer(ctx.farm.mpGemVaultMinutes) ?? 60)) * 60;
  const catalog = ctx.magicPoolRewards?.gemVault;
  let actions = 0;
  let authExpired = false;
  let stopped = false;
  let unresolved = false;
  const notes: string[] = [];
  const finish = (nextAt = now() + interval) => ({
    actions, authExpired, unresolved, nextAt,
    summary: [...notes, ...(unresolved ? ['有操作结果待确认'] : [])].join(' / ') || '仙府密藏巡检完成',
  });
  if (!ctx.farm.mpAutoDailyModules || !ctx.farm.mpGemVaultEnable || !ctx.qq || !ctx.uId) return finish();

  const active = () => !stopped && (ctx.magicRewardsActive?.() ?? true);
  const request = async (path: string, fields: Record<string, string | number>, label?: string) => {
    if (!active()) return;
    const reply = await ctx.cgi.callShark('nc', path, fields);
    authExpired ||= Boolean(reply.authExpired);
    stopped ||= authExpired || Boolean(reply.banUntil || reply.freqCooldownUntil);
    if (!active()) return;
    const data = experienceReply(reply);
    if (path === 'cgi_farm_index') return data;
    const code = integer((reply.data as Record<string, unknown> | null)?.ecode);
    if (code === undefined || isRetryableError(reply.data) || (code === 0 && !data)) {
      if (label) stopped = unresolved = true;
      return;
    }
    if (!data || code !== 0) return;
    if (label) {
      actions++;
      notes.push(label);
      const gifts = Array.isArray(data.pkg) ? data.pkg.flatMap(item => {
        const amount = integer(item?.num);
        return typeof item?.name === 'string' && amount && amount > 0 ? [`${item.name}×${amount}`] : [];
      }) : [];
      ctx.log('farm', gifts.length ? `${label}：${gifts.join('、')}` : label);
    }
    return data;
  };

  const owner = `${ctx.qq}/${ctx.uId}`;
  const saved = ctx.magicGemVaultJournal?.load();
  let journal = saved?.owner === owner ? saved : { ...EMPTY_GEM_VAULT_JOURNAL, owner };
  const update = (patch: Partial<GemVaultJournal>) => {
    journal = { ...journal, ...patch };
    ctx.magicGemVaultJournal?.save(journal);
  };
  const clearSocket = () => update({ equip: 0, hero: 0, place: 0, gem: 0 });
  const readEquipment = async () => equipmentRows(await request('magicquery', { act: 2010039 }));
  const setGem = (place: number, gemid: number, eid: number, label: string) =>
    request('magicexchange', { act: 2010074, gemid, place, eid }, label);
  const restoreGem = async () => {
    for (let i = 0; i < 10 && active(); i++) {
      if (await setGem(journal.place, journal.gem, journal.equip, `仙府密藏恢复镶嵌 ${gemName(journal.gem)}`)) {
        clearSocket();
        return true;
      }
    }
    return false;
  };

  if (journal.equip > 0) {
    const equipment = await readEquipment();
    const stored = equipment?.find(item => item.index === journal.equip && item.hero === journal.hero);
    const mounted = integer(stored?.gems[journal.place - 1]);
    if (mounted === journal.gem) clearSocket();
    else if (mounted === 0 && journal.gem > 0 && journal.place > 0) {
      if (!await restoreGem()) {
        unresolved = true;
        return finish(now() + 60);
      }
    } else {
      notes.push('仙府密藏等待已记录装备恢复原状态');
      unresolved = true;
      return finish(now() + 60);
    }
  }

  if (!catalog || now() < catalog.start || now() > catalog.end || !active()) return finish();
  const identity = { uinY: ctx.qq, uIdx: ctx.uId, version: 1 };
  const home = await request('query', { act: 2255001, ...identity });
  if (!home) return finish();
  const points = integer(home.total);
  if (ctx.farm.mpGemVaultPoints && points !== undefined) {
    for (const [index, threshold] of catalog.points.entries()) {
      const id = index + 1;
      if (threshold >= 0 && points >= threshold && integer(home[`award_${id}`]) === 0) {
        await request('exchange', { act: 2255006, id, ...identity }, `仙府密藏领取 ${threshold} 积分奖励`);
      }
    }
  }
  const pool = await request('magicquery', { act: 2010058 });
  if (!pool || !Array.isArray(home.data) || home.data.length < 12) return finish();
  const claimed = integer(home.data.at(-1));
  if (claimed === undefined || claimed < 0) return finish();
  const claim = (index: number) => request('exchange', { act: 2255004, id: index + 1, ...identity },
    `仙府密藏领取任务 ${catalog.taskNames[index] ?? index + 1}`);

  for (const [index, threshold] of catalog.taskTimes.entries()) {
    if (!active()) return finish();
    const progress = integer(home.data[index + 5]);
    if (progress === undefined || (claimed & (1 << index)) !== 0) continue;
    if (progress >= threshold) {
      await claim(index);
      continue;
    }
    if (index === 1 && ctx.farm.mpGemVaultBuy && journal.purchaseDay !== experienceDay(now())) {
      const id = integer(ctx.farm.mpGemVaultBuyType);
      const price = id === undefined ? undefined : integer(catalog.costs[id - 1]);
      if (id === undefined || price === undefined || price <= 0) continue;
      const wallet = await request('cgi_farm_index', { mod: 'user', act: 'run', v_client: 1 });
      const user = wallet?.user as Record<string, unknown> | undefined;
      if (String(user?.uinLogin) !== ctx.qq || (integer(wallet?.jingzuan) ?? 0) < price || !active()) continue;
      update({ purchaseDay: experienceDay(now()) });
      const purchase = await request('exchange', { act: 2255002, id, num: 1, ...identity }, '仙府密藏购买任务宝石');
      if (purchase) {
        await claim(index);
        return finish(now() + 5);
      }
      if (active()) update({ purchaseDay: '' });
    }
    if (index === 4 && ctx.farm.mpGemVaultInlay) {
      const equip = (await readEquipment())?.find(item => item.hero > 0 && item.gems.some(gem => (integer(gem) ?? 0) > 0));
      for (const [slot, raw] of (equip?.gems ?? []).entries()) {
        const gem = integer(raw);
        if (!equip || gem === undefined || gem <= 0 || !active()) continue;
        update({ equip: equip.index, hero: equip.hero, place: slot + 1, gem });
        if (await setGem(slot + 1, 0, equip.index, `仙府密藏暂卸 ${gemName(gem)}`)) {
          if (await restoreGem()) await claim(index);
          else {
            unresolved = true;
            return finish(now() + 60);
          }
          break;
        }
        if (!active()) return finish(now() + 60);
        clearSocket();
      }
    }
    if (index === 5 && ctx.farm.mpGemVaultCompose) {
      const gem = gemOrder.find(id => (integer(pool[`vt${id}`]) ?? 0) >= 3);
      if (gem !== undefined && await request('magicexchange', { act: 2010072, op: 1, id: gem }, `仙府密藏合成 ${gemName(gem)}`)) {
        await claim(index);
      }
    }
  }

  if (ctx.farm.mpGemVaultIdle && active()) {
    const protectedEquips = new Set((ctx.farm.mpGemVaultProtected ?? '').split(/[\s,，、]+/).map(Number));
    for (const index of zxzProtectedEquipment(ctx)) protectedEquips.add(index);
    for (const item of await readEquipment() ?? []) {
      if (item.hero !== 0 || protectedEquips.has(item.index)) continue;
      for (const [slot, raw] of item.gems.entries()) {
        if (!active()) return finish();
        if ((integer(raw) ?? 0) > 0) await setGem(slot + 1, 0, item.index, `仙府密藏卸下闲置装备 ${item.index} 的宝石`);
      }
    }
  }

  const stamp = now();
  const tomorrow = Math.floor((stamp + 28_800) / 86_400 + 1) * 86_400 - 28_800 + 1;
  return finish(tomorrow - stamp < interval ? tomorrow + 1 : stamp + interval);
}
