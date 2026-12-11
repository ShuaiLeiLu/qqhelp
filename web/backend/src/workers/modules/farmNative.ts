import { CROP_NAMES } from '../../cropNames.js';
import type {
  FarmGroup,
  FarmHelperPanelInput,
  FarmHelperPanelResult,
  FarmNativeAction,
  FarmNativeExports,
  FarmWorkContext,
  LandPanelInput,
  LandResult,
  NativeModuleSnapshot,
  NativeWorkResult,
  RunReason,
  TimeFarmActionInput,
  TimeFarmStatus,
  TimeYardActionInput,
  TimeYardData,
} from '../nativeContracts.js';
import { experienceInteger as integer } from '../experience.js';
import { desktopJieqiRewardScores } from './desktopJieqi.js';
import {
  desktopJieqiShopMatches,
  desktopJieqiSkillDetails,
  desktopJieqiSkillMatches,
  desktopJieqiSkillMax,
  desktopJieqiSunOffers,
} from './desktopJieqiUpgrades.js';
import {
  executeNativeFarmHelperPanel,
  executeNativeLandPanel,
  farmRuntimeState,
  openNativePackages,
  refreshNativeShopStats,
  runNativeFishExt,
  runNativeFriendScan,
  runNativeHiveExt,
  runNativeImmortals,
  runNativeLandPlant,
  runNativeNutrientClaim,
  runNativeOrderHouse,
  runNativeSeedEssenceExt,
  runNativeTransportExt,
  runNativeVipGarden,
  runNativeWishTreeExt,
  runNativeWorkshopExt,
  runNativeXiaotanExt,
  scanNativePackages,
} from './farmNativeHelpers.js';
import { readJieqiScorePlans } from './farmNativeOptions.js';
import {
  executeNativeTimeFarmAction,
  executeNativeTimeYardAction,
  readNativeTimeFarmStatus,
  readNativeTimeYard,
  runNativeJieqiScoreControl,
  runNativeJieqiSkills,
  runNativeJieqiSteal,
  runNativeTimeFarmWork,
  timeRuntimeState,
} from './timeNativeHelpers.js';

type Row = Record<string, unknown>;

const asRow = (v: unknown): Row => (v && typeof v === 'object' && !Array.isArray(v) ? (v as Row) : {});
const asRows = (v: unknown): Row[] => (Array.isArray(v) ? v.filter((x): x is Row => Boolean(x && typeof x === 'object')) : []);
const num = (v: unknown, def = 0): number => {
  const n = typeof v === 'number' ? v : parseInt(String(v ?? ''), 10);
  return Number.isFinite(n) ? n : def;
};

/**
 * Unified native Farm 1.0 + Time Farm + Time Yard + Jieqi scheduled/manual round.
 * Respects INV-2 (single land queue) and INV-3 (single time/jieqi queue).
 * Explicitly excludes overlapping domains (deepsea, storage_lock, ranch_family).
 */
