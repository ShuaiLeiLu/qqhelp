/**
 * 原生模块：深海潜艇自动化（逆向还原自 潜艇自动化[柠檬]@1.0.8）
 * 严格忠实原协议与算法：
 *  - {!nc}query { act: 2110001, uin }（深海探险全量信息）
 *  - {!nc}exchange { act: 2110008, cmd: 'index'|'draw'|'ref'|'unlock', id? }（订单拉取/提交/刷新/解锁）
 *  - {!nc}exchange { act: 2110015, index }（消耗改装晶块 vt2471 重置潜艇）
 *  - {!nc}exchange { act: 2110005, cmd: 'down'|'up', skillindex, bit, index }（自动装卸潜艇技能：卸 1抵御/5掠夺或低级，装 3探险/4节能/2加速）
 *  - {!nc}query { act: 2110010 } & exchange { act: 2110012, id }（位掩码解码商店 58 种商品并按优先级购买）
 *  - {!nc}exchange { act: 2110003, id: 1..4, num, index }（零件升级潜艇）& { act: 2110014, index, type: 5 }（加深度点）
 *  - {!nc}exchange { act: 2110002 }（解锁潜艇 1..15）
 *  - {!nc}exchange { act: 2110006, cmd: 'compose'|'levelup', id?|skillindex? }（技能合成×100 / 升级×level*50 至 10 级）
 *  - {!nc}exchange { act: 2110013 }（碎片×10 解锁 2..10 号海域）
 *  - {!nc}exchange { act: 2110007, cmd: 'ref'|'draw', id: 1..5 }（智能五油桶算法：maxOil=150+level*10+vip*5，avgOil=floor(maxOil/3.5)）
 *  - {!nc}exchange { act: 2110009, cmd: 'end'|'draw'|'go', index, areaid? }（返航/结算/派遣，含 3 种自动选海域策略）
 */
import type { NativeModuleContext, NativeMetric, NativeRow } from '../nativeSubsystems.js';

export interface ShipConfig {
  value: number;
  name: string;
  maxLevel: number;
  maxHigh: number;
  unlockLevel: number;
  unlockCoin: number;
}

export interface AreaConfig {
  value: number;
  name: string;
  oil: number;
  minHigh: number;
  maxHigh: number;
  items: number[];
}

export interface ShopGoodConfig {
  id: number;
  goodsId: number;
  name: string;
  price: number;
}

export const SHIPS: ShipConfig[] = [
  { value: 1, name: '初心者号', maxLevel: 30, maxHigh: 63, unlockLevel: 1, unlockCoin: 0 },
  { value: 2, name: '探险家号', maxLevel: 35, maxHigh: 73, unlockLevel: 5, unlockCoin: 100 },
  { value: 3, name: '勇气号', maxLevel: 40, maxHigh: 83, unlockLevel: 10, unlockCoin: 800 },
  { value: 4, name: '阳光号', maxLevel: 45, maxHigh: 93, unlockLevel: 15, unlockCoin: 2700 },
  { value: 5, name: '挑战者号', maxLevel: 50, maxHigh: 103, unlockLevel: 20, unlockCoin: 6400 },
  { value: 6, name: '梦想号', maxLevel: 55, maxHigh: 113, unlockLevel: 25, unlockCoin: 12500 },
  { value: 7, name: '寻宝者号', maxLevel: 60, maxHigh: 123, unlockLevel: 30, unlockCoin: 21600 },
  { value: 8, name: '追光者号', maxLevel: 65, maxHigh: 133, unlockLevel: 35, unlockCoin: 34300 },
  { value: 9, name: '海恋号', maxLevel: 70, maxHigh: 143, unlockLevel: 40, unlockCoin: 51200 },
  { value: 10, name: '终结者号', maxLevel: 75, maxHigh: 153, unlockLevel: 45, unlockCoin: 72900 },
  { value: 11, name: '外星人号', maxLevel: 80, maxHigh: 163, unlockLevel: 50, unlockCoin: 100000 },
  { value: 12, name: '大鲨鱼号', maxLevel: 85, maxHigh: 173, unlockLevel: 55, unlockCoin: 133100 },
  { value: 13, name: '魔法球号', maxLevel: 90, maxHigh: 183, unlockLevel: 60, unlockCoin: 172800 },
  { value: 14, name: '三栖豪车', maxLevel: 95, maxHigh: 193, unlockLevel: 65, unlockCoin: 219700 },
  { value: 15, name: '土豪金号', maxLevel: 100, maxHigh: 203, unlockLevel: 70, unlockCoin: 274400 },
];

export const ORDER_UNLOCK_COIN = [0, 0, 1000, 5000, 10000, 50000, 100000, 500000, 1000000];
export const AUTO_GOODS = [1574, 1573, 1572, 1571, 1553, 1552, 1554];

export const AREAS: AreaConfig[] = [
  { value: 1, name: '1号海域(最大深度9)', oil: 40, minHigh: 5, maxHigh: 9, items: [1501, 1502, 1503, 1504, 1561, 1575] },
  { value: 2, name: '2号海域(最大深度14)', oil: 45, minHigh: 7, maxHigh: 14, items: [1503, 1504, 1505, 1506, 1562, 1575] },
  { value: 3, name: '3号海域(最大深度20)', oil: 50, minHigh: 11, maxHigh: 20, items: [1505, 1506, 1507, 1508, 1563, 1575] },
  { value: 4, name: '4号海域(最大深度28)', oil: 55, minHigh: 17, maxHigh: 28, items: [1507, 1508, 1509, 1510, 1564, 1576] },
  { value: 5, name: '5号海域(最大深度38)', oil: 60, minHigh: 24, maxHigh: 38, items: [1509, 1510, 1511, 1512, 1565, 1576] },
  { value: 6, name: '6号海域(最大深度50)', oil: 65, minHigh: 33, maxHigh: 50, items: [1511, 1512, 1513, 1514, 1566, 1576] },
  { value: 7, name: '7号海域(最大深度64)', oil: 70, minHigh: 44, maxHigh: 64, items: [1513, 1514, 1515, 1516, 1567, 1577] },
  { value: 8, name: '8号海域(最大深度80)', oil: 75, minHigh: 57, maxHigh: 80, items: [1515, 1516, 1517, 1518, 1568, 1577] },
  { value: 9, name: '9号海域(最大深度98)', oil: 80, minHigh: 72, maxHigh: 98, items: [1517, 1518, 1519, 1520, 1569, 1578] },
  { value: 10, name: '10号海域(最大深度118)', oil: 85, minHigh: 89, maxHigh: 118, items: [1519, 1520, 1521, 1522, 1578] },
];

