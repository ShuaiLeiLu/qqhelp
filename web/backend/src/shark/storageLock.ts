import type { NativeModuleContext } from '../workers/nativeSubsystems.js';
import {
  FOOD_FEST_CROP_IDS, ORDER_HOUSE_CROP_IDS, ORDER_HOUSE_FISH_IDS, ORDER_HOUSE_FISH_NAMES,
  PASTURE_GRASS_CROP_IDS, PLANE_ORDER_CROP_IDS, WORKSHOP_CROP_IDS, XIAOTAN_CROP_IDS,
  type StorageLockResult,
} from '../workers/modules/storageLock.js';

export { storageLockPluginId } from '../workers/modules/storageLock.js';

interface Crop {
  cId: number | string;
  cName: string;
  isLock?: unknown;
  level?: unknown;
  price?: unknown;
}
interface StockItem { name?: string; lock?: unknown }
type Stock = Record<string, StockItem>;
const stock = (): Stock => Object.create(null);
const wait = () => new Promise(resolve => setTimeout(resolve, 1000));
const fixedLists = [
  [1, FOOD_FEST_CROP_IDS], [4, PLANE_ORDER_CROP_IDS], [5, XIAOTAN_CROP_IDS],
  [6, WORKSHOP_CROP_IDS], [8, ORDER_HOUSE_CROP_IDS], [9, PASTURE_GRASS_CROP_IDS],
] as const;

function classify(seeds: Crop['cId'][], crops: Crop[]) {
  const groups = Array.from({ length: 10 }, stock);
  const current = new Set(seeds);
  // fruitLock reserves season keys before filling them in warehouse order.
  for (const id of current) groups[2][id] = {};
  for (const crop of crops) {
    const item = { name: crop.cName, lock: crop.isLock };
    for (const [group, ids] of fixedLists) {
      if (typeof crop.cId === 'number' && ids.includes(crop.cId)) groups[group][crop.cId] = item;
    }
    if (current.has(crop.cId)) groups[2][crop.cId] = item;
    else if (crop.cName.includes('-') && crop.level == 0 && crop.price == 1000) groups[3][crop.cId] = item;
  }
  const special = new Set(groups.flatMap(group => Object.keys(group)));
  for (const crop of crops) {
    if (!special.has(String(crop.cId)) && !Object.hasOwn(Object.prototype, crop.cId)) {
      groups[7][crop.cId] = { name: crop.cName, lock: crop.isLock };
    }
  }
  return groups;
}

class HostStop extends Error {
  constructor(message: string, readonly authExpired?: boolean) { super(message); }
}

function inventoryRows<T>(rows: T[] | undefined | null, name: string): T[] {
  if (!rows || !(rows.length > 0)) return [];
  if (typeof rows[Symbol.iterator] !== 'function') throw new HostStop(name + '库存回包无法逐项读取');
  return rows;
}

