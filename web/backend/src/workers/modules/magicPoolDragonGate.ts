import { setTimeout as delay } from 'node:timers/promises';
import { isRetryableError, type CgiReply } from '../../qq/cgi.js';
import { experienceDay, experienceInteger as integer, experienceReply } from '../experience.js';
import type { SharedActivityClaims } from '../nativeContracts.js';
import type { NativeModuleContext } from '../nativeSubsystems.js';
import type { MagicPoolLResult } from './magicPoolL.js';

export interface DragonGatePeerState {
  qq: string;
  active: boolean;
  helpers: readonly string[];
  helped: readonly string[];
  requests: readonly string[];
  inviteLimitUntil: number;
  remainingHelpSlots?: number;
  helpHeight?: number;
  canHelpNow?: boolean;
  weekUntil: number;
  event: number;
}

export interface DragonGateCoordinator {
  peers: (event: number, now: number) => readonly DragonGatePeerState[];
  report: (state: DragonGatePeerState) => void;
}

export type MagicDragonGateContext = NativeModuleContext & {
  claims?: SharedActivityClaims;
  dragonGateCoordinator?: DragonGateCoordinator;
};

export const EMPTY_DRAGON_GATE_STATE = {
  owner: '', event: 0, day: '', invited: [] as string[], tasks: [] as string[], inviteLimit: 0,
  helped: {} as Record<string, number>, jumpPhy: -1, jumpHeight: -1,
  panel: {
    until: 0, helpersReadAt: 0, requestsReadAt: 0, helpers: [] as string[], requests: [] as string[],
    accepted: [] as string[], refused: [] as string[],
    attempts: {} as Record<string, Array<{ at: number; result: 'sent' | 'refused' | 'unconfirmed'; message?: string }>>,
    nicknames: {} as Record<string, string>,
  },
};
export type DragonGateState = typeof EMPTY_DRAGON_GATE_STATE;
type DragonGatePanelCache = DragonGateState['panel'];
export type DragonGateStore = { load: () => DragonGateState; save: (state: DragonGateState) => void };
export type DragonGateRound = MagicPoolLResult & { nextAt: number; inactive?: boolean; cooldown?: boolean };

type Row = Record<string, unknown>;
type Step = { data?: Row; code?: number; direction?: string };
const runningAccounts = new Set<string>();
const chinaOffset = 28_800;
const DRAGON_GATE_MAX_HELPERS = 10;
const DRAGON_GATE_COORD_RETRY_SEC = 90;

function records(value: unknown): Row[] {
  return Array.isArray(value) ? value.filter((row): row is Row => Boolean(row && typeof row === 'object' && !Array.isArray(row))) : [];
}

function qqNumber(value: unknown): string | undefined {
  if (typeof value === 'number' && !Number.isSafeInteger(value)) return;
  const qq = String(value ?? '').trim();
  if (/^[1-9]\d*$/.test(qq)) return qq;
}

function rawDragonGateQqs(value: string | undefined): string[] {
  const ids = value?.split(/[\s,，、]+/).map(qqNumber).filter((qq): qq is string => Boolean(qq));
  return [...new Set(ids)];
}

function dragonGateQqs(value: string | undefined, ownQq: string): string[] {
  return rawDragonGateQqs(value).filter(qq => qq !== ownQq).slice(0, DRAGON_GATE_MAX_HELPERS);
}

interface PrimaryPriorityGate {
  primaryQq?: string;
  deferOtherInvites: boolean;
  reserveSlotForPrimary: boolean;
  primaryHelpersCount: number;
  expectedHelpersCount: number;
}

