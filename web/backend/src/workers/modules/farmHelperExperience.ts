import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import { experienceInteger as integer, experienceReply } from '../experience.js';
import { farmGrassSeedCount } from './farmLandMenu.js';
import { isLegacyVipLand } from './farmVip.js';

export type FarmHelperExpMode = 'last_land' | 'after_scarify';
export interface FarmHelperExpResult { ok: boolean; actions: number; summary: string; capped?: boolean; authExpired?: boolean }
type Row = Record<string, unknown>;

const GRASS = 40;
const PURCHASE_SIZE = 99;
const MAX_ROUNDS = 75;

export function farmHelperExpMode(value: unknown): FarmHelperExpMode | undefined {
  if (value === 'last_land' || value === 'after_scarify') return value;
}

export interface FarmHelperExpPlot { place: number; crop: number; stage: number }

export function farmHelperExpPlot(home: Row, mode: FarmHelperExpMode, requested?: number): FarmHelperExpPlot | undefined {
  const rows = home.farmlandStatus;
  if (!Array.isArray(rows)) return;
  const separateVipSlots = Array.isArray(home.newland);
  const plots = rows.flatMap((row, place): FarmHelperExpPlot[] => {
    const crop = integer(row?.a);
    const stage = integer(row?.b);
    if (crop === undefined || crop < 0 || stage === undefined || stage < 0 || isLegacyVipLand(row, separateVipSlots)) return [];
    return [{ place, crop, stage }];
  });
  if (mode === 'last_land') {
    const last = plots.at(-1);
    return requested === undefined || last?.place === requested ? last : undefined;
  }
  return requested === undefined
    ? plots.find(plot => plot.crop > 0 && plot.stage === 7)
    : plots.find(plot => plot.place === requested && plot.crop === 0);
}

interface FarmHelperExperience {
  cgi: Pick<CgiClient, 'callShark' | 'getUserSeed'>;
  owner: string;
  home: Row;
  plot: FarmHelperExpPlot;
  seedPrice: number | undefined;
  seedLocked: () => boolean;
  active: () => boolean;
  check: (reply: CgiReply) => boolean;
  onCap: () => void;
  wait?: (ms: number) => Promise<unknown>;
}

