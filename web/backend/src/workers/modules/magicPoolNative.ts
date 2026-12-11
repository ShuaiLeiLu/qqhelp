/**
 * Unified native facade for Farm 2.0 Magic Pool / Deep Sea / Lingbao / Arena / Family / Storage Lock (WP-B).
 * Strictly adheres to `MagicNativeExports` in `../nativeContracts.ts` and INV-1/4/5/7 invariants.
 */
import type {
  DreamArenaPanelInput,
  DreamArenaPanelResponse,
  FamilyTechPanel,
  LingbaoPanelResponse,
  MagicGroup,
  MagicNativeAction,
  MagicNativeExports,
  MagicWorkContext,
  NativeModuleSnapshot,
  NativeWorkResult,
  RunReason,
  StorageLockInput,
  StorageLockResponse,
} from '../nativeContracts.js';
import type { NativeMetric, NativeModuleContext, NativeRow } from '../nativeSubsystems.js';
import { RANCH_DEFAULTS } from '../../config.js';
import {
  fetchSubmarineSnapshot,
  runSubmarineAutoRound,
  runSubmarineSkillOp,
} from './deepSea.js';
import {
  executeDreamArenaPanel,
  queryDreamArenaRank,
  queryDreamArenaSummary,
  readCachedDreamArenaRank,
  runDreamArenaRound,
  setDreamArenaTeam,
} from './dreamArena.js';
import {
  BEAST_SPRITE,
  queryAllBeastMaterials,
  runFamilyBeastDonate,
} from './familyBeast.js';
import {
  readFamilyTechPanel,
  runFamilyTechUpgrade,
} from './familyTech.js';
import {
  cachedGemBag,
  controlGemType,
  embedHeroGems,
  fetchGemBag,
  gemPanelTypes,
  runGemSynthRound,
  synthSelectedGem,
  ungemHeroEquips,
} from './gemSynth.js';
import {
  guardPanelActions,
  guardPanelSnapshot,
  runGuardPanelAction,
} from './guardEquip.js';
import {
  equipLingbaoOne,
  fetchLingbaoSnapshot,
  readLingbaoPanelState,
  runLingbaoAutoEquip,
  runLingbaoLottery,
  unequipLingbaoOne,
} from './lingbao.js';
import { runMagicDragonGate } from './magicPoolDragonGate.js';
import {
  fetchMagicBattlesLiveSnapshot,
  runExploreSecretRealmRound,
  runMagicPoolFullExtras,
} from './magicPoolFull.js';
import { withMagicEquipment } from './magicPoolGemVault.js';
import {
  runMagicPoolDailyModules,
  runMagicPoolFamilyBattles,
  runMagicPoolTowersAndArena,
} from './magicPoolL.js';
import {
  claimXuanyuanRewards,
  queryMagicPlantOverview,
  runMagicPoolPlantRound,
} from './magicPoolPlant.js';
import { runMagicXingju } from './magicPoolXingju.js';
import { runMagicZxz } from './magicPoolZxz.js';
import { recordZxzEquipment } from './magicPoolZxzEquipment.js';
import {
  queryPastureBattleSummary,
  runPastureBattleRound,
} from './pastureBattle.js';
import {
  executeStorageLockAction,
  readStorageLockSnapshot,
  runStorageFruitLock,
} from './storageLock.js';
import { queryYanlingState, runYanlingTrain } from './yanling.js';

type AdaptedMagicContext = NativeModuleContext & {
  accountId: number;
  claims: MagicWorkContext['claims'];
};

function adaptContext(ctx: MagicWorkContext): AdaptedMagicContext {
  const noopRun = async () => '未接线';
  return {
    accountId: ctx.accountId,
    uId: ctx.uid,
    qq: ctx.qq,
    cgi: ctx.cgi,
    farm: ctx.options,
    ranch: RANCH_DEFAULTS,
    claims: ctx.claims,
    farmNowSeconds: () => ctx.nowSeconds(),
    magicRewardsActive: () => ctx.active(),
    log: (channel: 'farm' | 'ranch' | 'system', text: string) => ctx.log(channel, text),
    noteAction: () => {},
    onAuthExpired: (reason: string) => ctx.onAuthExpired(reason),
    runLegacyLandPlant: noopRun,
    runTransport: noopRun,
    runSeedEssence: noopRun,
    runHive: noopRun,
    runXiaotan: noopRun,
    runWorkshopExt: noopRun,
    runWishTree: noopRun,
    runOrderHouse: noopRun,
    runTimeFarm: noopRun,
    runTimeYard: noopRun,
    runJieqi: noopRun,
    runRanchAqua: noopRun,
    runRanchFriends: noopRun,
    getFarmSnapshot: () => ({}),
    getRanchSnapshot: () => ({}),
    getGameData: () => ctx.gamedata,
  } as unknown as AdaptedMagicContext;
}

