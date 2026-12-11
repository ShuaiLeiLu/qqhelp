import { farmPluginRequest, waitingForFarmScan } from './farmPlugin/requests.js';
import { AutomaticWorkSuspended, type CgiClient, type CgiReply } from '../qq/cgi.js';
import type { CropInfo } from '../qq/gamedata.js';
import { experienceInteger as integer, experienceReply } from '../workers/experience.js';
import { essenceRecord as record, parseEssenceSlots, withEssenceWork } from '../workers/modules/seedEssence.js';
import { seedMixHistory } from '../workers/modules/seedMix.js';

// Union of FOOD_MATERIAL_IDS (cropRepo.jsc) and YSJ_JGF_IDS (farm/common.jsc).
const excludedSeedIds = [
  1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 14, 15, 16, 17, 19, 20, 21, 22, 23, 24, 27, 29,
  33, 34, 35, 37, 38, 39, 40, 42, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 60, 61, 63, 65,
  68, 70, 71, 72, 74, 75, 76, 77, 78, 79, 80, 83, 84, 85, 86, 87, 89, 90, 95, 96, 97, 98, 99, 100,
  199, 201, 202, 203, 204, 205, 208, 209, 210, 211, 212, 226, 227, 228, 229, 235, 242, 243, 244, 246,
  247, 249, 250, 251, 253, 262, 264, 266, 268, 269, 301, 302, 304, 305, 306, 308, 371, 380, 410, 413,
  461, 463, 466, 467, 468, 469, 471, 703, 704, 706, 707, 747, 933, 934, 966, 969, 981, 983, 984, 985,
  1016, 1017, 1018, 1019, 1038, 1044, 1050, 1060, 1205, 1211, 1252, 1258, 1471, 1472, 1475, 1477,
  6112, 6113, 6114, 6115, 6116, 6117, 6118, 6119, 6120, 6236, 6263,
];

interface SharkSeedEssenceContext {
  cgi: Pick<CgiClient, 'callShark'>;
  owner: () => { uid: string; qq: string };
  crops: () => readonly Pick<CropInfo, 'id' | 'name'>[];
  now: () => number;
  log: (message: string) => void;
  noteAction: (label: string) => void;
}

type EssenceSource = 'desktop' | 'shark01';

export interface SharkSeedEssenceResult {
  actions: number;
  ok: boolean;
  summary: string;
  stopped?: CgiReply;
}

function stoppedByServer(reply: CgiReply): boolean {
  return Boolean(reply.authExpired || reply.banUntil || reply.freqCooldownUntil);
}

function contents(value: unknown): Record<string, unknown>[] {
  if (!Array.isArray(value)) return [];
  return value.map(record).filter((item): item is Record<string, unknown> => item !== undefined);
}

export class SharkSeedEssenceRunner {
  private running = false;
  private lastTime?: number;

  constructor(private readonly context: SharkSeedEssenceContext) {}

  async run(rule: Record<string, unknown>, manual = false, source: EssenceSource = 'desktop'): Promise<SharkSeedEssenceResult> {
    if (!rule.enable_sfm) return { actions: 0, ok: true, summary: '种子精华未开启' };
    if (this.running) return { actions: 0, ok: true, summary: '种子精华本轮执行中' };
    if (!manual && waitingForFarmScan(this.lastTime, this.context.now(), rule.sfm_interval, 30)) {
      return { actions: 0, ok: true, summary: '种子精华等待下次扫描' };
    }
    this.running = true;
    try {
      return await withEssenceWork(this.context.cgi, () => this.pass(rule, source));
    } catch (error) {
      if (error instanceof AutomaticWorkSuspended) throw error;
      return { actions: 0, ok: false, summary: error instanceof Error ? error.message : String(error) };
    } finally {
      this.lastTime = this.context.now();
      this.running = false;
    }
  }

