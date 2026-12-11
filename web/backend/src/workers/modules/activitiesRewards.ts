import type { CgiClient } from '../../qq/cgi.js';
import type { MagicPoolRewardCatalog } from '../../qq/gamedata.js';
import type { ActivityRunStatus } from './activitiesCatalog.js';
import { ACTIVITY_SPEC_BY_ID } from './activitiesCatalog.js';
import type { ActivityCacheView } from './activitiesJournal.js';

export const ACTIVITY_REWARD_CONTROLLERS = {
  AppFarmBoJinMine: 'ActivityBoJinMineEntranceController',
  AppFarmDaFuWeng: 'activitydafuweng',
  AppFarmGoldVeinRank: 'ActivityGoldVeinRankListEntranceController',
  FarmJingZuanMiJing: 'ActivityJingZuanMiJingEntranceController',
  FarmLingShi: 'ActivityTaskGiftEntranceController',
  PastureHuaLingMiJing: 'MC_JingZuanMiJingModule',
  PastureQiaoGuanZi: 'mc_act_qiaoguanzientrance',
  PastureQinLaoMuChangZhu: 'mc_act_qlmcz',
  PastureQuanEFanLi: 'mc_act_quanefanli',
  PastureVIPXingYunLi: 'mc_act_vipxingyunentrance',
  PastureYuLinLingZhu: 'mc_act_yulinglingzhu',
  PastureZhouNianQingDian: 'mc_act_zhouniangift',
} as const;

export type ActivityRewardId = keyof typeof ACTIVITY_REWARD_CONTROLLERS;

export function isActivityRewardId(id: string): id is ActivityRewardId {
  return Object.hasOwn(ACTIVITY_REWARD_CONTROLLERS, id);
}

export function formatActivityRewardText(items: unknown): string {
  if (Array.isArray(items)) {
    return items
      .map((v) =>
        typeof v === 'object' && v
          ? `${String((v as Record<string, unknown>).name ?? (v as Record<string, unknown>).id ?? '道具')}x${String((v as Record<string, unknown>).num ?? 1)}`
          : String(v),
      )
      .join('、');
  }
  return String(items ?? '');
}

export interface ActivityRewardRunEnv {
  cgi: Pick<CgiClient, 'callShark'>;
  magicPoolRewards?: MagicPoolRewardCatalog;
  nowSeconds: () => number;
  playerClient: { platform: number; version: string | number };
  queryAttempts: 1 | 3 | 4;
  cache: ActivityCacheView;
  log: (scope: 'farm' | 'ranch', message: string) => void;
}

export interface ActivityStepOutcome {
  actions: number;
  claimed: boolean;
  status: ActivityRunStatus;
  detail: string;
  authExpired?: boolean;
  cooldown?: boolean;
}

type Fields = Record<string, string | number>;
type Data = Record<string, any>;

const pause = (ms: number) => new Promise((resolve) => setTimeout(resolve, ms));

