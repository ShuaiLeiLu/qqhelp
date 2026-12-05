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

/** 原软件运行时下载的官方 XML（xml/crop.xml、xml/animal.xml）—— 主数据源，免网络抖动 */
function localXml(): { crops: string | null; animals: string | null } {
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
      const ap = join(c, 'animal.xml');
      return { crops: readFileSync(cp, 'utf-8'), animals: existsSync(ap) ? readFileSync(ap, 'utf-8') : null };
    }
  }
  return { crops: null, animals: null };
}
export interface CropInfo {
  id: number;
  name: string;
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
  buyPrice: number;
  produceMinutes: number;
  produceExp: number;
  produceMoney: number;
}

/** 极简 XML 字段抽取（避免引入解析器依赖；结构同 crop_data.xml 的 <crop …/> 行） */
function attr(tag: string, name: string): string {
  const m = tag.match(new RegExp(`${name}\\s*=\\s*"([^"]*)"`));
  return m ? m[1] : '';
}

export class GameData {
  crops: CropInfo[] = [];
  animals: AnimalInfo[] = [];
  activityRaw = '';
  lastFetch = 0;

  constructor(private zone = '') {}

  async refresh(): Promise<void> {
    // 主源：原软件下载的本地 XML（确定性）
    const loc = localXml();
    if (loc.crops) this.crops = parseCrops(loc.crops);
    if (loc.animals) this.animals = parseAnimals(loc.animals);
    // 升级源：远程（成功才覆盖；内部重试）
    for (let attempt = 0; attempt < 3; attempt++) {
      const [cropRes, animalRes] = await Promise.allSettled([
        httpGetText(`http://appimg.qq.com/happyfarm/data/crop_data.xml`),
        httpGetText(`http://appimg.qq.com/mc/data/animal.xml`),
      ]);
      if (cropRes.status === 'fulfilled') {
        const p = parseCrops(cropRes.value);
        if (p.length) this.crops = p;
      }
      if (animalRes.status === 'fulfilled') {
        const p = parseAnimals(animalRes.value);
        if (p.length) this.animals = p;
      }
      if (this.crops.length && this.animals.length) break;
      await new Promise(r => setTimeout(r, 2000));
    }
    this.lastFetch = Date.now();
  }

  crop(id: number): CropInfo | undefined { return this.crops.find(c => c.id === id); }
  animal(id: number): AnimalInfo | undefined { return this.animals.find(a => a.id === id); }
}

export function parseCrops(xml: string): CropInfo[] {
  const out: CropInfo[] = [];
  const re = /<crop\b([^>]*)\/?>/g;
  let m: RegExpExecArray | null;
  while ((m = re.exec(xml))) {
    const t = m[1];
    const id = parseInt(attr(t, 'id') || attr(t, 'cropid'), 10);
    if (!id) continue;
    out.push({
      id,
      name: CROP_NAMES[String(id)] ?? attr(t, 'name'),
      growMinutes: parseInt(attr(t, 'grow') || attr(t, 'time'), 10) || 0,
      harvestExp: parseInt(attr(t, 'hangup') || attr(t, 'exp'), 10) || 0,
      harvestMoney: parseInt(attr(t, 'money') || attr(t, 'coin'), 10) || 0,
      clearExp: parseInt(attr(t, 'clearExp'), 10) || 0,
      clearMoney: parseInt(attr(t, 'clearMoney'), 10) || 0,
      seedPrice: parseInt(attr(t, 'price'), 10) || 0,
      sellPrice: parseInt(attr(t, 'sale') || attr(t, 'sell'), 10) || 0,
      output: parseInt(attr(t, 'output'), 10) || 0,
    });
  }
  return out;
}

export function parseAnimals(xml: string): AnimalInfo[] {
  const out: AnimalInfo[] = [];
  const re = /<animal\b([^>]*)\/?>/g;
  let m: RegExpExecArray | null;
  while ((m = re.exec(xml))) {
    const t = m[1];
    const id = parseInt(attr(t, 'id') || attr(t, 'animalid'), 10);
    if (!id) continue;
    out.push({
      id,
      name: attr(t, 'name'),
      house: (attr(t, 'house') || '').includes('棚') || attr(t, 'house') === 'pe' ? 'pe' : 'wo',
      buyPrice: parseInt(attr(t, 'price') || attr(t, 'buy'), 10) || 0,
      produceMinutes: parseInt(attr(t, 'grow') || attr(t, 'time'), 10) || 0,
      produceExp: parseInt(attr(t, 'exp'), 10) || 0,
      produceMoney: parseInt(attr(t, 'money') || attr(t, 'coin'), 10) || 0,
    });
  }
  return out;
}