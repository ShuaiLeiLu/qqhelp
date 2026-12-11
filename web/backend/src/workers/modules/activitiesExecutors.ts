import { httpReq } from '../../httpx.js';
import { isRetryableError, type CgiClient } from '../../qq/cgi.js';
import { parseMagicPoolActivityWindow, type GameData } from '../../qq/gamedata.js';
import { experienceDay, experienceInteger as integer, experienceReply } from '../experience.js';
import type { ActivityClaimJournal, ActivityOptions, SharedActivityClaims } from '../nativeContracts.js';
import { withPastureTreasury } from '../nativeLocks.js';
import type { NativeModuleContext } from '../nativeSubsystems.js';
import {
  ACTIVITY_SPEC_BY_ID,
  type ActivityRunStatus,
  type ActivitySpec,
} from './activitiesCatalog.js';
import { GIFT_LIMIT_2245 } from './activitiesExt.js';
import { beijingDayStart, beijingHour, beijingWeekday, type ActivityCacheView } from './activitiesJournal.js';
import * as programs from './activitiesPrograms.js';
import {
  formatActivityRewardText,
  isActivityRewardId,
  runNativeActivityReward,
  type ActivityStepOutcome,
} from './activitiesRewards.js';
import { runGuardEvent } from './guardEvents.js';
import { runMagicDragonGate } from './magicPoolDragonGate.js';
import { hasMagicGoldDailyClaim, recordMagicGoldDailyClaim } from './magicPoolGold.js';
import { runMagicXingju } from './magicPoolXingju.js';
import { runSnowFishing } from './snowFishing.js';
import { runFestivalActivity } from './wintersweet.js';

export type WeeklyCommandFetcher = (url: string) => Promise<{ status: number; data: string }>;

export interface ActivityExecEnv {
  accountId: number;
  qq: string;
  uid: string;
  cgi: Pick<CgiClient, 'callShark'>;
  gamedata?: Partial<GameData>;
  options: Readonly<ActivityOptions>;
  rule: Record<string, unknown>;
  nowSeconds: () => number;
  active: () => boolean;
  cache: ActivityCacheView;
  journal: ActivityClaimJournal;
  claims: SharedActivityClaims;
  log: (scope: 'farm' | 'ranch' | 'system', message: string) => void;
  onAuthExpired: (message: string) => void;
  farmVipExpiresAt: () => number;
  ranchActivityVip: () => { expiresAt: number; vip: number } | undefined;
  farmLevel: () => number;
  playerClient: { platform: number; version: string | number };
  queryAttempts: 1 | 3 | 4;
  manual: boolean;
  weeklyCommandGet?: WeeklyCommandFetcher;
  nativeCtx?: NativeModuleContext;
}

const pause = (ms: number) => new Promise((resolve) => setTimeout(resolve, ms));
const pauseSeconds = (seconds: number) => pause(seconds * 1000);

const STRICT_ACTIVITY_CODES = new Set([
  'FarmFriend',
  'FarmPartConversion',
  'FarmSpring',
  'FarmYanLingSign',
  'PastureChristmasLuckGift',
  'PastureJingLingQiYu',
  'PastureLianHuan',
  'PastureShouHuoShiGuang',
]);

const STRICT_ACTION_CODES: Readonly<Record<string, readonly string[]>> = {
  FarmWuHuaMiXin: ['2401001', '2401002', '2401005'],
  FarmYanLingChouKa: ['2314001', '2314002', '2400001', '2316002', '2315001'],
};

const PROGRAM_STATUSES = {
  FAILED: 'error',
  SUCCESSED: 'online',
  NOT_ENABLE: 'disabled',
  NOT_POGRESS: 'inactive',
} as const;

const SIGN_IN_DAYS = [0, 2, 4, 7, 12, 18, 25];

const CONVERTER_PRESET_DEFS = [
  {
    key: 'app_farm_partConversion_order_xsmpy',
    name: '小生命瓶转换器',
    match: '小生命瓶',
    defOrder: '3,2,6,1,4,5',
    toolsKey: 'app_farm_partConversion_tools_xsmpy',
    defaultTools: ['红色招聘券', '绿色招聘券', '小勇气瓶', '小生命瓶'],
  },
  {
    key: 'app_farm_partConversion_order_gjsp',
    name: '工具碎片转换器',
    match: '工具碎片',
    defOrder: '1,4,2,3,5,6',
    toolsKey: 'app_farm_partConversion_tools_gjsp',
    defaultTools: ['工具碎片', '钉子', '木板', '钉锤'],
  },
  {
    key: 'app_farm_partConversion_order_cjjj',
    name: '赤晶结晶转换器',
    match: '赤晶结晶',
    defOrder: '1,4,2,3,5,6',
    toolsKey: 'app_farm_partConversion_tools_cjjj',
    defaultTools: ['炼金石', '钛矿山碎片1级', '财宝山碎片', '赤晶结晶'],
  },
] as const;

function num(v: unknown, def = 0): number {
  const n = Number(v);
  return Number.isFinite(n) ? n : def;
}

function formatReward(data: unknown): string {
  if (!data || typeof data !== 'object') return '';
  const d = data as Record<string, any>;
  if (Array.isArray(d.pkg) && d.pkg.length > 0) {
    return d.pkg
      .slice(0, 4)
      .map((p: any) => `${p.name || p.id || '道具'}x${p.num ?? 1}`)
      .join(', ');
  }
  if (typeof d.s === 'string' && d.s.trim()) return d.s.replace(/\s+/g, ' ').trim().slice(0, 60);
  if (typeof d.itemTip === 'string' && d.itemTip.trim()) return d.itemTip.trim().slice(0, 60);
  if (typeof d.direction === 'string' && d.direction.trim()) return d.direction.trim().slice(0, 60);
  return '';
}

function offerNumber(value: unknown, expected: 0 | 1): boolean {
  return value === expected || value === String(expected);
}

function firstOffer(items: unknown, key: 'id' | 'index'): Record<string, unknown> | undefined {
  if (!Array.isArray(items)) return undefined;
  const matches = items.filter((row) => row?.[key] == 1);
  if (matches.length === 1 && offerNumber(matches[0][key], 1)) {
    return matches[0] as Record<string, unknown>;
  }
  return undefined;
}

function hasYellowDiamond(data: unknown): boolean {
  const user = (data as { user?: { yellowlevel?: unknown; yellowstatus?: unknown } } | null)?.user;
  return Number(user?.yellowlevel) > 0 && Number(user?.yellowstatus) === 2;
}

function parsePartConvHour(timeStr: string | undefined): number {
  if (!timeStr || typeof timeStr !== 'string') return 21;
  const parts = timeStr.trim().split(':');
  const h = Number.parseInt(parts[0] ?? '', 10);
  return Number.isInteger(h) && h >= 0 && h <= 23 ? h : 21;
}

function parseOrderList(raw: unknown, defOrder: string, size: number): number[] {
  const src = String(raw || defOrder || '');
  const seen = new Set<number>();
  const out: number[] = [];
  for (const part of src.split(/[,，\s]+/)) {
    const n = Number.parseInt(part, 10);
    if (Number.isNaN(n) || n < 1 || n > size || seen.has(n)) continue;
    seen.add(n);
    out.push(n);
  }
  for (let i = 1; i <= size; i++) {
    if (!seen.has(i)) out.push(i);
  }
  return out;
}

function makeNativeCtxBridge(env: ActivityExecEnv): NativeModuleContext {
  if (env.nativeCtx) return env.nativeCtx;
  return {
    qq: env.qq,
    uId: env.uid,
    cgi: env.cgi as CgiClient,
    farm: env.options as unknown as NativeModuleContext['farm'],
    ranch: {} as NativeModuleContext['ranch'],
    farmNowSeconds: env.nowSeconds,
    magicRewardsActive: env.active,
    magicPoolRewards: env.gamedata?.magicPoolRewards,
    farmVipExpiresAt: env.farmVipExpiresAt,
    ranchActivityVip: env.ranchActivityVip,
    farmLevel: env.farmLevel,
    activityQueryAttempts: env.queryAttempts === 4 ? 4 : undefined,
    activityPlayerClient: {
      platform: env.playerClient.platform,
      version: String(env.playerClient.version),
    },
    log: (scope: 'farm' | 'ranch', msg: string) => env.log(scope, msg),
  } as unknown as NativeModuleContext;
}

/** 农场暮光传记（FarmMuGuang）：两遍任务检查 + 严格 taskList 校验 + 功德商店与图鉴按 pkg 确认 + 末日 20 点分支 + 零元购免费保护。 */
export async function runMuGuangActivity(env: ActivityExecEnv): Promise<ActivityStepOutcome> {
  const catalog = env.gamedata?.magicPoolRewards;
  const win = catalog?.activityWindows?.ActivityMuGuangEntranceController ?? catalog?.muguang;
  const now = env.nowSeconds();
  let actions = 0;
  let authExpired = false;
  let cooldown = false;
  let detail = '';
  let deferredOffer = false;

  const finish = (status: ActivityRunStatus): ActivityStepOutcome => ({
    actions,
    claimed: actions > 0,
    authExpired,
    cooldown,
    status,
    detail: [detail || '农场暮光传记', deferredOffer ? '礼包价格需在游戏内确认' : ''].filter(Boolean).join(' / '),
  });

  if (!win || now < win.start || now > win.end) {
    detail = '本期未开放';
    return finish('inactive');
  }

  const client = { appid: '353', platform: env.playerClient.platform, version: env.playerClient.version };
  const stopSym = Symbol('muguang_stop');
  const send = async (path: 'query' | 'exchange', fields: Record<string, string | number>) => {
    await pause(2000);
    const isRead = path === 'query';
    const reply = await env.cgi.callShark('nc', path, { ...fields, ...client }, isRead ? env.queryAttempts : 1);
    authExpired = Boolean(reply.authExpired);
    cooldown = Boolean(reply.banUntil || reply.freqCooldownUntil);
    if (authExpired || cooldown || !reply.data || typeof reply.data !== 'object') {
      detail = authExpired ? '登录态失效' : cooldown ? '活动请求冷却中' : '活动请求未确认';
      throw stopSym;
    }
    return reply.data as Record<string, any>;
  };

  try {
    // 两遍任务检查：每遍重读主页；单项拒绝继续后续；第二遍主页失败中止本项；taskList 缺失/含 null 判错
    for (let pass = 0; pass < 2; pass++) {
      const home = await send('query', { act: '2404001' });
      if (home.ecode != 0) {
        detail = String(home.direction || `第${pass + 1}遍查询暮光任务失败`);
        return finish('error');
      }
      if (!Array.isArray(home.taskList) || home.taskList.some((t: unknown) => !t || typeof t !== 'object')) {
        detail = '暮光传记任务列表格式异常';
        return finish('error');
      }
      for (const task of home.taskList as Array<{ flag?: unknown; taskid?: string | number }>) {
        if (task.flag == 0 && !home.l_gift) {
          const claim = await send('exchange', { act: '2404002', id: task.taskid ?? '' });
          if (claim.ecode == 0) {
            actions++;
            const msg = `领取农场暮光传记-任务${String(task.taskid).slice(-2)}奖励成功,获得[${formatActivityRewardText(claim.pkg)}]`;
            detail = msg;
            env.log('farm', msg);
          }
        }
      }
    }

    // 功德商店：末日北京时间 20 点后兑换，严格按 pkg 确认
    const wantGongde =
      Boolean(env.rule.farm_muguang_gongde) ||
      ((env.manual || env.options.activityAutoExchange) && Boolean(env.options.actMuguangGongde));
    if (wantGongde) {
      const gdData = await send('query', { act: '2405001' });
      if (gdData.ecode == 0) {
        let vt = num(gdData.vt10017);
        const isLastDay = experienceDay(env.nowSeconds()) === experienceDay(win.end);
        if (isLastDay && beijingHour(env.nowSeconds()) >= 20) {
          const goods: ReadonlyArray<[string, number, number]> = [
            ['8', 5, 30],
            ['9', 5, 15],
            ['10', 5, 15],
            ['11', 50, 28],
            ['13', 50, 10],
          ];
          for (const [gid, limit, price] of goods) {
            let cnt = num(gdData[`limit${gid}`]);
            while (vt >= price && cnt < limit) {
              const ex = await send('exchange', { act: '2405002', id: 3000 + Number(gid), num: 1 });
              if (ex.pkg) {
                cnt++;
                vt -= price;
                actions++;
                const msg = `农场暮光传记功德商店兑换[${gid}]成功,获得[${formatActivityRewardText(ex.pkg)}]`;
                detail = msg;
                env.log('farm', msg);
              } else {
                const warn = `农场暮光传记功德商店兑换[${gid}]失败: ${ex.direction || '未返回奖励包'}`;
                detail = warn;
                env.log('farm', warn);
                break;
              }
            }
          }
        }
      }
    }

    // 神仙典籍：解锁图鉴，严格按 pkg 确认
    const wantDianji = Boolean(env.rule.farm_muguang_dianji ?? env.options.actMuguangDianji);
    if (wantDianji) {
      const djData = await send('query', { act: '2407001' });
      if (djData.ecode == 0 && Array.isArray(djData.flag) && djData.flag.length >= 1) {
        const vts = [20201, 20202, 20203, 20204, 20205];
        for (let k = 0; k < 5; k++) {
          if (djData[`vt${vts[k]}`] && (Number(djData.flag[0]) & (1 << k)) === 0) {
            const ex = await send('exchange', { act: '2407002', id: k + 1 });
            if (ex.pkg) {
              actions++;
              const msg = `农场暮光传记解锁图鉴[${k + 1}]成功,获得[${formatActivityRewardText(ex.pkg)}]`;
              detail = msg;
              env.log('farm', msg);
            } else {
              const warn = `农场暮光传记解锁图鉴[${k + 1}]失败: ${ex.direction || '未返回奖励包'}`;
              detail = warn;
              env.log('farm', warn);
            }
          }
        }
      }
    }

    // 商城零元购：查询状态并遵循严格免费档保护（无法从配置确认价格为 0 时延后至游戏内确认）
    const wantShop =
      Boolean(env.rule.farm_muguang_exchange) ||
      ((env.manual || env.options.activityAutoExchange) && Boolean(env.options.actMuguangExchange));
    if (wantShop) {
      const shop = await send('query', { act: '2406001', id: 4 });
      if (shop.ecode != 0) {
        detail = String(shop.direction || '查看暮光商城失败');
        return finish('error');
      }
      if (shop.limit1 == 0) {
        deferredOffer = true;
      }
    }

    return finish(actions > 0 ? 'claimed' : 'online');
  } catch (err) {
    if (err !== stopSym) throw err;
    return finish(cooldown ? 'idle' : 'error');
  }
}

