import type { FarmOptions } from '../../config.js';
import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import type { CropInfo } from '../../qq/gamedata.js';
import { experienceInteger as integer, experienceReply } from '../experience.js';
import { farmTributeDeity } from './friendCrops.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchRosterName, ranchTextIsZero } from './ranchInventoryFields.js';

interface DailyRewardContext {
  check: (reply: CgiReply) => boolean;
  note: (action: string, detail?: string) => void;
}

function record(value: unknown): Record<string, unknown> | undefined {
  return value && typeof value === 'object' && !Array.isArray(value) ? value as Record<string, unknown> : undefined;
}

function confirmed(reply: CgiReply): Record<string, unknown> | undefined {
  const data = record(reply.data);
  return reply.ok && ranchTextIsZero(data?.ecode) ? data : undefined;
}

/** 0x74c4a8 reads the one-based gift slots before entering the shell shop at 0x74ca24. */
export async function runFarmOverflowRewards(context: DailyRewardContext & {
  cgi: Pick<CgiClient, 'farmBuLingIndex' | 'callNC' | 'callNCOnce'>;
  form: { uIdx: string; uinY: string };
  exchangeEnabled: () => boolean;
}): Promise<boolean> {
  const { cgi, check, note, form, exchangeEnabled } = context;
  const home = await cgi.farmBuLingIndex();
  if (!check(home)) return false;
  const data = confirmed(home);
  if (!data) return true;
  const gifts: unknown[] = Array.isArray(data.gift) ? data.gift : [];
  for (const [index, raw] of gifts.entries()) {
    const id = index + 1;
    const gift = record(raw)?.[String(id)];
    if (!Array.isArray(gift) || gift.length === 0) continue;
    const reward = await cgi.callNCOnce('NCBuLing', { ...form, id });
    if (!check(reward)) return false;
    const result = confirmed(reward);
    if (Array.isArray(result?.pkg)) {
      const contents = result.pkg.map(item => {
        const reward = record(item);
        return `${ranchRosterName(reward?.name)}×${ranchRosterName(reward?.num)} `;
      }).join('');
      note(`补领体力溢出奖励成功：${contents}`);
    }
  }

  if (!exchangeEnabled()) return true;
  const shopReply = await cgi.callNC('NCBuLingExchangeHome', form);
  if (!check(shopReply)) return false;
  const shop = confirmed(shopReply);
  if (!shop || !Array.isArray(shop.list)) return true;
  const shells = BigInt(ranchInventoryInt32(shop.beike));
  for (const [index, value] of shop.list.entries()) {
    if (!exchangeEnabled()) break;
    const item = record(value);
    const id = ranchInventoryInt32(item?.itemid);
    const cost = ranchInventoryInt64(item?.exnum);
    if (ranchInventoryInt64(item?.itemtype) !== 3n || ranchInventoryInt64(item?.buylimit) !== 0n
      || id < 30 || id > 32 || cost > shells) continue;
    const reply = await cgi.callNCOnce('NCBuLingExchange', { ...form, id: index + 1 });
    if (!check(reply)) return false;
    const result = confirmed(reply);
    if (!Array.isArray(result?.pkg)) continue;
    const shellsLeft = ranchRosterName(result.beike);
    for (const entry of result.pkg) {
      const reward = record(entry);
      const names = ['普通有机肥', '高速有机肥', '极速有机肥', '飞速有机肥'];
      const name = names[ranchInventoryInt32(reward?.id) - 30] ?? '未知有机肥';
      note(`使用贝壳兑换[${name}]×${ranchRosterName(reward?.num)} 剩余贝壳：${shellsLeft}`);
    }
  }
  return true;
}

