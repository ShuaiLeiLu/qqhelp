/**
 * 官方 XML 游戏数据 —— 对应原软件 NativeXml 解析：
 *   appimg.qq.com/happyfarm/data/{crop_data,load_main,data_zh_CN,activityConfig,addon,others}.xml
 *   appimg.qq.com/mc/data/{animal,mcini_qzone}.xml
 * 带内存缓存 + 定时刷新（原文: "刷新合成种子列表成功 点券-200" 等为手动刷新；此处定时即可）。
 * 作物中文名：原软件运行时下载 xml/NCdata_zh_CN.xml（内嵌 JSON id→name→cropGrow/nextText），
 * 已提取为 cropNames.ts（3885 条）。
 */
import { CROP_NAMES } from '../cropNames.js';
import { httpGetText } from '../httpx.js';
import { existsSync, readFileSync } from 'node:fs';
import { join, dirname } from 'node:path';
import { fileURLToPath } from 'node:url';

/** 原软件运行时下载的官方 XML（xml/crop.xml、xml/NCdata_zh_CN.xml、xml/animal.xml、xml/other.xml）—— 主数据源，免网络抖动 */
function localXml(): { crops: string | null; ncData: string | null; animals: string | null; other: string | null } {
  const here = dirname(fileURLToPath(import.meta.url));
  const cands = [
    process.env.QQHELPER_XML,
    join(process.cwd(), 'xml'),
    join(process.cwd(), '..', 'xml'),
    join(process.cwd(), '..', '..', 'xml'),
    join(here, '..', '..', '..', 'xml'),
    join(here, '..', '..', '..', '..', 'xml'),
    join(here, '..', '..', 'xml'),
  ].filter((x): x is string => !!x);
  for (const c of cands) {
    const cp = join(c, 'crop.xml');
    if (existsSync(cp)) {
      const np = join(c, 'NCdata_zh_CN.xml');
      const ap = join(c, 'animal.xml');
      const op = join(c, 'other.xml');
      return {
        crops: readFileSync(cp, 'utf-8'),
        ncData: existsSync(np) ? readFileSync(np, 'utf-8') : null,
        animals: existsSync(ap) ? readFileSync(ap, 'utf-8') : null,
        other: existsSync(op) ? readFileSync(op, 'utf-8') : null,
      };
    }
  }
  return { crops: null, ncData: null, animals: null, other: null };
}
export interface CropInfo {
  id: number;
  name: string;
  level?: number;
  harvestNum?: number;
  matureSeconds?: number;
  stageTexts?: string[];
  growMinutes: number;
  harvestExp: number;
  harvestMoney: number;
  clearExp: number;
  clearMoney: number;
  seedPrice: number;
  sellPrice: number;
  output?: number;     // 产量
  premium?: boolean;   // 黄钻/VIP 专属
}

export interface AnimalInfo {
  id: number;
  name: string;
  house: 'wo' | 'pe';  // 窝 / 棚
  level?: number;
  stageTexts?: string[];
  nextTimes?: number[];
  buyPrice: number;
  produceMinutes: number;
  produceExp: number;
  produceMoney: number;
}

export interface FishInfo {
  id: number;
  name: string;
  level: number;
  buyPrice: number;
  sellPrice: number;
}

export interface WorkRecipeInfo {
  id: number;
  name: string;
  level: number;
  sellPrice: number;
  desc: string;
}

export interface DeepSeaStoneInfo {
  id: number;
  name: string;
  depth: string;
  area: string;
  desc: string;
}

/** 极简 XML 字段抽取（避免引入解析器依赖；结构同 crop_data.xml 的 <crop …/> 行） */
function attr(tag: string, name: string): string {
  const m = tag.match(new RegExp(`\\b${name}\\s*=\\s*"([^"]*)"`));
  return m ? m[1] : '';
}

export class GameData {
  crops: CropInfo[] = [];
  animals: AnimalInfo[] = [];
  private cropMap = new Map<number, CropInfo>();
  private animalMap = new Map<number, AnimalInfo>();
  private fishMap = new Map<number, FishInfo>();
  private recipeMap = new Map<number, WorkRecipeInfo>();
  private stoneMap = new Map<number, DeepSeaStoneInfo>();
  activityRaw = '';
  lastFetch = 0;

  constructor(private zone = '') {}

  private rebuildIndexes(): void {
    this.cropMap.clear();
    for (const c of this.crops) this.cropMap.set(c.id, c);
    this.animalMap.clear();
    for (const a of this.animals) this.animalMap.set(a.id, a);
  }

