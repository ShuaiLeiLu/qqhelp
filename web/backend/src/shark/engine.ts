import { readFamilyRules } from './ranchFamily/rules.js';
/**
 * 25 个鲨鱼助手插件统一可执行后端引擎（由 REA 解码全部 25 个 .spz / QuickJS^0x7B 源码复刻）：
 *   - 严格通过 CgiClient.callShark / callNC / callMC 发包，仅允许 *.qq.com HTTPS 官方接口
 *   - 完整覆盖 9 大鲨鱼扩展体系（全部 25 个插件均有对应执行器，无外连第三方授权）：
 *       1. 矿山 & 矿工装备组套（cgi_distant_mine / cgi_ios_mine / cgi_mine_cooperation）
 *       2. 宝石合成 & 守卫装备管理 & 言灵升星升级（magicquery / magicexchange）
 *       3. 魔法池全功能 & 魔法池种植（magicquery / magicexchange / 家族 / 竞技场 / 远征 / 玄元）
 *       4. 家族科技升级 & 神兽材料供奉（cgi_farm_family / query）
 *       5. 梦幻竞技场 & 牧野争霸（cgi_dreamy_arena / cgi_ios_mine / magicquery）
 *       6. 老农梦境 & 精灵功能合集 & 牧场家族任务与商店（cgi_pasture_kingdoms / cgi_pasture_family / cgi_pasture_performe / cgi_pasture_sprite）
 *       7. 灵宝自动处理 & 潜艇自动化 & 仓库果实/成鱼锁定（query/exchange 2110xxx / cgi_farm_set_lock / cgi_fish_rep_lock）
 *       8. 农•活动 & 活动全集（cgi_common_activity / act_ios_* / cgi_farm_mobile_vip / cgi_pasture_vip_score）
 *       9. 农•功能 / 农•时光 / 牧•功能 / 农场助手 / 农场土地种植（增强策略与快捷批处理）
 */
import { GUARD_QUALITY_NAMES, logGuardStartup, parseGuardExcludeQualities } from '../workers/modules/guardEquip.js';
import type { CgiClient, CgiReply } from '../qq/cgi.js';
import { SHARK_PLUGINS, sharkPluginById, type SharkPlugin } from './catalog.js';
import type { SharkTransportRunner } from './transport.js';
import type { SharkSeedEssenceRunner } from './seedEssence.js';
import type { SharkHiveRunner } from './hive.js';
import type { DreamArenaPlugin } from './dreamArena.js';
import type { SharkFishRunner } from './fish.js';
import type { SharkTimeFarmRunner } from './timeFarm.js';
import { migrateTimeFarmScheme } from './timeFarmSeeds.js';
import { farmPluginGateEnabled } from './farmPlugin/runtime.js';
import { hasEnabledPastureModule } from './pasture/runtime.js';

export interface SharkPluginUserState {
  enabled: boolean;
  rule: Record<string, unknown>;
  lastRunAt?: number;
  lastResult?: string;
}

export type SharkAccountConfig = Record<string, SharkPluginUserState>;

