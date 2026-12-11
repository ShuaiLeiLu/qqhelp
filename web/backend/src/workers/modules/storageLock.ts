/**
 * 原生模块：农场仓库作物果实与成鱼分类锁定/解锁
 * 严格忠实原协议与 9 大分类 ID 表：
 *  - 周四 14 点前自动跳过（手动执行可跳过此时间限制）
 *  - {!nc}cgi_farm_seedhb { act: '9' } → seedList[].id（本期节气作物）
 *  - {!nc}cgi_farm_getusercrop { f: 1 } → crop[]（cId / cName / isLock / level / price）
 *  - {!ncf}cgi_fish_user_rep {} → 成鱼列表（fid / lock）
 *  - {!ncf}cgi_farm_set_lock { crop: `${fruitId}:${1|2}`, uin }（1=锁定 / 2=解锁，ecode===0 成功）
 *  - {!ncf}cgi_fish_rep_lock { flag: 'lock'|'unlock', fId }（code===1 成功）
 */
import type { CgiReply } from '../../qq/cgi.js';
import type { StorageLockChange, StorageLockInput, StorageLockResponse } from '../nativeContracts.js';
import { withStorageWorkLock } from '../nativeLocks.js';
import type { NativeModuleContext } from '../nativeSubsystems.js';

export interface StorageLockSnapshot {
  updatedAt: number;
  crops: Map<number, boolean>;
  fish: Map<number, boolean>;
}

const lockSnapshots = new Map<number, StorageLockSnapshot>();

export function readStorageLockSnapshot(accountId: number): StorageLockSnapshot | undefined {
  return lockSnapshots.get(accountId);
}

function resolveStorageAccountId(ctx: NativeModuleContext & { accountId?: number }): number {
  if (typeof ctx.accountId === 'number' && Number.isSafeInteger(ctx.accountId)) return ctx.accountId;
  const parsed = Number.parseInt(String(ctx.uId || ctx.qq || '0'), 10);
  return Number.isSafeInteger(parsed) ? parsed : 0;
}

function recordStorageSnapshot(accountId: number, patch: { crops?: Array<{ id: number; locked: boolean }>; fish?: Array<{ id: number; locked: boolean }> }) {
  const existing = lockSnapshots.get(accountId) ?? {
    updatedAt: Date.now(),
    crops: new Map<number, boolean>(),
    fish: new Map<number, boolean>(),
  };
  if (patch.crops) {
    for (const row of patch.crops) existing.crops.set(row.id, row.locked);
  }
  if (patch.fish) {
    for (const row of patch.fish) existing.fish.set(row.id, row.locked);
  }
  existing.updatedAt = Date.now();
  lockSnapshots.set(accountId, existing);
}

/** 1. 舌尖上的美食活动（31 项） */
export const FOOD_FEST_CROP_IDS = [
  2, 3, 4, 5, 6, 7, 8, 9, 10, 14, 27, 37, 42, 48, 49, 50, 51, 52, 63, 65, 68,
  70, 71, 77, 96, 97, 98, 99, 100, 305, 306,
];

/** 4. 农场运输机订单（71 项） */
export const PLANE_ORDER_CROP_IDS = [
  3, 4, 7, 10, 16, 17, 21, 22, 33, 34, 35, 37, 38, 39, 42, 48, 51, 53, 54, 55,
  56, 57, 58, 60, 61, 68, 72, 74, 75, 76, 77, 78, 79, 80, 83, 84, 85, 86, 87,
  89, 90, 95, 97, 98, 210, 211, 212, 228, 251, 253, 266, 268, 302, 304, 305,
  308, 413, 747, 966, 969, 1017, 1018, 1019, 1038, 1044, 1050, 1060, 1471,
  1472, 1475, 1477,
];

/** 5. 农场小摊（6 项） */
export const XIAOTAN_CROP_IDS = [228, 268, 747, 966, 1038, 1060];

