/**
 * 原生模块：灵宝自动处理（逆向还原自 灵宝自动处理[王叔]@1.6.1）
 * 严格忠实原协议与 21 项灵宝表/穿戴替换算法：
 *  - {!nc}query { act: 2291001 }（常驻神铸灵宝：dailyTool / vt2991 仙铸灵粹 / vt12001 灵宝晶片 / total）
 *  - {!nc}exchange { act: 2291002 }（常驻免费1次） / { act: 2291003, num: 1|10 } / { act: 2291004, id }（常驻累抽奖）
 *  - {!nc}query { act: 2288001 }（特选神铸灵宝：l_dailyTool / vt2991 / vt12001 / total）
 *  - {!nc}exchange { act: 2288007, id: 1|2 }（选择特选奖池：1=玉扇剑 / 2=琴氅瓶）
 *  - {!nc}exchange { act: 2288002 }（特选免费1次） / { act: 2288003, num: 1|10 } / { act: 2288004, id }（特选累抽奖）
 *  - {!nc}magicquery { act: 2010058 }（获取守卫 hero[] 与灵宝 lingbaos[]）
 *  - {!nc}magicexchange { act: 2010092, heroindex, index }（穿戴灵宝）
 *  - {!nc}magicexchange { act: 2010093, index }（卸下灵宝）
 */
import type { CgiReply } from '../../qq/cgi.js';
import type { NativeModuleContext, NativeMetric, NativeRow } from '../nativeSubsystems.js';

export const LB_QUALITY_NAME: Record<number, string> = {
  1: '精良(蓝)',
  2: '史诗(紫)',
  3: '传奇(橙)',
};

export const TX_POOL_NAME: Record<number, string> = {
  1: '玉、扇、剑',
  2: '琴、氅、瓶',
};

export const LB_ATTR_TYPE: Record<number, string> = {
  1: '攻击',
  2: '防御',
  4: '速度',
  5: '真言增伤',
  6: '真言减伤',
  15: '合击增幅',
  16: '合击减伤',
};

export interface LingbaoMeta {
  id: number;
  name: string;
  place: number; // 1..7
  quality: number; // 1=蓝, 2=紫, 3=橙
}

export const LB_DATA: Record<number, LingbaoMeta> = {
  1: { id: 1, name: '青云净心扇', place: 1, quality: 1 },
  2: { id: 2, name: '青云甘露瓶', place: 2, quality: 1 },
  3: { id: 3, name: '青云幽谷琴', place: 3, quality: 1 },
  4: { id: 4, name: '青云龙泉剑', place: 4, quality: 1 },
  5: { id: 5, name: '青云蓝田玉', place: 5, quality: 1 },
  6: { id: 6, name: '青云鹤羽氅', place: 6, quality: 1 },
  7: { id: 7, name: '青云逸尘履', place: 7, quality: 1 },
  13: { id: 13, name: '紫电流萤扇', place: 1, quality: 2 },
  14: { id: 14, name: '紫电凝霜瓶', place: 2, quality: 2 },
  15: { id: 15, name: '紫电焦尾琴', place: 3, quality: 2 },
  16: { id: 16, name: '紫电霜寒剑', place: 4, quality: 2 },
  17: { id: 17, name: '紫电凌霜玉', place: 5, quality: 2 },
  18: { id: 18, name: '紫电流云氅', place: 6, quality: 2 },
  19: { id: 19, name: '紫电流云履', place: 7, quality: 2 },
  25: { id: 25, name: '星耀逸霞扇', place: 1, quality: 3 },
  26: { id: 26, name: '星耀润雪瓶', place: 2, quality: 3 },
  27: { id: 27, name: '星耀松风琴', place: 3, quality: 3 },
  28: { id: 28, name: '星耀秋水剑', place: 4, quality: 3 },
  29: { id: 29, name: '星耀寒烟玉', place: 5, quality: 3 },
  30: { id: 30, name: '星耀披霞氅', place: 6, quality: 3 },
  31: { id: 31, name: '星耀逸尘履', place: 7, quality: 3 },
};

