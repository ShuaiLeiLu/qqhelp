/**
 * 原生业务子系统执行引擎（由 25 个扩展模块逆向还原，彻底去除插件壳与第三方外连，仅走 *.qq.com 官方 HTTPS CGI）：
 *
 *   农场 2.0 原生板块：
 *     - mine          矿山 & 矿工装备组套（cgi_ios_mine / cgi_distant_mine / cgi_mine_cooperation / cgi_equip_mine）
 *     - magic_ext     魔法池增强：宝石合成 / 守卫装备 / 言灵升星 / 梦幻竞技场 / 牧野争霸 / 玄元奖励
 *     - lingbao       灵宝系统（query/exchange 2291xxx, 2288xxx / magicquery 2010092）
 *     - family        农场家族科技升级 & 神兽材料供奉（cgi_farm_family / query 2010047）
 *     - activities    限时与常驻活动中心（cgi_common_activity / act_ios_* / mobile_vip / pasture_vip）
 *
 *   农场 1.0 原生增强：
 *     - storage_lock  仓库本期节气果实自动锁定 & 自定义作物/成鱼批量锁定
 *     - farm_ext      菜地/时光/庭院/小仙/营养液增强执行
 *
 *   牧场 2.0 原生板块：
 *     - ranch_family  牧场家族签到 / 任务 / 商店 / 福袋 / 赞助箱（cgi_pasture_family / cgi_pasture_altas_fudai）
 *     - dreamland     老农梦境大殿 / 军营 / 兵法 / 装备 / 竞技场 / 礼包（cgi_pasture_kingdoms*）
 *     - sprite_ext    精灵花园金钻树 / 领主礼包 / 表演场派遣与PK / 神秘礼盒（cgi_pasture_sprite_garden / cgi_pasture_performe）
 */
import type { FarmOptions, RanchOptions } from '../config.js';
import type { CgiClient, CgiReply } from '../qq/cgi.js';
import {
  BEAST_SPRITE,
  fmtBeastCounts,
  queryAllBeastMaterials,
  runFamilyBeastDonate,
} from './modules/familyBeast.js';
import {
  extractFamilyTechLevels,
  runFamilyTechUpgrade,
} from './modules/familyTech.js';
import {
  equipGuardOne,
  syncGuardEquips,
  unequipGuardBatch,
  unequipGuardOne,
} from './modules/guardEquip.js';
import { queryYanlingState, runYanlingTrain } from './modules/yanling.js';
import {
  embedHeroGems,
  fetchGemBag,
  runGemSynthRound,
  ungemHeroEquips,
} from './modules/gemSynth.js';
import {
  queryPastureBattleSummary,
  runPastureBattleRound,
} from './modules/pastureBattle.js';
import {
  claimXuanyuanRewards,
  queryMagicPlantOverview,
  runMagicPoolPlantRound,
} from './modules/magicPoolPlant.js';
import {
  fetchSubmarineSnapshot,
  runSubmarineAutoRound,
  runSubmarineSkillOp,
} from './modules/submarineAuto.js';
import {
  buildMinerEquipSets,
  formatMinerPlanIds,
  parseExcludeQualities,
  parseIgnoreIdx,
  syncAndBuildMinerEquipSets,
} from './modules/minerEquipSuit.js';

export type NativeModuleId =
  | 'mine'
  | 'magic_ext'
  | 'deepsea'
  | 'lingbao'
  | 'family'
  | 'activities'
  | 'storage_lock'
  | 'ranch_family'
  | 'dreamland'
  | 'sprite_ext';

export interface NativeModuleContext {
  uId: string;
  qq: string;
  cgi: CgiClient;
  farm: FarmOptions;
  ranch: RanchOptions;
  log: (channel: 'farm' | 'ranch' | 'system', text: string) => void;
  noteAction: (label: string) => void;
  onAuthExpired: (reason: string) => void;
}

export interface NativeMetric {
  label: string;
  value: string;
  tone?: 'green' | 'orange' | 'accent';
}

export interface NativeRow {
  id: string;
  name: string;
  col1: string;
  col2: string;
  status: string;
  action?: { label: string; actionId: string; payload?: Record<string, unknown> };
}

export interface NativeModuleSnapshot {
  ok: boolean;
  module: NativeModuleId;
  updatedAt: number;
  message?: string;
  metrics: NativeMetric[];
  rows: NativeRow[];
  columns: [string, string, string, string];
}

export interface NativeActionResult {
  ok: boolean;
  module: NativeModuleId;
  action: string;
  actions: number;
  message: string;
  authExpired?: boolean;
}

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));
const num = (v: unknown): number => {
  const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
  return Number.isFinite(n) ? n : 0;
};
const rec = (v: unknown): Record<string, unknown> =>
  v && typeof v === 'object' ? (v as Record<string, unknown>) : {};

function pickMsg(r: CgiReply): string {
  const d = rec(r.data);
  const m = d.direction ?? d.errorContent ?? d.__errmsg__ ?? d.msg ?? d.message;
  if (typeof m === 'string' && m.trim()) return m.trim();
  return r.ok ? '成功' : (r.message || '失败');
}

function asArray(v: unknown): Array<Record<string, unknown>> {
  if (Array.isArray(v)) {
    return v.filter((x): x is Record<string, unknown> => Boolean(x && typeof x === 'object'));
  }
  if (v && typeof v === 'object') {
    return Object.entries(v as Record<string, unknown>)
      .filter(([, val]) => Boolean(val && typeof val === 'object'))
      .map(([k, val]) => ({ _key: k, ...(val as Record<string, unknown>) }));
  }
  return [];
}

function parseIdList(raw: string): number[] {
  return String(raw || '')
    .split(/[,，;；\s/|]+/)
    .map((x) => parseInt(x.trim(), 10))
    .filter((n) => Number.isFinite(n) && n > 0);
}

async function callCgi(
  ctx: NativeModuleContext,
  ch: 'nc' | 'ncf' | 'mc',
  endpoint: string,
  params: Record<string, string | number>,
  label: string,
  logCh: 'farm' | 'ranch' = ch === 'mc' ? 'ranch' : 'farm',
  silent = false,
): Promise<CgiReply> {
  const r = await ctx.cgi.callShark(ch, endpoint, params);
  if (r.authExpired) {
    ctx.onAuthExpired(r.message);
    return r;
  }
  if (!silent) {
    const msg = pickMsg(r);
    ctx.noteAction(label);
    ctx.log(logCh, `[${label}] ${msg}`);
  }
  return r;
}

