import { formatDesktopListDate } from '../utils/desktopListSort';
import { ranchCountdown, ranchDateText, ranchDayFromMilliseconds } from '../utils/friendListTime';
import React, { useEffect, useLayoutEffect, useMemo, useRef, useState } from 'react';
import { api, type Options, type Status } from '../api';
import {
  IconFish,
  IconMore,
  IconPaw,
  IconRefresh,
  IconSparkles,
  IconSprout,
} from './Icons';
import { ContextMenu, EmptyState, SegmentedControl, TablePager, useContextMenu, usePagination } from './MacControls';
import { getLandStyle, LandBadge, magicLandColorByLevel } from './LandBadge';
import { NativeModulePanel } from './NativeModulePanel';
import { GuardEquipPanel } from './GuardEquipPanel';
import { SpriteRankBadge } from './SpriteRankBadge';
import { ZxzPanel } from './ZxzPanel';
import { DragonGateHelpPanel } from './DragonGateHelpPanel';
import { GearConfigButton, TabConfigModal, type TabConfigSpec } from './TabConfigModal';
import { ConfirmDialog } from './ConfirmDialog';
import { DesktopSortHeader, useDesktopRowOrder } from './DesktopList';
import { formatCnNumber, formatExactNumber } from '../utils/format';

const DreamArenaPanel = React.lazy(() => import('./DreamArenaPanel').then(m => ({default:m.DreamArenaPanel})));

interface System20ViewProps {
  ranchTimeMode: [boolean, (value: boolean) => void];
  id: number;
  status: Status;
  options: Options;
  onSavedOptions: (o: Options) => void;
  onStatusUpdate?: (s: Status) => void;
  onOpenActivities?: () => void;
}

type Farm20Page = 'Normal' | 'MagicPool' | 'Mine' | 'Family';
type NormalSectionFilter = 'all' | 'hive' | 'order' | 'fuse' | 'xiaotan' | 'fish' | 'deepsea';
type Ranch20Page = 'Research' | 'HighAnimal' | 'Tree' | 'Sprite' | 'RanchFamily' | 'Dreamland';

function formatRipeIn(sec: number | null): string {
  if (sec == null) return '—';
  if (sec <= 0) return '已成熟';
  const totalMin = Math.round(sec / 60);
  if (totalMin < 60) return `${totalMin} 分钟`;
  const h = Math.floor(totalMin / 60);
  const m = totalMin % 60;
  if (h < 24) return m > 0 ? `${h}小时${m}分` : `${h}小时`;
  const d = Math.floor(h / 24);
  const rh = h % 24;
  return rh > 0 ? `${d}天${rh}小时` : `${d}天`;
}

function formatResearchCountdown(readyAt: number | undefined, now: number, fallback: string, readyLabel = '可收获'): string {
  if (readyAt === undefined) return fallback;
  const seconds = Math.ceil((readyAt - now) / 1000);
  if (seconds <= 0) return readyLabel;
  return seconds < 60 ? `剩 ${seconds} 秒` : `剩 ${Math.ceil(seconds / 60)} 分`;
}

const deepSeaDateFormat = new Intl.DateTimeFormat('sv-SE', {
  timeZone: 'Asia/Shanghai', year: 'numeric', month: '2-digit', day: '2-digit',
  hour: '2-digit', minute: '2-digit', second: '2-digit', hourCycle: 'h23',
});

function formatDeepSeaTime(readyAt: number | undefined, now: number, absolute: boolean, fallback: string, expired: string): string {
  if (readyAt === undefined || Math.abs(readyAt) > 8_640_000_000_000) return fallback;
  const remaining = readyAt * 1000 - now;
  if (remaining <= 0) return expired;
  if (absolute) {
    const date = deepSeaDateFormat.format(readyAt * 1000);
    const [dateText, time] = date.split(' ');
    const [year, month, day] = dateText.split('-');
    return formatDesktopListDate(year, month, day) + ' ' + time;
  }
  const seconds = Math.ceil(remaining / 1000);
  return [Math.floor(seconds / 3600), Math.floor(seconds / 60) % 60, seconds % 60]
    .map((part) => String(part).padStart(2, '0')).join(':');
}

type BirdColumn = 'slot' | 'name' | 'level' | 'time';
type HighColumn = BirdColumn | 'feed';
type HighTableRow = NonNullable<Status['ranch']['highAnimals']>[number] & { position: number };
function highAnimalCell(row: HighTableRow, column: HighColumn, now: number, absolute: boolean) {
  if (column === 'slot') return String(row.position);
  if (column === 'name') return row.name;
  if (column === 'level') return row.levelText ?? `${row.stars} 星`;
  if (column === 'feed') return String(row.feedStock ?? (row.levelText === undefined ? row.feed ?? '' : ''));
  if (row.levelText === '' && row.feedStock === undefined) return '';
  if (absolute) return ranchDateText(row.readyAt, row.readyDay);
  const whenDue = row.status === '待饲养' ? '空闲' : row.readyAt !== undefined && (row.status === '可收获' || row.status === '饲养中' || row.status === '状态 1') ? '可收获' : '';
  return row.readyAt === undefined ? whenDue : ranchCountdown(row.readyDay ?? ranchDayFromMilliseconds(row.readyAt), now) ?? whenDue;
}
type ResearchTableRow = NonNullable<Status['ranch']['research']>[number] & { position: number };
function researchCell(row: ResearchTableRow, column: BirdColumn, now: number, absolute: boolean) {
  if (column === 'slot') return String(row.position);
  const empty = row.state === '未科研';
  if (column === 'name') return empty ? '空位' : row.animalName;
  if (empty) return '';
  if (column === 'level') return row.level === null || row.level < 0 ? '未知' : String(row.level);
  if (row.readyAt === undefined) return '';
  if (absolute) return ranchDateText(row.readyAt, row.readyDay);
  return ranchCountdown(row.readyDay ?? ranchDayFromMilliseconds(row.readyAt), now) ?? '科研完毕';
}
type BirdTableRow = NonNullable<Status['ranch']['birds']>[number] | { slot: number };
function birdCell(row: BirdTableRow, column: BirdColumn, now: number, absolute: boolean) {
  if (column === 'slot') return String(row.slot);
  if (!('id' in row)) return '';
  if (column === 'name') return row.name;
  if (column === 'level') return `[${['', 'C', 'B', 'A', 'S'][row.rank] ?? ''}](${row.lv}级)`;
  if (absolute) return row.id ? ranchDateText(row.readyAt, row.readyDay) : '';
  const resting = row.status === '栖息中';
  if (!resting && row.status !== '觅食中' && !row.assisted) return '';
  const countdown = row.readyAt === undefined ? undefined : ranchCountdown(row.readyDay ?? ranchDayFromMilliseconds(row.readyAt), now);
  if (countdown === undefined) return resting ? '空闲' : '可收获';
  return countdown + (resting ? '(休息中)' : '(觅食中)');
}

type DeepSeaView = NonNullable<Status['farm']['deepSea']>;
type SubmarineColumn = 'number' | 'level' | 'depth' | 'status' | 'time';
type DeepSeaOrderColumn = 'number' | 'details' | 'time';

function submarineSortText(row: DeepSeaView['submarines'][number], column: SubmarineColumn, now: number, absolute: boolean) {
  const bonus = row.explorationBonus ?? 0;
  if (column === 'number') return String(row.slot ?? row.index);
  if (column === 'level') return String(row.level);
  if (column === 'depth') return String(row.high + bonus);
  if (column === 'time') {
    const expired = row.status === '探险中' ? '可返航' : row.status === '待结算' ? '可收获' : '';
    return formatDeepSeaTime(row.readyAt, now, absolute, expired, expired);
  }
  const status = row.status === '探险中' ? `探险海域${row.area ?? 0}`
    : row.status === '待结算' ? `返航海域${row.area ?? 0}` : row.status === '待命' ? '空闲中' : '';
  if (!status) return '';
  const depth = `${row.high}${bonus ? `+${bonus}` : ''}`;
  return `${status} Lv.${row.level} 深${depth} 固${row.durability ?? 0} 武${row.armament ?? 0} 闪${row.evasion ?? 0} 幸${row.luck ?? 0}`;
}

function deepSeaOrderSortText(row: DeepSeaView['orders'][number], column: DeepSeaOrderColumn, now: number, absolute: boolean) {
  if (column === 'number') return String(row.idx);
  if (column === 'time') {
    const available = row.status === '待提交' ? row.affordable ? '可提交' : '材料不足' : '';
    return formatDeepSeaTime(row.readyAt, now, absolute, available, '');
  }
  if (row.status === '冷却中') return '订单刷新中';
  if (row.status !== '待提交') return '';
  const materials = row.needs ? `${row.needs.replaceAll(' + ', ' ')} ` : '';
  return `${materials} 经验+${row.exp} 金币+${row.coin}`;
}

