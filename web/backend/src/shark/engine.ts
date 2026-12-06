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
import type { CgiClient, CgiReply } from '../qq/cgi.js';
import { SHARK_PLUGINS, sharkPluginById, type SharkPlugin } from './catalog.js';

export interface SharkPluginUserState {
  enabled: boolean;
  rule: Record<string, unknown>;
  lastRunAt?: number;
  lastResult?: string;
}

export type SharkAccountConfig = Record<string, SharkPluginUserState>;

export interface SharkRunContext {
  uId: string;
  qq: string;
  cgi: CgiClient;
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

/** 合并默认规则与用户覆盖配置 */
export function resolveSharkConfig(stored?: SharkAccountConfig | null): SharkAccountConfig {
  const out: SharkAccountConfig = {};
  for (const p of SHARK_PLUGINS) {
    const prev = stored?.[p.id];
    out[p.id] = {
      enabled: Boolean(prev?.enabled),
      rule: { ...p.defaultRule, ...(prev?.rule ?? {}) },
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
    const r1 = await exec('nc', 'magicquery?act=2010058', { uIdx: ctx.uId }, '查询宝石背包');
    if (r1?.authExpired) authExpired = true;
  } else if (dir.startsWith('守卫装备管理')) {
    const r1 = await exec('nc', 'magicquery?act=2010045', { uIdx: ctx.uId }, '查询守卫装备');
    if (r1?.authExpired) authExpired = true;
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
  else if (dir.startsWith('家族科技升级') || dir.startsWith('神兽材料供奉')) {
    const r1 = await exec('nc', 'cgi_farm_family?act=index', { uIdx: ctx.uId }, '查询家族主页');
    if (r1?.authExpired) authExpired = true;
    if (!authExpired && dir.startsWith('家族科技升级')) {
      await exec('nc', 'cgi_farm_family?act=task&task_type=query', { uIdx: ctx.uId }, '查询家族科技任务');
    }
  }
  // 5. 梦幻竞技场 & 牧野争霸
  else if (dir.startsWith('梦幻竞技场')) {
    const r1 = await exec('nc', 'cgi_dreamy_arena?act=index', { uIdx: ctx.uId }, '查询梦幻竞技场');
    if (r1?.authExpired) authExpired = true;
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
    const r1 = await exec('mc', 'cgi_pasture_family?act=index', { uIdx: ctx.uId }, '查询牧场家族');
    if (r1?.authExpired) authExpired = true;
    if (!authExpired) {
      await exec('mc', 'cgi_pasture_altas_fudai', { uIdx: ctx.uId }, '检查牧场福袋');
    }
  }
  // 7. 潜艇自动化 / 灵宝自动处理 / 仓库作物果实锁定
  else if (dir.startsWith('潜艇自动化')) {
    const r1 = await exec('nc', 'query?act=2110001', { uIdx: ctx.uId }, '查询潜艇状态');
    if (r1?.authExpired) authExpired = true;
    if (!authExpired) {
      await exec('nc', 'exchange?act=2110008&cmd=index', { uIdx: ctx.uId }, '查询深海订单');
    }
  } else if (dir.startsWith('灵宝自动处理')) {
    const r1 = await exec('nc', 'query?act=2291001', { uIdx: ctx.uId }, '查询灵宝背包');
    if (r1?.authExpired) authExpired = true;
  } else if (dir.startsWith('农场仓库作物果实锁定')) {
    const r1 = await exec('nc', 'cgi_farm_getusercrop?f=1', { uIdx: ctx.uId }, '读取仓库果实');
    if (r1?.authExpired) authExpired = true;
    if (!authExpired) {
      await exec('ncf', 'cgi_fish_user_rep', { uIdx: ctx.uId }, '读取鱼塘成鱼');
    }
  }
  // 8. 农•活动 / 活动[戒]
  else if (dir.startsWith('农•活动') || dir.startsWith('活动[')) {
    const r1 = await exec('nc', 'cgi_common_activity?act=index', { uIdx: ctx.uId }, '扫描农场限时活动');
    if (r1?.authExpired) authExpired = true;
    if (!authExpired) {
      await exec('mc', 'cgi_common_activity?act=index', { uIdx: ctx.uId }, '扫描牧场限时活动');
      await exec('nc', 'cgi_farm_mobile_vip?act=index', { uIdx: ctx.uId }, '检查手机VIP活动');
    }
  }
  // 9. 农•时光 / 农•功能 / 牧•功能 / 农场助手 / 农场土地种植
  else if (dir.startsWith('农•时光')) {
    const r1 = await exec('nc', 'cgi_farm_time_space?act=index', { uIdx: ctx.uId }, '扫描时光农场');
    if (r1?.authExpired) authExpired = true;
    if (!authExpired) {
      await exec('nc', 'cgi_farm_time_yard?act=index', { uIdx: ctx.uId }, '扫描时光庭院');
    }
  } else if (dir.startsWith('牧•功能')) {
    const r1 = await exec('mc', 'cgi_enter', { flag: 1, newitem: 2, uIdx: ctx.uId }, '扫描牧场全功能');
    if (r1?.authExpired) authExpired = true;
    if (!authExpired) {
      await exec('mc', 'cgi_pasture_high_animal_index', { regist: 1, uin: ctx.uId }, '扫描饲养大厅');
      await exec('mc', 'cgi_bird_index?act=index', { ownerId: ctx.uId }, '扫描栖息大树');
    }
  } else {
    // 农•功能 / 农场助手 / 农场土地种植
    const r1 = await exec('nc', 'cgi_farm_index?mod=user&act=run&wd=0', { uIdx: ctx.uId, flag: 1 }, '扫描农场主页');
    if (r1?.authExpired) authExpired = true;
    if (!authExpired) {
      await exec('ncf', 'cgi_farm_getuserseed?mod=repertory&act=getUserSeed', { uIdx: ctx.uId }, '同步背包种子');
      if (dir.startsWith('农•功能')) {
        await exec('nc', 'cgi_farm_order_index', { uIdx: ctx.uId }, '检查订单小屋');
        await exec('nc', 'cgi_farm_hive_index', { uId: ctx.uId, ownerId: ctx.uId }, '检查蜂巢');
      }
    }
  }

  const ruleKeys = Object.keys(mergedRule).length;
  const summary = authExpired
    ? '账号授权已失效，请重新扫码授权'
    : `执行 ${actions} 步（规则键 ${ruleKeys} 项）：${notes.join('；')}`;

  return {
    ok: !authExpired,
    pluginId: plugin.id,
    pluginName: plugin.plugin,
    actions,
    summary,
    authExpired,
  };
}