/** 6. 农场加工坊（74 项） */
export const WORKSHOP_CROP_IDS = [
  1, 4, 5, 7, 10, 11, 13, 14, 15, 16, 17, 19, 21, 22, 23, 27, 29, 33, 34, 35,
  37, 38, 39, 42, 47, 48, 49, 51, 53, 54, 56, 57, 58, 61, 68, 70, 74, 75, 76,
  77, 80, 83, 84, 85, 86, 87, 89, 90, 97, 210, 211, 212, 228, 251, 253, 266,
  268, 302, 304, 305, 308, 747, 966, 969, 1017, 1018, 1019, 1038, 1044, 1050,
  1471, 1472, 1475, 1477,
];

/** 8. 农场订单小屋作物（73 项）与成鱼（20 项） */
export const ORDER_HOUSE_CROP_IDS = [
  22, 20, 17, 21, 24, 301, 1211, 302, 304, 208, 209, 210, 211, 212, 380, 1205,
  205, 203, 1252, 1258, 934, 933, 269, 15, 254, 371, 704, 707, 706, 747, 703,
  966, 969, 226, 224, 228, 235, 201, 202, 229, 204, 242, 243, 246, 247, 244,
  249, 251, 253, 266, 250, 262, 268, 471, 461, 469, 468, 463, 466, 467, 199,
  1044, 1038, 983, 984, 981, 985, 1016, 1017, 1018, 1019, 1060, 1050,
];

export const ORDER_HOUSE_FISH_IDS = [
  2, 7, 4, 12, 9, 5, 6, 10, 11, 17, 8, 13, 18, 19, 30, 31, 32, 33, 34, 35,
];

export const ORDER_HOUSE_FISH_NAMES: Record<number, string> = {
  2: '小丑鱼', 7: '蓝唐王鱼', 4: '蝶鱼', 12: '宽带蝴蝶鱼', 9: '虎皮鱼',
  5: '皇家丝鲈', 6: '鹦鹉鱼', 10: '绿海龟', 11: '彩虹鱼', 17: '金鱼',
  8: '孔雀鱼', 13: '蝠鲼', 18: '斗鱼', 19: '接吻鱼', 30: '虎头金鱼',
  31: '狐狸鱼', 32: '黄三角倒吊', 33: '彩粉鱼', 34: '文种金鱼', 35: '燕尾鱼',
};

/** 9. 农场牧草（1 项） */
export const PASTURE_GRASS_CROP_IDS = [40];

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));
const rec = (v: unknown): Record<string, unknown> =>
  v && typeof v === 'object' ? (v as Record<string, unknown>) : {};
const num = (v: unknown): number => {
  const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
  return Number.isFinite(n) ? n : 0;
};

function parseIdList(raw: string): number[] {
  return String(raw || '')
    .split(/[,，;；\s/|]+/)
    .map((x) => parseInt(x.trim(), 10))
    .filter((n) => Number.isFinite(n) && n > 0);
}

interface CropItem {
  cId: number | string;
  name: string;
  isLock: number;
}

interface FishItem {
  fid: number;
  name: string;
  isLock: number;
}

export interface StorageLockResult {
  ok: boolean;
  authExpired?: boolean;
  actions: number;
  locked: number;
  unlocked: number;
  summary: string;
}


/** 1:1 执行农场仓库 9 大分类 + 自定义 ID 的作物果实与成鱼锁定/解锁（INV-5 共享 withStorageWorkLock） */
export async function runStorageFruitLock(
  ctx: NativeModuleContext & { accountId?: number },
  opts: { manual?: boolean; forceLockJieqi?: boolean } = {},
): Promise<StorageLockResult> {
  const accountId = resolveStorageAccountId(ctx);
  return withStorageWorkLock(accountId, 'crop', () =>
    withStorageWorkLock(accountId, 'fish', () => runStorageFruitLockUnlocked(ctx, accountId, opts)),
  );
}