// 默认累抽档位（接口未返回时按神铸通用档位）
const DEFAULT_REWARD_NUMS = [20, 50, 100, 200, 300];

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));
const rec = (v: unknown): Record<string, unknown> =>
  v && typeof v === 'object' ? (v as Record<string, unknown>) : {};
const num = (v: unknown, def = 0): number => {
  const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
  return Number.isFinite(n) ? n : def;
};

interface LingbaoItem {
  lingbaoIndex: number;
  lingbaoId: number;
  lingbaoLevel: number;
  lingbaoStar: number;
  heroIndex: number;
  lock: number;
  quality: number;
  place: number;
  ability: number;
  attrTypeSum: number;
  randAttr: Array<{ attrType: number; attrValue: number }>;
}

interface HeroItem {
  heroIndex: number;
  heroId: number;
  heroLevel: number;
  attack: number;
  defend: number;
  physical: number;
  ability: number;
  lbList: number[];
}

export interface LingbaoRunResult {
  ok: boolean;
  authExpired?: boolean;
  actions: number;
  summary: string;
}

async function actpost(
  ctx: NativeModuleContext,
  endpoint: string,
  postdata: Record<string, string | number>,
): Promise<{ reply: CgiReply; data: Record<string, unknown> }> {
  let lastReply: CgiReply = { ok: false, message: '未请求', data: {}, raw: '' };
  for (let i = 0; i <= 3; i++) {
    const r = await ctx.cgi.callShark('nc', endpoint, postdata);
    lastReply = r;
    if (r.authExpired) {
      ctx.onAuthExpired(r.message);
      return { reply: r, data: rec(r.data) };
    }
    const d = rec(r.data);
    const direction = String(d.direction ?? '');
    if (!/繁|忙|异常/.test(direction)) {
      if (i === 0) await sleep(350);
      return { reply: r, data: d };
    }
    await sleep(Math.min(2 + i * 4, 8) * 1000);
  }
  return { reply: lastReply, data: rec(lastReply.data) };
}

function parseManaPoolLingbaos(raw: Record<string, unknown>): { heroes: HeroItem[]; lingbaos: LingbaoItem[] } {
  const rawHeros = Array.isArray(raw.hero) ? raw.hero.map((x) => rec(x)) : [];
  const rawLbs = Array.isArray(raw.lingbaos) ? raw.lingbaos.map((x) => rec(x)) : [];

  const heroes: HeroItem[] = rawHeros.map((h) => {
    const attack = num(h.attack);
    const defend = num(h.defend);
    const physical = num(h.physical);
    return {
      heroIndex: num(h.heroIndex),
      heroId: num(h.heroId),
      heroLevel: num(h.heroLevel),
      attack,
      defend,
      physical,
      ability: (attack + defend) * 4 + physical,
      lbList: new Array(12).fill(0),
    };
  });
  const heroMap = new Map<number, HeroItem>();
  for (const h of heroes) heroMap.set(h.heroIndex, h);

  const lingbaos: LingbaoItem[] = rawLbs.map((lb) => {
    const lbId = num(lb.lingbaoId);
    const meta = LB_DATA[lbId];
    const origQuality = num(lb.quality);
    const randAttr = (Array.isArray(lb.randAttr) ? lb.randAttr : [])
      .map((a) => rec(a))
      .map((a) => ({ attrType: num(a.attrType), attrValue: num(a.attrValue) }));

    let attrTypeSum = 0;
    let ability = origQuality === 1 ? 4 : origQuality === 2 ? 19 : 48;
    for (const a of randAttr) {
      attrTypeSum += a.attrValue;
      if (a.attrType === 1 || a.attrType === 2) ability += a.attrValue * 4;
      else if (a.attrType === 4) ability += a.attrValue;
    }
    const quality = meta ? meta.quality : origQuality;
    const place = meta ? meta.place : num(lb.place);
    const heroIndex = num(lb.heroIndex);
    const item: LingbaoItem = {
      lingbaoIndex: num(lb.lingbaoIndex),
      lingbaoId: lbId,
      lingbaoLevel: num(lb.lingbaoLevel),
      lingbaoStar: num(lb.lingbaoStar),
      heroIndex,
      lock: num(lb.lock),
      quality,
      place,
      ability,
      attrTypeSum,
      randAttr,
    };
    if (heroIndex > 0 && place >= 1 && place <= 12) {
      const hero = heroMap.get(heroIndex);
      if (hero) hero.lbList[place - 1] = item.lingbaoIndex;
    }
    return item;
  });

  return { heroes, lingbaos };
}