  async refresh(): Promise<void> {
    // 主源：原软件下载的本地 XML（确定性）
    const loc = localXml();
    if (loc.crops) this.crops = parseCrops(loc.crops, loc.ncData);
    if (loc.animals) this.animals = parseAnimals(loc.animals);
    if (loc.other) {
      const otherMeta = parseOtherXml(loc.other);
      this.fishMap = otherMeta.fishes;
      this.recipeMap = otherMeta.recipes;
      this.stoneMap = otherMeta.stones;
    }
    this.rebuildIndexes();
    // 升级源：远程（仅在本地缺失时或远程返回有效数据时补充）
    if (!this.crops.length || !this.animals.length) {
      for (let attempt = 0; attempt < 3; attempt++) {
        const [cropRes, animalRes] = await Promise.allSettled([
          httpGetText(`http://appimg.qq.com/happyfarm/data/crop_data.xml`),
          httpGetText(`http://appimg.qq.com/mc/data/animal.xml`),
        ]);
        if (cropRes.status === 'fulfilled') {
          const p = parseCrops(cropRes.value, loc.ncData);
          if (p.length) this.crops = p;
        }
        if (animalRes.status === 'fulfilled') {
          const p = parseAnimals(animalRes.value);
          if (p.length) this.animals = p;
        }
        this.rebuildIndexes();
        if (this.crops.length && this.animals.length) break;
        await new Promise(r => setTimeout(r, 2000));
      }
    }
    this.lastFetch = Date.now();
  }

  crop(id: number): CropInfo | undefined { return this.cropMap.get(id) ?? this.crops.find(c => c.id === id); }
  animal(id: number): AnimalInfo | undefined { return this.animalMap.get(id) ?? this.animals.find(a => a.id === id); }
  fish(id: number): FishInfo | undefined { return this.fishMap.get(id); }
  recipe(id: number): WorkRecipeInfo | undefined { return this.recipeMap.get(id); }
  stone(id: number): DeepSeaStoneInfo | undefined { return this.stoneMap.get(id); }
}

function extractEmbeddedCropsJson(xml: string | null): Map<number, {
  name?: string;
  lv?: number;
  harvestNum?: number;
  matureSeconds?: number;
  stageTexts?: string[];
}> {
  const map = new Map<number, {
    name?: string;
    lv?: number;
    harvestNum?: number;
    matureSeconds?: number;
    stageTexts?: string[];
  }>();
  if (!xml) return map;
  const start = xml.indexOf('{"crops":');
  if (start === -1) return map;
  const end = xml.indexOf(']]>', start);
  const slice = end > start ? xml.slice(start, end) : xml.slice(start);
  try {
    const parsed = JSON.parse(slice) as { crops?: Array<Record<string, unknown>> };
    for (const item of parsed.crops ?? []) {
      const id = Number(item.id);
      if (!Number.isFinite(id) || id <= 0) continue;
      const growArr = String(item.cropGrow ?? '')
        .split(',')
        .map(x => parseInt(x.trim(), 10))
        .filter(n => Number.isFinite(n) && n > 0 && n < 1_000_000_000);
      const matureSeconds = growArr.length ? growArr[growArr.length - 1] : 0;
      const stageTexts = String(item.nextText ?? '')
        .split(',')
        .map(s => s.trim())
        .filter(Boolean);
      map.set(id, {
        name: typeof item.name === 'string' && item.name ? item.name : undefined,
        lv: Number.isFinite(Number(item.lv)) ? Number(item.lv) : undefined,
        harvestNum: Number.isFinite(Number(item.harvestNum)) ? Number(item.harvestNum) : undefined,
        matureSeconds: matureSeconds || undefined,
        stageTexts: stageTexts.length ? stageTexts : undefined,
      });
    }
  } catch { /* ignore malformed CDATA */ }
  return map;
}

