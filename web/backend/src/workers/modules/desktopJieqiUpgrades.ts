import type { FarmOptions } from '../../config.js';
import type { CgiClient, CgiReply } from '../../qq/cgi.js';
import { experienceInteger as integer } from '../experience.js';
import { timeYardBlocked, timeYardReply, timeYardWriteUnknown } from './timeYard.js';

const desktopShopChoices = new Set([
  '节气点', '有机化肥', '黄金手套', '三色精华', '七彩精华', '深海红晶石', '深海蓝晶石', '深海绿晶石', '深海黄晶石',
  '白色营养液', '红色营养液', '黄色营养液',
]);

const skillGroups = [
  { name: '收获果实数量增加', ids: [3, 13, 16, 22] },
  { name: '铲地获得种子概率', ids: [4, 6, 19, 21] },
  { name: '铲地可能获得节气点数量', ids: [5, 10, 15, 24] },
  { name: '铲地获得节气点概率', ids: [9, 11, 14, 20] },
  { name: '成长速度', ids: [1, 8, 18, 23] },
  { name: '收获经验', ids: [2, 7, 12, 17] },
];
const solarTerms = ['立春', '雨水', '惊蛰', '春分', '清明', '谷雨', '立夏', '小满', '芒种', '夏至', '小暑', '大暑',
  '立秋', '处暑', '白露', '秋分', '寒露', '霜降', '立冬', '小雪', '大雪', '冬至', '小寒', '大寒'];
export const desktopJieqiSkillMax = 30;

type Row = Record<string, unknown>;
export type DesktopJieqiUpgradeMode = 'both' | 'shop' | 'skills';

export interface DesktopJieqiUpgradeOptions {
  cgi: Pick<CgiClient, 'callNC' | 'callNCOnce'>;
  farm: Pick<FarmOptions, 'hbAutoShopBuy' | 'hbAutoShopBuyItem' | 'hbWishSkill' | 'hbWishSkillItem' | 'jieqiToolExchange' | 'jieqiSkillUpgrade'>;
  allowWrites?: boolean;
  active?: () => boolean;
  onAction: (label: string) => void;
}

export interface DesktopJieqiUpgradeResult {
  actions: number;
  bought: number;
  upgraded: number;
  stopped?: CgiReply;
  summary: string;
}

interface SunOffer {
  id: number;
  name: string;
  amount?: number;
  price: number;
  bought: number;
  limit: number;
}

function row(value: unknown): Row | undefined {
  if (value && typeof value === 'object' && !Array.isArray(value)) return value as Row;
}

export function desktopJieqiSunOffers(value: unknown): SunOffer[] {
  if (!Array.isArray(value)) return [];
  return value.flatMap((entry) => {
    const item = row(entry);
    const id = integer(item?.itemId);
    const price = integer(item?.price);
    const bought = integer(item?.buyTimes);
    const limit = integer(item?.buyTimesLimit);
    if (id === undefined || id <= 0 || price === undefined || price < 0 || bought === undefined || bought < 0
      || limit === undefined || limit < 0 || typeof item?.name !== 'string') return [];
    return [{ id, name: item.name, amount: integer(item.num), price, bought, limit }];
  });
}

export function desktopJieqiShopMatches(choice: string, offer: SunOffer): boolean {
  const id = integer(choice);
  if (id !== undefined) return offer.id === id;
  // DFM displays 七色精华. The matching string for that selection is 七彩精华.
  const name = choice === '七色精华' ? '七彩精华' : choice;
  if (!desktopShopChoices.has(name)) return false;
  // 0x744015 uses Pos only for 有机化肥. The other branches compare the complete name.
  return name === '有机化肥' ? offer.name.includes(name) : offer.name === name;
}

export function desktopJieqiSkillMatches(choice: string, id: number): boolean {
  const savedId = integer(choice);
  return savedId === undefined ? skillGroups.find(({ name }) => name === choice)?.ids.includes(id) === true : savedId === id;
}

export function desktopJieqiSkillDetails(id: number, effect?: unknown) {
  const group = skillGroups.find(({ ids }) => ids.includes(id));
  const value = integer(effect);
  return {
    name: solarTerms[id - 1],
    group: group?.name,
    effect: value === undefined ? undefined : group === skillGroups[2] ? String(value) : `${value / 100}%`,
  };
}