export function System20View({
  ranchTimeMode: [showRanchTime, setShowRanchTime],
  id,
  status,
  options,
  onSavedOptions,
  onStatusUpdate,
}: System20ViewProps) {
  const [domain, setDomain] = useState<'NC' | 'MC'>('NC');
  const [farmPage, setFarmPage] = useState<Farm20Page>('Normal');
  const [normalFilter, setNormalFilter] = useState<NormalSectionFilter>('all');
  const [ranchPage, setRanchPage] = useState<Ranch20Page>('Research');
  const [mpSubTab, setMpSubTab] = useState<'land' | 'hero' | 'equip' | 'gem_yanling' | 'lingbao' | 'arena' | 'pasture' | 'battles'>('land');
  const [mineSubTab, setMineSubTab] = useState<'mine' | 'mine_dream' | 'mine_furnace' | 'mine_coop_shop'>('mine');
  const [configSpec, setConfigSpec] = useState<TabConfigSpec | null>(null);
  const [showDeepSeaTime, setShowDeepSeaTime] = useState(false);
  const [busy, setBusy] = useState(false);
  const [notice, setNotice] = useState('');
  const [confirmEssenceRefresh, setConfirmEssenceRefresh] = useState(false);
  const ranchGeneration = useRef(0);
  const lastActionDomain = useRef<'farm' | 'ranch'>();
  useLayoutEffect(() => {
    if (lastActionDomain.current === 'ranch') {
      setBusy(false);
      setNotice('');
    }
    return () => { ranchGeneration.current++; };
  }, [id, status.authorizationRevision]);
  const [ctx, openCtx, closeCtx] = useContextMenu();
  useLayoutEffect(() => {
    if (domain === 'MC') closeCtx();
  }, [domain, id, status.authorizationRevision, closeCtx]);

  const f = status.farm;
  const r = status.ranch;
  const pastureClock = r.serverTime ?? status.serverTime;
  const farmClock = f.essence?.serverTime ?? status.serverTime;
  const slotClockOrigin = domain === 'MC' ? pastureClock : farmClock;
  const [slotClock, setSlotClock] = useState(slotClockOrigin);
  const stallNow = Math.floor(status.serverTime / 1000);
  const stallAdRunning = f.xiaotan?.shelves.some((row) => row.status === '在售' && row.adUntil !== undefined && row.adUntil >= stallNow) ?? false;
  const clockRows = domain === 'NC'
    ? (farmPage === 'Normal' && (normalFilter === 'all' || normalFilter === 'fuse') ? f.essence?.boxes : undefined)
    : ranchPage === 'Research' ? r.research : ranchPage === 'HighAnimal' ? r.highAnimals
      : ranchPage === 'Tree' ? r.birds : undefined;
  const showDeepSeaClock = domain === 'NC' && farmPage === 'Normal' && (normalFilter === 'all' || normalFilter === 'deepsea');
  const deepSeaClockRows = showDeepSeaClock ? [...(f.deepSea?.submarines ?? []), ...(f.deepSea?.orders ?? [])] : [];
  const transportClockRows = domain === 'NC' && farmPage === 'Normal' && (normalFilter === 'all' || normalFilter === 'order') ? f.orders ?? [] : [];
  const slotDeadline = Math.max(0, ...(clockRows ?? []).map((slot) => slot.readyAt ?? 0),
    ...deepSeaClockRows.map((row) => (row.readyAt ?? 0) * 1000),
    ...transportClockRows.map((row) => Math.max(row.readyAt ?? 0, row.refreshAt ?? 0) * 1000 + 1000));
  const canRefreshEssence = f.essence?.couponBalance === undefined || f.essence.couponBalance >= 200;
  useEffect(() => {
    setSlotClock(slotClockOrigin);
    if (slotDeadline < slotClockOrigin) return;
    const startedAt = performance.now();
    const timer = window.setInterval(() => {
      const now = slotClockOrigin + performance.now() - startedAt;
      setSlotClock(now);
      if (now > slotDeadline) window.clearInterval(timer);
    }, 1000);
    return () => window.clearInterval(timer);
  }, [slotClockOrigin, slotDeadline]);

  const runAction = async (
    label: string,
    channel: 'farm' | 'ranch',
    extra?: Record<string, unknown>,
  ) => {
    const generation = ranchGeneration.current;
    const current = () => channel !== 'ranch' || ranchGeneration.current === generation;
    lastActionDomain.current = channel;
    setBusy(true);
    setNotice('');
    try {
      const res = await api.action(id, label, channel, extra);
      if (!current()) return;
      if (res.status) onStatusUpdate?.(res.status);
      if (res.message) setNotice(res.message);
    } catch (e) {
      if (current()) setNotice(`操作失败：${String(e)}`);
    } finally {
      if (current()) setBusy(false);
    }
  };

  const act = (label: string, channel: 'farm' | 'ranch', extra?: Record<string, unknown>) => () => {
    void runAction(label, channel, extra);
  };

  const toggleFarmOpt = async (patch: Record<string, unknown>) => {
    const saved = await api.saveOptions(id, { farm: patch });
    onSavedOptions(saved.options);
  };

  const toggleRanchOpt = async (patch: Record<string, unknown>) => {
    const generation = ranchGeneration.current;
    const saved = await api.saveOptions(id, { ranch: patch });
    if (generation === ranchGeneration.current) onSavedOptions(saved.options);
  };

  const refreshEssenceList = () => {
    if (busy || !canRefreshEssence) return;
    setConfirmEssenceRefresh(true);
  };

  const openNormalConfig = (initialTab?: string) => {
    const defaultByFilter: Record<NormalSectionFilter, string> = {
      all: 'WishTree',
      hive: 'Hive',
      order: 'Order',
      fuse: 'SeedFuse',
      xiaotan: 'XiaoTan',
      fish: 'FishTab',
      deepsea: 'DeepSea',
    };
    setConfigSpec({
      title: '农场 2.0 常规 · 配置',
      subtitle: '许愿树、蜂巢、运输机订单、加工坊、种子精华、路边小摊、鱼塘与深海探险策略',
      domain: 'farm',
      scope: 'all',
      allowedTabIds: ['WishTree', 'Hive', 'Order', 'Work', 'SeedFuse', 'XiaoTan', 'FishTab', 'DeepSea'],
      initialTab: initialTab || defaultByFilter[normalFilter],
    });
  };

  const openFarmTabConfig = () => {
    if (farmPage === 'Normal') {
      openNormalConfig();
      return;
    }
    if (farmPage === 'MagicPool') {
      const mpSubMap: Record<typeof mpSubTab, { tab: string; subTab?: string; title: string }> = {
        land: { tab: 'MagicPool', subTab: 'MpPlant', title: '魔法池土地与玄元种植 · 配置' },
        hero: { tab: 'MagicPool', subTab: 'MpPlant', title: '魔法池守卫与通天塔 · 配置' },
        equip: { tab: 'MagicPool', subTab: 'MpEquipGemYl', title: '守卫装备 / 宝石 / 言灵 · 配置' },
        gem_yanling: { tab: 'MagicPool', subTab: 'MpEquipGemYl', title: '宝石合成 / 镶嵌 / 言灵 · 配置' },
        lingbao: { tab: 'LingBao', title: '灵宝系统 · 配置' },
        arena: { tab: 'MagicPool', subTab: 'MpArena', title: '梦幻竞技场 · 配置' },
        pasture: { tab: 'MagicPool', subTab: 'MpPasture', title: '牧野争霸 · 配置' },
        battles: { tab: 'MagicPool', subTab: 'MpBattles', title: '通天塔 / 试炼塔 / 远征 / 家族战 / 秘境 · 配置' },
      };
      const cur = mpSubMap[mpSubTab];
      setConfigSpec({
        title: cur.title,
        subtitle: '魔法池全系功能配置（种植玄元 / 装备宝石言灵 / 灵宝 / 梦幻竞技场 / 牧野争霸 / 塔与战事秘境 / 晶石兑换）',
        domain: 'farm',
        scope: '2.0',
        allowedTabIds: ['MagicPool', 'LingBao'],
        initialTab: cur.tab,
        initialSubTab: cur.subTab,
      });
      return;
    }
    if (farmPage === 'Mine') {
      const mineSubMap: Record<typeof mineSubTab, { subTab: string; title: string }> = {
        mine: { subTab: 'MineClassic', title: '经典矿山与外矿 · 配置' },
        mine_dream: { subTab: 'MineDream', title: '梦幻矿山与赤晶 · 配置' },
        mine_furnace: { subTab: 'MineFurnace', title: '装备熔炉与组套 · 配置' },
        mine_coop_shop: { subTab: 'MineCoopShop', title: '矿山合作社 / 商店 / 竞技场 · 配置' },
      };
      const cur = mineSubMap[mineSubTab];
      setConfigSpec({
        title: cur.title,
        subtitle: '矿山全套配置（经典与外矿 / 梦幻与赤晶 / 熔炉与装备组套 / 合作社·商店·竞技场）',
        domain: 'farm',
        scope: '2.0',
        allowedTabIds: ['Mine'],
        initialTab: 'Mine',
        initialSubTab: cur.subTab,
      });
      return;
    }
    setConfigSpec({
      title: '农场家族 · 配置',
      domain: 'farm',
      scope: '2.0',
      allowedTabIds: ['Family'],
      initialTab: 'Family',
    });
  };

  const openRanchTabConfig = () => {
    const map: Record<Ranch20Page, { title: string; tabId: string }> = {
      Research: { title: '牧场科研 · 配置', tabId: 'Research' },
      HighAnimal: { title: '饲养大厅 / 大树 / 花园 · 配置', tabId: 'HighAinmalsTree' },
      Tree: { title: '栖息大树 / 大厅 / 花园 · 配置', tabId: 'HighAinmalsTree' },
      Sprite: { title: '精灵花园 / 大厅 / 大树 · 配置', tabId: 'HighAinmalsTree' },
      RanchFamily: { title: '牧场家族 · 配置', tabId: 'RanchFamily' },
      Dreamland: { title: '老农梦境 · 配置', tabId: 'Dreamland' },
    };
    const item = map[ranchPage];
    setConfigSpec({
      title: item.title,
      domain: 'ranch',
      scope: '2.0',
      allowedTabIds: [item.tabId],
      initialTab: item.tabId,
    });
  };

  const essenceCount = (f.essence?.boxes?.length ?? 0) + (f.essence?.compose?.length ?? 0);

  const essenceRows = useMemo(
    () => [
      ...(f.essence?.boxes ?? []).map((b, index) => ({ kind: 'box' as const, box: b, index })),
      ...(f.essence?.compose ?? []).map((c, index) => ({ kind: 'compose' as const, compose: c, index })),
    ],
    [f.essence?.boxes, f.essence?.compose],
  );

  const hivePager = usePagination(f.hive?.bees ?? [], 20, `hive|${id}`);
  const ordersPager = usePagination(f.orders ?? [], 20, `orders|${id}`);
  const essencePager = usePagination(essenceRows, 20, `essence|${id}`);
  const shelvesPager = usePagination(f.xiaotan?.shelves ?? [], 20, `shelves|${id}`);
  const fishPager = usePagination(f.fish?.list ?? [], 20, `fish20|${id}`);
  const magicLandsPager = usePagination(f.magicPool?.lands ?? [], 20, `magicLands|${id}`);
  const magicHeroesPager = usePagination(f.magicPool?.heroes ?? [], 20, `magicHeroes|${id}`);
  const subsTable = useDesktopRowOrder(f.deepSea?.submarines ?? [], id, f.deepSea?.viewRevision, (row) => row.index,
    (row, column: SubmarineColumn) => submarineSortText(row, column, slotClock, showDeepSeaTime));
  const deepSeaOrderTable = useDesktopRowOrder(f.deepSea?.orders ?? [], id, f.deepSea?.viewRevision, (row) => row.idx,
    (row, column: DeepSeaOrderColumn) => deepSeaOrderSortText(row, column, slotClock, showDeepSeaTime));
  const subsPager = usePagination(subsTable.rows, 20, `subs|${id}|${subsTable.sort?.column ?? ''}|${subsTable.sort?.direction ?? ''}`);
  const dsOrdersPager = usePagination(deepSeaOrderTable.rows, 20,
    `dsOrders|${id}|${deepSeaOrderTable.sort?.column ?? ''}|${deepSeaOrderTable.sort?.direction ?? ''}`);
  const researchRows = (r.research ?? []).map((row, i) => ({ ...row, position: i + 1 }));
  const researchTable = useDesktopRowOrder(researchRows, id, `${status.authorizationRevision}|${r.researchRevision}`, row => row.position,
    (row, column: BirdColumn) => researchCell(row, column, slotClock, showRanchTime));
  const researchPager = usePagination(researchTable.rows, 20, `research|${id}|${researchTable.sort?.column}|${researchTable.sort?.direction}`);
  const highRows = (r.highAnimals ?? []).map((row, i) => ({ ...row, position: i + 1 }));
  const highTable = useDesktopRowOrder(highRows, id, `${status.authorizationRevision}|${r.highAnimalsRevision}`, row => row.position,
    (row, column: HighColumn) => highAnimalCell(row, column, slotClock, showRanchTime));
  const highAnimalsPager = usePagination(highTable.rows, 20, `highAnimals|${id}|${highTable.sort?.column}|${highTable.sort?.direction}`);
  const birdRows: BirdTableRow[] = [...(r.birds ?? []), ...(r.birdTree?.emptySlots ?? []).map(slot => ({ slot }))];
  birdRows.sort((a, b) => a.slot - b.slot);
  const birdsTable = useDesktopRowOrder(birdRows, id, `${status.authorizationRevision}|${r.birdRosterRevision}`, b => b.slot,
    (b, column: BirdColumn) => birdCell(b, column, slotClock, showRanchTime));
  const birdsPager = usePagination(birdsTable.rows, 20, `birds|${id}|${birdsTable.sort?.column}|${birdsTable.sort?.direction}`);
  const spritesPager = usePagination(r.sprites ?? [], 20, `sprites|${id}`);

  const showSection = (key: Exclude<NormalSectionFilter, 'all'>) =>
    normalFilter === 'all' || normalFilter === key;

  return (
    <div className="mac-stage-scroll">
      {/* 农场 2.0 / 牧场 2.0 切换栏 */}
      <div className="mac-subbar" style={{ marginBottom: 10 }}>
        <SegmentedControl
          ariaLabel="2.0系统域切换"
          value={domain}
          onChange={setDomain}
          options={[
            { value: 'NC', label: '农场 2.0', icon: <IconSprout size={14} /> },
            { value: 'MC', label: '牧场 2.0', icon: <IconPaw size={14} /> },
          ]}
        />
        <div className="mac-subbar-group">
          {notice && <span className="mac-pill">{notice}</span>}
          <button
            type="button"
            className="mac-btn mac-btn--sm"
            disabled={busy}
            onClick={act('刷新数据', domain === 'NC' ? 'farm' : 'ranch')}
          >
            <IconRefresh size={12} />
            <span>{busy ? '同步中…' : '刷新数据'}</span>
          </button>
        </div>
      </div>

      {domain === 'NC' ? (
        <>
          {status.workDomains?.farm.reason && (
            <div className="mac-notice" role="status">
              {status.workDomains.farm.reason}，农场已暂停。刷新数据或出售农场库存后继续。
            </div>
          )}
          {/* 农场 2.0 概览指标带 */}
          <div className="mac-metric-ribbon" aria-label="农场 2.0 状态概览">
            <div className="mac-metric-cell">
              <span className="mac-metric-label">许愿树 / 加工坊</span>
              <span className="mac-metric-value">
                Lv.{f.wish?.level ?? 0} · {f.work?.locked ? '加工坊未解锁' : `坊 Lv.${f.work?.level ?? 0}`}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">蜂巢 / 蜂蜜</span>
              <span className="mac-metric-value mac-metric-value--orange" title={`Lv.${f.hive?.level ?? 0} · 蜂蜜 ${formatExactNumber(f.hive?.honey)}`}>
                Lv.{f.hive?.level ?? 0} · {formatCnNumber(f.hive?.honey)}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">订单 / 小摊</span>
              <span className="mac-metric-value">
                {f.orders?.length ?? 0} 单 · 摊 Lv.{f.xiaotan?.level ?? 0}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">精华 / 珍珠</span>
              <span className="mac-metric-value mac-metric-value--accent" title={`精华 ${formatExactNumber(f.essence?.num)} · 珍珠 ${formatExactNumber(f.fish?.pearl)}`}>
                {formatCnNumber(f.essence?.num)} · 珠 {formatCnNumber(f.fish?.pearl)}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">魔法池 / 通天塔</span>
              <span className="mac-metric-value">
                Lv.{f.magicPool?.altarLevel ?? 0} · {f.magicPool?.towerLayer ?? 0}/{f.magicPool?.maxTowerLayer ?? 0}层
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">深海探险</span>
              <span className="mac-metric-value mac-metric-value--green">
                Lv.{f.deepSea?.level ?? 0} · 油 {f.deepSea?.oil ?? 0}
              </span>
            </div>
          </div>

          {/* 农场 2.0 子页切换 + 右上角小齿轮配置 */}
          <div className="mac-subbar">
            <SegmentedControl
              ariaLabel="农场 2.0 子页面"
              value={farmPage}
              onChange={setFarmPage}
              options={[
                { value: 'Normal', label: '常规' },
                { value: 'MagicPool', label: '魔法池', badge: f.magicPool?.lands?.length || undefined },
                { value: 'Mine', label: '矿山' },
                { value: 'Family', label: '家族' },
              ]}
            />
            <div className="mac-subbar-group">
              <GearConfigButton title="配置当前标签页策略" onClick={openFarmTabConfig} />
            </div>
          </div>

          {farmPage === 'Normal' && (
            <div style={{ display: 'flex', flexDirection: 'column', gap: 14 }}>
              {/* 常规聚合子筛选（蜂巢 / 订单 / 精华 / 小摊 / 鱼塘 / 深海探险全部汇聚于此） */}
              <div className="mac-subbar">
                <SegmentedControl
                  ariaLabel="常规模块筛选"
                  value={normalFilter}
                  onChange={setNormalFilter}
                  options={[
                    { value: 'all', label: '全部模块' },
                    { value: 'hive', label: '蜂巢', badge: f.hive?.bees?.length || undefined },
                    { value: 'order', label: '订单', badge: f.orders?.length || undefined },
                    { value: 'fuse', label: '精华', badge: essenceCount || undefined },
                    { value: 'xiaotan', label: '小摊', badge: f.xiaotan?.shelves?.length || undefined },
                    { value: 'fish', label: '鱼塘', badge: f.fish?.list?.length || undefined },
                    { value: 'deepsea', label: '深海探险', badge: f.deepSea?.submarines?.length || undefined },
                  ]}
                />
                <div className="mac-subbar-group">
                  <span className="mac-pill" title={`许愿树成长 ${formatExactNumber(f.wish?.grow)}`}>
                    许愿树成长 {formatCnNumber(f.wish?.grow)} · 幸运星 {formatCnNumber(f.wish?.costStar)}
                  </span>
                  {!f.work?.locked && <span className="mac-pill">
                    加工坊配方 {f.work?.recipeCount ?? 0} · 冷却剂 {f.work?.cdTool ?? 0} · 剩余加工次数 {f.work?.remainingTimes ?? '—'}
                  </span>}
                </div>
              </div>

              {/* 1. 蜂巢 */}
              {showSection('hive') && (
                <section className="mac-settings-group">
                  <div className="mac-subbar" style={{ marginBottom: 6 }}>
                    <div style={{ display: 'flex', alignItems: 'center', gap: 8, flexWrap: 'wrap' }}>
                      <strong style={{ fontSize: 13.5, color: 'var(--text-primary)' }}>蜂巢</strong>
                      <span className="mac-pill">Lv.{f.hive?.level ?? 0}</span>
                      <span className="mac-pill" title={formatExactNumber(f.hive?.honey)}>蜂蜜 {formatCnNumber(f.hive?.honey)}</span>
                      <span className="mac-pill" title={formatExactNumber(f.hive?.fwj)}>蜂王浆 {formatCnNumber(f.hive?.fwj)}</span>
                      <span className="mac-pill">花粉 免费 {f.hive?.freeCD ?? 0} · 付费 {f.hive?.payCD ?? 0}</span>
                      <span className="mac-pill">{f.hive?.status || '正常'}</span>
                      {f.hive?.feedPaused && <span className="mac-pill mac-pill--resting">加速已暂停</span>}
                    </div>
                    <GearConfigButton title="配置蜂巢策略" onClick={() => openNormalConfig('Hive')} size={13} />
                  </div>
                  <div className="mac-table-wrap">
                    <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                      <thead>
                        <tr>
                          <th style={{ width: '24%' }}>蜂箱编号</th>
                          <th style={{ width: '38%' }}>蜜蜂等级</th>
                          <th style={{ width: '38%' }}>进化进度</th>
                        </tr>
                      </thead>
                      <tbody>
                        {hivePager.pageItems.map((b) => (
                          <tr key={b.id}>
                            <td className="mono">#{b.id} 号蜂箱</td>
                            <td className="tabular">Lv.{b.lv}</td>
                            <td>{b.lv === 10 ? `${b.evolution ?? 0}/10` : b.lv === 25 ? `${b.evolution ?? 0}/15` : '—'}</td>
                          </tr>
                        ))}
                        {!(f.hive?.bees?.length) && (
                          <tr>
                            <td colSpan={3} className="mac-empty-cell">
                              <EmptyState icon={<IconSparkles size={18} />} title="暂无蜂箱数据" desc="点击「刷新数据」同步蜂巢与蜜蜂等级。" />
                            </td>
                          </tr>
                        )}
                      </tbody>
                    </table>
                  </div>
                  {(f.hive?.bees?.length ?? 0) > 20 && <TablePager pagination={hivePager} />}
                </section>
              )}

              {/* 2. 运输机订单 */}
              {showSection('order') && (
                <section className="mac-settings-group">
                  <div className="mac-subbar" style={{ marginBottom: 6 }}>
                    <div style={{ display: 'flex', alignItems: 'center', gap: 8, flexWrap: 'wrap' }}>
                      <strong style={{ fontSize: 13.5, color: 'var(--text-primary)' }}>运输机订单</strong>
                      <span className="mac-pill">共 {f.orders?.length ?? 0} 条</span>
                      {f.transportCards && <span className="mac-pill">免费刷新卡 {f.transportCards.free} · 付费刷新卡 {f.transportCards.paid}</span>}
                    </div>
                    <GearConfigButton title="配置运输机订单策略" onClick={() => openNormalConfig('Order')} size={13} />
                  </div>
                  <div className="mac-table-wrap">
                    <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                      <thead>
                        <tr>
                          <th style={{ width: '8%' }}>序号</th>
                          <th style={{ width: '10%' }}>等级</th>
                          <th style={{ width: '36%' }}>所需货物</th>
                          <th style={{ width: '22%' }}>订单奖励</th>
                          <th style={{ width: '14%' }}>状态</th>
                          <th style={{ width: '10%', textAlign: 'right' }}>操作</th>
                        </tr>
                      </thead>
                      <tbody>
                        {ordersPager.pageItems.map((o) => {
                          const now = Math.floor(slotClock / 1000);
                          const { readyAt, refreshAt } = o;
                          const deadline = readyAt === undefined || refreshAt === undefined ? undefined : Math.max(readyAt, refreshAt);
                          const selected = { targetId: o.idx, menu: 'OrderMenu', expectedOrder: o.signature };
                          const unavailable = busy || !status.loggedIn;
                          const items = [
                            { label: '提交订单', disabled: unavailable || readyAt === undefined || now <= readyAt || o.goodsReady !== true,
                              onClick: act('提交订单', 'farm', selected) },
                            { label: '刷新订单', disabled: unavailable || deadline === undefined || now < deadline, onClick: act('刷新订单', 'farm', selected) },
                            { label: '使用刷新卡', disabled: unavailable || deadline === undefined || now >= deadline || !f.transportCards
                                || f.transportCards.free + f.transportCards.paid === 0, onClick: act('使用刷新卡', 'farm', selected) },
                          ];
                          return (
                            <tr key={o.idx} onContextMenu={(e) => openCtx(e, items)}>
                              <td className="mono">{o.idx}</td>
                              <td className="tabular">Lv.{o.level}</td>
                              <td style={{ fontWeight: 500, overflow: 'hidden', textOverflow: 'ellipsis' }}>{o.needs}</td>
                              <td>{o.reward}</td>
                              <td><span className="mac-pill mac-pill--working">{readyAt === undefined ? o.status : now <= readyAt ? '冷却中'
                                : o.goodsReady === true ? '可提交' : o.goodsReady === false ? '货物不足' : '库存待确认'}</span></td>
                              <td style={{ textAlign: 'right' }}>
                                <button
                                  type="button"
                                  className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                                  aria-label="订单操作菜单"
                                  onClick={(e) => openCtx(e, items)}
                                >
                                  <IconMore size={14} />
                                </button>
                              </td>
                            </tr>
                          );
                        })}
                        {!(f.orders?.length) && (
                          <tr>
                            <td colSpan={6} className="mac-empty-cell">
                              <EmptyState icon={<IconSprout size={18} />} title="暂无运输机订单数据" desc="点击「刷新数据」同步订单列表，右键单行可提交/刷新/使用刷新卡。" />
                            </td>
                          </tr>
                        )}
                      </tbody>
                    </table>
                  </div>
                  {(f.orders?.length ?? 0) > 20 && <TablePager pagination={ordersPager} />}
                </section>
              )}

              {/* 3. 种子精华 */}
              {showSection('fuse') && (
                <section className="mac-settings-group">
                  <div className="mac-subbar" style={{ marginBottom: 6 }}>
                    <div style={{ display: 'flex', alignItems: 'center', gap: 8, flexWrap: 'wrap' }}>
                      <strong style={{ fontSize: 13.5, color: 'var(--text-primary)' }}>种子精华</strong>
                      <span className="mac-pill" title={formatExactNumber(f.essence?.num)}>存量 {formatCnNumber(f.essence?.num)}</span>
                      <span className="mac-pill">提取槽 {f.essence?.boxes?.length ?? 0}</span>
                      <span className="mac-pill">合成列表 {f.essence?.compose?.length ?? 0} 种</span>
                      {f.essence?.couponBalance !== undefined && <span className="mac-pill">点券 {f.wallet?.couponExact ? BigInt(f.wallet.couponExact).toLocaleString('zh-CN') : formatCnNumber(f.essence.couponBalance)}</span>}
                    </div>
                    <div className="mac-subbar-group">
                      <button
                        type="button"
                        className="mac-btn mac-btn--sm"
                        disabled={busy || !canRefreshEssence}
                        onClick={refreshEssenceList}
                      >
                        <IconRefresh size={12} />
                        <span>刷新合成列表</span>
                      </button>
                      <GearConfigButton title="配置种子精华策略" onClick={() => openNormalConfig('SeedFuse')} size={13} />
                    </div>
                  </div>
                  <div className="mac-table-wrap">
                    <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                      <thead>
                        <tr>
                          <th style={{ width: '16%' }}>提取槽 / 编号</th>
                          <th style={{ width: '28%' }}>种子名称</th>
                          <th style={{ width: '30%' }}>状态 / 所需精华</th>
                          <th style={{ width: '14%' }}>图鉴</th>
                          <th style={{ width: '12%', textAlign: 'right' }}>操作</th>
                        </tr>
                      </thead>
                      <tbody>
                        {essencePager.pageItems.map((entry) => {
                          if (entry.kind === 'box') {
                            const b = entry.box;
                            return (
                              <tr key={`box-${entry.index}-${b.box}`}>
                                <td className="mono">槽位 #{entry.index + 1}</td>
                                <td style={{ fontWeight: 500 }}>{b.name}</td>
                                <td>{b.readyAt !== undefined && b.readyAt === slotClock ? '剩 0 秒' : formatResearchCountdown(b.readyAt, slotClock, b.state)}</td>
                                <td>—</td>
                                <td />
                              </tr>
                            );
                          }
                          const c = entry.compose;
                          const items = [
                            {
                              label: '合成', disabled: busy || c.unknownCrop === true || (f.essence?.num ?? 0) < c.price,
                              onClick: act('合成', 'farm', { targetId: c.cid, expectedPrice: c.price, menu: 'FuseMenu' }),
                            },
                            { label: '刷新合成列表', disabled: busy || !canRefreshEssence, onClick: refreshEssenceList },
                          ];
                          return (
                            <tr key={`comp-${entry.index}-${c.cid}`} onContextMenu={(e) => openCtx(e, items)}>
                              <td className="mono">合成 #{entry.index + 1}</td>
                              <td style={{ fontWeight: 500 }}>{c.name}</td>
                              <td className="tabular">需精华 {c.price}</td>
                              <td>{c.bookLabel ?? '—'}</td>
                              <td style={{ textAlign: 'right' }}>
                                <button
                                  type="button"
                                  className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                                  aria-label="精华合成操作菜单"
                                  onClick={(e) => openCtx(e, items)}
                                >
                                  <IconMore size={14} />
                                </button>
                              </td>
                            </tr>
                          );
                        })}
                        {essenceCount === 0 && (
                          <tr>
                            <td colSpan={5} className="mac-empty-cell">
                              <EmptyState icon={<IconSparkles size={18} />} title="暂无种子精华提取或合成项" desc="点击「刷新数据」同步精华提取槽与合成列表。" />
                            </td>
                          </tr>
                        )}
                      </tbody>
                    </table>
                  </div>
                  {essenceCount > 20 && <TablePager pagination={essencePager} />}
                </section>
              )}

              {/* 4. 路边小摊 */}
              {showSection('xiaotan') && (
                <section className="mac-settings-group">
                  <div className="mac-subbar" style={{ marginBottom: 6 }}>
                    <div style={{ display: 'flex', alignItems: 'center', gap: 8, flexWrap: 'wrap' }}>
                      <strong style={{ fontSize: 13.5, color: 'var(--text-primary)' }}>路边小摊</strong>
                      <span className="mac-pill">Lv.{f.xiaotan?.level ?? 0}</span>
                      {f.xiaotan?.exp != null && <span className="mac-pill">经验 {f.xiaotan.exp}{f.xiaotan.expTarget != null ? ` / ${f.xiaotan.expTarget}` : ''}</span>}
                      <span className="mac-pill">老伯 / 小妞 Lv.{f.xiaotan?.npcLevel ?? 0}</span>
                      <span className="mac-pill">货架 {f.xiaotan?.shelves?.length ?? 0} 格</span>
                    </div>
                    <GearConfigButton title="配置路边小摊策略" onClick={() => openNormalConfig('XiaoTan')} size={13} />
                  </div>
                  <div className="mac-table-wrap">
                    <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                      <thead>
                        <tr>
                          <th style={{ width: '12%' }}>货架</th>
                          <th style={{ width: '32%' }}>商品</th>
                          <th style={{ width: '14%' }}>数量</th>
                          <th style={{ width: '16%' }}>价格</th>
                          <th style={{ width: '16%' }}>状态</th>
                          <th style={{ width: '10%', textAlign: 'right' }}>操作</th>
                        </tr>
                      </thead>
                      <tbody>
                        {shelvesPager.pageItems.map((s) => {
                          const canAdvertise = !stallAdRunning && (s.adReadyAt === undefined || stallNow > s.adReadyAt);
                          const target = { targetId: s.idx, itemId: s.itemId, menu: 'XTMenu' };
                          const items = s.status === '在售' ? [
                            ...(canAdvertise ? [{ label: '打广告', onClick: act('打广告', 'farm', target) }] : []),
                            { label: '下架', onClick: act('下架', 'farm', target) },
                          ] : [];
                          return (
                            <tr key={s.idx} onContextMenu={items.length ? (e) => openCtx(e, items) : undefined}>
                              <td className="mono">#{s.idx}{s.level != null && <div>Lv.{s.level}</div>}{Boolean(s.quality) && <div>已升品质</div>}</td>
                              <td style={{ fontWeight: 500 }}>{s.name}</td>
                              <td className="tabular">{s.num}</td>
                              <td className="tabular">{s.price}</td>
                              <td>
                                {s.status}
                                {s.showReadyAt != null && s.showReadyAt > stallNow && <div>冷却 {formatRipeIn(s.showReadyAt - stallNow)}</div>}
                                {s.status === '在售' && s.adUntil != null && s.adUntil >= stallNow && <div>{s.adUntil === stallNow ? '广告生效中' : `广告 ${formatRipeIn(s.adUntil - stallNow)}`}</div>}
                                {s.status === '在售' && (s.adUntil ?? 0) < stallNow && s.adReadyAt != null && s.adReadyAt > stallNow && <div>广告冷却 {formatRipeIn(s.adReadyAt - stallNow)}</div>}
                              </td>
                              <td style={{ textAlign: 'right' }}>
                                <button
                                  type="button"
                                  className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                                  aria-label="小摊操作菜单"
                                  disabled={items.length === 0}
                                  onClick={(e) => openCtx(e, items)}
                                >
                                  <IconMore size={14} />
                                </button>
                              </td>
                            </tr>
                          );
                        })}
                        {!(f.xiaotan?.shelves?.length) && (
                          <tr>
                            <td colSpan={6} className="mac-empty-cell">
                              <EmptyState icon={<IconSprout size={18} />} title="当前货架空闲" desc="小摊上架商品后将在此实时显示，支持右键打广告与下架。" />
                            </td>
                          </tr>
                        )}
                      </tbody>
                    </table>
                  </div>
                  {(f.xiaotan?.shelves?.length ?? 0) > 20 && <TablePager pagination={shelvesPager} />}
                </section>
              )}

              {/* 5. 鱼塘 */}
              {showSection('fish') && (
                <section className="mac-settings-group">
                  <div className="mac-subbar" style={{ marginBottom: 6 }}>
                    <div style={{ display: 'flex', alignItems: 'center', gap: 8, flexWrap: 'wrap' }}>
                      <strong style={{ fontSize: 13.5, color: 'var(--text-primary)' }}>鱼塘</strong>
                      <span className="mac-pill" title={formatExactNumber(f.fish?.pearl)}>珍珠 {formatCnNumber(f.fish?.pearl)}</span>
                      <span className="mac-pill">珍珠蚌 Lv.{f.fish?.musselLevel ?? 0}</span>
                      <span className="mac-pill">鱼苗 {f.fish?.list?.length ?? 0}</span>
                      <span className="mac-pill">{f.fish?.musselState || '正常'}</span>
                    </div>
                    <div className="mac-subbar-group">
                      {(f.fish?.opened === false || f.fish?.registered === false) && (
                        <button type="button" className="mac-btn mac-btn--sm" disabled={busy} onClick={act('开启鱼塘', 'farm')}>
                          开启鱼塘
                        </button>
                      )}
                      <GearConfigButton title="配置鱼塘策略" onClick={() => openNormalConfig('FishTab')} size={13} />
                    </div>
                  </div>
                  <div className="mac-table-wrap">
                    <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                      <thead>
                        <tr>
                          <th style={{ width: '12%' }}>槽位</th>
                          <th style={{ width: '30%' }}>鱼苗名称</th>
                          <th style={{ width: '24%' }}>成长阶段</th>
                          <th style={{ width: '24%' }}>成熟计时</th>
                          <th style={{ width: '10%', textAlign: 'right' }}>操作</th>
                        </tr>
                      </thead>
                      <tbody>
                        {fishPager.pageItems.map((fi) => {
                          const fishCtx = fi.fid > 0 ? [
                            { label: '捞取', onClick: act('捞取', 'farm', { targetId: fi.slot - 1, expectedFid: fi.fid, menu: 'FishMenu' }) },
                          ] : [];
                          return (
                            <tr key={fi.slot} onContextMenu={fishCtx.length ? (e) => openCtx(e, fishCtx) : undefined}>
                              <td className="mono">{fi.slot}</td>
                              <td style={{ fontWeight: 500 }}>{fi.name}</td>
                              <td>{fi.stage}</td>
                              <td className="tabular">{formatRipeIn(fi.ripeIn)}</td>
                              <td style={{ textAlign: 'right' }}>
                                {fishCtx.length > 0 && <button
                                  type="button"
                                  className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                                  aria-label="鱼塘操作菜单"
                                  disabled={busy}
                                  onClick={(e) => openCtx(e, fishCtx)}
                                >
                                  <IconMore size={14} />
                                </button>}
                              </td>
                            </tr>
                          );
                        })}
                        {!(f.fish?.list?.length) && (
                          <tr>
                            <td colSpan={5} className="mac-empty-cell">
                              <EmptyState
                                icon={<IconFish size={18} />}
                                title="等待鱼塘数据…"
                                desc="点击右上角「刷新数据」同步鱼苗培育与珍珠蚌状态。"
                              />
                            </td>
                          </tr>
                        )}
                      </tbody>
                    </table>
                  </div>
                  {(f.fish?.list?.length ?? 0) > 20 && <TablePager pagination={fishPager} />}
                </section>
              )}

              {/* 6. 深海探险 */}
              {showSection('deepsea') && (
                <section className="mac-settings-group">
                  <div className="mac-subbar" style={{ marginBottom: 6 }}>
                    <div style={{ display: 'flex', alignItems: 'center', gap: 8, flexWrap: 'wrap' }}>
                      <strong style={{ fontSize: 13.5, color: 'var(--text-primary)' }}>深海探险</strong>
                      <span className="mac-pill">Lv.{f.deepSea?.level ?? 0}</span>
                      {f.deepSea?.exp !== undefined && f.deepSea.expTarget !== undefined && (
                        <span className="mac-pill" title={`${formatExactNumber(f.deepSea.exp)} / ${formatExactNumber(f.deepSea.expTarget)}`}>
                          经验 {formatCnNumber(f.deepSea.exp)} / {formatCnNumber(f.deepSea.expTarget)}
                        </span>
                      )}
                      <span className="mac-pill" title={formatExactNumber(f.deepSea?.coin)}>深海金币 {formatCnNumber(f.deepSea?.coin)}</span>
                      <span className="mac-pill">燃油 {f.deepSea?.oil ?? 0}</span>
                      {f.deepSea?.unlockArea !== undefined && <span className="mac-pill">解锁海域 {f.deepSea.unlockArea > 1 ? `1~${f.deepSea.unlockArea}` : '1'}</span>}
                      <span className="mac-pill">
                        潜艇 {f.deepSea?.submarines?.length ?? 0} 艘 · 订单 {f.deepSea?.orders?.length ?? 0} 单
                      </span>
                    </div>
                    <div style={{ display: 'flex', alignItems: 'center', gap: 8, flexShrink: 0 }}>
                      <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" aria-pressed={showDeepSeaTime}
                        onClick={() => setShowDeepSeaTime((value) => !value)}>显示预计时间</button>
                      <GearConfigButton title="配置深海探险策略" onClick={() => openNormalConfig('DeepSea')} size={13} />
                    </div>
                  </div>
                  <div className="mac-table-wrap">
                    <table aria-label="深海潜艇列表" className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                      <thead>
                        <tr>
                          <DesktopSortHeader column="number" label="潜艇编号" width="15%" sort={subsTable.sort} onSort={subsTable.toggle} />
                          <DesktopSortHeader column="level" label="等级" width="10%" sort={subsTable.sort} onSort={subsTable.toggle} />
                          <DesktopSortHeader column="depth" label="最大下潜深度" width="19%" sort={subsTable.sort} onSort={subsTable.toggle} />
                          <DesktopSortHeader column="status" label="状态" width="34%" sort={subsTable.sort} onSort={subsTable.toggle} />
                          <DesktopSortHeader column="time" label={showDeepSeaTime ? '预计时间' : '倒计时'} width="22%"
                            sort={subsTable.sort} onSort={subsTable.toggle} />
                        </tr>
                      </thead>
                      <tbody>
                        {subsPager.pageItems.map((sb) => {
                          const attributes = [
                            ['坚固', sb.durability], ['武装', sb.armament], ['闪避', sb.evasion], ['幸运', sb.luck],
                          ].flatMap(([label, amount]) => amount === undefined ? [] : [`${label} ${amount}`]);
                          const bonus = sb.explorationBonus ?? 0;
                          const expired = sb.status === '探险中' ? '可返航' : sb.status === '待结算' ? '可收获' : '—';
                          return (
                            <tr key={sb.index}>
                              <td className="mono">#{sb.index} 号潜艇{sb.slot !== undefined && sb.slot !== sb.index && <div className="muted">艇位 {sb.slot}</div>}</td>
                              <td className="tabular">Lv.{sb.level}</td>
                              <td className="tabular" title={`有效深度 ${sb.high + bonus} 米`}>{sb.high}{bonus > 0 ? ` + ${bonus}` : ''} 米</td>
                              <td>
                                <div>{sb.status}{sb.area !== undefined && sb.area > 0 && sb.status !== '待命' ? ` · 海域 ${sb.area}` : ''}</div>
                                {attributes.length > 0 && <div className="muted">{attributes.join(' · ')}</div>}
                              </td>
                              <td className="tabular">{formatDeepSeaTime(sb.readyAt, slotClock, showDeepSeaTime, '—', expired)}</td>
                            </tr>
                          );
                        })}
                        {!(f.deepSea?.submarines?.length) && (
                          <tr>
                            <td colSpan={5} className="mac-empty-cell">
                              <EmptyState icon={<IconSparkles size={18} />} title="暂无深海潜艇数据" desc="点击「刷新数据」同步深海探险潜艇状态。" />
                            </td>
                          </tr>
                        )}
                      </tbody>
                    </table>
                  </div>
                  {(f.deepSea?.submarines?.length ?? 0) > 20 && <TablePager pagination={subsPager} />}

                  {(f.deepSea?.orders?.length ?? 0) > 0 && (
                    <>
                      <div className="mac-table-wrap" style={{ marginTop: 10 }}>
                        <table aria-label="深海订单列表" className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                          <thead>
                            <tr>
                              <DesktopSortHeader column="number" label="编号" width="12%" sort={deepSeaOrderTable.sort} onSort={deepSeaOrderTable.toggle} />
                              <DesktopSortHeader column="details" label="订单详情" width="50%" sort={deepSeaOrderTable.sort} onSort={deepSeaOrderTable.toggle} />
                              <DesktopSortHeader column="time" label={showDeepSeaTime ? '预计刷新时间' : '冷却计时'} width="24%"
                                sort={deepSeaOrderTable.sort} onSort={deepSeaOrderTable.toggle} />
                              <th style={{ width: '14%', textAlign: 'right' }}>操作</th>
                            </tr>
                          </thead>
                          <tbody>
                            {dsOrdersPager.pageItems.map((od) => {
                              const items = [
                                { label: '刷新订单', onClick: act('刷新订单', 'farm', { targetId: od.idx, menu: 'QTOrderMenu' }) },
                              ];
                              return (
                                <tr key={od.idx} onContextMenu={(e) => openCtx(e, items)}>
                                  <td className="mono">#{od.idx}</td>
                                  <td>
                                    {od.needs && <div>{od.needs}</div>}
                                    <div title={`深海金币 +${formatExactNumber(od.coin)} · 经验 +${formatExactNumber(od.exp)}`}>
                                      深海金币 +{formatCnNumber(od.coin)} · 经验 +{formatCnNumber(od.exp)}
                                    </div>
                                  </td>
                                  <td className="tabular">{formatDeepSeaTime(od.readyAt, slotClock, showDeepSeaTime,
                                    od.affordable === undefined ? od.status : od.affordable ? '可提交' : '材料不足', '冷却结束')}</td>
                                  <td style={{ textAlign: 'right' }}>
                                    <button
                                      type="button"
                                      className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                                      aria-label="深海订单操作菜单"
                                      onClick={(e) => openCtx(e, items)}
                                    >
                                      <IconMore size={14} />
                                    </button>
                                  </td>
                                </tr>
                              );
                            })}
                          </tbody>
                        </table>
                      </div>
                      {(f.deepSea?.orders?.length ?? 0) > 20 && <TablePager pagination={dsOrdersPager} />}
                    </>
                  )}
                  <NativeModulePanel
                    id={id}
                    key={id}
                    module="deepsea"
                    title="潜艇自动化扩展 · 五油桶/订单/海域派遣/技能合升/商店"
                    subtitle="原生潜艇扩展策略（五油桶智能、三类海域策略、零件升艇与空单重查）"
                    compactHeader
                    autoToggle={{
                      enabled: Boolean(options.farm.qtExtensionAuto),
                      label: '自动运行潜艇扩展',
                      onToggle: (next) => toggleFarmOpt({ qtExtensionAuto: next }),
                    }}
                    quickActions={[
                      { label: '立即巡检潜艇', actionId: 'run', primary: true },
                    ]}
                    onStatusUpdate={onStatusUpdate}
                  />
                </section>
              )}
            </div>
          )}

          {farmPage === 'MagicPool' && (
            <>
              <div className="mac-metric-ribbon">
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">魔法祭坛等级</span>
                  <span className="mac-metric-value">Lv.{f.magicPool?.altarLevel ?? 0}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">通天塔当前层</span>
                  <span className="mac-metric-value mac-metric-value--accent">第 {f.magicPool?.towerLayer ?? 0} 层</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">通天塔最高层</span>
                  <span className="mac-metric-value mac-metric-value--green">第 {f.magicPool?.maxTowerLayer ?? 0} 层</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">魔法土地 / 守卫</span>
                  <span className="mac-metric-value">{f.magicPool?.lands?.length ?? 0} 块 · {f.magicPool?.heroes?.length ?? 0} 名</span>
                </div>
                {f.magicPool?.arena?.crystals !== undefined && (
                  <div className="mac-metric-cell">
                    <span className="mac-metric-label">晶石</span>
                    <span className="mac-metric-value">{f.magicPool.arena.crystals}</span>
                  </div>
                )}
                {f.magicPool?.arena?.challenges !== undefined && (
                  <div className="mac-metric-cell">
                    <span className="mac-metric-label">剩余挑战次数</span>
                    <span className="mac-metric-value">{f.magicPool.arena.challenges}</span>
                  </div>
                )}
              </div>
              <div className="mac-subbar" style={{ marginBottom: 8, flexWrap: 'wrap', gap: 6 }}>
                <SegmentedControl
                  ariaLabel="魔法池子页面"
                  value={mpSubTab}
                  onChange={setMpSubTab}
                  options={[
                    { value: 'land', label: '土地与种植', badge: f.magicPool?.lands?.length || undefined },
                    { value: 'hero', label: '守卫', badge: f.magicPool?.heroes?.length || undefined },
                    { value: 'equip', label: '装备' },
                    { value: 'gem_yanling', label: '宝石与言灵' },
                    { value: 'lingbao', label: '灵宝' },
                    { value: 'arena', label: '梦幻竞技场' },
                    { value: 'pasture', label: '牧野争霸' },
                    { value: 'battles', label: '塔/战事/秘境' },
                  ]}
                />
              </div>

              {mpSubTab === 'land' && (
                <>
                  <div className="mac-table-wrap">
                    <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                      <thead>
                        <tr>
                          <th style={{ width: '12%' }}>编号</th>
                          <th style={{ width: '18%' }}>土地等级</th>
                          <th style={{ width: '36%' }}>作物名称</th>
                          <th style={{ width: '34%' }}>成熟计时</th>
                        </tr>
                      </thead>
                      <tbody>
                        {magicLandsPager.pageItems.map((ml) => {
                          const color = magicLandColorByLevel(ml.level);
                          const ls = getLandStyle(color);
                          return (
                            <tr key={ml.landId}>
                              <td className="mono" style={{ boxShadow: `inset 4px 0 0 ${ls.rowStripe}` }}>#{ml.landId}</td>
                              <td><LandBadge color={color} label={`Lv.${ml.level} 魔法地`} /></td>
                              <td style={{ fontWeight: 500 }}>{ml.cropName}</td>
                              <td>{ml.state}</td>
                            </tr>
                          );
                        })}
                        {!(f.magicPool?.lands?.length) && (
                          <tr>
                            <td colSpan={4} className="mac-empty-cell">
                              <EmptyState icon={<IconSparkles size={18} />} title="暂无魔法池土地数据" desc="点击「刷新数据」同步魔法祭坛、通天塔与魔法土地状态。" />
                            </td>
                          </tr>
                        )}
                      </tbody>
                    </table>
                  </div>
                  <TablePager pagination={magicLandsPager} />
                  <NativeModulePanel
                    id={id}
                    module="mp_plant"
                    title="魔法池玄元与优先级种植引擎"
                    subtitle="支持自动核算玄元周积分排期、4周手动排期、绿液秒熟、优先级播种与日常/周积分自动领奖"
                    compactHeader
                    autoToggle={{
                      enabled: Boolean(options.farm.mpPlantEnable || options.farm.mpPlantAutoGetRewards),
                      label: '魔法池种植自动托管',
                      onToggle: (next) => toggleFarmOpt({ mpPlantEnable: next, mpPlantAutoGetRewards: next }),
                    }}
                    quickActions={[
                      { label: '领玄元奖励', actionId: 'xuanyuan_claim' },
                      { label: '立即执行种植', actionId: 'mp_plant', primary: true },
                    ]}
                    onStatusUpdate={onStatusUpdate}
                  />
                </>
              )}

              {mpSubTab === 'hero' && (
                <>
                  <div className="mac-table-wrap">
                    <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                      <thead>
                        <tr>
                          <th style={{ width: '10%' }}>编号</th>
                          <th style={{ width: '24%' }}>守卫名称</th>
                          <th style={{ width: '18%' }}>攻击力(可洗练)</th>
                          <th style={{ width: '18%' }}>防御力(可洗练)</th>
                          <th style={{ width: '20%' }}>体力(可洗练)</th>
                          <th style={{ width: '10%', textAlign: 'right' }}>操作</th>
                        </tr>
                      </thead>
                      <tbody>
                        {magicHeroesPager.pageItems.map((h, row) => {
                          const items = ['洗练到任意一项为0', '把所有项都洗到0'].map((label) => ({
                            label,
                            onClick: () => {
                              if (!busy) void runAction(label, 'farm', {
                                targetId: h.index, heroId: h.heroId,
                                heroRow: magicHeroesPager.startIndex - 1 + row, menu: 'MagicPoolMenu',
                              });
                            },
                          }));
                          return (
                            <tr key={`${h.index}-${h.heroId}-${row}`} onContextMenu={(e) => busy ? e.preventDefault() : openCtx(e, items)}>
                              <td className="mono">#{h.index}</td>
                              <td style={{ fontWeight: 500 }}>{h.name}</td>
                              <td className="tabular" title={formatExactNumber(h.attack)}>{formatCnNumber(h.attack)} ({h.attackCanAdd})</td>
                              <td className="tabular" title={formatExactNumber(h.defend)}>{formatCnNumber(h.defend)} ({h.defendCanAdd})</td>
                              <td className="tabular" title={`${formatExactNumber(h.leftPhysical)}/${formatExactNumber(h.physical)}`}>{formatCnNumber(h.leftPhysical)}/{formatCnNumber(h.physical)} ({h.physicalCanAdd})</td>
                              <td style={{ textAlign: 'right' }}>
                                <button
                                  type="button"
                                  className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                                  aria-label="守卫洗练菜单"
                                  title="每轮使用 50 个洗练果"
                                  disabled={busy}
                                  onClick={(e) => openCtx(e, items)}
                                >
                                  <IconMore size={14} />
                                </button>
                              </td>
                            </tr>
                          );
                        })}
                        {!(f.magicPool?.heroes?.length) && (
                          <tr>
                            <td colSpan={6} className="mac-empty-cell">
                              <EmptyState icon={<IconSparkles size={18} />} title="暂无守卫数据" desc="点击「刷新数据」同步魔法池守卫列表，右键单行可执行洗练操作。" />
                            </td>
                          </tr>
                        )}
                      </tbody>
                    </table>
                  </div>
                  <TablePager pagination={magicHeroesPager} />
                </>
              )}

              {mpSubTab === 'equip' && (
                <GuardEquipPanel key={id} id={id} onStatusUpdate={onStatusUpdate} />
              )}

              {mpSubTab === 'gem_yanling' && (
                <NativeModulePanel
                  id={id}
                  module="mp_gem_yanling"
                  title="宝石合成镶嵌 & 言灵升星培养"
                  subtitle="红玛瑙/绿翡翠/蓝水晶/虎眼石自动合成与逐孔镶嵌卸载 + 言灵星级与资质丹培养"
                  autoToggle={{
                    enabled: Boolean(options.farm.mpAutoGemSynth || options.farm.mpAutoYanling),
                    label: '宝石/言灵自动托管',
                    onToggle: (next) => toggleFarmOpt({ mpAutoGemSynth: next, mpAutoYanling: next }),
                  }}
                  quickActions={[
                    { label: '按配置合成宝石', actionId: 'gem_synth' },
                    { label: '同步宝石背包', actionId: 'gem_sync' },
                    { label: '言灵升星培养', actionId: 'yanling_up', primary: true },
                  ]}
                  onStatusUpdate={onStatusUpdate}
                />
              )}

              {mpSubTab === 'lingbao' && (
                <NativeModulePanel
                  id={id}
                  module="lingbao"
                  title="灵宝系统"
                  subtitle="金/紫/蓝灵宝统计、一键整理、常驻与特选神铸抽奖及守卫灵宝装配"
                  autoToggle={{
                    enabled: Boolean(options.farm.lingbaoAutoEnable),
                    label: '灵宝自动托管',
                    onToggle: (next) => toggleFarmOpt({ lingbaoAutoEnable: next }),
                  }}
                  quickActions={[
                    { label: '一键整理', actionId: 'organize' },
                    { label: '神铸抽奖', actionId: 'lottery' },
                    { label: '守卫装配', actionId: 'equip' },
                    { label: '立即处理', actionId: 'run', primary: true },
                  ]}
                  onStatusUpdate={onStatusUpdate}
                />
              )}

              {mpSubTab === 'arena' && (
                <>
                <React.Suspense fallback={null}><DreamArenaPanel key={id} id={id} /></React.Suspense>
                <NativeModulePanel
                  id={id}
                  module="mp_arena"
                  title="梦幻竞技场"
                  subtitle="实时查看排名、月排名、剩余次数与对手战力榜，支持定点排名/指定QQ狙击 PK 与防守队伍一键上下阵"
                  autoToggle={{
                    enabled: Boolean(options.farm.mpDreamArenaEnable),
                    label: '梦幻竞技场原生托管',
                    onToggle: (next) => toggleFarmOpt({ mpDreamArenaEnable: next }),
                  }}
                  quickActions={[
                    { label: '上阵防守队伍', actionId: 'dream_team_up' },
                    { label: '下阵防守队伍', actionId: 'dream_team_down' },
                    { label: '立即挑战竞技场', actionId: 'dream_pk', primary: true },
                  ]}
                  onStatusUpdate={onStatusUpdate}
                />
                </>
              )}

              {mpSubTab === 'pasture' && (
                <NativeModulePanel
                  id={id}
                  module="mp_pasture"
                  title="牧野争霸（3队×13人）"
                  subtitle="自动按战力或手动编队配言灵、12点自动报名、8点自动领取积分/成就/助威奖励与玉虚宝阁商店兑换"
                  autoToggle={{
                    enabled: Boolean(options.farm.mpPastureBattleEnable),
                    label: '牧野争霸自动托管',
                    onToggle: (next) => toggleFarmOpt({ mpPastureBattleEnable: next }),
                  }}
                  quickActions={[
                    { label: '队伍全下阵', actionId: 'pasture_battle_clear' },
                    { label: '执行牧野争霸', actionId: 'pasture_battle', primary: true },
                  ]}
                  onStatusUpdate={onStatusUpdate}
                />
              )}

              {mpSubTab === 'battles' && (
                <>
                <NativeModulePanel
                  id={id}
                  module="mp_battles"
                  title="通天塔 / 试炼塔 / 远征 / 家族战 / 诛仙阵 / 探索秘境 / 周常"
                  autoToggle={{
                    enabled: Boolean(
                      options.farm.mpAutoTower ||
                        options.farm.mpAutoTrialTower ||
                        options.farm.mpAutoFamilyBattles ||
                        options.farm.mpAutoDailyModules ||
                        options.farm.mpAutoWeekGifts ||
                        options.farm.mpTsmjEnable,
                    ),
                    label: '塔与战事自动托管',
                    onToggle: (next) =>
                      toggleFarmOpt({
                        mpAutoTower: next,
                        mpAutoTrialTower: next,
                        mpAutoFamilyBattles: next,
                        mpAutoDailyModules: next,
                        mpAutoWeekGifts: next,
                      }),
                  }}
                  quickActions={[
                    { label: '通天塔/试炼塔', actionId: 'towers_arena' },
                    { label: '远征/家族战', actionId: 'family_battles' },
                    { label: '诛仙阵巡检', actionId: 'zxz_run' },
                    { label: '记录诛仙阵守卫装备', actionId: 'zxz_record_equipment' },
                    { label: '恢复诛仙阵原装', actionId: 'zxz_restore_equipment' },
                    { label: '探索秘境', actionId: 'tsmj' },
                    { label: '魔法池日常', actionId: 'magic_daily' },
                    { label: '周常福利', actionId: 'week_gifts', primary: true },
                  ]}
                  onStatusUpdate={onStatusUpdate}
                />
                <ZxzPanel key={id} id={id} enabled={Boolean(options.farm.mpZxzEnable)}
                  outfitEnabled={Boolean(options.farm.mpZxzOutfitEnable)} onStatusUpdate={onStatusUpdate} />
                <DragonGateHelpPanel key={`dragon-${id}`} id={id} enabled={Boolean(options.farm.mpDragonEnable)}
                  qqList={String(options.farm.mpDragonQqList ?? '')} />
                </>
              )}
            </>
          )}

          {farmPage === 'Mine' && (
            <>
              <div className="mac-subbar" style={{ marginBottom: 8, flexWrap: 'wrap', gap: 6 }}>
                <SegmentedControl
                  ariaLabel="矿山子页面"
                  value={mineSubTab}
                  onChange={setMineSubTab}
                  options={[
                    { value: 'mine', label: '矿工与派遣' },
                    { value: 'mine_dream', label: '梦幻矿山与赤晶' },
                    { value: 'mine_furnace', label: '装备与熔炉' },
                    { value: 'mine_coop_shop', label: '合作社/商店/竞技场' },
                  ]}
                />
              </div>

              {mineSubTab === 'mine' && (
                <NativeModulePanel
                  id={id}
                  module="mine"
                  title="经典矿山 / 矿工列表 & 装备组套"
                  subtitle="经典矿山收获与派遣、外矿探索、矿工技能与矿工装备最优组套"
                  autoToggle={{
                    enabled: Boolean(options.farm.mineAutoEnable),
                    label: '矿山自动托管',
                    onToggle: (next) => toggleFarmOpt({ mineAutoEnable: next }),
                  }}
                  quickActions={[
                    { label: '经典/梦幻派遣', actionId: 'dispatch' },
                    { label: '装备组套', actionId: 'equip_suit' },
                    { label: '全套巡检', actionId: 'run', primary: true },
                  ]}
                  onStatusUpdate={onStatusUpdate}
                />
              )}

              {mineSubTab === 'mine_dream' && (
                <NativeModulePanel
                  id={id}
                  module="mine_dream"
                  title="梦幻矿山 / 补血 / 赤晶 / 支援位技能"
                  subtitle="梦幻矿洞收矿、常驻矿升级、免费搜索、矿工低血补血、赤晶 6 档及榜奖、支援位升级"
                  autoToggle={{
                    enabled: Boolean(options.farm.mineMenghuanEnable),
                    label: '梦幻矿山自动托管',
                    onToggle: (next) => toggleFarmOpt({ mineMenghuanEnable: next }),
                  }}
                  quickActions={[
                    { label: '升级支援位', actionId: 'shop_arena' },
                    { label: '收矿/补血/赤晶', actionId: 'dispatch', primary: true },
                  ]}
                  onStatusUpdate={onStatusUpdate}
                />
              )}

              {mineSubTab === 'mine_furnace' && (
                <NativeModulePanel
                  id={id}
                  module="mine_furnace"
                  title="矿工装备明细 / 青铜·秘银·金鼎熔炉 / 矿山任务"
                  subtitle="实时查看矿工装备品质星级、自动开启熔炉、领取矿山月卡/每日任务/勤劳矿工与免费矿工"
                  autoToggle={{
                    enabled: Boolean(options.farm.mineAutoFurnace || options.farm.mineAutoTasks),
                    label: '熔炉与任务自动托管',
                    onToggle: (next) => toggleFarmOpt({ mineAutoFurnace: next, mineAutoTasks: next }),
                  }}
                  quickActions={[
                    { label: '装备组套', actionId: 'equip_suit' },
                    { label: '开熔炉/领任务', actionId: 'furnace', primary: true },
                  ]}
                  onStatusUpdate={onStatusUpdate}
                />
              )}

              {mineSubTab === 'mine_coop_shop' && (
                <NativeModulePanel
                  id={id}
                  module="mine_coop_shop"
                  title="矿山合作社 / 矿山商店 / 矿山竞技场"
                  subtitle="合作社矿山收收益/发车/卖矿/商店兑换 + 矿山限购商店 + 矿山梦幻竞技场"
                  autoToggle={{
                    enabled: Boolean(options.farm.mineAutoCooperation || options.farm.mineDreamArenaEnable),
                    label: '合作社与竞技场托管',
                    onToggle: (next) => toggleFarmOpt({ mineAutoCooperation: next, mineDreamArenaEnable: next }),
                  }}
                  quickActions={[
                    { label: '同步合作社', actionId: 'cooperation' },
                    { label: '商店兑换/竞技场', actionId: 'shop_arena', primary: true },
                  ]}
                  onStatusUpdate={onStatusUpdate}
                />
              )}
            </>
          )}

          {farmPage === 'Family' && (
            <NativeModulePanel
              id={id}
              module="family"
              title="农场家族 · 22 项科技升级 & 四神兽材料供奉"
              subtitle="家族签到、摇钱树、每日任务、远征/家族/诛仙 22 项科技升级与朱雀青龙白虎玄武供奉"
              autoToggle={{
                enabled: Boolean(options.farm.familyTechAutoUpgrade || options.farm.familyBeastAutoDonate),
                label: '家族自动托管',
                onToggle: (next) =>
                  toggleFarmOpt({ familyTechAutoUpgrade: next, familyBeastAutoDonate: next }),
              }}
              quickActions={[
                { label: '家族科技升级', actionId: 'tech_up' },
                { label: '神兽材料供奉', actionId: 'beast' },
                { label: '立即执行', actionId: 'run', primary: true },
              ]}
              onStatusUpdate={onStatusUpdate}
            />
          )}
        </>
      ) : (
        <>
          {/* 牧场 2.0 概览指标带 */}
          <div className="mac-metric-ribbon" aria-label="牧场 2.0 状态概览">
            <div className="mac-metric-cell">
              <span className="mac-metric-label">牧场等级</span>
              <span className="mac-metric-value">Lv.{r.level}</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">科研槽位</span>
              <span className="mac-metric-value">{r.research?.length ?? 0} 个</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">饲养大厅</span>
              <span className="mac-metric-value mac-metric-value--orange">{r.highAnimals?.length ?? 0} 只</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">栖息大树</span>
              <span className="mac-metric-value mac-metric-value--green">{r.birds?.length ?? 0} 只飞鸟</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">精灵花园</span>
              <span className="mac-metric-value mac-metric-value--accent">
                {r.sprites?.length ?? 0} 只精灵{r.spriteRank === undefined ? '' : ` · ${r.spriteRank > 0 ? `第 ${r.spriteRank} 名` : '未上榜'}`}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">金钻 / 猎人</span>
              <span className="mac-metric-value" style={{ fontSize: 13.5 }} title={`${r.goldDiamondExact ? BigInt(r.goldDiamondExact).toLocaleString('zh-CN') : formatExactNumber(r.wage)} · ${r.hunter || '—'}`}>
                {formatCnNumber(r.wage)} · {r.hunter || '—'}
              </span>
            </div>
          </div>

          {/* 牧场 2.0 子页切换 + 右上角小齿轮配置 */}
          <div className="mac-subbar">
            <SegmentedControl
              ariaLabel="牧场 2.0 子页面"
              value={ranchPage}
              onChange={setRanchPage}
              options={[
                { value: 'Research', label: '科研', badge: r.research?.length || undefined },
                { value: 'HighAnimal', label: '饲养大厅', badge: r.highAnimals?.length || undefined },
                { value: 'Tree', label: '栖息大树', badge: r.birds?.length || undefined },
                { value: 'Sprite', label: '精灵花园', badge: r.sprites?.length || undefined },
                { value: 'RanchFamily', label: '牧场家族' },
                { value: 'Dreamland', label: '老农梦境' },
              ]}
            />
            <div className="mac-subbar-group">
              <GearConfigButton title="配置当前标签页策略" onClick={openRanchTabConfig} />
              {['Tree', 'Research', 'HighAnimal'].includes(ranchPage) && <label><input type="checkbox" checked={showRanchTime}
                onChange={e => setShowRanchTime(e.target.checked)} />显示成熟时间</label>}
            </div>
          </div>

          {ranchPage === 'Research' && (
            <>
              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <DesktopSortHeader column="slot" label="编号" width="15%" sort={researchTable.sort} onSort={researchTable.toggle} />
                      <DesktopSortHeader column="name" label="动物名称" width="35%" sort={researchTable.sort} onSort={researchTable.toggle} />
                      <DesktopSortHeader column="level" label="等级" width="20%" sort={researchTable.sort} onSort={researchTable.toggle} />
                      <DesktopSortHeader column="time" label="科研计时" width="30%" sort={researchTable.sort} onSort={researchTable.toggle} />
                    </tr>
                  </thead>
                  <tbody>
                    {researchPager.pageItems.map((item) => (
                      <tr key={item.position}>
                        <td className="mono">{item.position}</td>
                        <td style={{ fontWeight: 500 }}>{researchCell(item, 'name', slotClock, showRanchTime)}</td>
                        <td>{researchCell(item, 'level', slotClock, showRanchTime)}</td>
                        <td>{researchCell(item, 'time', slotClock, showRanchTime)}</td>
                      </tr>
                    ))}
                    {!(r.research?.length) && (
                      <tr>
                        <td colSpan={4} className="mac-empty-cell">
                          <EmptyState icon={<IconPaw size={18} />} title="暂无科研数据" desc="点击「刷新数据」同步窝/棚科研槽状态。" />
                        </td>
                      </tr>
                    )}
                  </tbody>
                </table>
              </div>
              <TablePager pagination={researchPager} />
            </>
          )}

          {ranchPage === 'HighAnimal' && (
            <>
              {r.goldDiamond !== undefined && <div className="mac-subbar"><span className="mac-pill">金钻 {formatCnNumber(r.goldDiamond)}</span></div>}
              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <DesktopSortHeader column="slot" label="编号" width="10%" sort={highTable.sort} onSort={highTable.toggle} />
                      <DesktopSortHeader column="name" label="动物名称" width="24%" sort={highTable.sort} onSort={highTable.toggle} />
                      <DesktopSortHeader column="level" label="等级" width="18%" sort={highTable.sort} onSort={highTable.toggle} />
                      <DesktopSortHeader column="feed" label="饲料" width="24%" sort={highTable.sort} onSort={highTable.toggle} />
                      <DesktopSortHeader column="time" label="收获倒计时" width="24%" sort={highTable.sort} onSort={highTable.toggle} />
                    </tr>
                  </thead>
                  <tbody>
                    {highAnimalsPager.pageItems.map((ha) => (
                      <tr key={ha.index}>
                        <td className="mono">{ha.position}</td>
                        <td style={{ fontWeight: 500 }}>{ha.name}</td>
                        <td className="tabular">{highAnimalCell(ha, 'level', slotClock, showRanchTime)}</td>
                        <td>{highAnimalCell(ha, 'feed', slotClock, showRanchTime)}</td>
                        <td>{highAnimalCell(ha, 'time', slotClock, showRanchTime)}</td>
                      </tr>
                    ))}
                    {!(r.highAnimals?.length) && (
                      <tr>
                        <td colSpan={5} className="mac-empty-cell">
                          <EmptyState icon={<IconPaw size={18} />} title="暂无饲养大厅数据" desc="点击「刷新数据」同步高级动物列表。" />
                        </td>
                      </tr>
                    )}
                  </tbody>
                </table>
              </div>
              <TablePager pagination={highAnimalsPager} />
            </>
          )}

          {ranchPage === 'Tree' && (
            <>
                <div className="mac-subbar">
                  {r.goldDiamond !== undefined && <span className="mac-pill">金钻 {formatCnNumber(r.goldDiamond)}</span>}
                  {r.birdTree?.level !== undefined && <span className="mac-pill">大树等级 {r.birdTree.level}</span>}
                  {r.birdTree?.pieces !== undefined && <span className="mac-pill">羽毛碎片 {formatCnNumber(r.birdTree.pieces)}</span>}
                  {r.birdTree?.feathers !== undefined && <span className="mac-pill">飞鸟神羽 {formatCnNumber(r.birdTree.feathers)}</span>}
                </div>
              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <DesktopSortHeader column="slot" label="编号" width="14%" sort={birdsTable.sort} onSort={birdsTable.toggle} />
                      <DesktopSortHeader column="name" label="飞鸟名称" width="36%" sort={birdsTable.sort} onSort={birdsTable.toggle} />
                      <DesktopSortHeader column="level" label="等级" width="22%" sort={birdsTable.sort} onSort={birdsTable.toggle} />
                      <DesktopSortHeader column="time" label="倒计时" width="28%" sort={birdsTable.sort} onSort={birdsTable.toggle} />
                    </tr>
                  </thead>
                  <tbody>
                    {birdsPager.pageItems.map((b) => {
                      if (!('id' in b)) return <tr key={b.slot}><td className="mono">{b.slot}</td><td /><td /><td /></tr>;
                      const quote = b.upgrade;
                      const label = b.assisted ? '无法升级好友协助的飞鸟'
                        : quote ? `升级该飞鸟需要：飞鸟神羽×${quote.feathers} 金钻×${quote.gold}` : '暂无可用升级';
                      const items = [{
                        label, disabled: b.assisted || !quote?.affordable,
                        onClick: act('升级飞鸟', 'ranch', { targetId: b.id, birdSlot: b.slot, menu: 'BirdMenu' }),
                      }];
                      return (
                        <tr key={b.slot} onContextMenu={(e) => openCtx(e, items)}>
                          <td className="mono">{b.slot}</td>
                          <td><button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" aria-haspopup="menu"
                            aria-label={`飞鸟操作菜单 · ${b.slot}${b.name ? ' ' + b.name : ''}`} onClick={(e) => openCtx(e, items)}>{b.name}</button></td>
                          <td className="tabular">{birdCell(b, 'level', slotClock, showRanchTime)}</td>
                          <td>{birdCell(b, 'time', slotClock, showRanchTime)}</td>
                        </tr>
                      );
                    })}
                    {!birdRows.length && (
                      <tr>
                        <td colSpan={4} className="mac-empty-cell">
                          <EmptyState icon={<IconPaw size={18} />} title="暂无栖息大树飞鸟数据" desc="点击「刷新数据」同步栖息大树飞鸟列表，右键单行可升级飞鸟。" />
                        </td>
                      </tr>
                    )}
                  </tbody>
                </table>
              </div>
              <TablePager pagination={birdsPager} />
            </>
          )}

          {ranchPage === 'Sprite' && (
            <>
              <SpriteRankBadge
                spriteRank={r.spriteRank}
                spriteYesterdayRank={r.spriteYesterdayRank}
                spriteRankReward={r.spriteRankReward}
                spriteCount={r.sprites?.length ?? 0}
              />
              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <th style={{ width: '8%' }}>编号</th>
                      <th style={{ width: '18%' }}>精灵名称</th>
                      <th style={{ width: '11%' }}>等级</th>
                      <th style={{ width: '11%' }}>活力值</th>
                      <th style={{ width: '10%' }}>亲密</th>
                      <th style={{ width: '20%' }}>三围</th>
                      <th style={{ width: '12%' }}>特长</th>
                      <th style={{ width: '10%', textAlign: 'right' }}>操作</th>
                    </tr>
                  </thead>
                  <tbody>
                    {spritesPager.pageItems.map((sp, index) => {
                      const inventory = r.spritePotions;
                      const suffix = inventory ? ` (小:${inventory.small} 中:${inventory.medium} 大:${inventory.large})` : '';
                      const items = [10, 200, 500].map((size) => {
                        const action = `使用精灵药水×${size}`;
                        return { label: action + suffix, onClick: act(action, 'ranch', { targetId: sp.optId, menu: 'SpriteMenu' }) };
                      });
                      const openMenu = sp.optId ? (event: React.MouseEvent) => openCtx(event, items) : undefined;
                      return (
                        <tr key={sp.optId ?? `${sp.id}-${index}`} onContextMenu={openMenu}>
                          <td className="mono">{sp.id}</td>
                          <td style={{ fontWeight: 500 }}>{sp.name}</td>
                          <td className="tabular">Lv.{sp.lv} ({sp.star}★)</td>
                          <td className="tabular">{sp.mood}</td>
                          <td className="tabular">{sp.close}</td>
                          <td className="mono" style={{ fontSize: 12 }}>{sp.stats || '—'}</td>
                          <td>{sp.specialty || '—'}</td>
                          <td style={{ textAlign: 'right' }}>
                            {openMenu && <button
                              type="button"
                              className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                              aria-label="精灵操作菜单"
                              onClick={openMenu}
                            >
                              <IconMore size={14} />
                            </button>}
                          </td>
                        </tr>
                      );
                    })}
                    {!(r.sprites?.length) && (
                      <tr>
                        <td colSpan={8} className="mac-empty-cell">
                          <EmptyState icon={<IconSparkles size={18} />} title="暂无精灵花园数据" desc="点击「刷新数据」同步精灵列表，右键单行可使用精灵药水。" />
                        </td>
                      </tr>
                    )}
                  </tbody>
                </table>
              </div>
              <TablePager pagination={spritesPager} />
              <NativeModulePanel
                id={id}
                module="sprite_ext"
                key={`${id}|${status.authorizationRevision}`}
                title="精灵花园扩展 · 金钻树 / 表演场派遣与PK / 神秘礼盒 / 家族战"
                subtitle="已 1:1 融合金钻树收取升级、领主每日礼、表演场留家/外派派遣、自动PK、幸运礼盒与精灵家族战"
                compactHeader
                autoToggle={{
                  enabled: Boolean(options.ranch.spriteGoldTree || options.ranch.spriteLordDailyGift || options.ranch.spritePerformHome),
                  label: '精灵自动托管',
                  onToggle: (next) =>
                    toggleRanchOpt({ spriteGoldTree: next, spriteLordDailyGift: next, spritePerformHome: next }),
                }}
                quickActions={[
                  { label: '金钻树', actionId: 'gold_tree' },
                  { label: '领主礼包', actionId: 'lord_gift' },
                  { label: '表演场派遣', actionId: 'perform_home' },
                  { label: '表演场PK', actionId: 'perform_pk' },
                  { label: '养成/商店', actionId: 'nurture_shop' },
                  { label: '开礼盒', actionId: 'secret_box', primary: true },
                ]}
                onStatusUpdate={onStatusUpdate}
              />
            </>
          )}

          {ranchPage === 'RanchFamily' && (
            <NativeModulePanel
              id={id}
              module="ranch_family"
              key={`${id}|${status.authorizationRevision}`}
              title="牧场家族 · 签到 / 任务 / 商店 / 福袋"
              subtitle="牧场家族每日签到、家族任务领奖、家族商店按名兑换、牧场福袋与精灵宝库联动"
              autoToggle={{
                enabled: Boolean(options.ranch.mcFamilyEnable),
                label: '牧场家族自动托管',
                onToggle: (next) => toggleRanchOpt({ mcFamilyEnable: next }),
              }}
              quickActions={[
                { label: '家族签到', actionId: 'sign' },
                { label: '领任务奖励', actionId: 'task_claim' },
                { label: '开牧场福袋', actionId: 'open_fudai' },
                { label: '一键执行', actionId: 'run', primary: true },
              ]}
              onStatusUpdate={onStatusUpdate}
            />
          )}

          {ranchPage === 'Dreamland' && (
            <NativeModulePanel
              id={id}
              module="dreamland"
              key={`${id}|${status.authorizationRevision}`}
              title="老农梦境"
              subtitle="梦境大殿/军营建筑升级、学府课程与兵法研习、练兵锻造首领山寨、演武场与 9 项梦境活动"
              autoToggle={{
                enabled: Boolean(options.ranch.dreamlandEnable),
                label: '老农梦境自动托管',
                onToggle: (next) => toggleRanchOpt({ dreamlandEnable: next }),
              }}
              quickActions={[
                { label: '领梦境礼包', actionId: 'gift' },
                { label: '建筑升级', actionId: 'upgrade' },
                { label: '兵法课程', actionId: 'study' },
                { label: '梦境演武场', actionId: 'arena' },
                { label: '一键巡检', actionId: 'run', primary: true },
              ]}
              onStatusUpdate={onStatusUpdate}
            />
          )}
        </>
      )}

      <ContextMenu menu={ctx} close={closeCtx} />
      <TabConfigModal
        id={id}
        options={options}
        spec={configSpec}
        onSaved={onSavedOptions}
        onClose={() => setConfigSpec(null)}
      />
      <ConfirmDialog
        open={confirmEssenceRefresh}
        tone="danger"
        title="刷新种子精华列表"
        message="确认刷新种子精华合成列表吗？"
        detail="本次刷新将消耗 200 点券，确认后不可撤销。"
        confirmLabel="确认刷新"
        onCancel={() => setConfirmEssenceRefresh(false)}
        onConfirm={() => {
          setConfirmEssenceRefresh(false);
          void runAction('刷新合成列表', 'farm', { menu: 'FuseMenu', confirmed: true });
        }}
      />
    </div>
  );
}
