import React, { useState } from 'react';
import { api, type Status } from '../api';
import {
  IconFish,
  IconMore,
  IconPaw,
  IconRadar,
  IconRefresh,
  IconSparkles,
  IconSprout,
  IconUsers,
} from './Icons';
import { ContextMenu, EmptyState, SearchField, SegmentedControl, useContextMenu } from './MacControls';

interface MainWorkspaceProps {
  id: number;
  status: Status;
  tab: 'NC' | 'MC';
}

type FarmPage = 'FarmPage' | 'FarmTimePage' | 'FishPage' | 'NC20Page' | 'HivePage';

export function MainWorkspace({ id, status, tab }: MainWorkspaceProps) {
  const [page, setPage] = useState<FarmPage>('FarmPage');
  const [mcSearch, setMcSearch] = useState('');
  const [ctx, openCtx, closeCtx] = useContextMenu();

  const act = (label: string, channel: 'farm' | 'ranch' = 'farm') => () => {
    void api.action(id, label, channel);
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
              <span className="mac-metric-label">今日经验</span>
              <span className="mac-metric-value mac-metric-value--green">{f.todayExp}</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">今日金币</span>
              <span className="mac-metric-value mac-metric-value--orange">{f.todayMoney}</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">点券</span>
              <span className="mac-metric-value mac-metric-value--accent">{f.todayCoupon}</span>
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

          {/* 农场子页切换 */}
          <div className="mac-subbar">
            <SegmentedControl
              ariaLabel="农场子页面"
              value={page}
              onChange={setPage}
              options={[
                { value: 'FarmPage', label: '菜地', badge: f.lands.length || undefined },
                { value: 'FarmTimePage', label: '时光' },
                { value: 'FishPage', label: '鱼塘' },
                { value: 'NC20Page', label: '常规' },
                { value: 'HivePage', label: '蜂巢' },
              ]}
            />
            <div className="mac-subbar-group">
              <span style={{ fontSize: 12, color: 'var(--text-tertiary)' }}>
                提示：菜地行支持右键快捷菜单
              </span>
            </div>
          </div>

          {page === 'FarmPage' && (
            <div className="mac-table-wrap">
              <table className="mac-table">
                <thead>
                  <tr>
                    <th style={{ width: 76 }}>编号</th>
                    <th>作物名称</th>
                    <th style={{ width: 90 }}>等级</th>
                    <th style={{ width: 120 }}>季 / 状态</th>
                    <th style={{ width: 130 }}>成熟计时</th>
                    <th style={{ width: 64, textAlign: 'right' }}>操作</th>
                  </tr>
                </thead>
                <tbody>
                  {f.lands.map((l) => (
                    <tr key={l.landId} onContextMenu={(e) => openCtx(e, farmCtxItems)}>
                      <td className="mono">{l.landId}</td>
                      <td style={{ fontWeight: 500 }}>{l.seedName || '—'}</td>
                      <td className="tabular">{l.level ?? '—'}</td>
                      <td>{l.season || l.state || '—'}</td>
                      <td className="tabular">
                        {l.ripeIn == null ? '—' : `${Math.max(0, Math.round(l.ripeIn / 60))} 分钟`}
                      </td>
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
                  ))}
                  {f.lands.length === 0 && (
                    <tr>
                      <td colSpan={6} className="mac-empty-cell">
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
          )}

          {page === 'FarmTimePage' && (
            <div className="mac-table-wrap">
              <table className="mac-table">
                <thead>
                  <tr>
                    <th style={{ width: 76 }}>编号</th>
                    <th>时光作物</th>
                    <th>状态</th>
                    <th>成熟计时</th>
                  </tr>
                </thead>
                <tbody>
                  <tr>
                    <td colSpan={4} className="mac-empty-cell">
                      <EmptyState
                        icon={<IconSparkles size={18} />}
                        title="等待时光农场数据…"
                        desc="登录后由农场小循环自动同步时光土地状态。"
                      />
                    </td>
                  </tr>
                </tbody>
              </table>
            </div>
          )}

          {page === 'FishPage' && (
            <>
              <div className="mac-metric-ribbon">
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">珍珠</span>
                  <span className="mac-metric-value">0</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">抽奖倒计时</span>
                  <span className="mac-metric-value">—</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">鱼塘等级</span>
                  <span className="mac-metric-value">0</span>
                </div>
                <div className="mac-metric-cell">
                  <span className="mac-metric-label">珍珠蚌计时</span>
                  <span className="mac-metric-value">—</span>
                </div>
              </div>
              <div className="mac-table-wrap">
                <table className="mac-table">
                  <thead>
                    <tr>
                      <th style={{ width: 90 }}>编号</th>
                      <th>鱼苗名称</th>
                      <th style={{ width: 150 }}>成熟计时</th>
                    </tr>
                  </thead>
                  <tbody>
                    <tr>
                      <td colSpan={3} className="mac-empty-cell">
                        <EmptyState
                          icon={<IconFish size={18} />}
                          title="等待鱼塘数据…"
                          desc="登录后将自动同步鱼苗培育与成熟计时。"
                        />
                      </td>
                    </tr>
                  </tbody>
                </table>
              </div>
            </>
          )}

          {page === 'NC20Page' && (
            <div className="mac-table-wrap">
              <table className="mac-table">
                <thead>
                  <tr>
                    <th style={{ width: 76 }}>编号</th>
                    <th>作物名称</th>
                    <th>等级</th>
                    <th>季</th>
                    <th>成熟计时</th>
                  </tr>
                </thead>
                <tbody>
                  <tr>
                    <td colSpan={5} className="mac-empty-cell">
                      <EmptyState
                        icon={<IconSprout size={18} />}
                        title="常规页：等待数据…"
                        desc="同步农场常规扩展数据后将在此展示。"
                      />
                    </td>
                  </tr>
                </tbody>
              </table>
            </div>
          )}

          {page === 'HivePage' && (
            <div className="mac-metric-ribbon">
              <div className="mac-metric-cell">
                <span className="mac-metric-label">蜂巢状态</span>
                <span className="mac-metric-value">—</span>
              </div>
              <div className="mac-metric-cell">
                <span className="mac-metric-label">蜂巢倒计时</span>
                <span className="mac-metric-value">—</span>
              </div>
            </div>
          )}
        </>
      ) : (
        <>
          {/* 牧场关键指标带 */}
          <div className="mac-metric-ribbon" aria-label="牧场状态概览">
            <div className="mac-metric-cell">
              <span className="mac-metric-label">牧场金钱</span>
              <span className="mac-metric-value mac-metric-value--orange">{r.money}</span>
            </div>
            <div className="mac-metric-cell">
              <span className="mac-metric-label">牧草存量</span>
              <span className="mac-metric-value mac-metric-value--green">{r.grass}</span>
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
              <span className="mac-metric-label">工资 / 猎人</span>
              <span className="mac-metric-value" style={{ fontSize: 13.5 }}>
                {r.wage} · {r.hunter || '—'}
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

          {/* 牧场控制栏 */}
          <div className="mac-subbar">
            <div className="mac-subbar-group">
              <SearchField
                value={mcSearch}
                onChange={setMcSearch}
                placeholder="搜索好友昵称或等级…"
                style={{ width: 220 }}
              />
              <button
                type="button"
                className="mac-btn"
                onClick={act('检查小手列表', 'ranch')}
              >
                <IconRadar size={13} />
                <span>检查</span>
              </button>
              <button
                type="button"
                className="mac-btn"
                onClick={act('刷新数据', 'ranch')}
              >
                <IconRefresh size={13} />
                <span>刷新数据</span>
              </button>
            </div>
            <span className="mac-pill">进度：{r.progress || '—'}</span>
          </div>

          {/* 牧场好友表 */}
          <div className="mac-table-wrap">
            <table className="mac-table">
              <thead>
                <tr>
                  <th>好友昵称</th>
                  <th style={{ width: 100 }}>等级</th>
                  <th style={{ width: 150 }}>赶产倒计时</th>
                  <th style={{ width: 64, textAlign: 'right' }}>操作</th>
                </tr>
              </thead>
              <tbody>
                {filteredFriends.map((fr, i) => (
                  <tr key={i} onContextMenu={(e) => openCtx(e, ranchCtxItems)}>
                    <td style={{ fontWeight: 500 }}>{fr.nick || '—'}</td>
                    <td className="tabular">Lv.{fr.level}</td>
                    <td className="tabular">
                      {fr.rushIn == null ? '—' : `${Math.max(0, Math.round(fr.rushIn / 60))} 分钟`}
                    </td>
                    <td style={{ textAlign: 'right' }}>
                      <button
                        type="button"
                        className="mac-btn mac-btn--ghost mac-btn--icon mac-btn--sm"
                        aria-label="好友操作菜单"
                        onClick={(e) => openCtx(e, ranchCtxItems)}
                      >
                        <IconMore size={14} />
                      </button>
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

          {/* 牧场动物列表（有数据时自动呈现） */}
          {r.animals.length > 0 && (
            <div className="mac-table-wrap">
              <table className="mac-table">
                <thead>
                  <tr>
                    <th style={{ width: 80 }}>编号</th>
                    <th>动物名称</th>
                    <th style={{ width: 100 }}>窝 / 棚</th>
                    <th style={{ width: 90 }}>等级</th>
                    <th>状态</th>
                  </tr>
                </thead>
                <tbody>
                  {r.animals.map((a) => (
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
                </tbody>
              </table>
            </div>
          )}
        </>
      )}

      <ContextMenu menu={ctx} close={closeCtx} />
    </div>
  );
}