/** 矿山工具转换器 / 碎片兑换（FarmPartConversion）：小时级精度 + preset / selected 双模式 + 奖励/材料双选择列表 + 免费安全保护。 */
export async function runPartConversionActivity(env: ActivityExecEnv): Promise<ActivityStepOutcome> {
  let actions = 0;
  let authExpired = false;
  let cooldown = false;
  let detail = '';

  const finish = (status: ActivityRunStatus): ActivityStepOutcome => ({
    actions,
    claimed: actions > 0,
    authExpired,
    cooldown,
    status,
    detail: detail || '矿山工具转换器',
  });

  if (!env.manual && !env.options.actPartConvEnable) {
    detail = '矿山工具转换器未开启';
    return finish('disabled');
  }
  if (!env.manual && !env.options.activityAutoExchange) {
    detail = '未开自动兑换';
    return finish('disabled');
  }

  const catalog = env.gamedata?.magicPoolRewards;
  const win = catalog?.activityWindows?.ActivityPartConversionEntranceController ?? catalog?.partConversion;
  const now = env.nowSeconds();
  if (!win || now < win.start || now > win.end) {
    detail = '矿山工具转换器未开放';
    return finish('inactive');
  }

  // 收集转换器实例并持久化候选项到账本
  const farmList = catalog?.activityData?.farm ?? [];
  let infos = farmList.filter(
    (a) => a && Array.isArray(a.left_item) && Array.isArray(a.right_item),
  ) as Array<Record<string, any>>;
  if (infos.length === 0 && catalog?.partConversion) {
    infos = [{
      entranceController: 'ActivityPartConversionEntranceController',
      left_item: catalog.partConversion.left,
      right_item: catalog.partConversion.right,
    }];
  }
  if (infos.length === 0) {
    detail = '未获取到转换器活动配置';
    return finish('error');
  }

  try {
    env.cache.set(
      'ptc_names',
      JSON.stringify(
        infos.map((a) => ({
          activityId: String(a.entranceController || a.moduleABName || 'FarmPartConversion'),
          tools: (a.left_item as Array<{ tips?: unknown }>).map((i) => String(i?.tips || '')),
          exItems: (a.right_item as Array<{ tips?: unknown }>).map((i) => String(i?.tips || '')),
          prizes: (a.right_item as Array<{ tips?: unknown }>).map((i, idx) => ({
            id: idx + 1,
            name: String(i?.tips || `奖励${idx + 1}`),
          })),
          materials: (a.left_item as Array<{ id?: unknown; index?: unknown; tips?: unknown }>).map((i, idx) => ({
            id: Number.isInteger(Number(i?.index ?? i?.id)) && Number(i?.index ?? i?.id) > 0 ? Number(i?.index ?? i?.id) : idx + 1,
            name: String(i?.tips || `材料${idx + 1}`),
          })),
        })),
      ),
      'forever',
    );
  } catch {
    // 缓存写入失败不中断主流程
  }

  const mode = env.options.actPartConvMode === 'selected' ? 'selected' : 'preset';
  const exTime = String(env.options.actPartConvExTime || '21:30');
  const limitHour = parsePartConvHour(exTime);
  const isLastDay = experienceDay(now) === experienceDay(win.end);
  const nowHour = beijingHour(now);

  if (mode === 'selected') {
    const prizeIds = (env.options.actPartConvPrizeIds ?? []).filter((n) => Number.isInteger(n) && n > 0);
    const materialIds = (env.options.actPartConvMaterialIds ?? []).filter((n) => Number.isInteger(n) && n > 0);
    if (prizeIds.length === 0 && materialIds.length === 0) {
      detail = '矿山工具转换器未选择任何兑换奖励或转换材料，跳过任务';
      env.log('farm', detail);
      return finish('online');
    }
    if (env.options.activityLastDayOnly && !isLastDay) {
      detail = `今天不是活动最后一天，兑换将在最后一天 ${exTime}（${limitHour}点）后执行`;
      return finish('online');
    }
    if (nowHour < limitHour) {
      detail = `当前${nowHour}点未到兑换时段${exTime}（按小时精度 ${limitHour}:00 起生效），等待中`;
      return finish('online');
    }

    const client = { appid: '353', platform: env.playerClient.platform, version: env.playerClient.version };
    const stopSym = Symbol('part_conv_stop');
    const send = async (fields: Record<string, string | number>, isRead = false) => {
      await pause(2000);
      const reply = await env.cgi.callShark('nc', 'cgi_common_activity', { ...fields, ...client }, isRead ? env.queryAttempts : 1);
      authExpired = Boolean(reply.authExpired);
      cooldown = Boolean(reply.banUntil || reply.freqCooldownUntil);
      if (authExpired || cooldown || !reply.data || typeof reply.data !== 'object') {
        detail = authExpired ? '登录态失效' : cooldown ? '活动请求冷却中' : '转换器回包未确认';
        throw stopSym;
      }
      return reply.data as Record<string, any>;
    };

    try {
      const info = infos[0];
      const leftItems = info.left_item as Array<{ id: number; index: number; num: number; jifen: number; tips?: string }>;
      const rightItems = info.right_item as Array<{ limit: number | string; jifen: number; tips?: string }>;
      const home = await send({ act: 'ckdhb_exindex' }, true);
      if (home.ecode !== 0) {
        detail = String(home.direction || '读取转换器数据失败');
        return finish('error');
      }
      const merge = (reply: Record<string, any>) => {
        for (const key of Object.keys(reply)) {
          if (home[key] !== undefined) home[key] = reply[key];
        }
      };

      const selectedMaterialSet = new Set(materialIds);
      const allowedMaterials = leftItems.filter((item, idx) => {
        const keyId = Number.isInteger(Number(item.index ?? item.id)) && Number(item.index ?? item.id) > 0
          ? Number(item.index ?? item.id)
          : idx + 1;
        return selectedMaterialSet.has(keyId);
      });

      if (prizeIds.length === 0) {
        detail = '未选择兑换奖励项，跳过兑换';
        return finish('online');
      }

      for (const prizeId of prizeIds) {
        const prize = rightItems[prizeId - 1];
        if (!prize) {
          env.log('farm', `矿山工具转换器奖励 #${prizeId} 不存在，跳过`);
          continue;
        }
        const usedKey = `ex${prizeId}`;
        const prizeLimit = Number(prize.limit);
        const prizeCost = Number(prize.jifen);
        if (!Number.isFinite(prizeLimit) || prizeLimit <= 0 || !Number.isFinite(prizeCost) || prizeCost <= 0) {
          continue;
        }

        while (Number(home[usedKey] ?? 0) < prizeLimit) {
          const remaining = prizeLimit - Number(home[usedKey] ?? 0);
          const targetScore = remaining * prizeCost;
          const gap = targetScore - Number(home.score ?? 0);
          if (gap > 0 && allowedMaterials.length > 0) {
            for (const mat of allowedMaterials) {
              const curGap = targetScore - Number(home.score ?? 0);
              if (curGap <= 0) break;
              const stock = Number(home[`item${mat.id}`] ?? 0);
              const available = Math.floor(stock / Number(mat.num));
              const batches = Math.min(available, Math.ceil(curGap / Number(mat.jifen)));
              if (!(batches > 0)) continue;
              const reply = await send({ act: 'ckdhb_convert', index: mat.index, num: mat.num * batches });
              const desc = `矿山工具转换器使用${mat.tips || `材料#${mat.index}`}x${mat.num * batches}兑换${mat.jifen * batches}积分`;
              if (reply.ecode === 0) {
                actions++;
                env.log('farm', `${desc}成功`);
                merge(reply);
              } else {
                env.log('farm', `${desc}失败,${reply.direction || '未知原因'}`);
              }
            }
          }

          const can = Math.min(remaining, Math.floor(Number(home.score ?? 0) / prizeCost));
          if (!(can > 0)) {
            const msg = `矿山工具转换器积分不足且无法转换更多材料，结束兑换${prize.tips || `#${prizeId}`}`;
            detail = msg;
            env.log('farm', msg);
            break;
          }

          const reply = await send({ act: 'ckdhb_ex', id: prizeId, num: can });
          const rewardText = reply.s || formatActivityRewardText(reply.pkg);
          const desc = `矿山工具转换器使用${prizeCost * can}积分兑换${prize.tips || `#${prizeId}`}x${can}`;
          env.log('farm', desc + (reply.ecode === 0 ? `成功,获得[${rewardText}]` : `失败,${reply.direction || '未知原因'}`));
          if (
            reply.ecode == null ||
            isRetryableError(reply) ||
            (reply.ecode === 0 && reply[usedKey] === undefined && reply.score === undefined)
          ) {
            detail = '转换器兑换回包缺少状态更新，待下轮首页回读确认';
            return finish('error');
          }
          if (reply.ecode === 0) {
            actions++;
            detail = `${desc}成功${rewardText ? `,获得[${rewardText}]` : ''}`;
            merge(reply);
          } else {
            break;
          }
        }
      }

      return finish(actions > 0 ? 'claimed' : 'online');
    } catch (err) {
      if (err !== stopSym) throw err;
      return finish(cooldown ? 'idle' : 'error');
    }
  }

  // preset 模式：按预设转换器顺序，严格检查末日与小时级精度
  const client = { appid: '353', platform: env.playerClient.platform, version: env.playerClient.version };
  const stopSym = Symbol('part_conv_preset_stop');
  const send = async (fields: Record<string, string | number>, isRead = false) => {
    await pause(2000);
    const reply = await env.cgi.callShark('nc', 'cgi_common_activity', { ...fields, ...client }, isRead ? env.queryAttempts : 1);
    authExpired = Boolean(reply.authExpired);
    cooldown = Boolean(reply.banUntil || reply.freqCooldownUntil);
    if (authExpired || cooldown || !reply.data || typeof reply.data !== 'object') {
      detail = authExpired ? '登录态失效' : cooldown ? '活动请求冷却中' : '转换器回包未确认';
      throw stopSym;
    }
    return reply.data as Record<string, any>;
  };

  try {
    let handled = 0;
    for (const info of infos) {
      const tips = (info.left_item as Array<{ tips?: unknown }>).map((i) => String(i?.tips || '')).join(',');
      const def = CONVERTER_PRESET_DEFS.find((d) => tips.includes(d.match));
      if (!def) continue;
      handled++;

      if (!isLastDay) {
        detail = `${def.name}今天不是活动最后一天，兑换将在最后一天${exTime}后执行，跳过`;
        env.log('farm', detail);
        continue;
      }
      if (nowHour < limitHour) {
        detail = `${def.name}当前${nowHour}点未到兑换时间${exTime}，等待中`;
        env.log('farm', detail);
        continue;
      }

      const data = await send({ act: 'ckdhb_exindex' }, true);
      if (data.ecode !== 0) {
        detail = `${def.name}查看数据失败`;
        continue;
      }

      const rightItems = info.right_item as Array<{ limit: number; jifen: number; tips?: string }>;
      const leftItems = info.left_item as Array<{ id: number; index: number; num: number; jifen: number; tips?: string }>;
      const order = parseOrderList(env.rule[def.key], def.defOrder, rightItems.length);
      const rawTools = env.rule[def.toolsKey];
      const selNames = Array.isArray(rawTools) && rawTools.length > 0 ? rawTools.map(String) : [...def.defaultTools];

      for (const pos of order) {
        const item = rightItems[pos - 1];
        if (!item) continue;
        const usedKey = `ex${pos}`;
        let remaining = num(item.limit) - num(data[usedKey]);
        if (remaining <= 0) continue;

        while (remaining > 0) {
          const needScore = num(item.jifen) * remaining;
          if (num(data.score) < needScore) {
            const allowItems = leftItems.filter((li) => {
              const s = String(li.tips || '');
              return selNames.some((sel) => s.includes(sel) || sel.includes(s));
            });
            for (const mat of allowItems) {
              const gap = needScore - num(data.score);
              if (gap <= 0) break;
              const stock = num(data[`item${mat.id}`]);
              const canUnits = Math.floor(stock / num(mat.num, 1));
              const batches = Math.min(canUnits, Math.ceil(gap / num(mat.jifen, 1)));
              if (batches <= 0) continue;
              const conv = await send({ act: 'ckdhb_convert', index: mat.index, num: mat.num * batches });
              if (conv.ecode === 0) {
                actions++;
                for (const k of Object.keys(conv)) {
                  if (data[k] !== undefined) data[k] = conv[k];
                }
              }
            }
          }

          const can = Math.min(remaining, Math.floor(num(data.score) / num(item.jifen, 1)));
          if (can <= 0) {
            detail = `${def.name}积分不足且无道具可转换，结束兑换${item.tips || `#${pos}`}`;
            break;
          }

          const before = remaining;
          const ex = await send({ act: 'ckdhb_ex', id: pos, num: can });
          if (ex.ecode == null || isRetryableError(ex) || (ex.ecode === 0 && ex[usedKey] === undefined && ex.score === undefined)) {
            detail = '转换器兑换回执未确认，等待下轮首页回读';
            return finish('error');
          }
          if (ex.ecode !== 0) {
            detail = `${def.name}兑换${item.tips || `#${pos}`}失败:${ex.direction || '未知原因'}`;
            break;
          }
          actions++;
          for (const k of Object.keys(ex)) {
            if (data[k] !== undefined) data[k] = ex[k];
          }
          detail = `${def.name}兑换${item.tips || `#${pos}`}x${can}成功`;
          remaining = num(item.limit) - num(data[usedKey]);
          if (remaining >= before) {
            detail = '转换器兑换回执未推进次数';
            return finish('error');
          }
        }
      }
    }

    if (handled === 0) {
      detail = '未识别到已知转换器实例';
      return finish('error');
    }
    return finish(actions > 0 ? 'claimed' : 'online');
  } catch (err) {
    if (err !== stopSym) throw err;
    return finish(cooldown ? 'idle' : 'error');
  }
}

