import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import { experienceInteger as integer } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchOptionalInt32, ranchOptionalInt64, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

type Row = Record<string, unknown>;

function row(value: unknown): Row | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Row;
}

interface LandMenuContext {
  cgi: Pick<CgiClient, 'getUserSeed' | 'callNCOnce' | 'farmPlantVipLand' | 'farmScarifyVipLand'>;
  ownerId: string;
  /** The ordinary place is zero-based. VIP slots start at one. */
  target: number;
  vip: boolean;
  cropId: number;
  stage: number;
  train: boolean;
  seedLocked?: () => boolean;
  clearAfterTraining: () => boolean;
  onExperienceFull: () => void;
  onVipBusy: () => void;
  active: () => boolean;
  check: (reply: CgiReply) => boolean;
}

export function farmGrassSeedCount(rows: readonly unknown[], checkPlantLock: boolean): number | undefined {
  let count = 0;
  for (const value of rows) {
    const seed = row(value);
    if (integer(seed?.type) !== 1 || integer(seed?.cId) !== 40) continue;
    const quantity = integer(seed?.amount ?? seed?.num);
    if (quantity === undefined || quantity < 0) return undefined;
    if (checkPlantLock && quantity > 0 && ((integer(seed?.isLock) ?? 0) & 2) !== 0) return undefined;
    count += quantity;
  }
  return count;
}

/** 0x7646a5 and 0x770e98 both call the ordinary seed buyer for 75 grass seeds. */
export async function buyTrainingGrass(cgi: Pick<CgiClient, 'callNCOnce'>, active: () => boolean,
  check: (reply: CgiReply) => boolean, onPurchase?: (quantity: number) => void): Promise<CgiReply | undefined> {
  for (const number of [75, 1]) {
    if (!active()) return;
    const reply = await cgi.callNCOnce('BuySeed', { cId: 40, number });
    const data = row(reply.data);
    if (!active() || !check(reply) || reply.authExpired || reply.banUntil || reply.freqCooldownUntil || !data || isRetryableError(data)) return reply;
    if (reply.ok && ranchInventoryInt64(data.code) === 1n) onPurchase?.(number);
    if (ranchInventoryInt64(data.ecode) >= 0n) break;
  }
}

/** The desktop inventory stores the signed low dword and searches only positive rows. */
export function trainingGrassStock(rows: readonly unknown[], checkPlantLock: boolean) {
  const stock: { quantity: number; locked: boolean }[] = [];
  for (const value of rows) {
    const seed = row(value);
    if (ranchInventoryInt32(seed?.type) !== 1 || ranchInventoryInt32(seed?.cId) !== 40) continue;
    const quantity = ranchInventoryInt32(seed?.amount ?? seed?.num);
    if (quantity <= 0) continue;
    stock.push({ quantity, locked: checkPlantLock && (ranchInventoryInt32(seed?.isLock) & 2) !== 0 });
  }
  let index = 0;
  return {
    get quantity() { return stock[index]?.quantity ?? 0; },
    get locked() { return stock[index]?.locked === true; },
    consume() {
      const current = stock[index];
      if (current && --current.quantity === 0) index++;
    },
  };
}

/** 0x6d4514 walks arrays in order and tries numbered fields after an unsuccessful scalar code. */
export function confirmedPlotRows(value: unknown, action: 'Planting' | 'Scarify' = 'Planting'): Row[] {
  if (Array.isArray(value)) return value.filter((entry): entry is Row => !!row(entry) && ranchInventoryInt64(entry.code) === 1n);
  const data = row(value);
  if (!data) return [];
  if (ranchInventoryInt64(data.code) === 1n) return [data];
  if (action === 'Scarify') return [];
  const confirmed: Row[] = [];
  // 0x7861d0 is 30 in the 1547 DATA section. Holes do not end this scan.
  for (let index = 0; index < 30; index++) {
    if (ranchInventoryInt64(data[`${index}.code`]) === 1n) {
      confirmed.push({ code: 1, exp: data[`${index}.exp`], farmlandIndex: data[`${index}.farmlandIndex`], cId: data[`${index}.cId`] });
    }
  }
  return confirmed;
}

export function ordinaryFarmPlotResult(reply: CgiReply, place: number, action: 'Planting' | 'Scarify' = 'Planting'): Row | undefined {
  if (!reply.ok || reply.authExpired || reply.notFriend || reply.freqCooldownUntil || reply.banUntil) return;
  let result: Row | undefined;
  for (const entry of confirmedPlotRows(reply.data, action)) {
    const matches = entry.farmlandIndex === undefined ? entry === reply.data : ranchOptionalInt32(entry.farmlandIndex) === place;
    if (matches) result = entry;
  }
  return result;
}

export function vipLandReceipt(reply: CgiReply): Row | undefined {
  const data = row(reply.data);
  if (reply.ok && !reply.authExpired && !reply.notFriend && !reply.freqCooldownUntil && !reply.banUntil && data && ranchTextIsZero(data.ecode)) return data;
}

/** The account flag follows the last successful line, including replies for more than one plot. */
export function farmPlantingExperienceFull(reply: CgiReply, vip: boolean): boolean | undefined {
  const last = vip ? vipLandReceipt(reply) : confirmedPlotRows(reply.data).at(-1);
  if (last) return ranchTextIsZero(last.exp);
}