export const ITEM_OBJ: Record<number, string> = {
  1501: '大理石', 1502: '硼砂', 1503: '蓝铜矿', 1504: '黄铜矿', 1505: '赤铁矿',
  1506: '自然硫', 1507: '自然铂', 1508: '玉髓', 1509: '绿帘石', 1510: '石英',
  1511: '锆石', 1512: '黑曜石', 1513: '琥珀', 1514: '萤石', 1515: '硬玉',
  1516: '绿松石', 1517: '金绿宝石', 1518: '红宝石', 1519: '天蓝石', 1520: '蓝宝石',
  1521: '透辉石', 1522: '异极矿',
  1551: '抵御碎片', 1552: '加速碎片', 1553: '探索碎片', 1554: '节能碎片', 1555: '掠夺碎片',
  1561: '地图2碎片', 1562: '地图3碎片', 1563: '地图4碎片', 1564: '地图5碎片', 1565: '地图6碎片',
  1566: '地图7碎片', 1567: '地图8碎片', 1568: '地图9碎片', 1569: '地图10碎片',
  1571: '初级零件', 1572: '中级零件', 1573: '高级零件', 1574: '超级零件',
  1575: '深海红晶石', 1576: '深海蓝晶石', 1577: '深海绿晶石', 1578: '深海黄晶石',
  2471: '改装晶块', 276: '白色营养液', 274: '红色营养液', 275: '黄色营养液',
  4276: '叉枝藻', 4272: '粗枝软骨藻', 4271: '鹅掌菜', 4278: '海人草',
  4275: '海蛇草', 4277: '拟厚膜藻', 4274: '石莼', 4273: '小石花菜',
  2173: '三色精华', 2174: '七彩精华',
};

export const SHOP_GOODS: ShopGoodConfig[] = [
  { id: 1, goodsId: 1571, name: '初级零件×1', price: 10 },
  { id: 2, goodsId: 1571, name: '初级零件×2', price: 20 },
  { id: 3, goodsId: 1571, name: '初级零件×5', price: 50 },
  { id: 4, goodsId: 1572, name: '中级零件×1', price: 50 },
  { id: 5, goodsId: 1572, name: '中级零件×2', price: 100 },
  { id: 6, goodsId: 1572, name: '中级零件×5', price: 250 },
  { id: 7, goodsId: 1573, name: '高级零件×1', price: 100 },
  { id: 8, goodsId: 1573, name: '高级零件×2', price: 200 },
  { id: 9, goodsId: 1573, name: '高级零件×5', price: 500 },
  { id: 10, goodsId: 1574, name: '超级零件×1', price: 500 },
  { id: 11, goodsId: 1574, name: '超级零件×2', price: 1000 },
  { id: 12, goodsId: 1574, name: '超级零件×5', price: 2500 },
  { id: 13, goodsId: 1551, name: '抵御碎片×1', price: 50 },
  { id: 14, goodsId: 1552, name: '加速碎片×1', price: 50 },
  { id: 15, goodsId: 1553, name: '探索碎片×1', price: 50 },
  { id: 16, goodsId: 1554, name: '节能碎片×1', price: 50 },
  { id: 17, goodsId: 1555, name: '掠夺碎片×1', price: 50 },
  { id: 18, goodsId: 1551, name: '抵御碎片×2', price: 100 },
  { id: 19, goodsId: 1552, name: '加速碎片×2', price: 100 },
  { id: 20, goodsId: 1553, name: '探索碎片×2', price: 100 },
  { id: 21, goodsId: 1554, name: '节能碎片×2', price: 100 },
  { id: 22, goodsId: 1555, name: '掠夺碎片×2', price: 100 },
  { id: 23, goodsId: 1575, name: '深海红晶石×1', price: 100 },
  { id: 24, goodsId: 1576, name: '深海蓝晶石×1', price: 150 },
  { id: 25, goodsId: 1577, name: '深海绿晶石×1', price: 200 },
  { id: 26, goodsId: 1578, name: '深海黄晶石×1', price: 250 },
  { id: 27, goodsId: 276, name: '白色营养液×1', price: 20 },
  { id: 28, goodsId: 274, name: '红色营养液×1', price: 20 },
  { id: 29, goodsId: 275, name: '黄色营养液×1', price: 20 },
  { id: 30, goodsId: 276, name: '白色营养液×2', price: 40 },
  { id: 31, goodsId: 274, name: '红色营养液×2', price: 40 },
  { id: 32, goodsId: 275, name: '黄色营养液×2', price: 40 },
  { id: 33, goodsId: 276, name: '白色营养液×5', price: 100 },
  { id: 34, goodsId: 274, name: '红色营养液×5', price: 100 },
  { id: 35, goodsId: 275, name: '黄色营养液×5', price: 100 },
  { id: 36, goodsId: 4276, name: '叉枝藻', price: 1000 },
  { id: 37, goodsId: 4272, name: '粗枝软骨藻', price: 1000 },
  { id: 38, goodsId: 4271, name: '鹅掌菜', price: 1000 },
  { id: 39, goodsId: 4278, name: '海人草', price: 1000 },
  { id: 40, goodsId: 4275, name: '海蛇草', price: 1000 },
  { id: 41, goodsId: 4277, name: '拟厚膜藻', price: 1000 },
  { id: 42, goodsId: 4274, name: '石莼', price: 1000 },
  { id: 43, goodsId: 4273, name: '小石花菜', price: 1000 },
  { id: 44, goodsId: 1575, name: '深海红晶石×2', price: 200 },
  { id: 45, goodsId: 1576, name: '深海蓝晶石×2', price: 300 },
  { id: 46, goodsId: 1577, name: '深海绿晶石×2', price: 400 },
  { id: 47, goodsId: 1578, name: '深海黄晶石×2', price: 500 },
  { id: 48, goodsId: 1575, name: '深海红晶石×5', price: 500 },
  { id: 49, goodsId: 1576, name: '深海蓝晶石×5', price: 750 },
  { id: 50, goodsId: 1577, name: '深海绿晶石×5', price: 1000 },
  { id: 51, goodsId: 1578, name: '深海黄晶石×5', price: 1250 },
  { id: 52, goodsId: 2173, name: '三色精华×1', price: 100 },
  { id: 53, goodsId: 2173, name: '三色精华×2', price: 200 },
  { id: 54, goodsId: 2173, name: '三色精华×5', price: 500 },
  { id: 55, goodsId: 2174, name: '七彩精华×1', price: 200 },
  { id: 56, goodsId: 2174, name: '七彩精华×2', price: 400 },
  { id: 57, goodsId: 2174, name: '七彩精华×5', price: 1000 },
  { id: 58, goodsId: 2471, name: '改装晶块', price: 2000 },
];