/** 魔法池周期任务（FarmMoFaChi 2245001/2245002/2245003）：l1..l52 精确阈值与 [4,8,12] 位掩码阶段奖。 */
export async function runMoFaChi2245Activity(env: ActivityExecEnv): Promise<ActivityStepOutcome> {
  let actions = 0;
  let authExpired = false;
  let cooldown = false;
  const notes: string[] = [];

  const finish = (status: ActivityRunStatus, detail = ''): ActivityStepOutcome => ({
    actions,
    claimed: actions > 0,
    authExpired,
    cooldown,
    status,
    detail: [...notes, detail].filter(Boolean).join(' / ') || '魔法池每日任务已巡检',
  });

  const stopSym = Symbol('mofachi_stop');
  const send = async (path: 'query' | 'exchange', fields: Record<string, string | number>) => {
    await pause(2000);
    const reply = await env.cgi.callShark('nc', path, { ...fields, appid: 353 }, path === 'query' ? env.queryAttempts : 1);
    authExpired = Boolean(reply.authExpired);
    cooldown = Boolean(reply.banUntil || reply.freqCooldownUntil);
    if (authExpired || cooldown || !reply.data || typeof reply.data !== 'object') {
      throw stopSym;
    }
    return reply.data as Record<string, any>;
  };

  try {
    const home = await send('query', { act: 2245001 });
    if (home.ecode !== 0) return finish('error', String(home.direction || '读取魔法池任务失败'));
    const complete = home.mission_complete_times_list;
    const claimed = home.mission_ex_times_list;
    const progress = home.sub_mission_complete_times;
    if (!Array.isArray(complete) || !Array.isArray(claimed)) {
      return finish('error', '魔法池任务列表缺失');
    }

    let score = Number(home.score);
    for (const [i, raw] of complete.entries()) {
      let level = raw;
      let count = claimed[i];
      for (let attempt = 0; attempt < 3 && level > count; attempt++) {
        const id = level + i * 10;
        const reply = await send('exchange', { act: 2245002, id });
        if (reply.ecode === -10 || reply.direction === '已经领取过了') continue;
        if (reply.ecode !== 0) return finish('error', String(reply.direction || '魔法池任务领奖失败'));
        count++;
        score++;
        actions++;
        const nextThreshold = GIFT_LIMIT_2245[`l${id + 1}`];
        if (nextThreshold !== undefined) {
          if (!Array.isArray(progress)) return finish('error', '缺少子任务进度列表');
          if (String(nextThreshold) <= progress[i]) level++;
        }
        const msg = `农场魔法池每日任务领取任务${i + 1}第${level}次奖励,获得[${formatActivityRewardText(reply.pkg)}]`;
        notes.push(msg);
        env.log('farm', msg);
      }
    }

    for (const [index, threshold] of [4, 8, 12].entries()) {
      if (score >= threshold && !(Number(home.score_ex_flag) & (1 << index))) {
        const reply = await send('exchange', { act: 2245003, id: index + 1 });
        if (reply.ecode !== 0) return finish('error', String(reply.direction || '魔法池阶段奖励领取失败'));
        actions++;
        const msg = `农场魔法池每日任务领取完成${threshold}次任务奖励,获得[${formatActivityRewardText(reply.pkg)}]`;
        notes.push(msg);
        env.log('farm', msg);
      }
    }

    return finish(actions > 0 ? 'claimed' : 'online');
  } catch (err) {
    if (err !== stopSym) throw err;
    return finish(cooldown ? 'idle' : 'error', authExpired ? '登录态失效' : '请求冷却中');
  }
}

async function readOfficialNewsPage(url: string): Promise<{ status: number; data: string }> {
  const reply = await httpReq(url, { httpsOnly: true, allowedHosts: ['qqnc.qq.com'] });
  const charset =
    /charset=["']?([\w-]+)/i.exec(reply.headers.get('content-type') ?? '')?.[1] ??
    /charset=["']?([\w-]+)/i.exec(reply.body.subarray(0, 2048).toString('latin1'))?.[1] ??
    'utf-8';
  return { status: reply.status, data: new TextDecoder(charset).decode(reply.body) };
}

/** 农场周口令（Farm30ZhouKouLing）：仅访问官方 qqnc.qq.com 公告；成功到期至下周二 00:00，已领到期至下周二 13:00。 */
export async function runWeeklyCommandActivity(env: ActivityExecEnv): Promise<ActivityStepOutcome> {
  const origin = 'https://qqnc.qq.com';
  const getter = env.weeklyCommandGet ?? readOfficialNewsPage;
  const done: ActivityStepOutcome = { status: 'online', actions: 0, claimed: false, detail: '本周口令已处理' };
  const failed: ActivityStepOutcome = { status: 'error', actions: 0, claimed: false, detail: '周口令执行失败' };

  if (env.cache.get('week_command_used_today')) return done;
  await pause(2000);
  const list = await getter(origin);
  if (list.status !== 200) return failed;
  const links = list.data.matchAll(/href="(\/webplat\/info\/news_version3\/.*?)"/g);
  for (const [, path] of links) {
    await pause(2000);
    const page = await getter(origin + path);
    const match = /本周.*：(.*?)<\//.exec(page.data) ?? /本周.*:(.*?)<\//.exec(page.data);
    if (!match) continue;
    const key = match[1].replace(/<[^>]*?>/g, '').replace(/\s*/g, '');
    if (env.cache.get('week_command_last_used') === key) {
      env.cache.set('week_command_used_today', 1, 'tomorrow');
      return done;
    }
    await pause(2000);
    const reply = await env.cgi.callShark('nc', 'cgi_multipkg', { act: 'ex', key });
    if (reply.authExpired) return { ...failed, authExpired: true, detail: '登录态失效' };
    if (reply.banUntil || reply.freqCooldownUntil) {
      return { status: 'idle', actions: 0, claimed: false, cooldown: true, detail: '请求冷却中' };
    }
    const data = reply.data as { ecode?: number | string; direction?: string } | null;
    const already = data?.direction?.includes('已经领取') ?? false;
    const success = data?.ecode === 0 || data?.ecode === '0';
    if (!success && !already) return data?.direction?.includes('已达上限') ? done : failed;
    env.cache.set('week_command_last_used', key, 'next_tuesday', success ? 0 : 13 * 3600);
    env.cache.set('week_command_used_today', 1, 'tomorrow');
    return success
      ? { status: 'claimed', actions: 1, claimed: true, detail: `周口令兑换成功（${key}）` }
      : done;
  }
  return done;
}

/** 矿山宝石抽奖（MineBaoShiChouJiang）：保留完整余额保留/目标抽数/目标奖券/末日兑换逻辑。 */
export async function runGemLotteryActivity(env: ActivityExecEnv): Promise<ActivityStepOutcome> {
  let actions = 0;
  const outcome = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    actions,
    claimed: actions > 0,
    status,
    detail,
    authExpired,
    cooldown,
  });
  const success = () => outcome(actions ? 'claimed' : 'online', `宝石抽奖与兑奖完成 ${actions} 次`);

  const enabled = Boolean(env.rule.kaikaile_enable ?? env.options.actKaikaileEnable);
  const method = String(env.rule.kaikaile_method ?? env.options.actKaikaileMethod ?? '').trim();
  const target = Number(env.rule.kaikaile_open_count ?? env.options.actKaikaileOpenCount);
  if (!enabled || !method || !Number.isSafeInteger(target) || target <= 0) {
    return outcome('disabled', '未开启抽奖或未设置合法目标次数');
  }

  const win = env.gamedata?.magicPoolRewards?.mobileGiftWindows?.activitygemgamble;
  const now = env.nowSeconds();
  if (!win || now < win.start || now > win.end) return outcome('inactive', '宝石抽奖未开放');

  const mobile = { platform: env.playerClient.platform, version: env.playerClient.version };
  const request = async (path: string, fields: Record<string, string | number>) => {
    await pause(2000);
    const reply = await env.cgi.callShark('nc', path, fields, fields.act === 'index' ? env.queryAttempts : 1);
    const stop = reply.authExpired
      ? outcome('error', '登录态失效', true)
      : reply.freqCooldownUntil || reply.banUntil
        ? outcome('idle', '活动请求冷却', false, true)
        : undefined;
    return { data: (reply.data ?? {}) as Record<string, unknown>, stop };
  };

  const index = () => request('act_ios_bs', { act: 'index', ...mobile, appid: 353 });
  const mine = await request('cgi_ios_mine', { act: 'index' });
  if (mine.stop) return mine.stop;
  let gems = mine.data.ecode == 0 ? Number(mine.data.baoshi) : NaN;

  const home = await index();
  if (home.stop) return home.stop;
  if (home.data.ecode != 0) return outcome('error', '读取抽奖进度失败');

  const remaining = target - (Number(home.data.draw) || 0);
  if (remaining < 0) return success();

  const [pool, batch] = method.split(',');
  const size = Number(batch) === 10 ? 10 : 1;
  const reserve = Number(env.rule.kaikaile_reserve_baoshi ?? env.options.actKaikaileReserveBaoshi) || 0;
  const ticketTarget = Number(env.rule.kaikaile_ticket_target ?? env.options.actKaikaileTicketTarget) || 0;
  const startTickets = Number(home.data.s) || 0;

  let retries = 0;
  for (let left = remaining; left >= size; ) {
    if (!Number.isFinite(gems) || gems < 0) return outcome('error', '无法确认宝石余额');
    if (gems - 200 * size < reserve || (ticketTarget > 0 && startTickets >= ticketTarget)) break;
    const draw = await request('act_ios_bs', { act: 'rand', id: pool, count: size, ...mobile });
    if (draw.stop) return draw.stop;
    if (draw.data.ecode != 0) {
      if (draw.data.ecode == null || draw.data.direction || ++retries > 3) {
        return outcome('error', String(draw.data.direction || '抽奖未确认'));
      }
      await pause(5000);
      continue;
    }
    retries = 0;
    actions++;
    left -= size;
    gems -= 200 * size;
  }

  const list = String(env.rule.kaikaile_exchange_list ?? env.options.actKaikaileExchangeList ?? '').trim();
  if (!list) return success();
  if (!/^[1-6]([ .,;，；][1-6]){0,5}$/.test(list)) return outcome('error', '兑换序号应为 1 至 6');
  const lastDayOnly = Boolean(env.rule.kaikaile_the_last_day ?? env.options.actKaikaileLastDay);
  if (lastDayOnly && experienceDay(env.nowSeconds()) !== experienceDay(win.end)) return success();

  const refreshed = await index();
  if (refreshed.stop) return refreshed.stop;
  if (refreshed.data.ecode != 0) return outcome('error', '读取奖券失败');

  let tickets = Number(refreshed.data.s) || 0;
  for (const gift of new Set(list.split(/[ .,;，；]/))) {
    const cost = gift === '6' ? 10 : 15;
    const limit = gift === '6' ? Infinity : 5 - (Number(refreshed.data[`limit${gift}`]) || 0);
    for (let count = 0; count < limit && tickets >= cost; count++) {
      const exchange = await request('act_ios_bs', { act: 'ex', id: gift, ...mobile });
      if (exchange.stop) return exchange.stop;
      if (exchange.data.ecode != 0) {
        if (exchange.data.ecode == -12 && tickets > cost) tickets = cost - 1;
        break;
      }
      tickets -= cost;
      actions++;
    }
  }

  return success();
}