export async function runFarmNativeRound(ctx: FarmWorkContext, reason: RunReason): Promise<NativeWorkResult> {
  if (!ctx.active()) return { ok: false, actions: 0, summary: '账号状态已停止' };
  const manual = reason === 'manual';
  const steps: Array<() => Promise<NativeWorkResult>> = [
    () => runNativeLandPlant(ctx, manual),
    () => runNativeVipGarden(ctx, manual),
    () => runNativeTimeFarmWork(ctx, manual),
    () => runNativeJieqiScoreControl(ctx, {
      dailySeed: true,
      orders: true,
      scoreReward: ctx.options.jieqiScoreReward || manual,
      sunExchange: ctx.options.jieqiToolExchange || ctx.options.hbAutoShopBuy || manual,
    }),
    () => runNativeJieqiSkills(ctx, manual),
    () => runNativeJieqiSteal(ctx, manual),
    () => runNativeTransportExt(ctx, manual),
    () => runNativeSeedEssenceExt(ctx, manual),
    () => runNativeHiveExt(ctx, manual),
    () => runNativeXiaotanExt(ctx, manual),
    () => runNativeWorkshopExt(ctx, manual),
    () => runNativeWishTreeExt(ctx, manual),
    () => runNativeOrderHouse(ctx, manual),
    () => runNativeFishExt(ctx, manual),
    () => (ctx.options.funcPkgAutoOpen || ctx.options.funcOpenLuckyBags)
      ? openNativePackages(ctx, { confirmed: true }, true)
      : Promise.resolve({ ok: true, actions: 0, summary: '' }),
    () => runNativeNutrientClaim(ctx, manual),
    () => runNativeImmortals(ctx, manual),
    () => runNativeFriendScan(ctx, manual),
  ];

  let totalActions = 0;
  let nextWakeAt: number | undefined;
  const summaries: string[] = [];

  for (const step of steps) {
    if (!ctx.active()) break;
    const res = await step();
    totalActions += res.actions;
    if (res.nextWakeAt !== undefined) {
      nextWakeAt = nextWakeAt === undefined ? res.nextWakeAt : Math.min(nextWakeAt, res.nextWakeAt);
    }
    if (res.authExpired) {
      return { ok: false, actions: totalActions, summary: res.summary || '授权已过期', authExpired: true, nextWakeAt };
    }
    if (!res.ok) {
      summaries.push(res.summary);
      return { ok: false, actions: totalActions, summary: summaries.filter(Boolean).join(' · ') || '农场原生巡检中止', nextWakeAt };
    }
    if (res.actions > 0 && res.summary) summaries.push(res.summary);
  }

  return {
    ok: true,
    actions: totalActions,
    summary: summaries.length ? summaries.join(' · ') : '农场 1.0 与时光/节气原生巡检完成',
    nextWakeAt,
  };
}

/** Read native snapshot for `farm_ext` or `jieqi` (read-only, zero state-mutating writes). */
export async function readFarmNative(ctx: FarmWorkContext, module: FarmGroup): Promise<NativeModuleSnapshot> {
  const updatedAt = Date.now();
  if (module === 'jieqi') {
    return readJieqiSnapshot(ctx, updatedAt);
  }
  return readFarmExtSnapshot(ctx, updatedAt);
}

