import type { ActivityItemView } from '../api';

export interface ActivityChoice {
  id: number;
  name: string;
}

export interface ActivityConverterChoiceGroup {
  activityId: string;
  prizes: ActivityChoice[];
  materials: ActivityChoice[];
}

export const ACTIVITY_GROUP_LABELS: Record<ActivityItemView['group'], string> = {
  farm: '农场常驻/限时',
  mine_app: '矿山·应用端',
  vip_weekly: 'VIP·周常·补领',
  pasture: '牧场常驻/限时',
};

export const ACTIVITY_STATUS_META: Record<ActivityItemView['status'], { text: string; color: string }> = {
  claimed: { text: '已领取', color: 'var(--green)' },
  online: { text: '在线/已巡检', color: 'var(--accent)' },
  inactive: { text: '本期未开', color: 'var(--text-tertiary)' },
  disabled: { text: '已关闭', color: 'var(--text-quaternary)' },
  error: { text: '需检查', color: 'var(--orange)' },
  idle: { text: '待自动巡检', color: 'var(--text-secondary)' },
};

export const ACTIVITY_SPECIAL_SUBTABS: Readonly<Record<string, string>> = {
  Farm30XingJuBianLiang: 'ActFarmSpecial',
  FarmYanLingChouKa: 'ActFarmSpecial',
  FarmWuHuaMiXin: 'ActFarmSpecial',
  FarmMuGuang: 'ActFarmSpecial',
  Farm30ShenHaiZhuanZhuanLe: 'ActFarmSpecial',
  Farm30XianHuangDianJiang: 'ActFarmSpecial',
  FarmFriend: 'ActFarmSpecial',
  Farm30Passport: 'ActFarmSpecial',
  AppFarm30Passport: 'ActMineSpecial',
  AppFarm30XinNianKuangGong: 'ActMineSpecial',
  AppFarmYueDuChongZhiFanLi: 'ActMineSpecial',
  AppFarmJingDing: 'ActMineSpecial',
  MineActivitymineunearth: 'ActMineSpecial',
  FarmPartConversion: 'ActMineSpecial',
  MineBaoShiChouJiang: 'ActMineSpecial',
  PastureJingLingQiYu: 'ActRanchSpecial',
  PastureShouHuoShiGuang: 'ActRanchSpecial',
  ActivityFuShengRuoMeng: 'ActCollab',
  ActivityYuYueLongMen: 'ActCollab',
  ActivitySheJianMeiShi: 'ActCollab',
};

export const ACTIVITY_RETRY_OPTIONS: ReadonlyArray<{ value: 5 | 60; label: string }> = [
  { value: 60, label: '60 分钟（常规）' },
  { value: 5, label: '5 分钟（短间隔）' },
];

export const PART_CONV_MODE_OPTIONS: ReadonlyArray<{ value: 'preset' | 'selected'; label: string }> = [
  { value: 'preset', label: '预设顺序模式' },
  { value: 'selected', label: '自定义双列表模式' },
];

/** 转换器候选项离线回退清单（实时配置到达后自动被快照 converters 替换）。 */
export const PART_CONVERTER_FALLBACK: ActivityConverterChoiceGroup = {
  activityId: 'ActivityPartConversionEntranceController',
  prizes: [
    { id: 1, name: '财宝山碎片1级' },
    { id: 2, name: '炼金石' },
    { id: 3, name: '四星碎片选择包' },
    { id: 4, name: '宝石' },
    { id: 5, name: '财宝币' },
    { id: 6, name: '铂金' },
  ],
  materials: [
    { id: 1, name: '红色招聘券' },
    { id: 2, name: '绿色招聘券' },
    { id: 3, name: '小勇气瓶' },
    { id: 4, name: '小生命瓶' },
  ],
};

export function normalizeIdList(raw: unknown): number[] {
  if (!Array.isArray(raw)) return [];
  const seen = new Set<number>();
  const out: number[] = [];
  for (const item of raw) {
    const n = Number(item);
    if (Number.isInteger(n) && n > 0 && !seen.has(n)) {
      seen.add(n);
      out.push(n);
    }
  }
  return out;
}

export function formatActivityClock(ts: number | null | undefined, unit: 'ms' | 'sec' = 'ms'): string {
  if (!ts || !Number.isFinite(ts)) return '尚未执行';
  const ms = unit === 'sec' ? ts * 1000 : ts;
  return new Date(ms).toLocaleTimeString('zh-CN', { hour12: false });
}