function rec(value: unknown): Record<string, unknown> {
  return value && typeof value === 'object' && !Array.isArray(value) ? (value as Record<string, unknown>) : {};
}

function num(value: unknown, fallback = 0): number {
  const n = typeof value === 'number' ? value : Number.parseInt(String(value ?? ''), 10);
  return Number.isFinite(n) ? n : fallback;
}

function workResult(ok: boolean, actions: number, summary: string, authExpired?: boolean, nextWakeAt?: number): NativeWorkResult {
  return {
    ok,
    actions,
    summary,
    ...(authExpired ? { authExpired: true } : {}),
    ...(nextWakeAt !== undefined ? { nextWakeAt } : {}),
  };
}

function snapshot(
  module: MagicGroup,
  ok: boolean,
  metrics: NativeMetric[],
  rows: NativeRow[],
  columns: [string, string, string, string],
  extra: Partial<NativeModuleSnapshot> = {},
): NativeModuleSnapshot {
  return {
    ok,
    module,
    updatedAt: Date.now(),
    metrics,
    rows,
    columns,
    ...extra,
  };
}

export async function runMagicNativeRound(ctx: MagicWorkContext, reason: RunReason): Promise<NativeWorkResult> {
  if (!ctx.active()) return workResult(true, 0, '会话未处于工作状态');
  const adapted = adaptContext(ctx);
  const f = ctx.options;
  const manual = reason === 'manual';
  let actions = 0;
  let authExpired = false;
  const notes: string[] = [];

  const recordStep = (label: string, step: { actions?: number; summary?: string; authExpired?: boolean }) => {
    actions += step.actions ?? 0;
    if (step.authExpired) authExpired = true;
    if (step.summary) notes.push(`${label}:${step.summary}`);
  };

  if (ctx.active() && !authExpired && (f.mpPlantEnable || f.mpPlantAutoGetRewards)) {
    if (f.mpPlantEnable) recordStep('魔法池种植', await runMagicPoolPlantRound(adapted));
    if (!authExpired && ctx.active() && f.mpPlantAutoGetRewards) {
      recordStep('玄元领奖', await claimXuanyuanRewards(adapted));
    }
  }
  if (ctx.active() && !authExpired && f.mpAutoGemSynth) {
    const gr = await runGemSynthRound(adapted, manual, 'native');
    recordStep('宝石合成', { actions: gr.totalSynth + gr.embedded, summary: gr.summary, authExpired: gr.authExpired });
  }
  if (ctx.active() && !authExpired && f.mpAutoYanling) {
    const yl = await runYanlingTrain(adapted);
    recordStep('言灵', { actions: yl.totalUp, summary: yl.summary, authExpired: yl.authExpired });
  }
  if (ctx.active() && !authExpired && (f.lingbaoAutoEnable || f.lingbaoAutoLottery || f.lingbaoAutoEquip)) {
    const lot = await runLingbaoLottery(adapted, false);
    recordStep('灵宝神铸', lot);
    if (!authExpired && ctx.active() && (f.lingbaoAutoEquip || Number(f.lingbaoReplaceOrder) > 1)) {
      const eq = await runLingbaoAutoEquip(adapted, false, false);
      recordStep('灵宝穿戴', eq);
    }
  }
  if (ctx.active() && !authExpired && f.mpDreamArenaEnable) {
    recordStep('梦幻竞技场', await runDreamArenaRound(adapted, { manual }));
  }
  if (ctx.active() && !authExpired && f.mpPastureBattleEnable) {
    recordStep('牧野争霸', await runPastureBattleRound(adapted, { manual }));
  }
  if (ctx.active() && !authExpired && (f.mpAutoTower || f.mpAutoArena || f.mpAutoTrialTower)) {
    recordStep('塔与竞技场', await runMagicPoolTowersAndArena(adapted));
  }
  if (ctx.active() && !authExpired && f.mpAutoDailyModules) {
    recordStep('魔法池日常', await runMagicPoolDailyModules(adapted));
  }
  if (ctx.active() && !authExpired && f.mpZxzEnable) {
    recordStep('诛仙阵', await runMagicZxz(adapted, manual));
  }
  if (ctx.active() && !authExpired && f.mpTsmjEnable) {
    recordStep('探索秘境', await runExploreSecretRealmRound(adapted));
  }
  if (ctx.active() && !authExpired && f.qtExtensionAuto) {
    recordStep('深海潜艇', await runSubmarineAutoRound(adapted));
  }
  if (ctx.active() && !authExpired && f.familyTechAutoUpgrade) {
    const ft = await runFamilyTechUpgrade(adapted);
    recordStep('家族科技', { actions: ft.upgraded, summary: ft.summary, authExpired: ft.authExpired });
  }
  if (ctx.active() && !authExpired && f.familyBeastAutoDonate) {
    const fb = await runFamilyBeastDonate(adapted);
    recordStep('神兽供奉', { actions: fb.totalCount, summary: fb.summary, authExpired: fb.authExpired });
  }
  if (ctx.active() && !authExpired && f.autoLockJieqiCrop) {
    const sl = await runStorageFruitLock(adapted, { manual });
    recordStep('仓库锁定', sl);
  }

  return workResult(!authExpired, actions, notes.join('；') || '农场 2.0 原生巡检完成', authExpired);
}