async function readFarmExtSnapshot(ctx: FarmWorkContext, updatedAt: number): Promise<NativeModuleSnapshot> {
  const [rPkg, rVt, rBuling] = await Promise.all([
    ctx.cgi.callShark('nc', 'cgi_multipkg', { act: 'index', showtype: 1 }),
    ctx.cgi.callShark('nc', 'cgi_farm_get_virtualtools', {}),
    ctx.cgi.callShark('nc', 'cgi_farm_buling', { act: 'shopIndex' }),
  ]);
  if ([rPkg, rVt, rBuling].some((r) => r.authExpired)) {
    const expired = [rPkg, rVt, rBuling].find((r) => r.authExpired)!;
    ctx.onAuthExpired(expired.message);
    return { ok: false, module: 'farm_ext', updatedAt, message: '授权已过期', metrics: [], rows: [], columns: ['项目', '当前值', '说明', '状态'] };
  }

  const pkgList = asRows(asRow(rPkg.data).item ?? asRow(rPkg.data).list ?? asRow(rPkg.data).pkgs).filter((x) => num(x.num) > 0);
  const state = farmRuntimeState(ctx.accountId);
  if (rPkg.ok && integer(asRow(rPkg.data).ecode) === 0) {
    state.packages = pkgList.map((p) => {
      const id = num(p.id ?? p.itemid);
      return { id, num: num(p.num), name: String(p.name || `包裹${id}`) };
    }).filter((p) => p.id > 0);
    state.packagesScannedAt = ctx.nowSeconds();
  }

  const vtList = asRows(asRow(rVt.data).virtualtool ?? asRow(rVt.data).list ?? rVt.data);
  const bags: Record<number, number> = { 245: 0, 246: 0, 247: 0 };
  for (const it of vtList) {
    const id = num(it.id);
    if (Object.hasOwn(bags, id)) bags[id] = num(it.num);
  }
  const totalBags = bags[245] + bags[246] + bags[247];
  const shopList = asRows(asRow(rBuling.data).list ?? asRow(rBuling.data).shop);

  const rows: NativeModuleSnapshot['rows'] = [
    {
      id: 'fe-multipkg',
      name: '多选包裹自动开启',
      col1: `可选包裹 ${pkgList.length} 种`,
      col2: ctx.options.funcPkgIds ? `自动开启 ID：${ctx.options.funcPkgIds}` : '扫描后可指定 ID 二次确认开启',
      status: ctx.options.funcPkgAutoOpen ? '自动开启中' : '手动触发',
      action: { label: '扫描包裹', actionId: 'package_scan' },
    },
    {
      id: 'fe-shop-refresh',
      name: '捕鱼补领商店与福袋',
      col1: `商店 ${shopList.length} 项 · 福袋 ${totalBags} 个`,
      col2: ctx.options.funcBulingExchangeIds ? `兑换目标：${ctx.options.funcBulingExchangeIds}` : '铜/银/金福袋及捕鱼贝壳兑换',
      status: ctx.options.funcOpenLuckyBags || ctx.options.funcBulingExchangeIds.trim() ? '自动托管中' : '已同步',
      action: { label: '刷新商店', actionId: 'shop_refresh' },
    },
    {
      id: 'fe-transport',
      name: '运输机精细过滤与加速',
      col1: ctx.options.funcTransportEnable ? '已启用' : '待开启',
      col2: '支持订单类别/币种过滤、固定单限额与免费加速卡',
      status: ctx.options.funcTransportEnable ? '运行中' : '手动触发',
      action: { label: '巡检运输机', actionId: 'transport' },
    },
    {
      id: 'fe-seed-essence',
      name: '种子精华（159 名单过滤）',
      col1: ctx.options.funcSeedEssenceEnable ? '已启用' : '待开启',
      col2: `保留种子 ${ctx.options.funcSeedEssenceKeep} · 保留精华 ${ctx.options.funcSeedEssenceSaleKeep}`,
      status: ctx.options.funcSeedEssenceEnable ? '运行中' : '手动触发',
      action: { label: '巡检精华', actionId: 'seed_essence' },
    },
    {
      id: 'fe-hive',
      name: '蜂巢采蜜与进化日志',
      col1: ctx.options.funcBeeEnable ? '已启用' : '待开启',
      col2: `蜂蜜策略：${ctx.options.funcBeeHoneyMode}`,
      status: ctx.options.funcBeeEnable ? '运行中' : '手动触发',
      action: { label: '巡检蜂巢', actionId: 'hive' },
    },
    {
      id: 'fe-fish',
      name: '鱼塘配对 / 珍珠蚌 / 缺鱼补苗',
      col1: ctx.options.funcFishEnable ? '已启用' : '待开启',
      col2: '支持鱼塘收放、配对领奖、珍珠蚌喂养与 99999 白名单补苗',
      status: ctx.options.funcFishEnable ? '运行中' : '手动触发',
      action: { label: '巡检鱼塘', actionId: 'fish' },
    },
    {
      id: 'fe-order-house',
      name: '订单小屋',
      col1: ctx.options.funcOrderHouseEnable ? '已启用' : '待开启',
      col2: '钻石订单优先提交，超 3 天无钻石单自动刷新',
      status: ctx.options.funcOrderHouseEnable ? '运行中' : '手动触发',
      action: { label: '巡检小屋', actionId: 'order_house' },
    },
    {
      id: 'fe-nutrient',
      name: '红黄营养液 30-bit 任务与免费领',
      col1: ctx.options.yingyangyeTask || ctx.options.yingyangyeFreeBuy ? '已启用' : '待开启',
      col2: '每日领取免费红黄营养液与 30 项任务奖励',
      status: ctx.options.yingyangyeTask || ctx.options.yingyangyeFreeBuy ? '运行中' : '手动触发',
      action: { label: '领营养液', actionId: 'nutrient_claim' },
    },
    {
      id: 'fe-immortal',
      name: '四小仙供奉与功德簿',
      col1: ctx.options.xiaoxianEnable ? '已启用' : '待开启',
      col2: '按序供奉四小仙、收功德簿，-10002 仅显式勾选才删好友',
      status: ctx.options.xiaoxianEnable ? '运行中' : '手动触发',
      action: { label: '执行供奉', actionId: 'immortal_offer' },
    },
    {
      id: 'fe-vip-garden',
      name: 'VIP 花园迷人藤',
      col1: '原生托管',
      col2: '迷人藤种植、药水加速/冷却与花园升级',
      status: '就绪',
      action: { label: '巡检花园', actionId: 'vip_garden' },
    },
    {
      id: 'fe-friend-scan',
      name: '好友农场三模式扫描',
      col1: '优先/可操作/全量',
      col2: '除虫、除草、浇水统一账号扫描',
      status: '就绪',
      action: { label: '扫描好友', actionId: 'friend_scan' },
    },
    {
      id: 'fe-land-plant',
      name: '菜地逐地种植策略',
      col1: ctx.options.landPlantRulesEnable ? '已启用规则' : '常规模式',
      col2: ctx.options.plantingRules ? `规则：${ctx.options.plantingRules.slice(0, 48)}` : '支持 #1/#2/#3 节气占位、拒收拒铲、手套与二季秒熟',
      status: ctx.options.landPlantRulesEnable ? '自动生效' : '默认模式',
      action: { label: '按规则执行', actionId: 'land_plant' },
    },
  ];

  for (const p of pkgList.slice(0, 20)) {
    const pid = num(p.id ?? p.itemid);
    if (pid <= 0) continue;
    rows.push({
      id: `fe-pkg-${pid}`,
      name: `包裹 #${pid} · ${String(p.name || '多选礼包')}`,
      col1: `库存 ${num(p.num)} 个`,
      col2: '点击开启（自动携带二次确认）',
      status: '背包中',
      action: { label: '开启', actionId: 'package_open', payload: { itemIds: [pid], confirmed: true } },
    });
  }

  return {
    ok: true,
    module: 'farm_ext',
    updatedAt,
    columns: ['项目', '当前状态', '详情说明', '模式'],
    metrics: [
      { label: '多选包裹种类', value: `${pkgList.length} 种`, tone: 'accent' },
      { label: '铜/银/金福袋', value: `${totalBags} 个`, tone: 'orange' },
      { label: '补领商店商品', value: `${shopList.length} 项`, tone: 'green' },
      { label: '逐地种植规则', value: ctx.options.landPlantRulesEnable ? '已启用' : '默认播种' },
    ],
    rows,
  };
}