function evaluatePrimaryPriorityGate(
  coordinator: DragonGateCoordinator | undefined,
  rawList: readonly string[],
  ownQq: string,
  event: number,
  now: number,
  selfHelpedMap: Readonly<Record<string, number>>,
): PrimaryPriorityGate {
  const primaryQq = rawList[0];
  if (!coordinator || !primaryQq || primaryQq === ownQq) {
    return { deferOtherInvites: false, reserveSlotForPrimary: false, primaryHelpersCount: 0, expectedHelpersCount: 0 };
  }
  const peers = coordinator.peers(event, now);
  const primaryPeer = peers.find(p => p.qq === primaryQq && p.active);
  if (!primaryPeer) {
    return { primaryQq, deferOtherInvites: false, reserveSlotForPrimary: false, primaryHelpersCount: 0, expectedHelpersCount: 0 };
  }
  const groupSet = new Set(rawList);
  const primaryHelpers = new Set(primaryPeer.helpers);
  for (const peer of peers) {
    if (peer.helped.includes(primaryQq)) primaryHelpers.add(peer.qq);
  }
  const selfAlreadyHelpedPrimary = primaryHelpers.has(ownQq) || (selfHelpedMap[primaryQq] ?? 0) > now;
  const managedHelpersPool = peers.filter(p => p.active && p.qq !== primaryQq && groupSet.has(p.qq));
  const pendingHelpers = managedHelpersPool.filter(p => {
    if (primaryHelpers.has(p.qq) || p.helped.includes(primaryQq)) return false;
    if (p.remainingHelpSlots === 0) return false;
    if (p.canHelpNow === false) return false;
    return true;
  });
  const anyPeerHasPrimaryRequest = managedHelpersPool.some(p => p.requests.includes(primaryQq));
  const primaryIsFull = primaryHelpers.size >= DRAGON_GATE_MAX_HELPERS
    || (primaryPeer.inviteLimitUntil > now && !anyPeerHasPrimaryRequest)
    || pendingHelpers.length === 0;
  return {
    primaryQq,
    deferOtherInvites: !primaryIsFull,
    reserveSlotForPrimary: !primaryIsFull && !selfAlreadyHelpedPrimary,
    primaryHelpersCount: primaryHelpers.size,
    expectedHelpersCount: Math.min(DRAGON_GATE_MAX_HELPERS, managedHelpersPool.length),
  };
}

function nextThursdayMorning(stamp: number): number {
  const day = Math.floor((stamp + chinaOffset) / 86_400);
  const shift = (4 - new Date(day * 86_400 * 1000).getUTCDay() + 7) % 7;
  const morning = (day + shift) * 86_400;
  return morning > stamp ? morning : morning + 7 * 86_400;
}

function digits(value: unknown): string | undefined {
  const result = String(value ?? '');
  return /^\d+$/.test(result) ? result : undefined;
}

export function readDragonGateHelp(ctx: NativeModuleContext) {
  const now = ctx.farmNowSeconds?.() ?? Math.floor(Date.now() / 1000);
  const period = ctx.magicPoolRewards?.dragonGate;
  const qqs = dragonGateQqs(ctx.farm.mpDragonQqList, ctx.qq);
  const stored = ctx.magicDragonGateStore?.load();
  const panel = stored?.owner === `${ctx.qq}/${ctx.uId}` && stored.event === period?.start ? stored.panel : undefined;
  const current = panel && panel.until > now ? panel : EMPTY_DRAGON_GATE_STATE.panel;
  const updatedAt = Math.max(current.helpersReadAt, current.requestsReadAt);
  const rows = qqs.map((qq, index) => {
    const status: string[] = [];
    if (current.helpersReadAt) status.push(current.helpers.includes(qq) ? '已助我' : '未助我');
    if (current.requestsReadAt && current.requests.includes(qq)) status.push('待我助');
    else if (current.accepted.includes(qq)) status.push('我已助');
    return { order: index + 1, qq, nickname: panel?.nicknames?.[qq], status };
  });
  if (!ctx.farm.mpDragonEnable) return { rows: [], updatedAt: 0, message: '鱼跃龙门未启用' };
  if (!rows.length) return { rows, updatedAt, message: '请在鱼跃龙门设置中填写互助 QQ' };
  return { rows, updatedAt, message: updatedAt ? undefined : '互助状态待巡检同步' };
}

