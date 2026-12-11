import { isRetryableError, type CgiClient, type CgiReply } from '../../qq/cgi.js';
import type { AnimalInfo } from '../../qq/gamedata.js';
import { confirmedExperienceWrite } from '../experience.js';
import { ranchBagRows, readRanchCubs } from './ranchCubBag.js';
import { desktopRanchDay, ranchAnimalSerial, ranchAnimalStage, ranchAnimalStageDay, ranchProductRecoveryMessage } from './ranchProducts.js';
import { ranchInventoryInt32, ranchInventoryText, ranchTextIsZero } from './ranchInventoryFields.js';
import { orderRanchCubs, type RanchCubRecovery } from './ranchShop.js';

export type TrainingHouse = 'wo' | 'pe';

/** N12Click copies the catalog's house text. 0x7649d3 takes the chicken branch only for exactly 窝. */
export function ranchTrainingHouse(animal?: AnimalInfo): TrainingHouse | undefined {
  if (animal?.houseLabel === undefined) return animal?.house;
  return animal.houseLabel === '窝' ? 'wo' : 'pe';
}

// N12Click selects the house. 0x7649dc/0x764a52 select the cub ID.
export const RANCH_TRAINING_CUB = {
  wo: { id: 1040, purchaseType: 4, name: '肉鸡' },
  pe: { id: 1501, purchaseType: 1, name: '羊' },
} satisfies Record<TrainingHouse, { id: number; purchaseType: number; name: string }>;

function donationReceipt(reply: CgiReply): Record<string, unknown> | undefined {
  if (reply.authExpired || reply.notFriend || reply.banUntil || reply.freqCooldownUntil || (reply.httpStatus ?? 200) !== 200
    || reply.ranchWriteReturned === false) return;
  const data = reply.data && typeof reply.data === 'object' && !Array.isArray(reply.data)
    ? reply.data as Record<string, unknown> : undefined;
  if (data?.errorContent === '请重新登录') return;
  if (reply.ranchWriteReturned) return data ?? {};
  if (data && !isRetryableError(data)) return data;
}

/** 0x6e3d17 keeps only EAX, and zero skips the donation log and daily totals. */
export function ranchDonationMoney(reply: CgiReply): number {
  return ranchInventoryInt32(donationReceipt(reply)?.money);
}

export function readRanchDonation(reply: CgiReply): boolean {
  return ranchDonationMoney(reply) !== 0;
}

/** 0x6aa7fc uses the first meat chicken, then the latest future Wo transition, then row zero. */
export function ranchAutomaticTrainingSerial(
  animals: readonly Record<string, unknown>[], house: (id: number) => TrainingHouse | undefined,
  observedAt = 0, now = observedAt,
): number {
  let target = animals.length ? ranchAnimalSerial(animals[0]) : -1;
  const nowDay = desktopRanchDay(now);
  let latest = 0;
  for (const row of animals) {
    const id = ranchInventoryInt32(row.cId);
    const kind = house(id);
    // The original selector dereferences the directory entry before comparing the species ID.
    if (kind === undefined) return -1;
    const serial = ranchAnimalSerial(row);
    if (id === RANCH_TRAINING_CUB.wo.id) return serial;
    if (kind !== 'wo') continue;
    const stage = ranchAnimalStage(row, observedAt, 0);
    if (!stage) continue;
    const day = ranchAnimalStageDay(row, observedAt, stage.at);
    if (day > nowDay && day > latest) {
      target = serial;
      latest = day;
    }
  }
  return target;
}

export function readRanchTrainingRaise(reply: CgiReply, currentSerial: number) {
  const data = confirmedExperienceWrite(reply);
  if (!data) return;
  const full = ranchTextIsZero(data.addExp);
  const animal = Array.isArray(data?.animal) ? data.animal[0] as Record<string, unknown> | undefined : undefined;
  // 0x6a6e80 replaces the stored slot only when the first animal's serial text is nonempty.
  const serial = ranchInventoryText(animal?.serial) === '' ? currentSerial : ranchInventoryInt32(animal?.serial);
  return { full, serial };
}

interface RanchTrainingContext {
  cgi: Pick<CgiClient, 'buyAnimal' | 'getPasturePackage' | 'mcRaiseCub' | 'mcDonateAnimal'>;
  uid: string;
  target: number;
  house: TrainingHouse;
  leaveTrainingAnimal: () => boolean;
  check: (reply: CgiReply) => boolean;
  active: () => boolean;
  bagSnapshot?: () => readonly Record<string, unknown>[] | undefined;
  note: (label: string) => void;
  onFull: () => void;
  isFull: () => boolean;
  level: () => number;
  betweenRounds?: (previous: number, next: number) => Promise<boolean>;
  purchasePrice?: () => number | undefined;
  recovery?: RanchCubRecovery;
}