/** 通用原生协议程序宿主机（覆盖 46 项活动 + AppFarm30LiBaoTeMai 严格免费档保护）。 */
export async function runActivityProgramNative(env: ActivityExecEnv, spec: ActivitySpec): Promise<ActivityStepOutcome> {
  const id = spec.id;
  const activityId = spec.controllerId;
  const clock = env.nowSeconds;
  const catalog = env.gamedata?.magicPoolRewards;
  const win = catalog?.activityWindows?.[activityId] ?? catalog?.mobileGiftWindows?.[activityId];
  const inWindow = () => Boolean(win && clock() >= win.start && clock() <= win.end);
  const lastDay = () => inWindow() && experienceDay(clock()) === experienceDay(win!.end);
  const hour = () => beijingHour(clock());

  const getInfo = (type: string, key: string) => {
    const isFarm = type === 'farm';
    const list = (isFarm ? catalog?.activityData?.farm : catalog?.activityData?.ranch) ?? [];
    const names = isFarm ? ['entranceController', 'moduleABName', 'activitymodule'] : ['id', 'module_abname', 'activity_module'];
    return key ? list.find((row) => names.some((name) => row[name] === key)) : undefined;
  };

  let actions = 0;
  let authExpired = false;
  let cooldown = false;
  let detail = '';
  let deferredOffer = false;

  const getFarmActivityInfo = (key?: string) => {
    if (!key) return catalog?.activityData?.farm ?? [];
    const info = getInfo('farm', key);
    if (
      id === 'AppFarm30XingKongQiYuan' &&
      info &&
      ![1, 2, 3, 4, 5].every((group) => Array.isArray(info[`huoyuetask${group}`]))
    ) {
      detail = '星空祈愿的活跃任务配置不完整';
      return undefined;
    }
    return info;
  };

  const result = (status: ActivityRunStatus): ActivityStepOutcome => ({
    status,
    actions,
    authExpired,
    cooldown,
    claimed: actions > 0,
    detail: [detail || spec.name, deferredOffer ? '礼包价格需在游戏内确认' : ''].filter(Boolean).join(' / '),
  });

  const freeMineGift = () => {
    const info = getInfo('farm', activityId);
    const dates = parseMagicPoolActivityWindow(info?.start_time, info?.expire_time);
    if (!dates || dates.start !== win?.start || dates.end !== win.end) return false;
    const gift = firstOffer(info?.Tablist, 'index');
    return offerNumber(gift?.price, 0) && offerNumber(gift?.isFree, 1);
  };

  const freeStarGift = () => {
    if (id !== 'AppFarm30XingKongQiYuan' || !inWindow()) return false;
    const pack = firstOffer(getInfo('farm', activityId)?.chaozhilibao, 'id');
    return offerNumber(pack?.buyneed, 0);
  };

  const allowFreeOffer = (act: string) => {
    if (act === 'xkqy_buy' && freeStarGift()) return true;
    deferredOffer = true;
    return false;
  };

  const stop = Symbol('program_stop');
  const halt = (reason: string): never => {
    detail = reason;
    throw stop;
  };
  let stopped = false;

  const request = async ({
    url,
    data = {},
    query,
    name,
    retryCount,
  }: {
    url: string;
    data?: Record<string, string | number>;
    query?: Record<string, string>;
    name?: string;
    retryCount?: number;
  }) => {
    if (stopped) throw stop;
    const route = /^\{!(nc|mc)\}([a-z_\d]+)$/.exec(url);
    if (!route) return halt('未知活动请求');
    const path = route[2];
    const act = String(data.act);

    // 严格免费档保护：付费/未确认价格档一律中止或延后到游戏内确认
    if (act === 'xkqy_buy' && (data.id !== 1 || !freeStarGift())) {
      return halt('星空祈愿礼包价格未确认为零或活动已结束');
    }
    if (
      act === 'buy' &&
      !(id === 'AppFarm30LiBaoTeMai' && url === '{!nc}act_ios_50' && data.id === 1 && inWindow() && freeMineGift())
    ) {
      return halt('礼包价格需在游戏内确认');
    }
    if (act === '2400002' || act === '2406002') {
      return halt('礼包价格需在游戏内确认');
    }

    const isRead =
      path === 'query' ||
      path === 'magicquery' ||
      path === 'cgi_farm_index' ||
      /index$/i.test(act) ||
      (path === 'exchange' && ['2231011', '2231010', '2231004'].includes(act));
    const target = query ? `${path}?${new URLSearchParams(query)}` : path;
    const attempts = isRead && retryCount === 3 ? env.queryAttempts : 1;
    const reply = await env.cgi.callShark(route[1] as 'nc' | 'mc', target, data, attempts);
    authExpired = Boolean(reply.authExpired);
    cooldown = Boolean(reply.banUntil || reply.freqCooldownUntil);
    if (authExpired || cooldown || !reply.data || typeof reply.data !== 'object') {
      stopped = true;
      return halt(authExpired ? '登录态失效' : cooldown ? '活动请求冷却中' : '活动请求未确认');
    }

    const response = reply.data as Record<string, any>;
    const strictCode = STRICT_ACTIVITY_CODES.has(id) || STRICT_ACTION_CODES[id]?.includes(act);
    const confirmed = strictCode ? response.ecode === 0 : response.ecode == 0;
    const alreadyClaimed = id === 'FarmYanLingSign' && act === '2416003' && response.direction === '已经领取过了';
    if (!isRead && confirmed && !alreadyClaimed) actions++;
    if (!confirmed) detail = String(response.direction || name || '活动请求失败');
    return response;
  };

  const delayed = async (options: Parameters<typeof request>[0]) => {
    await pause(2000);
    return request(options);
  };

  const log = (s: unknown) => {
    detail = String(s);
    env.log(spec.domain === 'ranch' ? 'ranch' : 'farm', detail);
  };

  const ranchVip = env.ranchActivityVip();
  const client = { platform: env.playerClient.platform, version: env.playerClient.version };

  try {
    if (id === 'AppFarm30LiBaoTeMai') {
      if (!env.manual && !env.rule.app_farm_libaotemai) return result('disabled');
      if (!inWindow()) return result('inactive');
      const data = await delayed({ url: '{!nc}act_ios_50', data: { act: 'index', ...client, appid: '353' }, retryCount: 3 });
      if (data.ecode != 0) return result('error');
      if (data.num != 0) {
        detail = '本期礼包已处理';
        return result('online');
      }
      if (!freeMineGift()) {
        detail = '礼包可在游戏内确认领取';
        return result('online');
      }
      const gift = await delayed({ url: '{!nc}act_ios_50', data: { act: 'buy', id: 1, ...client, appid: '353' } });
      if (gift.ecode != 0) return result('error');
      log(`获得矿山礼包特卖免费礼包奖励，获得[${formatActivityRewardText(gift.pkg)}]`);
      return result('claimed');
    }

    const execute = (programs as unknown as Record<string, (args: Record<string, unknown>) => Promise<ActivityRunStatus>>)[id];
    if (typeof execute !== 'function') {
      detail = `未找到活动执行器 ${id}`;
      return result('error');
    }

    const status = await execute({
      activityName: spec.name,
      activityType: spec.configSource === 'farm' ? 'farm' : 'pasture',
      activityId: spec.controllerId,
      allowFreeOffer,
      player: {
        rule: env.rule,
        uid: env.uid,
        uin: env.qq,
        ...client,
        farm_vip_expired: env.farmVipExpiresAt(),
        pasture_vip_expired: ranchVip?.expiresAt ?? 0,
        pasture_vip_level: ranchVip?.vip ?? 0,
      },
      logger: { log, warn: log, error: log },
      request,
      delayRequest: delayed,
      delay: pauseSeconds,
      timestamp: clock,
      time: {
        getHours: hour,
        isToday: (v: unknown) => Number(v) > 0 && experienceDay(Number(v)) === experienceDay(clock()),
        getString: () => new Date((clock() + 28_800) * 1000).toISOString().slice(0, 19).replace('T', ' '),
      },
      cache: env.cache,
      ErrCode: PROGRAM_STATUSES,
      isExchangeTime: () => hour() >= 20,
      parseQQListStr: (value: unknown) => (typeof value === 'string' ? (value.match(/\d+/g) ?? []).map(Number) : []),
      utils: {
        isActivityInPogress: inWindow,
        isActivityLastDay: lastDay,
        getActivityLeftDay: () =>
          win ? Math.max(0, Math.floor((Date.parse(experienceDay(win.end)) - Date.parse(experienceDay(clock()))) / 86_400_000)) : 0,
        getActivityInfo: getInfo,
        getFarmActivityInfo,
        getXmlConfigElement: (_file: string, _root: string, _table: string, options: { name: string }) =>
          catalog?.activityDetails?.[options.name],
        convertPkgToStr: formatActivityRewardText,
      },
    });
    return result(status === 'online' && actions ? 'claimed' : status ?? 'online');
  } catch (err) {
    if (err !== stop) throw err;
    return result(cooldown ? 'idle' : 'error');
  }
}

export function hasNativeActivityProgram(id: string): boolean {
  return Object.hasOwn(programs, id) || id === 'AppFarm30LiBaoTeMai';
}

function dailyMarker(env: ActivityExecEnv, key: string, value: string | number | boolean = 1) {
  return {
    has: () => Boolean(env.cache.get(key)),
    mark: () => env.cache.set(key, value, 'tomorrow'),
  };
}

async function runPassportActivity(env: ActivityExecEnv, id: 'Farm30Passport' | 'AppFarm30Passport'): Promise<ActivityStepOutcome> {
  const mine = id === 'AppFarm30Passport';
  const prefix = mine ? 'app_farm_passport_' : 'farm_passport_';
  const marker = dailyMarker(env, 'farm_passport_today');
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    actions: Number(status === 'claimed'),
    claimed: status === 'claimed',
    status,
    detail,
    authExpired,
    cooldown,
  });

  if (!['normal', 'master', 'normal_final', 'master_final'].some((part) => env.rule[prefix + part])) {
    return result('disabled', '通行证领奖开关均已关闭');
  }
  if (mine) {
    const win = env.gamedata?.magicPoolRewards?.mobileGiftWindows?.activityminebattlepass;
    const now = env.nowSeconds();
    if (!win || now < win.start || now > win.end) return result('inactive', '矿山通行证未开放');
  } else if (marker.has()) {
    return result('online', '今日通行证已处理');
  }

  const client = { platform: env.playerClient.platform, version: env.playerClient.version };
  const request = async (path: string, fields: Record<string, number | string>) => {
    await pause(2000);
    return mine
      ? env.cgi.callShark('nc', 'act_ios_passport', { ...fields, appid: '353', ...client }, path === 'query' ? env.queryAttempts : 1)
      : env.cgi.callShark('nc', path, fields, path === 'query' ? env.queryAttempts : 1);
  };
  const stop = (reply: Awaited<ReturnType<typeof request>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.banUntil || reply.freqCooldownUntil) return result('idle', '请求冷却中', false, true);
    return undefined;
  };

  const home = await request('query', { act: mine ? 'index' : '2197001' });
  const homeStop = stop(home);
  if (homeStop) return homeStop;
  const data = home.data as Record<string, unknown> | null;
  if (!mine && data?.ecode == -10) return result('inactive', '通行证未开放');
  if (data?.ecode != 0) return result('error', '读取通行证失败');

  const add = (a: unknown, b: unknown) =>
    typeof a === 'string' || typeof b === 'string' ? String(a) + String(b) : Number(a) + Number(b);
  let experience = add(data.l_old_jy, data.l_new_jy);
  if (!mine && Number(experience) % 600 === 0) experience = add(experience, 1);
  const level = Math.ceil(Number(experience) / 600);

  let fields: Record<string, number | string> | undefined;
  for (const type of [1, 2]) {
    const master = type === 2;
    if (master ? !env.rule[prefix + 'master'] || !data.v_master : !env.rule[prefix + 'normal']) continue;
    const mask = Number(master ? data.l_draw_master : data.l_draw_normal);
    for (let idx = 1; idx <= 10 && idx <= level; idx++) {
      const unclaimed = mine ? Math.floor(mask / 10 ** (idx - 1)) % 10 === 0 : (mask & (1 << (idx - 1))) === 0;
      if (unclaimed) {
        fields = { act: mine ? 'ex' : '2197002', type, id: idx };
        break;
      }
    }
    if (fields) break;
  }

  if (!fields && level >= 10) {
    if (env.rule[prefix + 'normal_final'] && !(Number(data.l_draw_day) & 1)) {
      fields = { act: mine ? 'exd' : '2197004' };
    } else if (env.rule[prefix + 'master_final'] && data.v_master && !(Number(data.l_draw_final) & 1)) {
      fields = { act: mine ? 'exf' : '2197003' };
    }
  }

  if (!fields) {
    if (!mine) marker.mark();
    return result('online', '本轮无可领取通行证奖励');
  }

  const claim = await request('exchange', fields);
  const claimStop = stop(claim);
  if (claimStop) return claimStop;
  if ((claim.data as Record<string, unknown> | null)?.ecode != 0) return result('error', '通行证领取失败');
  return result('claimed', formatReward(claim.data) || '已领取通行证奖励');
}

async function runPastureGridActivity(env: ActivityExecEnv): Promise<ActivityStepOutcome> {
  const marker = dailyMarker(env, 'pasture_jiugongge_signin_today', '1');
  let actions = 0;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    actions,
    claimed: actions > 0,
    status,
    detail,
    authExpired,
    cooldown,
  });
  if (marker.has()) return result('online', '今日九宫格已处理');

  const request = async (path: string, data: Record<string, string | number>) => {
    await pause(2000);
    return env.cgi.callShark('mc', path, data, path === 'cgi_pasture_login_click' ? env.queryAttempts : 1);
  };
  const stop = (reply: Awaited<ReturnType<typeof request>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.freqCooldownUntil || reply.banUntil) return result('idle', '请求冷却中', false, true);
    return undefined;
  };

  const home = await request('cgi_pasture_login_click', {});
  const homeStop = stop(home);
  if (homeStop) return homeStop;
  const data = home.data as { ecode?: unknown; sign_num?: unknown; bonus?: unknown; days: number | string } | null;
  if (data?.ecode != 0) return result('error', '读取九宫格失败');
  if (data.bonus) {
    const gift = await request('cgi_pasture_signin_new', { v: '0', flag: '1', days: data.days });
    const giftStop = stop(gift);
    if (giftStop) return giftStop;
    if ((gift.data as Record<string, unknown> | null)?.ecode == 0) actions++;
  }
  for (let count = Number(data.sign_num); count < 2; count++) {
    if (count === 1) {
      const vip = await env.cgi.callShark('nc', 'cgi_farm_index', { act: 'run' }, env.queryAttempts);
      const vipStop = stop(vip);
      if (vipStop) return vipStop;
      if (!hasYellowDiamond(vip.data)) break;
    }
    const sign = await request('cgi_pasture_signin_new', {
      flag: '2',
      v: '0',
      pid: count === 1 ? 48 : 0,
      yellow: Number(count === 1),
    });
    const signStop = stop(sign);
    if (signStop) return signStop;
    const code = (sign.data as Record<string, unknown> | null)?.ecode;
    if (code != 0) {
      if (code == -50080) marker.mark();
      return result('error', '九宫格签到失败');
    }
    actions++;
  }
  marker.mark();
  return result(actions ? 'claimed' : 'online', '今日九宫格已处理');
}