export interface SharkRunContext {
  runDreamArena?: (rule: Record<string, unknown>) => ReturnType<DreamArenaPlugin['run']>;
  runLandPlant: (rule: Record<string, unknown>) => Promise<import('./landPlant.js').LandResult>;
  uId: string;
  qq: string;
  cgi: CgiClient;
  runTransport: SharkTransportRunner['run'];
  runSeedEssence: SharkSeedEssenceRunner['run'];
  runHive: SharkHiveRunner['run'];
  runFarmPluginExtras: (rule: Record<string, unknown>) => ReturnType<ReturnType<typeof import('./farmPlugin/runtime.js').createFarmPlugin>['run']>;
  runFish: SharkFishRunner['run'];
  runTimeFarm: SharkTimeFarmRunner['run'];
  runPasture: (rule: Record<string, unknown>) => Promise<{ok: boolean; ran: boolean; actions: number; summary: string; authExpired: boolean}>;
  runSubmarine: (rule: Record<string, unknown>) => ReturnType<typeof import('../workers/modules/submarineAuto.js').runSharkSubmarine>;
  runLingbao: (rule: Record<string, unknown>) => ReturnType<typeof import('../workers/modules/lingbao.js').runSharkLingbao>;
  runActivities: (rule: Record<string, unknown>) => ReturnType<import('./activitySchedule.js').SharkActivitySchedule['run']>;
  runStorageLock: (rule: Record<string, unknown>) => Promise<import('../workers/modules/storageLock.js').StorageLockResult>;
  runRanchFamily: (rule: Record<string, unknown>) => ReturnType<import('./ranchFamily/host.js').RanchFamilySchedule['run']>;
  runFamilyTech: (rule: Record<string, unknown>) => ReturnType<typeof import('../workers/modules/familyTech.js').runFamilyTechPlugin>;
  runGemSynth: (rule: Record<string, unknown>) => ReturnType<typeof import('../workers/modules/gemSynth.js').runGemSynthRound>;
  runFarmHelperImmortals: (rule: Record<string, unknown>) => ReturnType<import('./farmHelperImmortals.js').HelperImmortals['run']>;
  runFarmHelperWork: (lane: import('./farmHelper/host.js').HelperLane, rule: Record<string, unknown>) => ReturnType<import('./farmHelper/host.js').FarmHelperWork['step']>;
  runFarmHelperGarden: (rule: Record<string, unknown>) => ReturnType<import('./farmHelperGarden.js').HelperGarden['step']>;
  runFarmHelperFriends: (rule: Record<string, unknown>) => Promise<import('./farmHelperFriends.js').FriendRound>;
  runFarmHelperVip: (rule: Record<string, unknown>) => Promise<import('../workers/modules/farmHelperVipLand.js').FarmHelperVipResult>;
  log: (channel: 'farm' | 'ranch' | 'system', text: string) => void;
  noteAction: (label: string) => void;
  onAuthExpired: (reason: string) => void;
}

export interface SharkRunResult {
  ok: boolean;
  pluginId: string;
  pluginName: string;
  actions: number;
  summary: string;
  authExpired?: boolean;
  nextWakeAt?: number;
  ran?: boolean;
}

const sleep = (ms: number) => new Promise((r) => setTimeout(r, ms));

function pickMsg(r: CgiReply): string {
  if (r.data && typeof r.data === 'object') {
    const rec = r.data as Record<string, unknown>;
    const m = rec.direction ?? rec.errorContent ?? rec.__errmsg__ ?? rec.msg;
    if (typeof m === 'string' && m.trim()) return m.trim();
  }
  return r.ok ? '完成' : r.message;
}

