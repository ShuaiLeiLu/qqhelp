import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import type { GameData } from '../../qq/gamedata.js';
import { readFishBag } from './fishStock.js';
import { readFriendSeasonSeeds } from './friendCrops.js';
import { getsTimeLandBonus, readDesktopTimeSeedShop, type TimePlantingLand } from './timePlanting.js';
import { timeYardBlocked, timeFarmReplyOutcome } from './timeYard.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchOptionalInt32, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

interface TimeFarmTasks {
  cgi: Pick<CgiClient, 'getUserSeed' | 'callNC' | 'callNCOnce' | 'timeFertilize'>;
  catalog?: Pick<GameData, 'crop'>;
  lands: readonly TimePlantingLand[];
  tasks: readonly unknown[];
  fertilize: boolean;
  claimRewards: boolean;
  readSeasonHome: () => Promise<CgiReply>;
  readSeedShop?: () => Promise<CgiReply>;
  hasLimitedTimeCrop?: (id: number) => boolean;
  canWrite: () => boolean;
  onAction: (label: string, message?: string) => void;
}

const RICE_ID = 6085;

/** 0x74bbc0 uses a separate two-pass fertilizer selection for the daily task. */
async function fertilizeForTask({ cgi, catalog, lands, readSeasonHome, readSeedShop, hasLimitedTimeCrop, canWrite, onAction }: TimeFarmTasks,
  remaining: number): Promise<CgiReply | undefined> {
  const candidates = lands.flatMap((land) => {
    if (land.cropId <= 0 || land.stage === 0 || land.stage === 6 || land.stage === 7) return [];
    const crop = catalog?.crop(land.cropId);
    return crop && !getsTimeLandBonus(crop) && !hasLimitedTimeCrop?.(land.cropId) && land.cropId !== RICE_ID
      && (crop.seedCouponPrice ?? 0) <= 0 ? [{ land, crop }] : [];
  });
  if (candidates.length === 0) return;

  // 0x7465ac marks silver-coin time-seed shop items at crop +0x25, which 0x74bbc0 excludes in both passes.
  const shopReply = await (readSeedShop ? readSeedShop() : cgi.callNC('NCCheckTimeSeed', { shopid: 1 }));
  if (timeYardBlocked(shopReply)) return shopReply;
  if (!canWrite()) return;
  const shopCrops = new Set((readDesktopTimeSeedShop(shopReply) ?? []).map((item) => item.id));
  const growing = candidates.filter(({ land }) => !shopCrops.has(land.cropId));
  if (growing.length === 0) return;

  const bag = await cgi.getUserSeed();
  if (timeYardBlocked(bag)) return bag;
  const stocked = readFishBag(bag)?.filter((item) => ranchInventoryInt32(item.type) === 3 && ranchInventoryInt32(item.amount) > 0);
  if (!stocked?.length || !canWrite()) return;
  const catalogReply = await cgi.callNC('NCTool', {});
  if (timeYardBlocked(catalogReply)) return catalogReply;
  if (!canWrite()) return;
  const tools = new Map<number, string>();
  for (const item of readFishBag(catalogReply) ?? []) {
    const id = ranchInventoryInt32(item.tId);
    if (ranchInventoryInt64(item.type) === 3n && !tools.has(id)) tools.set(id, ranchRosterName(item.tName));
  }
  const stock = stocked.flatMap((item) => {
    const id = ranchInventoryInt32(item.tId);
    const name = tools.get(id);
    return id !== undefined && id > 0 && typeof name === 'string' && !name.includes('点券') ? [{ id, name }] : [];
  });
  const ordinary = stock.find(({ name }) => !name.includes('有机'));
  const organic = stock.find(({ name }) => name.includes('有机'));
  if (!ordinary && !organic) return;

  const season = await readSeasonHome();
  if (timeYardBlocked(season)) return season;
  const seasonal = readFriendSeasonSeeds(season)?.ids;
  for (const organicPass of [false, true]) {
    const tool = organicPass ? organic : ordinary;
    for (const { land, crop } of growing) {
      if (remaining <= 0 || !canWrite()) return;
      if (!organicPass && (crop.organicSeed || seasonal?.has(crop.id))) continue;
      // Both native passes consume a candidate slot even when the tool is missing or rejected.
      remaining--;
      if (!tool) continue;
      const reply = await cgi.timeFertilize(land.id, tool.id);
      if (timeYardBlocked(reply)) return reply;
      if (canWrite() && timeFarmReplyOutcome(reply) === 'confirmed') onAction('时光农场任务施肥', `时光农场第 ${land.id} 号地使用${tool.name}推进任务`);
    }
  }
}

export async function claimTimeFarmTask(cgi: Pick<CgiClient, 'callNCOnce'>, id: number) {
  const reply = await cgi.callNCOnce('NCTimeGetTaskGift', { appid: 353, taskid: id });
  const data = reply.data as Record<string, unknown> | null;
  if (!reply.ok || timeYardBlocked(reply) || !data || !ranchTextIsZero(data.ecode)) return { reply };
  const items = Array.isArray(data.pkg) ? data.pkg.map(row =>
    `${ranchRosterName(row?.name)}×${ranchInventoryInt32(row?.num)}`) : [];
  return { reply, message: '在时光农场领取任务奖励：' + (items.length ? ' ' + items.join(' ') : '') };
}

/** 0x74627c–0x746358 dispatches task entries before the rest of the land work. */
export async function runDesktopTimeFarmTasks(ctx: TimeFarmTasks): Promise<CgiReply | undefined> {
  for (const value of ctx.tasks) {
    if (!ctx.canWrite()) return;
    const task = value && typeof value === 'object' && !Array.isArray(value) ? value as Record<string, unknown> : undefined;
    if (!task) continue;
    const rawId = ranchOptionalInt32(task.id);
    const id = rawId ?? 0;
    const status = ranchInventoryInt32(task.status);
    if (status === 1 && ranchInventoryInt64(task.id) === 7n && ctx.fertilize) {
      const remaining = (3 - ranchInventoryInt32(task.count)) | 0;
      if (remaining <= 0) continue;
      const stopped = await fertilizeForTask(ctx, remaining);
      if (stopped) return stopped;
    } else if (status === 2 && ctx.claimRewards && rawId !== undefined && rawId > 0) {
      const { reply, message } = await claimTimeFarmTask(ctx.cgi, id);
      if (timeYardBlocked(reply)) return reply;
      if (ctx.canWrite() && message) ctx.onAction('领取时光农场任务奖励', message);
    }
  }
}