export const SKILL_CFG: Record<number, { id: number; name: string; depthBonus: (lv: number) => number; oilSave: (lv: number) => number }> = {
  1: { id: 1, name: '抵御', depthBonus: () => 0, oilSave: () => 0 },
  2: { id: 2, name: '加速', depthBonus: () => 0, oilSave: () => 0 },
  3: { id: 3, name: '探险', depthBonus: (lv) => lv * 2, oilSave: () => 0 },
  4: { id: 4, name: '节能', depthBonus: () => 0, oilSave: (lv) => lv * 4 - 2 },
  5: { id: 5, name: '掠夺', depthBonus: () => 0, oilSave: () => 0 },
};

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));
const rec = (v: unknown): Record<string, unknown> =>
  v && typeof v === 'object' ? (v as Record<string, unknown>) : {};
const num = (v: unknown, def = 0): number => {
  const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
  return Number.isFinite(n) ? n : def;
};

interface SkillEntry {
  index: number;
  id: number;
  level: number;
}

interface SubEntry {
  index: number;
  level: number;
  exp: number;
  extra: number;
  high: number;
  status: number;
  stamp: number;
  areaid: number;
  jg: number;
  wz: number;
  shb: number;
  xy: number;
  skill: number[];
}

const barrelStartIdxByAccount = new Map<string, number>();

export function decodeShopBitmask(value = 0, baseValue = 0): ShopGoodConfig[] {
  const out: ShopGoodConfig[] = [];
  let v = Math.max(0, Math.floor(value));
  for (let i = 1 + baseValue; v > 0; i++) {
    if (v % 2 === 1 && SHOP_GOODS[i - 1]) out.push(SHOP_GOODS[i - 1]);
    v = Math.floor(v / 2);
  }
  return out;
}

function getSkillDepth(skillIds: number[], skillMap: Map<number, SkillEntry>): number {
  let depth = 0;
  for (const idx of skillIds) {
    const s = skillMap.get(idx);
    if (s && s.id === 3) depth += s.level * 2;
  }
  return depth;
}

function parseIntList(raw: string): number[] {
  return String(raw || '')
    .split(/[,，;；\s/|]+/)
    .map((x) => parseInt(x.trim(), 10))
    .filter((n) => Number.isFinite(n) && n > 0);
}

export interface SubmarineRunResult {
  ok: boolean;
  authExpired?: boolean;
  actions: number;
  summary: string;
}

/** 面板数据查询（供深海探险原生态视图渲染） */
export async function fetchSubmarineSnapshot(ctx: NativeModuleContext): Promise<{
  ok: boolean;
  authExpired?: boolean;
  message?: string;
  metrics: NativeMetric[];
  rows: NativeRow[];
}> {
  const r = await ctx.cgi.callShark('nc', 'query', { act: 2110001, uin: ctx.qq });
  if (r.authExpired) {
    ctx.onAuthExpired(r.message);
    return { ok: false, authExpired: true, message: '授权已过期', metrics: [], rows: [] };
  }
  const d = rec(r.data);
  const level = num(d.level, 1);
  const coin = num(d.coin);
  const oil = num(d.oil);
  const unlockArea = num(d.unlockArea, 1);
  const freeWrench = num(d.vt1579);
  const paidWrench = num(d.vt1580);
  const rawSkills = Array.isArray(d.skill) ? d.skill.map((x) => rec(x)) : [];
  const skillMap = new Map<number, SkillEntry>();
  for (const e of rawSkills) {
    skillMap.set(num(e.index), { index: num(e.index), id: num(e.id), level: num(e.level) });
  }
  const subs = (Array.isArray(d.vSubmarine) ? d.vSubmarine : []).map((x) => rec(x));
  const rows: NativeRow[] = subs.map((s) => {
    const idx = num(s.index);
    const shipCfg = SHIPS[idx - 1];
    const sSkills = Array.isArray(s.skill) ? s.skill.map((k) => num(k)) : [];
    const skDepth = getSkillDepth(sSkills, skillMap);
    const skText = sSkills
      .map((k) => {
        const sk = skillMap.get(k);
        return sk ? `${SKILL_CFG[sk.id]?.name || `技${sk.id}`}Lv${sk.level}` : '空';
      })
      .join('|');
    const st = num(s.status);
    const areaid = num(s.areaid);
    return {
      id: `sub-${idx}`,
      name: `#${idx} ${shipCfg?.name || '潜艇'}`,
      col1: `Lv.${num(s.level)}/${shipCfg?.maxLevel || 0} · 深${num(s.high)}${skDepth > 0 ? `+${skDepth}` : ''}`,
      col2: `技能: ${skText || '无'} · 固${num(s.jg)}/武${num(s.wz)}/闪${num(s.shb)}/幸${num(s.xy)}`,
      status: st === 1 ? `探险海域${areaid}` : st === 2 ? `海域${areaid}返回` : '空闲中',
    };
  });
  return {
    ok: num(d.ecode, 1) === 0 || r.ok,
    metrics: [
      { label: '探险等级 / 海域', value: `Lv.${level} · 1~${unlockArea}号` },
      { label: '深海金币', value: coin.toLocaleString(), tone: 'orange' },
      { label: '当前油量', value: `${oil} 升`, tone: 'green' },
      { label: '免费 / 付费扳手', value: `${freeWrench} / ${paidWrench}`, tone: 'accent' },
    ],
    rows,
  };
}

