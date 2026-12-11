import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { experienceInteger as integer } from '../experience.js';
import { ranchInventoryInt32, ranchInventoryInt64, ranchRosterName } from './ranchInventoryFields.js';

type Row = Record<string, unknown>;

interface MobileRewardsContext {
  cgi: Pick<CgiClient, 'mobileAlarmGift' | 'mobileSigninInfo' | 'mobileSignin'>;
  check: (reply: CgiReply) => boolean;
  note: (action: string, detail?: string) => void;
  itemName: (id: number) => string | undefined;
}

interface FarmRewardsContext extends MobileRewardsContext {
  cgi: MobileRewardsContext['cgi'] & Pick<CgiClient, 'callNC' | 'callNCOnce'>;
  qq: string;
  fishName: (id: number) => string | undefined;
}

function object(value: unknown): Row | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Row;
}

function confirmed(reply: CgiReply): Row | undefined {
  const data = object(reply.data);
  const code = data?.ecode;
  if (reply.ok && (code === 0 || code === '0')) return data;
}

type GiftSource = { kind: 'wheel'; fishName: FarmRewardsContext['fishName'] }
  | { kind: 'alarm' | 'signin' };

function reportGifts(context: MobileRewardsContext, gifts: unknown, source: GiftSource): void {
  const wheel = source.kind === 'wheel';
  const label = wheel ? '领取手机农场大转轮奖励' : source.kind === 'alarm' ? '领取农场每日QQ闹钟应用奖励' : '手机农场签到成功';
  const prizes = Array.isArray(gifts) ? gifts.flatMap((value) => {
    const gift = object(value);
    const type = integer(gift?.type);
    const id = integer(gift?.id) ?? 0;
    const amount = integer(source.kind === 'signin' ? gift?.val : gift?.num);
    if (type === (wheel ? 6 : 106) && amount && amount > 0) return [`金币+${amount}`];
    if (type === (wheel ? 1 : 101) && id > 0 && (!wheel || amount !== undefined)) {
      return [`${context.itemName(id) ?? `种子 #${id}`}×${wheel ? amount : 1}`];
    }
    if (wheel && type === 23 && id > 0 && amount !== undefined) {
      const name = source.fishName(id);
      if (name) return [`${name}×${amount}`];
    }
    return [];
  }) : [];
  context.note(label, prizes.join('、') || undefined);
}

async function runFarmAlarmGift(context: MobileRewardsContext): Promise<boolean> {
  const reply = await context.cgi.mobileAlarmGift('farm');
  if (!context.check(reply)) return false;
  const data = confirmed(reply);
  if (data) reportGifts(context, data.item, { kind: 'alarm' });
  return true;
}

async function runFarmMobileSignin(context: MobileRewardsContext): Promise<boolean> {
  const { cgi, check } = context;
  const reply = await cgi.mobileSigninInfo('farm');
  if (!check(reply)) return false;
  if (!reply.ok || integer(object(object(reply.data)?.login)?.count) !== 1) return true;
  const signin = await cgi.mobileSignin('farm');
  if (!check(signin)) return false;
  const data = confirmed(signin);
  if (data) reportGifts(context, data.gifts, { kind: 'signin' });
  return true;
}

/** 0x70e1c0 runs all three mobile reward paths in order. */
export async function runFarmMobileRewards(context: FarmRewardsContext): Promise<boolean> {
  const { cgi, check } = context;
  const params = { uIdx: 0, uinY: context.qq, market: 1, appid: 353, version: '3.0.0', platform: 14 };
  if (!check(await cgi.callNC('NCNewAndroidHome', params))) return false;
  const draw = await cgi.callNCOnce('NCNewAndroid', params);
  if (!check(draw)) return false;
  const wheel = confirmed(draw);
  if (wheel) reportGifts(context, wheel.gift, { kind: 'wheel', fishName: context.fishName });
  return await runFarmAlarmGift(context) && await runFarmMobileSignin(context);
}

function ranchMobileReceipt(reply: CgiReply): Row | undefined {
  const status = reply.httpStatus ?? 200;
  if (reply.notFriend || status < 200 || status >= 300) return;
  return object(reply.data);
}

/** The native routine builds the log only after iterating the entire reward list. */
function reportRanchGifts(context: MobileRewardsContext, data: Row, signin: boolean): boolean {
  const gifts = signin ? data.gifts : data.item;
  if (!Array.isArray(gifts)) return false;
  const prizes: string[] = [];
  for (const value of gifts) {
    const gift = object(value);
    if (!gift) continue;
    const type = ranchInventoryInt64(gift.type);
    if (type === 101n) {
      const name = context.itemName(ranchInventoryInt32(gift.id));
      if (name === undefined) return false;
      prizes.push(`${name}×1`);
    } else if (type === 106n) {
      const amount = signin ? gift.val : gift.num;
      if (ranchInventoryInt64(amount) > 0n) prizes.push(`金币+${ranchRosterName(amount)}`);
    }
  }
  context.note(signin ? '手机牧场签到成功' : '领取牧场每日QQ闹钟应用奖励', prizes.join('、') || undefined);
  return true;
}

/** 0x6ae714 gates both pasture gifts on login.count=1. */
export async function runRanchMobileRewards(context: MobileRewardsContext): Promise<boolean> {
  const { cgi, check } = context;
  const info = await cgi.mobileSigninInfo('ranch');
  if (!check(info)) return false;
  if (ranchInventoryInt64(object(ranchMobileReceipt(info)?.login)?.count) !== 1n) return true;

  const signin = await cgi.mobileSignin('ranch');
  if (!check(signin)) return false;
  const signed = ranchMobileReceipt(signin);
  if (!signed || (ranchInventoryInt64(signed.ecode) === 0n && !reportRanchGifts(context, signed, true))) return true;

  const alarm = await cgi.mobileAlarmGift('ranch');
  if (!check(alarm)) return false;
  const gift = ranchMobileReceipt(alarm);
  if (gift && ranchInventoryInt64(gift.ecode) === 0n) reportRanchGifts(context, gift, false);
  return true;
}

type FarmAtlasActivityContext = Pick<FarmRewardsContext, 'check' | 'note'> & {
  cgi: Pick<CgiClient, 'farmAtlasActivityPack'>;
};

export const FARM_ATLAS_ACTIVITY_PACKS = [307, 308, 309] as const;

/** 0x70a300 uses the first item quantity to distinguish coins from farm experience. */
export async function claimFarmAtlasActivityPack({ cgi, check, note }: FarmAtlasActivityContext,
  packid: (typeof FARM_ATLAS_ACTIVITY_PACKS)[number]): Promise<{ field: 'money' | 'exp'; amount: number } | false | undefined> {
  const reply = await cgi.farmAtlasActivityPack(packid);
  if (!check(reply)) return false;
  const items = confirmed(reply)?.item;
  const amount = Array.isArray(items) ? integer(object(items[0])?.num) : undefined;
  if (amount === undefined || amount < -0x80000000 || amount > 0x7fffffff) return undefined;
  const coins = amount === 1000;
  note('领取图鉴奖励', `${coins ? '金币' : '经验'}+${amount}`);
  return { field: coins ? 'money' : 'exp', amount };
}

/** 0x709f88 prints the six server fields and calls 0x709dc0 after code=1. */
export async function runFarmAssessment({ cgi, qq, check, note }: FarmRewardsContext): Promise<boolean> {
  const params = { uIdx: 0, uinY: qq };
  const home = await cgi.callNC('NCScore', params);
  if (!check(home)) return false;
  const data = object(home.data);
  if (!home.ok || !data || integer(data.code) !== 1) return true;
  const [land, crop, fish, item, dog, score] = ['land', 'crop', 'fish', 'item', 'dog', 'score'].map((field) => {
    const value = data[field];
    return typeof value === 'string' || typeof value === 'number' ? value : '';
  });
  note('等级评估信息', `[土地 ${land}]+[作物 ${crop}]+[鱼 ${fish}]+[装饰 ${item}%]+[狗 ${dog}%]=[总分 ${score}]`);
  const draw = await cgi.callNCOnce('NCScoreDraw', params);
  if (!check(draw)) return false;
  if (confirmed(draw)) note('自动领取等级评估奖励');
  return true;
}