export function parseCrops(xml: string, ncDataXml: string | null = null): CropInfo[] {
  const metaA = extractEmbeddedCropsJson(xml);
  const metaB = extractEmbeddedCropsJson(ncDataXml);
  const byId = new Map<number, CropInfo>();
  const re = /<crop\b([^>]*)\/?>/g;
  let m: RegExpExecArray | null;
  while ((m = re.exec(xml))) {
    const t = m[1];
    const id = parseInt(attr(t, 'id') || attr(t, 'cropid'), 10);
    if (!id) continue;
    const ext = metaB.get(id) ?? metaA.get(id);
    const matureSeconds = ext?.matureSeconds ?? 0;
    byId.set(id, {
      id,
      name: ext?.name ?? CROP_NAMES[String(id)] ?? attr(t, 'name'),
      level: ext?.lv,
      harvestNum: ext?.harvestNum,
      matureSeconds: matureSeconds || undefined,
      stageTexts: ext?.stageTexts,
      growMinutes: matureSeconds ? Math.round(matureSeconds / 60) : (parseInt(attr(t, 'grow') || attr(t, 'time'), 10) || 0),
      harvestExp: parseInt(attr(t, 'hangup') || attr(t, 'exp'), 10) || 0,
      harvestMoney: parseInt(attr(t, 'money') || attr(t, 'coin'), 10) || 0,
      clearExp: parseInt(attr(t, 'clearExp'), 10) || 0,
      clearMoney: parseInt(attr(t, 'clearMoney'), 10) || 0,
      seedPrice: parseInt(attr(t, 'price'), 10) || 0,
      sellPrice: parseInt(attr(t, 'sale') || attr(t, 'sell'), 10) || 0,
      output: parseInt(attr(t, 'output'), 10) || 0,
    });
  }
  for (const [id, ext] of [...metaA.entries(), ...metaB.entries()]) {
    if (byId.has(id)) continue;
    const matureSeconds = ext.matureSeconds ?? 0;
    byId.set(id, {
      id,
      name: ext.name ?? CROP_NAMES[String(id)] ?? `作物#${id}`,
      level: ext.lv,
      harvestNum: ext.harvestNum,
      matureSeconds: matureSeconds || undefined,
      stageTexts: ext.stageTexts,
      growMinutes: matureSeconds ? Math.round(matureSeconds / 60) : 0,
      harvestExp: 0,
      harvestMoney: 0,
      clearExp: 0,
      clearMoney: 0,
      seedPrice: 0,
      sellPrice: 0,
    });
  }
  return Array.from(byId.values());
}

export function parseAnimals(xml: string): AnimalInfo[] {
  const out: AnimalInfo[] = [];
  const re = /<animal\b([^>]*)>([\s\S]*?)<\/animal>|<animal\b([^>]*)\/>/g;
  let m: RegExpExecArray | null;
  while ((m = re.exec(xml))) {
    const t = m[1] ?? m[3] ?? '';
    const inner = m[2] ?? '';
    const id = parseInt(attr(t, 'id') || attr(t, 'animalid'), 10);
    if (!id) continue;
    const nextTextMatch = inner.match(/<nextText\b[^>]*value="([^"]*)"/);
    const nextTimeMatch = inner.match(/<nextTime\b[^>]*value="([^"]*)"/);
    const stageTexts = nextTextMatch
      ? nextTextMatch[1].split(',').map(s => s.trim()).filter(Boolean)
      : undefined;
    const nextTimes = nextTimeMatch
      ? nextTimeMatch[1].split(',').map(s => parseInt(s.trim(), 10)).filter(n => Number.isFinite(n))
      : undefined;
    const totalSec = nextTimes?.reduce((a, b) => a + b, 0) ?? 0;
    const houseAttr = attr(t, 'house');
    out.push({
      id,
      name: attr(t, 'name'),
      house: houseAttr.includes('棚') || houseAttr === 'pe' ? 'pe' : 'wo',
      level: parseInt(attr(t, 'cLevel') || attr(t, 'level'), 10) || 0,
      stageTexts,
      nextTimes,
      buyPrice: parseInt(attr(t, 'price') || attr(t, 'buy'), 10) || 0,
      produceMinutes: totalSec ? Math.round(totalSec / 60) : (parseInt(attr(t, 'grow') || attr(t, 'time'), 10) || 0),
      produceExp: parseInt(attr(t, 'exp'), 10) || 0,
      produceMoney: parseInt(attr(t, 'money') || attr(t, 'coin'), 10) || 0,
    });
  }
  return out;
}

function extractCdataJson(xml: string, tag: string): Record<string, unknown> | null {
  const re = new RegExp(`<${tag}\\b[^>]*>\\s*<!\\[CDATA\\[([\\s\\S]*?)\\]\\]>\\s*</${tag}>`);
  const m = xml.match(re);
  if (!m) return null;
  try {
    return JSON.parse(m[1]) as Record<string, unknown>;
  } catch {
    return null;
  }
}