/** 读取指定原生子模块的实时游戏数据快照（直接供前端各板块表格与指标带渲染） */
export async function fetchNativeModuleSnapshot(
  module: NativeModuleId,
  ctx: NativeModuleContext,
): Promise<NativeModuleSnapshot> {
  const now = Date.now();
  const uIdx = ctx.uId || ctx.qq;

  if (module === 'mine') {
    const [rMine, rMiner, rDist, rCoop, rEquip] = await Promise.all([
      callCgi(ctx, 'nc', 'cgi_ios_mine?act=index', { uIdx, appid: 353 }, '查询经典矿山', 'farm', true),
      callCgi(ctx, 'nc', 'cgi_ios_mine?act=miner', { uIdx, appid: 353 }, '查询矿工装备', 'farm', true),
      callCgi(ctx, 'nc', 'cgi_distant_mine?act=index', { uIdx, appid: 353 }, '查询梦幻矿山', 'farm', true),
      callCgi(ctx, 'nc', 'cgi_mine_cooperation?act=index', { uIdx, appid: 353 }, '查询矿山合作社', 'farm', true),
      callCgi(ctx, 'nc', 'cgi_equip_mine?act=index', { uIdx, appid: 353 }, '查询熔炉', 'farm', true),
    ]);
    if ([rMine, rMiner, rDist, rCoop, rEquip].some((x) => x.authExpired)) {
      return { ok: false, module, updatedAt: now, message: '授权已过期', metrics: [], rows: [], columns: ['项目', '等级/数量', '详情', '状态'] };
    }
    const dm = rec(rMine.data);
    const dMiner = rec(rMiner.data);
    const dDist = rec(rDist.data);
    const dCoop = rec(rCoop.data);
    const dEq = rec(rEquip.data);
    const mineLv = num(dm.lv ?? dm.mineLv ?? rec(dm.mine).lv);
    const miners = asArray(dm.miner ?? dMiner.miner ?? dMiner.miners);
    const equips = asArray(dm.equipList ?? dMiner.equipList ?? dMiner.equips ?? dEq.equipList);
    const distMines = asArray(dDist.mineList ?? dDist.mines ?? dDist.list);
    const coopLv = num(dCoop.mineLv ?? dCoop.lv ?? rec(dCoop.mineData).lv);
    const suitCalc = buildMinerEquipSets(equips, {
      setCount: Number(ctx.farm.mineEquipSuitCount || 0),
      ignoreIdx: parseIgnoreIdx(ctx.farm.mineEquipIgnoreIdx),
      excludeQualities: parseExcludeQualities(ctx.farm.mineEquipExcludeQualities),
    });
    const suitIds = formatMinerPlanIds(suitCalc.plans);
    const rows: NativeRow[] = [];
    if (suitCalc.plans.length > 0) {
      rows.push({
        id: 'miner-suit-summary',
        name: `矿工装备组套方案（${suitCalc.plans.length} 套）`,
        col1: `完整 ${suitCalc.plans.filter((p) => p.complete).length} 套 · 余 ${suitCalc.unusedCount} 件`,
        col2: suitIds ? `idx串: ${suitIds.slice(0, 70)}` : '无可用套装',
        status: '阶段>星>级>品',
        action: { label: '重新组套', actionId: 'equip_suit' },
      });
    }
    for (const m of miners.slice(0, 60)) {
      const id = String(m.id ?? m.minerId ?? m._key ?? rows.length + 1);
      const name = String(m.name ?? m.minerName ?? `矿工 #${id}`);
      rows.push({
        id: `miner-${id}`,
        name,
        col1: `Lv.${num(m.lv ?? m.level)} · ${num(m.star)}星`,
        col2: `战力 ${num(m.pk ?? m.power).toLocaleString()}`,
        status: num(m.status ?? m.state) > 0 ? '挖矿中' : '空闲',
      });
    }
    for (const dmItem of distMines.slice(0, 30)) {
      const id = String(dmItem.mineId ?? dmItem.id ?? dmItem._key ?? rows.length + 1);
      rows.push({
        id: `dist-${id}`,
        name: `梦幻矿山 #${id}`,
        col1: `Lv.${num(dmItem.lv ?? dmItem.level)}`,
        col2: `深度 ${num(dmItem.mineDepth ?? dmItem.depth)}`,
        status: num(dmItem.mineOverTime) > 0 ? '开采中' : '可派遣',
      });
    }
    if (rows.length === 0) {
      rows.push({
        id: 'mine-summary',
        name: '经典矿山 / 梦幻矿山 / 合作社',
        col1: `矿山 Lv.${mineLv} · 合作社 Lv.${coopLv}`,
        col2: `矿工 ${miners.length} 名 · 装备 ${equips.length} 件`,
        status: rMine.ok || rDist.ok ? '已同步' : pickMsg(rMine),
      });
    }
    return {
      ok: true,
      module,
      updatedAt: now,
      metrics: [
        { label: '矿山等级', value: `Lv.${mineLv}` },
        { label: '矿工数量', value: `${miners.length} 名`, tone: 'green' },
        { label: '矿工装备', value: `${equips.length} 件`, tone: 'accent' },
        { label: '梦幻矿山', value: `${distMines.length} 座`, tone: 'orange' },
        { label: '矿山合作社', value: coopLv > 0 ? `Lv.${coopLv}` : (rCoop.ok ? '已同步' : '未开启') },
      ],
      rows,
      columns: ['矿工 / 矿洞', '等级 / 星级', '战力 / 深度', '状态'],
    };
  }

  if (module === 'magic_ext') {
    const [rGem, rGemBag, rEquip, rYl, rDream, rBattle, rXy] = await Promise.all([
      callCgi(ctx, 'nc', 'magicquery?act=2010058', { uIdx }, '查询宝石与守卫', 'farm', true),
      fetchGemBag(ctx),
      callCgi(ctx, 'nc', 'magicquery?act=2010039', { uIdx }, '查询守卫装备', 'farm', true),
      queryYanlingState(ctx),
      callCgi(ctx, 'nc', 'cgi_dreamy_arena?act=index', { uIdx }, '查询梦幻竞技场', 'farm', true),
      queryPastureBattleSummary(ctx),
      queryMagicPlantOverview(ctx),
    ]);
    if ([rGem, rEquip, rDream].some((x) => x.authExpired) || rYl.authExpired || rGemBag.authExpired || rBattle.authExpired || rXy.authExpired) {
      return { ok: false, module, updatedAt: now, message: '授权已过期', metrics: [], rows: [], columns: ['子系统', '进度/数量', '详情', '状态'] };
    }
    const dg = rec(rGem.data);
    const de = rec(rEquip.data);
    const dd = rec(rDream.data);

    const heros = asArray(dg.heros ?? dg.hero ?? dg.heroList);
    const equips = asArray(de.equips ?? de.equipList ?? de.equip);
    const yanlings = rYl.yanlings;
    const dreamRank = num(dd.rank ?? dd.myRank ?? rec(dd.data).rank);
    const dreamTimes = num(dd.leftTimes ?? dd.times ?? dd.pkTimes);
    const battleRank = rBattle.myRank;

    const rows: NativeRow[] = [
      {
        id: 'ext-gem',
        name: '宝石合成与逐孔镶嵌',
        col1: `背包宝石共 ${rGemBag.totalGems} 颗`,
        col2: `目标 ${ctx.farm.mpGemTargetLevel} 级 · 镶嵌下限 ${ctx.farm.mpGemEmbedLv} 级`,
        status: rGemBag.ok ? '已同步' : pickMsg(rGem),
        action: { label: '一键合成', actionId: 'gem_synth' },
      },
      {
        id: 'ext-guard',
        name: '守卫装备管理',
        col1: `守卫 ${heros.length} 名 · 装备 ${equips.length} 件`,
        col2: '支持单件/批量卸下与品质排除穿戴',
        status: rEquip.ok ? '已同步' : pickMsg(rEquip),
        action: { label: '同步装备', actionId: 'guard_equip' },
      },
      {
        id: 'ext-yanling',
        name: '言灵升星与资质培养',
        col1: `言灵 ${yanlings.length} 项 · 资质丹 ${rYl.pillNum}`,
        col2: `模式：${ctx.farm.mpYanlingMode === 'star' ? '仅升星' : ctx.farm.mpYanlingMode === 'level' ? '仅培养' : ctx.farm.mpYanlingMode === 'none' ? '仅指定规则' : '升星+培养'}`,
        status: rYl.ok ? '已同步' : (rYl.message || '查询失败'),
        action: { label: '执行升星培养', actionId: 'yanling_up' },
      },
      {
        id: 'ext-dream',
        name: '梦幻竞技场',
        col1: dreamRank > 0 ? `第 ${dreamRank} 名` : '已同步',
        col2: `剩余挑战 ${dreamTimes} 次`,
        status: rDream.ok ? '可挑战' : pickMsg(rDream),
        action: { label: '挑战竞技场', actionId: 'dream_pk' },
      },
      {
        id: 'ext-battle',
        name: '牧野争霸（3队×13人）',
        col1: `day=${rBattle.day} · 宝玉 ${rBattle.vt14001}`,
        col2: `${rBattle.signup ? '已报名' : '未报名'}${rBattle.zhenying ? ` · ${rBattle.zhenying}` : ''} · 积分 ${rBattle.userscore}`,
        status: rBattle.ok ? '已同步' : (rBattle.message || '查询失败'),
        action: { label: '执行牧野争霸', actionId: 'pasture_battle' },
      },
      {
        id: 'ext-xuanyuan',
        name: '魔法池玄元种植与奖励',
        col1: `周分 ${rXy.weekscore} · 今日 ${rXy.daycount} 颗`,
        col2: `绿液 ${rXy.greenTea} · 玄元种 ${rXy.xyStock}/${rXy.advXyStock} · 空地 ${rXy.emptyLands}/${rXy.totalLands}`,
        status: rXy.ok ? '已同步' : '查询失败',
        action: { label: '执行种植/领奖', actionId: 'mp_plant' },
      },
    ];
    return {
      ok: true,
      module,
      updatedAt: now,
      metrics: [
        { label: '守卫 / 装备', value: `${heros.length} 名 / ${equips.length} 件` },
        { label: '言灵条目', value: `${yanlings.length} 项`, tone: 'accent' },
        { label: '梦幻竞技场', value: dreamRank > 0 ? `#${dreamRank} · 剩${dreamTimes}次` : `剩 ${dreamTimes} 次`, tone: 'orange' },
        { label: '牧野争霸', value: battleRank > 0 ? `排名 #${battleRank}` : '已连接', tone: 'green' },
      ],
      rows,
      columns: ['魔法池子模块', '实时数据', '策略说明', '状态'],
    };
  }

  if (module === 'deepsea') {
    const snap = await fetchSubmarineSnapshot(ctx);
    return {
      ok: snap.ok,
      module,
      updatedAt: now,
      message: snap.message,
      metrics: snap.metrics,
      rows: snap.rows,
      columns: ['潜艇名称', '等级 / 深度', '技能与属性', '状态'],
    };
  }

  if (module === 'lingbao') {
    const [rBag, rPool, rConf] = await Promise.all([
      callCgi(ctx, 'nc', 'query?act=2291001', { uIdx }, '查询灵宝背包', 'farm', true),
      callCgi(ctx, 'nc', 'query?act=2288001', { uIdx }, '查询灵宝奖池', 'farm', true),
      callCgi(ctx, 'nc', 'magicquery?act=2010092', { uIdx }, '查询守卫灵宝', 'farm', true),
    ]);
    if ([rBag, rPool, rConf].some((x) => x.authExpired)) {
      return { ok: false, module, updatedAt: now, message: '授权已过期', metrics: [], rows: [], columns: ['灵宝', '等级/星级', '归属/锁定', '状态'] };
    }
    const db = rec(rBag.data);
    const dp = rec(rPool.data);
    const list = asArray(db.lb_list ?? db.lingbaos ?? db.list ?? db.bag);
    const lingcui = num(db.lingcui ?? db.lc ?? dp.lingcui);
    const freeDraw = num(dp.freeNum ?? dp.free ?? dp.leftFree);
    const rows: NativeRow[] = list.slice(0, 80).map((lb, idx) => {
      const id = String(lb.lingbaoIndex ?? lb.idx ?? lb.id ?? idx + 1);
      const star = num(lb.lingbaoStar ?? lb.star);
      const lv = num(lb.lingbaoLevel ?? lb.lv ?? lb.level);
      const locked = num(lb.lock ?? lb.isLock) > 0;
      return {
        id: `lb-${id}`,
        name: String(lb.name ?? `灵宝 #${num(lb.lingbaoId ?? lb.id) || id}`),
        col1: `Lv.${lv} · ${star}星`,
        col2: locked ? '已锁定' : '未锁定',
        status: num(lb.heroIndex ?? lb.wear) > 0 ? `已装配(守卫#${num(lb.heroIndex ?? lb.wear)})` : '背包中',
      };
    });
    if (rows.length === 0) {
      rows.push({
        id: 'lb-empty',
        name: '灵宝系统',
        col1: `灵粹 ${lingcui}`,
        col2: `免费抽奖 ${freeDraw} 次`,
        status: rBag.ok ? '背包暂无灵宝' : pickMsg(rBag),
      });
    }
    return {
      ok: true,
      module,
      updatedAt: now,
      metrics: [
        { label: '灵宝数量', value: `${list.length} 件`, tone: 'accent' },
        { label: '灵粹存量', value: lingcui.toLocaleString(), tone: 'orange' },
        { label: '免费抽奖', value: `${freeDraw} 次`, tone: 'green' },
        { label: '锁定保护', value: ctx.farm.lingbaoKeepLocked ? '已开启' : '未开启' },
      ],
      rows,
      columns: ['灵宝名称', '等级 / 星级', '锁定状态', '装配状态'],
    };
  }

  if (module === 'family') {
    const [rFam, rTask, rBeast] = await Promise.all([
      callCgi(ctx, 'nc', 'cgi_farm_family?act=index', { uIdx, uinY: uIdx, farmTime: Math.floor(now / 1000), version: 1 }, '查询家族主页与科技', 'farm', true),
      callCgi(ctx, 'nc', 'cgi_farm_family?act=task&task_type=query', { uIdx }, '查询家族任务', 'farm', true),
      queryAllBeastMaterials(ctx),
    ]);
    if ([rFam, rTask].some((x) => x.authExpired) || rBeast.authExpired) {
      return { ok: false, module, updatedAt: now, message: '授权已过期', metrics: [], rows: [], columns: ['家族科技 / 项目', '当前等级', '升级消耗 / 说明', '状态'] };
    }
    const df = rec(rFam.data);
    const dtk = rec(rTask.data);
    const familyName = String(df.name ?? df.familyName ?? rec(df.family).name ?? '我的家族');
    const { techpoint, levels } = extractFamilyTechLevels(df);
    const tasks = asArray(dtk.task ?? dtk.tasks ?? dtk.list);

    const rows: NativeRow[] = [];
    if (rBeast.materials) {
      for (let s = 1; s <= 4; s++) {
        const mc = rBeast.materials[s];
        const sumTens = [1, 2, 3, 4].reduce((acc, b) => acc + Math.floor(mc[b] / 10) * 10, 0);
        rows.push({
          id: `beast-${s}`,
          name: `神兽材料 · ${BEAST_SPRITE[s]}`,
          col1: `可用(十位) ${sumTens}`,
          col2: fmtBeastCounts(mc),
          status: sumTens >= 10 ? '可供奉' : '材料不足',
          action: { label: '供奉', actionId: 'beast_donate' },
        });
      }
    }
    for (const t of levels) {
      rows.push({
        id: `tech-${t.id}`,
        name: `${t.name} (#${t.id})`,
        col1: `Lv.${t.lv}/${t.max}`,
        col2: t.full ? '已满级' : `需科技点 ${t.needPt}${t.needVp > 0 ? ` · 点券 ${t.needVp}` : ''}`,
        status: t.full ? '满级' : '可升级',
        action: t.full ? undefined : { label: '升级', actionId: 'tech_up', payload: { id: t.id } },
      });
    }
    return {
      ok: true,
      module,
      updatedAt: now,
      metrics: [
        { label: '所属家族', value: familyName },
        { label: '可用科技点', value: techpoint.toLocaleString(), tone: 'accent' },
        { label: '家族科技', value: `${levels.filter((x) => x.full).length}/${levels.length} 满级`, tone: 'green' },
        { label: '家族任务', value: `${tasks.length} 项`, tone: 'orange' },
      ],
      rows,
      columns: ['科技 / 神兽材料', '当前等级 / 可用数', '魂·牙·羽·血 / 消耗', '状态'],
    };
  }

  if (module === 'activities') {
    const [rNcAct, rMcAct, rVip, rMcVip, rBuling] = await Promise.all([
      callCgi(ctx, 'nc', 'cgi_common_activity?act=index', { uIdx }, '扫描农场活动', 'farm', true),
      callCgi(ctx, 'mc', 'cgi_common_activity?act=index', { uIdx }, '扫描牧场活动', 'ranch', true),
      callCgi(ctx, 'nc', 'cgi_farm_mobile_vip?act=index', { uIdx }, '检查手机VIP活动', 'farm', true),
      callCgi(ctx, 'mc', 'cgi_pasture_vip_score?act=index', { uIdx }, '检查牧场VIP积分', 'ranch', true),
      callCgi(ctx, 'nc', 'cgi_farm_buling?act=shopIndex', { uIdx }, '检查补领商店', 'farm', true),
    ]);
    if ([rNcAct, rMcAct, rVip, rMcVip, rBuling].some((x) => x.authExpired)) {
      return { ok: false, module, updatedAt: now, message: '授权已过期', metrics: [], rows: [], columns: ['活动模块', '来源域', '说明', '状态'] };
    }
    const rows: NativeRow[] = [
      { id: 'act-nc-common', name: '农场通用限时活动', col1: '农场', col2: '自动扫描当期限时活动任务与签到', status: rNcAct.ok ? '已连接' : pickMsg(rNcAct), action: { label: '执行领取', actionId: 'claim_nc' } },
      { id: 'act-mc-common', name: '牧场通用限时活动', col1: '牧场', col2: '自动扫描牧场限时与老农常驻活动', status: rMcAct.ok ? '已连接' : pickMsg(rMcAct), action: { label: '执行领取', actionId: 'claim_mc' } },
      { id: 'act-mobile-vip', name: '手农星爵 / 手机VIP礼包', col1: '农场', col2: '星爵每日/周礼包与转盘', status: rVip.ok ? '已连接' : pickMsg(rVip), action: { label: '领取礼包', actionId: 'claim_vip' } },
      { id: 'act-mc-vip', name: '牧场 VIP 积分活动', col1: '牧场', col2: '牧场 VIP 积分签到与奖励', status: rMcVip.ok ? '已连接' : pickMsg(rMcVip), action: { label: '领取积分', actionId: 'claim_mc_vip' } },
      { id: 'act-buling', name: '补领商店 / 周商店 / 周一特惠', col1: '农场', col2: 'act_ios_monday / act_ios_weekshop / cgi_farm_buling', status: rBuling.ok ? '已连接' : pickMsg(rBuling), action: { label: '巡检商店', actionId: 'claim_weekly' } },
      { id: 'act-mine-ev', name: '矿山常驻活动（幸运彩币/考古时代/矿工糖果）', col1: '矿山', col2: 'act_ios_xyb / act_ios_kgsd / act_ios_kgtg', status: '待执行', action: { label: '激活领取', actionId: 'claim_mine_act' } },
    ];
    return {
      ok: true,
      module,
      updatedAt: now,
      metrics: [
        { label: '农场活动通道', value: rNcAct.ok ? '在线' : '待登录', tone: 'green' },
        { label: '牧场活动通道', value: rMcAct.ok ? '在线' : '待登录', tone: 'green' },
        { label: '自动抽奖', value: ctx.farm.activityAutoLottery ? '已开启' : '关闭' },
        { label: '自动兑换', value: ctx.farm.activityAutoExchange ? (ctx.farm.activityLastDayOnly ? '末日兑换' : '即时兑换') : '关闭', tone: 'accent' },
      ],
      rows,
      columns: ['活动名称', '所属域', '包含协议 / 功能', '状态'],
    };
  }

  if (module === 'ranch_family') {
    const [rFam, rTask, rShop, rFd] = await Promise.all([
      callCgi(ctx, 'mc', 'cgi_pasture_family?act=index', { uIdx }, '查询牧场家族', 'ranch', true),
      callCgi(ctx, 'mc', 'cgi_pasture_family?act=task&task_type=query', { uIdx }, '查询牧场家族任务', 'ranch', true),
      callCgi(ctx, 'mc', 'cgi_pasture_family?act=shop&shop_type=query', { uIdx }, '查询牧场家族商店', 'ranch', true),
      callCgi(ctx, 'mc', 'cgi_pasture_altas_fudai', { uIdx }, '查询牧场福袋', 'ranch', true),
    ]);
    if ([rFam, rTask, rShop, rFd].some((x) => x.authExpired)) {
      return { ok: false, module, updatedAt: now, message: '授权已过期', metrics: [], rows: [], columns: ['任务 / 商店项', '进度 / 价格', '奖励 / 说明', '状态'] };
    }
    const df = rec(rFam.data);
    const dtk = rec(rTask.data);
    const dsh = rec(rShop.data);
    const famName = String(df.name ?? df.familyName ?? rec(df.family).name ?? '牧场家族');
    const tasks = asArray(dtk.task ?? dtk.tasks ?? dtk.list);
    const shopItems = asArray(dsh.shop ?? dsh.items ?? dsh.list);
    const rows: NativeRow[] = [];
    for (const t of tasks.slice(0, 30)) {
      const tid = String(t.id ?? t.taskId ?? t._key ?? rows.length + 1);
      rows.push({
        id: `mft-${tid}`,
        name: String(t.name ?? t.title ?? `家族任务 #${tid}`),
        col1: `${num(t.cur ?? t.num)}/${num(t.max ?? t.target) || 1}`,
        col2: String(t.reward ?? t.desc ?? '家族任务奖励'),
        status: num(t.status) === 2 ? '可领取' : num(t.status) === 3 ? '已领' : '进行中',
        action: { label: '领取', actionId: 'task_claim', payload: { id: num(t.id ?? t.taskId) } },
      });
    }
    for (const s of shopItems.slice(0, 20)) {
      const sid = String(s.id ?? s.itemId ?? s._key ?? rows.length + 1);
      rows.push({
        id: `mfs-${sid}`,
        name: `商店 · ${String(s.name ?? `商品#${sid}`)}`,
        col1: `需 ${num(s.price ?? s.cost)} 贡献`,
        col2: `限购 ${num(s.left ?? s.limit) || '-'}`,
        status: '商店兑换',
        action: { label: '兑换', actionId: 'shop_buy', payload: { id: num(s.id ?? s.itemId) } },
      });
    }
    if (rows.length === 0) {
      rows.push(
        { id: 'mf-sign', name: `${famName} · 家族签到`, col1: ctx.ranch.mcFamilySignMode === 'ticket' ? '粮票签到' : '普通签到', col2: '每日牧场家族签到领贡献', status: rFam.ok ? '已同步' : pickMsg(rFam), action: { label: '立即签到', actionId: 'sign' } },
        { id: 'mf-fudai', name: '牧场福袋 & 赞助箱', col1: '一键处理', col2: '开启牧场福袋与收取表演场赞助箱', status: rFd.ok ? '已同步' : pickMsg(rFd), action: { label: '开福袋', actionId: 'open_fudai' } },
      );
    }
    return {
      ok: true,
      module,
      updatedAt: now,
      metrics: [
        { label: '牧场家族', value: famName },
        { label: '家族任务', value: `${tasks.length} 项`, tone: 'orange' },
        { label: '家族商店', value: `${shopItems.length} 商品`, tone: 'accent' },
        { label: '签到模式', value: ctx.ranch.mcFamilySignMode === 'ticket' ? '粮票签到' : '普通签到', tone: 'green' },
      ],
      rows,
      columns: ['家族任务 / 商品', '进度 / 价格', '说明', '状态'],
    };
  }

  if (module === 'dreamland') {
    const [rIdx, rData, rHall, rArena] = await Promise.all([
      callCgi(ctx, 'mc', 'cgi_pasture_kingdoms?act=index', { uIdx }, '查询老农梦境主页', 'ranch', true),
      callCgi(ctx, 'mc', 'cgi_pasture_kingdoms?act=moddata', { uIdx }, '同步梦境进度', 'ranch', true),
      callCgi(ctx, 'mc', 'cgi_pasture_kingdoms?act=modhall', { uIdx }, '查询梦境大殿', 'ranch', true),
      callCgi(ctx, 'mc', 'cgi_pasture_kingdoms_arena?act=index', { uIdx }, '查询梦境竞技场', 'ranch', true),
    ]);
    if ([rIdx, rData, rHall, rArena].some((x) => x.authExpired)) {
      return { ok: false, module, updatedAt: now, message: '授权已过期', metrics: [], rows: [], columns: ['梦境模块', '等级 / 数据', '自动化动作', '状态'] };
    }
    const di = rec(rIdx.data);
    const dd = rec(rData.data);
    const dh = rec(rHall.data);
    const da = rec(rArena.data);
    const hallLv = num(dh.lv ?? dh.level ?? di.hallLv ?? dd.hallLv);
    const troops = num(dd.troops ?? di.troops ?? dd.soldier);
    const arenaRank = num(da.rank ?? da.myRank);

    const rows: NativeRow[] = [
      { id: 'dl-gift', name: '每日礼包 / 森林礼包 / 丰收礼', col1: '每日领取', col2: 'cgi_pasture_kingdoms?act=gift & modtask', status: rIdx.ok ? '可领取' : pickMsg(rIdx), action: { label: '领取礼包', actionId: 'gift' } },
      { id: 'dl-hall', name: '大殿 / 军营建筑升级', col1: `大殿 Lv.${hallLv}`, col2: '自动升级大殿、军营与学院建筑', status: rHall.ok ? '已同步' : pickMsg(rHall), action: { label: '检查升级', actionId: 'upgrade' } },
      { id: 'dl-study', name: '兵法研习 / 课程学习', col1: '学院与兵法', col2: 'act=modart / act=modcourse / act=modschool', status: '可运行', action: { label: '执行研习', actionId: 'study' } },
      { id: 'dl-forge', name: '装备锻造与自动补兵', col1: `兵力 ${troops.toLocaleString()}`, col2: 'act=modcamp / act=modhero / act=modfeed', status: '可运行', action: { label: '补兵锻造', actionId: 'forge' } },
      { id: 'dl-arena', name: '梦境竞技场', col1: arenaRank > 0 ? `排名 #${arenaRank}` : '已连接', col2: 'cgi_pasture_kingdoms_arena?act=opt', status: rArena.ok ? '已同步' : pickMsg(rArena), action: { label: '挑战领奖', actionId: 'arena' } },
    ];
    return {
      ok: true,
      module,
      updatedAt: now,
      metrics: [
        { label: '梦境大殿', value: `Lv.${hallLv}`, tone: 'accent' },
        { label: '当前兵力', value: troops.toLocaleString(), tone: 'green' },
        { label: '梦境竞技场', value: arenaRank > 0 ? `排名 #${arenaRank}` : '已连接', tone: 'orange' },
        { label: '自动托管', value: ctx.ranch.dreamlandEnable ? '已开启' : '未开启' },
      ],
      rows,
      columns: ['老农梦境模块', '等级 / 进度', '对应协议与功能', '状态'],
    };
  }

  if (module === 'sprite_ext') {
    const [rGar, rPerf, rBat] = await Promise.all([
      callCgi(ctx, 'mc', 'cgi_pasture_sprite_garden?act=index', { uIdx }, '查询精灵花园', 'ranch', true),
      callCgi(ctx, 'mc', 'cgi_pasture_performe?act=index', { uIdx }, '查询精灵表演场', 'ranch', true),
      callCgi(ctx, 'mc', 'cgi_pasture_sprite_battle?act=index', { uIdx }, '查询精灵对战', 'ranch', true),
    ]);
    if ([rGar, rPerf, rBat].some((x) => x.authExpired)) {
      return { ok: false, module, updatedAt: now, message: '授权已过期', metrics: [], rows: [], columns: ['精灵扩展项', '当前数据', '说明', '状态'] };
    }
    const dg = rec(rGar.data);
    const dp = rec(rPerf.data);
    const tili = num(dp.tili ?? dp.freeTili ?? dp.energy);
    const treeLv = num(dg.goldTreeLv ?? rec(dg.goldtree).lv);
    const rows: NativeRow[] = [
      { id: 'sp-tree', name: '精灵花园金钻树', col1: treeLv > 0 ? `Lv.${treeLv}` : '已连接', col2: '收取金钻树产出与自动升级', status: rGar.ok ? '可操作' : pickMsg(rGar), action: { label: '收取升级', actionId: 'gold_tree' } },
      { id: 'sp-lord', name: '领主每日礼包', col1: '每日一次', col2: '领取精灵花园领主每日礼包', status: '可领取', action: { label: '领取礼包', actionId: 'lord_gift' } },
      { id: 'sp-home', name: '表演场精灵留家/外派派遣', col1: `体力 ${tili}`, col2: '自动补位上阵、收取表演产出与赞助箱', status: rPerf.ok ? '可操作' : pickMsg(rPerf), action: { label: '派遣收取', actionId: 'perform_home' } },
      { id: 'sp-pk', name: '表演场自动 PK & 每日活跃礼', col1: `上限 ${ctx.ranch.spritePerformPkMax} 次/日`, col2: '优先挑战低舞台等级目标并领活跃奖励', status: rPerf.ok ? '可操作' : pickMsg(rPerf), action: { label: 'PK与领奖', actionId: 'perform_pk' } },
      { id: 'sp-box', name: '仓库神秘礼盒 & 扩容出售', col1: ctx.ranch.spriteSecretBoxSixOnly ? '仅6连开' : '自动开启', col2: `扩容目标 Lv.${ctx.ranch.spriteWarehouseUpLv}`, status: '可操作', action: { label: '开礼盒', actionId: 'secret_box' } },
    ];
    return {
      ok: true,
      module,
      updatedAt: now,
      metrics: [
        { label: '金钻树', value: treeLv > 0 ? `Lv.${treeLv}` : '在线', tone: 'orange' },
        { label: '表演场体力', value: `${tili}`, tone: 'green' },
        { label: '自动PK上限', value: `${ctx.ranch.spritePerformPkMax} 次/日`, tone: 'accent' },
        { label: '神秘礼盒', value: ctx.ranch.spriteSecretBox ? '自动开启' : '手动' },
      ],
      rows,
      columns: ['精灵扩展模块', '实时状态', '功能说明', '状态'],
    };
  }

  return { ok: true, module, updatedAt: now, metrics: [], rows: [], columns: ['名称', '数据', '详情', '状态'] };
}

