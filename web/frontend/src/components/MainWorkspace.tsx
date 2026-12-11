import { lastAnimalStageLabel, RanchAnimalTable } from './RanchAnimalTable';
import { FarmHelperPanel } from './FarmHelperPanel';
import { FarmPluginControls } from './FarmPluginControls';
import React, { useEffect, useLayoutEffect, useRef, useState } from 'react';
import { api, type Land, type Options, type SmallHandRow, type Status } from '../api';
import { TimePluginControls } from './TimePluginControls';
import { BagView } from './BagView';
import { DesktopFriendId, DesktopSortHeader, matchesDesktopFriend, useDesktopRowOrder } from './DesktopList';
import { FriendInspectModal, type FriendTarget } from './FriendInspectModal';
import { getLandStyle, LandBadge, LandSummaryBar } from './LandBadge';
import {
  IconArchive,
  IconBag,
  IconMore,
  IconRadar,
  IconRefresh,
  IconSparkles,
  IconSprout,
  IconStore,
  IconUsers,
} from './Icons';
import { ContextMenu, EmptyState, SearchField, SegmentedControl, TablePager, useContextMenu, usePagination } from './MacControls';
import { LandPlantPanel } from './LandPlantPanel';
import { NativeModulePanel } from './NativeModulePanel';
import { ShopView } from './ShopView';
import { StorageView, type StorageWindows } from './StorageView';
import { GearConfigButton, TabConfigModal, type TabConfigSpec } from './TabConfigModal';
import { formatCnNumber, formatExactNumber } from '../utils/format';
import { friendListTime, ranchCountdown, ranchDayFromMilliseconds, useFriendListClock } from '../utils/friendListTime';

interface MainWorkspaceProps {
  ranchTimeMode: [boolean, (value: boolean) => void];
  id: number;
  status: Status;
  tab: 'NC' | 'MC';
  options: Options;
  storageWindows: StorageWindows;
  onSavedOptions: (o: Options) => void;
  onStatusUpdate?: (s: Status) => void;
}

type FarmPage = 'FarmPage' | 'FarmTimePage' | 'TimeYardPage' | 'JieqiPage' | 'FarmExtPage' | 'FarmBag' | 'FarmStorage' | 'FarmShop';
const PasturePanel = React.lazy(() => import('./PasturePanel').then(m => ({default: m.PasturePanel})));

type RanchPage = 'MyRanch' | 'Friends' | 'RanchExtPage' | 'PasturePlugin' | 'RanchBag' | 'RanchStorage' | 'RanchShop';
type RanchFriend = Status['ranch']['friends'][number];
type RanchFriendColumn = 'position' | 'nick' | 'level' | 'time';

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

function TimePlotClock({ land, now }: { land: Land; now: number }) {
  if (!land.stageTime) return <>{formatRipeIn(land.ripeIn)}</>;
  const { at, elapsed } = land.stageTime;
  const seconds = Math.max(0, Math.round(elapsed ? now - at : at - now));
  const time = [Math.floor(seconds / 3600), Math.floor(seconds / 60) % 60, seconds % 60]
    .map(value => String(value).padStart(2, '0')).join(':');
  return <>{elapsed ? '已持续 ' : '下阶段 '}{time}</>;
}

function formatSmallHandField(field: SmallHandRow['fields'][number], serverTime: number): string {
  if (field.kind === 'flag') return field.value ? '有提示' : '无提示';
  if (field.kind === 'time') return new Date(field.value * 1000).toLocaleString('zh-CN', { hour12: false, timeZone: 'Asia/Shanghai' });
  const seconds = Math.ceil((field.value * 1000 - serverTime) / 1000);
  if (seconds <= 0) return '已到时间';
  return seconds < 60 ? `${seconds} 秒` : formatRipeIn(seconds);
}

export function MainWorkspace({ visible, ...props }: MainWorkspaceProps & { visible: boolean }) {
  const [page, setPage] = useState<FarmPage>('FarmPage');
  const [ranchPage, setRanchPage] = useState<RanchPage>('MyRanch');
  const { id, status, tab } = props;
  useEffect(() => {
    if (visible) return;
    setPage(current => current === 'FarmShop' ? current : 'FarmPage');
    setRanchPage(current => current === 'RanchShop' ? current : 'MyRanch');
  }, [visible]);

  return (
    <div className="mac-stage-scroll" style={visible ? undefined : { display: 'none' }}>
      {visible && <WorkspacePages {...props} page={page} setPage={setPage} ranchPage={ranchPage} setRanchPage={setRanchPage} />}
      <BagView key={`MCBag|${id}|${status.authorizationRevision ?? 0}`} id={id} domain="MC"
        visible={visible && tab === 'MC' && ranchPage === 'RanchBag'} embedded />
      <ShopView key={`NC|${id}|${status.authorizationRevision ?? 0}`} id={id} domain="NC"
        visible={visible && tab === 'NC' && page === 'FarmShop'} embedded />
      <ShopView key={`MC|${id}|${status.authorizationRevision ?? 0}`} id={id} domain="MC"
        visible={visible && tab === 'MC' && ranchPage === 'RanchShop'} embedded />
    </div>
  );
}