export async function runSharkStorageLock(
  ctx: NativeModuleContext, rules: Record<string, unknown> | (() => Record<string, unknown>),
): Promise<StorageLockResult> {
  const now = new Date(((ctx.farmNowSeconds?.() ?? Date.now() / 1000) + 28800) * 1000);
  const log = (message: string) => ctx.log('farm', message);
  let actions = 0, locked = 0, unlocked = 0;
  if (now.getUTCDay() === 4 && now.getUTCHours() < 14) {
    log('周四14点以后运行，时间未到，不执行');
    return { ok: true, actions, locked, unlocked, summary: '周四14点前跳过' };
  }

  async function request(channel: 'nc' | 'ncf', path: string, params: Record<string, string | number>) {
    const reply = await ctx.cgi.callShark(channel, path, params);
    actions++;
    if (reply.authExpired || reply.freqCooldownUntil || reply.banUntil || (!reply.ok && reply.data == null)) {
      if (reply.authExpired) ctx.onAuthExpired(reply.message);
      throw new HostStop(reply.authExpired ? '授权已过期' : reply.message || '操作受限', reply.authExpired);
    }
    return reply.data;
  }

  try {
    log('农场仓库作物果实锁定、解锁开始');
    const season = await request('nc', 'cgi_farm_seedhb', { act: '9' }) as {
      ecode?: unknown; seedList?: ArrayLike<{ id: Crop['cId'] } | null>;
    } | null;
    if (season == null) throw new HostStop('缺少节气种子回包');
    const seeds: Crop['cId'][] = [];
    if (season.ecode == 0 && season.seedList) {
      for (let i = 0; i < season.seedList.length; i++) {
        const seed = season.seedList[i];
        if (seed == null) throw new HostStop(`节气种子表缺少第 ${i + 1} 项`);
        seeds.push(seed.id);
      }
    }
    const warehouse = await request('nc', 'cgi_farm_getusercrop', { f: 1 }) as { crop?: Crop[] } | null;
    await wait();
    const crops = classify(seeds, inventoryRows(warehouse?.crop, '果实'));
    const fishRows = await request('ncf', 'cgi_fish_user_rep', {}) as { fid: number; lock?: unknown }[];
    await wait();
    const fish = stock();
    for (const row of inventoryRows(fishRows, '成鱼')) {
      if (ORDER_HOUSE_FISH_IDS.includes(row.fid)) fish[row.fid] = { name: ORDER_HOUSE_FISH_NAMES[row.fid], lock: row.lock };
    }

    async function write(id: string, name: string, target: unknown, locking: boolean, isFish: boolean) {
      const reply = (isFish
        ? await request('ncf', 'cgi_fish_rep_lock', { fId: id, flag: locking ? 'lock' : 'unlock' })
        : await request('ncf', 'cgi_farm_set_lock', { crop: id + ':' + target, uin: ctx.qq })
      ) as { ecode?: unknown; code?: unknown } | null | undefined;
      await wait();
      if (reply == null) throw new HostStop(name + (locking ? '锁定' : '解锁') + '未收到业务回执');
      const confirmed = isFish ? reply.code == 1 : reply.ecode == 0;
      log(name + (locking ? '锁定' : '解锁') + (confirmed ? '成功' : '失败'));
      if (confirmed) {
        if (locking) locked++;
        else unlocked++;
      } else {
        log(typeof reply === 'object' ? JSON.stringify(reply) : String(reply));
        log(name + ':' + id + ',' + target);
      }
      await wait();
    }

    const categories = [
      [1, '舌尖上的美食活动'], [2, '本期节气'], [3, '往期节气'], [4, '农场运输机订单'],
      [5, '农场小摊'], [6, '农场加工坊'], [8, '农场订单小屋'], [9, '农场牧草'], [7, '特殊情况以外的'],
    ] as const;
    // fruitLock snapshots the rules after both inventory reads, before the first category.
    const rule = { ...(typeof rules === 'function' ? rules() : rules) };
    for (const [group, label] of categories) {
      const mode = rule['isLock' + group];
      const locking = mode == 1;
      const active = mode == 2 || (group === 7 ? mode == 3 || mode == 4 : locking && group !== 3);
      if (!active) continue;
      const verb = locking ? '锁定' : '解锁';
      const subject = group === 8 || (group === 7 && mode == 2) ? '作物果实和成鱼'
        : group === 9 ? '' : group === 7 && mode == 4 ? '成鱼' : '作物果实';
      log(label + subject + verb + '开始');
      const before = actions;
      if (!(group === 7 && mode == 4)) {
        const onlyLocked = group === 7 && mode == 3;
        for (const [id, item] of Object.entries(crops[group])) {
          if (item.name && (onlyLocked ? item.lock == 1 : item.lock != mode)) {
            await write(id, item.name, onlyLocked ? 2 : mode, locking, false);
          }
        }
      }
      // Outside group 8 the package's fish-name lookup always yields undefined.
      if (group === 8) {
        for (const [id, item] of Object.entries(fish)) {
          if (item.name && item.lock == (locking ? 0 : 1)) await write(id, item.name, mode, locking, true);
        }
      }
      if (actions === before) log(label + (subject ? '所有' : '') + subject + '已' + verb);
      log(label + subject + verb + '结束');
    }
    log('农场仓库作物果实锁定、解锁结束');
    const summary = `锁定 ${locked} 项 · 解锁 ${unlocked} 项（本期节气 ${seeds.length} 种）`;
    return { ok: true, actions, locked, unlocked, summary };
  } catch (error) {
    if (!(error instanceof HostStop)) throw error;
    return { ok: false, actions, locked, unlocked, authExpired: error.authExpired, summary: error.message };
  } finally {
    if (locked + unlocked > 0) ctx.noteAction('仓库锁解');
  }
}