  private async pass(rule: Record<string, unknown>, source: EssenceSource): Promise<SharkSeedEssenceResult> {
    const { cgi, now, log, noteAction } = this.context;
    const { uid, qq } = this.context.owner();
    const excluded = new Set(excludedSeedIds);
    let stopped: CgiReply | undefined;
    let harvested = 0;
    let planted = 0;
    let sold = 0;
    const result = (summary: string, ok = !stopped): SharkSeedEssenceResult =>
      ({ actions: harvested + planted + Number(sold > 0), ok, summary, stopped });
    const interruption = () => stopped ? result(stopped.message) : undefined;
    const read = async (channel: 'nc' | 'ncf', path: string, params: Record<string, string | number>) => {
      const reply = await farmPluginRequest(cgi, channel, path, params);
      if (stoppedByServer(reply)) stopped = reply;
      return reply;
    };
    const change = async (params: Record<string, string | number>, label: string) => {
      const reply = await read('nc', 'cgi_farm_essence', params);
      const data = record(reply.data);
      const ecode = integer(data?.ecode);
      if (!stopped && source === 'shark01' && params.act === 'harvest' && data && !Object.hasOwn(data, 'ecode')) {
        // passSeedFuse retains the occupied slot and only credits confirmed harvests.
        log(`${label}未确认（缺少 ecode）`);
        return;
      }
      if (ecode === undefined) stopped = reply;
      if (!stopped && reply.ok && ecode === 0) {
        noteAction(label);
        return data;
      }
      log(`${label}失败：${reply.message || data?.direction || '结果未确认'}`);
    };

    const timeShop = await read('nc', 'query', { act: 2280001, shopid: 1 });
    if (stopped) return result(timeShop.message);
    for (const row of contents(experienceReply(timeShop)?.shop)) {
      const id = integer(row.itemid);
      if (id) excluded.add(id);
    }
    const season = await read('nc', 'cgi_farm_seedhb', { act: 9, uinY: qq, uIdx: uid });
    if (stopped) return result(season.message);
    for (const row of contents(experienceReply(season)?.seedList)) {
      const id = integer(row.id);
      if (id) excluded.add(id);
    }
    const home = await read('nc', 'cgi_farm_essence', { act: 'index' });
    const data = experienceReply(home);
    const slots = parseEssenceSlots(data?.list);
    if (stopped || !slots || integer(data?.ecode) !== 0) return result(home.message || '读取种子精华工作台失败', false);

    const seedReply = await read('ncf', 'cgi_farm_seed_list', {});
    const seeds = seedReply.ok ? contents(Array.isArray(seedReply.data) ? seedReply.data : experienceReply(seedReply)?.list) : [];
    if (stopped || !seeds.length) return result('种子列表获取失败', false);
    const historyReply = await read('ncf', 'cgi_farm_getallinfo', { act: 'getAllInfo', mod: 'chat', flag: 8, uId: uid, ownerId: uid });
    if (stopped) return result(historyReply.message);
    const history = seedMixHistory(experienceReply(historyReply));
    const byName = new Map(this.context.crops().map(({ id, name }) => [name, id]));
    const selected = new Set(String(rule.sfm_seed_select ?? '').trim().split(/[ .,;，；]+/).flatMap((value) => {
      const id = integer(value) ?? byName.get(value);
      return id && id > 0 ? [id] : [];
    }));
    const exceeded = integer(rule.sfm_seed_exceeded) ?? 0;
    const candidates = seeds.flatMap((row) => {
      const id = integer(row.cId);
      const amount = integer(row.amount);
      if (!id || excluded.has(id) || integer(row.show) !== 0 || amount === undefined || amount <= 0 || !(Number(history?.get(id)) > 0)) return [];
      return (selected.size ? selected.has(id) : amount > exceeded) ? [{ id, amount }] : [];
    }).sort((a, b) => b.amount - a.amount);

    const keep = /^(\d+)$/.test(String(rule.sfm_essence_sale)) ? (integer(rule.sfm_essence_sale) ?? 1_000_000) : 1_000_000;
    let total = integer(data?.num) ?? 0;
    const collected = new Set<number>();
    // The plugin uses >= at maturity and walks the homepage order in both passes.
    for (const { box, cid, finishAt } of slots) {
      if (cid <= 0 || finishAt <= 0 || finishAt > now()) continue;
      const response = await change({ act: 'harvest', box }, `槽位 #${box} 收取种子精华`);
      const failure = interruption();
      if (failure) return failure;
      if (response) {
        harvested++;
        total += integer(response.add) ?? 0;
        collected.add(box);
      }
    }
    for (const { box, cid, finishAt } of slots) {
      if (cid > 0 && finishAt > 0 && !collected.has(box)) continue;
      const seed = candidates.shift();
      if (!seed) break;
      if (await change({ act: 'plant', box, cid: seed.id }, `槽位 #${box} 提取种子精华 #${seed.id}`)) planted++;
      const failure = interruption();
      if (failure) return failure;
    }
    if (total > keep) {
      const amount = total - keep;
      if (await change({ act: 'sale', num: amount }, `出售种子精华 ×${amount}`)) {
        sold = amount;
        total -= amount;
      }
    }
    return result(`槽位${slots.length}：收取${harvested}，提炼${planted}，售出${sold}，现有精华${total}`);
  }
}