async function runStorageFruitLockUnlocked(
  ctx: NativeModuleContext,
  accountId: number,
  opts: { manual?: boolean; forceLockJieqi?: boolean } = {},
): Promise<StorageLockResult> {
  const nowDate = new Date();
  const day = nowDate.getDay();
  const hour = nowDate.getHours();
  if (!opts.manual && !opts.forceLockJieqi && day === 4 && hour < 14) {
    ctx.log('farm', '周四14点以后运行，时间未到，不执行');
    return { ok: true, actions: 0, locked: 0, unlocked: 0, summary: '周四14点前跳过' };
  }

  let actions = 0;
  let locked = 0;
  let unlocked = 0;

  let stopped: StorageLockResult | undefined;
  function stopOnBoundary(r: CgiReply) {
    if (!r.authExpired && !r.freqCooldownUntil && !r.banUntil && (r.ok || r.data != null)) return false;
    if (r.authExpired) ctx.onAuthExpired(r.message);
    stopped = { ok: false, authExpired: r.authExpired, actions, locked, unlocked,
      summary: r.authExpired ? '授权已过期' : r.message || '操作受限' };
    return true;
  }

  // 1. 获取本期节气作物 id
  const rJq = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: '9' });
  actions++;
  if (stopOnBoundary(rJq)) return stopped!;
  const jqIds: number[] = [];
  const djq = rec(rJq.data);
  const seasonLoaded = djq.ecode === 0 || djq.ecode === '0';
  if (seasonLoaded && Array.isArray(djq.seedList)) {
    for (const s of djq.seedList) {
      const id = num(rec(s).id);
      if (id > 0) jqIds.push(id);
    }
  }

  // 2. 查看仓库作物
  const rCk = await ctx.cgi.callShark('nc', 'cgi_farm_getusercrop', { f: 1 });
  actions++;
  if (stopOnBoundary(rCk)) return stopped!;
  const rawCrops = Array.isArray(rec(rCk.data).crop) ? (rec(rCk.data).crop as Array<Record<string, unknown>>) : [];

  const cat1: CropItem[] = [];
  const cat2: CropItem[] = [];
  const cat3: CropItem[] = [];
  const cat4: CropItem[] = [];
  const cat5: CropItem[] = [];
  const cat6: CropItem[] = [];
  const cat8: CropItem[] = [];
  const cat9: CropItem[] = [];
  const specialCropIds = new Set<number>();

  for (const rep of rawCrops) {
    const cId = num(rep.cId);
    const cName = String(rep.cName ?? '');
    const isLock = num(rep.isLock);
    const level = num(rep.level);
    const price = num(rep.price);
    if (!Number.isSafeInteger(cId) || cId <= 0 || !cName) continue;
    const current = jqIds.includes(cId);
    const item: CropItem = { cId, name: cName, isLock };

    if (FOOD_FEST_CROP_IDS.includes(cId)) { cat1.push(item); specialCropIds.add(cId); }
    if (current) { cat2.push(item); specialCropIds.add(cId); }
    if (!current && cName.includes('-') && level === 0 && price === 1000) {
      cat3.push(item);
      specialCropIds.add(cId);
    }
    if (PLANE_ORDER_CROP_IDS.includes(cId)) { cat4.push(item); specialCropIds.add(cId); }
    if (XIAOTAN_CROP_IDS.includes(cId)) { cat5.push(item); specialCropIds.add(cId); }
    if (WORKSHOP_CROP_IDS.includes(cId)) { cat6.push(item); specialCropIds.add(cId); }
    if (ORDER_HOUSE_CROP_IDS.includes(cId)) { cat8.push(item); specialCropIds.add(cId); }
    if (PASTURE_GRASS_CROP_IDS.includes(cId)) { cat9.push(item); specialCropIds.add(cId); }
  }

  const cat7Crops: CropItem[] = [];
  for (const rep of rawCrops) {
    const cId = num(rep.cId);
    const cName = String(rep.cName ?? '');
    if (!Number.isSafeInteger(cId) || cId <= 0 || !cName || specialCropIds.has(cId)) continue;
    cat7Crops.push({ cId, name: cName, isLock: num(rep.isLock) });
  }

  // 3. 查看仓库成鱼
  const rFish = await ctx.cgi.callShark('ncf', 'cgi_fish_user_rep', {});
  actions++;
  if (stopOnBoundary(rFish)) return stopped!;
  const rawFish = Array.isArray(rFish.data) ? (rFish.data as Array<Record<string, unknown>>) : [];
  const cat8Fish: FishItem[] = [];
  const cat7Fish: FishItem[] = [];
  for (const rep of rawFish) {
    const fid = num(rep.fid);
    if (!fid) continue;
    const isLock = num(rep.lock);
    const name = ORDER_HOUSE_FISH_NAMES[fid] || `成鱼#${fid}`;
    if (ORDER_HOUSE_FISH_IDS.includes(fid)) {
      cat8Fish.push({ fid, name, isLock });
    } else {
      cat7Fish.push({ fid, name, isLock });
    }
  }

  async function finishWrite(target: 1 | 2, confirmed: boolean) {
    if (confirmed) {
      if (target === 1) locked++;
      else unlocked++;
    }
    await sleep(200);
  }

  const setCropLock = async (item: CropItem, target: 1 | 2): Promise<boolean> => {
    if (!item.name || item.isLock === target) return true;
    const r = await ctx.cgi.callShark('ncf', 'cgi_farm_set_lock', {
      crop: `${item.cId}:${target}`,
      uin: ctx.qq,
    });
    actions++;
    if (stopOnBoundary(r)) return false;
    const code = rec(r.data).ecode;
    const confirmed = r.ok && (code === 0 || code === '0');
    if (confirmed) item.isLock = target;
    await finishWrite(target, confirmed);
    return true;
  };

  const setFishLock = async (item: FishItem, lock: boolean): Promise<boolean> => {
    if ((lock && item.isLock === 1) || (!lock && item.isLock === 0)) return true;
    const r = await ctx.cgi.callShark('ncf', 'cgi_fish_rep_lock', {
      flag: lock ? 'lock' : 'unlock',
      fId: item.fid,
    });
    actions++;
    if (stopOnBoundary(r)) return false;
    const code = rec(r.data).code;
    const confirmed = r.ok && (code === 1 || code === '1');
    if (confirmed) item.isLock = lock ? 1 : 0;
    await finishWrite(lock ? 1 : 2, confirmed);
    return true;
  };

  const f = ctx.farm;
  const isLock1 = Number(f.storageLockFoodFest);
  const isLock2 = opts.forceLockJieqi ? 1 : Number(f.storageLockJieqiCurr) || (f.autoLockJieqiCrop ? 1 : 0);
  const isLock3 = Number(f.storageLockJieqiPast);
  const isLock4 = Number(f.storageLockPlaneOrder);
  const isLock5 = Number(f.storageLockXiaotan);
  const isLock6 = Number(f.storageLockWorkshop);
  const isLock8 = Number(f.storageLockOrderHouse);
  const isLock9 = Number(f.storageLockGrass);
  const isLock7 = Number(f.storageLockOtherUnlock);

  const runCropCategory = async (items: CropItem[], mode: number): Promise<boolean> => {
    if (mode !== 1 && mode !== 2) return true;
    for (const it of items) {
      if (!(await setCropLock(it, mode))) return false;
    }
    return true;
  };

  async function category(mode: number, crops: CropItem[], fish: FishItem[] = []) {
    if (mode !== 1 && mode !== 2) return;
    if (!(await runCropCategory(crops, mode))) return;
    for (const item of fish) {
      if (!(await setFishLock(item, mode === 1))) return;
    }
  }

  for (const [mode, items] of [
    [isLock1, cat1], [isLock2, cat2],
    [isLock3 === 2 ? 2 : 0, cat3], [isLock4, cat4],
    [isLock5, cat5], [isLock6, cat6],
  ] as const) {
    await category(mode, items);
    if (stopped) return stopped;
  }
  await category(isLock8, cat8, cat8Fish);
  if (stopped) return stopped;
  await category(isLock9, cat9);
  if (stopped) return stopped;
  if ([2, 3, 4].includes(isLock7)) {
    await category(2, isLock7 === 4 ? [] : cat7Crops, isLock7 === 3 ? [] : cat7Fish);
    if (stopped) return stopped;
  }

  // 自定义额外锁定 ID
  for (const cid of parseIdList(f.autoLockCropIds)) {
    const found = rawCrops.find((x) => num(x.cId) === cid);
    const it: CropItem = { cId: cid, name: String(found?.cName || `作物#${cid}`), isLock: num(found?.isLock) };
    if (!(await setCropLock(it, 1))) return stopped!;
  }
  for (const fid of parseIdList(f.autoLockFishIds)) {
    const found = rawFish.find((x) => num(x.fid) === fid);
    const fi: FishItem = { fid, name: ORDER_HOUSE_FISH_NAMES[fid] || `成鱼#${fid}`, isLock: num(found?.lock) };
    if (!(await setFishLock(fi, true))) return stopped!;
  }

  // Refresh authoritative lock-state snapshot after batch lock/unlock
  recordStorageSnapshot(accountId, {
    crops: rawCrops
      .map((rep) => ({ id: num(rep.cId), locked: num(rep.isLock) === 1 }))
      .filter((row) => row.id > 0),
    fish: rawFish
      .map((rep) => ({ id: num(rep.fid), locked: num(rep.lock) === 1 }))
      .filter((row) => row.id > 0),
  });
  for (const it of [...cat1, ...cat2, ...cat3, ...cat4, ...cat5, ...cat6, ...cat7Crops, ...cat8, ...cat9]) {
    const id = num(it.cId);
    if (id > 0) recordStorageSnapshot(accountId, { crops: [{ id, locked: it.isLock === 1 }] });
  }
  for (const fi of [...cat8Fish, ...cat7Fish]) {
    if (fi.fid > 0) recordStorageSnapshot(accountId, { fish: [{ id: fi.fid, locked: fi.isLock === 1 }] });
  }

  ctx.noteAction('仓库锁解');
  const summary = `锁定 ${locked} 项 · 解锁 ${unlocked} 项（本期节气 ${jqIds.length} 种）`;
  ctx.log('farm', `[仓库锁定] ${summary}`);
  return { ok: true, actions, locked, unlocked, summary };
}

