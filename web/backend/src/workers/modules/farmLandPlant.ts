/**
 * 原生模块：农场土地规则种植、施肥、节气领买与手套收获（逆向还原自 农场土地种植[戒]@1.6.3，仅保留纯官方 *.qq.com CGI）
 * 严格忠实原协议与算法：
 *  - {!nc}cgi_farm_index { act: 'run', mod: 'user', v_client: 1 }（全部普通菜地 farmlandStatus）
 *  - {!nc}cgi_farm_plant { act: 'harvest'|'scarify'|'planting'|'fertilize', mod: 'farmlandstatus', place, cId?, tId? }
 *  - {!nc}cgi_farm_opt { mod: 'farmlandstatus', act: 'clearWeed'|'spraying'|'water', place, uIdx, uinY, ownerId }
 *  - {!ncf}cgi_farm_getuserseed { act: 'getUserSeed', mod: 'repertory' } & {!ncf}cgi_farm_buyseed { act: 'buySeed', cId, number: 1 }
 *  - {!nc}cgi_farm_seedhb { act: 9(查本期节气)|11(节气商店)|12(购买节气种子 id, num:1, platform:14) }
 *  - {!nc}cgi_farm_virtualtool_exchange { id, uinY, uIdx }（使用手套道具）
 *  - {!nc}cgi_farm_order_index { queryData: 1 } & {!nc}cgi_farm_getusercrop { f: '1' }（缺果优先补种）
 *  - {!ncf}cgi_farm_reclaimpay { mod: 'user', act: 'reclaim', uinY, uIdx }（开垦土地）
 */
import type { NativeModuleContext } from '../nativeSubsystems.js';

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));
const rec = (v: unknown): Record<string, unknown> =>
  v && typeof v === 'object' ? (v as Record<string, unknown>) : {};
const num = (v: unknown, def = 0): number => {
  const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
  return Number.isFinite(n) ? n : def;
};
const arr = (v: unknown): Array<Record<string, unknown>> =>
  Array.isArray(v) ? v.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object')) : [];

export interface LandPlantRule {
  lands: number[]; // 1-based land indices
  target: string; // cropId string or #1/#2/#3 (jieqi index)
}

