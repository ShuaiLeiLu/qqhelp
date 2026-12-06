/**
 * 19/25 农场助手[毛巴马]@0.7.5 — 1:1 逆向原生融合模块
 *
 * 完整覆盖（全部走官方 *.qq.com CGI）：
 * 1. 农场日常增强：
 *    - 农场评级每日领奖：{!nc}cgi_farm_judge_score_index + cgi_farm_judge_score_draw
 *    - 营养液任务（红/黄 30-bit 位掩码）与免费购买：{!nc}query?act=1067001 + exchange?act=1067002/1067003
 *    - 每日金币兑换点券：{!nc}cgi_farm_money_coupon_change { chgid }
 *    - VIP 免费领满普通化肥：{!ncf}cgi_farm_tool_vip { itemId: 1, itemNum, buytype: 1 }
 *    - 点券购买高速化肥礼包：{!ncf}cgi_farm_gettools + cgi_farm_buy_tools
 * 2. 土地开垦与六阶升级（红/黑/金/紫晶/蓝晶/黑晶）+ 牧草刷经验（GRASS_SEED_ID=40）+ VIP 土地种植/收获/铲除/施肥
 * 3. VIP 花园迷人藤全自动（精确升级公式 getLvUpNeed / 等效 V 币计算 / 自动展示 / 收获 / 播种 / 药水 / 卖藤）
 * 4. 好友农场三模式扫描交互（除虫 / 除草 / 浇水）
 * 5. 小仙系统（小仙女 92001 / 土地公 92002 / 财神爷 92003 / 仙皇 92004）：供奉好友、功德簿收金币、推荐加小仙好友、刷小仙
 * 6. 节气向日葵积分奖励 / 阳光兑换道具 / 技能升级：{!nc}cgi_farm_seedhb (act=18 / act=5 / act=7)
 */

import type { NativeModuleContext } from '../nativeSubsystems.js';

export interface FarmHelperResult {
  actions: number;
  summary: string;
  authExpired?: boolean;
}

function callUrl(
  ctx: NativeModuleContext,
  url: string,
  params: Record<string, string | number | boolean | undefined> = {},
) {
  const m = url.match(/^\{!(ncf|nc|mc)\}(.+)$/);
  const realm = (m ? m[1] : 'nc') as 'nc' | 'mc' | 'ncf';
  const path = m ? m[2] : url;
  const clean: Record<string, string | number> = {};
  for (const [k, v] of Object.entries(params)) {
    if (v === undefined) continue;
    clean[k] = typeof v === 'boolean' ? (v ? 1 : 0) : v;
  }
  return ctx.cgi.callShark(realm, path, clean);
}

const GRASS_SEED_ID = 40;

const IMMORTAL_ID_MAP: Record<string, number> = {
  '1': 92001,
  '2': 92002,
  '3': 92003,
  '4': 92004,
  小仙女: 92001,
  土地公: 92002,
  财神爷: 92003,
  仙皇: 92004,
};

const IMMORTAL_NAME_MAP: Record<number, string> = {
  92001: '小仙女',
  92002: '土地公',
  92003: '财神爷',
  92004: '仙皇',
};

const RED_TASK_TARGETS: Record<number, number> = {
  1: 1, 2: 1, 3: 1, 4: 1, 5: 1, 6: 1, 7: 1, 8: 1,
};
const YELLOW_TASK_TARGETS: Record<number, number> = {
  1: 1, 2: 1, 3: 1, 4: 1, 5: 1, 6: 1, 7: 1, 8: 1,
};

const DEFAULT_LAND_TOOLS = [
  { itemid: 1, name: '红色土地药水', price: 200, type: 121 },
  { itemid: 2, name: '蓝色土地药水', price: 200, type: 121 },
  { itemid: 3, name: '紫色土地药水', price: 200, type: 121 },
];

const DEFAULT_LEAF_TOOLS = [
  { itemid: 24, name: '花叶药水', price: 200, type: 124 },
  { itemid: 25, name: '紫叶药水', price: 200, type: 124 },
  { itemid: 26, name: '金叶药水', price: 200, type: 126 },
];

function num(v: unknown, def = 0): number {
  const n = Number(v);
  return Number.isFinite(n) ? n : def;
}

function arr<T = any>(v: unknown): T[] {
  return Array.isArray(v) ? (v as T[]) : [];
}

function todayStr(): string {
  const d = new Date();
  const y = d.getFullYear();
  const m = String(d.getMonth() + 1).padStart(2, '0');
  const day = String(d.getDate()).padStart(2, '0');
  return `${y}-${m}-${day}`;
}

function dateStrFromTs(tsSec: number): string {
  if (!tsSec) return '';
  const d = new Date(tsSec * 1000);
  const y = d.getFullYear();
  const m = String(d.getMonth() + 1).padStart(2, '0');
  const day = String(d.getDate()).padStart(2, '0');
  return `${y}-${m}-${day}`;
}

function parseUinList(raw: string): number[] {
  if (!raw) return [];
  const out: number[] = [];
  for (const s of raw.replace(/^\D*|\D*$/g, '').split(/\D+/).filter(Boolean)) {
    const n = Number(s);
    if (Number.isFinite(n) && n > 0 && !out.includes(n)) out.push(n);
  }
  return out;
}

