/**
 * 原生模块：牧场综合增强
 * 严格忠实官方 {!mc} / {!nc} CGI 协议：
 *  1. 养殖增强：图鉴点亮/翻牌/兑换/领奖 (cgi_new_handbox)、金钻兑换 (type=1..8)、福袋开启 (350~353)、道具/黄金动物卡 (248/249/250/251) 与黄金卡罐头贪心秒熟
 *  2. 饲养大厅增强：快速筛选好友大厅抚摸 (cgi_get_Exp optflag=4 + cgi_pasture_high_animal_help)
 *  3. 栖息大树增强：筛选好友求助飞鸟与收取 (cgi_bird_index + cgi_farm_getstatus_filter op=5)
 *  4. 偷好友产物增强：快速筛可偷好友 (cgi_get_Exp optflag=1) + 一键偷取 (cgi_steal_product) + 帮抓生产 (cgi_post_product)
 */
import type { GameData } from '../../qq/gamedata.js';
import type { AtlasExchangeInput, GoldCardMatureInput } from '../nativeContracts.js';
import type { NativeModuleContext, NativeMetric, NativeRow } from '../nativeSubsystems.js';

export interface RanchEnhancementsConfig {
  goldCardBookOnly?: boolean;
  birdFriendHelp?: boolean;
  birdFriendHelpTypes?: number[];
  friendProduceHelp?: boolean;
  warehouseSellKeep?: number;
  showFreeStaminaOnly?: boolean;
}

export type RanchEnhancedContext = Pick<
  NativeModuleContext,
  'qq' | 'uId' | 'cgi' | 'ranch' | 'log' | 'noteAction' | 'onAuthExpired'
> & {
  accountId?: number;
  gamedata?: GameData;
  nowSec?: () => number;
  ranchEnhancements?: RanchEnhancementsConfig;
};

export interface RanchAtlasBookRow {
  itemId: number;
  name: string;
  chapterName: string;
  houseLabel: string;
  type: number;
  volume: number;
  chapter: number;
  level: number;
  lit: boolean;
  maxStar: boolean;
  harvest: number;
  inPasture: number;
  bagCount: number;
  green: number;
  blue: number;
  red: number;
}

export interface RanchAtlasBookState {
  ok: boolean;
  authExpired?: boolean;
  message?: string;
  green: number;
  blue: number;
  red: number;
  goldCardCount: number;
  goldCardExpiry: number;
  rows: RanchAtlasBookRow[];
}

const CANNED_FOOD_TABLE = [
  { tId: 1, name: '普通罐头', time: 10800, singleUse: true },
  { tId: 2, name: '高速罐头', time: 28800, singleUse: true },
  { tId: 3, name: '极速罐头', time: 43200, singleUse: true },
  { tId: 4, name: '迷你罐头', time: 3600, singleUse: true },
  { tId: 30, name: '迷你有机罐头', time: 3600, singleUse: false },
  { tId: 31, name: '普通有机罐头', time: 10800, singleUse: false },
  { tId: 32, name: '高速有机罐头', time: 28800, singleUse: false },
  { tId: 33, name: '极速有机罐头', time: 43200, singleUse: false },
  { tId: 36, name: '工坊有机罐头', time: 60, singleUse: false },
] as const;

export const JINGZUAN_EXCHANGE_TYPES: Record<number, string> = {
  1: '招财猫',
  2: '蝴蝶',
  3: '金蟾',
  4: '富贵竹',
  5: '蘑菇',
  6: '招财树',
  7: '金钱龟',
  8: '貔貅',
};

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));
const rec = (v: unknown): Record<string, unknown> =>
  v && typeof v === 'object' ? (v as Record<string, unknown>) : {};
const num = (v: unknown, def = 0): number => {
  const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
  return Number.isFinite(n) ? n : def;
};
const arr = (v: unknown): Array<Record<string, unknown>> =>
  Array.isArray(v) ? v.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object')) : [];

function parseIntList(raw: string): number[] {
  return String(raw || '')
    .split(/[,，;；\s/|]+/)
    .map((s) => parseInt(s.trim(), 10))
    .filter((n) => Number.isFinite(n) && n > 0);
}

export interface RanchEnhancedResult {
  ok: boolean;
  authExpired?: boolean;
  actions: number;
  summary: string;
}