async function buyWithSun(options: DesktopJieqiUpgradeOptions, result: DesktopJieqiUpgradeResult, write: boolean): Promise<void> {
  const reply = await options.cgi.callNC('NCHBShopHome', { type: 2 });
  result.actions++;
  if (options.active?.() === false) return;
  if (timeYardBlocked(reply)) { result.stopped = reply; return; }
  const data = timeYardReply(reply);
  const balance = integer(data?.sun);
  if (!write || balance === undefined || balance < 0) return;
  const offer = desktopJieqiSunOffers(data?.itemList).find((item) => item.bought < item.limit && item.price <= balance
    && desktopJieqiShopMatches(options.farm.hbAutoShopBuyItem, item));
  if (!offer) return;

  // 0x744109 advances the local attempt counter even on a definite rejection.
  let sun = balance;
  for (let tried = offer.bought; tried < offer.limit && offer.price <= sun; tried++) {
    if (options.active?.() === false) return;
    const purchase = await options.cgi.callNCOnce('NCHBShopBuy', { type: 2, id: offer.id });
    result.actions++;
    if (options.active?.() === false) return;
    if (timeYardBlocked(purchase) || timeYardWriteUnknown(purchase)) { result.stopped = purchase; return; }
    const outcome = timeYardReply(purchase);
    if (!outcome) continue;
    result.bought++;
    options.onAction(`阳光商店兑换 ${offer.name}`);
    const remaining = integer(outcome.sun);
    if (remaining === undefined || remaining < 0) {
      result.stopped = { ...purchase, message: '兑换已确认，阳光余额未确认' };
      return;
    }
    sun = remaining;
  }
}

async function upgradeBlessings(options: DesktopJieqiUpgradeOptions, result: DesktopJieqiUpgradeResult, write: boolean): Promise<void> {
  const reply = await options.cgi.callNC('NCHBSkillHome', {});
  result.actions++;
  if (options.active?.() === false) return;
  if (timeYardBlocked(reply)) { result.stopped = reply; return; }
  const data = timeYardReply(reply);
  let points = integer(data?.yinyangDian);
  if (!write || points === undefined || points < 0 || !Array.isArray(data?.skillList)) return;

  const attempted = new Set<number>();
  for (const entry of data.skillList) {
    if (options.active?.() === false) return;
    const skill = row(entry);
    const id = integer(skill?.id);
    const lv = integer(skill?.lv);
    const cost = integer(skill?.needExp);
    if (id === undefined || id < 1 || id > solarTerms.length || lv === undefined || lv < 0 || lv >= desktopJieqiSkillMax
      || cost === undefined || cost < 0 || cost > points || attempted.has(id) || !desktopJieqiSkillMatches(options.farm.hbWishSkillItem, id)) continue;
    attempted.add(id);
    const upgrade = await options.cgi.callNCOnce('NCHBSkillLevelUp', { skillid: id });
    result.actions++;
    if (options.active?.() === false) return;
    if (timeYardBlocked(upgrade) || timeYardWriteUnknown(upgrade)) { result.stopped = upgrade; return; }
    const outcome = timeYardReply(upgrade);
    if (!outcome) continue;
    const detail = desktopJieqiSkillDetails(id, outcome.effectValue);
    result.upgraded++;
    options.onAction(`升级${detail.name}祝福 · ${detail.group}${detail.effect === undefined ? '' : ` ${detail.effect}`}`);
    points = integer(outcome.yinyangDian);
    if (points === undefined || points < 0) {
      result.stopped = { ...upgrade, message: '升级已确认，节气点余额未确认' };
      return;
    }
  }
}

export async function runDesktopJieqiUpgrades(options: DesktopJieqiUpgradeOptions, mode: DesktopJieqiUpgradeMode): Promise<DesktopJieqiUpgradeResult> {
  const result: DesktopJieqiUpgradeResult = { actions: 0, bought: 0, upgraded: 0, summary: '' };
  const { farm } = options;
  const allow = options.allowWrites !== false;
  if (mode !== 'skills' && options.active?.() !== false) {
    await buyWithSun(options, result, allow && (mode === 'shop' || farm.hbAutoShopBuy || farm.jieqiToolExchange));
  }
  if (mode !== 'shop' && !result.stopped && options.active?.() !== false) {
    await upgradeBlessings(options, result, allow && (mode === 'skills' || farm.hbWishSkill || farm.jieqiSkillUpgrade));
  }
  const notes: string[] = [];
  if (result.bought) notes.push(`确认兑换 ${result.bought} 次`);
  if (result.upgraded) notes.push(`确认祝福升级 ${result.upgraded} 项`);
  if (result.stopped) notes.push(result.stopped.message);
  result.summary = notes.join(' · ') || '没有新增确认的兑换或升级';
  return result;
}
