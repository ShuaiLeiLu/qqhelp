import { RanchFamilySchedule } from '../shark/ranchFamily/host.js';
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
import type { SharkTransportRunner } from '../shark/transport.js';
import type { SharkSeedEssenceRunner } from '../shark/seedEssence.js';
import type { SharkHiveRunner } from '../shark/hive.js';
import type { SharkFishRunner } from '../shark/fish.js';
import { AutomaticWorkSuspended, withAutomaticWork, type CgiClient, type CgiReply, type CgiWorkDomain } from '../qq/cgi.js';
import { farmTimeYardTreasures, timeYardTreasuresEnabled } from './modules/timeYard.js';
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
import { guardPanelActions, guardPanelSnapshot, runGuardPanelAction } from './modules/guardEquip.js';
import { queryYanlingState, runYanlingTrain } from './modules/yanling.js';
import {
  embedHeroGems,
  cachedGemBag,
  fetchGemBag,
  gemName,
  gemSelectionError,
  gemPanelTypes,
  controlGemType,
  synthSelectedGem,
  runGemSynthRound,
  ungemHeroEquips,
} from './modules/gemSynth.js';
import { withMagicEquipment } from './modules/magicPoolGemVault.js';
import { recordZxzEquipment, type ZxzEquipmentStore } from './modules/magicPoolZxzEquipment.js';
import { runMagicZxz, type ZxzStateStore } from './modules/magicPoolZxz.js';
import {
  getYanlingDisplayName,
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
import { runStorageFruitLock } from './modules/storageLock.js';
import {
  fetchLingbaoSnapshot,
  runLingbaoAutoEquip,
  runLingbaoLottery,
} from './modules/lingbao.js';
import {
  queryDreamArenaSummary,
  runDreamArenaRound,
  setDreamArenaTeam,
} from './modules/dreamArena.js';
import {
  fetchDreamlandSnapshot,
  runDreamlandActivities,
  runDreamlandArena,
  runDreamlandDailyGifts,
  runDreamlandForgeAndCamp,
  runDreamlandStudy,
  runDreamlandUpgrade,
} from './modules/dreamland.js';
import {
  fetchRanchFamilySnapshot,
  runRanchFamilyCompanionSuite,
  runRanchFamilyShop,
  runRanchFamilySign,
  runRanchFamilyTasks,
} from './modules/ranchFamily.js';
import {
  fetchSpriteSuiteSnapshot,
  runSpriteFamilyBattle,
  runSpriteGardenGoldTree,
  runSpriteLordAndMatch,
  runSpriteNurtureAndShop,
  runSpritePerformManage,
  runSpritePerformPk,
  runSpriteSecretBox,
} from './modules/spriteSuite.js';
import {
  fetchRanchEnhancedSnapshot,
  runRanchAquaEnhanced,
  runRanchFriendInteractions,
} from './modules/ranchEnhanced.js';
import { runFarmLandPlantRound } from './modules/farmLandPlant.js';
import {
  fetchJieqiSnapshot,
  runJieqiControl,
  runTimeFarmRound,
  type TimeFarmSuiteResult,
} from './modules/timeFarmSuite.js';
import { timeLandGrowthEnabled, type TimeLandGrowthResult } from './modules/timeLandGrowth.js';
import {
  runFarmHelperDaily,
} from './modules/farmHelperSuite.js';
import {
  fetchFarmExtSnapshot,
  runFishAndPkgRound,
  runHiveRound,
  runOrderHouseRound,
  runSeedEssenceRound,
  runTransportOrderRound,
  runWishTreeRound,
  runWorkshopExtRound,
  runXiaotanRound,
} from './modules/farmFuncSuite.js';
import {
  buildMinerEquipSets,
  formatMinerPlanIds,
  parseExcludeQualities,
  parseIgnoreIdx,
  syncAndBuildMinerEquipSets,
} from './modules/minerEquipSuit.js';
import {
  fetchMineSubSnapshot,
  runClassicMineRound,
  runDreamMineRound,
  runMineCooperationRound,
  runMineFurnaceAndTasksRound,
  runMineShopAndArenaRound,
} from './modules/mineSuite.js';
import {
  runMagicPoolDailyModules,
  runMagicPoolFamilyBattles,
  runMagicPoolTowersAndArena,
} from './modules/magicPoolL.js';
import {
  fetchMagicBattlesLiveSnapshot,
  runExploreSecretRealmRound,
  runMagicPoolFullExtras,
} from './modules/magicPoolFull.js';
import {
  getActivitiesSnapshot,
  runActivitiesByDomain,
  runActivitiesCatalog,
  type ActivitiesSnapshotView,
  type ActivitySuiteResult,
} from './modules/activitiesSuite.js';
import { runActivitiesExtRound } from './modules/activitiesExt.js';

export type NativeModuleId =
  | 'mine'
  | 'mine_dream'
  | 'mine_furnace'
  | 'mine_coop_shop'
  | 'magic_ext'
  | 'mp_plant'
  | 'mp_equip'
  | 'mp_gem_yanling'
  | 'mp_arena'
  | 'mp_pasture'
  | 'mp_battles'
  | 'deepsea'
  | 'lingbao'
  | 'family'
  | 'activities'
  | 'storage_lock'
  | 'jieqi'
  | 'farm_ext'
  | 'ranch_family'
  | 'ranch_ext'
  | 'dreamland'
  | 'sprite_ext';

export interface NativeModuleContext {
  checkGuardHost?: () => void;
  readGuardRule?: () => { excludeQualities?: unknown } | undefined;
  /** Total attempts for activity plugin reads whose original request declares retryCount: 3. */
  activityQueryAttempts?: 4;
  readGuardPlayerVersion?: () => string;
  activityPlayerClient?: { platform: number; version: string };
  readActivityPlayerClient?: () => { platform: number; version: string };
  dreamArenaAuthorized?: () => Promise<boolean>;
  dreamArenaScheduled?: () => boolean;
  runLegacyLandPlant(rule: Record<string, unknown>): Promise<import('../shark/landPlant.js').LandResult>;
  submarineOilCache?: { load(): { startIndex: number; cacheUntil: number }; save(index: number, until: number): void };
  withDeepSea?: <T>(run: () => Promise<T>) => Promise<T>;
  storageLockPluginEnabled?: boolean;
  pasturePluginEnabled?: boolean;
  uId: string;
  qq: string;
  cgi: CgiClient;
  magicPoolRewards?: import('../qq/gamedata.js').MagicPoolRewardCatalog;
  fruitWarehouseCatalog?: Pick<import('../qq/gamedata.js').GameData, 'crop' | 'cropShopTags'>;
  farmNowSeconds?: () => number;
  timeFarmActive?: () => boolean;
  farmVipExpiresAt?: () => number;
  ranchActivityVip?: () => { expiresAt: number; vip: number } | undefined;
  farmLevel?: () => number;
  farmVipLevel?: () => number;
  magicRewardsActive?: () => boolean;
  runMagicTreasure?: () => Promise<import('./modules/magicPoolL.js').MagicPoolLResult | undefined>;
  runMagicGold?: () => Promise<import('./modules/magicPoolGold.js').MagicGoldRound | undefined>;
  runMagicGemVault?: () => Promise<import('./modules/magicPoolGemVault.js').GemVaultRound | undefined>;
  magicGemVaultJournal?: import('./modules/magicPoolGemVault.js').GemVaultJournalStore;
  magicZxzEquipment?: ZxzEquipmentStore;
  magicZxzOutfit?: import('./modules/magicPoolZxzOutfits.js').ZxzOutfitStore;
  magicZxzState?: ZxzStateStore;
  runMagicZxz?: () => Promise<Awaited<ReturnType<typeof runMagicZxz>> | undefined>;
  runMagicFarmBoard?: () => Promise<import('./modules/magicPoolFarmBoard.js').FarmBoardRound | undefined>;
  magicFarmBoardJournal?: import('./modules/magicPoolFarmBoard.js').FarmBoardJournalStore;
  runMagicXingju?: () => Promise<import('./modules/magicPoolXingju.js').XingjuRound | undefined>;
  magicXingjuJournal?: import('./modules/magicPoolXingju.js').XingjuJournalStore;
  runMagicDragonGate?: () => Promise<import('./modules/magicPoolDragonGate.js').DragonGateRound | undefined>;
  magicDragonGateStore?: import('./modules/magicPoolDragonGate.js').DragonGateStore;
  magicDragonCropName?: (id: number) => string | undefined;
  magicGoldVip?: (now: number) => boolean;
  magicSealShopActive?: () => boolean;
  magicSaleOfferActive?: () => boolean;
  farm: FarmOptions;
  runTransport: SharkTransportRunner['run'];
  runSeedEssence: SharkSeedEssenceRunner['run'];
  runHive: SharkHiveRunner['run'];
  runFish: SharkFishRunner['run'];
  runTimeYard: () => Promise<TimeFarmSuiteResult>;
  runTimeLandGrowth: () => Promise<TimeLandGrowthResult>;
  runJieqiClaims: (seed: boolean, rewards: boolean, maintenance?: 'read' | 'run') => Promise<import('./modules/desktopJieqi.js').DesktopJieqiClaimsResult>;
  runJieqiUpgrades: (mode: 'shop' | 'skills') => Promise<import('./modules/desktopJieqiUpgrades.js').DesktopJieqiUpgradeResult>;
  runJieqiOrders: () => Promise<import('./modules/desktopJieqiOrders.js').DesktopJieqiOrdersResult>;
  runNutrientTasks: () => Promise<import('./modules/nutrientTasks.js').NutrientTaskResult>;
  runFarmHelperImmortals: () => ReturnType<import('../shark/farmHelperImmortals.js').HelperImmortals['run']>;
  runHelperDailyRules: () => ReturnType<import('../shark/farmHelper/host.js').FarmHelperWork['step']>;
  runNativeHelperFriends: () => ReturnType<typeof import('../shark/farmHelperFriends.js').runHelperFriends>;
  runFarmHelperGarden: () => ReturnType<import('../shark/farmHelperGarden.js').HelperGarden['step']>;
  runFarmHelperVip: () => Promise<import('./modules/farmHelperVipLand.js').FarmHelperVipResult>;
  runFarmHelperExperience?: () => Promise<import('./modules/farmHelperExperience.js').FarmHelperExpResult | undefined>;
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
  installLabel?: string;
  shipName?: string;
  voyage?: { index: number | string; level: string; status: string; remaining: string; info: string; skills: string };
  id: string;
  name: string;
  col1: string;
  col2: string;
  status: string;
  action?: { label: string; actionId: string; disabled?: boolean; payload?: Record<string, unknown> };
  secondaryAction?: NativeRow['action'];
}

export interface NativeModuleSnapshot {
  exploration?: [string,string,string,string][];
  explorationErrorRow?: string;
  guard?: ReturnType<typeof guardPanelSnapshot>;
  gemTypes?: Array<{ type: string; target: number; running: boolean }>;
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

  if (module === 'mine_dream' || module === 'mine_furnace' || module === 'mine_coop_shop') {
    const snap = await fetchMineSubSnapshot(module, ctx);
    const cols: [string, string, string, string] =
      module === 'mine_dream'
        ? ['梦幻矿洞 / 派遣 / 赤晶', '等级 / 目标', '深度 / 详情', '状态']
        : module === 'mine_furnace'
          ? ['装备 / 熔炉 / 任务', '等级 / 星级 / 阶数', '品质 / 战力 / 说明', '状态']
          : ['合作社 / 商店 / 竞技场', '消耗 / 状态', '限购 / 配置', '状态'];
    return { ok: snap.ok, module, updatedAt: now, message: snap.message, metrics: snap.metrics, rows: snap.rows, columns: cols };
  }

  if (module === 'mp_plant') {
    const rXy = await queryMagicPlantOverview(ctx);
    if (rXy.authExpired) {
      return { ok: false, module, updatedAt: now, message: '授权已过期', metrics: [], rows: [], columns: ['种植项目', '实时数据', '策略配置', '状态'] };
    }
    const modeMap: Record<string, string> = { '0': '关闭', '1': '自动核算每日颗数', '2': '4周手动排期' };
    const rows: NativeRow[] = [
      {
        id: 'mp-plant-xy',
        name: '玄元周期种植与奖励',
        col1: `周分 ${rXy.weekscore} · 今日 ${rXy.daycount} 颗 (+${rXy.dayscore}分)`,
        col2: `模式：${modeMap[String(ctx.farm.mpPlantXuanyuanMode || '0')] || '关闭'} · 目标 ${ctx.farm.mpPlantScoreTarget} 分`,
        status: ctx.farm.mpPlantAutoGetRewards ? '自动领奖中' : '已同步',
        action: { label: '领玄元奖', actionId: 'xuanyuan_claim' },
      },
      {
        id: 'mp-plant-stock',
        name: '玄元种子 & 神奇绿液库存',
        col1: `普通玄元 ${rXy.xyStock} · 高级玄元 ${rXy.advXyStock}`,
        col2: `神奇绿液 ${rXy.greenTea} 瓶 · 每颗耗 ${ctx.farm.mpPlantGreenTeaPerSeed} 瓶`,
        status: rXy.greenTea > 0 ? '绿液充足' : '绿液不足',
        action: { label: '执行种植', actionId: 'mp_plant' },
      },
      {
        id: 'mp-plant-lands',
        name: '魔法土地优先级播种',
        col1: `空地 ${rXy.emptyLands} / 共 ${rXy.totalLands} 块`,
        col2: `优先队列 ${(ctx.farm.mpPlantPriority || []).length} 类 · 禁用 ${(ctx.farm.mpPlantDisabledSeeds || []).length} 类`,
        status: ctx.farm.mpPlantEnable ? '自动托管中' : '手动触发',
        action: { label: '立即播种', actionId: 'mp_plant' },
      },
    ];
    return {
      ok: rXy.ok,
      module,
      updatedAt: now,
      metrics: [
        { label: '玄元周积分', value: String(rXy.weekscore), tone: 'green' },
        { label: '今日已种', value: `${rXy.daycount} 颗`, tone: 'accent' },
        { label: '神奇绿液', value: `${rXy.greenTea} 瓶`, tone: 'orange' },
        { label: '玄元库存 / 空地', value: `${rXy.xyStock}+${rXy.advXyStock} · 空${rXy.emptyLands}/${rXy.totalLands}` },
      ],
      rows,
      columns: ['种植项目', '实时数据', '策略配置', '状态'],
    };
  }

  if (module === 'mp_equip') {
    const guard = guardPanelSnapshot(ctx);
    const heroes = new Map(guard.heroes.map(h => [h.heroIndex, h.name]));
    const sorted = [...guard.equips].sort((a, b) =>
      Number(b.heroIndex > 0) - Number(a.heroIndex > 0) || b.quality - a.quality || b.star - a.star || b.lv - a.lv);
    return { module, updatedAt: now, ok: true, guard,
      metrics: [
        { label: '守卫总数', value: guard.heroes.length + ' 名' },
        { label: '装备总数', value: guard.equips.length + ' 件', tone: 'accent' },
        { label: '已穿戴', value: guard.wornCount + ' 件', tone: 'green' },
        { label: '空闲装备', value: guard.freeCount + ' 件', tone: 'orange' },
      ],
      rows: sorted.map(eq => ({
        id: 'eq-' + eq.equipIndex, name: eq.name + ' (#' + eq.equipIndex + ')',
        col1: `${eq.typeName} · ${eq.qualityName} · Lv.${eq.lv}`,
        col2: `${eq.star}/${eq.maxStar}★ · 聚灵${eq.juling} · 宝石${eq.gems.filter(g => g > 0).length}颗`,
        status: eq.heroIndex > 0 ? (heroes.get(eq.heroIndex) ?? '未知守卫') + '(#' + eq.heroIndex + ')' : '空闲背包',
        action: eq.heroIndex > 0 ? { label: '卸下', actionId: 'guard_unequip_one',
          payload: { equipIndex: eq.equipIndex, heroIndex: eq.heroIndex } } : undefined,
      })),
      columns: ['装备名称', '部位 / 品质 / 等级', '星级 / 聚灵 / 宝石', '穿戴状态'],
    };
  }

  if (module === 'mp_gem_yanling') {
    const [rGemBag, rYl] = await Promise.all([
      withMagicEquipment(ctx.cgi, async () => cachedGemBag(ctx.cgi) ?? await fetchGemBag(ctx)), queryYanlingState(ctx),
    ]);
    if (rGemBag.authExpired || rYl.authExpired) {
      return { ok: false, module, updatedAt: now, message: '授权已过期', metrics: [], rows: [], columns: ['宝石 / 言灵', '数量 / 等级', '详情 / 目标', '状态'] };
    }
    const rows: NativeRow[] = [];
    for (const yl of rYl.yanlings) {
      rows.push({
        id: `yl-${yl.id}`,
        name: `言灵 · ${getYanlingDisplayName(yl.id)} (#${yl.id})`,
        col1: `Lv.${yl.level} · ${yl.star}★`,
        col2: `碎片 ${yl.pieces} · 资质丹 ${rYl.pillNum}`,
        status: ctx.farm.mpAutoYanling ? '自动培养中' : '已同步',
        action: { label: '升星培养', actionId: 'yanling_up' },
      });
    }
    const gemEntries = Object.entries(rGemBag.bag)
      .map(([id, cnt]) => ({ id: Number(id), cnt: Number(cnt) }))
      .filter((g) => g.cnt > 0)
      .sort((a, b) => b.id - a.id);
    for (const g of gemEntries) {
      rows.push({
        id: `gem-${g.id}`,
        name: `宝石 · ${gemName(g.id)}`,
        col1: `库存 ${g.cnt} 颗`,
        col2: `合成目标 ${ctx.farm.mpGemTargetLevel} 级 · 镶嵌下限 ${ctx.farm.mpGemEmbedLv} 级`,
        status: g.cnt >= 3 ? '可合成' : '库存',
        action: g.cnt >= 3 ? { label: '合成一次', actionId: 'gem_single', payload: { id: g.id } } : undefined,
        secondaryAction: g.cnt >= 3 ? { label: '批量合成', actionId: 'gem_batch', payload: { id: g.id } } : undefined,
      });
    }
    return {
      ok: rGemBag.ok || rYl.ok,
      gemTypes: gemPanelTypes(ctx.cgi),
      module,
      updatedAt: now,
      metrics: [
        { label: '背包宝石总数', value: `${rGemBag.totalGems} 颗`, tone: 'accent' },
        { label: '宝石种类', value: `${gemEntries.length} 种` },
        { label: '言灵总数', value: `${rYl.yanlings.length} 项`, tone: 'green' },
        { label: '资质丹库存', value: `${rYl.pillNum}`, tone: 'orange' },
      ],
      rows,
      columns: ['宝石 / 言灵', '数量 / 等级', '详情 / 目标', '状态'],
    };
  }

  if (module === 'mp_arena') {
    const rDream = await queryDreamArenaSummary(ctx);
    if (rDream.authExpired) {
      return { ok: false, module, updatedAt: now, message: '授权已过期', metrics: [], rows: [], columns: ['榜单排名 / 玩家', 'QQ / 编号', '竞技场战力', '状态'] };
    }
    const maxPwr = ctx.farm.mpDreamArenaMaxPower || ctx.farm.mpDreamArenaPkPower || 0;
    const rows: NativeRow[] = rDream.rankList.map((op) => ({
      id: `arena-${op.rank}-${op.uin}`,
      name: `#${op.rank} · ${op.name || `玩家${op.uin}`}`,
      col1: op.uin > 0 ? `QQ ${op.uin}` : `位次 #${op.idx}`,
      col2: `战力 ${op.power.toLocaleString()}`,
      status: maxPwr > 0 && op.power > maxPwr ? '战力超限跳过' : '可挑战',
      action: { label: '发起挑战', actionId: 'dream_pk' },
    }));
    if (rows.length === 0) {
      rows.push({
        id: 'arena-self',
        name: '梦幻竞技场状态',
        col1: rDream.rank > 0 ? `当前第 ${rDream.rank} 名` : '已同步',
        col2: `剩余挑战 ${rDream.challenge} 次 · 战力上限 ${maxPwr || '不限'}`,
        status: rDream.ok ? '已连接' : (rDream.message || '查询失败'),
        action: { label: '挑战竞技场', actionId: 'dream_pk' },
      });
    }
    return {
      ok: rDream.ok,
      module,
      updatedAt: now,
      metrics: [
        { label: '当前排名', value: rDream.rank > 0 ? `#${rDream.rank}` : '—', tone: 'accent' },
        { label: '月度排名', value: rDream.monthRank > 0 ? `#${rDream.monthRank}` : '—', tone: 'green' },
        { label: '剩余挑战次数', value: `${rDream.challenge} 次`, tone: 'orange' },
        { label: '可挑战对手', value: `${rDream.rankList.length} 名` },
      ],
      rows,
      columns: ['榜单排名 / 玩家', 'QQ / 编号', '竞技场战力', '状态'],
    };
  }

  if (module === 'mp_pasture') {
    const rBattle = await queryPastureBattleSummary(ctx);
    if (rBattle.authExpired) {
      return { ok: false, module, updatedAt: now, message: '授权已过期', metrics: [], rows: [], columns: ['牧野争霸模块', '实时数值', '策略配置', '状态'] };
    }
    const teamModeLabel =
      ctx.farm.mpPastureBattleTeamMode === 'auto'
        ? '按守卫战力自动编队'
        : ctx.farm.mpPastureBattleTeamMode === 'manual'
          ? '手动 3 队编队'
          : ctx.farm.mpPastureBattleAutoTeam
            ? '自动编队'
            : '不自动编队';
    const countCsv = (s: string) => (s ? s.split(/[,，\s]+/).filter(Boolean).length : 0);
    const rows: NativeRow[] = [
      {
        id: 'pb-signup',
        name: '赛程与自动报名（12点后）',
        col1: `第 ${rBattle.day} 天 · 阶段 ${rBattle.step}`,
        col2: `阵营：${rBattle.zhenying || '待分配'} · 自动报名：${ctx.farm.mpPastureBattleTeamJoin ? '开启' : '关闭'}`,
        status: rBattle.signup ? '已报名' : '未报名',
        action: { label: '同步报名', actionId: 'pasture_battle' },
      },
      {
        id: 'pb-teams',
        name: '3 队×13 人出战阵容与言灵',
        col1: teamModeLabel,
        col2: `队伍1/2/3 言灵：${getYanlingDisplayName(ctx.farm.mpPastureBattleYanling1)} / ${getYanlingDisplayName(ctx.farm.mpPastureBattleYanling2)} / ${getYanlingDisplayName(ctx.farm.mpPastureBattleYanling3)}`,
        status: ctx.farm.mpPastureBattleEnable ? '自动编队中' : '就绪',
        action: { label: '一键全下阵', actionId: 'pasture_battle_clear' },
      },
      {
        id: 'pb-rewards',
        name: '积分 / 成就 / 助威领奖（8点后）',
        col1: `个人 ${rBattle.userscore} · 家族 ${rBattle.familyScore}`,
        col2: `助威礼 ${ctx.farm.mpPastureBattleShareGift ? '开' : '关'} · 成就礼 ${ctx.farm.mpPastureBattleAchieveGift ? '开' : '关'}`,
        status: ctx.farm.mpPastureBattleJifenGift ? '自动领奖中' : '待开启',
        action: { label: '领取奖励', actionId: 'pasture_battle' },
      },
      {
        id: 'pb-shop',
        name: '玉虚宝玉商店兑换',
        col1: `玉虚宝玉 ${rBattle.vt14001.toLocaleString()}`,
        col2: `已选兑换：逐鹿 ${countCsv(ctx.farm.mpPastureBattleZxtcExc)} / 仙官 ${countCsv(ctx.farm.mpPastureBattleXgmgExc)} / 全民 ${countCsv(ctx.farm.mpPastureBattleQmbzExc)}`,
        status: ctx.farm.mpPastureBattleShop ? '自动兑换中' : '已同步',
        action: { label: '执行兑换', actionId: 'pasture_battle' },
      },
    ];
    return {
      ok: rBattle.ok,
      module,
      updatedAt: now,
      metrics: [
        { label: '赛程进度', value: `第 ${rBattle.day} 天 · 阶段 ${rBattle.step}` },
        { label: '报名 / 阵营', value: `${rBattle.signup ? '已报名' : '未报名'}${rBattle.zhenying ? ` · ${rBattle.zhenying}` : ''}`, tone: 'green' },
        { label: '玉虚宝玉', value: rBattle.vt14001.toLocaleString(), tone: 'orange' },
        { label: '积分 / 排名', value: `分 ${rBattle.userscore}${rBattle.myRank > 0 ? ` · #${rBattle.myRank}` : ''}`, tone: 'accent' },
      ],
      rows,
      columns: ['牧野争霸模块', '实时数值', '策略配置', '状态'],
    };
  }

  if (module === 'mp_battles') {
    const snap = await fetchMagicBattlesLiveSnapshot(ctx);
    return {
      ok: snap.ok,
      module,
      updatedAt: now,
      message: snap.message,
      metrics: snap.metrics,
      rows: snap.rows,
      columns: ['战事 / 秘境 / 资源模块', '实时数据 / 进度', '策略与言灵配置', '状态'],
    };
  }

  if (module === 'magic_ext') {
    const [rGemBag, rEquip, rYl, rDream, rBattle, rXy] = await Promise.all([
      withMagicEquipment(ctx.cgi, () => fetchGemBag(ctx)),
      callCgi(ctx, 'nc', 'magicquery?act=2010039', { uIdx }, '查询守卫装备', 'farm', true),
      queryYanlingState(ctx),
      queryDreamArenaSummary(ctx),
      queryPastureBattleSummary(ctx),
      queryMagicPlantOverview(ctx),
    ]);
    const rGem = rGemBag.query;
    if (rEquip.authExpired || rYl.authExpired || rGemBag.authExpired || rDream.authExpired || rBattle.authExpired || rXy.authExpired) {
      return { ok: false, module, updatedAt: now, message: '授权已过期', metrics: [], rows: [], columns: ['子系统', '进度/数量', '详情', '状态'] };
    }
    const dg = rec(rGem.data);
    const de = rec(rEquip.data);

    const heros = asArray(dg.heros ?? dg.hero ?? dg.heroList);
    const equips = asArray(de.equips ?? de.equipList ?? de.equip);
    const yanlings = rYl.yanlings;
    const dreamRank = rDream.rank;
    const dreamTimes = rDream.challenge;
    const battleRank = rBattle.myRank;

    const rows: NativeRow[] = [
      {
        id: 'ext-gem',
        name: '宝石合成与逐孔镶嵌',
        col1: `背包宝石共 ${rGemBag.totalGems} 颗`,
        col2: `目标 ${ctx.farm.mpGemTargetLevel} 级 · 镶嵌下限 ${ctx.farm.mpGemEmbedLv} 级`,
        status: rGemBag.ok ? '已同步' : pickMsg(rGem),
        action: { label: '按配置合成', actionId: 'gem_synth' },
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
        col1: dreamRank > 0 ? `第 ${dreamRank} 名${rDream.monthRank > 0 ? ` (月#${rDream.monthRank})` : ''}` : '已同步',
        col2: `剩余挑战 ${dreamTimes} 次 · 对手 ${rDream.rankList.length} 名`,
        status: rDream.ok ? '可挑战' : (rDream.message || '查询失败'),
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
      exploration: snap.exploration,
      explorationErrorRow: snap.explorationErrorRow,
      module,
      updatedAt: now,
      message: snap.message,
      metrics: snap.metrics,
      rows: snap.rows,
      columns: ['潜艇名称', '等级 / 深度', '技能与属性', '状态'],
    };
  }

  if (module === 'lingbao') {
    const snap = await fetchLingbaoSnapshot(ctx);
    return {
      ok: snap.ok,
      module,
      updatedAt: now,
      message: snap.message,
      metrics: snap.metrics,
      rows: snap.rows,
      columns: ['灵宝名称', '等级 / 星级 / 战力', '属性 / 锁定', '装配状态'],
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

  if (module === 'farm_ext') {
    const snap = await fetchFarmExtSnapshot(ctx);
    return {
      ok: snap.ok,
      module,
      updatedAt: now,
      message: snap.message,
      metrics: snap.metrics,
      rows: snap.rows,
      columns: ['功能 / 包裹项目', '实时库存 / 状态', '策略说明', '状态'],
    };
  }

  if (module === 'jieqi') {
    const snap = await fetchJieqiSnapshot(ctx);
    return {
      ok: snap.ok,
      module,
      updatedAt: now,
      message: snap.message,
      metrics: snap.metrics,
      rows: snap.rows,
      columns: ['节气项目', '实时数值', '规则 / 详情', '状态'],
    };
  }

  if (module === 'ranch_family') {
    const snap = await fetchRanchFamilySnapshot(ctx);
    return {
      ok: snap.ok,
      module,
      updatedAt: now,
      message: snap.message,
      metrics: snap.metrics,
      rows: snap.rows,
      columns: ['家族任务 / 商品', '进度 / 价格', '说明', '状态'],
    };
  }

  if (module === 'ranch_ext') {
    const snap = await fetchRanchEnhancedSnapshot(ctx);
    return {
      ok: snap.ok,
      module,
      updatedAt: now,
      message: snap.message,
      metrics: snap.metrics,
      rows: snap.rows,
      columns: ['牧场增强模块', '实时数据', '协议能力', '状态'],
    };
  }

  if (module === 'dreamland') {
    const snap = await fetchDreamlandSnapshot(ctx);
    return {
      ok: snap.ok,
      module,
      updatedAt: now,
      message: snap.message,
      metrics: snap.metrics,
      rows: snap.rows,
      columns: ['老农梦境模块', '等级 / 进度', '对应协议与功能', '状态'],
    };
  }

  if (module === 'sprite_ext') {
    const snap = await fetchSpriteSuiteSnapshot(ctx);
    return {
      ok: snap.ok,
      module,
      updatedAt: now,
      message: snap.message,
      metrics: snap.metrics,
      rows: snap.rows,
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

  if (module === 'mine' || module === 'mine_dream' || module === 'mine_furnace' || module === 'mine_coop_shop') {
    if (action === 'dispatch' || action === 'egg' || action === 'upgrade' || action === 'run') {
      const cr = await runClassicMineRound(ctx);
      actions += Math.max(1, cr.actions);
      if (cr.authExpired) authExpired = true;
      notes.push(`经典矿山:${cr.summary}`);
    }
    if (action === 'dispatch' || action === 'menghuan' || (action === 'run' && ctx.farm.mineMenghuanEnable)) {
      const dr = await runDreamMineRound(ctx);
      actions += Math.max(1, dr.actions);
      if (dr.authExpired) authExpired = true;
      notes.push(`梦幻矿山:${dr.summary}`);
    }
    if (action === 'cooperation' || (action === 'run' && ctx.farm.mineAutoCooperation)) {
      const co = await runMineCooperationRound(ctx);
      actions += Math.max(1, co.actions);
      if (co.authExpired) authExpired = true;
      notes.push(`合作社:${co.summary}`);
    }
    if (action === 'furnace' || action === 'tasks' || (action === 'run' && (ctx.farm.mineAutoFurnace || ctx.farm.mineAutoTasks))) {
      const ft = await runMineFurnaceAndTasksRound(ctx);
      actions += Math.max(1, ft.actions);
      if (ft.authExpired) authExpired = true;
      notes.push(`熔炉任务:${ft.summary}`);
    }
    if (action === 'shop_arena' || action === 'run') {
      const sa = await runMineShopAndArenaRound(ctx);
      actions += Math.max(1, sa.actions);
      if (sa.authExpired) authExpired = true;
      notes.push(`商店竞技:${sa.summary}`);
    }
    if (action === 'equip_suit' || (action === 'run' && ctx.farm.mineAutoEquipSuit)) {
      const sr = await syncAndBuildMinerEquipSets(ctx);
      actions++;
      if (sr.authExpired) authExpired = true;
      notes.push(`装备组套:${sr.summary}`);
    }
  } else if (
    module === 'magic_ext' ||
    module === 'mp_plant' ||
    module === 'mp_equip' ||
    module === 'mp_gem_yanling' ||
    module === 'mp_arena' ||
    module === 'mp_pasture' ||
    module === 'mp_battles'
  ) {
    if (module === 'mp_battles' && action === 'zxz_record_equipment') {
      const result = await withMagicEquipment(ctx.cgi, async () => {
        const pending = ctx.magicZxzOutfit?.load();
        if (pending?.owner === `${ctx.qq}/${ctx.uId}` && pending.touched.length) {
          return { ok: false, authExpired: false, summary: '请先恢复诛仙阵原装，再记录当前装备' };
        }
        return recordZxzEquipment(ctx);
      });
      return { module, action, ok: result.ok, actions: 0, authExpired: result.authExpired,
        message: result.authExpired ? '账号授权已过期，请重新扫码授权' : result.summary };
    }
    if (module === 'mp_battles' && action === 'zxz_restore_equipment') {
      const result = await runMagicZxz(ctx, true, true);
      return { module, action, ok: !result.authExpired && !result.unresolved, actions: result.actions,
        authExpired: result.authExpired, message: result.authExpired ? '账号授权已过期，请重新扫码授权' : result.summary };
    }
    if (module === 'mp_battles' && (action === 'zxz_dress_team' || action === 'zxz_undress_team')) {
      const team = num(payload.team);
      if (![1, 2, 3].includes(team) || !ctx.farm.mpZxzEnable || !ctx.farm.mpZxzOutfitEnable) {
        return { module, action, ok: false, actions: 0, message: '请启用诛仙阵巡检和临时换装，并选择有效队伍' };
      }
      const result = await runMagicZxz(ctx, true, false, { team, operation: action === 'zxz_dress_team' ? 'dress' : 'undress' });
      return { module, action, ok: !result.authExpired && !result.unresolved, actions: result.actions,
        authExpired: result.authExpired, message: result.authExpired ? '账号授权已过期，请重新扫码授权' : result.summary };
    }
    if (module === 'mp_battles' && action === 'zxz_run') {
      if (!ctx.farm.mpZxzEnable) {
        return { module, action, ok: false, actions: 0, message: '请先启用诛仙阵巡检' };
      }
      const result = await (ctx.runMagicZxz ? ctx.runMagicZxz() : runMagicZxz(ctx, true));
      return { module, action, ok: Boolean(result && !result.authExpired && !result.unresolved),
        actions: result?.actions ?? 0, authExpired: result?.authExpired,
        message: result?.authExpired ? '账号授权已过期，请重新扫码授权' : (result?.summary ?? '诛仙阵本轮未执行') };
    }
    if (module === 'mp_gem_yanling' && (action === 'gem_start_type' || action === 'gem_stop_type')) {
      const result = controlGemType(ctx, payload.type, payload.targetLv, action === 'gem_stop_type',
        run => withMagicEquipment(ctx.cgi, run));
      return { module, action, actions: 0, ...result };
    }
    if (module === 'mp_gem_yanling' && (action === 'gem_single' || action === 'gem_batch')) {
      const id = Number(payload.id);
      const error = gemSelectionError(ctx, id);
      if (error) return { module, action, ok: false, actions: 0, message: error };
      const result = await withMagicEquipment(ctx.cgi, () => synthSelectedGem(ctx, id, action === 'gem_batch'));
      return { module, action, ...result, actions: result.ok ? 1 : 0 };
    }
    if (action === 'gem_synth' || (action === 'run' && ctx.farm.mpAutoGemSynth)) {
      const gr = await withMagicEquipment(ctx.cgi, () => runGemSynthRound(ctx, action === 'gem_synth'));
      actions += gr.totalSynth + gr.embedded;
      if (gr.authExpired) authExpired = true;
      notes.push(`宝石合成:${gr.summary}`);
    }
    if (module === 'mp_gem_yanling' && action === 'gem_sync') {
      const result = await withMagicEquipment(ctx.cgi, () => fetchGemBag(ctx));
      return { module, action, ok: result.ok, authExpired: result.authExpired, actions: 0,
        message: result.authExpired ? '授权已过期' : result.ok ? '背包数据已同步' : '背包数据同步失败' };
    }
    if (action === 'gem_embed_all' || action === 'gem_ungem_all') {
      const raw = String(payload.heroIndex ?? '').trim();
      const parsed = Number.parseInt(raw, 10);
      const hero = parsed > 0 ? parsed : null;
      const result = await withMagicEquipment(ctx.cgi, () => action === 'gem_embed_all'
        ? embedHeroGems(ctx, hero, true) : ungemHeroEquips(ctx, hero, false, true));
      return { module, action, ok: result.ok, authExpired: result.authExpired, actions: result.done, message: result.summary };
    }
    if (guardPanelActions.has(action)) {
      const guardCtx = { ...ctx, playerVersion: ctx.readGuardPlayerVersion?.() ?? '' };
      return { module, action, ...await runGuardPanelAction(guardCtx, action, payload) };
    }
    if (action === 'run' && ctx.farm.mpAutoGuardEquip) {
      const result = await executeNativeModuleAction('mp_equip', 'guard_equip', ctx);
      if (result.authExpired) authExpired = true;
      notes.push(result.message);
    }
    if (action === 'yanling_up' || (action === 'run' && ctx.farm.mpAutoYanling)) {
      const yr = await runYanlingTrain(ctx);
      actions += Math.max(1, yr.totalUp);
      if (yr.authExpired) authExpired = true;
      notes.push(`言灵:${yr.summary}`);
    }
    if (action === 'dream_pk' || (action === 'run' && ctx.farm.mpDreamArenaEnable)) {
      const dr = await runDreamArenaRound(ctx, { manual: action === 'dream_pk' });
      if (!dr.ok && action === 'dream_pk') return {ok:false,module,action,actions:dr.actions,authExpired:dr.authExpired,message:dr.summary};
      actions += dr.actions;
      if (dr.authExpired) authExpired = true;
      notes.push(`梦幻竞技场:${dr.summary}`);
    }
    if (action === 'dream_team_up' || action === 'dream_team_down') {
      const tr = await setDreamArenaTeam(ctx, action === 'dream_team_up', num(payload.teamIndex) || 4);
      if (!tr.ok) return {ok:false,module,action,actions:tr.actions,authExpired:tr.authExpired,message:tr.summary};
      actions += tr.actions;
      if (tr.authExpired) authExpired = true;
      notes.push(`竞技场队伍:${tr.summary}`);
    }
    if (action === 'pasture_battle' || (action === 'run' && ctx.farm.mpPastureBattleEnable)) {
      const pb = await runPastureBattleRound(ctx, { manual: action === 'pasture_battle' });
      actions += Math.max(1, pb.actions);
      if (pb.authExpired) authExpired = true;
      notes.push(`牧野争霸:${pb.summary}`);
    }
    if (
      action === 'towers_arena' ||
      (action === 'run' && (ctx.farm.mpAutoTower || ctx.farm.mpAutoArena || ctx.farm.mpAutoTrialTower))
    ) {
      const ta = await runMagicPoolTowersAndArena(ctx);
      actions += Math.max(1, ta.actions);
      if (ta.authExpired) authExpired = true;
      notes.push(`塔/竞技:${ta.summary}`);
    }
    if (action === 'magic_daily' || (action === 'run' && ctx.farm.mpAutoDailyModules)) {
      const dm = await runMagicPoolDailyModules(ctx, action === 'magic_daily' || !ctx.farm.mpAutoWeekGifts);
      actions += dm.actions;
      if (dm.authExpired || dm.unresolved) {
        return { ok: false, module, action, actions, authExpired: Boolean(dm.authExpired),
          message: dm.authExpired ? '账号授权已过期，请重新扫码授权' : dm.summary };
      }
      notes.push(`魔法日常:${dm.summary}`);
    }
    if (action === 'family_battles' || (action === 'run' && ctx.farm.mpAutoFamilyBattles)) {
      const fb = await runMagicPoolFamilyBattles(ctx);
      actions += Math.max(1, fb.actions);
      if (fb.authExpired) authExpired = true;
      notes.push(`家族战事:${fb.summary}`);
    }
    if (action === 'tsmj' || (action === 'run' && ctx.farm.mpTsmjEnable)) {
      const tm = await runExploreSecretRealmRound(ctx);
      actions += Math.max(1, tm.actions);
      if (tm.authExpired) authExpired = true;
      notes.push(`探索秘境:${tm.summary}`);
    }
    if (action === 'week_gifts' || (action === 'run' && (ctx.farm.mpAutoWeekGifts || ctx.farm.mpAutoJzzPotion))) {
      const wg = await runMagicPoolFullExtras(ctx);
      actions += wg.actions;
      if (wg.authExpired) authExpired = true;
      notes.push(`完整版增量:${wg.summary}`);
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
      const run = () => runSubmarineSkillOp(ctx, op, payload);
      const sr = await (ctx.withDeepSea ? ctx.withDeepSea(run) : run());
      actions += sr.actions;
      if (sr.authExpired) authExpired = true;
      return { ok: sr.ok, module, action, actions, authExpired, message: sr.summary };
    } else if (action === 'run') {
      const run = () => runSubmarineAutoRound(ctx);
      const sr = await (ctx.withDeepSea ? ctx.withDeepSea(run) : run());
      actions += Math.max(1, sr.actions);
      if (sr.authExpired) authExpired = true;
      return { ok: sr.ok, module, action, actions, authExpired, message: sr.summary };
    } else {
      return { ok: false, module, action, actions: 0, message: '未知潜艇操作' };
    }
  } else if (module === 'lingbao') {
    await withMagicEquipment(ctx.cgi, async () => {
      if (action === 'lottery' || action === 'run') {
        const lottery = await runLingbaoLottery(ctx);
        actions += lottery.actions;
        notes.push(`灵宝抽奖：${lottery.summary}`);
        if (lottery.authExpired) { authExpired = true; return; }
      }
      if (action === 'equip' || action === 'organize' || action === 'run') {
        const equip = await runLingbaoAutoEquip(ctx, action !== 'run');
        actions += equip.actions;
        authExpired = Boolean(equip.authExpired);
        notes.push(`灵宝穿戴：${equip.summary}`);
      }
    });
  } else if (module === 'family') {
    if (action === 'sign_task' || action === 'run') {
      await step('nc', 'cgi_farm_family?act=index', { uIdx }, '同步家族主页');
      await step('nc', 'cgi_farm_family?act=sign', { uIdx }, '家族签到');
      await step('nc', 'cgi_farm_family?act=task&task_type=query', { uIdx }, '查询家族任务');
    }
    if (authExpired) return { module, action, ok: false, actions, authExpired, message: '账号授权已过期' };
    if (action === 'tech_up' || (action === 'run' && ctx.farm.familyTechAutoUpgrade)) {
      const singleId = payload.id === undefined ? undefined : Number(payload.id);
      const tr = await runFamilyTechUpgrade(ctx, { singleTechId: singleId });
      actions += tr.upgraded;
      if (!tr.ok) return { module, action, ok: false, actions, authExpired: Boolean(tr.authExpired), message: tr.summary };
      notes.push(`家族科技:${tr.summary}`);
    }
    if (action === 'beast_donate' || (action === 'run' && ctx.farm.familyBeastAutoDonate)) {
      const br = await runFamilyBeastDonate(ctx, action === 'beast_donate');
      actions += Math.max(1, br.totalCount);
      if (br.authExpired) authExpired = true;
      notes.push(`神兽供奉:${br.summary}`);
    }
  } else if (module === 'activities') {
    const domain =
      action === 'claim_mc' || action === 'claim_mc_vip'
        ? 'ranch'
        : action === 'claim_nc' || action === 'claim_vip' || action === 'claim_weekly' || action === 'claim_mine_act'
          ? 'farm'
          : 'all';
    const activityId = typeof payload.activityId === 'string' && payload.activityId ? payload.activityId : undefined;
    const ar = await runActivitiesByDomain(ctx, domain, { activityId, manual: action !== 'run' });
    actions += Math.max(1, ar.actions);
    if (ar.authExpired) authExpired = true;
    notes.push(`互动活动:${ar.summary}`);
  } else if (module === 'jieqi') {
    if (action === 'daily_seed' || action === 'score_reward' || action === 'run') {
      const claim = await ctx.runJieqiClaims(action !== 'score_reward', action === 'score_reward' || (action === 'run' && ctx.farm.jieqiScoreReward),
        action === 'run' ? 'run' : undefined);
      actions += claim.actions;
      if (claim.stopped?.authExpired) { authExpired = true; ctx.onAuthExpired(claim.stopped.message); }
      notes.push(claim.stopped?.message || claim.summary);
      if (claim.stopped) return { ok: false, module, action, actions, message: claim.stopped.message, authExpired };
    }
    if (action === 'orders' || action === 'run') {
      const jr = await runJieqiControl(ctx);
      actions += Math.max(1, jr.actions);
      if (jr.authExpired) authExpired = true;
      notes.push(jr.summary);
      if (!jr.ok) return { ok: false, module, action, actions, message: jr.summary, authExpired };
    }
    if (action === 'sun_exchange' || action === 'skill_up') {
      const result = await ctx.runJieqiUpgrades(action === 'sun_exchange' ? 'shop' : 'skills');
      actions += result.actions;
      if (result.stopped?.authExpired) { authExpired = true; ctx.onAuthExpired(result.stopped.message); }
      if (result.stopped) return { ok: false, module, action, actions, message: result.summary, authExpired };
      notes.push(result.summary);
    }
  } else if (module === 'storage_lock') {
    const lr = await runStorageFruitLock(ctx, {
      manual: action === 'run' || action === 'lock_jieqi',
      forceLockJieqi: action === 'lock_jieqi',
    });
    actions += lr.actions;
    if (!lr.ok) return { ok: false, module, action, actions, message: lr.summary, authExpired: lr.authExpired };
    notes.push(`仓库锁解:${lr.summary}`);
  } else if (module === 'farm_ext') {
    if (action === 'land_plant' || (action === 'run' && (ctx.farm.plantingRules.trim() || ctx.farm.priorityMissingFruit || ctx.farm.farmLandPurchaseJieqi))) {
      const fr = await runFarmLandPlantRound(ctx);
      actions += fr.actions;
      if (!fr.ok) {
        if (fr.authExpired) ctx.onAuthExpired(fr.summary);
        return { ok: false, module, action, actions, authExpired: fr.authExpired, message: fr.summary };
      }
      if (fr.authExpired) authExpired = true;
      notes.push(`土地种植:${fr.summary}`);
    }
    if (action === 'time_farm' || (action === 'run' && (ctx.farm.autoPlantTimeSeed || ctx.farm.timeAutoSellRice
      || ctx.farm.timeAutoClaimTask || timeLandGrowthEnabled(ctx.farm)))) {
      const tr = await runTimeFarmRound(ctx);
      actions += Math.max(1, tr.actions);
      if (tr.authExpired) authExpired = true;
      notes.push(`时光农地:${tr.summary}`);
    }
    if (action === 'time_yard' || (action === 'run' && (ctx.farm.yardAutoVisitorTasks
      || timeYardTreasuresEnabled(farmTimeYardTreasures(ctx.farm))))) {
      const yr = await ctx.runTimeYard();
      actions += yr.actions;
      if (yr.authExpired) authExpired = true;
      notes.push(`时光庭院:${yr.summary}`);
    }
    if (action === 'jieqi') {
      const jr = await runJieqiControl(ctx);
      actions += Math.max(1, jr.actions);
      if (jr.authExpired) authExpired = true;
      notes.push(`节气控分:${jr.summary}`);
    }
    if (
      action === 'farm_helper' ||
      (action === 'run' &&
        (ctx.farm.farmJudgeScore ||
          Boolean(ctx.farm.moneyCouponChange) ||
          ctx.farm.vipBuyFertilizer ||
          ctx.farm.couponBuyFertilizerMin > 0 ||
          ctx.farm.farmUpgradeLands.length > 0))
    ) {
      const fh = await runFarmHelperDaily(ctx, action === 'farm_helper');
      actions += fh.actions;
      if (!fh.ok) return { ok:false, module, action, actions, authExpired:fh.authExpired, message:fh.summary };
      if (fh.authExpired) authExpired = true;
      notes.push(`农场助手:${fh.summary}`);
    }
    if (!authExpired && (action === 'farm_helper' || action === 'run')) {
      const experience = await ctx.runFarmHelperExperience?.();
      if (experience) {
        actions += experience.actions;
        notes.push(experience.summary);
        if (!experience.ok) return { ok: false, module, action, actions, message: experience.summary,
          authExpired: experience.authExpired };
      }
    }
    if (!authExpired && (action === 'farm_helper' || action === 'run')) {
      const vip = await ctx.runFarmHelperVip();
      actions += vip.actions;
      if (vip.authExpired) authExpired = true;
      if (vip.actions || !vip.ok) notes.push(vip.summary);
      if (!vip.ok && (authExpired || action === 'farm_helper')) {
        return { ok: false, module, action, actions, message: vip.summary, authExpired };
      }
    }
    if (!authExpired && (action === 'vip_garden' || (action === 'run' && ctx.farm.vipGardenEnable))) {
      const vg = await ctx.runFarmHelperGarden();
      actions += vg.actions;
      if (!vg.ok) return { ok: false, module, action, actions, authExpired: vg.authExpired, message: vg.summary };
      if (vg.authExpired) authExpired = true;
      notes.push(`VIP花园:${vg.summary}`);
    }
    if (!authExpired && (action === 'friend_farm' || (action === 'run' && ctx.farm.friendFarmScanEnable))) {
      const ff = await ctx.runNativeHelperFriends();
      actions += ff.actions;
      if (!ff.ok) return { ok:false, module, action, actions, authExpired:ff.authExpired, message:ff.summary };
      if (ff.authExpired) authExpired = true;
      notes.push(`好友农场:${ff.summary}`);
    }
    if (!authExpired && (action === 'xiaoxian' || (action === 'run' && ctx.farm.xiaoxianEnable))) {
      const xx = await ctx.runFarmHelperImmortals();
      actions += xx.actions;
      if (!xx.ok) return { ok: false, module, action, actions, authExpired: xx.authExpired, message: xx.summary };
      if (xx.authExpired) authExpired = true;
      notes.push(`小仙:${xx.summary}`);
    }
    if (action === 'transport' || (action === 'run' && ctx.farm.funcTransportEnable)) {
      const r = await runTransportOrderRound(ctx);
      actions += Math.max(1, r.actions);
      if (r.authExpired) authExpired = true;
      notes.push(`运输机:${r.summary}`);
    }
    if (action === 'seed_essence' || (action === 'run' && ctx.farm.funcSeedEssenceEnable)) {
      const r = await runSeedEssenceRound(ctx);
      actions += Math.max(1, r.actions);
      if (r.authExpired) authExpired = true;
      notes.push(`种子精华:${r.summary}`);
    }
    if (action === 'hive' || (action === 'run' && ctx.farm.funcBeeEnable)) {
      const r = await runHiveRound(ctx);
      actions += Math.max(1, r.actions);
      if (r.authExpired) authExpired = true;
      notes.push(`蜂巢:${r.summary}`);
    }
    if (action === 'xiaotan' || (action === 'run' && ctx.farm.funcXiaotanEnable)) {
      const r = await runXiaotanRound(ctx);
      actions += Math.max(1, r.actions);
      if (r.authExpired) authExpired = true;
      notes.push(`路边小摊:${r.summary}`);
    }
    if (action === 'workshop_ext' || (action === 'run' && ctx.farm.funcWorkshopEnable)) {
      const r = await runWorkshopExtRound(ctx);
      actions += Math.max(1, r.actions);
      if (r.authExpired) authExpired = true;
      notes.push(`加工坊:${r.summary}`);
    }
    if (action === 'wish_tree' || (action === 'run' && ctx.farm.funcWishEnable)) {
      const r = await runWishTreeRound(ctx);
      actions += Math.max(1, r.actions);
      if (r.authExpired) authExpired = true;
      notes.push(`许愿树:${r.summary}`);
    }
    if (action === 'order_house' || (action === 'run' && ctx.farm.funcOrderHouseEnable)) {
      const r = await runOrderHouseRound(ctx);
      actions += Math.max(1, r.actions);
      if (r.authExpired) authExpired = true;
      notes.push(`订单小屋:${r.summary}`);
    }
    if (
      action === 'fish_pkg' ||
      (action === 'run' &&
        (ctx.farm.funcFishEnable ||
          ctx.farm.funcOpenLuckyBags ||
          ctx.farm.funcPkgAutoOpen ||
          Boolean(ctx.farm.funcBulingExchangeIds.trim())))
    ) {
      const r = await runFishAndPkgRound(ctx);
      actions += Math.max(1, r.actions);
      if (r.authExpired) authExpired = true;
      notes.push(`鱼塘包裹:${r.summary}`);
    }
  } else if (module === 'ranch_family') {
    if (action === 'open_fudai' || action === 'sponsor_and_daily') {
      const result = await new RanchFamilySchedule().run({}, {
        cgi: ctx.cgi, qq: ctx.qq, now: Date.now, animals: {}, tools: {},
        log: text => ctx.log('ranch', text), delay: seconds => new Promise(resolve => setTimeout(resolve, seconds * 1000)),
      }, action);
      if (result.authExpired) ctx.onAuthExpired(result.summary);
      return { ok: result.ok, module, action, actions: result.actions, authExpired: result.authExpired, message: result.summary };
    }
    if (action === 'sign' || action === 'run') {
      const r1 = await runRanchFamilySign(ctx);
      actions += r1.actions;
      if (r1.authExpired || (!r1.ok && (action === 'sign' || !/已.*签/.test(r1.summary)))) {
        return { ok: false, module, action, actions, authExpired: r1.authExpired, message: r1.summary };
      }
      notes.push(`签到:${r1.summary}`);
    }
    if (action === 'task_claim' || (action === 'run' && ctx.ranch.mcFamilyAutoTask)) {
      const r2 = await runRanchFamilyTasks(ctx, num(payload.id) || undefined);
      actions += r2.actions;
      if (!r2.ok || r2.authExpired) {
        if (r2.authExpired) ctx.onAuthExpired(r2.summary);
        return { ok: false, module, action, actions, authExpired: r2.authExpired, message: r2.summary };
      }
      notes.push(`任务:${r2.summary}`);
    }
    if (action === 'shop_buy' || (action === 'run' && ctx.ranch.mcFamilyShopItems.trim())) {
      const r3 = await runRanchFamilyShop(ctx, num(payload.id) || undefined);
      actions += r3.actions;
      if (!r3.ok || r3.authExpired) {
        if (r3.authExpired) ctx.onAuthExpired(r3.summary);
        return { ok: false, module, action, actions, authExpired: r3.authExpired, message: r3.summary };
      }
      notes.push(`商店:${r3.summary}`);
    }
    if (action === 'run') {
      const r4 = await runRanchFamilyCompanionSuite(ctx);
      actions += r4.actions;
      if (!r4.ok || r4.authExpired) {
        if (r4.authExpired) ctx.onAuthExpired(r4.summary);
        return { ok: false, module, action, actions, authExpired: r4.authExpired, message: r4.summary };
      }
      notes.push(`联动:${r4.summary}`);
    }
  } else if (module === 'ranch_ext') {
    if (action === 'aqua' || action === 'run') {
      const r1 = await runRanchAquaEnhanced(ctx);
      actions += Math.max(1, r1.actions);
      if (r1.authExpired) authExpired = true;
      notes.push(`养殖增强:${r1.summary}`);
    }
    if (action === 'friends' || action === 'run') {
      const r2 = await runRanchFriendInteractions(ctx);
      actions += Math.max(1, r2.actions);
      if (r2.authExpired) authExpired = true;
      notes.push(`好友互动:${r2.summary}`);
    }
  } else if (module === 'dreamland') {
    if (action === 'gift' || (action === 'run' && ctx.ranch.dreamlandAutoGift)) {
      const r1 = await runDreamlandDailyGifts(ctx);
      actions += Math.max(1, r1.actions);
      if (r1.authExpired) authExpired = true;
      notes.push(`梦境日常:${r1.summary}`);
    }
    if (action === 'upgrade' || (action === 'run' && ctx.ranch.dreamlandAutoUpgrade)) {
      const r2 = await runDreamlandUpgrade(ctx);
      actions += Math.max(1, r2.actions);
      if (r2.authExpired) authExpired = true;
      notes.push(`建筑升级:${r2.summary}`);
    }
    if (action === 'study' || (action === 'run' && ctx.ranch.dreamlandAutoStudy)) {
      const r3 = await runDreamlandStudy(ctx);
      actions += Math.max(1, r3.actions);
      if (r3.authExpired) authExpired = true;
      notes.push(`学府兵法:${r3.summary}`);
    }
    if (action === 'forge' || (action === 'run' && ctx.ranch.dreamlandAutoForge)) {
      const r4 = await runDreamlandForgeAndCamp(ctx);
      actions += Math.max(1, r4.actions);
      if (r4.authExpired) authExpired = true;
      notes.push(`军营锻造:${r4.summary}`);
    }
    if (action === 'arena' || (action === 'run' && ctx.ranch.dreamlandAutoArena)) {
      const r5 = await runDreamlandArena(ctx);
      actions += Math.max(1, r5.actions);
      if (r5.authExpired) authExpired = true;
      notes.push(`演武竞技:${r5.summary}`);
    }
    if (action === 'activities' || (action === 'run' && ctx.ranch.dreamlandAutoActivities)) {
      const r6 = await runDreamlandActivities(ctx);
      actions += Math.max(1, r6.actions);
      if (r6.authExpired) authExpired = true;
      notes.push(`梦境活动:${r6.summary}`);
    }
  } else if (module === 'sprite_ext') {
    if (action === 'gold_tree' || (action === 'run' && ctx.ranch.spriteGoldTree)) {
      const r1 = await runSpriteGardenGoldTree(ctx);
      actions += r1.actions;
      if (r1.authExpired) authExpired = true;
      notes.push(`花园:${r1.summary}`);
    }
    if (action === 'lord_gift' || (action === 'run' && (ctx.ranch.spriteLordDailyGift || ctx.ranch.spriteAutoDailyMatch))) {
      const r2 = await runSpriteLordAndMatch(ctx);
      actions += r2.actions;
      if (r2.authExpired) authExpired = true;
      notes.push(`领主/比赛:${r2.summary}`);
    }
    if (action === 'perform_home' || (action === 'run' && (ctx.ranch.spritePerformHome || ctx.ranch.spritePerformAway))) {
      const r3 = await runSpritePerformManage(ctx);
      actions += r3.actions;
      if (r3.authExpired) authExpired = true;
      notes.push(`表演场:${r3.summary}`);
    }
    if (action === 'perform_pk' || (action === 'run' && ctx.ranch.spritePerformAutoPk)) {
      const r4 = await runSpritePerformPk(ctx);
      actions += r4.actions;
      if (r4.authExpired) authExpired = true;
      notes.push(`表演PK:${r4.summary}`);
    }
    if (action === 'secret_box' || (action === 'run' && ctx.ranch.spriteSecretBox)) {
      const r5 = await runSpriteSecretBox(ctx);
      actions += r5.actions;
      if (r5.authExpired) authExpired = true;
      notes.push(`神秘礼盒:${r5.summary}`);
    }
    if (action === 'family_battle' || (action === 'run' && ctx.ranch.spriteFamilyBattle)) {
      const r6 = await runSpriteFamilyBattle(ctx);
      actions += r6.actions;
      if (r6.authExpired) authExpired = true;
      notes.push(`精灵家族战:${r6.summary}`);
    }
    if (action === 'nurture_shop' || (action === 'run' && (ctx.ranch.spriteNurtureEnable || ctx.ranch.spriteShopEnable))) {
      const r7 = await runSpriteNurtureAndShop(ctx);
      actions += r7.actions;
      if (r7.authExpired) authExpired = true;
      notes.push(`养成商店:${r7.summary}`);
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

export function getAccountActivitiesSnapshot(ctx: NativeModuleContext): ActivitiesSnapshotView {
  return getActivitiesSnapshot(ctx);
}

export async function runAccountActivities(
  ctx: NativeModuleContext,
  domain: 'farm' | 'ranch' | 'all' = 'all',
  activityId?: string,
): Promise<ActivitySuiteResult> {
  return runActivitiesByDomain(ctx, domain, { activityId, manual: true });
}

/** 供后台大循环调用：自动运行所有在原生设置中开启的扩展子系统 */
export async function runEnabledNativeSubsystems(ctx: NativeModuleContext, canWork: (domain: CgiWorkDomain) => boolean): Promise<boolean> {
  const jobs: Array<{ enabled: boolean; module: NativeModuleId; action?: string; domain: CgiWorkDomain }> = [
    { enabled: ctx.farm.mineAutoEnable, module: 'mine', domain: 'farm' },
    { enabled: ctx.farm.qtExtensionAuto, module: 'deepsea', domain: 'farm' },
    {
      enabled:
        ctx.farm.mpAutoGemSynth ||
        ctx.farm.mpAutoGuardEquip ||
        ctx.farm.mpAutoYanling ||
        ctx.farm.mpDreamArenaEnable ||
        ctx.farm.mpPastureBattleEnable ||
        ctx.farm.mpAutoTower ||
        ctx.farm.mpAutoArena ||
        ctx.farm.mpAutoTrialTower ||
        ctx.farm.mpAutoDailyModules ||
        ctx.farm.mpAutoFamilyBattles ||
        ctx.farm.mpTsmjEnable ||
        ctx.farm.mpAutoWeekGifts ||
        ctx.farm.mpAutoJzzPotion ||
        ctx.farm.mpPlantEnable,
      module: 'magic_ext',
      domain: 'farm',
    },
    { enabled: ctx.farm.lingbaoAutoEnable, module: 'lingbao', domain: 'farm' },
    { enabled: ctx.farm.familyTechAutoUpgrade || ctx.farm.familyBeastAutoDonate, module: 'family', domain: 'farm' },
    { enabled: true, module: 'activities', action: 'claim_nc', domain: 'farm' },
    // Pasture login and the daily dispatcher own the desktop rewards. The activity panel and enabled plugins have their own entry points.
    {
      enabled: !ctx.storageLockPluginEnabled && (ctx.farm.autoLockJieqiCrop || Boolean(ctx.farm.autoLockCropIds.trim()) || Boolean(ctx.farm.autoLockFishIds.trim())),
      action: 'auto',
      module: 'storage_lock',
      domain: 'farm',
    },
    {
      enabled:
        Boolean(ctx.farm.plantingRules.trim()) ||
        ctx.farm.priorityMissingFruit ||
        ctx.farm.farmLandPurchaseJieqi ||
        ctx.farm.timeAutoSellRice ||
        timeLandGrowthEnabled(ctx.farm) ||
        ctx.farm.yardAutoVisitorTasks ||
        timeYardTreasuresEnabled(farmTimeYardTreasures(ctx.farm)) ||
        ctx.farm.vipGardenEnable ||
        ctx.farm.friendFarmScanEnable ||
        ctx.farm.xiaoxianEnable ||
        ctx.farm.funcTransportEnable ||
        ctx.farm.funcSeedEssenceEnable ||
        ctx.farm.funcBeeEnable ||
        ctx.farm.funcXiaotanEnable ||
        ctx.farm.funcWorkshopEnable ||
        ctx.farm.funcWishEnable ||
        ctx.farm.funcOrderHouseEnable ||
        ctx.farm.funcFishEnable ||
        ctx.farm.funcPkgAutoOpen,
      module: 'farm_ext',
      domain: 'farm',
    },
    { enabled: ctx.ranch.mcFamilyEnable, module: 'ranch_family', domain: 'ranch' },
    {
      enabled:
        !ctx.pasturePluginEnabled && (ctx.ranch.mcAutoBookExchange ||
        ctx.ranch.mcAutoGoldCard ||
        ctx.ranch.mcStealHelpProduce ||
        ctx.ranch.mcHallFriendHelp ||
        Boolean(ctx.ranch.mcJingzuanExchangeTypes.trim())),
      module: 'ranch_ext',
      domain: 'ranch',
    },
    { enabled: ctx.ranch.dreamlandEnable, module: 'dreamland', domain: 'ranch' },
    {
      enabled:
        ctx.ranch.spriteGoldTree ||
        ctx.ranch.spriteLordDailyGift ||
        ctx.ranch.spritePerformHome ||
        ctx.ranch.spritePerformAway ||
        ctx.ranch.spritePerformAutoPk ||
        ctx.ranch.spriteSecretBox ||
        ctx.ranch.spriteFamilyBattle,
      module: 'sprite_ext',
      domain: 'ranch',
    },
  ];

  const MODULE_LABEL: Record<NativeModuleId, string> = {
    mine: '矿山',
    mine_dream: '梦幻矿山',
    mine_furnace: '矿山熔炉',
    mine_coop_shop: '矿山合作社与商店',
    deepsea: '深海潜艇',
    magic_ext: '魔法池',
    mp_plant: '魔法池种植',
    mp_equip: '守卫装备',
    mp_gem_yanling: '宝石言灵',
    mp_arena: '梦幻竞技场',
    mp_pasture: '牧野争霸',
    mp_battles: '塔与家族战事',
    lingbao: '灵宝',
    family: '家族',
    activities: '互动活动',
    storage_lock: '仓库锁定',
    jieqi: '节气系统',
    farm_ext: '农场扩展',
    ranch_family: '牧场家族',
    ranch_ext: '牧场扩展',
    dreamland: '老农梦境',
    sprite_ext: '精灵花园',
  };

  for (const job of jobs) {
    if (!job.enabled || !canWork(job.domain)) continue;
    try {
      const res = await withAutomaticWork(
        (requestDomain) => canWork(job.domain) && canWork(requestDomain),
        () => executeNativeModuleAction(job.module, job.action ?? 'run', ctx),
      );
      if (res.authExpired) return false;
      ctx.log(job.domain, `[自动托管·${MODULE_LABEL[job.module]}] ${res.message}`);
    } catch (error) {
      if (!(error instanceof AutomaticWorkSuspended)) throw error;
    }
  }
  return true;
}