async function runPastureTreasuryActivity(env: ActivityExecEnv, spec: ActivitySpec): Promise<ActivityStepOutcome> {
  return withPastureTreasury(env.cgi, async () => {
    const rewards: string[] = [];
    const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
      status,
      actions: rewards.length,
      claimed: rewards.length > 0,
      detail: [...rewards, detail].filter(Boolean).join(' / '),
      authExpired,
      cooldown,
    });
    const request = async (fields: Record<string, string | number>) => {
      await pause(2000);
      return env.cgi.callShark(
        spec.realm,
        spec.queryPath,
        fields,
        fields.act === 'a22index' || fields.act === 'a17index' ? env.queryAttempts : 1,
      );
    };
    const stop = (reply: Awaited<ReturnType<typeof request>>) => {
      if (reply.authExpired) return result('error', '登录态失效', true);
      if (reply.banUntil || reply.freqCooldownUntil) return result('idle', '请求冷却中', false, true);
      if ((reply.data as Record<string, unknown> | null)?.ecode != 0) {
        return result('error', reply.message || '精灵宝库请求失败');
      }
      return undefined;
    };
    for (const prefix of ['a22', 'a17']) {
      const home = await request({ act: `${prefix}index` });
      const homeStop = stop(home);
      if (homeStop) return homeStop;
      if ((home.data as Record<string, unknown>).free) continue;
      const draw = await request({ act: `${prefix}draw`, type: 1, opt: 1 });
      const drawStop = stop(draw);
      if (drawStop) return drawStop;
      rewards.push(`免费抽取一次奇幻商店获得奖励，获得[${(draw.data as Record<string, unknown>).s}]`);
    }
    return result(rewards.length ? 'claimed' : 'online', rewards.length ? '' : '本轮无免费抽取');
  });
}

async function runPastureMonthlyCardActivity(env: ActivityExecEnv): Promise<ActivityStepOutcome> {
  let actions = 0;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    status,
    detail,
    actions,
    claimed: actions > 0,
    authExpired,
    cooldown,
  });
  const request = async (path: string, fields: Record<string, string | number>) => {
    await pause(2000);
    return env.cgi.callShark('nc', path, fields, path === 'query' ? env.queryAttempts : 1);
  };
  const check = (reply: Awaited<ReturnType<typeof request>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.banUntil || reply.freqCooldownUntil) return result('idle', '当前请求冷却中', false, true);
    if ((reply.data as Record<string, unknown> | null)?.ecode != 0) return result('error', '表演体力月卡请求失败');
    return undefined;
  };
  const home = await request('query', { act: '2210001' });
  const err = check(home);
  if (err) return err;
  const data = home.data as Record<string, unknown>;
  const rewards: string[] = [];
  for (const [index, tier] of ['l', 'h'].entries()) {
    if (!(Number(data[`l_${tier}days`]) > 0) || data[`l_${tier}limit`] != 0) continue;
    const claim = await request('exchange', { act: '2210002', type: index + 1 });
    const interrupted = check(claim);
    if (interrupted) return interrupted;
    actions++;
    rewards.push(formatReward(claim.data) || (index === 0 ? '普通月卡' : '高级月卡'));
  }
  return result(actions ? 'claimed' : 'online', rewards.join('、') || '本轮无可领取月卡');
}

async function runPastureVipDayGiftActivity(env: ActivityExecEnv): Promise<ActivityStepOutcome> {
  let actions = 0;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    status,
    detail,
    actions,
    claimed: actions > 0,
    authExpired,
    cooldown,
  });
  const request = async (act: string) => {
    await pause(2000);
    return env.cgi.callShark('mc', 'cgi_pasture_vip', { act }, act === 'index' ? env.queryAttempts : 1);
  };
  const stop = (reply: Awaited<ReturnType<typeof request>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.banUntil || reply.freqCooldownUntil) return result('idle', '活动请求冷却中', false, true);
    return undefined;
  };
  const home = await request('index');
  const homeStop = stop(home);
  if (homeStop) return homeStop;
  const data = home.data as Record<string, unknown> | null;
  if (!data || data.ecode != 0) return result('error', '查询牧场 VIP 日礼失败');
  if (!data.daygift_num) {
    const daily = await request('daygift');
    const interrupted = stop(daily);
    if (interrupted) return interrupted;
    if ((daily.data as Record<string, unknown> | null)?.ecode == 0) actions++;
  }
  const marker = dailyMarker(env, 'pasture_vipGiftMCActivity_today', true);
  if (data.vip_s == 1 && !marker.has()) {
    const privilege = await request('get');
    const interrupted = stop(privilege);
    if (interrupted) return interrupted;
    if ((privilege.data as Record<string, unknown> | null)?.ecode == 0) actions++;
    marker.mark();
  }
  return result(actions ? 'claimed' : 'online', actions ? `领取牧场 VIP 礼包 ${actions} 份` : '牧场 VIP 日礼已检查');
}

async function runSigninOrGiftActivity(env: ActivityExecEnv, spec: ActivitySpec): Promise<ActivityStepOutcome> {
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    status,
    detail,
    authExpired,
    cooldown,
    actions: status === 'claimed' ? 1 : 0,
    claimed: status === 'claimed',
  });
  const stop = (reply: Awaited<ReturnType<ActivityExecEnv['cgi']['callShark']>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.freqCooldownUntil || reply.banUntil) return result('idle', '活动请求冷却中', false, true);
    return undefined;
  };
  const now = env.nowSeconds();

  if (spec.id === 'PastureYellowGift') {
    const home = await env.cgi.callShark('nc', 'cgi_farm_index', { act: 'run' }, env.queryAttempts);
    const interrupted = stop(home);
    if (interrupted) return interrupted;
    if (!hasYellowDiamond(home.data)) return result('disabled', '未开通黄钻');
    const marker = dailyMarker(env, 'pasture_yellow_gift', '1');
    if (marker.has()) return result('online', '今日已处理');
    await pause(2000);
    const claim = await env.cgi.callShark('mc', 'cgi_accept_gift', {});
    const stopped = stop(claim);
    if (stopped) return stopped;
    const code = integer((claim.data as Record<string, unknown> | null)?.ecode);
    if (code === 0 || code === -30001 || code === -11018) marker.mark();
    return code === 0 ? result('claimed', '已领取牧场黄钻礼包') : result('error', '牧场黄钻礼包领取失败');
  }

  if (spec.id === 'Farm30YellowGift') {
    const marker = dailyMarker(env, 'farm_yellow_gift', 1);
    if (marker.has()) return result('inactive', '今日已处理');
    await pause(2000);
    const reply = await env.cgi.callShark(spec.realm, spec.queryPath, spec.queryParams);
    const interrupted = stop(reply);
    if (interrupted) return interrupted;
    const code = integer((reply.data as Record<string, unknown> | null)?.ecode);
    if (code !== 0 && code !== -30001 && code !== -11018) return result('error', '黄钻礼包领取失败');
    marker.mark();
    return code === 0 ? result('claimed', '已领取黄钻日礼') : result('online', '今日已处理');
  }

  const seven = spec.id === 'Farm7QianDao';
  const win = env.gamedata?.magicPoolRewards?.[seven ? 'sevenDaySignin' : 'fourteenDaySignin'];
  if (!win || now < win.start || now > win.end) return result('inactive', `${spec.name}未开放`);
  const client = { appid: '353', platform: env.playerClient.platform, version: env.playerClient.version };
  await pause(2000);
  const home = await env.cgi.callShark('nc', 'query', { act: seven ? '2318001' : '2319001', ...client }, env.queryAttempts);
  const interrupted = stop(home);
  if (interrupted) return interrupted;
  const data = home.data as Record<string, unknown> | null;
  if (seven) {
    if (data?.ecode !== 0) return result('error', '七日签到状态读取失败');
    const day = data.day;
    if (typeof day !== 'string' && typeof day !== 'number') return result('error', '回包缺少签到天数');
    const marker = dailyMarker(env, `farm_sevenqiandao_${day}`, true);
    if (marker.has()) return result('online', '今日已处理该签到档位');
    await pause(2000);
    const draw = await env.cgi.callShark('nc', 'exchange', { act: '2318002', id: day, ...client });
    const stopped = stop(draw);
    if (stopped) return stopped;
    marker.mark();
    const code = (draw.data as Record<string, unknown> | null)?.ecode;
    if (code == 4) return result('online', '今日奖励已处理');
    return code === 0 ? result('claimed', '已领取七日签到奖励') : result('error', '七日签到领取失败');
  }

  if (data?.ecode !== 0 || (typeof data.reward !== 'number' && typeof data.reward !== 'string')) {
    return result('error', '十四日签到状态读取失败');
  }
  const bits = typeof data.reward === 'number' ? data.reward.toString(2) : data.reward;
  const day = data.day;
  if (bits.at(-14) === '1') return result('online', '已领取第十四日奖励');
  if (typeof day !== 'string' && typeof day !== 'number') return result('error', '回包缺少签到天数');
  const bit = bits[bits.length - Number(day)];
  if (bit && bit !== '0') return result('online', '今日已签到');
  await pause(2000);
  const draw = await env.cgi.callShark('nc', 'exchange', { act: '2319002', id: day, ...client });
  const drawStop = stop(draw);
  if (drawStop) return drawStop;
  const code = (draw.data as Record<string, unknown> | null)?.ecode;
  if (code === 4 || code === '4') return result('online', '今日奖励已处理');
  return code === 0 ? result('claimed', '已领取十四日签到奖励') : result('error', '十四日签到领取失败');
}

async function runDatedActivity(env: ActivityExecEnv, spec: ActivitySpec): Promise<ActivityStepOutcome> {
  const furnace = spec.id === 'AppFarmJingDing';
  const win = furnace ? env.gamedata?.magicPoolRewards?.mineFurnaceEvent : env.gamedata?.magicPoolRewards?.backGift;
  const now = env.nowSeconds();
  let actions = 0;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    actions,
    claimed: actions > 0,
    status,
    detail,
    authExpired,
    cooldown,
  });
  if (!win || now < win.start || now > win.end) return result('inactive', '活动未开放');

  const stop = (reply: Awaited<ReturnType<ActivityExecEnv['cgi']['callShark']>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.freqCooldownUntil || reply.banUntil) return result('idle', '当前请求冷却中', false, true);
    return undefined;
  };
  await pause(2000);
  const client = { platform: env.playerClient.platform, version: env.playerClient.version };
  const queryParams = spec.playerFields === 'both' ? { ...spec.queryParams, ...client } : spec.queryParams;
  const home = await env.cgi.callShark(spec.realm, spec.queryPath, queryParams, env.queryAttempts);
  const homeStop = stop(home);
  if (homeStop) return homeStop;
  const data = home.data as Record<string, unknown> | null;
  if (!data || integer(data.ecode) !== 0) return result('error', '活动状态查询失败');

  if (!furnace) {
    if (integer(data.rewardst) === 1) return result('online', '礼包已领取');
    await pause(2000);
    const draw = await env.cgi.callShark('nc', 'exchange', { act: '2292002' });
    const drawStop = stop(draw);
    if (drawStop) return drawStop;
    if (!(draw.data as Record<string, unknown> | null)?.pkg) return result('error', '未返回礼包');
    actions++;
    return result('claimed', formatReward(draw.data) || '已领取感恩回馈礼包');
  }

  let points = integer(data.d_lingqi);
  if (points === undefined) return result('error', '回包缺少精气数');
  if (points >= 3000) return result('online', '已达到 3000 精气');
  if (!Array.isArray(data.equipRep)) return result('error', '回包缺少钥匙库存');
  for (const [key, act, perKey] of [[5, 'miyin', 20], [4, 'qing_tong', 3]] as const) {
    let keys = integer(data.equipRep.find((item: any) => integer(item?.id) === key)?.num) ?? 0;
    while (keys > 0 && points < 3000) {
      const count = keys >= 10 ? 10 : 1;
      const use = await env.cgi.callShark('nc', 'cgi_equip_mine', {
        act,
        id: count === 10 ? 2 : 1,
        resolve: '2_3',
        appid: '353',
        ...client,
      });
      const useStop = stop(use);
      if (useStop) return useStop;
      if (integer((use.data as Record<string, unknown> | null)?.ecode) !== 0) return result('error', '熔炉请求失败');
      actions++;
      points += count * perKey;
      keys -= count;
    }
  }
  return result(actions ? 'claimed' : 'online', `当前精气 ${points}，${points >= 3000 ? '达到目标' : '钥匙已用完'}`);
}

const pendingMonthlySignins = new WeakMap<object, Map<string, Promise<ActivityStepOutcome>>>();

function runMonthlySigninActivity(env: ActivityExecEnv, farm: boolean): Promise<ActivityStepOutcome> {
  let pending = pendingMonthlySignins.get(env.cgi);
  if (!pending) {
    pending = new Map();
    pendingMonthlySignins.set(env.cgi, pending);
  }
  const key = JSON.stringify([env.accountId, env.qq, env.uid, farm]);
  const active = pending.get(key);
  if (active) return active;
  const round = monthlySigninRound(env, farm).finally(() => pending!.delete(key));
  pending.set(key, round);
  return round;
}

