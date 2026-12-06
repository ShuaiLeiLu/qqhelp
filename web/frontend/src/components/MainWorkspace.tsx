import React, { useEffect, useState } from 'react';
import { api, type Options, type Status } from '../api';
import { BagView } from './BagView';
import { FriendInspectModal, type FriendTarget } from './FriendInspectModal';
import { getLandStyle, LandBadge, LandSummaryBar } from './LandBadge';
import {
  IconArchive,
  IconBag,
  IconFish,
  IconMore,
  IconPaw,
  IconRadar,
  IconRefresh,
  IconSettings,
  IconSparkles,
  IconSprout,
  IconStore,
  IconUsers,
} from './Icons';
import { ContextMenu, EmptyState, SearchField, SegmentedControl, TablePager, useContextMenu, usePagination } from './MacControls';
import { OptionFormPanel } from './OptionFormPanel';
import { ShopView } from './ShopView';
import { StorageView } from './StorageView';

interface MainWorkspaceProps {
  id: number;
  status: Status;
  tab: 'NC' | 'MC';
  options: Options;
  onSavedOptions: (o: Options) => void;
  onStatusUpdate?: (s: Status) => void;
}

type FarmPage = 'FarmPage' | 'FarmTimePage' | 'TimeYardPage' | 'FishPage' | 'FarmBag' | 'FarmStorage' | 'FarmShop' | 'FarmSettings';
type RanchPage = 'MyRanch' | 'Friends' | 'RanchBag' | 'RanchStorage' | 'RanchShop' | 'RanchSettings';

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

