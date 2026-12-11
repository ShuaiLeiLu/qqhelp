import type { FarmOptions } from '../../config.js';
import type { CgiReply } from '../../qq/cgi.js';

export const FERTILIZER_SECONDS: Readonly<Record<number, number>> = {
  1: 3600, 2: 9000, 3: 19800, 7: 28800,
  30: 3600, 31: 9000, 32: 19800, 33: 28800,
  36: 9000, 37: 19800, 38: 28800,
};

// Farm Helper 0.7.5 config.jsc, decoded offsets 0x10cb and 0x114b–0x14ac.
export const FIXED_SEED_GROUPS: Readonly<Record<string, readonly number[]>> = {
  '#1': [6085, 6112, 6119, 6120, 6113, 6114, 6115, 6116, 6117, 6118],
  '#3': [2, 3, 4, 5, 6, 7, 8, 9, 10, 14, 27, 37, 42, 48, 49, 50, 51, 52, 63, 65, 68, 70, 71, 77, 96, 97, 98, 99, 100, 305, 306],
  '#4': [
    1, 4, 5, 7, 10, 11, 13, 14, 15, 16, 17, 19, 21, 22, 23, 27, 29, 33, 34, 35, 37, 38, 39, 42, 47, 48, 49, 51,
    53, 54, 56, 57, 58, 61, 68, 70, 74, 75, 76, 77, 78, 79, 80, 83, 84, 85, 86, 87, 89, 90, 95, 97, 98,
    210, 211, 212, 228, 251, 253, 266, 268, 302, 304, 305, 308, 413, 747, 966, 969, 1017, 1018, 1019,
    1038, 1044, 1050, 1060, 1471, 1472, 1475, 1477,
  ],
  '#5': [
    3, 4, 7, 10, 16, 17, 21, 22, 33, 34, 35, 37, 38, 39, 42, 48, 51, 53, 54, 55, 56, 57, 58, 60, 61, 68, 72, 74,
    75, 76, 77, 78, 79, 80, 83, 84, 85, 86, 87, 89, 90, 95, 97, 98,
    210, 211, 212, 228, 251, 253, 266, 268, 302, 304, 305, 308, 413, 747, 966, 969, 1017, 1018, 1019,
    1038, 1044, 1050, 1060, 1471, 1472, 1475, 1477,
  ],
};
const NUMBER_LIST = '(?:\\d+(?:[ ,.;，；]\\d+)*|\\d+-\\d+)';
const STAGE_RULE = new RegExp(`^${NUMBER_LIST}[:：]${NUMBER_LIST}[:：]${NUMBER_LIST}[:：=]\\d+$`);
const PREHARVEST_RULE = new RegExp(`^${NUMBER_LIST}[:：]${NUMBER_LIST}[:：=]\\d+$`);

type Match = (value: number) => boolean;
type Data = Record<string, unknown>;
interface PlantRule { land: Match; seeds: string[] }
interface FertilizerRule { raw: string; land: Match; season: Match; step?: Match; tool: number }
interface VipRule {
  plant: string[];
  stage: string[];
  preharvest: string[];
  buySeed: boolean;
  refuseHarvest: boolean;
  refuseScarify: boolean;
  harvestDelay: number;
}

export interface FarmHelperVipState {
  uid: string;
  delayExpiresAt: number;
  harvest: Record<number, number>;
  stage: Record<number, string>;
  preharvest: Record<number, string>;
}

export const EMPTY_FARM_HELPER_VIP_STATE: FarmHelperVipState = {
  uid: '', delayExpiresAt: 0, harvest: {}, stage: {}, preharvest: {},
};

interface VipRoundContext {
  uid: string;
  call: (channel: 'nc' | 'ncf', endpoint: string, fields: Record<string, string | number>) => Promise<CgiReply>;
  now: () => number;
  cropGrowth: (crop: number) => readonly number[] | undefined;
  timeCropIds?: readonly number[];
  active: () => boolean;
  load: () => FarmHelperVipState;
  save: (state: FarmHelperVipState) => void;
  onAction: (label: string) => void;
}