/** 农场助手 0.7.5 的 expFarmingLoop。单独保留该插件的补购数量、动作表单和续派规则。 */
export async function runFarmHelperExperience(ctx: FarmHelperExperience): Promise<FarmHelperExpResult> {
  const { cgi, owner, plot } = ctx;
  let actions = 0;
  let gained = 0;
  let authExpired = false;
  let capped = false;
  const user = ctx.home.user as Row | undefined;
  let balance = integer(user?.money ?? ctx.home.money);
  const finish = (ok: boolean, summary: string) => ({
    ok, actions, summary: `${plot.place + 1}号地牧草刷经验${summary}${gained ? `，已确认经验 +${gained}` : ''}`, capped, authExpired,
  });
  const usable = () => ctx.active() && !ctx.seedLocked();
  const checked = (reply: CgiReply) => {
    authExpired ||= Boolean(reply.authExpired);
    return ctx.check(reply) && ctx.active();
  };
  const reason = (reply: CgiReply) => {
    const data = reply.data as Row | null;
    return String(data?.direction ?? reply.message ?? '');
  };
  const cap = () => {
    capped = true;
    ctx.onCap();
  };
  const fields = { mod: 'farmlandstatus', place: plot.place, ownerId: owner, v_client: 1 };
  const landReply = (reply: CgiReply, kind: 'scarify' | 'planting') => {
    if (!reply.ok || isRetryableError(reply.data)) return;
    const data = Array.isArray(reply.data)
      ? reply.data.find(row => integer(row?.farmlandIndex) === plot.place) as Row | undefined
      : reply.data as Row | null;
    if (!data || typeof data !== 'object') return;
    if (data.farmlandIndex !== undefined && integer(data.farmlandIndex) !== plot.place) return;
    if (integer(data.code) === 1 || (kind === 'scarify' ? 'term24SkillData' in data : 'planttime' in data)) return data;
  };
  const clear = async (repeat: boolean, finished: boolean) => {
    for (let attempt = 0; attempt < (repeat ? 3 : 1) && usable(); attempt++) {
      if (!finished && attempt) await (ctx.wait?.(attempt * 1000) ?? new Promise(resolve => setTimeout(resolve, attempt * 1000)));
      if (!usable()) break;
      const reply = await cgi.callShark('nc', 'cgi_farm_plant', { ...fields, act: 'scarify' });
      if (!checked(reply)) return { ok: false, message: '铲地结果待回读' };
      if (landReply(reply, 'scarify')) {
        actions++;
        return { ok: true, message: '' };
      }
      if (isRetryableError(reply.data) || !reply.data || typeof reply.data !== 'object') return { ok: false, message: '铲地结果待回读' };
      if (!finished && /上限|已满/.test(reason(reply))) {
        cap();
        return { ok: false, message: '今日经验已达上限' };
      }
      const code = integer((reply.data as Row).code ?? (reply.data as Row).ecode);
      if (code === undefined || code === 1) return { ok: false, message: '铲地结果待回读' };
    }
    return { ok: false, message: '铲地未成功' };
  };
  const readSeeds = async () => {
    const reply = await cgi.getUserSeed();
    return checked(reply) && reply.ok && Array.isArray(reply.data) ? farmGrassSeedCount(reply.data, true) : undefined;
  };
  if (!usable() || !owner) return finish(false, '已停止或牧草已锁定');
  if (plot.crop > 0) {
    const cleared = await clear(false, false);
    if (!cleared.ok) return finish(capped, `停止，${cleared.message}`);
  }
  let seeds = await readSeeds();
  if (seeds === undefined) return finish(false, '停止，牧草库存未确认或已锁定');
  for (let round = 0; round < MAX_ROUNDS && usable(); round++) {
    if (seeds <= 0) {
      if (!ctx.seedPrice || balance === undefined || balance < ctx.seedPrice * PURCHASE_SIZE) {
        return finish(false, '停止，无法确认购买 99 粒牧草所需金币');
      }
      const buy = await cgi.callShark('ncf', 'cgi_farm_buyseed', { mod: 'repertory', act: 'buySeed', cId: GRASS, number: PURCHASE_SIZE });
      if (!checked(buy) || integer(experienceReply(buy)?.ecode) !== 0) return finish(false, '停止，购买牧草未确认');
      actions++;
      balance -= Math.abs(integer((buy.data as Row).total) ?? ctx.seedPrice * PURCHASE_SIZE);
      seeds = await readSeeds();
      if (!seeds) return finish(false, '停止，牧草补货未确认');
    }
    if (!usable()) break;
    const reply = await cgi.callShark('nc', 'cgi_farm_plant', { ...fields, act: 'planting', cId: GRASS });
    if (!checked(reply)) return finish(false, '停止，播种结果待回读');
    const planted = landReply(reply, 'planting');
    if (!planted) {
      const message = reason(reply);
      if (!isRetryableError(reply.data) && /上限|已满/.test(message)) {
        cap();
        return finish(true, '已达今日上限');
      }
      return finish(false, message && message !== 'ok' ? `停止，${message}` : '停止，播种结果待回读');
    }
    actions++;
    seeds--;
    const exp = integer(planted.exp) ?? 0;
    if (exp <= 0) cap();
    else gained += exp;
    const cleared = await clear(true, capped);
    if (!cleared.ok) return finish(capped && cleared.message === '今日经验已达上限', `停止，${cleared.message}`);
    if (capped) return finish(true, '已达今日上限，训练牧草已清理');
  }
  return usable() ? finish(true, '完成本轮 75 次种铲') : finish(false, '已停止');
}
