import React from 'react';
import type { Account } from '../api';
import {
  IconClock,
  IconGrid,
  IconPlugin,
  IconPlus,
  IconRadar,
  IconSettings,
  IconSprout,
  IconTrash,
  IconUsers,
} from './Icons';

export type NavView = 'main' | 'friends' | 'opts' | 'shark';

interface SidebarProps {
  accounts: Account[];
  selectedId: number | null;
  hasLoggedInActive: boolean;
  currentView: NavView;
  isMonitoring: boolean;
  mobileOpen: boolean;
  onCloseMobile: () => void;
  onSelectAccount: (a: Account) => void;
  onAddAccount: () => void;
  onSelectView: (v: NavView) => void;
  onSystemAction: (action: 'clearStats' | 'rest' | 'monitor') => void;
  onLogout: () => void;
}

export function Sidebar({
  accounts,
  selectedId,
  hasLoggedInActive,
  currentView,
  isMonitoring,
  mobileOpen,
  onCloseMobile,
  onSelectAccount,
  onAddAccount,
  onSelectView,
  onSystemAction,
  onLogout,
}: SidebarProps) {
  const navItems: Array<{ id: NavView; label: string; icon: React.ReactNode }> = [
    { id: 'main', label: '主面板', icon: <IconGrid size={15} /> },
    { id: 'friends', label: '好友名单', icon: <IconUsers size={15} /> },
    { id: 'opts', label: '偏好设置', icon: <IconSettings size={15} /> },
  ];

  const stateDotClass = (a: Account) => {
    if (!a.loggedIn) return 'mac-acc-dot';
    if (a.state === 'working') return 'mac-acc-dot mac-acc-dot--working';
    if (a.state === 'monitoring') return 'mac-acc-dot mac-acc-dot--monitoring';
    if (a.state === 'resting') return 'mac-acc-dot mac-acc-dot--resting';
    if (a.state === 'striking') return 'mac-acc-dot mac-acc-dot--striking';
    return 'mac-acc-dot mac-acc-dot--working';
  };

  return (
    <>
      <div
        className={`mac-sidebar-scrim ${mobileOpen ? 'is-open' : ''}`}
        onClick={onCloseMobile}
        aria-hidden="true"
      />
      <aside className={`mac-sidebar ${mobileOpen ? 'is-open' : ''}`} aria-label="应用侧边栏">
        <div className="mac-sidebar-top">
          <div className="mac-brand-pill">
            <span className="mac-brand-icon">
              <IconSprout size={14} />
            </span>
            <div className="mac-brand-text">
              <span className="mac-brand-name">QQ农牧助手</span>
              <span className="mac-brand-sub">网页托管端</span>
            </div>
          </div>
        </div>

        <div className="mac-sidebar-scroll">
          {/* 账号列表 */}
          <section className="mac-side-section">
            <div className="mac-side-heading">
              <span>账号</span>
              <button
                type="button"
                className="mac-side-add-btn"
                title="登录新账号"
                aria-label="登录新账号"
                onClick={() => {
                  onAddAccount();
                  onCloseMobile();
                }}
              >
                <IconPlus size={13} />
              </button>
            </div>

            {accounts.length === 0 ? (
              <div className="mac-acc-empty">尚未登录任何 QQ 账号</div>
            ) : (
              accounts.map((a) => {
                const display = a.nickname || a.qq;
                const initial = (display || 'Q').slice(0, 1).toUpperCase();
                const isActive = selectedId === a.id && a.loggedIn;
                return (
                  <button
                    key={a.id}
                    type="button"
                    className={`mac-acc-item ${isActive ? 'is-active' : ''}`}
                    style={!a.loggedIn ? { opacity: 0.72 } : undefined}
                    onClick={() => {
                      onSelectAccount(a);
                      onCloseMobile();
                    }}
                  >
                    <span className="mac-acc-avatar">
                      {initial}
                      <span className={stateDotClass(a)} />
                    </span>
                    <span className="mac-acc-meta">
                      <span className="mac-acc-name">{display}</span>
                      <span className="mac-acc-state">{a.loggedIn ? a.stateText : '未登录 · 点击登录'}</span>
                    </span>
                  </button>
                );
              })
            )}

            <button
              type="button"
              className="mac-side-item"
              style={{ marginTop: 2, color: 'var(--accent)' }}
              onClick={() => {
                onAddAccount();
                onCloseMobile();
              }}
            >
              <span className="mac-side-ico" style={{ color: 'var(--accent)' }}>
                <IconPlus size={14} />
              </span>
              <span className="mac-side-item-label">登录新账号</span>
            </button>
          </section>

          {/* 工作区导航（仅已登录账号可见） */}
          {hasLoggedInActive && (
            <section className="mac-side-section">
              <div className="mac-side-heading">
                <span>工作区</span>
              </div>
              {navItems.map((item) => (
                <button
                  key={item.id}
                  type="button"
                  className={`mac-side-item ${currentView === item.id ? 'is-active' : ''}`}
                  onClick={() => {
                    onSelectView(item.id);
                    onCloseMobile();
                  }}
                >
                  <span className="mac-side-ico">{item.icon}</span>
                  <span className="mac-side-item-label">{item.label}</span>
                </button>
              ))}
            </section>
          )}

          {/* 功能库（shark 插件功能目录，未登录亦可浏览） */}
          <section className="mac-side-section">
            <div className="mac-side-heading">
              <span>功能库</span>
            </div>
            <button
              type="button"
              className={`mac-side-item ${currentView === 'shark' ? 'is-active' : ''}`}
              onClick={() => {
                onSelectView('shark');
                onCloseMobile();
              }}
            >
              <span className="mac-side-ico">
                <IconPlugin size={14} />
              </span>
              <span className="mac-side-item-label">插件功能</span>
            </button>
          </section>

          {/* 托管控制（仅已登录时展示） */}
          {hasLoggedInActive && (
            <section className="mac-side-section">
              <div className="mac-side-heading">
                <span>托管控制</span>
              </div>
              <div className="mac-quick-grid">
                <button
                  type="button"
                  className={`mac-quick-btn ${isMonitoring ? 'is-on' : ''}`}
                  onClick={() => onSystemAction('monitor')}
                  title="切换监控模式"
                >
                  <IconRadar size={13} />
                  <span>监控</span>
                </button>
                <button
                  type="button"
                  className="mac-quick-btn"
                  onClick={() => onSystemAction('rest')}
                  title="暂停工作并休息 5 分钟"
                >
                  <IconClock size={13} />
                  <span>休息5分钟</span>
                </button>
                <button
                  type="button"
                  className="mac-quick-btn mac-quick-btn--full"
                  onClick={() => onSystemAction('clearStats')}
                >
                  <IconTrash size={13} />
                  <span>清空昨日统计</span>
                </button>
                <button
                  type="button"
                  className="mac-quick-btn mac-quick-btn--full"
                  style={{ color: 'var(--red-text)' }}
                  onClick={onLogout}
                >
                  <span>退出当前账号</span>
                </button>
              </div>
            </section>
          )}
        </div>
      </aside>
    </>
  );
}