async function readJieqiSnapshot(ctx: FarmWorkContext, updatedAt: number): Promise<NativeModuleSnapshot> {
  const [rInfo, rShop, rSkill, rOrd] = await Promise.all([
    ctx.cgi.callNC('NCHBHome', {}),
    ctx.cgi.callNC('NCHBShopHome', { type: 2 }),
    ctx.cgi.callNC('NCHBSkillHome', {}),
    ctx.cgi.callNC('NCHBOrderHome', { type: 1 }),
  ]);
  if ([rInfo, rShop, rSkill, rOrd].some((r) => r.authExpired)) {
    const expired = [rInfo, rShop, rSkill, rOrd].find((r) => r.authExpired)!;
    ctx.onAuthExpired(expired.message);
    return { ok: false, module: 'jieqi', updatedAt, message: '授权已过期', metrics: [], rows: [], columns: ['项目', '数值', '说明', '状态'] };
  }

  const dInfo = asRow(rInfo.data);
  const dShop = asRow(rShop.data);
  const dSkill = asRow(rSkill.data);
  const dOrd = asRow(rOrd.data);
  const score = num(dInfo.score ?? dOrd.weekScore ?? dOrd.score);
  const sun = num(dShop.sun ?? dInfo.sun ?? dInfo.sunshine);
  const points = integer(dSkill.yinyangDian);
  const seedList = asRows(dInfo.seedList);
  const tasks = asRows(dOrd.tasks ?? dOrd.task ?? dOrd.orders ?? dOrd.list).slice(0, 9);
  const skillList = asRows(dSkill.skillList);
  const shopItems = desktopJieqiSunOffers(dShop.itemList);
  const plans = readJieqiScorePlans(ctx.options);
  const timeState = timeRuntimeState(ctx.accountId);

  const rows: NativeModuleSnapshot['rows'] = [];
  for (let i = 0; i < seedList.length; i++) {
    const sid = num(seedList[i].id);
    const cnt = num(seedList[i].count ?? seedList[i].num);
    const cropName = ctx.gamedata.crop(sid)?.name ?? CROP_NAMES[String(sid)] ?? `节气种子#${sid}`;
    rows.push({
      id: `jq-seed-${sid || i}`,
      name: `本期节气 #${i + 1} · ${cropName}`,
      col1: `ID ${sid}`,
      col2: `进度/数量 ${cnt} · 规则占位 #${i + 1}`,
      status: cnt >= 4 ? '本周主打' : '已同步',
      action: { label: '领每日种子', actionId: 'daily_seed' },
    });
  }
  for (let i = 0; i < tasks.length; i++) {
    const t = tasks[i];
    const needId = num(t.needId ?? t.cId ?? t.cropId);
    const needNum = num(t.needNum ?? t.num);
    const isSp = num(t.special ?? t.isSpecial) > 0;
    const cropName = needId > 0 ? (ctx.gamedata.crop(needId)?.name ?? CROP_NAMES[String(needId)] ?? `作物#${needId}`) : '未知作物';
    rows.push({
      id: `jq-order-${i + 1}`,
      name: `节气订单 #${i + 1}${isSp ? '（特殊）' : '（普通）'}`,
      col1: `${cropName} × ${needNum}`,
      col2: `控分方案 ${plans.active}`,
      status: num(t.status) === 5 ? '冷却中' : num(t.status) === 1 ? '可处理' : '已同步',
      action: { label: '巡检订单', actionId: 'orders' },
    });
  }
  for (const sk of skillList) {
    const skId = integer(sk.id);
    const lv = integer(sk.lv);
    if (skId === undefined || skId < 1 || skId > 24 || lv === undefined || lv < 0) continue;
    const detail = desktopJieqiSkillDetails(skId, sk.effectValue);
    rows.push({
      id: `jq-skill-${skId}`,
      name: `${detail.name}祝福 · ${detail.group}`,
      col1: `Lv.${lv} / ${desktopJieqiSkillMax}`,
      col2: detail.effect === undefined ? '' : `加成 ${detail.effect}`,
      status: lv >= desktopJieqiSkillMax ? '已满级' : desktopJieqiSkillMatches(ctx.options.hbWishSkillItem, skId) ? '已选' : '已同步',
      action: lv < desktopJieqiSkillMax ? { label: '升级技能', actionId: 'skill_up' } : undefined,
    });
  }
  rows.push({
    id: 'jq-score-reward',
    name: '向日葵积分档位奖励',
    col1: `当前 ${score} 分`,
    col2: `档位 ${desktopJieqiRewardScores.join('/')}`,
    status: ctx.options.jieqiScoreReward ? '自动领取中' : '已同步',
    action: { label: '领取分奖', actionId: 'score_reward' },
  });
  rows.push({
    id: 'jq-sun-shop',
    name: '节气阳光兑换商店',
    col1: `阳光 ${sun} · ${shopItems.length} 项商品`,
    col2: `兑换目标 ${ctx.options.hbAutoShopBuyItem}`,
    status: ctx.options.jieqiToolExchange || ctx.options.hbAutoShopBuy ? '自动兑换中' : '已同步',
    action: { label: '巡检兑换', actionId: 'sun_exchange' },
  });
  for (const item of shopItems) {
    rows.push({
      id: `jq-sun-item-${item.id}`,
      name: item.amount && item.amount > 1 ? `${item.name} × ${item.amount}` : item.name,
      col1: `${item.price} 阳光`,
      col2: `已兑 ${item.bought} / ${item.limit}`,
      status: item.bought >= item.limit ? '已达限额' : desktopJieqiShopMatches(ctx.options.hbAutoShopBuyItem, item) ? '已选' : '已同步',
    });
  }

  return {
    ok: num(dInfo.ecode, -1) === 0 || tasks.length > 0 || seedList.length > 0,
    module: 'jieqi',
    updatedAt,
    message: num(dInfo.ecode, -1) !== 0 ? String(dInfo.direction || '节气数据同步中') : undefined,
    columns: ['项目', '进度/数值', '详情说明', '状态'],
    metrics: [
      { label: '向日葵积分', value: `${score}（方案${plans.active}）`, tone: 'green' },
      { label: '阳光值', value: String(sun), tone: 'orange' },
      { label: '节气点', value: points === undefined ? '待同步' : String(points), tone: 'accent' },
      { label: '偷种状态', value: timeState.steal.summary || `今日 ${timeState.steal.confirmed}/10` },
    ],
    rows,
  };
}

