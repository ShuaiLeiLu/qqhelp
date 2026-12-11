import { AsyncLocalStorage } from 'node:async_hooks';
import type { FarmOptions } from '../../config.js';
import { isRetryableError, STALL_CROP_WAREHOUSE, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import { desktopDescendingLevels } from '../../qq/gamedata.js';
import { experienceInteger as integer, experienceReply } from '../experience.js';
import { ranchInventoryInt32, ranchOptionalInt32, ranchOptionalInt64, ranchTextEquals, ranchTextIsZero } from './ranchInventoryFields.js';
import { timeYardBlocked } from './timeYard.js';

type Row = Record<string, unknown>;
type Decision = 'NCHBOrderCommit' | 'NCHBOrderRefresh';

interface Order {
  slot: number;
  status: number | undefined;
  special: number | undefined;
  crop: number | undefined;
  amount: bigint | undefined;
  sunRatio: bigint | undefined;
  abandonTime: number | undefined;
  score: number;
  rewardText: string;
  sun: number;
}

interface OrderOptions {
  cgi: Pick<CgiClient, 'callNC' | 'callNCOnce'> & Partial<Pick<CgiClient, 'cachedCropWarehouse'>>;
  farm: FarmOptions;
  now: () => number;
  vip: () => boolean;
  home: () => Promise<Row | undefined>;
  force?: boolean;
  allowWrites?: boolean;
  active?: () => boolean;
  random?: () => number;
  cropName?: (id: number) => string | undefined;
  cropLevel?: (id: number) => number | undefined;
  onAction: (label: string) => void;
}

export interface DesktopJieqiOrdersResult {
  actions: number;
  submitted: number;
  abandoned: number;
  stopped?: CgiReply;
}

const specialTypes: Record<string, readonly number[]> = {
  '点券和节气订单': [2, 3], '点券和金币订单': [1, 2], '金币和节气订单': [1, 3],
  '金币订单': [1], '点券订单': [2], '节气订单': [3], '所有订单': [1, 2, 3],
};
const storageForms: ReadonlyArray<Record<string, number>> = [{}, { buyway: 1 }];

function row(value: unknown): Row | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Row;
}

export function confirmedJieqiOrderBoard(reply: CgiReply): Row | undefined {
  const data = row(reply.data);
  if (reply.ok && !timeYardBlocked(reply) && !reply.notFriend && !isRetryableError(data) &&
    (reply.httpStatus === undefined || reply.httpStatus === 200) && ranchTextIsZero(data?.ecode)) return data;
}

const jieqiCommit = new AsyncLocalStorage<{ task: unknown }>();

/** Keep the board used for a commit separate from snapshots read by the status page. */
function withJieqiCommitTask<T>(task: unknown, run: () => Promise<T>): Promise<T> {
  return jieqiCommit.run({ task }, run);
}

export function jieqiCommitTask() { return jieqiCommit.getStore(); }

function ordersFrom(data: Row) {
  const finished = integer(data.finishcount);
  const specialCount = integer(data.specialcount);
  const tasks = data.tasks;
  if (!Array.isArray(tasks) || finished === undefined || specialCount === undefined || finished < 0 || specialCount < 0) return;
  const orders: Order[] = tasks.slice(0, 9).map((value, index) => {
    const item = row(value);
    // 0x742da5–0x742ed9 credits the previous slot's type-37 积分 entries.
    const rewards = Array.isArray(item?.rewards) ? item.rewards : [];
    const rewardText = rewards.flatMap(raw => {
      const reward = row(raw);
      return typeof reward?.name === 'string' && reward.num != null ? [`${reward.name}×${reward.num}`] : [];
    }).join(' ');
    const rewardTotal = (name: string) => rewards.reduce((sum: number, reward) => {
      const item = row(reward);
      return ranchInventoryInt32(item?.type) === 37 && item?.name === name ? (sum + ranchInventoryInt32(item.num)) | 0 : sum;
    }, 0);
    return { slot: index + 1, status: ranchOptionalInt32(item?.status), special: ranchOptionalInt32(item?.special),
      crop: ranchOptionalInt32(item?.needId), amount: ranchOptionalInt64(item?.needNum),
      sunRatio: ranchOptionalInt64(item?.sunRatio), abandonTime: integer(item?.abandontime),
      score: rewardTotal('积分'), sun: rewardTotal('阳光值'), rewardText };
  });
  return { orders, tasks, finished, specialCount };
}

function stockFrom(data: readonly unknown[], cropLevel: NonNullable<OrderOptions['cropLevel']>) {
  const rows = data.flatMap((value) => {
    const crop = row(value);
    const id = ranchInventoryInt32(crop?.cId ?? crop?.id);
    if (id > 0) return [{ id, amount: ranchInventoryInt32(crop?.amount), level: cropLevel(id) ?? 0 }];
    return [];
  });
  // 0x6ff314 exchanges whole rows before 0x7087d8 tests for positive stock.
  return desktopDescendingLevels(rows);
}