/** 手动技能操作（升级/安装/合成） */
export async function runSubmarineSkillOp(
  ctx: NativeModuleContext,
  action: 'levelup' | 'install' | 'compose',
  payload: Record<string, unknown>,
): Promise<SubmarineRunResult> {
  if (action === 'levelup') {
    const r = await ctx.cgi.callShark('nc', 'exchange', {
      act: 2110006,
      cmd: 'levelup',
      skillindex: num(payload.skillindex),
    });
    if (r.authExpired) {
      ctx.onAuthExpired(r.message);
      return { ok: false, authExpired: true, actions: 1, summary: '授权已过期' };
    }
    const ok = num(rec(r.data).ecode, 1) === 0;
    return { ok, actions: 1, summary: ok ? '技能升级成功' : String(rec(r.data).direction || r.message) };
  }
  if (action === 'install') {
    const r = await ctx.cgi.callShark('nc', 'exchange', {
      act: 2110005,
      cmd: 'up',
      skillindex: num(payload.skillindex),
      bit: num(payload.bit, 1),
      index: num(payload.shipIndex, 1),
    });
    if (r.authExpired) {
      ctx.onAuthExpired(r.message);
      return { ok: false, authExpired: true, actions: 1, summary: '授权已过期' };
    }
    const ok = num(rec(r.data).ecode, 1) === 0;
    return { ok, actions: 1, summary: ok ? '技能安装成功' : String(rec(r.data).direction || r.message) };
  }
  const r = await ctx.cgi.callShark('nc', 'exchange', {
    act: 2110006,
    cmd: 'compose',
    id: num(payload.sid, 1),
  });
  if (r.authExpired) {
    ctx.onAuthExpired(r.message);
    return { ok: false, authExpired: true, actions: 1, summary: '授权已过期' };
  }
  const ok = num(rec(r.data).ecode, 1) === 0;
  return { ok, actions: 1, summary: ok ? '技能合成成功' : String(rec(r.data).direction || r.message) };
}