/** 1. 养殖增强（图鉴翻牌/金钻兑换/福袋 350..353/黄金卡 249 与罐头秒熟/道具 248..251） */
export async function runRanchAquaEnhanced(ctx: RanchEnhancedContext): Promise<RanchEnhancedResult> {
  const r = ctx.ranch;
  const uIdx = ctx.uId || ctx.qq;
  let actions = 0;
  const notes: string[] = [];

  // 1.1 金钻兑换 (type 1..8)
  for (const t of parseIntList(r.mcJingzuanExchangeTypes)) {
    if (t < 1 || t > 8) continue;
    const res = await ctx.cgi.callShark('mc', 'cgi_new_handbox', { act: 'exchange', type: t });
    actions++;
    if (res.authExpired) {
      ctx.onAuthExpired(res.message);
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    if (num(rec(res.data).ecode, 1) === 0 || num(rec(res.data).code) === 1) {
      notes.push(`金钻换${JINGZUAN_EXCHANGE_TYPES[t]}✓`);
    }
    await sleep(200);
  }

  // 1.2 图鉴翻牌与查询
  if (r.mcAutoBookExchange) {
    await ctx.cgi.callShark('mc', 'cgi_new_handbox', { act: 'index', uin: ctx.qq, uid: uIdx });
    const rPai = await ctx.cgi.callShark('mc', 'cgi_new_handbox', { act: 'pai_open', type: 1 });
    actions += 2;
    if (rPai.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(rec(rPai.data).ecode, 1) === 0) notes.push('图鉴翻牌✓');
  }

  // 1.3 牧场虚拟道具：开启福袋 (350~353) / 使用黄金动物卡 (249) 与指定道具 (248/250/251)
  const rVt = await ctx.cgi.callShark('nc', 'cgi_farm_get_virtualtools', { appid: 358 });
  actions++;
  if (rVt.authExpired) {
    ctx.onAuthExpired(rVt.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  const vtRec = rec(rVt.data);
  const tools = arr(vtRec.virtualtool ?? vtRec.list ?? vtRec.tools ?? rVt.data);

  if (r.mcAutoLuckyBag) {
    const wantedBags = parseIntList(r.mcLuckyBagIds);
    const bagSet = new Set(wantedBags.length ? wantedBags : [350, 351, 352, 353]);
    let opened = 0;
    for (const t of tools) {
      const id = num(t.id ?? t.tId);
      const cnt = num(t.num ?? t.amount);
      if (cnt > 0 && bagSet.has(id) && id >= 350 && id <= 353) {
        const rFd = await ctx.cgi.callShark('mc', 'cgi_pasture_altas_fudai', { num: cnt, type: id - 350 });
        actions++;
        if (rFd.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        if (num(rec(rFd.data).ecode, 1) === 0) opened += cnt;
      }
    }
    if (opened > 0) notes.push(`开福袋×${opened}`);
  }

  // 使用黄金动物卡 (249) + 秒熟
  let goldCardUsed = false;
  if (r.mcAutoGoldCard) {
    const gc = tools.find((t) => num(t.id ?? t.tId) === 249);
    const cnt = num(gc?.num ?? gc?.amount);
    if (cnt > Math.max(0, num(r.mcGoldCardMin))) {
      const rUse = await ctx.cgi.callShark('nc', 'cgi_farm_virtualtool_exchange', { num: 1, id: 249, appid: 358 });
      actions++;
      if (rUse.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      if (num(rec(rUse.data).ecode, 1) === 0) {
        goldCardUsed = true;
        notes.push('用黄金卡×1');
      }
    }
  }

  // 使用额外道具 (如 248 双倍经验 / 250 中级幼崽 / 251 高级幼崽)
  for (const pid of parseIntList(r.mcAutoUsePropIds)) {
    const tool = tools.find((t) => num(t.id ?? t.tId) === pid);
    const cnt = num(tool?.num ?? tool?.amount);
    if (cnt > 0) {
      const rUse = await ctx.cgi.callShark('nc', 'cgi_farm_virtualtool_exchange', { num: 1, id: pid, appid: 358 });
      actions++;
      if (num(rec(rUse.data).ecode, 1) === 0) notes.push(`用道具#${pid}`);
    }
  }

  // 黄金卡期间罐头贪心秒熟
  if (r.mcGoldCardMature && goldCardUsed) {
    const [rEnter, rPkg] = await Promise.all([
      ctx.cgi.callShark('mc', 'cgi_enter', {}),
      ctx.cgi.callShark('mc', 'cgi_get_package', {}),
    ]);
    actions += 2;
    const animals = arr(rec(rEnter.data).animal);
    const cans = arr(rec(rPkg.data).tool ?? rec(rPkg.data).list)
      .filter((t) => /罐头/.test(String(t.tName ?? t.name ?? '')) && num(t.num ?? t.amount) > 0);
    if (cans.length > 0) {
      const canId = num(cans[0].tId ?? cans[0].id);
      let fed = 0;
      for (const a of animals.slice(0, 12)) {
        const serial = num(a.serial);
        if (!serial) continue;
        const rFed = await ctx.cgi.callShark('mc', 'cgi_feedcan', { tid: canId, serial, num: 1 });
        actions++;
        if (num(rec(rFed.data).ecode, 1) === 0) fed++;
        await sleep(180);
      }
      if (fed > 0) notes.push(`秒熟喂罐×${fed}`);
    }
  }

  ctx.noteAction('牧场养殖增强');
  const summary = notes.length ? notes.join(' · ') : '养殖增强已巡检';
  ctx.log('ranch', `[牧场·养殖增强] ${summary}`);
  return { ok: true, actions, summary };
}

/** 2. 饲养大厅好友抚摸 + 栖息大树收好友飞鸟/求助 + 偷好友产物(含帮抓生产) */
export async function runRanchFriendInteractions(ctx: RanchEnhancedContext): Promise<RanchEnhancedResult> {
  const r = ctx.ranch;
  let actions = 0;
  const notes: string[] = [];

  const rFl = await ctx.cgi.callShark('mc', 'cgi_farm_getFriendList', { act: 'mc', mod: 'friend', user: 'true' });
  actions++;
  if (rFl.authExpired) {
    ctx.onAuthExpired(rFl.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  const friends = arr(rFl.data);
  const sample = friends.slice(0, 40);
  const uidList = sample.map((f) => num(f.uId ?? f.uid)).filter((n) => n > 0);

  // 2.1 饲养大厅好友抚摸 (cgi_get_Exp optflag=4)
  if (r.mcHallFriendHelp && uidList.length > 0) {
    const rExp = await ctx.cgi.callShark('mc', 'cgi_get_Exp', {
      expflag: 0,
      optflag: 4,
      uidlist: uidList.join(','),
    });
    actions++;
    if (rExp.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    const petMap = rec(rExp.data);
    let petted = 0;
    for (const f of sample) {
      if (petted >= 5) break;
      const fUid = num(f.uId ?? f.uid);
      const fUin = num(f.uin);
      if (!fUid || !num(petMap[String(fUid)])) continue;
      const rHall = await ctx.cgi.callShark('mc', 'cgi_pasture_high_animal_index', {
        regist: 0,
        uin: fUin,
        uId: fUid,
      });
      actions++;
      const slots = arr(rec(rHall.data).animal ?? rec(rHall.data).list);
      for (let j = 0; j < slots.length && petted < 5; j++) {
        const aid = num(slots[j].aid ?? slots[j].id);
        if (!aid) continue;
        const rHelp = await ctx.cgi.callShark('mc', 'cgi_pasture_high_animal_help', {
          aid,
          index: j + 1,
          uin: fUin,
          uId: fUid,
        });
        actions++;
        if (num(rec(rHelp.data).ecode, 1) === 0) petted++;
        await sleep(200);
      }
    }
    if (petted > 0) notes.push(`抚摸大厅×${petted}`);
  }

  // 2.2 栖息大树收好友飞鸟 & 筛选求助飞鸟
  if (r.autoCallFlyHelp) {
    const rFget = await ctx.cgi.callShark('mc', 'cgi_bird_index', { act: 'fget' });
    actions++;
    if (num(rec(rFget.data).ecode, 1) === 0) notes.push('收助飞鸟✓');
    if (sample.length > 0) {
      const rStat = await ctx.cgi.callShark('mc', 'cgi_farm_getstatus_filter', {
        op: 5,
        friend_uins: sample.map((f) => num(f.uin)).filter(Boolean).join(','),
        friend_uids: uidList.join(','),
      });
      actions++;
      const cand = arr(rec(rStat.data).list ?? rStat.data).sort((a, b) => num(b.lv) - num(a.lv))[0];
      if (cand && num(cand.uin) > 0) {
        const rPut = await ctx.cgi.callShark('mc', 'cgi_bird_index', { act: 'fput', fuin: num(cand.uin) });
        actions++;
        if (num(rec(rPut.data).ecode, 1) === 0) notes.push('请求飞鸟帮助✓');
      }
    }
  }

  // 2.3 偷好友产物 (cgi_get_Exp optflag=1 + cgi_steal_product + 帮抓 cgi_post_product)
  if (r.mcStealHelpProduce && uidList.length > 0) {
    const rExp = await ctx.cgi.callShark('mc', 'cgi_get_Exp', {
      expflag: 0,
      optflag: 1,
      uidlist: uidList.join(','),
    });
    actions++;
    if (rExp.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    const stealMap = rec(rExp.data);
    let stolen = 0;
    let helped = 0;
    for (const f of sample.slice(0, 20)) {
      const fUid = num(f.uId ?? f.uid);
      if (!fUid) continue;
      if (num(stealMap[String(fUid)]) > 0) {
        const rSt = await ctx.cgi.callShark('mc', 'cgi_steal_product', {
          type: -1,
          uId: fUid,
          nick: ctx.qq,
          version: 1,
        });
        actions++;
        if (rSt.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        if (num(rec(rSt.data).ecode, 1) === 0) stolen++;
        await sleep(220);
      } else if (helped < 5) {
        const rPost = await ctx.cgi.callShark('mc', 'cgi_post_product', { uId: fUid });
        actions++;
        if (num(rec(rPost.data).ecode, 1) === 0) helped++;
        await sleep(180);
      }
    }
    if (stolen || helped) notes.push(`偷产物×${stolen}/帮抓×${helped}`);
  }

  ctx.noteAction('牧场好友互动增强');
  const summary = notes.length ? notes.join(' · ') : '好友互动增强巡检完成';
  ctx.log('ranch', `[牧场·好友增强] ${summary}`);
  return { ok: true, actions, summary };
}

/** 3. 读取原生牧场图鉴面板数据（在养数、背包幼崽、收获历史、玛瑙材料、黄金卡库存） */
export async function fetchRanchAtlasBook(ctx: RanchEnhancedContext): Promise<RanchAtlasBookState> {
  const uIdx = ctx.uId || ctx.qq;
  const [rEnter, rBook, rPkg, rVt, rHist] = await Promise.all([
    ctx.cgi.callShark('mc', 'cgi_enter', {}),
    ctx.cgi.callShark('mc', 'cgi_new_handbox', { act: 'index', uin: ctx.qq, uid: uIdx }),
    ctx.cgi.callShark('mc', 'cgi_get_package', {}),
    ctx.cgi.callShark('nc', 'cgi_farm_get_virtualtools', { appid: 358 }),
    ctx.cgi.callShark('mc', 'cgi_get_rep_history', {}),
  ]);
  if ([rEnter, rBook, rPkg, rVt, rHist].some((x) => x.authExpired)) {
    ctx.onAuthExpired('授权已过期');
    return { ok: false, authExpired: true, message: '授权已过期', green: 0, blue: 0, red: 0, goldCardCount: 0, goldCardExpiry: 0, rows: [] };
  }

  const enterRec = rec(rEnter.data);
  const bookRec = rec(rBook.data);
  const vtRec = rec(rVt.data);
  const pastureCounts = new Map<number, number>();
  for (const a of arr(enterRec.animal)) {
    const cid = num(a.cId ?? a.id);
    if (cid > 0) pastureCounts.set(cid, (pastureCounts.get(cid) ?? 0) + 1);
  }
  const bagCounts = new Map<number, number>();
  const pkgRows = Array.isArray(rPkg.data) ? arr(rPkg.data) : arr(rec(rPkg.data).list ?? rec(rPkg.data).package);
  for (const item of pkgRows) {
    if (num(item.type) !== 9) continue;
    const tid = num(item.tId ?? item.cId ?? item.id);
    if (tid > 0) bagCounts.set(tid, (bagCounts.get(tid) ?? 0) + num(item.amount ?? item.num));
  }
  const harvestCounts = new Map<number, number>();
  const histRows = Array.isArray(rHist.data) ? arr(rHist.data) : arr(rec(rHist.data).list);
  for (const h of histRows) {
    const rawCid = num(h.cId ?? h.id);
    const cid = rawCid >= 10000 ? rawCid - 10000 : rawCid;
    if (cid > 0) harvestCounts.set(cid, Math.max(harvestCounts.get(cid) ?? 0, num(h.harvest)));
  }

  const tools = arr(vtRec.virtualtool ?? vtRec.list ?? vtRec.tools ?? rVt.data);
  const gcTool = tools.find((t) => num(t.id ?? t.tId) === 249);
  const goldCardCount = num(gcTool?.num ?? gcTool?.amount);
  const goldCardExpiry = num(enterRec.c249);

  const rows: RanchAtlasBookRow[] = [];
  const chapters = ctx.gamedata?.ranchGoldBookChapters?.() ?? [];
  for (const ch of chapters) {
    const houseLabel = ch.type === 1 ? '窝' : ch.type === 2 ? '棚' : `类${ch.type}`;
    for (const animal of ch.animals) {
      const harvest = harvestCounts.get(animal.id) ?? 0;
      const meta = ctx.gamedata?.animal?.(animal.id);
      rows.push({
        itemId: animal.id,
        name: meta?.name ?? `动物#${animal.id}`,
        chapterName: `${houseLabel}-${ch.volume}-${ch.chapter} ${ch.name}`,
        houseLabel,
        type: ch.type,
        volume: ch.volume,
        chapter: ch.chapter,
        level: animal.level,
        lit: harvest > 0,
        maxStar: harvest >= 10,
        harvest,
        inPasture: pastureCounts.get(animal.id) ?? 0,
        bagCount: bagCounts.get(animal.id) ?? 0,
        green: animal.green,
        blue: animal.blue,
        red: animal.red,
      });
    }
  }

  return {
    ok: rEnter.ok || rBook.ok,
    message: rBook.ok ? undefined : rBook.message,
    green: num(bookRec.green_mn),
    blue: num(bookRec.blue_mn),
    red: num(bookRec.red_mn),
    goldCardCount,
    goldCardExpiry,
    rows,
  };
}

/** 4. 图鉴兑换（须显式 confirmed: true，服务端重新拉取最新图鉴与材料余额校验，绝不信任客户端余额） */
export async function exchangeRanchAtlasBook(
  ctx: RanchEnhancedContext,
  input: Partial<AtlasExchangeInput>,
): Promise<RanchEnhancedResult> {
  if (input.confirmed !== true) {
    return { ok: false, actions: 0, summary: '图鉴兑换需要显式二次确认 (confirmed: true)' };
  }
  const items = Array.isArray(input.items)
    ? input.items.filter((it) => it && Number.isSafeInteger(it.itemId) && it.itemId > 0)
    : [];
  if (items.length === 0) {
    return { ok: false, actions: 0, summary: '请至少选择 1 项有效的图鉴兑换目标' };
  }

  const uIdx = ctx.uId || ctx.qq;
  let actions = 0;
  let succeeded = 0;
  let flipped = 0;

  // 服务端现读当前玛瑙余额，拒绝信任页面传入余额
  const rBook = await ctx.cgi.callShark('mc', 'cgi_new_handbox', { act: 'index', uin: ctx.qq, uid: uIdx });
  actions++;
  if (rBook.authExpired) {
    ctx.onAuthExpired(rBook.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  if (rBook.banUntil || rBook.freqCooldownUntil) return { ok: false, actions, summary: rBook.message };
  const bookRec = rec(rBook.data);
  let green = num(bookRec.green_mn, -1);
  let blue = num(bookRec.blue_mn, -1);
  let red = num(bookRec.red_mn, -1);
  const hasBalance = green >= 0 && blue >= 0 && red >= 0;

  const chapterByAnimal = new Map<number, { type: number; volume: number; chapter: number; level: number; green: number; blue: number; red: number; name: string }>();
  for (const ch of ctx.gamedata?.ranchGoldBookChapters?.() ?? []) {
    for (const a of ch.animals) {
      chapterByAnimal.set(a.id, {
        type: ch.type,
        volume: ch.volume,
        chapter: ch.chapter,
        level: a.level,
        green: a.green,
        blue: a.blue,
        red: a.red,
        name: ctx.gamedata?.animal?.(a.id)?.name ?? `动物#${a.id}`,
      });
    }
  }

  for (const req of items) {
    const count = Math.max(1, Math.min(10, Math.floor(Number(req.count ?? 1) || 1)));
    const chapterAnimal = chapterByAnimal.get(req.itemId);
    if (!chapterAnimal && req.itemId >= 1 && req.itemId <= 8) {
      for (let i = 0; i < count; i++) {
        const res = await ctx.cgi.callShark('mc', 'cgi_new_handbox', { act: 'exchange', type: req.itemId });
        actions++;
        if (res.authExpired) {
          ctx.onAuthExpired(res.message);
          return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        }
        if (res.banUntil || res.freqCooldownUntil) return { ok: false, actions, summary: res.message };
        const d = rec(res.data);
        if (num(d.ecode, 1) === 0 || num(d.code) === 1) succeeded++;
        else break;
      }
      continue;
    }

    if (!chapterAnimal) continue;
    for (let i = 0; i < count; i++) {
      if (hasBalance && (green < chapterAnimal.green || blue < chapterAnimal.blue || red < chapterAnimal.red)) break;
      const res = await ctx.cgi.callShark('mc', 'cgi_new_handbox', {
        act: 'dui',
        type: chapterAnimal.type,
        zj_index: chapterAnimal.volume,
        tj_index: chapterAnimal.chapter,
        level: chapterAnimal.level,
        id: req.itemId,
        uIdx,
        appid: 358,
      });
      actions++;
      if (res.authExpired) {
        ctx.onAuthExpired(res.message);
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      }
      if (res.banUntil || res.freqCooldownUntil) return { ok: false, actions, summary: res.message };
      const d = rec(res.data);
      if (num(d.ecode, 1) !== 0) break;
      succeeded++;
      if (hasBalance) {
        green -= chapterAnimal.green;
        blue -= chapterAnimal.blue;
        red -= chapterAnimal.red;
      }
      const freeCnt = Math.min(5, Math.max(0, num(d.free_cnt)));
      for (let f = 0; f < freeCnt; f++) {
        const rPai = await ctx.cgi.callShark('mc', 'cgi_new_handbox', { act: 'pai_open', type: 1 });
        actions++;
        if (rPai.authExpired) {
          ctx.onAuthExpired(rPai.message);
          return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        }
        if (num(rec(rPai.data).ecode, 1) === 0) flipped++;
      }
    }
  }

  ctx.noteAction('牧场图鉴兑换');
  const summary = succeeded > 0
    ? `图鉴兑换成功 ×${succeeded}${flipped > 0 ? ` · 翻牌 ×${flipped}` : ''}`
    : '未完成图鉴兑换（材料不足或无可兑目标）';
  ctx.log('ranch', `[牧场·图鉴兑换] ${summary}`);
  return { ok: succeeded > 0, actions, summary };
}

/** 5. 黄金动物卡(249)阈值使用 + 罐头贪心秒熟（须显式 confirmed: true） */
export async function runGoldCardInstantMature(
  ctx: RanchEnhancedContext,
  input: Partial<GoldCardMatureInput>,
): Promise<RanchEnhancedResult> {
  if (input.confirmed !== true) {
    return { ok: false, actions: 0, summary: '秒熟操作需要显式二次确认 (confirmed: true)' };
  }
  const now = ctx.nowSec ? ctx.nowSec() : Math.floor(Date.now() / 1000);
  let actions = 0;
  const notes: string[] = [];

  const [rEnter, rVt, rPkg] = await Promise.all([
    ctx.cgi.callShark('mc', 'cgi_enter', {}),
    ctx.cgi.callShark('nc', 'cgi_farm_get_virtualtools', { appid: 358 }),
    ctx.cgi.callShark('mc', 'cgi_get_package', {}),
  ]);
  actions += 3;
  if ([rEnter, rVt, rPkg].some((x) => x.authExpired)) {
    ctx.onAuthExpired('授权已过期');
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  const enterRec = rec(rEnter.data);
  const vtRec = rec(rVt.data);
  const tools = arr(vtRec.virtualtool ?? vtRec.list ?? vtRec.tools ?? rVt.data);

  // 检查黄金卡 249 阈值与生效期
  let goldenExpiry = num(enterRec.c249);
  if (ctx.ranch.mcAutoGoldCard && goldenExpiry <= now) {
    const gc = tools.find((t) => num(t.id ?? t.tId) === 249);
    const cnt = num(gc?.num ?? gc?.amount);
    if (cnt > Math.max(0, num(ctx.ranch.mcGoldCardMin))) {
      const rUse = await ctx.cgi.callShark('nc', 'cgi_farm_virtualtool_exchange', { num: 1, id: 249, appid: 358 });
      actions++;
      if (rUse.authExpired) {
        ctx.onAuthExpired(rUse.message);
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      }
      if (num(rec(rUse.data).ecode, 1) === 0) {
        goldenExpiry = now + 600;
        notes.push('使用黄金卡×1');
      }
    }
  }

  const allAnimals = arr(enterRec.animal);
  const bookOnly = Boolean(ctx.ranchEnhancements?.goldCardBookOnly);
  const bookAnimalIds = bookOnly
    ? new Set((ctx.gamedata?.ranchGoldBookChapters?.() ?? []).flatMap((ch) => ch.animals.map((a) => a.id)))
    : null;

  let targets = allAnimals.filter((a) => {
    const mature = num(a.status) === 6 && num(a.statusNext) === 6;
    return !mature && num(a.serial) > 0 && (num(a.buyTime) > 0 || num(a.growTimeNext) > 0);
  });
  if (input.animalId && input.animalId > 0 && !input.all) {
    targets = targets.filter((a) => num(a.serial) === input.animalId || num(a.cId) === input.animalId);
  } else if (bookAnimalIds && bookAnimalIds.size > 0) {
    targets = targets.filter((a) => bookAnimalIds.has(num(a.cId)));
  }

  if (targets.length === 0) {
    return { ok: true, actions, summary: notes.length ? `${notes.join(' · ')} · 无可秒熟动物` : '当前没有需要秒熟的动物' };
  }

  const pkgRows = Array.isArray(rPkg.data) ? arr(rPkg.data) : arr(rec(rPkg.data).tool ?? rec(rPkg.data).list);
  const canStock = new Map<number, number>();
  for (const row of pkgRows) {
    const tid = num(row.tId ?? row.id);
    const amount = num(row.amount ?? row.num);
    if (tid > 0 && amount > 0) canStock.set(tid, (canStock.get(tid) ?? 0) + amount);
  }

  let matured = 0;
  let totalCans = 0;
  for (const animal of targets.slice(0, 12)) {
    const serial = num(animal.serial);
    const remainSec = Math.max(60, num(animal.growTimeNext, 3600));
    // 贪心选罐头：单次罐头要求 time <= remainSec 浪费最小；多次有机罐头按 ceil(remain/time) 计算最小浪费
    let best: { tId: number; num: number; waste: number } | undefined;
    for (const def of CANNED_FOOD_TABLE) {
      const avail = canStock.get(def.tId) ?? 0;
      if (avail <= 0) continue;
      if (def.singleUse) {
        if (def.time <= remainSec) {
          const waste = remainSec - def.time;
          if (!best || waste < best.waste) best = { tId: def.tId, num: 1, waste };
        }
      } else {
        const useNum = Math.min(Math.ceil(remainSec / def.time), avail);
        const waste = Math.max(0, useNum * def.time - remainSec);
        if (!best || waste < best.waste) best = { tId: def.tId, num: useNum, waste };
      }
    }
    if (!best) continue;
    const rFeed = await ctx.cgi.callShark('mc', 'cgi_feedcan', { tid: best.tId, serial, num: best.num });
    actions++;
    if (rFeed.authExpired) {
      ctx.onAuthExpired(rFeed.message);
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    if (rFeed.banUntil || rFeed.freqCooldownUntil) return { ok: false, actions, summary: rFeed.message };
    if (num(rec(rFeed.data).ecode, 1) === 0) {
      matured++;
      totalCans += best.num;
      canStock.set(best.tId, Math.max(0, (canStock.get(best.tId) ?? 0) - best.num));
    }
  }

  if (matured > 0) notes.push(`秒熟 ${matured}/${targets.length} 只（耗罐头×${totalCans}）`);
  ctx.noteAction('牧场黄金卡秒熟');
  const summary = notes.length ? notes.join(' · ') : '没有可用罐头完成秒熟';
  ctx.log('ranch', `[牧场·秒熟] ${summary}`);
  return { ok: matured > 0 || notes.length > 0, actions, summary };
}

/** 6. 好友大厅快筛/定向抚摸 */
export async function runHallFriendHelp(ctx: RanchEnhancedContext, friendUid?: string): Promise<RanchEnhancedResult> {
  let actions = 0;
  let petted = 0;
  const targetUid = String(friendUid ?? '').trim();
  if (targetUid) {
    const rHall = await ctx.cgi.callShark('mc', 'cgi_pasture_high_animal_index', {
      regist: 0,
      uin: targetUid,
      uId: targetUid,
    });
    actions++;
    if (rHall.authExpired) {
      ctx.onAuthExpired(rHall.message);
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    const slots = arr(rec(rHall.data).animal ?? rec(rHall.data).list);
    for (let j = 0; j < slots.length && petted < 5; j++) {
      const aid = num(slots[j].aid ?? slots[j].id);
      if (!aid) continue;
      const rHelp = await ctx.cgi.callShark('mc', 'cgi_pasture_high_animal_help', {
        aid,
        index: j + 1,
        uin: targetUid,
        uId: targetUid,
      });
      actions++;
      if (rHelp.authExpired) {
        ctx.onAuthExpired(rHelp.message);
        return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      }
      if (num(rec(rHelp.data).ecode, 1) === 0) petted++;
    }
    const summary = petted > 0 ? `好友(${targetUid})大厅抚摸 ×${petted}` : `好友(${targetUid})无可抚摸高级动物`;
    ctx.noteAction('好友大厅抚摸');
    ctx.log('ranch', `[牧场·大厅抚摸] ${summary}`);
    return { ok: true, actions, summary };
  }
  return runRanchFriendInteractions({
    ...ctx,
    ranch: { ...ctx.ranch, mcHallFriendHelp: true, autoCallFlyHelp: false, mcStealHelpProduce: false },
  });
}

/** 7. 好友飞鸟快筛/定向求助 */
export async function runBirdFriendHelp(ctx: RanchEnhancedContext, friendUid?: string): Promise<RanchEnhancedResult> {
  let actions = 0;
  const notes: string[] = [];
  const rFget = await ctx.cgi.callShark('mc', 'cgi_bird_index', { act: 'fget' });
  actions++;
  if (rFget.authExpired) {
    ctx.onAuthExpired(rFget.message);
    return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  }
  if (num(rec(rFget.data).ecode, 1) === 0) notes.push('收助飞鸟✓');

  const targetUid = String(friendUid ?? '').trim();
  if (targetUid) {
    const rPut = await ctx.cgi.callShark('mc', 'cgi_bird_index', { act: 'fput', fuin: targetUid });
    actions++;
    if (rPut.authExpired) {
      ctx.onAuthExpired(rPut.message);
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    if (num(rec(rPut.data).ecode, 1) === 0) notes.push(`向(${targetUid})求助飞鸟✓`);
    const summary = notes.length ? notes.join(' · ') : '飞鸟求助已检查';
    ctx.noteAction('好友飞鸟求助');
    ctx.log('ranch', `[牧场·飞鸟求助] ${summary}`);
    return { ok: true, actions, summary };
  }

  return runRanchFriendInteractions({
    ...ctx,
    ranch: { ...ctx.ranch, mcHallFriendHelp: false, autoCallFlyHelp: true, mcStealHelpProduce: false },
  });
}

/** 8. 好友产物快筛/定向偷取与帮抓 */
export async function runFriendProduceHelp(ctx: RanchEnhancedContext, friendUid?: string): Promise<RanchEnhancedResult> {
  let actions = 0;
  const targetUid = String(friendUid ?? '').trim();
  if (targetUid) {
    let stolen = 0;
    let helped = 0;
    const rSt = await ctx.cgi.callShark('mc', 'cgi_steal_product', {
      type: -1,
      uId: targetUid,
      nick: ctx.qq,
      version: 1,
    });
    actions++;
    if (rSt.authExpired) {
      ctx.onAuthExpired(rSt.message);
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    if (num(rec(rSt.data).ecode, 1) === 0) stolen++;
    const rPost = await ctx.cgi.callShark('mc', 'cgi_post_product', { uId: targetUid });
    actions++;
    if (rPost.authExpired) {
      ctx.onAuthExpired(rPost.message);
      return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    }
    if (num(rec(rPost.data).ecode, 1) === 0) helped++;
    const summary = `好友(${targetUid}) 偷产物×${stolen}/帮抓×${helped}`;
    ctx.noteAction('好友产物互动');
    ctx.log('ranch', `[牧场·产物互动] ${summary}`);
    return { ok: true, actions, summary };
  }
  return runRanchFriendInteractions({
    ...ctx,
    ranch: { ...ctx.ranch, mcHallFriendHelp: false, autoCallFlyHelp: false, mcStealHelpProduce: true },
  });
}

/** 原生快照（供前端展示牧场综合增强实时状态） */
export async function fetchRanchEnhancedSnapshot(ctx: RanchEnhancedContext): Promise<{
  ok: boolean;
  authExpired?: boolean;
  message?: string;
  metrics: NativeMetric[];
  rows: NativeRow[];
}> {
  const [rEnter, rHall, rTree] = await Promise.all([
    ctx.cgi.callShark('mc', 'cgi_enter', {}),
    ctx.cgi.callShark('mc', 'cgi_pasture_high_animal_index', { regist: 1, uin: ctx.qq, uId: ctx.uId || ctx.qq }),
    ctx.cgi.callShark('mc', 'cgi_bird_index', { act: 'index', ownerId: ctx.uId || ctx.qq }),
  ]);
  if ([rEnter, rHall, rTree].some((x) => x.authExpired)) {
    ctx.onAuthExpired('授权已过期');
    return { ok: false, authExpired: true, message: '授权已过期', metrics: [], rows: [] };
  }
  const animals = arr(rec(rEnter.data).animal);
  const hallList = arr(rec(rHall.data).animal ?? rec(rHall.data).list);
  const birds = arr(rec(rTree.data).bird ?? rec(rTree.data).list);
  return {
    ok: rEnter.ok || rHall.ok,
    metrics: [
      { label: '在养动物', value: `${animals.length} 只` },
      { label: '饲养大厅', value: `${hallList.length} 只`, tone: 'orange' },
      { label: '栖息飞鸟', value: `${birds.length} 只`, tone: 'green' },
      { label: '帮抓回偷', value: ctx.ranch.mcStealHelpProduce ? '已开启' : '关闭', tone: 'accent' },
    ],
    rows: [
      {
        id: 're-aqua',
        name: '养殖增强（图鉴翻牌/金钻兑换/福袋350~353/黄金卡秒熟）',
        col1: `在养 ${animals.length} 只`,
        col2: 'cgi_new_handbox + cgi_pasture_altas_fudai + cgi_feedcan',
        status: rEnter.ok ? '就绪' : rEnter.message,
        action: { label: '执行养殖增强', actionId: 'aqua' },
      },
      {
        id: 're-atlas',
        name: '牧场图鉴同步与兑换（金钻 8 项 / 章节幼崽）',
        col1: ctx.ranch.mcAutoBookExchange ? '自动翻牌开' : '手动同步',
        col2: 'atlas_refresh / atlas_exchange',
        status: rEnter.ok ? '就绪' : rEnter.message,
        action: { label: '同步图鉴', actionId: 'atlas_refresh' },
      },
      {
        id: 're-gold-card',
        name: '黄金动物卡 (249) 阈值激活与罐头秒熟',
        col1: `阈值 > ${ctx.ranch.mcGoldCardMin}`,
        col2: 'gold_card_mature (需二次确认)',
        status: ctx.ranch.mcAutoGoldCard ? '已开启' : '手动触发',
        action: { label: '秒熟全部', actionId: 'gold_card_mature', payload: { all: true, confirmed: true } },
      },
      {
        id: 're-friend',
        name: '好友互动（大厅抚摸/飞鸟求助/快筛偷产物与帮抓生产）',
        col1: `大厅 ${hallList.length} · 飞鸟 ${birds.length}`,
        col2: 'cgi_get_Exp(optflag=1/4) + cgi_steal_product + cgi_post_product',
        status: rHall.ok ? '就绪' : rHall.message,
        action: { label: '执行好友增强', actionId: 'friends' },
      },
    ],
  };
}