/** The ordinary and VIP dispatchers share the reward text but use different land IDs. */
export function scarifyMessages(reply: CgiReply, cropName: (id: number) => string | undefined, vip = false): string[] {
  if (!reply.ok || reply.authExpired || reply.notFriend || reply.freqCooldownUntil || reply.banUntil) return [];
  const vipRow = vip && vipLandReceipt(reply);
  const entries = vip ? (vipRow ? [vipRow] : []) : confirmedPlotRows(reply.data, 'Scarify');
  return entries.map(entry => {
    const place = vip ? `V${ranchInventoryInt32(entry.landid)}` : ranchInventoryInt32(entry.farmlandIndex) + 1;
    let message = `在[${place}]号地翻地 经验+${ranchInventoryInt32(entry.exp)}`;
    const direction = ranchRosterName(entry.direction);
    if (direction) message += '←' + direction;
    const gift = row(entry.randsend);
    if (gift) {
      const name = cropName(ranchInventoryInt32(gift.id));
      if (name) message += `←意外获得种子 [${name}]×${ranchRosterName(gift.num)}`;
    }
    return message;
  });
}

/** The N10Click callback repeats the selected crop sequence until the account receives exp=0. */
export async function runFarmLandMenu(context: LandMenuContext): Promise<{ ok: boolean; message: string }> {
  const { cgi, target, vip, ownerId, check, active } = context;
  const plot = vip ? `V${target}` : `${target + 1}号地`;
  const params = { place: target, ownerId, uIdx: ownerId };
  const flip = (cropStatus: number) => vip ? cgi.farmScarifyVipLand(target) : cgi.callNCOnce('Scarify', { ...params, cropStatus });
  const plant = () => vip ? cgi.farmPlantVipLand(target, 40) : cgi.callNCOnce('Planting', { ...params, cId: 40, __gact: 1007002 });
  const resultOf = (reply: CgiReply, action: 'Planting' | 'Scarify') => {
    if (!vip) return ordinaryFarmPlotResult(reply, target, action);
    return vipLandReceipt(reply);
  };
  const messageOf = (reply?: CgiReply) => {
    const direction = row(reply?.data)?.direction;
    return typeof direction === 'string' && direction ? direction : reply?.message;
  };
  const failed = (operation: string, reply?: CgiReply) => {
    const reason = messageOf(reply);
    return { ok: false, message: reason && reason !== 'ok' ? `${plot} ${operation}失败，${reason}` : `${plot} ${operation}结果未确认` };
  };

  let stage = context.stage;
  let empty = !context.cropId || stage === 0;
  let seeds: ReturnType<typeof trainingGrassStock> | undefined;
  while (active()) {
    if (seeds?.locked || context.seedLocked?.()) return failed('播种牧草');
    const cleared = await flip(stage);
    if (!active() || !check(cleared)) return failed('翻地', cleared);
    const data = row(cleared.data);
    const alreadyEmpty = context.train && empty && cleared.ok && (vip ? (integer(data?.ecode) ?? 0) > 0
      : integer(data?.code) === 0 && /空地|没有作物|没有种植/.test(messageOf(cleared) ?? ''));
    if (!resultOf(cleared, 'Scarify') && !alreadyEmpty) return failed('翻地', cleared);
    if (!context.train) return { ok: true, message: `${plot} 翻地成功` };

    if (seeds === undefined) {
      const bag = await cgi.getUserSeed();
      if (!check(bag)) return failed('读取牧草种子', bag);
      seeds = bag.ok && Array.isArray(bag.data) ? trainingGrassStock(bag.data, !!context.seedLocked) : undefined;
      if (seeds === undefined) return failed('读取牧草种子', bag);
    }
    const needsPurchase = seeds.quantity === 0;
    if (needsPurchase) {
      const stopped = await buyTrainingGrass(cgi, () => active() && !context.seedLocked?.(), check);
      if (stopped || !active() || context.seedLocked?.()) return failed('购买牧草种子', stopped);
      const bag = await cgi.getUserSeed();
      if (!check(bag)) return failed('读取牧草种子', bag);
      seeds = bag.ok && Array.isArray(bag.data) ? trainingGrassStock(bag.data, !!context.seedLocked) : undefined;
      if (!seeds?.quantity) return failed('确认补货', bag);
    }

    if (!active() || seeds.locked || context.seedLocked?.()) return failed('播种牧草');
    if (!needsPurchase) seeds.consume();
    const planted = await plant();
    const busy = vip && (planted.raw.includes('系统繁忙') || String(row(planted.data)?.direction).includes('系统繁忙'));
    if (busy && active()) context.onVipBusy();
    if (!check(planted) || busy) return failed('播种牧草', planted);
    if (!active()) break;
    const receipt = resultOf(planted, 'Planting');
    const gained = ranchOptionalInt64(receipt?.exp);
    if (gained === undefined || gained < 0n) return failed('播种牧草', planted);
    // 0x6d47dc–0x6d47f4 places a confirmed planting back at the first stage.
    stage = 1;
    empty = false;
    if (farmPlantingExperienceFull(planted, vip)) {
      context.onExperienceFull();
      if (context.clearAfterTraining()) {
        const cleared = await flip(stage);
        if (!check(cleared) || !resultOf(cleared, 'Scarify')) return failed('清理训练牧草', cleared);
      }
      return { ok: true, message: `${plot} 今日种植经验已刷满` };
    }
  }
  return { ok: false, message: `${plot} 翻地操作已停止` };
}