export interface FarmHelperVipResult {
  ok: boolean;
  actions: number;
  summary: string;
  authExpired?: boolean;
  nextWake?: number;
}

const record = (data: unknown): Data => data && typeof data === 'object' ? data as Data : {};
const rows = (data: unknown): Data[] => Array.isArray(data) ? data.map(record) : [];
const hasCode = (value: unknown, expected: number) => value === expected || value === String(expected);
const pluginLines = (value: unknown) => Array.isArray(value) ? value.filter((line): line is string => typeof line === 'string') : [];
const formLines = (value: string) => (value || '').split(/[\r\n|]+/).map(line => line.trim()).filter(Boolean);

export function farmHelperVipRule(rule: Data): VipRule | undefined {
  if (rule.farm_enable === false) return undefined;
  return {
    plant: pluginLines(rule.vip_plant), stage: pluginLines(rule.vip_fertilize), preharvest: pluginLines(rule.vip_preharvest_fertilize),
    buySeed: Boolean(rule.farm_buy_seed), refuseHarvest: Boolean(rule.harvest_refuse), refuseScarify: Boolean(rule.scarify_refuse),
    harvestDelay: rule.farm_use_bronzeglove || rule.farm_use_goldglove ? 0 : Math.max(0, Number(rule.harvest_delay) || 0),
  };
}

export function legacyFarmHelperVipRule(farm: FarmOptions): VipRule | undefined {
  const plant = formLines(farm.vipLandPlantRules)
    .flatMap(line => line.split(/[;；](?=\s*\d+(?:-\d+)?\s*=)/))
    .map(line => line.replace(/^\s*(\d+)\s*-\s*(\d+)\s*=/, (_, start, end) =>
      `${Math.min(Number(start), Number(end))}-${Math.max(Number(start), Number(end))}=`));
  const stage = formLines(farm.fertilizeVipRules);
  const preharvest = formLines(farm.fertilizeVipPreHarvestRules);
  if (!plant.length && !stage.length && !preharvest.length) return undefined;
  return {
    plant, stage, preharvest, buySeed: farm.vipLandAutoBuySeeds, refuseHarvest: false, refuseScarify: false,
    harvestDelay: farm.noHarvest ? Math.max(0, farm.noHarvestMinutes * 60) : 0,
  };
}

function numericMatch(text: string): Match {
  if (text.includes('-')) {
    const [start, end] = text.split('-').map(Number);
    return (value) => value >= Math.min(start, end) && value <= Math.max(start, end);
  }
  const ids = new Set(text.split(/[ ,.;，；]/).map(Number).filter(value => value > 0));
  return (value) => ids.has(value);
}

function fertilizerRule(raw: string, stage: boolean): FertilizerRule | undefined {
  if (!(stage ? STAGE_RULE : PREHARVEST_RULE).test(raw)) return undefined;
  const parts = raw.split(/[:：=]/);
  const tool = Number(parts.at(-1));
  if (!FERTILIZER_SECONDS[tool] || parts.slice(0, -1).some(part => !part.includes('-') && !/[1-9]/.test(part))) return undefined;
  return { raw, land: numericMatch(parts[0]), season: numericMatch(parts[1]), step: stage ? numericMatch(parts[2]) : undefined, tool };
}

function plantRules(lines: string[]): PlantRule[] {
  return lines.flatMap<PlantRule>(line => {
    const [slots, seeds, extra] = line.split('=');
    if (seeds === undefined || extra !== undefined) return [];
    const [start, end = start] = slots.split('-').map(Number);
    return [{ land: (id) => id >= start && id <= end, seeds: seeds.split(/[ ,.;，；]/).filter(Boolean) }];
  }).reverse();
}