function gardenLvUpNeed(lv: number): number {
  if (lv >= 50) return Math.ceil(10 * Math.pow(lv, 2) + 68000) * 2;
  if (lv >= 15) return Math.ceil(0.7 * Math.pow(lv, 3) + 500) * 2;
  return Math.ceil(0.7 * Math.pow(lv, 3) + 500);
}

/**
 * 1. 农场日常增强：评级领奖 / 营养液任务与免费购买 / 金币换点券 / VIP 领肥 / 点券买高速肥 / 土地开垦与升级 / 牧草刷经验 / VIP 普通土地
 */
export async function runFarmHelperDaily(ctx: NativeModuleContext): Promise<FarmHelperResult> {
  let actions = 0;
  let authExpired = false;
  const notes: string[] = [];
  const today = todayStr();

  // 1) 农场评级每日领奖
  if (ctx.farm.farmJudgeScore) {
    const idx = await callUrl(ctx, '{!nc}cgi_farm_judge_score_index', {});
    if (idx.authExpired) return { actions, summary: '登录态失效', authExpired: true };
    const d = (idx.data ?? {}) as Record<string, any>;
    if (num(d.ecode, -1) === 0) {
      const drawTs = num(d.draw);
      if (drawTs === 0 || dateStrFromTs(drawTs) < today) {
        const dr = await callUrl(ctx, '{!nc}cgi_farm_judge_score_draw', {});
        if (dr.authExpired) authExpired = true;
        if (num((dr.data as any)?.ecode, -1) === 0) {
          actions++;
          notes.push('评级领奖成功');
        }
      }
    }
  }

  // 2) 营养液任务 & 免费购买
  if (ctx.farm.yingyangyeTask || ctx.farm.yingyangyeFreeBuy) {
    const q = await callUrl(ctx, '{!nc}query', { act: 1067001 });
    if (q.authExpired) return { actions, summary: '登录态失效', authExpired: true };
    const yd = (q.data ?? {}) as Record<string, any>;
    if (num(yd.ecode, -1) === 0) {
      const drawLimit = num(yd.draw_limit);
      const finbit = ('00000000000000000000000000000000' + drawLimit.toString(2))
        .slice(-30)
        .split('')
        .reverse();

      if (ctx.farm.yingyangyeTask) {
        let claimed = 0;
        for (const item of arr<any>(yd.red_task_status)) {
          const tid = num(item.taskid);
          const done = num(item.compeleted_num ?? item.completed_num);
          const target = num(item.need_num ?? item.target_num, RED_TASK_TARGETS[tid] ?? 1);
          if (tid > 0 && finbit[tid - 1] === '0' && done >= target) {
            const ex = await callUrl(ctx, '{!nc}exchange', { act: 1067002, id: tid, type: 1 });
            if (num((ex.data as any)?.ecode, -1) === 0) {
              claimed++;
              actions++;
            }
          }
        }
        for (const item of arr<any>(yd.huang_task_status)) {
          const tid = num(item.taskid);
          const done = num(item.compeleted_num ?? item.completed_num);
          const target = num(item.need_num ?? item.target_num, YELLOW_TASK_TARGETS[tid] ?? 1);
          if (tid > 0 && finbit[15 + tid - 1] === '0' && done >= target) {
            const ex = await callUrl(ctx, '{!nc}exchange', { act: 1067002, id: tid, type: 2 });
            if (num((ex.data as any)?.ecode, -1) === 0) {
              claimed++;
              actions++;
            }
          }
        }
        if (claimed > 0) notes.push(`营养液任务x${claimed}`);
      }

      if (ctx.farm.yingyangyeFreeBuy && num(yd.ex_times) === 0) {
        const fb = await callUrl(ctx, '{!nc}exchange', { act: 1067003 });
        if (num((fb.data as any)?.ecode, -1) === 0) {
          actions++;
          notes.push('免费营养液+1');
        }
      }
    }
  }

  // 3) 每日金币兑换点券
  const chgRaw = String(ctx.farm.moneyCouponChange || '').trim();
  if (chgRaw) {
    const parts = chgRaw.split(',').map((s) => Number(s.trim()));
    const chgid = parts[0];
    if (Number.isFinite(chgid) && chgid > 0) {
      const r = await callUrl(ctx, '{!nc}cgi_farm_money_coupon_change', { chgid });
      if (num((r.data as any)?.ecode, -1) === 0) {
        actions++;
        notes.push(`金币换点券+${num((r.data as any)?.add_coupon)}`);
      }
    }
  }

  // 4) VIP 免费领满普通化肥 & 点券购高速化肥
  if (ctx.farm.vipBuyFertilizer || ctx.farm.couponBuyFertilizerMin > 0) {
    const toolsRes = await callUrl(ctx, '{!ncf}cgi_farm_gettools', { mod: 'usertool', act: 'getTools', buyway: 0 });
    const toolsList = arr<any>(Array.isArray(toolsRes.data) ? toolsRes.data : (toolsRes.data as any)?.tools);
    if (ctx.farm.vipBuyFertilizer) {
      const normalFert = toolsList.find((t) => num(t.tId ?? t.id) === 1);
      const curAmt = num(normalFert?.amount ?? normalFert?.num);
      const needTotal = Math.max(0, 99999 - curAmt);
      if (needTotal > 0) {
        let bought = 0;
        const chunks = Math.min(20, Math.floor(needTotal / 999));
        for (let i = 0; i < chunks; i++) {
          const br = await callUrl(ctx, '{!ncf}cgi_farm_tool_vip', { itemId: 1, itemNum: 999, buytype: 1 });
          if (num((br.data as any)?.ecode, -1) !== 0) break;
          bought += 999;
          actions++;
        }
        const rem = needTotal % 999;
        if (rem > 0 && bought < needTotal) {
          const br = await callUrl(ctx, '{!ncf}cgi_farm_tool_vip', { itemId: 1, itemNum: rem, buytype: 1 });
          if (num((br.data as any)?.ecode, -1) === 0) {
            bought += rem;
            actions++;
          }
        }
        if (bought > 0) notes.push(`VIP领普肥+${bought}`);
      }
    }

    if (ctx.farm.couponBuyFertilizerMin > 0) {
      const fastFert = toolsList.find((t) => num(t.tId ?? t.id) === 2);
      const curFast = num(fastFert?.amount ?? fastFert?.num);
      if (curFast < ctx.farm.couponBuyFertilizerMin) {
        const shopRes = await callUrl(ctx, '{!ncf}cgi_farm_gettools', { mod: 'usertool', act: 'getTools', buyway: 1 });
        const shopItems = arr<any>(shopRes.data);
        const pack = shopItems.find((a) => String(a.tName || '') === '高速化肥礼包');
        if (pack) {
          const buy = await callUrl(ctx, '{!ncf}cgi_farm_buy_tools', { type: pack.type, tId: pack.tId, number: 1 });
          if (num((buy.data as any)?.ecode, -1) === 0) {
            actions++;
            notes.push('点券购高速肥+30');
          }
        }
      }
    }
  }

  // 5) 土地开垦 & 红/黑/金/紫晶/蓝晶/黑晶升级
  const upgradeList = arr<string>(ctx.farm.farmUpgradeLands).map((v) => Number(v));
  if (upgradeList.length > 0) {
    const upEndpoints: Array<{ flag: number; url: string; landParam?: string; label: string }> = [
      { flag: 99, url: '{!ncf}cgi_farm_reclaimpay', label: '开垦' },
      { flag: 1, url: '{!ncf}cgi_farm_upgrade', label: '红土' },
      { flag: 2, url: '{!ncf}cgi_farm_upgrade_black', label: '黑土' },
      { flag: 4, url: '{!ncf}cgi_farm_upgrade_gold_land', label: '金土' },
      { flag: 8, url: '{!ncf}cgi_farm_upgrade_zi', landParam: 'zi', label: '紫晶土' },
      { flag: 16, url: '{!ncf}cgi_farm_upgrade_lan', landParam: 'blue', label: '蓝晶土' },
      { flag: 32, url: '{!ncf}cgi_farm_upgrade_newblack', landParam: 'newblack', label: '黑晶土' },
    ];
    for (const cfg of upEndpoints) {
      if (!upgradeList.includes(cfg.flag)) continue;
      if (cfg.flag === 99) {
        const info = await callUrl(ctx, '{!ncf}cgi_farm_reclaimpay', {});
        const id = num((info.data as any)?.placeid, -1);
        if (num((info.data as any)?.ecode, -1) === 0 && id >= 0) {
          const r = await callUrl(ctx, '{!ncf}cgi_farm_reclaim', { place: id, ownerId: ctx.qq });
          if (num((r.data as any)?.ecode, -1) === 0) {
            actions++;
            notes.push(`开垦#${id + 1}`);
          }
        }
      } else {
        const info = await callUrl(ctx, cfg.url, {});
        const d = (info.data ?? {}) as Record<string, any>;
        if (num(d.ecode, -1) === 0 && d.place !== undefined) {
          const payload: Record<string, string | number | boolean | undefined> = { op: 1, place: d.place };
          if (cfg.landParam) {
            payload.land = cfg.landParam;
            payload.coupon = d.coupon ?? 0;
          } else {
            payload.money = d.money ?? 0;
          }
          const r = await callUrl(ctx, cfg.url, payload);
          if (num((r.data as any)?.ecode, -1) === 0) {
            actions++;
            notes.push(`升级${cfg.label}`);
          }
        }
      }
    }
  }

  // 6) 牧草刷经验（last_land / after_scarify，单轮上限 20 次以防阻塞主调度）
  if (ctx.farm.farmExpMode === 'last_land' || ctx.farm.farmExpMode === 'after_scarify') {
    const farmIdx = await callUrl(ctx, '{!nc}cgi_farm_index', { act: 'run', mod: 'user', v_client: 1 });
    const lands = arr<any>((farmIdx.data as any)?.farmlandStatus);
    const targetLand =
      ctx.farm.farmExpMode === 'last_land'
        ? lands[lands.length - 1]
        : lands.find((l) => num(l.a) === 0 || num(l.b) === 7);
    if (targetLand) {
      const place = lands.indexOf(targetLand);
      if (num(targetLand.a) > 0) {
        await callUrl(ctx, '{!nc}cgi_farm_plant', { mode: 'farmlandstatus', act: 'scarify', place, ownerId: ctx.qq });
      }
      let expGained = 0;
      let rounds = 0;
      for (let i = 0; i < 20; i++) {
        let plant = await callUrl(ctx, '{!nc}cgi_farm_plant', { mode: 'farmlandstatus', act: 'planting', place, cId: GRASS_SEED_ID, ownerId: ctx.qq });
        if (num((plant.data as any)?.code) !== 1 && /没有|不足/.test(String((plant.data as any)?.direction || ''))) {
          const buy = await callUrl(ctx, '{!ncf}cgi_farm_buyseed', { mod: 'repertory', act: 'buySeed', cId: GRASS_SEED_ID, number: 99 });
          if (num((buy.data as any)?.ecode, -1) !== 0) break;
          plant = await callUrl(ctx, '{!nc}cgi_farm_plant', { mode: 'farmlandstatus', act: 'planting', place, cId: GRASS_SEED_ID, ownerId: ctx.qq });
        }
        const gained = num((plant.data as any)?.exp);
        if (num((plant.data as any)?.code) !== 1 || gained <= 0) {
          await callUrl(ctx, '{!nc}cgi_farm_plant', { mode: 'farmlandstatus', act: 'scarify', place, ownerId: ctx.qq });
          break;
        }
        expGained += gained;
        rounds++;
        actions++;
        const sc = await callUrl(ctx, '{!nc}cgi_farm_plant', { mode: 'farmlandstatus', act: 'scarify', place, ownerId: ctx.qq });
        if (num((sc.data as any)?.code) !== 1) break;
      }
      if (rounds > 0) notes.push(`牧草刷经验x${rounds}(+${expGained})`);
    }
  }

  // 7) VIP 普通土地（收获/铲除/种植，非迷人藤 cropId !== 1）
  const vipRuleRaw = String(ctx.farm.vipLandPlantRules || '').trim();
  if (vipRuleRaw) {
    const vipRuleMap: Record<number, number[]> = {};
    for (const line of vipRuleRaw.split(/[\r\n;；]+/).map((s) => s.trim()).filter(Boolean)) {
      const [landPart, seedPart] = line.split('=');
      if (!landPart || !seedPart) continue;
      const seeds = seedPart.split(/[ ,.，]+/).map(Number).filter((n) => n > 0);
      if (landPart.includes('-')) {
        const [s, e] = landPart.split('-').map(Number);
        for (let i = Math.min(s, e); i <= Math.max(s, e); i++) vipRuleMap[i] = seeds;
      } else {
        const id = Number(landPart);
        if (id > 0) vipRuleMap[id] = seeds;
      }
    }

    const q = await callUrl(ctx, '{!nc}query', { act: '2033006' });
    const newlands = arr<any>((q.data as any)?.newland);
    let vipOps = 0;
    for (const land of newlands) {
      const landId = num(land.lanid);
      const cropId = num(land.cropId);
      const status = num(land.cropStatus);
      if (cropId === 1) continue; // 迷人藤由花园模块管理
      if (status === 6) {
        const hr = await callUrl(ctx, '{!nc}exchange', { act: '2033004', index: landId });
        if (num((hr.data as any)?.code) === 1) { vipOps++; actions++; }
      } else if (status === 7) {
        const sr = await callUrl(ctx, '{!nc}exchange', { act: '2033005', id: landId });
        if (num((sr.data as any)?.code) === 1) { vipOps++; actions++; }
      } else if (!cropId || status === 0) {
        const seeds = vipRuleMap[landId];
        if (seeds && seeds.length > 0) {
          const pr = await callUrl(ctx, '{!nc}exchange', { act: '2033002', landid: landId, crop_id: seeds[0] });
          if (num((pr.data as any)?.code) === 1) { vipOps++; actions++; }
        }
      }
    }
    if (vipOps > 0) notes.push(`VIP土地x${vipOps}`);
  }

  return {
    actions,
    summary: notes.length ? notes.join(' / ') : '农场助手日常巡检完成',
    authExpired,
  };
}