/**
 * Frozen native action dispatcher for `farm_ext` (20 actions) and `jieqi` (6 actions).
 */
export async function actFarmNative(ctx: FarmWorkContext, ...args: FarmNativeAction): Promise<NativeWorkResult> {
  const [module, action, payload] = args;
  if (!ctx.active()) return { ok: false, actions: 0, summary: '账号状态已停止' };

  if (module === 'jieqi') {
    switch (action) {
      case 'run':
        return runNativeJieqiScoreControl(ctx, { dailySeed: true, orders: true, scoreReward: true, sunExchange: true });
      case 'daily_seed':
        return runNativeJieqiScoreControl(ctx, { dailySeed: true });
      case 'score_reward':
        return runNativeJieqiScoreControl(ctx, { scoreReward: true });
      case 'orders':
        return runNativeJieqiScoreControl(ctx, { orders: true });
      case 'sun_exchange':
        return runNativeJieqiScoreControl(ctx, { sunExchange: true });
      case 'skill_up':
        return runNativeJieqiSkills(ctx, true);
      default:
        return { ok: false, actions: 0, summary: `未知节气动作：${String(action)}` };
    }
  }

  switch (action) {
    case 'run':
      return runFarmNativeRound(ctx, 'manual');
    case 'transport':
      return runNativeTransportExt(ctx, true);
    case 'seed_essence':
      return runNativeSeedEssenceExt(ctx, true);
    case 'hive':
      return runNativeHiveExt(ctx, true);
    case 'xiaotan':
      return runNativeXiaotanExt(ctx, true);
    case 'workshop_ext':
      return runNativeWorkshopExt(ctx, true);
    case 'wish_tree':
      return runNativeWishTreeExt(ctx, true);
    case 'order_house':
      return runNativeOrderHouse(ctx, true);
    case 'land_plant':
      return runNativeLandPlant(ctx, true);
    case 'time_farm':
      return runNativeTimeFarmWork(ctx, true);
    case 'time_yard': {
      const yard = await readNativeTimeYard(ctx);
      const errMsg = 'message' in yard && typeof yard.message === 'string' ? yard.message : '时光小院同步失败';
      return { ok: yard.ok, actions: 0, summary: yard.ok ? `时光小院 Lv.${yard.level} 银子 ${yard.silver}` : errMsg };
    }
    case 'jieqi':
      return runNativeJieqiScoreControl(ctx, { dailySeed: true, orders: true, scoreReward: true, sunExchange: true });
    case 'fish':
      return runNativeFishExt(ctx, true);
    case 'package_scan':
      return (await scanNativePackages(ctx)).result;
    case 'package_open':
      return openNativePackages(ctx, payload as { itemIds?: unknown; confirmed?: unknown }, false);
    case 'shop_refresh':
      return refreshNativeShopStats(ctx);
    case 'nutrient_claim':
      return runNativeNutrientClaim(ctx, true);
    case 'immortal_offer':
      return runNativeImmortals(ctx, true);
    case 'vip_garden':
      return runNativeVipGarden(ctx, true);
    case 'friend_scan':
      return runNativeFriendScan(ctx, true);
    default:
      return { ok: false, actions: 0, summary: `未知农场扩展动作：${String(action)}` };
  }
}

