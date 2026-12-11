import { experienceInteger as integer } from '../workers/experience.js';

type Row = Record<string, unknown>;
type SeedRequest = (act: number, fields?: Record<string, string | number>) => Promise<Row | undefined>;

export interface ScoreSnapshot {
  direction?: string;
  plan: string; week: number; target: number; score: number; limit: number;
  finished?: number; special?: number; points?: number; sun?: number;
  crops: { id: number; amount: number }[];
  orders: { slot: number; cropid: number; need: number; special: number; sun: number; score: number; extra: number; skipped: boolean }[];
  shop: { id: number | string; price: number; bought: number | string }[];
  weekRule: string[];
}

interface ScoreContext {
  previous?: ScoreSnapshot;
  onSnapshot?: (snapshot: ScoreSnapshot) => void;
  rule: Row;
  localTime: () => Date;
  isVip: () => boolean;
  read: SeedRequest;
  write: SeedRequest;
  readCrops: () => Promise<readonly Row[] | undefined>;
  delay: (ms: number) => Promise<void>;
  onAction: (message: string) => void;
}

interface Order {
  slot: number;
  cropid: number;
  need: number;
  special: number;
  specialValue: unknown;
  sun: number;
  score: number;
}

interface Orders {
  items: Order[];
  finished: number;
  specialCount: number;
  details: ScoreSnapshot['orders'];
  points?: number;
}

interface DailyRule {
  limit: number;
  hour: number;
  giveUpHour: number | undefined;
  specialDecision: (value: unknown) => 'allow' | 'reject' | undefined;
  normal: { sun?: number; score?: number } | undefined;
  overflow: number;
  threshold: number;
}

const actionDelay = 2000;
// plantEngine.jsc 188222, seven thresholds in protocol order.
const rewardScores = [200, 600, 1000, 1500, 2500, 5000, 8000];

function record(value: unknown): Row | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Row;
}

function number(value: unknown): number {
  const parsed = Number(value);
  return Number.isFinite(parsed) ? parsed : 0;
}

function dayValue(field: unknown, week: number, day: number): string | undefined {
  const raw = Array.isArray(field) ? field[week - 1] : undefined;
  if (typeof raw !== 'string') return;
  let value: string | undefined;
  for (const segment of raw.split('|')) {
    const match = segment.match(/^\s*(\d+)\s*(?:-\s*(\d+))?\s*=\s*(.*?)\s*$/);
    if (match && day >= Number(match[1]) && day <= Number(match[2] ?? match[1])) value = match[3];
  }
  return value;
}

function dailyRule(source: Row, week: number, local: Date): DailyRule {
  const day = (local.getDay() + 6) % 7 + 1;
  const special = dayValue(source.jq_special_set, week, day);
  const normal = dayValue(source.jq_normal_set, week, day);
  const sun = normal?.match(/光\s*[:：]\s*(\d+)/)?.[1];
  const score = normal?.match(/分\s*[:：]\s*(\d+)/)?.[1];
  const giveUp = dayValue(source.jq_giveup_time, week, day);
  // rule.vue enumerates the three single rewards before their combinations.
  const selected = [[], [1], [2], [3], [1, 2], [1, 3], [2, 3], [1, 2, 3]][number(source.jq_special)];

  const ranges = special?.split(/[,，]/).flatMap((part) => {
    const match = part.trim().match(/^(\d+)\s*(?:-\s*(\d+))?$/);
    return match ? [[Number(match[1]), Number(match[2] ?? match[1])]] : [];
  });
  return {
    limit: number(dayValue(source.jq_order_limit, week, day) ?? source.jq_task_limit),
    hour: local.getHours(),
    giveUpHour: giveUp === undefined ? undefined : number(giveUp),
    specialDecision: value => {
      if (ranges) return typeof value === 'number' && ranges.some(([from, through]) => value >= from && value <= through)
        ? 'allow' : 'reject';
      const type = Number(value);
      if (type === 1 || type === 2 || type === 3) return selected?.includes(type) ? 'allow' : 'reject';
    },
    normal: sun === undefined && score === undefined ? undefined : {
      sun: sun === undefined ? undefined : Number(sun), score: score === undefined ? undefined : Number(score),
    },
    overflow: number(source.jq_exceed),
    threshold: number(source.jq_threshold),
  };
}

function parseOrders(reply: Row | undefined, seedIds: ReadonlySet<number>): Orders | undefined {
  if (!reply) return;
  const tasks = Array.isArray(reply.tasks) ? reply.tasks : [];
  const details = tasks.slice(0, 9).flatMap((value, index) => {
    const row = record(value);
    if (!row) return [];
    const rewards = Array.isArray(row.rewards) ? row.rewards : [];
    return [{ slot: index + 1, cropid: number(row.needId), need: number(row.needNum), special: number(row.special),
      sun: number(record(rewards[0])?.num), score: number(record(rewards[1])?.num), extra: number(record(rewards[2])?.num),
      skipped: Boolean(row.abandon) }];
  });
  const items = details.filter(order => !order.skipped && seedIds.has(order.cropid))
    .map(order => ({ ...order, specialValue: record(tasks[order.slot - 1])?.special }));
  return { items, details, finished: number(reply.finishcount), specialCount: number(reply.specialcount), points: integer(reply.yinyangDian) };
}