export async function runNativeActivityReward(
  env: ActivityRewardRunEnv,
  id: ActivityRewardId,
  collect: boolean,
): Promise<ActivityStepOutcome> {
  const clock = env.nowSeconds;
  const mobile: Fields = { appid: '353', platform: env.playerClient.platform, version: env.playerClient.version };
  const jar = id === 'PastureQiaoGuanZi';
  const hostKey = jar ? 'pasture_qiaoguanzi_today' : 'pasture_quanefanli_today';
  const usesDailyMarker = jar || id === 'PastureQuanEFanLi';
  const cached = () => (usesDailyMarker ? Boolean(env.cache.get(hostKey)) : false);
  const mark = () => {
    if (usesDailyMarker) env.cache.set(hostKey, jar ? '1' : true, 'tomorrow');
  };

  let actions = 0;
  const rewards: string[] = [];
  const result = (status: ActivityRunStatus, detail: string, authExpired = false, cooldown = false): ActivityStepOutcome => ({
    actions,
    status,
    claimed: actions > 0,
    authExpired,
    cooldown,
    detail: [...rewards, detail].filter(Boolean).join(' / '),
  });
  const done = () => result(actions ? 'claimed' : 'online', actions ? '' : '本轮已处理');

  // 敲罐子在检查活动窗口前先检查当日缓存（与原包开场顺序一致）
  if (id === 'PastureQiaoGuanZi' && cached()) return done();

  const win = env.magicPoolRewards?.activityWindows?.[ACTIVITY_REWARD_CONTROLLERS[id]];
  const now = clock();
  if (!win || now < win.start || now > win.end) return result('inactive', '本期未开放');

  // 全额返利签到在窗口校验后检查当日缓存
  if (id === 'PastureQuanEFanLi' && cached()) return done();

  let stopped: ActivityStepOutcome | undefined;
  const request = async (path: string, fields: Fields, channel: 'mc' | 'nc' = 'nc'): Promise<Data> => {
    await pause(2000);
    const isRead = path === 'query' || fields.act === 'dfw_index' || (fields.act === 'mod_vip' && fields.opt === 1);
    const reply = await env.cgi.callShark(channel, path, fields, isRead ? env.queryAttempts : 1);
    if (reply.authExpired) stopped = result('error', '登录态失效', true);
    else if (reply.banUntil || reply.freqCooldownUntil) stopped = result('idle', '请求冷却中', false, true);
    if (stopped) return {};
    return (reply.data ?? {}) as Data;
  };
  const fail = (d: Data) => stopped ?? result('error', String(d.direction || '活动请求失败'));
  const log = (message: string) => env.log(id.startsWith('Pasture') ? 'ranch' : 'farm', message);
  const record = (d: Data, label: string, logMessage?: string) => {
    actions++;
    const items = Array.isArray(d.pkg) ? formatActivityRewardText(d.pkg) : '';
    const message = [label, items || d.s || d.direction].filter(Boolean).join(' · ');
    rewards.push(message);
    log(logMessage ?? message);
  };
  const query = (act: string, withClient = false) => request('query', withClient ? { act, ...mobile } : { act });
  const exchange = (act: string, fields: Fields = {}) => request('exchange', { act, ...fields });
  const activityName = ACTIVITY_SPEC_BY_ID.get(id)?.name ?? id;

  switch (id) {
    case 'AppFarmBoJinMine':
    case 'FarmJingZuanMiJing':
    case 'PastureHuaLingMiJing': {
      const prefix = { AppFarmBoJinMine: '2423', FarmJingZuanMiJing: '2403', PastureHuaLingMiJing: '3002' }[id];
      const home = await query(`${prefix}001`, true);
      if (home.ecode != 0) return fail(home);
      if (id === 'AppFarmBoJinMine') {
        const generated = await exchange('2423003', mobile);
        if (generated.ecode != 0) return fail(generated);
        record(generated, '生成铂金');
      }
      if (Number(home.maxReward) - Number(home.alreadyGot) <= 0 || !collect) break;
      const gift = await exchange(`${prefix}002`, mobile);
      if (gift.ecode != 0) return fail(gift);
      const message =
        id === 'PastureHuaLingMiJing'
          ? `生成灵气成功,获得[${formatActivityRewardText(gift.pkg)}]`
          : id === 'FarmJingZuanMiJing'
            ? `采集气韵成功,获得[气韵x${gift.got}],已采集气韵[${gift.alreadyGot}]`
            : `采集铂金成功,获得[铂金x${gift.got}],已采集铂金[${gift.alreadyGot}]`;
      record(gift, '采集成功', message);
      break;
    }
    case 'AppFarmDaFuWeng': {
      const path = 'cgi_common_activity';
      const home = await request(path, { act: 'dfw_index', ...mobile });
      if (home.ecode != 0) return fail(home);
      let dice = Number(home.dice);
      while (collect && dice > 0) {
        const roll = await request(path, { act: 'dfw_play', type: 0, ...mobile });
        if (roll.ecode !== 0) return fail(roll);
        record(
          roll,
          '投掷成功',
          `矿山大富翁投掷成功，前进[${Number(roll.finpos) - Number(roll.oldpos)}]步,获得[${formatActivityRewardText(roll.items)}]`,
        );
        const next = Number(roll.dice);
        if (!Number.isFinite(next) || next >= dice) return result('error', '投掷回包未确认剩余骰子减少');
        dice = next;
      }
      break;
    }
    case 'AppFarmGoldVeinRank':
    case 'FarmLingShi': {
      const share = id === 'AppFarmGoldVeinRank';
      const home = await query(share ? '2410001' : '2237001', true);
      if (home.ecode != 0) return fail(home);
      if (share ? !home.wshare : home.l_gift) break;
      const fields = share ? mobile : { id: 1, ...mobile };
      const gift = await exchange(share ? '2410002' : '2237002', fields);
      if (share && gift.ecode == -10) break;
      if (gift.ecode != 0) return fail(gift);
      const reward = formatActivityRewardText(gift.pkg);
      record(
        gift,
        '领取成功',
        share ? `获得${activityName}每周分享奖励，获得[${reward}]` : `领取${activityName}成功,获得[${reward}]`,
      );
      break;
    }
    case 'PastureQiaoGuanZi': {
      const home = await query('2219001');
      if (home.ecode != 0) return fail(home);
      if (home.vt2562) {
        const gift = await exchange('2219002', { type: '1' });
        if (gift.ecode == -102) mark();
        if (gift.ecode != 0) return fail(gift);
        record(gift, '免费敲罐', `敲开罐子获得道具[${formatActivityRewardText(gift.pkg)}],已敲[${gift.l_times}]次(201次必得SS)`);
      }
      mark();
      break;
    }
    case 'PastureQuanEFanLi': {
      const sign = await request('cgi_common_activity', { act: 'qeflg_signin' }, 'mc');
      if (sign.ecode == 0) record(sign, '签到成功', `牧场全额返利购签到成功,获得${formatActivityRewardText(sign.pkg)}`);
      else if (sign.ecode != -112) return fail(sign);
      else log('牧场全额返利购今日已签到');
      mark();
      break;
    }
    case 'PastureQinLaoMuChangZhu': {
      const home = await query('2191001');
      if (home.ecode != 0) return fail(home);
      const gift = await exchange('2191003', { type: '1', id: '0' });
      if (gift.ecode == -10) {
        if (gift.direction) log(String(gift.direction));
        break;
      }
      if (gift.ecode != 0) return fail(gift);
      record(gift, '领取勤劳牧场主奖励', `获得勤劳牧场主奖励，获得[${formatActivityRewardText(gift.pkg)}]`);
      break;
    }
    case 'PastureYuLinLingZhu': {
      const lord = (fields: Fields) => request('cgi_pasture_sprite_garden', { act: 'mod_vip', ...fields }, 'mc');
      const home = await lord({ opt: 1 });
      if (home.ecode != 0) return fail(home);
      for (const [limit, opt] of [['daylimit', 3], ['limit', 2]] as const) {
        if (!(home[limit] <= home.viplv)) continue;
        const gift = await lord(opt === 3 ? { opt } : { opt, id: home.viplv });
        if (gift.ecode == -111) break;
        if (gift.ecode != 0) return fail(gift);
        const rewardName = opt === 3 ? '每日礼包' : '礼包';
        record(gift, '领取领主礼包', `牧场御灵领主领取领主${home.viplv}${rewardName}成功,获得[${gift.s}]`);
      }
      break;
    }
    case 'PastureVIPXingYunLi': {
      const home = await query('2168001');
      if (home.ecode != 0) return fail(home);
      let tickets = Number(home.vt2246);
      while (tickets > 0) {
        const draw = await exchange('2168002');
        if (draw.ecode != 0) return fail(draw);
        record(draw, '领取幸运礼', `获得幸运礼奖励，获得[${formatActivityRewardText(draw.pkg)}]`);
        if (draw.vt2246 === undefined) break;
        const next = Number(draw.vt2246);
        if (!Number.isFinite(next) || next >= tickets) return result('error', '抽取回包未确认剩余奖券减少');
        tickets = next;
      }
      break;
    }
    case 'PastureZhouNianQingDian': {
      const home = await query('2238001');
      if (home.ecode != 0) return fail(home);
      let currency = Number(home.vt2655);
      for (let claimed = Number(home.l_gift); claimed < 2 && currency >= 100; claimed++) {
        const gift = await exchange('2238002');
        if (gift.ecode != 0) return fail(gift);
        record(gift, '领取周年庆典礼包');
        currency -= 100;
      }
      break;
    }
  }

  return done();
}
