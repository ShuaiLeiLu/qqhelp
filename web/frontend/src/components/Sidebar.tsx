import React from 'react';
import type { Account } from '../api';
import {
  IconArchive,
  IconBag,
  IconClock,
  IconEyeOff,
  IconGrid,
  IconMoon,
  IconPlus,
  IconRadar,
  IconRefresh,
  IconSettings,
  IconSprout,
  IconStore,
  IconSun,
  IconTrash,
  IconUsers,
} from './Icons';

export type NavView = 'main' | 'bag' | 'storage' | 'shop' | 'friends' | 'opts';

export interface UpdateInfo {
  current: string;
  remote: string | null;
  newer: boolean;
  message: string;
  faq: string;
  bbs: string;
}

interface SidebarProps {
  accounts: Account[];
  selectedId: number | null;
  currentView: NavView;
  isDark: boolean;
  isMonitoring: boolean;
  mobileOpen: boolean;
  upd: UpdateInfo | null;
  onCloseMobile: () => void;
  onSelectAccount: (id: number) => void;
  onAddAccount: () => void;
  onSelectView: (v: NavView) => void;
  onToggleTheme: () => void;
  onToggleBoss: () => void;
  onSystemAction: (action: 'clearStats' | 'rest' | 'monitor') => void;
  onRestart: () => void;
  onToggleFullscreen: () => void;
}

export function Sidebar({
  accounts,
  selectedId,
  currentView,
  isDark,
  isMonitoring,
  mobileOpen,
  upd,
  onCloseMobile,
  onSelectAccount,
  onAddAccount,
  onSelectView,
  onToggleTheme,
  onToggleBoss,
  onSystemAction,
  onRestart,
  onToggleFullscreen,
}: SidebarProps) {
  const navItems: Array<{ id: NavView; label: string; icon: React.ReactNode }> = [
    { id: 'main', label: '主面板', icon: <IconGrid size={15} /> },
    { id: 'bag', label: '我的背包', icon: <IconBag size={15} /> },
    { id: 'storage', label: '我的仓库', icon: <IconArchive size={15} /> },
    { id: 'shop', label: '农场商店', icon: <IconStore size={15} /> },
    { id: 'friends', label: '好友名单', icon: <IconUsers size={15} /> },
    { id: 'opts', label: '偏好设置', icon: <IconSettings size={15} /> },
  ];

  const stateDotClass = (st: string) => {
    if (st === 'working') return 'mac-acc-dot mac-acc-dot--working';
    if (st === 'monitoring') return 'mac-acc-dot mac-acc-dot--monitoring';
    if (st === 'resting') return 'mac-acc-dot mac-acc-dot--resting';
    if (st === 'striking') return 'mac-acc-dot mac-acc-dot--striking';
    return 'mac-acc-dot';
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
          <div className="mac-traffic-lights" role="group" aria-label="窗口控制">
            <button
              type="button"
              className="mac-tl mac-tl--close"
              title="老板键隐藏窗口"
              aria-label="老板键隐藏窗口"
              onClick={onToggleBoss}
            >
              <svg viewBox="0 0 8 8" fill="none" stroke="currentColor" strokeWidth="1.4">
                <path d="M2 2l4 4M6 2L2 6" />
              </svg>
            </button>
            <button
              type="button"
              className="mac-tl mac-tl--min"
              title="切换亮色/暗色外观"
              aria-label="切换亮色或暗色外观"
              onClick={onToggleTheme}
            >
              <svg viewBox="0 0 8 8" fill="none" stroke="currentColor" strokeWidth="1.4">
                <path d="M1.5 4h5" />
              </svg>
            </button>
            <button
              type="button"
              className="mac-tl mac-tl--max"
              title="切换全屏显示"
              aria-label="切换全屏显示"
              onClick={onToggleFullscreen}
            >
              <svg viewBox="0 0 8 8" fill="none" stroke="currentColor" strokeWidth="1.2">
                <path d="M2 5.5V2h3.5M6 2.5V6H2.5" />
              </svg>
            </button>
          </div>
          <div className="mac-brand-pill">
            <span className="mac-brand-icon">
              <IconSprout size={12} />
            </span>
            <span>QQ农牧助手</span>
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
              <div className="mac-acc-empty">暂无已保存账号</div>
            ) : (
              accounts.map((a) => {
                const display = a.nickname || a.qq;
                const initial = (display || 'Q').slice(0, 1).toUpperCase();
                const isActive = selectedId === a.id;
                return (
                  <button
                    key={a.id}
                    type="button"
                    className={`mac-acc-item ${isActive ? 'is-active' : ''}`}
                    onClick={() => {
                      onSelectAccount(a.id);
                      onCloseMobile();
                    }}
                  >
                    <span className="mac-acc-avatar">
                      {initial}
                      <span className={stateDotClass(a.state)} />
                    </span>
                    <span className="mac-acc-meta">
                      <span className="mac-acc-name">{display}</span>
                      <span className="mac-acc-state">{a.stateText}</span>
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

          {/* 工作区导航 */}
          {selectedId != null && (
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

          {/* 系统控制 */}
          <section className="mac-side-section">
            <div className="mac-side-heading">
              <span>系统控制</span>
            </div>
            <div className="mac-quick-grid">
              {selectedId != null && (
                <>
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
                </>
              )}
              <button
                type="button"
                className="mac-quick-btn"
                onClick={onToggleTheme}
                title="切换皮肤（暗色/亮色）"
              >
                {isDark ? <IconSun size={13} /> : <IconMoon size={13} />}
                <span>{isDark ? '亮色' : '暗色'}</span>
              </button>
              <button
                type="button"
                className="mac-quick-btn"
                onClick={onToggleBoss}
                title="老板键：快速隐藏主界面"
              >
                <IconEyeOff size={13} />
                <span>老板键</span>
              </button>
              <button
                type="button"
                className="mac-quick-btn mac-quick-btn--full"
                onClick={onRestart}
              >
                <IconRefresh size={13} />
                <span>重启助手</span>
              </button>
            </div>
          </section>
        </div>

        <footer className="mac-sidebar-footer">
          <div className="mac-footer-row">
            <span
              className={`mac-version-badge tabular ${upd?.newer ? 'is-newer' : ''}`}
              title={upd?.message ?? '当前版本 V1.547'}
            >
              {upd?.remote ? `v${upd.remote}` : 'V1.547'}
            </span>
            <div className="mac-footer-links">
              <a
                href={upd?.faq ?? 'http://www.qqhelper.net/faq.html'}
                target="_blank"
                rel="noreferrer"
              >
                问题反馈
              </a>
              <a href="http://www.qqhelper.net" target="_blank" rel="noreferrer">
                官方网站
              </a>
            </div>
          </div>
          <div style={{ opacity: 0.78 }}>QQ农牧助手 · 仅供学习交流之用</div>
        </footer>
      </aside>
    </>
  );
}