function normalMatches(order: Order, normal: NonNullable<DailyRule['normal']>): boolean {
  return (normal.sun === undefined || normal.sun === order.sun) && (normal.score === undefined || normal.score === order.score);
}

function decision(order: Order, today: DailyRule, specialCount: number, specialLimit: number,
  stock: ReadonlyMap<number, number>): 'submit' | 'abandon' | undefined {
  const stocked = (stock.get(order.cropid) ?? 0) >= order.need;
  if (order.specialValue) {
    const decision = today.specialDecision(order.specialValue);
    if (decision === 'allow' && stocked) return 'submit';
    if (decision === 'reject') return 'abandon';
    return;
  }
  const overdue = !stocked && today.giveUpHour !== undefined && today.giveUpHour >= 0 && today.hour >= today.giveUpHour;
  if (today.normal) {
    if (!normalMatches(order, today.normal) || overdue) return 'abandon';
    if (stocked) return 'submit';
    return;
  }
  if (specialCount < specialLimit || overdue) return 'abandon';
  if (specialCount !== specialLimit) return;
  if (order.need - order.score * 10 > today.overflow) return 'abandon';
  if (!stocked && today.threshold > 0 && [...stock.values()].some((count) => count >= today.threshold)) return 'abandon';
  if (stocked) return 'submit';
}

function allowedTime(raw: unknown, fallback: number, local: Date): boolean {
  const [day, hour] = String(raw || '').split('/').map(number);
  const weekday = day || fallback;
  return weekday === 10 || (weekday !== 8 && weekday === local.getDay() && local.getHours() >= (hour || 0));
}

async function claimRewards(context: ScoreContext, score: number, flags: number): Promise<void> {
  if (!allowedTime(context.rule.jq_reward_time, 8, context.localTime())) return;
  for (const [index, target] of rewardScores.entries()) {
    if (score < target || Math.floor(flags / 10 ** index) % 10 !== 0) continue;
    const reply = await context.write(18, { id: String(index + 1) });
    if (reply) {
      context.onAction(`节气控分：领取${target}分奖励成功${reply.itemTip ? '[' + reply.itemTip + ']' : ''}`);
      await context.delay(actionDelay);
    }
  }
}

function sunlightInventory(shop: Row | undefined) {
  if (!shop || !Array.isArray(shop.itemList)) return;
  const offers: ScoreSnapshot['shop'] = [];
  for (const raw of shop.itemList) {
    const row = record(raw);
    const id = row?.itemId;
    const price = integer(row?.price);
    if ((typeof id === 'number' || typeof id === 'string') && price !== undefined && price >= 0) {
      const count = row?.buyTimes;
      offers.push({ id, price, bought: typeof count === 'string' && count ? count : number(count) });
    }
  }
  return { sun: number(shop.sun), shop: offers };
}

async function exchangeSunlight(context: ScoreContext) {
  if (!allowedTime(context.rule.jq_exchange_time, 10, context.localTime())) return;
  const configured = context.rule.jq_exchange;
  const priority = Array.isArray(configured) ? configured.map(number).filter((id) => Number.isInteger(id) && id >= 1 && id <= 16) : [];
  if (!priority.length) return;
  const readStore = async () => sunlightInventory(await context.read(4, { type: '2' }));
  const store = await readStore();
  if (!store) return;
  for (let attempt = 0; attempt < 10; attempt++) {
    const offer = priority.map(candidate => store.shop.find(row => row.id === candidate))
      .find(row => row && Number(row.bought) < 9 && row.price <= store.sun);
    if (!offer) break;
    const id = offer.id;
    const outcome = await context.write(5, { type: '2', id });
    if (!outcome) return await readStore() ?? store;
    if (outcome.sun != null) store.sun = Number(outcome.sun) || 0;
    // jqExchange adds to the server field before coercing it in the next limit check.
    offer.bought = typeof offer.bought === 'string' ? offer.bought + '1' : offer.bought + 1;
    context.onAction(`节气控分兑换阳光商店商品 #${id}`);
    await context.delay(actionDelay);
  }
  return store;
}

