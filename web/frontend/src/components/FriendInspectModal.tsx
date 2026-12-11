import React, { useCallback, useEffect, useRef, useState } from 'react';
import { api } from '../api';
import { IconPaw, IconRefresh, IconSprout, IconX } from './Icons';
import { getLandStyle, LandBadge, LandSummaryBar } from './LandBadge';
import { EmptyState, SegmentedControl, TablePager, usePagination } from './MacControls';
import { formatCnNumber, formatExactNumber } from '../utils/format';

export interface FriendTarget {
  uid: string;
  ranchUid?: string;
  qq: string | number;
  nick: string;
}

interface FriendInspectModalProps {
  accountId: number;
  friend: FriendTarget | null;
  initialTab?: 'farm' | 'ranch';
  onClose: () => void;
}

export function FriendInspectModal(props: FriendInspectModalProps) {
  const { friend } = props;
  if (!friend) return null;
  const key = JSON.stringify([props.accountId, friend.uid, friend.ranchUid, friend.qq]);
  return <OpenFriendInspect key={key} {...props} friend={friend} />;
}

function OpenFriendInspect({
  accountId,
  friend,
  initialTab = 'farm',
  onClose,
}: FriendInspectModalProps & { friend: FriendTarget }) {
  const [tab, setTab] = useState<'farm' | 'ranch'>(initialTab);
  const [loading, setLoading] = useState(false);
  const [pendingAction, setPendingAction] = useState<string | null>(null);
  const busy = pendingAction !== null;
  const [notice, setNotice] = useState('');
  type Inspection = Awaited<ReturnType<typeof api.friendInspect>>;
  const [data, setData] = useState<(Omit<Inspection, 'ranch'> & { ranch?: Inspection['ranch'] }) | null>(null);
  const open = useRef(true);
  useEffect(() => {
    open.current = true;
    return () => { open.current = false; };
  }, []);

  const load = useCallback(async (opening = false) => {
    if (!open.current) return;
    setLoading(true);
    setNotice('');
    try {
      const res = await api.friendInspect(accountId, friend.uid || friend.qq, friend.qq || friend.uid, friend.ranchUid, opening);
      setData(current => {
        if (res.ok) return res;
        const sameSession = res.ranchRevision !== undefined && current?.ranchRevision === res.ranchRevision;
        return { ...res, ranch: sameSession ? current?.ranch : undefined };
      });
      if (!res.ok && res.message) setNotice(res.message);
    } catch (e) {
      setNotice(`获取好友农牧场失败：${String(e)}`);
    } finally {
      setLoading(false);
    }
  }, [accountId, friend]);

  useEffect(() => {
    if (friend) void load(true);
  }, [friend, load]);

  const farmLandsPager = usePagination(data?.farm.lands ?? [], 15, `${friend?.uid ?? 0}|${friend?.qq ?? 0}|farm`);
  const ranchAnimalsPager = usePagination(data?.ranch?.animals ?? [], 15, `${friend?.uid ?? 0}|${friend?.qq ?? 0}|ranch`);

  if (!friend) return null;

  const doAct = async (kind: string, target = 0) => {
    setPendingAction(kind);
    setNotice('');
    try {
      const r = await api.friendAction(accountId, (kind === 'mcFeed' ? friend.ranchUid || friend.uid : friend.uid) || friend.qq, friend.qq || friend.uid, kind, target);
      if (!open.current) return;
      if (r.ranch) {
        const ranch = r.ranch;
        setData(current => current ? { ...current, ranch } : current);
      } else if (r.ok && kind !== 'mcFeed') await load();
      setNotice(r.message || (r.ok ? '操作成功' : '操作失败'));
    } catch (e) {
      setNotice(`执行失败：${String(e)}`);
    } finally {
      setPendingAction(null);
    }
  };

  return (
    <div
      role="dialog"
      aria-modal="true"
      aria-label={`查看好友农牧场 - ${friend.nick}`}
      onClick={onClose}
      style={{
        position: 'fixed',
        inset: 0,
        zIndex: 80,
        background: 'rgba(15, 23, 42, 0.45)',
        backdropFilter: 'blur(4px)',
        display: 'flex',
        alignItems: 'center',
        justifyContent: 'center',
        padding: 20,
      }}
    >
      <div
        className="mac-card"
        onClick={(e) => e.stopPropagation()}
        style={{
          width: 'min(920px, 95vw)',
          maxHeight: '86vh',
          display: 'flex',
          flexDirection: 'column',
          overflow: 'hidden',
          padding: 0,
        }}
      >
        <div
          style={{
            display: 'flex',
            alignItems: 'center',
            justifyContent: 'space-between',
            padding: '12px 16px',
            borderBottom: '1px solid var(--border-hairline)',
            gap: 12,
          }}
        >
          <div>
            <div style={{ fontWeight: 600, fontSize: 15 }}>
              好友农牧场实地查看 · {friend.nick || friend.qq}
            </div>
            <div style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>
              QQ: {friend.qq || '—'} · UID: {(tab === 'ranch' ? friend.ranchUid || friend.uid : friend.uid) || '—'}
            </div>
          </div>
          <div style={{ display: 'flex', alignItems: 'center', gap: 8 }}>
            <SegmentedControl
              ariaLabel="好友农牧场切换"
              value={tab}
              onChange={setTab}
              options={[
                { value: 'farm', label: '对方农场', icon: <IconSprout size={13} /> },
                { value: 'ranch', label: '对方牧场', icon: <IconPaw size={13} /> },
              ]}
            />
            <button type="button" className="mac-btn mac-btn--sm" onClick={() => void load()} disabled={loading || pendingAction === 'mcFeed'}>
              <IconRefresh size={12} />
              <span>{loading ? '加载中…' : '刷新'}</span>
            </button>
            <button type="button" className="mac-btn mac-btn--ghost mac-btn--icon" onClick={onClose} aria-label="关闭">
              <IconX size={14} />
            </button>
          </div>
        </div>

        {notice && (
          <div className="mac-notice" style={{ margin: '10px 16px 0' }}>
            <span>{notice}</span>
            <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" onClick={() => setNotice('')}>
              关闭
            </button>
          </div>
        )}

        <div style={{ padding: 16, overflowY: 'auto', flex: 1 }}>
          {tab === 'farm' ? (
            <>
              <div className="mac-metric-ribbon" style={{ marginBottom: 12 }}>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">农场昵称</span>
                  <span className="mac-metric-value" style={{ fontSize: 13.5 }}>{data?.farm.userName || friend.nick}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">农场等级</span>
                  <span className="mac-metric-value">Lv.{data?.farm.level ?? 0}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">看门狗</span>
                  <span className="mac-metric-value" style={{ fontSize: 13.5 }}>{data?.farm.dog ?? '—'}</span>
                </div>
                <div className="mac-metric-cell" style={{ justifyContent: 'center' }}>
                  <button
                    type="button"
                    className="mac-btn mac-btn--sm"
                    disabled={busy}
                    onClick={() => void doAct('wishHelp')}
                  >
                    帮好友许愿
                  </button>
                </div>
              </div>

              <LandSummaryBar lands={data?.farm.lands ?? []} />
              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <th style={{ width: '8%' }}>地块</th>
                      <th style={{ width: '15%' }}>土地类型</th>
                      <th style={{ width: '19%' }}>作物名称</th>
                      <th style={{ width: '14%' }}>状态</th>
                      <th style={{ width: '14%' }}>草 / 虫 / 旱</th>
                      <th style={{ width: '30%', textAlign: 'right' }}>手动操作</th>
                    </tr>
                  </thead>
                  <tbody>
                    {farmLandsPager.pageItems.map((l) => {
                      const ls = getLandStyle(l.landColor);
                      return (
                      <tr key={l.landId}>
                        <td className="mono" style={{ boxShadow: `inset 4px 0 0 ${ls.rowStripe}` }}>#{l.landId}</td>
                        <td><LandBadge color={l.landColor} label={l.landLabel} /></td>
                        <td style={{ fontWeight: 500 }}>{l.seedName}</td>
                        <td>
                          <span className={`mac-pill ${l.canSteal ? 'mac-pill--working' : ''}`}>{l.state}</span>
                        </td>
                        <td className="tabular">
                          {l.weed > 0 ? `草${l.weed} ` : ''}
                          {l.pest > 0 ? `虫${l.pest} ` : ''}
                          {l.dry ? '缺水' : ''}
                          {l.weed === 0 && l.pest === 0 && !l.dry ? '正常' : ''}
                        </td>
                        <td style={{ textAlign: 'right' }}>
                          <div className="mac-table-actions">
                            {l.canSteal && (
                              <button type="button" className="mac-btn mac-btn--primary mac-btn--sm" disabled={busy} onClick={() => void doAct('steal', l.place)}>
                                偷取
                              </button>
                            )}
                            {l.weed > 0 && (
                              <button type="button" className="mac-btn mac-btn--sm" disabled={busy} onClick={() => void doAct('weed', l.place)}>
                                除草
                              </button>
                            )}
                            {l.pest > 0 && (
                              <button type="button" className="mac-btn mac-btn--sm" disabled={busy} onClick={() => void doAct('pest', l.place)}>
                                除虫
                              </button>
                            )}
                            {l.dry && (
                              <button type="button" className="mac-btn mac-btn--sm" disabled={busy} onClick={() => void doAct('water', l.place)}>
                                浇水
                              </button>
                            )}
                            {l.cropId > 0 && l.stage >= 1 && l.stage < 6 && (
                              <>
                                <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" disabled={busy} onClick={() => void doAct('doBadWeed', l.place)}>
                                  放草
                                </button>
                                <button type="button" className="mac-btn mac-btn--ghost mac-btn--sm" disabled={busy} onClick={() => void doAct('doBadPest', l.place)}>
                                  放虫
                                </button>
                              </>
                            )}
                          </div>
                        </td>
                      </tr>
                      );
                    })}
                    {!(data?.farm.lands?.length) && (
                      <tr>
                        <td colSpan={6} className="mac-empty-cell">
                          <EmptyState icon={<IconSprout size={18} />} title={loading ? '正在读取好友农场…' : '暂无对方菜地数据'} desc="对方可能未开通农场或已关闭访问权限。" />
                        </td>
                      </tr>
                    )}
                  </tbody>
                </table>
              </div>
              <TablePager pagination={farmLandsPager} compact />
            </>
          ) : !data?.ranch ? (
            <EmptyState icon={<IconPaw size={18} />} title={loading ? '正在读取好友牧场…' : '牧场资料暂不可用'} />
          ) : (
            <>
              <div className="mac-metric-ribbon" style={{ marginBottom: 12 }}>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">牧场等级</span>
                  <span className="mac-metric-value">Lv.{data?.ranch.level ?? 0}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">牧草存量</span>
                  <span className="mac-metric-value mac-metric-value--green" title={formatExactNumber(data?.ranch.grass)}>
                    {formatCnNumber(data?.ranch.grass)}
                  </span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">猎人状态</span>
                  <span className="mac-metric-value" style={{ fontSize: 13.5 }}>{data?.ranch.hunter ?? '—'}</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">蚊子 / 便便</span>
                  <span className="mac-metric-value">{data?.ranch.mosquito ?? 0} · {data?.ranch.poop ?? 0}</span>
                </div>
              </div>

              <div className="mac-subbar" style={{ marginBottom: 10 }}>
                <div className="mac-subbar-group">
                  <button type="button" className="mac-btn mac-btn--sm" disabled={loading || busy || !(friend.ranchUid || friend.uid)} onClick={() => void doAct('mcFeed')}>
                    给好友加满牧草
                  </button>
                </div>
              </div>

              <div className="mac-table-wrap">
                <table className="mac-table mac-table--compact" style={{ tableLayout: 'fixed' }}>
                  <thead>
                    <tr>
                      <th style={{ width: '14%' }}>编号</th>
                      <th style={{ width: '32%' }}>动物名称</th>
                      <th style={{ width: '18%' }}>窝 / 棚</th>
                      <th style={{ width: '36%' }}>当前状态</th>
                    </tr>
                  </thead>
                  <tbody>
                    {ranchAnimalsPager.pageItems.map((a, index) => (
                      <tr key={ranchAnimalsPager.startIndex + index}>
                        <td className="mono">{ranchAnimalsPager.startIndex + index}</td>
                        <td style={{ fontWeight: 500 }}>{a.name}</td>
                        <td><span className="mac-pill">{a.house === 'pe' ? '棚' : '窝'}</span></td>
                        <td>{a.state}</td>
                      </tr>
                    ))}
                    {!(data?.ranch.animals?.length) && (
                      <tr>
                        <td colSpan={4} className="mac-empty-cell">
                          <EmptyState icon={<IconPaw size={18} />} title={loading ? '正在读取好友牧场…' : '对方牧场暂无动物'} />
                        </td>
                      </tr>
                    )}
                  </tbody>
                </table>
              </div>
              <TablePager pagination={ranchAnimalsPager} compact />
            </>
          )}
        </div>
      </div>
    </div>
  );
}
