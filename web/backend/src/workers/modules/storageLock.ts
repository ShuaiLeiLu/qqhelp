/**
 * 原生模块：农场仓库作物果实与成鱼分类锁定/解锁（逆向还原自 农场仓库作物果实锁定、解锁[朝暮夕阳]@5.0）
 * 严格忠实原协议与 9 大分类 ID 表：
 *  - 周四 14 点前自动跳过（手动执行可跳过此时间限制）
 *  - {!nc}cgi_farm_seedhb { act: '9' } → seedList[].id（本期节气作物）
 *  - {!nc}cgi_farm_getusercrop { f: 1 } → crop[]（cId / cName / isLock / level / price）
 *  - {!ncf}cgi_fish_user_rep {} → 成鱼列表（fid / lock）
 *  - {!ncf}cgi_farm_set_lock { crop: `${fruitId}:${1|2}`, uin }（1=锁定 / 2=解锁，ecode===0 成功）
 *  - {!ncf}cgi_fish_rep_lock { flag: 'lock'|'unlock', fId }（code===1 成功）
 */
import type { NativeModuleContext } from '../nativeSubsystems.js';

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
  cId: number;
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

/** 1:1 执行农场仓库 9 大分类 + 自定义 ID 的作物果实与成鱼锁定/解锁 */
export async function runStorageFruitLock(
  ctx: NativeModuleContext,
  opts: { manual?: boolean; forceLockJieqi?: boolean } = {},
): Promise<StorageLockResult> {
  const nowDate = new Date();
  const day = nowDate.getDay(); // 4 = Thursday
  const hour = nowDate.getHours();
  if (!opts.manual && !opts.forceLockJieqi && day === 4 && hour < 14) {
    ctx.log('farm', '[仓库锁定] 周四 14 点以后运行，时间未到，跳过自动执行');
    return { ok: true, actions: 0, locked: 0, unlocked: 0, summary: '周四14点前跳过' };
  }

  let actions = 0;
  let locked = 0;
  let unlocked = 0;

  // 1. 获取本期节气作物 id
  const rJq = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: '9' });
  actions++;
  if (rJq.authExpired) {
    ctx.onAuthExpired(rJq.message);
    return { ok: false, authExpired: true, actions, locked, unlocked, summary: '授权已过期' };
  }
  const jqIds: number[] = [];
  const djq = rec(rJq.data);
  if (num(djq.ecode) === 0 && Array.isArray(djq.seedList)) {
    for (const s of djq.seedList) {
      const id = num(rec(s).id);
      if (id > 0) jqIds.push(id);
    }
  }

  // 2. 查看仓库作物
  const rCk = await ctx.cgi.callShark('nc', 'cgi_farm_getusercrop', { f: 1 });
  actions++;
  if (rCk.authExpired) {
    ctx.onAuthExpired(rCk.message);
    return { ok: false, authExpired: true, actions, locked, unlocked, summary: '授权已过期' };
  }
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
    if (!cId || !cName) continue;
    const item: CropItem = { cId, name: cName, isLock };

    if (FOOD_FEST_CROP_IDS.includes(cId)) { cat1.push(item); specialCropIds.add(cId); }
    if (jqIds.includes(cId)) { cat2.push(item); specialCropIds.add(cId); }
    if (!jqIds.includes(cId) && cName.includes('-') && level === 0 && price === 1000) {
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
    if (!cId || !cName || specialCropIds.has(cId)) continue;
    cat7Crops.push({ cId, name: cName, isLock: num(rep.isLock) });
  }

  // 3. 查看仓库成鱼
  const rFish = await ctx.cgi.callShark('ncf', 'cgi_fish_user_rep', {});
  actions++;
  if (rFish.authExpired) {
    ctx.onAuthExpired(rFish.message);
    return { ok: false, authExpired: true, actions, locked, unlocked, summary: '授权已过期' };
  }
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

  const setCropLock = async (item: CropItem, target: 1 | 2): Promise<boolean> => {
    if (item.isLock === target) return true;
    const r = await ctx.cgi.callShark('ncf', 'cgi_farm_set_lock', {
      crop: `${item.cId}:${target}`,
      uin: ctx.qq,
    });
    actions++;
    if (r.authExpired) {
      ctx.onAuthExpired(r.message);
      return false;
    }
    if (num(rec(r.data).ecode) === 0) {
      item.isLock = target;
      if (target === 1) locked++;
      else unlocked++;
    }
    await sleep(200);
    return true;
  };

  const setFishLock = async (item: FishItem, lock: boolean): Promise<boolean> => {
    if ((lock && item.isLock === 1) || (!lock && item.isLock === 0)) return true;
    const r = await ctx.cgi.callShark('ncf', 'cgi_fish_rep_lock', {
      flag: lock ? 'lock' : 'unlock',
      fId: item.fid,
    });
    actions++;
    if (r.authExpired) {
      ctx.onAuthExpired(r.message);
      return false;
    }
    if (num(rec(r.data).code) === 1 || r.ok) {
      item.isLock = lock ? 1 : 0;
      if (lock) locked++;
      else unlocked++;
    }
    await sleep(200);
    return true;
  };

  const f = ctx.farm;
  const isLock1 = num(f.storageLockFoodFest);
  const isLock2 = opts.forceLockJieqi ? 1 : num(f.storageLockJieqiCurr) || (f.autoLockJieqiCrop ? 1 : 0);
  const isLock3 = num(f.storageLockJieqiPast);
  const isLock4 = num(f.storageLockPlaneOrder);
  const isLock5 = num(f.storageLockXiaotan);
  const isLock6 = num(f.storageLockWorkshop);
  const isLock8 = num(f.storageLockOrderHouse);
  const isLock9 = num(f.storageLockGrass);
  const isLock7 = num(f.storageLockOtherUnlock);

  const runCropCategory = async (items: CropItem[], mode: number): Promise<boolean> => {
    if (mode !== 1 && mode !== 2) return true;
    for (const it of items) {
      if (!(await setCropLock(it, mode as 1 | 2))) return false;
    }
    return true;
  };

  if (!(await runCropCategory(cat1, isLock1))) return { ok: false, authExpired: true, actions, locked, unlocked, summary: '授权已过期' };
  if (!(await runCropCategory(cat2, isLock2))) return { ok: false, authExpired: true, actions, locked, unlocked, summary: '授权已过期' };
  if (isLock3 === 2 && !(await runCropCategory(cat3, 2))) return { ok: false, authExpired: true, actions, locked, unlocked, summary: '授权已过期' };
  if (!(await runCropCategory(cat4, isLock4))) return { ok: false, authExpired: true, actions, locked, unlocked, summary: '授权已过期' };
  if (!(await runCropCategory(cat5, isLock5))) return { ok: false, authExpired: true, actions, locked, unlocked, summary: '授权已过期' };
  if (!(await runCropCategory(cat6, isLock6))) return { ok: false, authExpired: true, actions, locked, unlocked, summary: '授权已过期' };

  if (isLock8 === 1 || isLock8 === 2) {
    if (!(await runCropCategory(cat8, isLock8))) return { ok: false, authExpired: true, actions, locked, unlocked, summary: '授权已过期' };
    for (const fi of cat8Fish) {
      if (!(await setFishLock(fi, isLock8 === 1))) return { ok: false, authExpired: true, actions, locked, unlocked, summary: '授权已过期' };
    }
  }

  if (!(await runCropCategory(cat9, isLock9))) return { ok: false, authExpired: true, actions, locked, unlocked, summary: '授权已过期' };

  // 特殊情况以外解锁：2=果实+成鱼，3=仅果实，4=仅成鱼
  if (isLock7 === 2 || isLock7 === 3) {
    if (!(await runCropCategory(cat7Crops, 2))) return { ok: false, authExpired: true, actions, locked, unlocked, summary: '授权已过期' };
  }
  if (isLock7 === 2 || isLock7 === 4) {
    for (const fi of cat7Fish) {
      if (!(await setFishLock(fi, false))) return { ok: false, authExpired: true, actions, locked, unlocked, summary: '授权已过期' };
    }
  }

  // 自定义额外锁定 ID
  for (const cid of parseIdList(f.autoLockCropIds)) {
    const found = rawCrops.find((x) => num(x.cId) === cid);
    const it: CropItem = { cId: cid, name: String(found?.cName || `作物#${cid}`), isLock: num(found?.isLock) };
    if (!(await setCropLock(it, 1))) return { ok: false, authExpired: true, actions, locked, unlocked, summary: '授权已过期' };
  }
  for (const fid of parseIdList(f.autoLockFishIds)) {
    const found = rawFish.find((x) => num(x.fid) === fid);
    const fi: FishItem = { fid, name: ORDER_HOUSE_FISH_NAMES[fid] || `成鱼#${fid}`, isLock: num(found?.lock) };
    if (!(await setFishLock(fi, true))) return { ok: false, authExpired: true, actions, locked, unlocked, summary: '授权已过期' };
  }

  ctx.noteAction('仓库锁解');
  const summary = `锁定 ${locked} 项 · 解锁 ${unlocked} 项（本期节气 ${jqIds.length} 种）`;
  ctx.log('farm', `[仓库锁定] ${summary}`);
  return { ok: true, actions, locked, unlocked, summary };
}