export function resolveStoredSharkRule(plugin: SharkPlugin, stored?: SharkPluginUserState): Record<string, unknown> {
  const saved = stored?.rule ?? {};
  if (plugin.plugin === '牧场家族任务与商店') return { ...plugin.defaultRule, ...readFamilyRules(saved) };
  const rule = { ...plugin.defaultRule, ...saved };
  if (plugin.plugin === '农场助手') {
    const standard = plugin.defaultRule.weekset as Record<string,Record<string,unknown>>;
    const weeks = (saved.weekset ?? {}) as Record<string,Record<string,unknown>>;
    rule.weekset = Object.fromEntries(Object.entries(standard).map(([key, base]) => {
      const current = weeks[key];
      const strategy = current?.steal_way;
      const seeds: Record<string, unknown> = { ...(base.steal_list as Record<string,unknown>),
        ...(current?.steal_list && typeof current.steal_list === 'object' ? current.steal_list : {}) };
      for (const id of ['seed1','seed2','seed3','seed4']) seeds[id] ??= 0;
      return [key, { ...base, ...current,
        steal_way:current ? (strategy == null || strategy === '' ? saved.steal_way || 1 : strategy) : base.steal_way,
        steal_list:seeds,
      }];
    }));
    if (!Array.isArray(rule.friend_farm_scan_modes)) rule.friend_farm_scan_modes=[];
    rule.friend_farm_friends ??= '';
    if (!Number(rule.friend_farm_interval)) rule.friend_farm_interval=1800;
  }
  if (plugin.plugin === '农场土地种植') {
    if (!rule.fertilizeMode) rule.fertilizeMode = 'stage';
    if (rule.fertilizeInterval == null) rule.fertilizeInterval = 30;
  }
  if (plugin.plugin === '宝石合成') {
    for (const { key } of plugin.modules[0].features[0].keys) {
      const legacyKey = 'shark.rule.' + key;
      if (!Object.hasOwn(saved, key) && Object.hasOwn(saved, legacyKey)) rule[key] = saved[legacyKey];
    }
  }
  const sectionKey = plugin.dir.startsWith('农•时光') ? 'enable_time'
    : plugin.dir.startsWith('农•活动') ? 'enable_activity' : undefined;
  const legacy = stored?.enabled || stored?.lastRunAt !== undefined || Object.keys(saved).length > 0;
  if (sectionKey && legacy && !Object.hasOwn(saved, sectionKey)) rule[sectionKey] = true;
  if (sectionKey === 'enable_activity') {
    for (const key of ['fsrm', 'yylm', 'sjms']) {
      const defaults = plugin.defaultRule[key] as Record<string, unknown>;
      const value = saved[key];
      const nested = { ...defaults, ...(value && typeof value === 'object' && !Array.isArray(value) ? value : {}) };
      if (key === 'sjms' && !Array.isArray(nested.cook_area)) nested.cook_area = [];
      rule[key] = nested;
    }
  }
  if (plugin.dir.startsWith('农•功能')) {
    const hours = Number(saved.pkg_interval_hour);
    const legacyMinutes = Number(saved.pkg_interval);
    rule.pkg_interval_hour = Number.isFinite(hours) && hours > 0 ? hours
      : Number.isFinite(legacyMinutes) && legacyMinutes > 0 ? Math.max(1, Math.round(legacyMinutes / 60)) : 24;
    for (const [key,def] of Object.entries(plugin.defaultRule)) {
      if (Array.isArray(def) && !Array.isArray(rule[key])) rule[key] = key === 'pkg_ids' ? [] : structuredClone(def);
      if (key.startsWith('stat_') && key.includes('_hour')) {
        const hour = Math.floor(Number(rule[key]));
        if (!(hour >= 0 && hour <= 23)) rule[key] = def;
      }
    }
    if (!rule.upgradeSubmarine || typeof rule.upgradeSubmarine !== 'object' || Array.isArray(rule.upgradeSubmarine))
      rule.upgradeSubmarine = structuredClone(plugin.defaultRule.upgradeSubmarine);
  }
  if (sectionKey === 'enable_time' && Object.hasOwn(saved, 'time_scheme')) migrateTimeFarmScheme(saved, rule);
  return rule;
}

/** 合并默认规则与用户覆盖配置 */
export function resolveSharkConfig(stored?: SharkAccountConfig | null): SharkAccountConfig {
  const out: SharkAccountConfig = {};
  for (const p of SHARK_PLUGINS) {
    const prev = stored?.[p.id];
    out[p.id] = {
      enabled: Boolean(prev?.enabled),
      rule: resolveStoredSharkRule(p, prev),
      lastRunAt: prev?.lastRunAt,
      lastResult: prev?.lastResult,
    };
  }
  return out;
}