export function parseOtherXml(xml: string): {
  fishes: Map<number, FishInfo>;
  recipes: Map<number, WorkRecipeInfo>;
  stones: Map<number, DeepSeaStoneInfo>;
} {
  const fishes = new Map<number, FishInfo>();
  const recipes = new Map<number, WorkRecipeInfo>();
  const stones = new Map<number, DeepSeaStoneInfo>();

  const wp = extractCdataJson(xml, 'waterPool');
  const fishList = Array.isArray(wp?.fish_info) ? wp.fish_info : [];
  for (const item of fishList) {
    if (!item || typeof item !== 'object') continue;
    const rec = item as Record<string, unknown>;
    const id = Number(rec.id);
    if (!Number.isFinite(id) || id <= 0) continue;
    fishes.set(id, {
      id,
      name: String(rec.crop_name ?? rec.name ?? `成鱼#${id}`).trim(),
      level: Number(rec.lock_level ?? rec.pool_lv ?? 0) || 0,
      buyPrice: Number(rec.price ?? 0) || 0,
      sellPrice: Number(rec.sale ?? 0) || 0,
    });
  }

  const formulaMap = new Map<number, { level: number; desc: string; name: string }>();
  const fm = extractCdataJson(xml, 'formula');
  const fmList = Array.isArray(fm?.formula) ? fm.formula : [];
  for (const item of fmList) {
    if (!item || typeof item !== 'object') continue;
    const rec = item as Record<string, unknown>;
    const id = Number(rec.id);
    if (!Number.isFinite(id) || id <= 0) continue;
    formulaMap.set(id, {
      level: Number(rec.unlock_level ?? 0) || 0,
      desc: String(rec.desc ?? '').trim(),
      name: String(rec.name ?? '').trim(),
    });
  }

  const sp = extractCdataJson(xml, 'squareProduct');
  const spList = Array.isArray(sp?.squareProduct) ? sp.squareProduct : [];
  for (const item of spList) {
    if (!item || typeof item !== 'object') continue;
    const rec = item as Record<string, unknown>;
    const id = Number(rec.id);
    if (!Number.isFinite(id) || id <= 0) continue;
    const fmeta = formulaMap.get(id);
    recipes.set(id, {
      id,
      name: String(rec.name ?? fmeta?.name ?? `成品#${id}`).trim(),
      level: fmeta?.level ?? 0,
      sellPrice: Number(rec.sale_coupon ?? rec.price ?? 0) || 0,
      desc: String(rec.desc ?? fmeta?.desc ?? '').replace(/\r?\n/g, ' ').trim(),
    });
  }

  const areaByItem = new Map<number, string[]>();
  const me = extractCdataJson(xml, 'marineExplore');
  const meList = Array.isArray(me?.marineExplore) ? me.marineExplore : [];
  for (const item of meList) {
    if (!item || typeof item !== 'object') continue;
    const rec = item as Record<string, unknown>;
    const areaName = String(rec.name ?? '').trim();
    if (!areaName) continue;
    for (let k = 1; k <= 6; k++) {
      const oid = Number(rec[`output${k}`]);
      if (Number.isFinite(oid) && oid > 0) {
        const arr = areaByItem.get(oid) ?? [];
        if (!arr.includes(areaName)) arr.push(areaName);
        areaByItem.set(oid, arr);
      }
    }
  }

  const vt = extractCdataJson(xml, 'virtual');
  const vtRaw = Array.isArray(vt?.virtual) ? vt.virtual : [];
  const flatVt: Array<Record<string, unknown>> = [];
  for (const entry of vtRaw) {
    if (Array.isArray(entry)) {
      for (const sub of entry) {
        if (sub && typeof sub === 'object') flatVt.push(sub as Record<string, unknown>);
      }
    } else if (entry && typeof entry === 'object') {
      flatVt.push(entry as Record<string, unknown>);
    }
  }
  for (const rec of flatVt) {
    const id = Number(rec.id);
    if (!Number.isFinite(id) || id <= 0) continue;
    const desc = String(rec.desc ?? '').trim();
    const depthMatch = desc.match(/所需深度[：:]\s*([^\s；;]+)/);
    const areaMatch = desc.match(/产出途径[：:]\s*([^\s；;]+)/);
    const areas = areaByItem.get(id);
    stones.set(id, {
      id,
      name: String(rec.name ?? `矿石#${id}`).trim(),
      depth: depthMatch ? depthMatch[1] : '—',
      area: areas?.length ? areas.join(' / ') : (areaMatch ? areaMatch[1] : '深海探险'),
      desc,
    });
  }

  return { fishes, recipes, stones };
}