/** 0x7551b8 consumes the free attempt independently of NOZhuZao. */
export async function runFarmDailyForge(context: DailyRewardContext & {
  cgi: Pick<CgiClient, 'farmZhuZaoQuery' | 'farmZhuZaoClaim' | 'callNCOnce'>;
  form: { uIdx: string; uinY: string };
  autoForge: () => boolean;
}): Promise<boolean> {
  const { cgi, check, note, form, autoForge } = context;
  const query = await cgi.farmZhuZaoQuery();
  if (!check(query)) return false;
  const data = record(query.data);
  if (!query.ok || !data || !ranchTextIsZero(data.ecode)) return true;
  if (ranchInventoryInt64(data.dailyTool) === 0n) {
    const free = await cgi.farmZhuZaoClaim();
    if (!check(free)) return false;
    if (free.ok && ranchTextIsZero(record(free.data)?.ecode)) note('神铸灵宝免费铸造一次');
  }

  let available = ranchInventoryInt32(data.vt2991);
  while (autoForge() && available > 0) {
    const num = available >= 10 ? 10 : 1;
    const reply = await cgi.callNCOnce('NCFreeZhuZao', { ...form, num });
    if (!check(reply)) return false;
    const result = record(reply.data);
    if (!reply.ok || !result || !ranchTextIsZero(result.ecode)) break;
    note(`神铸灵宝铸造[${num}]次`);
    available = ranchInventoryInt32(result.vt2991);
  }
  return true;
}

/** 0x707dac counts lit crops per series. 0x708348 excludes IDs from the claimed-series list. */
export async function claimFarmBookSeriesRewards(context: DailyRewardContext & {
  cgi: Pick<CgiClient, 'getAllInfo' | 'callNC' | 'claimFarmBookSeries'>;
  form: { uIdx: string; uinY: string };
  crops: readonly CropInfo[];
  series: ReadonlyMap<number, string>;
  onCoins: (coins: bigint) => void;
}): Promise<boolean> {
  const { cgi, check, note, form, crops, series, onCoins } = context;
  if (series.size === 0 || crops.length === 0) return true;
  const harvests = await cgi.getAllInfo();
  if (!check(harvests)) return false;
  const history = experienceReply(harvests)?.repertory;
  if (!Array.isArray(history)) return true;
  const litCrops = new Set<number>();
  for (const item of history) {
    const row = record(item);
    if (ranchInventoryInt64(row?.harvestNumber) > 0n) {
      litCrops.add(ranchInventoryInt32(row?.cId));
    }
  }
  const listing = await cgi.callNC('NCCheckBooksList', form);
  if (!check(listing)) return false;
  const claimed = experienceReply(listing)?.list;
  if (!Array.isArray(claimed)) return true;
  const received = new Set(claimed.map(ranchInventoryInt32));
  const members = new Set<number>();
  const unfinished = new Set<number>();
  for (const crop of crops) {
    if (!crop.seriesId || !series.has(crop.seriesId)) continue;
    members.add(crop.seriesId);
    if (!litCrops.has(crop.id)) unfinished.add(crop.seriesId);
  }
  for (const [id, name] of series) {
    if (!members.has(id) || unfinished.has(id) || received.has(id)) continue;
    const reward = await cgi.claimFarmBookSeries(id);
    if (!check(reward)) return false;
    const result = record(reward.data);
    if (!result && !reward.ok) break;
    const coins = ranchInventoryInt64(result?.num);
    if (reward.ok && coins > 0n) {
      note(`领取图鉴 [${name}] 奖励 金币+${ranchRosterName(result?.num)}`);
      onCoins(coins);
    }
  }
  return true;
}

type ToolPackOptions = Pick<FarmOptions, 'autoBuy25Tool' | 'autoBuy25ToolLow' | 'autoBuy25FishTool' | 'autoBuy25FishToolLow'>;

