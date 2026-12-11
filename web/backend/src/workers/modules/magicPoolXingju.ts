import { isRetryableError } from '../../qq/cgi.js';
import type { MagicXingjuItem } from '../../qq/gamedata.js';
import { experienceDay, experienceInteger as integer, experienceReply } from '../experience.js';
import type { SharedActivityClaims } from '../nativeContracts.js';
import type { NativeModuleContext } from '../nativeSubsystems.js';
import type { MagicPoolLResult } from './magicPoolL.js';

export type MagicXingjuContext = NativeModuleContext & { claims?: SharedActivityClaims };

async function delayedActivityRequest(
  ctx: NativeModuleContext,
  path: string,
  fields: Record<string, string | number>,
  read: boolean,
) {
  await new Promise((resolve) => setTimeout(resolve, 2000));
  return ctx.cgi.callShark('nc', path, fields, read ? 4 : 1);
}

export const EMPTY_XINGJU_JOURNAL = { owner: '', event: 0, field: '', value: -1 };
export type XingjuJournal = typeof EMPTY_XINGJU_JOURNAL;
export type XingjuJournalStore = { load: () => XingjuJournal; save: (state: XingjuJournal) => void };
export type XingjuRound = MagicPoolLResult & { nextAt: number; inactive?: boolean; cooldown?: boolean };

const runningAccounts = new Set<string>();
const auraPrice = 500;