function validOrdersEnabled(farm: FarmOptions): boolean {
  return farm.autoHbOrderCommit || farm.autoHbCommitLastDay || farm.hbOrderLastOne || farm.hbOrderSunRadio;
}

export class DesktopJieqiOrders {
  private queue = Promise.resolve();
  private pending = 0;
  private nextCheck = 0;
  private season = '';
  private scoreHome?: Row;
  private currentScore = 0;
  private sunBalance?: number;

  setSunBalance(value: unknown): void { this.sunBalance = ranchOptionalInt32(value); }

  invalidate(): void { this.nextCheck = 0; }

  due(now: number): boolean { return this.pending === 0 && this.nextCheck > 0 && now > this.nextCheck; }

  run(options: OrderOptions): Promise<DesktopJieqiOrdersResult> {
    this.pending++;
    const pending = this.queue.then(() => this.work(options)).finally(() => { this.pending--; });
    this.queue = pending.then(() => undefined, () => undefined);
    return pending;
  }

  private async work(options: OrderOptions): Promise<DesktopJieqiOrdersResult> {
    const { farm, cgi, active = () => true, cropLevel = () => undefined } = options;
    const result: DesktopJieqiOrdersResult = { actions: 0, submitted: 0, abandoned: 0 };
    if (!active()) return result;
    if (!options.force && options.allowWrites !== false && !validOrdersEnabled(farm)) { this.invalidate(); return result; }
    const home = await options.home();
    const begin = integer(home?.beginTime);
    const end = integer(home?.endTime);
    const homeScore = ranchOptionalInt32(home?.score);
    if (!Array.isArray(home?.seedList) || begin === undefined || end === undefined || end <= begin || homeScore === undefined || !active()) {
      if (this.nextCheck && options.now() > this.nextCheck) this.invalidate();
      return result;
    }
    const season = `${begin}/${end}`;
    if (this.season !== season) { this.season = season; this.invalidate(); }
    if (this.scoreHome !== home) { this.scoreHome = home; this.currentScore = homeScore; }
    let score = this.currentScore;
    if (!options.force && this.nextCheck && options.now() <= this.nextCheck) return result;
    this.invalidate();
    const seeds = home.seedList.map((item) => ranchOptionalInt32(row(item)?.id));

    let reply = await cgi.callNC('NCHBOrderHome', { type: 1 });
    result.actions++;
    let stock: ReturnType<typeof stockFrom> | undefined;
    const seen = new Set<string>();
    while (active()) {
      const data = confirmedJieqiOrderBoard(reply);
      if (!data) return { ...result, stopped: reply };
      const snapshot = ordersFrom(data);
      if (!snapshot) return result;
      const { orders, tasks, specialCount, finished } = snapshot;
      const cooldowns = orders.filter(({ status, abandonTime }) => status === 5 && abandonTime !== undefined && abandonTime > 0)
        .map(({ abandonTime }) => abandonTime!);
      const now = options.now();
      this.nextCheck = cooldowns.length ? Math.min(...cooldowns) + 901 : now + 43_200;
      if (options.allowWrites === false) return result;
      const lastDay = farm.autoHbCommitLastDay && Math.abs(end - now) < 86_400;
      const overWeekLimit = farm.hbWeekScoreLimit && score >= farm.hbWeekScoreLimitMax;
      const overFirstWeek = farm.hbFirstWeekScoreLimit && now <= begin + 7 * 86_400 && score >= 2500;
      if (!lastDay && ((farm.hbTodayOrderLimit && finished >= farm.hbTodayOrderLimitMax)
        || overFirstWeek || (overWeekLimit && !farm.hbSpOrderMust))) break;
      const candidates = orders.filter(({ status }) => status === 1);
      if (!candidates.length) break;
      if (!stock) {
        let pages: ReadonlyArray<readonly unknown[]> | undefined = cgi.cachedCropWarehouse?.(STALL_CROP_WAREHOUSE);
        if (!pages) {
          const fetched: unknown[][] = [];
          for (const args of storageForms) {
            if (!active()) return result;
            const inventory = await cgi.callNC('GetStorage', args);
            result.actions++;
            if (timeYardBlocked(inventory)) return { ...result, stopped: inventory };
            const crops = experienceReply(inventory)?.crop;
            if (!Array.isArray(crops)) { this.invalidate(); return result; }
            fetched.push(crops);
          }
          pages = cgi.cachedCropWarehouse ? cgi.cachedCropWarehouse(STALL_CROP_WAREHOUSE) : fetched;
          if (!pages) { this.invalidate(); return result; }
        }
        stock = stockFrom(pages.flat(), cropLevel);
      }
      const firstStock = (id: number | undefined) => stock!.find((item) => item.id === id && item.amount > 0);
      const cap = options.vip() ? 15 : 12;
      const highStock = seeds.some((id) => (firstStock(id)?.amount ?? 0) >= 90);
      const activeSpecials = candidates.filter(({ special }) => special !== undefined && special !== 0).length;
      const randomSlot = activeSpecials === 9 && highStock && finished < cap ? Math.floor((options.random ?? Math.random)() * 8) + 1 : 0;
      const keep = specialTypes[farm.hbOrderKeep] ?? specialTypes['点券和节气订单'];
      const candidate = candidates.flatMap((order) => {
        const { crop, amount, special, sunRatio, slot, score } = order;
        if (crop === undefined || amount === undefined || amount <= 0n || special === undefined) return [];
        const inventory = firstStock(crop);
        const enough = BigInt(inventory?.amount ?? 0) >= amount;
        let action: Decision | undefined;
        if (special === 0) {
          if (lastDay) action = enough && (!farm.autoHbOrderCommit || specialCount >= cap) ? 'NCHBOrderCommit' : 'NCHBOrderRefresh';
          else if (specialCount < cap) action = 'NCHBOrderRefresh';
          else if (!overWeekLimit && (farm.hbOrderLastOne || farm.hbOrderSunRadio)) {
            const amountOk = !farm.hbOrderLastOne || Number(amount % 10n) <= farm.hbOrderLastOneMax;
            const sunOk = !farm.hbOrderSunRadio || (sunRatio !== undefined && sunRatio > farm.hbOrderSunRadioMin);
            if (!amountOk || !sunOk) action = 'NCHBOrderRefresh';
            else if (enough && (activeSpecials === 0 || farm.hbOrderExcept)) action = 'NCHBOrderCommit';
            else if (highStock) action = 'NCHBOrderRefresh';
          }
        } else if (special >= 1 && special <= 3) {
          if (!farm.autoHbOrderCommit) {
            if (lastDay) action = enough ? 'NCHBOrderCommit' : 'NCHBOrderRefresh';
          } else if (!keep.includes(special)) action = 'NCHBOrderRefresh';
          else if (enough) action = 'NCHBOrderCommit';
          else if (lastDay || randomSlot === slot) action = 'NCHBOrderRefresh';
        }
        return action ? [{ action, slot, crop, amount, inventory, score, sun: order.sun, rewardText: order.rewardText }] : [];
      })[0];
      if (!candidate || !active()) return result;
      const signature = JSON.stringify([finished, specialCount, tasks.slice(0, 9), candidate.action, candidate.slot]);
      if (seen.has(signature)) return result;
      seen.add(signature);
      const params = { task: candidate.slot };
      reply = candidate.action === 'NCHBOrderCommit'
        ? await withJieqiCommitTask(tasks[candidate.slot - 1], () => cgi.callNCOnce('NCHBOrderCommit', params))
        : await cgi.callNCOnce('NCHBOrderRefresh', params);
      result.actions++;
      if (!active()) return result;
      const code = row(reply.data)?.ecode;
      if (!confirmedJieqiOrderBoard(reply)) {
        // 0x743124 refreshes warehouse after the server rejects stale stock.
        if (candidate.action === 'NCHBOrderCommit' && !timeYardBlocked(reply) && !isRetryableError(reply.data) &&
          (reply.httpStatus === undefined || reply.httpStatus === 200) && ranchTextEquals(code, '-99') && active()) {
          for (const args of storageForms) {
            const inventory = await cgi.callNC('GetStorage', args);
            result.actions++;
            if (timeYardBlocked(inventory)) return { ...result, stopped: inventory };
            if (!active()) break;
          }
        }
        return { ...result, stopped: reply };
      }
      if (candidate.action === 'NCHBOrderCommit') {
        if (candidate.inventory) candidate.inventory.amount -= Number(candidate.amount);
        score = (score + candidate.score) | 0;
        this.currentScore = score;
        if (this.sunBalance !== undefined) this.sunBalance = (this.sunBalance + candidate.sun) | 0;
        result.submitted++;
        const crop = options.cropName?.(candidate.crop) ?? `#${candidate.crop}`;
        const finished = integer(row(reply.data)?.finishcount);
        const count = finished === undefined ? '' : `    今日订单(含特殊):${finished}`;
        const sun = this.sunBalance === undefined ? '' : `  阳光:${this.sunBalance}`;
        options.onAction(`提交节气 [${candidate.slot}] 号订单:${crop}-${candidate.amount}  获得：${candidate.rewardText}${count}  积分：${score}${sun}`);
      } else {
        result.abandoned++;
        options.onAction(`放弃节气订单第 ${candidate.slot} 槽`);
      }
    }
    return result;
  }
}