/** plantEngine.jsc 158070, bounded and refreshed after every accepted order mutation. */
export async function runJieqiScore(context: ScoreContext): Promise<string> {
  const { rule, read, write, readCrops, localTime, delay, onAction } = context;
  const plan = String(rule.jq_plan || 'a').toUpperCase();
  const source = (rule.jq_plan === 'b' ? record(rule.jq_plan_b) : rule.jq_plan === 'c' ? record(rule.jq_plan_c) : undefined) ?? rule;
  const snapshot: ScoreSnapshot = { week: 0, target: 0, score: 0, crops: [], orders: [], shop: [], weekRule: [],
    ...context.previous, plan, direction: '', limit: dailyRule(source, context.previous?.week ?? 0, localTime()).limit };
  const fail = (direction: string, summary: string) => {
    context.onSnapshot?.({ ...snapshot, direction });
    return summary;
  };
  const seeds = await read(9);
  if (!seeds) return fail('查询节气订单失败', '节气控分周信息未确认');
  const seedRows = Array.isArray(seeds.seedList) ? seeds.seedList.slice(0, 4).map(record) : [];
  const seedIds = new Set(seedRows.map((seed) => integer(seed?.id)).filter((id): id is number => id !== undefined && id > 0));
  const counts = seedRows.map((seed) => number(seed?.count));
  const targets = Array.isArray(source.jq_week_scores) ? source.jq_week_scores.map(number) : [];
  // Weeks 3 and 4 override the earlier matches and both compare against the first seed count.
  const ahead = [counts[0] > counts[1], counts[1] > counts[0], counts[2] > counts[0], counts[3] > counts[0]];
  let week = 0;
  for (const [index, select] of ahead.entries()) if (select && targets[index] > 0) week = index + 1;
  const target = targets[week - 1] ?? 0;
  const today = dailyRule(source, week, localTime());
  let score = number(seeds.score);
  Object.assign(snapshot, { week, target, score, limit: today.limit });
  if (target > 0) snapshot.weekRule = ['jq_special_set', 'jq_normal_set', 'jq_order_limit', 'jq_giveup_time']
    .map(key => Array.isArray(source[key]) ? String(source[key][week - 1] ?? '') : '');
  if (target > 0 && today.limit <= 0) return fail('今日单量上限为0，不处理订单', '节气控分今日订单上限为 0');

  let orders: Orders | undefined;
  for (let attempt = 0; attempt < 3 && !orders; attempt++) {
    orders = parseOrders(await read(1, { type: '1' }), seedIds);
    if (!orders) await delay(actionDelay);
  }
  if (target > 0 && !orders) return fail('刷新节气订单失败', '节气控分订单首页未确认');
  const crops = await readCrops();
  const stock = new Map<number, number>();
  for (const id of seedIds) stock.set(id, number(crops?.find((row) => integer(row.cId) === id)?.amount));
  const specialLimit = context.isVip() ? 15 : 12;
  let incomplete = false;
  if (crops) {
    for (let turn = 0; orders && score < target && orders.finished < today.limit && turn < 30; turn++) {
      const current: Orders = orders;
      const candidates = current.items.map((item) => ({ item, action: decision(item, today, current.specialCount, specialLimit, stock) }));
      let abandoned = false;
      for (const { item, action } of candidates) {
        if (action !== 'abandon') continue;
        const outcome = await write(3, { task: item.slot });
        if (!outcome) continue;
        onAction(`节气控分放弃订单 ${item.slot}`);
        orders = parseOrders(outcome, seedIds);
        abandoned = true;
        await delay(actionDelay);
        break;
      }
      if (abandoned && orders) continue;
      if (abandoned) { incomplete = true; break; }

      const submit = candidates.find(({ action }) => action === 'submit')?.item;
      if (!submit) break;
      const outcome = await write(2, { task: submit.slot });
      if (!outcome) break;
      onAction(`节气控分提交订单 ${submit.slot}`);
      score = number(outcome.score) || score;
      orders = parseOrders(outcome, seedIds);
      // jqSubmit refreshes the slots before the caller updates the original crop's balance.
      const nextNeed = orders?.details.find(row => row.slot === submit.slot)?.need;
      stock.set(submit.cropid, Math.max(0, (stock.get(submit.cropid) ?? 0) - (nextNeed ?? NaN)));
      await delay(actionDelay);
      if (!Array.isArray(outcome.tasks)) { incomplete = true; break; }
    }
  }
  await claimRewards(context, score, number(seeds.score_gift_ex));
  const store = await exchangeSunlight(context);
  context.onSnapshot?.({ ...snapshot, score, finished: orders?.finished ?? snapshot.finished, special: orders?.specialCount ?? snapshot.special,
    points: orders ? orders.points ?? 0 : snapshot.points, sun: store?.sun ?? snapshot.sun, crops: Array.from(stock, ([id, amount]) => ({ id, amount })),
    orders: orders?.details ?? snapshot.orders, shop: store?.shop ?? snapshot.shop });
  const suffix = incomplete ? '，订单回包缺少完整列表' : !crops && target > 0 ? '，果实库存未确认' : '';
  return `节气控分方案 ${plan} · 第 ${week || '?'} 周 · 积分 ${score}/${target}${suffix}`;
}