export function compareLingbaos(a: LingbaoItem, b: LingbaoItem): number {
  if (a.quality !== b.quality) return b.quality - a.quality;
  if (a.lingbaoLevel !== b.lingbaoLevel) return b.lingbaoLevel - a.lingbaoLevel;
  if (a.lingbaoStar !== b.lingbaoStar) return b.lingbaoStar - a.lingbaoStar;
  if (a.attrTypeSum !== b.attrTypeSum) return b.attrTypeSum - a.attrTypeSum;
  return b.ability - a.ability;
}

function shouldReplace(ctx: NativeModuleContext, oldlb: LingbaoItem, newlb: LingbaoItem): boolean {
  const f = ctx.farm;
  if (f.lingbaoForbid1Star && oldlb.lingbaoStar !== 1) return false;
  if (f.lingbaoForbid1Level && oldlb.lingbaoLevel !== 1) return false;
  if (f.lingbaoKeepLocked && oldlb.lock !== 0) return false;
  if (f.lingbaoForbidSameQuality && oldlb.quality !== newlb.quality) return false;
  if (oldlb.quality < newlb.quality) return true;
  if (oldlb.ability < newlb.ability && oldlb.quality === newlb.quality) return true;
  if (oldlb.ability === newlb.ability && oldlb.quality === newlb.quality && oldlb.attrTypeSum < newlb.attrTypeSum) return true;
  return false;
}

function parseHeroIndices(raw: string): number[] {
  return String(raw || '')
    .split(/[,，;；\s]+/)
    .map((s) => parseInt(s.trim(), 10))
    .filter((n) => Number.isFinite(n) && n > 0);
}