/** 执行单个原生子模块的具体动作（按钮立即执行或调度器调用） */
export async function executeNativeModuleAction(
  module: NativeModuleId,
  action: string,
  ctx: NativeModuleContext,
  payload: Record<string, unknown> = {},
): Promise<NativeActionResult> {
  const uIdx = ctx.uId || ctx.qq;
  let actions = 0;
  let authExpired = false;
  const notes: string[] = [];

  const step = async (
    ch: 'nc' | 'ncf' | 'mc',
    ep: string,
    params: Record<string, string | number>,
    label: string,
  ): Promise<CgiReply | null> => {
    if (authExpired) return null;
    const r = await callCgi(ctx, ch, ep, params, label);
    actions++;
    if (r.authExpired) {
      authExpired = true;
      return r;
    }
    notes.push(`${label}:${r.ok ? '✓' : pickMsg(r)}`);
    await sleep(140);
    return r;
  };

  if (module === 'mine') {
    if (action === 'egg' || action === 'run') {
      await step('nc', 'cgi_ios_mine?act=rgift', { uIdx, appid: 353 }, '砸开化石蛋');
    }
    if (action === 'furnace' || action === 'run') {
      await step('nc', 'cgi_equip_mine?act=qing_tong', { uIdx, appid: 353 }, '开启青铜熔炉');
    }
    if (action === 'upgrade' || (action === 'run' && ctx.farm.mineAutoUpgrade)) {
      await step('nc', 'cgi_ios_mine?act=lvup', { uIdx, appid: 353 }, '升级矿山');
    }
    if (action === 'cooperation' || (action === 'run' && ctx.farm.mineAutoCooperation)) {
      await step('nc', 'cgi_mine_cooperation?act=index', { uIdx, appid: 353 }, '同步矿山合作社');
    }
    if (action === 'equip_suit' || (action === 'run' && ctx.farm.mineAutoEquipSuit)) {
      const sr = await syncAndBuildMinerEquipSets(ctx);
      actions++;
      if (sr.authExpired) authExpired = true;
      notes.push(`装备组套:${sr.summary}`);
    }
    if (action === 'dispatch' || action === 'run') {
      await step('nc', 'cgi_ios_mine?act=index', { uIdx, appid: 353 }, '巡检经典矿山');
      await step('nc', 'cgi_distant_mine?act=index', { uIdx, appid: 353 }, '巡检梦幻矿山');
    }
  } else if (module === 'magic_ext') {
    if (action === 'gem_synth' || (action === 'run' && ctx.farm.mpAutoGemSynth)) {
      const gr = await runGemSynthRound(ctx, action === 'gem_synth');
      actions += Math.max(1, gr.totalSynth + gr.embedded);
      if (gr.authExpired) authExpired = true;
      notes.push(`宝石合成:${gr.summary}`);
    }
    if (action === 'gem_embed_all') {
      const er = await embedHeroGems(ctx, num(payload.heroIndex) || null, true);
      actions += Math.max(1, er.done);
      if (er.authExpired) authExpired = true;
      notes.push(`宝石镶嵌:${er.summary}`);
    }
    if (action === 'gem_ungem_all') {
      const ur = await ungemHeroEquips(ctx, num(payload.heroIndex) || null, false, true);
      actions += Math.max(1, ur.done);
      if (ur.authExpired) authExpired = true;
      notes.push(`宝石卸载:${ur.summary}`);
    }
    if (action === 'guard_equip' || (action === 'run' && ctx.farm.mpAutoGuardEquip)) {
      const gs = await syncGuardEquips(ctx);
      actions += 2;
      if (gs.authExpired) authExpired = true;
      notes.push(`守卫装备:${gs.summary}`);
    }
    if (action === 'guard_unequip_all') {
      const ur = await unequipGuardBatch(ctx, null);
      actions += Math.max(1, ur.done);
      if (ur.authExpired) authExpired = true;
      notes.push(`一键卸下守卫装备:${ur.summary}`);
    }
    if (action === 'guard_unequip_one') {
      const ur = await unequipGuardOne(ctx, num(payload.equipIndex), num(payload.heroIndex));
      actions++;
      if (ur.authExpired) authExpired = true;
      notes.push(`单件卸下:${ur.message}`);
    }
    if (action === 'guard_equip_one') {
      const er = await equipGuardOne(ctx, num(payload.equipIndex), num(payload.heroIndex));
      actions++;
      if (er.authExpired) authExpired = true;
      notes.push(`单件穿戴:${er.message}`);
    }
    if (action === 'yanling_up' || (action === 'run' && ctx.farm.mpAutoYanling)) {
      const yr = await runYanlingTrain(ctx);
      actions += Math.max(1, yr.totalUp);
      if (yr.authExpired) authExpired = true;
      notes.push(`言灵:${yr.summary}`);
    }
    if (action === 'dream_pk' || (action === 'run' && ctx.farm.mpDreamArenaEnable)) {
      await step('nc', 'cgi_dreamy_arena?act=index', { uIdx }, '检查梦幻竞技场');
      await step('nc', 'cgi_dreamy_arena?act=rank', { uIdx }, '拉取梦幻竞技场排行');
    }
    if (action === 'pasture_battle' || (action === 'run' && ctx.farm.mpPastureBattleEnable)) {
      const pb = await runPastureBattleRound(ctx, { manual: action === 'pasture_battle' });
      actions += Math.max(1, pb.actions);
      if (pb.authExpired) authExpired = true;
      notes.push(`牧野争霸:${pb.summary}`);
    }
    if (action === 'pasture_battle_clear') {
      const pb = await runPastureBattleRound(ctx, { forceClearAll: true });
      actions += Math.max(1, pb.actions);
      if (pb.authExpired) authExpired = true;
      notes.push(`牧野全下阵:${pb.summary}`);
    }
    if (action === 'mp_plant' || (action === 'run' && ctx.farm.mpPlantEnable)) {
      const pr = await runMagicPoolPlantRound(ctx);
      actions += Math.max(1, pr.actions);
      if (pr.authExpired) authExpired = true;
      notes.push(`魔法池种植:${pr.summary}`);
    }
    if (action === 'xuanyuan_claim' || (action === 'run' && ctx.farm.mpPlantAutoGetRewards)) {
      const xr = await claimXuanyuanRewards(ctx);
      actions += Math.max(1, xr.actions);
      if (xr.authExpired) authExpired = true;
      notes.push(`玄元奖励:${xr.summary}`);
    }
  } else if (module === 'deepsea') {
    if (action === 'skill_levelup' || action === 'skill_install' || action === 'skill_compose') {
      const op = action.replace('skill_', '') as 'levelup' | 'install' | 'compose';
      const sr = await runSubmarineSkillOp(ctx, op, payload);
      actions += sr.actions;
      if (sr.authExpired) authExpired = true;
      notes.push(`潜艇技能:${sr.summary}`);
    } else {
      const sr = await runSubmarineAutoRound(ctx);
      actions += Math.max(1, sr.actions);
      if (sr.authExpired) authExpired = true;
      notes.push(`潜艇自动化:${sr.summary}`);
    }
  } else if (module === 'lingbao') {
    await step('nc', 'query?act=2291001', { uIdx }, '同步灵宝背包');
    if (action === 'lottery' || (action === 'run' && ctx.farm.lingbaoAutoLottery)) {
      await step('nc', 'query?act=2288001', { uIdx }, '检查灵宝奖池');
      await step('nc', 'exchange?act=2288002', { uIdx, type: 1 }, '执行灵宝免费抽奖');
    }
    if (action === 'decompose' || (action === 'run' && ctx.farm.lingbaoAutoDecompose)) {
      await step('nc', 'query?act=2291002', { uIdx }, '检查可分解低星灵宝');
    }
    if (action === 'equip' || (action === 'run' && ctx.farm.lingbaoAutoEquip)) {
      await step('nc', 'magicquery?act=2010092', { uIdx }, '检查守卫灵宝装配');
    }
  } else if (module === 'family') {
    if (action === 'sign_task' || action === 'run') {
      await step('nc', 'cgi_farm_family?act=index', { uIdx }, '同步家族主页');
      await step('nc', 'cgi_farm_family?act=sign', { uIdx }, '家族签到');
      await step('nc', 'cgi_farm_family?act=task&task_type=query', { uIdx }, '查询家族任务');
    }
    if (action === 'tech_up' || (action === 'run' && ctx.farm.familyTechAutoUpgrade)) {
      const singleId = num(payload.id) || undefined;
      const tr = await runFamilyTechUpgrade(ctx, { singleTechId: singleId });
      actions += Math.max(1, tr.upgraded);
      if (tr.authExpired) authExpired = true;
      notes.push(`家族科技:${tr.summary}`);
    }
    if (action === 'beast_donate' || (action === 'run' && ctx.farm.familyBeastAutoDonate)) {
      const br = await runFamilyBeastDonate(ctx, action === 'beast_donate');
      actions += Math.max(1, br.totalCount);
      if (br.authExpired) authExpired = true;
      notes.push(`神兽供奉:${br.summary}`);
    }
  } else if (module === 'activities') {
    if (action === 'claim_nc' || action === 'run') {
      await step('nc', 'cgi_common_activity?act=index', { uIdx }, '扫描农场限时活动');
    }
    if (action === 'claim_mc' || action === 'run') {
      await step('mc', 'cgi_common_activity?act=index', { uIdx }, '扫描牧场限时活动');
      await step('mc', 'cgi_pasture_kingdoms_activity?act=a17index', { uIdx }, '扫描牧场常驻活动');
    }
    if (action === 'claim_vip' || action === 'run') {
      await step('nc', 'cgi_farm_mobile_vip?act=index', { uIdx }, '检查手农星爵VIP');
    }
    if (action === 'claim_mc_vip' || action === 'run') {
      await step('mc', 'cgi_pasture_vip_score?act=index', { uIdx }, '检查牧场VIP积分');
    }
    if (action === 'claim_weekly' || action === 'run') {
      await step('nc', 'cgi_farm_buling?act=shopIndex', { uIdx }, '检查补领商店');
      await step('nc', 'act_ios_monday?act=index', { uIdx }, '检查周一活动');
      await step('nc', 'act_ios_weekshop?act=index', { uIdx }, '检查每周特惠商店');
    }
    if (action === 'claim_mine_act' || action === 'run') {
      await step('nc', 'act_ios_xyb?act=index', { uIdx }, '激活幸运彩币');
      await step('nc', 'act_ios_kgsd?act=index', { uIdx }, '激活考古时代');
      await step('nc', 'act_ios_kgtg?act=index', { uIdx }, '激活矿工糖果');
    }
  } else if (module === 'storage_lock') {
    const lockCropIds = new Set<number>(parseIdList(ctx.farm.autoLockCropIds));
    if (action === 'lock_jieqi' || ctx.farm.autoLockJieqiCrop) {
      const rHb = await step('nc', 'cgi_farm_seedhb?act=index', { uIdx }, '查询本期节气作物');
      const d = rec(rHb?.data);
      for (const k of ['seed1', 'seed2', 'seed3', 'seed4', 'cIds', 'seeds']) {
        const val = d[k];
        if (typeof val === 'number' && val > 0) lockCropIds.add(val);
        else if (Array.isArray(val)) {
          for (const item of val) {
            const id = typeof item === 'number' ? item : num(rec(item).cId ?? rec(item).id);
            if (id > 0) lockCropIds.add(id);
          }
        }
      }
    }
    for (const cid of lockCropIds) {
      await step('ncf', 'cgi_farm_set_lock', { crop: cid, locktype: 1, place: 0 }, `锁定作物 #${cid}`);
    }
    for (const fid of parseIdList(ctx.farm.autoLockFishIds)) {
      await step('ncf', 'cgi_fish_rep_lock', { fId: fid, flag: 1, place: 0 }, `锁定成鱼 #${fid}`);
    }
  } else if (module === 'ranch_family') {
    if (action === 'sign' || action === 'run') {
      const signType = ctx.ranch.mcFamilySignMode === 'ticket' ? 2 : 1;
      await step('mc', 'cgi_pasture_family?act=sign', { uIdx, type: signType }, '牧场家族签到');
    }
    if (action === 'task_claim' || (action === 'run' && ctx.ranch.mcFamilyAutoTask)) {
      const taskId = num(payload.id);
      await step('mc', 'cgi_pasture_family?act=task&task_type=exchange', taskId ? { uIdx, id: taskId } : { uIdx }, '领取牧场家族任务奖励');
    }
    if (action === 'shop_buy' || (action === 'run' && ctx.ranch.mcFamilyShopItems.trim())) {
      const itemId = num(payload.id);
      if (itemId > 0) {
        await step('mc', 'cgi_pasture_family?act=shop&shop_type=exchange', { uIdx, id: itemId }, `兑换家族商品 #${itemId}`);
      } else {
        await step('mc', 'cgi_pasture_family?act=shop&shop_type=query', { uIdx }, '检查牧场家族商店');
      }
    }
    if (action === 'open_fudai' || (action === 'run' && ctx.ranch.mcAutoLuckyBag)) {
      await step('mc', 'cgi_pasture_altas_fudai', { uIdx }, '开启牧场福袋');
    }
  } else if (module === 'dreamland') {
    if (action === 'gift' || (action === 'run' && ctx.ranch.dreamlandAutoGift)) {
      await step('mc', 'cgi_pasture_kingdoms?act=gift', { uIdx }, '领取老农梦境礼包');
      await step('mc', 'cgi_pasture_kingdoms?act=modtask', { uIdx }, '领取老农梦境任务');
    }
    if (action === 'upgrade' || (action === 'run' && ctx.ranch.dreamlandAutoUpgrade)) {
      await step('mc', 'cgi_pasture_kingdoms?act=modhall', { uIdx }, '检查梦境大殿升级');
      await step('mc', 'cgi_pasture_kingdoms?act=modcamp', { uIdx }, '检查梦境军营升级');
    }
    if (action === 'study' || (action === 'run' && ctx.ranch.dreamlandAutoStudy)) {
      await step('mc', 'cgi_pasture_kingdoms?act=modart', { uIdx }, '研习梦境兵法');
      await step('mc', 'cgi_pasture_kingdoms?act=modcourse', { uIdx }, '学习梦境课程');
    }
    if (action === 'forge' || (action === 'run' && ctx.ranch.dreamlandAutoForge)) {
      await step('mc', 'cgi_pasture_kingdoms?act=modhero', { uIdx }, '检查梦境英雄装备');
      await step('mc', 'cgi_pasture_kingdoms?act=modfeed', { uIdx }, '梦境自动补兵');
    }
    if (action === 'arena' || (action === 'run' && ctx.ranch.dreamlandAutoArena)) {
      await step('mc', 'cgi_pasture_kingdoms_arena?act=opt', { uIdx }, '挑战老农梦境竞技场');
    }
  } else if (module === 'sprite_ext') {
    if (action === 'gold_tree' || (action === 'run' && ctx.ranch.spriteGoldTree)) {
      await step('mc', 'cgi_pasture_sprite_garden?act=index', { uIdx }, '检查精灵花园金钻树');
    }
    if (action === 'lord_gift' || (action === 'run' && ctx.ranch.spriteLordDailyGift)) {
      await step('mc', 'cgi_pasture_sprite_garden?act=lordgift', { uIdx }, '领取领主每日礼包');
    }
    if (action === 'perform_home' || (action === 'run' && (ctx.ranch.spritePerformHome || ctx.ranch.spritePerformAway))) {
      await step('mc', 'cgi_pasture_performe?act=index', { uIdx }, '同步表演场并执行派遣');
    }
    if (action === 'perform_pk' || (action === 'run' && ctx.ranch.spritePerformAutoPk)) {
      await step('mc', 'cgi_pasture_performe?act=pk', { uIdx }, '执行精灵表演场PK');
    }
    if (action === 'secret_box' || (action === 'run' && ctx.ranch.spriteSecretBox)) {
      await step('mc', 'cgi_pasture_performe?act=openbox', { uIdx, six: ctx.ranch.spriteSecretBoxSixOnly ? 1 : 0 }, '开启表演场神秘礼盒');
    }
  }

  return {
    ok: !authExpired,
    module,
    action,
    actions,
    authExpired,
    message: authExpired ? '账号授权已过期，请重新扫码授权' : (notes.length ? notes.join('；') : '操作完成'),
  };
}