/** 0x70f980 checks farm tool 2 and fish food 2 against the same bag snapshot, in that order. */
export async function buyDesktopFarmToolPacks(context: DailyRewardContext & {
  cgi: Pick<CgiClient, 'getUserSeed' | 'callNCOnce'>;
  form: { uIdx: string; uinY: string };
  options: () => ToolPackOptions;
  onInsufficient: (name: string) => void;
}): Promise<boolean> {
  const { cgi, check, note, form, options, onInsufficient } = context;
  const packs = [
    { enabled: 'autoBuy25Tool', minimum: 'autoBuy25ToolLow', type: 3, stockKey: 'tId', tId: 9107, name: '高速化肥礼包' },
    { enabled: 'autoBuy25FishTool', minimum: 'autoBuy25FishToolLow', type: 24, stockKey: 'fId', tId: 9201, name: '高级鱼食礼包' },
  ] as const;
  const initial = options();
  if (!packs.some((pack) => initial[pack.enabled] && initial[pack.minimum] > 0)) return true;
  const bag = await cgi.getUserSeed();
  if (!check(bag)) return false;
  if (!bag.ok || !Array.isArray(bag.data)) return true;
  const stockRows = bag.data.map(record);
  for (const pack of packs) {
    const settings = options();
    if (!settings[pack.enabled]) continue;
    const entry = stockRows.find((row) => integer(row?.type) === pack.type && integer(row?.[pack.stockKey]) === 2);
    const stock = entry ? integer(entry.amount) : 0;
    if (stock === undefined || stock < 0 || !(stock < settings[pack.minimum])) continue;
    const reply = await cgi.callNCOnce('NCBuyDQ', { ...form, type: pack.type, tId: pack.tId, number: 1 });
    if (!check(reply)) return false;
    const result = experienceReply(reply);
    if (integer(result?.code) === 1) {
      const coupon = integer(result?.coupon);
      note(`购买${pack.name}`, coupon === undefined ? undefined : `剩余点券 ${coupon}`);
    } else if (reply.raw.includes('没有足够的点券')) {
      onInsufficient(pack.name);
    }
  }
  return true;
}

export function farmFertilizerPrivilege(home: unknown, now: number): 0 | 1 | undefined {
  const user = record(record(home)?.user);
  if (!user) return;
  if ((integer(user.last_t) ?? 0) > now) return 1;
  if (integer(user.yellowstatus) === 2) return 0;
}

/** 0x705280 sums type-3 tool 1 and retains the final remainder request, including zero. */
export async function fillFarmMemberFertilizer(context: DailyRewardContext & {
  cgi: Pick<CgiClient, 'getUserSeed' | 'claimFarmVipFertilizer'>;
  buyType: 0 | 1;
  active: () => boolean;
}): Promise<{ ok: boolean; message: string }> {
  const { cgi, check, note, buyType, active } = context;
  const interrupted = { ok: false, message: '账号授权或工作状态已变更' };
  if (!active()) return interrupted;
  const bag = await cgi.getUserSeed();
  if (!check(bag) || !active()) return interrupted;
  if (!bag.ok || !Array.isArray(bag.data)) return { ok: false, message: '普通肥库存未确认' };
  let stock = 0;
  for (const value of bag.data) {
    const row = record(value);
    if (integer(row?.type) !== 3 || integer(row?.tId) !== 1) continue;
    const amount = integer(row?.amount);
    if (amount === undefined || amount < 0) return { ok: false, message: '普通肥库存未确认' };
    stock += amount;
  }
  const shortage = Math.max(0, 99999 - stock);
  const thousands = shortage > 1000 ? Math.trunc(shortage / 1000) : 0;
  const requests = [...Array<number>(thousands).fill(1000), shortage - 1000 * thousands];
  let succeeded = 0;
  let confirmed = 0;
  for (const count of requests) {
    if (!active()) return interrupted;
    const reply = await cgi.claimFarmVipFertilizer(buyType, count);
    if (!check(reply) || !active()) return interrupted;
    const data = record(reply.data);
    const code = integer(data?.code);
    if (reply.ok && code === 1) {
      succeeded++;
      confirmed += count;
    } else if (code === undefined && integer(data?.ecode) === undefined) {
      break;
    }
  }
  const ok = succeeded === requests.length;
  const message = ok ? `普通肥补领请求已确认（${confirmed} 份）` : `普通肥补领确认 ${succeeded}/${requests.length} 笔（${confirmed} 份）`;
  if (succeeded) note('年费黄钻或 VIP 普通肥', message);
  return { ok, message };
}

/** 0x6f1634 reads the reward amount for the deity on the own-farm home. */
export async function claimDesktopFarmTributeCoins(context: DailyRewardContext & {
  cgi: Pick<CgiClient, 'claimFarmTributeCoins'>;
  home: unknown;
}): Promise<boolean> {
  const deity = farmTributeDeity(record(context.home)?.items);
  if (!deity) return true;
  const reply = await context.cgi.claimFarmTributeCoins();
  if (!context.check(reply)) return false;
  const money = record(reply.data)?.money;
  if (reply.ok && ranchInventoryInt64(money) > 0n) context.note(`收取 [${deity.name}] 俸禄：${ranchRosterName(money)}`);
  return true;
}