/** 查询灵宝原生模块快照（常驻/特选灵粹与未穿蓝紫橙统计） */
export async function fetchLingbaoSnapshot(ctx: NativeModuleContext): Promise<{
  ok: boolean;
  authExpired?: boolean;
  message?: string;
  metrics: NativeMetric[];
  rows: NativeRow[];
}> {
  const [rPool, rSz, rTx] = await Promise.all([
    ctx.cgi.callShark('nc', 'magicquery', { act: 2010058 }),
    ctx.cgi.callShark('nc', 'query', { act: 2291001 }),
    ctx.cgi.callShark('nc', 'query', { act: 2288001 }),
  ]);
  if (rPool.authExpired || rSz.authExpired || rTx.authExpired) {
    ctx.onAuthExpired(rPool.authExpired ? rPool.message : rSz.authExpired ? rSz.message : rTx.message);
    return { ok: false, authExpired: true, message: '授权已过期', metrics: [], rows: [] };
  }
  const { lingbaos } = parseManaPoolLingbaos(rec(rPool.data));
  const dsz = rec(rSz.data);
  const dtx = rec(rTx.data);

  const freeGold = lingbaos.filter((a) => a.quality === 3 && a.heroIndex === 0).length;
  const freePurple = lingbaos.filter((a) => a.quality === 2 && a.heroIndex === 0).length;
  const freeBlue = lingbaos.filter((a) => a.quality === 1 && a.heroIndex === 0).length;
  const lingcui = num(dsz.vt2991 || dtx.vt2991);
  const chip = num(dsz.vt12001 || dtx.vt12001);
  const freeDaily = (num(dsz.dailyTool) === 0 ? 1 : 0) + (num(dtx.ecode, 1) === 0 && num(dtx.l_dailyTool) === 0 ? 1 : 0);

  const rows: NativeRow[] = lingbaos.slice(0, 80).map((lb) => {
    const meta = LB_DATA[lb.lingbaoId];
    const attr0 = lb.randAttr[0];
    const attrDesc = attr0 ? `${LB_ATTR_TYPE[attr0.attrType] || `属性${attr0.attrType}`}+${attr0.attrValue}` : '—';
    return {
      id: `lb-${lb.lingbaoIndex}`,
      name: `${meta?.name || `灵宝#${lb.lingbaoId}`} [${LB_QUALITY_NAME[lb.quality] || lb.quality}]`,
      col1: `Lv.${lb.lingbaoLevel} · ${lb.lingbaoStar}星 · 战${lb.ability}`,
      col2: `${attrDesc} · ${lb.lock ? '已锁定' : '未锁定'}`,
      status: lb.heroIndex > 0 ? `已穿戴(守卫#${lb.heroIndex})` : '背包空闲',
    };
  });
  if (rows.length === 0) {
    rows.push({
      id: 'lb-summary',
      name: '神铸灵宝 & 自动穿戴',
      col1: `仙铸灵粹 ${lingcui} · 晶片 ${chip}`,
      col2: `未穿 橙${freeGold}/紫${freePurple}/蓝${freeBlue}`,
      status: rPool.ok ? '已同步' : rPool.message,
    });
  }

  return {
    ok: num(rec(rPool.data).ecode) === 0 || rPool.ok,
    metrics: [
      { label: '仙铸灵粹 / 晶片', value: `${lingcui} / ${chip}`, tone: 'orange' },
      { label: '未穿 橙/紫/蓝', value: `${freeGold} / ${freePurple} / ${freeBlue}`, tone: 'accent' },
      { label: '今日免费神铸', value: `${freeDaily} 次`, tone: 'green' },
      { label: '总灵宝数量', value: `${lingbaos.length} 件` },
    ],
    rows,
  };
}