/** 供后台大循环调用：自动运行所有在原生设置中开启的扩展子系统 */
export async function runEnabledNativeSubsystems(ctx: NativeModuleContext): Promise<boolean> {
  const jobs: Array<{ enabled: boolean; module: NativeModuleId }> = [
    { enabled: ctx.farm.mineAutoEnable, module: 'mine' },
    {
      enabled:
        ctx.farm.mpAutoGemSynth ||
        ctx.farm.mpAutoGuardEquip ||
        ctx.farm.mpAutoYanling ||
        ctx.farm.mpDreamArenaEnable ||
        ctx.farm.mpPastureBattleEnable,
      module: 'magic_ext',
    },
    { enabled: ctx.farm.lingbaoAutoEnable, module: 'lingbao' },
    { enabled: ctx.farm.familyTechAutoUpgrade || ctx.farm.familyBeastAutoDonate, module: 'family' },
    { enabled: ctx.farm.activityAutoEnable, module: 'activities' },
    {
      enabled: ctx.farm.autoLockJieqiCrop || Boolean(ctx.farm.autoLockCropIds.trim()) || Boolean(ctx.farm.autoLockFishIds.trim()),
      module: 'storage_lock',
    },
    { enabled: ctx.ranch.mcFamilyEnable, module: 'ranch_family' },
    { enabled: ctx.ranch.dreamlandEnable, module: 'dreamland' },
    {
      enabled:
        ctx.ranch.spriteGoldTree ||
        ctx.ranch.spriteLordDailyGift ||
        ctx.ranch.spritePerformHome ||
        ctx.ranch.spritePerformAway ||
        ctx.ranch.spritePerformAutoPk ||
        ctx.ranch.spriteSecretBox,
      module: 'sprite_ext',
    },
  ];

  for (const job of jobs) {
    if (!job.enabled) continue;
    const res = await executeNativeModuleAction(job.module, 'run', ctx);
    if (res.authExpired) return false;
  }
  return true;
}