/** 根据插件 ID 分派对应的真实官方 CGI 自动化流程 */
export async function runSharkPlugin(
  pluginIdOrDir: string,
  rule: Record<string, unknown>,
  ctx: SharkRunContext,
): Promise<SharkRunResult> {
  const plugin: SharkPlugin | undefined = sharkPluginById(pluginIdOrDir);
  if (!plugin) {
    return { ok: false, pluginId: pluginIdOrDir, pluginName: pluginIdOrDir, actions: 0, summary: '未找到指定鲨鱼插件' };
  }
  const ch: 'farm' | 'ranch' = plugin.domain === 'ranch' ? 'ranch' : 'farm';
  const dir = plugin.dir;
  let actions = 0;
  const notes: string[] = [];

  const exec = async (
    channel: 'nc' | 'ncf' | 'mc',
    endpoint: string,
    params: Record<string, string | number>,
    label: string,
  ): Promise<CgiReply | null> => {
    const r = await ctx.cgi.callShark(channel, endpoint, params);
    actions++;
    if (r.authExpired) {
      ctx.onAuthExpired(r.message);
      return r;
    }
    const msg = pickMsg(r);
    notes.push(`${label}:${r.ok ? '✓' : msg}`);
    ctx.noteAction(`[鲨鱼]${plugin.plugin}:${label}`);
    ctx.log(ch, `[鲨鱼·${plugin.plugin}] ${label} → ${msg}`);
    await sleep(160);
    return r;
  };

  const mergedRule = { ...plugin.defaultRule, ...rule };
  let authExpired = false;
  let farmFunctionFailed = false;
  let nextWakeAt: number | undefined;
  let ran: boolean | undefined;

  // 1. 矿山 / 矿工装备组套
  if (dir.startsWith('矿山') || dir.startsWith('矿工装备组套')) {
    const r1 = await exec('nc', 'cgi_distant_mine?act=index', { uIdx: ctx.uId }, '查询矿山状态');
    if (r1?.authExpired) authExpired = true;
    if (!authExpired) {
      await exec('nc', 'cgi_ios_mine?act=index', { uIdx: ctx.uId }, '查询矿工装备');
      if (dir.startsWith('矿山')) {
        await exec('nc', 'cgi_mine_cooperation?act=index', { uIdx: ctx.uId }, '检查矿山合作社');
      }
    }
  }
  // 2. 宝石合成 / 守卫装备管理 / 言灵升星升级
  else if (dir.startsWith('宝石合成')) {
    const round = await ctx.runGemSynth(mergedRule);
    actions += round.totalSynth + round.embedded;
    authExpired = Boolean(round.authExpired);
    farmFunctionFailed = !round.ok;
    notes.push(round.summary);
  } else if (dir.startsWith('守卫装备管理')) {
    logGuardStartup(ctx, mergedRule);
    // 原包 runMain 保持待命，面板挂载只读快照，点击同步时才查询守卫和装备。
    const excluded = parseGuardExcludeQualities(mergedRule.excludeQualities).map(q => GUARD_QUALITY_NAMES[q]);
    notes.push('待命，品质排除：' + (excluded.join('、') || '无'));
  } else if (dir.startsWith('言灵升星升级')) {
    const r1 = await exec('nc', 'magicquery?act=2010048', { uIdx: ctx.uId }, '查询言灵状态');
    if (r1?.authExpired) authExpired = true;
  }
  // 3. 魔法池（婷婷 / L[王叔] / 魔法池种植）—— 已剥离非官方外连
  else if (dir.startsWith('魔法池')) {
    const r1 = await exec('nc', 'magicquery?act=2010048', { uIdx: ctx.uId }, '查询魔法池土地');
    if (r1?.authExpired) authExpired = true;
    if (!authExpired) {
      await exec('nc', 'magicexchange?act=2010004', { uIdx: ctx.uId }, '收获魔法池');
      await exec('nc', 'magicquery?act=2309001', { uIdx: ctx.uId }, '查询玄元种子');
      if (!dir.startsWith('魔法池种植')) {
        await exec('nc', 'magicquery?act=2010030', { uIdx: ctx.uId }, '检查通天塔');
        await exec('nc', 'magicexchange?act=2010025&id=1', { uIdx: ctx.uId }, '领取贵族礼包');
      }
    }
  }
  // 4. 家族科技升级 & 神兽材料供奉
  else if (dir.startsWith('家族科技升级')) {
    const round = await ctx.runFamilyTech(mergedRule);
    nextWakeAt = round.nextWakeAt;
    actions += round.upgraded;
    authExpired = Boolean(round.authExpired);
    farmFunctionFailed = !round.ok;
    notes.push(round.summary);
  } else if (dir.startsWith('神兽材料供奉')) {
    const r1 = await exec('nc', 'cgi_farm_family?act=index', { uIdx: ctx.uId }, '查询家族主页');
    if (r1?.authExpired) authExpired = true;
  }
  // 5. 梦幻竞技场 & 牧野争霸
  else if (dir.startsWith('梦幻竞技场')) {
    const scheduled = ['is_time', 'specify_qq', 'is_rank', 'is_one', 'auto_team', 'up_team']
      .some(key => Boolean(mergedRule[key]));
    if (!scheduled) notes.push('未启用竞技场任务');
    else if (ctx.runDreamArena) {
      const round = await ctx.runDreamArena(mergedRule);
      actions += round.actions;
      authExpired = round.authExpired;
      farmFunctionFailed = !round.ok;
      ran = round.ran;
      notes.push(round.summary);
    }
    else {
      farmFunctionFailed = true;
      notes.push(mergedRule.encrypted ? '竞技场原宿主授权验证尚未接入' : '竞技场插件缺少授权码');
    }
  } else if (dir.startsWith('牧野争霸')) {
    const r1 = await exec('nc', 'magicquery?act=2010022', { uIdx: ctx.uId }, '查询牧野争霸');
    if (r1?.authExpired) authExpired = true;
  }
  // 6. 老农梦境 / 精灵功能合集 / 牧场家族任务与商店
  else if (dir.startsWith('老农梦境')) {
    const r1 = await exec('mc', 'cgi_pasture_kingdoms?act=index', { uIdx: ctx.uId }, '查询老农梦境主页');
    if (r1?.authExpired) authExpired = true;
    if (!authExpired) {
      await exec('mc', 'cgi_pasture_kingdoms?act=moddata', { uIdx: ctx.uId }, '同步梦境进度');
      await exec('mc', 'cgi_pasture_kingdoms_arena?act=index', { uIdx: ctx.uId }, '检查梦境竞技场');
    }
  } else if (dir.startsWith('精灵功能合集')) {
    const r1 = await exec('mc', 'cgi_pasture_sprite_garden?act=index', { uIdx: ctx.uId }, '查询精灵花园');
    if (r1?.authExpired) authExpired = true;
    if (!authExpired) {
      await exec('mc', 'cgi_pasture_performe?act=index', { uIdx: ctx.uId }, '查询表演场');
      await exec('mc', 'cgi_pasture_kingdoms_activity?act=a17index', { uIdx: ctx.uId }, '检查精灵常驻活动');
    }
  } else if (dir.startsWith('牧场家族任务与商店')) {
    const round = await ctx.runRanchFamily({ ...plugin.defaultRule, ...readFamilyRules(rule) });
    actions = round.actions;
    authExpired = Boolean(round.authExpired);
    if (authExpired) ctx.onAuthExpired(round.summary);
    nextWakeAt = round.nextWakeAt;
    ran = round.ran;
    farmFunctionFailed = !round.ok;
    notes.push(round.summary);
  }
  // 7. 潜艇自动化 / 灵宝自动处理 / 仓库作物果实锁定
  else if (dir.startsWith('潜艇自动化')) {
    const round = await ctx.runSubmarine(mergedRule);
    nextWakeAt = round.nextWakeAt;
    actions += round.actions;
    authExpired = Boolean(round.authExpired);
    farmFunctionFailed = !round.ok;
    notes.push(round.summary);
  } else if (dir.startsWith('灵宝自动处理')) {
    const result = await ctx.runLingbao(mergedRule);
    authExpired = Boolean(result.authExpired);
    actions += result.actions;
    farmFunctionFailed = !result.ok;
    notes.push(result.summary);
    const minutes = result.retryAfterMinutes ?? Number(mergedRule.time_interval ?? 60);
    // The host checks timers on a different millisecond. A NaN deadline never fires.
    const delayMs = minutes * 60 * 1000;
    nextWakeAt = Number.isNaN(delayMs) ? Infinity : Date.now() + Math.max(1, delayMs);
  } else if (dir.startsWith('农场仓库作物果实锁定')) {
    const round = await ctx.runStorageLock(mergedRule);
    actions += round.actions;
    authExpired = Boolean(round.authExpired);
    farmFunctionFailed = !round.ok;
    notes.push(round.summary);
  }
  // 8. 农•活动 / 活动[戒]
  else if (dir.startsWith('农•活动') || dir.startsWith('活动[')) {
    const round = await ctx.runActivities(mergedRule);
    actions += round.actions;
    authExpired = Boolean(round.authExpired);
    if (authExpired) ctx.onAuthExpired(round.summary);
    farmFunctionFailed = !round.ok;
    ran = round.ran;
    notes.push(round.summary);
  }
  // 9. 农•时光 / 农•功能 / 牧•功能 / 农场助手 / 农场土地种植
  else if (dir.startsWith('农•时光')) {
    const round = await ctx.runTimeFarm(mergedRule);
    nextWakeAt = round.nextWakeAt;
    actions += round.actions;
    notes.push(round.summary);
    farmFunctionFailed = !round.ok;
    if (round.authExpired) {
      ctx.onAuthExpired(round.summary);
      authExpired = true;
    }
  } else if (dir.startsWith('农•功能')) {
    let stopped = false;
    if (mergedRule.enable_transport) {
      const transport = await ctx.runTransport(mergedRule);
      actions += transport.actions;
      notes.push(transport.summary);
      farmFunctionFailed = !transport.ok;
      stopped ||= Boolean(transport.stopped);
      if (transport.stopped?.authExpired) {
        ctx.onAuthExpired(transport.stopped.message);
        authExpired = true;
      }
    }
    if (!stopped && mergedRule.enable_sfm) {
      const essence = await ctx.runSeedEssence(mergedRule);
      actions += essence.actions;
      notes.push(essence.summary);
      farmFunctionFailed ||= !essence.ok;
      stopped ||= Boolean(essence.stopped);
      if (essence.stopped?.authExpired) {
        ctx.onAuthExpired(essence.stopped.message);
        authExpired = true;
      }
    }
    if (!stopped && mergedRule.enable_bee) {
      const hive = await ctx.runHive(mergedRule);
      actions += hive.actions;
      notes.push(hive.summary);
      farmFunctionFailed ||= !hive.ok;
      stopped ||= Boolean(hive.stopped);
      if (hive.stopped?.authExpired) {
        ctx.onAuthExpired(hive.stopped.message);
        authExpired = true;
      }
    }
    if (!stopped && mergedRule.enable_fish) {
      const fish = await ctx.runFish(mergedRule);
      actions += fish.actions;
      notes.push(fish.summary);
      farmFunctionFailed ||= !fish.ok;
      stopped ||= Boolean(fish.stopped);
      if (fish.stopped?.authExpired) {
        ctx.onAuthExpired(fish.stopped.message);
        authExpired = true;
      }
    }
    if (!stopped && ['enable_stat','pkg_auto_open','enable_xiaotan','enable_sm','enable_wish','enable_xiaowu','enable_exchange','enable_xiaoxian','enable_qt'].some(key => farmPluginGateEnabled(mergedRule, key))) {
      const extra = await ctx.runFarmPluginExtras(mergedRule);
      actions += extra.actions;
      notes.push(extra.summary);
      farmFunctionFailed ||= !extra.ok;
      if (extra.stopped?.authExpired) {
        // The account-scoped host also handles authorization loss in background shop refreshes.
        authExpired = true;
      }
    }
  } else if (dir.startsWith('牧•功能')) {
    if (hasEnabledPastureModule(mergedRule)) {
      const result = await ctx.runPasture(mergedRule);
      actions = result.actions;
      ran = result.ran;
      authExpired = result.authExpired;
      farmFunctionFailed = !result.ok;
      notes.push(result.summary);
    } else ran = false;
  } else if (dir.startsWith('农场土地种植')) {
    ran = Boolean(mergedRule.planting);
    if (ran) {
      const round = await ctx.runLandPlant(mergedRule);
      actions += round.actions;
      notes.push(round.summary);
      nextWakeAt = Date.now() + round.wake * 1000;
      farmFunctionFailed = !round.ok;
      authExpired = Boolean(round.authExpired);
      if (authExpired) ctx.onAuthExpired(round.summary);
    } else notes.push('自动种植已关闭');
  } else if (dir.startsWith('农场助手')) {
    const canContinue = () => !authExpired && Date.now() >= Math.max(ctx.cgi?.banUntil ?? 0, ctx.cgi?.cooldownUntil ?? 0);
    const lanes = [
      ...(mergedRule.farm_enable ? ['ordinary' as const] : []),
      ...(mergedRule.jieqi_enable ? ['seasonal' as const] : []),
      ...(mergedRule.jieqi_enable && mergedRule.steal_seed ? ['steal' as const] : []),
    ];
    for (const lane of lanes) {
      if (!canContinue()) break;
      const round = await ctx.runFarmHelperWork(lane, mergedRule);
      actions += round.actions;
      if (round.summary) notes.push(round.summary);
      farmFunctionFailed ||= !round.ok;
      if (round.authExpired) { ctx.onAuthExpired(round.summary); authExpired = true; break; }
    }
    if (canContinue() && mergedRule.farm_enable) {
      const vip = await ctx.runFarmHelperVip(mergedRule);
      actions += vip.actions;
      farmFunctionFailed ||= !vip.ok;
      if (vip.actions || !vip.ok) notes.push(vip.summary);
      if (vip.authExpired) { ctx.onAuthExpired(vip.summary); authExpired = true; }
    }
    if (canContinue() && mergedRule.garden_enable) {
      const garden = await ctx.runFarmHelperGarden(mergedRule);
      actions += garden.actions;
      farmFunctionFailed ||= !garden.ok;
      if (garden.summary) notes.push(garden.summary);
      if (garden.authExpired) { ctx.onAuthExpired(garden.summary); authExpired = true; }
    }
    if (canContinue() && mergedRule.xiaoxian_enable) {
      const round = await ctx.runFarmHelperImmortals(mergedRule);
      actions += round.actions;
      farmFunctionFailed ||= !round.ok;
      if (round.summary) notes.push(round.summary);
      if (round.authExpired) { ctx.onAuthExpired(round.summary); authExpired = true; }
    }
    if (canContinue() && mergedRule.friend_farm_enable) {
      const friends = await ctx.runFarmHelperFriends(mergedRule);
      actions += friends.actions;
      farmFunctionFailed ||= !friends.ok;
      notes.push(friends.summary);
      if (friends.authExpired) { ctx.onAuthExpired(friends.summary); authExpired = true; }
    }
  }

  const ruleKeys = Object.keys(mergedRule).length;
  const summary = authExpired
    ? '账号授权已失效，请重新扫码授权'
    : `执行 ${actions} 步（规则键 ${ruleKeys} 项）：${notes.join('；')}`;

  return {
    ok: !authExpired && !farmFunctionFailed,
    pluginId: plugin.id,
    pluginName: plugin.plugin,
    actions,
    summary,
    authExpired,
    ...(nextWakeAt === undefined ? {} : { nextWakeAt }),
    ...(ran === undefined ? {} : { ran }),
  };
}