/**
 * 2. VIP 花园迷人藤全自动（1:1 还原 src/garden/logic.js + model.js）
 */
export async function runVipGardenRound(ctx: NativeModuleContext): Promise<FarmHelperResult> {
  if (!ctx.farm.vipGardenEnable) {
    return { actions: 0, summary: 'VIP花园未开启' };
  }
  let actions = 0;
  const notes: string[] = [];
  const now = Math.floor(Date.now() / 1000);

  const q1 = await callUrl(ctx, '{!nc}query', { act: '2033006' });
  if (q1.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  if (num((q1.data as any)?.ecode, -1) !== 0) {
    return { actions: 0, summary: (q1.data as any)?.direction || '获取VIP土地失败' };
  }
  const newlands = arr<any>((q1.data as any)?.newland);

  const q2 = await callUrl(ctx, '{!nc}cgi_vip_land', { act: 'index' });
  if (q2.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  const gd = (q2.data ?? {}) as Record<string, any>;
  if (num(gd.ecode, -1) !== 0) {
    return { actions: 0, summary: gd.direction || '获取花园信息失败' };
  }

  let lv = num(gd.lv);
  let vcoin = num(gd.vcoin);
  const seedlist = arr<any>(gd.seedlist);
  const toollist = arr<any>(gd.toollist);
  const gardenSlots = arr<any>(gd.garden);
  const replist = arr<any>(gd.replist);
  let lands = arr<any>(gd.land);

  const saleMaxMl = num(ctx.farm.vipGardenSaleMaxMl, 500);
  const saveAmount = num(ctx.farm.vipGardenSaveAmount, 0);
  const saveVcoin = num(ctx.farm.vipGardenSaveVcoin, 140000);
  const maxLv = num(ctx.farm.vipGardenMaxLevel, 100);
  const maxToolCount = num(ctx.farm.vipGardenMaxToolCount, 50);

  const getWarehouseVcoin = () => {
    const sellable = replist
      .filter((a) => !a.show && num(a.ml) < saleMaxMl)
      .sort((a, b) => num(b.ml) - num(a.ml));
    let sum = 0;
    for (let i = saveAmount; i < sellable.length; i++) sum += num(sellable[i].price);
    return sum;
  };
  const getLandVcoin = () => {
    let sum = 0;
    for (const nl of newlands) {
      if (num(nl.cropId)) continue;
      const l = lands.find((x) => num(x.index) === num(nl.lanid));
      if (!l || !num(l.id)) continue;
      sum += (num(l.ml) - (l.rs ? 8 : 10)) * 60;
    }
    return sum;
  };
  const effectiveVcoin = () => vcoin + getWarehouseVcoin() + getLandVcoin();

  const saleOneFromWarehouse = async (): Promise<boolean> => {
    if (!ctx.farm.vipGardenAutoSale) return false;
    const unshown = replist.filter((a) => !a.show);
    if (unshown.length - saveAmount <= 0) return false;
    let best: any = null;
    for (const rep of unshown) {
      if (num(rep.ml) < saleMaxMl && (!best || num(rep.ml) > num(best.ml))) best = rep;
    }
    if (!best) return false;
    const r = await callUrl(ctx, '{!nc}cgi_vip_land', { act: 'sale', id: String(best.no) });
    if (num((r.data as any)?.ecode, -1) === 0) {
      vcoin += num(best.price);
      const idx = replist.findIndex((x) => x.no === best.no);
      if (idx >= 0) replist.splice(idx, 1);
      actions++;
      return true;
    }
    return false;
  };

  // A) 自动展示最高魅力花藤
  if (ctx.farm.vipGardenAutoShow && gardenSlots.length > 0) {
    let minSlot: any = null;
    let minMl = Number.MAX_SAFE_INTEGER;
    for (const slot of gardenSlots) {
      if (!num(slot.id)) {
        minSlot = slot;
        minMl = 0;
        break;
      }
      const rep = replist.find((x) => num(x.no) === num(slot.id));
      const ml = num(rep?.ml);
      if (ml < minMl) {
        minMl = ml;
        minSlot = slot;
      }
    }
    if (minSlot) {
      const bestRep = replist
        .filter((x) => !x.show && num(x.ml) > minMl)
        .sort((a, b) => num(b.ml) - num(a.ml))[0];
      if (bestRep) {
        if (num(minSlot.id)) {
          await callUrl(ctx, '{!nc}cgi_vip_land', { act: 'show', id: String(minSlot.id), gid: String(minSlot.index) });
        }
        const sr = await callUrl(ctx, '{!nc}cgi_vip_land', { act: 'show', id: String(bestRep.no), gid: String(minSlot.index) });
        if (num((sr.data as any)?.ecode, -1) === 0) {
          actions++;
          notes.push(`展示${bestRep.ml}魅力`);
        }
      }
    }
  }

  // B) 收获已成熟迷人藤
  let harvested = 0;
  for (const nl of newlands) {
    if (num(nl.cropId)) continue;
    const land = lands.find((x) => num(x.index) === num(nl.lanid));
    if (land && num(land.harvest_t) > 0 && num(land.harvest_t) < now) {
      const hr = await callUrl(ctx, '{!nc}cgi_vip_land', { act: 'harvest', index: String(nl.lanid) });
      if (num((hr.data as any)?.ecode, -1) === 0) {
        harvested++;
        actions++;
        land.id = 0;
      }
    }
  }
  if (harvested > 0) notes.push(`收获x${harvested}`);

  // C) 自动播种迷人藤（遵循 smartMode: maxPlantCount = floor(effectiveVcoin / 2700) + 1）
  let planted = 0;
  const maxPlant = ctx.farm.vipGardenSmartMode ? Math.floor(effectiveVcoin() / 2700) + 1 : newlands.length;
  let curPlant = newlands.filter((nl) => {
    if (num(nl.cropId)) return false;
    const l = lands.find((x) => num(x.index) === num(nl.lanid));
    return Boolean(l && num(l.id));
  }).length;

  for (const nl of newlands) {
    if (curPlant >= maxPlant) break;
    if (num(nl.cropId)) continue;
    const l = lands.find((x) => num(x.index) === num(nl.lanid));
    if (l && num(l.id)) continue;

    let seed = seedlist.find((s) => num(s.id) === 1);
    if (!seed || num(seed.num) <= 0) {
      if (vcoin < 500) await saleOneFromWarehouse();
      if (vcoin < 500) break;
      const buy = await callUrl(ctx, '{!nc}cgi_vip_land', { act: 'buy', cid: '1', num: '1' });
      if (num((buy.data as any)?.ecode, -1) !== 0) break;
      vcoin -= 500;
      if (seed) seed.num = num(seed.num) + 1;
      else {
        seed = { id: 1, num: 1 };
        seedlist.push(seed);
      }
      actions++;
    }
    const pr = await callUrl(ctx, '{!nc}cgi_vip_land', { act: 'plant', index: String(nl.lanid), cid: '1' });
    if (num((pr.data as any)?.ecode, -1) === 0) {
      seed.num = Math.max(0, num(seed.num) - 1);
      if (Array.isArray((pr.data as any)?.land)) lands = (pr.data as any).land;
      curPlant++;
      planted++;
      actions++;
    }
  }
  if (planted > 0) notes.push(`播种x${planted}`);

  // D) 自动使用土地药水 & 花叶药水
  const useGardenTool = async (landId: number, tid: number, price: number, needCount: number): Promise<boolean> => {
    let t = toollist.find((x) => num(x.id) === tid);
    const cur = num(t?.num);
    if (cur < needCount) {
      const buyNum = Math.min(needCount - cur, Math.floor(vcoin / price));
      if (buyNum > 0) {
        const br = await callUrl(ctx, '{!nc}cgi_vip_land', { act: 'buytool', tid: String(tid), num: String(buyNum) });
        if (num((br.data as any)?.ecode, -1) === 0) {
          vcoin -= buyNum * price;
          if (t) t.num = cur + buyNum;
          else {
            t = { id: tid, num: buyNum };
            toollist.push(t);
          }
          actions++;
        }
      }
    }
    if (!t || num(t.num) <= 0) return false;
    const ur = await callUrl(ctx, '{!nc}cgi_vip_land', { act: 'rs', index: String(landId), tid: String(tid) });
    if (num((ur.data as any)?.ecode, -1) === 0) {
      t.num = Math.max(0, num(t.num) - 1);
      if (Array.isArray((ur.data as any)?.land)) lands = (ur.data as any).land;
      actions++;
      return true;
    }
    return false;
  };

  let toolOps = 0;
  for (const nl of newlands) {
    if (num(nl.cropId)) continue;
    const land = lands.find((x) => num(x.index) === num(nl.lanid));
    if (!land || !num(land.id) || num(land.ml) >= 10000) continue;
    if (!land.rs) {
      const lt = DEFAULT_LAND_TOOLS[num(nl.lanid) % DEFAULT_LAND_TOOLS.length];
      if (await useGardenTool(num(nl.lanid), lt.itemid, lt.price, 1)) toolOps++;
    }
    if (now > num(land.plant_t) + 3600 && num(land.cd) < now) {
      if (maxToolCount === 0 || num(land.sum_tool) < maxToolCount) {
        const leafId = num(ctx.farm.vipGardenLeafToolId, 24);
        const leaf =
          leafId === -2
            ? DEFAULT_LEAF_TOOLS[num(nl.lanid) % DEFAULT_LEAF_TOOLS.length]
            : DEFAULT_LEAF_TOOLS.find((x) => x.itemid === leafId) ?? DEFAULT_LEAF_TOOLS[0];
        const need = 10 - (num(land.sum_tool) % 10);
        if (await useGardenTool(num(nl.lanid), leaf.itemid, leaf.price, need)) toolOps++;
      }
    }
  }
  if (toolOps > 0) notes.push(`药水x${toolOps}`);

  // E) 自动升级花园
  if (ctx.farm.vipGardenAutoUpgrade && lv < maxLv) {
    const need = gardenLvUpNeed(lv);
    if (effectiveVcoin() >= need + saveVcoin && vcoin + getWarehouseVcoin() >= need) {
      while (vcoin < need) {
        if (!(await saleOneFromWarehouse())) break;
      }
      if (vcoin >= need) {
        const ur = await callUrl(ctx, '{!nc}cgi_vip_land', { act: 'lvup' });
        if (num((ur.data as any)?.ecode, -1) === 0) {
          lv++;
          actions++;
          notes.push(`升级至Lv.${lv}`);
        }
      }
    }
  }

  return {
    actions,
    summary: notes.length ? `花园Lv.${lv}(V币${vcoin}): ${notes.join(' / ')}` : `花园Lv.${lv}(V币${vcoin})待机`,
  };
}

/**
 * 3. 好友农场三模式扫描交互（除虫 / 除草 / 浇水，1:1 还原 src/friend-farm/logic.js + scanner.js）
 */
export async function runFriendFarmScanRound(ctx: NativeModuleContext): Promise<FarmHelperResult> {
  if (!ctx.farm.friendFarmScanEnable) {
    return { actions: 0, summary: '好友农场扫描未开启' };
  }
  const modes = arr<string>(ctx.farm.friendFarmScanModes);
  if (modes.length === 0) {
    return { actions: 0, summary: '未配置好友扫描模式' };
  }

  const flRes = await callUrl(ctx, '{!nc}cgi_farm_getFriendList', { mod: 'friend' });
  if (flRes.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
  const friends = arr<any>(flRes.data);
  if (!friends.length) return { actions: 0, summary: '无好友列表' };

  const friendMap = new Map<number, any>();
  const uins: number[] = [];
  const uids: number[] = [];
  for (const f of friends) {
    const uin = num(f.uin);
    if (!uin) continue;
    friendMap.set(uin, f);
    uins.push(uin);
    uids.push(num(f.uId));
  }

  let operableUins: number[] = [];
  if (modes.includes('operable')) {
    const stRes = await callUrl(ctx, '{!nc}cgi_farm_getstatus_filter', { cmd: 3, friend_uids: uids.join(','), friend_uins: uins.join(',') });
    const statusObj = (stRes.data as any)?.status;
    if (statusObj && typeof statusObj === 'object') {
      operableUins = Object.keys(statusObj).map(Number).filter((n) => n > 0);
    }
  }

  const scanList: any[] = [];
  const seen = new Set<number>();
  const push = (f: any) => {
    const u = num(f?.uin);
    if (!u || seen.has(u) || String(u) === ctx.qq) return;
    seen.add(u);
    scanList.push(f);
  };
  if (modes.includes('priority')) {
    for (const u of parseUinList(ctx.farm.friendFarmPriorityUins)) push(friendMap.get(u));
  }
  if (modes.includes('operable')) {
    for (const u of operableUins) push(friendMap.get(u));
  }
  if (modes.includes('all')) {
    for (const u of uins) push(friendMap.get(u));
  }

  let pest = 0;
  let weed = 0;
  let water = 0;
  let actions = 0;
  // 限单轮扫描前 30 位以控制请求频率
  for (const friend of scanList.slice(0, 30)) {
    const idx = await callUrl(ctx, '{!nc}cgi_farm_index', { act: 'run', mod: 'user', ownerId: friend.uId });
    if (idx.authExpired) return { actions, summary: '登录态失效', authExpired: true };
    const lands = arr<any>((idx.data as any)?.farmlandStatus);
    for (let i = 0; i < lands.length; i++) {
      const land = lands[i];
      if (num(land.a) <= 0) continue;
      for (let n = 0; n < num(land.g); n++) {
        const r = await callUrl(ctx, '{!nc}cgi_farm_opt', { mod: 'farmlandstatus', act: 'spraying', place: i, ownerId: friend.uId, v_client: 1 });
        if (num((r.data as any)?.code) !== 1 && !('exp' in ((r.data as any) ?? {}))) break;
        pest++;
        actions++;
      }
      for (let n = 0; n < num(land.f); n++) {
        const r = await callUrl(ctx, '{!nc}cgi_farm_opt', { mod: 'farmlandstatus', act: 'clearWeed', place: i, ownerId: friend.uId, v_client: 1 });
        if (num((r.data as any)?.code) !== 1 && !('exp' in ((r.data as any) ?? {}))) break;
        weed++;
        actions++;
      }
      if (num(land.h) === 0) {
        const r = await callUrl(ctx, '{!nc}cgi_farm_opt', { mod: 'farmlandstatus', act: 'water', place: i, ownerId: friend.uId, v_client: 1 });
        if (num((r.data as any)?.code) === 1 || 'exp' in ((r.data as any) ?? {})) {
          water++;
          actions++;
        }
      }
    }
  }

  return {
    actions,
    summary: `扫描好友${Math.min(30, scanList.length)}人: 除虫${pest} 除草${weed} 浇水${water}`,
  };
}

/**
 * 4. 小仙系统（供奉好友小仙 / 收自家功德簿 / 推荐加小仙好友 / 节气积分工具技能）
 */
export async function runXiaoxianAndJieqiExtras(ctx: NativeModuleContext): Promise<FarmHelperResult> {
  let actions = 0;
  let authExpired = false;
  const notes: string[] = [];
  const now = Math.floor(Date.now() / 1000);

  // A) 小仙系统
  if (ctx.farm.xiaoxianEnable) {
    // 1. 收取自家功德簿
    const myMoney = await callUrl(ctx, '{!nc}cgi_farm_sx_get_money', {});
    if (myMoney.authExpired) return { actions: 0, summary: '登录态失效', authExpired: true };
    if (num((myMoney.data as any)?.ecode, -1) === 0 && num((myMoney.data as any)?.money) > 0) {
      actions++;
      notes.push(`功德簿+${num((myMoney.data as any)?.money)}金币`);
    }

    // 2. 按配置顺序供奉好友小仙（小仙女 92001 / 土地公 92002 / 财神爷 92003 / 仙皇 92004）
    const targetIds = arr<string>(ctx.farm.xiaoxianTargets)
      .map((t) => IMMORTAL_ID_MAP[String(t)] ?? 0)
      .filter((id) => id > 0);
    if (targetIds.length > 0) {
      const fl = await callUrl(ctx, '{!nc}cgi_farm_getFriendList', { mod: 'friend' });
      const friends = arr<any>(fl.data);
      const groups: Record<number, Array<{ uid: number; uin: number }>> = {
        92001: [], 92002: [], 92003: [], 92004: [],
      };
      for (const f of friends.slice(0, 50)) {
        const gl = await callUrl(ctx, '{!nc}cgi_farm_sx_dedicate_list', { ownerId: f.uId, f: 1 });
        const gd = (gl.data ?? {}) as Record<string, any>;
        const id = num(gd.id);
        if (num(gd.ecode, -1) === 0 && id > 0 && num(gd.validTime) > now && targetIds.includes(id)) {
          groups[id].push({ uid: num(f.uId), uin: num(f.uin) });
        }
      }
      let dedicated = 0;
      for (const id of targetIds) {
        for (const item of groups[id]) {
          const dr = await callUrl(ctx, '{!nc}cgi_farm_sx_dedicate', { ownerId: item.uid });
          const ecode = num((dr.data as any)?.ecode, -1);
          if (ecode === 0) {
            dedicated++;
            actions++;
          } else if (ecode === -10002 && ctx.farm.xiaoxianDeleteFriend) {
            await callUrl(ctx, '{!nc}cgi_farm_friend', { act: 'del', fuin: item.uin });
          }
        }
      }
      if (dedicated > 0) notes.push(`供奉小仙x${dedicated}`);
    }

    // 3. 推荐好友筛选小仙自动发邀请
    const addTargetIds = arr<string>(ctx.farm.xiaoxianAddFriends)
      .map((t) => IMMORTAL_ID_MAP[String(t)] ?? 0)
      .filter((id) => id > 0);
    if (addTargetIds.length > 0) {
      let invited = 0;
      for (let round = 0; round < 3; round++) {
        const rec = await callUrl(ctx, '{!nc}cgi_farm_friend', { act: 's', id: 6 });
        const uinList = arr<any>((rec.data as any)?.list);
        if (!uinList.length) break;
        const info = await callUrl(ctx, '{!nc}cgi_farm_getFriendList', { uinlist: uinList.join(',') });
        for (const f of arr<any>(info.data)) {
          const dl = await callUrl(ctx, '{!nc}cgi_farm_sx_dedicate_list', { ownerId: f.uId, f: 2 });
          const dd = (dl.data ?? {}) as Record<string, any>;
          if (num(dd.ecode, -1) === 0 && addTargetIds.includes(num(dd.id)) && num(dd.validTime) > now) {
            const inv = await callUrl(ctx, '{!nc}cgi_farm_friend', { act: 'invit', fuin: f.uin });
            if (num((inv.data as any)?.ecode, -1) === 0) {
              invited++;
              actions++;
            }
          }
        }
      }
      if (invited > 0) notes.push(`邀小仙好友x${invited}`);
    }
  }

  // B) 节气向日葵积分奖励 / 工具兑换 / 技能升级
  if (ctx.farm.jieqiScoreReward || ctx.farm.jieqiSkillUpgrade || ctx.farm.jieqiToolExchange) {
    const info = await callUrl(ctx, '{!nc}cgi_farm_seedhb', { act: 9 });
    if (info.authExpired) authExpired = true;
    const d = (info.data ?? {}) as Record<string, any>;
    if (num(d.ecode, -1) === 0) {
      if (ctx.farm.jieqiScoreReward) {
        const sunScore = num(d.score ?? d.sun_score);
        const thresholds = [200, 500, 1000, 2000, 3500, 5000];
        let claimed = 0;
        for (let i = 0; i < thresholds.length; i++) {
          if (sunScore >= thresholds[i]) {
            const sr = await callUrl(ctx, '{!nc}cgi_farm_seedhb', { act: 18, id: i + 1 });
            if (num((sr.data as any)?.ecode, -1) === 0) {
              claimed++;
              actions++;
            }
          }
        }
        if (claimed > 0) notes.push(`节气积分奖x${claimed}`);
      }
      if (ctx.farm.jieqiSkillUpgrade) {
        const skRes = await callUrl(ctx, '{!nc}cgi_farm_seedhb', { act: 6 });
        const skills = arr<any>((skRes.data as any)?.skillList ?? (skRes.data as any)?.list);
        let upgraded = 0;
        for (const sk of skills) {
          if (num(sk.canUp, 1) > 0 && num(sk.lv) < num(sk.maxLv, 10)) {
            const up = await callUrl(ctx, '{!nc}cgi_farm_seedhb', { act: 7, skillid: sk.id });
            if (num((up.data as any)?.ecode, -1) === 0) {
              upgraded++;
              actions++;
            }
          }
        }
        if (upgraded > 0) notes.push(`节气技能升x${upgraded}`);
      }
      if (ctx.farm.jieqiToolExchange) {
        const shopRes = await callUrl(ctx, '{!nc}cgi_farm_seedhb', { act: 4 });
        const items = arr<any>((shopRes.data as any)?.list ?? (shopRes.data as any)?.toolList);
        let exCount = 0;
        for (const it of items) {
          if (num(it.buyTimes) < num(it.buyTimesLimit) && num(d.sun ?? d.sunshine) >= num(it.price, 999999)) {
            const ex = await callUrl(ctx, '{!nc}cgi_farm_seedhb', { act: 5, id: it.itemId ?? it.id, type: 2 });
            if (num((ex.data as any)?.ecode, -1) === 0) {
              exCount++;
              actions++;
            }
          }
        }
        if (exCount > 0) notes.push(`节气兑换x${exCount}`);
      }
    }
  }

  return {
    actions,
    summary: notes.length ? notes.join(' / ') : '小仙与节气扩展巡检完成',
    authExpired,
  };
}
