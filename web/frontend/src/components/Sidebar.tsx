import React from 'react';
import type { Account } from '../api';
import type { NavView } from '../navigation';
import {
  IconActivity,
  IconArchive,
  IconGrid,
  IconPaw,
  IconPlus,
  IconSettings,
  IconSparkles,
  IconSprout,
  IconTerminal,
  IconUsers,
} from './Icons';

export type { NavView };

interface NavItem { id: NavView; label: string; icon: React.ReactNode }

/** 日常工作区；顺序就是使用频率。 */
export const PRIMARY_NAV: NavItem[] = [
  { id: 'overview', label: '总览', icon: <IconGrid size={15} /> },
  { id: 'farm', label: '农场', icon: <IconSprout size={15} /> },
  { id: 'ranch', label: '牧场', icon: <IconPaw size={15} /> },
  { id: 'system20', label: '2.0 系统', icon: <IconSparkles size={15} /> },
  { id: 'activities', label: '互动活动', icon: <IconActivity size={15} /> },
  { id: 'friends', label: '好友', icon: <IconUsers size={15} /> },
  { id: 'assets', label: '资产', icon: <IconArchive size={15} /> },
];

/** 不常用的工具页，放在侧栏底部。 */
export const SECONDARY_NAV: NavItem[] = [
  { id: 'logs', label: '运行日志', icon: <IconTerminal size={15} /> },
  { id: 'settings', label: '账号设置', icon: <IconSettings size={15} /> },
];

interface SidebarProps {
  accounts: Account[];
  selectedId: number | null;
  hasLoggedInActive: boolean;
  currentView: NavView;
  mobileOpen: boolean;
  onCloseMobile: () => void;
  onSelectAccount: (a: Account) => void;
  onAddAccount: () => void;
  onSelectView: (v: NavView) => void;
}

function stateDotClass(a: Account) {
  if (!a.loggedIn) return 'mac-acc-dot';
  if (a.state === 'monitoring') return 'mac-acc-dot mac-acc-dot--monitoring';
  if (a.state === 'resting') return 'mac-acc-dot mac-acc-dot--resting';
  if (a.state === 'striking') return 'mac-acc-dot mac-acc-dot--striking';
  if (a.state === 'working') return 'mac-acc-dot mac-acc-dot--working';
  return 'mac-acc-dot mac-acc-dot--idle';
}

export function Sidebar({
  accounts, selectedId, hasLoggedInActive, currentView, mobileOpen,
  onCloseMobile, onSelectAccount, onAddAccount, onSelectView,
}: SidebarProps) {
  const go = (id: NavView) => { onSelectView(id); onCloseMobile(); };
  const navButton = (item: NavItem) => (
    <button key={item.id} type="button" aria-current={currentView === item.id ? 'page' : undefined}
      className={`mac-side-item ${currentView === item.id ? 'is-active' : ''}`} onClick={() => go(item.id)}>
      <span className="mac-side-ico">{item.icon}</span>
      <span className="mac-side-item-label">{item.label}</span>
    </button>
  );

  return (
    <>
      <div className={`mac-sidebar-scrim ${mobileOpen ? 'is-open' : ''}`} onClick={onCloseMobile} aria-hidden="true" />
      <aside className={`mac-sidebar ${mobileOpen ? 'is-open' : ''}`} aria-label="应用侧边栏">
        <div className="mac-sidebar-top">
          <div className="mac-brand-pill">
            <span className="mac-brand-icon"><IconSprout size={14} /></span>
            <div className="mac-brand-text">
              <span className="mac-brand-name">QQ农牧助手</span>
              <span className="mac-brand-sub">网页托管端</span>
            </div>
          </div>
        </div>

        <div className="mac-sidebar-scroll">
          <section className="mac-side-section mac-account-section" aria-label="QQ 挂机账号">
            <div className="mac-side-heading">
              <span>QQ 账号</span>
              <button type="button" className="mac-side-add-btn" title="添加 QQ 挂机账号" aria-label="添加 QQ 挂机账号"
                onClick={() => { onAddAccount(); onCloseMobile(); }}>
                <IconPlus size={13} />
              </button>
            </div>
            {accounts.length === 0 ? (
              <button type="button" className="mac-acc-empty" onClick={() => { onAddAccount(); onCloseMobile(); }}>
                还没有 QQ 账号，点击扫码添加
              </button>
            ) : accounts.map((a) => {
              const display = a.nickname || a.qq;
              const initial = (display || 'Q').slice(0, 1).toUpperCase();
              const isActive = selectedId === a.id && a.loggedIn;
              return (
                <button key={a.id} type="button" className={`mac-acc-item ${isActive ? 'is-active' : ''} ${a.loggedIn ? '' : 'is-offline'}`}
                  onClick={() => { onSelectAccount(a); onCloseMobile(); }}>
                  <span className="mac-acc-avatar">{initial}<span className={stateDotClass(a)} /></span>
                  <span className="mac-acc-meta">
                    <span className="mac-acc-name" title={display}>{display}</span>
                    <span className="mac-acc-state" title={a.loggedIn ? a.stateText : '未登录 · 点击登录'}>{a.loggedIn ? a.stateText : '未登录 · 点击登录'}</span>
                  </span>
                </button>
              );
            })}
          </section>

          {hasLoggedInActive && (
            <nav className="mac-side-section mac-nav-section" aria-label="工作区">
              {PRIMARY_NAV.map(navButton)}
            </nav>
          )}

          {hasLoggedInActive && (
            <nav className="mac-side-section mac-sidebar-footer-nav" aria-label="工具">
              {SECONDARY_NAV.map(navButton)}
            </nav>
          )}
        </div>
      </aside>
    </>
  );
}