export function readTimeFarmStatus(ctx: FarmWorkContext): TimeFarmStatus {
  return readNativeTimeFarmStatus(ctx);
}

export function actTimeFarm(ctx: FarmWorkContext, input: TimeFarmActionInput): Promise<NativeWorkResult> {
  return executeNativeTimeFarmAction(ctx, input);
}

export function readTimeYard(ctx: FarmWorkContext): Promise<TimeYardData> {
  return readNativeTimeYard(ctx);
}

export function actTimeYard(ctx: FarmWorkContext, input: TimeYardActionInput): Promise<{ ok: boolean; message: string }> {
  return executeNativeTimeYardAction(ctx, input);
}

export function actLandPanel(ctx: FarmWorkContext, input: LandPanelInput): Promise<LandResult> {
  return executeNativeLandPanel(ctx, input);
}

export function actFarmHelperPanel(ctx: FarmWorkContext, input: FarmHelperPanelInput): Promise<FarmHelperPanelResult> {
  return executeNativeFarmHelperPanel(ctx, input);
}

// Compile-time conformance check against frozen FarmNativeExports in nativeContracts.ts
export const farmNativeExports: FarmNativeExports = {
  runFarmNativeRound,
  readFarmNative,
  actFarmNative,
  readTimeFarmStatus,
  actTimeFarm,
  readTimeYard,
  actTimeYard,
  actLandPanel,
  actFarmHelperPanel,
};