function seedGroups(bag: Data[], jieqi: Data[], advanced: Data[], timeCropIds?: readonly number[]): Record<string, readonly number[]> {
  const seasonal: number[] = [];
  for (const item of [...jieqi].reverse()) {
    const id = Number(item.id);
    if (id <= 0 || !Number.isSafeInteger(id)) continue;
    if (Number(item.count) >= 4) seasonal.unshift(id);
    else seasonal.push(id);
  }
  const advancedIds = [...new Set(advanced.map(item => Number(item.id)).filter(id => id > 0))];
  const timeSeeds = timeCropIds ?? FIXED_SEED_GROUPS['#1'];
  const excluded = new Set([...timeSeeds, ...seasonal, ...advancedIds]);
  const unlit = bag.filter(item => Number(item.amount) > 0 && Number(item.harvestNumber || 0) === 0
    && !excluded.has(Number(item.cId))).map(item => Number(item.cId));
  return { ...FIXED_SEED_GROUPS, '#1': timeSeeds, '#2': seasonal, '#6': advancedIds, '#8': unlit };
}

export async function runFarmHelperVipRound(rule: VipRule, ctx: VipRoundContext): Promise<FarmHelperVipResult> {
  const notes: string[] = [];
  let actions = 0;
  const now = ctx.now();
  const soonest = [now + 1860, Math.floor(now / 3600) * 3600 + 3660];
  const result = (message?: string, stopped?: CgiReply): FarmHelperVipResult => ({
    ok: message === undefined, actions, summary: [...notes, ...(message ? [message] : [])].join(' · ') || 'VIP土地巡检完成',
    authExpired: stopped?.authExpired,
    nextWake: stopped?.banUntil || stopped?.freqCooldownUntil
      ? Math.ceil(Math.max(stopped.banUntil || 0, stopped.freqCooldownUntil || 0) / 1000)
      : message ? ctx.now() + 900 : Math.min(...soonest),
  });
  if (!ctx.active()) return result('VIP土地工作已暂停');
  const stage = rule.stage.map(line => fertilizerRule(line, true)).reverse();
  const preharvest = rule.preharvest.map(line => fertilizerRule(line, false));
  if (stage.includes(undefined) || preharvest.includes(undefined)) return result('VIP土地施肥规则格式或化肥编号有误');
  const plants = plantRules(rule.plant);
  const bagReply = await ctx.call('ncf', 'cgi_farm_getuserseed', { mod: 'repertory', act: 'getUserSeed' });
  const halted = (reply: CgiReply) => Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
  if (!bagReply.ok || halted(bagReply) || !Array.isArray(bagReply.data)) return result(`读取种子和化肥背包失败：${bagReply.message}`, bagReply);
  const bag = rows(bagReply.data);
  const groupKeys = new Set(plants.flatMap(({ seeds }) => seeds));
  let seasonal: Data[] = [];
  let advanced: Data[] = [];
  if (groupKeys.has('#2') || groupKeys.has('#8')) {
    if (!ctx.active()) return result('VIP土地工作已暂停');
    const reply = await ctx.call('nc', 'cgi_farm_seedhb', { act: 9 });
    if (!reply.ok || halted(reply) || !hasCode(record(reply.data).ecode, 0)) return result(`读取本期节气种子失败：${reply.message}`, reply);
    seasonal = rows(record(reply.data).seedList);
  }
  if (groupKeys.has('#6') || groupKeys.has('#8')) {
    if (!ctx.active()) return result('VIP土地工作已暂停');
    const reply = await ctx.call('nc', 'cgi_farm_seedhb', { act: 17 });
    if (halted(reply)) return result(reply.message, reply);
    if (reply.ok && hasCode(record(reply.data).ecode, 0)) advanced = rows(record(reply.data).advanceSeedList);
    else if (groupKeys.has('#8')) return result(`读取本期高级种子失败：${reply.message}`, reply);
  }
  const groups = seedGroups(bag, seasonal, advanced, ctx.timeCropIds);
  const seeds = new Map<number, number>();
  const tools = new Map<number, number>();
  for (const item of bag) {
    const seed = Number(item.cId);
    const tool = Number(item.tId);
    if (seed > 0 && !seeds.has(seed)) seeds.set(seed, Number(item.amount) || 0);
    if (Number(item.type) === 3 && FERTILIZER_SECONDS[tool]) tools.set(tool, Number(item.amount) || 0);
  }
  if (!ctx.active()) return result('VIP土地工作已暂停');
  const home = await ctx.call('nc', 'query', { act: '2033006' });
  const homeData = record(home.data);
  if (!home.ok || halted(home) || !hasCode(homeData.ecode, 0) || !Array.isArray(homeData.newland)) {
    return result(`读取VIP土地失败：${home.message}`, home);
  }

  const saved = ctx.load();
  const mine = saved.uid === ctx.uid ? saved : EMPTY_FARM_HELPER_VIP_STATE;
  const state: FarmHelperVipState = {
    uid: ctx.uid, delayExpiresAt: mine.delayExpiresAt, harvest: mine.delayExpiresAt > now ? { ...mine.harvest } : {},
    stage: { ...mine.stage }, preharvest: { ...mine.preharvest },
  };
  const exchange = (act: string, fields: Record<string, number>) => ctx.call('nc', 'exchange', { act, ...fields });
  const success = (reply: CgiReply) => reply.ok && hasCode(record(reply.data).code, 1);
  const responseKnown = (reply: CgiReply, key: 'code' | 'ecode') => {
    const value = record(reply.data)[key];
    return (typeof value === 'number' && Number.isFinite(value)) || (typeof value === 'string' && /^-?\d+$/.test(value));
  };
  const done = (label: string) => {
    actions++;
    notes.push(label);
    soonest.push(ctx.now() + 3);
    if (ctx.active()) ctx.onAction(label);
  };
  const rejected = (label: string, reply: CgiReply) => notes.push(`${label}：${reply.message}`);
  for (const land of rows(homeData.newland)) {
    if (!ctx.active()) return result('VIP土地工作已暂停');
    const slot = Number(land.lanid);
    const crop = Number(land.cropId || 0);
    const status = Number(land.cropStatus || 0);
    if (!Number.isSafeInteger(slot) || slot <= 0 || crop === 1) continue;
    const label = `V${slot}`;
    if (status === 6 && !rule.refuseHarvest) {
      if (rule.harvestDelay > 0) {
        const plan = state.harvest[slot];
        const current = ctx.now();
        if (!plan || current < plan) {
          if (!plan) {
            state.harvest[slot] = current + rule.harvestDelay;
            state.delayExpiresAt = current + 86400;
            ctx.save(state);
          }
          soonest.push(state.harvest[slot]);
          continue;
        }
        delete state.harvest[slot];
        state.delayExpiresAt = current + 86400;
        ctx.save(state);
      }
      const reply = await exchange('2033004', { index: slot });
      if (halted(reply)) return result(reply.message, reply);
      if (!responseKnown(reply, 'code')) return result(`${label}收获未确认：${reply.message}`);
      if (success(reply)) done(`${label}收获`);
      else rejected(`${label}收获`, reply);
      continue;
    }
    if (status === 7 && !rule.refuseScarify) {
      const reply = await exchange('2033005', { id: slot });
      if (halted(reply)) return result(reply.message, reply);
      if (!responseKnown(reply, 'code')) return result(`${label}翻地未确认：${reply.message}`);
      if (success(reply)) done(`${label}翻地`);
      else rejected(`${label}翻地`, reply);
      continue;
    }
    if (!crop || status === 0) {
      const candidates = plants.find(plant => plant.land(slot))?.seeds ?? [];
      const ordered = candidates.flatMap(key => key.startsWith('#') ? groups[key] ?? [] : [Number(key)]);
      let seed = ordered.find(id => (seeds.get(id) || 0) > 0);
      const first = /^\d+$/.test(candidates[0] ?? '') ? Number(candidates[0]) : 0;
      if (!seed && rule.buySeed && Number.isSafeInteger(first) && first > 0) {
        const reply = await ctx.call('ncf', 'cgi_farm_buyseed', { act: 'buySeed', cId: first, number: 1 });
        if (halted(reply)) return result(reply.message, reply);
        if (!responseKnown(reply, 'ecode')) return result(`${label}补买种子未确认：${reply.message}`);
        if (reply.ok && hasCode(record(reply.data).ecode, 0)) {
          done(`${label}补买种子${first}`);
          seeds.set(first, 1);
          seed = first;
        } else rejected(`${label}补买种子${first}`, reply);
      }
      if (seed && ctx.active()) {
        const reply = await exchange('2033002', { landid: slot, crop_id: seed });
        if (halted(reply)) return result(reply.message, reply);
        if (!responseKnown(reply, 'code')) return result(`${label}播种未确认：${reply.message}`);
        if (success(reply)) {
          seeds.set(seed, Math.max(0, (seeds.get(seed) || 0) - 1));
          done(`${label}播种${seed}`);
        } else rejected(`${label}播种${seed}`, reply);
      }
      continue;
    }
    if (status <= 0 || status >= 6) continue;
    const harvests = Number(land.harvestTimes || land.j || 0);
    const season = harvests + 1;
    const elapsed = ctx.now() - Number(land.plantTime || 0);
    const growth = land.plantTime ? ctx.cropGrowth(crop) : undefined;
    const boundary = growth?.find(time => elapsed < time);
    const remain = boundary === undefined ? 0 : boundary - elapsed;
    if (remain > 0) soonest.push(ctx.now() + remain);
    const match = stage.find(entry => entry?.land(slot) && entry.season(season) && entry.step?.(status + 1));
    const stageKey = `${slot}:${season}:${status + 1}`;
    let tool = 0;
    let cacheKey = stageKey;
    if (match) {
      if (status === 4 && remain > FERTILIZER_SECONDS[match.tool]) soonest.push(ctx.now() + remain - FERTILIZER_SECONDS[match.tool]);
      if ((tools.get(match.tool) || 0) > 0 && state.stage[slot] !== stageKey
        && (status !== 4 || (remain > 0 && remain <= FERTILIZER_SECONDS[match.tool]))) tool = match.tool;
    } else {
      if (stage.length && state.stage[slot]) {
        delete state.stage[slot];
        ctx.save(state);
      }
      if (status < 5 && remain > 0) {
        for (const entry of preharvest) {
          if (!entry?.land(slot) || !entry.season(season) || (tools.get(entry.tool) || 0) <= 0) continue;
          const key = `${slot}:${season}:${entry.raw}`;
          if (state.preharvest[slot] === key) continue;
          const seconds = FERTILIZER_SECONDS[entry.tool];
          if (remain > seconds) {
            soonest.push(ctx.now() + remain - seconds);
            continue;
          }
          tool = entry.tool;
          cacheKey = key;
          break;
        }
      }
    }
    if (!tool) continue;
    const reply = await exchange('2033008', { id: slot, toolid: tool });
    if (halted(reply)) return result(reply.message, reply);
    if (success(reply) || /施过肥/.test(String(record(reply.data).direction || ''))) {
      if (ctx.active()) {
        (match ? state.stage : state.preharvest)[slot] = cacheKey;
        ctx.save(state);
      }
      if (success(reply)) {
        tools.set(tool, (tools.get(tool) || 0) - 1);
        done(`${label}${match ? '' : '收获前'}施肥${tool}`);
      }
    } else {
      if (!responseKnown(reply, 'code')) return result(`${label}施肥未确认：${reply.message}`);
      rejected(`${label}施肥${tool}`, reply);
    }
  }
  return result();
}