/** 完整执行一轮深海潜艇自动化（1:1 还原 潜艇自动化[柠檬]@1.0.8） */
export async function runSubmarineAutoRound(ctx: NativeModuleContext): Promise<SubmarineRunResult> {
  const f = ctx.farm;
  const acctKey = ctx.uId || ctx.qq;
  let actions = 0;
  const notes: string[] = [];

  const runMode = num(f.qtRunMode, 2); // 1=自动派遣模式, 2=手动设置模式
  const useFreeWrench = runMode === 1 ? true : Boolean(f.qtUseFreeWrench);
  const usePaidWrench = runMode === 1 ? true : Boolean(f.qtAutoOil || f.qtUsePaidWrench);
  const keepPaidWrench = runMode === 1 ? 0 : Math.max(0, num(f.qtKeepPaidWrench));
  const oresLength = runMode === 1 ? 1 : num(f.qtOresLength, f.qtAutoOrder ? 1 : 0);
  const orderMinCoin = runMode === 1 ? 0 : Math.max(0, num(f.qtOrderMinCoin));
  const orderMinExp = runMode === 1 ? 0 : Math.max(0, num(f.qtOrderMinExp));
  const orderMinOre = runMode === 1 ? 1 : Math.max(1, num(f.qtOrderMinOre, f.qtAutoOrderLow || 1));
  const autoUnlockShip = runMode === 1 ? true : Boolean(f.qtAutoUnlockQt);
  const autoUnlockOrder = runMode === 1 ? true : Boolean(f.qtAutoUnlockOrder);
  const keepCoin = runMode === 1 ? 10000 : Math.max(0, num(f.qtKeepCoin, 10000));
  const autoResetShip = runMode === 1 ? true : Boolean(f.qtAutoResetShip);
  const autoSkill = runMode === 1 ? true : Boolean(f.qtAutoSkill);
  const autoInstallSkill = runMode === 1 ? true : Boolean(f.qtAutoInstallSkill);
  const autoUnlockArea = runMode === 1 ? 1 : num(f.qtAutoUnlockArea, 0);
  const userGoodsIds = parseIntList(f.qtGoodsIds);
  const goodsIds =
    runMode === 1
      ? AUTO_GOODS.concat(userGoodsIds.filter((id) => !AUTO_GOODS.includes(id)))
      : userGoodsIds;
  const minShipDepth = runMode === 1 ? 0 : Math.max(0, num(f.qtMinShipDepth));
  const autoSelectShip = runMode === 1 ? true : Boolean(f.qtAutoSelectShip);
  const autoAreaType = runMode === 1 ? 1 : num(f.qtAutoSelectArea, 0);
  const shipIdArr = parseIntList(f.qtShipIds);
  const areaIdArr = parseIntList(f.qtAreaIds);
  let upgradeShipId = runMode === 1 ? -1 : num(f.qtUpgradeShipId, 0);
  let targetDepth = runMode === 1 ? 0 : num(f.qtUpgradeDepth, 0);
  let autoUpgrade = false;

  const autoGoodsSet = new Set(AUTO_GOODS);

  // 1. 订单提交与刷新
  if (oresLength > 0) {
    const rOrd = await ctx.cgi.callShark('nc', 'exchange', { act: 2110008, cmd: 'index' });
    actions++;
    if (rOrd.authExpired) {
      ctx.onAuthExpired(rOrd.message);
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    let ores = rec(rOrd.data);
    if (num(ores.ecode, 1) === 0) {
      const orders = Array.isArray(ores.order) ? ores.order.map((x) => rec(x)) : [];
      let submitted = 0;
      let refreshed = 0;
      for (let idx = 0; idx < orders.length; idx++) {
        const od = orders[idx];
        if (num(od.status) !== 0) continue;
        const items = Array.isArray(od.o) ? od.o.map((x) => rec(x)) : [];
        let enough = true;
        for (const it of items) {
          if (num(ores[`vt${num(it.id)}`]) < num(it.num)) {
            enough = false;
            break;
          }
        }
        let pass = enough;
        if (oresLength === 2) {
          if (num(od.addCoin) < orderMinCoin) pass = false;
          if (num(od.addExp) < orderMinExp) pass = false;
          if (items.length < orderMinOre) pass = false;
        }
        const cmd = pass ? 'draw' : 'ref';
        const rOp = await ctx.cgi.callShark('nc', 'exchange', { act: 2110008, cmd, id: idx + 1 });
        actions++;
        if (rOp.authExpired) {
          ctx.onAuthExpired(rOp.message);
          return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        }
        if (num(rec(rOp.data).ecode, 1) === 0) {
          ores = rec(rOp.data);
          if (pass) submitted++;
          else refreshed++;
        }
        await sleep(300);
      }
      if (submitted || refreshed) notes.push(`订单交${submitted}/刷${refreshed}`);
    }
  }

  // 2. 拉取深海探险全量信息
  const rMain = await ctx.cgi.callShark('nc', 'query', { act: 2110001, uin: ctx.qq });
  actions++;
  if (rMain.authExpired) {
    ctx.onAuthExpired(rMain.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  let result = rec(rMain.data);
  if (num(result.ecode, 1) !== 0) {
    return { ok: false, actions, summary: String(result.direction || rMain.message || '获取深海信息失败') };
  }

  const now = Math.floor(Date.now() / 1000);
  const level = num(result.level, 1);
  let coin = num(result.coin);
  let oil = num(result.oil);
  let unlockArea = num(result.unlockArea, 1);
  let drums = Array.isArray(result.vOil) ? result.vOil.map((x) => num(x)) : [0, 0, 0, 0, 0];
  const orders = Array.isArray(result.order) ? result.order.map((x) => rec(x)) : [];
  const skills: SkillEntry[] = (Array.isArray(result.skill) ? result.skill : [])
    .map((x) => rec(x))
    .map((e) => ({ index: num(e.index), id: num(e.id), level: num(e.level) }));
  const skillMap = new Map<number, SkillEntry>();
  for (const sk of skills) skillMap.set(sk.index, sk);

  const submarines: SubEntry[] = (Array.isArray(result.vSubmarine) ? result.vSubmarine : [])
    .map((x) => rec(x))
    .map((s) => ({
      index: num(s.index),
      level: num(s.level, 1),
      exp: num(s.exp),
      extra: num(s.extra),
      high: num(s.high, 5),
      status: num(s.status),
      stamp: num(s.stamp),
      areaid: num(s.areaid),
      jg: num(s.jg),
      wz: num(s.wz),
      shb: num(s.shb),
      xy: num(s.xy),
      skill: Array.isArray(s.skill) ? s.skill.map((k) => num(k)) : [],
    }));

  // 3. 自动重置潜艇（属性有加偏 >5 且有改装晶块 vt2471）
  if (autoResetShip) {
    let resets = 0;
    for (const s of submarines) {
      if (s.jg > 5 || s.wz > 5 || s.shb > 5 || s.xy > 5) {
        if (num(result.vt2471) < 1) continue;
        const r = await ctx.cgi.callShark('nc', 'exchange', { act: 2110015, index: s.index });
        actions++;
        if (r.authExpired) {
          ctx.onAuthExpired(r.message);
          return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        }
        if (num(rec(r.data).ecode, 1) === 0) {
          result = rec(r.data);
          resets++;
        }
        await sleep(300);
      }
    }
    if (resets > 0) notes.push(`重置潜艇×${resets}`);
  }

  // 4. 自动装卸技能（卸 1抵御/5掠夺/低级同类，装最高级 3探险/4节能/2加速）
  if (autoInstallSkill) {
    const bestSkill: Record<number, SkillEntry | null> = { 2: null, 3: null, 4: null };
    for (const e of skills) {
      if (!(e.id in bestSkill)) continue;
      const cur = bestSkill[e.id];
      if (!cur || e.level > cur.level) bestSkill[e.id] = e;
    }
    let changed = 0;
    for (const s of submarines) {
      if (s.status !== 0) continue;
      for (let bit = 1; bit <= 3; bit++) {
        const skIdx = s.skill[bit - 1] || 0;
        if (!skIdx) continue;
        const sk = skillMap.get(skIdx);
        const better = sk ? bestSkill[sk.id] : null;
        const canSwap = Boolean(sk && better && sk.level < better.level);
        if (sk && (sk.id === 1 || sk.id === 5 || canSwap)) {
          const r = await ctx.cgi.callShark('nc', 'exchange', {
            act: 2110005,
            cmd: 'down',
            skillindex: skIdx,
            bit,
            index: s.index,
          });
          actions++;
          if (r.authExpired) {
            ctx.onAuthExpired(r.message);
            return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          }
          if (num(rec(r.data).ecode, 1) === 0) {
            result = rec(r.data);
            s.skill[bit - 1] = 0;
            changed++;
          }
          await sleep(250);
        }
      }
      for (const sid of [3, 4, 2]) {
        const target = bestSkill[sid];
        if (!target) continue;
        const installed = s.skill.some((idx) => skillMap.get(idx)?.id === sid);
        if (installed) continue;
        const emptyBit = s.skill.findIndex((v) => !v) + 1;
        if (emptyBit === 0) continue;
        const r = await ctx.cgi.callShark('nc', 'exchange', {
          act: 2110005,
          cmd: 'up',
          skillindex: target.index,
          bit: emptyBit,
          index: s.index,
        });
        actions++;
        if (r.authExpired) {
          ctx.onAuthExpired(r.message);
          return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        }
        if (num(rec(r.data).ecode, 1) === 0) {
          result = rec(r.data);
          s.skill[emptyBit - 1] = target.index;
          changed++;
        }
        await sleep(250);
      }
    }
    if (changed > 0) notes.push(`技能装卸×${changed}`);
  }

  // 5. 商店购买（位掩码解码 exShop/exShop2）
  if (goodsIds.length > 0) {
    const rShop = await ctx.cgi.callShark('nc', 'query', { act: 2110010 });
    actions++;
    if (rShop.authExpired) {
      ctx.onAuthExpired(rShop.message);
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    const ds = rec(rShop.data);
    if (num(ds.ecode, 1) === 0) {
      const shopItems = decodeShopBitmask(num(ds.exShop) - num(ds.exShopLimit), 0).concat(
        decodeShopBitmask(num(ds.exShop2) - num(ds.exShopLimit2), 31),
      );
      let bought = 0;
      const buyOne = async (g: ShopGoodConfig): Promise<boolean> => {
        if (coin < g.price) return false;
        const rBuy = await ctx.cgi.callShark('nc', 'exchange', { act: 2110012, id: g.id });
        actions++;
        if (rBuy.authExpired) {
          ctx.onAuthExpired(rBuy.message);
          return false;
        }
        if (num(rec(rBuy.data).ecode, 1) === 0) {
          coin -= g.price;
          result = rec(rBuy.data);
          bought++;
          await sleep(250);
          return true;
        }
        return false;
      };
      if (runMode === 1) {
        for (const gid of AUTO_GOODS) {
          for (let i = shopItems.length - 1; i >= 0; i--) {
            if (shopItems[i].goodsId !== gid) continue;
            if (await buyOne(shopItems[i])) shopItems.splice(i, 1);
          }
        }
        for (const g of shopItems) {
          if (goodsIds.includes(g.goodsId) && !autoGoodsSet.has(g.goodsId)) await buyOne(g);
        }
      } else {
        for (const g of shopItems) {
          if (goodsIds.includes(g.goodsId)) await buyOne(g);
        }
      }
      if (bought > 0) notes.push(`商店购×${bought}`);
    }
  }

  // 6. 潜艇零件升级与深度加点
  if (runMode === 1 || upgradeShipId === -1) {
    const start = submarines.length >= 6 ? 6 : 1;
    const end = submarines.length >= 6 ? submarines.length : Math.min(submarines.length, 5);
    const cap = submarines.length >= 6 ? 118 : 0;
    let bestIndex = 0;
    let bestDepth = -1;
    let bestExp = -1;
    for (let i = start; i <= end; i++) {
      const s = submarines[i - 1];
      if (!s) continue;
      const td = s.high + getSkillDepth(s.skill, skillMap);
      if (cap && td >= cap) continue;
      if (td > bestDepth || (td === bestDepth && (s.exp > bestExp || (s.exp === bestExp && i > bestIndex)))) {
        bestDepth = td;
        bestExp = s.exp;
        bestIndex = i;
      }
    }
    if (bestIndex > 0) {
      upgradeShipId = bestIndex;
      targetDepth = cap ? 118 : 0;
      autoUpgrade = cap === 0;
    } else {
      upgradeShipId = 0;
    }
  }

  if (upgradeShipId > 0 && upgradeShipId <= submarines.length) {
    const s = submarines[upgradeShipId - 1];
    const shipCfg = SHIPS[upgradeShipId - 1];
    const skDepth = getSkillDepth(s.skill, skillMap);
    const targetSelfDepth = autoUpgrade ? Infinity : Math.max(0, targetDepth - skDepth);
    const targetLevel = autoUpgrade ? shipCfg.maxLevel - 1 : Math.ceil((targetSelfDepth - s.high - s.extra) / 2);
    if (targetLevel >= 0 && (autoUpgrade || s.level + targetLevel <= shipCfg.maxLevel)) {
      let upSteps = 0;
      while (s.level <= targetLevel && upSteps < 20) {
        const total = s.level * s.level * 100 - s.exp;
        const vt1571 = num(result.vt1571);
        const vt1572 = num(result.vt1572);
        const vt1573 = num(result.vt1573);
        const vt1574 = num(result.vt1574);
        if (vt1571 * 10 + vt1572 * 50 + vt1573 * 100 + vt1574 * 500 < total) break;
        let partId = 0;
        let partNum = 0;
        if (vt1574 && total >= 500) {
          partId = 4;
          partNum = Math.min(vt1574, Math.floor(total / 500), 100);
        } else if (vt1573 && total >= 100) {
          partId = 3;
          partNum = Math.min(vt1573, Math.floor(total / 100), 100);
        } else if (vt1572 && total >= 50) {
          partId = 2;
          partNum = Math.min(vt1572, Math.floor(total / 50), 100);
        } else if (vt1571 && total >= 10) {
          partId = 1;
          partNum = Math.min(vt1571, Math.floor(total / 10), 100);
        } else break;

        const rUp = await ctx.cgi.callShark('nc', 'exchange', {
          act: 2110003,
          id: partId,
          num: partNum,
          index: upgradeShipId,
        });
        actions++;
        if (rUp.authExpired) {
          ctx.onAuthExpired(rUp.message);
          return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        }
        const du = rec(rUp.data);
        if (num(du.ecode, 1) !== 0) break;
        s.exp = num(du.exp, s.exp);
        s.extra = num(du.extra, s.extra);
        s.level = num(du.level, s.level);
        result = du;
        upSteps++;
        await sleep(250);
      }
      let extraUsed = 0;
      while (s.extra > 0 && s.high < targetSelfDepth && extraUsed < 30) {
        const rExt = await ctx.cgi.callShark('nc', 'exchange', {
          act: 2110014,
          index: upgradeShipId,
          type: 5,
        });
        actions++;
        if (rExt.authExpired) {
          ctx.onAuthExpired(rExt.message);
          return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        }
        if (num(rec(rExt.data).ecode, 1) !== 0) break;
        s.high++;
        s.extra--;
        result = rec(rExt.data);
        extraUsed++;
        await sleep(200);
      }
      if (upSteps || extraUsed) notes.push(`${shipCfg.name}升${upSteps}/深+${extraUsed}`);
    }
  }

  // 7. 自动解锁潜艇 (1..15)
  if (autoUnlockShip) {
    let unlocked = 0;
    while (submarines.length < 15) {
      const next = submarines.length + 1;
      const cfg = SHIPS[next - 1];
      if (level < cfg.unlockLevel || coin - cfg.unlockCoin < keepCoin) break;
      const r = await ctx.cgi.callShark('nc', 'exchange', { act: 2110002 });
      actions++;
      if (r.authExpired) {
        ctx.onAuthExpired(r.message);
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      }
      if (num(rec(r.data).ecode, 1) !== 0) break;
      coin -= cfg.unlockCoin;
      result = rec(r.data);
      submarines.push({
        index: next, level: 1, exp: 0, extra: 0, high: 5, status: 0, stamp: 0, areaid: 0,
        jg: 0, wz: 0, shb: 0, xy: 0, skill: [],
      });
      unlocked++;
      await sleep(250);
    }
    if (unlocked > 0) notes.push(`解锁潜艇+${unlocked}`);
  }

  // 8. 自动解锁订单 (1..8)
  if (autoUnlockOrder) {
    let unlockedOrd = 0;
    while (orders.length < 8) {
      const next = orders.length + 1;
      const needCoin = ORDER_UNLOCK_COIN[next] || 0;
      if (level < (next - 1) * 5 || coin - needCoin < keepCoin) break;
      const r = await ctx.cgi.callShark('nc', 'exchange', { act: 2110008, cmd: 'unlock' });
      actions++;
      if (r.authExpired) {
        ctx.onAuthExpired(r.message);
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      }
      if (num(rec(r.data).ecode, 1) !== 0) break;
      coin -= needCoin;
      result = rec(r.data);
      orders.push({ status: 0 });
      unlockedOrd++;
      await sleep(250);
    }
    if (unlockedOrd > 0) notes.push(`解锁订单+${unlockedOrd}`);
  }

  // 9. 自动合成与升级技能 (sid 1..5)
  if (autoSkill) {
    const bestBySid = new Map<number, SkillEntry>();
    for (const e of skills) {
      if (!e.id) continue;
      const cur = bestBySid.get(e.id);
      if (!cur || e.level > cur.level || (e.level === cur.level && e.index < cur.index)) {
        bestBySid.set(e.id, e);
      }
    }
    let skOps = 0;
    for (let sid = 1; sid <= 5; sid++) {
      const vtKey = `vt${1550 + sid}`;
      const best = bestBySid.get(sid);
      if (!best) {
        if (num(result[vtKey]) >= 100) {
          const r = await ctx.cgi.callShark('nc', 'exchange', { act: 2110006, cmd: 'compose', id: sid });
          actions++;
          if (r.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          if (num(rec(r.data).ecode, 1) === 0) {
            result = rec(r.data);
            skOps++;
          }
          await sleep(250);
        }
      } else if (best.level < 10) {
        const need = best.level * 50;
        if (num(result[vtKey]) >= need) {
          const r = await ctx.cgi.callShark('nc', 'exchange', {
            act: 2110006,
            cmd: 'levelup',
            skillindex: best.index,
          });
          actions++;
          if (r.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          if (num(rec(r.data).ecode, 1) === 0) {
            result = rec(r.data);
            skOps++;
          }
          await sleep(250);
        }
      }
    }
    if (skOps > 0) notes.push(`技能合升×${skOps}`);
  }

  // 10. 自动解锁海域 (2..10)
  if (autoUnlockArea > 0) {
    let unlockedAreas = 0;
    while (unlockArea < 10) {
      const nextArea = unlockArea + 1;
      const vtKey = `vt${1560 + nextArea - 1}`;
      const areaCfg = AREAS[nextArea - 1];
      if (num(result[vtKey]) < 10) break;
      const depths = submarines.map((s) => s.high + getSkillDepth(s.skill, skillMap));
      const minAllDepth = depths.length ? Math.min(...depths) : 0;
      if (autoUnlockArea === 1 && minAllDepth < areaCfg.minHigh) break;
      if (autoUnlockArea === 2 && minAllDepth < areaCfg.maxHigh) break;
      const r = await ctx.cgi.callShark('nc', 'exchange', { act: 2110013 });
      actions++;
      if (r.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      if (num(rec(r.data).ecode, 1) !== 0) break;
      result = rec(r.data);
      unlockArea = nextArea;
      unlockedAreas++;
      await sleep(250);
    }
    if (unlockedAreas > 0) notes.push(`解锁海域+${unlockedAreas}`);
  }

  // 11. 智能五油桶领油（扳手 vt1579 免费 / vt1580 付费）
  const freeW = num(result.vt1579);
  const paidW = num(result.vt1580);
  let wrench = (useFreeWrench ? freeW : 0) + (usePaidWrench && paidW > keepPaidWrench ? paidW - keepPaidWrench : 0);
  if (wrench > 0) {
    const maxOil = 150 + level * 10;
    const avgOil = Math.floor(maxOil / 3.5);
    let startIndex = barrelStartIdxByAccount.get(acctKey) || 0;
    if (!startIndex) {
      const found = drums.findIndex((v) => v >= avgOil);
      startIndex = found !== -1 ? found + 1 : 1;
    }
    let gainedOil = 0;
    const maxDraws = Math.min(wrench, 30);
    for (let k = 0; k < maxDraws; k++) {
      if (drums.some((v) => v > 0)) {
        const rRef = await ctx.cgi.callShark('nc', 'exchange', { act: 2110007, cmd: 'ref' });
        actions++;
        if (rRef.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        if (num(rec(rRef.data).ecode, 1) !== 0) break;
        drums = [0, 0, 0, 0, 0];
        await sleep(250);
      }
      const rDraw = await ctx.cgi.callShark('nc', 'exchange', { act: 2110007, cmd: 'draw', id: startIndex });
      actions++;
      if (rDraw.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      const dd = rec(rDraw.data);
      if (num(dd.ecode, 1) !== 0) break;
      const add = num(dd.add);
      oil += add;
      gainedOil += add;
      drums[startIndex - 1] = add;
      if (avgOil > add) startIndex = (startIndex % 5) + 1;
      await sleep(250);
    }
    const nextIdx = drums.findIndex((v) => v >= avgOil);
    if (nextIdx !== -1) barrelStartIdxByAccount.set(acctKey, nextIdx + 1);
    else barrelStartIdxByAccount.delete(acctKey);
    if (gainedOil > 0) notes.push(`领油+${gainedOil}L`);
  }

  // 12. 返航 / 结算 / 派遣潜艇
  let activeShipIds: number[];
  if (autoSelectShip || runMode === 1) {
    activeShipIds = submarines
      .filter((s) => (runMode === 1 ? s.high >= 7 : s.high + getSkillDepth(s.skill, skillMap) >= minShipDepth))
      .map((s) => s.index);
    if (activeShipIds.length === 0 && submarines.length > 0) {
      const s1 = submarines.find((s) => s.index === 1);
      if (s1 && s1.status === 0) activeShipIds = [1];
    }
  } else {
    activeShipIds = shipIdArr.filter((id) => id > 0 && id <= submarines.length);
  }

  const readySubs: Array<{ index: number; name: string; high: number; save: number }> = [];
  let saveMax = 0;
  let returned = 0;
  let claimed = 0;
  for (const s of [...submarines].reverse()) {
    const cfg = SHIPS[s.index - 1];
    const name = cfg?.name || `潜艇#${s.index}`;
    if (s.stamp > now) continue;
    if (s.status === 1) {
      const rEnd = await ctx.cgi.callShark('nc', 'exchange', { act: 2110009, cmd: 'end', index: s.index });
      actions++;
      if (rEnd.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      if (num(rec(rEnd.data).ecode, 1) === 0) {
        result = rec(rEnd.data);
        returned++;
      }
      await sleep(250);
      continue;
    }
    if (s.status === 2) {
      const rDraw = await ctx.cgi.callShark('nc', 'exchange', { act: 2110009, cmd: 'draw', index: s.index });
      actions++;
      if (rDraw.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      if (num(rec(rDraw.data).ecode, 1) === 0) {
        const pkg = Array.isArray(rec(rDraw.data).pkg) ? (rec(rDraw.data).pkg as Array<Record<string, unknown>>) : [];
        for (const it of pkg) {
          const k = `vt${num(it.id)}`;
          result[k] = num(result[k]) + num(it.num);
        }
        result = rec(rDraw.data);
        claimed++;
      }
      await sleep(250);
    }
    if (activeShipIds.includes(s.index)) {
      let effHigh = s.high;
      let save = 0;
      for (const skIdx of s.skill) {
        const sk = skillMap.get(skIdx);
        if (!sk) continue;
        if (sk.id === 3) effHigh += sk.level * 2;
        else if (sk.id === 4) {
          save = sk.level * 4 - 2;
          saveMax = Math.max(saveMax, save);
        }
      }
      readySubs.push({ index: s.index, name, high: effHigh, save });
    }
  }
  if (returned) notes.push(`返航×${returned}`);
  if (claimed) notes.push(`结算×${claimed}`);

  const unlockAreaIds =
    autoAreaType >= 1 && autoAreaType <= 3
      ? Array.from({ length: unlockArea }, (_, i) => i + 1)
      : areaIdArr.filter((id) => id > 0 && id <= unlockArea);

  if (readySubs.length > 0 && unlockAreaIds.length > 0) {
    const minOil = AREAS[Math.min(...unlockAreaIds) - 1].oil;
    if (saveMax + oil >= minOil) {
      const areas = unlockAreaIds.map((id) => {
        const cfg = AREAS[id - 1];
        const ares = [0, 1, 2, 3].map((k) => num(result[`vt${cfg.items[k]}`])).sort((a, b) => a - b);
        return { ...cfg, ares };
      });
      if (autoAreaType === 3) {
        areas.sort((a, b) => {
          for (let i = 0; i < 4; i++) {
            if (a.ares[i] !== b.ares[i]) return a.ares[i] - b.ares[i];
          }
          return b.value - a.value;
        });
      } else {
        areas.sort((a, b) => b.value - a.value);
      }

      let dispatched = 0;
      for (const sub of readySubs) {
        for (const area of areas) {
          if (sub.high < area.minHigh) continue;
          if (autoAreaType === 2 && sub.high < area.maxHigh) continue;
          if (oil + sub.save < area.oil) continue;
          const rGo = await ctx.cgi.callShark('nc', 'exchange', {
            act: 2110009,
            cmd: 'go',
            index: sub.index,
            areaid: area.value,
          });
          actions++;
          if (rGo.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          if (num(rec(rGo.data).ecode, 1) === 0) {
            oil -= area.oil - sub.save;
            dispatched++;
            await sleep(250);
            break;
          }
        }
      }
      if (dispatched > 0) notes.push(`派遣×${dispatched}`);
    }
  }

  ctx.noteAction('潜艇自动化');
  const summary = `Lv.${level} · 金币${coin} · 油${oil}L · ${notes.length ? notes.join(' · ') : '已巡检'}`;
  ctx.log('farm', `[潜艇自动化] ${summary}`);
  return { ok: true, actions, summary };
}