export async function readMagicNative(ctx: MagicWorkContext, module: MagicGroup): Promise<NativeModuleSnapshot> {
  const adapted = adaptContext(ctx);
  if (module === 'mp_equip') {
    const guard = guardPanelSnapshot(adapted);
    return snapshot(
      module,
      guard.ok,
      [
        { label: '守卫数量', value: `${guard.heroCount} 名` },
        { label: '穿戴 / 空闲装备', value: `${guard.wornCount} / ${guard.freeCount}`, tone: 'accent' },
        { label: '装备总数', value: `${guard.equipCount} 件` },
      ],
      guard.equips.slice(0, 60).map((eq) => ({
        id: `eq-${eq.equipIndex}`,
        name: `${eq.name} [${eq.qualityName}·${eq.typeName}]`,
        col1: `Lv.${eq.lv} · ${eq.star}/${eq.maxStar}星 · 聚灵${eq.juling}`,
        col2: eq.heroIndex > 0 ? `守卫#${eq.heroIndex}` : '背包空闲',
        status: eq.heroIndex > 0 ? '已穿戴' : '空闲',
      })),
      ['装备', '属性', '归属', '状态'],
      { guard },
    );
  }

  if (module === 'mp_gem_yanling') {
    const [gemRes, yl] = await Promise.all([
      withMagicEquipment(ctx.cgi, async () => cachedGemBag(ctx.cgi) ?? (await fetchGemBag(adapted))),
      queryYanlingState(adapted),
    ]);
    const bagEntries = Object.entries(gemRes.bag).filter(([, count]) => Number(count) > 0);
    const totalGems = bagEntries.reduce((sum, [, count]) => sum + Number(count), 0);
    const rows: NativeRow[] = yl.yanlings.slice(0, 40).map((item) => ({
      id: `yl-${item.id}`,
      name: `言灵 #${item.id}`,
      col1: `Lv.${item.level} · ${item.star}星`,
      col2: `碎片 ${item.pieces}`,
      status: item.level > 0 || item.star > 0 ? '已激活' : '未激活',
    }));
    return snapshot(
      module,
      gemRes.ok && yl.ok,
      [
        { label: '背包宝石总量', value: `${totalGems} 颗`, tone: 'orange' },
        { label: '言灵丹余额', value: `${yl.pillNum}`, tone: 'accent' },
        { label: '言灵数量', value: `${yl.yanlings.length} 个` },
      ],
      rows,
      ['名称', '等级/星级', '材料', '状态'],
      { gemTypes: gemPanelTypes(ctx.cgi) },
    );
  }

  if (module === 'mp_plant') {
    const ov = await queryMagicPlantOverview(adapted);
    return snapshot(
      module,
      ov.ok,
      [
        { label: '魔法池土地', value: `${ov.totalLands} 块（空 ${ov.emptyLands}）`, tone: 'green' },
        { label: '玄元周积分 / 日进度', value: `${ov.weekscore} / ${ov.dayscore}`, tone: 'accent' },
        { label: '绿液 / 玄元种库存', value: `${ov.greenTea} / ${ov.xyStock}+${ov.advXyStock}` },
      ],
      [
        {
          id: 'mp-plant-main',
          name: '魔法池自动种植 & 玄元',
          col1: `空地 ${ov.emptyLands}/${ov.totalLands}`,
          col2: `周积分 ${ov.weekscore} · 绿液 ${ov.greenTea}`,
          status: ov.ok ? '就绪' : '异常',
          action: { label: '立即播种', actionId: 'mp_plant' },
        },
      ],
      ['项目', '土地', '玄元/绿液', '状态'],
    );
  }

  if (module === 'mp_arena') {
    const summary = await queryDreamArenaSummary(adapted);
    const cachedBoard = readCachedDreamArenaRank(ctx.uid || ctx.qq);
    const list = cachedBoard.length > 0 ? cachedBoard : summary.rankList;
    return snapshot(
      module,
      summary.ok,
      [
        { label: '当前排名', value: summary.rank > 0 ? `#${summary.rank}` : '未上榜', tone: 'orange' },
        { label: '本月排名', value: summary.monthRank > 0 ? `#${summary.monthRank}` : '—' },
        { label: '剩余挑战次数', value: `${summary.challenge} 次`, tone: 'green' },
      ],
      list.slice(0, 60).map((it) => ({
        id: `arena-${it.idx}-${it.uin}`,
        name: `#${it.rank} ${it.name}`,
        col1: `QQ ${it.uin}`,
        col2: `战力 ${it.power}`,
        status: it.uin === num(ctx.qq) ? '本人' : '可挑战',
      })),
      ['对手', 'QQ', '战力', '状态'],
      { message: summary.message },
    );
  }

  if (module === 'mp_pasture') {
    const summary = await queryPastureBattleSummary(adapted);
    return snapshot(
      module,
      summary.ok,
      [
        { label: '阵营', value: summary.zhenying || '未加入', tone: 'accent' },
        { label: '个人积分', value: String(summary.userscore), tone: 'orange' },
        { label: '家族积分', value: String(summary.familyScore) },
      ],
      [
        {
          id: 'pasture-battle-main',
          name: '牧野争霸',
          col1: `个人 ${summary.userscore} · 家族 ${summary.familyScore}`,
          col2: `排名 #${summary.myRank || '—'} · 阶段 ${summary.step}`,
          status: summary.ok ? (summary.signup ? '已报名' : '未报名') : (summary.message ?? '异常'),
          action: { label: '立即执行', actionId: 'pasture_battle' },
        },
      ],
      ['项目', '积分', '排名/阶段', '状态'],
      { message: summary.message },
    );
  }

  if (module === 'mp_battles') {
    const live = await fetchMagicBattlesLiveSnapshot(adapted);
    return snapshot(
      module,
      live.ok,
      live.metrics,
      live.rows,
      ['玩法', '当前状态', '资源/进度', '操作'],
    );
  }

  if (module === 'magic_ext') {
    const [plant, arena] = await Promise.all([
      queryMagicPlantOverview(adapted),
      queryDreamArenaSummary(adapted),
    ]);
    return snapshot(
      module,
      plant.ok || arena.ok,
      [
        { label: '魔法池土地', value: `${plant.totalLands} 块（空 ${plant.emptyLands}）`, tone: 'green' },
        { label: '竞技场排名', value: arena.rank > 0 ? `#${arena.rank}` : '—', tone: 'orange' },
        { label: '剩余挑战', value: `${arena.challenge} 次` },
      ],
      [
        { id: 'ext-plant', name: '魔法池种植 & 玄元', col1: `空地 ${plant.emptyLands}`, col2: `玄元周分 ${plant.weekscore}`, status: '就绪', action: { label: '执行种植', actionId: 'mp_plant' } },
        { id: 'ext-arena', name: '梦幻竞技场', col1: `排名 #${arena.rank}`, col2: `剩 ${arena.challenge} 次`, status: '就绪', action: { label: '执行挑战', actionId: 'dream_pk' } },
      ],
      ['模块', '指标', '详情', '状态'],
    );
  }

  if (module === 'deepsea') {
    const sub = await fetchSubmarineSnapshot(adapted);
    return snapshot(
      module,
      sub.ok,
      sub.metrics,
      sub.rows,
      ['潜艇/技能', '属性/效果', '状态/碎片', '操作'],
      {
        message: sub.message,
        exploration: sub.exploration,
        explorationErrorRow: sub.explorationErrorRow,
      },
    );
  }

  if (module === 'lingbao') {
    const lb = await fetchLingbaoSnapshot(adapted);
    return snapshot(
      module,
      lb.ok,
      lb.metrics,
      lb.rows,
      ['灵宝', '等级/战力', '属性/锁态', '状态'],
      { message: lb.message },
    );
  }

  if (module === 'family') {
    const [idxReply, beast] = await Promise.all([
      ctx.cgi.callShark('nc', 'cgi_farm_family?act=index', {
        uIdx: ctx.uid || ctx.qq,
        uinY: ctx.qq || ctx.uid,
        farmTime: ctx.nowSeconds(),
        version: 1,
      }),
      queryAllBeastMaterials(adapted),
    ]);
    const df = rec(idxReply.data);
    const panel = readFamilyTechPanel(ctx.cgi);
    const techPoint = df.techpoint ?? df.techPoint ?? panel.techpoint ?? 0;
    const rows: NativeRow[] = [1, 2, 3, 4].map((bid) => ({
      id: `beast-${bid}`,
      name: `${BEAST_SPRITE[bid]}供奉材料`,
      col1: Object.values(beast.materials?.[bid] ?? {}).join('/') || '—',
      col2: '四部位库存',
      status: beast.ok ? '已同步' : '读取失败',
      action: { label: '立即供奉', actionId: 'beast_donate' },
    }));
    rows.unshift({
      id: 'family-tech',
      name: '家族科技升级',
      col1: `科技点 ${techPoint}`,
      col2: `点券 ${panel.coupon} · ${panel.lastResult || '待命'}`,
      status: panel.status,
      action: { label: '升级科技', actionId: 'tech_up' },
    });
    return snapshot(
      module,
      Boolean(idxReply.ok || beast.ok),
      [
        { label: '家族科技点', value: String(techPoint), tone: 'orange' },
        { label: '点券余额', value: String(panel.coupon), tone: 'accent' },
        { label: '最近科技结果', value: panel.lastResult || '待命' },
      ],
      rows,
      ['项目', '数值', '说明', '状态'],
    );
  }

  // storage_lock
  const snap = readStorageLockSnapshot(ctx.accountId);
  const lockedCrops = snap ? [...snap.crops.values()].filter(Boolean).length : 0;
  const lockedFish = snap ? [...snap.fish.values()].filter(Boolean).length : 0;
  return snapshot(
    'storage_lock',
    true,
    [
      { label: '本期节气自动锁', value: ctx.options.autoLockJieqiCrop ? '开启' : '关闭', tone: ctx.options.autoLockJieqiCrop ? 'green' : undefined },
      { label: '已记录锁定作物', value: `${lockedCrops} 种` },
      { label: '已记录锁定成鱼', value: `${lockedFish} 种` },
    ],
    [
      {
        id: 'storage-lock-run',
        name: '仓库 9 类自动锁/解锁',
        col1: `作物自定义: ${ctx.options.autoLockCropIds || '无'}`,
        col2: `成鱼自定义: ${ctx.options.autoLockFishIds || '无'}`,
        status: '就绪',
        action: { label: '立即执行', actionId: 'run' },
      },
    ],
    ['规则', '自定义作物', '自定义成鱼', '状态'],
  );
}