async function monthlySigninRound(env: ActivityExecEnv, farm: boolean): Promise<ActivityStepOutcome> {
  const hostKey = farm ? 'farm_month_signin_today' : 'pasture_month_signin_today';
  const marker = dailyMarker(env, hostKey, farm ? 1 : '1');
  let actions = 0;
  const notes: string[] = [];
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    actions,
    claimed: actions > 0,
    status,
    authExpired,
    cooldown,
    detail: [...notes, detail].filter(Boolean).join(' / '),
  });
  if (marker.has()) return result('online', '今日签到已处理');

  const prefix = farm ? 'cgi_farm_month_signin_' : 'cgi_pasture_month_signin_';
  const request = async (step: string, data: Record<string, string | number>) => {
    await pause(2000);
    return env.cgi.callShark('nc', prefix + step, data, step === 'home' ? env.queryAttempts : 1);
  };
  const stop = (r: Awaited<ReturnType<typeof request>>) => {
    if (r.authExpired) return result('error', '登录态失效', true);
    if (r.freqCooldownUntil || r.banUntil) return result('idle', '当前请求冷却中', false, true);
    return undefined;
  };
  const home = await request('home', farm ? {} : { act: '2064001' });
  const homeStop = stop(home);
  if (homeStop) return homeStop;
  let data = home.data as Record<string, unknown> | null;
  if (farm && integer(data?.ecode) === -10) return result('inactive', '本期未开放');
  if (!data || integer(data.ecode) !== 0) return result('error', '读取签到状态失败');

  if (!data.today_signin) {
    const sign = await request('day', farm ? { isbu: '0' } : { act: '2064002', isbu: '0' });
    const signStop = stop(sign);
    if (signStop) return signStop;
    const reply = sign.data as Record<string, unknown> | null;
    if (integer(reply?.ecode) === -102) {
      if (farm) {
        marker.mark();
        return result('online', '今日已签');
      }
    } else {
      if (!reply || integer(reply.ecode) !== 0) return result('error', '签到失败');
      actions++;
      notes.push('日签成功');
      if (farm) data = reply;
    }
  }

  const first = integer(data.signin_can_draw_id);
  const days = integer(data.month_days);
  if (first !== undefined && first >= (farm ? 1 : 0) && days !== undefined) {
    for (let id = first; id < SIGN_IN_DAYS.length && days >= SIGN_IN_DAYS[id]; id++) {
      const draw = await request('draw', { act: '2064003', id: farm ? id : String(id) });
      const drawStop = stop(draw);
      if (drawStop) return drawStop;
      if (integer((draw.data as Record<string, unknown> | null)?.ecode) !== 0) {
        return result('error', '累计签到领奖失败');
      }
      actions++;
      notes.push(`累签${SIGN_IN_DAYS[id]}天`);
    }
  }
  if (!farm) marker.mark();
  return result(actions ? 'claimed' : 'online', actions ? '' : '今日已签');
}

async function runClientGiftsActivity(env: ActivityExecEnv, spec: ActivitySpec): Promise<ActivityStepOutcome> {
  let actions = 0;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    status,
    detail,
    actions,
    claimed: actions > 0,
    authExpired,
    cooldown,
  });
  const interrupted = (reply: Awaited<ReturnType<ActivityExecEnv['cgi']['callShark']>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.banUntil || reply.freqCooldownUntil) return result('idle', '当前请求冷却中', false, true);
    return undefined;
  };
  const farm = spec.id === 'Farm30WeiDuanGift';
  const mobile = spec.mobileGift;
  const client: Record<string, string | number> = {};
  if (mobile) {
    const win = env.gamedata?.magicPoolRewards?.mobileGiftWindows?.[mobile];
    const now = env.nowSeconds();
    if (!win || now < win.start || now > win.end) return result('inactive', '礼包活动未开放');
    Object.assign(client, { appid: '353', platform: env.playerClient.platform, version: env.playerClient.version });
  }
  await pause(2000);
  const home = await env.cgi.callShark(
    'nc',
    spec.queryPath,
    mobile ? { ...spec.queryParams, ...client } : { act: farm ? '2235001' : '2152001' },
    env.queryAttempts,
  );
  const stop = interrupted(home);
  if (stop) return stop;
  const data = home.data as Record<string, unknown> | null;
  if (farm && Number(data?.ecode) === -10) return result('inactive', '农场微端周礼包未开放');
  if (data?.ecode == null || Number(data.ecode) !== 0) return result('error', '读取礼包失败');

  const gifts =
    mobile === 'activityweekgift'
      ? [['l', 'weekgift_get']]
      : mobile
        ? [['limit', 'get'], ['limit_ex', 'comget']]
        : farm
          ? [['l_week_gift', '2']]
          : [['l_limit', '1'], ['l_week', '2']];

  for (const [flag, id] of gifts) {
    if (data[flag] || (mobile === 'activityjrlbact' && id === 'get' && !data.limit_pk)) continue;
    await pause(2000);
    const claim = await env.cgi.callShark(
      'nc',
      mobile ? spec.queryPath : 'exchange',
      mobile ? { act: id, ...client } : { act: farm ? '2235002' : '2152002', id },
    );
    const claimStop = interrupted(claim);
    if (claimStop) return claimStop;
    const code = (claim.data as Record<string, unknown> | null)?.ecode;
    if (code == null || Number(code) !== 0) return result('error', '礼包领取失败');
    actions++;
  }
  return result(actions ? 'claimed' : 'online', actions ? `已领取${spec.name}` : `${spec.name}已处理`);
}

async function runDailyActivityReward(env: ActivityExecEnv, spec: ActivitySpec): Promise<ActivityStepOutcome> {
  const guard = spec.id === 'Farm30ShouWeiJinJie';
  const period = () => (guard ? env.gamedata?.magicPoolRewards?.gold : env.gamedata?.magicPoolRewards?.mobileGiftWindows?.activityqeflg);
  const win = period();
  const now = env.nowSeconds();
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    status,
    detail,
    actions: Number(status === 'claimed'),
    claimed: status === 'claimed',
    authExpired,
    cooldown,
  });
  if (!win || now < win.start || now > win.end) return result('inactive', `${spec.name}未开放`);
  const marker = dailyMarker(env, guard ? 'shou_wei_get_reward_today' : 'app_farm_fanligou_today', 1);
  if (!guard && marker.has()) return result('online', '今日返利购已签');

  const legacyScope = Boolean(env.rule._legacyReplayScope);
  const client = { platform: env.playerClient.platform, version: env.playerClient.version };
  const request = async (path: string, fields: Record<string, number | string>) => {
    await pause(2000);
    return env.cgi.callShark('nc', path, fields, fields.act === 'index' || String(fields.act) === '2101001' ? env.queryAttempts : 1);
  };
  const interrupted = (reply: Awaited<ReturnType<typeof request>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.freqCooldownUntil || reply.banUntil) return result('idle', '当前请求冷却中', false, true);
    return undefined;
  };
  const qFields: Record<string, number | string> = guard ? { act: legacyScope ? '2101001' : 2101001 } : { ...spec.queryParams, ...client };
  const home = await request(spec.queryPath, qFields);
  const homeStop = interrupted(home);
  if (homeStop) return homeStop;
  if ((home.data as Record<string, unknown> | null)?.ecode != 0) return result('error', `查询${spec.name}失败`);
  if (guard && !period()) return result('error', '缺少守卫进阶活动配置');
  if (guard && (marker.has() || (!legacyScope && hasMagicGoldDailyClaim(env.qq, now, env.uid)))) return result('online', '今日封神气韵已处理');
  const cFields: Record<string, number | string> = guard ? { act: legacyScope ? '2101010' : 2101010 } : { ...spec.claimParams!, ...client };
  const claim = await request(spec.claimPath!, cFields);
  const claimStop = interrupted(claim);
  if (claimStop) return claimStop;
  const data = claim.data as Record<string, unknown> | null;
  const alreadyClaimed = data?.ecode == (guard ? -10 : -12);
  if (!alreadyClaimed && data?.ecode != 0) return result('error', `${spec.name}领取失败`);
  marker.mark();
  if (guard && !legacyScope) recordMagicGoldDailyClaim(env.qq, now, env.uid);
  return alreadyClaimed ? result('online', '今日奖励已处理') : result('claimed', formatReward(data) || `已领取${spec.name}奖励`);
}

async function runFarmProgressGift(env: ActivityExecEnv, spec: ActivitySpec): Promise<ActivityStepOutcome> {
  const card = spec.id === 'Farm30JingZuanYueKa';
  const monthly = spec.id === 'Farm30YueDuLiBao';
  const pastureGift = spec.id === 'PastureBuChangGift';
  const vipDaily = spec.id === 'Farm30VipDayGift';
  const vipGift = spec.id === 'Farm30VipGift';
  const win = env.gamedata?.magicPoolRewards?.[
    pastureGift ? 'pasturePublicGift' : card ? 'crystalMonthlyCard' : vipGift ? 'farmVipGift' : monthly ? 'farmMonthlyGift' : 'farmLevelGift'
  ];
  const now = env.nowSeconds();
  let actions = 0;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    status,
    detail,
    actions,
    claimed: actions > 0,
    authExpired,
    cooldown,
  });
  if ((vipDaily || vipGift) && now >= env.farmVipExpiresAt()) return result('inactive', '农场 VIP 已过期');
  if (!vipDaily && (!win || now < win.start || now > win.end)) return result('inactive', `${spec.name}未开放`);
  if (vipGift && env.cache.get('farm_vip_gift_today')) return result('online', '今日 VIP 积分礼已处理');

  const stop = (reply: Awaited<ReturnType<ActivityExecEnv['cgi']['callShark']>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.banUntil || reply.freqCooldownUntil) return result('idle', '当前请求冷却中', false, true);
    return undefined;
  };
  await pause(2000);
  const client = { platform: env.playerClient.platform, version: env.playerClient.version };
  const home = await env.cgi.callShark(
    'nc',
    'query',
    card ? { ...spec.queryParams, ...client } : { act: String(spec.queryParams.act) },
    env.queryAttempts,
  );
  const interrupted = stop(home);
  if (interrupted) return interrupted;
  const data = home.data as Record<string, unknown> | null;
  if (!data || data.ecode != 0) return result('error', `查询${spec.name}失败`);

  if (card) {
    const claimedAt = Number(data.l_limit_ts);
    const current = env.nowSeconds();
    const today = beijingDayStart(claimedAt) === beijingDayStart(current);
    if (Number(data.vt2053) <= 0 || today || Number(data.l_limit) >= 31) return result('online', '当前无可领取晶钻');
    await pause(2000);
    const claim = await env.cgi.callShark('nc', 'exchange', { ...spec.claimParams!, ...client });
    const stopped = stop(claim);
    if (stopped) return stopped;
    const reward = claim.data as Record<string, unknown> | null;
    if (reward?.ecode != 0) return result('error', '领取晶钻月卡失败');
    actions++;
    return result('claimed', `获得[晶钻x${reward.add}]`);
  }
  if (vipGift) {
    if (!data.isvip) return result('online', '当前无 VIP 礼包');
    let current = data;
    for (const id of ['1', '2']) {
      if (id === '1' ? current.vipgift : !current.isopen || current.openvipgift) continue;
      await pause(2000);
      const claim = await env.cgi.callShark('nc', 'exchange', { act: '2154002', id });
      const stopped = stop(claim);
      if (stopped) return stopped;
      const updated = claim.data as Record<string, unknown> | null;
      if (!updated || updated.ecode != 0) return result('error', '领取 VIP 礼包失败');
      actions++;
      current = updated;
    }
    return result(actions ? 'claimed' : 'online', actions ? '已领取 VIP 礼包' : '当前无可领取礼包');
  }
  if (vipDaily) {
    let firstClaimed = Boolean(data.gift1);
    let secondClaimed = Boolean(data.gift2);
    for (let attempt = 0; attempt < 2; attempt++) {
      if (firstClaimed && (Number(data.leftdays) <= 0 || secondClaimed)) break;
      const id = firstClaimed ? 2 : 1;
      await pause(2000);
      const claim = await env.cgi.callShark('nc', 'exchange', { act: '2273002', id });
      const stopped = stop(claim);
      if (stopped) return stopped;
      if ((claim.data as Record<string, unknown> | null)?.ecode != 0) return result('error', '领取 VIP 每日礼包失败');
      actions++;
      if (id === 1) firstClaimed = true;
      else secondClaimed = true;
    }
    return result(actions ? 'claimed' : 'online', actions ? '已领取 VIP 每日礼包' : '当前无可领取礼包');
  }
  if (monthly || pastureGift) {
    if (data[pastureGift ? 'l_limit' : 'l_gift']) return result('online', `${spec.name}已领取`);
    await pause(2000);
    const claim = await env.cgi.callShark('nc', 'exchange', { act: String(spec.claimParams!.act) });
    const stopped = stop(claim);
    if (stopped) return stopped;
    if ((claim.data as Record<string, unknown> | null)?.ecode != 0) return result('error', `领取${spec.name}失败`);
    actions++;
    return result('claimed', `已领取${spec.name}`);
  }

  let received = data.get_bit;
  if (typeof received !== 'number' && typeof received !== 'string') return result('error', '缺少已领奖档位');
  for (let counter = 0; counter <= 10 && Number(received) < 10; counter++) {
    const id: string | number = typeof received === 'string' ? `${received}1` : Number(received) + 1;
    if (env.farmLevel() < Number(id) * 10) break;
    await pause(2000);
    const claim = await env.cgi.callShark('nc', 'exchange', { act: '2254002', id });
    const stopped = stop(claim);
    if (stopped) return stopped;
    if ((claim.data as Record<string, unknown> | null)?.ecode != 0) return result('error', '领取等级礼包失败');
    actions++;
    received = Number(received) + 1;
  }
  return result(actions ? 'claimed' : 'online', actions ? '已领取等级礼包' : '当前无可领取档位');
}