/** 0x764918 reuses the returned animal serial at the start of the next training round. */
export async function runRanchTraining(ctx: RanchTrainingContext): Promise<{ ok: boolean; message: string }> {
  const { cgi, uid, house, check, active } = ctx;
  const cub = RANCH_TRAINING_CUB[house];
  const headline = `${house === 'wo' ? '窝' : '棚'}捐赠刷经验`;
  const paused = () => ({ ok: false, message: `${headline}已停止` });
  const failed = (action: string, reply?: CgiReply) => {
    const reason = [reply?.message === 'ok' ? undefined : reply?.message, reply && ranchProductRecoveryMessage(reply)]
      .filter(Boolean).join('，');
    return { ok: false, message: `${headline}：${action}${reason ? `失败，${reason}` : '结果未确认'}` };
  };
  const full = { ok: true, message: `${headline}完成，今日捐赠经验已刷满` };
  const donate = (serial: number) => cgi.mcDonateAnimal(serial, uid);
  const finishTraining = async (previousSerial: number) => {
    if (ctx.leaveTrainingAnimal()) return full;
    // 0x764b75 passes the serial saved at entry to this round, including after a purchase.
    const cleared = await donate(previousSerial);
    if (!active()) return paused();
    if (!check(cleared) || !readRanchDonation(cleared)) {
      return { ...full, message: `${full.message}，训练动物清理未确认` };
    }
    ctx.note(`清理训练${cub.name}`);
    return full;
  };
  let serial = ctx.target;
  let stock: number[] | undefined;
  let lastBag: readonly Record<string, unknown>[] | undefined;
  const cubQuantities = (rows: readonly Record<string, unknown>[]) =>
    readRanchCubs(rows, () => undefined).filter(row => row.id === cub.id).map(row => row.num);

  const useLatestBag = () => {
    const rows = ctx.bagSnapshot?.();
    if (rows && rows !== lastBag) {
      stock = cubQuantities(rows);
      lastBag = rows;
    }
  };

  const readStock = async () => {
    const before = ctx.bagSnapshot?.();
    const reply = await cgi.getPasturePackage();
    const rows = check(reply) ? ranchBagRows(reply) : undefined;
    if (!rows) return { reply, quantities: undefined };
    lastBag = ctx.bagSnapshot?.();
    // A later bag may already have been observed before this request returns to training.
    return { reply, quantities: cubQuantities(lastBag && lastBag !== before ? lastBag : rows) };
  };

  while (active()) {
    if (ctx.level() < 3) return { ok: false, message: '牧场达到 3 级才能捐赠刷经验' };
    if (serial > 0) {
      const reply = await donate(serial);
      if (!check(reply) || !donationReceipt(reply)) return failed(`捐赠（序号 ${serial}）`, reply);
      if (readRanchDonation(reply)) ctx.note(`捐赠刷经验（序号 ${serial}）`);
    }
    if (!active()) return paused();

    useLatestBag();
    if (stock === undefined) {
      const { reply, quantities } = await readStock();
      if (!quantities) return failed(`读取${cub.name}库存`, reply);
      stock = quantities;
    }
    // The form sets its stored slot to 1 when a round starts without a positive target.
    const currentSerial = serial > 0 ? serial : 1;
    if (!stock.some(num => num > 0)) {
      if (!active()) return paused();
      const { reply } = await orderRanchCubs(cgi, { ...cub, get price() { return ctx.purchasePrice?.(); } },
        30, active, ctx.recovery);
      if (!active()) return paused();
      if (!check(reply)) return failed(`购买${cub.name}`, reply);
      const confirmation = confirmedExperienceWrite(reply);
      if (confirmation) {
        ctx.note(`补买${cub.name}刷经验`);
        if (ranchTextIsZero(confirmation.addExp)) ctx.onFull();
      }
      // Both native branches read the bag immediately after returning from BuyAnimal.
      const { reply: bag, quantities } = await readStock();
      if (!active()) return paused();
      if (ctx.isFull()) return finishTraining(serial);
      if (!quantities?.some(num => num > 0)) {
        return confirmation ? failed(`确认${cub.name}到账`, bag) : failed(`购买${cub.name}`, reply);
      }
      stock = quantities;
      // Both purchase branches rejoin the continuation check before the next raise.
      if (ctx.betweenRounds && !await ctx.betweenRounds(serial, currentSerial)) return paused();
      serial = currentSerial;
      continue;
    }

    if (!active()) return paused();
    // The training caller passes the cub ID as the exemption to 0x6a6394 on every round.
    const reply = await cgi.mcRaiseCub(cub.id, 1, uid);
    if (!check(reply)) return failed(`放养${cub.name}`, reply);
    const raised = readRanchTrainingRaise(reply, currentSerial);
    if (!raised) {
      if (active() && typeof reply.ranchCubExperienceId === 'number' && ctx.isFull()) return finishTraining(serial);
      return failed(`放养${cub.name}`, reply);
    }
    ctx.note(`放养${cub.name}刷经验`);
    if (!active()) return paused();
    // 0x6a6394 checks any positive row, but 0x6a5da8 returns the first matching ID.
    stock[0] = (stock[0] - 1) | 0;
    if (raised.full) ctx.onFull();
    if (ctx.isFull()) return finishTraining(serial);
    if (ctx.betweenRounds && !await ctx.betweenRounds(serial, raised.serial)) return paused();
    serial = raised.serial;
  }
  return paused();
}