/** 1. 神铸灵宝抽奖（常驻 + 特选）与累抽领奖（1:1 还原 start1） */
export async function runLingbaoLottery(ctx: NativeModuleContext): Promise<LingbaoRunResult> {
  const f = ctx.farm;
  let actions = 0;
  const notes: string[] = [];

  const xzActs = f.lingbaoNormalDraws || [];
  const txActs = f.lingbaoSpecialDraws || [];
  const lingcuiChoice = num(f.lingbaoLingcuiChoice) || 1; // 1=常驻, 2=特选
  const txPool = num(f.lingbaoSpecialPool) || 1; // 1=玉扇剑, 2=琴氅瓶

  // 探测特选池是否开启（调用 2288001 ecode===0 视为当前特选开启）
  const rTxProbe = await actpost(ctx, 'query', { act: 2288001 });
  actions++;
  if (rTxProbe.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
  const txIsOpen = num(rTxProbe.data.ecode, 1) === 0;

  // 常驻池
  if (xzActs.length > 0 || f.lingbaoAutoLottery) {
    const rSz = await actpost(ctx, 'query', { act: 2291001 });
    actions++;
    if (rSz.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(rSz.data.ecode, 1) === 0) {
      let vt2991 = num(rSz.data.vt2991);
      const dailyTool = num(rSz.data.dailyTool);
      const total = num(rSz.data.total);

      if ((xzActs.includes('免费一次') || f.lingbaoAutoLottery) && dailyTool === 0) {
        const rFree = await actpost(ctx, 'exchange', { act: 2291002 });
        actions++;
        if (rFree.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
        if (num(rFree.data.ecode, 1) === 0) notes.push('常驻免费×1');
      }

      if (!txIsOpen || lingcuiChoice === 1) {
        if (xzActs.includes('神铸十次')) {
          let n10 = 0;
          while (vt2991 >= 10 && n10 < 20) {
            const r10 = await actpost(ctx, 'exchange', { act: 2291003, num: 10 });
            actions++;
            if (r10.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
            if (num(r10.data.ecode, 1) !== 0) break;
            vt2991 -= 10;
            n10++;
          }
          if (n10) notes.push(`常驻十连×${n10}`);
        }
        if (xzActs.includes('神铸一次')) {
          let n1 = 0;
          while (vt2991 >= 1 && n1 < 30) {
            const r1 = await actpost(ctx, 'exchange', { act: 2291003, num: 1 });
            actions++;
            if (r1.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
            if (num(r1.data.ecode, 1) !== 0) break;
            vt2991 -= 1;
            n1++;
          }
          if (n1) notes.push(`常驻单抽×${n1}`);
        }
      }

      if (xzActs.includes('领取累抽奖励')) {
        for (let i = DEFAULT_REWARD_NUMS.length - 1; i >= 0; i--) {
          if (total >= DEFAULT_REWARD_NUMS[i]) {
            const rEx = await actpost(ctx, 'exchange', { act: 2291004, id: i + 1 });
            actions++;
            if (rEx.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
            if (num(rEx.data.ecode, 1) !== 0) break;
            notes.push(`常驻累抽#${i + 1}`);
          }
        }
      }
    }
  }

  // 特选池
  if (txIsOpen && (txActs.length > 0 || f.lingbaoAutoLottery)) {
    let vt2991 = num(rTxProbe.data.vt2991);
    const lDailyTool = num(rTxProbe.data.l_dailyTool);
    const total = num(rTxProbe.data.total);

    await actpost(ctx, 'exchange', { act: 2288007, id: txPool });
    actions++;

    if ((txActs.includes('免费一次') || f.lingbaoAutoLottery) && lDailyTool === 0) {
      const rFree = await actpost(ctx, 'exchange', { act: 2288002 });
      actions++;
      if (rFree.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
      if (num(rFree.data.ecode, 1) === 0) notes.push('特选免费×1');
    }

    if (lingcuiChoice === 2) {
      if (txActs.includes('神铸十次')) {
        let n10 = 0;
        while (vt2991 >= 10 && n10 < 20) {
          const r10 = await actpost(ctx, 'exchange', { act: 2288003, num: 10 });
          actions++;
          if (r10.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          if (num(r10.data.ecode, 1) !== 0) break;
          vt2991 -= 10;
          n10++;
        }
        if (n10) notes.push(`特选十连×${n10}`);
      }
      if (txActs.includes('神铸一次')) {
        let n1 = 0;
        while (vt2991 >= 1 && n1 < 30) {
          const r1 = await actpost(ctx, 'exchange', { act: 2288003, num: 1 });
          actions++;
          if (r1.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          if (num(r1.data.ecode, 1) !== 0) break;
          vt2991 -= 1;
          n1++;
        }
        if (n1) notes.push(`特选单抽×${n1}`);
      }
    }

    if (txActs.includes('领取累抽奖励')) {
      for (let i = DEFAULT_REWARD_NUMS.length - 1; i >= 0; i--) {
        if (total >= DEFAULT_REWARD_NUMS[i]) {
          const rEx = await actpost(ctx, 'exchange', { act: 2288004, id: i + 1 });
          actions++;
          if (rEx.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
          if (num(rEx.data.ecode, 1) !== 0) break;
          notes.push(`特选累抽#${i + 1}`);
        }
      }
    }
  }

  ctx.noteAction('神铸灵宝抽奖');
  const summary = notes.length ? notes.join(' · ') : (txIsOpen ? '特选期已检查' : '常驻池已检查');
  ctx.log('farm', `[灵宝抽奖] ${summary}`);
  return { ok: true, actions, summary };
}

/** 2. 一键整理自动穿戴与替换灵宝（1:1 还原 dayManage 3 轮级联替换） */
export async function runLingbaoAutoEquip(
  ctx: NativeModuleContext,
  forceRun = false,
): Promise<LingbaoRunResult> {
  const f = ctx.farm;
  const setorder = num(f.lingbaoReplaceOrder) || (f.lingbaoAutoEquip ? 30 : 1);
  if (!forceRun && (!setorder || setorder === 1)) {
    return { ok: true, actions: 0, summary: '自动穿戴未开启' };
  }
  const effectiveOrder = setorder === 1 ? 30 : setorder;
  const specifiedList = parseHeroIndices(f.lingbaoHeroIndices);

  let actions = 0;
  let equipped = 0;
  let unequipped = 0;

  for (let kk = 0; kk < 3; kk++) {
    const rPool = await actpost(ctx, 'magicquery', { act: 2010058 });
    actions++;
    if (rPool.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
    if (num(rPool.data.ecode, 1) !== 0) {
      return { ok: false, actions, summary: String(rPool.data.direction || rPool.reply.message) };
    }

    const { heroes, lingbaos } = parseManaPoolLingbaos(rPool.data);
    let selectHeroes: HeroItem[] = [];
    if (effectiveOrder === 2 && specifiedList.length > 0) {
      for (const hIdx of specifiedList) {
        const h = heroes.find((x) => x.heroIndex === hIdx);
        if (!h) {
          ctx.log('farm', `[灵宝自动穿戴] 指定的守卫序号[${hIdx}]不存在`);
          return { ok: false, actions, summary: `守卫序号 ${hIdx} 不存在` };
        }
        selectHeroes.push(h);
      }
    } else if (effectiveOrder > 2) {
      selectHeroes = heroes.filter((h) => h.heroLevel >= effectiveOrder);
    }

    let passChanged = false;
    for (const hero of selectHeroes) {
      for (let j = 0; j < hero.lbList.length; j++) {
        const candidates = lingbaos
          .filter((a) => a.place === j + 1 && a.heroIndex === 0)
          .sort(compareLingbaos);
        for (const newlb of candidates) {
          if (newlb.heroIndex !== 0) continue;
          if (hero.lbList[j] > 0) {
            const oldlb = lingbaos.find((a) => a.lingbaoIndex === hero.lbList[j]);
            if (oldlb && shouldReplace(ctx, oldlb, newlb)) {
              const rDown = await actpost(ctx, 'magicexchange', {
                act: 2010093,
                index: oldlb.lingbaoIndex,
              });
              actions++;
              if (rDown.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
              if (num(rDown.data.ecode, 1) === 0) {
                oldlb.heroIndex = 0;
                hero.lbList[j] = 0;
                unequipped++;
                passChanged = true;
              }
            }
          }
          if (hero.lbList[j] === 0) {
            const rUp = await actpost(ctx, 'magicexchange', {
              act: 2010092,
              heroindex: hero.heroIndex,
              index: newlb.lingbaoIndex,
            });
            actions++;
            if (rUp.reply.authExpired) return { ok: false, authExpired: true, actions, summary: '授权已过期' };
            if (num(rUp.data.ecode, 1) === 0) {
              hero.lbList[j] = newlb.lingbaoIndex;
              newlb.heroIndex = hero.heroIndex;
              equipped++;
              passChanged = true;
            }
          }
        }
      }
    }
    if (!passChanged) break;
  }

  ctx.noteAction('灵宝一键整理');
  const summary = `穿戴 ${equipped} 件 · 卸下替换 ${unequipped} 件`;
  ctx.log('farm', `[灵宝自动穿戴] ${summary}`);
  return { ok: true, actions, summary };
}