async function runCompensationGifts(env: ActivityExecEnv, spec: ActivitySpec): Promise<ActivityStepOutcome> {
  const config = env.gamedata?.magicPoolRewards?.compensationGifts?.[spec.id];
  const now = env.nowSeconds();
  const second = spec.id === 'Farm30BuChangGift2';
  let actions = 0;
  const rewards: string[] = [];
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    status,
    detail: [...rewards, detail].filter(Boolean).join(' / '),
    actions,
    claimed: actions > 0,
    authExpired,
    cooldown,
  });
  if (!config || now < config.start || now > config.end) return result('inactive', '补偿礼包未开放');
  const marker = second ? dailyMarker(env, 'farm_buchang_gift2_today', 1) : undefined;
  if (marker?.has()) return result('online', '今日已处理');
  const stop = (reply: Awaited<ReturnType<ActivityExecEnv['cgi']['callShark']>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.banUntil || reply.freqCooldownUntil) return result('idle', '当前请求冷却中', false, true);
    return undefined;
  };
  await pause(2000);
  const home = await env.cgi.callShark('nc', 'query', { act: second ? '2214001' : '2040001' }, env.queryAttempts);
  const homeStop = stop(home);
  if (homeStop) return homeStop;
  const data = home.data as Record<string, unknown> | null;
  if (!data || integer(data.ecode) !== 0) return result('error', '查询补偿礼包失败');
  let mask = Number(data.l_limit);
  for (const id of config.ids) {
    if (mask & (1 << (id - 1))) continue;
    await pause(2000);
    const claim = await env.cgi.callShark('nc', 'exchange', { act: second ? '2214002' : '2040002', id });
    const claimStop = stop(claim);
    if (claimStop) return claimStop;
    const body = claim.data as Record<string, unknown> | null;
    const code = integer(body?.ecode);
    if (second && code === -101) return result(actions ? 'claimed' : 'online', '本轮结束');
    if (!body || code !== 0) return result('error', '补偿礼包领取失败');
    mask = Number(body.l_limit);
    rewards.push(formatReward(body));
    actions++;
  }
  marker?.mark();
  return result(actions ? 'claimed' : 'online', actions ? '' : '当前无可领礼包');
}

async function runReplacementGifts(env: ActivityExecEnv, spec: ActivitySpec): Promise<ActivityStepOutcome> {
  const fish = spec.id === 'Farm30BuyuBuLing';
  const config = env.gamedata?.magicPoolRewards?.replacementGifts;
  const now = env.nowSeconds();
  let actions = 0;
  const notes: string[] = [];
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    status,
    detail: [...notes, detail].filter(Boolean).join(' / '),
    actions,
    claimed: actions > 0,
    authExpired,
    cooldown,
  });
  if (!fish && (!config || now < config.start || now > config.end)) return result('inactive', '补领活动未开放');
  const request = async (data: Record<string, string | number>) => {
    await pause(2000);
    return env.cgi.callShark('nc', 'cgi_farm_buling', data, data.act === 'fishIdx' || data.act === 'index' ? env.queryAttempts : 1);
  };
  const interrupted = (r: Awaited<ReturnType<typeof request>>) => {
    if (r.authExpired) return result('error', '登录态失效', true);
    if (r.freqCooldownUntil || r.banUntil) return result('idle', '当前请求冷却中', false, true);
    return undefined;
  };
  const home = await request(spec.queryParams);
  const stopped = interrupted(home);
  if (stopped) return stopped;
  const data = home.data as Record<string, unknown> | null;
  if (!data || integer(data.ecode) !== 0) return result('error', '读取补领状态失败');

  if (fish) {
    if (data.isget) return result('online', '今日已领取');
    if (!Array.isArray(data.pkg)) return result('error', '缺少捕鱼补偿列表');
    if (!data.pkg.length) return result('online', '当前无捕鱼补偿');
    const claim = await request({ act: 'getGift', platform: env.playerClient.platform });
    const stop = interrupted(claim);
    if (stop) return stop;
    if (integer((claim.data as Record<string, unknown> | null)?.ecode) !== 0) return result('error', '领取捕鱼补偿失败');
    actions++;
    return result('claimed', formatReward(claim.data) || '已领取捕鱼补偿');
  }
  if (!Array.isArray(data.gift)) return result('error', '缺少奖励补领列表');
  for (const group of data.gift) {
    for (const [id, list] of Object.entries((group ?? {}) as Record<string, unknown>)) {
      if (!Array.isArray(list)) return result('error', '奖励列表格式异常');
      if (!list.length) continue;
      const item = config?.items[Number(id) - 1];
      if (!item) return result('error', `缺少奖励配置 ${id}`);
      const claim = await request({ act: 'get', id, platform: env.playerClient.platform });
      const stop = interrupted(claim);
      if (stop) return stop;
      const code = integer((claim.data as Record<string, unknown> | null)?.ecode);
      if (code === -102) continue;
      if (code !== 0) return result('error', '奖励补领失败');
      actions++;
      notes.push(`${item.name}${item.desc} ${formatReward(claim.data)}`);
    }
  }
  return result(actions ? 'claimed' : 'online', actions ? '' : '当前无可补领奖励');
}

async function runFerrisWheel(env: ActivityExecEnv, spec: ActivitySpec): Promise<ActivityStepOutcome> {
  await pause(2000);
  const qParams = { ...spec.queryParams, version: env.playerClient.version };
  let reply = await env.cgi.callShark(spec.realm, spec.queryPath, qParams, env.queryAttempts);
  let data = reply.data as { ecode?: unknown; free_num?: unknown; gift?: unknown } | null;
  let drew = false;
  if (!reply.authExpired && !reply.freqCooldownUntil && !reply.banUntil && data?.ecode == 0 && data.free_num) {
    await pause(2000);
    reply = await env.cgi.callShark(spec.realm, spec.claimPath!, { ...spec.claimParams!, version: env.playerClient.version });
    data = reply.data as typeof data;
    drew = true;
  }
  const cooldown = Boolean(reply.freqCooldownUntil || reply.banUntil);
  if (reply.authExpired || cooldown || data?.ecode != 0) {
    return {
      actions: 0,
      claimed: false,
      status: cooldown ? 'idle' : 'error',
      detail: reply.message || '摩天轮请求失败',
      authExpired: reply.authExpired,
      cooldown,
    };
  }
  return {
    actions: Number(drew),
    claimed: drew,
    status: drew ? 'claimed' : 'online',
    detail: drew ? formatReward({ pkg: data.gift }) || '已转动摩天轮' : '本轮无免费次数',
  };
}

async function runNewYearMiner(env: ActivityExecEnv, spec: ActivitySpec): Promise<ActivityStepOutcome> {
  const win = env.gamedata?.magicPoolRewards?.mobileGiftWindows?.activitybabytigger;
  const now = env.nowSeconds();
  let actions = 0;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    status,
    detail,
    actions,
    claimed: actions > 0,
    authExpired,
    cooldown,
  });
  if (!win || now < win.start || now > win.end) return result('inactive', '新年矿工未开放');
  const client = { platform: env.playerClient.platform, version: env.playerClient.version };
  const request = async (act: string, id?: number) => {
    await pause(2000);
    return env.cgi.callShark(
      spec.realm,
      spec.queryPath,
      { act, ...(id === undefined ? {} : { id }), appid: '353', ...client },
      act === 'index' ? env.queryAttempts : 1,
    );
  };
  const stop = (reply: Awaited<ReturnType<typeof request>>) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.freqCooldownUntil || reply.banUntil) return result('idle', '当前请求冷却中', false, true);
    if (!reply.data || typeof reply.data !== 'object') return result('error', '新年矿工回包缺失');
    return undefined;
  };
  const home = await request('index');
  const interrupted = stop(home);
  if (interrupted) return interrupted;
  const data = home.data as Record<string, unknown>;
  if (data.ecode != 0) return result('error', '查询新年矿工失败');
  let lights = data.l_light;
  const isLights = (value: unknown): value is string | unknown[] => typeof value === 'string' || Array.isArray(value);
  if (!isLights(lights)) return result('error', '缺少点亮记录');
  if (Number(data.l_light_num) <= 2 && Array.from(lights).filter((ch) => ch == '1').length < 28) {
    const light = await request('light', 0);
    const halted = stop(light);
    if (halted) return halted;
    const response = light.data as Record<string, unknown>;
    if (response.ecode == 0) {
      actions++;
      lights = response.l_light;
    }
  }
  const collectMilestones = Boolean(env.rule.app_farm_xinniankuanggong_get ?? env.options.actMineXinnianGet);
  const collectSeasonal = Boolean(env.rule.app_farm_xinniankuanggong_time_get ?? env.options.actMineXinnianTimeGet);
  const marker = dailyMarker(env, 'app_farm_xinniankuanggong_today_get', 1);
  let exchanged = data.l_exchange;
  for (const seasonal of [false, true]) {
    if (seasonal ? !collectSeasonal || marker.has() : !collectMilestones) continue;
    for (const id of seasonal ? [6, 7, 8] : [1, 2, 3, 4]) {
      if (!seasonal) {
        if (!isLights(lights)) return result('error', '缺少点亮记录');
        if (lights.length < id * 7) break;
      }
      if (typeof exchanged !== 'number' && typeof exchanged !== 'string') return result('error', '缺少礼包领取记录');
      if (String(exchanged).at(-id) === '1') continue;
      const gift = await request('exchange', id);
      const halted = stop(gift);
      if (halted) return halted;
      const response = gift.data as Record<string, unknown>;
      if (response.ecode != 0 && !(seasonal && response.ecode == -14)) return result('error', '领取新年矿工礼包失败');
      if (seasonal) marker.mark();
      if (response.ecode == 0) {
        actions++;
        const increment = 10 ** (id - 1);
        exchanged = typeof exchanged === 'string' ? exchanged + String(increment) : exchanged + increment;
      }
    }
  }
  return result(actions ? 'claimed' : 'online', actions ? '新年矿工奖励已领取' : '新年矿工已处理');
}

async function runMinerLogin(env: ActivityExecEnv, spec: ActivitySpec): Promise<ActivityStepOutcome> {
  const win = env.gamedata?.magicPoolRewards?.mobileGiftWindows?.activitybsxr;
  const clock = env.nowSeconds;
  let actions = 0;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    status,
    detail,
    actions,
    claimed: actions > 0,
    authExpired,
    cooldown,
  });
  const now = clock();
  if (!win || now < win.start || now > win.end) return result('inactive', '矿工合成未开放');
  const client = { platform: env.playerClient.platform, version: env.playerClient.version };
  const request = async (act: string) => {
    await pause(2000);
    return env.cgi.callShark(spec.realm, spec.queryPath, { act, appid: '353', ...client }, act === 'index' ? env.queryAttempts : 1);
  };
  const check = (reply: Awaited<ReturnType<typeof request>>, finalGift = false) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.freqCooldownUntil || reply.banUntil) return result('idle', '当前请求冷却中', false, true);
    const code = (reply.data as Record<string, unknown> | null)?.ecode;
    if (finalGift && code == -12) return result(actions ? 'claimed' : 'online', '累计礼包已领取');
    if (code != 0) return result('error', reply.message || '矿工合成请求失败');
    return undefined;
  };
  const home = await request('index');
  const stopped = check(home);
  if (stopped) return stopped;
  let progress = home.data as Record<string, unknown>;
  if (beijingDayStart(Number(progress.l_login_ts)) !== beijingDayStart(clock())) {
    const sign = await request('sign');
    const failed = check(sign);
    if (failed) return failed;
    actions++;
    progress = sign.data as Record<string, unknown>;
  }
  if (Number(progress.l_login) >= 7) {
    const gift = await request('getlogingift');
    const failed = check(gift, true);
    if (failed) return failed;
    actions++;
  }
  return result(actions ? 'claimed' : 'online', actions ? '矿工合成奖励已领取' : '今日已签到');
}

async function runMineGift(env: ActivityExecEnv, spec: ActivitySpec): Promise<ActivityStepOutcome> {
  const prayer = spec.id === 'AppFarm30QiRiQiYuanLi';
  const letter = spec.id === 'AppFarmNewYear';
  const clock = env.nowSeconds;
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    status,
    detail,
    actions: Number(status === 'claimed'),
    claimed: status === 'claimed',
    authExpired,
    cooldown,
  });
  if (prayer || letter) {
    const win = env.gamedata?.magicPoolRewards?.mobileGiftWindows?.[letter ? 'activitynewyearletter' : 'activityqiyuanjuan'];
    const now = clock();
    if (!win || now < win.start || now > win.end) return result('inactive', `${spec.name}未开放`);
  }
  const check = (reply: Awaited<ReturnType<ActivityExecEnv['cgi']['callShark']>>, claiming = false) => {
    if (reply.authExpired) return result('error', '登录态失效', true);
    if (reply.freqCooldownUntil || reply.banUntil) return result('idle', '当前请求冷却中', false, true);
    const code = (reply.data as Record<string, unknown> | null)?.ecode;
    if (letter && claiming && code == 4) return result('online', '新年信分享已处理');
    if (prayer && claiming && code == -102) return result('online', '当天祈愿礼已领取');
    if (letter ? code !== 0 : code != 0) return result('error', reply.message || `${spec.name}请求失败`);
    return undefined;
  };
  await pause(2000);
  const client = { platform: env.playerClient.platform, version: env.playerClient.version };
  const home = await env.cgi.callShark(spec.realm, spec.queryPath, { ...spec.queryParams, ...client }, env.queryAttempts);
  const stopped = check(home);
  if (stopped) return stopped;
  const data = home.data as Record<string, unknown>;
  if (letter) {
    if (data.reward != 0) return result('online', '当前无新年信分享奖励');
  } else if (prayer) {
    if (Number(data.flag) & (1 << (Number(data.days) - 1))) return result('online', '当天祈愿礼已领取');
  } else {
    if (!(Number(data.lv) > 0) || beijingDayStart(Number(data.dayts)) === beijingDayStart(clock())) {
      return result('online', '当前无可领取星爵礼包');
    }
  }
  await pause(2000);
  const claim = await env.cgi.callShark(spec.realm, spec.claimPath!, { ...spec.claimParams!, ...client });
  const failure = check(claim, true);
  if (failure) return failure;
  const reward = letter ? { pkg: (claim.data as Record<string, unknown>).items } : claim.data;
  return result('claimed', formatReward(reward) || `已领取${spec.name}`);
}