/** 解析逐地种植规则字符串（支持 `1-6=8|7-10=#1` 或 `1,2,3:6085`） */
export function parseLandPlantRules(raw: string): LandPlantRule[] {
  const out: LandPlantRule[] = [];
  const segs = String(raw || '')
    .split(/[|;；\n]+/)
    .map((s) => s.trim())
    .filter(Boolean);
  for (const seg of segs) {
    const m = seg.match(/^([0-9,\-\s]+)\s*[=:]\s*(#?\d+)$/);
    if (!m) continue;
    const lands: number[] = [];
    for (const tok of m[1].split(/[,\s]+/).filter(Boolean)) {
      const range = tok.match(/^(\d+)-(\d+)$/);
      if (range) {
        const a = parseInt(range[1], 10);
        const b = parseInt(range[2], 10);
        for (let i = Math.min(a, b); i <= Math.max(a, b); i++) lands.push(i);
      } else {
        const n = parseInt(tok, 10);
        if (n > 0) lands.push(n);
      }
    }
    if (lands.length > 0) out.push({ lands: Array.from(new Set(lands)), target: m[2] });
  }
  return out;
}

const lastFertTsByLand = new Map<string, number>();

export interface FarmLandPlantResult {
  ok: boolean;
  authExpired?: boolean;
  actions: number;
  summary: string;
}

/** 1:1 执行农场土地规则种植、除草浇水除虫、阶段/间隔施肥、节气领买、手套收获与秒熟 */
export async function runFarmLandPlantRound(ctx: NativeModuleContext): Promise<FarmLandPlantResult> {
  const f = ctx.farm;
  const uIdx = ctx.uId || ctx.qq;
  const acctKey = uIdx;
  let actions = 0;
  const notes: string[] = [];

  // 1. 拉取菜地主信息
  const rIdx = await ctx.cgi.callShark('nc', 'cgi_farm_index', { act: 'run', mod: 'user', v_client: 1 });
  actions++;
  if (rIdx.authExpired) {
    ctx.onAuthExpired(rIdx.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  const lands = arr(rec(rIdx.data).farmlandStatus);
  if (lands.length === 0) {
    return { ok: true, actions, summary: '未获取到农田土地列表' };
  }

  // 2. 拉取本期节气种子 ID（用于 #1/#2/#3 规则及自动领买节气种子）
  const jqSeedIds: number[] = [];
  const rJq = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 9, uinY: ctx.qq, uIdx });
  actions++;
  if (!rJq.authExpired && num(rec(rJq.data).ecode, 1) === 0 && Array.isArray(rec(rJq.data).seedList)) {
    for (const s of rec(rJq.data).seedList as Array<Record<string, unknown>>) {
      const id = num(s.id);
      if (id > 0) jqSeedIds.push(id);
    }
  }

  // 2.1 自动购买本期节气种子（若开启且低于限购）
  if (f.farmLandPurchaseJieqi && jqSeedIds.length > 0) {
    const rShop = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', { act: 11, uinY: ctx.qq, uIdx });
    actions++;
    const items = arr(rec(rShop.data).list ?? rec(rShop.data).shop);
    const limit = Math.max(1, num(f.farmLandPurchaseJieqiLimit, 1));
    let boughtJq = 0;
    for (const it of items.slice(0, limit)) {
      const itemId = num(it.itemId ?? it.id);
      if (!itemId) continue;
      const rBuy = await ctx.cgi.callShark('nc', 'cgi_farm_seedhb', {
        act: 12,
        id: itemId,
        num: 1,
        platform: 14,
      });
      actions++;
      if (num(rec(rBuy.data).ecode, 1) === 0) boughtJq++;
      await sleep(180);
    }
    if (boughtJq > 0) notes.push(`购节气种×${boughtJq}`);
  }

  // 3. 拉取背包种子 & 订单缺果表（若启用 priorityMissingFruit）
  const rBag = await ctx.cgi.callShark('ncf', 'cgi_farm_getuserseed', { act: 'getUserSeed', mod: 'repertory' });
  actions++;
  if (rBag.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  const seedStock = new Map<number, number>();
  for (const s of arr(Array.isArray(rBag.data) ? rBag.data : rec(rBag.data).seeds ?? rec(rBag.data).list)) {
    const cid = num(s.cId ?? s.id);
    const amt = num(s.amount ?? s.num);
    if (cid > 0) seedStock.set(cid, amt);
  }

  const missingOrderCrops: number[] = [];
  if (f.priorityMissingFruit) {
    const [rOrd, rCrop] = await Promise.all([
      ctx.cgi.callShark('nc', 'cgi_farm_order_index', { queryData: 1 }),
      ctx.cgi.callShark('nc', 'cgi_farm_getusercrop', { f: '1' }),
    ]);
    actions += 2;
    const cropMap = new Map<number, number>();
    for (const c of arr(rec(rCrop.data).crop)) cropMap.set(num(c.cId), num(c.amount));
    for (const od of arr(rec(rOrd.data).order ?? rec(rOrd.data).list)) {
      for (const req of arr(od.need ?? od.crops ?? od.items)) {
        const cid = num(req.cId ?? req.id);
        const need = num(req.num ?? req.count);
        if (cid > 0 && (cropMap.get(cid) || 0) < need) missingOrderCrops.push(cid);
      }
    }
  }

  // 4. 构建逐地目标作物映射
  const rules = parseLandPlantRules(f.plantingRules);
  const landTargetMap = new Map<number, number>();
  for (const rule of rules) {
    let cid = 0;
    if (rule.target.startsWith('#')) {
      const idx = parseInt(rule.target.slice(1), 10) - 1;
      cid = jqSeedIds[idx] || 0;
    } else {
      cid = parseInt(rule.target, 10) || 0;
    }
    if (cid > 0) {
      for (const lid of rule.lands) landTargetMap.set(lid, cid);
    }
  }

  // 5. 逐块土地执行：除草/除虫/浇水 → 收获（含手套激活与延迟）→ 铲除枯萎 → 按规则播种（含缺种自动买）→ 阶段/间隔施肥与秒熟
  let helped = 0;
  let harvested = 0;
  let scarified = 0;
  let planted = 0;
  let fertilized = 0;
  let gloveActivated = false;

  const gloveToolIdMap: Record<string, number> = {
    normal: 1001,
    high: 1002,
    super: 1003,
  };
  const fertToolId = num(f.farmLandFertilizeToolId, 1);
  const nowSec = Math.floor(Date.now() / 1000);
  const fertIntervalSec = Math.max(60, num(f.fertilizeInterval, 30) * 60);

  for (let i = 0; i < lands.length; i++) {
    const land = lands[i];
    const landNo = i + 1;
    const place = i;
    const status = num(land.b ?? land.cropStatus); // 6=成熟, 7=枯萎
    const cropId = num(land.a ?? land.cId);
    const isJieqi = cropId > 0 && jqSeedIds.includes(cropId);

    // 除草 (f>0) / 除虫 (g>0) / 浇水 (h===0)
    if (num(land.f) > 0) {
      await ctx.cgi.callShark('nc', 'cgi_farm_opt', {
        mod: 'farmlandstatus', act: 'clearWeed', place, uIdx, uinY: ctx.qq, ownerId: uIdx,
      });
      actions++;
      helped++;
    }
    if (num(land.g) > 0) {
      await ctx.cgi.callShark('nc', 'cgi_farm_opt', {
        mod: 'farmlandstatus', act: 'spraying', place, uIdx, uinY: ctx.qq, ownerId: uIdx,
      });
      actions++;
      helped++;
    }
    if (cropId > 0 && num(land.h, 1) === 0) {
      await ctx.cgi.callShark('nc', 'cgi_farm_opt', {
        mod: 'farmlandstatus', act: 'water', place, uIdx, uinY: ctx.qq, ownerId: uIdx,
      });
      actions++;
      helped++;
    }

    // 收获成熟作物（status === 6）
    if (cropId > 0 && status === 6) {
      const shouldUseGlove =
        f.gloveHarvestType !== 'none' &&
        (!f.gloveHarvestJieqiOnly || isJieqi) &&
        !gloveActivated;
      if (shouldUseGlove && gloveToolIdMap[f.gloveHarvestType]) {
        await ctx.cgi.callShark('nc', 'cgi_farm_virtualtool_exchange', {
          id: gloveToolIdMap[f.gloveHarvestType],
          uinY: ctx.qq,
          uIdx,
        });
        actions++;
        gloveActivated = true;
        notes.push(`手套(${f.gloveHarvestType})✓`);
      }
      const rH = await ctx.cgi.callShark('nc', 'cgi_farm_plant', {
        act: 'harvest',
        mod: 'farmlandstatus',
        place,
      });
      actions++;
      if (rH.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      if (num(rec(rH.data).ecode, 1) === 0 || num(rec(rH.data).code) === 1) harvested++;
      await sleep(160);
    }

    // 铲除枯萎 (status === 7)
    if (status === 7) {
      const rSc = await ctx.cgi.callShark('nc', 'cgi_farm_plant', {
        act: 'scarify',
        mod: 'farmlandstatus',
        place,
      });
      actions++;
      if (rSc.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      if (num(rec(rSc.data).ecode, 1) === 0 || num(rec(rSc.data).code) === 1) scarified++;
      await sleep(160);
    }

    // 空地按逐地规则或缺果优先播种
    if (cropId === 0 || status === 7) {
      const targetCid = landTargetMap.get(landNo) || missingOrderCrops[0] || 0;
      if (targetCid > 0) {
        let stock = seedStock.get(targetCid) || 0;
        if (stock <= 0 && f.autoBuySeeds) {
          const rBuy = await ctx.cgi.callShark('ncf', 'cgi_farm_buyseed', {
            act: 'buySeed',
            cId: targetCid,
            number: 1,
          });
          actions++;
          if (num(rec(rBuy.data).ecode, 1) === 0 || num(rec(rBuy.data).code) === 1) stock = 1;
        }
        if (stock > 0) {
          const rPl = await ctx.cgi.callShark('nc', 'cgi_farm_plant', {
            act: 'planting',
            mod: 'farmlandstatus',
            cId: targetCid,
            place,
          });
          actions++;
          if (rPl.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          if (num(rec(rPl.data).ecode, 1) === 0 || num(rec(rPl.data).code) === 1) {
            planted++;
            seedStock.set(targetCid, Math.max(0, stock - 1));
          }
          await sleep(160);
        }
      }
    }

    // 生长中作物：按阶段或按时间间隔施肥 / 节气秒熟
    if (cropId > 0 && status >= 1 && status < 6) {
      const isSecondSeason = num(land.j) >= 1;
      const shouldInstant = (f.instantCookedJieqi && isJieqi) || (f.instantCookedSecondSeason && isSecondSeason);
      const landKey = `${acctKey}:${landNo}`;
      const lastTs = lastFertTsByLand.get(landKey) || 0;
      const dueByInterval = f.fertilizeMode === 'time' && nowSec - lastTs >= fertIntervalSec;
      const dueByStage = f.fertilizeMode === 'stage' && num(land.p) === 0;
      if (shouldInstant || dueByInterval || dueByStage) {
        const rFt = await ctx.cgi.callShark('nc', 'cgi_farm_plant', {
          act: 'fertilize',
          mod: 'farmlandstatus',
          place,
          tId: shouldInstant ? 7 : fertToolId,
        });
        actions++;
        if (num(rec(rFt.data).ecode, 1) === 0 || num(rec(rFt.data).code) === 1) {
          fertilized++;
          lastFertTsByLand.set(landKey, nowSec);
        }
        await sleep(160);
      }
    }
  }

  // 6. 自动开垦土地
  if (f.openLand) {
    const rRec = await ctx.cgi.callShark('ncf', 'cgi_farm_reclaimpay', {
      mod: 'user',
      act: 'reclaim',
      uinY: ctx.qq,
      uIdx,
    });
    actions++;
    if (num(rec(rRec.data).ecode, 1) === 0) notes.push('开垦新地✓');
  }

  if (helped) notes.push(`照料×${helped}`);
  if (harvested) notes.push(`收×${harvested}`);
  if (scarified) notes.push(`铲×${scarified}`);
  if (planted) notes.push(`种×${planted}`);
  if (fertilized) notes.push(`肥×${fertilized}`);

  ctx.noteAction('菜地规则种植');
  const summary = notes.length ? notes.join(' · ') : `已巡检 ${lands.length} 块农田`;
  ctx.log('farm', `[农场土地种植] ${summary}`);
  return { ok: true, actions, summary };
}