export function MainWorkspace({ id, status, tab, options, onSavedOptions, onStatusUpdate }: MainWorkspaceProps) {
  const [page, setPage] = useState<FarmPage>('FarmPage');
  const [ranchPage, setRanchPage] = useState<RanchPage>('MyRanch');
  const [mcSearch, setMcSearch] = useState('');
  const [ctx, openCtx, closeCtx] = useContextMenu();
  const [inspectFriend, setInspectFriend] = useState<FriendTarget | null>(null);
  const [timeYard, setTimeYard] = useState<Awaited<ReturnType<typeof api.timeYard>> | null>(null);
  const [tyBusy, setTyBusy] = useState(false);
  const [tyNotice, setTyNotice] = useState('');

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

  const runTimeYardAct = async (action: string, payload?: { roomId?: number; npcId?: number; giftId?: number }) => {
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

  const act = (label: string, channel: 'farm' | 'ranch' = 'farm') => () => {
    void api.action(id, label, channel).then((r) => {
      if (r.status) onStatusUpdate?.(r.status);
    });
  };

  const f = status.farm;
  const r = status.ranch;
  const onlineMin = status.onlineSince ? Math.max(0, Math.round((Date.now() - status.onlineSince) / 60000)) : 0;
  const serverTimeStr = new Date(status.serverTime).toLocaleTimeString('zh-CN');

  const filteredFriends = mcSearch
    ? r.friends.filter(
        (fr) => (fr.nick || '').includes(mcSearch) || String(fr.level).includes(mcSearch),
      )
    : r.friends;

  const landsPager = usePagination(f.lands, 20, `lands|${id}`);
  const timeLandsPager = usePagination(f.timeLands ?? [], 20, `timeLands|${id}`);
  const tyRoomsPager = usePagination(timeYard?.rooms ?? [], 20, `tyRooms|${id}`);
  const tyTasksPager = usePagination(timeYard?.tasks ?? [], 20, `tyTasks|${id}`);
  const fishPager = usePagination(f.fish?.list ?? [], 20, `fish|${id}`);
  const animalsPager = usePagination(r.animals, 20, `animals|${id}`);
  const mcFriendsPager = usePagination(filteredFriends, 20, `mcFriends|${mcSearch}|${id}`);

  const farmCtxItems = [
    { label: '翻地', onClick: act('翻地', 'farm') },
    { label: '翻地刷经验', onClick: act('翻地刷经验', 'farm') },
  ];

  const ranchCtxItems = [
    { label: '捐赠', onClick: act('捐赠', 'ranch') },
    { label: '捐赠刷经验', onClick: act('捐赠刷经验', 'ranch') },
    { label: '使用精灵药水×10', onClick: act('使用精灵药水×10', 'ranch') },
    { label: '使用精灵药水×100', onClick: act('使用精灵药水×100', 'ranch') },
    { label: '使用精灵药水×500', onClick: act('使用精灵药水×500', 'ranch') },
  ];

  return (
    <div className="mac-stage-scroll">
      {tab === 'NC' ? (
        <>
          {/* 农场关键指标带 */}
          <div className="mac-metric-ribbon" aria-label="农场状态概览">
            <div className="mac-metric-cell">
              <span className="mac-metric-label">经验</span>
              <span className="mac-metric-value mac-metric-value--green">{f.todayExp.toLocaleString()}</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">金币</span>
              <span className="mac-metric-value mac-metric-value--orange">{f.todayMoney.toLocaleString()}</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">点券</span>
              <span className="mac-metric-value mac-metric-value--accent">{f.todayCoupon.toLocaleString()}</span>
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
              <span className="mac-metric-value" style={{ fontSize: 13.5 }}>
                {f.dogFood} · {f.dog || '—'}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">在线 / 服务器</span>
              <span className="mac-metric-value" style={{ fontSize: 13 }}>
                {onlineMin}分 · {serverTimeStr}
              </span>
            </div>
          </div>

          {/* 农场子页切换（1:1 原版 NCTopPanel：菜地/时光/鱼塘 + 独立农场背包/仓库/商店/设置） */}
          <div className="mac-subbar">
            <SegmentedControl
              ariaLabel="农场子页面"
              value={page}
              onChange={setPage}
              options={[
                { value: 'FarmPage', label: '菜地', badge: f.lands.length || undefined },
                { value: 'FarmTimePage', label: '时光', badge: f.timeLands?.length || undefined },
                { value: 'TimeYardPage', label: '时光小院', badge: timeYard?.rooms?.length || undefined },
                { value: 'FishPage', label: '鱼塘', badge: f.fish?.list?.length || undefined },
                { value: 'FarmBag', label: '农场背包', icon: <IconBag size={13} /> },
                { value: 'FarmStorage', label: '农场仓库', icon: <IconArchive size={13} /> },
                { value: 'FarmShop', label: '农场商店', icon: <IconStore size={13} /> },
                { value: 'FarmSettings', label: '农场设置', icon: <IconSettings size={13} /> },
              ]}
            />
            <div className="mac-subbar-group">
              <button
                type="button"
                className="mac-btn mac-btn--sm"
                onClick={act('刷新数据', 'farm')}
              >
                <IconRefresh size={12} />
                <span>刷新数据</span>
              </button>
            </div>
          </div>

          {page === 'FarmPage' && (
            <>
              <LandSummaryBar lands={f.lands} />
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
                      return (
                        <tr key={l.landId} onContextMenu={(e) => openCtx(e, farmCtxItems)}>
                          <td className="mono" style={{ boxShadow: `inset 4px 0 0 ${ls.rowStripe}` }}>
                            {l.landId}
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
                              onClick={(e) => openCtx(e, farmCtxItems)}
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
              <LandSummaryBar lands={f.timeLands ?? []} />
              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <th style={{ width: '8%' }}>编号</th>
                      <th style={{ width: '17%' }}>土地等级</th>
                      <th style={{ width: '24%' }}>时光作物</th>
                      <th style={{ width: '11%' }}>作物等级</th>
                      <th style={{ width: '22%' }}>季 / 状态</th>
                      <th style={{ width: '18%' }}>成熟计时</th>
                    </tr>
                  </thead>
                  <tbody>
                    {timeLandsPager.pageItems.map((l) => {
                      const ls = getLandStyle(l.landColor);
                      return (
                        <tr key={l.landId}>
                          <td className="mono" style={{ boxShadow: `inset 4px 0 0 ${ls.rowStripe}` }}>
                            {l.landId}
                          </td>
                          <td>
                            <LandBadge color={l.landColor} label={l.landLabel || '普通时光地'} />
                          </td>
                          <td style={{ fontWeight: 500 }}>{l.seedName || '—'}</td>
                          <td className="tabular">{l.level ? `Lv.${l.level}` : '—'}</td>
                          <td>{l.season || l.state || '—'}</td>
                          <td className="tabular">{formatRipeIn(l.ripeIn)}</td>
                        </tr>
                      );
                    })}
                    {!(f.timeLands?.length) && (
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
                  <span className="mac-metric-value mac-metric-value--orange">{(timeYard?.silver ?? 0).toLocaleString()}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">房间 / 任务数</span>
                  <span className="mac-metric-value">{timeYard?.rooms?.length ?? 0} 间 · {timeYard?.tasks?.length ?? 0} 项</span>
                </div>
                <div className="mac-metric-cell" style={{ justifyContent: 'center' }}>
                  <div style={{ display: 'flex', gap: 6, flexWrap: 'wrap' }}>
                    <button type="button" className="mac-btn mac-btn--sm" disabled={tyBusy} onClick={() => void runTimeYardAct('freeSilver')}>领免费银子</button>
                    <button type="button" className="mac-btn mac-btn--sm" disabled={tyBusy} onClick={() => void runTimeYardAct('onceDraw')}>每日一抽</button>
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
                        <td className="tabular">{rm.money.toLocaleString()}</td>
                        <td>{rm.status}</td>
                        <td style={{ textAlign: 'right' }}>
                          <div className="mac-table-actions">
                            <button type="button" className="mac-btn mac-btn--sm" disabled={tyBusy} onClick={() => void runTimeYardAct('roomMoney', { roomId: rm.roomId })}>收收益</button>
                            {rm.npcId > 0 && (
                              <>
                                <button type="button" className="mac-btn mac-btn--sm" disabled={tyBusy} onClick={() => void runTimeYardAct('talk', { roomId: rm.roomId, npcId: rm.npcId })}>对话</button>
                                <button type="button" className="mac-btn mac-btn--sm" disabled={tyBusy} onClick={() => void runTimeYardAct('favorGift', { npcId: rm.npcId, giftId: 1 })}>好感礼</button>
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
                          <td>{tk.status}</td>
                          <td style={{ textAlign: 'right' }}>
                            <button type="button" className="mac-btn mac-btn--primary mac-btn--sm" disabled={tyBusy} onClick={() => void runTimeYardAct('taskCommit', { npcId: tk.npcId, roomId: tk.roomId })}>交付</button>
                          </td>
                        </tr>
                      ))}
                    </tbody>
                  </table>
                </div>
                <TablePager pagination={tyTasksPager} />
                </>
              )}
            </>
          )}

          {page === 'FishPage' && (
            <>
              <div className="mac-metric-ribbon">
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">珍珠</span>
                  <span className="mac-metric-value mac-metric-value--accent">{(f.fish?.pearl ?? 0).toLocaleString()}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">珍珠蚌等级</span>
                  <span className="mac-metric-value">Lv.{f.fish?.musselLevel ?? 0}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">鱼塘鱼苗数</span>
                  <span className="mac-metric-value">{f.fish?.list?.length ?? 0}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">珍珠蚌状态</span>
                  <span className="mac-metric-value" style={{ fontSize: 13.5 }}>{f.fish?.musselState || '—'}</span>
                </div>
              </div>
              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <th style={{ width: '14%' }}>槽位</th>
                      <th style={{ width: '32%' }}>鱼苗名称</th>
                      <th style={{ width: '26%' }}>成长阶段</th>
                      <th style={{ width: '28%' }}>成熟计时</th>
                    </tr>
                  </thead>
                  <tbody>
                    {fishPager.pageItems.map((fi) => (
                      <tr key={fi.slot}>
                        <td className="mono">{fi.slot}</td>
                        <td style={{ fontWeight: 500 }}>{fi.name}</td>
                        <td>{fi.stage}</td>
                        <td className="tabular">{formatRipeIn(fi.ripeIn)}</td>
                      </tr>
                    ))}
                    {!(f.fish?.list?.length) && (
                      <tr>
                        <td colSpan={4} className="mac-empty-cell">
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
              <TablePager pagination={fishPager} />
            </>
          )}

          {page === 'FarmBag' && <BagView id={id} domain="NC" embedded />}
          {page === 'FarmStorage' && <StorageView id={id} domain="NC" embedded />}
          {page === 'FarmShop' && <ShopView id={id} domain="NC" embedded />}
          {page === 'FarmSettings' && (
            <OptionFormPanel id={id} domain="farm" options={options} onSaved={onSavedOptions} />
          )}
        </>
      ) : (
        <>
          {/* 牧场关键指标带 */}
          <div className="mac-metric-ribbon" aria-label="牧场状态概览">
            <div className="mac-metric-cell">
              <span className="mac-metric-label">牧场金钱</span>
              <span className="mac-metric-value mac-metric-value--orange">{r.money.toLocaleString()}</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">牧草存量</span>
              <span className="mac-metric-value mac-metric-value--green">{r.grass.toLocaleString()}</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">牧场等级</span>
              <span className="mac-metric-value">Lv.{r.level}</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">昵称</span>
              <span className="mac-metric-value" style={{ fontSize: 13.5 }}>
                {r.userName || status.qq}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">金钻 / 猎人</span>
              <span className="mac-metric-value" style={{ fontSize: 13.5 }}>
                {r.wage.toLocaleString()} · {r.hunter || '—'}
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">操作 / 在线</span>
              <span className="mac-metric-value" style={{ fontSize: 13 }}>
                {status.opCount}次 · {onlineMin}分
              </span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">服务器时间</span>
              <span className="mac-metric-value" style={{ fontSize: 13.5 }}>
                {serverTimeStr}
              </span>
            </div>
          </div>

          {/* 牧场子页切换与操作栏（1:1 原版 MCTopPanel：动物/牧场好友 + 独立牧场背包/仓库/商店/设置） */}
          <div className="mac-subbar">
            <SegmentedControl
              ariaLabel="牧场子页面"
              value={ranchPage}
              onChange={setRanchPage}
              options={[
                { value: 'MyRanch', label: '动物', badge: r.animals.length || undefined },
                { value: 'Friends', label: '牧场好友', badge: r.friends.length || undefined },
                { value: 'RanchBag', label: '牧场背包', icon: <IconBag size={13} /> },
                { value: 'RanchStorage', label: '牧场仓库', icon: <IconArchive size={13} /> },
                { value: 'RanchShop', label: '牧场商店', icon: <IconStore size={13} /> },
                { value: 'RanchSettings', label: '牧场设置', icon: <IconSettings size={13} /> },
              ]}
            />
            <div className="mac-subbar-group">
              {ranchPage === 'Friends' && (
                <SearchField
                  value={mcSearch}
                  onChange={setMcSearch}
                  placeholder="搜索好友昵称或等级…"
                  style={{ width: 220 }}
                />
              )}
              <button
                type="button"
                className="mac-btn mac-btn--sm"
                onClick={act('检查小手列表', 'ranch')}
              >
                <IconRadar size={12} />
                <span>检查</span>
              </button>
              <button
                type="button"
                className="mac-btn mac-btn--sm"
                onClick={act('刷新数据', 'ranch')}
              >
                <IconRefresh size={12} />
                <span>刷新数据</span>
              </button>
              <span className="mac-pill">进度：{r.progress || '—'}</span>
            </div>
          </div>

          {ranchPage === 'MyRanch' && (
            <>
            <div className="mac-table-wrap">
              <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                <thead>
                  <tr>
                    <th style={{ width: '10%' }}>编号</th>
                    <th style={{ width: '28%' }}>动物名称</th>
                    <th style={{ width: '16%' }}>窝 / 棚</th>
                    <th style={{ width: '16%' }}>等级</th>
                    <th style={{ width: '30%' }}>状态 / 成长倒计时</th>
                  </tr>
                </thead>
                <tbody>
                  {animalsPager.pageItems.map((a) => (
                    <tr key={a.sId}>
                      <td className="mono">{a.sId}</td>
                      <td style={{ fontWeight: 500 }}>{a.name || '—'}</td>
                      <td>
                        <span className="mac-pill">
                          <IconPaw size={11} />
                          <span>{a.house === 'pe' ? '棚' : '窝'}</span>
                        </span>
                      </td>
                      <td className="tabular">Lv.{a.level}</td>
                      <td>{a.state || '—'}</td>
                    </tr>
                  ))}
                  {r.animals.length === 0 && (
                    <tr>
                      <td colSpan={5} className="mac-empty-cell">
                        <EmptyState
                          icon={<IconPaw size={18} />}
                          title="当前牧场暂无动物"
                          desc="点击上方「刷新数据」同步我的牧场动物状态。"
                        />
                      </td>
                    </tr>
                  )}
                </tbody>
              </table>
            </div>
            <TablePager pagination={animalsPager} />
            </>
          )}

          {ranchPage === 'Friends' && (
            <>
            <div className="mac-table-wrap">
              <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                <thead>
                  <tr>
                    <th style={{ width: '42%' }}>好友昵称</th>
                    <th style={{ width: '20%' }}>牧场等级</th>
                    <th style={{ width: '26%' }}>赶产倒计时</th>
                    <th style={{ width: '12%', textAlign: 'right' }}>操作</th>
                  </tr>
                </thead>
                <tbody>
                  {mcFriendsPager.pageItems.map((fr, i) => (
                    <tr
                      key={fr.uid || fr.qq || (mcFriendsPager.page * mcFriendsPager.pageSize + i)}
                      onContextMenu={(e) => openCtx(e, ranchCtxItems)}
                      onDoubleClick={() => {
                        if (fr.uid || fr.qq) {
                          setInspectFriend({ uid: fr.uid || 0, qq: fr.qq || 0, nick: fr.nick });
                        }
                      }}
                      title="双击查看好友农场与牧场"
                      style={{ cursor: fr.uid || fr.qq ? 'pointer' : undefined }}
                    >
                      <td style={{ fontWeight: 500 }}>{fr.nick || '—'}</td>
                      <td className="tabular">Lv.{fr.level}</td>
                      <td className="tabular">
                        {fr.rushIn == null ? '—' : `${Math.max(0, Math.round(fr.rushIn / 60))} 分钟`}
                      </td>
                      <td style={{ textAlign: 'right' }}>
                        <div className="mac-table-actions">
                          {(fr.uid || fr.qq) && (
                            <button
                              type="button"
                              className="mac-btn mac-btn--sm"
                              onClick={() => setInspectFriend({ uid: fr.uid || 0, qq: fr.qq || 0, nick: fr.nick })}
                            >
                              查看
                            </button>
                          )}
                          <button
                            type="button"
                            className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                            aria-label="好友操作菜单"
                            onClick={(e) => openCtx(e, ranchCtxItems)}
                          >
                            <IconMore size={14} />
                          </button>
                        </div>
                      </td>
                    </tr>
                  ))}
                  {r.friends.length === 0 && (
                    <tr>
                      <td colSpan={4} className="mac-empty-cell">
                        <EmptyState
                          icon={<IconUsers size={18} />}
                          title="等待牧场好友数据…"
                          desc="同步后可右键单行触发捐赠、刷经验及精灵药水快捷操作。"
                        />
                      </td>
                    </tr>
                  )}
                  {r.friends.length > 0 && filteredFriends.length === 0 && (
                    <tr>
                      <td colSpan={4} className="mac-empty-cell">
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

          {ranchPage === 'RanchBag' && <BagView id={id} domain="MC" embedded />}
          {ranchPage === 'RanchStorage' && <StorageView id={id} domain="MC" embedded />}
          {ranchPage === 'RanchShop' && <ShopView id={id} domain="MC" embedded />}
          {ranchPage === 'RanchSettings' && (
            <OptionFormPanel id={id} domain="ranch" options={options} onSaved={onSavedOptions} />
          )}
        </>
      )}

      <ContextMenu menu={ctx} close={closeCtx} />
      <FriendInspectModal
        accountId={id}
        friend={inspectFriend}
        initialTab="ranch"
        onClose={() => setInspectFriend(null)}
      />
    </div>
  );
}