async function runXianhuangActivity(env: ActivityExecEnv): Promise<ActivityStepOutcome> {
  const catalog = env.gamedata?.magicPoolRewards?.summon;
  const now = env.nowSeconds();
  let actions = 0;
  let authExpired = false;
  let cooldown = false;
  let stopped: string | undefined;
  const rewards: string[] = [];
  const result = (status: ActivityRunStatus, detail: string): ActivityStepOutcome => ({
    actions,
    claimed: actions > 0,
    authExpired,
    cooldown,
    status,
    detail: [...rewards, detail].filter(Boolean).join(' / '),
  });
  if (!catalog || now < catalog.start || now > catalog.end) return result('inactive', '本期未开放');

  const request = async (path: 'query' | 'exchange', fields: Record<string, number>) => {
    if (stopped || !env.active()) return undefined;
    const reply = await env.cgi.callShark('nc', path, fields);
    authExpired = Boolean(reply.authExpired);
    cooldown = Boolean(reply.banUntil || reply.freqCooldownUntil);
    if (authExpired || cooldown || !env.active()) {
      stopped = authExpired ? '登录态失效' : cooldown ? '当前请求冷却中' : '工作状态已改变';
      return undefined;
    }
    const code = integer((reply.data as Record<string, unknown> | null)?.ecode);
    const data = experienceReply(reply);
    if (code !== 0 || !data) {
      stopped = code === undefined || isRetryableError(reply.data) || code === 0 ? '请求结果待确认' : '服务器拒绝了本次操作';
      return undefined;
    }
    if (path === 'exchange') {
      actions++;
      const reward = formatReward(data);
      if (reward) rewards.push(reward);
    }
    return data;
  };

  const home = await request('query', { act: 2054001 });
  if (!home) return result('error', stopped ?? '查询未执行');
  if ((env.manual || env.options.activityAutoLottery) && env.options.actXianhuangBet) {
    const key = Object.keys(home).find((k) => k.startsWith('vt') && !k.startsWith('vt1') && (integer(home[k]) ?? 0) > 0);
    let count = key ? integer(home[key]) ?? 0 : 0;
    for (let i = 0; key && count > 0 && i < 100; i++) {
      const drawn = await request('exchange', { act: 2054002, ci: 1 });
      if (!drawn) break;
      count = integer(drawn[key]) || count - 1;
      home.vt1868 = drawn.vt1868;
      home.vt1869 = drawn.vt1869;
    }
  }

  if (
    !stopped &&
    (env.manual || env.options.activityAutoExchange) &&
    env.options.actXianhuangExchange &&
    beijingHour(now) >= 20 &&
    experienceDay(now) === experienceDay(catalog.end)
  ) {
    for (let i = 0; i < 100; i++) {
      let selected: (typeof catalog.gifts)[number] | undefined;
      for (const gift of catalog.gifts) {
        const balance = integer(gift.id <= 3 ? home.vt1868 : home.vt1869);
        const used = integer(home[`l_limit${gift.id}`]);
        if (balance === undefined || balance < gift.price || (gift.limit !== undefined && (used ?? Infinity) >= gift.limit)) continue;
        if (!selected || (gift.priority !== undefined && selected.priority !== undefined && gift.priority > selected.priority)) {
          selected = gift;
        }
      }
      if (!selected) break;
      const redeemed = await request('exchange', { act: 2054003, id: selected.id });
      if (!redeemed) break;
      home.vt1868 = redeemed.vt1868;
      home.vt1869 = redeemed.vt1869;
      if (selected.limit !== undefined) {
        const k = `l_limit${selected.id}`;
        home[k] = integer(redeemed[k]) ?? (integer(home[k]) ?? 0) + 1;
      }
    }
  }
  return result(stopped ? 'error' : actions ? 'claimed' : 'online', stopped ?? (actions ? '仙皇点将操作完成' : '当前无可执行操作'));
}

/** 统一分发执行 112 项活动中的任意单项。 */
export async function executeNativeActivity(env: ActivityExecEnv, spec: ActivitySpec): Promise<ActivityStepOutcome> {
  const id = spec.id;

  // 1. 差异融合重点项（优先级最高，走纯原生统一实现）
  if (id === 'FarmMuGuang') return runMuGuangActivity(env);
  if (id === 'FarmPartConversion') return runPartConversionActivity(env);
  if (id === 'FarmMoFaChi') return runMoFaChi2245Activity(env);
  if (id === 'Farm30ZhouKouLing') return runWeeklyCommandActivity(env);
  if (id === 'MineBaoShiChouJiang') return runGemLotteryActivity(env);

  // 2. 牧场宝库共享锁（与 WP-C ranchFamily 共享 nativeLocks.withPastureTreasury）
  if (id === 'PastureJingLingBaoKu') return runPastureTreasuryActivity(env, spec);

  // 3. 12 项活动奖励控制器
  if (isActivityRewardId(id)) {
    const collect =
      id === 'AppFarmDaFuWeng'
        ? env.manual || Boolean(env.rule.app_farm_dafuweng_exchange ?? env.options.activityAutoLottery)
        : env.manual || Boolean(env.rule.farm_jingzuanmijing_exchange ?? env.options.activityAutoExchange);
    return runNativeActivityReward(
      {
        cgi: env.cgi,
        magicPoolRewards: env.gamedata?.magicPoolRewards,
        nowSeconds: env.nowSeconds,
        playerClient: env.playerClient,
        queryAttempts: env.queryAttempts,
        cache: env.cache,
        log: (scope, msg) => env.log(scope, msg),
      },
      id,
      collect,
    );
  }

  // 4. 独立原生子模块与专属活动
  if (id === 'Farm30XingJuBianLiang') {
    const bridge = makeNativeCtxBridge(env);
    const xingju = await runMagicXingju(bridge, 'activities');
    return {
      actions: xingju.actions,
      claimed: xingju.actions > 0,
      authExpired: xingju.authExpired,
      cooldown: xingju.cooldown,
      detail: xingju.summary,
      status: xingju.authExpired || xingju.unresolved ? 'error' : xingju.inactive ? 'inactive' : xingju.actions ? 'claimed' : 'online',
    };
  }
  if (id === 'ActivityYuYueLongMen') {
    if (!env.manual && !env.options.actYylmEnable) {
      return { actions: 0, claimed: false, status: 'disabled', detail: '鱼跃龙门未开启' };
    }
    const bridge = makeNativeCtxBridge(env);
    const gate = await runMagicDragonGate(bridge, 'activities');
    return {
      actions: gate.actions,
      claimed: gate.actions > 0,
      authExpired: gate.authExpired,
      cooldown: gate.cooldown,
      detail: gate.summary,
      status: gate.authExpired || gate.unresolved ? 'error' : gate.inactive ? 'inactive' : gate.actions ? 'claimed' : 'online',
    };
  }
  if (id === 'Farm30ShouWeiJinJie2' || id === 'Farm30ShouWeiJinJie3') {
    const exKey = id === 'Farm30ShouWeiJinJie2' ? 'farm_showweijinjie2_exchange' : 'farm_showweijinjie3_exchange';
    const allowEx = env.rule[exKey] !== undefined ? Boolean(env.rule[exKey]) : (env.manual || Boolean(env.options.activityAutoExchange));
    return runGuardEvent(makeNativeCtxBridge(env), id, allowEx);
  }
  if (id === 'Farm30ShouWeiPeiYang' || id === 'Farm30ShenBingXianShi') {
    return runGuardEvent(makeNativeCtxBridge(env), id);
  }
  if (id === 'PastureBingXueDiaoYu') {
    const allowEx = env.rule.pasture_bingxuediaoyu_exchange !== undefined
      ? Boolean(env.rule.pasture_bingxuediaoyu_exchange)
      : (env.manual || Boolean(env.options.activityAutoExchange));
    return runSnowFishing(makeNativeCtxBridge(env), allowEx);
  }
  if (id === 'Farm30LaMeiXiang' || id === 'Farm30FangTianDeng' || id === 'Farm30FangYanHua' || id === 'Farm30FengShouHaoLi') {
    const exKey = `${spec.ruleKey}_exchange`;
    const allowEx = env.rule[exKey] !== undefined ? Boolean(env.rule[exKey]) : (env.manual || Boolean(env.options.activityAutoExchange));
    return runFestivalActivity(makeNativeCtxBridge(env), id, allowEx);
  }

  // 5. 签到、通行证、日礼与进度礼
  if (id === 'Farm30Passport' || id === 'AppFarm30Passport') return runPassportActivity(env, id);
  if (id === 'PastureJiuGongGe') return runPastureGridActivity(env);
  if (id === 'PastureYueKa') return runPastureMonthlyCardActivity(env);
  if (id === 'PastureVipDayGift') return runPastureVipDayGiftActivity(env);
  if (id === 'Farm30MonthSignin' || id === 'PastureMonthSignin') {
    return runMonthlySigninActivity(env, id === 'Farm30MonthSignin');
  }
  if (id === 'Farm30YellowGift' || id === 'PastureYellowGift' || id === 'AppFarm14QianDao' || id === 'Farm7QianDao') {
    return runSigninOrGiftActivity(env, spec);
  }
  if (id === 'AppFarmJingDing' || id === 'FarmBackGift') return runDatedActivity(env, spec);
  if (spec.mobileGift || id === 'Farm30WeiDuanGift' || id === 'PastureWeiDuanGift') return runClientGiftsActivity(env, spec);
  if (id === 'AppFarm30FanLiGou' || id === 'Farm30ShouWeiJinJie') return runDailyActivityReward(env, spec);
  if (
    id === 'Farm30DengJiLiBao' ||
    id === 'Farm30YueDuLiBao' ||
    id === 'Farm30VipDayGift' ||
    id === 'Farm30VipGift' ||
    id === 'Farm30JingZuanYueKa' ||
    id === 'PastureBuChangGift'
  ) {
    return runFarmProgressGift(env, spec);
  }
  if (id === 'Farm30BuChangGift' || id === 'Farm30BuChangGift2') return runCompensationGifts(env, spec);
  if (id === 'Farm30JiangLiBuLing' || id === 'Farm30BuyuBuLing') return runReplacementGifts(env, spec);
  if (id === 'Farm30MoTianLun') {
    if (!env.manual && !env.options.activityAutoLottery) {
      return { actions: 0, claimed: false, status: 'disabled', detail: '未开自动抽奖' };
    }
    return runFerrisWheel(env, spec);
  }
  if (id === 'AppFarm30XinNianKuangGong') return runNewYearMiner(env, spec);
  if (id === 'AppFarm30KuangGongHeCheng') return runMinerLogin(env, spec);
  if (id === 'AppFarm30XingJue' || id === 'AppFarm30QiRiQiYuanLi' || id === 'AppFarmNewYear') return runMineGift(env, spec);
  if (id === 'Farm30XianHuangDianJiang') return runXianhuangActivity(env);
  if (id === 'Farm30ZhouYiFanPai') {
    if (beijingWeekday(env.nowSeconds()) !== 1) {
      return { actions: 0, claimed: false, status: 'idle', detail: '等待周一' };
    }
    await pause(2000);
    const home = await env.cgi.callShark(
      spec.realm,
      spec.queryPath,
      { ...spec.queryParams, version: env.playerClient.version },
      env.queryAttempts,
    );
    if (home.authExpired) return { actions: 0, claimed: false, authExpired: true, status: 'error', detail: '登录态失效' };
    if (home.freqCooldownUntil || home.banUntil) return { actions: 0, claimed: false, cooldown: true, status: 'idle', detail: '请求冷却中' };
    const ok = integer((home.data as Record<string, unknown> | null)?.ecode) === 0;
    return { actions: 0, claimed: false, status: ok ? 'online' : 'error', detail: ok ? '已读取周一翻牌状态' : '翻牌状态查询失败' };
  }

  // 6. 剩余 40+ 项由原生协议状态机表（activitiesPrograms.ts）+ AppFarm30LiBaoTeMai 统一执行
  if (hasNativeActivityProgram(id)) {
    if (!env.manual && spec.requiresLottery && !env.options.activityAutoLottery) {
      return { actions: 0, claimed: false, status: 'disabled', detail: '未开自动抽奖' };
    }
    if (!env.manual && spec.requiresExchange && !env.options.activityAutoExchange) {
      return { actions: 0, claimed: false, status: 'disabled', detail: '未开自动兑换' };
    }
    return runActivityProgramNative(env, spec);
  }

  return { actions: 0, claimed: false, status: 'error', detail: `未注册活动执行器: ${id}` };
}

export function getActivitySpecById(id: string): ActivitySpec | undefined {
  return ACTIVITY_SPEC_BY_ID.get(id);
}