function WorkspacePages({ id, status, ranchTimeMode, tab, options, storageWindows, onSavedOptions, onStatusUpdate,
  page, setPage, ranchPage, setRanchPage }: MainWorkspaceProps & {
  page: FarmPage; setPage: (page: FarmPage) => void;
  ranchPage: RanchPage; setRanchPage: (page: RanchPage) => void;
}) {
  const [plotNow, setPlotNow] = useState(status.serverTime / 1000);
  useEffect(() => {
    if (tab !== 'NC' || page !== 'FarmTimePage') return;
    const offset = status.serverTime - Date.now();
    const update = () => setPlotNow((Date.now() + offset) / 1000);
    update();
    const timer = window.setInterval(update, 1000);
    return () => window.clearInterval(timer);
  }, [page, tab, status.serverTime]);
  const [mcSearch, setMcSearch] = useState('');
  const [selectedRanchFriends, setSelectedRanchFriends] = useState<string[]>([]);
  const [feedingRanchFriends, setFeedingRanchFriends] = useState(false);
  const [ranchFeedMessage, setRanchFeedMessage] = useState('');
  const [experienceReset, setExperienceReset] = useState<Partial<Record<'farm' | 'ranch', {
    id: number; busy: boolean; message?: string;
  }>>>({});
  const [farmLandAction, setFarmLandAction] = useState<{ id: number; busy: boolean; message: string }>();
  const [ctx, openCtx, closeCtx] = useContextMenu();
  const [friendMenu, openFriendMenu, closeFriendMenu] = useContextMenu();
  const [inspectFriend, setInspectFriend] = useState<FriendTarget | null>(null);
  const ranchWorkspaceSession = useRef(0);
  useLayoutEffect(() => {
    closeFriendMenu();
    setInspectFriend(null);
    setSelectedRanchFriends([]);
    setRanchFeedMessage('');
    setFeedingRanchFriends(false);
    return () => { ranchWorkspaceSession.current++; };
  }, [id, status.authorizationRevision, closeFriendMenu]);
  const [configSpec, setConfigSpec] = useState<TabConfigSpec | null>(null);
  const [timeYard, setTimeYard] = useState<Awaited<ReturnType<typeof api.timeYard>> | null>(null);
  const [tyBusy, setTyBusy] = useState(false);
  const [tyNotice, setTyNotice] = useState('');
  const [smallHandCheck, setSmallHandCheck] = useState<{
    accountId: number;
    channel: 'farm' | 'ranch';
    message: string | null;
    restRevision: number;
    rows?: SmallHandRow[];
  } | null>(null);
  const [dismissedRestChecks, setDismissedRestChecks] = useState<Record<string, number>>({});
  const smallHandChannel = tab === 'NC' ? 'farm' : 'ranch';
  const smallHandKey = `${id}|${smallHandChannel}`;
  const manualSmallHand = smallHandCheck?.accountId === id && smallHandCheck.channel === smallHandChannel
    ? smallHandCheck
    : null;
  const restSmallHand = status.restSmallHands?.[smallHandChannel];
  const showRestSmallHand = restSmallHand && dismissedRestChecks[smallHandKey] !== restSmallHand.revision
    && (!manualSmallHand || (manualSmallHand.message !== null && manualSmallHand.restRevision < restSmallHand.revision));
  const activeSmallHand = showRestSmallHand ? restSmallHand : manualSmallHand;
  const smallHandClock = smallHandChannel === 'ranch' ? status.ranch.serverTime ?? status.serverTime : status.serverTime;
  const smallHandPager = usePagination(activeSmallHand?.rows ?? [], 10,
    `smallHand|${smallHandKey}|${showRestSmallHand ? restSmallHand.revision : activeSmallHand?.message}`);

  const checkSmallHand = async () => {
    const request = { accountId: id, channel: smallHandChannel, message: null, restRevision: restSmallHand?.revision ?? 0 } as const;
    setSmallHandCheck(request);
    let message: string;
    let rows: SmallHandRow[] | undefined;
    try {
      const result = await api.action(id, '检查小手列表', smallHandChannel);
      message = result.message || (result.ok ? '检查完成' : '检查失败');
      rows = result.smallHandRows;
    } catch (error) {
      message = `小手检查失败：${String(error)}`;
    }
    setSmallHandCheck((current) => current === request ? { ...request, message, rows } : current);
  };

  const closeSmallHand = () => {
    setSmallHandCheck(null);
    if (restSmallHand) setDismissedRestChecks((current) => ({ ...current, [smallHandKey]: restSmallHand.revision }));
  };

  const smallHandButton = (
    <button
      type="button"
      className="mac-btn mac-btn--sm"
      title="检查小手列表"
      disabled={activeSmallHand?.message === null}
      onClick={() => void checkSmallHand()}
    >
      <IconRadar size={12} />
      <span>{activeSmallHand?.message === null ? '检查中…' : '检查'}</span>
    </button>
  );
  const smallHandNotice = activeSmallHand?.message && (
    <>
      <div className="mac-notice" role="status">
        <span>{activeSmallHand.message}</span>
        <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={closeSmallHand}>关闭</button>
      </div>
      {!!activeSmallHand.rows?.length && (
        <>
          <div className="mac-table-wrap">
            <table className="mac-table mac-table--compact" aria-label="小手检查结果">
              <thead>
                <tr><th>好友</th><th>返回状态</th></tr>
              </thead>
              <tbody>
                {smallHandPager.pageItems.map((friend) => (
                  <tr key={friend.uid}>
                    <td>{friend.nick || friend.qq || friend.uid}</td>
                    <td>
                      <div style={{ display: 'flex', flexWrap: 'wrap', gap: 6 }}>
                        {friend.fields.map((field) => (
                          <span className="mac-pill" key={field.label}>{field.label} {formatSmallHandField(field, smallHandClock)}</span>
                        ))}
                        {!friend.fields.length && <span>—</span>}
                      </div>
                    </td>
                  </tr>
                ))}
              </tbody>
            </table>
          </div>
          <TablePager pagination={smallHandPager} />
        </>
      )}
    </>
  );

  const loadTimeYard = async () => {
    setTyBusy(true);
    try {
      const r = await api.timeYard(id);
      setTimeYard(r);
      if (!r.ok && r.message) setTyNotice(r.message);
    } catch (e) {
      setTyNotice(`加载时光小院失败：${String(e)}`);
    } finally {
      setTyBusy(false);
    }
  };

  useEffect(() => {
    if (tab === 'NC' && page === 'TimeYardPage') {
      void loadTimeYard();
    }
  }, [tab, page, id]);

  const runTimeYardAct = async (action: string, payload?: Parameters<typeof api.timeYardAction>[2]) => {
    setTyBusy(true);
    setTyNotice('');
    try {
      const r = await api.timeYardAction(id, action, payload);
      setTyNotice(r.message || (r.ok ? '执行成功' : '执行失败'));
      await loadTimeYard();
    } catch (e) {
      setTyNotice(`执行失败：${String(e)}`);
    } finally {
      setTyBusy(false);
    }
  };

  const act = (label: string, channel: 'farm' | 'ranch' = 'farm', extra?: Record<string, unknown>) => () => {
    const session = ranchWorkspaceSession.current;
    void api.action(id, label, channel, extra).then((r) => {
      if (r.status && (channel === 'farm' || ranchWorkspaceSession.current === session)) onStatusUpdate?.(r.status);
    });
  };

  const f = status.farm;
  const r = status.ranch;
  const operationWarning = (channel: 'farm' | 'ranch') => {
    const warning = status[channel].frequencyWarning;
    if (!warning) return null;
    const scene = channel === 'farm' ? '农场' : '牧场';
    const action = (confirmed: boolean) => act(`处理${scene}频率警告`, channel, { warningId: warning.id, confirmed });
    return (
      <div className="mac-notice mac-notice--warn" aria-label={`${scene}频率警告`}>
        <span role="status">{scene}操作频率过快。本轮计入 {formatExactNumber(warning.operations)} 次操作。</span>
        <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={action(false)}>继续{scene}工作</button>
        <button type="button" className="mac-btn mac-btn--sm" onClick={action(true)}>确认停止{scene}</button>
      </div>
    );
  };
  const resetExperienceDetection = async (channel: 'farm' | 'ranch') => {
    if (status.loggedIn) window.alert('重置经验上限检测开关');
    const update = (busy: boolean, message?: string) => setExperienceReset((states) => ({
      ...states, [channel]: { id, busy, message },
    }));
    update(true);
    try {
      const result = await api.action(id, '重置经验上限检测开关', channel);
      update(false, result.message);
      if (result.status?.accountId === id) onStatusUpdate?.(result.status);
    } catch (error) {
      update(false, `重置失败：${String(error)}`);
    }
  };
  const farmReset = experienceReset.farm?.id === id ? experienceReset.farm : undefined;
  const ranchReset = experienceReset.ranch?.id === id ? experienceReset.ranch : undefined;
  const onlineMin = status.onlineSince ? Math.max(0, Math.round((Date.now() - status.onlineSince) / 60000)) : 0;
  const serverTimeStr = new Date(status.serverTime).toLocaleTimeString('zh-CN');

  const filteredFriends = mcSearch
    ? r.friends.filter(fr => matchesDesktopFriend(mcSearch, fr.nick, fr.exactQq ?? fr.qq ?? ''))
    : r.friends;
  const ranchNow = useFriendListClock(r.serverTime ?? status.serverTime, tab === 'MC' && ranchPage === 'Friends');
  const ranchFriendKey = (friend: RanchFriend) => friend.uid || friend.qq || friend.position || friend.nick;
  const ranchTimes = new Map<RanchFriend, ReturnType<typeof friendListTime>>();
  const ranchFriendSortValue = (friend: RanchFriend, column: RanchFriendColumn) => column === 'time'
    ? ranchTimes.get(friend)?.text ?? '' : String(friend[column] ?? '');
  const ranchFriendMain = useDesktopRowOrder(r.friends, id, r.friendRosterRevision, ranchFriendKey, ranchFriendSortValue);
  const ranchFriendSearch = useDesktopRowOrder(filteredFriends, id, `${r.friendRosterRevision}|${mcSearch}`, ranchFriendKey, ranchFriendSortValue);
  const ranchFriendTable = mcSearch ? ranchFriendSearch : ranchFriendMain;
  const animalStage = useRef<{ id: number; auth?: number; revision?: number; label: string } | null>(null);
  if (tab === 'MC' && ranchPage === 'Friends') {
    const previous = animalStage.current;
    let lastStageLabel = previous?.id === id && previous.auth === status.authorizationRevision && previous.revision === r.animalRosterRevision
      ? previous.label : lastAnimalStageLabel(r.animals);
    const nowDay = ranchDayFromMilliseconds(ranchNow);
    for (const friend of ranchFriendTable.rows) {
      const timing = friend.timing;
      const stageDay = timing?.stageDay;
      let time: ReturnType<typeof friendListTime>;
      let due: boolean;
      if (timing && stageDay !== undefined) {
        const countdown = ranchCountdown(stageDay, ranchNow);
        due = countdown === undefined;
        time = { text: due ? timing.whenDue : countdown + (timing.suffix ?? ''), pending: stageDay >= nowDay };
      } else {
        time = friendListTime(timing, ranchNow);
        due = timing?.at != null && timing.at * 1000 <= ranchNow;
      }
      if (timing && due) {
        if (timing.baseStageLabel === null) {
          time.text = lastStageLabel + (timing.suffix ?? '');
        } else if (timing.whenDue !== '=') {
          lastStageLabel = timing.baseStageLabel ?? timing.whenDue.replace(/→饥饿$/, '');
        }
      }
      ranchTimes.set(friend, time);
    }
  }

  const landsPager = usePagination(f.lands, 20, `lands|${id}`);
  const [pluginHome, setPluginHome] = useState<{ account: number; auth?: number; source: typeof f.timeLands; rows: Land[] }>();
  const timeLands = page === 'FarmTimePage' && status.loggedIn && pluginHome?.account === id &&
    pluginHome.auth === status.authorizationRevision && pluginHome.source === f.timeLands ? pluginHome.rows : f.timeLands ?? [];
  const timeLandsPager = usePagination(timeLands, 20, `timeLands|${id}`);
  const tyRoomsPager = usePagination(timeYard?.rooms ?? [], 20, `tyRooms|${id}`);
  const tyNpcsPager = usePagination(timeYard?.npcs ?? [], 20, `tyNpcs|${id}`);
  const tyTasksPager = usePagination(timeYard?.tasks ?? [], 20, `tyTasks|${id}`);
  const tyTreasuresPager = usePagination(timeYard?.treasures ?? [], 20, `tyTreasures|${id}`);
  const mcFriendsPager = usePagination(ranchFriendTable.rows, 20,
    `mcFriends|${mcSearch}|${id}|${ranchFriendTable.sort?.column}|${ranchFriendTable.sort?.direction}`);
  const selectedRanchTargets = filteredFriends.flatMap((fr) => fr.uid && selectedRanchFriends.includes(fr.uid) ? [fr.uid] : []);

  useEffect(() => {
    setSelectedRanchFriends([]);
    setRanchFeedMessage('');
  }, [id, mcSearch]);

  const fillRanchFriends = async (targetIds: string[]) => {
    if (feedingRanchFriends || !targetIds.length) return;
    const session = ranchWorkspaceSession.current;
    setFeedingRanchFriends(true);
    setRanchFeedMessage('');
    try {
      const result = await api.action(id, '给好友加满牧草', 'ranch', { targetIds, menu: 'WhiteMenu' });
      if (session !== ranchWorkspaceSession.current) return;
      setRanchFeedMessage(result.message || (result.ok ? '服务器已确认补草' : '服务器未确认补草'));
      if (result.status) onStatusUpdate?.(result.status);
    } catch (e) {
      if (session === ranchWorkspaceSession.current) setRanchFeedMessage(`补草失败：${String(e)}`);
    } finally {
      if (session === ranchWorkspaceSession.current) setFeedingRanchFriends(false);
    }
  };

  const openFarmTabConfig = () => {
    if (page === 'FarmTimePage') {
      setConfigSpec({
        title: '时光农场 · 配置',
        domain: 'farm',
        scope: '1.0',
        allowedTabIds: ['FarmsPage', 'Base'],
        initialTab: 'FarmsPage',
        allowedSubTabIds: ['TimeFarm_Pages'],
        allowedGroupIds: ['TimeLandsTab', 'TimeLandDefaults', 'tf_main', 'tf_yard_ext'],
        initialSubTab: 'TimeFarm_Pages',
      });
      return;
    }
    if (page === 'TimeYardPage') {
      setConfigSpec({
        title: '时光小院 · 配置',
        domain: 'farm',
        scope: '1.0',
        allowedTabIds: ['Base'],
        initialTab: 'Base',
        allowedSubTabIds: ['TimeFarm_Pages'],
        initialSubTab: 'TimeFarm_Pages',
      });
      return;
    }
    if (page === 'JieqiPage') {
      setConfigSpec({
        title: '节气系统 · 配置',
        subtitle: '节气控分方案、向日葵积分奖励、节气技能、阳光兑换与偷好友节气种子',
        domain: 'farm',
        scope: '1.0',
        allowedTabIds: ['Base'],
        initialTab: 'Base',
        allowedSubTabIds: ['HandBook_Pages'],
        initialSubTab: 'HandBook_Pages',
      });
      return;
    }
    if (page === 'FarmExtPage') {
      setConfigSpec({
        title: '农场功能与包裹 · 配置',
        subtitle: '包裹自动开启、补领兑换、订单小屋、小仙与自定义地块种植规则',
        domain: 'farm',
        scope: '1.0',
        allowedTabIds: ['Base', 'FarmsPage', 'System'],
        initialTab: 'FarmsPage',
      });
      return;
    }
    if (page === 'FarmBag' || page === 'FarmStorage' || page === 'FarmShop') {
      setConfigSpec({
        title: page === 'FarmShop' ? '农场商店 · 购买与播种配置' : '农场背包 / 仓库 · 出售配置',
        domain: 'farm',
        scope: '1.0',
        allowedTabIds: ['Sale', 'FarmsPage'],
        initialTab: page === 'FarmShop' ? 'FarmsPage' : 'Sale',
      });
      return;
    }
    setConfigSpec({
      title: '农场菜地 · 配置',
      subtitle: '我的农场、好友互动、播种规则、白名单与常规系统设置',
      domain: 'farm',
      scope: '1.0',
      allowedTabIds: ['Base', 'FarmsPage', 'Sale', 'WhiteList', 'System'],
      initialTab: 'Base',
      allowedSubTabIds: ['MyFarmPage', 'FriendFarmPage', 'GroupBox_Family', 'Friends_Pages'],
      initialSubTab: 'MyFarmPage',
      compact: false,
    });
  };

  const openRanchTabConfig = () => {
    if (ranchPage === 'Friends') {
      setConfigSpec({
        title: '牧场好友 · 配置',
        domain: 'ranch',
        scope: '1.0',
        allowedTabIds: ['Base', 'WhiteList'],
        initialTab: 'WhiteList',
      });
      return;
    }
    if (ranchPage === 'RanchExtPage') {
      setConfigSpec({
        title: '牧场图鉴与增强 · 配置',
        subtitle: '图鉴养殖、金钻兑换（招财猫/富贵竹等）、福袋、黄金动物卡与好友偷产物',
        domain: 'ranch',
        scope: '1.0',
        allowedTabIds: ['Base', 'Animals', 'System'],
        initialTab: 'Base',
      });
      return;
    }
    if (ranchPage === 'RanchBag' || ranchPage === 'RanchStorage' || ranchPage === 'RanchShop') {
      setConfigSpec({
        title: ranchPage === 'RanchShop' ? '牧场商店 · 购买与动物配置' : '牧场背包 / 仓库 · 出售配置',
        domain: 'ranch',
        scope: '1.0',
        allowedTabIds: ['Sale', 'Animals'],
        initialTab: ranchPage === 'RanchShop' ? 'Animals' : 'Sale',
      });
      return;
    }
    setConfigSpec({
      title: '牧场动物 · 配置',
      subtitle: '牧场基本设置、动物补窝补棚、出售与系统配置',
      domain: 'ranch',
      scope: '1.0',
      allowedTabIds: ['Base', 'Animals', 'Sale', 'WhiteList', 'System'],
      initialTab: 'Base',
      compact: false,
    });
  };

  const makeFarmCtx = (land: Land, timeLand = false) => {
    const slot = land.vipSlot;
    const plot = timeLand ? `时光农场第 ${land.landId} 号地` : slot === undefined ? `${land.landId}号地` : `V${slot}`;
    const target = timeLand ? { targetId: land.landId, menu: 'FarmMenu', timeLand: true }
      : slot === undefined ? { targetId: land.landId - 1, menu: 'FarmMenu' } : { targetId: slot, vipSlot: slot, menu: 'FarmMenu' };
    const labels = timeLand ? ['翻地'] : slot === undefined ? ['收获', '翻地', '翻地刷经验'] : ['翻地', '翻地刷经验'];
    return labels.map((label) => ({
      label,
      disabled: !status.loggedIn || (farmLandAction?.id === id && farmLandAction.busy),
      onClick: async () => {
        setFarmLandAction({ id, busy: true, message: `${plot} 正在${label}…` });
        try {
          const result = await api.action(id, label, 'farm', target);
          setFarmLandAction((current) => current?.id === id ? { id, busy: false, message: result.message ?? label } : current);
          if (result.status?.accountId === id) onStatusUpdate?.(result.status);
        } catch (error) {
          setFarmLandAction((current) => current?.id === id ? { id, busy: false, message: `${plot} ${label}失败，${String(error)}` } : current);
        }
      },
    }));
  };

  const makeFriendCtx = ({ uid, qq, exactQq, nick }: RanchFriend) => [
    ...(uid
      ? [{ label: '查看好友农场 / 牧场', onClick: () => setInspectFriend({ uid, qq: exactQq ?? qq ?? 0, nick }) }]
      : []),
    ...(uid || (qq && qq > 0)
      ? [
          { label: '加入白名单', onClick: act('加入白名单', 'ranch', { targetId: qq, targetUid: uid, menu: 'WhiteMenu' }) },
          { label: '从白名单去除', onClick: act('从白名单去除', 'ranch', { targetId: qq, targetUid: uid, menu: 'WhiteMenu' }) },
        ]
      : []),
    ...(uid && !feedingRanchFriends
      ? [{ label: '给好友加满牧草', onClick: () => void fillRanchFriends(selectedRanchTargets.includes(uid) ? selectedRanchTargets : [uid]) }]
      : []),
  ];

  return (
    <>
      {tab === 'NC' ? (
        <>
          {/* 农场关键指标带 */}
          <div className="mac-metric-ribbon" aria-label="农场状态概览">
            <div className={f.today?.exact?.harvestExp || f.today?.exact?.helpExp ? 'mac-metric-cell mac-metric-cell--exact' : 'mac-metric-cell'}>
              <span className="mac-metric-label">今日经验</span>
              <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm mac-metric-value mac-metric-value--green"
                title="重置经验上限检测开关" aria-label="重置经验上限检测开关"
                disabled={farmReset?.busy} onClick={() => void resetExperienceDetection('farm')}>
                {f.today ? `${formatExactNumber(f.today.exact?.harvestExp ?? f.today.harvestExp)}+${formatExactNumber(f.today.exact?.helpExp ?? f.today.helpExp)}` : formatCnNumber(f.todayExp)}
              </button>
              {f.wallet?.exp !== undefined && <span className="mac-metric-label">累计 {formatExactNumber(f.wallet.exp)}</span>}
            </div>
            <div className={f.today?.exact?.harvestMoney || f.today?.exact?.otherMoney ? 'mac-metric-cell mac-metric-cell--exact' : 'mac-metric-cell'}>
              <span className="mac-metric-label">今日金币</span>
              <span className="mac-metric-value mac-metric-value--orange">
                {f.today ? `${formatExactNumber(f.today.exact?.harvestMoney ?? f.today.harvestMoney)}+${formatExactNumber(f.today.exact?.otherMoney ?? f.today.otherMoney)}` : formatCnNumber(f.todayMoney)}
              </span>
              {f.wallet?.money !== undefined && <span className="mac-metric-label">余额 {f.wallet.moneyExact ? BigInt(f.wallet.moneyExact).toLocaleString('zh-CN') : formatExactNumber(f.wallet.money)}</span>}
            </div>
            <div className={f.today?.exact?.harvestCoupon || f.today?.exact?.otherCoupon ? 'mac-metric-cell mac-metric-cell--exact' : 'mac-metric-cell'}>
              <span className="mac-metric-label">今日点券</span>
              <span className="mac-metric-value mac-metric-value--accent">
                {f.today ? `${formatExactNumber(f.today.exact?.harvestCoupon ?? f.today.harvestCoupon)}+${formatExactNumber(f.today.exact?.otherCoupon ?? f.today.otherCoupon)}` : formatCnNumber(f.todayCoupon)}
              </span>
              {f.wallet?.coupon !== undefined && <span className="mac-metric-label">余额 {f.wallet.couponExact ? BigInt(f.wallet.couponExact).toLocaleString('zh-CN') : formatExactNumber(f.wallet.coupon)}</span>}
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">农场等级</span>
              <span className="mac-metric-value">Lv.{f.level}</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">用户</span>
              <span className="mac-metric-value" style={{ fontSize: 13.5 }}>
                {f.userName || status.qq}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">狗粮 / 狗狗</span>
              <span className="mac-metric-value" style={{ fontSize: 13.5 }} title={`${formatExactNumber(f.dogFood)} · ${f.dog || '—'}`}>
                {formatCnNumber(f.dogFood)} · {f.dog || '—'}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">操作次数</span>
              <span className="mac-metric-value" style={{ fontSize: 13 }}>{formatExactNumber(f.operationCount ?? status.opCount)}</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">在线 / 服务器</span>
              <span className="mac-metric-value" style={{ fontSize: 13 }}>
                {onlineMin}分 · {serverTimeStr}
              </span>
            </div>
          </div>
          {operationWarning('farm')}
          {farmReset?.message && <div className="mac-subbar" role="status">{farmReset.message}</div>}

          {/* 农场子页切换（菜地/时光/时光小院/节气系统/背包/仓库/商店，右上角齿轮就地配置） */}
          <div className="mac-subbar">
            <SegmentedControl
              ariaLabel="农场子页面"
              value={page}
              onChange={setPage}
              options={[
                { value: 'FarmPage', label: '菜地', badge: f.lands.length || undefined },
                { value: 'FarmTimePage', label: '时光', badge: f.timeLands?.length || undefined },
                { value: 'TimeYardPage', label: '时光小院', badge: timeYard?.rooms?.length || undefined },
                { value: 'JieqiPage', label: '节气系统', icon: <IconSparkles size={13} /> },
                { value: 'FarmExtPage', label: '功能与包裹' },
                { value: 'FarmBag', label: '农场背包', icon: <IconBag size={13} /> },
                { value: 'FarmStorage', label: '农场仓库', icon: <IconArchive size={13} /> },
                { value: 'FarmShop', label: '农场商店', icon: <IconStore size={13} /> },
              ]}
            />
            <div className="mac-subbar-group">
              {smallHandButton}
              <button
                type="button"
                className="mac-btn mac-btn--sm"
                onClick={act('刷新数据', 'farm')}
              >
                <IconRefresh size={12} />
                <span>刷新数据</span>
              </button>
              <GearConfigButton title="配置当前标签页策略" onClick={openFarmTabConfig} />
            </div>
          </div>
          {smallHandNotice}

          {page === 'FarmPage' && (
            <>
              <LandSummaryBar lands={f.lands} />
              {f.plantingStopReason && <div className="mac-notice" role="status">{f.plantingStopReason}</div>}
              {farmLandAction?.id === id && <div className="mac-notice" role="status">{farmLandAction.message}</div>}
              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <th style={{ width: '7%' }}>编号</th>
                      <th style={{ width: '15%' }}>土地类型</th>
                      <th style={{ width: '21%' }}>作物名称</th>
                      <th style={{ width: '11%' }}>作物等级</th>
                      <th style={{ width: '22%' }}>季 / 状态</th>
                      <th style={{ width: '16%' }}>成熟计时</th>
                      <th style={{ width: '8%', textAlign: 'right' }}>操作</th>
                    </tr>
                  </thead>
                  <tbody>
                    {landsPager.pageItems.map((l) => {
                      const ls = getLandStyle(l.landColor);
                      const rowCtx = makeFarmCtx(l);
                      return (
                        <tr key={l.vipSlot === undefined ? l.landId : `vip:${l.vipSlot}`} onContextMenu={(e) => openCtx(e, rowCtx)}>
                          <td className="mono" style={{ boxShadow: `inset 4px 0 0 ${ls.rowStripe}` }}>
                            {l.vipSlot === undefined ? l.landId : `V${l.vipSlot}`}
                          </td>
                          <td>
                            <LandBadge color={l.landColor} label={l.landLabel} />
                          </td>
                          <td style={{ fontWeight: 500 }}>{l.seedName || '—'}</td>
                          <td className="tabular">{l.level ? `Lv.${l.level}` : '—'}</td>
                          <td>{l.season || l.state || '—'}</td>
                          <td className="tabular">{formatRipeIn(l.ripeIn)}</td>
                          <td style={{ textAlign: 'right' }}>
                            <button
                              type="button"
                              className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                              aria-label="地块操作菜单"
                              onClick={(e) => openCtx(e, rowCtx)}
                            >
                              <IconMore size={14} />
                            </button>
                          </td>
                        </tr>
                      );
                    })}
                    {f.lands.length === 0 && (
                      <tr>
                        <td colSpan={7} className="mac-empty-cell">
                          <EmptyState
                            icon={<IconSprout size={18} />}
                            title="等待农场数据…"
                            desc="点击顶部「开始工作」或「重新登录」后，将自动同步菜地作物与成熟倒计时。"
                          />
                        </td>
                      </tr>
                    )}
                  </tbody>
                </table>
              </div>
              <TablePager pagination={landsPager} />
            </>
          )}

          {page === 'FarmTimePage' && (
            <>
              <TimePluginControls key={id + ':' + (status.authorizationRevision ?? 0)} id={id} loggedIn={status.loggedIn}
                lands={timeLands} onStatus={onStatusUpdate}
                onLands={rows => setPluginHome({ account: id, auth: status.authorizationRevision, source: f.timeLands, rows })} />
              <LandSummaryBar lands={timeLands} />
              {farmLandAction?.id === id && <div className="mac-notice" role="status">{farmLandAction.message}</div>}
              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <th style={{ width: '8%' }}>编号</th>
                      <th style={{ width: '17%' }}>土地等级</th>
                      <th style={{ width: '24%' }}>时光作物</th>
                      <th style={{ width: '11%' }}>作物等级</th>
                      <th style={{ width: '22%' }}>季 / 状态</th>
                      <th style={{ width: '18%' }}>阶段计时</th>
                    </tr>
                  </thead>
                  <tbody>
                    {timeLandsPager.pageItems.map((l) => {
                      const ls = getLandStyle(l.landColor);
                      return (
                        <tr key={l.landId} onContextMenu={(e) => openCtx(e, makeFarmCtx(l, true))}>
                          <td className="mono" style={{ boxShadow: `inset 4px 0 0 ${ls.rowStripe}` }}>
                            {l.landId}
                          </td>
                          <td>
                            <LandBadge color={l.landColor} label={l.landLabel || '普通时光地'} />
                          </td>
                          <td style={{ fontWeight: 500 }}>{l.seedName || '—'}</td>
                          <td className="tabular">{l.level ? `Lv.${l.level}` : '—'}</td>
                          <td>{l.season || l.state || '—'}</td>
                          <td className="tabular"><TimePlotClock land={l} now={plotNow} /></td>
                        </tr>
                      );
                    })}
                    {!timeLands.length && (
                      <tr>
                        <td colSpan={6} className="mac-empty-cell">
                          <EmptyState
                            icon={<IconSparkles size={18} />}
                            title="等待时光农场数据…"
                            desc="点击右上角「刷新数据」立即同步时光土地状态。"
                          />
                        </td>
                      </tr>
                    )}
                  </tbody>
                </table>
              </div>
              <TablePager pagination={timeLandsPager} />
            </>
          )}

          {page === 'TimeYardPage' && (
            <>
              <div className="mac-metric-ribbon">
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">时光小院等级</span>
                  <span className="mac-metric-value">Lv.{timeYard?.level ?? 0}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">小院银子</span>
                  <span className="mac-metric-value mac-metric-value--orange" title={formatExactNumber(timeYard?.silver)}>
                    {formatCnNumber(timeYard?.silver)}
                  </span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">繁荣度</span>
                  <span className="mac-metric-value">{timeYard?.prosperity ?? '—'} / {timeYard?.prosperityMax ?? '—'}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">小摊上架 / 兑换</span>
                  <span className="mac-metric-value">{timeYard?.stallListings ?? '—'}/20 · {timeYard?.stallTrades ?? '—'}/20</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">司南 / 累计探宝</span>
                  <span className="mac-metric-value">
                    {timeYard?.compasses ?? '—'} / {timeYard?.treasureDraws === undefined ? '—' : `${timeYard.treasureDraws} 次`}
                  </span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">房间 / 任务数</span>
                  <span className="mac-metric-value">{timeYard?.rooms?.length ?? 0} 间 · {timeYard?.tasks?.length ?? 0} 项</span>
                </div>
                <div className="mac-metric-cell" style={{ justifyContent: 'center' }}>
                  <div style={{ display: 'flex', gap: 6, flexWrap: 'wrap' }}>
                    <button type="button" className="mac-btn mac-btn--sm" disabled={tyBusy || !timeYard?.canClaimSilver} onClick={() => void runTimeYardAct('freeSilver')}>领免费银子</button>
                    <button type="button" className="mac-btn mac-btn--sm" disabled={tyBusy || !timeYard?.canDraw} onClick={() => void runTimeYardAct('onceDraw')}>每日一抽</button>
                    <button type="button" className="mac-btn mac-btn--sm" disabled={tyBusy} onClick={() => void loadTimeYard()}>刷新小院</button>
                  </div>
                </div>
              </div>

              {tyNotice && (
                <div className="mac-notice">
                  <span>{tyNotice}</span>
                  <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setTyNotice('')}>关闭</button>
                </div>
              )}

              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <th style={{ width: '14%' }}>房间</th>
                      <th style={{ width: '22%' }}>入驻 NPC</th>
                      <th style={{ width: '18%' }}>可收收益</th>
                      <th style={{ width: '18%' }}>状态</th>
                      <th style={{ width: '28%', textAlign: 'right' }}>互动操作</th>
                    </tr>
                  </thead>
                  <tbody>
                    {tyRoomsPager.pageItems.map((rm) => (
                      <tr key={rm.roomId}>
                        <td className="mono">{rm.name}</td>
                        <td style={{ fontWeight: 500 }}>{rm.npcName}</td>
                        <td className="tabular" title={formatExactNumber(rm.money)}>{formatCnNumber(rm.money)}</td>
                        <td>{rm.status}</td>
                        <td style={{ textAlign: 'right' }}>
                          <div className="mac-table-actions">
                            <button type="button" className="mac-btn mac-btn--sm" disabled={tyBusy || !rm.canCollect} onClick={() => void runTimeYardAct('roomMoney', { roomId: rm.roomId })}>收收益</button>
                            {rm.npcId > 0 && (
                              <>
                                <button type="button" className="mac-btn mac-btn--sm" disabled={tyBusy || !rm.canTalk} onClick={() => void runTimeYardAct('talk', { roomId: rm.roomId, npcId: rm.npcId })}>对话</button>
                                <button type="button" className="mac-btn mac-btn--sm" disabled={tyBusy || !rm.giftId} onClick={() => void runTimeYardAct('favorGift', { npcId: rm.npcId, giftId: rm.giftId })}>好感礼</button>
                              </>
                            )}
                          </div>
                        </td>
                      </tr>
                    ))}
                    {!(timeYard?.rooms?.length) && (
                      <tr>
                        <td colSpan={5} className="mac-empty-cell">
                          <EmptyState icon={<IconSparkles size={18} />} title={tyBusy ? '正在同步时光小院…' : '暂无时光小院房间数据'} desc="点击「刷新小院」同步房间收益、NPC 对话与任务列表。" />
                        </td>
                      </tr>
                    )}
                  </tbody>
                </table>
              </div>
              <TablePager pagination={tyRoomsPager} />

              {tyNpcsPager.pageItems.length > 0 && (
                <>
                  <div className="mac-table-wrap" style={{ marginTop: 12 }}>
                    <table className="mac-table mac-table--compact" aria-label="庭院 NPC">
                      <thead>
                        <tr><th>NPC</th><th>位置</th><th>心愿类型</th><th>今日送礼</th></tr>
                      </thead>
                      <tbody>
                        {tyNpcsPager.pageItems.map((npc) => (
                          <tr key={npc.npcId}>
                            <td>{npc.name}</td><td>{npc.location}</td><td>{npc.hobby ?? '—'}</td>
                            <td className="tabular">{npc.giftCount}/{npc.giftLimit}</td>
                          </tr>
                        ))}
                      </tbody>
                    </table>
                  </div>
                  <TablePager pagination={tyNpcsPager} />
                </>
              )}

              {(timeYard?.tasks?.length ?? 0) > 0 && (
                <>
                <div className="mac-table-wrap" style={{ marginTop: 12 }}>
                  <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                    <thead>
                      <tr>
                        <th style={{ width: '12%' }}>任务</th>
                        <th style={{ width: '40%' }}>任务内容</th>
                        <th style={{ width: '20%' }}>奖励</th>
                        <th style={{ width: '14%' }}>状态</th>
                        <th style={{ width: '14%', textAlign: 'right' }}>操作</th>
                      </tr>
                    </thead>
                    <tbody>
                      {tyTasksPager.pageItems.map((tk) => (
                        <tr key={tk.taskId}>
                          <td className="mono">#{tk.taskId}</td>
                          <td style={{ fontWeight: 500 }}>{tk.title}</td>
                          <td>{tk.reward}</td>
                          <td>{tk.status}{tk.current !== undefined && tk.total !== undefined ? ` · ${tk.current}/${tk.total}` : ''}</td>
                          <td style={{ textAlign: 'right' }}>
                            <button type="button" className="mac-btn mac-btn--primary mac-btn--sm" disabled={tyBusy || !tk.complete} onClick={() => void runTimeYardAct('taskCommit', { npcId: tk.npcId, roomId: tk.roomId })}>交付</button>
                          </td>
                        </tr>
                      ))}
                    </tbody>
                  </table>
                </div>
                <TablePager pagination={tyTasksPager} />
                </>
              )}
              {(timeYard?.stalls?.length ?? 0) > 0 && (
                <div className="mac-table-wrap" style={{ marginTop: 12 }}>
                  <table className="mac-table mac-table--compact" aria-label="庭院路边小摊">
                    <thead>
                      <tr><th>摊位</th><th>上架珍品</th><th>求购珍品</th><th>状态</th><th>操作</th></tr>
                    </thead>
                    <tbody>
                      {timeYard?.stalls.map((stall) => (
                        <tr key={stall.id}>
                          <td>#{stall.id}</td><td>{stall.item ?? '—'}</td><td>{stall.wanted ?? '—'}</td><td>{stall.status}</td>
                          <td>
                            <button type="button" className="mac-btn mac-btn--sm" disabled={tyBusy || !stall.canCollect}
                              onClick={() => void runTimeYardAct('xtCollect', { stallId: stall.id, itemId: stall.itemId })}>收取</button>
                          </td>
                        </tr>
                      ))}
                    </tbody>
                  </table>
                </div>
              )}
              {tyTreasuresPager.pageItems.length > 0 && (
                <>
                  <div className="mac-table-wrap" style={{ marginTop: 12 }}>
                    <table className="mac-table mac-table--compact" aria-label="珍品库存与物华天宝">
                      <thead>
                        <tr><th>珍品</th><th>类别</th><th>品质</th><th>库存</th><th>已提交</th><th>未提交</th></tr>
                      </thead>
                      <tbody>
                        {tyTreasuresPager.pageItems.map((item) => (
                          <tr key={item.id}>
                            <td>{item.name}</td><td>{item.type ?? '—'}</td><td>{item.quality ?? '—'}</td>
                            <td className="tabular">{item.stock ?? '—'}</td>
                            <td className="tabular">{item.activated ?? '—'}</td>
                            <td className="tabular">{item.available ?? '—'}</td>
                          </tr>
                        ))}
                      </tbody>
                    </table>
                  </div>
                  <TablePager pagination={tyTreasuresPager} />
                </>
              )}
            </>
          )}

          {page === 'JieqiPage' && (
            <NativeModulePanel
              id={id}
              module="jieqi"
              title="节气系统"
              autoToggle={{
                enabled: Boolean(
                  options.farm.autoHbOrderCommit || options.farm.jieqiScoreReward,
                ),
                label: '自动交单与领奖',
                onToggle: async (next) => {
                  const saved = await api.saveOptions(id, {
                    farm: {
                      autoHbOrderCommit: next,
                      jieqiScoreReward: next,
                    },
                  });
                  onSavedOptions(saved.options);
                },
              }}
              quickActions={[
                { label: '领每日种子', actionId: 'daily_seed' },
                { label: '巡检节气订单', actionId: 'orders' },
                { label: '领取向日葵奖励', actionId: 'score_reward' },
                { label: '巡检节气技能', actionId: 'skill_up' },
                { label: '偷节气种子', actionId: 'steal' },
                { label: '加跑一轮', actionId: 'run', primary: true },
              ]}
              onStatusUpdate={onStatusUpdate}
            />
          )}

          {page === 'FarmExtPage' && <FarmPluginControls key={id + ':' + (status.authorizationRevision ?? 0)} id={id} loggedIn={status.loggedIn} />}
          {page === 'FarmExtPage' && <FarmHelperPanel key={'helper-'+id+':'+(status.authorizationRevision ?? 0)} id={id} />}
          {page === 'FarmExtPage' && <LandPlantPanel key={id} id={id} />}
          {page === 'FarmExtPage' && (
            <NativeModulePanel
              id={id}
              module="farm_ext"
              title="农场功能扩展 · 包裹管理 / 补领兑换 / 订单小屋 / 小仙 / 地块规则"
              subtitle="1:1 融合 农•功能[番茄]、农场助手[毛巴马] 与 农场土地种植[戒]（铜银金福袋、神兽/应龙/铂金多选包裹、补领兑换与地块规则）"
              autoToggle={{
                enabled: Boolean(
                  options.farm.funcOpenLuckyBags ||
                    options.farm.funcPkgAutoOpen ||
                    options.farm.funcOrderHouseEnable ||
                    options.farm.xiaoxianEnable ||
                    options.farm.landPlantRulesEnable,
                ),
                label: '农场扩展自动托管',
                onToggle: async (next) => {
                  const saved = await api.saveOptions(id, {
                    farm: {
                      funcOpenLuckyBags: next,
                      funcOrderHouseEnable: next,
                      xiaoxianEnable: next,
                    },
                  });
                  onSavedOptions(saved.options);
                },
              }}
              quickActions={[
                { label: '开福袋/包裹', actionId: 'fish_pkg' },
                { label: '订单小屋', actionId: 'order_house' },
                { label: '小仙日常', actionId: 'xiaoxian' },
                { label: '按规则补种', actionId: 'land_plant' },
                { label: '全套巡检', actionId: 'run', primary: true },
              ]}
              onStatusUpdate={onStatusUpdate}
            />
          )}

          {page === 'FarmBag' && <BagView key={id} id={id} domain="NC" embedded />}
          {page === 'FarmStorage' && <StorageView key={id} id={id} domain="NC" embedded
            window={storageWindows.get(id, status.authorizationRevision ?? 0, 'NC')} />}
        </>
      ) : (
        <>
          {/* 牧场关键指标带 */}
          <div className="mac-metric-ribbon" aria-label="牧场状态概览">
            <div className={r.today?.exact?.harvestExp || r.today?.exact?.helpExp ? 'mac-metric-cell mac-metric-cell--exact' : 'mac-metric-cell'}>
              <span className="mac-metric-label">今日经验 · 收获+帮忙</span>
              <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm mac-metric-value"
                title="重置经验上限检测开关" aria-label="重置经验上限检测开关"
                disabled={ranchReset?.busy} onClick={() => void resetExperienceDetection('ranch')}>
                {formatExactNumber(r.today?.exact?.harvestExp ?? r.today?.harvestExp)}+{formatExactNumber(r.today?.exact?.helpExp ?? r.today?.helpExp)}
              </button>
            </div>
            <div className={r.today?.exact?.harvestMoney || r.today?.exact?.otherMoney ? 'mac-metric-cell mac-metric-cell--exact' : 'mac-metric-cell'}>
              <span className="mac-metric-label">今日金币 · 收获+偷取</span>
              <span className="mac-metric-value">{formatExactNumber(r.today?.exact?.harvestMoney ?? r.today?.harvestMoney)}+{formatExactNumber(r.today?.exact?.otherMoney ?? r.today?.otherMoney)}</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">牧场金钱</span>
              <span className="mac-metric-value mac-metric-value--orange" title={r.moneyExact ? BigInt(r.moneyExact).toLocaleString('zh-CN') : formatExactNumber(r.money)}>
                {formatCnNumber(r.money)}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">牧草存量</span>
              <span className="mac-metric-value mac-metric-value--green" title={formatExactNumber(r.grass)}>
                {formatCnNumber(r.grass)}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">牧场等级</span>
              <span className="mac-metric-value">Lv.{r.level}</span>
              {r.experience && (
                <>
                  <progress className="mac-metric-progress" aria-label="牧场等级经验进度"
                    value={r.experience.current} max={r.experience.target} />
                  <span className="mac-metric-label tabular">{formatExactNumber(r.experience.current)} / {formatExactNumber(r.experience.target)}</span>
                </>
              )}
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">昵称</span>
              <span className="mac-metric-value" style={{ fontSize: 13.5 }}>
                {r.userName || status.qq}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">金钻 / 猎人</span>
              <span className="mac-metric-value" style={{ fontSize: 13.5 }} title={`${r.goldDiamondExact ? BigInt(r.goldDiamondExact).toLocaleString('zh-CN') : formatExactNumber(r.wage)} · ${r.hunter || '—'}`}>
                {formatCnNumber(r.wage)} · {r.hunter || '—'}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">操作 / 在线</span>
              <span className="mac-metric-value" style={{ fontSize: 13 }}>
                {r.operationCount ?? status.opCount}次 · {onlineMin}分
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">服务器时间</span>
              <span className="mac-metric-value" style={{ fontSize: 13.5 }}>
                {serverTimeStr}
              </span>
            </div>
          </div>
          {operationWarning('ranch')}
          {r.purchaseStopWarning && (
            <div className="mac-notice mac-notice--warn" aria-label="牧场购崽警告">
              <span role="status">{r.purchaseStopWarning.message}</span>
              <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm"
                onClick={act('处理牧场购崽警告', 'ranch', { warningId: r.purchaseStopWarning.id, confirmed: false })}>继续牧场工作</button>
              <button type="button" className="mac-btn mac-btn--sm"
                onClick={act('处理牧场购崽警告', 'ranch', { warningId: r.purchaseStopWarning.id, confirmed: true })}>确认停止牧场</button>
            </div>
          )}
          {ranchReset?.message && <div className="mac-subbar" role="status">{ranchReset.message}</div>}

          {/* 牧场子页切换与操作栏（动物/牧场好友/背包/仓库/商店，右上角齿轮就地配置） */}
          <div className="mac-subbar">
            <SegmentedControl
              ariaLabel="牧场子页面"
              value={ranchPage}
              onChange={setRanchPage}
              options={[
                { value: 'MyRanch', label: '动物', badge: r.animals.length || undefined },
                { value: 'Friends', label: '牧场好友', badge: r.friends.length || undefined },
                { value: 'PasturePlugin', label: '牧场功能' },
                { value: 'RanchExtPage', label: '图鉴与增强', icon: <IconSparkles size={13} /> },
                { value: 'RanchBag', label: '牧场背包', icon: <IconBag size={13} /> },
                { value: 'RanchStorage', label: '牧场仓库', icon: <IconArchive size={13} /> },
                { value: 'RanchShop', label: '牧场商店', icon: <IconStore size={13} /> },
              ]}
            />
            <div className="mac-subbar-group">
              {ranchPage === 'Friends' && (
                <SearchField
                  value={mcSearch}
                  onChange={setMcSearch}
                  placeholder="搜索 QQ 号码或好友昵称…"
                  style={{ width: 220 }}
                />
              )}
              {smallHandButton}
              <button
                type="button"
                className="mac-btn mac-btn--sm"
                onClick={act('刷新数据', 'ranch')}
              >
                <IconRefresh size={12} />
                <span>刷新数据</span>
              </button>
              <span className="mac-pill">进度：{r.progress || '—'}</span>
              {ranchPage !== 'PasturePlugin' && <GearConfigButton title="配置当前标签页策略" onClick={openRanchTabConfig} />}
            </div>
          </div>
          {smallHandNotice}

          {ranchPage === 'MyRanch' && <RanchAnimalTable key={`${id}|${status.authorizationRevision}`} id={id} status={status}
            absolute={ranchTimeMode[0]} setAbsolute={ranchTimeMode[1]} onStatusUpdate={onStatusUpdate}
            onStageLabel={label => { animalStage.current = { id, auth: status.authorizationRevision, revision: r.animalRosterRevision, label }; }} />}

          {ranchPage === 'Friends' && (
            <>
            {r.friends.length > 0 && (
              <div className="mac-subbar">
                <button type="button" className="mac-btn mac-btn--sm" disabled={feedingRanchFriends || !selectedRanchTargets.length}
                  onClick={() => void fillRanchFriends(selectedRanchTargets)}>
                  给选中好友加满牧草{selectedRanchTargets.length > 0 && `（${selectedRanchTargets.length}）`}
                </button>
                {ranchFeedMessage && <span role="status">{ranchFeedMessage}</span>}
              </div>
            )}
            <div className="mac-table-wrap">
              <table className="mac-table mac-table--compact mac-friend-table mac-friend-table--ranch">
                <thead>
                  <tr>
                    <th style={{ width: 48 }}>选择</th>
                    <DesktopSortHeader column="position" label="偷/ID" width={66} sort={ranchFriendTable.sort} onSort={ranchFriendTable.toggle} />
                    <DesktopSortHeader column="nick" label="好友昵称" sort={ranchFriendTable.sort} onSort={ranchFriendTable.toggle} />
                    <DesktopSortHeader column="level" label="牧场等级" width={96} sort={ranchFriendTable.sort} onSort={ranchFriendTable.toggle} />
                    <DesktopSortHeader column="time" label="赶产倒计时" width={128} sort={ranchFriendTable.sort} onSort={ranchFriendTable.toggle} />
                    <th style={{ width: 95, textAlign: 'right' }}>操作</th>
                  </tr>
                </thead>
                <tbody>
                  {mcFriendsPager.pageItems.map((fr) => {
                    const frCtx = makeFriendCtx(fr);
                    const uid = fr.uid;
                    const time = ranchTimes.get(fr)!;
                    const inspect = () => { if (uid) setInspectFriend({ uid, qq: fr.exactQq ?? fr.qq ?? 0, nick: fr.nick }); };
                    return (
                    <tr
                      key={ranchFriendKey(fr)}
                      className={time.pending ? 'is-friend-time-pending' : undefined}
                      onContextMenu={(e) => openFriendMenu(e, frCtx)}
                      onDoubleClick={inspect}
                      title="双击查看好友农场与牧场，右键打开好友菜单"
                      style={{ cursor: uid ? 'pointer' : undefined }}
                    >
                      <td onDoubleClick={(e) => e.stopPropagation()}>
                        {uid && <input type="checkbox" aria-label={`选择好友 ${fr.nick || uid}`} disabled={feedingRanchFriends}
                          checked={selectedRanchFriends.includes(uid)} onChange={(e) => {
                            const checked = e.currentTarget.checked;
                            setSelectedRanchFriends((current) => checked ? [...current, uid] : current.filter((item) => item !== uid));
                          }} />}
                      </td>
                      <DesktopFriendId position={fr.position} name={fr.nick || uid || String(fr.qq ?? '')} inWhiteList={fr.inWhiteList === true}
                        onChange={(allow) => act(allow ? '从白名单去除' : '加入白名单', 'ranch', { targetId: fr.qq, targetUid: uid, menu: 'WhiteMenu' })()} />
                      <td style={{ fontWeight: 500, whiteSpace: 'pre-wrap' }}>{fr.nick}</td>
                      <td className="tabular">Lv.{fr.level}</td>
                      <td className="tabular">{time.text}</td>
                      <td style={{ textAlign: 'right' }}>
                        <div className="mac-table-actions">
                          {uid && (
                            <button
                              type="button"
                              className="mac-btn mac-btn--sm"
                              onClick={inspect}
                            >
                              查看
                            </button>
                          )}
                          <button
                            type="button"
                            className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                            aria-label="好友操作菜单"
                            onClick={(e) => openFriendMenu(e, frCtx)}
                          >
                            <IconMore size={14} />
                          </button>
                        </div>
                      </td>
                    </tr>
                    );
                  })}
                  {r.friends.length === 0 && (
                    <tr>
                      <td colSpan={6} className="mac-empty-cell">
                        <EmptyState
                          icon={<IconUsers size={18} />}
                          title="等待牧场好友数据…"
                          desc="同步后可双击查看好友农牧场，右键可管理白名单或添加牧草。"
                        />
                      </td>
                    </tr>
                  )}
                  {r.friends.length > 0 && filteredFriends.length === 0 && (
                    <tr>
                      <td colSpan={6} className="mac-empty-cell">
                        <EmptyState
                          icon={<IconUsers size={18} />}
                          title="无匹配好友"
                          desc="请尝试更换搜索关键词或清除筛选。"
                        />
                      </td>
                    </tr>
                  )}
                </tbody>
              </table>
            </div>
            <TablePager pagination={mcFriendsPager} />
            </>
          )}

          {ranchPage === 'PasturePlugin' && <React.Suspense fallback={<p>正在载入牧场功能…</p>}><PasturePanel key={id} id={id} /></React.Suspense>}
          {ranchPage === 'RanchExtPage' && (
            <NativeModulePanel
              id={id}
              module="ranch_ext"
              title="牧场图鉴与增强 · 图鉴养殖 / 金钻兑换 / 福袋 / 黄金卡 / 好友偷产物"
              subtitle="1:1 融合 牧•功能[番茄]（图鉴翻牌点亮、金钻换招财猫/富贵竹/貔貅、福袋与黄金动物卡秒熟、好友大厅抚摸/大树求助/偷产物）"
              autoToggle={{
                enabled: Boolean(
                  options.ranch.mcAutoBookExchange ||
                    options.ranch.mcAutoLuckyBag ||
                    options.ranch.mcAutoGoldCard ||
                    options.ranch.mcStealFastEnable ||
                    options.ranch.mcHallFriendHelp,
                ),
                label: '牧场增强自动托管',
                onToggle: async (next) => {
                  const saved = await api.saveOptions(id, {
                    ranch: {
                      mcAutoBookExchange: next,
                      mcAutoLuckyBag: next,
                      mcStealFastEnable: next,
                    },
                  });
                  onSavedOptions(saved.options);
                },
              }}
              quickActions={[
                { label: '图鉴/福袋/兑换', actionId: 'aqua' },
                { label: '好友偷产/大厅助', actionId: 'friends' },
                { label: '一键巡检', actionId: 'run', primary: true },
              ]}
              onStatusUpdate={onStatusUpdate}
            />
          )}

          {ranchPage === 'RanchStorage' && <StorageView key={id} id={id} domain="MC" embedded
            window={storageWindows.get(id, status.authorizationRevision ?? 0, 'MC')} />}
        </>
      )}

      <ContextMenu menu={ctx} close={closeCtx} />
      <ContextMenu menu={friendMenu} close={closeFriendMenu} />
      <FriendInspectModal
        accountId={id}
        friend={inspectFriend}
        initialTab="ranch"
        onClose={() => setInspectFriend(null)}
      />
      <TabConfigModal
        id={id}
        options={options}
        spec={configSpec}
        onSaved={onSavedOptions}
        onClose={() => setConfigSpec(null)}
      />
    </>
  );
}