/** 单项与批选仓库锁（INV-5：与分类锁共用 withStorageWorkLock 并刷新锁态快照） */
export async function executeStorageLockAction(
  ctx: NativeModuleContext & { accountId?: number },
  input: StorageLockInput,
): Promise<StorageLockResponse> {
  const accountId = resolveStorageAccountId(ctx);
  const tab = input.tab ?? 'crop';
  return withStorageWorkLock(accountId, tab, async () => {
    if ('items' in input) {
      const changes: StorageLockChange[] = [];
      let lockedCount = 0;
      let unlockedCount = 0;
      if (tab === 'crop') {
        const rep = await ctx.cgi.callShark('nc', 'cgi_farm_getusercrop', { f: 1 });
        if (rep.authExpired) {
          ctx.onAuthExpired(rep.message);
          return { message: '授权已过期', changes };
        }
        const rows = Array.isArray(rec(rep.data).crop) ? (rec(rep.data).crop as Array<Record<string, unknown>>) : [];
        const currentById = new Map<number, boolean>();
        for (const row of rows) {
          const id = num(row.cId);
          if (id > 0) currentById.set(id, num(row.isLock) === 1);
        }
        recordStorageSnapshot(accountId, {
          crops: [...currentById.entries()].map(([id, locked]) => ({ id, locked })),
        });
        for (const item of input.items) {
          const currentlyLocked = currentById.get(item.id) ?? Boolean(item.displayLocked);
          const nextLocked = !currentlyLocked;
          const r = await ctx.cgi.callShark('ncf', 'cgi_farm_set_lock', {
            crop: `${item.id}:${nextLocked ? 1 : 2}`,
            uin: ctx.qq,
          });
          if (r.authExpired) {
            ctx.onAuthExpired(r.message);
            return { message: '授权已过期', changes };
          }
          const code = rec(r.data).ecode;
          if (r.ok && (code === 0 || code === '0')) {
            currentById.set(item.id, nextLocked);
            recordStorageSnapshot(accountId, { crops: [{ id: item.id, locked: nextLocked }] });
            changes.push({ ...item, locked: nextLocked });
            if (nextLocked) lockedCount++;
            else unlockedCount++;
          }
        }
        return { message: `批选作物锁态已更新（锁定 ${lockedCount} / 解锁 ${unlockedCount}）`, changes };
      }
      if (tab === 'fish') {
        const rep = await ctx.cgi.callShark('ncf', 'cgi_fish_user_rep', {});
        if (rep.authExpired) {
          ctx.onAuthExpired(rep.message);
          return { message: '授权已过期', changes };
        }
        const rows = Array.isArray(rep.data) ? (rep.data as Array<Record<string, unknown>>) : [];
        const currentById = new Map<number, boolean>();
        for (const row of rows) {
          const fid = num(row.fid);
          if (fid > 0) currentById.set(fid, num(row.lock) === 1);
        }
        recordStorageSnapshot(accountId, {
          fish: [...currentById.entries()].map(([id, locked]) => ({ id, locked })),
        });
        for (const item of input.items) {
          const currentlyLocked = currentById.get(item.id) ?? Boolean(item.displayLocked);
          const nextLocked = !currentlyLocked;
          const r = await ctx.cgi.callShark('ncf', 'cgi_fish_rep_lock', {
            flag: nextLocked ? 'lock' : 'unlock',
            fId: item.id,
          });
          if (r.authExpired) {
            ctx.onAuthExpired(r.message);
            return { message: '授权已过期', changes };
          }
          const code = rec(r.data).code;
          if (r.ok && (code === 1 || code === '1')) {
            currentById.set(item.id, nextLocked);
            recordStorageSnapshot(accountId, { fish: [{ id: item.id, locked: nextLocked }] });
            changes.push({ ...item, locked: nextLocked });
            if (nextLocked) lockedCount++;
            else unlockedCount++;
          }
        }
        return { message: `批选成鱼锁态已更新（锁定 ${lockedCount} / 解锁 ${unlockedCount}）`, changes };
      }
      // product (ranch) batch lock
      for (const item of input.items) {
        const nextLocked = !Boolean(item.displayLocked);
        const r = await ctx.cgi.callShark('mc', 'cgi_pasture_lock_product', {
          cId: item.id,
          lock: nextLocked ? 1 : 0,
        });
        if (r.authExpired) {
          ctx.onAuthExpired(r.message);
          return { message: '授权已过期', changes };
        }
        if (r.ok && (rec(r.data).ecode === 0 || rec(r.data).code === 1)) {
          changes.push({ ...item, locked: nextLocked });
          if (nextLocked) lockedCount++;
          else unlockedCount++;
        }
      }
      return { message: `批选产物锁态已更新（锁定 ${lockedCount} / 解锁 ${unlockedCount}）`, changes };
    }

    // Single item lock/unlock
    const { itemId, lock } = input;
    if (!Number.isSafeInteger(itemId) || itemId <= 0) {
      return { message: '无效的物品编号' };
    }
    if (tab === 'fish') {
      const r = await ctx.cgi.callShark('ncf', 'cgi_fish_rep_lock', {
        flag: lock ? 'lock' : 'unlock',
        fId: itemId,
      });
      if (r.authExpired) {
        ctx.onAuthExpired(r.message);
        return { message: '授权已过期' };
      }
      const ok = r.ok && (rec(r.data).code === 1 || rec(r.data).code === '1');
      if (ok) recordStorageSnapshot(accountId, { fish: [{ id: itemId, locked: lock }] });
      return { message: ok ? `成鱼 #${itemId} 已${lock ? '锁定' : '解锁'}` : String(rec(r.data).direction || r.message || '操作失败') };
    }
    const r = await ctx.cgi.callShark('ncf', 'cgi_farm_set_lock', {
      crop: `${itemId}:${lock ? 1 : 2}`,
      uin: ctx.qq,
    });
    if (r.authExpired) {
      ctx.onAuthExpired(r.message);
      return { message: '授权已过期' };
    }
    const ok = r.ok && (rec(r.data).ecode === 0 || rec(r.data).ecode === '0');
    if (ok) recordStorageSnapshot(accountId, { crops: [{ id: itemId, locked: lock }] });
    return { message: ok ? `物品 #${itemId} 已${lock ? '锁定' : '解锁'}` : String(rec(r.data).direction || r.message || '操作失败') };
  });
}