export async function actMagicNative(
  ctx: MagicWorkContext,
  ...actionTuple: MagicNativeAction
): Promise<NativeWorkResult> {
  const [module, action, payload] = actionTuple;
  const adapted = adaptContext(ctx);
  const data = payload as Record<string, unknown>;

  if (module === 'mp_equip') {
    const resolvedAction = action === 'run' ? 'guard_equip' : action;
    if (!guardPanelActions.has(resolvedAction)) {
      return workResult(false, 0, `未知守卫装备动作: ${action}`);
    }
    const r = await runGuardPanelAction(adapted, resolvedAction, data);
    return workResult(r.ok, r.actions, r.message, r.authExpired);
  }

  if (module === 'mp_gem_yanling') {
    if (action === 'gem_start_type' || action === 'gem_stop_type') {
      const r = await controlGemType(adapted, data.type, data.targetLv, action === 'gem_stop_type', (run) =>
        withMagicEquipment(ctx.cgi, run),
      );
      return workResult(r.ok, 0, r.message);
    }
    if (action === 'gem_single' || action === 'gem_batch') {
      const id = num(data.id);
      const r = await withMagicEquipment(ctx.cgi, () => synthSelectedGem(adapted, id, action === 'gem_batch'));
      return workResult(r.ok, r.ok ? 1 : 0, r.message, r.authExpired);
    }
    if (action === 'gem_sync') {
      const r = await withMagicEquipment(ctx.cgi, () => fetchGemBag(adapted));
      return workResult(r.ok, 1, r.ok ? '宝石背包已同步' : '宝石同步失败', r.authExpired);
    }
    if (action === 'gem_embed_all') {
      const heroIndex = data.heroIndex !== undefined ? num(data.heroIndex) : null;
      const r = await embedHeroGems(adapted, heroIndex, true);
      return workResult(r.ok, r.done, r.summary, r.authExpired);
    }
    if (action === 'gem_ungem_all') {
      const heroIndex = data.heroIndex !== undefined ? num(data.heroIndex) : null;
      const r = await ungemHeroEquips(adapted, heroIndex, false, true);
      return workResult(r.ok, r.done, r.summary, r.authExpired);
    }
    if (action === 'yanling_up') {
      const r = await runYanlingTrain(adapted);
      return workResult(r.ok, r.totalUp, r.summary, r.authExpired);
    }
    if (action === 'gem_synth' || action === 'run') {
      const gr = await runGemSynthRound(adapted, true, 'native');
      return workResult(gr.ok, gr.totalSynth + gr.embedded, gr.summary, gr.authExpired);
    }
    return workResult(false, 0, `未知宝石/言灵动作: ${action}`);
  }

  if (module === 'mp_plant') {
    if (action === 'run' || action === 'mp_plant') {
      const pr = await runMagicPoolPlantRound(adapted);
      if (pr.authExpired) return workResult(false, pr.actions, pr.summary, true);
      const xy = ctx.options.mpPlantAutoGetRewards ? await claimXuanyuanRewards(adapted) : { actions: 0, summary: '', authExpired: false };
      return workResult(!xy.authExpired, pr.actions + xy.actions, [pr.summary, xy.summary].filter(Boolean).join('；'), xy.authExpired);
    }
    return workResult(false, 0, `未知魔法池种植动作: ${action}`);
  }

  if (module === 'mp_arena') {
    if (action === 'run' || action === 'dream_pk') {
      const r = await runDreamArenaRound(adapted, { manual: true });
      return workResult(r.ok, r.actions, r.summary, r.authExpired);
    }
    if (action === 'dream_team_up' || action === 'dream_team_down') {
      const teamIndex = data.teamIndex !== undefined ? num(data.teamIndex, 4) : 4;
      const r = await setDreamArenaTeam(adapted, action === 'dream_team_up', teamIndex);
      return workResult(r.ok, r.actions, r.summary, r.authExpired);
    }
    if (action === 'rank_query') {
      const maxRank = data.maxRank !== undefined ? num(data.maxRank, 200) : 200;
      const r = await queryDreamArenaRank(adapted, maxRank);
      return workResult(r.ok, r.actions, r.summary, r.authExpired);
    }
    return workResult(false, 0, `未知竞技场动作: ${action}`);
  }

  if (module === 'mp_pasture') {
    if (action === 'run' || action === 'pasture_battle') {
      const r = await runPastureBattleRound(adapted, { manual: true });
      return workResult(r.ok, r.actions, r.summary, r.authExpired);
    }
    return workResult(false, 0, `未知牧野争霸动作: ${action}`);
  }

  if (module === 'mp_battles') {
    if (action === 'zxz_record_equipment') {
      const r = await withMagicEquipment(ctx.cgi, () => recordZxzEquipment(adapted));
      return workResult(Boolean(r.ok), 1, r.summary || '已记录诛仙阵装备', r.authExpired);
    }
    if (action === 'zxz_restore_equipment') {
      const r = await runMagicZxz(adapted, true, true);
      return workResult(!r.authExpired && !r.unresolved, r.actions, r.summary, r.authExpired, r.nextAt);
    }
    if (action === 'zxz_dress_team' || action === 'zxz_undress_team') {
      const team = num(data.team, 1);
      const r = await runMagicZxz(adapted, true, false, {
        team,
        operation: action === 'zxz_dress_team' ? 'dress' : 'undress',
      });
      return workResult(!r.authExpired && !r.unresolved, r.actions, r.summary, r.authExpired, r.nextAt);
    }
    if (action === 'zxz_run') {
      const r = await runMagicZxz(adapted, true);
      return workResult(!r.authExpired, r.actions, r.summary, r.authExpired, r.nextAt);
    }
    if (action === 'xingju') {
      const r = await runMagicXingju(adapted, 'magic');
      return workResult(!r.authExpired && !r.failed, r.actions, r.summary, r.authExpired, r.nextAt);
    }
    if (action === 'dragon_gate') {
      const r = await runMagicDragonGate(adapted, 'magic');
      return workResult(!r.authExpired && !r.unresolved, r.actions, r.summary, r.authExpired, r.nextAt);
    }
    if (action === 'explore_secret_realm') {
      const r = await runExploreSecretRealmRound(adapted);
      return workResult(!r.authExpired, r.actions, r.summary, r.authExpired);
    }
    if (action === 'full_daily') {
      const r = await runMagicPoolFullExtras(adapted);
      return workResult(!r.authExpired, r.actions, r.summary, r.authExpired);
    }
    if (action === 'towers_arena') {
      const r = await runMagicPoolTowersAndArena(adapted);
      return workResult(!r.authExpired, r.actions, r.summary, r.authExpired);
    }
    if (action === 'daily_modules') {
      const r = await runMagicPoolDailyModules(adapted);
      return workResult(!r.authExpired, r.actions, r.summary, r.authExpired);
    }
    if (action === 'family_battles') {
      const r = await runMagicPoolFamilyBattles(adapted);
      return workResult(!r.authExpired, r.actions, r.summary, r.authExpired);
    }
    if (action === 'run') {
      const t = await runMagicPoolTowersAndArena(adapted);
      if (t.authExpired) return workResult(false, t.actions, t.summary, true);
      const d = await runMagicPoolDailyModules(adapted);
      return workResult(!d.authExpired, t.actions + d.actions, [t.summary, d.summary].filter(Boolean).join('；'), d.authExpired);
    }
    return workResult(false, 0, `未知魔法池战事动作: ${action}`);
  }

  if (module === 'magic_ext') {
    if (action === 'run') return runMagicNativeRound(ctx, 'manual');
    if (action === 'mp_plant') return actMagicNative(ctx, 'mp_plant', 'mp_plant', payload);
    if (action === 'guard_equip') return actMagicNative(ctx, 'mp_equip', 'guard_equip', payload);
    if (action === 'gem_synth') return actMagicNative(ctx, 'mp_gem_yanling', 'gem_synth', payload);
    if (action === 'yanling_up') return actMagicNative(ctx, 'mp_gem_yanling', 'yanling_up', payload);
    if (action === 'dream_pk') return actMagicNative(ctx, 'mp_arena', 'dream_pk', payload);
    if (action === 'pasture_battle') return actMagicNative(ctx, 'mp_pasture', 'pasture_battle', payload);
    return workResult(false, 0, `未知魔法池扩展动作: ${action}`);
  }

  if (module === 'deepsea') {
    if (action === 'run') {
      const r = await runSubmarineAutoRound(adapted);
      return workResult(r.ok, r.actions, r.summary, r.authExpired, r.nextWakeAt);
    }
    if (action === 'skill_install' || action === 'skill_levelup' || action === 'skill_compose') {
      const op = action === 'skill_install' ? 'install' : action === 'skill_levelup' ? 'levelup' : 'compose';
      const r = await runSubmarineSkillOp(adapted, op, data);
      return workResult(r.ok, r.actions, r.summary, r.authExpired);
    }
    return workResult(false, 0, `未知深海潜艇动作: ${action}`);
  }

  if (module === 'lingbao') {
    if (action === 'lottery') {
      const r = await runLingbaoLottery(adapted, false);
      return workResult(r.ok, r.actions, r.summary, r.authExpired);
    }
    if (action === 'equip') {
      const r = await runLingbaoAutoEquip(adapted, false, false);
      return workResult(r.ok, r.actions, r.summary, r.authExpired);
    }
    if (action === 'organize') {
      const r = await runLingbaoAutoEquip(adapted, true, false);
      return workResult(r.ok, r.actions, r.summary, r.authExpired);
    }
    if (action === 'equip_one') {
      const r = await equipLingbaoOne(adapted, {
        lingbaoId: num(data.lingbaoId),
        heroIndex: num(data.heroIndex),
        slot: num(data.slot),
      });
      return workResult(r.ok, r.actions, r.summary, r.authExpired);
    }
    if (action === 'unequip_one') {
      const r = await unequipLingbaoOne(adapted, { lingbaoId: num(data.lingbaoId) });
      return workResult(r.ok, r.actions, r.summary, r.authExpired);
    }
    if (action === 'run') {
      const lot = await runLingbaoLottery(adapted, false);
      if (lot.authExpired) return workResult(false, lot.actions, lot.summary, true);
      const eq = await runLingbaoAutoEquip(adapted, false, false);
      return workResult(lot.ok && eq.ok, lot.actions + eq.actions, `${lot.summary}；${eq.summary}`, eq.authExpired);
    }
    return workResult(false, 0, `未知灵宝动作: ${action}`);
  }

  if (module === 'family') {
    if (action === 'sign_task') {
      const r = await runMagicPoolFamilyBattles(adapted);
      return workResult(!r.authExpired, r.actions, r.summary, r.authExpired);
    }
    if (action === 'tech_up') {
      const singleTechId = data.techId !== undefined ? num(data.techId) : undefined;
      const r = await runFamilyTechUpgrade(adapted, singleTechId ? { singleTechId } : undefined);
      return workResult(r.ok, r.upgraded, r.summary, r.authExpired);
    }
    if (action === 'beast_donate') {
      const r = await runFamilyBeastDonate(adapted);
      return workResult(r.ok, r.totalCount, r.summary, r.authExpired);
    }
    if (action === 'run') {
      const ft = await runFamilyTechUpgrade(adapted);
      if (ft.authExpired) return workResult(false, ft.upgraded, ft.summary, true);
      const fb = await runFamilyBeastDonate(adapted);
      return workResult(ft.ok && fb.ok, ft.upgraded + fb.totalCount, `${ft.summary}；${fb.summary}`, fb.authExpired);
    }
    return workResult(false, 0, `未知家族动作: ${String(action)}`);
  }

  // storage_lock
  if (action === 'run') {
    const r = await runStorageFruitLock(adapted, { manual: true });
    return workResult(r.ok, r.actions, r.summary, r.authExpired);
  }
  return workResult(false, 0, `未知仓库锁定动作: ${action}`);
}

export function actStorageLock(ctx: MagicWorkContext, input: StorageLockInput): Promise<StorageLockResponse> {
  return executeStorageLockAction(adaptContext(ctx), input);
}

export function readFamilyTech(ctx: MagicWorkContext): FamilyTechPanel {
  return readFamilyTechPanel(ctx.cgi);
}

export function actDreamArenaPanel(
  ctx: MagicWorkContext,
  input: DreamArenaPanelInput,
): Promise<DreamArenaPanelResponse> {
  return executeDreamArenaPanel(adaptContext(ctx), input);
}

export function readLingbaoPanel(
  ctx: MagicWorkContext,
  since?: number,
  checkOnly = false,
): Promise<LingbaoPanelResponse> {
  return readLingbaoPanelState(adaptContext(ctx), since, checkOnly);
}

// Compile-time contract verification against frozen MagicNativeExports
export const _magicNativeExportsContract: MagicNativeExports = {
  runMagicNativeRound,
  readMagicNative,
  actMagicNative,
  actStorageLock,
  readFamilyTech,
  actDreamArenaPanel,
  readLingbaoPanel,
};