/** 魔法池星聚与互动活动中心共用活动余额和共享领奖账本（INV-1）。 */
export async function runMagicXingju(ctx: MagicXingjuContext, mode: 'magic' | 'activities' | 'ring' = 'magic') {
  const now = ctx.farmNowSeconds ?? (() => Math.floor(Date.now() / 1000));
  const started = now();
  const period = ctx.magicPoolRewards?.xingju;
  const farm = ctx.farm;
  const plugin = mode === 'magic';
  const ring = mode === 'ring';
  let failed = false;
  const interval = Math.min(9999, Math.max(1, integer(farm.mpXingjuMinutes) ?? 60)) * 60;
  let actions = 0;
  let authExpired = false;
  let cooldown = false;
  let unresolved = false;
  const notes: string[] = [];
  const finish = (summary: string, inactive = false) => ({
    actions, authExpired, cooldown, unresolved, inactive, failed, nextAt: now() + interval,
    summary: [...notes, ...(unresolved ? ['等待活动首页确认上次写入'] : [])].join(' / ') || summary,
  });
  if (plugin && (!farm.mpAutoDailyModules || !farm.mpXingjuEnable)) return finish('汴梁星聚未开启');
  if (!period || started < period.start || started > period.end) return finish('汴梁星聚未在活动时段', true);
  if (!ctx.qq || runningAccounts.has(ctx.qq)) {
    failed = true;
    return finish('汴梁星聚同时已有本账号任务');
  }

  const owner = `${ctx.qq}/${ctx.uId || ctx.qq}`;
  const active = () => !authExpired && !cooldown && !unresolved && now() <= period.end && (ctx.magicRewardsActive?.() ?? true);
  const form: Record<string, string | number> = plugin ? { platform: 14, version: 1 } : { platform: 14 };
  const request = async (fields: Record<string, string | number>, label?: string) => {
    if (!active()) return;
    const dataFields = { ...form, ...fields };
    const reply = ring ? await delayedActivityRequest(ctx, 'cgi_common_activity', dataFields, !label)
      : await ctx.cgi.callShark('nc', 'cgi_common_activity', dataFields);
    authExpired ||= Boolean(reply.authExpired);
    cooldown ||= Boolean(reply.banUntil || reply.freqCooldownUntil);
    if (!active()) return;
    const code = integer((reply.data as Record<string, unknown> | null)?.ecode);
    const data = experienceReply(reply);
    if (code === undefined || isRetryableError(reply.data) || (code === 0 && !data)) {
      failed = true;
      if (label) unresolved = true;
      return;
    }
    if (code !== 0 || !data) { failed = true; return; }
    if (label) {
      actions++;
      notes.push(label);
      const detail = typeof data.s === 'string' ? data.s.replace(/\s+/g, ' ').trim() : '';
      ctx.log('farm', detail ? `${label}：${detail}` : label);
    }
    return data;
  };

  runningAccounts.add(ctx.qq);
  try {
    const home = await request({ act: 'ncslqy_index' });
    if (!home) return finish('汴梁星聚首页未确认');
    const clear = () => ctx.magicXingjuJournal?.save({ ...EMPTY_XINGJU_JOURNAL, owner, event: period.start });
    const journal = ctx.magicXingjuJournal?.load();
    if (journal?.owner === owner && journal.event === period.start && journal.field) {
      const current = integer(home[journal.field]);
      if (current === undefined || current === journal.value) {
        if (ring) unresolved = true;
        return finish('等待活动首页确认上次写入');
      }
      clear();
    }
    const write = async (fields: Record<string, string | number>, label: string, field: string) => {
      const value = integer(home[field]);
      if ((!ring && value === undefined) || !active()) return;
      if (value !== undefined) ctx.magicXingjuJournal?.save({ owner, event: period.start, field, value });
      const reply = await request(fields, label);
      if (active()) clear();
      return reply;
    };
    const update = (reply: Record<string, unknown>) => {
      for (const key of Object.keys(home)) if (Object.hasOwn(reply, key)) home[key] = reply[key];
    };
    const gift = async (id: 1 | 2) => {
      const flag = `b${id}`;
      if (integer(home[flag]) !== 0) return true;
      if (!ring && id === 2 && (integer(home.tool1) ?? 0) < auraPrice) return true;
      const runBuy = async () => {
        const bought = await write({ act: 'ncslqy_buy', id }, id === 1 ? '汴梁星聚免费礼包' : '汴梁星聚购买气韵礼包', flag);
        if (!bought) return false;
        if (plugin) update(bought);
        home[flag] = Math.max(1, integer(bought[flag]) ?? 1);
        return true;
      };
      if (!ctx.claims) return runBuy();
      const rewardKey = `Farm30XingJuBianLiang:${experienceDay(now())}:gift:${id}`;
      let ok = false;
      await ctx.claims.execute(
        rewardKey,
        async () => (integer(home[flag]) === 0 ? 'available' : 'claimed'),
        async () => {
          ok = await runBuy();
          return { ok, actions: ok ? 1 : 0, summary: ok ? `汴梁星聚礼包#${id}` : '汴梁星聚礼包跳过', authExpired };
        },
      );
      return ok || integer(home[flag]) !== 0;
    };
    const draw = async () => {
      let tickets = integer(home.tool) ?? 0;
      // 互动活动分支逐次单抽，魔法池分支优先耗用十张。
      for (let tries = 0; tickets > 0 && active() && (plugin || tries < 100); tries++) {
        const ten = plugin && tickets >= 10;
        const drawn = await write({ act: 'ncslqy_draw', type: ten ? 2 : 1 }, `汴梁星聚${ten ? '十连抽' : '单抽'}`, 'tool');
        if (!drawn) return false;
        update(drawn);
        tickets = ring ? integer(home.tool) ?? 0 : Math.min(tickets - (ten ? 10 : 1), integer(home.tool) ?? tickets);
        home.tool = tickets;
      }
      return active();
    };
    const cumulative = async () => {
      const ids = period.cumulative.map((_, index) => index);
      if (plugin) ids.reverse();
      for (const index of ids) {
        if (!active()) return false;
        const threshold = period.cumulative[index];
        const mask = integer(home.totallimit);
        const bit = 1 << index;
        if (threshold < 0) continue;
        if (ring ? Number(home.tool) < threshold || home.tool == null
          : (integer(home.total) ?? -1) < threshold || mask === undefined || (mask & bit) !== 0) continue;
        const runClaim = async () => {
          const claimed = await write({ act: 'ncslqy_cal', id: index + 1 }, `汴梁星聚累抽 ${threshold} 奖励`, 'totallimit');
          if (claimed && !ring) {
            update(claimed);
            home.totallimit = (integer(home.totallimit) ?? mask ?? 0) | (mask ?? 0) | bit;
          }
          return Boolean(claimed);
        };
        let claimedOk = false;
        if (ctx.claims) {
          const rewardKey = `Farm30XingJuBianLiang:${period.start}:cumulative:${index + 1}`;
          await ctx.claims.execute(
            rewardKey,
            async () => {
              const cur = integer(home.totallimit);
              return cur !== undefined && (cur & bit) !== 0 ? 'claimed' : 'available';
            },
            async () => {
              claimedOk = await runClaim();
              return { ok: claimedOk, actions: claimedOk ? 1 : 0, summary: claimedOk ? `汴梁星聚累抽${threshold}` : '汴梁星聚累抽跳过', authExpired };
            },
          );
        } else {
          claimedOk = await runClaim();
        }
        if (!claimedOk && !plugin && !ctx.claims) return false;
      }
      return active();
    };

    if (plugin) {
      if (farm.mpXingjuDraw) await draw();
      if (farm.mpXingjuCumulative) await cumulative();
      if (farm.mpXingjuFree) await gift(1);
      if (farm.mpXingjuAuraBuy) await gift(2);
    } else {
      if (!await gift(1) || (farm.actXingjuExchange500 && !await gift(2))) return finish('汴梁星聚礼包未确认');
      if (farm.activityAutoLottery && !await draw()) return finish('汴梁星聚抽奖未确认');
      if (!await cumulative()) return finish('汴梁星聚累抽奖励未确认');
    }

    const exchangeAt = Math.floor((period.end + 28_800) / 86_400) * 86_400 - 28_800 + (plugin ? 12 : 20) * 3600;
    const exchangeAllowed = plugin ? farm.mpXingjuExchange : farm.activityAutoExchange && farm.actXingjuExchange;
    if (!active() || !exchangeAllowed || now() < exchangeAt) return finish('汴梁星聚巡检完成');

    const eligible = (item: MagicXingjuItem) => {
      const used = integer(home[`s${item.id}`]);
      return used !== undefined && used >= 0 && used < item.limit && (integer(home.score) ?? -1) >= item.price;
    };
    const exchange = async (item: MagicXingjuItem) => {
      const balance = integer(home.score) ?? 0;
      const field = `s${item.id}`;
      const used = integer(home[field]) ?? 0;
      const redeemed = await write({ act: 'ncslqy_ex', id: item.id }, `汴梁星聚兑换 ${item.name}`, field);
      if (!redeemed) return false;
      update(redeemed);
      if (ring) return true;
      home.score = Math.min(balance - item.price, integer(home.score) ?? balance);
      home[field] = Math.max(used + 1, integer(home[field]) ?? used);
      return true;
    };
    if (plugin) {
      for (const key of farm.mpXingjuItems ?? []) {
        const item = period.shop.find(item => item.key === key);
        if (!item) continue;
        while (active() && eligible(item)) if (!await exchange(item)) break;
      }
    } else {
      for (let i = 0; i < 100 && active(); i++) {
        const item = period.shop.find(eligible);
        if (!item || !await exchange(item)) break;
      }
    }
    return finish('汴梁星聚巡检完成');
  } finally {
    runningAccounts.delete(ctx.qq);
  }
}