/** 魔法池 L 保留五次高度目标及日常辅助任务，互动活动保留 10 点起及体力耗尽策略。 */
export async function runMagicDragonGate(
  ctx: MagicDragonGateContext, mode: 'magic' | 'activities' = 'magic', wait: (ms: number) => Promise<unknown> = delay,
): Promise<DragonGateRound> {
  const farm = ctx.farm;
  const plugin = mode === 'magic';
  const now = ctx.farmNowSeconds ?? (() => Math.floor(Date.now() / 1000));
  const stamp = now();
  const day = experienceDay(stamp);
  const midnight = Math.floor((stamp + chinaOffset) / 86_400) * 86_400 - chinaOffset;
  const begin = Math.max(0, Math.min(23, integer(plugin ? farm.mpDragonHour : 10) ?? 6));
  const interval = Math.max(1, Math.min(9999, integer(farm.mpDragonMinutes) ?? 60)) * 60;
  const period = ctx.magicPoolRewards?.dragonGate;
  const target = Math.max(20, Math.min(25, integer(farm.mpDragonHeight) || 20));
  const configuredList = plugin ? farm.mpDragonQqList : (farm.actYylmInviteQqList || farm.mpDragonQqList);
  const rawList = rawDragonGateQqs(configuredList);
  const orderedQqs = rawList.filter(qq => qq !== ctx.qq).slice(0, DRAGON_GATE_MAX_HELPERS);
  const qqs = new Set(orderedQqs);
  const rankOf = new Map(orderedQqs.map((qq, idx) => [qq, idx]));
  let actions = 0;
  let authExpired = false;
  let cooldown = false;
  let unresolved = false;
  const notes: string[] = [];
  const finish = (message: string, nextAt = now() + interval, inactive = false): DragonGateRound => ({
    actions, authExpired, cooldown, unresolved, inactive, nextAt,
    summary: [...notes, ...(unresolved ? ['有操作结果待确认'] : [])].join(' / ') || message,
  });
  if (plugin && (!farm.mpAutoDailyModules || !farm.mpDragonEnable)) return finish('鱼跃龙门未开启');
  if (!period || stamp < period.start || stamp > period.end) return finish('鱼跃龙门未开放', now() + interval, true);
  if (stamp < midnight + begin * 3600) return finish('鱼跃龙门等待每日开始时间', midnight + begin * 3600);
  if (plugin && !qqs.size) return finish('魔法池 L 鱼跃龙门需填写互助 QQ');
  if (!ctx.qq || !ctx.uId || runningAccounts.has(ctx.qq)) return finish('鱼跃龙门已有本账号巡检');

  const active = () => !authExpired && !cooldown && !unresolved && now() <= period.end && (ctx.magicRewardsActive?.() ?? true);
  const identity: Record<string, string | number> = plugin ? { uinY: ctx.qq, uIdx: ctx.uId, version: 1 } : {};
  const acceptReply = (reply: CgiReply, label?: string, structural?: (data: Row) => boolean): Step => {
    authExpired ||= Boolean(reply.authExpired);
    cooldown ||= Boolean(reply.banUntil || reply.freqCooldownUntil);
    if (!active()) return {};
    const raw = reply.data as Row | null;
    const code = integer(raw?.ecode);
    const direction = typeof raw?.direction === 'string' ? raw.direction : undefined;
    const success = structural ? Boolean(reply.ok && raw && structural(raw)) : code === 0 && Boolean(experienceReply(reply));
    if (!success) {
      if (label && (code === undefined || code === 0 || isRetryableError(raw))) unresolved = true;
      return { code, direction };
    }
    if (label) {
      actions++;
      notes.push(label);
      const gifts = records(raw?.pkg).flatMap(row => typeof row.name === 'string' && (integer(row.num) ?? 0) > 0 ? [`${row.name}×${row.num}`] : []);
      ctx.log('farm', gifts.length ? `${label}：${gifts.join('、')}` : label);
    }
    return { data: raw ?? {}, code, direction };
  };
  const request = async (act: number, fields: Record<string, string | number> = {}, label?: string): Promise<Step> => {
    if (!active()) return {};
    return acceptReply(await ctx.cgi.callShark('nc', act === 2231001 ? 'query' : 'exchange', { ...identity, act, ...fields }), label);
  };
  const auxiliary = async (realm: 'nc' | 'ncf', path: string, fields: Record<string, string | number>, label?: string,
    structural?: (data: Row) => boolean) => active()
    ? acceptReply(await ctx.cgi.callShark(realm, path, { ...identity, ...fields }), label, structural).data : undefined;

  const owner = `${ctx.qq}/${ctx.uId}`;
  const saved = ctx.magicDragonGateStore?.load();
  let stored = saved?.owner === owner && saved.event === period.start ? saved : { ...EMPTY_DRAGON_GATE_STATE, owner, event: period.start };
  if (stored.day !== day) stored = { ...stored, day, tasks: [], invited: [] };
  const update = (patch: Partial<DragonGateState>) => {
    stored = { ...stored, ...patch };
    ctx.magicDragonGateStore?.save(stored);
  };
  const panel = (): DragonGatePanelCache => stored.panel?.until > now() ? stored.panel
    : { ...EMPTY_DRAGON_GATE_STATE.panel, nicknames: stored.panel?.nicknames ?? {} };
  const updatePanel = (patch: Partial<DragonGatePanelCache>) => {
    if (plugin) update({ panel: { ...panel(), ...patch, until: nextThursdayMorning(now()) } });
  };
  const readPanelList = (kind: 'helpers' | 'requests', source: unknown): string[] => {
    const ids = [...new Set(records(source).flatMap(row => {
      const qq = qqNumber(row.uin);
      return qq ? [qq] : [];
    }))];
    if (Array.isArray(source)) {
      if (kind === 'helpers') updatePanel({ helpers: ids, helpersReadAt: now() });
      else updatePanel({ requests: ids, requestsReadAt: now() });
    }
    return ids;
  };
  const loadNames = async (ids: string[]) => {
    const names = { ...panel().nicknames };
    const missing = [...new Set(ids)].filter(qq => !Object.hasOwn(names, qq));
    for (let offset = 0; offset < missing.length && active(); offset += 200) {
      const batch = missing.slice(offset, offset + 200);
      const input = new Set(batch);
      const reply = await auxiliary('nc', 'query', { act: 2010029, type: 1, hide: 0, uinlist: batch.join(',') });
      for (const row of records(reply?.name)) {
        const qq = qqNumber(row.uin);
        if (qq && input.has(qq) && typeof row.nick === 'string' && row.nick.trim()) names[qq] = row.nick;
      }
    }
    if (Object.keys(names).length > Object.keys(panel().nicknames).length) updatePanel({ nicknames: names });
  };

  const doTasks = async () => {
    const mission = (await request(2231009)).data;
    const flags = digits(mission?.missionCompleteFlag)?.padStart(8, '0').split('').reverse();
    if (!flags) return;
    const task = async (name: string, index: number, execute: () => Promise<Row | undefined>) => {
      if (active() && flags[index] === '0' && !stored.tasks.includes(name)) {
        if (await execute() || unresolved) update({ tasks: [...stored.tasks, name] });
      }
    };
    if (farm.mpDragonFruit) await task('fruit', 6, async () => {
      const pool = await auxiliary('nc', 'magicquery', { act: 2010058 });
      const fruit = records(pool?.crop).map(row => ({ id: integer(row.crop_id), count: integer(row.crop_num), name: row.name }))
        .filter(row => row.id !== undefined && (row.count ?? 0) > 0 && (typeof row.name === 'string' ? row.name : ctx.magicDragonCropName?.(row.id) ?? '').includes('体力'))
        .sort((a, b) => (a.id ?? 0) - (b.id ?? 0))[0];
      const hero = records(pool?.hero).find(row => (integer(row.leftPhysical) ?? Infinity) < (integer(row.physical) ?? 0));
      const index = integer(hero?.heroIndex);
      if (fruit?.id !== undefined && index !== undefined && index > 0) {
        return auxiliary('nc', 'magicexchange', { act: 2010007, index, id: fruit.id, num: 1 }, '鱼跃龙门任务使用体力果');
      }
    });
    if (farm.mpDragonStall) await task('stall', 4, async () => {
      const bag = await auxiliary('nc', 'cgi_farm_getusercrop', { f: 1 }, undefined, data => Array.isArray(data.crop));
      const stock = new Map(records(bag?.crop).map(item => [integer(item.cId), integer(item.amount)]));
      if (!stock.size) return;
      const stall = await auxiliary('nc', 'cgi_farm_xiaotan_index', { uin: ctx.qq, from: '0' }, undefined, data => Array.isArray(data.npc));
      if (!Array.isArray(stall?.npc)) return;
      for (const [index, item] of stall.npc.entries()) {
        const id = integer(item?.id);
        if (id === undefined || (stock.get(id) ?? 0) <= 0 || (integer(item?.max) ?? 0) <= (integer(item?.num) ?? Infinity)) continue;
        const submitted = await auxiliary('nc', 'cgi_farm_xiaotan_salenpc', { index, itemid: id, num: 1, type: 1 }, '鱼跃龙门任务提交小摊果实');
        if (submitted || !active()) return submitted;
      }
    });
    if (farm.mpDragonFertilize) await task('fertilizer', 1, async () => {
      const tool = integer(farm.mpDragonTool);
      const land = integer(farm.mpDragonLand);
      if (tool === undefined || ![1, 2, 3, 7, 30, 31, 32, 33].includes(tool) || land === undefined || land < 1 || land > 36) return;
      if (!active()) return;
      const bag = await ctx.cgi.callShark('ncf', 'cgi_farm_getuserseed', { ...identity, act: 'getUserSeed', mod: 'repertory' });
      authExpired ||= Boolean(bag.authExpired);
      cooldown ||= Boolean(bag.banUntil || bag.freqCooldownUntil);
      const stock = bag.ok ? records(bag.data) : [];
      if (!stock.some(item => integer(item.tId) === tool && (integer(item.amount ?? item.num) ?? 0) > 0)) return;
      return auxiliary('nc', 'cgi_farm_plant', { act: 'fertilize', mod: 'farmlandstatus', place: land - 1, tId: tool,
        v_client: 1, ownerId: ctx.uId }, '鱼跃龙门任务施肥', data => data.status !== undefined);
    });
  };

  runningAccounts.add(ctx.qq);
  try {
    const home = (await request(2231001)).data;
    if (!home) return finish('鱼跃龙门首页未确认');
    if (stored.jumpPhy >= 0) {
      const phy = integer(home.phy);
      const height = integer(home.height);
      if (phy === undefined || (phy === stored.jumpPhy && (height === undefined || height === stored.jumpHeight))) {
        return finish('鱼跃龙门等待上次跳跃状态更新', now() + 60);
      }
      update({ jumpPhy: -1, jumpHeight: -1 });
    }
    const first = (await request(plugin ? 2231010 : 2231011)).data;
    if (!first) return finish('鱼跃龙门互助名单未确认');
    const helpers = plugin ? readPanelList('helpers', first.helpList) : [];
    const second = (await request(plugin ? 2231011 : 2231010)).data;
    if (!second) return finish('鱼跃龙门互助名单未确认');
    const helper = plugin ? first : second;
    const invites = plugin ? second : first;
    const helperListIds = [...new Set(records(helper.helpList).flatMap(row => {
      const qq = qqNumber(row.uin);
      return qq ? [qq] : [];
    }))];
    const requestListIds = [...new Set(records(invites.inviteList).flatMap(row => {
      const qq = qqNumber(row.uin);
      return qq ? [qq] : [];
    }))];
    const reportCoordinatorState = (
      curRequests: readonly string[],
      curHelpLimit: number | undefined,
      curHelpHeight: number | undefined,
      curPhy: number | undefined,
    ) => {
      if (!ctx.dragonGateCoordinator) return;
      const ts = now();
      const helpedNow = Object.entries(stored.helped)
        .filter(([, until]) => until > ts)
        .map(([qq]) => qq);
      const canHelpNow = curHelpLimit === undefined
        ? undefined
        : curHelpLimit > 0 && ((curHelpHeight ?? 0) >= 20 || (curPhy ?? 0) > 0);
      ctx.dragonGateCoordinator.report({
        qq: ctx.qq,
        active: true,
        helpers: helperListIds,
        helped: helpedNow,
        requests: curRequests,
        inviteLimitUntil: stored.inviteLimit,
        remainingHelpSlots: curHelpLimit,
        helpHeight: curHelpHeight,
        canHelpNow,
        weekUntil: nextThursdayMorning(ts),
        event: period.start,
      });
    };
    reportCoordinatorState(
      requestListIds,
      integer(invites.helpTimesLimit),
      integer(home.helpHeight),
      integer(home.phy),
    );
    let qualifying = 0;
    if (plugin) {
      const requested = readPanelList('requests', invites.inviteList);
      await loadNames([...orderedQqs, ...helpers, ...requested]);
      const ledger = (await request(2231003)).data;
      if (!Array.isArray(ledger?.recordList)) return finish('鱼跃龙门跳跃记录未确认');
      qualifying = records(ledger.recordList).filter(row => (integer(row.height) ?? 0) >= target).length;
      await doTasks();
    }

    let over = false;
    let jumpFailed = false;
    let shortRetry = false;
    const jump = async () => {
      let phy = integer(home.phy) ?? 0;
      let jumped = false;
      for (let attempts = 0; active() && phy > 0 && (plugin ? qualifying < 5 : attempts < 100); attempts++) {
        update({ jumpPhy: phy, jumpHeight: integer(home.height) ?? -1 });
        const step = await request(2231002, {}, '鱼跃龙门跳跃');
        if (active()) update({ jumpPhy: -1, jumpHeight: -1 });
        if (!step.data) { over = step.code === -102; jumpFailed = !over; break; }
        jumped = true;
        const height = integer(step.data.jumpHeight);
        if (plugin && height === undefined) break;
        if (plugin && (height ?? 0) >= target) qualifying++;
        if (integer(step.data.height) !== undefined) home.height = step.data.height;
        const newPhy = integer(step.data.phy);
        if (newPhy === undefined) break;
        phy = Math.min(phy - 1, newPhy);
        home.phy = phy;
        if (active() && (plugin || phy > 0)) await wait(plugin ? 4000 : 2000);
      }
      if (plugin && jumped && active()) await request(2231003);
    };

    if (!plugin && farm.actYylmAutoJump) await jump();
    if (!plugin && jumpFailed) return finish('鱼跃龙门跳跃未确认');
    let lastHelpHeight = integer(home.helpHeight) ?? 0;
    let lastHelpLimit = integer(invites.helpTimesLimit) ?? 0;
    let lastRequests: readonly string[] = requestListIds;
    if (active() && !over && (!plugin || farm.mpDragonInvite)) {
      let gate = evaluatePrimaryPriorityGate(ctx.dragonGateCoordinator, rawList, ctx.qq, period.start, now(), stored.helped);
      const alreadyHelping = new Set(helperListIds);
      if (gate.deferOtherInvites) {
        shortRetry = true;
        notes.push(`等待大号 ${gate.primaryQq} 助力满员(${gate.primaryHelpersCount}/${gate.expectedHelpersCount})后再邀请其他好友`);
      } else {
        for (const qq of orderedQqs) {
          if (!active() || stored.inviteLimit > now()) break;
          if (stored.invited.includes(qq) || (plugin && alreadyHelping.has(qq))) continue;
          const step = await request(2231012, { frienduin: qq }, `鱼跃龙门邀请 ${qq}`);
          if (plugin) {
            const attempts = panel().attempts;
            const result = step.data ? 'sent' : step.code !== undefined && !unresolved ? 'refused' : 'unconfirmed';
            updatePanel({ attempts: { ...attempts, [qq]: [...(attempts[qq] ?? []), { at: now(), result, message: step.direction }] } });
          }
          if (step.direction?.includes('本周已无邀请次数')) { update({ inviteLimit: nextThursdayMorning(now()) }); break; }
          if (plugin || step.data || unresolved || step.direction?.includes('已经邀请')) update({ invited: [...stored.invited, qq] });
          else return finish('鱼跃龙门邀请未确认');
        }
      }
      let helpHeight = lastHelpHeight;
      let helpLimit = lastHelpLimit;
      const pending = records(invites.inviteList);
      const mode = String(farm.actYylmAgreeModel ?? '0');
      const byPriority = (a: Row, b: Row) =>
        (rankOf.get(qqNumber(a.uin) ?? '') ?? Number.MAX_SAFE_INTEGER)
        - (rankOf.get(qqNumber(b.uin) ?? '') ?? Number.MAX_SAFE_INTEGER);
      const inListPending = pending.filter(row => qqs.has(qqNumber(row.uin) ?? '')).sort(byPriority);
      const nonListPending = pending.filter(row => !qqs.has(qqNumber(row.uin) ?? ''));
      const ordered = plugin ? [...nonListPending, ...inListPending] : [...inListPending, ...nonListPending];
      const seen = new Set<string>();
      let handled = false;
      for (const item of ordered) {
        if (!active()) break;
        const qq = qqNumber(item.uin);
        if (!qq || qq === ctx.qq || seen.has(qq) || (stored.helped[qq] ?? 0) > now()) continue;
        if (!plugin && (integer(item.status) !== 1 || helpHeight < 20 || helpLimit <= 0)) continue;
        const onList = qqs.has(qq);
        const apply = plugin ? (onList ? 1 : 2) : mode === '0' || onList ? 1 : mode === '2' ? 2 : 0;
        if (apply === 1 && gate.reserveSlotForPrimary && qq !== gate.primaryQq) {
          shortRetry = true;
          continue;
        }
        if (apply === 1 && (helpHeight < 20 || helpLimit <= 0)) {
          if (qq === gate.primaryQq && helpLimit > 0 && helpHeight < 20 && (integer(home.phy) ?? 0) > 0) shortRetry = true;
          continue;
        }
        if (!apply) continue;
        seen.add(qq);
        const step = await request(2231013, { frienduin: qq, apply }, `鱼跃龙门${apply === 1 ? '同意' : '拒绝'}助力 ${qq}`);
        if (step.data) {
          handled = true;
          if (apply === 1) {
            helpHeight = integer(step.data.helpHeight) ?? helpHeight - 20;
            helpLimit = integer(step.data.helpTimesLimit) ?? helpLimit - 1;
          }
          update({ helped: { ...stored.helped, [qq]: nextThursdayMorning(now()) } });
          if (plugin) {
            const list = apply === 1 ? 'accepted' : 'refused';
            updatePanel({ [list]: [...new Set([...panel()[list], qq])] });
          }
          if (apply === 1 && qq === gate.primaryQq) {
            gate = evaluatePrimaryPriorityGate(ctx.dragonGateCoordinator, rawList, ctx.qq, period.start, now(), stored.helped);
          }
        } else if (step.direction?.includes('本周已为好友助力过')) {
          update({ helped: { ...stored.helped, [qq]: nextThursdayMorning(now()) } });
          if (qq === gate.primaryQq) {
            gate = evaluatePrimaryPriorityGate(ctx.dragonGateCoordinator, rawList, ctx.qq, period.start, now(), stored.helped);
          }
        } else if (step.direction?.includes('无法接受助力') || unresolved) {
          update({ helped: { ...stored.helped, [qq]: midnight + 86_400 + chinaOffset } });
          break;
        } else if (!plugin) return finish('鱼跃龙门助力未确认');
      }
      lastHelpHeight = helpHeight;
      lastHelpLimit = helpLimit;
      if (plugin && handled && active()) {
        const refreshed = (await request(2231011)).data;
        const requested = readPanelList('requests', refreshed?.inviteList);
        lastRequests = requested;
        if (refreshed) await loadNames(requested);
      }
    }

    if (plugin && farm.mpDragonJump) await jump();
    reportCoordinatorState(lastRequests, lastHelpLimit, lastHelpHeight, integer(home.phy));
    if (plugin ? farm.mpDragonHeightGift : farm.actYylmAutoGet) {
      const height = integer(home.height) ?? 0;
      let mark = digits(home.getDoorGiftFlag);
      for (const gift of period.heights) {
        if (!active() || mark === undefined) break;
        if (height < gift.height || mark.at(-gift.id) === '1') continue;
        const doClaim = async () => {
          const received = (await request(2231005, { id: gift.id }, `鱼跃龙门领取 ${gift.height} 米奖励`)).data;
          if (received) {
            mark = digits(received.getDoorGiftFlag) ?? mark;
            return true;
          }
          return false;
        };
        if (ctx.claims) {
          const rewardKey = `FarmYuYueLongMen:${period.start}:height:${gift.id}`;
          await ctx.claims.execute(
            rewardKey,
            async () => (mark?.at(-gift.id) === '1' ? 'claimed' : 'available'),
            async () => {
              const ok = await doClaim();
              return { ok, actions: ok ? 1 : 0, summary: ok ? `鱼跃龙门${gift.height}米奖励` : '鱼跃龙门高度奖励跳过', authExpired };
            },
          );
        } else if (!await doClaim() && !plugin) {
          return finish('鱼跃龙门高度奖励未确认');
        }
      }
    }
    if (plugin ? farm.mpDragonRankGift : farm.actYylmAutoGetRankGift) {
      const rank = (await request(2231004)).data;
      if (integer(rank?.getRankGiftFlag) === 0) {
        if (ctx.claims) {
          const rewardKey = `FarmYuYueLongMen:${period.start}:rank`;
          await ctx.claims.execute(
            rewardKey,
            async () => (integer(rank?.getRankGiftFlag) === 0 ? 'available' : 'claimed'),
            async () => {
              const res = await request(2231008, {}, '鱼跃龙门领取助力排行奖励');
              const ok = Boolean(res.data);
              return { ok, actions: ok ? 1 : 0, summary: ok ? '鱼跃龙门助力排行奖励' : '鱼跃龙门排行奖励跳过', authExpired };
            },
          );
        } else {
          await request(2231008, {}, '鱼跃龙门领取助力排行奖励');
        }
      }
    }
    return finish('鱼跃龙门巡检完成', shortRetry ? Math.min(now() + interval, now() + DRAGON_GATE_COORD_RETRY_SEC) : now() + interval);
  } finally {
    runningAccounts.delete(ctx.qq);
  }
}
